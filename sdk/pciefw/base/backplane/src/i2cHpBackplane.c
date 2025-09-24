/***************************************************************************
 *                                                                         *
 *  (c) 2018-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name: i2cHpBackplane.c
 *          Title: I2C hotplug backplane support
 *     Programmer: Shrikanta Hegde
 *  Creation Date: May 17, 2019
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  02/08/23  SR    DCSG01410191: Fix LED state cache info for I2C HP backplane
 *  08/09/22  RS    DCSG01257008: Update the connector level state transitions
 *  05/31/22  PN    DCSG01215729: CSET DCSG01185080: Add a check to ensure
 *                                I2C HP connectors are connected to backplane
 *                                before returning slot number.
 *  11/06/20  DC    DCSG00370443: Enhance I2C arb lost recovery for platform
 *                  with I2C mux to backplane
 *  10/01/20  VP    DCSG000369267: Fix uninitialized variable usage (4.1 ARM compiler)
 *  04/20/20  SR    DCSG00069418: Ibanez 4.2: SES Locate/Fault/Rebuild not
 *                  working on Intel WF
 *  02/24/20  VP    PEXSW-1614: Fix out-of-bound array access (CID 50175)
 *  12/15/19  VP    PEXSW-1312: Updates to use new scheduler for init and poll
 *  11/05/19  VP    PEXSW-1386: Update for BP conn. changes for interrupt mode
 *  10/09/19  VP    PEXSW-1455: Move the probe completion status tracking to
 *                  core BP module.
 *  09/04/19  VP    PEXSW-1397: Updated BP access routines to pass in BP type
 *  06/28/19  SH    PEXSW-814:  Added reference clock handling support
 *  06/13/19  SH    PEXSW-768:  Added slot number fetching.
 *  05/29/19  SH    PEXSW-1104: Added LED handling
 *  05/17/19  SH    PEXSW-1103: Suported drive detection during boot and hot-plug
 *
 * Description
 * ------------
 *  This file contains code for I2C hotplug backplane core functions
 *
 *-----------------------------------------------------------------------------
 */

#include "i2cHpBackplane.h"
#include "backplaneApiTypes.h"
#include "backplaneTraceDebug.h"

/******************************************************************************
 *
 * @Name:           i2cHpBpReadRegister
 *
 * @Description:    This routine reads the controller registers of I2C hotplug backplane.
 *
 * @param PtrConnector: Pointer to the physical connector
 * @param Offset      : offset to the backplane controller register to be read.
 * @param PtrValue    : Pointer to the buffer to which register value shall be read
 *
 * @retval #BPLANE_STATUS_SUCCESS : Successfully read required number of bytes
 * @retval #BPLANE_STATUS_FAILED  : Failed to read data from ISTWI slave
 * @retval #BPLANE_STATUS_SLAVE_NOT_RESPONDING : ISTWI slave on backplane
 *                                               is not responding
 * @retval #BPLANE_STATUS_IN_USE  : unable to take bplane level mutex to
 *                                  access I2C Mux
 *
 *****************************************************************************/

BPLANE_STATUS i2cHpBpReadRegister(PTR_BPLANE_CONNECTOR PtrConnector,
                                  U8 Offset, PU8 PtrValue)
{
    U8 regOffset = Offset;
    BPLANE_STATUS status;

    status = bplaneIstwiWriteReadSequence(
                 PtrConnector,
                 PtrConnector->ControllerAddr,
                 &regOffset,
                 1,
                 PtrValue,
                 1,
                 FALSE,
                 BPLANE_TYPE_SEP);

    return status;
}

/******************************************************************************
 *
 * @Name:           parityCheck
 *
 * @Description:    This routine generates bit parity
 *
 * @param RegVal bit value of which parity to be checked
 *
 * @retval 1 in case of odd parity 0 for even parity
 *
 *****************************************************************************/
static U8 parityCheck(U8 RegVal)
{
    U8 parity = 0;
    U8 retVal = 0;

    while (RegVal != 0)
    {
        RegVal &= (RegVal - 1);
        parity++;
    }
    retVal = parity & 0x01;

    return retVal;
}

/******************************************************************************
 *
 * @Name:           i2cHpBpInitialize
 *
 * @Description: Create a deferred task to complete I2C backplane initalization
 *
 * @param PtrConnector Connector of the backplane
 * @param InitTimeStamp Time when Backplane Initialization Started
 *
 * @retval #BPLANE_STATUS_SUCCESS Successfully able to initialize I2C BP slot
 * @retval #BPLANE_STATUS_NO_RESOURCE Initialization failed due to less resource
 * @retval #BPLANE_STATUS_SLAVE_NOT_RESPONDING Backplane not responding
 *
 *****************************************************************************/
BPLANE_STATUS
i2cHpBpInitialize(
    PTR_BPLANE_CONNECTOR PtrConnector,
    U64 InitTimeStamp
    )
{
    BPLANE_STATUS               status;
    PTR_BPLANE_TASK_INIT        ptrParams;

    PtrConnector->State = BPLANE_STATE_NOT_PROBED;

    do
    {
        // Park the connector SM in 'Initializing' state
        BPL_SM_SET_STATE(PtrConnector, i2cHpBpSmInitializing);

        // Allocate parameters for deferred task
        ptrParams = haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(BPLANE_TASK_INIT) );
        if (ptrParams == NULL)
        {
            ErrorPrintf((
                "ERROR: PSL-%02d: Unable to allocate memory for init task params\n",
                PtrConnector->StartLane
                ));

            status = BPLANE_STATUS_NO_RESOURCE;
            break;
        }

        // Prepare parameters
        ZeroMemory( ptrParams, sizeof(BPLANE_TASK_INIT) );
        ptrParams->PtrBplConnector  = PtrConnector;
        ptrParams->InitTimeStamp    = InitTimeStamp;
        ptrParams->CurState         = BPL_CON_STATE_IDLE;

        /* Per I2C BP specification, FW should wait 1sec before accessing the BP.
         * To accomplish this, a task is scheduled to continue the initialization
         * but will be deferred from starting for 1 sec.
         */
        status = bplaneDeferredTaskSchedule(
                     (FPTR_BPLANE_TASK_FN)i2cBpTaskConnectorCompleteInit,
                     ptrParams,
                     I2CHP_DEFAULT_COLD_BOOT_WAIT_TIME_MS
                     );
        if (status != BPLANE_STATUS_SUCCESS)
        {
            haliFree(ptrParams);

            /* ERROR: PSL-%02d: Unable to schedule connector init task */
            BPL_TRACE1_MACRO(
                HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_BP_INIT_TASK_ERROR,
                BPL_TRACE_MASK_ENUMERATION,
                PtrConnector->StartLane
                );

            status = BPLANE_STATUS_FAILED;
        }
    }while(0);

    if( status == BPLANE_STATUS_SUCCESS )
    {
        PtrConnector->State = BPLANE_STATE_PROBE_IN_PROGRESS;
    }
    else
    {
        PtrConnector->State = BPLANE_STATE_PROBE_FAILED;
    }

    return status;
}

/******************************************************************************
 *
 * @Name:           i2cHpBpSmInitializing
 *
 * @Description:    FSM state - I2C HP Backplane is being initialized
 *
 * @param PtrConnector - BP Connector that is getting initialized
 * @param event        - state machine transition event
 *
 *****************************************************************************/
void
i2cHpBpSmInitializing(
    PTR_BPLANE_CONNECTOR PtrConnector,
    I2CHP_SM_EVENT event
    )
{
    PTR_BPLANE_TASK_POLL    ptrParams;
    BPLANE_STATUS           status;

    switch (event)
    {
        case I2CHP_SM_E_FIRST_STAGE_INIT_COMPLETE:
            break;

        case I2CHP_SM_E_SECOND_STAGE_INIT_COMPLETE:
        {
            // Transition SM to polling state to detect changes in drive presence
            BPL_SM_SET_STATE(PtrConnector, i2cHpBpSmPolling);

            // Allocate parameters for deferred task
            ptrParams = haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(BPLANE_TASK_POLL) );
            if (ptrParams == NULL)
            {
                ErrorPrintf((
                    "ERROR: PSL-%02d: Unable to allocate memory for poll task params\n",
                    PtrConnector->StartLane
                    ));
                return;
            }

            // Prepare parameters
            ZeroMemory( ptrParams, sizeof(BPLANE_TASK_POLL) );
            ptrParams->PtrBplConnector  = PtrConnector;
            ptrParams->CurState         = BPL_CON_STATE_READY;

            // Schedule periodic polling task with an initial delay
            status = bplaneDeferredTaskSchedule(
                        (FPTR_BPLANE_TASK_FN)i2cHpBpTaskPoll,
                        ptrParams,
                        I2CHP_BP_POLL_SKIP_INTERVAL_MS
                        );

            if (status != BPLANE_STATUS_SUCCESS)
            {
                /* I2CHP: PSL-%02d: Unable to schedule drive presence detect polling task */
                BPL_TRACE1_MACRO(
                    HALI_TRACE_SEVERITY_ERROR,
                    BPL_TRACE_STR_SEPBP_PDC_TASK_FAILURE,
                    BPL_TRACE_MASK_ENUMERATION,
                    PtrConnector->StartLane
                    );

                // Release parameters struct
                haliFree(ptrParams);
            }
            break;
        }
    }
}

/******************************************************************************
 *
 * @Name:           i2cHpBpSmPolling
 *
 * @Description:    FSM state - Poll for changes in Drive Presence and release
 *                  PERST for hot-inserted drives.
 *
 * @param PtrConnector - BP Connector that is polled
 * @param event        - state machine transition event
 *
 *****************************************************************************/
void
i2cHpBpSmPolling(
    PTR_BPLANE_CONNECTOR ptrConnector,
    I2CHP_SM_EVENT event
    )
{
    switch (event)
    {
        case I2CHP_SM_E_PERST_DEASSERTED:
        // Notify higher layer
        break;

        case I2CHP_SM_E_EXIT:
        // Perform any clean-up
        break;
    }
}

/******************************************************************************
 *
 * @Name:           i2cBpTaskConnectorCompleteInit
 *
 * @Description:    Handles both stages of initialization of I2C hot-plug BP
 *
 * @param BoolTerminate - Flag to indicate final time task will be allowed to
 *                        execute & should cleanup if TRUE
 * @param PtrParams     - Parameters for initialization task
 *
 * @return The number of milliseconds before task should execute again or
 *         #BPLANE_DEFER_TASK_TERMINATE if no longer needs to be called again
 *
 * @note This function is expected to be called as a deferred task
 * @note The passed in parameter structure memory will be freed when task terminates
 * @note Function has multiple returns
 *
 *****************************************************************************/
U32
i2cBpTaskConnectorCompleteInit(
    BOOL                    BoolTerminate,
    PTR_BPLANE_TASK_INIT    PtrParams
    )
{
    PTR_BPLANE_CONNECTOR    ptrConnector;
    PTR_I2CHP_MANAGED_HFC   ptrI2CHfc;
    U8                      regValue = 0xFF;
    U8                      writeBuffer[2 + 1]; // + 1 to hold byte checksum value
    BPLANE_STATUS           status;
    U32                     schedDelayMs;

    // Get connector
    ptrConnector = PtrParams->PtrBplConnector;

    if (BoolTerminate == TRUE)
    {
        // Release parameters struct
        haliFree(PtrParams);
        ptrConnector->State = BPLANE_STATE_PROBE_DONE;
        return BPLANE_DEFER_TASK_TERMINATE;
    }

    // Default to not to execute again;
    schedDelayMs = BPLANE_DEFER_TASK_TERMINATE;

    if (PtrParams->CurState == BPL_CON_STATE_IDLE)
    {
        i2cHpBpRegisterForMonitoring(ptrConnector);

        /* Create managed HFC for this connector */
        ptrI2CHfc = haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(I2CHP_MANAGED_HFC));
        if (ptrI2CHfc == NULL)
        {
           /* I2CHP: Out of resource */
            BPL_TRACE0_MACRO(HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_SEPB_OOR,BPL_TRACE_MASK_GENERAL);

            // Release parameters struct
            haliFree( PtrParams );
            ptrConnector->State = BPLANE_STATE_PROBE_FAILED;
            return BPLANE_DEFER_TASK_TERMINATE;
        }

        ptrConnector->PtrManagedHfc = ptrI2CHfc;

        ptrI2CHfc->BpConnected      = FALSE;
        ptrI2CHfc->DrivePresent     = FALSE;
        ptrI2CHfc->SlotNumber       = BPLANE_PHYS_SLOT_NUM_UNASSIGNED;
        ptrI2CHfc->NewDeviceFound   = FALSE;

        /* first access to BP if fails, it is considered as BP not connected */
        status = i2cHpBpReadRegister(ptrConnector, I2CHP_SLOT_ID_OFFSET, &regValue );
        if( status != BPLANE_STATUS_SUCCESS )
        {
            /* I2CHP: BP connected to the lane %d not responding line %d status %d */
            BPL_TRACE3_MACRO(HALI_TRACE_SEVERITY_ERROR,
                  BPL_TRACE_STR_SEPB_BP_NOTRESP,
                  BPL_TRACE_MASK_GENERAL,
                  ptrConnector->StartLane, __LINE__,status);

            // Release parameters struct
            haliFree( PtrParams );
            ptrConnector->State = BPLANE_STATE_PROBE_FAILED;
            return BPLANE_DEFER_TASK_TERMINATE;
        }

        ptrI2CHfc->BpConnected   = TRUE;
        ptrI2CHfc->SlotNumber    = regValue;
        /* initialy set as true, exact state of drive will be found during next poll */
        ptrI2CHfc->DrivePresent  = TRUE;

        ptrConnector->BplaneType = BPLANE_TYPE_SEP;

        writeBuffer[0] = I2CHP_CONTROL_STATUS_REG0_OFFSET;
        writeBuffer[1] = I2CHP_PERSET_ASSERT_LED_OFF;
         // assert PERST to drive and keep the BP LED off
        status = bplaneIstwiWrite(ptrConnector,ptrConnector->ControllerAddr,
                                  writeBuffer, 2, FALSE, BPLANE_TYPE_SEP);
        if( status != BPLANE_STATUS_SUCCESS )
        {
            /* I2CHP:  failed asserting PERST for lane %d status %d */
            BPL_TRACE2_MACRO(HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_SEPBP_FAILED_PERST,
                BPL_TRACE_MASK_GENERAL,ptrConnector->StartLane,status);
        }
        else
        {
            /* I2CHP: Assert PERST for lane %d  slot number fetched %d */
            BPL_TRACE2_MACRO(
                    HALI_TRACE_SEVERITY_INFO,BPL_TRACE_STR_SEPBP_INIT,
                    BPL_TRACE_MASK_GENERAL,ptrConnector->StartLane,ptrI2CHfc->SlotNumber);
        }

        // Update sub-state to indicate that 1st stage init complete
        PtrParams->CurState = BPL_CON_STATE_FIRST_STAGE_INIT_COMPLETE;

        BPL_SM_SEND_EVENT(ptrConnector, I2CHP_SM_E_FIRST_STAGE_INIT_COMPLETE);

        /* 2nd stage init de-asserts PERST to each drive, 250ms delay provided
         * between PERST assert and de-assert, it is derived from gen-3 products
         * put this thread to sleep for 250ms, this function called from thread
         * dedicated to handle BP, called during init.
         */
        schedDelayMs = I2CHP_PERST_WAIT_TIME_MSEC;
    }
    else if (PtrParams->CurState == BPL_CON_STATE_FIRST_STAGE_INIT_COMPLETE)
    {

        writeBuffer[0] = I2CHP_CONTROL_STATUS_REG0_OFFSET;
        writeBuffer[1] = I2CHP_PERSET_DEASSERT_LED_OFF;
        // de-assert PERST to drive and keep the BP LED off
        status = bplaneIstwiWrite(ptrConnector,ptrConnector->ControllerAddr,
                                  writeBuffer, 2, FALSE, BPLANE_TYPE_SEP);
        if( status != BPLANE_STATUS_SUCCESS )
        {
            /* I2CHP:  failed de-asserting PERST for lane %d status %d */
            BPL_TRACE2_MACRO(HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_SEPBP_FAILED_DAPERST,
                BPL_TRACE_MASK_GENERAL, ptrConnector->StartLane,status);
        }
        else
        {
            /* I2CHP: Deassert PERST for slot %d */
            BPL_TRACE1_MACRO(HALI_TRACE_SEVERITY_INFO,BPL_TRACE_STR_SEPBP_INI2,
                BPL_TRACE_MASK_GENERAL, ptrConnector->StartLane);
        }

        /* Poll I2C-HP BP to detect change in drive presence status */
        ptrConnector->InterruptMode = BPLANE_INTERRUPT_MODE_POLL;

        // 2nd state init complete. Move SM to Polling
        BPL_SM_SEND_EVENT(ptrConnector, I2CHP_SM_E_SECOND_STAGE_INIT_COMPLETE);

        schedDelayMs = BPLANE_DEFER_TASK_TERMINATE;
    }

    if (schedDelayMs == BPLANE_DEFER_TASK_TERMINATE)
    {
        // Release parameters struct
        haliFree( PtrParams );
    }
    ptrConnector->State = BPLANE_STATE_PROBE_DONE;
    return schedDelayMs;
}

/*******************************************************************************
 *
 * @Name:         i2cHpBplaneGetSlotNumber
 *
 * @Description:  returns slot number fetched from BP
 *
 * @param PtrConnector Pointer to physical connector
 * @param StartLane Starting lane of port
 * @param PtrSlotInfo Pointer to Backplane slot information
 *
 * @retval #BPLANE_STATUS_SUCCESS Successuflly obtained slot number
 * @retval #BPLANE_STATUS_NULL_PARAM Null pointer passed as input
 *
 * @note:  Function has multiple returns
 *
 ******************************************************************************/
BPLANE_STATUS
i2cHpBplaneGetSlotNumber(
    void * PtrConnector,
    U32 StartLane,
    PTR_BPLANE_SLOT_INFO PtrSlotInfo
    )
{
    PTR_BPLANE_CONNECTOR  ptrConnector;
    PTR_I2CHP_MANAGED_HFC   ptrManagedHfc;

    ptrConnector = ( PTR_BPLANE_CONNECTOR )PtrConnector;

    if( ( ptrConnector == NULL ) || ( ptrConnector->PtrManagedHfc == NULL ) )
    {
        return BPLANE_STATUS_NULL_PARAM;
    }

    ptrManagedHfc = (PTR_I2CHP_MANAGED_HFC)ptrConnector->PtrManagedHfc;

    if( ptrManagedHfc->BpConnected == FALSE )
    {
        /* I2CHP: skip getting slot number lane %d, BP not connected  */
        BPL_TRACE1_MACRO(HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_SEPBP_SKIP_SLOT_BP_NOCNT,
            BPL_TRACE_MASK_GENERAL, ptrConnector->StartLane);
        return BPLANE_STATUS_NOT_ENABLED;
    }

    PtrSlotInfo->SlotNumber = ptrManagedHfc->SlotNumber;
    PtrSlotInfo->PowerControlCapable = FALSE;
    PtrSlotInfo->DeviceOff = FALSE;

    return BPLANE_STATUS_SUCCESS;
}


/*******************************************************************************
 *
 * @Name:         i2cHpBpHandleLedRequest
 *
 * @Description:  This routine update LED state cache of the backplane
 *
 * @param PtrConnector - Pointer to physical connector
 * @param StartLane - Start lane of the connector
 * @param LedStateToUpdate - LED state to update the cache
 * @param Source - Host I/F that triggered the LED update
 *
 * @retval #BPLANE_STATUS_SUCCESS Successuflly updated cache for ledstate
 * @retval #BPLANE_STATUS_NULL_PARAM NULL pointer passed
 * @retval #BPLANE_STATUS_INVALID_LANE BP not conneted to this lane
 * @retval #BPLANE_STATUS_UNSUPPORTED unsupported LED pattern
 *
 * @note:  Function has multiple returns
 *
 ******************************************************************************/
BPLANE_STATUS
i2cHpBpHandleLedRequest(
    void                        *PtrConnector,
    U32                         StartLane,
    UL64                        LedStateToUpdate,
    BPLANE_LED_CONTROL_SOURCE   Source
    )
{
    PU8                     LedRegValue;
    PTR_I2CHP_MANAGED_HFC   ptri2cHpHfc;
    BPLANE_STATUS           status = BPLANE_STATUS_SUCCESS;
    PTR_BPLANE_CONNECTOR    ptrConnector = (PTR_BPLANE_CONNECTOR)PtrConnector;

    if( ( ptrConnector == NULL ) || ( ptrConnector->PtrManagedHfc == NULL ) )
    {
        return BPLANE_STATUS_NULL_PARAM;
    }

    ptri2cHpHfc = (PTR_I2CHP_MANAGED_HFC)ptrConnector->PtrManagedHfc;

    if( ptri2cHpHfc->BpConnected == FALSE )
    {
        /* I2CHP:  skip LED request lane %d, BP not connected  */
        BPL_TRACE1_MACRO(HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_SEPBP_SKIP_BP_NOCNT,
            BPL_TRACE_MASK_GENERAL, ptrConnector->StartLane);
        return BPLANE_STATUS_INVALID_LANE;
    }

    LedRegValue = &ptri2cHpHfc->LedRegValue;

    switch( LedStateToUpdate )
    {
        case BPLANE_LED_STATE_FAULT_ON:
        {
            *LedRegValue = I2CHP_LED_ON_REG_VALUE;
            break;
        }
        case BPLANE_LED_STATE_LOCATE_ON:
        {
            *LedRegValue = I2CHP_LED_LOCATE_REG_VALUE;
            break;
        }
        case BPLANE_LED_STATE_REBUILD_ON:
        {
            *LedRegValue = I2CHP_LED_REBUILD_REG_VALUE;
            break;
        }
        case BPLANE_LED_STATE_OFF:
        {
            *LedRegValue = I2CHP_LED_OFF_REG_VALUE;
            break;
        }
        case BPLANE_LED_STATE_FAULT_OFF:
        {
            if( *LedRegValue == I2CHP_LED_ON_REG_VALUE )
            {
                *LedRegValue = I2CHP_LED_OFF_REG_VALUE;
            }
            break;
        }
        case BPLANE_LED_STATE_LOCATE_OFF:
        {
            if( *LedRegValue == I2CHP_LED_LOCATE_REG_VALUE )
            {
                *LedRegValue = I2CHP_LED_OFF_REG_VALUE;
            }
            break;
        }
        case BPLANE_LED_STATE_REBUILD_OFF:
        {
            if( *LedRegValue == I2CHP_LED_REBUILD_REG_VALUE )
            {
                *LedRegValue = I2CHP_LED_OFF_REG_VALUE;
            }
            break;
        }
        default:
        {
            status =  BPLANE_STATUS_UNSUPPORTED;
            break;
        }
    }
    
    DebugPrintf((
        "LED: HFC-%s State %s Source %s\r\n",
        ptrConnector->PtrConnectorName,
        BPLANE_LED_STATE_STRING(LedStateToUpdate),
        BPLANE_LED_HOST_IF_NAME(Source)
        ));

    /* LED: PSL-%02d State %X_%08Xh Source %Xh */
    BPL_TRACE4_MACRO(
        HALI_TRACE_SEVERITY_DEBUG,
        BPL_TRACE_STR_BPL_LED_OPERATION,
        BPL_TRACE_MASK_LED,
        ptrConnector->StartLane,
        BPL_64_HIGH_32(LedStateToUpdate),
        BPL_64_LOW_32(LedStateToUpdate),
        Source
        );

    return status;
}

/*******************************************************************************
 *
 * @Name:         i2cHpBpWriteCachedLedRequest
 *
 * @Description:  This routine sends LED state request to backplane
 *
 * @param PtrConnector - Pointer to physical connector
 * @param StartLane - Start lane of the connector
 * @param Source - Host I/F that triggered the LED update
 *
 * @retval #BPLANE_STATUS_SUCCESS LED request sent to BP
 * @retval #BPLANE_STATUS_NULL_PARAM Unsupported backplane for updating
 *                                           ledstate
 *
 * @note:  Function has multiple returns
 *
 ******************************************************************************/
BPLANE_STATUS
i2cHpBpWriteCachedLedRequest(
    void                        *PtrConnector,
    U32                         StartLane,
    BPLANE_LED_CONTROL_SOURCE   Source
    )
{
    PU8                  LedRegValue;
    PTR_I2CHP_MANAGED_HFC  ptri2cHpHfc;
    U8                   regValue = 0xFF;
    BPLANE_STATUS status;
    U8                   regOffset;
    U8                   writeBuffer[2 + 1]; // + 1 to hold byte checksum value
    PTR_BPLANE_CONNECTOR ptrConnector = (PTR_BPLANE_CONNECTOR)PtrConnector;

    if( ( ptrConnector == NULL ) || ( ptrConnector->PtrManagedHfc == NULL ) )
    {
        return BPLANE_STATUS_NULL_PARAM;
    }
    ptri2cHpHfc = (PTR_I2CHP_MANAGED_HFC)ptrConnector->PtrManagedHfc;

    if( ptri2cHpHfc->BpConnected == FALSE )
    {
        return BPLANE_STATUS_INVALID_LANE;
    }

    LedRegValue = &ptri2cHpHfc->LedRegValue;
    regOffset = I2CHP_CONTROL_STATUS_REG0_OFFSET;
    status = bplaneIstwiWriteReadSequence(
                 ptrConnector,
                 ptrConnector->ControllerAddr,
                 &regOffset,
                 1,
                 &regValue,
                 1,
                 FALSE,
                 BPLANE_TYPE_SEP);
    if( status != BPLANE_STATUS_SUCCESS )
    {
        /* I2CHP: BP connected to the lane %d not responding line %d status %d */
        BPL_TRACE3_MACRO(HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_SEPB_BP_NOTRESP,
            BPL_TRACE_MASK_GENERAL,
            ptrConnector->StartLane, __LINE__,status);
        return status;
    }

    regValue &= (U8)~I2CHP_LED_MASK;
    regValue |=  *LedRegValue;

    /* Check parity and set the scratch pad offset bit to match parity */
    if( parityCheck(regValue) == 1 )
    {
        regValue ^= (1 << I2CHP_DATA_PARITY_OFFSET);
    }

    writeBuffer[0] = I2CHP_CONTROL_STATUS_REG0_OFFSET;
    writeBuffer[1] = regValue;

    status = bplaneIstwiWrite(ptrConnector,ptrConnector->ControllerAddr,
                              writeBuffer, 2, FALSE, BPLANE_TYPE_SEP);
    if( status != BPLANE_STATUS_SUCCESS )
    {
        /* I2CHP: BP connected to the lane %d not responding line %d status %d */
        BPL_TRACE3_MACRO(HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_SEPB_BP_NOTRESP,
            BPL_TRACE_MASK_GENERAL,
            ptrConnector->StartLane, __LINE__,status);
     }
   return status;
}



/*******************************************************************************
 *
 * @Name:         i2cResetBackplane
 *
 * @Description:  This routine always returns FALSE;
 *                reset of backplane through I2C is not supported
 *
 * @param:        PtrConnector : Pointer to physical connector
 * @param:        PtrContext   : Pointer to reset context
 *
 ******************************************************************************/
BOOL i2cResetBackplane(
            void * PtrConnector,
            void * PtrContext )
{   /* not supported */
    return(FALSE);
}



/*******************************************************************************
 *
 * @Name:         i2cHpBpRegisterForMonitoring
 *
 * @Description:  Register BP specific function handler to BP framework
 *
 * @param PtrConnector Pointer to physical connector
 *
 *
 ******************************************************************************/
static void i2cHpBpRegisterForMonitoring( PTR_BPLANE_CONNECTOR PtrConnector )
{
    PtrConnector->BplaneMonitorFunctions.PtrHandleDriveStatusChange = NULL;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneUpdateCacheLedState =
                                                         i2cHpBpHandleLedRequest;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneWriteCacheLedState =
                                                         i2cHpBpWriteCachedLedRequest;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneGetDriveTypeInstalled = NULL;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneGetSlotInfo = i2cHpBplaneGetSlotNumber;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneResetController =
                                                         i2cResetBackplane;
}

/******************************************************************************
 *
 * @Name:        i2cHpBpTaskPoll
 *
 * @Description:  Check and handle connector for drive hot-plug events
 *
 * @param BoolTerminate - Flag to indicate final time task will be allowed to
 *                        execute & should cleanup if TRUE
 * @param PtrParams     - Parameters for polling task
 *
 * @return The number of milliseconds before task should execute again or
 *         #BPLANE_DEFER_TASK_TERMINATE if no longer needs to be called again
 *
 * @note This function is expected to be called as a deferred task
 * @note The passed in parameter structure memory will be freed when task terminates
 * @note Function has multiple returns
 *
 *****************************************************************************/
U32
i2cHpBpTaskPoll(
    BOOL                    BoolTerminate,
    PTR_BPLANE_TASK_POLL    PtrParams
    )
{
    PTR_BPLANE_CONNECTOR    ptrConnector;
    PTR_I2CHP_MANAGED_HFC   ptrI2CHfc;
    U8                      controlStatusReg1,controlStatusReg0;
    U8                      writeBuffer[2 + 1]; // + 1 to hold byte checksum value
    U8                      foundNewDevice = FALSE;
    BPLANE_STATUS           status;
    U32                     schedDelayMs;

    // Get connector
    ptrConnector = PtrParams->PtrBplConnector;

    // Check if must terminate
    if (BoolTerminate == TRUE)
    {
        BPL_SM_SEND_EVENT(ptrConnector, I2CHP_SM_E_EXIT);

        // Release parameters struct
        haliFree(PtrParams);

        return BPLANE_DEFER_TASK_TERMINATE;
    }

    // Default to the desired poll interval;
    schedDelayMs = I2CHP_BP_POLL_INTERVAL_MS;

    // Get the connector HFC element
    ptrI2CHfc = (PTR_I2CHP_MANAGED_HFC)ptrConnector->PtrManagedHfc;

    if (PtrParams->CurState == BPL_CON_STATE_READY)
    {
        // Check if the drive is hot removed or added
        if( ( ptrConnector->BplaneType == BPLANE_TYPE_SEP )  &&
             ( ptrI2CHfc->BpConnected == TRUE ))
        {
             status = i2cHpBpReadRegister( ptrConnector,
                                           I2CHP_CONTROL_STATUS_REG1_OFFSET,
                                           &controlStatusReg1 );
            if( status != BPLANE_STATUS_SUCCESS )
            {
                /* BP was connected but not responding now, it is possible that
                  * PCIE link is fine and only BP SEP target is not responding
                  * (seen such issue in Gen-3), taking decision is debatable
                  * if BP cable goes bad/removed PCIE link will go down and
                  * pcie manager will remove device.I2C failure can not be
                  * considered as link down, it may endup taking good link down
                  * Do not do anything here only thing missing will be not
                  * cutting refclock for down link.
                  */
                /* I2CHP: BP connected to the lane %d not responding line %d status %d */
                BPL_TRACE3_MACRO(HALI_TRACE_SEVERITY_ERROR,
                    BPL_TRACE_STR_SEPB_BP_NOTRESP,
                    BPL_TRACE_MASK_GENERAL,
                    ptrConnector->StartLane, __LINE__,status);
            }
            else
            {
                if( IS_DRIVE_ABSENT(controlStatusReg1) )
                {
                    if( ptrI2CHfc->DrivePresent )
                    {
                        // Device removed
                        i2cHpBpReadRegister(ptrConnector,
                            I2CHP_CONTROL_STATUS_REG0_OFFSET, &controlStatusReg0);

                        /* I2CHP: Drive not present on lane %d regval 0x%x */
                        BPL_TRACE2_MACRO( HALI_TRACE_SEVERITY_ERROR,
                            BPL_TRACE_STR_DRIVE_REMOVED,
                            BPL_TRACE_MASK_GENERAL,
                            ptrConnector->StartLane,controlStatusReg0);

                        // BP asserts PERST by itself, double check and assert if not done
                        if( controlStatusReg0 & I2CHP_PERST_NOT_ASSERTED )
                        {
                            //Assert PERST
                            controlStatusReg0 &= ~I2CHP_PERST_NOT_ASSERTED;
                            if (parityCheck(controlStatusReg0) == 1)
                            {
                                controlStatusReg0 ^= (1 << I2CHP_DATA_PARITY_OFFSET);
                            }
                            writeBuffer[0] = I2CHP_CONTROL_STATUS_REG0_OFFSET;
                            writeBuffer[1] = controlStatusReg0;
                            status = bplaneIstwiWrite(ptrConnector,
                                         ptrConnector->ControllerAddr,
                                         writeBuffer, 2, FALSE, BPLANE_TYPE_SEP);
                            if ( status == BPLANE_STATUS_SUCCESS )
                            {
                                /* I2CHP: Assert PERST */
                                BPL_TRACE0_MACRO( HALI_TRACE_SEVERITY_ERROR,
                                    BPL_TRACE_STR_DRIVE_REMOVED_ASSERT,
                                    BPL_TRACE_MASK_GENERAL);
                            }
                            else
                            {
                                /* I2CHP:  failed asserting PERST for lane %d status %d */
                                BPL_TRACE2_MACRO(HALI_TRACE_SEVERITY_ERROR,
                                    BPL_TRACE_STR_SEPBP_FAILED_PERST,
                                    BPL_TRACE_MASK_GENERAL,
                                    ptrConnector->StartLane,status);
                            }
                        }
                        // Drive removed disable clock
                        bplaneRefClockControl(ptrConnector,FALSE);

                        ptrI2CHfc->DrivePresent = FALSE;
                        ptrI2CHfc->NewDeviceFound = FALSE;
                    }
                    else
                    {
                        //nothing to do
                    }
                }
                else
                {
                    if( ptrI2CHfc->DrivePresent == FALSE )
                    {
                         //enable clock for newly detected device, link up happens after this
                         bplaneRefClockControl(ptrConnector,TRUE);
                         ptrI2CHfc->DrivePresent = TRUE;
                         ptrI2CHfc->NewDeviceFound = TRUE;
                         foundNewDevice = TRUE;
                    }
                    else
                    {
                        //nothing to do
                    }
                }
            }
        }

        if( foundNewDevice )
        {
            // Update sub-states to indicate that drive needs to be released from reset
            PtrParams->CurState = BPL_CON_STATE_PERST_DEASSERT_PENDING;

            // Required delay before PERST# is deasserted
            schedDelayMs = I2CHP_PERST_WAIT_TIME_MSEC;
        }
    }
    else if (PtrParams->CurState == BPL_CON_STATE_PERST_DEASSERT_PENDING)
    {
        ptrI2CHfc->NewDeviceFound = FALSE;

        i2cHpBpReadRegister(
            ptrConnector,
            I2CHP_CONTROL_STATUS_REG0_OFFSET,
            &controlStatusReg0);

        //De-assert PERST
        controlStatusReg0 |= I2CHP_PERST_NOT_ASSERTED;
        if ( parityCheck(controlStatusReg0) == 1 )
        {
            controlStatusReg0 ^= (1 << I2CHP_DATA_PARITY_OFFSET);
        }
        writeBuffer[0] = I2CHP_CONTROL_STATUS_REG0_OFFSET;
        writeBuffer[1] = controlStatusReg0;
        status = bplaneIstwiWrite(
                     ptrConnector,
                     ptrConnector->ControllerAddr,
                     writeBuffer, 2, FALSE, BPLANE_TYPE_SEP);
       if (status == BPLANE_STATUS_SUCCESS)
       {
            /* I2CHP: Deassert PERST for slot %d */
            BPL_TRACE1_MACRO( HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_DRIVE_ADDED_DEASSERT,
                BPL_TRACE_MASK_GENERAL,ptrConnector->StartLane);
       }
       else
       {
            /* I2CHP:  failed de-asserting PERST for lane status %d */
            BPL_TRACE2_MACRO(HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_SEPBP_FAILED_DAPERST,
                BPL_TRACE_MASK_GENERAL,
                ptrConnector->StartLane,status);
       }

        BPL_SM_SEND_EVENT(ptrConnector, I2CHP_SM_E_PERST_DEASSERTED);

        // Update sub-state
        PtrParams->CurState = BPL_CON_STATE_READY;
    }

    return schedDelayMs;
}
