/***************************************************************************
 *                                                                         *
 *  (c) 2018-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  backplane.c
 *          Title:  Include file for backplane support
 *     Programmer:  Srinivas Desai
 *  Creation Date:  December 21, 2018
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  08/21/24  SH    DCSG10775932: CSET DCSG01770431: Replaced non breaking space
 *                                character to regular space character
 *  08/02/24  SH    DCSG01770431: Replaced non breaking space character to regular space character
 *  11/02/23  SS    DCSG01592336: CSET of DCSG01582977: Set overall status to PROBE_IN_PROGRESS
 *                                at the end of prepare backplane
 *  08/09/23  SS    DCSG01524535: CSET of DCSG01515667: Set overall status correctly
 *                                when a particular connector probe is skipped
 *  08/09/23  SS    DCSG01533939: CSET of DCSG01515860: Validate the lanes in the
 *                                Connector Configuration page
 *  06/22/23  SS    DCSG01510072: Do not log errors when probe is skipped due to the
 *                                backplane type set in Connector Config Page
 *  05/17/23  SS    DCSG01489001: Remove reference to HBA platform
 *  05/08/23  SS    DCSG01486525: CSET of DCSG01482013: Log and disable the
 *                                spurious interrupts
 *  03/29/23  SS    DCSG01462733: Add NULL pointer check for PERST sideband element
 *                                in coredump generation
 *  02/23/23  SS    DCSG01412914: Add direct attach backplane support
 *  08/09/22  RS    DCSG01257008: Move the connector level state transitions to
 *                                the corresponding backplane object/type.
 *                                A deferred task was created to update the probe status
 *  07/26/22  RS    DCSG01276725: Remove waiting for bp slot info on failure
 *  07/12/22  RS    DCSG01259946: Fix for invalid status check
 *  07/01/22  RS    DCSG01257135: Fix the incorrect state validation
 *  06/16/22  RS    DCSG01219996: Enhance backplane coredump session to include when
 *                  it is disabled or probe failed
 *  03/22/22  SR    DCSG01168370: Fix ErrorPrintf() parameters and its trace msg
 *  03/17/22  DC    DCSG01141528: CSET DCSG01093823: Add trace msg to mirror ErrorPrintf()
 *  02/20/22  SS    DCSG01129873: Add gpioDirection to ISTWI element Config Page
 *  02/11/22  MS    DCSG01136139: CSET Port DCSG01113470
 *                  Port Coverity defect fixes reported in Atlas1 4.6 stream
 *  01/21/22  SR    DCSG01115761: Add functions for GPIO expander configuration and operation
 *  01/21/22  ASV   DCSG01110820: Check 144 lanes for active events.
 *  01/10/22  SS    DCSG01101851: Use Coredump buffer for building the
 *                  Backplane coredump section
 *  08/02/21  SR    DCSG00128901: Reset global ActiveMuxChannel value if the channel
 *                  selection process to ISTWI Mux was not successful
 *  05/10/21  SR    DCSG00920492: Call 2W error recovery APIs with better error handling
 *  05/28/21  PN    DCSG00969146: Add BP MGMT Debug information to Core Dump
 *  04/15/21  PN    DCSG00946812: 4.4 Quanta: No backplane detected on Quanta server
 *  03/11/21  SYI   DCSG00923897: Revert skip toggling GPIO polarity logic
 *  02/25/21  PN    DCSG00903614: UBM Support for VS Binary
 *  02/23/21  SYI   DCSG00916308: Add debounce recheck and #PRSNT no change handling for VPP
 *  02/09/21  JA    DCSG00836607: Exclude I2C Channel value while calculating UBM checksum
 *  01/25/21  KD    DCSG00815474: Fix for config page E01A alignment issue
 *  11/06/20  DC    DCSG00370443: Enhance I2C arb lost recovery for platform
 *                  with I2C mux to backplane
 *  05/26/20  SR    DCSG00114471: implemented bplane level mutex to make sure only
 *                  one bplane thread access I2C mux at a time
 *  04/20/20  SR    DCSG00069418: Ibanez 4.2: SES Locate/Fault/Rebuild not
 *                  working on Intel WF
 *  12/15/19  VP    PEXSW-1312: Update deferred tasks to use new scheduler
 *  12/04/19  VP    PEXSW-1537: Refactored BP hot-plug ISR and task handlers
 *  11/13/19  VP    PEXSW-1510: Remove drive PERST assertion during BP probe
 *  11/08/19  VP    PEXSW-1500: Fix for VMD LED state transitions with UBM BP
 *  11/04/19  VP    PEXSW-1386: Add RefClk & PERSTn control for BP connectors
 *  10/23/19  VP    PEXSW-1415: Provide override options for BP_TYPE signaling
 *  10/14/19  VP    PEXSW-1458: Add I2C HW reset to recover from MUX failures.
 *  10/14/19  VP    PEXSW-1458: Updates Slot Control LED translation for VMD mode
 *  10/09/19  VP    PEXSW-1455: Move probe completion state to core BP module.
 *  09/15/19  VP    PEXSW-1420: Check for NULL before accessing BP LED functions.
 *  09/04/19  VP    PEXSW-1397: Updates to set BP mux channel differently based
 *                  on the Backplane (UBM vs OEM-specific) being accessed.
 *  09/03/19  VP    PEXSW-1396: Enable GPIO interrupt only after BP module
 *                  completes its callback registration.
 *  08/27/19  VP    PEXSW-1297: Add trace if unsupported SGPIO BP is detected
 *  08/20/19  VP    PEXSW-1342: Keep lower-level ISR logic generic by moving
 *                  interrupt mask decision in level-trigger to application ISR.
 *  08/05/19  PU    PEXSW-1349: Modified to differentiate between config read
 *                  failure and no backplane configuration
 *  07/30/19  VP    PEXSW-1341: Updated BP hot-plug handler to support
 *                  level-trigger interrupt operation.
 *  07/17/19  VP    PEXSW-1319: Create backplane thread early during deferred
 *                  task initialization and de-couple ISR registration.
 *  07/15/19  VP    PEXSW-1311: Updates to parse the 'Flags' field in Page E01B
 *  07/11/19  VP    PEXSW-1304: Added enhanced deferred task scheduling support
 *  07/10/19  VP    PEXSW-1309: Make all ISTWI API calls to block in case the
 *                  requested ISTWI channel is in use by another thread.
 *  07/08/19  SH    PEXSW-814:  Added reference clock handling support
 *  07/01/19  VP    PEXSW-1299: Avoid calling unregistered/NULL function pointers
 *  06/21/19  SH    PEXSW-1103: Added I2C HP initialization APIs
 *  06/17/19  VP    PEXSW-610:  Updates for bplaneScheduleTask() prototype change.
 *                  bplaneGetSlotInfo will wait up to 5s max for probe completion.
 *  06/17/19  SAN   PEXSW-1259: Fix potential uninitialzed pointer accessed
 *  05/21/19  VP    PEXSW-1170: Replace persistent log entries with traces and
 *                  debug prints. Use mutex for LED update instead of deferred
 *                  task. New helper function for lane->connector lookup.
 *  05/15/19  VP    PEXSW-1164: Invoke drive status change interrupt handler
 *                              for max retries if there are more new events reported.
 *  04/18/19  VP    PEXSW-1099: Maintain the connectors list in FIFO order in BP
 *  03/27/19  VP    PEXSW-972:  Enable backplane communication with XML-configured
 *                  controller  slave address and make I2Cmux presence optional.
 *  02/12/19  VP    PEXSW-928:  Reenable chksum support for UBM controller access
 *  02/08/19  VP    PEXSW-922:  Reenable UBM support
 *  02/05/19  VP    PEXSW-912:  Disable UBM support via C preprocessor define
 *  01/30/19  SRD   PEXSW-801:  Added support for VPP backplane initialization
 *  01/24/19  SRD   PEXSW-508:  Added internal support functions for LED control
 *  01/23/19  SRD   PEXSW-373:  Added support for surprise add/remove of drive on
 *                              UBM backplane
 *  01/09/19  SRD   PEXSW-416:  Added PCIe reset drive sequence and added
 *                              support for x1 and x2 ubm midplanes
 *  12/21/18  SRD   PEXSW-50:   Initial version
 *
 * Description
 * ------------
 *  This file contains code for backplane core functions
 *
 *-----------------------------------------------------------------------------
 */

#include "backplane.h"
#include "ubmBackplane.h"
#include "vppBackplane.h"
#include "daBackplane.h"
#include "i2cHpBackplane.h"
#include "backplaneTraceDebug.h"
#include "haliApi.h"


BPLANE_INFO gBplane = {0};

/******************************************************************************
 *
 * @Name:         bplanePrepareBackplane
 *
 * @Description:  This routine detects any backplane connected to
 *                physical connectors based on the configuration page
 *                and collects the information about backplane slots and
 *                lane information
 *
 * @retval       BPLANE_STATUS_SUCCESS: Successfully read the data from the
 *                                       backplane
 *                BPLANE_STATUS_FAILED : Failed to read data from the backplane
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS bplanePrepareBackplane (void)
{
    BPLANE_STATUS         bplaneStatus;
    PTR_BPLANE_INFO       ptrBplane;

    ptrBplane = &gBplane;

    /* Initialize backplane data structures */
    bplaneInitDataStructure( ptrBplane );

    /* Start the preparation with init status */
    ptrBplane->OverallStatus = BPLANE_STATE_INIT;

    /* Set callback function to get backplane info for core dump */
    haliCoreDumpBuildBplaneInfoCallback(bplaneBuildCoreDumpSection);

    /* Read platform configuration page information */
    bplaneStatus = bplaneReadPlatformConfigPage (ptrBplane);

    /* Make sure configuration page read successfully */
    if( bplaneStatus != BPLANE_STATUS_SUCCESS )
    {
        if( bplaneStatus == BPLANE_STATUS_CONFIG_READ_FAIL )
        {
            ptrBplane->OverallStatus = BPLANE_STATE_CONFIG_READ_FAILED;
            /* ERROR: ISTWI config page retrieval failed */
            BPL_TRACE0_MACRO(
                HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_ISTWI_CFG_PAGE_FAILURE,
                BPL_TRACE_MASK_GENERAL
                );
        }
        else if(bplaneStatus == BPLANE_STATUS_BPLANE_NOT_DETECTED )
        {
            ptrBplane->OverallStatus = BPLANE_STATE_NO_CONFIG;
            /* BPCFG: Backplane Configuration Not detected */
            BPL_TRACE0_MACRO(
                HALI_TRACE_SEVERITY_INFO,
                BPL_TRACE_STR_BPLANE_CFG_NOT_DETECTED,
                BPL_TRACE_MASK_GENERAL
                );
        }

        /* Release all backplane data structure */
        bplaneReleaseDataStructure (ptrBplane);

        return bplaneStatus;
    }

    /* Read connector configuration page information */
    bplaneStatus = bplaneReadConnectorConfigPage (ptrBplane);

    /* Make sure configuration page read successfully */
    if(bplaneStatus != BPLANE_STATUS_SUCCESS)
    {
        if( bplaneStatus == BPLANE_STATUS_CONFIG_READ_FAIL )
        {
            ptrBplane->OverallStatus = BPLANE_STATE_CONFIG_READ_FAILED;
            /* ERROR: ISTWI config page retrieval failed */
            BPL_TRACE0_MACRO(
                HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_CONN_CFG_PAGE_FAILURE,
                BPL_TRACE_MASK_GENERAL
                );
        }
        else if(bplaneStatus == BPLANE_STATUS_BPLANE_NOT_DETECTED )
        {
            ptrBplane->OverallStatus = BPLANE_STATE_NO_CONFIG;
            /* BPCFG: Backplane Configuration Not detected */
            BPL_TRACE0_MACRO(
                HALI_TRACE_SEVERITY_INFO,
                BPL_TRACE_STR_BPLANE_CFG_NOT_DETECTED,
                BPL_TRACE_MASK_GENERAL
                );
        }

        /* Release all backplane data structure */
        bplaneReleaseDataStructure (ptrBplane);

        return bplaneStatus;
    }

    ptrBplane->OverallStatus = BPLANE_STATE_NOT_PROBED;

    /* Initialize deferred tasks structures */
    bplaneStatus = bplaneDeferredTaskInitialize();

    if( bplaneStatus != BPLANE_STATUS_SUCCESS )
    {
        ptrBplane->OverallStatus = BPLANE_STATE_PROBE_FAILED;
        /* ERROR: Deferred Task initialization failed */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_DEFERTASK_INIT_FAILURE,
            BPL_TRACE_MASK_GENERAL,
            bplaneStatus
            );

        /* Release all backplane data structure */
        bplaneReleaseDataStructure( ptrBplane );

        return BPLANE_STATUS_FAILED;
    }

    /* Call backplane specific HFC probe functions */
    bplaneStatus = bplanePrepareManagedHfcs( ptrBplane );

    if ( bplaneStatus == BPLANE_STATUS_UNSUPPORTED )
    {
        ptrBplane->OverallStatus = BPLANE_STATE_PROBE_FAILED;
        /* ERROR: No supported backplane detected on any DS ports */
        BPL_TRACE0_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_PROBE_FAILED,
            BPL_TRACE_MASK_ENUMERATION
            );

        /* Release all backplane data structure */
        bplaneReleaseDataStructure (ptrBplane);

        return BPLANE_STATUS_FAILED;
    }

    /* Start a task to check the connector status */
    bplaneStatus = bplaneDeferredTaskSchedule(
                 (FPTR_BPLANE_TASK_FN)bplaneConnectorStateCheckTask,
                 ptrBplane,
                 BPLANE_DEFER_TASK_DELAY_NONE
                 );
    if (bplaneStatus != BPLANE_STATUS_SUCCESS)
    {
        ptrBplane->OverallStatus = BPLANE_STATE_PROBE_FAILED;
        /* ERROR: PSL-%02d: Unable to schedule connector status check task */
        BPL_TRACE0_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_BP_SCHEDULE_TASK_ERROR,
            BPL_TRACE_MASK_ENUMERATION
            );

        /* Release all backplane data structure */
        bplaneReleaseDataStructure (ptrBplane);

        return BPLANE_STATUS_FAILED;
    }

    ptrBplane->OverallStatus = BPLANE_STATE_PROBE_IN_PROGRESS;

    return BPLANE_STATUS_SUCCESS;
}

/******************************************************************************
 *
 * @Name:         bplaneInitializeModule
 *
 * @Description:  Kickstarts the backplane initialization by invoking
 *                a backplane-type specific init routine for each connector element.
 *
 * @retval:       BPLANE_STATUS_SUCCESS : Successfully initialized backplanne init
 *                                        routine and thread creation for events
 *                BPLANE_STATUS_FAILED  : Failed initialized backplanne init
 *                                        routine or thread creation for events
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS bplaneInitializeModule (void)
{
    PTR_BPLANE_INFO       ptrBplane;
    PTR_GEN_LIST_NODE     ptrConnectorNode;
    PTR_BPLANE_CONNECTOR  ptrConnector;

    ptrBplane = &gBplane;

    /* make sure backplane probe has been scheduled successfully */
    if( ptrBplane->OverallStatus == BPLANE_STATE_PROBE_FAILED )
    {
        return BPLANE_STATUS_FAILED;
    }

    /* Loop over entire list */
    ptrConnectorNode = haliGenListGetNext (&ptrBplane->ConnectorsList);

    while(!haliGenListIsAfterLastNode (&ptrBplane->ConnectorsList, ptrConnectorNode))
    {
        /* Get the connector element */
        ptrConnector = haliGenListGetEntry (ptrConnectorNode, BPLANE_CONNECTOR, ListNode);

        /* Call appropriate initialization functions */
        if( ptrConnector->BplaneType == BPLANE_TYPE_UBM )
        {
            (void)ubmBplaneInitializeDrives( ptrConnector );
        }

        /* Get next connector */
        ptrConnectorNode = haliGenListGetNext (ptrConnectorNode);
    }

    /* Register ISR on GPIO input pins */
    if ( bplaneGpioIsrRegister() != BPLANE_STATUS_SUCCESS )
    {
        ptrBplane->OverallStatus = BPLANE_STATE_PROBE_FAILED;
        return BPLANE_STATUS_FAILED;
    }

    return BPLANE_STATUS_SUCCESS;
}

/******************************************************************************
 *
 * @Name:         bplanePrepareManagedHfcs
 *
 * @Description:  This routine invokes backplane specific preparation routines
 *                to read information about type of backplane connected and
 *                lane management across the devices on the backplane.
 *
 *                This routine returns failure status only if preparation fails
 *                across all the physical connectors.
 *
 * @param         PtrBplane: Pointer to global backplane structure
 *
 * @retval        #BPLANE_STATUS_SUCCESS : Successfully initialized all or some HFCs
 * @retval        #BPLANE_STATUS_UNSUPPORTED : Failed to initialize all HFCs,
 *                which means that no supported backplane was detected on any.
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS bplanePrepareManagedHfcs( PTR_BPLANE_INFO PtrBplane )
{
    U8                    failedConnectorsCount;
    PTR_GEN_LIST_NODE     ptrConnectorNode;
    PTR_BPLANE_CONNECTOR  ptrConnector;
    BPLANE_STATUS         status;

    failedConnectorsCount = 0;

    /* Loop over entire list */
    ptrConnectorNode = haliGenListGetNext (&PtrBplane->ConnectorsList);

    while(!haliGenListIsAfterLastNode (&PtrBplane->ConnectorsList, ptrConnectorNode))
    {
        /* Get the connector element */
        ptrConnector = haliGenListGetEntry (ptrConnectorNode, BPLANE_CONNECTOR, ListNode);

        // Initialize connector fields to default settings at the start of probe
        ptrConnector->State = BPLANE_STATE_INIT;

        ptrConnector->InterruptMode = BPLANE_INTERRUPT_MODE_NONE;
        ptrConnector->BplaneResetCurrState = BPLANE_NO_RESET_OR_RESET_DONE_STATE;

        // Initialize interrupt event tracking counters
        ptrConnector->ReceivedInterruptCount  = 0;
        ptrConnector->ProcessedInterruptCount = 0;

        /* Do not assert PERSTn here to keep the drive in reset. This should be done
         * at SBR load time before H/W Link State Machine is initialized. If the link
         * was already up due to internal pull-up on PERSTn control GPIO pins, then
         * asserting PERSTn here will cause the link to go down during initialization.

         * RefClock is enabled on all DS ports early on during the probe phase
         * This will help avoid the mandatory delay to meet PCIe timing requirements
         * during the initialization phase when a PERST is de-asserted on
         * slots that have drive present
         */
        bplaneRefClockControl(ptrConnector, TRUE);

        status = bplaneGetMode( ptrConnector );
        if ( status != BPLANE_STATUS_SUCCESS )
        {
            WarningPrintf((
                "CON-%s: Unable to read BP mode. Skip probe\n",
                ptrConnector->PtrConnectorName
                ));
            /* PSL-%02d: Unable to read BP mode. Skip probe */
            BPL_TRACE1_MACRO(
                HALI_TRACE_SEVERITY_WARNING,
                BPL_TRACE_STR_BPMODE_READ_FAILURE,
                BPL_TRACE_MASK_ENUMERATION,
                ptrConnector->StartLane
                );

            ptrConnector->CommunicationMode = BPLANE_COMM_MODE_UNKNOWN;
        }

        if ( ptrConnector->CommunicationMode == BPLANE_COMM_MODE_ISTWI )
        {
            /* Call appropriate initialization functions */
            if(ptrConnector->BplaneType == BPLANE_TYPE_UBM)
            {
                status = ubmPrepareBackplane( ptrConnector,
                                              PtrBplane->InitTimeStamp );
            }
            else if(ptrConnector->BplaneType == BPLANE_TYPE_VPP)
            {
                status = vppInitializeSlot(ptrConnector, PtrBplane->InitTimeStamp );
            }
            else if(ptrConnector->BplaneType == BPLANE_TYPE_SEP)
            {
                status = i2cHpBpInitialize(ptrConnector, PtrBplane->InitTimeStamp);
            }
            else if(ptrConnector->BplaneType == BPLANE_TYPE_DIRECT)
            {
                status = daBPInitializeSlot(ptrConnector, PtrBplane->InitTimeStamp);
            }
            else if(ptrConnector->BplaneType == BPLANE_TYPE_SKIP_PROBE)
            {
                /* User can indicate via XML that a connector is not
                 * connected to any backplane. This info can then be
                 * used to avoid the delay associated with probing a
                 * non-existent backplane
                 */
                BPL_TRACE2_MACRO(
                    HALI_TRACE_SEVERITY_INFO,
                    BPL_TRACE_STR_SKIP_PROBE,
                    BPL_TRACE_MASK_ENUMERATION,
                    ptrConnector->StartLane,
                    ptrConnector->BplaneType
                    );
                status = BPLANE_STATUS_SUCCESS;
                ptrConnector->State = BPLANE_STATE_PROBE_SKIPPED;
            }
            else
            {
                /* Backplane auto probe looks for UBM first, followed by
                 * VPP and other supported backplanes */
                status = ubmPrepareBackplane( ptrConnector,
                                              PtrBplane->InitTimeStamp );
                if( status != BPLANE_STATUS_SUCCESS )
                {
                    status = vppInitializeSlot(ptrConnector, PtrBplane->InitTimeStamp );
                }
            }

            /* Add to the list of failed connector list */
            if(status != BPLANE_STATUS_SUCCESS)
            {
                ++failedConnectorsCount;
            }
        }
        else
        {
            /* Currently supports only I2C-based backplanes
             * BP_TYPE is "0" (LOW) indicates that either the port
             * has been connected to an invalid cable that shorts
             * BP_TYPE to Ground, OR the the side-band signals on this
             * cable are to be used for SGPIO signaling (per SFF-8448).
             */
            WarningPrintf((
                "CON-%s: BP_TYPE '0'(Low) => SGPIO. Platform supports only I2C-managed backplanes. Skip probe\n",
                ptrConnector->PtrConnectorName
                ));
            /* WARN: PSL-%02d: BP_TYPE '0'(Low) => SGPIO. Platform supports only I2C-managed backplanes. Skip probe */
            BPL_TRACE1_MACRO(
                HALI_TRACE_SEVERITY_WARNING,
                BPL_TRACE_STR_BPTYPE_LOW_SGPIO,
                BPL_TRACE_MASK_ENUMERATION,
                ptrConnector->StartLane
                );

            /* Mark probe as completed on this connector.
             * This will allow initial PCIe device enumeration to proceed
             * without blocking for the availability of slot info on this connector.
             */
            ptrConnector->State = BPLANE_STATE_PROBE_DONE;

        }

        /* Get next connector */
        ptrConnectorNode = haliGenListGetNext (ptrConnectorNode);
    }

    /* If preparation failed across all connectors, return failure status */
    if(failedConnectorsCount == PtrBplane->ConnectorsCount)
    {
        return BPLANE_STATUS_UNSUPPORTED;
    }

    return BPLANE_STATUS_SUCCESS;
}

/* Configuration functions */
/******************************************************************************
 *
 * @Name:         bplaneReadPlatformConfigPage
 *
 * @Description:  Reads information about platform components to backplane
 *                data structure from configuration page
 *
 * @param:        PtrBackplane : Pointer to backplane structure
 *
 * @return        BPLANE_STATUS_SUCCESS          : Successfully read the information
 *                BPLANE_STATUS_CONFIG_READ_FAIL : Failed to read the platform information
 *                BPLANE_STATUS_BPLANE_NOT_DETECTED : No backplane configuration detected
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS bplaneReadPlatformConfigPage (PTR_BPLANE_INFO PtrBplane)
{
    U8                                byteCount;
    U8                               *ptrConfigPageData;
    U32                               configPageSize;
    HALI_CFG_STATUS                   configReadStatus;
    PTR_BPLANE_ISTWI_ELEMENT          ptrConfigElement;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG  configPageReadFlags;
    PTR_BPLANE_PLATFORM_COMPONENTS    ptrPlatformComponents;

    ptrPlatformComponents = &PtrBplane->PlatformInfo;

    /* Get the platform configuration size */
    configPageSize = oemGetCfgPageSize (HALI_MFG_CONFIG_BPLANE_ISTWI_PAGE_ID);

    /* Buffer to read configuration page */
    ptrConfigPageData = haliMalloc (HALI_MEMORY_ID_IMEM, configPageSize);

    if(ptrConfigPageData == NULL)
    {
        ErrorPrintf((
            "ERROR: Unable to allocate memory for ISTWI config page\n"
            ));

        return BPLANE_STATUS_CONFIG_READ_FAIL;
    }

    /* Initialize configuration  buffer*/
    BPLANE_ZERO_MEMORY (ptrConfigPageData, configPageSize);

    /* Read configuration page information from beginning */
    configPageReadFlags.Offset = 0;

    /* Ignore configuration header while reading configuration page data */
    configPageReadFlags.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;

    /* Read configuration page data */
    configReadStatus = haliCfgReadBuffered (HALI_CFG_MFG_REGION,
                                            HALI_MFG_CONFIG_BPLANE_ISTWI_PAGE_ID,
                                            configPageReadFlags,
                                            ptrConfigPageData,
                                            configPageSize,
                                            NULL);

    /* Make sure configuration data is read successfully */
    if(configReadStatus != HALI_CFG_SUCCESS)
    {
        ErrorPrintf((
            "ERROR: ISTWI config page retrieval failed. Status %d\n",
            configReadStatus
            ));

        haliFree (ptrConfigPageData);
        if( configReadStatus == HALI_CFG_PAGE_NOT_FOUND )
        {
            return BPLANE_STATUS_BPLANE_NOT_DETECTED;
        }

        /* ERROR: ISTWI config page retrieval failed. status %d */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_ERR_ISTWI_CFG_PG_RD_FAILED,
            BPL_TRACE_MASK_GENERAL,
            configReadStatus
            );

        return BPLANE_STATUS_CONFIG_READ_FAIL;
    }


    /* Parse the data from beginning */
    byteCount = 0;

    while(byteCount < configPageSize)
    {
        /* Prepare each configuration element to add to the list */
        ptrConfigElement = haliMalloc (HALI_MEMORY_ID_IMEM, sizeof(BPLANE_ISTWI_ELEMENT));

        if(ptrConfigElement == NULL)
        {
            ErrorPrintf((
                "ERROR: Unable to allocate memory for ISTWI config element\n"
                ));

            /* Release already filled elements */
            bplaneReleasePlatformListElements (ptrPlatformComponents);

            haliFree (ptrConfigPageData);

            return BPLANE_STATUS_CONFIG_READ_FAIL;
        }

        /* Extract two byte unique ID */
        ptrConfigElement->IstwiId = *(U16 *)&ptrConfigPageData[byteCount];

        byteCount += BPLANE_PLATFORM_ELEMENT_ID_SIZE;

        /* Extract 2-Wire address of the component */
        ptrConfigElement->Address = ptrConfigPageData[byteCount];

        byteCount += BPLANE_PLATFORM_ELEMENT_ADDRESS_SIZE;

        /* Extract 2-Wire channel of the component */
        ptrConfigElement->Channel = (HALI_ISTWI_CHANNEL)ptrConfigPageData[byteCount];

        byteCount += BPLANE_PLATFORM_ELEMENT_CHANNEL_SIZE;

        /* Extract 2-Wire reset GPIO pin position of the component */
        ptrConfigElement->GPIOPinPos = (HALI_ISTWI_CHANNEL)ptrConfigPageData[byteCount];

        byteCount += BPLANE_PLATFORM_ELEMENT_GPIOPIN_SIZE;

        /* Read GPIO Direction */
        ptrConfigElement->GPIODirection = ptrConfigPageData[byteCount];

        byteCount += BPLANE_PLATFORM_ELEMENT_GPIO_DIRECTION_SIZE;

        /* Skip reserved bytes */
        byteCount += BPLANE_PLATFORM_ELEMENT_RESV_SIZE;

        /* Add this element to the components list */
        haliGenListInsert (&ptrPlatformComponents->IstwiElements, &ptrConfigElement->ListNode);
    }

    /* Free up the temp buffer */
    haliFree (ptrConfigPageData);

    return BPLANE_STATUS_SUCCESS;
}

/******************************************************************************
 *
 * @Name:        bplaneValidateConnector
 *
 * @Description: Checks the validity of all connectors
 *
 * @param PtrParams - Pointer to Backplane info  structure
 *
 * @return      BPLANE_STATUS_SUCCESS      : Successfully read the information
 *              BPLANE_STATUS_INVALID_LANE : Connectors have overlapping lanes
 *
 * @note Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS
bplaneValidateConnector(
    PTR_BPLANE_INFO             ptrBplane
    )
{
    PTR_BPLANE_CONNECTOR       ptrConnector1;
    PTR_BPLANE_CONNECTOR       ptrConnector2;
    PTR_GEN_LIST_NODE          ptrConnectorNode1;
    PTR_GEN_LIST_NODE          ptrConnectorNode2;
    U16                        connector1StartLane;
    U16                        connector2StartLane;
    U16                        connector1LastLane;
    U16                        connector2LastLane;

    /* Loop over entire list */
    ptrConnectorNode1 = haliGenListGetNext (&ptrBplane->ConnectorsList);

    while( !haliGenListIsAfterLastNode (&ptrBplane->ConnectorsList, ptrConnectorNode1) )
    {
        /* Get the connector element */
        ptrConnector1 = haliGenListGetEntry (ptrConnectorNode1, BPLANE_CONNECTOR, ListNode);
        connector1StartLane = ptrConnector1->StartLane;
        connector1LastLane = ptrConnector1->StartLane + ptrConnector1->ConnectorWidth - 1;

        /* Loop over entire list */
        ptrConnectorNode2 = haliGenListGetNext (ptrConnectorNode1);

        while( !haliGenListIsAfterLastNode (&ptrBplane->ConnectorsList, ptrConnectorNode2) )
        {
            /* Get the connector element */
            ptrConnector2 = haliGenListGetEntry (ptrConnectorNode2, BPLANE_CONNECTOR, ListNode);
            connector2StartLane = ptrConnector2->StartLane;
            connector2LastLane = ptrConnector2->StartLane + ptrConnector2->ConnectorWidth - 1;

            /* Check if the lanes in connector configuartion are overlapping.
             * One connectors startlane or endlane shouldn't be falling
             * within the start and end lane of another connector.
             *
             * +-----------------+                           +------------------+
             * |   Cx  +---------|-------+    or    +--------|---------+  Cy    |
             * +-------|---------+  Cy   |          |    Cx  +---------|--------+
             *         +-----------------+          +------------------+
             */

            if ((( connector1StartLane <= connector2StartLane ) &&
                 ( connector2StartLane <= connector1LastLane )) ||
                (( connector1StartLane <= connector2LastLane ) &&
                 ( connector2LastLane <= connector1LastLane )) ||
                (( connector2StartLane <= connector1StartLane ) &&
                 ( connector1StartLane <= connector2LastLane )) ||
                (( connector2StartLane <= connector1LastLane ) &&
                 ( connector1LastLane <= connector2LastLane )))
            {
                BPL_TRACE1_MACRO(
                    HALI_TRACE_SEVERITY_ERROR,
                    BPL_TRACE_STR_OVERLAPPING_CONN_CONFIG,
                    BPL_TRACE_MASK_ENUMERATION,
                    ptrConnector1->StartLane
                    );
                return BPLANE_STATUS_INVALID_LANE;
            }
            /* Get next connector */
            ptrConnectorNode2 = haliGenListGetNext (ptrConnectorNode2);
        }
        /* Get next connector */
        ptrConnectorNode1 = haliGenListGetNext (ptrConnectorNode1);
    }

    return BPLANE_STATUS_SUCCESS;
}

/******************************************************************************
 *
 * @Name:         bplaneReadConnectorConfigPage
 *
 * @Description:  Reads connector information to backplane data structure from
 *                configuration page
 *
 * @param:        PtrBackplane : Pointer to backplane structure
 *
 * @return        BPLANE_STATUS_SUCCESS          : Successfully read the information
 *                BPLANE_STATUS_CONFIG_READ_FAIL : Failed to read the platform information
 *                BPLANE_STATUS_BPLANE_NOT_DETECTED : No backplane configuration detected
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS bplaneReadConnectorConfigPage (PTR_BPLANE_INFO PtrBplane)
{
    U8                                 sidebandSignalCount;
    U8                                *ptrConfigPageData;
    U16                                istwiComponentId;
    U32                                byteCount;
    U32                                configPageSize;
    GEN_LIST                          *PtrConnectorsList;
    HALI_CFG_STATUS                    configReadStatus;
    PTR_BPLANE_CONNECTOR               ptrConnectorElement;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG   configPageReadFlags;
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT ptrSidebandSignalElement;

    PtrConnectorsList = &PtrBplane->ConnectorsList;

    /* Get the platform configuration size */
    configPageSize = oemGetCfgPageSize (HALI_MFG_CONFIG_BPLANE_CONNECTOR_PAGE_ID);

    /* Allocate buffer to store connector configuration raw data */
    ptrConfigPageData = haliMalloc (HALI_MEMORY_ID_IMEM, configPageSize);

    if(ptrConfigPageData == NULL)
    {
        ErrorPrintf((
            "ERROR: Unable to allocate memory for Connector config page\n"
            ));

        return BPLANE_STATUS_CONFIG_READ_FAIL;
    }

    /* Initialize configuration  buffer*/
    BPLANE_ZERO_MEMORY (ptrConfigPageData, configPageSize);

    /* Read configuration page information from beginning */
    configPageReadFlags.Offset = 0;

    /* Ignore configuration header while reading configuration page data */
    configPageReadFlags.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;

    /* Read configuration page data */
    configReadStatus = haliCfgReadBuffered (HALI_CFG_MFG_REGION,
                                            HALI_MFG_CONFIG_BPLANE_CONNECTOR_PAGE_ID,
                                            configPageReadFlags,
                                            ptrConfigPageData,
                                            configPageSize,
                                            NULL);

    /* Make sure configuration data is read successfully */
    if(configReadStatus != HALI_CFG_SUCCESS)
    {
        ErrorPrintf((
            "ERROR: Connector config page retrieval failed. Status %d\n",
            configReadStatus
            ));

        haliFree (ptrConfigPageData);
        if( configReadStatus == HALI_CFG_PAGE_NOT_FOUND )
        {
            return BPLANE_STATUS_BPLANE_NOT_DETECTED;
        }

        /* ERROR: Connector config page retrieval failed. status %d */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_ERR_CONN_CFG_PG_RD_FAILED,
            BPL_TRACE_MASK_GENERAL,
            configReadStatus
            );

        return BPLANE_STATUS_CONFIG_READ_FAIL;
    }

    /* Parse the data from beginning */
    byteCount = 0;

    while(byteCount < configPageSize)
    {
        /* Prepare each connector element to add to the list */
        ptrConnectorElement = haliMalloc (HALI_MEMORY_ID_IMEM, sizeof(BPLANE_CONNECTOR));

        if(ptrConnectorElement == NULL)
        {
            ErrorPrintf((
                "ERROR: Unable to allocate memory for Connector element\n"
                ));

            haliFree (ptrConfigPageData);

            return BPLANE_STATUS_CONFIG_READ_FAIL;
        }

        BPLANE_ZERO_MEMORY (ptrConnectorElement, sizeof(BPLANE_CONNECTOR));

        /* Initialize side band signal list for this connector */
        haliGenListInit (&ptrConnectorElement->SideBandSignalsList);

        /* Read connector name text length  */
        ptrConnectorElement->ConnectorNameLen = ptrConfigPageData[byteCount];

        byteCount += BPLANE_CONNECTOR_ELEMENT_TEXT_LEN_SIZE;

        ptrConnectorElement->PtrConnectorName = haliMalloc( HALI_MEMORY_ID_IMEM,
                                                            ptrConnectorElement->ConnectorNameLen + 1 );

        if(ptrConnectorElement->PtrConnectorName == NULL)
        {
            ErrorPrintf((
                "ERROR: Unable to allocate memory for Connector name\n"
                ));

            haliFree (ptrConfigPageData);

            haliFree (ptrConnectorElement);

            return BPLANE_STATUS_CONFIG_READ_FAIL;
        }

        /* Read connector name from the configuration page */
        haliMemcpy( ptrConnectorElement->PtrConnectorName,
                    &ptrConfigPageData[byteCount],
                    ptrConnectorElement->ConnectorNameLen );

        /* Add String termination to the connector name */
        ptrConnectorElement->PtrConnectorName[ptrConnectorElement->ConnectorNameLen] = '\0';

        byteCount += ptrConnectorElement->ConnectorNameLen;

        /* Read starting lane information */
        ptrConnectorElement->StartLane = ptrConfigPageData[byteCount];

        byteCount += BPLANE_CONNECTOR_ELEMENT_START_LANE_SIZE;

        /* Read lane width information */
        ptrConnectorElement->ConnectorWidth = ptrConfigPageData[byteCount];

        byteCount += BPLANE_CONNECTOR_ELEMENT_LANE_WIDTH_SIZE;

        /* Read backplane type information */
        ptrConnectorElement->BplaneType = (BPLANE_TYPE)ptrConfigPageData[byteCount];

        byteCount += BPLANE_CONNECTOR_ELEMENT_BPLANE_TYPE_SIZE;

        /* Read backplane controller I2C address */
        ptrConnectorElement->ControllerAddr = ptrConfigPageData[byteCount];

        byteCount += BPLANE_CONNECTOR_ELEMENT_CNTLR_ADDR_SIZE;

        /* Skip over unused fields reserved for future use */
        byteCount += BPLANE_CONNECTOR_ELEMENT_CONFIG_RESV1_SIZE;

        /* Read Connector Configuration Flags */
        ptrConnectorElement->Flags = *(U16 *)&ptrConfigPageData[byteCount];
        byteCount += BPLANE_CONNECTOR_ELEMENT_FLAGS_SIZE;

        /* Read the delay period (ms) before PERST can be de-asserted */
        ptrConnectorElement->RstDelayTimeMs = *(U16 *)&ptrConfigPageData[byteCount];
        byteCount += BPLANE_CONNECTOR_ELEMENT_RST_DELAY_SIZE;

        ptrConnectorElement->DebounceDelayTimeMs = *(U16 *)&ptrConfigPageData[byteCount];
        byteCount += BPLANE_CONNECTOR_ELEMENT_DEBOUNCE_DELAY_SIZE;

        /* Each sideband signal begins at 64 bit dword boundary */
        byteCount = BPLANE_ROUND_UP_NUM (byteCount, BPLANE_DEFAULT_CONFIG_PAGE_DWORD_BOUNDARY);

        for(sidebandSignalCount = 0; sidebandSignalCount < BPLANE_SIDEBAND_SIGNAL_COUNT; ++sidebandSignalCount)
        {
            if(ptrConfigPageData[byteCount] == BPLANE_SIDEBAND_SIGNAL_INVALID)
            {
                byteCount += BPLANE_DEFAULT_CONFIG_PAGE_DWORD_BOUNDARY;
                continue;
            }
            /* Prepare each side band signal element */
            ptrSidebandSignalElement = haliMalloc(
                                           HALI_MEMORY_ID_IMEM,
                                           sizeof(BPLANE_SIDEBAND_SIGNAL_ELEMENT)
                                           );

            if(ptrSidebandSignalElement == NULL)
            {
                ErrorPrintf((
                    "ERROR: Unable to allocate memory for sideband element\n"
                    ));

                haliFree (ptrConfigPageData);

                haliFree (ptrConnectorElement);

                return BPLANE_STATUS_CONFIG_READ_FAIL;
            }

            BPLANE_ZERO_MEMORY(
                ptrSidebandSignalElement,
                sizeof(BPLANE_SIDEBAND_SIGNAL_ELEMENT)
                );

            /* Read side band signal type information */
            ptrSidebandSignalElement->SignalType = ptrConfigPageData[byteCount];

            byteCount += BPLANE_CONNECTOR_ELEMENT_SIDEBAND_TYPE_SIZE;

            /* Read Mux channel type information */
            ptrSidebandSignalElement->MuxChannel = ptrConfigPageData[byteCount];

            byteCount += BPLANE_CONNECTOR_ELEMENT_MUX_CHANNEL_SIZE;

            /* Read 2-Wire ID */
            istwiComponentId = *(U16 *)&ptrConfigPageData[byteCount];

            byteCount += BPLANE_CONNECTOR_ELEMENT_ISTWI_ID_SIZE;

            ptrSidebandSignalElement->PtrIstwiElement =
                bplaneGetMatchingIstwiElement(&PtrBplane->PlatformInfo.IstwiElements,
                                              istwiComponentId);

            /* Read GPIO pin position */
            ptrSidebandSignalElement->GPIOPinPos = ptrConfigPageData[byteCount];

            byteCount += BPLANE_CONNECTOR_ELEMENT_GPIO_POS_SIZE;

            /* Ignore reserved bytes */
            byteCount += BPLANE_CONNECTOR_ELEMENT_RESERVED_BYTES;

            /* Insert new side band signal element to the list */
            haliGenListInsert(&ptrConnectorElement->SideBandSignalsList,
                              &ptrSidebandSignalElement->ListNode);
        }

        /* Each connector shall begin at 64 bit dword boundary */
        byteCount = BPLANE_ROUND_UP_NUM(byteCount,
                                        BPLANE_DEFAULT_CONFIG_PAGE_DWORD_BOUNDARY);

        /* Insert new connector to connectors list */
        haliGenListInsertTail(PtrConnectorsList,
                              &ptrConnectorElement->ListNode);

        /* Increment the connector count seen so far */
        PtrBplane->ConnectorsCount++;
    }

    /* Free up the temp buffer */
    haliFree (ptrConfigPageData);

    /* Check if the connector configuartions are valid */
    return bplaneValidateConnector(PtrBplane);
}

/******************************************************************************
 *
 * @Name:        bplaneConnectorStateCheckTask
 *
 * @Description: Checks the status of all connectors
 *
 * @param BoolTerminate - Flag to indicate final time task will be allowed to
 *                        execute & should cleanup if TRUE
 * @param PtrParams - Pointer to Backplane info  structure
 *
 * @return The number of milliseconds before task should execute again or
 *         #BPLANE_DEFER_TASK_TERMINATE if no longer needs to be called again
 *
 * @note This function is expected to be called as a deferred task
 * @note Function has multiple returns
 *
 *****************************************************************************/
U32
bplaneConnectorStateCheckTask(
    BOOL                        BoolTerminate,
    PTR_BPLANE_TASK_INIT        PtrParams
    )
{
    PTR_GEN_LIST_NODE          ptrConnectorNode;
    PTR_BPLANE_CONNECTOR       ptrConnector;
    PTR_BPLANE_INFO            ptrBplane;

    ptrBplane = (PTR_BPLANE_INFO)PtrParams;

    /* Loop over entire list */
    ptrConnectorNode = haliGenListGetNext (&ptrBplane->ConnectorsList);

    while( !haliGenListIsAfterLastNode (&ptrBplane->ConnectorsList, ptrConnectorNode) )
    {
        /* Get the connector element */
        ptrConnector = haliGenListGetEntry (ptrConnectorNode, BPLANE_CONNECTOR, ListNode);

        /* Check whether the connector probe was completed */
        if( (ptrConnector->State != BPLANE_STATE_PROBE_FAILED) &&
            (ptrConnector->State != BPLANE_STATE_PROBE_SKIPPED) &&
            (ptrConnector->State != BPLANE_STATE_PROBE_DONE) )
        {
            if( BoolTerminate == TRUE )
            {
                ptrBplane->OverallStatus = BPLANE_STATE_PROBE_FAILED;

                return BPLANE_DEFER_TASK_TERMINATE;
            }
            return BPLANE_STATUS_CHECK_INTERVAL;
        }

        /* Get next connector */
        ptrConnectorNode = haliGenListGetNext (ptrConnectorNode);
    }

    /* Overall probe was completed, individual connector status is stored in connector's state */
    ptrBplane->OverallStatus = BPLANE_STATE_PROBE_DONE;

    return BPLANE_DEFER_TASK_TERMINATE;
}

/* Constructor and Destructor functions */
/******************************************************************************
 *
 * @Name:         bplaneInitDataStructure
 *
 * @Description:  Initializes data structures of a given backplane
 *
 * @param:        PtrBackplane : Pointer to backplane structure
 *
 *****************************************************************************/
void bplaneInitDataStructure (PTR_BPLANE_INFO PtrBplane)
{
    /* No connectors are found at this moment */
    PtrBplane->ConnectorsCount = 0;
    PtrBplane->ActiveMuxChannel = 0xFF;
    PtrBplane->ToggleGpioTimerHdl = HALI_OS_INVALID_HANDLE;
    haliGenListInit (&PtrBplane->ConnectorsList);

    /* Get the time stamp at which backplane module getting initialized */
    PtrBplane->InitTimeStamp = haliOsGetTimeStamp();

    /* Initialize platform components data structure */
    haliGenListInit (&PtrBplane->PlatformInfo.IstwiElements);

    /* Initialize backplane thread structure */
    PtrBplane->EventsInfo.EventThreadInfo.PtrStack      = NULL;
    PtrBplane->EventsInfo.EventThreadInfo.ThreadState   = BPLANE_THREAD_NOT_CREATED;
    PtrBplane->EventsInfo.EventThreadInfo.ThreadHandle  = HALI_OS_INVALID_HANDLE;
    BPLANE_ZERO_MEMORY (&PtrBplane->EventsInfo.EventThreadInfo.ThreadName, BPLANE_THREAD_STR_MAX);

    /* Initialize event group */
    PtrBplane->EventsInfo.EventGroup = HALI_OS_INVALID_HANDLE;

    /* Initialize backplane active events */
    BPLANE_ZERO_MEMORY (&PtrBplane->EventsInfo.ActiveEvents, sizeof(BPLANE_LANE_MASK));

    /* Initialize backplane event structure */
    PtrBplane->EventsInfo.DeferredTasks.TaskMutex = HALI_OS_INVALID_HANDLE;
    haliGenListInit (&PtrBplane->EventsInfo.DeferredTasks.TasksList);
    PtrBplane->IstwiThreadLevelMutex = HALI_OS_INVALID_HANDLE;

}

/******************************************************************************
 *
 * @Name:         bplaneReleaseDataStructure
 *
 * @Description:  Frees data structures of a given backplane
 *
 * @param:        PtrBackplane : Pointer to backplane structure
 *
 *****************************************************************************/
void bplaneReleaseDataStructure(PTR_BPLANE_INFO PtrBplane)
{
    /* Signal backplane thread to stop if it is currently running */
    if ( PtrBplane->EventsInfo.EventThreadInfo.ThreadState
         == BPLANE_THREAD_RUNNING )
    {
        /* Set appropriate event to be handled by the drive state change handler  */
        haliOsEventFlagsSet( PtrBplane->EventsInfo.EventGroup,
                             BPLANE_INT_EVENT_EXIT,
                             HALI_OS_ANY );

        /* Sleep a bit to allow the thread to cleanup and exit */
        haliOsThreadSleep( TIME_MS_TO_TICKS( BPLANE_THREAD_EXIT_DELAY_MS ) );
    }

    /* Mark thread state as exiting so as to stop adding any new task to deferred list */
    PtrBplane->EventsInfo.EventThreadInfo.ThreadState = BPLANE_THREAD_EXITING;

    /* Release thread resources */
    if ( PtrBplane->EventsInfo.EventThreadInfo.ThreadHandle
         != HALI_OS_INVALID_HANDLE )
    {
        haliOsThreadTerminate( PtrBplane->EventsInfo.EventThreadInfo.ThreadHandle );
        haliOsThreadDelete( PtrBplane->EventsInfo.EventThreadInfo.ThreadHandle );
        haliOsReleaseObject( PtrBplane->EventsInfo.EventThreadInfo.ThreadHandle );
        PtrBplane->EventsInfo.EventThreadInfo.ThreadHandle = HALI_OS_INVALID_HANDLE;
    }

    /* Free up thread stack */
    if ( PtrBplane->EventsInfo.EventThreadInfo.PtrStack != NULL )
    {
        haliFree( PtrBplane->EventsInfo.EventThreadInfo.PtrStack );
        PtrBplane->EventsInfo.EventThreadInfo.PtrStack = NULL;
    }

    /* Delete deferred task mutex and remove all the deferred task elements */
    if ( PtrBplane->EventsInfo.DeferredTasks.TaskMutex != HALI_OS_INVALID_HANDLE )
    {
        bplaneFreeMutex( &PtrBplane->EventsInfo.DeferredTasks.TaskMutex );

        bplaneReleaseDeferredTaskListElements( &PtrBplane->EventsInfo.DeferredTasks.TasksList );
    }
    /* delete IstwiThreadLevelMutex */
    if ( PtrBplane->IstwiThreadLevelMutex != HALI_OS_INVALID_HANDLE )
    {
        bplaneFreeMutex( &PtrBplane->IstwiThreadLevelMutex );
    }

    /* Delete event group of deferred tasks */
    if ( PtrBplane->EventsInfo.EventGroup != HALI_OS_INVALID_HANDLE )
    {
        haliOsDeleteEventGroup( PtrBplane->EventsInfo.EventGroup );
        haliOsReleaseObject( PtrBplane->EventsInfo.EventGroup );
        PtrBplane->EventsInfo.EventGroup = HALI_OS_INVALID_HANDLE;
    }

    /* Disable ISR from GPIO registration */
    haliGpioSetInterruptType( HALI_GPIO_IRQ_FIQ_DISABLED, NULL );

    /* Clear all active events */
    BPLANE_ZERO_MEMORY( &PtrBplane->EventsInfo.ActiveEvents, sizeof(BPLANE_LANE_MASK) );

    /* Release managed HFCs on all connectors */
    bplaneReleaseConnectorListElements( &PtrBplane->ConnectorsList );

    /* Mark all connectors are released */
    PtrBplane->ConnectorsCount = 0U;

    /* Release Platform components structure */
    bplaneReleasePlatformListElements( &PtrBplane->PlatformInfo );
}


/******************************************************************************
 *
 * @Name:         bplaneReleasePlatformListElements
 *
 * @Description:  This routine frees up all platform elements from the list
 *
 * @param:        PtrPlatformComponents : Pointer to platform components
 *
 *****************************************************************************/
void bplaneReleasePlatformListElements (PTR_BPLANE_PLATFORM_COMPONENTS PtrPlatformComponents)
{
    GEN_LIST                *PtrElementsList;
    PTR_GEN_LIST_NODE        ptrListNode;
    PTR_BPLANE_ISTWI_ELEMENT ptrListElement;

    PtrElementsList = &PtrPlatformComponents->IstwiElements;

    /* Loop over all list elements */
    while(! haliGenListIsEmpty (PtrElementsList))
    {
        /* Get next element in the list */
        ptrListNode = haliGenListGetNext (PtrElementsList);

        /* Extract platform element from the node */
        ptrListElement = haliGenListGetEntry (ptrListNode, BPLANE_ISTWI_ELEMENT, ListNode);

        /* Remove node from the list */
        haliGenListRemove (ptrListNode);

        /* Free platform data structure */
        haliFree (ptrListElement);
    }
}

/******************************************************************************
 *
 * @Name:         bplaneReleaseDeferredTaskListElements
 *
 * @Description:  This routine frees up all deferred elements from the list
 *
 * @param:        PtrElementsList : List of elements that needs to be freed
 *
 *****************************************************************************/
void bplaneReleaseDeferredTaskListElements (GEN_LIST *PtrElementsList)
{
    PTR_GEN_LIST_NODE ptrDeferredTaskNode;

    while( haliGenListIsEmpty( PtrElementsList ) == FALSE )
    {
        /* Look for next deferred task to process */
        ptrDeferredTaskNode = haliGenListGetNext(  PtrElementsList );

        /* Remove the list node as this is not being processed again */
        haliGenListRemove( ptrDeferredTaskNode );
    }
}

/******************************************************************************
 *
 * @Name:         bplaneReleaseConnectorListElements
 *
 * @Description:  This routine invokes backplane related functions to release
 *                all HFC and DFC memory and deletes all connector related
 *                memory
 *
 * @param:        PtrElementsList : List of elements that needs to be freed
 *
 *****************************************************************************/
void bplaneReleaseConnectorListElements (GEN_LIST *PtrElementsList)
{
    PTR_GEN_LIST_NODE    ptrListNode;
    PTR_BPLANE_CONNECTOR ptrConnector;

    /* Loop over all list elements */
    while(! haliGenListIsEmpty (PtrElementsList))
    {
        /* Get next connector node in the list */
        ptrListNode = haliGenListGetNext (PtrElementsList);

        /* Extract connector information */
        ptrConnector = haliGenListGetEntry (ptrListNode, BPLANE_CONNECTOR, ListNode);

        /* Not going to process the node again */
        haliGenListRemove (ptrListNode);

        /* Call backplane specific function to clear HFC data structure */
        if(ptrConnector->BplaneMonitorFunctions.PtrBplaneBringDownHfc != NULL)
        {
            ptrConnector->BplaneMonitorFunctions.PtrBplaneBringDownHfc (ptrConnector);
        }

        /* Release all side band signal data structure corresponding to this connector */
        bplaneReleaseSideBandSignalElements (&ptrConnector->SideBandSignalsList);

        /* Release memory allocated for connector name */
        haliFree (ptrConnector->PtrConnectorName);

        /* Free connector data structure */
        haliFree (ptrConnector);
     }
}

/******************************************************************************
 *
 * @Name:         bplaneReleaseSideBandSignalElements
 *
 * @Description:  This routine frees all side band signal list elements
 *
 * @param:        PtrElementsList : List of elements that needs to be freed
 *
 *****************************************************************************/
void bplaneReleaseSideBandSignalElements (GEN_LIST *PtrElementsList)
{
    PTR_GEN_LIST_NODE                  ptrListNode;
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT ptrSignalElement;

    /* Loop over all list elements */
    while(! haliGenListIsEmpty (PtrElementsList))
    {
        /* Get next element in the list */
        ptrListNode = haliGenListGetNext (PtrElementsList);

        /* Extract signal element element from the node */
        ptrSignalElement = haliGenListGetEntry (ptrListNode, BPLANE_SIDEBAND_SIGNAL_ELEMENT, ListNode);

        /* Remove node from the list */
        haliGenListRemove (ptrListNode);

        /* Free signal element */
        haliFree (ptrSignalElement);
     }
}

/******************************************************************************
 *
 * @Name:         bplaneGetMatchingIstwiElement
 *
 * @Description:  This routine returns pointer to matching 2-Wire component
 *                based on the unique two bytes ID
 *
 * @param:        PtrElementsList : List of 2-Wire components
 *                IstwiId         : Unique ID of 2-Wire component
 *
 * @return:       PTR_BPLANE_ISTWI_ELEMENT : Pointer to matching 2-Wire component
 *                NULL                     : If no matching components found
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
PTR_BPLANE_ISTWI_ELEMENT
bplaneGetMatchingIstwiElement(
    GEN_LIST *PtrElementsList,
    U16 IstwiId)
{
    PTR_GEN_LIST_NODE        ptrListNode;
    PTR_BPLANE_ISTWI_ELEMENT ptrListElement;

    /* Get the first element from the list */
    ptrListNode = haliGenListGetNext( PtrElementsList );

    /* Loop over all list elements */
    while (!haliGenListIsAfterLastNode(
                PtrElementsList, ptrListNode))
    {
        /* Extract platform element from the node */
        ptrListElement =
            haliGenListGetEntry(
                ptrListNode,
                BPLANE_ISTWI_ELEMENT,
                ListNode);

        /* Check if matching element found */
        if ( ptrListElement->IstwiId == IstwiId )
        {
            return ptrListElement;
        }

        /* Get next element in the list */
        ptrListNode = haliGenListGetNext( ptrListNode );
     }

    return NULL;
}

/* API Functions */

/******************************************************************************
 *
 * @Name:         bplanePerstControl
 *
 * @Description:  (De)Asserts the PERSTn side-band signal on the BP connector
 *
 * @param         PtrConnector: Pointer to physical connector
 * @param         DeAssert: indicates whether to assert (0) to de-assert (1)
 *
 * @retval        #BPLANE_STATUS_SUCCESS : PERSTn signal is (De)asserted
 * @retval        #BPLANE_STATUS_FAILED  : Failed to update PERSTn signal
 *
 * @note:         Function has multiple returns
 *
 *                PERST is active-low signal, hence assertion means driving
 *                "0" (Low) on the pin and de-assertion is "1" (High)
 *
 *****************************************************************************/
BPLANE_STATUS
bplanePerstControl( PTR_BPLANE_CONNECTOR PtrConnector, U8 DeAssert )
{
    HALI_GPIO_PIN                      gpioPinPos;
    HALI_GPIO_SETTING                  gpioPinStatus;
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT ptrSidebandSignalElement;

    /* Get the element structure for PERSTn sideband signal */
    ptrSidebandSignalElement = bplaneGetSidebandElementByType(
                                   &PtrConnector->SideBandSignalsList,
                                   BPLANE_SIDE_BAND_SIGNAL_PERST);

    if( ptrSidebandSignalElement == NULL )
    {
        return BPLANE_STATUS_FAILED;
    }

    // Find out the GPIO pin this signal is mapped to
    gpioPinPos = (HALI_GPIO_PIN)ptrSidebandSignalElement->GPIOPinPos;
    gpioPinStatus = haliGpioGetDataOut( gpioPinPos );

    if (DeAssert)
    {
        if (gpioPinStatus == HALI_GPIO_SET )
        {
            BPL_TRACE1_MACRO(
                HALI_TRACE_SEVERITY_INFO,
                BPL_TRACE_STR_PERST_ALREADY_DEASSERTED,
                BPL_TRACE_MASK_GENERAL,
                gpioPinPos
                );
        }
        else
        {
            haliGpioSetDataOut( gpioPinPos, HALI_GPIO_SET );
        }
    }
    else
    {
        if (gpioPinStatus == HALI_GPIO_CLEAR )
        {
            BPL_TRACE1_MACRO(
                HALI_TRACE_SEVERITY_INFO,
                BPL_TRACE_STR_PERST_ALREADY_ASSERTED,
                BPL_TRACE_MASK_GENERAL,
                gpioPinPos
                );
        }
        else
        {
            haliGpioSetDataOut( gpioPinPos, HALI_GPIO_CLEAR );
        }
    }

    return BPLANE_STATUS_SUCCESS;
}

/**
 * @Name:   bplaneGetBackplaneType()
 *
 * @Description: This API returns the type of backplane
 *               connected to the PCIe port
 *
 * @param StartLaneNum  - Startlane of the PCIe port
 *
 * @return #BPLANE_TYPE - Returns the backplane type.
 *
 * @note - Function has multiple returns
 * @note - Return value is BPLANE_TYPE_NONE, when there is no backplane
 *         connected or there is a problem with the backplane.
 * @note - Return value is BPLANE_TYPE_UNKNOWN, if the probing has
 *         not started or it is in-progress
 *
 *****************************************************************************/
BPLANE_TYPE bplaneGetBackplaneType(U8 StartLaneNum)
{
    PTR_BPLANE_CONNECTOR ptrConnector;

    if( gBplane.OverallStatus == BPLANE_STATE_INIT )
    {
        return BPLANE_TYPE_UNKNOWN;
    }

    /* BP module starts probing connectors during
     * in-progress state. Done state is after this and each
     * connector will update its own state during probe.
     */
    if( (gBplane.OverallStatus == BPLANE_STATE_PROBE_IN_PROGRESS) ||
        (gBplane.OverallStatus == BPLANE_STATE_PROBE_DONE) )
    {
        ptrConnector = bplaneGetHfcConnector( StartLaneNum );
        if (!ptrConnector)
        {
            ErrorPrintf((
                "ERROR: %s: No matching connector found for PCIe Lane %d\n",
                __func__,
                StartLaneNum
                ));
            /* ERROR: No matching connector found for PCIe Lane %d */
            BPL_TRACE1_MACRO(
                HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_NO_MATCHING_CONN_FOUND,
                BPL_TRACE_MASK_LED,
                StartLaneNum
                );

            return BPLANE_TYPE_NONE;
        }

        /* Probing completed for this connector */
        if( ptrConnector->State == BPLANE_STATE_PROBE_DONE )
        {
            return ptrConnector->BplaneType;
        }

        /* BP type is not identified since the probing is not completed */
        if( (ptrConnector->State == BPLANE_STATE_PROBE_IN_PROGRESS) ||
             (ptrConnector->State == BPLANE_STATE_NOT_PROBED) ||
             (ptrConnector->State == BPLANE_STATE_PROBE_SKIPPED) )
        {
            return BPLANE_TYPE_UNKNOWN;
        }
    }

    /* Probing failed or no BP detected */
    return BPLANE_TYPE_NONE;
}

/******************************************************************************
 *
 * @Name:         bplaneQueryLaneCapability
 *
 * @Description:  This routine returns the maximum lane width and link speed
 *                for the DFC with the starting lane number
 *
 * @param:        StartLaneNum : Starting physical lane number corresponding to
 *                               the Drive Facing Connector for which lane
 *                               capabilities need to be returned
 *                PtrLaneWidth : Maximum Supported Lane width for the DFC
 *                ptrLinkSpeed : Maximum Supported Link speed for the DFC
 *
 * @retval:       BPLANE_STATUS_SUCCESS : Returns the Lane Capabilities
 * @retval:       BPLANE_STATUS_FAILED  : Failed to retrieve Lane Capabilities
 * @retval:       BPLANE_STATUS_NOT_ENABLED : Backplane support is not enabled
 *
 * @note:         This function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS bplaneQueryLaneCapability(
                U8 StartLaneNum, U8 *PtrLaneWidth, U8 *ptrLinkSpeed )
{
    BPLANE_STATUS       status;
    BPLANE_SLOT_INFO    slotInfo;

    status = bplaneGetSlotInfo( StartLaneNum, &slotInfo );
    if ( status == BPLANE_STATUS_SUCCESS )
    {
        if ( (slotInfo.MaxLinkWidth == 0xFF) ||
             (slotInfo.MaxLinkSpeed == 0xFF) )
        {
            return BPLANE_STATUS_NOT_ENABLED;
        }

        *PtrLaneWidth = slotInfo.MaxLinkWidth;
        *ptrLinkSpeed = slotInfo.MaxLinkSpeed;

        return BPLANE_STATUS_SUCCESS;
    }

    return BPLANE_STATUS_FAILED;
}

/******************************************************************************
 *
 * @Name:         bplaneIsSlotPowerCapable
 *
 * @Description:  This routine queries the backplane controller to determine if
 *                the power can be controlled for a specific slot.
 *
 * @param:        StartLaneNum : Starting physical lane number for the drive slot
 *                to be queried for power control capability
 *
 * @retval TRUE   Slot power can be controlled for the drive slot.
 *
 * @retval FALSE  The power can not be controlled or an error occurred while
 *                communicating with the backplane controller.
 *
 *****************************************************************************/
BOOL bplaneIsSlotPowerCapable( U8 StartLaneNum )
{
    BPLANE_STATUS       status;
    BPLANE_SLOT_INFO slotInfo;

    status = bplaneGetSlotInfo( StartLaneNum, &slotInfo );

    return ( status == BPLANE_STATUS_SUCCESS ) && slotInfo.PowerControlCapable;
}

/******************************************************************************
 *
 * @Name:         bplaneQueryDriveStatus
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
BPLANE_DRIVES_TYPE bplaneQueryDriveStatus (U8 StartLaneNum)
{
    /* Unsupported at this moment */
    return BPLANE_DRIVE_TYPE_UNSUPPORTED;
}

/**
 * @Name:   bplaneIsDeviceOff()
 *
 * @Description: This routine queries the backplane controller to read the
 *               Device Off status for a specified drive slot.
 *
 * @param StartLaneNum - Startlane of the drive slot
 *
 * @retval TRUE The device power is turned off for this slot.
 *
 * @retval FALSE The device power is either turned on or an error occurred
 *               communicating with the controller.
 *****************************************************************************/
BOOL bplaneIsDeviceOff( U8 StartLaneNum )
{
    BOOL                driveOff = FALSE;
    BPLANE_STATUS       status;
    BPLANE_SLOT_INFO slotInfo;

    status = bplaneGetSlotInfo( StartLaneNum, &slotInfo );
    if ( status == BPLANE_STATUS_SUCCESS )
    {
        driveOff = slotInfo.DeviceOff;
    }

    return driveOff;
}

/******************************************************************************
 *
 * @Name:         bplaneDeviceTurnOn
 *
 * @Description:  This routine turns on the device installed on the physical
 *                lane
 *
 * @param:        StartLaneNum : Starting physical lane number for which
 *                               device has to be turned on
 *
 * @retval:       BPLANE_STATUS_SUCCESS      : Drive has successfully turned on
 *                BPLANE_STATUS_FAILED       : Failed to turn on the device
 *                BPLANE_STATUS_INVALID_LANE : Invalid Physical lane has passed
 *                                             to this routine
 *                BPLANE_STATUS_UNSUPPORTED  : Device on functionality is not
 *                                             supported
 *
 *****************************************************************************/
BPLANE_STATUS bplaneDeviceTurnOn (U8 StartLaneNum)
{
    /* Unsupported at this moment */
    return BPLANE_STATUS_UNSUPPORTED;
}

/******************************************************************************
 *
 * @Name:         bplaneDeviceTurnOff
 *
 * @Description:  This routine turns off the device installed on the physical
 *                lane
 *
 * @param:        StartLaneNum : Starting physical lane number for which
 *                               device has to be turned off
 *
 * @retval:       BPLANE_STATUS_SUCCESS      : Drive has successfully turned off
 *                BPLANE_STATUS_FAILED       : Failed to turn off the device
 *                BPLANE_STATUS_INVALID_LANE : Invalid Physical lane has passed
 *                                             to this routine
 *                BPLANE_STATUS_UNSUPPORTED  : Device off functionality is not
 *                                             supported
 *
 *****************************************************************************/
BPLANE_STATUS bplaneDeviceTurnOff (U8 StartLaneNum)
{
    /* Unsupported at this moment */
    return BPLANE_STATUS_UNSUPPORTED;
}

/******************************************************************************
 *
 * @Name:         bplaneResetActiveMuxChannel
 *
 * @Description:  This routine reset the active mux channel value to default
 *
 *****************************************************************************/
INLINE void bplaneResetActiveMuxChannel(void)
{
    gBplane.ActiveMuxChannel = 0xFF;
}

/*******************************************************************************
 *
 * @Name:         bplaneToggleDelayTimerCbFunc
 *
 * @Description:  This routine is the timer call back to perform 2W reset toggle.
 *                it scan through all connectors and check if any of them is under 2w reset
 *                and then continue with neccessary next steps.
 *
 * @param:        Context :  Input parameter to the timer call back fun
 *
 * @note:         As per UBM spec, GPIO assertion LOW time should be between 1 ms and 5 ms
 *                We picked a middle value that is 2 ms for GPIO LOW assertion time.
 *                When 2W reset is started i.e GPIO is asserted LOW and timer is active,
 *                Fw marks current state of a particular connector's reset as
 *                "BPLANE_RESET_STARTED_TIMER_ACTIVE_STATE".
 *                Each time timer is fired, FW increments a tick value local to the connector
 *                which is under 2w reset. Since timer runs on 1 ms, if the incremented tick
 *                become 2 i.e means 2ms time is elapsed and FW start de-asserting the GPIO.
 *                when the next 1ms is elapsed, current state of a particular connector's reset
 *                is moved to "BPLANE_RESET_DONE_SWITCH_I2C_RESET_START"
 *
 ******************************************************************************/
void bplaneToggleDelayTimerCbFunc(U32 Context)
{
    PTR_BPLANE_CONNECTOR    ptrConnector;
    PTR_GEN_LIST_NODE       ptrConnectorNode;
    PTR_BPLANE_INFO         ptrBplane;

    ptrBplane = &gBplane;
    ptrConnectorNode = haliGenListGetNext (&ptrBplane->ConnectorsList);
    while(!haliGenListIsAfterLastNode (&ptrBplane->ConnectorsList, ptrConnectorNode))
    {
        /* Since single timer is used for all connectors, here FW scan thru all connectors.
         * if FW finds 2W reset is triggered for a particular connector and if 2 ms delay
         * is elapsed, it will have to de assert the GPIO.
         */
        ptrConnector = haliGenListGetEntry (ptrConnectorNode, BPLANE_CONNECTOR, ListNode);

        if( ptrConnector->BplaneResetCurrState == BPLANE_RESET_STARTED_TIMER_ACTIVE_STATE)
        {
            ptrConnector->ToggleDelayInMs++;

            if( ptrConnector->ToggleDelayInMs == BPLANE_TOGGLE_DELAY_2MS )
            {
                /* We chose assertion time to be 2ms as per the UBM spec. Since the timer runs
                 * on 1ms, every time timer is fired, Fw increment this tick value local to
                 * connector info. Checking here for tick value of 2 i.e means 2 ms time expiry.
                 */
                PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT    ptrSidebandSignalElement;
                ptrSidebandSignalElement = bplaneGetSidebandElementByType(
                                           &ptrConnector->SideBandSignalsList,
                                           BPLANE_SIDE_BAND_SIGNAL_I2C_RESET
                                           );
                if (ptrSidebandSignalElement != NULL)
                {
                    if( (ptrSidebandSignalElement->PtrIstwiElement == NULL) &&
                        (ptrSidebandSignalElement->GPIOPinPos != INVALID_GPIO_PIN_POS) )
                    {
                        /* If invalid ISTWI element and valid GPIO pin (not 0xFF) found,
                         * then direct GPIO access is used to do ISTWI reset.
                         * Toggle delay (2ms) for GPIO_CLEAR is elapsed. Start GPIO_SET(5ms).
                         */
                        haliGpioSetDataOut((HALI_GPIO_PIN)ptrSidebandSignalElement->GPIOPinPos, HALI_GPIO_SET);
                    }
                    else if( (ptrSidebandSignalElement->PtrIstwiElement != NULL) &&
                             (ptrSidebandSignalElement->GPIOPinPos == INVALID_GPIO_PIN_POS) )
                    {
                        /* If valid ISTWI element and invalid GPIO pin (0xFF) found,
                         * then GPIO access using GPIO expander is used to do ISTWI reset.
                         * Toggle delay (2ms) for GPIO_CLEAR is elapsed. Start GPIO_SET(5ms).
                         */
                        bplaneGpioExpanderDataOutput(ptrSidebandSignalElement, HALI_GPIO_SET);
                    }
                }
            }
            else if( ptrConnector->ToggleDelayInMs == BPLANE_TOGGLE_DELAY_3MS)
            {
                /* Toggle delay (1MS) for GPIO_SET is elapsed. 2ms (LOW) + 1ms(HIGH) = 3ms */
                ptrConnector->ToggleDelayInMs = BPLANE_TOGGLE_DELAY_INIT_VALUE;

                /* 2W reset is performed. Timer's job is done. on chip i2c core reset yet to start*/
                ptrConnector->BplaneResetCurrState = BPLANE_RESET_DONE_SWITCH_I2C_RESET_START;
            }
        }
        ptrConnectorNode = haliGenListGetNext (ptrConnectorNode);
    }
}

/******************************************************************************
 *
 * @Name:        bplaneToggleTimerCreate
 *
 * @Description: This function create a timer for 2w reset GPIO toggling
 *               it is called during BP initialization and only for UBM topology
 *               Single timer will have to handle for all 8 connectors
 *
 * @retval:      TRUE:   either timer is created successfully or already created
 *                       timer is available
 * @retval:      FALSE:  Timer creation failed.
 *
 * @note:        Since single timer has to handle all connectors, Fw need to make sure
 *               only one timer is created eventhough this function is being called more
 *               than once (once per connector)
 *
 *****************************************************************************/
BOOL bplaneToggleTimerCreate(void)
{
    PTR_BPLANE_INFO    ptrBplane;
    HALI_OS_STATUS     timerStatus;

    ptrBplane = &gBplane;

    if( ptrBplane->ToggleGpioTimerHdl == HALI_OS_INVALID_HANDLE )
    {
        /* Single timer shall handle all connectors. Invalid handle check to avoid multiple timers creations */
        ptrBplane->ToggleGpioTimerHdl = haliOSAllocateObject( HALI_MEMORY_ID_IMEM, HALI_OS_TIMER );
        if( HALI_OS_OBJ_ALLOC_SUCCESS(ptrBplane->ToggleGpioTimerHdl) )
        {
            timerStatus = haliOsTimerCreate(ptrBplane->ToggleGpioTimerHdl,
                                        "bplaneResetTimer",
                                        bplaneToggleDelayTimerCbFunc,
                                        0,
                                        TIME_MS_TO_TICKS(1),
                                        TIME_MS_TO_TICKS(1),
                                        HALI_OS_AUTO_START_DISABLE);
            if( HALI_OS_API_FAILURE(timerStatus) )
            {
                haliOsReleaseObject(ptrBplane->ToggleGpioTimerHdl);
                ptrBplane->ToggleGpioTimerHdl = HALI_OS_INVALID_HANDLE;
                return (FALSE);
            }
        }
        else
        {
            /* timer handle allocation failed */
            return (FALSE);
        }
    }
    return TRUE;
}


/******************************************************************************
 *
 * @Name:                    bplaneRecoverIstwiError()
 *
 * @Description:             This function is called to recover ISTWI error
 *                           through increasingly more aggressive measures.
 *                           if any status other than BPLANE_RECOVERY_SUCCESS is returned,
 *                           caller has to just abort the recovery attempts and return
 *                           the corresponding error status.
 *
 * @param PtrConnector     : Internal core reset and i2c mux reset(if supported)
 *                           associated to this Connector shall happen
 * @param CommSidebandType : Type of side band signal element to search for
 * @param ResetLevel       : Current reset level of recovery attempts
 *
 * @retval BPLANE_RECOVERY_SUCCESS                         : recovery can be attempted with the next reset level
 * @retval BPLANE_RECOVERY_ERROR_NULL_CONNECTOR            : NULL PTR_BPLANE_CONNECTOR passed
 * @retval BPLANE_RECOVERY_ERROR_UNSUPPORTED_RESETLEVEL    : unsupported ResetLevel is passed
 * @retval BPLANE_RECOVERY_ERROR_INCORRECT_SIDEBAND_CONFIG : sideband signal element is not properly configured
 * @retval BPLANE_RECOVERY_ERROR_NO_ISTWI_MUX              : I2C mux is not available in this platform.
 *
 * @note    Invoked when the low-level ISTWI driver is unable to recover
 *          from failed I2C transactions using 1st level retry mechanisms.
 *          this API attempt only with internal core reset and i2c
 *          mux reset. 2W reset is done by another API as 2w reset can not
 *          be executed from mini task scheduler context because 2w reset API need/use
 *          longer delays. If failure still remains even after this API is executed,
 *          and a specific status code BPLANE_STATUS_NEED_RESET is propogated to
 *          upper layer to trigger 2w reset
 *
 *          o First level attempt (ResetLevel = 0)is to reset on chip I2C core
 *          o Second level attempt (ResetLevel = 1)is to reset onboard I2C mux
 *            (if supported)+ on chip I2C core
 *          o Fail the transactions if all recovery attempts failed i.e (ResetLevel = 2)
 *
 *          o Function has multiple returns. if FALSE is returned, caller has to just abort
 *            the recovery attempts and return the corresponding error status.
 *
 *****************************************************************************/
BPLANE_RECOVERY_STATUS
bplaneRecoverIstwiError(
    PTR_BPLANE_CONNECTOR     PtrConnector,
    U8                       CommSidebandType,
    BPLANE_RESET_LEVEL       ResetLevel)
{
    PTR_BPLANE_ISTWI_ELEMENT    ptrIstwiElement;
    HALI_ISTWI_CHANNEL          channel;
    BPLANE_RECOVERY_STATUS      retryIstwiOp = BPLANE_RECOVERY_SUCCESS;

    if (PtrConnector == NULL)
    {
        /* PtrConnector is NULL. invalid parameter, abort NOW */
        return(BPLANE_RECOVERY_ERROR_NULL_CONNECTOR);
    }

    if (ResetLevel > BPLANE_ISTWI_MUX_AND_ON_CHIP_I2C_CORE_RESET)
    {
        /* ResetLevel other than 0 and 1 is not supported
         * ResetLevel = 0 First level reset - only internal i2c core reset
         * ResetLevel = 1 Second level reset -ISTWI mux + internal i2c core reset
         */
        return(BPLANE_RECOVERY_ERROR_UNSUPPORTED_RESETLEVEL);
    }
    else
    {
        HALI_GPIO_PIN gpioPinPos;
        PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT ptrSidebandSignalElement;

        ptrSidebandSignalElement = bplaneGetSidebandElementByType(
                                       &PtrConnector->SideBandSignalsList,
                                       CommSidebandType);

        if(ptrSidebandSignalElement == NULL)
        {
            /* sideband signal element is not properly configured */
            return (BPLANE_RECOVERY_ERROR_INCORRECT_SIDEBAND_CONFIG);
        }

        /* Extract ISTWI component for this side band signal */
        ptrIstwiElement = ptrSidebandSignalElement->PtrIstwiElement;

        if(ptrIstwiElement != NULL)
        {
            /* ISTWI mux is available */
            gpioPinPos = (HALI_GPIO_PIN)ptrIstwiElement->GPIOPinPos;
            channel = ptrIstwiElement->Channel;
        }
        else
        {
            /* ISTWI mux is not supported on this platform */
            gpioPinPos = HALI_GPIO_NONE;
            channel = (HALI_ISTWI_CHANNEL)ptrSidebandSignalElement->MuxChannel;
        }

        if( ResetLevel == BPLANE_ISTWI_MUX_AND_ON_CHIP_I2C_CORE_RESET )
        {
            /* escalate to resetting MUX (if supported) */
            if (gpioPinPos != HALI_GPIO_NONE)
            {
                haliGpioSetDataOut(gpioPinPos, HALI_GPIO_CLEAR);
                haliDelayUSec(1);
                haliGpioSetDataOut(gpioPinPos, HALI_GPIO_SET);
                haliDelayUSec(1);
            }
            else
            {
                /* ISTWI mux is not available on this platform */
                retryIstwiOp = BPLANE_RECOVERY_ERROR_NO_ISTWI_MUX;
            }
        }

        /* reset Atlas I2C core */
        bplaneResetIstwiChannel( channel );
    }

    return(retryIstwiOp);
}

/******************************************************************************
 *
 * @Name:         bplaneDelayTimerControl
 *
 * @Description:  This routine try to either activate or deactivate timer depends on the input parameter.
 *                Timer shall be activated only if none of the other connectors are not involved with
 *                timers. Timer shall be deactivated only if timer is not in use for all connectors
 *
 *
 * @param:        State : specify whether the timer to be activated or deactivated
 *
 * @note          @ start of 2w reset flow ,State is set to BPLANE_DELAY_TIMER_STATE_ACTIVE. Since FW is
 *                about start toggling GPIO, current connector's state is BPLANE_NO_RESET_OR_RESET_DONE_STATE.
 *                If other connector's state also same, it means timer is not active with any connectors.
 *                It is okay to activate the timer.
 *                if the state of the any connector's is not BPLANE_NO_RESET_OR_RESET_DONE_STATE,
 *                it means timer is already active/in use.
 *                @end of 2w reset flow, State is set to BPLANE_DELAY_TIMER_STATE_DEACTIVE. This api is called
 *                from BP deferred task func which is scheduled at the expiry of 3ms. The current connector's state is
 *                BPLANE_RESET_DONE_SWITCH_I2C_RESET_START and if other connector's state is not
 *                BPLANE_RESET_STARTED_TIMER_ACTIVE_STATE, it means timer is not really involved
 *                with any connectors. it can be deactivated.
 *
 *                "tx_timer_active" API shall return error "timer was active" if the same timer is being
 *                activated more than once. "tx_timer_deactive" API shall have no effect if the same timer
 *                is being deactivated more than once.
 *
 *****************************************************************************/
void bplaneDelayTimerControl(BPLANE_DELAY_TIMER_STATE State)
{
    PTR_BPLANE_CONNECTOR    ptrConnector;
    PTR_GEN_LIST_NODE       ptrConnectorNode;
    PTR_BPLANE_INFO         ptrBplane;
    BOOL                    timerActiveStatus = FALSE;

    ptrBplane = &gBplane;
    ptrConnectorNode = haliGenListGetNext (&ptrBplane->ConnectorsList);
    while(!haliGenListIsAfterLastNode (&ptrBplane->ConnectorsList, ptrConnectorNode))
    {
        /* scan thru all connectors to check if any connectors are involved with timer*/
        ptrConnector = haliGenListGetEntry (ptrConnectorNode, BPLANE_CONNECTOR, ListNode);
        if( State == BPLANE_DELAY_TIMER_STATE_ACTIVE )
        {
            /* Request to activate timer. so first check if timer is already active for any connector */
            if( ptrConnector->BplaneResetCurrState != BPLANE_NO_RESET_OR_RESET_DONE_STATE )
            {
                /* State is not BPLANE_NO_RESET_OR_RESET_DONE_STATE, then timer is already active. no need to activate it again */
                timerActiveStatus = TRUE;
                break;
            }
        }
        else
        {
            /* Request to deactivate timer. so first check if timer is in use for any connector */
            if( ptrConnector->BplaneResetCurrState == BPLANE_RESET_STARTED_TIMER_ACTIVE_STATE )
            {
                /* if any of the connector's state is BPLANE_RESET_STARTED_TIMER_ACTIVE_STATE,
                 * then timer is already in use and can not be deactivated. FW need to make sure timer
                 * is not in use for all connectors before deactive it.
                 */
                timerActiveStatus = TRUE;
                break;
            }
        }
        ptrConnectorNode = haliGenListGetNext (ptrConnectorNode);
    }
    if(timerActiveStatus == FALSE)
    {
        /* Only if timer is not active/ in use, perform timer ON or OFF */
        if (State == BPLANE_DELAY_TIMER_STATE_ACTIVE)
        {
            haliOsTimerActivate(ptrBplane->ToggleGpioTimerHdl);
        }
        else
        {
            haliOsTimerDeActivate(ptrBplane->ToggleGpioTimerHdl);
        }
    }
}

/******************************************************************************
 *
 * @Name:        bplaneGpioToggleTaskFunc
 *
 * @Description: This function calls the backplane specific function to
 *               make sure 2W  GPIO toggle is done and free the corresponding timer
 *               handles and restart the original the command using the passed context
 *
 * @param BoolTerminate - Flag to indicate final time task will be allowed to
 *                        execute & should cleanup if TRUE
 * @param PtrContext -    Pointer to PTR_BPLANE_TOGGLE_GPIO_TASK parameters structure
 *                        PtrContext will be freed when task terminates.
 *
 * @return The number of milliseconds before task should execute again or
 *         #BPLANE_DEFER_TASK_TERMINATE if no longer needs to be called again
 *
 * @note This function is expected to be called as a deferred task
 * @note The passed in PtrContext will be freed when task terminates
 * @note Function has multiple returns
 *
 *****************************************************************************/
U32 bplaneGpioToggleTaskFunc(BOOL BoolTerminate, void *PtrContext)
{
    BPLANE_RECOVERY_STATUS         status;
    PTR_BPLANE_TOGGLE_GPIO_TASK    ptrGpioToggleContext = (PTR_BPLANE_TOGGLE_GPIO_TASK)PtrContext;

    if( ptrGpioToggleContext->PtrConnector->BplaneResetCurrState != BPLANE_RESET_DONE_SWITCH_I2C_RESET_START )
    {
        /* 2w reset is not done so defer this call with another 1 ms */
        return BPLANE_DEFER_TASK_DELAY_1MS;
    }

    /* try to deactivate timer if timer is not in use for all connectors*/
    bplaneDelayTimerControl(BPLANE_DELAY_TIMER_STATE_DEACTIVE);

    /* about to reset i2c mux and internal i2c core. so make sure no other transactions are running currently */
    if( haliOsMutexGet( gBplane.IstwiThreadLevelMutex,
                        HALI_OS_WAIT_FOREVER ) != HALI_OS_SUCCESS )
    {
        haliFree(PtrContext);
        return BPLANE_DEFER_TASK_TERMINATE;
    }

    /* perform i2c mux and internal core reset before FW retrying the original command.
     * ResetLevel is passed as 1 in this API directly because If ResetLevel == 1,
     * then this API will do i2c mux reset and internal i2c core reset too.
     */
    status = bplaneRecoverIstwiError(
                ptrGpioToggleContext->PtrConnector,
                BPLANE_SIDEBAND_SIGNAL_CONTROLLER_COMMN_UBM,
                BPLANE_ISTWI_MUX_AND_ON_CHIP_I2C_CORE_RESET
                );

    if(status == BPLANE_RECOVERY_SUCCESS)
    {
        /* i2c Mux is available and i2c mux reset performed */
        bplaneResetActiveMuxChannel();
    }
    haliOsMutexPut( gBplane.IstwiThreadLevelMutex );

    /* 2w reset toggling, i2c mux reset and internal I2c core reset is done.*/
    ptrGpioToggleContext->PtrConnector->BplaneResetCurrState = BPLANE_NO_RESET_OR_RESET_DONE_STATE;

    /* 2w reset, i2c mux reset and internal i2c core reset is done. Start retrying the orignal command */
    if( ptrGpioToggleContext->Context == BPLANE_HOST_LED_CONTROL_CONTEXT )
    {
        PTR_BPLANE_TASK_LED ptrParams = haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(BPLANE_TASK_LED) );
        if( ptrParams == NULL)
        {
            haliFree(PtrContext);
            return BPLANE_DEFER_TASK_TERMINATE;
        }
        memcpy(ptrParams, ptrGpioToggleContext->PtrLedTaskContext,sizeof(BPLANE_TASK_LED));
        bplaneTaskSetLedState(FALSE, ptrParams);
    }
    else if( ptrGpioToggleContext->Context == BPLANE_DRIVE_STATE_CHANGE_CONTEXT )
    {
        bplaneDriveStatusChangeHandler();
    }

    haliFree(PtrContext);

    return BPLANE_DEFER_TASK_TERMINATE;
}


/******************************************************************************
 *
 * @Name:         bplaneIstwiRead
 *
 * @Description:  This routine reads required number of bytes into a given
 *                buffer from ISTWI slave, present in the backplane.
 *                It makes use of underlying HALI module for  ISTWI transaction
 *
 * @param  PtrConnector  : Connector through which communication shall happen
 * @param  IstwiAddress  : 7 bit ISTWI address
 * @param  PtrBuffer     : Buffer to which data shall be read into
 * @param  NumBytes      : Number of data bytes to be read
 * @param  BplaneType    : Backplane Type (UBM vs OEM-specific)
 *
 * @retval #BPLANE_STATUS_SUCCESS : Successfully read required number of bytes
 * @retval #BPLANE_STATUS_FAILED  : Failed to read data from ISTWI slave
 * @retval #BPLANE_STATUS_SLAVE_NOT_RESPONDING : ISTWI slave on backplane
 *                                               is not responding
 * @retval #BPLANE_STATUS_IN_USE  : unable to take bplane level mutex to
 *                                  access I2C Mux
 * @retval #BPLANE_STATUS_NEED_RESET: Backplane ISTWI need 2w reset
 *                                    for the recovery
 * @note:  Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS
bplaneIstwiRead(
    PTR_BPLANE_CONNECTOR PtrConnector,
    U8                   IstwiAddress,
    PU8                  PtrBuffer,
    U32                  NumBytes,
    BPLANE_TYPE          BplaneType
    )
{
    U32                            counter = 0;
    U32                            haliIstwiHwTimeout;
    BPLANE_STATUS                  readStatus;
    HALI_ISTWI_ADDRESS             haliIstwiAddress;
    HALI_ISTWI_STATUS              haliIstwiStatus;
    HALI_ISTWI_CHANNEL             haliIstwiChannel;
    U8                             commSidebandType;
    U8                             channelResetCount = 0;
    BPLANE_RECOVERY_STATUS         recStatus = BPLANE_RECOVERY_FAILED;

    commSidebandType = (BplaneType == BPLANE_TYPE_UBM) ?
                           BPLANE_SIDEBAND_SIGNAL_CONTROLLER_COMMN_UBM :
                           BPLANE_SIDEBAND_SIGNAL_CONTROLLER_COMMN_OEM;

    if (haliOsMutexGet( gBplane.IstwiThreadLevelMutex,
                        HALI_OS_WAIT_FOREVER ) != HALI_OS_SUCCESS)
    {
        return BPLANE_STATUS_IN_USE;
    }

    /* Call platform dependent function to prepare Atlas for communication */
    readStatus = bplanePreparePlatformForCommunication(
                     PtrConnector,
                     commSidebandType);

    if ( readStatus != BPLANE_STATUS_SUCCESS )
    {
        /* If the channel selection is not successful, reset global ActiveMuxChannel value
         * so that the next ISTWI transaction tries to select the channel in the ISTWI Mux before
         * sending the backplane specific command to the backplane controller.
         */
        bplaneResetActiveMuxChannel();
        haliOsMutexPut( gBplane.IstwiThreadLevelMutex );
        return readStatus;
    }

    /* Get Atlas channel to communicate with the backplane */
    haliIstwiChannel = bplaneGetIstwiChannelForCommunication(
                           PtrConnector,
                           commSidebandType);

    /* Get default hardware time out for the channel */
    haliIstwiHwTimeout = haliIstwiDefaultHwTimeout( haliIstwiChannel );

    /* Prepare HALI data structure for read transaction */
    haliIstwiAddress.Addr1.Bits.Address   = IstwiAddress;
    haliIstwiAddress.Addr1.Bits.Direction = BPLANE_ISTWI_READ_OPERATION;
    haliIstwiAddress.Addr2.Byte           = 0U;

    DebugPrintf((
        "iicr 0x%X %d %d\n",
        haliIstwiAddress.Addr1.Byte,
        haliIstwiChannel,
        NumBytes));
    do
    {
        /* Initiate read transaction with the backplane */
        haliIstwiStatus = haliIstwiRead (
                              haliIstwiChannel,
                              haliIstwiAddress,
                              PtrBuffer,
                              NumBytes,
                              HALI_OS_WAIT_FOREVER,
                              haliIstwiHwTimeout);

        recStatus = BPLANE_RECOVERY_FAILED;

        if( (haliIstwiStatus == HALI_ISTWI_ERROR_HRDWR_COMM_FAILED) ||
            (haliIstwiStatus == HALI_ISTWI_ERROR_LOST_ARB) )
        {
            recStatus = bplaneRecoverIstwiError(
                            PtrConnector,
                            commSidebandType,
                            (BPLANE_RESET_LEVEL)channelResetCount++);
            WarningPrintf((
                "WARN: PSL-%02d: Unable to access device at %02Xh. Recovery attempt %d by resetting I2c channel %d\r\n",
                PtrConnector->StartLane,
                haliIstwiAddress.Addr1.Byte,
                channelResetCount,
                haliIstwiChannel
                ));
            /* WARN: PSL-%02d: Unable to access device at %02Xh. Recovery attempt %d by resetting I2c channel %d */
            BPL_TRACE4_MACRO(
                HALI_TRACE_SEVERITY_WARNING,
                BPL_TRACE_STR_RESET_ISTWI_CHANNEL,
                BPL_TRACE_MASK_GENERAL,
                PtrConnector->StartLane,
                haliIstwiAddress.Addr1.Byte,
                channelResetCount,
                haliIstwiChannel
                );

            if( (recStatus == BPLANE_RECOVERY_SUCCESS) &&
                (channelResetCount > BPLANE_ISTWI_MUX_AND_ON_CHIP_I2C_CORE_RESET) )
            {
                /* i2c mux recovery performed  and let's reset i2c mux channel and set the current i2c mux channel*/
                bplaneResetActiveMuxChannel();
                readStatus = bplanePreparePlatformForCommunication(
                                 PtrConnector,
                                 commSidebandType);

                if( readStatus != BPLANE_STATUS_SUCCESS )
                {
                    bplaneResetActiveMuxChannel();
                }
            }
        }

    }while( haliIstwiStatus != HALI_ISTWI_STATUS_SUCCESS && (recStatus == BPLANE_RECOVERY_SUCCESS) );

    haliOsMutexPut( gBplane.IstwiThreadLevelMutex );

    /* Prepare appropriate status for the caller */
    if(haliIstwiStatus == HALI_ISTWI_STATUS_SUCCESS)
    {
        readStatus = BPLANE_STATUS_SUCCESS;

        DebugPrintf(("Data Read: "));
        for (counter = 0; counter < NumBytes; ++counter)
        {
            DebugPrintf_Cont(("0x%02X ", PtrBuffer[counter]));
        }
        DebugPrintf_Cont(("\n\n"));
    }
    else if(haliIstwiStatus == HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE)
    {
        readStatus = BPLANE_STATUS_SLAVE_NOT_RESPONDING;
    }
    else if( (haliIstwiStatus == HALI_ISTWI_ERROR_LOST_ARB) ||
             (haliIstwiStatus == HALI_ISTWI_ERROR_HRDWR_COMM_FAILED) )
    {
        readStatus = BPLANE_STATUS_NEED_RESET;
    }
    else
    {
        readStatus = BPLANE_STATUS_FAILED;
    }

    return readStatus;
}

/******************************************************************************
 *
 * @Name:         bplaneIstwiWrite
 *
 * @Description:  This routine writes required number of bytes from a given
 *                buffer to ISTWI slave, present in the backplane.
 *                It makes use of underlying HALI module for ISTWI transaction
 *
 * @param  PtrConnector    : Connector through which communication shall happen
 * @param  IstwiAddress    : 7 bit ISTWI address
 * @param  PtrBuffer       : Buffer from which data shall be write
 * @param  NumBytes        : Number of data bytes to be write
 * @param  ChecksumEnabled : Flag to indicate whether checksum has to be
 *                           calculated before initiating write transaction
 * @param  BplaneType      : Backplane Type (UBM vs OEM-specific)
 *
 * @retval #BPLANE_STATUS_SUCCESS : Successfully read required number of bytes
 * @retval #BPLANE_STATUS_FAILED  : Failed to read data from ISTWI slave
 * @retval #BPLANE_STATUS_SLAVE_NOT_RESPONDING : BP slave is not responding
 * @retval #BPLANE_STATUS_IN_USE  : unable to take bplane level mutex to
 *                                  access I2C Mux
 * @retval #BPLANE_STATUS_NEED_RESET: Backplane ISTWI need 2w reset
 *                                    for the recovery
 * @note:  o Function has multiple returns.
 *
 *         o If checksum is enabled, buffer shall be able to hold checksum
 *           value. Caller of this routine has to take care of buffer overrun.
 *
 *         o At this point, only UBM protocol supports checksum verification.
 *           Hence checksum is being calculated for ISTWI address and the
 *           data present in the buffer.
 *****************************************************************************/
BPLANE_STATUS
bplaneIstwiWrite(
    PTR_BPLANE_CONNECTOR PtrConnector,
    U8                   IstwiAddress,
    PU8                  PtrBuffer,
    U32                  NumBytes,
    BOOL                 ChecksumEnabled,
    BPLANE_TYPE          BplaneType
    )
{
    U32                            counter = 0;
    PU8                            ptrTempBuffer;
    U32                            haliIstwiHwTimeout;
    BPLANE_STATUS                  writeStatus;
    HALI_ISTWI_ADDRESS             haliIstwiAddress;
    HALI_ISTWI_STATUS              haliIstwiStatus;
    HALI_ISTWI_CHANNEL             haliIstwiChannel;
    PTR_BPLANE_FUNCTIONS           ptrBplaneFunctions;
    U8                             commSidebandType;
    U8                             channelResetCount = 0;
    BPLANE_RECOVERY_STATUS         recStatus = BPLANE_RECOVERY_FAILED;

    ptrBplaneFunctions    = &PtrConnector->BplaneMonitorFunctions;

    /* Choose the appropriate configuration for side-band communication
     * based on the backplane type
     */
    commSidebandType = (BplaneType == BPLANE_TYPE_UBM) ?
                           BPLANE_SIDEBAND_SIGNAL_CONTROLLER_COMMN_UBM :
                           BPLANE_SIDEBAND_SIGNAL_CONTROLLER_COMMN_OEM;

    if (haliOsMutexGet( gBplane.IstwiThreadLevelMutex,
                        HALI_OS_WAIT_FOREVER ) != HALI_OS_SUCCESS)
    {
        return BPLANE_STATUS_IN_USE;
    }

    /* Call platform dependent function to prepare Atlas for communication */
    writeStatus = bplanePreparePlatformForCommunication(
                      PtrConnector,
                      commSidebandType
                      );

    if ( writeStatus != BPLANE_STATUS_SUCCESS )
    {
        /* If the channel selection is not successful, reset global ActiveMuxChannel value
         * so that the next ISTWI transaction tries to select the channel in the ISTWI Mux before
         * sending the backplane specific command to the backplane controller.
         */
        bplaneResetActiveMuxChannel();
        haliOsMutexPut( gBplane.IstwiThreadLevelMutex );
        return writeStatus;
    }

    /* Get Atlas channel to communicate with the backplane */
    haliIstwiChannel =
        bplaneGetIstwiChannelForCommunication(
            PtrConnector,
            commSidebandType
            );

    /* Calculate checksum if it is enabled */
    if ( ChecksumEnabled )
    {
        ptrTempBuffer = haliMalloc( HALI_MEMORY_ID_IMEM, NumBytes + 1 );

        /* Caller shall already registered for checksum calculation function */
        if ((ptrTempBuffer                                  == NULL) ||
            (ptrBplaneFunctions->PtrBplaneCalculateChecksum == NULL)
           )
        {
            haliOsMutexPut( gBplane.IstwiThreadLevelMutex );
            return BPLANE_STATUS_FAILED;
        }

        /* Prepare data for checksum calculation, 8 Bit ISTWI address */
        ptrTempBuffer[0] = IstwiAddress << 1;

        haliMemcpy (&ptrTempBuffer[1], PtrBuffer, NumBytes);

        /* Invoke registered checksum calculation function */
        PtrBuffer[NumBytes] =
            ptrBplaneFunctions->PtrBplaneCalculateChecksum(
                ptrTempBuffer,
                NumBytes + 1,
                UBM_CHECKSUM_SEED_CTLR
                );

        /* Indicate checksum is added to the buffer */
        ++NumBytes;

        haliFree( ptrTempBuffer );
    }

    /* Get default hardware time out for the channel */
    haliIstwiHwTimeout = haliIstwiDefaultHwTimeout(
                             haliIstwiChannel
                             );

    /* Prepare HALI data structure for write transaction */
    haliIstwiAddress.Addr1.Bits.Address   = IstwiAddress;
    haliIstwiAddress.Addr1.Bits.Direction = BPLANE_ISTWI_WRITE_OPERATION;
    haliIstwiAddress.Addr2.Byte           = 0U;

    DebugPrintf(("iicw 0x%X %d ",
        haliIstwiAddress.Addr1.Byte,
        haliIstwiChannel));
    for( counter = 0; counter < NumBytes; ++counter )
    {
        DebugPrintf_Cont(("0x%02X ", PtrBuffer[counter]));
    }
    DebugPrintf_Cont(("\n\n"));
    do
    {
        /* Initiate write transaction with the backplane */
        haliIstwiStatus = haliIstwiWrite(
                              haliIstwiChannel,
                              haliIstwiAddress,
                              PtrBuffer,
                              NumBytes,
                              HALI_OS_WAIT_FOREVER,
                              haliIstwiHwTimeout
                              );
        recStatus = BPLANE_RECOVERY_FAILED;

        if( (haliIstwiStatus == HALI_ISTWI_ERROR_HRDWR_COMM_FAILED) ||
            (haliIstwiStatus == HALI_ISTWI_ERROR_LOST_ARB) )
        {
            recStatus = bplaneRecoverIstwiError(
                            PtrConnector,
                            commSidebandType,
                            (BPLANE_RESET_LEVEL)channelResetCount++);
            WarningPrintf((
                "WARN: PSL-%02d: Unable to access device at %02Xh. Recovery attempt %d by resetting I2c channel %d\r\n",
                PtrConnector->StartLane,
                haliIstwiAddress.Addr1.Byte,
                channelResetCount,
                haliIstwiChannel
                ));
            /* WARN: PSL-%02d: Unable to access device at %02Xh. Recovery attempt %d by resetting I2c channel %d */
            BPL_TRACE4_MACRO(
                HALI_TRACE_SEVERITY_WARNING,
                BPL_TRACE_STR_RESET_ISTWI_CHANNEL,
                BPL_TRACE_MASK_GENERAL,
                PtrConnector->StartLane,
                haliIstwiAddress.Addr1.Byte,
                channelResetCount,
                haliIstwiChannel
                );

            if( (recStatus == BPLANE_RECOVERY_SUCCESS) &&
                (channelResetCount > BPLANE_ISTWI_MUX_AND_ON_CHIP_I2C_CORE_RESET) )
            {
                /* i2c mux recovery performed  and let's reset i2c mux channel and set the current i2c mux channel*/
                bplaneResetActiveMuxChannel();
                writeStatus = bplanePreparePlatformForCommunication(
                                  PtrConnector,
                                  commSidebandType);

                if( writeStatus != BPLANE_STATUS_SUCCESS )
                {
                    bplaneResetActiveMuxChannel();
                }
            }
        }

    }while( haliIstwiStatus != HALI_ISTWI_STATUS_SUCCESS && (recStatus == BPLANE_RECOVERY_SUCCESS) );

    haliOsMutexPut( gBplane.IstwiThreadLevelMutex );

    /* Prepare appropriate status for the caller */
    if ( haliIstwiStatus == HALI_ISTWI_STATUS_SUCCESS )
    {
        writeStatus = BPLANE_STATUS_SUCCESS;
    }
    else if ( haliIstwiStatus == HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE )
    {
        writeStatus = BPLANE_STATUS_SLAVE_NOT_RESPONDING;
    }
    else if( (haliIstwiStatus == HALI_ISTWI_ERROR_LOST_ARB) ||
             (haliIstwiStatus == HALI_ISTWI_ERROR_HRDWR_COMM_FAILED) )
    {
        writeStatus = BPLANE_STATUS_NEED_RESET;
    }
    else
    {
        writeStatus = BPLANE_STATUS_FAILED;
    }

    return writeStatus;
}

/******************************************************************************
 *
 * @Name:         bplaneIstwiWriteReadSequence
 *
 * @Description:  This routine initiates write and read transaction with
 *                ISTWI slave present in the backplane.
 *                It makes use of underlying HALI module for ISTWI transaction
 *
 * @param  PtrConnector    : Connector through which communication shall happen
 * @param  IstwiAddress    : 7 bit ISTWI address
 * @param  PtrWriteBuffer  : Buffer from which data shall be write
 * @param  WriteByteCount  : Number of data bytes to be write
 * @param  PtrReadBuffer   : Buffer to which data shall be read
 * @param  ReadByteCount   : Number of data bytes to be read
 * @param  ChecksumEnabled : Flag to indicate whether checksum has to
 *         be calculated before initiating write transaction
 * @param  BplaneType      : Backplane Type (UBM vs OEM-specific)
 *
 * @retval #BPLANE_STATUS_SUCCESS : Successfully read required number of bytes
 * @retval #BPLANE_STATUS_FAILED  : Failed to read data from ISTWI slave
 * @retval #BPLANE_STATUS_SLAVE_NOT_RESPONDING : ISTWI slave on backplane
 *                                                     is not responding
 * @retval #BPLANE_STATUS_IN_USE  : unable to take bplane level mutex to
 *                                  access I2C Mux
 * @retval #BPLANE_STATUS_NEED_RESET: Backplane ISTWI need 2w reset
 *                                    for the recovery
 * @note:  o Function has multiple returns.
 *
 *         o If checksum is enabled, buffer shall be able to hold checksum
 *           value. Caller of this routine has to take care of buffer overrun.
 *
 *         o At this point, only UBM protocol supports checksum verification.
 *           Hence checksum is being calculated for ISTWI address and the
 *           data present in the buffer.
 *****************************************************************************/
BPLANE_STATUS
bplaneIstwiWriteReadSequence(
    PTR_BPLANE_CONNECTOR PtrConnector,
    U8                   IstwiAddress,
    PU8                  PtrWriteBuffer,
    U32                  WriteByteCount,
    PU8                  PtrReadBuffer,
    U32                  ReadByteCount,
    BOOL                 ChecksumEnabled,
    BPLANE_TYPE          BplaneType
    )
{
    U32                            counter = 0;
    PU8                            ptrTempBuffer;
    U32                            haliIstwiHwTimeout;
    BPLANE_STATUS                  status;
    HALI_ISTWI_ADDRESS             haliIstwiAddress;
    HALI_ISTWI_STATUS              haliIstwiStatus;
    HALI_ISTWI_CHANNEL             haliIstwiChannel;
    PTR_BPLANE_FUNCTIONS           ptrBplaneFunctions;
    U8                             commSidebandType;
    U8                             channelResetCount = 0;
    BPLANE_RECOVERY_STATUS         recStatus = BPLANE_RECOVERY_FAILED;

    ptrBplaneFunctions    = &PtrConnector->BplaneMonitorFunctions;

    commSidebandType = (BplaneType == BPLANE_TYPE_UBM) ?
                           BPLANE_SIDEBAND_SIGNAL_CONTROLLER_COMMN_UBM :
                           BPLANE_SIDEBAND_SIGNAL_CONTROLLER_COMMN_OEM;

    if (haliOsMutexGet( gBplane.IstwiThreadLevelMutex,
                        HALI_OS_WAIT_FOREVER ) != HALI_OS_SUCCESS)
    {
        return BPLANE_STATUS_IN_USE;
    }

    /* Call platform dependent function to prepare Atlas for communication */
    status = bplanePreparePlatformForCommunication(
                 PtrConnector,
                 commSidebandType
                 );

    if ( status != BPLANE_STATUS_SUCCESS )
    {
        /* If the channel selection is not successful, reset global ActiveMuxChannel value
         * so that the next ISTWI transaction tries to select the channel in the ISTWI Mux before
         * sending the backplane specific command to the backplane controller.
         */
        bplaneResetActiveMuxChannel();
        haliOsMutexPut( gBplane.IstwiThreadLevelMutex );
        return status;
    }

    /* Get Atlas channel to communicate with the backplane */
    haliIstwiChannel =
        bplaneGetIstwiChannelForCommunication(
            PtrConnector,
            commSidebandType
            );

    /* Get default hardware time out for the channel */
    haliIstwiHwTimeout = haliIstwiDefaultHwTimeout( haliIstwiChannel );

    /* Prepare 8 bit slave address */
    IstwiAddress <<= 1;

    /* Calculate checksum if it is enabled */
    if ( ChecksumEnabled )
    {
        ptrTempBuffer = haliMalloc( HALI_MEMORY_ID_IMEM, WriteByteCount + 1 );

        /* Caller shall already registered for checksum calculation function */
        if ( (ptrTempBuffer                                  == NULL) ||
             (ptrBplaneFunctions->PtrBplaneCalculateChecksum == NULL)
           )
        {
            haliOsMutexPut( gBplane.IstwiThreadLevelMutex );
            return BPLANE_STATUS_FAILED;
        }

        /* Prepare data for checksum calculation, 8 Bit ISTWI address */
        ptrTempBuffer[0] = IstwiAddress;

        haliMemcpy( &ptrTempBuffer[1], PtrWriteBuffer, WriteByteCount );

        /* Invoke registered checksum calculation function */
        PtrWriteBuffer[WriteByteCount] =
            ptrBplaneFunctions->PtrBplaneCalculateChecksum(
                ptrTempBuffer, WriteByteCount + 1, UBM_CHECKSUM_SEED_CTLR);

        /* Indicate checksum is added to the buffer */
        ++WriteByteCount;

        haliFree( ptrTempBuffer );
    }

    /* Prepare HALI data structure for write read transaction */
    haliIstwiAddress.Addr1.Byte = IstwiAddress;
    haliIstwiAddress.Addr2.Byte = 0U;

    DebugPrintf(("iicwr 0x%X %d %d ",
        haliIstwiAddress.Addr1.Byte,
        haliIstwiChannel,
        ReadByteCount));
    for ( counter = 0; counter < WriteByteCount; ++counter )
    {
        DebugPrintf_Cont(("0x%02X ", PtrWriteBuffer[counter]));
    }
    DebugPrintf_Cont(("\n"));
    do
    {
        /* Initiate write read transaction with the backplane */
        haliIstwiStatus = haliIstwiWriteReadSequence(
                              haliIstwiChannel,
                              haliIstwiAddress,
                              PtrWriteBuffer,
                              WriteByteCount,
                              PtrReadBuffer,
                              ReadByteCount,
                              HALI_OS_WAIT_FOREVER,
                              haliIstwiHwTimeout);
       recStatus = BPLANE_RECOVERY_FAILED;

        if( (haliIstwiStatus == HALI_ISTWI_ERROR_HRDWR_COMM_FAILED) ||
            (haliIstwiStatus == HALI_ISTWI_ERROR_LOST_ARB) )
        {
            recStatus = bplaneRecoverIstwiError(
                            PtrConnector,
                            commSidebandType,
                            (BPLANE_RESET_LEVEL)channelResetCount++);
            WarningPrintf((
                "WARN: PSL-%02d: Unable to access device at %02Xh. Recovery attempt %d by resetting I2c channel %d\r\n",
                PtrConnector->StartLane,
                haliIstwiAddress.Addr1.Byte,
                channelResetCount,
                haliIstwiChannel
                ));
            /* WARN: PSL-%02d: Unable to access device at %02Xh. Recovery attempt %d by resetting I2c channel %d */
            BPL_TRACE4_MACRO(
                HALI_TRACE_SEVERITY_WARNING,
                BPL_TRACE_STR_RESET_ISTWI_CHANNEL,
                BPL_TRACE_MASK_GENERAL,
                PtrConnector->StartLane,
                haliIstwiAddress.Addr1.Byte,
                channelResetCount,
                haliIstwiChannel
                );

            if( (recStatus == BPLANE_RECOVERY_SUCCESS) &&
                (channelResetCount > BPLANE_ISTWI_MUX_AND_ON_CHIP_I2C_CORE_RESET) )
            {
                /* recovery performed  and let's reset i2c mux channel and set the current i2c mux channel*/
                bplaneResetActiveMuxChannel();
                status = bplanePreparePlatformForCommunication(
                             PtrConnector,
                             commSidebandType);

                if( status != BPLANE_STATUS_SUCCESS )
                {
                    bplaneResetActiveMuxChannel();
                }
            }
        }

    }while( haliIstwiStatus != HALI_ISTWI_STATUS_SUCCESS && (recStatus == BPLANE_RECOVERY_SUCCESS) );


    haliOsMutexPut( gBplane.IstwiThreadLevelMutex );

    /* Prepare appropriate status for the caller */
    if ( haliIstwiStatus == HALI_ISTWI_STATUS_SUCCESS )
    {
        status = BPLANE_STATUS_SUCCESS;

        DebugPrintf(("Data Read: "));
        for ( counter = 0; counter < ReadByteCount; ++counter )
        {
            DebugPrintf_Cont(("0x%02X ", PtrReadBuffer[counter]));
        }
        DebugPrintf_Cont(("\n\n"));
    }
    else if ( haliIstwiStatus == HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE )
    {
        status = BPLANE_STATUS_SLAVE_NOT_RESPONDING;
    }
    else if( (haliIstwiStatus == HALI_ISTWI_ERROR_LOST_ARB) ||
             (haliIstwiStatus == HALI_ISTWI_ERROR_HRDWR_COMM_FAILED) )
    {
        status = BPLANE_STATUS_NEED_RESET;
    }
    else
    {
        status = BPLANE_STATUS_FAILED;
    }

    return status;
}

/******************************************************************************
 *
 * @Name:         bplaneGetIstwiChannelForCommunication
 *
 * @Description:  This routine returns Atlas ISTWI channel to be used to
 *                communicate with the backplane
 *
 * @param         PtrConnector          : Connector through which communication
 *                                        shall happen
 * @param         PtrPlatformComponents : Components on the platform responsible
 *                                        for the communication
 * @param         CommSidebandType      : Sideband type describing the specific
 *                platform component to be used for the communication
 *
 * @retval:       HALI_ISTWI_CHANNEL :    Valid ISTWI Channel
 *
 * @note:         On failure case this routine returns the HALI_ISTWI_CHANNEL_0
 *                as the default channel
 *
 *****************************************************************************/
HALI_ISTWI_CHANNEL
bplaneGetIstwiChannelForCommunication(
    PTR_BPLANE_CONNECTOR            PtrConnector,
    U8                              CommSidebandType
    )
{
    HALI_ISTWI_CHANNEL                 istwiChannel;
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT ptrSidebandSignalElement;

    /* Starts of with default channel */
    istwiChannel = HALI_ISTWI_CHANNEL_0;

    /* Get the valid side band signal element structure for communication with the controller */
    ptrSidebandSignalElement =
        bplaneGetSidebandElementByType(
            &PtrConnector->SideBandSignalsList,
            CommSidebandType
            );

    /* Extract valid ISTWI channel */
    if ( ptrSidebandSignalElement != NULL )
    {
        if ( ptrSidebandSignalElement->PtrIstwiElement != NULL )
        {
            istwiChannel = ptrSidebandSignalElement->PtrIstwiElement->Channel;
        }
        else
        {
            /* No I2C mux component on the platform. Use MuxChannel as Atlas ISTWI Channel
             * to communicate directly with the controller on the backplane */
            haliAssert(ptrSidebandSignalElement->MuxChannel < HALI_ISTWI_CHANNEL_MAX,
                       FAULT_HAL_INVALID_PARAMETER);
            istwiChannel = (HALI_ISTWI_CHANNEL)ptrSidebandSignalElement->MuxChannel;
        }
    }

    return istwiChannel;
}

/******************************************************************************
 *
 * @Name:           bplaneGetConnectorPrsntGpioPin
 *
 * @Description:    Retrieves the GPIO pin position for the PRSNT_N signal
 *                  associated for this connectorstarting lane
 *
 * @param           ptrConnector: Downstream connector
 *
 * @return          HALI_GPIO_PIN : GPIO pin corresponding to the Connector
 *
 * @note            Function has multiplne returns
 *
 *****************************************************************************/
HALI_GPIO_PIN bplaneGetConnectorPrsntGpioPin(
                PTR_BPLANE_CONNECTOR ptrConnector )
{
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT ptrSidebandSignalElement;

    ptrSidebandSignalElement = bplaneGetSidebandElementByType(
                                    &ptrConnector->SideBandSignalsList,
                                    BPLANE_SIDE_BAND_SIGNAL_PRSNT );
    /* All connectors must have a PRSNT_N signal mapped for hot-plug operations */
    haliAssert(ptrSidebandSignalElement != NULL, FAULT_CODE_BUG);

    return (HALI_GPIO_PIN)ptrSidebandSignalElement->GPIOPinPos;
}

/******************************************************************************
 *
 * @Name:         bplaneGetSidebandElementByType
 *
 * @Description:  This routine searches through list of side band elements and
 *                returns the element corresponding to the given type.
 *
 * @param:        PtrElementsList : Side band signal elements list
 *                SignalType      : Type of side band signal element to search for
 *
 * @retval:        NULL                               : No element found
 *                 PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT : Valid element
 *
 * @note:          Function has multiple returns
 *
 *****************************************************************************/
PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT
bplaneGetSidebandElementByType(
    GEN_LIST *PtrElementsList,
    U8        SignalType
    )
{
    PTR_GEN_LIST_NODE                  ptrElementNode;
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT ptrElement;

    /* Loop over entire list */
    ptrElementNode = haliGenListGetNext( PtrElementsList );

    while (haliGenListIsAfterLastNode(
               PtrElementsList,
               ptrElementNode) != TRUE)
    {
        ptrElement =
            haliGenListGetEntry(
                ptrElementNode,
                BPLANE_SIDEBAND_SIGNAL_ELEMENT,
                ListNode);

        /* Check if it is the required element */
        if ( ptrElement->SignalType == SignalType )
        {
            return ptrElement;
        }

        /* Get next element */
        ptrElementNode = haliGenListGetNext( ptrElementNode );
    }

    return NULL;

}

/**
 * @Name:   bplaneResetIstwiChannel()
 *
 * @Description: This function is called to reset and
 *               reinitialize the ISTWI channel specified by the
 *               Channel parameter.
 * @param Channel - The ISTWI channel to be reset and
 *                reinitialized.
 * @retval none
 *
 * @note    Invoked when the low-level ISTWI driver is unable to recover
 *          from failed I2C transactions using 1st level retry mechanisms.
 *
 *****************************************************************************/
void
bplaneResetIstwiChannel(
    HALI_ISTWI_CHANNEL Channel)
{
    /*
     * The I2C core is now in an unknown state, since we did not get an
     * interrupt within the timeout period.  A new I2C operation can not
     * be started until the HW is reset to its initial state.  This will
     * release the SDA and SCL lines if they are driven by the switch
     */

    /* Resetting the ISTWI channel */
    haliResetIstwiHw( Channel );

    /* Reinitializing the ISTWI channel. Reuse the same
     * data rate mode previously set.
     */
    haliIstwiInitChannel( Channel );

    /* Sending a STOP condition */
    haliIstwiSendStop( Channel, HALI_OS_WAIT_FOREVER );
}


/******************************************************************************
 *
 * @Name:         bplanePreparePlatformForCommunication
 *
 * @Description:  This routine prepares platform to communicate with the
 *                backplane. This preparation includes setting up necessary
 *                ISTWI components, if communication is via ISTWI protocol.
 *                Else, this routine shall prepare platform for SGPIO mode
 *                of communication. This routine makes use of HALI module for
 *                ISTWI transaction.
 *
 * @param         PtrConnector : Connector through which communication
 *                shall happen
 *
 * @param         PtrPlatformComponents : Components responsible for the communication
 *
 * @param         CommSidebandType: Sideband type describing the specific
 *                platform component to be used for the communication
 *
 * @retval        #BPLANE_STATUS_SUCCESS : Able to configure the platform components
 * @retval        #BPLANE_STATUS_FAILED  : Failed to configure the components
 *
 * @note:         o Function has multiple returns.
 *
 *                o At this moment only 2-Wire communication is possible
 *                  with the backplane, hence, only preparation regarding ISTWI
 *                  components has been implemented. This routine shall also able
 *                  handle SGPIO components in the future.
 *
 *                o This routine shall be moved to platform dependent file
 *****************************************************************************/
BPLANE_STATUS
bplanePreparePlatformForCommunication(
    PTR_BPLANE_CONNECTOR            PtrConnector,
    U8                              CommSidebandType
    )
{
    U8                                 retryCount = 0;
    BPLANE_RECOVERY_STATUS             retryIstwiOp;
    U32                                channelResetCount = 0;

    U8                                 data;
    U8                                 dataSize;
    U32                                haliIstwiHwTimeout;
    BPLANE_STATUS                      preparationStatus;
    HALI_ISTWI_ADDRESS                 haliIstwiAddress;
    HALI_ISTWI_STATUS                  haliIstwiStatus;
    PTR_BPLANE_ISTWI_ELEMENT           ptrIstwiElement;
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT ptrSidebandSignalElement;

    /* Start of with the default state */
    dataSize          = 0;
    preparationStatus = BPLANE_STATUS_FAILED;

    /* Get the valid side band structure used for communication with the Cntrl */
    ptrSidebandSignalElement =
                    bplaneGetSidebandElementByType(
                        &PtrConnector->SideBandSignalsList,
                        CommSidebandType );

    if(ptrSidebandSignalElement == NULL)
    {
        return preparationStatus;
    }

    /* Extract ISTWI component for this side band signal */
    ptrIstwiElement = ptrSidebandSignalElement->PtrIstwiElement;

    if(ptrIstwiElement == NULL)
    {
        /* ISTWI mux is not required on this platform to communicate
         * with the backplane component. */
        return BPLANE_STATUS_SUCCESS;
    }
    else if( !BPLANE_IS_VALID_ISTWI_ID(ptrIstwiElement->IstwiId) )
    {
        /* Unknown ISTWI component. At this time only I2C mux is supported
         * for communication with the backplane component */
        haliAssert(
                    BPLANE_EXTRACT_BITS(ptrIstwiElement->IstwiId,
                                        BPLANE_ISTWI_TYPE_START_POS,
                                        BPLANE_ISTWI_TYPE_WIDTH) == BPLANE_ISTWI_MUX, FAULT_CODE_BUG);
        return preparationStatus;
    }
    if( gBplane.ActiveMuxChannel == ptrSidebandSignalElement->MuxChannel )
    {
        return BPLANE_STATUS_SUCCESS;
    }

    /* Get the channel to select on ISTWI Mux */
    data = ptrSidebandSignalElement->MuxChannel;
    gBplane.ActiveMuxChannel = ptrSidebandSignalElement->MuxChannel;
    ++dataSize;

    /* Prepare max wait time for this transaction */
    haliIstwiHwTimeout = haliIstwiDefaultHwTimeout( ptrIstwiElement->Channel );

    /* Prepare ISTWI Mux to communicate with the backplane */
    haliIstwiAddress.Addr1.Bits.Address   = ptrIstwiElement->Address;
    haliIstwiAddress.Addr1.Bits.Direction = BPLANE_ISTWI_WRITE_OPERATION;
    haliIstwiAddress.Addr2.Byte           = 0U;

    /* I2C Mux on the Atlas board is used by all the ports and it is possible
     * that more than one threads are simultaneously trying to access the same.
     * Retry the operaiton for up to 5 times before bailing out.
     */
    do
    {
        retryIstwiOp = BPLANE_RECOVERY_FAILED;

        haliIstwiStatus = haliIstwiWrite(
                              ptrIstwiElement->Channel,
                              haliIstwiAddress,
                              &data,
                              dataSize,
                              HALI_OS_WAIT_FOREVER,
                              haliIstwiHwTimeout
                              );
        if (haliIstwiStatus == HALI_ISTWI_ERROR_LOST_ARB)
        {
            /* I2C core on the channel is in bad state. Try resetting it */
            retryIstwiOp = bplaneRecoverIstwiError(
                               PtrConnector,
                               CommSidebandType,
                               (BPLANE_RESET_LEVEL)channelResetCount++);

            WarningPrintf((
                "WARN: PSL-%02d: Unable to access device at %02Xh. Recovery attempt %d by resetting I2c channel %d\r\n",
                PtrConnector->StartLane,
                haliIstwiAddress.Addr1.Byte,
                channelResetCount,
                ptrIstwiElement->Channel
                ));
            /* WARN: PSL-%02d: Unable to access device at %02Xh. Recovery attempt %d by resetting I2c channel %d */
            BPL_TRACE4_MACRO(
                HALI_TRACE_SEVERITY_WARNING,
                BPL_TRACE_STR_RESET_ISTWI_CHANNEL,
                BPL_TRACE_MASK_GENERAL,
                PtrConnector->StartLane,
                haliIstwiAddress.Addr1.Byte,
                channelResetCount,
                ptrIstwiElement->Channel
                );

        }
        else if (haliIstwiStatus == HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE)
        {
            retryIstwiOp = (++retryCount <= 5) ? BPLANE_RECOVERY_SUCCESS: BPLANE_RECOVERY_FAILED;
        }

    } while( (retryIstwiOp == BPLANE_RECOVERY_SUCCESS) &&
              (haliOsThreadSleep(BPLANE_THREAD_SLEEP_INTERVAL_MS) == HALI_OS_SUCCESS) );

    /* Log an error if ISTWI slave is not responding */
    if( haliIstwiStatus != HALI_ISTWI_STATUS_SUCCESS )
    {
        ErrorPrintf((
            "ERROR: PSL-%02d: Platform MUX initialization failed. status %d\n",
            PtrConnector->StartLane,
            haliIstwiStatus
            ));

        /* ERROR: PSL-%02d: Platform MUX initialization failed. status %d */
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_MUX_INIT_FAILED,
            BPL_TRACE_MASK_GENERAL,
            PtrConnector->StartLane,
            haliIstwiStatus
            );
    }
    else
    {
        preparationStatus = BPLANE_STATUS_SUCCESS;
    }

    return preparationStatus;

}

/******************************************************************************
 *
 * @Name:         bplaneGetMode
 *
 * @Description:  This routine populates the backplane communication mode
 *                (I2C or SGPIO) from the GPIO Expander and returns it
 *                in 'CommunicationMode' field inside the BPLANE_CONNECTOR structure
 *
 * @param:        PtrConnector : Connector through which communication
 *                               shall happen
 *
 * @retval:       BPLANE_STATUS_SUCCESS : Able to read the backplane mode
 *                                        from the GPIO Expander
 * @retval:       BPLANE_STATUS_FAILED:   Unable to read the backplane mode
 *                                        from the GPIO Expander
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS bplaneGetMode( PTR_BPLANE_CONNECTOR PtrConnector )
{
    U8                                 writeData[GPIO_EXPANDER_WRITE_CONFIG_SIZE];
    U8                                 writeDataSize;
    U8                                 readData;
    U8                                 readDataSize;
    U32                                haliIstwiHwTimeout;
    HALI_ISTWI_ADDRESS                 haliIstwiAddress;
    PTR_BPLANE_ISTWI_ELEMENT           ptrIstwiElement;
    HALI_ISTWI_STATUS                  haliIstwiStatus;
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT ptrSidebandSignalElement;
    HALI_GPIO_DIRECTION                gpioDirection;

    if (PtrConnector->Flags & BPLANE_CONNECTOR_FLAG_BPTYPE_HIGH_OVERRIDE)
    {
        /* This is a short-circuit when the user has explicitly asked
         * to detect BP_TYPE as HIGH. This is typically done when the board
         * designer do not see a need to route the BP_TYPE signal via tracing
         * because the use-case is constrained to allow only I2C-based
         * communication between the switch and the backplane */
        PtrConnector->CommunicationMode = BPLANE_COMM_MODE_ISTWI;

        return BPLANE_STATUS_SUCCESS;
    }

    ptrSidebandSignalElement =
        bplaneGetSidebandElementByType(
            &PtrConnector->SideBandSignalsList,
            BPLANE_SIDE_BAND_SIGNAL_BPLANE_MODE);

    if (ptrSidebandSignalElement == NULL)
    {
        ErrorPrintf((
            "ERROR: CON-%s: Missing BP_TYPE sideband signal defintion in XML\n",
            PtrConnector->PtrConnectorName
            ));
        /* ERROR: PSL-%02d: Missing BP_TYPE sideband signal defintion in XML */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_ERR_MISSING_BP_TYPE_DEF,
            BPL_TRACE_MASK_GENERAL,
            PtrConnector->StartLane
            );

        return BPLANE_STATUS_FAILED;
    }

    if (ptrSidebandSignalElement->PtrIstwiElement == NULL)
    {
        /* If GPIO pin is specified (i.e. not FFh) and configured as INPUT
         * then use its value to infer BP_TYPE signal */
        gpioDirection =
            haliGpioGetDataDirection( (HALI_GPIO_PIN)ptrSidebandSignalElement->GPIOPinPos );
        if( gpioDirection == HALI_GPIO_DIRECTION_INPUT )
        {
            PtrConnector->CommunicationMode =
                (U8)haliGpioGetDataIn( (HALI_GPIO_PIN)ptrSidebandSignalElement->GPIOPinPos );

            DebugPrintf((
                "CON-%s: Infer BP_TYPE = \'%d\'(%s) based on GPIO# %d\n",
                PtrConnector->PtrConnectorName,
                PtrConnector->CommunicationMode,
                PtrConnector->CommunicationMode ? "High" : "Low",
                ptrSidebandSignalElement->GPIOPinPos
                ));
            /* PSL-%02d: Infer BP_TYPE = %d based on GPIO# %d */
            BPL_TRACE3_MACRO(
                HALI_TRACE_SEVERITY_DEBUG,
                BPL_TRACE_STR_BPTYPE_FROM_GPIO,
                BPL_TRACE_MASK_ENUMERATION,
                PtrConnector->StartLane,
                PtrConnector->CommunicationMode,
                ptrSidebandSignalElement->GPIOPinPos
                );

            return BPLANE_STATUS_SUCCESS;
        }

        ErrorPrintf((
            "ERROR: CON-%s: Invalid GPIO# %d (Dir: %s) to read BP_TYPE sideband signal\n",
            PtrConnector->PtrConnectorName,
            ptrSidebandSignalElement->GPIOPinPos,
            (gpioDirection == HALI_GPIO_DIRECTION_INPUT) ? "Input" : "Not-Input"
            ));
        /* ERROR: PSL-%02d: Invalid GPIO# %d (Dir: %X) to read BP_TYPE sideband signal */
        BPL_TRACE3_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_ERR_INVALID_GPIO_RD_BP_TYPE,
            BPL_TRACE_MASK_ENUMERATION,
            PtrConnector->StartLane,
            ptrSidebandSignalElement->GPIOPinPos,
            gpioDirection
            );

        return BPLANE_STATUS_FAILED;
    }

    ptrIstwiElement = ptrSidebandSignalElement->PtrIstwiElement;

    writeDataSize = 0;

    writeData[writeDataSize++]  = GPIO_EXPANDER_CONFIG_REGISTER;
    writeData[writeDataSize++]  = ptrIstwiElement->GPIODirection;

    /* Prepare max wait time for this transaction */
    haliIstwiHwTimeout = haliIstwiDefaultHwTimeout (ptrIstwiElement->Channel);

    /* Set the configuration register(0x03). If a bit in this register is set,
       the corresponding port pin is enabled as an input and if a bit in this
       register is cleared to 0, the corresponding port pin is enabled as an
       output
     */
    haliIstwiAddress.Addr1.Bits.Address   = ptrIstwiElement->Address;
    haliIstwiAddress.Addr1.Bits.Direction = BPLANE_ISTWI_WRITE_OPERATION;
    haliIstwiAddress.Addr2.Byte           = 0U;

    haliIstwiStatus = haliIstwiWrite (ptrIstwiElement->Channel,
                                      haliIstwiAddress,
                                      writeData,
                                      writeDataSize,
                                      HALI_OS_WAIT_FOREVER,
                                      haliIstwiHwTimeout
                                     );

    /* Log an error if ISTWI slave is not responding */
    if(haliIstwiStatus == HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE)
    {
        ErrorPrintf((
            "ERROR: Gpio Expander register access failed at %02Xh on channel %d \r\n",
            ptrIstwiElement->Address,
            ptrIstwiElement->Channel
            ));
        /* ERROR: Gpio Expander register access failed at %02Xh on channel %d */
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_ERR_EXP_GPIO_REG_ACCESS_FAILED,
            BPL_TRACE_MASK_GENERAL,
            ptrIstwiElement->Address,
            ptrIstwiElement->Channel
            );

        return BPLANE_STATUS_FAILED;
    }

    /* Read input port register(0x0) to determine the backplane mode. If it is
       set as high, backplane mode is I2C and if it is low, backplane mode is
       SGPIO
    */
    haliIstwiAddress.Addr1.Bits.Address   = ptrIstwiElement->Address;
    haliIstwiAddress.Addr1.Bits.Direction = BPLANE_ISTWI_READ_OPERATION;
    haliIstwiAddress.Addr2.Byte           = 0U;

    writeDataSize = 0;
    readDataSize = 1;

    writeData[writeDataSize++] = GPIO_EXPANDER_INPUT_PORT_REGISTER;
    readDataSize = GPIO_EXPANDER_READ_CONFIG_SIZE;

    haliIstwiStatus = haliIstwiWriteReadSequence (ptrIstwiElement->Channel,
                                                  haliIstwiAddress,
                                                  writeData,
                                                  writeDataSize,
                                                  &readData,
                                                  readDataSize,
                                                  HALI_OS_WAIT_FOREVER,
                                                  haliIstwiHwTimeout
                                                  );

    /* Log an error if ISTWI slave is not responding */
    if(haliIstwiStatus == HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE)
    {
        ErrorPrintf((
            "ERROR: Gpio Expander register access failed at %02Xh on channel %d \r\n",
            ptrIstwiElement->Address,
            ptrIstwiElement->Channel
            ));
        /* ERROR: Gpio Expander register access failed at %02Xh on channel %d */
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_ERR_EXP_GPIO_REG_ACCESS_FAILED,
            BPL_TRACE_MASK_GENERAL,
            ptrIstwiElement->Address,
            ptrIstwiElement->Channel
            );
        return BPLANE_STATUS_FAILED;
    }

    PtrConnector->CommunicationMode = BPLANE_GET_BIT( ptrSidebandSignalElement->MuxChannel,
                                                       readData );

    return BPLANE_STATUS_SUCCESS;
}

/******************************************************************************
 *
 * @Name:         bplaneDeferredTaskInitialize
 *
 * @Description:  Initialize the deferred task related eventinfo and mutex
 *
 * @retval        #BPLANE_STATUS_SUCCESS : Successfully initialized Deferred Task
 *                mutex and created event group
 * @retval        #BPLANE_STATUS_FAILED : Failed to create Event Group
 * @retval        #BPLANE_STATUS_NO_RESOURCE : Failed to allocate mutex
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS bplaneDeferredTaskInitialize( void )
{
    HALI_OS_STATUS      mutexStatus;
    PTR_BPLANE_INFO     ptrBplane;

    ptrBplane = &gBplane;

    /* Allocate the deferred task mutex memory */
    ptrBplane->EventsInfo.DeferredTasks.TaskMutex = haliOSAllocateObject(
                                                        HALI_MEMORY_ID_IMEM,
                                                        HALI_OS_MUTEX );

    if( HALI_OS_OBJ_ALLOC_FAILURE( ptrBplane->EventsInfo.DeferredTasks.TaskMutex ) )
    {
        ErrorPrintf((
            "ERROR: Unable to allocate mutex object for DeferredTask\n"
            ));

        return BPLANE_STATUS_NO_RESOURCE;
    }

    mutexStatus = haliOsMutexCreate( ptrBplane->EventsInfo.DeferredTasks.TaskMutex,
                                     "Deferred task mutex",
                                     HALI_OS_PRIORITY_INHERITANCE_ENABLED );

    if( mutexStatus != HALI_OS_SUCCESS )
    {
        /* Release the mutex memory */
        bplaneFreeMutex( &ptrBplane->EventsInfo.DeferredTasks.TaskMutex );

        ErrorPrintf((
            "ERROR: Unable to create mutex for DeferredTask\n"
            ));

        return BPLANE_STATUS_NO_RESOURCE;
    }

    ptrBplane->EventsInfo.EventGroup = haliOSAllocateObject( HALI_MEMORY_ID_IMEM,
                                                             HALI_OS_EVENT_GROUP );

    if( ptrBplane->EventsInfo.EventGroup == HALI_OS_INVALID_HANDLE )
    {
        ErrorPrintf((
            "ERROR: Unable to allocate event group object for DeferredTask\n"
            ));

        return BPLANE_STATUS_NO_RESOURCE;
    }

    /* Create the interrupt events group */
    if( haliOsCreateEventGroup(
               ptrBplane->EventsInfo.EventGroup,
               "Deferred Task Events" ) != HALI_OS_SUCCESS )
    {
        ErrorPrintf((
            "ERROR: Unable to create event group for DeferredTask\n"
            ));

        return BPLANE_STATUS_FAILED;
    }

    /* Set-up dedicated thread to handle deferred tasks */
    return( bplaneThreadsInitialize( ptrBplane ));
}

/******************************************************************************
 *
 * @Name:           bplaneThreadsInitialize
 *
 * @Description:    Creates the shared backplane thread used for deferred
 *                  processing of drive hot-plug events, periodic poll and
 *                  controlling LED states on the backplane
 *
 * @param PtrBplane Pointer to global backplane properties
 *
 * @retval          #BPLANE_STATUS_SUCCESS : Successfully created ISR for hotplug
 *                                           events and created thread to handle
 *                                           the events
 * @retval          #BPLANE_STATUS_NO_RESOURCE: Failed to malloc thread resources
 * @retval          #BPLANE_STATUS_FAILED  : Failed to create ISR for hotplug or
 *                                           thread creation failed
 *
 * @note            Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS
bplaneThreadsInitialize( PTR_BPLANE_INFO PtrBplane )
{
    HALI_OS_STATUS        threadStatus;
    HALI_OS_STATUS        mutexStatus;
    /* Allocate IstwiThreadLevelMutex */
    PtrBplane->IstwiThreadLevelMutex = haliOSAllocateObject(
                                           HALI_MEMORY_ID_IMEM,
                                           HALI_OS_MUTEX );

    if(HALI_OS_OBJ_ALLOC_FAILURE( PtrBplane->IstwiThreadLevelMutex ))
    {
        ErrorPrintf((
            "ERROR: Unable to allocate mutex object for IstwiThreadLevelMutex\n"
            ));

        return BPLANE_STATUS_NO_RESOURCE;
    }

    mutexStatus = haliOsMutexCreate( PtrBplane->IstwiThreadLevelMutex,
                                     "IstwiThreadLevelMutex",
                                     HALI_OS_PRIORITY_INHERITANCE_DISABLED );

    if( mutexStatus != HALI_OS_SUCCESS )
    {
        /* Release the mutex memory */
        bplaneFreeMutex( &PtrBplane->IstwiThreadLevelMutex );

        ErrorPrintf((
            "ERROR: Unable to create mutex for IstwiThreadLevelMutex\n"
            ));

        return BPLANE_STATUS_NO_RESOURCE;
    }

    /* Allocate memory for backplane thread handle */
    PtrBplane->EventsInfo.EventThreadInfo.ThreadHandle = haliOSAllocateObject(
                                                              HALI_MEMORY_ID_IMEM,
                                                              HALI_OS_THREAD );

    if (PtrBplane->EventsInfo.EventThreadInfo.ThreadHandle == HALI_OS_INVALID_HANDLE)
    {
        ErrorPrintf(("BPL: ERROR: Unable to allocate thread handle\n"));

        return BPLANE_STATUS_NO_RESOURCE;
    }

    // Allocate thread stack
    PtrBplane->EventsInfo.EventThreadInfo.PtrStack = haliMalloc( HALI_MEMORY_ID_IMEM,
                                                        BPLANE_THREAD_DEFER_TASK_STACK_SIZE );

    if (PtrBplane->EventsInfo.EventThreadInfo.PtrStack == NULL)
    {
        haliOsReleaseObject( PtrBplane->EventsInfo.EventThreadInfo.ThreadHandle );

        ErrorPrintf(("BPL: ERROR: Unable to allocate thread stack\n"));

        return BPLANE_STATUS_NO_RESOURCE;
    }

    strncpy( PtrBplane->EventsInfo.EventThreadInfo.ThreadName,
             "BPL Deferred Task Handler",
             (sizeof( PtrBplane->EventsInfo.EventThreadInfo.ThreadName) - 1));

    /* Create backplane thread */
    threadStatus = haliOsThreadCreate(
                            PtrBplane->EventsInfo.EventThreadInfo.ThreadHandle,    // Thread handle
                            (U8*)PtrBplane->EventsInfo.EventThreadInfo.ThreadName, // Thread name
                            bplaneThreadDeferredTaskHandler,                       // Thread function
                            (U32)PtrBplane,                                        // Thread param
                            PtrBplane->EventsInfo.EventThreadInfo.PtrStack,        // Stack pointer
                            BPLANE_THREAD_DEFER_TASK_STACK_SIZE,                   // Stack size
                            BPLANE_THREAD_PRIORITY_LOW,                            // Thread priority
                            BPLANE_THREAD_PRIORITY_LOW,                            // Preemption threshold
                            0,                                                     // Disable time slicing
                            HALI_OS_AUTO_START_ENABLE                              // Keep thread suspended
                           );

    if( threadStatus != HALI_OS_SUCCESS )
    {
        ErrorPrintf((
            "BPL: ERROR: Backplane Thread creation failed. status %d",
            threadStatus
            ));

        /* ERROR: Backplane Thread creation failed. status %d */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_THREAD_CREATION_FAILED,
            BPL_TRACE_MASK_GENERAL,
            threadStatus
            );

        /* Free up the thread stack */
        haliFree( PtrBplane->EventsInfo.EventThreadInfo.PtrStack );

        /* Release the thread resources */
        haliOsReleaseObject( PtrBplane->EventsInfo.EventThreadInfo.ThreadHandle );

        return BPLANE_STATUS_FAILED;
    }

    /* Note that the thread has been created and scheduled to run */
    PtrBplane->EventsInfo.EventThreadInfo.ThreadState = BPLANE_THREAD_RUNNING;

    return BPLANE_STATUS_SUCCESS;
}

/******************************************************************************
 *
 * @Name:           bplaneGpioIsrRegister
 *
 * @Description:    Registers ISR on GPIO Input Pins to manage drive
 *                  hot-plug functionality
 *
 * @retval          #BPLANE_STATUS_SUCCESS : Successfully registered ISR
 * @retval          #BPLANE_STATUS_FAILED  : ISR registration failed
 *
 * @note:           Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS
bplaneGpioIsrRegister( void )
{
    HALI_GPIO_STATUS      status;
    PTR_GEN_LIST_NODE     ptrConnectorNode;
    PTR_BPLANE_CONNECTOR  ptrConnector;
    HALI_GPIO_PIN         prsntGpioPin;

    /* scan all connectors to check if any has requested for
     * Edge-triggered interrupt operation.
     * An interrupt can be missed occassionally on a GPIO pin if configured
     * for Edge-trigger operation. Warn the user with a trace message */
    ptrConnectorNode = haliGenListGetNext( &(gBplane.ConnectorsList) );
    while( haliGenListIsAfterLastNode( &(gBplane.ConnectorsList),
                                       ptrConnectorNode ) == NULL )
    {
        /* Get the connector element */
        ptrConnector = haliGenListGetEntry( ptrConnectorNode,
                                            BPLANE_CONNECTOR, ListNode);
        prsntGpioPin = bplaneGetConnectorPrsntGpioPin( ptrConnector );

        if ( haliGpioGetInterruptLevelOrEdge(prsntGpioPin)
                                  == HALI_GPIO_EDGE_TRIGGERED )
        {

            WarningPrintf((
                "WARN: PSL-%02d GPIO %02d configured for edge-triggered operation.\r\n"
                "           Interrupt can be missed occassionally. Switch to level-triggered mode.\r\n",
                ptrConnector->StartLane,
                prsntGpioPin
                ));
            /* WARN: PSL-%02d: GPIO %02d in edge-triggered mode. May miss an interrupt occasionally */
            BPL_TRACE2_MACRO(
                HALI_TRACE_SEVERITY_WARNING,
                BPL_TRACE_STR_EDGE_TRIGGER_MODE,
                BPL_TRACE_MASK_GENERAL,
                ptrConnector->StartLane,
                prsntGpioPin
                );
        }

        /* Get next connector */
        ptrConnectorNode = haliGenListGetNext( ptrConnectorNode );
    }

    status = haliGpioSetInterruptType( HALI_GPIO_IRQ_ENABLED,
                                              bplaneIsrDriveStatusChange );
    if ( status != HALI_GPIO_SUCCESS )
    {
        /* ERROR: GPIO ISR Registration failed. status %d */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_ISR_REGISTRATION_FAILURE,
            BPL_TRACE_MASK_GENERAL,
            status
            );

        return BPLANE_STATUS_FAILED;
    }

    return BPLANE_STATUS_SUCCESS;
}

/******************************************************************************
 *
 * @Name:   bplaneThreadDeferredTaskHandler()
 *
 * @Description: Thread that waits for specific events from other tasks that need
 *               deferred processing or perform callback routines. This thread
 *               executes at varying priority, depending upon the event type it
 *               is processing.  Drive status change events execute at higher
 *               priority while other deferred tasks scheduled by other threads will
 *               execute at low priority.
 *
 * @param Context - The context provided when thread was created, which must
 *                  be a pointer to the global backplane properties.
 *
 * @note This thread executes forever but will quit/return on receiving EXIT event
 * @note Upon EXIT message, any pending deferred tasks will be notified to terminate.
 * @note This function has multiple returns
 *
 *****************************************************************************/
void
bplaneThreadDeferredTaskHandler(
    U32 Context
    )
{
    U32                         eventFlags;
    U32                         pendingEvents;
    U32                         taskDelay;
    U32                         waitTimeout;
    U32                         allEventsMask;
    U64                         currTime;
    BOOL                        threadExit;
    PTR_BPLANE_INFO             ptrBplane;
    PTR_GEN_LIST_NODE           ptrListItem;
    HALI_OS_STATUS              haliStatus;
    PTR_BPLANE_DEFERRED_TASK    ptrTask;

    // Get the global backplane properties
    ptrBplane = (PTR_BPLANE_INFO)Context;

    // Set all possible events mask
    allEventsMask = BPLANE_INT_EVENT_EXIT |
                    BPLANE_INT_EVENT_DEFERRED_TASK |
                    BPLANE_INT_EVENT_DRIVE_STATUS_CHANGE;

    // Thread will remain until it receives an EXIT event
    threadExit = FALSE;

    // Start with infinite wait & no pending events
    waitTimeout   = HALI_OS_WAIT_FOREVER;
    pendingEvents = BPLANE_INT_EVENT_NONE;

    do
    {
        // Clear any previous events since a timeout will not modify the variable
        eventFlags = BPLANE_INT_EVENT_NONE;

        // Wait for next event & clear existing flags
        haliStatus =
            haliOsEventFlagsGet(
                ptrBplane->EventsInfo.EventGroup,
                allEventsMask,
                HALI_OS_ANY_CLEAR,
                &eventFlags,
                waitTimeout
                );

        // If timeout, HALI_OS_NO_EVENTS will be returned, but that is valid here
        // when there is a pending task that is scheduled to execute
        if ( (haliStatus != HALI_OS_SUCCESS) &&
             !((haliStatus == HALI_OS_NO_EVENTS) && (pendingEvents != BPLANE_INT_EVENT_NONE)) )
        {
            ErrorPrintf(("ERROR: Failed to get deferred backplane task event\n"));
            continue;
        }

        // Check if thread should terminate
        if (eventFlags & BPLANE_INT_EVENT_EXIT)
        {
            // Flag thread must exit
            threadExit = TRUE;
        }

        // Include any prior pending events
        eventFlags |= pendingEvents;

        // Reset pending events
        pendingEvents = BPLANE_INT_EVENT_NONE;

        // Reset wait timeout
        waitTimeout = HALI_OS_WAIT_FOREVER;

        // Verify valid supported event
        if ((eventFlags & allEventsMask) == BPLANE_INT_EVENT_NONE)
        {
            ErrorPrintf(("ERROR: Deferred task thread received unknown event\n"));
        }

        // Process Hotplug events first
        if (eventFlags & BPLANE_INT_EVENT_DRIVE_STATUS_CHANGE)
        {
            bplaneDriveStatusChangeHandler();
        }

        // Handle deferred tasks
        if (eventFlags & BPLANE_INT_EVENT_DEFERRED_TASK)
        {
            // Start at beginning of list
            ptrListItem = haliGenListGetNext(&ptrBplane->EventsInfo.DeferredTasks.TasksList);

            // Process all tasks in the list
            while (haliGenListIsAfterLastNode(&ptrBplane->EventsInfo.DeferredTasks.TasksList,
                                              ptrListItem) != TRUE)
            {
                // Get current time
                currTime = haliOsGetTimeStamp();

                // Get next task
                ptrTask =
                    haliGenListGetEntry(
                        ptrListItem,
                        BPLANE_DEFERRED_TASK,
                        ListNode
                        );

                if ( (threadExit == TRUE) ||
                     (currTime.Value >= ptrTask->NextStartTime.Value) )
                {
                    // Execute task if has reached its start time or thread must exit
                    taskDelay = ptrTask->FPtrFn( threadExit, ptrTask->PtrContext );

                    if (threadExit == TRUE)
                    {
                        // If thread exiting, ensure task can't execute again
                        taskDelay = BPLANE_DEFER_TASK_TERMINATE;
                    }
                    else if (taskDelay != BPLANE_DEFER_TASK_TERMINATE)
                    {
                        // If valid timeout returned, convert millisec -> ticks
                        taskDelay = TIME_MS_TO_TICKS( taskDelay );

                        // Set task's next start time from updated current time
                        ptrTask->NextStartTime.Value = haliOsGetTimeStamp().Value + taskDelay;
                    }
                }
                else
                {
                    // Calculate remaining time needed to schedule task again
                    taskDelay = (U32)(ptrTask->NextStartTime.Value - currTime.Value);
                }

                // Go to next item
                ptrListItem = haliGenListGetNext(ptrListItem);

                // Keep or remove task from list
                if (taskDelay == BPLANE_DEFER_TASK_TERMINATE)
                {
                    // Remove task from list & free it
                    if (haliOsMutexGet( ptrBplane->EventsInfo.DeferredTasks.TaskMutex,
                                        HALI_OS_WAIT_FOREVER ) == HALI_OS_SUCCESS)
                    {
                        haliGenListRemove( &ptrTask->ListNode );
                        haliOsMutexPut( ptrBplane->EventsInfo.DeferredTasks.TaskMutex );
                        haliFree( ptrTask );
                    }
                }
                else
                {
                    // Update minimum timeout
                    if ( (waitTimeout == HALI_OS_WAIT_FOREVER) ||
                         (waitTimeout > taskDelay) )
                    {
                        waitTimeout = taskDelay;
                    }
                }
            }

            // If tasks remain, keep event persistent
            if (waitTimeout != HALI_OS_WAIT_FOREVER)
            {
                pendingEvents |= BPLANE_INT_EVENT_DEFERRED_TASK;
            }
        }

        // Check if thread should terminate
        if (threadExit)
        {
            DebugPrintf(("Exit deferred task handler thread\n"));
            return;
        }
    }
    while (1);  // Thread loops forever & exits by an event signal above
}

/******************************************************************************
 *
 * @Name:           bplaneDriveStatusChangeHandler
 *
 * @Description:    This function looks for the port which has triggered the
 *                  change in drive status and it calls the appropriate
 *                  handler function
 *
 *****************************************************************************/
void bplaneDriveStatusChangeHandler( void )
{
    PTR_GEN_LIST_NODE               ptrConnectorNode;
    PTR_BPLANE_CONNECTOR            ptrConnector;
    PTR_BPLANE_INFO                 ptrBplane;
    BPLANE_LANE_MASK                activeEvents;
    HALI_GPIO_PIN                   prsntGpioPin;
    BPLANE_STATUS                   status;
    HALI_GPIO_RISING_OR_FALLING     whichEdge;
    U8                              retryCount = 0;
    PTR_RESET_BACKPLANE_CONTROLLER  ptrBplaneResetController;
    PTR_BPLANE_TOGGLE_GPIO_TASK     ptrGpioToggleContext;

    ptrBplane = &gBplane;

    /* Check for any ports are pending to handle the drive status change event */
    if( (BPLANE_START_LANE_MASK_TEST_ANY(ptrBplane->EventsInfo.ActiveEvents)) ||
        (BPLANE_START_LANE_MASK_TEST_ANY(ptrBplane->EventsInfo.RecoveryEvents)) )
    {
        /* Disable the ISR before copying the port mask of pending events */
        haliGpioSetInterruptType( HALI_GPIO_IRQ_FIQ_DISABLED,
                                  bplaneIsrDriveStatusChange );

        /* copy the port mask to a local buffer and merge with pending recovery events */
        activeEvents.LaneMask[0] = (ptrBplane->EventsInfo.ActiveEvents.LaneMask[0] |
                                    ptrBplane->EventsInfo.RecoveryEvents.LaneMask[0]);
        activeEvents.LaneMask[1] = (ptrBplane->EventsInfo.ActiveEvents.LaneMask[1] |
                                    ptrBplane->EventsInfo.RecoveryEvents.LaneMask[1]);
        activeEvents.LaneMask[2] = (ptrBplane->EventsInfo.ActiveEvents.LaneMask[2] |
                                    ptrBplane->EventsInfo.RecoveryEvents.LaneMask[2]);
        activeEvents.LaneMask[3] = (ptrBplane->EventsInfo.ActiveEvents.LaneMask[3] |
                                    ptrBplane->EventsInfo.RecoveryEvents.LaneMask[3]);
        activeEvents.LaneMask[4] = (ptrBplane->EventsInfo.ActiveEvents.LaneMask[4] |
                                    ptrBplane->EventsInfo.RecoveryEvents.LaneMask[4]);

        /* clear all the port mask from global buffer before enabling the ISR */
        BPLANE_START_LANE_MASK_CLEAR_ALL( ptrBplane->EventsInfo.ActiveEvents );
        BPLANE_START_LANE_MASK_CLEAR_ALL( ptrBplane->EventsInfo.RecoveryEvents );

        /* Re enable the ISR to handle hot plug events */
        haliGpioSetInterruptType( HALI_GPIO_IRQ_ENABLED,
                                  bplaneIsrDriveStatusChange );

        BPL_TRACE3_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_HP_INTR_ACTIVE_EVENTS_95_0,
            BPL_TRACE_MASK_HOTPLUG,
            activeEvents.LaneMask[2],
            activeEvents.LaneMask[1],
            activeEvents.LaneMask[0]
            );

        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_HP_INTR_ACTIVE_EVENTS_144_96,
            BPL_TRACE_MASK_HOTPLUG,
            activeEvents.LaneMask[4],
            activeEvents.LaneMask[3]
            );

        /* Loop over entire list */
        ptrConnectorNode = haliGenListGetNext (&ptrBplane->ConnectorsList);

        while(!haliGenListIsAfterLastNode (&ptrBplane->ConnectorsList, ptrConnectorNode))
        {
            /* Get the connector element */
            ptrConnector = haliGenListGetEntry (ptrConnectorNode, BPLANE_CONNECTOR, ListNode);

            /* Check if any active interrupts needs to be handled */
            if( !BPLANE_START_LANE_MASK_TEST_ANY( activeEvents ) )
            {
                break;
            }

            /* Check whether starting lane bit is set for this connector */
            if( (BPLANE_START_LANE_MASK_TEST(activeEvents, ptrConnector->StartLane)) &&
                (ptrConnector->BplaneResetCurrState == BPLANE_NO_RESET_OR_RESET_DONE_STATE) )
            {
                if( ptrConnector->BplaneMonitorFunctions.PtrHandleDriveStatusChange )
                {
                    BOOL bplaneResetStatus;
                    prsntGpioPin = bplaneGetConnectorPrsntGpioPin( ptrConnector );

                    /* There can be multiple drives behind a backplane host-facing connector.
                     * Since there is one GPIO interrupt pin per host-facing connector, it is
                     * possible that a new interrupt event had occurred since the UBM handler
                     * started scanning the DFCs linearly for events to process. Such new
                     * event could be missed if it happened after the handler is past the DFC.
                     * UBM handler can detect this condition and returns BPLANE_STATUS_MORE_WORK.
                     * The caller then has the responsibility to re-schedule (or call again) the UBM
                     * handler again to service the new event(s).
                     */
                    do
                    {
                        status = ptrConnector->BplaneMonitorFunctions.PtrHandleDriveStatusChange( ptrConnector );

                        if( status == BPLANE_STATUS_NEED_RESET )
                        {
                            ptrGpioToggleContext = haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(BPLANE_TOGGLE_GPIO_TASK) );
                            if( ptrGpioToggleContext != NULL )
                            {
                                ptrGpioToggleContext->Context = BPLANE_DRIVE_STATE_CHANGE_CONTEXT;
                                ptrBplaneResetController = ptrConnector->BplaneMonitorFunctions.PtrBplaneResetController;
                                bplaneResetStatus = ptrBplaneResetController(ptrConnector,ptrGpioToggleContext);
                                if (bplaneResetStatus == FALSE)
                                {
                                    haliFree(ptrGpioToggleContext);
                                }
                            }
                            break;
                        }

                    } while ( (status == BPLANE_STATUS_MORE_WORK) &&
                              (++retryCount <= BPLANE_MAX_RETRY_DFC_INTERRUPT_PROCESSING) );

                    if ( (status != BPLANE_STATUS_SUCCESS) && (status != BPLANE_STATUS_DEBOUNCE_SCHEDULE) )
                    {
                        /* ERROR: PSL-%02d: Interrupt Handling failed. Status %d */
                        BPL_TRACE2_MACRO(
                            HALI_TRACE_SEVERITY_ERROR,
                            BPL_TRACE_STR_HFC_INTR_HNDLNG_FAILURE,
                            BPL_TRACE_MASK_HOTPLUG,
                            ptrConnector->StartLane,
                            status
                            );
                    }
                    else
                    {
                        ++ptrConnector->ProcessedInterruptCount;
                    }

                    // For VPP returned DEBOUNCE_SCHEDULE status, FW have scheduled debounce task.
                    // Re-enable interrupt will happen in vppTaskRecheckDebouncedGpio after DebounceDelayTimeMs, skip re-enable interrupt here
                    if ( (status != BPLANE_STATUS_DEBOUNCE_SCHEDULE) &&
                         (haliGpioGetInterruptLevelOrEdge(prsntGpioPin) == HALI_GPIO_LEVEL_TRIGGERED) )
                    {
                        if( ptrConnector->InterruptMode == BPLANE_INTERRUPT_MODE_CPRSNT )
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

                    // "HPLG: <= PSL-%02d Procd=%8Xh DataIn=%02Xh IntrEnable=%02Xh\r\n\n"
                    BPL_TRACE4_MACRO(
                        HALI_TRACE_SEVERITY_DEBUG,
                        BPL_TRACE_STR_DBG_ISR_END,
                        BPL_TRACE_MASK_HOTPLUG,
                        ptrConnector->StartLane,
                        ptrConnector->ProcessedInterruptCount,
                        haliGpioGetDataIn(prsntGpioPin),
                        haliGpioGetEnableIrq(prsntGpioPin)
                        );
                }
                if( ptrConnector->BplaneResetCurrState == BPLANE_NO_RESET_OR_RESET_DONE_STATE )
                {
                    /* Mark current port as handled */
                    BPLANE_START_LANE_MASK_CLEAR( activeEvents, ptrConnector->StartLane );
                }
            }

            /* Get next connector */
            ptrConnectorNode = haliGenListGetNext (ptrConnectorNode);
        }

        /* merge any pending active events into recovery events so that next attempts will play them.
         * the next attempt shall be either next push/pull event or the retry attempt post 2w reset.
         */
        memcpy(&ptrBplane->EventsInfo.RecoveryEvents, &activeEvents, sizeof(activeEvents));
    }
}

/******************************************************************************
 *
 * @Name:           bplaneFreeMutex
 *
 * @Description:    Release mutex if it is allocated
 *
 * @param           HALI_OS_HANDLE: Pointer to mutex handle
 *
 *****************************************************************************/
void bplaneFreeMutex( HALI_OS_HANDLE *PtrMutexHandle )
{
    /* Make sure valid handle has passed */
    if( (PtrMutexHandle != NULL) &&
        (*PtrMutexHandle != 0) &&
        (*PtrMutexHandle != HALI_OS_INVALID_HANDLE) )
    {
        /* Release valid mutex */
        haliOsMutexDelete( *PtrMutexHandle );
        haliOsReleaseObject( *PtrMutexHandle );

        *PtrMutexHandle = HALI_OS_INVALID_HANDLE;
    }
}


/******************************************************************************
 *
 * @Name:           bplaneIsrDriveStatusChange
 *
 * @Description:    ISR handler for backplane hotplug events
 *
 * @param           HALI_GPIO_PIN: GpioPin on which interrupt came
 *
 * @note This is a registered ISR handler so will execute in ISR context.
 *       In Level-triggered mode, to avoid interrupt storm, this routine will
 *       mask the Interrupt on GPIO pin before returning and the deferred event
 *       handler must re-enable it after acknowledging/clearing its source.
 *
 *****************************************************************************/
void bplaneIsrDriveStatusChange( HALI_GPIO_PIN GPIOPinPos )
{
    PTR_BPLANE_CONNECTOR        ptrConnector;
    U32                         startLane;
    PTR_BPLANE_INFO             ptrBplane;

    ptrBplane = &gBplane;

    /* Get the Connector corresponding to PRSNT# pin */
    ptrConnector =  bplaneGetConnector( GPIOPinPos );

    if( ptrConnector == NULL )
    {
        ErrorPrintf((
            "ERROR: Spurious interrupt on GPIO pin %Xh.\n\r",
            GPIOPinPos
            ));

        /* Level triggered intr could keep coming, resulting in hang. So disable it */
        if( haliGpioGetInterruptLevelOrEdge( GPIOPinPos ) == HALI_GPIO_LEVEL_TRIGGERED )
        {
            BPL_TRACE1_MACRO(
                HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_SPURIOUS_GPIO_INTR,
                BPL_TRACE_MASK_GENERAL,
                GPIOPinPos);
            haliGpioClearEnable( GPIOPinPos );
        }

        return;
    }

    // track number of hot-plug interrupts from BP
    ++ptrConnector->ReceivedInterruptCount;

    startLane = ptrConnector->StartLane;

    // "HPLG: => PSL-%02d Recvd=%8Xh DataIn=%02Xh IntrEnable=%02Xh\r\n"
    BPL_TRACE4_MACRO(
        HALI_TRACE_SEVERITY_DEBUG,
        BPL_TRACE_STR_DBG_ISR_BEGIN,
        BPL_TRACE_MASK_HOTPLUG,
        startLane,
        ptrConnector->ReceivedInterruptCount,
        haliGpioGetDataIn(GPIOPinPos),
        haliGpioGetEnableIrq(GPIOPinPos)
        );

    if( haliGpioGetInterruptLevelOrEdge( GPIOPinPos )
            == HALI_GPIO_LEVEL_TRIGGERED )
    {
        /* Disable the GPIO interrupt in Level-Triggered mode.
         * The deferred event handler for this ISR will re-enable
         * the interrupt after acknowledging and clearing the cause
         * at the source (i.e., BP controller)
         */
        haliGpioClearEnable( GPIOPinPos );
    }

    /* Set appropriate down stream port interrupt bit mask to handle */
    BPLANE_START_LANE_MASK_SET( ptrBplane->EventsInfo.ActiveEvents , startLane );

    /* Set appropriate event to be handled by the drive state change handler  */
    haliOsEventFlagsSet( ptrBplane->EventsInfo.EventGroup,
                         BPLANE_INT_EVENT_DRIVE_STATUS_CHANGE,
                         HALI_OS_ANY );
}

/******************************************************************************
 *
 * @Name:           bplaneGetConnector
 *
 * @Description:    Validate the GPIO pin with the connector information and
 *                  returns connector starting lane
 *
 * @param           HALI_GPIO_PIN: GPIO pin on which interrupt came
 *
 * @return          Pointer to physical connector or NULL if no match
 *
 * @note            Function has multiplne returns
 *
 *****************************************************************************/
PTR_BPLANE_CONNECTOR bplaneGetConnector( HALI_GPIO_PIN GPIOPinPos )
{
    PTR_BPLANE_INFO                    ptrBplane;
    PTR_GEN_LIST_NODE                  ptrConnectorNode;
    PTR_BPLANE_CONNECTOR               ptrConnector;
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT ptrSidebandSignalElement;

    ptrBplane = &gBplane;

    /* Loop over entire list */
    ptrConnectorNode = haliGenListGetNext (&ptrBplane->ConnectorsList);

    while(!haliGenListIsAfterLastNode (&ptrBplane->ConnectorsList, ptrConnectorNode))
    {
        /* Get the connector element */
        ptrConnector = haliGenListGetEntry (ptrConnectorNode, BPLANE_CONNECTOR, ListNode);

        ptrSidebandSignalElement = bplaneGetSidebandElementByType( &ptrConnector->SideBandSignalsList,
                                                                    BPLANE_SIDE_BAND_SIGNAL_PRSNT );

        if( ( ptrSidebandSignalElement != NULL ) &&
            ( GPIOPinPos == (HALI_GPIO_PIN)ptrSidebandSignalElement->GPIOPinPos ) )
        {
            return ptrConnector;
        }

        /* Get next connector */
        ptrConnectorNode = haliGenListGetNext (ptrConnectorNode);
    }

    return NULL;
}

/******************************************************************************
 * @Name:           bplaneGetLedStatus
 *
 * @Description:    Returns the LED state value based on TLP value
 *
 * @param:          TlpValue:   TLP value
 * @param:          boolVmdEn: Whether or not VMD mode is enabled
 *
 * @return:         BPLANE_LED_STATE_OFF:        LED is in off state
 * @return:         BPLANE_LED_STATE_FAULT_ON:   LED fault state is on
 * @return:         BPLANE_LED_STATE_REBUILD_ON: LED rebuild state is on
 * @return:         BPLANE_LED_STATE_LOCATE_ON:  LED locate statue is on
 * @return:         BPLANE_LED_STATE_INVALID:    LED state is invalid
 *
 *****************************************************************************/
UL64 bplaneGetLedStatus( U32 TlpValue, U8 boolVmdEn )
{
    UL64 ledSendStatus;

    // Decode the Attention Indicator and Power Indicator state into LED state
    if( boolVmdEn )
    {
        switch( LED_STATUS_MASK & (TlpValue >> AI_PI_OFFSET) )
        {
            case AI_PI_STATE_OFF:
                ledSendStatus = BPLANE_LED_STATE_OFF;
                break;
            case AI_PI_STATE_ON:
                ledSendStatus = BPLANE_LED_STATE_FAULT_ON;
                break;
            case AI_PI_STATE_1HZ_BLINK:
                ledSendStatus = BPLANE_LED_STATE_REBUILD_ON;
                break;
            case AI_PI_STATE_4HZ_BLINK:
                ledSendStatus = BPLANE_LED_STATE_LOCATE_ON;
                break;
            default:
                ledSendStatus = BPLANE_LED_STATE_INVALID;
                break;
        }
    }
    else
    {
        /* PCIe standard decode
         * Attention Indicator -> LED states */
        switch ( LED_PCIE_STD_STATUS_MASK & ( TlpValue >> AI_PI_OFFSET ) )
        {
            case AI_STATE_RESERVED:
                ledSendStatus = BPLANE_LED_STATE_INVALID;
                break;
            case AI_STATE_ON:
                ledSendStatus = BPLANE_LED_STATE_FAULT_ON;
                break;
            case AI_STATE_4HZ_BLINK:
                ledSendStatus = BPLANE_LED_STATE_LOCATE_ON;
                break;
            case AI_STATE_OFF:
                 ledSendStatus = BPLANE_LED_STATE_OFF;
                break;
            default:
                ledSendStatus = BPLANE_LED_STATE_INVALID;
                break;
        }
    }

    return ledSendStatus;
}

/******************************************************************************
 *
 * @Name:   bplaneDeferredTaskSchedule()
 *
 * @Description: Adds a new task to execute in the task list & notifies the deferred
 *               task thread to schedule it at the desired time.
 *
 * @param FPtrFn - Pointer to the desired function to call to execute the task.
 *                 Must be of type FPTR_BPLANE_TASK_FN & return the number of
 *                 millisec to delay before next execution or BPLANE_DEFER_TASK_TERMINATE.
 * @param PtrContext - Context to pass as the argument to the task function call
 * @param StartDelayMs - Number of milliseconds to delay before executing the task or
 *                       BPLANE_DEFER_TASK_DELAY_NONE for immediate execution.
 *
 * @retval BPLANE_STATUS_SUCCESS - Task was successfully added to task list
 * @retval BPLANE_STATUS_NOT_ENABLED - Deferred task thread not running (eg BSW mode)
 * @retval BPLANE_STATUS_NULL_PARAM - Required task function pointer is NULL
 * @retval BPLANE_STATUS_NO_RESOURCE - Unable to allocate task list object
 * @retval BPLANE_STATUS_IN_USE - Unable to access the task list
 *
 * @note This function should not be called from ISR context because it calls
 *       malloc() that could potentially sleep.
 * @note This function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS
bplaneDeferredTaskSchedule(
    FPTR_BPLANE_TASK_FN  FPtrFn,
    void             *PtrContext,
    U32               StartDelayMs
    )
{
    BPLANE_DEFERRED_TASK *ptrTask;


    // Make sure the deferred task thread was created
    if ( (gBplane.EventsInfo.DeferredTasks.TaskMutex == 0) ||
         (gBplane.EventsInfo.DeferredTasks.TaskMutex == HALI_OS_INVALID_HANDLE) )
    {
        return BPLANE_STATUS_NOT_ENABLED;
    }

    // Function pointer is required
    if (FPtrFn == NULL)
    {
        return BPLANE_STATUS_NULL_PARAM;
    }

    // Allocate new task
    ptrTask = haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(BPLANE_DEFERRED_TASK) );
    if (ptrTask == NULL)
    {
        return BPLANE_STATUS_NO_RESOURCE;
    }

    // Setup task function and context
    ptrTask->FPtrFn     = FPtrFn;
    ptrTask->PtrContext = PtrContext;

    // Set timestamp for earliest time task allowed to execute
    ptrTask->NextStartTime.Value = haliOsGetTimeStamp().Value +
                                   TIME_MS_TO_TICKS( StartDelayMs );

    // Add task to list
    if (haliOsMutexGet( gBplane.EventsInfo.DeferredTasks.TaskMutex,
                        HALI_OS_WAIT_FOREVER ) != HALI_OS_SUCCESS)
    {
        haliFree( ptrTask );
        return BPLANE_STATUS_IN_USE;
    }

    haliGenListInsertTail(
        &gBplane.EventsInfo.DeferredTasks.TasksList,
        &ptrTask->ListNode);

    haliOsMutexPut( gBplane.EventsInfo.DeferredTasks.TaskMutex );

    // Set event to perform the task
    haliOsEventFlagsSet(
        gBplane.EventsInfo.EventGroup,
        BPLANE_INT_EVENT_DEFERRED_TASK,
        HALI_OS_ANY
        );

    return BPLANE_STATUS_SUCCESS;
}

/******************************************************************************
 *
 * @Name:        bplaneTaskSetLedState
 *
 * @Description: This function calls the backplane specific function to
 *               write LED state of the backplane slot corresponding to
 *               downstream port index
 *
 * @param BoolTerminate - Flag to indicate final time task will be allowed to
 *                        execute & should cleanup if TRUE
 * @param PtrParams - Pointer to BPLANE_TASK_LED parameters structure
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
bplaneTaskSetLedState(
    BOOL                    BoolTerminate,
    PTR_BPLANE_TASK_LED     PtrParams
    )
{
    U32                                 startLane;
    PTR_BPLANE_CONNECTOR                ptrConnector;
    PTR_WRITE_LED_STATE_ON_BACKPLANE    ptrWriteCachedLedFunc;
    BPLANE_STATUS                       status;
    PTR_BPLANE_TOGGLE_GPIO_TASK         ptrGpioToggleContext;
    PTR_RESET_BACKPLANE_CONTROLLER      ptrBplaneResetController;

    ptrConnector    = PtrParams->PtrBplConnector;
    startLane       = PtrParams->StartLane;

    /* Write cached LED information to the backplane */
    ptrWriteCachedLedFunc =
        ptrConnector->BplaneMonitorFunctions.PtrBplaneWriteCacheLedState;

    if(ptrWriteCachedLedFunc)
    {
        BOOL    bplaneResetStatus;
        status = ptrWriteCachedLedFunc(
                    ptrConnector,
                    startLane,
                    PtrParams->Source
                    );
        if( status == BPLANE_STATUS_NEED_RESET )
        {
            ptrGpioToggleContext = haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(BPLANE_TOGGLE_GPIO_TASK) );
            if( ptrGpioToggleContext != NULL )
            {
                ptrGpioToggleContext->Context = BPLANE_HOST_LED_CONTROL_CONTEXT;
                ptrBplaneResetController = ptrConnector->BplaneMonitorFunctions.PtrBplaneResetController;
                bplaneResetStatus = ptrBplaneResetController(ptrConnector, ptrGpioToggleContext);
                if( bplaneResetStatus == FALSE )
                {
                    haliFree(ptrGpioToggleContext);
                }
            }
        }
    }

    haliFree(PtrParams);

    // LED update is one-time execution task
    return BPLANE_DEFER_TASK_TERMINATE;
}

/*******************************************************************************
 *
 * @Name:         bplaneGetHfcConnector
 *
 * @Description:  Get Opaque Backplane Connector structure that matches the
 *                Starting lane
 *
 * @param:        StartLane           : Starting lane of the connector
 *
 * @retval:       PTR_BPLANE_CONNECTOR: HFC element node corresponding to the
 *                                      start lane
 *                NULL                : if no HFC element matches the start lane
 *
 * @note:         Function has multiple returns
 *
 ******************************************************************************/
PTR_BPLANE_CONNECTOR bplaneGetHfcConnector( U8 StartLane )

{
    PTR_BPLANE_INFO       ptrBplane;
    PTR_GEN_LIST_NODE     ptrConnectorNode;
    PTR_BPLANE_CONNECTOR  ptrConnector;

    ptrBplane = &gBplane;

    /* Loop over all enumerated connectors */
    ptrConnectorNode = haliGenListGetNext( &ptrBplane->ConnectorsList );

    while ( !haliGenListIsAfterLastNode (&ptrBplane->ConnectorsList, ptrConnectorNode) )
    {
        /* Get the connector element */
        ptrConnector = haliGenListGetEntry( ptrConnectorNode, BPLANE_CONNECTOR, ListNode );

        if( ( StartLane >= ptrConnector->StartLane ) &&
            ( StartLane < ( ptrConnector->StartLane + ptrConnector->ConnectorWidth ) ) )
        {
            return ptrConnector;
        }

        /* Get next connector */
        ptrConnectorNode = haliGenListGetNext( ptrConnectorNode );
    }

    return NULL;
}

/******************************************************************************
 *
 * @Name:           bplaneDriveTypeInstalled
 *
 * @Description:    This function returns the drive presence status
 *
 * @param           LaneNum : starting lane number of the drive
 *
 * @note            Function has multiple returns
 *
 *****************************************************************************/
BPLANE_DRIVES_TYPE bplaneDriveTypeInstalled( U32 LaneNum )
{
    PTR_BPLANE_INFO       ptrBplane;
    PTR_GEN_LIST_NODE     ptrConnectorNode;
    PTR_BPLANE_CONNECTOR  ptrConnector;

    ptrBplane = &gBplane;

    /* Loop over entire list */
    ptrConnectorNode = haliGenListGetNext (&ptrBplane->ConnectorsList);

    while(!haliGenListIsAfterLastNode (&ptrBplane->ConnectorsList, ptrConnectorNode))
    {

        /* Get the connector element */
        ptrConnector = haliGenListGetEntry (ptrConnectorNode, BPLANE_CONNECTOR, ListNode);

        if( ( LaneNum >= ptrConnector->StartLane) &&
            ( LaneNum < ( ptrConnector->StartLane + ptrConnector->ConnectorWidth ) )
          )
        {
            if( ptrConnector->BplaneMonitorFunctions.PtrBplaneGetDriveTypeInstalled )
            {
                return ptrConnector->BplaneMonitorFunctions.PtrBplaneGetDriveTypeInstalled(
                                                                             ptrConnector,
                                                                                  LaneNum );
            }
        }
        /* Get next connector */
        ptrConnectorNode = haliGenListGetNext (ptrConnectorNode);
    }

    return BPLANE_DRIVE_TYPE_SLOT_EMPTY;
}

/******************************************************************************
 *
 * @Name:           bplaneGetSlotInfo
 *
 * @Description:    This function returns backplane specific information
 *                  about a specific drive slot
 *
 * @param           StartLaneNum : starting lane number of the drive slot
 * @param           PtrSlotInfo : Backplane-specific information about the drive slot
 *
 * @retval  BPLANE_STATUS_SUCCESS - Returns the slot information
 * @retval  BPLANE_STATUS_NOT_ENABLED - Backplane is not supported on this drive slot
 *
 * @note            Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS bplaneGetSlotInfo( U8 StartLaneNum, PTR_BPLANE_SLOT_INFO PtrSlotInfo )
{
    PTR_BPLANE_INFO       ptrBplane;
    PTR_GEN_LIST_NODE     ptrConnectorNode;
    PTR_BPLANE_CONNECTOR  ptrConnector;

    ptrBplane = &gBplane;

    /* BP module starts probing connectors during
     * in-progress state. Done state is after this and each
     * connector will update its own state during probe.
     */
    if( (gBplane.OverallStatus != BPLANE_STATE_PROBE_IN_PROGRESS) &&
        (gBplane.OverallStatus != BPLANE_STATE_PROBE_DONE) )
    {
        return BPLANE_STATUS_NOT_ENABLED;
    }

    /* Loop over entire list */
    ptrConnectorNode = haliGenListGetNext (&ptrBplane->ConnectorsList);

    while(!haliGenListIsAfterLastNode (&ptrBplane->ConnectorsList, ptrConnectorNode))
    {
        /* Get the connector element */
        ptrConnector = haliGenListGetEntry (ptrConnectorNode, BPLANE_CONNECTOR, ListNode);

        if( ( StartLaneNum >= ptrConnector->StartLane) &&
            ( StartLaneNum < ( ptrConnector->StartLane + ptrConnector->ConnectorWidth ) )
          )
        {
            /* Wait here until the completion of any deferred backplane
             * probe function on this connector.
             * Slot number information is queried and must be available for PMG module to
             * create the synthetic DS ports with the backplane-reported Chassis PhysNum.
             * If probe already failed, we should not wait.
             */
            while ( (ptrConnector->State != BPLANE_STATE_PROBE_FAILED) &&
                    (ptrConnector->State != BPLANE_STATE_PROBE_DONE) &&
                    (ptrConnector->State != BPLANE_STATE_PROBE_SKIPPED) &&
                    !BPLANE_TIME_IS_EXCEEDED( ptrBplane->InitTimeStamp,
                                              haliOsGetTimeStamp(),
                                              BPLANE_PROBE_WAIT_TIME_SEC)
                  )
            {
                haliOsThreadSleep( BPLANE_PROBE_SLEEP_INTERVAL_MS);
            }

            if( (ptrConnector->BplaneType == BPLANE_TYPE_SKIP_PROBE) &&
                (ptrConnector->State == BPLANE_STATE_PROBE_SKIPPED) )
            {
                /* Probe is skipped due to skip-probe backplane type; do not log any error */
                return BPLANE_STATUS_NOT_ENABLED;
            }

            if( (ptrConnector->State != BPLANE_STATE_PROBE_DONE) &&
                (ptrConnector->State != BPLANE_STATE_PROBE_FAILED) )
            {
                ErrorPrintf((
                    "ERROR: PSL-%02d: Slot Info not available. Probing did not complete within %d seconds\n",
                    StartLaneNum,
                    BPLANE_PROBE_WAIT_TIME_SEC
                    ));
                /* ERROR: PSL-%02d: Slot Info not available. Probing did not complete within %d seconds */
                BPL_TRACE2_MACRO(
                    HALI_TRACE_SEVERITY_ERROR,
                    BPL_TRACE_STR_ERR_SLOT_INFO_UNAVAIL,
                    BPL_TRACE_MASK_GENERAL,
                    StartLaneNum,
                    BPLANE_PROBE_WAIT_TIME_SEC
                    );

                return BPLANE_STATUS_NOT_ENABLED;
            }

            if( ptrConnector->BplaneMonitorFunctions.PtrBplaneGetSlotInfo )
            {
                return ptrConnector->BplaneMonitorFunctions.PtrBplaneGetSlotInfo(
                                                                ptrConnector,
                                                                StartLaneNum,
                                                                PtrSlotInfo );
            }

            /* No slot info function provided, return */
            return BPLANE_STATUS_NOT_ENABLED;
        }

        /* Get next connector */
        ptrConnectorNode = haliGenListGetNext( ptrConnectorNode );
    }

    return BPLANE_STATUS_NOT_ENABLED;
}

/******************************************************************************
 *
 * @Name:           bplaneConvertStatusToMessage
 *
 * @Description:    Converts Backplane Status to human readable message strings
 *
 * @param           Status : Backpalne status code
 *
 * @return          Human readable status message string
 *
 *****************************************************************************/
char *bplaneConvertStatusToMessage( BPLANE_STATUS Status )
{
    char *stsMessage = NULL;
    switch ( Status )
    {
        case BPLANE_STATUS_SUCCESS:
            stsMessage = "Success";
            break;
        case BPLANE_STATUS_FAILED:
            stsMessage = "Failed";
            break;
        case BPLANE_STATUS_UNSUPPORTED:
            stsMessage = "Unsupported";
            break;
        case BPLANE_STATUS_NULL_PARAM:
            stsMessage = "Null Parameter";
            break;
        case BPLANE_STATUS_INVALID_LANE:
            stsMessage = "Invalid Lane";
            break;
        case BPLANE_STATUS_CONFIG_READ_FAIL:
            stsMessage = "Config Read Failed";
            break;
        case BPLANE_STATUS_SLAVE_NOT_RESPONDING:
            stsMessage = "ISTWI slave is not responding";
            break;
        case BPLANE_STATUS_MORE_WORK:
            stsMessage = "More Work Pending";
            break;
        case BPLANE_STATUS_NO_RESOURCE:
            stsMessage = "Resource allocation failed";
            break;
        case BPLANE_STATUS_PROBE_SCHEDULED:
            stsMessage = "Backplane Probe has been scheduled";
            break;
        case BPLANE_STATUS_NOT_ENABLED:
            stsMessage = "No supported backplane detected";
            break;
        case BPLANE_STATUS_IN_USE:
            stsMessage = "Backplane resource is in use";
            break;
        default:
            stsMessage = "Unknown Status";
            break;
       }

    return stsMessage;
}

/******************************************************************************
 *
 * @Name:           bplaneRefClockControl
 *
 * @Description: Enables or disables reference clock for a particular connector
 *
 * @param PtrConnector - switch DS stream connector
 * @param Enable - TRUE to enable clock, FALSE to disable clock
 *
 * @retval #BPLANE_STATUS_CONFIG_READ_FAIL - configuration failed, check XML
 * @retval #BPLANE_STATUS_SLAVE_NOT_RESPONDING - reference clock buffer
 *                                               I2C slave not responding
 * @retval #BPLANE_STATUS_NULL_PARAM - null parameter passed
 *
 *****************************************************************************/
BPLANE_STATUS bplaneRefClockControl(
                         PTR_BPLANE_CONNECTOR  PtrConnector,
                         BOOL Enable)
{
    U32                                counter = 0;
    U32                                haliIstwiHwTimeout;
    BPLANE_STATUS                      readStatus;
    HALI_ISTWI_ADDRESS                 haliIstwiAddress;
    HALI_ISTWI_STATUS                  haliIstwiStatus;
    PTR_BPLANE_ISTWI_ELEMENT           ptrIstwiElement;
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT ptrSidebandSignalElement;
    HALI_ISTWI_CHANNEL                 haliIstwiChannel;
    U8                                 numBytes = 2;
    U8                                 clkBufData[2];
    U8                                 clkCtrl[3] = {0,1,0};  // offset, numbyte, value
    U8                                 writeValue = 0; // to read from location 0, write 0 to be issued

    if (PtrConnector == NULL)
    {
        return BPLANE_STATUS_NULL_PARAM;
    }
    readStatus = BPLANE_STATUS_FAILED;

    /* Get the valid sideband structure used for communication with the BP Controller */
    ptrSidebandSignalElement =
        bplaneGetSidebandElementByType(
            &PtrConnector->SideBandSignalsList,
            BPLANE_SIDE_BAND_SIGNAL_CLOCK_BUFFER);

    if (ptrSidebandSignalElement == NULL)
    {
        /* ERROR: PSL-%02d: Unable to fetch Clock Buffer config. Check XML pages E01Ah/E01Bh */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_CLKBUF_CFG_FAIL,
            BPL_TRACE_MASK_GENERAL,
            PtrConnector->StartLane);

        return BPLANE_STATUS_CONFIG_READ_FAIL;
    }

    /* Extract ISTWI component for this sideband signal */
    ptrIstwiElement = ptrSidebandSignalElement->PtrIstwiElement;

    /* If ptrIstwiElement is NULL, clock buffer is not required for this platform */
    if (ptrIstwiElement == NULL)
    {
        return BPLANE_STATUS_SUCCESS;
    }

    if (!BPLANE_IS_VALID_ISTWI_ID(ptrIstwiElement->IstwiId))
    {
        /* ERROR: PSL-%02d: Invalid ISTWI ID in Clock buffer Configuration. Check XML pages E01Ah/E01Bh */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_CLKBUF_CFG_INVALID_ISTWI_ID,
            BPL_TRACE_MASK_GENERAL,
            PtrConnector->StartLane);

        return BPLANE_STATUS_CONFIG_READ_FAIL;
    }

    haliIstwiChannel = ptrIstwiElement->Channel;
    /* Get default hardware time out for the channel */
    haliIstwiHwTimeout = haliIstwiDefaultHwTimeout(haliIstwiChannel);

    /* Prepare HALI data structure for read transaction */
    haliIstwiAddress.Addr1.Bits.Address     = ptrIstwiElement->Address;
    haliIstwiAddress.Addr1.Bits.Direction   = BPLANE_ISTWI_READ_OPERATION;
    haliIstwiAddress.Addr2.Byte              = 0U;

    DebugPrintf((
        "iicr 0x%X %d %d\n",
        haliIstwiAddress.Addr1.Byte,
        haliIstwiChannel,
        numBytes));

    /*To read, first write offset from where to read then issue read */
    haliIstwiStatus = haliIstwiWriteReadSequence(haliIstwiChannel,
                                     haliIstwiAddress,
                                     &writeValue,
                                     sizeof(U8),
                                     &clkBufData[0],
                                     numBytes,
                                     HALI_OS_WAIT_FOREVER,
                                     haliIstwiHwTimeout);

    /* Prepare appropriate status for the caller */
    if (haliIstwiStatus != HALI_ISTWI_STATUS_SUCCESS)
    {
        if (haliIstwiStatus == HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE)
        {
            /* ERROR: PSL-%02d: Clock Buffer control operation failed. status %d */
            BPL_TRACE2_MACRO(
                HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_CLKBUF_CTRL_FAIL,
                BPL_TRACE_MASK_GENERAL,
                PtrConnector->StartLane,
                haliIstwiStatus);

            readStatus = BPLANE_STATUS_SLAVE_NOT_RESPONDING;
        }

        return readStatus;
    }

    DebugPrintf(("Data Read: "));
    for (counter = 0; counter < numBytes; ++counter)
    {
        DebugPrintf_Cont(("0x%02X ", clkBufData[counter]));
    }
    DebugPrintf_Cont(("\n\n"));

    /* Set the bit to enable clock, clear to disable clock for respective channel
     * Appropriate channel to connector mapping to be set in NVDATA
     */
    clkCtrl[2] = clkBufData[1];
    if( Enable )
    {
        clkCtrl[2] |= (U8)( 1 << ptrSidebandSignalElement->MuxChannel );
    }
    else
    {
        clkCtrl[2] &= ~( (U8)( 1 << ptrSidebandSignalElement->MuxChannel ) );
    }

    DebugPrintf((
        "RefClk Buffer Before = 0x%x After = 0x%x. ClkBuf @ %xh on ch %d\r\n",
        clkBufData[1], clkCtrl[2],
        ptrIstwiElement->Address, ptrIstwiElement->Channel));
    /* RefClk Buffer Before = 0x%x After = 0x%x. ClkBuf @ %xh on ch %d */
    BPL_TRACE4_MACRO(
        HALI_TRACE_SEVERITY_DEBUG,
        BPL_TRACE_STR_DBG_REFCLK,
        BPL_TRACE_MASK_GENERAL,
        clkBufData[1],
        clkCtrl[2],
        ptrIstwiElement->Address,
        ptrIstwiElement->Channel);

    /* Prepare HALI data structure for write transaction */
    haliIstwiAddress.Addr1.Bits.Address = ptrIstwiElement->Address;
    haliIstwiAddress.Addr1.Bits.Direction = BPLANE_ISTWI_WRITE_OPERATION;
    haliIstwiAddress.Addr2.Byte              = 0U;

    haliIstwiStatus = haliIstwiWrite(
                          haliIstwiChannel,
                          haliIstwiAddress,
                          &clkCtrl[0],
                          sizeof(clkCtrl),
                          HALI_OS_WAIT_FOREVER,
                          haliIstwiHwTimeout);

    /* Prepare appropriate status for the caller */
    if (haliIstwiStatus != HALI_ISTWI_STATUS_SUCCESS)
    {
        if (haliIstwiStatus == HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE)
        {
            /* ERROR: PSL-%02d: Clock Buffer control operation failed. status %d */
            BPL_TRACE2_MACRO(
                HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_CLKBUF_CTRL_FAIL,
                BPL_TRACE_MASK_GENERAL,
                PtrConnector->StartLane,
                haliIstwiStatus);

            readStatus = BPLANE_STATUS_SLAVE_NOT_RESPONDING;
        }

        return readStatus;
    }

    return BPLANE_STATUS_SUCCESS;
}

/******************************************************************************
 *
 * @Name:           bplaneFsmToState
 *
 * @Description:    Converts FSM function to human readable state name
 *
 * @param Fsmtab - finite state machine table map
 * @param Fsm - state function that need to be mapped
 *
 * @return Returns pointer to the state name
 *
 *****************************************************************************/
char *
bplaneFsmToState(
    PTR_BPL_FSM_TABLE Fsmtab,
    FPTR_BPL_FSM_FN Fsm
    )
{
    int i = 0;

    while (Fsmtab[i].Fsm)
    {
        if (Fsmtab[i].Fsm == Fsm)
        {
            return Fsmtab[i].State;
        }
        ++i;
    }

    return BPL_SM_INVALID_STATE;
}

/**
 *
 * @Name:   halCoreDumpBuildBackplaneInfoSection()
 *
 * @Description:  This is a worker function for the coredump generator. It will
 *                collect the necessary backplane info section of a coredump image
 *                and write it to persistent storage.
 *
 * @param  ImageOffset - The offset in the coredump image to the start of the
 *                       section.
 *
 * @return U32 - An updated coredump image offset which indicates the end of
 *               the section.
 *
 * @note The function does not populate the checksum for the section.
 *
 *****************************************************************************/
U32 bplaneBuildCoreDumpSection( U32 ImageOffset )
{
    PTR_HALI_COREDUMP_SECTION_BACKPLANE_INFO ptrBackplaneInfoCoreDump;
    HALI_COREDUMP_SECTION_HEADER sectionHeader;
    PTR_GEN_LIST_NODE ptrConnectorNode;
    PTR_BPLANE_CONNECTOR ptrConnector;
    PTR_BPLANE_INFO ptrBplane;
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT ptrSidebandSignalElement;
    U32 updatedImageOffset;
    U32 bpCoreDumpSecSz;
    U32 index;
    U32 coreDumpSize;

    /* Get pointer to backplane structure */
    ptrBplane = &gBplane;

    /*
     * Write the section header at the end as we need to compute the size.
     * So increment the offset by including the section header
     */
    updatedImageOffset = ImageOffset + sizeof(HALI_COREDUMP_SECTION_HEADER);

    ptrBackplaneInfoCoreDump = (PTR_HALI_COREDUMP_SECTION_BACKPLANE_INFO)haliCoreDumpBufferGet();

    /* Initialize core dump backplane info to all 0s */
    BPLANE_ZERO_MEMORY(ptrBackplaneInfoCoreDump, sizeof(HALI_COREDUMP_SECTION_BACKPLANE_INFO));

    ptrBackplaneInfoCoreDump->BpStatus.OverallStatus = ptrBplane->OverallStatus;

    /* Set initial size */
    coreDumpSize = SIZEOF_STRUCT_MEMBER(HALI_COREDUMP_SECTION_BACKPLANE_INFO, BpStatus);

    /* When backplane is not detected or failed, skip below section*/
    if ((ptrBplane->OverallStatus != BPLANE_STATE_NO_CONFIG) &&
        (ptrBplane->OverallStatus != BPLANE_STATE_CONFIG_READ_FAILED))
    {
        /* Loop over entire list */
        ptrConnectorNode = haliGenListGetNext (&ptrBplane->ConnectorsList);
        index = 0;
        while(!haliGenListIsAfterLastNode (&ptrBplane->ConnectorsList, ptrConnectorNode))
        {
            /* Get the connector element */
            ptrConnector = haliGenListGetEntry (ptrConnectorNode, BPLANE_CONNECTOR, ListNode);


            /* Get main backplane info for all backplane type */
            haliMemcpy(ptrBackplaneInfoCoreDump->BpConnector[index].Name, ptrConnector->PtrConnectorName, ptrConnector->ConnectorNameLen+1);
            ptrBackplaneInfoCoreDump->BpConnector[index].CommunicationMode = ptrConnector->CommunicationMode;
            ptrBackplaneInfoCoreDump->BpConnector[index].BplaneType = ptrConnector->BplaneType;
            ptrBackplaneInfoCoreDump->BpConnector[index].InterruptMode = ptrConnector->InterruptMode;
            ptrBackplaneInfoCoreDump->BpConnector[index].State = ptrConnector->State;
            ptrBackplaneInfoCoreDump->BpConnector[index].StartLane = ptrConnector->StartLane;
            ptrBackplaneInfoCoreDump->BpConnector[index].Flags = ptrConnector->Flags;
            ptrBackplaneInfoCoreDump->BpConnector[index].ConnectorWidth = ptrConnector->ConnectorWidth;

            ptrSidebandSignalElement = bplaneGetSidebandElementByType(
                                           &ptrConnector->SideBandSignalsList,
                                           BPLANE_SIDE_BAND_SIGNAL_PERST);
            if (ptrSidebandSignalElement == NULL)
            {
                /* No PERST sideband signal in connector config. Enter as invalid GPIO in coredump */
                ptrBackplaneInfoCoreDump->BpConnector[index].PerstGpioPin = HALI_GPIO_NONE;
            }
            else
            {
                ptrBackplaneInfoCoreDump->BpConnector[index].PerstGpioPin = ptrSidebandSignalElement->GPIOPinPos;
            }

            coreDumpSize += sizeof(HALI_COREDUMP_BACKPLANE_CONNECTORS);

            index++;

            /* Get next connector */
            ptrConnectorNode = haliGenListGetNext(ptrConnectorNode);
        }

        /* Update connector count */
        ptrBackplaneInfoCoreDump->BpStatus.ConnectorCount = index;
    }

    /* Write backplane info to the coredump image */
    oemCoreDumpSectionWriteHandler(HALI_COREDUMP_SECTIONTYPE_BACKPLANE_INFO,
                                   updatedImageOffset,
                                   (PU8)ptrBackplaneInfoCoreDump,
                                   coreDumpSize);

    updatedImageOffset += coreDumpSize;

    /* Compute the section size */
    bpCoreDumpSecSz = updatedImageOffset - ImageOffset;
    bpCoreDumpSecSz = ALIGN_BOUNDARY_P2(bpCoreDumpSecSz, sizeof(U32));
    updatedImageOffset = ImageOffset + bpCoreDumpSecSz;

    /* Build and write the section header */
    memset((void *)&sectionHeader, 0, sizeof(HALI_COREDUMP_SECTION_HEADER));

    sectionHeader.SectionType = HALI_COREDUMP_SECTIONTYPE_BACKPLANE_INFO;
    sectionHeader.Version = HALI_COREDUMP_SECTION_VERSION;
    sectionHeader.SectionLength = BYTES_TO_DWORDS(bpCoreDumpSecSz);

    /* We will fill in the checksum later but it is important that we do not clear any
     * bits in this field now so that if it is being stored in flash we can write the field
     * again after calculating the checksum without needing to erase flash.
     */
    sectionHeader.Checksum = 0xFF;

    /* Write the section header to the coredump image */
    oemCoreDumpSectionWriteHandler(HALI_COREDUMP_SECTIONTYPE_BACKPLANE_INFO,
                                    ImageOffset,
                                    (PU8)&sectionHeader,
                                    sizeof(HALI_COREDUMP_SECTION_HEADER));

    return updatedImageOffset;
}

/*************************************************************************************
 *
 * @Name:   bplaneGpioExpanderConfigure()
 *
 * @Description:  This function configure GPIO expander
 *
 * @param PtrSidebandSignalElement - Pointer to sideband signal element structure
 *
 * @retval BPLANE_STATUS_SUCCESS - GPIO expander configuration done successfully
 * @retval BPLANE_STATUS_FAILED - GPIO expander configuration failed
 *
 * @note    Function has multiple returns
 * @note    In the GPIO expander, each bit position of the configuration register
 *          is mapped to one IO pin and each bit configures the direction of the
 *          IO pin. if the bit is 1, it is output pin.else it is output pin.
 *
 *************************************************************************************/
BPLANE_STATUS
bplaneGpioExpanderConfigure(
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT PtrSidebandSignalElement)
{
    U8                                 writeData[GPIO_EXPANDER_WRITE_CONFIG_SIZE];
    U8                                 writeDataSize;
    U32                                haliIstwiHwTimeout;
    HALI_ISTWI_STATUS                  haliIstwiStatus;
    PTR_BPLANE_ISTWI_ELEMENT           ptrIstwiElement;
    HALI_ISTWI_ADDRESS                 haliIstwiAddress;

    ptrIstwiElement = PtrSidebandSignalElement->PtrIstwiElement;
    writeDataSize = 0;
    writeData[writeDataSize++]  = GPIO_EXPANDER_CONFIG_REGISTER;
    writeData[writeDataSize++]  = ptrIstwiElement->GPIODirection;

    /* Prepare max wait time for this transaction */
    haliIstwiHwTimeout = haliIstwiDefaultHwTimeout (ptrIstwiElement->Channel);

    /* Set the configuration register(0x03). If a bit in this register is set,
       the corresponding port pin is enabled as an input and if a bit in this
       register is cleared to 0, the corresponding port pin is enabled as an
       output
     */
    haliIstwiAddress.Addr1.Bits.Address   = ptrIstwiElement->Address;
    haliIstwiAddress.Addr1.Bits.Direction = BPLANE_ISTWI_WRITE_OPERATION;
    haliIstwiAddress.Addr2.Byte           = 0U;

    haliIstwiStatus = haliIstwiWrite (ptrIstwiElement->Channel,
                                      haliIstwiAddress,
                                      writeData,
                                      writeDataSize,
                                      HALI_OS_WAIT_FOREVER,
                                      haliIstwiHwTimeout
                                     );

    /* Log an error if ISTWI slave is not responding */
    if( haliIstwiStatus == HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE )
    {
        ErrorPrintf((
            "ERROR: Gpio Expander register access failed at %02Xh on channel %d \r\n",
            ptrIstwiElement->Address,
            ptrIstwiElement->Channel
            ));
        /* ERROR: Gpio Expander register access failed at %02Xh on channel %d */
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_ERR_EXP_GPIO_REG_ACCESS_FAILED,
            BPL_TRACE_MASK_GENERAL,
            ptrIstwiElement->Address,
            ptrIstwiElement->Channel
            );
        return BPLANE_STATUS_FAILED;
    }
    return BPLANE_STATUS_SUCCESS;
}

/*************************************************************************************
 *
 * @Name:   bplaneGpioExpanderDataOutput()
 *
 * @Description:  This function drives GPIO data through GPIO expander
 *
 * @param PtrSidebandSignalElement - Pointer to sideband signal element structure
 * @param PinOutputValue - GPIO data to be driven(LOW or HIGH)
 *
 * @retval BPLANE_STATUS_SUCCESS - GPIO data is driven successfully
 * @retval BPLANE_STATUS_FAILED - driving GPIO data is failed
 *
 * @note    Function has multiple returns
 * @note    MuxChannel field in the sideband signal element contain the information
 *          about the GPIO expander's IO pin mapped where output is driven through.
 *
 *************************************************************************************/
BPLANE_STATUS
bplaneGpioExpanderDataOutput(
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT PtrSidebandSignalElement,
    HALI_GPIO_SETTING PinOutputValue)
{
    U8                                 writeData[GPIO_EXPANDER_WRITE_CONFIG_SIZE];
    U8                                 writeDataSize;
    U8                                 readData;
    U8                                 readDataSize;
    U32                                haliIstwiHwTimeout;
    HALI_ISTWI_STATUS                  haliIstwiStatus;
    PTR_BPLANE_ISTWI_ELEMENT           ptrIstwiElement;
    HALI_ISTWI_ADDRESS                 haliIstwiAddress;

    ptrIstwiElement = PtrSidebandSignalElement->PtrIstwiElement;

    /* Prepare max wait time for this transaction */
    haliIstwiHwTimeout = haliIstwiDefaultHwTimeout (ptrIstwiElement->Channel);

    haliIstwiAddress.Addr1.Bits.Address   = ptrIstwiElement->Address;
    haliIstwiAddress.Addr1.Bits.Direction = BPLANE_ISTWI_READ_OPERATION;
    haliIstwiAddress.Addr2.Byte           = 0U;

    writeDataSize = 0;
    writeData[writeDataSize++] = GPIO_EXPANDER_OUTPUT_PORT_REGISTER;
    readDataSize = GPIO_EXPANDER_READ_CONFIG_SIZE;

    haliIstwiStatus = haliIstwiWriteReadSequence (ptrIstwiElement->Channel,
                                                  haliIstwiAddress,
                                                  writeData,
                                                  writeDataSize,
                                                  &readData,
                                                  readDataSize,
                                                  HALI_OS_WAIT_FOREVER,
                                                  haliIstwiHwTimeout
                                                  );

    /* Log an error if ISTWI slave is not responding */
    if( haliIstwiStatus == HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE )
    {
        ErrorPrintf((
            "ERROR: Gpio Expander register access failed at %02Xh on channel %d \r\n",
            ptrIstwiElement->Address,
            ptrIstwiElement->Channel
            ));
        /* ERROR: Gpio Expander register access failed at %02Xh on channel %d */
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_ERR_EXP_GPIO_REG_ACCESS_FAILED,
            BPL_TRACE_MASK_GENERAL,
            ptrIstwiElement->Address,
            ptrIstwiElement->Channel
            );
        return BPLANE_STATUS_FAILED;
    }

    haliIstwiAddress.Addr1.Bits.Address   = ptrIstwiElement->Address;
    haliIstwiAddress.Addr1.Bits.Direction = BPLANE_ISTWI_WRITE_OPERATION;
    haliIstwiAddress.Addr2.Byte           = 0U;

    writeDataSize = 0;
    writeData[writeDataSize++] = GPIO_EXPANDER_OUTPUT_PORT_REGISTER;

    if( PinOutputValue == HALI_GPIO_SET )
    {
        writeData[writeDataSize++] = (readData | (1 << PtrSidebandSignalElement->MuxChannel));
    }
    else
    {
        writeData[writeDataSize++] = (readData & (~(1 << PtrSidebandSignalElement->MuxChannel)));
    }

    haliIstwiStatus = haliIstwiWrite (ptrIstwiElement->Channel,
                                      haliIstwiAddress,
                                      writeData,
                                      writeDataSize,
                                      HALI_OS_WAIT_FOREVER,
                                      haliIstwiHwTimeout
                                      );

    /* Log an error if ISTWI slave is not responding */
    if( haliIstwiStatus == HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE )
    {
        ErrorPrintf((
            "ERROR: Gpio Expander register access failed at %02Xh on channel %d \r\n",
            ptrIstwiElement->Address,
            ptrIstwiElement->Channel
            ));
        /* ERROR: Gpio Expander register access failed at %02Xh on channel %d */
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_ERR_EXP_GPIO_REG_ACCESS_FAILED,
            BPL_TRACE_MASK_GENERAL,
            ptrIstwiElement->Address,
            ptrIstwiElement->Channel
            );
        return BPLANE_STATUS_FAILED;
    }

    return BPLANE_STATUS_SUCCESS;
}
