#ifndef LCD_7SEG_H
#define LCD_7SEG_H

#include <stdbool.h>
#include <stdint.h>


// Define the number of segment and COM pins as per LCD
#define NUM_SEG_PINS_USER 18
#define NUM_COM_PINS 16
#define MAX_DISPLAY_DIGITS 4

// Structure to hold the lcddata values for a single digit (0-9).
typedef struct {
  unsigned char
      seg_pin_1_com_bytes[2]; // lcddata[pin_index][0] and lcddata[pin_index][1]
  unsigned char seg_pin_2_com_bytes[2]; // lcddata[pin_index+1][0] and
                                        // lcddata[pin_index+1][1]
} DigitComConfig;

// Enum to identify the different digits on the display
typedef enum {
  DIGIT_D17, // Leftmost digit
  DIGIT_D18,
  DIGIT_D19,
  DIGIT_D20,         // Rightmost digit
  NUM_DISPLAY_DIGITS // Total number of digits mapped in this array
} DigitID;

typedef enum {
  DIGIT_D21, // Leftmost digit
  DIGIT_D22,
  DIGIT_D23,
  DIGIT_D24,          // Rightmost digit
  NUM_DISPLAY_DIGITS2 // Total number of digits mapped in this array
} DigitIDt2;

typedef enum {
  R5_DIGIT_D17,
  R5_DIGIT_D18,
  R5_DIGIT_D19,
  R5_DIGIT_D20,
  R5_DIGIT_D21,
  R5_DIGIT_D22,
  R5_DIGIT_D23,
  R5_DIGIT_D24
} DigitID_Row5;

/**
 * @brief Enumeration of all available annunciator icons on the LCD.
 * This provides a clear, readable way to refer to any icon.
 */
typedef enum {
  // --- Row 1 Units ---
  ANN_VOLTS,  // "Volts" unit
  ANN_KVOLTS, // "K" prefix + "Volts" unit
  ANN_VA,     // "VA" unit
  ANN_KVA,    // "K" prefix + "VA" unit

  // --- Row 2 Units ---
  ANN_AMPS,  // "Amps" unit
  ANN_KAMPS, // "K" prefix + "Amps" unit
  ANN_VAR,   // "VAr" unit
  ANN_KVAR,  // "K" prefix + "VAr" unit

  // --- Row 3 Units ---
  ANN_PF,          // "P.F." (Power Factor) icon
  ANN_THD,         // "%" and "arrow" icons
  ANN_THD_COMBO,   // "%" and "THD" icons
  ANN_THD_VOLTAGE, // "%" and "THD Voltage" icons
  ANN_THD_CURRENT, // "%" and "THD Current" icons

  // --- Row 4 Units ---
  ANN_WATTS,  // "Watts" unit
  ANN_KWATTS, // "K" prefix + "Watts" unit
  ANN_HZ,     // "Hz" (Hertz) icon

  // --- (Misc) Icons ---
  ANN_DEMAND,     // "Demand" icon
  ANN_MAX,        // "Max" icon
  ANN_MIN,        // "Min" icon
  ANN_IMPORT,     // "Import" icon
  ANN_EXPORT,     // "Export" icon
  ANN_INDUCTIVE,  // "Inductive" icon
  ANN_CAPACITIVE, // "Capacitive" icon
  ANN_TOTAL,      // "Total" icon
  ANN_PHASE_A,    // "Phase A" icon
  ANN_PHASE_B,    // "Phase B" icon
  ANN_PHASE_C,    // "Phase C" icon
  ANN_LINE,       // "Line" icon
  ANN_AVG,        // "Average" icon
  ANN_MAINS,      // "Mains" icon
  ANN_GENERATOR,  // "Generator" icon
  ANN_BATTERY,    // "Battery" icon
  ANN_DATETIME,   // "Date Time" (watch) icon
  ANN_NEUTRAL,    // "Neutral" icon

  // --- ENUMS FOR BAR GRAPHS ---
  ANN_I1_25,
  ANN_I1_50,
  ANN_I1_75,
  ANN_I1_100,
  ANN_I2_25,
  ANN_I2_50,
  ANN_I2_75,
  ANN_I2_100,
  ANN_I3_25,
  ANN_I3_50,
  ANN_I3_75,
  ANN_I3_100,

  // --- ENUMS FOR INDICATOR TEXT ---
  ANN_I1_PERCENT,
  ANN_I2_PERCENT,
  ANN_I3_PERCENT,

  // --- Row 5 (Energy) Units ---
  ANN_KWH,   // "KWh" unit
  ANN_KVAH,  // "KVAh" unit
  ANN_KVARH, // "KVARh" unit
  // --- Helper for array sizing ---
  NUM_ANNUNCIATORS
} AnnunciatorID;

// Global LCD Framebuffer
extern unsigned char lcddata[NUM_SEG_PINS_USER][2];

// --- Public Function Prototypes ---

/**
 * @brief Clears the entire LCD data buffer in memory.
 * Does not update the physical display.
 */
void LCD_ClearBuffer(void);

/**
 * @brief Displays a 4-digit number on the top line (Voltage/KVA).
 * @param number The floating-point value to display.
 * @param precision The number of digits after the decimal point.
 */
void LCD_DisplayTopLine(float number, int precision);

/**
 * @brief Displays a 4-digit number on the second line (Amps/KVAr).
 * @param number The floating-point value to display.
 * @param precision The number of digits after the decimal point.
 */
void LCD_DisplaySecondLine(float number, int precision);

/**
 * @brief Displays a 4-digit number on the third line (P.F./THD).
 * @param number The floating-point value to display.
 * @param precision The number of digits after the decimal point.
 */
void LCD_DisplayThirdLine(float number, int precision);

/**
 * @brief Displays a 4-digit number on the fourth line (KWatts/Hz).
 * @param number The floating-point value to display.
 * @param precision The number of digits after the decimal point.
 */
void LCD_DisplayFourthLine(float number, int precision);

/**
 * @brief Displays an 8-digit number on the fifth line (Energy).
 */
void LCD_DisplayFifthLine(long long number);

/**
 * @brief Displays an 8-digit floating-point number on the fifth line.
 * @param number The double-precision floating-point value to display.
 * @param precision The number of digits after the decimal point.
 */
void LCD_DisplayFifthLineFloat(double number, int precision);

/**
 * @brief Displays a pre-formatted 8-character string on the fifth line.
 * Supports digits '0'-'9', space, 'd', 't', 'i'.
 * @param text An 8-character string to display.
 */
void LCD_DisplayFifthLineString(const char *text);

/**
 * @brief Sets the state of a decimal point on the fifth display line using its
 * physical digit ID.
 * @param digit The physical digit ID (e.g., R5_DIGIT_D20) to activate the
 * decimal point for.
 * @param state True to turn on, false to turn off.
 */
void LCD_SetDecimalPoint_Row5(DigitID_Row5 digit, bool state);

#endif