/* ************************************************************************** */
/** Descriptive File Name

  @Company
    Company Name

  @File Name
    filename.c

  @Summary
    Brief description of the file.

  @Description
    Describe the purpose of this file.
 */
/* ************************************************************************** */

/* ************************************************************************** */
/* ************************************************************************** */
/* Section: Included Files                                                    */
/* ************************************************************************** */
/* ************************************************************************** */


#include <stddef.h>                     // Defines NULL
#include <stdbool.h>                    // Defines true
#include <stdlib.h>                     // Defines EXIT_FAILURE
#include "definitions.h"                // SYS function prototypes

#include "I2C.h"





uint8_t I2CTxData[64];
uint8_t I2CRxData[64];

APP_I2C_STATES state = APP_STATE_DEVICE_STATUS_VERIFY;
uint8_t I2Cdatalen;
volatile APP_I2C_TRANSFER_STATUS transferStatus = APP_TRANSFER_STATUS_ERROR;
uint8_t ackData = 0;
volatile uint8_t i2c5timeout;


void APP_I2CCallback(uintptr_t context )
{
    APP_I2C_TRANSFER_STATUS* transferStatus = (APP_I2C_TRANSFER_STATUS*)context;

    if(SERCOM5_I2C_ErrorGet() == SERCOM_I2C_ERROR_NONE)
    {
        if (transferStatus)
        {
            *transferStatus = APP_TRANSFER_STATUS_SUCCESS;
        }
    }
    else
    {
        if (transferStatus)
        {
            *transferStatus = APP_TRANSFER_STATUS_ERROR;
        }
    }
}


void i2c_init(void)
{
/* Register the TWIHS Callback with transfer status as context */
SERCOM5_I2C_CallbackRegister( APP_I2CCallback, (uintptr_t)&transferStatus );

}


void i2c5_timeout(void)
{
    if(i2c5timeout>0)
    {
        i2c5timeout--;
    }

}

/* *****************************************************************************
 End of File
 */
