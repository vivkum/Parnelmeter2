/* ************************************************************************** */
/** Descriptive File Name

  @Company
    Company Name

  @File Name
    filename.h

  @Summary
    Brief description of the file.

  @Description
    Describe the purpose of this file.
 */
/* ************************************************************************** */

#ifndef _I2C_H    /* Guard against multiple inclusion */
#define _I2C_H


/* ************************************************************************** */
/* ************************************************************************** */
/* Section: Included Files                                                    */
/* ************************************************************************** */
/* ************************************************************************** */

/* This section lists the other files that are included in this file.
 */

/* TODO:  Include other files here if needed. */


/* Provide C++ Compatibility */
#ifdef __cplusplus
extern "C" {
#endif
    
typedef enum
{
    APP_STATE_DEVICE_STATUS_VERIFY,
    APP_STATE_DEVICE_WRITE,
    APP_STATE_DEVICE_WAIT_WRITE_COMPLETE,
    APP_STATE_DEVICE_CHECK_INTERNAL_WRITE_STATUS,
    APP_STATE_DEVICE_READ,
    APP_STATE_DEVICE_WAIT_READ_COMPLETE,
    APP_STATE_VERIFY,
    APP_STATE_IDLE,
    APP_STATE_XFER_SUCCESSFUL,
    APP_STATE_XFER_ERROR

} APP_I2C_STATES;

typedef enum
{
    APP_TRANSFER_STATUS_IN_PROGRESS,
    APP_TRANSFER_STATUS_SUCCESS,
    APP_TRANSFER_STATUS_ERROR,
    APP_TRANSFER_STATUS_IDLE,

} APP_I2C_TRANSFER_STATUS;



extern uint8_t I2Cdatalen;
extern volatile APP_I2C_TRANSFER_STATUS transferStatus;
extern uint8_t ackData;
extern volatile uint8_t i2c5timeout;
extern uint8_t I2CTxData[64];
extern uint8_t I2CRxData[64];



void i2c_init(void);
void i2c5_timeout(void);


    /* Provide C++ Compatibility */
#ifdef __cplusplus
}
#endif

#endif /* _EXAMPLE_FILE_NAME_H */

/* *****************************************************************************
 End of File
 */
