/***************************************************************************
 *                                                                         *
 *  (c) 2008-2021 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesCoolingElementDriver.c
 *          Title:  SES low level (platform level) COOLING element
 *                  implementation.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 11, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  07/02/21  ASV   DCSG00992770: update SES_PWM_ID and SES_TACH_ID for Atlas2
 *  07/03/19  HS    PEXSW-1305: Disable "disable" bit support for Cooling
 *                  element as per SES spec.
 *  11/18/16  JM    SCGCQ01204610: Port Tachometer and PWM code to SES cooling
 *                  element code.
 *  07/07/16  KAM   SCGCQ01044003: Commented out Tach/PWM routines until
 *                  they are rewritten for Atlas (globals removed).
 *  11/20/15  BP    SCGCQ00954322: Updated UNKNOWN to SES_UNKNOWN.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the low level functions for the COOLING element
 *  objects on the expander evaluation board.
 *-------------------------------------------------------------------------
 */
/*ADT device drivers api are used*/
#include "adt7476A.h"
/*We need to know the SES framework manufacturing page format*/
#include "sesManufacturingPage.h"
/*
* We need to know the format of monitoring control data
*and communication protocol info
*/
#include "sesConfigPageStructs.h"

/* The  evaluation  board  can be configured to control and monitor the fan by
 * either  the ADT environmental monitor chip or the internal expander PWM and
 * tachometer interfaces. This define allows you to build this code for either
 * interface.
 *
 * 0 : Control by expander PWM and TACH
 * 1 : Control by ADT environmental monitor chip
 */
#define SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP (0)

/*
* Data structure for context data for cooling element object.
*/
typedef struct _COOLING_CONTEXT_INFO
{
    /*
    * Cooling element 'turned on flag'.
    */
    BOOL FanIsTurnedOn;
    /*
    * Pointer to monitoring and control data for the element type.
    */
    SES_CONTROL_MONITORING_COOLING MonControlData;
    /*
    * Pointer to the info needed to communicate with ISTWI peripheral.
    */
    SES_COMMUNICATION_PROTOCOL_ISTWI_INFO ISTWICommInfo;
}COOLING_CONTEXT_INFO,*PTR_COOLING_CONTEXT_INFO;


/*
* Flag to check ADT initialization completion.
* This flag is shared by the COOLING and TEMPERTURE SENSOR drivers.
*/
BOOL IsADTInitialized = FALSE;

#if( SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP == 0 )

/* Use PWM-1 for fan control */
#define SES_PWM_ID   (HALI_PWM_ID_1)

/* Set PWM frequency to 30 KHz which is the typical operating frequency for PWM fans */
#define SES_PWM_RATE (30)

/* Use TACH-A for fan RPM reading */
#define SES_TACH_ID  (HALI_TACH_ID_A)


/* Converts SES cooling element speed code to corresponding PWM pulse width */
#define SES_PWM_SPEED_CODE_TO_PULSE_WIDTH( SpeedCode )      \
(( SpeedCode == ADT_FAN_SPEED_ZERO )           ? 0  :       \
 ( SpeedCode == ADT_FAN_SPEED_LOWEST )         ? 15 :       \
 ( SpeedCode == ADT_FAN_SPEED_SECOND_LOWEST )  ? 30 :       \
 ( SpeedCode == ADT_FAN_SPEED_THIRD_LOWEST )   ? 44 :       \
 ( SpeedCode == ADT_FAN_SPEED_INTERIM )        ? 58 :       \
 ( SpeedCode == ADT_FAN_SPEED_THIRD_HIGHEST )  ? 72 :       \
 ( SpeedCode == ADT_FAN_SPEED_SECOND_HIGHEST ) ? 86 : 100)


/* Current fan speed */
ADT_FAN_SPEED_LEVEL sSesPwmFanSpeed;

#endif /* SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP */


/**
 * @Name:   sesCoolingElementMakeContextInfoForElement()
 *
 * @Description: The function is called by the SES framework
 *             during startup. The programmer is expected to
 *             create a context data for the element object for
 *             which the function is being called and populate
 *             the 'PPtrControlUpdateParam' variable. This
 *             context data is passed for all the other
 *             control,status update, etc function invocation on
 *             this element object.
 *
 * @param PtrData - Manufacturing data for this element object.
 * @param PPtrControlUpdateParam - Pointer to void pointer which
 *                               has to be populated with the
 *                               context data pointer.
 *
 * @return TRUE - Function successfull.
 * @return FALSE - Function failed, memory allocation failed.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
BOOL sesCoolingElementMakeContextInfoForElement(PU8 PtrData,
                                                void **PPtrControlUpdateParam)
{
    /*
    * Create the context info from manufacturing page and populate the pointer.
    */
    PTR_SES_MANUF_COOLING_ELEMENT_OBJECT_DESC_FORMAT ptrCoolCnfg =
        (PTR_SES_MANUF_COOLING_ELEMENT_OBJECT_DESC_FORMAT)PtrData;

    /*
    * Allocate memory for the context.
    */
    PTR_COOLING_CONTEXT_INFO ptrCoolCntxt =
        (PTR_COOLING_CONTEXT_INFO)calloc(1,
            sizeof(COOLING_CONTEXT_INFO));
    if(ptrCoolCntxt == NULL)
    {
        return FALSE;
    }


    /*
    * Get the monitoring and control data for the element object.
    */
    memcpy( &( ptrCoolCntxt->MonControlData ),
            ( PtrData + sizeof( SES_MANUF_COOLING_ELEMENT_OBJECT_DESC_FORMAT )
              + ptrCoolCnfg->TxtLength + SES_MON_CNTRL_INFO_SZ_NUM_BYTES ),
            sizeof( SES_CONTROL_MONITORING_COOLING ) );

    /*
    * Get the ISTWI peripheral communication info.
    */
    memcpy( &( ptrCoolCntxt->ISTWICommInfo ),
            ( PtrData + sizeof( SES_MANUF_COOLING_ELEMENT_OBJECT_DESC_FORMAT )
              + ptrCoolCnfg->TxtLength + SES_MON_CNTRL_INFO_SZ_NUM_BYTES
              + sizeof( SES_CONTROL_MONITORING_COOLING )
              + SES_COMM_PROTO_INFO_SZ_NUM_BYTES ),
            sizeof( SES_COMMUNICATION_PROTOCOL_ISTWI_INFO ) );

    /*
    * Store the context info, this will be passed each time the
    * framework invokes a function on the element object.
    */
    *PPtrControlUpdateParam = ptrCoolCntxt;

    return TRUE;
}

/**
 * @Name:   sesCoolingElementInitialize()
 *
 * @Description: The function is called by the SES framework
 *             during startup. The programmer can do all the low
 *             level initialization (related or unrelated to
 *             SES) for the element object .
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval void.
 *
 *****************************************************************************/
void sesCoolingElementInitialize(void *PtrCntxtInfo)
{
    PTR_COOLING_CONTEXT_INFO ptrCoolCntxt =
        (PTR_COOLING_CONTEXT_INFO)PtrCntxtInfo;

#if( SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP == 1 )

    ADT_STATUS adtStatus;

    /*
    * Initialize ADT.
    */
    if(IsADTInitialized == FALSE)
    {
        adtStatus = adt7476AInit(ptrCoolCntxt->ISTWICommInfo.Channel,
                     ptrCoolCntxt->ISTWICommInfo.Address);
        if(adtStatus == ADT_SUCCESS)
        {
            IsADTInitialized = TRUE;
        }
    }

    if( IsADTInitialized )
    {
        /* start the cooling fan with highest speed */

        if( adt7476ASetFanSpeed( ptrCoolCntxt->ISTWICommInfo.Channel,
                                 ptrCoolCntxt->ISTWICommInfo.Address,
                                 (ADT_FAN_CONTROLLER_ID)ptrCoolCntxt->
                                     ISTWICommInfo.FunctionId,
                                 ADT_FAN_SPEED_HIGHEST )
            != ADT_SUCCESS )
        {
            SES_LOG_ENTRY_MSG sesLogMsg;
            SES_LOG_ENTRY sesLog;

            strcpy( (char *)(sesLogMsg.String),
                    "Unable to start cooling element" );

            if( sesLogCreateEntry( &sesLog, HALI_LOG_CLASS_WARNING,
                                   SES_LOG_CATEGORY_MSG, &sesLogMsg ) )
            {
                haliLogAddEntry( &sesLog );
            }
        }
    }

#else /* SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP == 0 */

    /* Control fan using expander PWM */
    /* Set the PWM fan operating frequency */
    haliPwmSetPulseRate( SES_PWM_ID, SES_PWM_RATE );

    /* Start fan with highest speed */
    sSesPwmFanSpeed = ADT_FAN_SPEED_HIGHEST;
    haliPwmSetDutyCycle( SES_PWM_ID, SES_PWM_SPEED_CODE_TO_PULSE_WIDTH( sSesPwmFanSpeed ) );

    /* Set tachometer to count pulses per second */
    haliTachSetRate( HALI_TACH_RATE_RAW );
    haliTachSetEnvPulsePerRot( 1 );
#endif /* SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP */

    /**
     *  Setting  the fan ON flag to TRUE. If the fan speed
     *  could not be set, we will have a log entry for the
     *  same.
     */
    ptrCoolCntxt->FanIsTurnedOn = TRUE;
}

/**
 * @Name:   sesCoolingEnableElement()
 *
 * @Description: The function is called by the SES framework
 *             every time the disable bit is set as 0 in the
 *             element objects control data and select bit is
 *             also set to 1.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesCoolingEnableElement(void *PtrCntxtInfo)
{
    return TRUE;
}

/**
 * @Name:   sesCoolingDisableElement()
 *
 * @Description: The function is called by the SES framework
 *             every time the disable bit is set as 1 in the
 *             element objects control data and select bit is
 *             also set to 1.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesCoolingDisableElement(void *PtrCntxtInfo)
{
    return FALSE;
}

/**
 * @Name:   sesCoolingDoNotIdentifyElement()
 *
 * @Description: The function is called by the SES framework to
 *             stop the element object from being identifiable.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesCoolingDoNotIdentifyElement(void *PtrCntxtInfo)
{
    return TRUE;
}

/**
 * @Name:   sesCoolingElementCheckForFailure()
 *
 * @Description: The function is called by the SES framework to
 *             check for failure of the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Failure was sensed.
 * @retval FALSE - Failure was not sensed.
 *
 *****************************************************************************/
BOOL sesCoolingElementCheckForFailure(void *PtrCntxtInfo)
{
    return FALSE;
}

/**
 * @Name:   sesCoolingElementCheckSwapping()
 *
 * @Description: The function is called by the SES framework to
 *             check if the element object has been swapped.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Swapping occured.
 * @retval FALSE - Swapping did not occur.
 *
 *****************************************************************************/
BOOL sesCoolingElementCheckSwapping(void *PtrCntxtInfo)
{
    return FALSE;
}

/**
 * @Name:   sesCoolingElementCritConditionExists()
 *
 * @Description: The function is called by the SES framework to
 *             check if a critical condition exists in the
 *             element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Critical condition exists.
 * @retval FALSE - Critical condition does not exists.
 *
 *****************************************************************************/
BOOL sesCoolingElementCritConditionExists(void *PtrCntxtInfo)
{
    return FALSE;
}

/**
 * @Name:   sesCoolingElementNonCritConditionExists()
 *
 * @Description: The function is called by the SES framework to
 *             check if a non-critical condition exists in the
 *             element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Non-Critical condition exists.
 * @retval FALSE - Non-Critical condition does not exists.
 *
 *****************************************************************************/
BOOL sesCoolingElementNonCritConditionExists(void *PtrCntxtInfo)
{
    return FALSE;
}

/**
 * @Name:   sesCoolingElementUnRecovConditionExists()
 *
 * @Description: The function is called by the SES framework to
 *             check if a unrecoverable condition exists in the
 *             element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Unrecoverable condition exists.
 * @retval FALSE - Unrecoverable condition does not exists.
 *
 *****************************************************************************/
BOOL sesCoolingElementUnRecovConditionExists(void *PtrCntxtInfo)
{
    return FALSE;
}

/**
 * @Name:   sesCoolingElementChkElementInstalled()
 *
 * @Description: The function is called by the SES framework to
 *             check if aelement object is installed.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Element object is installed.
 * @retval FALSE - Element object is not installed.
 *
 *****************************************************************************/
BOOL sesCoolingElementChkElementInstalled(void *PtrCntxtInfo)
{
    return TRUE;
}

/**
 * @Name:   sesCoolingElementAvailable()
 *
 * @Description: The function is called by the SES framework to
 *             check if element object is available.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Element object is available.
 * @retval FALSE - Element object is not available.
 *
 *****************************************************************************/
BOOL sesCoolingElementAvailable(void *PtrCntxtInfo)
{
    return TRUE;
}

/**
 * @Name:   sesCoolingElementGetFailureCode()
 *
 * @Description: The function is called by the SES framework to
 *             get the failure code.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @return Type U8 failure code.
 *
 *****************************************************************************/
U8 sesCoolingElementGetFailureCode(void *PtrCntxtInfo)
{
    return SES_UNKNOWN;
}

/**
 * @Name:   sesCoolingElementIsFailureSensed()
 *
 * @Description: The function is called by the SES framework to
 *             check for failure of the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Failure was sensed.
 *          FALSE - Failure was not sensed.
 *
 *****************************************************************************/
BOOL sesCoolingElementIsFailureSensed(void *PtrCntxtInfo)
{
    return FALSE;
}

/**
 * @Name:   sesCoolingElementIsHotSwapAble()
 *
 * @Description: The function is called by the SES framework to
 *             check if the element object is hot swappable.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Hot swappable.
 * @retval FALSE - Not Hot swappable.
 *
 *****************************************************************************/
BOOL sesCoolingElementIsHotSwapAble(void *PtrCntxtInfo)
{
    return FALSE;
}

/**
 * @Name:   sesCoolingElementIsIdentified()
 *
 * @Description: The function is called by the SES framework to
 *             check if element object is being identified.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Element object is being identified.
 * @retval FALSE - Element object is not being identified.
 *
 *****************************************************************************/
BOOL sesCoolingElementIsIdentified(void *PtrCntxtInfo)
{
     return FALSE;
}

/**
 * @Name:   sesCoolingElementIsTurnedOn()
 *
 * @Description: The function is called by the SES framework to
 *             check if element object is turned on.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Element object is turned on.
 * @retval FALSE - Element object is not turned on.
 *
 *****************************************************************************/
BOOL sesCoolingElementIsTurnedOn(void *PtrCntxtInfo)
{
    PTR_COOLING_CONTEXT_INFO ptrCoolCntxt =
        (PTR_COOLING_CONTEXT_INFO)PtrCntxtInfo;

     return ptrCoolCntxt->FanIsTurnedOn;
}

/**
 * @Name:   sesCoolingGetSpeedCode()
 *
 * @Description: The function is called by the SES framework to
 *             get the speed code of the Cooling element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @return U8 Speed code.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
U8 sesCoolingGetSpeedCode(void *PtrCntxtInfo)
{
#if( SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP == 1 )

    ADT_FAN_SPEED_LEVEL speedLevel = ADT_FAN_SPEED_ZERO;
    PTR_COOLING_CONTEXT_INFO ptrCoolCntxt =
        (PTR_COOLING_CONTEXT_INFO)PtrCntxtInfo;

    if(IsADTInitialized == TRUE)
    {
        speedLevel = adt7476AGetFanSpeed (ptrCoolCntxt->ISTWICommInfo.Channel,
                             ptrCoolCntxt->ISTWICommInfo.Address,
                             (ADT_FAN_CONTROLLER_ID)ptrCoolCntxt->ISTWICommInfo.FunctionId);
    }

    return (U8)speedLevel;

#else /* SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP == 0 */

    return( sSesPwmFanSpeed );

#endif /* SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP */
}

/**
 * @Name:   sesCoolingGetSpeedRPM()
 *
 * @Description: The function is called by the SES framework to
 *             get the speed of the Cooling element objec in
 *             RPM.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @return U16 Speed in RPM.
 *
 *****************************************************************************/
U16 sesCoolingGetSpeedRPM(void *PtrCntxtInfo)
{
    U32 speedRPM = 0;

#if( SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP == 1 )

    PTR_COOLING_CONTEXT_INFO ptrCoolCntxt =
        (PTR_COOLING_CONTEXT_INFO)PtrCntxtInfo;

    if(IsADTInitialized == TRUE)
    {
        adt7476AGetFanSpeedRpm (ptrCoolCntxt->ISTWICommInfo.Channel,
                                ptrCoolCntxt->ISTWICommInfo.Address,
                                (ADT_FAN_CONTROLLER_ID)ptrCoolCntxt->ISTWICommInfo.FunctionId,
                                &speedRPM);
    }

#else /* SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP == 0 */

    speedRPM = haliTachGetRpm( SES_TACH_ID );

#endif /* SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP */

    return ((U16)speedRPM);
}


/**
 * @Name:   sesCoolingIdentifyElement()
 *
 * @Description: The function is called by the SES framework to
 *             make the element object identifiable.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesCoolingIdentifyElement(void *PtrCntxtInfo)
{
    return TRUE;
}

/**
 * @Name:   sesCoolingSetSpeed()
 *
 * @Description: The function is called by the SES framework to
 *             set the Cooling element speed.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 * @param Speed - Fan speed level to set (see ADT_FAN_SPEED_LEVEL).
 *
 * @retval void.
 *
 *****************************************************************************/
void sesCoolingSetSpeed(void *PtrCntxtInfo, U8 Speed)
{
#if( SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP == 1 )

    PTR_COOLING_CONTEXT_INFO ptrCoolCntxt =
        (PTR_COOLING_CONTEXT_INFO)PtrCntxtInfo;

    if(IsADTInitialized == TRUE)
    {
        adt7476ASetFanSpeed (ptrCoolCntxt->ISTWICommInfo.Channel,
                             ptrCoolCntxt->ISTWICommInfo.Address,
                             (ADT_FAN_CONTROLLER_ID)ptrCoolCntxt->ISTWICommInfo.FunctionId,
                             (ADT_FAN_SPEED_LEVEL)Speed
                            );
    }

#else /* SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP == 0 */

    /* Map received SES cooling element speed code to driver speed code.
     *
     * SES  defined speed codes for cooling element range from 1 to 7. Speed
     * code  0 indicates leaving the cooling element at current speed. Speed
     * codes  defined  by this driver for fan control range from 1 to 8. The
     * mapping between SES speed codes and driver speed codes is as follows:
     *
     * +-----+--------+---------------------------------------------+
     * | SES | Driver |                   Comments                  |
     * +-----+--------+---------------------------------------------+
     * | 0   |  NA    | Do not change fan speed                     |
     * | NA  |  1     | Stop fan (used for SES cooling OFF request) |
     * | 1-7 |  2-8   | Set fan speed at respective level           |
     * +-----+--------+---------------------------------------------+
     *
     * NOTE:     SES speed code 0 is not passed to low-level driver as it is
     * meant to leave cooling element at current speed.
     */
    Speed++;

    if( Speed <= ADT_FAN_SPEED_HIGHEST )
    {
        sSesPwmFanSpeed = (ADT_FAN_SPEED_LEVEL)Speed;
        haliPwmSetDutyCycle( SES_PWM_ID, SES_PWM_SPEED_CODE_TO_PULSE_WIDTH( sSesPwmFanSpeed ) );
    }

#endif /* SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP */
}

/**
 * @Name:   sesCoolingTurnOff()
 *
 * @Description: The function is called by the SES framework to
 *             turn off the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesCoolingTurnOff(void *PtrCntxtInfo)
{
    PTR_COOLING_CONTEXT_INFO ptrCoolCntxt =
        (PTR_COOLING_CONTEXT_INFO)PtrCntxtInfo;

#if( SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP == 1 )

    /*
    * Invokde ADT api to set the fan speed to zero.
    */
    if(IsADTInitialized == TRUE)
    {
        adt7476ASetFanSpeed (ptrCoolCntxt->ISTWICommInfo.Channel,
                             ptrCoolCntxt->ISTWICommInfo.Address,
                             (ADT_FAN_CONTROLLER_ID)ptrCoolCntxt->ISTWICommInfo.FunctionId,
                             ADT_FAN_SPEED_ZERO
                            );
    }

#else /* SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP == 0 */

    sSesPwmFanSpeed = ADT_FAN_SPEED_ZERO;
    haliPwmSetDutyCycle( SES_PWM_ID, SES_PWM_SPEED_CODE_TO_PULSE_WIDTH( sSesPwmFanSpeed ) );

#endif /* SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP */

    ptrCoolCntxt->FanIsTurnedOn = FALSE;

    return TRUE;
}

/**
 * @Name:   sesCoolingTurnOffFailureIndication()
 *
 * @Description: The function is called by the SES framework to
 *             turn off the failure indication of element
 *             object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesCoolingTurnOffFailureIndication(void *PtrCntxtInfo)
{
    return TRUE;
}

/**
 * @Name:   sesCoolingTurnOn()
 *
 * @Description: The function is called by the SES framework to
 *             turn on the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesCoolingTurnOn(void *PtrCntxtInfo)
{
    PTR_COOLING_CONTEXT_INFO ptrCoolCntxt =
        (PTR_COOLING_CONTEXT_INFO)PtrCntxtInfo;

#if( SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP == 1 )

    /*
    * Invokde ADT api to set the fan speed to full.
    */
    if(IsADTInitialized == TRUE)
    {
        adt7476ASetFanSpeed (ptrCoolCntxt->ISTWICommInfo.Channel,
                             ptrCoolCntxt->ISTWICommInfo.Address,
                             (ADT_FAN_CONTROLLER_ID)ptrCoolCntxt->ISTWICommInfo.FunctionId,
                             ADT_FAN_SPEED_HIGHEST
                            );
    }

#else /* SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP == 0 */

    sSesPwmFanSpeed = ADT_FAN_SPEED_HIGHEST;
    haliPwmSetDutyCycle( SES_PWM_ID, SES_PWM_SPEED_CODE_TO_PULSE_WIDTH( sSesPwmFanSpeed ) );

#endif /* SES_COOLING_ELEMENT_CONTROL_BY_ADT_CHIP */

    ptrCoolCntxt->FanIsTurnedOn = TRUE;

    return TRUE;
}

/**
 * @Name:   sesCoolingTurnOnFailureIndication()
 *
 * @Description: The function is called by the SES framework to
 *             turn on the failure indication of element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesCoolingTurnOnFailureIndication(void *PtrCntxtInfo)
{
    return TRUE;
}

