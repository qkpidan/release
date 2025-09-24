/***************************************************************************
 *                                                                         *
 *  (c) 2009-2016 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesEnclosureDriver.h
 *          Title:  Declaration of the platform specific Function prototypes
 *                  for SES ENCLOSURE type element.
 *     Programmer:  Vidyadhar Pinglikar
 *  Creation Date:  Apr 03, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/06/16  BP    SCGCQ01081915: Updated function parameters to code std.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the function declarations used by the Top level
 * driver to do various control and status updation on ENCLOSURE
 * element objects.
 *----------------------------------------------------------------------------
 */
#ifndef _SESENCLOSURELOW
#define _SESENCLOSURELOW


/* Macro Definitions*/
#define SES_ENC_MINUTES_TO_TICKS( minutes )  ( minutes*60*1000 )
#define SES_ENC_TICKS_TO_MINUTES( ticks )    ( ticks/(60000) )
#define SES_ENC_TIMER_INITIAL_TICKS_MIN      0x1
#define SES_ENC_TIMER_INITIAL_TICKS_MAX      0xFFFFFFFF
#define SES_ENC_POWER_CYCLE_REQUEST_START    0x01
#define SES_ENC_POWER_CYCLE_REQUEST_CANCEL   0x02
#define SES_ENC_POWER_CYCLE_MIN_DELAY        0x0
#define SES_ENC_POWER_CYCLE_MAX_DELAY        0x60
/* Function Declarations  */

/**
 * @Name:   sesEnclosureElementMakeContextInfoForElement()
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
 * @return TRUE - On successful operation.
 * @return FALSE - On failure of operation.
 *
 *****************************************************************************/
BOOL sesEnclosureElementMakeContextInfoForElement( PU8 PtrData,
                                                   void **PPtrControlUpdateParam );

/**
 * @Name:   sesEnclosureElementInitialize()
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
void sesEnclosureElementInitialize( void * PtrCntxtInfo );

/**
 * @Name:   sesEnclosureEnableElement()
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
BOOL sesEnclosureEnableElement( void * PtrCntxtInfo );

/**
 * @Name:   sesEnclosureDisableElement()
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
BOOL sesEnclosureDisableElement( void * PtrCntxtInfo );

/**
 * @Name:   sesEnclosureDoNotIdentifyElement()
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
BOOL sesEnclosureDoNotIdentifyElement( void * PtrCntxtInfo );

/**
 * @Name:   sesEnclosureElementCheckForFailure()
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
BOOL sesEnclosureElementCheckForFailure( void * PtrCntxtInfo );

/**
 * @Name:   sesEnclosureElementCheckSwapping()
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
BOOL sesEnclosureElementCheckSwapping( void * PtrCntxtInfo );

/**
 * @Name:   sesEnclosureElementCritConditionExists()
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
BOOL sesEnclosureElementCritConditionExists( void * PtrCntxtInfo );

/**
 * @Name:   sesEnclosureElementNonCritConditionExists()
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
BOOL sesEnclosureElementNonCritConditionExists( void * PtrCntxtInfo );

/**
 * @Name:   sesEnclosureElementUnRecovConditionExists()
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
BOOL sesEnclosureElementUnRecovConditionExists( void * PtrCntxtInfo );

/**
 * @Name:   sesEnclosureElementChkElementInstalled()
 *
 * @Description: The function is called by the SES framework to
 *             check if element object is installed.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Element object is installed.
 * @retval FALSE - Element object is not installed.
 *
 *****************************************************************************/
BOOL sesEnclosureElementChkElementInstalled( void * PtrCntxtInfo );

/**
 * @Name:   sesEnclosureElementAvailable()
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
BOOL sesEnclosureElementAvailable( void * PtrCntxtInfo );

/**
 * @Name:   sesEnclosureElementIsWarningSensed()
 *
 * @Description: The function is called by the SES framework to
 *             check for warning of the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Failure was sensed.
 * @retval FALSE - Failure was not sensed.
 *
 *****************************************************************************/
BOOL sesEnclosureElementIsWarningSensed( void * PtrCntxtInfo );


/**
 * @Name:   sesEnclosureElementIsFailureSensed()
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
BOOL sesEnclosureElementIsFailureSensed( void * PtrCntxtInfo );

/**
 * @Name:   sesEnclosureElementIsIdentified()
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
BOOL sesEnclosureElementIsIdentified( void * PtrCntxtInfo );


/**
 * @Name:   sesEnclosureTurnOffWarningIndication()
 *
 * @Description: The function is called by the SES framework to
 *             turn off the Warning indication of element
 *             object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesEnclosureTurnOffWarningIndication( void * PtrCntxtInfo );

/**
 * @Name:   sesEnclosureTurnOffFailureIndication()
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
BOOL sesEnclosureTurnOffFailureIndication( void * PtrCntxtInfo );

/**
 * @Name:   sesEnclosureTurnOnWarningIndication()
 *
 * @Description: The function is called by the SES framework to
 *             turn on the Warning indication of element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesEnclosureTurnOnWarningIndication( void * PtrCntxtInfo );


/**
 * @Name:   sesEnclosureTurnOnFailureIndication()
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
BOOL sesEnclosureTurnOnFailureIndication( void * PtrCntxtInfo );

/**
 * @Name:   sesEnclosureIdentifyElement()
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
BOOL sesEnclosureIdentifyElement( void * PtrCntxtInfo );

/**
 * @Name: sesEnclosureCancelPowerCycle()
 *
 * @Description: The function is called by the SES framework to
 *             cancle existing scheduled power cycle.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                       object.
 *
 *****************************************************************************/
void sesEnclosureCancelPowerCycle( void * PtrCntxtInfo );

/**
 * @Name: sesEnclosureSchedulePowerCycle()
 *
 * @Description: The function is called by the SES framework to
 *             schedule on power cycle.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                       object.
 * @param PowerCycleDelay - Time Until Power Cycle is initiated.
 * @param PowerOffDuration - Time for which power cycle is scheduled.
 *
 *****************************************************************************/
void sesEnclosureSchedulePowerCycle( void * PtrCntxtInfo, U8 PowerCycleDelay,
                                     U8 PowerOffDuration );

/**
 * @Name: sesEnclosurePowerCycleDelayCb()
 *
 * @Description: This is a callback routine for power cycle delay timer
 *
 * @param CallbackData: Pointer given to Callback routine, a Pointer to context
 *              data for element object is passed.
 *
 ***************************************************************************/
 void sesEnclosurePowerCycleDelayCb ( U32 CallbackData );

/**
 * @Name: sesEnclosureGetTimeUntilPowerCycle()
 *
 * @Description: This is a routine to get time remaining for
 *       power cycle to start.
 *
 * @param PtrCntxtInfo: Pointer to context data for element object.
 * @param PtrRemainingTimeMinutes: Destination for remaining power cycle time.
 *
 *
 * @retval: TRUE - Function Successful in operation.
 * @retval: FALSE - Function Failed in operation.
 *
 **********************************************************************/
BOOL sesEnclosureGetTimeUntilPowerCycle( void * PtrCntxtInfo, PU8 PtrRemainingTimeMinutes );

/**
 * @Name: sesEnclosureGetPowerOffDuration()
 *
 * @Description: This is a routine to get the amount of time
 *       power is schedulled to remain off when power is cycled.
 *
 * @param PtrCntxtInfo: Pointer to context data for element object.
 * @param PtrRqstdPowerOffDuration: Destination for requested power off duration
 *
 **********************************************************************/
void sesEnclosureGetPowerOffDuration( void * PtrCntxtInfo, PU8 PtrRqstdPowerOffDuration );

#endif
