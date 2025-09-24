/***************************************************************************
 *                                                                         *
 *  (c) 2009-2015 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesUpsLowLevelDriver.h
 *          Title:  Declaration of the platform specific low level code
 *                  for SES UPS element.
 *     Programmer:  Tim Johnson
 *  Creation Date:  June 19, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 * This file contains the function declarations used by the top level
 * driver to do various control and status operations for the UPS element.
 *
 * NOTE: There is not a UPS present on the evaluation board. This file
 *       simply provides a shell for a implmenting a UPS element.
 *----------------------------------------------------------------------------
 */
#ifndef _SESUPSLOWLEVELDRIVER
#define _SESUPSLOWLEVELDRIVER

/**
 * @Name:   sesUpsElementMakeContextInfoForElement()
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
 * @retval TRUE - Operation completed successfully.
 * @retval FALSE - Operation failed.
 *
 *****************************************************************************/
BOOL sesUpsElementMakeContextInfoForElement(PU8 PtrData,
                                            void **PPtrControlUpdateParam);

/**
 * @Name:   sesUpsElementInitialize()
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
void sesUpsElementInitialize(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementCheckForFailure()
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
BOOL sesUpsElementCheckForFailure(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementCheckSwapping()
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
BOOL sesUpsElementCheckSwapping(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementCritConditionExists()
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
BOOL sesUpsElementCritConditionExists(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementNonCritConditionExists()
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
BOOL sesUpsElementNonCritConditionExists(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementUnRecovConditionExists()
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
BOOL sesUpsElementUnRecovConditionExists(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementChkElementInstalled()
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
BOOL sesUpsElementChkElementInstalled(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementAvailable()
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
BOOL sesUpsElementAvailable(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementGetFailureCode()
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
U8 sesUpsElementGetFailureCode(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementIsFailureSensed()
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
BOOL sesUpsElementIsFailureSensed(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementIsIdentified()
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
BOOL sesUpsElementIsIdentified(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementBatteryStatus()
 *
 * @Description: The function is called by the SES framework to
 *             get the battery status of the UPS element.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @return U8 The amount of time in minutes that the battery is capable of
 *         providing power. A value of zero indicates an unknown status.
 *
 *****************************************************************************/
U8 sesUpsElementBatteryStatus(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementInterfaceFailure()
 *
 * @Description: The function is called by the SES framework to
 *             get the interface failure status of the UPS element.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Failure condition exists.
 * @retval FALSE - Failure condition does not exist.
 *
 *****************************************************************************/
BOOL sesUpsElementInterfaceFailure(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementUpsWarning()
 *
 * @Description: The function is called by the SES framework to
 *             get the UPS warning status of the UPS element.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Failure condition exists.
 * @retval FALSE - Failure condition does not exist.
 *
 *****************************************************************************/
BOOL sesUpsElementUpsWarning(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementUpsFailure()
 *
 * @Description: The function is called by the SES framework to
 *             get the UPS failure status of the UPS element.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Failure condition exists.
 * @retval FALSE - Failure condition does not exist.
 *
 *****************************************************************************/
BOOL sesUpsElementUpsFailure(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementDcFailure()
 *
 * @Description: The function is called by the SES framework to
 *             get the DC failure status of the UPS element.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Failure condition exists.
 * @retval FALSE - Failure condition does not exist.
 *
 *****************************************************************************/
BOOL sesUpsElementDcFailure(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementAcFailure()
 *
 * @Description: The function is called by the SES framework to
 *             get the AC failure status of the UPS element.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Failure condition exists.
 * @retval FALSE - Failure condition does not exist.
 *
 *****************************************************************************/
BOOL sesUpsElementAcFailure(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementAcQuality()
 *
 * @Description: The function is called by the SES framework to
 *             get the AC quality status of the UPS element.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Failure condition exists.
 * @retval FALSE - Failure condition does not exist.
 *
 *****************************************************************************/
BOOL sesUpsElementAcQuality(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementAcHigh()
 *
 * @Description: The function is called by the SES framework to
 *             get the AC high status of the UPS element.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Failure condition exists.
 * @retval FALSE - Failure condition does not exist.
 *
 *****************************************************************************/
BOOL sesUpsElementAcHigh(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementAcLow()
 *
 * @Description: The function is called by the SES framework to
 *             get the  AC low status of the UPS element.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Failure condition exists.
 * @retval FALSE - Failure condition does not exist.
 *
 *****************************************************************************/
BOOL sesUpsElementAcLow(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementBatteryPredictedFailure()
 *
 * @Description: The function is called by the SES framework to
 *             get the predicted battery failure status of the UPS element.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Failure condition exists.
 * @retval FALSE - Failure condition does not exist.
 *
 *****************************************************************************/
BOOL sesUpsElementBatteryPredictedFailure(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsElementBatteryFailure()
 *
 * @Description: The function is called by the SES framework to
 *             get the battery failure status of the UPS element.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Failure condition exists.
 * @retval FALSE - Failure condition does not exist.
 *
 *****************************************************************************/
BOOL sesUpsElementBatteryFailure(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsEnableElement()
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
BOOL sesUpsEnableElement(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsDisableElement()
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
BOOL sesUpsDisableElement(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsTurnOnFailureIndication()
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
BOOL sesUpsTurnOnFailureIndication(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsTurnOffFailureIndication()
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
BOOL sesUpsTurnOffFailureIndication(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsIdentifyElement()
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
BOOL sesUpsIdentifyElement(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsDoNotIdentifyElement()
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
BOOL sesUpsDoNotIdentifyElement(void *PtrCntxtInfo);

/**
 * @Name:   sesUpsGetThresholdInData()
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
 * @Note - Currently Implemented as stub
 *
 *****************************************************************************/
void sesUpsGetThresholdInData( PU8 PtrThresholdInBuf, void *PtrCntxtInfo );

/**
 * @Name:   sesUpsSetThresholdOutData()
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
 * @Note - Currently Implemented as stub
 *
 *****************************************************************************/
void sesUpsSetThresholdOutData( PU8 PtrThresholdOutBuf, void *PtrCntxtInfo );

#endif

