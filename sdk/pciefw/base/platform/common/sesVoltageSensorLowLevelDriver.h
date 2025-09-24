/***************************************************************************
 *                                                                         *
 *  (c) 2009-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesVoltageSensorLowLevelDriver.h
 *          Title:  Declaration of the platform specific low level code
 *                  for SES VOLTAGE SENSOR type element.
 *     Programmer:  Abhay Tayar
 *  Creation Date:  May 5, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  08/24/22  KD    DCSG01295790: Voltage sensor critical or warning condition over
 *                  or under function prototype added
 *  06/18/21  ASV   DCSG00976460: Added VOLTAGE_SENSOR_ID Enum for Voltage elements.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the function declarations used by the top level
 * driver to do various control and status updating on VOLTAGE SENSOR
 * element objects.
 *-------------------------------------------------------------------------
 */

#ifndef _SESVOLTAGESENSORLOW
#define _SESVOLTAGESENSORLOW

#define UNKNOWN_VOLTAGE_RESULT 0xFFFF
#define THRESHOLD_CONSTANT 200

/*
 * VTMON Voltage sensors enumeration
 */
typedef enum _VTMON_VOLTAGE_SENSOR_ID
{
    VTMON_MAIN_CORE_SUPPLY_800mV = 0x0,
    VTMON_ANALOG_VOLTAGE_SUPPLY_800mV,
    VTMON_IO_VOLTAGE_SUPPLY_1800mV
}VOLTAGE_SENSOR_ID;


/*
* Data structure for context data for voltage sensor element object.
*/
typedef struct _VOLTAGE_SENSOR_CONTEXT_INFO
{
    /*
    * Pointer to monitoring and control data for the element type.
    */
    SES_CONTROL_MONITORING_VOLTAGE_SENSOR MonControlData;
    /*
    * Pointer to the info needed to communicate with ISTWI peripheral.
    */
    SES_COMMUNICATION_PROTOCOL_ISTWI_INFO ISTWICommInfo;
    /*
     * Threshold Values
     */
    U8 LowCritThreshold;
    U8 LowWarnThreshold;
    U8 HighWarnThreshold;
    U8 HighCritThreshold;
    /*
     * Measured Voltage
     */
    U16 MeasuredVoltage;
}VOLTAGE_SENSOR_CONTEXT_INFO,
*PTR_VOLTAGE_SENSOR_CONTEXT_INFO;

/*
* Flag to check ADT initialization completion.
* This flag is shared by the VOLTAGE, COOLING and TEMPERTURE SENSOR drivers.
*/
extern BOOL IsADTInitialized;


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
BOOL
sesVoltageSensorElementMakeContextInfoForElement(
                                            PU8 PtrData,
                                            void **PPtrControlUpdateParam );

/**
 * @Name:   sesVoltageSensorElementInitialize()
 *
 * @Description: The function is called by the SES framework during startup.
 *               The programmer can do all the low level initialization (related
 *               or unrelated to SES) for the element object .
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @return void
 *
 *****************************************************************************/
void sesVoltageSensorElementInitialize( void *PtrCntxtInfo );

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
 *          FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesVoltageSensorEnableElement( void *PtrCntxtInfo );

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
 *          FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesVoltageSensorDisableElement( void *PtrCntxtInfo );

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
BOOL sesVoltageSensorDoNotIdentifyElement( void *PtrCntxtInfo );

/**
 * @Name:   sesVoltageSensorElementCheckForFailure()
 *
 * @Description: The function is called by the SES framework to check for
 *               failure of the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Failure was sensed.
 *          FALSE - Failure was not sensed.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementCheckForFailure( void *PtrCntxtInfo );

/**
 * @Name:   sesVoltageSensorElementCheckSwapping()
 *
 * @Description: The function is called by the SES framework to check if the
 *               element object has been swapped.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Swapping occured.
 *          FALSE - Swapping did not occur.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementCheckSwapping( void *PtrCntxtInfo );

/**
 * @Name:   sesVoltageSensorElementCritConditionExists()
 *
 * @Description: The function is called by the SES framework to check if a
 *               critical condition exists in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Critical condition exists.
 *          FALSE - Critical condition does not exists.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementCritConditionExists( void *PtrCntxtInfo );

/**
 * @Name:   sesVoltageSensorElementNonCritConditionExists()
 *
 * @Description: The function is called by the SES framework to check if a
 *               non-critical condition exists in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Non-Critical condition exists.
 *          FALSE - Non-Critical condition does not exists.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementNonCritConditionExists( void *PtrCntxtInfo );

/**
 * @Name:   sesVoltageSensorElementUnRecovConditionExists()
 *
 * @Description: The function is called by the SES framework to check if a
 *               unrecoverable condition exists in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Non-Critical condition exists.
 *          FALSE - Non-Critical condition does not exists.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementUnRecovConditionExists( void *PtrCntxtInfo );

/**
 * @Name:   sesVoltageSensorElementChkElementInstalled()
 *
 * @Description: The function is called by the SES framework to check if a
 *               element object is installed.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Element object is installed.
 *          FALSE - Element object is not installed.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementChkElementInstalled( void *PtrCntxtInfo );

/**
 * @Name:   sesVoltageSensorElementAvailable()
 *
 * @Description: The function is called by the SES framework to check if element
 *               object is available.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Element object is available.
 *          FALSE - Element object is not available.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementAvailable( void *PtrCntxtInfo );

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
U8 sesVoltageSensorElementGetFailureCode( void *PtrCntxtInfo );

/**
 * @Name:   sesVoltageSensorElementIsFailureSensed()
 *
 * @Description: The function is called by the SES framework to check for
 *               failure of the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Failure was sensed.
 *          FALSE - Failure was not sensed.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementIsFailureSensed( void *PtrCntxtInfo );

/**
 * @Name:   sesVoltageSensorElementIsIdentified()
 *
 * @Description: The function is called by the SES framework to check if element
 *               object is being identified.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Element object is being identified.
 *          FALSE - Element object is not being identified.
 *
 *****************************************************************************/
BOOL sesVoltageSensorElementIsIdentified( void *PtrCntxtInfo );

/**
 * @Name:   sesVoltageSensorTurnOffFailureIndication()
 *
 * @Description: The function is called by the SES framework to turn off the
 *               failure indication of element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 *          FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesVoltageSensorTurnOffFailureIndication( void *PtrCntxtInfo );

/**
 * @Name:   sesVoltageSensorTurnOnFailureIndication()
 *
 * @Description: The function is called by the SES framework to turn on the
 *               failure indication of element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 *          FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesVoltageSensorTurnOnFailureIndication( void *PtrCntxtInfo );

/**
 * @Name:   sesVoltageSensorIdentifyElement()
 *
 * @Description: The function is called by the SES framework to make the element
 *               object identifiable.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 *          FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesVoltageSensorIdentifyElement( void *PtrCntxtInfo );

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
U16 sesVoltageSensorGetVoltage( void *PtrCntxtInfo );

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
 * @retval void.
 *
 *****************************************************************************/
void sesVoltageSensorGetThresholdInData( PU8 PtrThresholdInBuf, void *PtrCntxtInfo );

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
 * @retval void.
 *
 * @note currently implemented as a stub
 *
 *****************************************************************************/
void sesVoltageSensorSetThresholdOutData( PU8 PtrThresholdOutBuf, void *PtrCntxtInfo );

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
BOOL sesVoltageSensorElementIsCriticalOver( void *PtrCntxtInfo );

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
BOOL sesVoltageSensorElementIsCriticalUnder( void *PtrCntxtInfo );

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
BOOL sesVoltageSensorElementIsWarningOver( void *PtrCntxtInfo );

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
BOOL sesVoltageSensorElementIsWarningUnder( void *PtrCntxtInfo );

#endif


