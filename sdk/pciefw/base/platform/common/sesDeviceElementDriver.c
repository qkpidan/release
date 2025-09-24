/***************************************************************************
 *                                                                         *
 *  (c) 2008-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesDeviceElementDriver.c
 *          Title:  SES low level (platform level) DEVICE element
 *                  implementation.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 11, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  06/16/19  VP    PEXSW-610: Update fields to add Device Off support for ADE
 *  01/22/19  PRV   PEXSW-840: Remove check for bitOrderSelect
 *  08/30/16  KAM   SCGCQ01171343: Removed #if 0 code for haliPhyXXXSlotInformation()
 *  05/06/16  BP    SCGCQ01081915: Disabled calls to defunct haliPhy module.
 *  04/26/16  BP    SCGCQ01049484: Added host visibility via target masking.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the low level functions for the DEVICE element objects
 *  on the expander evaluation board.
 *-------------------------------------------------------------------------
 */

#include "haliApi.h"    /*We need to call hal APIs for LED on/off*/
#include "sesManufacturingPage.h"
#include "sesConfigPageStructs.h"
#include "sesLldLedSgpio.h"

#include "sesDriveDetect.h"

#include "sesDeviceElementLowLevelDriver.h"
/*
 * SES Log Handling
 */
#include "sesLogging.h"

/*
 * The LED patterns for the expander. The pattern data will be supplied as
 * the platform specific data in the manufacturing configuration
 * page. We need to store this pattern and use it every time the LEDs
 * need to be blinked.
 */
extern PTR_SES_OVERALL_DEVICE_INFO gPtrDeviceLedPatternMapping;

/*
 * Data structure for context data for device element object.
 */
typedef struct _DEVICE_CONTEXT_INFO
{
    /*
     * State of HDD: Empty/Present/Missing.
     */
    U32 DriveState;
    /*
     * Port number of expander associated with device.
     */
    U8 PortNumber;
    /*
     * Slot Number for the object
     */
    U8 SlotNumber;
    /*
     * Device Element Index
     */
    U8 ElementIndex;
    /*
     * Flag indicating if the device was swapped.
     */
    U8 Swap                :1;
    /*
     * Flag indicating if the drive is attached to a
     * a supported backplane
     */
    U8 BackplaneSupported  :1;
    /*
     * Flag indicating slot power control capability.
     */
    U8 PowerControlCapable :1;
    /*
     *  Reserved fields for future expansion
     */
    U8 Reserved1           :5;

}DEVICE_CONTEXT_INFO,*PTR_DEVICE_CONTEXT_INFO;


/**
 * @Name:   sesDeviceElementMakeContextInfoForElement()
 *
 * @Description: The function is called by the SES framework during startup. The
 *               programmer is expected to create a context data for the element
 *               object for which the function is being called and populate the
 *               'PPtrControlUpdateParam' variable. This context data is passed
 *               for all the other control, status update, etc. function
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
 * @note This function has multiple returns.
 *
 *****************************************************************************/
BOOL sesDeviceElementMakeContextInfoForElement( PU8 PtrData,
                                                void **PPtrControlUpdateParam )
{
    /* Initialize the element index */
    static U32 elementCount = 0;
    PTR_DEVICE_CONTEXT_INFO ptrContext = NULL;
    PTR_SES_MANUF_DEVICE_ARRAY_DEVICE_ELEMENT_OBJECT_DESC_FORMAT
        ptrDeviceDesc =
        ( PTR_SES_MANUF_DEVICE_ARRAY_DEVICE_ELEMENT_OBJECT_DESC_FORMAT )PtrData;

    ptrContext = ( PTR_DEVICE_CONTEXT_INFO )
                 calloc( 1,sizeof( DEVICE_CONTEXT_INFO ));
    if( ptrContext == NULL )
    {
        return FALSE;
    }

    /* On our platform, there is one port per device element and the
     * port number is the first byte after the fixed header of the device
     * element object descriptor.
     * Therefore by incrementing the pointer to the fixed header by 1 we will be
     * pointing to the port number.
     */
    ptrContext->PortNumber = (*((PU8)(ptrDeviceDesc + 1 )));

    ptrContext->ElementIndex = elementCount++;  /* which device element this is */
    ptrContext->SlotNumber = ptrDeviceDesc->SlotNum;  /* the printed enclosure slot number */

    /*
     * On every invocation of control/status updation function we will make use
     * of information in this pointer.
     */
    *PPtrControlUpdateParam = ptrContext;

    return TRUE;
}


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
BOOL sesDeviceElementInitialize( void *PtrCntxtInfo )
{
    PTR_DEVICE_CONTEXT_INFO ptrContext =
            ( PTR_DEVICE_CONTEXT_INFO )PtrCntxtInfo;

    sesLedSetBlinkPatternsForCondition(
            gPtrDeviceLedPatternMapping->BlinkPatterns.BlinkPatternMapping,
            ptrContext->PortNumber,
            DEVICE_CONDITION_NO_CONDITION );

    ptrContext->DriveState = DEVICE_DRIVE_STATE_NOT_PRESENT;
    ptrContext->Swap = FALSE;
    return TRUE;
}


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
BOOL sesDeviceEnableElement( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return TRUE;
}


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
BOOL sesDeviceDisableElement( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return FALSE;
}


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
BOOL sesDeviceElementShowActivity( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
    return TRUE;
}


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
BOOL sesDeviceElementDoNotShowActivity( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
    return TRUE;
}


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
BOOL sesDeviceElementDoNotRemove( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return TRUE;
}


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
BOOL sesDeviceElementIndicateMissing( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return TRUE;
}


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
BOOL sesDeviceElementDoNotIndicateMissing( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return TRUE;
}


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
BOOL sesDeviceElementMakeReadyForInsertion( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return FALSE;
}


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
BOOL sesDeviceElementMakeReadyForRemoval( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
    return FALSE;
}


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
BOOL sesDeviceElementIdentifyElement( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
    return TRUE;
}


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
BOOL sesDeviceElementDoNotIdentifyElement( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
    return TRUE;
}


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
BOOL sesDeviceElementIndicateFault( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return TRUE;
}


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
BOOL sesDeviceElementDoNotIndicateFault( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
      return TRUE;
}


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
BOOL sesDeviceElementTurnOff( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
    return FALSE;
}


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
BOOL sesDeviceElementTurnOn( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
    return TRUE;
}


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
BOOL sesDeviceElementRemoveAble( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return TRUE;
}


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
BOOL sesDeviceElementCheckForFailure( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
    return FALSE;
}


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
BOOL sesDeviceElementCheckSwapping( void *PtrCntxtInfo )
{
    PTR_DEVICE_CONTEXT_INFO ptrContext =
            (PTR_DEVICE_CONTEXT_INFO)PtrCntxtInfo;

    return ptrContext->Swap;
}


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
BOOL sesDeviceElementCritConditionExists( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
    return FALSE;
}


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
BOOL sesDeviceElementNonCritConditionExists( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code          *
     *********************************************************************/
    return FALSE;
}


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
BOOL sesDeviceElementUnRecovConditionExists( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
    return FALSE;
}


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
BOOL sesDeviceElementChkElementInstalled( void *PtrCntxtInfo )
{
    BOOL isPresent = FALSE;
    PTR_DEVICE_CONTEXT_INFO ptrContext =
        (PTR_DEVICE_CONTEXT_INFO)PtrCntxtInfo;

    isPresent = sesDetectDrive( ptrContext->PortNumber, ptrContext->ElementIndex );

    /*
     * Update Drive State and Swap flag in context data.
     *
     * Only if the swap bit is not already set, we check for drive
     * present and drive state machine to decide if swap bit
     * needs to be set.
     * If swap bit was already set, it can only be reset by the
     * RST SWAP bit in the control diag request.
     *
     * The following possible state transitions are used to decide
     * if a swap has happened.
     *
     * NOT_PRESENT  ->  PRESENT     =  No swap
     * NOT_PRESENT  ->  MISSING     =  Invalid state transition
     * PRESENT      ->  NOT_PRESENT =  Invalid state transition
     * PRESENT      ->  MISSING     =  No swap
     * MISSING      ->  PRESENT     =  swap
     * MISSING      ->  NOT_PRESENT =  Invalid state transition
     */
    if( ptrContext->Swap == FALSE )
    {
        switch( ptrContext->DriveState )
        {
            case DEVICE_DRIVE_STATE_NOT_PRESENT:
                if( isPresent )
                {
                    ptrContext->DriveState = DEVICE_DRIVE_STATE_PRESENT;
                }
                break;
            case DEVICE_DRIVE_STATE_PRESENT:
                if( !isPresent )
                {
                    ptrContext->DriveState = DEVICE_DRIVE_STATE_MISSING;
                }
                break;
            case DEVICE_DRIVE_STATE_MISSING:
                if( isPresent )
                {
                    ptrContext->DriveState = DEVICE_DRIVE_STATE_PRESENT;
                    ptrContext->Swap = TRUE;
                }
                break;
            default:
                break;
        }
    }
    return isPresent;
}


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
BOOL sesDeviceElementAvailable( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
    return TRUE;
}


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
BOOL sesDeviceElementIsFaultSensed( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return FALSE;
}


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
BOOL sesDeviceElementIsReadyForInsertion( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return FALSE;
}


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
BOOL sesDeviceElementIsReadyForRemoval( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return FALSE;
}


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
BOOL sesDeviceElementIsTurnedOff( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return FALSE;
}


/**
 * @Name: sesDeviceElementDisplayCondition( )
 *
 * @Description: This function is called by SES framework every time a highest
 *               priority condition need to be displayed for an element object
 *
 * @param PtrCntxtInfo  Pointer to context data  for the element object.
 * @param Condition  Highest priority condition which need to be displayed.
 *
 *****************************************************************************/
void sesDeviceElementDisplayCondition( void *PtrCntxtInfo,
        SES_DEVICE_CONDITION Condition )
{
    PTR_DEVICE_CONTEXT_INFO ptrContext =
            ( PTR_DEVICE_CONTEXT_INFO )PtrCntxtInfo;

    sesLedSetBlinkPatternsForCondition(
            gPtrDeviceLedPatternMapping->BlinkPatterns.BlinkPatternMapping,
            ptrContext->PortNumber,
            Condition );
}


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
BOOL sesDeviceElementResetSwap( void *PtrCntxtInfo )
{
    PTR_DEVICE_CONTEXT_INFO ptrContext =
        (PTR_DEVICE_CONTEXT_INFO)PtrCntxtInfo;

    ptrContext->Swap = FALSE;

    return TRUE;
}
