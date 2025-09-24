/**
 * @file pldmiDefs.h
 *
 * @brief Interface definitions that are used by all Modules
 *
 * @details This file contains various definitions used in all PLDM modules.
 *          These definitions are used to described constants, data structures,
 *          custom types, and enumerations used by the PLDM base/Application/Firmware
 *          when processing requests/responses from the other layers.
 *
 * @copyright Copyright 2019-2024 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _PLDM_DEFS_H
#define _PLDM_DEFS_H

/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */

/**
 * @defgroup pldmModuelInit Interfaces for PLDM Module Initialization.
 * @brief Definitions for Interfaces used for PLDM Module initialization at the
 *        start of the day.
 * @{
 */

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */
#define PLDM_MAX_APP         0x7  /**< Number of PLDM applications that will be supported by  PLDM Base Module.*/

/**  Starting value for mctp Module and sub-modules defined statuses*/
#define PLDM_STATUS_START  MCTP_STATUS_COUNT

/** Definition of Module bit shift within the 16 bits fault ID.*/
#define PLDM_FAULT_ID_SUB_MODULE_BITS_SHIFT           (UTILS_FAULT_ID_NUM_BIT_FOR_FAULTID)
/**
 * @brief This MACRO is used to get the 16 bit fault code with oob assigned module
 *        info included [15:12], [11:8] UTILS sub-module number along with actual fault code [7:0].
 */
#define PLDM_GET_SUBMODULE_FAULTID(submodule,faultId) (OOB_GET_SUBMODULE_FAULTID(submodule, faultId))
/** Get SubModule ID from the fault Id */
#define PLDM_GET_SUBMODULE_ID(faultId)                ((faultId >> PLDM_FAULT_ID_SUB_MODULE_BITS_SHIFT) & 0xF)


/*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */

/** Definition of a Address used to uniquely identify a MCTP endpoint.*/
typedef MCTP_ADDR PLDM_MCTP_ADDR;
/** Definition of pointer data type of a Address used to uniquely identify a MCTP endpoint.*/
typedef PTR_MCTP_ADDR PTR_PLDM_MCTP_ADDR;

/** Definition of a PLDM Message Identifier used by MCTP base module.*/
typedef MCTP_APP_MSG_ID PLDM_MCTP_MSG_ID;
/** Definition of pointer data type of a PLDM Message Identifier used by MCTP base module.*/
typedef PTR_MCTP_APP_MSG_ID PTR_PLDM_MCTP_MSG_ID;

/** Definition of a PLDM Message Identifier used by PLDM base module.*/
typedef PLDM_U8 PLDM_MSGID;
/** Definition of pointer data type of a PLDM Message Identifier used by PLDM base module.*/
typedef PPLDM_U8 PTR_PLDM_MSGID;
/** Definition of a PLDM Message Identifier used by PLDM Application module.*/
typedef PLDM_U8 PLDMAPP_MSGID;
/** Definition of pointer data type of a PLDM Message Identifier used by PLDM Application module.*/
typedef PPLDM_U8 PTR_PLDMAPP_MSGID;

/** Definition of a Address used to uniquely identify a PLDM terminus.*/
typedef PLDM_MCTP_ADDR PLDM_ADDR;
/** Defines the PLDM Fault ID data type */
typedef PLDM_U32 PLDM_FAULT_ID;

#pragma pack(1)
/**
 * @brief Memory attributes used by PLDM base/app modules
 */
typedef enum  _PLDM_MEM_ATTRIBUTE
{
    PLDM_MEM_ATTR_RESERVED_0           = OOB_MEM_ATTR_RESERVED_0,           /**< Memory Reserved value for the speed field. */
    PLDM_MEM_ATTR_SPEED_FAST           = OOB_MEM_ATTR_SPEED_FAST,           /**< Memory shall be allocated in the fastest memory region. */
    PLDM_MEM_ATTR_SPEED_PREFERRED_FAST = OOB_MEM_ATTR_SPEED_PREFERRED_FAST, /**< Memory should be allocated in the fastest memory region if possible. */
    PLDM_MEM_ATTR_SPEED_SLOW           = OOB_MEM_ATTR_SPEED_SLOW,           /**< Memory shall be allocated in the slow memory region. */
    PLDM_MEM_ATTR_SPEED_DONT_CARE      = OOB_MEM_ATTR_SPEED_DONT_CARE,      /**< Memory can come from any region. */
    PLDM_MEM_ATTR_SPEED_COUNT
} PLDM_MEM_ATTRIBUTE;

/**
 * @brief The PLDM_STATUS enumeration creates a definition
 *        for all possible return status for APIs provided
 *        by PLDM base module and PLDM Application modules.
 */
typedef enum _PLDM_STATUS
{
    PLDM_STATUS_OK                                     = (OOB_STATUS_START + 0x01),  /**< Status ok */
    PLDM_STATUS_RESOURCE_NOT_AVAILABLE                 = (OOB_STATUS_START + 0x02),  /**< Don't have enough resource to sent out this request.*/
    PLDM_STATUS_ERROR                                  = (OOB_STATUS_START + 0x03),  /**< An error caused by miscellaneous reason.*/
    PLDM_STATUS_MEM_ALLOC_FAILED                       = (OOB_STATUS_START + 0x04),  /**< Memory allocation failed.*/
    PLDM_STATUS_MEM_ATTR_SPEED_FAST_NOT_AVAILABLE      = (OOB_STATUS_START + 0x05),  /**< Fasted memory region is not available.*/
    PLDM_STATUS_MEM_ATTR_SPEED_SLOW_NOT_AVAILABLE      = (OOB_STATUS_START + 0x06),  /**< Slow memory region is not available.*/
    PLDM_STATUS_MEM_ATTR_NOT_SUPPORTED                 = (OOB_STATUS_START + 0x07),  /**< Attribute not supported */
    PLDM_STATUS_MEM_ALIGNMENT_NOT_SUPPORTED            = (OOB_STATUS_START + 0x08),  /**< Requested memory alignment is not supported.*/
    PLDM_STATUS_TIMER_CREATION_FAILED                  = (OOB_STATUS_START + 0x09),  /**< Firmware couldn't create a timer. Need to be retried later.*/
    PLDM_STATUS_TIMER_TYPE_NOT_SUPPORTED               = (OOB_STATUS_START + 0x0A),  /**< Firmware doesn't have support for Periodic timer.*/
    PLDM_STATUS_TIMER_TIMEBASE_NOT_SUPPORTED           = (OOB_STATUS_START + 0x0B),  /**< Firmware doesn't have support for high resolution timer to support requested interval.*/
    PLDM_STATUS_TIMER_ID_NOT_FOUND                     = (OOB_STATUS_START + 0x0C),  /**< Timer ID doesn't exist.*/
    PLDM_STATUS_TIMER_DEALLOCATED                      = (OOB_STATUS_START + 0x0D),  /**< Timer is stopped and deallocated successfully.*/

    /** PLDM Module and sub-modules defined statuses*/
    PLDM_STATUS_INIT_MODULE_FAILED                     = (MCTP_STATUS_START + 0x00), /**< Module Initialization failed.*/
    PLDM_STATUS_MODULE_NOT_IN_OPERATIONAL_STATE        = (MCTP_STATUS_START + 0x01), /**< Module is not in operational state.*/
    PLDM_STATUS_MSG_TAG_NOT_AVAILABLE                  = (MCTP_STATUS_START + 0x02), /**< PLDM msg tag allocation failed.*/
    PLDM_STATUS_MSG_TAG_NOT_IN_USE                     = (MCTP_STATUS_START + 0x03), /**< Freeing an PLDM msg tag that is not allocated.*/
    PLDM_STATUS_INVALID_PARAM                          = (MCTP_STATUS_START + 0x04), /**< Indicates one or more invalid parameters have been sent..*/
    PLDM_STATUS_INVALID_MSG_ID                         = (MCTP_STATUS_START + 0x05), /**< Indicates invalid msg identifier has been sent.*/
    PLDM_STATUS_INVALID_MSG_TYPE                       = (MCTP_STATUS_START + 0x06), /**< Indicates PLDM msg type is Invalid.*/
    PLDM_STATUS_APP_ALREADY_REGISTERED                 = (MCTP_STATUS_START + 0x07), /**< Indicates PLDM app is already registered.*/
    PLDM_STATUS_BUSY                                   = (MCTP_STATUS_START + 0x08), /**< Indicates that the module is busy and can not perform requested task; try later.*/
    PLDM_STATUS_DEV_BUSY                               = (MCTP_STATUS_START + 0x09), /**< Resource is busy in servicing */
    PLDM_STATUS_HW_ERROR                               = (MCTP_STATUS_START + 0x0A), /**< Hw error encountered */
    PLDM_STATUS_I2C_FAIRNESS_ARB_FAILED                = (MCTP_STATUS_START + 0x0B), /**< Fairness Idle Window Detection Failed */
    PLDM_STATUS_I2C_SDA_STUCK_REC_IN_PRG               = (MCTP_STATUS_START + 0x0C), /**< Bus SDA Stuck Recovery In Progress */
    PLDM_STATUS_I2C_ARB_FAIL                           = (MCTP_STATUS_START + 0x0D), /**< I2C ARB failure*/
    PLDM_STATUS_I2C_NACK_RETRY_EXHAUSTED               = (MCTP_STATUS_START + 0x0E), /**< Number of retry after receiving NACK exhausted */
    PLDM_STATUS_PCIE_TARGET_ID_MISMATCH                = (MCTP_STATUS_START + 0x0F), /**< PCIe target doesn't match with device target ID.*/
    PLDM_STATUS_MODULE_ALREADY_INITIALIZED             = (MCTP_STATUS_START + 0x10), /**< Module is already initialized*/
    PLDM_STATUS_INVALID_APP_VERSION_COUNT              = (MCTP_STATUS_START + 0x11), /**< Incorrect Version count of a PLDM app .app registration failed*/
    PLDM_STATUS_APP_NOT_REGISTERED                     = (MCTP_STATUS_START + 0x12), /**< Receive a Msg from/for an App but the app is not registered with PLDM Core.*/
    PLDM_STATUS_MSG_DEST_INFO_INAVLID                  = (MCTP_STATUS_START + 0x13), /**< Receive a Msg destinfo  an App but same address is not found in PLDM module data base */
    PLDM_STATUS_PHYS_TRANSPORT_MEDIUM_NOT_SUPPORTD     = (MCTP_STATUS_START + 0x14), /**< Physical transport medium i snot supported*/
    PLDM_STATUS_PHYS_PLDM_FAILURE                      = (MCTP_STATUS_START + 0x15), /**< Physical transport medium i snot supported*/
    PLDM_STATUS_I2C_ADDR_NACK_FAIL                     = (MCTP_STATUS_START + 0x16), /**< Number of retry after receiving NACK exhausted */
    PLDM_STATUS_I2C_TMO                                = (MCTP_STATUS_START + 0x17), /**< I2C Timeout */
    PLDM_STATUS_TX_FAILURE                             = (MCTP_STATUS_START + 0x18), /**< Transfer Failure of PLDM Packet */
    PLDM_STATUS_I2C_DATA_NACK_FAIL                     = (MCTP_STATUS_START + 0x19), /**< I2C Data NACK Fail */

    PLDM_STATUS_MSG_FRAME_NOT_AVAIABLE                 = (PLDM_STATUS_START + 0x00), /**< Msg frame is not available.*/
    PLDM_STATUS_MSG_FRAME_ALREADY_FREED                = (PLDM_STATUS_START + 0x01), /**< Msg frame is already freed.*/
    PLDM_STATUS_MULTI_PART_REQ_RECEIVED                = (PLDM_STATUS_START + 0x02), /**< A PLDM request that belongs to a multi-part request is received.*/
    PLDM_STATUS_MULTI_PART_LAST_REQ_RECEIVED           = (PLDM_STATUS_START + 0x03), /**< A PLDM request, that is the last request of a multi-part request, is received.*/
    PLDM_STATUS_MULTI_PART_RESP_RECEIVED               = (PLDM_STATUS_START + 0x04), /**< A PLDM response that belongs to a multi-part Response is received.*/
    PLDM_STATUS_MULTI_PART_LAST_RESP_RECEIVED          = (PLDM_STATUS_START + 0x05), /**< A PLDM response, that is the last response of a multi-part response, is received.*/
    PLDM_STATUS_PLDM_TERMINUS_BUSY                     = (PLDM_STATUS_START + 0x06), /**< Have send a request to the PLDM terminus; can't send more; Come back later.*/
    PLDM_STATUS_PROCESSING                             = (PLDM_STATUS_START + 0x07), /**< Command processing in progress. Wait for completion notification.*/
    PLDM_STATUS_MSG_ABORT_FAILED                       = (PLDM_STATUS_START + 0x08), /**< Message context could not be clean up.*/
    PLDM_STATUS_REQ_MSG_ALLOWED_QUOTA_OVER             = (PLDM_STATUS_START + 0x09), /**< PLDM Application is trying to sent more than one Request message to a PLDM terminus.*/
    PLDM_STATUS_FMTSTRING_INVALID_INDEX                = (PLDM_STATUS_START + 0x0A), /**< Invalid index for pre-formatted string.*/
    PLDM_STATUS_PLDM_ADDR_INVALID                      = (PLDM_STATUS_START + 0x0B), /**< Got a request from App but PLDM_ADDR is not valid.*/
    PLDM_STATUS_PLDM_MSG_FRAME_QUOTA_OVER              = (PLDM_STATUS_START + 0x0C), /**< Application is trying to allocate more number of msg frames than allocated for it..*/
    PLDM_STATUS_TERMINUS_ID_UNASSIGNED                 = (PLDM_STATUS_START + 0x0D), /**< Terminus ID is Unassigned.*/
    PLDM_STATUS_ENDPOINT_ID_UNASSIGNED                 = (PLDM_STATUS_START + 0x0E), /**< Endpoint ID is Unassigned.*/
    PLDM_STATUS_REQ_MSG_RETRY                          = (PLDM_STATUS_START + 0x0F), /**< Request message is retried by the PLDM Terminus  */
    PLDM_STATUS_OK_BINDING_FREE                        = (PLDM_STATUS_START + 0x10), /**< Status is Ok and free the binding information  */
    PLDM_STATUS_REQ_MSG_ABORT_NOT_POSSIBLE             = (PLDM_STATUS_START + 0x11), /**< PLDM application request message abort is not possible. */
    PLDM_STATUS_COUNT
} PLDM_STATUS;

/**
 * @brief The PLDM_SEND_STATUS enumeration creates a definition
 *        for all possible status for a PLDM packet send over either
 *        PCIe vdm or I2C physical medium.
 *
 * @todo  PLDM_SEND_STATUS enumeration is the place holder for
 *        all possible status for a PLDM packet send over either
 *        PCIe vdm or I2C physical medium.
 *        We shall keep on adding status codes as we move to advance
 *        design phase and implementation.
 */
typedef enum _PLDM_SEND_STATUS
{
    PLDM_SEND_STATUS_OK                        = 0x01,   /**< Status ok.*/
    PLDM_SEND_STATUS_DEV_BUSY                  = 0x02,   /**< Resource is busy in servicing */
    PLDM_SEND_STATUS_BUF_NOT_ALIGNED           = 0x03,   /**< Buffer not aligned */
    PLDM_SEND_STATUS_ERROR                     = 0x04,   /**< Generic Error Status */
    PLDM_SEND_STATUS_TX_FAILURE                = 0x05,   /**< Generic Transaction failure Error Code */
    PLDM_SEND_STATUS_I2C_ADDR_NACK_FAIL        = 0x06,   /**< NACK Received from the Master/Slave */
    PLDM_SEND_STATUS_I2C_ARB_RETRY_EXHAUSTED   = 0x07,   /**< ARB Retries exhausted */
    PLDM_SEND_STATUS_I2C_TMO                   = 0x08,   /**< Clock Stretch TMO during Master */
    PLDM_SEND_STATUS_I2C_GOOD_TMO              = 0x09,   /**< ISTWI transaction has taken more time than the given*/
                                                         /**< cumulative time limit/TrackAvgByteBusTmoInUs */
    PLDM_SEND_STATUS_I2C_PEC_FAILED            = 0x0A,   /**< Transmit/Received packed PEC validation failed */
    PLDM_SEND_STATUS_I2C_FAIRNESS_ARB_FAILED   = 0x0B,   /**< Fairness Idle Window Detection Failed */
    PLDM_SEND_STATUS_I2C_SDA_STUCK_LOW         = 0x0C,   /**< SDA Stuck Low */
    PLDM_SEND_STATUS_I2C_SDA_STUCK_REC_IN_PRG  = 0x0D,   /**< Bus SDA Stuck Recovery In Progress */
    PLDM_SEND_STATUS_I2C_NACK_RETRY_EXHAUSTED  = 0x0E,   /**< NACK Received from the Master/Slave */
    PLDM_SEND_STATUS_I2C_ARB_FAIL              = 0x0F,   /**< Arb Fail from the Master */
    PLDM_SEND_STATUS_HW_ERROR                  = 0x10,   /**< HW Error */
    PLDM_SEND_STATUS_I2C_DATA_NACK_FAIL        = 0x11,   /**< I2C Data NACK Fail */
    PLDM_SEND_STATUS_COUNT,                              /**< Number entires present in this Enumeration.*/
} PLDM_SEND_STATUS;

/**
 * @brief Defines the values of the PLDM Type field for different PLDM types
 */
typedef enum _PLDM_MSG_TYPE
{

    PLDM_MSG_TYPE_CTRL_DISC    = 0,     /**< PLDM Messages used to support communication */
                                        /**< control and discovery operations for PLDM. */
    PLDM_MSG_TYPE_SMBIOS       = 1,     /**< PLDM Messages used to support SMBIOS data transfer. */
    PLDM_MSG_TYPE_MONITOR_CTRL = 2,     /**< PLDM Messages used to support platform monitoring and control. */
    PLDM_MSG_TYPE_BIOS_CONFIG  = 3,     /**< PLDM Messages used to support BIOS control and configuration. */
    PLDM_MSG_TYPE_FRU          = 4,     /**< PLDM Messages used to support FRU data transfer. */
    PLDM_MSG_TYPE_FW_UPDATE    = 5,     /**< PLDM Messages used to support Firmware Update. */
    PLDM_MSG_TYPE_RDE          = 6,     /**< PLDM Messages used to support Redfish Device Enablement. */
    PLDM_MSG_TYPE_COUNT,                /**< Number entires present in this Enumeration.*/
} PLDM_MSG_TYPE;

/**
 * @brief PLDM_APP_INFO structure contains PLDM Application
 *        specific information based on which PLDM Base module
 *        will build basic infrastructure.
 */
typedef struct _PLDM_APP_INFO
{
    /** Pldm message type that the PLDM Application implements.*/
    PLDM_MSG_TYPE PldmMsgType;
    /** Maximum Pldm request message size that the PLDM Application can initiates. */
    PLDM_U32      MaxReqMsgSize;
    /** Maximum Pldm response message size that the PLDM Application may need to prepare.*/
    PLDM_U32      MaxRespMsgSize;
} PLDM_APP_INFO, *PTR_PLDM_APP_INFO;

/**
 * @brief PLDM_TRANSPORT_INFO structure contains Unique information of the PLDM terminus that is either
 * the receiver or initiator of the PLDM request message.
 */
typedef struct _PLDM_TRANSPORT_INFO
{
    PLDM_ADDR PldmAddr;               /**< Unique identifier of an MCTP endpoint as defined in @ref PLDM_ADDR.*/
    PLDM_ADDR RcvPldmAddr;            /**< Unique identifier of receiver's MCTP endpoint as defined in @ref PLDM_ADDR.*/
    PLDM_U8   OpaqueData[12];         /**< Free-form field Opaque Data which needs to be intact */
} PLDM_TRANSPORT_INFO, *PTR_PLDM_TRANSPORT_INFO;

#pragma pack()


/** @} pldmModuelInit*/
#endif // _PLDM_DEFS_H
