/***************************************************************************
 *                                                                         *
 *  (c) 2022-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  smmiIpcInterface.h
 *          Title:  SMM IPC interface definitions
 *     Programmer:  Pulkit Tanwar
 *  Creation Date:  November 22, 2022
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  07/10/23  AH   DCSG01524079: Add opcode to update and verify key page
 *  05/15/23  JA   DCSG01491361: CSET DCSG01476668: Remove opcode to enable debug
 *                               port for recovery and add SMM init parameter structure
 *  04/06/23  JA   DCSG01467957: Use local copy of an entry while updating IPC
 *                               queue from shared memory
 *  03/22/23  PT   DCSG01452741: IPC interface changes for securing shared memory
 *  03/20/23  JA   DCSG01453829: CSET DCSG01446469: Update description for
 *                               debug port SET opcode
 *  03/20/23  JA   DCSG01453829: CSET DCSG01444395: Remove Invalidate opcode
 *  11/22/22  PT   DCSG01366362: Intial Version.
 *
 *
 * Description
 * ------------
 * This file defines the interprocessor communication mechanisms between the
 * ARM cores. This is intended to be included in both the main firmware and SMM
 * code.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _SMM_IPCINTFC_H
#define _SMM_IPCINTFC_H

/** Ingress queue size = 8 entries */
#define SMMI_INGRESS_Q_SIZE (8)

/** Egress queue size = 8 entries */
#define SMMI_EGRESS_Q_SIZE (8)

/** Debug queue size = 8 entries */
#define SMMI_DEBUG_Q_SIZE (8)

/** Debug frame count. For debug queue, each queue entry will have a debug frame preallocated */
#define SMMI_DEBUG_Q_FRAMES_MAX (SMMI_DEBUG_Q_SIZE)

/** Use SGI Index 15 for IPC interrupts to main firmware */
#define SMMI_IPC_SGI_INDEX_MAIN_FW (0)

/* The common global memory between both the cores. This memory section contains
 * the IPC queues and othe data that needs to be shared between the cores.
 * The memory mapping for this section should be same accross both the cores
 * using the same VA and PA.
 *
 * The below offset is arrived as based on the OCM usage of SMM. The memory
 * beyond the common section is for main firmware use and is not marked in OCM
 * as secure memory. The memory maps both SMM and main firmware should be
 * updated in case of any change in this value.
 */
#define SMMI_SECURE_NON_SECURE_MEM_VA_ADDR (0x000B3000)
#define SMMI_SECURE_NON_SECURE_MEM_SIZE    (4 * 1024)

/** Maximum SVC frame count supported for now */
#define SMMI_SVC_FRAME_COUNT_MAX (1)


/* Enumeration of the supported queue types for SMM */
typedef enum _SMMI_Q_TYPE
{
    SMMI_Q_TYPE_INGRESS = 0, /**< Ingress queue from non-secure to secure core */
    SMMI_Q_TYPE_EGRESS  = 1, /**< Egress queue from secure to non-secure core */
    SMMI_Q_TYPE_DEBUG   = 2, /**< Debug egress from the secure to non-secure core */
    SMMI_Q_TYPE_MAX     = 3  /**< Max delimiter for queue types supported */
} SMMI_Q_TYPE, *PTR_SMMI_Q_TYPE;

/** Supported opcodes for SMM */
typedef enum _SMMI_OPCODE
{
    SMMI_OP_SPDM_TYPE5      = 0x00, /**< SPDM MCTP type 5 tasks */
    SMMI_OP_SECURE_SERVICES = 0x01, /**< Secure hardware and cryptographic operations */
    SMMI_OP_SPDM_TYPE6      = 0x02, /**< SPDM MCTP type 6 tasks. Place holder for now - future requirement */
    SMMI_OP_DEBUG           = 0x03, /**< Used for all debug traces */
    SMMI_OP_MAX             = 0x04  /**< Number of supported operations */
} SMMI_OPCODE;

/* Enumeration of various secure services supported by SMM - @ref SMMI_OP_SECURE_SERVICES */
typedef enum _SMMI_SVC_OPCODE
{
    /** Index 0 reserved as NOP  */
    SMMI_SVC_OP_NOP                    = 0x00,

    /** Sync main firmware SMM initialization completion
     *  Request:
     *      NumInputParams: 1
     *      NumOutputParams: 0
     *      Parameter0.Buffer.PtrBuffer       - Pointer to @ref SMMI_INIT_PARAM
     *      Parameter0.Buffer.BufferSizeBytes - Size of SMMI_INIT_PARAM structure
     *  Response:
     *      SmmResponseSts: SMMI_STATUS_SUCCESS - Operation completed.
     */
    SMMI_SVC_OP_INIT_COMPLETE          = 0x01,

    /** Certificate management operations  ************************************/
    /** Provision a certificate chain for a slot
     *  Request:
     *      NumInputParams: 2
     *      NumOutputParams: 1
     *      [in]:  Parameter0.Byte[0] - Slot group number
     *      [in]:  Parameter0.Byte[1] - Slot number
     *      [in]:  Parameter1.Buffer.PtrBuffer - Certificate data to import
     *      [in]:  Parameter1.Buffer.BufferSizeBytes - Length of certificate
     *      [out]: Parameter2.Buffer.PtrBuffer - Certificate chain buffer pointer
     * Response:
     *      SmmResponseSts: SMMI_STATUS_SUCCESS - Operation completed.
     */
    SMMI_SVC_OP_CERT_CHAIN_UPDATE      = 0x10,

    /** Get the CSR to generate the certificate chain
     *  Request:
     *      NumInputParams: 2
     *      NumOutputParams: 1
     *      [in]:  Parameter0.Byte[0] - Slot group number
     *      [in]:  Parameter0.Byte[1] - Slot number
     *      [out]: Parameter1.Buffer.PtrBuffer - Output Buffer contains CSR
     *      [in]:  Parameter1.Buffer.BufferSizeBytes - CSR buffer length
     *      [out]: Parameter2.Buffer.PtrBuffer - Buffer contains OtherName Info
     * Response:
     *      SmmResponseSts: SMMI_STATUS_SUCCESS - Operation completed.
     */
    SMMI_SVC_OP_CERT_CSR_GET           = 0x11,

    /** Validate a certificate chain
     *  Request:
     *      NumInputParams: 2
     *      NumOutputParams: 0
     *      [in]:  Parameter0.Byte[0] - Slot group number
     *      [in]:  Parameter0.Byte[1] - Slot number
     *      [in]: Parameter1.Buffer.PtrBuffer - Certificate chain buffer pointer
     * Response:
     *      SmmResponseSts: SMMI_STATUS_SUCCESS - Operation completed.
     */
    SMMI_SVC_OP_CERT_CHAIN_VALIDATE    = 0x12,

    /** Update Image Data per component 
     *  Request:
     *      NumInputParams: 2
     *      NumOutputParams: 0
     *      [in]:  Parameter0.Byte[0] - Slot group number
     *      [in]:  Parameter0.Byte[1] - Slot number
     *      [in]:  Parameter1.Buffer.PtrBuffer       - Pointer to @ref SMM_BOOT_IMAGE_DATA 
     * Response:
     *      SmmResponseSts: SMMI_STATUS_SUCCESS - Operation completed.
     */
    SMMI_SVC_OP_IMAGE_DATA_UPDATE      = 0x13,

    /** Update Key Page Data 
     *  Request:
     *      NumInputParams: 2
     *      NumOutputParams: 0
     *      [in]:  Parameter0.Byte[0] - Slot group number
     *      [in]:  Parameter0.Byte[1] - Slot number
     *      [in]:  Parameter1.Buffer.PtrBuffer       - Pointer to @ref SMM_KEY 
     *      [in]:  Parameter1.Buffer.BufferSizeBytes - Size of SMM_KEY structure
     * Response:
     *      SmmResponseSts: SMMI_STATUS_SUCCESS - Operation completed.
     */
    SMMI_SVC_OP_KEY_DATA_UPDATE      = 0x14,

    /** Verify Key Page Data 
     *  Request:
     *      NumInputParams: 2
     *      NumOutputParams: 0
     *      [in]:  Parameter0.Byte[0] - Slot group number
     *      [in]:  Parameter0.Byte[1] - Slot number
     *      [in]:  Parameter1.Buffer.PtrBuffer       - Pointer to @ref SMM_KEY 
     *      [in]:  Parameter1.Buffer.BufferSizeBytes - Size of SMM_KEY structure
     * Response:
     *      SmmResponseSts: SMMI_STATUS_SUCCESS - Operation completed.
     */
    SMMI_SVC_OP_KEY_DATA_VERIFY      = 0x15,

    /** TRNG Opcodes **********************************************************/
    /** Get a random value generated by TRNG
     *  Request:
     *      NumInputParams: 0
     *      NumOutputParams: 1
     *      [out]: Parameter0.Buffer.PtrBuffer - Output buffer for random value
     *      [out]: Parameter0.Buffer.BufferSizeBytes -
     *                  Size of random value needed in bytes. Should be aligned to
     *                  DWORD size bytes. Populated by requestor.
     * Response:
     *      SmmResponseSts: SMMI_STATUS_SUCCESS - Operation completed.
     *                      SMMI_STATUS_FAILED - Operation failed.
     */
    SMMI_SVC_OP_TRNG_RANDOM_GET        = 0x20,

    /** Set TRNG power save
     *  Request:
     *      NumInputParams: 0
     *      NumOutputParams: 0
     * Response:
     *      SmmResponseSts: SMMI_STATUS_SUCCESS - Operation completed.
     */
    SMMI_SVC_OP_TRNG_POWER_SAVE        = 0x21,

    /** Get the current state of TRNG
     *  Request:
     *      NumInputParams: 0
     *      NumOutputParams: 0
     * Response:
     *      SmmResponseSts: SMMI_STATUS_SUCCESS - Operation completed
     *      OutputData: TRNG state
     */
    SMMI_SVC_OP_TRNG_STATE_GET         = 0x22,

    /** Initialize TRNG with user strings
     *  Request:
     *      NumInputParams: 1
     *      NumOutputParams: 0
     *      [in]: Parameter0.Buffer.PtrBuffer - Pointer to buffer with strings
     *      [in]: Parameter0.Buffer.BufferSizeBytes - count of strings in buffer
     * Response:
     *      SmmResponseSts: SMMI_STATUS_SUCCESS - Operation completed.
     *                      SMMI_STATUS_FAILED - Operation failed.
     */
    SMMI_SVC_OP_TRNG_ADD_STR           = 0x23,

    /** Seed TRNG with user seeds
     *  Request:
     *      NumInputParams: 1
     *      NumOutputParams: 0
     *      [in]: Parameter0.Buffer.PtrBuffer - Pointer to buffer with seeds
     *      [in]: Parameter0.Buffer.BufferSizeBytes - count of seeds in buffer
     * Response:
     *      SmmResponseSts: SMMI_STATUS_SUCCESS : Operation completed.
     *                      SMMI_STATUS_FAILED : Operation failed.
     */
    SMMI_SVC_OP_TRNG_RESEED            = 0x24,


    /** SHA opcodes ***********************************************************/
    /** Set the byte coount for the hash engine
     *  Request:
     *      NumInputParams: 1
     *      NumOutputParams: 0
     *      [in]: Parameter0.Dword[0] - byte count value to be set
     *  Response:
     *      SmmResponseSts: SMMI_STATUS_SUCCESS - Operation completed.
     */
    SMMI_SVC_OP_SHA_BYTE_COUNT_SET     = 0x30,

    /** Generate Hash Value for the given input
     *  Request:
     *      NumInputParams: 2
     *      NumOutputParams: 1
     *      [in]: Paramater0.Dword[0] - Hash mode for operation
     *      [in]: Parameter1.Buffer.PtrBuffer - Pointer to source data
     *      [in]: Parameter1.Buffer.BufferSizeBytes - Size of source data
     *      [in]: Parameter2.Buffer.PtrBuffer - Pointer to destination for
     *                                          saving the hash
     * Response:
     *      SmmResponseSts: #SMMI_STATUS based on the operation status
     */
    SMMI_SVC_OP_SHA_HASH_GEN           = 0x31,

    /** Generate HMAC value for the given input and key
     *  Request:
     *      NumInputParams: 3
     *      NumOutputParams: 1
     *      [in]: Parameter0.Byte[0] - UseSrk for the operation
     *      [in]: Parameter0.Dword[1] - Hash mode for operation
     *      [in]: Parameter1.Buffer.PtrBuffer - Pointer to source data
     *      [in]: Parameter1.Buffer.BufferSizeBytes - Size of the source data
     *      [in]: Parameter2.Buffer.PtrBuffer - Pointer to HMAC key
     *      [in]: Paramter2.Buffer.BufferSizeBytes - Size of the HMAC key
     *      [out]: Parameter3.Buffer.PtrBuffer - Pointer to destination for saving
     *                                     HMAC value computed.
     *  Response:
     *      SmmResponseSts: #SMMI_STATUS based on the operation status
     */
    SMMI_SVC_OP_SHA_HMAC_GEN           = 0x32,


    /** Secure OCM operations *************************************************/
    /** Get secure OCM size
     *  Request:
     *      NumInputParams: 0
     *      NumOutputParams: 0
     *      Response:
     *          SmmResponseSts: SMMI_STATUS_SUCCESS
     *          OutputData: Secure OCM size
     */
    SMMI_SVC_OP_SECURE_OCM_SIZE_GET    = 0x40,


    /** Secure EFUSE operations *************************************************/
    /** Read a secure boot key from efuse
     *  Request:
     *      NumInputParams: 1
     *      NumOutputParams: 1
     *      [in]:  Parameter0.Dword[0] - Index of key to be read
     *      [out]: Parameter1.Buffer.PtrBuffer - Pointer to output buffer to save the key
     *      Response:
     *          SmmResponseSts: #SMMI_STATUS based on operation
     *          OutputData: Key status for the index sent in input
     */
    SMMI_SVC_OP_SOTP_KEY_DIGEST_READ   = 0x50,

    /** Check and locate a given key digest is present in SOTP
     *  Request:
     *      NumInputParams: 1
     *      NumOutputParams: 0
     *      Parameter0.Buffer.PtrBuffer - Pointer to key digest to be located in SOTP
     *      Response:
     *          SmmResponseSts: #SMMI_STATUS based on operation
     *          OutputData: Index of key located
     */
    SMMI_SVC_OP_SOTP_FIND_KEY_INDEX    = 0x51,

    /** Update SOTP with the key on successful validation of given keyIndex
     *  Request:
     *      NumInputParams: 3
     *      NumOutputParams: 0
     *          Parameter0.Byte[0] - Index common to signature image and key update image
     *          Parameter0.Byte[1] - Index of the signature with new key
     *                               Note: This parameter is only populated correctly
     *                               when the key digest is SHA3-512 to obtain the raw
     *                               public key for generating the SHA3-384 digest. For 
     *                               SHA3-384 and other key digests, this parameter does 
     *                               not contain valid value and hence should not be used
     *          Parameter1.Buffer.PtrBuffer - Pointer to Signature chained image
     *          Parameter1.Buffer.BufferSizeBytes - Size of Signature chained image
     *          Parameter2.Buffer.PtrBuffer - Pointer to Key Update chained image
     *          Parameter2.Buffer.BufferSizeBytes - Size of Key Update chained image
     *      Response:
     *          SmmResponseSts: #SMMI_STATUS based on operation
     */
    SMMI_SVC_OP_SOTP_UPDATE_KEY        = 0x52,

    /** Read the security version number from SOTP
     *  Request:
     *      NumInputParams: 0
     *      NumOutputParams: 1
     *      Parameter0.Buffer.PtrBuffer - Pointer to output buffer for reading SVN to.
     *      Response:
     *          SmmResponseSts: #SMMI_STATUS based on operation
     *          OuputData: First available SVN slot next to MSB
     */
    SMMI_SVC_OP_SOTP_SVN_READ          = 0x53,

    /** Update the security version number
     *  Request:
     *      NumInputParams: 1
     *      NumOutputParams: 0
     *      Parameter0.Dword[0] - Security version to be updated
     *      Response:
     *          SmmResponseSts: #SMMI_STATUS based on operation
     */
    SMMI_SVC_OP_SOTP_SVN_UPDATE        = 0x54,


    /** Secure Register operations *************************************************/
    /** Update the secure boot status register
     *  Request:
     *      NumInputParams: 1
     *      NumOutputParams: 0
     *      Parameter0.Dword[0] - Secure boot status DWORD to be updated
     *      Response:
     *          SmmResponseSts: SMMI_STATUS_SUCCESS
     */
    SMMI_SVC_OP_SEC_BOOT_STATUS_UPDATE = 0x60,

    /** Update the hardware debug port disable register
     *  Request:
     *      NumInputParams: 1
     *      NumOutputParams: 0
     *      Parameter0.Dword[0] - DWORD to be updated to the register
     *      Response:
     *          SmmResponseSts: SMMI_STATUS_SUCCESS
     */
    SMMI_SVC_OP_HW_DBG_PORT_UPDATE     = 0x61,

    /** Update the hardware debug port disable register to disable all ports
     *  Request:
     *      NumInputParams: 0
     *      NumOutputParams: 0
     *      Response:
     *          SmmResponseSts: SMMI_STATUS_SUCCESS
     *          OutputData: Previous value of HW debug port disable register
     *
     */
    SMMI_SVC_OP_HW_DBG_PORT_OFF        = 0x62,

    /** Update the user SOTP write protect flag
     *  Request:
     *      NumInputParams: 0
     *      NumOutputParams: 0
     *      Response:
     *          SmmResponseSts: SMMI_STATUS_SUCCESS
     *
     */
    SMMI_SVC_OP_USR_SOTP_WR_PROTECT_SET = 0x63,

    /** Get CCR debug port config registers
     *  Request:
     *      NumInputParams: 0
     *      NumOutputParams: 1
     *      Parameter0.Buffer.PtrBuffer - Pointer to save the DBG port
     *                                    register values.
     *      Response:
     *          SmmResponseSts: SMMI_STATUS_SUCCESS
     *
     */
    SMMI_SVC_OP_USR_DBG_PORT_CFG_GET   = 0x64,

    /** Set CCR debug port config registers
     *  Request:
     *      NumInputParams: 0
     *      NumOutputParams: 1
     *      Parameter0.Buffer.PtrBuffer       - Output pointer to save the HW
     *                                          debug port register values.
     *      Parameter0.Buffer.BufferSizeBytes - Size of the output parameter. Need to be
     *                                          set even if the output pointer is NULL.
     *      Response:
     *          SmmResponseSts: #SMMI_STATUS based on operation
     *
     */
    SMMI_SVC_OP_USR_DBG_PORT_CFG_SET   = 0x65,


    /** Other miscellaneous opcodes *******************************************/
    /** Keep Alive/Watchdog Request
     *  Request:
     *      NumInputParams: 1
     *      NumOutputParams: 0
     *      Parameter0.Dword[0]: Watchdog counter to check core 0 is alive
     * Response:
     *      SmmResponseSts: SMMI_STATUS_SUCCESS
     *      OutputData: Watchdog counter sent
     */
    SMMI_SVC_OP_KEEP_ALIVE             = 0xFD,
} SMMI_SVC_OPCODE;

/** SMM Status enumaration */
typedef enum _SMMI_STATUS
{
    SMMI_STATUS_SUCCESS           = 0x00, /**< Success status */
    SMMI_STATUS_FAILED            = 0x01, /**< Generic failure status */
    SMMI_STATUS_INVALID_PARAMETER = 0x02, /**< Invalid input parameters */
    SMMI_STATUS_UNSUPPORTED       = 0x03, /**< Unsupported operation */
    SMMI_STATUS_OUT_OF_MEM        = 0x04, /**< Insufficent memory to process task */
    SMMI_STATUS_NOT_HANDLED       = 0x05, /**< Unhandled operation */
    SMMI_STATUS_TIMEOUT           = 0x06, /**< Operation timed out */
    SMMI_STATUS_CONTINUED         = 0x07, /**< Operation continued */
    SMMI_STATUS_HW_ERROR          = 0x08, /**< Operation encountered hardware error */
    SMMI_STATUS_NOT_FOUND         = 0x09, /**< The required entry/data was not found */
    SMMI_STATUS_ACCESS_RESTRICTED = 0x0A, /**< The access to the required resource is restricted */
    SMMI_STATUS_MAX                       /**< Delimiter max value */
} SMMI_STATUS;

/** SMM request parameter definition - used by SMM service request */
typedef union _SMMI_PARAM
{
    U64 QWord;    /**< 64 bit parameter */
    U32 DWord[2]; /**< 32 bit parameters */
    U16 Word[4];  /**< 16 bit parameters */
    U8  Byte[8];  /**< 8 bit parameters */
    struct
    {
        PU32 PtrBuffer;       /**< Pointer to buffer */
        U32  BufferSizeBytes; /**< Size of buffer in bytes */
    } Buffer;                 /**< parameter for passing buffers */
} SMMI_PARAM, *PTR_SMMI_PARAM;

/** SMM SBR Init parameter definition-
 *  Structure to hold the SBR and it's signature image
 */
typedef struct _SMMI_INIT_PARAM_SBR
{
    PU32    PtrSbrImg;      /**< Pointer to SBR image */
    U32     SbrImgSize;     /**< Size of SBR image */
    PU32    PtrSigImg;      /**< Pointer to SBR's signature image */
    U32     SigImgSize;     /**< Size of SBR's signature image */
} SMMI_INIT_PARAM_SBR, *PTR_SMMI_INIT_PARAM_SBR;

/** SMM init parameter definition- used by SMMI_SVC_OP_INIT_COMPLETE opcode */
typedef struct _SMMI_INIT_PARAM
{
    PTR_SMMI_INIT_PARAM_SBR     PtrSbrInitParam;
} SMMI_INIT_PARAM, *PTR_SMMI_INIT_PARAM;

/** SMM service request */
/** @note - input parameters should precede out parameters in the structure */
typedef struct _SMMI_SVC_REQUEST
{
    SMMI_SVC_OPCODE SmmSvcOpcode;    /**< Opcode for the request */
    U16             MsgId;           /**< Resource Identifier - can be used by above
                                          layers for request-response
                                          and frame tracking  */
    U8              NumInputParams;  /**< Number of input parameters */
    U8              NumOutputParams; /**< Number of output parameters */
    SMMI_PARAM      Parameter0;      /**< Parameter 0 - can be input or output parameter */
    SMMI_PARAM      Parameter1;      /**< Parameter 1 - can be input or output parameter */
    SMMI_PARAM      Parameter2;      /**< Parameter 2 - can be input or output parameter */
    SMMI_PARAM      Parameter3;      /**< Parameter 3 - can be input or output parameter */
} SMMI_SVC_REQUEST, *PTR_SMMI_SVC_REQUEST;

/** SMM service response */
typedef struct _SMMI_SVC_RESPONSE
{
    SMMI_SVC_OPCODE SmmSvcOpcode;   /**< Opcode for the response */
    U16             MsgId;          /**< Resource Identifier */
    SMMI_STATUS     SmmResponseSts; /**< Response status */
    U32             AdditionalSts;  /**< Additional status if any */
    U32             OutputData;     /**< Output data if any */
} SMMI_SVC_RESPONSE, *PTR_SMMI_SVC_RESPONSE;

/** Opcodes for SMM debug requests */
typedef enum _SMMI_DBG_OPCODE
{
    SMMI_DBG_OPCODE_TRACES    = 0x00, /**< Debug Traces */
    SMMI_DBG_OPCODE_EXCEPTION = 0x01  /**< Report exception event */
} SMMI_DBG_OPCODE;

/** SMM Debug Traces message */
typedef struct _SMMI_DBG_TRACE
{
    SMMI_DBG_OPCODE SmmDbgOpcode;   /**< Request Opcode */
    U16             TraceStringIdx; /**< Trace Index */
    U8              NumArguments;   /**< Number of arguments in the trace */
    U8              TraceLevel;     /**< Trace severity level */
    U32             TraceMask;      /**< Trace mask */
    U32             TraceArgument0; /**< Trace argument 0 */
    U32             TraceArgument1; /**< Trace argument 1 */
    U32             TraceArgument2; /**< Trace argument 2 */
    U32             TraceArgument3; /**< Trace argument 3 */
} SMMI_DBG_TRACE, *PTR_SMMI_DBG_TRACE;

/** Message for reporting SMM exception to the main firmware */
typedef struct _SMMI_DBG_EXCEPTION
{
    SMMI_DBG_OPCODE SmmDbgOpcode;      /**< Request Opcode */
    U32             ExceptionType;     /**< Exception Type */
    U32             DebugRegisters[8]; /**< Additional debug data */
} SMMI_DBG_EXCEPTION, *PTR_SMMI_DBG_EXCEPTION;

/** Message Frame for SMM debug request */
typedef union _SMMI_DEBUG_REQUEST
{
    SMMI_DBG_OPCODE    SmmDbgOpcode;    /**< Frame Opcode */
    SMMI_DBG_TRACE     SmmDbgTrace;     /**< Debug Traces */
    SMMI_DBG_EXCEPTION SmmDbgException; /**< Exception event */
} SMMI_DEBUG_REQUEST, *PTR_SMMI_DEBUG_REQUEST;

/** SMM message sent using the @ref SMMI_Q_ENTRY */
typedef union _SMMI_MESSAGE
{
    void                    *PtrApplMsg;          /**< Direct pointer to application message */
    PTR_SMMI_SVC_REQUEST    PtrSmmSvcMsgRequest;  /**< Pointer to @ref SMMI_SECURE_SERVICE request */
    PTR_SMMI_SVC_RESPONSE   PtrSmmSvcMsgResponse; /**< Pointer to @ref SMMI_SECURE_SERVICE response */
    PTR_SMMI_DEBUG_REQUEST  PtrSmmDebugReq;       /**< Pointer to @ref SMMI_DEBUG_REQUEST request */
} SMMI_MESSAGE, *PTR_SMMI_MESSAGE;

/** Structure defining each SMM queue entry */
typedef struct _SMMI_Q_ENTRY
{
    SMMI_OPCODE  Opcode;      /**< Opcode which indicates the SMM operation. @ref SMMI_OPCODE */
    U8           Reserved[3]; /**< Reserved for alignment */
    SMMI_MESSAGE SmmMsgPtr;   /**< Pointer to the entry payload. */
} SMMI_Q_ENTRY, *PTR_SMMI_Q_ENTRY;

/** Structure defining the queue trackers - head and tail pointers */
/* @note This structure for each queue would be part of the the global shared
 * memory. Each core should maintain and use a local pointer to this location
 * to make sure that they don't end up in using a tainted location of this.
 */
typedef struct _SMMI_Q_INDEX
{
    PTR_SMMI_Q_ENTRY PtrQHead;    /**< Queue head - updated when message is retrieved from the queue */
    PTR_SMMI_Q_ENTRY PtrQTail;    /**< Queue tail - updated when message is added to the queue */
} SMMI_Q_INDEX, *PTR_SMMI_Q_INDEX;

/** Structure defining the queue properties */
/* @note - each core should maintain a local reference of this structure which is used for
 * for all queue operations. This is to ensure that even if the shared unsecure memory
 * holding the queue pointers is tainted, the secure code does not end up using the values
 */
typedef struct _SMMI_Q_PROP
{
    SMMI_Q_TYPE      Qtype;         /**< Queue type defined by @ref SMMI_Q_TYPE */
    PTR_SMMI_Q_ENTRY PtrQBaseAddr;  /**< Base address location for the queue. Should be 64 bytes aligned */
    U32              QSize;         /**< Size of the queue in bytes */
    PTR_SMMI_Q_INDEX PtrQTracker;   /**< Pointer to @ref SMMI_Q_INDEX which holds queue head and tail pointers */
} SMMI_Q_PROP, *PTR_SMMI_Q_PROP;

/**
 * Common global memory between the two cores.
 * This memory is common to both the cores and the section will be mapped to both
 * the cores. The VA and PA should be same on both the cores.
*/
typedef struct _SMMI_SECURE_NON_SECURE_MEM
{
    /* SMM Queues */
    SMMI_Q_ENTRY       SmmQIngress[SMMI_INGRESS_Q_SIZE];       /**< SMM ingress queue */
    SMMI_Q_ENTRY       SmmQEgress[SMMI_EGRESS_Q_SIZE];         /**< SMM egress queue */
    SMMI_Q_ENTRY       SmmQDebug[SMMI_DEBUG_Q_SIZE];           /**< SMM debug queue */
    SMMI_Q_INDEX       SmmQTracker[SMMI_Q_TYPE_MAX];           /**< SMM queue head and tail trackers */
    SMMI_DEBUG_REQUEST SmmDebugFrames[SMMI_DEBUG_Q_SIZE];      /**< Debug queue frames */
    SMMI_SVC_REQUEST   SmmSvcFrames[SMMI_SVC_FRAME_COUNT_MAX]; /**< SVC request frames */
    SMMI_SVC_REQUEST   SmmKeepAliveFrame;                      /**< Keep Alive frame - used for watchdog */
    // U32                 Reserved[4096 - (used memory in this structure) ];
} SMMI_SECURE_NON_SECURE_MEM, *PTR_SMMI_SECURE_NON_SECURE_MEM;

/**
 * Global shared memory between the main firmware and SMM.
 * This will be imported from image where this file is referenced and hence should
 * be defined in that image.
 */
extern PTR_SMMI_SECURE_NON_SECURE_MEM gPtrSmmCoreCommonMem;


/* Functions to be defined by the layers including this file (main firmware or SMM ) */
/**
 * @Name: smmiIpcMemcpy()
 *
 * @Description: This function provides the byte memcpy functionality for the IPC
 *               routines
 *
 * @param PtrDst  Pointer to the destination location for copy
 * @param PtrSrc  Pointer to the source destination for the copy
 * @param Size    Size in bytes to be copied
 *
 * @return Final destination pointer after copy
 ******************************************************************************/
void *smmiIpcMemcpy(void *PtrDst, const void *PtrSrc, U32 Size);

/**
 * @Name: smmiIpcFault()
 *
 * @Description: This function provides the assert capabilities in case of errors
 *               for the IPC routines
 *
 * @param Filename String for the filename where the fault happened.
 * @param Line     Line number where the fault happened.
 *
 ******************************************************************************/
void smmiIpcFault(char *FileName, U32 Line);

/** Conditional assert for IPC routines */
#define smmIpcAssert(TEST)  if( !(TEST)  ) { smmiIpcFault(__MODULE__, __LINE__); }

/** Validate that a given index is within the queue where PtrQIndex is pointer
 *  to required index */
#define SMM_Q_INDEX_VALID(PtrQ, PtrQIdx)                                       \
    (((U32)PtrQIdx >= (U32)PtrQ->PtrQBaseAddr) &&                              \
     ((U32)PtrQIdx < ((U32)PtrQ->PtrQBaseAddr + PtrQ->QSize)))

/* Queue management APIs/Functions */

/**
 *
 * @Name: smmiIpcQPtrIncrement()
 *
 * @Description: This function increments the queue head/tail pointers while
 *                handling the queue loop around scenario
 *
 * @param PtrQ      Pointer to @ref SMMI_Q_PROP holding queue metadata
 * @param PtrQIdx   Pointer to the queue head or tail that needs to be incremented
 *
 * @return   Incremented head/tail pointer value as required by input
 ******************************************************************************/
INLINE PTR_SMMI_Q_ENTRY
    smmiIpcQPtrIncrement(PTR_SMMI_Q_PROP PtrQ, PTR_SMMI_Q_ENTRY PtrQIdx)
{
    /* Verify the index is valid */
    smmIpcAssert(((PtrQ != NULL) && (PtrQIdx != NULL)));
    smmIpcAssert(SMM_Q_INDEX_VALID(PtrQ, PtrQIdx));

    PtrQIdx++;
    if( PtrQIdx == (PTR_SMMI_Q_ENTRY)((U32)PtrQ->PtrQBaseAddr + PtrQ->QSize) )
    {
        PtrQIdx = PtrQ->PtrQBaseAddr;
    }
    return PtrQIdx;
}

/**
 *
 * @Name: smmiIpcIsQueueFull()
 *
 * @Description: This function detects the queue full condition for an
 *               @ref SMMI_Q_TYPE queue.
 *
 * @param PtrQ  Pointer to @ref SMMI_Q_PROP holding queue metadata
 *
 * @retval TRUE  Queue being tested is full
 * @retval FALSE Queue being tested is not full
 ******************************************************************************/
INLINE BOOL smmiIpcIsQueueFull(PTR_SMMI_Q_PROP PtrQ)
{
    PTR_SMMI_Q_ENTRY ptrTail;
    BOOL             status = TRUE;

    /* Verify queue indices */
    smmIpcAssert(((PtrQ != NULL) && (PtrQ->PtrQTracker != NULL)));

    ptrTail = PtrQ->PtrQTracker->PtrQTail;
    ptrTail = smmiIpcQPtrIncrement(PtrQ, ptrTail);

    if( ptrTail != PtrQ->PtrQTracker->PtrQHead )
    {
        status = FALSE;
    }
    return status;
}

/**
 *
 * @Name: smmiIpcIsQueueEmpty()
 *
 * @Description: This function detects the queue empty condition for an
 *               @ref SMMI_Q_TYPE queue.
 *
 * @param PtrQ  Pointer to @ref SMMI_Q_PROP holding queue metadata
 *
 * @retval TRUE  Queue being tested is empty
 * @retval FALSE Queue being tested is not empty
 ******************************************************************************/
INLINE BOOL smmiIpcIsQueueEmpty(PTR_SMMI_Q_PROP PtrQ)
{
    BOOL            status = FALSE;

    /* Verify queue parameters */
    smmIpcAssert(((PtrQ != NULL) && (PtrQ->PtrQTracker != NULL)));

    /* Nothing in queue when head == tail */
    if( PtrQ->PtrQTracker->PtrQHead == PtrQ->PtrQTracker->PtrQTail )
    {
        status = TRUE;
    }
    return status;
}

/**
 *
 * @Name: smmiIpcQEntryPut()
 *
 * @Description: This function adds a new entry to @ref SMM_Q_TYPE queue after
 *               checking for availability in queue.
 *
 * @param PtrQ  Pointer to @ref SMMI_Q_PROP holding queue metadata
 * @param PtrEntry Pointer to queue entry that needs to be added
 *
 * @retval TRUE Entry added to the queue.
 * @retval FALSE Queue full or invalid. Entry not added to queue
 *
 * @note This function is not re-entrant and updates the queue trackers.
 *       It should be fenced in a multi-threaded environment by the caller.
 * @note This function should not be used for the debug queue.
 * @note This function has multiple returns.
 *
 ******************************************************************************/
INLINE BOOL smmiIpcQEntryPut(PTR_SMMI_Q_PROP PtrQ, PTR_SMMI_Q_ENTRY PtrEntry)
{
    PTR_SMMI_Q_ENTRY ptrTail;

    /* Verify queue parameters */
    smmIpcAssert(((PtrQ != NULL) && (PtrQ->PtrQTracker != NULL)));
    smmIpcAssert((PtrEntry != NULL));

    ptrTail = PtrQ->PtrQTracker->PtrQTail;
    smmIpcAssert(SMM_Q_INDEX_VALID(PtrQ, ptrTail));

    if( PtrQ->Qtype == SMMI_Q_TYPE_DEBUG )
    {
        return FALSE;
    }

    if( smmiIpcIsQueueFull(PtrQ) == FALSE )
    {
        ptrTail->Opcode    = PtrEntry->Opcode;
        ptrTail->SmmMsgPtr = PtrEntry->SmmMsgPtr;

        PtrQ->PtrQTracker->PtrQTail = smmiIpcQPtrIncrement(PtrQ, ptrTail);

        return TRUE;
    }
    return FALSE;
}

/**
 *
 * @Name: smmiIpcQEntryGet()
 *
 * @Description: This function retrieves an entry from @ref SMM_Q_TYPE queue.
 *
 * @param[in] PtrQ  Pointer to @ref SMMI_Q_PROP holding queue metadata
 * @param[out] PtrEntry Pointer to buffer where queue entry needs to be copied to
 *
 * @retval TRUE Entry retrieved from queue.
 * @retval FALSE Queue empty or invalid.
 *
 * @note This function is not re-entrant and updates the queue trackers.
 *       It should be fenced in a multi-threaded environment by the caller.
 * @note This function should not be used for debug Q as the debug Q head
 *       update will make the frame available for reuse.
 * @note This function has multiple returns.
 *
 ******************************************************************************/
INLINE BOOL smmiIpcQentryGet(PTR_SMMI_Q_PROP PtrQ, PTR_SMMI_Q_ENTRY PtrEntry)
{
    PTR_SMMI_Q_ENTRY ptrHead;

    /* Verify queue parameters */
    smmIpcAssert(((PtrQ != NULL) && (PtrQ->PtrQTracker != NULL)));
    smmIpcAssert((PtrEntry != NULL));

    ptrHead = PtrQ->PtrQTracker->PtrQHead;
    smmIpcAssert(SMM_Q_INDEX_VALID(PtrQ, ptrHead));

    if( PtrQ->Qtype == SMMI_Q_TYPE_DEBUG )
    {
        return FALSE;
    }

    if( smmiIpcIsQueueEmpty(PtrQ) == FALSE )
    {
        PtrEntry->Opcode    = ptrHead->Opcode;
        PtrEntry->SmmMsgPtr = ptrHead->SmmMsgPtr;

        PtrQ->PtrQTracker->PtrQHead = smmiIpcQPtrIncrement(PtrQ, ptrHead);

        return TRUE;
    }
    return FALSE;
}

/**
 *
 * @Name: smmiIpcDebugQentryGet()
 *
 * @Description: This function retrieves an entry from @ref SMM_Q_TYPE_DEBUG queue.
 *
 * @param[in] PtrQ  Pointer to @ref SMMI_Q_PROP holding queue metadata
 * @param[out] PtrDbgReq Pointer to buffer where queue entry needs to be copied to
 *
 * @retval TRUE Entry retrieved from queue.
 * @retval FALSE Queue empty or invalid.
 *
 * @note This function is not re-entrant and updates the queue trackers.
 *       It should be fenced in a multi-threaded environment by the caller.
 * @note This function is intended only for debug queue and should not be used
 *       for other queue types.
 * @note This function has multiple returns.
 *
 ******************************************************************************/
INLINE BOOL smmiIpcDebugQentryGet(PTR_SMMI_Q_PROP PtrQ, PTR_SMMI_DEBUG_REQUEST PtrDbgReq)
{
    PTR_SMMI_Q_ENTRY ptrHead;

    /* Verify queue parameters */
    smmIpcAssert(((PtrQ != NULL) && (PtrQ->PtrQTracker != NULL)));
    smmIpcAssert((PtrDbgReq != NULL));

    ptrHead = PtrQ->PtrQTracker->PtrQHead;
    smmIpcAssert(SMM_Q_INDEX_VALID(PtrQ, ptrHead));

    if( PtrQ->Qtype != SMMI_Q_TYPE_DEBUG )
    {
        return FALSE;
    }

    if( smmiIpcIsQueueEmpty(PtrQ) == FALSE )
    {
        if( ptrHead->Opcode == SMMI_OP_DEBUG )
        {
            smmiIpcMemcpy(
                (void *)PtrDbgReq,
                (void *)ptrHead->SmmMsgPtr.PtrSmmDebugReq,
                sizeof(SMMI_DEBUG_REQUEST));

            PtrQ->PtrQTracker->PtrQHead = smmiIpcQPtrIncrement(PtrQ, ptrHead);
            return TRUE;
        }

        /* Increment head anyways even if not debug message */
        PtrQ->PtrQTracker->PtrQHead = smmiIpcQPtrIncrement(PtrQ, ptrHead);
    }
    return FALSE;
}

/**
 *
 * @Name: smmiIpcDebugQentryPut()
 *
 * @Description: This function adds an entry to @ref SMM_Q_TYPE_DEBUG queue.
 *
 * @param[in] PtrQ  Pointer to @ref SMMI_Q_PROP holding queue metadata
 * @param[out] PtrDbgReq Pointer to buffer containing the data to be added
 *
 * @retval TRUE Entry added to queue.
 * @retval FALSE Queue Full or invalid. Entry not added to queue
 *
 * @note This function is not re-entrant and updates the queue trackers.
 *       It should be fenced in a multi-threaded environment by the caller.
 * @note This function is only intended for the debug queue and should not be
 *       used for other queue types.
 * @note This function has multiple returns.
 *
 ******************************************************************************/
INLINE BOOL smmiIpcDebugQentryPut(PTR_SMMI_Q_PROP PtrQ, PTR_SMMI_DEBUG_REQUEST PtrDbgReq)
{
    PTR_SMMI_Q_ENTRY ptrTail;

    /* Verify queue parameters */
    smmIpcAssert(((PtrQ != NULL) && (PtrQ->PtrQTracker != NULL)));
    smmIpcAssert((PtrDbgReq != NULL));

    ptrTail = PtrQ->PtrQTracker->PtrQTail;
    smmIpcAssert(SMM_Q_INDEX_VALID(PtrQ, ptrTail));

    if( PtrQ->Qtype != SMMI_Q_TYPE_DEBUG )
    {
        return FALSE;
    }

    if( smmiIpcIsQueueFull(PtrQ) == FALSE )
    {
        ptrTail->Opcode = SMMI_OP_DEBUG;

        smmiIpcMemcpy(
            (void *)ptrTail->SmmMsgPtr.PtrSmmDebugReq,
            (void *)PtrDbgReq,
            sizeof(SMMI_DEBUG_REQUEST));

        PtrQ->PtrQTracker->PtrQTail = smmiIpcQPtrIncrement(PtrQ, ptrTail);

        return TRUE;
    }
    return FALSE;
}

#endif // _SMM_IPCINTFC_H
