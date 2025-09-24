/**
 * @file    mctpiFwApi.h
 *
 * @brief   Interfaces between MCTP Core and Firmware
 *
 * @details This file defines the API and data structures between MCTP Core and Firmware.
 *          This file mainly includes initialization related routines of the MCTP Core Module.
 *
 * @copyright Copyright 2019-2024 Broadcom. Broadcom Confidential, all rights reserved.
 */

#ifndef _MCTP_FW_API_H
#define _MCTP_FW_API_H


/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */
/**
 * @defgroup mctpFwApi Interfaces between MCTP Core and Firmware
 * @brief    Definitions for APIs and Data Structures between MCTP Core and Firmware.
 *           This chapter mainly describes initialization related routines of the MCTP
 *           Modules.
 * @{
 **/

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */
#define MCTP_DBG_CFG_OPTION_ENABLE_ALL_APP (0xFC)           /**< Value of Debug configuration option all */

 /*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */
#pragma pack(1)

/**
 * @brief MCTP packet transmit mode over transport binding
 *
 * @note  Currently burst mode is supported for I3C and I2C Binding
 */
enum _MCTP_PKT_TRANSMIT_MODE
{
    MCTP_PKT_TRANSMIT_MODE_SINGLE = 0,   /**< MCTP packets will be sent one by one */
    MCTP_PKT_TRANSMIT_MODE_BURST  = 1,   /**< Application MCTP message will be split in to multiple MCTP packets */
                                         /**< based on MTU size and it will be sent to transport binding at single go  */
    MCTP_PKT_TRANSMIT_MODE_MAX_COUNT     /**< Maximum packet transmit mode enum */
};
/** Definition of MCTP_PKT_TRANSMIT_MODE */
typedef MCTP_U8 MCTP_PKT_TRANSMIT_MODE;

/**
 * @brief MCTP_DEBUG_ARG_OPTION defines the Arg2 values for the OOB_MON_DEBUG_MENU_DBG_ENABLE/OOB_MON_DEBUG_MENU_DBG_DISABLE
 */
typedef enum _MCTP_DEBUG_ARG_OPTION
{
    MCTP_DEBUG_ARG_RESERVED            = 0x00, /**< Reserved*/
    MCTP_DEBUG_ARG_TRANSPORT_SMBUS     = 0x01, /**< SMBUS transport interface */
    MCTP_DEBUG_ARG_TRANSPORT_PCIE_VDM  = 0x02, /**< PCIe transport interface */
    MCTP_DEBUG_ARG_TRANSPORT_MCTP      = 0x03, /**< MCTP transport interface of all MCTP applications */
#if F_OOB_LIB_I3C_SUPPORT
    MCTP_DEBUG_ARG_TRANSPORT_I3C       = 0x04, /**< I3C transport interface */
#endif
} MCTP_DEBUG_ARG_OPTION;

/**
 * @brief  MCTP_MEM_ATTR_ALIGN Alignment field of memory attributes used by MCTP module.
 *
 * @note   Alignment values defined below must be power of 2
 */
enum  _MCTP_MEM_ATTR_ALIGN
{
    MCTP_MEM_ATTR_ALIGN_NONE   = 0,  /**< No alignment requirements on this memory block */
    MCTP_MEM_ATTR_ALIGN_2BYTE  = 1,  /**< Memory block must be at least 2-byte aligned */
    MCTP_MEM_ATTR_ALIGN_4BYTE  = 2,  /**< Memory block must be at least 4-byte aligned */
    MCTP_MEM_ATTR_ALIGN_8BYTE  = 3,  /**< Memory block must be at least  8-byte aligned */
    MCTP_MEM_ATTR_ALIGN_16BYTE = 4,  /**< Memory block must be at least 16-byte aligned */
    MCTP_MEM_ATTR_ALIGN_COUNT        /**< Indicates end of Enum */
};
typedef MCTP_U8 MCTP_MEM_ATTR_ALIGN; /**< type-definition of MCTP_MEM_ATTR_ALIGN enumeration */

/**
 * @brief MCTP_DBG_FLAGS defines the debug flag for each MCTP applications of the OOB module
 */
typedef union _MCTP_DBG_FLAGS {
    struct {
       MCTP_U16           I2cDbg        :1; /**< OOB debug flag for I2C */
       MCTP_U16           PCIeDbg       :1; /**< OOB debug flag for PCIe */
       MCTP_U16           MctpDbg       :1; /**< OOB debug flag for MCTP */
       MCTP_U16           PldmDbg       :1; /**< OOB debug flag for PLDM */
       MCTP_U16           VdmDbg        :1; /**< OOB debug flag for VDM */
       MCTP_U16           SpdmDbg       :1; /**< OOB debug flag for SPDM */
       MCTP_U16           SmSpdmDbg     :1; /**< OOB debug flag for SM_SPDM */
       MCTP_U16           MctpCtrlDbg   :1; /**< OOB debug flag for MCTP control discovery */
#if F_OOB_LIB_I3C_SUPPORT
       MCTP_U16           I3cDbg        :1; /**< OOB debug flag for I3C */
       MCTP_U16           Reserved      :7; /**< Reserved */
#else
       MCTP_U16           Reserved      :8; /**< Reserved */
#endif
    } Bits;                                 /**< Bits representation of the MCTP_DBG_FLAGS */
    MCTP_U16              Word;             /**< Word information of MCTP_DBG_FLAGS */
} MCTP_DBG_FLAGS;

/**
 * @brief The MCTP_MEM_REQUIRED_ENTRY structure defines the size of a memory
 *        block, in bytes, and the required attributes of the memory block. The
 *        following table defines this structure. */
typedef struct _MCTP_MEM_REQUIRED_ENTRY
{
    /** Union of field attributes and DWord access. */
    union
    {
        struct
        {
            MCTP_U32   Size            :24;  /**< The size of a memory block, in bytes. */
            MCTP_U32   Attributes      : 8;  /**< Specifies the speed and type of memory */
                                             /**< needed using the MCTP_MEM_ATTRIBUTE defines. */
        } bits;
        MCTP_U32 Dword;
    } u;
} MCTP_MEM_REQUIRED_ENTRY, *PTR_MCTP_MEM_REQUIRED_ENTRY;

/**
 * @brief The MCTP_MEMORY enumeration creates a definition for each memory
 *        block that needs to be allocated for MCTP module. These
 *        enumeration values are used as an index into the
 *        MCTP_MEM_REQUIRED.MemRequired and MCTP_INIT_PARAMS.MemBaseAddr
 *        arrays to correlate the entries.
 *
 * @todo  MCTP_MEMORY enumeration is the place holder for each memory
 *        block that needs to be allocated for MCTP module. We shall
 *        keep on adding new entries and modify existing entries as
 *        we move to advance design phase and implementation.
 */
typedef enum _MCTP_MEMORY
{
    MCTP_MEMORY_MSG_ASSEMBLY_CTX,                 /**< Memory required for MCTP message assembly context. */
    MCTP_MEMORY_MSG_DISASSEMBLY_CTX,              /**< Memory required for MCTP message disassembly context. */
    MCTP_MEMORY_MSG_SEND_CTX,                     /**< Memory required for MCTP message Send context.*/
    MCTP_MEMORY_DISASSEMBLY_BUF,                  /**< Memory required for forming MCTP packet while disassembling an MCTP Message.*/
    MCTP_MEMORY_MCTP_APP_INFO,                    /**< Memory required to store MCTP  App Info.*/
    MCTP_MEMORY_EID_TRANSPORT_MEDIUM_MAP,         /**< Memory required to store EID to physcal transport medium information.*/
    MCTP_MEMORY_FOR_MCTP_CONTROL_MSG,             /**< Memory required for mctp type-0 Module.*/
    MCTP_MEMORY_MCTP_I2C_BINDING,                 /**< Memory required for MCTP I2C Binding Layer.*/
    MCTP_MEMORY_MCTP_PCIE_BINDING,                /**< Memory required for MCTP PCIe Binding Layer.*/
#if F_OOB_LIB_I3C_SUPPORT
    MCTP_MEMORY_MCTP_BINDING_RCV_BUF,             /**< Memory required for mctp transport binding to receive messages. */
    MCTP_MEMORY_MCTP_I3C_BINDING,                 /**< Memory required for MCTP I3C Binding Layer.*/
#endif
    MCTP_MEMORY_COUNT,                            /**< Number entries present in this Enumeration.*/
} MCTP_MEMORY;

#if F_OOB_LIB_MCTP_RATE_LIMIT_SUPPORT
/**
 * @brief _MCTP_RATE_LIMIT_FLAGS structure maintains all the flags
 *        required for MCTP Rate Limit Feature.
 */
typedef struct _MCTP_RATE_LIMIT_FLAGS
{
    union
    {
        struct
        {
            MCTP_U8 EnableRateLimit   :1;    /**<Bit0 Enable Rate Limit feature */
                                             /**< 0b: Disable Rate Limit feature */
                                             /**< 1b: Enable Rate Limit feature */
            MCTP_U8 TxRateLimitOpCap  :1;    /**<Bit1 Transmit Rate Limiting Operation Capability */
                                             /**< 0b: Tx Rate limiting on this EID is applied to requested and nonrequested messages together */
                                             /**< 1b: Tx Rate limiting on this EID is applied only to non-requested messages */
            MCTP_U8 Reserved          :6;    /**<Bit2-7 Reserved */
        } Bits;
        MCTP_U8     Byte;                    /**< Byte access for the flags */
    } u;                                     /**< union for the flags */
} MCTP_RATE_LIMIT_FLAGS, *PTR_MCTP_RATE_LIMIT_FLAGS;

/**
 * @brief  MCTP_RATE_LIMIT_INIT_PARAMS structure contains the Rate Limit Configuration Initialization Parameters
 */
typedef struct _MCTP_RATE_LIMIT_INIT_PARAMS
{
    MCTP_U32                RxBufSize;          /**< Rx Buffer Size in Bytes */
    MCTP_U32                MaxRxRateLimit;     /**< Max Rx Rate Limit in baseline transmission unit packets/sec */
    MCTP_U32                MaxTxBurstSize;     /**< Max Tx Burst Size in baseline transmission unit packets/sec */
    MCTP_U32                MinTxBurstSize;     /**< Min Tx Burst Size in baseline transmission unit packets/sec */
    MCTP_U32                MaxTxRateLimit;     /**< Max Tx Rate Limit in baseline transmission unit packets/sec */
    MCTP_U32                MinTxRateLimit;     /**< Min Tx Rate Limit in baseline transmission unit packets/sec */
    MCTP_RATE_LIMIT_FLAGS   RateLimitFlags;     /**< Rate Limit Configuration flags */
    MCTP_U8                 Reserved[3];        /**< Reserved for alignment */
} MCTP_RATE_LIMIT_INIT_PARAMS, *PTR_MCTP_RATE_LIMIT_INIT_PARAMS;
#endif

/**
 * @brief The MCTP_MEM_REQUIRED structure contains an array of elements of
 *        type MCTP_MEM_REQUIRED that specifies the size and attributes
 *        of the memory blocks that the MCTP module needs to allocate.
 *        The MCTP_MEMORY enumeration indexes this array, with the NumEntries
 *        field indicating the number of entries in the array.
 */
typedef struct _MCTP_MEM_REQUIRED
{
    /** Number of entries in the MemoryRequired array. */
    MCTP_U32                     NumEntries;
    /** An array of descriptions of memory blocks that the MCTP module must allocate.
     *  Each entry is of type @ref MCTP_MEM_REQUIRED_ENTRY. */
    MCTP_MEM_REQUIRED_ENTRY MemRequired[MCTP_MEMORY_COUNT];
} MCTP_MEM_REQUIRED, *PTR_MCTP_MEM_REQUIRED;

/**
 * @brief MCTP_PHYS_TRANSPORT_BINDING_INIT_PARAMS structure is used to pass in
 *        parameters specific to a MCTP Physical transport Binding layer.
 */
typedef union _MCTP_PHYS_TRANSPORT_BINDING_INIT_PARAMS
{
    MCTP_I2C_INIT_PARAMS       MctpI2cInitParams;        /**< Init parameters specific to I2C transport Binding layer.*/
    MCTP_PCIE_INIT_PARAMS      MctpPcieInitParams;       /**< Init parameters specific to PCIe VDM  transport Binding layer.*/
#if F_OOB_LIB_I3C_SUPPORT
    MCTP_I3C_FW_INIT_PARAMS    MctpI3cFwInitParams;      /**< Init parameters specific to I3C transport binding layer.*/
#endif
} MCTP_PHYS_TRANSPORT_BINDING_INIT_PARAMS;

/**
 * @brief MCTP_BUS_OWNER_INFO structure is used to pass in
 *        Bus owner information. This will be useful in case
          there exist dynamically assign  EID for the managed device.
 */
typedef struct _MCTP_BUS_OWNER_INFO
{
    MCTP_ADDR MctpAddr;               /**< Unique Mctp address of an MCTP endpoint across multiple MCTP networks.*/
    MCTP_U16  PhyTransportId;         /**< Physical transport layer identifier.*/
    MCTP_U16  Reserved;               /**< Reserved for alignment */
} MCTP_BUS_OWNER_INFO, *PTR_MCTP_BUS_OWNER_INFO;

/**
 * @brief  MCTP_PHYS_TRANSPORT_BINDING_NVRAM_INFO contains the physical transport binding parameters
 *         for each physical medium
 */
typedef struct _MCTP_PHYS_TRANSPORT_BINDING_NVRAM_INFO
{
    MCTP_U8             DynamicEid;          /**< If there is an EID used/assigned dynamically previously*/
    MCTP_U8             Reserved1;           /**< Reserved */
    MCTP_U16            CtrlPhyTransportId;  /**< Physical transport layer identifier of the controller */
    MCTP_BUS_OWNER_INFO MctpBusOwnerInfo;    /**< Bus owner info.*/
    MCTP_U32            Reserved2[1];        /**< Reserved */
} MCTP_PHYS_TRANSPORT_BINDING_NVRAM_INFO;

/**
 * @brief Union containing bitmap of supported binding types
*/
typedef union _MCTP_TRANSPORT_BINDING_SUPPORTED
{
    struct
    {
        MCTP_U8    IsMctpOverSMBUSSupported     : 1;  /**< MCTP over SMBUS is supported */
        MCTP_U8    IsMctpOverPCIeVDMSupported   : 1;  /**< MCTP over PCIe VDM is supported */
        MCTP_U8    IsMctpOverI3CSupported       : 1;  /**< MCTP over I3C is supported */
        MCTP_U8    IsMctpOverUSBSupported       : 1;  /**< MCTP over USB is supported */
        MCTP_U8    IsMctpOverKCSSupported       : 1;  /**< MCTP over KCS is supported */
        MCTP_U8    IsMctpOverSerialSupported    : 1;  /**< MCTP over serial is supported */
        MCTP_U8    IsMctpOverVendDefSupported   : 1;  /**< MCTP over VendorDefined is supported */
        MCTP_U8    Reserved                     : 1;  /**<.Reserved */
    }bits;                                            /**< bit fields information of Binding supported */
    MCTP_U8 Byte;                                     /**< Byte information of Binding supported */
} MCTP_TRANSPORT_BINDING_SUPPORTED;

/**
 * @brief MCTP_ROUTING_MODE enum lists down all supported MCTP Message routing modes.
 */
typedef enum _MCTP_ROUTING_MODE
{
    MCTP_ROUTING_MODE_PHYSICAL_ADDRESS_BASED,   /**< Indicates message routing based on physical addess of the Transport Medium.*/
    MCTP_ROUTING_MODE_BASED,                    /**< Indicates message routing based on MCTP EID.*/
    MCTP_ROUTING_MODE_NUM_ENTRIES,              /**< Number of entries.*/
} MCTP_ROUTING_MODE;

/**
 * @brief MCTP_ENCRYPTED_MSG_SUPPORT enum lists down all possible combinations for encrypted messages over MCTP
 *        for all the Message types
 */
enum _MCTP_ENCRYPTED_MSG_SUPPORT
{
    MCTP_ENCRYPTED_MSG_SUPPORT_MIXED,                   /**< Indicates MCTP module supports mixing of encrypted and non encrypted messages for all message types */
    MCTP_ENCRYPTED_MSG_SUPPORT_ENCRYPTED_MSGS_ONLY,     /**< Indicates MCTP module supports only encrypted messages for all message types */
                                                        /**< If selected then this policy will be applicable only if a valid secured-session exist.*/
                                                        /**< This policy doesn't have any impact Without a valid secured-session */
    MCTP_ENCRYPTED_MSG_SUPPORT_NUM_ENTRIES,             /**< Number of entries.*/
};

/** Definition of MCTP_ENCRYPTED_MSG_SUPPORT */
typedef MCTP_U8 MCTP_ENCRYPTED_MSG_SUPPORT;

/**
 * @brief Eid Info of the managed device
 */
typedef struct _MCTP_EID_INFO
{
    MCTP_ROUTING_MODE MctpMode;    /**< Physical address based or EID based.*/
    MCTP_U8 StaticEidSupported :1; /**<Bit0 If Static EID is supported */
    MCTP_U8 DynamicallyAssign  :1; /**<Bit1 If Dynamically Assigned eid exist.*/
    MCTP_U8 PktRetryEnable     :1; /**<Bit2 MCTP Packet Retry Enable/Disable */
    MCTP_U8 IsRetryFrmFailPkt  :1; /**<Bit3 Indicates packets retry from the 0th packet (or) failed packet index in case of Burst mode */
    MCTP_U8 Reserved4to7       :4; /**<Bit4-7 Reserved.*/
    MCTP_U8 StaticEid;             /**< Static EID.*/
    MCTP_U8 Eid;                   /**< If there is an EID used/assigned dynamically previously*/
} MCTP_EID_INFO, *PTR_MCTP_EID_INFO;

/**
 * @brief MCTP_PHYS_TRANSPORT_BINDING_INFO structure is used to pass in
 *        parameters of a MCTP Physical transport Binding layer.
 *
 * @note  Currently burst mode is only supported for I3C Binding
 */
typedef struct _MCTP_PHYS_TRANSPORT_BINDING_INFO
{
    MCTP_PHYS_TRANSPORT_BINDING_TYPE          MctpPhysTransBindingType;          /**< MCTP Physical Transport Binding Type.*/
    MCTP_U16                                  MctpMTUSize;                       /**< MCTP Max trasmission unit size.*/
    MCTP_EID_INFO                             MctpEidInfo;                       /**< Eid related information.*/
    MCTP_BUS_OWNER_INFO                       MctpBusOwnerInfo;                  /**< Bus owner info.*/
    MCTP_PHYS_TRANSPORT_BINDING_INIT_PARAMS   MctpPhysBindingSpecificInitParams; /**< Init parameters specific to Physical transport binding layer.*/
    MCTP_MEM_ATTR_ALIGN                       SendBufMemAddrAlign;               /**< MCTP send buffer memory address alignment required by platform firmware @ref MCTP_MEM_ATTR_ALIGN */
    MCTP_PKT_TRANSMIT_MODE                    TransmitMode;                      /**< Transmit mode @ref MCTP_PKT_TRANSMIT_MODE */
    MCTP_U16                                  MctpMaxOutbAppMsgSize;             /**< MCTP applications maximum outbound message size. This field is used only in case of burst mode. */
    MCTP_U16                                  MctpMaxInbAppMsgSize;              /**< MCTP applications maximum inbound message size. This field is used only in case of burst mode. */
#if F_OOB_LIB_MCTP_RATE_LIMIT_SUPPORT
    MCTP_RATE_LIMIT_INIT_PARAMS               RateLimitInitParams;               /**< Rate Limit Init Parameters */
#endif
} MCTP_PHYS_TRANSPORT_BINDING_INFO, *PTR_MCTP_PHYS_TRANSPORT_BINDING_INFO;

/**
 * @brief MCTP_APP_TRANSPORT_SUPPORTED structure is used to store transport type supported by an Apptype.
 */
typedef struct _MCTP_APP_TRANSPORT_SUPPORTED
{
    MCTP_U8   MctpAppType;                                      /**< MCTP App type */
    MCTP_TRANSPORT_BINDING_SUPPORTED TransportBindingBitmap;    /**< MCTP Transport Binding bitmap */
}MCTP_APP_TRANSPORT_SUPPORTED, *PTR_MCTP_APP_TRANSPORT_SUPPORTED;

/**
 * @brief MCTP_INIT_PARAMS structure is used to pass in all initialization
 *        parameters to MCTP module. This includes parameters for I2C Binding
 *        and PCIe binding sub-module.
 *
 * @note All initialization parametrs for MCTP modules need to pass in the
 *       mctpiInit() function during SOD.
 *
 * @todo  MCTP_INIT_PARAMS  is the place holder for all initialization
 *        parameters of MCTP module. We shall keep on adding new entries
 *        and modify existing entries as we move to advance design phase
 *        and implementation.
 */
typedef struct _MCTP_INIT_PARAMS
{
    /** Maximum number of supported MCTP Networks.*/
    MCTP_U8 MaxNumSupportedMctpNetworks;
    /** Maximum number of MCTP end-points that can communicate with
     *  MCTP module at any point of time.*/
    MCTP_U8 MaxNumMctpEndpoints;
    /** Number of supported MCTP Types. NumMctpTypesSupported should
     *  not be more than MCTP_MAX_APP.*/
    MCTP_U8 NumMctpTypesSupported;
    /** Number of supported Physical transport binding layer. NumPhyTransportBinding
     *  should not be more than MCTP_MAX_PHYS_TRANSPORT_BINDING.*/
    MCTP_U8 NumPhyTransportBinding;
    /** Globally unique ID (GUID) of the management device.*/
    MCTP_UUID MctpCtrlUUID;
    /** Vendor Id of the managed device*/
    MCTP_U16 VendorId;
    /** Device Id of the managed device*/
    MCTP_U16 DeviceId;
    /** Subsystem Vendor Id of the managed device*/
    MCTP_U16 SsVendorId;
    /** Subsystem Device Id of the managed device*/
    MCTP_U16 SsDeviceId;
    /** MCTP Assembly Message Timeout In seconds */
    MCTP_U16 AssemblyMsgTimeOut;
    /** Support for encrypted and non encrypted message type for all message types */
    MCTP_ENCRYPTED_MSG_SUPPORT EncryptedMsgSupport;
    /** Reserved0 */
    MCTP_U8  Reserved0;
    /** Initialization parameters for each supported MCTP physical transport Binding.*/
    MCTP_PHYS_TRANSPORT_BINDING_INFO MctpPhysTransBindingInfo[MCTP_MAX_PHYS_TRANSPORT_BINDING];
    /** Bitmap of supported Transport types for each App */
    MCTP_APP_TRANSPORT_SUPPORTED MctpAppTransportSupported[MCTP_MAX_APP];
    /** An array of 32-bit addresses for the memory blocks allocated for the MCTP
     *  module, based on the requirements provided in the call to
     *  mctpiMemReqGet(). The array is indexed by the MCTP_MEMORY
     *  enumeration, and it has the MCTP_MEMORY_COUNT number of entries.  All
     *  allocated memory blocks must be zero initialized before calling
     *  MctpiInit().*/
    MCTP_U32 MemBaseAddr[MCTP_MEMORY_COUNT];
} MCTP_INIT_PARAMS, *PTR_MCTP_INIT_PARAMS;

/**
 * @brief      mctpiMemReqGet() is an API for Firmware to get the memory
 *             requirements of MCTP module.
 *
 * @details    This function informs the Firmware about memory requirements of
 *             MCTP module. It uses the initialization parameters passed
 *             in (PtrMctpInitParams) to calculate the total size of each required
 *             memory block and passes it to the Firmware in PtrMctpMemReq
 *             (@ref MCTP_MEM_REQUIRED). If Firmware can not allocate required
 *             memory, then it will call this function again with different initialization
 *             parameters.
 *
 * @note       Firmware should call this function before it calls mctpiInit() at start
 *             of the day (SOD).
 *
 * @param[in]  PtrMctpInitParams is pointer to @ref MCTP_INIT_PARAMS
 *             structure that contains all initialization parameters for MCTP
 *             module.
 * @param[out] PtrMctpMemReq is pointer to @ref MCTP_MEM_REQUIRED structure that
 *             contains an array of elements (of type @ref MCTP_MEM_REQUIRED_ENTRY)
 *             that details the size and attributes of the various memory blocks
 *             that the Firmware needs to allocate. The @ref MCTP_MEMORY enumeration
 *             indexes this array.
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpiMemReqGet(PTR_MCTP_INIT_PARAMS PtrMctpInitParams,
                    PTR_MCTP_MEM_REQUIRED PtrMctpMemReq);

/**
 * @brief     mctpiInit() is an API for Firmware to Initialize the MCTP module
 *            and bring the module to operational state.
 *
 * @details   This function setups all required infrastructure for MCTP module including
 *            MCTP PCIe Binding, MCTP I2C Binding and MCTP Type-0 message handler.
 *
 * @note      Firmware should calls this function to initialize MCTP module
 *            before it starts accepting any MCTP messages.
 *
 * @param[in] PtrMctpInitParams is a pointer to @ref MCTP_INIT_PARAMS structure that
 *            contains all initialization parameters of MCTP module and an array of base
 *            addresses. The array of base addresses are for the memory blocks
 *            requested in the @ref MCTP_MEM_REQUIRED structure. It is indexed by
 *            the same MCTP_MEMORY enumeration.
 *
 * @retval    MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval    MCTP_STATUS_INIT_MODULE_FAILED (@ref MCTP_STATUS)
 * @retval    MCTP_STATUS_PHYS_TRANSPORT_MEDIUM_NOT_SUPPORTED (@ref MCTP_STATUS)
 * @retval    MCTP_STATUS_MODULE_ALREADY_INITIALIZED (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpiInit(PTR_MCTP_INIT_PARAMS PtrMctpInitParams);

/**
 * @brief   mctpiCtrlMsgDiscNotifyInitiate() function is used to to check if "MCTP Discovery Notify"
 *          request can be initiated for a specific Physical transport Medium.
 *
 * @param[in] MctpPhyTransportBindingType is the Physical transport Medium type.
 *
 * @retval    MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval    MCTP_STATUS_INVALID_PARAM (@ref MCTP_STATUS)
 * @retval    MCTP_STATUS_MODULE_NOT_INITIALIZED (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpiCtrlMsgDiscNotifyInitiate(MCTP_PHYS_TRANSPORT_BINDING_TYPE MctpPhyTransportBindingType);

/**
 * @brief     mctpiCtrlMsgVendorIdDeviceIdUpdate() function is called from FW to provide vendor id and device id or sub-vendorId
 *            sub-deviceId
 * @param[in] VendorId is the vendor id of the managed vendor id (VID or SVID)
 * @param[in] DevcieId is the device id of the managed device id (DID or SDID)
 * @param[in] UUID Name space based controller UUID genereated
 * @param[in] SubSystem Flag to indicate if request is for updating VID/DID(FALSE) or SVID/SDID(TRUE)
 */
void mctpiCtrlMsgVendorIdDeviceIdUpdate(MCTP_U16 VendorId, MCTP_U16 DevcieId, MCTP_UUID UUID, MCTP_BOOL8 SubSystem);

/**
 * @brief   mctpPcieiTargetIdUpdate() function is called from FW to provide Pcie target id of the managed device.
 * @param[in] PcieTarget is the Pcie targetId id of the managed device.
 */
void mctpPcieiTargetIdUpdate(MCTP_U16 PcieTarget);

/**
 * @brief     mctpiDebugInfoDump() Function is called from the Firmware to dump debug data of
 *            OOB modules.
 *
 * @note      This function will call debug data dump fucntion of other OOB modules (including MCTP
 *            module) based on SubModuleBitMap.
 *
 * @param[in] FaultId             is the unique identifier of the fault that triggers the assertion.
 * @param[in] PtrFaultSpecificArg contains a pointer to fault specific data which can be
 *                                used for further debugging.
 * @param[in] SubModuleBitMap     is containing details of submodules which needs to dump debug data.
 */
void mctpiDebugInfoDump(MCTP_U32 FaultId, void *PtrFaultSpecificArg, MCTP_U32 SubModuleBitMap);


/**
 * @brief     mctpiMonDebugMenuProcess() Function is called from the Firmware to process the
 *            CLI interfaces of the OOB modules.
 *
 * @note      This function will call debug data dump fucntion of other OOB modules (including MCTP
 *            module) based on sub module for which this debug menu option is defined.Upper 4 bits of
 *            the FaultId will be set as "F" to indicate the modules this call is for the CLI interface
 *
 * @param[in] DebugMenuOpcode     is the opcode for the library to process the CLI interface
 * @param[in] Arg1                Argument 1 for the given CLI opcode.
 * @param[in] Arg2                Argument 2 for the given CLI opcode.
 *
 * @note      As of now this API will use only 2 arguments based on the future requirements this API
 *            needs to be enhanced.
 */
void mctpiMonDebugMenuProcess(MCTP_U32 DebugMenuOpcode , MCTP_U32 Arg1, MCTP_U32 Arg2);

/**
 * @brief     mctpiDbgEnable() Function is called from the Firmware to enable/disable the debug flags of the OOB module
 *
 * @note      This function will call debug enable/disable fucntion of other OOB modules (including MCTP
 *            module) based on sub module for which this debug menu option is defined.
 *
 * @param[in] DbgBitMap Debug bitmap value @ref MCTP_DBG_FLAGS
 *
 */
void mctpiDbgEnable(MCTP_DBG_FLAGS DbgBitMap);

/**
 * @brief     This functions updates the Discovered Flag and Retrycount used to track the discovery notify is initiated by the platform.
 *            It moves the corresponding transport binding to undiscovered state.
 *
 * @note      Platform firmware needs to call mctpiCtrlMsgDiscNotifyFlagUpdate & mctpiCtrlMsgDiscNotifyInitiate API's one after the other
 *            to inititate the discovery notify request from OOB library.
 *
 * @param[in] MctpPhyTransportBindingType is the Physical transport Medium type.
 * @param[in] DiscNotifyInit indicates Discovery Notify has to be sent from MCTP module.
 *            currently this flag is unused.
 *
 */
void mctpiCtrlMsgDiscNotifyFlagUpdate (MCTP_PHYS_TRANSPORT_BINDING_TYPE MctpPhyTransportBindingType, MCTP_BOOL8 DiscNotifyInit);

/**
 * @brief       mctpiCtrlMtuUpdate() function is used to update the MTU size
 *              of a specific MCTP Physical transport medium.
 *
 *  @note       Currently the MTU update is only supported for I3C binding.
 *
 * @param[in]   MctpPhyTransportBindingType is the Physical transport Medium type.
 * @param[in]   IsTxDirection - Flag to denote transmit/receive MTU direction
 * @param[in]   MtuSize Maximum transmission unit size
 *
 * @retval      MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval      MCTP_STATUS_INVALID_PARAM (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpiCtrlMtuUpdate(MCTP_PHYS_TRANSPORT_BINDING_TYPE MctpPhyTransportBindingType, MCTP_BOOL8 IsTxDirection, MCTP_U16 MtuSize);

#pragma pack()

/** @} mctpFwApi*/

#endif //_MCTP_FW_API_H
