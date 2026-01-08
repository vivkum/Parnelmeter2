/*******************************************************************************
  MPLAB Harmony Application Source File

  Company:
    Microchip Technology Inc.

  File Name:
    appcom485.c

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

#include "definitions.h"
#include "appcom485.h"
#include <stdio.h>
#include <string.h>
#include "peripheral/port/plib_port.h"
#include "at90e_xx/at90e_xx.h"

#define MS_500_WAIT 50
#define MS_200_WAIT 20
#define MS_100_WAIT 10
// *****************************************************************************
// *****************************************************************************
// Section: Global Data Definitions
// *****************************************************************************
// *****************************************************************************
const char* cmd_data[]= {
        "RREG",
        "RV", 
        "RI", 
        "RPV", 
        "RPW", 
        "CVAS",
        "CIAS",
        "AFEINIT"
        
    };
// Calculate the number of commands in the array
const int NUM_COMMANDS = 9;
// *****************************************************************************
/* Application Data

  Summary:
    Holds application data

  Description:
    This structure holds the application's data.

  Remarks:
    This structure should be initialized by the APPCOM485_Initialize function.

    Application strings and buffers are be defined outside this structure.
*/

APPCOM485_DATA appcom485Data;

// *****************************************************************************
// *****************************************************************************
// Section: Application Callback Functions
// *****************************************************************************
// *****************************************************************************

/* TODO:  Add any necessary callback functions.
*/

uint32_t chekc1sec;
void SysTime_RS485_Handler(uintptr_t context)
{
    APPCOM485_rx_overflow_fun();
    
    if(chekc1sec>0)
    {
        chekc1sec--;
    }
    
}



void usart_RS485_TX_callback(uintptr_t context )
{
    appcom485Data.com.txdone=1;
    

}

void usart_RS485_RX_callback(uintptr_t context)
{
    switch(appcom485Data.com.rxstatus)
    {
        case RX_IDEAL:
        {}break;
        case RX_BYTE1_REC:
        {
            SERCOM1_USART_Read(&appcom485Data.com.rx_buff[1],63);
            appcom485Data.com.rxstatus = RX_WAIT;
            appcom485Data.com.rx_overflow = MS_200_WAIT;
        
        }break;
        case RX_COMPLETE:
        {}break;
        case RX_WAIT:
        {
            appcom485Data.com.rx_overflow=0;
            appcom485Data.com.rxbufflen = 64;
            appcom485Data.com.rxstatus = RX_COMPLETE;
        
        }break;
        default: break;
    }
}




// *****************************************************************************
// *****************************************************************************
// Section: Application Local Functions
// *****************************************************************************
// *****************************************************************************


/* TODO:  Add any necessary local functions.
*/

void APPCOM485_send_data(void)
{
    RS485_DE_Set();
    SYSTICK_DelayMs(1);
    appcom485Data.com.txdone=0;
    SERCOM1_USART_Write(appcom485Data.com.tx_buff,appcom485Data.com.txbufflen);
    while(appcom485Data.com.txdone==0);
    SYSTICK_DelayMs(2);
    RS485_DE_Clear();
}
//print ascii msg
void APPCOM485_print_data(char *msg)
{
    appcom485Data.com.txbufflen = sprintf((char *)appcom485Data.com.tx_buff,"%s",msg);
    APPCOM485_send_data();

}

void APPCOM485_receive_data_start(void)
{
    SERCOM1_USART_Read(appcom485Data.com.rx_buff,1);
}

void APPCOMRS485_rxflush(void)
{
    for(uint8_t i=0;i<64;i++)
    {
        appcom485Data.com.rx_buff[i]= 0;
    }

}

void APPCOM485_rx_task(void)
{
    switch(appcom485Data.com.rxstatus)
    {
        case RX_IDEAL:
        {
           
            APPCOM485_receive_data_start();
            appcom485Data.com.rxstatus = RX_BYTE1_REC;
        }break;
        case RX_BYTE1_REC:
        {}break;
        case RX_COMPLETE:
        {
            // Data is now ready for the Modbus task to process.
            // Do nothing in this task.
        }break;
        case RX_WAIT:
        {}break;
        default: break;
    }

}

void APPCOM485_rx_overflow_fun(void)
{
    if(appcom485Data.com.rx_overflow>0)
    {
        appcom485Data.com.rx_overflow--;
        if((appcom485Data.com.rx_overflow==0) &&(appcom485Data.com.rxstatus == RX_WAIT) )
        {
            appcom485Data.com.rxbufflen = SERCOM1_USART_ReadCountGet()+1;
            appcom485Data.com.rxstatus = RX_COMPLETE;
            SERCOM1_USART_ReadAbort();
        }
    }
}
// *****************************************************************************
// *****************************************************************************
// Section: Application Initialization and State Machine Functions
// *****************************************************************************
// *****************************************************************************

/*******************************************************************************
  Function:
    void APPCOM485_Initialize ( void )

  Remarks:
    See prototype in appcom485.h.
 */

void APPCOM485_Initialize ( void )
{
    /* Place the App state machine in its initial state. */
    appcom485Data.state = APPCOM485_STATE_INIT;

    SERCOM1_USART_WriteCallbackRegister(usart_RS485_TX_callback,0);
    SERCOM1_USART_ReadCallbackRegister(usart_RS485_RX_callback,0);   
    
    appcom485Data.RS485TimerHandle = SYS_TIME_CallbackRegisterMS ( SysTime_RS485_Handler, (uintptr_t)0,10,SYS_TIME_PERIODIC);
    if (appcom485Data.RS485TimerHandle == SYS_TIME_HANDLE_INVALID)
      {
        printf("RS485 Sys time Handle not created\n");
      }
    SYS_TIME_TimerStart(appcom485Data.RS485TimerHandle);
    appcom485Data.com.rxstatus = RX_IDEAL;
    appcom485Data.com.txdone = 1;
    RS485_DE_Clear();
    /* TODO: Initialize your application's state machine and other
     * parameters.
     */
}

CMDtype APPCOM485_parse_data(const char* cmd_to_find)
{
    for (int i = 0; i < NUM_COMMANDS; i++) {
        // Compare the input string with the current command in the list
        if (strstr(cmd_to_find, cmd_data[i]) != NULL) {
            return i; // Return the index if a match is found
        }
    }
    return NUM_COMMANDS; // Return -1 if the command is not found
    
}

void APPCOM485_execmd(CMDtype command_t)
{
    printf("CMD:%s,SEQ=%d",appcom485Data.com.rx_buff,(uint8_t)command_t);
    switch (command_t)
    {
        case READreg:
        {
            APPCOM485_print_data("CMD= READ REGISTER\n");
            APPMETER_read_registers();
        }break;
        case READvolt:
        {
            APPCOM485_print_data("CMD= READ VOLTAGE\n");
            APPMETER_read_RMS();
        }break;
        case READcur:
        {
            APPCOM485_print_data("CMD= READ CURRENT\n");
        
        }break;
        case READpwrva:
        {
            APPCOM485_print_data("CMD= READ VA\n");
        
        }break;
        case READpwrw:
        {
            APPCOM485_print_data("CMD= READ W\n");
        
        }break;

        case CalVA:
        {
             APPCOM485_print_data("CMD= CALIBRATION V\n");
            calibrate_PhaseAVrms(229.000);


        }break;

        case CalIA:
        {
             APPCOM485_print_data("CMD= CALIBRATION I\n");
             calibrate_PhaseAIrms(1.000);

        }break;

        case InitAfe:
        {

            APPCOM485_print_data("CMD= INIT AFE\n");
            Configure_AFE_Int();            
        
        }break;
        default:
        {
            
            APPCOM485_print_data("invalid Command from RS485\n");
        }
            break;
    }

}
/******************************************************************************
  Function:
    void APPCOM485_Tasks ( void )

  Remarks:
    See prototype in appcom485.h.
 */

void APPCOM485_Tasks ( void )
{

    /* Check the application's current state. */
    switch ( appcom485Data.state )
    {
        /* Application's initial state. */
        case APPCOM485_STATE_INIT:
        {
            bool appInitialized = true;


            if (appInitialized)
            {
                APPCOM485_print_data("This is RS485\n");
                appcom485Data.state = APPCOM485_STATE_SERVICE_TASKS;
                chekc1sec=100;
            }
            break;
        }

        case APPCOM485_STATE_SERVICE_TASKS:
        {
            APPCOM485_rx_task();
//            if(chekc1sec==0)
//            {
//                APPCOM485_print_data("This is RS485\n");
//                chekc1sec = 100;
//            }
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