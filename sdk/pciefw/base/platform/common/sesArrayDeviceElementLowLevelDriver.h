/***************************************************************************
 *                                                                         *
 *  (c) 2008-2020 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesArrayDeviceElementLowLevelDriver.h
 *          Title:  Declaration of the platform specific low level code
 *                  for SES ARRAY DEVICE type element.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 12, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  01/06/20  VP    PEXSW-1574: Add prototype to query PrdFail support
 *  07/08/19  VP    PEXSW-1306: Add prototype for RemoveReqNoAction
 *  06/16/19  VP    PEXSW-610:  Add function to query backplane support on ADE
 *  01/24/19  SRD   PEXSW-508:  Add SES support routines to interface with
 *                  backplane LED control APIs
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the function declarations used by the top level driver
 *  to do various control and status updation on ARRAY DEVICE element objects.
 *----------------------------------------------------------------------------
 */
#ifndef _SESARRAYDEVICELOW
#define _SESARRAYDEVICELOW

#include "backplaneApi.h"

typedef enum _SES_ARRAYDEVICE_DRIVE_STATE
{
    DRIVE_STATE_NOT_PRESENT,
    DRIVE_STATE_PRESENT,
    DRIVE_STATE_MISSING
} SES_ARRAYDEVICE_DRIVE_STATE;


/**
 * @Name:   sesArrayDeviceElementMakeContextInfoForElement()
 *
 * @Description: The function is called by the SES framework during startup.
 *               The programmer is expected to create a context data for the
 *               element object for which the function is being called and
 *               populate the 'PPtrControlUpdateParam' variable. This context
 *               data is passed for all the other control,status update, etc
 *               function invocation on this element object.
 *
 * @param PtrData - Manufacturing data for this element object.
 * @param PPtrControlUpdateParam - Pointer to void pointer which has to be
 *                                 populated with the context data pointer.
 *
 * @return void.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementMakeContextInfoForElement( PU8 PtrData,
                                                     void **PPtrControlUpdateParam );

/**
 * @Name:   sesArrayDeviceElementInitialize()
 *
 * @Description: The function is called by the SES framework during startup.
 *               The programmer can do all the low level initialization (related
 *               or unrelated to SES) for the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Initialization success.
 * @retval FALSE - Initialization failure.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementInitialize( void * PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceEnableElement()
 *
 * @Description: The function is called by the SES framework every time the
 *               disable bit is set as 0 in the element objects control data and
 *               select bit is also set to 1.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceEnableElement( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceDisableElement()
 *
 * @Description: The function is called by the SES framework every time the
 *               disable bit is set as 1 in the element objects control data and
 *               select bit is also set to 1.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceDisableElement( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementShowOK()
 *
 * @Description: The function is called by the SES framework every time OK has
 *               to be displayed for element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementShowOK( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementTurnOffOK()
 *
 * @Description: The function is called by the SES framework every time OK is
 *               not to be displayed for element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementTurnOffOK( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementShowReservedDevice()
 *
 * @Description: The function is called by the SES framework every time reserved
 *               device has to be displayed for element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementShowReservedDevice( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementTurnOffReservedDevice()
 *
 * @Description: The function is called by the SES framework every time reserved
 *               device is not to be displayed for element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementTurnOffReservedDevice( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementShowHotSpareIndication()
 *
 * @Description: The function is called by the SES framework every time hot
 *               spare has to be displayed for element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementShowHotSpareIndication( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementTurnOffHotSpareIndication()
 *
 * @Description: The function is called by the SES framework every time hot
 *               spare is not to be displayed for element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementTurnOffHotSpareIndication( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementShowConsistencyCheckIndication()
 *
 * @Description: The function is called by the SES framework every time
 *               consistency check has to be displayed for element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementShowConsistencyCheckIndication( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementTurnOffConsistencyCheckIndication()
 *
 * @Description: The function is called by the SES framework every time
 *               consistency check is not to be displayed for element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementTurnOffConsistencyCheckIndication( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementShowInCritArrayIndication()
 *
 * @Description: The function is called by the SES framework every time in
 *               critical array has to be displayed for element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementShowInCritArrayIndication( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementTurnOffInCritArrayIndication()
 *
 * @Description: The function is called by the SES framework every time in
 *               critical array is not to be displayed for element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementTurnOffInCritArrayIndication( void *PtrCntxtInfo );


/**
 * @Name:   sesArrayDeviceElementShowInFailedArrayIndication()
 *
 * @Description: The function is called by the SES framework every time in
 *               failed array has to be displayed for element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementShowInFailedArrayIndication( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementTurnOffInFailedArrayIndication()
 *
 * @Description: The function is called by the SES framework every time in
 *               Failed array is not to be displayed for element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementTurnOffInFailedArrayIndication( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementShowRebuildRemapAbortIndication()
 *
 * @Description: The function is called by the SES framework every time
 *               rebuild/remap Abort has to be displayed for element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementShowRebuildRemapAbortIndication( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementTurnOffRebuildRemapAbortIndication()
 *
 * @Description: The function is called by the SES framework every time
 *               rebuild/remap Abort is not to be displayed for element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementTurnOffRebuildRemapAbortIndication( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementShowActivity()
 *
 * @Description: The function is called by the SES framework every time activity
 *               has to be displayed for element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementShowActivity( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementDoNotShowActivity()
 *
 * @Description: The function is called by the SES framework every time activity
 *               is not to be displayed for element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementDoNotShowActivity( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementDoNotRemove()
 *
 * @Description: The function is called by the SES framework to ensure by means
 *               of visual indication, mechanical locks, etc that the element
 *               object is not removed.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementDoNotRemove( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementIndicateMissing()
 *
 * @Description: The function is called by the SES framework to convey by means
 *               of visual indication, buzzer, etc that the element object is
 *               missing.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementIndicateMissing( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementDoNotIndicateMissing()
 *
 * @Description: The function is called by the SES framework to not indicate
 *               that the element object is missing.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementDoNotIndicateMissing( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementMakeReadyForInsertion()
 *
 * @Description: The function is called by the SES framework to make the element
 *               object slot ready for insertion.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementMakeReadyForInsertion( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementMakeReadyForRemoval()
 *
 * @Description: The function is called by the SES framework to make the element
 *               object slot ready for removal.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementMakeReadyForRemoval( void *PtrCntxtInfo );


/**
 * @Name:   sesArrayDeviceElementRemoveReqNoAction()
 *
 * @Description: The function is called by the SES framework
 *               to notify removal request for the element object,
 *               but specifies that no action is necessary for the removal.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementRemoveReqNoAction( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementIdentifyElement( )
 *
 * @Description: The function is called by the SES framework to make the element
 *               object identifiable.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementIdentifyElement( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementDoNotIdentifyElement()
 *
 * @Description: The function is called by the SES framework to stop the element
 *               object from being identifiable.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementDoNotIdentifyElement( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementIndicateFault()
 *
 * @Description: The function is called by the SES framework to indicate fault
 *               in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementIndicateFault( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementDoNotIndicateFault()
 *
 * @Description: The function is called by the SES framework to stop indicating
 *               fault in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementDoNotIndicateFault( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementTurnOff()
 *
 * @Description: The function is called by the SES framework to turn off the
 *               element object.
 *
 * @params PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementTurnOff( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementTurnOn()
 *
 * @Description: The function is called by sthe SES framework to turn on the
 *               element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementTurnOn( void *PtrCntxtInfo );


/**
 * @Name:   sesArrayDeviceElementPrdFailOn()
 *
 * @Description: The function is called by the SES framework to turn on the
 *               element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementPrdFailOn( void * PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementPrdFailOff()
 *
 * @Description: The function is called by the SES framework to turn off the
 *               element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementPrdFailOff( void * PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementRemoveAble()
 *
 * @Description: The function is called by the SES framework to allow removing
 *               of the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementRemoveAble( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementCheckForFailure()
 *
 * @Description: The function is called by the SES framework to check for
 *               failure of the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Failure was sensed.
 * @retval FALSE - Failure was not sensed.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementCheckForFailure( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementCheckSwapping()
 *
 * @Description: The function is called by the SES framework to check if the
 *               element object has been swapped.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Swapping occurred.
 * @retval FALSE - Swapping did not occur.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementCheckSwapping( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementCritConditionExists()
 *
 * @Description: The function is called by the SES framework to check if a
 *               critical condition exists in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Critical condition exists.
 * @retval FALSE - Critical condition does not exists.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementCritConditionExists( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementNonCritConditionExists()
 *
 * @Description: The function is called by the SES framework to check if a
 *               non-critical condition exists in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Non-critical condition exists.
 * @retval FALSE - Non-critical condition does not exists.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementNonCritConditionExists( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementUnRecovConditionExists()
 *
 * @Description: The function is called by the SES framework to check if a
 *               un-recoverable condition exists in the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Unrecoverable condition exists.
 * @retval FALSE - Unrecoverable condition does not exists.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementUnRecovConditionExists( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementChkElementInstalled()
 *
 * @Description: The function is called by the SES framework to check if an
 *               element object is installed.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Element object is installed.
 * @retval FALSE - Element object is not installed.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementChkElementInstalled( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementAvailable()
 *
 * @Description: The function is called by the SES framework to check if element
 *               object is available.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Element object is available.
 * @retval FALSE - Element object is not available.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementAvailable( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementIsFaultSensed()
 *
 * @Description: The function is called by the SES framework to check if any
 *               fault is sensed.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Element object fault is sensed.
 * @retval FALSE - Element object fault is not sensed.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementIsFaultSensed( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementIsReadyForInsertion()
 *
 * @Description: The function is called by the SES framework to check if drive
 *               can be inserted into ARRAYDEVICE slot.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Drive can be inserted.
 * @retval FALSE - Drive cannot be inserted.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementIsReadyForInsertion( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementIsReadyForRemoval()
 *
 * @Description: The function is called by the SES framework to check if drive
 *               can be removed from ARRAYDEVICE slot.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Drive can be removed.
 * @retval FALSE - Drive cannot be removed.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementIsReadyForRemoval( void * PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementIsTurnedOff()
 *
 * @Description: The function is called by the SES framework to check if element
 *               object is turned off.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Element object is turned off.
 * @retval FALSE - Element object is not turned off.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementIsTurnedOff( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementShowRebuildRemapIndication()
 *
 * @Description: The function is called by the SES framework every time
 *               rebuild/remap has to be displayed for element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementShowRebuildRemapIndication( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementTurnOffRebuildRemapIndication()
 *
 * @Description: The function is called by the SES framework every time
 *               rebuild/remap is not to be displayed for element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementTurnOffRebuildRemapIndication( void *PtrCntxtInfo );

/**
 * @Name: sesArrayDeviceElementDisplayCondition( )
 *
 * @Description: This function is called by SES framework every time a highest
 *               priority condition need to be displayed for an element object.
 *
 * @param PtrCntxtInfo - Pointer to context data  for the element object.
 * @param Condition - Highest priority condition which need to be displayed.
 *
 * @return void
 *
 *****************************************************************************/
void sesArrayDeviceElementDisplayCondition( void * PtrCntxtInfo,
           SES_ARRAY_DEVICE_CONDITION Condition );

/**
 * @Name:   sesArrayDeviceElementResetSwap()
 *
 * @Description: The function is called by the SES framework to reset swap bit.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE - reset swap bit successful.
 * @retval FALSE - reset swap bit failed.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementResetSwap( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayElementUpdateLedCachedState()
 *
 * @Description: The function update the cached state of LED with the current
 *               value
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 * @param LedState     - State of the LED to be set on backplane
 *
 * @retval TRUE  - Successfully able to set the LED on the backplane
 * @retval FALSE - Setting of LED has failed
 *
 *****************************************************************************/
BOOL sesArrayElementUpdateLedCachedState( void * PtrCntxtInfo,
                                          UL64 LedState );

/**
 * @Name:   sesArrayDeviceElementUsesBackplane()
 *
 * @Description: The function is called by the SES framework to check for
 *               backplane support on this device.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @retval TRUE  - Backplane is supported on this device.
 * @retval FALSE - Backplane is not supported on this device.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementUsesBackplane( void *PtrCntxtInfo );

/**
 * @Name:   sesArrayDeviceElementDisplayBackplane()
 *
 * @Description: The function is called by the SES framework to
 *               display the element status on LEDs controlled by
 *               the backplane on this device.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 * @param CntrlStatData - The SES control data to display.
 *
 * @retval TRUE  - Backplane is supported on this device.
 * @retval FALSE - Backplane is not supported on this device.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementDisplayBackplane( void *PtrCntxtInfo, U32 CntrlStatData );

/**
 * @Name:   sesArrayElementWriteLedCachedState()
 *
 * @Description: The function write the cached state of LED to the backplane
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 *****************************************************************************/
void sesArrayElementWriteLedCachedState( void * PtrCntxtInfo );

#endif
