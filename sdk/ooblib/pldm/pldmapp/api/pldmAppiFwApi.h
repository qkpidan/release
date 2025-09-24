/**
 * @file pldmAppiFwApi.h
 *
 * @brief Interfaces between PLDM Applications and Firmware
 *
 * @details This file contains interfaces and data structures between any
 *          PLDM application module like PLDM Fw Update, PLDM Monitor and
 *          Control, RDE etc and Firmware.
 *
 * @copyright Copyright 2019-2020 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _PLDM_APP_FW_API_H
#define _PLDM_APP_FW_API_H

/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */

/**
 * @defgroup pldmAppFwApi Interfaces Between PLDM Applications and Firmware.
 * @brief Definitions for interfaces and data structures between any PLDM
 *        applications like PLDM Fw Update, PLDM Monitor and Control, RDE etc and
 *        Firmware.
 * @{
 **/

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

/*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */
/** Defines the status type for PLDM Application command.*/
typedef PLDM_U32 PLDMAPP_CMD_STATUS;

/** Defines the status type for PLDM Application. */
typedef PLDM_U32 PLDM_APP_STATUS;

#pragma pack(1)

/**
 * @brief The structure PLDMAPP_COMMON_MSG defines generic PLDM message that any PLDM application
 *        will be interested for
 */
typedef struct PLDMAPP_COMMON_MSG
{
    PLDMAPP_HDR     PldmAppHdr;                 /**< PLDM app header defined as @ref PLDMAPP_HDR.*/
    PLDM_U8         PldmAppData[1];             /**< PLDM application data - variable length */
} PLDMAPP_COMMON_MSG, * PTR_PLDMAPP_COMMON_MSG;

/**
 * @brief Defines the values of the PLDM app command type used in @ref PLDMAPP_CMD_INFO.
 */
typedef enum _PLDMAPP_CMD_TYPE
{
    PLDMAPP_CMD_TYPE_DISC_CTRL    = 0,  /**< App command type for Ctrl and Disc. */
    PLDMAPP_CMD_TYPE_SMBIOS       = 1,  /**< App command type for SMBIOS. */
    PLDMAPP_CMD_TYPE_MONITOR_CTRL = 2,  /**< App command type for platform monitoring and Ctrl. */
    PLDMAPP_CMD_TYPE_BIOS_CONFIG  = 3,  /**< App command type for Bios ctrl and configuration. */
    PLDMAPP_CMD_TYPE_FRUL         = 4,  /**< App command type for FRU data transfer. */
    PLDMAPP_CMD_TYPE_FW_UPDT      = 5,  /**< App command type for fw update. */
    PLDMAPP_CMD_TYPE_RDE          = 6,  /**< App command type for RDE. */
    PLDMAPP_CMD_COUNT
} PLDMAPP_CMD_TYPE;
/**
 * @brief PLDMAPP_BUFFER defines buffer type used in @ref PLDMAPP_CMD_INFO
 */
typedef struct _PLDMAPP_BUFFER
{
    PLDM_U32    BufSize;       /**< BufSize is the length of the buffer pointed by BufAddress in bytes. */
    void       *BufAddress;    /**< BufAddress */
} PLDMAPP_BUFFER, *PTR_PLDMAPP_BUFFER;

/**
 * @brief     PLDMAPP_CMD_INFO defines the command structure that PLDM applications
 *            will use to communication with the Firmware.
 * @details   PLDMAPP_CMD_INFO structure will have following important fields -
 *            - PLDM application command type telling which application has initiated the command.
 *            - PLDM application command opcode which tells which command for an application.
 *            - Arguments for the Command opcodes
 *            - Request buffer in which the request data will be passed
 *            - Response buffer in which the response data should be returned back.
 */
typedef struct  _PLDMAPP_CMD_INFO
{
    PLDMAPP_CMD_TYPE    PldmAppCmdType;         /**< PLDM application command as defined in @ref PLDMAPP_CMD_TYPE */
    PLDM_U32            PldmAppCmdOpcode;       /**< Opcode defined per pldmAppCmdType */

    /** Arguments for the PldmAppCmdOpcode */
    union
    {
        PLDM_U8      b[8];  /**< PLDM_U8  access to PldmAppCmdOpcodeArgs */
        PLDM_U16     s[4];  /**< PLDM_U16 access to PldmAppCmdOpcodeArgs */
        PLDM_U32     w[2];  /**< PLDM_U32 access to PldmAppCmdOpcodeArgs */
    } PldmAppCmdOpcodeArgs;
    /** The following buffers are allocated by the initiator of the command */
    PLDMAPP_BUFFER      PldmAppCmdReqBuf;       /**< Defines the request buffer based on PldmAppCmdType and PldmAppCmdOpcode */
    PLDMAPP_BUFFER      PldmAppCmdRespBuf;      /**< Defines the response buffer based on PldmAppCmdType and PldmAppCmdOpcode */
} PLDMAPP_CMD_INFO, *PTR_PLDMAPP_CMD_INFO;


/**
 * @brief     Function pointer of type PLDMAPP_CMD_PROCESS_CALLBACK is used by
 *            ctrl Fw to send the response of any App cmd (APP_CMD_INFO).
 *
 * @details   PLDM Application will pass in a function pointer of type
 *            @ref PLDMAPP_CMD_PROCESS_CALLBACK while it forward a PLDM APP
 *            command to Firmware using a function of type
 *            @ref PLDMAPP_CMD_PROCESS_FUNC. Firmware needs to call back
 *            the function once the command processing is done.
 * @param[in] PldmAppCmdProcessCbArg is the parameter that will be used by
 *            PLDM Application.
 * @param[in] PldmAppCmdStatus is the status of PLDMAPP command. Value will
 *            be specific to PLDM Application.
 */
typedef void (* PLDMAPP_CMD_PROCESS_CALLBACK) (PLDM_U32 PldmAppCmdProcessCbArg,
                                               PLDMAPP_CMD_STATUS PldmAppCmdStatus);
/**
 * @brief      Function pointer of type @ref PLDMAPP_CMD_PROCESS_FUNC is used to forward PLDM
 *             application command to the Firmware.
 *
 * @details    Firmware needs to register an implementation of this function for each PLDM
 *             application that it wants to use during Start Of the Day (SOD) using
 *             pldmAppiFwInterfaceReg() function.
 *
 * @param[in]  PtrPldmAppCmdInfo is pointer to the PLDM application command information that
 *             needs to be processed.
 * @param[in]  FPtrPldmAppCmdProcessCb is the function pointer of type
 *             @ref PLDMAPP_CMD_PROCESS_CALLBACK. Firmware needs to call back this function once the
 *             command processing is done.
 * @param[in]  PldmAppCmdProcessCbArg is the parameter that needs to be used with
 *             call back function (FPtrPldmAppMsgProcessCb) function.
 * @param[out] PtrPldmAppCmdCompletionTime returns the estimated time in Seconds that Firmware
 *             will take to process the Pldm app command. This field is valid only when the return
 *             status is PLDM_STATUS_PROCESSING (@ref PLDM_STATUS).
 * @retval     PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval     PLDM_STATUS_PROCESSING (@ref PLDM_STATUS)
 * @retval     PLDM_STATUS_INVALID_CMD_OPCODE (@ref PLDM_STATUS)
 * @retval     PLDM_STATUS_ERROR (@ref PLDM_STATUS)
 * @retval     PLDM_STATUS_INVALID_PARAMETER (@ref PLDM_STATUS)
 *
 * @note       The FPtrPldmAppMsgProcessCb function will not be provided if the API needs to execute
 *              synchronously.
 */
typedef PLDM_STATUS (* PLDMAPP_CMD_PROCESS_FUNC) (PLDMAPP_CMD_INFO *PtrPldmAppCmdInfo,
                       PLDMAPP_CMD_PROCESS_CALLBACK FPtrPldmAppCmdProcessCb, PLDM_U32 PldmAppCmdProcessCbArg,
                       PLDM_U32 *PtrPldmAppCmdCompletionTime);

/**
 * @brief PLDMAPP_FIRMWARE_INTERFACE structure contains all the function pointers
 *        PLDM application module needs for communication with Firmware.
 *        Firmware should register all required function pointers with
 *        PLDM applications at start of the day (SOD) using pldmAppiFwInterfaceReg()
 *        function.
 * @note  This approach helps in keeping the PLDMAPP Firmware interface common
 *        for all PLDM Applications. The structure is designed to keep all
 *        function pointers that is used by PLDM Application module to communicate
 *        with Firmware. Additional functions, that need to be added
 *        in future based on requirement, Should be added in this structure
 */
typedef struct _PLDMAPP_FIRMWARE_INTERFACE
{
    PLDMAPP_CMD_PROCESS_FUNC    FPtrPldmAppCmdProcessFunc;      /**< This function is used to forward PLDM App Command to the Firmware */
} PLDMAPP_FIRMWARE_INTERFACE, *PTR_PLDMAPP_FIRMWARE_INTERFACE;

#pragma pack()

/** @} pldmAppFwApi*/
#endif //_PLDM_APP_FW_API_H
