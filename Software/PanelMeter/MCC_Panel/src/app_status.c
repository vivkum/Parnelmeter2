#include "app_status.h"
#include "apprtc.h" // For the 1-second tick
#include "at90e_xx/at90e_xx.h" // For VAFE.RMS[Pt]
#include "meter_math/meter_math.h" // For bcd_to_float
#include <math.h>


// --- Global Data ---
DeviceStatus_Data deviceStatus;

// Define a threshold for "load" (e.g., > 0.1 Watts)
#define LOAD_DETECT_THRESHOLD_W (0.1f)

// Define how many seconds are in an hour for the counters
// (Set to 3600 for production, 60 for 1-minute testing)
#define SECONDS_PER_HOUR 3600
// #define SECONDS_PER_HOUR 60

/**
 * @brief Resets the On Hour and Run Hour counters to zero.
 */
void APP_STATUS_Reset_Hours(void)
{
    deviceStatus.on_hours = 0;
    deviceStatus.run_hours = 0;
    deviceStatus.on_hour_seconds_counter = 0;
    deviceStatus.run_hour_seconds_counter = 0;
    
    // TODO: Save reset values to NVM (EEPROM) here.
}

/**
 * @brief Resets the Power Interrupt counter to zero.
 */
void APP_STATUS_Reset_PwrInterrupts(void)
{
    deviceStatus.pwr_interrupts = 0;
    
    // TODO: Save reset value to NVM (EEPROM) here.
}

/**
 * @brief Initializes the device status counters.
 */
void APP_STATUS_Initialize(void)
{
    // TODO: Load all counters from NVM (EEPROM) here.
    
    // For now, we initialize them to 0
    deviceStatus.on_hours = 0;
    deviceStatus.run_hours = 0;
    deviceStatus.pwr_interrupts = 0; // This will be loaded from NVM
    deviceStatus.on_hour_seconds_counter = 0;
    deviceStatus.run_hour_seconds_counter = 0;
    
    // --- Power Interruption Counter ---
    // Increment the counter on every boot-up 
    deviceStatus.pwr_interrupts++;
    
    // TODO: Save pwr_interrupts back to NVM (EEPROM) here.
}

/**
 * @brief Tasks function to increment On Hour and Run Hour counters.
 */
void APP_STATUS_Tasks(void)
{
    // This task is driven by the 1-second tick from the RTC module
    if (!apprtcData.time_update_required)
    {
        return; // Not a new second yet
    }
    
    // --- On Hour Counter --- 
    // This increments every second the device is powered on.
    deviceStatus.on_hour_seconds_counter++;
    if (deviceStatus.on_hour_seconds_counter >= SECONDS_PER_HOUR)
    {
        deviceStatus.on_hours++;
        deviceStatus.on_hour_seconds_counter = 0;
        // TODO: Save on_hours to NVM (EEPROM) here.
    }

    // --- Run Hour (Load Hour) Counter --- 
    // This only increments if a load is detected.
    float total_power = BCD_to_FLOAT(VAFE.RMS[Pt], 3);
    
    if (fabsf(total_power) > LOAD_DETECT_THRESHOLD_W)
    {
        deviceStatus.run_hour_seconds_counter++;
        if (deviceStatus.run_hour_seconds_counter >= SECONDS_PER_HOUR)
        {
            deviceStatus.run_hours++;
            deviceStatus.run_hour_seconds_counter = 0;
            // TODO: Save run_hours to NVM (EEPROM) here.
        }
    }
}