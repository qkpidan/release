/***************************************************************************
 *                                                                         *
 *  (c) 2008-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesElementTopLevelDriver.c
 *          Title:  SES top level drivers for all supported
 *                  elements type implementation.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 11, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  08/24/22  KD    DCSG01295790: sesGenericStatusUpdateVoltageSensorElement()
 *                  would compare the voltage to threshold value and would
 *                  accordingly set 'warn over', 'warn under', 'critical over'
 *                  or 'critical under' bits.
 *  04/28/22  ASV   DCSG01193945: The actual speed RPM shown for cooling element
 *                  is not correct when speed is set to the highest.
 *  10/26/21  ASV   DCSG01039877: SES page 0x2 reports "Fan at highest speed"
 *                  while fan power down.
 *  01/06/20  VP    PEXSW-1574: Add support for PrdFail LED indication on ADE
 *  12/19/19  VP    PEXSW-1559: Make array device status to CRIT when fault is set
 *  08/21/19  HS    PEXSW-1193: Moved the common status update after the
 *                  temperature is gotten in sesGenericStatusUpdateTempSensorElement.
 *  07/08/19  VP    PEXSW-1306: Added sesArrayDeviceElementRemoveReqNoAction
 *                  to turn off Remove
 *  07/03/19  PRV   PEXSE-1302: Copy updated element status to common status
 *  06/16/19  VP    PEXSW-610: Effect backplane specific LED control only
 *                  if backplane support is registered on the Array Element.
 *  01/24/19  SRD   PEXSW-508: Invoke backplane LED control routines to
 *                  map and effect LED contorl requests from SES for ADE type.
 *  11/02/17  BP    SCGCQ01470849: Deactivated SAS Expander element.
 *  05/23/16  BP    SCGCQ01079106: Renamed function pointer types.
 *  05/06/16  BP    SCGCQ01081915: Updated functions to use SES_ELEMENT_LIST.
 *  04/26/16  BP    SCGCQ01049484: Removed SES_ACCESS_CONTROL.
 *  12/17/15  BP    SCGCQ00995324: Removed SES_SUPPORT_ #ifdefs.
 *  12/09/15  BP    SCGCQ00983750: Updated to use SES_ELEMENT_LIST struct.
 *  11/20/15  BP    SCGCQ00954322: Updated SES status constants with SES_
 *                  prefix. Updated DEVICE to DEVICE_SLOT_ELEMENT.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the top level driver functions for all the supported
 *  element types.
 *  This is the file where the policy of each element types Control, Status
 *  updating, Threshold, etc is to be implemented.
 *-------------------------------------------------------------------------
 */

/* Generic declarations of LSI SES framework */
#include "sesGeneric.h"
/* Platform specific declarations */
#include "sesConfigPageStructs.h"

#include "adt7476A.h"

/* The LED patterns for array device elements. The pattern data will be
 * supplied as the platform specific data in the manufacturing configuration
 * page. We need to store this pattern and use it every time the LEDs
 * need to be blinked.
 */
PTR_SES_OVERALL_ARRAY_DEVICE_INFO gPtrLedPatternMapping = NULL;

/** SES Device element specific LED patterns data */
PTR_SES_OVERALL_DEVICE_INFO gPtrDeviceLedPatternMapping = NULL;

/* Information stored for priority display of Led indicators for
 * Array Device conditions.
 */
static SES_ARRAY_DEVICE_PRIORITY_DISPLAY_INFO sArrayDevicePriorityDisplay;
/*
 * Information stored for priority display of Led indicators for
 * Device element conditions.
 */
static SES_DEVICE_PRIORITY_DISPLAY_INFO sDevicePriorityDisplay;

/* Function pointer used by every SES element to give common status
 * bit information
 */
typedef BOOL ( *PTR_SES_STATUS_UPDATE_FUNC )( void * );
/* Function pointer used by every SES element to perform on common control
 * bit such as DISABLE
 */
typedef BOOL ( *PTR_SES_COMMON_CTRL_FUNC )( void * );

#include "sesArrayDeviceElementLowLevelDriver.h"
#include "sesDeviceElementLowLevelDriver.h"
#include "sesPowerSupplyLowLevelDriver.h"
#include "sesCoolingElementLowLevelDriver.h"
#include "sesTemperatureSensorLowLevelDriver.h"
#include "sesCurrentSensorLowLevelDriver.h"
#include "sesUpsLowLevelDriver.h"
#include "sesConnectorElementLowLevelDriver.h"
#include "sesEnclosureDriver.h"
#include "sesVoltageSensorLowLevelDriver.h"


/* Minimum temperature that can be reported in SES temperature sensor element status */
#define SES_TEMPERATURE_SENSOR_MIN_READING            (-19)

/* Maximum temperature that can be reported in SES temperature sensor element status */
#define SES_TEMPERATURE_SENSOR_MAX_READING            (235)


 /**
 * @Name:  sesGenericDoElementCommonStatusUpdate()
 *
 * @Description: This function is called in context of the
 *             status updation thread for elements that are
 *             classified as 'Generic' in the
 *             LSI SES framework. Function pointers to
 *             check various states corresponding to the generic
 *             status header are passed to the function.
 *
 * @param PtrElem - The pointer to the element object
 *                  whose status update is in progress.
 *
 * @param PtrSESElementCheckForFailurePrediction - Function
 *            pointer implementing platform dependent
 *            logic to check failure prediction for element object.
 *
 * @param PtrSESElementCheckSwapping - Function pointer
 *            implementing platform dependent logic to check
 *            swapping of element object.
 *
 * @param PtrSESElementCritConditionExists - Function pointer
 *            implementing platform dependent logic to check
 *            critical condition in element object.
 *
 * @param PtrSESElementNonCritConditionExists - Function pointer
 *            implementing platform dependent logic to check
 *            non critical condition in element object.
 *
 * @param PtrSESElementUnRecovConditionExists - Function pointer
 *            implementing platform dependent logic to check
 *            unrecoverable condition in element object.
 *
 * @param PtrSESElementChkElementInstalled - Function pointer
 *            implementing platform dependent logic to check
 *            if element object is installed.
 *
 * @param PtrSESElementAvailable - Function pointer implementing
 *            platform dependent logic to check availability of
 *            element object.
 *
 * @param PtrSESProcess - SES Process descriptor.
 *
 * @note - SendBroadcaseSES bit is set to one to indicate that switch is
 * generating a SES broadcast to report any undesirable condition found during
 * SES status update for any element in the SES subsystem.
 *
 *****************************************************************************/
static void sesGenericDoElementCommonStatusUpdate(
               PTR_SES_ELEMENT_LIST PtrElem,
               PTR_SES_STATUS_UPDATE_FUNC PtrSESElementCheckForFailurePrediction,
               PTR_SES_STATUS_UPDATE_FUNC PtrSESElementCheckSwapping,
               PTR_SES_STATUS_UPDATE_FUNC PtrSESElementCritConditionExists,
               PTR_SES_STATUS_UPDATE_FUNC PtrSESElementNonCritConditionExists,
               PTR_SES_STATUS_UPDATE_FUNC PtrSESElementUnRecovConditionExists,
               PTR_SES_STATUS_UPDATE_FUNC PtrSESElementChkElementInstalled,
               PTR_SES_STATUS_UPDATE_FUNC PtrSESElementAvailable,
               PTR_SES_PROCESS_DESC PtrSESProcess )
{
    /*********************************************************************
     *   TODO : Add your code below to implement policy                  *
     *********************************************************************/
    PTR_SES_PROCESS_DESC ptrSESProcess = PtrSESProcess;

    /*
     * Check if failure is being predicted.
     */
    if( PtrSESElementCheckForFailurePrediction(
            PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        if( PtrElem->CommonStatusBits.PrdFail != 1 )
        {
            sesSetINFOBit( PtrSESProcess );
            PtrElem->CommonStatusBits.PrdFail = 1;
            /*BROADCAST*/
            ptrSESProcess->SendBroadCastSES = TRUE;
        }
    }

    /*
     * Check if swapping has occurred
     */
    if( PtrSESElementCheckSwapping( PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        sesSetINFOBit( PtrSESProcess );
        PtrElem->CommonStatusBits.Swap = 1;
    }
    /* One time execute Do while loop used to allow break
     * when broadcast condition found.
     */
    do
    {
        /*
         * Check critical condition in element
         */
        if( PtrSESElementCritConditionExists(
                PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            if( PtrElem->CommonStatusBits.ElemStatCode != SES_CRITICAL )
            {
                sesSetCRITBit( PtrSESProcess );
                PtrElem->CommonStatusBits.ElemStatCode = SES_CRITICAL;
                /*BROADCAST*/
                ptrSESProcess->SendBroadCastSES = TRUE;
            }
            break;
        }

        /* Check non critical condition in element */
        if( PtrSESElementNonCritConditionExists(
                PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            if( PtrElem->CommonStatusBits.ElemStatCode != SES_NON_CRITICAL )
            {
                sesSetNONCRITBit( PtrSESProcess );
                PtrElem->CommonStatusBits.ElemStatCode = SES_NON_CRITICAL;
                /*BROADCAST*/
                ptrSESProcess->SendBroadCastSES = TRUE;
            }
            break;
        }

        /* Check un-recoverable condition */
        if( PtrSESElementUnRecovConditionExists(
                PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            if( PtrElem->CommonStatusBits.ElemStatCode != SES_UNRECOVERABLE )
            {
                sesSetUNRECOVBit( PtrSESProcess );
                PtrElem->CommonStatusBits.ElemStatCode = SES_UNRECOVERABLE;
                /*BROADCAST*/
                ptrSESProcess->SendBroadCastSES = TRUE;
            }
            break;
        }

        /* Check if element installed */
        if( PtrSESElementChkElementInstalled(
                PtrElem->PtrControlUpdateParam ) == FALSE )
        {
            if( ( PtrElem->CommonStatusBits.ElemStatCode & SES_NOT_INSTALLED )
                    != SES_NOT_INSTALLED )
            {
                sesSetINFOBit( PtrSESProcess );
                PtrElem->CommonStatusBits.ElemStatCode = SES_NOT_INSTALLED;
                /*BROADCAST*/
                ptrSESProcess->SendBroadCastSES = TRUE;
            }
            break;
        }

        /* todo implement Unknown status, some doubts */

        /* Check if element is available */
        if( PtrSESElementAvailable(
                PtrElem->PtrControlUpdateParam ) == FALSE )
        {
            if( ( PtrElem->CommonStatusBits.ElemStatCode & SES_NOT_AVAILABLE )
                    != SES_NOT_AVAILABLE )
            {
                sesSetINFOBit( PtrSESProcess );
                PtrElem->CommonStatusBits.ElemStatCode = SES_NOT_AVAILABLE;
                /*BROADCAST*/
                ptrSESProcess->SendBroadCastSES = TRUE;
            }
            break;
        }

        if( PtrElem->CommonStatusBits.ElemStatCode != SES_OK )
        {
            sesSetINFOBit( PtrSESProcess );
            PtrElem->CommonStatusBits.ElemStatCode = SES_OK;
            /*BROADCAST*/
            ptrSESProcess->SendBroadCastSES = TRUE;
            break;
        }
        /*
         * Do while(0) allows us to 'break' in above code.
         */
    } while( 0 );
}


/**
 * @Name:  sesGenericHandleCommonControl()
 *
 * @Description: This function is called in context of the SSP
 *             Target thread handling control page write for
 *             elements that are classified as 'Generic' in the
 *             LSI SES framework. Function pointers to do
 *             various control actions corresponding to the
 *             generic control header are passed to the
 *             function.
 *
 * @param PtrCommonCntrl - The control data for the element
 *                       object.
 * @param PtrElem - The pointer to the element object
 *                instance.
 * @param PtrSESEnableElement - Pointer to function implementing
 *                            logic to enable the element.
 * @param PtrSESDisableElement - Pointer to function implementing
 *                            logic to disable the element.
 * @param PtrSESResetSwap - Pointer to function implementing
 *                            logic to reset swap bit.
 *
 *****************************************************************************/
static void sesGenericHandleCommonControl(PTR_SES_ELEMENT_CONTROL_DATA PtrCommonCntrl,
                                          PTR_SES_ELEMENT_LIST PtrElem,
                                          PTR_SES_COMMON_CTRL_FUNC PtrSESEnableElement,
                                          PTR_SES_COMMON_CTRL_FUNC PtrSESDisableElement,
                                          PTR_SES_COMMON_CTRL_FUNC PtrSESResetSwap )
{
    /*********************************************************************
     *   TODO : Add your code below to implement policy                  *
     *********************************************************************/

    /* A RST SWAP ( reset swap) bit set to one specifies that the enclosure services process
     * set the SWAP bit to zero in the status field one time, if the SWAP bit is set to one.
     * A RST SWAP bit set to zero specifies that the enclosure services process shall not change
     * the SWAP bit.
     */
    if( PtrElem->CommonStatusBits.Swap == 1 &&
        PtrCommonCntrl->CommonCntrl.RstSwp == 1 )
    {
        PtrElem->CommonStatusBits.Swap = 0;
        if( PtrSESResetSwap != NULL )
        {
            PtrSESResetSwap(PtrElem->PtrControlUpdateParam);
        }
    }
    /*
     * A DISABLE bit set to one specifies that the enclosure services process
     * shall disable the element. A DISABLE bit set to zero specifies that the
     * enclosure services shall allow normal operation of the element to resume.
     */
    if( PtrCommonCntrl->CommonCntrl.Disable == 1 )
    {
        if( PtrElem->CommonStatusBits.Disabled != 1 )
        {
            /*
             * Disable element.
             */
            if( (PtrSESDisableElement != NULL) &&
                ( PtrSESDisableElement( PtrElem->PtrControlUpdateParam )
                    == TRUE ))
            {
                /*
                 * Make DISABLE bit as 1 in status bits.
                 */
                PtrElem->CommonStatusBits.Disabled = 1;
            }
        }
    }
    else
    {
        if( PtrElem->CommonStatusBits.Disabled == 1 )
        {
            /*
             * Enable element.
             */
            if( (PtrSESEnableElement != NULL) &&
                ( PtrSESEnableElement(PtrElem->PtrControlUpdateParam )
                    == TRUE ))
            {
                /*
                 * Make DISABLE bit as 0 in status bits.
                 */
                PtrElem->CommonStatusBits.Disabled = 0;
            }
        }
    }
    /*
     * A PRDFAIL (predicted failure) bit set to one specifies that the enclosure services
     * process turn on the predicted failure state indicator for the element. A PRDFAIL
     * bit set to zero specifies that the enclosure services process turn off the predicted
     * failure state indicator for the element.
     */
    if( PtrCommonCntrl->CommonCntrl.PrdFail == 1 )
    {
        PtrElem->CommonStatusBits.PrdFail = 1;
    }
    else
    {
        PtrElem->CommonStatusBits.PrdFail = 0;
    }
}


/**
 * @Name:   sesPreparePrioritizedConditionIndex()
 * @Description: This function prioritizes the conditions from priorities given
 *               in the ses config page and prepares the array of indexes for
 *               prioritized conditions.
 *
 * @param PtrCondPriorities  Pointer to array of condition priorities as input
 *                           which need to be sorted
 * @param PtrCondPriorityIndex  Pointer to array of indexes which need to be
 *                              prepared for prioritized conditions as output.
 * @param MaxSize  maximum number of available conditions for an element.
 *
 *****************************************************************************/
void sesPreparePrioritizedConditionIndex( PU8 PtrCondPriorities,
           PU8 PtrCondPriorityIndex, U8 MaxSize )
{
    U8 index;
    U8 count;
    U8 swap;

    /* Perform sanity Check */
    if( PtrCondPriorities == NULL || PtrCondPriorityIndex == NULL )
    {
        /* Sanity Check failed, return */
        return;
    }
    /* Apply the sort for the conditions based on priority.
     * Lower value corresponds to higher priority.
     * Its one time sort carried during initialization of
     * element.
     */
    for( index = 0; index < MaxSize - 1; index++ )
    {
        for ( count = index + 1 ; count < MaxSize ; count++ )
        {
            if( PtrCondPriorities[index] > PtrCondPriorities[count] )
            {
                swap = PtrCondPriorities[index];
                PtrCondPriorities[index] = PtrCondPriorities[count];
                PtrCondPriorities[count] = swap;
                /* Modify the priority index array when change in
                 * priority found.
                 */
                swap = PtrCondPriorityIndex[index];
                PtrCondPriorityIndex[index] = PtrCondPriorityIndex[count];
                PtrCondPriorityIndex[count] = swap;
            }
        }
    }
}


/**
 * @Name: sesCheckDeviceOverrideForDisplayCondition()
 * @Description: For a given control page request this function checks
 *               the current condition code with previously displayed
 *               conditions for display override.
 *
 * @param  PtrCurDisplayConditions - Pointer to array of already displayed
 *                                   conditions with which current condition to
 *                                   be checked for override.
 *
 * @param  DisplayCounter - Counter for the number of conditions
 *                          displayed for current control request.
 *
 * @param  CurCondition - Condition to be checked for override.
 *
 * @retval #TRUE - No override found.
 * @retval #FALSE - Override found.
 *
 *****************************************************************************/
BOOL sesCheckDeviceOverrideForDisplayCondition( PU8 PtrCurDisplayConditions,
           U8 DisplayCounter, U8 CurCondition )
{
    U8 counter;
    U8 index;
    U8 compareCondition;
    BOOL retStatus = TRUE;

    /* Perform sanity Check */
    if( PtrCurDisplayConditions != NULL )
    {
        for( counter = 0; counter < DisplayCounter; counter++ )
        {
            /* This is to check if the current display condition
             * overrides with already displayed conditions for current control
             * request
             */
            compareCondition = PtrCurDisplayConditions[counter];
            for( index = 0; index < 3; index++ )
            {
                /* check the three condition codes for a display condition
                 * when both the codes are other than 0xFF,
                 * it indicates override
                 */
                U8 curCode;
                U8 compareCode;

                curCode = gPtrDeviceLedPatternMapping->BlinkPatterns.Bytes[CurCondition].Byte[index];

                compareCode = gPtrDeviceLedPatternMapping->BlinkPatterns.Bytes[compareCondition].Byte[index];

                if( ( compareCode != SES_BLINK_PATTERN_DONT_CARE ) &&
                    ( curCode != SES_BLINK_PATTERN_DONT_CARE ) &&
                    ( curCode != compareCode )  )
                {
                    retStatus = FALSE;
                    break;
                }
            }
        }
    }
    return retStatus;
}


/**
 * @Name: sesDevicePriorityConditionDisplay()
 * @Description: This function is used to display maximum possible
 *               set conditions for a given control page request.
 *
 * @param  PtrContextInfo - Pointer to context info structure
 *                          for low level driver.
 * @param  PtrCondStatus - Pointer to Array of status info for all the
 *                         conditions for a given control page request.
 * @param  PtrCondPriorityIndex - Pointer to array of indexes for
 *                                prioritized conditions.
 *
 *****************************************************************************/
void sesDevicePriorityConditionDisplay( void * PtrContextInfo,
                                        PU8 PtrCondStatus,
                                        PU8 PtrCondPriorityIndex )
{
    U8 counter;
    U8 curCondition;
    U8 displayCounter = 0;
    BOOL retStatus;
    U8 curDisplayCondArray[ SES_DEVICE_MAX_CONDITIONS - 1 ] = {0};

    /* Perform sanity Check */
    if( PtrContextInfo == NULL || PtrCondStatus == NULL
        || PtrCondPriorityIndex == NULL )
    {
        /* Sanity Check failed, return */
        return;
    }

    /* Initialize the display to NO_COND before displaying the prioritized status */
    sesDeviceElementDisplayCondition( PtrContextInfo,
            ( SES_DEVICE_CONDITION )DEVICE_CONDITION_NO_CONDITION );

    for( counter = 0; counter < SES_DEVICE_MAX_CONDITIONS; counter++ )
    {
        /* curCondition which is used by PtrCondStatus to start checking from
         * highest Priority Condition.
         */
        curCondition = PtrCondPriorityIndex[counter];
        if( PtrCondStatus[curCondition] == TRUE )
        {
            /* Condition is set through current control page request */
            retStatus = sesCheckDeviceOverrideForDisplayCondition(
                    &curDisplayCondArray[0], displayCounter, curCondition);
            if( retStatus == TRUE )
            {
                /* Override not found and condition can displayed */
                displayCounter++;

                sesDeviceElementDisplayCondition( PtrContextInfo,
                        ( SES_DEVICE_CONDITION )curCondition );
                /* Update curDisplayCond for override check */
                curDisplayCondArray[ displayCounter - 1 ] = curCondition;
            }
        }
    }
}


/*
 * Device element top level driver
 */

/**
 * @Name:  sesGenericInitializeDeviceElement()
 *
 * @Description: The top level driver for DEVICE type's 'Initialize' function.
 *               The function implements logic to do SES related initializations
 *               and creating the context data for the element object.
 *               The function is called for each of the DEVICE element objects.
 *
 * @param PtrData - The manufacturing configuration data for this element object.
 * @param PtrElem - The element object instance.
 *
 * @retval #SES_PARSER_NO_MEM - Unable to make context info
 * @retval #SES_PARSER_SUCCESS - Successful initialization.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeDeviceElement( PU8 PtrData,
                                                     PTR_SES_ELEMENT_LIST PtrElem )
{
    /*********************************************************************
     *   TODO : Add your code below to implement policy                  *
     *********************************************************************/
    BOOL status;

    PtrElem->CommonStatusBits.ElemStatCode = SES_OK;

    /* Prepare the parameter that will be passed to low level drivers
     * every time a control or status update is done on this element */
    status = sesDeviceElementMakeContextInfoForElement( PtrData,
            &PtrElem->PtrControlUpdateParam );
    if( status == FALSE )
    {
        return SES_PARSER_NO_MEM;
    }
    /* Call low level initialize function.  */
    sesDeviceElementInitialize( PtrElem->PtrControlUpdateParam );
    return SES_PARSER_SUCCESS;
}


/**
 * @Name:  sesGenericControlDeviceElement()
 *
 * @Description: The top level driver for DEVICE type's 'Control' function. The
 *               function implements logic to do SES control for an element
 *               object. The function is called for each of the DEVICE element
 *               objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object send by
 *                        initiator.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericControlDeviceElement( U32 CntrlStatData,
                                     PTR_SES_ELEMENT_LIST PtrElem )
{
    /*********************************************************************
     *   TODO : Add your code below to implement policy                  *
     *********************************************************************/
    PTR_SES_DEVICE_CONTROL_DATA ptrCntrlData =
        ( PTR_SES_DEVICE_CONTROL_DATA )&CntrlStatData;
    PTR_SES_DEVICE_ELEMENT ptrDeviceDesc = PtrElem->PtrElemDesc;

    /* Reset all the condition status bits to zero for priority display. */
    memset( &sDevicePriorityDisplay.CondStatus[0], 0,
             SES_DEVICE_MAX_CONDITIONS );
    /* The common control fields are handled. */
    sesGenericHandleCommonControl( (PTR_SES_ELEMENT_CONTROL_DATA)ptrCntrlData,
                                   PtrElem,
                                   sesDeviceEnableElement,
                                   sesDeviceDisableElement,
                                   sesDeviceElementResetSwap );
    /* The RQST ACTIVE (request device activity indication) bit has no effect if
     * the enclosure provides no visual activity indication. The RQST ACTIVE bit
     * may be set to one by the application client to cause a visual indication
     * that the device is active. The enclosure services process shall sustain
     * the active condition of the visual indicator for at least 0.5 seconds.
     * NOTE 11 - To maintain the active indication asserted (if present), the
     * application client sets the bit to one at least once every 0.5 seconds. */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstActive == 1 )
    {
        sesDeviceElementShowActivity( PtrElem->PtrControlUpdateParam );
        sDevicePriorityDisplay.CondStatus[DEVICE_CONDITION_RQST_ACTIVE] = TRUE;
    }
    else
    {
        sesDeviceElementDoNotShowActivity( PtrElem->PtrControlUpdateParam );
        sDevicePriorityDisplay.CondStatus[DEVICE_CONDITION_RQST_ACTIVE] = FALSE;
    }
    /*
     * A DO NOT REMOVE bit set to one specifies that the device not be removed. A DO NOT REMOVE
     * bit set to zero specifies that the device may be removed. The DO NOT REMOVE bit may control
     * mechanical interlocks or visual indications that the device should not be removed.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.DoNotRemove == 1 )
    {
        if( sesDeviceElementDoNotRemove( PtrElem->PtrControlUpdateParam )
                == TRUE )
        {
            sDevicePriorityDisplay.CondStatus[DEVICE_CONDITION_RQST_DO_NOT_REMOVE] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.DontRmv = 1;
        }
    }
    else
    {
        if( sesDeviceElementRemoveAble(PtrElem->PtrControlUpdateParam) == TRUE )
        {
            sDevicePriorityDisplay.CondStatus[DEVICE_CONDITION_RQST_DO_NOT_REMOVE] = FALSE;
            ptrDeviceDesc->ElementSpecificStatBits.DontRmv = 0;
        }
    }
    /*
     * A RQST MISSING (request device missing indication) bit set to one specifies that the device
     * slot be identified by a visual indication that a previously present device is missing
     * (e.g., has been removed). A RQST MISSING bit set to zero specifies that the device missing
     * indication shall be cleared.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstMissing == 1 )
    {
        sesDeviceElementIndicateMissing( PtrElem->PtrControlUpdateParam );
        sDevicePriorityDisplay.CondStatus[DEVICE_CONDITION_RQST_MISSING] = TRUE;
    }
    else
    {
        sesDeviceElementDoNotIndicateMissing( PtrElem->PtrControlUpdateParam );
        sDevicePriorityDisplay.CondStatus[DEVICE_CONDITION_RQST_MISSING] = FALSE;
    }
    /*
     * A RQST INSERT (request insert) bit set to one specifies that the device slot be prepared
     * for the insertion of a device. A RQST INSERT bit set to zero specifies that the device slot
     * take no action to prepare for the insertion of a device. The bit may control mechanical
     * interlocks or visual indications that a device may be inserted in the
     * device slot.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstInsert == 1 )
    {
        if( sesDeviceElementMakeReadyForInsertion(
                PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sDevicePriorityDisplay.CondStatus[DEVICE_CONDITION_RQST_INSERT] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.RdyToInsrt = 1;
        }
    }
    else
    {
        sDevicePriorityDisplay.CondStatus[DEVICE_CONDITION_RQST_INSERT] = FALSE;
    }
    /*
     * A RQST REMOVE (request removal) bit set to one specifies that the device
     * slot be prepared for the removal of a device. A RQST REMOVE bit set to zero
     * specifies that the device slot take no action to prepare for the removal of
     * a device. The bit may control mechanical interlocks or visual indications that
     * a device may be removed from the device slot.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstRemove == 1 )
    {
        if( sesDeviceElementMakeReadyForRemoval(
                PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sDevicePriorityDisplay.CondStatus[DEVICE_CONDITION_RQST_REMOVE] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.Rmv = 1;
        }
    }
    else
    {
        sDevicePriorityDisplay.CondStatus[DEVICE_CONDITION_RQST_REMOVE] = FALSE;
    }
    /*
     * A RQST IDENT (request identify) bit set to one specifies that the enclosure
     * services process identify the element (i.e., the device slot) by a visual
     * indication. A RQST IDENT bit set to zero specifies that the enclosure services
     * process not identify the element by a visual indication.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstIdent == 1 )
    {
        if( sesDeviceElementIdentifyElement(
                PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sDevicePriorityDisplay.CondStatus[DEVICE_CONDITION_RQST_IDENT] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.Ident = 1;
        }
    }
    else
    {
        if( sesDeviceElementDoNotIdentifyElement(
                PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sDevicePriorityDisplay.CondStatus[DEVICE_CONDITION_RQST_IDENT] = FALSE;
            ptrDeviceDesc->ElementSpecificStatBits.Ident = 0;
        }
    }
    /*
     * A RQST FAULT (request fault indication) bit set to one specifies that the
     * device slot be identified by a visual indication that a fault is present
     * in the device. A RQST FAULT bit set to zero specifies that the fault
     * indication shall be cleared if the indication is not also being set by
     * the device or the enclosure services process.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstFault == 1 )
    {
        if( sesDeviceElementIndicateFault( PtrElem->PtrControlUpdateParam )
                == TRUE )
        {
            sDevicePriorityDisplay.CondStatus[DEVICE_CONDITION_RQST_FAULT] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.FltRqstd = 1;
        }
    }
    else
    {
        if( ptrDeviceDesc->ElementSpecificStatBits.FltSnsed == 0 )
        {
            if( sesDeviceElementDoNotIndicateFault(
                    PtrElem->PtrControlUpdateParam ) == TRUE )
            {
                sDevicePriorityDisplay.CondStatus[DEVICE_CONDITION_RQST_FAULT] = FALSE;
                ptrDeviceDesc->ElementSpecificStatBits.FltRqstd = 0;
            }
        }
    }
    /*
     * A DEVICE OFF bit set to one specifies that the device be turned off. A DEVICE
     * OFF bit set to zero specifies that the device may be turned on if all other
     * prerequisites are met.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.DeviceOff == 1 )
    {
        if( sesDeviceElementTurnOff( PtrElem->PtrControlUpdateParam )
                == TRUE )
        {
            sDevicePriorityDisplay.CondStatus[DEVICE_CONDITION_DEVICE_OFF] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.DevOff = 1;
        }
    }
    else
    {
        if( sesDeviceElementTurnOn( PtrElem->PtrControlUpdateParam )
                == TRUE )
        {
            sDevicePriorityDisplay.CondStatus[DEVICE_CONDITION_DEVICE_OFF] = FALSE;
            ptrDeviceDesc->ElementSpecificStatBits.DevOff = 0;
        }
    }
    /* A PRDFAIL (predicted failure) bit set to one indicates that the element
     * has the capability of predicting failure and that a failure has been
     * predicted. A PRDFAIL bit set to zero indicates that the "predicted
     * failure state" indicator is turned off or is not implemented.
     */
    if( ptrCntrlData->CommonCntrlBits.PrdFail == 1 )
    {
        sDevicePriorityDisplay.CondStatus[DEVICE_CONDITION_PRD_FAIL] = TRUE;
    }
    else
    {
        sDevicePriorityDisplay.CondStatus[DEVICE_CONDITION_PRD_FAIL] = FALSE;
    }
    /* Display the possible conditions with highest priorities */
    sesDevicePriorityConditionDisplay( PtrElem->PtrControlUpdateParam,
            sDevicePriorityDisplay.CondStatus,
            sDevicePriorityDisplay.CondPriorityIndex );
    /* todo implement ENABLE BYP A and ENABLE BYP B bits */
}


/**
 * @Name:  sesGenericStatusUpdateDeviceElement()
 *
 * @Description: The top level driver for DEVICE type's 'Status updating'
 *               function. The function implements logic to do status update of
 *               an element object. The function is called by the periodic
 *               status updation thread.
 *
 * @param PtrSESProcess - SES process descriptor.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericStatusUpdateDeviceElement( PTR_SES_PROCESS_DESC PtrSESProcess,
                                          PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_DEVICE_ELEMENT ptrDeviceDesc = PtrElem->PtrElemDesc;

    /* Make common status update */
    sesGenericDoElementCommonStatusUpdate( PtrElem,
                                           sesDeviceElementCheckForFailure,
                                           sesDeviceElementCheckSwapping,
                                           sesDeviceElementCritConditionExists,
                                           sesDeviceElementNonCritConditionExists,
                                           sesDeviceElementUnRecovConditionExists,
                                           sesDeviceElementChkElementInstalled,
                                           sesDeviceElementAvailable,
                                           PtrSESProcess );
    /* Make DEVICE SLOT specific status updates */
    if( sesDeviceElementIsReadyForInsertion(
            PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        ptrDeviceDesc->ElementSpecificStatBits.RdyToInsrt = 1;
    }
    else
    {
        ptrDeviceDesc->ElementSpecificStatBits.RdyToInsrt = 0;
    }
    if( sesDeviceElementIsReadyForRemoval(
            PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        ptrDeviceDesc->ElementSpecificStatBits.Rmv = 1;
    }
    else
    {
        ptrDeviceDesc->ElementSpecificStatBits.Rmv = 0;
    }
    if( sesDeviceElementIsFaultSensed(
            PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        sesSetINFOBit( PtrSESProcess );
        ptrDeviceDesc->ElementSpecificStatBits.FltSnsed = 1;
    }
    else
    {
        ptrDeviceDesc->ElementSpecificStatBits.FltSnsed = 0;
    }
    if( sesDeviceElementIsTurnedOff(
            PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        ptrDeviceDesc->ElementSpecificStatBits.DevOff = 1;
    }
    else
    {
        ptrDeviceDesc->ElementSpecificStatBits.DevOff = 0;
    }

    /* The SlotAddr is vendor unique for non-parallel interfaces and can be
     * customized as per OEM need.  */
    ptrDeviceDesc->ElementSpecificStatBits.SlotAddr = 0;

    /* todo handle BYPASSED A */
    /* todo handle BYPASSED B */
    /* todo handle DEVICE BYPASSED A */
    /* todo handle DEVICE BYPASSED B */

    /* update the common status with the element specific status */
    memcpy((PU8)&(PtrElem->CommonStatusBits.ElemSpecificStatusInfo),
       (PU8)&(ptrDeviceDesc->ElementSpecificStatBits),
       sizeof(PtrElem->CommonStatusBits.ElemSpecificStatusInfo));

}


/**
 * @Name:  sesGenericInitializeOverallDeviceObjects()
 *
 * @Description: The top level driver for DEVICE initialization
 *               of peripheral configuration data.
 *
 * @param PtrData - Peripheral configuration data pointer.
 *
 ****************************************************************************/
void sesGenericInitializeOverallDeviceObjects( PU8 PtrData )
{
    U32 counter;
    U8 condPriorities[SES_DEVICE_MAX_CONDITIONS];

    /* Initialize the priority index array for Device conditions */
    for( counter = 0; counter < SES_DEVICE_MAX_CONDITIONS; counter++ )
    {
        sDevicePriorityDisplay.CondPriorityIndex[counter] = counter;
    }

    gPtrDeviceLedPatternMapping =
            haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(SES_OVERALL_DEVICE_INFO) );

    if( gPtrDeviceLedPatternMapping != NULL )
    {
        /* Store the LED patterns data that has come in the manufacturing configuration
         * page.  */
        memcpy(gPtrDeviceLedPatternMapping, PtrData, sizeof(SES_OVERALL_DEVICE_INFO));

        /* Copy the condition priorities into local array before
         * giving for sorting */
        for( counter = 0; counter < SES_DEVICE_MAX_CONDITIONS; counter++ )
        {
            condPriorities[counter] =
                    gPtrDeviceLedPatternMapping->BlinkPatterns.Bytes[counter].Priority;
        }
        /* Prioritize the conditions and generate the array of indexes */
        sesPreparePrioritizedConditionIndex( &condPriorities[0],
                &sDevicePriorityDisplay.CondPriorityIndex[0],
                SES_DEVICE_MAX_CONDITIONS );
    }
}


/**
 * @Name: sesCheckOverrideForDisplayCondition()
 * @Description: For a given control page request This function checks
 *        the current condition code with previously displayed
 *        condtions doe display override.
 *
 * @param PtrCurDisplayConditions - Pointer to array of already displayed
 *    conditions with which current condtion to be checked for override.
 *
 * @param DisplayCounter -  counter for the number of conditions
 *              displayed for current control request.
 *
 * @param  CurCondition -  condition to be checked for override.
 *
 * @retval TRUE - No override found.
 * @retval FALSE - Override found.
 *
 *****************************************************************************/
BOOL sesCheckOverrideForDisplayCondition( PU8 PtrCurDisplayConditions,
                                          U8 DisplayCounter, U8 CurCondition )
{
     U8 counter, index, compareCondition;
     BOOL retStatus = TRUE;

     /* Perform sanity Check */
     if( PtrCurDisplayConditions != NULL )
     {
         for( counter = 0; counter < DisplayCounter; counter++ )
         {
             /* This is to check if the current display condition
              * overrides with already displayed conditions for current control
              * request
              */
             compareCondition = PtrCurDisplayConditions[counter];
             for( index = 0; index < 3; index++ )
             {
                 /* check the three condition codes for a display condition
                  * when both the codes are other than 0xFF,
                  * it indicates override
                  */
                 U8 curCode, compareCode;
                 curCode = gPtrLedPatternMapping->BlinkPatterns.Bytes[CurCondition].Byte[index];

                 compareCode = gPtrLedPatternMapping->BlinkPatterns.Bytes[compareCondition].Byte[index];

                 if( ( compareCode != SES_BLINK_PATTERN_DONT_CARE ) &&
                     ( curCode != SES_BLINK_PATTERN_DONT_CARE )     &&
                     ( curCode != compareCode )  )
                 {
                     retStatus = FALSE;
                     break;
                 }
             }
         }
     }
     return retStatus;
}


/**
 * @Name: sesPriorityConditionDisplay()
 * @Description: This function is used to display maximum possible
 *        set conditions for a given control page request.
 *
 * @param   PtrContextInfo - pointer to context info structure
 *               for low level driver.
 * @param   PtrCondStatus -  Pointer to Array of status info for all the
 *               conditions for a given control page request.
 * @param   PtrCondPriorityIndex - Pointer to array of indexes for
 *                prioritized conditions.
 *
 *****************************************************************************/
void sesPriorityConditionDisplay( void * PtrContextInfo,
                                  PU8 PtrCondStatus,
                                  PU8 PtrCondPriorityIndex )
{
     U8 counter, curCondition, displayCounter = 0;
     BOOL retStatus;
     U8 curDisplayCondArray[ SES_ARRAY_DEVICE_MAX_CONDITIONS - 1 ] = {0};

     /* Perform sanity Check */
     if( PtrContextInfo == NULL || PtrCondStatus == NULL
             || PtrCondPriorityIndex == NULL )
     {
         /* Sanity Check failed; return */
         return;
     }

     /* Initialize the display to NO_COND before displaying the priorized status */
     sesArrayDeviceElementDisplayCondition( PtrContextInfo,
         ( SES_ARRAY_DEVICE_CONDITION )ARRAY_DEVICE_CONDITION_NO_CONDITION );

     for( counter = 0; counter < SES_ARRAY_DEVICE_MAX_CONDITIONS; counter++ )
     {
         /* curCondition which is used by PtrCondStatus to start checking from
          * highest Priority Condition.
          */
         curCondition = PtrCondPriorityIndex[counter];
         if( PtrCondStatus[curCondition] == TRUE )
         {
             /* Condition is set through current control page request */
             retStatus = sesCheckOverrideForDisplayCondition(
                     &curDisplayCondArray[0], displayCounter, curCondition);
             if( retStatus == TRUE )
             {
                  /* Override not found and condition can displayed */
                     displayCounter++;

                  sesArrayDeviceElementDisplayCondition( PtrContextInfo,
                         ( SES_ARRAY_DEVICE_CONDITION )curCondition );
                  /* Update curDisplayCondArray for override check */
                  curDisplayCondArray[ displayCounter - 1 ] = curCondition;

             }
         }
     }
}


/*
 * ARRAYDEVICE element top level driver.
 */
/**
 * @Name:  sesGenericInitializeArrayDeviceElement()
 *
 * @Description: The top level driver for ARRAYDEVICE type's
 *             'Initialize' function. The function implements
 *             logic to do SES related initializations and
 *             creating the context data for the element object.
 *             The function is called for each of the ARRAYDEVICE
 *             element objects.
 *
 * @param PtrData - The manufacturing configuration data for
 *                this element object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_NO_MEM - Unable to make context info
 * @retval SES_PARSER_SUCCESS - Successful initialization.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeArrayDeviceElement(PU8 PtrData,
                                          PTR_SES_ELEMENT_LIST PtrElem )
{
    /********************************************************************
    *   TODO : Add your code below to implement policy                  *
    *********************************************************************/
    BOOL status;

    PtrElem->CommonStatusBits.ElemStatCode = SES_OK;

    /* Prepare the parameter that will be passed to low level drivers
     * everytime a control or status update is done on this element */
    status = sesArrayDeviceElementMakeContextInfoForElement( PtrData,
                &PtrElem->PtrControlUpdateParam );
    if( status == FALSE )
    {
        return SES_PARSER_NO_MEM;
    }
    /* Call low level initialize function.  */
    sesArrayDeviceElementInitialize( PtrElem->PtrControlUpdateParam );
    return SES_PARSER_SUCCESS;
}


/**
 * @Name:  sesGenericControlArrayDeviceElement()
 *
 * @Description: The top level driver for ARRAYDEVICE type's
 *             'Control' function. The function implements logic
 *             to do SES control for an element object. The
 *             function is called for each of the ARRAYDEVICE element
 *             objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object
 *                      sent by initiator.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericControlArrayDeviceElement( U32 CntrlStatData,
                                          PTR_SES_ELEMENT_LIST PtrElem )
{
    /********************************************************************
    *   TODO : Add your code below to implement policy                  *
    *********************************************************************/
    PTR_SES_ARRAY_DEVICE_CONTROL_DATA ptrCntrlData =
        ( PTR_SES_ARRAY_DEVICE_CONTROL_DATA )&CntrlStatData;
    PTR_SES_ARRAY_DEVICE_ELEMENT ptrDeviceDesc = PtrElem->PtrElemDesc;

    /* Reset all the condition status bits to zero for priority display. */
    memset( &sArrayDevicePriorityDisplay.CondStatus[0], 0,
             SES_ARRAY_DEVICE_MAX_CONDITIONS );
    /* The common control fields are handled. */
    sesGenericHandleCommonControl( (PTR_SES_ELEMENT_CONTROL_DATA)ptrCntrlData,
                                   PtrElem,
                                   sesArrayDeviceEnableElement,
                                   sesArrayDeviceDisableElement,
                                   sesArrayDeviceElementResetSwap );
    /* A RQST OK (request OK) bit set to one specifies that the "device okay"
     * indicator be turned on. A RQST OK bit set to zero specifies that the
     * "device okay" indicator be turned off. */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstOK == 1 )
    {
        if( sesArrayDeviceElementShowOK(PtrElem->PtrControlUpdateParam) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_OK] = TRUE ;
            ptrDeviceDesc->ElementSpecificStatBits.Ok = 1;
        }
    }
    else
    {
        if( sesArrayDeviceElementTurnOffOK(PtrElem->PtrControlUpdateParam) == TRUE )
        {

            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_OK] = FALSE ;
            ptrDeviceDesc->ElementSpecificStatBits.Ok = 0;
        }
    }
   /*
    * A RQST RSVD DEVICE (request reserved device) bit set to one specifies that the
    * "reserved device" indicator be turned on. A RQST RSVD DEVICE bit set to zero
    * specifies that the "reserved device" indicator be turned off.
    */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstRsvdDev == 1 )
    {
        if( sesArrayDeviceElementShowReservedDevice(
              PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_RSVD_DEVICE] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.RsvdDev = 1;
        }
    }
    else
    {
        if( sesArrayDeviceElementTurnOffReservedDevice(
          PtrElem->PtrControlUpdateParam ) == TRUE )
        {

            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_RSVD_DEVICE] = FALSE;
            ptrDeviceDesc->ElementSpecificStatBits.RsvdDev = 0;
        }
    }
   /*
    * A RQST HOT SPARE (request hot spare) bit set to one specifies that the "hot spare"
    * "hot spare" indicator be turned off.
    */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstHotSpare == 1 )
    {
        if( sesArrayDeviceElementShowHotSpareIndication(
                  PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_HOT_SPARE] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.HotSpare = 1;
        }
    }
    else
    {
        if( sesArrayDeviceElementTurnOffHotSpareIndication(
                     PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_HOT_SPARE] = FALSE;
            ptrDeviceDesc->ElementSpecificStatBits.HotSpare = 0;
        }
    }
   /*
    * A RQST CONS CHECK (request consistency check in progress) bit set to one specifies
    * that the "consistency check in progress" indicator be turned on. A RQST CONS CHECK
    * bit set to zero specifies that the "consistency check in progress" indicator be
    * turned off.
    */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstConsChk == 1 )
    {
        if( sesArrayDeviceElementShowConsistencyCheckIndication(
                    PtrElem->PtrControlUpdateParam) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_CONS_CHECK] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.ConsChk = 1;
        }
    }
    else
    {
        if( sesArrayDeviceElementTurnOffConsistencyCheckIndication(
              PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_CONS_CHECK] = FALSE;
            ptrDeviceDesc->ElementSpecificStatBits.ConsChk = 0;
        }
    }
   /*
    * A RQST IN CRIT ARRAY (request in critical array) bit set to one specifies that
    * the "in critical array" indicator be turned on. A RQST IN CRIT ARRAY bit set to
    * zero specifies that the "in critical array" indicator be turned off.
    */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstInCritArray == 1 )
    {
        if( sesArrayDeviceElementShowInCritArrayIndication(
                PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_IN_CRIT_ARRAY] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.InCritArray = 1;
        }
    }
    else
    {
        if( sesArrayDeviceElementTurnOffInCritArrayIndication(
               PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_IN_CRIT_ARRAY] = FALSE;
            ptrDeviceDesc->ElementSpecificStatBits.InCritArray = 0;
        }
    }
   /*
    * A RQST IN FAILED ARRAY (request in failed array) bit set to one specifies that
    * the "in failed array" indicator be turned on. A RQST IN FAILED ARRAY bit set to
    * zero specifies that the "in failed array" indicator be turned off.
    */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstInFailedArray == 1 )
    {
        if( sesArrayDeviceElementShowInFailedArrayIndication(
                PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_IN_FAILED_ARRAY] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.InFailedArray = 1;
        }
    }
    else
    {
        if( sesArrayDeviceElementTurnOffInFailedArrayIndication(
               PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_IN_FAILED_ARRAY] = FALSE;
            ptrDeviceDesc->ElementSpecificStatBits.InFailedArray = 0;
        }
    }
   /*
    * A RQST REBUILD/REMAP (request rebuild/remap) bit set to one specifies that
    * the "rebuild/remap" indicator be turned on. A RQST REBUILD/REMAP bit set to
    * zero specifies that the "rebuild/remap" indicator be turned off.
    */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstRbldRmp == 1 )
    {
        if( sesArrayDeviceElementShowRebuildRemapIndication(
                   PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_REBUILD_REMAP] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.ReBldRemap = 1;
        }
    }
    else
    {
        if( sesArrayDeviceElementTurnOffRebuildRemapIndication(
                 PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_REBUILD_REMAP] = FALSE;
            ptrDeviceDesc->ElementSpecificStatBits.ReBldRemap = 0;
        }
    }
   /*
    * A RQST R/R ABORT (request rebuild/remap aborted) bit set to one specifies that
    * the "rebuild/remap abort" indicator be turned on. A RQST R/R ABORT bit set to
    * zero specifies that the "rebuild/remap abort" indicator be turned off.
    */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstRRAbrt == 1 )
    {
        if( sesArrayDeviceElementShowRebuildRemapAbortIndication(
                   PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_RR_ABORT] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.RRAbrt = 1;
        }
    }
    else
    {
        if( sesArrayDeviceElementTurnOffRebuildRemapAbortIndication(
                 PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_RR_ABORT] = FALSE;
            ptrDeviceDesc->ElementSpecificStatBits.RRAbrt = 0;
        }
    }
    /*
     * The RQST ACTIVE (request device activity indication) bit has no effect if the enclosure
     * provides no visual activity indication. The RQST ACTIVE bit may be set to one by the
     * application client to cause a visual indication that the device is active. The enclosure
     * services process shall sustain the active condition of the visual indicator for at least
     * 0,5 seconds.
     * NOTE 11 - To maintain the active indication asserted (if present), the application client
     * sets the bit to one at least once every 0,5 seconds.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstActive == 1 )
    {
        sesArrayDeviceElementShowActivity(PtrElem->PtrControlUpdateParam );
        sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_ACTIVE] = TRUE;
    }
    else
    {
        sesArrayDeviceElementDoNotShowActivity(PtrElem->PtrControlUpdateParam );
        sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_ACTIVE] = FALSE;
    }
    /*
     * A DO NOT REMOVE bit set to one specifies that the device not be removed. A DO NOT REMOVE
     * bit set to zero specifies that the device may be removed. The DO NOT REMOVE bit may control
     * mechanical interlocks or visual indications that the device should not be removed.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.DoNotRemove == 1 )
    {
        if( sesArrayDeviceElementDoNotRemove(PtrElem->
            PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_DO_NOT_REMOVE] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.DontRmv = 1;
        }
    }
    else
    {
        if( sesArrayDeviceElementRemoveAble(PtrElem->
            PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_DO_NOT_REMOVE] = FALSE;
            ptrDeviceDesc->ElementSpecificStatBits.DontRmv = 0;
        }
    }
    /*
     * A RQST MISSING (request device missing indication) bit set to one specifies that the device
     * slot be identified by a visual indication that a previously present device is missing
     * (e.g., has been removed). A RQST MISSING bit set to zero specifies that the device missing
     * indication shall be cleared.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstMissing == 1 )
    {
        sesArrayDeviceElementIndicateMissing(PtrElem->PtrControlUpdateParam);
        sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_MISSING] = TRUE;
    }
    else
    {
        sesArrayDeviceElementDoNotIndicateMissing(PtrElem->PtrControlUpdateParam);
        sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_MISSING] = FALSE;
    }
    /*
     * A RQST INSERT (request insert) bit set to one specifies that the device slot be prepared
     * for the insertion of a device. A RQST INSERT bit set to zero specifies that the device slot
     * take no action to prepare for the insertion of a device. The bit may control mechanical
     * interlocks or visual indications that a device may be inserted in the
     * device slot.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstInsert == 1 )
    {
        if( sesArrayDeviceElementMakeReadyForInsertion(
                PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_INSERT] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.RdyToInsrt = 1;
        }
    }
    else
    {
        sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_INSERT] = FALSE;
    }
    /*
     * A RQST REMOVE (request removal) bit set to one specifies that the device
     * slot be prepared for the removal of a device. A RQST REMOVE bit set to zero
     * specifies that the device slot take no action to prepare for the removal of
     * a device. The bit may control mechanical interlocks or visual indications that
     * a device may be removed from the device slot.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstRemove == 1 )
    {
        if( sesArrayDeviceElementMakeReadyForRemoval(
            PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_REMOVE] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.Rmv = 1;
        }
    }
    else
    {
        if ( sesArrayDeviceElementRemoveReqNoAction(
                PtrElem->PtrControlUpdateParam) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_REMOVE] = FALSE;
            ptrDeviceDesc->ElementSpecificStatBits.Rmv = 0;
        }
    }
    /*
     * A RQST IDENT (request identify) bit set to one specifies that the enclosure
     * services process identify the element (i.e., the device slot) by a visual
     * indication. A RQST IDENT bit set to zero specifies that the enclosure services
     * process not identify the element by a visual indication.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstIdent == 1 )
    {
        if( sesArrayDeviceElementIdentifyElement(
                   PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_IDENT] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.Ident = 1;
        }
    }
    else
    {
        if( sesArrayDeviceElementDoNotIdentifyElement(
               PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_IDENT] = FALSE;
            ptrDeviceDesc->ElementSpecificStatBits.Ident = 0;
        }
    }
    /*
     * A RQST FAULT (request fault indication) bit set to one specifies that the
     * device slot be identified by a visual indication that a fault is present
     * in the device. A RQST FAULT bit set to zero specifies that the fault
     * indication shall be cleared if the indication is not also being set by
     * the device or the enclosure services process.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstFault == 1 )
    {
        if( sesArrayDeviceElementIndicateFault(PtrElem->
        PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_FAULT] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.FltRqstd = 1;
        }
    }
    else
    {
        if( ptrDeviceDesc->ElementSpecificStatBits.FltSnsed == 0 )
        {
            if( sesArrayDeviceElementDoNotIndicateFault(
                   PtrElem->PtrControlUpdateParam ) == TRUE )
            {
                sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_RQST_FAULT] = FALSE;
                ptrDeviceDesc->ElementSpecificStatBits.FltRqstd = 0;
            }
        }
    }
    /*
     * A ARRAYDEVICE OFF bit set to one specifies that the device be
     * turned off. A ARRAYDEVICE OFF bit set to zero specifies that
     * the device may be turned on if all other prerequisites are met.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.DeviceOff == 1 )
    {
        if( sesArrayDeviceElementTurnOff(PtrElem->
            PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_DEVICE_OFF] = TRUE;
            ptrDeviceDesc->ElementSpecificStatBits.DevOff = 1;
        }
    }
    else
    {
        if( sesArrayDeviceElementTurnOn( PtrElem->
        PtrControlUpdateParam ) == TRUE )
        {
            sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_DEVICE_OFF] = FALSE;
            ptrDeviceDesc->ElementSpecificStatBits.DevOff = 0;
        }
    }
     /* PRD_FAIL condition is added in phase 8. This size
      * verification is done so that, new firmware will be
      * compatible with old ses config page. If old config page is
      * present, PRD_FAIL condition wont be displayed.
      */
    if( PtrElem->PtrParent->PeripheralConfigDataLen ==
        sizeof(SES_OVERALL_ARRAY_DEVICE_INFO) )
    {
        /* SES Config page is in sync with phase 8 firmware. */
        if( ptrCntrlData->CommonCntrlBits.PrdFail == 1 )
        {
            if( sesArrayDeviceElementPrdFailOn( PtrElem->PtrControlUpdateParam ) == TRUE )
            {
                sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_PRD_FAIL] = TRUE;
            }
        }
        else
        {
            if( sesArrayDeviceElementPrdFailOff( PtrElem->PtrControlUpdateParam ) == TRUE )
            {
                sArrayDevicePriorityDisplay.CondStatus[ARRAY_DEVICE_CONDITION_PRD_FAIL] = FALSE;
            }
        }

    }

    if( sesArrayDeviceElementUsesBackplane( PtrElem->PtrControlUpdateParam) )
    {
        sesArrayDeviceElementDisplayBackplane( PtrElem->PtrControlUpdateParam,
                                         CntrlStatData );

    }
    else
    {
        /* Display the possible conditions with highest priorities */
        sesPriorityConditionDisplay( PtrElem->PtrControlUpdateParam,
                  sArrayDevicePriorityDisplay.CondStatus,
                  sArrayDevicePriorityDisplay.CondPriorityIndex );
    }
    /* todo implement ENABLE BYP A and ENABLE BYP B bits */
}


/**
 * @Name:  sesGenericStatusUpdateArrayDeviceElement()
 *
 * @Description: The top level driver for ARRAYDEVICE type's 'Status
 *             updating' function. The function implements logic
 *             to do status update of an element object. The
 *             function is called by the periodic status
 *             updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericStatusUpdateArrayDeviceElement( PTR_SES_PROCESS_DESC PtrSESProcess,
                                               PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_ARRAY_DEVICE_ELEMENT ptrDeviceDesc = PtrElem->PtrElemDesc;
    /* Make common status update */
    sesGenericDoElementCommonStatusUpdate( PtrElem,
                                           sesArrayDeviceElementCheckForFailure,
                                           sesArrayDeviceElementCheckSwapping,
                                           sesArrayDeviceElementCritConditionExists,
                                           sesArrayDeviceElementNonCritConditionExists,
                                           sesArrayDeviceElementUnRecovConditionExists,
                                           sesArrayDeviceElementChkElementInstalled,
                                           sesArrayDeviceElementAvailable,
                                           PtrSESProcess );
    /* Make ARRAYDEVICE specific status updates */
    if( sesArrayDeviceElementIsReadyForInsertion(
                PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        ptrDeviceDesc->ElementSpecificStatBits.RdyToInsrt = 1;
    }
    else
    {
        ptrDeviceDesc->ElementSpecificStatBits.RdyToInsrt = 0;
    }

    if( sesArrayDeviceElementIsReadyForRemoval(
                PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        ptrDeviceDesc->ElementSpecificStatBits.Rmv = 1;
    }
    else
    {
        ptrDeviceDesc->ElementSpecificStatBits.Rmv = 0;
    }

    if( sesArrayDeviceElementIsFaultSensed(
                PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        sesSetINFOBit(PtrSESProcess );
        ptrDeviceDesc->ElementSpecificStatBits.FltSnsed = 1;
    }
    else
    {
        ptrDeviceDesc->ElementSpecificStatBits.FltSnsed = 0;
    }
    if( sesArrayDeviceElementIsTurnedOff(
               PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        ptrDeviceDesc->ElementSpecificStatBits.DevOff = 1;
    }
    else
    {
        ptrDeviceDesc->ElementSpecificStatBits.DevOff = 0;
    }
    /* Todo: handle BYPASSED A */
    /* Todo: handle BYPASSED B */
    /* Todo: handle ARRAYDEVICE BYPASSED A */
    /* Todo: handle ARRAYDEVICE BYPASSED B */

    /* update the common status with the element specific status */
    memcpy((PU8)&(PtrElem->CommonStatusBits.ElemSpecificStatusInfo),
           (PU8)&(ptrDeviceDesc->ElementSpecificStatBits),
           sizeof(PtrElem->CommonStatusBits.ElemSpecificStatusInfo));
}


/**
 * @Name:  sesGenericInitializeOverallArrayDeviceObjects()
 *
 * @Description: The top level driver for ARRAYDEVICE initialization
 *               of perpheral configuration data.
 *
 * @param PtrData - Peripheral configuration data pointer.
 *
 ****************************************************************************/
void sesGenericInitializeOverallArrayDeviceObjects( PU8 PtrData )
{
    U32 counter;
    U8 condPriorities[SES_ARRAY_DEVICE_MAX_CONDITIONS];

    /* Initialize the priority index array for Array Device conditions */
    for( counter = 0; counter < SES_ARRAY_DEVICE_MAX_CONDITIONS; counter++ )
    {
        sArrayDevicePriorityDisplay.CondPriorityIndex[counter] = counter;
    }

    gPtrLedPatternMapping = haliMalloc( HALI_MEMORY_ID_IMEM,
                                sizeof(SES_OVERALL_ARRAY_DEVICE_INFO) );

    if( gPtrLedPatternMapping != NULL )
    {
        /* Store the LED patterns data that has come in the manufacturing
         * configuration page. */
        memcpy(gPtrLedPatternMapping, PtrData, sizeof(SES_OVERALL_ARRAY_DEVICE_INFO));

        /* Copy the condition priorities into local array before sorting */
        for( counter = 0; counter < SES_ARRAY_DEVICE_MAX_CONDITIONS; counter++ )
        {
            condPriorities[counter] =
                gPtrLedPatternMapping->BlinkPatterns.Bytes[counter].Priority;
        }
        /* Prioritize the conditions and generate the array of indexes */
        sesPreparePrioritizedConditionIndex( &condPriorities[0],
           &sArrayDevicePriorityDisplay.CondPriorityIndex[0],
           SES_ARRAY_DEVICE_MAX_CONDITIONS );
    }
}


/*
 * Power supply element top level driver
 */

/**
 * @Name:  sesGenericInitializePowerSupplyElement()
 *
 * @Description: The top level driver for PowerSupply type's
 *             'Initialize' function. The function implements
 *             logic to do SES related initializations and
 *             creating the context data for the element object.
 *             The function is called for each of the PowerSupply
 *             element objects.
 *
 * @param PtrData - The manufacturing configuration data for
 *                this element object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_NO_MEM - Unable to make context info
 * @retval SES_PARSER_SUCCESS - Successful initialization.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializePowerSupplyElement( PU8 PtrData,
                                          PTR_SES_ELEMENT_LIST PtrElem )
{
    BOOL status;

    PtrElem->CommonStatusBits.ElemStatCode = SES_OK;
    /* Prepare the parameter that will be passed to low level drivers
     * everytime a control or status update is done on this element */
    status = sesPowerSupplyElementMakeContextInfoForElement( PtrData,
             &PtrElem->PtrControlUpdateParam );
    if( status == FALSE )
    {
        return SES_PARSER_NO_MEM;
    }
    sesPowerSupplyElementInitialize( PtrElem->PtrControlUpdateParam );
    return SES_PARSER_SUCCESS;
}


/**
 * @Name:  sesGenericControlPowerSupplyElement()
 *
 * @Description: The top level driver for PowerSupply type's
 *             'Control' function. The function implements logic
 *             to do SES control for an element object. The
 *             function is called for each of the PowerSupply
 *             element objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object
 *                      send by initiator.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericControlPowerSupplyElement( U32 CntrlStatData,
                                          PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_POWER_SUPPLY_CONTROL_DATA ptrPwrSupplyElementCntrlData =
                            ( PTR_SES_POWER_SUPPLY_CONTROL_DATA )&CntrlStatData;
    PTR_SES_POWER_SUPPLY_ELEMENT ptrPwrSupplyDesc = PtrElem->PtrElemDesc;
   /*
    * The common control fields are handled.
    */
    sesGenericHandleCommonControl(
        (PTR_SES_ELEMENT_CONTROL_DATA)ptrPwrSupplyElementCntrlData,
        PtrElem,
        sesPowerSupplyEnableElement,
        sesPowerSupplyDisableElement,
        NULL );
    /*
     * A RQST IDENT (request identify) bit set to one specifies that the enclosure
     * services process identify the element by a visual indication. A RQST IDENT
     * bit set to zero specifies that the enclosure services process not identify
     * the element by a visual indication.
     */
    if( ptrPwrSupplyElementCntrlData->ElementSpecificCntrlBits.RqstIdent == 1 )
    {
        if( sesPowerSupplyIdentifyElement(PtrElem->PtrControlUpdateParam) == TRUE )
        {
            ptrPwrSupplyDesc->ElementSpecificStatBits.Ident = 1;
        }
    }
    else
    {
        if( sesPowerSupplyDoNotIdentifyElement(
               PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            ptrPwrSupplyDesc->ElementSpecificStatBits.Ident = 0;
        }
    }
    /*
     * A RQST FAIL (request failure indication) bit set to one specifies that
     * the enclosure services process shall enable a visual indication that a
     * failure is present in the element. A RQST FAIL bit set to zero specifies
     * that the enclosure services process shall disable a visual indication that
     * a failure is present in the element, unless the enclosure services process
     * is itself detecting a failure in the element. Some failure indications in
     * the STATUS INFORMATION field are latched. Setting the RQST FAIL bit to one
     * and then setting it to zero shall reset any latched failure indications.
     */
    if( ptrPwrSupplyElementCntrlData->ElementSpecificCntrlBits.RqstFail == 1 )
    {
        if( sesPowerSupplyTurnOnFailureIndication(
               PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            ptrPwrSupplyDesc->ElementSpecificStatBits.Fail = 1;
        }
    }
    else
    {
        if( ptrPwrSupplyDesc->ElementSpecificStatBits.Fail == 1 )
        {
            /* Reset latched fields */
            ptrPwrSupplyDesc->ElementSpecificStatBits.DCOvVolt = 0;
            ptrPwrSupplyDesc->ElementSpecificStatBits.DCUndrVolt = 0;
            ptrPwrSupplyDesc->ElementSpecificStatBits.DCOvCurr = 0;
            ptrPwrSupplyDesc->ElementSpecificStatBits.OvTempFail = 0;
        }
    }
    /*
     * A RQST ON (request power supply on) bit set to one specifies that that
     * the power supply be turned on or remain on. When the RQST ON bit is set
     * to zero, the power supply is requested to turn off or remain off.
     */
    if( ptrPwrSupplyElementCntrlData->ElementSpecificCntrlBits.RqstOn == 1 )
    {
        if( sesPowerSupplyTurnOn(PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            ptrPwrSupplyDesc->ElementSpecificStatBits.RqstedOn = 1;
            ptrPwrSupplyDesc->ElementSpecificStatBits.Off = 0;
        }
    }
    else
    {
        if( sesPowerSupplyTurnOff(PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            ptrPwrSupplyDesc->ElementSpecificStatBits.RqstedOn = 0;
            ptrPwrSupplyDesc->ElementSpecificStatBits.Off = 1;
        }
    }
}


/**
 * @Name:  sesGenericStatusUpdatePowerSupplyElement()
 *
 * @Description: The top level driver for PowerSupply type's
 *             'Status updating' function. The function
 *             implements logic to do status update of an
 *             element object. The function is called by the
 *             periodic status updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericStatusUpdatePowerSupplyElement(PTR_SES_PROCESS_DESC PtrSESProcess,
                                              PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_POWER_SUPPLY_ELEMENT ptrPwrSupplyDesc = PtrElem->PtrElemDesc;

    /* Make common status update */
    sesGenericDoElementCommonStatusUpdate(PtrElem,
                                          sesPowerSupplyElementCheckForFailure,
                                          sesPowerSupplyElementCheckSwapping,
                                          sesPowerSupplyElementCritConditionExists,
                                          sesPowerSupplyElementNonCritConditionExists,
                                          sesPowerSupplyElementUnRecovConditionExists,
                                          sesPowerSupplyElementChkElementInstalled,
                                          sesPowerSupplyElementAvailable,
                                          PtrSESProcess );
    /* Make POWER SUPPLY specific status updates */
    if( sesPowerSupplyElementIsIdentified(PtrElem->PtrControlUpdateParam) == TRUE )
    {
        ptrPwrSupplyDesc->ElementSpecificStatBits.Ident = 1;
    }
    else
    {
        ptrPwrSupplyDesc->ElementSpecificStatBits.Ident = 0;
    }
    if( sesPowerSupplyElementIsOverVoltagePresent(
                          PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        sesSetINFOBit( PtrSESProcess );
        ptrPwrSupplyDesc->ElementSpecificStatBits.DCOvVolt = 1;
    }
    else
    {
        ptrPwrSupplyDesc->ElementSpecificStatBits.DCOvVolt = 0;
    }
    if( sesPowerSupplyElementIsUnderVoltagePresent(
                      PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        sesSetINFOBit(PtrSESProcess );
        ptrPwrSupplyDesc->ElementSpecificStatBits.DCUndrVolt = 1;
    }
    else
    {
        ptrPwrSupplyDesc->ElementSpecificStatBits.DCUndrVolt = 0;
    }
    if( sesPowerSupplyElementIsOverCurrentPresent(
                 PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        sesSetINFOBit(PtrSESProcess );
        ptrPwrSupplyDesc->ElementSpecificStatBits.DCOvCurr = 1;
    }
    else
    {
        ptrPwrSupplyDesc->ElementSpecificStatBits.DCOvCurr = 0;
    }
    if( sesPowerSupplyElementIsHotSwapAble(
                 PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        ptrPwrSupplyDesc->ElementSpecificStatBits.HotSwp = 1;
    }
    else
    {
        ptrPwrSupplyDesc->ElementSpecificStatBits.HotSwp = 0;
    }
    if( sesPowerSupplyElementIsFailureSensed(
                PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        sesSetINFOBit(PtrSESProcess );
        ptrPwrSupplyDesc->ElementSpecificStatBits.Fail = 1;
        PtrElem->CommonStatusBits.ElemStatCode =
            sesPowerSupplyElementGetFailureCode( PtrElem->PtrControlUpdateParam );
    }
    else
    {
        sesPowerSupplyTurnOffFailureIndication( PtrElem->PtrControlUpdateParam );
        ptrPwrSupplyDesc->ElementSpecificStatBits.Fail = 0;
    }
    if( sesPowerSupplyElementIsTurnedOn(PtrElem->PtrControlUpdateParam) == TRUE )
    {
        ptrPwrSupplyDesc->ElementSpecificStatBits.RqstedOn = 1;
        ptrPwrSupplyDesc->ElementSpecificStatBits.Off = 0;
    }
    else
    {
        ptrPwrSupplyDesc->ElementSpecificStatBits.RqstedOn = 0;
        ptrPwrSupplyDesc->ElementSpecificStatBits.Off = 1;
    }
    if( sesPowerSupplyElementOverTempFailureOccured(
                 PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        sesSetINFOBit( PtrSESProcess );
        ptrPwrSupplyDesc->ElementSpecificStatBits.OvTempFail = 1;
    }
    else
    {
        ptrPwrSupplyDesc->ElementSpecificStatBits.OvTempFail = 0;
    }
    if( sesPowerSupplyElementTempWarnExist(
                PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        sesSetINFOBit(PtrSESProcess );
        ptrPwrSupplyDesc->ElementSpecificStatBits.TempWarn = 1;
    }
    else
    {
        ptrPwrSupplyDesc->ElementSpecificStatBits.TempWarn = 0;
    }
    if( sesPowerSupplyElementACFailOccured(
               PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        sesSetINFOBit(PtrSESProcess );
        ptrPwrSupplyDesc->ElementSpecificStatBits.ACFail = 1;
    }
    else
    {
        ptrPwrSupplyDesc->ElementSpecificStatBits.ACFail = 0;
    }
    if( sesPowerSupplyElementDCFailOccured(
               PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        sesSetINFOBit(PtrSESProcess );
        ptrPwrSupplyDesc->ElementSpecificStatBits.DCFail = 1;
    }
    else
    {
        ptrPwrSupplyDesc->ElementSpecificStatBits.DCFail = 0;
    }

    /* update the common status with the element specific status */
    memcpy((PU8)&(PtrElem->CommonStatusBits.ElemSpecificStatusInfo),
       (PU8)&(ptrPwrSupplyDesc->ElementSpecificStatBits),
       sizeof(PtrElem->CommonStatusBits.ElemSpecificStatusInfo));
}


/*
 * COOLING element top level driver
 */

/**
 * @Name:  sesGenericInitializeCoolingElement()
 *
 * @Description: The top level driver for COOLING type's
 *             'Initialize' function. The function implements
 *             logic to do SES related initializations and
 *             creating the context data for the element object.
 *             The function is called for each of the COOLING
 *             element objects.
 *
 * @param PtrData - The manufacturing configuration data for
 *                this element object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_NO_MEM - Unable to make context info
 * @retval SES_PARSER_SUCCESS - Successful initialization.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeCoolingElement( PU8 PtrData,
                                          PTR_SES_ELEMENT_LIST PtrElem )
{
    BOOL status;

    PtrElem->CommonStatusBits.ElemStatCode = SES_OK;
    /*
     * Prepare the parameter that will be passed to low level drivers
     * everytime a control or status update is done on this element
     */
    status = sesCoolingElementMakeContextInfoForElement(
        PtrData, &PtrElem->PtrControlUpdateParam );
    if( status == FALSE )
    {
        return SES_PARSER_NO_MEM;
    }
    sesCoolingElementInitialize( PtrElem->PtrControlUpdateParam );
    return SES_PARSER_SUCCESS;
}


/**
 * @Name:  sesGenericControlCoolingElement()
 *
 * @Description: The top level driver for COOLING type's
 *             'Control' function. The function implements logic
 *             to do SES control for an element object. The
 *             function is called for each of the COOLING
 *             element objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object
 *                      send by initiator.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericControlCoolingElement( U32 CntrlStatData,
                                      PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_COOLING_CONTROL_DATA ptrCoolingElementCntrlData =
        (PTR_SES_COOLING_CONTROL_DATA)&CntrlStatData;
    PTR_SES_COOLING_ELEMENT ptrCoolingDesc = PtrElem->PtrElemDesc;

   /* The common control fields are handled. */
    sesGenericHandleCommonControl(
        (PTR_SES_ELEMENT_CONTROL_DATA)ptrCoolingElementCntrlData,
        PtrElem,
        sesCoolingEnableElement,
        sesCoolingDisableElement,
        NULL );
    /* A RQST IDENT (request identify) bit set to one specifies that the enclosure
     * services process identify the element by a visual indication. A RQST IDENT
     * bit set to zero specifies that the enclosure services process not identify
     * the element by a visual indication. */
    if( ptrCoolingElementCntrlData->ElementSpecificCntrlBits.RqstIdent == 1 )
    {
        if( sesCoolingIdentifyElement(PtrElem->PtrControlUpdateParam) == TRUE )
        {
            ptrCoolingDesc->ElementSpecificStatBits.Ident = 1;
        }
    }
    else
    {
        if( sesCoolingDoNotIdentifyElement(
              PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            ptrCoolingDesc->ElementSpecificStatBits.Ident = 0;
        }
    }
    /*
     * A RQST FAIL (request failure indication) bit set to one specifies that
     * the enclosure services process shall enable a visual indication that a
     * failure is present in the element. A RQST FAIL bit set to zero specifies
     * that the enclosure services process shall disable a visual indication that
     * a failure is present in the element, unless the enclosure services process
     * is itself detecting a failure in the element. Some failure indications in
     * the STATUS INFORMATION field are latched. Setting the RQST FAIL bit to one
     * and then setting it to zero shall reset any latched failure indications.
     */
    if( ptrCoolingElementCntrlData->ElementSpecificCntrlBits.RqstFail == 1 )
    {
        if( sesCoolingTurnOnFailureIndication(
                PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            ptrCoolingDesc->ElementSpecificStatBits.Fail = 1;
        }
    }
    /*
     * RQST ON bit set to one specifies that the cooling mechanism be turned ON
     * or remain ON. When the RQST ON bit is set to zero, the cooling mechanism
     * is requested to turned OFF or remain OFF.
     */
    if( ptrCoolingElementCntrlData->ElementSpecificCntrlBits.RqstOn == 1 )
    {
        if( ptrCoolingElementCntrlData->ElementSpecificCntrlBits.RqstdSpdCode != 0 )
        {
            sesCoolingSetSpeed( PtrElem->PtrControlUpdateParam,
                ptrCoolingElementCntrlData->ElementSpecificCntrlBits.RqstdSpdCode );
        }
        else
        {
            if( ptrCoolingDesc->ElementSpecificStatBits.SpdCode == 0 )
            {
                /* Fan is currently OFF, there is a request to turn the fan ON,
                 * and  speed code provided is 0 (do not change current speed).
                 * So turn fan ON with highest speed.
                 */
                sesCoolingTurnOn( PtrElem->PtrControlUpdateParam );
            }
        }

        ptrCoolingDesc->ElementSpecificStatBits.RqstdOn = 1;
        ptrCoolingDesc->ElementSpecificStatBits.Off = 0;
    }
    else
    {
        if( sesCoolingTurnOff( PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            ptrCoolingDesc->ElementSpecificStatBits.RqstdOn = 0;
            ptrCoolingDesc->ElementSpecificStatBits.Off = 1;
        }
    }
}


/**
 * @Name:  sesGenericStatusUpdateCoolingElement()
 *
 * @Description: The top level driver for DEVICE type's 'Status
 *             updating' function. The function implements logic
 *             to do status update of an element object. The
 *             function is called by the periodic status
 *             updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericStatusUpdateCoolingElement( PTR_SES_PROCESS_DESC PtrSESProcess,
                                           PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_COOLING_ELEMENT ptrCoolDesc = PtrElem->PtrElemDesc;
    U16 fanSpeed;
    U8 speedCode;
    /*
     * Make common status update
     */
    sesGenericDoElementCommonStatusUpdate( PtrElem,
                                           sesCoolingElementCheckForFailure,
                                           sesCoolingElementCheckSwapping,
                                           sesCoolingElementCritConditionExists,
                                           sesCoolingElementNonCritConditionExists,
                                           sesCoolingElementUnRecovConditionExists,
                                           sesCoolingElementChkElementInstalled,
                                           sesCoolingElementAvailable,
                                           PtrSESProcess );
    if( sesCoolingElementIsIdentified(PtrElem->PtrControlUpdateParam) == TRUE )
    {
        ptrCoolDesc->ElementSpecificStatBits.Ident = 1;
    }
    else
    {
        ptrCoolDesc->ElementSpecificStatBits.Ident = 0;
    }
    fanSpeed = sesCoolingGetSpeedRPM( PtrElem->PtrControlUpdateParam );

    /* As per the spec the "fanSpeed" field indicates the actual fan speed in revolutions per minute (RPM) 
     * when multiplied by a factor of 10 (e.g., 000h indicates 0 rpm and 7FFh indicates 20470 rpm).
     * There are 11 bits reserved in cooling element status page to represent fan speed 
     */

    /* Divide fan RPM by 10 as per SES spec */
    fanSpeed /= 10;

    /* If the value is greater than 11 bits, set the fan speed to maximum SES supporting value*/
    if( fanSpeed >> 11)
    {
        fanSpeed = 0x7FF;
    }

    ptrCoolDesc->ElementSpecificStatBits.FanSpdLsb = fanSpeed & 0x00ff;
    ptrCoolDesc->ElementSpecificStatBits.FanSpdMsb = ( ( fanSpeed >> 8 ) & 0x0007 );
    if( sesCoolingElementIsHotSwapAble(PtrElem->PtrControlUpdateParam) == TRUE )
    {
        ptrCoolDesc->ElementSpecificStatBits.HotSwp = 1;
    }
    else
    {
        ptrCoolDesc->ElementSpecificStatBits.HotSwp = 0;
    }
    if( sesCoolingElementIsFailureSensed(PtrElem->PtrControlUpdateParam) == TRUE )
    {
        U8 failureCode = 0;
        sesSetINFOBit( PtrSESProcess );
        ptrCoolDesc->ElementSpecificStatBits.Fail = 1;
        failureCode = sesCoolingElementGetFailureCode(
                                        PtrElem->PtrControlUpdateParam );
        if( failureCode != PtrElem->CommonStatusBits.ElemStatCode )
        {
            PtrElem->CommonStatusBits.ElemStatCode = failureCode;
            /* BROADCAST */
            PtrSESProcess->SendBroadCastSES = TRUE;
        }
    }
    else
    {
        sesCoolingTurnOffFailureIndication( PtrElem->PtrControlUpdateParam );
        ptrCoolDesc->ElementSpecificStatBits.Fail = 0;
    }

    speedCode = sesCoolingGetSpeedCode( PtrElem->PtrControlUpdateParam );
    ptrCoolDesc->ElementSpecificStatBits.SpdCode = speedCode - 1;

    /* 'speedCode' reflects requested fan speed. 'fanSpeed' reflects actual RPM
     * as detected by hardware. Set fan OFF bit if either of values indicate
     * that fan has stalled.
     */
    if(( speedCode < ADT_FAN_SPEED_LOWEST ) || ( fanSpeed == 0 ))
    {
        /* device is not providing cooling */
        ptrCoolDesc->ElementSpecificStatBits.Off = 1;
        
        /* If fanSpeed is zero explictly marking speed code to zero
         * to indicate fan has stopped
         */
        ptrCoolDesc->ElementSpecificStatBits.SpdCode = 0;
    }
    else
    {
        ptrCoolDesc->ElementSpecificStatBits.Off = 0;
    }

    /* update the common status with the element specific status */
    memcpy((PU8)&(PtrElem->CommonStatusBits.ElemSpecificStatusInfo),
       (PU8)&(ptrCoolDesc->ElementSpecificStatBits),
       sizeof(PtrElem->CommonStatusBits.ElemSpecificStatusInfo));
}


/*
 * Enclosure element top level driver
 */

/**
 * @Name:  sesGenericInitializeEnclosureElement()
 *
 * @Description: The top level driver for ENCLOSURE type's
 *             'Initialize' function. The function implements
 *             logic to do SES related initializations and
 *             creating the context data for the element object.
 *             The function is called for each of the ENCLOSURE
 *             element objects.
 *
 * @param PtrData - The manufacturing configuration data for
 *                this element object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_NO_MEM - failed to make context info
 * @retval SES_PARSER_SUCCESS - Successful initialization.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeEnclosureElement( PU8 PtrData,
                                          PTR_SES_ELEMENT_LIST PtrElem )
{
    BOOL status;
    /* Prepare the parameter that will be passed to low level drivers
     * everytime a control or status update is done  on this element */
    status = sesEnclosureElementMakeContextInfoForElement(
                 PtrData,
                 &PtrElem->PtrControlUpdateParam );
    if( status == FALSE )
    {
        return SES_PARSER_NO_MEM;
    }
    sesEnclosureElementInitialize( PtrElem->PtrControlUpdateParam );
    return SES_PARSER_SUCCESS;
}


/**
 * @Name:  sesGenericControlEnclosureElement()
 *
 * @Description: The top level driver for ENCLOSURE type's
 *             'Control' function. The function implements logic
 *             to do SES control for an element object. The
 *             function is called for each of the ENCLOSURE
 *             element objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object
 *                      send by initiator.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericControlEnclosureElement( U32 CntrlStatData,
                                        PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_ENCLOSURE_CONTROL_DATA ptrEnclosureElementCntrlData =
        (PTR_SES_ENCLOSURE_CONTROL_DATA)&CntrlStatData;
    PTR_SES_ENCLOSURE_ELEMENT ptrEnclosureDesc = PtrElem->PtrElemDesc;
    /* The common control fields are handled. */
    sesGenericHandleCommonControl(
            (PTR_SES_ELEMENT_CONTROL_DATA)ptrEnclosureElementCntrlData,
            PtrElem,
            sesEnclosureEnableElement,
            sesEnclosureDisableElement,
            NULL );
    /* A RQST IDENT (request identify) bit set to one specifies that the enclosure
     * services process identify the element by a visual indication. A RQST IDENT
     * bit set to zero specifies that the enclosure services process not identify
     * the element by a visual indication. */
    if( ptrEnclosureElementCntrlData->ElementSpecificCntrlBits.RqstIdent == 1 )
    {
        if( sesEnclosureIdentifyElement(PtrElem->PtrControlUpdateParam) == TRUE )
        {
            ptrEnclosureDesc->ElementSpecificStatBits.Ident = 1;
        }
    }
    else
    {
        if( sesEnclosureDoNotIdentifyElement(
            PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            ptrEnclosureDesc->ElementSpecificStatBits.Ident = 0;
        }
    }
    /* A RQST FAIL (request failure indication) bit set to one specifies that
     * the enclosure services process shall enable a visual indication that a
     * failure is present in the element. A RQST FAIL bit set to zero specifies
     * that the enclosure services process shall disable a visual indication that
     * a failure is present in the element, unless the enclosure services process
     * is itself detecting a failure in the element. Some failure indications in
     * the STATUS INFORMATION field are latched. Setting the RQST FAIL bit to one
     * and then setting it to zero shall reset any latched failure indications. */
    if( ptrEnclosureElementCntrlData->ElementSpecificCntrlBits.RqstFail == 1 )
    {
        if( sesEnclosureTurnOnFailureIndication(
            PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            ptrEnclosureDesc->ElementSpecificStatBits.FailReq = 1;
        }
    }
    else
    {
        ptrEnclosureDesc->ElementSpecificStatBits.FailReq = 0;
        sesEnclosureTurnOffFailureIndication( PtrElem->PtrControlUpdateParam );
    }
    /*
     * A RQST WARN (request warning indication) bit set to one specifies that
     * the enclosure services process shall enable a visual indication that a
     * warning is present in the element. A RQST WARN bit set to zero specifies
     * that the enclosure services process shall disable a visual indication that
     * a warning is present in the element, unless the enclosure services process
     * is itself detecting a warning in the element.
     */
    if( ptrEnclosureElementCntrlData->ElementSpecificCntrlBits.RqstWarn == 1 )
    {
        if( sesEnclosureTurnOnWarningIndication(
            PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            ptrEnclosureDesc->ElementSpecificStatBits.WarnReq = 1;
        }
    }
    else
    {
         ptrEnclosureDesc->ElementSpecificStatBits.WarnReq = 0;
         sesEnclosureTurnOffWarningIndication( PtrElem->PtrControlUpdateParam );
    }
    /* Process the element specific POWER CYCLE REQUEST */
    if( ptrEnclosureElementCntrlData->ElementSpecificCntrlBits.PowerCycleReq
        == SES_ENC_POWER_CYCLE_REQUEST_START )
    {
        U8 powerCycleDelayMinutes, powerOffDurationMinutes;
        /* Get the power cycle delay and power off duration time */
        powerCycleDelayMinutes = ptrEnclosureElementCntrlData
                ->ElementSpecificCntrlBits.PowerCycleDelay;
        powerOffDurationMinutes =  ptrEnclosureElementCntrlData
            ->ElementSpecificCntrlBits.PowerOffDuration;
        /* Schedule the power cycle */
        sesEnclosureSchedulePowerCycle(
                PtrElem->PtrControlUpdateParam,
                powerCycleDelayMinutes, powerOffDurationMinutes );
    }

    /* Cancel any Active power cycle request */
    if( ptrEnclosureElementCntrlData->ElementSpecificCntrlBits.PowerCycleReq ==
         SES_ENC_POWER_CYCLE_REQUEST_CANCEL )
    {
        sesEnclosureCancelPowerCycle( PtrElem->PtrControlUpdateParam );
    }
}


/**
 * @Name:  sesGenericStatusUpdateEnclosureElement()
 *
 * @Description: The top level driver for Enclosure
 *             type's 'Status updating' function. The function
 *             implements logic to do status update of an
 *             element object. The function is called by the
 *             periodic status updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericStatusUpdateEnclosureElement( PTR_SES_PROCESS_DESC PtrSESProcess,
                                             PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_ENCLOSURE_ELEMENT ptrEnclosureDesc = PtrElem->PtrElemDesc;
    U8 remainingTimeMinutes, powerOffDuration;
    /* Make common status update */
    sesGenericDoElementCommonStatusUpdate( PtrElem,
            sesEnclosureElementCheckForFailure,
            sesEnclosureElementCheckSwapping,
            sesEnclosureElementCritConditionExists,
            sesEnclosureElementNonCritConditionExists,
            sesEnclosureElementUnRecovConditionExists,
            sesEnclosureElementChkElementInstalled,
            sesEnclosureElementAvailable,
            PtrSESProcess );

    if( sesEnclosureElementIsIdentified(PtrElem->PtrControlUpdateParam) == TRUE )
    {
        ptrEnclosureDesc->ElementSpecificStatBits.Ident = 1;
    }
    else
    {
        ptrEnclosureDesc->ElementSpecificStatBits.Ident = 0;
    }
    /* Check for Failure Indication*/
    if( sesEnclosureElementIsFailureSensed(
       PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        sesEnclosureTurnOnFailureIndication( PtrElem->PtrControlUpdateParam );
        ptrEnclosureDesc->ElementSpecificStatBits.FailInd = 1;
    }
    else
    {
        ptrEnclosureDesc->ElementSpecificStatBits.FailInd = 0;
    }

    /* Check for warning indication */
    if( sesEnclosureElementIsWarningSensed(
        PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        sesEnclosureTurnOnWarningIndication( PtrElem->PtrControlUpdateParam );
        ptrEnclosureDesc->ElementSpecificStatBits.WarnInd = 1;
    }
    else
    {
        ptrEnclosureDesc->ElementSpecificStatBits.WarnInd = 0;
    }
    /* Get the Time until active power cycle start*/
    if(  sesEnclosureGetTimeUntilPowerCycle(
            PtrElem->PtrControlUpdateParam,
            &remainingTimeMinutes ) == TRUE )
    {
        ptrEnclosureDesc->ElementSpecificStatBits.TimeUntilPowerCycle =
            remainingTimeMinutes;
    }
    else
    {
        ptrEnclosureDesc->ElementSpecificStatBits.TimeUntilPowerCycle = 0;
    }
    /* Get the Power off Duration for an active request */
    sesEnclosureGetPowerOffDuration(
            PtrElem->PtrControlUpdateParam,
            &powerOffDuration );

    ptrEnclosureDesc->ElementSpecificStatBits.RqstdPowerOffDuration =
                powerOffDuration;

    /* update the common status with the element specific status */
    memcpy((PU8)&(PtrElem->CommonStatusBits.ElemSpecificStatusInfo),
       (PU8)&(ptrEnclosureDesc->ElementSpecificStatBits),
       sizeof(PtrElem->CommonStatusBits.ElemSpecificStatusInfo));
}


/*
 * TEMP SENSOR element top level driver
 */

/**
 * @Name:  sesGenericInitializeTempSensorElement()
 *
 * @Description: The top level driver for TempSensor type's
 *             'Initialize' function. The function implements
 *             logic to do SES related initializations and
 *             creating the context data for the element object.
 *             The function is called for each of the TempSensor
 *             element objects.
 *
 * @param PtrData - The manufacturing configuration data for
 *                this element object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_NO_MEM - Unable to make context info for the element.
 * @retval SES_PARSER_SUCCESS - Successful initialization.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeTempSensorElement(PU8 PtrData,
                                               PTR_SES_ELEMENT_LIST PtrElem )
{
    BOOL status;

    /* Prepare the parameter that will be passed to low level drivers
     * everytime a control or status update is done on this element */
    status = sesTempSensorElementMakeContextInfoForElement(
        PtrData, &PtrElem->PtrControlUpdateParam );
    if( status == FALSE )
    {
        return SES_PARSER_NO_MEM;
    }
    sesTempSensorElementInitialize( PtrElem->PtrControlUpdateParam );

    return SES_PARSER_SUCCESS;
}


/**
 * @Name:  sesGenericThresholdOutTempSensorElement()
 *
 * @Description: The top level driver for TEMP SENSOR type's
 *               Threshold Out function.The function implements
 *               logic to do SES Threshold Out control action
 *               for an element object. The function is called
 *               for each of the temperature Sensor element
 *               objects when Threshold Out diagnostic page is
 *               received.
 *
 * @param PtrThresholdOutBuf - Pointer to Threshold out control
 *                           data for an element object.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericThresholdOutTempSensorElement( PU8 PtrThresholdOutBuf,
                                              PTR_SES_ELEMENT_LIST PtrElem )
{
    sesTempSensorSetThresholdOutData( PtrThresholdOutBuf,
                                      PtrElem->PtrControlUpdateParam );
}


/**
 * @Name:  sesGenericThresholdInTempSensorElement()
 *
 * @Description: The top level driver for TEMP SENSOR type's
 *               Threshold In function. The function implements
 *               logic to do SES Threshold In for an element
 *               object. The function is called for each of the
 *               temperature Sensor element objects when
 *               Threshold In diagnostic page is requested.
 *
 * @param PtrThresholdInBuf - Pointer to Threshold status
 *                           element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericThresholdInTempSensorElement( PU8 PtrThresholdInBuf,
                                             PTR_SES_ELEMENT_LIST PtrElem )
{
    sesTempSensorGetThresholdInData( PtrThresholdInBuf,
                                     PtrElem->PtrControlUpdateParam );
}


/**
 * @Name:  sesGenericControlTempSensorElement()
 *
 * @Description: The top level driver for TempSensor type's
 *             'Control' function. The function implements logic
 *             to do SES control for an element object. The
 *             function is called for each of the TempSensor
 *             element objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object
 *                      send by initiator.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericControlTempSensorElement( U32 CntrlStatData,
                                         PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_TEMP_SENSOR_CONTROL_DATA ptrTempSensorElementCntrlData =
                            ( PTR_SES_TEMP_SENSOR_CONTROL_DATA )&CntrlStatData;
    PTR_SES_TEMP_SENSE_ELEMENT ptrTempSensorDesc = PtrElem->PtrElemDesc;
    /* The common control fields are handled. */
    sesGenericHandleCommonControl(
        (PTR_SES_ELEMENT_CONTROL_DATA)ptrTempSensorElementCntrlData,
        PtrElem,
        sesTempSensorEnableElement,
        sesTempSensorDisableElement,
        NULL );

    /* A RQST IDENT (request identify) bit set to one specifies that the enclosure
     * services process identify the element by a visual indication. A RQST IDENT
     * bit set to zero specifies that the enclosure services process not identify
     * the element by a visual indication. */
    if( ptrTempSensorElementCntrlData->ElementSpecificCntrlBits.RqstIdent == 1 )
    {
        if( sesTempSensorIdentifyElement(PtrElem->PtrControlUpdateParam) == TRUE )
        {
            ptrTempSensorDesc->ElementSpecificStatBits.Ident = 1;
        }
    }
    else
    {
        if( sesTempSensorDoNotIdentifyElement(
               PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            ptrTempSensorDesc->ElementSpecificStatBits.Ident = 0;
        }
    }
    /* A RQST FAIL (request failure indication) bit set to one specifies that
     * the enclosure services process shall enable a visual indication that a
     * failure is present in the element. A RQST FAIL bit set to zero specifies
     * that the enclosure services process shall disable a visual indication that
     * a failure is present in the element, unless the enclosure services process
     * is itself detecting a failure in the element. Some failure indications in
     * the STATUS INFORMATION field are latched. Setting the RQST FAIL bit to one
     * and then setting it to zero shall reset any latched failure indications. */
    if( ptrTempSensorElementCntrlData->ElementSpecificCntrlBits.RqstFail == 1 )
    {
        if( sesTempSensorTurnOnFailureIndication(
               PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            ptrTempSensorDesc->ElementSpecificStatBits.Fail = 1;
        }
    }
}


/**
 * @Name:  sesGenericStatusUpdateTempSensorElement()
 *
 * @Description: The top level driver for TEMPERATURE SENSOR
 *             type's 'Status updating' function. The function
 *             implements logic to do status update of an
 *             element object. The function is called by the
 *             periodic status updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericStatusUpdateTempSensorElement( PTR_SES_PROCESS_DESC PtrSESProcess,
                                              PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_TEMP_SENSE_ELEMENT ptrTempSensorDesc = PtrElem->PtrElemDesc;
    S32 sensedTemp;

    if( sesTempSensorElementIsIdentified(PtrElem->PtrControlUpdateParam) == TRUE )
    {
        ptrTempSensorDesc->ElementSpecificStatBits.Ident = 1;
    }
    else
    {
        ptrTempSensorDesc->ElementSpecificStatBits.Ident = 0;
    }
    if( sesTempSensorElementIsFailureSensed(
               PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        sesSetINFOBit( PtrSESProcess );
        ptrTempSensorDesc->ElementSpecificStatBits.Fail = 1;
        PtrElem->CommonStatusBits.ElemStatCode = sesTempSensorElementGetFailureCode(
                                        PtrElem->PtrControlUpdateParam );
    }
    else
    {
        sesTempSensorTurnOffFailureIndication( PtrElem->PtrControlUpdateParam );
        ptrTempSensorDesc->ElementSpecificStatBits.Fail = 0;
    }

    /* Get the temperature */
    sensedTemp = sesTempSensorGetTemperature(PtrElem->PtrControlUpdateParam);

    /* Make common status update */
    sesGenericDoElementCommonStatusUpdate( PtrElem,
                                           sesTempSensorElementCheckForFailure,
                                           sesTempSensorElementCheckSwapping,
                                           sesTempSensorElementCritConditionExists,
                                           sesTempSensorElementNonCritConditionExists,
                                           sesTempSensorElementUnRecovConditionExists,
                                           sesTempSensorElementChkElementInstalled,
                                           sesTempSensorElementAvailable,
                                           PtrSESProcess );

    if( sensedTemp != SES_TEMP_SENSOR_ERROR )
    {
        /* Clip min temperature */
        if( sensedTemp < SES_TEMPERATURE_SENSOR_MIN_READING )
        {
            sensedTemp = SES_TEMPERATURE_SENSOR_MIN_READING;
        }

        /* Our driver returns a max temperature of +127 deg celcius which is
         * lesser  than  the maximum that can be reported in SES temperature
         * sensor status. So, no need to clip max temperature.
         */

        /* Add 20 to sensed temperature for status reporting as per SES spec */
        /* The 'sensedTemp + 20' is being assigned to the 'Tempt' field even
         * though the 'Tempt' is U8 and 'sensedTemp' is S32. After this
         * assignment the value of 'Tempt' should be positive because as
         * per the SES spec, the 'Tempt' field indicates the temperature
         * at the sensor in degrees Celsius, offset by +20 degrees.
         * The range of the final assigned value of 'Tempt' field expresses
         * a temperature between +1(i.e. -19+20, 00h is reserved) and
         * +255(i.e. 235+20) degrees Celsius.
         */
        ptrTempSensorDesc->ElementSpecificStatBits.Tempt = sensedTemp + 20;
    }
    else
    {
        if( PtrElem->CommonStatusBits.ElemStatCode != SES_UNKNOWN)
        {
            PtrElem->CommonStatusBits.ElemStatCode = SES_UNKNOWN;
            PtrSESProcess->SendBroadCastSES = TRUE;
        }
    }

    /*
     *  Check and set the Failure & Warning Under/Over bits.
     *  This check is performed only if element status code is not unknown.
     */
    if( PtrElem->CommonStatusBits.ElemStatCode != SES_UNKNOWN )
    {
        /* Reset all bits first */
        ptrTempSensorDesc->ElementSpecificStatBits.UTFail = 0;
        ptrTempSensorDesc->ElementSpecificStatBits.OTFail = 0;
        ptrTempSensorDesc->ElementSpecificStatBits.UTWarn = 0;
        ptrTempSensorDesc->ElementSpecificStatBits.OTWarn = 0;

        if( sesTempSensorElementIsFailureOver(
                PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            /* Set FAIL OVER */
            ptrTempSensorDesc->ElementSpecificStatBits.OTFail = 1;
            /* set WARN OVER */
            ptrTempSensorDesc->ElementSpecificStatBits.OTWarn = 1;
        }
        else if( sesTempSensorElementIsWarningOver(
                     PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            /* Set WARN OVER */
            ptrTempSensorDesc->ElementSpecificStatBits.OTWarn = 1;
        }
        else if( sesTempSensorElementIsFailureUnder(
                     PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            /* Set FAIL UNDER */
            ptrTempSensorDesc->ElementSpecificStatBits.UTFail = 1;
            /* set WARN UNDER */
            ptrTempSensorDesc->ElementSpecificStatBits.UTWarn = 1;
        }
        else if( sesTempSensorElementIsWarningUnder(
                     PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            /* Set WARN UNDER */
            ptrTempSensorDesc->ElementSpecificStatBits.UTWarn = 1;
        }
    }

    /* update the common status with the element specific status */
    memcpy((PU8)&(PtrElem->CommonStatusBits.ElemSpecificStatusInfo),
       (PU8)&(ptrTempSensorDesc->ElementSpecificStatBits),
       sizeof(PtrElem->CommonStatusBits.ElemSpecificStatusInfo));
}


/*
 * VOLTAGE SENSOR element top level driver
 */

/**
 * @Name:  sesGenericInitializeVoltageSensorElement()
 *
 * @Description: The top level driver for VOLTAGE SENSOR type's' Initialize
 *               function. The function implements logic to do SES related
 *               initializations and creating the context data for the
 *               element object.
 *               The function is called for each of the Voltage Sensor element
 *               objects.
 *
 * @param PtrData - The manufacturing configuration data for this element
 *                 object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_SUCCESS
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeVoltageSensorElement(
                                          PU8 PtrData,
                                          PTR_SES_ELEMENT_LIST PtrElem )
{
    BOOL status;

    /* Prepare the parameter that will be passed to low level drivers
     * everytime a control or status update is done on this element */
    status = sesVoltageSensorElementMakeContextInfoForElement( PtrData,
        &PtrElem->PtrControlUpdateParam );
    if( status == FALSE )
    {
        return SES_PARSER_NO_MEM;
    }

    sesVoltageSensorElementInitialize( PtrElem->PtrControlUpdateParam );

    return SES_PARSER_SUCCESS;
}


/**
 * @Name:  sesGenericThresholdOutVoltageSensorElement()
 *
 * @Description: The top level driver for Voltage SENSOR type's
 *               Threshold Out function.The function implements
 *               logic to perform SES Threshold out control
 *               request for an element object. The function is
 *               called for each of the voltage Sensor element
 *               objects when Threshold out diagnostic page is
 *               received.
 *
 * @param PtrThresholdOutBuf - Pointer to Threshold out control
 *                           data for an element object.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericThresholdOutVoltageSensorElement( PU8 PtrThresholdOutBuf,
                                                 PTR_SES_ELEMENT_LIST PtrElem )
{
    sesVoltageSensorSetThresholdOutData( PtrThresholdOutBuf,
                                         PtrElem->PtrControlUpdateParam );
}


/**
 * @Name:  sesGenericThresholdInVoltageSensorElement()
 *
 * @Description: The top level driver for Voltage SENSOR type's
 *               Threshold In function.The function implements
 *               logic to do SES Threshold In for an element
 *               object. The function is called for each of the
 *               voltage Sensor element objects when Threshold
 *               In diagnostic page is requested.
 *
 * @param PtrThresholdInBuf - Pointer to Threshold status
 *                           element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericThresholdInVoltageSensorElement( PU8 PtrThresholdInBuf,
                                                PTR_SES_ELEMENT_LIST PtrElem )
{
    sesVoltageSensorGetThresholdInData( PtrThresholdInBuf,
                                        PtrElem->PtrControlUpdateParam );
}


/**
 * @Name:  sesGenericControlVoltageSensorElement()
 *
 * @Description: The top level driver for VOLTAGE SENSOR type's 'Control'
 *               function.The function implements logic to do SES control for an
 *               element object. The function is called for each of the Voltage
 *               Sensor element objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object send by
 *                        initiator.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericControlVoltageSensorElement( U32 CntrlStatData,
                                            PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_VOLTAGE_SENSOR_CONTROL_DATA ptrCntrlData =
                            (PTR_SES_VOLTAGE_SENSOR_CONTROL_DATA)&CntrlStatData;
    PTR_SES_VOLTAGE_SENSE_ELEMENT ptrVoltageSensorDesc = PtrElem->PtrElemDesc;

    /* The common control fields are handled. */
    sesGenericHandleCommonControl( (PTR_SES_ELEMENT_CONTROL_DATA)ptrCntrlData,
                                   PtrElem,
                                   sesVoltageSensorEnableElement,
                                   sesVoltageSensorDisableElement,
                                   NULL );

    /* A RQST IDENT (request identify) bit set to one specifies that the enclosure
     * services process identify the element by a visual indication. A RQST IDENT
     * bit set to zero specifies that the enclosure services process not identify
     * the element by a visual indication. */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstIdent == 1 )
    {
        BOOL isVoltageSensorElementIdentified;

        isVoltageSensorElementIdentified = sesVoltageSensorIdentifyElement(
                                PtrElem->PtrControlUpdateParam );
        if( isVoltageSensorElementIdentified == TRUE )
        {
            ptrVoltageSensorDesc->ElementSpecificStatBits.Ident = 1;
        }
    }
    else
    {
        BOOL isVoltageSensorElementIdentificationStopped;

        isVoltageSensorElementIdentificationStopped =
            sesVoltageSensorDoNotIdentifyElement(PtrElem->PtrControlUpdateParam);
        if( isVoltageSensorElementIdentificationStopped == TRUE )
        {
            ptrVoltageSensorDesc->ElementSpecificStatBits.Ident = 0;
        }
    }

    /* A RQST FAIL (request failure indication) bit set to one specifies that
     * the enclosure services process shall enable a visual indication that a
     * failure is present in the element. A RQST FAIL bit set to zero specifies
     * that the enclosure services process shall disable a visual indication that
     * a failure is present in the element, unless the enclosure services process
     * is itself detecting a failure in the element. Some failure indications in
     * the STATUS INFORMATION field are latched. Setting the RQST FAIL bit to one
     * and then setting it to zero shall reset any latched failure indications. */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstFail == 1 )
    {
        BOOL isFailureIndicated;

        isFailureIndicated = sesVoltageSensorTurnOnFailureIndication(
                                PtrElem->PtrControlUpdateParam );
        if( isFailureIndicated == TRUE )
        {
            ptrVoltageSensorDesc->ElementSpecificStatBits.Fail = 1;
        }
    }
}


/**
 * @Name:  sesGenericStatusUpdateVoltageSensorElement()
 *
 * @Description: The top level driver for VOLTAGE SENSOR type's 'Status updating
 *               function. The function implements logic to do status update of
 *               an element object. The function is called by the periodic
 *               status updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericStatusUpdateVoltageSensorElement(
                                          PTR_SES_PROCESS_DESC PtrSESProcess,
                                          PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_ELEMENT_LIST ptrCommonElement = PtrElem;
    PTR_SES_VOLTAGE_SENSE_ELEMENT ptrVoltageSensorDesc = PtrElem->PtrElemDesc;
    BOOL isIdentified;
    BOOL isFailureSensed;

    isIdentified = sesVoltageSensorElementIsIdentified(
                            PtrElem->PtrControlUpdateParam );

    if( isIdentified == TRUE )
    {
        ptrVoltageSensorDesc->ElementSpecificStatBits.Ident = 1;
    }
    else
    {
        ptrVoltageSensorDesc->ElementSpecificStatBits.Ident = 0;
    }

    isFailureSensed = sesVoltageSensorElementIsFailureSensed(
                                PtrElem->PtrControlUpdateParam );

    if( isFailureSensed == TRUE )
    {
        sesSetINFOBit(PtrSESProcess);
        ptrVoltageSensorDesc->ElementSpecificStatBits.Fail = 1;
        PtrElem->CommonStatusBits.ElemStatCode =
            sesVoltageSensorElementGetFailureCode(PtrElem->PtrControlUpdateParam);
    }
    else
    {
        sesVoltageSensorTurnOffFailureIndication(PtrElem->PtrControlUpdateParam);
        ptrVoltageSensorDesc->ElementSpecificStatBits.Fail = 0;
    }

    /* Get the voltage */
    ptrVoltageSensorDesc->ElementSpecificStatBits.Voltage =
        sesVoltageSensorGetVoltage( PtrElem->PtrControlUpdateParam );

    if( ptrVoltageSensorDesc->ElementSpecificStatBits.Voltage ==
                        UNKNOWN_VOLTAGE_RESULT )
    {
        if( PtrElem->CommonStatusBits.ElemStatCode != SES_UNKNOWN )
        {
            PtrElem->CommonStatusBits.ElemStatCode = SES_UNKNOWN;
            PtrSESProcess->SendBroadCastSES = TRUE;
        }
    }

    /* Make common status update */
    sesGenericDoElementCommonStatusUpdate(
                                PtrElem,
                                sesVoltageSensorElementCheckForFailure,
                                sesVoltageSensorElementCheckSwapping,
                                sesVoltageSensorElementCritConditionExists,
                                sesVoltageSensorElementNonCritConditionExists,
                                sesVoltageSensorElementUnRecovConditionExists,
                                sesVoltageSensorElementChkElementInstalled,
                                sesVoltageSensorElementAvailable,
                                PtrSESProcess );

    /**
     *  Check and set the Failure & Warning Under/Over bits.
     *  This check is performed only if element status code is not unknown.
     */
    if( ptrCommonElement->CommonStatusBits.ElemStatCode != SES_UNKNOWN )
    {
        /* reset all bits first */
        ptrVoltageSensorDesc->ElementSpecificStatBits.CRITUnder = 0;
        ptrVoltageSensorDesc->ElementSpecificStatBits.CRITOver = 0;
        ptrVoltageSensorDesc->ElementSpecificStatBits.WarnUnder = 0;
        ptrVoltageSensorDesc->ElementSpecificStatBits.WarnOver = 0;

        if( sesVoltageSensorElementIsCriticalOver(
                ptrCommonElement->PtrControlUpdateParam ) == TRUE )
        {
            /* set CRITICAL OVER */
            ptrVoltageSensorDesc->ElementSpecificStatBits.CRITOver = 1;
            /* set WARN OVER */
            ptrVoltageSensorDesc->ElementSpecificStatBits.WarnOver = 1;
        }
        else if( sesVoltageSensorElementIsWarningOver(
                     ptrCommonElement->PtrControlUpdateParam ) == TRUE )
        {
            /* set WARN OVER */
            ptrVoltageSensorDesc->ElementSpecificStatBits.WarnOver = 1;
        }
        else if( sesVoltageSensorElementIsCriticalUnder(
                     ptrCommonElement->PtrControlUpdateParam ) == TRUE )
        {
            /* set CRITICAL UNDER */
            ptrVoltageSensorDesc->ElementSpecificStatBits.CRITUnder = 1;
            /* set WARN UNDER */
            ptrVoltageSensorDesc->ElementSpecificStatBits.WarnUnder = 1;
        }
        else if( sesVoltageSensorElementIsWarningUnder(
                     ptrCommonElement->PtrControlUpdateParam ) == TRUE )
        {
            /* set WARN UNDER */
            ptrVoltageSensorDesc->ElementSpecificStatBits.WarnUnder = 1;
        }
    }

    /* update the common status with the element specific status */
    memcpy((PU8)&(PtrElem->CommonStatusBits.ElemSpecificStatusInfo),
       (PU8)&(ptrVoltageSensorDesc->ElementSpecificStatBits),
       sizeof(PtrElem->CommonStatusBits.ElemSpecificStatusInfo));
}


/*
 * CURRENT SENSOR element top level driver
 */

/**
 * @Name:  sesGenericInitializeCurrentSensorElement()
 *
 * @Description: The top level driver for CURRENT SENSOR type's' Initialize' .
 *               function The function implements logic to do SES related
 *               initializations and creating the context data for the
 *               element object.
 *               The function is called for each of the Current Sensor element
 *               objects.
 *
 * @param PtrData - The manufacturing configuration data for this element
 *                 object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_SUCCESS
 *
 * @note This is just a test function. It has multiple returns.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeCurrentSensorElement(PU8 PtrData,
                                          PTR_SES_ELEMENT_LIST PtrElem )
{
    BOOL status;

    /* Prepare the parameter that will be passed to low level drivers
     * everytime a control or status update is done on this element */
    status = sesCurrentSensorElementMakeContextInfoForElement( PtrData,
                &PtrElem->PtrControlUpdateParam);
    if(status == FALSE )
    {
        return SES_PARSER_NO_MEM;
    }

    sesCurrentSensorElementInitialize(PtrElem->PtrControlUpdateParam);

    return SES_PARSER_SUCCESS;
}


/**
 * @Name:  sesGenericThresholdOutCurrentSensorElement()
 *
 * @Description: The top level driver for CURRENT SENSOR type's
 *               Threshold Out function.The function implements
 *               logic to perform SES Threshold out control
 *               request for an element object. The function is
 *               called for each of the Current Sensor element
 *               objects when Threshold out diagnostic page is
 *               received.
 *
 * @param PtrThresholdOutBuf - Pointer to Threshold out control
 *                           data for an element object.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericThresholdOutCurrentSensorElement( PU8 PtrThresholdOutBuf,
                                                 PTR_SES_ELEMENT_LIST PtrElem )
{
    sesCurrentSensorSetThresholdOutData( PtrThresholdOutBuf,
                                         PtrElem->PtrControlUpdateParam );
}


/**
 * @Name:  sesGenericThresholdInCurrentSensorElement()
 *
 * @Description: The top level driver for CURRENT SENSOR type's
 *               Threshold In function.The function implements
 *               logic to do SES Threshold In for an element
 *               object. The function is called for each of the
 *               Current Sensor element objects when Threshold
 *               In diagnostic page is requested.
 *
 * @param PtrThresholdInBuf - Pointer to Threshold status
 *                           element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericThresholdInCurrentSensorElement( PU8 PtrThresholdInBuf,
                                                PTR_SES_ELEMENT_LIST PtrElem )
{
    sesCurrentSensorGetThresholdInData( PtrThresholdInBuf,
                                        PtrElem->PtrControlUpdateParam );
}


/**
 * @Name:  sesGenericControlCurrentSensorElement()
 *
 * @Description: The top level driver for CURRENT SENSOR type's 'Control'
 *               function.The function implements logic to do SES control for an
 *               element object. The function is called for each of the Current
 *               Sensor element objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object
 *                      send by initiator.
 * @param PtrElem - The element object instance.
 *
 * @note This is just a test function.
 *
 *****************************************************************************/
void sesGenericControlCurrentSensorElement( U32 CntrlStatData,
                                            PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_CURRENT_SENSOR_CONTROL_DATA ptrCntrlData =
                            (PTR_SES_CURRENT_SENSOR_CONTROL_DATA)&CntrlStatData;
    PTR_SES_CURRENT_SENSE_ELEMENT ptrCurrentSensorDesc = PtrElem->PtrElemDesc;

    /* The common control fields are handled. */
    sesGenericHandleCommonControl( (PTR_SES_ELEMENT_CONTROL_DATA)ptrCntrlData,
                                   PtrElem,
                                   sesCurrentSensorEnableElement,
                                   sesCurrentSensorDisableElement, NULL );

    /* A RQST IDENT (request identify) bit set to one specifies that the enclosure
     * services process identify the element by a visual indication. A RQST IDENT
     * bit set to zero specifies that the enclosure services process not identify
     * the element by a visual indication. */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstIdent == 1 )
    {
        BOOL isCurrentSensorElementIdentified;

        isCurrentSensorElementIdentified = sesCurrentSensorIdentifyElement(
                                PtrElem->PtrControlUpdateParam);

        if( isCurrentSensorElementIdentified == TRUE )
        {
            ptrCurrentSensorDesc->ElementSpecificStatBits.Ident = 1;
        }
    }
    else
    {
        BOOL isCurrentSensorElementIdentificationStopped;
        isCurrentSensorElementIdentificationStopped =
            sesCurrentSensorDoNotIdentifyElement(PtrElem->PtrControlUpdateParam);

        if( isCurrentSensorElementIdentificationStopped == TRUE )
        {
            ptrCurrentSensorDesc->ElementSpecificStatBits.Ident = 0;
        }
    }

    /* A RQST FAIL (request failure indication) bit set to one specifies that
     * the enclosure services process shall enable a visual indication that a
     * failure is present in the element. A RQST FAIL bit set to zero specifies
     * that the enclosure services process shall disable a visual indication that
     * a failure is present in the element, unless the enclosure services process
     * is itself detecting a failure in the element. Some failure indications in
     * the STATUS INFORMATION field are latched. Setting the RQST FAIL bit to one
     * and then setting it to zero shall reset any latched failure indications. */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstFail == 1 )
    {
        BOOL isFailureIndicated;

        isFailureIndicated = sesCurrentSensorTurnOnFailureIndication(
                                PtrElem->PtrControlUpdateParam);

        if( isFailureIndicated == TRUE )
        {
            ptrCurrentSensorDesc->ElementSpecificStatBits.Fail = 1;
        }
    }

    return;
}


/**
 * @Name:  sesGenericStatusUpdateCurrentSensorElement()
 *
 * @Description: The top level driver for CURRENT SENSOR type's 'Status updating
 *               function. The function implements logic to do status update of
 *               an element object. The function is called by the periodic
 *               status updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 * @note This function is just for test.
 *
 *****************************************************************************/
void sesGenericStatusUpdateCurrentSensorElement(PTR_SES_PROCESS_DESC PtrSESProcess,
                                                PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_CURRENT_SENSE_ELEMENT ptrCurrentSensorDesc = PtrElem->PtrElemDesc;
    BOOL isIdentified;
    BOOL isFailureSensed;

    /* Make common status update */
    sesGenericDoElementCommonStatusUpdate(PtrElem,
                                          sesCurrentSensorElementCheckForFailure,
                                          sesCurrentSensorElementCheckSwapping,
                                          sesCurrentSensorElementCritConditionExists,
                                          sesCurrentSensorElementNonCritConditionExists,
                                          sesCurrentSensorElementUnRecovConditionExists,
                                          sesCurrentSensorElementChkElementInstalled,
                                          sesCurrentSensorElementAvailable,
                                          PtrSESProcess );

    isIdentified = sesCurrentSensorElementIsIdentified(
                            PtrElem->PtrControlUpdateParam);

    if( isIdentified == TRUE )
    {
        ptrCurrentSensorDesc->ElementSpecificStatBits.Ident = 1;
    }
    else
    {
        ptrCurrentSensorDesc->ElementSpecificStatBits.Ident = 0;
    }


    isFailureSensed = sesCurrentSensorElementIsFailureSensed(
                                PtrElem->PtrControlUpdateParam);

    if( isFailureSensed == TRUE )
    {
        sesSetINFOBit(PtrSESProcess);
        ptrCurrentSensorDesc->ElementSpecificStatBits.Fail = 1;
        PtrElem->CommonStatusBits.ElemStatCode =
            sesCurrentSensorElementGetFailureCode(PtrElem->PtrControlUpdateParam);
    }
    else
    {
        sesCurrentSensorTurnOffFailureIndication(PtrElem->PtrControlUpdateParam);

        ptrCurrentSensorDesc->ElementSpecificStatBits.Fail = 0;
    }

    /* Get the current */
    ptrCurrentSensorDesc->ElementSpecificStatBits.Current =
        sesCurrentSensorGetCurrent(PtrElem->PtrControlUpdateParam);

    /* update the common status with the element specific status */
    memcpy((PU8)&(PtrElem->CommonStatusBits.ElemSpecificStatusInfo),
       (PU8)&(ptrCurrentSensorDesc->ElementSpecificStatBits),
       sizeof(PtrElem->CommonStatusBits.ElemSpecificStatusInfo));

    return;
}


/*
 * UPS element top level driver
 */

/**
 * @Name:  sesGenericInitializeUpsElement()
 *
 * @Description: The top level driver for UPS type's' Initialize' .
 *               function The function implements logic to do SES related
 *               initializations and creating the context data for the
 *               element object.
 *               The function is called for each UPS element object.
 *
 * @param PtrData - The manufacturing configuration data for this element
 *                 object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_SUCCESS
 * @retval SES_PARSER_NO_MEM
 *
 * @note This is just a test function. It has multiple returns.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeUpsElement( PU8 PtrData,
                                                  PTR_SES_ELEMENT_LIST PtrElem )
{
    BOOL status;

    /* Prepare the parameter that will be passed to low level drivers
     * everytime a control or status update is done on this element */
    status = sesUpsElementMakeContextInfoForElement( PtrData,
                                           &PtrElem->PtrControlUpdateParam);
    if( status == FALSE )
    {
        return SES_PARSER_NO_MEM;
    }

    sesUpsElementInitialize(PtrElem->PtrControlUpdateParam);

    return SES_PARSER_SUCCESS;
}


/**
 * @Name:  sesGenericThresholdOutUpsElement()
 *
 * @Description: The top level driver for UPS type's
 *               Threshold Out function.The function implements
 *               logic to perform SES Threshold out control
 *               request for an element object. The function is
 *               called for each of the UPS element
 *               objects when Threshold out diagnostic page is
 *               received.
 *
 * @param PtrThresholdOutBuf - Pointer to Threshold out control
 *                           data for an element object.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericThresholdOutUpsElement( PU8 PtrThresholdOutBuf,
                                       PTR_SES_ELEMENT_LIST PtrElem )
{
    sesUpsSetThresholdOutData( PtrThresholdOutBuf,
                               PtrElem->PtrControlUpdateParam );
}


/**
 * @Name:  sesGenericThresholdInUpsElement()
 *
 * @Description: The top level driver for UPS type's
 *               Threshold In function.The function implements
 *               logic to do SES Threshold In for an element
 *               object. The function is called for each of the
 *               UPS element objects when Threshold
 *               In diagnostic page is requested.
 *
 * @param PtrThresholdInBuf - Pointer to Threshold status
 *                           element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericThresholdInUpsElement( PU8 PtrThresholdInBuf,
                                      PTR_SES_ELEMENT_LIST PtrElem )
{
    sesUpsGetThresholdInData( PtrThresholdInBuf,
                              PtrElem->PtrControlUpdateParam );
}


/**
 * @Name:  sesGenericControlUpsElement()
 *
 * @Description: The top level driver for UPS type's 'Control'
 *               function.The function implements logic to do SES control for an
 *               element object. The function is called for each of the UPS
 *               element objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object
 *                      send by initiator.
 * @param PtrElem - The element object instance.
 *
 * @note This is just a test function.
 *
 *****************************************************************************/
void sesGenericControlUpsElement( U32 CntrlStatData,
                                  PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_UPS_CONTROL_DATA ptrUpsElementCntrlData =
                            (PTR_SES_UPS_CONTROL_DATA)&CntrlStatData;
    PTR_SES_UPS_ELEMENT ptrUpsDesc = PtrElem->PtrElemDesc;

    /*
    * The common control fields are handled.
    */
    sesGenericHandleCommonControl(
        (PTR_SES_ELEMENT_CONTROL_DATA)ptrUpsElementCntrlData,
        PtrElem,
        sesUpsEnableElement,
        sesUpsDisableElement, NULL );
    /*
     * A RQST IDENT (request identify) bit set to one specifies that the enclosure
     * services process identify the element by a visual indication. A RQST IDENT
     * bit set to zero specifies that the enclosure services process not identify
     * the element by a visual indication.
     */
    if( ptrUpsElementCntrlData->ElementSpecificCntrlBits.RqstIdent == 1 )
    {
        BOOL isUpsElementIdentified;

        isUpsElementIdentified = sesUpsIdentifyElement(
                                PtrElem->PtrControlUpdateParam);

        if( isUpsElementIdentified == TRUE )
        {
            ptrUpsDesc->ElementSpecificStatBits.Ident = 1;
        }
    }
    else
    {
        BOOL isUpsElementIdentificationStopped;
        isUpsElementIdentificationStopped = sesUpsDoNotIdentifyElement(
                                PtrElem->PtrControlUpdateParam);

        if( isUpsElementIdentificationStopped == TRUE )
        {
            ptrUpsDesc->ElementSpecificStatBits.Ident = 0;
        }
    }
    /*
     * A RQST FAIL (request failure indication) bit set to one specifies that
     * the enclosure services process shall enable a visual indication that a
     * failure is present in the element. A RQST FAIL bit set to zero specifies
     * that the enclosure services process shall disable a visual indication that
     * a failure is present in the element, unless the enclosure services process
     * is itself detecting a failure in the element. Some failure indications in
     * the STATUS INFORMATION field are latched. Setting the RQST FAIL bit to one
     * and then setting it to zero shall reset any latched failure indications.
     */
    if( ptrUpsElementCntrlData->ElementSpecificCntrlBits.RqstFail == 1 )
    {
        BOOL isFailureIndicated;

        isFailureIndicated = sesUpsTurnOnFailureIndication(
                                PtrElem->PtrControlUpdateParam);

        if( isFailureIndicated == TRUE )
        {
            ptrUpsDesc->ElementSpecificStatBits.Fail = 1;
        }
    }
}


/**
 * @Name:  sesGenericStatusUpdateUpsElement()
 *
 * @Description: The top level driver for UPS type's 'Status updating
 *               function. The function implements logic to do status update of
 *               an element object. The function is called by the periodic
 *               status updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 * @note This function is just for test.
 *
 *****************************************************************************/
void sesGenericStatusUpdateUpsElement( PTR_SES_PROCESS_DESC PtrSESProcess,
                                       PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_UPS_ELEMENT ptrUpsDesc = PtrElem->PtrElemDesc;
    void *ptrControlUpdateParam = PtrElem->PtrControlUpdateParam;
    BOOL isIdentified;
    BOOL isFailureSensed;

    /*
     * Make common status update
     */
    sesGenericDoElementCommonStatusUpdate( PtrElem,
                                           sesUpsElementCheckForFailure,
                                           sesUpsElementCheckSwapping,
                                           sesUpsElementCritConditionExists,
                                           sesUpsElementNonCritConditionExists,
                                           sesUpsElementUnRecovConditionExists,
                                           sesUpsElementChkElementInstalled,
                                           sesUpsElementAvailable,
                                           PtrSESProcess );
    isIdentified = sesUpsElementIsIdentified( ptrControlUpdateParam );
    if( isIdentified == TRUE )
    {
        ptrUpsDesc->ElementSpecificStatBits.Ident = 1;
    }
    else
    {
        ptrUpsDesc->ElementSpecificStatBits.Ident = 0;
    }
    isFailureSensed = sesUpsElementIsFailureSensed( ptrControlUpdateParam );
    if( isFailureSensed == TRUE )
    {
        ptrUpsDesc->ElementSpecificStatBits.Fail = 1;
        PtrElem->CommonStatusBits.ElemStatCode =
            sesUpsElementGetFailureCode( ptrControlUpdateParam );
    }
    else
    {
        sesUpsTurnOffFailureIndication( ptrControlUpdateParam );
        ptrUpsDesc->ElementSpecificStatBits.Fail = 0;
    }
    ptrUpsDesc->ElementSpecificStatBits.BatteryStatus  =
        sesUpsElementBatteryStatus( ptrControlUpdateParam );
    ptrUpsDesc->ElementSpecificStatBits.InterfaceFail  =
        sesUpsElementInterfaceFailure( ptrControlUpdateParam );
    ptrUpsDesc->ElementSpecificStatBits.Warning        =
        sesUpsElementUpsWarning( ptrControlUpdateParam );
    ptrUpsDesc->ElementSpecificStatBits.UpsFailure     =
        sesUpsElementUpsFailure( ptrControlUpdateParam );
    ptrUpsDesc->ElementSpecificStatBits.DcFailure      =
        sesUpsElementDcFailure( ptrControlUpdateParam );
    ptrUpsDesc->ElementSpecificStatBits.AcFailure      =
        sesUpsElementAcFailure( ptrControlUpdateParam );
    ptrUpsDesc->ElementSpecificStatBits.AcQuality      =
        sesUpsElementAcQuality( ptrControlUpdateParam );
    ptrUpsDesc->ElementSpecificStatBits.AcHigh         =
        sesUpsElementAcHigh( ptrControlUpdateParam );
    ptrUpsDesc->ElementSpecificStatBits.AcLow          =
        sesUpsElementAcLow( ptrControlUpdateParam );
    ptrUpsDesc->ElementSpecificStatBits.BatteryPF      =
        sesUpsElementBatteryPredictedFailure( ptrControlUpdateParam );
    ptrUpsDesc->ElementSpecificStatBits.BatteryFailure =
        sesUpsElementBatteryFailure( ptrControlUpdateParam );

    if( ptrUpsDesc->ElementSpecificStatBits.Fail          ||
        ptrUpsDesc->ElementSpecificStatBits.InterfaceFail ||
        ptrUpsDesc->ElementSpecificStatBits.Warning       ||
        ptrUpsDesc->ElementSpecificStatBits.UpsFailure    ||
        ptrUpsDesc->ElementSpecificStatBits.DcFailure     ||
        ptrUpsDesc->ElementSpecificStatBits.AcFailure     ||
        ptrUpsDesc->ElementSpecificStatBits.AcQuality     ||
        ptrUpsDesc->ElementSpecificStatBits.AcHigh        ||
        ptrUpsDesc->ElementSpecificStatBits.AcLow         ||
        ptrUpsDesc->ElementSpecificStatBits.BatteryPF     ||
        ptrUpsDesc->ElementSpecificStatBits.BatteryFailure )
    {
        sesSetINFOBit(PtrSESProcess);
    }

    /* update the common status with the element specific status */
    memcpy((PU8)&(PtrElem->CommonStatusBits.ElemSpecificStatusInfo),
       (PU8)&(ptrUpsDesc->ElementSpecificStatBits),
       sizeof(PtrElem->CommonStatusBits.ElemSpecificStatusInfo));
}


/*
 * CONNECTOR element top level driver
 */

/**
 * @Name:  sesGenericInitializeConnectorElement()
 *
 * @Description: The top level driver for CONNECTOR type's
 *             'Initialize' function. The function implements
 *             logic to do SES related initializations and
 *             creating the context data for the element object.
 *             The function is called for each of the CONNECTOR
 *             element objects.
 *
 * @param PtrData - The manufacturing configuration data for
 *                this element object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_NO_MEM - Unable to make context info
 * @retval SES_PARSER_SUCCESS - Successful initialization.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeConnectorElement( PU8 PtrData,
                                          PTR_SES_ELEMENT_LIST PtrElem )
{
    BOOL status;

    /* Prepare the parameter that will be passed to low level drivers
     * everytime a control or status update is done on this element */
    status = sesConnectorElementMakeContextInfoForElement( PtrData,
                &PtrElem->PtrControlUpdateParam );
    if( status == FALSE )
    {
        return SES_PARSER_NO_MEM;
    }
    sesConnectorElementInitialize( PtrElem->PtrControlUpdateParam );
    return SES_PARSER_SUCCESS;
}


/**
 * @Name:  sesGenericControlConnectorElement()
 *
 * @Description: The top level driver for CONNECTOR type's
 *             'Control' function. The function implements logic
 *             to do SES control for an element object. The
 *             function is called for each of the CONNECTOR
 *             element objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object
 *                      send by initiator.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericControlConnectorElement( U32 CntrlStatData,
                                        PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_CONNECTOR_CONTROL_DATA ptrCntrlData =
                                ( PTR_SES_CONNECTOR_CONTROL_DATA )&CntrlStatData;
    PTR_SES_CONNECTOR_ELEMENT ptrConnectorDesc = PtrElem->PtrElemDesc;

    /* The common control fields are handled. */
    sesGenericHandleCommonControl( (PTR_SES_ELEMENT_CONTROL_DATA)ptrCntrlData,
                                   PtrElem,
                                   sesConnectorEnableElement,
                                   sesConnectorDisableElement, NULL );
    /*
     * A RQST IDENT (request identify) bit set to one specifies that the enclosure
     * services process identify the element by a visual indication. A RQST IDENT
     * bit set to zero specifies that the enclosure services process not identify
     * the element by a visual indication.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstIdent == 1 )
    {
        if( sesConnectorIdentifyElement(PtrElem->PtrControlUpdateParam) == TRUE )
        {
            ptrConnectorDesc->ElementSpecificStatBits.Ident = 1;
        }
    }
    else
    {
        if( sesConnectorDoNotIdentifyElement(
                PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            ptrConnectorDesc->ElementSpecificStatBits.Ident = 0;
        }
    }
    /*
     * A RQST FAIL (request failure indication) bit set to one specifies that
     * the enclosure services process shall enable a visual indication that a
     * failure is present in the element. A RQST FAIL bit set to zero specifies
     * that the enclosure services process shall disable a visual indication that
     * a failure is present in the element, unless the enclosure services process
     * is itself detecting a failure in the element. Some failure indications in
     * the STATUS INFORMATION field are latched. Setting the RQST FAIL bit to one
     * and then setting it to zero shall reset any latched failure indications.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstFail == 1 )
    {
        if( sesConnectorTurnOnFailureIndication(
                 PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            ptrConnectorDesc->ElementSpecificStatBits.Fail = 1;
        }
    }
}


/**
 * @Name:  sesGenericStatusUpdateConnectorElement()
 *
 * @Description: The top level driver for CONNECTOR
 *             type's 'Status updating' function. The function
 *             implements logic to do status update of an
 *             element object. The function is called by the
 *             periodic status updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericStatusUpdateConnectorElement( PTR_SES_PROCESS_DESC PtrSESProcess,
                                             PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_CONNECTOR_ELEMENT ptrConnectorDesc = PtrElem->PtrElemDesc;

    /* Make common status update */
    sesGenericDoElementCommonStatusUpdate( PtrElem,
                                        sesConnectorElementCheckForFailure,
                                        sesConnectorElementCheckSwapping,
                                        sesConnectorElementCritConditionExists,
                                        sesConnectorElementNonCritConditionExists,
                                        sesConnectorElementUnRecovConditionExists,
                                        sesConnectorElementChkElementInstalled,
                                        sesConnectorElementAvailable,
                                        PtrSESProcess );
    if( sesConnectorElementIsIdentified(PtrElem->PtrControlUpdateParam) == TRUE )
    {
        ptrConnectorDesc->ElementSpecificStatBits.Ident = 1;
    }
    else
    {
        ptrConnectorDesc->ElementSpecificStatBits.Ident = 0;
    }
    if( sesConnectorElementIsFailureSensed(
                PtrElem->PtrControlUpdateParam ) == TRUE )
    {
        sesSetINFOBit( PtrSESProcess );
        ptrConnectorDesc->ElementSpecificStatBits.Fail = 1;
        PtrElem->CommonStatusBits.ElemStatCode =
            sesConnectorElementGetFailureCode( PtrElem->PtrControlUpdateParam );
    }
    else
    {
        sesConnectorTurnOffFailureIndication( PtrElem->PtrControlUpdateParam );
        ptrConnectorDesc->ElementSpecificStatBits.Fail = 0;
    }
    /* update the common status with the element specific status */
    memcpy((PU8)&(PtrElem->CommonStatusBits.ElemSpecificStatusInfo),
       (PU8)&(ptrConnectorDesc->ElementSpecificStatBits),
       sizeof(PtrElem->CommonStatusBits.ElemSpecificStatusInfo));
}


#ifdef SES_SAS_EXPANDER_SUPPORTED  /* SES Expander elements are not supported in Atlas */
/*
 * Top level functions for Expander elements
 */
/**
 * @Name:  sesGenericInitializeExpanderElement()
 *
 * @Description: The top level driver for EXPANDER type's
 *             'Initialize' function. The function implements
 *             logic to do SES related initializations and
 *             creating the context data for the element object.
 *             The function is called for each of the EXPANDER
 *             element objects.
 *
 * @param PtrData - The manufacturing configuration data for
 *                this element object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_NO_MEM - Unable to make context info
 * @retval SES_PARSER_SUCCESS - Successful initialization.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeExpanderElement( PU8 PtrData,
                                        PTR_SES_ELEMENT_LIST PtrElem )
{
    BOOL status;

    /* Prepare the parameter that will be passed to low level drivers
     * everytime a control or status update is done on this element */
    status = sesExpanderElementMakeContextInfoForElement( PtrData,
                &PtrElem->PtrControlUpdateParam );
    if( status == FALSE )
    {
        return SES_PARSER_NO_MEM;
    }
    sesExpanderElementInitialize( PtrElem->PtrControlUpdateParam );
    return SES_PARSER_SUCCESS;
}


/**
 * @Name:  sesGenericControlExpanderElement()
 *
 * @Description: The top level driver for EXPANDER type's
 *             'Control' function. The function implements logic
 *             to do SES control for an element object. The
 *             function is called for each of the EXPANDER
 *             element objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object
 *                      send by initiator.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericControlExpanderElement( U32 CntrlStatData,
                                       PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_EXPANDER_CONTROL_DATA ptrCntrlData =
                                ( PTR_SES_EXPANDER_CONTROL_DATA )&CntrlStatData;
    PTR_SES_EXPANDER_ELEMENT ptrExpanderDesc = PtrElem->PtrElemDesc;
   /* The common control fields are handled. */
    sesGenericHandleCommonControl( (PTR_SES_ELEMENT_CONTROL_DATA)ptrCntrlData,
                                   PtrElem,
                                   sesExpanderEnableElement,
                                   sesExpanderDisableElement, NULL );
    /*
     * A RQST IDENT (request identify) bit set to one specifies that the enclosure
     * services process identify the element by a visual indication. A RQST IDENT
     * bit set to zero specifies that the enclosure services process not identify
     * the element by a visual indication.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstIdent == 1 )
    {
        if( sesExpanderIdentifyElement(PtrElem->PtrControlUpdateParam) == TRUE )
        {
            ptrExpanderDesc->ElementSpecificStatBits.Ident = 1;
        }
    }
    else
    {
        if( sesExpanderDoNotIdentifyElement(
               PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            ptrExpanderDesc->ElementSpecificStatBits.Ident = 0;
        }
    }
    /*
     * A RQST FAIL (request failure indication) bit set to one specifies that
     * the enclosure services process shall enable a visual indication that a
     * failure is present in the element. A RQST FAIL bit set to zero specifies
     * that the enclosure services process shall disable a visual indication that
     * a failure is present in the element, unless the enclosure services process
     * is itself detecting a failure in the element. Some failure indications in
     * the STATUS INFORMATION field are latched. Setting the RQST FAIL bit to one
     * and then setting it to zero shall reset any latched failure indications.
     */
    if( ptrCntrlData->ElementSpecificCntrlBits.RqstFail == 1 )
    {
        if( sesExpanderTurnOnFailureIndication(
              PtrElem->PtrControlUpdateParam ) == TRUE )
        {
            ptrExpanderDesc->ElementSpecificStatBits.Fail = 1;
        }
    }
}


/**
 * @Name:  sesGenericStatusUpdateExpanderElement()
 *
 * @Description: The top level driver for EXPANDER
 *             type's 'Status updating' function. The function
 *             implements logic to do status update of an
 *             element object. The function is called by the
 *             periodic status updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericStatusUpdateExpanderElement( PTR_SES_PROCESS_DESC PtrSESProcess,
                                            PTR_SES_ELEMENT_LIST PtrElem )
{
    PTR_SES_EXPANDER_ELEMENT ptrExpanderDesc = PtrElem->PtrElemDesc;

    /* Make common status update */
    sesGenericDoElementCommonStatusUpdate(PtrElem,
                                        sesExpanderElementCheckForFailure,
                                        sesExpanderElementCheckSwapping,
                                        sesExpanderElementCritConditionExists,
                                        sesExpanderElementNonCritConditionExists,
                                        sesExpanderElementUnRecovConditionExists,
                                        sesExpanderElementChkElementInstalled,
                                        sesExpanderElementAvailable,
                                        PtrSESProcess);
    if( sesExpanderElementIsIdentified(PtrElem->PtrControlUpdateParam) == TRUE )
    {
        ptrExpanderDesc->ElementSpecificStatBits.Ident = 1;
    }
    else
    {
        ptrExpanderDesc->ElementSpecificStatBits.Ident = 0;
    }
    if( sesExpanderElementIsFailureSensed(PtrElem->PtrControlUpdateParam) == TRUE )
    {
        sesSetINFOBit( PtrSESProcess );
        ptrExpanderDesc->ElementSpecificStatBits.Fail = 1;
        PtrElem->CommonStatusBits.ElemStatCode =
            sesExpanderElementGetFailureCode( PtrElem->PtrControlUpdateParam );
    }
    else
    {
        sesExpanderTurnOffFailureIndication( PtrElem->PtrControlUpdateParam );
        ptrExpanderDesc->ElementSpecificStatBits.Fail = 0;
    }

    /* update the common status with the element specific status */
    memcpy((PU8)&(PtrElem->CommonStatusBits.ElemSpecificStatusInfo),
       (PU8)&(ptrExpanderDesc->ElementSpecificStatBits),
       sizeof(PtrElem->CommonStatusBits.ElemSpecificStatusInfo));

}
#endif /* End of SAS expander #if0 */


/**
 * @Name:  sesIsElementAccessible()
 *
 * @Description: This top-level driver function shall be linked to every element.
 *               It shall check if the given element is accessible for the
 *               current request. As of now, only zoning check is done; it is
 *               checked if the phy to which the element is connected is
 *               accessible to the given zone group. For internal elements (which
 *               are not phy connected) this function shall simply return TRUE
 *               for now. In future, if SAS based address spoofing is introduced,
 *               further checks can be done in case of internal elements.
 *
 * @param PtrElement SES element for which the access is to be checked.
 *
 * @retval TRUE if the SES element is accessible as per zoning config or
 *              if the SES element is an internal (not phy connected) element.
 * @retval FALSE if the SES element is not accessible as per zoning config.
 *
 ******************************************************************************/
BOOL sesIsElementAccessible( PTR_SES_ELEMENT_LIST   PtrElement )
{
    U32 elementPortNum;
    BOOL isAccessible = TRUE, performAccessCheck = TRUE;
    /* NOTE: When more SES elements are added, and if they represent
     * phy connected devices, please add them to the following
     * switch case.  */

    switch( PtrElement->PtrParent->ElementType )
    {
        /* Check for a phy connected device. Note that a device may be
         * connected using a wide-port in which case it is connected to
         * multiple phys and not just one. However, in a valid zone
         * config, all phys of a wide-port will belong to the same
         * zone group. Hence, we just pick the first phy in the
         * phy-list of our element for further checking.  */
        case DEVICE_SLOT_ELEMENT:
            elementPortNum = ((PTR_SES_DEVICE_ELEMENT)
                              ( PtrElement->PtrElemDesc ))->PtrPortNums[ 0 ];
            break;
        case ARRAY_DEVICE_ELEMENT:
            elementPortNum = ((PTR_SES_ARRAY_DEVICE_ELEMENT)
                              ( PtrElement->PtrElemDesc ))->PtrPortNums[ 0 ];
            break;
        case CONNECTOR_ELEMENT:
            elementPortNum = ((PTR_SES_CONNECTOR_ELEMENT)
                              ( PtrElement->PtrElemDesc ))->PtrPortNums[ 0 ];
            break;
        default:
        {
            /* Not a phy connected device */

            /* Do  nothing  for now. In future, access restrictions like SAS
             * based address spoofing can be implemented here. For e.g. only
             * initiators  with  SAS  address X or Y can control the element
             * [where  X and Y are SAS addresses of two initiators]. This is
             * out-of-scope  of  SES zoning, but could be a desired feature.
             * Hence this provision.  */
            performAccessCheck = FALSE;
        }
    }

    if( performAccessCheck == TRUE )
    {
        /* Zoning is not used for Dragon. Future implementation should occur
         * here. */
        isAccessible = TRUE;
    }

    UNUSED_VARIABLE(elementPortNum);
    return isAccessible;
}

