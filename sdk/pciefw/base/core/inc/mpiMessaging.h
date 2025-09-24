/***************************************************************************
 *                                                                         *
 *  (c) 2015-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  mpiMessaging.h
 *          Title:  MPI Messaging Thread Header
 *     Programmer:  Mike Kopps
 *  Creation Date:  15 June 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------
 *  09/03/24  VPK   DCSG01744004: Added support for MPI management access configuration
 *  05/06/22  SR    DCSG01200494: Add macro for host diag buffer header gen version.
 *  04/18/22  SR    DCSG01173756: Add function protoype for mpiHostDiagBufRelease().
 *  10/25/21  AD    DCSG00920238: Enable host diagnostic buffer support in Atlas 2
 *  12/19/19  SAN   PEXSW-1553: Remove no longer used mpiMsgHandlerUnhandled()
 *  10/14/19  VP    PEXSW-1458: Updated IOC structures to track MPI IOs
 *  03/09/17  SAN   SCGCQ01261251: Change HALI_NUM_IOCS_MAX -> HALI_MAX_IOC
 *  12/09/16  BP    SCGCQ01213755: Replaced SAS_ADDRESS struct with U64.
 *  09/13/16  BP    SCGCQ00897915: Added support for diag buffers.
 *  06/28/16  BP    SCGCQ01091636: Added return to mpiPortEnable()
 *  05/17/16  KAM   SCGCQ01088830: Remove MPI_SES_ENABLED
 *  05/11/16  KAM   SCGCQ00896527: Updates to support SCSI IO
 *  02/09/16  JTC   SCGCQ01029840: Added registration for FMU resets and processing
 *                  of those reset.
 *  12/14/15  JTC   SCGCQ00897913: Add function to obtain enclosure info and
 *                  extend the per IOC management structures.
 *  12/11/15  JTC   SCGCQ00896528: Add SCSI Task Management.
 *  08/27/15  JTC   SCGCQ00896526: Add Port Facts, Port Enable, Event Notification
 *                  request handling and the required MPI Events
 *  06/15/15  MJK   SCGCQ00873310: Initial version
 *
 * Description
 * ------------
 *  This file contains top level management of the MPI messaging threads.
 *  Actual message handlers will be in a different file.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _MPI_MESSAGING_H
#define _MPI_MESSAGING_H

#include "scsiCmdHandler.h"
#include "readWriteBuffer.h"

/* Turning off IO loopback as there is no mechanism to just send a SCSI IO Reply
 * descriptor.  The current method requires an MPI Reply Frame, which is only
 * needed for SCSI IOs during failures, when SenseData is available, or data underruns. */
#define MPI_IO_LOOPBACK                                 (0)
#if MPI_IO_LOOPBACK
    /* Size of the loopback buffer.  This is a fake buffer. */
    #define MPI_MSG_LOOPBACK_BUFFERSIZE                 (0x8000)
    #define MPI_MSG_HDLR_NO_LOOPBACK                    (0)
    #define MPI_MSG_HDLR_LOOPBACK                       (1)
    #define MPI_MSG_HDRL_LOOPBACK_NO_DMA                (2)
#endif

/* Macro to turn on validating the SCSI IO request and SGLs.  Only used for
 * driver and utility bring up. */
#define MPI_VALIDATE_SCSIO_MSG                          (0)
#if MPI_VALIDATE_SCSIO_MSG
    #error "Not done patching up the MPI SCSI IO validation code for Dragon FW"
#endif

/** Generally will use a virtual PHY to expose the virtual devices (i.e. the
 *  SES). */
#define MPI_VIRTUAL_PHY_ENABLED                 (1)

/**
 * Took the below definitions from pliDefs.h, which are heavily used in PL
 * controlled dynamic Config Pages (e.g. SASDevicePage0).  These are the only
 * ones needed from that file, and they are simple enough to not warrant sucking
 * the entire file into this project.
 *
 * Until further notice pliDefs.h won't be used in this FW.
 */
#ifndef PLI_DEFS_H_INCLUDED /* The define guard used in pliDefs.h */
/** Definitions for PL Devhandles */
typedef U16 PLI_DEV_HANDLE;
#define PLI_DEV_INVALID_HANDLE  (0)
#endif /* PLI_DEFS_H_INCLUDED */

/** MPI message handler thread instances */
#define MPI_MSG_HLR_THREAD_NUM                  (2)
/** Special value to indicate a thread number is invalid. */
#define MPI_THREAD_NUM_INVALID_THREAD           (0xFF)
/**
 * Maximum number of MPI Request threads.
 * Due to how the TM event signaling is designed, the maximum number of threads
 * is 32.  An event bit is assigned to each thread with a TM that is aborting a
 * request and there are only 32-bits for the event structure. */
#define MPI_NUM_THREADS_MAX                     (32)
/** MPI Command Handler Thread name */
#define MPI_MSG_HLR_THREAD_NAME                 "MPI Message Handler"

/** Number of Ports avilable to each host */
#define MPI_NUMBER_PORTS                        1

#if MPI_VIRTUAL_PHY_ENABLED
/** The DevHandle assigned to the only PHY */
#define MPI_PHY_DEV_HANDLE                      (0x0001)
/** The DevHandle assigned to the SES */
#define MPI_SES_DEV_HANDLE                      (0x0002)
/** The maximum valid DevH number...for now. */
#define MPI_DEV_HANDLE_MAX_NUMBER               (0x0002)
#else
/** The DevHandle assigned to the SES */
#define MPI_SES_DEV_HANDLE                      (0x0001)
/** The maximum valid DevH number...for now. */
#define MPI_DEV_HANDLE_MAX_NUMBER               (0x0001)
#endif /* MPI_VIRTUAL_PHY_ENABLED */

/** The "direct attach" enclosure handle, which is the "controller" itself. */
#define MPI_DIRECT_ATTACH_ENCL_HANDLE           (0x0001)


/** Structure to track MPI flag information per IOC. */
typedef struct _MPI_IOC_INFO_FLAGS
{
    union
    {
        struct
        {
            U32 ResetOccurred       : 1;    /**< A reset occurred on this IOC.  Post-reset
                                              *  preparation is required. */
            U32 PortEnable          : 1;    /**< An MPI Port Enable was successfully executed */
            U32 AutoPortConfig      : 1;    /**< Whether AutoPort Config is enabled or disabled. */
#if MPI_VIRTUAL_PHY_ENABLED
            U32 PhyEnabled          : 1;    /**< The PHY is enabled or disabled. */
            U32 Reserved            :28;    /**< Reserved */
#else
            U32 Reserved            :29;    /**< Reserved */
#endif
        } Bits;
        U8 Byte[4];
        U32 DWord;
    } u;
} MPI_IOC_INFO_FLAGS, *PTR_MPI_IOC_INFO_FLAGS;

/** Structure to track MPI information per IOC. */
typedef struct _MPI_IOC_INFO
{
    MPI_IOC_INFO_FLAGS  Flags;                                          /**< Flags to track per IOC. */
    U32                 EventMasks[MPI2_EVENT_NOTIFY_EVENTMASK_WORDS];  /**< Event masks per IOC. */
    U32                 CmdRxCount;                                     /**< count of MPI requests received */
    U32                 CmdTxCount;                                     /**< count of MPI responses sent */
    U64                 sasAddr;                                        /**< SAS Address of VSES */
} MPI_IOC_INFO, *PTR_MPI_IOC_INFO;

/** Structure to track MPI information per thread. */
typedef struct _MPI_THREAD_INFO_BIT_FIELDS
{
    union
    {
        struct
        {
            U32 ThreadRunning   : 1;    /**< The thread is running. */
            U32 ProcessingReq   : 1;    /**< A request is being processed by this thread. */
            U32 ReqAborted      : 1;    /**< The request was aborted. */
            U32 Reserved1       : 5;    /**< Reserved */
            U32 AbortingThread  : 8;    /**< The thread number of the thread that aborted the request. */
            U32 AbortingReqCount: 8;    /**< The number of requests this one must abort.
                                             Decremented by each thread that responds.
                                             Each thread is of equal priority and gives up control, so
                                             there is no need for a semaphore. */
            U32 Reserved2       : 8;    /**< Reserved */
        } Bits;
        U8 Byte[4];
        U32 DWord;
    } u;
} MPI_THREAD_INFO_BIT_FIELDS, *PTR_MPI_THREAD_INFO_BIT_FIELDS;

/** Structure to track MPI information per thread. */
typedef struct _MPI_THREAD_INFO
{
    MPI_THREAD_INFO_BIT_FIELDS  BitFields;      /**< Bit field information on the thread's request */
    PTR_MSG_IOC                 PtrMsg;         /**< Pointer to the current MPI request/response. */
    U32                         TransferCount;  /**< Number of bytes transferred during an IO */
} MPI_THREAD_INFO, *PTR_MPI_THREAD_INFO;

/** This is the number of microseconds for a TM submitted to be timed out.
 *  This is fixed in the controller (4 seconds). */
#define MPI_TASK_MANAGEMENT_TIMEOUT_MICROSEC        (4000000)

/** Structure to track MPI information   */
typedef struct _MPI_INFO
{
    U8                      NumThreads;                 /**< The current number of threads. */
#if MPI_IO_LOOPBACK
    U8                      LoopbackLevel;              /**< The loopback level.  Only use for testing. */
#endif
    MPI_IOC_INFO            IocInfo[HALI_MAX_IOC];      /**< Information on an IOC basis */
    PTR_MPI_THREAD_INFO     PtrMpiThreadInfo;           /**< Configuration and status information for each thread. */
    HALI_OS_HANDLE          OsTmThreadEvent;            /**< Bit field of threads processing a TM.  Max 32 threads. */
}MPI_INFO, *PTR_MPI_INFO;


/* Definitions related to MPI diagnostic buffers */

/** The first header in an MPI diagnostic buffer (see DIAG_BUFFER_HEADER).
 *  It primarily defines firmware-related information for the buffer. */
typedef struct _DIAG_BUFFER_START
{
    U32     Size;               /**< 00h - Combined size of buffer headers and data */
    U32     DiagVersion;        /**< 04h - Set to DIAG_BUFFER_START_VERSION */
    U8      BufferType;         /**< 08h - MPI BufferType */
    U8      ExtendedType;       /**< 09h - MPI Extended BufferType */
    U8      Reserved[2];        /**< 0Ah */
    U32     HwVersion   :24;    /**< 0Ch - Platform-specific hardware version */
    U32     Generation  : 8;    /**<       Diag buffer generation */
    U32     FwVersion;          /**< 10h - Platform-specific firmware version */
    U32     Cookie;             /**< 14h - Set to DIAG_COOKIE_VAL */
} DIAG_BUFFER_START, *PTR_DIAG_BUFFER_START;

/** The second header in an MPI diagnostic buffer (see DIAG_BUFFER_HEADER).
 *  It primarily defines the layout of the buffer data that follows. */
typedef struct _DIAG_HEADER_TRACE
{
    U32     Size;                    /**< 00h - Size of this header and buffer data */
    U16     Type;                    /**< 04h - MPI buffer type */
    U8      Version;                 /**< 06h - Set to DIAG_HEADER_TRACE_VERSION */
    U8      Reserved1;               /**< 07h */
    U32     DebugStringSize     :31; /**< 08h - Size of debug strings in bytes */
    U32     DebugStringEmbedded :1;  /**<       Set to 1 when debug strings are present */
    U32     StartingOffset;          /**< 0Ch - Offset from end of header to first segment */
} DIAG_HEADER_TRACE, *PTR_DIAG_HEADER_TRACE;

/** The layout of the remote MPI diagnostic buffer. The length of the Buffer
 *  is defined by the host. The Buffer is composed of the debug strings followed
 *  by multiple segments (see DIAG_BUFFER_SEGMENT). */
typedef struct _DIAG_BUFFER_HEADER
{
    DIAG_BUFFER_START StartHeader;  /**< Initial FW header */
    DIAG_HEADER_TRACE TraceHeader;  /**< Buffer definitions header */
    U32 Buffer[1]; /**< Debug strings and trace segments */
} DIAG_BUFFER_HEADER, *PTR_DIAG_BUFFER_HEADER;

/** The size of a full segment of the diagnostic buffer */
#define DIAG_BUFFER_SEGMENT_SIZE                (0x4000)
/** The layout of a single segment in an MPI diagnostic buffer. Multiple
 *  segments comprise the diagnostic buffer, following the buffer's headers. */
typedef struct _DIAG_BUFFER_SEGMENT
{
    U32 Data[BYTES_TO_DWORDS(DIAG_BUFFER_SEGMENT_SIZE) - 3]; /**< Trace data */
    U32 EntryCount; /**< Number of entries in Data */
    U64 TimeStamp;  /**< System timestamp of last segment update */
} DIAG_BUFFER_SEGMENT, *PTR_DIAG_BUFFER_SEGMENT;

/** Struct for diagnostic buffer, tracking their use and current state */
typedef struct _DIAG_BUFFER_CONFIGURATION
{
    BOOL IsActive;         /**< Indicates entry is valid and active */
    U32 IocNum;            /**< Associated IOC number */
    U32 TotalSegments;     /**< Total number of diagnostic buffer segments */
    U32 ActiveSegment;     /**< Current segment number being populated */
    U32 PositionInSegment; /**< Current dword position within active segment */
    U32 TransferLength;    /**< Total bytes transferred to IOC */
    U32 NumEntries;        /**< Number of entries in active segment */
    U64 HostBufferAddr;    /**< Address of PCIe Host */
} DIAG_BUFFER_CONFIGURATION, *PTR_DIAG_BUFFER_CONFIGURATION;

/** Header type for diagnostic buffer trace header */
#define DIAG_HEADER_TYPE_TRACE                  (0x03)
/** Version number for diagnostic buffer trace header */
#define DIAG_HEADER_TRACE_VERSION               (0x00)
/** Version number for diagnostic buffer start header */
#define DIAG_BUFFER_START_VERSION               (0x01000000)
/** Cookie value for diagnostic buffer start header */
#define DIAG_COOKIE_VAL                         (0x4742444C)

/* DIAG_BUFFER_START Generation codes */
#define DIAG_BUFFER_START_GENERATION_GEN2       (0x00) /**< Generation 2 code   */
#define DIAG_BUFFER_START_GENERATION_GEN3       (0x01) /**< Generation 3 code   */
#define DIAG_BUFFER_START_GENERATION_GEN35      (0x02) /**< Generation 3.5 code */
#define DIAG_BUFFER_START_GENERATION_GEN4       (0x03) /**< Generation 4 code   */
#define DIAG_BUFFER_START_GENERATION_GEN5       (0x04) /**< Generation 5 code   */

/* MPI management access configurations */
#define MPI_MGMT_ACCESS_CONFIG_FULL_FUNCTIONALITY     (0x00) /**< All the functionalities supported over MPI are allowed */
#define MPI_MGMT_ACCESS_CONFIG_NO_FUNCTIONALITY       (0x01) /**< SES device is not exposed to host over MPI */
#define MPI_MGMT_ACCESS_CONFIG_LIMITED_FUNCTIONALITY  (0x02) /**< SES device is exposed to host and all the SCSI commands supported
                                                                  are allowed, but the read write buffer access depends on the
                                                                  configuration in MPI Management Access Control Page */

/**
 * @Name: mpiMessagingInit
 *
 * @Description: Initializes the MPI message handling threads.  There is no way
 *               currently to terminate threads.  Repeated calls to this function
 *               will generate addtional threads to those already running.  This
 *               function will create as many threads as it can, up to the number
 *               provided as a parameter.  If a thread cannot be created, the
 *               function will stop attempting to create new threads.  It is the
 *               responsibility of the caller to deal with insufficient threads
 *               as it may be useful to allow the system to continue to function
 *               in this situation, or it may not be a big issue.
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
 */
U8 mpiMessagingInit( const U8  NumThreads,
                     const U32 ThreadPriority,
                     const U32 ThreadPremptThresh,
                     const U32 ThreadStackSize );


/**
 * @Name: mpiMessagingThread
 *
 * @Description: This is the main function for threads handling MPI messaging.
 *               This function requests a MPI request message from the HAL, and
 *               then passes it to be handled by the appropriate message handler
 *               function.  It then passes the reply back to the HAL to transmit
 *               the reply message back to the host.
 *
 * @param ThreadNum Initialization parameter for the thread.  Identifies the
 *                  thread number to allow print tracing if needed.
 */
void mpiMessagingThread( U32 ThreadNum );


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
U32 mpiMsgHandlerPortFacts( const U32 IocNum, PTR_MSG_IOC PtrMsg );


/**
 * @Name: mpiMsgHandlerPortEnable
 *
 * @Description: Process the MPI Port Enable request and start the MPI SAS
 *              Discovery for the driver to discover the devices being exposed
 *              through the MPI interface.
 *
 * @param IocNum Function which posted the request to the IOC.
 * @param PtrMsg Pointer to the message containing the request.  The function
 *               will overwrite the request and place the reply in this message.
 *
 * @return U32 The length of the MPI Reply Frame in bytes.  0 means there is no
 *         reply frame for the caller to transmit.
 */
U32 mpiMsgHandlerPortEnable( const U32 IocNum, PTR_MSG_IOC PtrMsg );


/**
 * @Name: mpiPortEnable
 *
 * @Description: Transmits the required MPI Events for Port Enable.
 *
 * @param IocNum The host interface to which the IOC must send the event.
 *
 * @return Status of port enable (HALI_PCIE_STATUS_SUCCESS if successful).
 */
HALI_PCIE_STATUS mpiPortEnable( const U32 IocNum );


/**
 * @Name: mpiMsgHandlerScsiIo
 *
 * @Description: Passes an MPI SCSI IO to the proper subsystem, and returns the
 *               proper error if rejected by the subsystem.
 *
 * @param IocNum Function which posted the request to the IOC.
 * @param PtrMsg Pointer to the message containing the request.  The function
 *               will overwrite the request and place the reply in this message.
 *
 * @return U32 The length of the MPI Reply Frame in bytes.  0 means there is no
 *         reply frame for the caller to transmit.
 */
U32 mpiMsgHandlerScsiIo(  const U32 IocNum, PTR_MSG_IOC PtrMsg );


/**
 * @Name: mpiGetDirectAttachEnclInfo
 *
 * @Description: Obtains the direct attach enclosure information (the controller
 *               itself)
 *
 * @param PtrStartSlot Pointer to save the starting slot number
 * @param PtrNumSlots Pointer to save the number of slots
 * @param PtrNumPhys Pointer to save the number of PHYs
 * @param PtrELI Pointer to save the ELI
 */
void mpiGetDirectAttachEnclInfo(PU8 PtrStartSlot, PU8 PtrNumSlots, PU8 PtrNumPhys, PU64 PtrELI);


/**
 * @Name: mpiMsgHandlerTaskMgmt
 *
 * @Description: Processes an MPI SCSI Task Management and performs the
 *               specified task type.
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
U32 mpiMsgHandlerTaskMgmt( const U32 IocNum, PTR_MSG_IOC PtrMsg );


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
U32 mpiMsgHandlerEventNotification( const U32 IocNum, PTR_MSG_IOC PtrMsg );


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
U32 mpiMsgHandlerDiagBufPost( const U32 IocNum, PTR_MSG_IOC PtrMsg );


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
U32 mpiMsgHandlerDiagBufRelease( const U32 IocNum, PTR_MSG_IOC PtrMsg );


/**
 * @Name: mpiInitIocInfoAutoPortEnable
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
void mpiInitIocInfoAutoPortEnable(const U32 IocNum);


/**
 * @Name: mpiResetCallback
 *
 * @Description: This is the callback function registered to receive FMU resets,
 *               and pass this information on to an MPI thread.
 *
 * @param PtrCallbackData A pointer to a structure containing the relevant reset
 *                        information like the reset type and the IocNum.
 */
void mpiResetCallback(void * PtrCallbackData);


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
                        U32 BufferNumBytes, void *PtrTransportSpecificData );


/**
 * @Name: mpiScsiIoSendSenseData
 *
 * @Description: Prepare sense data and send it to a host.
 *
 * @param PtrResponse  The SCSI response structure.
 * @param PtrMsg  Pointer to the message containing the request.  The same pointer is
 *                also used for replies so this routine should be called while it is
 *                still being treated as a request.
 *
 * @retval TRUE if the sense data was successfully transferred
 * @retval FALSE if there was a failure
 */
BOOL mpiScsiIoSendSenseData( PTR_SCSI_CMD_RESPONSE PtrResponse, PTR_MSG_IOC PtrMsg );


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
 */
BOOL mpiScsiIoSendResponse( PTR_SCSI_CMD_RESPONSE PtrResponse, void *PtrTransportSpecificData );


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
                            );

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
                             const U32 NumEntries );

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
void mpiHostDiagBufReleaseCallback(U32 IocNum);

/**
 * @Name: mpiMgmtAccessConfigInit()
 *
 * @Description: This function reads the MPI Management Access Control Page and
 *               initializes the global structure.
 *
 * @retval TRUE - If the initialization was successful.
 * @retval FALSE - If the initialization was not successful.
 */
BOOL mpiMgmtAccessConfigInit( void );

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
                                    const U8 ControlFlag );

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
                                      const RW_BUFFER_OPERATION RwBufferOp );

#endif /* _MPI_MESSAGING_H */

