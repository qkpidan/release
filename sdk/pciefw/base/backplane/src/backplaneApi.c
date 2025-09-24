/***************************************************************************
 *                                                                         *
 *  (c) 2018-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  backplaneApi.c
 *          Title:  Include file for backplane support
 *     Programmer:  Srinivas Desai
 *  Creation Date:  December 21, 2018
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  02/23/23  SS    DCSG01412914: Add PERST control function support for
 *                  direct attach backplane
 *  09/27/21  KB    DCSG01046738: Update doxygen documentation
 *  03/25/20  SR    DCSG00086595: The Atlas SDK backplane library is always
 *                  enabled even when the platform disables it
 *  12/15/19  VP    PEXSW-1312: Update APIs for new scheduler and LED refactor
 *  10/14/19  VP    PEXSW-1458: Update VMD cmd process API signature
 *  09/15/19  VP    PEXSW-1420: Validate LED callback func ptrs before invoking
 *  09/03/19  VP    PEXSW-1396: Change Set LED routine to log an error only
 *                  when a Backplane is detected on that connector
 *  07/01/19  VP    PEXSW-1299: Added API to check for backplane connectivity
 *  06/22/19  SH    PEXSW-1104: Added API to set LED pattern
 *  06/16/19  VP    PEXSW-610:  Add new APIs to qeuery/set backplane drive power
 *                  disable feature, to query link capability and backplane type.
 *  05/21/19  VP    PEXSW-1170: Replace persistent log with memory trace.
 *                  Updates for parameter changes in LED state update function.
 *  01/24/19  SRD   PEXSW-508:  Add VMD, NPEM APIs for LED control
 *  01/09/19  SRD   PEXSW-416:  Implement the new APIs to control LED management
 *                  as defined in the Atlas UBM design document.
 *  12/21/18  SRD   PEXSW-50:   Initial version
 *
 * Description
 * ------------
 *  This file contains code for API functions
 *
 *-----------------------------------------------------------------------------
 */

#include "backplane.h"
#include "daBackplane.h"
#include "backplaneTraceDebug.h"

/******************************************************************************
 *
 * @Name:         bplaneiPrepareBackplane
 *
 * @Description:  This routine detects any backplane connected to
 *                physical connectors based on the configuration page
 *                and collects the information about backplane slots
 *
 * @return :     returns the backplane status code
 *
 *****************************************************************************/
BPLANE_STATUS bplaneiPrepareBackplane (void)
{
    BPLANE_STATUS status;

    /** Probing started */
    BPL_TRACE0_MACRO(
        HALI_TRACE_SEVERITY_INFO,
        BPL_TRACE_STR_PROBE_START,
        BPL_TRACE_MASK_GENERAL
        );

    status = bplanePrepareBackplane ();

    /** Probing completed */
    BPL_TRACE0_MACRO(
        HALI_TRACE_SEVERITY_INFO,
        BPL_TRACE_STR_PROBE_END,
        BPL_TRACE_MASK_GENERAL
        );
    return status;

}

/******************************************************************************
 *
 * @Name:         bplaneiInitializeModule
 *
 * @Description:  This routine prepares the backplane module to create
 *                ISR and thread to handle LED management and surprise
 *                hot plug and hot remove of the drives on the backplane
 *
 * @return :     returns the backplane status code
 *
 *****************************************************************************/
BPLANE_STATUS bplaneiInitializeModule (void)
{
    BPLANE_STATUS status;

    /** Initialization started */
    BPL_TRACE0_MACRO(
        HALI_TRACE_SEVERITY_INFO,
        BPL_TRACE_STR_INIT_START,
        BPL_TRACE_MASK_GENERAL
        );

    status = bplaneInitializeModule ();

    /** Initialization completed */
    BPL_TRACE0_MACRO(
        HALI_TRACE_SEVERITY_INFO,
        BPL_TRACE_STR_INIT_END,
        BPL_TRACE_MASK_GENERAL
        );

    return status;
}

/******************************************************************************
 *
 * @Name:         bplaneiIsBackplaneConnected
 *
 * @Description:  This API queries the backplane module to determine if
 *                any I2C-managed backplanes are configured on the connector
 *                for the starting lane number passed
 *
 * @param         StartLaneNum : Starting physical lane number for the connector
 *                to probe for the backplane presence
 * @param         PtrPtrConnector: A opaque pointer to pointer to BP Connector
 *
 * @retval TRUE   A supported backplane is connected.
 *
 * @retval FALSE  No supported backplane is connected or error
 *                communicating with the backplane controller.
 *
 *****************************************************************************/
BOOL
bplaneiIsBackplaneConnected(
    U8 StartLaneNum,
    void **PtrPtrConnector
    )
{
    BOOL bplaneConnected = FALSE;
    PTR_BPLANE_CONNECTOR ptrConnector = NULL;
    *PtrPtrConnector = NULL;

    ptrConnector = bplaneGetHfcConnector( StartLaneNum );
    if (ptrConnector)
    {
        *PtrPtrConnector = ptrConnector;

        bplaneConnected = (ptrConnector->PtrManagedHfc != NULL);
    }

    return bplaneConnected;
}

/******************************************************************************
 *
 * @Name:         bplaneiQueryLaneCapability
 *
 * @Description:  This routine returns lane width and link speed for the
 *                starting lane number passed to this module
 *
 * @param StartLaneNum : Starting physical lane number corresponding to
 *                       the Drive Facing Connector for which lane
 *                       capabilities need to be returned
 * @param PtrLaneWidth : Maximum Supported Lane width for the DFC
 * @param ptrLinkSpeed : Maximum Supported Link speed for the DFC
 *
 * @retval        BPLANE_STATUS_SUCCESS - Returns Maximum Supported Lane Width
 *                                        and Link Speed
 *                BPLANE_STATUS_FAILED -  Backplane communication has failed
 *                BPLANE_STATUS_NOT_ENABLED - Backplane support is not enabled
 *
 * @return :      returns the backplane status code
 *
 *****************************************************************************/
BPLANE_STATUS bplaneiQueryLaneCapability(
                U8 StartLaneNum, U8 *PtrLaneWidth, U8 *ptrLinkSpeed )
{
    BPLANE_STATUS status = BPLANE_STATUS_NOT_ENABLED;

    if(PtrLaneWidth != NULL && ptrLinkSpeed != NULL)
    {
        status = bplaneQueryLaneCapability( StartLaneNum, PtrLaneWidth, ptrLinkSpeed );
    }

    return status;
}

/******************************************************************************
 *
 * @Name:         bplaneiQueryDriveStatus
 *
 * @Description:  This routine returns whether physical drive is installed
 *                on this physical lane or not
 *
 * @param:        StartLaneNum : Starting physical lane number for which
 *                               device information to be returned
 *
 * @retval:       BPLANE_DRIVE_TYPE_SLOT_EMPTY : If no drive installed on the
 *                                               physical lane
 *                BPLANE_DRIVE_TYPE_QUAD_PCIE  : Quad PCIe drive installed on
 *                                               the physical lane
 *                BPLANE_DRIVE_TYPE_UNSUPPORTED : This feature is not supported
 *
 *****************************************************************************/
BPLANE_DRIVES_TYPE bplaneiQueryDriveStatus (U8 StartLaneNum)
{
    return(bplaneQueryDriveStatus (StartLaneNum));
}

/******************************************************************************
 *
 * @Name:         bplaneiIsSlotPowerCapable
 *
 * @Description:  This API queries the backplane controller to determine if
 *                the slot power can be controlled for a specific slot.
 *
 *
 * @param StartLaneNum : Starting physical lane number for the drive slot
 *                       to be queried for power control capability
 *
 * @retval TRUE   Slot power can be controlled for the drive slot.
 *
 * @retval FALSE  The power can not be controlled or an error occurred while
 *                communicating with the backplane controller.
 *
 *****************************************************************************/
BOOL bplaneiIsSlotPowerCapable( U8 StartLaneNum )
{
    return(bplaneIsSlotPowerCapable( StartLaneNum ));
}

/******************************************************************************
 *
 * @Name:         bplaneiDeviceTurnOn
 *
 * @Description:  This routine turns on the device installed on the physical
 *                lane
 *
 * @param StartLaneNum : Starting physical lane number for which
 *                       device has to be turned on
 *
 * @return :     returns the backplane status code
 *
 *****************************************************************************/
BPLANE_STATUS bplaneiDeviceTurnOn (U8 StartLaneNum)
{
    return(bplaneDeviceTurnOn (StartLaneNum));

}

/******************************************************************************
 *
 * @Name:         bplaneiDeviceTurnOff
 *
 * @Description:  This routine turns off the device installed on the physical
 *                lane
 *
 * @param StartLaneNum : Starting physical lane number for which
 *                       device has to be turned off
 *
 * @return :     returns the backplane status code
 *
 *****************************************************************************/
BPLANE_STATUS bplaneiDeviceTurnOff (U8 StartLaneNum)
{
    return(bplaneDeviceTurnOff (StartLaneNum));
}

/******************************************************************************
 * @Name:           bplaneiProcessVmdCmd
 *
 * @Description:    Processes writes to Power Indicator Control and Attention
 *                  Indicator Controls in the Slot Control Register. Based on
 *                  whether VMD mode is enabled or not, the register bits will
 *                  be mapped to appropriate LED patterns
 *
 * @param LaneNum:   Lane number on Atlas
 * @param LedState:  LedState value got from the host
 * @param boolVmdEn: Interpret AI & PI fields in Slot Control as VMD
 *                   LED pattern (True) or PCIe defined LED behavior (False)
 *
 * @note:           Function has multiple returns
 *
 *****************************************************************************/
void
bplaneiProcessVmdCmd(
    U32 LaneNum,
    U32 LedState,
    U8 boolVmdEn
    )
{
    PTR_BPLANE_CONNECTOR    ptrConnector;
    UL64                    ledState, ledStateMask;
    BPLANE_STATUS           status;

    if (bplaneiIsBackplaneConnected(
            LaneNum,
            (void **)&ptrConnector
            ) == FALSE)
    {
        return;
    }

    ledState = bplaneGetLedStatus(LedState, boolVmdEn);
    if (ledState == BPLANE_LED_STATE_INVALID)
    {
        ErrorPrintf((
            "ERROR: %s: Invalid LED state transition request (%s)\n",
            __func__,
            BPLANE_LED_STATE_STRING(ledState)
            ));
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_INVALID_LED_STATE,
            BPL_TRACE_MASK_LED,
            ledState
            );

        return;
    }

    /**************************************************************************
    * LED control states in PCIe Slot Control register are mutually exclusive.
    * On the other hand, certain backplanes such as UBM has distinctive states
    * for each LED state. Since the prior LED states are cached in individual
    * backplane modules, we need to first turn the LED state to OFF before
    * configuring it with a new state.
    * ***********************************************************************/
    ledStateMask = BPLANE_LED_STATE_OFF;

    // Add new LED state
    ledStateMask |= ledState;

    status = bplaneiCacheNewLedState(LaneNum, ledStateMask, BPLANE_LED_SOURCE_VMD);
    if (status == BPLANE_STATUS_SUCCESS)
    {
        status = bplaneiApplyNewLedState(LaneNum, BPLANE_LED_SOURCE_VMD);
    }

    if (status == BPLANE_STATUS_FAILED)
    {
        ErrorPrintf((
            "ERROR: PSL-%02d: Unable to effect VMD LED state (%s) transition. Status %d\n",
            LaneNum,
            BPLANE_LED_STATE_STRING(ledState),
            status
            ));
        BPL_TRACE3_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_LED_VMD_STATE_CHANGE_FAILED,
            BPL_TRACE_MASK_LED,
            LaneNum,
            ledState,
            status
            );
   }
}

/******************************************************************************
 *
 * @Name:         bplaneiProcessNpemCmd
 *
 * @Description:  This routine process the NPEM command sent by the host
 *                to manage the backplane slot.
 *
 * @param LaneNum  : Starting physical lane number of the connector
 *                   to manage the backplane slot.
 * @param RegValue : NPEM command TLP value.
 *
 *****************************************************************************/
void
bplaneiProcessNpemCmd(
    U32 LaneNum,
    U32 RegValue
    )
{
    UL64                        ledStateMask;
    BPLANE_STATUS               status;
    PTR_BPLANE_CONNECTOR        ptrConnector = NULL;

    if (bplaneiIsBackplaneConnected(
        LaneNum,
        (void **)&ptrConnector
        ) == FALSE)
    {
        return;
    }

    /* Default state (ie, no change to current LED state) */
    ledStateMask = BPLANE_LED_STATE_NONE;

    /* Update the Locate state of backplane LED */
    if (NPEM_IS_LOCATE_ON(RegValue))
    {
        ledStateMask |= BPLANE_LED_STATE_LOCATE_ON;
    }
    else
    {
        ledStateMask |= BPLANE_LED_STATE_LOCATE_OFF;
    }

    /* Update the Fault state of backplane LED */
    if (NPEM_IS_FAIL_ON(RegValue))
    {
        ledStateMask |= BPLANE_LED_STATE_FAULT_ON;
    }
    else
    {
        ledStateMask |= BPLANE_LED_STATE_FAULT_OFF;
    }

    /* Update the Rebuild state of backplane LED */
    if (NPEM_IS_REBUILD_ON(RegValue))
    {
        ledStateMask |= BPLANE_LED_STATE_REBUILD_ON;
    }
    else
    {
        ledStateMask |= BPLANE_LED_STATE_REBUILD_OFF;
    }

    status = bplaneiCacheNewLedState(LaneNum, ledStateMask, BPLANE_LED_SOURCE_NPEM);
    if (status == BPLANE_STATUS_SUCCESS)
    {
        status = bplaneiApplyNewLedState(LaneNum, BPLANE_LED_SOURCE_NPEM);
    }

    if( status == BPLANE_STATUS_FAILED )
    {
        ErrorPrintf((
            "ERROR: PSL-%02d: Unable to effect NPEM LED state (%X_%08Xh) transition. Status %d\n",
            LaneNum,
            BPL_64_HIGH_32(ledStateMask),
            BPL_64_LOW_32(ledStateMask),
            status
            ));
        BPL_TRACE4_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_LED_NPEM_STATE_CHANGE_FAILED,
            BPL_TRACE_MASK_LED,
            LaneNum,
            BPL_64_HIGH_32(ledStateMask),
            BPL_64_LOW_32(ledStateMask),
            status
            );
   }
}

/******************************************************************************
 * @Name:           bplaneiDriveTypeInstalled
 *
 * @Description:    This routine returns the status of drive installed on the
 *                  corresponding lane number
 *
 * @param           LaneNum : Lane number on the atlas
 *
 * @retval          #TRUE: Drive detected
 * @retval          #FALSE: Drive not detected
 *
 *****************************************************************************/
BOOL bplaneiDriveTypeInstalled( U32 LaneNum )
{
    BOOL               driveFound;
    BPLANE_DRIVES_TYPE driveTypeInstalled;

    driveTypeInstalled = bplaneDriveTypeInstalled( LaneNum );

    if( ( driveTypeInstalled == BPLANE_DRIVE_TYPE_SAS_SATA ) ||
        ( driveTypeInstalled == BPLANE_DRIVE_TYPE_QUAD_PCIE ) )
    {
        driveFound = TRUE;
    }
    else
    {
        driveFound = FALSE;
    }
    return driveFound;
}

/**
 * @Name:   bplaneiGetBackplaneType()
 *
 * @Description: This API returns the type of backplane
 *               connected to the PCIe port
 *
 * @param StartLaneNum  - Startlane of the PCIe port
 *
 * @return #BPLANE_TYPE - Returns the backplane type.
 *
 * @note - Return value is BPLANE_TYPE_NONE, when there is no backplane
 *         connected or there is a problem with the backplane.
 * @note - Return value is BPLANE_TYPE_UNKNOWN, if the probing has not started
 *         or it is in-progress or when called before bplaneiPrepareBackplane()
 *
 *****************************************************************************/
BPLANE_TYPE bplaneiGetBackplaneType(U8 StartLaneNum)
{
    return(bplaneGetBackplaneType( StartLaneNum ));
}

/**
 * @Name:   bplaneiGetSlotInfo()
 *
 * @Description: This API returns information about a drive slot
 *               pertaining to the connected backplane.
 *
 * @param StartLaneNum  - Startlane of the drive
 * @param PtrSlotInfo   - Pointer to return drive slot information.
 *
 * @return :     returns the backplane status code
 *
 * @note - This API can be used only after bplaneiPrepareBackplane()
 *         is successful.
 *****************************************************************************/
BPLANE_STATUS bplaneiGetSlotInfo( U8 StartLaneNum, PTR_BPLANE_SLOT_INFO PtrSlotInfo )
{
    return(bplaneGetSlotInfo( StartLaneNum, PtrSlotInfo ));
}

/**
 * @Name:   bplaneiIsDeviceOff()
 *
 * @Description: This API queries the backplane controller to read the
 *               Device Off status for a specified drive slot.
 *
 * @param LaneNum - Startlane of the drive slot
 *
 * @retval TRUE The device power is turned off for this slot.
 *
 * @retval FALSE The device power is either turned on or an error occurred
 *               communicating with the controller.
 *
 * @note - This API can be used only after bplaneiPrepareBackplane()
 *****************************************************************************/
BOOL bplaneiIsDeviceOff( U8 LaneNum )
{
    return(bplaneIsDeviceOff( LaneNum ));
}

/******************************************************************************
 * @Name:           bplaneiCacheNewLedState
 *
 * @Description:    Caches the new LED state on the specificed drive slot
 *
 * @param  LaneNum : Starting lane# for the PCIe drive slot
 * @param  LedStateMask: New LED state(s)
 * @param  Source:   Host interface method resposible for this LED update
 *                   (VMD, SES, NPEM, SHPC, CLI etc)
 *
 * @return :     returns the backplane status code
 *
 * @note:  The caller must ensure that the LedState is valid
 *
 *****************************************************************************/
BPLANE_STATUS bplaneiCacheNewLedState( U32 LaneNum, UL64 LedStateMask, BPLANE_LED_CONTROL_SOURCE Source)
{
    UL64                        mask;
    UL64                        ledState;
    PTR_BPLANE_CONNECTOR        ptrConnector = NULL;
    PTR_UPDATE_LED_STATE_CACHE  prtLedUpdateFunc;

    if (bplaneiIsBackplaneConnected(
            LaneNum,
            (void **)&ptrConnector
            ) == FALSE)
    {
        return BPLANE_STATUS_UNSUPPORTED;
    }

    prtLedUpdateFunc =
        (ptrConnector)->BplaneMonitorFunctions.PtrBplaneUpdateCacheLedState;

    if (!prtLedUpdateFunc)
    {
        ErrorPrintf((
            "ERROR: %s: BP module not initialized for PCIe Lane %d. Check if present.\n",
            __func__,
            LaneNum
            ));
        return BPLANE_STATUS_FAILED;
    }

    mask = 1;
    while (mask != BPLANE_LED_STATE_INVALID)
    {
        ledState = (LedStateMask & mask);

        /* Update LED state if set */
        if (ledState)
        {
            prtLedUpdateFunc(ptrConnector, LaneNum, ledState, Source);
        }

        mask <<= 1;
    }

    return BPLANE_STATUS_SUCCESS;

}

/******************************************************************************
 * @Name:           bplaneiApplyNewLedState
 *
 * @Description:    Applies the cached LED state on the specificed drive slot
 *
 * @param  LaneNum : Starting lane# for the PCIe drive slot
 * @param  Source: Host interface method resposible for this LED operation
 *                 (VMD, SES, NPEM, SHPC)
 *
 * @return :     returns the backplane status code
 *
 *****************************************************************************/
BPLANE_STATUS bplaneiApplyNewLedState( U32 LaneNum, BPLANE_LED_CONTROL_SOURCE Source)
{
    PTR_BPLANE_CONNECTOR        ptrConnector = NULL;
    BPLANE_STATUS               status;
    PTR_BPLANE_TASK_LED         ptrParams;

    if (bplaneiIsBackplaneConnected(
            LaneNum,
            (void **)&ptrConnector
            ) == FALSE)
    {
        return BPLANE_STATUS_UNSUPPORTED;
    }

    // Allocate parameters for deferred task
    ptrParams = haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(BPLANE_TASK_LED) );
    if (ptrParams == NULL)
    {
        ErrorPrintf((
            "ERROR: PSL-%02d: Unable to allocate memory for LED task params\n",
            ptrConnector->StartLane
            ));

        return BPLANE_STATUS_NO_RESOURCE;
    }

    // Prepare parameters
    ZeroMemory( ptrParams, sizeof(BPLANE_TASK_LED) );
    ptrParams->PtrBplConnector  = ptrConnector;
    ptrParams->StartLane        = LaneNum;
    ptrParams->Source           = Source;

    status = bplaneDeferredTaskSchedule(
                 (FPTR_BPLANE_TASK_FN)bplaneTaskSetLedState,
                 ptrParams,
                 BPLANE_DEFER_TASK_DELAY_NONE
                 );
    if (status != BPLANE_STATUS_SUCCESS)
    {
        haliFree( ptrParams );

        /* ERROR: PSL-%02d: Unable to schedule LED task*/
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_BP_LED_TASK_ERROR,
            BPL_TRACE_MASK_LED,
            ptrConnector->StartLane
            );

        return BPLANE_STATUS_FAILED;
    }

    return BPLANE_STATUS_SUCCESS;

}


/******************************************************************************
 *
 * @Name:           bplaneiSetDeviceSlotStatus
 *
 * @Description:    This function is a wrapper function for updating the
 *                  backplane device slot status for the specified lane
 *
 * @param           LaneNum    : Downstream port index
 * @param           SlotStatus : SES Array Device Slot Element status to set
 *
 * @return          BPLANE_STATUS_SUCCESS : Successfully added the task to the
 *                                          list
 *                  BPLANE_STATUS_FAILED  : Unable to add the task to the list
 *
 *****************************************************************************/
BPLANE_STATUS bplaneiSetDeviceSlotStatus( U32 LaneNum, U32 SlotStatus )
{
    return BPLANE_STATUS_UNSUPPORTED;
}


/**
 * @Name:   bplaneiDsSBRHandler()
 *
 * @Description:  Backplane API for handling the SBR event. For the direct
 *                attach backplane type, if the TRIGGER_PERST_ON_SBR flag
 *                is set then this will assert/deassert the PERST line
 *                based on the parameter.
 *
 * @param Port - Port number on which SBR event has happened
 * @param Set  - When TRUE SBR bit is being set; when FALSE
 *               SBR bit is being cleared
 *
 ******************************************************************************/
void bplaneiDsSBRHandler(U8 Port, BOOL Set)
{
    PTR_BPLANE_CONNECTOR    ptrConnector;

    ptrConnector = bplaneGetHfcConnector( Port );
    if (ptrConnector)
    {
        /*****************************************************************
        * Direct Attach backplane with PERST_ON_SBR flag set, would
        * require PERST signal Assertion/Deassertion on SBR callback
        * ****************************************************************/
        if (ptrConnector->BplaneType == BPLANE_TYPE_DIRECT &&
            (ptrConnector->Flags & BPLANE_CONNECTOR_FLAG_TRIGGER_PERST_ON_SBR))
        {
            if (Set)
            {
                BPL_TRACE1_MACRO(
                    HALI_TRACE_SEVERITY_INFO,
                    BPL_TRACE_STR_SLOT_PERST_ASSERT,
                    BPL_TRACE_MASK_GENERAL,
                    ptrConnector->StartLane
                    );
                // Assert the PERST signal
                bplanePerstControl( ptrConnector, BPLANE_PERST_ASSERT);
            }
            else
            {
                BPL_TRACE1_MACRO(
                    HALI_TRACE_SEVERITY_INFO,
                    BPL_TRACE_STR_SLOT_PERST_DEASSERT,
                    BPL_TRACE_MASK_GENERAL,
                    ptrConnector->StartLane
                    );
                // Deassert the PERST signal
                bplanePerstControl( ptrConnector, BPLANE_PERST_DEASSERT);
            }
        }
    }
}


/**
 * @Name:   bplaneiMaxDeassertDelay()
 *
 * @Description: Backplane API to get the max PERST deassert delay in ms
 *               for the ports set in the Mask. This will consider only
 *               the ports which are of Direct attach backplane type and
 *               has TRIGGER_PERST_ON_SBR flag set.
 *
 * @param Mask - BitMask where each bit corresponds to one port. Bit is
 *               set for those ports which needs to be considered for the
 *               max delay computation.
 *
 * @return     - Returns the max PERST deassert delay in ms
 *
 ******************************************************************************/
U32 bplaneiMaxDeassertDelay(PU32 Mask)
{
    PTR_BPLANE_CONNECTOR    ptrConnector;
    U32                     maxRstDelay;
    U32                     port;

    maxRstDelay = 0;
    for( port = 0; port < PMG_MAX_PORT; port++ )
    {
        if( PMG_PORT_MASK_TEST( Mask, port ) )
        {
            ptrConnector = bplaneGetHfcConnector( port );
            if (ptrConnector)
            {
                /*****************************************************************
                * Direct Attach backplane with PERST_ON_SBR flag set, would
                * require PERST signal Assertion/Deassertion on SBR
                * ****************************************************************/
                if (ptrConnector->BplaneType == BPLANE_TYPE_DIRECT &&
                    (ptrConnector->Flags & BPLANE_CONNECTOR_FLAG_TRIGGER_PERST_ON_SBR))
                {
                    if (maxRstDelay < ptrConnector->RstDelayTimeMs)
                        maxRstDelay = ptrConnector->RstDelayTimeMs;
                }
            }
        }
    }

    return maxRstDelay;
}
