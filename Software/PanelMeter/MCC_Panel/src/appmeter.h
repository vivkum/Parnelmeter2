/*******************************************************************************
  MPLAB Harmony Application Header File

  Company:
    Microchip Technology Inc.

  File Name:
    appmeter.h

  Summary:
    This header file provides prototypes and definitions for the application.

  Description:
    This header file provides function prototypes and data type definitions for
    the application.  Some of these are required by the system (such as the
    "APPMETER_Initialize" and "APPMETER_Tasks" prototypes) and some of them are only used
    internally by the application (such as the "APPMETER_STATES" definition).  Both
    are defined here for convenience.
*******************************************************************************/

#ifndef _APPMETER_H
#define _APPMETER_H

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
    /* Application's state machine's initial state. */
    APPMETER_STATE_INIT=0,
    APPMETER_STATE_INITMETERING,
    APPMETER_STATE_LOADCAL,
    APPMETER_STATE_SERVICE_TASKS
            
    /* TODO: Define states used by the application state machine. */

} APPMETER_STATES;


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
    uint16_t energy_time_cntr;
    uint8_t energy_time_to_read;
    uint32_t energy_phaseA;

    // --- DG Energy Accumulators (Raw LSBs) ---
    uint32_t dg_active_imp;
    uint32_t dg_active_exp; // Optional if DG is only source
    uint32_t dg_apparent;
    uint32_t dg_reactive_ind; // Lag
    uint32_t dg_reactive_cap; // Lead

 }ATMenergy;

typedef struct
{
    /* The application's current state */
    APPMETER_STATES state;
    ATMenergy energy;
    


    /* TODO: Define any additional data used by the application. */

} APPMETER_DATA;

// *****************************************************************************
// External Data Declaration (FIX FOR BUILD ERROR)
// *****************************************************************************
extern APPMETER_DATA appmeterData;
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
    void APPMETER_Initialize ( void )

  Summary:
     MPLAB Harmony application initialization routine.

  Description:
    This function initializes the Harmony application.  It places the
    application in its initial state and prepares it to run so that its
    APPMETER_Tasks function can be called.

  Precondition:
    All other system initialization routines should be called before calling
    this routine (in "SYS_Initialize").

  Parameters:
    None.

  Returns:
    None.

  Example:
    <code>
    APPMETER_Initialize();
    </code>

  Remarks:
    This routine must be called from the SYS_Initialize function.
*/

void APPMETER_Initialize ( void );


/*******************************************************************************
  Function:
    void APPMETER_Tasks ( void )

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
    APPMETER_Tasks();
    </code>

  Remarks:
    This routine must be called from SYS_Tasks() routine.
 */

#define NOMINAL_CURRENT_AMPS (30.0f) //  30 Amp nominal current

void APPMETER_Tasks( void );
void APPMETER_read_registers(void);
void APPMETER_read_RMS(void);

uint32_t calibrate_PhaseAVrms(float ref_voltage);
uint32_t calibrate_PhaseAIrms(float ref_current);
uint32_t calibrate_PhaseBVrms(float ref_voltage);
uint32_t calibrate_PhaseBIrms(float ref_current);
uint32_t calibrate_PhaseCVrms(float ref_voltage);
uint32_t calibrate_PhaseCIrms(float ref_current);
uint32_t Calculate_Energywh(void);

void APPMETER_Energy_timer();
void APPMETER_Energy_timer_set(uint32_t energy_time);
void APPMETER_Reset_Energy(void);
void APPMETER_Energy_acc(uint32_t ReadEnergy);
void APPMETER_ReadEnergy(void);

//DOM-IGNORE-BEGIN
#ifdef __cplusplus
}
#endif
//DOM-IGNORE-END

#endif /* _APPMETER_H */

/*******************************************************************************
 End of File
 */

