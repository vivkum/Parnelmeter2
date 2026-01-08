#ifndef _APP_MINMAX_H
#define _APP_MINMAX_H

#include "apprtc.h" // For the RTC_TIME and RTC_DATE structs
#include <stdbool.h>
#include <stdint.h>


// A structure to hold one Min/Max parameter,
// including the timestamp for when it occurred.
typedef struct {
  float min_val;
  RTC_TIME min_time;
  RTC_DATE min_date;

  float max_val;
  RTC_TIME max_time;
  RTC_DATE max_date;
} MinMaxEntry_t;

// A single struct to hold all Min/Max parameters
typedef struct {
  // Page 55: Voltage L-N
  MinMaxEntry_t v_ln[4]; // [0]=R, [1]=Y, [2]=B, [3]=Avg

  // Page 56: Voltage L-L
  MinMaxEntry_t v_ll[4]; // [0]=RY, [1]=YB, [2]=BR, [3]=Avg

  // Page 57: Current
  MinMaxEntry_t i_line[4]; // [0]=R, [1]=Y, [2]=B, [3]=Avg

  // Page 58: Neutral Current
  MinMaxEntry_t i_neutral;

  // Page 59: Frequency
  MinMaxEntry_t freq;

  // Page 60: Power Factor (True)
  MinMaxEntry_t pf[4]; // [0]=R, [1]=Y, [2]=B, [3]=Avg

  // Page 60: Displacement Power Factor (DPF)
  MinMaxEntry_t dpf[4]; // [0]=R, [1]=Y, [2]=B, [3]=Avg

  // Page 61: Power
  MinMaxEntry_t kw[4];   // [0]=R, [1]=Y, [2]=B, [3]=Total
  MinMaxEntry_t kvar[4]; // [0]=R, [1]=Y, [2]=B, [3]=Total
  MinMaxEntry_t kva[4];  // [0]=R, [1]=Y, [2]=B, [3]=Total

  // Page 62: THD
  MinMaxEntry_t thd_vln[4]; // [0]=R, [1]=Y, [2]=B, [3]=Avg
  MinMaxEntry_t thd_vll[4]; // [0]=RY, [1]=YB, [2]=BR, [3]=Avg
  MinMaxEntry_t thd_i[4];   // [0]=R, [1]=Y, [2]=B, [3]=Avg

  // Page 63: Unbalance
  MinMaxEntry_t unb_v_ll; // Voltage Unbalance L-L (Existing MOD_V_UNBALANCE)
  MinMaxEntry_t unb_v_ln; // Voltage Unbalance L-N <--- ADD THIS
  MinMaxEntry_t unb_i;    // Current Unbalance

} AppMinMax_Data_t;

// Global instance of all Min/Max data
extern AppMinMax_Data_t appMinMaxData;

// --- Function Prototypes ---

/**
 * @brief Initializes all Min/Max values to their defaults.
 * (Min = infinity, Max = -infinity)
 */
void APP_MINMAX_Initialize(void);

/**
 * @brief Resets all Min/Max values back to defaults.
 */
void APP_MINMAX_Reset(void);

/**
 * @brief Main Min/Max task.
 * This should be called every 1 second.
 */
void APP_MINMAX_Tasks(void);

#endif // _APP_MINMAX_H