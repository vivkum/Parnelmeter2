/*******************************************************************************
  MPLAB Harmony Application Source File

  Company:
    Microchip Technology Inc.

  File Name:
    appdataflash.c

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

#include "appdataflash.h"
#include <stdio.h>


#define DEBUG_DF

#if SYS_FS_AUTOMOUNT_ENABLE
    #define APP_MOUNT_NAME          SYS_FS_MEDIA_IDX0_MOUNT_NAME_VOLUME_IDX0
    #define APP_DEVICE_NAME         SYS_FS_MEDIA_IDX0_DEVICE_NAME_VOLUME_IDX0
#else
    #define APP_MOUNT_NAME          "/mnt/myDrive1"
    #define APP_DEVICE_NAME         "/dev/mtda1"
    #define APP_FS_TYPE             FAT
#endif

#define APP_FILE_NAME               "newfile.txt"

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
    This structure should be initialized by the APPDATAFLASH_Initialize function.

    Application strings and buffers are be defined outside this structure.
*/

APPDATAFLASH_DATA CACHE_ALIGN appdataflashData;
/* Work buffer used by FAT FS during Format */
static uint8_t CACHE_ALIGN work[SYS_FS_FAT_MAX_SS];

SYS_FS_FORMAT_PARAM formatOpt;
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


// *****************************************************************************
// *****************************************************************************
// Section: Application Initialization and State Machine Functions
// *****************************************************************************
// *****************************************************************************

/*******************************************************************************
  Function:
    void APPDATAFLASH_Initialize ( void )

  Remarks:
    See prototype in appdataflash.h.
 */

void APPDATAFLASH_Initialize ( void )
{
    /* Place the App state machine in its initial state. */
   // appdataflashData.state = APPDATAFLASH_STATE_INIT;

 uint32_t i;

    for (i = 0; i < BUFFER_SIZE; i++)
    {
        appdataflashData.writeBuffer[i] = i;
    }
    appdataflashData.state = APPDATAFLASH_STATE_INIT;
    /* Initialize the app state to wait for media attach. */

    
}


/******************************************************************************
  Function:
    void APPDATAFLASH_Tasks ( void )

  Remarks:
    See prototype in appdataflash.h.
 */

void APPDATAFLASH_Tasks ( void )
{

    /* Check the application's current state. */
    switch ( appdataflashData.state )
    {
        /* Application's initial state. */
        case APPDATAFLASH_STATE_INIT:
        {
            bool appInitialized = true;


            if (appInitialized)
            {
                #if SYS_FS_AUTOMOUNT_ENABLE
                    appData.state = APP_MOUNT_WAIT;

                    SYS_FS_EventHandlerSet(APP_SysFSEventHandler,(uintptr_t)NULL);
                #else
                    appdataflashData.state = APPDATAFLASH_MOUNT_DISK;
                #endif
                
#ifdef DEBUG_DF
               printf("DATA FLASH OVER SPI Init>Gemini\n");     
#endif
                    
                //appdataflashData.state = APPDATAFLASH_STATE_SERVICE_TASKS;
            }
            break;
        }

        case APPDATAFLASH_STATE_SERVICE_TASKS:
        {

            break;
        }
        
#if SYS_FS_AUTOMOUNT_ENABLE
        case APPDATAFLASH_MOUNT_WAIT:
        {
            if (appdataflashData.diskFormatRequired == true)
            {
                /* Mount was successful. Format the disk. */
                appdataflashData.state = APPDATAFLASH_FORMAT_DISK;
            }
            else if (appdataflashData.diskMounted == true)
            {
                /* Mount was successful. Open the file. */
                appdataflashData.state = APPDATAFLASH_OPEN_FILE;
            }

            break;
        }
#else        
        case APPDATAFLASH_MOUNT_DISK:
        {
            /* Mount the disk */
            if(SYS_FS_Mount(APP_DEVICE_NAME, APP_MOUNT_NAME, APP_FS_TYPE, 0, NULL) != 0)
            {
                /* The disk could not be mounted. Try mounting again until
                 * the operation succeeds. */
#ifdef DEBUG_DF
               printf("DATA FLASH: MOUNT ERROR\n");    
#endif         
               appdataflashData.state = APPDATAFLASH_MOUNT_DISK;
            }
            else
            {
                /* Check If Mount was successful with no file system on media */
                if (SYS_FS_Error() == SYS_FS_ERROR_NO_FILESYSTEM)
                {
                    /* Format the disk. */
                    appdataflashData.state = APPDATAFLASH_FORMAT_DISK;
#ifdef DEBUG_DF
               printf("DATA FLASH: MOUNT SUCCESS\n");     
               printf("DATA FLASH: FORMATING....\n");     
#endif
                }
                else
                {
                    appdataflashData.state = APPDATAFLASH_OPEN_FILE;
#ifdef DEBUG_DF
               printf("DATA FLASH: MOUNT SUCCESS\n");     
               printf("DATA FLASH: Opening File\n");     
#endif
                }
            }

            break;
        }
#endif
        case APPDATAFLASH_FORMAT_DISK:
        {
            formatOpt.fmt = SYS_FS_FORMAT_FAT;
            formatOpt.au_size = 0;

            if (SYS_FS_DriveFormat (APP_MOUNT_NAME, &formatOpt, (void *)work, SYS_FS_FAT_MAX_SS) != SYS_FS_RES_SUCCESS)
            {
                /* Format of the disk failed. */
                appdataflashData.state = APPDATAFLASH_ERROR;
#ifdef DEBUG_DF
               printf("DATA FLASH: Formating Fail\n");     
#endif
            }
            else
            {
                /* Format succeeded. Open a file. */
#ifdef DEBUG_DF
               printf("DATA FLASH: Format Success\n");     
               printf("DATA FLASH: Opening File\n");     
#endif
                appdataflashData.state = APPDATAFLASH_OPEN_FILE;
            }
            break;
        }        
        
        case APPDATAFLASH_OPEN_FILE:
        {
            appdataflashData.fileHandle = SYS_FS_FileOpen(APP_MOUNT_NAME"/"APP_FILE_NAME, (SYS_FS_FILE_OPEN_WRITE_PLUS));
            if(appdataflashData.fileHandle == SYS_FS_HANDLE_INVALID)
            {
                /* File open unsuccessful */
                appdataflashData.state = APPDATAFLASH_ERROR;
#ifdef DEBUG_DF
               printf("DATA FLASH: Error in opening File\n");     
#endif
            }
            else
            {
                /* File open was successful. Write to the file. */
                appdataflashData.state = APPDATAFLASH_WRITE_TO_FILE;
#ifdef DEBUG_DF
               printf("DATA FLASH: File Open\n");     
               printf("DATA FLASH: Now Writing to File\n");     
#endif
            }
            break;
        }        

        case APPDATAFLASH_WRITE_TO_FILE:
        {
            if(SYS_FS_FileWrite (appdataflashData.fileHandle, (void *)appdataflashData.writeBuffer, BUFFER_SIZE) == -1)
            {
                /* Failed to write to the file. */
                appdataflashData.state = APPDATAFLASH_ERROR;
#ifdef DEBUG_DF
               printf("DATA FLASH: File writing error\n");     
#endif
            }
            else
            {
                /* File write was successful. */
                appdataflashData.state = APPDATAFLASH_FLUSH_FILE;
#ifdef DEBUG_DF
               printf("DATA FLASH: File Written Successful\n");     
               printf("DATA FLASH: Now flushing File\n");     
#endif
            }
            break;
        }

        case APPDATAFLASH_FLUSH_FILE:
        {
            if (SYS_FS_FileSync(appdataflashData.fileHandle) != 0)
            {
                /* Could not flush the contents of the file. Error out. */
                appdataflashData.state = APPDATAFLASH_ERROR;
#ifdef DEBUG_DF
               printf("DATA FLASH: Could not flush the content of file\n");     
#endif
            }
            else
            {
                /* Check the file status */
                appdataflashData.state = APPDATAFLASH_READ_FILE_STAT;
#ifdef DEBUG_DF
               printf("DATA FLASH: Flushing success\n");     
               printf("DATA FLASH: Now Reading the File\n");     
#endif
            }
            break;
        }        
        
        case APPDATAFLASH_READ_FILE_STAT:
        {
            if(SYS_FS_FileStat(APP_MOUNT_NAME"/"APP_FILE_NAME, &appdataflashData.fileStatus) == SYS_FS_RES_FAILURE)
            {
                /* Reading file status was a failure */
                appdataflashData.state = APPDATAFLASH_ERROR;
#ifdef DEBUG_DF
               printf("DATA FLASH: Reading File Status Fail\n");     
#endif
            }
            else
            {
                /* Read file size */
                appdataflashData.state = APPDATAFLASH_READ_FILE_SIZE;
#ifdef DEBUG_DF
               printf("DATA FLASH: File is ready to read\n");     
               printf("DATA FLASH: Now Reading File Size\n");     
#endif
            }
            break;
        }        
        

        case APPDATAFLASH_READ_FILE_SIZE:
        {
            appdataflashData.fileSize = SYS_FS_FileSize(appdataflashData.fileHandle);
            if(appdataflashData.fileSize == -1)
            {
                /* Reading file size was a failure */
                appdataflashData.state = APPDATAFLASH_ERROR;
#ifdef DEBUG_DF
               printf("DATA FLASH: Reading File Size Fail\n");     
#endif
            }
            else
            {
                if(appdataflashData.fileSize == appdataflashData.fileStatus.fsize)
                {
                    appdataflashData.state = APPDATAFLASH_DO_FILE_SEEK;
#ifdef DEBUG_DF
               printf("DATA FLASH: Found File size same, Success\n");     
               printf("DATA FLASH: Now Checking File Seek\n");     
#endif
                }
                else
                {
                    appdataflashData.state = APPDATAFLASH_ERROR;
#ifdef DEBUG_DF
               printf("DATA FLASH: Found File size different, Fail\n");     
#endif
                }
            }
            break;
        }
        
        case APPDATAFLASH_DO_FILE_SEEK:
        {
            if(SYS_FS_FileSeek( appdataflashData.fileHandle, appdataflashData.fileSize, SYS_FS_SEEK_SET ) == -1)
            {
                /* File seek caused an error */
                appdataflashData.state = APPDATAFLASH_ERROR;
#ifdef DEBUG_DF
               printf("DATA FLASH: File seek caused an error\n");     
#endif
            }
            else
            {
                /* Check for End of file */
                appdataflashData.state = APPDATAFLASH_CHECK_EOF;
#ifdef DEBUG_DF
               printf("DATA FLASH: Seeksuccess full\n");     
               printf("DATA FLASH: Now Checking EOF\n");     
#endif
            }
            break;
        }        
        
        case APPDATAFLASH_CHECK_EOF:
        {
            if(SYS_FS_FileEOF( appdataflashData.fileHandle ) == false )
            {
                /* Either, EOF is not reached or there was an error
                   In any case, for the application, its an error condition */
                appdataflashData.state = APPDATAFLASH_ERROR;
#ifdef DEBUG_DF
               printf("DATA FLASH: EOF Not reached, Error\n");     
#endif
            }
            else
            {
                appdataflashData.state = APPDATAFLASH_DO_ANOTHER_FILE_SEEK;
#ifdef DEBUG_DF
               printf("DATA FLASH: EOF Found\n");     
               printf("DATA FLASH: Now Doing Another File Seek\n");     
#endif
            }
            break;
        }        
        
        case APPDATAFLASH_DO_ANOTHER_FILE_SEEK:
        {
            /* Move file pointer to begining of file */
            if(SYS_FS_FileSeek( appdataflashData.fileHandle, 0, SYS_FS_SEEK_SET ) == -1)
            {
                /* File seek caused an error */
                appdataflashData.state = APPDATAFLASH_ERROR;
#ifdef DEBUG_DF
               printf("DATA FLASH: Another File Seek Error\n");     
#endif
            }
            else
            {
                /* Check for original file content */
                appdataflashData.state = APPDATAFLASH_READ_FILE_CONTENT;
#ifdef DEBUG_DF
               printf("DATA FLASH: Another File Seek success\n");     
               printf("DATA FLASH: Now Reading File Content\n");     
#endif
            }
            break;
        }        
        
        case APPDATAFLASH_READ_FILE_CONTENT:
        {
            if(SYS_FS_FileRead(appdataflashData.fileHandle, (void *)appdataflashData.readBuffer, appdataflashData.fileSize) == -1)
            {
                /* There was an error while reading the file. Close the file
                 * and error out. */
                SYS_FS_FileClose(appdataflashData.fileHandle);
                appdataflashData.state = APPDATAFLASH_ERROR;
#ifdef DEBUG_DF
               printf("DATA FLASH: Reading Error\n");     
               printf("DATA FLASH: Closing the File\n");     
#endif
            }
            else
            {
                if ((appdataflashData.fileSize != BUFFER_SIZE) || (memcmp(appdataflashData.readBuffer, appdataflashData.writeBuffer, BUFFER_SIZE) != 0))
                {
                    /* The written and the read data dont match. */
                    appdataflashData.state = APPDATAFLASH_ERROR;
#ifdef DEBUG_DF
               printf("DATA FLASH: Reading File Content Does not match, Error\n");     
#endif
                }
                else
                {
                    /* The test was successful. */
#ifdef DEBUG_DF
               printf("DATA FLASH: Reading and Writing Sucsess\n");     
               printf("DATA FLASH: Closing the File\n");     
#endif
                    appdataflashData.state = APPDATAFLASH_CLOSE_FILE;
                }
            }
            break;
        }        
        
        case APPDATAFLASH_CLOSE_FILE:
        {
            /* Close the file */
            if (SYS_FS_FileClose(appdataflashData.fileHandle) != 0)
            {
                appdataflashData.state = APPDATAFLASH_ERROR;
#ifdef DEBUG_DF
               printf("DATA FLASH: Error While Closing\n");     
#endif
            }
            else
            {
                appdataflashData.state = APPDATAFLASH_UNMOUNT_DISK;
#ifdef DEBUG_DF
               printf("DATA FLASH: Unmounting the Device\n");     
#endif
            }
            break;
        }

        case APPDATAFLASH_UNMOUNT_DISK:
        {
            /* Unmount the disk */
            if (SYS_FS_Unmount(APP_MOUNT_NAME) != 0)
            {
                appdataflashData.state = APPDATAFLASH_ERROR;
#ifdef DEBUG_DF
               printf("DATA FLASH: Error during unmount\n");     
#endif
            }
            else
            {
#ifdef DEBUG_DF
               printf("DATA FLASH: Unmounting Successful\n");     
               printf("DATA FLASH: Application is now in Ideal\n");     
#endif
                appdataflashData.state = APPDATAFLASH_IDLE;
            }
            break;
        }

        case APPDATAFLASH_IDLE:
        {
            /* The application comes here when the demo has completed
             * successfully.  */
            

            break;
        }        
        
        case APPDATAFLASH_ERROR:
        {
#ifdef DEBUG_DF
               printf("DATA FLASH: ERROR\n");     
               printf("DATA FLASH: APPLICATION IN IDEAL\n");     
#endif
                appdataflashData.state = APPDATAFLASH_IDLE;
            
            /* The application comes here when the demo has failed.*/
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
