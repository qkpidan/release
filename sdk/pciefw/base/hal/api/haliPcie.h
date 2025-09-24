/***************************************************************************
 *                                                                         *
 *  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliPcie.h
 *          Title:  PCIe API
 *     Programmer:  Mike Kopps
 *  Creation Date:  11 May 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---  -------------------------------------------------------
 *  09/04/24  SS   DCSG01786823: Add sysDMA Length to sysDMA section of coredump
 *  08/07/24  VPK  DCSG01759340: Added declaration for haliPCIeSetRescWaitTimeouts.
 *                               Added variable SysDmaTimeout and SysDmaRescWaitTimeout
 *                               to structure HALI_PCIE_MSG_SEND.
 *  08/02/24  SH   DCSG01770444: Replaced non breaking space character with regular space
 *  09/16/24  VPK  DCSG01775918: CSET DCSG01759340: Added declaration for
 *                               haliPCIeSetRescWaitTimeouts. Added variables
 *                               SysDmaTimeout and SysDmaRescWaitTimeout
 *                               to structure HALI_PCIE_MSG_SEND.
 *  09/03/24  VPK  DCSG01744004: Added declaration for haliPcieUpstreamPortGet
 *  08/21/24  SH   DCSG10775932: CSET DCSG01770431: Replaced non breaking space
 *                               character to regular space character
 *  08/02/24  SH   DCSG01770431: Replaced non breaking space character to regular space character
 *  06/03/24  LT   DCSG01705518: Define the new macro for max unmurder time value  
 *  02/23/24  VP   DCSG01611771: Limit number of SysDMA channels to 1 to 
 *                 prevent RID corruption with mixed SIL/PrefixType usage
 *  04/25/23  KB   DCSG01448765: Add sysDMA section to coredump
 *  10/11/22  LT   DCSG01320558: Add AcpEnable field at HALI_PCIE_CONFIG
 *  03/24/22  MS   DCSG01131506: CSET DCSG01113394: Add structure to hold
 *                               DMA misc settings defined in XML
 *  03/23/22  MS   DCSG01170236: CSET DCSG01113987: Add HALI_ to few macro.
 *                               Move Unmurder timeout macro from halpcie.h
 *  01/17/22  KD   DCSG00946487: Added HAL IOC num defines
 *  01/04/22  JA   DCSG01101852: Add macro to calculate max PCIe port mask size in bytes
 *  12/13/21  MS   DCSG01092650: Increased receive buffer payload size
 *  10/25/21  AD   DCSG00920238: Removed POM reference
 *  09/27/21  KB   DCSG01046738: Remove defunct API
 *  02/25/21  PT   DCSG00318983: Assign explicit values to enum definitions.
 *  10/01/20  ASK  DCSG00316092: Update the constants (Max Port, IOCs) as per Atlas2 spec
 *  06/17/20  SAN  DCSG00233428: Add MSI allocation flags
 *  04/20/20  SAN  DCSG00159317: Lower MSI vectors from 32b -> 16b
 *  09/30/19  SAN  PEXSW-1392: Add API to retrieve expansion ROM image properties
 *  09/17/19  SAN  PEXSW-683: Increase port count from 96 -> 128 for 2 x1
 *  06/03/19  SAN  PEXSW-1001: Comment out some unused functions with ifdef
 *  04/23/19  SAN  PEXSW-1111: Add new haliPCIeSetCompletionTimeouts() API
 *  01/25/19  PU   PEXSW-537: Add Memory Transfer SysDMA Request Function
 *                 Prototype haliPCIeSysDmaMemXferReq
 *  11/16/18  PU   PEXSW-712: Add SysDMA Mem Req defines
 *  11/15/18  SAN  PEXSW-732: Move some HAL DMA timeouts here for external access
 *  10/10/18  PU   PEXSW-564: Re-factor to support unified SysDMA Operation
 *                 Added haliPCIeSysDmaIocReq for IOC/MPT SysDMA requests
 *                 Added haliPCIeSysDmaReq for all other SysDMA Requests
 *  06/20/17  KAM  SCGCQ01374584: Added HALI_PCIE_CONFIG_MPI_XXX defines for
 *                 default initialization values.
 *  03/09/17  SAN  SCGCQ01261251: Remove some unused/unnecessary public definitions
 *  03/06/17  BP   SCGCQ01212526: Updated HALI_PCIE_DSTPORT_DOWNSTREAM_MAX
 *  09/13/16  BP   SCGCQ00897915: Added support for diagnostic buffers.
 *  06/16/16  BP   SCGCQ01002880: Split MPI frame sizes into req, reply, and
 *                                chain frames.
 *  05/11/16  KAM  SCGCQ00896527: Added haliPCIeSendSenseData()
 *  04/19/16  BP   SCGCQ01051249: Cleaned up Doxygen tags.
 *  02/03/16  JTC  SCGCQ01024195: Add Adapter Reset enumerations.
 *  01/04/16  JTC  SCGCQ00890273: Added PIM (PCI memory mapping) and POM APIs.
 *  12/30/15  JTC  SCGCQ00896528: Add define for the maximum number of IOCs.
 *  08/14/15  JTC  SCGCQ00902160: Add Completion Timeout and Bus Mastering
 *                 Disabled error statuses.
 *  08/06/15  JTC  SCGCQ00894686: Changed IOCNum to DstPort for generic port routing
 *  06/30/15  JTC  SCGCQ00881340: Add units to RxPCIeMsgPayloadSize field
 *                 in HALI_PCIE_CONFIG structure.
 *  06/25/15  MJK  SCGCQ00877440: Add colons to function headers
 *  06/22/15  MJK  SCGCQ00877440: Add MaxReqsPerInt to HALI_PCIE_CONFIG
 *  06/09/15  MJK  SCGCQ00871276: Added haliPCIeMSIxBaseAddrSet and removed
 *                 haliPCIeConfigRegister.
 *  06/08/15  JTC  SCGCQ00866326: Added structures and a prototype for PCIe
 *                 Completion TLPs
 *  05/21/15  JTC  SCGCQ00860723: Added fields for PCIe  message configuration
 *  05/15/15  MJK  SCGCQ00860019: Add MSIx feature updates and IRQ priorities
 *  05/13/15  MJK  SCGCQ00859101: Add haliPCIeSysDma and haliPCIeMemoryMove
 *                 function headers and macros.
 *  05/11/15  MJK  SCGCQ00858158: Initial version for Tiger
 *
 * Description
 * ------------
 *  This file contains PCI Express interface APIs
 *
 *-------------------------------------------------------------------------
 */

#ifndef HALI_PCIE_H_INC
#define HALI_PCIE_H_INC

/** @addtogroup haliPcie PCIe Interface API
 *  @{ */


/** Define for the maximum number of IOCs in the system (HW limit) */
#define HALI_MAX_IOC                                (8)

typedef enum _HALI_IOC_NUM
{
    HALI_IOC_NUM_0                = 0,      /**< IOC 0  */
    HALI_IOC_NUM_1                = 1,      /**< IOC 1  */
    HALI_IOC_NUM_2                = 2,      /**< IOC 2  */
    HALI_IOC_NUM_3                = 3,      /**< IOC 3  */
    HALI_IOC_NUM_4                = 4,      /**< IOC 4  */
    HALI_IOC_NUM_5                = 5,      /**< IOC 5  */
    HALI_IOC_NUM_6                = 6,      /**< IOC 6  */
    HALI_IOC_NUM_7                = 7       /**< IOC 7  */
} HALI_IOC_NUM;

/** Max PCIe port number supported in HW
 *  NOTE: The port count may not match the actual number of ports HW supports.
 *  The chip may not use contiguous port numbering, so will, therefore, report
 *  port numbers higher than the total number of available ports. The number
 *  of ports firmware uses is based on highest possible port number so that
 *  bit positions in masks will align with true port numbers.
 **/
#define HALI_PCIE_MAX_PORT_COUNT                    (144)


/** Maximum PCIe port mask size in bytes */
#define HALI_PORT_MASK_SIZE_BYTES                   ((HALI_PCIE_MAX_PORT_COUNT + 7) / 8)

/** Default timeout in us for SysDMA, & other TLP generation code */
#define HALI_PCIE_DEF_TLP_GENERATION_TIMEOUT_US     (TIME_MS_TO_US(40))

/** Default timeout in us for PCI config read/write TLPs */
#define HALI_PCIE_DEF_TLP_PCI_CFG_TIMEOUT_US        (TIME_MS_TO_US(4))

/** Required margin betwen unmurder timeout and tag scoreboard timeout
 *  NOTE: As per HW recommendation, Unmurder timeout should always
 *  be greater (~14 ms) than tag SB timeout.
 */
#define HALI_PCIE_TAG_SB_UNMURDER_TIMEOUT_DIFF_MS   (14)

/** The Auto-unmurder timeout value is upto 1024 ms per HW design  */
#define HALI_PCIE_MAX_UNMURDER_TIME_MS              (1024)

/** This is the timeout for the auto-unmurder slot feature in the PEPP,
 *  which unmurders slots when a completion timeout occurred.
 *
 *  This timeout doesn't start until after the completion timeout of
 *  the request.
 *
 *  HALI_PCIE_PEPP_AUTOUNMURDERSLOT_TIMEOUT_MS macro is meant only for FPGA
 *  and COSIM platform. For other platforms, unMurder timeout is calculated
 *  by padding PCIe TLP completion timeout (tagSB timeout) with 14 ms.
 */
#if FPGA
    /* The FPGA's clock to the PCIe core is about 16x slower than real time. */
    #define HALI_PCIE_PEPP_AUTOUNMURDERSLOT_TIMEOUT_MS    (54 / 16)
#elif COSIM
    /* Veloce's clock to the PCIe core is about 5400x slower than real time.
     * That is so bad that we can't do much about it */
    #define HALI_PCIE_PEPP_AUTOUNMURDERSLOT_TIMEOUT_MS    (1)
#endif

/**
 * List of status values returned by HAL PCIe functions
 */
typedef enum _HALI_PCIE_STATUS
{
    /** Operation was successful */
    HALI_PCIE_STATUS_SUCCESS                            = 0x00,
    /** Operation failed */
    HALI_PCIE_STATUS_FAILURE                            = 0x01,
    /** A supplied parameter was not valid */
    HALI_PCIE_STATUS_INVALID_PARAMETER                  = 0x02,
    /** A requested resource was below the allowed threshold to be used or
     *  allocated */
    HALI_PCIE_STATUS_RESOURCE_BELOW_THRESHOLD           = 0x03,
    /** A necessary resource was unable to be allocated */
    HALI_PCIE_STATUS_RESOURCE_UNAVAILABLE               = 0x04,
    /** Memory which needed to be allocated was unavailable */
    HALI_PCIE_STATUS_MEMORY_UNAVAILABLE                 = 0x05,
    /** The requested operation is in progress */
    HALI_PCIE_STATUS_IN_PROGRESS                        = 0x06,
    /** The requested operation timed out */
    HALI_PCIE_STATUS_TIMEOUT                            = 0x07,
    /** Firmware or hardware was not in a state to accept the requested operation */
    HALI_PCIE_STATUS_INVALID_STATE                      = 0x08,
    /** The provided interrupt was invalid or not supported */
    HALI_PCIE_STATUS_INVALID_IRQ                        = 0x09,
    /** A provided SGE was not supported by this operation */
    HALI_PCIE_STATUS_INVALID_SGE                        = 0x0a,
    /** The configuration was unable to support the operation */
    HALI_PCIE_STATUS_INVALID_CONFIGURATION              = 0x0b,
    /** Data was unavailable to handle the requested operation */
    HALI_PCIE_STATUS_NO_DATA                            = 0x0c,
    /** The hardware reported a parity error when processing the request */
    HALI_PCIE_STATUS_HW_PARITY_ERROR                    = 0x0d,
    /** The hardware reported a bus fault when processing the request */
    HALI_PCIE_STATUS_HW_BUS_FAULT                       = 0x0e,
    /** A PCIe TLP was poisoned */
    HALI_PCIE_STATUS_HW_POISONED                        = 0x0f,
    /** A PCIe config operation received a Completion with Retry Status (CRS) */
    HALI_PCIE_STATUS_HW_CR_RETRY_STATUS                 = 0x10,
    /** A PCIe config operation received a Completion with Unsupported Request status (UR) */
    HALI_PCIE_STATUS_HW_UNSUPPORTED_REQ                 = 0x11,
    /** The link used to transmit a PCIe TLP was inactive */
    HALI_PCIE_STATUS_HW_LINK_INACTIVE                   = 0x12,
    /** A PCIe config operation received a Completion with Abort status (CA) */
    HALI_PCIE_STATUS_HW_COMPLETER_ABORT_STATUS          = 0x13,
    /** A PCIe request failed send back a completion in the required time */
    HALI_PCIE_STATUS_HW_COMPLETION_TIMEOUT              = 0x14,
    /** Bus mastering was disabled */
    HALI_PCIE_STATUS_HW_MASTERING_DISABLED              = 0x15,
    /** The selected PCIe Message Code and/or VendorID is already registered */
    HALI_PCIE_STATUS_PCIEMSGCODE_ALREADY_REGISTERED     = 0x16,
    /** The supplied destination port is invalid */
    HALI_PCIE_STATUS_INVALID_DST_PORT                   = 0x17,
    /** The supplied IOC Number was not valid */
    HALI_PCIE_STATUS_IOC_INVALID                        = 0x18,
    /** POM feature is removed and so reserve below error code for future use */
    HALI_PCIE_STATUS_RESERVED                           = 0x19,
    /** The supplied size was not valid */
    HALI_PCIE_STATUS_SIZE_INVALID                       = 0x1a,
    /** The supplied size was outside the defined range */
    HALI_PCIE_STATUS_SIZE_OUT_OF_RANGE                  = 0x1b
} HALI_PCIE_STATUS, *PTR_HALI_PCIE_STATUS;


/** Flags used during MSI vector allocation requests */
typedef enum _HALI_PCIE_MSI_FLAGS
{
    HALI_PCIE_MSI_FLAG_NONE          = 0,       /**< No flags */
    HALI_PCIE_MSI_FLAG_NON_SHAREABLE = (1 << 0) /**< Assigned MSI vector cannot be shared */
} HALI_PCIE_MSI_FLAGS, *PTR_HALI_PCIE_MSI_FLAGS;


/** HALI_PCIE_CONFIG default parameter values.  See the
 *  HALI_PCIE_CONFIG field descriptions for details. */
#define HALI_PCIE_CONFIG_MPI_RESOURCE_FRAMES            (8)
#define HALI_PCIE_CONFIG_MPI_HOST_FRAMES               (16)
#define HALI_PCIE_CONFIG_MPI_HIGH_PRIORITY_FRAMES       (8)
#define HALI_PCIE_CONFIG_MPI_REQUEST_FRAME_SIZE       (128)
#define HALI_PCIE_CONFIG_MPI_REPLY_FRAME_SIZE         (128)
#define HALI_PCIE_CONFIG_MPI_CHAIN_FRAME_SIZE         (128)
#define HALI_PCIE_CONFIG_MPI_COALESCING_TIMEOUT       (0xA)
#define HALI_PCIE_CONFIG_MPI_COALESCING_COUNT           (4)
#define HALI_PCIE_CONFIG_MPI_RX_PCIE_MSG_PAYLOAD_SIZE (128)
#define HALI_PCIE_CONFIG_MPI_NUM_TX_PCIE_MSGS           (4)
#define HALI_PCIE_CONFIG_MPI_MAX_REQS_PER_INT           (2)


/** Structure describing the requested configuration of the PCI Express
 *  block. */
typedef struct _HALI_PCIE_CONFIG
{
    U32     ResourceFrames;           /**< Number of resource frames available for firmware usage */
    U32     HostFrames[HALI_MAX_IOC]; /**< Ordinary Request Credit provided to each host */
    U32     HpFrames[HALI_MAX_IOC];   /**< High Priority Request Credit provided to each host */

    /* All frame sizes must be a minimum of 128 bytes and a multiple of 16 bytes */
    U8      ReqFrameSize;             /**< Size in bytes of each request frame */
    U8      ReplyFrameSize;           /**< Size in bytes of each reply frame; must be <= ReqFrameSize */
    U8      ChainFrameSize;           /**< Size in bytes of each chain frame */
    U8      NumberOfIocs;             /**< Number of IOCs to initialize. */
    U8      CoalescingTimeout;        /**< Interrupt coalescing timeout */
    U8      CoalescingCount;          /**< Interrupt coalescing count */
    U16     RxPCIeMsgPayloadSize;     /**< The maximum TLP payload size of a received PCIe message in bytes */
    U8      NumTxPCIeMsgs;            /**< The maximum number of PCIe Messages that can be pending for transmission at once */
    U8      MaxReqsPerInt;            /**< The maximum number of MPI requests to start per interrupt. */
    U16     AcpEnable : 1;            /**< The Accelerated Coherency Port(ACP) enable field */
    U16     Reserved2 : 15;
    U32     PCIeMsgThreadPriority;    /**< The priority of the PCIe message threads, both transmit and receive threads. */
} HALI_PCIE_CONFIG, *PTR_HALI_PCIE_CONFIG;


/** Structure to hold DMA misc settings used for DMA recovery on timeout */
typedef struct _HALI_DMA_REC_PARAMS
{
    U8    SysDmaMonitorTimeSec;    /**< The time in seconds for which SysDma HW is monitored before attempting a recovery*/
    U8    SysDmaRecTimeoutSec;     /**< The time in seconds for which FW attempts recovery for SysDma HW */
    U16   Reserved0;               /**< Reserved for future use */
    U32   Reserved1[4];            /**< Reserved for future use */
} HALI_DMA_REC_PARAMS, *PTR_HALI_DMA_REC_PARAMS;


/** The SGL Type field defines the format of the passed in SGL (or other
 *  equivalent list) describing the memory locations on the PCIe bus.
 *  NOTE: Some of the SGL types may not be supported and an error may be
 *  returned. */
/** Shift value for the SGL Type field within the Flags parameter of the
 *  haliPCIeMemoryMove function. */
#define HALI_PCIE_MEMMOVE_FLAGS_TYPE_SHIFT        (27)
/** SGL Type field mask */
#define HALI_PCIE_MEMMOVE_FLAGS_TYPE_MASK         (0x7 << HALI_PCIE_MEMMOVE_FLAGS_TYPE_SHIFT)
/** MPI formatted SGL */
#define HALI_PCIE_MEMMOVE_FLAGS_TYPE_MPI          ((U32)MPI2_SCSIIO_SGLFLAGS_TYPE_MPI    << HALI_PCIE_MEMMOVE_FLAGS_TYPE_SHIFT)
/** IEEE 32-bit formatted SGL */
#define HALI_PCIE_MEMMOVE_FLAGS_TYPE_IEEE32       ((U32)MPI2_SCSIIO_SGLFLAGS_TYPE_IEEE32 << HALI_PCIE_MEMMOVE_FLAGS_TYPE_SHIFT)
/** IEEE 64-bit formatted SGL */
#define HALI_PCIE_MEMMOVE_FLAGS_TYPE_IEEE64       ((U32)MPI2_SCSIIO_SGLFLAGS_TYPE_IEEE64 << HALI_PCIE_MEMMOVE_FLAGS_TYPE_SHIFT)
/** AHCI PRDT (Physical Region Descriptor Table) formatted */
#define HALI_PCIE_MEMMOVE_FLAGS_TYPE_AHCI_PRDT    (0x3 << HALI_PCIE_MEMMOVE_FLAGS_TYPE_SHIFT)
/** NVMe PRP (Physical Region Pages) List formatted */
#define HALI_PCIE_MEMMOVE_FLAGS_TYPE_NVME_PRPLIST (0x4 << HALI_PCIE_MEMMOVE_FLAGS_TYPE_SHIFT)
/** NVMe formatted SGL */
#define HALI_PCIE_MEMMOVE_FLAGS_TYPE_NVME_SGL     (0x5 << HALI_PCIE_MEMMOVE_FLAGS_TYPE_SHIFT)
/** PQI formatted SGL */
#define HALI_PCIE_MEMMOVE_FLAGS_TYPE_PQI_SGL      (0x6 << HALI_PCIE_MEMMOVE_FLAGS_TYPE_SHIFT)


/** The MPI SGL Data Location Address Space (DLAS) field in the
 *  haliPCIeMemoryMove function is used to describe the location of the system
 *  address. The following flags are ignored for non-MPI SGLs because they
 *  are in the SGE. */
/** Shift value for the DLAS field within the Flags parameter of the
 *  haliPCIeMemoryMove function. */
#define HALI_PCIE_MEMMOVE_ADDR_LOC_SHIFT          (28)
/** MPI DLAS field mask. */
#define HALI_PCIE_MEMMOVE_FLAGS_ADDR_MASK         ((U32)MPI2_SCSIIO_SGLFLAGS_ADDR_MASK      << HALI_PCIE_MEMMOVE_ADDR_LOC_SHIFT)
/** PCIe System address space. */
#define HALI_PCIE_MEMMOVE_FLAGS_SYSTEM_ADDR       ((U32)MPI2_SCSIIO_SGLFLAGS_SYSTEM_ADDR    << HALI_PCIE_MEMMOVE_ADDR_LOC_SHIFT)
/** IOC DDR address space. */
#define HALI_PCIE_MEMMOVE_FLAGS_IOCDDR_ADDR       ((U32)MPI2_SCSIIO_SGLFLAGS_IOCDDR_ADDR    << HALI_PCIE_MEMMOVE_ADDR_LOC_SHIFT)
/** IOC local bus address space. */
#define HALI_PCIE_MEMMOVE_FLAGS_IOCPLB_ADDR       ((U32)MPI2_SCSIIO_SGLFLAGS_IOCPLB_ADDR    << HALI_PCIE_MEMMOVE_ADDR_LOC_SHIFT)
/** IOC Non-Translated Address (NTA) address space.
 *  NOTE: NTA means that the PCIe core directly maps all 64 bits of the local bus
 *  address to a PCIe address without any translation for outbound transactions
 *  with Mn_TAttribute[15] asserted.
 *  NOTE: This address space is not available on ARM based IOCs. */
#define HALI_PCIE_MEMMOVE_FLAGS_IOCPLBNTA_ADDR    ((U32)MPI2_SCSIIO_SGLFLAGS_IOCPLBNTA_ADDR << HALI_PCIE_MEMMOVE_ADDR_LOC_SHIFT)


/** The direction field defines which direction the operation should take
 *  place in.  This is used for both haliPCIeMemoryMove and haliPCIeSysDma
 *  functions. */
/** Direction field mask. */
#define HALI_PCIE_MEMMOVE_FLAGS_DIRECTION_MASK    (0x00000001)
/** Move memory from IOC to Host */
#define HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST       (0)
/** Move memory from Host to IOC */
#define HALI_PCIE_MEMMOVE_FLAGS_HOST_TO_IOC       (1)


/** Flags structure for the Completion Information structure */
typedef struct _HALI_PCIE_CMPLTION_INFO_FLAGS
{
    union
    {
        struct
        {
            U32 ByteCount           :12;    /**< The number of bytes remaining in the request including the current packet */
            U32 Reserved12          : 1;    /**< Reserved */
            U32 CompletionStatus    : 3;    /**< The status of the completion (use PCIE_TLP_CMPLT_CMPLTSTATUS_* defines in pci.h) */
            U32 RspToMemRdLock      : 1;    /**< Whether or not this is a response to a Memory Read Lock request */
            U32 TrafficClass        : 3;    /**< The traffic class of the request */
            U32 RspTo0ByteRead      : 1;    /**< Whether or not this is a response to a 0-byte Read request. */
            U32 Reserved19to31      :11;    /**< Reserved */
        } Bits;
        U32 Word;
    } u;
} HALI_PCIE_CMPLTION_INFO_FLAGS, *PTR_HALI_PCIE_CMPLTION_INFO_FLAGS;


/** Information used to build a PCIe Completion TLP */
typedef struct _HALI_PCIE_COMPLETION_INFO
{
    HALI_PCIE_CMPLTION_INFO_FLAGS   Flags;          /**< Miscellaneous flags for the TLP */
    U8                              SysAddr;        /**< The system address from the request */
    U8                              CompletionTag;  /**< The value of the Tag field used in the request */
    U16                             RequestorBDF;   /**< Bus/Device/Function of the Requestor (in device id routing format) */
    U8                              DstPort;        /**< The destination port to send the Completion through.*/
    U8                              Reserved9;      /**< Reserved */
    U16                             LengthDW;       /**< The amount of data to transfer in 32-bit words */
    void *                          PtrLocalAddr;   /**< Local address where the data, if any to send, is stored */
} HALI_PCIE_COMPLETION_INFO, *PTR_HALI_PCIE_COMPLETION_INFO;


/** Enumeration of the different PCIe hardware reset levels. */
typedef enum _HALI_PCIE_RESET
{
    HALI_PCIE_RESET_ADAPTER_RESET = 0,          /** Adapter Reset through the FMU */
    HALI_PCIE_RESET_FUNCTION_LEVEL_RESET,       /** Function Level Reset */
    HALI_PCIE_RESET_MSG_UNIT_RESET              /** Message Unit Reset */
} HALI_PCIE_RESET, *PTR_HALI_PCIE_RESET;


/** Defines for System DMA Memory, IO and Config Read/Write Requests */
/** NOTE: These defines must match the PCIE_CORE_SYSDMA_CMDTYPE_XX values in hwRegs/maverick.h */
#define HALI_PCIE_SYSDMA_CMDTYPE_MEM_WR        (0) /* Same value as PCIE_CORE_SYSDMA_CMDTYPE_MEM_WR */
#define HALI_PCIE_SYSDMA_CMDTYPE_MEM_RD        (2) /* Same value as PCIE_CORE_SYSDMA_CMDTYPE_MEM_RD */
#define HALI_PCIE_SYSDMA_CMDTYPE_IO_WR         (4) /* Same value as PCIE_CORE_SYSDMA_CMDTYPE_IO_WR */
#define HALI_PCIE_SYSDMA_CMDTYPE_IO_RD         (6) /* Same value as PCIE_CORE_SYSDMA_CMDTYPE_IO_RD */
#define HALI_PCIE_SYSDMA_CMDTYPE_CFG_WR        (8) /* Same value as PCIE_CORE_SYSDMA_CMDTYPE_CFG_WR */
#define HALI_PCIE_SYSDMA_CMDTYPE_CFG_RD        (10)/* Same value as PCIE_CORE_SYSDMA_CMDTYPE_CFG_RD */

/** Define for SysDMA Channels */
/** NOTE: These defines must match the PCIE_CORE_SYSDMA_CHAN_XX values in hwRegs/maverick.h */
#define HALI_PCIE_CORE_SYSDMA_CHAN_0                            (0)
#define HALI_PCIE_CORE_SYSDMA_CHAN_1                            (1)
#define HALI_PCIE_CORE_SYSDMA_CHAN_2                            (2)
#define HALI_PCIE_CORE_SYSDMA_CHAN_3                            (3)
#define HALI_PCIE_CORE_SYSDMA_CHAN_MAX                          (1)

/** Defines for callers of System DMA APIs */
#define HALI_PCIE_SYSDMA_CALLER_HAM                         (1)
#define HALI_PCIE_SYSDMA_CALLER_PCIE_COMPLETION_SEND        (2)
#define HALI_PCIE_SYSDMA_CALLER_PCIE_VDM_SEND               (3)
#define HALI_PCIE_SYSDMA_CALLER_PCIE_CONFIG_OP              (4)
#define HALI_PCIE_SYSDMA_CALLER_PCIE_IO_PORT_OP             (5)
#define HALI_PCIE_SYSDMA_CALLER_IOC_REQ                     (6)
#define HALI_PCIE_SYSDMA_CALLER_MEM_TRANSFER_REQ            (7)
#define HALI_PCIE_SYSDMA_CALLER_MAX_ID                      (8)

/** Defines for numbers of historic System DMA errors that we want to maintain per channel */
#define HALI_PCIE_SYSDMA_ERROR_SNAPSHOT_HISTORY_LENGTH      (5)

/** Structure describing the PCIe TLP to transmit. Will be used for SysDMA Request */
typedef struct _HALI_PCIE_MSG_SEND
{
    U64     SystemAddr;             /* 0x00-0x07 */ /**< PCIe address to send the request to */
    U64     LocalAddr;              /* 0x08-0x0F */ /**< Local address pointing to the TLP payload */
    U16     RequesterId;            /* 0x10-0x11 */ /**< Requester ID (Smart Switch Mode only) */
    U16     CompleterId;            /* 0x12-0x13 */ /**< Completer ID (Smart Switch Mode only) */
    U8      CallerID;               /* 0x14      */ /**< Caller ID of the module which calls sysDMA API */
    U8      PCIeTag;                /* 0x15      */ /**< The value of the Tag field in the PCIe message */
    U16     Reserved;               /* 0x16-0x17 */ /**< Reserved */
    U32     Length;                 /* 0x18-0x1B */ /**< The number of bytes to send in the payload */
    UL64    EndTime;                /* 0x1C-0x23 */ /**< The end time based on operation type */
    U32     SysDmaTimeout;          /* 0x24-0x27 */ /**< Maximum delay for which FW waits after triggering SysDMA */
    U32     SysDmaRescWaitTimeout;  /* 0x28-0x2B */ /**< Maximum delay for which FW waits for SysDMA resources */
    struct
    {
        U32 DstPort         : 8;    /* bits 0-7  */ /**< The Destination port to send the
                                                         PCIe message out Or Ioc Number */
        U32 MessageCode     : 8;    /* bits 8-15 */ /**< The Code field in a PCIe messsage */
        U32 Reserved16to17  : 2;    /* bits 16-17*/ /**< Reserved */
        U32 MessageRouting  : 3;    /* bits 18-20*/ /**< How to route the message */
        U32 IsIocRequest    : 1;    /* bits 21   */ /**< Identifies if the SysDMA Request is for an IOC */
        U32 IsCustomHdr     : 1;    /* bits 22   */ /**< Identifies if Custom fields to be used */
        U32 Reserved23to27  : 5;    /* bits 23-27*/ /**< Reserved */
        U32 CommandType     : 4;    /* bits 28-31*/ /**< The TLP type (command) */
    } Flags;
} HALI_PCIE_MSG_SEND, *PTR_HALI_PCIE_MSG_SEND;


/** Structure describing the register dump for a System DMA channel */
typedef struct _HALI_PCIE_SYSDMA_REG_DUMP
{
   U64                              SysDmaLocalAddr;
   U64                              SysDmaPCIAddr;
   U32                              SysDmaAttributes;
   U32                              SysDmaStatus;
   U32                              SysDmaLength;
}HALI_PCIE_SYSDMA_REG_DUMP, *PTR_HALI_PCIE_SYSDMA_REG_DUMP;


/** Structure describing a snapshot of a System DMA error */
typedef struct _HALI_PCIE_SYSDMA_ERROR_SNAPSHOT
{
    U16                         CallerID;
    U16                         Reserved;
    U32                         Status;
    U64                         Timestamp;
    HALI_PCIE_SYSDMA_REG_DUMP   RegDump;
} HALI_PCIE_SYSDMA_ERROR_SNAPSHOT_ENTRY, *PTR_HALI_PCIE_SYSDMA_ERROR_SNAPSHOT_ENTRY;


/**
 * @Name: haliPCIeInit()
 *
 * @Description: This function is called to initialize the PCIe hardware.  It
 *               will allocate memory for receive and transmit queues and
 *               populate the appropriate hardware queues with those elements.
 *               It will create OS queues and the associated hardware mutexes
 *               for SysDMA.  It will generate the OS queue for the requests,
 *               and will start threads for handling requests for the
 *               appropriate subsystems. This function will configure interrupt
 *               service routines for interrupts, and various errors.  This
 *               function will also initialize all sub blocks within the top
 *               level PCIe block.
 *
 * @param[in] PtrConfig A pointer to a structure containing information used to
 *                      configure the PCI Express firmware block.
 *
 * @retval HALI_PCIE_STATUS_SUCCESS Initialization of the PCIe hardware and
 *         firmware was successful
 * @retval HALI_PCIE_STATUS_FAILURE A failure occurred during initialization
 * @retval HALI_PCIE_STATUS_RESOURCE_UNAVAILABLE A required OS service (such as
 *         a Mutex or Queue) could not be allocated.
 * @retval HALI_PCIE_STATUS_MEMORY_UNAVAILABLE Memory could not be allocated to
 *         fulfill the requested configuration.
 */
HALI_PCIE_STATUS haliPCIeInit( PTR_HALI_PCIE_CONFIG PtrConfig );


/**
 * @Name: haliPCIeSetCompletionTimeouts()
 *
 * @Description: Sets PCI completion timeouts for operations. These are used
 *               when waiting for DMA HW completion via polling or interrupt.
 *               It also does required calculation for unMurder timeout and
 *               sets it in register. This timeout is used for the auto-unmurder
 *               slot feature in the PEPP, which unmurders slots when a
 *               completion timeout occurred.
 *
 * @param PciConfigCtoUs  - Microsecond timeout for PCI config and I/O read/write
 * @param PcieTlpCtoUs    - Microsecond timeout for all other PCIe TLP operations
 *
 * @return HALI_PCIE_STATUS - Status Codes defined by HALI_PCIE_STATUS
 *
 * @note If the timeout value supplied is 0, a pre-determined internal default
 *       value will be used.
 */
HALI_PCIE_STATUS haliPCIeSetCompletionTimeouts( U32 PciConfigCtoUs,
                                                U32 PcieTlpCtoUs );


/**
 * @Name: haliPCIeSetRescWaitTimeouts()
 *
 * @Description: Sets PCI completion timeouts to wait for acquiring the resources.
 *
 * @param PcieConfigRescWaitUs - Microsecond timeout for PCI config and I/O read/write
 * @param PciTlpRescWaitUs   - Microsecond timeout for all other PCIe TLP operations
 *
 * @return HALI_PCIE_STATUS - Status Codes defined by HALI_PCIE_STATUS
 *
 * @note If the timeout value supplied is 0, a pre-determined internal default
 *       value will be used.
 */
HALI_PCIE_STATUS haliPCIeSetRescWaitTimeouts( U32 PcieConfigRescWaitUs,
                                              U32 PciTlpRescWaitUs );


/**
 * @Name: haliPciEromGetProperties()
 *
 * @Description: Returns properties of the expansion ROM image in flash for MPT endpoint
 *
 * @param PtrPtrErom  Pointer to a pointer that will contain the base address of the
 *                    expansion ROM image in flash.
 * @param PtrSize     Pointer to a 32-bit value that will contain the expansion ROM size
 *
 * @retval HALI_PCIE_STATUS_SUCCESS - A valid expansion ROM image was found
 * @retval HALI_PCIE_STATUS_INVALID_PARAMETER - One or more parameters is NULL
 * @retval HALI_PCIE_STATUS_RESOURCE_UNAVAILABLE - No valid expansion ROM image found
 *
 * @note If no expansiom ROM image detected, the returned pointer will be NULL and
 *       size will be 0.
 * @note The function will traverse all ROMs in the image and include in the total size.
 * @note Function has multiple returns
 */
HALI_PCIE_STATUS haliPciEromGetProperties( U8 **PtrPtrErom,
                                           U32 *PtrSize );


/**
 * @Name: haliPCIeSysDmaIocReq()
 *
 * @Description This function is called to perform an IOC Based SysDMA Request.
 *              This function calls haliPCIeSysDmaReq() to perform the SysDMA
 *              operation.
 *
 * @param[in] IocNum Host bus to make the request on.
 * @param[in] Length Number of bytes to transfer.
 * @param[in] Flags Contains configuration details for the transfer, such as the
 *                  direction of the transfer.
 * @param[in] SysAddr A 64-bit PCI space address used for the transfer. The address
 *                    is not error-checked.
 * @param[in] PtrLocalAddr A CPU accessible pointer to the local memory used for
 *                         the transfer. The address is not error-checked.
 *
 * @return HALI_PCIE_STATUS_SUCCESS or an error code returned by haliPCIeSysDmaReq()
 *
 */
HALI_PCIE_STATUS haliPCIeSysDmaIocReq( const U32 IocNum,
                                       const U32 Length,
                                       const U32 Flags,
                                       const U64 SysAddr,
                                       void *PtrLocalAddr );


/**
 * @Name: haliPCIeSysDmaMemXferReq()
 *
 * @Description: SysDMA Requests to do Memory Read or Memory Write i.e.
 *               transfer data from external memory to OCM or from OCM
 *               to external memory(System memory or any other endpoint
 *               mapped memory).
 *
 * @param SystemAddress   - Remote Address
 * @param PtrLocalAddress - Local Buffer Address
 * @param XferSize        - Transfer Size of the Request
 * @param RequesterId     - Requester Id for the Transfer
 * @param DstPort         - Destination Port to be used for the Transfer
 * @param IsExtToOcm      - Indicates Direction (To/From OCM)
 *
 * @return HALI_PCIE_STATUS - Status Codes defined by HALI_PCIE_STATUS
 */
HALI_PCIE_STATUS haliPCIeSysDmaMemXferReq( U64 SystemAddress,
                                           void *PtrLocalAddress,
                                           U32 XferSize,
                                           U16 RequesterId,
                                           U8 DstPort,
                                           U8 IsExtToOcm );


/**
 * @Name: haliPCIeSysDmaReq()
 *
 * @Description This function is called to perform a single memory movement to
 *              or from host memory.  This function accesses a shared resource,
 *              so it may block.
 *
 * @param[in] PtrSysDmaReq Structure holds all required SysDMA Request Params
 *
 * @retval HALI_PCIE_STATUS_SUCCESS The transfer completed successfully.
 * @retval HALI_PCIE_STATUS_INVALID_STATE There was an error waiting
 * @retval HALI_PCIE_STATUS_TIMEOUT The WaitTimeout limit was reached waiting
 *         for the completion.
 * @retval HALI_PCIE_STATUS_PARITY_ERROR A parity error was received during the
 *         transfer.  The transfer terminated when the error was received.  The
 *         amount of data transferred is indeterminate.
 * @retval HALI_PCIE_STATUS_BUS_FAULT A bus fault occurred during the transfer.
 *         The transfer terminated when the error was received.  The amount of
 *         data transferred is indeterminate.
 * @retval HALI_PCIE_STATUS_RESOURCE_UNAVAILABLE Access to the SysDMA hardware
 *         for the given IocNum was not granted, so the request could not
 *         continue.
 */
HALI_PCIE_STATUS haliPCIeSysDmaReq( PTR_HALI_PCIE_MSG_SEND PtrSysDmaReq );


/**
 * @Name: haliPCIeSysDmaIsDmaChanEnabled
 *
 * @Description This function returns a DMA channel status: enabled or disabled.
 *              Note: This API is added for test purpose only.
 *
 * @param[in] DmaChan   System DMA Channel
 *
 * @retval TRUE  A DMA channel is enabled
 * @retval FALSE A DMA channel is disabled
 *
 */
BOOL haliPCIeSysDmaIsDmaChanEnabled( U8 DmaChan );

/**
 * @Name: haliPCIeSysDmaParityWorkaround
 *
 * @Description This function is called to issue memory write TLP from every SysDMA channel.
 *              For PEX89000 A0, SysDMA requires a workaround due to a false HW parity
 *              issue during initialization. The workaround is to initiate a 16B memory
 *              write TLP from MPT0; however, the MPT's bus master is disabled to
 *              prevent the TLP from going out, causing it to get dropped by HW. This
 *              memory write is issued for each SysDMA channel to initialize each. This
 *              prevents the SysDMA RAM from reporting false parity errors in future.
 *              PtrSysDmaReq is required to be filled in prior to calling this
 *              function.
 *
 * @retval HALI_PCIE_STATUS_SUCCESS The transfer completed successfully.
 * @retval HALI_PCIE_STATUS_INVALID_STATE There was an error waiting
 * @retval HALI_PCIE_STATUS_TIMEOUT The WaitTimeout limit was reached waiting
 *         for the completion.
 * @retval HALI_PCIE_STATUS_PARITY_ERROR A parity error was received during the
 *         transfer.  The transfer terminated when the error was received.  The
 *         amount of data transferred is indeterminate.
 * @retval HALI_PCIE_STATUS_BUS_FAULT A bus fault occurred during the transfer.
 *         The transfer terminated when the error was received.  The amount of
 *         data transferred is indeterminate.
 * @retval HALI_PCIE_STATUS_RESOURCE_UNAVAILABLE Access to the SysDMA hardware
 *         for the given IocNum was not granted, so the request could not
 *         continue.
 */
HALI_PCIE_STATUS haliPCIeSysDmaParityWorkaround( void );

/**
 * @Name: haliPCIeMemoryMove()
 *
 * @brief Transfer data using an SGL
 *
 * @Description: Latest PLI Spec at the time of writing this function reads:
 *               "The PL calls haliPCIeMemoryMove() when it needs to move data such
 *                 as SCSI sense data or simulated SCSI command data for a SATA
 *                 device (e.g., inquiry data, sense data, read capacity data,
 *                 etc.). The format of the SGL may be MPI, IEEE-32 or IEEE-64.
 *                 The format is specified by the TYPE field of the Flags
 *                 parameter.
 *                The Scatter Gather List (SGL) pointed to by the SGE
 *                 parameter may describe a buffer located in host or controller
 *                 memory. The direction of the data transfer is indicated by
 *                 the DIRECTION field of the Flags parameter. For more
 *                 information regarding MPI and IEEE SGLs, please refer to the
 *                 LSI Message Passing Interface (MPI) specification Revision
 *                 2.5.
 *                When this function returns to its caller, the data transfer
 *                 must be complete unless a problem was encountered during the
 *                 transfer.  The transfers performed by this function are not
 *                 considered performance critical transfers because they do not
 *                 occur within the main I/O path and are generally quite short
 *                 (i.e., less than 256 bytes.)"
 *
 * @param[in] IocNum The number of the IOC to which the data is being moved to.
 * @param[in] PtrSge Pointer to the first Scatter/Gather Entry (SGE) within the
 *                   SGL to be processed. The format of the SGL may be MPI,
 *                   IEEE-32 or IEEE-64.
 * @param[in,out] PtrEffectiveAddr Address of the buffer within the controller
 *                                to be used during the transfer. The buffer
 *                                addressed by the EffectiveAddr parameter is
 *                                always located in the controller's memory
 *                                address space.
 * @param[in] Length Number of bytes to transfer.
 * @param[in] SkipCount Number of bytes in the SGL to skip before starting the
 *                      transfer.
 * @param[out] PtrDataTransferred Pointer to the location where the number of
 *                                bytes transferred will be returned.
 * @param[in] Flags This value contains several flags that are needed to perform
 *                  the data transfer:
 *                     Bits[31:30] MPI SGL Data Location Address Space (not used
 *                         for non-MPI formatted SGLs):
 *                             0 = PCI (System)
 *                             1 = IOC (DDR)
 *                             2 = IOC (AXI)
 *                             3 = Reserved
 *                     Bits[29:27] SGL Type
 *                             0 = Fusion-MPT MPI
 *                             1 = IEEE 32 bit address
 *                             2 = IEEE 64 bit address
 *                             3 = AHCI PRDT
 *                             4 = NVME PRP List
 *                             5 = NVME SGL
 *                             6 = PQI SGL
 *                             7, 8 = Reserved
 *                     Bit 0   Direction
 *                             0 = The current buffer is to be filled by the
 *                                 operation (HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST).
 *                             1 = The current buffer contains data that will be
 *                                 used by the operation
 *                                 (HALI_PCIE_MEMMOVE_FLAGS_HOST_TO_IOC).
 *
 * @retval HALI_PCIE_STATUS_SUCCESS Successful completion.
 * @retval HALI_PCIE_STATUS_MEMORY_UNAVAILABLE Memory required to operate the
 *         transfer could not be allocated.
 * @retval HALI_PCIE_STATUS_INVALID_STATE There was an error waiting for the DMA
 *         operation to complete.
 * @retval HALI_PCIE_STATUS_TIMEOUT A DMA operation timed out
 * @retval HALI_PCIE_STATUS_FAILURE MPI SGL SGEFlags Direction does not match
 *         Flags Direction or an INVALID SGL Type was passed.
 *
 * @note SysDma must be enabled
 * @note DMA must not cross a 4G boundary
 * @note This function only supports 64-bit IEEE chains in IEEE mode
 */
HALI_PCIE_STATUS haliPCIeMemoryMove( const U32 IocNum,
                                     PTR_MPI2_SGE_IO_UNION PtrSge,
                                     void * PtrEffectiveAddr,
                                     U32 Length,
                                     U32 SkipCount,
                                     PU32 PtrDataTransferred,
                                     U32 Flags );


/**
 * @Name: FPTR_HALI_PCIE_MSI_HANDLER()
 *
 * @Description: Function prototype for a MSI vector interrupt handler
 *               function. This function prototype will be called when an
 *               allocated and enabled vector is received. As MSI vectors
 *               may be shared, the callback must return a BOOLEAN to indicate
 *               whether its respectivce device had an active interrupt.
 *
 * @param[in] Vector - The MSI vector number triggering the callback.
 * @param[in] PtrContext - Context variable provided when registering the callback
 *
 * @retval FALSE - The device did not have an active interrupt or unable to handle it
 * @retval TRUE  - The device had an active interrupt source & it was handled
 *
 */
typedef BOOL (*FPTR_HALI_PCIE_MSI_HANDLER)( const U16 Vector,
                                            void *PtrContext );


/**
 * @Name: haliPCIeMSIxBaseAddrSet()
 *
 * @Description: Used to provide the HAL the base address of the MSI table in PCI
 *               address space. This address is defined to be the PCI space address
 *               of PIM0. This function must be called before any other MSI function.
 *
 * @param[in] BaseAddr The 64-bit PCI space base address of the MSI table
 *
 */
void haliPCIeMSIxBaseAddrSet( const U64 BaseAddr );


/**
 * @Name: haliPCIeMSIxAlloc()
 *
 * @Description: Used to allocate an MSI vector for use by PCIe devices. Vectors will
 *               be disabled by default initially & will not be enabled until the first
 *               handler is registered for it. The assigned MSI vector may be shared
 *               by other devices, unless the NON_SHAREABLE flag is set in the parameter.
 *
 * @param[in]  Flags - Any bitwise combination of HALI_PCIE_MSI_FLAGS
 * @param[out] PtrVectorNum - Pointer to a buffer to store the assigned MSI
 *                            vector number.
 * @param[out] PtrPCIeAddress - Pointer to buffer to store the assigned MSI
 *                              vector address to program into the device.
 * @param[out] PtrVectorData - Pointer to a buffer to store the assigned MSI
 *                             vector data to write into the device.
 *
 * @retval HALI_PCIE_STATUS_SUCCESS An MSI vector was successfully allocated and
 *                                  the return parameters are valid
 * @retval HALI_PCIE_STATUS_INVALID_PARAMETER A required pointer parameter pointed
 *                                            to invalid memory
 * @retval HALI_PCIE_STATUS_RESOURCE_UNAVAILABLE No available vector to allocate or
 *                                               reached max allocations for vector.
 * @retval HALI_PCIE_STATUS_INVALID_STATE MSI hardware has not be initialized
 * @retval HALI_PCIE_STATUS_INVALID_CONFIGURATION The MSI table PCI base address has
 *                                                not yet been provided
 */
HALI_PCIE_STATUS haliPCIeMSIxAlloc( HALI_PCIE_MSI_FLAGS Flags,
                                    PU16 PtrVectorNum,
                                    PU64 PtrPCIeAddress,
                                    PU32 PtrVectorData );


/**
 * @Name: haliPCIeMSIxFree()
 *
 * @Description: Used to free a previously allocated MSI vector. A vector may not
 *               be freed until all registered handlers associated with it are released.
 *
 * @param[in] VectorNum The MSI vector to free.
 *
 * @retval HALI_PCIE_STATUS_SUCCESS The vector was successfully freed & will no longer
 *                                  trigger interrupts
 * @retval HALI_PCIE_STATUS_INVALID_IRQ The supplied vector was invalid
 * @retval HALI_PCIE_STATUS_IN_PROGRESS A handler is still registered for the supplied vector
 */
HALI_PCIE_STATUS haliPCIeMSIxFree( const U16 VectorNum );


/**
 * @Name: haliPCIeMSIxRegisterHandler()
 *
 * @Description: This function is used to register a handler for an allocated MSI
 *               vector. The handler includes a context parameter which will be
 *               passed to the handler when the MSI interrupt triggers.
 *
 * @param[in] VectorNum The MSI vector number to register the handler for. This
 *                      must have been allocated previously with haliPCIeMSIxAlloc.
 * @param[in] FPtrHandler A pointer to the function to call when the MSI interrupt
 *                        for the supplied vector triggers.
 *                        If NULL, the existing registered handler will be removed.
 * @param[in] PtrContext The parameter to pass to the handler when it is called
 *
 * @retval HALI_PCIE_STATUS_SUCCESS The handler was successfully registered for the vector
 * @retval HALI_PCIE_STATUS_INVALID_IRQ The supplied vector was invalid
 * @retval HALI_PCIE_STATUS_INVALID_STATE The vector was not previously allocated
 * @retval HALI_PCIE_STATUS_RESOURCE_BELOW_THRESHOLD Attempt to register more than one handler
 *                                                   for a non-shareable vector
 * @retval HALI_PCIE_STATUS_IN_PROGRESS A handler is already registered for the supplied vector
 * @retval HALI_PCIE_STATUS_MEMORY_UNAVAILABLE Unable to allocate memory for handler
 */
HALI_PCIE_STATUS haliPCIeMSIxRegisterHandler( const U16 VectorNum,
                                              FPTR_HALI_PCIE_MSI_HANDLER FPtrHandler,
                                              void *PtrContext );


/**
 * @Name: haliPCIeMSIxReleaseHandler()
 *
 * @Description: Release a previously registered handler for an MSI vector.
 *
 * @param[in] VectorNum The MSI vector number to release handler for
 *
 * @retval HALI_PCIE_STATUS_SUCCESS The vector was successfully released
 * @retval HALI_PCIE_STATUS_INVALID_IRQ The supplied vector was invalid
 * @retval HALI_PCIE_STATUS_INVALID_STATE -----
 */
HALI_PCIE_STATUS haliPCIeMSIxReleaseHandler( const U16 VectorNum );


/**
 * @Name: haliPCIeCompletionSend()
 *
 * @Description: This function is called to transmit a PCIe Completion TLP to a
 *               peer on the bus.  The HAL does not track the various requests
 *               and the corresponding tags, so it is not possible for the HAL to
 *               perform any rule check on the formulation of the Completion TLP,
 *               therefore this error checking is up to the caller.
 *
 * @param PtrCompletionInfo The information structure describing the Completion
 *
 * @retval HALI_PCIE_STATUS_SUCCESS The transfer completed successfully
 * @retval HALI_PCIE_STATUS_INVALID_PARAMETER An invalid parameter was passed in
 *         for configuration
 * @retval HALI_PCIE_STATUS_PARITY_ERROR A parity error was received during the
 *         transfer on the SHELL bus.  The transfer terminated when the error
 *         was received. The amount of data transferred is indeterminate.
 * @retval HALI_PCIE_STATUS_BUS_FAULT A bus fault occurred during the transfer.
 *         The transfer terminated when the error was received.  The amount of
 *         data transferred is indeterminate.
 * @retval HALI_PCIE_STATUS_INVALID_DST_PORT An invalid destination port was
 *         used
 * @retval Misc All return values from halPCIeSysDmaStatus
 *
 */
HALI_PCIE_STATUS haliPCIeCompletionSend( PTR_HALI_PCIE_COMPLETION_INFO PtrCompletionInfo );


#ifdef PCI4_ARM_FW_API_UNSUPPORTED
/**
 * @Name: haliPCIeBar0MapLocalMem()
 *
 * @Description: This function is used to map local AXI memory to a PCIe
 *             address.
 *
 * @param LocalAddress The local AXI address to map.
 * @param Size The size of the memory to map out in bytes.  THis must be in
 *             powers of 2 multiplied by 4KB (4KB, 8KB, 16KB).  The largest
 *             value available is 2GB.
 * @param PtrPCIAddress An optional parameter to save off the PCIe Address the
 *                      local AXI address maps into.  This value is only valid
 *                      if the call returns successfully.
 *
 * @retval HALI_PCIE_STATUS_SUCCESS The initialization succeeded
 * @retval HALI_PCIE_STATUS_INVALID_STATE The base address of the MSI vectors
 *         was not initialized.
 * @retval HALI_PCIE_STATUS_SIZE_OUT_OF_RANGE The requested mapping size was
 *         above or below the defined valid range.
 * @retval HALI_PCIE_STATUS_SIZE_INVALID The requested mapping size was not
 *         valid
 * @retval HALI_PCIE_STATUS_RESOURCE_UNAVAILABLE The requested mapping was not
 *         available.  There were no more hardware mapping resources available.
 *
 * @note This function has multiple returns.
 */
HALI_PCIE_STATUS haliPCIeBar0MapLocalMem( const U32 LocalAddress,
                                          const U32 Size,
                                          PU64 PtrPCIAddress );
#endif


/**
 * @Name: haliPCIeSendSenseData()
 *
 * @Description: This function will send SCSI sense data to a host.
 *
 * @param PtrMsg  A pointer to the SCSI request/response buffer.
 * @param PtrSenseData  A pointer to the CPU accessible buffer containing the data to send
 * @param SenseDataLength  The length in bytes of the buffer PtrSenseData
 *
 * @return HALI_PCIE_STATUS_SUCCESS if the operation completes sucecssfully or an error value
 *         otherwise.
 */
HALI_PCIE_STATUS haliPCIeSendSenseData( PTR_MSG_IOC PtrMsg,
                                        void *PtrSenseData,
                                        U32 SenseDataLength );


/**
 * @Name halPCIeEnterSysDmaErrHandling
 *
 * @Description Check the sysDMA status and decide whether to run the error handling
 *
 * @param[in] Status sysDMA channel status
 *
 * @param[in] PtrSysDmaReq Structure holds all required SysDMA Request Params
 *
 * @param[in] DmaChan sysDMA channel
 *
 * @return none
 *
 *****************************************************************************/
void halPCIeEnterSysDmaErrHandling(HALI_PCIE_STATUS Status, PTR_HALI_PCIE_MSG_SEND PtrSysDmaReq, U8 DmaChan);


/**
 * @Name haliPcieUpstreamPortGet
 *
 * @Description Get the upstream port number from the CCR register.
 
 * @return The upstream port number.
 *
 *****************************************************************************/
U8 haliPcieUpstreamPortGet( void );


/** @} */

#endif /* HALI_PCIE_H_INC */
