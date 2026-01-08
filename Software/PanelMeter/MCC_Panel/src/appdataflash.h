/*******************************************************************************
  MPLAB Harmony Application Header File

  Company:
    Microchip Technology Inc.

  File Name:
    appdataflash.h

  Summary:
    This header file provides prototypes and definitions for the application.

  Description:
    This header file provides function prototypes and data type definitions for
    the application.  Some of these are required by the system (such as the
    "APPDATAFLASH_Initialize" and "APPDATAFLASH_Tasks" prototypes) and some of them are only used
    internally by the application (such as the "APPDATAFLASH_STATES" definition).  Both
    are defined here for convenience.
*******************************************************************************/

#ifndef _APPDATAFLASH_H
#define _APPDATAFLASH_H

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
#include "system/fs/sys_fs.h"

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
#define BUFFER_SIZE                (4096U)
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
    APPDATAFLASH_STATE_INIT=0,
    APPDATAFLASH_STATE_SERVICE_TASKS,
#if SYS_FS_AUTOMOUNT_ENABLE
    /* Wait for disk Mount */
    APPDATAFLASH_MOUNT_WAIT,
#else
    /* Mount the disk */
    APPDATAFLASH_MOUNT_DISK,
#endif

    /* The app formats the disk. */
    APPDATAFLASH_FORMAT_DISK,

    /* The app opens the file */
    APPDATAFLASH_OPEN_FILE,

    /* The app writes data to the file */
    APPDATAFLASH_WRITE_TO_FILE,

    /* The app performs a file sync operation. */
    APPDATAFLASH_FLUSH_FILE,

    /* The app checks the file status */
    APPDATAFLASH_READ_FILE_STAT,

    /* The app checks the file size */
    APPDATAFLASH_READ_FILE_SIZE,

    /* The app does a file seek to the end of the file. */
    APPDATAFLASH_DO_FILE_SEEK,

    /* The app checks for EOF */
    APPDATAFLASH_CHECK_EOF,

    /* The app does another file seek, to move file pointer to the beginning of
     * the file. */
    APPDATAFLASH_DO_ANOTHER_FILE_SEEK,

    /* The app reads and verifies the written data. */
    APPDATAFLASH_READ_FILE_CONTENT,

    /* The app closes the file. */
    APPDATAFLASH_CLOSE_FILE,

    /* The app unmounts the disk. */
    APPDATAFLASH_UNMOUNT_DISK,

    /* The app idles */
    APPDATAFLASH_IDLE,

    /* An app error has occurred */
    APPDATAFLASH_ERROR

} APPDATAFLASH_STATES;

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
    /* SYS_FS File handle */
    SYS_FS_HANDLE fileHandle;

    /* Application's current state */
    APPDATAFLASH_STATES state;

    /* Read Buffer */
    CACHE_ALIGN uint8_t readBuffer[BUFFER_SIZE];

    /* Write Buffer*/
    CACHE_ALIGN uint8_t writeBuffer[BUFFER_SIZE];

    SYS_FS_FSTAT fileStatus;

    long fileSize;

    bool diskMounted;

    bool diskFormatRequired;

} APPDATAFLASH_DATA;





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
    void APPDATAFLASH_Initialize ( void )

  Summary:
     MPLAB Harmony application initialization routine.

  Description:
    This function initializes the Harmony application.  It places the
    application in its initial state and prepares it to run so that its
    APPDATAFLASH_Tasks function can be called.

  Precondition:
    All other system initialization routines should be called before calling
    this routine (in "SYS_Initialize").

  Parameters:
    None.

  Returns:
    None.

  Example:
    <code>
    APPDATAFLASH_Initialize();
    </code>

  Remarks:
    This routine must be called from the SYS_Initialize function.
*/

void APPDATAFLASH_Initialize ( void );


/*******************************************************************************
  Function:
    void APPDATAFLASH_Tasks ( void )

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
    APPDATAFLASH_Tasks();
    </code>

  Remarks:
    This routine must be called from SYS_Tasks() routine.
 */

void APPDATAFLASH_Tasks( void );

//DOM-IGNORE-BEGIN
#ifdef __cplusplus
}
#endif
//DOM-IGNORE-END

#endif /* _APPDATAFLASH_H */

/*******************************************************************************
 End of File
 */

