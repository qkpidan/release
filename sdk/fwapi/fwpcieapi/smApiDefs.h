/**************************************************************************************
 *                                                                                    *
 *  @copyright (c) 2019-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.              *
 *                                                                                    *
 **************************************************************************************
 *
 *        @file  :  smApiDefs.h
 *        @brief :  System Manager API Definitions
 *     Programmer:  Pavan Uppu
 *  Creation Date:  January 15, 2019
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  10/29/24  SZ   DCSG01806000: Add SMAPI command SMAPI_CMD_GET_SUPPORTED_CMD
 *  10/21/24  GH   DCSG01816004: Add SMAPI_CMD_GET_PORT_PERF_CNTRS_V2
 *  10/07/24  RW   DCSG01810993: Add SMAPI command SMAPI_CMD_RW_BUFF_ACCESS_V2
 *  09/24/24  RW   DCSG01793591: Add SMAPI command to setup new LTSSM monitoring
 *  09/20/24  SM   DCSG01799212: Add SMAPI command SMAPI_CMD_GET_PORT_ATTR_V2
 *  09/19/24  SM   DCSG01799761: Add SMAPI command SMAPI_CMD_GET_HOST_INFO_V2
 *  09/18/24  SM   DCSG01799398: Add SMAPI command SMAPI_CMD_GET_DEST_ID
 *  09/18/24  SM   DCSG01799696: New SMAPI OpCode for SMAPI_CMD_GET_SW_MODE_V2 and SMAPI_CMD_GET_SW_TEMP_V2
 *  09/18/24  SM   DCSG01799374: Add a new SMAPI command SMAPI_CMD_GET_GPIO_SPARE_STATE_V2
 *  09/18/24  SM   DCSG01799198: Add new SMAPI command SMAPI_CMD_REQ_GET_LANE_INFO_V2
 *  09/16/24  PK   DCSG01798535: Added timezone to SMAPI_SET_SWITCH_TIME_REQ
 *  09/16/24  SM   DCSG01797881: Add new SMAPI command SMAPI_CMD_GET_SW_ATTR_V2 and SMAPI_CMD_GET_DS_PORT_DEV_DATA_V2
 *  09/16/24  SM   DCSG01797897: Add new SMAPI command SMAPI_CMD_GET_SW_MFG_INFO_V2
 *  09/04/24  SM   DCSG01775996: Add SMAPI command to setup performance monitoring
 *  09/04/24  SM   DCSG01775954: Add SMAPI to support History buffer
 *  08/26/24  SM   DCSG01766427: Add SMAPI to Control PEX Tag Scoreboard
 *  08/26/24  SM   DCSG01775522: The structure declarations of NewTimeStamp in SMAPI_SET_SWITCH_TIME_REQ not consistent - Fix it
 *  08/26/24  SM   DCSG01774438: Added SMAPI to collect secure debug information
 *  08/12/24  SM   DCSG01771540: Added SerDes information get feature
 *  08/14/24  SM   DCSG01771641: Change the name of some field from Port to Lane as appropriate
 *  08/05/24  SM   DCSG01771313: Added command to control diagnostic port link down on certain error conditions
 *  08/05/24  SM   DCSG01771245: Added command to handle near and far end credit
 *  08/08/24  SM   DCSG01773049: Making the enum declarations of SMAPI_HEALTH_CFG_OPTION consistent
 *  08/05/24  SM   DCSG01771337: SMAPI for requesting switch instance id
 *  07/09/24  SB   DCSG01729168: Added new structures, enums and command to configure and read NP TLP round trip time
 *  07/09/24  KS   DCSG01743932: Add data structures for SMAPI SetSwitchTime
 *  07/01/24  RW   DCSG01743734: Added new structs and enums for smApiSetHealthCfgPage and smApiGetHealthCfgPage
 *  07/01/24  SM   DCSG01753483: PCI configuration access to switch endpoints
 *  06/19/24  SM   DCSG01743988: New coredump on error features
 *  05/25/24  SM   DCSG01725402: Change the order of high32 and low32 fields in 64-bit structures
 *  05/14/24  SM   DCSG01713742: Get EP link speed capability and get the LTSSM trigger condition as a user parameter
 *  05/13/24  SM   DCSG01714191: Added new structures and enums for error injection support
 *  04/17/24  SS   DCSG01669102: Add SMAPI module changes for newly added SMAPIs
 *  08/17/23  SM   TBD         : Update the declarations to use it as a common API
 *  08/17/23  PHS  DCSG01501773: PEX89000: Separate Switch Management API files from PcieMgr Module.
 *  08/07/23  SYI  DCSG01541472: CSET DCSG01532070: Add structure for Address Trap enhanced command
 *  05/30/23  ASV  DCSG01448958: Added new data structures for Generic utility SMAPI command.
 *  05/05/23  ASV  DCSG01448955: API support for LTSSM, HW Eye, PRBS
 *  04/24/23  SR   DCSG01453920: SMAPI response structures updates version 9
 *                 for PORT ATTR and RAM error counters.
 *  04/24/23  SR   DCSG01453905: SMAPI command to get GPIO and SPARE configuration.
 *  02/02/23  LT   DCSG01314161: Add and modify the existing SM_API structure to
 *                 support dynamic device assignment feature
 *  12/22/22  SR   DCSG01385691: Add SMAPI common header defines and bump SMAPI ver to v8.
 *  11/02/22  ASV  DCSG01329196: Add data structures to query port perf counters
 *  11/02/22  SYI  DCSG01352580: Define structures for address traps and DLUT SM_API
 *                               interface. Modify SM_API version from 6 to 7
 *  09/15/22  SR   DCSG01315667: Add API definitions to support
 *                 RW buffer request using indirect payload (via SGEs).
 *  10/27/22  SS   DCSG01344862: CSET of DCSG01336433: Rename SVN field in Switch
 *                               Manufacturing Info and add macro to mask the same.
 *  06/10/22  SR   DCSG01209522: Define generic SMAPI interface structures.
 *  04/04/22  SS   DCSG01131686: Re-base latest code from Atlas1 and add SMAPI
 *                 support for Atlas2
 *  11/11/21  MC   DCSG01076755: Add Get Switch MFG Info command support,
 *                               and made changes to match with the latest file version.
 *  05/12/21  MC   DCSG00950951: Add API definition to achieve persist of endpoint assignment
 *  01/11/21  MC   DCSG00735156: Add API definitions for Switch Temperature
 *  11/06/20  MC   DCSG00417423: Added MCTP SMAPI handler
 *  06/02/20  MC   DCSG00235387: Add a field in the SMAPI command response data structure
 *                 to return the operation status.
 *  03/09/20  MC   DCSG00105520: Add a new field "HostPortNum" to SM_PORT_ATTR.DsPort structure
 *  03/06/20  MC   DCSG00105138: Enhance the SM request data structures
 *  12/19/19  HS   PEXSW-1518: Add structs to get SW mode & DS assign/release.
 *  12/20/19  KF   PEXSW-1564: Add API to Get/Reset Port & RAM cntrs
 *  12/11/19  MC   PEXSW-1547: Add support to report API version
 *  11/10/19  MC   PEXSW-1512: Remove API to get Lane Err Counters
 *  11/04/19  MC   PEXSW-1491: Add API structure definition for Port and Port Lane
 *                 Error Counter
 *  07/29/19  PU   PEXSW-1325: Add API structure definition for Host Information.
 *  06/28/19  PU   PEXSW-1324: Add API Command types for Switch and Port attributes.
 *  05/24/19  PU   PEXSW-1203: Add doxygen module description.
 *  01/07/19  PU   PEXSW-713: SMAPI Types and Definitions Initial version
 *
 *
 * @brief     This file consists of SMAPI Definitions
 *
 *-----------------------------------------------------------------------------
 **/

#ifndef SMAPI_DEFS_H
#define SMAPI_DEFS_H

/** @addtogroup SMAPI data types and definitions
 *
 *  Provides structures and definitions for SMAPI support.
 *
 *  @{ */

/**
 * @note - STRUCTURES and DEFINITIONS
 *
 **/

/**
 * @note SMAPI Version definition
 *
 **/
#define SMAPI_VERSION_MAJOR            10
#define SMAPI_VERSION_MINOR            15

/**
 * @brief - Switch max values
 *
 * @note  - These values must match with the chip specific maximum values
 **/
#define SMAPI_MAX_STN                  9               /**< Max stations in chip */
#define SMAPI_MAX_PORT               (144)             /**< Max port number, must match with the chip specific max port count */
#define SMAPI_MAX_LANES_PER_PORT      16               /**< Max lanes per port */

#define SMAPI_BITMASK_T(Name,Bits)    U32 (Name)[ ((Bits) + 31) / 32 ]

#define SMAPI_PORT_MASK_T( Name )     SMAPI_BITMASK_T( (Name), SMAPI_MAX_PORT )

/**
 * @brief - Hardware Abstraction Layer parameters length definitions
 *
 * @detail  Defines Vendor ID, Product ID, Vendor Specific and Revision level lengths.
 *          These values must match with the chip specific values
 */
#define SMAPI_MFG_CONFIG_VENDOR_ID_LEN                 (8)
#define SMAPI_MFG_CONFIG_PRODUCT_ID_LEN                (16)
#define SMAPI_MFG_CONFIG_VENDOR_SPECIFIC_LEN           (8)
#define SMAPI_MFG_CONFIG_PRODUCT_REV_LEVEL_LEN         (4)

/** @brief - SMAPI_LTSSM_DATA_LINK_STATE_MASK
 *  @details Used to get trigger state from LTSSM data capture entry.
 */
#define SMAPI_LTSSM_DATA_LINK_STATE_MASK               (0xFFF)

/**
 * @brief - SMAPI_STATUS type definition
 **/
typedef U16                                 SMAPI_STATUS;

/**
 * @brief - Switch ID unique within fabric
 **/
typedef struct _SMAPI_SWITCH_ID
{
    union
    {
        U16 ID;                             /**< Switch ID */
        struct
        {
            U8 Number;                      /**< Chip number within domain (0-based) */
            U8 Domain;                      /**< Fabric domain number */
        } DN;
    } u;
} SMAPI_SWITCH_ID,
 *PTR_SMAPI_SWITCH_ID;

/**
 * @brief - Switch properties
 **/
typedef struct _SMAPI_SWITCH_PROP
{
    SMAPI_SWITCH_ID SwitchID;               /**< Switch ID */
    U16           ChipType;                 /**< Chip type from HW device ID */
    U16           ChipID;                   /**< Chip ID */
    U8            ChipRev;                  /**< Chip revision */
    U8            StnCount;                 /**< Number of stations in chip */
    U16           StnMask;                  /**< Mask to denote which stations enabled in chip */
    U8            PortsPerStn;              /**< Number of ports per station */
    U8            MgmtPortNum;              /**< Management(iSSW) / Upstream(BSW) port number */
    U8            Flags;                    /**< Switch-specific flags */
    U8            NumHistoryBuffer;         /**< Number of history buffers present */
    struct
    {
        U8      Flags;                      /**< Station-specific flags; Bit[1]=DPR (1:enabled, 0:disabled) */
        U8      ActivePortCount;            /**< Number of active ports in station */
        U16     Config;                     /**< Station port configuration */
    } Stn[SMAPI_MAX_STN];
} SMAPI_SWITCH_PROP;

/**
 * @brief - Switch properties V2
 **/
typedef struct _SMAPI_SWITCH_PROP_V2
{
    U16             SwitchID;               /**< Switch ID */
    U16             ChipType;               /**< Chip type from HW device ID */
    U16             ChipID;                 /**< Chip ID */
    U8              ChipRev;                /**< Chip revision */
    U8              StnCount;               /**< Number of stations in chip */
    U32             Reserved1[2];           /**< Reserved field*/
    U16             StnMask;                /**< Mask to denote which stations enabled in chip */
    U8              PortsPerStn;            /**< Number of ports per station */
    U8              MgmtPortNum;            /**< Management FW / Upstream(BSW) port number */
    U8              Flags;                  /**< Switch-specific flags */
    U8              NumHistoryBuffer;       /**< Number of history buffers present */
    U16             Reserved3;
    struct
    {
        U8      Flags;                      /**< Station-specific flags; Bit[1]=DPR (1:enabled, 0:disabled) */
        U8      ActivePortCount;            /**< Number of active ports in station */
        U16     Config;                     /**< Station port configuration */
    } Stn[SMAPI_MAX_STN];
} SMAPI_SWITCH_PROP_V2;

/**
 * @brief - Return Code Values from SMAPI functions
 **/
typedef enum _SMAPI_STATUS_CODE
{
    SMAPI_STATUS_SUCCESS            = 0x00,       /**< Success */
    SMAPI_STATUS_FAILED             = 0x01,       /**< Failed */
    SMAPI_STATUS_UNSUPPORTED        = 0x02,       /**< Unsupported */
    SMAPI_STATUS_NULL_PARAM         = 0x03,       /**< Function parameter was NULL */
    SMAPI_STATUS_INVALID_ADDR       = 0x04,       /**< Invalid address */
    SMAPI_STATUS_INVALID_DATA       = 0x05,       /**< Invalid data */
    SMAPI_STATUS_NO_RESOURCE        = 0x06,       /**< No resource available */
    SMAPI_STATUS_TIMEOUT            = 0x07,       /**< Timeout */
    SMAPI_STATUS_IN_USE             = 0x08,       /**< In use */
    SMAPI_STATUS_DISABLED           = 0x09,       /**< Disabled */
    SMAPI_STATUS_PENDING            = 0x0A,       /**< Pending */
    SMAPI_STATUS_NOT_FOUND          = 0x0B,       /**< Not found */
    SMAPI_STATUS_INVALID_STATE      = 0x0C,       /**< Invalid state */
    SMAPI_STATUS_INVALID_PORT       = 0x0D,       /**< Invalid Port */
    SMAPI_STATUS_INVALID_OBJECT     = 0x0E,       /**< Invalid Object */
    SMAPI_STATUS_BUFFER_TOO_SMALL   = 0x0F,       /**< Supplied buffer too small for result */
    SMAPI_STATUS_INVALID_SIZE       = 0x10,       /**< Invalid Size */
    SMAPI_STATUS_RETRY              = 0x11,       /**< Retry */
    SMAPI_STATUS_ABORT              = 0x12,       /**< Abort */
    SMAPI_STATUS_UNASSIGNED_DOMAIN  = 0x13,       /**< No domain assigned */
    SMAPI_STATUS_INVALID_MSG_FORMAT = 0x14,       /**< Invalid MCPU MSG format */
    SMAPI_STATUS_INVALID_VDSP       = 0x15,       /**< Invalid vDSP */
    SMAPI_STATUS_PENDING_DPC_TRIG   = 0x16,       /**< Pending DPC trigger status set */
    SMAPI_STATUS_INVALID_PARAMETER  = 0x17,       /**< Invalid Parameter sent */
} SMAPI_STATUS_CODE;

/**
 * @brief - Defined MCPU message API commands
 *
 * @note  - SMAPI related V2 version will replace the corresponding legacy version
 *          in PEX90000 program and upward.
 **/
typedef enum _SMAPI_COMMANDS
{
    SMAPI_CMD_NOP                               = 0,        /**< 0x00, Command NOP - Will be dropped at the receiver */
    SMAPI_CMD_FW_REV                            = 1,        /**< 0x01, Command to retrieve the firmware version of the remote MCPU */
    SMAPI_CMD_ECHO                              = 2,        /**< 0x02, Command to echo back a request payload as a response payload */
    SMAPI_CMD_GET_SW_ATTR                       = 3,        /**< 0x03, Command to get Switch Attributes */
    SMAPI_CMD_GET_PORT_ATTR                     = 4,        /**< 0x04, Command to get Port Attributes */
    SMAPI_CMD_GET_HOST_INFO                     = 5,        /**< 0x05, Command to get Host Information */
    SMAPI_CMD_GET_PORT_ERR_CNTRS                = 6,        /**< 0x06, Command to get Port Error Counters */
    SMAPI_CMD_RESET_PORT_ERR_CNTRS              = 7,        /**< 0x07, Command to Reset Port Error Counters */
    SMAPI_CMD_GET_RAM_ERR_CNTRS                 = 8,        /**< 0x08, Command to get RAM Error Counters */
    SMAPI_CMD_RESET_RAM_ERR_CNTRS               = 9,        /**< 0x09, Command to Reset RAM Error Counters */
    SMAPI_CMD_GET_SW_MODE                       = 10,       /**< 0x0A, Command to get the Switch operating mode */
    SMAPI_CMD_REL_DS_PORT                       = 11,       /**< 0x0B, Command to release the DS port from Host */
    SMAPI_CMD_ASSGN_DS_TO_HS_PORT               = 12,       /**< 0x0C, Command to assign a Downstream port to a host port */
    SMAPI_CMD_GET_SW_TEMP                       = 13,       /**< 0x0D, Command to get Switch (Chip) Temperature */
    SMAPI_CMD_REL_DS_PORT_EX                    = 14,       /**< 0x0E, Command to release DS port from Hs port, provides Enhanced options */
    SMAPI_CMD_ASSGN_DS_TO_HS_PORT_EX            = 15,       /**< 0x0F, Command to assign DS port to Hs port, provides Enhanced options */
    SMAPI_CMD_RW_BUFF_ACCESS                    = 16,       /**< 0x10, Command to get Access to RW Buffer */
    SMAPI_CMD_GET_SW_MFG_INFO                   = 17,       /**< 0x11, Command to get Switch Mfg Info */
    SMAPI_CMD_QUERY_ADDRTRAP                    = 18,       /**< 0x12, Command to query address trap index */
    SMAPI_CMD_DELETE_ADDRTRAP                   = 19,       /**< 0x13, Command to delete address traps */
    SMAPI_CMD_ADD_ADDRTRAP                      = 20,       /**< 0x14, Command to add address traps */
    SMAPI_CMD_QUERY_CHOICE_DLUT                 = 21,       /**< 0x15, Command to query Choice and DLUT registers per station*/
    SMAPI_CMD_MODIFY_CHOICE                     = 22,       /**< 0x16, Command to modify Choice Register */
    SMAPI_CMD_MODIFY_DLUT                       = 23,       /**< 0x17, Command to modify DLUT Register */
    SMAPI_CMD_GET_PORT_PERF_CNTRS               = 24,       /**< 0x18, Command to retrieve the per-port performance counters */
    SMAPI_CMD_PDI_PASSTHROUGH                   = 25,       /**< 0x19, Command to send and receive PTrace PDI commands */
    SMAPI_CMD_GET_VDSP_MAPPING                  = 26,       /**< 0x1A, Command to get the vDSP mapping information */
    SMAPI_CMD_BIND_VDSP                         = 27,       /**< 0x1B, Command to bind the vDSP */
    SMAPI_CMD_UNBIND_VDSP                       = 28,       /**< 0x1C, Command to unbind the vDSP */
    SMAPI_CMD_PRBS                              = 29,       /**< 0x1D, Command to perform PRBS operations */
    SMAPI_CMD_HW_EYE_LANE_START                 = 30,       /**< 0x1E, Command to start hardware eye on per lane */
    SMAPI_CMD_HW_EYE_LANE_POLL                  = 31,       /**< 0x1F, Command to poll hardware eye on per lane */
    SMAPI_CMD_HW_EYE_LANE_GET                   = 32,       /**< 0x20, Command to get hardware eye data for a lane */
    SMAPI_CMD_HW_EYE_LANE_CLEAN                 = 33,       /**< 0x21, Command to clean hardware eye data for a lane */
    SMAPI_CMD_LTSSM_SETUP                       = 34,       /**< 0x22, Command to setup LTSSM capture */
    SMAPI_CMD_LTSSM_IS_TRIGGERED                = 35,       /**< 0x23, Command to check is LTSSM triggered */
    SMAPI_CMD_LTSSM_STOP_GET_METADATA           = 36,       /**< 0x24, Command to get the wrap count and current RAM buffer offset of the trace*/
    SMAPI_CMD_LTSSM_GET_DATA                    = 37,       /**< 0x25, Command to get the LTSSM trace data based upon RAM buffer offset*/
    SMAPI_CMD_GET_RAM_ERR_CNTRS_EX              = 38,       /**< 0x26, Command to get RAM error counters, provides Enhanced options*/
    SMAPI_CMD_GET_GPIO_SPARE_STATE              = 39,       /**< 0x27, Command to get GPIO and SPARE current configuration*/
    SMAPI_CMD_GET_DS_PORT_DEV_DATA              = 40,       /**< 0x28, Command to get DS port device data*/
    SMAPI_CMD_GET_LANE_INFO                     = 41,       /**< 0x29, Command to get lane information for a given port */
    SMAPI_CMD_GENERIC_UTILS                     = 42,       /**< 0x2A, Command to perform simple operations for a given SwitchId */
    SMAPI_CMD_ADD_ADDRTRAP_EX                   = 43,       /**< 0x2B, Command to add address traps, Support ReqId/ReqIdMask */
    SMAPI_CMD_QUERY_ADDRTRAP_EX                 = 44,       /**< 0x2C, Command to add query traps, Support ReqId/ReqIdMask */
    SMAPI_CMD_GET_PORT_PERF_CNTRS_EX            = 45,       /**< 0x2D, Command to retrieve the per-port performance counters */
    SMAPI_CMD_QUERY_IDTRAP                      = 46,       /**< 0x2E, Command to query id traps */
    SMAPI_OPCODE_EVENT_NOTIFICATION             = 47,       /**< 0x2F, Reserved opcode for response tag for Unsolicited Event Notification Message */
    SMAPI_CMD_SET_EVENT                         = 48,       /**< 0x30, Command to enable/disable event notifications, updates the bitfield */
    SMAPI_CMD_PCIE_CAP_ACCESS                   = 49,       /**< 0x31, Command to perform read/write of port's pcie capabilities */
    SMAPI_CMD_CONTROL_PORT                      = 50,       /**< 0x32, Command to enable or disable the port using port control register */
    SMAPI_CMD_SET_ERROR_INJECTION               = 51,       /**< 0x33, command to enable or disable error injection */
    SMAPI_CMD_GET_ERROR_INJECTION               = 52,       /**< 0x34, command to get the error injection support and status */
    SMAPI_CMD_SET_COREDUMP_ON_ERROR             = 53,       /**< 0x35, command to enable or disable coredump on error feature */
    SMAPI_CMD_GET_COREDUMP_ON_ERROR             = 54,       /**< 0x36, command to get the coredump on error support and settings */
    SMAPI_CMD_COREDUMP_ON_ERROR_STATUS          = 55,       /**< 0x37, command to get or clear if a coredump on error happened and the ErrType & Data */
    SMAPI_CMD_SET_HEALTH_CFG_PAGE               = 56,       /**< 0x38, command to set options on health config page. Currently trace sev and trace masks */
    SMAPI_CMD_GET_HEALTH_CFG_PAGE               = 57,       /**< 0x39, command to query the runtime value of an item on the health config page */
    SMAPI_CMD_SET_SWITCH_TIME                   = 58,       /**< 0x3A, command to set the switch time */
    SMAPI_CMD_NP_TLP_ROUND_TRIP_TIME            = 59,       /**< 0x3B, Command to configure and read min/max RTT for given NP TLP on a port */
    SMAPI_CMD_GET_SW_INSTANCE_ID                = 60,       /**< 0x3C, command to get Switch InstanceId */
    SMAPI_CMD_DIAG_PORT_LINK_DOWN_CONDITION     = 61,       /**< 0x3D, Command to control diagnostic port link down on certain error conditions */
    SMAPI_CMD_SETUP_CREDIT_CAPTURE              = 62,       /**< 0x3E, Command to setup Credit capture per port*/
    SMAPI_CMD_GET_CREDIT_DATA                   = 63,       /**< 0x3F, Command to get the Credit data per port*/
    SMAPI_CMD_GET_SERDES_INFO                   = 64,       /**< 0x40, command to get PCIe SerDes Wrapper (PSW) status information */
    SMAPI_CMD_GET_SECURE_BOOT_INFO              = 65,       /**< 0x41, Command to get secure boot information */
    SMAPI_CMD_GET_SPDM_SECURE_DATALEN           = 66,       /**< 0x42, Command to get SPDM security protocol data length */
    SMAPI_CMD_GET_SPDM_SECURE_INFO              = 67,       /**< 0x43, Command to get SPDM security protocol information */
    SMAPI_CMD_GET_TAG_SB_TIMEOUT                = 68,       /**< 0x44, Command to query the TAG Scoreboard timeout of device and stations */
    SMAPI_CMD_SET_TAG_SB_TIMEOUT                = 69,       /**< 0x45, Command to set the TAG Scoreboard timeout of device and stations */
    SMAPI_CMD_GET_SW_HISTORY_BUFFER_ATTRIBUTES  = 70,       /**< 0x46, Command to get the Switch's history buffers attributes*/
    SMAPI_CMD_CONFIGURE_HISTORY_BUFFER          = 71,       /**< 0x47, Command to configure history buffer*/
    SMAPI_CMD_GET_HISTORY_BUFFER_ENTRIES        = 72,       /**< 0x48, Command to get entires from history buffer*/
    SMAPI_CMD_CLEAR_HISTORY_BUFFER              = 73,       /**< 0x49, Command to clear history buffer entries*/
    SMAPI_CMD_SETUP_PERF_MONITOR                = 74,       /**< 0x4A, Command to setup performance monitoring*/
    SMAPI_CMD_GET_SW_MFG_INFO_V2                = 75,       /**< 0x4b, Command to get Switch Mfg Info version 2 */
    SMAPI_CMD_GET_SW_ATTR_V2                    = 76,       /**< 0x4c, Command to get Switch Attributes, version 2 */
    SMAPI_CMD_GET_DS_PORT_DEV_DATA_V2           = 77,       /**< 0x4d, Command to get DS port device data, version 2*/
    SMAPI_CMD_GET_LANE_INFO_V2                  = 78,       /**< 0x4e, Command to get lane information for a given port, version 2 */
    SMAPI_CMD_GET_GPIO_SPARE_STATE_V2           = 79,       /**< 0x4f, Command to get current GPIO data and SPARE state information, version 2 */
    SMAPI_CMD_GET_SW_MODE_V2                    = 80,       /**< 0x50, Command to get the Switch operating mode, version 2 */
    SMAPI_CMD_GET_SW_TEMP_V2                    = 81,       /**< 0x51, Command to get Switch (Chip) Temperature, version 2 */
    SMAPI_CMD_GET_DEST_ID                       = 82,       /**< 0x52, Command to fetch the port destination ID of the port */
    SMAPI_CMD_GET_HOST_INFO_V2                  = 83,       /**< 0x53, Command to get Host Information, version 2 */
    SMAPI_CMD_GET_PORT_ATTR_V2                  = 84,       /**< 0x54, Command to get Port Attributes, version 2 */
    SMAPI_CMD_SETUP_LTSSM_MONITOR               = 85,       /**< 0x55, Command to setup LTSSM trigger monitoring */
    SMAPI_CMD_RW_BUFF_ACCESS_V2                 = 86,       /**< 0x56, Command to get access to read or write select buffers, version 2 */
    SMAPI_CMD_GET_PORT_PERF_CNTRS_V2            = 87,       /**< 0x57, Command to retrieve the per-port performance counters */
    SMAPI_CMD_GET_SUPPORTED_CMD                 = 88,       /**< 0x58, Command to get supported SMAPIs */
    SMAPI_CMD_FW_REV_V2                         = 89,       /**< 0x59, Command to retrieve the firmware version, version 2 */
    SMAPI_CMD_CREDIT_CONDITION_MON              = 90,       /**< 0x5A, Command to setup Credit trigger monitoring */
    SMAPI_CMD_SELECT_SBRMFG_CFG_SETTING         = 91,       /**< 0x5B, Command to select Switch SbrMfg Configuration Page */
    SMAPI_CMD_ENABLE_DBG_TOKEN                  = 92,       /**< 0x5C, Command to enable the Debug token */
    SMAPI_CMD_GET_DBG_TOKEN_PARAMS              = 93,       /**< 0x5D, Command to get the parameters to construct the Debug token */
    SMAPI_CMD_GET_DBG_TOKEN                     = 94,       /**< 0x5E, Command to get the status of debug claims which were enabled through debug token */
    SMAPI_CMD_DISABLE_DBG_TOKEN                 = 95,       /**< 0x5F, Command to delete the Debug token */
    SMAPI_CMD_QUERY_ADDRTRAP_V2                 = 96,       /**< 0x60, Command to query address trap, version 2 */
    SMAPI_CMD_ADD_ADDRTRAP_V2                   = 97,       /**< 0x61, Command to add address trap, version 2 */
    SMAPI_CMD_GET_SW_IDENTIFIERS                = 98,       /**< 0x62, Command to get switch identifiers */
    SMAPI_CMD_GET_PORT_ERR_CNTRS_V2             = 99,       /**< 0x63, Command to get Port Error Counters, version 2 */
    SMAPI_CMD_RESET_PORT_ERR_CNTRS_V2           = 100,      /**< 0x64, Command to Reset Port Error Counters, version 2 */
    SMAPI_CMD_GET_DBG_PORTS_AND_CAPS_STATUS     = 101,      /**< 0x65, Command to get status of Debug ports and capabilities */
    SMAPI_CMD_GET_RAM_ERR_CNTRS_V2              = 102,      /**< 0x66, Command to get RAM Error Counters, version 2 */
    SMAPI_CMD_RESET_RAM_ERR_CNTRS_V2            = 103,      /**< 0x67, Command to reset RAM Error Counters, version 2 */
    /* ALL API Commands above this line */
    SMAPI_CMD_MAX,
} SMAPI_COMMANDS;

/**
 * @note - Error counters Definitions
 **/
typedef enum _SMAPI_ERR_COUNTER_OPCODES
{
    SMAPI_ERR_COUNTER_PORT_RECEIVER               = 0x00,   /**< Port receiver error counter */
    SMAPI_ERR_COUNTER_BAD_TLP                     = 0x01,   /**< Bad TLP error counter */
    SMAPI_ERR_COUNTER_BAD_DLLP                    = 0x02,   /**< Bad DLLP error counter */
    SMAPI_ERR_COUNTER_RECOVERY_DIAG               = 0x03,   /**< Recovery diagnostic error counter*/
    SMAPI_ERR_COUNTER_TEC_PLD_RAM0_INST0          = 0x04,   /**< TEC PLD RAM0 instance 0 error counter */
    SMAPI_ERR_COUNTER_TEC_PLD_RAM0_INST1          = 0x05,   /**< TEC PLD RAM0 instance 1 error counter - deprecated for Atlas2 */
    SMAPI_ERR_COUNTER_TEC_PLD_RAM1_INST0          = 0x06,   /**< TEC PLD RAM1 instance 0 error counter - deprecated for Atlas2 */
    SMAPI_ERR_COUNTER_TEC_PLD_RAM1_INST1          = 0x07,   /**< TEC PLD RAM1 instance 1 error counter - deprecated for Atlas2 */
    SMAPI_ERR_COUNTER_TEC_HDR_RAM0_INST0          = 0x08,   /**< TEC HDR RAM0 instance 0 error counter */
    SMAPI_ERR_COUNTER_TEC_HDR_RAM0_INST1          = 0x09,   /**< TEC HDR RAM0 instance 1 error counter - deprecated for Atlas2 */
    SMAPI_ERR_COUNTER_TEC_HDR_RAM1_INST0          = 0x0A,   /**< TEC HDR RAM1 instance 0 error counter - deprecated for Atlas2 */
    SMAPI_ERR_COUNTER_TEC_HDR_RAM1_INST1          = 0x0B,   /**< TEC HDR RAM1 instance 1 error counter - deprecated for Atlas2 */
    SMAPI_ERR_COUNTER_TEC_PLL_RAM                 = 0x0C,   /**< TEC PLL RAM error counter */
    SMAPI_ERR_COUNTER_MISC_DQD_RAM                = 0x0D,   /**< Misc DQD RAM error counter */
    SMAPI_ERR_COUNTER_MISC_DQLL_RAM               = 0x0E,   /**< Misc DQLL RAM error counter */
    SMAPI_ERR_COUNTER_MISC_SQLL_RAM               = 0x0F,   /**< Misc SQLL RAM error counter */
    SMAPI_ERR_COUNTER_MISC_RETRY_BUF_RAM          = 0x10,   /**< Misc retry buffer RAM error counter */
    SMAPI_ERR_COUNTER_RDR_MISC_DMA_RAM0           = 0x11,   /**< RDR misc DMA RAM0 error counter - deprecated for Atlas2 */
    SMAPI_ERR_COUNTER_RDR_MISC_DMA_RAM1           = 0x12,   /**< RDR misc DMA RAM1 error counter - deprecated for Atlas2 */
    SMAPI_ERR_COUNTER_RDR_MISC_ALUT_RAM           = 0x13,   /**< RDR misc ALUT RAM error counter */
    SMAPI_ERR_COUNTER_RDR_MISC_TEC_GBL2LCL_RAM    = 0x14,   /**< RDR misc TEC global to local RAM error counter */

    /* Atlas2 specific error counters */
    SMAPI_ERR_COUNTER_GDMA_ACTIVE_WREQ_SB         = 0x15,   /**< GDMA active work request Scoreboard Ram error counter */
    SMAPI_ERR_COUNTER_GDMA_LOCAL_READ_SB          = 0x16,   /**< GDMA local read Scoreboard Ram error counter */
    SMAPI_ERR_COUNTER_GDMA_REMOTE_READ_SB         = 0x17,   /**< GDMA remote read Scoreboard Ram error counter */
    SMAPI_ERR_COUNTER_GDMA_TXCQ_INTR_MOD          = 0x18,   /**< GDMA TxCQ Interrupt Moderation Ram error counter */
    SMAPI_ERR_COUNTER_GDMA_TXCQ_BAR               = 0x19,   /**< GDMA TxCQ BAR Ram error counter */
    SMAPI_ERR_COUNTER_GDMA_TXQ_BAR                = 0x1A,   /**< GDMA TxQ BAR Ram error counter */
    SMAPI_ERR_COUNTER_GDMA_TXQ_HEAD_PTR           = 0x1B,   /**< GDMA TxQ Head Pointer Ram error counter */
    SMAPI_ERR_COUNTER_GDMA_TXQ_TAIL_PTR           = 0x1C,   /**< GDMA TxQ Tail Pointer Ram error counter */
    SMAPI_ERR_COUNTER_GDMA_TXQ_WORK_OUT           = 0x1D    /**< GDMA TxQ Work Outstanding Ram error counter */
} SMAPI_ERR_COUNTER_OPCODES;

/**
 * @note - Switch port types Definitions
 **/
typedef enum _SMAPI_PORT_TYPE
{
    SMAPI_PORT_TYPE_DS          = 0,       /**< Downstream Port type */
    SMAPI_PORT_TYPE_FABRIC      = 1,       /**< Fabric Port type */
    SMAPI_PORT_TYPE_MGMT        = 2,       /**< Management Port type */
    SMAPI_PORT_TYPE_HOST        = 3,       /**< Host Port type */
    SMAPI_PORT_TYPE_DISABLED    = 0xFF     /**< Disabled Port type */
} SMAPI_PORT_TYPE;

/**
 * @brief - Generic API Request when no parameter is needed
 *
 * @note  - Generic API Op-code which will be used for all requests with no parameter
 **/
typedef struct _SMAPI_CMD_REQ_WITH_NO_PARAMS
{
    U32                 Reserved;               /**< Reserved */
} SMAPI_CMD_REQ_WITH_NO_PARAMS, *PTR_SMAPI_CMD_REQ_WITH_NO_PARAMS;

/**
 * @note  - SMAPI Common Definitions
 **/

/**
 * @brief - SMAPI Request Header
 **/
typedef struct _SMAPI_REQ_HDR
{
    U16                 PayloadLenBytes;      /**< Total request payload length in bytes excluding the SMAPI header bytes */
    U16                 AllocationLenBytes;   /**< Number of bytes that an application is expecting as response excluding the SMAPI header bytes */
    U16                 Reserved;             /**< Reserved so that the CmdCode will be at the same offset in the request and response */
    U16                 CmdCode;              /**< SMAPI Command Opcode */
} SMAPI_REQ_HDR,
 *PTR_SMAPI_REQ_HDR;

/**
 * @brief - SMAPI Response Header
 **/
typedef struct _SMAPI_RSP_HDR
{
    U16                 ResponseLenBytes;     /**< Number of bytes that an application is receiving in this response excluding the SMAPI header bytes */
    U16                 ResidualLenBytes;     /**< Number of bytes that firmware is yet to send due to insufficient response buffer size */
    U16                 Status;               /**< Status of the command mapped to SMAPI_STATUS_CODE */
    U16                 CmdCode;              /**< Mirrored field from request */
} SMAPI_RSP_HDR,
 *PTR_SMAPI_RSP_HDR;

/**
 * @brief - Unique number to identify port/device in the topology
 **/
typedef union _SMAPI_DEV_IDEN_TYPE
{
    U8      port;                       /**< Port number */
    struct
    {
        U8      Func : 3;               /**< Function number */
        U8      Dev : 5;                /**< Device number */
    } FD;
} SMAPI_DEV_IDEN_TYPE;

/**
 * @brief - Switch management port GID
 **/
typedef struct _SMAPI_PORT_GID
{
    union
    {
        U32     word;
        struct
        {
            U8                  SwitchNum : 7;          /**< Switch number within domain */
            U8                  AddressType : 1;        /**< Port Type identifier, if 1 - the identifier is based on switch, domain and BDF number */
                                                        /**< If 0 - the identifier is based on switch, domain and port number */
            U8                  Domain;                 /**< Domain number */
            U8                  Bus;                    /**< Bus number */
            SMAPI_DEV_IDEN_TYPE DevIden;                /**< struct of type SMAPI_DEV_IDEN_TYPE */
        } GID;
    }u;
} SMAPI_PORT_GID;

/**
 * @brief - API Get Switch Firmware Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_FW_REV
 **/
typedef struct _SMAPI_CMD_REQ_GET_SW_FW_VER
{
    SMAPI_SWITCH_ID             SwitchId;               /**< Switch Id whose attributes are requested */
    U16                         Reserved;               /**< Reserved to DWORD Align */
} SMAPI_CMD_REQ_GET_SW_FW_VER,
 *PTR_SMAPI_CMD_REQ_GET_SW_FW_VER;

/**
 * @brief - API Get Switch Firmware Request, version 2
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_FW_REV_V2.
 *          The response type is SMAPI_FW_VERSION, the same as SMAPI_CMD_REQ_GET_SW_FW_VER
 **/
typedef struct _SMAPI_CMD_REQ_GET_SW_FW_VER_V2
{
    U32                         Reserved;
} SMAPI_CMD_REQ_GET_SW_FW_VER_V2,
 *PTR_SMAPI_CMD_REQ_GET_SW_FW_VER_V2;

/**
 * @brief - SMAPI command 'Get Firmware Version' response. Structure for firmware version.
 *
 * @note  - API Op-code corresponding to this response structure are SMAPI_CMD_FW_REV
 *          and SMAPI_CMD_FW_REV_V2
 **/
typedef struct _SMAPI_FW_VERSION
{
    union
    {
        /** Structured access to firmware version. */
        struct
        {
            U8                  Dev;                    /**< Development Version */
            U8                  Unit;                   /**< Unit Version */
            U8                  Minor;                  /**< Minor Version */
            U8                  Major;                  /**< Major Version */
        } Field;
        /** Word access to firmware version. */
        U32                     Word;                   /**< Switch FW version in U32 */
    } FwVer;

    union
    {
        /** Structured access to API version used in firmware */
        struct
        {
            U8                  Reserved[2];            /**< Reserved to DWORD Align */
            U8                  Minor;                  /**< Minor Version */
            U8                  Major;                  /**< Major Version */
        } Field;
        /** Word access to API version */
        U32                     Word;                   /**< FW API version in U32 */
    } SmApiVer;
} SMAPI_FW_VERSION,
 *PTR_SMAPI_FW_VERSION;

/**
 * @brief - API 'Get Switch Mode' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_SW_MODE
 **/
typedef struct _SMAPI_CMD_REQ_GET_SW_MODE
{
    SMAPI_SWITCH_ID             SwitchId;               /**< Switch Id whose attributes are requested */
    U16                         Reserved;               /**< Reserved to DWORD Align */
} SMAPI_CMD_REQ_GET_SW_MODE,
 *PTR_SMAPI_CMD_REQ_GET_SW_MODE;

/**
 * @brief - Switch mode types
 *
 * @note  - API Op-code corresponding to this enum is SMAPI_CMD_GET_SW_MODE
 **/
typedef enum _SMAPI_SW_MODE
{
    SMAPI_SW_MODE_BASE_NO_FW       = 0,       /**< Standard PCIe fan-out (Pure BSW) */
    SMAPI_SW_MODE_SMART_SWITCH     = 1,       /**< Smart switch (iSSW) */
    SMAPI_SW_MODE_BASE             = 2,       /**< Base switch with FW (BSW) */
    SMAPI_SW_MODE_USE_DEFAULT      = 3        /**< Config page request to use default mode */
} SMAPI_SW_MODE;

/**
 * @brief - API 'Get Switch Mode' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_SW_MODE
 **/
typedef struct _SMAPI_SWITCH_MODE
{
    SMAPI_SWITCH_ID             SwitchId;               /**< Switch Id */
    U8                          SwMode;                 /**< Switch mode type (SMAPI_SW_MODE) */
    U8                          Reserved;               /**< Reserved */
} SMAPI_SWITCH_MODE,
 *PTR_SMAPI_SWITCH_MODE;

/**
 * @brief - API 'Get Switch Mode V2' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_SW_MODE_V2
 **/
typedef SMAPI_CMD_REQ_WITH_NO_PARAMS SMAPI_CMD_REQ_GET_SW_MODE_V2, *PTR_SMAPI_CMD_REQ_GET_SW_MODE_V2;

/**
 * @brief - API 'Get Switch Mode V2' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_SW_MODE_V2
 **/
typedef struct _SMAPI_SWITCH_MODE_V2
{
    U8                          SwMode;                 /**< Switch mode type (SMAPI_SW_MODE) */
    U8                          Reserved1;              /**< Reserved field */
    U16                         Reserved2;              /**< Reserved field */
} SMAPI_SWITCH_MODE_V2,
 *PTR_SMAPI_SWITCH_MODE_V2;

/**
 * @brief - API 'Get Switch Attributes' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_SW_ATTR
 **/
typedef struct _SMAPI_CMD_REQ_GET_SW_ATTR
{
    SMAPI_SWITCH_ID             SwitchId;               /**< Switch Id whose attributes are requested */
    U16                         Reserved;               /**< Reserved to DWORD Align */
} SMAPI_CMD_REQ_GET_SW_ATTR,
 *PTR_SMAPI_CMD_REQ_GET_SW_ATTR;

/**
 * @brief - API 'Get Switch Attributes' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_SW_ATTR_V2
 **/
typedef SMAPI_CMD_REQ_WITH_NO_PARAMS SMAPI_CMD_REQ_GET_SW_ATTR_V2, *PTR_SMAPI_CMD_REQ_GET_SW_ATTR_V2;

/**
 * @brief - Switch Attributes structure definition
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_SW_ATTR.
 **/
typedef struct _SMAPI_SWITCH_ATTR
{
    SMAPI_SWITCH_PROP              SwProp;                 /**< Switch Properties */
    U8                             pad[2];                 /**< pad for alignment */
    SMAPI_PORT_MASK_T              (ActivePortMask);       /**< Mask of enabled ports */
    SMAPI_PORT_MASK_T              (HostPortMask);         /**< Mask of ports set as host type */
    SMAPI_PORT_MASK_T              (FabricPortMask);       /**< Mask of ports set as fabric type */
    SMAPI_PORT_MASK_T              (DsPortMask);           /**< Mask of ports set as downstream type */
} SMAPI_SWITCH_ATTR,
 *PTR_SMAPI_SWITCH_ATTR;

/**
 * @brief - Switch Attributes structure definition
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_SW_ATTR_V2.
 **/
typedef struct _SMAPI_SWITCH_ATTR_V2
{
    SMAPI_SWITCH_PROP_V2           SwProp;                 /**< Switch Properties */
    U8                             pad[4];                 /**< pad for alignment */
    SMAPI_PORT_MASK_T              (ActivePortMask);       /**< Mask of enabled ports */
    SMAPI_PORT_MASK_T              (HostPortMask);         /**< Mask of ports set as host type */
    SMAPI_PORT_MASK_T              (FabricPortMask);       /**< Mask of ports set as fabric type */
    SMAPI_PORT_MASK_T              (DsPortMask);           /**< Mask of ports set as downstream type */
} SMAPI_SWITCH_ATTR_V2,
 *PTR_SMAPI_SWITCH_ATTR_V2;

/**
 * @brief - API 'Get Switch Attributes' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_SW_ATTR
 **/
typedef struct _SMAPI_SWITCH_ATTR_RESP
{
    U16                         Status;                 /**< Operation Status */
    U16                         Reserved;               /**< Reserved */
    SMAPI_SWITCH_ATTR           SwAttr;                 /**< struct of type SMAPI_SWITCH_ATTR */
} SMAPI_SWITCH_ATTR_RESP,
 *PTR_SMAPI_SWITCH_ATTR_RESP;

/**
 * @brief - API 'Get Switch Attributes' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_SW_ATTR_V2
 **/
typedef struct _SMAPI_SWITCH_ATTR_RESP_V2
{
    U16                         Status;                 /**< Operation Status */
    U16                         Reserved;               /**< Reserved */
    SMAPI_SWITCH_ATTR_V2        SwAttr;                 /**< struct of type SMAPI_SWITCH_ATTR_V2 */
} SMAPI_SWITCH_ATTR_RESP_V2,
 *PTR_SMAPI_SWITCH_ATTR_RESP_V2;

/**
 * @brief - API 'Get Port Attributes' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_PORT_ATTR
 **/
typedef struct _SMAPI_CMD_REQ_GET_PORT_ATTR
{
    SMAPI_PORT_GID              PortGID;                /**< Port Number whose attributes are requested */
} SMAPI_CMD_REQ_GET_PORT_ATTR,
 *PTR_SMAPI_CMD_REQ_GET_PORT_ATTR;

/**
 * @brief SMAPI PCIe-specific properties
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_PORT_ATTR
 **/
typedef struct _SMAPI_PORT_PROP
{
    U8  PortType;                          /**< PCIe defined port type (SMAPI_PORT_TYPE enum) */
    U8  PortNumber;                        /**< Internal port number */
    U8  LinkWidth;                         /**< Negotiated link width */
    U8  MaxLinkWidth;                      /**< Max link width device is capable of */
    U8  LinkSpeed;                         /**< Negotiated link speed */
    U8  MaxLinkSpeed;                      /**< Max link speed device is capable of */
    U16 MaxReadReqSize;                    /**< Max read request size allowed */
    U16 MaxPayloadSize;                    /**< Max payload size setting */
    U16 MaxPayloadSupported;               /**< Max payload size supported by device */
} SMAPI_PORT_PROP,
 *PTR_SMAPI_PORT_PROP;

/**
 * @brief - Port Attributes' structure definition
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_PORT_ATTR
 **/
typedef struct _SMAPI_PORT_ATTR
{
    SMAPI_SWITCH_ID             SwitchId;               /**< Switch Id to which the Port belongs */
    U8                          Reserved;               /**< Reserved */
    U8                          ClockMode;              /**< Clock Mode for Port */
    U8                          PortNum;                /**< Port Number whose attributes are requested */
    U8                          Stn;                    /**< Station port is in */
    U8                          StnPort;                /**< Port number in station */
    U8                          Type;                   /**< Port type */
    U32                         GID;                    /**< Unique Global ID of port */
    SMAPI_PORT_PROP             Pcie;                   /**< PCIe properties of port */
    union
    {                                                   /**< Type specific attributes */
        struct {
            U32     low32;                              /**< lower 32 bits */
            U32     high32;                             /**< upper 32 bits */
        } Default;                                      /**< For Invalid Port Types or Disabled Ports */
        struct                                          /**< DS Port Attributes */
        {
            U8                  GblBusSec;              /**< Global DS Secondary Bus */
            U8                  GblBusSub;              /**< Global DS Subordinate Bus */
            U16                 DsDevCount;             /**< Number of Downstream devices present */
            U8                  HostPortNum;            /**< Host port number assigned to, if any */
            U8                  Reserved;               /**< Reserved */
            U16                 ChassisSlotNum;         /**< Chassis slot number assigned */
        } DsPort;
        struct                                          /**< Host Port Attributes */
        {
            U8                  GblPciBus;              /**< Assigned Global Bus */
            U8                  VSlotCount;             /**< Number of Virtual Slots Assigned */
            U16                 HostFlags;              /**< Host Flags: TWC, MPT, GDMA, etc */
            U8                  Reserved[4];            /**< Reserved */
        } HostPort;
        struct                                          /**< Fabric Port Attributes */
        {
            U8                  Valid;                  /**< Is Valid Connection */
            U8                  PeerPort;               /**< Peer switch connected port number */
            SMAPI_SWITCH_ID     PeerID;                 /**< Switch ID of connected peer switch */
            U8                  Reserved[4];            /**< Reserved */
        } FabricPort;
    } u;
} SMAPI_PORT_ATTR,
 *PTR_SMAPI_PORT_ATTR;

/**
 * @brief - API 'Get Port Attributes' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_PORT_ATTR
 **/
typedef struct _SMAPI_PORT_ATTR_RESP
{
    U16                         Status;                 /**< Operation Status */
    U16                         Reserved;               /**< Reserved */
    SMAPI_PORT_ATTR             PortAttr;               /**< struct of type SMAPI_SWITCH_ATTR */
} SMAPI_PORT_ATTR_RESP,
 *PTR_SMAPI_PORT_ATTR_RESP;

/**
 * @brief - Port Attributes V2' structure definition
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_PORT_ATTR_V2
 **/

typedef struct _SMAPI_CMD_REQ_GET_PORT_ATTR_V2
{
    U8              PortNum;                            /**< Port Number whose attributes are requested */
    U8              Reserved1;
    U16             Reserved2;
} SMAPI_CMD_REQ_GET_PORT_ATTR_V2,
 *PTR_SMAPI_CMD_REQ_GET_PORT_ATTR_V2;

/**
 * @brief - API 'Get Port Attributes_V2' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_PORT_ATTR_V2
 **/

typedef struct _SMAPI_PORT_ATTR_V2
{
    U8                          ClockMode;              /**< Clock Mode for Port */
    U8                          Reserved1;              /**< Reserved */
    U16                         Reserved2;              /**< Reserved */
    U8                          PortNum;                /**< Port Number whose attributes are requested */
    U8                          Stn;                    /**< Station port is in */
    U8                          StnPort;                /**< Port number in station */
    U8                          Type;                   /**< Port type */
    U32                         GID;                    /**< Unique Global ID of port */
    SMAPI_PORT_PROP             Pcie;                   /**< PCIe properties of port */

    union
    {                                                   /**< Type specific attributes */
        struct
        {
            U32     low32;                              /**< lower 32 bits */
            U32     high32;                             /**< upper 32 bits */
        } Default;                                      /**< For Invalid Port Types or Disabled Ports */

        struct                                          /**< DS Port Attributes */
        {
            U8                  GblBusSec;              /**< Global DS Secondary Bus */
            U8                  GblBusSub;              /**< Global DS Subordinate Bus */
            U16                 Reserved1;              /**< Reserved field */
            U8                  HostPortNum;            /**< Host port number assigned to, if any */
            U8                  Reserved2;              /**< Reserved */
            U16                 ChassisSlotNum;         /**< Chassis slot number assigned */
        } DsPort;

        struct                                          /**< Host Port Attributes */
        {
            U8                  GblPciBus;              /**< Assigned Global Bus */
            U8                  VSlotCount;             /**< Number of Virtual Slots Assigned */
            U16                 HostFlags;              /**< Host Flags specific for the switch configuration */
            U8                  Reserved[4];            /**< Reserved */
        } HostPort;

        struct                                          /**< Fabric Port Attributes */
        {
            U8                  Valid;                  /**< Is Valid Connection */
            U8                  PeerPort;               /**< Peer switch connected port number */
            U16                 PeerID;                 /**< Switch ID of connected peer switch */
            U8                  Reserved[4];            /**< Reserved */
        } FabricPort;
    } u;
} SMAPI_PORT_ATTR_V2, *PTR_SMAPI_PORT_ATTR_V2;

/**
 * @brief - API 'Get Port Attributes' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_PORT_ATTR_V2
 **/
typedef struct _SMAPI_PORT_ATTR_RESP_V2
{
    U16                         Status;                 /**< Operation Status */
    U16                         Reserved;               /**< Reserved */
    SMAPI_PORT_ATTR_V2          PortAttr;               /**< struct of type SMAPI_PORT_ATTR_V2 */
} SMAPI_PORT_ATTR_RESP_V2,
 *PTR_SMAPI_PORT_ATTR_RESP_V2;

/**
 * @brief - API 'Get Host Information' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_HOST_INFO
 **/
typedef struct _SMAPI_CMD_REQ_GET_HOST_INFO
{
    SMAPI_SWITCH_ID             HpSwitchId;             /**< Switch Id to which the Port belongs */
    U8                          HostPortNum;            /**< Host Port Number of the Host group being requested */
    U8                          Reserved;               /**< Reserved */
} SMAPI_CMD_REQ_GET_HOST_INFO,
 *PTR_SMAPI_CMD_REQ_GET_HOST_INFO;

/**
 * @brief - API 'Get Host Information Version 2' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_HOST_INFO_V2
 **/
typedef struct _SMAPI_CMD_REQ_GET_HOST_INFO_V2
{
    U8                          HostPortNum;            /**< Host Port Number of the Host group being requested */
    U8                          Reserved1;              /**< Reserved */
    U16                         Reserved2;              /**< Reserved */
} SMAPI_CMD_REQ_GET_HOST_INFO_V2,
 *PTR_SMAPI_CMD_REQ_GET_HOST_INFO_V2;

/**
 * @brief - Downstream ports host bit mask structure
 *
 **/
typedef struct _SMAPI_DS_EP_MAP
{
    SMAPI_SWITCH_ID             EpSwitchId;             /**< Switch Id where the endpoints are connected */
    U16                         Reserved;
    SMAPI_PORT_MASK_T           (DsPortMask);           /**< Bitmask of DS ports on SwitchId assigned to host (needs to be DWORD aligned) */
} SMAPI_DS_EP_MAP,
 *PTR_SMAPI_DS_EP_MAP;

/**
 * @brief - End point functions bitmap structure
 *
 **/
typedef struct _SMAPI_EP_FUNC_MAP
{
    U32                         EpFuncGID;
} SMAPI_EP_FUNC_MAP,
 *PTR_SMAPI_EP_FUNC_MAP;

/**
 * @brief - API 'Get Host Information' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_HOST_INFO
 **/
typedef struct _SMAPI_HOST_PORT_INFO
{
    SMAPI_SWITCH_ID             HpSwitchId;             /**< Switch Id to which the Port belongs */
    U8                          HostPortNum;            /**< Host Port Number of the Host group being requested */
    U8                          NumVdsp;                /**< Number of vDSP exposed for this host port */
    U16                         NumEpDomains;           /**< Number of Endpoint domains, DS Mapped */
    U16                         EpDomainMapOffset;      /**< Starting offset of Ep Domain Map */
    U16                         NumEpFuncs;             /**< Number of Endpoint Functions mapped to host, Function Mapped */
    U16                         EpFuncsMapOffset;       /**< Starting offset of Ep Func Map */
    U32                         MapStart[1];            /**< Start Pointer for Domain EP and EP Function Maps */
                                                        /**<    Order of maps: Domain EP Map, EP Function Map */
} SMAPI_HOST_PORT_INFO,
 *PTR_SMAPI_HOST_PORT_INFO;

/**
 * @brief - Downstream ports host bit mask structure
 *
 **/
typedef struct _SMAPI_DS_MAP
{
    U32                         Reserved;              /**< Reserved */
    SMAPI_PORT_MASK_T           (DsPortMask);          /**< Bitmask of DS ports on SwitchId assigned to host (needs to be DWORD aligned) */
} SMAPI_DS_MAP,
 *PTR_SMAPI_DS_MAP;

 /**
 * @brief - API 'Get Host Information V2' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_HOST_INFO_V2
 **/
typedef struct _SMAPI_HOST_PORT_INFO_V2
{
    U8                          HostPortNum;            /**< Host Port Number of the Host group being requested */
    U8                          Reserved1[3];           /**< Reserved */
    SMAPI_DS_MAP                DsMap;                  /**< Downstream ports host bit mask */
    U32                         Reserved2[5];           /**< Reserved */
} SMAPI_HOST_PORT_INFO_V2,
 *PTR_SMAPI_HOST_PORT_INFO_V2;

/**
 * @brief - API 'Get Port Error Counters' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_PORT_ERR_CNTRS
 **/
typedef struct _SMAPI_CMD_REQ_GET_PORT_ERR_CNTRS
{
    SMAPI_PORT_GID              PortGID;                /**< Port GID whose Error Counters are requested/reset */
} SMAPI_CMD_REQ_GET_PORT_ERR_CNTRS,
 *PTR_SMAPI_CMD_REQ_GET_PORT_ERR_CNTRS;

/**
 * @brief - API 'Get Port Error Counters V2 ' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_PORT_ERR_CNTRS_V2
 **/
typedef struct _SMAPI_CMD_REQ_GET_PORT_ERR_CNTRS_V2
{
    U8                          PortNum;                /**< The physical port whose Error Counters are requested */
    U8                          Reserved1;              /**< Reserved */
    U16                         Reserved2;              /**< Reserved */
} SMAPI_CMD_REQ_GET_PORT_ERR_CNTRS_V2,
 *PTR_SMAPI_CMD_REQ_GET_PORT_ERR_CNTRS_V2;

/**
 * @brief - SM error counter structure definition
 *
 * @note  - API Op-codes corresponding to this structure are SMAPI_CMD_GET_PORT_ERR_CNTRS, SMAPI_CMD_GET_RAM_ERR_CNTRS and SMAPI_CMD_GET_RAM_ERR_CNTRS_EX
 **/
typedef struct _SMAPI_ERR_COUNTER
{
    U16         OpCode;                                 /**< enum SMAPI_ERR_COUNTER_OPCODES */
    U16         Status;                                 /**< status of individual error counter */
    U32         ErrCounter;                             /**< Err error counter/value */
} SMAPI_ERR_COUNTER,
 *PTR_SMAPI_ERR_COUNTER;


#define SMAPI_MAX_PORT_ERR_CNTRS       4               /**< Max Port Error Counters */
/**
 * @brief - SM port error counters structure definition
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_PORT_ERR_CNTRS
 **/
typedef struct _SMAPI_PORT_ERR_CNTRS
{
    SMAPI_SWITCH_ID             SwitchId;                           /**< Switch Id to which the Port belongs */
    U8                          Stn;                                /**< Station number of port device is connected to */
    U8                          StnPort;                            /**< Station port number of port device is connected to */
    U8                          PortNum;                            /**< Port Number in switch whose error counters are requested */
    U8                          Reserved[3];                        /**< Reserved */
    U32                         GID;                                /**< Unique Global ID of port */
    SMAPI_ERR_COUNTER           ErrCounterInfo[SMAPI_MAX_PORT_ERR_CNTRS]; /**< Array of struct SMAPI_ERR_COUNTER */
} SMAPI_PORT_ERR_CNTRS,
 *PTR_SMAPI_PORT_ERR_CNTRS;

/**
 * @brief - SM port error counters structure definition
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_PORT_ERR_CNTRS_V2
 **/
typedef struct _SMAPI_PORT_ERR_CNTRS_V2

{
    U8                          Stn;                                /**< Station number of port device is connected to */
    U8                          StnPort;                            /**< Station port number of port device is connected to */
    U8                          PortNum;                            /**< Physical Port Number in switch whose error counters are requested */
    U8                          Reserved1;                          /**< Reserved */
    U32                         GID;                                /**< Unique Global ID of port */
    U32                         Reserved2;                          /**< Reserved */
    SMAPI_ERR_COUNTER           ErrCounterInfo[SMAPI_MAX_PORT_ERR_CNTRS]; /**< Array of struct SMAPI_ERR_COUNTER */
} SMAPI_PORT_ERR_CNTRS_V2,
 *PTR_SMAPI_PORT_ERR_CNTRS_V2;

/**
 * @brief - API 'Get Port Error Counters' response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_PORT_ERR_CNTRS
 **/
typedef struct _SMAPI_GET_PORT_ERR_CNTRS_RESP
{
    U16                         Status;                 /**< Operation Status */
    U16                         Reserved;               /**< Reserved */
    SMAPI_PORT_ERR_CNTRS        PortErrCntrs;           /**< struct of type SMAPI_PORT_ERR_CNTRS */
} SMAPI_GET_PORT_ERR_CNTRS_RESP,
 *PTR_SMAPI_GET_PORT_ERR_CNTRS_RESP;

/**
 * @brief - API 'Get Port Error Counters V2 ' response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_PORT_ERR_CNTRS_V2
 **/
typedef struct _SMAPI_GET_PORT_ERR_CNTRS_RESP_V2
{
    U16                         Status;                 /**< Operation Status */
    U16                         Reserved;               /**< Reserved */
    SMAPI_PORT_ERR_CNTRS_V2     PortErrCntrs;           /**< struct of type SMAPI_PORT_ERR_CNTRS_V2 */
} SMAPI_GET_PORT_ERR_CNTRS_RESP_V2,
 *PTR_SMAPI_GET_PORT_ERR_CNTRS_RESP_V2;

/**
 * @brief - API 'Reset Port Error Counters' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_RESET_PORT_ERR_CNTRS
 **/
typedef struct _SMAPI_CMD_REQ_RESET_PORT_ERR_CNTRS
{
    SMAPI_PORT_GID              PortGID;                /**< Port GID whose Error Counters are requested/reset */
} SMAPI_CMD_REQ_RESET_PORT_ERR_CNTRS,
 *PTR_SMAPI_CMD_REQ_RESET_PORT_ERR_CNTRS;

/**
 * @brief - API 'Reset Port Error Counters V2' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_RESET_PORT_ERR_CNTRS_V2
 **/
typedef struct _SMAPI_CMD_REQ_RESET_PORT_ERR_CNTRS_V2

{
    U8              PortNum;       /**< The physical port whose Error Counters are reset */
    U8              Reserved1;     /**< Reserved */
    U16             Reserved2;     /**< Reserved */
} SMAPI_CMD_REQ_RESET_PORT_ERR_CNTRS_V2,
 *PTR_SMAPI_CMD_REQ_RESET_PORT_ERR_CNTRS_V2;

/**
 * @brief - API 'Reset Port Error Counters' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_RESET_PORT_ERR_CNTRS
 **/
typedef struct _SMAPI_RESET_PORT_ERR_CNTRS_RESP
{
    U16                         Status;                 /**< Operation Status */
    U16                         Reserved;               /**< Reserved */
    SMAPI_PORT_ERR_CNTRS        PortErrCntrs;           /**< struct of type SMAPI_PORT_ERR_CNTRS */
} SMAPI_RESET_PORT_ERR_CNTRS_RESP,
 *PTR_SMAPI_RESET_PORT_ERR_CNTRS_RESP;

/**
 * @brief - API 'Reset Port Error Counters V2' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_RESET_PORT_ERR_CNTRS_V2
 **/
typedef struct _SMAPI_RESET_PORT_ERR_CNTRS_RESP_V2

{
    U16                         Status;                 /**< Operation Status */
    U16                         Reserved;               /**< Reserved */
    SMAPI_PORT_ERR_CNTRS_V2     PortErrCntrs;           /**< struct of type SMAPI_PORT_ERR_CNTRS_V2 */
} SMAPI_RESET_PORT_ERR_CNTRS_RESP_V2,
 *PTR_SMAPI_RESET_PORT_ERR_CNTRS_RESP_V2;

/**
 * @brief - API 'Get RAM Error Counters' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_RAM_ERR_CNTRS
 **/
typedef struct _SMAPI_CMD_REQ_GET_RAM_ERR_CNTRS
{
    SMAPI_SWITCH_ID             SwitchId;               /**< Switch Id to which the Port belongs */
    U8                          StnNum;                 /**< Station number whose all RAM error counters are requested/reset */
    U8                          Reserved;               /**< Reserved */
} SMAPI_CMD_REQ_GET_RAM_ERR_CNTRS,
 *PTR_SMAPI_CMD_REQ_GET_RAM_ERR_CNTRS;

/**
 * @brief - API 'Get RAM Error Counters V2' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_RAM_ERR_CNTRS
 **/
typedef struct _SMAPI_CMD_REQ_GET_RAM_ERR_CNTRS_V2

{
    U8                          StnNum;                 /**< Station number whose all RAM error counters are requested/reset */
    U8                          Reserved1;              /**< Reserved */
    U16                         Reserved2;              /**< Reserved */
} SMAPI_CMD_REQ_GET_RAM_ERR_CNTRS_V2,
 *PTR_SMAPI_CMD_REQ_GET_RAM_ERR_CNTRS_V2;

#define SMAPI_MAX_RAM_ERR_CNTRS        17              /**< Max RAM Error Counters */
/**
 * @brief - API 'Get RAM Error Counters' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_RAM_ERR_CNTRS
 **/
typedef struct _SMAPI_RAM_ERR_CNTRS
{
    SMAPI_SWITCH_ID             SwitchId;                               /**< Switch Id to which the station belongs */
    U16                         Reserved;                               /**< Reserved */
    SMAPI_ERR_COUNTER           RAMErrType[SMAPI_MAX_RAM_ERR_CNTRS];   /**< Array of SMAPI_ERR_COUNTER */
} SMAPI_RAM_ERR_CNTRS,
 *PTR_SMAPI_RAM_ERR_CNTRS;

/**
 * @brief - API 'Get RAM Error Counters V2' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_RAM_ERR_CNTRS_V2
 **/
typedef struct _SMAPI_CMD_GET_RAM_ERR_CNTRS_RESP_V2
{
    U32                         Reserved;                               /**< Reserved */
    SMAPI_ERR_COUNTER           RAMErrType[SMAPI_MAX_RAM_ERR_CNTRS];    /**< Array of SMAPI_ERR_COUNTER */
} SMAPI_CMD_GET_RAM_ERR_CNTRS_RESP_V2,
 *PTR_SMAPI_CMD_GET_RAM_ERR_CNTRS_RESP_V2;

/**
 * @brief - SMAPI RAM error counter definitions
 *
 * @note  - API Op-code corresponding to this enumeration data type is SMAPI_CMD_GET_RAM_ERR_CNTRS
 **/
typedef enum _SMAPI_RAM_ERR_COUNTERS
{
    SMAPI_RAM_ERR_COUNTER_TEC_PLD_RAM0_INST0         = 0,   /**< TEC PLD RAM0 instance 0 error counter */
    SMAPI_RAM_ERR_COUNTER_TEC_PLD_RAM0_INST1         = 1,   /**< TEC PLD RAM0 instance 1 error counter - deprecated for Atlas2 */
    SMAPI_RAM_ERR_COUNTER_TEC_PLD_RAM1_INST0         = 2,   /**< TEC PLD RAM1 instance 0 error counter - deprecated for Atlas2 */
    SMAPI_RAM_ERR_COUNTER_TEC_PLD_RAM1_INST1         = 3,   /**< TEC PLD RAM1 instance 1 error counter - deprecated for Atlas2 */
    SMAPI_RAM_ERR_COUNTER_TEC_HDR_RAM0_INST0         = 4,   /**< TEC HDR RAM0 instance 0 error counter */
    SMAPI_RAM_ERR_COUNTER_TEC_HDR_RAM0_INST1         = 5,   /**< TEC HDR RAM0 instance 1 error counter - deprecated for Atlas2 */
    SMAPI_RAM_ERR_COUNTER_TEC_HDR_RAM1_INST0         = 6,   /**< TEC HDR RAM1 instance 0 error counter - deprecated for Atlas2 */
    SMAPI_RAM_ERR_COUNTER_TEC_HDR_RAM1_INST1         = 7,   /**< TEC HDR RAM1 instance 1 error counter - deprecated for Atlas2 */
    SMAPI_RAM_ERR_COUNTER_TEC_PLL                    = 8,   /**< TEC PLL RAM error counter */
    SMAPI_RAM_ERR_COUNTER_MISC_DQD                   = 9,   /**< Misc DQD RAM error counter */
    SMAPI_RAM_ERR_COUNTER_MISC_DQLL                 = 10,  /**< Misc DQLL RAM error counter */
    SMAPI_RAM_ERR_COUNTER_MISC_SQLL                 = 11,  /**< Misc SQLL RAM error counter */
    SMAPI_RAM_ERR_COUNTER_MISC_RETRY_BUF            = 12,  /**< Misc retry buffer RAM error counter */
    SMAPI_RAM_ERR_COUNTER_RDR_MISC_DMA_RAM0         = 13,  /**< RDR misc DMA RAM0 error counter - deprecated for Atlas2 */
    SMAPI_RAM_ERR_COUNTER_RDR_MISC_DMA_RAM1         = 14,  /**< RDR misc DMA RAM1 error counter - deprecated for Atlas2 */
    SMAPI_RAM_ERR_COUNTER_RDR_MISC_ALUT             = 15,  /**< RDR misc ALUT RAM error counter */
    SMAPI_RAM_ERR_COUNTER_RDR_MISC_TEC_GBL2LCL      = 16,  /**< RDR misc TEC global to local RAM error counter */
    SMAPI_RAM_ERR_COUNTER_REGFILE                   = 17,  /**<REGFILE RAM error counter */

    SMAPI_RAM_ERR_COUNTERS_MAX,
} SMAPI_RAM_ERR_COUNTERS;

/**
 * @brief - API 'Get RAM Error Counters Ex' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_RAM_ERR_CNTRS_EX
 **/
typedef struct _SMAPI_CMD_REQ_GET_RAM_ERR_CNTRS_EX
{
    SMAPI_SWITCH_ID             SwitchId;               /**< Switch Id to which the Port belongs */
    U8                          StnNum;                 /**< Station number whose all RAM error counters are requested/reset */
    U8                          Reserved;               /**< Reserved */
} SMAPI_CMD_REQ_GET_RAM_ERR_CNTRS_EX,
 *PTR_SMAPI_CMD_REQ_GET_RAM_ERR_CNTRS_EX;

/**
 * @brief - API 'Get RAM Error Counters' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_RAM_ERR_CNTRS_EX
 **/
typedef struct _SMAPI_CMD_RSP_GET_RAM_ERR_CNTRS_EX
{
    SMAPI_SWITCH_ID             SwitchId;                               /**< Switch Id to which the station belongs */
    U16                         Reserved;                               /**< Reserved */
    SMAPI_ERR_COUNTER           RAMErrType[SMAPI_RAM_ERR_COUNTERS_MAX]; /**< Array of SMAPI_ERR_COUNTER */
} SMAPI_CMD_RSP_GET_RAM_ERR_CNTRS_EX,
 *PTR_SMAPI_CMD_RSP_GET_RAM_ERR_CNTRS_EX;

/**
 * @brief - API 'Reset RAM Error Counters' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_RESET_RAM_ERR_CNTRS
 **/
typedef struct _SMAPI_CMD_REQ_RESET_RAM_ERR_CNTRS
{
    SMAPI_SWITCH_ID             SwitchId;               /**< Switch Id to which the Port belongs */
    U8                          StnNum;                 /**< Station number whose all RAM error counters are to be reset */
    U8                          Reserved;               /**< Reserved */
} SMAPI_CMD_REQ_RESET_RAM_ERR_CNTRS,
 *PTR_SMAPI_CMD_REQ_RESET_RAM_ERR_CNTRS;

/**
 * @brief - API 'Reset RAM Error Counters V2' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_RESET_RAM_ERR_CNTRS_V2
 **/
typedef SMAPI_CMD_REQ_WITH_NO_PARAMS SMAPI_CMD_REQ_RESET_RAM_ERR_CNTRS_V2, *PTR_SMAPI_CMD_REQ_RESET_RAM_ERR_CNTRS_V2;

/**
 * @brief - API 'Reset RAM Error Counters' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_RESET_RAM_ERR_CNTRS
 **/
typedef struct _SMAPI_RESET_RAM_ERR_CNTRS_RESP
{
    U16                         Status;                 /**< Operation Status */
    U16                         Reserved;               /**< Reserved */
} SMAPI_RESET_RAM_ERR_CNTRS_RESP,
 *PTR_SMAPI_RESET_RAM_ERR_CNTRS_RESP;

 /**
 * @brief - API 'Reset RAM Error Counters V2' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_RESET_RAM_ERR_CNTRS_V2
 **/
typedef struct _SMAPI_CMD_RESET_RAM_ERR_CNTRS_RESP_V2
{
    U16                         Status;                 /**< Operation Status */
    U16                         Reserved;               /**< Reserved */
} SMAPI_CMD_RESET_RAM_ERR_CNTRS_RESP_V2,
 *PTR_SMAPI_CMD_RESET_RAM_ERR_CNTRS_RESP_V2;

/**
 * @brief - API 'Get GPIO SPARE state' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_GPIO_SPARE_STATE
 **/
typedef struct _SMAPI_CMD_REQ_GET_GPIO_SPARE_STATE
{
    SMAPI_SWITCH_ID             SwitchId;               /**< Switch Id to which the Port belongs */
    U16                         Reserved;               /**< Reserved */
} SMAPI_CMD_REQ_GET_GPIO_SPARE_STATE,
 *PTR_SMAPI_CMD_REQ_GET_GPIO_SPARE_STATE;

/**
 * @brief - API 'Get GPIO SPATE STATE' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_GPIO_SPARE_STATE
 **/
typedef struct _SMAPI_CMD_RSP_GPIO_SPARE_STATE
{
    SMAPI_SWITCH_ID             SwitchId;                               /**< Switch Id to which the station belongs */
    U16                         Status;                                 /**< Operation Status */
    U32                         GpioDataLow;                            /**< GPIO data low (0 - 31) */
    U32                         GpioDataHi;                             /**< GPIO data high (32 - 63) */
    U8                          SpareData;                              /**< SPARE data (0-7) */
    U8                          Reserved1[3];                            /**< Reserved */
    U32                         Reserved2[4];                            /**< Reserved for future expansion */
} SMAPI_CMD_RSP_GPIO_SPARE_STATE,
 *PTR_SMAPI_CMD_RSP_GPIO_SPARE_STATE;

/**
 * @brief - API 'Get Switch (Chip) GPIO and SPARE Pin State V2' Request
 *
 * @note  - API Op-code corresponding to this request structure is
 *          SMAPI_CMD_GET_GPIO_SPARE_STATE_V2
 **/
typedef SMAPI_CMD_REQ_WITH_NO_PARAMS SMAPI_CMD_REQ_GET_GPIO_SPARE_STATE_V2, *PTR_SMAPI_CMD_REQ_GET_GPIO_SPARE_STATE_V2;

/**
 * @brief - API 'Get Switch (Chip) GPIO and SPARE Pin State V2' Response
 *
 * @note  - API Op-code corresponding to this response structure is
 *          SMAPI_CMD_GET_GPIO_SPARE_STATE_V2
 **/
typedef struct _SMAPI_CMD_RSP_GPIO_SPARE_STATE_V2
{
     U16                        Status;                      /**< Operation Status */
     U16                        Reserved1;                   /**< Reserved */
     U32                        GpioDataLow;                 /**< GPIO data low (0 - 31) */
     U32                        GpioDataHi;                  /**< GPIO data high (32 - 63) */
     U8                         SpareData;                   /**< SPARE data (0-7) */
     U8                         Reserved2[3];                /**< Reserved */
     U32                        Reserved3[4];                /**< Reserved for future expansion */
}SMAPI_CMD_RSP_GPIO_SPARE_STATE_V2,
*PTR_SMAPI_CMD_RSP_GPIO_SPARE_STATE_V2;

/**
 * @brief API 'Get DS Port Dev Data' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_DS_PORT_DEV_DATA
 **/
typedef struct _SMAPI_CMD_REQ_DS_DEV_DATA
{
    SMAPI_SWITCH_ID             SwitchId;               /**< Switch Id to which the Port belongs */
    U8                          DsPortNum;              /**< DS port number */
    U8                          Reserved;               /**< Reserved for alignment */
} SMAPI_CMD_REQ_DS_DEV_DATA,
 *PTR_SMAPI_CMD_REQ_DS_DEV_DATA;

/**
 * @brief API 'Get DS Port Dev Data' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_DS_PORT_DEV_DATA_V2
 **/
typedef struct _SMAPI_CMD_REQ_DS_DEV_DATA_V2
{
    U8                          DsPortNum;              /**< DS port number */
    U8                          Reserved1;              /**< Reserved1 for alignment */
    U16                         Reserved2;              /**< Reserved2 for alignment */
} SMAPI_CMD_REQ_DS_DEV_DATA_V2,
 *PTR_SMAPI_CMD_REQ_DS_DEV_DATA_V2;


/**
 * @brief DS Port device flags
 *
 * @note  - API Op-code corresponding to this enumeration data type is SMAPI_CMD_GET_DS_PORT_DEV_DATA
 **/
typedef enum _SMAPI_DS_DEVICE_FLAGS
{
    SMAPI_DS_DEVICE_FLAGS_NONE              = 0,          /**< No flags set */
    SMAPI_DS_DEVICE_FLAGS_WORKING           = (1 << 1),   /**< Device is in working state */
    SMAPI_DS_DEVICE_FLAGS_ERR_STATE         = (1 << 2),   /**< Device is an error state */
    SMAPI_DS_DEVICE_FLAGS_RES_ERR           = (1 << 3)    /**< Resource assignment failed to device */
} SMAPI_DS_DEVICE_FLAGS;

/**
 * @brief - Constants for PCI link speeds
 *
 * @note  - API Op-code corresponding to this enum is SM_API_CMD_GET_DS_PORT_DEV_DATA
 **/
typedef enum _SMAPI_PCI_LINK_SPEED
{
    SMAPI_PCI_LINK_SPEED_DEFAULT       = 0,    /**< Max supported by hardware */
    SMAPI_PCI_LINK_SPEED_GEN1          = 1,    /**< Gen1 2.5GT/s */
    SMAPI_PCI_LINK_SPEED_GEN2          = 2,    /**< Gen2 5GT/s */
    SMAPI_PCI_LINK_SPEED_GEN3          = 3,    /**< Gen3 8GT/s */
    SMAPI_PCI_LINK_SPEED_GEN4          = 4,    /**< Gen4 16GT/s */
    SMAPI_PCI_LINK_SPEED_GEN5          = 5,    /**< Gen5 32GT/s */
    SMAPI_PCI_LINK_SPEED_GEN6          = 6,    /**< Gen6 64GT/s */
} SMAPI_PCI_LINK_SPEED;

/**
 * @brief DS Port Dev Data structure
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_DS_PORT_DEV_DATA
 **/
typedef struct _SMAPI_DS_DEV_DATA
{
    U32            GID;                   /**< GID of the device in global space */
    U32            GID_DsParent;          /**< GID of internal parent downstream port */
    U32            Flags;                 /**< Function flags */
    U16            PciVenID;              /**< PCI Vendor ID */
    U16            PciDevID;              /**< PCI Device ID */
    U16            PciSubVenID;           /**< PCI Subsystem Vendor ID */
    U16            PciSubDevID;           /**< PCI Subsystem Device ID */
    U32            PciClass;              /**< PCI Class code */
    U8             IsAssignedToHost;      /**< Flag whether currently assigned to a host */
    U8             PciRev;                /**< PCI revision */
    U8             HostPortNum;           /**< If assigned, host port number */
    U8             HostPortDomain;        /**< If assigned, host port domain ID */
    U16            HostSlotNum;           /**< If assigned, host virtual slot number */
    U16            HostTreeRID;           /**< If assigned, ReqID in host synthetic tree */
    U8             IsLinkSpeedValid:1;    /**< Flag to indicate Negotiated link speed value is valid */
    U8             LinkSpeed:7;           /**< SMAPI_PCI_LINK_SPEED, Negotiated link speed */
    U8             IsMaxLinkSpeedValid:1; /**< Flag to indicate Max link speed value of device is valid */
    U8             MaxLinkSpeed:7;        /**< SMAPI_PCI_LINK_SPEED, Max link speed device is capable of */
    U16            Reserved00;            /**< Reserved00 */
    U32            Reserved01[2];         /**< Reserved01 */
} SMAPI_DS_DEV_DATA;

/**
 * @brief DS Port Dev Data structure
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_DS_PORT_DEV_DATA_V2
 **/
typedef struct _SMAPI_DS_DEV_DATA_V2
{
    U32            Reserved1;               /**< Reserved field */
    U32            GID_DsParent;            /**< GID of internal parent downstream port */
    U32            Flags;                   /**< Function flags */
    U16            PciVenID;                /**< PCI Vendor ID */
    U16            PciDevID;                /**< PCI Device ID */
    U16            PciSubVenID;             /**< PCI Subsystem Vendor ID */
    U16            PciSubDevID;             /**< PCI Subsystem Device ID */
    U32            PciClass;                /**< PCI Class code */
    U8             IsAssignedToHost;        /**< Flag whether currently assigned to a host */
    U8             PciRev;                  /**< PCI revision */
    U8             HostPortNum;             /**< If assigned, host port number */
    U8             Reserved2;               /**< Reserved field */
    U16            HostSlotNum;             /**< If assigned, host virtual slot number */
    U16            HostTreeRID;             /**< If assigned, ReqID in host synthetic tree */
    U8             IsLinkSpeedValid:1;      /**< Flag to indicate Negotiated link speed value is valid */
    U8             LinkSpeed:7;             /**< SMAPI_PCI_LINK_SPEED, Negotiated link speed */
    U8             IsMaxLinkSpeedValid:1;   /**< Flag to indicate Max link speed value of device is valid */
    U8             MaxLinkSpeed:7;          /**< SMAPI_PCI_LINK_SPEED, Max link speed device is capable of */
    U16            Reserved3;               /**< Reserved field */
    U32            Reserved4[2];            /**< Reserved field */
} SMAPI_DS_DEV_DATA_V2;

/**
 * @brief - API 'Get DS Port Dev Data' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_DS_PORT_DEV_DATA
 **/
typedef struct _SMAPI_CMD_RSP_DS_DEV_DATA
{
    U16                         Status;          /**< Operation Status */
    U16                         DsDevCount;      /**< Number of devices returned */
    SMAPI_DS_DEV_DATA           DevList[1];      /**< Variable number of device list */
} SMAPI_CMD_RSP_DS_DEV_DATA,
 *PTR_SMAPI_CMD_RSP_DS_DEV_DATA;

/**
 * @brief - API 'Get DS Port Dev Data' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_DS_PORT_DEV_DATA_V2
 **/
typedef struct _SMAPI_CMD_RSP_DS_DEV_DATA_V2
{
    U16                         Status;          /**< Operation Status */
    U16                         DsDevCount;      /**< Number of devices returned */
    SMAPI_DS_DEV_DATA_V2        DevList[1];      /**< Variable number of device list */
} SMAPI_CMD_RSP_DS_DEV_DATA_V2,
 *PTR_SMAPI_CMD_RSP_DS_DEV_DATA_V2;

/**
 * @brief - API 'Get Lane Info' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_LANE_INFO
 **/
typedef struct _SMAPI_CMD_REQ_GET_LANE_INFO
{
    SMAPI_SWITCH_ID             SwitchId;             /**< Switch Id to which the Port belongs */
    U8                          PortNum;              /**< Port number */
    U8                          Reserved;             /**< Reserved for alignment */
} SMAPI_CMD_REQ_GET_LANE_INFO,
 *PTR_SMAPI_CMD_REQ_GET_LANE_INFO;

/**
 * @brief - API 'Get Lane Info' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_LANE_INFO
 **/
typedef struct _SMAPI_CMD_GET_LANE_INFO_RESP
{
    U16                  ActiveLaneMask;      /**< Mask with each bit corresponding to Lane */
    U16                  Status;              /**< Operation Status */
    U32                  Reserved2[3];        /**< Reserved for future expansion */
} SMAPI_CMD_GET_LANE_INFO_RESP,
 *PTR_SMAPI_CMD_GET_LANE_INFO_RESP;

/**
 * @brief - API 'Get Lane Info_V2' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_LANE_INFO_V2
 **/
typedef struct _SMAPI_CMD_REQ_GET_LANE_INFO_V2
{
    U8                          PortNum;              /**< Port number */
    U8                          Reserved1;            /**< Reserved field */
    U16                         Reserved2;            /**< Reserved for alignment */
} SMAPI_CMD_REQ_GET_LANE_INFO_V2,
 *PTR_SMAPI_CMD_REQ_GET_LANE_INFO_V2;

/**
 * @brief - API 'Get Lane Info V2' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_LANE_INFO_V2
 **/
typedef struct _SMAPI_CMD_GET_LANE_INFO_RESP_V2
{
    U16                  ActiveLaneMask;      /**< Mask with each bit corresponding to Lane */
    U16                  Status;              /**< Operation Status */
    U32                  Reserved2[3];        /**< Reserved for future expansion */
} SMAPI_CMD_GET_LANE_INFO_RESP_V2,
 *PTR_SMAPI_CMD_GET_LANE_INFO_RESP_V2;

/**
 * @brief - API 'Release Downstream Port' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_REL_DS_PORT
 **/
typedef struct _SMAPI_CMD_REQ_GET_REL_DS_PORT
{
    SMAPI_PORT_GID              PortDsGID;              /**< Downstream Port GID which need to be released */
} SMAPI_CMD_REQ_GET_REL_DS_PORT,
 *PTR_SMAPI_CMD_REQ_GET_REL_DS_PORT;

/**
 * @brief - Device Assignment rule for the enhanced API
 *
 * @note  - API Op-code corresponding to this enumeration data type is SMAPI_CMD_REL_DS_PORT_EX
 **/
typedef enum _SMAPI_EP_ASSIGN_RULE
{
    SMAPI_EP_ASSIGN_RUN_TIME = 1,                          /**< Runtime change only. */
    SMAPI_EP_ASSIGN_PERSIST,                               /**< No runtime change, update the config page for change
                                                                to be persistent. */
    SMAPI_EP_ASSIGN_RT_AND_PERSIST,                        /**< Runtime change and update the config page for change
                                                             to be persistent.*/
    SMAPI_EP_ASSIGN_NUM_TYPES
} SMAPI_EP_ASSIGN_RULE;

/**
 * @brief - API 'Release Downstream Port Enhanced' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_REL_DS_PORT_EX
 **/
typedef struct _SMAPI_CMD_REQ_GET_REL_DS_PORT_EX
{
    SMAPI_PORT_GID              PortDsGID;              /**< Downstream Port GID which need to be released */
    U32                         EpAssign;               /**< Endpoint assignment rule - @see enum SMAPI_EP_ASSIGN_RULE */
} SMAPI_CMD_REQ_GET_REL_DS_PORT_EX,
 *PTR_SMAPI_CMD_REQ_GET_REL_DS_PORT_EX;

/**
 * @brief - API 'Release Downstream Port' Response
 *
 * @note  - API Op-codes corresponding to this response structure are SMAPI_CMD_REL_DS_PORT, SMAPI_CMD_REL_DS_PORT_EX
 **/
typedef struct _SMAPI_RELEASE_DS_RESP
{
    U16                         Status;                 /**< Operation Status */
    U16                         Reserved;               /**< Reserved */
} SMAPI_RELEASE_DS_RESP,
 *PTR_SMAPI_RELEASE_DS_RESP;

/**
 * @brief - API 'Assign Downstream Port to Host Port' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_ASSGN_DS_TO_HS_PORT
 **/
typedef struct _SMAPI_CMD_REQ_ASSGN_DS_HS_PORT
{
    SMAPI_PORT_GID                 PortDsGID;              /**< Downstream Port GID which need to be moved */
    SMAPI_PORT_GID                 PortHostGID;            /**< Host Port GID to which DS port to be assigned */
} SMAPI_CMD_REQ_ASSGN_DS_HS_PORT,
 *PTR_SMAPI_CMD_REQ_ASSGN_DS_HS_PORT;

/**
 * @brief - API 'Assign Downstream Port to Host port Enhaced' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_ASSGN_DS_TO_HS_PORT_EX
 **/
typedef struct _SMAPI_CMD_REQ_ASSGN_DS_HS_PORT_EX
{
    SMAPI_PORT_GID              PortDsGID;              /**< Downstream Port GID which need to be moved */
    SMAPI_PORT_GID              PortHostGID;            /**< Host Port GID to which DS port to be assigned */
    U32                         EpAssign;               /**< Endpoint assignment rule - @see enum SMAPI_EP_ASSIGN_RULE */
} SMAPI_CMD_REQ_ASSGN_DS_HS_PORT_EX,
 *PTR_SMAPI_CMD_REQ_ASSGN_DS_HS_PORT_EX;

/**
 * @brief - API 'Assign Downstream Port to Host Port' Response
 *
 * @note  - API Op-codes corresponding to this response structure are SMAPI_CMD_ASSGN_DS_TO_HS_PORT and SMAPI_CMD_ASSGN_DS_TO_HS_PORT_EX
 **/
typedef struct _SMAPI_ASSGN_DS_HS_PORT_RESP
{
    U16                         Status;                 /**< Operation Status */
    U16                         Reserved;               /**< Reserved */
} SMAPI_ASSGN_DS_HS_PORT_RESP,
 *PTR_SMAPI_ASSGN_DS_HS_PORT_RESP;

/**
 * @brief - API 'Get vDSP mapping entry' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_VDSP_MAPPING
 **/
typedef struct _SMAPI_CMD_REQ_GET_VDSP_MAP_ENTRY
{
    SMAPI_PORT_GID              PortHostGID;            /**< Host Port GID to which the vDSP entry is bound */
    U8                          VdspIndex;              /**< vDSP index starts from 0, which doesn't have to be
                                                             the same with vDSP ID assigned at XML configuration file*/
    U8                          Reserved1;
    U16                         Reserved2;
} SMAPI_CMD_REQ_GET_VDSP_MAP_ENTRY,
 *PTR_SMAPI_CMD_REQ_GET_VDSP_MAP_ENTRY;

/**
 * @brief - vDSP mapping structure definition
 *
 * @note  - API Op-code corresponding to this structure SMAPI_CMD_GET_VDSP_MAPPING
 **/
typedef struct _SMAPI_DS_VDSP_MAP
{
    U8                          vDSPId;                 /**< vDSP identifier to which DS port to be bound */
    U8                          DpPortNum;              /**< Physical downstream port Number */
    SMAPI_SWITCH_ID             DpSwitchId;             /**< Switch Id where the physical downstream port is connected */
    U32                         Reserved;
} SMAPI_DS_VDSP_MAP,
 *PTR_SMAPI_DS_VDSP_MAP;

/**
 * @brief - API 'Get vDSP mapping entry' Response
 *
 * @note  - API Op-code corresponding to this response structure SMAPI_CMD_GET_VDSP_MAPPING
 **/
typedef struct _SMAPI_GET_VDSP_MAP_ENTRY_RESP
{
    U16                            Status;         /**< of type SMAPI_STATUS_CODE , offset 0x00 */
    U16                            Reserved;
    SMAPI_DS_VDSP_MAP              VdspEntry;      /**< vDSP mapping entry */
} SMAPI_GET_VDSP_MAP_ENTRY_RESP,
 *PTR_SMAPI_GET_VDSP_MAP_ENTRY_RESP;

/**
 * @brief - API 'Bind the physical downstream port to vDSP' request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_BIND_VDSP
 **/
typedef struct _SMAPI_CMD_REQ_BIND_DS_TO_VDSP
{
    SMAPI_PORT_GID              PortDsGID;              /**< Downstream Port GID which need to be moved */
    SMAPI_PORT_GID              PortHostGID;            /**< Host Port GID to which DS port to be bound */
    U16                         vDSPId;                 /**< vDSP identifier to which DS port to be bound */
    U16                         Reserved0;              /**< Reserved for future extension */
    U32                         Reserved1[4];           /**< Reserved for future extension to bind function to the vDSP */
    U32                         EpAssign;               /**< Endpoint assignment rule - @see enum SMAPI_EP_ASSIGN_RULE */
} SMAPI_CMD_REQ_BIND_DS_TO_VDSP,
 *PTR_SMAPI_CMD_REQ_BIND_DS_TO_VDSP;

/**
 * @brief - API 'Bind the physical downstream port to vDSP' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_BIND_VDSP
 **/
typedef struct _SMAPI_BIND_DS_TO_VDSP_RESP
{
    U16                         Status;                 /**< Operation Status */
    U16                         Reserved;               /**< Reserved */
} SMAPI_BIND_DS_TO_VDSP_RESP,
 *PTR_SMAPI_BIND_DS_TO_VDSP_RESP;

/**
 * @brief - API 'Unbind the physical downstream port from vDSP' request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_UNBIND_VDSP
 **/
typedef struct _SMAPI_CMD_REQ_UNBIND_VDSP
{
    SMAPI_PORT_GID              PortHostGID;           /**< Host Port GID to which DS port to be unbound */
    U16                         vDSPId;                /**< vDSP identifier to which DS port to be unbound*/
    U16                         Reserved0;             /**< Reserved for future extension */
    U32                         EpAssign;              /**< Endpoint assignment rule - @see enum SMAPI_EP_ASSIGN_RULE */
} SMAPI_CMD_REQ_UNBIND_VDSP,
 *PTR_SMAPI_CMD_REQ_UNBIND_VDSP;

/**
 * @brief - API 'Unbind the physical downstream port from vDSP' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_UNBIND_VDSP
 **/
typedef struct _SMAPI_UNBIND_DS_FROM_VDSP_RESP
{
    U16                         Status;                 /**< Operation Status */
    U16                         Reserved;               /**< Reserved */
} SMAPI_UNBIND_DS_FROM_VDSP_RESP,
 *PTR_SMAPI_UNBIND_DS_FROM_VDSP_RESP;

/**
 * @brief - API 'Chip Temperature Sensor' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_SW_TEMP
 **/
typedef struct _SMAPI_SW_TEMP_REQ
{
    SMAPI_SWITCH_ID             SwitchId;               /**< Switch Id */
    U16                         Reserved;               /**< Reserved */
} SMAPI_SW_TEMP_REQ,
 *PTR_SMAPI_SW_TEMP_REQ;


/**
 *  @brieg - SMAPI_VTMON_STATUS enumerates values returned by various VTMON APIs.
 */
typedef enum _SMAPI_VTMON_STATUS
{
    /** API operation successful. */
    SMAPI_VTMON_STATUS_SUCCESS = 0x0,

    /** VTMON initialization failed */
    SMAPI_VTMON_STATUS_INIT_FAILED,

    /** Out of range SBus Receiver Address */
    SMAPI_VTMON_STATUS_INVALID_SBUS_RECEIVER_ADDR,

    /** Out of range Sensor Address */
    SMAPI_VTMON_STATUS_INVALID_SENSOR_ADDR,

    /** Out of range Voltage Sensor Address */
    SMAPI_VTMON_STATUS_INVALID_VOLTAGE_ADDR,

    /** Invalid VTMON register Address */
    SMAPI_VTMON_STATUS_INVALID_VTMON_REG_ADDR,

    /** Invalid operation to select VTMON IRQ and Alarm */
    SMAPI_VTMON_STATUS_INVALID_VTMON_IRQ_ALARM_SEL,

    /** Invalid register address to configure IRQ or Alarm */
    SMAPI_VTMON_STATUS_INVALID_VTMON_IRQ_ALARM_CONFIG_ADDR,

    /** Mutex error */
    SMAPI_VTMON_STATUS_MUTEX_ERROR

} SMAPI_VTMON_STATUS,
 *PTR_SMAPI_VTMON_STATUS;

/**
 * @brief - API 'Chip Temperature Sensor' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_SW_TEMP
 **/
typedef struct _SMAPI_SW_TEMP_RESP
{
    S32                         TempInCelsius;          /**< Chip Temperature */
    U32                         Status;                 /**< Operation Status @see SMAPI_VTMON_STATUS */
} SMAPI_SW_TEMP_RESP,
 *PTR_SMAPI_SW_TEMP_RESP;

/**
 * @brief - API 'Get Switch (Chip) Temperature Sensor V2' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_SW_TEMP_V2
 **/
typedef SMAPI_CMD_REQ_WITH_NO_PARAMS SMAPI_SW_TEMP_REQ_V2, *PTR_SMAPI_SW_TEMP_REQ_V2;

/**
 * @brief - API 'Get Switch (Chip) Temperature Sensor V2' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_SW_TEMP_V2
 **/
typedef struct _SMAPI_SW_TEMP_RESP_V2
{
    S32                         TempInCelsius;          /**< Chip Temperature */
    U32                         Status;                 /**< Operation Status @see SMAPI_VTMON_STATUS */
} SMAPI_SW_TEMP_RESP_V2,
 *PTR_SMAPI_SW_TEMP_RESP_V2;

/**
 * @brief - API 'Get Switch Manufacturing Info' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_SW_MFG_INFO
 **/
typedef struct _SMAPI_SW_MFG_INFO_REQ
{
    SMAPI_SWITCH_ID     SwitchId;               /**< Switch Id */
    U16                 Reserved;               /**< Reserved */
} SMAPI_SW_MFG_INFO_REQ,
 *PTR_SMAPI_SW_MFG_INFO_REQ;

/**
 * @brief - Chip version number field mask
 *
 * @note  - API Op-code corresponding to this definition is SMAPI_CMD_GET_SW_MFG_INFO
 **/
#define CHIP_SEC_VER_NUM_FIELD_MASK             0x7F

/**
 * @brief - Switch Manufacturing Info
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_SW_MFG_INFO
 **/
typedef struct _SMAPI_SW_MFG_INFO
{
    U8      ChipSecure : 1;                                               /**< 1: Secure, 0: Non-Secure */
    U8      ChipSecVerNum : 7;                                            /**< Chip SVN; Should be same as bits in CHIP_SEC_VER_NUM_FIELD_MASK */
    U8      ChipRev;                                                      /**< Chip Rev Level */
    U16     ChipID;                                                       /**< Chip ID */
    U16     ChipType;                                                     /**< Chip Type */
    U16     NumLanes;                                                     /**< No. of lanes, 0xFFFF represents Unknown */
    U32     Reserved;                                                     /**< Reserved */
    U8      VendorID[SMAPI_MFG_CONFIG_VENDOR_ID_LEN];                     /**< Vendor ID - String not NULL terminated */
    U8      ProductID[SMAPI_MFG_CONFIG_PRODUCT_ID_LEN];                   /**< Product ID - String not NULL terminated */
    U8      ProdRevLevel[SMAPI_MFG_CONFIG_PRODUCT_REV_LEVEL_LEN];         /**< Product Revision Level - String not NULL terminated */
    U8      VendSpecData[SMAPI_MFG_CONFIG_VENDOR_SPECIFIC_LEN];           /**< Vendor Specific Data - String not NULL terminated */
} SMAPI_SW_MFG_INFO,
 *PTR_SMAPI_SW_MFG_INFO;

/**
 * @brief - API 'Get Switch Manufacturing Info' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_SW_MFG_INFO
 **/
typedef struct _SMAPI_SW_MFG_INFO_RESP
{
    U16                 Status;             /**< Operation Status */
    U16                 Reserved;           /**< Reserved */
    SMAPI_SW_MFG_INFO   SwMfgInfo;          /**< struct of type SMAPI_SW_MFG_INFO */
} SMAPI_SW_MFG_INFO_RESP,
 *PTR_SMAPI_SW_MFG_INFO_RESP;

/**
 * @brief - API 'Get Switch Manufacturing Info V2' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_SW_MFG_INFO_V2
 **/
typedef SMAPI_CMD_REQ_WITH_NO_PARAMS SMAPI_SW_MFG_INFO_REQ_V2, *PTR_SMAPI_SW_MFG_INFO_REQ_V2;

/**
 * @brief - API 'Get Switch Manufacturing Info V2' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_SW_MFG_INFO_V2
 **/
typedef struct _SMAPI_SW_MFG_INFO_RESP_V2
{
    U16                 Status;             /**< Operation Status */
    U16                 Reserved;           /**< Reserved */
    SMAPI_SW_MFG_INFO   SwMfgInfo;          /**< struct of type SMAPI_SW_MFG_INFO */
} SMAPI_SW_MFG_INFO_RESP_V2,
 *PTR_SMAPI_SW_MFG_INFO_RESP_V2;

/**
 * @brief - Enum on supported values for RequestType field in SMAPI_SW_INSTANCEID_REQ
 **/
typedef enum _SMAPI_SW_INSTANCEID_REQ_TYPE
{
    SMAPI_MULTISWITCH_INSTANCEID_REQ   = 0,     /**< Switch InstanceId request */
    SMAPI_MULTISWITCH_PAGE_INFO_REQ    = 1      /**< MFG page (E025) contents request */
} SMAPI_SW_INSTANCEID_REQ_TYPE;


/**
 * @brief - API 'Get Switch InstanceId' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_SW_INSTANCE_ID
 **/
typedef struct _SMAPI_SW_INSTANCEID_REQ
{
    U8              RequestType;            /**< Request code, see SMAPI_SW_INSTANCEID_REQ_TYPE */
    U8              Reserved0[3];           /**< Reserved */
    U32             Reserved1;              /**< Reserved */
} SMAPI_SW_INSTANCEID_REQ,
 *PTR_SMAPI_SW_INSTANCEID_REQ;


/**
 * @brief - API 'Get Switch InstanceId' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_SW_INSTANCE_ID
 **/
typedef struct _SMAPI_SW_INSTANCEID_RESP
{
    U16 Status;                         /**< Operation Status */
    U16 Reserved0;                      /**< Reserved */
    union
    {
        struct
        {
            U16     VendorID;           /**< PCIe Vendor ID */
            U16     DeviceID;           /**< PCIe Device ID */
            U16     SubsystemVendorID;  /**< PCIe Subsystem Vendor ID */
            U16     SubsystemDeviceID;  /**< PCIe Subsystem Device ID */
            U16     InstanceID;         /**< The Instance ID of the switch, determined by the Method chosen in MFG */
            U16     Reserved1;          /**< Reserved */
            U32     Reserved2[2];       /**< Reserved */
        } switchId;
        struct
        {
            U8      MethodOption;       /**< Method option value in MFG */
            U8      Reserved3;          /**< Reserved */
            U16     SwInstanceId;       /**< Value in InstanceId field in MFG */
            U32     GPIOpins[2];        /**< Value in GPIOpins fields in MFG */
            U32     Reserved4[2];       /**< Reserved */
        } pageInfo;
        U32     DWord[5];
    } u;
} SMAPI_SW_INSTANCEID_RESP,
 *PTR_SMAPI_SW_INSTANCEID_RESP;

/**
 * @brief - Read write request and response buffers header size definitions
 *
 * @note  - API Op-code corresponding to these definitions is SMAPI_CMD_RW_BUFF_ACCESS
 **/
#define RW_BUFF_REQ_HEADER_SIZE sizeof(SMAPI_SW_RW_BUFF_ACCESS_REQ_HDR)
#define RW_BUFF_RSP_HEADER_SIZE sizeof(SMAPI_SW_RW_BUFF_ACCESS_RSP_HDR)

/**
 * @brief - Enum on supported values for Type field in RW buffer access request
 *
 * @note  - API Op-code corresponding to this enumeration data type is SMAPI_CMD_RW_BUFF_ACCESS
 **/
typedef enum _SMAPI_RW_BUFFER_PAYLOAD_TYPE
{
    SMAPI_RW_BUFFER_PAYLOAD_INLINE   = 0,  /**< RW buffer payload in inline */
    SMAPI_RW_BUFFER_PAYLOAD_INDIRECT = 1   /**< RW buffer payload is indirect (via SGEs) */
} SMAPI_RW_BUFFER_ACCESS_PAYLOAD_TYPE;

/**
 * @brief - API 'Get RW Buffer Access' Request
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_RW_BUFF_ACCESS
 **/
typedef struct _SMAPI_SW_RW_BUFF_ACCESS_REQ_HDR
{
    U32                Offset;                 /**< Offset within application payload */
    U16                BufferId;               /**< Buffer Id */
    U8                 Mode;                   /**< Mode , use same as scsi mode */
    U8                 Operation : 7;            /**< Read or Write operation */
    U8                 Type : 1;                 /**< Payload type - Inline=0/Indirect (via SGEs)=1 */
} SMAPI_SW_RW_BUFF_ACCESS_REQ_HDR,
 *PTR_SMAPI_SW_RW_BUFF_ACCESS_REQ_HDR;

/**
 * @brief - RW Buffer access indirect SGL access structure
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_RW_BUFF_ACCESS
 **/
typedef struct _SMAPI_RW_BUFF_ACCESS_INDIRECT_PAYLOAD
{
    U32 Size;
    U32 BufferAddrLo;
    U32 BufferAddrHi;
} SMAPI_RW_BUFF_ACCESS_INDIRECT_PYLD,
 *PTR_SMAPI_RW_BUFF_ACCESS_INDIRECT_PYLD;

/**
 * @brief - MMax SGE's for read write buffer
 *
 * @detail Maximum SGEs allowed in a indirect RW Buffer access
 *         3 SGEs are allowed so we can fit in a single MCPU message
 **/
#define SMAPI_RW_BUFF_MAX_SGE          3

/**
 * @brief - RW Buffer access request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_RW_BUFF_ACCESS
 **/
typedef struct _SMAPI_SW_RW_BUFF_ACCESS_REQ
{
    SMAPI_SW_RW_BUFF_ACCESS_REQ_HDR hdr;
    union
    {
        U8 Payload[1];  /* The request payload for inline data */
        SMAPI_RW_BUFF_ACCESS_INDIRECT_PYLD Sgl[SMAPI_RW_BUFF_MAX_SGE]; /* Indirect data in SGEs */
    }u;
} SMAPI_SW_RW_BUFF_ACCESS_REQ,
 *PTR_SMAPI_SW_RW_BUFF_ACCESS_REQ;

/**
 * @brief - API 'Get RW Buffer Access' Response
 *
 * @note  - API Op-codes corresponding to this structure are SMAPI_CMD_RW_BUFF_ACCESS
 *          and SMAPI_CMD_RW_BUFF_ACCESS_V2
 **/
typedef struct _SMAPI_SW_RW_BUFF_ACCESS_RSP_HDR
{
    U32                Offset;                 /**< Offset within application payload */
    U16                BufferID;               /**< Buffer Id */
    U16                RwBuffStatus;           /**< RW Buffer Status */
} SMAPI_SW_RW_BUFF_ACCESS_RSP_HDR,
 *PTR_SMAPI_SW_RW_BUFF_ACCESS_RSP_HDR;

/**
 * @brief - Read write buffer access response structure definition
 *
 * @note  - API Op-codes corresponding to this structure are SMAPI_CMD_RW_BUFF_ACCESS
 *          and SMAPI_CMD_RW_BUFF_ACCESS_V2
 **/
typedef struct _SMAPI_RW_BUFF_ACCESS_RSP
{
    SMAPI_SW_RW_BUFF_ACCESS_RSP_HDR hdr;
    U8 Payload[1];
} SMAPI_SW_RW_BUFF_ACCESS_RSP,
 *PTR_SMAPI_SW_RW_BUFF_ACCESS_RSP;

/**
 * @brief - RW Buffer access request V2
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_RW_BUFF_ACCESS_V2
 **/
 typedef struct _SMAPI_SW_RW_BUFF_ACCESS_REQ_HDR_V2
{
    U32               Offset;                 /**< Offset within application payload */
    U16               BufferId;               /**< Buffer Id */
    U8                Mode;                   /**< Mode , use same as scsi mode */
    U8                Operation : 7;          /**< Read or Write operation */
    U8                Type : 1;               /**< Payload type - Inline=0/Indirect (via SGEs)=1 */
    U32               Size;                   /**< Size of data requested in bytes */
    U32               Reserved[4];            /**< Reserved */
} SMAPI_SW_RW_BUFF_ACCESS_REQ_HDR_V2,
 *PTR_SMAPI_SW_RW_BUFF_ACCESS_REQ_HDR_V2;

/**
 * @brief - API 'Get RW Buffer Access' Request V2
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_RW_BUFF_ACCESS_V2
 **/
typedef struct _SMAPI_SW_RW_BUFF_ACCESS_REQ_V2
{
    SMAPI_SW_RW_BUFF_ACCESS_REQ_HDR_V2 hdr;
    union
    {
        U8 Payload[1];                                                  /**< The request payload for inline data */
        SMAPI_RW_BUFF_ACCESS_INDIRECT_PYLD Sgl[SMAPI_RW_BUFF_MAX_SGE];  /**< Indirect data in SGEs */
    }u;
} SMAPI_SW_RW_BUFF_ACCESS_REQ_V2,
 *PTR_SMAPI_SW_RW_BUFF_ACCESS_REQ_V2;

/*****************************************
 * @note Performance Counters Structures
 ****************************************/

/**
 * @brief - Performance Counters
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_PORT_PERF_CNTRS
 **/
typedef struct _SMAPI_GENERIC_PERF_COUNTERS
{
    U32 PostedHeader;               /**< Number of Posted Headers */
    U32 PostedDW;                   /**< Number of Posted Dwords */
    U32 NonpostedHeader;            /**< Number of Nonposted Headers */
    U32 NonpostedDW;                /**< Number of Nonposted Dwords */
    U32 CplHeader;                  /**< Number of Completion Headers */
    U32 CplDW;                      /**< Number of Completion Dwords */
    U32 Dllp;                       /**< Number of DLLP */
} SMAPI_GENERIC_PERF_COUNTERS,
 *PTR_SMAPI_GENERIC_PERF_COUNTERS;

/**
 * @brief - Ingress and Egress Performance Counters
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_PORT_PERF_CNTRS
 **/
typedef struct _SMAPI_PERF_COUNTERS
{
    SMAPI_GENERIC_PERF_COUNTERS Ingress;        /**< Ingress performance counters */
    SMAPI_GENERIC_PERF_COUNTERS Egress;         /**< Egress performance counters */
} SMAPI_PERF_COUNTERS,
 *PTR_SMAPI_PERF_COUNTERS;

/**
 * @brief - Performance Monitor Performance Properties for a port
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_PORT_PERF_CNTRS
 **/
typedef struct _SMAPI_PERF_PROP
{
    U8                      PortNumber;          /**< Port Number */
    U8                      LinkWidth;           /**< PCIe lanes negotiated for link */
    U8                      LinkSpeed;           /**< PCIe link speed */
    U8                      Reserved;            /**< Reserved */
    SMAPI_PERF_COUNTERS     Counters;            /**< Current Counters */
} SMAPI_PERF_PROP,
 *PTR_SMAPI_PERF_PROP;

/**
 * @brief - API 'Get Port Performance Counters' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_PORT_PERF_CNTRS
 **/
typedef struct _SMAPI_CMD_PORT_PERF_REQ
{
    SMAPI_PORT_GID         PortGID;               /**< Port GID whose Performance Counters are requested */
} SMAPI_CMD_PORT_PERF_REQ,
 *PTR_SMAPI_CMD_PORT_PERF_REQ;

/**
 * @brief - API 'Get Port Performance Counters' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_PORT_PERF_CNTRS
 **/
typedef struct _SMAPI_CMD_PORT_PERF_RSP
{
    U16                         Status;           /**< Operation Status */
    U16                         Reserved;         /**< Reserved */
    struct {
        U32     low32;                            /**< lower 32 bits */
        U32     high32;                           /**< upper 32 bits */
    } TimeStamp;                                  /**< timestamp */
    SMAPI_PERF_PROP             PerfProp;         /**< Performance Properties */
} SMAPI_CMD_PORT_PERF_RSP,
 *PTR_SMAPI_CMD_PORT_PERF_RSP;

/**
 * @brief - SMAPI Address Traps Query Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_QUERY_ADDRTRAP
 **/
typedef struct _SMAPI_QUERY_ADDRTRAP_REQ
{
    U8            Station;              /**< Station to query for address traps, 0x00 */
    U8            Reserved;             /**< Reserved, 0x01 */
    U16           AddrTrapIdx;          /**< AddrTrapIdx to query , 0x02 */
} SMAPI_QUERY_ADDRTRAP_REQ,
 *PTR_SMAPI_QUERY_ADDRTRAP_REQ;

/**
 * @brief - TrapSource is 3 bits field, so max value allowed is 0x7
 *
 * @note  - API Op-code corresponding to this enumeration data type is SMAPI_CMD_QUERY_ADDRTRAP
 **/
typedef enum _SMAPI_ADDRESS_TRAP_SOURCE
{
    SMAPI_ADDRESS_TRAP_SOURCE_UNUSED = 0x0,  // AddrTrap Entry is not used (free)
    SMAPI_ADDRESS_TRAP_SOURCE_STD    = 0x1,  // AddrTrap Entry is used by regular Bar
    SMAPI_ADDRESS_TRAP_SOURCE_P2P    = 0x2,  // AddrTrap Entry is used by P2P
    SMAPI_ADDRESS_TRAP_SOURCE_SRIOV  = 0x3,  // AddrTrap Entry is used by Sriov Bar
    SMAPI_ADDRESS_TRAP_SOURCE_USER   = 0x4,  // AddrTrap Entry is used by User
    SMAPI_ADDRESS_TRAP_SOURCE_MAX    = 0x7   // Max allowed value for 3 bits field
} SMAPI_ADDRESS_TRAP_SOURCE;

/**
 * @brief - SMAPI Address Traps User Info
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_QUERY_ADDRTRAP
 **/
typedef struct _SMAPI_ADDR_TRAP_USER_INFO
{
    U8   Station;                          /**< Station for address trap, 0x04 */
    U8   StnPort;                          /**< Station port where address trap is located, calculate port by (Station * 16) + StnPort, 0x05 */
    U16  AddrTrapIndex;                    /**< Address trap index within the station, 0x06 */
    U8   AutoDelete : 1;                   /**< Only applied for user created traps, TRUE = Firmware delete traps when EP is reset or removed */
    U8   TrapSource : 3;                   /**< Maps to SMAPI_ADDRESS_TRAP_SOURCE, 0 Unused, 1 STD, 2 P2P, 3 Sriov, 4 User */
                                           /**< If SMAPI_ADDRESS_TRAP_SOURCE is changed in the future, usage of this field require translation */
    U8   Reserved : 4;
    U8   DestGblBus;                       /**< Destination Global bus, 0x09  */
    U8   DestDomain;                       /**< Destination Domain, 0x0A  */
    U8   PowOfTwoTrapSize;                 /**< Power of Two Address Trap Size, 0x0B */
                                           /**< For 1MB = 0x100000, this value should be 20 (Decimal) */
    struct {
        U32     low32;                     /**< lower 32 bits */
        U32     high32;                    /**< upper 32 bits */
    } HostAddress;                         /**< Address Trap Host Address */
    struct {
        U32     low32;                     /**< lower 32 bits */
        U32     high32;                    /**< upper 32 bits */
    } GblAddress;                          /**< Remapped Global address for TLP hitting host address */
} SMAPI_ADDR_TRAP_USER_INFO,
 *PTR_SMAPI_ADDR_TRAP_USER_INFO;

/**
 * @brief - SMAPI Address Traps Query Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_QUERY_ADDRTRAP
 **/
typedef struct _SMAPI_QUERY_ADDRTRAP_RESP
{
    U16                            Status;         /**< of type SMAPI_STATUS_CODE, offset 0x00 */
    U16                            Reserved;       /**< Reserved, 0x02 */
    SMAPI_ADDR_TRAP_USER_INFO      AddrTrapDetail; /**< Address Trap Detail readable by user, 0x04 */
} SMAPI_QUERY_ADDRTRAP_RESP,
 *PTR_SMAPI_QUERY_ADDRTRAP_RESP;

 /**
 * @brief - SMAPI Address Traps extended Query Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_QUERY_ADDRTRAP_EX
 **/
typedef struct _SMAPI_QUERY_ADDRTRAP_REQ_EX
{
    U8            Station;                 /**< Station to query for address traps, offset 0x00 */
    U8            Flag;                    /**< Reserved Flag, offset 0x01 */
    U16           AddrTrapIdx;             /**< AddrTrapIdx to query , offset 0x02 */
} SMAPI_QUERY_ADDRTRAP_REQ_EX,
 *PTR_SMAPI_QUERY_ADDRTRAP_REQ_EX;

/**
 * @brief - SMAPI Address Traps User Info with ReqId and ReqIdMask
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_QUERY_ADDRTRAP_EX
 **/
typedef struct _SMAPI_ADDR_TRAP_USER_INFO_EX
{
    U8   Station;                          /**< Station for address trap, offset 0x04 */
    U8   StnPort;                          /**< Station port where address trap is located, calculate port by (Station * 16) + StnPort,  offset 0x05 */
    U16  AddrTrapIndex;                    /**< Address trap index within the station, offset 0x06 */
    U8   AutoDelete :1;                    /**< Only applied for user created traps, TRUE = Firmware delete traps when EP is reset or removed */
    U8   TrapSource :3;                    /**< Maps to SMAPI_ADDRESS_TRAP_SOURCE, 0 Unused, 1 STD, 2 P2P, 3 Sriov, 4 User */
                                           /**< If SMAPI_ADDRESS_TRAP_SOURCE is changed in the future, usage of this field require translation */
    U8   Reserved   :4;
    U8   DestGblBus;                       /**< Destination Global bus, offset 0x09  */
    U8   DestDomain;                       /**< Destination Domain, offset 0x0A  */
    U8   PowOfTwoTrapSize;                 /**< Power of Two Address Trap Size, offset 0x0B */
                                           /**< For 1MB = 0x100000, this value should be 20 (Decimal) */
    struct {
        U32     low32;                     /**< lower 32 bits */
        U32     high32;                    /**< upper 32 bits */
    } HostAddress;                         /**< Address Trap Host Address */
    struct {
        U32     low32;                     /**< lower 32 bits */
        U32     high32;                    /**< upper 32 bits */
    } GblAddress;                          /**< Remapped Global address for TLP hitting host address */
    U32  ReqId;                            /**< U16 ReqId field for address trap, upper U16 should be 0 */
    U32  ReqIdMask;                        /**< U16 ReqIdMask field for address trap, upper U16 should be 0 */
                                           /**< For P2P usage, ReqId should be requester EP Global BDF */
                                           /**< ReqId/ReqIdMask should not have bits set at the same time, this is invalid setting (FW report error). */
                                           /**< ReqId and ReqIdMask usage:                            */
                                           /**< [ReqId, ReqIdMask,  Incoming data 0/1 => Hit/Not Hit] */
                                           /**<      0,         0,                0/1 => Hit/Hit      */
                                           /**<      0,         1,                0/1 => Hit/Not Hit  */
                                           /**<      1,         0,                0/1 => Not Hit/Hit  */
                                           /**<      1,         1,            invalid setting        */
} SMAPI_ADDR_TRAP_USER_INFO_EX,
 *PTR_SMAPI_ADDR_TRAP_USER_INFO_EX;

 /**
 * @brief - SMAPI Address Traps Query Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_QUERY_ADDRTRAP_RESP_EX
 **/
typedef struct _SMAPI_QUERY_ADDRTRAP_RESP_EX
{
    U16                               Status;         /**< SMAPI_STATUS_CODE, offset 0x00 */
    U8                                Reserved[6];    /**< Reserved, offset 0x02 */
    SMAPI_ADDR_TRAP_USER_INFO_EX      AddrTrapDetail; /**< Address Trap Detail readable by user, offset 0x04 */
} SMAPI_QUERY_ADDRTRAP_RESP_EX,
 *PTR_SMAPI_QUERY_ADDRTRAP_RESP_EX;

/**
 * @brief - SMAPI Address Traps Query Request, Version 2
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_QUERY_ADDRTRAP_V2
 **/
typedef struct _SMAPI_QUERY_ADDRTRAP_REQ_V2
{
    U8            Station;                 /**< Station to query for address traps */
    U8            Flag;                    /**< Reserved Flag */
    U16           AddrTrapIdx;             /**< AddrTrapIdx to query */
} SMAPI_QUERY_ADDRTRAP_REQ_V2,
 *PTR_SMAPI_QUERY_ADDRTRAP_REQ_V2;

/**
 * @brief - SMAPI Address Traps User Info Version 2
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_QUERY_ADDRTRAP_V2
 **/
typedef struct _SMAPI_ADDRTRAP_USER_INFO_V2
{
    U8   Station;                          /**< Station for address trap */
    U8   StnPort;                          /**< Station port where address trap is located, calculate port by (Station * 16) + StnPort */
    U16  AddrTrapIndex;                    /**< Address trap index within the station */
    U8   AutoDelete :1;                    /**< Only applied for user created traps, TRUE = Firmware delete traps when EP is reset or removed */
    U8   TrapSource :3;                    /**< Maps to SMAPI_ADDRESS_TRAP_SOURCE, 0 Unused, 1 STD, 2 P2P, 3 Sriov, 4 User */
                                           /**< If SMAPI_ADDRESS_TRAP_SOURCE is changed in the future, usage of this field require translation */
    U8   Reserved   :4;
    U8   Reserved1;
    U16  DestId;
    U8   Reserved2;
    U8   PowOfTwoTrapSize;                 /**< Power of Two Address Trap Size */
                                           /**< For 1MB = 0x100000, this value should be 20 (Decimal) */
    U16  Reserved3;
    struct {
        U32     low32;                     /**< lower 32 bits */
        U32     high32;                    /**< upper 32 bits */
    } HostAddress;                         /**< Address Trap Host Address */
    struct {
        U32     low32;                     /**< lower 32 bits */
        U32     high32;                    /**< upper 32 bits */
    } RemapAddress;                        /**< Remapped address for TLP hitting host address */
    U32  ReqId;                            /**< U16 ReqId field for address trap, upper U16 should be 0 */
    U32  ReqIdMask;                        /**< U16 ReqIdMask field for address trap, upper U16 should be 0 */
                                           /**< For P2P usage, ReqId should be requester EP Global BDF */
                                           /**< ReqId/ReqIdMask should not have bits set at the same time, this is invalid setting (FW report error). */
                                           /**< ReqId and ReqIdMask usage:                            */
                                           /**< [ReqId, ReqIdMask,  Incoming data 0/1 => Hit/Not Hit] */
                                           /**<      0,         0,                0/1 => Hit/Hit      */
                                           /**<      0,         1,                0/1 => Hit/Not Hit  */
                                           /**<      1,         0,                0/1 => Not Hit/Hit  */
                                           /**<      1,         1,            invalid setting        */
} SMAPI_ADDRTRAP_USER_INFO_V2,
 *PTR_SMAPI_ADDRTRAP_USER_INFO_V2;


 /**
 * @brief - SMAPI Address Traps Query Response, Version 2
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_QUERY_ADDRTRAP_V2
 **/
typedef struct _SMAPI_QUERY_ADDRTRAP_RESP_V2
{
    U16                               Status;         /**< SMAPI_STATUS_CODE */
    U8                                Reserved[6];    /**< Reserved */
    SMAPI_ADDRTRAP_USER_INFO_V2      AddrTrapDetail; /**< Address Trap Detail readable by user */
} SMAPI_QUERY_ADDRTRAP_RESP_V2,
 *PTR_SMAPI_QUERY_ADDRTRAP_RESP_V2;

/**
 * @brief - SMAPI Address Traps Delete Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_DELETE_ADDRTRAP
 **/
typedef struct _SMAPI_DELETE_ADDRTRAP_REQ
{
    U8            Station;              /**< Station for AddrTrapIdx, 0x00 */
    U8            Reserved;             /**< Reserved, 0x01 */
    U16           AddrTrapIdx;          /**< AddrTrapIdx to delete, 0x02 */
} SMAPI_DELETE_ADDRTRAP_REQ,
 *PTR_SMAPI_DELETE_ADDRTRAP_REQ;

/**
 * @brief - SMAPI Address Traps Delete Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_DELETE_ADDRTRAP
 **/
typedef struct _SMAPI_DELETE_ADDRTRAP_RESP
{
    U16           Status;               /**< of type SMAPI_STATUS_CODE, 0x00 */
    U16           Reserved;             /**< Reserved, 0x02 */
} SMAPI_DELETE_ADDRTRAP_RESP,
 *PTR_SMAPI_DELETE_ADDRTRAP_RESP;

/**
 * @brief - SMAPI Address Traps Add Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_ADD_ADDRTRAP
 **/
typedef struct _SMAPI_ADD_ADDRTRAP_REQ
{
    struct {
        U32     low32;                  /**< lower 32 bits */
        U32     high32;                 /**< upper 32 bits */
    } HostAddr;                         /**< Host address to be added for Address Trap, 0x00~0x07 */
    struct {
        U32     low32;                  /**< lower 32 bits */
        U32     high32;                 /**< upper 32 bits */
    } GblAddr;                          /**< Remapped Global address for TLP hitting host address, 0x08~0x0F */
    U8            PowOfTwoTrapSize;     /**< Power of Two Address Trap Size, 0x10 */
                                        /**< For 1MB = 0x100000, this value should be 20 (Decimal) */
    U8            DestGblBus;           /**< Destination Global bus, 0x11  */
    U8            DestDomain;           /**< Destination Domain, 0x12  */
    U8            Reserved;             /**< Reserved, 0x13  */
    U16           AddrTrapPort;         /**< Port that user wants to add address trap, 0x14 */
    U16           Reserved2;            /**< Reserved2, 0x16  */
    U32           Flags;                /**< [31:1] Reserved2, [0] AutoDelete, 0x18 */
                                        /**< AutoDelete: Traps created with this request will be automatically detected and */
                                        /**                     deleted by Firmware when EP is reset, host clear synthetic bar, or DSP link down. */
                                        /**                     User is responsible to re-create traps after EP is restored, or DSP link up */
    U8            pad[4];               /**< pad for alignment */
} SMAPI_ADD_ADDRTRAP_REQ,
 *PTR_SMAPI_ADD_ADDRTRAP_REQ;

/**
 * @brief - SMAPI Address Traps Add Extended Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_ADD_ADDRTRAP_EX
 **/
typedef struct _SMAPI_ADD_ADDRTRAP_REQ_EX
{
    struct {
        U32     low32;                  /**< lower 32 bits */
        U32     high32;                 /**< upper 32 bits */
    } HostAddr;                         /**< Host address to be added for Address Trap, 0x00~0x07 */
    struct {
        U32     low32;                  /**< lower 32 bits */
        U32     high32;                 /**< upper 32 bits */
    } GblAddr;                          /**< Remapped Global address for TLP hitting host address, 0x08~0x0F */
    U8            PowOfTwoTrapSize;     /**< Power of Two Address Trap Size, 0x10 */
                                        /**< For 1MB = 0x100000, this value should be 20 (Decimal) */
    U8            DestGblBus;           /**< Destination Global bus, 0x11  */
    U8            DestDomain;           /**< Destination Domain, 0x12  */
    U8            Reserved;             /**< Reserved, 0x13  */
    U16           AddrTrapPort;         /**< Port that user wants to add address trap, 0x14 */
    U16           Reserved2;            /**< Reserved2, 0x16  */
    U32           Flags;                /**< [31:1] Reserved2, [0] AutoDelete, 0x18 */
                                        /**< AutoDelete: Traps created with this request will be automatically detected and */
                                        /**                     deleted by Firmware when EP is reset, host clear synthetic bar, or DSP link down. */
                                        /**                     User is responsible to re-create traps after EP is restored, or DSP link up */
    U32           ReqId;                /**< U16 ReqId field for address trap, upper U16 should be 0 */
    U32           ReqIdMask;            /**< U16 ReqIdMask field for address trap, upper U16 should be 0 */
                                        /**< For P2P usage, ReqId should be requester EP Global BDF */
                                        /**< ReqId/ReqIdMask should not have bits set at the same time, this is invalid setting (FW report error). */
                                        /**< ReqId and ReqIdMask usage:                            */
                                        /**< [ReqId, ReqIdMask,  Incoming data 0/1 => Hit/Not Hit] */
                                        /**<      0,         0,                0/1 => Hit/Hit      */
                                        /**<      0,         1,                0/1 => Hit/Not Hit  */
                                        /**<      1,         0,                0/1 => Not Hit/Hit  */
                                        /**<      1,         1,            invalid setting        */
    U8            pad[4];               /**< pad for alignment */
} SMAPI_ADD_ADDRTRAP_REQ_EX,
 *PTR_SMAPI_ADD_ADDRTRAP_REQ_EX;

/**
 * @brief - SMAPI Address Traps Add Response
 *
 * @note  - API Op-codes corresponding to this response structure are SMAPI_CMD_ADD_ADDRTRAP, SMAPI_CMD_ADD_ADDRTRAP_EX
 **/
typedef struct _SMAPI_ADD_ADDRTRAP_RESP
{
    U16           Status;               /**< Returned Status of type SMAPI_STATUS_CODE, 0x00 */
    U8            Station;              /**< Station where address trap is created, 0x02 */
    U8            Reserved;             /**< Reserved, 0x03 */
    U16           AddrTrapIdx;          /**< Address Trap Index within the station, 0x04 */
    U16           Reserved2;            /**< Reserved2, 0x06 */
} SMAPI_ADD_ADDRTRAP_RESP,
 *PTR_SMAPI_ADD_ADDRTRAP_RESP;

/**
 * @brief - SMAPI Address Traps Add Request, Version 2
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_ADD_ADDRTRAP_V2
 **/
typedef struct _SMAPI_ADD_ADDRTRAP_REQ_V2
{
    struct {
        U32     low32;                  /**< lower 32 bits */
        U32     high32;                 /**< upper 32 bits */
    } HostAddr;                         /**< Host address to be added for Address Trap */
    struct {
        U32     low32;                  /**< lower 32 bits */
        U32     high32;                 /**< upper 32 bits */
    } RemapAddr;                        /**< Remapped Address */
    U8            PowOfTwoTrapSize;     /**< Power of Two Address Trap Size */
                                        /**< For 1MB = 0x100000, this value should be 20 (Decimal) */
    U8            Reserved1;
    U16           DestId;               /**< Destination ID as the opaque value and could be retrieved through SMAPI_CMD_GET_DEST_ID */
    U16           AddrTrapPort;         /**< Port that user wants to add address trap */
    U16           Reserved2;            /**< Reserved2  */
    U32           Flags;                /**< [31:1] Reserved2, [0] AutoDelete */
                                        /**< AutoDelete: Traps created with this request will be automatically detected and */
                                        /**                     deleted by Firmware when EP is reset, host clear synthetic bar, or DSP link down. */
                                        /**                     User is responsible to re-create traps after EP is restored, or DSP link up */
    U32           ReqId;                /**< U16 ReqId field for address trap, upper U16 should be 0 */
    U32           ReqIdMask;            /**< U16 ReqIdMask field for address trap, upper U16 should be 0 */
                                        /**< For P2P usage, ReqId should be requester EP Global BDF */
                                        /**< ReqId/ReqIdMask should not have bits set at the same time, this is invalid setting (FW report error). */
                                        /**< ReqId and ReqIdMask usage:                            */
                                        /**< [ReqId, ReqIdMask,  Incoming data 0/1 => Hit/Not Hit] */
                                        /**<      0,         0,                0/1 => Hit/Hit      */
                                        /**<      0,         1,                0/1 => Hit/Not Hit  */
                                        /**<      1,         0,                0/1 => Not Hit/Hit  */
                                        /**<      1,         1,            invalid setting        */
    U8            pad[4];               /**< pad for alignment */
} SMAPI_ADD_ADDRTRAP_REQ_V2,
 *PTR_SMAPI_ADD_ADDRTRAP_REQ_V2;

/**
 * @brief - SMAPI Address Traps Add Response, Version 2
 *
 * @note  - API Op-codes corresponding to this response structure are SMAPI_CMD_ADD_ADDRTRAP_V2
 **/
typedef struct _SMAPI_ADD_ADDRTRAP_RESP_V2
{
    U16           Status;               /**< Returned Status of type SMAPI_STATUS_CODE, 0x00 */
    U8            Station;              /**< Station where address trap is created, 0x02 */
    U8            Reserved;             /**< Reserved, 0x03 */
    U16           AddrTrapIdx;          /**< Address Trap Index within the station, 0x04 */
    U16           Reserved2;            /**< Reserved2, 0x06 */
} SMAPI_ADD_ADDRTRAP_RESP_V2,
 *PTR_SMAPI_ADD_ADDRTRAP_RESP_V2;

/**
 * @brief - SMAPI Query Choice DLUT Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_QUERY_CHOICE_DLUT
 **/
typedef struct _SMAPI_QUERY_CHOICE_DLUT_REQ
{
    U8            Station;              /**< Station to query for Choice and Dlut registers, 0x00 */
    U8            Reserved[3];          /**< Reserved, 0x01 */
} SMAPI_QUERY_CHOICE_DLUT_REQ,
 *PTR_SMAPI_QUERY_CHOICE_DLUT_REQ;

/**
 * @brief - SMAPI DLUT Choice
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_MODIFY_DLUT and
 **/
typedef struct _SMAPI_DLUT_CHOICE
{
    U8 StnPort0Choice : 4;                   /**< 1x16 config: StnPort 0~15 choice index, 2x8 config: StnPort 0~7 choice index */
                                             /**< 4x4 config: StnPort 0~3 choice index, 8x2 config: StnPort 0~1,2~3 choice index */
    U8 StnPort4Choice : 4;                   /**< 1x16 config: Unused, 2x8 config: Unused */
                                             /**< 4x4 config: StnPort 4~7 choice index, 8x2 config: StnPort 4~5,6~7 choice index */
    U8 StnPort8Choice : 4;                   /**< 1x16 config: Unused, 2x8 config: StnPort 8~15 choice index */
                                             /**< 4x4 config: StnPort 8~11 choice index, 8x2 config: StnPort 8~9,10~11 choice index */
    U8 StnPort12Choice : 4;                  /**< 1x16 config: Unused, 2x8 config: Unused */
                                             /**< 4x4 config: StnPort 12~15 choice index, 8x2 config: StnPort 12~13,14~15 choice index */
} SMAPI_DLUT_CHOICE,
 *PTR_SMAPI_DLUT_CHOICE;

/**
 * @brief - SMAPI Query Choice DLUT Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_QUERY_CHOICE_DLUT
 **/
typedef struct _SMAPI_QUERY_CHOICE_DLUT_RESP
{
    U16                    Status;             /**< Returned Status of type SMAPI_STATUS_CODE, 0x00*/
    U16                    Reserved;           /**< Reserved, 0x02 */
    U32                    ChoiceRegister[3];  /**< ChoiceRegister[0] for choice 0~3, ChoiceRegister[1] for choice 4~7, ChoiceRegister[2] for choice 8~11, 0x04~0x0F */
    SMAPI_DLUT_CHOICE      DlutChoice[256];    /**< Domain routing choice table form domain 0~255, 0x10~0x20F */
} SMAPI_QUERY_CHOICE_DLUT_RESP,
 *PTR_SMAPI_QUERY_CHOICE_DLUT_RESP;

/**
 * @brief - SMAPI Modify Choice Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_MODIFY_CHOICE
 **/
typedef struct _SMAPI_MODIFY_CHOICE_REQ
{
    U8            Station;              /**< Station to modify choice register, 0x00 */
    U8            ChoiceIndex;          /**< Choice index to modify, 0x01 */
    U8            FabPortNum;           /**< Fabric port to be programmed for that choice index, 0x02 */
    U8            Reserved;             /**< Reserved, 0x03 */
} SMAPI_MODIFY_CHOICE_REQ,
 *PTR_SMAPI_MODIFY_CHOICE_REQ;

/**
 * @brief - SMAPI Modify Choice Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_MODIFY_CHOICE
 **/
typedef struct _SMAPI_MODIFY_CHOICE_RESP
{
    U16           Status;               /**< Returned Status of type SMAPI_STATUS_CODE, 0x00*/
    U16           Reserved;             /**< Reserved, 0x02 */
} SMAPI_MODIFY_CHOICE_RESP,
 *PTR_SMAPI_MODIFY_CHOICE_RESP;

/**
 * @brief - SMAPI Modify DLUT Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_MODIFY_DLUT
 **/
typedef struct _SMAPI_MODIFY_DLUT_REQ
{
    U8              Station;            /**< Station to modify DLUT register, 0x00 */
    U8              DomainId;           /**< Domain Id to update DLUT register, allowed domainId 0~255, 0x01 */
    SMAPI_DLUT_CHOICE DlutChoice;       /**< DLUT choice for DLUT register, 0x02 */
                                        /**< 0xFFFF means to un-select all the station ports'   choice index */
                                        /**< Each digit from low to high means the choice index chosen for station ports 0~3,  */
                                        /**< station ports 4~7, station ports 8~11, station ports 12~15 */
                                        /**< Example: 0x1FF0, means station port 0~3 use choice index 0 and station port 12~15 use choice index 1 */
} SMAPI_MODIFY_DLUT_REQ,
 *PTR_SMAPI_MODIFY_DLUT_REQ;

/**
 * @brief - SMAPI Modify DLUT Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_MODIFY_DLUT
 **/
typedef struct _SMAPI_MODIFY_DLUT_RESP
{
    U16           Status;               /**< Returned Status of type SMAPI_STATUS_CODE, 0x00*/
    U16           Reserved;             /**< Reserved, 0x02 */
} SMAPI_MODIFY_DLUT_RESP,
 *PTR_SMAPI_MODIFY_DLUT_RESP;

/**
 * @note - STRUCTURES and DEFINITIONS FOR MCTP TRANSPORT
 */

/**
 * @brief - SM Message Packet header structure
 **/
typedef struct _SMAPI_MCPU_MSG_PCKT_HDR
{
    U32 MsgLen : 5;                     /**< Length of the message packet in dwords */
    U32 HeaderVersion : 3;              /**< Version of the packet header format */
    U32 SrcDomain : 8;                  /**< Source PCIe domain of the packet */
    U32 SrcId : 8;                      /**< Source ID of the packet.  Value defined by SrcAddrType */
    U32 SrcAddrType : 3;                /**< Source address type of the packet */
    U32 SrcTypeSpecific : 5;            /**< Source address type specific information */

    U32 MsgType : 4;                    /**< Message type (category) of the message packet */
    U32 MsgFlags : 4;                   /**< Message packet related flags */
    U32 DestDomain : 8;                 /**< Destination PCIe domain of the packet */
    U32 DestId : 8;                     /**< Destination ID of the packet.  Value defined by DestAddrType */
    U32 DestAddrType : 3;               /**< Destination address type of the packet */
    U32 DestTypeSpecific : 5;           /**< Destination address type specific information */

    U32 PacketNum : 8;                  /**< Packet number for differentiating packets comprising an MCPU message */
    U32 RequestTag : 8;                 /**< Request tag for all packets comprising an MCPU message */
    U32 MsgTypeSpecific : 16;           /**< Message type specific information.  Value defined by MsgType. */
} SMAPI_MSG_PCKT_HDR,
 *PTR_SMAPI_MSG_PCKT_HDR;

/**
 * @brief - SM Message Packet structure
 **/
typedef struct _SMAPI_MSG_PCKT
{
    SMAPI_MSG_PCKT_HDR  Header;            /**< MCPU message packet header */
    U8                  Payload[1];        /**< MCPU message packet payload (variable length array) */
} SMAPI_MSG_PCKT,
 *PTR_SMAPI_MSG_PCKT;

/**
 * @brief - PRBS Checker Status definitions
 *
 * @note  - API Op-code corresponding to the definitions is SMAPI_CMD_PRBS
 **/
#define SMAPI_PRBS_CHECKER_STATUS_DONE                (1 << 0)
#define SMAPI_PRBS_CHECKER_STATUS_SYNC                (1 << 1)
#define SMAPI_PRBS_CHECKER_STATUS_SYNCLOSS            (1 << 2)
#define SMAPI_PRBS_CHECKER_STATUS_LFSR_ERR            (1 << 3)

/**
 * @brief - SMAPI PRBS Request option enumeration constants
 *
 * @note  - API Op-code corresponding to this enumeration data type is SMAPI_CMD_PRBS
 **/
typedef enum _SMAPI_PRBS_REQ_OPTION {
    SMAPI_PRBS_REQ_OPTION_GENERATE              = 1,            /* PRBS Generate option */
    SMAPI_PRBS_REQ_OPTION_OBSOLETED             = 2,            /* obsoleted */
    SMAPI_PRBS_REQ_OPTION_CHECKER_ENABLE        = 3,            /* PRBS Checker enable option */
    SMAPI_PRBS_REQ_OPTION_READ_CHECKER_STATUS   = 4,            /* PRBS read Checker option */
    SMAPI_PRBS_REQ_OPTION_READ_CHECKER_COUNTER  = 5,            /* PRBS read Checkercounter option */
    SMAPI_PRBS_REQ_OPTION_INJ_SINGLE_BIT_ERROR  = 6,            /* PRBS inject single bit error option */
} SMAPI_PRBS_REQ_OPTION;

/**
 * @brief - PRBS Request Structure
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_PRBS
 **/
typedef struct _SMAPI_PRBS_REQUEST
{
    U8       PrbsOption;                                        /**< 1-Generate PRBS, 2-Check PRBS */
    U8       PrbsPatternOption;                                 /**< 0-PRBS7, 2-PRBS15, 3-PRBS23, 4-PRBS31 */
    U16      Lane;                                              /**< Test lane */
    U16      Rate;                                              /**< 1 - 2.5G, 2 - 5G, 3 - 8G, 4 - 16G  */
    U16      SampleCount[3];                                    /**< Total 48 bits, SampleCount[2] MSB 16 bit */
    U8       Infinite;                                          /**< For PRBS Check, Loop forever */
    U8       PrbsDeviceType;                                    /**<  DeviceType */
    U8       InvertPolarity;                                    /**<  0-not invert polarity, 1-invert polarity */
    U8       WaitIntervalMs;                                    /**<  Wait interval 10ms unit (0 ms up to 2550 ms), after
                                                                      insert a single-bit error into the PRBS generator */
} SMAPI_PRBS_REQUEST,
 *PTR_SMAPI_PRBS_REQUEST;

/**
 * @brief - PRBS response structure
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_PRBS
 **/
typedef struct _SMAPI_PRBS_RESPONSE
{
    U16   PrbsStatus;                                           /**<  PRBS Status */
    U8    PRBSCheckerStatus;                                    /**<  Bit0- indicate if PRBS checker is done.
                                                                      Bit1- indicate if PRBS checker is in sync or not */
    U8    ResultValidNumber;

    struct
    {
        U16  WordCount[3];                                    /**< Total 48 bits, WordCount[2] MSB 16 bit */
        U16  ErrorCount;                                      /**< Number of errors */
    } ErrorResult;
} SMAPI_PRBS_RESPONSE,
 *PTR_SMAPI_PRBS_RESPONSE;

/**
 * @brief - Hardware eye response flag structure
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_HW_EYE_LANE_POLL
 **/
typedef struct _SMAPI_ONE_LANE_HW_EYE_FLAG
{
    U32             LaneActive    : 1;                          /**< 0x01 Lane Active Bit Field */
    U32             PollingDone   : 1;                          /**< check if the lane finish hardware eye test.*/
    U32             PollingAbort  : 1;                          /**< check if the lane aborted hardware eye test.*/
    U32             Reserved30    : 29;                         /**< Reserved bits  */
} SMAPI_ONE_LANE_HW_EYE_FLAG,
 *PTR_SMAPI_ONE_LANE_HW_EYE_FLAG;

/**
 * @brief - Hardware eye merge response structure
 *
 * @note  - API Op-codes corresponding to this structure are SMAPI_CMD_HW_EYE_LANE_START, SMAPI_CMD_HW_EYE_LANE_POLL, SMAPI_CMD_HW_EYE_LANE_GET and SMAPI_CMD_HW_EYE_LANE_CLEAN
 **/
typedef struct _SMAPI_ONE_LANE_HW_EYE
{
    SMAPI_ONE_LANE_HW_EYE_FLAG     Flag;                        /**< Hardware EYE Flags */
    U32  EyeLeft11;                                             /**< Hardware Left eye merge */
    U32  EyeRight11;                                            /**< Hardware Right eye merge */
    U32  EyeUp11;                                               /**< Hardware Top eye merge */
    U32  EyeDown11;                                             /**< Hardware Bottom eye merge */
} SMAPI_ONE_LANE_HW_EYE,
 *PTR_SMAPI_ONE_LANE_HW_EYE;

/**
 * @brief - Hardware eye start request structure
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_HW_EYE_LANE_START
 **/
typedef struct _SMAPI_HWEYE_START_REQUEST
{
    U16 LaneIndex;                                              /**< Requested lane number across the entire switch for Hardware Eye analysis. This refers
                                                                     to the global lane number and NOT the lane number within a specific port or station. */
    U16 TargetBER;                                              /**< Hardware Target BER value */
} SMAPI_HWEYE_START_REQUEST,
 *PTR_SMAPI_HWEYE_START_REQUEST;

/**
 * @brief - Hardware eye generic request structure
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_HW_EYE_LANE_POLL, SMAPI_CMD_HW_EYE_LANE_GET and SMAPI_CMD_HW_EYE_LANE_CLEAN
 **/
typedef struct _SMAPI_HWEYE_REQUEST
{
    U16 LaneIndex;                                              /**< Requested lane number across the entire switch for Hardware Eye analysis. This refers
                                                                     to the global lane number and NOT the lane number within a specific port or station. */
    U16 Reserved;                                               /**< Reserved Field */
} SMAPI_HWEYE_REQUEST,
 *PTR_SMAPI_HWEYE_REQUEST;

/**
 * @brief - Hardware eye generic response structure
 *
 * @note  - API Op-codes corresponding to this response structure are SMAPI_CMD_HW_EYE_LANE_START, SMAPI_CMD_HW_EYE_LANE_POLL, SMAPI_CMD_HW_EYE_LANE_GET and SMAPI_CMD_HW_EYE_LANE_CLEAN
 **/
typedef struct _SMAPI_HWEYE_RESPONSE
{
    U16   HwEyeStatus;                                          /**< HW eye command status */
    U16   Reserved;                                             /**< Reserved */
    SMAPI_ONE_LANE_HW_EYE LaneHwEyeStatus;                      /**< Hardware eye merge response structure */
} SMAPI_HWEYE_RESPONSE,
 *PTR_SMAPI_HWEYE_RESPONSE;

/**
 * @brief - Constants for LTSSM trigger values
 *
 * @note  - API Op-code corresponding to this enum is SMAPI_CMD_LTSSM_SETUP
 **/
typedef enum _SMAPI_LTSSM_TRIGGER_VALUE
{
    /**< LTSSM - Detect state */
    SMAPI_LTSSM_TRIG_DETECT_QUIET               = 0x0,
    SMAPI_LTSSM_TRIG_DETECT_ACTIVE              = 0x1,
    SMAPI_LTSSM_TRIG_DETECT_RATE                = 0x2, /**< Internal state */
    SMAPI_LTSSM_TRIG_DETECT_WAIT12MS            = 0x3, /**< Wait 12 ms */
    SMAPI_LTSSM_TRIG_DETECT_P1_REQ              = 0x4, /**< Internal state. Change TX power to P1 for receiver detect */
    SMAPI_LTSSM_TRIG_DETECT_DONEST              = 0x5, /**< Internal state */
    SMAPI_LTSSM_TRIG_DETECT_P0_REQ              = 0x6, /**< Change TX power to P0 for normal operation */
    SMAPI_LTSSM_TRIG_DETECT_RATEOK              = 0x7,
    SMAPI_LTSSM_TRIG_DETECT_SPCOP               = 0x9,
    SMAPI_LTSSM_TRIG_DETECT_DET_WAIT_P1_ST      = 0xA,
    SMAPI_LTSSM_TRIG_DETECT_DET_WAIT_RATE_ST    = 0xB,

    /**< LTSSM - Polling state */
    SMAPI_LTSSM_TRIG_POLLING_IDLE               = 0x100,
    SMAPI_LTSSM_TRIG_POLLING_P0_REQ             = 0x101,
    SMAPI_LTSSM_TRIG_POLLING_ACTIVE             = 0x103, /**< Default value */
    SMAPI_LTSSM_TRIG_POLLING_DONE               = 0x106,
    SMAPI_LTSSM_TRIG_POLLING_CONFIG             = 0x107,
    SMAPI_LTSSM_TRIG_POLLING_TXEIOS             = 0x10A,
    SMAPI_LTSSM_TRIG_POLLING_COMPLIANCE         = 0x10B,
    SMAPI_LTSSM_TRIG_POLLING_EIDLE              = 0x10E,
    SMAPI_LTSSM_TRIG_POLLING_SPEED              = 0x10F,

    /**< LTSSM - Config state */
    SMAPI_LTSSM_TRIG_CONFIG_IDLE                = 0x200,
    SMAPI_LTSSM_TRIG_CONFIG_LW_START_DN         = 0x201, /**< Downstream port LW_Start */
    SMAPI_LTSSM_TRIG_CONFIG_LN_WAIT_DN          = 0x202, /**< Downstream port LN_Wait */
    SMAPI_LTSSM_TRIG_CONFIG_LW_ACCEPT_DN        = 0x203, /**< Downstream port LW_Accept */
    SMAPI_LTSSM_TRIG_CONFIG_TXIDLE              = 0x204,
    SMAPI_LTSSM_TRIG_CONFIG_LN_ACCEPT_DN        = 0x206,
    SMAPI_LTSSM_TRIG_CONFIG_COMPLETE_DN         = 0x207,
    SMAPI_LTSSM_TRIG_CONFIG_LN_WAIT_UP          = 0x208, /**< Upstream port LN_Wait */
    SMAPI_LTSSM_TRIG_CONFIG_LN_ACCEPT_UP        = 0x20C,
    SMAPI_LTSSM_TRIG_CONFIG_DONE_ST             = 0x20E,
    SMAPI_LTSSM_TRIG_CONFIG_TXCTLSKIP           = 0x20F,
    SMAPI_LTSSM_TRIG_CONFIG_LW_START_UP         = 0x210,
    SMAPI_LTSSM_TRIG_CONFIG_XLINKARB_WON        = 0x211,
    SMAPI_LTSSM_TRIG_CONFIG_COMPLETE            = 0x212,
    SMAPI_LTSSM_TRIG_CONFIG_TXSDSM              = 0x214,
    SMAPI_LTSSM_TRIG_CONFIG_LW_ACCEPT_UP        = 0x218,
    SMAPI_LTSSM_TRIG_CONFIG_COMPLETE_UP         = 0x21C,

    /**< LTSSM - Recovery state */
    SMAPI_LTSSM_TRIG_RECOVERY_IDLE              = 0x400,
    SMAPI_LTSSM_TRIG_RECOVERY_RCVRLOCK          = 0x401,
    SMAPI_LTSSM_TRIG_RECOVERY_TXEIOS            = 0x402,
    SMAPI_LTSSM_TRIG_RECOVERY_RCVRCFG           = 0x403,
    SMAPI_LTSSM_TRIG_RECOVERY_EQPH1_DN          = 0x405, /**< Downstream port EQ phase 1 */
    SMAPI_LTSSM_TRIG_RECOVERY_SPEED             = 0x407,
    SMAPI_LTSSM_TRIG_RECOVERY_TXEIEOS           = 0x408,
    SMAPI_LTSSM_TRIG_RECOVERY_RESET             = 0x409,
    SMAPI_LTSSM_TRIG_RECOVERY_DISABLE           = 0x40A,
    SMAPI_LTSSM_TRIG_RECOVERY_TXIDLE            = 0x40B,
    SMAPI_LTSSM_TRIG_RECOVERY_ERRCFG            = 0x40C,
    SMAPI_LTSSM_TRIG_RECOVERY_TXSDSM            = 0x40D,
    SMAPI_LTSSM_TRIG_RECOVERY_ERRDET            = 0x40E,
    SMAPI_LTSSM_TRIG_RECOVERY_LOOPBACK          = 0x40F,
    SMAPI_LTSSM_TRIG_RECOVERY_EQPH3_UP          = 0x410, /**< Upstream port EQ phase 3 */
    SMAPI_LTSSM_TRIG_RECOVERY_EQPH0_UP          = 0x411, /**< Upstream port EQ phase 0 */
    SMAPI_LTSSM_TRIG_RECOVERY_EQPH2_DN          = 0x415, /**< Downstream port EQ phase 2 */
    SMAPI_LTSSM_TRIG_RECOVERY_EQPH3_DN          = 0x417, /**< Downstream port EQ phase 3 */
    SMAPI_LTSSM_TRIG_RECOVERY_EQPH2_UP          = 0x418, /**< Upstream port EQ phase 2 */
    SMAPI_LTSSM_TRIG_RECOVERY_EQPH1_UP          = 0x419, /**< Upstream port EQ phase 1 */
    SMAPI_LTSSM_TRIG_RECOVERY_TXCTLSKP          = 0x41E,
    SMAPI_LTSSM_TRIG_RECOVERY_MYEQPHASE         = 0x41F, /**< Adjust far end TX coefficients */

    /**< LTSSM - L0 L1 L2 state */
    SMAPI_LTSSM_TRIG_L0_IDLE                    = 0x300,
    SMAPI_LTSSM_TRIG_L0                         = 0x301,
    SMAPI_LTSSM_TRIG_L0_L0S                     = 0x302,
    SMAPI_LTSSM_TRIG_L0_TXEIOS                  = 0x303,
    SMAPI_LTSSM_TRIG_LINKDOWN                   = 0x304, /**< Fast link down event */
    SMAPI_LTSSM_TRIG_LDWAIT                     = 0x305,
    SMAPI_LTSSM_TRIG_L1                         = 0x307,
    SMAPI_LTSSM_TRIG_L0_RECOVERY                = 0x309,
    SMAPI_LTSSM_TRIG_L2                         = 0x30B,
    SMAPI_LTSSM_TRIG_ACTREC                     = 0x30D, /**< Internal state from L0 to Recovery */

    /**< LTSSM - Hot Reset state */
    SMAPI_LTSSM_TRIG_HR_IDLE                    = 0x600, /**< Hot reset idle */
    SMAPI_LTSSM_TRIG_HR_DIR                     = 0x601,
    SMAPI_LTSSM_TRIG_HR_RCV                     = 0x602,
    SMAPI_LTSSM_TRIG_HR_TX                      = 0x603,
    SMAPI_LTSSM_TRIG_HR_TXEIOS_1                = 0x604,
    SMAPI_LTSSM_TRIG_HR_TXEIEOS                 = 0x605,
    SMAPI_LTSSM_TRIG_HR_RCVWAIT                 = 0x606,
    SMAPI_LTSSM_TRIG_HR_TXEIOS                  = 0x607,

    /**< LTSSM - Loop Back state */
    SMAPI_LTSSM_TRIG_LB_IDLE                    = 0x500, /**< Loopback idle */
    SMAPI_LTSSM_TRIG_LB_ENTRY                   = 0x501,
    SMAPI_LTSSM_TRIG_LB_SLVENTRY                = 0x504,
    SMAPI_LTSSM_TRIG_LB_TXEIOS                  = 0x506,
    SMAPI_LTSSM_TRIG_LB_ACTMST                  = 0x509,
    SMAPI_LTSSM_TRIG_LB_ACTSLV                  = 0x50A,
    SMAPI_LTSSM_TRIG_LB_EXITST                  = 0x50B,
    SMAPI_LTSSM_TRIG_LB_SPEED                   = 0x50C,
    SMAPI_LTSSM_TRIG_LB_EIDLE                   = 0x50F,

    /**< LTSSM - Low Power state */
    SMAPI_LTSSM_TRIG_LP_L0SENTRY                = 0x801,
    SMAPI_LTSSM_TRIG_LP_L0SIDLE                 = 0x802,
    SMAPI_LTSSM_TRIG_LP_L0STXEIE                = 0x80A,
    SMAPI_LTSSM_TRIG_LP_L0STXFTS                = 0x803,
    SMAPI_LTSSM_TRIG_LP_L0STXSKP                = 0x804,
    SMAPI_LTSSM_TRIG_LP_L0STXSDSM               = 0x80C,
    SMAPI_LTSSM_TRIG_LP_L1RXEIOS                = 0x905,
    SMAPI_LTSSM_TRIG_LP_L1IDLE                  = 0x906,
    SMAPI_LTSSM_TRIG_LP_L2RXEIOS                = 0xA08,
    SMAPI_LTSSM_TRIG_LP_L2IDLE                  = 0xA0F,
    SMAPI_LTSSM_TRIG_LP_L2RATE                  = 0xA09,
    SMAPI_LTSSM_TRIG_LP_L2RATEOK                = 0xA0D,
    SMAPI_LTSSM_TRIG_LP_IDLE_1                  = 0x800, /**< Low power idle */
    SMAPI_LTSSM_TRIG_LP_IDLE_2                  = 0x900,
    SMAPI_LTSSM_TRIG_LP_IDLE_3                  = 0xA00,

    /**< LTSSM - Disable state */
    SMAPI_LTSSM_TRIG_DISABLE_IDLE               = 0x700, /**< Disable idle */
    SMAPI_LTSSM_TRIG_DISABLE_TXEIEOS            = 0x709,
    SMAPI_LTSSM_TRIG_DISABLE_TXTS1              = 0x701,
    SMAPI_LTSSM_TRIG_DISABLE_TXEIOS             = 0x703,
    SMAPI_LTSSM_TRIG_DISABLE_WAITEIOS           = 0x707,
    SMAPI_LTSSM_TRIG_DISABLE_RATE               = 0x70F,
    SMAPI_LTSSM_TRIG_DISABLE_RATEOK             = 0x70E,
    SMAPI_LTSSM_TRIG_DISABLE_P1_REQ             = 0x706,
    SMAPI_LTSSM_TRIG_DISABLE_DONE               = 0x704,
} SMAPI_LTSSM_TRIGGER_VALUE;

/**
 * @note  - API Op-code corresponding to this note is SMAPI_CMD_LTSSM_SETUP
 * The LTSSM setup request includes a specified trigger condition value (designated as SMAPI_LTSSM_TRIGGER_VALUE).
 * If an invalid trigger condition value is detected, the LTSSM setup command defaults to using the "Polling.Active" (0x103)
 **/

/**
 * @brief - LTSSM generic request structure
 *
 * @note  - API Op-codes corresponding to this request structure are SMAPI_CMD_LTSSM_SETUP, SMAPI_CMD_LTSSM_IS_TRIGGERED and SMAPI_CMD_LTSSM_STOP_GET_METADATA
 **/
typedef struct _SMAPI_LTSSM_REQUEST
{
    U16      PortNum;                                           /**< Request Port number for LTSSM */
    U16      IsTriggerValValid:1;                               /**< Flag to indicate LTSSM trigger condition value is valid or not*/
    U16      TriggerValue:15;                                   /**< SMAPI_LTSSM_TRIGGER_VALUE, LTSSM trigger condition value */
} SMAPI_LTSSM_REQUEST,
 *PTR_SMAPI_LTSSM_REQUEST;

/**
 * @brief - LTSSM generic response structure
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_LTSSM_SETUP
 **/
typedef struct _SMAPI_LTSSM_RESPONSE
{
    U16      Status;                                            /**< LTSSM command status */
    U16      IsTriggerValValid:1;                               /**< Flag to indicate LTSSM trigger condition value is valid or not*/
    U16      TriggerValue:15;                                   /**< SMAPI_LTSSM_TRIGGER_VALUE, LTSSM trigger condition value used for this command */
} SMAPI_LTSSM_RESPONSE,
 *PTR_SMAPI_LTSSM_RESPONSE;

/**
 * @brief - LTSSM triggered response structure
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_LTSSM_IS_TRIGGERED
 **/
typedef struct _SMAPI_LTSSMTRIGGERED_RESPONSE
{
    U8       Status;                                            /**< LTSSM triggered command status */
    U8       CaptureStatus;                                     /**< Capture Status */
    U16      Reserved;                                          /**< Reserved */
} SMAPI_LTSSMTRIGGERED_RESPONSE,
 *PTR_SMAPI_LTSSMTRIGGERED_RESPONSE;

/**
 * @brief - LTSSM get metadata response structure
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_LTSSM_STOP_GET_METADATA
 **/
typedef struct _SMAPI_LTSSMGETMETADATA_RESPONSE
{
    U16      Status;                                            /**< LTSSM get metadata command status */
    U16      Reserved;                                          /**< Reserved */
    U32      CaptureRamOffset;                                  /**< Capture Ram Offset */
    U32      WrapCountData;                                     /**< Wrap count Data */
} SMAPI_LTSSMGETMETADATA_RESPONSE,
 *PTR_SMAPI_LTSSMGETMETADATA_RESPONSE;

/**
 * @brief - LTSSM get data request structure
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_LTSSM_GET_DATA
 **/
typedef struct _SMAPI_LTSSMGETDATA_REQUEST {
    U16      PortNum;                                           /**< Request Port number for LTSSM get data */
    U16      Reserved;                                          /**< Reserved */
    U32      RamAddr;                                           /**< Ram offset for which FW needs to read. should be Dword Aligned */
} SMAPI_LTSSMGETDATA_REQUEST,
 *PTR_SMAPI_LTSSMGETDATA_REQUEST;

/**
 * @brief - LTSSM get data response structure
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_LTSSM_GET_DATA
 **/
typedef struct _SMAPI_LTSSMGETDATA_RESPONSE
{
    U16      Status;                                           /**< API Status */
    U16      Reserved;                                         /**< Reserved */
    U32      RamReadDataLow;                                   /**< Ram Data low buffer contents*/
    U32      RamReadDataHigh;                                  /**< Ram Data high buffer contents*/
    U32      FormatData;                                       /**< Ram format Data contents*/
} SMAPI_LTSSMGETDATA_RESPONSE,
 *PTR_SMAPI_LTSSMGETDATA_RESPONSE;

/**
 * @brief  List of supported opcodes for generic utility SMAPI.
 *
 * @detail The maximum number of supported opcodes are 32[0-31]. The opcode zero support is a mandatory.
 *         Each opcode can have different request and response structure based upon the need.
 *
 * @note  - API Op-code corresponding to this enum is SMAPI_CMD_GENERIC_UTILS
 **/
typedef enum _SMAPI_GENERIC_UTIL_OPCODE
{
    SMAPI_GENERIC_UTIL_SUPPORTED_OPCODES_GET    = 0,        /* Returns supported opcodes bit mask */
    SMAPI_GENERIC_UTIL_DEFAULT_SBR              = 1,        /* Returns the default SBR version stored
                                                               in CCR 0xfff00008 offset*/
    SMAPI_GENERIC_UTIL_OEM1_SPECIFIC_SBR        = 2,        /* Returns the OEM stored SBR data at 0x60800210 offset */
    SMAPI_GENERIC_UTIL_GET_MFG_VER_INFO         = 3,        /* Returns Manufacturing config page version and firmware
                                                               version information from MFG Version Info Page.(0xE007) */

    /* ALL opcodes above this line */
    SMAPI_GENERIC_UTIL_MAX                                  /* Maximum number of opcodes supported */
} SMAPI_GENERIC_UTIL_OPCODE;

/**
 * @brief - API GenericUtil' Request for opcodes 0,1 & 2
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GENERIC_UTILS
 **/
typedef struct _SMAPI_CMD_REQ_GENERIC_UTIL
{
    U16     Opcode;            /**< Opcode value from the Host */
    U16     Reserved;          /**< Reserved for alignment */
} SMAPI_CMD_REQ_GENERIC_UTIL,
 *PTR_SMAPI_CMD_REQ_GENERIC_UTIL;

/**
 * @brief - API 'GENERIC_UTIL' opcode "0" Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GENERIC_UTILS
 **/
typedef struct _SMAPI_CMD_GENERIC_UTIL_SUPOP_RESP
{
    U16                  Status;        /**< Operation Status */
    U16                  Reserved;      /**< Reserved */
    U32                  SuppMask;      /**< Supported mask bit is set, if opcode is supported */
} SMAPI_CMD_GENERIC_UTIL_SUPOP_RESP,
 *PTR_SMAPI_CMD_GENERIC_UTIL_SUPOP_RESP;

/**
 * @brief - API 'GENERIC_UTIL' opcodes "1 & 2" Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GENERIC_UTILS
 **/
typedef struct _SMAPI_CMD_GENERIC_UTIL_SBR_RESP
{
    U16                  Status;              /**< Operation Status */
    U16                  Reserved;            /**< Reserved */
    U32                  SbrData;             /**< SBR Data */
} SMAPI_CMD_GENERIC_UTIL_SBR_RESP,
 *PTR_SMAPI_CMD_GENERIC_UTIL_SBR_RESP;

/**
 * @brief - Manufacturing page versioning and customer platform versioning information structure
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GENERIC_UTILS
 **/
typedef struct _SMAPI_MFG_PAGE_VERSION_INFO
{
    /** Union for struct, dword & bytewise access. */
    union _SMAPI_MFG_PAGE_VERSION_INFO_U
    {
        /** Struct access to page version information. */
        struct _SMAPI_MFG_PAGE_VERSION_INFO_BYTE
        {

            U8  MpMajor;  /* [7:0] */      /**< manufacturing page versioning information. */
            U8  MpMinor;  /* [15:8] */     /**< manufacturing page versioning information. */
            U8  Pmajor;   /* [23:16] */    /**< customer platform versioning information. */
            U8  Pminor;   /* [31:24] */    /**< customer platform versioning information. */

        } Bytes;
        /** Dwordwise access to page version information. */
        U32 Dword;
    } u;
} SMAPI_MFG_PAGE_VERSION_INFO, *PTR_SMAPI_MFG_PAGE_VERSION_INFO;

/**
 * @brief - Firmware image revision information structure
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GENERIC_UTILS
 **/
typedef struct _SMAPI_MFG_CFG_FIRMWARE_VERSION_INFO
{
    /** Union for struct, dword & bytewise access. */
    union _SMAPI_MFG_CFG_FIRMWARE_VERSION_INFO_U
    {
        /** Struct access to firmware version information. */
        struct _SMAPI_MFG_CFG_FIRMWARE_VERSION_INFO_BYTE
        {

            U8  FwMajor;  /* [7:0] */     /**< Firmware major version. */
            U8  FwMinor;  /* [15:8] */    /**< Firmware minor version. */
            U8  FwUnit;   /* [23:16] */   /**< Firmware unit version. */
            U8  FwDev;    /* [31:24] */   /**< Firmware developer version. */

        } Bytes;
        /** Dwordwise access to firmware version information. */
        U32 Dword;
    } u;
} SMAPI_MFG_CFG_FIRMWARE_VERSION_INFO, *PTR_SMAPI_MFG_CFG_FIRMWARE_VERSION_INFO;

/**
 * @brief - API 'GENERIC_UTIL' opcodes "3" (SMAPI_GENERIC_UTIL_GET_MFG_VER_INFO) Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GENERIC_UTILS
 **/
typedef struct _SMAPI_CMD_GENERIC_UTIL_MFG_VER_INFO_RESP
{
    U16                            Status;              /**< Operation Status */
    U16                            Reserved;            /**< Reserved */
    SMAPI_MFG_PAGE_VERSION_INFO    MfgPageVersionId;    /**< Manufacturing page version information */
    SMAPI_MFG_CFG_FIRMWARE_VERSION_INFO  FirmwareVersionId;   /**< Manufacturing page firmware version information */
} SMAPI_CMD_GENERIC_UTIL_MFG_VER_INFO_RESP, *PTR_SMAPI_CMD_GENERIC_UTIL_MFG_VER_INFO_RESP;


/**
 * @brief - API structures for enable/disable Event Notification request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_SET_EVENT
 **/
typedef struct _SMAPI_SET_EVENT_MASK_BITS_REQ
{
    U32    EventBitFieldLow;            /**< Event Bit Field Low,  0x00 */
    U32    EventBitFieldHigh;           /**< Event Bit Field High, 0x04 */
} SMAPI_SET_EVENT_MASK_BITS_REQ, *PTR_SMAPI_SET_EVENT_MASK_BITS_REQ;

/**
 * @brief - API structures for enable/disable Event Notification response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_SET_EVENT
 **/
typedef struct _SMAPI_SET_EVENT_MASK_BITS_RESP
{
    U16           Status;               /**< SMAPI Returned Status, 0x00 */
    U16           Reserved;             /**< Reserved, 0x02 */
} SMAPI_SET_EVENT_MASK_BITS_RESP, *PTR_SMAPI_SET_EVENT_MASK_BITS_RESP;

/**
 * @brief - API 'Get Port Performance Counters' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_PORT_PERF_CNTRS_EX
 **/
typedef struct _SMAPI_CMD_PORT_PERF_REQ_EX
{
    SMAPI_PORT_GID         PortGID;               /**< Port GID whose Performance Counters are requested */
} SMAPI_CMD_PORT_PERF_REQ_EX, *PTR_SMAPI_CMD_PORT_PERF_REQ_EX;

/**
 * @brief - Performance Counters
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_PORT_PERF_CNTRS_EX
 **/
typedef struct _SMAPI_PEXSM_GENERIC_PERF_COUNTERS_EX
{
    struct {
        U32     low32;            /**< lower 32 bits */
        U32     high32;           /**< upper 32 bits */
    } PostedHeader;               /**< Number of Posted Headers */
    struct {
        U32     low32;            /**< lower 32 bits */
        U32     high32;           /**< upper 32 bits */
    } PostedDW;                   /**< Number of Posted Dwords */
    struct {
        U32     low32;            /**< lower 32 bits */
        U32     high32;           /**< upper 32 bits */
    } NonpostedHeader;            /**< Number of Nonposted Headers */
    struct {
        U32     low32;            /**< lower 32 bits */
        U32     high32;           /**< upper 32 bits */
    } NonpostedDW;                /**< Number of Nonposted Dwords */
    struct {
        U32     low32;            /**< lower 32 bits */
        U32     high32;           /**< upper 32 bits */
    } CplHeader;                  /**< Number of Completion Headers */
    struct {
        U32     low32;            /**< lower 32 bits */
        U32     high32;           /**< upper 32 bits */
    } CplDW;                      /**< Number of Completion Dwords */
    struct {
        U32     low32;            /**< lower 32 bits */
        U32     high32;           /**< upper 32 bits */
    } Dllp;                       /**< Number of DLLP */
} SMAPI_PEXSM_GENERIC_PERF_COUNTERS_EX, *PTR_SMAPI_PEXSM_GENERIC_PERF_COUNTERS_EX;

/**
 * @brief - Ingress and Egress Performance Counters
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_PORT_PERF_CNTRS_EX
 **/
typedef struct _SMAPI_PEXSM_PERF_COUNTERS_EX
{
    SMAPI_PEXSM_GENERIC_PERF_COUNTERS_EX Ingress;        /**< Ingress performance counters */
    SMAPI_PEXSM_GENERIC_PERF_COUNTERS_EX Egress;         /**< Egress performance counters */
} SMAPI_PEXSM_PERF_COUNTERS_EX, *PTR_SMAPI_PEXSM_PERF_COUNTERS_EX;

/**
 * @brief - Performance Monitor Performance Properties for a port
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_PORT_PERF_CNTRS_EX
 **/
typedef struct _SMAPI_PEXSM_PERF_PROP_EX
{
    U8                      PortNumber;          /**< Port Number */
    U8                      LinkWidth;           /**< PCIe lanes negotiated for link */
    U8                      LinkSpeed;           /**< PCIe link speed */
    U8                      Reserved;            /**< Reserved */
    SMAPI_PEXSM_PERF_COUNTERS_EX  Counters;            /**< Current Counters */
} SMAPI_PEXSM_PERF_PROP_EX, *PTR_SMAPI_PEXSM_PERF_PROP_EX;

/**
 * @brief - API 'Get Port Performance Counters' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_PORT_PERF_CNTRS_EX
 **/
typedef struct _SMAPI_CMD_PORT_PERF_RSP_EX
{
    U16                         Status;           /**< Operation Status */
    U16                         Reserved;         /**< Reserved */
    struct {
        U32     low32;                            /**< lower 32 bits */
        U32     high32;                           /**< upper 32 bits */
    } TimeStamp;                                  /**< timestamp */
    SMAPI_PEXSM_PERF_PROP_EX    PerfProp;         /**< Performance Properties */
} SMAPI_CMD_PORT_PERF_RSP_EX, *PTR_SMAPI_CMD_PORT_PERF_RSP_EX;

/**
 * @brief - API 'Get Port Performance Counters' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_PORT_PERF_CNTRS_V2
 **/
typedef struct _SMAPI_CMD_PORT_PERF_REQ_V2
{
    U8          PortNum;                /**< Port GID whose Performance Counters are requested */
    U8          Reserved1;
    U16         Reserved2;
} SMAPI_CMD_PORT_PERF_REQ_V2, *PTR_SMAPI_CMD_PORT_PERF_REQ_V2;

/**
 * @brief - API 'Get Port Performance Counters' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_PORT_PERF_CNTRS_V2
 **/
typedef struct _SMAPI_CMD_PORT_PERF_RSP_V2
{
    U16                         Status;           /**< Operation Status */
    U16                         Reserved;         /**< Reserved */
    struct {
        U32     low32;                            /**< lower 32 bits */
        U32     high32;                           /**< upper 32 bits */
    } TimeStamp;                                  /**< timestamp */
    SMAPI_PEXSM_PERF_PROP_EX    PerfProp;         /**< Performance Properties */
} SMAPI_CMD_PORT_PERF_RSP_V2, *PTR_SMAPI_CMD_PORT_PERF_RSP_V2;

/**
 * @brief - API ID Traps Query Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_QUERY_IDTRAP
 **/
typedef struct _SMAPI_QUERY_IDTRAP_REQ
{
    U8            Station;                      /**< Station to query for ID Traps, 0x00 */
    U8            Reserved;                     /**< Reserved, 0x01 */
    U16           IdTrapIdx;                    /**< IdTrapIdx to query in the secondary table, 0x02 offset in the struct*/
} SMAPI_QUERY_IDTRAP_REQ, *PTR_SMAPI_QUERY_IDTRAP_REQ;

/**
 * @brief - API ID Traps User Info
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_QUERY_IDTRAP
 **/
typedef struct _SMAPI_ID_TRAP_USER_INFO
{
    U16    IdTrapIdx;                           /**< IdTrapIdx secondary table, 0x04 */
    U8     Station;                             /**< Station for ID Trap, 0x06 */
    U8     GlobalBus;                           /**< global host bus, 0x07 */
    U8     DevBus;                              /**< DevBus, global device bus, 0x08 */
    U8     NumAdditionalBuses;                  /**< set to 0 if EP does not use multiple bus numbers, 0x09*/
    U8     HostPort;                            /**< host port id, 0x0A */
    U8     DestDomain;                          /**< FabDomain or Destination Domain, 0x0B */
} SMAPI_ID_TRAP_USER_INFO, *PTR_SMAPI_ID_TRAP_USER_INFO;

/**
 * @brief - API ID Traps Query Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_QUERY_IDTRAP
 **/
typedef struct _SMAPI_QUERY_IDTRAP_RESP
{
    U16                             Status;             /**< PMG Returned Status, 0x00 */
    U16                             Reserved;
    SMAPI_ID_TRAP_USER_INFO    IdTrapDetail;       /**< ID Trap Details readable by user, offset 0x04 */
} SMAPI_QUERY_IDTRAP_RESP, *PTR_SMAPI_QUERY_IDTRAP_RESP;

/**
 * @brief - Flags for SMAPI 'Control Port' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_CONTROL_PORT
 **/
typedef union _SMAPI_SM_PORT_FLAGS
{
    U8     Byte;
    struct
    {
        U8        Enable   : 1;         /**< Enable/Disable flag: 1=Enable, 0=Disable */
        U8        Reserved : 7;         /**< Reserved for future use */
    }Flags;
} SMAPI_SM_PORT_FLAGS, *PTR_SMAPI_SM_PORT_FLAGS;

/**
 * @brief - API 'Control Port' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_CONTROL_PORT
 **/
typedef struct _SMAPI_CMD_REQ_CONTROL_PORT
{
    U8                  PortNum;        /**< Physical Port number */
    SMAPI_SM_PORT_FLAGS PortFlag;       /**< Port flag */
    U16                 Reserved;       /**< Reserved for future use */
} SMAPI_CMD_REQ_CONTROL_PORT,  *PTR_SMAPI_CMD_REQ_CONTROL_PORT;

/**
 * @brief - API 'Control Port' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_CONTROL_PORT
 **/
typedef struct _SMAPI_CONTROL_PORT_RESP
{
    U16        Status;                  /**< Operation Status mapped to PMG_STATUS_CODE */
    U16        Reserved;                /**< Reserved */
} SMAPI_CONTROL_PORT_RESP, *PTR_SMAPI_CONTROL_PORT_RESP;


/**
 * @brief - API Get PCIe Capability request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_PCIE_CAP_ACCESS
 **/
typedef struct _SMAPI_PCIE_CAP_ACCESS_REQ
{
    U8              PortNum;               /**< Port number */
    U8              IsWrite         :1;    /**< 0 = Read, 1 = Write */
    U8              IsExtendedCap   :1;    /**< 0 = PCI and PCIe capability ID */
                                           /**< 1 = PCIe Extended Capability ID */
    U8              IsEndpoint      :1;    /**< 0 = Do not access PCIe Endpoint
                                                1 = Access PCIe Endpoint Capability attached with the specified PortNum */
    U8              Reserved0       :1;    /**< Reserved for future use */
    U8              ByteEnable      :4;    /**< Bitmap indicating the enabled bytes in a Dword */
                                           /**< Only 1,2 and 4 contiguous byte enable is supported */
    U16             Reserved1;             /**< Reserved for future use */
    U16             Offset;                /**< 4 byte aligned offset for read/write */
                                           /**< Example: */
                                           /**< For 4 bytes read/write at offset 0xC */
                                           /**<     Offset=0xC, ByteEnable=0b1111(0xF) */
                                           /**< For 2 bytes read/write at offset 0xA */
                                           /**<     Offset=0x8, ByteEnable=0b1100(0xC) */
                                           /**< For 1 byte  read/write at offset 0xB */
                                           /**<     Offset=0x8, ByteEnable=0b1000(0x8) */
    U16             PcieCapId;             /**< PCI and PCIe capability ID or */
                                           /**< PCIe extended capability ID */
    U32             WriteData;             /**< Data to write to a given offset. Only applicable for write */
                                           /**< For read operation - this value should be 0 */
                                           /**< Only the bytes enabled by ByteEnable field would be written */
                                           /**< Example: */
                                           /**< If ByteEnable=0b1111(0xF), WriteData=0x1234ABCD */
                                           /**<     0x1234ABCD would be written */
                                           /**< If ByteEnable=0b1100(0xC), WriteData=0x1234ABCD */
                                           /**<     0x1234 would be written */
                                           /**< If ByteEnable=0b1000(0x8), WriteData=0x1234ABCD */
                                           /**<     0x12 would be written */
} SMAPI_PCIE_CAP_ACCESS_REQ, *PTR_SMAPI_PCIE_CAP_ACCESS_REQ;


/**
 * @brief - SMAPI command 'PCIe Capability' response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_PCIE_CAP_ACCESS
 **/
typedef struct _SMAPI_PCIE_CAP_ACCESS_RESP
{
    U16     Status;     /**< Operation Status mapped to PMG_STATUS_CODE */
    U16     Reserved;   /**< Reserved for future use */
    U32     ReadData;   /**< Data Read from given offset */
                        /**< Only applicable for read request */
                        /**< For write request - this value should be 0 */
} SMAPI_PCIE_CAP_ACCESS_RESP, *PTR_SMAPI_PCIE_CAP_ACCESS_RESP;


/* Event Notification related section */

/**
 * @brief - Event type to specify in the Event Notification Header
 **/
typedef enum _SMAPI_MCPU_EVENT_TYPE
{
    SMAPI_MCPU_EVENT_TYPE_TRAP_TABLE_CHANGE   =   0,  /**< Changes to Address and/or ID trap table */

    SMAPI_MCPU_EVENT_TYPE_MAX                 = 255   /**< Max value for the event type */
} SMAPI_MCPU_EVENT_TYPE;


/**
 * @brief - Event Notification Header for the type of SMAPI response
 *
 * @note  - API Op-code corresponding to this response header is SMAPI_OPCODE_EVENT_NOTIFICATION
 **/
typedef struct _SMAPI_EVENT_NOTIFICATION_RSP_HDR
{
    U32           TickCountLow;          /**< tick count low 32 bits for when event had happened */
    U32           TickCountHigh;         /**< tick count high 32 bits for when event had happened */
    U8            EventType;             /**< Type of event that occurred, see enum SMAPI_MCPU_EVENT_TYPE */
    U8            Reserved[3];           /**< Reserved fields */
} SMAPI_EVENT_NOTIFICATION_RSP_HDR, *PTR_SMAPI_EVENT_NOTIFICATION_RSP_HDR;


/**
 * @brief - Table type to specify in the Event Notification Payload
 **/
typedef enum _SMAPI_TABLE_TYPE
{
    SMAPI_ADDRESS_TRAP_CHANGE = 0,
    SMAPI_ID_TRAP_CHANGE      = 1
} SMAPI_TABLE_TYPE;


/**
 * @brief - Event Notification Payload for the type of SMAPI response
 *
 * @note  - API Op-code corresponding to this response payload is SMAPI_OPCODE_EVENT_NOTIFICATION
 **/
typedef union _SMAPI_TRAP_TABLE_CHANGE_EVENT_PAYLOAD
{
    struct _TRAP_TABLE_CHANGE_EVENT_PAYLOAD_BITS
    {
        U8        TableType    :1;       /**< 0 - address trap table, 1 - ID trap table */
        U8        Reserved     :7;
        U8        Station      :6;       /**< station where the change was detected */
        U8        Reserved1    :2;
        U16       TrapTableIdx :11;      /**< max: 1024 for addr trap table idx; 2048 for ID trap secondary table idx */
        U16       Reserved2    :5;
    } Bits;
    U32 DWord;
} SMAPI_TRAP_TABLE_CHANGE_EVENT_PAYLOAD, *PTR_SMAPI_TRAP_TABLE_CHANGE_EVENT_PAYLOAD;


/* Masks for allowing only existing events to be enabled */
// To expand, add ( (1 << PMG_MCPU_EVENT_TYPE_TRAP_TABLE_CHANGE ) | (1 << PMG_MCPU_NEW_EVENT) )
/**< EventBitfieldLow, bit 0 is event 0 */
#define SUPPORTED_EVENT_MASK_LOW                (1 << PMG_MCPU_EVENT_TYPE_TRAP_TABLE_CHANGE)
#define SUPPORTED_EVENT_MASK_HIGH               0x0  /**< EventBitfieldHigh, bit 0 is event 32 */

/**
 * @brief - List of error injection classes supported.
 *
 * @note  - API Op-codes corresponding to this enumeration data type are SMAPI_CMD_SET_ERROR_INJECTION
 *          and SMAPI_CMD_GET_ERROR_INJECTION.
 **/
typedef enum _SMAPI_ERROR_INJECTION_CLASS
{
    SMAPI_ERROR_INJECTION_CLASS_PORT   = 0,   /**< Error injection class for port related errors */
    SMAPI_ERROR_INJECTION_CLASS_LANE   = 1,   /**< Error injection class for lane related errors */
    SMAPI_ERROR_INJECTION_CLASS_MAX    = 2
} SMAPI_ERROR_INJECTION_CLASS;

/**
 * @brief - List of error injection types under error injection class SMAPI_ERROR_INJECTION_CLASS_PORT
 *
 * @note  - API Op-codes corresponding to this enumeration data type are SMAPI_CMD_SET_ERROR_INJECTION
 *          and SMAPI_CMD_GET_ERROR_INJECTION.
 **/
typedef enum _SMAPI_ERROR_INJECTION_PORT_TYPE
{
    SMAPI_ERROR_INJECTION_PORT_TYPE_DLLP_1B   = 0,   /**< DLLP 1-bit error injection */
    SMAPI_ERROR_INJECTION_PORT_TYPE_TLP_1B    = 1,   /**< TLP 1-bit error injection */
    SMAPI_ERROR_INJECTION_PORT_TYPE_MAX       = 2

} SMAPI_ERROR_INJECTION_PORT_TYPE;

/**
 * @brief - List of error injection types under error injection class SMAPI_ERROR_INJECTION_CLASS_LANE
 *
 * @note  - API Op-codes corresponding to this enumeration data type are SMAPI_CMD_SET_ERROR_INJECTION
 *          and SMAPI_CMD_GET_ERROR_INJECTION.
 **/
typedef enum _SMAPI_ERROR_INJECTION_LANE_TYPE
{
    SMAPI_ERROR_INJECTION_LANE_TYPE_LANE_1B   = 0,   /**< Lane 1-bit error injection */
    SMAPI_ERROR_INJECTION_LANE_TYPE_MAX       = 1

} SMAPI_ERROR_INJECTION_LANE_TYPE;

/**
 * @brief - List of error injection control values supported for DLLP 1-bit error injection
 *
 * @note  - API Op-codes corresponding to this enumeration data type are SMAPI_CMD_SET_ERROR_INJECTION
 *          and SMAPI_CMD_GET_ERROR_INJECTION.
 **/
typedef enum _SMAPI_DLLP_1B_ERR_INJ_CTRL
{
    SMAPI_DLLP_1B_ERR_INJ_CTRL_DISABLE     = 0,   /**< Disable error injection */
    SMAPI_DLLP_1B_ERR_INJ_CTRL_EVERY_1US   = 1,   /**< Inject error in every 1us */
    SMAPI_DLLP_1B_ERR_INJ_CTRL_EVERY_1MS   = 2,   /**< Inject error in every 1ms */
    SMAPI_DLLP_1B_ERR_INJ_CTRL_NEXT_DLLP   = 3    /**< Inject error next DLLP */

} SMAPI_DLLP_1B_ERR_INJ_CTRL;

/**
 * @brief - List of error injection control values supported for TLP 1-bit error injection
 *
 * @note  - API Op-codes corresponding to this enumeration data type are SMAPI_CMD_SET_ERROR_INJECTION
 *          and SMAPI_CMD_GET_ERROR_INJECTION.
 **/
typedef enum _SMAPI_TLP_1B_ERR_INJ_CTRL
{
    SMAPI_TLP_1B_ERR_INJ_CTRL_DISABLE      = 0,   /**< Disable error injection */
    SMAPI_TLP_1B_ERR_INJ_CTRL_NEXT_TLP     = 1,   /**< Inject error next TLP */
    SMAPI_TLP_1B_ERR_INJ_CTRL_EVERY_128    = 2,   /**< Inject error in every 128th TLP */
    SMAPI_TLP_1B_ERR_INJ_CTRL_EVERY_8192   = 3    /**< Inject error in every 8192th TLP */

} SMAPI_TLP_1B_ERR_INJ_CTRL;

/**
 * @brief - List of error injection frequency values supported for lane 1-bit error injection
 *
 * @note  - API Op-codes corresponding to this enumeration data type are SMAPI_CMD_SET_ERROR_INJECTION
 *          and SMAPI_CMD_GET_ERROR_INJECTION.
 **/
typedef enum _SMAPI_LANE_1B_ERR_INJ_FREQ
{
    SMAPI_LANE_1B_ERR_INJ_FREQ_EVERY_1US    = 0,   /**< Inject error every 1us */
    SMAPI_LANE_1B_ERR_INJ_FREQ_EVERY_16US   = 1,   /**< Inject error every 16us */
    SMAPI_LANE_1B_ERR_INJ_FREQ_EVERY_1MS    = 2,   /**< Inject error every 1ms */
    SMAPI_LANE_1B_ERR_INJ_FREQ_MAX          = 3

} SMAPI_LANE_1B_ERR_INJ_FREQ;

/**
 * @brief - Error injection params structure for port error injection class
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_SET_ERROR_INJECTION
 **/
typedef struct _SMAPI_ERROR_INJECTION_SET_PARAM_PORT
{
    U8   PortNum;                  /**< Port number */
    struct
    {
        U8   ErrorInjCtrl   : 2;   /**< Error injection control */
        U8   Reserved       : 6;   /**< Reserved */
    } Flags;
    U8   Reserved[2];              /**< Reserved */
} SMAPI_ERROR_INJECTION_SET_PARAM_PORT,
 *PTR_SMAPI_ERROR_INJECTION_SET_PARAM_PORT;

/**
 * @brief - Error injection params structure for lane error injection class
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_SET_ERROR_INJECTION
 **/
typedef struct _SMAPI_ERROR_INJECTION_SET_PARAM_LANE
{
    U8   LaneNum;               /**< Lane number */
    struct
    {
        U8   Enable      : 1;   /**< Enable or disable error injection */
        U8   Frequency   : 2;   /**< Error injection frquency */
        U8   Reserved    : 5;   /**< Reserved */
    } Flags;
    U8   Reserved[2];           /**< Reserved */
} SMAPI_ERROR_INJECTION_SET_PARAM_LANE,
 *PTR_SMAPI_ERROR_INJECTION_SET_PARAM_LANE;

/**
 * @brief - API 'Set error injection' request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_SET_ERROR_INJECTION
 **/
typedef struct _SMAPI_CMD_SET_ERROR_INJECTION_REQ
{
    U16   ErrInjClass;
    U16   ErrInjType;
    union
    {
        SMAPI_ERROR_INJECTION_SET_PARAM_PORT   PortParams;
        SMAPI_ERROR_INJECTION_SET_PARAM_LANE   LaneParams;
    } ErrInjParams;

} SMAPI_CMD_SET_ERROR_INJECTION_REQ,
 *PTR_SMAPI_CMD_SET_ERROR_INJECTION_REQ;

/**
 * @brief - API 'Set error injection' response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_SET_ERROR_INJECTION
 **/
typedef struct _SMAPI_CMD_SET_ERROR_INJECTION_RESP
{
    U16   Status;                       /**< Operation Status mapped to PMG_STATUS_CODE */
    U16   Reserved;                     /**< Reserved */
} SMAPI_CMD_SET_ERROR_INJECTION_RESP, *PTR_SMAPI_CMD_SET_ERROR_INJECTION_RESP;

/**
 * @brief - Get error injection params structure for port error injection class
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_ERROR_INJECTION
 **/
typedef struct _SMAPI_ERROR_INJECTION_GET_PARAM_PORT
{
    struct
    {
        U8  GetErrInjStatus   : 1;      /**< Get the error injection status */
        U8  Reserved          : 7;
    } Flags;
    U8   Port;                    /**< Port number to get error injection status */
    U8   Reserved[2];
} SMAPI_ERROR_INJECTION_GET_PARAM_PORT,
 *PTR_SMAPI_ERROR_INJECTION_GET_PARAM_PORT;

/**
 * @brief - Get error injection params structure for lane error injection class
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_ERROR_INJECTION
 **/
typedef struct _SMAPI_ERROR_INJECTION_GET_PARAM_LANE
{
    struct
    {
        U8  GetErrInjStatus   : 1;      /**< Get the error injection status */
        U8  Reserved          : 7;
    } Flags;
    U8   Lane;                    /**< Lane number to get error injection status */
    U8   Reserved[2];
} SMAPI_ERROR_INJECTION_GET_PARAM_LANE,
 *PTR_SMAPI_ERROR_INJECTION_GET_PARAM_LANE;

/**
 * @brief - API 'Get error injection' request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_ERROR_INJECTION
 **/
typedef struct _SMAPI_CMD_GET_ERROR_INJECTION_REQ
{
    U16   ErrInjClass;
    U16   ErrInjType;
    union
    {
        SMAPI_ERROR_INJECTION_GET_PARAM_PORT   PortParams;
        SMAPI_ERROR_INJECTION_GET_PARAM_LANE   LaneParams;
    } ReqParams;

} SMAPI_CMD_GET_ERROR_INJECTION_REQ,
 *PTR_SMAPI_CMD_GET_ERROR_INJECTION_REQ;

/**
 * @brief - Error injection status structure for port error injection class
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_ERROR_INJECTION
 **/
typedef struct _SMAPI_ERROR_INJECTION_STATUS_PORT
{
    struct
    {
        U8   ErrorInjCtrl   : 2;   /**< Error injection control */
        U8   Reserved       : 6;
    } Flags;
    U8   Reserved[3];
} SMAPI_ERROR_INJECTION_STATUS_PORT,
 *PTR_SMAPI_ERROR_INJECTION_STATUS_PORT;

/**
 * @brief - API 'Get error injection' response for port error injection class
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_ERROR_INJECTION
 **/
typedef struct _SMAPI_CMD_GET_ERROR_INJECTION_RESP
{
    U16   Status;                       /**< Operation Status mapped to PMG_STATUS_CODE */
    struct
    {
        U8   ErrInjSupported         : 1;    /**< Error injection support flag */
        U8   StatusReadSupported     : 1;    /**< Error injection status read support */
        U8   ErrInjStatusValid       : 1;    /**< Error injection status field is valid */
        U8   Reserved                : 5;
    } ErrInjSupport;
    U8    Reserved;
    union
    {
        SMAPI_ERROR_INJECTION_STATUS_PORT   ErrInjStatusPort;
        U8                                  Reserved[4];
    } ErrInjStatus;
} SMAPI_CMD_GET_ERROR_INJECTION_RESP,
 *PTR_SMAPI_CMD_GET_ERROR_INJECTION_RESP;

/**
 * Coredump on error setting for Error Types
 * should be mapped to PMG_COREDUMP_ON_ERROR_VALUES
 * in pmgTypes.h
*/
typedef enum _SMAPI_COREDUMP_ON_ERR_VALUES
{
    SMAPI_COREDUMP_ON_CORRECTABLE_PORT_ERROR             = 0x01,   /**< Port setting for Correctable Error */
    SMAPI_COREDUMP_ON_NON_FATAL_PORT_ERROR               = 0x02,   /**< Port setting for Non-Fatal Error */
    SMAPI_COREDUMP_ON_FATAL_PORT_ERROR                   = 0x03,   /**< Port setting for Fatal Errors*/
    SMAPI_COREDUMP_ON_ERROR_MAX
} SMAPI_COREDUMP_ON_ERROR_VALUES;

typedef enum _SMAPI_SET_COREDUMP_OPERATION
{
    SMAPI_SET_COREDUMP_CLEAR_RUNTIME = 0,    /**< Clear Coredump trigger condition run time */
    SMAPI_SET_COREDUMP_SET_RUNTIME   = 1,    /**< Set Coredump trigger condition run time */
    SMAPI_SET_COREDUMP_INVALID       = 0xFF
} SMAPI_SET_COREDUMP_OPERATION;


/**
 * @brief - API 'Set coredump on error' request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_SET_COREDUMP_ON_ERROR
 **/
typedef struct _SMAPI_CMD_SET_COREDUMP_ON_ERROR_REQ
{
    U8   ErrType;      /**< Mapped to SMAPI_COREDUMP_ON_ERROR_VALUES  */
    U8   Operation;    /**< Mapped to SMAPI_SET_COREDUMP_OPERATION */
    U16  Reserved1;
    U8   Arg0;         /**< For ErrType 1,2 and 3  this is the Port #. Clear operation will clear all
                        **  the Errors set on that Port for ErrType 1,2 and 3. */
    U8   Reserved2[3];
    U32  Reserved3[2];
} SMAPI_CMD_SET_COREDUMP_ON_ERROR_REQ, *PTR_SMAPI_CMD_SET_COREDUMP_ON_ERROR_REQ;

/**
 * @brief - API 'Set coredump on error' response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_SET_COREDUMP_ON_ERROR
 **/
typedef struct _SMAPI_CMD_SET_COREDUMP_ON_ERROR_RESP
{
    U16   Status;                       /**< Operation Status mapped to SMAPI_STATUS_CODE */
    U16   Reserved1;
    U32   Reserved2;
} SMAPI_CMD_SET_COREDUMP_ON_ERROR_RESP, *PTR_SMAPI_CMD_SET_COREDUMP_ON_ERROR_RESP;

/**
 * @brief - API 'Set coredump on error' request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_SET_COREDUMP_ON_ERROR
 **/
typedef struct _SMAPI_CMD_GET_COREDUMP_ON_ERROR_REQ
{
    U8   ErrType;                       /**< Mapped to SMAPI_COREDUMP_ON_ERROR_VALUES  */
    U8   Arg0;                          /**< For ErrType 1,2 and 3  this is the Port # */
    U16  Reserved1;
    U32  Reserved2;
} SMAPI_CMD_GET_COREDUMP_ON_ERROR_REQ, *PTR_SMAPI_CMD_GET_COREDUMP_ON_ERROR_REQ;

/**
 * @brief - API 'Set coredump on error' response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_COREDUMP_ON_ERROR
 **/
typedef struct _SMAPI_CMD_GET_COREDUMP_ON_ERROR_RESP
{
    U16   Status;                       /**< Operation Status mapped to SMAPI_STATUS_CODE */
    U16   ErrTypeIsSet:1;               /**< 1 if ErrType is Set 0 otherwise */
    U16   Reserved1:15;
    U32   Reserved2;
} SMAPI_CMD_GET_COREDUMP_ON_ERROR_RESP, *PTR_SMAPI_CMD_GET_COREDUMP_ON_ERROR_RESP;

/**
 * @brief - API 'coredump  on error Status ' request - Gets or Clears the status
 *
 * @note  - API Op-code corresponding to this enum is SMAPI_CMD_GET_COREDUMP_ON_ERROR_STATUS
 **/
typedef enum _SMAPI_COREDUMP_ON_ERROR_STATUS_OPERATION
{
    SMAPI_COREDUMP_ON_ERROR_STATUS_CLEAR = 0,    /**< Clear the "Coredump has occurred" condition at run time */
    SMAPI_COREDUMP_ON_ERROR_STATUS_GET   = 1,    /**< Get Coredump trigger condition run time */
    SMAPI_COREDUMP_ON_ERROR_STATUS_INVALID       = 0xFF
} SMAPI_COREDUMP_ON_ERROR_STATUS_OPERATION;

typedef struct _SMAPI_CMD_COREDUMP_ON_ERROR_STATUS_REQ
{
    U8   Operation;                     /**< Mapped to SMAPI_COREDUMP_ON_ERROR_STATUS_OPERATION  */
    U8   Reserved1[3];                  /**< For future. Currently nothing is passed in */
    U32  Reserved2;                     /**< For future. Currently nothing is passed in */
} SMAPI_CMD_COREDUMP_ON_ERROR_STATUS_REQ, *PTR_SMAPI_CMD_COREDUMP_ON_ERROR_STATUS_REQ;

/**
 * @brief - API 'coredump  on error Status' response - Gets or clears
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_COREDUMP_ON_ERROR_STATUS
 **/
typedef struct _SMAPI_CMD_COREDUMP_ON_ERROR_STATUS_RESP
{
    U16  Status;                       /**< Operation Status mapped to SMAPI_STATUS_CODE */
    U8   ErrTypeIsSet:1;               /**< 1 if Coredump on error happened,  0 otherwise */
    U8   Reserved1:7;
    U8   ErrType;                      /**< Mapped to SMAPI_COREDUMP_ON_ERROR_VALUES  */
    U8   Data0;                        /**< For ErrType 1,2 and 3  this is the Port # */
    U8   Reserved2[3];
} SMAPI_CMD_COREDUMP_ON_ERROR_STATUS_RESP, *PTR_SMAPI_CMD_COREDUMP_ON_ERROR_STATUS_RESP;

/**
 * @brief - Enum for the different trace subsystems.
 *
 * @note  - API Op-code corresponding to this enum is SMAPI_CMD_SET_HEALTH_CFG_PAGE
 **/
 typedef enum _SMAPI_TRACE_SUBSYSTEM
{
    SMAPI_TRACE_SUBSYSTEM_HALI   = 0,   /**< HAL Trace Subsystem */
    SMAPI_TRACE_SUBSYSTEM_FWCORE = 1,   /**< FW Core Trace Subsystem */
    SMAPI_TRACE_SUBSYSTEM_SES    = 2,   /**< SES Trace Subsystem */
    SMAPI_TRACE_SUBSYSTEM_PMG    = 3,   /**< PCIe Manager Trace Subsystem */
    SMAPI_TRACE_SUBSYSTEM_OEM    = 4,   /**< OEM Trace Subsystem */
    SMAPI_TRACE_SUBSYSTEM_BPL    = 5,   /**< Backplane Subsystem */
    SMAPI_TRACE_SUBSYSTEM_OOB    = 6,   /**< OOB Subsystem */
    SMAPI_TRACE_SUBSYSTEM_SPI    = 7,   /**< SPI Trace Subsystem */
    SMAPI_TRACE_SUBSYSTEM_SEC    = 8,   /**< Security Trace Subsystem */
    SMAPI_TRACE_SUBSYSTEM_SMM    = 9,   /**< SMM Trace Subsystem */

    SMAPI_TRACE_SUBSYSTEM_MAX,          /**< Max value, not a subsystem */
} SMAPI_TRACE_SUBSYSTEM;

/**
 * @brief - Enum for bit position of different health config options
 *
 * @note  - API Op-code corresponding to this enum is SMAPI_CMD_SET_HEALTH_CFG_PAGE.
 **/
typedef enum _SMAPI_HEALTH_CFG_OPTION
{
    SMAPI_HEALTH_CFG_TRACESEV  = 0,  /**< indicates tracesev should be updated */
    SMAPI_HEALTH_CFG_TRACEMASK = 1,  /**< indicates tracemask should be updated */

    SMAPI_HEALTH_CFG_MAX,            /**< max value do not use */
} SMAPI_HEALTH_CFG_OPTION;

/**
 * @brief - SMAPI Set Health Config Page Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_SET_HEALTH_CFG_PAGE
 **/
typedef struct _SMAPI_CMD_SET_HEALTH_CFG_REQ
{
    U8            SetOption;             /**< 0 = set trace severity, 1 = set a subsystem trace mask.
                                                Other options may be added in the future, so this
                                                field is intentionally larger than it currently needs
                                                to be. Mapped to SMAPI_HEALTH_CFG_OPTION                        */
    U8            UpdateOption  : 2;    /**< 2 bit mask to determine what is updated: runtime var, cfg page, or both.
                                                If bit0 is set: New settings will take effect in the current session.
                                                If bit1 is set: New settings will be persisted in non-volatile memory
                                                    using configuration pages and will take effect in future sessions.
                                                If bit0 and bit1 are set: New settings will take effect in both
                                                    the current session and future sessions.                    */
    U8            Reserved1     : 6;    /**< Reserved for future use                                            */
    U8            Reserved2[2];         /**< Reserved for future use                                            */
    U8            Arg0;                 /**< If SetOption == 0, Arg0 is the new trace severity threshold to set.
                                                If SetOption == 1, Arg0 is the subsystem to set a new trace mask
                                                for, of type SMAPI_TRACE_SUBSYSTEM.                             */
    U8            Reserved3[3];         /**< Reserved for future use                                            */
    U32           Arg1;                 /**< If SetOption == 0, Arg1 is unused.
                                                If SetOption == 1, Arg1 is the new trace mask to set.           */
    U32           Reserved4;            /**< Reserved for future use                                            */
} SMAPI_CMD_SET_HEALTH_CFG_REQ, *PTR_SMAPI_CMD_SET_HEALTH_CFG_REQ;

/**
 * @brief - SMAPI Set Health Config Page response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_SET_HEALTH_CFG_PAGE
 **/
typedef struct _SMAPI_CMD_SET_HEALTH_CFG_RESP
{
    U16   Status;                       /**< Operation Status mapped to SMAPI_STATUS_CODE */
    U16   Reserved;                     /**< Reserved */
} SMAPI_CMD_SET_HEALTH_CFG_RESP, *PTR_SMAPI_CMD_SET_HEALTH_CFG_RESP;

/**
 * @brief - SMAPI Get Health Config Page Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_HEALTH_CFG_PAGE
 **/
typedef struct _SMAPI_CMD_GET_HEALTH_CFG_REQ
{
    U8            GetOption;             /**< 0 = get trace severity, 1 = get a subsystem trace mask.
                                                Other options may be added in the future, so this
                                                field is intentionally larger than it currently needs
                                                to be. Mapped to SMAPI_HEALTH_CFG_OPTION.           */
    U8            Arg0;                 /**< If GetOption == 0, Arg0 is unused.
                                                If GetOption == 1, Arg0 is the subsystem to get the
                                                trace mask of, of type SMAPI_TRACE_SUBSYSTEM.       */
    U8            Reserved[2];          /**< Reserved for future use.                               */
} SMAPI_CMD_GET_HEALTH_CFG_REQ, *PTR_SMAPI_CMD_GET_HEALTH_CFG_REQ;

/**
 * @brief - SMAPI Get Health Config Page response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_HEALTH_CFG_PAGE
 **/
typedef struct _SMAPI_CMD_GET_HEALTH_CFG_RESP
{
    U16   Status;                       /**< Operation Status mapped to SMAPI_STATUS_CODE                                 */
    U16   Reserved;                     /**< Reserved                                                                   */
    U32   QueryResponse;                /**< If GetOption == 0, this is the current runtime trace severity threshold
                                                If GetOption == 1, this is one of the current runtime subsys trace masks*/
    U32   Reserved2;                    /**< Reserved for future use.                                                   */
} SMAPI_CMD_GET_HEALTH_CFG_RESP, *PTR_SMAPI_CMD_GET_HEALTH_CFG_RESP;

/**
 * @brief enum for different types of time sync command issuers
 *
 * @note  - API Op-code corresponding to this enum is SM_API_SET_SWITCH_TIME
 **/
typedef enum _SMAPI_SWITCH_TIME_ISSUER
{
    SMAPI_SWITCH_TIME_ISSUER_OTHER =  0, /**< time sync command has no owner */
    SMAPI_SWITCH_TIME_ISSUER_HOST  =  1, /**< time sync command is issued by a host */
    SMAPI_SWITCH_TIME_ISSUER_CLI   =  2, /**< time sync command is issued using switch cli */
    SMAPI_SWITCH_TIME_ISSUER_BMC   =  3, /**< time sync command is issued by BMC */

    SMAPI_SWITCH_TIME_ISSUER_MAX,        /**< do not use this max value */
} SMAPI_SWITCH_TIME_ISSUER;

/**
 * @brief - API 'Set Switch Time' request
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_SET_SWITCH_TIME
 **/
typedef struct _SMAPI_SET_SWITCH_TIME_REQ
{
    struct {
        U32     low32;                        /**< lower 32 bits */
        U32     high32;                       /**< upper 32 bits */
    } NewTimeStamp;                           /**< New time in terms of milliseconds since Unix Epoch*/
    U32    IssuerID;                          /**< See enum SMAPI_SWITCH_TIME_ISSUER*/
    U32    HoldTimeSyncDuration;              /**< Maximum expected time (ms) between valid time syncs. 0 for one-time sync. */
    U8     Tz[6];                             /**< Null terminated string contains Time Zone. */
    U8     Reserved[26];                      /**< Reserved */
} SMAPI_SET_SWITCH_TIME_REQ,
*PTR_SMAPI_SET_SWITCH_TIME_REQ;

/**
 * @brief - API 'Set Switch Time' response
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_SET_SWITCH_TIME
 **/
typedef struct _SMAPI_SET_SWITCH_TIME_RESP
{
    U16     Status;           /**< Operation Status */
    U16     Reserved0;        /**< Reserved */
    U32     BlockingIssuerID; /**< If time sync was blocked, the active time sync issuer ID otherwise 0xFFFFFFFF */
    U32     Reserved1;        /**<Reserved*/
} SMAPI_SET_SWITCH_TIME_RESP,
*PTR_SMAPI_SET_SWITCH_TIME_RESP;

/**
 * @brief - List of command opcode in NP TLP Round Trip Time request
 *
 * @note  - API Op-code corresponding to this enum is SMAPI_CMD_NP_TLP_ROUND_TRIP_TIME
 **/
typedef enum _SMAPI_TLP_RTT_CMD_CODE
{
    SMAPI_TLP_RTT_CMD_CODE_CFG_TLP_FMT_TYPE = 0, /**< Monitor min and max round trip time for a NP TLP by matching format and type */
    SMAPI_TLP_RTT_CMD_CODE_READ = 1,             /**< Read min and max NP TLP round trip time */
    SMAPI_TLP_RTT_CMD_CODE_LAST
} SMAPI_TLP_RTT_CMD_CODE;

/**
 * @brief - API 'NP TLP Round Trip Time' request
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_NP_TLP_ROUND_TRIP_TIME
 **/
typedef struct _SMAPI_CMD_TLP_RTT_REQ
{
    U8     CmdCode;      /**< Cmd opcode */
    U8     PortNum;      /**< Port */
    U8     Type;         /**< NP TLP type, applicable when CmdCode is SMAPI_TLP_RTT_CMD_CODE_CFG_TLP_FMT_TYPE */
    U8     Format;       /**< NP TLP format, applicable when CmdCode is SMAPI_TLP_RTT_CMD_CODE_CFG_TLP_FMT_TYPE */
    U32    Reserved[3];  /**< Reserved */
} SMAPI_CMD_TLP_RTT_REQ, *PTR_SMAPI_CMD_TLP_RTT_REQ;

/**
 * @brief - API 'NP TLP Round Trip Time' response
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_NP_TLP_ROUND_TRIP_TIME
 **/
typedef struct _SMAPI_CMD_TLP_RTT_RSP
{
    U16    Status;        /**< SMAPI_STATUS returned by the SMAPI */
    U16    Reserved;      /**< Reserved */
    U32    RTTMin;        /**< RTT read from min TRT register */
    U32    RTTMax;        /**< RTT read from max TRT register */
    U32    Reserved1;     /**< Reserved1 */
} SMAPI_CMD_TLP_RTT_RSP, *PTR_SMAPI_CMD_TLP_RTT_RSP;

/**
 * @brief - enum for different operations of the SMAPI_CMD_DIAG_PORT_LINK_DOWN_CONDITION command.
 *          each bit corresponds to a different condition
 *
 * @note  - API Op-code corresponding to this enum is SMAPI_CMD_DIAG_PORT_LINK_DOWN_CONDITION
 */
typedef enum _SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_OPERATION
{
    /** operation will read registers and include data in response */
    SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_OPERATION_GET_STATUS_BIT =                  1<<0,
    /** enable bit to control link down on egress credit timeout for the specified timeout window */
    SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_OPERATION_LINK_DOWN_EGRESS_CREDIT_ENABLE =  1<<1,
    /** disable bit to control link down on egress credit timeout for the specified timeout window */
    SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_OPERATION_LINK_DOWN_EGRESS_CREDIT_DISABLE = 1<<2,
    // new operations go here, use power of two so each bit enables a unique condition
    SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_OPERATION_MAX /**< max value do not use */
} SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_OPERATION;

/**
 * @brief - enum for different timeout windows used by the SMAPI_CMD_DIAG_PORT_LINK_DOWN_CONDITION command
 *
 * @note  - These values correspond with hardware register value interpretation. They should not be modified
 *          without consulting the hardware team.
 *
 * @note  - API Op-code corresponding to this enum is SMAPI_CMD_DIAG_PORT_LINK_DOWN_CONDITION
 */
typedef enum _SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_EGRESS_CREDIT_TIMEOUT
{
    /**link down after 1ms of no egress credit */
    SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_EGRESS_CREDIT_TIMEOUT_1MS =    0,
    /**link down after 2ms of no egress credit */
    SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_EGRESS_CREDIT_TIMEOUT_2MS =    1,
    /**link down after 4ms of no egress credit */
    SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_EGRESS_CREDIT_TIMEOUT_4MS =    2,
    /**link down after 8ms of no egress credit */
    SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_EGRESS_CREDIT_TIMEOUT_8MS =    3,
    /**link down after 16ms of no egress credit */
    SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_EGRESS_CREDIT_TIMEOUT_16MS =   4,
    /**link down after 32ms of no egress credit */
    SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_EGRESS_CREDIT_TIMEOUT_32MS =   5,
    /**link down after 512ms of no egress credit */
    SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_EGRESS_CREDIT_TIMEOUT_512MS =  6,
    /**link down after 1024ms (approx 1 second) of no egress credit */
    SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_EGRESS_CREDIT_TIMEOUT_1024MS = 7
}SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_EGRESS_CREDIT_TIMEOUT;

/**
 * @brief - enum for different tlp types that can cause egress credit timeout
 *
 * @note - These values correspond with hardware register value interpretation. They should not be
 * modified without consulting the hardware team.
 *
 * @note  - API Op-code corresponding to this enum is SMAPI_CMD_DIAG_PORT_LINK_DOWN_CONDITION
 */
typedef enum _SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_TLP_TRIGGER_TYPE
{
    /** 0b00, tlp type of credit timeout is posted */
    SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_TLP_TRIGGER_TYPE_POSTED =     0x00,
    /** 0b01, tlp type of credit timeout is nonposted */
    SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_TLP_TRIGGER_TYPE_NONPOSTED =  0x01,
    /** 0b10, tlp type of credit timeout is completion */
    SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_TLP_TRIGGER_TYPE_COMPLETION = 0x02,
    /** 0b11, does not correspond to any tlp type */
    SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_TLP_TRIGGER_TYPE_NONE =       0x03
} SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_TLP_TRIGGER_TYPE;


/**
 * @brief - API Diag port link down condition request
 *
 * @note  - API Op-code corresponding to this request is SMAPI_CMD_DIAG_PORT_LINK_DOWN_CONDITION
 */
typedef struct _SMAPI_CMD_DIAG_PORT_LINK_DOWN_CONDITION_REQ
{
    U8     Operation;     /**< see enum SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_OPERATION */
    U8     Port;          /**< physical port number */
    U8     EgressCreditTimeoutPeriod; /**< see enum SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_EGRESS_CREDIT_TIMEOUT,
                                           ignored except for ENABLE LINK DOWN EGRESS CREDIT operation */
    U8     Reserved1;
    U32    Reserved2;
} SMAPI_CMD_DIAG_PORT_LINK_DOWN_CONDITION_REQ,
    *PTR_SMAPI_CMD_DIAG_PORT_LINK_DOWN_CONDITION_REQ;

/**
 * @brief - API Diag port link down condition response
 *
 * @note  - API Op-code corresponding to this response is SMAPI_CMD_DIAG_PORT_LINK_DOWN_CONDITION
 */
typedef struct _SMAPI_CMD_DIAG_PORT_LINK_DOWN_CONDITION_RESP
{
    U16     Status;          /**< Status mapped to SMAPI_STATUS_CODE */
    U16     Reserved1;
    U8      Operation;       /**< operation of corresponding request.
                                  Uses SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_OPERATION enum */
    U8      Reserved2;
    U8      EventOccurred;   /**< TRUE = event occurred, FALSE = event has not occurred */
    U8      TlpType;         /**< If an event occurred, what TLP type caused the event.
                                  See SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_TLP_TRIGGER_TYPE */
    U32     Reserved3;
} SMAPI_CMD_DIAG_PORT_LINK_DOWN_CONDITION_RESP,
    *PTR_SMAPI_CMD_DIAG_PORT_LINK_DOWN_CONDITION_RESP;

/**
 * @brief - Constants for Packet type for Credits
 *
 * @note  - API Op-codes corresponding to this enum are SMAPI_CMD_SETUP_CREDIT_CAPTURE
 *          and SMAPI_CMD_CREDIT_CONDITION_MON
 **/
typedef enum _SMAPI_CREDIT_PACKET_TYPE
{
    SMAPI_CREDIT_PACKET_TYPE_NE_POSTED      = 0,
    SMAPI_CREDIT_PACKET_TYPE_NE_NONPOSTED   = 1,
    SMAPI_CREDIT_PACKET_TYPE_NE_COMPLETION  = 2,
    SMAPI_CREDIT_PACKET_TYPE_FE_POSTED      = 3,
    SMAPI_CREDIT_PACKET_TYPE_FE_NONPOSTED   = 4,
    SMAPI_CREDIT_PACKET_TYPE_FE_COMPLETION  = 5,
    SMAPI_CREDIT_PACKET_TYPE_MAX
} SMAPI_CREDIT_PACKET_TYPE;

/**
 * @brief - Constants for Opcode for Credit setup
 *
 * @note  - API Op-code corresponding to this enum is SMAPI_CMD_SETUP_CREDIT_CAPTURE
 **/
typedef enum _SMAPI_CREDIT_SETUP_OPCODE
{
    SMAPI_CREDIT_SETUP_OPCODE_STOP     = 0,
    SMAPI_CREDIT_SETUP_OPCODE_START    = 1,
    SMAPI_CREDIT_SETUP_OPCODE_MAX
} SMAPI_CREDIT_SETUP_OPCODE;

/**
 * @brief - Credit generic request structure
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_SETUP_CREDIT_CAPTURE
 **/
typedef struct _SMAPI_CREDIT_SETUP_REQUEST
{
    U8      PortNum;                /**< Request Port number for CREDIT monitoring */
    U8      Opcode;                 /**< Opcode for Credit capture, @see SMAPI_CREDIT_SETUP_OPCODE*/
    U16     PacketType;             /**< Packet Type to monitor, @see SMAPI_CREDIT_PACKET_TYPE*/
    U32     Reserved[3];            /**< Reserved for alignment */
} SMAPI_CREDIT_SETUP_REQUEST, *PTR_SMAPI_CREDIT_SETUP_REQUEST;

/**
 * @brief - Credit generic response structure
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_SETUP_CREDIT_CAPTURE
 **/
typedef struct _SMAPI_CREDIT_SETUP_RESPONSE
{
    U16     Status;                 /**< CREDIT command status */
    U16     Reserved[3];            /**< Reserved for alignment */
} SMAPI_CREDIT_SETUP_RESPONSE, *PTR_SMAPI_CREDIT_SETUP_RESPONSE;

/**
 * @brief - Credit get data request structure
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_CREDIT_DATA
 **/
typedef struct _SMAPI_CREDIT_GET_DATA_REQUEST {
    U8      PortNum;                /**< Request Port number for CREDIT get data */
    U8      Reserved[7];            /**< Reserved for alignment */
} SMAPI_CREDIT_GET_DATA_REQUEST, *PTR_SMAPI_CREDIT_GET_DATA_REQUEST;

/**
 * @brief - Credit get data response structure
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_CREDIT_DATA
 **/
typedef struct _SMAPI_CREDIT_GET_DATA_RESPONSE
{
    U16     Status;                 /**< API Status */
    U16     PacketType;             /**< Packet Type to monitor*/
    U32     Reserved1;              /**< Reserved */
    struct {
        U32     low32;              /**< lower 32 bits */
        U32     high32;             /**< upper 32 bits */
    } TimeStamp;                    /**< timestamp */
    U32     HdrCredit;              /**< Live header Credits*/
    U32     PayloadCredit;          /**< Live data credits*/
    U32     Reserved2[6];           /**< Reserved */
} SMAPI_CREDIT_GET_DATA_RESPONSE, *PTR_SMAPI_CREDIT_GET_DATA_RESPONSE;



/** Structure defining Tx equalization values */
typedef struct _SMAPI_PSW_TX_EQ
{
    U8     Cm1;          /**< TX Override value for the tx_cm1_sel_ch<N> pin */
    U8     C0;           /**< TX Override value for the tx_c0_ch<N> pin */
    U8     Cp1;          /**< TX Override value for the tx_cp1_ch<N> pin */
    U8     Amp;          /**< TX Override value for the tx_amp_ch<N> pin */
    U8     Reserved[12]; /**< TX Reserved for future use */
} SMAPI_PSW_TX_EQ, *PTR_SMAPI_PSW_TX_EQ;

/** Structure defining Rx equalization values */
typedef struct _SMAPI_PSW_RX_EQ
{
    S8     DlevO;         /**< RX dlev_odd tap */
    S8     DlevE;         /**< RX dlev_even tap */
    S8     H2;            /**< RX h2 DFE tap */
    S8     H3;            /**< RX h3 DFE tap */
    S8     H4;            /**< RX h4 DFE tap */
    S8     H5;            /**< RX h5 DFE tap */
    S8     H6;            /**< RX h6 DFE tap */
    S8     H7;            /**< RX h7 DFE tap */
    S8     H8;            /**< RX h8 DFE tap */
    S8     H9;            /**< RX h9 DFE tap */
    S8     VGA;           /**< RX VGA */
    S8     AEQ;           /**< RX AEQ */
    S8     H1P;           /**< RX h1p_0 DFE tap */
    S8     H1N;           /**< RX h1n_0 DFE tap */
    U8     Qskw;          /**< RX skew-adaptation QSKEW value */
    U8     Reserved[9];   /**< Reserved for future use */
} SMAPI_PSW_RX_EQ, *PTR_SMAPI_PSW_RX_EQ;

/** Structure defining SerDes lane info */
typedef struct _SMAPI_SERDES_LANE_INFO
{
    SMAPI_PSW_TX_EQ TxEq; /**< TX equalization values */
    SMAPI_PSW_RX_EQ RxEq; /**< RX equalization values */
} SMAPI_SERDES_LANE_INFO, *PTR_SMAPI_SERDES_LANE_INFO;

/**
 * @brief - SMAPI SERDES Info Request option enumeration constants
 *
 * @note  - API Op-code corresponding to this enumeration data type is SMAPI_CMD_GET_SERDES_INFO
 **/
typedef enum _SMAPI_SERDES_REQ_OPTION {
    SMAPI_SERDES_REQ_OPTION_LANE                = 1,        /* SerDes info request option lane */
    SMAPI_SERDES_REQ_OPTION_PORT                = 2,        /* SerDes info request option port */
} SMAPI_SERDES_REQ_OPTION;

/**
 * @brief - SERDES INFO Request Structure
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_SERDES_INFO
 **/
typedef struct _SMAPI_SERDES_INFO_REQUEST
{
    U8       SerDesInfoReqOption;                           /**< SerDes info request option (SMAPI_SERDES_REQ_OPTION) */
    U8       Reserved;                                      /**< Reserved */
    U16      SerDesInfoReqArgument;                         /**< Lane number OR Port number OR Switch number */
} SMAPI_SERDES_INFO_REQUEST, *PTR_SMAPI_SERDES_INFO_REQUEST;

/**
 * @brief - SERDES INFO Response Structure
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_SERDES_INFO
 **/
typedef struct _SMAPI_SERDES_INFO_RESPONSE
{
    U16   SerDesInfoStatus;                                 /**< SerDes info command status */
    U8    SerDesInfoReqOption;                              /**< SerDes info request option (SMAPI_SERDES_REQ_OPTION) */
    U8    SerDesInfoPswVersion;                             /**< PSW serdes version */

    union
    {
        struct
        {
            SMAPI_PSW_TX_EQ TxEq;
            SMAPI_PSW_RX_EQ RxEq;
        } Lane;                                             /**< SerDes lane info */

        struct
        {
            U8                     validNumLanes;
            U8                     Reserved[3];
            SMAPI_SERDES_LANE_INFO lane[SMAPI_MAX_LANES_PER_PORT];
        } Port;                                             /**< SerDes port info */

    } RspData;
} SMAPI_SERDES_INFO_RESPONSE, *PTR_SMAPI_SERDES_INFO_RESPONSE;

/**
 * @brief - Current public key size
 *
 * @note  - API Op-code corresponding to this macro is SMAPI_CMD_GET_SECURE_BOOT_INFO
 **/
#define SMAPI_CURRENT_PUBLIC_KEY_SIZE       128       /**< size of current public key in use to sign the image */

/**
 * @brief - Number of secure key slots
 *
 * @note  - API Op-code corresponding to this macro is SMAPI_CMD_GET_SECURE_BOOT_INFO
 **/
#define SMAPI_SECURE_KEY_SLOT_SIZE            8       /**< Max number of secure boot key slots */

/**
 * @brief - Security management key digest length
 *
 * @note  - API Op-code corresponding to this macro is SMAPI_CMD_GET_SECURE_BOOT_INFO
 **/
#define SMAPI_SECURE_KEY_DIGEST_LENGTH       12       /**< security key Digest length */

/**
 * @brief - This enum indicates secure boot hash algorithm
 *
 * @note  - API Op-code corresponding to this enumeration is SMAPI_CMD_GET_SECURE_BOOT_INFO
 **/
typedef enum _SMAPI_SECURE_BOOT_HASH_ALGO
{
    SMAPI_HASH_ENTRY_ALGORITM_SHA3_384        = 0x61, /**< SHA3-384 */
    SMAPI_HASH_ENTRY_ALGORITM_SHA3_512        = 0x62  /**< SHA3-512 */
} SMAPI_SECURE_BOOT_HASH_ALGO;

/**
 * @brief - This enum indicates secure boot encryption algorithm
 *
 * @note  - API Op-code corresponding to this enumeration is SMAPI_CMD_GET_SECURE_BOOT_INFO
 **/
typedef enum _SMAPI_SECURE_BOOT_ENCRYPTION_ALGO
{
    SMAPI_HASH_ENTRY_ENC_RSA4096              = 5,    /**< RSA4096 */
    SMAPI_HASH_ENTRY_ENC_RSA3072              = 6     /**< RSA3072 */
} SMAPI_SECURE_BOOT_ENCRYPTION_ALGO;

/**
 * @brief - This enum indicates secure boot mode
 *
 * @note  - API Op-code corresponding to this enumeration is SMAPI_CMD_GET_SECURE_BOOT_INFO
 **/
typedef enum _SMAPI_SECURE_BOOT_MODE
{
    SMAPI_SECURE_BOOT_CONFIG      = 1,        /**< Config Secure */
    SMAPI_SECURE_BOOT_HARD        = 2,        /**< Hard Secure */
    SMAPI_SECURE_BOOT_DEBUG       = 3,        /**< Secure Debug */
    SMAPI_SECURE_BOOT_INVALID     = 4,        /**< Invalid */
    SMAPI_SECURE_BOOT_TAMPERED    = 5,        /**< Tampered */
    SMAPI_SECI_BOOT_MODE_MAX                  /**< Max value - Not a state */
} SMAPI_SECURE_BOOT_MODE;

/**
 * @brief - API 'show secure boot info' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_SECURE_BOOT_INFO
 **/
typedef struct _SMAPI_CMD_SECURE_BOOT_REQ
{
    SMAPI_SWITCH_ID             SwitchId;               /**< Switch Id */
    U16                         Reserved;               /**< Reserved */
} SMAPI_CMD_SECURE_BOOT_REQ, *PTR_SMAPI_CMD_SECURE_BOOT_REQ;

/**
 * @brief - API 'show secure boot info' response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_SECURE_BOOT_INFO
 **/
typedef struct _SMAPI_CMD_SECURE_BOOT_RESP
{

    U8  SBMode;                                                                    /**< Indicate the switch's Secure Boot mode @SMAPI_SECURE_BOOT_MODE */
    U8  SBState;                                                                   /**< 0 - Secure Boot Disabled, 1 - Secure Boot Enabled */
    /*
     * ------------------------------------------------------------------------
     * !!!     Below fields are valid only if secure boot is enabled        !!!
     * ------------------------------------------------------------------------
     */
    U8      SecurityVersionNumber;                                                 /**< Security Version Number */
    U8      NumSlots;                                                              /**< Indicate the total number of public key digest array */
    U8      SlotsAvailable;                                                        /**< Indicate the number of unused public key digest array */
    U8      KeyDigestHashAlgo;                                                     /**< Indicate the hash algorithm used for public key digest */
    U8      CurrentFwDigestHashAlgo;                                               /**< Indicate the hash algorithm used for FW component digest */
    U8      CurrentFwEncryptionAlgo;                                               /**< Indicates encryption algorithm used for signing FW components */
    U32     CurrentKey[SMAPI_CURRENT_PUBLIC_KEY_SIZE];                             /**< The current public key in use to sign the image */
    U32     KeyDigest[SMAPI_SECURE_KEY_SLOT_SIZE][SMAPI_SECURE_KEY_DIGEST_LENGTH]; /**< Maximum secure key slots and the digest length */
} SMAPI_CMD_SECURE_BOOT_RESP, *PTR_SMAPI_CMD_SECURE_BOOT_RESP;

/**
 * @brief - API 'SPDM secure data length' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_SPDM_SECURE_DATALEN
 **/
typedef struct _SMAPI_CMD_SPDM_SECURE_DATALEN_REQ
{
    SMAPI_SWITCH_ID             SwitchId;               /**< Switch Id */
    U16                         Reserved;               /**< Reserved */
} SMAPI_CMD_SPDM_SECURE_DATALEN_REQ, *PTR_SMAPI_CMD_SPDM_SECURE_DATALEN_REQ;


/**
 * @brief - API 'Get the size of the SPDM security protocol information'
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_SPDM_SECURE_DATALEN
 *          This API must be called prior to SMAPI_CMD_GET_SPDM_SECURE_INFO in-order to get the data length.
 **/
typedef struct _SMAPI_CMD_SPDM_SECURE_DATALEN_RESP
{
    U16                         dataLen;                /**< SPDM security protocol payload size (in bytes),
                                                             This does not include response header size */
    U16                         Reserved;               /**< Reserved to DWORD Align */
} SMAPI_CMD_SPDM_SECURE_DATALEN_RESP, *PTR_SMAPI_CMD_SPDM_SECURE_DATALEN_RESP;

/**
 * @brief - Maximum number of SPDM version supported
 *
 * @note  - API Op-code corresponding to this macro is SMAPI_CMD_GET_SPDM_SECURE_INFO
 **/
#define SMAPI_SPDM_MAX_VERSION_SUPPORTED   5            /**< Max number of SPDM revision supported */

/**
 * @brief - Base Hash Algorithm.
 *
 * @note  - API Op-code corresponding to this enum is SMAPI_CMD_GET_SPDM_SECURE_INFO
 **/
typedef enum _SMAPI_SEC_HASH_ALGO
{
   SMAPI_SEC_HASH_ALGO_SHA256   = 0x1,                  /**< SHA2-256 */
   SMAPI_SEC_HASH_ALGO_SHA384   = 0x2,                  /**< SHA2-384 */
   SMAPI_SEC_HASH_ALGO_SHA512   = 0x4,                  /**< SHA2-512 */
   SMAPI_SEC_HASH_ALGO_SHA3_256 = 0x8,                  /**< SHA3-256 */
   SMAPI_SEC_HASH_ALGO_SHA3_384 = 0x10,                 /**< SHA3-384 */
   SMAPI_SEC_HASH_ALGO_SHA3_512 = 0x20,                 /**< SHA3-512 */
} SMAPI_SEC_HASH_ALGO;

/**
 * @brief - Asymmetric encryption algorithms for signature.
 *
 * @note  - API Op-code corresponding to this enum is SMAPI_CMD_GET_SPDM_SECURE_INFO
 **/
typedef enum _SMAPI_SEC_ALGO_ECDSA
{
    SMAPI_SEC_ALGO_RSASSA_2048         = 0x1,           /**< TPM_ALG_RSASSA_2048 */
    SMAPI_SEC_ALGO_RSAPSS_2048         = 0x2,           /**< TPM_ALG_RSAPSS_2048 */
    SMAPI_SEC_ALGO_RSASSA_3072         = 0x4,           /**< TPM_ALG_RSASSA_3072 */
    SMAPI_SEC_ALGO_RSAPSS_3072         = 0x8,           /**< TPM_ALG_RSAPSS_3072 */
    SMAPI_SEC_ALGO_ECDSA_ECC_NIST_P256 = 0x10,          /**< TPM_ALG_ECDSA_ECC_NIST_P256 */
    SMAPI_SEC_ALGO_RSASSA_4096         = 0x20,          /**< TPM_ALG_RSASSA_4096 */
    SMAPI_SEC_ALGO_RSAPSS_4096         = 0x40,          /**< TPM_ALG_RSAPSS_4096 */
    SMAPI_SEC_ALGO_ECDSA_ECC_NIST_P384 = 0x80,          /**< TPM_ALG_ECDSA_ECC_NIST_P384 */
    SMAPI_SEC_ALGO_ECDSA_ECC_NIST_P521 = 0x100,         /**< TPM_ALG_ECDSA_ECC_NIST_P521 */
} SMAPI_SEC_ALGO_ECDSA;

/**
 * @brief - API 'SPDM security protocol information' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_SPDM_SECURE_INFO
 **/
typedef struct _SMAPI_CMD_SPDM_SECURE_REQ
{
    SMAPI_SWITCH_ID             SwitchId;               /**< Switch Id */
    U16                         Reserved;               /**< Reserved */
} SMAPI_CMD_SPDM_SECURE_REQ, *PTR_SMAPI_CMD_SPDM_SECURE_REQ;

/**
 * @brief - Security management supported version numbers
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_SPDM_SECURE_INFO
 **/
typedef struct _SMAPI_SECURE_VERSION
{
    U16    Major   : 4;                     /**< Security revision major Number */
    U16    Minor   : 4;                     /**< Security revision minor Number */
    U16    Update  : 4;                     /**< Security revision update Number */
    U16    Alpha   : 4;                     /**< Security revision alpha Number */
} SMAPI_SECURE_VERSION, *PTR_SMAPI_SECURE_VERSION;

/**
 * @brief - Security management slot status
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_SPDM_SECURE_INFO
 **/
typedef struct _SMAPI_SECURE_SLOT_STATUS
{
    struct
    {
        U32    IsSlotInUse  : 1;          /**< 1=Slot is in use - contains certificate */
        U32    IsSlotSealed : 1;          /**< 1=Sealed slot can be used only once - valid even if IsSlotInUse is 0 */
        U32    Reserved     :30;          /**< Reserved for future use */
    } Status;                             /**< Bit-fields describes the status of a slot within a slot group */

    U8     SlotGroupNumber;               /**< Slot group number - Only one slot group is supported */
    U8     SlotNumber;                    /**< Slot number within the slot group */
    U16    CertChainLength;               /**< Certificate Chain Length */
} SMAPI_SECURE_SLOT_STATUS, *PTR_SMAPI_SECURE_SLOT_STATUS;

/**
 * @brief - API 'show SPDM security protocol information' response
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_SPDM_SECURE_INFO
 **/
typedef struct _SMAPI_CMD_SPDM_SECURE_RESP
{
    U8                       NumSlotGroups;                                               /**< Number of slot groups supported */
    U8                       NumSlots;                                                    /**< Number of slots supported */
    U8                       Reserved01[3];                                               /**< Reserved for future use */
    U8                       RevisionCount;                                               /**< Available number of security revision supported */
    SMAPI_SECURE_VERSION     SecurityRevisionSupported[SMAPI_SPDM_MAX_VERSION_SUPPORTED]; /**< Security revision list of all supported versions @SMAPI_SECURE_VERSION*/
    SMAPI_SECURE_VERSION     CurSecurityRevision;                                         /**< Curent Security revision @SMAPI_SECURE_VERSION*/
    U16                      MaxCertChainLength;                                          /**< Max Certificate chain length (in bytes) */
    U32                      BaseAsymAlgo;                                                /**< Supported asymmetric algorithms @SMAPI_SEC_ALGO_ECDSA */
    U32                      BaseHashAlgo;                                                /**< Supported hash algorithms @SMAPI_SEC_HASH_ALGO */
    SMAPI_SECURE_SLOT_STATUS SlotStatus[SMAPI_SECURE_KEY_SLOT_SIZE];                      /**< Slot status array based on number of certificate slot supported */
} SMAPI_CMD_SPDM_SECURE_RESP, *PTR_SMAPI_CMD_SPDM_SECURE_RESP;

/**
 * @brief - enum for different types of query operations
 *
 * @note  - API Op-code corresponding to this enum is SMAPI SMAPI_CMD_GET_TAG_SB_TIMEOUT
 **/
typedef enum _SMAPI_TIMEOUT_QUERY_MODE
{
    SMAPI_TIMEOUT_QUERY_MODE_RUNTIME = 0,   /**< Query data stored in the current session */
    SMAPI_TIMEOUT_QUERY_MODE_FLASH   = 1,   /**< Query data stored in the flash */
    // New values need to be added here
    SMAPI_TIMEOUT_QUERY_MODE_MAX,           /**< do not use this max value */
} SMAPI_TIMEOUT_QUERY_MODE;

/**
 * @brief - SMAPI Get Tag Scoreboard Timeout Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_TAG_SB_TIMEOUT
 **/
typedef struct _SMAPI_CMD_GET_TAG_SB_TIMEOUT_REQ
{
    U8     StationNum;                  /**< Station to be queried */
    U8     Reserved0;                   /**< Reserved */
    U8     QueryMode;                   /**< See enum SMAPI_TIMEOUT_QUERY_MODE */
    U8     Reserved1;                   /**< Reserved */
    U32    Reserved2;
} SMAPI_CMD_GET_TAG_SB_TIMEOUT_REQ, *PTR_SMAPI_CMD_GET_TAG_SB_TIMEOUT_REQ;

/**
 * @brief - SMAPI Get Tag Scoreboard Timeout Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_TAG_SB_TIMEOUT
 **/
typedef struct _SMAPI_CMD_GET_TAG_SB_TIMEOUT_RESP
{
    U16   Status;                       /**< Operation Status mapped to SMAPI_STATUS_CODE */
    U16   Reserved0;                    /**< Reserved */

    U8    TimeoutMode : 1;              /**< If set to 1, station timeout is enabled.
                                             If set to 0, device TagSBTimeout is applied to all stations in the switch */
    U8    Reserved1 : 7;
    U8    Reserved2[3];                 /**< Reserved */

    U8    StationNum;                   /**< Station number that was requested */
    U8    Reserved3;                    /**< Reserved */
    U16   TimeoutVal;                   /**< TagSBTimeout value in ms*/

} SMAPI_CMD_GET_TAG_SB_TIMEOUT_RESP, *PTR_SMAPI_CMD_GET_TAG_SB_TIMEOUT_RESP;

/**
 * @brief - enum for different types of write operations
 *
 * @note  - API Op-code corresponding to this enum is SMAPI_CMD_SET_TAG_SB_TIMEOUT
 **/
typedef enum _SMAPI_TIMEOUT_UPDATE_MODE
{
    SMAPI_TIMEOUT_UPDATE_MODE_RUNTIME           = 0,   /**< Update current runtime setting. Setting is restored back to default in next session after reboot */
    SMAPI_TIMEOUT_UPDATE_MODE_FLASH             = 1,   /**< Update the related persistent page in flash */
    SMAPI_TIMEOUT_UPDATE_MODE_RUNTIME_AND_FLASH = 2,   /**< Update the related persistent page in flash and runtime setting */
    SMAPI_TIMEOUT_UPDATE_MODE_MAX,                     /**< do not use this max value */
} SMAPI_TIMEOUT_UPDATE_MODE;

/**
 * @brief - SMAPI Set Tag Scoreboard Timeout Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_SET_TAG_SB_TIMEOUT
 **/
typedef struct _SMAPI_CMD_SET_TAG_SB_TIMEOUT_REQ
{
    U8     StationNum;                     /**< Station number to be updated */
    U8     Reserved0;                      /**< Reserved */
    U8     UpdateMode;                     /**< See enum SMAPI_TIMEOUT_UPDATE_MODE */
    U8     Reserved1;                      /**< Reserved */

    U16    TimeoutVal;                     /**< New TagSBTimeout value in ms*/
    U16    Reserved2;                      /**< Reserved */

} SMAPI_CMD_SET_TAG_SB_TIMEOUT_REQ, *PTR_SMAPI_CMD_SET_TAG_SB_TIMEOUT_REQ;

/**
 * @brief - SMAPI Set Tag Scoreboard Timeout Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_SET_TAG_SB_TIMEOUT
 **/
typedef struct _SMAPI_CMD_SET_TAG_SB_TIMEOUT_RESP
{
    U16   Status;                       /**< Operation Status mapped to SMAPI_STATUS_CODE */
    U16   Reserved;                     /**< Reserved */
} SMAPI_CMD_SET_TAG_SB_TIMEOUT_RESP, *PTR_SMAPI_CMD_SET_TAG_SB_TIMEOUT_RESP;

/**
 * @brief - Buffer Identifiers
 *
 * @note  - Different Buffer IDs to identify the buffer types
 **/
typedef enum _SMAPI_HISTORY_BUFFER_ID
{
    SMAPI_HISTORY_BUFFER_BUFFER_ID_GENERIC_EVENT   = 0x0,  /**< General Purpose Diagnostic Event Buffer */
    SMAPI_HISTORY_BUFFER_BUFFER_ID_PERFORMANCE     = 0x1,  /**< Performance buffer */
    SMAPI_HISTORY_BUFFER_BUFFER_ID_ANOMALY         = 0x2,  /**< Unexpected events monitoring capture */
    SMAPI_HISTORY_BUFFER_BUFFER_ID_MAX                     /**< Max value. Do not use */
} SMAPI_HISTORY_BUFFER_ID;

/** SMAPI History Buffer Categories */
typedef enum _SMAPI_HISTORY_BUFFER_CATEGORY
{
    SMAPI_HISTORY_BUFFER_CATEGORY_GENERIC           = 0,   /**< Generic Category */
    SMAPI_HISTORY_BUFFER_CATEGORY_PERF_MONITOR      = 1,   /**< Performance Monitoring Category */
    SMAPI_HISTORY_BUFFER_CATEGORY_ANOMALY_MONITOR   = 2,   /**< Anomaly Monitoring Category */
    SMAPI_HISTORY_BUFFER_CATEGORY_MAX                      /**< Max value. Do not use */
} SMAPI_HISTORY_BUFFER_CATEGORY;

/** SMAPI History Buffer Category Anomaly Monitor Subcategories */
typedef enum _SMAPI_HISTORY_BUFFER_ANOMALY_MONITOR_SUBCATEGORY
{
    SMAPI_HISTORY_BUFFER_ANOMALY_MONITOR_SUBCATEGORY_LTSSM = 0,     /**< LTSSM capture */
    SMAPI_HISTORY_BUFFER_ANOMALY_MONITOR_SUBCATEGORY_CREDITS = 1,   /**< Credit monitoring */
    SMAPI_HISTORY_BUFFER_ANOMALY_MONITOR_SUBCATEGORY_MAX            /**< Max value. Do not use */
} SMAPI_HISTORY_BUFFER_ANOMALY_MONITOR_SUBCATEGORY;

/** SMAPI History Buffer entry header */
typedef struct _SMAPI_HISTORY_BUFFER_ENTRY_HEADER
{
    U8  PayloadLengthInDw;      /**< Payload size in DWORD excluding header */
    U8  Port;                   /**< Specifies the port number of this entry */
    U16 SeqNum;                 /**< Sequence number to identify this entry */
                                /**< Do not move the first DWORD */
    U16 Category;               /**< History Category */
    U16 SubCategory;            /**< History Sub Category*/
    U32 TimestampHigh;          /**< Timestamp when failure occurs */
    U32 TimestampLow;           /**< Timestamp when failure occurs */
    U32 Reserved1;
} SMAPI_HISTORY_BUFFER_ENTRY_HEADER;

/** SMAPI History Buffer entry */
typedef struct _SMAPI_HISTORY_BUFFER_ENTRY
{
    SMAPI_HISTORY_BUFFER_ENTRY_HEADER hdr;  /**< History buffer entry header */
    U8 payload[1];                          /**< History buffer entry payload. Varies depending
                                                 on entry Category and SubCategory. */
} SMAPI_HISTORY_BUFFER_ENTRY;

/** Trigger Types (for credits)*/
typedef enum _SMAPI_CREDIT_TRIGGER_TYPE
{
    SMAPI_CREDIT_TRIGGER_TYPE_NONE       = 0,
    SMAPI_CREDIT_TRIGGER_TYPE_HEADER     = 1,
    SMAPI_CREDIT_TRIGGER_TYPE_PAYLOAD    = 2,
    SMAPI_CREDIT_TRIGGER_TYPE_EITHER     = 3,
    SMAPI_CREDIT_TRIGGER_TYPE_TYPE_MAX
} SMAPI_CREDIT_TRIGGER_TYPE;

/** Union describing Anomaly Monitoring capture context depending on monitoring type. To
 *  be used in structures related to Anomaly Monitoring captures.
 */
typedef union _SMAPI_HISTORY_BUFFER_ANOMALY_MONITOR_CAPTURE_CONTEXT
{
    struct
    {
        U16 TriggerState;       /**< LTSSM state that triggers monitoring upon occurence. Mapped
                                     to SMAPI_LTSSM_TRIGGER_VALUE. */
        U16 Reserved[7];
    } Ltssm;
    struct
    {
        U16 PacketType;         /**< TLP packet type to monitor.
                                     Mapped to SMAPI_CREDIT_PACKET_TYPE */
        U8  LowCreditThreshold; /**< Low credit threshold. i.e., if the credit falls below this value,
                                     then the condition will trigger monitoring. */
        U8  TriggerType;        /**< Determines if trigger will be based on header, payload, or either.
                                     Mapped to SMAPI_CREDIT_TRIGGER_TYPE */
        U32 Reserved1[3];
    } Credits;

} SMAPI_HISTORY_BUFFER_ANOMALY_MONITOR_CAPTURE_CONTEXT;

/** SMAPI History Buffer Anomaly Monitoring entry payload */
typedef struct _SMAPI_HISTORY_BUFFER_ANOMALY_MONITOR_PAYLOAD
{
    U32                                                         BuffAddr;               /**< Location of data capture in OCM */
    U16                                                         NumEntries;             /**< Number of entries in data capture */
    U8                                                          EntrySize;              /**< The size of each capture entry in bytes*/
    U8                                                          Decoded;                /**< If 0, each entry in the data capture is raw data.
                                                                                             If 1, each entry in the data capture is decoded data. */
    SMAPI_HISTORY_BUFFER_ANOMALY_MONITOR_CAPTURE_CONTEXT        Context;                /**< Union containing details about capture settings */
    U32     Reserved1[4];           /**< Reserved */
} SMAPI_HISTORY_BUFFER_ANOMALY_MONITOR_PAYLOAD, *PTR_SMAPI_HISTORY_BUFFER_ANOMALY_MONITOR_PAYLOAD;

/** SMAPI History Buffer Performance Monitoring entry payload */
typedef struct _SMAPI_HISTORY_BUFFER_PERF_MONITOR_PAYLOAD
{
    U32           PerfDataBitmask;     /**< The bitmask supplied by the user when monitoring was set up. Specifies which
                                            registers are present in the following payload data. See the enum SMAPI_PERF_REGISTERS_LOC
                                            for info on which bits correspond to which registers. For each register bit that is 1, from least
                                            significant to most significant, 64 bits of the following Payload field correspond to that register's
                                            value. Ex) bit 0 is 1, bits 63:0 of Payload are Ingress Posted Header data.
                                            */
    U32           Payload[1];          /**< Performance data for registers specified in PerfDataBitmask */
} SMAPI_HISTORY_BUFFER_PERF_MONITOR_PAYLOAD, *PTR_SMAPI_HISTORY_PERF_MONITOR_PAYLOAD;

/**
 * @brief - Buffer attributes for a specific history buffer
 *
 * @note  - Structure of buffer attributes
 **/
typedef struct _SMAPI_HISTORY_BUFFER_ATTRIBUTES
{
    U32    BufferId;               /**< Unique Id for this buffer type */
    U32    TotalSize;              /**< Total Size of the Buffer */
    U32    FreeSpace;              /**< Remaining available size of the Buffer */
    U16    Count;                  /**< Number of entries present in the Buffer */
    U16    ConfigOptions;          /**< Buffer Configuration options*/
    U16    RolloverCount;          /**< Number of times the buffer was overwritten since the switch booted */
    U16    Reserved1;
    U32    Reserved2[5];
} SMAPI_HISTORY_BUFFER_ATTRIBUTES, *PTR_SMAPI_HISTORY_BUFFER_ATTRIBUTES;

/**
 * @brief - Get History buffer attributes request structure
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_SW_HISTORY_BUFFER_ATTRIBUTES
 **/
typedef struct _SMAPI_GET_SWITCH_HISTORY_BUFFER_ATTRIBUTES_REQ
{
    U32    Reserved0;      /**< Reserved*/
    U32    Reserved1;      /**< Reserved*/
} SMAPI_GET_SWITCH_HISTORY_BUFFER_ATTRIBUTES_REQ, *PTR_SMAPI_GET_SWITCH_HISTORY_BUFFER_ATTRIBUTES_REQ;

/**
 * @brief - Get History buffer attributes response structure
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_SW_HISTORY_BUFFER_ATTRIBUTES
 **/
typedef struct _SMAPI_GET_SWITCH_HISTORY_BUFFER_ATTRIBUTES_RESP
{
    U16    Status;                                         /**< Operation Status */
    U16    NoOfBuffers;                                    /**< Number of Buffer attributes present in this response
                                                                This will be same as SMAPI_SWITCH_PROP.NumHistoryBuffer */
    U32    Reserved;
    SMAPI_HISTORY_BUFFER_ATTRIBUTES BufferAttribute[1]; /**< Array of all buffer attributes - there will be NoOfBuffers entries */
} SMAPI_GET_SWITCH_HISTORY_BUFFER_ATTRIBUTES_RESP,*PTR_SMAPI_GET_SWITCH_HISTORY_BUFFER_ATTRIBUTES_RESP;

/**
 * @brief - History configuration options
 *
 * @note  - Various configuration options to control history buffer properties
 **/
typedef enum _SMAPI_HISTORY_BUFFER_CONFIG_OPTION
{
    SMAPI_HISTORY_BUFFER_CONFIG_OPTION_ENABLE        = 0x1,  /**< Enable this specific history buffer */
    SMAPI_HISTORY_BUFFER_CONFIG_OPTION_ROLLOVER_EN   = 0x2   /**< Overwrite of entries allowed */
} SMAPI_HISTORY_BUFFER_CONFIG_OPTION;

/**
 * @brief - Configure History buffer  request structure
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_CONFIGURE_HISTORY_BUFFER
 **/
typedef struct _SMAPI_CONFIGURE_HISTORY_BUFFER_REQ
{
    U32    BufferID;            /**< Buffer ID which need to be configured */
    U16    ConfigOptions;       /**< Buffer configuration options*/
    U16    Reserved0;
    U32    Reserved1;
} SMAPI_CONFIGURE_HISTORY_BUFFER_REQ, *PTR_SMAPI_CONFIGURE_HISTORY_BUFFER_REQ;

/**
 * @brief - Configure History buffer response structure
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_CONFIGURE_HISTORY_BUFFER
 **/
typedef struct _SMAPI_GCONFIGURE_HISTORY_BUFFER_RESP
{
    U16    Status;                  /**< Operation Status */
    U16    Reserved0;               /**< Reserved */
    U32    BufferID;                /**< Buffer ID corresponding to this response */
    U32    Reserved1;
} SMAPI_CONFIGURE_HISTORY_BUFFER_RESP,*PTR_SMAPI_CONFIGURE_HISTORY_BUFFER_RESP;

/**
 * @brief History buffer retrieve attributes
 *
 * @note  Defines different methods the entries can be retrieved from the history buffer
 **/
typedef enum _SMAPI_HISTORY_BUFFER_RETRIEVE_ATTRIBUTES
{
   SMAPI_HISTORY_BUFFER_ATTRIBUTE_BEGINNING       = 0,  /**< Beginning entries will be retrieved */
   SMAPI_HISTORY_BUFFER_ATTRIBUTE_END             = 1   /**< Entries in the end will be retrieved */
} SMAPI_HISTORY_BUFFER_RETRIEVE_ATTRIBUTES;

/**
 * @brief - Gets the entries from history buffer
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_HISTORY_BUFFER_ENTRIES
 **/
typedef struct _SMAPI_GET_HISTORY_BUFFER_ENTRIES_REQ
{
    U32    BufferID;                   /**< Buffer ID from which the entries to be retrieved */
    U16    Attributes;                 /**< Buffer Attributes Beginning/End */
    U16    SeqNum;                     /**< Starting sequence number requested */
    U16    Count;                      /**< Number of entries requested */
    U16    Reserved1;                  /**< Reserved */
    U32    Reserved2;                  /**< Reserved */
} SMAPI_GET_HISTORY_BUFFER_ENTRIES_REQ, *PTR_SMAPI_GET_HISTORY_BUFFER_ENTRIES_REQ;

/**
 * @brief - Get entries from history buffer response structure
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_GET_HISTORY_BUFFER_ENTRIES
 **/
typedef struct _SMAPI_GET_HISTORY_BUFFER_ENTRIES_RESP
{
    U16    Status;                    /**< Operation Status */
    U16    Reserved0;                 /**< Reserved */
    U32    BufferID;                  /**< Buffer ID corresponding to this response */
    U16    Count;                     /**< Number of entries in response buffer */
    U16    RemainingEntriesCount;     /**< Remaining entries in the history buffer */
    U32    RemainingEntriesSize;      /**< Total size of the remaining entries in the buffer */
    U16    RolloverCount;             /**< Number of times the buffer overwritten since the last get command */
    U16    Reserved1;                 /**< Reserved */
    U32    Reserved2;
    U32    Payload[1];                /**< Payload */
} SMAPI_GET_HISTORY_BUFFER_ENTRIES_RESP,*PTR_SMAPI_GET_HISTORY_BUFFER_ENTRIES_RESP;

/**
 * @brief - Clear history buffer request structure
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_CLEAR_HISTORY_BUFFER
 **/
typedef struct _SMAPI_CLEAR_HISTORY_BUFFER_REQ
{
    U32    BufferID;                    /**< Buffer ID to which the clear request is targeted */
    U32    Reserved2;
} SMAPI_CLEAR_HISTORY_BUFFER_REQ, *PTR_SMAPI_CLEAR_HISTORY_BUFFER_REQ;

/**
 * @brief - Clear history buffer response structure
 *
 * @note  - API Op-code corresponding to this structure is SMAPI_CMD_CLEAR_HISTORY_BUFFER
 **/
typedef struct _SMAPI_CLEAR_HISTORY_BUFFER_RESP
{
    U16    Status;                      /**< Operation Status */
    U16    Reserved0;                   /**< Reserved */
    U32    BufferID;                    /**< Buffer ID corresponding to this response */
    U32    Reserved1;                   /**< Reserved */
} SMAPI_CLEAR_HISTORY_BUFFER_RESP,*PTR_SMAPI_CLEAR_HISTORY_BUFFER_RESP;

/**
 * @brief - SMAPI Performance registers bit location value enum
 *
 * @note  - API Op-code corresponding to this enumeration data type is SMAPI_CMD_SETUP_PERF_MONITOR
 **/
typedef enum _SMAPI_PERF_REGISTERS_LOC {
    SMAPI_INGRESS_POSTED_HDR         = 1 << 0,        /* Ingress Posted Header */
    SMAPI_INGRESS_POSTED_DW          = 1 << 1,        /* Ingress Posted DW */
    SMAPI_INGRESS_NONPOSTED_HDR      = 1 << 2,        /* Ingress NonPosted Header */
    SMAPI_INGRESS_NONPOSTED_DW       = 1 << 3,        /* Ingress NonPosted DW */
    SMAPI_INGRESS_CPL_HDR            = 1 << 4,        /* Ingress Completion Header */
    SMAPI_INGRESS_CPL_DW             = 1 << 5,        /* Ingress Completion DW */
    SMAPI_INGRESS_DLLP               = 1 << 6,        /* Ingress DLLP */
    SMAPI_EGRESS_POSTED_HDR          = 1 << 16,       /* Egress Posted Header */
    SMAPI_EGRESS_POSTED_DW           = 1 << 17,       /* Egress Posted DW */
    SMAPI_EGRESS_NONPOSTED_HDR       = 1 << 18,       /* Egress NonPosted Header */
    SMAPI_EGRESS_NONPOSTED_DW        = 1 << 19,       /* Egress NonPosted DW */
    SMAPI_EGRESS_CPL_HDR             = 1 << 20,       /* Egress Completion Header */
    SMAPI_EGRESS_CPL_DW              = 1 << 21,       /* Egress Completion DW */
    SMAPI_EGRESS_DLLP                = 1 << 22,       /* Egress DLLP */
} SMAPI_PERF_REGISTERS_LOC;

/**
 * @brief - Setup Performance Monitoring Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_SETUP_PERF_MONITOR
 **/
typedef struct _SMAPI_SETUP_PERF_MONITORING_REQ
{
    U32           Interval;            /**< Interval of time to measure counters in ms */
    U32           Iterations;          /**< Iterations */
    U32           PerfDataBitmask;     /**< User can specify which registers they are interested in @see SMAPI_PERF_REGISTERS_LOC */
    U32           PortMask[5];         /**< PortMask to indicate the ports to start monitoring on */
    U32           Reserved2[6];        /**< Reserved */
} SMAPI_SETUP_PERF_MONITORING_REQ, * PTR_SMAPI_SETUP_PERF_MONITORING_REQ;

/**
 * @brief - Setup Performance Monitoring Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_SETUP_PERF_MONITOR
 **/
typedef struct _SMAPI_SETUP_PERF_MONITORING_RESP
{
    U16           Status;              /**< SMAPI Returned Status, 0x00 */
    U16           Reserved;            /**< Reserved, 0x02 */
} SMAPI_SETUP_PERF_MONITORING_RESP, * PTR_SMAPI_SETUP_PERF_MONITORING_RESP;


/**
 * @brief - Arm LTSSM trigger monitoring at a port.
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_SETUP_LTSSM_MONITOR
 **/
typedef struct _SMAPI_SETUP_LTSSM_MONITOR_REQ
{
    U8          PortNum;                    /**< Port to be monitored. Only one per station is allowed. */
    U8          Reserved1;                  /**< Reserved */
    U16         TriggerState;               /**< LTSSM state that triggers capture. Mapped to
                                                 enum SMAPI_LTSSM_TRIGGER_VALUE */
    U16         PostCaptureCount;           /**< Number of entries to capture after trigger
                                                 Min value = 0, Max value = 4096 */
    U16         Reserved2;                  /**< Reserved */
    U16         PostTrigWaitingTimeMs;      /**< Maximum capture time after trigger in ms. Value of 0
                                                 will stop capture right after trigger.
                                                 Min value = 0, Max value = 65535. This value will be used as
                                                 the polling period for checking trigger status if
                                                 1 < PostTrigWaitingTimeMs < 10. */
    U16         Reserved3;                  /**< Reserved   */
    U8          PersistOp;                  /**< If 1, Captured data will be written to SPI flash with coredump
                                                 trigger after capture is complete */
    U8          Reserved4[3];               /**< Reserved */
    U32         Reserved5[4];               /**< Reserved */
} SMAPI_SETUP_LTSSM_MONITOR_REQ, * PTR_SMAPI_SETUP_LTSSM_MONITOR_REQ;

/**
 * @brief - Arm LTSSM trigger monitoring at a port.
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_SETUP_LTSSM_MONITOR
 **/
typedef struct _SMAPI_SETUP_LTSSM_MONITOR_RESP
{
    U16           Status;               /**< SMAPI Returned Status */
    U16           Reserved;             /**< Reserved */
} SMAPI_SETUP_LTSSM_MONITOR_RESP, * PTR_SMAPI_SETUP_LTSSM_MONITOR_RESP;

/** SMAPI Anomaly data capture entry format */
typedef struct _SMAPI_ANOMALY_DATA_CAPTURE_ENTRY
{
    U32     TimeVal;                /**< Clock cycles the entry lasted for. */
    U32     DataLow;                /**< Data entry low bits. */
    U32     DataHigh;               /**< Data entry high bits */
} SMAPI_ANOMALY_DATA_CAPTURE_ENTRY, *PTR_SMAPI_ANOMALY_DATA_CAPTURE_ENTRY;


/**
 * @brief - Arm Credit trigger monitoring at a port.
 *
 * @note  - API Op-code corresponding to this request
 *          structure is SMAPI_CMD_CREDIT_CONDITION_MON
 **/
typedef struct _SMAPI_SETUP_CREDIT_MONITOR_REQ
{
    U8  PortNum;                    /**< Port to be monitored. Only one per station is allowed. */
    U8  TriggerType;                /**< Determines if trigger will be based on header, payload, or either.
                                         Mapped to SMAPI_CREDIT_TRIGGER_TYPE */
    U8  LowCreditThreshold;         /**< Low credit threshold. i.e., if the credit falls below this value,
                                         then the condition will trigger monitoring. */
    U8  PacketType;                 /**< TLP packet type to monitor:
                                         Mapped to SMAPI_CREDIT_PACKET_TYPE */
    U16 PostCaptureCount;           /**< Number of entries to capture after trigger
                                         Min value = 0, Max value = 4096 */
    U16 PostTrigWaitingTimeMs;      /**< Maximum capture time after trigger in ms. Value of 0
                                         will stop capture right after trigger.
                                         Min value = 0, Max value = 65535. This value will be used as
                                         the polling period for checking trigger status if
                                         1 < PostTrigWaitingTimeMs < 10. */
    U8  Decode;                     /**< If 0, capture data will be stored as raw data.
                                         If 1, capture data will be stored as decoded data. */
    U8  Reserved0;                  /**< Reserved */
    U16 Reserved1;                  /**< Reserved */

    U8  PersistOp;                  /**< If 1, Captured data will be written to SPI flash with coredump
                                         trigger after capture is complete */
    U8  Reserved2[3];               /**< Reserved */
    U32 Reserved3[5];               /**< Reserved */
} SMAPI_SETUP_CREDIT_MONITOR_REQ, *PTR_SMAPI_SETUP_CREDIT_MONITOR_REQ;


/**
 * @brief - Arm Credit trigger monitoring at a port.
 *
 * @note  - API Op-code corresponding to this response
 *          structure is SMAPI_CMD_CREDIT_CONDITION_MON
 **/
typedef struct _SMAPI_SETUP_CREDIT_MONITOR_RESP
{
    U16 Status;             /**< SMAPI Returned Status, 0x00 */
    U16 Reserved0;          /**< Reserved */
    U32 Reserved1;          /**< Reserved */
} SMAPI_SETUP_CREDIT_MONITOR_RESP, *PTR_SMAPI_SETUP_CREDIT_MONITOR_RESP;


/**
 * @brief - API 'Get Switch (Chip) Port Destination ID' Request
 *
 * @note  - API Op-code corresponding to this request structure is
 *          SMAPI_CMD_GET_DEST_ID
 **/
typedef struct _SMAPI_CMD_REQ_GET_DEST_ID
{
     U8        PortNum;            /**< Physical port number */
     U8        Reserved1;          /**< Reserved field */
     U16       Reserved2;          /**< Reserved field  */
} SMAPI_CMD_REQ_GET_DEST_ID,
 *PTR_SMAPI_CMD_REQ_GET_DEST_ID;

/**
 * @brief - API 'Get Switch (Chip) Port Destination ID' Response
 *
 * @note  - API Op-code corresponding to this response structure is
 *          SMAPI_CMD_GET_DEST_ID
 **/
typedef struct _SMAPI_CMD_RSP_GET_DEST_ID
{
     U16        Status;      /**< Returned Status of type SMAPI_STATUS_CODE */
     U16        DestID;
     U32        Reserved;
} SMAPI_CMD_RSP_GET_DEST_ID,
 *PTR_SMAPI_CMD_RSP_GET_DEST_ID;

/**
 * @brief - Maximum possible number of SMAPIs (1024) divided by 32
 *
 * @note  - API Op-code corresponding to this macro is SMAPI_CMD_GET_SUPPORTED_CMD.
 **/
#define SMAPI_MAX_CMD_MASK_CNT  32

/**
 * @brief - API 'Get Supported Cmd' Request
 *
 * @note  - API Op-code corresponding to this request structure is
 *          SMAPI_CMD_GET_SUPPORTED_CMD
 **/
typedef struct _SMAPI_CMD_REQ_GET_SUPPORTED_CMD
{
    U32     Reserved;
} SMAPI_CMD_REQ_GET_SUPPORTED_CMD,
 *PTR_SMAPI_CMD_REQ_GET_SUPPORTED_CMD;

/**
 * @brief - API 'Get Supported Cmd' Response
 *
 * @note  - API Op-code corresponding to this response structure is
 *          SMAPI_CMD_GET_SUPPORTED_CMD
 *          OpCode 0 is counted even though it's NOP. ValidMask[0] bit 0 is OpCode 0,
 *          ValidMask[0] bit 1 is OpCode 1, ValidMask[1] bit 0 is OpCode 32, ...
 **/
typedef struct _SMAPI_GET_SUPPORTED_CMD_RESP
{
    U16           Status;                               /**< Returned Status of type SMAPI_STATUS_CODE */
    U16           TotalCmdNum;                          /**< Maximum SMAPI Command supported in
                                                             this version of switch FW*/
    U32           Reserved;
    U32           ValidMask[SMAPI_MAX_CMD_MASK_CNT];    /**< Each bit on/off indicates whether the
                                                             command is supported in the switch or not*/
} SMAPI_GET_SUPPORTED_CMD_RESP,
 *PTR_SMAPI_GET_SUPPORTED_CMD_RESP;


/**
 * @brief - API 'Select Switch SbrMfg Configuration Page' Request
 *
 * @note  - API Op-code corresponding to this request structure is
 *          SMAPI_CMD_SELECT_SWITCH_SBRMFG_CONFIG
 **/
typedef struct _SMAPI_CMD_REQ_SELECT_SWITCH_SBRMFG_CONFIG
{
    U8        Option;          /**< 0 - set config, 1 - get current setting */
    U8        Arg0;            /**< Option is 0: set SelectSbrMfgConfigIdx to Arg0
                                    Option is 1: this field is ignored */
    U16       Reserved1;       /**< Reserved field */
    U32       Reserved2[3];    /**< Reserved field */
} SMAPI_CMD_REQ_SELECT_SWITCH_SBRMFG_CONFIG,
 *PTR_SMAPI_CMD_REQ_SELECT_SWITCH_SBRMFG_CONFIG;

/**
 * @brief - API 'Select Switch SbrMfg Configuration Page' Response
 *
 * @note  - API Op-code corresponding to this response structure is
 *          SMAPI_CMD_SELECT_SWITCH_SBRMFG_CONFIG
 **/
typedef struct _SMAPI_CMD_RSP_SELECT_SWITCH_SBRMFG_CONFIG
{
    U16       Status;           /**< Returned Status of type SMAPI_STATUS_CODE */
    U8        SelectionMethod;  /**< Corresponds to mfg page field, currently only
                                     SMAPI selectionMethod is supported */
    U8        Reserved0;
    union
    {
        struct
        {
            U8        SelectSbrMfgConfigIdx; /**< Returns current selected configuration */
            U8        NumOfSbrMfgSupported;  /**< Returns number of sbr&mfg sets available
                                                  in active Firmware region */
            U8        Reserved1[2];
            U32       Reserved2[2];
        } Smapi;
        U32     DWord[3];
    } u;
} SMAPI_CMD_RSP_SELECT_SWITCH_SBRMFG_CONFIG,
 *PTR_SMAPI_CMD_RSP_SELECT_SWITCH_SBRMFG_CONFIG;

/**
 * @brief - Defines needed for Debug Token
 *
 **/
#define SMAPI_DBG_TOKEN_CLAIM_KEY_INVALID       0xFFFFFFFF
#define SMAPI_MAX_DBG_TOKEN_CLAIMS              120
#define SMAPI_DEBUG_AUTH_ID_LEN                 64

/**
 * @brief - Debug Token Claim Keys
 *
 * @note  - Claim key definitions for Debug Token
 **/
typedef enum _SMAPI_DBG_TOKEN_CLAIM_KEYS
{
    SMAPI_DBG_TOKEN_CLAIM_KEY_CTI              = 7,      /**< Claim Key for Nonce                                    */
    SMAPI_DBG_TOKEN_CLAIM_KEY_DBG_AUTH_ID      = -67000, /**< Claim Key for Debug Authorization Id                   */
    SMAPI_DBG_TOKEN_CLAIM_KEY_PERSIST          = -67001, /**< Claim Key to request persistence of token              */
    SMAPI_DBG_TOKEN_CLAIM_KEY_EXP_LIMIT        = -67002, /**< Claim Key for time in minutes for which token is valid */
    SMAPI_DBG_TOKEN_CLAIM_KEY_SDB_ENABLE       = -68000, /**< Claim Key for Serial Debug port                        */
    SMAPI_DBG_TOKEN_CLAIM_KEY_NS_JTAG_ENABLE   = -68001, /**< Claim Key for Non-Secure JTAG Port                     */
    SMAPI_DBG_TOKEN_CLAIM_KEY_I2CS_ENABLE      = -68002, /**< Claim Key for I2C Port                                 */
    SMAPI_DBG_TOKEN_CLAIM_KEY_DIAG_RW_ENABLE   = -68003, /**< Claim Key for Diagnostic R/W Port                      */
    SMAPI_DBG_TOKEN_CLAIM_KEY_HW_ALADIN        = -68004, /**< Claim Key for Aladin + HW analysis                     */
    SMAPI_DBG_TOKEN_CLAIM_KEY_HW_PEA           = -68005, /**< Claim Key for PEA analyzer                             */
    SMAPI_DBG_TOKEN_CLAIM_KEY_FW_CLI           = -68100, /**< Claim Key for FW Uart CLI                              */
    // any generic additional claims keys across products should be defined here.

    // Switch specific claims key range as per Platform Security Arch spec
    SMAPI_DBG_TOKEN_CLAIM_KEY_FW_NON_SEC_REG_EN = -68200, /**< Claim key to enable read/write access to non secure registers */
    SMAPI_DBG_TOKEN_CLAIM_KEY_FW_MAX            = -68299
} SMAPI_DBG_TOKEN_CLAIM_KEYS;


/**
 * @brief - Debug Token Enable Request structure
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_ENABLE_DBG_TOKEN.
 **/
typedef struct _SMAPI_DBG_TOKEN_ENABLE_REQ
{
    U32    CwtByteStreamSize;      /**< Size of the Byte Stream */
    U8     Rsvd[3];
    U8     CwtByteStream[1];       /**< Byte Stream of CBOR Web Token containing the Debug claims of variable size */
} SMAPI_DBG_TOKEN_ENABLE_REQ, *PTR_SMAPI_DBG_TOKEN_ENABLE_REQ;

/**
 * @brief - Debug Token Enable Response structure
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_ENABLE_DBG_TOKEN.
 **/
typedef struct _SMAPI_DBG_TOKEN_ENABLE_RESP
{
    U16                         Status;      /**< Operation Status */
    U16                         Reserved;    /**< Reserved */
} SMAPI_DBG_TOKEN_ENABLE_RESP, *PTR_SMAPI_DBG_TOKEN_ENABLE_RESP;

/**
 * @brief - Debug Token Parameter get Request structure
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_DBG_TOKEN_PARAMS_GET.
 **/
typedef struct _SMAPI_DBG_TOKEN_PARAMS_GET_REQ
{
    U32   Rsvd;
} SMAPI_DBG_TOKEN_PARAMS_GET_REQ, *PTR_SMAPI_DBG_TOKEN_PARAMS_GET_REQ;

/**
 * @brief - Debug Token Parameter get Response structure
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_DBG_TOKEN_PARAMS_GET.
 **/
typedef struct _SMAPI_DBG_TOKEN_PARAMS_GET_RESP
{
    U16    Status;                                /**< Operation Status */
    U16    Rsvd;
    U32    CtiLsb;                                /**< Lower 32 bits of the CTI. CTI is a random nonce generated every time a _SMAPI_DBG_TOKEN_PARAMS_GET_REQ
                                                       is submitted to the device. */
    U32    CtiMsb;                                /**< Upper 32 bits of the CTI. CTI is a random nonce generated every time a _SMAPI_DBG_TOKEN_PARAMS_GET_REQ
                                                       is submitted to the device. */
    U8     DebugAuthId[SMAPI_DEBUG_AUTH_ID_LEN];  /**< Hash of Debug Authorization Id of the device */
} SMAPI_DBG_TOKEN_PARAMS_GET_RESP, *PTR_SMAPI_DBG_TOKEN_PARAMS_GET_RESP;

/**
 * @brief - Debug Token disable Request structure
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_DISABLE_DBG_TOKEN.
 **/
typedef struct _SMAPI_DBG_TOKEN_DISABLE_REQ
{
    U32   Rsvd;
} SMAPI_DBG_TOKEN_DISABLE_REQ, *PTR_SMAPI_DBG_TOKEN_DISABLE_REQ;

/**
 * @brief - Debug Token disable Response structure
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_DISABLE_DBG_TOKEN.
 **/
typedef struct _SMAPI_DBG_TOKEN_DISABLE_RESP
{
    U16     Status;        /**< Operation Status */
    U16     Reserved;      /**< Reserved */
} SMAPI_DBG_TOKEN_DISABLE_RESP, *PTR_SMAPI_DBG_TOKEN_DISABLE_RESP;

/**
 * @brief - Debug Token claim structure
 *
 * @note  - API Op-code using this structure is SMAPI_CMD_GET_DBG_TOKEN.
 **/
typedef struct _SMAPI_DBG_TOKEN_CLAIM
{
    S32    DebugClaimKey;           /**< Claim key of the Debug claim */
    U32    DebugClaimValue;         /**< Value of the Debug Claim  */
} SMAPI_DBG_TOKEN_CLAIM, *PTR_SMAPI_DBG_TOKEN_CLAIM;

/**
 * @brief - Debug Token Get Request structure
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_DBG_TOKEN.
 **/
typedef struct _SMAPI_DBG_TOKEN_GET_REQ
{
    U32   Rsvd;
} SMAPI_DBG_TOKEN_GET_REQ, *PTR_SMAPI_DBG_TOKEN_GET_REQ;

/**
 * @brief - Debug Token Get Response structure
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_DBG_TOKEN.
 *          It provides the status of debug claims which are enabled or disabled through
 *          SMAPI_CMD_ENABLE_DBG_TOKEN. This API does not return the SMAPI_DBG_TOKEN_CLAIM_KEY_CTI
 *          or SMAPI_DBG_TOKEN_CLAIM_KEY_DBG_AUTH_ID claims since they are already returned as part of
 *          SMAPI_DBG_TOKEN_PARAMS_GET and same are passed via SMAPI_CMD_ENABLE_DBG_TOKEN and validated
 *          before applying the token.
 **/
typedef struct _SMAPI_DBG_TOKEN_GET_RESP
{
    U16                      Status;        /**< Operation Status */
    U16                      NumClaims;     /**< Number of claims provided */
    SMAPI_DBG_TOKEN_CLAIM    Claims[1];     /**< Array of all claims, contains NumClaims entries */
} SMAPI_DBG_TOKEN_GET_RESP, *PTR_SMAPI_DBG_TOKEN_GET_RESP;


/**
 * @brief - API 'Get Switch Identifiers' Request
 *
 * @note  - API Op-code corresponding to this request structure is SMAPI_CMD_GET_SW_IDENTIFIERS
 **/
typedef struct _SMAPI_GET_SW_IDENTIFIERS_REQ
{
    U32             Rsvd;              /**< Reserved */
} SMAPI_GET_SW_IDENTIFIERS_REQ,
 *PTR_SMAPI_GET_SW_IDENTIFIERS_REQ;


/**
 * @brief - bitfield definitions for ValidIds in SMAPI_GET_SW_IDENTIFIERS_RESP
 *
 * @note  - API Op-code corresponding to the below definitions is SMAPI_CMD_GET_SW_IDENTIFIERS
 **/
#define SMAPI_GET_SW_IDS_VALID_VENDOR_ID                (1 << 0)
#define SMAPI_GET_SW_IDS_VALID_DEVICE_ID                (1 << 1)
#define SMAPI_GET_SW_IDS_VALID_SUBSYS_VEN_ID            (1 << 2)
#define SMAPI_GET_SW_IDS_VALID_SUBSYS_DEV_ID            (1 << 3)
#define SMAPI_GET_SW_IDS_VALID_SW_INSTANCE_ID           (1 << 4)
#define SMAPI_GET_SW_IDS_VALID_OEM_FAMILY_ID            (1 << 5)

/**
 * @brief - API 'Get Switch Identifiers' Response
 *
 * @note  - API Op-code corresponding to this response structure is SMAPI_CMD_GET_SW_IDENTIFIERS
 **/
typedef struct _SMAPI_GET_SW_IDENTIFIERS_RESP
{
    U16 Status;                         /**< Operation Status */
    U16 Rsvd0;                          /**< Reserved */
    U32 ValidIds;                       /**< ID validity bitmap */
    U32 Rsvd1[2];                       /**< Reserved */
    union
    {
        struct
        {
            U16     VendorID;           /**< PCI Vendor ID */
            U16     DeviceID;           /**< PCI Device ID */
            U16     SubsysVenID;        /**< PCI Subsystem Vendor ID */
            U16     SubsysDevID;        /**< PCI Subsystem Device ID */
            U16     InstanceID;         /**< Switch Instance ID, relevant in a multi-switch use case */
            U16     OemFamilyID;        /**< OEM Family ID */
            U32     Rsvd2[25];          /**< Reserved */
        } SwIds;
        U32     DWord[28];
    } u;
} SMAPI_GET_SW_IDENTIFIERS_RESP,
 *PTR_SMAPI_GET_SW_IDENTIFIERS_RESP;

/**
 * @brief - Debug Port and Capabilities
 *
 * @note    Enum to list the Debug Ports and Capabilities
 **/
typedef enum _SMAPI_DBG_PORTS_AND_CAPS
{
    SMAPI_DBG_PORTS_HW                  = 0, /**< HW Debug ports @see SMAPI_HW_DEBUG_PORT_INFO                */
    SMAPI_DBG_CAP_FW_CLI_ACCESS_MODE    = 1, /**< CLI Access mode @see SMAPI_FW_CLI_ACCESS_MODES              */
    SMAPI_DBG_CAP_SMAPI_PERF_IMPACT     = 2, /**< SMAPI group of commands in the Performance Impact category  */
    SMAPI_DBG_CAP_SMAPI_SYS_SERVICE     = 3, /**< SMAPI group of commands in the System Service Interruption category */
    SMAPI_DBG_CAP_SMAPI_SWITCH_MGMT     = 4, /**< SMAPI group of commands in the Switch Management category   */
    SMAPI_DBG_CAP_SMAPI_PLAT_DIAG       = 5, /**< SMAPI group of commands in the Platform Diagnostic category */
    SMAPI_DBG_CAP_SMAPI_DBG_TELEMETRY   = 6, /**< SMAPI group of commands in the Debug Telemetry category     */
    SMAPI_DBG_PORT_AND_CAPS_MAX         = 7
} SMAPI_DBG_PORTS_AND_CAPS;


/**
 * @brief - HW Debug ports status
 *
 * @note    Each bit represents the status of each debug port - 1 = enabled, 0 = disabled
 **/
typedef union _SMAPI_HW_DEBUG_PORT_INFO
{
    struct
    {
        U32    MdioEnabled                  : 1;  /**< Bit0  : MDIO port enable                                       */
        U32    SrkJtagEnabled               : 1;  /**< Bit1  : SRK JTAG Port enable                                   */
        U32    MfgJtagEnabled               : 1;  /**< Bit2  : Manufacturing JTAG port enable                         */
        U32    SdbEnabled                   : 1;  /**< Bit3  : Serial Debug port enable                               */
        U32    I2cSlaveEnabled              : 1;  /**< Bit4  : I2C Slave port enable                                  */
        U32    PcieDiagEnabled              : 1;  /**< Bit5  : PCIe Diagnostic port enable                            */
        U32    McpuDebugEnable              : 1;  /**< Bit6  : MCPU Debug enable                                      */
        U32    McpuNidEnable                : 1;  /**< Bit7  : MCPU Non Invasive Debug enable                         */
        U32    McpuSpidEnable               : 1;  /**< Bit8  : MCPU Secure priviledged Invasive Debug enable          */
        U32    McpuSpnidEnable              : 1;  /**< Bit9  : MCPU Secure priviledged Non invasive debug enable      */
        U32    CoreSightDebugEnable         : 1;  /**< Bit10 : CoreSight Debug enable                                 */
        U32    CoreSightNidEnable           : 1;  /**< Bit11 : CoreSight Non Invasive Debug enable                    */
        U32    CoreSightSpidEnable          : 1;  /**< Bit12 : CoreSight Secure priviledged Invasive Debug enable     */
        U32    CoreSightSpnidEnable         : 1;  /**< Bit13 : CoreSight Secure priviledged Non invasive Debug enable */
        U32    CoreSightDeviceEnable        : 1;  /**< Bit14 : CoreSight device enable                                */
        U32    DiagHwGlblTbufRdEnable       : 1;  /**< Bit15 : Diag HW Global Test Mux enable                         */
        U32    DiagHwTmuxEnable             : 1;  /**< Bit16 : Diag HW Trace buffer enable                            */
        U32    DiagHwGlblM0Enable           : 1;  /**< Bit17 : Diag HW M0 enable                                      */
        U32    reserved                     : 12; /**< Reserved for future use                                        */
    } flags;
    U32    w;
}SMAPI_HW_DEBUG_PORT_INFO;

/**
 * @brief - Access Modes of CLI
 *
 * @note    Enum to list the Access Modes of CLI, @see SMAPI_DBG_CAP_FW_CLI_ACCESS_MODE
 **/
typedef enum _SMAPI_FW_CLI_ACCESS_MODES
{
    FW_CLI_MODE_DEFAULT             = 0,     /**< Cli Mode - Default       */
    FW_CLI_MODE_RESTRICTED          = 1,     /**< Cli Mode - Restricted    */
    FW_CLI_MODE_FULL_ACCESS         = 2,     /**< Cli Mode - Full Access   */
    FW_CLI_MODE_OUTPUT_ONLY         = 3      /**< Cli Mode - Output - Only */
} SMAPI_FW_CLI_ACCESS_MODES;

/**
 * @brief - Debug Ports and Capabilities Get Request structure
 *
 * @note    API Opcode corresponding to this request structure is SMAPI_CMD_GET_DBG_PORTS_AND_CAPS_STATUS.
 **/
typedef struct _SMAPI_DBG_PORTS_AND_CAPS_GET_STATUS_REQ
{
    U32   Reserved;
} SMAPI_DBG_PORTS_AND_CAPS_GET_STATUS_REQ, *PTR_SMAPI_DBG_PORTS_AND_CAPS_GET_STATUS_REQ;

/**
 * @brief - Debug Ports and Capabilities Get Response structure
 *
 **/
typedef struct _SMAPI_DBG_PORTS_AND_CAPS_GET_STATUS_RESP
{
    U16     Status;                                  /**< Operation Status */
    U16     Reserved1;                               /**< Reserved         */
    U32     Reserved2;                               /**< Reserved         */
    U32     CurrStatus[SMAPI_DBG_PORT_AND_CAPS_MAX]; /**< Array of Current status of all debug ports
                                                          and capabilities */
} SMAPI_DBG_PORTS_AND_CAPS_GET_STATUS_RESP, *PTR_SMAPI_DBG_PORTS_AND_CAPS_GET_STATUS_RESP;

#endif /* #ifndef SMAPI_DEFS_H */

/** @} */
