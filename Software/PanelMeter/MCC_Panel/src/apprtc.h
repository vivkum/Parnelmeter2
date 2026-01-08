/*******************************************************************************
  MPLAB Harmony Application Header File

  Company:
    Microchip Technology Inc.

  File Name:
    apprtc.h

  Summary:
    This header file provides prototypes and definitions for the RTC application.

  Description:
    This header file provides function prototypes and data type definitions for
    the RTC application. It handles real-time clock initialization, timekeeping,
    and time/date display formatting.
*******************************************************************************/

#ifndef _APPRTC_H
#define _APPRTC_H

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
#include "peripheral/rtc/plib_rtc.h"

// DOM-IGNORE-BEGIN
#ifdef __cplusplus
extern "C" {
#endif
// DOM-IGNORE-END

// *****************************************************************************
// *****************************************************************************
// Section: Type Definitions
// *****************************************************************************
// *****************************************************************************

// *****************************************************************************
/* RTC Time Structure

  Summary:
    Holds RTC time values in BCD format

  Description:
    This structure holds the time values (hours, minutes, seconds) in BCD format.
*/

typedef struct
{
    uint8_t hours;      // Hours in BCD (00-23)
    uint8_t minutes;    // Minutes in BCD (00-59)
    uint8_t seconds;    // Seconds in BCD (00-59)
} RTC_TIME;

// *****************************************************************************
/* RTC Date Structure

  Summary:
    Holds RTC date values in BCD format

  Description:
    This structure holds the date values (day, month, year, weekday) in BCD format.
*/

typedef struct
{
    uint8_t day;        // Day in BCD (01-31)
    uint8_t month;      // Month in BCD (01-12)
    uint8_t year;       // Year in BCD (00-99, representing 2000-2099)
    uint8_t weekday;    // Day of week (0=Sunday, 6=Saturday)
} RTC_DATE;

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
    /* Application's state machine's initial state. */
    APPRTC_STATE_INIT=0,
    APPRTC_STATE_SERVICE_TASKS,
    /* TODO: Define states used by the application state machine. */

} APPRTC_STATES;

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
    APPRTC_STATES state;

    /* RTC time data */
    RTC_TIME time;
    
    /* RTC date data */
    RTC_DATE date;
    
    /* RTC initialization flag */
    bool rtc_initialized;
    
    /* Tick counter (incremented every second) */
    uint32_t tick_counter;
    
    /* Flag to indicate time update is required */
    bool time_update_required;

} APPRTC_DATA;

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

/*******************************************************************************
  Function:
    void APPRTC_Initialize ( void )

  Summary:
     MPLAB Harmony application initialization routine.

  Description:
    This function initializes the Harmony application.  It places the
    application in its initial state and prepares it to run so that its
    APPRTC_Tasks function can be called.

  Precondition:
    All other system initialization routines should be called before calling
    this routine (in "SYS_Initialize").

  Parameters:
    None.

  Returns:
    None.

  Example:
    <code>
    APPRTC_Initialize();
    </code>

  Remarks:
    This routine must be called from the SYS_Initialize function.
*/

void APPRTC_Initialize ( void );


/*******************************************************************************
  Function:
    void APPRTC_Tasks ( void )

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
    APPRTC_Tasks();
    </code>

  Remarks:
    This routine must be called from SYS_Tasks() routine.
 */

void APPRTC_Tasks( void );

/*******************************************************************************
  Function:
    void APPRTC_SetTime(uint8_t hours, uint8_t minutes, uint8_t seconds)

  Summary:
    Sets the RTC time

  Description:
    This function sets the RTC time values. Values should be in decimal format
    (0-23 for hours, 0-59 for minutes and seconds).

  Parameters:
    hours - Hours (0-23)
    minutes - Minutes (0-59)
    seconds - Seconds (0-59)

  Returns:
    None.
*/
void APPRTC_SetTime(uint8_t hours, uint8_t minutes, uint8_t seconds);

/*******************************************************************************
  Function:
    void APPRTC_SetDate(uint8_t day, uint8_t month, uint8_t year)

  Summary:
    Sets the RTC date

  Description:
    This function sets the RTC date values. Values should be in decimal format.
    Year represents 2000-2099 (e.g., 25 for 2025).

  Parameters:
    day - Day of month (1-31)
    month - Month (1-12)
    year - Year (0-99, representing 2000-2099)

  Returns:
    None.
*/
void APPRTC_SetDate(uint8_t day, uint8_t month, uint8_t year);

/*******************************************************************************
  Function:
    void APPRTC_GetTime(RTC_TIME* time)

  Summary:
    Gets the current RTC time

  Description:
    This function retrieves the current RTC time values in BCD format.

  Parameters:
    time - Pointer to RTC_TIME structure to store the time

  Returns:
    None.
*/
void APPRTC_GetTime(RTC_TIME *time);

/*******************************************************************************
  Function:
    void APPRTC_GetDate(RTC_DATE* date)

  Summary:
    Gets the current RTC date

  Description:
    This function retrieves the current RTC date values in BCD format.

  Parameters:
    date - Pointer to RTC_DATE structure to store the date

  Returns:
    None.
*/
void APPRTC_GetDate(RTC_DATE *date);

/*******************************************************************************
  Function:
    void APPRTC_FormatTimeString(char* buffer, size_t buffer_size)

  Summary:
    Formats the current time as a string

  Description:
    This function formats the current time as a string in HH:MM:SS format.

  Parameters:
    buffer - Pointer to buffer to store the formatted string
    buffer_size - Size of the buffer (must be at least 9 bytes)

  Returns:
    None.
*/
void APPRTC_FormatTimeString(char *buffer, size_t buffer_size);

/*******************************************************************************
  Function:
    void APPRTC_FormatDateString(char* buffer, size_t buffer_size)

  Summary:
    Formats the current date as a string

  Description:
    This function formats the current date as a string in DD-MM-YY format.

  Parameters:
    buffer - Pointer to buffer to store the formatted string
    buffer_size - Size of the buffer (must be at least 9 bytes)

  Returns:
    None.
*/
void APPRTC_FormatDateString(char *buffer, size_t buffer_size);

/*******************************************************************************
  Function:
    void APPRTC_SaveTime(void)

  Summary:
    Saves the current time to persistent storage

  Description:
    This function saves the current time to persistent storage.

  Parameters:
    None.

  Returns:
    None.
*/
void APPRTC_SaveTime(void);

/*******************************************************************************
  Function:
    void APPRTC_LoadTime(void)

  Summary:
    Loads the time from persistent storage

  Description:
    This function loads the time from persistent storage.

  Parameters:
    None.

  Returns:
    None.
*/
void APPRTC_LoadTime(void);

/*******************************************************************************
  Function:
    void APPRTC_SaveDate(void)

  Summary:
    Saves the current date to persistent storage

  Description:
    This function saves the current date to persistent storage.

  Parameters:
    None.

  Returns:
    None.
*/
void APPRTC_SaveDate(void);

/*******************************************************************************
  Function:
    void APPRTC_LoadDate(void)

  Summary:
    Loads the date from persistent storage

  Description:
    This function loads the date from persistent storage.

  Parameters:
    None.

  Returns:
    None.
*/
void APPRTC_LoadDate(void);

// *****************************************************************************
// *****************************************************************************
// Section: Extern declarations
// *****************************************************************************
// *****************************************************************************

extern APPRTC_DATA apprtcData;

//DOM-IGNORE-BEGIN
#ifdef __cplusplus
}
#endif
//DOM-IGNORE-END

#endif /* _APPRTC_H */

/*******************************************************************************
 End of File
 */