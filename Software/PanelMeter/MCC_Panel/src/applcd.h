/*******************************************************************************
  MPLAB Harmony Application Header File

  Company:
    Microchip Technology Inc.

  File Name:
    applcd.h

  Summary:
    This header file provides prototypes and definitions for the LCD
    application.

  Description:
    This header file provides function prototypes and data type definitions for
    the LCD display application.
*******************************************************************************/

#ifndef _APPLCD_H
#define _APPLCD_H

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include "app_settings.h"
#include "configuration.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

// DOM-IGNORE-BEGIN
#ifdef __cplusplus
extern "C" {
#endif
// DOM-IGNORE-END

// *****************************************************************************
// *****************************************************************************
// Section: Type Definitions
// *****************************************************************************
// *****************************************************************************

typedef enum {
  APPLCD_STATE_INIT = 0,
  APPLCD_STATE_WAIT_POWER_ON,
  APPLCD_STATE_INIT_SET_6016,
  APPLCD_STATE_WAIT_FOR_6016_DONE,
  APPLCD_STATE_INIT_ON,
  APPLCD_STATE_WAIT_FOR_ON_DONE,
  APPLCD_STATE_INIT_FIRST_DRAW,
  APPLCD_STATE_SERVICE_TASKS,
  APPLCD_STATE_WAIT_I2C_WRITE
} APPLCD_STATES;

// --- View Mode Enum for Auto-Toggling (Value -> Date -> Time) ---
typedef enum { VIEW_MODE_VALUE = 0, VIEW_MODE_DATE, VIEW_MODE_TIME } ViewMode;

// Auto-scroll page definitions based on the Panel Meter PDF specification
typedef enum {
  // --- Main Parameters ---
  PAGE_V_LN = 0, // Pg 1: Voltage L-N
  PAGE_V_LL,     // Pg 2: Voltage L-L

  PAGE_PHASOR_ANGLE, // Pg 3: Phasor Angle
  PAGE_CREST_FACTOR, // Pg 4: Crest Factor

  PAGE_AMPS,        // Pg 5: Amps
  PAGE_NEUTRAL_AMP, // Pg 6: Neutral Current
  PAGE_FREQ,        // Pg 7: Frequency
  PAGE_PF,          // Pg 8: Power Factor (True)
  PAGE_DPF,         // Pg 9: Displacement PF
  PAGE_KW,          // Pg 10: Active Power
  PAGE_KVA,         // Pg 11: Apparent Power
  PAGE_KVAR,        // Pg 12: Reactive Power

  PAGE_V_UNBALANCE,    // Pg 13: Voltage Unbalance (L-L%)
  PAGE_V_UNBALANCE_LN, // Pg 14: Voltage Unbalance (L-N%)

  PAGE_I_UNBALANCE, // Pg 15: Current Unbalance
  PAGE_PHASE_ANGLE, // Pg 16: Phase Angle

  // --- Harmonics ---
  PAGE_THD_V_LL, // Pg 17: THD Voltage L-L %
  PAGE_thd_V_LL, // Pg 18: thd Voltage L-L % (lowercase)

  PAGE_THD_V_LN, // Pg 19: THD Voltage L-N %
  PAGE_thd_V_LN, // Pg 20: thd Voltage L-N % (lowercase)

  PAGE_THD_I, // Pg 21: THD Current %
  PAGE_thd_I, // Pg 22: thd Current % (lowercase)

  PAGE_TDD, // Pg 23: Total Demand Distortion (TDD) %

  // --- Individual Voltage Harmonics L-L (H3-H31) ---
  PAGE_HARM_VLL_H3, // Pg 24
  PAGE_HARM_VLL_H5,
  PAGE_HARM_VLL_H7,
  PAGE_HARM_VLL_H9,
  PAGE_HARM_VLL_H11,
  PAGE_HARM_VLL_H13,
  PAGE_HARM_VLL_H15,
  PAGE_HARM_VLL_H17,
  // PAGE_HARM_VLL_H19,
  // PAGE_HARM_VLL_H21,
  // PAGE_HARM_VLL_H23,
  // PAGE_HARM_VLL_H25,
  // PAGE_HARM_VLL_H27,
  // PAGE_HARM_VLL_H29,
  // PAGE_HARM_VLL_H31,

  // --- Individual Voltage Harmonics L-N (H3-H31) ---
  PAGE_HARM_VLN_H3,
  PAGE_HARM_VLN_H5,
  PAGE_HARM_VLN_H7,
  PAGE_HARM_VLN_H9,
  PAGE_HARM_VLN_H11,
  PAGE_HARM_VLN_H13,
  PAGE_HARM_VLN_H15,
  PAGE_HARM_VLN_H17,
  // PAGE_HARM_VLN_H19,
  // PAGE_HARM_VLN_H21,
  // PAGE_HARM_VLN_H23,
  // PAGE_HARM_VLN_H25,
  // PAGE_HARM_VLN_H27,
  // PAGE_HARM_VLN_H29,
  // PAGE_HARM_VLN_H31,

  // --- Individual Current Harmonics (H3-H31) ---
  PAGE_HARM_I_H3,
  PAGE_HARM_I_H5,
  PAGE_HARM_I_H7,
  PAGE_HARM_I_H9,
  PAGE_HARM_I_H11,
  PAGE_HARM_I_H13,
  PAGE_HARM_I_H15,
  PAGE_HARM_I_H17,
  // PAGE_HARM_I_H19,
  // PAGE_HARM_I_H21,
  // PAGE_HARM_I_H23,
  // PAGE_HARM_I_H25,
  // PAGE_HARM_I_H27,
  // PAGE_HARM_I_H29,
  // PAGE_HARM_I_H31,

  // --- Energy ---
  PAGE_ENERGY_KWH,        // Active Energy
  PAGE_ENERGY_KVARH,      // Reactive Energy
  PAGE_ENERGY_KVAH,       // Apparent Energy
  PAGE_ENERGY_KVARH_LAG,  // Reactive Lag
  PAGE_ENERGY_KVARH_LEAD, // Reactive Lead

  // TOU Slots
  PAGE_TOU_SLOT_1,
  PAGE_TOU_SLOT_2,
  PAGE_TOU_SLOT_3,
  PAGE_TOU_SLOT_4,

  // DG Energy
  PAGE_ENERGY_DG_ACTIVE,
  PAGE_ENERGY_DG_REACTIVE,
  PAGE_ENERGY_DG_APPARENT,
  PAGE_ENERGY_DG_REACTIVE_IND,
  PAGE_ENERGY_DG_REACTIVE_CAP,

  // --- Demand ---
  PAGE_DEMAND_RISING,
  PAGE_DEMAND_PREDICTIVE,
  PAGE_DEMAND_LAST,
  PAGE_DEMAND_PEAK,

  // --- Min/Max Log ---
  PAGE_MIN_MAX_V_LN,
  PAGE_MIN_MAX_V_LL,
  PAGE_MIN_MAX_I,
  PAGE_MIN_MAX_I_N,
  PAGE_MIN_MAX_FREQ,
  PAGE_MIN_MAX_PF,
  PAGE_MIN_MAX_DPF,
  PAGE_MIN_MAX_KW,   // Shows R, Y, B, Total for Active Power
  PAGE_MIN_MAX_KVAR, // Shows R, Y, B, Total for Reactive Power
  PAGE_MIN_MAX_KVA,  // Shows R, Y, B, Total for Apparent Power

  PAGE_MIN_MAX_THD_VLN, // Shows R, Y, B, Avg V-LN THD
  PAGE_MIN_MAX_THD_VLL, // Shows R, Y, B, Avg V-LL THD
  PAGE_MIN_MAX_THD_I,   // Shows R, Y, B, Avg Current THD

  // Lowercase thd (if required by spec to differ from THD)
  PAGE_MIN_MAX_thd_VLN,
  PAGE_MIN_MAX_thd_VLL,
  PAGE_MIN_MAX_thd_I,

  PAGE_MIN_MAX_TDD,

  PAGE_MIN_MAX_UNB,

  // --- Device Status ---
  PAGE_ON_HOUR,
  PAGE_RUN_HOUR_IMP,
  PAGE_RUN_HOUR_EXP,
  PAGE_RUN_HOUR_DG,
  PAGE_ACTIVE_LOAD_HOUR,

  PAGE_PWR_INTERRUPTS,
  PAGE_RPM,

  // --- Date/Time ---
  PAGE_DATE,
  PAGE_TIME,

  PAGE_MAX_COUNT
} DisplayPageID;

typedef struct {
  APPLCD_STATES state;

  // Current display page
  DisplayPageID currentPage;

  // Auto-scroll state
  bool auto_scroll_enabled;
  uint32_t scroll_timer_ms;

  // State for Min/Max pages (Toggle via Button 2)
  bool min_max_display_is_min; // false = MAX, true = MIN

  // State for View Toggling (Timer driven: Value -> Date -> Time)
  ViewMode view_mode;
  uint32_t view_toggle_timer;

} APPLCD_DATA;

// *****************************************************************************
// *****************************************************************************
// Section: Application Initialization and State Machine Functions
// *****************************************************************************
// *****************************************************************************

void APPLCD_Initialize(void);
void APPLCD_Tasks(void);

// *****************************************************************************
// *****************************************************************************
// Section: LCD Control Functions
// *****************************************************************************
// *****************************************************************************

/**
 * @brief Turns ON all segments of the LCD for testing purposes.
 */
void APPLCD_Display_AllSegmentsOn(void);

/**
 * @brief Draws the current screen based on selected modes.
 */
void APPLCD_DrawScreen_NoUpdate(void);

/**
 * @brief Clears the LCD display.
 */
void APPLCD_Clear(void);

/**
 * @brief Updates the LCD hardware with the current buffer contents.
 */
void APPLCD_update(void);

/**
 * @brief Pauses auto-scroll and resets the inactivity timer.
 */
void APPLCD_pause_and_reset_timer(void);

// *****************************************************************************
// *****************************************************************************
// Section: Display Mode Toggle Functions (for touch interface)
// *****************************************************************************
// *****************************************************************************

/**
 * @brief Advances to the next display page.
 */
void APPLCD_NextPage(void);

/**
 * @brief Goes back to the previous display page.
 */
void APPLCD_PreviousPage(void);

// *****************************************************************************
// *****************************************************************************
// Section: Low-Level LCD Functions
// *****************************************************************************
// *****************************************************************************

uint8_t APPLCD_write_lcd(uint16_t addr, uint8_t *dataW, uint8_t datalen,
                         uint8_t cmd);
void APPLCD_test_lcd(void);
void APPLCD_set_6016(void);
void APPLCD_on(void);

// Global application data
extern APPLCD_DATA applcdData;

// DOM-IGNORE-BEGIN
#ifdef __cplusplus
}
#endif
// DOM-IGNORE-END

#endif /* _APPLCD_H */

/*******************************************************************************
 End of File
 */