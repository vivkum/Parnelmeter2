#include "lcd_7seg.h"
#include "definitions.h"
#include <stdio.h>
#include <string.h>

// =============================================================================
// Section: Global Data Definitions
// =============================================================================

// Global buffer to hold the state of the LCD.
unsigned char lcddata[NUM_SEG_PINS_USER][2];

// =============================================================================
// Section: Local Definitions and Lookup Tables
// =============================================================================

#define BLANK_DIGIT 10

typedef struct {
  uint8_t pin1_pattern; // Base pattern for segments A, B, C
  uint8_t pin2_pattern; // Base pattern for segments D, E, F, G
} DigitPattern;

// Enum to identify which row of the display is being written to.
typedef enum {
  ROW_1_COM1_4,
  ROW_2_COM5_8,
  ROW_3_COM9_12,
  ROW_4_COM13_16
} DisplayRow;

// Structure to define the hardware location of a decimal point
typedef struct {
  uint8_t seg_index; // Index in the lcddata array
  uint8_t com_byte;  // 0 for COM1-8, 1 for COM9-16
  uint8_t com_bit;   // Bit position (0-7)
} DecimalPointLocation;

#define CHAR_BLANK 10
#define CHAR_D 11
#define CHAR_T 12
#define CHAR_V 13
#define CHAR_L 14
#define CHAR_N 15
#define CHAR_O 0 // 'O' has the same pattern as '0'
#define CHAR_I 1 // 'i' looks like '1'
#define CHAR_HYPHEN 16
#define CHAR_A 17
#define CHAR_M 15 // (Using 'N' pattern)
#define CHAR_P 18
#define CHAR_E 19
#define CHAR_R 20
#define CHAR_U 21
#define CHAR_F 22
#define CHAR_C 23
#define CHAR_W 24
#define CHAR_B 25
#define CHAR_G 26
#define CHAR_H 27
#define CHAR_Y 4 // 'Y' looks like '4'
#define CHAR_S 5 // 'S' looks like '5'

// Lookup table for the left block (D17-D20) with added characters
const DigitPattern master_digit_lookup_table_row5_ext[28] = {
    // pin1 {A,B,C,P}, pin2 {D,E,F,G} -- Bits are {3,2,1,0}
    {0x0E, 0x0B}, // 0: '0' and 'O'
    {0x06, 0x00}, // 1: '1' and 'I'
    {0x0C, 0x07}, // 2
    {0x0E, 0x05}, // 3
    {0x06, 0x0C}, // 4
    {0x0A, 0x0D}, // 5
    {0x0A, 0x0F}, // 6
    {0x0E, 0x00}, // 7
    {0x0E, 0x0F}, // 8
    {0x0E, 0x0D}, // 9
    {0x00, 0x00}, // 10: BLANK
    {0x06, 0x07}, // 11: 'd'
    {0x00, 0x0F}, // 12: 't'
    {0x06, 0x0B}, // 13: 'V'
    {0x00, 0x0B}, // 14: 'L'
    {0x02, 0x06}, // 15: 'N'
    {0x00, 0x01}, // 16: '-' (G segment)
    {0x0E, 0x0E}, // 17: 'A' (A,B,C,E,F,G)
    {0x0C, 0x0E}, // 18: 'P' (A,B,E,F,G)
    {0x08, 0x0F}, // 19: 'E' (A,D,E,F,G)
    {0x00, 0x06}, // 20: 'r' (E,G)
    {0x06, 0x0B}, // 21: 'U'
    {0x08, 0x0E}, // 22: 'F'
    {0x00, 0x07}, // 23: 'C'
    {0x0E, 0x0B}, // 24: 'W'
    {0x0E, 0x0B}, // 25: 'B'
    {0x0A, 0x0B}, // 26: 'G'
    {0x02, 0x0E}  // 27: 'H'
};

// Lookup table for the right block (D21-D24) with added characters
const DigitPattern master_digit_lookup_table_row5_grp2_ext[28] = {
    // pin1 maps to D,E,F,G. pin2 maps to A,B,C
    // pin1 bits {G,F,E,D}, pin2 bits {P,C,B,A}
    {0x0D, 0x07}, // 0: '0' and 'O'
    {0x00, 0x06}, // 1: '1' and 'I'
    {0x0E, 0x03}, // 2
    {0x0A, 0x07}, // 3
    {0x03, 0x06}, // 4
    {0x0B, 0x05}, // 5
    {0x0F, 0x05}, // 6
    {0x00, 0x07}, // 7
    {0x0F, 0x07}, // 8
    {0x0B, 0x07}, // 9
    {0x00, 0x00}, // 10: BLANK
    {0x0E, 0x06}, // 11: 'd'
    {0x0F, 0x00}, // 12: 't'
    {0x0D, 0x06}, // 13: 'V'
    {0x0D, 0x00}, // 14: 'L'
    {0x06, 0x04}, // 15: 'N'
    {0x02, 0x00}, // 16: '-' (G segment)
    {0x07, 0x07}, // 17: 'A' (A,B,C,E,F,G)
    {0x07, 0x03}, // 18: 'P' (A,B,E,F,G)
    {0x0F, 0x01}, // 19: 'E' (A,D,E,F,G)
    {0x06, 0x00}, // 20: 'r' (E,G)
    {0x0D, 0x06}, // 21: 'U'
    {0x0D, 0x06}, // 22: 'F'
    {0x0E, 0x00}, // 23: 'C'
    {0x0C, 0x04}, // 24: 'W'
    {0x0F, 0x04}, // 25: 'B'
    {0x0F, 0x05}, // 26: 'G'
    {0x07, 0x04}  // 27: 'H'
};

void LCD_SetDecimalPoint_Row5(DigitID_Row5 digit, bool state) {
  static const DecimalPointLocation dp_map_left[4] = {// For D17, D18, D19, D20
                                                      {0, 1, 0},
                                                      {2, 1, 0},
                                                      {4, 1, 0},
                                                      {6, 1, 0}};
  static const DecimalPointLocation dp_map_right[3] = {// For D21, D22, D23
                                                       {1, 1, 7},
                                                       {3, 1, 7},
                                                       {5, 1, 7}};

  const DecimalPointLocation *dp = NULL;

  switch (digit) {
  // Left block physical digits
  case R5_DIGIT_D17:
    dp = &dp_map_left[3];
    break;
  case R5_DIGIT_D18:
    dp = &dp_map_left[2];
    break;
  case R5_DIGIT_D19:
    dp = &dp_map_left[1];
    break;
  case R5_DIGIT_D20:
    dp = &dp_map_left[0];
    break;

  // Right block physical digits
  case R5_DIGIT_D21:
    dp = &dp_map_right[0];
    break;
  case R5_DIGIT_D22:
    dp = &dp_map_right[1];
    break;
  case R5_DIGIT_D23:
    dp = &dp_map_right[2];
    break;

  default:
    return; // Invalid digit ID
  }

  if (state) {
    lcddata[dp->seg_index][dp->com_byte] |= (1 << dp->com_bit);
  } else {
    lcddata[dp->seg_index][dp->com_byte] &= ~(1 << dp->com_bit);
  }
}

// Helper to map character to lookup table index
static int get_char_index(char c) {
  if (c >= '0' && c <= '9')
    return c - '0';
  switch (c) {
  case 'd':
  case 'D':
    return CHAR_D;
  case 't':
  case 'T':
    return CHAR_T;
  case 'v':
  case 'V':
    return CHAR_V;
  case 'l':
  case 'L':
    return CHAR_L;
  case 'n':
  case 'N':
    return CHAR_N;
  case 'i':
  case 'I':
    return CHAR_I;
  case 'y':
  case 'Y':
    return CHAR_Y;
  case 's':
  case 'S':
    return CHAR_S;
  case 'o':
  case 'O':
    return CHAR_O;
  case '-':
    return CHAR_HYPHEN;
  case 'a':
  case 'A':
    return CHAR_A;
  case 'm':
  case 'M':
    return CHAR_M; // Using 'N' pattern
  case 'p':
  case 'P':
    return CHAR_P;
  case 'e':
  case 'E':
    return CHAR_E;
  case 'r':
  case 'R':
    return CHAR_R;
  case 'u':
  case 'U':
    return CHAR_U;
  case 'f':
  case 'F':
    return CHAR_F;
  case 'c':
  case 'C':
    return CHAR_C;
  case 'w':
  case 'W':
    return CHAR_W;
  case 'b':
  case 'B':
    return CHAR_B;
  case 'g':
  case 'G':
    return CHAR_G;
  case 'h':
  case 'H':
    return CHAR_H;
  case ' ':
  default:
    return CHAR_BLANK;
  }
}

void LCD_DisplayFifthLineString(const char *text) {
  const int pin_map_d21_d24[4] = {6, 4, 2, 0}; // Left block
  const int pin_map_d17_d20[4] = {0, 2, 4, 6}; // Right block

  // --- Display the first 4 characters on the LEFT block (D21-D24) ---
  for (int i = 0; i < 4; i++) {
    int char_index = get_char_index(text[i]);
    int base_pin_index = pin_map_d21_d24[i];
    const DigitPattern *config =
        &master_digit_lookup_table_row5_ext[char_index];

    lcddata[base_pin_index][1] |= config->pin1_pattern;
    lcddata[base_pin_index + 1][1] |= config->pin2_pattern;
  }

  // --- Display the last 4 characters on the RIGHT block (D17-D20) ---
  for (int i = 0; i < 4; i++) {
    int char_index = get_char_index(text[i + 4]);
    int base_pin_index = pin_map_d17_d20[i];
    const DigitPattern *config =
        &master_digit_lookup_table_row5_grp2_ext[char_index];

    lcddata[base_pin_index][1] |= (config->pin1_pattern << 4);
    lcddata[base_pin_index + 1][1] |= (config->pin2_pattern << 4);
  }
}
// Master lookup table with base patterns for digits 0-9 and a blank.
// Used for Rows 1-4.
const DigitPattern master_digit_lookup_table[11] = {
    // pin1 (A,B,C), pin2 (D,E,F,G)
    {0x07, 0x0D}, // 0: A,B,C,D,E,F
    {0x06, 0x00}, // 1: B,C
    {0x03, 0x0E}, // 2: A,B,G,E,D
    {0x07, 0x0A}, // 3: A,B,C,D,G
    {0x06, 0x03}, // 4: F,G,B,C
    {0x05, 0x0B}, // 5: A,F,G,C,D
    {0x05, 0x0F}, // 6: A,C,D,E,F,G
    {0x07, 0x00}, // 7: A,B,C
    {0x07, 0x0F}, // 8: A,B,C,D,E,F,G
    {0x07, 0x0B}, // 9: A,B,C,D,F,G
    {0x00, 0x00}  // 10: BLANK
};

// Lookup table for the left block of 4 digits on Row 5.
const DigitPattern master_digit_lookup_table_row5[11] = {
    // pin1 {A,B,C,P}, pin2 {D,E,F,G} -- Bits are {3,2,1,0} respectively
    {0x0E, 0x0B}, // 0: A,B,C,D,E,F
    {0x06, 0x00}, // 1: B,C
    {0x0C, 0x07}, // 2: A,B,D,E,G
    {0x0E, 0x05}, // 3: A,B,C,D,G
    {0x06, 0x0C}, // 4: B,C,F,G
    {0x0A, 0x0D}, // 5: A,C,D,F,G
    {0x0A, 0x0F}, // 6: A,C,D,E,F,G
    {0x0E, 0x00}, // 7: A,B,C
    {0x0E, 0x0F}, // 8: A,B,C,D,E,F,G
    {0x0E, 0x0D}, // 9: A,B,C,D,F,G
    {0x00, 0x00}  // 10: BLANK
};

// Lookup table for the right block of 4 digits on Row 5.
const DigitPattern master_digit_lookup_table_row5_grp2[11] = {
    // pin1 maps to Segments D,E,F,G with custom bit order.
    // pin2 maps to Segments A,B,C with custom bit order.
    {0x0D, 0x07}, // 0: A,B,C,D,E,F
    {0x00, 0x06}, // 1: B,C
    {0x0E, 0x03}, // 2: A,B,D,E,G
    {0x0A, 0x07}, // 3: A,B,C,D,G
    {0x03, 0x06}, // 4: B,C,F,G
    {0x0B, 0x05}, // 5: A,C,D,F,G
    {0x0F, 0x05}, // 6: A,C,D,E,F,G
    {0x00, 0x07}, // 7: A,B,C
    {0x0F, 0x07}, // 8: A,B,C,D,E,F,G
    {0x0B, 0x07}, // 9: A,B,C,F,G
    {0x00, 0x00}  // 10: BLANK
};

// Maps correspond to the 4 digits on a line, from left [0] to right [3].
const DecimalPointLocation dp_map_row1[4] = {
    {15, 0, 3}, {13, 0, 3}, {11, 0, 3}, {9, 0, 3}};
const DecimalPointLocation dp_map_row2[4] = {
    {15, 0, 7}, {13, 0, 7}, {11, 0, 7}, {9, 0, 7}};
const DecimalPointLocation dp_map_row3[4] = {
    {15, 1, 3}, {13, 1, 3}, {11, 1, 3}, {9, 1, 3}};
const DecimalPointLocation dp_map_row4[4] = {
    {15, 1, 7}, {13, 1, 7}, {11, 1, 7}, {9, 1, 7}};
const DecimalPointLocation dp_map_row5_left[4] = { // For D17, D18, D19, D20
    {0, 1, 0},
    {2, 1, 0},
    {4, 1, 0},
    {6, 1, 0}};
const DecimalPointLocation dp_map_row5_right[3] = { // For D21, D22, D23
    {1, 1, 7},
    {3, 1, 7},
    {5, 1, 7}};

// =============================================================================
// Section: Local (Static) Functions
// =============================================================================

/**
 * @brief Displays a 4-digit floating-point number on a line of the LCD.
 * @param value The floating-point value to display.
 * @param precision The number of digits to show after the decimal point.
 * @param pin_map An array of 4 integers mapping the digits to their base
 * indices.
 * @param dp_map An array of 4 DecimalPointLocation structs for that line.
 * @param row The display row, which determines how the data is transformed.
 */
static void LCD_DisplayFloatLine(float value, int precision, const int *pin_map,
                                 const DecimalPointLocation *dp_map,
                                 DisplayRow row) {
  char num_str[12];
  char display_chars[4] = {' ', ' ', ' ', ' '};
  int dp_position = -1; // -1 means no decimal point

  // 1. Create the format string and convert the float to a string
  // Use safe snprintf to format the float directly into num_str.
  // We use the '*' modifier to pass width and precision as arguments.
  
  if (precision > 0) {
    // Format: e.g., width=5, precision=2 -> "%5.2f"
    // (4 digits + 1 decimal point = 5 total width)
    snprintf(num_str, sizeof(num_str), "%*.*f", 4 + 1, precision, value);
  } else {
    // Format: e.g., width=4, precision=0 -> "%4.0f"
    snprintf(num_str, sizeof(num_str), "%*.*f", 4, 0, value);
  }

  // 2. Parse the formatted string to find digits and the decimal point
  int display_idx = 3; // Start filling from the rightmost digit
  for (int i = strlen(num_str) - 1; i >= 0 && display_idx >= 0; i--) {
    if (num_str[i] >= '0' && num_str[i] <= '9') {
      display_chars[display_idx--] = num_str[i];
    } else if (num_str[i] == '.') {
      dp_position = display_idx;
    }
  }

  // 3. Write the digits to the lcddata buffer
  for (int i = 0; i < 4; i++) {
    int digit_value =
        (display_chars[i] == ' ') ? BLANK_DIGIT : (display_chars[i] - '0');

    int base_pin_index = pin_map[i];
    const DigitPattern *config = &master_digit_lookup_table[digit_value];

    uint8_t val1 = config->pin1_pattern;
    uint8_t val2 = config->pin2_pattern;

    switch (row) {
    case ROW_1_COM1_4: // COM1-4, low nibble
      lcddata[base_pin_index][0] = (lcddata[base_pin_index][0] & 0xF0) | val1;
      lcddata[base_pin_index + 1][0] =
          (lcddata[base_pin_index + 1][0] & 0xF0) | val2;
      break;

    case ROW_2_COM5_8: // COM5-8, high nibble
      lcddata[base_pin_index][0] =
          (lcddata[base_pin_index][0] & 0x0F) | (val1 << 4);
      lcddata[base_pin_index + 1][0] =
          (lcddata[base_pin_index + 1][0] & 0x0F) | (val2 << 4);
      break;

    case ROW_3_COM9_12: // COM9-12, low nibble
      lcddata[base_pin_index][1] = (lcddata[base_pin_index][1] & 0xF0) | val1;
      lcddata[base_pin_index + 1][1] =
          (lcddata[base_pin_index + 1][1] & 0xF0) | val2;
      break;

    case ROW_4_COM13_16: // COM13-16, high nibble
      lcddata[base_pin_index][1] =
          (lcddata[base_pin_index][1] & 0x0F) | (val1 << 4);
      lcddata[base_pin_index + 1][1] =
          (lcddata[base_pin_index + 1][1] & 0x0F) | (val2 << 4);
      break;
    }
  }

  // 4. Set the decimal point if found
  if (dp_position >= 0 && dp_position < 4) {
    const DecimalPointLocation *dp = &dp_map[dp_position];
    lcddata[dp->seg_index][dp->com_byte] |= (1 << dp->com_bit);
  }
}

// =============================================================================
// Section: Public Functions
// =============================================================================

// Function to clear the entire LCD data buffer.
void LCD_ClearBuffer(void) { memset(lcddata, 0, sizeof(lcddata)); }

/**
 * @brief Displays a 4-digit number on the top line (Voltage/KVA).
 */
void LCD_DisplayTopLine(float number, int precision) {
  const int pin_map[4] = {15, 13, 11, 9};
  LCD_DisplayFloatLine(number, precision, pin_map, dp_map_row1, ROW_1_COM1_4);
}

/**
 * @brief Displays a 4-digit number on the second line (Amps/KVAr).
 */
void LCD_DisplaySecondLine(float number, int precision) {
  const int pin_map[4] = {15, 13, 11, 9};
  LCD_DisplayFloatLine(number, precision, pin_map, dp_map_row2, ROW_2_COM5_8);
}

/**
 * @brief Displays a 4-digit number on the third line (P.F./THD).
 */
void LCD_DisplayThirdLine(float number, int precision) {
  const int pin_map[4] = {15, 13, 11, 9};
  LCD_DisplayFloatLine(number, precision, pin_map, dp_map_row3, ROW_3_COM9_12);
}

/**
 * @brief Displays a 4-digit number on the fourth line (KWatts/Hz).
 */
void LCD_DisplayFourthLine(float number, int precision) {
  const int pin_map[4] = {15, 13, 11, 9};
  LCD_DisplayFloatLine(number, precision, pin_map, dp_map_row4, ROW_4_COM13_16);
}

/**
 * @brief Displays an 8-digit number on the fifth line (Energy).
 * @note This function is for displaying large integer values like energy
 * readings and does not use the dynamic decimal point system.
 */
void LCD_DisplayFifthLine(long long number) {
  char num_str[9];
  sprintf(num_str, "%08lld", number);

  const int pin_map_d21_d24[4] = {6, 4, 2, 0};
  const int pin_map_d17_d20[4] = {0, 2, 4, 6};

  // Clear previous data for the entire fifth line
  for (int i = 0; i < 8; i++) {
    // Clear only the nibbles/bytes related to the 5th row digits
    lcddata[i][1] = 0x00;
  }

  // --- Display the first 4 digits on the LEFT block (D21-D24) ---
  for (int i = 0; i < 4; i++) {
    int digit_value = num_str[i] - '0';
    if (digit_value >= 0 && digit_value <= 9) {
      int base_pin_index = pin_map_d21_d24[i];
      const DigitPattern *config = &master_digit_lookup_table_row5[digit_value];

      lcddata[base_pin_index][1] |= config->pin1_pattern;
      lcddata[base_pin_index + 1][1] |= config->pin2_pattern;
    }
  }

  // --- Display the last 4 digits on the RIGHT block (D17-D20) ---
  for (int i = 0; i < 4; i++) {
    int digit_value = num_str[i + 4] - '0';
    if (digit_value >= 0 && digit_value <= 9) {
      int base_pin_index = pin_map_d17_d20[i];
      const DigitPattern *config =
          &master_digit_lookup_table_row5_grp2[digit_value];

      lcddata[base_pin_index][1] |= (config->pin1_pattern << 4);
      lcddata[base_pin_index + 1][1] |= (config->pin2_pattern << 4);
    }
  }
}

/**
 * @brief Displays an 8-digit floating-point number on the fifth line.
 */
void LCD_DisplayFifthLineFloat(double number, int precision) {
  char num_str[40];
  char display_chars[8];
  int dp_position = -1;

  // 1. Format the double into a string
  sprintf(num_str, "%.*f", precision, number);

  // 2. Find the logical position of the decimal point (0-indexed from the left)
  char *dot_ptr = strchr(num_str, '.');
  if (dot_ptr != NULL) {
    dp_position = (dot_ptr - num_str) - 1;
  }

  // 3. Parse the string to get 8 digits, left-aligned in a temp buffer
  char temp_digits[9] = {0};
  int temp_idx = 0;
  for (int i = 0; i < strlen(num_str) && temp_idx < 8; i++) {
    if (num_str[i] >= '0' && num_str[i] <= '9') {
      temp_digits[temp_idx++] = num_str[i];
    }
  }

  // 4. Right-align the temp digits into the final display_chars buffer
  memset(display_chars, ' ', 8);
  int offset = 8 - strlen(temp_digits);
  if (offset < 0)
    offset = 0;
  strcpy(&display_chars[offset], temp_digits);

  // 5. Adjust decimal position based on the right-alignment offset
  if (dp_position != -1) {
    dp_position += offset;
  }

  const int pin_map_d21_d24[4] = {6, 4, 2, 0};
  const int pin_map_d17_d20[4] = {0, 2, 4, 6};

  // 6. Display the first 4 digits on the LEFT block (D21-D24)
  for (int i = 0; i < 4; i++) {
    int digit_value =
        (display_chars[i] == ' ') ? BLANK_DIGIT : (display_chars[i] - '0');
    int base_pin_index = pin_map_d21_d24[i];
    const DigitPattern *config = &master_digit_lookup_table_row5[digit_value];
    lcddata[base_pin_index][1] |= config->pin1_pattern;
    lcddata[base_pin_index + 1][1] |= config->pin2_pattern;
  }

  // 7. Display the last 4 digits on the RIGHT block (D17-D20)
  for (int i = 0; i < 4; i++) {
    int digit_value = (display_chars[i + 4] == ' ')
                          ? BLANK_DIGIT
                          : (display_chars[i + 4] - '0');
    int base_pin_index = pin_map_d17_d20[i];
    const DigitPattern *config =
        &master_digit_lookup_table_row5_grp2[digit_value];
    lcddata[base_pin_index][1] |= (config->pin1_pattern << 4);
    lcddata[base_pin_index + 1][1] |= (config->pin2_pattern << 4);
  }

  // 8. Set the decimal point using the correct logical position
  if (dp_position >= 0 && dp_position < 8) {
    if (dp_position < 4) { // DP is in the LEFT block (D21-D24)
      const DecimalPointLocation *dp = &dp_map_row5_left[3 - dp_position];
      lcddata[dp->seg_index][dp->com_byte] |= (1 << dp->com_bit);
    } else { // DP is in the RIGHT block (D17-D20)
      int right_idx = dp_position - 4;
      const DecimalPointLocation *dp = &dp_map_row5_right[right_idx];
      lcddata[dp->seg_index][dp->com_byte] |= (1 << dp->com_bit);
    }
  }
}