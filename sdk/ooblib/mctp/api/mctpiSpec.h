/**
 * @file mctpiSpec.h
 *
 * @brief Interface definitions that are defined in Mctp base specification
 *
 * @details This file contains various definitions used Mctp module.
 *          These definitions are used to describe data structures,
 *          enumerations that are defined in Mctp Base Specification
 *          version DSP0236_1.3.0.
 *
 * @copyright Copyright 2019-2024 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _MCTP_SPEC_H
#define _MCTP_SPEC_H

/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */
/**
 * @defgroup mctpSpec Definitions as per Mctp base specification
 * @brief These definitions are used in MCTP Modules.These definitions are
 *        used to describe data structures,enumerations that are defined in Mctp
 *        Base Specification version DSP0236_1.3.0.
 * @{
 **/

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

#define MCTP_MAX_APP                        0x08  /**< Number of MCTP applications that will be supported by  MCTP Module.*/
#define MCTP_MAX_PHYS_TRANSPORT_BINDING     0x06  /**< Number of MCTP Physical Transport Bindings.*/
#define MCTP_MAX_APP_VERSIONS               0x06  /**< Max number  of version that a mCTP application can report.*/
#define MCTP_MAX_REQ_MSG_PER_MCTP_ENDPOINT  0x08  /**< Max number of request message per MCTP endpoint.*/
#define MCTP_MAX_RESP_MSG_PER_MCTP_ENDPOINT 0x08  /**< Max number of Response message per MCTP endpoint.*/
#define MCTP_BASELINE_TRANSMISSION_UNIT_SIZE  (0x40) /**< MCTP Baseline transmission unit size */

#define MCTP_HEADER_VERSION                 0x01 /**< Definition of MCTP header format.*/
#define MCTP_PKT_SEQ_NUM_MODULO             0x04 /**< Definition of MCTP packet sequence number modulo.*/

/** Number of maximum possible MCTP msgtags. As per DSP0236_1.3.0.pdf MCTP
 * msgtag is a 3 bit filed; so maximum possible MCTP msgtags could be 8(0-7)*/
#define MCTP_MAX_NUM_MSG_TAG 0x8
#define MCTP_EID_INVALID                    0xFF  /**< MCTP invalid source EID.*/

#define MCTP_NULL_EID           (0x00)  /**< MCTP Null eid.*/
#define MCTP_BROADCAST_EID      (0xFF)  /**< MCTP broadcast EID.*/


/** For the request's Operation field. */
#define MCTP_SET_EID_OPERATION_SET_EID                  (0x00)  /**< Set EID operation.*/
#define MCTP_SET_EID_OPERATION_FORCE_EID                (0x01)  /**< Force this EID despite previous assignment */
#define MCTP_SET_EID_OPERATION_RESET_EID                (0x02)  /**< Reset the EID--only applies to static EIDs */
#define MCTP_SET_EID_OPERATION_SET_DISC_FLAG            (0x03)  /**< Set Discovered flag to "discovered", EID field is ignored */

/** For the response's EIDAssignStatus field. */
#define MCTP_SET_EID_EIDASSIGNSTATUS_ACCEPTED           (0x00)  /**< EID was accepted */
#define MCTP_SET_EID_EIDASSIGNSTATUS_REJECTED           (0x01)  /**< EID was rejected */

/** For the response's EIDAllocStatus field. */
#define MCTP_SET_EID_EIDALLOCSTATUS_NO_POOL             (0x00)  /**< No pool is used */
#define MCTP_SET_EID_EIDALLOCSTATUS_REQUIRES_POOL       (0x01)  /**< A pool is used and not allocated */
#define MCTP_SET_EID_EIDALLOCSTATUS_ALREADY_HAVE_POOL   (0x02)  /**< A pool is used and allocated */

/** For the response's EIDPoolSize field. */
#define MCTP_SET_EID_EIDPOOLSIZE_NO_DYNAMIC_EID_POOL    (0x00)  /**< No dynamic EID pool */

/** For the response's EIDType field. */
#define MCTP_GET_EID_EIDTYPE_DYNAMIC_ONLY               (0x00)  /**< Endpoint uses a dynamic EID only */
#define MCTP_GET_EID_EIDTYPE_STATIC_EID_SUPPORTED       (0x01)  /**< Static EID supported */

/** Note, the next two EIDTypes, if supported, replace MCTP_GET_EID_EID_TYPE_STATIS_EID_SUPPORTED. */
#define MCTP_GET_EID_EIDTYPE_STATIC_MATCHING            (0x02)  /**< Static EID supported and matches current EID */
#define MCTP_GET_EID_EIDTYPE_STATIC_NOT_MATCHING        (0x03)  /**< Static EID supported and does not matche current EID */


/** For the response's EIDType field. */
#define MCTP_GET_EID_ENDPOINTTYPE_SIMPLE_ENDPOINT       (0x00)  /**< Simple MCTP endpoint */
#define MCTP_GET_EID_ENDPOINTTYPE_BUS_OWNER_BRIDGE      (0x01)  /**< MCTP bus owner/bridge */

#define MCTP_PCI_VENDORID_BYTE_SIZE                     (0x02)  /**< Size of PCI Vendor ID in bytes.*/
#define MCTP_IANA_NUMBER_BYTE_SIZE                      (0x04)  /**< Size of IANA Vendor ID in bytes.*/

/** For the response's VendorIdSetSel field. */
#define MCTP_GET_VDM_SUP_VENDORID_SET_SEL_NO_MORE_SETS  (0xFF)  /**< No more supported VDM sets */

/** For the response's VendorIDFormat field */
#define MCTP_GET_VDM_SUP_VENDORID_FORMAT_PCI            (0x00)  /**< VendorID is in PCI SIG format */
#define MCTP_GET_VDM_SUP_VENDORID_FORMAT_IANA           (0x01)  /**< VendorID is in IANA Enterprise format */

/** Instance Id Timeout values per interface */
#define MCTP_INSTANCE_ID_TIMER_SMBUS                         (6000)  /**< In millisecs. DSP0237 - MT4 */
#define MCTP_INSTANCE_ID_TIMER_PCIE_VDM                      (6000)  /**< In millisecs. DSP0238 - MT4 */
#define MCTP_INSTANCE_ID_TIMER_I3C                           (6000)  /**< In millisecs. DSP0233 - MT4 */
#define MCTP_INSTANCE_ID_TIMER_OTHERS                        (6000)  /**< In millisecs, for other interfacesc*/

/*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */

#pragma pack(1)

/**
 * @brief MCTP_MSG_TYPE defines the values for the Message Type field for different message
 *        types transported through MCTP.
 */
typedef enum _MCTP_MSG_TYPE
{
    MCTP_MSG_TYPE_CONTROL                   = 0x00,  /**< Messages used to support initialization and configuration of MCTP */
                                                     /**< communication within an MCTP network.*/
    MCTP_MSG_TYPE_PLDM                      = 0x01,  /**< Messages used to convey PLDM traffic over MCTP.*/
    MCTP_MSG_TYPE_NC_SI_OVER_MCTP           = 0x02,  /**< Messages used to convey NC-SI Control traffic over MCTP. */
    MCTP_MSG_TYPE_ETHERNET_OVER_MCTP        = 0x03,  /**< Messages used to convey Ethernet traffic over MCTP.*/
    MCTP_MSG_TYPE_NVME_MI_OVER_MCTP         = 0x04,  /**< Messages used to convey NVM Express (NVMe) Management Messages over MCTP*/
    MCTP_MSG_TYPE_SPDM_OVER_MCTP            = 0x05,  /**< Messages used to convey SPDM traffic over MCTP.*/
    MCTP_MSG_TYPE_SM_SPDM_OVER_MCTP         = 0x06,  /**< Messages used to convey Secure Messages using SPDM over MCTP.*/
    MCTP_MSG_TYPE_SPDM_CXL_FM_API_OVER_MCTP = 0x07,  /**< Messages used to convey CXL Fabric Manager API over MCTP.*/
    MCTP_MSG_TYPE_VENDOR_DEFINED_PCI        = 0x7E,  /**< Message type used to support VDMs where the vendor is identified*/
                                                     /**< using a PCI-based vendor ID.*/
    MCTP_MSG_TYPE_VENDOR_DEFINED_IANA       = 0x7F,  /**< Message type used to support VDMs where the vendor is identified*/
                                                     /**< using an IANA-based vendor ID.*/
    MCTP_MSG_TYPE_RESERVED                  = 0xFF   /**< Reserved message type */
} MCTP_MSG_TYPE;

/**
 * @brief MCTP_PHYS_TRANSPORT_BINDING_TYPE Enumerations defines MCTP Physical
 *        Transport Binding Identifiers as per MCTP Base specification.
 */
typedef enum _MCTP_PHYS_TRANSPORT_BINDING_TYPE
{
    MCTP_PHYS_TRANSPORT_BINDING_RESERVED                    = 0x00, /**< Reserved*/
    MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_SMBUS             = 0x01, /**< MCTP over SMBus (DSP0237) */
    MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_PCIE_VDM          = 0x02, /**< MCTP over PCIe VDM (DSP0238)*/
    MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_USB               = 0x03, /**< Reserved for MCTP over USB*/
    MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_KCS               = 0x04, /**< MCTP over KCS (DSP0254)*/
    MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_SERIAL            = 0x05, /**< MCTP over Serial (DSP0253)*/
    MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_I3C               = 0x06, /**< MCTP over I3C (DSP0233)*/
    MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_VENDOR_DEFINED    = 0xFF, /**< Vendor Defined.*/
} MCTP_PHYS_TRANSPORT_BINDING_TYPE;

/**
 * @brief MCTP_CTRL_CMD Enumerations defines MCTP Control Commands
 *        as per MCTP Base specification.
 *
 */
typedef enum _MCTP_CTRL_CMD
{
    MCTP_CTRL_CMD_RESERVED                      = 0x00,  /**< Reserved MCTP Cmd Code */
    MCTP_CTRL_CMD_SET_ENDPOINT_ID               = 0x01,  /**< Assigns an EID to an endpoint based on physical address */
    MCTP_CTRL_CMD_GET_ENDPOINT_ID               = 0x02,  /**< Returns the EID currently assigned to endpoint */
    MCTP_CTRL_CMD_GET_ENDPOINT_UUID             = 0x03,  /**< Unsupported-Returns UUID of the device */
    MCTP_CTRL_CMD_GET_MCTP_VERSION_SUPPORT      = 0x04,  /**< Returns a list of supported versions of MCTP protocols */
    MCTP_CTRL_CMD_GET_MSG_TYPE_SUPPORT          = 0x05,  /**< Returns a list of MCTP MsgTypes supported */
    MCTP_CTRL_CMD_GET_VDM_SUPPORT               = 0x06,  /**< Returns the VendorID of the supported VDM format */
    MCTP_CTRL_CMD_RESOLVE_ENDPOINT_ID           = 0x07,  /**< Returns the physical address of a given EID */
    MCTP_CTRL_CMD_ALLOCATE_ENDPOINT_IDS         = 0x08,  /**< Bus owner allocates a pool of EIDs to an MCTP bridge */
    MCTP_CTRL_CMD_ROUTING_INFO_UPDATE           = 0x09,  /**< Bus owner extends or updates routine information from an MCTP bridge */
    MCTP_CTRL_CMD_GET_ROUTING_TABLE_ENTRIES     = 0x0A,  /**< Obtain the routine table entries from an MCTP bridge */
    MCTP_CTRL_CMD_PREPARE_FOR_ENDPOINT_DISC     = 0x0B,  /**< Direct endpoints to be undiscovered and respond to Endpoint Discovery cmd */
    MCTP_CTRL_CMD_ENDPOINT_DISC                 = 0x0C,  /**< Directs endpoints to transmit Discovery Notify if not already discovered */
    MCTP_CTRL_CMD_DISCOVERY_NOTIFY              = 0x0D,  /**< Endpoint sends this to notify an MCTP bus owner that it is available */
    MCTP_CTRL_CMD_GET_NETWORK_ID                = 0x0E,  /**< Used to get MCTP network ID */
    MCTP_CTRL_CMD_QUERY_HOP                     = 0x0F,  /**< Used to discover MCTP bridges are used to a given endpoint */
    MCTP_CTRL_CMD_RESOLVE_UUID                  = 0x10,  /**< Used by an endpoint to resolve another endpoint by providing a UUID.*/
    MCTP_CTRL_CMD_QUERY_RATE_LIMIT              = 0x11,  /**< Used to discover the data rate limit settings of the given target */
                                                         /**< for incoming messages.*/
    MCTP_CTRL_CMD_REQ_TX_RATE_LIMIT             = 0x12,  /**< Used to request the allowed transmit data rate limit for the given */
                                                         /**< endpoint for outgoing messages.*/
    MCTP_CTRL_CMD_UPDATE_RATE_LIMIT             = 0x13,  /**< Used to update the receiving side on change to the transmit data */
                                                         /**< rate which was not requested by the receiver*/
    MCTP_CTRL_CMD_UERY_SUPPORED_INTERFACES      = 0x14,  /**< Used to discover the existing device MCTP interfaces.*/
    MCTP_CTRL_CMD_COUNT,                                 /**< Number of entries.*/
} MCTP_CTRL_CMD;

/**
 * @brief MCTP_CTRL_CMD_CMPLT_CODE Enumerations defines MCTP Control Commands
 *        completion codes as per MCTP Base specification.
 */
typedef enum _MCTP_CTRL_CMD_CMPLT_CODE
{
    MCTP_CTRL_CMD_CMPLT_CODE_SUCCESS                = 0x00,  /**< Request was accepted and completed normally*/
    MCTP_CTRL_CMD_CMPLT_CODE_ERR                    = 0x01,  /**< A generic failure occurred */
    MCTP_CTRL_CMD_CMPLT_CODE_ERR_INVALID_DATA       = 0x02,  /**< Payload contains invalid data or illegal param value */
    MCTP_CTRL_CMD_CMPLT_CODE_ERR_INVALID_LENGTH     = 0x03,  /**< Message length was invalid */
    MCTP_CTRL_CMD_CMPLT_CODE_ERR_NOT_READY          = 0x04,  /**< Receiver in transient state and is not ready */
    MCTP_CTRL_CMD_CMPLT_CODE_UNSUPPORTED_CMD        = 0x05,  /**< Value in CmdCode field is unsupported */
    MCTP_CTRL_CMD_CMPLT_CODE_CMD_SPECIFIC_START     = 0x80,  /**< Start of command specific range. */
    MCTP_CTRL_CMD_CMPLT_CODE_CMD_SPECIFIC_END       = 0xFF,  /**< End of command specific range - 0x80-0xFF is the range. */
} MCTP_CTRL_CMD_CMPLT_CODE;


/**
 * @brief MCTP_VER32 defines VER32 for MCTP message type - A thirty-two-bit encoding of a version number
 */
typedef struct _MCTP_VER32
{
    MCTP_U8  Alpha;     /**< Alpha component.*/
    MCTP_U8  Update;    /**< Update component.*/
    MCTP_U8  Minor;     /**< Minor version.*/
    MCTP_U8  Major;     /**< Major Verison.*/
} MCTP_VER32, *PTR_MCTP_VER32;

/**
 * @brief   MCTP_UUID defines UUID format describes in Mctp base protocol.
 * TODO: check the format in pldm
 */
typedef struct _MCTP_UUID
{
    /** Union of field TimeFormate and 16 byte value. */
    union
    {
        struct
        {
            MCTP_U16 TimeLow                 : 4;   /**< MCTP Time Low in Time Format*/
            MCTP_U16 TimeMid                 : 2;   /**< MCTP Time Mid in Time Format*/
            MCTP_U16 TimeHighAndVersion      : 2;   /**< MCTP Time High and version in Time Format*/
            MCTP_U16 ClockSeqHighAndReserved : 1;   /**< MCTP clock seq high and reserved in Time Format*/
            MCTP_U16 ClockSeqLow             : 1;   /**< MCTP clock seq low in Time Format*/
            MCTP_U16 Node                    : 6;   /**< MCTP node in Time Format*/
        } UUIDTimeFormat;
        MCTP_U8 UUIDValue[16];                      /**< MCTP UUID value as complete 16 byte value*/
        MCTP_U32 Dword[4];                          /**< MCTP UUID values in Dwords */
    } u;
} MCTP_UUID, *PTR_MCTP_UUID;

/**
 * @brief MCTP_BASE_HDR defines MCTP base packet header
 */
typedef struct _MCTP_BASE_HDR
{
    union
    {
        struct
        {
            MCTP_U32  HdrVersion         : 4; /**< 0x1 - Current supported MCTP version */
            MCTP_U32  Reserved           : 4; /**< Reserved by MCTP spec */
            MCTP_U32  DstEID             : 8; /**< Destination Endpoint ID per MCTP base spec */
            MCTP_U32  SrcEID             : 8; /**< Source Endpoint ID per MCTP base spec */
            MCTP_U32  MsgTag             : 3; /**< MCTP msg tag  */
            MCTP_U32  TagOwner           : 1; /**< 1-Source sets the msgTag */
            MCTP_U32  SeqNumber          : 2; /**< Packet sequence number  */
            MCTP_U32  EndOfMsg           : 1; /**< End of message flag */
            MCTP_U32  StartOfMsg         : 1; /**< Start of message flag */
        } Bits;
        MCTP_U32 MctpHdr;                     /**< 4 bytes Mctp header*/
    } u;                                      /**< Base Union.*/
} MCTP_BASE_HDR, *PTR_MCTP_BASE_HDR;

/**
 * @brief The MCTP_APP_MSG_HDR structure defines header of generic MCTP APP message header over MCTP.
 */
typedef struct _MCTP_APP_MSG_HDR
{
    /** Union of MCTP App message header.*/
    union
    {
        struct
        {
            MCTP_U8  MsgType             : 7;    /**< This field identifies the MCTP message types*/
            MCTP_U8  IntegrityCheck      : 1;    /**< Integrity check field */
        } Bits;
        MCTP_U8 Bytes[1];                        /**< Bytes access of PLDM MCTP hdr*/
    } u;
} MCTP_APP_MSG_HDR, *PTR_MCTP_APP_MSG_HDR;


/**
 * @brief MCTP_CTRL_MSG_HDR Defines MCTP Control Message header
 *
 */
typedef struct _MCTP_CTRL_MSG_HDR
{
    /** Union of Ctrl get header */
    union
    {
        struct
        {
            MCTP_U8  MsgType             : 7;  /**< 0x00 - Message Type is MCTP Control Message */
            MCTP_U8  IntegrityCheck      : 1;  /**< IC is present at end of packet. Technically should be 0 for control messages. */
            MCTP_U8  InstanceID          : 5;  /**< InstanceID is used to differentate between multiple */
                                               /**< control messages sent to the same endpoint and retries. */
            MCTP_U8  Reserved            : 1;  /**< Reserved */
            MCTP_U8  Datagram            : 1;  /**< Datagram bit--Unacknowledge message,i.e. no corresponding response. */
            MCTP_U8  Request             : 1;  /**< Request bit indicates this is a MCTP Control Request. */
            MCTP_U8  CmdCode;                  /**< Command Code of the command to run */
        } Bits;
        MCTP_U8 Bytes[3];
    } u;
} MCTP_CTRL_MSG_HDR, *PTR_MCTP_CTRL_MSG_HDR;


/**
 * @brief MCTP_CTRL_MSG_SET_EID defines MCTP Set Endpoint ID Control Command Message
 *
 * @note: The EID higher up in the message is likely to use NULL as the Dst EID,
 *       especially if the EID has not been assigned in a dynamic environment.
 */
typedef struct _MCTP_CTRL_MSG_SET_EID
{
    /**  Union of Ctrl set eid msg fields*/
    union
    {
        struct
        {
            MCTP_U8  Operation               : 2;  /**< EID operation to perform */
            MCTP_U8  Reserved2to7            : 6;  /**< Reserved */
            MCTP_U8  EID;                          /**< EID to assign */
        } Req;
        struct
        {
            MCTP_U8  CompletionCode;               /*< Completion Code-General status of request */
            MCTP_U8  EIDAllocStatus          : 2;  /**< Whether the endpoint needs an EID pool and has a pool */
            MCTP_U8  Reserved2to3            : 2;  /**< Reserved */
            MCTP_U8  EIDAssignStatus         : 2;  /**< Whether EID assignment was accepted or not */
            MCTP_U8  Reserved6to7            : 2;  /**< Reserved */
            MCTP_U8  EIDSetting;                   /**< EID value that is currently set */
            MCTP_U8  EIDPoolSize;                  /**< EID Pool Size is only used by bridges. */
        } Resp;
        MCTP_U8  Byte[1];
    } u;
} MCTP_CTRL_MSG_SET_EID, *PTR_MCTP_MSG_CTRL_SET_EID;

/**
 * @brief MCTP_CTRL_MSG_GET_EID defines MCTP Get Endpoint ID Control Command Message
 */
typedef struct _MCTP_CTRL_MSG_GET_EID
{
    /**  Union of Ctrl message get eid fields.*/
    union
    {
        struct
        {
            MCTP_U8  CompletionCode;               /**< Completion Code-General status of request */
            MCTP_U8  EID;                          /**< Assigned EID--0 if not assigned */
            MCTP_U8  EIDType                 : 2;  /**< EID Type-Dynamic, static, assignable */
            MCTP_U8  Reserved2to3            : 2;  /**< Reserved */
            MCTP_U8  EndpointType            : 2;  /**< Endpoint Type-simple endpoint, bus owner/bridge */
            MCTP_U8  Reserved6to7            : 2;  /**< Reserved */
            MCTP_U8  MediumSpecificInfo;           /**< Medium specific information */
        } Resp;
        MCTP_U8  Byte[1];
    } u;
} MCTP_CTRL_MSG_GET_EID, *PTR_MCTP_CTRL_MSG_GET_EID;

/**
 * @brief MCTP Get Message Type Support Control Command Message
 */
typedef struct _MCTP_CTRL_MSG_GET_MSGTYPE_SUP
{
    /** Union of Ctrl Msg Get msgtype fields.*/
    union
    {
        struct
        {
            MCTP_U8  CompletionCode;     /* Completion Code-General status of request */
            MCTP_U8  MctpMsgTypeCount;   /* MCTP MsgType count-one based */
            MCTP_U8  MsgTypeList[1];     /* List of the MCTP MsgTypes supported */
        } Resp;
        MCTP_U8  Byte[1];
    } u;
} MCTP_CTRL_MSG_GET_MSGTYPE_SUP, *PTR_MCTP_CTRL_MSG_GET_MSGTYPE_SUP;


/**
 * @brief The data for the VendorID/Number for the specified format type.
 */
typedef struct _MCTP_CTRL_MSG_VENDORID_DATA
{
    /** Union of Ctrl message vendorId data fields*/
    union
    {
        struct
        {
            MCTP_U8  VendorID[MCTP_PCI_VENDORID_BYTE_SIZE];  /* PCI SIG's VendorID format. */
            MCTP_U8  VendorSpecificInfo[2];                  /* Field used by the vendor specified by VendorID */
        } PCI;
        struct
        {
            MCTP_U8  VendorID[MCTP_IANA_NUMBER_BYTE_SIZE];   /* IANA Enterprise number format. */
            MCTP_U8  VendorSpecificInfo[2];                  /* Field used by the vendor specified by the IANA # */
        } IANA;
    } u;
} MCTP_CTRL_MSG_VENDORID_DATA, *PTR_MCTP_CTRL_MSG_VENDORID_DATA;

/**
 * @brief MCTP Get VDM Support Control Command Message
 *
 * In this command, an endpoint advertises the VDM capabilities. Endpoint organizes the various
 * supported VDMs into a set, which is located at a specific index (i.e. Set Selector).
 */
typedef struct _MCTP_CTRL_MSG_GET_VDM_SUP
{
    /** Union of Ctrl message get eid VDM support fields*/
    union
    {
        struct
        {
            MCTP_U8  VendorIDSetSel;     /* VendorID Set Selector.  Starts at 0x00. */
        } Req;
        struct
        {
            MCTP_U8  CompletionCode;     /* Completion Code-General status of request */
            MCTP_U8  VendorIDSetSel;     /* VendorID Set Selector. Incremented if there are more sets */
            MCTP_U8  VendorIDFormat;
            MCTP_CTRL_MSG_VENDORID_DATA VendorIDData;    /* The data with the VendorID based on VendorIDSetSel */
        } Resp;
        MCTP_U8  Byte[1];
    } u;
} MCTP_CTRL_MSG_GET_VDM_SUP, *PTR_MCTP_CTRL_MSG_GET_VDM_SUP;

/**
 * @brief MCTP_CTRL_MSG_GET_UUID defines MCTP Get UUID Control Message
 */
typedef struct _MCTP_CTRL_MSG_GET_UUID
{
    /** Union of Ctrl Msg Get UUID fields.*/
    union
    {
        struct
        {
            MCTP_U8   CompletionCode;     /* Completion Code-General status of request */
            MCTP_UUID EndpointUUID;  /**<* Universally unique identifier of the managed device.*/
        } Resp;
        MCTP_U8  Byte[1];
    } u;
} MCTP_CTRL_MSG_GET_UUID, *PTR_MCTP_CTRL_MSG_GET_UUID;

/**
 * @brief MCTP_CTRL_MSG_GET_MCTP_VER_SUP defines MCTP Version Support Control Message
 */
typedef struct _MCTP_CTRL_MSG_GET_MCTP_VER_SUP
{
    /** Union of Ctrl Msg Get MCTP version fields.*/
    union    {
        struct
        {
            MCTP_U8  MsgType;                  /**< The MsgType number to get the version information. */
        } Req;
        struct
        {
            MCTP_U8         CompletionCode;     /**< Completion Code-General status of request */
            MCTP_U8         VerNumCount;        /**< Number of version entries */
            MCTP_VER32 VerEntry[1];        /**< List of version numbers supported. */
        } Resp;
        MCTP_U8  Byte[1];
    } u;
} MCTP_CTRL_MSG_GET_MCTP_VER_SUP, *PTR_MCTP_CTRL_MSG_GET_MCTP_VER_SUP;

#if F_OOB_LIB_MCTP_RATE_LIMIT_SUPPORT
/**
 * @brief MCTP_CTRL_MSG_QUERY_RATE_LIMIT defines MCTP Query Rate Limit Control Command Message
 */
typedef struct _MCTP_CTRL_MSG_QUERY_RATE_LIMIT
{
    /** Union of Ctrl Msg Query Rate Limit fields.*/
    union    {
        struct
        {
            MCTP_U8         CompletionCode;             /**< Completion Code-General status of request */
            MCTP_U32        RxBufSize;                  /**< Rx Buffer size in bytes */
            MCTP_U32        MaxRxRateLimit;             /**< Max Rx Data Rate Limit, in baseline transmission unit packets/sec */
            MCTP_U32        MaxTxSupRateLimit;          /**< Max Tx supported Rate Limit, in baseline transmission unit packets/sec */
            MCTP_U32        MinTxSupRateLimit;          /**< Min Tx supported Rate Limit, in baseline transmission unit packets/sec */
            MCTP_U8         MaxTxSupBurstSize[3];       /**< Max Tx supported Burst Size */
            MCTP_U8         MaxTxPresentBurstSize[3];   /**< Max Tx Present Burst Size allowed to be sent from this EID at one time */
            MCTP_U32        MaxTxPresentRateLimit;      /**< Max Tx Present Data Rate Limit, in baseline transmission unit packets/sec */
            MCTP_U8         TxRateLimitSup  :1;         /**< Rate limiting Support on EID */
                                                        /**< 0b: Disable Rate Limit feature */
                                                        /**< 1b: Enable Rate Limit feature */
            MCTP_U8         TxRateLimitOpCap:1;         /**< Tx Rate limiting operation capability */
                                                        /**< 0b: Tx Rate limiting on this EID is applied to requested and nonrequested messages together */
                                                        /**< 1b: Tx Rate limiting on this EID is applied only to non-requested messages */
            MCTP_U8         Reserved        :6;         /**< Reserved */
        } Resp;
        MCTP_U8  Byte[1];
    } u;
} MCTP_CTRL_MSG_QUERY_RATE_LIMIT, *PTR_MCTP_CTRL_MSG_QUERY_RATE_LIMIT;

/**
 * @brief MCTP_CTRL_MSG_REQ_TX_RATE_LIMIT defines MCTP Request Tx Rate Limit Control Command Message
 */
typedef struct _MCTP_CTRL_MSG_REQ_TX_RATE_LIMIT
{
    /** Union of Ctrl Msg Request Tx Rate Limit fields.*/
    union    {
        struct
        {
            MCTP_U8        MaxTxBurstSize[3];      /**< EID transmit maximal burst size in MCTP packets. */
                                                   /**< This value defines the maximum number of back-to-back consecutive packets that are */
                                                   /**< allowed to be sent from this endpoint, which the receiving EID supports. */
                                                   /**< The term back-to-back means the packets are transmitted with the minimum delay between them */
            MCTP_U32       MaxTxRateLimit;         /**< EID Maximal Transmit data rate limit, in baseline transmission unit packets/sec */
        } Req;
        struct
        {
            MCTP_U8         CompletionCode;        /**< Completion Code-General status of request */
            MCTP_U32        MaxTxBurstSize;        /**< EID transmit burst size in MCTP packets. This value defines the presently */
                                                   /**< used maximum total burst size allowed to be sent from this endpoint at one time. */
            MCTP_U32        MaxTxRateLimit;        /**< EID transmit data rate limit, as presently used, in baseline transmission unit packets/sec. */
        } Resp;
        MCTP_U8  Byte[1];
    } u;
} MCTP_CTRL_MSG_REQ_TX_RATE_LIMIT, *PTR_MCTP_CTRL_MSG_REQ_TX_RATE_LIMIT;

/**
 * @brief MCTP_CTRL_MSG_UPDATE_RATE_LIMIT defines MCTP Update Rate Limit Control Command Message
 */
typedef struct _MCTP_CTRL_MSG_UPDATE_RATE_LIMIT
{
    /** Union of Ctrl Msg Request Tx Rate Limit fields.*/
    union    {
        struct
        {
            MCTP_U8        MaxTxBurstSize[3];      /**< EID transmit burst size in MCTP packets. This value defines the presently */
                                                   /**< used maximum total burst size allowed to be sent from this endpoint at one time. */
            MCTP_U32       TxDataRateLimit;        /**< EID transmit data rate limit, as presently used, in baseline transmission unit */
        } Req;
        struct
        {
            MCTP_U8         CompletionCode;        /**< Completion Code-General status of request */
        } Resp;
        MCTP_U8  Byte[1];
    } u;
} MCTP_CTRL_MSG_UPDATE_RATE_LIMIT, *PTR_MCTP_CTRL_MSG_UPDATE_RATE_LIMIT;
#endif /* end of F_OOB_LIB_MCTP_RATE_LIMIT_SUPPORT */

/**
 * @brief MCTP_CTRL_MSG_GENERIC defines A generic MCTP Control Command response header
 */
typedef struct _MCTP_CTRL_MSG_GENERIC
{
    /** Union of generic msg fields*/
    union
    {
        struct
        {
            MCTP_U8  CompletionCode;  /**< Completion Code-General status of request */
        } Resp;
        MCTP_U8  Byte[1];
    } u;
} MCTP_CTRL_MSG_GENERIC, *PTR_MCTP_CTRL_MSG_GENERIC;

#pragma pack()

/** @} mctpSpec*/

#endif //_MCTP_SPEC_H
