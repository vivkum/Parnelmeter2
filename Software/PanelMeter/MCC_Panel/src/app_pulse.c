#include "app_pulse.h"
#include "apprtc.h"         // For the 1-second tick
#include "app_modbus.h"     // To read holding_registers[]
#include "at90e_xx/at90e_xx.h" // To read VAFE.RMS[]
#include "definitions.h"    // For LED_Set/Clear
#include <math.h>           

// --- Pulse Logic Data ---

// Accumulates fractional energy.
static float pulse_accumulator = 0.0f;

// Stores the last AFE energy register reading to calculate the delta.
static uint32_t last_energy_reading = 0;

// Timer to control how long the pulse LED stays on.
static volatile uint16_t pulse_on_timer_ms = 0;

// Pulse width in milliseconds (how long the LED stays on)
#define PULSE_WIDTH_MS 100

// Constant for AFE LSB to Wh conversion (1 LSB = 0.3125 Wh)
#define AFE_LSB_TO_WH 0.3125f
// Constant for Wh to AFE LSB conversion (1 / 0.3125 = 3.2)
#define WH_TO_AFE_LSB 3.2f


/**
 * @brief Initializes the pulse logic module.
 */
void APP_PULSE_Initialize(void)
{
    pulse_accumulator = 0.0f;
    pulse_on_timer_ms = 0;
    
    // Initialize the 'last_energy_reading' based on the default pulse unit (KWh Imp)
    // This prevents a massive pulse on the first-ever run.
    last_energy_reading = VAFE.RMS[P3_APenergyT];
}

/**
 * @brief Main pulse logic task (called every 1 second).
 */
void APP_PULSE_Tasks(void)
{
    // This task is driven by the 1-second tick
    if (!apprtcData.time_update_required)
    {
        return; // Not a new second yet
    }

    // 1. Get Pulse Settings from Modbus
    uint16_t pulse_constant = holding_registers[MOD_PULSE_CONST]; // e.g., 3600
    uint16_t pulse_unit = holding_registers[MOD_PULSE_UNIT];     // e.g., 0

    // Prevent divide-by-zero if settings are invalid
    if (pulse_constant == 0)
    {
        pulse_constant = 3600; // Use default
    }

    // 2. Select the Energy Register to Read
    uint16_t afe_register_to_read = P3_APenergyT; // Default: KWh Import
    
    switch (pulse_unit)
    {
        case 0: // KWh (Imp)
            afe_register_to_read = P3_APenergyT;
            break;
        case 1: // KWh (Exp)
            afe_register_to_read = P3_ANenergyT;
            break;
        case 2: // KVARh (Imp)
            afe_register_to_read = P3_RPenergyT; // Inductive
            break;
        case 3: // KVARh (Exp)
            afe_register_to_read = P3_RNenergyT; // Capacitive
            break;
        
        default:
            return; // Do nothing for unsupported units
    }

    // 3. Calculate Energy Delta (Change)
    
    // Read the new energy value from the 32-bit software accumulator
    uint32_t current_energy_reading = VAFE.RMS[afe_register_to_read];

    // Calculate the difference, handling 32-bit timer overflow
    uint32_t delta_energy_lsb; 
    if (current_energy_reading >= last_energy_reading)
    {
        delta_energy_lsb = current_energy_reading - last_energy_reading;
    }
    else
    {
        // Handle wrap-around
        delta_energy_lsb = (0xFFFFFFFF - last_energy_reading) + current_energy_reading + 1;
    }

    // Store the current reading for the next 1-second loop
    last_energy_reading = current_energy_reading;

    // 4. Calculate Pulse Threshold
    
    // Energy per pulse (in Wh) = (1000 Wh/KWh) / (pulses/KWh)
    float wh_per_pulse = 1000.0f / (float)pulse_constant; // e.g., 1000 / 3600 = 0.2777 Wh

    // Convert Wh threshold to AFE LSB units
    // Threshold (LSB) = Wh per pulse * (LSB / Wh)
    float pulse_threshold_lsb = wh_per_pulse * WH_TO_AFE_LSB; // e.g., 0.2777 * 3.2 = 0.888 LSB
    
    // 5. Accumulate and Fire Pulse
    
    // Add the new energy delta to our accumulator
    pulse_accumulator += (float)delta_energy_lsb;

    // We only fire *one* pulse per second,
    // even if we have enough energy for 10. This ensures the
    // pulses are spaced out over time.
    if (pulse_accumulator >= pulse_threshold_lsb)
    {
        if (pulse_on_timer_ms == 0) // Only fire if pulse is not already on
        {
            LED_Set(); // Turn on the pulse LED
            pulse_on_timer_ms = PULSE_WIDTH_MS; // Set 100ms ON time
        }
        pulse_accumulator -= pulse_threshold_lsb;
    }
}

/**
 * @brief Millisecond timer callback for pulse width control.
 */
void APP_PULSE_Timer_Callback_ms(void)
{
    if (pulse_on_timer_ms > 0)
    {
        pulse_on_timer_ms--;
        if (pulse_on_timer_ms == 0)
        {
            LED_Clear(); // Turn off the pulse LED
        }
    }
}