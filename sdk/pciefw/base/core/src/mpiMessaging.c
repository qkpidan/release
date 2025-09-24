/***************************************************************************
 *                                                                         *
 *  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  mpiMessaging.c
 *          Title:  MPI Messaging Thread Functions
 *     Programmer:  Mike Kopps
 *  Creation Date:  15 June 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------
 *  09/16/24  SL    DCSG01787068: Fixed the SCSI IO request corrupting pointer message after free.
 *  09/03/24  VPK   DCSG01744004: Added definitions for MPI management access
 *                                control support.
 *  02/27/24  VP    DCSG01665417: CSET DCSG01616052: Prevent host DMA for
 *                                SCSI response after FLR, MUR
 *  06/01/23  KB    DCSG01494059: Track mpi command and write into coredump
 *  12/12/22  JA    DCSG01379947: Validate MPI pointer before dereferencing
 *  11/17/22  KB    DCSG01363617: API updates for security code refactoring
 *  07/19/22  SS    DCSG01265919: Add debug traces for host diag buffer calls
 *  05/06/22  SR    DCSG01200494: Fix generation version in host diag buffer header.
 *  04/18/22  SR    DCSG01173756: Add callback function to release host diag buffer.
 *  04/06/22  PN    DCSG01141539: CSET DCSG01030956: Initialize new MPI2 fields.
 *                                Remove unsupported MPI2 funcion.
 *  02/04/22  JA    DCSG01132830: Added hali NO_EVENT status check in TM timeout logic
 *  01/25/22  AD    DCSG01121606: MPI thread to yield to other threads to avoid
 *                                starvation
 *  01/12/22  AD    DCSG01075653: Trigger the copy of previously stored traces
 *                                once the host diag buffer is registered
 *  10/25/21  AD    DCSG00920238: Enable host diagnostic buffer support in Atlas 2
 *  08/14/20  SR    DCSG00320610: Added a macro ATLAS2_CHECK_LATER to fix compilation
 *  04/25/20  JA    DCSG00118336: Change oemGetReportGeneralConfigDataPage to
 *                                oemGetEnclosureLogicalIdConfigPage
 *  12/19/19  SAN   PEXSW-1553: Report MPI "unsupported" messages accordingly
 *  11/25/19  HS    PEXSW-1529: Modifed the SCSI IO response to honor the
 *                  allocation length.
 *  10/14/19  VP    PEXSW-1458: Add trace to track oustanding MPI req & resp
 *  04/01/19  PS    PEXSW-1017: Fix Coverity CID 22349 Dereference after null check
 *                              CID 22405 Unused value
 *                              CID 22409 Uninitialized scalar variable
 *  03/05/19  HS    PEXSW-954: Store the skipcount in SCSI_CMD_DATA.
 *  01/31/19  PU    PEXSW-906: Initialize enclH in mpiPortEnable (compiler warning)
 *  10/10/18  PU    PEXSW-564: Replaced haliPCIeSysDma to haliPCIeSysDmaIocReq
 *  02/14/18  KAM   SCGCQ01593588: Fix population of EventDataLength field in event
 *                  replies to be in dwords (per MPI spec) rather than bytes.
 *  12/11/17  BP    SCGCQ01521381: Updated mpiInitIocInfoAutoPortEnable()
 *                  to query MPI config page 0.
 *  04/12/17  BP    SCGCQ01318556: Update fwTrace function calls.
 *  03/31/17  BP    SCGCQ01289320: Updated diag buff release process.
 *  12/09/16  BP    SCGCQ01213755: Replaced SAS_ADDRESS struct with U64.
 *  11/07/16  BP    SCGCQ01092266: Moved default Enclosure ID to
 *                  oemPlatformCallback.c
 *  09/13/16  BP    SCGCQ00897915: Added support for diagnostic buffers.
 *  06/28/16  BP    SCGCQ01091636: Improved error handling in port enable.
 *  06/16/16  BP    SCGCQ01002880: Updated to use haliFrameGetReplySize().
 *  06/07/16  KAM   SCGCQ01110325: Update mpiGetDirectAttachEnclInfo() for
 *                  default ELI address assignment and slot reporting.
 *  05/17/16  KAM   SCGCQ01088830: Fix DMA addressing issue due to bad Flags,
 *                  Fix Sense data address issue, remove MPI_SES_ENABLED,
 *                  refine LUN handling.
 *  05/11/16  KAM   SCGCQ00896527: Updates to support SCSI IO
 *  05/11/16  BP    SCGCQ01040143: Cleaned up config page retrieval.
 *  02/09/16  JTC   SCGCQ01029840: Added registration for FMU resets and processing
 *                  of those reset.
 *  12/14/15  JTC   SCGCQ00897913: Add Config Request, extend Event Notification
 *                  request handling, and add MPI Config initialization.
 *  12/11/15  JTC   SCGCQ00896528: Add SCSI Task Management.
 *  08/27/15  JTC   SCGCQ00896526: Add Port Facts, Port Enable, Event Notification
 *                  request handling and MPI Events for the SES
 *  06/15/15  MJK   SCGCQ00873310: Initial version
 *
 * Description
 * ------------
 *  This file contains top level management of the MPI messaging threads.
 *  Actual message handlers will be in a different file.
 *
 *-------------------------------------------------------------------------
 */

#include "haliApi.h"        /**< For using HALOS and haliMpi API */
#include "fwTraceDebug.h"   /**< For accessing trace print functionality */
#include "mpiMessaging.h"   /**< For function prototypes and module configuration. */
#include "mpiIocLogInfo.h"  /**< For IOCLogInfo defines. */
#include "mpiConfig.h"      /**< For function prototypes and module configuration. */
#include "scsiCmdHandler.h"
#include "scsiUnitAttention.h"

#if MPI_IO_LOOPBACK
#include "scsi3.h"
#endif

/* For now, just use data from the existing expander SDK pages. */
#define MPI_USE_EXPANDER_SDK_PAGES                      (1)
#define MPI_USE_CONTROLLER_PAGES                        (!MPI_USE_EXPANDER_SDK_PAGES)
#define MPI_USE_FAKE_CONSTANT_SAS_ADDRESSES             (0)

MPI_INFO gMpiInfo = {0};

/* Structure to hold MPI management access configurations. */
MPI_MGMT_ACCESS_CONFIGURATION gMpiMgmtAccessConfig;

/* Pointer to MPT debug structure to track MPT commands */
extern PTR_MPT_CMD_TRACK_ENTRY gPtrMptDbg;

/*
 * This array holds configuration data for active diagnostic buffers.
 * It is indexed by IOC number and buffer type. Though MPI 2.6 supports
 * MPI2_DIAG_BUF_TYPE_COUNT buffer types, Atlas support only
 * MPI2_DIAG_BUF_TYPE_TRACE buffer type. So, we are reserving memory for
 * only one buffer type
 */
static DIAG_BUFFER_CONFIGURATION sDiagBufferConfigs[HALI_MAX_IOC][1];

/**
 * @Name: mpiMessagingInit
 *
 * @Description: Initializes the MPI message handling threads, which process
 *              the MPI requests.  Each thread handles a single MPI Request
 *              until an MPI Reply or a reply descriptor is generated and sent
 *              back to the requestor. There is no way currently to terminate
 *              threads. Repeated calls to this function are not allowed if the
 *              previous call succeeded. This function will create as many
 *              threads as it can, up to the number provided as a parameter.  If
 *              a thread cannot be created, the function will stop attempting to
 *              create new threads.  It is the responsibility of the caller to
 *              deal with insufficient threads as it may be useful to allow the
 *              system to continue to function in this situation.  The caller is
 *              responsible for also checking conditions where 0 threads were
 *              created.
 *
 * @param NumThreads Maximum number of threads to kick off.
 * @param ThreadPriority Priority value for the threads to create.
 * @param ThreadPremptThresh Preemption threshold for the created threads.
 * @param ThreadStackSize Number of bytes to allocate for each thread's stack.
 *
 * @return U8 Number of threads which were actually allocated and started.  If
 *         0, no threads were started.
 *
 * @note This function must be called AFTER calling haliPCIeInit and receiving a
 *       successful return value.
 * @note There isn't much value in saving off the thread handle and stack
 *       pointer as these threads should never end or should never be ended by
 *       something else, so conserve memory and don't save them.
 * @note This function has multiple returns.
 */
U8 mpiMessagingInit( const U8  NumThreads,
                     const U32 ThreadPriority,
                     const U32 ThreadPremptThresh,
                     const U32 ThreadStackSize )
{
    U8 curThreadNum = 0;
    /* Don't go over the maximum number of allowable threads. */
    U8 numThreads = MIN(MPI_NUM_THREADS_MAX, NumThreads);
    U16 resetMask = ( 1 << HALI_PCIE_RESET_ADAPTER_RESET )
                  | ( 1 << HALI_PCIE_RESET_FUNCTION_LEVEL_RESET )
                  | ( 1 << HALI_PCIE_RESET_MSG_UNIT_RESET ) ;
    /* Need a temporary place to save the thread handles in case later memory allocations
     * fail, and the threads need to be deallocated.  Unfortunately, the numThreads can't be*
     * used even if it is a constant because it has to be calculated... */
    HALI_OS_HANDLE tempThreadHandles[MPI_NUM_THREADS_MAX] = { HALI_OS_INVALID_HANDLE };

    /* If this initialization routine is called a second time, then if in a release FW just
     * return the number of previously created threads.  Otherwise the caller will see 0
     * threads and may decide to fault when the MPI service is functional. */
    if ( gMpiInfo.NumThreads != 0)
    {
        haliAssert(0, FAULT_CODE_BUG);
        return ( gMpiInfo.NumThreads );
    }

    /* register for host diag buffer release whenever MUR is received */
    haliHostDiagBufferReleaseCallback(mpiHostDiagBufReleaseCallback);

    /* Register for all FMU resets. */
    if ( haliPcieFmuResetRegisterCallback(mpiResetCallback,
                                          HALI_LIST_MATCH_ANY,
                                          resetMask,
                                          HALI_LIST_PRIORITY_LOW) == FALSE )
    {
        numThreads = 0;
    }

    if (    numThreads != 0
        &&  mpiConfigInit()==MPI_CFG_STATUS_FAILURE )
    {
        numThreads = 0;
    }

    for ( curThreadNum = 0;
          curThreadNum < numThreads;
          curThreadNum++ )
    {
        void *ptrMessagingThreadStack           = NULL;
        HALI_OS_HANDLE mpiMessagingThreadHandle = HALI_OS_INVALID_HANDLE;

        /* Create the mpiMessagingThread and its stack */
        mpiMessagingThreadHandle = haliOSAllocateObject( HALI_MEMORY_ID_IMEM,
                                                         HALI_OS_THREAD );

        if ( HALI_OS_OBJ_ALLOC_SUCCESS(mpiMessagingThreadHandle) )
        {
            ptrMessagingThreadStack = haliMalloc( HALI_MEMORY_ID_IMEM,
                                                  ThreadStackSize );

            if ( ptrMessagingThreadStack != NULL )
            {
                HALI_OS_STATUS returnStatus;

                /* When the MPI message handling thread is created, haliOsThreadCreate function
                 *  allows to pass a parameter to the thread function when thread entry happens.
                 *  In MPI Messaging, there is really nothing of value to pass to the
                 *  thread, so pass in the thread number for tracking purposes. */
                returnStatus = haliOsThreadCreate( mpiMessagingThreadHandle,
                                                   MPI_MSG_HLR_THREAD_NAME,
                                                   mpiMessagingThread,
                                                   curThreadNum,
                                                   ptrMessagingThreadStack,
                                                   ThreadStackSize,
                                                   ThreadPriority,
                                                   ThreadPremptThresh,
                                                   0,
                                                   HALI_OS_AUTO_START_ENABLE );

                if ( returnStatus != HALI_OS_SUCCESS )
                {
                    /* Failed to create the thread, stop and clean up. */
                    haliFree( ptrMessagingThreadStack );
                    haliOsReleaseObject( mpiMessagingThreadHandle );
                    curThreadNum -= curThreadNum != 0;
                    break;
                }
                else
                {
                    /* Temporarily save off the thread handle incase the threads need
                     * to be destroyed due to a later initialization failure. */
                    tempThreadHandles[curThreadNum] = mpiMessagingThreadHandle;
                }
            }
            else
            {
                /* Failed to allocate the stack.  Stop, free the thread object, and return. */
                haliOsReleaseObject( mpiMessagingThreadHandle );
                curThreadNum -= curThreadNum != 0;
                break;
            }
        }
        else
        {
            /* Failed to allocate a thread object, stop now. */
            break;
        }
    }

    if ( curThreadNum != 0 )
    {
        /* Allocate memory for each thread and the TM thread event object. */
        gMpiInfo.PtrMpiThreadInfo = haliMalloc(HALI_MEMORY_ID_IMEM,
                                               curThreadNum * sizeof(*gMpiInfo.PtrMpiThreadInfo));
        if ( gMpiInfo.PtrMpiThreadInfo != NULL )
        {
            memset(gMpiInfo.PtrMpiThreadInfo, 0,
                   curThreadNum * sizeof(*gMpiInfo.PtrMpiThreadInfo));
            gMpiInfo.OsTmThreadEvent = haliOSAllocateObject( HALI_MEMORY_ID_IMEM,
                                                             HALI_OS_EVENT_GROUP);
            if ( HALI_OS_OBJ_ALLOC_SUCCESS(gMpiInfo.OsTmThreadEvent) )
            {
                HALI_OS_STATUS osStatus;
                osStatus = haliOsCreateEventGroup( gMpiInfo.OsTmThreadEvent,
                                                   "TM Thread Event" );
                /* Start unwinding... */
                if ( osStatus != HALI_OS_SUCCESS )
                {
                    haliOsReleaseObject(gMpiInfo.OsTmThreadEvent);
                    gMpiInfo.OsTmThreadEvent = HALI_OS_INVALID_HANDLE;
                }
            }
        }

        // Initialize the MPI management access control comfiguration.
        mpiMgmtAccessConfigInit();
    }

    /* The TM Thread Event doesn't exist if there are no threads or it failed earlier. */
    if ( HALI_OS_OBJ_ALLOC_SUCCESS(gMpiInfo.OsTmThreadEvent) == FALSE )
    {
        haliFree(gMpiInfo.PtrMpiThreadInfo);
        gMpiInfo.PtrMpiThreadInfo = NULL;
    }

    /* If the thread information allocation failed or was unwound, then need to clean up
     * the threads. */
    if (    gMpiInfo.PtrMpiThreadInfo == NULL
        &&  curThreadNum != 0 )
    {
        BOOL status;
        while ( curThreadNum-- )
        {
            HALI_OS_HANDLE threadHandle = tempThreadHandles[curThreadNum];
            if ( threadHandle != HALI_OS_INVALID_HANDLE )
            {
                HALI_OS_THREAD_STACK_PARAMS threadStackParams;
                status = haliOsGetThreadStackParams(threadHandle, &threadStackParams);
                if ( status == SUCCESS )
                {
                    (void)haliOsThreadDelete(threadHandle);
                    haliOsReleaseObject(threadHandle);
                    haliFree((void *)threadStackParams.ThreadStackStart);
                }
            }

            if ( curThreadNum == 0 )
            {
                break;
            }
        }
    }

    /* If no errors occurred, then read SAS IO Unit Page 0 and see if the
     * Auto-Port Enable feature is enabled.  If so, then kick of Port Enable
     * for each IOC. */
    if ( curThreadNum!=0 )
    {
        mpiInitIocInfoAutoPortEnable(haliMpiGetNumIocs());

#if MPI_IO_LOOPBACK
        gMpiInfo.LoopbackLevel = MPI_MSG_HDLR_LOOPBACK;
#endif
    }
    gMpiInfo.NumThreads = curThreadNum;

    /* "MPI Msg Req|Started %04x Threads\r\n" */
    FW_TRACE1_MACRO( HALI_TRACE_SEVERITY_INFO,
                     FW_TRACE_STR_MPI_MSG_THREAD_START,
                     FW_TRACE_MASK_GENERAL,
                     (NumThreads << 8) | curThreadNum );

    return( curThreadNum );
}


/**
 * @Name: mpiInitIocInfoAutoPortEnable()
 *
 * @Description: Initialize the IOC informational strucutures and perform
 *               Auto-Port Enable for all or a specific IOC.
 *
 * @param IocNum If less than the result of haliMpiGetNumIocs(), then function
 *               to perform the initialization and Auto-Port Enable for that
 *               IOC.  If equal to the result of haliMpiGetNumIocs(), then
 *               initialize for all IOCs.
 *
 */
void mpiInitIocInfoAutoPortEnable(const U32 IocNum)
{
    U32 iocNumIdx;
    U32 iocNumMin = IocNum == haliMpiGetNumIocs() ? 0 : IocNum;
    U32 iocNumMax = IocNum == haliMpiGetNumIocs() ? haliMpiGetNumIocs()-1 : IocNum;
    U8 phyEnabled = FALSE;
    U8 autoPortConfig = FALSE;
    U8 idx;

    if ( IocNum > haliMpiGetNumIocs() )
    {
        /* Should not be passing an IocNum larger than the total number. */
        haliAssert(0, FAULT_CODE_BUG );
    }

    {
#if MPI_VIRTUAL_PHY_ENABLED
        MPI_CFG_STATUS mpiCfgStatus;
        MPI2_CONFIG_PAGE_SASIOUNIT_0 sasIoUnit0 = {0};
        PTR_PAGE_IOC ptrPageIoc = (PTR_PAGE_IOC)&sasIoUnit0;
        U32 length = sizeof(sasIoUnit0);
        mpiCfgStatus = mpiConfig(0,                                    // IocNum
                                 MPI2_CONFIG_ACTION_PAGE_READ_CURRENT, // Action
                                 MPI2_CONFIG_EXTPAGETYPE_SAS_IO_UNIT,  // PageType
                                 0,                                    // PageNum
                                 0,                                    // PageAddress
                                 &length,                              // PtrLength
                                 ptrPageIoc);                          // PtrIocConfig
        if (    mpiCfgStatus == MPI_CFG_STATUS_SUCCESS
            &&  sasIoUnit0.NumPhys >= 1 )
        {
            phyEnabled = (sasIoUnit0.PhyData[0].PhyFlags &
                          MPI2_SASIOUNIT0_PHYFLAGS_PHY_DISABLED) == 0;
            autoPortConfig = (sasIoUnit0.PhyData[0].PortFlags &
                              MPI2_SASIOUNIT0_PORTFLAGS_AUTO_PORT_CONFIG) != 0;
        }
#else
        /* SES is enabled but no virtual PHY, then go ahead and kick off Port Enable. */
        phyEnabled = TRUE;
        autoPortConfig = TRUE;
#endif
    }

    /* Iterate through the selected IOC number(s), initializing the structure
     * and performing auto port enable */
    for (iocNumIdx = iocNumMin; iocNumIdx <= iocNumMax; iocNumIdx++)
    {
        for ( idx=0; idx < MPI2_EVENT_NOTIFY_EVENTMASK_WORDS; idx++ )
        {
            gMpiInfo.IocInfo[iocNumIdx].EventMasks[idx] = 0xFFFFFFFF;
        }
        gMpiInfo.IocInfo[iocNumIdx].Flags.u.Bits.AutoPortConfig = autoPortConfig;

        /* Port Enable is meaningless if the PHY is disabled in SAS IO Unit Page 0.
         *  So don't bother. */
        if ( phyEnabled == TRUE )
        {
            mpiPortEnable(iocNumIdx);
        }

        /* Initialize MPI request & response count */
        gMpiInfo.IocInfo[iocNumIdx].CmdRxCount = 0;
        gMpiInfo.IocInfo[iocNumIdx].CmdTxCount = 0;

        /* cache the SAS address of each IOC in little-endian format */
        mpiGetSasAddr(MPI_SES_DEV_HANDLE, iocNumIdx,  &(gMpiInfo.IocInfo[iocNumIdx].sasAddr));
        gMpiInfo.IocInfo[iocNumIdx].sasAddr.Field.High =
            SWAP_BYTES_IN_U32(gMpiInfo.IocInfo[iocNumIdx].sasAddr.Field.High);
        gMpiInfo.IocInfo[iocNumIdx].sasAddr.Field.Low =
            SWAP_BYTES_IN_U32(gMpiInfo.IocInfo[iocNumIdx].sasAddr.Field.Low);
    }
}


/**
 * @Name: mpiResetCallback
 *
 * @Description: This is the callback function registered to receive FMU resets,
 *             and pass this information on to an MPI thread.
 *
 * @param PtrCallbackData A pointer to a structure containing the relevant reset
 *                        information like the reset type and the IocNum.
 */
void mpiResetCallback(void * PtrCallbackData)
{
    /* Not much to do if it is NULL...  Also need to make sure nothing failed,
     * but the registration perservered. */
    if (    PtrCallbackData != NULL
        &&  gMpiInfo.NumThreads != 0)
    {
        PTR_HALI_PCIE_FMU_RESET_CALLBACK ptrResetCbData =
            (PTR_HALI_PCIE_FMU_RESET_CALLBACK)PtrCallbackData;
        const U32 iocNum = ptrResetCbData->IocNum;

        gMpiInfo.IocInfo[iocNum].Flags.u.Bits.ResetOccurred = TRUE;
    }
}


/**
 * @Name: mpiMessagingThread
 *
 * @Description: This is the main function for threads handling MPI messaging.
 *              This function requests a MPI request message from the HAL, and
 *              then passes it to be handled by the appropriate message handler
 *              function.  It then passes the reply back to the HAL to transmit
 *              the reply message back to the host.
 *
 * @param ThreadNum Initialization parameter for the thread.  Identifies the
 *                  thread number to allow print tracing if needed.
 *
 * @note Every request must be completed in the MPI thread that starts it. Not
 *       all have an MPI Reply Message; some just an MPI reply descriptor.
 */
void mpiMessagingThread( U32 ThreadNum )
{
    U32 replyLen;
    U32 iocNum;
    PTR_MSG_IOC ptrMsg;
    FMU_MID mid;
    PTR_MPI_THREAD_INFO ptrMpiThread = &(gMpiInfo.PtrMpiThreadInfo[ThreadNum]);

    /* Two threads with the same ThreadNum parameter should never be started. */
    if ( ptrMpiThread->BitFields.u.Bits.ThreadRunning == TRUE )
    {
        haliAssert(0, FAULT_CODE_BUG);
        return;
    }
    ptrMpiThread->BitFields.u.Bits.ThreadRunning = TRUE;

    while ( TRUE )
    {
        /* Retrieve a request message from the queue.  This will block the thread
         *  until a message is available. */
        haliMpiGetRequestMessage( &iocNum, &ptrMsg, &mid );
        if ( (ptrMsg == NULL) || (haliMpiIsLmidValid(mid) == FALSE) )
        {
            /* Bleh, the pointer was NULL or mid was incorrect
             * Move on unless in debug.
             */
            haliAssert(0, FAULT_CODE_BUG);
            continue;
        }

        ptrMpiThread->PtrMsg = ptrMsg;
        ptrMpiThread->BitFields.u.Bits.ProcessingReq = TRUE;

        if ( gMpiInfo.IocInfo[iocNum].Flags.u.Bits.ResetOccurred == TRUE )
        {
            gMpiInfo.IocInfo[iocNum].Flags.u.Bits.ResetOccurred = FALSE;
            mpiInitIocInfoAutoPortEnable(iocNum);
        }

        /* "Rx %8x: MPI Ioc %08x PtrMsg %08x Func|Mid %08x\r\n" */
        FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                         FW_TRACE_STR_MPI_MSG_RCVD,
                         FW_TRACE_MASK_GENERAL,
                         ++gMpiInfo.IocInfo[iocNum].CmdRxCount,
                         gMpiInfo.IocInfo[iocNum].sasAddr.Field.Low,
                         (U32)ptrMsg,
                         (ptrMsg->RequestHeader.Function << 16) | mid );

        /* Handle the request message based on its function code.  Every request
         * must be completed in the MPI thread that starts it.  Just not all have
         * an MPI Reply Message. */
        switch ( ptrMsg->RequestHeader.Function )
        {
            case MPI2_FUNCTION_SCSI_IO_REQUEST:
            {
                replyLen = mpiMsgHandlerScsiIo( iocNum, ptrMsg );
                break;
            }
            case MPI2_FUNCTION_CONFIG:
            {
                replyLen = mpiMsgHandlerConfig( iocNum, ptrMsg );
                break;
            }
            case MPI2_FUNCTION_SCSI_TASK_MGMT:
            {
                replyLen = mpiMsgHandlerTaskMgmt( iocNum, ptrMsg );
                break;
            }
            case MPI2_FUNCTION_IOC_FACTS:
            {
                /* The HAL is able to fill in most of the information for this message. */
                replyLen = haliMpiMsgHandlerIocFacts( iocNum, ptrMsg );

                /* Custom handling of fields can be inserted here. */
                break;
            }
            case MPI2_FUNCTION_IOC_INIT:
            {
                /* The HAL must initialize the hardware from on the values from
                 * this message. */
                replyLen = haliMpiMsgHandlerIocInit( iocNum, ptrMsg );
                break;
            }
            case MPI2_FUNCTION_PORT_FACTS:
            {
                replyLen = mpiMsgHandlerPortFacts( iocNum, ptrMsg );
                break;
            }
            case MPI2_FUNCTION_PORT_ENABLE:
            {
                replyLen = mpiMsgHandlerPortEnable( iocNum, ptrMsg );
                break;
            }
            case MPI2_FUNCTION_EVENT_NOTIFICATION:
            {
                replyLen = mpiMsgHandlerEventNotification( iocNum, ptrMsg );
                break;
            }
            case MPI2_FUNCTION_DIAG_BUFFER_POST:
            {
                replyLen = mpiMsgHandlerDiagBufPost( iocNum, ptrMsg );
                break;
            }
            case MPI2_FUNCTION_DIAG_RELEASE:
            {
                replyLen = mpiMsgHandlerDiagBufRelease( iocNum, ptrMsg );
                break;
            }
            default:
            {
                /* Report unsupported MPI messages to differentiate from unknown types */
                if ( (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_EVENT_ACK) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_FW_DOWNLOAD) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_TARGET_ASSIST) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_TARGET_STATUS_SEND) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_TARGET_MODE_ABORT) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_FW_UPLOAD) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_RAID_ACTION) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_RAID_SCSI_IO_PASSTHROUGH) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_TOOLBOX) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_SCSI_ENCLOSURE_PROCESSOR) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_SMP_PASSTHROUGH) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_SAS_IO_UNIT_CONTROL) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_IO_UNIT_CONTROL) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_SATA_PASSTHROUGH) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_TARGET_CMD_BUF_BASE_POST) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_TARGET_CMD_BUF_LIST_POST) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_RAID_ACCELERATOR) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_HOST_BASED_DISCOVERY_ACTION) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_PWR_MGMT_CONTROL) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_SEND_HOST_MESSAGE) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_NVME_ENCAPSULATED) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_MIN_PRODUCT_SPECIFIC) ||
                     (ptrMsg->RequestHeader.Function == MPI2_FUNCTION_MAX_PRODUCT_SPECIFIC) )
                {
                    /* "MPI: Message function %02Xh not supported (IOC=%02d MsgID=%04Xh)\r\n" */
                    FW_TRACE3_MACRO( HALI_TRACE_SEVERITY_WARNING,
                                     FW_TRACE_STR_MPI_MSG_UNSUPPORTED,
                                     FW_TRACE_MASK_GENERAL,
                                     ptrMsg->RequestHeader.Function, iocNum, mid );
                }
                else
                {
                    /* "MPI: Unknown message fn %02Xh not handled (IOC=%02d MsgID=%04Xh)\r\n" */
                    FW_TRACE3_MACRO( HALI_TRACE_SEVERITY_WARNING,
                                     FW_TRACE_STR_MPI_MSG_UNHANDLED,
                                     FW_TRACE_MASK_GENERAL,
                                     ptrMsg->RequestHeader.Function, iocNum, mid );
                }

                /* Set error IOC status */
                ptrMsg->DefaultReply.IOCStatus = MPI2_IOCSTATUS_INVALID_FUNCTION;

                /* Reply length is default reply frame size */
                replyLen = sizeof(MPI2_DEFAULT_REPLY);
                break;
            }
        } /* switch( ptrMsg->RequestHeader.Function ) */

        /* No reply to send here. */
        if ( replyLen != 0 )
        {
            /* Send the reply to the host. */
            haliMpiMsgReply( iocNum, mid, ptrMsg, replyLen );

            /* "Tx %8x: MPI Ioc %08x PtrMsg %08x Func|Mid %08x (MpiReply)\r\n" */
            FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                             FW_TRACE_STR_MPIIO_REPLY,
                             FW_TRACE_MASK_GENERAL,
                             ++gMpiInfo.IocInfo[iocNum].CmdTxCount,
                             gMpiInfo.IocInfo[iocNum].sasAddr.Field.Low,
                             (U32)ptrMsg,
                             (ptrMsg->RequestHeader.Function << 16) | mid );
                FW_TRACE0_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                 FW_TRACE_STR_DBG_BLANK_LINE,
                                 FW_TRACE_MASK_GENERAL );
        }

        /* Indicate that we just completed processing MPT request from host */
        gPtrMptDbg[mid].State = (U8)MPT_CMD_DBG_STATE_COMPLETED;

        /*
         * Few MPI commands, say read buffer to FLASH, may consume ~500ms. So
         * it's better to yield to other threads after executing every MPI
         * command to keep the MPI thread from consuming all the CPU cycles.
         */
        haliOsThreadRelinquish();

        /* Wipeout the current thread's state information for the next request. */
        memset(ptrMpiThread, 0, sizeof(*ptrMpiThread));

        /* Don't want to lose the fact that this thread is running. */
        ptrMpiThread->BitFields.u.Bits.ThreadRunning = TRUE;
    } /* while(TRUE) */
}


/**
 * @Name: mpiMsgHandlerPortFacts
 *
 * @Description: Fill in the Port Facts response to complete the request
 *
 * @param IocNum Function which posted the request to the IOC.
 * @param PtrMsg Pointer to the message containing the request.  The function
 *               will overwrite the request and place the reply in this message.
 *
 * @return U32 The length of the MPI Reply Frame in bytes.  0 means there is no
 *         reply frame for the caller to transmit.
 */
U32 mpiMsgHandlerPortFacts( const U32 IocNum, PTR_MSG_IOC PtrMsg )
{
    if ( PtrMsg->PortFacts.PortNumber > (MPI_NUMBER_PORTS - 1) )
    {
        /* ERROR, PortNumber too big */
        /* Send back reply with error status set */
        PtrMsg->PortFactsReply.IOCStatus = MPI2_IOCSTATUS_INVALID_FIELD;
        PtrMsg->PortFactsReply.IOCLogInfo = 0;
    }
    else
    {
        /* Leave the VP_ID of the response alone. */
        PtrMsg->PortFactsReply.IOCStatus            = MPI2_IOCSTATUS_SUCCESS;
        PtrMsg->PortFactsReply.IOCLogInfo           = 0;
        /* Virtual, not Physical SAS */
        PtrMsg->PortFactsReply.PortType             = MPI2_PORTFACTS_PORTTYPE_SAS_VIRTUAL;
        /* No target mode, so no Posted Command Buffers. */
        PtrMsg->PortFactsReply.MaxPostedCmdBuffers  = 0;

        /* Initialize the reserved locations in the IOC Facts reply structure */
        PtrMsg->PortFactsReply.Reserved4  = 0;
        PtrMsg->PortFactsReply.Reserved5  = 0;
        PtrMsg->PortFactsReply.Reserved6  = 0;
        PtrMsg->PortFactsReply.Reserved7  = 0;
    }
    return ( sizeof(MPI2_PORT_FACTS_REPLY) );
}


/**
 * @Name: mpiMsgHandlerPortEnable
 *
 * @Description: Process the MPI Port Enable request and start the MPI SAS
 *             Discovery for the driver to discover the devices being exposed
 *             through the MPI interface.  Specifically, the SES device inside
 *             of the FW needs to be exposed to the host so the host can use SES
 *             for device management.
 *
 * @param IocNum Function which posted the request to the IOC.
 * @param Mid Message ID of the request message.
 * @param PtrMsg Pointer to the message containing the request.  The function
 *               will overwrite the request and place the reply in this message.
 *
 * @return U32 The length of the MPI Reply Frame in bytes.  0 means there is no
 *         reply frame for the caller to transmit.
 */
U32 mpiMsgHandlerPortEnable( const U32 IocNum, PTR_MSG_IOC PtrMsg )
{
    HALI_PCIE_STATUS pcieStatus;

    /* This basic code will be useful if we ever have to be constrained
     * by the slot's power (PCIe Msg Set Slot Power).  Not enabling for now. */
#if 0
    /* Check Board Power Limits. Make sure it is less than allocated PCI Slot
     * Power. Else fail PE */
    if( iopCheckBoardPowerLimits() != ISTATUS_SUCCESS)
    {
        PtrMsg->PortEnableReply.Reserved2 = 0;
        PtrMsg->PortEnableReply.IOCLogInfo = 0;
        PtrMsg->PortEnableReply.IOCStatus = MPI2_IOCSTATUS_INSUFFICIENT_POWER;
    }
    else
#endif

    /* Check for a programmed SAS address. */
#if MPI_USE_EXPANDER_SDK_PAGES
/* Don't really need to do anything, as the SAS Address just exists. */
#endif

    /* Check whether the MPI management access configuration is No functionality. If yes,
     * do not do port enable. Just give success. */
    if( mpiCheckMgmtAccessControlFlag( IocNum, MPI_MGMT_ACCESS_CONFIG_NO_FUNCTIONALITY ) )
    {
        FW_TRACE2_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                         FW_TRACE_STR_MPI_ACCESS_NO_FUNCTIONALITY,
                         FW_TRACE_MASK_GENERAL,
                         IocNum, 2 );
        pcieStatus = HALI_PCIE_STATUS_SUCCESS;
    }
    else
    {
        pcieStatus = mpiPortEnable(IocNum);
    }

    /* Reply to the pending PortEnable message */
    PtrMsg->PortEnableReply.IOCLogInfo  = 0;
    PtrMsg->PortEnableReply.Reserved5   = 0;
    if ( pcieStatus == HALI_PCIE_STATUS_SUCCESS )
    {
        PtrMsg->PortEnableReply.IOCStatus = MPI2_IOCSTATUS_SUCCESS;
    }
    else
    {
        PtrMsg->PortEnableReply.IOCStatus = MPI2_IOCSTATUS_INTERNAL_ERROR;
    }

    return ( sizeof(MPI2_PORT_ENABLE_REPLY) );
}


/**
 * @Name: mpiGetDirectAttachEnclInfo
 *
 * @Description: Obtains the direct attach enclosure information (the controller
 *             itself)
 *
 * @param PtrStartSlot Pointer to save the starting slot number
 * @param PtrNumSlots Pointer to save the number of slots
 * @param PtrNumPhys Pointer to save the number of PHYs
 * @param PtrELI Pointer to save the ELI
 */
void mpiGetDirectAttachEnclInfo(PU8 PtrStartSlot,
                                PU8 PtrNumSlots,
                                PU8 PtrNumPhys,
                                PU64 PtrELI)
{
    U64 eli = {0};
#if MPI_USE_EXPANDER_SDK_PAGES
    HALI_MFG_CONFIG_ELI     enclLogicalId;

    /* The return value of this call isn't used because enclLogicalId is still
     * populated with a good default value if the page retrieval fails */
    (void)oemGetEnclosureLogicalIdConfigPage( &enclLogicalId, sizeof(enclLogicalId) );
    eli.Field.High = enclLogicalId.EnclosureLogicalId.Field.High;
    eli.Field.Low = enclLogicalId.EnclosureLogicalId.Field.Low;

#endif /* No need for a #else */

    /* Since we are just supporting one SES target we need to
     * indicate that we have a single slot.
     */
    if ( PtrStartSlot != NULL )
    {
        *PtrStartSlot = 0;
    }
    if ( PtrNumSlots != NULL )
    {
        *PtrNumSlots = 1;
    }
    if ( PtrELI != NULL )
    {
        PtrELI->Field.Low = eli.Field.Low;
        PtrELI->Field.High = eli.Field.High;
    }

    if ( PtrNumPhys != NULL )
    {
#if MPI_VIRTUAL_PHY_ENABLED
        *PtrNumPhys = 1;
#else
        *PtrNumPhys = 0;
#endif
    }
}


/**
 * @Name: mpiEventSendDiscEvent
 *
 * @Description: Transmits the required MPI Discovery Event
 *
 * @param IocNum The host interface the IOC must send the event to
 * @param Flags Flags controlling the progress of Discovery
 * @param ReasonCode The reason for the MPI Discovery Event
 *
 * @return The return status of the haliFrameAlloc() and haliMpiEventSend()
 *         calls
 */
HALI_PCIE_STATUS mpiEventSendDiscEvent(const U32 IocNum, U8 Flags, U8 ReasonCode)
{
    PTR_MSG_IOC ptrMsg;
    FMU_MID mid;
    HALI_PCIE_STATUS pcieStatus;

    pcieStatus = haliFrameAlloc(FMUI_SUBSYSTEM_IOP, &ptrMsg, &mid, TRUE);
    if ( pcieStatus == HALI_PCIE_STATUS_SUCCESS )
    {
        PTR_MPI2_EVENT_DATA_SAS_DISCOVERY ptrSasDisc;
        const U8 msgLength
            =   sizeof(MPI2_EVENT_NOTIFICATION_REPLY)
              + sizeof(MPI2_EVENT_DATA_SAS_DISCOVERY)
              - sizeof(ptrMsg->EventNotifyReply.EventData);

        memset(&(ptrMsg->EventNotifyReply), 0, sizeof(ptrMsg->EventNotifyReply));
        ptrMsg->EventNotifyReply.Function = MPI2_FUNCTION_EVENT_NOTIFICATION;
        /* VF_ID is IocNum in the MPI Frame. */
        ptrMsg->EventNotifyReply.VF_ID = IocNum;
        ptrMsg->EventNotifyReply.AckRequired = MPI2_EVENT_NOTIFICATION_ACK_NOT_REQUIRED;
        ptrMsg->EventNotifyReply.IOCStatus = MPI2_IOCSTATUS_SUCCESS;
        ptrMsg->EventNotifyReply.Event = MPI2_EVENT_SAS_DISCOVERY;
        ptrMsg->EventNotifyReply.EventDataLength =
            BYTES_TO_DWORDS(sizeof(MPI2_EVENT_DATA_SAS_DISCOVERY));

        ptrSasDisc = (PTR_MPI2_EVENT_DATA_SAS_DISCOVERY)
                     &(ptrMsg->EventNotifyReply.EventData[0]);
        ptrSasDisc->Flags = Flags;
        ptrSasDisc->ReasonCode = ReasonCode;
        /* Port 0, only one port */
        ptrSasDisc->PhysicalPort = 0;
        /* No real status. */
        ptrSasDisc->DiscoveryStatus = 0;

        pcieStatus = haliMpiEventSend(IocNum, mid, ptrMsg, msgLength);
    }
    return ( pcieStatus );
}


/**
 * @Name: mpiEventSendSasEnclDevChEvent
 *
 * @Description: Transmits the required MPI Events for Port Enable.
 *
 * @param IocNum The host interface the IOC must send the event to
 * @param StartSlot The starting slot of the enclosure changes
 * @param NumSlots The number of slots that have changed
 * @param PhyBits A bit map of the controller PHYs the enclosure is connected by
 * @param PtrELI Pointer to the Enclosure Logical ID of the enclosure
 * @param EnclH The Enclosure Handle of the enclosure
 *
 * @return The return status of the haliFrameAlloc() and haliMpiEventSend()
 *         calls
 */
HALI_PCIE_STATUS mpiEventSendSasEnclDevChEvent(const U32 IocNum, const U8 StartSlot,
                                               const U8 NumSlots, const U32 PhyBits,
                                               const PU64 PtrELI, const U16 EnclH)
{
    PTR_MSG_IOC ptrMsg;
    FMU_MID mid;
    HALI_PCIE_STATUS pcieStatus;

    pcieStatus = haliFrameAlloc(FMUI_SUBSYSTEM_IOP, &ptrMsg, &mid, TRUE);
    if ( pcieStatus == HALI_PCIE_STATUS_SUCCESS )
    {
        PTR_MPI2_EVENT_DATA_SAS_ENCL_DEV_STATUS_CHANGE ptrEnclDevStatCh;
        const U8 msgLength
            =   sizeof(MPI2_EVENT_NOTIFICATION_REPLY)
              + sizeof(MPI2_EVENT_DATA_SAS_ENCL_DEV_STATUS_CHANGE)
              - sizeof(ptrMsg->EventNotifyReply.EventData);

        memset(&(ptrMsg->EventNotifyReply), 0, sizeof(ptrMsg->EventNotifyReply));
        ptrMsg->EventNotifyReply.Function = MPI2_FUNCTION_EVENT_NOTIFICATION;
        /* VF_ID is IocNum in the MPI Frame. */
        ptrMsg->EventNotifyReply.VF_ID = IocNum;
        ptrMsg->EventNotifyReply.AckRequired = MPI2_EVENT_NOTIFICATION_ACK_NOT_REQUIRED;
        ptrMsg->EventNotifyReply.IOCStatus = MPI2_IOCSTATUS_SUCCESS;
        ptrMsg->EventNotifyReply.Event = MPI2_EVENT_SAS_ENCL_DEVICE_STATUS_CHANGE;
        ptrMsg->EventNotifyReply.EventDataLength =
            BYTES_TO_DWORDS(sizeof(MPI2_EVENT_DATA_SAS_ENCL_DEV_STATUS_CHANGE));

        ptrEnclDevStatCh = (PTR_MPI2_EVENT_DATA_SAS_ENCL_DEV_STATUS_CHANGE)
                            &(ptrMsg->EventNotifyReply.EventData[0]);
        ptrEnclDevStatCh->EnclosureHandle = EnclH;
        ptrEnclDevStatCh->ReasonCode = MPI2_EVENT_SAS_ENCL_RC_ADDED;
        ptrEnclDevStatCh->PhysicalPort = 0;
        ptrEnclDevStatCh->EnclosureLogicalID.Field.Low  = PtrELI->Field.Low;
        ptrEnclDevStatCh->EnclosureLogicalID.Field.High = PtrELI->Field.High;
        ptrEnclDevStatCh->NumSlots = NumSlots;
        ptrEnclDevStatCh->StartSlot = StartSlot;
        ptrEnclDevStatCh->PhyBits = PhyBits;

        pcieStatus = haliMpiEventSend(IocNum, mid, ptrMsg, msgLength);
    }
    return ( pcieStatus );
}


/**
 * @Name: mpiEventSendSasTopoChEvent
 *
 * @Description: Transmits the required MPI Events for Port Enable.
 *
 * @param IocNum The host interface the IOC must send the event to
 * @param PtrEventData The high level SAS Topology Change  Event data
 * @param PtrTopoChEntries A list of the entries that changed for the enclosure
 *                         and/or expander
 * @param NumEntries The number of PHY entries in the list of PHY change entries
 *                   (PtrTopoChEntries)
 *
 * @retval HALI_PCIE_STATUS_INVALID_PARAMETER if the NumEntries parameter was
 *         invalid
 * @return The return status of the haliFrameAlloc() and haliMpiEventSend()
 *         calls
 */
HALI_PCIE_STATUS mpiEventSendSasTopoChEvent(const U32 IocNum,
                PTR_MPI2_EVENT_DATA_SAS_TOPOLOGY_CHANGE_LIST PtrEventData,
                PTR_MPI2_EVENT_SAS_TOPO_PHY_ENTRY PtrTopoChEntries, U8 NumEntries)
{
    PTR_MSG_IOC ptrMsg;
    FMU_MID mid;
    HALI_PCIE_STATUS pcieStatus;
    const U16 msgLength
        =   sizeof(MPI2_EVENT_NOTIFICATION_REPLY)
          + sizeof(MPI2_EVENT_DATA_SAS_TOPOLOGY_CHANGE_LIST)
          - sizeof(ptrMsg->EventNotifyReply.EventData)
          + sizeof(MPI2_EVENT_SAS_TOPO_PHY_ENTRY) * (NumEntries - 1);

    if ( NumEntries == 0  ||  msgLength > haliFrameGetReplySize() )
    {
        pcieStatus = HALI_PCIE_STATUS_INVALID_PARAMETER;
    }
    else
    {
        pcieStatus = haliFrameAlloc(FMUI_SUBSYSTEM_IOP, &ptrMsg, &mid, TRUE);
        if ( pcieStatus == HALI_PCIE_STATUS_SUCCESS )
        {
            PTR_MPI2_EVENT_DATA_SAS_TOPOLOGY_CHANGE_LIST ptrTopoChList;

            memset(&(ptrMsg->EventNotifyReply), 0, sizeof(ptrMsg->EventNotifyReply));
            ptrMsg->EventNotifyReply.Function = MPI2_FUNCTION_EVENT_NOTIFICATION;
            /* VF_ID is IocNum in the MPI Frame. */
            ptrMsg->EventNotifyReply.VF_ID = IocNum;
            ptrMsg->EventNotifyReply.AckRequired = MPI2_EVENT_NOTIFICATION_ACK_NOT_REQUIRED;
            ptrMsg->EventNotifyReply.IOCStatus = MPI2_IOCSTATUS_SUCCESS;
            ptrMsg->EventNotifyReply.Event = MPI2_EVENT_SAS_TOPOLOGY_CHANGE_LIST;
            ptrMsg->EventNotifyReply.EventDataLength =
                BYTES_TO_DWORDS(sizeof(MPI2_EVENT_DATA_SAS_TOPOLOGY_CHANGE_LIST));

            ptrTopoChList = (PTR_MPI2_EVENT_DATA_SAS_TOPOLOGY_CHANGE_LIST)
                            &(ptrMsg->EventNotifyReply.EventData[0]);
            memcpy( ptrTopoChList,
                    PtrEventData,
                    sizeof(*PtrEventData) - sizeof(PtrEventData->PHY[0]) );

            memcpy( &(ptrTopoChList->PHY[0]),
                    PtrTopoChEntries,
                    sizeof(*PtrTopoChEntries)*NumEntries );

            pcieStatus = haliMpiEventSend(IocNum, mid, ptrMsg, msgLength);
        }
    }
    return ( pcieStatus );
}


/**
 * @Name: mpiPortEnable
 *
 * @Description: Transmits the required MPI Events for Port Enable.
 *
 * @param IocNum The host interface to which the IOC must send the event.
 *
 * @return Status of port enable (HALI_PCIE_STATUS_SUCCESS if successful).
 */
HALI_PCIE_STATUS mpiPortEnable( const U32 IocNum )
{
    HALI_PCIE_STATUS pcieStatus, startStatus;
    U8 startSlot = 0;
    U8 numSlots = 0;
    U8 numPhys = 0;
    U64 eli = {0};
    U16 enclH = 0;

    if ( IocNum >= haliMpiGetNumIocs() )
    {
        pcieStatus = HALI_PCIE_STATUS_INVALID_PARAMETER;
    }
    else
    {
        mpiGetDirectAttachEnclInfo(&startSlot, &numSlots, &numPhys, &eli);

        /* Send the Start SAS Discovery event so the MPI driver knows the MPT view of
         * the SAS Topology is going to change. */
        pcieStatus = mpiEventSendDiscEvent(IocNum,
                                           MPI2_EVENT_SAS_DISC_IN_PROGRESS,
                                           MPI2_EVENT_SAS_DISC_RC_STARTED);
    }
    startStatus = pcieStatus;

    if ( pcieStatus == HALI_PCIE_STATUS_SUCCESS )
    {
        /* Only one enclosure, which starts at EnclH 0x01. */
        enclH = MPI_DIRECT_ATTACH_ENCL_HANDLE;

#if MPI_VIRTUAL_PHY_ENABLED
        /* PHYs are only enabled when a Port Enable occurs. */
        gMpiInfo.IocInfo[IocNum].Flags.u.Bits.PhyEnabled = TRUE;
#endif
        /* Now let the host know there was a change in an enclosure. */
        pcieStatus = mpiEventSendSasEnclDevChEvent(IocNum, startSlot, numSlots,
                                                   0, &eli, enclH);
    }

    /* Now pass on the changes in the enclosure. */
    if ( pcieStatus == HALI_PCIE_STATUS_SUCCESS )
    {
        MPI2_EVENT_DATA_SAS_TOPOLOGY_CHANGE_LIST topoChList;
        MPI2_EVENT_SAS_TOPO_PHY_ENTRY  phyEntry;

        /* This is the top level event data. */
        topoChList.EnclosureHandle = enclH;
        /* No Expander */
        topoChList.ExpanderDevHandle = 0;
        /* Using Slot in place of Phy here.  Only one in the enclosure */
        topoChList.NumPhys = numSlots;
        /* Only one entry in the PHY entry list */
        topoChList.NumEntries = numSlots;
        /* The list starts at PHY 0 */
        topoChList.StartPhyNum = 0;
        /* No expander. */
        topoChList.ExpStatus = MPI2_EVENT_SAS_TOPO_ES_NO_EXPANDER;
        /* No port programming at the moment.  Don't see a lot of point when there is
         * only one port. */
        topoChList.PhysicalPort = 0;

        /* This is the entry within the event data. */
        phyEntry.AttachedDevHandle = MPI_SES_DEV_HANDLE;
        /* Lower nibble is previous link rate (enabled, but unknown),
         * and uppper nibble is current link rate (sort of 12Gbps on a virtual PHY) */
        phyEntry.LinkRate =
            (MPI2_EVENT_SAS_TOPO_LR_UNKNOWN_LINK_RATE << MPI2_EVENT_SAS_TOPO_LR_PREV_SHIFT)
            |  (MPI25_EVENT_SAS_TOPO_LR_RATE_12_0 << MPI2_EVENT_SAS_TOPO_LR_CURRENT_SHIFT);
        /* Added the device to the PHY. */
        phyEntry.PhyStatus = MPI2_EVENT_SAS_TOPO_ES_ADDED;

        pcieStatus = mpiEventSendSasTopoChEvent(IocNum, &topoChList, &phyEntry, 1);
    }

    /* Send the End SAS Discovery event so the MPI driver knows the MPT view of the SAS
     * Topology is done changing.  If the Start Discovery event was sent, then make
     * a best effort to send an End Discovery event so we don't leave the MPI driver
     * in a weird state. */
    if ( startStatus == HALI_PCIE_STATUS_SUCCESS )
    {
        HALI_PCIE_STATUS endStatus;
        endStatus = mpiEventSendDiscEvent(IocNum,
                                          MPI2_EVENT_SAS_DISC_DEVICE_CHANGE,
                                          MPI2_EVENT_SAS_DISC_RC_COMPLETED);
        /* Unless it already contains an error, update pcieStatus to the latest
         * status */
        if ( pcieStatus == HALI_PCIE_STATUS_SUCCESS )
        {
            pcieStatus = endStatus;
        }
    }

    if ( pcieStatus == HALI_PCIE_STATUS_SUCCESS )
    {
        gMpiInfo.IocInfo[IocNum].Flags.u.Bits.PortEnable = TRUE;
    }
    return pcieStatus;
}


/**
 * @Name: mpiMsgMatchTm
 *
 * @Description: Return whether a particular MPI request falls under the scope
 *             of a particular MPI Task Management Request.
 *
 * @param PtrMsg Pointer to the message containing the request to check.
 * @param PtrTm Pointer to the message containing the Task Management Request.
 *
 * @return BOOL, TRUE if a match of the TM's scope occurred, and FALSE
 *         otherwise.  A non-SCSI Task Management request passed in through the
 *         Task Management parameter will result in a FALSE return value.
 */
BOOL mpiMsgMatchTm( PTR_MSG_IOC PtrMsg,  MPI2_SCSI_TASK_MANAGE_REQUEST *PtrTm )
{
    BOOL match = FALSE;
    const FMU_MID mid = haliPtrMsg2Mid(PtrMsg);
    if (    PtrTm->Function == MPI2_FUNCTION_SCSI_TASK_MGMT
        &&  PtrTm->VF_ID == PtrMsg->RequestHeader.VF_ID )
    {
        /* MPI TM: TaskType %d Func | Mid2Abort %08x SMID %x PtrTm->DevHandle | PtrMsg->ScsiIo.DevHandle %08x\r\n" */
        FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                         FW_TRACE_STR_MPI_TASK_MGMT_FINDTAG,
                         FW_TRACE_MASK_GENERAL,
                         PtrTm->TaskType,
                         (PtrMsg->RequestHeader.Function << 16) | mid,
                         PtrTm->TaskMID,
                         (PtrTm->DevHandle << 16) | PtrMsg->ScsiIo.DevHandle
                         );

        /* Not support MPI SATA Passthrough as there are no SATA devices here.
         * So no need for a case that handles the MPI2_FUNCTION_SATA_PASSTHROUGH
         * Function. */
        if (    PtrMsg->RequestHeader.Function == MPI2_FUNCTION_SCSI_IO_REQUEST
            &&  PtrTm->DevHandle == PtrMsg->ScsiIo.DevHandle )
        {
            if (    (   PtrTm->TaskType == MPI2_SCSITASKMGMT_TASKTYPE_ABORT_TASK
                    ||  PtrTm->TaskType == MPI2_SCSITASKMGMT_TASKTYPE_QUERY_TASK )
                &&  PtrTm->TaskMID == mid )
            {
                match = TRUE;
            }
            else if ( PtrTm->TaskType == MPI2_SCSITASKMGMT_TASKTYPE_TARGET_RESET )
            {
                match = TRUE;
            }
            /* Abort Task Set and Clear Task Set are effectively the same because there
             * is only one I_T Nexus per host's set of SCSI devices. */
            else if (   (   PtrTm->TaskType == MPI2_SCSITASKMGMT_TASKTYPE_ABRT_TASK_SET
                        ||  PtrTm->TaskType == MPI2_SCSITASKMGMT_TASKTYPE_CLEAR_TASK_SET
                        ||  PtrTm->TaskType == MPI2_SCSITASKMGMT_TASKTYPE_LOGICAL_UNIT_RESET
                        ||  PtrTm->TaskType == MPI2_SCSITASKMGMT_TASKTYPE_QRY_TASK_SET )
                    &&  memcmp(PtrTm->LUN, PtrMsg->ScsiIo.LUN, sizeof(PtrTm->LUN)) == 0 )
            {
                match = TRUE;
            }
            /* No matches?  Then do nothing.  The TaskType should've already been
             * validated. Otherwise there just isn't a match. */

        }
        /* There doesn't seem to be a need right now to handle TM scoping.  A querying TM
         * will complete with no sleeping until the reply is sent so an aborting TM of higher
         * scope won't ever run into a querying TM. */
        /* else if ( PtrMsg->RequestHeader.Function == MPI2_FUNCTION_SCSI_TASK_MGMT ) */
    }
    return ( match );
}


/**
 * @Name: mpiMsgGetCurrentThreadNum
 *
 * @Description: Return which thread number the current MPI thread is.
 *
 * @param PtrMsg Pointer to the message containing the request the thread is
 *               currently processing.
 *
 * @return U8 The thread number of the MPI thread. MPI_THREAD_NUM_INVALID_THREAD
 *         is for when none were found.
 */
U8 mpiMsgGetCurrentThreadNum(PTR_MSG_IOC PtrMsg)
{
    U8 idx;
    for ( idx = 0; idx < gMpiInfo.NumThreads; idx++ )
    {
        if (    gMpiInfo.PtrMpiThreadInfo[idx].BitFields.u.Bits.ProcessingReq == TRUE
            &&  gMpiInfo.PtrMpiThreadInfo[idx].PtrMsg == PtrMsg )
        {
            return ( idx );
        }
    }
    haliAssert( 0, FAULT_CODE_BUG );
    return ( MPI_THREAD_NUM_INVALID_THREAD );
}


/**
 * @Name: mpiMsgHandlerTaskMgmt
 *
 * @Description: Processes an MPI SCSI Task Management and performs the
 *             specified task type.
 *
 * @param IocNum Function which posted the request to the IOC.
 * @param PtrMsg Pointer to the message containing the request.  The function
 *               will overwrite the request and place the reply in this message.
 *
 * @return U32 The length of the MPI Reply Frame in bytes.  0 means there is no
 *         reply frame for the caller to transmit.
 *
 * @note This function has multiple return points.
 */
U32 mpiMsgHandlerTaskMgmt( const U32 IocNum, PTR_MSG_IOC PtrMsg )
{
    const U32 devH = PtrMsg->TaskMgmt.DevHandle;
    U8 doesTmAbort = FALSE;
    U8 tmThread = MPI_THREAD_NUM_INVALID_THREAD;
    U8 nothingToDo = FALSE;

    /* Trace the TM information */
    /* FW_TRACE_STR_SCSI_TM_1                       "SCSI: TM(0x00-0x0F) = 0x%08x 0x%08x 0x%08x 0x%08x\r\n" */
     FW_TRACE4_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                     FW_TRACE_STR_SCSI_TM_1,
                     FW_TRACE_MASK_GENERAL,
                     SWAP_BYTES_IN_U32(*((PU32)&PtrMsg->TaskMgmt + 0)),
                     SWAP_BYTES_IN_U32(*((PU32)&PtrMsg->TaskMgmt + 1)),
                     SWAP_BYTES_IN_U32(*((PU32)&PtrMsg->TaskMgmt + 2)),
                     SWAP_BYTES_IN_U32(*((PU32)&PtrMsg->TaskMgmt + 3)));

    /* FW_TRACE_STR_SCSI_TM_2                       "SCSI: TM(0x10, 0x30) = 0x%08x 0x%08x\r\n" */
     FW_TRACE2_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                     FW_TRACE_STR_SCSI_TM_2,
                     FW_TRACE_MASK_GENERAL,
                     SWAP_BYTES_IN_U32(*((PU32)&PtrMsg->TaskMgmt + 4)),
                     SWAP_BYTES_IN_U32(*((PU32)&PtrMsg->TaskMgmt + 12))
                     );


    /* For some reason if the DevH is invalid, then IT FW completes the TM successfully.
     * Do the same if the PHY is disabled, i.e. neither DevH exists, there are no IOs
     * to abort, or Port Enable has not occurred. */
    if (    devH == PLI_DEV_INVALID_HANDLE
        ||  devH > MPI_DEV_HANDLE_MAX_NUMBER
#if MPI_VIRTUAL_PHY_ENABLED
        ||  gMpiInfo.IocInfo[IocNum].Flags.u.Bits.PhyEnabled == FALSE
#endif
        ||  gMpiInfo.IocInfo[IocNum].Flags.u.Bits.PortEnable == FALSE )
    {
        nothingToDo = TRUE;
        /* Complete the TM successfully, no I/Os terminated */
        PtrMsg->TaskMgmtReply.ResponseCode     = MPI2_SCSITASKMGMT_RSP_TM_SUCCEEDED;
        PtrMsg->TaskMgmtReply.IOCStatus        = MPI2_IOCSTATUS_SUCCESS;
        PtrMsg->TaskMgmtReply.IOCLogInfo       = 0;
    }
    else
    {
        switch (PtrMsg->TaskMgmt.TaskType)
        {
            case MPI2_SCSITASKMGMT_TASKTYPE_ABORT_TASK:
            case MPI2_SCSITASKMGMT_TASKTYPE_ABRT_TASK_SET:
            case MPI2_SCSITASKMGMT_TASKTYPE_TARGET_RESET:
            case MPI2_SCSITASKMGMT_TASKTYPE_LOGICAL_UNIT_RESET:
            case MPI2_SCSITASKMGMT_TASKTYPE_CLEAR_TASK_SET:
            {
                doesTmAbort = TRUE;
                break;
            }
            case MPI2_SCSITASKMGMT_TASKTYPE_QUERY_TASK:
            case MPI2_SCSITASKMGMT_TASKTYPE_CLR_ACA:
            case MPI2_SCSITASKMGMT_TASKTYPE_QRY_TASK_SET:
            case MPI2_SCSITASKMGMT_TASKTYPE_QRY_ASYNC_EVENT:
            {
                break;
            }
            default:
            {
                nothingToDo = TRUE;
                /* Complete the TM, no I/Os terminated */
                PtrMsg->TaskMgmtReply.ResponseCode = MPI2_SCSITASKMGMT_RSP_TM_NOT_SUPPORTED;
                PtrMsg->TaskMgmtReply.IOCStatus    = MPI2_IOCSTATUS_INVALID_FIELD;
                PtrMsg->TaskMgmtReply.IOCLogInfo   = 0;
            }
        }
    }
    /* Convert LMID to SMID.  The HAL can be requested to do it for us.
     * The HAL knows most things. */
    if (    nothingToDo == FALSE
        &&  (   PtrMsg->TaskMgmt.TaskType == MPI2_SCSITASKMGMT_TASKTYPE_ABORT_TASK
            ||  PtrMsg->TaskMgmt.TaskType == MPI2_SCSITASKMGMT_TASKTYPE_QUERY_TASK ) )
    {
        const U16 smid = haliSMID2LMID(IocNum, PtrMsg->TaskMgmt.TaskMID);
        if ( smid != IOPI_INVALID_MID )
        {
            PtrMsg->TaskMgmt.TaskMID = smid;
            /* Don't need to save the LMID off.  It isn't used anywhere else. */
        }
        else
        {
            nothingToDo = TRUE;
            /* Complete the TM, no I/Os terminated */
            PtrMsg->TaskMgmtReply.ResponseCode = MPI2_SCSITASKMGMT_RSP_TM_NOT_SUPPORTED;
            PtrMsg->TaskMgmtReply.IOCStatus    = MPI2_IOCSTATUS_INVALID_FIELD;
            PtrMsg->TaskMgmtReply.IOCLogInfo   = 0;
        }
    }
    if ( nothingToDo == TRUE )
    {
        PtrMsg->TaskMgmtReply.TerminationCount = 0;
        return ( sizeof(MPI2_SCSI_TASK_MANAGE_REPLY) );
    }

    /*
     * End of request sanitation and status of the PHYs and DevHs.
     */

    tmThread = mpiMsgGetCurrentThreadNum(PtrMsg);
    if ( tmThread != MPI_THREAD_NUM_INVALID_THREAD )
    {
        /*
         * TO-DO:  Need a method to obtain whether a unit attention is in use.
         *         Used to be able to use haliSspTCheckUnitAttention().
         *         Until then there will be no unit attention data returned. */
        if ( PtrMsg->TaskMgmt.TaskType == MPI2_SCSITASKMGMT_TASKTYPE_QRY_ASYNC_EVENT )
        {
            PtrMsg->TaskMgmtReply.ResponseCode = MPI2_SCSITASKMGMT_RSP_TM_COMPLETE;

            PtrMsg->TaskMgmtReply.IOCStatus        = MPI2_IOCSTATUS_SUCCESS;
            PtrMsg->TaskMgmtReply.IOCLogInfo       = 0;
            PtrMsg->TaskMgmtReply.TerminationCount = 0;
            /* Send success if there is a unit attention. */
            //PtrMsg->TaskMgmtReply.ResponseCode = MPI2_SCSITASKMGMT_RSP_TM_SUCCESS;
        }
        /* The expander never supported a Clear ACA. */
        else if ( PtrMsg->TaskMgmt.TaskType == MPI2_SCSITASKMGMT_TASKTYPE_CLR_ACA )
        {
            PtrMsg->TaskMgmtReply.ResponseCode = MPI2_SCSITASKMGMT_RSP_TM_NOT_SUPPORTED;
            PtrMsg->TaskMgmtReply.IOCStatus        = MPI2_IOCSTATUS_SUCCESS;
            PtrMsg->TaskMgmtReply.IOCLogInfo       = 0;
            PtrMsg->TaskMgmtReply.TerminationCount = 0;
        }
        /* All others are queries about IOs or aborting IOs. */
        else
        {
            U8 idx;
            U8 queryMatchFound = FALSE;
            PTR_MPI_THREAD_INFO ptrMpiThread = &(gMpiInfo.PtrMpiThreadInfo[0]);

            /* Try to find a match */
            for ( idx = 0; idx < gMpiInfo.NumThreads; idx++, ptrMpiThread++ )
            {
                /* Sanity check, as the thread info structure is memset to 0 at init time */
                if( ptrMpiThread->PtrMsg != NULL )
                {
                    if (mpiMsgMatchTm(ptrMpiThread->PtrMsg, &(PtrMsg->TaskMgmt)) == TRUE)
                    {
                        /* If the TM aborts and the IO is not yet aborted, only then try to abort
                         * the IO. */
                        if (    doesTmAbort == TRUE
                            &&  ptrMpiThread->BitFields.u.Bits.ReqAborted == FALSE )
                        {
                            /* Counts for the number of IOs to abort. */
                            gMpiInfo.PtrMpiThreadInfo[tmThread].BitFields.u.Bits.AbortingReqCount++;

                            ptrMpiThread->BitFields.u.Bits.AbortingThread = tmThread;
                            ptrMpiThread->BitFields.u.Bits.ReqAborted = TRUE;

                            /* "MPI TM: Abort Requested. Thread-IO:TM %x TMMid %x AbortingReqCount %d (IO mid=%x)\r\n" */
                            FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                 FW_TRACE_STR_MPI_TASK_MGMT_ABRT_REQ,
                                 FW_TRACE_MASK_GENERAL,
                                 ((idx << WORD_LENGTH) | tmThread), haliPtrMsg2Mid(PtrMsg),
                                 gMpiInfo.PtrMpiThreadInfo[tmThread].BitFields.u.Bits.AbortingReqCount,
                                 haliPtrMsg2Mid(ptrMpiThread->PtrMsg)
                                 );
                        }
                        /* Break out if there only one IO must match to complete the querying TM. */
                        if (    PtrMsg->TaskMgmt.TaskType == MPI2_SCSITASKMGMT_TASKTYPE_QUERY_TASK
                            ||  PtrMsg->TaskMgmt.TaskType == MPI2_SCSITASKMGMT_TASKTYPE_QRY_TASK_SET )
                        {
                            /* Previously set to complete assuming the IO was not available
                             * until found. */
                            queryMatchFound = TRUE;
                            PtrMsg->TaskMgmtReply.ResponseCode = MPI2_SCSITASKMGMT_RSP_TM_SUCCEEDED;
                            break;
                        }
                        else if ( PtrMsg->TaskMgmt.TaskType == MPI2_SCSITASKMGMT_TASKTYPE_ABORT_TASK )
                        {
                            break;
                        }
                        /*
                         * TO-DO:
                         * !!!!!!!!! Need to pass a Unit Attention for a Specific Initiator
                         *           for a SCSI3_ASC_POWER_ON_OR_BUS_RESET!!!!!!!!!!!!!!!!!
                         *           This was done using haliSspTSetUnitAttention(), but that
                         *           will not exist anymore.
                         */
#if 0
                        else if (   PtrTm->TaskType == MPI2_SCSITASKMGMT_TASKTYPE_TARGET_RESET
                                ||  PtrTm->TaskType == MPI2_SCSITASKMGMT_TASKTYPE_LOGICAL_UNIT_RESET )
                        {
                        }
#endif
                    }
                }
            }

            /* Done with the request information.  Populate the response.  The logic below
             * will change this data as the TM processing completes. */
            PtrMsg->TaskMgmtReply.IOCStatus        = MPI2_IOCSTATUS_SUCCESS;
            PtrMsg->TaskMgmtReply.IOCLogInfo       = 0;
            PtrMsg->TaskMgmtReply.TerminationCount = 0;

            /* If a querying TM did not find a match, or it is any other TM, then just set the
             * ResponseCode to complete.  The below logic will override as necessary. */
            if ( queryMatchFound == FALSE )
            {
                PtrMsg->TaskMgmtReply.ResponseCode     = MPI2_SCSITASKMGMT_RSP_TM_COMPLETE;
            }

            /* An aborting TM found at least one IO in its scope.
             * Then wait until all marked requests that are oustanding have completed before
             * sending the response. */
            if (    doesTmAbort == TRUE
                &&  gMpiInfo.PtrMpiThreadInfo[tmThread].BitFields.u.Bits.AbortingReqCount != 0 )
            {
                HALI_OS_STATUS osStatus;
                U32 flags = 0;

                /* Don't forget to save the count. */
                PtrMsg->TaskMgmtReply.TerminationCount =
                    gMpiInfo.PtrMpiThreadInfo[tmThread].BitFields.u.Bits.AbortingReqCount;
                /* Wait for the working threads to set the event bit.  Clear the flag as well. */
                osStatus = haliOsEventFlagsGet(gMpiInfo.OsTmThreadEvent,
                                               (U32)(1 << tmThread),
                                               HALI_OS_ALL_CLEAR,
                                               &flags,
                                               TIME_US_TO_TICKS( MPI_TASK_MANAGEMENT_TIMEOUT_MICROSEC ) );
                /* If a timeout occured and the aborting request count was not reduced to 0, then
                 * the TM timed out. */
                if (    ( (osStatus == HALI_OS_WAIT_ABORTED) || (osStatus == HALI_OS_NO_EVENTS) )
                    &&  gMpiInfo.PtrMpiThreadInfo[tmThread].BitFields.u.Bits.AbortingReqCount != 0 )
                {
                    PtrMsg->TaskMgmtReply.IOCStatus = MPI2_IOCSTATUS_SCSI_TASK_MGMT_FAILED;
                    /* Adjust the termination count as not all IOs were successfully terminated. */
                    PtrMsg->TaskMgmtReply.TerminationCount -=
                        gMpiInfo.PtrMpiThreadInfo[tmThread].BitFields.u.Bits.AbortingReqCount;

                    /* "MPI TM: timed out. Status %x TmThread %x AbortReqCnt %x\r\n" */
                    FW_TRACE3_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                     FW_TRACE_STR_MPI_TASK_MGMT_TIMEDOUT,
                                     FW_TRACE_MASK_GENERAL,
                                     osStatus,
                                     &gMpiInfo.PtrMpiThreadInfo[tmThread],
                                     gMpiInfo.PtrMpiThreadInfo[tmThread].BitFields.u.Bits.AbortingReqCount
                                     );
                }
                else if ( ( flags & (1 << tmThread) ) != 0 )
                {
                    /* In the controller, a TM that aborts normally  */
                    PtrMsg->TaskMgmtReply.IOCStatus =
                        MPI2_IOCSTATUS_SUCCESS | MPI2_IOCSTATUS_FLAG_LOG_INFO_AVAILABLE;
                    PtrMsg->TaskMgmtReply.IOCLogInfo =
                        IOC_LOGINFO_PREFIX_PL | PL_LOGINFO_CODE_IO_EXECUTED;

                    /* MPI TM: Success. EventFlag %x PtrMsg %08x AbortReqCnt %x (mid = %x)\r\n" */
                    FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                     FW_TRACE_STR_MPI_TASK_MGMT_SUCCESS,
                                     FW_TRACE_MASK_GENERAL,
                                     flags,
                                     ptrMpiThread->PtrMsg,
                                     gMpiInfo.PtrMpiThreadInfo[tmThread].BitFields.u.Bits.AbortingReqCount,
                                     haliPtrMsg2Mid(ptrMpiThread->PtrMsg)
                                     );
                }
                /* This covers all other failures (non-successful OS status).  If it somehow covers
                 * the successful OS status, then we have a contradiction. */
                else
                {
                    /* MPI TM: Failure Status %x EventFlag %x TmThread %x AbortReqCnt %x\r\n" */
                    FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_INFO,
                                     FW_TRACE_STR_MPI_TASK_MGMT_FAIL,
                                     FW_TRACE_MASK_GENERAL,
                                     osStatus,
                                     flags,
                                     tmThread,
                                     gMpiInfo.PtrMpiThreadInfo[tmThread].BitFields.u.Bits.AbortingReqCount
                                     );

                    haliAssert(0, FAULT_CODE_BUG);
                    PtrMsg->TaskMgmtReply.IOCStatus        = MPI2_IOCSTATUS_INTERNAL_ERROR;
                    PtrMsg->TaskMgmtReply.ResponseCode     = MPI2_SCSITASKMGMT_RSP_TM_FAILED;
                    PtrMsg->TaskMgmtReply.IOCLogInfo       = 0;
                    PtrMsg->TaskMgmtReply.TerminationCount = 0;
                }
            }
            /* If an aborting TM gets here and does not have any IOs to abort, then it is because
             * an earlier TM is taking care of those.  Just complete the TM successfully. */

            /* A querying TM with a match will set the ResponseCode to success. Otherwise the
             * complete ResponseCode will be used. */

            /* All other TMs just complete. */
        }
    }
    /* Something bad happened with the TM and the thread.  Complete the TM, no I/Os terminated. */
    else
    {
        PtrMsg->TaskMgmtReply.IOCStatus        = MPI2_IOCSTATUS_INTERNAL_ERROR;
        PtrMsg->TaskMgmtReply.ResponseCode     = MPI2_SCSITASKMGMT_RSP_TM_FAILED;
        PtrMsg->TaskMgmtReply.IOCLogInfo       = 0;
        PtrMsg->TaskMgmtReply.TerminationCount = 0;
    }

    /* "MPI TM: TaskMgmtReply IOCStatus %x ResponseCode %x IOCLogInfo %x TerminationCount %x\r\n" */
     FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                      FW_TRACE_STR_MPI_TASK_MGMT_REPLY,
                      FW_TRACE_MASK_GENERAL,
                      PtrMsg->TaskMgmtReply.IOCStatus,
                      PtrMsg->TaskMgmtReply.ResponseCode,
                      PtrMsg->TaskMgmtReply.IOCLogInfo,
                      PtrMsg->TaskMgmtReply.TerminationCount
                      );

    return ( sizeof(MPI2_SCSI_TASK_MANAGE_REPLY) );
}


#if MPI_IO_LOOPBACK
/**
 * @Name: mpiMsgScsiIoLoopback
 *
 * @Description: Processes an MPI SCSI IO for basic loopback testing
 *
 * @param IocNum Function which posted the request to the IOC.
 * @param Mid Message ID of the request message.
 * @param PtrMsg Pointer to the message containing the request.  The function
 *               will overwrite the request and place the reply in this message.
 */
U32 mpiMsgScsiIoLoopback(U32 IocNum, U32 Mid, PTR_MSG_IOC PtrMsg)
{
    U32 dmaSize;
    U64 sysAddr;
    struct SCSI_RW10_CDB *ptrCDB;
    U32 replyLen;
    U32 lba;
    U32 blocks;
    MPI25_SGE_IO_UNION * ptrSge;

    /* 144 bytes of Inquiry Data returned from lsiutil */
    static U8  inquiryData[] = {
        0x00, 0x00, 0x03, 0x12, 0x8b, 0x00, 0x30, 0x0a, 0x53, 0x45, 0x41, 0x47, 0x41, 0x54, 0x45, 0x20, /* 0 SEAGATE       */
        0x53, 0x54, 0x39, 0x33, 0x36, 0x37, 0x30, 0x31, 0x53, 0x53, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, /* ST936701SS      */
        0x42, 0x38, 0x33, 0x44, 0x33, 0x4c, 0x43, 0x30, 0x30, 0x50, 0x33, 0x47, 0x00, 0x00, 0x00, 0x00, /* B83D3LC00P3G    */
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, /*                 */
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, /*                 */
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, /*                 */
        0x30, 0x30, 0x34, 0x20, 0x53, 0x65, 0x61, 0x67, 0x61, 0x74, 0x65, 0x20, 0x41, 0x6c, 0x6c, 0x20, /* 004 Seagate All */
        0x72, 0x69, 0x67, 0x68, 0x74, 0x73, 0x20, 0x72, 0x65, 0x73, 0x65, 0x72, 0x76, 0x65, 0x64, 0x20  /* rights reserved */
    };

    if ( gMpiInfo.LoopbackLevel == MPI_MSG_HDLR_LOOPBACK )
    {
        /* Only supporting only IEEE-64 SGE for SCSI IOs */
        ptrSge = (PTR_MPI25_SGE_IO_UNION)((U32)PtrMsg + PtrMsg->ScsiIo.SGLOffset0 * 4);
        dmaSize = MIN(MPI_MSG_LOOPBACK_BUFFERSIZE,ptrSge->IeeeSimple.Length);

        sysAddr.Field.High = PtrMsg->ScsiIo.SGL.IeeeSimple.Address.Field.High;
        sysAddr.Field.Low  = PtrMsg->ScsiIo.SGL.IeeeSimple.Address.Field.Low;
        ptrCDB = (struct SCSI_RW10_CDB *)&PtrMsg->ScsiIo.CDB.CDB32[0];

        /* if this is a SCSIIO write, DMA something to the buffer */
        switch (PtrMsg->ScsiIo.CDB.CDB32[0])
        {
            case CMD_Read10:
            case CMD_Write10:
            {
                /* assume this is a read or write and pre-calc some parameters */
                lba = (U32)ptrCDB->BigEndianLBA[3]
                      + ((U32)ptrCDB->BigEndianLBA[2] << 8)
                      + ((U32)ptrCDB->BigEndianLBA[1] << 16)
                      + ((U32)ptrCDB->BigEndianLBA[0] << 24);
                blocks = (U32)ptrCDB->BigEndianBlockCount[1]
                         + ((U32)ptrCDB->BigEndianBlockCount[0] << 8);
                /* Set up success reply */
                *(U32 *)&PtrMsg->ScsiIoReply.SCSIStatus = 0;

                /* If we decide we want to pseudo DMA larger amounts of data this will
                 * need to be changed.
                 */
                if (    (lba+blocks) >= (MPI_MSG_LOOPBACK_BUFFERSIZE/512)
                    ||  dmaSize != (blocks*512) )
                {
                    /* BAAAAD driver, send bad status */
                    PtrMsg->ScsiIoReply.IOCStatus = MPI2_IOCSTATUS_INVALID_FIELD;
                }
                break;
            }
            case CMD_ReadCapacity:
            {
                SCSI_READ_CAP_DATA_t *ptrCapacity;

                /* Use CDB area for DMA */
                ptrCapacity = (SCSI_READ_CAP_DATA_t *)ptrCDB;
                ptrCapacity->MaxLBA = SWAP_BYTES_IN_U32(MPI_MSG_LOOPBACK_BUFFERSIZE / 512 - 1);
                ptrCapacity->BlockBytes = SWAP_BYTES_IN_U32(512);
                /* Set up success reply */
                *(U32 *)&PtrMsg->ScsiIoReply.SCSIStatus = 0;

                if (dmaSize == sizeof(*ptrCapacity))
                {
                    haliPCIeSysDmaIocReq(IocNum,
                                         dmaSize,
                                         HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST,
                                         sysAddr,
                                         (void *)ptrCapacity);
                    PtrMsg->ScsiIoReply.IOCStatus  = MPI2_IOCSTATUS_SUCCESS;
                }
                else
                {
                    /* BAAAAD driver, send bad status */
                    PtrMsg->ScsiIoReply.IOCStatus = MPI2_IOCSTATUS_INVALID_FIELD;
                }
                break;
            }
            case CMD_Inquiry:
            {
                HALI_PCIE_STATUS pcieStatus;
                dmaSize = MIN(sizeof(inquiryData),dmaSize);
                pcieStatus = haliPCIeSysDmaIocReq(IocNum,
                                                  dmaSize,
                                                  HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST,
                                                  sysAddr,
                                                  (void *)inquiryData);
                PtrMsg->ScsiIoReply.SCSIStatus = 0;
                PtrMsg->ScsiIoReply.SCSIState  = 0;
                /* Set up success reply */
                if ( pcieStatus == HALI_PCIE_STATUS_SUCCESS )
                {
                    PtrMsg->ScsiIoReply.IOCStatus  = MPI2_IOCSTATUS_SUCCESS;
                }
                else
                {
                    PtrMsg->ScsiIoReply.IOCStatus  = MPI2_IOCSTATUS_INTERNAL_ERROR;
                    dmaSize = 0;
                }
                break;
            }
            case CMD_ReportLuns:
            {
                SCSI_LUN_REPORT_t reportLuns;
                HALI_PCIE_STATUS pcieStatus;

                reportLuns.LunListLength = SWAP_BYTES_IN_U32(8);
                reportLuns.Reserved = 0;
                memset(&reportLuns.LunInfo[0],0,sizeof(reportLuns.LunInfo));
                dmaSize = MIN(sizeof(reportLuns),dmaSize);

                pcieStatus = haliPCIeSysDmaIocReq(IocNum,
                                                  dmaSize,
                                                  HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST,
                                                  sysAddr,
                                                  (void *)&reportLuns);
                /* Set up success reply */
                PtrMsg->ScsiIoReply.SCSIStatus = 0;
                PtrMsg->ScsiIoReply.SCSIState  = 0;
                if ( pcieStatus == HALI_PCIE_STATUS_SUCCESS )
                {
                    PtrMsg->ScsiIoReply.IOCStatus  = MPI2_IOCSTATUS_SUCCESS;
                }
                else
                {
                    PtrMsg->ScsiIoReply.IOCStatus  = MPI2_IOCSTATUS_INTERNAL_ERROR;
                    dmaSize = 0;
                }
                break;
            }
            case CMD_TestUnitReady:
            default:
            {
                /* Set up success reply */
                PtrMsg->ScsiIoReply.SCSIStatus = 0;
                PtrMsg->ScsiIoReply.SCSIState  = 0;
                PtrMsg->ScsiIoReply.IOCStatus  = MPI2_IOCSTATUS_SUCCESS;
                break;
            }
        }

        /* Create a successful address reply so that we test more hardware */
        PtrMsg->ScsiIoReply.VF_ID = IocNum;
        PtrMsg->ScsiIoReply.TransferCount = dmaSize;
        PtrMsg->ScsiIoReply.SenseCount = 0;
        PtrMsg->ScsiIoReply.ResponseInfo = 0;
        PtrMsg->ScsiIoReply.TaskTag = Mid;
        PtrMsg->ScsiIoReply.BidirectionalTransferCount = 0;
        PtrMsg->ScsiIoReply.IOCLogInfo = 0;
        PtrMsg->ScsiIoReply.Reserved1 = 0;
        PtrMsg->ScsiIoReply.Reserved2 = 0;
        PtrMsg->ScsiIoReply.Reserved3 = 0;
        replyLen = sizeof(MPI2_SCSI_IO_REPLY);
        haliMpiScsiIoSuccess(IocNum, Mid, PtrMsg, Mid);
    }
    else /* gMpiInfo.LoopbackLevel == MPI_MSG_HDRL_LOOPBACK_NO_DMA*/
    {
        /* This couldn't have been aborted as it never went to sleep. */
        haliMpiScsiIoSuccess(IocNum, Mid, PtrMsg, Mid);
        replyLen = 0;
    }
    return ( replyLen );
}
#endif /* MPI_IO_LOOPBACK */


#if MPI_VALIDATE_SCSIO_MSG
/**
 * @Name: mpiScsiIoValidateSGL
 *
 * @Description: Validates an MPI SCSI IO request's SGEs and performs an MPT
 *             fault if a failure occurs.  Otherwise the request continues with
 *             processing.
 *
 * @param PtrMsg Pointer to the message containing the request
 *
 */
void mpiScsiIoValidateSGL(PTR_MSG_IOC PtrMsg)
{
    PTR_MPI25_IEEE_SGE_CHAIN64 ptrChain;
    PTR_MPI25_SGE_IO_UNION     ptrSge;
    PU32 ptrFrame;
    PU32 ptrNextFrame;
    U32  numChains = 0;
    U32  numChainElements = 0;
    U32  done = FALSE;
    /* VF_ID is IocNum in the MPI Frame. */
    U32  iocNum =  PtrMsg->ScsiIo.VF_ID;

    /* Get pointer to first SGE */
    ptrSge = (PTR_MPI25_SGE_IO_UNION)((U32)PtrMsg + PtrMsg->ScsiIo.SGLOffset0 * sizeof(U32));

    if (PtrMsg->ScsiIo.DataLength == 0)
    {
        /* If no data, then ChainOffset should be zero */
        if (PtrMsg->ScsiIo.ChainOffset != 0)
        {
            haliPCIeFmuFault(IocNum, IFAULT_IOP_SCSIO_MSG_INVALID_CHAIN_OFF_1);
        }
        /* no more checking to do */
        return;
    }

    /* Look through chains as defined via ChainOffset */
    if ( PtrMsg->RequestHeader.ChainOffset != 0 )
    {
        U32 mid;

        /* Get pointer to 1st chain element */
        ptrChain = (PTR_MPI25_IEEE_SGE_CHAIN64)((U32)PtrMsg +
                                                (U32)(PtrMsg->ScsiIo.ChainOffset << 2));

        /* Get pointer to chained frame */
        ptrFrame = (PU32)ptrChain->Address.Low;

        /*
         * Note: Only validate chains, main MID verified in request handler
         */
        /* Verify that this is the correct MID */
        mid = iopPtrMsg2Mid( (PTR_MSG_IOC)ptrFrame );

        if (gPtrIocVars[iocNum].SysIfQueues.
                PtrRequestFreeFifo[gPtrIocVars[iocNum].NextReqFreeConsIx] != mid)
        {
            haliPCIeFmuFault(IocNum, IFAULT_IOP_MID_OUT_OF_RANGE_FREE_FRAME_1);
        }
        gPtrIocVars[iocNum].NextReqFreeConsIx++;
        if (gPtrIocVars[iocNum].NextReqFreeConsIx >= gIopRuntimeConfig.ReqFifoSize[iocNum])
        {
            gPtrIocVars[iocNum].NextReqFreeConsIx = 0;
        }

        while ( ptrFrame!=NULL )
        {
            numChains++;

            /* Check Chain Element, MUST be Chain Type, Local */
            if ( ((U32)ptrChain->Flags &
                     ((U32)MPI2_IEEE_SGE_FLAGS_ELEMENT_TYPE_MASK | (U32)MPI2_IEEE_SGE_FLAGS_ADDR_MASK))
                != ((U32)MPI2_IEEE_SGE_FLAGS_CHAIN_ELEMENT | (U32)MPI2_IEEE_SGE_FLAGS_IOCPLB_ADDR) )
            {
                haliPCIeFmuFault(IocNum, IFAULT_IOP_SCSIO_MSG_INVALID_CHAIN1);
            }

            if ( ptrChain->NextChainOffset!=0 )
            {
                /* Chain to yet another frame */
                ptrChain = (PTR_MPI25_IEEE_SGE_CHAIN64)((U32)ptrFrame +
                                                        (U32)(ptrChain->NextChainOffset << 2));

                /* Start of the next chain frame */
                ptrNextFrame = (PU32)ptrChain->Address.Low;

                mid = haliPtrMsg2Mid( (PTR_MSG_IOC)ptrNextFrame );

                if ( gPtrIocVars[iocNum].SysIfQueues.
                        PtrRequestFreeFifo[gPtrIocVars[iocNum].NextReqFreeConsIx] != mid )
                {
                    haliPCIeFmuFault(IocNum, IFAULT_IOP_MID_OUT_OF_RANGE_FREE_FRAME_2);
                }
                gPtrIocVars[iocNum].NextReqFreeConsIx++;
                if (gPtrIocVars[iocNum].NextReqFreeConsIx >=
                        gIopRuntimeConfig.ReqFifoSize[iocNum])
                {
                    gPtrIocVars[iocNum].NextReqFreeConsIx = 0;
                }
            }
            else
            {
                ptrNextFrame = NULL;
            }

            ptrFrame = ptrNextFrame;
        }
    }

    /* Now, scan through SGL */
    while ( done==FALSE )
    {
        /* Check for chain element */
        if ( (ptrSge->IeeeChain.Flags & MPI2_IEEE_SGE_FLAGS_ELEMENT_TYPE_MASK)
                == MPI2_IEEE_SGE_FLAGS_CHAIN_ELEMENT )
        {
            numChainElements++;

            /* Check Chain Element, MUST be Chain Type, Local */
            if ( ((U32)ptrChain->Flags &
                        ((U32)MPI2_IEEE_SGE_FLAGS_ELEMENT_TYPE_MASK | (U32)MPI2_IEEE_SGE_FLAGS_ADDR_MASK))
                 != ((U32)MPI2_IEEE_SGE_FLAGS_CHAIN_ELEMENT | (U32)MPI2_IEEE_SGE_FLAGS_IOCPLB_ADDR) )
            {
                haliPCIeFmuFault(IocNum, IFAULT_IOP_SCSIO_MSG_INVALID_CHAIN3);
                return;
            }

            /* Skip to chain 64-bit Chain SGE */
            ptrSge = (PTR_MPI25_SGE_IO_UNION)(ptrSge->IeeeChain.Address.Low);
        }
        else
        {
            /* See if done */
            if ( (ptrSge->IeeeSimple.Flags) & MPI25_IEEE_SGE_FLAGS_END_OF_LIST )
            {
                done = TRUE;
            }

            if ( (ptrSge->IeeeSimple.Flags & MPI2_IEEE_SGE_FLAGS_ELEMENT_TYPE_MASK)
                    != MPI2_IEEE_SGE_FLAGS_SIMPLE_ELEMENT )
            {
                haliPCIeFmuFault(IocNum, IFAULT_IOP_SCSIO_MSG_INVALID_ELEM_TYPE);
                return;
            }

            if ( (ptrSge->IeeeSimple.Flags & MPI2_IEEE_SGE_FLAGS_ADDR_MASK)
                    == MPI2_IEEE_SGE_FLAGS_IOCPLB_ADDR )
            {
                haliPCIeFmuFault(IocNum, IFAULT_IOP_SCSIO_MSG_INVALID_LOCAL_ADDR);
                return;
            }

            /* Skip SGE */
            ptrSge = (MPI25_SGE_IO_UNION *)((PU32)ptrSge + 4);
        }
    }

    /* Check number chains found via both methods agree */
    if (numChains != numChainElements)
    {
        haliPCIeFmuFault(IocNum, IFAULT_IOP_SCSIO_MSG_INVALID_NUM_CHAINS);
    }
}
#endif /* MPI_VALIDATE_SCSIO_MSG */


#if MPI_VALIDATE_SCSIO_MSG
/**
 * @Name: mpiScsiIoMsgValidator
 *
 * @Description: Validates an MPI SCSI IO request and the SGE.  Performs an
 *             MPT Fault if there is a problem with the request.
 *
 * @param PtrMsg Pointer to the message containing the request
 *
 */
void mpiScsiIoMsgValidator(PTR_MSG_IOC PtrMsg)
{
    /* VF_ID is IocNum in the MPI Frame. */
    U32  iocNum =  PtrMsg->ScsiIo.VF_ID;
    /* Check CDBLength */
    if ( (PtrMsg->ScsiIo.IoFlags & MPI2_SCSIIO_IOFLAGS_CDBLENGTH_MASK) == 0 )
    {
        haliPCIeFmuFault(iocNum, IFAULT_IOP_SCSIO_MSG_INVALID_CDB_LEN);
    }

#if !FPGA
    /* Right now we need to accept both PLB-NTA & System Address Spaces on the FPGA */
    /* Check MsgFlags */
    if (    PtrMsg->ScsiIo.MsgFlags != MPI2_SCSIIO_MSGFLAGS_SYSTEM_SENSE_ADDR
        &&  PtrMsg->ScsiIo.MsgFlags != MPI2_SCSIIO_MSGFLAGS_IOCPLBNTA_SENSE_ADDR )
    {
        haliPCIeFmuFault(iocNum, IFAULT_IOP_SCSIO_MSG_INVALID_MSGFLAGS);
    }
#endif

    mpiScsiIoValidateSGL(PtrMsg);
}
#endif /* MPI_VALIDATE_SCSIO_MSG */


/**
 * @Name: mpiMsgHandlerScsiIo
 *
 * @Description: Passes an MPI SCSI IO to the proper subsystem, and returns the
 *             proper error if rejected by the subsystem.
 *
 * @param IocNum Function which posted the request to the IOC.
 * @param PtrMsg Pointer to the message containing the request.  The function
 *               will overwrite the request and place the reply in this message.
 *
 * @return U32 The length of the MPI Reply Frame in bytes.  0 means there is no
 *         reply frame for the caller to transmit.
 *
 * @note This function *must* complete with transmitting either an MPI SCSI IO
 *       Reply Descriptor for a successful IO or an MPI SCSI IO Error Reply.
 *       Anything that is called must be done processing the request.  It cannot
 *       simply submit the request to a queue and complete it later without
 *       forcing this function to sleep until the request is complete.
 */
U32 mpiMsgHandlerScsiIo( const U32 IocNum, PTR_MSG_IOC PtrMsg )
{
    BOOL sendErrorResp = FALSE;
    U32 replyLen = 0;
    const U8 threadNum = mpiMsgGetCurrentThreadNum(PtrMsg);
    PTR_MPI_THREAD_INFO ptrMpiThread = &(gMpiInfo.PtrMpiThreadInfo[threadNum]);
    SCSI_CMD_DATA scsiCmdData;
    U8 cdbLen;
    PTR_SCSI_SINGLE_LEVEL_LUN ptrLun;

#if MPI_VALIDATE_SCSIO_MSG
    mpiScsiIoMsgValidator(PtrMsg);
#endif /* MPI_VALIDATE_SCSIO_MSG */

#if MPI_IO_LOOPBACK
    if( gMpiInfo.LoopbackLevel == MPI_MSG_HDLR_LOOPBACK ||
        gMpiInfo.LoopbackLevel == MPI_MSG_HDRL_LOOPBACK_NO_DMA )
    {
        replyLen = mpiMsgScsiIoLoopback(IocNum, haliPtrMsg2Mid(PtrMsg), PtrMsg);
    }
    else
#endif /* MPI_IO_LOOPBACK */
    {
        /* May need code here to change the frame owner. */

        cdbLen = PtrMsg->ScsiIo.IoFlags & MPI2_SCSIIO_IOFLAGS_CDBLENGTH_MASK;

        /* Check for unsupported fields:
         * Large CDB, EEDP, Bidirectional request */
        if( (PtrMsg->ScsiIo.IoFlags & MPI2_SCSIIO_IOFLAGS_LARGE_CDB) ||
            (cdbLen > SCSI_CMD_IU_CDB_LENGTH) ||
            (PtrMsg->ScsiIo.EEDPFlags != 0 ) ||
            (PtrMsg->ScsiIo.IoFlags & MPI2_SCSIIO_IOFLAGS_BIDIRECTIONAL) )
        {
            PtrMsg->ScsiIoReply.IOCStatus = MPI2_IOCSTATUS_INVALID_FIELD;
            sendErrorResp = TRUE;
        }
        else if( PtrMsg->ScsiIo.DevHandle != MPI_SES_DEV_HANDLE )
        {
            /* Check for invalid dev handle.  We only have one target
             * (the SES target) so we can just check that.
            */
            PtrMsg->ScsiIoReply.IOCStatus = MPI2_IOCSTATUS_SCSI_INVALID_DEVHANDLE;
            sendErrorResp = TRUE;
        }
        else if( mpiCheckMgmtAccessControlFlag( IocNum, MPI_MGMT_ACCESS_CONFIG_NO_FUNCTIONALITY ) )
        {
            /* The MPI management access conrtol flag is set to MPI_MGMT_ACCESS_CONFIG_NO_FUNCTIONALITY.
             * We have not exposed any handle to the host. If the host sends a SCSI IO with this handle
             * return MPI2_IOCSTATUS_SCSI_INVALID_DEVHANDLE. */
            FW_TRACE2_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                             FW_TRACE_STR_MPI_ACCESS_NO_FUNCTIONALITY,
                             FW_TRACE_MASK_GENERAL,
                             IocNum, 3 );
            PtrMsg->ScsiIoReply.IOCStatus = MPI2_IOCSTATUS_SCSI_INVALID_DEVHANDLE;
            sendErrorResp = TRUE;
        }
        else
        {
            /* Request looks good, prepare to send to the SCSI layer */

            /* Reset the transfer count for this new IO request */
            ptrMpiThread->TransferCount = 0;

            /* Prepare the SCSI command data */
            memset(&scsiCmdData, 0, sizeof(SCSI_CMD_DATA));

            memcpy(&(scsiCmdData.CDB[0]), &(PtrMsg->ScsiIo.CDB.CDB32[0]), cdbLen);

            /* Set both the InitiatorId and TargetId fields to IocNum. */
            scsiCmdData.InitiatorId = scsiCmdData.TargetId = IocNum;

            /*Set the skip count*/
            scsiCmdData.SkipCount = PtrMsg->ScsiIo.SkipCount;

            /* We don't support non-zero LUNs.  Setting InvalidLun here will cause an
             * invalid lun status response for requests other than Inquiry.  For Inquiry
             * a valid respones will be generated with the Peripheral field set to indicate
             * an invalid device (per SCSI spec).
             */
            ptrLun = (PTR_SCSI_SINGLE_LEVEL_LUN)&PtrMsg->ScsiIo.LUN[0];
            if( ptrLun->Lun > 0 )
            {
                scsiCmdData.InvalidLun = TRUE;
            }

            /* Use the thread info struct for IO context */
            scsiCmdData.PtrTransportData = (void *)ptrMpiThread;

            /* Forward the request to the SCSI layer for processing. */
            scsiCommandHandler(&scsiCmdData);

            /* Responses (success or error) for SCSI requests which are forwarded
             * to the SCSI layer are performed in the transport provided routine,
             * scsiCmdSendResponse(), prior to scsiCommandHandler() returning.
             * Thus we always set replyLen to 0 here so no additional response
             * will be sent.
             */
            replyLen = 0;
        }

        if( sendErrorResp == TRUE )
        {
            /* Sending an error response.
             * IOCStatus should already be set from anywhere sendErrorResp was set TRUE.
             * Fill in the rest of the response data.
             */
            PtrMsg->ScsiIoReply.SCSIState     = MPI2_SCSI_STATE_NO_SCSI_STATUS;
            PtrMsg->ScsiIoReply.SCSIStatus    = MPI2_SCSI_STATUS_GOOD;
            PtrMsg->ScsiIoReply.TransferCount = 0;
            PtrMsg->ScsiIoReply.VF_ID         = IocNum;

            replyLen = sizeof(MPI2_SCSI_IO_REPLY);
        }

        /* Check if the request was aborted and fill in the error reply if it was. */
        if( ptrMpiThread->BitFields.u.Bits.ReqAborted == TRUE )
        {
            const U8 abortingThread = ptrMpiThread->BitFields.u.Bits.AbortingThread;
            PTR_MPI_THREAD_INFO ptrAbrThreadInfo =
                &(gMpiInfo.PtrMpiThreadInfo[abortingThread]);

            /* MPI TM: IoThread %x ABORT request received. AbortingReqCount %d PtrMsg %x (mid = %x)\r\n */
            FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                             FW_TRACE_STR_SCSIIO_ABORT_RECVD,
                             FW_TRACE_MASK_GENERAL,
                             ptrMpiThread, ptrAbrThreadInfo->BitFields.u.Bits.AbortingReqCount, PtrMsg, haliPtrMsg2Mid(PtrMsg));
            ptrAbrThreadInfo->BitFields.u.Bits.AbortingReqCount--;
            /* If the number of requests to be aborted was decremented to 0, then
             * wake the TMing thread up. */
            if( ptrAbrThreadInfo->BitFields.u.Bits.AbortingReqCount == 0 )
            {
                /* MPI TM: IoThread %x ABORT request completed. Wakeup TMThread(%d)  PtrMsg %x (mid = %x)\r\n */
                FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                 FW_TRACE_STR_SCSIIO_ABORTED,
                                 FW_TRACE_MASK_GENERAL,
                                 ptrMpiThread, abortingThread, PtrMsg, haliPtrMsg2Mid(PtrMsg));
                /* Set the TMing thread's event bit.  Not much to do if an error occurs. */
                (void)haliOsEventFlagsSet(gMpiInfo.OsTmThreadEvent,
                                          (U32)(1 << abortingThread),
                                          HALI_OS_ANY);
            }

            if (replyLen != 0)
            {
                /* If an IO is terminated before it is processed, then the IOCStatus is
                 * MPI2_IOCSTATUS_SCSI_TASK_TERMINATED and IocLogInfo is
                 * IOC_LOGINFO_PREFIX_PL | PL_LOGINFO_CODE_IO_NOT_YET_EXECUTED.
                 * If the IO is processed before being terminated, then it is
                 * IOC_LOGINFO_PREFIX_PL | PL_LOGINFO_CODE_IO_EXECUTED. */
                PtrMsg->ScsiIoReply.IOCLogInfo = IOC_LOGINFO_PREFIX_PL |
                    PL_LOGINFO_CODE_IO_EXECUTED;
            }
        }
    }
    return ( replyLen );
}


/**
 * @Name: mpiMsgHandlerEventNotification
 * @Description: This function is called to process an MPI Event Notification
 *               request, which masks and unmasks certain MPI Events as specified
 *               by a specific host.
 *
 * @param IocNum Function which posted the request to the IOC.
 * @param PtrMsg Pointer to the message containing the request.  The function
 *               will overwrite the request and place the reply in this message.
 *
 * @return U32 The length of the MPI Reply Frame in bytes.  0 means there is no
 *         reply frame for the caller to transmit.
 */
U32 mpiMsgHandlerEventNotification( const U32 IocNum, PTR_MSG_IOC PtrMsg )
{
    U8 idx;
    for (idx = 0; idx < MPI2_EVENT_NOTIFY_EVENTMASK_WORDS; idx++)
    {
        /* Bleh.  HAL has to track this as well as it gets the replies and therefore must
         * do the filtering.  These options were available:
         * 1. Copy the event masks (selected option).
         *  - Duplicates data, but is simple.
         * 2. Add a new API to obtain the event masks from the HAL.
         *  - More infrastructure that is only needed for one case.
         * 3. Only a well thought out generic query data structure or query API
         *    would be worth the extra infrastructure.
         *  - Need other usecases to justify it.
         * 4. Have the MPI layer do the event filtering.
         *  - Depends upon all event producers to call the MPI layer's API instead
         *    of the HALI.  That is pretty fragile.
         *
         *  #3 is best, but we don't have any other usecases.  So going with #1 for now.
         */
        gMpiInfo.IocInfo[IocNum].EventMasks[idx] = PtrMsg->EventNotify.EventMasks[idx];
    }
    return ( haliMpiMsgHandlerEventNotification( IocNum, PtrMsg ) );
}


/**
 * @Name: mpiMsgHandlerDiagBufTracePost
 *
 * @Description: Processes an MPI Diagnostic Buffer Trace Post request, which
 *               creates a new diagnostic buffer to which trace messages are
 *               periodically copied.
 *
 * @param IocNum Function which posted the request to the IOC.
 * @param PtrMsg Pointer to the message containing the request.  The function
 *               will overwrite the request and place the reply in this message.
 *
 * @return MPI2_IOCSTATUS_SUCCESS on success otherwise corresponding error code
 */
U32 mpiMsgHandlerDiagBufTracePost( const U32 IocNum, PTR_MSG_IOC PtrMsg )
{
    PTR_MPI2_DIAG_BUFFER_POST_REQUEST   ptrReq = &PtrMsg->DiagBufferPostReq;
    PTR_DIAG_BUFFER_CONFIGURATION       ptrDiagBuffCfg = NULL;
    DIAG_BUFFER_HEADER                  tmpDiagBuffer;
    const U32                           HEADERS_SIZE = sizeof(tmpDiagBuffer.StartHeader) +
                                                       sizeof(tmpDiagBuffer.TraceHeader);
    U32                                 totalSegmentSize;
    U32                                 strSize = 0;
    U64                                 hostBufStrTblAddr;
    U16                                 iocStatus = MPI2_IOCSTATUS_INVALID_FIELD;

    /* Get the diagnostic buffer configuration */
    ptrDiagBuffCfg = &sDiagBufferConfigs[IocNum][ptrReq->BufferType];

    /* Valid input parameters */
    if ( ptrReq->ExtendedType == 0                                      &&
         ptrReq->ChainOffset == 0                                       &&
         ptrReq->BufferAddress.Field.Low != NULL                        &&
         ptrReq->BufferLength > HEADERS_SIZE + fwTraceBufferSizeGet()   &&
         MOD_BY_4(ptrReq->BufferLength) == 0                            &&
         MOD_BY_4(ptrReq->BufferAddress.Field.Low) == 0                 &&
         ptrDiagBuffCfg->IsActive == FALSE
         )
    {
        /* Find the host buffer address to store the string table */
        hostBufStrTblAddr = ptrReq->BufferAddress;
        hostBufStrTblAddr.Field.Low += HEADERS_SIZE;
        if ( hostBufStrTblAddr.Field.Low < ptrReq->BufferAddress.Field.Low )
        {
            hostBufStrTblAddr.Field.High++;
        }

        /* Copy the string table to diag buffer */
        strSize = fwTraceDmaStringTable(
                        IocNum,
                        hostBufStrTblAddr,
                        ptrReq->BufferLength - HEADERS_SIZE
                        );

        /* If the string buffer does not end on DWORD boundary, zero-pad to the
         * next boundary
         */
        if ( MOD_BY_4(strSize) > 0 )
        {
            strSize += 4 - MOD_BY_4(strSize);
        }

        /* Space available in host buffer to hold the trace */
        if ( strSize < ptrReq->BufferLength - HEADERS_SIZE )
        {
            memset(&tmpDiagBuffer, 0, sizeof(DIAG_BUFFER_HEADER));

            /* Detemine cumulative segment size */
            totalSegmentSize = ptrReq->BufferLength - strSize - HEADERS_SIZE;
            totalSegmentSize -= totalSegmentSize % DIAG_BUFFER_SEGMENT_SIZE;

            /* Fill in buffer header information */
            tmpDiagBuffer.StartHeader.Size = HEADERS_SIZE + strSize + totalSegmentSize;
            tmpDiagBuffer.StartHeader.DiagVersion = DIAG_BUFFER_START_VERSION;
            tmpDiagBuffer.StartHeader.BufferType = ptrReq->BufferType;
            tmpDiagBuffer.StartHeader.ExtendedType = 0;
            tmpDiagBuffer.StartHeader.HwVersion = haliRegsAccessGetChipRevLevel();
            tmpDiagBuffer.StartHeader.Generation = DIAG_BUFFER_START_GENERATION_GEN5;
            tmpDiagBuffer.StartHeader.FwVersion = haliFlashGetFwVersion();
            tmpDiagBuffer.StartHeader.Cookie = DIAG_COOKIE_VAL;
            tmpDiagBuffer.StartHeader.Reserved[0] = 0;
            tmpDiagBuffer.StartHeader.Reserved[1] = 0;

            tmpDiagBuffer.TraceHeader.Size = tmpDiagBuffer.StartHeader.Size -
                                            sizeof(tmpDiagBuffer.StartHeader);
            tmpDiagBuffer.TraceHeader.Type = DIAG_HEADER_TYPE_TRACE;
            tmpDiagBuffer.TraceHeader.Version = DIAG_HEADER_TRACE_VERSION;
            tmpDiagBuffer.TraceHeader.DebugStringSize = strSize;
            tmpDiagBuffer.TraceHeader.DebugStringEmbedded = TRUE;
            tmpDiagBuffer.TraceHeader.StartingOffset = strSize;
            tmpDiagBuffer.TraceHeader.Reserved1 = 0;

            /* Copy the header to diag buffer */
            haliPCIeSysDmaIocReq( IocNum,
                                  HEADERS_SIZE,
                                  HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST,
                                  ptrReq->BufferAddress,
                                  &tmpDiagBuffer );

            if ( totalSegmentSize < fwTraceBufferSizeGet() )
            {
                /* The supplied buffer size was insufficient */
                FW_TRACE2_MACRO( HALI_TRACE_SEVERITY_ERROR,
                                 FW_TRACE_STR_DIAG_BUF_INSUFFICIENT,
                                 FW_TRACE_MASK_GENERAL,
                                 totalSegmentSize,
                                 fwTraceBufferSizeGet() );
                iocStatus = MPI2_IOCSTATUS_INVALID_FIELD;
            }
            else
            {
                /* Register the information for both trace logging and
                 * future buffer release request */
                ptrDiagBuffCfg->IocNum = IocNum;
                ptrDiagBuffCfg->TotalSegments = totalSegmentSize/DIAG_BUFFER_SEGMENT_SIZE;
                ptrDiagBuffCfg->ActiveSegment = 0;
                ptrDiagBuffCfg->PositionInSegment = 0;
                ptrDiagBuffCfg->TransferLength = 0;
                ptrDiagBuffCfg->NumEntries = 0;

                ptrDiagBuffCfg->HostBufferAddr = ptrReq->BufferAddress;
                ptrDiagBuffCfg->HostBufferAddr.Field.Low += strSize + HEADERS_SIZE;
                if ( ptrDiagBuffCfg->HostBufferAddr.Field.Low <
                     ptrReq->BufferAddress.Field.Low )
                {
                    /* Low passed U32 boundary */
                    ptrDiagBuffCfg->HostBufferAddr.Field.High++;
                }

                /* Set the activation flag after the other data is filled */
                ptrDiagBuffCfg->IsActive = TRUE;
                iocStatus = MPI2_IOCSTATUS_SUCCESS;

                /*
                 * Trigger TRACE_DIAGBUFF_EVENT_UPDATE event so that available
                 * traces will be copied to the new host diagnostic buffer
                 */
                fwTraceCopyToDiagBufferTrigger();
            }
        }
        else
        {
            FW_TRACE2_MACRO( HALI_TRACE_SEVERITY_ERROR,
                             FW_TRACE_STR_DIAG_BUF_INSUFFICIENT,
                             FW_TRACE_MASK_GENERAL,
                             ptrReq->BufferLength - HEADERS_SIZE,
                             strSize);
        }
    }
    else
    {
        if ( ptrDiagBuffCfg->IsActive == TRUE )
        {
            FW_TRACE1_MACRO( HALI_TRACE_SEVERITY_ERROR,
                             FW_TRACE_STR_DIAG_BUF_IS_ACTIVE,
                             FW_TRACE_MASK_GENERAL,
                             ptrDiagBuffCfg->IsActive );
        }
        else
        {
            FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_ERROR,
                             FW_TRACE_STR_DIAG_POST_PARAM,
                             FW_TRACE_MASK_GENERAL,
                             ptrReq->ExtendedType,
                             ptrReq->ChainOffset,
                             ptrReq->BufferAddress.Field.Low,
                             ptrReq->BufferLength );
        }
    }

    return iocStatus;
}


/**
 * @Name: mpiMsgHandlerDiagBufPost
 *
 * @Description: Processes an MPI Diagnostic Buffer Post request message
 *
 * @param IocNum Function which posted the request to the IOC.
 * @param PtrMsg Pointer to the message containing the request.  The function
 *               will overwrite the request and place the reply in this message.
 *
 * @return U32 The length of the MPI Reply Frame in bytes.
 */
U32 mpiMsgHandlerDiagBufPost( const U32 IocNum, PTR_MSG_IOC PtrMsg )
{
    PTR_MPI2_DIAG_BUFFER_POST_REQUEST   ptrReq = &PtrMsg->DiagBufferPostReq;
    U16                                 iocStatus = MPI2_IOCSTATUS_INVALID_FIELD;

    /* Process the Post Message */
    if ( IocNum < HALI_MAX_IOC )
    {
        switch (ptrReq->BufferType)
        {
            case MPI2_DIAG_BUF_TYPE_TRACE:
                iocStatus = mpiMsgHandlerDiagBufTracePost(IocNum, PtrMsg);
                break;
            default:
                break;
        }
    }

    /* Prepare the response */
    PtrMsg->DiagBufferPostRep.IOCStatus = iocStatus;
    PtrMsg->DiagBufferPostRep.MsgLength = sizeof( MPI2_DIAG_BUFFER_POST_REPLY );
    PtrMsg->DiagBufferPostRep.Reserved2 = 0;
    PtrMsg->DiagBufferPostRep.Reserved3 = 0;
    PtrMsg->DiagBufferPostRep.Reserved4 = 0;
    PtrMsg->DiagBufferPostRep.Reserved5 = 0;
    PtrMsg->DiagBufferPostRep.IOCLogInfo = 0;
    PtrMsg->DiagBufferPostRep.TransferLength = 0;

    return PtrMsg->DiagBufferPostRep.MsgLength;
}


/**
 * @Name: mpiMsgHandlerDiagBufTraceRelease
 *
 * @Description: Processes an MPI Diagnostic Buffer Trace Release request, which
 *               fully-updates an existing diagnostic buffer with trace messages
 *               before releasing the buffer.
 *
 * @param IocNum Function which posted the request to the IOC.
 * @param PtrMsg Pointer to the message containing the request.  The function
 *               will overwrite the request and place the reply in this message.
 *
 * @return MPI2_IOCSTATUS_SUCCESS on success otherwise corresponding error code
 */
U32 mpiMsgHandlerDiagBufTraceRelease( const U32 IocNum, PTR_MSG_IOC PtrMsg )
{
    PTR_MPI2_DIAG_RELEASE_REQUEST   ptrReq = &PtrMsg->DiagBufferReleaseReq;
    PTR_DIAG_BUFFER_CONFIGURATION   ptrDiagBuffCfg;
    U16                             iocStatus = MPI2_IOCSTATUS_INVALID_FIELD;

    /* Get the diagnostic buffer configuration */
    ptrDiagBuffCfg = &sDiagBufferConfigs[IocNum][ptrReq->BufferType];

    /* Process the release message */
    if ( ptrDiagBuffCfg->IsActive == TRUE )
    {
        ptrDiagBuffCfg = &sDiagBufferConfigs[IocNum][ptrReq->BufferType];

        /*
         * Mark buffer as inactive prior to copying remaining traces
         * messages to prevent the diagnostic buffer update thread
         * from conflicting with the copy.
         */
        ptrDiagBuffCfg->IsActive = FALSE;

        ptrDiagBuffCfg->TransferLength +=
            fwTraceCopyRemainingDiagBuffer( ptrDiagBuffCfg->TotalSegments,
                                            ptrDiagBuffCfg->HostBufferAddr,
                                            IocNum,
                                            &ptrDiagBuffCfg->ActiveSegment,
                                            &ptrDiagBuffCfg->PositionInSegment,
                                            &ptrDiagBuffCfg->NumEntries );

        iocStatus = MPI2_IOCSTATUS_SUCCESS;
    }
    else
    {
        FW_TRACE1_MACRO( HALI_TRACE_SEVERITY_ERROR,
                         FW_TRACE_STR_DIAG_BUF_IS_ACTIVE,
                         FW_TRACE_MASK_GENERAL,
                         ptrDiagBuffCfg->IsActive );
    }

    return iocStatus;
}


/**
 * @Name: mpiMsgHandlerDiagBufRelease
 *
 * @Description: Processes an MPI Diagnostic Buffer Release request
 *
 * @param IocNum Function which posted the request to the IOC.
 * @param PtrMsg Pointer to the message containing the request.  The function
 *               will overwrite the request and place the reply in this message.
 *
 * @return U32 The length of the MPI Reply Frame in bytes.
 */
U32 mpiMsgHandlerDiagBufRelease( const U32 IocNum, PTR_MSG_IOC PtrMsg )
{
    PTR_MPI2_DIAG_RELEASE_REQUEST   ptrReq = &PtrMsg->DiagBufferReleaseReq;
    PTR_DIAG_BUFFER_CONFIGURATION   ptrDiagBuffCfg;
    PTR_MPI2_DIAG_BUFFER_POST_REPLY ptrPostReply;
    U16                             iocStatus = MPI2_IOCSTATUS_INVALID_FIELD;
    FMU_MID                         mid;
    HALI_PCIE_STATUS                pcieStatus;

    /* Process the Release Message */
    if ( IocNum < HALI_MAX_IOC && ptrReq->BufferType < MPI2_DIAG_BUF_TYPE_COUNT )
    {
        switch (ptrReq->BufferType)
        {
            case MPI2_DIAG_BUF_TYPE_TRACE:
                iocStatus = mpiMsgHandlerDiagBufTraceRelease( IocNum, PtrMsg );
                break;
            default:
                break;
        }
    }

    /*
     * Per MPI spec, a DiagnosticBufferPost Reply message is sent upon
     * successful release prior to the DiagnosticRelease Reply message
     */
    if ( iocStatus == MPI2_IOCSTATUS_SUCCESS )
    {
        pcieStatus = haliFrameAlloc(FMUI_SUBSYSTEM_IOP,
                                    (PTR_MSG_IOC *)&ptrPostReply,
                                    &mid, TRUE);
        if ( pcieStatus == HALI_PCIE_STATUS_SUCCESS )
        {
            /* Get the diagnostic buffer configuration */
            ptrDiagBuffCfg = &sDiagBufferConfigs[IocNum][ptrReq->BufferType];

            memset( ptrPostReply, 0, sizeof( MPI2_DIAG_BUFFER_POST_REPLY ) );
            ptrPostReply->IOCStatus = MPI2_IOCSTATUS_DIAGNOSTIC_RELEASED;
            ptrPostReply->MsgLength = sizeof( MPI2_DIAG_BUFFER_POST_REPLY );
            ptrPostReply->Function = MPI2_FUNCTION_DIAG_BUFFER_POST;
            ptrPostReply->TransferLength = ptrDiagBuffCfg->TransferLength;
            ptrPostReply->BufferType = ptrReq->BufferType;
            ptrPostReply->MsgFlags = ptrReq->MsgFlags;
            ptrPostReply->VP_ID = ptrReq->VP_ID;
            ptrPostReply->VF_ID = ptrReq->VF_ID;

            /* Send the reply. This call will release the allocation. */
            pcieStatus = haliMpiEventSend( IocNum,
                                           mid,
                                           (PTR_MSG_IOC)ptrPostReply,
                                           ptrPostReply->MsgLength );

            /* Ensure the send was successful */
            if ( pcieStatus == HALI_PCIE_STATUS_SUCCESS  ||
                 pcieStatus == HALI_PCIE_STATUS_IN_PROGRESS )
            {
                /* Diagnostic buffer successfully released; override
                 * default iocStatus with success */
                iocStatus = MPI2_IOCSTATUS_SUCCESS;
            }
        } // end if (frame allocation successful)
    }

    /* Prepare the response */
    PtrMsg->DiagBufferReleaseRep.IOCStatus = iocStatus;
    PtrMsg->DiagBufferReleaseRep.MsgLength = sizeof( MPI2_DIAG_RELEASE_REPLY );
    PtrMsg->DiagBufferReleaseRep.Reserved1 = 0;
    PtrMsg->DiagBufferReleaseRep.Reserved2 = 0;
    PtrMsg->DiagBufferReleaseRep.Reserved3 = 0;
    PtrMsg->DiagBufferReleaseRep.Reserved4 = 0;
    PtrMsg->DiagBufferReleaseRep.Reserved5 = 0;
    PtrMsg->DiagBufferReleaseRep.IOCLogInfo = 0;

    return PtrMsg->DiagBufferReleaseRep.MsgLength;
}


/**
 * @Name: mpiScsiIoXferData
 *
 * @Description: Transfers data between a host and local memory.
 *
 * @param Direction  Set to HALI_PCIE_MEMMOVE_FLAGS_HOST_TO_IOC when moving data
 *                   from the host to local memory or HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST
 *                   when moving data from local memory to the host.
 * @param PtrBuffer  A pointer to a CPU accessible buffer for the transfer
 * @param Offset     The offset in the overall IO's data transfer (i.e. the number of bytes
 *                   in the SGL to skip before starting the transfer)
 * @param BufferNumBytes  The number of bytes to transfer
 * @param PtrTransportSpecificData  Pointer to the transport specific IO context
 *
 * @retval TRUE if the data was successfully transferred
 * @retval FALSE if there was a failure
 *
 * @note If this function is called multiple times during the service of a single SCSI IO
 *       the Offset must not cause any overwriting of data (i.e. overlap with a previous
 *       Offset and BufferNumBytes combination) or the IO transfer count will not be correct.
 *       The transfer count is incremented solely based upon the number of bytes successfully
 *       transferred with each invocation of this function.
 */
BOOL mpiScsiIoXferData( U8 Direction, PU8 PtrBuffer, U32 Offset,
                        U32 BufferNumBytes, void *PtrTransportSpecificData )
{
    PTR_MSG_IOC ptrMsg;
    PTR_MPI_THREAD_INFO ptrThreadInfo;
    BOOL retStatus = TRUE;
    U32 flags;
    PTR_MPI25_SGE_IO_UNION ptrSge;
    HALI_PCIE_STATUS status;
    U32 bytesTransferred;
    U8 iocNum;
    FMU_MID mid;

    if( (Direction == HALI_PCIE_MEMMOVE_FLAGS_HOST_TO_IOC) ||
        (Direction == HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST) )
    {
        ptrThreadInfo = (PTR_MPI_THREAD_INFO)PtrTransportSpecificData;
        ptrMsg = ptrThreadInfo->PtrMsg;

        /* VF_ID is IocNum in the MPI Frame. */
        iocNum = ptrMsg->ScsiIo.VF_ID;

        mid = haliPtrMsg2Mid(ptrMsg);

        /* Need to catch an Ownership change because of a FLR, MUR, or Adapter Reset. */
        if ( haliIsMidUnderReset(mid) )
        {
            /* "MPI: PtrTransport %08x PtrMsg %08X. MPT is RESET. Abort SysDMA xfer %d bytes  (mid = %x)\r\n" */
            FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_INFO,
                             FW_TRACE_STR_DBG_ABORT_DATA_XFER,
                             FW_TRACE_MASK_GENERAL,
                             ptrThreadInfo,
                             ptrMsg,
                             BufferNumBytes,
                             mid
                             );
            /* Return success to indicate successful data transfer if the request is not read (Host to IOC)
             * The intent is to gracefully complete the outsatnding I/O and free-up resources,
             * without causing upper layers to attempt any retry or recovery efforts.
             *
             * for Read requests the transfer and MID should actually fail to abort the operation for example firmware download
             *
             * Since the data is not actually transferred, this will cause MPI layer to reply with sense
             * data to indicate data under-run condition.
             * The check for IOC reset condition in haliMpiMsgReply will prevent the MPI response from being sent.
             */
            if (Direction == HALI_PCIE_MEMMOVE_FLAGS_HOST_TO_IOC)
            {
                return FALSE;
            }
            else
            {
                return TRUE;
            }
        }


        /* Only supporting only IEEE-64 SGE for SCSI IOs */
        ptrSge = (PTR_MPI25_SGE_IO_UNION)((U32)ptrMsg + ptrMsg->ScsiIo.SGLOffset0 * sizeof(U32));
        flags = HALI_PCIE_MEMMOVE_FLAGS_TYPE_IEEE64 | Direction;

        status = haliPCIeMemoryMove(iocNum, (PTR_MPI2_SGE_IO_UNION)ptrSge, (void *)PtrBuffer,
                                    BufferNumBytes, Offset, &bytesTransferred, flags);

        retStatus = (status == HALI_PCIE_STATUS_SUCCESS) ? TRUE : FALSE;

        /* Update the number of bytes transferred so far for this IO */
        ptrThreadInfo->TransferCount += bytesTransferred;
    }
    else
    {
        retStatus = FALSE;
    }

    return retStatus;
}


/**
 * @Name: mpiScsiIoSendSenseData
 *
 * @Description: Prepare sense data and send it to a host.
 *
 * @param PtrResponse  The SCSI response structure.
 * @param PtrMsg  Pointer to the message containing the request.  The same pointer is
 *                also used for replies so this routine should be called while it is
 *                still being treated as a request.  The ScsiIoReply's SenseCount and
 *                SCSIState will be modified by this routine.
 *
 * @retval TRUE if the sense data was successfully transferred
 * @retval FALSE if there was a failure
 */
BOOL mpiScsiIoSendSenseData( PTR_SCSI_CMD_RESPONSE PtrResponse, PTR_MSG_IOC PtrMsg )
{
    SCSI3_Sense_Data_t senseData;
    HALI_PCIE_STATUS status;
    U32 senseCount;

    senseCount = MIN( SCSI_STD_SENSE_BYTES, PtrMsg->ScsiIo.SenseBufferLength );

    if( PtrMsg->ScsiIo.SenseBufferLength == 0 )
    {
        /* Don't consider this a failure it just means the requestor is not interested
         * in sense data.  We do however want to indicate the autosense failed since we
         * had sense data to send.
         */
        PtrMsg->ScsiIoReply.SenseCount = 0;
        PtrMsg->ScsiIoReply.SCSIState |= MPI2_SCSI_STATE_AUTOSENSE_FAILED;
        status = HALI_PCIE_STATUS_SUCCESS;
    }
    else
    {
        /* Setup the sense data */

        /* Zero sense buffer */
        memset((void *)&senseData, 0, SCSI_STD_SENSE_BYTES);

        senseData.ErrorCode = SCSI3_ERRCODE_CURRENT_ERRORS;

        /* Assign the passed sense values to the sense buffer */
        senseData.SenseKey         = PtrResponse->RspOrSnsData.SenseData.Sensekey;
        senseData.ASC              =
            SCSI_ASCASCQ_TO_ASC(PtrResponse->RspOrSnsData.SenseData.AscAscq);
        senseData.ASCQ             =
            SCSI_ASCASCQ_TO_ASCQ(PtrResponse->RspOrSnsData.SenseData.AscAscq);
        senseData.SenseKeySpecific =
            (PtrResponse->RspOrSnsData.SenseData.SenseKeySpecific & 0xff0000) >> 16;

        /* Assign additional length field */
        SCSI3_ADDITIONAL_LENGTH_SET(&senseData, (SCSI_STD_SENSE_BYTES-1));

        status = haliPCIeSendSenseData(PtrMsg, (void *)&senseData, senseCount);

        PtrMsg->ScsiIoReply.SenseCount = senseCount;

        if( status == HALI_PCIE_STATUS_SUCCESS )
        {
            PtrMsg->ScsiIoReply.SCSIState |= MPI2_SCSI_STATE_AUTOSENSE_VALID;
        }
        else
        {
            PtrMsg->ScsiIoReply.SCSIState |= MPI2_SCSI_STATE_AUTOSENSE_FAILED;
        }
    }

    return (status == HALI_PCIE_STATUS_SUCCESS) ? TRUE : FALSE;
}


/**
 * @Name: mpiScsiIoSendResponse
 *
 * @Description: Send a SCSI IO response to a host.
 *
 * @param PtrResponse  The SCSI response structure.
 * @param PtrTransportSpecificData  Pointer to the transport specific IO context
 *
 * @retval TRUE if the response was successfully transferred
 * @retval FALSE if there was a failure
 *
 * @notes Function has multiple returns.
 */
BOOL mpiScsiIoSendResponse( PTR_SCSI_CMD_RESPONSE PtrResponse,
                            void *PtrTransportSpecificData )
{
    PTR_MPI_THREAD_INFO ptrThreadInfo;
    PTR_MSG_IOC ptrMsg;
    U8 iocNum;
    FMU_MID mid;
    BOOL status = TRUE;

    ptrThreadInfo = (PTR_MPI_THREAD_INFO)PtrTransportSpecificData;
    ptrMsg = ptrThreadInfo->PtrMsg;

    /* VF_ID is IocNum in the MPI Frame. */
    iocNum = ptrMsg->ScsiIo.VF_ID;

    mid = haliPtrMsg2Mid(ptrMsg);


    if( SCSI_IS_SUCCESS(PtrResponse->RetTypCmdStatus) == FALSE )
    {

        /* Check whether we have sense data that needs to be sent */
        if( PtrResponse->SenseDataPresent == TRUE )
        {
            /* Send the sense data to the host.  Note that mpiScsiIoSendSenseData()
             * will populate ptrMsg->ScsiIoReply.SenseCount as well as modify
             * ptrMsg->ScsiIoReply.SCSIState to set either MPI2_SCSI_STATE_AUTOSENSE_VALID
             * or MPI2_SCSI_STATE_AUTOSENSE_FAILED
             */
            mpiScsiIoSendSenseData( PtrResponse, ptrMsg );
        }
        else
        {
            /* Since there is no sense data to send we don't set the SCSIState to
             * indicate autosense valid or failed
             */
            ptrMsg->ScsiIoReply.SenseCount = 0;
            ptrMsg->ScsiIoReply.SCSIState = 0;
        }
        /* Assign IOCStatus. */
        if( (PtrResponse->StatusCode == SCSI3_STS_GOOD) &&
            (ptrThreadInfo->TransferCount < ptrMsg->ScsiIo.DataLength) )
        {
            /* Typical case for this is SCSI Inquiry when host provides more buffer
             * space than needed for the response data
             */
            ptrMsg->ScsiIoReply.IOCStatus = MPI2_IOCSTATUS_SCSI_DATA_UNDERRUN;
        }
        else
        {
            ptrMsg->ScsiIoReply.IOCStatus = MPI2_IOCSTATUS_SUCCESS;
        }
    }
    else
    {
        /* Assign IOCStatus. */
        if( (PtrResponse->StatusCode == SCSI3_STS_GOOD) &&
            (ptrThreadInfo->TransferCount < ptrMsg->ScsiIo.DataLength) )
        {
            /* Typical case for this is SCSI Inquiry when host provides more buffer
             * space than needed for the response data
             */
            ptrMsg->ScsiIoReply.IOCStatus = MPI2_IOCSTATUS_SCSI_DATA_UNDERRUN;

            /* Since there is no sense data to send we don't set the SCSIState to
             * indicate autosense valid or failed
             */
            ptrMsg->ScsiIoReply.SenseCount = 0;
            ptrMsg->ScsiIoReply.SCSIState = 0;
        }
        else
        {
            ptrMsg->ScsiIoReply.IOCStatus = MPI2_IOCSTATUS_SUCCESS;
            /* No need to populate the SCSI IO Reply message here since the
             * reply message is not used for a successful SCSI IO Reply
             */
            haliMpiScsiIoSuccess(iocNum, mid, ptrMsg, mid);

            /* "Tx %8x: MPI Ioc %08x PtrMsg %08x Func|Mid %08x (ScsiIo)\r\n" */
            FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                             FW_TRACE_STR_SCSIIO_REPLY,
                             FW_TRACE_MASK_GENERAL,
                             ++gMpiInfo.IocInfo[iocNum].CmdTxCount,
                             gMpiInfo.IocInfo[iocNum].sasAddr.Field.Low,
                             (U32)ptrMsg,
                             (ptrMsg->RequestHeader.Function << 16) | mid );
            FW_TRACE0_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                             FW_TRACE_STR_DBG_BLANK_LINE,
                             FW_TRACE_MASK_GENERAL );

            return status;
        }
    }
    /* Proceed with sending the reply even if we failed to send any available
     * sense data */

    /* MsgLength will be populated by the haliMpiMsgReply() call */
    ptrMsg->ScsiIoReply.Reserved1 = 0;
    ptrMsg->ScsiIoReply.Reserved2 = 0;
    /* VF_ID already has IocNum populated from the request */

    /* assign SCSI status */
    ptrMsg->ScsiIoReply.SCSIStatus = PtrResponse->StatusCode;

    ptrMsg->ScsiIoReply.IOCLogInfo = 0;
    ptrMsg->ScsiIoReply.TransferCount = ptrThreadInfo->TransferCount;
    ptrMsg->ScsiIoReply.ResponseInfo = 0;
    ptrMsg->ScsiIoReply.TaskTag = mid;
    ptrMsg->ScsiIoReply.SCSIStatusQualifier = 0;
    ptrMsg->ScsiIoReply.BidirectionalTransferCount = 0;
    ptrMsg->ScsiIoReply.EEDPErrorOffset = 0;
    ptrMsg->ScsiIoReply.EEDPObservedGuard  = 0;
    ptrMsg->ScsiIoReply.EEDPObservedAppTag = 0;
    ptrMsg->ScsiIoReply.EEDPObservedRefTag = 0;

    /* Send the reply to the host. */
    status = haliMpiMsgReply( iocNum, mid, ptrMsg, sizeof(MPI2_SCSI_IO_REPLY) )
             == HALI_PCIE_STATUS_SUCCESS ? TRUE : FALSE;

    /* "Tx %8x: MPI Ioc %08x PtrMsg %08x Func|Mid %08x (ScsiIo)\r\n" */
    FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                     FW_TRACE_STR_SCSIIO_REPLY,
                     FW_TRACE_MASK_GENERAL,
                     ++gMpiInfo.IocInfo[iocNum].CmdTxCount,
                     gMpiInfo.IocInfo[iocNum].sasAddr.Field.Low,
                     (U32)ptrMsg,
                     (ptrMsg->RequestHeader.Function << 16) | mid );
    FW_TRACE0_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                     FW_TRACE_STR_DBG_BLANK_LINE,
                     FW_TRACE_MASK_GENERAL );

    return status;
}


/**
 * @Name: mpiGetDiagBufferConfig()
 *
 * @Description: Worker function to retrieve data pertaining to an active
 *               diagnostic buffer matching a given IOC number.
 *
 * @param IocNum - IOC number associated with diagnostic buffer requested
 * @param BufferType - Host Diagnostic Buffer Type
 * @param PtrActiveSegment - Pointer to current segment number being populated
 * @param PtrPositionInSegment - Pointer to current dword index within
 *                               active segment
 * @param PtrTotalSegments - Pointer to total number of diagnostic buffer segments
 * @param PtrTransferLength - Pointer to total number of bytes transferred
 * @param PtrNumEntries - Pointer to the number of entries in current segment
 * @param PtrBufferAddr - Pointer to host diagnostic buffer address
 *
 * @retval TRUE - Matching active diagnostic buffer was found. Details are
 *                returned via pointer parameters.
 * @retval FALSE - No matching active diagnostic buffer was found. Pointer
 *                 parameters are ignored.
 */
BOOL mpiGetDiagBufferConfig( const U32 IocNum,
                             const U8 BufferType,
                             PU32 PtrActiveSegment,
                             PU32 PtrPositionInSegment,
                             PU32 PtrTotalSegments,
                             PU32 PtrTransferLength,
                             PU32 PtrNumEntries,
                             PU64 PtrBufferAddr
                            )
{
    PTR_DIAG_BUFFER_CONFIGURATION   ptrDiagBuffCfg = NULL;
    BOOL                            found = FALSE;

    /* Get the diag buffer configuration */
    if ( IocNum < HALI_MAX_IOC &&
         BufferType == MPI2_DIAG_BUF_TYPE_TRACE &&
         sDiagBufferConfigs[IocNum][BufferType].IsActive == TRUE &&
         sDiagBufferConfigs[IocNum][BufferType].IocNum == IocNum )
    {
        ptrDiagBuffCfg = &sDiagBufferConfigs[IocNum][BufferType];

        if ( PtrActiveSegment != NULL )
        {
            *PtrActiveSegment = ptrDiagBuffCfg->ActiveSegment;
        }
        if ( PtrPositionInSegment != NULL )
        {
            *PtrPositionInSegment = ptrDiagBuffCfg->PositionInSegment;
        }
        if ( PtrTotalSegments != NULL )
        {
            *PtrTotalSegments = ptrDiagBuffCfg->TotalSegments;
        }
        if ( PtrTransferLength != NULL )
        {
            *PtrTransferLength = ptrDiagBuffCfg->TransferLength;
        }
        if ( PtrNumEntries != NULL )
        {
            *PtrNumEntries = ptrDiagBuffCfg->NumEntries;
        }
        if ( PtrBufferAddr != NULL )
        {
            *PtrBufferAddr = ptrDiagBuffCfg->HostBufferAddr;
        }

        found = TRUE;
    }

    return found;
}

/**
 * @Name: mpiSetDiagBufferConfig()
 *
 * @Description: Worker function to set data pertaining to an active
 *               diagnostic buffer matching a given IOC number.
 *
 * @param IocNum - IOC number associated with a diagnostic buffer
 * @param BufferType - Host Diagnostic Buffer Type
 * @param ActiveSegment - Current segment number being populated
 * @param TransferLength - Total number of bytes transferred
 * @param PositionInSegment - Current dword index within active segment
 * @param NumEntries - Number of entries in the active segment
 *
 * @retval TRUE - Matching active diagnostic buffer was found. Details are
 *                set as specified in parameters.
 * @retval FALSE - No matching active diagnostic buffer was found. No changes
 *                 occurred.
 */
BOOL mpiSetDiagBufferConfig( const U32 IocNum,
                             const U8 BufferType,
                             const U32 ActiveSegment,
                             const U32 TransferLength,
                             const U32 PositionInSegment,
                             const U32 NumEntries )
{
    PTR_DIAG_BUFFER_CONFIGURATION   ptrDiagBuffCfg = NULL;
    BOOL                            found = FALSE;

    /* Get the diag buffer configuration */
    if ( IocNum < HALI_MAX_IOC &&
         BufferType == MPI2_DIAG_BUF_TYPE_TRACE &&
         sDiagBufferConfigs[IocNum][BufferType].IsActive == TRUE &&
         sDiagBufferConfigs[IocNum][BufferType].IocNum == IocNum )
    {
        ptrDiagBuffCfg = &sDiagBufferConfigs[IocNum][BufferType];

        ptrDiagBuffCfg->ActiveSegment = ActiveSegment;
        ptrDiagBuffCfg->PositionInSegment = PositionInSegment;
        ptrDiagBuffCfg->TransferLength = TransferLength;
        ptrDiagBuffCfg->NumEntries = NumEntries;
        found = TRUE;
    }

    return found;
}

/**
 * @Name: mpiHostDiagBufReleaseCallback
 *
 * @Description: This function is called back from HAL layer when MUR is received
 *               to inform the MPI layer to stop using host diag buffer associated
 *               with the IOC number passed to this function.
 *
 * @param IocNum host diag buffer associated to this IOC is released.
 *
 */
void mpiHostDiagBufReleaseCallback(U32 IocNum)
{
    PTR_DIAG_BUFFER_CONFIGURATION   ptrDiagBuffCfg;
    ptrDiagBuffCfg = &sDiagBufferConfigs[IocNum][MPI2_DIAG_BUF_TYPE_TRACE];
    ptrDiagBuffCfg->IsActive = FALSE;
}

/**
 * @Name: mpiMgmtAccessConfigInit()
 *
 * @Description: This function reads the MPI Management Access Control Page and
 *               initializes the global structure.
 *
 * @retval TRUE - If the initialization was successful.
 * @retval FALSE - If the initialization was not successful.
 */
BOOL mpiMgmtAccessConfigInit( void )
{
    HALI_CFG_STATUS haliCfgStatus;
    PU8 ptrMpiInterfaceCfgPage;
    U16 pageSizeTotal;
    U16 pageSizeWoHeader;
    U16 portConfigSize;
    U16 configHeaderSize;

    // Get the size of the configuration page
    pageSizeTotal = oemGetCfgPageSize( HALI_MFG_CONFIG_MPI_MGMT_ACCESS_CONTROL_PAGE_ID );

    // Find the size of MPI management access control configuration header
    configHeaderSize = sizeof(MPI_MGMT_ACCESS_CONFIGURATION_HEADER);

    /* Check if the page exists. The function oemGetCfgPageSize returns sizeof U32 if the page
     * does not exist. The user can choose the not define this page if they dont want to
     * control operations over MPI interface.
     */
    if( pageSizeTotal < configHeaderSize )
    {
        FW_TRACE0_MACRO( HALI_TRACE_SEVERITY_INFO,
                         FW_TRACE_STR_MPI_ACCESS_CONFIG_NOT_FOUND,
                         FW_TRACE_MASK_GENERAL );
        return FALSE;
    }

    // Allocate memory to temporarily store the config page
    ptrMpiInterfaceCfgPage = haliCalloc( HALI_MEMORY_ID_IMEM, 1, pageSizeTotal );
    if( ptrMpiInterfaceCfgPage == NULL )
    {
        return FALSE;
    }

    haliCfgStatus = oemGetMpiMgmtAccessCtrlPage( ptrMpiInterfaceCfgPage, pageSizeTotal );
    if( haliCfgStatus != HALI_CFG_SUCCESS )
    {
        haliFree( ptrMpiInterfaceCfgPage );
        return FALSE;
    }

    // Copy only the header into the header in global structure
    haliMemcpy( &(gMpiMgmtAccessConfig.Header), ptrMpiInterfaceCfgPage, configHeaderSize );

    // Find the size of MPI management access control configuration page without header
    pageSizeWoHeader = pageSizeTotal - configHeaderSize;

    // Find the size of configuration structure for one host port
    portConfigSize = sizeof(MPI_MGMT_ACCESS_CONFIGURATION_PORT);

    /* The configuration page size without header must be greater than or equal to the minimum
     * expecetd size.
     */
    if( pageSizeWoHeader < (gMpiMgmtAccessConfig.Header.NumHostPorts * portConfigSize) )
    {
        haliFree( ptrMpiInterfaceCfgPage );
        FW_TRACE0_MACRO( HALI_TRACE_SEVERITY_INFO,
                         FW_TRACE_STR_MPI_ACCESS_CONFIG_INVALID,
                         FW_TRACE_MASK_GENERAL );
        return FALSE;
    }

    // Allocate memory to store the array of port configuration.
    gMpiMgmtAccessConfig.PtrHostPortConfig = haliCalloc( HALI_MEMORY_ID_IMEM,
                                                         gMpiMgmtAccessConfig.Header.NumHostPorts,
                                                         portConfigSize );
    if( gMpiMgmtAccessConfig.PtrHostPortConfig == NULL )
    {
        haliFree( ptrMpiInterfaceCfgPage );
        return FALSE;
    }

    // Copy the array of port configurations to the global structure
    haliMemcpy( gMpiMgmtAccessConfig.PtrHostPortConfig, ptrMpiInterfaceCfgPage + configHeaderSize,
                portConfigSize * gMpiMgmtAccessConfig.Header.NumHostPorts );

    // Free the temporary buffer
    haliFree( ptrMpiInterfaceCfgPage );

    FW_TRACE1_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                     FW_TRACE_STR_MPI_ACCESS_CONFIG_PAGE_READ,
                     FW_TRACE_MASK_GENERAL,
                     gMpiMgmtAccessConfig.Header.NumHostPorts );

    return TRUE;
}

/**
 * @Name: mpiCheckMgmtAccessControlFlag()
 *
 * @Description: This function checks whether port tied to the specified
 *               MPT number has specified configuration enabled.
 *
 * @param IocNum - Function which posted the request to the IOC.
 * @param ControlFlag - The configuration to check
 *
 * @retval TRUE - If the specified flag is set.
 * @retval FALSE - If the specified flag is not set.
 */
BOOL mpiCheckMgmtAccessControlFlag( const U32 IocNum,
                                    const U8 ControlFlag )
{
    U8 hostPortNum;
    U8 numHostPorts;
    U8 configIndex;

    // Get the number of host port configuration available in MPI Management Access Control Page
    numHostPorts = gMpiMgmtAccessConfig.Header.NumHostPorts;
    if( numHostPorts == 0 )
    {
        return FALSE;
    }

    // Find the host port this IOC is assigned to
    hostPortNum = pmgiGetMptAssignedHostPort( IocNum );

    for( configIndex = 0; configIndex < numHostPorts; configIndex++ )
    {
        /* Check whether there is a configuration for the requested host port. If yes, check
         * whether the MpiMgmtAccessControlFlag is set to the configuration passed.
         */
        if( ( hostPortNum == gMpiMgmtAccessConfig.PtrHostPortConfig[configIndex].HostPortNum ) &&
            ( gMpiMgmtAccessConfig.PtrHostPortConfig[configIndex].MpiMgmtAccessControlFlag == ControlFlag) )
        {
            return TRUE;
        }
    }

    return FALSE;
}

/**
 * @Name: mpiCheckReadWriteAccessDisabled()
 *
 * @Description: This function checks whether the specified read write buffer ID
 *               access is disabled for the specified IOC number.
 *
 * @param IocNum - Function which posted the request to the IOC
 * @param BufferID - Buffer identifier
 * @param RwBufferOp - Indicates whether it is read or write buffer operation
 *
 * @retval TRUE - If the specified operation is disabled
 * @retval FALSE - If the specified operation is not disabled
 */
BOOL mpiCheckReadWriteAccessDisabled( const U32 IocNum,
                                      const RW_BUFFER_ID BufferID,
                                      const RW_BUFFER_OPERATION RwBufferOp )
{
    PTR_MPI_MGMT_ACCESS_CONFIGURATION_PORT ptrHostPortConfig;
    BOOL status= FALSE;
    U8 hostPortNum;
    U8 numHostPorts;
    U8 configIndex;

    /* Confirm whether the MPI management access configuration is set to
     * MPI_MGMT_ACCESS_CONFIG_LIMITED_FUNCTIONALITY.
     */
    if( mpiCheckMgmtAccessControlFlag( IocNum, MPI_MGMT_ACCESS_CONFIG_LIMITED_FUNCTIONALITY ) == FALSE )
    {
        return FALSE;
    }

    // Get the number of host port for which configuration is available
    numHostPorts = gMpiMgmtAccessConfig.Header.NumHostPorts;

    // Find the host port this IOC is assigned to
    hostPortNum = pmgiGetMptAssignedHostPort( IocNum );

    for( configIndex = 0; configIndex < numHostPorts; configIndex++ )
    {
        // Get the pointer to the next configuration
        ptrHostPortConfig = &(gMpiMgmtAccessConfig.PtrHostPortConfig[configIndex]);
        if( hostPortNum == ptrHostPortConfig->HostPortNum )
        {
            status = readWriteBufferIdAccessDisabled( &(ptrHostPortConfig->readWriteAccessConfig),
                                                      BufferID,
                                                      RwBufferOp );
        }
    }

    if( status == TRUE )
    {
        FW_TRACE3_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                        FW_TRACE_STR_MPI_ACCESS_BUF_ID_ACCESS_DIS,
                        FW_TRACE_MASK_GENERAL,
                        IocNum, BufferID, RwBufferOp );
    }

    return status;
}
