#ifndef _APP_MODBUS_H
#define _APP_MODBUS_H

#include <stdint.h>
#include <stdbool.h>
#include "app_settings.h"

/*================================================================================*/
/* MODBUS REGISTER MAP DEFINITIONS
 */
/* Based on Document_Panel_Meter.pdf
 */
/*================================================================================*/

/*--------------------------------------------------------------------------------*/
/* READ-ONLY INPUT REGISTERS (FUNCTION CODE 0x04)
 */
/*--------------------------------------------------------------------------------*/
#define MOD_READ_START 0

// --- Voltage (Address 30001 - 30015) ---
#define MOD_V1_LN 0    // R Phase to Neutral Voltage
#define MOD_V2_LN 2    // Y Phase to Neutral Voltage
#define MOD_V3_LN 4    // B Phase to Neutral Voltage
#define MOD_VLN_AVG 6  // Average Voltage Phase to Neutral
#define MOD_V12_LL 8   // RY Voltage
#define MOD_V23_LL 10  // YB Voltage
#define MOD_V31_LL 12  // BR Voltage
#define MOD_VLL_AVG 14 // Average Voltage Phase to phase

// --- Current (Address 30017 - 30025) ---
#define MOD_I1 16    // R Phase Line current
#define MOD_I2 18    // Y Phase Line current
#define MOD_I3 20    // B Phase Line current
#define MOD_I_AVG 22 // Average Line Current
#define MOD_IN 24    // Neutral Line current

// --- Frequency & Power Factor (Address 30027 - 30035) ---
#define MOD_FREQ 26  // Frequency
#define MOD_PF1 28   // R Phase Power factor
#define MOD_PF2 30   // Y Phase Power factor
#define MOD_PF3 32   // B Phase Power factor
#define MOD_PF_AVG 34// Average Power factor

// --- Power (Address 30037 - 30059) ---
#define MOD_P1 36    // R Phase Active Power (W)
#define MOD_P2 38    // Y Phase Active Power (W)
#define MOD_P3 40    // B Phase Active Power (W)
#define MOD_P_TOT 42 // Total Active Power (W)
#define MOD_Q1 44    // R-Phase Reactive Power (VAR)
#define MOD_Q2 46    // Y-Phase Reactive Power (VAR)
#define MOD_Q3 48    // B-Phase Reactive Power (VAR)
#define MOD_Q_TOT 50 // Total Reactive Power (VAR)
#define MOD_S1 52    // R-Phase Apparent Power (VA)
#define MOD_S2 54    // Y-Phase Apparent Power (VA)
#define MOD_S3 56    // B-Phase Apparent Power (VA)
#define MOD_S_TOT 58 // Total Apparent Power (VA)

// --- Harmonics (Address 30067 - 30079) ---
#define MOD_V1_THD 66  // R phase Voltage THD (%)
#define MOD_V2_THD 68  // Y Phase Voltage THD (%)
#define MOD_V3_THD 70  // B Phase Voltage THD (%)
#define MOD_I1_THD 74  // R Phase Current THD (%)
#define MOD_I2_THD 76  // Y Phase Current THD (%)
#define MOD_I3_THD 78  // B Phase Current THD (%)

// --- Other (Address 30091 - 30095) ---
#define MOD_V_UNBALANCE 90 // Voltage Unbalance (%)
#define MOD_I_UNBALANCE 92 // Current Unbalance (%)
#define MOD_RPM 94         // Rotation per minute

// --- Energy (Address 30151 - 30181) ---
#define MOD_KWH_IMP 150       // Active Energy Import (KWh)
#define MOD_KWH_EXP 152       // Active Energy Export (KWh)
#define MOD_KVAH_IMP 158      // Apparent Energy Import (KVAh)
#define MOD_KVAH_EXP 160      // Apparent Energy Export (KVAh)
#define MOD_KVARH_IMP 166     // Reactive Energy Import (KVArh)
#define MOD_KVARH_EXP 168     // Reactive Energy Export (KVArh)
#define MOD_KVARH_LAG_IMP 174 // Reactive Energy - Inductive import (KVArh)
#define MOD_KVARH_CAP_IMP 176 // Reactive Energy - Capacitive import (KVArh)
#define MOD_KVARH_LAG_EXP 178 // Reactive Energy - Inductive export (KVArh)
#define MOD_KVARH_CAP_EXP 180 // Reactive Energy - Capacitive export (KVArh)

// --- Individual Harmonics (Address 30301 - 30489) ---
#define MOD_I_R_HARM_START 300 // 30301: Ir 3rd
#define MOD_I_Y_HARM_START 330 // 30331: Iy 3rd
#define MOD_I_B_HARM_START 360 // 30361: Ib 3rd
#define MOD_V_R_HARM_START 400 // 30401: Vr 3rd
#define MOD_V_Y_HARM_START 430 // 30431: Vy 3rd
#define MOD_V_B_HARM_START 460 // 30461: Vb 3rd

// --- Demand (Address 30601 - 30627) ---
#define MOD_RD_KWT 600   // Rising/Present demand of Active Power (KW)
#define MOD_MD_KWT 602   // Maximum/Peak demand of Active Power (KW)
#define MOD_RD_KVART 608 // Rising/Present demand of Reactive Power (KVAR)
#define MOD_MD_KVART 610 // Maximum/Peak demand of Reactive Power (KVAR)
#define MOD_RD_KVAT 616  // Rising/Present demand of Apparent Power (KVA)
#define MOD_MD_KVAT 618  // Maximum/Peak demand of Apparent Power (KVA)
#define MOD_RD_IAVG 624  // Rising/Present demand of Average Current (Ampere)
#define MOD_MD_IAVG 626  // Maximum/Peak demand of Average Current (Ampere)

// --- Device Status (New Registers) ---
#define MOD_PWR_INTERRUPTS 628 // Power Interruptions Count (uint32)
#define MOD_ON_HOUR 630        // On Hour (uint32)
#define MOD_RUN_HOUR 632       // Run Hour (uint32)

#define MOD_READ_END 634 // Define the boundary (highest reg 632+2)
/*--------------------------------------------------------------------------------*/
/* READ/WRITE HOLDING REGISTERS (FUNCTION CODES 0x03, 0x06, 0x10)
 */
/*--------------------------------------------------------------------------------*/
#define MOD_WRITE_START 0

// --- Programming Parameters (Doc S.No 1-19) ---
// Note: All values are 16-bit integers
#define MOD_SYS_TYPE 0  // 1=1p2w, 2=3p3w, 3=3p4w
#define MOD_CT_PRIMARY 1  // 1A/5A-15000A
#define MOD_CT_SECONDARY 2  // 1A or 5A
#define MOD_PT_PRIMARY 3  // 100V-1000KV
#define MOD_PT_SECONDARY 4  // 100V-415V
#define MOD_DEVICE_ID 5   // 1-247
#define MOD_BAUD_RATE 6   // 0=2400, 1=4800, 2=9600, 3=19200, 4=38400
#define MOD_PARITY 7    // 0=None, 1=Odd, 2=Even
#define MOD_STOP_BIT 8    // 1 or 2
#define MOD_DEMAND_TYPE 9   // 0=Block, 1=Slide
#define MOD_INTERVAL_TIME 10  // 1-60 (Min)
#define MOD_SUB_INTERVAL 11  // 1-60 (Min)
#define MOD_POLE 12      // 2-48
#define MOD_SLIP 13      // 0.00-99.99 (Stored as 0-9999)
#define MOD_VA_CALC 14      // 0=Arithmetic, 1=Vector
#define MOD_PULSE_CONST 15  // 100-60000
#define MOD_PULSE_UNIT 16   // 0=KWh(Imp), 1=KWh(Exp), etc.
#define MOD_PASSWORD 17     // 0001-9999
#define MOD_SCROLL 18     // 0=Auto, 1=Manual

// --- Reset Parameters (Doc S.No 20) ---
// Writing 1 to these registers triggers a reset
#define MOD_RESET_ENERGY 19 // 20.1
#define MOD_RESET_HOUR 20   // 20.2
#define MOD_RESET_PFAIL 21  // 20.3
#define MOD_RESET_HILO 22   // 20.4
#define MOD_RESET_DEMAND 23 // 20.5
#define MOD_RESET_PARAMS 24 // 20.6
#define MOD_RESET_ALL 25    // 20.7

// --- NEW: Calibration Registers ---
#define MOD_CAL_REF_VALUE_HI  26 // High word of float reference (e.g., 230.00)
#define MOD_CAL_REF_VALUE_LO  27 // Low word
#define MOD_CAL_COMMAND       28 // Write 1=Calib Voltage, 2=Calib Current Phase A, etc.

#define MOD_WRITE_END 30 // Update boundary

/*================================================================================*/
/* APPLICATION DEFINITIONS
 */
/*================================================================================*/

typedef enum {
  APP_MODBUS_STATE_INIT,
  APP_MODBUS_STATE_LISTENING,
} APP_MODBUS_STATES;

typedef struct {
  APP_MODBUS_STATES state;
  uint32_t update_timer_ms;
  uint32_t valid_requests_count; // Counter for valid requests
} APP_MODBUS_DATA;

extern APP_MODBUS_DATA appModbusData;
extern uint16_t holding_registers[MOD_WRITE_END];
extern uint16_t input_registers[];

void APP_MODBUS_Initialize(void);
void APP_MODBUS_Tasks(void);

#endif // _APP_MODBUS_H