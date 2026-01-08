/*******************************************************************************
  MPLAB Harmony Application Header File

  Company:
    Microchip Technology Inc.

  File Name:
    appcom485.h

  Summary:
    This header file provides prototypes and definitions for the application.

  Description:
    This header file provides function prototypes and data type definitions for
    the application.  Some of these are required by the system (such as the
    "APPCOM485_Initialize" and "APPCOM485_Tasks" prototypes) and some of them are only used
    internally by the application (such as the "APPCOM485_STATES" definition).  Both
    are defined here for convenience.
*******************************************************************************/

#ifndef _APPCOM485_H
#define _APPCOM485_H

// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "configuration.h"
#include "general/global.h"
#include "appmeter.h"
#include "system/time/sys_time.h"
// DOM-IGNORE-BEGIN
#ifdef __cplusplus  // Provide C++ Compatibility

extern "C" {

#endif
// DOM-IGNORE-END

// *****************************************************************************
// *****************************************************************************
// Section: Type Definitions
// *****************************************************************************
// *****************************************************************************

// *****************************************************************************
/* Application states

  Summary:
    Application states enumeration

  Description:
    This enumeration defines the valid application states.  These states
    determine the behavior of the application at various times.
*/

typedef enum
{
    READreg=0,
    READvolt,
            READcur,
            READpwrva,
            READpwrw,
            CalVA,
            CalIA,
            InitAfe,
            INVALID
            
}CMDtype;
    
typedef enum
{
    /* Application's state machine's initial state. */
    APPCOM485_STATE_INIT=0,
    APPCOM485_STATE_SERVICE_TASKS,
    /* TODO: Define states used by the application state machine. */

} APPCOM485_STATES;


// *****************************************************************************
/* Application Data

  Summary:
    Holds application data

  Description:
    This structure holds the application's data.

  Remarks:
    Application strings and buffers are be defined outside this structure.
 */

typedef struct
{
    /* The application's current state */
    APPCOM485_STATES state;
    uart_params com;
    SYS_TIME_HANDLE RS485TimerHandle;
    CMDtype cmd;
    
    /* TODO: Define any additional data used by the application. */

} APPCOM485_DATA;

// *****************************************************************************
// *****************************************************************************
// Section: Application Callback Routines
// *****************************************************************************
// *****************************************************************************
/* These routines are called by drivers when certain events occur.
*/

// *****************************************************************************
// *****************************************************************************
// Section: Application Initialization and State Machine Functions
// *****************************************************************************
// *****************************************************************************
extern APPCOM485_DATA appcom485Data;
/*******************************************************************************
  Function:
    void APPCOM485_Initialize ( void )

  Summary:
     MPLAB Harmony application initialization routine.

  Description:
    This function initializes the Harmony application.  It places the
    application in its initial state and prepares it to run so that its
    APPCOM485_Tasks function can be called.

  Precondition:
    All other system initialization routines should be called before calling
    this routine (in "SYS_Initialize").

  Parameters:
    None.

  Returns:
    None.

  Example:
    <code>
    APPCOM485_Initialize();
    </code>

  Remarks:
    This routine must be called from the SYS_Initialize function.
*/

void APPCOM485_Initialize ( void );


/*******************************************************************************
  Function:
    void APPCOM485_Tasks ( void )

  Summary:
    MPLAB Harmony Demo application tasks function

  Description:
    This routine is the Harmony Demo application's tasks function.  It
    defines the application's state machine and core logic.

  Precondition:
    The system and application initialization ("SYS_Initialize") should be
    called before calling this.

  Parameters:
    None.

  Returns:
    None.

  Example:
    <code>
    APPCOM485_Tasks();
    </code>

  Remarks:
    This routine must be called from SYS_Tasks() routine.
 */

void APPCOM485_Tasks( void );
void APPCOM485_send_data(void);
void APPCOM485_print_data(char *msg);
void APPCOMRS485_rxflush(void);
void APPCOM485_receive_data_start(void);
void APPCOM485_rx_task(void);
void APPCOM485_rx_overflow_fun(void);
void APPCOM485_execmd(CMDtype command_t);
CMDtype APPCOM485_parse_data(const char* cmd_to_find);
//DOM-IGNORE-BEGIN
#ifdef __cplusplus
}
#endif
//DOM-IGNORE-END

#endif /* _APPCOM485_H */

/*******************************************************************************
 End of File
 */

