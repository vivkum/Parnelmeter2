#ifndef _APP_DEMAND_H
#define _APP_DEMAND_H

#include <stdint.h>
#include <stdbool.h>
#include "app_minmax.h" // For MinMaxEntry_t
#include "app_settings.h" // For DemandType enum

// This structure holds all demand-related data
typedef struct
{
    // --- Public Values (for LCD/Modbus) ---
    float rising_kw;
    float rising_kvar;
    float rising_kva;
    float rising_i_avg;
    
    // --- Last Interval Demand Values ---
    float last_kw;
    float last_kvar;
    float last_kva;
    float last_i_avg;

    // --- Predictive Demand ---
    float pred_kw;
    float pred_kvar;
    float pred_kva;
    float pred_i_avg;

    // We re-use MinMaxEntry_t to store Peak + Timestamp
    MinMaxEntry_t peak_kw;
    MinMaxEntry_t peak_kvar;
    MinMaxEntry_t peak_kva;
    MinMaxEntry_t peak_i_avg;
    
    // --- Internal Counters ---
    uint32_t demand_seconds_counter;
    
    // Accumulators for the *current* demand interval
    double energy_accumulator_w_sec;   // Accumulates W-seconds
    double energy_accumulator_var_sec; // Accumulates VAR-seconds
    double energy_accumulator_va_sec;  // Accumulates VA-seconds
    double current_accumulator;        // Accumulates (I_avg * seconds)
    
} AppDemand_Data_t;


// Global instance of demand data
extern AppDemand_Data_t appDemandData;

// --- Function Prototypes ---

/**
 * @brief Initializes the demand module and resets all values.
 */
void APP_DEMAND_Initialize(void);

/**
 * @brief Resets all demand/peak values back to defaults.
 */
void APP_DEMAND_Reset(void);

/**
 * @brief Main demand logic task.
 * This should be called every 1 second.
 */
void APP_DEMAND_Tasks(void);

#endif // _APP_DEMAND_H