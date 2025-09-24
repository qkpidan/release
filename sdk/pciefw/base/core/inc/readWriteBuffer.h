/***************************************************************************
 *                                                                         *
 *  (c) 2009-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name: readWriteBuffer.h
 *          Title: API(s) to Process Read and Write Buffer Requests
 *     Programmer: Tim Johnson
 *  Creation Date: Feb 19, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ----  -------------------------------------------------------
 *  09/11/24  SYI   DCSG01794387: Add scsi read write 0xF1 buffer ID support to tunnel SMAPI
 *  --------  ----  -------------------------------------------------------
 *  09/03/24  VPK   DCSG01744004: Added declaration for readWriteBufferIdAccessDisabled
 *  05/23/24  MG    DCSG01721305: Update a duplicate interface for identifying special ID
 *                                to be specific for fw update/upgrade IDs
 *  04/08/24  KB    DCSG01652496: Add status for flash table validation failure
 *  10/23/23  VPK   DCSG01549181: Added Buffer ID RW_BUFFER_ID_LOGICAL_TRACE_DECODE.
 *  01/09/23  ASV   DCSG01533948: CSET DCSG01524093: Added new interface to
 *                                identify special buffer ID.
 *  02/08/23  JA    DCSG01419552: CSET DCSG01407685: Change RW_BUFFER_STS_SBR_BOOTADDR_ALIGN_FAILED
 *                                to RW_BUFFER_STS_SBR_VALIDATION_FAILED
 *  06/02/22  AH    DCSG01147886: Add certificate provisioning operation support.
 *  05/09/22  AD    DCSG01020828: Query secure boot info through inband
 *  04/12/22  KB    DCSG01179979: Update arguments in FW image validation
 *                                function
 *  03/30/22  LT    DCSG01020820: Add new status RW_BUFFER_STS_FW_SEC_VER_AUTH_FAILED
 *                                to RW_BUFFER_STATUS
 *  02/26/22  GH    DCSG01150776: (CSET) Removed RW_BUFFER_FLAGS_UPDATE_COUNT
 *  09/20/21  JA    DCSG00947751: Add ANY_REGION as RW buffer mapping for config
 *                                page regions required by bufferID E6.
 *  09/07/21  SS    DCSG00999439: CSET of DCSG00970734: Rate limit SPI
 *                                Flash writes for firmware updates.
 *  08/19/21  CA    DCSG01018162: Added SBR boot addr fail status code.
 *  05/17/21  ASV   DCSG00954233: CSET of DCSG00383114: Removed unnecessary field
 *                                from reset expander context info.
 *  02/17/21  KB    DCSG00903495: Add new status for failed FW authentication
 *  07/16/20  VP    DCSG00283545: Add new status to default to core SDK behavior
 *  05/13/20  VP    DCSG00216922: Add new buffer status for WP failures
 *  04/25/20  JA    DCSG00118336: Defined a bufferId to access UDR and a new RW
                                  buffer status to indicate bad USD image header
 *  01/05/20  KF    PEXSW-1453: Add defines for Unit Data region
 *  12/11/17  BP    SCGCQ01468044: Removed mfg image direct download support.
 *  09/13/17  BP    SCGCQ01449235: Added RW_BUFFER_ID_PREFERRED_DEFAULT.
 *  06/23/16  JM    SCGCQ01040942: Support to remove extra trace messages
 *                  during firmware update.
 *  05/31/16  BP    SCGCQ01084761: Added @note to rwBufferIsImageValid().
 *  04/19/16  BP    SCGCQ01051249: Cleaned up Doxygen tags.
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT elements to SCSI.
 *  02/04/16  KAM   SCGCQ01024853: Support the new flash layout and firmware
 *                  payload model.
 *  02/24/15  KAM   Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 * This header file and the corresponding source file provide a common
 * interface for all read and write buffer operations.
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _READWRITEBUFFER_H
#define _READWRITEBUFFER_H


/** @addtogroup readWriteBuffer Generic Buffer Read Write Buffer Interface
 *  @{ */


/**
 * Flag definitions for buffer initialization options. These can be created
 * as needed.
 */
#define    RW_BUFFER_FLAGS_NONE             0x00
    /*
     * Erase buffer prior to performing the write operation.
     */
#define    RW_BUFFER_FLAGS_ERASE            0x01
    /*
     * Handle cleanup in case of memory allocation failure.
     */
#define    RW_BUFFER_FLAGS_MALLOC_FAILED    0x02
    /*
     * Display trace message for start of firmware update
     */
#define    RW_BUFFER_FLAGS_DISPLAY_TRACE    0x04

/*
 * Generic Buffer ID Definitions.
 */
typedef enum _RW_BUFFER_ID
{
    /*
     * OEM Configurable Buffer ID(s) (0x00 - 0x7F)
     * This range of buffer ID(s) is dedicated for OEM use.
     */
    RW_BUFFER_ID_OEM_FIRMWARE_UPDATE     = (0x00), /* For updating the firmware. */
    RW_BUFFER_ID_OEM_LAST                = (0x7F), /* Placeholder for last OEM ID */
    /*
     * HAL Direct Flash Access Buffer ID(s) (0x80 - 0xBF)
     * These are defined as "RW_BUFFER_DIRECT_REGION_ID_0 + Flash Region ID"
     * so any flash region can be accessed directly by support tools.
     */
    RW_BUFFER_ID_DIRECT_REGION_0         = (0x80),
    RW_BUFFER_ID_DIRECT_REGION_1         = (0x81),
    RW_BUFFER_ID_DIRECT_REGION_2         = (0x82),
    RW_BUFFER_ID_DIRECT_REGION_3         = (0x83),
    RW_BUFFER_ID_DIRECT_REGION_4         = (0x84),
    RW_BUFFER_ID_DIRECT_REGION_5         = (0x85),
    RW_BUFFER_ID_DIRECT_REGION_6         = (0x86),
    RW_BUFFER_ID_DIRECT_REGION_7         = (0x87),
    RW_BUFFER_ID_DIRECT_REGION_8         = (0x88),
    RW_BUFFER_ID_DIRECT_REGION_9         = (0x89),
    RW_BUFFER_ID_DIRECT_REGION_A         = (0x8A),
    RW_BUFFER_ID_DIRECT_REGION_B         = (0x8B),
    RW_BUFFER_ID_DIRECT_REGION_C         = (0x8C),
    RW_BUFFER_ID_DIRECT_REGION_D         = (0x8D),
    RW_BUFFER_ID_DIRECT_REGION_E         = (0x8E),
    RW_BUFFER_ID_DIRECT_REGION_F         = (0x8F),
    RW_BUFFER_ID_DIRECT_REGION_LAST      = (0xBF), /* Placeholder for last Direct Region ID */
    /*
     * HAL Memory and Register Access Buffer ID(s) (0xC0 - 0xDF)
     * These ID(s) are allocated for use by support tools for accessing arbitrary
     * memory and register locations, not necessarily areas in Flash.
     *
     * NOTE: Use these Buffer ID(s) with extreme caution!
     */
    RW_BUFFER_ID_SPECIAL_8_BIT_ACCESS    = (0xC0),
    RW_BUFFER_ID_SPECIAL_16_BIT_ACCESS   = (0xC1),
    RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS   = (0xC2),
    RW_BUFFER_ID_SPECIAL_FLASH_ACCESS    = (0xC3), /* Not currently implemented */
    RW_BUFFER_ID_SPECIAL_INBAND_UART     = (0xC4), /* Buffer ID for in-band CLI support */
    RW_BUFFER_ID_SPECIAL_NETWORK_INFO    = (0xC5), /* Buffer ID for reporting
                                                    * networking state in-band */
    RW_BUFFER_ID_SPECIAL_LAST            = (0xDF), /* Placeholder for last Memory and Register
                                                    * access Buffer ID */
    /*
     * HAL Logical Access Buffer ID(s) (0xE0 - 0xFE)
     * These ID(s) are allocated to access "logical" buffer entities for support
     * tools independent of how OEM areas are defined.
     */
    RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE = (0xE1), /* Currently running firmware region */
    RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP = (0xE2), /* Inactive (backup) firmware region */
    RW_BUFFER_ID_LOGICAL_LOG             = (0xE5),
    RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE     = (0xE6),
    RW_BUFFER_ID_LOGICAL_TRACE           = (0xE7),
    RW_BUFFER_ID_PLATFORM_OPERATIONS     = (0xE9), /* Used in SCSI reset operations */
    RW_BUFFER_ID_LOGICAL_LOG_DECODE      = (0xEA),

    /* This buffer ID is used for downloading firmware part of the concatenated image.
     * It is used for LSI internal operation only and should not be used via any
     * external interface.
     */
    RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE = (0xEB),

    RW_BUFFER_ID_LOGICAL_UNIT_DATA        = (0xEF), /* Unit specific Data region, cfg pages */

    RW_BUFFER_ID_LOGICAL_TRACE_DECODE     = (0xF0), /* Buffer ID for decoded trace */
    RW_BUFFER_ID_SM_API                   = (0xF1), /* Buffer ID for SM API (internal use only) */

    /*
     */
    RW_BUFFER_ID_NONE                    = (0xFF), /* No preferred buffer ID specified */
    RW_BUFFER_ID_INVALID                 = (0x100)

} RW_BUFFER_ID;


/**
 * Status definitions for read write buffer operations.
 */
typedef enum _RW_BUFFER_STATUS
{
    RW_BUFFER_STS_SUCCESS                   = (0x00),

    RW_BUFFER_STS_WRITE_FAILURE             = (0x01),
    RW_BUFFER_STS_READ_FAILURE              = (0x02),

    RW_BUFFER_STS_WRITE_INIT_FAILURE        = (0x03),
    RW_BUFFER_STS_READ_INIT_FAILURE         = (0x04),

    RW_BUFFER_STS_INVALID_ID                = (0x05),
    RW_BUFFER_STS_UNSUPPORTED_ID            = (0x06),

    RW_BUFFER_STS_WRITE_SIZE_ERROR          = (0x07),
    RW_BUFFER_STS_READ_SIZE_ERROR           = (0x08),

    RW_BUFFER_STS_MALLOC_FAILURE            = (0x09),

    RW_BUFFER_STS_END_OF_IMAGES             = (0x0A),

    /* Arbitration lost to another download */
    RW_BUFFER_STS_ARB_LOST                  = (0x0B),

    /* Buffer memory address invalid */
    RW_BUFFER_STS_INVALID_ADDR              = (0x0C),

    /* USD image header is Invalid */
    RW_BUFFER_STS_INVALID_USD_IMAGE_HEADER  = (0x0D),

    /* Failure due to write protected flash operation */
    RW_BUFFER_STS_WP_FAILURE                = (0x0E),

    /* FW Image authentication failed */
    RW_BUFFER_STS_FW_IMG_AUTH_FAILED        = (0x0F),

    /* FW Image authentication can't be done due to internal errors */
    RW_BUFFER_STS_CANT_VERIFY_FW_IMG        = (0x10),

    /* Apply the default behavior in base SDK */
    RW_BUFFER_STS_USE_DEFAULT               = (0x11),

    /* SBR Image validation failed */
    RW_BUFFER_STS_SBR_VALIDATION_FAILED     = (0x12),

    /* FW updates without reboot exceeding max allowed # */
    RW_BUFFER_STS_FLASHUPDATE_FAILED        = (0x13),

    /* FW Security version number authentication failed # */
    RW_BUFFER_STS_FW_SEC_VER_AUTH_FAILED    = (0x14),

    /* Flash table validation failed */
    RW_BUFFER_STS_FT_VALIDATION_FAILED      = (0x15)
} RW_BUFFER_STATUS;


/**
 * Indicates whether this is a read or write buffer operation.
 */
typedef enum _RW_BUFFER_OPERATION
{
    RW_BUFFER_OP_READ  = (0x00),
    RW_BUFFER_OP_WRITE = (0x01),

} RW_BUFFER_OPERATION;


/**
 * Concatenated image download progress state machine states.
 */
typedef enum _RW_BUFFER_CONCAT_STATE
{
    /* Blank initial state */
    RW_BUFFER_CONCAT_STATE_RESET,

    /*  Download started. Currently in a state where complete header has not yet
     *  been received. This happens for first chunk of data. We also transition
     *  to this stage when one image download is complete and header for next image
     *  starts.
     */
    RW_BUFFER_CONCAT_STATE_PARTIAL_HDR_RCVD,

    /*  Complete header received for first/subsequent image which can now be processed.
     *  We process received header in this state and find out child buffer ID for this
     *  image.
     */
    RW_BUFFER_CONCAT_STATE_COMPLETE_HDR_RCVD,

    /*  Performs write buffer validate and write buffer start operations for
     *  current child buffer ID.
     */
    RW_BUFFER_CONCAT_STATE_CHILD_VALIDATE_WRT_START,

    /*  In this state header gets written to flash if necessory.
     *  e.g. Written to flash in case of firmware image. Not written for MFG image.
     */
    RW_BUFFER_CONCAT_STATE_CHILD_WRITE_HEADER,

    /*  We stay in this state when actual child image is getting downloaded.
     */
    RW_BUFFER_CONCAT_STATE_CHILD_WRITE_IN_PROGRESS,

    /*  Performs write end operation for child buffer ID.
     *  From here we transition to RW_BUFFER_CONCAT_STATE_RESET in case this was the
     *  last image or transition to RW_BUFFER_CONCAT_STATE_PARTIAL_HDR_RCVD in case
     *  another image is expected.
     */
    RW_BUFFER_CONCAT_STATE_CHILD_WRITE_END

} RW_BUFFER_CONCAT_STATE;


/**
 *  Bookkeeping data structure to keep track of concatenated image download progress.
 *
 *  The download happens over multiple interfaces such as inband/CLI fdl serial/ethernet/tftp
 *  and these interfaces break the download process into multiple steps in different ways.
 *  e.g. CLI fdl splits download in chunks of 128 data bytes and the end of data is
 *  not known. Or download inband where download is split over multiple CDBs and there is no
 *  way to connect one partial download CDB from another. This structure keeps track of
 *  overall progress using download 'states' and a few bookkeeping variables.
 */
typedef struct _RW_BUFFER_CONCAT_DOWNLOAD_DATA
{
    /** Current concatenated image download state */
    RW_BUFFER_CONCAT_STATE StateMachineState;

    /** Current concatenated image download child buffer ID */
    RW_BUFFER_ID           ChildBufferId;

    /** Current child download progress indicators */
    U32                    ChildImageSize;
    U32                    ChildDownloadedSize;
    U32                    ChildDownloadOffset;

    /** We may not receive complete header in one shot. In case the header falls
     *  on the download boundary, it will get split over multiple transactions.
     *  ReceivedHeaderLength tracks length of currently downloaded header
     */
    U32                    ReceivedHeaderLength;

    /** When header is being downloaded, it gets copied here. We process this header
     *  when complete header length has been received. We write this header to flash
     *  in case of firmware header or skip writing to flash for non firmware images
     *  depending on requirement.
     */
    CHAINED_HEADER         ReceivedHeaderData;

    /* Firmware header data for firmware image. For composite image, firmware
     * download state machine will save firmware header to the OCM first, firmware
     * header will only be programmed to the SPI Flash after firmware image
     * plus firmware header authentication/checksum is done successfully
     */
    FW_HEADER              FirmwareHeaderData;

    /** Indicates whether complete concatenated image download has completed */
    BOOL                   LastDownloadCompletedFlag;

} RW_BUFFER_CONCAT_DOWNLOAD_DATA, *PTR_RW_BUFFER_CONCAT_DOWNLOAD_DATA;


/*
 * Definition for an invalid buffer size.
 */
#define RW_BUFFER_INVALID_SIZE (0xFFFFFFFFUL)

/**
 *  RW buffer mapping for config page regions
 *  as required for buffer id 0xE6.
 */
#define RW_BUF_CFG_PAGE_ANY_REGION           0
#define RW_BUF_CFG_PAGE_PERSISTENT_REGION    1
#define RW_BUF_CFG_PAGE_MFG_REGION           2
#define RW_BUF_CFG_PAGE_UNIT_DATA_REGION     3
#define RW_BUF_CFG_PAGE_ANY_DEFAULT_REGION   4


/**
 *  platform specific operation codes for use with
 *  buffer id RW_BUFFER_ID_PLATFORM_OPERATIONS.
 */
#define RW_BUF_CMD_PLATFORM_OPERATION_RESET_EXPANDER              0x00
#define RW_BUF_CMD_PLATFORM_OPERATION_FW_REVISION                 0x01
#define RW_BUF_CMD_PLATFORM_OPERATION_SECURITY_INFO               0x02


/**
 *  Certificate Provisioning operation codes for use with
 *  buffer id RW_BUFFER_ID_PLATFORM_OPERATIONS.
 */
#define RW_BUF_CMD_PLATFORM_OPERATION_GET_SEC_INFO                0x10
#define RW_BUF_CMD_PLATFORM_OPERATION_EXPORT_CSR                  0x11
#define RW_BUF_CMD_PLATFORM_OPERATION_IMPORT_CERT                 0x12
#define RW_BUF_CMD_PLATFORM_OPERATION_READ_CERT                   0x13
#define RW_BUF_CMD_PLATFORM_OPERATION_SLOT_MGMT                   0x14

#define RW_BUF_CMD_PLATFORM_SDK_MAX_OPCODE                        0x800000
#define RW_BUF_CMD_PLATFORM_OEM_MAX_OPCODE                        0xFFFFFF
/** Payload format for command reset expander */
typedef __packed struct _RW_BUFFER_COMMAND_PAYLOAD_RESET
{
    OEM_PLATFORM_RESET_TYPE ResetType:8; /* Type OEM_PLATFORM_RESET_TYPE */
    U8 DelayMsecMsb;
    U8 DelayMsecLsb;
}RW_BUFFER_COMMAND_PAYLOAD_RESET, *PTR_RW_BUFFER_COMMAND_PAYLOAD_RESET;

/** Read data format for command Get Firmware revision */
typedef struct _RW_BUFFER_COMMAND_FW_REVISION
{
    FW_VERSION FwRevision;
    U16 FwFamily;
    U16 OEMFamily;
}RW_BUFFER_COMMAND_FW_REVISION, *PTR_RW_BUFFER_COMMAND_FW_REVISION;

/** Active firmware ID values for RW_BUFFER_ID_PLATFORM_OPERATIONS buffer ID
 *  operation RW_BUF_CMD_PLATFORM_OPERATION_FW_REVISION.
 */
#define RW_BUFFER_COMMAND_ACT_FW_IS_BOOT_REG 0x00
#define RW_BUFFER_COMMAND_ACT_FW_IS_COPY1_REG 0x01
#define RW_BUFFER_COMMAND_ACT_FW_IS_COPY2_REG 0x02
#define RW_BUFFER_COMMAND_ACT_FW_IS_RAM_DBG 0xFF

/** Context info for Reset Expander command */
typedef struct _RW_BUFFER_COMMAND_RESET_EXPANDER_CNTXT
{
    U32  TimerTicks;
    OEM_PLATFORM_RESET_TYPE ResetType;
    BOOL IsResetCommandRecvd;
}RW_BUFFER_COMMAND_RESET_EXPANDER_CNTXT, *PTR_RW_BUFFER_COMMAND_RESET_EXPANDER_CNTXT;

/**
 *  Defines for Read and Write Buffer requests using
 *  RW_BUFFER_ID_SPECIAL_INBAND_CLI.
 */

/** Defines for minimum and maximum parameter list length */

/**
 *  Max length includes the maximum command length + the
 *  write header.  Min length includes the size of the
 *  header.
 */
#define RW_BUFFER_INBAND_MIN_WRITE_LEN 0x04
#define RW_BUFFER_INBAND_MAX_WRITE_LEN 0x55

/**
 *  We want to be able to return the read data header to the
 *  user in all cases.  This is the length of that header.
 */
#define RW_BUFFER_INBAND_MIN_READ_LEN  0x06

/**
 *  Defines for request types inside the write buffer data
 *  header.
 */
#define RW_BUFFER_INBAND_CLI_RQST_TYPE 0x0

/**
 *  Defines for response types inside the read buffer data
 *  header.
 */
#define RW_BUFFER_INBAND_CLI_RESP_TYPE 0x0

/**
 *  Structures for Data received/transmitted for inband-cli
 *  read and write buffer requests.
 */

/** Structure for write data header received from host. */
typedef struct _RW_BUFFER_INBAND_WRITE_DATA_HEADER
{
    /**
     *  Determines what method we should use when forwarding command
     *  data. When request type is set to 0x0 the data will be sent
     *  to the in-band cli session thread for command processing.
     *  Other values are reserved for future use.
     */
    U8   RequestType :3;

    /** Reserved */
    U8   Reserved0   :5;

    U8   Reserved1;

    /**
     *  ID registered on expander when CLI command is accepted.
     *  Allows host and expander to keep track of what
     *  command/response sequence this is for.
     */
    U16  SequenceID;
} RW_BUFFER_INBAND_WRITE_DATA_HEADER, *PTR_RW_BUFFER_INBAND_WRITE_DATA_HEADER;

/** Structure for read data header sent to host. */
typedef struct _RW_BUFFER_INBAND_READ_DATA_HEADER
{
    /**
     *  Determines what method we used when collecting read data.
     *  When response type is set to 0x0 the data will be response
     *  data from the in-band cli session.
     */
    U8   ResponseType :3;

    /**
     *  Set when this buffer request transmits the last cli
     *  response buffer data back to the host.
     */
    U8   DataTransComplete :1;

    /**
     *  Set when a command was terminated due to a timeout
     *  while the internal response buffer was full
     */
    U8   DataTransTimeout  :1;

    /** Reserved */
    U8   Reserved0   :3;

    U8   Reserved1;

    /**
     *  ID registered on expander when CLI command is accepted.
     *  Allows host and expander to keep track of what
     *  command/response sequence this is for.
     */
    U16  SequenceID;

    /**
     * Size of Command response data in bytes following this field
     * in the data sent back to the host.
     */
    U16  DataSize;
} RW_BUFFER_INBAND_READ_DATA_HEADER, *PTR_RW_BUFFER_INBAND_READ_DATA_HEADER;

/** Network link states */
typedef enum _RW_BUFFER_NETWORK_STATE
{
    RW_BUFFER_NETWORK_STATE_DOWN            = 0x0,  /**< Link is down           */
    RW_BUFFER_NETWORK_STATE_UP              = 0x1,  /**< Link is up             */
    RW_BUFFER_NETWORK_STATE_AUTONEGOTIATING = 0x2   /**< Link is autonegotiating*/
} RW_BUFFER_NETWORK_STATE, *PTR_RW_BUFFER_NETWORK_STATE;

/** Network duplex mode */
typedef enum _RW_BUFFER_NETWORK_DUPLEX
{
    RW_BUFFER_NETWORK_DUPLEX_FULL   = 0x0,  /**< Link is full duplex    */
    RW_BUFFER_NETWORK_DUPLEX_HALF   = 0x1   /**< Link is half duplex    */
} RW_BUFFER_NETWORK_DUPLEX, *PTR_RW_BUFFER_NETWORK_DUPLEX;

/** Network link speeds */
typedef enum _RW_BUFFER_NETWORK_SPEED
{
    RW_BUFFER_NETWORK_SPEED_1000MBPS    = 0x0,  /**< Link is 1000Mbps   */
    RW_BUFFER_NETWORK_SPEED_100MBPS     = 0x1,  /**< Link is 100Mbps    */
    RW_BUFFER_NETWORK_SPEED_10MBPS      = 0x2   /**< Link is 10Mbps     */
} RW_BUFFER_NETWORK_SPEED, *PTR_RW_BUFFER_NETWORK_SPEED;

/* Number of bytes being reserved for IPv6 information */
#define RW_BUFFER_NETWORK_IPV6_RESERVE  (0x24)

/** Structure for read network info response */
#pragma pack(1)
typedef struct _RW_BUFFER_NETWORK_INFO
{
    /** Mac address */
    U8  MacAddress[6];

    /** Whether DHCP is currently enabled */
    U8  DhcpEnabled     :1;
    /** Whether AutoIp is currently enabled */
    U8  AutoIpEnabled   :1;
    U8  Reserved0       :6;

    /** Whether the link is up, down, or negotiating */
    U8  LinkState       :2;
    /** The ethernet link speed */
    U8  Speed           :2;
    /** Whether the link is full or half duplex */
    U8  Duplex          :1;
    U8  Reserved1       :3;

    /** Ip address */
    U32  Ipv4Address;
    /** Subnet mask */
    U32  Ipv4SubNetMask;
    /** Default gateway */
    U32  Ipv4GatewayAddress;

    /** Reserved for IPv6 information */
    U8  Reserved2[RW_BUFFER_NETWORK_IPV6_RESERVE];
} RW_BUFFER_NETWORK_INFO, *PTR_RW_BUFFER_NETWORK_INFO;
#pragma pack()

/* A utility macro that copies minimum of buffer size and data size.
 * It also advances the buffer pointer and decrements buffer size by
 * as many bytes as the actual data copied.
 */
#define RW_BUFFER_ADV_COPY_MACRO(BuffPtr, BuffSize, DataPtr, DataSize ) \
       {                                                                \
            U32 bytesToCopy;                                            \
            bytesToCopy = MIN(BuffSize, DataSize);                      \
            memcpy(BuffPtr, DataPtr, bytesToCopy);                      \
            BuffSize = BuffSize - bytesToCopy;                          \
            BuffPtr = BuffPtr + bytesToCopy;                            \
        }



/**
 * @Name:   rwBufferIsConcatDownloadComplete()
 *
 * @Description: This function returns whether download of last concatenated image
 *               has completed.
 *
 * @param BufferId There are different methods to check completion. These depend on
 *                 BufferId being used for the download.
 *
 * @param ValidImageSize Size of image downloaded. Used to ensure that the subimage
 *                       parsing code walks only the flash portion that has been
 *                       written and does not wander off into empty flash portions.
 *
 * @retval TRUE  Download completed.
 *
 * @retval FALSE Download not completed.
 *
 * @note The BufferId MUST be a firmware type buffer Id. This function is not intended
 *       to be used for any other buffer Ids.
 *
 *****************************************************************************/
BOOL rwBufferIsConcatDownloadComplete( RW_BUFFER_ID BufferId, U32 ValidImageSize );


/**
 * @Name:   rwBufferInit()
 *
 * @Description: This function is called during the initialization process to
 *             assign OEM buffer handling callbacks and to provide status of
 *             the currently executing firmware image.
 *
 *****************************************************************************/
void rwBufferInit( void );

/**
 * @Name:   rwBufferWriteValidate()
 *
 * @Description: This function handles any parameter validation required before
 *             a write buffer operation. For some buffer ID(s) the offset and
 *             size fields need to be altered.
 *
 * @param BufferId - Buffer ID about to be written.
 * @param Offset - Pointer to the starting buffer offset.
 * @param Size - Pointer to the size of the buffer operation.
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferWriteValidate( RW_BUFFER_ID BufferId,
                                        U32 Offset,
                                        U32 Size );

/**
 * @Name:   rwBufferReadValidate()
 *
 * @Description: This function handles any parameter validation required before
 *             a read buffer operation. For some buffer ID(s) the offset and
 *             size fields need to be altered.
 *
 * @param BufferId - Buffer ID about to be read.
 * @param Offset - Pointer to the starting buffer offset.
 * @param Size - Pointer to the size of the buffer operation.
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferReadValidate( RW_BUFFER_ID BufferId,
                                       U32 Offset,
                                       U32 Size );

/**
 * @Name:   rwBufferWriteStart()
 *
 * @Description: This function handles any pre-processing that's needed before a
 *             write buffer operation.
 *
 * @param BufferId - Buffer ID about to be written.
 * @param Flags - Describes the type of initialization needed.
 *              See RW_BUFFER_FLAGS defines.
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferWriteStart( RW_BUFFER_ID BufferId,
                                     U8 Flags );

/**
 * @Name:   rwBufferReadStart()
 *
 * @Description: This function handles any pre-processing that's needed before a
 *             write buffer operation.
 *
 * @param BufferId - Buffer ID about to be read.
 * @param Flags - Describes the type of initialization needed.
 *              See RW_BUFFER_FLAGS defines.
 *
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferReadStart( RW_BUFFER_ID BufferId,
                                    U8 Flags );

/**
 * @Name:   rwBufferWrite()
 *
 * @Description: This function handles a write buffer request. The specified
 *             amount of data is written to the given buffer ID.
 *
 * @param BufferId - Buffer ID to write
 * @param PtrSrcData - Location of the data to write
 * @param Offset - Offset within the buffer to start writing to
 * @param Size - Amount of data in bytes to write
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferWrite( RW_BUFFER_ID BufferId,
                                void *PtrSrcData,
                                U32 Offset,
                                U32 Size );

/**
 * @Name:   rwBufferRead()
 *
 * @Description: This function handles a read buffer request. The specified
 *             amount of data is read from the given buffer ID.
 *
 * @param BufferId - Buffer ID to read
 * @param PtrDstData - Location to place the data being read
 * @param Offset - Offset within the buffer to start reading from
 * @param Size - Amount of data in bytes to read
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferRead( RW_BUFFER_ID BufferId,
                               void *PtrDstData,
                               U32 Offset,
                               U32 Size );

/**
 * @Name:   rwBufferWriteEnd()
 *
 * @Description: This function handles any post-processing that's needed after a
 *             write buffer operation.
 *
 * @param BufferId - Buffer ID that was just written.
 * @param Flags - Describes the type of post-processing needed.
 *                See RW_BUFFER_FLAGS defines.
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferWriteEnd( RW_BUFFER_ID BufferId,
                                   U8 Flags );

/**
 * @Name:   rwBufferReadEnd()
 *
 * @Description: This function handles any post-processing that's needed after a
 *             read buffer operation.
 *
 * @param BufferId - Buffer ID that was just read.
 * @param Flags - Describes the type of post-processing needed.
 *                See RW_BUFFER_FLAGS defines.
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferReadEnd( RW_BUFFER_ID BufferId,
                                  U8 Flags );

/**
 * @Name:   rwBufferGetSize()
 *
 * @Description: This function returns the maximum size of the specified buffer
 *             ID.
 *
 * @param BufferId - Buffer ID to request the size of.
 * @param Operation - Type of buffer operation.
 *
 * @return Size of the requested buffer in bytes, if the buffer is unknown or
 *         not available then an invalid size is returned.
 *
 *****************************************************************************/
U32 rwBufferGetSize( RW_BUFFER_ID BufferId,  RW_BUFFER_OPERATION Operation );

/**
 * @Name:   rwBufferGetFwSize()
 *
 * @Description: This function returns F/W size for the region ID passed. If
 *               the F/W size if invalid then size returned will be 0
 *
 * @param BufferId - Buffer ID containing F/W, whose size will be returned.
 *
 * @return Size of the firmware header in bytes, if the buffer is unknown or
 *        not available or F/W is not flashed, then an size 0 is returned.
 *
 *****************************************************************************/
U32 rwBufferGetFwSize( RW_BUFFER_ID BufferId );


/**
 * @Name:   rwBufferLogFwDownloadEvent()
 *
 * @Description: This function logs the firmware image download events.
 *
 * @param   FlashRegionId - The Flash region ID that needs to be displayed
 * @param   FdlStarted - Boolean value indicating whether the firmware download
 *                       has started (TRUE) or completed (FALSE).
 *
 * @retval #TRUE If log added successfully.
 * @retval #FALSE If log addition fails.
 *
 *****************************************************************************/
BOOL rwBufferLogFwDownloadEvent( HALI_FLASH_REGION_TYPE FlashRegionId,
                                 BOOL FdlStarted );

/**
 * @Name: rwBufferIsImageValid()
 *
 * @Description: Sanity check for image corresponding to given Buffer ID.
 *
 * @param BufferId - Buffer to be checked
 * @param FwHeaderWrittenInFlash - Indicates if FW header is written to flash or not
 *
 * @retval #TRUE If image is found to be valid.
 * @retval #FALSE If image is found to be invalid.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
BOOL rwBufferIsImageValid( U8 BufferId,
                           BOOL FwHeaderWrittenInFlash );

/**
 * @Name: rwBufferIsFirmwareId()
 *
 * @Description: This API verfies if given Buffer Id corresponds to a firmware region
 *
 * @param BufferId - Buffer Id to be verified as firmware Id
 *
 * @retval TRUE - Given buffer Id corresponds to a firmware region
 *
 * @retval FALSE - Given buffer Id does not correspond to a firmware region
 *
 ***************************************************/
BOOL rwBufferIsFirmwareId( RW_BUFFER_ID BufferId );


/**
 * @Name:   rwBufferCommandRead()
 *
 * @Description: This function handles read buffer operations
 *             for command buffer Id
 *
 * @param PtrDstData - Location to place the data being read
 * @param OpCode - Command operation type
 * @param Size - Amount of data in bytes to read
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferCommandRead(  void *PtrDstData, U32 OpCode, U32 Size );

/**
 * @Name:   rwBufferCommandWrite()
 *
 * @Description: This function handles write buffer operations
 *             for Command Buffer Id.
 *
 * @param PtrDstData - Location of the data to write
 * @param OpCode - Command operation type
 * @param Size - Amount of payload data in bytes.
 *
 * @retval status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferCommandWrite( void *PtrDstData, U32 OpCode, U32 Size );

/**
 * @Name:   rwBufferCommandResetExpander()
 *
 * @Description: This function handles write buffer operations
 *             for command buffer ID to reset expander.
 *
 * @param PtrData - Payload Data buffer
 * @param Size - Amount of payload data
 *
 * @retval status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferCommandResetExpander( void *  PtrData, U32 Size );

/**
 * @Name:   rwBufferCommandGetFwIdentData()
 *
 * @Description: This function handles read buffer operations
 *             for command buffer ID to Get firmware
 *             revision for three firmware regions.
 *
 * @param PtrData - read Data buffer
 * @param Size - Amount of data to be read.
 *
 * @retval status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferCommandGetFwIdentData( void *  PtrData, U32 Size );

/**
 * @Name:   rwBufferCommandGetFwIdentForRegion()
 *
 * @Description: This function handles read buffer operations
 *             for command buffer ID to Get firmware
 *             revision for Given firmware region.
 *
 * @param PtrFwRevisionData - Current read Data buffer Pointer
 * @param RegionId - Region ID for which to get the firmware
 *        revision info.
 *
 * @retval status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferCommandGetFwIdentForRegion( PTR_RW_BUFFER_COMMAND_FW_REVISION
                                                  PtrFwRevisionData, U32 RegionId );

/**
 * @Name:   rwBufferCommandGetSecureBootData()
 *
 * @Description: This function handles read buffer operations for command
 *               buffer ID (0xE9) to get secure boot specific information
 *
 * @param PtrData - read Data buffer
 * @param Size - Amount of data to be read.
 *
 * @retval status of the buffer operation.
 *
 * @note A Size value of 0 is not considered an error as per spec.
 *       So this function returns success without copying the data
 *       when Size value of 0 is passed.
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferCommandGetSecureBootData( void *  PtrData, U32 Size );


/**
 * @Name:  rwBufferPostProcess()
 *
 * @Description:  This API is called from SCSI handler when
 *              status is sent to initiator. this is to do any
 *              post processing for given request.
 *
 * @param ResponseStatus - Return Status of the scsiSendStatus.
 *
 *****************************************************************/
void rwBufferPostProcess( SCSI_CMD_STATUS ResponseStatus );

/**
 * @Name:  rwBufferResetCommandPostProcess()
 *
 * @Description:  This API is called to process Reset expander
 *              command's delay timer and give the expected
 *              reset. This is called after status is sent to
 *              the intiator and the timer implements the delay
 *              requested by this command.
 *
 *****************************************************************/
void rwBufferResetCommandPostProcess( void );

/**
 * @Name: rwBufferCommandResetExpanderCb()
 *
 * @Description: This is a callback routine for Reset Expander
 *             delay timer in command buffer id.
 *
 * @param CallbackData: Pointer given to Callback routine
 *
 * @Note This routine is called from interrupt context.
 * It should not sleep and executes quickly.
 *
 ***************************************************************************/
void rwBufferCommandResetExpanderCb ( U32 CallbackData );

/**
 * @Name:  rwBufferFindConcatSubImageByType()
 *
 * @Description:  Finds a concatenated sub-image for a given Header Type and Image Type.
 *                The region to be used for searching would be specified by BufferId.
 *
 * @param BufferId   Buffer ID inside which to perform search. For example to search
 *                   within currently running firmware region,
 *                   RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE would
 *                   be used.
 *
 * @param HeaderType HEADER_TYPE_FIRMWARE or
 *                   HEADER_TYPE_LSI or
 *                   HEADER_TYPE_OEM
 *
 * @param ImageType  Image type identifier. To find LSI type manufacturing image
 *                   for example, use CONCAT_IMAGE_TYPE_MFG.
 *                   This parameter is ignored for HeaderType of HEADER_TYPE_FIRMWARE.
 *
 * @param PtrImageInFlash Out parameter where pointer to subimage in flash will be
 *                        returned. Note that this points to the start of header and not
 *                        to the start of image. OffsetToContent field inside the chained
 *                        header can be used to locate actual image content.
 *
 * @retval #RW_BUFFER_STS_SUCCESS      Success. PtrImageInFlash is valid.
 * @retval #RW_BUFFER_STS_INVALID_ID   BufferID parameter is invalid.
 * @retval #RW_BUFFER_STS_END_OF_IMAGES Sub-image could not be located within region
 *                                      specified by BufferID parameter
 *
 *****************************************************************/
RW_BUFFER_STATUS rwBufferFindConcatSubImageByType( RW_BUFFER_ID BufferId,
                                                   U8 HeaderType,
                                                   U8 ImageType,
                                                   void **PtrImageInFlash );


/**
 * @Name:  rwBufferGetNextConcatSubImage()
 *
 * @Description:  The API finds successive sub-images within a concatenated image
 *                and can be used for walking the sub-images.
 *
 * @param BufferId   Buffer ID inside which to perform search. For example to search
 *                   within currently running firmware region,
 *                   RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE would
 *                   be used.
 *
 * @param PtrImageInFlash In Out parameter pointing to location of sub-image in flash.
 *                        While calling the function, pointer to current sub-image
 *                        would be provided and the function will return with this
 *                        pointer pointing to the next sub-image.
 *                        If the pointer points to NULL, the function would provide
 *                        pointer to the first sub-image in the concatenated image.
 *                        Note that this pointer points to the Chained Header/Firmware
 *                        Header in flash and not to the actual image. OffsetToContent
 *                        field inside the header can be used to locate the actual
 *                        image content.
 *
 * @retval #RW_BUFFER_STS_SUCCESS      Success. PtrImageInFlash is valid.
 * @retval #RW_BUFFER_STS_INVALID_ID   BufferID parameter is invalid.
 * @retval #RW_BUFFER_STS_END_OF_IMAGES Sub-image could not be located within region
 *                                      specified by BufferID parameter
 *
 *****************************************************************/
RW_BUFFER_STATUS rwBufferGetNextConcatSubImage( RW_BUFFER_ID BufferId,
                                                void **PtrImageInFlash );


/**
 * @Name:  rwBufferReadSpecialNetworkInfo()
 *
 * @Description:  The API gets networking state information and puts it into
 *                the memory specified by the pointer parameter.
 *
 * @param PtrDstData    Void pointer to a buffer which will be filled with
 *                      RW_BUFFER_NETWORK_INFO structured response data.
 *
 * @retval #RW_BUFFER_STS_SUCCESS       - Read succeeded
 *
 *****************************************************************/
RW_BUFFER_STATUS rwBufferReadSpecialNetworkInfo( void *PtrDstData );


/**
 * @Name: rwBufferIsConcatBufferId()
 *
 * @Description: Check if buffer ID is for concatenated image.
 *
 * @retval #TRUE If buffer ID is for concatenated image.
 * @retval #FALSE If buffer ID is not for concatenated image.
 *
 *****************************************************************************/
BOOL rwBufferIsConcatBufferId( void );


/**
 * @Name: rwBufferIsRegisterMemoryAccessBufferId()
 *
 * @Description: Checks if buffer ID is HAL Memory and Register Access
 *               BufferID (0xC0 - 0xDF)
 *
 * @param BufferId - The BufferId to be checked
 *
 * @retval #TRUE If buffer ID is in the range of 0xC0 - 0xDF
 * @retval #FALSE If buffer ID is not in the range of 0xC0 - 0xDF
 *
 *****************************************************************************/
BOOL rwBufferIsRegisterMemoryAccessBufferId( RW_BUFFER_ID BufferId );


/**
 * @Name: rwBufferUpdateSbrAndBootloader()
 *
 * @Description: Update the specified flashtable/SBR/bootloader region
 *               by erasing the region and then copying the image contents
 *               from the Region associated with BufferId to the SbrRegion region
 *
 * @param BufferId - The BufferId associated with the current firmware update.
 * @param SbrRegion - An SBR flash region to update.
 *
 * @return RW_BUFFER_STS_SUCCESS if the update is successful and an appropriate
 *         error value if the update failed.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferUpdateSbrAndBootloader( RW_BUFFER_ID BufferId,
                                                 HALI_FLASH_REGION_TYPE SbrRegion );


/**
 * @Name: rwBufferIsFwDownloadId()
 *
 * @Description: This API verifies if given Buffer ID corresponds to a firmware upgrade/update buffer ID.
 *
 * @param BufferId - Buffer ID to be verified as firmware upgrade/update buffer ID
 *
 * @retval TRUE - Given buffer ID corresponds to a firmware upgrade/update buffer ID
 *
 * @retval FALSE - Given buffer ID does not correspond to a firmware upgrade/update buffer ID
 *
 *****************************************************************************/
BOOL rwBufferIsFwDownloadId( RW_BUFFER_ID BufferId );


/**
 * @Name:   readWriteBufferIdAccessDisabled()
 *
 * @Description: This function checks whether specified access is disabled for the specified buffer ID.
 *
 * @param PtrReadWriteConfig - The pointer to the read write configuration structure
 * @param BufferId - The BufferId to be checked
 * @param IsWrite - Indicates the access requested is write
 *
 * @return - TRUE if BufferId access is disabled
 * @return - FALSE if the BufferId access is not disabled
 *
 *****************************************************************************/
BOOL readWriteBufferIdAccessDisabled(
    PTR_MPI_MGMT_ACCESS_CONFIG_PORT_READ_WRITE PtrReadWriteConfig,
    RW_BUFFER_ID BufferID,
    RW_BUFFER_OPERATION RwBufferOp );




/** @} */
#endif

