/*******************************************************************************
  MPLAB Harmony Application Source File

  Company:
    Microchip Technology Inc.

  File Name:
    apptouch.c

  Summary:
    This file contains the source code for the MPLAB Harmony application.

  Description:
    This file contains the source code for the MPLAB Harmony application.  It
    implements the logic of the application's state machine and it may call
    API routines of other MPLAB Harmony modules in the system, such as drivers,
    system services, and middleware.  However, it does not call any of the
    system interfaces (such as the "Initialize" and "Tasks" functions) of any of
    the modules in the system or make any assumptions about when those functions
    are called.  That is the responsibility of the configuration-specific system
    files.
 *******************************************************************************/

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include "apptouch.h"
#include "definitions.h"
#include "touch/touch.h"
#include "at90e_xx/at90e_xx.h"
#include "applcd.h" // Required for new page scrolling functions
#include "app_minmax.h"

// *****************************************************************************
// *****************************************************************************
// Section: Global Data Definitions
// *****************************************************************************
// *****************************************************************************

// *****************************************************************************
/* Application Data

  Summary:
    Holds application data

  Description:
    This structure holds the application's data.

  Remarks:
    This structure should be initialized by the APPTOUCH_Initialize function.

    Application strings and buffers are be defined outside this structure.
*/

#define NUM_TOUCH_SENSORS 6

APPTOUCH_DATA apptouchData;

// *****************************************************************************
// *****************************************************************************
// Section: Application Callback Functions
// *****************************************************************************
// *****************************************************************************

/* TODO:  Add any necessary callback functions.
*/

// *****************************************************************************
// *****************************************************************************
// Section: Application Local Functions
// *****************************************************************************
// *****************************************************************************


/* TODO:  Add any necessary local functions.
*/

volatile uint8_t cntr_temp=0;
volatile uint16_t test_number=11;
volatile  uint16_t test_cntr=0;

void touch_status_get(void)
{
    uint8_t key_status = 0u;
    uint8_t any_key_touched = 0u; // Use a single flag instead of an array

    // Loop through all sensors instead of repeating code
    for (int i = 0; i < NUM_TOUCH_SENSORS; i++)
    {
        // Get the current state of the sensor
        key_status = get_sensor_state(i) & KEY_TOUCHED_MASK;

        if (0u != key_status) // The sensor is currently touched
        {
            // Check if this is a NEW press (was not pressed before)
            if (apptouchData.key_pressed[i] == 0)
            {
                apptouchData.key_pressed[i] = 1;
                apptouchData.key_active[i] = 1;
            }
            // Mark that at least one key is being touched
            any_key_touched = 1;
        }
        else // The sensor is not touched
        {
            // Check if the key was just released
            if (apptouchData.key_pressed[i] == 1)
            {
                apptouchData.key_pressed[i] = 0;
            }
        }
    }

    // After checking all sensors, update the LED and Backlight once
    if (any_key_touched)
    {
        // LED_Set();
        // TFT_BKL_Set();
    }
    else
    {
        // LED_Clear();
        // TFT_BKL_Clear();
    }
    
}
// *****************************************************************************
// *****************************************************************************
// Section: Application Initialization and State Machine Functions
// *****************************************************************************
// *****************************************************************************

void touch_loop(void){

    /* call touch process function */
    touch_process();

    if(measurement_done_touch == 1u)
    {
        measurement_done_touch = 0u;
        // process touch data
        touch_status_get();
    }

}
/*******************************************************************************
  Function:
    void APPTOUCH_Initialize ( void )

  Remarks:
    See prototype in apptouch.h.
 */

void APPTOUCH_Initialize ( void )
{
    /* Place the App state machine in its initial state. */
    apptouchData.state = APPTOUCH_STATE_INIT;

    apptouchData.key_pressed[0] = 0;
    apptouchData.key_pressed[1] = 0;
    apptouchData.key_pressed[2] = 0;
    apptouchData.key_pressed[3] = 0;
    apptouchData.key_pressed[4] = 0;
    apptouchData.key_pressed[5] = 0;

    apptouchData.key_active[0] =0;
    apptouchData.key_active[1] =0;
    apptouchData.key_active[2] =0;
    apptouchData.key_active[3] =0;
    apptouchData.key_active[4] =0;
    apptouchData.key_active[5] =0;



    /* TODO: Initialize your application's state machine and other
     * parameters.
     */
}


/******************************************************************************
  Function:
    void APPTOUCH_Tasks ( void )

  Remarks:
    See prototype in apptouch.h.
 */

void APPTOUCH_Tasks ( void )
{

    /* Check the application's current state. */
    switch ( apptouchData.state )
    {
        /* Application's initial state. */
        case APPTOUCH_STATE_INIT:
        {
            bool appInitialized = true;


            if (appInitialized)
            {
              cntr_temp =0;

                apptouchData.state = APPTOUCH_STATE_SERVICE_TASKS;
            }
            break;
        }

        case APPTOUCH_STATE_SERVICE_TASKS:
        {
            touch_loop();

            // --- Page Scroll Logic ---
            // Button 0 = Previous Page
            if(apptouchData.key_active[0]==1) 
            {
              apptouchData.key_active[0]=0;
              APPLCD_PreviousPage(); 
            }
            
            // Button 1 = Next Page
            if(apptouchData.key_active[1]==1)
            {
              apptouchData.key_active[1]=0;
              APPLCD_NextPage();
            }

            // Button 2 = Toggle Min/Max (NEW LOGIC)
            if(apptouchData.key_active[2]==1) 
            {
              apptouchData.key_active[2]=0;
              
              // Check if we are on a Min/Max page
              if (applcdData.currentPage >= PAGE_MIN_MAX_V_LN && 
                  applcdData.currentPage <= PAGE_MIN_MAX_UNB)
              {
                  // Toggle the flag
                  applcdData.min_max_display_is_min = !applcdData.min_max_display_is_min;
                  applcdData.view_mode = VIEW_MODE_VALUE;
                  applcdData.view_toggle_timer = 4000;
                  
                  // Force a screen redraw, but don't change page
                  APPLCD_DrawScreen_NoUpdate();
                  APPLCD_update();
                  applcdData.state = APPLCD_STATE_WAIT_I2C_WRITE;
              }
            }

            // Button 3 = Unused (was Row 4)
            /*
            if(apptouchData.key_active[3]==1) 
            {
              apptouchData.key_active[3]=0;
              // APPLCD_ToggleDisplayModeRow4(); // OLD
            }
            */
            
            // Button 4 = Unused (was Row 5)
            /*
            if(apptouchData.key_active[4]==1)
            {
              apptouchData.key_active[4]=0;
              // APPLCD_ToggleDisplayModeRow5(); // OLD
            }
            */
            
            // Button 5 = Clear (Keep as is)
            if(apptouchData.key_active[5]==1)
            {
              apptouchData.key_active[5]=0;
              APPLCD_Clear();
            }

            break;

        }

        /* TODO: implement your application state machine.*/


        /* The default state should never be executed. */
        default:
        {
            /* TODO: Handle error in application's state machine. */
            break;
        }
    }
}


/*******************************************************************************
 End of File
 */