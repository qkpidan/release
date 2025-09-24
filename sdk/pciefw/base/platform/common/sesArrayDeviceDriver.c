/***************************************************************************
 *                                                                         *
 *  (c) 2008-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesArrayDeviceDriver.c
 *          Title:  SES low level (platform level) ARRAY DEVICE element
 *                  implementation.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 11, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  12/22/22  KD    DCSG01377105: Update LED state check enhanced to handle backplane
 *                  not enabled scenario 
 *  12/01/21  SR    DCSG01086095: Remove BP module specific conditional compilation
 *  04/15/20  KB    DCSG00137177: Included Backplane API call only when Backplane is enabled
 *  03/25/20  SR    DCSG00086595: The Atlas SDK backplane library is always
 *                  enabled even when the platform disables it
 *  01/06/20  VP    PEXSW-1574: Support more LED states as defined in SES-4
 *  12/15/19  VP    PEXSW-1312: Updates for BP LED API changes
 *  08/14/19  HS    PEXSW-1343: Disable SES query functions for unsupported
 *                  array device element controls[OK, RSVDDEVICE, HOTSPARE]
 *  07/08/19  VP    PEXSW-1306: Update SES query functions for unsupported
 *                  array device element controls.
 *  06/16/19  VP    PEXSW-610:  Add support for Device Off control
 *                  and whether backplane is supported or not for Array Elem.
 *  01/24/19  SRD   PEXSW-508:  Plug-in LED control for SAS override routines
 *                  to interface with backplane led control APIs.
 *  01/22/19  PRV   PEXSW-840: Remove check for bitOrderSelect
 *  05/06/16  BP    SCGCQ01081915: Disabled calls to defunct haliPhy module.
 *  04/26/16  BP    SCGCQ01049484: Updated terminology (phy to port, etc.)
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the low level functions for the ARRAY DEVICE element
 *  objects on the expander evaluation board.
 *-------------------------------------------------------------------------
 */
/* We need to call hal APIs for LED on/off */
#include "haliApi.h"
/*We need to know the SES framework configuration page format*/
#include "sesManufacturingPage.h"
/*
 * We need to know the format of platform specific ARRAY DEVICE element data
 * in manufacturing configuration data.
 */
#include "sesConfigPageStructs.h"
#include "sesArrayDeviceElementLowLevelDriver.h"
/*
 * Low level LED and SGPIO drivers
 */
#include "sesLldLedSgpio.h"
#include "sesDriveDetect.h"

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
extern PTR_SES_OVERALL_ARRAY_DEVICE_INFO gPtrLedPatternMapping;


/*
 * Data structure for context data for array device element object.
 */
typedef struct _ARRAY_DEVICE_CONTEXT_INFO
{
    /*
     * State of HDD: Empty/Present/Missing.
     */
    U32 DriveState;
    /*
     * Port number of PCIe switch associated with array device.
     */
    U8 PortNumber;
    /*
     * Slot Number for the object
     */
    U8 SlotNumber;
    /*
     * Array Device Element Index
     */
    U8 ElementIndex;
    /*
     * Flag indicating if the device was swapped.
     */
    U8 Swap                :1;
    /*
     * Flag indicating if the drive is attached to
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
}ARRAY_DEVICE_CONTEXT_INFO,*PTR_ARRAY_DEVICE_CONTEXT_INFO;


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
 * @note This function has multiple returns.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementMakeContextInfoForElement( PU8  PtrData,
                                                     void **PPtrControlUpdateParam )
{
    static U32 elementCount = 0;    /* used to initialize the element index */
    PTR_ARRAY_DEVICE_CONTEXT_INFO ptrContext = NULL;
    //KAM HALI_PHY_SLOT_DATA phySlotData;
    PTR_SES_MANUF_DEVICE_ARRAY_DEVICE_ELEMENT_OBJECT_DESC_FORMAT
        ptrArrayDeviceDesc =
        ( PTR_SES_MANUF_DEVICE_ARRAY_DEVICE_ELEMENT_OBJECT_DESC_FORMAT )PtrData;
    BPLANE_SLOT_INFO slotInfo;
    BPLANE_STATUS bplStatus;
    ptrContext = ( PTR_ARRAY_DEVICE_CONTEXT_INFO )
                 calloc( 1,sizeof( ARRAY_DEVICE_CONTEXT_INFO ));
    if( ptrContext == NULL )
    {
        return FALSE;
    }

    /*
     * On our platform, there is one port per array device element and the
     * port number is the first byte after the fixed header of the array device
     * element object descriptor.
     * Therefore by incrementing the pointer to the fixed header by 1 we will be
     * pointing to the port number.
     */
    ptrContext->PortNumber = (*((PU8)(ptrArrayDeviceDesc + 1 )));

    ptrContext->ElementIndex = elementCount++;  /* which array device element this is */

    /*
     * Determine if this drive is attached to a supported backplane.
     * If so, use the slot data obtained from the backplane.
     */
    bplStatus = bplaneiGetSlotInfo( ptrContext->PortNumber, &slotInfo );

    if( bplStatus == BPLANE_STATUS_SUCCESS )
    {
        ptrContext->BackplaneSupported = TRUE;

        /* Use the printed enclosure slot number from the backplane. */
        ptrContext->SlotNumber = slotInfo.SlotNumber;

        /* determine slot power control capabilities */
        ptrContext->PowerControlCapable = slotInfo.PowerControlCapable;
    }

    ptrContext->SlotNumber = ptrArrayDeviceDesc->SlotNum;  /* the printed enclosure slot number */

    /*
     * On every invocation of control/status updation function we will make use
     * of information in this pointer.
     */
    *PPtrControlUpdateParam = ptrContext;

    return TRUE;
}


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
BOOL sesArrayDeviceElementInitialize( void * PtrCntxtInfo )
{
    PTR_ARRAY_DEVICE_CONTEXT_INFO ptrContext =
        ( PTR_ARRAY_DEVICE_CONTEXT_INFO )PtrCntxtInfo;

    /*
     * Set initial LED state for locally controlled LEDs.
     */
    sesLedSetBlinkPatternsForCondition(
            gPtrLedPatternMapping->BlinkPatterns.BlinkPatternMapping,
            ptrContext->PortNumber,
            ARRAY_DEVICE_CONDITION_NO_CONDITION );

    ptrContext->DriveState = DRIVE_STATE_NOT_PRESENT;
    ptrContext->Swap = FALSE;
    return TRUE;
}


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
BOOL sesArrayDeviceEnableElement( void * PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return TRUE;
}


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
BOOL sesArrayDeviceDisableElement( void * PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return FALSE;
}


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
BOOL sesArrayDeviceElementShowOK( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_OK_ON);
}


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
BOOL sesArrayDeviceElementTurnOffOK( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_OK_OFF);
}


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
BOOL sesArrayDeviceElementShowReservedDevice( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_RSVD_DEVICE_ON);
}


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
BOOL sesArrayDeviceElementTurnOffReservedDevice( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_RSVD_DEVICE_OFF);
}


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
BOOL sesArrayDeviceElementShowHotSpareIndication( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_HOT_SPARE_ON);
}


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
BOOL sesArrayDeviceElementTurnOffHotSpareIndication( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_HOT_SPARE_OFF);
}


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
BOOL sesArrayDeviceElementShowConsistencyCheckIndication( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_CONS_CHECK_ON);
}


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
BOOL sesArrayDeviceElementTurnOffConsistencyCheckIndication( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_CONS_CHECK_OFF);
}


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
BOOL sesArrayDeviceElementShowInCritArrayIndication( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_CRIT_ARRAY_ON);
}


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
BOOL sesArrayDeviceElementTurnOffInCritArrayIndication( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_CRIT_ARRAY_OFF);
}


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
BOOL sesArrayDeviceElementShowInFailedArrayIndication( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_FAILED_ARRAY_ON);
}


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
BOOL sesArrayDeviceElementTurnOffInFailedArrayIndication( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_FAILED_ARRAY_OFF);
}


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
BOOL sesArrayDeviceElementShowRebuildRemapIndication( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_REBUILD_ON);
}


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
BOOL sesArrayDeviceElementTurnOffRebuildRemapIndication( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_REBUILD_OFF);
}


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
BOOL sesArrayDeviceElementShowRebuildRemapAbortIndication( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_RR_ABORT_ON);
}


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
BOOL sesArrayDeviceElementTurnOffRebuildRemapAbortIndication( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_RR_ABORT_OFF);
}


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
BOOL sesArrayDeviceElementShowActivity( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_ACTIVE_ON);
}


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
BOOL sesArrayDeviceElementDoNotShowActivity( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_ACTIVE_OFF);
}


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
BOOL sesArrayDeviceElementDoNotRemove( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_DNR_ON);
}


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
BOOL sesArrayDeviceElementIndicateMissing( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_MISSING_ON);
}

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
BOOL sesArrayDeviceElementDoNotIndicateMissing( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_MISSING_OFF);
}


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
BOOL sesArrayDeviceElementMakeReadyForInsertion( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_INSERT_ON);
}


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
BOOL sesArrayDeviceElementMakeReadyForRemoval( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_REMOVE_ON);
}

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
BOOL sesArrayDeviceElementRemoveReqNoAction( void *PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_REMOVE_OFF);
}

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
BOOL sesArrayDeviceElementIdentifyElement( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_LOCATE_ON);
}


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
BOOL sesArrayDeviceElementDoNotIdentifyElement( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_LOCATE_OFF);
}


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
BOOL sesArrayDeviceElementIndicateFault( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_FAULT_ON);
}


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
BOOL sesArrayDeviceElementDoNotIndicateFault( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_FAULT_OFF);
}


/**
 * @Name:   sesArrayDeviceElementTurnOff()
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
BOOL sesArrayDeviceElementTurnOff( void * PtrCntxtInfo )
{
    PTR_ARRAY_DEVICE_CONTEXT_INFO ptrContext =
        (PTR_ARRAY_DEVICE_CONTEXT_INFO)PtrCntxtInfo;

    /*
     * If the backplane supports power control on this array device,
     * then DEVICE OFF bit will be implemented.
     */
    if (ptrContext->PowerControlCapable)
    {
        return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                                   BPLANE_LED_STATE_DEVICE_OFF);
    }

    return FALSE;
}


/**
 * @Name:   sesArrayDeviceElementTurnOn()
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
BOOL sesArrayDeviceElementTurnOn( void * PtrCntxtInfo )
{
    PTR_ARRAY_DEVICE_CONTEXT_INFO ptrContext =
        (PTR_ARRAY_DEVICE_CONTEXT_INFO)PtrCntxtInfo;

    /*
     * If the backplane supports power control on this array device,
     * then DEVICE OFF bit will be implemented.
     */
    if (ptrContext->PowerControlCapable)
    {
        return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                                   BPLANE_LED_STATE_DEVICE_ON);
    }

    return FALSE;
}

/**
 * @Name:   sesArrayDeviceElementPrdFailOn()
 *
 * @Description: The function is called by the SES framework to turn on the
 *               element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *s
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesArrayDeviceElementPrdFailOn( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_PRDFAIL_ON);
}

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
BOOL sesArrayDeviceElementPrdFailOff( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_PRDFAIL_OFF);
}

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
BOOL sesArrayDeviceElementRemoveAble( void * PtrCntxtInfo )
{
    return sesArrayElementUpdateLedCachedState(PtrCntxtInfo ,
                                               BPLANE_LED_STATE_DNR_OFF);
}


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
BOOL sesArrayDeviceElementCheckForFailure( void * PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return FALSE;
}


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
BOOL sesArrayDeviceElementCheckSwapping( void * PtrCntxtInfo )
{
    PTR_ARRAY_DEVICE_CONTEXT_INFO ptrContext =
            (PTR_ARRAY_DEVICE_CONTEXT_INFO)PtrCntxtInfo;

    return ptrContext->Swap;
}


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
BOOL sesArrayDeviceElementCritConditionExists( void * PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return FALSE;
}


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
BOOL sesArrayDeviceElementNonCritConditionExists( void * PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return FALSE;
}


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
BOOL sesArrayDeviceElementUnRecovConditionExists( void * PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return FALSE;
}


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
BOOL sesArrayDeviceElementChkElementInstalled( void * PtrCntxtInfo )
{
    BOOL isPresent = FALSE;
    PTR_ARRAY_DEVICE_CONTEXT_INFO ptrContext =
            (PTR_ARRAY_DEVICE_CONTEXT_INFO)PtrCntxtInfo;

    isPresent = sesDetectDrive( ptrContext->PortNumber, ptrContext->ElementIndex  );

    /* Update Drive State and Swap flag in context data.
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
            case DRIVE_STATE_NOT_PRESENT:
                if( isPresent )
                {
                    ptrContext->DriveState = DRIVE_STATE_PRESENT;
                }
                break;
            case DRIVE_STATE_PRESENT:
                if( !isPresent )
                {
                    ptrContext->DriveState = DRIVE_STATE_MISSING;
                }
                break;
            case DRIVE_STATE_MISSING:
                if( isPresent )
                {
                    ptrContext->DriveState = DRIVE_STATE_PRESENT;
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
BOOL sesArrayDeviceElementAvailable( void * PtrCntxtInfo )
{
     /********************************************************************
    *   TODO : Add your code below to override default code             *
    *********************************************************************/
     return TRUE;
}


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
BOOL sesArrayDeviceElementIsFaultSensed( void * PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return FALSE;
}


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
BOOL sesArrayDeviceElementIsReadyForInsertion( void * PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return FALSE;
}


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
BOOL sesArrayDeviceElementIsReadyForRemoval( void * PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/
     return FALSE;
}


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
BOOL sesArrayDeviceElementIsTurnedOff( void *PtrCntxtInfo )
{
    /*********************************************************************
     *   TODO : Add your code below to override default code             *
     *********************************************************************/

    PTR_ARRAY_DEVICE_CONTEXT_INFO ptrContext =
        ( PTR_ARRAY_DEVICE_CONTEXT_INFO )PtrCntxtInfo;
    BOOL driveOff = FALSE;

    if( (ptrContext->BackplaneSupported) && (ptrContext->PowerControlCapable) )
    {
        driveOff = bplaneiIsDeviceOff(ptrContext->PortNumber);
    }
    return( driveOff );
}


/**
 * @Name: sesArrayDeviceElementDisplayCondition( )
 *
 * @Description: This function is called by SES framework every time a highest
 *               priority condition need to be displayed for an element object.
 *
 * @param PtrCntxtInfo - Pointer to context data  for the element object.
 * @param Condition - Highest priority condition which need to be displayed.
 *
 *****************************************************************************/
void sesArrayDeviceElementDisplayCondition( void * PtrCntxtInfo,
           SES_ARRAY_DEVICE_CONDITION Condition )
{
    PTR_ARRAY_DEVICE_CONTEXT_INFO ptrContext =
            ( PTR_ARRAY_DEVICE_CONTEXT_INFO )PtrCntxtInfo;

    sesLedSetBlinkPatternsForCondition(
            gPtrLedPatternMapping->BlinkPatterns.BlinkPatternMapping,
            ptrContext->PortNumber,
            Condition );
}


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
BOOL sesArrayDeviceElementResetSwap( void *PtrCntxtInfo )
{
    PTR_ARRAY_DEVICE_CONTEXT_INFO ptrContext =
            (PTR_ARRAY_DEVICE_CONTEXT_INFO)PtrCntxtInfo;

    ptrContext->Swap = FALSE;

    return TRUE;
}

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
 * @note This function has multiple returns
 *
 *****************************************************************************/
BOOL sesArrayElementUpdateLedCachedState( void * PtrCntxtInfo,
                                          UL64 LedState )
{
    BPLANE_STATUS                 status;
    PTR_ARRAY_DEVICE_CONTEXT_INFO ptrContext = (PTR_ARRAY_DEVICE_CONTEXT_INFO)
                                                     PtrCntxtInfo;

    if( ptrContext == NULL )
    {
        return FALSE;
    }

    status = bplaneiCacheNewLedState(
                 ptrContext->PortNumber,
                 LedState,
                 BPLANE_LED_SOURCE_SES
                 );

    /*
    * In case of direct attached drives and bplane is not enabled,
    * we need to update SES page to reflect appropriate LED status.
    */
    if ((status == BPLANE_STATUS_NOT_ENABLED) ||
        (status == BPLANE_STATUS_UNSUPPORTED) ||
        (status == BPLANE_STATUS_SUCCESS))
    {
        return TRUE;
    }

    return FALSE;
}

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
BOOL sesArrayDeviceElementUsesBackplane( void *PtrCntxtInfo )
{
    PTR_ARRAY_DEVICE_CONTEXT_INFO ptrContext =
            (PTR_ARRAY_DEVICE_CONTEXT_INFO)PtrCntxtInfo;

    return (ptrContext->BackplaneSupported );
}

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
BOOL sesArrayDeviceElementDisplayBackplane( void *PtrCntxtInfo, U32 CntrlStatData )
{
    BOOL retval = FALSE;
    PTR_ARRAY_DEVICE_CONTEXT_INFO ptrContext =
            (PTR_ARRAY_DEVICE_CONTEXT_INFO)PtrCntxtInfo;

    if ( ptrContext->BackplaneSupported )
    {
        /* Write the Led status to the backplane */
        sesArrayElementWriteLedCachedState( PtrCntxtInfo );

        //sesArrayElementSetStatus( PtrContext, CntrlStatData );

        retval = TRUE;
    }

    return (retval);
}

/**
 * @Name:   sesArrayElementSetStatus()
 *
 * @Description: The function writes the specified slot status data to
 *               the specific device slot element on the backplane
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 * @param StatusData   - The SES control data to set.
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
void sesArrayElementSetStatus( void * PtrCntxtInfo, U32 StatusData )
{
    PTR_ARRAY_DEVICE_CONTEXT_INFO ptrContext = (PTR_ARRAY_DEVICE_CONTEXT_INFO)
                                                     PtrCntxtInfo;

    if( ptrContext == NULL )
    {
        return;
    }
    bplaneiSetDeviceSlotStatus( ptrContext->PortNumber, StatusData );
}

/**
 * @Name:   sesArrayElementWriteLedCachedState()
 *
 * @Description: The function write the cached state of LED to the backplane
 *
 * @param PtrCntxtInfo - Pointer to context data for the element object.
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
void sesArrayElementWriteLedCachedState( void * PtrCntxtInfo )
{
    PTR_ARRAY_DEVICE_CONTEXT_INFO ptrContext = (PTR_ARRAY_DEVICE_CONTEXT_INFO)
                                                     PtrCntxtInfo;

    if( ptrContext == NULL )
    {
        return;
    }
    bplaneiApplyNewLedState(ptrContext->PortNumber, BPLANE_LED_SOURCE_SES);
}
