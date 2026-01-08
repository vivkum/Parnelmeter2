#include "app_minmax.h"
#include "app_modbus.h"            // For reading input_registers[]
#include "apprtc.h"                // For getting current time
#include "at90e_xx/at90e_xx.h"     // Required for VAFE.RMS
#include "meter_math/meter_math.h" // Required for bcd_to_float
#include <float.h>                 // For FLT_MAX
#include <math.h>                  // For fabsf
#include <string.h>                // For memcpy

// --- Global Data ---
AppMinMax_Data_t appMinMaxData;

// --- Private Helper Functions ---

// Helper macro to swap the high and low bytes of a 16-bit word
#define SWAP_BYTES(val) (((val) >> 8) | ((val) << 8))

// Union to easily convert 16-bit registers to a 32-bit float
typedef union {
  float f;
  uint16_t regs[2];
} float_reg_t;

// Helper function to read a float from the Modbus input registers
static float get_modbus_float(uint16_t reg_address) {
  float_reg_t val;
  val.regs[1] = SWAP_BYTES(input_registers[reg_address]);
  val.regs[0] = SWAP_BYTES(input_registers[reg_address + 1]);
  return val.f;
}

// Resets a single entry to default
static void reset_entry(MinMaxEntry_t *entry) {
  entry->min_val = FLT_MAX;  // Set min to highest possible value
  entry->max_val = -FLT_MAX; // Set max to lowest possible value
  memset(&entry->min_time, 0, sizeof(RTC_TIME));
  memset(&entry->min_date, 0, sizeof(RTC_DATE));
  memset(&entry->max_time, 0, sizeof(RTC_TIME));
  memset(&entry->max_date, 0, sizeof(RTC_DATE));
}

// Checks a live value against a stored entry and updates if needed
static void check_entry(float live_value, MinMaxEntry_t *entry, RTC_TIME *time,
                        RTC_DATE *date) {
  // Don't log "0.0" as a minimum, unless it's for Unbalance or THD
  // (e.g., a 0Hz frequency or 0V voltage is an error, not a "min")
  if (live_value == 0.0f) {
    // Check if the parameter is one that can be zero
    if (entry != &appMinMaxData.unb_v_ll && entry != &appMinMaxData.unb_i &&
        entry != &appMinMaxData.thd_vln[0] &&
        entry != &appMinMaxData.thd_i[0]) {
      return; // Skip 0.0 values for most parameters
    }
  }

  // Check for new Max
  if (live_value > entry->max_val) {
    entry->max_val = live_value;
    entry->max_time = *time;
    entry->max_date = *date;
    // TODO: Request NVM save here
  }

  // Check for new Min
  if (live_value < entry->min_val) {
    entry->min_val = live_value;
    entry->min_time = *time;
    entry->min_date = *date;
    // TODO: Request NVM save here
  }
}

// --- Public Functions ---

/**
 * @brief Resets all Min/Max values back to defaults.
 */
void APP_MINMAX_Reset(void) {
  int i;
  for (i = 0; i < 4; i++)
    reset_entry(&appMinMaxData.v_ln[i]);
  for (i = 0; i < 4; i++)
    reset_entry(&appMinMaxData.v_ll[i]);
  for (i = 0; i < 4; i++)
    reset_entry(&appMinMaxData.i_line[i]);
  for (int i = 0; i < 4; i++)
    reset_entry(&appMinMaxData.thd_vll[i]); // Reset THD V-LL
  reset_entry(&appMinMaxData.i_neutral);
  reset_entry(&appMinMaxData.freq);
  for (i = 0; i < 4; i++)
    reset_entry(&appMinMaxData.pf[i]);
  for (i = 0; i < 4; i++)
    reset_entry(&appMinMaxData.dpf[i]);
  for (i = 0; i < 4; i++)
    reset_entry(&appMinMaxData.kw[i]);
  for (i = 0; i < 4; i++)
    reset_entry(&appMinMaxData.kvar[i]);
  for (i = 0; i < 4; i++)
    reset_entry(&appMinMaxData.kva[i]);
  for (i = 0; i < 4; i++)
    reset_entry(&appMinMaxData.thd_vln[i]);
  for (i = 0; i < 4; i++)
    reset_entry(&appMinMaxData.thd_i[i]);
  reset_entry(&appMinMaxData.unb_v_ll); // Renamed for clarity
  reset_entry(&appMinMaxData.unb_v_ln); // Reset V-LN Unb
}

/**
 * @brief Initializes all Min/Max values to their defaults.
 */
void APP_MINMAX_Initialize(void) {
  // On first boot (without NVM), reset everything.
  APP_MINMAX_Reset();

  // TODO: In the future, this function will load from NVM.
}

/**
 * @brief Main Min/Max task (called every 1 second).
 */
void APP_MINMAX_Tasks(void) {
  // This task is driven by the 1-second tick
  if (!apprtcData.time_update_required) {
    return; // Not a new second yet
  }

  // Get the current timestamp once
  RTC_TIME current_time;
  RTC_DATE current_date;
  APPRTC_GetTime(&current_time);
  APPRTC_GetDate(&current_date);

  // --- Go through all parameters and check them ---

  // Page 55: Voltage L-N
  check_entry(get_modbus_float(MOD_V1_LN), &appMinMaxData.v_ln[0],
              &current_time, &current_date);
  check_entry(get_modbus_float(MOD_V2_LN), &appMinMaxData.v_ln[1],
              &current_time, &current_date);
  check_entry(get_modbus_float(MOD_V3_LN), &appMinMaxData.v_ln[2],
              &current_time, &current_date);
  check_entry(get_modbus_float(MOD_VLN_AVG), &appMinMaxData.v_ln[3],
              &current_time, &current_date);

  // Page 56: Voltage L-L
  check_entry(get_modbus_float(MOD_V12_LL), &appMinMaxData.v_ll[0],
              &current_time, &current_date);
  check_entry(get_modbus_float(MOD_V23_LL), &appMinMaxData.v_ll[1],
              &current_time, &current_date);
  check_entry(get_modbus_float(MOD_V31_LL), &appMinMaxData.v_ll[2],
              &current_time, &current_date);
  check_entry(get_modbus_float(MOD_VLL_AVG), &appMinMaxData.v_ll[3],
              &current_time, &current_date);

  // Page 57: Current
  check_entry(get_modbus_float(MOD_I1), &appMinMaxData.i_line[0], &current_time,
              &current_date);
  check_entry(get_modbus_float(MOD_I2), &appMinMaxData.i_line[1], &current_time,
              &current_date);
  check_entry(get_modbus_float(MOD_I3), &appMinMaxData.i_line[2], &current_time,
              &current_date);
  check_entry(get_modbus_float(MOD_I_AVG), &appMinMaxData.i_line[3],
              &current_time, &current_date);

  // Page 58: Neutral Current
  check_entry(get_modbus_float(MOD_IN), &appMinMaxData.i_neutral, &current_time,
              &current_date);

  // Page 59: Frequency
  check_entry(get_modbus_float(MOD_FREQ), &appMinMaxData.freq, &current_time,
              &current_date);

  // Page 60: Power Factor
  check_entry(get_modbus_float(MOD_PF1), &appMinMaxData.pf[0], &current_time,
              &current_date);
  check_entry(get_modbus_float(MOD_PF2), &appMinMaxData.pf[1], &current_time,
              &current_date);
  check_entry(get_modbus_float(MOD_PF3), &appMinMaxData.pf[2], &current_time,
              &current_date);
  check_entry(get_modbus_float(MOD_PF_AVG), &appMinMaxData.pf[3], &current_time,
              &current_date);

  // --- Page 60: Displacement Power Factor (DPF) ---
  // Logic: DPF = cos(Phase Angle). Angle is in VAFE.RMS[Pha/b/c]

  float angle_a = BCD_to_FLOAT(VAFE.RMS[Pha], 1);
  float angle_b = BCD_to_FLOAT(VAFE.RMS[Phb], 1);
  float angle_c = BCD_to_FLOAT(VAFE.RMS[Phc], 1);

  float dpf_a = cosf(angle_a * (M_PI / 180.0f));
  float dpf_b = cosf(angle_b * (M_PI / 180.0f));
  float dpf_c = cosf(angle_c * (M_PI / 180.0f));

  // Calculate Avg DPF
  float dpf_avg = (fabsf(dpf_a) + fabsf(dpf_b) + fabsf(dpf_c)) / 3.0f;

  check_entry(dpf_a, &appMinMaxData.dpf[0], &current_time, &current_date);
  check_entry(dpf_b, &appMinMaxData.dpf[1], &current_time, &current_date);
  check_entry(dpf_c, &appMinMaxData.dpf[2], &current_time, &current_date);
  check_entry(dpf_avg, &appMinMaxData.dpf[3], &current_time, &current_date);

  // --- Page 61: Power (Now mapped for per-phase) ---
  // KW
  check_entry(get_modbus_float(MOD_P1), &appMinMaxData.kw[0], &current_time,
              &current_date);
  check_entry(get_modbus_float(MOD_P2), &appMinMaxData.kw[1], &current_time,
              &current_date);
  check_entry(get_modbus_float(MOD_P3), &appMinMaxData.kw[2], &current_time,
              &current_date);
  check_entry(get_modbus_float(MOD_P_TOT), &appMinMaxData.kw[3], &current_time,
              &current_date);

  // KVAR
  check_entry(get_modbus_float(MOD_Q1), &appMinMaxData.kvar[0], &current_time,
              &current_date);
  check_entry(get_modbus_float(MOD_Q2), &appMinMaxData.kvar[1], &current_time,
              &current_date);
  check_entry(get_modbus_float(MOD_Q3), &appMinMaxData.kvar[2], &current_time,
              &current_date);
  check_entry(get_modbus_float(MOD_Q_TOT), &appMinMaxData.kvar[3],
              &current_time, &current_date);

  // KVA
  check_entry(get_modbus_float(MOD_S1), &appMinMaxData.kva[0], &current_time,
              &current_date);
  check_entry(get_modbus_float(MOD_S2), &appMinMaxData.kva[1], &current_time,
              &current_date);
  check_entry(get_modbus_float(MOD_S3), &appMinMaxData.kva[2], &current_time,
              &current_date);
  check_entry(get_modbus_float(MOD_S_TOT), &appMinMaxData.kva[3], &current_time,
              &current_date);

  // --- Page 62: THD ---
  // V-LN (Existing)
  check_entry(get_modbus_float(MOD_V1_THD), &appMinMaxData.thd_vln[0],
              &current_time, &current_date);
  check_entry(get_modbus_float(MOD_V2_THD), &appMinMaxData.thd_vln[1],
              &current_time, &current_date);
  check_entry(get_modbus_float(MOD_V3_THD), &appMinMaxData.thd_vln[2],
              &current_time, &current_date);

  // V-LL (New - Placeholder as AFE doesn't natively provide V-LL THD)
  // We record 0.0f or map V-LN if approximation is desired. Using 0.0f for
  // accuracy.
  check_entry(0.0f, &appMinMaxData.thd_vll[0], &current_time, &current_date);
  check_entry(0.0f, &appMinMaxData.thd_vll[1], &current_time, &current_date);
  check_entry(0.0f, &appMinMaxData.thd_vll[2], &current_time, &current_date);

  // Current (Existing)
  check_entry(get_modbus_float(MOD_I1_THD), &appMinMaxData.thd_i[0],
              &current_time, &current_date);
  check_entry(get_modbus_float(MOD_I2_THD), &appMinMaxData.thd_i[1],
              &current_time, &current_date);
  check_entry(get_modbus_float(MOD_I3_THD), &appMinMaxData.thd_i[2],
              &current_time, &current_date);

  // --- Page 63: Unbalance ---

  // 1. V-LL Unbalance (From Modbus/AFE)
  check_entry(get_modbus_float(MOD_V_UNBALANCE), &appMinMaxData.unb_v_ll,
              &current_time, &current_date);

  // 2. V-LN Unbalance (Manual Calculation)
  float v_a = get_modbus_float(MOD_V1_LN);
  float v_b = get_modbus_float(MOD_V2_LN);
  float v_c = get_modbus_float(MOD_V3_LN);
  float v_avg = (v_a + v_b + v_c) / 3.0f;

  if (v_avg > 0.0f) {
    float max_dev = fabsf(v_a - v_avg);
    float dev_b = fabsf(v_b - v_avg);
    float dev_c = fabsf(v_c - v_avg);
    if (dev_b > max_dev)
      max_dev = dev_b;
    if (dev_c > max_dev)
      max_dev = dev_c;

    float unb_ln_val = (max_dev / v_avg) * 100.0f;
    check_entry(unb_ln_val, &appMinMaxData.unb_v_ln, &current_time,
                &current_date);
  }

  // 3. Current Unbalance (From Modbus/AFE)
  check_entry(get_modbus_float(MOD_I_UNBALANCE), &appMinMaxData.unb_i,
              &current_time, &current_date);
}