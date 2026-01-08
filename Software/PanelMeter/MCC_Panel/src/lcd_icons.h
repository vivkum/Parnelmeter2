// File: lcd_icons.h

#ifndef LCD_ICONS_H
#define LCD_ICONS_H

#include <stdbool.h>
#include <stdint.h>
#include "LCD_FTI/lcd_7seg.h" // For AnnunciatorID and the global lcddata buffer

/**
 * @brief Sets the state of a specific annunciator icon on the LCD.
 *
 * This function provides a high-level interface to turn any icon
 * defined in the AnnunciatorID enum either ON or OFF.
 *
 * @param icon The ID of the icon to modify (e.g., ANN_KVOLTS).
 * @param state The desired state: 'true' for ON, 'false' for OFF.
 */
void LCD_Icon_SetState(AnnunciatorID icon, bool state);

#endif // LCD_ICONS_H