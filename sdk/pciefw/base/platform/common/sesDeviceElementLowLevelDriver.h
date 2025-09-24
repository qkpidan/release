/***************************************************************************
 *                                                                         *
 *  (c) 2008-2015 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesDeviceElementLowLevelDriver.h
 *          Title:  Declaration of the platform specific low level code
 *                  for SES DEVICE type element.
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
 *  This file contains the function declarations used by the top level driver
 *  to do various control and status updation on DEVICE element objects.
 *----------------------------------------------------------------------------
 */
#ifndef _SESDEVICELOW
#define _SESDEVICELOW

/** Enumeration listing the drive state for SES device element */
typedef enum _SES_DEVICE_DRIVE_STATE
{
    DEVICE_DRIVE_STATE_NOT_PRESENT,
    DEVICE_DRIVE_STATE_PRESENT,
    DEVICE_DRIVE_STATE_MISSING
} SES_DEVICE_DRIVE_STATE;


/**
 * @Name:   sesDeviceElementMakeContextInfoForElement()
 *
 * @Description: The function is called by the SES framework during startup. The
 *               programmer is expected to create a context data for the element
 *               object for which the function is being called and populate the
 *               'PPtrControlUpdateParam' variable. This context data is passed
 *               for all the other control,status update, etc function
 *               invocation on this element object.
 *
 * @param PtrData  Manufacturing data for this element object.
 * @param PPtrControlUpdateParam  Pointer to void pointer which
 *                                has to be populated with the
 *                                context data pointer.
 *
 * @retval #TRUE  Context data creation success.
 * @retval #FALSE  Context data creation failure.
 *
 *****************************************************************************/
BOOL sesDeviceElementMakeContextInfoForElement( PU8 PtrData,
                                                void **PPtrControlUpdateParam );

/**
 * @Name:   sesDeviceElementInitialize()
 *
 * @Description: The function is called by the SES framework during startup. The
 *               programmer can do all the low level initialization (related or
 *               unrelated to SES) for the element object .
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Initialization success.
 * @retval #FALSE  Initialization failure.
 *
 *****************************************************************************/
BOOL sesDeviceElementInitialize( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceEnableElement()
 *
 * @Description: The function is called by the SES framework every time the
 *               disable bit is set as 0 in the element objects control data and
 *               select bit is also set to 1.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Function successful in operation.
 * @retval #FALSE  Function failed in operation.
 *
 *****************************************************************************/
BOOL sesDeviceEnableElement( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceDisableElement()
 *
 * @Description: The function is called by the SES framework every time the
 *               disable bit is set as 1 in the element objects control data and
 *               select bit is also set to 1.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Function successful in operation.
 * @retval #FALSE  Function failed in operation.
 *
 *****************************************************************************/
BOOL sesDeviceDisableElement( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementShowActivity()
 *
 * @Description: The function is called by the SES framework every time activity
 *               has to be displayed for element object.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Function successful in operation.
 * @retval #FALSE  Function failed in operation.
 *
 *****************************************************************************/
BOOL sesDeviceElementShowActivity( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementDoNotShowActivity()
 *
 * @Description: The function is called by the SES framework every time activity
 *               is not to be displayed for element object.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Function successful in operation.
 * @retval #FALSE  Function failed in operation.
 *
 *****************************************************************************/
BOOL sesDeviceElementDoNotShowActivity( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementDoNotRemove()
 *
 * @Description: The function is called by the SES framework to ensure by means
 *               of visual indication, mechanical locks, etc that the element
 *               object is not removed.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Function successful in operation.
 * @retval #FALSE  Function failed in operation.
 *
 *****************************************************************************/
BOOL sesDeviceElementDoNotRemove( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementIndicateMissing()
 *
 * @Description: The function is called by the SES framework to convey by means
 *               of visual indication, buzzer, etc that the element object is
 *               missing.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Function successful in operation.
 * @retval #FALSE  Function failed in operation.
 *
 *****************************************************************************/
BOOL sesDeviceElementIndicateMissing( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementDoNotIndicateMissing()
 *
 * @Description: The function is called by the SES framework to not indicate
 *               that the element object is missing.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Function successful in operation.
 * @retval #FALSE  Function failed in operation.
 *
 *****************************************************************************/
BOOL sesDeviceElementDoNotIndicateMissing( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementMakeReadyForInsertion()
 *
 * @Description: The function is called by the SES framework to make the element
 *               object slot ready for insertion.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Function successful in operation.
 * @retval #FALSE  Function failed in operation.
 *
 *****************************************************************************/
BOOL sesDeviceElementMakeReadyForInsertion( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementMakeReadyForRemoval()
 *
 * @Description: The function is called by the SES framework to make the element
 *               object slot ready for removal.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Function successful in operation.
 * @retval #FALSE  Function failed in operation.
 *
 *****************************************************************************/
BOOL sesDeviceElementMakeReadyForRemoval( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementIdentifyElement()
 *
 * @Description: The function is called by the SES framework to make the element
 *               object identifiable.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Function successful in operation.
 * @retval #FALSE  Function failed in operation.
 *
 *****************************************************************************/
BOOL sesDeviceElementIdentifyElement(void *PtrCntxtInfo);

/**
 * @Name:   sesDeviceElementDoNotIdentifyElement()
 *
 * @Description: The function is called by the SES framework to stop the element
 *               object from being identifiable.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Function successful in operation.
 * @retval #FALSE  Function failed in operation.
 *
 *****************************************************************************/
BOOL sesDeviceElementDoNotIdentifyElement( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementIndicateFault()
 *
 * @Description: The function is called by the SES framework to indicate fault
 *               in the element object.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Function successful in operation.
 * @retval #FALSE  Function failed in operation.
 *
 *****************************************************************************/
BOOL sesDeviceElementIndicateFault( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementDoNotIndicateFault()
 *
 * @Description: The function is called by the SES framework to stop indicating
 *               fault in the element object.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Function successful in operation.
 * @retval #FALSE  Function failed in operation.
 *
 *****************************************************************************/
BOOL sesDeviceElementDoNotIndicateFault( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementTurnOff()
 *
 * @Description: The function is called by the SES framework to turn off the
 *               element object.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Function successful in operation.
 * @retval #FALSE  Function failed in operation.
 *
 *****************************************************************************/
BOOL sesDeviceElementTurnOff( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementTurnOn()
 *
 * @Description: The function is called by the SES framework to turn on the
 *               element object.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Function successful in operation.
 * @retval #FALSE  Function failed in operation.
 *
 *****************************************************************************/
BOOL sesDeviceElementTurnOn( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementRemoveAble()
 *
 * @Description: The function is called by the SES framework to allow removing
 *               of the element object.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Function successful in operation.
 * @retval #FALSE  Function failed in operation.
 *
 *****************************************************************************/
BOOL sesDeviceElementRemoveAble( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementCheckForFailure()
 *
 * @Description: The function is called by the SES framework to check for
 *               failure of the element object.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Failure was sensed.
 * @retval #FALSE  Failure was not sensed.
 *
 *****************************************************************************/
BOOL sesDeviceElementCheckForFailure( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementCheckSwapping()
 *
 * @Description: The function is called by the SES framework to check if the
 *               element object has been swapped.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Swapping occurred.
 * @retval #FALSE  Swapping did not occur.
 *
 *****************************************************************************/
BOOL sesDeviceElementCheckSwapping( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementCritConditionExists()
 *
 * @Description: The function is called by the SES framework to check if a
 *               critical condition exists in the element object.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Critical condition exists.
 * @retval #FALSE  Critical condition does not exists.
 *
 *****************************************************************************/
BOOL sesDeviceElementCritConditionExists( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementNonCritConditionExists()
 *
 * @Description: The function is called by the SES framework to check if a
 *               non-critical condition exists in the element object.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Non-critical condition exists.
 * @retval #FALSE  Non-critical condition does not exists.
 *
 *****************************************************************************/
BOOL sesDeviceElementNonCritConditionExists( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementUnRecovConditionExists()
 *
 * @Description: The function is called by the SES framework to check if a
 *               un-recoverable condition exists in the element object.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Unrecoverable condition exists.
 * @retval #FALSE  Unrecoverable condition does not exists.
 *
 *****************************************************************************/
BOOL sesDeviceElementUnRecovConditionExists( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementChkElementInstalled()
 *
 * @Description: The function is called by the SES framework to check if an
 *               element object is installed.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Element object is installed.
 * @retval #FALSE  Element object is not installed.
 *
 *****************************************************************************/
BOOL sesDeviceElementChkElementInstalled( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementAvailable()
 *
 * @Description: The function is called by the SES framework to check if element
 *               object is available.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Element object is available.
 * @retval #FALSE  Element object is not available.
 *
 *****************************************************************************/
BOOL sesDeviceElementAvailable( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementIsFaultSensed()
 *
 * @Description: The function is called by the SES framework to check if any
 *               fault is sensed.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Element object fault is sensed.
 * @retval #FALSE  Element object fault is not sensed.
 *
 *****************************************************************************/
BOOL sesDeviceElementIsFaultSensed( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementIsReadyForInsertion()
 *
 * @Description: The function is called by the SES framework to check if drive
 *               can be inserted into DEVICE slot.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Drive can be inserted.
 * @retval #FALSE  Drive cannot be inserted.
 *
 *****************************************************************************/
BOOL sesDeviceElementIsReadyForInsertion( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementIsReadyForRemoval()
 *
 * @Description: The function is called by the SES framework to check if drive
 *               can be removed from DEVICE slot.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Drive can be removed.
 * @retval #FALSE  Drive cannot be removed.
 *
 *****************************************************************************/
BOOL sesDeviceElementIsReadyForRemoval( void *PtrCntxtInfo );

/**
 * @Name:   sesDeviceElementIsTurnedOff()
 *
 * @Description: The function is called by the SES framework to check if element
 *               object is turned off.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  Element object is turned off.
 * @retval #FALSE  Element object is not turned off.
 *
 *****************************************************************************/
BOOL sesDeviceElementIsTurnedOff( void *PtrCntxtInfo );

/**
 * @Name: sesDeviceElementDisplayCondition( )
 *
 * @Description: This function is called by SES framework every time a highest
 *               priority condition need to be displayed for an element object
 *
 * @param PtrCntxtInfo  Pointer to context data  for the element object.
 * @param Condition  Highest priority condition which need to be displayed.
 *
 * @return void
 *
 *****************************************************************************/
void sesDeviceElementDisplayCondition( void * PtrCntxtInfo,
        SES_DEVICE_CONDITION Condition );


/**
 * @Name:   sesDeviceElementResetSwap()
 *
 * @Description: The function is called by the SES framework to reset swap bit.
 *
 * @param PtrCntxtInfo  Pointer to context data for the element object.
 *
 * @retval #TRUE  reset swap bit successful.
 * @retval #FALSE  reset swap bit failed.
 *
 *****************************************************************************/
BOOL sesDeviceElementResetSwap( void *PtrCntxtInfo );

#endif
