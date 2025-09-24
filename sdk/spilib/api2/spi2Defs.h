/**
 * @file spi2Defs.h
 *
 * @brief This contains definitions, structures and macros
 *        necessary to use the SPI2 API
 *
 * @copyright Copyright 2019-2022 Broadcom. All Rights Reserved.
 *            Broadcom Confidential, The term “Broadcom” refers
 *            to Broadcom Inc. and/or its subsidiaries.
 *
 */

#ifndef _SPI2_DEFS_H
#define _SPI2_DEFS_H

#define SPI2_DEBUG                          (1)
#define SYSENG_DEBUG                        (0)

#define SPI2_DEVICE_BLOCK_TABLE_INFO_SIZE   (5)     /* 5 is generally big enough */
#define SPI2_MAX_CS_SUPPORTED               (5)     /* current base addressing suppport only 5 chip selects */
#define SPI_SUPPORT_FOR_SFDP                (1)
#define SPI_SUPPORT_FOR_CFI                 (1)

/* This is a placeholder to compile out suspend command table entries that are not supported
 * but retained in source code as reference.
 */
#define SPI_LIBRARY_EXT_SUSPEND_SUPPORT     (0)

#define SPI_MAX_CS_SUPPORTED                (5) /* current base addressing suppport only 5 chip selects */

typedef enum _SPI_CHIP_SELECT_ENUM
{
    SPI_CHIP_SELECT_0 = 0,
    SPI_CHIP_SELECT_1,
    SPI_CHIP_SELECT_2,
    SPI_CHIP_SELECT_3,
    SPI_CHIP_SELECT_4
} SPI_CHIP_SELECT_ENUM;


/**
 * These flags are inputs to the interface during Init.
 */
typedef struct
{
    union
    {
        struct
        {
            U32 EnSuspend                        :  1;  /**< bit  0     TRUE indicates erase/program suspend feature
                                                                        should be enabled while initializing flash. */
            U32 SfdpOnly                         :  1;  /**< bit   1    Discover devices soley using Sfdp (don't use RDID table) */
            U32 ClockDivider                     :  4;  /**< bits  2: 5 Enumerated value indicating SPI clock frequency */
            U32 SpiXferMode                      :  2;  /**< bits  6:7  SPI Transfer mode either serial, dual or quad */
            U32 CoreNum                          :  2;  /**< bits  8:9  0:Invalid 1:core0 2:core1  3:core2 */
            U32 AsymetricalClockDuty             :  7;  /**< bits 10:16 0: 50% duty cyle 1-99: Percent of low half-period, other values reserved (SPI 3 only) */
            U32 SampleDelay                      :  4;  /**< bits 17:20 delay in 500ns increments (SPI 3 only) */
            U32 MultiEraseEnable                 :  1;  /**< bit  21    0:Single Flash Layout 1: Support Multiple Uniform Erase Types */
            U32 RequireMatchedCmds               :  1;  /**< bit  22    0:Asymetrical r/w cmds allowed 1:r/w cmd/Addr/Data modes must match
                                                                        (This allows auto-reads to reach 100MHz with default settings even in Macronix) */
            U32 ClearBpBits                      :  1;  /**< bit  23    0: Leave BP (Block Protect) bits as is during init 1: clear them at init */
            U32 ReadEccSupport                   :  1;  /**< bit  24    0: Clears some ECC configuration bits during init 1: Sets the Read ECC enable bit during init */
            U32 UseFactorySettings               :  1;  /**< bit  25    0: QE bit set to reflect WP usage at init, 1: WP Pin not used for data (QE don't care)
                                                                        (This bit should be set for parts with RO QE bits if WP pin functionality is required in
                                                                         serial or dual mode.  If set always then factory must program the bit (not advised))
                                                                         This bit must be clear in quad mode. (see API document) */
            U32 DriveStrength                    :  3;  /**< bits 26:28 0: Use factory setting, 1-7 set to value >= 1:MIN 2:25% 3:37% 4:50% 5:62% 6:75% 7:MAX */
            U32 Reserved_29_31                   :  3;  /**< bits 29:31 Must be zero */
        } Bits;
        U32 Dword;
        U16 Word[2];
        U8 Byte[4];
    } u;
} SPI2_FLASH_FLAGS, *PTR_SPI2_FLASH_FLAGS;

typedef enum
{
    SPI_FLASH_FLAGS_CORE_NUM_BAD    = 0,    /* Previous reserved value, return an error if user sets this */
    SPI_FLASH_FLAGS_CORE_NUM_0      = 1,
    SPI_FLASH_FLAGS_CORE_NUM_1      = 2,
    SPI_FLASH_FLAGS_CORE_NUM_2      = 3,
} SPI_FLASH_FLAGS_CORE_NUM_ENUM;

/* This one is passed in by the user (required for all new spilib 2.0)
   may require changes to avenger we'll see */
#define SPI2_CORE_NUM(PTRSPIPARAMS) ((U32)((PTR_SPI2_LIB_DEVICE_PARAMS)(PTRSPIPARAMS))->Flags.u.Bits.CoreNum - SPI_FLASH_FLAGS_CORE_NUM_0)

/* The first four enumerations follow the hardware divider values for AERO3/Ventura.
   Avenger has a 1600MHZ clock divided by N where N defaults to 8 for 200MHZ.
   Other chips have custom frequencies for more granularity and must guarantee the
   frequency in the comment to the right as SPILIB has no way to generically
   determine reference clock and the user does
 */
typedef enum
{
    SPI2_FLASH_FLAGS_CLOCK_DIV_DEFAULT = 0,

    SPI2_FLASH_FLAGS_CLOCK_DIV_100MHZ  = 1,  /* User is required to guarantee a 200MHZ reference */
    SPI2_FLASH_FLAGS_CLOCK_DIV_50MHZ   = 2,  /* User is required to guarantee a 200MHZ reference */
    SPI2_FLASH_FLAGS_CLOCK_DIV_33MHZ   = 3,  /* User is required to guarantee a 200MHZ reference */
    SPI2_FLASH_FLAGS_CLOCK_DIV_25MHZ   = 4,  /* User is required to guarantee a 200MHZ reference */

    SPI2_FLASH_FLAGS_CLOCK_DIV_63MHZ   = 5,  /* User is required to guarantee a 250MHZ reference */

    SPI2_FLASH_FLAGS_CLOCK_DIV_133MHZ  = 6,  /* User is required to guarantee a 266MHZ reference */

    SPI2_FLASH_FLAGS_CLOCK_DIV_75MHZ   = 7, /* User is required to guarantee a 300MHZ reference */

    SPI2_FLASH_FLAGS_CLOCK_DIV_84MHZ   = 8, /* User is required to guarantee a 333MHZ reference */

    SPI2_FLASH_FLAGS_CLOCK_DIV_FPGA    = 9, /* FPGA's have special clock rates, use approriate constant */
} SPI2_FLASH_FLAGS_CLOCK_DIV_ENUM;

typedef enum
{
    SPI2_FLASH_TRANSFER_MODE_QUAD    = 0,
    SPI2_FLASH_TRANSFER_MODE_DUAL    = 1,
    SPI2_FLASH_TRANSFER_MODE_SERIAL  = 2,
    SPI2_FLASH_TRANSFER_MODE_INVALID = 3
} SPI2_FLASH_OPERATING_MODE_ENUM;

typedef enum
{
    SPI2_FLASH_DRIVE_STRENGTH_DEFAULT = 0,  /* use factory setting (don't change) for backwards compatibility */
    SPI2_FLASH_DRIVE_STRENGTH_MIN     = 1,  /* Set to minimum drive strength */
    SPI2_FLASH_DRIVE_STRENGTH_25      = 2,  /* Set to lowest setting >= 25% */
    SPI2_FLASH_DRIVE_STRENGTH_37      = 3,  /* Set to lowest setting >= 37% */
    SPI2_FLASH_DRIVE_STRENGTH_50      = 4,  /* Set to lowest setting >= 50% */
    SPI2_FLASH_DRIVE_STRENGTH_62      = 5,  /* Set to lowest setting >= 62% */
    SPI2_FLASH_DRIVE_STRENGTH_75      = 6,  /* Set to lowest setting >= 75% */
    SPI2_FLASH_DRIVE_STRENGTH_MAX     = 7,  /* Set to maximum drive strength */
    SPI2_FLASH_DRIVE_STRENGTH_NUM
} SPI2_FLASH_DRIVE_STRENGTH_ENUM;

/**
 * These flags describe the detected flash capabilities when
 * init is successful (output from init)
 */
typedef struct
{
    U32 LockUnlockSupport   :1;             /**< Bit   0    1: Lock/Unlock commands supported, 0: not */
    U32 BulkErase           :1;             /**< Bit   1    1: Bulk Erase (0x60) supported, 0: not */
    U32 CfiSupport          :1;             /**< Bit   2    1: Cfi support , 0: not */
    U32 SfdpBasic           :1;             /**< Bit   3    1: SFDP Basic Param support , 0: not */
    U32 SfdpSectorMap       :1;             /**< Bit   4    1: SFDP Sector Map support , 0: not */
    U32 Sfdp4Byte           :1;             /**< Bit   5    1: SFDP 4-Byte support , 0: not */
    U32 RDID                :1;             /**< Bit   6    1: In valid RDID list, 0: is not */
    U32 SuspendCapable      :1;             /**< Bit   7    1: Erase, Program Suspend support, 0: not */
    U32 DevType             :3;             /**< Bits  8:10 3: device type */
    U32 SoftResetSupport    :6;             /**< Bits 11:16 6: JEDEC SFDP specified soft reset support */
    U32 MultipleUniformSizes:1;             /**< Bit  17    1: Indicates support for multiple erase sizes detected */
    U32 Reserved_18_31      :14;            /**< Bits 18:31  */
} SPI2_DEVICE_RDID_FEATURES;

typedef union
{
    SPI2_DEVICE_RDID_FEATURES   Bits;
    U32                         Word;
} SPI2_DEVICE_RDID_FEATURES_UNION;

/* DevType field values */
#define SPI2_DEVICE_RDID_FEATURES_DEVTYPE_UNKNOWN   (0)
#define SPI2_DEVICE_RDID_FEATURES_DEVTYPE_FLASH     (1)
#define SPI2_DEVICE_RDID_FEATURES_DEVTYPE_NVSRAM    (2)
#define SPI2_DEVICE_RDID_FEATURES_DEVTYPE_FPGA      (3) /* might be NVSRAM w/o RDID */

#define SPI_JEDEC_SFDP_BASIC_16_SOFTRST_F_8         (0x01)  /* drive 0xF on 4 data wires for 8 clocks for soft reset */
#define SPI_JEDEC_SFDP_BASIC_16_SOFTRST_F_10        (0x02)  /* drive 0xF on 4 data wires for 10 clocks for soft reset */
#define SPI_JEDEC_SFDP_BASIC_16_SOFTRST_F_16        (0x04)  /* drive 0xF on 4 data wires for 16 clocks for soft reset */
#define SPI_JEDEC_SFDP_BASIC_16_SOFTRST_F0          (0x08)  /* send 0xF0 command */
#define SPI_JEDEC_SFDP_BASIC_16_SOFTRST_66_99       (0x10)  /* send 0x66 (RSTEN) followed by 0x99 (RESET) commands */
#define SPI_JEDEC_SFDP_BASIC_16_SOFTRST_X_044       (0x20)  /* exit 044 mode is required prior to reset sequences */

/**
 * This block contains discovered block erase parameters.
 * It is filled in by the init functions and is part of
 * SPI2_DISCOVERED_DEVICE_INFO, see below.
 */
typedef struct
{
    U32 EraseBlockSize;                 /**< 0x00 size of Blocks in this Region */
    U32 NbrOfBlocks;                    /**< 0x04 number of Blocks in this Region */
    U8  EraseType;                      /**< 0x08 SFDP erase type (1-4) */
    U8  EraseCommand;                   /**< 0x09 Command used for this erase type */
    U16 TimeOutMs;                      /**< 0x0A Timeout in Milliseconds for this type (max 65 seconds) */
    U32 Reserved_24;                    /**< 0x0C Make 8*N (0x10) and reserved for future use */
} SPI2_ERASE_BLOCK;

/**
 * This block contains all the discovered parameters. it is
 * filled in by the init function
 *
 * N O T E !! in SPI2 SPI2_DISCOVERED_DEVICE_INFO is used for
 *            both the parameter block and RDID lookup
 *            The previous version of the library had a private
 *            structure.
 */
typedef struct
{
    U32 DeviceSize;                         /**< 0x00 total size of device memory */
    U16 PageSize;                           /**< 0x04 size of individual flash pages */
    U16 ManufacturerId;                     /**< 0x06 8-bit(flash) or 16-bit(nvsram) mfg ID */
    U8  NbrEraseBlockRegions;               /**< 0x08 number of Regions of same size contiguous blocks */
    U8  PageWriteCmd;                       /**< 0x09 Command for page writes in quad mode */
    U8  ReadCmd;                            /**< 0x0A read command supported (normally quad) */
    U8  AutoStoreCmd;                       /**< 0x0B Auto Store command for NVSRAM devices */
    U32 PageTimeoutUs;                      /**< 0x0C Maximum microseconds for page programming */
    U32 SpiDeviceId;                        /**< 0x10 RDID of discovered device */
    SPI2_DEVICE_RDID_FEATURES_UNION Features;  /**< 0x14 detected features of the targeted flash */
    U32 Reserved_18[4];                     /**< 0x18-0x27 Reserved for future use and align to U64 */
    SPI2_ERASE_BLOCK EraseBlock[SPI2_DEVICE_BLOCK_TABLE_INFO_SIZE]; /**< 0x28 (size 0x50) Each member of this array contains erase parameters for a region of flash */
} SPI2_DISCOVERED_DEVICE_INFO, *PTR_SPI2_DISCOVERED_DEVICE_INFO;

#define SPI_FLASH_MANUFACTURE_SPANSION          (0x01)
#define SPI_FLASH_MANUFACTURE_MICRON            (0x20)
#define SPI_FLASH_MANUFACTURE_ISSI              (0x9D)
#define SPI_FLASH_MANUFACTURE_MACRONIX          (0xC2)
#define SPI_FLASH_MANUFACTURE_WINBOND           (0xEF)

/* Cypress RDID (32 bits)
   MfgID-11bits  prodID 14-bits  Density  Rev
   00000110100  00001100010001  0100      001 or
   0000 0110 1000 0001 1000 1000 1010 0001 or
   0x068188A1 */
#define SPI_NVSRAM_CYPRESS_MAN_ID_SHIFT         21
#define SPI_NVSRAM_CYPRESS_RDID                 (0x068188A1)
//#define SPI_NVSRAM_MANUFACTURER_CYPRESS         (0x0034) /* equivalent but no longer used */
#define SPI_NVSRAM_MANUFACTURER_CYPRESS         (SPI_NVSRAM_CYPRESS_RDID >> SPI_NVSRAM_CYPRESS_MAN_ID_SHIFT)

/* NOTE: Cypress outputs RDID in little endian format for FRAM */
#define SPI_FRAM_CYPRESS_1P8V_RDID              (0x48518006)
#define SPI_FRAM_CYPRESS_3P3V_RDID              (0x48518206)
/* Shift 0x068 down one bit. Should be the same as SPI_NVSRAM_MANUFACTURER_CYPRESS
   Could be derived from SPI_FRAM_CYPRESS_1P8V_RDID but is messy due to ill-conceived little endian ID */
#define SPI_FRAM_MANUFACTURER_CYPRESS           (0x034)

/* EVERSPIN MRAM Part ID: MR10Q010SC (RDID 40 bits)
   MfgID-16bits     Tech If   Speed Density Volt Rev
   0000011101101011 0001 0001 0001  0001    0001 0001  or
   0000_0111_0110_1011_0001_0001_0001_0001 (32 bits) or
   0x076B1111 (32-bits) */
#define SPI_NVSRAM_EVERSPIN_RDID_32             (0x076B1111) /* first 32 bits on the bus */
#define SPI_NVSRAM_EVERSPIN_MAN_ID_SHIFT        16
//#define SPI_NVSRAM_MANUFACTURER_EVERSPIN        (0x076B) /* equivalent but no longer used */
#define SPI_NVSRAM_MANUFACTURER_EVERSPIN        (SPI_NVSRAM_EVERSPIN_RDID_32 >> SPI_NVSRAM_EVERSPIN_MAN_ID_SHIFT)

/* RDID values for all supported SPI flashes. */
/* These may or may not have an associated RDID discovery entry
   (Some may be SFDP discovery only) */
#define SPI_FLASH_RDID_VAL_S25FL512S            (0x0102204D)   /* spansion S25FL512SAGBHIA13 */
#define SPI_FLASH_RDID_VAL_S25FL256S            (0x0102194D)   /* spansion S25FL256SAGBHIA13*/
#define SPI_FLASH_RDID_VAL_S25FL128S            (0x0120184D)   /* spansion S25FL128SAGBHIA13*/
#define SPI_FLASH_RDID_VAL_MT25QU128            (0x20BB1810)   /* micron 128Mb MT25QU128ABA8E12 */
#define SPI_FLASH_RDID_VAL_MX25U12835F          (0xC22538C2)   /* Macronix 128Mb MX25U12835FXDI-10G */
#define SPI_FLASH_RDID_VAL_MX25U25635F          (0xC22539C2)   /* Macronix 256Mb MX25U25635FXDI-10G */
#define SPI_FLASH_RDID_VAL_IS25WP128            (0x9D70189D)   /* ISSI 128Mb IS25WP128-RHLE */
#define SPI_FLASH_RDID_VAL_IS25WP256            (0x9D70199D)   /* ISSI 256Mb IS25WP256-RHLE */
#define SPI_FLASH_RDID_VAL_W25Q256JW            (0xEF601900)   /* WinBond 256Mb W25Q256JW */
#define SPI_FLASH_RDID_VAL_W25Q128JW            (0xEF601800)   /* WinBond 256Mb W25Q128JW - note: use only for downgrade */

typedef struct
{
    /**
     * The following section has various information which may be
     * filled in by the user.  Some fields, if zero, will be filled
     * in at init.
     */
    void *                          PtrSpiRegs;          /**< 0x00 pointer to SPI reg */
    PU8                             PtrMemoryBase;       /**< 0x04 pointer to base of devices memory-mapped region */
    U32                             Reserved_8;          /**< 0x08 */
    PU8                             PtrSramBuffer;       /**< 0x0C used to xfer data to/from Source to Flash memory */
    U16                             SramBufferSize;      /**< 0x10 size of the sram buffer, must be the size of the write buffer size defined in the SPI interface */
    U8                              ChipSelect;          /**< 0x12 chip select of the flash */
    U8                              Revision;            /**< 0x13 Revision of this structure */
    U32                             DcrAddressBase;      /**< 0x14 The DCR start addresss */
    U32                             DcrRegionSize;       /**< 0x18 The size in bytes of the DCR region (used to calculate DCR end address) */
    SPI2_FLASH_FLAGS                Flags;               /**< 0x1C Various -input- flags that effect opertaion  */
    /**
     * The following section has various information discovered at
     * init time.  It should never be altered by the user unless
     * explicitly called out in the API specification.
     */
    SPI2_DISCOVERED_DEVICE_INFO      Info;                /**< 0x20-0x98 Flash info */
} SPI2_LIB_DEVICE_PARAMS, *PTR_SPI2_LIB_DEVICE_PARAMS;

#define SPI2_LIB_DEVICE_PARAMS_REV (7)   /* Revision of this SPI 2 interface structure */

typedef enum
{
    SPI2_PRINTF_ERR_LEVEL_DEBUG   = 0,  /* Extra information for debug only (print everything) */
    SPI2_PRINTF_ERR_LEVEL_INFO    = 1,  /* General informational print (print some information) */
    SPI2_PRINTF_ERR_LEVEL_WARNING = 2,  /* Warnings that should normally be printed */
    SPI2_PRINTF_ERR_LEVEL_ERROR   = 3   /* ERRORS that should always be printed */
} SPI2_PRINTF_ERR_LEVEL_ENUM;

/**
 * @brief Table to store a debug string and corresponding number
 *        of arguments.  The table is an array of the following
 *        structure containing format strings and the number of
 *        arguments in said format string.  It matches the IOPI
 *        version in Avenger.
 */
typedef struct _SPI2_DBG_STRING_TBL
{
    char * DebugString; /**< printf style unformatted character debug string. */
    U32    NumArgs;     /**< Number of arguments in the string. */
} SPI2_DBG_STRING_TBL, * PTR_SPI2_DBG_STRING_TBL;

/* NOTE: These must be kept in sync with spiiDefs.h */
typedef enum _SPI_STATUS {
    SPI_STATUS_SUCCESS = 0,                 /**< Successful status */
    SPI_STATUS_FLASH_ERASE_BLOCKED = 1,     /**< Erase type unsupported by device */
    SPI_STATUS_FLASH_SECTOR_LOCKED = 2,     /**< Flash sector lock prevented access */
    SPI_STATUS_NULL_POINTER = 3,            /**< A reference that should have been valid was null */
    SPI_STATUS_CHIPSELECT_INVALID = 4,      /**< An invalid chipSelect was designated */
    SPI_STATUS_TIMEOUT = 5,                 /**< Device timed out awaiting response */
    SPI_STATUS_UNKNOWN_DEVICE = 6,          /**< An unsupported SPI device is connected */
    SPI_STATUS_DEVICE_BUSY = 7,             /**< Device is still processing commands */
    SPI_STATUS_AUTO_WRITE_ABORT = 8,        /**< Auto write timed out */
    SPI_STATUS_UNSUPPORTED_MODE = 9,        /**< An incompatible mode combination was chosen */
    SPI_STATUS_INVALID_VALUE = 10,          /**< An invalid parameter value was provided */
    SPI_STATUS_FAILURE = 11,                /**< Generic failure code */
    SPI_STATUS_WRITE_READBACK_FAIL = 12,    /**< Readback/compare during write failed */
    SPI_STATUS_MANWRITE_READBACK_FAIL = 13, /**< Readback/compare during manual write failed */
    SPI_STATUS_NO_LOCK_SUPPORT = 14,        /**< Lock or unlock when device or library doesn't support it */
    SPI_STATUS_WRITE_RETRY_EXHAUSTED = 15,  /**< Maximum SPI write page attempts exceeded */
    SPI_STATUS_PREVIOUS_CMD_TO_COMPLETE_TIMEOUT = 16, /**< Timedout while waiting for previous command to complete */
    SPI_STATUS_LOCK_UNLOCK_TIMEOUT = 17,    /**< Timeout during lock/unlock of sector protection state */
    SPI_STATUS_RESET_TIMEOUT = 18,          /**< Timed out resetting SPI device*/
    SPI_STATUS_CMD_TIMEOUT = 19,            /** Timed out sending a command via SPI*/
    SPI_STATUS_TRANSFER_TIMEOUT = 20,       /**< Timed out sending a data word */
    SPI_STATUS_ERASE_SECTOR_TIMEOUT = 21,   /**< Timeout while erasing sector*/
    SPI_STATUS_NVSRAM_STORE_FAILED = 22,    /**< NVSRAM Store failed */
    SPI_STATUS_NVSRAM_RECALL_FAILED = 23,   /**< NVSRAM Recall failed */
    SPI_STATUS_SFDP_SIG_FAILURE = 24,       /**< SFDP signature failure */
    SPI_STATUS_INVALID_COMMAND = 25,        /**< SPI command not supported */
    SPI_STATUS_LARGE_TIMEOUT = 26,          /**< WIP timer was given too large of a timeout (logical error in code) */
    SPI_STATUS_STRUCT_REV_INVALID = 27,     /**< user initialized rev value invalid  */
    SPI_STATUS_STRUCT_CORE_INVALID = 28,    /**< user initialized core value invalid  */
    SPI_STATUS_INPROG_TIMEOUT = 29,         /**< hardware failed to transition to inProg state */
    SPI_STATUS_ZERO_BASE_NOT_ALLOWED = 30,  /**< zero auto base addresses are not allowed */
    SPI_STATUS_BAD_INT_PARAMS = 31,         /**< internal parameters determined from SFDP et al may be wrong */
    SPI_STATUS_BAD_BUFFERSIZE = 32,         /**< buffer size from user is invalid */
    SPI_STATUS_SPANSION_ERR = 33,           /**< Spansion Perr or Eerr on write in progress check */
    SPI_STATUS_DATARDY_TIMEOUT = 34,        /**< Timed out waiting for read data */
    SPI_STATUS_NVSRAM_UNWRITABLE = 35,      /**< Couldn't enable WEL bit on Cypress NVSRAM */
} SPI_STATUS;

typedef enum _SPI_FLASH_LOCK_STATUS {
    SPI_FLASH_LOCKED = 0,           /**< The sector/locktype is locked */
    SPI_FLASH_UNLOCKED,             /**< The sector/locktype is unlocked */
    SPI_FLASH_LOCK_STATUS_FAILURE,  /**< A failure occurred in determining lock status */
    SPI_FLASH_LOCK_FAILURE          /**< Another type of failure occurred, such as a null pointer */
} SPI_FLASH_LOCK_STATUS;

#ifndef SPI_DATA_BASE_ADDRESS_CS0
#define SPI_DATA_BASE_ADDRESS_CS0    (0xE8000000)   /* CS0 */
#endif
#ifndef SPI_DATA_BASE_ADDRESS_CS1
/* These values should match VENTURA's values */
#define SPI_DATA_BASE_ADDRESS_CS1    (0xE0000000)   /* CS1 */
#define SPI_DATA_BASE_ADDRESS_CS2    (0xE1000000)   /* CS2 */
#define SPI_DATA_BASE_ADDRESS_CS3    (0xE2000000)   /* CS3 */
#define SPI_DATA_BASE_ADDRESS_CS4    (0xE3000000)   /* CS4 */
#endif
/***
  --->                                            <---
  ---> May need to fix this if we ever used CS1-4 <---
  ---> Regions may not overlap but CS0 needs to   <---
  ---> be BIG                                     <---
  --->                                            <---
  ****/
#define SPI_DATA_BASE_DEFAULT_SIZE   (0x04000000)   /* 64MB - largest supported SPI flash */

#ifndef SPI2_DATA_BASE_ADDRESS_CS0
#define SPI2_DATA_BASE_ADDRESS_CS0   (0xF8800000)   /* normal location of NVSRAM */
#define SPI_DATA_BASE_ADDRESS_MASK   (0xFF800000)   /* Upper 9 bits must be zero in SPI1 */
#define SPI2_DATA_BASE_DEFAULT_SIZE  (0x00100000)   /* 1MB - largest supported NVSRAM */
#define SPI2_DATA_BASE_ADDRESS_CS1   (SPI2_DATA_BASE_ADDRESS_CS0+SPI2_DATA_BASE_DEFAULT_SIZE)   /* normal location of NVSRAM */
#define SPI2_DATA_BASE_ADDRESS_CS2   (SPI2_DATA_BASE_ADDRESS_CS1+SPI2_DATA_BASE_DEFAULT_SIZE)
#define SPI2_DATA_BASE_ADDRESS_CS3   (SPI2_DATA_BASE_ADDRESS_CS2+SPI2_DATA_BASE_DEFAULT_SIZE)
#define SPI2_DATA_BASE_ADDRESS_CS4   (SPI2_DATA_BASE_ADDRESS_CS3+SPI2_DATA_BASE_DEFAULT_SIZE)
#endif /* SPI2_DATA_BASE_ADDRESS_CS0*/

/* This are the only supported BP sizes */
#define SPI2_BLOCK_PROTECTION_SIZE_0K     (U32)(0    )  /* no protection */
#define SPI2_BLOCK_PROTECTION_SIZE_64K    (U32)(64   )
#define SPI2_BLOCK_PROTECTION_SIZE_128K   (U32)(128  )
#define SPI2_BLOCK_PROTECTION_SIZE_256K   (U32)(256  )
#define SPI2_BLOCK_PROTECTION_SIZE_512K   (U32)(512  )
#define SPI2_BLOCK_PROTECTION_SIZE_1024K  (U32)(1024 )
#define SPI2_BLOCK_PROTECTION_SIZE_2048K  (U32)(2048 )
#define SPI2_BLOCK_PROTECTION_SIZE_4096K  (U32)(4096 )
#define SPI2_BLOCK_PROTECTION_SIZE_8192K  (U32)(8192 )
#define SPI2_BLOCK_PROTECTION_SIZE_16128K (U32)(16128)
#define SPI2_BLOCK_PROTECTION_SIZE_15872K (U32)(15872)
#define SPI2_BLOCK_PROTECTION_SIZE_15360K (U32)(15360)
#define SPI2_BLOCK_PROTECTION_SIZE_14336K (U32)(14336)
#define SPI2_BLOCK_PROTECTION_SIZE_12288K (U32)(12288)
#define SPI2_BLOCK_PROTECTION_SIZE_16384K (U32)(16384)
#define SPI2_BLOCK_PROTECTION_SIZE_32768K (U32)(32768)
#define SPI2_BLOCK_PROTECTION_SIZE_65536K (U32)(65536)

/* BP starts with bit2 and goes through bits 4 or 5 */
#define SPI2_BLOCK_PROTECTION_0        ((U8)(0 <<2))
#define SPI2_BLOCK_PROTECTION_1        ((U8)(1 <<2))
#define SPI2_BLOCK_PROTECTION_2        ((U8)(2 <<2))
#define SPI2_BLOCK_PROTECTION_3        ((U8)(3 <<2))
#define SPI2_BLOCK_PROTECTION_4        ((U8)(4 <<2))
#define SPI2_BLOCK_PROTECTION_5        ((U8)(5 <<2))
#define SPI2_BLOCK_PROTECTION_6        ((U8)(6 <<2))
#define SPI2_BLOCK_PROTECTION_7        ((U8)(7 <<2))
#define SPI2_BLOCK_PROTECTION_8        ((U8)(8 <<2))
#define SPI2_BLOCK_PROTECTION_9        ((U8)(9 <<2))
#define SPI2_BLOCK_PROTECTION_10       ((U8)(10<<2))
#define SPI2_BLOCK_PROTECTION_11       ((U8)(11<<2))
#define SPI2_BLOCK_PROTECTION_12       ((U8)(12<<2))
#define SPI2_BLOCK_PROTECTION_13       ((U8)(13<<2))
#define SPI2_BLOCK_PROTECTION_14       ((U8)(14<<2))
#define SPI2_BLOCK_PROTECTION_15       ((U8)(15<<2))

#define SPI2_BLOCK_PROTECTION_MASK3    ((U8)(7<<2))
#define SPI2_BLOCK_PROTECTION_MASK4    ((U8)(15<<2))

#endif /* _SPI2_DEFS_H */

