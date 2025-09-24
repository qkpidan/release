/***************************************************************************
 *                                                                         *
 *  (c) 2008-2015 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesCoolingElementLowLevelDriver.h
 *          Title:  Declaration of the platform specific low level code
 *                  for SES COOLING type element.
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
 * driver to do various control and status updation on COOLING
 * element objects.
 *----------------------------------------------------------------------------
 */
#ifndef _SESCOOLINGLOW
#define _SESCOOLINGLOW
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
 * @retval FALSE - Function failed, memory allocation failed.
 *
 *****************************************************************************/
BOOL sesCoolingElementMakeContextInfoForElement(PU8 PtrData,
                                                void **PPtrControlUpdateParam);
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
 * @return void.
 *
 *****************************************************************************/
void sesCoolingElementInitialize(void *PtrCntxtInfo);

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
BOOL sesCoolingEnableElement(void *PtrCntxtInfo);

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
BOOL sesCoolingDisableElement(void *PtrCntxtInfo);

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
BOOL sesCoolingDoNotIdentifyElement(void *PtrCntxtInfo);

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
BOOL sesCoolingElementCheckForFailure(void *PtrCntxtInfo);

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
BOOL sesCoolingElementCheckSwapping(void *PtrCntxtInfo);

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
BOOL sesCoolingElementCritConditionExists(void *PtrCntxtInfo);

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
BOOL sesCoolingElementNonCritConditionExists(void *PtrCntxtInfo);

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
BOOL sesCoolingElementUnRecovConditionExists(void *PtrCntxtInfo);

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
BOOL sesCoolingElementChkElementInstalled(void *PtrCntxtInfo);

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
BOOL sesCoolingElementAvailable(void *PtrCntxtInfo);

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
U8 sesCoolingElementGetFailureCode(void *PtrCntxtInfo);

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
 * @retval FALSE - Failure was not sensed.
 *
 *****************************************************************************/
BOOL sesCoolingElementIsFailureSensed(void *PtrCntxtInfo);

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
BOOL sesCoolingElementIsHotSwapAble(void *PtrCntxtInfo);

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
BOOL sesCoolingElementIsIdentified(void *PtrCntxtInfo);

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
BOOL sesCoolingElementIsTurnedOn(void *PtrCntxtInfo);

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
 *****************************************************************************/
U8 sesCoolingGetSpeedCode(void *PtrCntxtInfo);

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
U16 sesCoolingGetSpeedRPM(void *PtrCntxtInfo);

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
BOOL sesCoolingIdentifyElement(void *PtrCntxtInfo);

/**
 * @Name:   sesCoolingSetSpeed()
 *
 * @Description: The function is called by the SES framework to
 *             set the Cooling element speed.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 * @param Speed - Fan speed level to set (see ADT_FAN_SPEED_LEVEL).
 *
 * @return void.
 *
 *****************************************************************************/
void sesCoolingSetSpeed(void *PtrCntxtInfo, U8 Speed);

/**
 * @Name:   sesCoolingTurnOff()
 *
 * @Description: The function is called by the SES framework to
 *             turn off the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesCoolingTurnOff(void *PtrCntxtInfo);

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
BOOL sesCoolingTurnOffFailureIndication(void *PtrCntxtInfo);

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
BOOL sesCoolingTurnOn(void *PtrCntxtInfo);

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
BOOL sesCoolingTurnOnFailureIndication(void *PtrCntxtInfo);

#endif
