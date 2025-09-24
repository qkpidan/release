/***************************************************************************
 *                                                                         *
 *  (c) 2008-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesConnectorDriver.c
 *          Title:  SES low level (platform level) CONNECTOR element
 *                  implementation.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Dec 10, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------'
 *  07/03/19  HS    PEXSW-1305: Disable "disable" bit support for Connecter
 *                  element as per SES spec.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the low level functions for the CONNECTOR element
 *  objects on the expander evaluation board.
 *-------------------------------------------------------------------------
 */

#include "haliApi.h"    /*We need to call hal APIs for LED on/off*/

/**
 * @Name:   sesConnectorElementMakeContextInfoForElement()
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
 * @param PtrControlUpdateParam - Pointer to void pointer which
 *                               has to be populated with the
 *                               context data pointer.
 *
 * @return TRUE - Success.
 * @return FALSE - Failed to make context info.
 *
 * @note - Currently implemented as stub.
 *
 *****************************************************************************/
BOOL sesConnectorElementMakeContextInfoForElement( PU8 PtrData,
                                                   void **PtrControlUpdateParam)
{
    return TRUE;
}

/**
 * @Name:   sesConnectorElementInitialize()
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
void sesConnectorElementInitialize(void *PtrCntxtInfo)
{
    return;
}

/**
 * @Name:   sesConnectorEnableElement()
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
 *          FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesConnectorEnableElement(void *PtrCntxtInfo)
{
    return TRUE;
}

/**
 * @Name:   sesConnectorDisableElement()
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
 *          FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesConnectorDisableElement(void *PtrCntxtInfo)
{
    return FALSE;
}

/**
 * @Name:   sesConnectorDoNotIdentifyElement()
 *
 * @Description: The function is called by the SES framework to
 *             stop the element object from being identifiable.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 *          FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesConnectorDoNotIdentifyElement(void *PtrCntxtInfo)
{
    return TRUE;
}

/**
 * @Name:   sesConnectorElementCheckForFailure()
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
BOOL sesConnectorElementCheckForFailure(void *PtrCntxtInfo)
{
    return FALSE;
}

/**
 * @Name:   sesConnectorElementCheckSwapping()
 *
 * @Description: The function is called by the SES framework to
 *             check if the element object has been swapped.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Swapping occured.
 *          FALSE - Swapping did not occur.
 *
 *****************************************************************************/
BOOL sesConnectorElementCheckSwapping(void *PtrCntxtInfo)
{
    return FALSE;
}

/**
 * @Name:   sesConnectorElementCritConditionExists()
 *
 * @Description: The function is called by the SES framework to
 *             check if a critical condition exists in the
 *             element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Critical condition exists.
 *          FALSE - Critical condition does not exists.
 *
 *****************************************************************************/
BOOL sesConnectorElementCritConditionExists(void *PtrCntxtInfo)
{
    return FALSE;
}

/**
 * @Name:   sesConnectorElementNonCritConditionExists()
 *
 * @Description: The function is called by the SES framework to
 *             check if a non-critical condition exists in the
 *             element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Non-Critical condition exists.
 *          FALSE - Non-Critical condition does not exists.
 *
 *****************************************************************************/
BOOL sesConnectorElementNonCritConditionExists(void *PtrCntxtInfo)
{
    return FALSE;
}

/**
 * @Name:   sesConnectorElementUnRecovConditionExists()
 *
 * @Description: The function is called by the SES framework to
 *             check if a unrecoverable condition exists in the
 *             element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Non-Critical condition exists.
 *          FALSE - Non-Critical condition does not exists.
 *
 *****************************************************************************/
BOOL sesConnectorElementUnRecovConditionExists(void *PtrCntxtInfo)
{
    return FALSE;
}

/**
 * @Name:   sesConnectorElementChkElementInstalled()
 *
 * @Description: The function is called by the SES framework to
 *             check if aelement object is installed.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Element object is installed.
 *          FALSE - Element object is not installed.
 *
 *****************************************************************************/
BOOL sesConnectorElementChkElementInstalled(void *PtrCntxtInfo)
{
    return TRUE;
}

/**
 * @Name:   sesConnectorElementAvailable()
 *
 * @Description: The function is called by the SES framework to
 *             check if element object is available.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Element object is available.
 *          FALSE - Element object is not available.
 *
 *****************************************************************************/
BOOL sesConnectorElementAvailable(void *PtrCntxtInfo)
{
    return TRUE;
}

/**
 * @Name:   sesConnectorIdentifyElement()
 *
 * @Description: The function is called by the SES framework to
 *             make the element object identifiable.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 *          FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesConnectorIdentifyElement(void *PtrCntxtInfo)
{
    return FALSE;
}

/**
 * @Name:   sesConnectorTurnOnFailureIndication()
 *
 * @Description: The function is called by the SES framework to
 *             turn on the failure indication of element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 *          FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesConnectorTurnOnFailureIndication(void *PtrCntxtInfo)
{
    return TRUE;
}

/**
 * @Name:   sesConnectorElementIsIdentified()
 *
 * @Description: The function is called by the SES framework to
 *             check if element object is being identified.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Element object is being identified.
 *          FALSE - Element object is not being identified.
 *
 *****************************************************************************/
BOOL sesConnectorElementIsIdentified(void *PtrCntxtInfo)
{
     return FALSE;
}

/**
 * @Name:   sesConnectorElementIsFailureSensed()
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
BOOL sesConnectorElementIsFailureSensed(void *PtrCntxtInfo)
{
    return FALSE;
}

/**
 * @Name:   sesConnectorElementGetFailureCode()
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
U8 sesConnectorElementGetFailureCode(void *PtrCntxtInfo)
{
    return 0;
}

/**
 * @Name:   sesConnectorTurnOffFailureIndication()
 *
 * @Description: The function is called by the SES framework to
 *             turn off the failure indication of element
 *             object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 *          FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesConnectorTurnOffFailureIndication(void *PtrCntxtInfo)
{
    return TRUE;
}





