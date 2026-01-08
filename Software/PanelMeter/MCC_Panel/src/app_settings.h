#ifndef _APP_SETTINGS_H
#define _APP_SETTINGS_H

#include <stdbool.h>
#include <stdint.h>

// --- Enum Definitions based on PDF ---

typedef enum {
  SYS_3P4W = 0, // Default 
  SYS_3P3W,
  SYS_1P2W
} SystemType;

typedef enum {
  BAUD_9600 = 0, // Default 
  BAUD_2400,
  BAUD_4800,
  BAUD_19200,
  BAUD_38400
} BaudRate;

typedef enum {
  PARITY_NONE = 0, // Default 
  PARITY_ODD,
  PARITY_EVEN
} ParityType;

typedef enum {
  STOP_1 = 0, // Default 
  STOP_2
} StopBits;

typedef enum {
  DEMAND_BLOCK = 0, // Default 
  DEMAND_SLIDE
} DemandType;

typedef enum {
  VA_ARITHMETIC = 0, // Default 
  VA_VECTOR
} VaCalcMethod;

typedef enum {
  SCROLL_MANUAL = 0, // Default [cit
  SCROLL_AUTO
} ScrollMode;

// TODO: Define Pulse Unit enum 

// --- Main Settings Structure ---

typedef struct {
  // S.NO 1-5 (CT/PT/SYS) 
  SystemType system_type;
  uint16_t ct_primary;
  uint8_t ct_secondary;
  uint32_t pt_primary;
  uint16_t pt_secondary;

  // S.NO 6-9 (Modbus) 
  uint8_t slave_id;
  BaudRate baud_rate;
  ParityType parity;
  StopBits stop_bits;

  // S.NO 10-12 (Demand) 
  DemandType demand_type;
  uint8_t interval_time_min;
  uint8_t sub_interval_time_min;

  // S.NO 13-15 (Misc) 
  uint8_t pole;
  float slip_percent;
  VaCalcMethod va_calc_method;

  // S.NO 16-17 (Pulse) 
  uint16_t pulse_constant;
  uint8_t pulse_unit; // Using index for now

  // S.NO 18-19 (Password/Scroll) 
  uint16_t password;
  ScrollMode scroll_mode;

} AppSettings_Data;

// --- Global Settings Variable ---
extern AppSettings_Data appSettings;

// --- Function Prototypes ---

/**
 * @brief Initializes the settings with default values from the spec.
 */
void APP_SETTINGS_Initialize(void);

/**
 * @brief Saves the current settings to non-volatile memory (e.g., EEPROM).
 * (This will be implemented later)
 */
bool APP_SETTINGS_Save(void);

/**
 * @brief Loads the settings from non-volatile memory.
 * (This will be implemented later)
 */
bool APP_SETTINGS_Load(void);

/**
 * @brief Application tasks for the settings module.
 * (Placeholder for now)
 */
void APP_SETTINGS_Tasks(void);

#endif // _APP_SETTINGS_H