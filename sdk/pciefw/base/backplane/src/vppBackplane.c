/***************************************************************************
 *                                                                         *
 *  (c) 2018-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  vppBackplane.c
 *          Title:  Include file for backplane support
 *     Programmer:  Srinivas Desai
 *  Creation Date:  December 26, 2018
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  02/24/23  SR    DCSG01311271: Implement optional configuration support for 2W reset
 *  02/08/23  SR    DCSG01410191: Modify LED state cache info trace to be more generic
 *  08/09/22  RS    DCSG01257008: Update the connector level state transitions
 *  03/22/22  SR    DCSG01168370: Fix ErrorPrintf() parameter/argument.
 *  03/17/22  DC    DCSG01141528: CSET DCSG01093823: Add trace msg to mirror ErrorPrintf()
 *  01/21/22  SR    DCSG01115761: Implement VPP backplane reset using GPIO expander
 *  08/02/21  SR    DCSG00128901: Fix vppResetBackplane() parameters to match
 *                  PtrBplaneResetController function prototype.
 *  03/11/21  SYI   DCSG00923897: Improve debounce logic to handle debouce to High case
 *  02/23/21  SYI   DCSG00916308: Add debounce recheck #PRSNT signal logic for VPP
 *  11/06/20  DC    DCSG00370443: Ibanez 4.3: Enhance I2C arb lost recovery
 *  10/01/20  VP    DCSG000369267: Fix uninitialized variable usage (4.1 ARM compiler)
 *  04/20/20  SR    DCSG00069418:  Ibanez 4.2: SES Locate/Fault/Rebuild not
 *                  working on Intel WF
 *  02/24/20  VP    PEXSW-1614: Fix out-of-bound array access (CID 50175)
 *  01/14/20  VP    PEXSW-1584: Add routine to configure 2-wire reset GPIO posture
 *  12/15/19  VP    PEXSW-1312: Updates for new deferred scheduler usage
 *  11/13/19  VP    PEXSW-1510: Handle spurious VPP hot-plug interrupts
 *  11/04/19  VP    PEXSW-1386: Add RefClk control for BP connectors
 *  10/23/19  VP    PEXSW-1415: Select VPP port register based on XML flags
 *  10/09/19  VP    PEXSW-1455: Move probe status tracking to core BP module
 *  09/15/19  VP    PEXSW-1420: Free up HFC resources if VPP probe fails
 *  09/04/19  VP    PEXSW-1397: Updated BP access routines to pass in BP type
 *  07/17/19  VP    PEXSW-1319: Added trace msg if VPP configuration fails
 *  06/16/19  VP    PEXSW-610:  Add support to retrieve Slot Information.
 *                  Device Power Off/On requests will be ignored.
 *  05/21/19  VP    PEXSW-1170: Replace persistent log entries with traces.
 *                  Use mutex to synchronize LED updates.
 *  04/01/19  VP    PEXSW-1019: Disable autonomous turning off LEDs on hot-insert
 *                  OS stack owns the slots and will manage them as appropriate.
 *  03/27/19  VP    PEXSW-972: Replace hard-coded backplane controller address
 *                  with the XML configured value.
 *  01/30/19  SRD   PEXSW-801: Initial version
 *
 * Description
 * ------------
 *  This file contains code for VPP backplane core functions
 *
 *-----------------------------------------------------------------------------
 */

#include "vppBackplane.h"
#include "backplaneTraceDebug.h"

/**
 * User will choose via XML setting which PCA9555 port is to be mapped to
 * the x4 logical connectors (C#.0 and C#.1) on the switch adapter
 */

/******************************************************************************
 *
 * @Name:         vppReleaseManagedHfc
 *
 * @Description:  This routine frees all resources (memory, mutex)
 *                for the Managed HFC
 *
 * @param:        PtrConnector: Pointer to physical connector
 *
 * @note          This function is not expected to fail
 *
 *****************************************************************************/
void
vppReleaseManagedHfc(
    PTR_BPLANE_CONNECTOR PtrConnector
    )
{
    PTR_VPP_MANAGED_HFC ptrVppHfc;

    ptrVppHfc = PtrConnector->PtrManagedHfc;

    if (ptrVppHfc)
    {
        bplaneFreeMutex( &ptrVppHfc->LedMutex );

        /* Release managed HFC */
        haliFree( ptrVppHfc );

        /* Mark that no HFC is present behind this connector */
        PtrConnector->PtrManagedHfc = NULL;
    }
}

/******************************************************************************
 *
 * @Name:         vppConfigureSideBand2WireReset
 *
 * @Description:  Configures the 2WIRE_RESET# sideband signal
 *
 * @param   PtrConnector : Physical connector
 *
 * @retval  #BPLANE_STATUS_SUCCESS : Successfully configured 2WIRE_RESET#
 * @retval  #BPLANE_STATUS_FAILED  : 2WIRE_RESET# configuration failed
 *
 * @note:   Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS
vppConfigureSideBand2WireReset(
    PTR_BPLANE_CONNECTOR PtrConnector)
{
    BPLANE_STATUS status;
    HALI_GPIO_PIN gpioPinPos;
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT ptrSidebandSignalElement;

    /* Get the element structure for 2WIRE_RESET sideband signal */
    ptrSidebandSignalElement = bplaneGetSidebandElementByType(
                                   &PtrConnector->SideBandSignalsList,
                                   BPLANE_SIDE_BAND_SIGNAL_I2C_RESET);

    if( ptrSidebandSignalElement == NULL )
    {
        return BPLANE_STATUS_FAILED;
    }
    if( (ptrSidebandSignalElement->PtrIstwiElement == NULL) &&
        (ptrSidebandSignalElement->GPIOPinPos != INVALID_GPIO_PIN_POS) )
    {
        /* If invalid ISTWI element and valid GPIO pin (not 0xFF) found,
         * then direct GPIO access is used to do 2W reset.
         */
        gpioPinPos = (HALI_GPIO_PIN)ptrSidebandSignalElement->GPIOPinPos;
        /* 2WIRE_RESET# is used to configure the address at which VPP
         * controller responds. Keep it asserted so that the controller
         * responds at 40h (8-bit) slave address.
         */
        haliGpioSetDataOut(gpioPinPos, HALI_GPIO_CLEAR);
        status = BPLANE_STATUS_SUCCESS;
    }
    else if( (ptrSidebandSignalElement->PtrIstwiElement != NULL) &&
             (ptrSidebandSignalElement->GPIOPinPos == INVALID_GPIO_PIN_POS) )
    {
        /* If valid ISTWI element and invalid GPIO pin (0xFF) found,
         * then GPIO access via GPIO expander is used to do 2W reset.
         */

        /* configure the IO pins of GPIO expander (input vs output) */
        status = bplaneGpioExpanderConfigure(ptrSidebandSignalElement);
        if( status == BPLANE_STATUS_SUCCESS )
        {
            /* 2WIRE_RESET# is used to configure the address at which VPP
             * controller responds. Keep it asserted so that the controller
             * responds at 40h (8-bit) slave address.
             */
            status = bplaneGpioExpanderDataOutput(ptrSidebandSignalElement, HALI_GPIO_CLEAR);
        }
    }
    else
    {
        status = BPLANE_STATUS_FAILED;
    }
    return status;
}


/******************************************************************************
 *
 * @Name:           vppInitializeSlot
 *
 * @Description:    This routine starts initialization of VPP backplane slot and
 *                  scheduled a deferred task to continue it after cold boot wait
 *                  duration.
 *
 * @param           PtrConnector:  Connector of the backplane
 * @param           InitTimeStamp: Time when Backplane Initialization Started
 *
 * @retval          #BPLANE_STATUS_SUCCESS: Slot initialized successfully
 * @retval          #BPLANE_STATUS_FAILED: Slot Initialization failed
 *
 *****************************************************************************/
BPLANE_STATUS
vppInitializeSlot(
    PTR_BPLANE_CONNECTOR PtrConnector,
    U64 InitTimeStamp
    )
{
    BPLANE_STATUS               status;
    PTR_BPLANE_TASK_INIT        ptrParams;
    U32                         delayMs = VPP_DEFAULT_COLD_BOOT_WAIT_TIME_MS;


    PtrConnector->State = BPLANE_STATE_NOT_PROBED;

    do
    {
        // Register callback functions to handle hot-plug and LED events
        vppRegisterForMonitoring( PtrConnector );

        /* CPRSNT# based interrupt operation */
        PtrConnector->InterruptMode = BPLANE_INTERRUPT_MODE_CPRSNT;

        status = vppConfigureSideBand2WireReset(PtrConnector);
        if (status != BPLANE_STATUS_SUCCESS)
        {
            ErrorPrintf((
                "ERROR: CON-%s: 2WIRE_RESET# Sideband configuration failed. status %d\n",
                PtrConnector->PtrConnectorName,
                status
                ));
            /*"ERROR: PSL-%02d: 2WIRE_RESET# Sideband configuration failed. status %d */
            BPL_TRACE2_MACRO(
                HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_VPP_CON_2W_RST_CFG_FAILED,
                BPL_TRACE_MASK_ENUMERATION,
                PtrConnector->StartLane,
                status
                );
            delayMs = BPLANE_DEFER_TASK_DELAY_NONE;
        }

        // Allocate parameters for deferred task
        ptrParams = haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(BPLANE_TASK_INIT) );
        if (ptrParams == NULL)
        {
            ErrorPrintf((
                "ERROR: PSL-%02d: Unable to allocate memory for 1st stage init params\n",
                PtrConnector->StartLane
                ));

            status  = BPLANE_STATUS_NO_RESOURCE;
            break;
        }

        // Prepare parameters
        ZeroMemory( ptrParams, sizeof(BPLANE_TASK_INIT) );
        ptrParams->PtrBplConnector  = PtrConnector;
        ptrParams->InitTimeStamp    = InitTimeStamp;
        ptrParams->CurState         = BPL_CON_STATE_IDLE;

        status = bplaneDeferredTaskSchedule(
                     (FPTR_BPLANE_TASK_FN)vppTaskConnectorInitComplete,
                     ptrParams,
                     delayMs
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

            status  = BPLANE_STATUS_FAILED;
            break;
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
 * @Name:        vppTaskConnectorInitComplete
 *
 * @Description: Performs initialization of the VPP HFC connector
 *
 * @param BoolTerminate - Flag to indicate final time task will be allowed to
 *                        execute & should cleanup if TRUE
 * @param PtrParams - Pointer to BPLANE_TASK_INIT parameters structure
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
vppTaskConnectorInitComplete(
    BOOL                        BoolTerminate,
    PTR_BPLANE_TASK_INIT        PtrParams
    )

{
    PTR_BPLANE_CONNECTOR    ptrConnector;
    PTR_VPP_MANAGED_HFC     ptrVppHfc;
    U8                      pca9555Port;
    BPLANE_STATUS           status;

    ptrConnector = PtrParams->PtrBplConnector;

    if (BoolTerminate == TRUE)
    {
        // No clean-up is needed

        // Release parameters struct
        haliFree(PtrParams);
        ptrConnector->State = BPLANE_STATE_PROBE_DONE;
        return BPLANE_DEFER_TASK_TERMINATE;
    }

    /* Create managed HFC for this connector */
    ptrVppHfc = haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(VPP_MANAGED_HFC));

    if (ptrVppHfc == NULL)
    {
        ErrorPrintf((
            "CON-%s: Memory allocation failed for VPP HFC element\n",
            ptrConnector->PtrConnectorName
            ));

        // Release parameters struct
        haliFree( PtrParams );
        ptrConnector->State = BPLANE_STATE_PROBE_FAILED;
        return BPLANE_DEFER_TASK_TERMINATE;
    }

    BPLANE_ZERO_MEMORY(ptrVppHfc, sizeof(VPP_MANAGED_HFC));

    ptrConnector->PtrManagedHfc = ptrVppHfc;

    /* The mapping is based on whether the VPP controller(PCA9555)
     * uses Port#0 or #1 of the register set to control LED on the drive
     * bay.
     */
    pca9555Port =
        ((ptrConnector->Flags & BPLANE_CONNECTOR_FLAG_VPP_PORT_MAP) != 0);

    /* Initializing register information to write to PCA 9555 */
    ptrVppHfc->ConfigurationRegNum = VPP_CONFIG_REG_BASE      + pca9555Port;
    ptrVppHfc->InputPortRegNum     = VPP_INPUT_PORT_REG_BASE  + pca9555Port;
    ptrVppHfc->OutputPortRegNum    = VPP_OUTPUT_PORT_REG_BASE + pca9555Port;
    ptrVppHfc->LedInfo             = VPP_DEFAULT_LED_INFO;

    /* Write configuration register information to PCA 9555  */
    status = vppSetConfigurationRegister(ptrConnector);

    if (status == BPLANE_STATUS_SLAVE_NOT_RESPONDING)
    {
        InfoPrintf((
            "CON-%s: No VPP backplane detected\n",
            ptrConnector->PtrConnectorName
            ));
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_INFO,
            BPL_TRACE_STR_VPP_CON_PROBE_FAILED,
            BPL_TRACE_MASK_ENUMERATION,
            ptrConnector->StartLane
            );

        vppReleaseManagedHfc(ptrConnector);

        // Release parameters struct
        haliFree( PtrParams );
        ptrConnector->State = BPLANE_STATE_PROBE_FAILED;
        return BPLANE_DEFER_TASK_TERMINATE;
    }

    if( status != BPLANE_STATUS_SUCCESS )
    {
        vppReleaseManagedHfc(ptrConnector);

        /* ERROR: PSL-%02d: VPP Controller (@ %02Xh) Configuration failed. Status %d */
        BPL_TRACE3_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_VPP_CONFIG_FAILURE,
            BPL_TRACE_MASK_ENUMERATION,
            ptrConnector->StartLane,
            ptrConnector->ControllerAddr,
            status);

        // Release parameters struct
        haliFree( PtrParams );
        ptrConnector->State = BPLANE_STATE_PROBE_FAILED;
        return BPLANE_DEFER_TASK_TERMINATE;
    }


    /* Allocate LedMutex object */
    ptrVppHfc->LedMutex =
        haliOSAllocateObject(HALI_MEMORY_ID_IMEM, HALI_OS_MUTEX);
    if (HALI_OS_OBJ_ALLOC_FAILURE(ptrVppHfc->LedMutex))
    {
        ErrorPrintf((
            "ERROR: CON-%s: Unable to allocate VPP led access mutex object\n",
            ptrConnector->PtrConnectorName
            ));

        vppReleaseManagedHfc(ptrConnector);

        // Release parameters struct
        haliFree( PtrParams );
        ptrConnector->State = BPLANE_STATE_PROBE_FAILED;
        return BPLANE_DEFER_TASK_TERMINATE;
    }

    /* Create mutex */
    if (HALI_OS_API_FAILURE(haliOsMutexCreate(
            ptrVppHfc->LedMutex,
            (U8 *)"VPP Led Access Mutex",
            HALI_OS_PRIORITY_INHERITANCE_ENABLED
            )) )
    {
        ErrorPrintf((
            "ERROR: Unable to create VPP led access mutex object\n"
            ));

        haliOsReleaseObject( ptrVppHfc->LedMutex );
        ptrVppHfc->LedMutex = HALI_OS_INVALID_HANDLE;

        vppReleaseManagedHfc(ptrConnector);

        // Release parameters struct
        haliFree( PtrParams );
        ptrConnector->State = BPLANE_STATE_PROBE_FAILED;
        return BPLANE_DEFER_TASK_TERMINATE;
    }

    /* Set led state as off at the initial stage */
    status = vppSetLed(ptrConnector, BPLANE_LED_STATE_OFF);
    if (status != BPLANE_STATUS_SUCCESS)
    {
        WarningPrintf((
            "CON-%s: Unable to clear VPP LED conditions at start-up\n",
            ptrConnector->PtrConnectorName
            ));
    }

    /* Get the drive type installed on the slot connected to DsPortIdx */
    ptrVppHfc->DriveTypeInstalled = vppCheckDrivePresence(ptrConnector);

    // VPP BP supports one drive per quad (x4) connector, so only bit 0 is used
    ptrConnector->DrivePresenseMask =
        (ptrVppHfc->DriveTypeInstalled == BPLANE_DRIVE_TYPE_QUAD_PCIE);

    if ( ptrConnector->DrivePresenseMask != 0 )
    {
        // RefClk is already enabled on this connector
        // by the common backplane module at probe.
        // Hence no addl. wait is required to release the drive from reset
        vppDeassertPcieReset( ptrConnector, BPLANE_DEFER_TASK_DELAY_NONE );
    }
    else
    {
        // Empty drive slot. Assert PERSTn
        bplanePerstControl(ptrConnector, BPLANE_PERST_ASSERT);

        // Disable RefClock on the connector
        bplaneRefClockControl( ptrConnector, FALSE );
    }

    /* VPP BP does not provide slot location */
    ptrVppHfc->DerivedSlotLocation = BPLANE_PHYS_SLOT_NUM_UNASSIGNED;

    InfoPrintf((
        "CON-%s  : VPP Backplane (DrivePresenseMask %Xh)\n",
        ptrConnector->PtrConnectorName,
        ptrConnector->DrivePresenseMask
        ));

    BPL_TRACE2_MACRO(
        HALI_TRACE_SEVERITY_INFO,
        BPL_TRACE_STR_VPP_BACKPLANE_TYPE,
        BPL_TRACE_MASK_ENUMERATION,
        ptrConnector->StartLane,
        ptrConnector->DrivePresenseMask
        );

    ptrConnector->BplaneType = BPLANE_TYPE_VPP;
    ptrConnector->State = BPLANE_STATE_PROBE_DONE;

    // Release parameters struct
    haliFree( PtrParams );

    return BPLANE_DEFER_TASK_TERMINATE;
}

/******************************************************************************
 *
 * @Name:           vppSetConfigurationRegister
 *
 * @Description:    This routine sets up the pins in configuration register
 *
 * @param:          PtrConnector: Connector of the backplane
 *
 * @retval          #BPLANE_STATUS_SUCCESS: Successfully able to set the
 *                                         configuration pins
 * @retval          #BPLANE_STATUS_FAILED:  Unable to set the configuration
 *                                         pins
 *
 *****************************************************************************/
BPLANE_STATUS
vppSetConfigurationRegister(
    PTR_BPLANE_CONNECTOR PtrConnector
    )
{
    U8                    configInfo[2 + 1]; // + 1 to hold byte checksum value
    U8                    configDataSize;
    BPLANE_STATUS         status;
    PTR_VPP_MANAGED_HFC   ptrVppHfc;

    ptrVppHfc = PtrConnector->PtrManagedHfc;

    configDataSize = 0;

    /* Write the default configuration to enable appropriate output and input pins on PCA 9555 */
    configInfo[configDataSize++] = ptrVppHfc->ConfigurationRegNum;
    configInfo[configDataSize++] = VPP_DEFAULT_CONFIGURATION_VALUE;

    /* Verify that communication mechanism is via ISTWI */
    if( PtrConnector->CommunicationMode == BPLANE_COMM_MODE_ISTWI )
    {
        status = bplaneIstwiWrite(
                     PtrConnector,
                     PtrConnector->ControllerAddr,
                     configInfo,
                     configDataSize,
                     FALSE,
                     BPLANE_TYPE_VPP
                     );
    }
    else
    {
        /* Communication via SGPIO is not supported yet */
        status = BPLANE_STATUS_FAILED;
    }

    return status;
}

/******************************************************************************
 *
 * @Name:         vppCheckDrivePresence
 *
 * @Description:  This routine detects the drives installed on VPP backplane
 *
 * @param:        PtrConnector: Pointer to physical connector
 *
 * @retval       #BPLANE_DRIVE_TYPE_SLOT_EMPTY  : If no drive installed on the
 *                                                physical lane
 * @retval       #BPLANE_DRIVE_TYPE_QUAD_PCIE   : Quad PCIe drive installed on
 *                                                the physical lane
 * @retval       #BPLANE_DRIVE_TYPE_UNSUPPORTED : This feature is not supported
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_DRIVES_TYPE vppCheckDrivePresence( PTR_BPLANE_CONNECTOR PtrConnector )
{
    BOOL                               GPIOPinValue;
    HALI_GPIO_PIN                      GPIOPinPos;
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT ptrSidebandSignalElement;

    /* Get the valid side band signal element structure for drive presence status */
    ptrSidebandSignalElement = bplaneGetSidebandElementByType( &PtrConnector->SideBandSignalsList,
                                                               BPLANE_SIDE_BAND_SIGNAL_PRSNT );

    if( ptrSidebandSignalElement )
    {
        GPIOPinPos = (HALI_GPIO_PIN)ptrSidebandSignalElement->GPIOPinPos;

        GPIOPinValue = (BOOL)haliGpioGetDataIn( GPIOPinPos );

        if( GPIOPinValue )
        {
            return BPLANE_DRIVE_TYPE_SLOT_EMPTY;
        }
        else
        {
            return BPLANE_DRIVE_TYPE_QUAD_PCIE;
        }
    }

    return  BPLANE_DRIVE_TYPE_UNSUPPORTED;
}

/******************************************************************************
 *
 * @Name:           vppTaskDeassertPcieReset
 *
 * @Description:    Re-check #PRSNT and make sure #PRSNT is still LOW before
 *                  deasserts PERST# to the NVMe drive
 *
 * @param BoolTerminate - Flag to indicate final time task will be allowed to
 *                        execute & should cleanup if TRUE
 * @param PtrConnector - Pointer to physical connector
 *
 * @return The number of milliseconds before task should execute again or
 *         #BPLANE_DEFER_TASK_TERMINATE if no longer needs to be called again
 *
 * @note This function is expected to be called as a deferred task
 *
 *****************************************************************************/
U32
vppTaskDeassertPcieReset(
    BOOL                    BoolTerminate,
    PTR_BPLANE_CONNECTOR    PtrConnector
    )
{
    BPLANE_DRIVES_TYPE   curDriveTypeInstalled = vppCheckDrivePresence( PtrConnector );

    if (curDriveTypeInstalled == BPLANE_DRIVE_TYPE_QUAD_PCIE )
    {
        // Release drive from reset only after required wait period has elaspsed
        bplanePerstControl(PtrConnector, BPLANE_PERST_DEASSERT);
    }
    else
    {
        // Disable RefClock on the connector
        if ((PtrConnector->Flags & BPLANE_CONNECTOR_FLAG_REFCLK_OVERRIDE) == 0)
        {
            bplaneRefClockControl(PtrConnector, FALSE);
        }

        // After RstDelay, FW found that #PRSNT is unexpected HIGH (drive empty), skip de-assert #PERST
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_VPP_INTR_DFC_HOT_ADD_AFTER_RST_DELAY,
            BPL_TRACE_MASK_HOTPLUG,
            PtrConnector->StartLane,
            PtrConnector->RstDelayTimeMs
            );
    }
    return BPLANE_DEFER_TASK_TERMINATE;
}

/******************************************************************************
 *
 * @Name:         vppDeassertPcieReset
 *
 * @Description:  Schedules the PCIe desassert task for deferred execution
 *
 * @param         PtrConnector: Pointer to physical connector
 *
 * @param         WaitTimeMs: Wait time in ms before deasserting PERST
 *
 * @retval        #BPLANE_STATUS_SUCCESS : Drive PERSTn is deasserted
 * @retval        #BPLANE_STATUS_FAILED  : Failed to de-assert PERSTn
 *
 *****************************************************************************/
BPLANE_STATUS
vppDeassertPcieReset(
    PTR_BPLANE_CONNECTOR PtrConnector, U32 WaitTimeMs )
{
    BPLANE_STATUS           status;

    // On drive hot-insertion, wait for configured delay to de-assert PERSTn
    status = bplaneDeferredTaskSchedule(
                 (FPTR_BPLANE_TASK_FN)vppTaskDeassertPcieReset,
                 PtrConnector,
                 WaitTimeMs
                 );
    if (status != BPLANE_STATUS_SUCCESS)
    {
        /* ERROR: PSL-%02d: Unable to schedule connector init task */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_BP_RELEASE_RESET_ERROR,
            BPL_TRACE_MASK_GENERAL,
            PtrConnector->StartLane
            );
    }

    return status;
}


/******************************************************************************
 *
 * @Name:           vppTaskRecheckDebouncedGpio
 *
 * @Description:    Re-check #PRSNT and make sure #PRSNT is still LOW before
 *                  scheduling task with RstTimeDelayMs delay to deasserts #PERST
 *                  Two possible outcome from this routine:
 *                  A. Rechecked #PRSNT is still LOW (presence): FW enable ref clock,
 *                     schedule RstDelayTimeMs task to de-assert #PERST, and toggle GPIO polarity.
 *                  B. Rechecked #PRSNT is unexpected HIGH (non-presence): FW skip toggle GPIO polarity.
 *                     (no action to clock or issue timer to de-assert #PERST)
 *                  Regardless of A or B, FW re-enable GPIO interrupt.
 *
 * @param BoolTerminate - Flag to indicate final time task will be allowed to
 *                        execute & should cleanup if TRUE
 * @param PtrConnector - Pointer to physical connector
 *
 * @return The number of milliseconds before task should execute again or
 *         #BPLANE_DEFER_TASK_TERMINATE if no longer needs to be called again
 *
 * @note This function is expected to be called as a deferred task
 *
 *****************************************************************************/
U32
vppTaskRecheckDebouncedGpio(
    BOOL                    BoolTerminate,
    PTR_BPLANE_CONNECTOR    PtrConnector
    )
{
    PTR_VPP_MANAGED_HFC         ptrVppHfc = PtrConnector->PtrManagedHfc;
    BPLANE_DRIVES_TYPE          curDriveTypeInstalled;
    HALI_GPIO_PIN               prsntGpioPin;
    HALI_GPIO_RISING_OR_FALLING whichEdge;

    if (ptrVppHfc == NULL)
    {
        return BPLANE_DEFER_TASK_TERMINATE;
    }

    prsntGpioPin = bplaneGetConnectorPrsntGpioPin( PtrConnector );
    curDriveTypeInstalled = vppCheckDrivePresence( PtrConnector );

    // Re-Check #PRSNT GPIO after DebounceDelayTimeMs delay
    // There are two possibilites here, after debouce delay Gpio is LOW (present) or somehow is still HIGH (empty, user remove drive during debounce delay)
    // If signal is present, proceed to enable ref clock and schedule task to De-assert PERST after RstDelayTimsMs
    if (curDriveTypeInstalled == BPLANE_DRIVE_TYPE_QUAD_PCIE)
    {
        // Enable RefClock on the connector after making sure that
        // the XML config hasn't overridden RefClk control
        if ((PtrConnector->Flags & BPLANE_CONNECTOR_FLAG_REFCLK_OVERRIDE) == 0)
        {
            bplaneRefClockControl(PtrConnector, TRUE);
        }

        vppDeassertPcieReset( PtrConnector, PtrConnector->RstDelayTimeMs );

        // Update drive presence mask
        // VPP BP supports one drive per quad (x4) connector, so only bit 0 is used
        PtrConnector->DrivePresenseMask |= (1 << 0);
    }
    else
    {
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_INFO,
            BPL_TRACE_STR_VPP_INTR_DFC_HOT_ADD_AFTER_DEB_DELAY,
            BPL_TRACE_MASK_HOTPLUG,
            PtrConnector->StartLane,
            PtrConnector->DebounceDelayTimeMs
            );
    }

    ptrVppHfc->DriveTypeInstalled = curDriveTypeInstalled;

    if ( haliGpioGetInterruptLevelOrEdge(prsntGpioPin) == HALI_GPIO_LEVEL_TRIGGERED )
    {
        if ( PtrConnector->InterruptMode == BPLANE_INTERRUPT_MODE_CPRSNT )
        {
            // Reverse GPIO polarity to acknowledge the interrupt when
            // operating in CPRSNT# mode. This will clear the pending
            // raw interrupt and set-up to interrupt again on the next
            // edge transition.
            whichEdge = haliGpioGetInterruptRiseOrFall(prsntGpioPin);

            haliGpioSetInterruptRiseOrFall(
                prsntGpioPin,
                (HALI_GPIO_RISING_OR_FALLING)((U32)whichEdge ^ 1));
        }

        /* Unmask GPIO interrupt after clearing the cause at source */
        haliGpioSetEnableIrq(prsntGpioPin, HALI_GPIO_ENABLED);
    }

    return BPLANE_DEFER_TASK_TERMINATE;
}


/******************************************************************************
 *
 * @Name:         vppScheduleDebounceCheck
 *
 * @Description:  Schedules the #PRSNT signal debounce check task for deferred execution
 *
 * @param         PtrConnector: Pointer to physical connector
 *
 * @param         WaitTimeMs: Wait time in ms before deasserting PERST
 *
 * @retval        #BPLANE_STATUS_SUCCESS : task is scheduled
 * @retval        #BPLANE_STATUS_FAILED  : fail to schedule task
 *
 *****************************************************************************/
BPLANE_STATUS
vppScheduleDebounceCheck(
    PTR_BPLANE_CONNECTOR PtrConnector, U32 WaitTimeMs )
{
    BPLANE_STATUS           status;

    // On drive hot-insertion, wait for configured delay to de-assert PERSTn
    status = bplaneDeferredTaskSchedule(
                 (FPTR_BPLANE_TASK_FN)vppTaskRecheckDebouncedGpio,
                 PtrConnector,
                 WaitTimeMs
                 );
    if (status != BPLANE_STATUS_SUCCESS)
    {
        /* ERROR: PSL-%02d: Unable to schedule debounce Check task */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_BP_DEBOUNCE_CHECK_ERROR,
            BPL_TRACE_MASK_GENERAL,
            PtrConnector->StartLane
            );
    }

    return status;
}

/******************************************************************************
 *
 * @Name:         vppSetLed
 *
 * @Description:  This routine sets the LED on the VPP backplane
 *
 * @param:        PtrConnector: Pointer to physical connector
 * @param:        VppLedStatus: LED control includes Fault/Locate flags
 *
 * @return:       BPLANE_STATUS_SUCCESS: Able to write LED state to VPP
 *                                       backplane
 * @return:       BPLANE_STATUS_FAILED:  Unable to write the VppLedStatus to
 *                                       VPP backplane
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS
vppSetLed(
    PTR_BPLANE_CONNECTOR PtrConnector,
    UL64 VppLedStatus
    )
{
    BPLANE_STATUS         status;
    PTR_VPP_MANAGED_HFC   ptrVppHfc;

    ptrVppHfc = PtrConnector->PtrManagedHfc;

    if( ptrVppHfc == NULL )
    {
        return BPLANE_STATUS_UNSUPPORTED;
    }

    /* In VPP, since  Locate and Rebuild, Fault and Rebuild shares the
     * same bit positions, if Rebuild is already ON then Locate OFF and Fault
     * OFF shall not takes place.
     * */
    if( ( VppLedStatus == BPLANE_LED_STATE_LOCATE_OFF ||
          VppLedStatus == BPLANE_LED_STATE_FAULT_OFF )&&
          VPP_IS_REBUILD_ON( ptrVppHfc->LedInfo ) )
    {
        return BPLANE_STATUS_UNSUPPORTED;
    }

    status = vppUpdateCacheLedState(
                 PtrConnector,
                 PtrConnector->StartLane,
                 VppLedStatus,
                 BPLANE_LED_SOURCE_INTERNAL
                 );

    if( status != BPLANE_STATUS_SUCCESS )
    {
        ErrorPrintf((
            "Unable to cache LED state transition request\n"
            ));

        return status;
    }

    status = vppWriteCacheLedState(
                 PtrConnector,
                 PtrConnector->StartLane,
                 BPLANE_LED_SOURCE_INTERNAL
                 );

    return status;
}

/*******************************************************************************
 *
 * @Name:         vppUpdateCacheLedState
 *
 * @Description:  This routine update LED state cache of the backplane
 *
 * @param PtrConnector     : Pointer to physical connector
 * @param StartLane        : Start lane of the connector
 * @param LedStateToUpdate : LED state to update the cache
 * @param Source           : Host I/F that triggered the LED update
 *
 * @retval #BPLANE_STATUS_SUCCESS    : Successuflly updated cache for ledstate
 * @retval #BPLANE_STATUS_FAILED     : Unable to acquire the access mutex
 * @retval #BPLANE_STATUS_UNSUPPORTED: Unsupported backplane or led state
 *
 * @note: Function has multiple returns
 *
 ******************************************************************************/
BPLANE_STATUS
vppUpdateCacheLedState(
    void                        *PtrConnector,
    U32                         StartLane,
    UL64                        LedStateToUpdate,
    BPLANE_LED_CONTROL_SOURCE   Source
    )
{
    BPLANE_STATUS        status;
    PTR_BPLANE_CONNECTOR ptrConnector;
    PU8                  ptrLedState;
    PTR_VPP_MANAGED_HFC  ptrVppHfc;

    ptrConnector = (PTR_BPLANE_CONNECTOR)PtrConnector;
    ptrVppHfc = ptrConnector->PtrManagedHfc;

    if( ptrVppHfc == NULL )
    {
        return BPLANE_STATUS_UNSUPPORTED;
    }

    /* Acquire HFC led access mutex */
    if ( !HALI_OS_API_SUCCESS(haliOsMutexGet(ptrVppHfc->LedMutex, HALI_OS_WAIT_FOREVER)) )
    {
        return BPLANE_STATUS_FAILED;
    }

    ptrLedState = &ptrVppHfc->LedInfo;

    status = BPLANE_STATUS_SUCCESS;
    /* VPP supports only Fault and Locate LEDs */
    switch( LedStateToUpdate )
    {
        case BPLANE_LED_STATE_FAULT_ON:
        {
            *ptrLedState |= VPP_FAULT_ON_VALUE;
            break;
        }

        case BPLANE_LED_STATE_FAULT_OFF:
        {
            if( VPP_IS_REBUILD_ON( *ptrLedState ) )
            {
                break;
            }
            else
            {
                *ptrLedState &= VPP_FAULT_OFF_VALUE;
                break;
            }
        }

        case BPLANE_LED_STATE_LOCATE_ON:
        {
            *ptrLedState |= VPP_LOCATE_ON_VALUE;
            break;
        }

        case BPLANE_LED_STATE_LOCATE_OFF:
        {
            if( VPP_IS_REBUILD_ON( *ptrLedState ) )
            {
                break;
            }
            else
            {
                *ptrLedState &= VPP_LOCATE_OFF_VALUE;
                break;
            }
        }

        case BPLANE_LED_STATE_REBUILD_ON:
        {
            *ptrLedState |= VPP_REBUILD_ON_VALUE;
            break;
        }

        case BPLANE_LED_STATE_REBUILD_OFF:
        {
            *ptrLedState &= VPP_REBUILD_OFF_VALUE;
            break;
        }

        case BPLANE_LED_STATE_OFF:
        {
            *ptrLedState &= VPP_LED_OFF_VALUE;
            break;
        }

        case BPLANE_LED_STATE_DEVICE_OFF:
        case BPLANE_LED_STATE_DEVICE_ON:
        /* fall-through as Power Disable is not supported for VPP */

        default:
        {
            status = BPLANE_STATUS_UNSUPPORTED;
            break;
        }
    }

    /* Release mutex */
    haliOsMutexPut( ptrVppHfc->LedMutex );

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
 * @Name:         vppWriteCacheLedState
 *
 * @Description:  This routine write LED state from cache to the backplane
 *
 * @param PtrConnector     : Pointer to physical connector
 * @param StartLane        : Start lane of the connector
 * @param Source           : Host I/F that triggered the LED update
 *
 * @retval #BPLANE_STATUS_SUCCESS : Updated LED on the backplane
 * @retval #BPLANE_STATUS_FAILED  : Unable to write ledstate on backplane
 *
 * @note: Function has multiple returns
 *
 ******************************************************************************/
BPLANE_STATUS
vppWriteCacheLedState(
    void                        *PtrConnector,
    U32                         StartLane,
    BPLANE_LED_CONTROL_SOURCE   Source
    )
{
    U8                    ledInfo[2 + 1];// + 1 to hold byte checksum value
    U8                    ledInfoSize;
    BPLANE_STATUS         status;
    PTR_BPLANE_CONNECTOR  ptrConnector;
    PTR_VPP_MANAGED_HFC   ptrVppHfc;

    ptrConnector = ( PTR_BPLANE_CONNECTOR )PtrConnector;

    ptrVppHfc = ptrConnector->PtrManagedHfc;

    if( ptrVppHfc == NULL )
    {
        return BPLANE_STATUS_UNSUPPORTED;
    }

    ledInfoSize = 0;

    ledInfo[ledInfoSize++] = ptrVppHfc->OutputPortRegNum;
    ledInfo[ledInfoSize++] = ptrVppHfc->LedInfo;

    /* Verify that communication mechanism is via ISTWI */
    if( ptrConnector->CommunicationMode == BPLANE_COMM_MODE_ISTWI )
    {
        status = bplaneIstwiWrite(
                     PtrConnector,
                     ptrConnector->ControllerAddr,
                     ledInfo,
                     ledInfoSize,
                     FALSE,
                     BPLANE_TYPE_VPP
                     );
    }
    else
    {
        /* Communication via SGPIO is not supported yet */
        status = BPLANE_STATUS_FAILED;
    }

    if( status == BPLANE_STATUS_SLAVE_NOT_RESPONDING )
    {
       ErrorPrintf((
            "ERROR: CON-%s (%s): VPP Controller Write failed. Not Responding\n",
            ptrConnector->PtrConnectorName,
            __func__
            ));
       /* ERROR: PSL-%02d: VPP Controller Write failed. Not Responding */
       BPL_TRACE1_MACRO(
           HALI_TRACE_SEVERITY_ERROR,
           BPL_TRACE_STR_VPP_CON_WR_FAILED_NO_RSPND,
           BPL_TRACE_MASK_ENUMERATION,
           ptrConnector->StartLane
           );

        status = BPLANE_STATUS_FAILED;
    }

    return status;
}

/*******************************************************************************
 *
 * @Name:         vppHandleDriveStatusChange
 *
 * @Description:  This routine handle the hotplug events for vpp backplane drive
 *                changes
 *
 * @param         PtrConnector: Pointer to physical connector
 *
 * @retval        #BPLANE_STATUS_SUCCESS: Able to deassert drive if present and
 *                                        update the presence status of drive after
 *                                        hot-plug event
 * @retval        #BPLANE_STATUS_FAILED:  Unable to deassert drive if present and
 *                                        update the presence status of drive after
 *                                        hot-plug event
 *
 ******************************************************************************/
BPLANE_STATUS vppHandleDriveStatusChange( void * PtrConnector )
{
    PTR_VPP_MANAGED_HFC  ptrVppHfc;
    PTR_BPLANE_CONNECTOR ptrConnector;
    BPLANE_DRIVES_TYPE   driveTypeInstalled;


    ptrConnector = (PTR_BPLANE_CONNECTOR)PtrConnector;

    ptrVppHfc = ptrConnector->PtrManagedHfc;

    if (ptrVppHfc == NULL)
    {
        // This connector is not yet initialzed. This can happen
        // if the core BP enables ISR before all connectors are initialized.
        // Return success so that the interrupt can be acknowledged.
        return BPLANE_STATUS_SUCCESS;
    }

    // Save previous presence state
    driveTypeInstalled = ptrVppHfc->DriveTypeInstalled;

    // query whether a drive has been inserted or removed
    ptrVppHfc->DriveTypeInstalled = vppCheckDrivePresence( ptrConnector );


    if ( driveTypeInstalled == ptrVppHfc->DriveTypeInstalled)
    {
        if (ptrVppHfc->DriveTypeInstalled == BPLANE_DRIVE_TYPE_SLOT_EMPTY)
        {
            // Possiblity of debounce #PRSNT change from H to L, but when FW process interrupt, the signal is debounce to H when
            // FW reads #PRSNT signal, FW schedule a #PRSNT re-check again after DebounceDelayTimeMs delay
            vppScheduleDebounceCheck( ptrConnector, ptrConnector->DebounceDelayTimeMs);

            BPL_TRACE4_MACRO(
                HALI_TRACE_SEVERITY_INFO,
                BPL_TRACE_STR_VPP_INTR_DFC_HOT_ADD,
                BPL_TRACE_MASK_HOTPLUG,
                ptrConnector->StartLane,
                driveTypeInstalled,
                ptrVppHfc->DriveTypeInstalled,
                ptrConnector->DebounceDelayTimeMs
                );
            return BPLANE_STATUS_DEBOUNCE_SCHEDULE;
        }
    }
    else if( (driveTypeInstalled == BPLANE_DRIVE_TYPE_SLOT_EMPTY) &&
             (ptrVppHfc->DriveTypeInstalled == BPLANE_DRIVE_TYPE_QUAD_PCIE) )
    {
        vppScheduleDebounceCheck( ptrConnector, ptrConnector->DebounceDelayTimeMs);

        InfoPrintf((
            "HPLG: Add\tP%02d schedule debounce delay %dms\n",
            ptrConnector->StartLane,
            ptrConnector->DebounceDelayTimeMs
            ));

        BPL_TRACE4_MACRO(
            HALI_TRACE_SEVERITY_INFO,
            BPL_TRACE_STR_VPP_INTR_DFC_HOT_ADD,
            BPL_TRACE_MASK_HOTPLUG,
            ptrConnector->StartLane,
            driveTypeInstalled,
            ptrVppHfc->DriveTypeInstalled,
            ptrConnector->DebounceDelayTimeMs
            );
        return BPLANE_STATUS_DEBOUNCE_SCHEDULE;

    }
    else if ((driveTypeInstalled == BPLANE_DRIVE_TYPE_QUAD_PCIE) &&
             (ptrVppHfc->DriveTypeInstalled == BPLANE_DRIVE_TYPE_SLOT_EMPTY))
    {
        // Drive is removed. Assert PERSTn
        bplanePerstControl(PtrConnector, BPLANE_PERST_ASSERT);

        // Disable RefClock on the connector
        if ((ptrConnector->Flags & BPLANE_CONNECTOR_FLAG_REFCLK_OVERRIDE) == 0)
        {
            bplaneRefClockControl(ptrConnector, FALSE);
        }

        InfoPrintf((
            "HPLG: Rem\tP%02d\n",
            ptrConnector->StartLane
            ));

        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_INFO,
            BPL_TRACE_STR_VPP_INTR_DFC_HOT_REMOVE,
            BPL_TRACE_MASK_HOTPLUG,
            ptrConnector->StartLane
            );

        // Update drive presence mask
        ptrConnector->DrivePresenseMask &= ~(1 << 0);
    }

    /* On drive-hotplug, the status LEDs (Fault/Locate) must not be driven
     * autonomously by the PCIe switch. Host system software will drive this
     * via VMD|NPEM|BMC|SES.
     */

    return BPLANE_STATUS_SUCCESS;
}

/*******************************************************************************
 *
 * @Name:         vppBplaneGetDriveTypeInstalled
 *
 * @Description:  This routine return the drive type installed on the VPP backplane
 *
 * @param:        PtrConnector : Pointer to physical connector
 *                StartLane    : Starting lane of the drive connector
 *
 * @return:       BPLANE_DRIVE_TYPE_UNSUPPORTED: Drive not supported
 *                BPLANE_DRIVE_TYPE_QUAD_PCIE: Drive type is QUAD PCIE
 *
 * @note:         Function has multiple returns
 *
 ******************************************************************************/
BPLANE_DRIVES_TYPE vppBplaneGetDriveTypeInstalled( void * PtrConnector, U32 StartLane )
{
    PTR_BPLANE_CONNECTOR  ptrConnector;
    PTR_VPP_MANAGED_HFC   ptrManagedHfc;

    ptrConnector = ( PTR_BPLANE_CONNECTOR )PtrConnector;

    ptrManagedHfc = ptrConnector->PtrManagedHfc;

    if( ptrManagedHfc == NULL )
    {
        return BPLANE_DRIVE_TYPE_UNSUPPORTED;
    }
    return ptrManagedHfc->DriveTypeInstalled;
}

/*******************************************************************************
 *
 * @Name:         vppGetSlotInfo
 *
 * @Description:  This routine returns VPP backplane specific information
 *                about a specific drive slot
 *
 * @param:        PtrConnector : Pointer to physical connector
 * @param:        StartLane    : Starting lane of the drive slot
 * @param:        PtrSlotInfo  : Pointer to backplane slot information
 *
 * @retval:       BPLANE_STATUS_NOT_ENABLED - No supported backplane connected
 * @retval:       BPLANE_STATUS_SUCCESS - Slot info is returned
 *
 * @note:         Function has multiple returns
 *
 ******************************************************************************/
BPLANE_STATUS vppGetSlotInfo(
                void * PtrConnector, U32 StartLane, PTR_BPLANE_SLOT_INFO PtrSlotInfo)
{
    PTR_BPLANE_CONNECTOR  ptrConnector;
    PTR_VPP_MANAGED_HFC   ptrManagedHfc;

    ptrConnector = ( PTR_BPLANE_CONNECTOR )PtrConnector;

    ptrManagedHfc = ptrConnector->PtrManagedHfc;

    if( ptrManagedHfc == NULL )
    {
        return BPLANE_STATUS_NOT_ENABLED;
    }

    PtrSlotInfo->SlotNumber          = ptrManagedHfc->DerivedSlotLocation;
    PtrSlotInfo->PowerControlCapable = VPP_IS_POWER_CONTROL_CAPABLE;
    PtrSlotInfo->DeviceOff           = FALSE;
    PtrSlotInfo->MaxLinkWidth        = 0xFF;
    PtrSlotInfo->MaxLinkSpeed        = 0xFF;

    return BPLANE_STATUS_SUCCESS;
}

/*******************************************************************************
 *
 * @Name:         vppResetBackplane
 *
 * @Description:  This routine always returns FALSE;
 *                reset of VPP backplane through I2C is not supported
 *
 * @param:        PtrConnector : Pointer to physical connector
 * @param:        PtrContext   : Pointer to backplane specific reset context
 *
 ******************************************************************************/
BOOL vppResetBackplane( void * PtrConnector, void * PtrContext )
{   /* not supported */
    return(FALSE);
}

/*******************************************************************************
 *
 * @Name:         vppRegisterForMonitoring
 *
 * @Description:  This routine initializes function pointers for VPP backplane
 *
 * @param:        PtrConnector : Pointer to physical connector
 *
 ******************************************************************************/
void vppRegisterForMonitoring( PTR_BPLANE_CONNECTOR PtrConnector )
{
    PtrConnector->BplaneMonitorFunctions.PtrHandleDriveStatusChange =
                                                         vppHandleDriveStatusChange;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneUpdateCacheLedState =
                                                         vppUpdateCacheLedState;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneWriteCacheLedState =
                                                         vppWriteCacheLedState;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneGetDriveTypeInstalled =
                                                         vppBplaneGetDriveTypeInstalled;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneGetSlotInfo =
                                                         vppGetSlotInfo;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneResetController =
                                                         vppResetBackplane;
}
