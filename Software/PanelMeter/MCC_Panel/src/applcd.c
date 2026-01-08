/*******************************************************************************
  MPLAB Harmony Application Source File

  Company:
    Microchip Technology Inc.

  File Name:
    applcd.c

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

#include "applcd.h"
#include "LCD_FTI/lcd_7seg.h"
#include "app_demand.h"
#include "app_minmax.h"
#include "app_modbus.h"
#include "app_status.h"
#include "appmeter.h"
#include "apprtc.h"
#include "at90e_xx/at90e_xx.h" // Access to the VAFE global struct
#include "definitions.h"
#include "i2c_disp/I2C.h"
#include "lcd_icons.h"
#include "meter_math/meter_math.h" // Access to BCD/HEX conversions
#include "peripheral/systick/plib_systick.h"
#include <float.h>
#include <math.h>
#include <stdint.h>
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
    This structure should be initialized by the APPLCD_Initialize function.

    Application strings and buffers are be defined outside this structure.
*/

APPLCD_DATA applcdData;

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

#define APP_LCD_DEVICE_ADDR 0x3D ////0x7A= 0b0111 1010
#define APP_AT24_MEMORY_ADDR 0x00
#define APP_AT24_MEMORY_ADDR1 0x00
#define APP_TRANSMIT_DATA_LENGTH 6
#define APP_RECEIVE_DUMMY_WRITE_LENGTH 2
#define APP_RECEIVE_DATA_LENGTH 4
#define APP_ACK_DATA_LENGTH 1
#define SCROLL_TIME_MS 10000 // Time in ms to wait on each screen
#define INACTIVITY_TIMEOUT_MS                                                  \
  10000 // Time in ms to wait before resuming auto-scroll

// Constant for AFE LSB to Wh conversion (1 LSB = 0.3125 Wh)
#define AFE_LSB_TO_WH 0.3125f

// === HELPER SECTION ===
// Helper macro to swap the high and low bytes of a 16-bit word
#define SWAP_BYTES(val) (((val) >> 8) | ((val) << 8))

// --- Helper Macro for Title ---
#define SET_MINMAX_TITLE(text_val, text_date, text_time)                       \
  if (applcdData.view_mode == VIEW_MODE_DATE)                                  \
    LCD_DisplayFifthLineString(text_date);                                     \
  else if (applcdData.view_mode == VIEW_MODE_TIME)                             \
    LCD_DisplayFifthLineString(text_time);                                     \
  else                                                                         \
    LCD_DisplayFifthLineString(text_val);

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

// Convert THD-F (%) to THD-R (%)
// Formula: thd = THD / sqrt(1 + (THD/100)^2)
static float calculate_thd_r(float thd_f) {
  if (thd_f == 0.0f)
    return 0.0f;
  float ratio = thd_f / 100.0f;
  return thd_f / sqrtf(1.0f + (ratio * ratio));
}

static uint8_t bcd_to_dec(uint8_t val) {
  return ((val >> 4) * 10) + (val & 0x0F);
}

static float bcd_to_float(uint32_t bcd_val, int decimal_places) {
  uint32_t hex_val = bcd_4byte_to_hex(bcd_val);
  return (float)hex_val / pow(10.0, decimal_places);
}

// Converts Date to Float format DD.MM for display
static float date_to_float(RTC_DATE date) {
  uint8_t day = bcd_to_dec(date.day);
  uint8_t month = bcd_to_dec(date.month);
  return (float)day + ((float)month / 100.0f);
}

// Converts Time to Float format HH.MM for display
static float time_to_float(RTC_TIME time) {
  uint8_t hours = bcd_to_dec(time.hours);
  uint8_t minutes = bcd_to_dec(time.minutes);
  return (float)hours + ((float)minutes / 100.0f);
}

// Helper to select the correct data (Value, Date, or Time) based on current
// mode
static float get_view_data(MinMaxEntry_t *entry, bool is_min, ViewMode mode) {
  if (mode == VIEW_MODE_DATE) {
    return is_min ? date_to_float(entry->min_date)
                  : date_to_float(entry->max_date);
  } else if (mode == VIEW_MODE_TIME) {
    return is_min ? time_to_float(entry->min_time)
                  : time_to_float(entry->max_time);
  } else {
    // VALUE MODE
    float val = is_min ? entry->min_val : entry->max_val;
    // Handle unitialized values
    if (is_min && val == FLT_MAX)
      return 9999.0f;
    if (!is_min && val == -FLT_MAX)
      return 0.0f;
    return val;
  }
}
// === END OF HELPER SECTION ===

/**
 * @brief Draws the three current load percentage bar graphs AND their text
 * icons.
 */
static void draw_load_bar_graphs(float ct_ratio) {
  // --- Phase 1 (I1%) ---
  float current_a = bcd_to_float(VAFE.RMS[Ia], 5) * ct_ratio;
  float load_percent_a = (current_a / NOMINAL_CURRENT_AMPS) * 100.0f;

  LCD_Icon_SetState(ANN_I1_PERCENT, (load_percent_a >= 25.0f));
  LCD_Icon_SetState(ANN_I1_25, (load_percent_a >= 25.0f));
  LCD_Icon_SetState(ANN_I1_50, (load_percent_a >= 50.0f));
  LCD_Icon_SetState(ANN_I1_75, (load_percent_a >= 75.0f));
  LCD_Icon_SetState(ANN_I1_100, (load_percent_a >= 100.0f));

  // --- Phase 2 (I2%) ---
  float current_b = bcd_to_float(VAFE.RMS[Ib], 5) * ct_ratio;
  float load_percent_b = (current_b / NOMINAL_CURRENT_AMPS) * 100.0f;

  LCD_Icon_SetState(ANN_I2_PERCENT, (load_percent_b >= 25.0f));
  LCD_Icon_SetState(ANN_I2_25, (load_percent_b >= 25.0f));
  LCD_Icon_SetState(ANN_I2_50, (load_percent_b >= 50.0f));
  LCD_Icon_SetState(ANN_I2_75, (load_percent_b >= 75.0f));
  LCD_Icon_SetState(ANN_I2_100, (load_percent_b >= 100.0f));

  // --- Phase 3 (I3%) ---
  float current_c = bcd_to_float(VAFE.RMS[Ic], 5) * ct_ratio;
  float load_percent_c = (current_c / NOMINAL_CURRENT_AMPS) * 100.0f;

  LCD_Icon_SetState(ANN_I3_PERCENT, (load_percent_c >= 25.0f));
  LCD_Icon_SetState(ANN_I3_25, (load_percent_c >= 25.0f));
  LCD_Icon_SetState(ANN_I3_50, (load_percent_c >= 50.0f));
  LCD_Icon_SetState(ANN_I3_75, (load_percent_c >= 75.0f));
  LCD_Icon_SetState(ANN_I3_100, (load_percent_c >= 100.0f));
}

uint8_t APPLCD_write_lcd(uint16_t addr, uint8_t *dataW, uint8_t datalen,
                         uint8_t cmd) {
  uint8_t i;
  if (datalen > 0) {
    I2CTxData[0] = addr >> 8;
    if (cmd) {
      I2CTxData[1] = *dataW;
      I2Cdatalen = 2;
    } else {
      I2CTxData[1] = (uint8_t)addr;
      for (i = 0; i < datalen; i++) {
        I2CTxData[2 + i] = *dataW++;
      }
      I2Cdatalen = 2 + datalen;
    }

    // Check if I2C is busy
    if (transferStatus == APP_TRANSFER_STATUS_IN_PROGRESS) {
      return 0; // Not ready, try again later
    }

    // Start the non-blocking transfer
    transferStatus = APP_TRANSFER_STATUS_IN_PROGRESS;
    SERCOM5_I2C_Write(APP_LCD_DEVICE_ADDR, &I2CTxData[0], I2Cdatalen);
    return 1; // Transfer started
  }
  return 0;
}

void APPLCD_test_lcd(void) {
  uint8_t arr_t[8];
  arr_t[0] = 0xff;
  arr_t[1] = 0xff;
  arr_t[2] = 0xff;
  arr_t[3] = 0xff;
  arr_t[4] = 0xff;
  arr_t[5] = 0xff;
  arr_t[6] = 0xff;
  arr_t[7] = 0xff;
  APPLCD_write_lcd(0x8000, arr_t, 8, 0);
}

void APPLCD_set_6016(void) {
  uint8_t arr_t[2];
  arr_t[0] = 0x0f;
  APPLCD_write_lcd(0x8200, arr_t, 1, 1);
}

void APPLCD_on(void) {
  uint8_t arr_t[2];
  arr_t[0] = 0x03;
  APPLCD_write_lcd(0x8400, arr_t, 1, 1);
}

void APPLCD_update(void) {
  // Start the write, but don't wait for it
  APPLCD_write_lcd(0x8008, &lcddata[0][0], sizeof(lcddata), 0);
}

void APPLCD_Clear(void) {
  LCD_ClearBuffer();
  APPLCD_update();
}

// *****************************************************************************
// *****************************************************************************
// Section: Application Initialization and State Machine Functions
// *****************************************************************************
// *****************************************************************************

/*******************************************************************************
  Function:
    void APPLCD_Initialize ( void )
 */
void APPLCD_Initialize(void) {
  applcdData.state = APPLCD_STATE_INIT;
  applcdData.auto_scroll_enabled = false;
  applcdData.scroll_timer_ms = INACTIVITY_TIMEOUT_MS;
  applcdData.currentPage = PAGE_V_LN;
  applcdData.min_max_display_is_min = false;
  applcdData.view_mode = VIEW_MODE_VALUE;
  applcdData.view_toggle_timer = 4000; // Start with 4s Value view
  i2c_init();
}

/******************************************************************************
  Function:
    void APPLCD_Tasks ( void )
 */
void APPLCD_Tasks(void) {
  static uint32_t last_update_time = 0;
  const uint32_t refresh_interval_ms = 1000; // Refresh 1 time per second.

  switch (applcdData.state) {

  case APPLCD_STATE_INIT: {
    SYSTICK_DelayMs(200);
    applcdData.state = APPLCD_STATE_INIT_SET_6016;
    break;
  }

  case APPLCD_STATE_INIT_SET_6016: {
    if (APPLCD_write_lcd(0x8200, (uint8_t *)"\x0f", 1, 1)) {
      applcdData.state = APPLCD_STATE_WAIT_FOR_6016_DONE;
    }
    break;
  }

  case APPLCD_STATE_WAIT_FOR_6016_DONE: {
    if (transferStatus == APP_TRANSFER_STATUS_SUCCESS ||
        transferStatus == APP_TRANSFER_STATUS_ERROR) {
      applcdData.state = APPLCD_STATE_INIT_ON;
    }
    break;
  }

  case APPLCD_STATE_INIT_ON: {
    if (APPLCD_write_lcd(0x8400, (uint8_t *)"\x03", 1, 1)) {
      applcdData.state = APPLCD_STATE_WAIT_FOR_ON_DONE;
    }
    break;
  }

  case APPLCD_STATE_WAIT_FOR_ON_DONE: {
    if (transferStatus == APP_TRANSFER_STATUS_SUCCESS ||
        transferStatus == APP_TRANSFER_STATUS_ERROR) {
      applcdData.state = APPLCD_STATE_INIT_FIRST_DRAW;
    }
    break;
  }

  case APPLCD_STATE_INIT_FIRST_DRAW: {
    APPLCD_DrawScreen_NoUpdate();
    if (APPLCD_write_lcd(0x8008, &lcddata[0][0], sizeof(lcddata), 0)) {
      applcdData.state = APPLCD_STATE_WAIT_I2C_WRITE;
      last_update_time = SYSTICK_GetTickCounter();
    }
    break;
  }

  case APPLCD_STATE_SERVICE_TASKS: {
    uint32_t current_time = SYSTICK_GetTickCounter();
    bool time_to_refresh =
        (current_time - last_update_time) >= refresh_interval_ms;

    // --- View Toggling Logic ---
    // Only apply to Peak Demand and Min/Max pages
    if ((applcdData.currentPage == PAGE_DEMAND_PEAK) ||
        (applcdData.currentPage >= PAGE_MIN_MAX_V_LN &&
         applcdData.currentPage <= PAGE_MIN_MAX_UNB)) {
      // Only decrement the timer exactly when a second has passed
      if (time_to_refresh && applcdData.view_toggle_timer > 0) {
        if (applcdData.view_toggle_timer >= 1000) {
          applcdData.view_toggle_timer -= 1000;
        } else {
          applcdData.view_toggle_timer = 0;
        }
      }

      if (applcdData.view_toggle_timer == 0) {
        // Switch View Mode
        switch (applcdData.view_mode) {
        case VIEW_MODE_VALUE:
          applcdData.view_mode = VIEW_MODE_DATE;
          applcdData.view_toggle_timer = 2000; // Date for 2s
          break;
        case VIEW_MODE_DATE:
          applcdData.view_mode = VIEW_MODE_TIME;
          applcdData.view_toggle_timer = 2000; // Time for 2s
          break;
        case VIEW_MODE_TIME:
          applcdData.view_mode = VIEW_MODE_VALUE;
          applcdData.view_toggle_timer = 4000; // Value for 4s
          break;
        }
        // REMOVED: Forced APPLCD_update() here.
        // The normal refresh block below will handle it immediately.
      }
    } else {
      // Reset to value view if we leave these pages
      applcdData.view_mode = VIEW_MODE_VALUE;
    }

    // Normal Refresh Logic
    if (time_to_refresh) {
      APPLCD_DrawScreen_NoUpdate(); // This will draw the NEW mode set above
      if (APPLCD_write_lcd(0x8008, &lcddata[0][0], sizeof(lcddata), 0)) {
        applcdData.state = APPLCD_STATE_WAIT_I2C_WRITE;
        last_update_time = current_time;
      }
    }
    break;
  }

  case APPLCD_STATE_WAIT_I2C_WRITE: {
    if (transferStatus == APP_TRANSFER_STATUS_SUCCESS ||
        transferStatus == APP_TRANSFER_STATUS_ERROR) {
      applcdData.state = APPLCD_STATE_SERVICE_TASKS;
    }
    break;
  }

  default: {
    applcdData.state = APPLCD_STATE_INIT;
    break;
  }
  }
}

// Helper function to show "Inf" for uninitialized min values
static float get_min_val(float val) {
  return (val == FLT_MAX) ? 9999.0f : val; // Show "9999" (Inf)
}

// Helper function to show "0.0" for uninitialized max values
static float get_max_val(float val) { return (val == -FLT_MAX) ? 0.0f : val; }
/*******************************************************************************
 * @brief Turns ON all segments of the LCD for testing purposes.
 */
void APPLCD_Display_AllSegmentsOn(void) {
  memset(lcddata, 0xFF, sizeof(lcddata));
  APPLCD_update();
}

/**
 * @brief Clears all annunciator icons on the LCD.
 */
static void clear_all_icons(void) {
  // Row 1 Units
  LCD_Icon_SetState(ANN_VOLTS, false);
  LCD_Icon_SetState(ANN_KVOLTS, false);
  LCD_Icon_SetState(ANN_VA, false);
  LCD_Icon_SetState(ANN_KVA, false);
  // Row 2 Units
  LCD_Icon_SetState(ANN_AMPS, false);
  LCD_Icon_SetState(ANN_KAMPS, false);
  LCD_Icon_SetState(ANN_VAR, false);
  LCD_Icon_SetState(ANN_KVAR, false);
  // Row 3 Units
  LCD_Icon_SetState(ANN_PF, false);
  LCD_Icon_SetState(ANN_THD_VOLTAGE, false);
  LCD_Icon_SetState(ANN_THD_CURRENT, false);
  // Row 4 Units
  LCD_Icon_SetState(ANN_WATTS, false);
  LCD_Icon_SetState(ANN_KWATTS, false);
  LCD_Icon_SetState(ANN_HZ, false);
  // Row 5 Units
  LCD_Icon_SetState(ANN_KWH, false);
  LCD_Icon_SetState(ANN_KVAH, false);
  LCD_Icon_SetState(ANN_KVARH, false);
  // Misc Icons
  LCD_Icon_SetState(ANN_DEMAND, false);
  LCD_Icon_SetState(ANN_MAX, false);
  LCD_Icon_SetState(ANN_MIN, false);
  LCD_Icon_SetState(ANN_IMPORT, false);
  LCD_Icon_SetState(ANN_EXPORT, false);
  LCD_Icon_SetState(ANN_INDUCTIVE, false);
  LCD_Icon_SetState(ANN_CAPACITIVE, false);
  LCD_Icon_SetState(ANN_TOTAL, false);
  LCD_Icon_SetState(ANN_PHASE_A, false);
  LCD_Icon_SetState(ANN_PHASE_B, false);
  LCD_Icon_SetState(ANN_PHASE_C, false);
  LCD_Icon_SetState(ANN_AVG, false);
  LCD_Icon_SetState(ANN_MAINS, false);
  LCD_Icon_SetState(ANN_GENERATOR, false);
  LCD_Icon_SetState(ANN_BATTERY, false);
  LCD_Icon_SetState(ANN_DATETIME, false);
  LCD_Icon_SetState(ANN_NEUTRAL, false);
}

void APPLCD_DrawScreen_NoUpdate(void) {
  LCD_ClearBuffer(); // Clear digit data
  clear_all_icons(); // Clear all icons first

  // Calculate Scaling Ratios ===
  // Ensure we don't divide by zero if settings are not loaded
  float pt_ratio = 1.0f;
  if (appSettings.pt_secondary > 0) {
    pt_ratio = (float)appSettings.pt_primary / (float)appSettings.pt_secondary;
  }

  float ct_ratio = 1.0f;
  if (appSettings.ct_secondary > 0) {
    ct_ratio = (float)appSettings.ct_primary / (float)appSettings.ct_secondary;
  }

  // This is the power and energy ratio
  float power_ratio = pt_ratio * ct_ratio;

  // The new page-based drawing logic
  switch (applcdData.currentPage) {

  // ---------------------------------------------------------------------------
  // Main Parameters
  // ---------------------------------------------------------------------------
  case PAGE_V_LN: // Voltage L-N
  {
    LCD_DisplayFifthLineString("Volt L-N");
    float v_a = bcd_to_float(VAFE.RMS[Ua], 4) * pt_ratio;
    float v_b = bcd_to_float(VAFE.RMS[Ub], 4) * pt_ratio;
    float v_c = bcd_to_float(VAFE.RMS[Uc], 4) * pt_ratio;
    LCD_DisplayTopLine(v_a, 1);
    LCD_DisplaySecondLine(v_b, 1);
    LCD_DisplayThirdLine(v_c, 1);
    float v_avg = (v_a + v_b + v_c) / 3.0f;
    LCD_DisplayFourthLine(v_avg, 1);
    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_VOLTS, true);
    LCD_Icon_SetState(ANN_NEUTRAL, true);
    break;
  }

  case PAGE_V_LL: // Voltage L-L
  {
    LCD_DisplayFifthLineString("Volt L-L");
    float v_ab = get_modbus_float(MOD_V12_LL);
    float v_bc = get_modbus_float(MOD_V23_LL);
    float v_ca = get_modbus_float(MOD_V31_LL);
    float v_ll_avg = get_modbus_float(MOD_VLL_AVG);
    LCD_DisplayTopLine(v_ab, 1);
    LCD_DisplaySecondLine(v_bc, 1);
    LCD_DisplayThirdLine(v_ca, 1);
    LCD_DisplayFourthLine(v_ll_avg, 1);
    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_LINE, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_VOLTS, true);
    break;
  }

  case PAGE_PHASOR_ANGLE: // Phasor Angle
  {
    LCD_DisplayFifthLineString("PHAS Ang");
    // Display raw angles from AFE
    LCD_DisplayTopLine(bcd_to_float(VAFE.RMS[UangleA], 1), 1);
    LCD_DisplaySecondLine(bcd_to_float(VAFE.RMS[UangleB], 1), 1);
    LCD_DisplayThirdLine(bcd_to_float(VAFE.RMS[UangleC], 1), 1);
    // LCD_DisplayFourthLine(0.0, 1); // Empty

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_VOLTS, true);
    break;
  }

  case PAGE_CREST_FACTOR: // Crest Factor
  {
    LCD_DisplayFifthLineString("CrESt Fc");
    // Placeholder: 1.414 (Ideal Sine Wave) until Peak registers are mapped
    LCD_DisplayTopLine(1.414, 3);
    LCD_DisplaySecondLine(1.414, 3);
    LCD_DisplayThirdLine(1.414, 3);
    LCD_DisplayFourthLine(1.414, 3); // Avg

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    break;
  }

  case PAGE_AMPS: // Amps
  {
    LCD_DisplayFifthLineString("AMPERE");
    float i_a = bcd_to_float(VAFE.RMS[Ia], 5) * ct_ratio;
    float i_b = bcd_to_float(VAFE.RMS[Ib], 5) * ct_ratio;
    float i_c = bcd_to_float(VAFE.RMS[Ic], 5) * ct_ratio;
    float i_avg = (i_a + i_b + i_c) / 3.0f;
    LCD_DisplayTopLine(i_a, 2);
    LCD_DisplaySecondLine(i_b, 2);
    LCD_DisplayThirdLine(i_c, 2);
    LCD_DisplayFourthLine(i_avg, 2);
    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_AMPS, true);
    break;
  }

  case PAGE_NEUTRAL_AMP: // Neutral Current
  {
    LCD_DisplayFifthLineString("NEUTRAL ");
    LCD_DisplaySecondLine(bcd_to_float(VAFE.RMS[In], 5) * ct_ratio, 2);
    LCD_Icon_SetState(ANN_NEUTRAL, true);
    LCD_Icon_SetState(ANN_AMPS, true);
    break;
  }

  case PAGE_FREQ: // Frequency (Hz)
  {
    LCD_DisplayFifthLineString("FR      ");
    LCD_DisplayFourthLine(bcd_to_float(VAFE.RMS[Frq], 2), 2);
    LCD_Icon_SetState(ANN_HZ, true);
    break;
  }

  case PAGE_PF: // Power Factor (True PF)
  {
    LCD_DisplayFifthLineString("PF TRUE ");
    LCD_DisplayTopLine(bcd_to_float(VAFE.RMS[PFa], 3), 3);
    LCD_DisplaySecondLine(bcd_to_float(VAFE.RMS[PFb], 3), 3);
    LCD_DisplayThirdLine(bcd_to_float(VAFE.RMS[PFc], 3), 3);
    LCD_DisplayFourthLine(bcd_to_float(VAFE.RMS[PFt], 3), 3);
    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_PF, true);
    break;
  }

  case PAGE_DPF: // Displacement PF
  {
    LCD_DisplayFifthLineString("DPF     ");

    // Define a minimum power threshold (e.g., 0.1 Watts)
    const float POWER_THRESHOLD = 0.1f;

    // Get the Active Power for each phase
    float power_a = bcd_to_float(VAFE.RMS[Pa], 3);
    float power_b = bcd_to_float(VAFE.RMS[Pb], 3);
    float power_c = bcd_to_float(VAFE.RMS[Pc], 3);

    float dpf_a = 0.0f;
    float dpf_b = 0.0f;
    float dpf_c = 0.0f;
    float dpf_avg = 0.0f;
    int active_phases = 0;

    // Only calculate DPF if power is being drawn
    if (fabsf(power_a) > POWER_THRESHOLD) {
      float angle_a_deg = bcd_to_float(VAFE.RMS[Pha], 1);
      dpf_a = cosf(angle_a_deg * (M_PI / 180.0f));
      active_phases++;
    }

    if (fabsf(power_b) > POWER_THRESHOLD) {
      float angle_b_deg = bcd_to_float(VAFE.RMS[Phb], 1);
      dpf_b = cosf(angle_b_deg * (M_PI / 180.0f));
      active_phases++;
    }

    if (fabsf(power_c) > POWER_THRESHOLD) {
      float angle_c_deg = bcd_to_float(VAFE.RMS[Phc], 1);
      dpf_c = cosf(angle_c_deg * (M_PI / 180.0f));
      active_phases++;
    }

    // Calculate the average DPF only using active phases
    if (active_phases > 0) {
      dpf_avg = (dpf_a + dpf_b + dpf_c) / (float)active_phases;
    }

    // Display the new, sanitized DPF values
    LCD_DisplayTopLine(dpf_a, 3);      // R
    LCD_DisplaySecondLine(dpf_b, 3);   // Y
    LCD_DisplayThirdLine(dpf_c, 3);    // B
    LCD_DisplayFourthLine(dpf_avg, 3); // Avg

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_PF, true);
    break;
  }

  case PAGE_KW: // Active Power (kW)
  {
    LCD_DisplayFifthLineString(" ACT PWR");
    // AFE provides Watts, scale by power_ratio, then divide by 1000 for kW
    LCD_DisplayTopLine((bcd_to_float(VAFE.RMS[Pa], 3) * power_ratio) / 1000.0f,
                       2); // R
    LCD_DisplaySecondLine(
        (bcd_to_float(VAFE.RMS[Pb], 3) * power_ratio) / 1000.0f, 2); // Y
    LCD_DisplayThirdLine(
        (bcd_to_float(VAFE.RMS[Pc], 3) * power_ratio) / 1000.0f, 2); // B
    LCD_DisplayFourthLine(
        (bcd_to_float(VAFE.RMS[Pt], 3) * power_ratio) / 1000.0f, 2); // Total
    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_TOTAL, true);
    LCD_Icon_SetState(ANN_KWATTS, true);
    break;
  }

  case PAGE_KVA: // Apparent Power (kVA)
  {
    LCD_DisplayFifthLineString(" APP PWR");
    // AFE provides VA, scale by power_ratio, then divide by 1000 for kVA
    LCD_DisplayTopLine((bcd_to_float(VAFE.RMS[Sa], 3) * power_ratio) / 1000.0f,
                       2); // R
    LCD_DisplaySecondLine(
        (bcd_to_float(VAFE.RMS[Sb], 3) * power_ratio) / 1000.0f, 2); // Y
    LCD_DisplayThirdLine(
        (bcd_to_float(VAFE.RMS[Sc], 3) * power_ratio) / 1000.0f, 2); // B
    LCD_DisplayFourthLine(
        (bcd_to_float(VAFE.RMS[SAt], 3) * power_ratio) / 1000.0f, 2); // Total
    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_TOTAL, true);
    LCD_Icon_SetState(ANN_KVA, true);
    break;
  }

  case PAGE_KVAR: // Reactive Power (kVAr)
  {
    LCD_DisplayFifthLineString("REAC PWR");
    // AFE provides VAr, scale by power_ratio, then divide by 1000 for kVAr
    LCD_DisplayTopLine((bcd_to_float(VAFE.RMS[Qa], 3) * power_ratio) / 1000.0f,
                       2); // R
    LCD_DisplaySecondLine(
        (bcd_to_float(VAFE.RMS[Qb], 3) * power_ratio) / 1000.0f, 2); // Y
    LCD_DisplayThirdLine(
        (bcd_to_float(VAFE.RMS[Qc], 3) * power_ratio) / 1000.0f, 2); // B
    LCD_DisplayFourthLine(
        (bcd_to_float(VAFE.RMS[Qt], 3) * power_ratio) / 1000.0f, 2); // Total
    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_TOTAL, true);
    LCD_Icon_SetState(ANN_KVAR, true);
    break;
  }

  case PAGE_V_UNBALANCE: // Voltage Unbalance %
  {
    LCD_DisplayFifthLineString("Volt UNB"); // Title

    // We can't get the individual deviations, but the doc only
    // asks for R-Y, Y-B, B-R, Avg. We'll show the max deviation
    // (which is what Modbus calculates) on the "Avg" line.

    // We don't have individual L-L deviations, so we'll show 0.0
    float dev_ab_pct = 0.0f;
    float dev_bc_pct = 0.0f;
    float dev_ca_pct = 0.0f;
    float max_dev_pct = get_modbus_float(MOD_V_UNBALANCE);

    LCD_DisplayTopLine(dev_ab_pct, 2);     // R-Y % (Not available)
    LCD_DisplaySecondLine(dev_bc_pct, 2);  // Y-B % (Not available)
    LCD_DisplayThirdLine(dev_ca_pct, 2);   // B-R % (Not available)
    LCD_DisplayFourthLine(max_dev_pct, 2); // Avg % (Max Deviation)

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_LINE, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD, true); // Using THD icon for "%"
    break;
  }

  case PAGE_V_UNBALANCE_LN: // Voltage Unbalance L-N %
  {
    LCD_DisplayFifthLineString("V-Ln Unb");

    // 1. Get L-N Voltages (Using 4 decimal precision BCD conversion)
    float v_a = bcd_to_float(VAFE.RMS[Ua], 4);
    float v_b = bcd_to_float(VAFE.RMS[Ub], 4);
    float v_c = bcd_to_float(VAFE.RMS[Uc], 4);

    // Initialize results
    float unb_a = 0.0f;
    float unb_b = 0.0f;
    float unb_c = 0.0f;
    float unb_sys = 0.0f;

    // 2. Calculate Average Voltage
    float v_avg = (v_a + v_b + v_c) / 3.0f;

    // Prevent divide-by-zero if voltage is not present
    if (v_avg > 0.0f) {
      // 3. Calculate Absolute Deviations (|V_phase - V_avg|)
      float dev_a = fabsf(v_a - v_avg);
      float dev_b = fabsf(v_b - v_avg);
      float dev_c = fabsf(v_c - v_avg);

      // 4. Calculate % Unbalance for each phase
      unb_a = (dev_a / v_avg) * 100.0f;
      unb_b = (dev_b / v_avg) * 100.0f;
      unb_c = (dev_c / v_avg) * 100.0f;

      // 5. Calculate System Unbalance (Max Deviation / Avg)
      // This is the standard definition of "Avg" unbalance on meters
      float max_dev = dev_a;
      if (dev_b > max_dev)
        max_dev = dev_b;
      if (dev_c > max_dev)
        max_dev = dev_c;

      unb_sys = (max_dev / v_avg) * 100.0f;
    }

    // 6. Display Values on all 4 lines
    LCD_DisplayTopLine(unb_a, 2);      // R-N %
    LCD_DisplaySecondLine(unb_b, 2);   // Y-N %
    LCD_DisplayThirdLine(unb_c, 2);    // B-N %
    LCD_DisplayFourthLine(unb_sys, 2); // Avg (System Max) %

    // 7. Enable Icons
    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_NEUTRAL, true); // Indicates L-N
    LCD_Icon_SetState(ANN_AVG, true);     // Indicates Avg on bottom
    LCD_Icon_SetState(ANN_THD, true);     // Re-purposed for "%" icon
    break;
  }

  case PAGE_I_UNBALANCE: // Current Unbalance %
  {
    LCD_DisplayFifthLineString("Curr UNB"); // Title

    // Same as voltage unbalance, we only have the final max deviation
    float dev_a_pct = 0.0f;
    float dev_b_pct = 0.0f;
    float dev_c_pct = 0.0f;
    float max_dev_pct = get_modbus_float(MOD_I_UNBALANCE);

    LCD_DisplayTopLine(dev_a_pct, 2);      // R % (Not available)
    LCD_DisplaySecondLine(dev_b_pct, 2);   // Y % (Not available)
    LCD_DisplayThirdLine(dev_c_pct, 2);    // B % (Not available)
    LCD_DisplayFourthLine(max_dev_pct, 2); // Avg % (Max Deviation)

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_AMPS, true);
    LCD_Icon_SetState(ANN_NEUTRAL, true);
    LCD_Icon_SetState(ANN_THD, true); // Using THD icon for "%"
    break;
  }

  case PAGE_PHASE_ANGLE: // Phase Angle
  {
    LCD_DisplayFifthLineString("ANGLE   "); // Title

    // Define a minimum power threshold (e.g., 0.1 Watts)
    const float POWER_THRESHOLD = 0.1f;

    // Get the Active Power for each phase
    float power_a = bcd_to_float(VAFE.RMS[Pa], 3);
    float power_b = bcd_to_float(VAFE.RMS[Pb], 3);
    float power_c = bcd_to_float(VAFE.RMS[Pc], 3);

    float angle_a = 0.0f;
    float angle_b = 0.0f;
    float angle_c = 0.0f;

    // Only read the angle if the phase has power
    if (fabsf(power_a) > POWER_THRESHOLD) {
      angle_a = bcd_to_float(VAFE.RMS[Pha], 1);
    }
    if (fabsf(power_b) > POWER_THRESHOLD) {
      angle_b = bcd_to_float(VAFE.RMS[Phb], 1);
    }
    if (fabsf(power_c) > POWER_THRESHOLD) {
      angle_c = bcd_to_float(VAFE.RMS[Phc], 1);
    }

    LCD_DisplayTopLine(angle_a, 1);    // Angle A
    LCD_DisplaySecondLine(angle_b, 1); // Angle B
    LCD_DisplayThirdLine(angle_c, 1);  // Angle C

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    break;
  }

    // ---------------------------------------------------------------------------
    // THD and TDD
    // ---------------------------------------------------------------------------

  case PAGE_THD_V_LL: // THD Voltage L-L %
  {
    LCD_DisplayFifthLineString("THD V-LL"); // Title

    float thd_v_a = 0.0f;
    float thd_v_b = 0.0f;
    float thd_v_c = 0.0f;
    float thd_v_avg = 0.0f;

    // Get L-N voltages
    float v_a = bcd_to_float(VAFE.RMS[Ua], 4);
    float v_b = bcd_to_float(VAFE.RMS[Ub], 4);
    float v_c = bcd_to_float(VAFE.RMS[Uc], 4);

    // Only calculate THD if voltage is present
    if (v_a > 1.0f) {
      thd_v_a = bcd_to_float(VAFE.RMS[THDNUA], 4) * 100.0f;
    }
    if (v_b > 1.0f) {
      thd_v_b = bcd_to_float(VAFE.RMS[THDNUB], 4) * 100.0f;
    }
    if (v_c > 1.0f) {
      thd_v_c = bcd_to_float(VAFE.RMS[THDNUC], 4) * 100.0f;
    }

    // We are using L-N THD as a placeholder for L-L THD
    if ((v_a + v_b + v_c) > 3.0f) {
      thd_v_avg = (thd_v_a + thd_v_b + thd_v_c) / 3.0f;
    }

    LCD_DisplayTopLine(thd_v_a, 2);      // R-Y % (Using R-N)
    LCD_DisplaySecondLine(thd_v_b, 2);   // Y-B % (Using Y-N)
    LCD_DisplayThirdLine(thd_v_c, 2);    // B-R % (Using B-N)
    LCD_DisplayFourthLine(thd_v_avg, 2); // Avg %

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_LINE, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true); // V + % + THD
    break;
  }

  case PAGE_thd_V_LL: // Lowercase thd V-LL
  {
    LCD_DisplayFifthLineString("thd V-LL");
    // 1. Get Uppercase THD (from Modbus/AFE)
    float thd_A = get_modbus_float(
        MOD_V1_THD); // Note: Using L-N as proxy if L-L not avail
    float thd_B = get_modbus_float(MOD_V2_THD);
    float thd_C = get_modbus_float(MOD_V3_THD);

    // 2. Convert to Lowercase thd (RMS basis)
    float thd_r_a = calculate_thd_r(thd_A);
    float thd_r_b = calculate_thd_r(thd_B);
    float thd_r_c = calculate_thd_r(thd_C);
    float thd_r_avg = (thd_r_a + thd_r_b + thd_r_c) / 3.0f;

    LCD_DisplayTopLine(thd_r_a, 2);
    LCD_DisplaySecondLine(thd_r_b, 2);
    LCD_DisplayThirdLine(thd_r_c, 2);
    LCD_DisplayFourthLine(thd_r_avg, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
    break;
  }

  case PAGE_THD_V_LN: // THD Voltage L-N %
  {
    LCD_DisplayFifthLineString("THD V-LN"); // Title

    float thd_v_a = 0.0f;
    float thd_v_b = 0.0f;
    float thd_v_c = 0.0f;
    float thd_v_avg = 0.0f;

    float v_a = bcd_to_float(VAFE.RMS[Ua], 4);
    float v_b = bcd_to_float(VAFE.RMS[Ub], 4);
    float v_c = bcd_to_float(VAFE.RMS[Uc], 4);

    if (v_a > 1.0f) {
      thd_v_a = bcd_to_float(VAFE.RMS[THDNUA], 4) * 100.0f;
    }
    if (v_b > 1.0f) {
      thd_v_b = bcd_to_float(VAFE.RMS[THDNUB], 4) * 100.0f;
    }
    if (v_c > 1.0f) {
      thd_v_c = bcd_to_float(VAFE.RMS[THDNUC], 4) * 100.0f;
    }

    if ((v_a + v_b + v_c) > 3.0f) {
      thd_v_avg = (thd_v_a + thd_v_b + thd_v_c) / 3.0f;
    }

    LCD_DisplayTopLine(thd_v_a, 2);      // R-N %
    LCD_DisplaySecondLine(thd_v_b, 2);   // Y-N %
    LCD_DisplayThirdLine(thd_v_c, 2);    // B-N %
    LCD_DisplayFourthLine(thd_v_avg, 2); // Avg %

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_NEUTRAL, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true); // V + % + THD
    break;
  }

  case PAGE_thd_V_LN: // Lowercase thd V-LN
  {
    LCD_DisplayFifthLineString("thd V-Ln");
    float thd_A = bcd_to_float(VAFE.RMS[THDNUA], 4) * 100.0f;
    float thd_B = bcd_to_float(VAFE.RMS[THDNUB], 4) * 100.0f;
    float thd_C = bcd_to_float(VAFE.RMS[THDNUC], 4) * 100.0f;

    LCD_DisplayTopLine(calculate_thd_r(thd_A), 2);
    LCD_DisplaySecondLine(calculate_thd_r(thd_B), 2);
    LCD_DisplayThirdLine(calculate_thd_r(thd_C), 2);
    LCD_DisplayFourthLine(calculate_thd_r((thd_A + thd_B + thd_C) / 3.0), 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
    break;
  }

  case PAGE_THD_I: // THD Current %
  {
    LCD_DisplayFifthLineString("THD Curr"); // Title

    float thd_i_a = 0.0f;
    float thd_i_b = 0.0f;
    float thd_i_c = 0.0f;
    float thd_i_avg = 0.0f;

    float i_a = bcd_to_float(VAFE.RMS[Ia], 5);
    float i_b = bcd_to_float(VAFE.RMS[Ib], 5);
    float i_c = bcd_to_float(VAFE.RMS[Ic], 5);

    if (i_a > 0.01f) {
      thd_i_a = bcd_to_float(VAFE.RMS[THDNIA], 4) * 100.0f;
    }
    if (i_b > 0.01f) {
      thd_i_b = bcd_to_float(VAFE.RMS[THDNIB], 4) * 100.0f;
    }
    if (i_c > 0.01f) {
      thd_i_c = bcd_to_float(VAFE.RMS[THDNIC], 4) * 100.0f;
    }

    if ((i_a + i_b + i_c) > 0.03f) {
      thd_i_avg = (thd_i_a + thd_i_b + thd_i_c) / 3.0f;
    }

    LCD_DisplayTopLine(thd_i_a, 2);      // R %
    LCD_DisplaySecondLine(thd_i_b, 2);   // Y %
    LCD_DisplayThirdLine(thd_i_c, 2);    // B %
    LCD_DisplayFourthLine(thd_i_avg, 2); // Avg %

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_CURRENT, true); // I + % + THD
    break;
  }

  case PAGE_thd_I: // Lowercase thd Current
  {
    LCD_DisplayFifthLineString("thd CUrr");
    float thd_A = bcd_to_float(VAFE.RMS[THDNIA], 4) * 100.0f;
    float thd_B = bcd_to_float(VAFE.RMS[THDNIB], 4) * 100.0f;
    float thd_C = bcd_to_float(VAFE.RMS[THDNIC], 4) * 100.0f;

    LCD_DisplayTopLine(calculate_thd_r(thd_A), 2);
    LCD_DisplaySecondLine(calculate_thd_r(thd_B), 2);
    LCD_DisplayThirdLine(calculate_thd_r(thd_C), 2);
    LCD_DisplayFourthLine(calculate_thd_r((thd_A + thd_B + thd_C) / 3.0), 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_CURRENT, true);
    break;
  }

  case PAGE_TDD: // Total Demand Distortion (TDD) %
  {
    LCD_DisplayFifthLineString("TDD     "); // Title

    // NOTE: AFE does not provide TDD.
    // We are using Current THD (THDNIA/B/C) as a placeholder.
    float thd_i_a = bcd_to_float(VAFE.RMS[THDNIA], 4) * 100.0f;
    float thd_i_b = bcd_to_float(VAFE.RMS[THDNIB], 4) * 100.0f;
    float thd_i_c = bcd_to_float(VAFE.RMS[THDNIC], 4) * 100.0f;
    float thd_i_avg = (thd_i_a + thd_i_b + thd_i_c) / 3.0f;

    LCD_DisplayTopLine(thd_i_a, 2);      // R % (Placeholder)
    LCD_DisplaySecondLine(thd_i_b, 2);   // Y % (Placeholder)
    LCD_DisplayThirdLine(thd_i_c, 2);    // B % (Placeholder)
    LCD_DisplayFourthLine(thd_i_avg, 2); // Avg % (Placeholder)

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_COMBO, true); // % + THD
    break;
  }

    // ---------------------------------------------------------------------------
    // Individual Harmonics (L-L)
    // ---------------------------------------------------------------------------

  case PAGE_HARM_VLL_H3: // Harmonics H3 L-L
  {
    LCD_DisplayFifthLineString("HARM H3 "); // Title
    // Placeholder data
    LCD_DisplayTopLine(0.00, 2);    // R-Y %
    LCD_DisplaySecondLine(0.00, 2); // Y-B %
    LCD_DisplayThirdLine(0.00, 2);  // B-R %
    LCD_DisplayFourthLine(0.00, 2); // Avg %

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_LINE, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true); // V + % + THD
    break;
  }

  case PAGE_HARM_VLL_H5: {
    LCD_DisplayFifthLineString("HARM H5 "); // Title
    // Placeholder data
    LCD_DisplayTopLine(0.00, 2);
    LCD_DisplaySecondLine(0.00, 2);
    LCD_DisplayThirdLine(0.00, 2);
    LCD_DisplayFourthLine(0.00, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_LINE, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
    break;
  }

  case PAGE_HARM_VLL_H7: {
    LCD_DisplayFifthLineString("HARM H7 "); // Title
    // Placeholder data
    LCD_DisplayTopLine(0.00, 2);
    LCD_DisplaySecondLine(0.00, 2);
    LCD_DisplayThirdLine(0.00, 2);
    LCD_DisplayFourthLine(0.00, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_LINE, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
    break;
  }

  case PAGE_HARM_VLL_H9: {
    LCD_DisplayFifthLineString("HARM H9 "); // Title
    // Placeholder data
    LCD_DisplayTopLine(0.00, 2);
    LCD_DisplaySecondLine(0.00, 2);
    LCD_DisplayThirdLine(0.00, 2);
    LCD_DisplayFourthLine(0.00, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_LINE, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
    break;
  }

  case PAGE_HARM_VLL_H11: {
    LCD_DisplayFifthLineString("HARM H11"); // Title
    // Placeholder data
    LCD_DisplayTopLine(0.00, 2);
    LCD_DisplaySecondLine(0.00, 2);
    LCD_DisplayThirdLine(0.00, 2);
    LCD_DisplayFourthLine(0.00, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_LINE, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
    break;
  }

  case PAGE_HARM_VLL_H13: {
    LCD_DisplayFifthLineString("HARM H13"); // Title
    // Placeholder data
    LCD_DisplayTopLine(0.00, 2);
    LCD_DisplaySecondLine(0.00, 2);
    LCD_DisplayThirdLine(0.00, 2);
    LCD_DisplayFourthLine(0.00, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_LINE, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
    break;
  }

  case PAGE_HARM_VLL_H15: {
    LCD_DisplayFifthLineString("HARM H15"); // Title
    // Placeholder data
    LCD_DisplayTopLine(0.00, 2);
    LCD_DisplaySecondLine(0.00, 2);
    LCD_DisplayThirdLine(0.00, 2);
    LCD_DisplayFourthLine(0.00, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_LINE, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
    break;
  }

  case PAGE_HARM_VLL_H17: {
    LCD_DisplayFifthLineString("HARM H17"); // Title
    // Placeholder data
    LCD_DisplayTopLine(0.00, 2);
    LCD_DisplaySecondLine(0.00, 2);
    LCD_DisplayThirdLine(0.00, 2);
    LCD_DisplayFourthLine(0.00, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_LINE, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
    break;
  }

    // ---------------------------------------------------------------------------
    // Individual Harmonics (L-N)
    // ---------------------------------------------------------------------------

  case PAGE_HARM_VLN_H3: // Harmonics H3 L-N
  {
    LCD_DisplayFifthLineString("HARM H3 "); // Title

    float h_a = (float)((int16_t)VAFE.RMS[P3_AVHR3]) / 16384.0f * 100.0f;
    float h_b = (float)((int16_t)VAFE.RMS[P3_BVHR3]) / 16384.0f * 100.0f;
    float h_c = (float)((int16_t)VAFE.RMS[P3_CVHR3]) / 16384.0f * 100.0f;
    float h_avg = (h_a + h_b + h_c) / 3.0f;

    LCD_DisplayTopLine(h_a, 2);      // R-N %
    LCD_DisplaySecondLine(h_b, 2);   // Y-N %
    LCD_DisplayThirdLine(h_c, 2);    // B-N %
    LCD_DisplayFourthLine(h_avg, 2); // Avg %

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_NEUTRAL, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true); // V + % + THD
    break;
  }

  case PAGE_HARM_VLN_H5: {
    LCD_DisplayFifthLineString("HARM H5 "); // Title

    float h_a = (float)((int16_t)VAFE.RMS[P3_AVHR5]) / 16384.0f * 100.0f;
    float h_b = (float)((int16_t)VAFE.RMS[P3_BVHR5]) / 16384.0f * 100.0f;
    float h_c = (float)((int16_t)VAFE.RMS[P3_CVHR5]) / 16384.0f * 100.0f;
    float h_avg = (h_a + h_b + h_c) / 3.0f;

    LCD_DisplayTopLine(h_a, 2);
    LCD_DisplaySecondLine(h_b, 2);
    LCD_DisplayThirdLine(h_c, 2);
    LCD_DisplayFourthLine(h_avg, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_NEUTRAL, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
    break;
  }

  case PAGE_HARM_VLN_H7: {
    LCD_DisplayFifthLineString("HARM H7 "); // Title

    float h_a = (float)((int16_t)VAFE.RMS[P3_AVHR7]) / 16384.0f * 100.0f;
    float h_b = (float)((int16_t)VAFE.RMS[P3_BVHR7]) / 16384.0f * 100.0f;
    float h_c = (float)((int16_t)VAFE.RMS[P3_CVHR7]) / 16384.0f * 100.0f;
    float h_avg = (h_a + h_b + h_c) / 3.0f;

    LCD_DisplayTopLine(h_a, 2);
    LCD_DisplaySecondLine(h_b, 2);
    LCD_DisplayThirdLine(h_c, 2);
    LCD_DisplayFourthLine(h_avg, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_NEUTRAL, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
    break;
  }

  case PAGE_HARM_VLN_H9: {
    LCD_DisplayFifthLineString("HARM H9 "); // Title

    float h_a = (float)((int16_t)VAFE.RMS[P3_AVHR9]) / 16384.0f * 100.0f;
    float h_b = (float)((int16_t)VAFE.RMS[P3_BVHR9]) / 16384.0f * 100.0f;
    float h_c = (float)((int16_t)VAFE.RMS[P3_CVHR9]) / 16384.0f * 100.0f;
    float h_avg = (h_a + h_b + h_c) / 3.0f;

    LCD_DisplayTopLine(h_a, 2);
    LCD_DisplaySecondLine(h_b, 2);
    LCD_DisplayThirdLine(h_c, 2);
    LCD_DisplayFourthLine(h_avg, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_NEUTRAL, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
    break;
  }

  case PAGE_HARM_VLN_H11: {
    LCD_DisplayFifthLineString("HARM H11"); // Title

    float h_a = (float)((int16_t)VAFE.RMS[P3_AVHR11]) / 16384.0f * 100.0f;
    float h_b = (float)((int16_t)VAFE.RMS[P3_BVHR11]) / 16384.0f * 100.0f;
    float h_c = (float)((int16_t)VAFE.RMS[P3_CVHR11]) / 16384.0f * 100.0f;
    float h_avg = (h_a + h_b + h_c) / 3.0f;

    LCD_DisplayTopLine(h_a, 2);
    LCD_DisplaySecondLine(h_b, 2);
    LCD_DisplayThirdLine(h_c, 2);
    LCD_DisplayFourthLine(h_avg, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_NEUTRAL, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
    break;
  }

  case PAGE_HARM_VLN_H13: {
    LCD_DisplayFifthLineString("HARM H13"); // Title

    float h_a = (float)((int16_t)VAFE.RMS[P3_AVHR13]) / 16384.0f * 100.0f;
    float h_b = (float)((int16_t)VAFE.RMS[P3_BVHR13]) / 16384.0f * 100.0f;
    float h_c = (float)((int16_t)VAFE.RMS[P3_CVHR13]) / 16384.0f * 100.0f;
    float h_avg = (h_a + h_b + h_c) / 3.0f;

    LCD_DisplayTopLine(h_a, 2);
    LCD_DisplaySecondLine(h_b, 2);
    LCD_DisplayThirdLine(h_c, 2);
    LCD_DisplayFourthLine(h_avg, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_NEUTRAL, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
    break;
  }

  case PAGE_HARM_VLN_H15: {
    LCD_DisplayFifthLineString("HARM H15"); // Title

    float h_a = (float)((int16_t)VAFE.RMS[P3_AVHR15]) / 16384.0f * 100.0f;
    float h_b = (float)((int16_t)VAFE.RMS[P3_BVHR15]) / 16384.0f * 100.0f;
    float h_c = (float)((int16_t)VAFE.RMS[P3_CVHR15]) / 16384.0f * 100.0f;
    float h_avg = (h_a + h_b + h_c) / 3.0f;

    LCD_DisplayTopLine(h_a, 2);
    LCD_DisplaySecondLine(h_b, 2);
    LCD_DisplayThirdLine(h_c, 2);
    LCD_DisplayFourthLine(h_avg, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_NEUTRAL, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
    break;
  }

  case PAGE_HARM_VLN_H17: {
    LCD_DisplayFifthLineString("HARM H17"); // Title

    float h_a = (float)((int16_t)VAFE.RMS[P3_AVHR17]) / 16384.0f * 100.0f;
    float h_b = (float)((int16_t)VAFE.RMS[P3_BVHR17]) / 16384.0f * 100.0f;
    float h_c = (float)((int16_t)VAFE.RMS[P3_CVHR17]) / 16384.0f * 100.0f;
    float h_avg = (h_a + h_b + h_c) / 3.0f;

    LCD_DisplayTopLine(h_a, 2);
    LCD_DisplaySecondLine(h_b, 2);
    LCD_DisplayThirdLine(h_c, 2);
    LCD_DisplayFourthLine(h_avg, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_NEUTRAL, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
    break;
  }

    // ---------------------------------------------------------------------------
    // Individual Harmonics (Current)
    // ---------------------------------------------------------------------------

  case PAGE_HARM_I_H3: // Harmonics H3 Current
  {
    LCD_DisplayFifthLineString("HARM H3 "); // Title

    float h_a = (float)((int16_t)VAFE.RMS[P3_AIHR3]) / 16384.0f * 100.0f;
    float h_b = (float)((int16_t)VAFE.RMS[P3_BIHR3]) / 16384.0f * 100.0f;
    float h_c = (float)((int16_t)VAFE.RMS[P3_CIHR3]) / 16384.0f * 100.0f;
    float h_avg = (h_a + h_b + h_c) / 3.0f;

    LCD_DisplayTopLine(h_a, 2);      // R %
    LCD_DisplaySecondLine(h_b, 2);   // Y %
    LCD_DisplayThirdLine(h_c, 2);    // B %
    LCD_DisplayFourthLine(h_avg, 2); // Avg %

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_CURRENT, true); // I + % + THD
    break;
  }

  case PAGE_HARM_I_H5: {
    LCD_DisplayFifthLineString("HARM H5 "); // Title

    float h_a = (float)((int16_t)VAFE.RMS[P3_AIHR5]) / 16384.0f * 100.0f;
    float h_b = (float)((int16_t)VAFE.RMS[P3_BIHR5]) / 16384.0f * 100.0f;
    float h_c = (float)((int16_t)VAFE.RMS[P3_CIHR5]) / 16384.0f * 100.0f;
    float h_avg = (h_a + h_b + h_c) / 3.0f;

    LCD_DisplayTopLine(h_a, 2);
    LCD_DisplaySecondLine(h_b, 2);
    LCD_DisplayThirdLine(h_c, 2);
    LCD_DisplayFourthLine(h_avg, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_CURRENT, true);
    break;
  }

  case PAGE_HARM_I_H7: {
    LCD_DisplayFifthLineString("HARM H7 "); // Title

    float h_a = (float)((int16_t)VAFE.RMS[P3_AIHR7]) / 16384.0f * 100.0f;
    float h_b = (float)((int16_t)VAFE.RMS[P3_BIHR7]) / 16384.0f * 100.0f;
    float h_c = (float)((int16_t)VAFE.RMS[P3_CIHR7]) / 16384.0f * 100.0f;
    float h_avg = (h_a + h_b + h_c) / 3.0f;

    LCD_DisplayTopLine(h_a, 2);
    LCD_DisplaySecondLine(h_b, 2);
    LCD_DisplayThirdLine(h_c, 2);
    LCD_DisplayFourthLine(h_avg, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_CURRENT, true);
    break;
  }

  case PAGE_HARM_I_H9: {
    LCD_DisplayFifthLineString("HARM H9 "); // Title

    float h_a = (float)((int16_t)VAFE.RMS[P3_AIHR9]) / 16384.0f * 100.0f;
    float h_b = (float)((int16_t)VAFE.RMS[P3_BIHR9]) / 16384.0f * 100.0f;
    float h_c = (float)((int16_t)VAFE.RMS[P3_CIHR9]) / 16384.0f * 100.0f;
    float h_avg = (h_a + h_b + h_c) / 3.0f;

    LCD_DisplayTopLine(h_a, 2);
    LCD_DisplaySecondLine(h_b, 2);
    LCD_DisplayThirdLine(h_c, 2);
    LCD_DisplayFourthLine(h_avg, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_CURRENT, true);
    break;
  }

  case PAGE_HARM_I_H11: {
    LCD_DisplayFifthLineString("HARM H11"); // Title

    float h_a = (float)((int16_t)VAFE.RMS[P3_AIHR11]) / 16384.0f * 100.0f;
    float h_b = (float)((int16_t)VAFE.RMS[P3_BIHR11]) / 16384.0f * 100.0f;
    float h_c = (float)((int16_t)VAFE.RMS[P3_CIHR11]) / 16384.0f * 100.0f;
    float h_avg = (h_a + h_b + h_c) / 3.0f;

    LCD_DisplayTopLine(h_a, 2);
    LCD_DisplaySecondLine(h_b, 2);
    LCD_DisplayThirdLine(h_c, 2);
    LCD_DisplayFourthLine(h_avg, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_CURRENT, true);
    break;
  }

  case PAGE_HARM_I_H13: {
    LCD_DisplayFifthLineString("HARM H13"); // Title

    float h_a = (float)((int16_t)VAFE.RMS[P3_AIHR13]) / 16384.0f * 100.0f;
    float h_b = (float)((int16_t)VAFE.RMS[P3_BIHR13]) / 16384.0f * 100.0f;
    float h_c = (float)((int16_t)VAFE.RMS[P3_CIHR13]) / 16384.0f * 100.0f;
    float h_avg = (h_a + h_b + h_c) / 3.0f;

    LCD_DisplayTopLine(h_a, 2);
    LCD_DisplaySecondLine(h_b, 2);
    LCD_DisplayThirdLine(h_c, 2);
    LCD_DisplayFourthLine(h_avg, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_CURRENT, true);
    break;
  }

  case PAGE_HARM_I_H15: {
    LCD_DisplayFifthLineString("HARM H15"); // Title

    float h_a = (float)((int16_t)VAFE.RMS[P3_AIHR15]) / 16384.0f * 100.0f;
    float h_b = (float)((int16_t)VAFE.RMS[P3_BIHR15]) / 16384.0f * 100.0f;
    float h_c = (float)((int16_t)VAFE.RMS[P3_CIHR15]) / 16384.0f * 100.0f;
    float h_avg = (h_a + h_b + h_c) / 3.0f;

    LCD_DisplayTopLine(h_a, 2);
    LCD_DisplaySecondLine(h_b, 2);
    LCD_DisplayThirdLine(h_c, 2);
    LCD_DisplayFourthLine(h_avg, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_CURRENT, true);
    break;
  }

  case PAGE_HARM_I_H17: {
    LCD_DisplayFifthLineString("HARM H17"); // Title

    float h_a = (float)((int16_t)VAFE.RMS[P3_AIHR17]) / 16384.0f * 100.0f;
    float h_b = (float)((int16_t)VAFE.RMS[P3_BIHR17]) / 16384.0f * 100.0f;
    float h_c = (float)((int16_t)VAFE.RMS[P3_CIHR17]) / 16384.0f * 100.0f;
    float h_avg = (h_a + h_b + h_c) / 3.0f;

    LCD_DisplayTopLine(h_a, 2);
    LCD_DisplaySecondLine(h_b, 2);
    LCD_DisplayThirdLine(h_c, 2);
    LCD_DisplayFourthLine(h_avg, 2);

    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_AVG, true);
    LCD_Icon_SetState(ANN_THD_CURRENT, true);
    break;
  }

    // ---------------------------------------------------------------------------
    // Energy
    // ---------------------------------------------------------------------------

  case PAGE_ENERGY_KWH: // Active Energy (kWh)
  {
    LCD_DisplayFifthLineString("ACTIVE  "); // Title

    // AFE energy registers are 16-bit BCD.
    // Scale by power_ratio, then divide by 1000.0 to get kWh.
    float kwh_import =
        ((float)VAFE.RMS[P3_APenergyT] * AFE_LSB_TO_WH * power_ratio) / 1000.0f;
    float kwh_export =
        ((float)VAFE.RMS[P3_ANenergyT] * AFE_LSB_TO_WH * power_ratio) / 1000.0f;
    float kwh_net = kwh_import - kwh_export;
    float kwh_total = kwh_import + kwh_export;

    LCD_DisplayTopLine(kwh_import, 2);    // Import
    LCD_DisplaySecondLine(kwh_export, 2); // Export
    LCD_DisplayThirdLine(kwh_net, 2);     // Net (Imp-Exp)
    LCD_DisplayFourthLine(kwh_total, 2);  // Total (Imp+Exp)

    LCD_Icon_SetState(ANN_KWH, true);
    LCD_Icon_SetState(ANN_IMPORT, true);
    LCD_Icon_SetState(ANN_EXPORT, true);
    LCD_Icon_SetState(ANN_TOTAL, true);
    break;
  }

  case PAGE_ENERGY_KVARH: // Reactive Energy (kVARh)
  {
    LCD_DisplayFifthLineString("REACTIVE"); // Title

    // AFE provides reactive energy (lag/lead)
    float kvarh_import =
        ((float)VAFE.RMS[P3_RPenergyT] * AFE_LSB_TO_WH * power_ratio) / 1000.0f;
    float kvarh_export =
        ((float)VAFE.RMS[P3_RNenergyT] * AFE_LSB_TO_WH * power_ratio) / 1000.0f;
    float kvarh_net = kvarh_import - kvarh_export;
    float kvarh_total = kvarh_import + kvarh_export;

    LCD_DisplayTopLine(kvarh_import, 2);    // Import
    LCD_DisplaySecondLine(kvarh_export, 2); // Export
    LCD_DisplayThirdLine(kvarh_net, 2);     // Net
    LCD_DisplayFourthLine(kvarh_total, 2);  // Total

    LCD_Icon_SetState(ANN_KVARH, true);
    LCD_Icon_SetState(ANN_IMPORT, true);
    LCD_Icon_SetState(ANN_EXPORT, true);
    LCD_Icon_SetState(ANN_TOTAL, true);
    break;
  }

  case PAGE_ENERGY_KVAH: // Apparent Energy (kVAh)
  {
    LCD_DisplayFifthLineString("APPARENT"); // Title

    // AFE provides per-phase apparent energy. We sum them.
    float kvah_a =
        ((float)VAFE.RMS[P3_SenergyA] * AFE_LSB_TO_WH * power_ratio) / 1000.0f;
    float kvah_b =
        ((float)VAFE.RMS[P3_SenergyB] * AFE_LSB_TO_WH * power_ratio) / 1000.0f;
    float kvah_c =
        ((float)VAFE.RMS[P3_SenergyC] * AFE_LSB_TO_WH * power_ratio) / 1000.0f;
    float kvah_total = kvah_a + kvah_b + kvah_c;

    // Spec asks for Import/Export/Net/Total, but AFE only gives
    // total per phase. We will show per-phase and total.
    LCD_DisplayTopLine(kvah_a, 2);        // Phase A
    LCD_DisplaySecondLine(kvah_b, 2);     // Phase B
    LCD_DisplayThirdLine(kvah_c, 2);      // Phase C
    LCD_DisplayFourthLine(kvah_total, 2); // Total

    LCD_Icon_SetState(ANN_KVAH, true);
    LCD_Icon_SetState(ANN_PHASE_A, true);
    LCD_Icon_SetState(ANN_PHASE_B, true);
    LCD_Icon_SetState(ANN_PHASE_C, true);
    LCD_Icon_SetState(ANN_TOTAL, true);
    break;
  }

  case PAGE_ENERGY_KVARH_LAG: // Reactive Energy Lag
  {
    LCD_DisplayFifthLineString("REACT LG"); // Title

    // This is "Reactive Energy Inductive" (RPenergy)
    // Spec asks for Import/Export/Total. AFE provides Total Import.
    float kvarh_lag_imp =
        ((float)VAFE.RMS[P3_RPenergyT] * AFE_LSB_TO_WH * power_ratio) / 1000.0f;

    LCD_DisplayTopLine(kvarh_lag_imp, 2);   // Import
    LCD_DisplaySecondLine(0.00, 2);         // Export (N/A)
    LCD_DisplayThirdLine(kvarh_lag_imp, 2); // Total

    LCD_Icon_SetState(ANN_KVARH, true);
    LCD_Icon_SetState(ANN_INDUCTIVE, true);
    LCD_Icon_SetState(ANN_IMPORT, true);
    LCD_Icon_SetState(ANN_EXPORT, true);
    LCD_Icon_SetState(ANN_TOTAL, true);
    break;
  }

  case PAGE_ENERGY_KVARH_LEAD: // Reactive Energy Lead
  {
    LCD_DisplayFifthLineString("REACT LD"); // Title

    // This is "Reactive Energy Capacitive" (RNenergy)
    // Spec asks for Import/Export/Total. AFE provides Total "Import"
    // (consumption).
    float kvarh_lead_imp =
        ((float)VAFE.RMS[P3_RNenergyT] * AFE_LSB_TO_WH * power_ratio) / 1000.0f;

    LCD_DisplayTopLine(kvarh_lead_imp, 2);   // Import
    LCD_DisplaySecondLine(0.00, 2);          // Export (N/A)
    LCD_DisplayThirdLine(kvarh_lead_imp, 2); // Total

    LCD_Icon_SetState(ANN_KVARH, true);
    LCD_Icon_SetState(ANN_CAPACITIVE, true);
    LCD_Icon_SetState(ANN_IMPORT, true);
    LCD_Icon_SetState(ANN_EXPORT, true);
    LCD_Icon_SetState(ANN_TOTAL, true);
    break;
  }

    // ---------------------------------------------------------------------------
    // TOU Slots
    // ---------------------------------------------------------------------------

  case PAGE_TOU_SLOT_1: {
    LCD_DisplayFifthLineString("TOUSLOT1"); // Title

    // Placeholder data, TOU logic not yet implemented
    LCD_DisplayTopLine(0.00, 2);    // Active (kWh)
    LCD_DisplaySecondLine(0.00, 2); // Reactive (kVArh)
    LCD_DisplayThirdLine(0.00, 2);  // Apparent (kVAh)

    LCD_Icon_SetState(ANN_KWH, true);
    LCD_Icon_SetState(ANN_KVARH, true);
    LCD_Icon_SetState(ANN_KVAH, true);
    break;
  }

  case PAGE_TOU_SLOT_2: {
    LCD_DisplayFifthLineString("TOUSLOT2"); // Title

    // Placeholder data
    LCD_DisplayTopLine(0.00, 2);    // Active (kWh)
    LCD_DisplaySecondLine(0.00, 2); // Reactive (kVArh)
    LCD_DisplayThirdLine(0.00, 2);  // Apparent (kVAh)

    LCD_Icon_SetState(ANN_KWH, true);
    LCD_Icon_SetState(ANN_KVARH, true);
    LCD_Icon_SetState(ANN_KVAH, true);
    break;
  }

  case PAGE_TOU_SLOT_3: {
    LCD_DisplayFifthLineString("TOUSLOT3"); // Title

    // Placeholder data
    LCD_DisplayTopLine(0.00, 2);    // Active (kWh)
    LCD_DisplaySecondLine(0.00, 2); // Reactive (kVArh)
    LCD_DisplayThirdLine(0.00, 2);  // Apparent (kVAh)

    LCD_Icon_SetState(ANN_KWH, true);
    LCD_Icon_SetState(ANN_KVARH, true);
    LCD_Icon_SetState(ANN_KVAH, true);
    break;
  }

  case PAGE_TOU_SLOT_4: {
    LCD_DisplayFifthLineString("TOUSLOT4"); // Title

    // Placeholder data
    LCD_DisplayTopLine(0.00, 2);    // Active (kWh)
    LCD_DisplaySecondLine(0.00, 2); // Reactive (kVArh)
    LCD_DisplayThirdLine(0.00, 2);  // Apparent (kVAh)

    LCD_Icon_SetState(ANN_KWH, true);
    LCD_Icon_SetState(ANN_KVARH, true);
    LCD_Icon_SetState(ANN_KVAH, true);
    break;
  }

    // ---------------------------------------------------------------------------
    // DG Energy
    // ---------------------------------------------------------------------------

  case PAGE_ENERGY_DG_ACTIVE: // DG Active (kWh)
  {
    LCD_DisplayFifthLineString("dG ACt  ");
    // Scale LSB to kWh
    float dg_kwh = ((float)appmeterData.energy.dg_active_imp * AFE_LSB_TO_WH *
                    power_ratio) /
                   1000.0f;
    LCD_DisplayFourthLine(dg_kwh, 2);

    LCD_Icon_SetState(ANN_KWH, true);
    LCD_Icon_SetState(ANN_GENERATOR, true);
    break;
  }

  case PAGE_ENERGY_DG_REACTIVE: // DG Total Reactive (kVArh)
  {
    LCD_DisplayFifthLineString("dG rEAC ");
    // Sum of Inductive + Capacitive for Total
    float dg_kvarh_ind = (float)appmeterData.energy.dg_reactive_ind;
    float dg_kvarh_cap = (float)appmeterData.energy.dg_reactive_cap;
    float dg_kvarh_tot =
        ((dg_kvarh_ind + dg_kvarh_cap) * AFE_LSB_TO_WH * power_ratio) / 1000.0f;

    LCD_DisplayFourthLine(dg_kvarh_tot, 2);

    LCD_Icon_SetState(ANN_KVARH, true);
    LCD_Icon_SetState(ANN_GENERATOR, true);
    break;
  }

  case PAGE_ENERGY_DG_APPARENT: // DG Apparent (kVAh)
  {
    LCD_DisplayFifthLineString("dG APP  ");
    float dg_kvah =
        ((float)appmeterData.energy.dg_apparent * AFE_LSB_TO_WH * power_ratio) /
        1000.0f;
    LCD_DisplayFourthLine(dg_kvah, 2);

    LCD_Icon_SetState(ANN_KVAH, true);
    LCD_Icon_SetState(ANN_GENERATOR, true);
    break;
  }

  case PAGE_ENERGY_DG_REACTIVE_IND: // DG Reactive Inductive (Lag)
  {
    LCD_DisplayFifthLineString("dG r-Lg ");
    float dg_kvarh_ind = ((float)appmeterData.energy.dg_reactive_ind *
                          AFE_LSB_TO_WH * power_ratio) /
                         1000.0f;
    LCD_DisplayFourthLine(dg_kvarh_ind, 2);

    LCD_Icon_SetState(ANN_KVARH, true);
    LCD_Icon_SetState(ANN_INDUCTIVE, true);
    LCD_Icon_SetState(ANN_GENERATOR, true);
    break;
  }

  case PAGE_ENERGY_DG_REACTIVE_CAP: // DG Reactive Capacitive (Lead)
  {
    LCD_DisplayFifthLineString("dG r-Ld ");
    float dg_kvarh_cap = ((float)appmeterData.energy.dg_reactive_cap *
                          AFE_LSB_TO_WH * power_ratio) /
                         1000.0f;
    LCD_DisplayFourthLine(dg_kvarh_cap, 2);

    LCD_Icon_SetState(ANN_KVARH, true);
    LCD_Icon_SetState(ANN_CAPACITIVE, true);
    LCD_Icon_SetState(ANN_GENERATOR, true);
    break;
  }
    // ---------------------------------------------------------------------------
    // Demand
    // ---------------------------------------------------------------------------

  case PAGE_DEMAND_RISING: // Rising Demand
  {
    LCD_DisplayFifthLineString("rISE dMd"); // Title
    LCD_DisplayFourthLine(appDemandData.rising_kw, 2);
    LCD_DisplaySecondLine(appDemandData.rising_kvar, 2);
    LCD_DisplayTopLine(appDemandData.rising_kva, 2);
    LCD_DisplayThirdLine(appDemandData.rising_i_avg, 2);

    LCD_Icon_SetState(ANN_DEMAND, true);
    LCD_Icon_SetState(ANN_KWATTS, true);
    LCD_Icon_SetState(ANN_KVAR, true);
    LCD_Icon_SetState(ANN_KVA, true);
    LCD_Icon_SetState(ANN_AMPS, true);
    break;
  }

  case PAGE_DEMAND_PREDICTIVE: // Predictive Demand
  {
    LCD_DisplayFifthLineString("PrEd dMd"); // Title

    // Display the calculated predictive values
    LCD_DisplayTopLine(appDemandData.pred_kva, 2);     // kVA
    LCD_DisplaySecondLine(appDemandData.pred_kvar, 2); // kVAR
    LCD_DisplayThirdLine(appDemandData.pred_i_avg,
                         2); // Amps (Compromise location)
    LCD_DisplayFourthLine(appDemandData.pred_kw, 2); // kW

    // Enable Icons
    LCD_Icon_SetState(ANN_DEMAND, true);
    LCD_Icon_SetState(ANN_KWATTS, true);
    LCD_Icon_SetState(ANN_KVAR, true);
    LCD_Icon_SetState(ANN_KVA, true);
    LCD_Icon_SetState(ANN_AMPS, true);
    break;
  }

  case PAGE_DEMAND_LAST: // Last Demand
  {
    LCD_DisplayFifthLineString("LASt dMd"); // Title

    LCD_DisplayFourthLine(appDemandData.last_kw, 2);
    LCD_DisplaySecondLine(appDemandData.last_kvar, 2);
    LCD_DisplayTopLine(appDemandData.last_kva, 2);
    LCD_DisplayThirdLine(appDemandData.last_i_avg, 2);

    LCD_Icon_SetState(ANN_DEMAND, true);
    LCD_Icon_SetState(ANN_KWATTS, true);
    LCD_Icon_SetState(ANN_KVAR, true);
    LCD_Icon_SetState(ANN_KVA, true);
    LCD_Icon_SetState(ANN_AMPS, true);
    LCD_Icon_SetState(ANN_AVG, true);
    break;
  }

  case PAGE_DEMAND_PEAK: // Peak Demand
  {
    // Set Title based on View Mode
    if (applcdData.view_mode == VIEW_MODE_DATE)
      LCD_DisplayFifthLineString("Pk dAtE ");
    else if (applcdData.view_mode == VIEW_MODE_TIME)
      LCD_DisplayFifthLineString("Pk tIME ");
    else
      LCD_DisplayFifthLineString("PEAK dMd");

    // Get Data (false for 'is_min' because Peak is always Max)
    float v1 =
        get_view_data(&appDemandData.peak_kva, false, applcdData.view_mode);
    float v2 =
        get_view_data(&appDemandData.peak_kvar, false, applcdData.view_mode);
    float v3 =
        get_view_data(&appDemandData.peak_i_avg, false, applcdData.view_mode);
    float v4 =
        get_view_data(&appDemandData.peak_kw, false, applcdData.view_mode);

    // Determine precision (2 decimals for values, 2 for Date/Time)
    int prec = 2;

    // Display
    LCD_DisplayTopLine(v1, prec);    // kVA
    LCD_DisplaySecondLine(v2, prec); // kVAR
    LCD_DisplayThirdLine(v3, prec);  // Amps
    LCD_DisplayFourthLine(v4, prec); // kW

    // Icons
    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      LCD_Icon_SetState(ANN_DEMAND, true);
      LCD_Icon_SetState(ANN_MAX, true);
      LCD_Icon_SetState(ANN_KVA, true);
      LCD_Icon_SetState(ANN_KVAR, true);
      LCD_Icon_SetState(ANN_AMPS, true);
      LCD_Icon_SetState(ANN_KWATTS, true);
    } else {
      // When showing Date/Time, show the Clock icon
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }

    // ---------------------------------------------------------------------------
    // Min/Max Log
    // ---------------------------------------------------------------------------

  case PAGE_MIN_MAX_V_LN: // Min/Max Voltage L-N
  {
    bool is_min = applcdData.min_max_display_is_min;

    // 1. Set Title (No text prefix, rely on Icons)
    if (applcdData.view_mode == VIEW_MODE_DATE)
      LCD_DisplayFifthLineString("   dAtE ");
    else if (applcdData.view_mode == VIEW_MODE_TIME)
      LCD_DisplayFifthLineString("   tIME ");
    else
      LCD_DisplayFifthLineString("   V-LN ");

    // 2. Get Data
    float v1 =
        get_view_data(&appMinMaxData.v_ln[0], is_min, applcdData.view_mode);
    float v2 =
        get_view_data(&appMinMaxData.v_ln[1], is_min, applcdData.view_mode);
    float v3 =
        get_view_data(&appMinMaxData.v_ln[2], is_min, applcdData.view_mode);
    float v4 =
        get_view_data(&appMinMaxData.v_ln[3], is_min, applcdData.view_mode);

    int prec = (applcdData.view_mode == VIEW_MODE_VALUE) ? 1 : 2;

    LCD_DisplayTopLine(v1, prec);
    LCD_DisplaySecondLine(v2, prec);
    LCD_DisplayThirdLine(v3, prec);
    LCD_DisplayFourthLine(v4, prec);

    // 3. Always show Min/Max Icon for context
    LCD_Icon_SetState(is_min ? ANN_MIN : ANN_MAX, true);

    // 4. Context specific icons
    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      LCD_Icon_SetState(ANN_PHASE_A, true);
      LCD_Icon_SetState(ANN_PHASE_B, true);
      LCD_Icon_SetState(ANN_PHASE_C, true);
      LCD_Icon_SetState(ANN_AVG, true);
      LCD_Icon_SetState(ANN_VOLTS, true);
    } else {
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }

  case PAGE_MIN_MAX_V_LL: // Min/Max Voltage L-L
  {
    bool is_min = applcdData.min_max_display_is_min;

    if (applcdData.view_mode == VIEW_MODE_DATE)
      LCD_DisplayFifthLineString("   dAtE ");
    else if (applcdData.view_mode == VIEW_MODE_TIME)
      LCD_DisplayFifthLineString("   tIME ");
    else
      LCD_DisplayFifthLineString("   V-LL ");

    float v1 =
        get_view_data(&appMinMaxData.v_ll[0], is_min, applcdData.view_mode);
    float v2 =
        get_view_data(&appMinMaxData.v_ll[1], is_min, applcdData.view_mode);
    float v3 =
        get_view_data(&appMinMaxData.v_ll[2], is_min, applcdData.view_mode);
    float v4 =
        get_view_data(&appMinMaxData.v_ll[3], is_min, applcdData.view_mode);

    int prec = (applcdData.view_mode == VIEW_MODE_VALUE) ? 1 : 2;

    LCD_DisplayTopLine(v1, prec);
    LCD_DisplaySecondLine(v2, prec);
    LCD_DisplayThirdLine(v3, prec);
    LCD_DisplayFourthLine(v4, prec);

    LCD_Icon_SetState(is_min ? ANN_MIN : ANN_MAX, true);

    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      LCD_Icon_SetState(ANN_PHASE_A, true);
      LCD_Icon_SetState(ANN_PHASE_B, true);
      LCD_Icon_SetState(ANN_PHASE_C, true);
      LCD_Icon_SetState(ANN_LINE, true);
      LCD_Icon_SetState(ANN_AVG, true);
      LCD_Icon_SetState(ANN_VOLTS, true);
    } else {
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }

  case PAGE_MIN_MAX_I: // Min/Max Current
  {
    bool is_min = applcdData.min_max_display_is_min;

    if (applcdData.view_mode == VIEW_MODE_DATE)
      LCD_DisplayFifthLineString("   dAtE ");
    else if (applcdData.view_mode == VIEW_MODE_TIME)
      LCD_DisplayFifthLineString("   tIME ");
    else
      LCD_DisplayFifthLineString("   CUrr ");

    float v1 =
        get_view_data(&appMinMaxData.i_line[0], is_min, applcdData.view_mode);
    float v2 =
        get_view_data(&appMinMaxData.i_line[1], is_min, applcdData.view_mode);
    float v3 =
        get_view_data(&appMinMaxData.i_line[2], is_min, applcdData.view_mode);
    float v4 =
        get_view_data(&appMinMaxData.i_line[3], is_min, applcdData.view_mode);

    int prec = 2;

    LCD_DisplayTopLine(v1, prec);
    LCD_DisplaySecondLine(v2, prec);
    LCD_DisplayThirdLine(v3, prec);
    LCD_DisplayFourthLine(v4, prec);

    LCD_Icon_SetState(is_min ? ANN_MIN : ANN_MAX, true);

    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      LCD_Icon_SetState(ANN_PHASE_A, true);
      LCD_Icon_SetState(ANN_PHASE_B, true);
      LCD_Icon_SetState(ANN_PHASE_C, true);
      LCD_Icon_SetState(ANN_AVG, true);
      LCD_Icon_SetState(ANN_AMPS, true);
    } else {
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }

  case PAGE_MIN_MAX_I_N: // Min/Max Neutral Current
  {
    bool is_min = applcdData.min_max_display_is_min;

    if (applcdData.view_mode == VIEW_MODE_DATE)
      LCD_DisplayFifthLineString("   dAtE ");
    else if (applcdData.view_mode == VIEW_MODE_TIME)
      LCD_DisplayFifthLineString("   tIME ");
    else
      LCD_DisplayFifthLineString("   n-Cu ");

    float v1 =
        get_view_data(&appMinMaxData.i_neutral, is_min, applcdData.view_mode);
    int prec = 2;

    LCD_DisplaySecondLine(v1, prec);

    LCD_Icon_SetState(is_min ? ANN_MIN : ANN_MAX, true);

    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      LCD_Icon_SetState(ANN_NEUTRAL, true);
      LCD_Icon_SetState(ANN_AMPS, true);
    } else {
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }

  case PAGE_MIN_MAX_FREQ: // Min/Max Frequency
  {
    bool is_min = applcdData.min_max_display_is_min;

    if (applcdData.view_mode == VIEW_MODE_DATE)
      LCD_DisplayFifthLineString("   dAtE ");
    else if (applcdData.view_mode == VIEW_MODE_TIME)
      LCD_DisplayFifthLineString("   tIME ");
    else
      LCD_DisplayFifthLineString("   FrEq ");

    float v1 = get_view_data(&appMinMaxData.freq, is_min, applcdData.view_mode);
    int prec = 2;

    LCD_DisplayFourthLine(v1, prec);

    LCD_Icon_SetState(is_min ? ANN_MIN : ANN_MAX, true);

    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      LCD_Icon_SetState(ANN_HZ, true);
    } else {
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }

  case PAGE_MIN_MAX_PF: // Min/Max Power Factor
  {
    bool is_min = applcdData.min_max_display_is_min;

    if (applcdData.view_mode == VIEW_MODE_DATE)
      LCD_DisplayFifthLineString("   dAtE ");
    else if (applcdData.view_mode == VIEW_MODE_TIME)
      LCD_DisplayFifthLineString("   tIME ");
    else
      LCD_DisplayFifthLineString("trUE PF  ");

    float v1 =
        get_view_data(&appMinMaxData.pf[0], is_min, applcdData.view_mode);
    float v2 =
        get_view_data(&appMinMaxData.pf[1], is_min, applcdData.view_mode);
    float v3 =
        get_view_data(&appMinMaxData.pf[2], is_min, applcdData.view_mode);
    float v4 =
        get_view_data(&appMinMaxData.pf[3], is_min, applcdData.view_mode);

    int prec = (applcdData.view_mode == VIEW_MODE_VALUE) ? 3 : 2;

    LCD_DisplayTopLine(v1, prec);
    LCD_DisplaySecondLine(v2, prec);
    LCD_DisplayThirdLine(v3, prec);
    LCD_DisplayFourthLine(v4, prec);

    LCD_Icon_SetState(is_min ? ANN_MIN : ANN_MAX, true);

    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      LCD_Icon_SetState(ANN_PHASE_A, true);
      LCD_Icon_SetState(ANN_PHASE_B, true);
      LCD_Icon_SetState(ANN_PHASE_C, true);
      LCD_Icon_SetState(ANN_AVG, true);
      LCD_Icon_SetState(ANN_PF, true);
    } else {
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }

    // [In applcd.c]

  case PAGE_MIN_MAX_DPF: // Min/Max Displacement PF
  {
    bool is_min = applcdData.min_max_display_is_min;

    if (applcdData.view_mode == VIEW_MODE_DATE)
      LCD_DisplayFifthLineString("   dAtE ");
    else if (applcdData.view_mode == VIEW_MODE_TIME)
      LCD_DisplayFifthLineString("   tIME ");
    else
      LCD_DisplayFifthLineString("   dPF  ");

    // Get Data from the new DPF array
    float v1 =
        get_view_data(&appMinMaxData.dpf[0], is_min, applcdData.view_mode);
    float v2 =
        get_view_data(&appMinMaxData.dpf[1], is_min, applcdData.view_mode);
    float v3 =
        get_view_data(&appMinMaxData.dpf[2], is_min, applcdData.view_mode);
    float v4 =
        get_view_data(&appMinMaxData.dpf[3], is_min, applcdData.view_mode);

    int prec = (applcdData.view_mode == VIEW_MODE_VALUE) ? 3 : 2;

    LCD_DisplayTopLine(v1, prec);
    LCD_DisplaySecondLine(v2, prec);
    LCD_DisplayThirdLine(v3, prec);
    LCD_DisplayFourthLine(v4, prec);

    LCD_Icon_SetState(is_min ? ANN_MIN : ANN_MAX, true);

    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      LCD_Icon_SetState(ANN_PHASE_A, true);
      LCD_Icon_SetState(ANN_PHASE_B, true);
      LCD_Icon_SetState(ANN_PHASE_C, true);
      LCD_Icon_SetState(ANN_AVG, true);
      LCD_Icon_SetState(ANN_PF, true); // PF Icon
    } else {
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }
    // ---------------------------------------------------------------------------
    // Page 61: Min/Max Power (Broken into KW, KVAR, KVA)
    // ---------------------------------------------------------------------------

  case PAGE_MIN_MAX_KW: {
    bool is_min = applcdData.min_max_display_is_min;
    SET_MINMAX_TITLE("   kW   ", "   dAtE ", "   tIME ");

    float v1 =
        get_view_data(&appMinMaxData.kw[0], is_min, applcdData.view_mode); // R
    float v2 =
        get_view_data(&appMinMaxData.kw[1], is_min, applcdData.view_mode); // Y
    float v3 =
        get_view_data(&appMinMaxData.kw[2], is_min, applcdData.view_mode); // B
    float v4 = get_view_data(&appMinMaxData.kw[3], is_min,
                             applcdData.view_mode); // Total

    // Scale Watts to kW only if showing values
    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      v1 /= 1000;
      v2 /= 1000;
      v3 /= 1000;
      v4 /= 1000;
    }

    LCD_DisplayTopLine(v1, 2);
    LCD_DisplaySecondLine(v2, 2);
    LCD_DisplayThirdLine(v3, 2);
    LCD_DisplayFourthLine(v4, 2);

    LCD_Icon_SetState(is_min ? ANN_MIN : ANN_MAX, true);
    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      LCD_Icon_SetState(ANN_PHASE_A, true);
      LCD_Icon_SetState(ANN_PHASE_B, true);
      LCD_Icon_SetState(ANN_PHASE_C, true);
      LCD_Icon_SetState(ANN_TOTAL, true);
      LCD_Icon_SetState(ANN_KWATTS, true);
    } else {
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }

  case PAGE_MIN_MAX_KVAR: {
    bool is_min = applcdData.min_max_display_is_min;
    SET_MINMAX_TITLE("   kVAr ", "   dAtE ", "   tIME ");

    float v1 =
        get_view_data(&appMinMaxData.kvar[0], is_min, applcdData.view_mode);
    float v2 =
        get_view_data(&appMinMaxData.kvar[1], is_min, applcdData.view_mode);
    float v3 =
        get_view_data(&appMinMaxData.kvar[2], is_min, applcdData.view_mode);
    float v4 =
        get_view_data(&appMinMaxData.kvar[3], is_min, applcdData.view_mode);

    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      v1 /= 1000;
      v2 /= 1000;
      v3 /= 1000;
      v4 /= 1000;
    }

    LCD_DisplayTopLine(v1, 2);
    LCD_DisplaySecondLine(v2, 2);
    LCD_DisplayThirdLine(v3, 2);
    LCD_DisplayFourthLine(v4, 2);

    LCD_Icon_SetState(is_min ? ANN_MIN : ANN_MAX, true);
    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      LCD_Icon_SetState(ANN_PHASE_A, true);
      LCD_Icon_SetState(ANN_PHASE_B, true);
      LCD_Icon_SetState(ANN_PHASE_C, true);
      LCD_Icon_SetState(ANN_TOTAL, true);
      LCD_Icon_SetState(ANN_KVAR, true);
    } else {
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }

  case PAGE_MIN_MAX_KVA: {
    bool is_min = applcdData.min_max_display_is_min;
    SET_MINMAX_TITLE("   kVA  ", "   dAtE ", "   tIME ");

    float v1 =
        get_view_data(&appMinMaxData.kva[0], is_min, applcdData.view_mode);
    float v2 =
        get_view_data(&appMinMaxData.kva[1], is_min, applcdData.view_mode);
    float v3 =
        get_view_data(&appMinMaxData.kva[2], is_min, applcdData.view_mode);
    float v4 =
        get_view_data(&appMinMaxData.kva[3], is_min, applcdData.view_mode);

    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      v1 /= 1000;
      v2 /= 1000;
      v3 /= 1000;
      v4 /= 1000;
    }

    LCD_DisplayTopLine(v1, 2);
    LCD_DisplaySecondLine(v2, 2);
    LCD_DisplayThirdLine(v3, 2);
    LCD_DisplayFourthLine(v4, 2);

    LCD_Icon_SetState(is_min ? ANN_MIN : ANN_MAX, true);
    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      LCD_Icon_SetState(ANN_PHASE_A, true);
      LCD_Icon_SetState(ANN_PHASE_B, true);
      LCD_Icon_SetState(ANN_PHASE_C, true);
      LCD_Icon_SetState(ANN_TOTAL, true);
      LCD_Icon_SetState(ANN_KVA, true);
    } else {
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }

    // ---------------------------------------------------------------------------
    // Page 62: Min/Max THD (Broken into V-LN, V-LL, I)
    // ---------------------------------------------------------------------------

  case PAGE_MIN_MAX_THD_VLN: {
    bool is_min = applcdData.min_max_display_is_min;
    SET_MINMAX_TITLE("tHd V-Ln", "   dAtE ", "   tIME ");

    float v1 =
        get_view_data(&appMinMaxData.thd_vln[0], is_min, applcdData.view_mode);
    float v2 =
        get_view_data(&appMinMaxData.thd_vln[1], is_min, applcdData.view_mode);
    float v3 =
        get_view_data(&appMinMaxData.thd_vln[2], is_min, applcdData.view_mode);
    float v4 = (v1 + v2 + v3) / 3.0f; // Calc avg on fly for display

    LCD_DisplayTopLine(v1, 2);
    LCD_DisplaySecondLine(v2, 2);
    LCD_DisplayThirdLine(v3, 2);
    LCD_DisplayFourthLine(v4, 2);

    LCD_Icon_SetState(is_min ? ANN_MIN : ANN_MAX, true);
    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
      LCD_Icon_SetState(ANN_NEUTRAL, true);
    } else {
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }

  case PAGE_MIN_MAX_THD_VLL: {
    bool is_min = applcdData.min_max_display_is_min;
    SET_MINMAX_TITLE("tHd V-LL", "   dAtE ", "   tIME ");

    // Using placeholders 0.00
    float v1 =
        get_view_data(&appMinMaxData.thd_vll[0], is_min, applcdData.view_mode);
    float v2 =
        get_view_data(&appMinMaxData.thd_vll[1], is_min, applcdData.view_mode);
    float v3 =
        get_view_data(&appMinMaxData.thd_vll[2], is_min, applcdData.view_mode);
    float v4 = 0.0f;

    LCD_DisplayTopLine(v1, 2);
    LCD_DisplaySecondLine(v2, 2);
    LCD_DisplayThirdLine(v3, 2);
    LCD_DisplayFourthLine(v4, 2);

    LCD_Icon_SetState(is_min ? ANN_MIN : ANN_MAX, true);
    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
      LCD_Icon_SetState(ANN_LINE, true);
    } else {
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }

  case PAGE_MIN_MAX_THD_I: {
    bool is_min = applcdData.min_max_display_is_min;
    SET_MINMAX_TITLE("tHd CUrr", "   dAtE ", "   tIME ");

    float v1 =
        get_view_data(&appMinMaxData.thd_i[0], is_min, applcdData.view_mode);
    float v2 =
        get_view_data(&appMinMaxData.thd_i[1], is_min, applcdData.view_mode);
    float v3 =
        get_view_data(&appMinMaxData.thd_i[2], is_min, applcdData.view_mode);
    float v4 = (v1 + v2 + v3) / 3.0f;

    LCD_DisplayTopLine(v1, 2);
    LCD_DisplaySecondLine(v2, 2);
    LCD_DisplayThirdLine(v3, 2);
    LCD_DisplayFourthLine(v4, 2);

    LCD_Icon_SetState(is_min ? ANN_MIN : ANN_MAX, true);
    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      LCD_Icon_SetState(ANN_THD_CURRENT, true);
    } else {
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }
  case PAGE_MIN_MAX_thd_VLN: {
    bool is_min = applcdData.min_max_display_is_min;
    SET_MINMAX_TITLE("thd V-Ln", "   dAtE ", "   tIME ");

    // 1. Get Uppercase THD stored values
    float THD_1 =
        get_view_data(&appMinMaxData.thd_vln[0], is_min, applcdData.view_mode);
    float THD_2 =
        get_view_data(&appMinMaxData.thd_vln[1], is_min, applcdData.view_mode);
    float THD_3 =
        get_view_data(&appMinMaxData.thd_vln[2], is_min, applcdData.view_mode);

    // 2. Convert to lowercase thd (if showing values)
    float v1, v2, v3, v4;

    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      v1 = calculate_thd_r(THD_1);
      v2 = calculate_thd_r(THD_2);
      v3 = calculate_thd_r(THD_3);
      v4 = (v1 + v2 + v3) / 3.0f;
    } else {
      // For Date/Time, passthrough the raw timestamp from the THD entry
      v1 = THD_1;
      v2 = THD_2;
      v3 = THD_3;
      v4 = 0.0f;
    }

    LCD_DisplayTopLine(v1, 2);
    LCD_DisplaySecondLine(v2, 2);
    LCD_DisplayThirdLine(v3, 2);
    LCD_DisplayFourthLine(v4, 2);

    LCD_Icon_SetState(is_min ? ANN_MIN : ANN_MAX, true);
    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
      LCD_Icon_SetState(ANN_NEUTRAL, true);
    } else {
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }

  case PAGE_MIN_MAX_thd_VLL: {
    bool is_min = applcdData.min_max_display_is_min;
    SET_MINMAX_TITLE("thd V-LL", "   dAtE ", "   tIME ");

    // Using placeholders 0.00 as AFE doesn't provide V-LL THD natively
    float v1 = 0.0f, v2 = 0.0f, v3 = 0.0f, v4 = 0.0f;

    // If you implemented storage for VLL, read it here.
    // Otherwise it stays 0.00.

    LCD_DisplayTopLine(v1, 2);
    LCD_DisplaySecondLine(v2, 2);
    LCD_DisplayThirdLine(v3, 2);
    LCD_DisplayFourthLine(v4, 2);

    LCD_Icon_SetState(is_min ? ANN_MIN : ANN_MAX, true);
    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      LCD_Icon_SetState(ANN_THD_VOLTAGE, true);
      LCD_Icon_SetState(ANN_LINE, true);
    } else {
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }

  case PAGE_MIN_MAX_thd_I: {
    bool is_min = applcdData.min_max_display_is_min;
    SET_MINMAX_TITLE("thd CUrr", "   dAtE ", "   tIME ");

    float THD_1 =
        get_view_data(&appMinMaxData.thd_i[0], is_min, applcdData.view_mode);
    float THD_2 =
        get_view_data(&appMinMaxData.thd_i[1], is_min, applcdData.view_mode);
    float THD_3 =
        get_view_data(&appMinMaxData.thd_i[2], is_min, applcdData.view_mode);

    float v1, v2, v3, v4;

    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      v1 = calculate_thd_r(THD_1);
      v2 = calculate_thd_r(THD_2);
      v3 = calculate_thd_r(THD_3);
      v4 = (v1 + v2 + v3) / 3.0f;
    } else {
      v1 = THD_1;
      v2 = THD_2;
      v3 = THD_3;
      v4 = 0.0f;
    }

    LCD_DisplayTopLine(v1, 2);
    LCD_DisplaySecondLine(v2, 2);
    LCD_DisplayThirdLine(v3, 2);
    LCD_DisplayFourthLine(v4, 2);

    LCD_Icon_SetState(is_min ? ANN_MIN : ANN_MAX, true);
    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      LCD_Icon_SetState(ANN_THD_CURRENT, true);
    } else {
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }
  case PAGE_MIN_MAX_TDD: // Min/Max TDD
  {
    bool is_min = applcdData.min_max_display_is_min;

    // 1. Set Title
    if (applcdData.view_mode == VIEW_MODE_DATE)
      LCD_DisplayFifthLineString("   dAtE ");
    else if (applcdData.view_mode == VIEW_MODE_TIME)
      LCD_DisplayFifthLineString("   tIME ");
    else
      LCD_DisplayFifthLineString("   tdd  ");

    // 2. Get Data (Using Current THD Min/Max as placeholder for TDD)
    // Note: Real TDD requires demand current integration, but we match PAGE_TDD
    // logic here.
    float v1 = get_view_data(&appMinMaxData.thd_i[0], is_min,
                             applcdData.view_mode); // R Phase
    float v2 = get_view_data(&appMinMaxData.thd_i[1], is_min,
                             applcdData.view_mode); // Y Phase
    float v3 = get_view_data(&appMinMaxData.thd_i[2], is_min,
                             applcdData.view_mode); // B Phase

    // Calculate Avg for Line 4 (only valid for values)
    float v4;
    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      v4 = (v1 + v2 + v3) / 3.0f;
    } else {
      // For Date/Time, just show one of them (usually R phase timestamp is
      // representative)
      v4 = v1;
    }

    int prec = 2;

    LCD_DisplayTopLine(v1, prec);
    LCD_DisplaySecondLine(v2, prec);
    LCD_DisplayThirdLine(v3, prec);
    LCD_DisplayFourthLine(v4, prec);

    LCD_Icon_SetState(is_min ? ANN_MIN : ANN_MAX, true);

    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      LCD_Icon_SetState(ANN_PHASE_A, true);
      LCD_Icon_SetState(ANN_PHASE_B, true);
      LCD_Icon_SetState(ANN_PHASE_C, true);
      LCD_Icon_SetState(ANN_AVG, true);
      LCD_Icon_SetState(ANN_THD_COMBO, true); // % + THD icon
    } else {
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }

    // ---------------------------------------------------------------------------
    // Page 63: Min/Max Unbalance (V-LL, V-LN, I)
    // ---------------------------------------------------------------------------

  case PAGE_MIN_MAX_UNB: {
    bool is_min = applcdData.min_max_display_is_min;
    SET_MINMAX_TITLE("   Unb  ", "   dAtE ", "   tIME ");

    float v1 = get_view_data(&appMinMaxData.unb_v_ll, is_min,
                             applcdData.view_mode); // V-LL
    float v2 = get_view_data(&appMinMaxData.unb_v_ln, is_min,
                             applcdData.view_mode); // V-LN
    float v3 = get_view_data(&appMinMaxData.unb_i, is_min,
                             applcdData.view_mode); // Curr

    LCD_DisplayTopLine(v1, 2);    // V-LL Unb
    LCD_DisplaySecondLine(v2, 2); // V-LN Unb
    LCD_DisplayThirdLine(v3, 2);  // I Unb
    LCD_DisplayFourthLine(0.0f, 2);

    LCD_Icon_SetState(is_min ? ANN_MIN : ANN_MAX, true);
    if (applcdData.view_mode == VIEW_MODE_VALUE) {
      // We can't show "V" and "A" simultaneously cleanly, so we show THD (%)
      // icon
      LCD_Icon_SetState(ANN_THD, true);
    } else {
      LCD_Icon_SetState(ANN_DATETIME, true);
    }
    break;
  }

    // ---------------------------------------------------------------------------
    // Device Status
    // ---------------------------------------------------------------------------

  case PAGE_ON_HOUR: // On Hours
  {
    LCD_DisplayFifthLineString("ON HOUR "); // Title

    // Display On Hours (as a float with 2 decimals, e.g., 1234.00)
    LCD_DisplayFourthLine((float)deviceStatus.on_hours, 2);

    LCD_Icon_SetState(ANN_DATETIME, true);
    break;
  }

  case PAGE_RUN_HOUR_IMP: // Run Hours Import
  {
    LCD_DisplayFifthLineString("RUN HOUR"); // Title

    // Display Run Hours
    LCD_DisplayFourthLine((float)deviceStatus.run_hours, 2);

    LCD_Icon_SetState(ANN_DATETIME, true);
    LCD_Icon_SetState(ANN_IMPORT, true);
    break;
  }

  case PAGE_RUN_HOUR_EXP: // Run Hour Export
  {
    LCD_DisplayFifthLineString("RUN HOUR");
    // Placeholder: deviceStatus currently only has one run_hours counter.
    // You will need to add run_hours_exp to app_status.h later.
    LCD_DisplayFourthLine(0.00, 2);
    LCD_Icon_SetState(ANN_DATETIME, true);
    LCD_Icon_SetState(ANN_EXPORT, true);
    break;
  }

  case PAGE_RUN_HOUR_DG: // Run Hour DG
  {
    LCD_DisplayFifthLineString("RUN HOUR");
    LCD_DisplayFourthLine(0.00, 2); // Placeholder
    LCD_Icon_SetState(ANN_DATETIME, true);
    LCD_Icon_SetState(ANN_GENERATOR, true);
    break;
  }

  case PAGE_ACTIVE_LOAD_HOUR: // Active Load Hour
  {
    LCD_DisplayFifthLineString("ACt LOAd");
    LCD_DisplayFourthLine(0.00, 2); // Placeholder
    LCD_Icon_SetState(ANN_DATETIME, true);
    break;
  }

  case PAGE_PWR_INTERRUPTS: // Power Interrupts
  {
    LCD_DisplayFifthLineString("PW INT C"); // Title

    // Display Interrupt Count (as an integer)
    LCD_DisplayFourthLine((float)deviceStatus.pwr_interrupts, 0);

    LCD_Icon_SetState(ANN_MAINS, true);
    break;
  }

  case PAGE_RPM: // RPM
  {
    LCD_DisplayFifthLineString("RPM     "); // Title

    // Read the same values used by Modbus
    float freq = bcd_to_float(VAFE.RMS[Frq], 2);
    uint16_t poles = holding_registers[MOD_POLE];

    // Prevent divide-by-zero, use default of 2 if poles not set
    if (poles == 0) {
      poles = 2;
    }

    // Slip is 0-9999 (for 0.00-99.99), convert to 0.0-0.9999
    float slip_percent = (float)holding_registers[MOD_SLIP] / 10000.0f;

    // Calculate RPM
    float rpm = (120.0f * freq / (float)poles) * (1.0f - slip_percent);

    LCD_DisplayFourthLine(rpm, 0); // Display RPM on line 4 with 0 decimals
    break;
  }

    // ---------------------------------------------------------------------------
    // Date and Time
    // ---------------------------------------------------------------------------

  case PAGE_DATE: {
    char buffer[12];
    RTC_DATE date;
    APPRTC_GetDate(&date);
    uint8_t day = bcd_to_dec(date.day);
    uint8_t month = bcd_to_dec(date.month);
    uint8_t year = bcd_to_dec(date.year);
    snprintf(buffer, sizeof(buffer), "dt%02d%02d%02d", day, month, year);
    LCD_DisplayFifthLineString(buffer);
    LCD_SetDecimalPoint_Row5(R5_DIGIT_D22, true);
    LCD_SetDecimalPoint_Row5(R5_DIGIT_D20, true);
    LCD_Icon_SetState(ANN_DATETIME, true);
  } break;

  case PAGE_TIME: {
    char buffer[9];
    RTC_TIME time;
    APPRTC_GetTime(&time);
    uint8_t hours = bcd_to_dec(time.hours);
    uint8_t minutes = bcd_to_dec(time.minutes);
    uint8_t seconds = bcd_to_dec(time.seconds);
    snprintf(buffer, sizeof(buffer), "ti%02d%02d%02d", hours, minutes, seconds);
    LCD_DisplayFifthLineString(buffer);
    LCD_SetDecimalPoint_Row5(R5_DIGIT_D22, true);
    LCD_SetDecimalPoint_Row5(R5_DIGIT_D20, true);
    LCD_Icon_SetState(ANN_DATETIME, true);
  } break;

  default:
    // Show a default page, e.g., V_LN
    applcdData.currentPage = PAGE_V_LN;
    LCD_DisplayFifthLineString("Volt L-N");
    LCD_DisplayTopLine(bcd_to_float(VAFE.RMS[Ua], 4), 1);
    LCD_DisplaySecondLine(bcd_to_float(VAFE.RMS[Ub], 4), 1);
    LCD_DisplayThirdLine(bcd_to_float(VAFE.RMS[Uc], 4), 1);
    break;
  }

  draw_load_bar_graphs(ct_ratio); // Pass the ct_ratio

  // APPLCD_update();
}

void APPLCD_pause_and_reset_timer(void) {
  applcdData.auto_scroll_enabled = false;
  applcdData.scroll_timer_ms = INACTIVITY_TIMEOUT_MS;
}

void APPLCD_NextPage(void) {
  APPLCD_pause_and_reset_timer();

  applcdData.view_mode = VIEW_MODE_VALUE;
  applcdData.view_toggle_timer = 4000; // Hold Value for 4s before cycling again

  applcdData.currentPage++;
  if (applcdData.currentPage >= PAGE_MAX_COUNT) {
    applcdData.currentPage = (DisplayPageID)0;
  }
  APPLCD_DrawScreen_NoUpdate();
  APPLCD_update();
  applcdData.state = APPLCD_STATE_WAIT_I2C_WRITE;
}

void APPLCD_PreviousPage(void) {
  APPLCD_pause_and_reset_timer();

  applcdData.view_mode = VIEW_MODE_VALUE;
  applcdData.view_toggle_timer = 4000; // Hold Value for 4s before cycling again

  if (applcdData.currentPage == 0) {
    applcdData.currentPage = (DisplayPageID)(PAGE_MAX_COUNT - 1);
  } else {
    applcdData.currentPage--;
  }
  APPLCD_DrawScreen_NoUpdate();
  APPLCD_update();
  applcdData.state = APPLCD_STATE_WAIT_I2C_WRITE;
}
/*******************************************************************************
 End of File
 */