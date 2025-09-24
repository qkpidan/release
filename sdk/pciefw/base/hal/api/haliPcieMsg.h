/***************************************************************************
 *                                                                         *
 *  (c) 2015-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliPcieMsg.h
 *          Title:  PCIe Message API
 *  Creation Date:  8 May 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------
 *  12/22/22  SR    DCSG01385691: Add definition for MCPU over MCTP/I2C callback function.
 *  05/24/19  PU    PEXSW-1203: Add doxygen module description.
 *  10/10/18  PU    PEXSW-564: Moved HALI_PCIE_MSG_SEND structure to haliPcie.h
 *                  Removed haliPCIeMsgSysDmaSend Prototype.
 *  06/01/18  MS    PEXSW-294: Added type and pcietag members to VDM structure
 *  07/18/17  VHM   SCGCQ01235876: Update parameters of VDM callback function.
 *                                 Added definition for MCTP vendor ID.
 *  06/22/17  SAN   SCGCQ01356742: Remove Completer ID from HAL_PCIE_MSG_TX_VDM &
 *                                 add source port param to Rx registration function
 *  05/22/17  BP    SCGCQ01350687: Added VendorDefined to HAL_PCIE_MSG_TX_VDM
 *  02/01/17  BP    SCGCQ01268727: Updated haliRequestTlpRxBuffer() header
 *  12/12/16  SAN   SCGCQ01051222: Increase max Rx TLP payload size from 48B --> 128B
 *  12/06/16  BP    SCGCQ01231285: Added haliPCIeVdmSend()
 *  11/14/16  BP    SCGCQ01205041: Updated for VDM reception in base mode
 *  08/06/15  JTC   SCGCQ00894686: Changed IOCNum to DstPort for generic port routing
 *  06/16/15  JTC   SCGCQ00860726: Added receive PCIe Msg callback and
 *                  registration of the callback
 *  05/08/15  JTC   SCGCQ00860723: Initial version for Tiger
 *
 * Description
 * ------------
 *  This file contains PCIe message interface APIs
 *
 *-------------------------------------------------------------------------
 */
#ifndef PCIE_MSG_API_H_INC
#define PCIE_MSG_API_H_INC

/** @addtogroup haliPcieMsg PCIe Message Interface API
 *
 *  PCIe Message Interface API provides support to send PCIe Messages.
 *
 *  @{ */

/** TLP header size in bytes */
#define HALI_PCIE_MSG_TLP_HEADER_BYTES       (DWORDS_TO_BYTES(PCIE_TLP_MSG_HDR_DW_COUNT))
/** Maximum TLP payload size, which is the maximum TLP size (128 bytes) less the
 *  header size */
#define HALI_PCIE_MSG_TLP_MAX_PAYLOAD_SIZE   (128 - HALI_PCIE_MSG_TLP_HEADER_BYTES)

/** Reception TLP payload allocation */
#define HALI_PCIEMSG_RX_TLP_MAX_PAYLOAD      (128)

/* Vendor ID index in VDM TLP header */
#define HALI_PCIE_MSG_VENDORID_HI_IDX        (10)  /**< Vendor ID high byte index */
#define HALI_PCIE_MSG_VENDORID_LO_IDX        (11)  /**< Vendor ID low byte index  */

/** MCTP over PCIe VDM vendor ID for DMTF VDMs as per the MCTP spec */
#define HALI_MCTP_PCIEMSG_VDM_VEN_ID      ( 0x1AB4 )

/** Mesage code for registering MCPU messages to be sent to non PCIe interfaces */
#define HALI_MCTP_PCIEMSG_MCPU_MSG         (0xF0)

/** Structure describing the Vendor Defined Message (VDM) to transmit. */
typedef struct _HAL_PCIE_MSG_TX_VDM
{
    U8  Type;          /** TLP Type and Routing */
    U8  PCIeTag;       /** PCIe Tag field for MCTP*/
    U16 TargetId;      /**< Target ID (b/d/f) used for routing VDM */
    U16 RequesterId;   /**< Requester ID */
    U16 VendorId;      /**< Vendor ID of VDM */
    U32 VendorDefined; /**< Vendor-defined field (last dword of header) */
    U8  VdmType;       /**< Must be either PCIE_MSG_CODE_VENDOR_TYPE_0 or _TYPE_1 */
    U8  DstPort;       /**< Destination port for message */
    U8  PayloadSize;   /**< Number of bytes in Payload buffer */
    U8  Payload[HALI_PCIE_MSG_TLP_MAX_PAYLOAD_SIZE]; /**< Payload for VDM */
} HAL_PCIE_MSG_TX_VDM, *PTR_HAL_PCIE_MSG_TX_VDM;


/** Structure describing an individual receiving TLP */
typedef struct _HALI_PCIE_MSG_RX_TLP
{
    /* These members are for internal HAL use only */
    GEN_LIST_NODE  ListNode;      /**< Entry in global device list */
    BOOL           IsInUse;       /**< Indicates whether TLP is still being processed */
    U16            Reserved;      /**< Reserved for 32-bit alignment of header/payload */

    /* These members are for general use */
    U8             IocNum;        /**< IOC number */
    U8             SrcPortNum;    /**< Source port (applicable in Smart Switch Mode) */
    U8             TlpHeader[HALI_PCIE_MSG_TLP_HEADER_BYTES];   /**< TLP header */
    U8             TlpPayload[HALI_PCIEMSG_RX_TLP_MAX_PAYLOAD]; /**< TLP payload */
} HALI_PCIE_MSG_RX_TLP, *PTR_HALI_PCIE_MSG_RX_TLP;


/* Function registration pointer used by the PCIe message reception thread
 * when a PCIe message is received for processing. */
/**
 * @Name: PTR_HALI_PCIE_MSGRX_FUNC
 *
 * @Description: This function pointer is called by the generic PCIe Express
 *               message reception code when a received PCIe message neeeds to
 *               be passed to a registrant to process the packet.
 *
 * @param PtrMsg Pointer to the PCIe TLP packet.
 * @param Length The length of the payload in bytes
 *
 */
typedef void (*PTR_HALI_PCIE_MSGRX_FUNC)( PTR_HALI_PCIE_MSG_RX_TLP PtrMsg, U32 Length);

/* Function registration pointer used by the PCIe MCPU layer to send the
 * M2M message when ready to be sent out from a non-PCIe interface. */
/**
 * @Name: PTR_HALI_PCIE_MSG_MCPU_FUNC
 *
 * @Description: This function pointer is called by the generic PCIe Express
 *               message reception code when a received PCIe message neeeds to
 *               be passed to a registrant to process the packet.
 *
 * @param PtrTransHdl Pointer to the transport handle that will be returned to caller.
 * @param PtrMsg Pointer to the M2M packet.
 * @param Length The length of the payload in bytes
 *
 */
typedef void (*PTR_HALI_PCIE_MSG_MCPU_FUNC)( VOID* PtrTransHdl, PU8 PtrMsg, U32 Length);


/**
 * @Name: haliRequestTlpRxBuffer()
 *
 * @Description: Returns a pre-allocated TLP message object from the receive
 *               queue. If none is available, one is allocated.
 *               Object processing is performed by an optional function callback.
 *               The callback does not deallocate the TLP message object; TLP
 *               object allocation is fully handled within the HAL's consuming
 *               thread, halPCIeMsgReceiveThread().
 *
 * @return Pointer to allocated TLP buffer or NULL if either no further allocations
 *         are available or if called from an interrupt context.
 *
 * @note This function is not re-entrant. The calling function must ensure that
 *       no other threads or interrupts call this function concurrently.
 * @note When called from an interrupt context, pre-allocated message objects
 *       can be returned but new allocations are not possible. In this situation,
 *       this function should be called during initialization (halPCIeMsgInit) to
 *       pre-allocate the message objects.
 */
PTR_HALI_PCIE_MSG_RX_TLP haliRequestTlpRxBuffer( void );

/**
 * @Name: haliPCIeVdmSend()
 *
 * @Description: Transmits a Vendor-Defined Message (VDM) TLP to a peer on
 *               the bus. This API function takes a high-level structure
 *               describing a VDM and uses it to send a VDM TLP.
 *               This function may block if another transmission is in
 *               progress.
 *
 * @param PtrVdm - Pointer to populated structure describing the VDM to
 *                 be transmitted.
 *
 * @retval HALI_PCIE_STATUS_SUCCESS  - VDM transmission was successful.
 * @retval HALI_PCIE_STATUS_INVALID_PARAMETER - The parameter structure was
 *         not completely and properly populated.
 * @retval HALI_PCIE_STATUS_RESOURCE_UNAVAILABLE - OS resources necessary
 *         for initialization were not available.
 * @retval Any return value from haliPCIeMsgSysDmaSend().
 */
HALI_PCIE_STATUS haliPCIeVdmSend( PTR_HAL_PCIE_MSG_TX_VDM PtrVdm );

/**
 * @Name: haliPCIeMsgAddToRxQueue()
 *
 * @Description: Adds a TLP message to the receiving queue as though it had
 *               been received via the receive ISR. Queued messages are then
 *               handled by the receive thread. After adding a TLP message,
 *               the caller should no longer access the message directly
 *               because the TLP's buffer may be automatically reallocated
 *               by the HAL after use.
 *
 * @param PtrMsg The TLP to be added to the receive queue. This pointer
 *               should be obtained by calling haliRequestTlpRxBuffer() and
 *               modifying the resulting buffer.
 *               If the header and payload byte arrays are populated using
 *               U32s, the U32s must first be byte swapped to align with
 *               the byte arrays.
 *
 * @retval HALI_PCIE_STATUS_SUCCESS - The TLP enqueue operation was sucessful.
 * @retval HALI_PCIE_STATUS_RESOURCE_BELOW_THRESHOLD - TLP enqueue failed.
 *
 * @note Regardless of the return status (success or otherwise), the
 *       submitted TLP is considered consumed and the caller should
 *       no longer access the message directly.
 */
HALI_PCIE_STATUS haliPCIeMsgAddToRxQueue(PTR_HALI_PCIE_MSG_RX_TLP PtrMsg);

/**
 * @Name: haliPCIeMsgRxRegister()
 *
 * @Description: This function is used to register for received PCIe messages The
 *               registrant must provide the PCIe message code, and in the case
 *               of Vendor Defined Messages the corresponding Vendor ID. No error
 *               checking is done on either the passed in message code or the
 *               Vendor ID.
 *
 * @param MsgCode The PCIe message code to register for.  Only Vendor Defined
 *                Messages may have multiple registrants due to the
 *                multiplexing by Vendor ID.
 * @param VendorID This parameter is only used if registering for a Vendor
 *                 Defined Message.  In that case this is the Vendor ID of the
 *                 vendor that provides the message format.
 * @param FPtrCallback Pointer to a callback for processing the message.
 *
 * @retval HALI_PCIE_STATUS_SUCCESS The registration was successful.
 * @retval HALI_PCIE_STATUS_INVALID_PARAMETER A required pointer parameter
 *         pointed to invalid memory.
 * @retval HALI_PCIE_STATUS_OUT_OF_RESOURCES The required resources were not
 *         available for registration.
 * @retval HALI_PCIE_STATUS_PCIEMSGCODE_ALREADY_REGISTERED_FOR The selected PCIe
 *         Message Code and/or Vendor ID was registered for earlier.
 *
 * @note There are multiple return points in the function.
 */
HALI_PCIE_STATUS haliPCIeMsgRxRegister(const U8 MsgCode,
                                       const U16 VendorID,
                                       PTR_HALI_PCIE_MSGRX_FUNC FPtrCallback);

/**
 * @Name: haliPCIeMsgMCPURegister()
 *
 * @Description: This function is used to register for MCPU messages to be sent to non
 *               PCIe interfaces, The registrant must provide the PCIe message code and
 *               the callback function pointer.
 *               No checking is done on the passed in message code.
 *
 * @param MsgCode The PCIe message code to register.
 * @param FPtrCallback Pointer to a callback for processing the message.
 *
 * @retval HALI_PCIE_STATUS_SUCCESS The registration was successful.
 * @retval HALI_PCIE_STATUS_INVALID_PARAMETER A required pointer parameter
 *         pointed to invalid memory.
 * @retval HALI_PCIE_STATUS_OUT_OF_RESOURCES The required resources were not
 *         available for registration.
 * @retval HALI_PCIE_STATUS_PCIEMSGCODE_ALREADY_REGISTERED_FOR The selected PCIe
 *         Message Code was registered for earlier.
 *
 * @note There are multiple return points in the function.
 */
HALI_PCIE_STATUS haliPCIeMsgMCPURegister(const U8 MsgCode,
                                       PTR_HALI_PCIE_MSG_MCPU_FUNC FPtrCallback);

/**
 * @Name: haliPCIeMsgMCPUFnLookup()
 *
 * @Description: This function is used lookup for registered functions to send
 *               the MCPU messages over MCTP like interfaces.
 *
 * @param MsgCode Message code to identify the registered function.
 *
 * @retval Pointer of type PTR_HALI_PCIE_MSG_MCPU_FUNC.
 * @retval NULL if there was a failure
 *
 * @note There are multiple return points in the function.
 */
PTR_HALI_PCIE_MSG_MCPU_FUNC haliPCIeMsgMCPUFnLookup(const U8 MsgCode);

/** @} */

#endif /* PCIE_MSG_API_H_INC */

