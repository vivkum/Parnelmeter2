#include "app_settings.h"

// --- Global Settings Variable ---
AppSettings_Data appSettings;

/**
 * @brief Initializes the settings with default values from the spec.
 */
void APP_SETTINGS_Initialize(void) {
  // Load defaults from PDF

  // S.NO 1-5
  appSettings.system_type = SYS_3P4W; // Default: 3p4w 
  appSettings.ct_primary = 5;         // Default: 5A 
  appSettings.ct_secondary = 5;       // Default: 5A 
  appSettings.pt_primary = 415;       // Default: 415V 
  appSettings.pt_secondary = 415;     // Default: 415V 

  // S.NO 6-9 (Modbus)
  appSettings.slave_id = 1;          // Default: 1 
  appSettings.baud_rate = BAUD_9600; // Default: 9600 
  appSettings.parity = PARITY_NONE;  // Default: None 
  appSettings.stop_bits = STOP_1;    // Default: 1 

  // S.NO 10-12 (Demand)
  appSettings.demand_type = DEMAND_BLOCK; // Default: Block 
  appSettings.interval_time_min = 15;     // Default: 15 
  appSettings.sub_interval_time_min = 1;  // Default: 1 

  // S.NO 13-15 (Misc)
  appSettings.pole = 2;                       // Default: 2 
  appSettings.slip_percent = 0.0f;            // Default: 00.00 
  appSettings.va_calc_method = VA_ARITHMETIC; // Default: Arithmetic 

  // S.NO 16-17 (Pulse)
  appSettings.pulse_constant = 3600; // Default: 3600 
  appSettings.pulse_unit = 0;        // Default: KWh (Imp) 

  // S.NO 18-19 (Password/Scroll)
  appSettings.password = 1;                // Default: 0001 
  appSettings.scroll_mode = SCROLL_MANUAL; // Default: Manual 

  // TODO: Load settings from NVM (EEPROM) here, overriding defaults.
  // APP_SETTINGS_Load();
}

/**
 * @brief Saves the current settings to non-volatile memory (e.g., EEPROM).
 * (This will be implemented later)
 */
bool APP_SETTINGS_Save(void) {
  // TODO: Implement EEPROM write logic here
  return true;
}

/**
 * @brief Loads the settings from non-volatile memory.
 * (This will be implemented later)
 */
bool APP_SETTINGS_Load(void) {
  // TODO: Implement EEPROM read logic here
  // If EEPROM read fails or magic number is incorrect,
  // the defaults from APP_SETTINGS_Initialize() will be used.
  return true;
}

/**
 * @brief Application tasks for the settings module.
 */
void APP_SETTINGS_Tasks(void) // <-- ADD THIS ENTIRE FUNCTION
{
  // This task can be used later for handling
  // background saving or processing of settings.
  // For now, it does nothing.
}