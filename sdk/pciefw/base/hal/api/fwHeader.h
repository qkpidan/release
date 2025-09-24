/***************************************************************************
 *                                                                         *
 *  (c) 2008-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  fwHeader.h
 *          Title:  Firmware Header
 *     Programmer:  Rajesh Bhakta
 *  Creation Date:  May 16, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  03/29/24  KB    DCSG01652496: Add checksum and update flash table revision
 *  08/14/23  JA    DCSG01545671: CSET DCSG01519002: Add macro for max supported
 *                                size of HW SBR table
 *  10/14/22  JA    DCSG01335158: Added HEADER_FLAGS to indicate whether the image
 *                                supports SMM format or not
 *  11/17/22  AD    DCSG01360670: Add SBR offset of Authorization, HW diagnostic
 *                                and MCPU control configuration
 *  10/25/22  KD    DCSG01335436: LLC enablement, LLC SBR signature definition
 *  10/21/22  JA    DCSG01335161: Add defines for SMM and Main FW Image type
 *  03/28/22  ASV   DCSG01214199: Adding ID SPECIFIC DATA value for MFG Signature.
 *  05/05/22  AD    DCSG01136178: Add SBR offset of HW debug port configuration
 *  03/30/22  LT    DCSG01020820: Add SecureVersion field at FW header
 *  03/06/22  ASV   DCSG01111165: Secure Boot: Configuration Image Signing Support
 *  09/03/21  CA    DCSG01012691: Added last image signature definition.
 *  07/20/21  CA    DCSG00999809 : Adding efuse 384, RSA 3K support
 *  05/12/21  CA    DCSG00941021: Added FW SBR table defines
 *  03/10/21  CA    DCSG00925246: Add new header signatures required for Atlas2 A0 and B0
 *  11/12/20  VP    DCSG00324014: Update SBR structures for Atlas2 changes
 *  12/05/19  KF    PEXSW-1548: Allocate region for Unit Data
 *  10/30/19  PS    PEXSW-1438: Add expansion ROM header definitions
 *  05/25/19  KF    PEXSW-1202: Add Doxygen descriptions
 *  03/05/19  KF    PEXSW-934: Add KeyUpdate define
 *  03/05/18  VP    SCGCQ01319529: Name the reserved fields in SBR_HEADER
 *  01/11/18  BP    SCGCQ01488564: Added FW identifier to FW_HEADER.
 *  07/18/17  BH    SCGCQ01374695: Added SBR image type and status, changed
 *                  defines and structure for image that used to contain SBR.
 *  02/01/17  BH    SCGCQ01255690: Modified FW_HEADER and CHAINED_HEADER
 *                  structures, added new type and structure for status image,
 *                  and removed BOOTLOADER_HEADER
 *  12/16/16  BH    SCGCQ01218680: Added image type for secure boot support
 *  09/19/16  BH    SCGCQ01185364: Updated for Atlas SBR.
 *  09/01/16  BH    SCGCQ01040954: Added structure for bootloader header
 *                  and defines for checksum seed.
 *  08/29/16  BP    SCGCQ01170352: Updated Doxygen for Atlas
 *  06/28/16  BP    SCGCQ01040178: Clarified comments regarding header length.
 *  02/04/16  KAM   SCGCQ01024657: Updated to support the new firmware payload
 *                  model.
 *  02/24/15  KAM   Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file is the 'PCI4ARM' Firmware Header File.
 *
 * @note The definitions in this file should be in sync with the definitions
 *       in smmFwHeader.h
 *
 *-------------------------------------------------------------------------
 */

#ifndef _FW_HEADER_H
#define _FW_HEADER_H

/** @addtogroup fwHeader Firmware Header
 *
 *  Defines Firmware Header information
 *
 *  @{ */


/** Maximum number of flash region supported */
#define FW_MAX_NUM_OF_FLASH_REGIONS 12

/** Structure for firmware version.*/
typedef struct _FW_VERSION_STRUCT
{
    /** Developement version. */
    U8                      Dev;                        /* 00h */
    /** Unit version. */
    U8                      Unit;                       /* 01h */
    /** Minor version. */
    U8                      Minor;                      /* 02h */
    /** Major version. */
    U8                      Major;                      /* 03h */
} FW_VERSION_STRUCT;

/** Dword or structured access to firmware version.*/
typedef union _FW_VERSION
{
    /** Structured access to firmware version. */
    FW_VERSION_STRUCT   Struct;
    /** Word access to firmware version. */
    U32                 Word;
} FW_VERSION, * PTR_FW_VERSION;


/** Header flags */
typedef union _HEADER_FLAGS
{
    U32     SmmFormatNotSupported   : 1;   /* Bit 0 - Set as 0 if the image supports SMM format
                                            *         Set as 1 if the image doesn't supports SMM format
                                            */
    U32     IsDeviceCertModel       : 1;   /* Bit 1 - Set as 0 if the image will follow Alias Cert model
                                            *         Set as 1 if the image will follow Device Cert model
                                            */
    U32     Reserved                : 30;  /* Bit 2-31 - Reserved for Future use */
} HEADER_FLAGS, *PTR_HEADER_FLAGS;


/** Structure for firmware header*/
typedef struct _FW_HEADER
{
    /** ARM branch instruction. */
    U32                     ArmBranchInstruction0;               /* 00h */
    /** Firmware signature : #MPI_FW_HEADER_SIGNATURE_0. */
    U32                     Signature0;                          /* 04h */
    /** Firmware signature : #MPI_FW_HEADER_SIGNATURE_1. */
    U32                     Signature1;                          /* 08h */
    /** Firmware signature : #MPI_FW_HEADER_SIGNATURE_2. */
    U32                     Signature2;                          /* 0Ch */
    /** Firmware image identifier. */
    U32                     FwIdentifier;                        /* 10h */
    /** Additional header length -- number of bytes remaining in header,
     *  including this field. */
    U32                     AdditionalHeaderLength;              /* 14h */
    /** Firmware image checksum. */
    U32                     Checksum;                            /* 18h */
    /** Firmware version. */
    FW_VERSION              FWVersion;                           /* 1Ch */
    /** Firmware family. */
    U16                     FwFamily;                            /* 20h */
    /** Reserved. */
    U8                      Reserved22;                          /* 22h */
    /** Firmware security version number */
    U8                      SecurityVersionNumber;               /* 23h */
    /** OEM family. */
    U16                     OEMFamily;                           /* 24h */
    /** Reserved. */
    U16                     Reserved26;                          /* 26h */
    /** Header flags. */
    HEADER_FLAGS            HeaderFlags;                         /* 28h */
    /** Additional firmware information offset. */
    U32                     AdditionalFWInfoOffset;              /* 2Ch */
    /** Firmware image size. */
    U32                     FwImageSize;                         /* 30h */
    /** Offset of execution entry point. */
    U32                     RunOffset;                           /* 34h */
    /** Offset of next image. */
    U32                     NextImageOffset;                     /* 38h */

} FW_HEADER, * PTR_FW_HEADER;

/** Hardware defined flash signature */
#define MPI_FW_HEADER_SIGNATURE_0       ( 0x5AEAA503 )  /**< Firmware header signature 0. */
#define MPI_FW_HEADER_SIGNATURE_1       ( 0xA55AEAA5 )  /**< Firmware header signature 1. */
#define MPI_FW_HEADER_SIGNATURE_2       ( 0x41A55A32 )  /**< Firmware header signature 2. */
#define MPI_FW_HEADER_FW_ID             ( 0x41744677 )  /**< Atlas firmware ID ("AtFw").  */


/*
 * Signature value that can be used by the "what" utility to locate string
 * information in the image.
 */
#define FW_HEADER_WHAT_SIGNATURE        ( 0x29232840 )

/** Length of firmware name. */
#define FW_NAME_LENGTH  32

/** Structure for firmware additional name information.*/
typedef struct _FW_ADDITIONAL_INFO_NAME
{
    /** Length in bytes. */
    U8  Length;
    /** Reserved. */
    U8  Reserved1;
    /** Reserved. */
    U16 Reserved2;
    /** Signature. */
    U32 Signature;
    /** Character string. */
    U8  Name[FW_NAME_LENGTH];
} FW_ADDITIONAL_INFO_NAME, * PTR_FW_ADDITIONAL_INFO_NAME;

/** Structure for firmware additional information.*/
typedef struct _FW_ADDITIONAL_INFO
{
    /** Additional information's version. */
    U32                     AdditionalInfoVersion;
    /** Version name. */
    FW_ADDITIONAL_INFO_NAME VersionName;
    /** Vendor name. */
    FW_ADDITIONAL_INFO_NAME VendorName;
} FW_ADDITIONAL_INFO, * PTR_FW_ADDITIONAL_INFO;

/*
 * Chained header related declarations.
 */

/**
 * First DWORD of chained header. Identifies header type and revision.
 */
typedef struct _CHAINED_HEADER_IDENTIFIER
{
    /**
     * Identifies chained header revision.
     * In case the header format gets updated, this revision should be incremented.
     */
    U8                      ChainedHeaderRevision;            /* 00h */

    /** LSI reserved field. Set to zero. */
    U8                      Reserved01;                       /* 01h */
    /** LSI reserved field. Set to zero. */
    U8                      Reserved02;                       /* 02h */

    /**
     * Identifies header type. Could be one of
     * - #HEADER_TYPE_FIRMWARE
     * - #HEADER_TYPE_OEM
     * - #HEADER_TYPE_LSI
     */
     U8                      HeaderType;                       /* 03h */

} CHAINED_HEADER_IDENTIFIER, *PTR_CHAINED_HEADER_IDENTIFIER;

/**
 * Second DWORD of chained header. Identifies image type.
 */
typedef struct _CHAINED_HDR_IMAGE_IDENTIFIER
{
    /**
     * Preferred buffer ID for downloading this child image. Provides guidance on
     * how write buffer mechanism should treat this child image. Provides flexibility
     * of change of write buffer behaviour by modifying concatenated header without
     * needing modification to the running firmware.
     * Note that use of this buffer ID is 'preferred' and not 'mandatory'.
     * Platform specific policies may be applied for specific behaviour depending
     * on requirements of platform.
     */
    U8                          PreferredDownloadBufferId;        /* 00h */

    /**
     * Concatenated image 'image type'.
     * Signature check for concatenated image happens based on this image type.
     * - #CONCAT_IMAGE_TYPE_MFG
     */
    U8                          ImageType;                        /* 01h */

    /** LSI reserved field. Set to 0xFF. */
    U8                          Reserved02;                       /* 02h */
    /** LSI reserved field. Set to 0xFF. */
    U8                          Reserved03;                       /* 03h */

} CHAINED_HDR_IMAGE_IDENTIFIER, *PTR_CHAINED_HDR_IMAGE_IDENTIFIER;

/**
 * Chained header to be used for concatenation of images.
 * LSI might redefine 'LSI reserved' fields at a later stage if needed.
 */
typedef struct _CHAINED_HEADER
{
    /** This field identifies chained header revision & type.*/
    CHAINED_HEADER_IDENTIFIER    ChainedHeaderId;               /* 00h */
    /** This field identifies chained image type. */
    CHAINED_HDR_IMAGE_IDENTIFIER ImageIdentifier;               /* 04h */
    /** This field stores data specific to an image type. For example: signature. */
    U32                          IdSpecificData;                /* 08h */
    /** LSI reserved field. */
    U32                          LSIReserved0C;                 /* 0Ch */
    /** LSI reserved field. */
    U32                          LSIReserved10;                 /* 10h */
    /** Additional header length -- number of bytes remaining in header,
     *  including this field. */
    U32                          AdditionalHeaderLength;        /* 14h */
    /** Image checksum. */
    U32                          Checksum;                      /* 18h */
    /** Firmware version. */
    FW_VERSION                   ContentsVersion;               /* 1Ch */
    /** Family to which firmware belongs to. */
    U16                          FwFamily;                      /* 20h */
    /** Reserved field. */
    U16                          Reserved2A;                    /* 22h */
    /** OEM family. */
    U16                          OEMFamily;                     /* 24h */
    /** Reserved field. */
    U16                          Reserved2E;                    /* 26h */
    /** Header flags. */
    U32                          HeaderFlags;                   /* 28h */
    /** LSI reserved field. */
    U32                          LSIReserved34;                 /* 2Ch */
    /** Image size in dwords. */
    U32                          ImageSize;                     /* 30h */
    /** Offset to content. */
    U32                          OffsetToContent;               /* 34h */
    /** Next image offset. */
    U32                          NextImageOffset;               /* 38h */

} CHAINED_HEADER, *PTR_CHAINED_HEADER;

/**
 * Enum for the Image Type for Authentication
 */
typedef enum _HALI_IMAGE_TYPE
{
    HALI_IMAGE_TYPE_FW_LOADER       = 0x00,   /**< Firmware Loader Image Type */
    HALI_IMAGE_TYPE_MFG             = 0x01,   /**< Manufacturing Image Type*/
    HALI_IMAGE_TYPE_FT_BL           = 0x02,   /**< Flash Table/FMC Loader Image Type */
    HALI_IMAGE_TYPE_SBR             = 0x03,   /**< Serial Boot Record Image Type */
    HALI_IMAGE_TYPE_SMM             = 0x04,   /**< SMM Firmware Image Type */
    HALI_IMAGE_TYPE_MAIN_FW         = 0x05,   /**< Main Firmware Image Type */
    HALI_IMAGE_TYPE_MAX
} HALI_IMAGE_TYPE;
#define HALI_IMAGE_TYPE_MAX  6

/**
 * FLAGS to inform which image component needs to be authenticated in composite fw image
 */
#define HALI_AUTH_FW_LDR_IMAGE_COMP     0x1        /* Authenticate FW loader image component */
#define HALI_AUTH_FT_BL_IMAGE_COMP      0x2        /* Authenticate FT_BL image component */
#define HALI_AUTH_SBR_IMAGE_COMP        0x4        /* Authenticate SBR image component */
#define HALI_AUTH_MFG_IMAGE_COMP        0x8        /* Authenticate MFG image component */
#define HALI_AUTH_SMM_IMAGE_COMP        0x10       /* Authenticate SMM image component */
#define HALI_AUTH_MAIN_FW_IMAGE_COMP    0x20       /* Authenticate Main FW image component */

/**
 * ID specific data for CONCAT_IMAGE_TYPE_SIGNATURE
 */
#define IMAGE_SPEC_DATA_KEYSIZE_MASK    0xFF        /* Public key size */
#define IMAGE_SPEC_DATA_KEYSIZE_3072    0           /* RSA 3072 */
#define IMAGE_SPEC_DATA_KEYSIZE_4096    1           /* RSA 4096 */

/*
 * Concatenated image 'header type'.
 * This field can be used for differentiating firmware images, concatenated LSI
 * images, and concatenated OEM images.
 */

/** Chained Header Identifier type value - Firmware Image.
 * Identifies firmware header. Hex 0xEA identifies the ARM branch instruction
 * at the beginning of firmware header.
 */
#define HEADER_TYPE_FIRMWARE            0xEA

/** Chained Header Identifier type value - OEM image
 * The header is OEM specific concatented image header.
 */
#define HEADER_TYPE_OEM                 0x7F

/** Chained Header Identifier type value - LSI reserved image.
 * The header is LSI specific concatented image header. For example there could
 * be LSI style MFG image concatenated using this header.
 */
#define HEADER_TYPE_LSI                 0xFF


/*
 * Concatenated image 'image types'.
 * Signature for a concatenated image corresponds to Image Type.
 * In case more LSI Image Types are added, those could be added here
 */

/** Chained Header Image Identifier value for Broadcom format
 * Manufacturing Configuration Image.
 */
#define CONCAT_IMAGE_TYPE_MFG           0x01

/** Chained Header Image Identifier value for Broadcom format Flash
 *  Table / FMC Loader Image
 */
#define CONCAT_IMAGE_TYPE_FT_BL         0x02

/** Chained Header Image Identifier value for Broadcom format
 * Signature Image.
 */
#define CONCAT_IMAGE_TYPE_SIGNATURE     0x03

/** Chained Header Image Identifier value for Broadcom format
 * Status Image (to distinguish new vs old images).
 */
#define CONCAT_IMAGE_TYPE_FWSTATUS      0x04

/** Chained Header Image Identifier value for Broadcom format
 * SBR Image .
 */
#define CONCAT_IMAGE_TYPE_SBR           0x05

/** Chained Header Image Identifier value for Broadcom format
 *  Key Update Image.
 */
#define CONCAT_IMAGE_TYPE_KEYUPDATE     0x06

/** Chained Header Image Identifier value for Broadcom format
 *  Expansion ROM Image.
 */
#define CONCAT_IMAGE_TYPE_EROM          0x07

/** Chained Header Image Identifier value for Broadcom format
 *  Generic Signature Image.
 */
#define CONCAT_IMAGE_TYPE_GENERIC_SIG   0x08

/** Chained Header Image Identifier value for Broadcom format
 *  SMM Image.
 */
#define CONCAT_IMAGE_TYPE_SMM           0x09

/** Chained Header Image Identifier value for Broadcom format
 *  Main Firmware Image.
 */
#define CONCAT_IMAGE_TYPE_MAIN_FW       0x0A


/** Enum for Image subtype definitions for the generic signature type
 *  When new image components uses "CONCAT_IMAGE_TYPE_GENERIC_SIG" as signature header type
 *  this enum has to be updated.
 */
typedef enum _HALI_GENERIC_SIG_IMAGE_TYPE
{
    HALI_GENERIC_SIG_MFG_IMAGE_TYPE        = 0x01,   /**< Manufacturing Image Type in Generic signature header */
    HALI_GENERIC_SIG_SMM_IMAGE_TYPE        = 0x02,   /**< SMM Image Type in Generic signature header */
    HALI_GENERIC_SIG_MAIN_FW_IMAGE_TYPE    = 0x03,   /**< Main FW Image Type in Generic signature header */
} HALI_GENERIC_SIG_IMAGE_TYPE;

/**
 * Signature DWORD 2 value (IdSpecificData field) for SBR
 * Image.
 */
#define CONCAT_IMAGE_SBR_SIGNATURE      ( 0x152A354A )

/**
 * Signature DWORD 2 value (IdSpecificData field) for FW Status
 * Image.
 */
#define CONCAT_IMAGE_FWSTATUS_SIGNATURE ( 0xFEEDFACE )

/**
 * Signature DWORD 2 value (IdSpecificData field) for chained MFG image.
 */
#define CONCAT_IMAGE_MFG_SIGNATURE      ( 0x03FCDA7A )

/**
 * Signature DWORD 2 value (IdSpecificData field) for chained
 * flash table / FMC Loader Image
 */
#define CONCAT_IMAGE_FT_BL_SIGNATURE    ( 0xBFAE289B )

/**
 * Signature DWORD 2 value (IdSpecificData field) for chained
 * expansion ROM header signature
 */
#define CONCAT_IMAGE_EROM_HDR_SIGNATURE ( 0xAB42CF35 )

/** Chained Header Image Identifier value for last image  */
#define CONCAT_LAST_IMAGE_SIGNATURE     ( 0xFFFFFFFF )

/**
 * Chained image containing fields used to to distinguish new vs
 * old images.  The fields will be pre-populated with all FFs to
 * match erased flash.
 */
typedef struct _FWSTATUS_IMAGE
{
    U32         CurrentState;           /* 00h */
    U32         ChecksumAdjustment;     /* 04h */
} FWSTATUS_IMAGE, *PTR_FWSTATUS_IMAGE;

/**
 * The header for a flashtable/bootloader image.  This comes
 * after the chained image header.
 */
typedef struct _FLASHTBL_BOOTLDR_HEADER
{
    /** A CRC-32 value covering the contents of the image
     * (does not include the header) */
    U32     CRC;                       /* 00h */
    /** A value used to indicate the format of this header and image contents. */
    U32     ImageFormatVersion;        /* 04h */
    /** The offset in bytes from the beginning of this header
     *  to the start of the flash table */
    U32     FlashTableOffset;          /* 08h */
    /** The length in bytes of the flash table */
    U32     FlashTableLength;          /* 0Ch */
    /** The offset in bytes from the beginning of this header
     *  to the start of the boot loader */
    U32     BootLoaderOffset;          /* 10h */
    /** The length in bytes of the boot loader */
    U32     BootLoaderLength;          /* 14h */
    U32     Reserved;                  /* 18h */
} FLASHTBL_BOOTLDR_HEADER, *PTR_FLASHTBL_BOOTLDR_HEADER;

/** Hardware signature to identify the start of an SBR */
#define HLC_SBR_HW_SIGNATURE    ( 0xC030A23B )
#define LLC_SBR_HW_SIGNATURE    ( 0xC034A23B )

/** The SoC HW settings section of the SBR is a required section
 *  as well as a fixed size number of bytes.  The rest of the
 *  sections are variable and specified in the SBR header.
 */
#define SBR_SOC_HW_SETTINGS_SIZE    (384)   /* Size in bytes */

/** The max size of the HW SBR is 128K bytes */
#define SBR_HW_SETTINGS_SIZE        (128*1024)

/** From the platform spec the max size of the FW SBR is 127K bytes */
#define SBR_FW_SETTINGS_SIZE        (127*1024)

/** Size in bytes of the offset/size pair in the table */
#define SBR_TABLE_OFFSET_ENTRY_SIZE (8)

/** The HW Settings checksum in SBR is defined as:
 *    Byte by Byte Sum of (0xA5 + HW Signature + [...] + HW Settings Checksum) = 0x00
 *
 *  HW_SETTINGS_CHECKSUM_SEED defines the 0xA5 portion of the formula
 */
#define HW_SETTINGS_CHECKSUM_SEED           (0xA5)

/** The SPICO checksum in SBR is defined as:
 *    Dword Sum of (0x5AA5A55A + SPICO Signature + SPICO code +
 *    SPICO Checksum) = 0x00
 *
 *  SPICO_CHECKSUM_SEED defines the 0xA5 portion of the formula
 */
#define SPICO_CHECKSUM_SEED                 (0x5AA5A55A)

/** Defines for the HW Debug port disable field in the SBR */
#define SBR_HW_DEBUG_PORT_DISABLE_BYTE_OFFSET       (0xB4)

/** Defines for the MCPU/Coresight authorization field in the SBR */
#define SBR_MCPU_CORESIGHT_AUTH_BYTE_OFFSET         (0xB5)

/** Defines for the device authorization, hardware diagonstic, MCPU disable
 *  field in the SBR
 */
#define SBR_DEV_AUTH_HW_DIAG_MCPU_DIS_BYTE_OFFSET   (0xB6)

/** The beginning portion of a SBR including the HW signature
 *  and the SBR Index.
 */
typedef struct _SBR_HEADER
{
    U32 HwSignature;                   /* 00h */
    U32 PcieStnHwSettingsOffset;       /* 04h */
    U32 PcieStnHwSettingsSize;         /* 08h */
    U32 Psw0HwSettingsOffset;          /* 0Ch */
    U32 Psw0HwSettingsSize;            /* 10h */
    U32 Psw1HwSettingsOffset;          /* 14h */
    U32 Psw1HwSettingsSize;            /* 18h */
    U32 Psw2HwSettingsOffset;          /* 1Ch */
    U32 Psw2HwSettingsSize;            /* 20h */
    U32 Psw3HwSettingsOffset;          /* 24h */
    U32 Psw3HwSettingsSize;            /* 28h */
    U32 Psw4HwSettingsOffset;          /* 2Ch */
    U32 Psw4HwSettingsSize;            /* 30h */
    U32 Psw5HwSettingsOffset;          /* 34h */
    U32 Psw5HwSettingsSize;            /* 38h */
    U32 Psw6HwSettingsOffset;          /* 3Ch */
    U32 Psw6HwSettingsSize;            /* 40h */
    U32 Psw7HwSettingsOffset;          /* 44h */
    U32 Psw7HwSettingsSize;            /* 48h */
    U32 Psw8HwSettingsOffset;          /* 4Ch */
    U32 Psw8HwSettingsSize;            /* 50h */
    U32 Reserved0Offset;               /* 54h */
    U32 Reserved0Size;                 /* 58h */
    U32 Reserved1Offset;               /* 5Ch */
    U32 Reserved1Size;                 /* 60h */
    U32 Reserved2Offset;               /* 64h */
    U32 Reserved2Size;                 /* 68h */
    U32 SerdesHwSettingsOffset;        /* 6Ch */
    U32 SerdesHwSettingsSize;          /* 70h */
    U32 M0ProcessorImageOffset;        /* 74h */
    U32 M0ProcessorImageSize;          /* 78h */
} SBR_HEADER, *PTR_SBR_HEADER;

/** Offset of CPU boot address value setting inside
  * PCIE STN HwSettings section in SBR */
#define SBR_PCIESTN_CPUBOOTADDR_OFFSET  0xBC

/** Maximum number of entries in flash table. */
#define MAX_FLASH_TABLE_ENTRIES 12

/** Macros for flash table version */
#define FLASH_TABLE_REV_1          1
#define FLASH_TABLE_REV_2          2

/** Default flash table revision supported by this firmware */
#define CURRENT_FLASH_TABLE_REVISION    FLASH_TABLE_REV_2

/**
 * Structure for flash region entry.
 */
typedef struct _FLASH_REGION_ENTRY
{
    /** Flash region type.*/
    U8  RegionType;
    /** Reserved.*/
    U8  Reserved[3];
    /** Region size.*/
    U32 RegionSize;
    /** Region offset.*/
    U32 RegionOffset;
}  FLASH_REGION_ENTRY;

/**
 * Structure for Flash Table.
 * This table describes all the different flash regions. The regions
 * can occur in any order within the table.
 */
typedef const struct _FLASH_TABLE
{
    /** Flash table version.*/
    U16                 FlashTableVersion;
    /** Number of flash table entries.*/
    U8                  NumFlashTableEntries;
    /** Flash table checksum.*/
    U8                  Checksum;
    /** Structure for flash region entry.*/
    FLASH_REGION_ENTRY  FlashRegionEntries[MAX_FLASH_TABLE_ENTRIES];
} FLASH_TABLE, * PTR_FLASH_TABLE;

/**@}*/
#endif

