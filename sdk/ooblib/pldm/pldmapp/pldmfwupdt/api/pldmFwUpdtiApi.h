/**
 * @file pldmFwUpdtiApi.h
 *
 * @brief Interfaces between PLDM Firmware update module and Firmware
 *
 * @details This file contains interfaces and data structures between
 *          PLDM Firmware Update module and Firmware.
 *
 * @copyright Copyright 2019-2023 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _PLDM_FW_UPDT_API_H
#define _PLDM_FW_UPDT_API_H


/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

/*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */

/**
 * @addtogroup pldmAppFwApi
 * @{
 */

/*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */

/**
 * @brief The PLDM_FW_UPDT_CMD_STATUS enumeration creates a definition
 *        for all possible return status for a cmd that PLDM fw updt
 *        application can issue to Firmware.
 */
enum _PLDM_FW_UPDT_CMD_STATUS
{
    PLDMAPP_FCS_SUCCESS                        = 0x0,  /**< Command has been executed successfully.*/
    PLDMAPP_FCS_ERROR_NOT_READY                = 0x1,  /**< Firmware is not in a position to accept a flash image.*/
    PLDMAPP_FCS_STAGE_BUFFER_ERROR             = 0x2,  /**< Intermediate buffer cannot be allocated / not available / memory failure.*/
    PLDMAPP_FCS_FLASH_ALREADY_OPEN             = 0x3,  /**< Flash is already open, try after sometime.*/
    PLDMAPP_FCS_FLASH_ERROR                    = 0x4,  /**< Flash error could be for flash failure / flash busy / unable to write to flash.*/
    PLDMAPP_FCS_IMAGE_BAD                      = 0x5,  /**< Image received is corrupted / invalid / Incomplete / unsupported.*/
    PLDMAPP_FCS_NO_IMAGE_TO_WORK_ON            = 0x6,  /**< Don't have image to work on.*/
    PLDMAPP_FCS_IMAGE_CHUNK_BAD                = 0x6,  /**< portion of the image received is bad */
    PLDMAPP_FCS_FLASH_NOT_OPEN                 = 0x7,  /**< Flash is not open.*/
    PLDMAPP_FCS_INVALID_PARAMETER              = 0x8,  /**< Offset or size of the portion of the data received is invalid.*/
    PLDMAPP_FCS_IMAGE_WRITE_ERROR              = 0x9,  /**< Nonvolatile memory write error while writes were going on.*/
    PLDMAPP_FCS_CANNOT_SELF_ACTIVATE           = 0xA,  /**< Self activation not possible, reboot might be required.*/
    PLDMAPP_FCS_CANNOT_CANCEL                  = 0xB,  /**< Could not abort completely writes to nonvolatile memory had already started / as portion of the data was already written to nonvolatile memory.*/
    PLDMAPP_FCS_NOTHING_TO_CANCEL              = 0xC,  /**< Nothing to cancel.*/
    PLDMAPP_FCS_IMAGE_VERSION_MISMATCH         = 0xD,  /**< Mismatch in the version from image and version received UpdateComponent command*/
    PLDMAPP_FCS_SIGNATURE_FAILED               = 0xE,  /**< The image header signature does not match the one in the request or is invalid */
    PLDMAPP_FCS_PKG_MANIFEST_VAL_FAILED        = 0xF,  /**< Package Manifest Validation is failed */
    PLDMAPP_FCS_PINNED_CACHE_PRESENT           = 0x10, /**< PLDM FW UPDT Pinned Cache/WJ Present, Update failed */
    PLDMAPP_FCS_PINNED_CACHE_GENERATED         = 0x11, /**< PLDM FW UPDT Pinned Cache/WJ generated during activation, activate failed */
    PLDMAPP_FCS_IMG_SEC_VER_VAl_FAIL           = 0x12, /**< Image security version validation failed */
    PLDMAPP_FCS_DOWNGRADE_NOT_ALLOWED          = 0x13, /**< PLDM FW UPDT Downgrade not allowed and not compatible */
    PLDMAPP_FCS_IMG_SIG_IN_COMPATIBLE          = 0x14, /**< PLDM FW UPDT Component Image signature incompatabile */
    PLDMAPP_FCS_OFFLINE_ACT_NOT_PENDING        = 0x15, /**< PLDM FW UPDT Offline activation is not pending */
    PLDMAPP_FCS_IMAGE_REPAIR_IN_PROGRESS       = 0x16, /**< PLDM FW UPDT Image repair is in progress */
    PLDMAPP_FCS_RESET_REQUIRED                 = 0x17, /**< Firmware needs to reset and cannot continue the operation until reset */
    PLDMAPP_FCS_LPM_ERROR                      = 0x18, /**< Firmware needs to enter a low-power state and cannot continue */
    PLDMAPP_FCS_TIMEOUT_ON_ACTION              = 0x19, /**< Firmware timeout occured while performing action */
    PLDMAPP_FCS_GENERIC_ERROR                  = 0x1A, /**< Firmware returns generic error*/
    PLDMAPP_FCS_ABORT_TRANSFER                 = 0x1B, /**< Firmware aborted the transfer */
    PLDMAPP_FCS_OCE_IN_PROGRESS                = 0x1C, /**< Online Capacity Expansion is in Progress */
    PLDMAPP_FCS_LD_ERASE_IN_PROGRESS           = 0x1D, /**< LD Erase is in Progress */
    PLDMAPP_FCS_COUNT                                  /**< Indicates end of Enum */
};

/** Definition of PLDM_FW_UPDT_CMD_STATUS */
typedef PLDM_U8 PLDM_FW_UPDT_CMD_STATUS;

/**
 * @brief PLDMAPP_FW_UPDT_FW_INFO structure contains Firmware related information
 *        that PLDM Fw Updt application may use.
 *
 */
typedef struct _PLDMAPP_FW_UPDT_FW_INFO
{
    PLDM_U16 SelfActivationCapable:1;    /**< Bit 0 = 1 Firmware is capable of doing self activation.*/
                                         /**<       = 0 Firmware is not capable of doing self activation.*/
    PLDM_U16 SelfActivationIsPossible:1; /**< Bit 1 = 1 Firmware can perform self activation now.*/
                                         /**<       = 0 Firmware can not perform self activation now.*/
    PLDM_U16 FwDwnldIsInProgress:1;      /**< Bit 2 = 1 Firmware download is in progress.*/
                                         /**<       = 0 Firmware download is not in progress.*/
    PLDM_U16 FlashState:1;               /**< Bit 3 = 1 Flash is open.*/
                                         /**<       = 0 Flash is not open.*/
    PLDM_U16 ForceUpdatePossible:1;      /**< Bit 4 = 1 Force update is possible by platform  */
                                         /**<       = 0 Force update is not possible by platform */
    PLDM_U16 PendingKeyUpdate:1;         /**< Bit 5 = 1 Secure Boot key update is pending */
                                         /**<       = 0 No Seucure Boot key update is pending */
    PLDM_U16 PendingOfflineActivation:1; /**< Bit 6 = 1 Offline activation is pending */
                                         /**<       = 0 No offline activation is pending */
    PLDM_U16 Rsvd1:9;                    /**< Bits 7-15 Reserved */
    PLDM_U16 EstTimeToActivate;          /**< Time that firmware needs to move in to operational state after activation in seconds.*/
} *PTR_PLDMAPP_FW_UPDT_FW_INFO, PLDMAPP_FW_UPDT_FW_INFO;

/**
 * @brief PLDMAPP_FW_UPDT_CAPB_DURING_UPDT structure contains Firmware capabilities related information
 *        that any PLDM firmware update application may use.
 *
 */
typedef union _PLDMAPP_FW_UPDT_CAPB_DURING_UPDT
{
    struct {
        PLDM_U8 CompUpdateFailRecoveryCapable:1;    /**< Component Update Failure Recovery Capability.*/
        /**< Bit 0 = 0 Device will revert to previous component image upon a failure, timeout, or cancellation of the transfer.*/
        /**<       = 1 Device will not revert to previous component image upon a failure, timeout, or cancellation of the transfer.*/
        /**<         Therefore the current pending component version may be corrupt if the transfer does not complete.*/
        PLDM_U8 CompUpdateFailRetryCapable:1;       /**< Component Update Failure Retry Capability.*/
        /**< Bit 1 = 0 Device can have component updated again without exiting update mode and restarting transfer via RequestUpdate command.*/
        /**<       = 1 Device will not be able to update component again unless it exits update mode and the UA sends a new Request Update command.*/
        PLDM_U8 FwDevHostFuncOnFwUpdate:1;          /**< Firmware Device Host Functionality during Firmware Update.*/
        /**< Bit 2 = 0 Device host functionality is not reduced during Firmware Update.*/
        /**<       = 1 Device host functionality will be reduced, perhaps becoming inaccessible, during Firmware Update.*/
        PLDM_U8 FwDevPartialUpdates:1;              /**< Firmware Device Partial Updates.*/
        /**< Bit 3 = 0 Firmware Device cannot accept a partial update and all components present on the FD shall be updated.*/
        /**<       = 1 Firmware Device can support a partial update, whereby a package that contains a component image set that */
        /**<         is a subset of all components currently residing on the FD, can be transferred.*/
        PLDM_U8 FwDevUpdateModeRestriction:1;       /**< Firmware Device Update Mode Restrictions.*/
        /**< Bit 4 = 0 No host OS environment restriction for update mode.*/
        /**<       = 1 Firmware device unable to enter update mode if host OS environment is active.*/
        PLDM_U8 FwDevApplyStateFunctionality:1;     /**< Firmware Device apply state functionality.*/
        /**< Bit 5 = 0 Firmware Device will execute an operation during the APPLY state that will include migrating the new component image to */
        /**<        its final non-volatile storage destination.*/
        /**<       = 1 Firmware Device performs an ‘auto-apply’ during transfer phase and apply step will be completed immediately.*/
        PLDM_U8 FwDevDownGradeRestrictions:1;        /** Firmware Device Down grade Restrictions */
        /**< Bit 6 = 0 Firmware Device does not have downgrade restrictions which may prevent a component image from being downgraded */
        /**<       = 1 Firmware Device supports the downgrade restrictions ,If this bit is set to 1, then the value of bit[2] in CapabilitiesDuringUpdate */
        /**            of the component image will provide the information for the currently active image */
        PLDM_U8 Rsvd:1;                             /**< Bit 7 Reserved */
    }Bits;        /**< Bits Representation of Capabilities */
    PLDM_U8 Byte; /**< Byte Representation of Capabilities */
} *PTR_PLDMAPP_FW_UPDT_CAPB_DURING_UPDT, PLDMAPP_FW_UPDT_CAPB_DURING_UPDT;

/**
 * @brief PLDMAPP_FW_UPDT_TIME_ESTIMATES structure contains time estimates for PLDM firmware
 *        update module.
 *
 */
typedef struct _PLDMAPP_FW_UPDT_TIME_ESTIMATES
{
    PLDM_U16    EstTimeBeforeSendingRqstFwData; /**< Amount of time the FD requires to prepare before sending the first RequestFirmwareData command. Measured in seconds.*/
} *PTR_PLDMAPP_FW_UPDT_TIME_ESTIMATES, PLDMAPP_FW_UPDT_TIME_ESTIMATES;

/**
 * @brief PLDMAPP_FW_UPDT_ACTIVATION_METHOD structure contains methods of
 *        activating downloaded firmware image, firmware can choose to support more than one activation method.
 */
typedef union _PLDMAPP_FW_UPDT_ACTIVATION_METHOD
{
    struct {
        PLDM_U16    PldmAMAutomatic:1;          /**< Bit 0 If TRUE activation of image downloaded will be automatic.*/
        PLDM_U16    PldmAMSelfContActivation:1; /**< Bit 1 If TRUE activation of image downloaded will done by firmware itself on activation firmware command.*/
        PLDM_U16    PldmAMMediumSpecific:1;     /**< Bit 2 If TRUE activation of image downloaded will be medium specific.*/
        PLDM_U16    PldmAMSystemReboot:1;       /**< Bit 3 If TRUE activation of image downloaded will be on a reboot.*/
        PLDM_U16    PldmAMDcPowerCycle:1;       /**< Bit 4 If TRUE activation of image downloaded will be on a DC power cycle.*/
        PLDM_U16    PldmAMAcPowerCycle:1;       /**< Bit 5 If TRUE activation of image downloaded will be on a AC power cycle.*/
        PLDM_U16    Rsvd:10;                    /**< Bits 6 - 15 reserved */
    }Bits;                                      /**< Bits Representation */
    PLDM_U16 Word;                              /**< Activation Method Word */
} *PTR_PLDMAPP_FW_UPDT_ACTIVATION_METHOD, PLDMAPP_FW_UPDT_ACTIVATION_METHOD;

/**
 * @brief PLDMAPP_FW_UPDT_COMP_DETAILS structure contains details of each
 *        component that firmware device supports
 */
typedef struct _PLDMAPP_FW_UPDT_COMP_DETAILS
{
    PLDM_U16                            CompClassification;                                      /**< Component's classification*/
    PLDM_U16                            CompIdentifier;                                          /**< Component identifier*/
    PLDM_U8                             CompClassificationIndex;                                 /**< Componet's classification index*/
    PLDM_U8                             ActiveCompVerStrLength;                                  /**< Version Length of the active component image */
    PLDM_U8                             PendingCompVerStrLength;                                 /**< Version Length of the pending component image */
    PLDM_U8                             ActiveCompVerStr[PLDM_FW_UPDT_MAX_PKG_VER_LEN];          /**< version of active component image.*/
    PLDM_U8                             PendingCompVerStr[PLDM_FW_UPDT_MAX_PKG_VER_LEN];         /**< version of pending component image that is residing in non-volatile memory and not activated*/
    PLDM_U8                             ActiveCompRelDate[PLDM_COMP_BUILD_TIME_LEN_IN_ASCII];    /**< Release date of active component image in ASCII format.*/
    PLDM_U8                             PendingCompRelDate[PLDM_COMP_BUILD_TIME_LEN_IN_ASCII];   /**< Release date of pending component image in ASCII format.*/
    PLDMAPP_FW_UPDT_ACTIVATION_METHOD   CompActivationMethod;                                    /**< Component's activation method*/
    PLDM_U32                            ActiveComponentComparisonStamp;                          /**< Active Component comparision stamp */
    PLDM_U32                            PendComponentComparisonStamp;                            /**< Pend Component comparision stamp */
}*PTR_PLDMAPP_FW_UPDT_COMP_DETAILS, PLDMAPP_FW_UPDT_COMP_DETAILS;


/**
 * @brief PLDMAPP_FW_UPDT_FD_SUP_COMP_DETAILS structure contains details of each
 *        component that firmware device supports
 */
typedef struct _PLDMAPP_FW_UPDT_FD_SUP_COMP_DETAILS
{
    PLDM_U16    CompClassification;         /**< Component's classification */
    PLDM_U16    CompIdentifier;             /**< Component's identifier */
    PLDM_U8     CompClassificationIndex;    /**< Component's classification index */
    PLDM_U8     Reserved[3];                /**< Reserved */
 }*PTR_PLDMAPP_FW_UPDT_FD_SUP_COMP_DETAILS, PLDMAPP_FW_UPDT_FD_SUP_COMP_DETAILS;


/**
 * @brief   PLDMAPP_FW_UPDT_GET_FW_BUILD_DETAILS structure contains package versions
 *          component versions component and release date of package and component images.
 */
typedef struct _PLDMAPP_FW_UPDT_FW_BUILD_DETAILS
{
    PLDM_STR_TYPE_VAL                       CompVerAndDateStrType;                              /**< Component version string and date string type.*/
    PLDM_U8                                 ActiveCompSetVerStrLength;                          /**< Version Length of the active package */
    PLDM_U8                                 PendingCompSetVerStrLength;                         /**< Version Length of the pending package */
    PLDM_U8                                 DownGradeModeRestrictions:1;                        /**< Indicates any downgrade mode restrictions */
    PLDM_U8                                 Reserved:7;                                         /**< Reserved */
    PLDM_U8                                 NumActiveComponents;                                /**< Number of active components present in the firmware device */
    PLDM_U8                                 Reserved1[3];                                       /**< Reserved1 */
    PLDM_U8                                 ActiveCompSetVerStr[PLDM_FW_UPDT_MAX_PKG_VER_LEN];  /**< Version of active package */
    PLDM_U8                                 PendingCompSetVerStr[PLDM_FW_UPDT_MAX_PKG_VER_LEN]; /**< Version of pending package */
    PTR_PLDMAPP_FW_UPDT_COMP_DETAILS        PtrCompDetails;                                     /**< Details of all the active running components that FD supports*/
} *PTR_PLDMAPP_FW_UPDT_FW_BUILD_DETAILS, PLDMAPP_FW_UPDT_FW_BUILD_DETAILS;

/**
 * @brief   PLDM_FW_UPDT_REC_DESC PLDM Firmware Update Device Id record descriptor which
 *          encapsulates all the possible descriptor types supported by the firmware device
 *
 */
typedef struct _PLDM_FW_UPDT_REC_DESC
{
    PLDM_U16  DescriptorType;                                                      /**< PLDM FW UPDT Additional Descriptor type*/
    PLDM_U16  DescriptorDataLength;                                                /**< PLDM FW UPDT Additional Descriptor length*/
    union
    {
        PLDM_FW_UPDT_REC_DESC_DATA_GENERIC     GenericDescData;                     /**< PLDM FW UPDT Generic Descriptor Data */
        PLDM_FW_UPDT_PCI_VENDOR_ID_DESC_DATA   VendorIdDescData;                    /**< PLDM FW UPDT PCI Vendor Id descriptor Data */
        PLDM_FW_UPDT_PCI_DEVICE_ID_DESC_DATA   DevIdDescData;                       /**< PLDM FW UPDT PCI Device Id descriptor Data */
        PLDM_FW_UPDT_PCI_SUB_SYS_DEV_ID_DESC_DATA   SubSysDevIdDescData;            /**< PLDM FW UPDT PCI Sub System device Id descriptor Data */
        PLDM_FW_UPDT_PCI_SUB_SYS_VENDOR_ID_DESC_DATA   SubSysVendorIdDescData;      /**< PLDM FW UPDT PCI Sub System vendor Id Vendor Id descriptor Data */
        PLDM_FW_UPDT_PCI_REV_ID_DESC_DATA  RevIdDescData;                           /**< PLDM FW UPDT PCI Revision Id descriptor Data */
        PLDM_FW_UPDT_VDDI_DESC_DATA  VddiDescData;                                  /**< PLDM FW UPDT Vendor defined device identifier descriptor Data */
        /* Add new descriptor types here as and when supported */
    } u;                                                                            /**< Union to hold all types of descriptors */
} PLDM_FW_UPDT_REC_DESC, *PTR_PLDM_FW_UPDT_REC_DESC;

/**
 * @brief PLDMAPP_FW_UPDT_FD_DEVID_REC_DESC structure contains list of the record descriptors that are
 *        used to identify a Firmware Device(FD).
 */
typedef struct _PLDMAPP_FW_UPDT_FD_DEVID_REC_DESC
{
    PLDM_U8                                 DescriptorCount;   /**< PLDM FW UPDT Descriptor count */
    PLDM_U8                                 DescNum;           /**< PLDM FW UPDT Descriptor number */
    PLDM_FW_UPDT_REC_DESC                   Desc;              /**< PLDM FW UPDT Descriprors */
} *PTR_PLDMAPP_FW_UPDT_FD_DEVID_REC_DESC, PLDMAPP_FW_UPDT_FD_DEVID_REC_DESC;

/**
 * @brief PLDMAPP_FW_UPDT_IMG_DETAILS structure contains details of the image that's
 *        downloaded.
 */
typedef struct _PLDMAPP_FW_UPDT_IMG_DETAILS
{
    PLDM_U8 CompVerStrLength;                       /**< Length of image's component version string */
    PLDM_U8 CompVerStr[PLDM_FW_UPDT_MAX_PKG_VER_LEN];   /**< Image's component version string */
} *PTR_PLDMAPP_FW_UPDT_IMG_DETAILS, PLDMAPP_FW_UPDT_IMG_DETAILS;

/**
 * @brief PLDMAPP_FW_UPDT_COMP_FUNC structure contains details of each
 *        component and its functionality
 */
typedef struct _PLDMAPP_FW_UPDT_COMP_FUNC
{
    PLDM_U16    CompClassification;         /**< Component's classification*/
    PLDM_U16    CompIdentifier;             /**< Component identifier*/
    PLDM_U8     CompClassificationIndex;    /**< Componet's classification index*/
    PLDM_U64    CompNonFunctional;          /**< will be set to one if component is Non functional*/
} PLDMAPP_FW_UPDT_COMP_FUNC, *PTR_PLDMAPP_FW_UPDT_COMP_FUNC;

/**
 * @brief PLDMAPP_FW_UPDT_COMP_IMG_IDENT structure contains details of each
 *        component image received from UA
 */
typedef struct _PLDMAPP_FW_UPDT_COMP_IMG_IDENT
{
    PLDM_U16    CompClassification;         /**< Component's classification*/
    PLDM_U16    CompIdentifier;             /**< Component identifier*/
    PLDM_U8     CompClassificationIndex;    /**< Componet's classification index*/
} PLDMAPP_FW_UPDT_COMP_IMG_IDENT, *PTR_PLDMAPP_FW_UPDT_COMP_IMG_IDENT;

/**
 * @brief The PLDMAPP_FW_UPDT_OPCODE enumeration creates a definition
 *        for all possible command opcode that PLDM Firmware Update module
 *        can issue to Firmware.
 */
typedef enum _PLDMAPP_FW_UPDT_OPCODE
{
    /** Input:
     *      PLDMAPP_CMD_INFO.AppCmdType                       - PLDM_CMD_TYPE_FW_UPDT
     *      PLDMAPP_CMD_INFO.Opcode                           - PLDMAPP_FW_UPDT_GET_DEV_ID_RECORD_DESC
     *      PLDMAPP_CMD_INFO.PldmAppCmdRespBuf.BufAddress     - Pointer to @ref PTR_PLDMAPP_FW_UPDT_FD_DEVID_REC_DESC.
     *      PLDMAPP_CMD_INFO.PldmAppCmdOpcodeArgs.b[0]        - Descriptor number to be fetched from the platform
     *                                                          When this value is 0xFF , library expects the total supported descriptor count only
     *  Desc: @ref PLDMAPP_FW_UPDT_GET_DEV_ID_RECORD_DESC data copied to the PLDMAPP_CMD_INFO.PldmAppCmdRespBuf.BufAddress.
     *        Platform will give the descriptor data of the descriptor number provided as input.When the value in PldmAppCmdOpcodeArgs.b[0]
     *        is 0xFF, library expects only the total supported descriptor count
     *  Status: @ref PLDMAPP_FCS_SUCCESS
     *          @ref PLDMAPP_FCS_ERROR_NOT_READY
     *          @ref PLDMAPP_FCS_INVALID_PARAMETER
     *  @note Shim layer shall always return a value if it is ready (shim layer shall define a default value if actual data is not available at that moment).
     */
    PLDMAPP_FW_UPDT_GET_DEV_ID_RECORD_DESC                 = 0x0,

    /** Input:
     *      PLDMAPP_CMD_INFO.AppCmdType                       - PLDM_CMD_TYPE_FW_UPDT
     *      PLDMAPP_CMD_INFO.Opcode                           - PLDMAPP_FW_UPDT_GET_FW_BUILD_DETAILS
     *      PLDMAPP_CMD_INFO.PldmAppCmdRespBuf.BufAddress     - Pointer to @ref PLDMAPP_FW_UPDT_FW_BUILD_DETAILS.
     *      PLDMAPP_CMD_INFO.PldmAppCmdOpcodeArgs.w[0]        - Total number of components supported by the firmware(this is been provided as part of init params)
     *  Desc: @ref PLDMAPP_FW_UPDT_FW_BUILD_DETAILS data copied to the PLDMAPP_CMD_INFO.PldmAppCmdRespBuf.BufAddress.
     *  Status: @ref PLDMAPP_FCS_SUCCESS
     *          @ref PLDMAPP_FCS_ERROR_NOT_READY
     *  @note Shim layer shall always return a value if it is ready (shim layer shall define a default value if actual data is not available at that moment).
     */
    PLDMAPP_FW_UPDT_GET_FW_BUILD_DETAILS       = 0x1,

    /** Input:
     *      PLDMAPP_CMD_INFO.AppCmdType                       - PLDM_CMD_TYPE_FW_UPDT
     *      PLDMAPP_CMD_INFO.Opcode                           - PLDMAPP_FW_UPDT_GET_ACTIVATION_METHOD
     *      PLDMAPP_CMD_INFO.PldmAppCmdRespBuf.BufAddress     - Pointer to @ref PLDMAPP_FW_UPDT_ACTIVATION_METHOD.
     *  Desc: @ref PLDMAPP_FW_UPDT_ACTIVATION_METHOD data copied to the PLDMAPP_CMD_INFO.PldmAppCmdRespBuf.BufAddress.
     *  Status: @ref PLDMAPP_FCS_SUCCESS
     *          @ref PLDMAPP_FCS_ERROR_NOT_READY
     *  @note Shim layer shall always return a value if it is ready (shim layer shall define a default value if actual data is not available at that moment).
     */
    PLDMAPP_FW_UPDT_GET_ACTIVATION_METHOD      = 0x2,

    /** Input:
     *      PLDMAPP_CMD_INFO.AppCmdType                       - PLDM_CMD_TYPE_FW_UPDT
     *      PLDMAPP_CMD_INFO.Opcode                           - PLDMAPP_FW_UPDT_GET_FW_INFO
     *      PLDMAPP_CMD_INFO.PldmAppCmdRespBuf.BufAddress     - Pointer to @ref PLDMAPP_FW_UPDT_FW_INFO.
     *  Desc: @ref PLDMAPP_FW_UPDT_FW_INFO data copied to the PLDMAPP_CMD_INFO.PldmAppCmdRespBuf.BufAddress.
     *  Status: @ref PLDMAPP_FCS_SUCCESS
     *          @ref PLDMAPP_FCS_ERROR_NOT_READY
     *  @note Shim layer shall always return a value if it is ready (shim layer shall define a default value if actual data is not available at that moment).
     */
    PLDMAPP_FW_UPDT_GET_FW_INFO                = 0x3,

    /** Input:
     *      PLDMAPP_CMD_INFO.AppCmdType                     - PLDM_CMD_TYPE_FW_UPDT
     *      PLDMAPP_CMD_INFO.Opcode                         - PLDM_FW_UPDT_PREPARE
     *      PLDMAPP_CMD_INFO.PldmAppCmdOpcodeArgs.w[0]      - Size of image to be downloaded.
     *      PLDMAPP_CMD_INFO.PldmAppCmdReqBuf.BufSize       - Size of the data sent for identfication of the component image.
     *      PLDMAPP_CMD_INFO.PldmAppCmdReqBuf.BufAddress    - address of the buffer containing component image identity @ref PLDMAPP_FW_UPDT_COMP_IMG_IDENT
     *  Desc: Allows specific platform to be ready for incoming component image.
     *  Status: @ref PLDMAPP_FCS_SUCCESS
     *          @ref PLDMAPP_FCS_STAGE_BUFFER_ERROR
     *          @ref PLDMAPP_FCS_FLASH_ALREADY_OPEN
     *          @ref PLDMAPP_FCS_FLASH_ERROR
     */
    PLDMAPP_FW_UPDT_PREPARE                    = 0x4,

    /** Input:
     *      PLDMAPP_CMD_INFO.AppCmdType                   - PLDM_CMD_TYPE_FW_UPDT
     *      PLDMAPP_CMD_INFO.Opcode                       - PLDMAPP_FW_UPDT_DOWNLOAD
     *      PLDMAPP_CMD_INFO.PldmAppCmdReqBuf.BufSize     - Size of data in the buffer.
     *      PLDMAPP_CMD_INFO.PldmAppCmdOpcodeArgs.w[0]    - Data offset in the image.
     *      PLDMAPP_CMD_INFO.PldmAppCmdReqBuf.BufAddress  - address of the buffer containing portion of the image data
     *  Desc: User uses this opcode to sent FW image of specified size to platform. User may need to repeat
     *        this call to sent entire image.
     *  Status: @ref PLDMAPP_FCS_SUCCESS
     *          @ref PLDMAPP_FCS_IMAGE_BAD
     *          @ref PLDMAPP_FCS_IMAGE_VERSION_MISMATCH
     *          @ref PLDMAPP_FCS_FLASH_NOT_OPEN
     *          @ref PLDMAPP_FCS_FLASH_ERROR
     *          @ref PLDMAPP_FCS_INVALID_PARAMETER
     *          @ref PLDMAPP_FCS_RESET_REQUIRED
     *          @ref PLDMAPP_FCS_LPM_ERROR
     *          @ref PLDMAPP_FCS_TIMEOUT_ON_ACTION
     *          @ref PLDMAPP_FCS_GENERIC_ERROR
     *          @ref PLDMAPP_FCS_ABORT_TRANSFER
     */
    PLDMAPP_FW_UPDT_DOWNLOAD                   = 0x5,

    /** Input:
     *      PLDMAPP_CMD_INFO.AppCmdType                - PLDM_CMD_TYPE_FW_UPDT
     *      PLDMAPP_CMD_INFO.Opcode                    - PLDMAPP_FW_UPDT_IMAGE_VERIFY
     *  Desc: Performs validation check on the image that was received.
     *  Status:  @ref PLDMAPP_FCS_SUCCESS
     *           @ref PLDMAPP_FCS_IMAGE_VERSION_MISMATCH
     *           @ref PLDMAPP_FCS_IMAGE_BAD
     */
    PLDMAPP_FW_UPDT_IMAGE_VERIFY               = 0x6,

    /** Input:
     *      PLDMAPP_CMD_INFO.AppCmdType                - PLDM_CMD_TYPE_FW_UPDT
     *      PLDMAPP_CMD_INFO.Opcode                    - PLDMAPP_FW_UPDT_IMAGE_APPLY
     *  Desc: Transfer the image to the storage location where it resides.
     *  Status:  @ref PLDMAPP_FCS_SUCCESS
     *           @ref PLDMAPP_FCS_NO_IMAGE_TO_WORK_ON
     *           @ref PLDMAPP_FCS_IMAGE_BAD
     *           @ref PLDMAPP_FCS_FLASH_ERROR
     *           @ref PLDMAPP_FCS_FLASH_NOT_OPEN
     *           @ref PLDMAPP_FCS_IMAGE_WRITE_ERROR
     */
    PLDMAPP_FW_UPDT_IMAGE_APPLY                = 0x7,

    /** Input:
     *      PLDMAPP_CMD_INFO.AppCmdType                - PLDM_CMD_TYPE_FW_UPDT
     *      PLDMAPP_CMD_INFO.Opcode                    - PLDMAPP_FW_UPDT_CLOSE
     *  Desc: Indication to close previously started download procedure gracefully.
     *  Status: @ref PLDMAPP_FCS_SUCCESS
     *          @ref PLDMAPP_FCS_NO_IMAGE_TO_WORK_ON
     *          @ref PLDMAPP_FCS_FLASH_NOT_OPEN
     *  @note Firmware update module assumes that flash needs to be closed explicitly even on error cases, it’s up to shim layer to handle as platform might automatically close flash on errors
     */
    PLDMAPP_FW_UPDT_CLOSE                      = 0x8,

    /** Input:
     *      PLDMAPP_CMD_INFO.AppCmdType                - PLDM_CMD_TYPE_FW_UPDT
     *      PLDMAPP_CMD_INFO.Opcode                    - PLDMAPP_FW_UPDT_ACTIVATE
     *  Desc: Instruction to start self activation process
     *  Status: @ref PLDMAPP_FCS_SUCCESS
     *          @ref PLDMAPP_FCS_CANNOT_SELF_ACTIVATE
     */
    PLDMAPP_FW_UPDT_ACTIVATE                   = 0x9,

    /** Input:
     *      PLDMAPP_CMD_INFO.AppCmdType                     - PLDM_CMD_TYPE_FW_UPDT
     *      PLDMAPP_CMD_INFO.Opcode                         - PLDMAPP_FW_UPDT_CANCEL
     *      PLDMAPP_CMD_INFO.PldmAppCmdRespBuf.BufSize      - Size will be number of components times @ref PLDMAPP_FW_UPDT_COMP_FUNC.
     *      PLDMAPP_CMD_INFO.PldmAppCmdOpcodeArgs.b[0]      - Tells if the request for individual component or complete component set.
     *      PLDMAPP_CMD_INFO.PldmAppCmdOpcodeArgs.b[1]      - Total number of components supported by the firmware(this is been provided as part of init params)
     *      PLDMAPP_CMD_INFO.PldmAppCmdRespBuf.BufAddress   - address of the buffer where @ref PLDMAPP_FW_UPDT_COMP_FUNC for each component will be filled.
     *                                                        This data to be filled only when PLDMAPP_CMD_INFO.PldmAppCmdOpcodeArgs.b[0] is set to PLDM_FWUPDT_CANCEL_UPDATE
     *  Desc: Indication to abort previously started download procedure gracefully.
     *  Status: @ref PLDMAPP_FCS_SUCCESS
     *          @ref PLDMAPP_FCS_CANNOT_CANCEL
     *          @ref PLDMAPP_FCS_NOTHING_TO_CANCEL
     */
    PLDMAPP_FW_UPDT_CANCEL                     = 0xA,
    /** Input:
     *      PLDMAPP_CMD_INFO.AppCmdType                     - PLDM_CMD_TYPE_FW_UPDT
     *      PLDMAPP_CMD_INFO.Opcode                         - PLDMAPP_FW_UPDT_CANCEL_OFFLINE_ACTIVATION
     *  Desc: Instruction to cancel the offline activation to platform if there is an offline activation pending.
     *  Status: @ref PLDMAPP_FCS_SUCCESS
     *          @ref PLDMAPP_FCS_OFFLINE_ACT_NOT_PENDING
     *          @ref PLDMAPP_FCS_IMAGE_REPAIR_IN_PROGRESS
     *          @ref PLDMAPP_FCS_ERROR_NOT_READY
     */
    PLDMAPP_FW_UPDT_CANCEL_OFFLINE_ACTIVATION  = 0xB,

    /** Input:
     *      PLDMAPP_CMD_INFO.AppCmdType                       - PLDM_CMD_TYPE_FW_UPDT
     *      PLDMAPP_CMD_INFO.Opcode                           - PLDMAPP_FW_UPDT_GET_FD_SUPPORTED_COMP_DETAILS
     *      PLDMAPP_CMD_INFO.PldmAppCmdRespBuf.BufAddress     - Pointer to @ref PLDMAPP_FW_UPDT_FD_SUP_COMP_DETAILS.
     *      PLDMAPP_CMD_INFO.PldmAppCmdOpcodeArgs.w[0]        - Total number of components supported by the firmware(this is been provided as part of init params)
     *  Desc: @ref PLDMAPP_FW_UPDT_FD_SUP_COMP_DETAILS data copied to the PLDMAPP_CMD_INFO.PldmAppCmdRespBuf.BufAddress.
     *  Status: @ref PLDMAPP_FCS_SUCCESS
     *          @ref PLDMAPP_FCS_ERROR_NOT_READY
     *  @note Shim layer shall always return a value if it is ready (shim layer shall define a default value if actual data is not available at that moment).
     */
    PLDMAPP_FW_UPDT_GET_FD_SUPPORTED_COMP_DETAILS    = 0xC,
    /**
     *   Desc: Indicates end of Enum
     */
    PLDMAPP_FW_UPDT_OPCODE_COUNT
} PLDMAPP_FW_UPDT_OPCODE;

/** @} pldmAppFwApi */


/**
 * @addtogroup pldmModuelInit
 * @{
 */

#pragma pack(1)
/**
 * @brief The PLDM_FW_UPDT_MEMORY enumeration creates a definition for each
 *        memory block that needs to be allocated for PLDM FW UPDT module.
 *        These enumeration values are used as an index into the
 *        PLDM_FW_UPDT_MEM_REQUIRED.MemRequired and
 *        PLDM_FW_UPDATE_INIT_PARAMS.MemBaseAddr arrays to correlate the entries.
 */
typedef enum _PLDM_FW_UPDT_MEMORY
{
    PLDM_FW_UPDT_MEM_DWNLD_BUF,             /**< Buffer used to collect data received from UA before sending to platform*/
    PLDM_FW_UPDT_MEM_UPDATE_CTX,            /**< context of firmware update process*/
    PLDM_FW_UPDT_MEM_UPDATE_INFO,           /**< Information related to firmware update*/
    PLDM_FW_UPDT_MEM_REQ_MSG_FRAME,         /**< Request frame that will be maintained locally before passing it on to the base module*/
    PLDM_FW_UPDT_MEM_RESP_MSG_FRAME,        /**< Response frame that will be maintained locally before passing it on to the base module*/
    PLDM_FW_UPDT_MEM_UA_RESP_MSG_FRAME,     /**< Response frame from UA that will be maintained locally received from base module*/
    PLDM_FW_UPDT_MEM_FW_BUILD_DETAILS,      /**< Memory to store details of FD */
    PLDM_FW_UPDT_MEM_COMP_DETAILS,          /**< Memory to store details of each component that FD supports*/
    PLDM_FW_UPDT_MEM_COMP_DETAILS_FROM_UA,  /**< Memory to store details of the components received from UA*/
    PLDM_FW_UPDT_MEM_COMP_FUNC,             /**< PLDM FW UPDT index for memory to get component's functionality from shim layer*/
    PLDM_FW_UPDT_MEM_REQ_CONTEXT,           /**< request command info / context*/
    PLDM_FW_UPDT_MEM_UA_REQ_CONTEXT,        /**< context / info of request message sent from UA.*/
    PLDM_FW_UPDT_MEM_FD_SUP_COMP_DETAILS,   /**< Memory to store details of all the components that FD supports.*/
    PLDM_FW_UPDT_MEM_COUNT,                 /**< Indicates end of Enum */
} PLDM_FW_UPDT_MEMORY;

/**
 * @brief PLDM_FW_UPDT_INIT_PARAMS structure is used to pass in all initialization
 *        parameters to PLDM Fw update module.
 * @note All initialization parametrs for PLDM Fw update module need to pass in the
 *       pldmFwUpdtiInit() function during SOD.
 */
typedef struct _PLDM_FW_UPDT_INIT_PARAMS
{
    PLDM_U8                             NumFwDwnld;                             /**< Supported number of simultaneous Firmware download.*/
    PLDM_U8                             maxReqMsgsSupported;                    /**< PLDM FW UPDT maximum number of request messages supported */
    PLDM_U8                             maxUAReqMsgsSupported;                  /**< Maximum UA request message supported. 1-Inbound request message + 1-Cancel/CancelUpdate component command. As per current design, the acceptable value is only 2. */
    PLDM_U8                             DevDescCount;                           /**< PLDM FW UPDT Maximum number of device descriptors */
    PLDM_BOOL8                          allocMemSOD;                            /**< PLDM FW UPDT Do not allocate Memory during SOD.*/
    PLDM_U16                            NumComponents;                          /**< Number of components that firmware has*/
    PLDM_U32                            MaxDwnldSize;                           /**< Maximum image size that PLDM fw update module can send to Firmware in single command. */
    PLDM_U32                            mctpMsgSize;                            /**<  PLDM FW UPDT possible MCTP message size when platform does not specify size */

    PLDM_U32                            MemBaseAddr[PLDM_FW_UPDT_MEM_COUNT];    /**< An array of 32-bit addresses for the memory blocks allocated for the PLDM*/
                                                                                /**< Firmware Update module, based on the requirements provided in the call to*/
                                                                                /**< @ref pldmFwUpdtiMemReqGet(). The array is indexed by the PLDM_FW_UPDT_MEMORY*/
                                                                                /**< enumeration, and it has the PLDM_FW_UPDT_MEM_COUNT number of entries.  All*/
                                                                                /**< allocated memory blocks must be zero initialized before calling*/
                                                                                /**< @ref pldmFwUpdtiInit().*/
    PLDMAPP_FW_UPDT_CAPB_DURING_UPDT    CapbDuringUpdt;                         /**< Capabilities of firmware during firmware update*/
    PLDMAPP_FW_UPDT_TIME_ESTIMATES      TimeEsts;                               /**< Time estimates that firmware would need for a task*/
} PLDM_FW_UPDT_INIT_PARAMS, *PTR_PLDM_FW_UPDT_INIT_PARAMS;

/**
 * @brief The PLDM_FW_UPDT_MEM_REQUIRED structure contains an array of elements of
 *        type PLDM_MEM_REQUIRED_ENTRY that specifies the size and attributes
 *        of the memory blocks that the PLDM fw update module needs to allocate.
 *        The PLDM_FW_UPDT_MEMORY enumeration indexes this array, with the NumEntries
 *        field indicating the number of entries in the array.
 */
typedef struct _PLDM_FW_UPDT_MEM_REQUIRED
{
    PLDM_U32                numEntries;                         /**< Number of entries in the MemoryRequired array. */
    PLDM_MEM_REQUIRED_ENTRY MemRequired[PLDM_FW_UPDT_MEM_COUNT];    /**< An array of descriptions of memory blocks that the PLDM Fw update module*/
                                                                /**< must allocate. Each entry is of type PLDM_FW_UPDT_MEMORY. */
} PLDM_FW_UPDT_MEM_REQUIRED, *PTR_PLDM_FW_UPDT_MEM_REQUIRED;

/**
 * @brief      pldmFwUpdtiAppInfoGet() is an API for Firmware to get PLDM Firmware
 *             Update module specific information.
 * @details     Firmware will call this function at the start of the day to get
 *              PLDM Firmware Update module specific information like -
 *             - Pldm message type that the PLDM Application implements
 *              - Number of request messages that the PLDM Application can initiate
 *                at any point of time.
 *              - Number of request messages that the PLDM Application module needs
 *                to process at any point of time.
 *              - Maximum Pldm request message size that the PLDM Application
 *                can initiates.
 *              - Maximum Pldm response message size that the PLDM Application
 *                may need to prepare.
 * @param[out] PtrPldmAppInfo is a pointer to PLDM_APP_INFO that contains
 *             information specific to PLDM Application.
 * @note       Firmware needs to retrieve these information before it initializes
 *             PLDM base module and pass in these information to PLDM base module
 *             at module initialization time. PLDM base module will use these information
 *             to build basic infrastructure.
 * @retval     PLDM_STATUS_OK (PLDM_STATUS)
 * @retval     PLDM_STATUS_ERROR (PLDM_STATUS)
 */
PLDM_STATUS pldmFwUpdtiAppInfoGet(PTR_PLDM_APP_INFO PtrPldmAppInfo);


#pragma pack()


/**
 * @brief       This is an API for firmware to know about memory requirements of PLDM Firmware
 *              Update module.
 *
 * @details     This function informs the Firmware about memory requirements of
 *              PLDM FW UPDT module. It uses the initialization parameters passed
 *              in (PtrPldmFwUpdtInitParams) to calculate the total size of each required
 *              memory block and passes it to the Firmware in PtrPldmMemReq
 *              (@ref PLDM_FW_UPDT_MEM_REQUIRED). If Firmware can not allocates required
 *              memory, then it will call this function again with different initialization
 *              parameters.
 * @param[in]   PtrPldmFwUpdtInitParams is pointer to @ref PLDM_FW_UPDT_INIT_PARAMS structure
 *              that contains all initialization parameters for PLDM Firmware Update module.
 * @param[out]  PtrPldmFwUpdtMemReq is pointer to @ref PLDM_FW_UPDT_MEM_REQUIRED structure
 *              that contains an array of elements that details the size and attributes of the
 *              various memory blocks that the Firmware needs to allocate.
 *
 * @retval      PLDM_STATUS_OK (PLDM_STATUS)
 * @retval      PLDM_STATUS_INVALID_PARAM (PLDM_STATUS)
 */

PLDM_STATUS pldmFwUpdtiMemReqGet(PTR_PLDM_FW_UPDT_INIT_PARAMS PtrPldmFwUpdtInitParams,
                          PTR_PLDM_FW_UPDT_MEM_REQUIRED PtrPldmFwUpdtMemReq);

/**
 * @brief     pldmFwUpdtiInit() is an API for Firmware to Initialize the PLDM
 *            Firmware Update module and brings it to operational state.
 * @details   This function setups all required infrastructure for PLDM Firmware Update module.
 * @note      Firmware should calls this function to initialize PLDM Firmware Update module
 *            before it starts accepting any MCTP messages.
 * @param[in] PtrPldmFwUpdtInitParams is a pointer to @ref PLDM_FW_UPDT_INIT_PARAMS
 *            structure that contains all initialization parameters of PLDM Firmware
 *            Update module, an array of base addresses. The array of base addresses
 *            are for the memory blocks requested in the @ref PLDM_FW_UPDT_MEM_REQUIRED
 *            structure. It is indexed by the same PLDM_FW_UPDT_MEMORY enumeration.
 * @retval    PLDM_STATUS_OK (PLDM_STATUS)
 * @retval    PLDM_STATUS_INIT_MODULE_FAILED (PLDM_STATUS)
 */
PLDM_STATUS pldmFwUpdtiInit(PTR_PLDM_FW_UPDT_INIT_PARAMS PtrPldmFwUpdtInitParams);

/**
 * @brief      pldmFwUpdateiFwInterfaceReg() is an API for Firmware
 *             to register PLDMAPP_FIRMWARE_INTERFACE with PLDM
 *             Firmware update module.
 * @details    Firmware will register PLDMAPP_FIRMWARE_INTERFACE
 *             with PLDM Firmware update module at the start of the
 *             day (at SOD) using this function.
 * @param[in]  PtrPldmAppFwInterface is pointer to PLDMAPP_FIRMWARE_INTERFACE
 *             structure that contains all function pointers that
 *             PLDM Firmware update module will use to communicate with Firmware.
 * @retval     PLDM_STATUS_OK (PLDM_STATUS)
 * @retval     PLDM_STATUS_MODULE_NOT_OPERATIONAL_STATE (PLDM_STATUS)
 */
PLDM_STATUS pldmFwUpdtiFwInterfaceReg(PTR_PLDMAPP_FIRMWARE_INTERFACE PtrPldmAppFwInterface);

/**
 * @brief      pldmFwUpdtiActivateCompPostHandle() function is an API for Shim to post the status of
 *             the Online Firmware Activation.
 *
 * @param[in]  PldmAppCmdStatus        Activation completion status returned by shim layer PLDMAPP_CMD_STATUS
 * @param[out] PtrActivationRespSts    Activation response send completion status
 *
 */
void pldmFwUpdtiActivateCompPostHandle(PLDMAPP_CMD_STATUS PldmAppCmdStatus, PPLDM_U8 *PtrActivationRespSts);

/** @} pldmModuelInit */


#endif //_PLDM_FW_UPDT_API_H
