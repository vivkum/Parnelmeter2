#ifndef _APP_STATUS_H
#define _APP_STATUS_H

#include <stdint.h>
#include <stdbool.h>

// This structure will hold all our persistent device counters
typedef struct
{
    // Public counters (read by LCD and Modbus)
    uint32_t pwr_interrupts;
    uint32_t on_hours;
    uint32_t run_hours;

    // --- Internal use only ---
    // Second counters used to increment the hour counters
    uint16_t on_hour_seconds_counter;
    uint16_t run_hour_seconds_counter;

} DeviceStatus_Data;


// Global instance of our device status data
extern DeviceStatus_Data deviceStatus;

// --- Function Prototypes ---

/**
 * @brief Initializes the device status counters.
 * (e.g., increments interrupt counter on boot)
 */
void APP_STATUS_Initialize(void);

/**
 * @brief Tasks function to increment On Hour and Run Hour counters.
 * This should be called every 1 second.
 */
void APP_STATUS_Tasks(void);

/**
 * @brief Resets the On Hour and Run Hour counters to zero.
 */
void APP_STATUS_Reset_Hours(void); 

/**
 * @brief Resets the Power Interrupt counter to zero.
 */
void APP_STATUS_Reset_PwrInterrupts(void); 

#endif // _APP_STATUS_H