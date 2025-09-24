/**
 * @file mctpiDefs.h
 *
 * @brief Interface definitions that are used by all MCTP sub-Modules
 *
 * @details This file contains various definitions used in all MCTP sub-Modules.
 *          These definitions are used to described constants, data structures,
 *          custom types, and enumerations used by the MCTP sub-Modules/Firmware
 *          when processing requests/responses from the other layers.
 *
 * @copyright Copyright 2019-2023 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _MCTP_DEF_H
#define _MCTP_DEF_H


/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */
/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */
/**  Starting value for mctp Module and sub-modules defined statuses*/
#define MCTP_STATUS_START  OOB_STATUS_START + OOB_STATUS_COUNT

/** Number of bit used in fault ID to represent a OOB modules.*/
#define MCTP_FAULT_ID_NUM_BIT_FOR_MODULE       0x04
/** Number of bit used in fault ID to represent a OOB sub-modules.*/
#define MCTP_FAULT_ID_NUM_BIT_FOR_SUB_MODULE   0x04
/** Number of bit used in fault ID to represent the fault identifier within a OOB sub-modules.*/
#define MCTP_FAULT_ID_NUM_BIT_FOR_FAULTID      0x08
/** Definition of Module bit shift within the 16 bits fault ID.*/
#define MCTP_FAULT_ID_MODULE_BITS_SHIFT                (MCTP_FAULT_ID_NUM_BIT_FOR_SUB_MODULE + MCTP_FAULT_ID_NUM_BIT_FOR_FAULTID)


#define MCTP_MON_DEBUG_MENU_OPTION_MASK_IN_FAULT_CODE      (0xF0000000) /**< Mask to identify the debug API is used for debug menu on UART terminal */
#define MCTP_MON_DEBUG_MENU_OPTION_SHIFT_IN_FAULT_CODE     (28)         /**< Defintion of number of bit shifts in fault code for debug menu option */


 /*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */
/** Defines the MCTP Fault ID data type */
typedef MCTP_U32 MCTP_FAULT_ID;
#pragma pack(1)
/**
 * @brief Memory attributes used by MCTP base/app modules - Speed field.
 */
typedef enum  _MCTP_MEM_ATTRIBUTE_SPEED
{
    MCTP_MEM_ATTR_RESERVED_0           = 0x00, /**< Memory Reserved value for the speed field. */
    MCTP_MEM_ATTR_SPEED_FAST           = 0x01, /**< Memory shall be allocated in the fastest memory region. */
    MCTP_MEM_ATTR_SPEED_PREFERRED_FAST = 0x02, /**< Memory should be allocated in the fastest memory region if possible. */
    MCTP_MEM_ATTR_SPEED_DONT_CARE      = 0x03, /**< Memory shall be allocated in the slow memory region. */
    MCTP_MEM_ATTR_SPEED_SLOW           = 0x04, /**< Memory can come from any region. */
    MCTP_MEM_ATTR_SPEED_COUNT          = 0x07, /**< Mask value for mem attributes.*/
} MCTP_MEM_ATTRIBUTE;

/**
 * @brief The MCTP_STATUS enumeration creates a definition
 *        for all possible return status for All MCTP APIs.
 *
 * @todo  MCTP_STATUS enumeration is the place holder for
 *        all possible return status for all MCTP APIs.
 *        We shall keep on adding  status codes as we
 *        move to advance design phase and implementation.
 */

typedef enum _MCTP_STATUS
{
    /** Imported from oobutils*/
    MCTP_STATUS_OK                                     = OOB_STATUS_START + 0x1,   /**< Status ok */
    MCTP_STATUS_RESOURCE_NOT_AVAILABLE                 = OOB_STATUS_START + 0x2,   /**< Don't have enough resouce to sent out this request.*/
    MCTP_STATUS_ERROR                                  = OOB_STATUS_START + 0x3,   /**< An error caused by miscellaneous reason.*/
    MCTP_STATUS_MEM_ALLOC_FAILED                       = OOB_STATUS_START + 0x4,   /**< Memory allocation failed.*/
    MCTP_STATUS_MEM_ATTR_SPEED_FAST_NOT_AVAILABLE      = OOB_STATUS_START + 0x5,   /**< Fasted memory region is not available.*/
    MCTP_STATUS_MEM_ATTR_SPEED_SLOW_NOT_AVAILABLE      = OOB_STATUS_START + 0x6,   /**< Slow memory region is not available.*/
    MCTP_STATUS_MEM_ATTR_NOT_SUPPORTED                 = OOB_STATUS_START + 0x7,   /**< Memory attribute not supported */
    MCTP_STATUS_MEM_ALIGNMENT_NOT_SUPPORTED            = OOB_STATUS_START + 0x8,   /**< Requested memory alignment is not supported.*/
    MCTP_STATUS_TIMER_CREATION_FAILED                  = OOB_STATUS_START + 0x9,   /**< Firmware could't create a timer. Need to be retried later.*/
    MCTP_STATUS_TIMER_TYPE_NOT_SUPPORTED               = OOB_STATUS_START + 0xA,   /**< Firmware doesn't have support for Periodic timer.*/
    MCTP_STATUS_TIMER_TIMEBASE_NOT_SUPPORTED           = OOB_STATUS_START + 0XB,   /**< Firmware doesn't have support for high resoution timer to support requested interval.*/
    MCTP_STATUS_TIMER_ID_NOT_FOUND                     = OOB_STATUS_START + 0xC,   /**< Timer ID doesn't exist.*/
    MCTP_STATUS_TIMER_DEALLOCATED                      = OOB_STATUS_START + 0xD,   /**< Timer is stopped and deallocated successfully.*/

    /** Mctp Module and sub-modules defined statuses*/
    MCTP_STATUS_INIT_MODULE_FAILED                     = MCTP_STATUS_START,        /**< Module Initialization failed.*/
    MCTP_STATUS_MODULE_NOT_INITIALIZED                 = MCTP_STATUS_START + 0x01, /**< Module is not Initialized.*/
    MCTP_STATUS_MSG_TAG_NOT_AVAILABLE                  = MCTP_STATUS_START + 0x02, /**< Mctp msg tag allocation failed.*/
    MCTP_STATUS_MSG_TAG_NOT_IN_USE                     = MCTP_STATUS_START + 0x03, /**< Freeing an Mctp msg tag that is not allocated.*/
    MCTP_STATUS_INVALID_PARAM                          = MCTP_STATUS_START + 0x04, /**< Indicates one or more invalid parameters have been sent..*/
    MCTP_STATUS_INVALID_MSG_ID                         = MCTP_STATUS_START + 0x05, /**< Indicates invalid msg identifier has been sent.*/
    MCTP_STATUS_INVALID_MSG_TYPE                       = MCTP_STATUS_START + 0x06, /**< Indicates MCTP msg type is Invalid.*/
    MCTP_STATUS_APP_ALREADY_REGISTERED                 = MCTP_STATUS_START + 0x07, /**< Indicates MCTP app is already registered.*/
    MCTP_STATUS_BUSY                                   = MCTP_STATUS_START + 0x08, /**< Indicates that the module is busy and can not perform requested task; try later.*/
    MCTP_STATUS_DEV_BUSY                               = MCTP_STATUS_START + 0x09, /**< Resource is busy in servicing */
    MCTP_STATUS_HW_ERROR                               = MCTP_STATUS_START + 0x0A, /**< Hw error encountered */
    MCTP_STATUS_I2C_FAIRNESS_ARB_FAILED                = MCTP_STATUS_START + 0x0B, /**< Fairness Idle Window Detection Failed */
    MCTP_STATUS_I2C_SDA_STUCK_REC_IN_PRG               = MCTP_STATUS_START + 0x0C, /**< Bus SDA Stuck Recovery In Progress */
    MCTP_STATUS_I2C_ARB_FAIL                           = MCTP_STATUS_START + 0x0D, /**< I2C ARB failure.*/
    MCTP_STATUS_I2C_NACK_RETRY_EXHAUSTED               = MCTP_STATUS_START + 0x0E, /**< Number of retry after receiving NACK exhausted */
    MCTP_STATUS_PCIE_TARGET_ID_MISMATCH                = MCTP_STATUS_START + 0x0F, /**< PCIe target doesn't match with device target ID.*/
    MCTP_STATUS_MODULE_ALREADY_INITIALIZED             = MCTP_STATUS_START + 0x10, /**< Module is already initialized*/
    MCTP_STATUS_INVALID_APP_VERSION_COUNT              = MCTP_STATUS_START + 0x11, /**< Incorrect Version count of a MCTP app .app registartion failed*/
    MCTP_STATUS_APP_NOT_REGISTERED                     = MCTP_STATUS_START + 0x12, /**< Receive a Msg from/for an App but the app is not registered with MCTP Core.*/
    MCTP_STATUS_MSG_DEST_INFO_INAVLID                  = MCTP_STATUS_START + 0x13, /**< Receive a Msg destinfo  an App but same address is not found in MCTP module data base */
    MCTP_STATUS_PHYS_TRANSPORT_MEDIUM_NOT_SUPPORTED    = MCTP_STATUS_START + 0x14, /**< Physical transport medium is not supported*/
    MCTP_STATUS_I2C_ADDR_NACK_FAIL                     = MCTP_STATUS_START + 0x15, /**< Number of retry after receiving NACK exhausted */
    MCTP_STATUS_I2C_TMO                                = MCTP_STATUS_START + 0x16, /**< I2C Timeout */
    MCTP_STATUS_TX_FAILURE                             = MCTP_STATUS_START + 0x17, /**< Transfer Failure of MCTP Packet */
    MCTP_STATUS_I2C_DATA_NACK_FAIL                     = MCTP_STATUS_START + 0x18, /**< I2C Data NACK Fail */
    MCTP_STATUS_MCTP_NETWORK_ID_INVALID                = MCTP_STATUS_START + 0x19, /**< MCTP Network ID doesn't exist.! */
    MCTP_STATUS_MCTP_PCIE_VDM_ENABLE_FAILED            = MCTP_STATUS_START + 0x20, /**< PCIE VDM transport could not be enabled. */
    MCTP_STATUS_PHY_MED_NOT_READY                      = MCTP_STATUS_START + 0x21, /**< Physical transport medium is not enabled to ready to do transfer packets */
    MCTP_STATUS_EOM_PKT_RECEIVED                       = MCTP_STATUS_START + 0x22, /**< EOM field is set in the MCTP packet and return status denotes the same */
    MCTP_STATUS_MTU_LEN_MISMATCH                       = MCTP_STATUS_START + 0x23, /**< MTU length mismatch as per transport binding */
    MCTP_STATUS_I3C_PKT_RETRY_EXHAUSTED                = MCTP_STATUS_START + 0x24, /**< Number of retries for the error is exhausted in I3C binding */
    MCTP_STATUS_I3C_TMO                                = MCTP_STATUS_START + 0x25, /**< I3C Timeout */
    MCTP_STATUS_PROTOCOL_ERROR                         = MCTP_STATUS_START + 0x26, /**< Physical transport binding transaction could not be completed due to protocol Error.*/
    MCTP_STATUS_I3C_HW_REC_IN_PRG                      = MCTP_STATUS_START + 0x27, /**< I3C HW Recovery In Progress */
    MCTP_STATUS_NO_MORE_PKT                            = MCTP_STATUS_START + 0x28, /**< Indicates that no more packet will be received in the current schedule. */
    MCTP_STATUS_COUNT,                                                             /**< Number entries present in this Enumeration.*/
} MCTP_STATUS;

/**
 * @brief The MCTP_SEND_STATUS enumeration creates a definition
 *        for all possible status for a mctp packet send over either
 *        PCIe vdm or I2C physical medium.
 *
 * @todo  MCTP_SEND_STATUS enumeration is the place holder for
 *        all possible status for a mctp packet send over either
 *        PCIe vdm or I2C physical medium.
 *        We shall keep on adding status codes as we move to advance
 *        design phase and implementation.
 */
typedef enum _MCTP_SEND_STATUS
{
    MCTP_SEND_STATUS_OK                        = 0x01,   /**< Status ok.*/
    MCTP_SEND_STATUS_DEV_BUSY                  = 0x02,   /**< Resource is busy in servicing */
    MCTP_SEND_STATUS_BUF_NOT_ALIGNED           = 0x03,   /**< Buffer not aligned */
    MCTP_SEND_STATUS_ERROR                     = 0x04,   /**< Generic Error Status */
    MCTP_SEND_STATUS_TX_FAILURE                = 0x05,   /**< Generic Transaction failure Error Code */
    MCTP_SEND_STATUS_I2C_ADDR_NACK_FAIL        = 0x06,   /**< NACK Received from the Master/Slave */
    MCTP_SEND_STATUS_I2C_ARB_RETRY_EXHAUSTED   = 0x07,   /**< ARB Retries exhausted */
    MCTP_SEND_STATUS_I2C_TMO                   = 0x08,   /**< Clock Stretch TMO during Master */
    MCTP_SEND_STATUS_I2C_GOOD_TMO              = 0x09,   /**< ISTWI transaction has taken more time than the given*/
                                                         /**< cumulative time limit/TrackAvgByteBusTmoInUs */
    MCTP_SEND_STATUS_I2C_PEC_FAILED            = 0x0A,   /**< Transmit/Received packed PEC validation failed */
    MCTP_SEND_STATUS_I2C_FAIRNESS_ARB_FAILED   = 0x0B,   /**< Fairness Idle Window Detection Failed */
    MCTP_SEND_STATUS_I2C_SDA_STUCK_LOW         = 0x0C,   /**< SDA Stuck Low */
    MCTP_SEND_STATUS_I2C_SDA_STUCK_REC_IN_PRG  = 0x0D,   /**< Bus SDA Stuck Recovery In Progress */
    MCTP_SEND_STATUS_I2C_NACK_RETRY_EXHAUSTED  = 0x0E,   /**< NACK Received from the Master/Slave */
    MCTP_SEND_STATUS_I2C_ARB_FAIL              = 0x0F,   /**< Arb Fail from the Master */
    MCTP_SEND_STATUS_HW_ERROR                  = 0x10,   /**< HW Error */
    MCTP_SEND_STATUS_I2C_DATA_NACK_FAIL        = 0x11,   /**< I2C Data NACK Fail */
    MCTP_SEND_STATUS_RESOURCE_NOT_AVAILABLE    = 0x12,   /**< Resource not available, Type6 requirement*/
    MCTP_SEND_STATUS_INVALID_PARAM             = 0x13,   /**< Invalid paramter, Type6 requirement */
    MCTP_SEND_STATUS_INVALID_MSG_ID            = 0x14,   /**< Invalid Message ID, Type6 requirement */
    MCTP_SEND_STATUS_MTU_LEN_MISMATCH          = 0x15,   /**< MTU length mismatch as per transport binding */
    MCTP_SEND_STATUS_I3C_PKT_RETRY_EXHAUSTED   = 0x16,   /**< Number of retries for the error is exhausted in I3C binding */
    MCTP_SEND_STATUS_I3C_TMO                   = 0x17,   /**< I3C Timeout */
    MCTP_SEND_STATUS_PHY_MED_NOT_READY         = 0x18,   /**< Physical transport medium is not enabled to ready to do transfer packets */
    MCTP_SEND_STATUS_PROTOCOL_ERROR            = 0x19,   /**< Physical transport binding transaction could not be completed due to protocol Error.*/
    MCTP_SEND_STATUS_BUSY                      = 0x1A,   /**< Indicates that the module is busy and can not perform requested task; try later.*/
    MCTP_SEND_STATUS_I3C_HW_REC_IN_PRG         = 0x1B,   /**< I3C HW Recovery In Progress */
    MCTP_SEND_STATUS_COUNT,                              /**< Number entries present in this Enumeration.*/
} MCTP_SEND_STATUS;

/**
 * @brief  OOB_MON_MCTP_SRC_TGT_ID_ACTION Defines the actions on CLI interface MCTP source target Ids
 */
typedef enum _OOB_MON_MCTP_SRC_TGT_ID_ACTION
{
    OOB_MON_MCTP_SRC_TGT_ID_ACTION_GET             = 0,  /**< Defines the action to get the current values of the CLI interface MCTP source target Id */
    OOB_MON_MCTP_SRC_TGT_ID_ACTION_SET             = 1,  /**< Defines the action to get the current values of the CLI interface MCTP source target Id */
    OOB_MON_MCTP_SRC_TGT_ID_ACTION_MAX,
} OOB_MON_MCTP_SRC_TGT_ID_ACTION;

/**
 * @brief  OOB_MON_DEBUG_MENU_OPCODE Defines the debug menu opcodes from the firmware to library
 *         to process Megamon  CLI commands using the API mctpiMonDebugMenuProcess.
 *         Based on the opcode MCTP layer will call corresponding
 *         modules.
 */
typedef enum _OOB_MON_DEBUG_MENU_OPCODE
{
    OOB_MON_DEBUG_MENU_NONE                               = 0,  /**< Defines the No opcode */
     /**
      * Description of arguments for this opcode:
      *      DebugMenuOpcode                 - BRCM_VDM_FW_CMD_GET_CONTROLLER_ID
      *      Arg1                            - (BindingType @ MCTP_PHYS_TRANSPORT_BINDING_TYPE << 16 | Action @ OOB_MON_MCTP_SRC_TGT_ID_ACTION).
      *      Arg2                            - SourceTargetId value
      * Desc: This opcode will be used to Get/Set  MCTP source target Id values through
      *       CLI interface for a particular binding type to control the incoming packets
      *       to firmware
      */
    OOB_MON_DEBUG_MENU_MCTP_SRC_TARGET_ID                 = 1,  /**< Defines the debug menu opcode to get/set CLI interface MCTP source target ID values */
    /**
      * Description of arguments for this opcode:
      *      DebugMenuOpcode                 - OOB_MON_DEBUG_MENU_MCTP_CTRL_INFO
      *      Arg1                            - 0, No Arg1
      *      Arg2                            - 0, No Arg2
      * Desc:This opcode will be used to display the MCTP information using CLI interface
      */
    OOB_MON_DEBUG_MENU_MCTP_CTRL_INFO                     = 2,  /**< Defines the debug menu opcode to displays the MCTP debug information */
     /**
      * Description of arguments for this opcode:
      *      DebugMenuOpcode                 - OOB_MON_DEBUG_MENU_VDM_INFO
      *      Arg1                            - 0, No Arg1
      *      Arg2                            - 0, No Arg2
      * Desc:This opcode will be used to display the BRCM VDM information using CLI interface
      */
    OOB_MON_DEBUG_MENU_VDM_INFO                           = 3,  /**< Defines the debug menu opcode to displays the BRCM VDM debug information */
    /**
      * Description of arguments for this opcode:
      *      DebugMenuOpcode                 - OOB_MON_DEBUG_MENU_PLDM_INFO
      *      Arg1                            - 0, No Arg1
      *      Arg2                            - 0, No Arg2
      * Desc:This opcode will be used to display the PLDM information using CLI interface
      */
    OOB_MON_DEBUG_MENU_PLDM_INFO                          = 4,  /**< Defines the debug menu opcode to displays the PLDM debug information */
    /**
      * Description of arguments for this opcode:
      *      DebugMenuOpcode                 - OOB_MON_DEBUG_MENU_SPDM_INFO
      *      Arg1                            - 0, No Arg1
      *      Arg2                            - 0, No Arg2
      * Desc:This opcode will be used to display the SPDM information using CLI interface
      */
    OOB_MON_DEBUG_MENU_SPDM_INFO                       = 5,  /**< Defines the debug menu opcode to displays the SPDM information */
    /**
      * Description of arguments for this opcode:
      *      DebugMenuOpcode                 - OOB_MON_DEBUG_MENU_SM_SPDM_INFO
      *      Arg1                            - 0, No Arg1
      *      Arg2                            - 0, No Arg2
      * Desc:This opcode will be used to display the SM SPDM information using CLI interface
      */
    OOB_MON_DEBUG_MENU_SM_SPDM_INFO                       = 6,  /**< Defines the debug menu opcode to displays the SM_SPDM information */
    /**
      * Description of arguments for this opcode:
      *      DebugMenuOpcode                 - OOB_MON_DEBUG_MENU_DBG_ENABLE
      *      Arg1                            - MCTP App msg type (@ref MCTP_MSG_TYPE)
      *      Arg2                            - Argument value @ref MCTP_DEBUG_ARG_OPTION
      * Desc: This opcode will be used to enable the debug logs of the corresponding MCTP Applications/Transport based on the argument values
      */
    OOB_MON_DEBUG_MENU_DBG_ENABLE                         = 7,  /**< Defines the debug menu opcode to enable the Debug logs */
    /**
      * Description of arguments for this opcode:
      *      DebugMenuOpcode                 - OOB_MON_DEBUG_MENU_DBG_DISABLE
      *      Arg1                            - MCTP App msg type (@ref MCTP_MSG_TYPE)
      *      Arg2                            - Argument value @ref MCTP_DEBUG_ARG_OPTION
      * Desc: This opcode will be used to disable the debug logs of the corresponding MCTP Applications/Transport based on the argument values
      */
    OOB_MON_DEBUG_MENU_DBG_DISABLE                        = 8,  /**< Defines the debug menu opcode to disable the Debug logs */
    OOB_MON_DEBUG_MENU_MAX,
} OOB_MON_DEBUG_MENU_OPCODE;

#pragma pack()
#endif //_MCTP_DEF_H
