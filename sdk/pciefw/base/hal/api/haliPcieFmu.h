/***************************************************************************
 *                                                                         *
 *  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliPcieFmu.h
 *          Title:  HAL Fusion Messaging Unit API
 *     Programmer:  Mike Kopps
 *  Creation Date:  20 March 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------
 *  02/27/24  VP    DCSG01665417: CSET DCSG01616052: Add prototype to check if MID is under reset
 *  06/01/23  KB    DCSG01494059: Add structure to write MPT section to coredump
 *  09/01/22  AD    DCSG01310735: Add API to clear the IOP Reset bit
 *  04/18/22  SR    DCSG01173756: Add fun protoype for haliHostDiagBufferReleaseCallback.
 *  05/29/19  HS    PEXSW-1206: Add doxygen module description.
 *  04/30/19  HS    PEXSW-1000: Move non functional API under macro
 *                  PCI4_ARM_FW_API_UNSUPPORTED
 *  06/21/17  BP    SCGCQ01289013: Add functions for IRQ coalescing access.
 *  07/05/16  SAN   SCGCQ00871820: Add MSI-X max vectors reported definition
 *  06/20/16  SAN   SCGCQ01065897: Add reset type parameter to haliPcieFmuReset()
 *  06/16/16  BP    SCGCQ01002880: Split out haliFrameGetSize() for reply,
 *                                 request, and chain frames.
 *  05/11/16  KAM   SCGCQ00896527: Updated haliFrameFree() function prototype
 *  04/19/16  BP    SCGCQ01051249: Cleaned up Doxygen tags.
 *  02/09/16  JTC   SCGCQ01029840: Added haliPcieFmuResetRegisterCallback and
 *                  its callback structure.
 *  12/30/15  JTC   SCGCQ00896528: Add haliSMID2LMID
 *  09/24/15  JTC   SCGCQ00923453: Added haliMpiGetNumIocs and haliMpiScsiIoSuccess
 *  08/27/15  JTC   SCGCQ00896526: Added haliMpiMsgHandlerEventNotification
 *  06/29/15  MJK   SCGCQ00878852: Added haliPCIeFmuFault.
 *  05/12/15  MJK   SCGCQ00858158: Move to HALI_PCIE_STATUS enum.
 *  04/23/15  MJK   SCGCQ00852662: Move file to HAL and update function names to
 *                  match HAL Interface.
 *  03/20/15  MJK   SCGCQ00845787: Initial version for Tiger
 *
 * Description
 * ------------
 *  This file contains FMU/MPT interface APIs
 *
 *-------------------------------------------------------------------------
 */
#ifndef FMU_API_H_INC
#define FMU_API_H_INC

/** @addtogroup haliPcieFmu FMU and MPT Interface API
 *  Provides the structures and functions necessary
 *  to access FMU/MPT Interfaces.
 *  @{ */


/**
 * Provides a list of avilable subsystems resources may be requested by
 */
typedef enum _FMUI_SUBSYSTEM
{
    /** Fusion Messaging Unit */
    FMUI_SUBSYSTEM_FMU,
    /** IO Processor */
    FMUI_SUBSYSTEM_IOP,
    /** SAS Protocol Layer */
    FMUI_SUBSYSTEM_PL
} FMUI_SUBSYSTEM, *PTR_FMUI_SUBSYSTEM;

/**
 * List of entities which may own a resource frame
 */
typedef enum _FMUI_OWNER
{
    /** Resource frame is on the free list */
    FMUI_OWNER_FREE,
    /** Owned by the IO Processor  */
    FMUI_OWNER_IOP,
    /** Owned by the PL */
    FMUI_OWNER_PL,
    /** Owned by User1 Layer */
    FMUI_OWNER_USER1,
    /** Owned by User2 Layer */
    FMUI_OWNER_USER2
}FMUI_OWNER, *PTR_FMUI_OWNER;

/**
 *  Type definitions for identifying a message frame
 */
typedef U16      FMU_MID;
typedef FMU_MID *PTR_FMU_MID;


/**
 * MPT debug command state
 */
typedef enum _HALI_MPT_CMD_DBG_STATE
{
    MPT_CMD_DBG_STATE_INIT             = 0x0,
    MPT_CMD_DBG_STATE_PUT_OS_QUEUE     = 0x1,
    MPT_CMD_DBG_STATE_GET_OS_QUEUE     = 0x2,
    MPT_CMD_DBG_STATE_COMPLETED        = 0x3,
    MPT_CMD_DBG_STATE_DB_ENTRY         = 0x4,
    MPT_CMD_DBG_STATE_DB_EXIT          = 0x5,
    MPT_CMD_DBG_STATE_MAX              = 0x6
} HALI_MPT_CMD_DBG_STATE, *PTR_HALI_MPT_CMD_DBG_STATE;


/**
 * Structure for tracking each MPT command
 */
typedef struct _MPT_CMD_TRACK_ENTRY
{
    U8                      Function;    /* Function code from message request header */
    U8                      State;       /* Debug state of lmid */
    U8                      IocNum;      /* IOC whose request is put into given lmid */
    U8                      Reserved;    /* Reserved for padding or future use */
    U32                     Cdb;         /* CDB of SCSI request */
    FMU_MID                 Smid;        /* Corresponding system message identifier for given local message identifier*/
    FMU_MID                 Lmid;        /* local message indentifier of MPI */
}MPT_CMD_TRACK_ENTRY, *PTR_MPT_CMD_TRACK_ENTRY;


/** Define for an invalid message frame */
#define FMUI_INVALID_MID    (0)

/** Define for specifying all IOCs in the system should have the requested
 *  action taken upon.
 */
#define FMUI_IOC_NUM_ALL    (0xFFFFFFFF)

/**
 * Number of MSI-X vector supported that is reported to a host via
 * the MSI-X capability of the synthetic MPT endpoint.
 * NOTE: The value must be a valid number of MSI-X vectors, which
 *       is a value from 1-2048 per PCI specification. The value,
 *       however, should take into account hardware limitations, which
 *       could be 16, for example. Additionally, the host-side MPT driver
 *       might make assumptions of additional features if more vectors
 *       are reported, such as combined reply queue support if 8+ vectors.
 */
#define HALI_FMU_MAX_MSI_VECTORS_REPORTED       1




/**
 * @Name: haliMpiMsgReply
 *
 * @Description: This function is called to submit a reply to a request.
 *               This function will direct the reply to the appropriate location:
 *               the doorbell, the reply queues, or an internal requester.  This
 *               function will free the message frame used to contain the reply.
 *               This function will fill out the MsgLength field in the MPI
 *               Default Reply header on behalf of the caller.  Once this
 *               function returns, the caller may not take any actions with
 *               PtrMsg as it may be reused for a different request.
 *
 * @param IocNum Function which posted the request to the IOC.
 * @param Mid Message ID of the reply message.
 * @param PtrMsg Pointer to the message containing the reply message.  This
 *               should match the original request message received.
 * @param MsgLength Contains the number of bytes in the reply message.  This
 *                  value must be a multiple of 4 to avoid undefined behavior.
 *
 * @retval HALI_PCIE_STATUS_SUCCESS
 * @retval HALI_PCIE_STATUS_FAILURE
 * @retval HALI_PCIE_STATUS_IN_PROGRESS
 *
 * @note This function can get blocked and therefore must not be called from an
 *       ISR context.
 */
HALI_PCIE_STATUS haliMpiMsgReply( const U32 IocNum,
                                  FMU_MID Mid,
                                  PTR_MSG_IOC PtrMsg,
                                  U32 MsgLength );

/**
 * @Name: haliMpiEventSend
 *
 * @Description: This function is called to submit a MPI event to the hardware
 *               for transmission to the desired host.  This function will free
 *               the message frame used to contain the reply.  This function will
 *               fill out the MsgLength field in the MPI Event Reply header on
 *               behalf of the caller.  Once this function returns, the caller
 *               may not take any actions with PtrMsg as it may be reused for a
 *               different request.
 *
 * @param IocNum Host number to send the event to.
 * @param Mid Message ID of the event message.
 * @param PtrMsg Pointer to the message containing the event.
 * @param MsgLength Contains the number of bytes in the event message.  This
 *                  value must be a multiple of 4 to avoid undefined behavior.
 *
 * @retval HALI_PCIE_STATUS_SUCCESS The event was sent to the host
 * @retval HALI_PCIE_STATUS_TIMEOUT There was a timeout waiting for the critical
 *          section.
 * @retval HALI_PCIE_STATUS_RESOURCE_UNAVAILABLE If there was no room on the
 *          reply queue.  The request may be tried again after a delay.
 * @retval HALI_PCIE_STATUS_IN_PROGRESS If the reply was queued to be sent
 *          later. This may be considered a successful reply.
 */
HALI_PCIE_STATUS haliMpiEventSend( const U32 IocNum,
                                   FMU_MID Mid,
                                   PTR_MSG_IOC PtrMsg,
                                   U32 MsgLength );

/**
 * @Name: haliMpiGetRequestMessage
 *
 * @Description: This function is called to retrieve a request message frame from
 *               the OS queue to be processed.  Message handler threads should
 *               call this function to access the OS queue containing host
 *               requests.  This function will block until a request is
 *               available.  The request message may originate from either the
 *               doorbell or the request queues.  Handlers of messages should
 *               fill the reply into the same message as the request so the
 *               replies may be directed to the correct location.
 *
 * @param PtrIocNum Pointer to a memory location where the requesting IOC number
 *                  is to be copied.  This parameter may be deleted in future
 *                  revisions.
 * @param PtrPtrMsg Pointer to a memory location where the request frame pointer
 *                  is to be copied.
 * @param PtrMid    Pointer to a memory location to store the request message
 *                  id.
 *
 */
void haliMpiGetRequestMessage( PU32 PtrIocNum, PTR_MSG_IOC *PtrPtrMsg, PTR_FMU_MID PtrMid );

/**
 * @Name: haliFrameAlloc
 *
 * @Description: This function is called to allocate a message frame.
 *
 * @param SubSystem Identifies the firmware subsystem which is requesting the
 *                  frame.  This will set the frame owner and the frame source.
 * @param PtrPtrMsg Pointer to a location to store the pointer to the allocated
 *                  frame.
 * @param PtrMid    Pointer to a location to store the allocated frame's message
 *                  ID.
 * @param WaitForFrame If TRUE, this function will block until a message
 *                     frame becomes available if one is not immediately
 *                     available. If FALSE, this function will return
 *                     immediately with an error if a message frame was
 *                     unable to be allocated.
 *
 * @retval HALI_PCIE_STATUS_SUCCESS A message frame was successfully allocated
 * @retval HALI_PCIE_STATUS_RESOURCE_UNAVAILABLE A message frame could not be
 *         allocated at this time.
 */
HALI_PCIE_STATUS haliFrameAlloc( FMUI_SUBSYSTEM SubSystem,
                                 PTR_MSG_IOC *PtrPtrMsg,
                                 PTR_FMU_MID PtrMid,
                                 const BOOL WaitForFrame );

/**
 * @Name: haliFrameFree
 *
 * @Description: This function is called to free a message frame.
 *
 * @param PtrMsg Pointer to the frame to be freed.   If this is NULL, Mid will
 *               be used.
 * @param Mid Message Id for the frame to be freed.  If this is 0, PtrMsg will
 *            be used.
 *
 * @retval HALI_PCIE_STATUS_SUCCESS If the frame was freed.
 * @retval HALI_PCIE_STATUS_INVALID_PARAMETER If the passed in parameters did
 *         not contain a frame
 *
 * @note This function contains multiple returns.
 */
HALI_PCIE_STATUS haliFrameFree( PTR_MSG_IOC PtrMsg, FMU_MID Mid );

#ifdef PCI4_ARM_FW_API_UNSUPPORTED
/**
 * @Name: haliFrameSetOwner
 *
 * @Description: This function is called to change the owner of a frame. The
 *               ownership can be used to track the frames progress through
 *               firmware. It is primarily used for debug and error checking
 *               purposes.  When frames are freed, they must have the owner set
 *               to IOP.
 *
 * @param Mid Message ID of the frame to set the owner on
 * @param Owner Identifies the new firmware owner which is responsible for the
 *              frame.
 *
 * @retval HALI_PCIE_STATUS_SUCCESS if the ownership was set correctly
 */
HALI_PCIE_STATUS haliFrameSetOwner( FMU_MID Mid, FMUI_OWNER Owner );
#endif

/**
 * @Name: haliFrameGetRequestSize
 *
 * @Description: This function is called to determine the size of message frames.
 *
 * @return U32 Number of bytes in a request message frame.
 */
U32 haliFrameGetRequestSize( void );

/**
 * @Name: haliFrameGetReplySize
 *
 * @Description: This function is called to determine the size of message frames.
 *
 * @return U32 Number of bytes in a reply message frame.
 */
U32 haliFrameGetReplySize( void );

/**
 * @Name: haliFrameGetChainSize
 *
 * @Description: This function is called to determine the size of message frames.
 *
 * @return U32 Number of bytes in a chain message frame.
 */
U32 haliFrameGetChainSize( void );

/**
 * @Name: haliPtrMsg2Mid
 *
 * @Description: Converts a pointer to a message frame to a message ID.
 *
 * @param PtrMsg Message frame pointer to retrieve the message ID for
 *
 * @return FMU_MID Message ID for the provided message frame pointer
 */
FMU_MID haliPtrMsg2Mid( PTR_MSG_IOC PtrMsg );

/**
 * @Name: haliIsMidUnderReset
 *
 * @Description: Checks whether the IOC processing the message has been reset
 *               due to FLR, MUR or Adapter Reset. This information can be used
 *               to determine if the message frame ownership had changed while
 *               being processed
 *
 * @param mid is the Message ID to be checked
 *
 * @return TRUE if the message frame ownership has changed due to IOC reset
 */
BOOL haliIsMidUnderReset( const FMU_MID mid);

/**
 * @Name: haliMid2PtrMsg
 *
 * @Description: Converts a message ID (Mid) to the pointer to the message frame
 *               identified by that Mid.
 *
 * @param Mid Message ID to convert to a message frame pointer
 *
 * @return PTR_MSG_IOC Pointer to the message frame identified by the Mid.
 */
PTR_MSG_IOC haliMid2PtrMsg( const FMU_MID Mid );

/**
 * @Name: haliSMID2LMID()
 *
 * @Description: This function will search the IOP context for a matching SMID value and
 *   return the corresponding LMID.
 *
 * @param IocNum is the VF/PF associated with this SMID
 * @param SMID is the SMID assigned by the host to a frame
 *
 * @return The LMID if a match is found and the frame is owned by the system, the
 *         SMID if the frame is owned by the IOP, and IOPI_INVALID_MID if no
 *         match is found.
 *
 * @note This function has multiple returns.
 */
FMU_MID haliSMID2LMID(const U32 IocNum, const FMU_MID SMID);

/**
 * @Name: haliPcieFmuSetIrqCoalescing
 *
 * @Description: Configures the hardware interrupt coalescing for a given IOC.
 *
 * @param IocNum Function to initialize
 * @param Timeout The coalescing timeout to be used, in units of 500ns.
 * @param Depth The maximum coalescing entry depth to be used, with a maximum
 *              value of 512 entries.
 */
void haliPcieFmuSetIrqCoalescing( const U32 IocNum, const U16 Timeout, const U16 Depth );

/**
 * @Name: haliPcieFmuGetIrqCoalescing
 *
 * @Description: Retrieves the hardware interrupt coalescing for a given IOC.
 *
 * @param IocNum Function to initialize
 * @param PtrTimeout The coalescing timeout, in units of 500ns.
 * @param PtrDepth The maximum coalescing entry depth, with a maximum
 *                 value of 512 entries.
 */
void haliPcieFmuGetIrqCoalescing( const U32 IocNum, PU16 PtrTimeout, PU16 PtrDepth );

/**
 * @Name: haliPcieFmuReset
 *
 * @Description: This function is called to reset the messaging unit to its
 *               initial state.  Upon completion, the messaging unit will be in
 *               the Ready state and must be initialized using
 *               fmuiMsgHandlerIocFacts() and fmuiMsgHandlerIocInit() before
 *               using the request or reply queues. It is the responsibility of
 *               the caller to ensure the host is aware the messaging queues are
 *               about to become unavailable.
 *
 * @param IocNum Identifies which messaging unit is to be reset.
 * @param ResetType Specifies the desired reset type.
 *
 */
void haliPcieFmuReset( const U32 IocNum, HALI_PCIE_RESET ResetType );

/**
 * @Name: haliPCIeFmuFault
 *
 * @Description: This function is called to transition some or all of the
 *               messaging units to the Fault state.
 *
 * @param IocNum The IOC number to indicate the fault through the FMU.  If this
 *               parameter is 0xFFFFFFFF (FMUI_IOC_NUM_ALL), all IOC's will be
 *               faulted.
 * @param FaultCode The code used to indicate the error to the host.
 */
void haliPCIeFmuFault( const U32 IocNum, const U32 FaultCode );

/**
 * @Name: haliMpiMsgHandlerIocFacts
 *
 * @Description: This function is called to fill out the default reply for the
 *               IOC Facts request message.  The reply is filled out in the same
 *               message as the request, so the caller must save off desired
 *               information before calling this function.  The caller is
 *               required to post the reply to the reply queue.  This function
 *               can be used as the default message handler for the IOC Facts
 *               request message.  If desired, a custom wrapper function may call
 *               this function and make any desired modifications to the reply.
 *
 * @param IocNum IOC number the message originated from.  The information will
 *               be populated for this function.
 * @param PtrMsg Pointer to the request message.  The Reply will be populated
 *               here as well.
 *
 * @return U32 The length of the MPI Reply Frame in bytes.  0 means there is no
 *         reply frame for the caller to transmit.
 */
U32 haliMpiMsgHandlerIocFacts( const U32 IocNum, PTR_MSG_IOC PtrMsg );

/**
 * @Name: haliMpiMsgHandlerIocInit
 *
 * @Description: This function is called to perform the actions necessary to
 *               initialize the reply queues.  This function will also fill out
 *               the reply message in the same message frame as the request
 *               message.  The caller must pass the reply to the correct
 *               location.  Upon returning from this function, the messaging unit
 *               will transition to the Operational state. This function can be
 *               used as the default message handler for the IOC Init request
 *               message.  If desired, a custom wrapper function may call this
 *               function and make any desired modifications to the reply.
 *
 * @param IocNum Function which posted the request to the IOC.
 * @param PtrMsg Pointer to the message containing the request.  The function
 *               will overwrite the request and place the reply in this message.
 *
 * @return U32 The length of the MPI Reply Frame in bytes.  0 means there is no
 *         reply frame for the caller to transmit.
 */
U32 haliMpiMsgHandlerIocInit( const U32 IocNum, PTR_MSG_IOC PtrMsg );

/**
 * @Name: haliMpiMsgHandlerEventNotification
 * @Description: This function is called to perform the actions necessary to mask
 *               and unmask MPI Events to a specific host.
 *
 * @param IocNum Function which posted the request to the IOC.
 * @param PtrMsg Pointer to the message containing the request.  The function
 *               will overwrite the request and place the reply in this message.
 *
 * @return U32 The length of the MPI Reply Frame in bytes.  0 means there is no
 *         reply frame for the caller to transmit.
 */
U32 haliMpiMsgHandlerEventNotification( const U32 IocNum, PTR_MSG_IOC PtrMsg );


/**
 * @Name: haliMpiGetNumIocs
 *
 * @Description: This function is called to obtain the number of IOCs configured
 *             in the HAL.  This is primarily useful for modules outside of the
 *             HAL that must perform a particular task in a repetivie manner for
 *             each host interface, or manage a resource that is on a per host
 *             interface basis.
 *
 * @return U32 The number of IOCs configured in the HAL
 *
 * @note This function should only be called after a successful initialization
 *       of the HAL PCIe component (haliPCIeInit)
 */
U32 haliMpiGetNumIocs(void);


/**
 * @Name: haliMpiIsIocActive
 *
 * @Description: This function is called to check if given IOC is active
 *
 * @param IocNum IOC number to check
 *
 * @return TRUE if IOC is active
 *         FALSE if IOC is not active
 *
 * @note This function has multiple returns
 */
BOOL haliMpiIsIocActive( const U32 IocNum );


/**
 * @Name: haliMpiIsLmidValid
 *
 * @Description: This function is called to check if provided LMID
 *               is valid
 * @param Lmid Lmid number
 *
 * @return TRUE if LMID is valid
 *         FALSE if LMID is not valid
 *
 * @note This function has multiple returns
 */
BOOL haliMpiIsLmidValid( const U32 Lmid );


/**
 * @Name: haliMpiIsLmidOutstanding
 *
 * @Description: This function is called to check if response for given
 *               LMID is not sent by the firmware
 *
 * @param Lmid Lmid number to check for given IOC
 *
 * @return TRUE if LMID is active
 *         FALSE if LMID is not active
 *
 * @note This function has multiple returns
 */
BOOL haliMpiIsLmidOutstanding( const U32 Lmid );


/**
 * @Name: haliMpiScsiIoSuccess
 *
 * @Description: This function is called to inform the HAL that an MPI SCSI IO
 *             was successful and has no MPI Reply Message to send back to the
 *             host, which utilizes an MPI descriptor.  This function will free
 *             the message frame used for the request.  Once this function
 *             returns, the caller may not take any actions with PtrMsg as it
 *             may be reused for a different request.
 *
 * @param IocNum Function to send the reply message posted to the IOC.
 * @param Mid Message ID of the reply message.
 * @param PtrMsg Pointer to the message containing the original request message.
 * @param TaskTag The task tag assigned to the original MPI SCSI IO request
 *
 * @retval HALI_PCIE_STATUS_SUCCESS The MPI SCSI IO Success descriptor was sent
 * @retval HALI_PCIE_STATUS_INVALID_PARAMETER A parameter was invalid
 * @retval HALI_PCIE_STATUS_TIMEOUT There was a timeout waiting for the critical
 *          section.
 * @retval HALI_PCIE_STATUS_RESOURCE_UNAVAILABLE If there was no room on the
 *          reply queue.  The request may be tried again after a delay.
 * @retval HALI_PCIE_STATUS_IN_PROGRESS If the reply was queued to be sent
 *          later. This may be considered a successful reply.
 *
 * @note This function can get blocked and therefore must not be called from an
 *       ISR context.
 */
HALI_PCIE_STATUS haliMpiScsiIoSuccess( const U32 IocNum,
                                       const FMU_MID Mid,
                                       PTR_MSG_IOC PtrMsg,
                                       U16 TaskTag );

/** This structure describes the IOC and type of reset that occurred through
 *  the registered callback's callback parameter. */
typedef struct _HALI_PCIE_FMU_RESET_CALLBACK
{
    U8  Resets;     /**< The resets that are occurring.  Each bit represents a value in
                      *  the HALI_PCIE_RESET enumeration. */
    U8  IocNum;     /**< The IOC that it is occurring on. */
    U16 Reserved2;  /**< Reserved. */
    U32 Reserved3;  /**< Reserved. */
} HALI_PCIE_FMU_RESET_CALLBACK, *PTR_HALI_PCIE_FMU_RESET_CALLBACK;

/**
 * @Name: haliPcieFmuResetRegisterCallback
 *
 * @Description: This function is called to register callbacks for when the
 *             messaging unit or the IOC is reset.  The callback will be called
 *             in an ISR context, so care must be taken when designing the
 *             callbacks.  The same callback can be registered multiple times by
 *             providing either different reset masks or different match flags.
 *
 * @param FPtrCallback Function pointer for the callback.
 * @param MatchFlags What flags to mach.  Use HALI_LIST_MATCH_ANY to obtain the
 *                   bits set in the ResetMask parameter.
 * @param ResetMask This is a bit mask of the resets.  The lower bits correspond
 *                  to the HALI_PCIE_RESET enumeration values as bits, and the
 *                  rest are reserved.
 * @param Priority The priority of the callback.
 *
 * @return Returns TRUE if the call succeeds and FALSE otherwise.
 */
BOOL haliPcieFmuResetRegisterCallback(PTR_HALI_LIST_CALLBACK_FUNC FPtrCallback, HALI_LIST_MATCH_FLAGS MatchFlags,
                                      U16 ResetMask, HALI_LIST_PRIORITY Priority);


/* callback function prototype to release host diag buffer */
typedef void (*PTR_HALI_PCIE_DIAG_BUF_RELEASE)(U32);


/**
 * @Name: haliHostDiagBufferReleaseCallback
 *
 * @Description: This function receives the function pointer to a MPI function
 *               to release the host diag buffer and save.
 *               when MUR is received, this function pointer is called to inform the MPI layer
 *               to stop using host diag buffer.
 *
 * @param PTR_HALI_PCIE_DIAG_BUF_RELEASE function pointer to inform MPI layer to release host diag buffer.
 *
 */
void haliHostDiagBufferReleaseCallback( PTR_HALI_PCIE_DIAG_BUF_RELEASE PtrPcieHostDiagBufferRelease );

/**
 * @Name: haliPCIeFmuIopResetClear
 *
 * @Description: This function is called to clear the IOP reset bit for the given
 *              messaging unit.
 *
 * @param IocNum The IOC number where IOP reset bit should be clearred.  If this
 *               parameter is 0xFFFFFFFF (FMUI_IOC_NUM_ALL), IOP reset bit
 *               will be cleared for all IOCs.
 *
 */
void haliPCIeFmuIopResetClear( const U32 IocNum );

/** @} */

#endif /* FMU_API_H_INC */
