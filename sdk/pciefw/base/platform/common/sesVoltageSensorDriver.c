/***************************************************************************
 *                                                                         *
 *  (c) 2009-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesVoltageSensorDriver.c
 *          Title:  SES low level (platform level) VOLTAGE SENSOR element
 *                  implementation.
 *     Programmer:  Abhay Tayar
 *  Creation Date:  May 5, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  08/24/22  KD    DCSG01295790: Voltage sensor critical or warning condition over
 *                  or under function defines
 *  06/18/21  ASV   DCSG00976460: VTMON support to retrieve Voltage
 *  03/11/19  HS    PEXSW-975: Resolves Coverity 13967
 *  11/20/15  BP    SCGCQ00954322: Updated SES status constants with SES_
 *                  prefix.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the low level functions for the VOLTAGE SENSOR
 * element objects on the expander evaluation board.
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

#include "sesVoltageSensorLowLevelDriver.h"

/**
 * @Name:   sesVoltageSensorElementMakeContextInfoForElement()
 *
 * @Description: The function is called by the SES framework during startup.
 *               The programmer is expected to create a context data for the
 *               element object for which the function is being called and
 *               populate the 'PPtrControlUpdateParam' variable. This context
 *               data is passed for all the other control, status update, etc
 *               function invocation on this element object.
 *
 * @param PtrData - Manufacturing data for this element object.
 * @param PPtrControlUpdateParam - Pointer to void pointer which has to be
 *                                 populated with the context data pointer.
 *
 * @retval TRUE - Operation completed successfully.
 *         FALSE - Operation failed.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementMakeContextInfoForElement(
                                            PU8 PtrData,
                                            void **PPtrControlUpdateParam )
{
    PTR_SES_MANUF_VOLTAGE_SENSOR_ELEMENT_OBJECT_DESC_FORMAT
        ptrVoltageSenseCnfg =
        (PTR_SES_MANUF_VOLTAGE_SENSOR_ELEMENT_OBJECT_DESC_FORMAT)PtrData;
    BOOL retVal = FALSE;

    /*
    * Make context data and populate the pointer.
    */
    PTR_VOLTAGE_SENSOR_CONTEXT_INFO ptrVoltageSenseCntxt =
        (PTR_VOLTAGE_SENSOR_CONTEXT_INFO)calloc( 1,
            sizeof(VOLTAGE_SENSOR_CONTEXT_INFO));
    if( ptrVoltageSenseCntxt != NULL )
    {
        /*
        * Get the monitoring and control data for the element object.
        */
        memcpy( &( ptrVoltageSenseCntxt->MonControlData ),
                ( PtrData
                  + sizeof( SES_MANUF_VOLTAGE_SENSOR_ELEMENT_OBJECT_DESC_FORMAT )
                  + ptrVoltageSenseCnfg->TxtLength
                  + SES_MON_CNTRL_INFO_SZ_NUM_BYTES ),
                sizeof( SES_CONTROL_MONITORING_VOLTAGE_SENSOR ) );

        /*
        * Get the ISTWI peripheral communication info.
        */
        memcpy( &( ptrVoltageSenseCntxt->ISTWICommInfo ),
                ( PtrData
                  + sizeof( SES_MANUF_VOLTAGE_SENSOR_ELEMENT_OBJECT_DESC_FORMAT )
                  + ptrVoltageSenseCnfg->TxtLength
                  + SES_MON_CNTRL_INFO_SZ_NUM_BYTES
                  + sizeof( SES_CONTROL_MONITORING_VOLTAGE_SENSOR )
                  + SES_COMM_PROTO_INFO_SZ_NUM_BYTES ),
                sizeof( SES_COMMUNICATION_PROTOCOL_ISTWI_INFO ) );

       /*
        * Get the threshold Voltage info.
        */
        ptrVoltageSenseCntxt->LowCritThreshold =
            ptrVoltageSenseCnfg->LowCritThreshold;
        ptrVoltageSenseCntxt->LowWarnThreshold =
            ptrVoltageSenseCnfg->LowWarnThreshold;
        ptrVoltageSenseCntxt->HighWarnThreshold =
            ptrVoltageSenseCnfg->HighWarnThreshold;
        ptrVoltageSenseCntxt->HighCritThreshold =
            ptrVoltageSenseCnfg->HighCritThreshold;

        /*
        * Store the context info, this will be passed each time the
        * framework invokes a function on the element object.
        */
        *PPtrControlUpdateParam = ptrVoltageSenseCntxt;
        retVal = TRUE;
    }
    return retVal;
}

/**
 * @Name:   sesVoltageSensorElementInitialize()
 *
 * @Description: The function is called by the SES framework during startup.
 *               The programmer can do all the low level initialization (related
 *               or unrelated to SES) for the element object .
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 *****************************************************************************/
void sesVoltageSensorElementInitialize( void *PtrCntxtInfo )
{
    ADT_STATUS adtStatus;
    PTR_VOLTAGE_SENSOR_CONTEXT_INFO ptrVoltageSenseCntxt =
        (PTR_VOLTAGE_SENSOR_CONTEXT_INFO)PtrCntxtInfo;

   if( IsADTInitialized == FALSE )
   {
        adtStatus = adt7476AInit(
                        ptrVoltageSenseCntxt->ISTWICommInfo.Channel,
                        ptrVoltageSenseCntxt->ISTWICommInfo.Address );
        if( adtStatus == ADT_SUCCESS )
        {
            IsADTInitialized = TRUE;
        }
   }
}

/**
 * @Name:   sesVoltageSensorEnableElement()
 *
 * @Description: The function is called by the SES framework every time the
 *               disable bit is set as 0 in the element objects control data and
 *               select bit is also set to 1.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 *         FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesVoltageSensorEnableElement( void *PtrCntxtInfo )
{
    return TRUE;
}

/**
 * @Name:   sesVoltageSensorDisableElement()
 *
 * @Description: The function is called by the SES framework every time the
 *               disable bit is set as 1 in the element objects control data and
 *               select bit is also set to 1.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 *         FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesVoltageSensorDisableElement( void *PtrCntxtInfo )
{
    return TRUE;
}

/**
 * @Name:   sesVoltageSensorDoNotIdentifyElement()
 *
 * @Description: The function is called by the SES framework to stop the element
 *               object from being identifiable.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 *          FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesVoltageSensorDoNotIdentifyElement( void *PtrCntxtInfo )
{
    return TRUE;
}

/**
 * @Name:   sesVoltageSensorElementCheckForFailure()
 *
 * @Description: The function is called by the SES framework to check for
 *               failure of the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Failure was sensed.
 *         FALSE - Failure was not sensed.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementCheckForFailure( void *PtrCntxtInfo )
{
    return FALSE;
}

/**
 * @Name:   sesVoltageSensorElementCheckSwapping()
 *
 * @Description: The function is called by the SES framework to check if the
 *               element object has been swapped.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Swapping occurred.
 *         FALSE - Swapping did not occur.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementCheckSwapping( void *PtrCntxtInfo )
{
    return FALSE;
}

/**
 * @Name:   sesVoltageSensorElementCritConditionExists()
 *
 * @Description: The function is called by the SES framework to check if a
 *               critical condition exists in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Critical condition exists.
 *         FALSE - Critical condition does not exist.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementCritConditionExists( void *PtrCntxtInfo )
{
    PTR_VOLTAGE_SENSOR_CONTEXT_INFO ptrVoltageSenseCntxt =
    PtrCntxtInfo;
    BOOL retVal;
    U16 referenceVoltage;

    /*
     * Calculate reference voltage from moncon data
     */
     referenceVoltage = (ptrVoltageSenseCntxt->MonControlData.ControllingElementId1 << 8) |
                         ptrVoltageSenseCntxt->MonControlData.ControllingElementId2;

    /* Check whether the measured voltage crosses the crictical threshold
     * boundries.
     */
    if( (ptrVoltageSenseCntxt->MeasuredVoltage >
        (referenceVoltage + ((referenceVoltage *
         ptrVoltageSenseCntxt->HighCritThreshold) / THRESHOLD_CONSTANT)))
         ||
        (ptrVoltageSenseCntxt->MeasuredVoltage <
        (referenceVoltage - ((referenceVoltage *
        ptrVoltageSenseCntxt->LowCritThreshold) / THRESHOLD_CONSTANT))) )
    {
        retVal = TRUE;
    }
    else
    {
        retVal = FALSE;
    }

    return retVal;
}

/**
 * @Name:   sesVoltageSensorElementNonCritConditionExists()
 *
 * @Description: The function is called by the SES framework to check if a
 *               non-critical condition exists in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Non-Critical condition exists.
 *         FALSE - Non-Critical condition does not exist.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementNonCritConditionExists( void *PtrCntxtInfo )
{
    PTR_VOLTAGE_SENSOR_CONTEXT_INFO ptrVoltageSenseCntxt =
        PtrCntxtInfo;
    BOOL retVal;
        U16 referenceVoltage;

    /*
     * Calculate reference voltage from moncon data
     */
     referenceVoltage = (ptrVoltageSenseCntxt->MonControlData.ControllingElementId1 << 8) |
                         ptrVoltageSenseCntxt->MonControlData.ControllingElementId2;

    /* Check whether the measured voltage crosses the warning threshold
     * boundries.
     */
    if( ((ptrVoltageSenseCntxt->MeasuredVoltage >
        (referenceVoltage + ((referenceVoltage *
        ptrVoltageSenseCntxt->HighWarnThreshold) / THRESHOLD_CONSTANT))))
        ||
        (ptrVoltageSenseCntxt->MeasuredVoltage <
        (referenceVoltage - ((referenceVoltage *
        ptrVoltageSenseCntxt->LowWarnThreshold) / THRESHOLD_CONSTANT))) )
    {
        retVal = TRUE;
    }
    else
    {
        retVal = FALSE;
    }

    return retVal;
}

/**
 * @Name:   sesVoltageSensorElementUnRecovConditionExists()
 *
 * @Description: The function is called by the SES framework to check if a
 *               unrecoverable condition exists in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Non-Critical condition exists.
 *         FALSE - Non-Critical condition does not exist.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementUnRecovConditionExists( void *PtrCntxtInfo )
{
    PTR_VOLTAGE_SENSOR_CONTEXT_INFO ptrVoltageSenseCntxt =
        PtrCntxtInfo;
    BOOL retVal = FALSE;

    if( ptrVoltageSenseCntxt->MeasuredVoltage == UNKNOWN_VOLTAGE_RESULT )
    {
        retVal = TRUE;
    }
    return retVal;
}

/**
 * @Name:   sesVoltageSensorElementChkElementInstalled()
 *
 * @Description: The function is called by the SES framework to check if a
 *               element object is installed.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Element object is installed.
 *         FALSE - Element object is not installed.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementChkElementInstalled( void *PtrCntxtInfo )
{
    return TRUE;
}

/**
 * @Name:   sesVoltageSensorElementAvailable()
 *
 * @Description: The function is called by the SES framework to check if element
 *               object is available.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Element object is available.
 *         FALSE - Element object is not available.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementAvailable( void *PtrCntxtInfo )
{
    return TRUE;
}

/**
 * @Name:   sesVoltageSensorElementGetFailureCode()
 *
 * @Description: The function is called by the SES framework to get the failure
 *               code.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval Type U8 failure code.
 *
 *****************************************************************************/
U8 sesVoltageSensorElementGetFailureCode( void *PtrCntxtInfo )
{
    PTR_VOLTAGE_SENSOR_CONTEXT_INFO ptrVoltageSenseCntxt =
        PtrCntxtInfo;
    U8 retVal;
    U16 referenceVoltage;

    /*
     * Calculate reference voltage from moncon data
     */
     referenceVoltage = (ptrVoltageSenseCntxt->MonControlData.
     ControllingElementId1 << 8) | ptrVoltageSenseCntxt->MonControlData.
     ControllingElementId2;

    /* Check whether the measured voltage crosses the crictical threshold
     * boundries.
     */
    if( (ptrVoltageSenseCntxt->MeasuredVoltage >=
        (referenceVoltage + ((referenceVoltage *
         ptrVoltageSenseCntxt->HighCritThreshold) / THRESHOLD_CONSTANT)))
         ||
        (ptrVoltageSenseCntxt->MeasuredVoltage <=
        (referenceVoltage - ((referenceVoltage *
        ptrVoltageSenseCntxt->LowCritThreshold) / THRESHOLD_CONSTANT))) )
    {
        retVal = SES_CRITICAL;
    }
    else if( (ptrVoltageSenseCntxt->MeasuredVoltage >=
        (referenceVoltage + ((referenceVoltage *
        ptrVoltageSenseCntxt->HighWarnThreshold) / THRESHOLD_CONSTANT)))
         ||
        (ptrVoltageSenseCntxt->MeasuredVoltage <=
        (referenceVoltage - ((referenceVoltage *
        ptrVoltageSenseCntxt->LowWarnThreshold) / THRESHOLD_CONSTANT))) )
    {
        retVal = SES_NON_CRITICAL;
    }
    else if( ptrVoltageSenseCntxt->MeasuredVoltage == UNKNOWN_VOLTAGE_RESULT )
    {
        retVal = SES_UNKNOWN;
    }
    else
    {
        retVal = SES_OK;
    }

    return retVal;
}

/**
 * @Name:   sesVoltageSensorElementIsFailureSensed()
 *
 * @Description: The function is called by the SES framework to check for
 *               failure of the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Failure was sensed.
 *         FALSE - Failure was not sensed.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementIsFailureSensed( void *PtrCntxtInfo )
{
    return FALSE;
}

/**
 * @Name:   sesVoltageSensorElementIsIdentified()
 *
 * @Description: The function is called by the SES framework to check if element
 *               object is being identified.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Element object is being identified.
 *         FALSE - Element object is not being identified.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementIsIdentified( void *PtrCntxtInfo )
{
     return FALSE;
}

/**
 * @Name:   sesVoltageSensorTurnOffFailureIndication()
 *
 * @Description: The function is called by the SES framework to turn off the
 *               failure indication of element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 *         FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesVoltageSensorTurnOffFailureIndication( void *PtrCntxtInfo )
{
    return TRUE;
}

/**
 * @Name:   sesVoltageSensorTurnOnFailureIndication()
 *
 * @Description: The function is called by the SES framework to turn on the
 *               failure indication of element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 *         FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesVoltageSensorTurnOnFailureIndication( void *PtrCntxtInfo )
{
    return TRUE;
}

/**
 * @Name:   sesVoltageSensorIdentifyElement()
 *
 * @Description: The function is called by the SES framework to make the element
 *               object identifiable.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 *         FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesVoltageSensorIdentifyElement( void *PtrCntxtInfo )
{
    return FALSE;
}

/**
 * @Name:   sesVoltageSensorGetVoltage()
 *
 * @Description: The function is called by the SES framework to get the voltage
 *               sensed by the voltage sensor element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval Sensed Voltage.
 *
 * @note The voltage sensed from actual hardware is converted as per SES spec.
 *
 *****************************************************************************/
U16 sesVoltageSensorGetVoltage( void *PtrCntxtInfo )
{
#if (COSIM)

    // Not supported in emulation
    return UNKNOWN_VOLTAGE_RESULT;

#else

    PTR_VOLTAGE_SENSOR_CONTEXT_INFO ptrVoltageSenseCntxt = PtrCntxtInfo;
    U32 sensedVoltage = UNKNOWN_VOLTAGE_RESULT, rawVtmonvalue = 0;
    ADT_STATUS status;
    HALI_VTMON_STATUS retVtmonApiStatus;
    HALI_VTMON_APB_ADDR apbAddr;

    if (haliIsVtmonInitialized())
    {
        /*
         * The address is obtained from 0xEE0F Manufacturing configuration page
         * based upon the Voltage sensor element.
         */
        apbAddr = (HALI_VTMON_APB_ADDR)ptrVoltageSenseCntxt->ISTWICommInfo.Address.Addr1.Byte;
        if ((apbAddr == HALI_VTMON_VOLTAGE_1V_SENSOR_2) ||
            (apbAddr == HALI_VTMON_VOLTAGE_1V_SENSOR_3) ||
            (apbAddr == HALI_VTMON_VOLTAGE_1P8V_SENSOR))
        {
            retVtmonApiStatus = haliVtmonRead(apbAddr, &rawVtmonvalue);
            if (retVtmonApiStatus == HALI_VTMON_STATUS_SUCCESS)
            {
                haliVtmonConvertToVoltage(rawVtmonvalue, apbAddr, &sensedVoltage);
                /*
                 * As per SES spec the voltage should be represented in terms 10mV.
                 */
                sensedVoltage /= 10;
            }
            else
            {
                sensedVoltage = UNKNOWN_VOLTAGE_RESULT;
            }
        }
    }

    if (IsADTInitialized == TRUE)
    {
        /*
         * Invoke ADT driver to get the voltage as per SES spec.
         */
        status = adt7476AGetVoltage(ptrVoltageSenseCntxt->ISTWICommInfo.Channel,
                                    ptrVoltageSenseCntxt->ISTWICommInfo.Address,
                                    (ADT_VOLTAGE_SENSOR_ID)ptrVoltageSenseCntxt->
                                    ISTWICommInfo.FunctionId,
                                    &sensedVoltage);
        if (status == ADT_SUCCESS)
        {
            /*
             * As per SES spec the voltage should be represented in terms 10mV.
             */
            sensedVoltage /= TEN_MV_DIVISIBLE_FACTOR;
        }
        else
        {
            sensedVoltage = UNKNOWN_VOLTAGE_RESULT;
        }
    }

    ptrVoltageSenseCntxt->MeasuredVoltage = (U16)sensedVoltage;
    sensedVoltage = BYTE_SWAP_SHORT((U16)sensedVoltage);

    return (U16)sensedVoltage;
#endif // COSIM
}

/**
 * @Name:   sesVoltageSensorGetThresholdInData()
 *
 * @Description: The function is called by the SES framework
 *             when threshold In diagnostic page data is
 *             requested.
 *
 * @param PtrThresholdInBuf - Pointer to Threshold status
 *                           element.
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 *****************************************************************************/
void sesVoltageSensorGetThresholdInData( PU8 PtrThresholdInBuf, void *PtrCntxtInfo )
{
    PTR_SES_ELEMENT_THRESHOLD_IN_DATA ptrThresholdInData =
        (PTR_SES_ELEMENT_THRESHOLD_IN_DATA)PtrThresholdInBuf;
    PTR_VOLTAGE_SENSOR_CONTEXT_INFO ptrVoltageSensorCntxt =
        (PTR_VOLTAGE_SENSOR_CONTEXT_INFO)PtrCntxtInfo;

    if( ptrThresholdInData && ptrVoltageSensorCntxt )
    {
        ptrThresholdInData->HighCritThrshld = ptrVoltageSensorCntxt->HighCritThreshold;
        ptrThresholdInData->HighWarnThrshld = ptrVoltageSensorCntxt->HighWarnThreshold;
        ptrThresholdInData->LowCritThrshld = ptrVoltageSensorCntxt->LowCritThreshold;
        ptrThresholdInData->LowWarnThrshld = ptrVoltageSensorCntxt->LowWarnThreshold;
    }
}

/**
 * @Name:   sesVoltageSensorSetThresholdOutData()
 *
 * @Description: The function is called by the SES framework
 *             when threshold Out diagnostic page data is
 *             received.
 *
 * @param PtrThresholdOutBuf - Pointer to Threshold Out control
 *                           data for an element object.
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @note currently implemented as a stub
 *
 *****************************************************************************/
void sesVoltageSensorSetThresholdOutData( PU8 PtrThresholdOutBuf, void *PtrCntxtInfo )
{
    return;
}

/**
 * @Name:   sesVoltageSensorElementIsCriticalOver()
 *
 * @Description: The function is called by the SES framework to check if a
 *               CRITICAL OVER condition exists in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE  - CRITICAL OVER condition exists.
 *         FALSE - CRITICAL OVER condition does not exist.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementIsCriticalOver( void *PtrCntxtInfo )
{
    PTR_VOLTAGE_SENSOR_CONTEXT_INFO ptrVoltageSenseCntxt = PtrCntxtInfo;
    BOOL retVal = FALSE;
    U16 referenceVoltage;

    /*
     * Calculate reference voltage from moncon data
     */
     referenceVoltage = (ptrVoltageSenseCntxt->MonControlData.ControllingElementId1 << 8) |
                         ptrVoltageSenseCntxt->MonControlData.ControllingElementId2;
    /*
     * Check whether the measured voltage crosses the critical over threshold.
     */
    if( ptrVoltageSenseCntxt->MeasuredVoltage >
        (referenceVoltage + ((referenceVoltage *
        ptrVoltageSenseCntxt->HighCritThreshold) / THRESHOLD_CONSTANT)) )
    {
        retVal = TRUE;
    }

    return retVal;
}


/**
 * @Name:   sesVoltageSensorElementIsCriticalUnder()
 *
 * @Description: The function is called by the SES framework to check if a
 *               CRITICAL UNDER condition exists in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE  - CRITICAL UNDER condition exists.
 *         FALSE - CRITICAL UNDER condition does not exist.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementIsCriticalUnder( void *PtrCntxtInfo )
{
    PTR_VOLTAGE_SENSOR_CONTEXT_INFO ptrVoltageSenseCntxt = PtrCntxtInfo;
    BOOL retVal = FALSE;
    U16 referenceVoltage;

    /*
     * Calculate reference voltage from moncon data
     */
     referenceVoltage = (ptrVoltageSenseCntxt->MonControlData.ControllingElementId1 << 8) |
                         ptrVoltageSenseCntxt->MonControlData.ControllingElementId2;

    /*
     * Check whether the measured voltage is below the critical under threshold.
     */
    if( ptrVoltageSenseCntxt->MeasuredVoltage <
        (referenceVoltage - ((referenceVoltage *
        ptrVoltageSenseCntxt->LowCritThreshold) / THRESHOLD_CONSTANT)) )
    {
        retVal = TRUE;
    }

    return retVal;
}


/**
 * @Name:   sesVoltageSensorElementIsWarningOver()
 *
 * @Description: The function is called by the SES framework to check if a
 *               WARN OVER condition exists in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE  - WARN OVER condition exists.
 *         FALSE - WARN OVER condition does not exist.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementIsWarningOver( void *PtrCntxtInfo )
{
    PTR_VOLTAGE_SENSOR_CONTEXT_INFO ptrVoltageSenseCntxt = PtrCntxtInfo;
    BOOL retVal = FALSE;
    U16 referenceVoltage;

    /*
     * Calculate reference voltage from moncon data
     */
     referenceVoltage = (ptrVoltageSenseCntxt->MonControlData.ControllingElementId1 << 8) |
                         ptrVoltageSenseCntxt->MonControlData.ControllingElementId2;

    /* Check whether the measured voltage crosses the High warning threshold
     * boundry.
     */
    if( ptrVoltageSenseCntxt->MeasuredVoltage >
        (referenceVoltage + ((referenceVoltage *
        ptrVoltageSenseCntxt->HighWarnThreshold) / THRESHOLD_CONSTANT)) )
    {
        retVal = TRUE;
    }

    return retVal;
}


/**
 * @Name:   sesVoltageSensorElementIsWarningUnder()
 *
 * @Description: The function is called by the SES framework to check if a
 *               WARN UNDER condition exists in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE  - WARN UNDER condition exists.
 *         FALSE - WARN UNDER condition does not exist.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementIsWarningUnder( void *PtrCntxtInfo )
{
    PTR_VOLTAGE_SENSOR_CONTEXT_INFO ptrVoltageSenseCntxt = PtrCntxtInfo;
    BOOL retVal = FALSE;
    U16 referenceVoltage;

    /*
     * Calculate reference voltage from moncon data
     */
     referenceVoltage = (ptrVoltageSenseCntxt->MonControlData.ControllingElementId1 << 8) |
                         ptrVoltageSenseCntxt->MonControlData.ControllingElementId2;

    /* Check whether the measured voltage is below the low warning threshold
     * boundry.
     */
    if( ptrVoltageSenseCntxt->MeasuredVoltage <
        (referenceVoltage - ((referenceVoltage *
        ptrVoltageSenseCntxt->LowWarnThreshold) / THRESHOLD_CONSTANT)) )
    {
        retVal = TRUE;
    }

    return retVal;
}
