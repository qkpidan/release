/**
 * @file    pldmFwUpdtiSpec.h
 *
 * @brief   PLDM Firmware Update spec header file
 *
 * @details Functions and Structure Definition for PLDM firmware update spec
 *          This file follows spec version DSP0267_1.1.0
 *
 * @copyright (c) 2019-2022 Broadcom. All Rights Reserved. Broadcom
 *            Confidential. The term "Broadcom" refers to Broadcom Inc. and/or
 *            its subsidiaries.
 */
#ifndef _PLDM_FW_UPDT_SPEC_H
#define _PLDM_FW_UPDT_SPEC_H



/*******************************************************************************
 * Global macros associated with this module                                   *
 *******************************************************************************
 */
#define PLDM_FW_UPDT_MAX_PKG_VER_LEN                       0xFF    /**< Defines the Maximum package/component version length*/
#define PLDM_COMP_BUILD_TIME_LEN_IN_ASCII                  0x8     /**< Defines length of component image build time in ASCII format.*/
#define PLDM_FW_UPDT_PCI_VENDOR_ID_DESC_DATA_LEN           (2)     /**< PLDM FW UPDT PCI Vendor ID Descriptor data length*/
#define PLDM_FW_UPDT_PCI_DEVICE_ID_DESC_DATA_LEN           (2)     /**< PLDM FW UPDT PCI Device ID Descriptor data length*/
#define PLDM_FW_UPDT_PCI_SUB_SYS_DEVICE_ID_DESC_DATA_LEN   (2)     /**< PLDM FW UPDT PCI Sub system device ID Descriptor data length*/
#define PLDM_FW_UPDT_PCI_SUB_SYS_VENDOR_ID_DESC_DATA_LEN   (2)     /**< PLDM FW UPDT PCI Sub system Vendor ID Descriptor data length*/
#define PLDM_FW_UPDT_PCI_REV_ID_DESC_DATA_LEN              (1)     /**< PLDM FW UPDT PCI Revision ID Descriptor data length */
#define PLDM_FW_UPDT_VDDI_DESC_DATA_STR_MAX_LEN            (0xFF)  /**< PLDM FW UPDT Vendor defined Descriptor data string title length */
#define PLDM_FW_UPDT_MAX_DEV_ID_REC_DESC_COUNT             (17)    /**< PLDM FW UPDT Maximum number of descriptors */

#define PLDM_FW_UPDT_VERSION_MAJOR_ONE          0xF1    /**< PLDM FW UPDT Major version number Refer DMTF spec DSP0267_1.1.0 */
#define PLDM_FW_UPDT_VERSION_MINOR_ZERO         0xF0    /**< PLDM FW UPDT Minor version number Refer DMTF spec DSP0267_1.1.0*/
#define PLDM_FW_UPDT_VERSION_MINOR_ONE          0xF1    /**< PLDM FW UPDT Minor version number Refer DMTF spec DSP0267_1.1.0*/
#define PLDM_FW_UPDT_VERSION_UPDATE_ONE         0xF1    /**< PLDM FW UPDT Update version number Refer DMTF spec DSP0267_1.1.0*/
#define PLDM_FW_UPDT_VERSION_UPDATE_ZERO        0xF0    /**< PLDM FW UPDT Update version number Refer DMTF spec DSP0267_1.1.0*/
#define PLDM_FW_UPDT_VERSION_ALPHA_ZERO         0x00    /**< PLDM FW UPDT Alpha version number Refer DMTF spec DSP0267_1.1.0*/

#define PLDM_FW_UPDT_PROG_PERCENT_NOT_SUPP      0x65    /**< PLDM FW UPDT Progress Percent Not Supported */


/*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */

/*
 * @brief   PLDM Firmware update specific completion code
 *
 * @details @ref PLDM_FWUPDT_COMPLETION_CODE enum that defines PLDM Firmware
 *          update spcific completion code Refer DMTF spec DSP0267_1.1.0.
 */
enum _PLDM_FWUPDT_COMPLETION_CODE
{
    PLDM_FWUPDT_NOT_IN_UPDATE_MODE          = 0x80, /**< PLDM FW UPDT Process not in update mode*/
    PLDM_FWUPDT_ALREADY_IN_UPDATE_MODE      = 0x81, /**< PLDM FW UPDT Process already in update mode*/
    PLDM_FWUPDT_DATA_OUT_OF_RANGE           = 0x82, /**< PLDM FW UPDT Data is out of range*/
    PLDM_FWUPDT_INVALID_TRANSFER_LENGTH     = 0x83, /**< PLDM FW UPDT Invalid transfer length received*/
    PLDM_FWUPDT_INVALID_STATE_FOR_COMMAND   = 0x84, /**< PLDM FW UPDT State is invalid for the command received*/
    PLDM_FWUPDT_INCOMPLETE_UPDATE           = 0x85, /**< PLDM FW UPDT Incomplete update*/
    PLDM_FWUPDT_BUSY_IN_BACKGROUND          = 0x86, /**< PLDM FW UPDT FD is busy in the back ground*/
    PLDM_FWUPDT_CANCEL_PENDING              = 0x87, /**< PLDM FW UPDT Cancel is pending*/
    PLDM_FWUPDT_COMMAND_NOT_EXPECTED        = 0x88, /**< PLDM FW UPDT Command not expected at this stage*/
    PLDM_FWUPDT_RETRY_REQUEST_FW_DATA       = 0x89, /**< PLDM FW UPDT FD to retry Request firmware data command*/
    PLDM_FWUPDT_UNABLE_TO_INITIATE_UPDATE   = 0x8A, /**< PLDM FW UPDT Unable to initiate firmware update*/
    PLDM_FWUPDT_ACTIVATION_NOT_REQUIRED     = 0x8B, /**< PLDM FW UPDT Activation command not required*/
    PLDM_FWUPDT_SELFCONTED_ACTIV_NOT_PERM   = 0x8C, /**< PLDM FW UPDT Self contained activation is not permitted*/
    PLDM_FWUPDT_NO_DEVICE_METADATA          = 0x8D, /**< PLDM FW UPDT There is no device meta data*/
    PLDM_FWUPDT_RETRY_REQUEST_UPDATE        = 0x8E, /**< PLDM FW UPDT Retry request update*/
    PLDM_FWUPDT_NO_PACKAGE_DATA             = 0x8F, /**< PLDM FW UPDT There is no package data*/
    PLDM_FWUPDT_INVALID_DATA_XFER_HANDLE    = 0x90, /**< PLDM FW UPDT Invalid data transfer handle*/
    PLDM_FWUPDT_INVALID_TRANSFER_OPER_FLAG  = 0x91  /**< PLDM FW UPDT Invalid transfer opertional flag*/
};
typedef PLDM_U8 PLDM_FWUPDT_COMPLETION_CODE;


/*
 * @brief   PLDM Firmware update reason for being in Idle
 *
 * @details @ref PLDM_FW_UPDT_REASON_CODE enum that defines reason for PLDM Firmware
 *          update state being in Idle Refer DMTF spec DSP0267_1.1.0.
 */
enum _PLDM_FW_UPDT_REASON_CODE
{
    PLDM_FURC_INIT                      = 0x0,    /**< PLDM FW UPDT Initialization of firmware device has occurred*/
    PLDM_FURC_ACTIVATE_FW               = 0x1,    /**< PLDM FW UPDT ActivateFirmware command was received*/
    PLDM_FURC_CANCEL_UPDATE             = 0x2,    /**< PLDM FW UPDT CancelUpdate command was received*/
    PLDM_FURC_TO_LEARN_COMPONENT        = 0x3,    /**< PLDM FW UPDT Timeout occurred when in LEARN COMPONENT state*/
    PLDM_FURC_TO_READY_XFER             = 0x4,    /**< PLDM FW UPDT Timeout occurred when in READY XFER state*/
    PLDM_FURC_TO_DOWNLOAD               = 0x5,    /**< PLDM FW UPDT Timeout occurred when in DOWNLOAD state*/
    PLDM_FURC_TO_VERIFY                 = 0x6,    /**< PLDM FW UPDT Timeout occurred when in VERIFY state*/
    PLDM_FURC_TO_APPLY                  = 0x7,    /**< PLDM FW UPDT Timeout occurred when in APPLY state*/
    PLDM_FURC_CRC_VAL_FAILED            = 0xC8,   /**< PLDM FW UPDT Image CRC Validation Failed */
    PLDM_FURC_SIG_VAL_FAILED            = 0xC9,   /**< PLDM FW UPDT Image Signature Validation Failed */
    PLDM_FURC_IMG_SEC_VER_VAL_FAIL      = 0xCA,   /**< PLDM FW UPDT Image security version validation fails */
    PLDM_FURC_PKG_MANIFEST_VAL_FAILED   = 0xCB,   /**< PLDM FW UPDT Package Manifest Validation Failed */
    PLDM_FURC_PINNED_CACHE_WJ_PRESENT   = 0xCC,   /**< PLDM FW UPDT Pinned Cache/WJ Present, Update failed */
    PLDM_FURC_SELF_ACT_NOT_SUPP         = 0xCD,   /**< PLDM FW UPDT Self Activation not supported */
    PLDM_FURC_PINNED_CACHE_WJ_GENERATED = 0xCE,   /**< PLDM FW UPDT Pinned Cache/WJ generated during activation, update failed */
    PLDM_FURC_DOWNGRADE_NOT_ALLOWED     = 0xCF,   /**< PLDM FW UPDT Downgrade not allowed and not compatible */
    PLDM_FURC_IMG_SIG_IN_COMPATIBLE     = 0xD0,   /**< PLDM FW UPDT Image signature in compatible */
    PLDM_FURC_OCE_IN_PROGRESS           = 0xD1,   /**< PLDM FW UPDT Online capacity expansion is in progress*/
    PLDM_FURC_LD_ERASE_IN_PROGRESS      = 0xD2,   /**< PLDM FW UPDT LD Erase is in progress*/
};
typedef PLDM_U8 PLDM_FW_UPDT_REASON_CODE;

/*
 * @brief   PLDM Firmware update additional state
 *
 * @details @ref PLDM_FW_UPDT_AUX_STATE enum that defines additional state for
 *          PLDM Firmware update Refer DMTF spec DSP0267_1.1.0.
 */
enum _PLDM_FW_UPDT_AUX_STATE
{
    PLDM_FUAS_OP_IN_PROGRES    = 0x0,   /**< PLDM FW UPDT Operation in progress.*/
    PLDM_FUAS_OP_SUCCESS       = 0x1,   /**< PLDM FW UPDT Operation successful*/
    PLDM_FUAS_OP_FAILED        = 0x2,   /**< PLDM FW UPDT Operation failed – FD shall provide Error Code in AuxStateStatus field.*/
    PLDM_FUAS_OP_NORMAL        = 0x3    /**< PLDM FW UPDT Value used when FD is in IDLE, Learn Components, or Ready Xfer state*/
};
typedef PLDM_U8 PLDM_FW_UPDT_AUX_STATE;

/*
 * @brief   PLDM Firmware update additional state status
 *
 * @details @ref PLDM_FW_UPDT_AUX_STATE_STATUS enum that defines additional state status
 *          for PLDM Firmware update Refer DMTF spec DSP0267_1.1.0.
 */
enum _PLDM_FW_UPDT_AUX_STATE_STATUS
{
    PLDM_FUASS_PROGRESS_SUCCESS   = 0x0,   /**< PLDM FW UPDT AuxState is In Progress or Success*/
    PLDM_FUASS_TIMEOUT_OCCURED    = 0x9,   /**< PLDM FW UPDT Timeout occurred while performing action*/
    PLDM_FUASS_GENERIC_ERROR      = 0xA    /**< PLDM FW UPDT Generic Error has occurred*/
};
typedef PLDM_U8 PLDM_FW_UPDT_AUX_STATE_STATUS;

/*
 * @brief   PLDM Firmware Update record descriptor types - Refer DMTF spec DSP0267_1.1.0
 *
 * @details @ref PLDM_RECORD_DESC_TYPE enum that defines record descriptor types
 *
 */
enum _PLDM_RECORD_DESC_TYPE {
    PLDM_PCI_VENDOR_ID                     = 0x0000,   /**< PLDM FW UPDT Vendor ID of FD*/
    PLDM_PCI_DEVICE_ID                     = 0x0100,   /**< PLDM FW UPDT Device ID of FD*/
    PLDM_PCI_SUBSYSTEM_VENDOR_ID           = 0x0101,   /**< PLDM FW UPDT Subsystem vendor ID of FD*/
    PLDM_PCI_SUBSYSTEM_DEVICE_ID           = 0x0102,   /**< PLDM FW UPDT Subsystem device ID of FD*/
    PLDM_PCI_REVISION_ID                   = 0x0103,   /**< PLDM FW UPDT Revision ID */
    PLDM_PCI_VENDOR_DEFINED_DEVICE_ID      = 0xFFFF,   /**< PLDM FW UPDT Vendor defined device ID */
};
typedef PLDM_U16 PLDM_RECORD_DESC_TYPE;

/*
 * @brief   PLDM Firmware Update Inventory Command Codes - Refer DMTF spec DSP0267_1.1.0
 *
 * @details @ref PLDM_FWUPDT_INVENTORY_CMDS enum that defines inventory command
 *          for PLDM Firmware update.
 */
enum _PLDM_FWUPDT_INVENTORY_CMDS
{
    PLDM_FWUPDT_QUERY_DEVICE_IDENTIFIERS    = 0x1,  /**< PLDM FW UPDT Query device identifiers command*/
    PLDM_FWUPDT_GET_FIRMWARE_PARAMETERS     = 0x2   /**< PLDM FW UPDT Get firmware parameters command*/
};
typedef PLDM_U8 PLDM_FWUPDT_INVENTORY_CMDS;

/*
 * @brief   PLDM Firmware Update Command Codes - Refer DMTF spec DSP0267_1.1.0
 *
 * @details @ref PLDM_FWUPDT_CMDS enum that defines command for PLDM Firmware
 *          update.
 */
enum _PLDM_FWUPDT_CMDS
{
    PLDM_FWUPDT_REQUEST_UPDATE          = 0x10, /**< PLDM FW UPDT Request Update command*/
    PLDM_FWUPDT_GET_PACKAGE_DATA        = 0x11, /**< PLDM FW UPDT Get Package data command*/
    PLDM_FWUPDT_GET_DEVICE_META_DATA    = 0x12, /**< PLDM FW UPDT Get device meta data command*/
    PLDM_FWUPDT_PASS_COMPONENT_TABLE    = 0x13, /**< PLDM FW UPDT Pass component command*/
    PLDM_FWUPDT_UPDATE_COMPONENT        = 0x14, /**< PLDM FW UPDT Update component command*/
    PLDM_FWUPDT_REQUEST_FIRMWARE_DATA   = 0x15, /**< PLDM FW UPDT Request firmware data command*/
    PLDM_FWUPDT_TRANSFER_COMPLETE       = 0x16, /**< PLDM FW UPDT Transfer complete command*/
    PLDM_FWUPDT_VERIFY_COMPLETE         = 0x17, /**< PLDM FW UPDT Verify complete command*/
    PLDM_FWUPDT_APPLY_COMPLETE          = 0x18, /**< PLDM FW UPDT Apply complete command*/
    PLDM_FWUPDT_GET_META_DATA           = 0x19, /**< PLDM FW UPDT Get Meta data command*/
    PLDM_FWUPDT_ACTIVATE_FIRMWARE       = 0x1A, /**< PLDM FW UPDT Activate Firmware command*/
    PLDM_FWUPDT_GET_STATUS              = 0x1B, /**< PLDM FW UPDT Get Status command*/
    PLDM_FWUPDT_CANCEL_UPDATE_COMPONENT = 0x1C, /**< PLDM FW UPDT Cancel Update component command*/
    PLDM_FWUPDT_CANCEL_UPDATE           = 0x1D  /**< PLDM FW UPDT Cancel Update command*/
};
typedef PLDM_U8 PLDM_FWUPDT_CMDS;

/*
 * @brief   PLDM Firmware Update states - Refer DMTF spec DSP0267_1.1.0
 *
 * @details @ref PLDM_FW_UPDT_STATE enum that defines state of PLDM Firmware
 *          update .
 */
enum _PLDM_FW_UPDT_STATE
{
    PLDM_FW_UPDT_IDLE               = 0x0,   /**< PLDM FW UPDT Idle state*/
    PLDM_FW_UPDT_LEARN_COMPONENTS   = 0x1,   /**< PLDM FW UPDT Learn Components state*/
    PLDM_FW_UPDT_READY_XFER         = 0x2,   /**< PLDM FW UPDT Ready Xfer state*/
    PLDM_FW_UPDT_DOWNLOAD           = 0x3,   /**< PLDM FW UPDT Download state*/
    PLDM_FW_UPDT_VERIFY             = 0x4,   /**< PLDM FW UPDT Verify state*/
    PLDM_FW_UPDT_APPLY              = 0x5,   /**< PLDM FW UPDT Apply state*/
    PLDM_FW_UPDT_ACTIVATE           = 0x6    /**< PLDM FW UPDT Activate state*/
};
typedef PLDM_U8 PLDM_FW_UPDT_STATE;

/*
 * @brief   PLDM Firmware Update transfer flags - Refer DMTF spec DSP0267_1.1.0
 *
 * @details @ref PLDM_TRANSFER_FLAG enum that defines transfer flags for multi part transfer
 */
enum _PLDM_TRANSFER_FLAG
{
    PLDM_TF_START         = 0x01,   /**< PLDM FW UPDT Transfer flag start*/
    PLDM_TF_MIDDLE        = 0x02,   /**< PLDM FW UPDT Transfer flag middle*/
    PLDM_TF_END           = 0x04,   /**< PLDM FW UPDT Transfer flag end*/
    PLDM_TF_START_AND_END = 0x05    /**< PLDM FW UPDT Transfer flag start and end*/
};
typedef PLDM_U8 PLDM_TRANSFER_FLAG;

/*
 * @brief   PLDM Firmware Update string type value - Refer DMTF spec DSP0267_1.1.0
 *
 * @details @ref PLDM_STR_TYPE_VAL enum that defines PLDM Firmware Update
 *          string type value
 */
enum _PLDM_STR_TYPE_VAL
{
    PLDM_STRING_TYPE_UNKNOWN  = 0x0,    /**< PLDM FW UPDT String type unknown*/
    PLDM_STRING_TYPE_ASCII    = 0x1,    /**< PLDM FW UPDT String type ASCII*/
    PLDM_STRING_TYPE_UTF_8    = 0x2,    /**< PLDM FW UPDT String type UTF 8*/
    PLDM_STRING_TYPE_UTF_16   = 0x3,    /**< PLDM FW UPDT String type UTF 16*/
    PLDM_STRING_TYPE_UTF_16LE = 0x4,    /**< PLDM FW UPDT String type UTF 16LE*/
    PLDM_STRING_TYPE_UTF_16BE = 0x5     /**< PLDM FW UPDT String type UTF 16BE*/
};
typedef PLDM_U8 PLDM_STR_TYPE_VAL;

/*
 * @brief   PLDM Firmware Update Downgrade mode restrictions - Refer DMTF spec DSP0267_1.1.0
 *
 */
enum _PLDM_FW_UPDT_DOWNGRADE_MODE_RES
{
    PLDM_FW_UPDT_DOWNGRADE_MODE_NO_RES          = 0x0,  /**< PLDM FW UPDT FD do not have downgrade mode restrictions */
    PLDM_FW_UPDT_DOWNGRADE_MODE_RES_SUPPORTED   = 0x1   /**< PLDM FW UPDT FD Supportes the downgrade mode restrictions */
};
typedef PLDM_U8 PLDM_FW_UPDT_DOWNGRADE_MODE_RES;

/*
 * @brief   PLDM Firmware Update component response - Refer DMTF spec DSP0267_1.1.0
 *
 * @details @ref PLDM_FW_UPDT_COMPONENT_RESP enum that defines PLDM Firmware Update
 *          component response
 */
enum _PLDM_FW_UPDT_COMPONENT_RESP
{
    PLDM_COMP_RESP_CAN_BE_UPDATED   = 0x0,  /**< PLDM FW UPDT Component response is "can be updated"*/
    PLDM_COMP_RESP_MAY_BE_UPDATED   = 0x1   /**< PLDM FW UPDT Component response is "may be updated"*/
};
typedef PLDM_U8 PLDM_FW_UPDT_COMPONENT_RESP;

/*
 * @brief   PLDM Firmware Update component response code- Refer DMTF spec DSP0267_1.1.0
 *
 * @details @ref PLDM_FW_UPDT_COMP_RESPONSE_CODE enum that defines PLDM Firmware Update
 *          component response code
 */
enum _PLDM_FW_UPDT_COMP_RESPONSE_CODE
{
    PLDM_COMP_CAN_BE_UPDATED                            = 0x0,  /**< Component can be updated.*/
    PLDM_COMP_STAMP_IDENTICAL_USE_FORCE                 = 0x1,  /**< Component comparison stamp is identical to the firmware component comparison stamp in */
                                                                /**< the FD. Force update option flag (if supported by FD) will need to be set in the UpdateComponent request. */
    PLDM_COMP_STAMP_LOWER_USE_FORCE                     = 0x2,  /**< Component comparison stamp is lower than the firmware component comparison stamp in */
                                                                /**< the FD. Force update option flag (if supported by FD) will need to be set to in the UpdateComponent request. */
    PLDM_INVALID_COMP_COMPARE_STAMP                     = 0x3,  /**< Invalid component comparison stamp. */
    PLDM_COMP_CONFLICT_WITH_OTHER_COMP_IN_PASS_COMP_TBL = 0x4,  /**< Component has conflict with another component provided in a separate PassComponentTable command. */
    PLDM_PREREQUISITE_NOT_MET                           = 0x5,  /**< Pre-requisites for this component have not been met. */
    PLDM_COMP_NOT_SUPPORTED                             = 0x6,  /**< Component is not supported on FD. */
    PLDM_SECURITY_RESTRICT_DOWNGRADE                    = 0x7,  /**< Security restrictions prevent component from being downgraded. */
    PLDM_INCOMPLETE_COMP_IMAGE_RCVD                     = 0x8,  /**< Incomplete component image set was received. The FD will reject each UpdateComponent command with response code of 0x08. */
    PLDM_COMP_VER_IDENTICAL_TO_EXISTING_VER_USE_FORCE   = 0xA,  /**< Component version string is identical to the firmware component version string in the FD. */
                                                                /**< Force update option flag (if supported by FD) will need to be set in the UpdateComponent request. */
                                                                /**< This response code can be used only when component comparison stamp is not supported by the FD. */
    PLDM_COMP_VER_LOWER_THAN_EXISTING_VER_USE_FORCE     = 0xB   /**< Component version string is lower to the firmware component version string in the FD, but */
                                                                /**< force update flag is not set. Force update option flag (if supported by FD) will need to be set to */
                                                                /**< update component. Reason code can be used only when component comparison stamp is not supported by the FD. */
};
typedef PLDM_U8 PLDM_FW_UPDT_COMP_RESPONSE_CODE;

/*
 * @brief   PLDM Firmware Update component compatibility response code- Refer
 *          DMTF spec DSP0267_1.1.0
 *
 * @details @ref PLDM_FW_UPDT_COMP_COMPAT_RSP_CODE enum that defines PLDM Firmware Update
 *          component response code
 */
enum _PLDM_FW_UPDT_COMP_COMPAT_RSP_CODE
{
    PLDM_COMP_COMPAT_CAN_BE_UPDATED                     = 0x0,  /**< No response code – used when component can be updated. */
    PLDM_COMP_COMPAT_STAMP_IDENTICAL_NO_FORCE           = 0x1,  /**< Component comparison stamp is identical to the firmware component comparison stamp in */
                                                                /**< the FD, but force update flag is not set. Force update option flag (if supported by FD) will need to be */
                                                                /**< set to update component. Can also be used if FD does not support force flag. */
    PLDM_COMP_COMPAT_STAMP_LOWER_NO_FORCE               = 0x2,  /**< Component comparison stamp is lower than the firmware component comparison stamp in */
                                                                /**< the FD, but force update flag is not set. Force update option flag (if supported by FD) will need to be */
                                                                /**< set to update component. Can also be used if FD does not support force flag. */
    PLDM_INVALID_COMP_STAMP_VERSION                     = 0x3,  /**< Invalid component comparison stamp or version. */
    PLDM_COMP_CONFLICT_WITH_OTHER_COMP                  = 0x4,  /**< Component has conflict with another component provided in a separate PassComponentTable command. */
    PLDM_COMP_COMPAT_PREREQUISITE_NOT_MET               = 0x5,  /**< Pre-requisites for this component have not been met. */
    PLDM_COMP_COMPAT_NOT_SUPPORTED                      = 0x6,  /**< Component is not supported on FD. */
    PLDM_COMP_COMPAT_SECURITY_RESTRICT_DOWNGRADE        = 0x7,  /**< Security restrictions prevent component from being downgraded. Can be used when force */
                                                                /**< update flag is set, but the firmware component cannot be downgraded. */
    PLDM_INCOMPLETE_COMP_IMAGE_IN_PASS_COMP_TABLE       = 0x8,  /**< Component cannot be updated as an Incomplete Component Image Set was received from the PassComponentTable commands. */
    PLDM_COMP_INFO_NO_MATCH_IN_PASS_COMP_TABLE          = 0x9,  /**< Component information does not match details presented from PassComponentTable commands. */
    PLDM_COMP_VER_IDENTICAL_TO_EXISTING_VER_NO_FORCE    = 0xA,  /**< Component version string is identical to the firmware component version string in the FD, but */
                                                                /**< force update flag is not set. Force update option flag (if supported by FD) will need to be set to */
                                                                /**< update component. Reason code can be used only when component comparison stamp is not supported by the FD. */
    PLDM_COMP_VER_LOWER_THAN_EXISTING_VER_NO_FORCE      = 0xB   /**< Component version string is lower to the firmware component version string in the FD, but */
                                                                /**< force update flag is not set. Force update option flag (if supported by FD) will need to be set to */
                                                                /**< update component. Reason code can be used only when component comparison stamp is not supported by the FD. */
};
typedef PLDM_U8 PLDM_FW_UPDT_COMP_COMPAT_RSP_CODE;

/*
 * @brief   PLDM Firmware Update Transfer Complete result - Refer
 *          DMTF spec DSP0267_1.1.0
 *
 * @details @ref PLDM_FW_UPDT_TRANSFER_RESULT enum that defines PLDM Firmware Update
 *          transfer result
 */
enum _PLDM_FW_UPDT_TRANSFER_RESULT {
    PLDM_FUTR_SUCCESS             = 0x0,    /**< PLDM FW UPDT Transfer result success*/
    PLDM_FUTR_IMAGE_CORRUPT       = 0x1,    /**< PLDM FW UPDT Transfer result image received is corrupt */
    PLDM_FUTR_VERSION_MISMATCH    = 0x2,    /**< PLDM FW UPDT Transfer result version mismatch*/
    PLDM_FUTR_FD_ABORT_TRANSFER   = 0x3,    /**< PLDM FW UPDT Transfer result FD aborted transfer*/
    PLDM_FUTR_TIMEOUT_ON_ACTION   = 0x9,    /**< PLDM FW UPDT Transfer result timeout occured while performing action*/
    PLDM_FUTR_GENERIC_ERROR       = 0xA,    /**< PLDM FW UPDT Transfer result generic error*/
    PLDM_FUTR_LPM_ERROR           = 0xB,    /**< PLDM FW UPDT Transfer result FD/FDP has to enter a low-power state and cannot continue */
    PLDM_FUTR_RESET_ERROR         = 0xC,    /**< PLDM FW UPDT Transfer result FD/FDP has aborted the transfer as it must perform a reset and cannot continue */
    PLDM_FUTR_STORE_FW_DATA_ERROR = 0xD,    /**< PLDM FW UPDT Transfer result FD/FDP has aborted the transfer due to an issue with storing the firmware data on the device */
};
typedef PLDM_U8 PLDM_FW_UPDT_TRANSFER_RESULT;

/*
 * @brief   PLDM Firmware Update verify Complete result - Refer
 *          DMTF spec DSP0267_1.1.0
 *
 * @details @ref PLDM_FW_UPDT_VERIFY_RESULT enum that defines PLDM Firmware Update
 *          verify result
 */
enum _PLDM_FW_UPDT_VERIFY_RESULT {
    PLDM_FUVR_SUCCESS             = 0x0,    /**< PLDM FW UPDT Verify result success*/
    PLDM_FUVR_VERIY_FAILURE       = 0x1,    /**< PLDM FW UPDT Verify result failure*/
    PLDM_FUVR_VERSION_MISMATCH    = 0x2,    /**< PLDM FW UPDT Verify result version mismatch*/
    PLDM_FUVR_TIMEOUT_ON_ACTION   = 0x9,    /**< PLDM FW UPDT Verify result timeout occured while performing action*/
    PLDM_FUVR_GENERIC_ERROR       = 0xA     /**< PLDM FW UPDT Verify result generic error*/
};
typedef PLDM_U8 PLDM_FW_UPDT_VERIFY_RESULT;

/*
 * @brief   PLDM Firmware Update apply Complete result - Refer
 *          DMTF spec DSP0267_1.1.0
 *
 * @details @ref PLDM_FW_UPDT_APPLY_RESULT enum that defines PLDM Firmware Update
 *           apply result
 */
enum _PLDM_FW_UPDT_APPLY_RESULT {
    PLDM_FUAR_SUCCESS             = 0x0,    /**< PLDM FW UPDT Apply result success*/
    PLDM_FUAR_SUCCESS_AM_CHANGE   = 0x1,    /**< PLDM FW UPDT Apply result success activation method change*/
    PLDM_FUAR_FAILED_MEM_ERROR    = 0x2,    /**< PLDM FW UPDT Apply result failed due to memory error*/
    PLDM_FUAR_RESERVED1           = 0x3,    /**< PLDM FW UPDT Apply result reserved*/
    PLDM_FUAR_RESERVED2           = 0x4,    /**< PLDM FW UPDT Apply result reserved*/
    PLDM_FUAR_RESERVED3           = 0x5,    /**< PLDM FW UPDT Apply result reserved*/
    PLDM_FUAR_RESERVED4           = 0x6,    /**< PLDM FW UPDT Apply result reserved*/
    PLDM_FUAR_RESERVED5           = 0x7,    /**< PLDM FW UPDT Apply result reserved*/
    PLDM_FUAR_RESERVED6           = 0x8,    /**< PLDM FW UPDT Apply result reserved*/
    PLDM_FUAR_TIMEOUT_ON_ACTION   = 0x9,    /**< PLDM FW UPDT Apply result timeout occured while performing action*/
    PLDM_FUAR_GENERIC_ERROR       = 0xA     /**< PLDM FW UPDT Apply result generic error*/
};
typedef PLDM_U8 PLDM_FW_UPDT_APPLY_RESULT;

/*
 * @brief   PLDM Firmware Update component classification values - Refer
 *          DMTF spec DSP0267_1.1.0
 *
 * @details @ref PLDM_FW_UPDT_COMP_CLASSIFICATION enum that defines PLDM Firmware Update
 *           component classification values
 */
enum _PLDM_FW_UPDT_COMP_CLASSIFICATION {
    PLDM_FUCC_UNKNOWN               = 0x0,  /**< PLDM FW UPDT Component classification unknown*/
    PLDM_FUCC_OTHER                 = 0x1,  /**< PLDM FW UPDT Component classification other*/
    PLDM_FUCC_DRIVER                = 0x2,  /**< PLDM FW UPDT Component classification driver*/
    PLDM_FUCC_CONFIG_SOFTWARE       = 0x3,  /**< PLDM FW UPDT Component classification configuration software*/
    PLDM_FUCC_APPLICATION_SOFTWARE  = 0x4,  /**< PLDM FW UPDT Component classification application software*/
    PLDM_FUCC_INSTRUMENTATION       = 0x5,  /**< PLDM FW UPDT Component classification instrumentation*/
    PLDM_FUCC_FW_BIOS               = 0x6,  /**< PLDM FW UPDT Component classification firmware bios*/
    PLDM_FUCC_DIAG_SOFTWARE         = 0x7,  /**< PLDM FW UPDT Component classification diag software*/
    PLDM_FUCC_OPERATING_SYSTEM      = 0x8,  /**< PLDM FW UPDT Component classification operating system*/
    PLDM_FUCC_MIDDLEWARE            = 0x9,  /**< PLDM FW UPDT Component classification middleware*/
    PLDM_FUCC_FIRMWARE              = 0xA,  /**< PLDM FW UPDT Component classification firmware*/
    PLDM_FUCC_BIOS_FCODE            = 0xB,  /**< PLDM FW UPDT Component classification BIOS Fcode*/
    PLDM_FUCC_SUPPORT_SERVICE_PACK  = 0xC,  /**< PLDM FW UPDT Component classification support service pack*/
    PLDM_FUCC_SOFTWARE_BUNDLE       = 0xD,  /**< PLDM FW UPDT Component classification software bundle*/
};

typedef PLDM_U16 PLDM_FW_UPDT_COMP_CLASSIFICATION;


#pragma pack(1)

/*
 * @brief   PLDM_FW_UPDT_REC_DESC_GENERIC PLDM Firmware Update Device Id record descriptor for Additional descriptor
 *          for transportation.
 *
 * @details Descriptor data is variable in length so this can not be used as part of another struture
 *          and will be used only for filling the data for transport
 *
 */
typedef struct _PLDM_FW_UPDT_REC_DESC_GENERIC
{
    PLDM_U16  DescriptorType;           /**< PLDM FW UPDT Additional Descriptor type*/
    PLDM_U16  DescriptorDataLength;     /**< PLDM FW UPDT Additional Descriptor length*/
    PLDM_U8   DescriptorData[1];        /**< PLDM FW UPDT Additional Descriptor data ,which is variable */
} PLDM_FW_UPDT_REC_DESC_GENERIC, *PTR_PLDM_FW_UPDT_REC_DESC_GENERIC;

/*
 * @brief   PLDM_FW_UPDT_REC_DESC_DATA_GENERIC PLDM Firmware Update record descriptor data generic
 *
 */
typedef struct _PLDM_FW_UPDT_REC_DESC_DATA_GENERIC
{
    PLDM_U8   DescriptorData[1];                  /**< PLDM FW UPDT Variable size descriptor data */
} PLDM_FW_UPDT_REC_DESC_DATA_GENERIC, *PTR_PLDM_FW_UPDT_REC_DESC_DATA_GENERIC;


/*
 * @brief   PLDM_FW_UPDT_PCI_VENDOR_ID_DESC_DATA PLDM Firmware Update PCI vendor Id descriptor data
 *
 */
typedef struct _PLDM_FW_UPDT_PCI_VENDOR_ID_DESC_DATA
{
    PLDM_U8   DescriptorData[PLDM_FW_UPDT_PCI_VENDOR_ID_DESC_DATA_LEN];    /**< PLDM FW UPDT PCI Vendor ID Descriptor data */
} PLDM_FW_UPDT_PCI_VENDOR_ID_DESC_DATA, *PTR_PLDM_FW_UPDT_PCI_VENDOR_ID_DESC_DATA;

/*
 * @brief   PLDM_FW_UPDT_PCI_DEVICE_ID_DESC_DATA PLDM Firmware Update PCI Device Id descriptor data
 *
 */
typedef struct _PLDM_FW_UPDT_PCI_DEVICE_ID_DESC_DATA
{
    PLDM_U8   DescriptorData[PLDM_FW_UPDT_PCI_DEVICE_ID_DESC_DATA_LEN];    /**< PLDM FW UPDT PCI Device ID Descriptor data */
} PLDM_FW_UPDT_PCI_DEVICE_ID_DESC_DATA, *PTR_PLDM_FW_UPDT_PCI_DEVICE_ID_DESC_DATA;

/*
 * @brief   PLDM_FW_UPDT_PCI_SUB_SYS_DEV_ID_DESC_DATA PLDM Firmware Update PCI Subsystem Device Id descriptor data
 *
 */
typedef struct _PLDM_FW_UPDT_PCI_SUB_SYS_DEV_ID_DESC_DATA
{
    PLDM_U8   DescriptorData[PLDM_FW_UPDT_PCI_SUB_SYS_DEVICE_ID_DESC_DATA_LEN];    /**< PLDM FW UPDT PCI subsystem device ID Descriptor data */
} PLDM_FW_UPDT_PCI_SUB_SYS_DEV_ID_DESC_DATA, *PTR_PLDM_FW_UPDT_PCI_SUB_SYS_DEV_ID_DESC_DATA;

/*
 * @brief   PLDM_FW_UPDT_PCI_SUB_SYS_VENDOR_ID_DESC_DATA PLDM Firmware Update PCI susbsystem vendor Id descriptor data
 *
 */
typedef struct _PLDM_FW_UPDT_PCI_SUB_SYS_VENDOR_ID_DESC_DATA
{
    PLDM_U8   DescriptorData[PLDM_FW_UPDT_PCI_SUB_SYS_VENDOR_ID_DESC_DATA_LEN];    /**< PLDM FW UPDT PCI Subsystem Vendor ID Descriptor data */
} PLDM_FW_UPDT_PCI_SUB_SYS_VENDOR_ID_DESC_DATA, *PTR_PLDM_FW_UPDT_PCI_SUB_SYS_VENDOR_ID_DESC_DATA;

/*
 * @brief   PLDM_FW_UPDT_PCI_REV_ID_DESC_DATA PLDM Firmware Update PCI Revision Id descriptor data
 *
 */
typedef struct _PLDM_FW_UPDT_PCI_REV_ID_DESC_DATA
{
    PLDM_U8   DescriptorData[PLDM_FW_UPDT_PCI_REV_ID_DESC_DATA_LEN];    /**< PLDM FW UPDT PCI Revision ID Descriptor data */
} PLDM_FW_UPDT_PCI_REV_ID_DESC_DATA, *PTR_PLDM_FW_UPDT_PCI_REV_ID_DESC_DATA;

/*
 * @brief   PLDM_FW_UPDT_VDDI_DESC_DATA PLDM Firmware Update Device ID vendor defined device identifier
 *          descriptor data.Length of the Descriptor title string is based on the vendor.
 *          Maximum descriptor title string length is FF.
 *
 */
typedef struct _PLDM_FW_UPDT_VDDI_DESC_DATA
{
    PLDM_U8   DescTitleStringType;                                        /**< PLDM FW UPDT Vendor Defined Descriptor Title String type*/
    PLDM_U8   DescTitleStringLength;                                      /**< PLDM FW UPDT Vendor Defined Descriptor Title string length*/
    PLDM_U8   DescTitleString[PLDM_FW_UPDT_VDDI_DESC_DATA_STR_MAX_LEN];   /**< PLDM FW UPDT Vendor defined Descriptor Title string ,variable */
                                                                          /**< PLDM FW UPDT Vendor defined Descriptor data value follow after this, which is variable binary data */
} PLDM_FW_UPDT_VDDI_DESC_DATA, *PTR_PLDM_FW_UPDT_VDDI_DESC_DATA;

/*
 * @brief   PLDM Firmware Update QueryDeviceIdentifiers command
 *
 * @details @ref PLDM_FW_UPDT_QUERY_DEVICE_IDENTIFIERS structure for PLDM firmware
 *          update query device identifiers command.
 */
typedef struct _PLDM_FW_UPDT_QUERY_DEVICE_IDENTIFIERS
{
    union
    {
        /* Only Response Data */
        struct
        {
            PLDM_COMPLETION_CODE              CompletionCode;             /**< PLDM FW UPDT Completion code*/
            PLDM_U32                          DeviceIdentifiersLength;    /**< PLDM FW UPDT Device IDs length*/
            PLDM_U8                           DescriptorCount;            /**< PLDM FW UPDT Descriptor count*/
            PLDM_FW_UPDT_REC_DESC_GENERIC     InitialDesc;                /**< PLDM FW UPDT Initial descriptor details*/
                                                                          /**< PLDM FW UPDT Additional descriptors details */
                                                                          /**< Descriptor Data for each descriptor and total number of */
                                                                          /**< additional descriptors also variable */
        } RespData;                                                       /**< Response data structure */
        PLDM_U8 Byte[12];                                                 /**< Byte Representation of Response data */
    }u;                                                                   /**< Union to hold all the data types */
} PLDM_FW_UPDT_QUERY_DEVICE_IDENTIFIERS, *PTR_PLDM_FW_UPDT_QUERY_DEVICE_IDENTIFIERS;

/*
 * @brief   PLDM Firmware Update component update parameter table for sending it to
 *          SP
 *
 * @details @ref PLDM_FW_UPDT_COMP_PARM_TABLE_TRANSPORT structure for PLDM firmware
 *          update update component parameter table with variable component field
 *          ActiveCompVerStr.If the pending image is present PendingCompVerStr
 *          will start after the ActiveCompStr.
 */
typedef struct _PLDM_FW_UPDT_COMP_PARM_TABLE_TRANSPORT
{
    PLDM_U16            CompClassification;                                    /**< PLDM FW UPDT Component classification*/
    PLDM_U16            CompIdentifier;                                        /**< PLDM FW UPDT Component identifier*/
    PLDM_U8             CompClassificationIndex;                               /**< PLDM FW UPDT Component classification index*/
    PLDM_U32            ActiveCompComparisonStamp;                             /**< PLDM FW UPDT Active component comparision stamp*/
    PLDM_STR_TYPE_VAL   ActiveCompVerStrType;                                  /**< PLDM FW UPDT Active component type*/
    PLDM_U8             ActiveCompVerStrLength;                                /**< PLDM FW UPDT Active component length*/
    PLDM_U8             ActiveCompRelDate[PLDM_COMP_BUILD_TIME_LEN_IN_ASCII];  /**< PLDM FW UPDT Active component release date*/
    PLDM_U32            PendingCompComparisonStamp;                            /**< PLDM FW UPDT Pending component comparision stamp*/
    PLDM_STR_TYPE_VAL   PendingCompVerStrType;                                 /**< PLDM FW UPDT Pending component type*/
    PLDM_U8             PendingCompVerStrLength;                               /**< PLDM FW UPDT Pending component length*/
    PLDM_U8             PendingCompRelDate[PLDM_COMP_BUILD_TIME_LEN_IN_ASCII]; /**< PLDM FW UPDT Pending component release date*/
    PLDM_U16            CompActivationMethods;                                 /**< PLDM FW UPDT Component activation methods*/
    union {
        struct {
            PLDM_U32    FwDevApplyStateFunctionality:1;                        /**< PLDM FW UPDT Firmware device apply state functionality*/
            PLDM_U32    Reserved0:1;                                           /**< Bit1 Reserved0 */
            PLDM_U32    FwDevCompDowngradeCapability:1;                        /**< PLDM FW UPDT Firmware device Component downgrade capability */
            PLDM_U32    Rsvd:29;                                               /**< PLDM FW UPDT Reserved*/
        } Bits;
        PLDM_U32    Dword;
    }CapabDuringUpdt;
    PLDM_U8             ActiveCompVerStr[1];                                /**< PLDM FW UPDT Active component string variable in length .After that variable length pending component */
                                                                            /**< version string will be present */
}PLDM_FW_UPDT_COMP_PARM_TABLE_TRANSPORT, *PTR_PLDM_FW_UPDT_COMP_PARM_TABLE_TRANSPORT;


/*
 * @brief   PLDM Firmware Update component update parameter table
 *
 * @details @ref PLDM_FW_UPDT_COMP_PARM_TABLE structure for PLDM firmware
 *          update update component parameter table with pending component details.
 */
typedef struct _PLDM_FW_UPDT_COMP_PARM_TABLE
{
    PLDM_U16            CompClassification;                                           /**< PLDM FW UPDT Component classification*/
    PLDM_U16            CompIdentifier;                                               /**< PLDM FW UPDT Component identifier*/
    PLDM_U8             CompClassificationIndex;                                      /**< PLDM FW UPDT Component classification index*/
    PLDM_U32            ActiveCompComparisonStamp;                                    /**< PLDM FW UPDT Active component comparision stamp*/
    PLDM_STR_TYPE_VAL   ActiveCompVerStrType;                                         /**< PLDM FW UPDT Active component type*/
    PLDM_U8             ActiveCompVerStrLength;                                       /**< PLDM FW UPDT Active component length*/
    PLDM_U8             ActiveCompRelDate[PLDM_COMP_BUILD_TIME_LEN_IN_ASCII];         /**< PLDM FW UPDT Active component release date*/
    PLDM_U32            PendingCompComparisonStamp;                                   /**< PLDM FW UPDT Pending component comparision stamp*/
    PLDM_STR_TYPE_VAL   PendingCompVerStrType;                                        /**< PLDM FW UPDT Pending component type*/
    PLDM_U8             PendingCompVerStrLength;                                      /**< PLDM FW UPDT Pending component length*/
    PLDM_U8             PendingCompRelDate[PLDM_COMP_BUILD_TIME_LEN_IN_ASCII];        /**< PLDM FW UPDT Pending component release date*/
    PLDM_U16            CompActivationMethods;                                        /**< PLDM FW UPDT Component activation methods*/
    union {
        struct {
            PLDM_U32    FwDevApplyStateFunctionality:1;                               /**< PLDM FW UPDT Firmware device apply state functionality*/
            PLDM_U32    Reserved0:1;                                                  /**< Bit1 Reserved0 */
            PLDM_U32    FwDevCompDowngradeCapability:1;                               /**< PLDM FW UPDT Firmware device Component downgrade capability */
            PLDM_U32    Rsvd:29;                                                      /**< PLDM FW UPDT Reserved*/
        } Bits;
        PLDM_U32    Dword;
    }CapabDuringUpdt;
    PLDM_U8             ActiveCompVerStr[PLDM_FW_UPDT_MAX_PKG_VER_LEN];               /**< PLDM FW UPDT Active component string*/
    PLDM_U8             PendingCompVerStr[PLDM_FW_UPDT_MAX_PKG_VER_LEN];              /**< PLDM FW UPDT Pending component string*/
}PLDM_FW_UPDT_COMP_PARM_TABLE, *PTR_PLDM_FW_UPDT_COMP_PARM_TABLE;

/*
 * @brief   PLDM Firmware Update component update parameter table
 *
 * @details @ref PLDM_FW_UPDT_COMP_PARM_TABLE_NO_PEND_IMG structure for PLDM firmware
 *          update update component parameter table without pending component details.
 */
typedef struct _PLDM_FW_UPDT_COMP_PARM_TABLE_NO_PEND_IMG
{
    PLDM_U16            CompClassification;                                          /**< PLDM FW UPDT Component classification*/
    PLDM_U16            CompIdentifier;                                              /**< PLDM FW UPDT Component identifier*/
    PLDM_U8             CompClassificationIndex;                                     /**< PLDM FW UPDT Component classification index*/
    PLDM_U32            ActiveCompComparisonStamp;                                   /**< PLDM FW UPDT Active component comparision stamp*/
    PLDM_STR_TYPE_VAL   ActiveCompVerStrType;                                        /**< PLDM FW UPDT Active component type*/
    PLDM_U8             ActiveCompVerStrLength;                                      /**< PLDM FW UPDT Active component length*/
    PLDM_U8             ActiveCompRelDate[PLDM_COMP_BUILD_TIME_LEN_IN_ASCII];        /**< PLDM FW UPDT Active component release date*/
    PLDM_U32            PendingCompComparisonStamp;                                  /**< PLDM FW UPDT Pending component comparision stamp*/
    PLDM_STR_TYPE_VAL   PendingCompVerStrType;                                       /**< PLDM FW UPDT Pending component type*/
    PLDM_U8             PendingCompVerStrLength;                                     /**< PLDM FW UPDT Pending component length*/
    PLDM_U8             PendingCompRelDate[PLDM_COMP_BUILD_TIME_LEN_IN_ASCII];       /**< PLDM FW UPDT Pending component release date*/
    PLDM_U16            CompActivationMethods;                                       /**< PLDM FW UPDT Component activation methods*/
    union {
        struct {
            PLDM_U32    FwDevApplyStateFunctionality:1;                              /**< PLDM FW UPDT Firmware device apply state functionality*/
            PLDM_U32    Reserved0:1;                                                 /**< Bit1 Reserved0 */
            PLDM_U32    FwDevCompDowngradeCapability:1;                              /**< PLDM FW UPDT Firmware device Component downgrade capability */
            PLDM_U32    Rsvd:29;                                                     /**< PLDM FW UPDT Reserved*/
        } Bits;
        PLDM_U32    Dword;
    }CapabDuringUpdt;
    PLDM_U8             ActiveCompVerStr[PLDM_FW_UPDT_MAX_PKG_VER_LEN];              /**< PLDM FW UPDT active component string*/
}PLDM_FW_UPDT_COMP_PARM_TABLE_NO_PEND_IMG, *PTR_PLDM_FW_UPDT_COMP_PARM_TABLE_NO_PEND_IMG;

/*
 * @brief   This structure defines the response for PLDM GetFirmwareParameters Command response data
 *          til a varible length Active Component image set version string.Remaining response data will be
 *          followed after the this varible length string based on the PLDM spec version 1.1.0
 *
 * @details After the ActiveCompImageSetVerStr , a variable length PendingCompImageSetVerStr will be followed
 *          if there is a pending image in the firmware device
 */
typedef struct _PLDM_FW_UPDT_GET_FIRMWARE_PARAMETERS_TRANSPORT
{
    union
    {
        // Only Response Data
        struct
        {
            PLDM_COMPLETION_CODE             CompletionCode;                                /**< PLDM FW UPDT Completion code*/
            union {
                struct {
                PLDM_U32            CompUpdateFailRecoveryCapable:1;                        /**< PLDM FW UPDT Component update failure recovery capability*/
                PLDM_U32            CompUpdateFailRetryCapable:1;                           /**< PLDM FW UPDT Component update failure retry capability*/
                PLDM_U32            FwDevHostFuncOnFwUpdate:1;                              /**< PLDM FW UPDT Firmware device host functionality during firmware update*/
                PLDM_U32            FwDevPartialUpdates:1;                                  /**< PLDM FW UPDT Firmware device partial updates*/
                PLDM_U32            FwDevUpdateModeRestriction:1;                           /**< PLDM FW UPDT Firmware device update mode restrictions*/
                PLDM_U32            Rsvd0:3;                                                /**< PLDM_FW UPDT Reseved 0 */
                PLDM_U32            FwDevDownGradeRestriction:1;                            /**< PLDM FW UPDT Firmware device downgrade restrictions*/
                PLDM_U32            Rsvd1:23;                                               /**< PLDM FW UPDT Reserved*/
                } Bits;
                PLDM_U32 Dword;
            }CapabDuringUpdt;
            PLDM_U16            ComponentCount;                                             /**< PLDM FW UPDT Number of firmware components that reside within the FD*/
            PLDM_STR_TYPE_VAL   ActiveCompImageSetVerStrType;                               /**< PLDM FW UPDT The type of string used in the ActiveComponentImageSetVersionString field*/
            PLDM_U8             ActiveCompImageSetVerStrLength;                             /**< PLDM FW UPDT The length, in bytes, of the ActiveComponentImageSetVersionString*/
            PLDM_STR_TYPE_VAL   PendingCompImageSetVerStrType;                              /**< PLDM FW UPDT The type of string used in the PendingComponentImageSetVersionString field*/
            PLDM_U8             PendingCompImageSetVerStrLength;                            /**< PLDM FW UPDT The length, in bytes, of the PendingComponentImageSetVersionString*/
            PLDM_U8             ActiveCompImageSetVerStr[1];                                /**< PLDM_FW UPDT Variable length Component Image Set version information, Spec meant this to be package's version string*/
        }RespData;
    }u;
} PLDM_FW_UPDT_GET_FIRMWARE_PARAMETERS_TRANSPORT, *PTR_PLDM_FW_UPDT_GET_FIRMWARE_PARAMETERS_TRANSPORT;

/*
 * @brief   PLDM Firmware Update requestUpdate command
 *
 * @details @ref PLDM_FW_UPDT_REQUEST_UPDATE structure for PLDM firmware
 *          update Request Update command.
 */
typedef struct _PLDM_FW_UPDT_REQUEST_UPDATE
{
    union
    {
        struct
        {
            PLDM_U32            MaximumTransferSize;                                /**< PLDM FW UPDT Specifies the maximum size, in bytes, of the variable payload allowed to be requested by the FD.*/
            PLDM_U16            NumberOfComponents;                                 /**< PLDM FW UPDT Specifies the number of components that will be passed to the FD during the update*/
            PLDM_U8             MaxOutstandingTransferReqst;                        /**< PLDM FW UPDT Specifies the number of outstanding RequestFirmwareData commands that can be sent by the FD*/
            PLDM_U16            PackageDataLength;                                  /**< PLDM FW UPDT Package data's length*/
            PLDM_STR_TYPE_VAL   CompImageSetVerStrType;                             /**< PLDM FW UPDT The type of string used in the ComponentImageSetVersionString field.*/
            PLDM_U8             CompImageSetVerStrLength;                           /**< PLDM FW UPDT The length, in bytes, of the ComponentImageSetVersionString*/
            PLDM_U8             CompImageSetVerStr[PLDM_FW_UPDT_MAX_PKG_VER_LEN];   /**< PLDM FW UPDT Component Image Set version information*/
        } RqstData;
        struct
        {
            PLDM_U8     CompletionCode;                                             /**< PLDM FW UPDT Completion code*/
            PLDM_U16    FwDevMetaDataLength;                                        /**< PLDM FW UPDT This field shall be set to the length of the metadata that the FD needs the UA to retain during the firmware update process.*/
            PLDM_U8     FDWillSendGetPkgDataCmd;                                    /**< PLDM FW UPDT Indicates if FD would request package data.*/
        } RespData;
    } u;
} PLDM_FW_UPDT_REQUEST_UPDATE, *PTR_PLDM_FW_UPDT_REQUEST_UPDATE;

/*
 * @brief   PLDM Firmware Update PassComponentTable command
 *
 * @details @ref PLDM_FW_UPDT_PASS_COMPONENT_TABLE structure for PLDM firmware
 *          update PassComponentTable command.
 */
typedef struct _PLDM_FW_UPDT_PASS_COMPONENT_TABLE
{
    union
    {
        struct
        {
            PLDM_TRANSFER_FLAG  TransferFlag;                               /**< PLDM FW UPDT The transfer flag that indicates what part of the Component Table this request represents*/
            PLDM_U16            CompClassification;                         /**< PLDM FW UPDT Component classification information*/
            PLDM_U16            CompIdentifier;                             /**< PLDM FW UPDT Component identification*/
            PLDM_U8             CompClassificationIndex;                    /**< PLDM FW UPDT Component classification index*/
            PLDM_U32            CompComparisonStamp;                        /**< PLDM FW UPDT Component comparision stamp information*/
            PLDM_STR_TYPE_VAL   CompVerStrType;                             /**< PLDM FW UPDT The type of strings used in the ComponentVersionString field*/
            PLDM_U8             CompVerStrLength;                           /**< PLDM FW UPDT The length, in bytes, of the ComponentVersionString*/
            PLDM_U8             CompVerStr[PLDM_FW_UPDT_MAX_PKG_VER_LEN];   /**< PLDM FW UPDT Firmware component version information*/
        } RqstData;
        struct
        {
            PLDM_U8                         CompletionCode;                 /**< PLDM FW UPDT Completion code*/
            PLDM_FW_UPDT_COMPONENT_RESP     ComponentResponse;              /**< PLDM FW UPDT Decision if the given component can be updated or not.*/
            PLDM_FW_UPDT_COMP_RESPONSE_CODE ComponentResponseCode;          /**< PLDM FW UPDT Reason for the response*/
        } RespData;
    } u;
} PLDM_FW_UPDT_PASS_COMPONENT_TABLE, *PTR_PLDM_FW_UPDT_PASS_COMPONENT_TABLE;

/*
 * @brief   PLDM Firmware Update Update Component command
 *
 * @details @ref PLDM_FW_UPDT_PASS_COMPONENT_TABLE structure for PLDM firmware
 *          update Update Component command.
 */
typedef struct _PLDM_FW_UPDT_UPDATE_COMPONENT
{
    union
    {
        struct
        {
            PLDM_U16            CompClassification;                             /**< PLDM FW UPDT component classification information*/
            PLDM_U16            CompIdentifier;                                 /**< PLDM FW UPDT component identification*/
            PLDM_U8             CompClassificationIndex;                        /**< PLDM FW UPDT component classification index*/
            PLDM_U32            CompComparisonStamp;                            /**< PLDM FW UPDT component comparision stamp information*/
            PLDM_U32            CompImageSize;                                  /**< PLDM FW UPDT Size in bytes of the component image*/
            union {
                struct {
                    PLDM_U32            RequestForceUpdate:1;                   /**< PLDM FW UPDT To indicate forceful update*/
                    PLDM_U32            Rsvd:31;                                /**< PLDM FW UPDT Reserved*/
                }Bits;
                PLDM_U32    Dword;
            }UpdateOptionFlags;
            PLDM_STR_TYPE_VAL   CompVerStrType;                                 /**< PLDM FW UPDT The type of strings used in the ComponentVersionString field*/
            PLDM_U8             CompVerStrLength;                               /**< PLDM FW UPDT The length, in bytes, of the ComponentVersionString*/
            PLDM_U8             CompVerStr[PLDM_FW_UPDT_MAX_PKG_VER_LEN];       /**< PLDM FW UPDT Firmware component version information*/
        } RqstData;
        struct
        {
            PLDM_U8                             CompletionCode;                 /**< PLDM FW UPDT Completion code*/
            PLDM_FW_UPDT_COMPONENT_RESP         CompCompatibilityResponse;      /**< PLDM FW UPDT Decision if the given component can be updated or not*/
            PLDM_FW_UPDT_COMP_COMPAT_RSP_CODE   CompCompatibilityResponseCode;  /**< PLDM FW UPDT Reason for the response*/
            union {
                struct {
                    PLDM_U32    ForceUpdateComponent:1;                         /**< PLDM FW UPDT Force Update of component; FD will perform a force update of the component*/
                    PLDM_U32    Rsvd:31;                                        /**< PLDM FW UPDT Reserved*/
                } Bits;
                PLDM_U32    Dword;
            }UpdtOptionFlagsEn;
            PLDM_U16                            EstTimeBeforeSendingRqstFwData; /**< PLDM FW UPDT Estimated time before sending request firmware data*/
        } RespData;
    } u;
} PLDM_FW_UPDT_UPDATE_COMPONENT, *PTR_PLDM_FW_UPDT_UPDATE_COMPONENT;

/*
 * @brief   PLDM Firmware Update Request Firmware Data Command
 *
 * @details @ref PLDM_FW_UPDT_REQUEST_FIRMWARE_DATA structure for PLDM firmware
 *          update Request firmware data command.
 */
typedef struct _PLDM_FW_UPDT_REQUEST_FIRMWARE_DATA
{
    union
    {
        struct
        {
            PLDM_U32    Offset;                 /**< PLDM FW UPDT Offset of the component image segment within the current component being transferred*/
            PLDM_U32    Length;                 /**< PLDM FW UPDT Size of the component image segment requested by the FD*/
        } RqstData;
        struct
        {
            PLDM_U8 CompletionCode;             /**< PLDM FW UPDT Completion code*/
            PLDM_U8 ComponentImagePortion[1];   /**< PLDM FW UPDT The payload contains the portion corresponding to the component image from Offset to (Offset + Length – 1)*/
                                                /**< Need to get pointer of this location and then access the complete data.*/
        } RespData;
    } u;
} PLDM_FW_UPDT_REQUEST_FIRMWARE_DATA, *PTR_PLDM_FW_UPDT_REQUEST_FIRMWARE_DATA;

/*
 * @brief   PLDM Firmware Update Transfer complete Command
 *
 * @details @ref PLDM_FW_UPDT_REQUEST_FIRMWARE_DATA structure for PLDM firmware
 *          update transfer complete Command.
 */
typedef struct _PLDM_FW_UPDT_TRANSFER_COMPLETE
{
    union
    {
        struct
        {
            PLDM_U8 TransferResult;     /**< PLDM FW UPDT Use to indicate the result of the Download stage*/
        } RqstData;
        struct
        {
            PLDM_U8 CompletionCode;     /**< PLDM FW UPDT Completion code*/
        } RespData;
    } u;
} PLDM_FW_UPDT_TRANSFER_COMPLETE, *PTR_PLDM_FW_UPDT_TRANSFER_COMPLETE;

/*
 * @brief   PLDM Firmware Update verify complete Command
 *
 * @details @ref PLDM_FW_UPDT_REQUEST_FIRMWARE_DATA structure for PLDM firmware
 *          update verify complete Command.
 */
typedef struct _PLDM_FW_UPDT_VERIFY_COMPLETE
{
    union
    {
        struct
        {
            PLDM_U8 VerifyResult;       /**< PLDM FW UPDT Use to indicate the result of the Verify stage*/
        } RqstData;
        struct
        {
            PLDM_U8 CompletionCode;     /**< PLDM FW UPDT Completion code*/
        } RespData;
    } u;
} PLDM_FW_UPDT_VERIFY_COMPLETE, *PTR_PLDM_FW_UPDT_VERIFY_COMPLETE;

/*
 * @brief   PLDM Firmware Update apply complete Command
 *
 * @details @ref PLDM_FW_UPDT_APPLY_COMPLETE structure for PLDM firmware
 *          update apply complete Command.
 */
typedef struct _PLDM_FW_UPDT_APPLY_COMPLETE
{
    union
    {
        struct
        {
            PLDM_U8     ApplyResult;                        /**< PLDM FW UPDT Used to indicate the result of the Apply stage*/
            PLDM_U16    CompActivationMethodsModification;  /**< PLDM FW UPDT Modified activation methods*/
        } RqstData;
        struct
        {
            PLDM_U8     CompletionCode;                     /**< PLDM FW UPDT Completion code*/
        } RespData;
    } u;
} PLDM_FW_UPDT_APPLY_COMPLETE, *PTR_PLDM_FW_UPDT_APPLY_COMPLETE;

/*
 * @brief   PLDM Firmware Update Activate Firmware Command
 *
 * @details @ref PLDM_FW_UPDT_ACTIVATE_FIRMWARE structure for PLDM firmware
 *          update activate firmware Command.
 */
typedef struct _PLDM_FW_UPDT_ACTIVATE_FIRMWARE
{
    union
    {
        struct
        {
            PLDM_BOOL8  SelfContainedActivationRequest;             /**< PLDM FW UPDT Indicates if the self contained activation was requested*/
        } RqstData;
        struct
        {
            PLDM_COMPLETION_CODE     CompletionCode;                             /**< PLDM FW UPDT Completion code*/
            PLDM_U16    EstimatedTimeForSelfContainedActivation;    /**< PLDM FW UPDT Amount of time the FD requires to perform a self-contained activation*/
        } RespData;
    } u;
} PLDM_FW_UPDT_ACTIVATE_FIRMWARE, *PTR_PLDM_FW_UPDT_ACTIVATE_FIRMWARE;

/*
 * @brief   PLDM Firmware Update Get Status Command
 *
 * @details @ref PLDM_FW_UPDT_GET_STATUS structure for PLDM firmware
 *          update get status Command.
 */
typedef struct _PLDM_FW_UPDT_GET_STATUS
{
    union
    {
        // Only Response Data
        struct
        {
            PLDM_COMPLETION_CODE            CompletionCode;     /**< PLDM FW UPDT Completion code*/
            PLDM_FW_UPDT_STATE              CurrentState;       /**< PLDM FW UPDT Current state machine state of the FD*/
            PLDM_FW_UPDT_STATE              PreviousState;      /**< PLDM FW UPDT The previous different state machine state of the FD*/
            PLDM_FW_UPDT_AUX_STATE          AuxState;           /**< PLDM FW UPDT Used provide additional information to the UA to describe the */
                                                                /**< current operation state of the FD while in one of the following states (Download, Verify, Apply, or Activate)*/
            PLDM_FW_UPDT_AUX_STATE_STATUS   AuxStateStatus;     /**< PLDM FW UPDT Aux state status*/
            PLDM_U8                         ProgressPercent;    /**< PLDM FW UPDT Tells the progress in percentage*/
            PLDM_FW_UPDT_REASON_CODE        ReasonCode;         /**< PLDM FW UPDT Used when CurrentState is in the IDLE state. Provides the reason for why the CurrentState entered the IDLE state.*/
            union {
                struct {
                    PLDM_U32    ForceUpdateComp:1;              /**< PLDM FW UPDT Force update of component – FD will perform a force update of the component*/
                    PLDM_U32    Rsvd:31;                        /**< PLDM FW UPDT Reserved*/
                } Bits;
                PLDM_U32    Dword;
            }UpdtOptionFlagsEn;
        } RespData;
    }u;
} PLDM_FW_UPDT_GET_STATUS, *PTR_PLDM_FW_UPDT_GET_STATUS;

/*
 * @brief   PLDM Firmware Update Cancel update component Command
 *
 * @details @ref PLDM_FW_UPDT_CANCEL_UPDATE_COMPONENT structure for PLDM firmware
 *          update cancel update component Command.
 */
typedef struct _PLDM_FW_UPDT_CANCEL_UPDATE_COMPONENT
{
    union
    {
        // Only Response Data
        struct
        {
            PLDM_U8 CompletionCode;     /**< PLDM FW UPDT Completion code*/
        } RespData;
    }u;
} PLDM_FW_UPDT_CANCEL_UPDATE_COMPONENT, *PTR_PLDM_FW_UPDT_CANCEL_UPDATE_COMPONENT;

/*
 * @brief   PLDM Firmware Update cancel update Command
 *
 * @details @ref PLDM_FW_UPDT_CANCEL_UPDATE structure for PLDM firmware
 *          update cancel update Command.
 */
typedef struct _PLDM_FW_UPDT_CANCEL_UPDATE
{
    union
    {
        // Only Response Data
        struct
        {
            PLDM_U8     CompletionCode;                 /**< PLDM FW UPDT Completion code*/
            PLDM_U8     NonFunctioningCompIndication;   /**< PLDM FW UPDT Indicates if one or more components will be in a non-functioning state upon the next activation*/
            PLDM_U64    NonFunctioningCompBitmap;       /**< PLDM FW UPDT Each bit n corresponds to the nth component passed in the PassComponentTable command which will be non functional*/
        } RespData;
    }u;
} PLDM_FW_UPDT_CANCEL_UPDATE, *PTR_PLDM_FW_UPDT_CANCEL_UPDATE;

/*
 * @brief   PLDM Firmware Update Header information
 *
 * @details @ref PLDM_PGK_HDR_INFO structure for PLDM firmware update Header
 *          information
 *
 */
typedef struct _PLDM_PGK_HDR_INFO
{
    PLDM_UUID       PackageHeaderIdentifier;                                /**< PLDM FW UPDT Mandatory label that defines this object as a valid PLDM Firmware Update Package that */
                                                                            /**< includes a formatted header that complies with this specification.*/
    PLDM_U8         PackageHeaderFormatRevision;                            /**< PLDM FW UPDT The revision number of the header structure itself. Updated when any field in the PLDM Firmware Update Header changes*/
    PLDM_U16        PackageHeaderSize;                                      /**< PLDM FW UPDT Complete size of header*/
    PLDM_UTC_TIME   PackageReleaseDateTime;                                 /**< PLDM FW UPDT The date and time in which this package was released.*/
    PLDM_U16        ComponentBitmapBitLength;                               /**< PLDM FW UPDT The number of bits that will be used to represent the bitmap in the ApplicableComponents field for a matching device*/
    PLDM_U8         PackageVersionStringType;                               /**< PLDM FW UPDT The type of string used in the PackageVersionString field*/
    PLDM_U8         PackageVersionStringLength;                             /**< PLDM FW UPDT The length, in bytes, of the PackageVersionString field.*/
    PLDM_U8         PackageVersionString[PLDM_FW_UPDT_MAX_PKG_VER_LEN];     /**< PLDM FW UPDT Package version information*/
} PLDM_PGK_HDR_INFO, *PTR_PLDM_PGK_HDR_INFO;

/*
 * @brief   PLDM Firmware Update Header FD device ID record
 *
 * @details @ref PLDM_FW_DEV_ID_REC structure for FD's device ID record.
 *
 */
typedef struct _PLDM_FW_DEV_ID_REC
{
    PLDM_U16            RecordLength;                                                   /**< PLDM FW UPDT The total length in bytes for this record*/
    PLDM_U8             DescriptorCount;                                                /**< PLDM FW UPDT The number of descriptors included within the RecordDescriptors field for this record*/
    union {
        struct {
            PLDM_U32            ContCompupdateAfterFail:1;                              /**< PLDM FW UPDT If set, the UA shall attempt to update any remaining components after an individual component */
                                                                                        /**< update fails as the FD will remain in the Update mode.*/
            PLDM_U32            reserved:31;                                            /**< PLDM FW UPDT Reserved*/
        } Bits;
        PLDM_U32    Dword;
    } DeviceUpdtOptionFlags;
    PLDM_U8             ComponentImageSetVersionStringType;                             /**< PLDM FW UPDT The type of string used in the ComponentImageSetVersionString field*/
    PLDM_U8             ComponentImageSetVersionStringLength;                           /**< PLDM FW UPDT The length, in bytes, of the ComponentImageSetVersionString.*/
    PLDM_U16            FirmwareDevicePackageDataLength;                                /**< PLDM FW UPDT The length in bytes of the FirmwareDevicePackageData field*/
    PLDM_U8             ApplicableComponents;                                           /**< PLDM FW UPDT Bitmap of which firmware components are applicable to FDs that match this Device Identifier record*/
    PLDM_U8             ComponentImageSetVersionString[1];                              /**< PLDM FW UPDT Varibale length Component Image Set string */
                                                                                        /**< Followed by variable length descriptors information */

}PLDM_FW_DEV_ID_REC, *PTR_PLDM_FW_DEV_ID_REC;

/*
 * @brief   PLDM Firmware Update Header FD device area
 *
 * @details @ref PLDM_FW_DEV_ID_AREA structure for FD's Device Area.
 *
 */
typedef struct _PLDM_FW_DEV_ID_AREA
{
    PLDM_U8             DeviceIDRecordCount;    /**< PLDM FW UPDT The count of firmware device ID records that are defined within this package*/
    PLDM_FW_DEV_ID_REC  FwDevIdRecords;         /**< PLDM FW UPDT Contains a record, a set of descriptors, and optional package data for each firmware device*/
} PLDM_FW_DEV_ID_AREA, *PTR_PLDM_FW_DEV_ID_AREA;

/*
 * @brief   PLDM Firmware Update Header FD's component information
 *
 * @details @ref PLDM_COMP_IMG_INFO structure for PLDM FD's component info.
 *
 */
typedef struct _PLDM_COMP_IMG_INFO
{
    PLDM_U16  ComponentClassification;                                  /**< PLDM FW UPDT Component classification*/
    PLDM_U16  ComponentIdentifier;                                      /**< PLDM FW UPDT Component Identifier*/
    PLDM_U32  ComponentComparisonStamp;                                 /**< PLDM FW UPDT Component comparision stamp*/
    union {
        struct {
            PLDM_U16  ForceUpdate:1;                                    /**< PLDM FW UPDT This bit indicates to the UA that it can request a comparison override */
            PLDM_U16  UseCompCompareStamp:1;                            /**< PLDM FW UPDT This bit indicates to the UA that the ComponentComparisonStamp field should be used for*/
                                                                        /**<comparing this component against the component currently installed within the FD*/
            PLDM_U16  Reserved:14;                                      /**< PLDM FW UPDT Reserved*/
        } Bits;
        PLDM_U16    Short;
    } CompOptions;
    PLDM_U16  RequestedComponentActivationMethod;                       /**< PLDM FW UPDT Provides the ability for the firmware update package to request an activation method */
                                                                        /**< that the UA should use for the component images being updated*/
    PLDM_U32  ComponentLocationOffset;                                  /**< PLDM FW UPDT Offset in Bytes from byte 0 of the package header to where the component image begins*/
    PLDM_U32  ComponentSize;                                            /**< PLDM FW UPDT Size in Bytes of the Component image*/
    PLDM_U8   ComponentVersionStringType;                               /**< PLDM FW UPDT The type of string used in the ComponentVersionStringField*/
    PLDM_U8   ComponentVersionStringLength;                             /**< PLDM FW UPDT The length, in bytes, of the ComponentVersionString*/
    PLDM_U8   ComponentVersionString[PLDM_FW_UPDT_MAX_PKG_VER_LEN];     /**< PLDM FW UPDT Component version information*/
} PLDM_COMP_IMG_INFO, *PTR_PLDM_COMP_IMG_INFO;

/*
 * @brief   PLDM Firmware Update Header DS's Component area
 *
 * @details @ref PLDM_COMP_IMG_INFO structure for FD's component area.
 *
 */
typedef struct _PLDM_COMP_IMG_INFO_AREA
{
    PLDM_U16            ComponentImageCount;    /**< PLDM FW UPDT Count of individual separately defined component images contained within this firmware update package*/
    PLDM_COMP_IMG_INFO  CompImgInfo[1];         /**< PLDM FW UPDT Contains details for each component image contained within this firmware update package*/
}PLDM_COMP_IMG_INFO_AREA, *PTR_PLDM_COMP_IMG_INFO_AREA;

/*
 * @brief   PLDM Firmware Update Header
 *
 * @details @ref PLDM_FW_PKG_HDR structure for Header.
 *
 */
typedef struct _PLDM_FW_PKG_HDR
{
    PLDM_PGK_HDR_INFO       PkgHdrinfo;             /**< PLDM FW UPDT Package Header information*/
    PLDM_FW_DEV_ID_AREA     FwDevIdentArea;         /**< PLDM FW UPDT Firmware device idetification area*/
    PLDM_COMP_IMG_INFO_AREA CompImageInfoArea;      /**< PLDM FW UPDT Component Image information area*/
    PLDM_U32                PackageHeaderChecksum;  /**< PLDM FW UPDT Package Header Checksum*/
} PLDM_FW_PKG_HDR, *PTR_PLDM_FW_PKG_HDR;

#pragma pack()

#endif
