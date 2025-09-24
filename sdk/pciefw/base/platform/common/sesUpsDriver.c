/***************************************************************************
 *                                                                         *
 *  (c) 2009-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesUpsDriver.c
 *          Title:  SES low level (platform level) Uninterruptible Power
 *                  Supply (UPS) element implementation.
 *     Programmer:  Tim Johnson
 *  Creation Date:  June 19, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  07/03/19  HS    PEXSW-1305: Disable "disable" bit support for UPS
 *                  element as per SES spec.
 *  12/17/15  BP    SCGCQ00995324: Removed SES_SUPPORT_ #ifdef.
 *  11/20/15  BP    SCGCQ00954322: Updated UNKNOWN to SES_UNKNOWN.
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
 *-------------------------------------------------------------------------
 */

/* We need to know the SES framework manufacturing page format */
#include "sesManufacturingPage.h"
/* We need to know the format of monitoring control data
 * and communication protocol info */
#include "sesConfigPageStructs.h"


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
                                            void **PPtrControlUpdateParam)
{
    return TRUE;
}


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
 * @retval void.
 *
 *****************************************************************************/
void sesUpsElementInitialize(void *PtrCntxtInfo)
{
    return;
}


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
 *          FALSE - Failure was not sensed.
 *
 *****************************************************************************/
BOOL sesUpsElementCheckForFailure(void *PtrCntxtInfo)
{
    return FALSE;
}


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
BOOL sesUpsElementCheckSwapping(void *PtrCntxtInfo)
{
    return FALSE;
}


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
BOOL sesUpsElementCritConditionExists(void *PtrCntxtInfo)
{
    return FALSE;
}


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
BOOL sesUpsElementNonCritConditionExists(void *PtrCntxtInfo)
{
    return FALSE;
}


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
BOOL sesUpsElementUnRecovConditionExists(void *PtrCntxtInfo)
{
    return FALSE;
}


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
BOOL sesUpsElementChkElementInstalled(void *PtrCntxtInfo)
{
    return TRUE;
}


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
BOOL sesUpsElementAvailable(void *PtrCntxtInfo)
{
    return TRUE;
}


/**
 * @Name:   sesUpsElementGetFailureCode()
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
U8 sesUpsElementGetFailureCode(void *PtrCntxtInfo)
{
    return SES_UNKNOWN;
}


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
BOOL sesUpsElementIsFailureSensed(void *PtrCntxtInfo)
{
    return FALSE;
}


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
BOOL sesUpsElementIsIdentified(void *PtrCntxtInfo)
{
     return FALSE;
}


/**
 * @Name:   sesUpsElementBatteryStatus()
 *
 * @Description: The function is called by the SES framework to
 *             get the battery status of the UPS element.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval U8 The amount of time in minutes that the battery is capable of
 *         providing power. A value of zero indicates an unknown status.
 *
 *****************************************************************************/
U8 sesUpsElementBatteryStatus(void *PtrCntxtInfo)
{
    return 0;
}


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
BOOL sesUpsElementInterfaceFailure(void *PtrCntxtInfo)
{
    return FALSE;
}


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
BOOL sesUpsElementUpsWarning(void *PtrCntxtInfo)
{
    return FALSE;
}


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
BOOL sesUpsElementUpsFailure(void *PtrCntxtInfo)
{
    return FALSE;
}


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
BOOL sesUpsElementDcFailure(void *PtrCntxtInfo)
{
    return FALSE;
}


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
BOOL sesUpsElementAcFailure(void *PtrCntxtInfo)
{
    return FALSE;
}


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
BOOL sesUpsElementAcQuality(void *PtrCntxtInfo)
{
    return FALSE;
}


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
BOOL sesUpsElementAcHigh(void *PtrCntxtInfo)
{
    return FALSE;
}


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
BOOL sesUpsElementAcLow(void *PtrCntxtInfo)
{
    return FALSE;
}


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
BOOL sesUpsElementBatteryPredictedFailure(void *PtrCntxtInfo)
{
    return FALSE;
}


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
BOOL sesUpsElementBatteryFailure(void *PtrCntxtInfo)
{
    return FALSE;
}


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
BOOL sesUpsEnableElement(void *PtrCntxtInfo)
{
    return TRUE;
}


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
BOOL sesUpsDisableElement(void *PtrCntxtInfo)
{
    return FALSE;
}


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
BOOL sesUpsTurnOnFailureIndication(void *PtrCntxtInfo)
{
    return TRUE;
}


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
BOOL sesUpsTurnOffFailureIndication(void *PtrCntxtInfo)
{
    return TRUE;
}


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
BOOL sesUpsIdentifyElement(void *PtrCntxtInfo)
{
    return FALSE;
}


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
BOOL sesUpsDoNotIdentifyElement(void *PtrCntxtInfo)
{
    return TRUE;
}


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
 * @retval void.
 *
 * @note - Currently Implemented as stub
 *
 *****************************************************************************/
void sesUpsGetThresholdInData( PU8 PtrThresholdInBuf, void *PtrCntxtInfo )
{
    return;
}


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
 * @retval void.
 *
 * @note - Currently Implemented as stub
 *
 *****************************************************************************/
void sesUpsSetThresholdOutData( PU8 PtrThresholdOutBuf, void *PtrCntxtInfo )
{
    return;
}

