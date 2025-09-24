/***************************************************************************
 *                                                                         *
 *  (c) 2008-2021 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesTemperatureSensorLowLevelDriver.h
 *          Title:  Declaration of the platform specific low level code
 *                  for SES TEMPERATURE SENSOR type element.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 12, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  18/06/21  ASV   DCSG00976460:  Added Temperature sensors ENUM for Atlas2
 *  11/23/15  BP    SCGCQ00954322: Modified sesTempSensorGetTemperature() to
 *                  avoid the rollover side effect of signed 8-bit value by
 *                  making MeasuerTemp from S8 to S32.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the function declarations used by the top level
 * driver to do various control and status updation on TEMPERATURE SENSOR
 * element objects.
 *----------------------------------------------------------------------------
 */
#ifndef _SESTEMPSENSORLOW
#define _SESTEMPSENSORLOW


/* Indicates temperature sensing error */
#define SES_TEMP_SENSOR_ERROR (-128)

/*
 * VTMON Temperature sensors enumeration
 */
typedef enum _VTMON_TEMP_SENSOR_ID
{
    VTMON_SWITCH_DIE_TEMP_SENSOR = 0x0,
    VTMON_SWITCH_DIE_REMOTE_TEMP_SENSOR_0,
    VTMON_SWITCH_DIE_REMOTE_TEMP_SENSOR_1,
    VTMON_SWITCH_DIE_REMOTE_TEMP_SENSOR_2,
    VTMON_SWITCH_DIE_REMOTE_TEMP_SENSOR_3
} TEMP_SENSOR_ID;

/**
 * @Name:   sesTempSensorElementMakeContextInfoForElement()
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
 * @return void
 *
 *****************************************************************************/
BOOL sesTempSensorElementMakeContextInfoForElement(PU8 PtrData,
                                                   void **PPtrControlUpdateParam);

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
 * @return void
 *
 *****************************************************************************/
void sesTempSensorElementInitialize(void *PtrCntxtInfo);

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
BOOL sesTempSensorEnableElement(void *PtrCntxtInfo);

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
BOOL sesTempSensorDisableElement(void *PtrCntxtInfo);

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
BOOL sesTempSensorDoNotIdentifyElement(void *PtrCntxtInfo);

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
BOOL sesTempSensorElementCheckForFailure(void *PtrCntxtInfo);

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
BOOL sesTempSensorElementCheckSwapping(void *PtrCntxtInfo);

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
BOOL sesTempSensorElementCritConditionExists(void *PtrCntxtInfo);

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
BOOL sesTempSensorElementNonCritConditionExists(void *PtrCntxtInfo);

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
BOOL sesTempSensorElementUnRecovConditionExists(void *PtrCntxtInfo);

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
BOOL sesTempSensorElementChkElementInstalled(void *PtrCntxtInfo);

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
BOOL sesTempSensorElementAvailable(void *PtrCntxtInfo);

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
U8 sesTempSensorElementGetFailureCode(void *PtrCntxtInfo);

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
BOOL sesTempSensorElementIsFailureSensed(void *PtrCntxtInfo);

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
BOOL sesTempSensorElementIsIdentified(void *PtrCntxtInfo);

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
BOOL sesTempSensorTurnOffFailureIndication(void *PtrCntxtInfo);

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
BOOL sesTempSensorTurnOnFailureIndication(void *PtrCntxtInfo);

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
BOOL sesTempSensorIdentifyElement(void *PtrCntxtInfo);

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
 *
 ******************************************************************************/
S32 sesTempSensorGetTemperature(void *PtrCntxtInfo);


/**
 * @Name:   sesTempSensorElementIsFailureOver()
 *
 * @Description: The function is called by the SES framework to check if a
 *               FAIL OVER condition exists in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE  - FAIL OVER condition exists.
 *@retval FALSE - FAIL OVER condition does not exist.
 *
 *****************************************************************************/
BOOL sesTempSensorElementIsFailureOver( void *PtrCntxtInfo );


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
BOOL sesTempSensorElementIsFailureUnder( void *PtrCntxtInfo );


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
BOOL sesTempSensorElementIsWarningOver( void *PtrCntxtInfo );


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
BOOL sesTempSensorElementIsWarningUnder( void *PtrCntxtInfo );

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
 * @return void
 *
 *****************************************************************************/
void sesTempSensorGetThresholdInData( PU8 PtrThresholdInBuf, void *PtrCntxtInfo );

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
 * @return void
 *
 *****************************************************************************/
void sesTempSensorSetThresholdOutData( PU8 PtrThresholdOutBuf, void *PtrCntxtInfo );

#endif
