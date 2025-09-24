/***************************************************************************
 *                                                                         *
 *  (c) 2008-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesTemperatureSensorDriver.c
 *          Title:  SES low level (platform level) TEMPERATURE SENSOR element
 *                  implementation.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 11, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  08/24/22  KD    DCSG01295790: Corrected an under/over temperature WARNING/FAIL
 *                  bit set condition checks
 *  11/29/21  KD    DCSG01087711: Modified sesTempSensorGetTemperature() to
 *                  handle external ADT sensor and VTMON sensor presense correctly
 *  06/18/21  ASV   DCSG00976460: VTMON support to retrieve temperature
 *  05/10/21  LT    DCSG00951063: Expose Die temperature sensor info through
                    temperature sensor element
 *  08/21/19  HS    PEXSW-1193: Updated sesTempSensorElementCritConditionExists()
 *                  and sesTempSensorElementNonCritConditionExists().
 *  07/02/19  MS    PEXSW-870: Added global variable for storing core temperature
 *  07/25/17  JM    SCGCQ01204606: haliAdcRead function call changed
 *  05/06/16  BP    SCGCQ01081915: Updated haliAdcRead function call.
 *  12/17/15  BP    SCGCQ00995324: Removed SES_SUPPORT_ #ifdef.
 *  11/20/15  BP    SCGCQ00954322: Updated UNKNOWN to SES_UNKNOWN.
 *  11/11/15  BP    SCGCQ00949233: Modified sesTempSensorGetTemperature() to
 *                  avoid the rollover side effect of signed 8-bit value by
 *                  making MeasuerTemp from S8 to S32. Updated remaining
 *                  code for standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the low level functions for the TEMPERATURE SENSOR
 * element objects on the expander evaluation board.
 *-------------------------------------------------------------------------
 */

/* ADT device drivers api are used */
#include "adt7476A.h"
/* We need to know the SES framework manufacturing page format */
#include "sesManufacturingPage.h"
/* We need to know the format of monitoring control data
 * and communication protocol info */
#include "sesConfigPageStructs.h"
#include "sesTemperatureSensorLowLevelDriver.h"

/* Number of retries for reading die temperature using ADC API */
#define SES_TEMP_ELEMENT_DRIVER_ADC_RETRIES (10)

/* Timeout value (msec) to use with ADC API */
#define SES_TEMP_ELEMENT_DRIVER_ADC_TIMEOUT (20)

/* Current Temperature Sensor reading: from SES status update thread */
S32 gTempSensCurReading;

/*
 * Data structure for context data for temperature sensor element object.
 */
typedef struct _TEMPSENSOR_CONTEXT_INFO
{
    /** Pointer to monitoring and control data for the element type. */
    SES_CONTROL_MONITORING_TEMP_SENSOR MonControlData;
    /** Pointer to the info needed to communicate with ISTWI peripheral. */
    SES_COMMUNICATION_PROTOCOL_ISTWI_INFO ISTWICommInfo;

    /** Threshold Values */
    U8 LowCritThreshold;
    U8 LowWarnThreshold;
    U8 HighWarnThreshold;
    U8 HighCritThreshold;

    /** Measured temperature:
     * The measured temperature is kept in a signed 32 bit value
     * so that the roll over side effect can be avoided when the
     * measured temperature is compared to the maximum temperature
     * which is kept in unsigned 8 bit value. */
    S32 MeasuredTemp;
}TEMPSENSOR_CONTEXT_INFO,*PTR_TEMPSENSOR_CONTEXT_INFO;

/** Flag to check ADT initialization completion.
 * This flag is shared by the COOLING and TEMPERTURE SENSOR drivers. */
extern BOOL IsADTInitialized;


/**
 * @Name:   sesTempSensorElementMakeContextInfoForElement()
 *
 * @Description: The function is called by the SES framework
 *             during startup. The programmer is expected to
 *             create a context data for the element object for
 *             which the function is being called and populate
 *             the 'PPtrControlUpdateParam' variable. This
 *             context data is passed for all the other
 *             control, status update, etc. function invocation on
 *             this element object.
 *
 * @param PtrData - Manufacturing data for this element object.
 * @param PPtrControlUpdateParam - Pointer to void pointer which
 *                               has to be populated with the
 *                               context data pointer.
 *
 * @retval #FALSE Unable to make context info.
 * @retval #TRUE Context info created successfully.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
BOOL sesTempSensorElementMakeContextInfoForElement(PU8 PtrData,void **PPtrControlUpdateParam)
{
    PTR_SES_MANUF_TEMP_SENSOR_ELEMENT_OBJECT_DESC_FORMAT ptrTempSenseCnfg =
        (PTR_SES_MANUF_TEMP_SENSOR_ELEMENT_OBJECT_DESC_FORMAT)PtrData;
    /*
     * Make context data and populate the pointer.
     */
    PTR_TEMPSENSOR_CONTEXT_INFO ptrTempSenseCntxt =
        (PTR_TEMPSENSOR_CONTEXT_INFO)calloc(1,
            sizeof(TEMPSENSOR_CONTEXT_INFO));
    if(ptrTempSenseCntxt == NULL)
    {
        return FALSE;
    }

    /*
     * Get the monitoring and control data for the element object.
     */
    memcpy( &( ptrTempSenseCntxt->MonControlData ),
            ( PtrData
              + sizeof( SES_MANUF_TEMP_SENSOR_ELEMENT_OBJECT_DESC_FORMAT )
              + ptrTempSenseCnfg->TxtLength
              + SES_MON_CNTRL_INFO_SZ_NUM_BYTES ),
            sizeof( SES_CONTROL_MONITORING_TEMP_SENSOR ) );

    /*
     * Get the ISTWI peripheral communication info.
     */
    memcpy( &( ptrTempSenseCntxt->ISTWICommInfo ),
            ( PtrData
              + sizeof( SES_MANUF_TEMP_SENSOR_ELEMENT_OBJECT_DESC_FORMAT )
              + ptrTempSenseCnfg->TxtLength
              + SES_MON_CNTRL_INFO_SZ_NUM_BYTES
              + sizeof( SES_CONTROL_MONITORING_TEMP_SENSOR )
              + SES_COMM_PROTO_INFO_SZ_NUM_BYTES ),
            sizeof( SES_COMMUNICATION_PROTOCOL_ISTWI_INFO ) );

    /*
     * Get the threshold Voltage info.
     */
    ptrTempSenseCntxt->LowCritThreshold = ptrTempSenseCnfg->LowCritThreshold;
    ptrTempSenseCntxt->LowWarnThreshold = ptrTempSenseCnfg->LowWarnThreshold;
    ptrTempSenseCntxt->HighWarnThreshold = ptrTempSenseCnfg->HighWarnThreshold;
    ptrTempSenseCntxt->HighCritThreshold = ptrTempSenseCnfg->HighCritThreshold;

    /*
     * Store the context info, this will be passed each time the
     * framework invokes a function on the element object.
     */
    *PPtrControlUpdateParam = ptrTempSenseCntxt;

    return TRUE;
}


/**
 * @Name:   sesTempSensorElementInitialize()
 *
 * @Description: The function is called by the SES framework
 *             during startup. The programmer can do all the low
 *             level initialization (related or unrelated to
 *             SES) for the element object .
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 *****************************************************************************/
void sesTempSensorElementInitialize(void *PtrCntxtInfo)
{
    ADT_STATUS adtStatus;
    PTR_TEMPSENSOR_CONTEXT_INFO ptrTempSenseCntxt =
        (PTR_TEMPSENSOR_CONTEXT_INFO)PtrCntxtInfo;

   if( IsADTInitialized == FALSE)
   {
        adtStatus = adt7476AInit(ptrTempSenseCntxt->ISTWICommInfo.Channel,
                     ptrTempSenseCntxt->ISTWICommInfo.Address);
        if(adtStatus == ADT_SUCCESS)
        {
            IsADTInitialized = TRUE;
        }
   }
}


/**
 * @Name:   sesTempSensorGetThresholdInData()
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
void sesTempSensorGetThresholdInData( PU8 PtrThresholdInBuf, void *PtrCntxtInfo )
{
    PTR_SES_ELEMENT_THRESHOLD_IN_DATA ptrThresholdInData =
        (PTR_SES_ELEMENT_THRESHOLD_IN_DATA)PtrThresholdInBuf;
    PTR_TEMPSENSOR_CONTEXT_INFO ptrTempSensorCntxt =
        (PTR_TEMPSENSOR_CONTEXT_INFO)PtrCntxtInfo;

    if( ptrThresholdInData && ptrTempSensorCntxt )
    {
        ptrThresholdInData->HighCritThrshld = ptrTempSensorCntxt->HighCritThreshold;
        ptrThresholdInData->HighWarnThrshld = ptrTempSensorCntxt->HighWarnThreshold;
        ptrThresholdInData->LowCritThrshld = ptrTempSensorCntxt->LowCritThreshold;
        ptrThresholdInData->LowWarnThrshld = ptrTempSensorCntxt->LowWarnThreshold;
    }
}


/**
 * @Name:   sesTempSensorSetThresholdOutData()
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
 *****************************************************************************/
void sesTempSensorSetThresholdOutData( PU8 PtrThresholdOutBuf, void *PtrCntxtInfo )
{
    /* This function is currently implemented as a stub */
    return;
}


/**
 * @Name:   sesTempSensorEnableElement()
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
BOOL sesTempSensorEnableElement(void *PtrCntxtInfo)
{
    return TRUE;
}


/**
 * @Name:   sesTempSensorDisableElement()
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
BOOL sesTempSensorDisableElement(void *PtrCntxtInfo)
{
    return TRUE;
}


/**
 * @Name:   sesTempSensorDoNotIdentifyElement()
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
BOOL sesTempSensorDoNotIdentifyElement(void *PtrCntxtInfo)
{
    return TRUE;
}


/**
 * @Name:   sesTempSensorElementCheckForFailure()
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
BOOL sesTempSensorElementCheckForFailure(void *PtrCntxtInfo)
{
    return FALSE;
}


/**
 * @Name:   sesTempSensorElementCheckSwapping()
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
BOOL sesTempSensorElementCheckSwapping(void *PtrCntxtInfo)
{
    return FALSE;
}


/**
 * @Name:   sesTempSensorElementCritConditionExists()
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
BOOL sesTempSensorElementCritConditionExists(void *PtrCntxtInfo)
{
    PTR_TEMPSENSOR_CONTEXT_INFO ptrTempSensorCntxt =
        (PTR_TEMPSENSOR_CONTEXT_INFO)PtrCntxtInfo;
    BOOL retval = FALSE;

    if( (ptrTempSensorCntxt->MeasuredTemp > ptrTempSensorCntxt->HighCritThreshold) ||
        (ptrTempSensorCntxt->MeasuredTemp < ptrTempSensorCntxt->LowCritThreshold ) )
    {
        retval = TRUE;
    }
    return retval;
}


/**
 * @Name:   sesTempSensorElementNonCritConditionExists()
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
BOOL sesTempSensorElementNonCritConditionExists(void *PtrCntxtInfo)
{
    PTR_TEMPSENSOR_CONTEXT_INFO ptrTempSensorCntxt =
        (PTR_TEMPSENSOR_CONTEXT_INFO)PtrCntxtInfo;
    BOOL retval = FALSE;

    if( (ptrTempSensorCntxt->MeasuredTemp > ptrTempSensorCntxt->HighWarnThreshold) ||
        (ptrTempSensorCntxt->MeasuredTemp < ptrTempSensorCntxt->LowWarnThreshold) )
    {
        retval = TRUE;
    }
    return retval;
}


/**
 * @Name:   sesTempSensorElementUnRecovConditionExists()
 *
 * @Description: The function is called by the SES framework to
 *             check if a unrecoverable condition exists in the
 *             element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Non-Critical condition exists.
 * @retval FALSE - Non-Critical condition does not exists.
 *
 *****************************************************************************/
BOOL sesTempSensorElementUnRecovConditionExists(void *PtrCntxtInfo)
{
    return FALSE;
}


/**
 * @Name:   sesTempSensorElementChkElementInstalled()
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
BOOL sesTempSensorElementChkElementInstalled(void *PtrCntxtInfo)
{
    return TRUE;
}


/**
 * @Name:   sesTempSensorElementAvailable()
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
BOOL sesTempSensorElementAvailable(void *PtrCntxtInfo)
{
    return TRUE;
}


/**
 * @Name:   sesTempSensorElementGetFailureCode()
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
U8 sesTempSensorElementGetFailureCode(void *PtrCntxtInfo)
{
    return SES_UNKNOWN;
}


/**
 * @Name:   sesTempSensorElementIsFailureSensed()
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
BOOL sesTempSensorElementIsFailureSensed(void *PtrCntxtInfo)
{
    return FALSE;
}


/**
 * @Name:   sesTempSensorElementIsIdentified()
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
BOOL sesTempSensorElementIsIdentified(void *PtrCntxtInfo)
{
     return FALSE;
}


/**
 * @Name:   sesTempSensorTurnOffFailureIndication()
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
BOOL sesTempSensorTurnOffFailureIndication(void *PtrCntxtInfo)
{
    return TRUE;
}


/**
 * @Name:   sesTempSensorTurnOnFailureIndication()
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
BOOL sesTempSensorTurnOnFailureIndication(void *PtrCntxtInfo)
{
    return TRUE;
}


/**
 * @Name:   sesTempSensorIdentifyElement()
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
BOOL sesTempSensorIdentifyElement(void *PtrCntxtInfo)
{
    return FALSE;
}


/**
 * @Name: sesTempSensorGetTemperature()
 *
 * @Description: The function is called by the SES framework to
 *             get the temperature sensed by the temperature
 *             sensor element object.
 *
 * @param PtrCntxtInfo Pointer to context data for the element object.
 *
 * @return Sensed temperature.
 *
 ******************************************************************************/
S32 sesTempSensorGetTemperature(void *PtrCntxtInfo)
{
#if (COSIM)

    // Not supported in emulation
    return SES_TEMP_SENSOR_ERROR;

#else

    ADT_STATUS adtStatus;
    PTR_TEMPSENSOR_CONTEXT_INFO ptrTempSenseCntxt = PtrCntxtInfo;
    S8 temp = SES_TEMP_SENSOR_ERROR;
    S32 temperatureValue = SES_TEMP_SENSOR_ERROR;
    HALI_VTMON_STATUS vtmonStatus = HALI_VTMON_STATUS_SUCCESS;
    U32 vtmonData;
    HALI_VTMON_APB_ADDR apbAddr;
    HALI_ADC_STATUS adcStatus = HALI_ADC_STATUS_DATA_NOT_READY;
    U16 adcData;
    S32 adcTemperature;
    U32 retry = SES_TEMP_ELEMENT_DRIVER_ADC_RETRIES;
    HALI_ADC_MODE adcMode;

    /* Algorithm for reading temp through different Interfaces are as follows
     * If Vtmon is initialized, // Atlas2
     *    read the temperature using VTMON API
     *    if successful
     *        read the temeprature and convert.
     *    else
     *        return error
     * else // Atlas1
     *   if Die temperature
     *      read through ADC interface
     *      if successful
     *        read the temeprature and convert.
     *      else
     *        return error
     * if ADT is initialized // external sensors
     *    read through ADT interface
     */
    if (haliIsVtmonInitialized())
    {
        apbAddr = (HALI_VTMON_APB_ADDR)ptrTempSenseCntxt->ISTWICommInfo.Address.Addr1.Byte;
        /* VTMON API should be used for sensing temperature */
        vtmonStatus = haliVtmonRead(apbAddr, &vtmonData);
        if (vtmonStatus == HALI_VTMON_STATUS_SUCCESS )
        {
            /* Convert VTMON temperature data to degree celcius */
            temperatureValue = haliVtmonConvertToTemperature( vtmonData );
            /* Converted  temperature is ActualTemperature x 10, so divide by 10
             * to get actual temperature. We will ignore the value after decimal
             * point.  Note  that  the  switch  VTMON  temperature  sensor has a
             * deviation of +/- 5 deg. cel.
             */
            temperatureValue = (temperatureValue / 10);
            if( ptrTempSenseCntxt->ISTWICommInfo.FunctionId == VTMON_SWITCH_DIE_TEMP_SENSOR )
            {
                /* Save latest VTMON temp reading to be used by other apps */
                gTempSensCurReading = temperatureValue;
            }
        }
        else
        {
            temperatureValue = SES_TEMP_SENSOR_ERROR;
        }
    }
    else
    {
        /* A specific temperature sensor element can be identified by using the
         * ptrTempSenseCntxt->ISTWICommInfo.FunctionId field for the evaluation
         * board platforms. The mapping is as follows:
         *
         * +------------+-------------------------------+
         * | FunctionId |            Sensor             |
         * +------------+-------------------------------+
         * |     0      | Expander die/chip temperature |
         * |     1      | Peripheral temperature        |
         * |     2      | Ambient temperature           |
         * +------------+-------------------------------+
         */
           /* ADC API should be used for sensing die temperature */
        if( ptrTempSenseCntxt->ISTWICommInfo.FunctionId == ADT_EXPANDER_DIE_TEMP_SENSOR )
        {
            while( ( adcStatus == HALI_ADC_STATUS_DATA_NOT_READY ) && retry-- )
            {
                haliAdcLock( HALI_ADC_BLOCK_NUM_0 );
                adcStatus = haliAdcRead( HALI_ADC_BLOCK_NUM_0,
                                         HALI_ADC_INPUT_CHANNEL_0,
                                         &adcData,
                                         &adcMode );
                haliAdcUnlock( HALI_ADC_BLOCK_NUM_0 );
            }

            if( adcStatus == HALI_ADC_STATUS_SUCCESS )
            {
                if( adcMode == HALI_ADC_MODE_TEMP )
                {
                    /* Convert ADC temperature data to degree celcius */
                    adcTemperature = haliAdcConvertToTemperature( adcData );
                    /* Converted  temperature is ActualTemperature x 10, so divide by 10
                     * to get actual temperature. We will ignore the value after decimal
                     * point.  Note  that  the  switch  ADC  temperature  sensor has a
                     * deviation of +/- 5 deg. cel.
                     */
                    temperatureValue = (adcTemperature / 10);
                    /* Save latest ADC temp reading to be used by other apps */
                    gTempSensCurReading = temperatureValue;
                }
            }
        }
    }

    /* temperatureValue == SES_TEMP_SENSOR_ERROR indicates VTMON OR ADC temperature
     * sensor read has failed.
     * Now attempting ADT sensor temperature read if it succeed then the same 
     * temperature value is returned else error returned
     */
    if( (IsADTInitialized == TRUE) && (temperatureValue == SES_TEMP_SENSOR_ERROR) )
    {
        adtStatus = adt7476AGetTemperature(ptrTempSenseCntxt->ISTWICommInfo.Channel,
                              ptrTempSenseCntxt->ISTWICommInfo.Address,
                              (ADT_TEMP_SENSOR_ID)ptrTempSenseCntxt->ISTWICommInfo.FunctionId,
                              &temp);
        if(adtStatus != ADT_SUCCESS)
        {
            temperatureValue = SES_TEMP_SENSOR_ERROR;
        }
        else
        {
            temperatureValue = temp;
        }
    }

    /* Adding 20 to Measured Temperature as per ses spec.
     * It is compared against threshold temperature values.
     */
    if (temperatureValue != SES_TEMP_SENSOR_ERROR)
    {
        ptrTempSenseCntxt->MeasuredTemp = temperatureValue + 20;
    }

    return temperatureValue;
#endif // COSIM
}


/**
 * @Name:   sesTempSensorElementIsFailureOver()
 *
 * @Description: The function is called by the SES framework to check if a
 *               FAIL OVER condition exists in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE  - FAIL OVER condition exists.
 * @retval FALSE - FAIL OVER condition does not exist.
 *
 *****************************************************************************/
BOOL sesTempSensorElementIsFailureOver( void *PtrCntxtInfo )
{
    PTR_TEMPSENSOR_CONTEXT_INFO ptrTempSenseCntxt = PtrCntxtInfo;
    BOOL retVal;

    /*
     * Check whether the measured temp crosses the failure over threshold.
     */
    if( ptrTempSenseCntxt->MeasuredTemp >
        ptrTempSenseCntxt->HighCritThreshold )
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
 * @Name:   sesTempSensorElementIsFailureUnder()
 *
 * @Description: The function is called by the SES framework to check if a
 *               FAIL UNDER condition exists in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE  - FAIL UNDER condition exists.
 * @retval FALSE - FAIL UNDER condition does not exist.
 *
 *****************************************************************************/
BOOL sesTempSensorElementIsFailureUnder( void *PtrCntxtInfo )
{
    PTR_TEMPSENSOR_CONTEXT_INFO ptrTempSenseCntxt = PtrCntxtInfo;
    BOOL retVal;

    /*
     * Check whether the measured temp is below the failure under threshold.
     */
    if( ptrTempSenseCntxt->MeasuredTemp <
        ptrTempSenseCntxt->LowCritThreshold )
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
 * @Name:   sesTempSensorElementIsWarningOver()
 *
 * @Description: The function is called by the SES framework to check if a
 *               WARN OVER condition exists in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE  - WARN OVER condition exists.
 * @retval FALSE - WARN OVER condition does not exist.
 *
 *****************************************************************************/
BOOL sesTempSensorElementIsWarningOver( void *PtrCntxtInfo )
{
    PTR_TEMPSENSOR_CONTEXT_INFO ptrTempSenseCntxt = PtrCntxtInfo;
    BOOL retVal;

    /*
     * Check whether the measured temp crosses the warning over threshold.
     */
    if( ptrTempSenseCntxt->MeasuredTemp >
        ptrTempSenseCntxt->HighWarnThreshold )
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
 * @Name:   sesTempSensorElementIsWarningUnder()
 *
 * @Description: The function is called by the SES framework to check if a
 *               WARN UNDER condition exists in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE  - WARN UNDER condition exists.
 * @retval FALSE - WARN UNDER condition does not exist.
 *
 *****************************************************************************/
BOOL sesTempSensorElementIsWarningUnder( void *PtrCntxtInfo )
{
    PTR_TEMPSENSOR_CONTEXT_INFO ptrTempSenseCntxt = PtrCntxtInfo;
    BOOL retVal;

    /*
     * Check whether the measured temp is below the warning under threshold.
     */
    if( ptrTempSenseCntxt->MeasuredTemp <
        ptrTempSenseCntxt->LowWarnThreshold )
    {
        retVal = TRUE;
    }
    else
    {
        retVal = FALSE;
    }

    return retVal;
}
