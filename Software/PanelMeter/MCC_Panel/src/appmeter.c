/*******************************************************************************
  MPLAB Harmony Application Source File

  Company:
    Microchip Technology Inc.

  File Name:
    appmeter.c

  Summary:
    This file contains the source code for the MPLAB Harmony application.

  Description:
    This file contains the source code for the MPLAB Harmony application.  It
    implements the logic of the application's state machine and it may call
    API routines of other MPLAB Harmony modules in the system, such as drivers,
    system services, and middleware.  However, it does not call any of the
    system interfaces (such as the "Initialize" and "Tasks" functions) of any of
    the modules in the system or make any assumptions about when those functions
    are called.  That is the responsibility of the configuration-specific system
    files.
 *******************************************************************************/

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************
#include "appmeter.h"
#include "appcom485.h"
#include "applcd.h"
#include "at90e_xx/AT90E_xx.h"
#include "at90e_xx/at90e_xx.h"
#include "definitions.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// *****************************************************************************
// *****************************************************************************
// Section: Global Data Definitions
// *****************************************************************************
// *****************************************************************************

// *****************************************************************************
/* Application Data

  Summary:
    Holds application data

  Description:
    This structure holds the application's data.

  Remarks:
    This structure should be initialized by the APPMETER_Initialize function.

    Application strings and buffers are be defined outside this structure.
*/

APPMETER_DATA appmeterData;

// *****************************************************************************
// *****************************************************************************
// Section: Application Callback Functions
// *****************************************************************************
// *****************************************************************************

/* TODO:  Add any necessary callback functions.
 */

// *****************************************************************************
// *****************************************************************************
// Section: Application Local Functions
// *****************************************************************************
// *****************************************************************************

// This array defines the sequence of measurements to be read from the AFE.
// The service task will cycle through this list continuously.
static const uint16_t measurement_sequence[] = {
    // Voltages
    Ua, Ub, Uc, UangleA, UangleB, UangleC,
    // Currents
    Ia, Ib, Ic, In,
    // Power Totals
    Pt, Qt, SAt, PFt,
    // Per-Phase Power
    Pa, Pb, Pc, Qa, Qb, Qc, Sa, Sb, Sc,
    // Per-Phase Power Factor and Angle
    PFa, PFb, PFc, Pha, Phb, Phc,
    // Frequency
    Frq,
    // THD
    THDNUA, THDNUB, THDNUC, THDNIA, THDNIB, THDNIC,
    // AFE registers for V-LN Harmonics (H3 to H17)
    P3_AVHR3, P3_BVHR3, P3_CVHR3,    // H3
    P3_AVHR5, P3_BVHR5, P3_CVHR5,    // H5
    P3_AVHR7, P3_BVHR7, P3_CVHR7,    // H7
    P3_AVHR9, P3_BVHR9, P3_CVHR9,    // H9
    P3_AVHR11, P3_BVHR11, P3_CVHR11, // H11
    P3_AVHR13, P3_BVHR13, P3_CVHR13, // H13
    P3_AVHR15, P3_BVHR15, P3_CVHR15, // H15
    P3_AVHR17, P3_BVHR17, P3_CVHR17, // H17
    // // AFE registers for Current Harmonics (H3 to H17)
    P3_AIHR3, P3_BIHR3, P3_CIHR3, // H3
    P3_AIHR5, P3_BIHR5, P3_CIHR5, // H5
    P3_AIHR7, P3_BIHR7, P3_CIHR7, // H7
    P3_AIHR9, P3_BIHR9, P3_CIHR9, // H9
    // The AFE (AT90E36A) is not configured to calculate harmonics H11-H17.
    // Reading these unconfigured registers causes Read_AFE_1Reg()
    // to block in an infinite SPI wait loop (while(spi_check_trx()==0);).
    // This stall freezes the entire APPMETER_Tasks loop, which in turn
    // starves APP_MODBUS_Tasks and breaks all Modbus communication.
    //
    // Commented out until harmonics are properly configured in the AFE.
    //
    // P3_AIHR11, P3_BIHR11, P3_CIHR11, // H11
    // P3_AIHR13, P3_BIHR13, P3_CIHR13, // H13
    // P3_AIHR15, P3_BIHR15, P3_CIHR15, // H15
    // P3_AIHR17, P3_BIHR17, P3_CIHR17, // H17
};

#define MEASUREMENT_SEQUENCE_SIZE                                              \
  (sizeof(measurement_sequence) / sizeof(uint16_t))
static uint8_t current_measurement_index = 0;

/* TODO:  Add any necessary local functions.
 */

// *****************************************************************************
// *****************************************************************************
// Section: Application Initialization and State Machine Functions
// *****************************************************************************
// *****************************************************************************

/*******************************************************************************
  Function:
    void APPMETER_Initialize ( void )

  Remarks:
    See prototype in appmeter.h.
 */

void APPMETER_Initialize(void) {
  /* Place the App state machine in its initial state. */
  appmeterData.state = APPMETER_STATE_INIT;
  APPMETER_Energy_timer_set(1000);
  /* TODO: Initialize your application's state machine and other
   * parameters.
   */
}

/******************************************************************************
  Function:
    void APPMETER_Tasks ( void )

  Remarks:
    See prototype in appmeter.h.
 */

void APPMETER_Tasks(void) {

  /* Check the application's current state. */
  switch (appmeterData.state) {
  /* Application's initial state. */
  case APPMETER_STATE_INIT: {
    bool appInitialized = true;

    if (appInitialized) {
      spi_reg_callback();

      appmeterData.state = APPMETER_STATE_INITMETERING;
    }
    break;
  }

  case APPMETER_STATE_INITMETERING: {
    if (Identify_atm90e36a()) {
      // Once the chip is identified and initialized, move to loading
      // calibration data from non-volatile memory.
      appmeterData.state = APPMETER_STATE_LOADCAL;
    }
    // If identification fails, this state will be retried.
    break;
  }
  case APPMETER_STATE_LOADCAL: {
    // TODO: Implement loading of calibration parameters from EEPROM
    // For now, we will assume default calibration and proceed.
    appmeterData.state = APPMETER_STATE_SERVICE_TASKS;
    APPMETER_Reset_Energy();
    break;
  }

  case APPMETER_STATE_SERVICE_TASKS: {
    // This is the main operational state. It continuously cycles through
    // the measurement_sequence array, reading one parameter per call.

    // Get the parameter type for the current cycle.
    uint16_t param_to_read = measurement_sequence[current_measurement_index];

    if (param_to_read <
        0x80) // It's a regular, processed value (Voltage, Current, etc.)
    {
      Measure_RMS(&VAFE.RMS[param_to_read], (RMS_TYPE)param_to_read);
    } else // It's a direct-read energy register
    {
      VAFE.RMS[param_to_read] = Read_AFE_1Reg(param_to_read);
    }

    // Advance the index to the next parameter for the next cycle.
    current_measurement_index++;
    // If we have reached the end of the sequence, wrap back to the beginning.
    if (current_measurement_index >= MEASUREMENT_SEQUENCE_SIZE) {
      current_measurement_index = 0;
    }

    APPMETER_ReadEnergy();

    break;
  }

  /* TODO: implement your application state machine.*/

  /* The default state should never be executed. */
  default: {
    /* TODO: Handle error in application's state machine. */
    break;
  }
  }
}

void APPMETER_read_registers(void) {
  uint8_t i;
  uint16_t rddata[AFE90E3x_modify_reg_NumMax];

  for (uint8_t i = 0; i < AFE90E3x_modify_reg_NumMax; i++) {
    rddata[i] = Read_AFE_1Reg(afe90e3x_modify_reg_adr_tbl[i]);
  }
  for (i = 0; i < AFE90E3x_modify_reg_NumMax; i++) {
    // appcom485Data.com.txbufflen = sprintf((char
    // *)appcom485Data.com.tx_buff,"ADDR=0x%x%x = 0x%x%x\n",
    //         (uint8_t)(afe90e3x_modify_reg_adr_tbl[i]>>8),(uint8_t)afe90e3x_modify_reg_adr_tbl[i],
    //         (uint8_t)(rddata[i]>>8),(uint8_t)rddata[i]);
    // APPCOM485_send_data();
    appcom485Data.com.txbufflen =
        sprintf((char *)appcom485Data.com.tx_buff, "0x%02x%02x\n",
                (uint8_t)(rddata[i] >> 8), (uint8_t)rddata[i]);
    APPCOM485_send_data();
  }
}

void APPMETER_read_RMS(void) {

  appcom485Data.com.txbufflen =
      sprintf((char *)appcom485Data.com.tx_buff, "V=%lu\n", VAFE.RMS[Ua]);

  APPCOM485_send_data();

  appcom485Data.com.txbufflen =
      sprintf((char *)appcom485Data.com.tx_buff, "I=%lu\n", VAFE.RMS[Ia]);

  APPCOM485_send_data();
}

void APPMETER_Energy_timer_set(uint32_t energy_time) {
  appmeterData.energy.energy_time_cntr = energy_time;
}

void APPMETER_Energy_timer(void) {
  if (appmeterData.energy.energy_time_cntr > 0) {
    appmeterData.energy.energy_time_cntr--;
  }
}

void APPMETER_Reset_Energy(void) {
  // Clear all 13 of our software accumulators in VAFE.RMS[]
  VAFE.RMS[P3_APenergyT] = 0;
  VAFE.RMS[P3_ANenergyT] = 0;
  VAFE.RMS[P3_RPenergyT] = 0;
  VAFE.RMS[P3_RNenergyT] = 0;
  VAFE.RMS[P3_SenergyA] = 0;
  VAFE.RMS[P3_SenergyB] = 0;
  VAFE.RMS[P3_SenergyC] = 0;
  VAFE.RMS[P3_APenergyA] = 0;
  VAFE.RMS[P3_APenergyB] = 0;
  VAFE.RMS[P3_APenergyC] = 0;
  VAFE.RMS[P3_ANenergyA] = 0;
  VAFE.RMS[P3_ANenergyB] = 0;
  VAFE.RMS[P3_ANenergyC] = 0;

  // Perform one final read on all registers to clear them in the AFE
  Read_AFE_1Reg(P3_APenergyT);
  Read_AFE_1Reg(P3_ANenergyT);
  Read_AFE_1Reg(P3_RPenergyT);
  Read_AFE_1Reg(P3_RNenergyT);
  Read_AFE_1Reg(P3_SenergyA);
  Read_AFE_1Reg(P3_SenergyB);
  Read_AFE_1Reg(P3_SenergyC);
  Read_AFE_1Reg(P3_APenergyA);
  Read_AFE_1Reg(P3_APenergyB);
  Read_AFE_1Reg(P3_APenergyC);
  Read_AFE_1Reg(P3_ANenergyA);
  Read_AFE_1Reg(P3_ANenergyB);
  Read_AFE_1Reg(P3_ANenergyC);
}

void APPMETER_Energy_acc(uint32_t ReadEnergy) {
  appmeterData.energy.energy_phaseA += ReadEnergy;
}

// TODO: Replace 'false' with actual PIN read (e.g.,
// PLIB_PORT_PinGet(DIGITAL_INPUT_PIN))
#define IS_DG_MODE_ON() (false)

void APPMETER_ReadEnergy(void) {

  // Only run if the 1-second timer has elapsed
  if (appmeterData.energy.energy_time_cntr == 0) {

    // Read raw energy deltas from AFE
    // Note: We read them into temporary vars first to decide where they go
    uint32_t delta_ap_t = Read_AFE_1Reg(P3_APenergyT);
    uint32_t delta_an_t = Read_AFE_1Reg(P3_ANenergyT);
    uint32_t delta_rp_t = Read_AFE_1Reg(P3_RPenergyT); // Lag/Inductive
    uint32_t delta_rn_t = Read_AFE_1Reg(P3_RNenergyT); // Lead/Capacitive

    uint32_t delta_sa = Read_AFE_1Reg(P3_SenergyA);
    uint32_t delta_sb = Read_AFE_1Reg(P3_SenergyB);
    uint32_t delta_sc = Read_AFE_1Reg(P3_SenergyC);
    uint32_t delta_s_total = delta_sa + delta_sb + delta_sc;

    // --- DG / MAINS Logic ---
    if (IS_DG_MODE_ON()) {
      // Accumulate into DG Counters
      appmeterData.energy.dg_active_imp += delta_ap_t;
      appmeterData.energy.dg_active_exp += delta_an_t;
      appmeterData.energy.dg_reactive_ind += delta_rp_t;
      appmeterData.energy.dg_reactive_cap += delta_rn_t;
      appmeterData.energy.dg_apparent += delta_s_total;
    } else {
      // Accumulate into Grid (Mains) Counters (Existing Logic)
      // Note: Using the standard accumulators defined in VAFE.RMS

      // Active
      if (VAFE.sagstatus.BIT.PTDir == 0) // Importing
        VAFE.RMS[P3_APenergyT] += delta_ap_t;
      else // Exporting
        VAFE.RMS[P3_ANenergyT] += delta_an_t;

      // Reactive
      if (VAFE.sagstatus.BIT.QTDir == 0) // Lagging
        VAFE.RMS[P3_RPenergyT] += delta_rp_t;
      else // Leading
        VAFE.RMS[P3_RNenergyT] += delta_rn_t;

      // Apparent
      VAFE.RMS[P3_SenergyA] += delta_sa;
      VAFE.RMS[P3_SenergyB] += delta_sb;
      VAFE.RMS[P3_SenergyC] += delta_sc;
    }

    // Clear unused per-phase active/reactive registers to prevent overflow in
    // AFE
    Read_AFE_1Reg(P3_APenergyA);
    Read_AFE_1Reg(P3_APenergyB);
    Read_AFE_1Reg(P3_APenergyC);
    Read_AFE_1Reg(P3_ANenergyA);
    Read_AFE_1Reg(P3_ANenergyB);
    Read_AFE_1Reg(P3_ANenergyC);

    // Reset timer
    APPMETER_Energy_timer_set(1000);
  }
}
// wh
uint32_t Calculate_Energywh(void) {
  uint32_t energy_wh;
  float tf;

  tf = (float)appmeterData.energy.energy_phaseA;

  energy_wh = (uint32_t)(tf * 0.3125);
  return energy_wh;
}

uint32_t calibrate_PhaseAVrms(float ref_voltage) {
  uint32_t gain;
  uint64_t val, vallsb; // k = ref_voltage;
  float lsb, m, k;

  k = ref_voltage; // 1 LSB=0.01V/256
  val = (uint64_t)Rd_Measure_Parameter(P3_UrmsA, P3_UrmsALSB);
  val += (uint64_t)Rd_Measure_Parameter(P3_UrmsA, P3_UrmsALSB);
  val += (uint64_t)Rd_Measure_Parameter(P3_UrmsA, P3_UrmsALSB);
  val += (uint64_t)Rd_Measure_Parameter(P3_UrmsA, P3_UrmsALSB);
  val = val >> 10;

  appcom485Data.com.txbufflen =
      sprintf((char *)appcom485Data.com.tx_buff, "VRSMSA REG=0x%x%x%x%x\n",
              (uint8_t)(val >> 24 & 0xFF), (uint8_t)(val >> 16 & 0xFF),
              (uint8_t)(val >> 8 & 0xFF), (uint8_t)(val & 0xFF));
  APPCOM485_send_data();

  appcom485Data.com.txbufflen =
      sprintf((char *)appcom485Data.com.tx_buff, "VRSMSA DEC=%llu\n", val);
  APPCOM485_send_data();

  vallsb = val & 0xFF;
  val = val >> 8;

  lsb = (float)vallsb * (0.01 / 256);

  // val =Calculate_V_I_Mul_Scal(val,afe_modify.conf.u_scale);

  m = (float)val;
  m = m * 0.01;
  m = m + lsb; // measured voltage

  appcom485Data.com.txbufflen =
      sprintf((char *)appcom485Data.com.tx_buff, "REF VRSMS=%lu\n",
              (uint32_t)(k * 1000));
  APPCOM485_send_data();

  appcom485Data.com.txbufflen =
      sprintf((char *)appcom485Data.com.tx_buff, "Measured VRSM = %lu\n",
              (uint32_t)(m * 1000));
  APPCOM485_send_data();

  gain = Read_AFE_1Reg((uint16_t)P3_UGainA);
  // m=(uint64_t)k;
  m = ((k * gain) / m);
  gain = (uint32_t)(m);

  appcom485Data.com.txbufflen = sprintf((char *)appcom485Data.com.tx_buff,
                                        "CALCULATED GAIN= %lu\n", gain);
  APPCOM485_send_data();

  if (gain > 0xffff) {
    APPCOM485_print_data("GAIN is out of Range\n");

    return 0;
  }

  if (Write_Calibration_Reg(P3_UGainA, gain) == 2) {
    return (2); // write error
  }
  return 1;
}

uint32_t calibrate_PhaseAIrms(float ref_voltage) {
  uint32_t gain;
  uint64_t val, vallsb; // k = ref_voltage;
  float lsb, m, k;

  k = ref_voltage; // 1 LSB=0.01V/256
  val = (uint64_t)Rd_Measure_Parameter(P3_IrmsA, P3_IrmsALSB);
  val += (uint64_t)Rd_Measure_Parameter(P3_IrmsA, P3_IrmsALSB);
  val += (uint64_t)Rd_Measure_Parameter(P3_IrmsA, P3_IrmsALSB);
  val += (uint64_t)Rd_Measure_Parameter(P3_IrmsA, P3_IrmsALSB);
  val = val >> 10;

  appcom485Data.com.txbufflen =
      sprintf((char *)appcom485Data.com.tx_buff, "VRSMSA REG=0x%x%x%x%x\n",
              (uint8_t)(val >> 24 & 0xFF), (uint8_t)(val >> 16 & 0xFF),
              (uint8_t)(val >> 8 & 0xFF), (uint8_t)(val & 0xFF));
  APPCOM485_send_data();

  vallsb = val & 0xFF;
  val = val >> 8;

  lsb = (float)vallsb * (0.001 / 256);

  // val =Calculate_V_I_Mul_Scal(val,afe_modify.conf.u_scale);

  m = (float)val;
  m = m * 0.001;
  m = m + lsb; // measured voltage

  appcom485Data.com.txbufflen =
      sprintf((char *)appcom485Data.com.tx_buff, "REF IRMSA=%lu\n",
              (uint32_t)(k * 1000));
  APPCOM485_send_data();

  appcom485Data.com.txbufflen =
      sprintf((char *)appcom485Data.com.tx_buff, "Measured IRMSA = %lu\n",
              (uint32_t)(m * 1000));
  APPCOM485_send_data();

  gain = Read_AFE_1Reg((uint16_t)P3_IGainA);
  // m=(uint64_t)k;
  m = ((k * gain) / m);
  gain = (uint32_t)(m);

  appcom485Data.com.txbufflen = sprintf((char *)appcom485Data.com.tx_buff,
                                        "CALCULATED GAIN= %lu\n", gain);
  APPCOM485_send_data();

  if (gain > 0xffff) {
    APPCOM485_print_data("GAIN is out of Range\n");

    return 0;
  }

  if (Write_Calibration_Reg(P3_IGainA, gain) == 2) {
    return (2); // write error
  }
  return 1;
}

// [In appmeter.c]

// -----------------------------------------------------------------------------
// VOLTAGE CALIBRATION FUNCTIONS
// -----------------------------------------------------------------------------

uint32_t calibrate_PhaseBVrms(float ref_voltage) {
  uint32_t gain;
  uint64_t val, vallsb;
  float lsb, m, k;

  k = ref_voltage;

  // 1. Accumulate readings
  val = (uint64_t)Rd_Measure_Parameter(P3_UrmsB, P3_UrmsBLSB);
  val += (uint64_t)Rd_Measure_Parameter(P3_UrmsB, P3_UrmsBLSB);
  val += (uint64_t)Rd_Measure_Parameter(P3_UrmsB, P3_UrmsBLSB);
  val += (uint64_t)Rd_Measure_Parameter(P3_UrmsB, P3_UrmsBLSB);
  val = val >> 10;

  // 2. Reconstruct float
  vallsb = val & 0xFF;
  val = val >> 8;
  lsb = (float)vallsb * (0.01 / 256);
  m = (float)val * 0.01;
  m = m + lsb; // Measured Voltage

  // 3. Calc Gain
  gain = Read_AFE_1Reg((uint16_t)P3_UGainB);
  m = ((k * gain) / m);
  gain = (uint32_t)(m);

  if (gain > 0xffff)
    return 0; // Out of range

  if (Write_Calibration_Reg(P3_UGainB, gain) == 2)
    return 2; // Write error
  return 1;
}

uint32_t calibrate_PhaseCVrms(float ref_voltage) {
  uint32_t gain;
  uint64_t val, vallsb;
  float lsb, m, k;

  k = ref_voltage;

  val = (uint64_t)Rd_Measure_Parameter(P3_UrmsC, P3_UrmsCLSB);
  val += (uint64_t)Rd_Measure_Parameter(P3_UrmsC, P3_UrmsCLSB);
  val += (uint64_t)Rd_Measure_Parameter(P3_UrmsC, P3_UrmsCLSB);
  val += (uint64_t)Rd_Measure_Parameter(P3_UrmsC, P3_UrmsCLSB);
  val = val >> 10;

  vallsb = val & 0xFF;
  val = val >> 8;
  lsb = (float)vallsb * (0.01 / 256);
  m = (float)val * 0.01;
  m = m + lsb;

  gain = Read_AFE_1Reg((uint16_t)P3_UGainC);
  m = ((k * gain) / m);
  gain = (uint32_t)(m);

  if (gain > 0xffff)
    return 0;

  if (Write_Calibration_Reg(P3_UGainC, gain) == 2)
    return 2;
  return 1;
}

// -----------------------------------------------------------------------------
// CURRENT CALIBRATION FUNCTIONS
// -----------------------------------------------------------------------------

uint32_t calibrate_PhaseBIrms(float ref_current) {
  uint32_t gain;
  uint64_t val, vallsb;
  float lsb, m, k;

  k = ref_current;

  val = (uint64_t)Rd_Measure_Parameter(P3_IrmsB, P3_IrmsBLSB);
  val += (uint64_t)Rd_Measure_Parameter(P3_IrmsB, P3_IrmsBLSB);
  val += (uint64_t)Rd_Measure_Parameter(P3_IrmsB, P3_IrmsBLSB);
  val += (uint64_t)Rd_Measure_Parameter(P3_IrmsB, P3_IrmsBLSB);
  val = val >> 10;

  vallsb = val & 0xFF;
  val = val >> 8;
  lsb = (float)vallsb * (0.001 / 256); // Current LSB logic
  m = (float)val * 0.001;
  m = m + lsb;

  gain = Read_AFE_1Reg((uint16_t)P3_IGainB);
  m = ((k * gain) / m);
  gain = (uint32_t)(m);

  if (gain > 0xffff)
    return 0;

  if (Write_Calibration_Reg(P3_IGainB, gain) == 2)
    return 2;
  return 1;
}

uint32_t calibrate_PhaseCIrms(float ref_current) {
  uint32_t gain;
  uint64_t val, vallsb;
  float lsb, m, k;

  k = ref_current;

  val = (uint64_t)Rd_Measure_Parameter(P3_IrmsC, P3_IrmsCLSB);
  val += (uint64_t)Rd_Measure_Parameter(P3_IrmsC, P3_IrmsCLSB);
  val += (uint64_t)Rd_Measure_Parameter(P3_IrmsC, P3_IrmsCLSB);
  val += (uint64_t)Rd_Measure_Parameter(P3_IrmsC, P3_IrmsCLSB);
  val = val >> 10;

  vallsb = val & 0xFF;
  val = val >> 8;
  lsb = (float)vallsb * (0.001 / 256);
  m = (float)val * 0.001;
  m = m + lsb;

  gain = Read_AFE_1Reg((uint16_t)P3_IGainC);
  m = ((k * gain) / m);
  gain = (uint32_t)(m);

  if (gain > 0xffff)
    return 0;

  if (Write_Calibration_Reg(P3_IGainC, gain) == 2)
    return 2;
  return 1;
}
/*******************************************************************************
 End of File
 */
