#ifndef _APP_PULSE_H
#define _APP_PULSE_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Initializes the pulse logic module.
 */
void APP_PULSE_Initialize(void);

/**
 * @brief Main pulse logic task.
 * This should be called every 1 second.
 */
void APP_PULSE_Tasks(void);

/**
 * @brief Millisecond timer callback for pulse width control.
 * This should be called by the 1ms system timer.
 */
void APP_PULSE_Timer_Callback_ms(void);

#endif // _APP_PULSE_H