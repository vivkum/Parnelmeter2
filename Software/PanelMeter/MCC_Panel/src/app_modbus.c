#include "app_modbus.h"
#include "app_demand.h"
#include "app_minmax.h"
#include "app_settings.h"
#include "app_status.h"
#include "appcom485.h"
#include "appmeter.h"
#include "apprtc.h"
#include "at90e_xx/at90e_xx.h"
#include "definitions.h"
#include "meter_math/meter_math.h"
#include <float.h>
#include <math.h>
#include <string.h>

// Helper macro to swap the high and low bytes of a 16-bit word
#define SWAP_BYTES(val) (((val) >> 8) | ((val) << 8))

#define AFE_LSB_TO_WH 0.3125f

// Helper macro to swap the high and low bytes of a 16-bit word
#define SWAP_BYTES(val) (((val) >> 8) | ((val) << 8))

#define INPUT_REGISTER_COUNT (MOD_READ_END)
#define HOLDING_REGISTER_COUNT (MOD_WRITE_END)
uint16_t input_registers[INPUT_REGISTER_COUNT * 2];
uint16_t holding_registers[HOLDING_REGISTER_COUNT];
APP_MODBUS_DATA appModbusData;

typedef union {
  float f;
  uint16_t regs[2];
} float_reg_t;

typedef union {
  float f;
  uint16_t regs[2];
} float_reg_u;

static float cal_ref_value = 0.0f; // Temp storage for reference value
static void update_live_registers(void);
static void process_modbus_request(uint8_t *request, uint16_t length);
static void set_holding_register(uint16_t address, uint16_t value);
static uint16_t calculate_crc16(const uint8_t *data, uint16_t length);

// Helper function to get float from BCD
static float get_val(RMS_TYPE type, int precision) {
  return (float)bcd_4byte_to_hex(VAFE.RMS[type]) / pow(10.0, precision);
}

// Helper function to show 0.0 for uninitialized max values
static float get_max_val_for_modbus(float val) {
  return (val == -FLT_MAX) ? 0.0f : val;
}

// Helper function for L-L voltage
static float calculate_ll_voltage(float v1, float a1_deg, float v2,
                                  float a2_deg) {
  float a1_rad = a1_deg * (M_PI / 180.0f);
  float a2_rad = a2_deg * (M_PI / 180.0f);
  float v1x = v1 * cosf(a1_rad), v1y = v1 * sinf(a1_rad);
  float v2x = v2 * cosf(a2_rad), v2y = v2 * sinf(a2_rad);
  float vll_x = v1x - v2x, vll_y = v1y - v2y;
  return sqrtf(vll_x * vll_x + vll_y * vll_y);
}

// Initializes holding registers to document defaults
static void initialize_holding_registers(void) {
  // --- Initialize Programming Parameters to Defaults (from doc) ---
  holding_registers[MOD_SYS_TYPE] = 3;       // 3p4w
  holding_registers[MOD_CT_PRIMARY] = 5;     // 5A
  holding_registers[MOD_CT_SECONDARY] = 5;   // 5A
  holding_registers[MOD_PT_PRIMARY] = 415;   // 415V
  holding_registers[MOD_PT_SECONDARY] = 415; // 415V
  holding_registers[MOD_DEVICE_ID] = 1;      // 1
  holding_registers[MOD_BAUD_RATE] = 2;      // 9600 (using 0-4 index)
  holding_registers[MOD_PARITY] = 0;         // None
  holding_registers[MOD_STOP_BIT] = 1;       // 1
  holding_registers[MOD_DEMAND_TYPE] = 0;    // Block
  holding_registers[MOD_INTERVAL_TIME] = 15; // 15 Min
  holding_registers[MOD_SUB_INTERVAL] = 1;   // 1 Min
  holding_registers[MOD_POLE] = 2;           // 2
  holding_registers[MOD_SLIP] = 0;           // 00.00
  holding_registers[MOD_VA_CALC] = 0;        // Arithmetic
  holding_registers[MOD_PULSE_CONST] = 3600; // 3600
  holding_registers[MOD_PULSE_UNIT] = 0;     // KWh (Imp)
  holding_registers[MOD_PASSWORD] = 1;       // 0001
  holding_registers[MOD_SCROLL] = 1;         // Manual (1, assuming 0=Auto)

  // Reset registers are write-only, initialize to 0
  holding_registers[MOD_RESET_ENERGY] = 0;
  holding_registers[MOD_RESET_HOUR] = 0;
  holding_registers[MOD_RESET_PFAIL] = 0;
  holding_registers[MOD_RESET_HILO] = 0;
  holding_registers[MOD_RESET_DEMAND] = 0;
  holding_registers[MOD_RESET_PARAMS] = 0;
  holding_registers[MOD_RESET_ALL] = 0;
}

void APP_MODBUS_Initialize(void) {
  appModbusData.state = APP_MODBUS_STATE_INIT;
  appModbusData.update_timer_ms = 0;
}

void APP_MODBUS_Tasks(void) {
  switch (appModbusData.state) {
  case APP_MODBUS_STATE_INIT:
    initialize_holding_registers(); // Load default values
    appModbusData.state = APP_MODBUS_STATE_LISTENING;
    break;
  case APP_MODBUS_STATE_LISTENING:
    if (appcom485Data.com.rxstatus == RX_COMPLETE) {
      process_modbus_request(appcom485Data.com.rx_buff,
                             appcom485Data.com.rxbufflen);
      APPCOMRS485_rxflush();
      appcom485Data.com.rxstatus = RX_IDEAL;
    }
    if (appModbusData.update_timer_ms == 0) {
      update_live_registers();
      appModbusData.update_timer_ms = 1000;
    }
    break;
  default:
    break;
  }
}

static void update_live_registers(void) {
  float_reg_t val;
  float v_a, v_b, v_c, angle_a, angle_b, angle_c;

  // Calculate Scaling Ratios ===
  float pt_ratio = 1.0f;
  if (appSettings.pt_secondary > 0) {
    pt_ratio = (float)appSettings.pt_primary / (float)appSettings.pt_secondary;
  }

  float ct_ratio = 1.0f;
  if (appSettings.ct_secondary > 0) {
    ct_ratio = (float)appSettings.ct_primary / (float)appSettings.ct_secondary;
  }

  float power_ratio = pt_ratio * ct_ratio;

  // --- Get raw values needed for calculations ---
  v_a = get_val(Ua, 4) * pt_ratio;
  v_b = get_val(Ub, 4) * pt_ratio;
  v_c = get_val(Uc, 4) * pt_ratio;
  angle_a = get_val(UangleA, 1);
  angle_b = get_val(UangleB, 1);
  angle_c = get_val(UangleC, 1);

  // --- Voltages L-N (30001 - 30007) ---
  val.f = v_a;
  input_registers[MOD_V1_LN] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_V1_LN + 1] = SWAP_BYTES(val.regs[0]);
  val.f = v_b;
  input_registers[MOD_V2_LN] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_V2_LN + 1] = SWAP_BYTES(val.regs[0]);
  val.f = v_c;
  input_registers[MOD_V3_LN] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_V3_LN + 1] = SWAP_BYTES(val.regs[0]);
  val.f = (v_a + v_b + v_c) / 3.0f;
  input_registers[MOD_VLN_AVG] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_VLN_AVG + 1] = SWAP_BYTES(val.regs[0]);

  // --- Voltages L-L (30009 - 30015) ---
  float v_ab = calculate_ll_voltage(v_a, angle_a, v_b, angle_b);
  float v_bc = calculate_ll_voltage(v_b, angle_b, v_c, angle_c);
  float v_ca = calculate_ll_voltage(v_c, angle_c, v_a, angle_a);
  val.f = v_ab;
  input_registers[MOD_V12_LL] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_V12_LL + 1] = SWAP_BYTES(val.regs[0]);
  val.f = v_bc;
  input_registers[MOD_V23_LL] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_V23_LL + 1] = SWAP_BYTES(val.regs[0]);
  val.f = v_ca;
  input_registers[MOD_V31_LL] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_V31_LL + 1] = SWAP_BYTES(val.regs[0]);
  val.f = (v_ab + v_bc + v_ca) / 3.0f;
  input_registers[MOD_VLL_AVG] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_VLL_AVG + 1] = SWAP_BYTES(val.regs[0]);

  // --- Currents (30017 - 30025) ---
  float i_a = get_val(Ia, 5) * ct_ratio;
  float i_b = get_val(Ib, 5) * ct_ratio;
  float i_c = get_val(Ic, 5) * ct_ratio;
  val.f = i_a;
  input_registers[MOD_I1] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_I1 + 1] = SWAP_BYTES(val.regs[0]);
  val.f = i_b;
  input_registers[MOD_I2] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_I2 + 1] = SWAP_BYTES(val.regs[0]);
  val.f = i_c;
  input_registers[MOD_I3] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_I3 + 1] = SWAP_BYTES(val.regs[0]);
  val.f = (i_a + i_b + i_c) / 3.0f;
  input_registers[MOD_I_AVG] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_I_AVG + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(In, 5) * ct_ratio;
  input_registers[MOD_IN] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_IN + 1] = SWAP_BYTES(val.regs[0]);

  // --- Freq & PF (30027 - 30035) ---
  val.f = get_val(Frq, 2);
  input_registers[MOD_FREQ] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_FREQ + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(PFa, 3);
  input_registers[MOD_PF1] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_PF1 + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(PFb, 3);
  input_registers[MOD_PF2] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_PF2 + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(PFc, 3);
  input_registers[MOD_PF3] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_PF3 + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(PFt, 3);
  input_registers[MOD_PF_AVG] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_PF_AVG + 1] = SWAP_BYTES(val.regs[0]);

  // --- Power (30037 - 30059) in W, VAR, VA ---
  val.f = get_val(Pa, 3) * power_ratio;
  input_registers[MOD_P1] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_P1 + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(Pb, 3) * power_ratio;
  input_registers[MOD_P2] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_P2 + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(Pc, 3) * power_ratio;
  input_registers[MOD_P3] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_P3 + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(Pt, 3) * power_ratio;
  input_registers[MOD_P_TOT] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_P_TOT + 1] = SWAP_BYTES(val.regs[0]);

  val.f = get_val(Qa, 3) * power_ratio;
  input_registers[MOD_Q1] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_Q1 + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(Qb, 3) * power_ratio;
  input_registers[MOD_Q2] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_Q2 + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(Qc, 3) * power_ratio;
  input_registers[MOD_Q3] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_Q3 + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(Qt, 3) * power_ratio;
  input_registers[MOD_Q_TOT] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_Q_TOT + 1] = SWAP_BYTES(val.regs[0]);

  val.f = get_val(Sa, 3) * power_ratio;
  input_registers[MOD_S1] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_S1 + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(Sb, 3) * power_ratio;
  input_registers[MOD_S2] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_S2 + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(Sc, 3) * power_ratio;
  input_registers[MOD_S3] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_S3 + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(SAt, 3) * power_ratio;
  input_registers[MOD_S_TOT] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_S_TOT + 1] = SWAP_BYTES(val.regs[0]);

  // --- THD (30067 - 30079) in % ---
  val.f = get_val(THDNUA, 4) * 100.0f;
  input_registers[MOD_V1_THD] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_V1_THD + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(THDNUB, 4) * 100.0f;
  input_registers[MOD_V2_THD] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_V2_THD + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(THDNUC, 4) * 100.0f;
  input_registers[MOD_V3_THD] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_V3_THD + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(THDNIA, 4) * 100.0f;
  input_registers[MOD_I1_THD] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_I1_THD + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(THDNIB, 4) * 100.0f;
  input_registers[MOD_I2_THD] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_I2_THD + 1] = SWAP_BYTES(val.regs[0]);
  val.f = get_val(THDNIC, 4) * 100.0f;
  input_registers[MOD_I3_THD] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_I3_THD + 1] = SWAP_BYTES(val.regs[0]);

  // --- Other (30091 - 30095) ---
  float v_ll_avg = (v_ab + v_bc + v_ca) / 3.0f;
  float max_v_dev_pct = 0.0f;
  if (v_ll_avg > 0) {
    float dev_ab_pct = (fabsf(v_ab - v_ll_avg) / v_ll_avg) * 100.0f;
    float dev_bc_pct = (fabsf(v_bc - v_ll_avg) / v_ll_avg) * 100.0f;
    float dev_ca_pct = (fabsf(v_ca - v_ll_avg) / v_ll_avg) * 100.0f;
    max_v_dev_pct = dev_ab_pct;
    if (dev_bc_pct > max_v_dev_pct)
      max_v_dev_pct = dev_bc_pct;
    if (dev_ca_pct > max_v_dev_pct)
      max_v_dev_pct = dev_ca_pct;
  }
  val.f = max_v_dev_pct;
  input_registers[MOD_V_UNBALANCE] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_V_UNBALANCE + 1] = SWAP_BYTES(val.regs[0]);

  float i_avg = (i_a + i_b + i_c) / 3.0f;
  float max_i_dev_pct = 0.0f;
  if (i_avg > 0) {
    float dev_a_pct = (fabsf(i_a - i_avg) / i_avg) * 100.0f;
    float dev_b_pct = (fabsf(i_b - i_avg) / i_avg) * 100.0f;
    float dev_c_pct = (fabsf(i_c - i_avg) / i_avg) * 100.0f;
    max_i_dev_pct = dev_a_pct;
    if (dev_b_pct > max_i_dev_pct)
      max_i_dev_pct = dev_b_pct;
    if (dev_c_pct > max_i_dev_pct)
      max_i_dev_pct = dev_c_pct;
  }
  val.f = max_i_dev_pct;
  input_registers[MOD_I_UNBALANCE] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_I_UNBALANCE + 1] = SWAP_BYTES(val.regs[0]);

  float freq = get_val(Frq, 2);
  uint16_t poles = holding_registers[MOD_POLE];

  // Prevent divide-by-zero, use default of 2 if poles not set
  if (poles == 0) {
    poles = 2;
  }

  // Slip is 0-9999 (for 0.00-99.99), convert to 0.0-0.9999
  float slip_percent = (float)holding_registers[MOD_SLIP] / 10000.0f;

  // Calculate RPM
  val.f = (120.0f * freq / (float)poles) * (1.0f - slip_percent);

  input_registers[MOD_RPM] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_RPM + 1] = SWAP_BYTES(val.regs[0]);
  // --- Energy (30151 - 30181) ---
  // VAFE.RMS[] is now a 32-bit binary accumulator. Convert to float.
  val.f =
      ((float)VAFE.RMS[P3_APenergyT] * AFE_LSB_TO_WH * power_ratio) / 1000.0f;
  input_registers[MOD_KWH_IMP] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_KWH_IMP + 1] = SWAP_BYTES(val.regs[0]);

  val.f =
      ((float)VAFE.RMS[P3_ANenergyT] * AFE_LSB_TO_WH * power_ratio) / 1000.0f;
  input_registers[MOD_KWH_EXP] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_KWH_EXP + 1] = SWAP_BYTES(val.regs[0]);

  float total_kvah =
      (((float)VAFE.RMS[P3_SenergyA] + (float)VAFE.RMS[P3_SenergyB] +
        (float)VAFE.RMS[P3_SenergyC]) *
       AFE_LSB_TO_WH * power_ratio) /
      1000.0f;

  val.f = total_kvah;
  input_registers[MOD_KVAH_IMP] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_KVAH_IMP + 1] = SWAP_BYTES(val.regs[0]);

  val.f = 0.0f; // No Export value from AFE for Apparent Energy
  input_registers[MOD_KVAH_EXP] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_KVAH_EXP + 1] = SWAP_BYTES(val.regs[0]);

  val.f =
      ((float)VAFE.RMS[P3_RPenergyT] * AFE_LSB_TO_WH * power_ratio) / 1000.0f;
  input_registers[MOD_KVARH_IMP] = SWAP_BYTES(val.regs[1]); // Total Import
  input_registers[MOD_KVARH_IMP + 1] = SWAP_BYTES(val.regs[0]);
  input_registers[MOD_KVARH_LAG_IMP] = SWAP_BYTES(val.regs[1]); // Lag Import
  input_registers[MOD_KVARH_LAG_IMP + 1] = SWAP_BYTES(val.regs[0]);

  val.f =
      ((float)VAFE.RMS[P3_RNenergyT] * AFE_LSB_TO_WH * power_ratio) / 1000.0f;
  input_registers[MOD_KVARH_CAP_IMP] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_KVARH_CAP_IMP + 1] = SWAP_BYTES(val.regs[0]);

  val.f = 0.0f; // AFE does not provide reactive export
  input_registers[MOD_KVARH_EXP] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_KVARH_EXP + 1] = SWAP_BYTES(val.regs[0]);
  input_registers[MOD_KVARH_LAG_EXP] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_KVARH_LAG_EXP + 1] = SWAP_BYTES(val.regs[0]);
  input_registers[MOD_KVARH_CAP_EXP] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_KVARH_CAP_EXP + 1] = SWAP_BYTES(val.regs[0]);

  // --- Individual Harmonics (30301 - 30489) ---
  // We will map H3-H17 and set H19-H31 to 0.0f.
  const uint16_t v_harm_afe_regs[3][15] = {
      // R-Phase (Vr) - 3rd, 5th, 7th, 9th, 11th, 13th, 15th, 17th, ... 31st
      {P3_AVHR3, P3_AVHR5, P3_AVHR7, P3_AVHR9, P3_AVHR11, P3_AVHR13, P3_AVHR15,
       P3_AVHR17, 0, 0, 0, 0, 0, 0, 0},
      // Y-Phase (Vy)
      {P3_BVHR3, P3_BVHR5, P3_BVHR7, P3_BVHR9, P3_BVHR11, P3_BVHR13, P3_BVHR15,
       P3_BVHR17, 0, 0, 0, 0, 0, 0, 0},
      // B-Phase (Vb)
      {P3_CVHR3, P3_CVHR5, P3_CVHR7, P3_CVHR9, P3_CVHR11, P3_CVHR13, P3_CVHR15,
       P3_CVHR17, 0, 0, 0, 0, 0, 0, 0}};

  const uint16_t i_harm_afe_regs[3][15] = {
      // R-Phase (Ir)
      {P3_AIHR3, P3_AIHR5, P3_AIHR7, P3_AIHR9, P3_AIHR11, P3_AIHR13, P3_AIHR15,
       P3_AIHR17, 0, 0, 0, 0, 0, 0, 0},
      // Y-Phase (Iy)
      {P3_BIHR3, P3_BIHR5, P3_BIHR7, P3_BIHR9, P3_BIHR11, P3_BIHR13, P3_BIHR15,
       P3_BIHR17, 0, 0, 0, 0, 0, 0, 0},
      // B-Phase (Ib)
      {P3_CIHR3, P3_CIHR5, P3_CIHR7, P3_CIHR9, P3_CIHR11, P3_CIHR13, P3_CIHR15,
       P3_CIHR17, 0, 0, 0, 0, 0, 0, 0}};

  const uint16_t v_modbus_starts[3] = {MOD_V_R_HARM_START, MOD_V_Y_HARM_START,
                                       MOD_V_B_HARM_START};
  const uint16_t i_modbus_starts[3] = {MOD_I_R_HARM_START, MOD_I_Y_HARM_START,
                                       MOD_I_B_HARM_START};

  // Populate Voltage Harmonics
  for (int phase = 0; phase < 3; phase++) {
    for (int harm_idx = 0; harm_idx < 15; harm_idx++) {
      uint16_t afe_reg = v_harm_afe_regs[phase][harm_idx];
      if (afe_reg != 0 && VAFE.RMS[afe_reg] != 0) { // Check if we read it
        val.f = (float)((int16_t)VAFE.RMS[afe_reg]) / 16384.0f * 100.0f;
      } else {
        val.f = 0.0f; // For harmonics 19-31 or if not read
      }
      input_registers[v_modbus_starts[phase] + (harm_idx * 2)] =
          SWAP_BYTES(val.regs[1]);
      input_registers[v_modbus_starts[phase] + (harm_idx * 2) + 1] =
          SWAP_BYTES(val.regs[0]);
    }
  }

  // Populate Current Harmonics
  for (int phase = 0; phase < 3; phase++) {
    for (int harm_idx = 0; harm_idx < 15; harm_idx++) {
      uint16_t afe_reg = i_harm_afe_regs[phase][harm_idx];
      if (afe_reg != 0 && VAFE.RMS[afe_reg] != 0) { // Check if we read it
        val.f = (float)((int16_t)VAFE.RMS[afe_reg]) / 16384.0f * 100.0f;
      } else {
        val.f = 0.0f; // For harmonics 19-31 or if not read
      }
      input_registers[i_modbus_starts[phase] + (harm_idx * 2)] =
          SWAP_BYTES(val.regs[1]);
      input_registers[i_modbus_starts[phase] + (harm_idx * 2) + 1] =
          SWAP_BYTES(val.regs[0]);
    }
  }

  // --- Demand (30601 - 30627) ---
  val.f = appDemandData.rising_kw;
  input_registers[MOD_RD_KWT] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_RD_KWT + 1] = SWAP_BYTES(val.regs[0]);

  val.f = get_max_val_for_modbus(appDemandData.peak_kw.max_val);
  input_registers[MOD_MD_KWT] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_MD_KWT + 1] = SWAP_BYTES(val.regs[0]);

  val.f = appDemandData.rising_kvar;
  input_registers[MOD_RD_KVART] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_RD_KVART + 1] = SWAP_BYTES(val.regs[0]);

  val.f = get_max_val_for_modbus(appDemandData.peak_kvar.max_val);
  input_registers[MOD_MD_KVART] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_MD_KVART + 1] = SWAP_BYTES(val.regs[0]);

  val.f = appDemandData.rising_kva;
  input_registers[MOD_RD_KVAT] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_RD_KVAT + 1] = SWAP_BYTES(val.regs[0]);

  val.f = get_max_val_for_modbus(appDemandData.peak_kva.max_val);
  input_registers[MOD_MD_KVAT] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_MD_KVAT + 1] = SWAP_BYTES(val.regs[0]);

  val.f = appDemandData.rising_i_avg;
  input_registers[MOD_RD_IAVG] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_RD_IAVG + 1] = SWAP_BYTES(val.regs[0]);

  val.f = get_max_val_for_modbus(appDemandData.peak_i_avg.max_val);
  input_registers[MOD_MD_IAVG] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_MD_IAVG + 1] = SWAP_BYTES(val.regs[0]);

  // --- Device Status (New Registers) ---
  // Note: These are 32-bit uints, but we'll send them as floats
  // as per the doc format (which uses float for everything).
  val.f = (float)deviceStatus.pwr_interrupts;
  input_registers[MOD_PWR_INTERRUPTS] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_PWR_INTERRUPTS + 1] = SWAP_BYTES(val.regs[0]);

  val.f = (float)deviceStatus.on_hours;
  input_registers[MOD_ON_HOUR] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_ON_HOUR + 1] = SWAP_BYTES(val.regs[0]);

  val.f = (float)deviceStatus.run_hours;
  input_registers[MOD_RUN_HOUR] = SWAP_BYTES(val.regs[1]);
  input_registers[MOD_RUN_HOUR + 1] = SWAP_BYTES(val.regs[0]);
}

static void process_modbus_request(uint8_t *request, uint16_t length) {
  if (length < 8)
    return;
  uint8_t slave_id = request[0];
  uint8_t func_code = request[1];
  uint16_t start_addr = (request[2] << 8) | request[3];
  uint16_t num_regs_or_val = (request[4] << 8) | request[5];
  uint8_t response[256];
  uint16_t response_len = 0;

  // Use the MOD_DEVICE_ID from holding registers for the check
  if (slave_id != holding_registers[MOD_DEVICE_ID])
    return;
  if (calculate_crc16(request, length - 2) !=
      ((request[length - 1] << 8) | request[length - 2]))
    return;

  switch (func_code) {
  case 0x03: // Read Holding Registers
    if (start_addr >= MOD_WRITE_END ||
        (start_addr + num_regs_or_val) > MOD_WRITE_END)
      break;
    response[0] = slave_id;
    response[1] = func_code;
    response[2] = num_regs_or_val * 2;
    // Copy 16-bit registers (num_regs_or_val * 2 bytes)
    for (int i = 0; i < num_regs_or_val; i++) {
      response[3 + (i * 2)] = (holding_registers[start_addr + i] >> 8) & 0xFF;
      response[4 + (i * 2)] = holding_registers[start_addr + i] & 0xFF;
    }
    response_len = 3 + (num_regs_or_val * 2);
    break;
  case 0x04: // Read Input Registers
    if (start_addr >= MOD_READ_END ||
        (start_addr + num_regs_or_val) > MOD_READ_END)
      break;
    response[0] = slave_id;
    response[1] = func_code;
    response[2] = num_regs_or_val * 2;
    // Note: input_registers are already byte-swapped floats, so memcpy is
    // correct
    memcpy(&response[3], &input_registers[start_addr], num_regs_or_val * 2);
    response_len = 3 + (num_regs_or_val * 2);
    break;
  case 0x06: // Write Single Holding Register
    if (start_addr >= MOD_WRITE_END)
      break;
    set_holding_register(start_addr, num_regs_or_val);
    // Echo the request back as the response
    memcpy(response, request, 8); // 8 bytes for a 0x06 request
    response_len = 8;
    break;
  case 0x10: // Write Multiple Holding Registers
  {
    // num_regs_or_val here holds the "Quantity of Registers"
    // request[6] is Byte Count

    // Safety check boundaries
    if (start_addr >= MOD_WRITE_END ||
        (start_addr + num_regs_or_val) > MOD_WRITE_END)
      break;

    // Loop through the data bytes and write to holding registers
    for (int i = 0; i < num_regs_or_val; i++) {
      // Data starts at byte 7. Each register is 2 bytes.
      uint16_t val = (request[7 + (i * 2)] << 8) | request[8 + (i * 2)];
      set_holding_register(start_addr + i, val);
    }

    // Response is an echo of ID, Function, Address, and Quantity (6 bytes
    // total)
    response[0] = slave_id;
    response[1] = func_code;
    response[2] = request[2]; // Start Address Hi
    response[3] = request[3]; // Start Address Lo
    response[4] = request[4]; // Quantity Hi
    response[5] = request[5]; // Quantity Lo
    response_len = 6;
  } break;
  }

  if (response_len > 0) {
    uint16_t crc = calculate_crc16(response, response_len);
    response[response_len++] = crc & 0xFF;
    response[response_len++] = (crc >> 8) & 0xFF;
    memcpy(appcom485Data.com.tx_buff, response, response_len);
    appcom485Data.com.txbufflen = response_len;
    APPCOM485_send_data();
  }
}

static void set_holding_register(uint16_t address, uint16_t value) {
  if (address >= MOD_WRITE_END)
    return;

  // ---------------------------------------------------------------------------
  // 1. Handle Reset Commands (Write '1' to trigger)
  // ---------------------------------------------------------------------------
  if (address >= MOD_RESET_ENERGY && address <= MOD_RESET_ALL) {
    if (value == 1) {
      switch (address) {
      case MOD_RESET_ENERGY:
        APPMETER_Reset_Energy();
        break;
      case MOD_RESET_HOUR:
        APP_STATUS_Reset_Hours();
        break;
      case MOD_RESET_PFAIL:
        APP_STATUS_Reset_PwrInterrupts();
        break;
      case MOD_RESET_HILO:
        APP_MINMAX_Reset();
        break;
      case MOD_RESET_DEMAND:
        APP_DEMAND_Reset();
        break;
      case MOD_RESET_PARAMS:
        // Reset all config to defaults
        // initialize_holding_registers(); // Uncomment if you want this
        break;
      case MOD_RESET_ALL:
        APPMETER_Reset_Energy();
        APP_STATUS_Reset_Hours();
        APP_STATUS_Reset_PwrInterrupts();
        APP_MINMAX_Reset();
        APP_DEMAND_Reset();
        // initialize_holding_registers();
        break;
      }
    }
    return; // Reset registers are action-only, don't store the '1'
  }

  // ---------------------------------------------------------------------------
  // 2. Handle Calibration Commands
  // ---------------------------------------------------------------------------
  if (address >= MOD_CAL_REF_VALUE_HI && address <= MOD_CAL_COMMAND) {
    switch (address) {
    case MOD_CAL_REF_VALUE_HI: // Register 26
      holding_registers[address] = value;
      break;

    case MOD_CAL_REF_VALUE_LO: // Register 27
      holding_registers[address] = value;

      // When Low Word is written, we reconstruct the full float
      {
        float_reg_u tmp;
        // Map registers to float union (PIC32 is Little Endian)
        // Reg 26 (HI) goes to regs[1], Reg 27 (LO) goes to regs[0]
        tmp.regs[1] = holding_registers[MOD_CAL_REF_VALUE_HI];
        tmp.regs[0] = holding_registers[MOD_CAL_REF_VALUE_LO];
        cal_ref_value = tmp.f;

        // Debug print (optional)
        // printf("Cal Ref Received: %f\n", cal_ref_value);
      }
      break;

    case MOD_CAL_COMMAND: // Register 28
      if (cal_ref_value > 0.0f) {
        switch (value) {
        // Voltage
        case 1:
          calibrate_PhaseAVrms(cal_ref_value);
          break; // R Phase
        case 3:
          calibrate_PhaseBVrms(cal_ref_value);
          break; // Y Phase
        case 5:
          calibrate_PhaseCVrms(cal_ref_value);
          break; // B Phase

        // Current
        case 2:
          calibrate_PhaseAIrms(cal_ref_value);
          break; // R Phase
        case 4:
          calibrate_PhaseBIrms(cal_ref_value);
          break; // Y Phase
        case 6:
          calibrate_PhaseCIrms(cal_ref_value);
          break; // B Phase

        default:
          break;
        }
      }
      cal_ref_value = 0.0f; // Reset safety
      break;
    }
    return; // Don't store command register permanently
  }

  // ---------------------------------------------------------------------------
  // 3. Handle Standard Parameter Storage
  // ---------------------------------------------------------------------------
  holding_registers[address] = value;

  // TODO: Add logic here to save specific settings to EEPROM immediately
  // e.g. if (address == MOD_CT_PRIMARY) APP_EEPROM_SaveSettings();
}

static uint16_t calculate_crc16(const uint8_t *data, uint16_t length) {
  uint16_t crc = 0xFFFF;
  for (uint16_t i = 0; i < length; i++) {
    crc ^= data[i];
    for (int j = 0; j < 8; j++) {
      if (crc & 0x0001)
        crc = (crc >> 1) ^ 0xA001;
      else
        crc = (crc >> 1);
    }
  }
  return crc;
}