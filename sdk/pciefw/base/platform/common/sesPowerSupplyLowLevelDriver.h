/***************************************************************************
 *                                                                         *
 *  (c) 2008-2015 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesPowerSupplyLowLevelDriver.h
 *          Title:  Declaration of the platform specific low level code
 *                  for SES POWERSUPPLY type element.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 12, 2008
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
 *  This file contains the function declarations used by the top level
 * driver to do various control and status updation on POWERSUPPLY element objects.
 *----------------------------------------------------------------------------
 */
#ifndef _SESPOWERSUPPLYLOW
#define _SESPOWERSUPPLYLOW

/**
 * @Name:   sesPowerSupplyElementMakeContextInfoForElement()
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
 * @return TRUE - Success
 * @return FALSE - Failed to make context info.
 *
 *****************************************************************************/
BOOL sesPowerSupplyElementMakeContextInfoForElement(PU8 PtrData,
                                                   void **PPtrControlUpdateParam);

/**
 * @Name:   sesPowerSupplyElementInitialize()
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
void sesPowerSupplyElementInitialize(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyEnableElement()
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
BOOL sesPowerSupplyEnableElement(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyDisableElement()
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
BOOL sesPowerSupplyDisableElement(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyDoNotIdentifyElement()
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
BOOL sesPowerSupplyDoNotIdentifyElement(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyElementCheckForFailure()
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
BOOL sesPowerSupplyElementCheckForFailure(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyElementCheckSwapping()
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
BOOL sesPowerSupplyElementCheckSwapping(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyElementCritConditionExists()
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
BOOL sesPowerSupplyElementCritConditionExists(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyElementNonCritConditionExists()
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
BOOL sesPowerSupplyElementNonCritConditionExists(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyElementUnRecovConditionExists()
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
BOOL sesPowerSupplyElementUnRecovConditionExists(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyElementChkElementInstalled()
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
BOOL sesPowerSupplyElementChkElementInstalled(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyElementAvailable()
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
BOOL sesPowerSupplyElementAvailable(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyIdentifyElement()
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
BOOL sesPowerSupplyIdentifyElement(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyTurnOnFailureIndication()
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
BOOL sesPowerSupplyTurnOnFailureIndication(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyElementIsIdentified()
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
BOOL sesPowerSupplyElementIsIdentified(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyElementIsFailureSensed()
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
BOOL sesPowerSupplyElementIsFailureSensed(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyElementGetFailureCode()
 *
 * @Description: The function is called by the SES framework to
 *             get the failure code.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval Type U8 failure code.
 *
 *****************************************************************************/
U8 sesPowerSupplyElementGetFailureCode(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyTurnOffFailureIndication()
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
BOOL sesPowerSupplyTurnOffFailureIndication(void *PtrCntxtInfo);


/**
 * @Name:   sesPowerSupplyTurnOff()
 *
 * @Description: The function is called by the SES framework to
 *             turn off element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesPowerSupplyTurnOff(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyTurnOn()
 *
 * @Description: The function is called by the SES framework to
 *             turn on element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesPowerSupplyTurnOn(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyElementTempWarnExist()
 *
 * @Description: The function is called by the SES framework to
 *             check if temp warning exists.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - temp warning exists.
 * @retval FALSE - temp warning does not exists.
 *
 *****************************************************************************/
BOOL sesPowerSupplyElementTempWarnExist(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyElementOverTempFailureOccured()
 *
 * @Description: The function is called by the SES framework to
 *             check over temperature failure indication of
 *             element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Over temperature occured.
 * @retval FALSE - Over temperature did not occur.
 *
 *****************************************************************************/
BOOL sesPowerSupplyElementOverTempFailureOccured(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyElementIsTurnedOn()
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
BOOL sesPowerSupplyElementIsTurnedOn(void *PtrCntxtInfo);


/**
 * @Name:   sesPowerSupplyElementIsOverVoltagePresent()
 *
 * @Description: The function is called by the SES framework to
 *             check if OverVoltage is Present.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - OverVoltage is Present.
 * @retval FALSE - OverVoltage is not Present.
 *
 *****************************************************************************/
BOOL sesPowerSupplyElementIsOverVoltagePresent(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyElementIsUnderVoltagePresent()
 *
 * @Description: The function is called by the SES framework to
 *             check if UnderVoltage is Present.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - UnderVoltage is Present.
 * @retval FALSE - UnderVoltage is not Present.
 *
 *****************************************************************************/
BOOL sesPowerSupplyElementIsUnderVoltagePresent(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyElementIsOverCurrentPresent()
 *
 * @Description: The function is called by the SES framework to
 *             check if OverCurrent is Present.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - OverCurrent is Present.
 * @retval FALSE - OverCurrent is not Present.
 *
 *****************************************************************************/
BOOL sesPowerSupplyElementIsOverCurrentPresent(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyElementIsHotSwapAble()
 *
 * @Description: The function is called by the SES framework to
 *             check for hot swapability.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Hot swability can occur.
 * @retval FALSE - Hot swapability cannot occur.
 *
 *****************************************************************************/
BOOL sesPowerSupplyElementIsHotSwapAble(void *PtrCntxtInfo);

/**
 * @Name:   sesPowerSupplyElementDCFailOccured()
 *
 * @Description: The function is called by the SES framework to
 *             check if a DC failuer has occured.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - DC failure has occured.
 * @retval FALSE - DC failure has not occured.
 *
 *****************************************************************************/
BOOL sesPowerSupplyElementDCFailOccured(void *PtrCntxtInfo);


/**
 * @Name:   sesPowerSupplyElementACFailOccured()
 *
 * @Description: The function is called by the SES framework to
 *             check if a AC failuer has occured.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - AC failure has occured.
 * @retval FALSE - AC failure has not occured.
 *
 *****************************************************************************/
BOOL sesPowerSupplyElementACFailOccured(void *PtrCntxtInfo);


#endif

