#include "app_demand.h"
#include "app_modbus.h" // For reading input_registers[]
#include "apprtc.h"     // For getting current time
#include <float.h>      // For FLT_MAX
#include <math.h>       // For fabsf
#include <string.h>     // For memcpy

// --- Global Data ---
AppDemand_Data_t appDemandData;

// --- Private Helper Functions ---

// Helper macro to swap the high and low bytes of a 16-bit word
#define SWAP_BYTES(val) (((val) >> 8) | ((val) << 8))

// Union to easily convert 16-bit registers to a 32-bit float
typedef union {
  float f;
  uint16_t regs[2];
} float_reg_t;

// Helper function to read a float from the Modbus input registers
static float get_modbus_float(uint16_t reg_address)
{
    float_reg_t val;
    val.regs[1] = SWAP_BYTES(input_registers[reg_address]);
    val.regs[0] = SWAP_BYTES(input_registers[reg_address + 1]);
    return val.f;
}

// Resets a single peak entry to default
static void reset_peak_entry(MinMaxEntry_t *entry)
{
    // For peak, we just reset the max value. Min is unused.
    entry->max_val = -FLT_MAX; // Set max to lowest possible value
    memset(&entry->max_time, 0, sizeof(RTC_TIME));
    memset(&entry->max_date, 0, sizeof(RTC_DATE));
}

// Checks a new block demand value against the stored peak
static void check_peak(float new_block_demand, MinMaxEntry_t *peak_entry, RTC_TIME *time, RTC_DATE *date)
{
    if (new_block_demand > peak_entry->max_val)
    {
        peak_entry->max_val = new_block_demand;
        peak_entry->max_time = *time;
        peak_entry->max_date = *date;
        // TODO: Request NVM save here
    }
}

// --- Public Functions ---

/**
 * @brief Resets all demand/peak values back to defaults.
 */
void APP_DEMAND_Reset(void)
{
    // Reset rising demand
    appDemandData.rising_kw = 0.0f;
    appDemandData.rising_kvar = 0.0f;
    appDemandData.rising_kva = 0.0f;
    appDemandData.rising_i_avg = 0.0f;
    
    // Reset Last Demand
    appDemandData.last_kw = 0.0f;
    appDemandData.last_kvar = 0.0f;
    appDemandData.last_kva = 0.0f;
    appDemandData.last_i_avg = 0.0f;

    // Reset peak demand
    reset_peak_entry(&appDemandData.peak_kw);
    reset_peak_entry(&appDemandData.peak_kvar);
    reset_peak_entry(&appDemandData.peak_kva);
    reset_peak_entry(&appDemandData.peak_i_avg);

    // Reset internal counters
    appDemandData.demand_seconds_counter = 0;
    appDemandData.energy_accumulator_w_sec = 0.0;
    appDemandData.energy_accumulator_var_sec = 0.0;
    appDemandData.energy_accumulator_va_sec = 0.0;
    appDemandData.current_accumulator = 0.0;
    
    // --- Reset Predictive Demand ---
    appDemandData.pred_kw = 0.0f;
    appDemandData.pred_kvar = 0.0f;
    appDemandData.pred_kva = 0.0f;
    appDemandData.pred_i_avg = 0.0f;
    // TODO: Request NVM save here
}

/**
 * @brief Initializes the demand module.
 */
void APP_DEMAND_Initialize(void)
{
    // On first boot (without NVM), reset everything.
    APP_DEMAND_Reset();
    
    // TODO: In the future, this function will load from NVM.
}

/**
 * @brief Main demand logic task (called every 1 second).
 */
void APP_DEMAND_Tasks(void)
{
    // This task is driven by the 1-second tick
    if (!apprtcData.time_update_required)
    {
        return; // Not a new second yet
    }

    // 1. Get Settings
    DemandType demand_type = (DemandType)holding_registers[MOD_DEMAND_TYPE];
    uint16_t interval_min = holding_registers[MOD_INTERVAL_TIME];
    
    // Use default 15 min if setting is invalid
    if (interval_min == 0 || interval_min > 60)
    {
        interval_min = 15;
    }

    // 2. We only support Block Demand for now
    if (demand_type == DEMAND_BLOCK)
    {
        uint32_t interval_sec = interval_min * 60;

        // 3. Get current live power values (in W, VAR, VA)
        float current_w = get_modbus_float(MOD_P_TOT);
        float current_var = get_modbus_float(MOD_Q_TOT);
        float current_va = get_modbus_float(MOD_S_TOT);
        float current_i_avg = get_modbus_float(MOD_I_AVG);

        // 4. Accumulate W-seconds, VAR-seconds, etc.
        appDemandData.energy_accumulator_w_sec += current_w;
        appDemandData.energy_accumulator_var_sec += current_var;
        appDemandData.energy_accumulator_va_sec += current_va;
        appDemandData.current_accumulator += current_i_avg;
        appDemandData.demand_seconds_counter++;

        // --- 5. Calculate "Rising Demand" ---
        if (appDemandData.demand_seconds_counter > 0)
        {
            appDemandData.rising_kw = (appDemandData.energy_accumulator_w_sec / appDemandData.demand_seconds_counter) / 1000.0f;
            appDemandData.rising_kvar = (appDemandData.energy_accumulator_var_sec / appDemandData.demand_seconds_counter) / 1000.0f;
            appDemandData.rising_kva = (appDemandData.energy_accumulator_va_sec / appDemandData.demand_seconds_counter) / 1000.0f;
            appDemandData.rising_i_avg = appDemandData.current_accumulator / appDemandData.demand_seconds_counter;
        }

        // --- 5b. Calculate "Predictive Demand" ---
        // Logic: (Accumulated so far + (Instantaneous * Time Remaining)) / Total Interval
        if (interval_sec > 0) 
        {
            uint32_t time_remaining = 0;
            if (interval_sec > appDemandData.demand_seconds_counter) {
                time_remaining = interval_sec - appDemandData.demand_seconds_counter;
            }

            // Project the end value (W-sec)
            double projected_w_sec = appDemandData.energy_accumulator_w_sec + (current_w * time_remaining);
            double projected_var_sec = appDemandData.energy_accumulator_var_sec + (current_var * time_remaining);
            double projected_va_sec = appDemandData.energy_accumulator_va_sec + (current_va * time_remaining);
            double projected_i_sec = appDemandData.current_accumulator + (current_i_avg * time_remaining);

            // Convert to Demand (divide by total time) and scale to k (divide by 1000)
            appDemandData.pred_kw = (projected_w_sec / interval_sec) / 1000.0f;
            appDemandData.pred_kvar = (projected_var_sec / interval_sec) / 1000.0f;
            appDemandData.pred_kva = (projected_va_sec / interval_sec) / 1000.0f;
            appDemandData.pred_i_avg = projected_i_sec / interval_sec;
        }

        // 6. Check for End of Block
        if (appDemandData.demand_seconds_counter >= interval_sec)
        {
            // Get current time
            RTC_TIME current_time;
            RTC_DATE current_date;
            APPRTC_GetTime(&current_time);
            APPRTC_GetDate(&current_date);
            
            // Check for new Peak Demand
            check_peak(appDemandData.rising_kw, &appDemandData.peak_kw, &current_time, &current_date);
            check_peak(appDemandData.rising_kvar, &appDemandData.peak_kvar, &current_time, &current_date);
            check_peak(appDemandData.rising_kva, &appDemandData.peak_kva, &current_time, &current_date);
            check_peak(appDemandData.rising_i_avg, &appDemandData.peak_i_avg, &current_time, &current_date);
            
            // --- IMPLEMENTATION: Store Last Interval Demand ---
            appDemandData.last_kw    = appDemandData.rising_kw;
            appDemandData.last_kvar  = appDemandData.rising_kvar;
            appDemandData.last_kva   = appDemandData.rising_kva;
            appDemandData.last_i_avg = appDemandData.rising_i_avg;

            // Reset all counters for the next block
            appDemandData.demand_seconds_counter = 0;
            appDemandData.energy_accumulator_w_sec = 0.0;
            appDemandData.energy_accumulator_var_sec = 0.0;
            appDemandData.energy_accumulator_va_sec = 0.0;
            appDemandData.current_accumulator = 0.0;
            
            // Reset Rising values immediately to 0 for the start of new block
            appDemandData.rising_kw = 0.0f;
            appDemandData.rising_kvar = 0.0f;
            appDemandData.rising_kva = 0.0f;
            appDemandData.rising_i_avg = 0.0f;
        }
    }
    else // Sliding Window (Not implemented)
    {
        // Clear values so we don't show confusing data
        appDemandData.rising_kw = 0.0f;
        appDemandData.rising_kvar = 0.0f;
        appDemandData.rising_kva = 0.0f;
        appDemandData.rising_i_avg = 0.0f;
    }
}