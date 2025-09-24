/**
 * @file pldmiSpec.h
 *
 * @brief Interface definitions that are defined in
 *        various PLDM base Specification.
 *
 * @details This file contains various definitions used in all PLDM modules.
 *          These definitions are used to described data structures,
 *          enumerations that are defined in various PLDM Base Specification.
 *
 * @copyright Copyright 2019-2024 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _PLDM_SPEC_H
#define _PLDM_SPEC_H

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

#define PLDM_MAX_APP_VERSIONS                  3       /**< Maximum number of PLDM Type specification versions supported by each PLDM Application.*/
#define PLDM_SUPPORTED_COMMANDS_BITFIELD_SIZE  32      /**< Pldm supported commands bitfield size in bytes,up to 256 commands supported for the specified PLDM Type */
#define TRANSFER_OP_FLAG                       PLDM_U8 /**< Definition of TRANSFER_OP_FLAG */

#define PLDM_HEADER_VERSION                    0x00    /**< PLDM Header Version refer DMTF spec DSP0240_1.0.0 */

#define PLDM_VERSION_MAJOR_ONE            0xF1    /**< PLDM Base Major version number Refer DMTF spec DSP0240_1.0.0 */
#define PLDM_VERSION_MINOR_ZERO           0xF0    /**< PLDM Base Minor version number Refer DMTF spec DSP0240_1.0.0*/
#define PLDM_VERSION_UPDATE_ZERO          0xF0    /**< PLDM Base Update version number Refer DMTF spec DSP0240_1.0.0*/
#define PLDM_VERSION_ALPHA_ZERO           0x00    /**< PLDM Base Alpha version number Refer DMTF spec DSP0240_1.0.0*/

/** Additional Error status specific to GetPldmVersion as per DSP0240_1.0.0.
 *  All other generic  status are defined in enum @ref PLDM_COMPLETION_CODE */
#define INVALID_DATA_TRANSFER_HANDLE            0x80

/** Additional Error status specific to GetPldmVersion as per DSP0240_1.0.0.
 *  All other generic  status are defined in enum @ref PLDM_COMPLETION_CODE */
#define INVALID_TRANSFER_OPERATION_FLAG         0x81

/** Additional Error status specific to GetPLDMCommands and GetPldmVersion as per DSP0240_1.0.0.
 *  All other generic  status are defined in enum @ref PLDM_COMPLETION_CODE */
#define INVALID_PLDM_TYPE_IN_REQUEST_DATA       0x83

/** Additional Error status specific to GetPLDMCommands as per DSP0240_1.0.0.
 *  All other generic  status are defined in enum @ref PLDM_COMPLETION_CODE */
#define INVALID_PLDM_VERSION_IN_REQUEST_DATA    0x84

/*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */

#pragma pack(1)

/**
 * @brief PLDM_COMPLETION_CODE enum defines generic PLDM
 *        Completion Codes - Refer DMTF spec DSP0240_1.0.0
 */
enum _PLDM_COMPLETION_CODE
{
    PLDM_COMPLETION_CODE_SUCCESS               = 0x00,     /**< PLDM command completed successfully */
    PLDM_COMPLETION_CODE_ERROR                 = 0x01,     /**< Generic failure to indicate error, should*/
                                                           /**< not be used when more specific error applies */
    PLDM_COMPLETION_CODE_ERROR_INVALID_DATA    = 0x02,     /**< The PLDM request msg payload contains an invalid*/
                                                           /**< data or an illegal parameter value.*/
    PLDM_COMPLETION_CODE_ERROR_INVALID_LENGTH  = 0x03,     /**< The PLDM request message length is invalid.*/
    PLDM_COMPLETION_CODE_ERROR_NOT_READY       = 0x04,     /**< The Receiver is in a transient state where it is*/
                                                           /**< not ready to process the corresponding PLDM command.*/
    PLDM_COMPLETION_CODE_ERROR_UNSUPPORTED_CMD = 0x05,     /**< The command field in the PLDM request message is*/
                                                           /**< unspecified or not supported for this PLDM Type.*/
    PLDM_COMPLETION_CODE_INVALID_PLDM_TYPE     = 0x20,     /**< The PLDM Type field value in the PLDM request*/
                                                           /**< message is invalid or unsupported.*/
};

/** Definition of PLDM_COMPLETION_CODE */
typedef PLDM_U8 PLDM_COMPLETION_CODE;

/**
 * @brief TRANSFER_FLAG defines valid TransferFlag values.
 */
typedef enum _TRANSFER_FLAG
{
    TRANSFER_RESP_START         = 0x01, /**< This is the transfer flag that indicates start of the transfer the response represents*/
    TRANSFER_RESP_MIDDLE        = 0x02, /**< This is the transfer flag that indicates middle of the transfer the response represents*/
    TRANSFER_RESP_END           = 0x04, /**< This is the transfer flag that indicates end of the transfer the response represents*/
    TRANSFER_RESP_START_AND_END = 0x05  /**< This is the transfer flag that indicates start and end of the transfer the response represents*/
} TRANSFER_FLAG;

/**
 * @brief TRANSFER_OPERATION_FLAG defines valid TransferOperationFlag values.
 */
typedef enum _TRANSFER_OPERATION_FLAG
{
    GET_NEXT_PART               = 0x00,  /**< This is the transfer operation flag that indicates next transfer the response represents */
    GET_FIRST_PART              = 0x01,  /**< This is the transfer operation flag that indicates first transfer the response represents */
} TRANSFER_OPERATION_FLAG;

/**
 *  @brief PLDM_HDR generic PLDM Message Structure - Refer DMTF spec DSP0240_1.0.0
 */
typedef struct _PLDM_HDR
{
    PLDM_U8  InstanceId:5;           /**< Used to match up a particular instance of a PLDM response message with the corresponding instance of PLDM request message */
    PLDM_U8  Rsvd:1;                 /**< Reserved as per PLDM Base specification.*/
    PLDM_U8  DataGramBit:1;          /**< Used to indicate whether the Instance ID field is being used for tracking and matching requests and responses */
    PLDM_U8  RequestBit:1;           /**< Used to help differentiate between PLDM request messages and other PLDM messages.*/
    PLDM_U8  PldmType:6;             /**< Used to identify PLDM that is being used in the control or data transfer carried out using this PLDM message */
    PLDM_U8  HdrVersion:2;           /**< The Header Version field identifies the header format.*/
} PLDM_HDR, *PTR_PLDM_HDR;

/**
 * @brief The union PLDMAPP_HDR defines PLDM application specific header
 */
typedef union PLDMAPP_HDR
{
     PLDM_U8   PldmAppCmdCode;         /**< PLDM application command code */
} PLDMAPP_HDR, * PTR_PLDMAPP_HDR;

/**
 * @brief PLDM_VER32 defines VER32 pldm data type - A thirty-two-bit encoding of a version number
 */
typedef struct _PLDM_VER32
{
    PLDM_U8  Alpha;     /**< Alpha component.*/
    PLDM_U8  Update;    /**< Update component.*/
    PLDM_U8  Minor;     /**< Minor version.*/
    PLDM_U8  Major;     /**< Major Version.*/
} PLDM_VER32, *PTR_PLDM_VER32;


/**
 * @brief PLDM_VERSION defines Message format of GetPLDMVersion PLDM Discovery command.
 */
typedef struct _PLDM_VERSION
{
    PLDM_VER32  Ver32[PLDM_MAX_APP_VERSIONS + 1];     /**< Maximum number of PLDM Type specification versions supported  + Crc*/
} PLDM_VERSION, *PTR_PLDM_VERSION;

/**
 *@brief PLDM Messaging Discovery Command Codes - Refer DMTF spec DSP0240_1.0.0
 */
typedef enum _PLDM_DISCOVERY_CMDS
{
    PLDM_DISCOVERY_SETTID_CMD          = 0x01, /**< PLDM Messaging Discovery Command Code for set tid. */
    PLDM_DISCOVERY_GETTID_CMD          = 0x02, /**< PLDM Messaging Discovery Command Code for get tid. */
    PLDM_DISCOVERY_GETPLDM_VERSION_CMD = 0x03, /**< PLDM Messaging Discovery Command Code for get PLDM version.*/
    PLDM_DISCOVERY_GETPLDMTYPES_CMD    = 0x04, /**< PLDM Messaging Discovery Command Code for get PLDM types. */
    PLDM_DISCOVERY_GETPLDMCMDS_CMD     = 0x05, /**< PLDM Messaging Discovery Command Code for get supported PLDM commands.*/
    PLDM_DISCOVERY_CMD_COUNT,
} PLDM_DISCOVERY_CMDS;

/**
 * @brief PLDM_GEN_RESP_MSG defines message format of PLDM Discovery command that
 *        doesn't have any payload. Data structure doesn't contain PLDM header and
 *        PLDM Types.
 */
typedef struct _PLDM_GEN_RESP_MSG
{
    PLDM_COMPLETION_CODE CompletionCode;   /**< Value from PLDM_COMPLETION_CODE */
} PLDM_GEN_RESP_MSG, *PTR_PLDM_GEN_RESP_MSG;


/**
 * @brief PLDM_SETTID_MSG defines message format of SetTid PLDM Discovery command.
 *        Data structure doesn't contain PLDM header and PLDM Types.
 */
typedef union _PLDM_SETTID_MSG
{
    struct
    {
        PLDM_U8  TerminusID;             /**< Identifier of a PLDM terminus; 0x00, 0xFF reserved values.*/
    } RqstData;                          /**< Request data*/

    struct
    {
        PLDM_COMPLETION_CODE CompletionCode;  /**< Completion code; @ref PLDM_COMPLETION_CODE.*/
    } RespData;                               /**< Response data*/

} PLDM_SETTID_MSG, *PTR_PLDM_SETTID_MSG;

/**
 * @brief PLDM_GETTID_MSG defines message format of GetTID
 *        PLDM Discovery command - Only Response Data.
 *        Data structure doesn't contain PLDM header and
 *        PLDM Types.*/
typedef struct _PLDM_GETTID_MSG
{
    struct
    {
        PLDM_COMPLETION_CODE    CompletionCode;    /**< Completion code; @ref PLDM_COMPLETION_CODE.*/
        PLDM_U8                 TerminusId;        /**< Identifier of a PLDM terminus; 0x00, 0xFF reserved values.*/
    } RespData;                                    /**< Response data*/

} PLDM_GETTID_MSG, *PTR_PLDM_GETTID_MSG;

/**
 * @brief PLDM_GET_VERSION_MSG defines message format for GetPLDMVersion
 *        PLDM Control and discovery command. Data structure doesn't contain
 *        PLDM header and PLDM Types.
 */
typedef union _PLDM_GET_VERSION_MSG
{
    struct
    {
        PLDM_U32         DataTransferHandle; /**< Handle that is used to identify PLDM version data transfer. */
        TRANSFER_OP_FLAG TransferOpFlag;     /**< Indicates whether this is the start of the transfer. */
        PLDM_U8          PldmType;           /**< PLDM type whose version is requested. */
    } RqstData;                              /**< Request data*/

    struct
    {
        PLDM_COMPLETION_CODE    CompletionCode;             /**< Value from OOB_PLDM_COMPLETION_CODE. */
        PLDM_U32                NextDataTransferHandle;     /**< This is used to identify the next portion PLDM version data transfer. */
        TRANSFER_OP_FLAG        TransferFlag;               /**< Value from TRANSFER_FLAG. */
        PLDM_VERSION            Data;                       /**< Variable length, refer PLDM_VERSION. */
    } RespData;                                             /**< Response data*/

} PLDM_GET_VERSION_MSG, *PTR_PLDM_GET_VERSION_MSG;

/**
 * @brief PLDM_GET_PLDMTYPES_MSG defines message format of
 *        GetPLDMTypes of PLDM Discovery command. Data structure
 *        doesn't contain PLDM header and PLDM Types.
 */
typedef union _PLDM_GET_PLDMTYPES_MSG
{
    struct
    {
        PLDM_COMPLETION_CODE    CompletionCode;   /**< Value from OOB_PLDM_COMPLETION_CODE */
        PLDM_U8                 PldmTypes[8];     /**< Each bit represents whether PLDM type is*/
                                                  /**< supported or not, 1 - supported, 0 - unsupported */
    } RespData;                                   /**< Request data*/

} PLDM_GET_PLDMTYPES_MSG, *PTR_PLDM_GET_PLDMTYPES_MSG;

/**
 * @brief PLDM_GET_PLDM_COMMANDS_MSG defines message format of
 *        GetPLDMCommands of PLDM Discovery command. Data structure
 *        doesn't contain PLDM header and PLDM Types.
 */
typedef union _PLDM_GET_PLDM_COMMANDS_MSG
{
    struct
    {
        PLDM_U8    PldmType;        /**<PLDM types */
        PLDM_VER32 PldmVer32;       /**< Version for the specified PLDM Type */
    } RqstData;                     /**< Request data*/

    struct
    {
        PLDM_COMPLETION_CODE    CompletionCode;                                        /**< Value from OOB_PLDM_COMPLETION_CODE */
        PLDM_U8                 PldmCommands[PLDM_SUPPORTED_COMMANDS_BITFIELD_SIZE];   /**< For our current implementation U64 is enough, */
                                                                                       /**< if required it needs to be split properly */
    } RespData;                                                                        /**< Response data*/

} PLDM_GET_PLDM_COMMANDS_MSG, *PTR_PLDM_GET_PLDM_COMMANDS_MSG;

#pragma pack()

#endif //_PLDM_SPEC_H
