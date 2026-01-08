/*******************************************************************************
  Main Source File

  Company:
    Microchip Technology Inc.

  File Name:
    main.c

  Summary:
    This file contains the "main" function for a project.

  Description:
    This file contains the "main" function for a project.  The
    "main" function calls the "SYS_Initialize" function to initialize the state
    machines of all modules in the system
 *******************************************************************************/

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include <stddef.h>                     // Defines NULL
#include <stdbool.h>                    // Defines true
#include <stdlib.h>                     // Defines EXIT_FAILURE
#include "definitions.h"                // SYS function prototypes
#include "i2c_disp/I2C.h"
#include "applcd.h"                     // ? ADDED: Include applcd.h to access its data structure
#include "appmeter.h"
#include "app_modbus.h"
#include "app_pulse.h"

// *****************************************************************************
// *****************************************************************************
// Section: Main Entry Point
// *****************************************************************************
// *****************************************************************************

volatile uint32_t cntr;
static uint32_t rtc_second_counter = 0;  // Counter for RTC seconds

void gp_timer_callback1ms(uintptr_t context)
{
    cntr++;
    if(cntr>500)
    {
        //LED_Toggle();
        cntr=0;
    }
    
    i2c5_timeout();

    if (applcdData.scroll_timer_ms > 0)
    {
        applcdData.scroll_timer_ms--;
    }
    
    // Modbus timer
    if (appModbusData.update_timer_ms > 0)
    {
        appModbusData.update_timer_ms--;
    }
    
    APP_PULSE_Timer_Callback_ms();
    
    // RTC second timer - increment every 1000ms (1 second)
    rtc_second_counter++;
    if (rtc_second_counter >= 1000)
    {
        rtc_second_counter = 0;
        apprtcData.time_update_required = true;  // Set flag for RTC update
    }
    
    APPMETER_Energy_timer();
}

int main ( void )
{
    /* Initialize all modules */
    SYS_Initialize ( NULL );
    cntr=0;
    SYSTICK_TimerCallbackSet ( gp_timer_callback1ms, 0);
    SYSTICK_TimerStart();
    SYSTICK_DelayMs(200);
    while ( true )
    {
        /* Maintain state machines of all polled MPLAB Harmony modules. */
        SYS_Tasks ( );
    }

    /* Execution should not come here during normal operation */

    return ( EXIT_FAILURE );
}


/*******************************************************************************
 End of File
*/

