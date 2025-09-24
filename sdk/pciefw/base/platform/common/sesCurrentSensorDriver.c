/***************************************************************************
 *                                                                         *
 *  (c) 2009-2015 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesCurrentSensorDriver.c
 *          Title:  SES low level (platform level) CURRENT SENSOR element
 *                  implementation.
 *     Programmer:  Shashi Ranjan
 *  Creation Date:  May 19, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  12/17/15  BP    SCGCQ00995324: Removed SES_SUPPORT_ #ifdef.
 *  11/20/15  BP    SCGCQ00954322: Updated UNKNOWN to SES_UNKNOWN.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the low level functions for the CURRENT SENSOR
 * element objects on the expander evaluation board.
 *-------------------------------------------------------------------------
 */

/* We need to know the SES framework manufacturing page format */
#include "sesManufacturingPage.h"
/* We need to know the format of monitoring control data
 * and communication protocol info */
#include "sesConfigPageStructs.h"


/**
 * @Name:   sesCurrentSensorElementMakeContextInfoForElement()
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
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesCurrentSensorElementMakeContextInfoForElement( PU8 PtrData,
            void **PPtrControlUpdateParam )
{
    return TRUE;
}


/**
 * @Name:   sesCurrentSensorElementInitialize()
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
void sesCurrentSensorElementInitialize(void *PtrCntxtInfo)
{
    return;
}


/**
 * @Name:   sesCurrentSensorEnableElement()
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
BOOL sesCurrentSensorEnableElement(void *PtrCntxtInfo)
{
    return TRUE;
}


/**
 * @Name:   sesCurrentSensorDisableElement()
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
BOOL sesCurrentSensorDisableElement(void *PtrCntxtInfo)
{
    return TRUE;
}


/**
 * @Name:   sesCurrentSensorDoNotIdentifyElement()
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
BOOL sesCurrentSensorDoNotIdentifyElement(void *PtrCntxtInfo)
{
    return TRUE;
}


/**
 * @Name:   sesCurrentSensorElementCheckForFailure()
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
BOOL sesCurrentSensorElementCheckForFailure(void *PtrCntxtInfo)
{
    return FALSE;
}


/**
 * @Name:   sesCurrentSensorElementCheckSwapping()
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
BOOL sesCurrentSensorElementCheckSwapping(void *PtrCntxtInfo)
{
    return FALSE;
}


/**
 * @Name:   sesCurrentSensorElementCritConditionExists()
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
BOOL sesCurrentSensorElementCritConditionExists(void *PtrCntxtInfo)
{
    return FALSE;
}


/**
 * @Name:   sesCurrentSensorElementNonCritConditionExists()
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
BOOL sesCurrentSensorElementNonCritConditionExists(void *PtrCntxtInfo)
{
    return FALSE;
}


/**
 * @Name:   sesCurrentSensorElementUnRecovConditionExists()
 *
 * @Description: The function is called by the SES framework to
 *             check if a unrecoverable condition exists in the
 *             element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Unrecoverable condition exists.
 * @retval FALSE - Unrecoverable condition does not exist.
 *
 *****************************************************************************/
BOOL sesCurrentSensorElementUnRecovConditionExists(void *PtrCntxtInfo)
{
    return FALSE;
}


/**
 * @Name:   sesCurrentSensorElementChkElementInstalled()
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
BOOL sesCurrentSensorElementChkElementInstalled(void *PtrCntxtInfo)
{
    return TRUE;
}


/**
 * @Name:   sesCurrentSensorElementAvailable()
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
BOOL sesCurrentSensorElementAvailable(void *PtrCntxtInfo)
{
    return TRUE;
}


/**
 * @Name:   sesCurrentSensorElementGetFailureCode()
 *
 * @Description: The function is called by the SES framework to
 *             get the failure code.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @return U8 failure code.
 *
 *****************************************************************************/
U8 sesCurrentSensorElementGetFailureCode(void *PtrCntxtInfo)
{
    return SES_UNKNOWN;
}


/**
 * @Name:   sesCurrentSensorElementIsFailureSensed()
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
BOOL sesCurrentSensorElementIsFailureSensed(void *PtrCntxtInfo)
{
    return FALSE;
}


/**
 * @Name:   sesCurrentSensorElementIsIdentified()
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
BOOL sesCurrentSensorElementIsIdentified(void *PtrCntxtInfo)
{
     return FALSE;
}


/**
 * @Name:   sesCurrentSensorTurnOffFailureIndication()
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
BOOL sesCurrentSensorTurnOffFailureIndication(void *PtrCntxtInfo)
{
    return TRUE;
}


/**
 * @Name:   sesCurrentSensorTurnOnFailureIndication()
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
BOOL sesCurrentSensorTurnOnFailureIndication(void *PtrCntxtInfo)
{
    return TRUE;
}


/**
 * @Name:   sesCurrentSensorIdentifyElement()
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
BOOL sesCurrentSensorIdentifyElement(void *PtrCntxtInfo)
{
    return FALSE;
}


/**
 * @Name:   sesCurrentSensorGetCurrent()
 *
 * @Description: The function is called by the SES framework to
 *             get the current sensed by the current
 *             sensor element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @return U16 Sensed current.
 *
 *****************************************************************************/
U16 sesCurrentSensorGetCurrent( void *PtrCntxtInfo )
{
    /**
     *  A random value 0xFE is returned as sensed current.
     *  This is just a template and logic should be put here
     *  for platform specific current sensing.
     */
    return( 0xFE );
}


/**
 * @Name:   sesCurrentSensorGetThresholdInData()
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
 * @note Currently implemented as a stub
 *
 *****************************************************************************/
void sesCurrentSensorGetThresholdInData( PU8 PtrThresholdInBuf, void *PtrCntxtInfo )
{
    return;
}


/**
 * @Name:   sesCurrentSensorSetThresholdOutData()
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
 * @note Currently implemented as a stub
 *
 *****************************************************************************/
void sesCurrentSensorSetThresholdOutData( PU8 PtrThresholdOutBuf, void *PtrCntxtInfo )
{
    return;
}

