/***************************************************************************
 *                                                                         *
 *  (c) 2019-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  genFwImageWithPldm.c
 *          Title:  Utility for generating firmware image with PLDM header.
 *     Programmer:  MS
 *  Creation Date:  Dec 02, 2019
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  10/02/24  RH   DCSG01808569: Increased this utility's version to 2.2
 *  09/26/24  RH   DCSG01803545: Fixed PLDM package header parsing to account
 *                               for the FwDownStreamDevIdArea
 *  09/03/24  KB   DCSG01784631: Change encoding of chip id from decimal to hex
 *  08/08/24  RH   DCSG01768112: Add support for multi-switch pldm packages
 *  08/03/24  SL   DCSG01733619: PLDM firmware image generation script to be updated for DMTF specification
 *                               compliant DSP0267_1.1.0
 *  06/19/24  KB   DCSG01733882: CSET DCSG01710445: Fix various incorrect
 *                               values in PLDM package header
 *  12/28/23  KB   DCSG01629993: Populate package header checksum in PLDM
 *                               firmware package header. It leverages code
 *                               from Avenger controller
 *  02/11/22  MS   DCSG01136139: CSET Port DCSG01113470
 *                 Port Coverity defect fixes reported in Atlas1 4.6 stream
 *  01/21/22  PS   DCSG01083434: Update file names starting with pci4 to pci
 *  01/06/22  MS   DCSG01107753: Updated to retrieve tool input parameters from
 *                 firmware binary and configuration file
 *  12/09/21  MS   DCSG00945634: Corrected Classification Type
 *  01/14/20  MS   PEXSW-1581: Corrected device Id entry
 *  12/16/19  MS   PEXSW-1555: Updated to take Version file as input file parameter
 *  12/02/19  MS   PEXSW-319: Initial version.
 *
 *
 * Description
 * ------------
 * This file creates PLDM based firmware image (Upd file) for Atlas firmware
 * Includes:
 * Adds PLDM header to Atlas Firmware image.
 * Generates Atlas PLDM Firmware image (Upd file).
 *
 *-------------------------------------------------------------------------
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Type definitions */
typedef unsigned short  int uint16, U16;
typedef unsigned char   uint8, U8, uchar;
typedef unsigned int    uint, uint32, U32;
typedef unsigned long   ulong;
typedef signed char     sint8, S8, schar;
typedef signed short    sint16, S16;
typedef signed int      sint, sint32, S32;

/* Size of buffer in bytes */
#define BUFF_SIZE 1024


#define PCI_VENDOR_ID                  0x1000
#define PCI_DEV_ID                     0x00B2

/* Atlas will has one PLDM firmware update component */
#define MAX_PLDM_COMPONENTS            1
/* Since the PLDM image has multiple chained images, it should be classified as Software Bundle*/
#define PLDM_COMP_CLASSI_SW_BUNDLE     0x0D
/* FD vendor selected unique value to distinguish between component images. */
#define PLDM_COMP_IDENT                0x10
/* Component Comparison Stamp value mandated by DSP0267_1.1.0 spec
 * when Component Comparison Stamp is not used. In this case, only
 * Component Version String information is used to determine if a
 * firmware component is down-level or up-level
 */
#define PLDM_COMP_CMP_STAMP_UNUSED     0xFFFFFFFF

/* Default chip id used to populate the PCIe subsystem id when SBR
 * file is not passed as an argument to this tool
 */
#define DEFAULT_CHIP_ID                0x0144

#define PLDM_MAX_PACKAGE_VER_LEN       16
#define PLDM_FW_HEADER_LEN             16
#define PLDM_STR_ASCII                 0x01
#define PLDM_TRUE                      1
#define MAX_NUM_INPUT_PARAMETER        5
#define MIN_NUM_INPUT_PARAMETER        4

/* Below macros depend on current configuration file and firmware file layout.
 * Update to configuration file and firmware file's layout or line length will
 * require to revisit below Macros. And update macro value if required.*/
/* Maximum line size in configuration XML file */
#define MAX_LINE_SIZE_CNF_FILE         200
/* Maximum line size in firmware file required for version info */
#define MAX_LINE_SIZE_VER_FILE         100


#define USAGE    "\n---- GenFwImageWithPldm Version 2.2 Usage ----\n"\
                     "generate PLDM pkg with cli input: GenFwImageWithPldm <inputFirmwareFile> -m=<configFileXml> [-s=<sbrFileXml>] -f=<OutputPldmFirmwareFile>\n" \
                     "generate PLDM pkg per ini recipe: GenFwImageWithPldm -i=<iniRecipeFile> -f=<OutputPldmFirmwareFile>\n" \
                     "   parse/display ini recipe file: GenFwImageWithPldm -i=<iniRecipeFile>\n" \
                     "   parse/display   PLDM pkg file: GenFwImageWithPldm -p=<pldmPkgFile>\n" \
                     "                       help menu: GenFwImageWithPldm -h\n" \

#define ERR_EXIT_USAGE(exitCode, msg, arg) \
    do { fprintf(stderr, msg, arg); fprintf(stderr, USAGE); exit(exitCode); } while(0)

#define ERR_EXIT(exitCode, msg, arg) \
    do { fprintf(stderr, msg, arg); exit(exitCode); } while(0)

/**
 * @brief   The UTC_RESOLUTION enumeration defines UTC resolution
 *          defined in DSP0240 1.0.0
 */
enum _UTC_RESOLUTION
{
    UTC_UNSPECIFIED = 0x0, /* UTC resolution unspecified */
    UTC_MINUTE      = 0x1, /* UTC resolution in minutes */
    UTC_10_MINUTE   = 0x2, /*   TC resolution in 10 minutes */
    UTC_HOUR        = 0x3  /* UTC resolution in hour */
};
/** Definition of UTC_RESOLUTION */
#define UTC_RESOLUTION                 U8

/* Size for checksum in PLDM header as defined by PLDM specification */
#define PLDM_HDR_CHECKSUM_SIZE         (4)

/* The starting CRC value for calculating checksum of PLDM header */
#define PLDM_HDR_STARTING_CRC_VALUE    (~0U)

/**
 * The checksum is calculated on each byte of the input data. With 8 bits,
 * only 256(2^8) different data bytes are possible.
 */
#define CRC32_LOOKUP_TABLE_SIZE        256

/**
 * @brief   The TIME_RESOLUTION enumeration defines time resolution
 *          defined in DSP0240 1.0.0
 */
enum _TIME_RESOLUTION
{
    TR_MICROSECOND      = 0x0, /* Time resolution in microseconds*/
    TR_10_MICROSECOND   = 0x1, /* Time resolution in 10 microseconds*/
    TR_100_MICROSECOND  = 0x2, /* Time resolution in 100 microseconds*/
    TR_MILLISECOND      = 0x3, /* Time resolution in Milliseconds*/
    TR_10_MILLISECOND   = 0x4, /* ime resolution in 10 Milliseconds*/
    TR_100_MILLISECOND  = 0x5, /* Time resolution in 100 Milliseconds*/
    TR_SECOND           = 0x6, /* Time resolution in seconds*/
    TR_10_SECOND        = 0x7, /* Time resolution in 10 seconds*/
    TR_MINUTE           = 0x8, /* Time resolution in Minutes*/
    TR_10_MINUTE        = 0x9, /* Time resolution in 10 Minutes*/
    TR_HOUR             = 0xA, /* Time resolution in Hour*/
    TR_DAY              = 0xB, /* Time resolution in day*/
    TR_MONTH            = 0xC, /* Time resolution in Month*/
    TR_YEAR             = 0xD  /* Time resolution in Year*/
};
/* Definition of PLDM_TIME_RESOLUTION */
#define TIME_RESOLUTION               U8


/**
 * @brief   The _PLDM_RECORD_DESC_TYPE enumeration defines PCI IDs
 */
enum _PLDM_RECORD_DESC_TYPE {
    PLDM_PCI_VENDOR_ID              = 0x0000,
    PLDM_PCI_DEVICE_ID              = 0x0100,
    PLDM_PCI_SUBSYSTEM_VENDOR_ID    = 0x0101,
    PLDM_PCI_SUBSYSTEM_DEVICE_ID    = 0x0102,
    PLDM_VENDOR_DEFINED_ID          = 0xFFFF
};
#define PLDM_RECORD_DESC_TYPE         uint16

/**
 * @brief PLDM_FW_ACTIVATION_METHODS structure contains methods of
 *        activating downloaded firmware image, firmware can choose to support more than one activation method.
 */
enum _PLDM_FW_ACTIVATION_METHODS {
    PLDM_AM_AUTOMATIC       = 0x1, /*activation of image downloaded will be automatic.*/
    PLDM_AM_SELF_CONTAINED  = 0x2, /*activation of image downloaded will done by firmware itself on activation firmware command.*/
    PLDM_AM_MEDIUM_SPECIFIC = 0x4,  /*activation of image downloaded will be medium specific. */
    PLDM_AM_SYSTEM_REBOOT   = 0x8,  /*activation of image downloaded will be on a reboot.*/
    PLDM_AM_DC_POWER_CYCLE  = 0x10, /*activation of image downloaded will be on a DC power cycle.*/
    PLDM_AM_AC_POWER_CYCLE  = 0x20 /*activation of image downloaded will be on a AC power cycle.*/
};
#define PLDM_FW_ACTIVATION_METHODS   uint16

/**
 * @brief   In terms of PLDM package parsing, this utility supports packages that conform to the
 *          PLDM Firmware Update (DSP0267) spec versions below.
 *          In terms of PLDM package generation, this utility only supports one spec version,
 *          which is the highest version below.
 */
#define PLDM_FW_UP_VER_100          0x100
#define PLDM_FW_UP_VER_110          0x110

#pragma pack(1)


/**
 * @brief   UUID for PLDM Firmware Update Header
 * @details UUID structure for PLDM firmware update Header.
 */
typedef struct _UUID
{
    U8 UUIDValue[PLDM_FW_HEADER_LEN];     /* UUID value as complete 16 byte value*/
} UUID;


/**
 * @brief    UTC Time
 * @details @ref UTC_TIME structure for PLDM UTC time
 */
typedef struct _UTC_TIME
{
    U16                UTCOffset;        /* PLDM UTC offset in minutes */
    U8                 MicroSecond[3];   /* PLDM Micro seconds */
    U8                 Seconds;          /* PLDM Seconds */
    U8                 Minute;           /* PLDM Minute */
    U8                 Hour;             /* PLDM Hour */
    U8                 Day;              /* PLDM Day */
    U8                 Month;            /* PLDM Month */
    U16                Year;             /* PLDM Year */
    U8                 TimeResolution:4; /* PLDM Time resolution */
    U8                 UTCResolution:4;  /* PLDM UTC resolution */
} UTC_TIME, *PTR_UTC_TIME;


/*
 * @brief   PLDM Firmware Update Header information
 *
 * @details @ref PLDM_PGK_HDR_INFO structure for PLDM firmware update Header
 *          information
 *
 */
typedef struct _PLDM_PGK_HDR_INFO
{
    UUID       PackageHeaderIdentifier;                                /* Mandatory label that defines this object as a valid PLDM Firmware Update Package */
    U8         PackageHeaderFormatRevision;                            /* The revision number of the header structure.*/
    U16        PackageHeaderSize;                                      /* Complete size of header*/
    UTC_TIME   PackageReleaseDateTime;                                 /* The date and time in which this package was released.*/
    U16        ComponentBitmapBitLength;                               /* The number of bits that will be used to represent the bitmap in the ApplicableComponents field for a matching device*/
    U8         PackageVersionStringType;                               /* The type of string used in the PackageVersionString field*/
    U8         PackageVersionStringLength;                             /* The length, in bytes, of the PackageVersionString field.*/
    U8         PackageVersionString[PLDM_MAX_PACKAGE_VER_LEN];         /* Package version information*/
} PLDM_PGK_HDR_INFO, *PTR_PLDM_PGK_HDR_INFO;

/*
 * @brief   PLDM Firmware Update Header record descriptor
 *
 * @details @ref RECORD_DESCRIPTOR structure for FD's record descriptor.
 *
 */
typedef struct _RECORD_DESCRIPTOR
{
    U16  DescriptorType;       /* PLDM FW UPDT Descriptor type*/
    U16  DescriptorLength;     /* PLDM FW UPDT Descriptor length*/
    U16  DescriptorData;       /* PLDM FW UPDT Descriptor data*/
}RECORD_DESCRIPTOR, *PTR_RECORD_DESCRIPTOR;

#define PLDM_VDD_TITLE_STR         "PCIe Switch Instance ID"
#define PLDM_VDD_TITLE_STR_LEN     sizeof(PLDM_VDD_TITLE_STR)
/*
 * @brief   PLDM Firmware Update Header vendor defined descriptor
 *
 * @details @ref VEN_DEF_DESCRIPTOR structure for FD's record descriptor.
 *
 */
typedef struct _VEN_DEF_DESCRIPTOR
{
    U16  DescriptorType;       /* PLDM FW UPDT Descriptor type */
    U16  DescriptorLength;     /* PLDM FW UPDT Descriptor length */
    U8   VendorDefinedDescriptorTitleStringType;
    U8   VendorDefinedDescriptorTitleStringLength;
    char VendorDefinedDescriptorTitleString[PLDM_VDD_TITLE_STR_LEN];
    U16  VendorDefinedDescriptorData;
} VEN_DEF_DESCRIPTOR, *PTR_VEN_DEF_DESCRIPTOR;

/*
 * @brief   PLDM Firmware Update Header FD device ID record
 *
 * @details @ref PLDM_FW_DEV_ID_REC structure for FD's device ID record.
 *
 */
typedef struct _PLDM_FW_DEV_ID_REC
{
    U16            RecordLength;                                                   /* The total length in bytes for this record*/
    U8             DescriptorCount;                                                /*  The number of descriptors included within the RecordDescriptors field for this record*/
    U32            ContCompupdateAfterFail:1;                                      /* If set, the UA shall attempt to update any remaining components after an individual component */
    U32            Reserved:31;                                                    /* Reserved */
    U8             ComponentImageSetVersionStringType;                             /* The type of string used in the ComponentImageSetVersionString field*/
    U8             ComponentImageSetVersionStringLength;                           /* The length, in bytes, of the ComponentImageSetVersionString.*/
    U16            FirmwareDevicePackageDataLength;                                /* The length in bytes of the FirmwareDevicePackageData field*/
    U8             ApplicableComponents;                                           /* Bitmap of which firmware components are applicable to FDs that match this Device Identifier record*/
    U8             ComponentImageSetVersionString[PLDM_MAX_PACKAGE_VER_LEN];       /* Component Image Set version information*/
    RECORD_DESCRIPTOR   InitialDesc;                                               /* Initial descriptors*/
    RECORD_DESCRIPTOR   AdditionalDesc[3];                                         /* Additional descriptor*/
}PLDM_FW_DEV_ID_REC, *PTR_PLDM_FW_DEV_ID_REC;


/*
 * @brief   PLDM Firmware Update Header FD device area
 *
 * @details @ref PLDM_FW_DEV_ID_AREA structure for FD's Device Area.
 *
 */
typedef struct _PLDM_FW_DEV_ID_AREA
{
    U8             DeviceIDRecordCount;                  /* The count of firmware device ID records that are defined within this package */
    PLDM_FW_DEV_ID_REC  FwDevIdRecords;                  /* Contains a record, a set of descriptors, and optional package data for each firmware device */
} PLDM_FW_DEV_ID_AREA, *PTR_PLDM_FW_DEV_ID_AREA;


/*
 * @brief   PLDM Firmware Update Header FD's component information
 *
 * @details @ref PLDM_COMP_IMG_INFO structure for PLDM FD's component info.
 *
 */
typedef struct _PLDM_COMP_IMG_INFO
{
    U16  ComponentClassification;                                  /* Component classification */
    U16  ComponentIdentifier;                                      /* Component Identifier */
    U32  ComponentComparisonStamp;                                 /* Component comparision stamp */
    U16  ForceUpdate:1;                                            /* This bit indicates to the UA that it can request a comparison override */
    U16  UseCompCompareStamp:1;                                    /* This bit indicates to the UA that the ComponentComparisonStamp field should be used */
    U16  Reserved:14;                                              /* Reserved */
    U16  RequestedComponentActivationMethod;                       /* Provides the ability for the firmware update package to request an activation method */
    U32  ComponentLocationOffset;                                  /* Offset in Bytes from byte 0 of the package header to where the component image begins */
    U32  ComponentSize;                                            /* Size in Bytes of the Component image*/
    U8   ComponentVersionStringType;                               /* The type of string used in the ComponentVersionStringField */
    U8   ComponentVersionStringLength;                             /* The length, in bytes, of the ComponentVersionString */
    U8   ComponentVersionString[PLDM_MAX_PACKAGE_VER_LEN];         /* Component version information */
} PLDM_COMP_IMG_INFO, *PTR_PLDM_COMP_IMG_INFO;



/*
 * @brief   PLDM Firmware Update Header DS's Component area
 *
 * @details @ref PLDM_COMP_IMG_INFO structure for FD's component area.
 *
 */
typedef struct _PLDM_COMP_IMG_INFO_AREA
{
    U16            ComponentImageCount;         /* Count of individual separately defined component images contained within this firmware update package */
    PLDM_COMP_IMG_INFO  CompImgInfo[1];         /* Contains details for each component image contained within this firmware update package */
}PLDM_COMP_IMG_INFO_AREA, *PTR_PLDM_COMP_IMG_INFO_AREA;

/*
 * @brief   _PLDM_FW_DOWNSTREAM_DEV_ID_AREA PLDM downstream device ID area
 *
  * @details Downstream devices identifier information
 */
typedef struct _PLDM_FW_DOWNSTREAM_DEV_ID_AREA
{
    U8                   DownstreamDeviceIDRecordCount;     /**< PLDM HDR Downstream device id record count */
} PLDM_FW_DOWNSTREAM_DEV_ID_AREA, *PTR_PLDM_FW_DOWNSTREAM_DEV_ID_AREA;

/*
 * @brief   PLDM Firmware Update Header
 *
 * @details @ref PLDM_FW_PKG_HDR structure for Header.
 *
 */
typedef struct _PLDM_FW_PKG_HDR
{
    PLDM_PGK_HDR_INFO       PkgHdrinfo;             /* Package Header information*/
    PLDM_FW_DEV_ID_AREA     FwDevIdentArea;         /* Firmware device idetification area*/
    PLDM_FW_DOWNSTREAM_DEV_ID_AREA FwDownStreamDevIdArea; /* Downstream device identification area */
    PLDM_COMP_IMG_INFO_AREA CompImageInfoArea;      /* Component Image information area*/
    U32                PackageHeaderChecksum;       /* Package Header Checksum*/
} PLDM_FW_PKG_HDR, *PTR_PLDM_FW_PKG_HDR;

#pragma pack()

 /* Firmware header/signature */
static uint8 pldmHdrId_v1p0[PLDM_FW_HEADER_LEN] =
        {0xF0, 0x18, 0x87, 0x8C, 0xCB, 0x7D, 0x49, 0x43, 0x98, 0x00, 0xA0, 0x2F, 0x05, 0x9A, 0xCA, 0x02};
static uint8 pldmHdrId_v1p1[PLDM_FW_HEADER_LEN] =
        {0x12, 0x44, 0xD2, 0x64, 0x8D, 0x7D, 0x47, 0x18, 0xA0, 0x30, 0xFC, 0x8A, 0x56, 0x58, 0x7D, 0x5A};

/* The lookup table used for CRC is pre-filled here
 * To see how this table was filled - please see the
 * sample code below
 *
 * //CRC-32 Polynomial
 * #define POLYNOMIAL 0xEDB88320
 *
 * // Function to generate the CRC-32 Lookup Table
 * void generate_crc32_table() {
 *    for (uint32_t i = 0; i < CRC32_LOOKUP_TABLE_SIZE; i++) {
 *       uint32_t crc = i;
 *       for (int j = 0; j < 8; j++) {
 *           // Perform bitwise XOR and right shift operations based on the polynomial
 *           crc = (crc & 1) ? (crc >> 1) ^ POLYNOMIAL : crc >> 1;
 *       }
 *       // Store the computed CRC value in the lookup table
 *       sCrcTab[i] = crc;
 *   }
 * }
 */

static unsigned int sCrcTab[CRC32_LOOKUP_TABLE_SIZE] = {
        0x00000000,0x77073096,0xee0e612c,0x990951ba,
        0x076dc419,0x706af48f,0xe963a535,0x9e6495a3,
        0x0edb8832,0x79dcb8a4,0xe0d5e91e,0x97d2d988,
        0x09b64c2b,0x7eb17cbd,0xe7b82d07,0x90bf1d91,
        0x1db71064,0x6ab020f2,0xf3b97148,0x84be41de,
        0x1adad47d,0x6ddde4eb,0xf4d4b551,0x83d385c7,
        0x136c9856,0x646ba8c0,0xfd62f97a,0x8a65c9ec,
        0x14015c4f,0x63066cd9,0xfa0f3d63,0x8d080df5,
        0x3b6e20c8,0x4c69105e,0xd56041e4,0xa2677172,
        0x3c03e4d1,0x4b04d447,0xd20d85fd,0xa50ab56b,
        0x35b5a8fa,0x42b2986c,0xdbbbc9d6,0xacbcf940,
        0x32d86ce3,0x45df5c75,0xdcd60dcf,0xabd13d59,
        0x26d930ac,0x51de003a,0xc8d75180,0xbfd06116,
        0x21b4f4b5,0x56b3c423,0xcfba9599,0xb8bda50f,
        0x2802b89e,0x5f058808,0xc60cd9b2,0xb10be924,
        0x2f6f7c87,0x58684c11,0xc1611dab,0xb6662d3d,
        0x76dc4190,0x01db7106,0x98d220bc,0xefd5102a,
        0x71b18589,0x06b6b51f,0x9fbfe4a5,0xe8b8d433,
        0x7807c9a2,0x0f00f934,0x9609a88e,0xe10e9818,
        0x7f6a0dbb,0x086d3d2d,0x91646c97,0xe6635c01,
        0x6b6b51f4,0x1c6c6162,0x856530d8,0xf262004e,
        0x6c0695ed,0x1b01a57b,0x8208f4c1,0xf50fc457,
        0x65b0d9c6,0x12b7e950,0x8bbeb8ea,0xfcb9887c,
        0x62dd1ddf,0x15da2d49,0x8cd37cf3,0xfbd44c65,
        0x4db26158,0x3ab551ce,0xa3bc0074,0xd4bb30e2,
        0x4adfa541,0x3dd895d7,0xa4d1c46d,0xd3d6f4fb,
        0x4369e96a,0x346ed9fc,0xad678846,0xda60b8d0,
        0x44042d73,0x33031de5,0xaa0a4c5f,0xdd0d7cc9,
        0x5005713c,0x270241aa,0xbe0b1010,0xc90c2086,
        0x5768b525,0x206f85b3,0xb966d409,0xce61e49f,
        0x5edef90e,0x29d9c998,0xb0d09822,0xc7d7a8b4,
        0x59b33d17,0x2eb40d81,0xb7bd5c3b,0xc0ba6cad,
        0xedb88320,0x9abfb3b6,0x03b6e20c,0x74b1d29a,
        0xead54739,0x9dd277af,0x04db2615,0x73dc1683,
        0xe3630b12,0x94643b84,0x0d6d6a3e,0x7a6a5aa8,
        0xe40ecf0b,0x9309ff9d,0x0a00ae27,0x7d079eb1,
        0xf00f9344,0x8708a3d2,0x1e01f268,0x6906c2fe,
        0xf762575d,0x806567cb,0x196c3671,0x6e6b06e7,
        0xfed41b76,0x89d32be0,0x10da7a5a,0x67dd4acc,
        0xf9b9df6f,0x8ebeeff9,0x17b7be43,0x60b08ed5,
        0xd6d6a3e8,0xa1d1937e,0x38d8c2c4,0x4fdff252,
        0xd1bb67f1,0xa6bc5767,0x3fb506dd,0x48b2364b,
        0xd80d2bda,0xaf0a1b4c,0x36034af6,0x41047a60,
        0xdf60efc3,0xa867df55,0x316e8eef,0x4669be79,
        0xcb61b38c,0xbc66831a,0x256fd2a0,0x5268e236,
        0xcc0c7795,0xbb0b4703,0x220216b9,0x5505262f,
        0xc5ba3bbe,0xb2bd0b28,0x2bb45a92,0x5cb36a04,
        0xc2d7ffa7,0xb5d0cf31,0x2cd99e8b,0x5bdeae1d,
        0x9b64c2b0,0xec63f226,0x756aa39c,0x026d930a,
        0x9c0906a9,0xeb0e363f,0x72076785,0x05005713,
        0x95bf4a82,0xe2b87a14,0x7bb12bae,0x0cb61b38,
        0x92d28e9b,0xe5d5be0d,0x7cdcefb7,0x0bdbdf21,
        0x86d3d2d4,0xf1d4e242,0x68ddb3f8,0x1fda836e,
        0x81be16cd,0xf6b9265b,0x6fb077e1,0x18b74777,
        0x88085ae6,0xff0f6a70,0x66063bca,0x11010b5c,
        0x8f659eff,0xf862ae69,0x616bffd3,0x166ccf45,
        0xa00ae278,0xd70dd2ee,0x4e048354,0x3903b3c2,
        0xa7672661,0xd06016f7,0x4969474d,0x3e6e77db,
        0xaed16a4a,0xd9d65adc,0x40df0b66,0x37d83bf0,
        0xa9bcae53,0xdebb9ec5,0x47b2cf7f,0x30b5ffe9,
        0xbdbdf21c,0xcabac28a,0x53b39330,0x24b4a3a6,
        0xbad03605,0xcdd70693,0x54de5729,0x23d967bf,
        0xb3667a2e,0xc4614ab8,0x5d681b02,0x2a6f2b94,
        0xb40bbe37,0xc30c8ea1,0x5a05df1b,0x2d02ef8d,
};

/**
 *
 * @Name:  StringtoHex()
 *
 * @Description    Converts input parameter of String to Hexadecimal value.
 *
 * @param string Input parameter which is string
 *
 * @return     0 if not a valid value is found
 * @return     Hex number
 *
 *************************************************************************************************/
int StringtoHex(const char *string)
{
    int val = 0;

    if(*string == '0' && (*(string+1) == 'x' ||*(string+1) == 'X'))
        string += 2;
    while(*string) {
        if (*string >= '0' && *string <= '9') {
            val = val * 16 + (*string - '0');
            string++;
        } else if (*string >= 'A' && *string <= 'F') {
            val = val * 16 + (*string - 55);
            string++;
        } else if (*string >= 'a' && *string <= 'f') {
            val = val * 16 + (*string - 87);
            string++;
        } else {
            val = 4;
            break;
        }
    }
    return val;
}


/**
 *
 * @Name:  getFwBuildTime()
 *
 * @Description    Retrieves firmware build time
 *
 * @param[out] PtrTime is the pointer to PLDM UTC time structure filled with firmware build time
 *
 * @return     void
 *
 ********************************************************************************/
void getFwBuildTime(UTC_TIME *PtrTime)
{
    time_t        rawTime;
    struct tm     *timeInfo;

    time(&rawTime);
    timeInfo = (struct tm *)localtime(&rawTime);

    PtrTime->Month = timeInfo->tm_mon + 1;
    PtrTime->Day = timeInfo->tm_mday;
    PtrTime->Year = 1900+timeInfo->tm_year;
    PtrTime->Hour = timeInfo->tm_hour;
    PtrTime->Minute = timeInfo->tm_min;
    PtrTime->Seconds = timeInfo->tm_sec;
    memset(PtrTime->MicroSecond, 0, 3);
    PtrTime->UTCResolution = UTC_UNSPECIFIED;
    PtrTime->TimeResolution = TR_SECOND;
    return;
}


/**
 * @Name:                 getVersionInfo()
 *
 * @Description:          This function reads the firmware package version from
 *                        firmware binary file and returns package version string
 *
 * @param PtrPkgVersion   Pointer to firmware package version string.
 * @param PtrVerSize      Pointer to size of firmware package version string.
 * @param PtrVerFile      Pointer to input firmware file name string which has version info.
 *
 * @return void
 *
 *****************************************************************************/
void getVersionInfo(U8 *PtrPkgVersion, U16 * PtrVerSize, char * PtrVerFile)
{
    U8 ptrLine[MAX_LINE_SIZE_VER_FILE];
    U8 *ptrSubParseString = NULL;
    FILE *ptrFile;
    U8 dbgverRdVar = 0;
    U8 dbgTmpStr[10] = "Based";/* Debug firmware has string "Based On" then firmware version */
    U8 verInfoFound = 0;

    //Open config file
    ptrFile = fopen((char *)PtrVerFile,"r");
    if ( ptrFile == NULL )
    {
        ERR_EXIT_USAGE(1, "\nPldmGenTool: Failed to Open input firmware file (%s)\n", PtrVerFile);
    }
    else
    {
        while ( fscanf(ptrFile,"%s", ptrLine) == 1)
        {
            /* Until dbgverRdVar is 0, that means it is not identified if input firmware file is debug or release firmware */
            if(dbgverRdVar == 0)
            {
                /* Check for release firmware version string*/
                ptrSubParseString = (U8 *)strstr((char *)ptrLine, "PCI");
                if(ptrSubParseString != NULL)
                {
                    ptrSubParseString = (U8 *)strstr( (char *)ptrSubParseString, "-");
                    strcpy((char *)PtrPkgVersion, (const char *)&ptrSubParseString[1]);
                    *PtrVerSize = (strlen((char *)ptrSubParseString)-1);
                    verInfoFound = PLDM_TRUE;
                    break;
                }
            }

             /* Check for debug firmware version string*/
             ptrSubParseString = (U8 *)strstr((char *)ptrLine, (char *)dbgTmpStr);
             if(ptrSubParseString != NULL)
             {
                /* Got string "Based" available in debug firmware
                 * Debug firmware has string "Based On" then firmware version
                 */
                dbgverRdVar++;
                if(dbgverRdVar == 1)
                {
                    strcpy((char *)dbgTmpStr,"on");
                }
                continue;
            }
            /* Got both the string for debug firmware, hence copy firmware version string and string size*/
            if(dbgverRdVar == 2)
            {
                strcpy((char *)PtrPkgVersion, (const char *)ptrLine);
                *PtrVerSize = (strlen((char *)ptrLine));
                verInfoFound = PLDM_TRUE;
                break;
            }

        }
        fclose(ptrFile);
        if (verInfoFound != PLDM_TRUE)
        {
            ERR_EXIT(1, "\nPldmGenTool: Unable to get Version information from firmware binary (%s)\n", PtrVerFile);
        }
    }
    return;
}


/**
 * @Name:                 getSubsystemInfo()
 *
 * @Description:          This function reads the subsystem vendor id and device id
 *                        information from configuration file.
 *
 * @param PtrSubDevId     Pointer for holding retreived Subsystem device Id.
 * @param PtrSubVenId     Pointer for holding retreived Subsystem vendor Id.
 * @param PtrConfigFile   Pointer to input configuration file name string which has subsystem info.
 *
 * @return void
 *
 *****************************************************************************/
void getSubsystemInfo(U16 *PtrSubDevId, U16 * PtrSubVenId, char *PtrConfigFile)
{
    U8 ptrLine[MAX_LINE_SIZE_CNF_FILE];
    char *ptrSubParseString = NULL;
    FILE *ptrFile;
    U8 subVenIdFound = 0, subDevIdFound = 0;

    //Open config file
    ptrFile = fopen((char *)PtrConfigFile,"r");
    if ( ptrFile == NULL )
    {
        ERR_EXIT_USAGE(1, "\nPldmGenTool: Failed to Open Configuration Xml file (%s)\n", PtrConfigFile);
    }
    else
    {
        /* Parse through configuration file to find subsystem Ids */
        while ( fscanf(ptrFile,"%s", ptrLine) == 1)
        {
            /* Check for Subsystem device Id information */
            ptrSubParseString = (char *)strstr((char *)ptrLine, "<OemSubVenID>");
            if(ptrSubParseString != NULL)
            {
                /* Found subsystem vendor id entry, retrieve info */
                ptrSubParseString = (char *)strstr( ptrSubParseString, ">");
                ptrSubParseString = (char *)strtok( ptrSubParseString, "<");
                *PtrSubVenId = (U16)strtol(&ptrSubParseString[1], NULL, 16);/* 16 is Base(Hex)*/
                subVenIdFound = PLDM_TRUE;
            }

            /* Check for Subsystem device Id information */
            ptrSubParseString = (char*)strstr((char *)ptrLine, "<OemSubDevID>");
            if(ptrSubParseString != NULL)
            {
                /* Found subsystem device id entry, retrieve info */
                ptrSubParseString = (char *)strstr( ptrSubParseString, ">");
                ptrSubParseString = (char *)strtok( ptrSubParseString, "<");
                *PtrSubDevId = (U16)strtol(&ptrSubParseString[1], NULL, 16);/* 16 is Base(Hex)*/
                subDevIdFound = PLDM_TRUE;
            }
        }
        fclose(ptrFile);
        if (subVenIdFound != PLDM_TRUE)
        {
            ERR_EXIT(1, "\nPldmGenTool: Unable to find Subsystem Vendor Id in Config file (%s)\n", PtrConfigFile);
        }
        if (subDevIdFound != PLDM_TRUE)
        {
            ERR_EXIT(1, "\nPldmGenTool: Unable to find Subsystem Device Id in Config file (%s)\n", PtrConfigFile);
        }
    }
    return;
}


/**
 * @Name:                         getChipIdFromLaneCount()
 *
 * @Description:                  This function returns the chip id from given
 *                                encoded lane count
 *
 * @param[in]   EncodedLaneCount  Encoded lane count
 *
 * @return U32                    Chip id for given encoded lane count
 *
 *****************************************************************************/
U32 getChipIdFromLaneCount(U32 EncodedLaneCount)
{
    U32 numMappings = 0;
    U32 idx = 0;

    /* Define the mapping between the encoded lanes and chip id */
    U32 mapping[][2] =
    {
        {0, 0x0144},
        {1, 0x0136},
        {2, 0x0104},
        {3, 0x0088},
        {4, 0x0072},
        {5, 0x0048}
    };

    numMappings = sizeof(mapping) / sizeof(mapping[0]);

    /* Search for the encoded lanes in the mapping array */
    for (; idx < numMappings; idx++)
    {
        if (mapping[idx][0] == EncodedLaneCount)
        {
            return mapping[idx][1];
        }
    }

    /* If encoded lane count is not found in mapping array,
     * print error and exit
     */
    ERR_EXIT(1, "\nPldmGenTool: EncodedLaneCount = %d is invalid\n",
        EncodedLaneCount);
}

/**
 * @Name:                   getChipId()
 *
 * @Description:            This function reads the chip id from SBR file.
 *
 * @param[out]  PtrChipId   Pointer for holding retreived chip id
 * @param[in]   PtrSbrFile  Pointer to input SBR file name
 *
 * @return void
 *
 *****************************************************************************/
void getChipId(U16 *PtrChipId, char *PtrSbrFile)
{
    U8 ptrLine[MAX_LINE_SIZE_CNF_FILE];
    char *ptrSubParseString = NULL;
    FILE *ptrFile;
    U8 chipIdFound = 0;
    U16 encodeLaneCount = 0;
    U32 sbrVersion = 0;

    /* Open SBR file */
    ptrFile = fopen((char *)PtrSbrFile,"r");
    if ( ptrFile == NULL )
    {
        ERR_EXIT_USAGE(1, "\nPldmGenTool: Failed to Open SBR Xml file (%s)\n", PtrSbrFile);
    }
    else
    {
        /* Parse through SBR file to find SBR version
         * Bit 27:24 of SBR version contains the number of lanes.
         * The number of lanes value represents the chip id
         */
        while (fscanf(ptrFile,"%s", ptrLine) == 1)
        {
            /* Check for SBR Version */
            ptrSubParseString = (char *)strstr((char *)ptrLine, "<sbrVersion>");
            if (ptrSubParseString != NULL)
            {
                /* Found SBR version entry, now get the SBR Version value */
                ptrSubParseString = (char *)strstr( ptrSubParseString, ">");
                ptrSubParseString = (char *)strtok( ptrSubParseString, "<");
                sbrVersion = (U32)strtol(&ptrSubParseString[1], NULL, 16);/* 16 is Base(Hex)*/
                /* Shift right by 24 bits and mask with 0xF to extract Bit 24:27 */
                encodeLaneCount = (sbrVersion >> 24) & 0xF;
                *PtrChipId = (U16)getChipIdFromLaneCount(encodeLaneCount);
                chipIdFound = PLDM_TRUE;
            }
        }
        fclose(ptrFile);
        if (chipIdFound != PLDM_TRUE)
        {
            ERR_EXIT(1, "\nPldmGenTool: Unable to find chip Id in SBR file (%s)\n", PtrSbrFile);
        }
    }
}


/**
 * @Name:    addPldmHdrToImg()
 *
 * @Description:    This function appends the PLDM header to the
 *                  concatenated image.
 *
 * @param PtrInpImgFile -    Pointer to concatenated image.
 * @param PtrOutImgFile -    Pointer to Output PLDM Firmware image file.
 * @param PtrHdrBuff -      Pointer to the header of the buffer.
 * @param SizeBuff -        Size of the buffer to be created.
 *
 * @return U8           1:  Failed
 *                      0:  Success
 *
 *
 *****************************************************************************/
U8 addPldmHdrToImg(U8 *PtrInpImgFile, U8 *PtrOutImgFile, U8 *PtrHdrBuff, U32 SizeBuff)
{
    U8            *ptrBuff;
    S8            retStatus = 0;
    U32           len = BUFF_SIZE;
    S32           fLoop;
    S32           rBytes;
    S32           wBytes;
    FILE          *fp = NULL;
    FILE          *fwFp = NULL;

    /* open output image file (upd file)*/
    fp = fopen((const char *)PtrOutImgFile, "wb");
    if ( fp == 0 )
    {
        printf("Failed to open Output file = %s\n", PtrOutImgFile);
        return 1;
    }

    /* Firmware image file (fw bin file) */
    fwFp = fopen((const char *)PtrInpImgFile, "rb+");
    if ( fwFp == 0 )
    {
        printf("Failed to open Input file = %s\n", PtrInpImgFile);
        fclose(fp);
        return 1;
    }

    /* Get the file size */
    fseek(fwFp,0, SEEK_END);
    fLoop = ftell(fwFp);
    fseek(fwFp,0, SEEK_SET);

    if( retStatus == 0 )
    {
        ptrBuff = (U8 *)malloc(BUFF_SIZE);
        if( ptrBuff == NULL )
        {
            printf("Error: Malloc failed\n");
            retStatus = 1;
        }
        else
        {
            /* Write the PLDM header to the output file */
            if (fwrite(PtrHdrBuff, 1, SizeBuff, fp) != SizeBuff)
            {
                printf("Error: Unable to write\n");
                retStatus = 1;
            }
            else
            {
                /* Reading the input Concatenated image and appending it to the header */

                while( fLoop > 0 )
                {
                    rBytes = fread(ptrBuff, 1, len, fwFp);
                    if (rBytes != len)
                    {
                        printf("Error: Unable to read %s\n",
                              (const char * )PtrInpImgFile);
                        retStatus = 1;
                        break;
                    }

                    wBytes = fwrite(ptrBuff, 1, rBytes, fp);
                    if (rBytes != wBytes)
                    {
                        printf("Error: Unable to write %s\n",PtrOutImgFile);
                        retStatus = 1;
                        break;
                    }

                    if( wBytes != rBytes )
                    {
                        printf("Error unable to write required number of bytes\n");
                        printf("Written bytes are:%d\n",wBytes);
                        printf("Read bytes are:%d\n",rBytes);
                        retStatus = 1;
                        break;
                    }
                    fLoop -= rBytes;
                    if( fLoop < BUFF_SIZE )
                    {
                        len = fLoop;
                    }
                }
                if( !retStatus )
                {
                    printf("PLDM FW image generated successfully (%s)\n", PtrOutImgFile);
                }
            }
            free(ptrBuff);
        }
    }

    fclose(fp);
    fclose(fwFp);
    return retStatus;
}


/**
 * @brief      This function generates a 32-bit CRC
 *
 * @param[in]  PtrBuff  Pointer to a buffer of 8-bit data slices
 * @param[in]  Len      Length in bytes of the buffer
 * @param[in]  Crc      Starting CRC to calculate the CRC
 *
 * @return     Generate the CRC value
 */
U32 genPldmCrc32( void *PtrBuff, unsigned Len, unsigned Crc )
{
    U8* p = PtrBuff;
    while( Len-- )
    {
        Crc = ( Crc>>8 ) ^ sCrcTab[ (Crc^*p++) & 0xFF ];
    }
    return Crc ^ PLDM_HDR_STARTING_CRC_VALUE;
}

/*
 * displayPldmHdr,
 * displayIniRecipe,
 * genPldmPkgPerIni,
 * are defined in this source file
 */
#include "genPldmPkgWithRecipe.c"

int main(int argc, char *argv[])
{
    char                 *outputfile = NULL;
    char                 *inputfile = NULL;
    char                 *configfile = NULL;
    char                 *sbrfile = NULL;
    char                 *pldmfile = NULL;
    char                 *inifile = NULL;
    PLDM_FW_PKG_HDR      pldmFwPkgHdr;
    char                 pkgVersion[PLDM_MAX_PACKAGE_VER_LEN];
    UTC_TIME             time;
    uint16               verSize = 0, idx = 0;
    uint16               pciSubsystemId = 0;
    uint16               pciSubsystemVendorId = 0;
    FILE                 *fwFp = NULL;
    S32                  fSize;

    /* file parse/display mode or help menu */
    if (argc == 2)
    {
        /* parse/display (the PLDM hdr of) PLDM pkg file */
        if (!strncmp(argv[1], "-p=", 3))     /* PLDM pkg file */
        {
            pldmfile = argv[1] + 3;
            if (pldmfile == NULL)
                ERR_EXIT(1,"PldmGenTool: NULL PLDM pkg filename (%s)\n", pldmfile);

            displayPldmHdr(pldmfile);
            return(0);
        }

        /* parse/display ini recipe file */
        if (!strncmp(argv[1], "-i=", 3))     /* .ini recipe file */
        {
            inifile = argv[1] + 3;
            if (inifile == NULL)
                ERR_EXIT(1,"PldmGenTool: NULL ini filename (%s)\n", inifile);

            displayIniRecipe(inifile);
            return(0);
        }

        if (!strncmp(argv[1], "-h", 2) || !strncmp(argv[1], "help", 4))
        {
            printf("%s", USAGE);
            return(0);
        }

        ERR_EXIT(1, "PldmGenTool: Invalid option \"%s\"\n", argv[1]);
    }

    /* PLDM pkg generation ini mode */
    if (argc == 3)
    {
        /* Retrieve input parameters */
        for (idx  =1; idx  <argc; idx++)
        {
            if (argv[idx][0] == '-') {
                if (!strncmp(argv[idx], "-i=", 3))     /* .ini recipe file */
                {
                    inifile = argv[idx] + 3;
                }
                else if (!strncmp(argv[idx], "-f=",3)) /* Output file. */
                {
                    outputfile = argv[idx] + 3;
                }
                else
                {
                    ERR_EXIT(1, "PldmGenTool: Invalid option \"%s\"\n", argv[idx]);
                }
            }
        }

        if (inifile == NULL)
            ERR_EXIT(1,"PldmGenTool: NULL ini filename (%s)\n", inifile);
        else if (outputfile == NULL)
            ERR_EXIT(1,"PldmGenTool: NULL output filename (%s)\n", outputfile);
        else
        {
            /* Generate PLDM pkg according to a .ini recipe file */
            genPldmPkgPerIni(inifile, outputfile);
            return(0);
        }
    }

    /* PLDM pkg generation cli mode */

    /* Ensure there are right numbers of input parameters*/
    if ((argc < MIN_NUM_INPUT_PARAMETER) || (argc > MAX_NUM_INPUT_PARAMETER))
    {
        ERR_EXIT_USAGE(1, "PldmGenTool: Invalid number of input parameters(=%d)\n", (argc-1));
    }

    /* Retrieve input parameters */
    for (idx=2; idx<argc; idx++)
    {
        if (argv[idx][0] == '-') {
            if (!strncmp(argv[idx],"-m=",3))                /* Configuration file. */
            {
                configfile = argv[idx]+3;
            }
            else if (!strncmp(argv[idx],"-s=",3))           /* SBR file. */
            {
                sbrfile = argv[idx]+3;
            }
            else if (!strncmp(argv[idx],"-f=",3))          /* Output file. */
            {
                outputfile = argv[idx]+3;
            }
            else
            {
                ERR_EXIT(1, "PldmGenTool: Invalid option \"%s\"\n", argv[idx]);
            }
        }
    }

    if (outputfile == NULL)
    {
        ERR_EXIT(1,"PldmGenTool: NULL Output filename (OutputPldmFirmwareFile = %s)\n",outputfile);
    }

    /* Atlas Firmware bin file */
    inputfile = argv[1];

    memset(&pldmFwPkgHdr, 0, sizeof(PLDM_FW_PKG_HDR));

    if (inputfile != NULL)
    {
        /* Pull Firmware version from firmware file */
        getVersionInfo((U8 *)pkgVersion, &verSize, inputfile);
    }
    else
    {
        ERR_EXIT(1, "PldmGenTool: NULL Input Filename (inputFirmwareFile = %s)\n",inputfile);
    }

    if (configfile != NULL)
    {
        /* Get pciSubsystemIds from config file */
        getSubsystemInfo(&pciSubsystemId, &pciSubsystemVendorId, configfile);

        /* If either ID is invalid, ignore both and use default values
         * The default value for PCIe subsystem vendor id is 0x1000
         * The default value for PCIe subsystem id is the chip id
         * This value is present in the SBR XML file. If the SBR file is
         * not provided, we use the default chip id 0x0144 ( i.e lane count
         * encoded in hex format)
         */
        if ((pciSubsystemId == 0) || (pciSubsystemVendorId == 0))
        {
            pciSubsystemVendorId = PCI_VENDOR_ID;
            if (sbrfile != NULL)
            {
                getChipId(&pciSubsystemId, sbrfile);
            }
            else
            {
                pciSubsystemId = DEFAULT_CHIP_ID;
            }
        }
    }
    else
    {
        ERR_EXIT(1, "PldmGenTool: NULL Configuration Filename (configFileXml = %s)\n",configfile);
    }

    memset(&time, 0, sizeof(time));
    getFwBuildTime(&time);

    /* Fill PLDM Header info for Atlas */
    memcpy(&pldmFwPkgHdr.PkgHdrinfo.PackageHeaderIdentifier, pldmHdrId_v1p1, PLDM_FW_HEADER_LEN);
    pldmFwPkgHdr.PkgHdrinfo.PackageHeaderFormatRevision = 0x02;
    pldmFwPkgHdr.PkgHdrinfo.PackageHeaderSize = sizeof(pldmFwPkgHdr);
    memcpy((void *)&pldmFwPkgHdr.PkgHdrinfo.PackageReleaseDateTime, (const void *)&time, sizeof(UTC_TIME));

    pldmFwPkgHdr.PkgHdrinfo.ComponentBitmapBitLength = 8; /* bit size of ApplicableComponents */
    pldmFwPkgHdr.PkgHdrinfo.PackageVersionStringType = PLDM_STR_ASCII;
    pldmFwPkgHdr.PkgHdrinfo.PackageVersionStringLength = PLDM_MAX_PACKAGE_VER_LEN;
    strncpy((char *)pldmFwPkgHdr.PkgHdrinfo.PackageVersionString, pkgVersion, verSize);

    pldmFwPkgHdr.FwDevIdentArea.DeviceIDRecordCount = 1;
    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.RecordLength = sizeof(pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords);
    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.DescriptorCount = 4;
    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.ContCompupdateAfterFail = 1;
    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.ComponentImageSetVersionStringType = PLDM_STR_ASCII;
    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.ComponentImageSetVersionStringLength = PLDM_MAX_PACKAGE_VER_LEN;
    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.FirmwareDevicePackageDataLength = 0;
    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.ApplicableComponents = 1; //(as there is only one component supported)
    strncpy((char *)pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.ComponentImageSetVersionString, (char *)pkgVersion, verSize);

    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.InitialDesc.DescriptorData = PCI_VENDOR_ID;
    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.InitialDesc.DescriptorLength = 2;
    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.InitialDesc.DescriptorType = PLDM_PCI_VENDOR_ID;
    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.AdditionalDesc[0].DescriptorType = PLDM_PCI_DEVICE_ID;
    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.AdditionalDesc[0].DescriptorLength = 2;
    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.AdditionalDesc[0].DescriptorData = PCI_DEV_ID;
    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.AdditionalDesc[1].DescriptorType = PLDM_PCI_SUBSYSTEM_DEVICE_ID;
    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.AdditionalDesc[1].DescriptorLength = 2;
    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.AdditionalDesc[1].DescriptorData = pciSubsystemId;
    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.AdditionalDesc[2].DescriptorType = PLDM_PCI_SUBSYSTEM_VENDOR_ID;
    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.AdditionalDesc[2].DescriptorLength = 2;
    pldmFwPkgHdr.FwDevIdentArea.FwDevIdRecords.AdditionalDesc[2].DescriptorData = pciSubsystemVendorId;
    pldmFwPkgHdr.FwDownStreamDevIdArea.DownstreamDeviceIDRecordCount = 0;
    pldmFwPkgHdr.CompImageInfoArea.ComponentImageCount = MAX_PLDM_COMPONENTS;
    pldmFwPkgHdr.CompImageInfoArea.CompImgInfo[0].ComponentClassification = PLDM_COMP_CLASSI_SW_BUNDLE;
    pldmFwPkgHdr.CompImageInfoArea.CompImgInfo[0].ComponentIdentifier = PLDM_COMP_IDENT;
    pldmFwPkgHdr.CompImageInfoArea.CompImgInfo[0].ComponentComparisonStamp = PLDM_COMP_CMP_STAMP_UNUSED;
    pldmFwPkgHdr.CompImageInfoArea.CompImgInfo[0].ForceUpdate = PLDM_TRUE;
    pldmFwPkgHdr.CompImageInfoArea.CompImgInfo[0].UseCompCompareStamp = 0;
    pldmFwPkgHdr.CompImageInfoArea.CompImgInfo[0].RequestedComponentActivationMethod =
        PLDM_AM_SYSTEM_REBOOT | PLDM_AM_DC_POWER_CYCLE | PLDM_AM_AC_POWER_CYCLE;
    pldmFwPkgHdr.CompImageInfoArea.CompImgInfo[0].ComponentLocationOffset = sizeof(pldmFwPkgHdr);

    /* Get the file size only */
    fwFp = fopen((const char *)inputfile, "rb+");
    if ( fwFp == 0 )
    {
        ERR_EXIT_USAGE(1, "PldmGenTool: Failed to Open input firmware file(=%s)\n", inputfile);
    }
    else
    {
        fseek(fwFp, 0, SEEK_END);
        fSize = ftell(fwFp);
        fseek(fwFp, 0, SEEK_SET);
        fclose(fwFp);
    }

    pldmFwPkgHdr.CompImageInfoArea.CompImgInfo[0].ComponentSize = fSize;
    pldmFwPkgHdr.CompImageInfoArea.CompImgInfo[0].ComponentVersionStringType = PLDM_STR_ASCII;
    pldmFwPkgHdr.CompImageInfoArea.CompImgInfo[0].ComponentVersionStringLength = PLDM_MAX_PACKAGE_VER_LEN;
    strncpy((char *)pldmFwPkgHdr.CompImageInfoArea.CompImgInfo[0].ComponentVersionString, (char *)pkgVersion, verSize);
	pldmFwPkgHdr.PackageHeaderChecksum = genPldmCrc32(
        (void*)(&pldmFwPkgHdr),
        (pldmFwPkgHdr.PkgHdrinfo.PackageHeaderSize - PLDM_HDR_CHECKSUM_SIZE),
        PLDM_HDR_STARTING_CRC_VALUE );

    /* Start adding PLDM header to firmware image */
    if (addPldmHdrToImg((U8 *)inputfile, (U8 *)outputfile, (U8 *)(&pldmFwPkgHdr), sizeof(pldmFwPkgHdr)))
    {
        printf("PldmGenTool: Failed to add PLDM header in Firmware Image file (Input) !!! \n");
    }
    return(0);
}
