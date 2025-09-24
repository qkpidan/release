/***************************************************************************
 *                                                                         *
 *  (c) 2008-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesProtocolSpecific.h
 *          Title:  SES structures and constants defined by SES Spec
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 12, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/29/19  VP    PEXSW-1204: Add Doxygen module description
 *  02/06/18  BP    SCGCQ00997156: Removed SAS & expander structs/defines.
 *  11/02/17  BP    SCGCQ01470849: Deactivated SAS Expander structs.
 *  05/22/17  BP    SCGCQ01350542: Added SES_INVALID_PG.
 *  07/11/16  BP    SCGCQ01049474: Added PCIe structs for page 0xA.
 *  06/09/16  KAM   SCGCQ01113420: Remove unused SES_ENCLOSURE_DESC_DESCLEN_LENOFFSET
 *  06/02/16  BP    SCGCQ01078981: Extended EIIOE field to two bits. Added
 *                  SES spec defines from sesGeneric.h.
 *  01/18/16  BP    SCGCQ01013854: Added EIIOE bit support. Defined pointers
 *                  to structs that were missing them.
 *  12/09/15  BP    SCGCQ00983750: Added SES_ENCLOSURE_DESC_DESCLEN_LENOFFSET.
 *  11/20/15  BP    SCGCQ00954322: Added references to SES Spec table titles.
 *                  Moved non-spec structures to appropriate header files.
 *  11/20/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file defines the frame formats of the SES standard as well as the
 *  SES manufacturing configuration page.
 *-------------------------------------------------------------------------
 */
#ifndef _SESFRMFMT
#define _SESFRMFMT
#include "basetype.h"
#include "sesDataTypes.h"

/** @addtogroup sesProtocol SES Protocol Specific Data Structures
 *
 * Defines the frame format for SES standard and manufacturing
 * configuration pages
 *
 *  @{ */

/*
 * SPC3 specific defines
 */
#define SES_SENSE_KEY_SPECIFIC_PARAM_LIST_BYTE0                ( 0x00000080 )
#define SES_SENSE_KEY_SPECIFIC_PF_BIT                          ( 0x000100CC )
#define SES_SENSE_KEY_SPECIFIC_PAGE_CODE                       ( 0x000200C0 )
#define SES_SENSE_KEY_SPECIFIC_PCV_BIT                         ( 0x000100C8 )
#define SES_SENSE_KEY_SPECIFIC_PARAM_LIST_GEN_COUNT            ( 0x00020080 )
#define SES_SENSE_KEY_SPECIFIC_PARAM_LENGTH                    ( 0x000300CC )
#define SES_SENSE_KEY_SPECIFIC_PARAM_LIST_SUBENCLSR_IDENTIFIER ( 0x00010080 )
#define SES_SENSE_KEY_SPECIFIC_PARAM_LIST_SUBENCLSR_NICKNAME   ( 0x00080080 )
#define SES_SENSE_KEY_SPECIFIC_VALID                           ( 0x00000080 )


/**
 * Defines for PROTOCOL IDENTIFIER
 * (See "Protocol Identifier field values" table in SCSI Primary Commands SPC-5)
 */
#define SES_PCIE_PROTOCOL             0xB

/** PCIe protocol type in SES_ADDTNL_STATUS_INFO_PROTOCOL_SPECIFIC_DATA_PCIE */
#define SES_PCIE_PROTOCOL_TYPE        (1)

/* SES diagnostic page codes.
 * (See "Diagnostic page codes for enclosure service devices" table)
 */
#define SES_SUPPORTED_PAGES_PG                0x00 /**< Supported SES pages diagnostic page */
#define SES_CNFG_DIAG_PG                      0x01 /**< Configuration diagnostic page */
#define SES_ENCLSR_STAT_DIAG_PG               0x02 /**< Enclosure status diagnostic page */
#define SES_ENCLSR_CNTRL_DIAG_PG              0x02 /**< Enclosure control diagnostic page */
#define SES_STRING_IN_DIAG_PG                 0x04 /**< String in diagnostic page */
#define SES_STRING_OUT_DIAG_PG                0x04 /**< String out diagnostic page */
#define SES_THRESHOLD_IN_DIAG_PG              0x05 /**< Threshold in diagnostic page */
#define SES_THRESHOLD_OUT_DIAG_PG             0x05 /**< Threshold out diagnostic page */
#define SES_ELEM_DESC_DIAG_PG                 0x07 /**< Element descriptor diagnostic page */
#define SES_SHORT_ENCLSR_STAT_DIAG_PG         0x08 /**< Short enclosure status diagnostic page */
#define SES_ADDTNL_STAT_INFO_DIAG_PG          0x0A /**< Additional element status diagnostic page */
#define SES_SUPPORTED_SES_DIAG_PAGES          0x0D /**< Supported pages diagnostic page */
#define SES_DOWNLOAD_MICROCODE_DIAG_PG        0x0E /**< Download microcode diagnostic page */
#define SES_SUBENCLSR_NICKNAME_STAT_DIAG_PG   0x0F /**< Subenclosure nickname status diagnostic page */
#define SES_SUBENCLSR_NICKNAME_CNTRL_DIAG_PG  0x0F /**< Subenclosure nickname control diagnostic page */
#define SES_INVALID_PG                        0xFF /**< Indicates an invalid page code */

/*
 * Defines for status code as per SES. (See "Element Status Code field" table)
 */
#define SES_OK                 (1)   /**< SES status code: OK                 */
#define SES_CRITICAL           (2)   /**< SES status code: Critical           */
#define SES_NON_CRITICAL       (3)   /**< SES status code: Non critical       */
#define SES_UNRECOVERABLE      (4)   /**< SES status code: Unrecoverable      */
#define SES_NOT_INSTALLED      (5)   /**< SES status code: Not installed      */
#define SES_UNKNOWN            (6)   /**< SES status code: Unknown            */
#define SES_NOT_AVAILABLE      (7)   /**< SES status code: Not available      */
#define SES_NO_ACCESS_ALLOWED  (8)   /**< SES status code: No access allowed  */

/*
 * Download microcode modes
 * (See "Download microcode mode" table)
 */
#define SES_DOWNLOAD_MICROCODE_OFFSET_ACTIVATE            0x06 /**< Offset activate      */
#define SES_DOWNLOAD_MICROCODE_OFFSET_SAVE_ACTIVATE       0x07 /**< Offset save activate */
#define SES_DOWNLOAD_MICROCODE_OFFSET_SAVE_DEFER_ACTIVATE 0x0E /**< Offset save defer    */
#define SES_ACTIVATE_DEFERRED_MICROCODE                   0x0F /**< Activate deferred    */

/*
 * Download microcode status field defines
 * (See "Subenclosure Download Microcode Status field" table)
 */
 /** SES Download microcode operation not in progress. */
#define SES_NO_DOWNLOAD_MICROCODE_IN_PROGRESS                                 0x00
 /** SES Download microcode operation in progress. */
#define SES_DOWNLOAD_MICROCODE_IN_PROGRESS                                    0x01
 /** Microcode transfer complete, updation in progress. */
#define SES_DOWNLOAD_MICROCODE_XFER_COMPLETE_UPDATING_IN_PROGRESS             0x02
 /** Updating deferred microcode. */
#define SES_DOWNLOAD_MICROCODE_UPDATING_DEFERRED_MICROCODE                    0x03
 /** Download microcode operation complete with no error. The enclosure services
  *  process begins using the new microcode after returning this status. */
#define SES_STANDALONE_USE_MICROCODE_NEXT_HARD_RESET_POWER_ON_STATUS_RESPONSE 0x10
 /** Download microcode operation complete with no error. The enclosure services
  *  process begins using the new microcode after the next hard reset or power on.
  */
#define SES_STANDALONE_USE_MICROCODE_NEXT_HARD_RESET_POWER_ON                 0x11
 /** Download microcode operation complete with no error. The enclosure services
  *  process begins using the new microcode after:
  *   -# processing a Download Microcode Control diagnostic page specifying the
  *      activate deferred microcode mode;
  *   -# hard reset; or
  *   -# power on.  */
#define SES_STANDALONE_USE_MICROCODE_DEFERRED_NEXT_HARD_RESET_POWER_ON        0x13
 /** Error in one or more of the Download Microcode Control diagnostic page
  *  fields, new microcode discarded. */
#define SES_DOWNLOAD_MICROCODE_DIAG_PAGE_FIELD_ERROR                          0x80
 /** Microcode image error (e.g., a problem detected from a vendor-specific check
  *  of the microcode image such as a checksum), new microcode discarded. */
#define SES_DOWNLOAD_MICROCODE_IMAGE_ERROR                                    0x81
 /** Download microcode timeout, new microcode discarded. */
#define SES_DOWNLOAD_MICROCODE_TIMEOUT_OCCURED                                0x82
 /** Internal error in the download microcode operation; new microcode image is
  *  needed before a hard reset or power on. */
#define SES_DOWNLOAD_MICROCODE_INTERNAL_ERROR_NO_BACKUP_ROM                   0x83
 /** Internal error in the download microcode operation; hard reset and power on
  *  safe. */
#define SES_DOWNLOAD_MICROCODE_INTERNAL_ERROR_BACKUP_ROM_OK                   0x84
 /** Processed a Download Microcode Control diagnostic page with activate deferred
  *  microcode mode, when there is no deferred microcode. */
#define SES_PROCESSED_DEFERRED_ACTIVATE_WITHOUT_MICROCODE                     0x85


/*** Start of diagnostic pages *************************************************/

/**
 * The 40-byte enclosure descriptor. (See "Enclosure descriptor" table)
 */
typedef struct _SES_ENCLOSURE_DESC_CONFIG_PAGE
{
    /* Byte 0 */
    /**
     * The number of enclosure services processes in the subenclosure.
     * A value of 0h indicates the number is not known.
     */
    U8 NumProc     : 3;
    U8 Rsvd0       : 1;   /**< Reserved */
    /**
     * The enclosure services process relative to other enclosure services
     * processes in the subenclosure. A value of 0h is reserved.
     */
    U8 RltvProcId  : 3;
    U8 Rsvd1       : 1;   /**< Reserved */
    /* Byte 1 */
    /** The subenclosure described by this enclosure descriptor. */
    U8 SubEnclsrId;
    /* Byte 2 */
    /**
     * The number of type descriptor headers in the Configuration
     * diagnostic page with this subenclosure identifier.
     */
    U8 NumElemHdrs;
    /* Byte 3 */
    /**
     * The number of bytes that follow in the enclosure descriptor.
     * The value shall be a multiple of four, having allowed values between 36
     * and 252.
     */
    U8 DescLen;
    /* Bytes 4 to 11 */
    /** A unique logical identifier for the subenclosure. */
    BYTE8 EnclsrLogicId;
    /* Bytes 12 to 19 */
    /** The identification string for the vendor of the subenclosure. */
    BYTE8 EnclsrVendorId;
    /* Bytes 20 to 35 */
    /** Product identification string for the subenclosure. */
    BYTE16 PrdtId;
    /* Bytes 36 to 39 */
    /** The product revision level string for the subenclosure. */
    BYTE4 PrdtRevLvl;
}SES_ENCLOSURE_DESC_CONFIG_PAGE, *PTR_SES_ENCLOSURE_DESC_CONFIG_PAGE;


/**
 * The NVMe port descriptor goes into the Additional Element Status descriptor
 * page when PCIe is used.
 * (See "NVMe port descriptor" table)
 */
typedef __packed struct _SES_NVME_PORT_DESCRIPTOR
{
    /* Byte 0 */
    /** Indicates whether the ControllerId field is valid. */
    U8 CidValid      : 1;
    /** Indicates whether BusNum, FuncNum, and DeviceNum fields are valid. */
    U8 BdfValid      : 1;
    /* Indicates whether SlotNum is valid. */
    U8 PsnValid      : 1;
    U8 Rsvd0         : 5;    /**< Reserved */
    /* Bytes 1-2 */
    /** The ID of the NVMe subsystem unique controller. */
    U16 ControllerId;
    /* Byte 3 */
    U8 Rsvd1;             /**< Reserved */
    /* Byte 4 */
    /** Bus number for the physical NVMe device. */
    U8 BusNum;
    /* Byte 5 */
    /** Function number for the physical NVMe device. */
    U8 FuncNum       : 3;
    /** Device number for the physical NVMe device. */
    U8 DeviceNum     : 5;
    /* Bytes 6-7 */
    /** Physical slot number associated with the PCIe port. */
    U16 PhysSlotNum  : 13;
    U16 Rsvd2        : 3;    /**< Reserved */
}SES_NVME_PORT_DESCRIPTOR, *PTR_SES_NVME_PORT_DESCRIPTOR;


/**
 * The fixed header of the Configuration diagnostic page.
 * (See "Configuration diagnostic page" table)
 */
typedef __packed struct _SES_CONFIG_DIAG_PAGE_HDR
{
    /* Byte 0 */
    U8  PageCode;    /**< Always set to 01h (SES_CNFG_DIAG_PG). */
    /* Byte 1 */
    /**
     * The number of secondary subenclosures included in the enclosure
     * descriptor list.
     */
    U8  NumSubEnclsrs;
    /*Bytes 2-3 */
    /** The number of bytes that follow in the diagnostic page. */
    U16 PageLength;
    /* Byte 4 */
    /** The value of the generation code. */
    U32 GenCode;
}SES_CONFIG_DIAG_PAGE_HDR, *PTR_SES_CONFIG_DIAG_PAGE_HDR;


/**
 * The status diagnostic page bit fields.
 * (See "Enclosure Status diagnostic page" table, byte #1)
 */
typedef __packed struct _SES_STATUS_PAGE_BIT_FIELDS
{
    U8 UnRecov : 1;   /**< Unrecoverable condition has been detected. */
    U8 Crit    : 1;   /**< Critical condition has been detected.      */
    U8 NonCrit : 1;   /**< Non critical condition has been detected.  */
    U8 Info    : 1;   /**< Diagnostic information is available.       */
    U8 Invop   : 1;   /**< Invalid operation requested.               */
    U8 Rsvd    : 3;   /**< Reserved 3 bits.                           */
}SES_STATUS_PAGE_BIT_FIELDS, *PTR_SES_STATUS_PAGE_BIT_FIELDS;

/**
 * The header of Status diagnostic page.
 * (See "Enclosure Status diagnostic page" table)
 */
typedef __packed struct _SES_STATUS_DIAG_PAGE_HDR
{
    /* Byte 0 */
    U8 PageCode;    /**< Always set to 02h (SES_ENCLSR_STAT_DIAG_PG). */
    /* Byte 1 */
    SES_STATUS_PAGE_BIT_FIELDS StatusBits; /**< Status bit field */
    /* Bytes 2-3 */
    U16 PageLength; /**< The number of bytes that follow in the diagnostic page. */
    /* Byte 4 */
    U32 GenCode;    /**< Value of generation code. */
}SES_STATUS_DIAG_PAGE_HDR, *PTR_SES_STATUS_DIAG_PAGE_HDR;


/**
 * The header of Threshold In diagnostic page.
 * (See "Threshold Indiagnostic page" table)
 */
typedef __packed struct _SES_THRESHOLD_IN_DIAG_PAGE_HDR
{
    /* Byte 0 */
    U8 PageCode;   /**< Always set to 05h (SES_THRESHOLD_IN_DIAG_PG). */
    /* Byte 1 */
    U8 Resvd : 4;  /**< Reserved */
    /**
     * A Threshold Out diagnostic page with an invalid format has previously
     * been transmitted to the enclosure services process and an application client has
     * not already been informed of the error.
     */
    U8 Invop : 1;
    U8 Rsvd  : 3;  /**< Reserved */
    /* Bytes 2-3 */
    /** The number of bytes that follow in the diagnostic page. */
    U16 PageLength;
    /* Byte 4 */
    /** Value of the generation code. */
    U32 GenCode;
}SES_THRESHOLD_IN_DIAG_PAGE_HDR, *PTR_SES_THRESHOLD_IN_DIAG_PAGE_HDR;


/**
 * The header of Threshold Out diagnostic page.
 * (See "Threshold Out diagnostic page" table)
 */
typedef __packed struct _SES_THRESHOLD_OUT_DIAG_PAGE_HDR
{
    /* Byte 0 */
    U8 PageCode;  /**< Always set to 05h (SES_THRESHOLD_OUT_DIAG_PG). */
    /* Byte 1 */
    U8 Resvd;     /**< Reserved */
    /* Bytes 2-3 */
    /** The number of bytes that follow in the diagnostic page. */
    U16 PageLength;
    /* Byte 4 */
    /** Expected value of the generation code. */
    U32 GenCode;
}SES_THRESHOLD_OUT_DIAG_PAGE_HDR, *PTR_SES_THRESHOLD_OUT_DIAG_PAGE_HDR;


/**
 * The control diagnostic page bit fields.
 * (See "Enclosure Control diagnostic page" table, byte #1)
 */
typedef __packed struct _SES_CONTROL_PAGE_BIT_FIELDS
{
    U8 UnRecov : 1;  /** Application client detects an unrecoverable condition. */
    U8 Crit    : 1;  /** Application client detects a critical condition.       */
    U8 NonCrit : 1;  /** Application client detects a non critical condition.   */
    U8 Info    : 1;  /** Application client detects an informational condition. */
    U8 Rsvd    : 4;
}SES_CONTROL_PAGE_BIT_FIELDS, *PTR_SES_CONTROL_PAGE_BIT_FIELDS;

/**
 * The header of control diagnostic page.
 * (See "Enclosure Control diagnostic page" table)
 */
typedef __packed struct _SES_CONTROL_DIAG_PAGE_HDR
{
    /* Byte 0 */
    U8 PageCode;    /**< Always set to 02h (SES_ENCLSR_STAT_DIAG_PG). */
    /* Byte 1 */
    SES_CONTROL_PAGE_BIT_FIELDS StatusBits; /**< Status bit field */
    /* Bytes 2-3 */
    U16 PageLength; /**< The number of bytes that follow in the diagnostic page. */
    /* Byte 4 */
    U32 GenCode;    /**< Expected value of the generation code. */
}SES_CONTROL_DIAG_PAGE_HDR, *PTR_SES_CONTROL_DIAG_PAGE_HDR;


/**
 * The header of download microcode control page.
 * (See "Download Microcode Control diagnostic page" table)
 */
typedef __packed struct _SES_DOWNLOAD_MICROCODE_CONTROL_DIAG_PAGE_HDR
{
    /* Byte 0 */
    U8 PageCode;  /** Always set to 0Eh (SES_DOWNLOAD_MICROCODE_DIAG_PG). */
    /* Byte 1 */
    /** The subenclosure to which application client is sending the microcode image. */
    U8 SubEnclosureId;
    /* Bytes 2-3 */
    /** The number of bytes that follow in the diagnostic page. */
    U16 PageLength;
    /* Bytes 4-7 */
    /** Expected value of the generation code. */
    U32 GenCode;
    /* Byte 8 */
    /** Download microcode mode. */
    U8 Mode;
    /* Bytes 9-10 */
    U16 Rsvd;    /**< Reserved */
    /* Byte 11 */
    /** A specific buffer within the enclosure services process
     *  to receive the microcode image.
     */
    U8 BufferId;
    /* Bytes 12-15 */
    /** The offset in bytes within the buffer to which the microcode data is written. */
    U32 BufferOffset;
    /* Bytes 16-19 */
    /**
     * The total number of bytes in the microcode image the application
     *  intends to send to the specified buffer ID.
     */
    U32 ImageLength;
    /* Bytes 20-23 */
    /** The number of bytes in the MICROCODE DATA field. */
    U32 DataLength;
}SES_DOWNLOAD_MICROCODE_CONTROL_DIAG_PAGE_HDR,
 *PTR_SES_DOWNLOAD_MICROCODE_CONTROL_DIAG_PAGE_HDR;


/**
 * The header of Additional Status Info page.
 * (See "Additional Element Status diagnostic page" table)
 */
typedef __packed struct _SES_ADDITIONAL_STATUS_INFO_DIAG_PAGE_HDR
{
    /* Byte 0 */
    U8 PageCode; /**< Always set to 0Ah (SES_ADDTNL_STAT_INFO_DIAG_PG). */
    /* Byte 1 */
    U8 Rsvd;     /**< Reserved */
    /* Bytes 2-3 */
    /** The number of bytes that follow in the diagnostic page. */
    U16 PageLength;
    /* Byte 4 */
    /** Expected value of the generation code. */
    U32 GenCode;
}SES_ADDITIONAL_STATUS_INFO_DIAG_PAGE_HDR,
 *PTR_SES_ADDITIONAL_STATUS_INFO_DIAG_PAGE_HDR;


/**
 * The header of Supported SES Diagnostic pages page.
 * (See "Supported SES Diagnostic Pages diagnostic page" table)
 */
typedef __packed struct _SES_SUPPORTED_PAGES_DIAG_PAGE_HDR
{
    /* Byte 0 */
    U8 PageCode;  /**< Always set to 00h (SES_SUPPORTED_PAGES_PG). */
    /* Byte 1 */
    U8 Rsvd;      /**< Reserved */
    /* Bytes 2-3 */
    U16 PageLength; /**< The length in bytes of the following supported page list. */
}SES_SUPPORTED_PAGES_DIAG_PAGE_HDR, *PTR_SES_SUPPORTED_PAGES_DIAG_PAGE_HDR;


/**
 * The header of Short enclosure status Diagnostic page.
 * (See "Short Enclosure Status diagnostic page" table)
 */
typedef __packed struct _SES_SHORT_ENCLSR_STATUS_DIAG_PAGE_HDR
{
    /* Byte 0 */
    U8 PageCode;    /**< Always set to 08h (SES_SHORT_ENCLSR_STAT_DIAG_PG). */
    /* Byte 1 */
    /** Indicates vendor-specific status about the simple subenclosure. */
    U8 ShortEnclsrStatus;
    /* Bytes 2-3 */
    /**
     * Indicates the number of bytes that follow in the diagnostic page.
     * Always set to 0000h.
     */
    U16 PageLength;
}SES_SHORT_ENCLSR_STATUS_DIAG_PAGE_HDR,*PTR_SES_SHORT_ENCLSR_STATUS_DIAG_PAGE_HDR;


/**
 * The header of Element Descriptor diagnostic page.
 * (See "Element Descriptor diagnostic page" table)
 */
typedef struct _SES_ELEM_DESC_DIAG_PAGE_HDR
{
    /* Byte 0 */
    U8 PageCode;  /**< Always set to 07h (SES_ELEM_DESC_DIAG_PG). */
    /* Byte 1 */
    U8 Reserved;  /**< Reserved */
    /* Bytes 2-3 */
    /** The number of bytes that follow in the diagnostic page. */
    U16 PageLength;
    /* Bytes 4-7 */
    /** Value of the generation code. */
    U32 GenCode;
}SES_ELEM_DESC_DIAG_PAGE_HDR, *PTR_SES_ELEM_DESC_DIAG_PAGE_HDR;


/** The Element Descriptor.
 * (See "Overall descriptor format and element descriptor format" table) */
typedef struct _SES_ELEM_DESC
{
    /* Bytes 0-1 */
    U16 Reserved;    /**< Reserved */
    /* Bytes 2-3 */
    /** Descriptor Lengh is a big endian field */
    U16 DescriptorLength;
    /* Bytes 4-m */
    /**
     * Descriptor field's size is specified by the DescriptorLength field.
     * 2 is used as a place holder due to packing.  The compiler will round the
     * structure size out to a 2 byte boundary, so if this member is [1], it
     * will leave a hidden byte that will throw off any offset calculations.
     * Using [2] will cause the generated size and offsets to be as expected.
     */
    U8 Descriptor[2];
}SES_ELEM_DESC, *PTR_SES_ELEM_DESC;


/**
 * The header of String In / Out Diagnostic Page.
 * (See "String Out diagnostic page" and "String In diagnostic page" tables)
 */
typedef __packed struct _SES_STRING_IN_OUT_DIAG_PAGE_HDR
{
    /* Byte 0 */
    U8 PageCode;  /**< Always set to 04h (SES_STRING_IN/OUT_DIAG_PG). */
    /* Byte 1 */
    U8 Rsvd;      /**< Reserved */
    /* Bytes 2-3 */
    /** The number of bytes that follow in the diagnostic page. */
    U16 PageLength;
}SES_STRING_IN_OUT_DIAG_PAGE_HDR, *PTR_SES_STRING_IN_OUT_DIAG_PAGE_HDR;


/**
 * The header of Subenclosure Nickname status diagnostic page.
 * (See "Subenclosure Nickname Status diagnostic page" table)
 */
typedef __packed struct _SES_SUBENCLSR_NICKNAME_STATUS_DIAG_PAGE_HDR
{
    /* Byte 0 */
    U8 PageCode;  /**< Always set to 0Fh (SES_SUBENCLSR_NICKNAME_STAT_DIAG_PG). */
    /* Byte 1 */
    /**
     * The number of secondary subenclosure nickname
     * status descriptor values that are included.
     */
    U8 NumOfSecSubenclsr;
    /* Bytes 2-3 */
    /** The number of bytes that follow in the diagnostic page. */
    U16 PageLength;
    /* Bytes 4-7 */
    /** Value of the generation code. */
    U32 GenCode;
}SES_SUBENCLSR_NICKNAME_STATUS_DIAG_PAGE_HDR,
 *PTR_SES_SUBENCLSR_NICKNAME_STATUS_DIAG_PAGE_HDR;


/**
 * Element type codes. (See "Element type codes" table)
 */
typedef enum _ELEMENT_TYPE_CODE
{
    UNSPECIFIED_ELEMENT    = 0x00,  /**< Element not defined         */
    DEVICE_SLOT_ELEMENT    = 0x01,  /**< Device slot element         */
    POWER_SUPPLY_ELEMENT   = 0x02,  /**< Power supply element        */
    COOLING_ELEMENT        = 0x03,  /**< Cooling element             */
    TEMP_SENSOR_ELEMENT    = 0x04,  /**< Temperature sensor element  */
    ESCE_ELEMENT           = 0x07,  /**< ESCE element                */
    UPS_ELEMENT            = 0x0B,  /**< UPS element                 */
    ENCLOSURE_ELEMENT      = 0x0E,  /**< Enclosure element           */
    VOLTAGE_SENSOR_ELEMENT = 0x12,  /**< Voltage sensor element      */
    CURRENT_SENSOR_ELEMENT = 0x13,  /**< Current sensor element      */
    ARRAY_DEVICE_ELEMENT   = 0x17,  /**< Array device element        */
    CONNECTOR_ELEMENT      = 0x19,  /**< Connector element           */
} ELEMENT_TYPE_CODE;

/**
 * The possible values for the SubEnclsrNicknameStatus field of
 * SES_SUBENCLSR_NICKNAME_STATUS_DESC.
 * (See "Subenclosure Nickname Status field" table)
 */
typedef enum _SES_SUBENCLSR_NICKNAME_STATUS
{
    /** No error. */
    SNNS_NO_ERROR = 0,
    /** Invalid page length sent from application client */
    SNNS_PG_HANDLING_ILLEGAL_LENGTH,
    /** Invalid Generation Count sent from application client */
    SNNS_ILLEGAL_GEN_COUNT,
    /** Invalid Sub enclosure Id sent from application client */
    SNNS_SUBENCLSR_ABSENT,
    /** Writing on persistent storage is not successful */
    SNNS_WRITING_ERROR,
    /** Nickname data is invalid for platform */
    SNNS_NICKNAME_OUT_OF_RANGE,
    /**
     * Error in one or more of the Subenclosure Nickname Control
     * diagnostic page fields.
     */
    SNNS_ERROR_IN_SUBENCLSR_NN_CTRL_DP_FIELDS = 0x80,
    /** Internal error. The nickname is lost. */
    SNNS_INTERNAL_ERROR_NN_LOST = 0x81,
    /** Internal error. The previous nickname preserved. */
    SNNS_INTERNAL_ERROR_PREVIOUS_NN_PRESERVED = 0x82
}SES_SUBENCLSR_NICKNAME_STATUS;

/**
 * The Subenclosure Nickname Status Descriptor.
 * (See "Subenclosure nickname status descriptor format" table)
 */
typedef struct _SES_SUBENCLSR_NICKNAME_STATUS_DESC
{
    /* Byte 0 */
    U8 Rsvd0;  /**< Reserved */
    /* Byte 1 */
    /** The subenclosure to which the subenclosure nickname status descriptor applies */
    U8 SubEnclsrIdentifier;
    /* Byte 2 */
    /**
     * The status of nickname operations for the subenclosure. Should be assigned
     * to a SES_SUBENCLSR_NICKNAME_STATUS value when used.
     */
    U8 SubEnclsrNicknameStatus;
    /* Byte 3 */
    /**
     * Additional status for certain values of the SUBENCLOSURE NICKNAME STATUS
     * field.
     */
    U8 SubEnclsrNicknameAddtnlStatus;
    /* Bytes 4-5 */
    U16 Rsvd1;    /**< Reserved */
    /* Bytes 6-7 */
    /** The language and character set of the subenclosure nickname. */
    U16 LanguageCode;
    /* Bytes 8-39 */
    /** The subenclosure nickname. */
    U8 NickNameArr[32];
}SES_SUBENCLSR_NICKNAME_STATUS_DESC, *PTR_SES_SUBENCLSR_NICKNAME_STATUS_DESC;


/**
 * The header of Subenclosure Nickname control diagnostic page.
 * (See "Subenclosure Nickname Control diagnostic page" table)
 */
typedef struct _SES_SUBENCLSR_NICKNAME_CONTROL_DIAG_PAGE_HDR
{
    /* Byte 0 */
    U8 PageCode; /**< Always set to 0Fh (SES_SUBENCLSR_NICKNAME_CNTRL_DIAG_PG). */
    /* Byte 1 */
    /**
     * The subenclosure to which application client is sending the subenclosure
     * nickname.
     */
    U8 SubenclsrId;
    /* Bytes 2-3 */
    /** The number of bytes that follow in the diagnostic page. */
    U16 PageLength;
    /* Bytes 4-7 */
    /** Value of the expected generation code. */
    U32 ExpectedGenCode;
    /* Bytes 8-39 */
    /** The subenclosure nickname. */
    U8 SubenclsrNickName[32];
}SES_SUBENCLSR_NICKNAME_CONTROL_DIAG_PAGE_HDR,
 *PTR_SES_SUBENCLSR_NICKNAME_CONTROL_DIAG_PAGE_HDR;


/**
 * The download microcode status descriptor.
 * (See "Download Microcode Status diagnostic page" table)
 */
typedef __packed struct _SES_DOWNLOAD_MICROCODE_STATUS_HEADER
{
    /* Byte 0 */
    U8 PageCode;    /**< Always set to 0Eh (SES_DOWNLOAD_MICROCODE_DIAG_PG). */
    /* Byte 1 */
    /**
     * Indicates the number of separate subenclosure download microcode status
     * descriptors that are included in the download microcode status descriptor
     * list, not including the primary subenclosure download microcode status
     * descriptor.
     */
    U8 NumSecondarySubEnclosures;
    /* Bytes 2-3 */
    /**
     * Indicates the number of bytes that follow in the
     * diagnostic page.
     */
    U16 PageLength;
    /* Bytes 4-7 */
    /** Indicates the value of the generation code. */
    U32 GenerationCount;
}SES_DOWNLOAD_MICROCODE_STATUS_HEADER, *PTR_SES_DOWNLOAD_MICROCODE_STATUS_HEADER;

/*** End of diagnostic pages ***************************************************/


/*** Start of status/control data **********************************************/

/**
 * The format of the status element, including common status field.
 * (See "Status element format" table)
 */
typedef struct _SES_COMMON_STATUS
{
    /* Byte 0 */
    /** Element status code. */
    U8 ElemStatCode : 4;
    /**
     * Indicates that an element has been
     *  swapped (i.e., removed and inserted)
     */
    U8 Swap         : 1;
    /** Indicates that the element has been disabled */
    U8 Disabled     : 1;
    /**
     * Indicates that the element has the capability of predicting failure and
     * that a failure has been predicted.
     */
    U8 PrdFail      : 1;
    U8 Rsvd         : 1;    /**< Reserved */
    /* Bytes 1-3 */
    /** Element type specific status information */
    U8 ElemSpecificStatusInfo[3];
} SES_COMMON_STATUS, *PTR_SES_COMMON_STATUS;


/**
 * The control data common to every element object.
 * (See "Control element format" table)
 */
typedef __packed struct _SES_COMMON_CONTROL
{
    /* Byte 0 */
    U8 Rsvd     : 4;    /**< Reserved */
    /**
     * Requests that the enclosure services process set the SWAP bit to zero in
     * the status element for the I_T nexus accessing the control element.
     */
    U8 RstSwp   : 1;
    /**
     * Requests that the enclosure services process disable the element.
     */
    U8 Disable  : 1;
    /**
     * Requests that the enclosure services process turn on the predicted
     * predicted failure state indicator, if any, for the element.
     */
    U8 PrdFail  : 1;
    /**
     * Request that the enclosure services process should perform the control
     * functions defined by the other bits in the control element.
     */
    U8 Select   : 1;
} SES_COMMON_CONTROL, *PTR_SES_COMMON_CONTROL;


/**
 * The control data common to every element object.
 * (See, for example, "Status element format" table, bytes 1-3)
 */
typedef __packed struct _SES_ELEMENT_SPECIFIC_CONTROL
{
    U8 Byte[3];  /**< Element type specific status information */
} SES_ELEMENT_SPECIFIC_CONTROL, *PTR_SES_ELEMENT_SPECIFIC_CONTROL;


/**
 * The element control frame. (See "Status element format" table)
 */
typedef __packed struct _SES_ELEMENT_CONTROL_DATA
{
    /**
     * Common control data
     */
    SES_COMMON_CONTROL CommonCntrl;

    /**
     * Placeholder for control data which is specific to an element type.
     */
    SES_ELEMENT_SPECIFIC_CONTROL ElementSpecificCntrldata;
}SES_ELEMENT_CONTROL_DATA, *PTR_SES_ELEMENT_CONTROL_DATA;


/**
 * The element Threshold control frame.
 * (See "Threshold control element format" table)
 */
typedef __packed struct _SES_ELEMENT_THRESHOLD_OUT_DATA
{
    U8 RqstHighCritThrshld;   /**< Requested high critical threshold. */
    U8 RqstHighWarnThrshld;   /**< Requested high warning threshold.  */
    U8 RqstLowWarnThrshld;    /**< Requested low warning threshold.   */
    U8 RqstLowCritThrshld;    /**< Requested low critical threshold.  */
}SES_ELEMENT_THRESHOLD_OUT_DATA, *PTR_SES_ELEMENT_THRESHOLD_OUT_DATA;


/**
 * The element Threshold status frame.
 * (See "Threshold status element format" table)
 */
typedef __packed struct _SES_ELEMENT_THRESHOLD_IN_DATA
{
    U8 HighCritThrshld;   /**< Indicates the high critical threshold. */
    U8 HighWarnThrshld;   /**< Indicates the high warning threshold.  */
    U8 LowWarnThrshld;    /**< Indicates the low warning threshold.   */
    U8 LowCritThrshld;    /**< Indicates the low critical threshold.  */
}SES_ELEMENT_THRESHOLD_IN_DATA, *PTR_SES_ELEMENT_THRESHOLD_IN_DATA;


/**
 * The specific status data for DEVICE SLOT elements.
 * (See "Device Slot status element" table)
 */
typedef __packed struct _SES_DEVICE_SLOT_ELEMENT_STATUS_DATA
{
    /* Byte 0 is the common status (SES_COMMON_STATUS) */
    /* Byte 1 */
    U8 SlotAddr;    /**< Slot address. */
    /* Byte 2 */
    /**
     * Indicates that the enclosure services process is using this device to
     * report the Enclosure Status diagnostic page.
     */
    U8 Report      : 1;
    /**
     * Indicates that the enclosure services process is identifying the element
     * by a visual indication because the RQST IDENT bit was set to one in the
     * control element.
     */
    U8 Ident       : 1;
    /**
     * Indicates that the device slot has been prepared for device removal.
     */
    U8 Rmv         : 1;
    /**
     * Indicates that the device slot has been prepared for device insertion.
     */
    U8 RdyToInsrt  : 1;
    /**
     * Indicates that Port B has been bypassed by request of the enclosure
     * services process.
     */
    U8 EnclsrBypB  : 1;
    /**
     * Indicates that Port A has been bypassed by request of the enclosure
     * services process.
     */
    U8 EnclsrBypA  : 1;
    /** Indicates the device should not be removed */
    U8 DontRmv     : 1;
    /**
     * Indicates that Port A has been bypassed by the request of an app client.
     */
    U8 AppClntBypA : 1;
    /* Byte 3 */
    /**
     * Indicates that Port B has been bypassed by request of the device.
     */
    U8 DevBypsdB   : 1;
    /**
     * Indicates that Port A has been bypassed by request of the device.
     */
    U8 DevBypsdA   : 1;
    /**
     * Indicates that Port B has been bypassed by request of the app client, the
     * device, or the enclosure.
     */
    U8 BypsdB      : 1;
    /**
     * Indicates that Port B has been bypassed by request of the enclosure
     * services process.
     */
    U8 BypsdA      : 1;
    /** Indicates that the device is turned off. */
    U8 DevOff      : 1;
    /**
     * Indicates that the RQST FAULT control bit has set to one, specifying that
     * the device slot be identified by a visual fault indication.
     */
    U8 FltRqstd    : 1;
    /**
     * Indicates that the enclosure or device has detected a fault condition and
     * may be displaying a visual indication of the fault condition.
     */
    U8 FltSnsed    : 1;
    /**
     * Indicates that Port B has been bypassed by request of an app client.
     */
    U8 AppClntBypB : 1;
}SES_DEVICE_SLOT_ELEMENT_STATUS_DATA, *PTR_SES_DEVICE_SLOT_ELEMENT_STATUS_DATA;


/**
 * The specific control data for DEVICE SLOT elements.
 * (See "Device Slot control element" table)
 */
typedef __packed struct _SES_DEVICE_SLOT_ELEMENT_CONTROL_DATA
{
    /* Byte 0 is the common control (SES_COMMON_CONTROL) */
    /* Byte 1 */
    U8 Rsvd;                /**< Reserved */
    /* Byte 2 */
    U8 Rsvd0        : 1;    /**< Reserved */
    /**
     * Requests that the enclosure services process identify the element
     * (i.e., the device slot) by a visual indication.
     */
    U8 RqstIdent    : 1;
    /**
     * Requests that the device slot be prepared for device removal.
     */
    U8 RqstRemove   : 1;
    /**
     * Requests that the device slot be prepared for device insertion.
     */
    U8 RqstInsert   : 1;
    /**
     * Requests that the device slot be identified by a visual indication that
     * a previously present device is missing (e.g., has been removed).
     */
    U8 RqstMissing  : 1;
    U8 Rsvd1        : 1;    /**<  Reserved */
    /** Requests that the device not be removed. */
    U8 DoNotRemove  : 1;
    /**
     * Causes a visual indication showing that the device is active.
     */
    U8 RqstActive   : 1;
    /* Byte 3 */
    U8 Rsvd2        : 2;    /**<  Reserved */
    /** Requests that port B for the device be bypassed. */
    U8 EnableBypB   : 1;
    /** Requests that port A for the device be bypassed. */
    U8 EnableBypA   : 1;
    /** Requests that the device be turned off. */
    U8 DeviceOff    : 1;
    /**
     * Requests that the device slot be identified by a visual indication
     * showing that a fault is present in the device.
     */
    U8 RqstFault    : 1;
    U8 Rsvd3        : 2;    /**<  Reserved */
}SES_DEVICE_SLOT_ELEMENT_CONTROL_DATA, *PTR_SES_DEVICE_SLOT_ELEMENT_CONTROL_DATA;


/**
 * The control data from SES Control page for DEVICE SLOT elements.
 * (See "Device Slot control element" table)
 */
typedef __packed struct _SES_DEVICE_CONTROL_DATA
{
    /**
     * Common control data
     */
    SES_COMMON_CONTROL CommonCntrlBits;

    /**
     * The control data specific to DEVICE SLOT element.
     */
    SES_DEVICE_SLOT_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;
}SES_DEVICE_CONTROL_DATA, *PTR_SES_DEVICE_CONTROL_DATA;


/**
 * The specific status data for ARRAY DEVICE elements.
 * (See "Array Device Slot status element" table)
 */
typedef __packed struct _SES_ARRAY_DEVICE_ELEMENT_STATUS_DATA
{
    /* Byte 0 is the common status (SES_COMMON_STATUS) */
    /* Byte 1 */
    /**
     * Indicates a rebuild/remap of the array contents completed successfully.
     */
    U8 RRAbrt       : 1;
    /**
     * Indicates the device is participating in a rebuild/remap of array
     * contents.
     */
    U8 ReBldRemap   : 1;
    /** Indicates that device is a member of an array that has failed. */
    U8 InFailedArray: 1;
    /**
     * Indicates that device is participating in an array which would
     * be degraded or become unavailable if the device were removed.
     */
    U8 InCritArray  : 1;
    /**
     * Indicates that device is participating in an array consistency check.
     */
    U8 ConsChk      : 1;
    /** Indicates that the hot spare”indicator is turned on. */
    U8 HotSpare     : 1;
    /** Indicates that the“reserved device indicator is turned on. */
    U8 RsvdDev      : 1;
    /** Indicates that the“device okay”indicator is turned on. */
    U8 Ok           : 1;
    /* Byte 2 */
    /**
     * Indicates that the enclosure services process is using this device to
     * report the Enclosure Status diagnostic page.
     */
    U8 Report       : 1;
    /**
     * Indicates that the enclosure services process is identifying the element
     * by a visual indication because the RQST IDENT bit was set to one in the
     * control element.
     */
    U8 Ident        : 1;
    /**
     * Indicates that the device slot has been prepared for device removal.
     */
    U8 Rmv          : 1;
    /**
     * Indicates that the device slot has been prepared for device insertion.
     */
    U8 RdyToInsrt   : 1;
    /**
     * Indicates that Port B has been bypassed by request of the enclosure
     * services process.
     */
    U8 EnclsrBypB   : 1;
    /**
     * Indicates that Port A has been bypassed by request of the enclosure
     * services process.
     */
    U8 EnclsrBypA   : 1;
    /** Indicates the device should not be removed */
    U8 DontRmv      : 1;
    /**
     * Indicates that Port A has been bypassed by request of an app client.
     */
    U8 AppClntBypA  : 1;
    /* Byte 3 */
    /**
     * Indicates that Port B has been bypassed by request of the device.
     */
    U8 DevBypsdB    : 1;
    /**
     * Indicates that Port A has been bypassed by request of the device.
     */
    U8 DevBypsdA    : 1;
    /**
     * Indicates that Port B has been bypassed by request of the app client, the
     * device, or the enclosure.
     */
    U8 BypsdB       : 1;
    /**
     * Indicates that Port B has been bypassed by request of the enclosure
     * services process.
     */
    U8 BypsdA       : 1;
    /** Indicates that the device is turned off. */
    U8 DevOff       : 1;
    /**
     * Indicates that the RQST FAULT control bit has set to one, specifying that
     * the device slot be identified by a visual fault indication.
     */
    U8 FltRqstd     : 1;
    /**
     * Indicates that the enclosure or device has detected a fault and may be
     * displaying a visual indication of the fault condition.
     */
    U8 FltSnsed     : 1;
    /**
     * Indicates that Port B has been bypassed by request of an app client.
     */
    U8 AppClntBypB  : 1;
}SES_ARRAY_DEVICE_ELEMENT_STATUS_DATA, *PTR_SES_ARRAY_DEVICE_ELEMENT_STATUS_DATA;


/**
 * The specific control data for ARRAY DEVICE elements.
 * (See "Array Device Slot control element" table)
 */
typedef __packed struct _SES_ARRAY_DEVICE_ELEMENT_CONTROL_DATA
{
    /* Byte 0 is the common control (SES_COMMON_CONTROL) */
    /* Byte 1 */
    /**
     * Requests that the rebuild/remap abort”indicator be turned on
     */
    U8 RqstRRAbrt       : 1;
    /**
     * Requests that the rebuild/remap indicator be turned on.
     */
    U8 RqstRbldRmp      : 1;
    /**
     * Requests that the in failed array indicator be turned on.
     */
    U8 RqstInFailedArray: 1;
    /**
     * Requests that the in critical array indicator be turned on.
     */
    U8 RqstInCritArray  : 1;
    /**
     * Requests that the consistency check in progress”indicator be turned on.
     */
    U8 RqstConsChk      : 1;
    /**
     * Requests that the hot spare indicator be turned on.
     */
    U8 RqstHotSpare     : 1;
    /**
     * Requests that the“reserved device indicator be turned on.
     */
    U8 RqstRsvdDev      : 1;
    /**
     * Requests that the device okay indicator be turned on.
     */
    U8 RqstOK           : 1;
    /* Byte 2 */
    U8 Rsvd0            : 1;    /**< Reserved */
    /**
     * Requests that the enclosure services process identify the element
     * (i.e., the device slot) by a visual indication.
     */
    U8 RqstIdent        : 1;
    /**
     * Requests that the device slot be prepared for device removal.
     */
    U8 RqstRemove       : 1;
    /**
     * Requests that the device slot be prepared for device insertion.
     */
    U8 RqstInsert       : 1;
    /**
     * Requests that the device slot be identified by a visual indication that
     * a previously present device is missing (e.g., has been removed).
     */
    U8 RqstMissing      : 1;
    U8 Rsvd1            : 1;    /**<  Reserved */
    /** Requests that the device not be removed. */
    U8 DoNotRemove      : 1;
    /**
     * Causes a visual indication that the device is active.
     */
    U8 RqstActive       : 1;
    /* Byte 3 */
    U8 Rsvd2            : 2;    /**<  Reserved */
    /** Requests that port B for the device be bypassed. */
    U8 EnableBypB       : 1;
    /** Requests that port B for the device be bypassed. */
    U8 EnableBypA       : 1;
    /** Requests that the device be turned off.*/
    U8 DeviceOff        : 1;
    /**
     * Requests that the device slot be identified by a visual indication that a
     * fault is present in the device.
     */
    U8 RqstFault        : 1;
    U8 Rsvd3            : 2;    /**<  Reserved */
}SES_ARRAY_DEVICE_ELEMENT_CONTROL_DATA, *PTR_SES_ARRAY_DEVICE_ELEMENT_CONTROL_DATA;

/**
 * The control data from SES Control page for ARRAY DEVICE elements.
 * (See "Array Device Slot control element" table)
 */
typedef __packed struct _SES_ARRAY_DEVICE_CONTROL_DATA
{
    /**
     * Common control data
     */
    SES_COMMON_CONTROL CommonCntrlBits;

    /**
     * The control data specific to ARRAY DEVICE element.
     */
    SES_ARRAY_DEVICE_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;
}SES_ARRAY_DEVICE_CONTROL_DATA, *PTR_SES_ARRAY_DEVICE_CONTROL_DATA;


/**
 * The specific status data for POWER SUPPLY elements.
 * (See "Power Supply status element" table)
 */
typedef __packed struct _SES_POWER_SUPPLY_ELEMENT_STATUS_DATA
{
    /* Byte 0 is the common status (SES_COMMON_STATUS) */
    /* Byte 1 */
    U32 Rsvd        : 7;    /**< Reserved */
    /**
     * Indicates that the enclosure services process is identifying the element
     * by a visual indication
     */
    U32 Ident       : 1;
    /* Byte 2 */
    U32 Rsvd1       : 1;    /**< Reserved */
    /**
     * Indicates an overcurrent condition has been detected at the power supply
     * output.
     */
    U32 DCOvCurr    : 1;
    /**
     * Indicates an undervoltage condition has been detected at the power supply
     * output.
     */
    U32 DCUndrVolt  : 1;
    /**
     * Indicates an overvoltage condition has been detected at the power supply
     * output.
     */
    U32 DCOvVolt    : 1;
    U32 Rsvd2       : 4;    /**< Reserved */
    /* Byte 3 */
    /**
     * Indicates that the power supply is unable to supply the specified DC
     * power.
     */
    U32 DCFail      : 1;
    /**
     * Indicates that the power supply is not receiving the specified AC power.
     */
    U32 ACFail      : 1;
    /**
     * Indicates that the power supply has detected a temperature within the safe
     * operating temperature range, but above the normal operating temperature
     * range.
     */
    U32 TempWarn    : 1;
    /**
     * Indicates the power supply has detected a temperature above the safe
     * operating temperature range. The power supply may shut down.
     */
    U32 OvTempFail  : 1;
    /**
     * This bit when zero, indicates the power supply is providing its specified
     * output. Otherwise it means that power supply is off.
     */
    U32 Off         : 1;
    /**
     * Indicates that the power supply has been manually turned on or has been
     * requested to turn on by setting the RQST ON control bit to one.
     */
    U32 RqstedOn    : 1;
    /**
     * Indicates that the enclosure services process is identifying the element
     * with a visual failure indication
     */
    U32 Fail        : 1;
    /**
     * Indicates that the element may be replaced without removing power from the
     * subenclosure that contains the element.
     */
    U32 HotSwp      : 1;
}SES_POWER_SUPPLY_ELEMENT_STATUS_DATA, *PTR_SES_POWER_SUPPLY_ELEMENT_STATUS_DATA;


/**
 * The specific control data for POWER SUPPLY elements.
 * (See "Power Supply control element" table)
 */
typedef __packed struct _SES_POWER_SUPPLY_ELEMENT_CONTROL_DATA
{
    /* Byte 0 is the common control (SES_COMMON_CONTROL) */
    /* Byte 1 */
    U8 Rsvd         : 7;    /**< Reserved */
    /**
     * Requests that the enclosure services process identify the element by a
     * visual indication.
     */
    U8 RqstIdent    : 1;
    /* Byte 2 */
    U8 Rsvd0;               /**< Reserved */
    /* Byte 3 */
    U8 Rsvd1        : 5;    /**< Reserved */
    /** Requests that the power supply be turned on or remain on. */
    U8 RqstOn       : 1;
    /**
     * Requests that the enclosure services process enable a visual indication
     * that a failure is present in the element.
     */
    U8 RqstFail     : 1;
    U8 Rsvd2        : 1;    /**< Reserved */
}SES_POWER_SUPPLY_ELEMENT_CONTROL_DATA, *PTR_SES_POWER_SUPPLY_ELEMENT_CONTROL_DATA;

/**
 * The control data from SES Control page for POWER SUPPLY elements.
 * (See "Power Supply control element" table)
 */
typedef __packed struct _SES_POWER_SUPPLY_CONTROL_DATA
{
    /**
     * Common control data
     */
    SES_COMMON_CONTROL CommonCntrlBits;
    /**
     * POWER SUPPLY specific control data
     */
    SES_POWER_SUPPLY_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;
}SES_POWER_SUPPLY_CONTROL_DATA, *PTR_SES_POWER_SUPPLY_CONTROL_DATA;


/**
 * The specific status data for COOLING elements.
 * (See "Cooling status element" table)
 */
typedef __packed struct _SES_COOLING_ELEMENT_STATUS_DATA
{
    /* Byte 0 is the common status (SES_COMMON_STATUS) */
    /* Byte 1 */
    /**
     * Fields FanSpdMsb:FanSpdLsb indicate the actual fan speed in
     * revolutions per minute (rpm) when multiplied by a factor of 10.
     */
    U8 FanSpdMsb    : 3;
    U8 Rsvd         : 4;        /**< Reserved */
    /**
     * Indicates that the enclosure services process is identifying the element
     * by a visual indication.
     */
    U8 Ident        : 1;
    /* Byte 2 */
    /**
     * Fields FanSpdMsb:FanSpdLsb indicate the actual fan speed in
     * revolutions per minute (rpm) when multiplied by a factor of 10.
     */
    U8 FanSpdLsb;
    /* Byte 3 */
    /**
     * Indicates actual speed or rate of cooling on a scale of 8, where 0b
     * means fan stopped and 111b means highest speed.
     */
    U8 SpdCode      : 3;
    U8 Rsvd1        : 1;        /**< Reserved */
    /** Indicates that the cooling mechanism is not providing cooling. */
    U8 Off          : 1;
    /**
     * Indicates that the cooling mechanism has been manually
     * turned on or has been requested to be turned on by setting
     * the RQST ON control bit to one. */
    U8 RqstdOn      : 1;
    /**
     * Indicates that the enclosure services process is identifying
     * the element with a visual failure indication.
     */
    U8 Fail         : 1;
    /**
     * Indicates that the element may be replaced without
     * removing power from the subenclosure that contains
     * the element.
     */
    U8 HotSwp       : 1;
}SES_COOLING_ELEMENT_STATUS_DATA, *PTR_SES_COOLING_ELEMENT_STATUS_DATA;


/**
 * The specific control data for COOLING elements.
 * (See "Cooling control element" table)
 */
typedef __packed struct _SES_COOLING_ELEMENT_CONTROL_DATA
{
    /* Byte 0 is the common control (SES_COMMON_CONTROL) */
    /* Byte 1 */
    U8 Rsvd         : 7;    /**< Reserved */
    /**
     * Requests that the enclosure services process identify the element by a
     * visual indication.
     */
    U8 RqstIdent    : 1;
    /* Byte 2 */
    U8 Rsvd1;               /**< Reserved */
    /* Byte 3 */
    /**
     * Indicates requested speed or rate of cooling on a scale of 8, where 1b
     * means lowest speed and 111b means highest speed. 0b maintains current
     * speed.
     */
    U8 RqstdSpdCode : 3;
    U8 Rsvd2        : 2;    /**< Reserved */
    /**
     * Requests that the cooling mechanism be turned on or remain on.
     */
    U8 RqstOn       : 1;
    /**
     * Requests that the enclosure services process enable a visual indication
     * that a failure is present in the element.
     */
    U8 RqstFail     : 1;
    U8 Rsvd3        : 1;    /**< Reserved */
}SES_COOLING_ELEMENT_CONTROL_DATA, *PTR_SES_COOLING_ELEMENT_CONTROL_DATA;

/**
 * The control data from SES control page for COOLING elements.
 * (See "Cooling control element" table)
 */
typedef __packed struct _SES_COOLING_CONTROL_DATA
{
    /**
     * Common control data
     */
    SES_COMMON_CONTROL CommonCntrlBits;
    /**
     * Cooling element specific control data.
     */
    SES_COOLING_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;

}SES_COOLING_CONTROL_DATA, *PTR_SES_COOLING_CONTROL_DATA;


/**
 * The specific status data for ENCLOSURE elements.
 * (See "Enclosure status element" table)
 */
typedef __packed struct _SES_ENCLOSURE_ELEMENT_STATUS_DATA
{
    /* Byte 0 is the common status (SES_COMMON_STATUS) */
    /* Byte 1 */
    U8 Rsvd                 : 7;    /**< Reserved */
    /**
     * Indicates that the enclosure services process is identifying the element
     * by a visual indication.
     */
    U8 Ident                : 1;
    /* Byte 2 */
    /**
     * Indicates that a warning condition has been requested by an application
     * application client with the Enclosure Control diagnostic page.
     */
    U8 WarnInd              : 1;
    /**
     * Indicates that a failed condition has been requested by an application
     * client with the Enclosure Control diagnostic page.
     */
    U8 FailInd              : 1;
    /**
     * Indicates the amount of time until the enclosure's power is scheduled to
     * be removed.
     * - 0          : No power cycle is scheduled
     * - 1 to 60    : The enclosure is scheduled to begin a power cycle after
     *                  the indicated number of minutes.
     * - 63         : The enclosure is scheduled to begin a power cycle after
     *                   zero minutes.
     */
    U8 TimeUntilPowerCycle  : 6;
    /* Byte 3 */
    /**
     * Indicates that a warning condition has been requested by an app client
     * with the Enclosure Control diagnostic page.
     */
    U8 WarnReq              : 1;
    /**
     * Indicates that a failed condition has been requested by an app client with
     * the Enclosure Control diagnostic page.
     */
    U8 FailReq              : 1;
    /**
     * Indicates the amount of time that power is scheduled to remain off when
     * power is cycled.
     * - 0          : No power cycle is scheduled.
     * - 1 to 60    : Power is scheduled to be kept off for at least the
     *                   indicated number of minutes.
     * - 63         : Power is scheduled to be kept off until manually restored.
     */
    U8 RqstdPowerOffDuration: 6;
}SES_ENCLOSURE_ELEMENT_STATUS_DATA, *PTR_SES_ENCLOSURE_ELEMENT_STATUS_DATA;


/**
 * The specific control data for ENCLOSURE elements.
 * (See "Enclosure control element" table)
 */
typedef __packed struct _SES_ENCLOSURE_ELEMENT_CONTROL_DATA
{
    /* Byte 0 is the common control (SES_COMMON_CONTROL) */
    /* Byte 1 */
    U8 Rsvd             : 7;    /**< Reserved */
    /**
     * Requests that the enclosure services process identify the element by a
     * visual indication.
     */
    U8 RqstIdent        : 1;
    /* Byte 2 */
    /**
     * Requests that enclosure begin a power cycle after the specified number of
     * minutes after completing the SEND DIAGNOSTIC command. Valid range: 0 - 60.
     */
    U8 PowerCycleDelay  : 6;
    /**
     * Requests a new power cycle while a previous request is still active. It
     * overrides the previous request.
     * - 00b : No power cycle request.
     * - 01b : The enclosure shall begin a power cycle beginning when
     *             specified in the DELAY TO POWER CYCLE field for the
     *             duration specified in the POWER OFF DURATION field.
     * - 10b : The enclosure shall cancel any scheduled power cycle.
     * - 11b : Reserved.
     */
    U8 PowerCycleReq    : 2;
    /* Byte 3 */
    /** Enables a visual indication of enclosure warning. */
    U8 RqstWarn         : 1;
    /** Enables a visual indication of enclosure failure. */
    U8 RqstFail         : 1;
    /**
     * Indicates:
     * - 0 to 60 : The enclosure shall keep power off for at least the
     *                 specified number of minutes.
     * - 61 to 62 : Reserved.
     * - 63 : The enclosure shall keep power off until it is manually restored.
     */
    U8 PowerOffDuration : 6;
}SES_ENCLOSURE_ELEMENT_CONTROL_DATA, *PTR_SES_ENCLOSURE_ELEMENT_CONTROL_DATA;

/**
 * The control data from SES Control page for ENCLOSURE elements.
 * (See "Enclosure control element" table)
 */
typedef __packed struct _SES_ENCLOSURE_CONTROL_DATA
{
    /**
     * Common control data
     */
    SES_COMMON_CONTROL CommonCntrlBits;
    /**
     * Cooling element specific control data.
     */
    SES_ENCLOSURE_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;
}SES_ENCLOSURE_CONTROL_DATA, *PTR_SES_ENCLOSURE_CONTROL_DATA;


/**
 * The specific status data for TEMPERATURE SENSOR elements.
 * (See "Temperature Sensor status element" table)
 */
typedef __packed struct _SES_TEMP_SENSOR_ELEMENT_STATUS_DATA
{
    /* Byte 0 is the common status (SES_COMMON_STATUS) */
    /* Byte 1 */
    U8 Rsvd     : 6;    /**< Reserved */
    /**
     * Indicates that the enclosure services process is identifying the element
     * with a visual failure indication.
     */
    U8 Fail     : 1;
    /**
     * Indicates that the enclosure services process is identifying the element
     * by a visual indication.
     */
    U8 Ident    : 1;
    /* Byte 2 */
    /**
     * Indicates the temperature at the sensor in degrees Celsius, offset by
     * +20 degrees. The range of the value expresses a temperature between
     * -19 and +235 degrees Celsius. A value of 00h is reserved.
     */
    U8 Tempt;
    /* Byte 3 */
    /**
     * Indicates that the temperature is below the normal operating temperature
     * range or lower than the value indicated by the low warning threshold.
     */
    U8 UTWarn   : 1;
    /**
     * Indicates that the temperature is below the safe operating temperature
     * range or lower than the value indicated by the low critical threshold.
     */
    U8 UTFail   : 1;
    /**
     * Indicates that the temperature is above the normal operating temperature
     * range or higher than the value indicated by the high warning threshold.
     */
    U8 OTWarn   : 1;
    /**
     * Indicates that the temperature is above the safe operating temperature
     * range or higher than the value indicated by the high critical threshold.
     */
    U8 OTFail   : 1;
    U8 Rsvd1    : 4;    /**< Reserved */
}SES_TEMP_SENSOR_ELEMENT_STATUS_DATA, *PTR_SES_TEMP_SENSOR_ELEMENT_STATUS_DATA;


/**
 * The specific control data for TEMPERATURE SENSOR element.
 * (See "Temperature Sensor control element" table)
 */
typedef __packed struct _SES_TEMP_SENSOR_ELEMENT_CONTROL_DATA
{
    /* Byte 0 is the common control (SES_COMMON_CONTROL) */
    /* Byte 1 */
    U8 Rsvd         : 6;    /**< Reserved */
    /**
      * Requests that the enclosure services process enable
      * a visual indication that a failure is present in the element.
      */
    U8 RqstFail     : 1;
    /**
      * Requests that the enclosure services process
      * identify the element by a visual indication.
      */
    U8 RqstIdent    : 1;
    /* Bytes 2-3 */
    U16 Rsvd1;              /**< Reserved */
}SES_TEMP_SENSOR_ELEMENT_CONTROL_DATA, *PTR_SES_TEMP_SENSOR_ELEMENT_CONTROL_DATA;

/**
 * The control data from SES Control page for TEMPERATURE SENSOR elements.
 * (See "Temperature Sensor control element" table)
 */
typedef __packed struct _SES_TEMP_SENSOR_CONTROL_DATA
{
    /**
     * Common control data
     */
    SES_COMMON_CONTROL CommonCntrlBits;

    /**
     * Temperature sensor specific control data.
     */
    SES_TEMP_SENSOR_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;

}SES_TEMP_SENSOR_CONTROL_DATA, *PTR_SES_TEMP_SENSOR_CONTROL_DATA;


/**
 * The specific status data for VOLTAGE SENSOR elements.
 * (See "Voltage Sensor status element" table)
 */
typedef __packed struct _SES_VOLTAGE_SENSOR_ELEMENT_STATUS_DATA
{
    /* Byte 0 is the common status (SES_COMMON_STATUS) */
    /* Byte 1 */
    /**
     * Indicates that the sensed voltage is below the low critical threshold.
     */
    U8 CRITUnder    : 1;
    /**
     * Indicates that the sensed voltage is above the high critical threshold.
     */
    U8 CRITOver     : 1;
    /**
     * Indicates that the sensed voltage is below the low warning threshold.
     */
    U8 WarnUnder    : 1;
    /**
     * Indicates that the sensed voltage is above the high warning threshold.
     */
    U8 WarnOver     : 1;
    U8 Rsvd         : 2;    /**< Reserved */
    /**
     * Indicates that the enclosure services process is identifying the element
     * with a visual failure indication.
     */
    U8 Fail         : 1;
    /**
     * Indicates that the enclosure services process is identifying the element
     * by a visual indication.
     */
    U8 Ident        : 1;
    /* Bytes 2-3 */
    /**
     * Indicates the voltage detected by the voltage sensor, measured in units
     * of 10 millivolts. AC voltages are measured in volts AC, RMS.
     * The value is expressed as a 16-bit number using 2's complement
     * notation to indicate negative numbers.
     */
    U16 Voltage;
}SES_VOLTAGE_SENSOR_ELEMENT_STATUS_DATA,
 *PTR_SES_VOLTAGE_SENSOR_ELEMENT_STATUS_DATA;


/**
 * The specific control data for VOLTAGE SENSOR elements.
 * (See "Voltage Sensor control element" table)
 */
typedef __packed struct _SES_VOLTAGE_SENSOR_ELEMENT_CONTROL_DATA
{
    /* Byte 0 is the common control (SES_COMMON_CONTROL) */
    /* Byte 1 */
    U8 Rsvd     : 6;    /**< Reserved */
    /**
     * Requests that the enclosure services process enable a visual indication
     * that a failure is present in the element.
     */
    U8 RqstFail : 1;
    /**
     * Requests that the enclosure services process identify the element by a
     * visual indication.
     */
    U8 RqstIdent: 1;
    /* Bytes 2-3 */
    U16 Rsvd1;          /**< Reserved */
}SES_VOLTAGE_SENSOR_ELEMENT_CONTROL_DATA,
 *PTR_SES_VOLTAGE_SENSOR_ELEMENT_CONTROL_DATA;

/**
 * The control data from SES Control page for VOLTAGE SENSOR elements.
 * (See "Voltage Sensor control element" table)
 */
typedef __packed struct _SES_VOLTAGE_SENSOR_CONTROL_DATA
{
    /**
     * Common control data
     */
    SES_COMMON_CONTROL CommonCntrlBits;

    /**
     * Voltage sensor specific control data.
     */
    SES_VOLTAGE_SENSOR_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;

}SES_VOLTAGE_SENSOR_CONTROL_DATA, *PTR_SES_VOLTAGE_SENSOR_CONTROL_DATA;


/**
 * The specific status data for CURRENT SENSOR elements.
 * (See "Current Sensor status element" table)
 */
typedef __packed struct _SES_CURRENT_SENSOR_ELEMENT_STATUS_DATA
{
    /* Byte 0 is the common status (SES_COMMON_STATUS) */
    /* Byte 1 */
    U8 Rsvd         : 1;    /**< Reserved */
    /**
     * Indicates that the sensed current is above the high critical threshold.
     */
    U8 CritOver     : 1;
    U8 Rsvd1        : 1;    /**< Reserved */
    /**
     * Indicates that the sensed current is above the high warning treshold.
     */
    U8 WarnOver     : 1;
    U8 Rsvd2        : 2;    /**< Reserved */
    /**
     * Indicates that the enclosure services process is identifying the element
     * with a visual failure indication.
     */
    U8 Fail         : 1;
    /**
     * Indicates that the enclosure services process is identifying the element
     * by a visual indication.
     */
    U8 Ident        : 1;
    /* Bytes 2-3 */
    /**
     * Indicates the current detected by the current sensor, measured in units
     * of 10 milliamps. AC currents are measured in RMS amps. The value is
     * expressed as a 16-bit number using 2's complement notation to indicate
     * negative numbers for DC current.
     */
    U16 Current;
}SES_CURRENT_SENSOR_ELEMENT_STATUS_DATA,
 *PTR_SES_CURRENT_SENSOR_ELEMENT_STATUS_DATA;


/**
 * The specific control data for CURRENT SENSOR elements.
 * (See "Current Sensor control element" table)
 */
typedef __packed struct _SES_CURRENT_SENSOR_ELEMENT_CONTROL_DATA
{
    /* Byte 0 is the common control (SES_COMMON_CONTROL) */
    /* Byte 1 */
    U8 Rsvd     : 6;    /**< Reserved */
    /**
     * Requests that the enclosure services process enable a visual indication
     * that a failure is present in the element.
     */
    U8 RqstFail : 1;
    /**
     * Requests that the enclosure services process identify the element by a
     * visual indication.
     */
    U8 RqstIdent: 1;
    /* Bytes 2-3 */
    U16 Rsvd1;          /**< Reserved */
}SES_CURRENT_SENSOR_ELEMENT_CONTROL_DATA,
 *PTR_SES_CURRENT_SENSOR_ELEMENT_CONTROL_DATA;

/**
 * The control data from SES Control page for CURRENT SENSOR elements.
 * (See "Current Sensor control element" table)
 */
typedef __packed struct _SES_CURRENT_SENSOR_CONTROL_DATA
{
    /**
     * Common control data
     */
    SES_COMMON_CONTROL CommonCntrlBits;

    /**
     * Current sensor specific control data.
     */
    SES_CURRENT_SENSOR_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;
}SES_CURRENT_SENSOR_CONTROL_DATA, *PTR_SES_CURRENT_SENSOR_CONTROL_DATA;


/**
 * The status data for a UPS element.
 * (See "Uninterruptible Power Supply status element" table)
 */
typedef __packed struct _SES_UPS_ELEMENT_STATUS_DATA
{
    /* Byte 0 is the common status (SES_COMMON_STATUS) */
    /* Byte 1 */
    /**
     * Indicates the amount of time in minutes for which the battery is capable
     * of providing power in the event of an AC supply failure.
     * - 00h        : Battery is discharged or the battery status is unknown.
     * - 01h to FFh : Battery has at least the indicated number of
     *                      minutes of capacity remaining.
     */
    U8 BatteryStatus;

    /* Byte 2 */
    /**
     * Indicates that the interface from the enclosure service process to the
     * uninterruptible power supply has failed.
     */
    U8 InterfaceFail : 1;
    /**
     * Indicates that the uninterruptible power supply is unable to provide
     * output power for the number of minutes specified by the LOW WARNING
     * THRESHOLD field or a vendor-specific default time.
     */
    U8 Warning       : 1;
    /**
     * Indicates that the uninterruptible power supply has failed and is not able
     * to provide power.
     */
    U8 UpsFailure    : 1;
    /**
     * Indicates that the DC line voltage has failed.
     */
    U8 DcFailure     : 1;
    /**
     * Indicates that the AC line voltage has failed.
     */
    U8 AcFailure     : 1;
    /**
     * Indicates that the quality of the AC line voltage is outside its
     * specified range.
     */
    U8 AcQuality     : 1;
    /**
     * Indicates that the AC line voltage is higher than its specified range.
     */
    U8 AcHigh        : 1;
    /**
     * Indicates that the AC line voltage is lower than its specified range.
     */
    U8 AcLow         : 1;

    /* Byte 3 */
    /**
     * Indicates that the battery is approaching a failure condition.
     */
    U8 BatteryPF      : 1;
    /**
     * Indicates that the battery has failed.
     */
    U8 BatteryFailure : 1;
    U8 Reserved       : 4;    /**< Reserved */
    /**
     * Indicates that the enclosure services process is identifying the element
     * with a visual failure indication.
     */
    U8 Fail           : 1;
    /**
     * Indicates that the enclosure services process is identifying the element
     * by a visual indication.
     */
    U8 Ident          : 1;
}SES_UPS_ELEMENT_STATUS_DATA, *PTR_SES_UPS_ELEMENT_STATUS_DATA;

/**
 * The UPS specific control data for UPS elements.
 * (See "Uninterruptible Power Supply control element" table)
 */
typedef __packed struct _SES_UPS_ELEMENT_CONTROL_DATA
{
    /* Byte 0 is the common control (SES_COMMON_CONTROL) */
    /* Bytes 1-2 */
    U16 Reserved1;          /**< Reserved */
    /* Byte 3 */
    U8 Rsvd         : 6;    /**< Reserved */
    /**
     * Requests that the enclosure services process enable a visual indication
     * that a failure is present in the element.
     */
    U8 RqstFail     : 1;
    /**
     * Requests that the enclosure services process identify the element by a
     * a visual indication.
     */
    U8 RqstIdent    : 1;
} SES_UPS_ELEMENT_CONTROL_DATA, *PTR_SES_UPS_ELEMENT_CONTROL_DATA;

/**
 * The SES Control page data for UPS elements.
 * (See "Uninterruptible Power Supply control element" table)
 */
typedef __packed struct _SES_UPS_CONTROL_DATA
{
    /**
     * Common control data
     */
    SES_COMMON_CONTROL CommonCntrlBits;

    /**
     * UPS specific control data.
     */
    SES_UPS_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;

} SES_UPS_CONTROL_DATA, *PTR_SES_UPS_CONTROL_DATA;


/**
 * The specific status data for CONNECTOR elements.
 * (See "SAS Connector status element" table)
 */
typedef __packed struct _SES_CONNECTOR_ELEMENT_STATUS_DATA
{
    /* Byte 0 is the common status (SES_COMMON_STATUS) */
    /* Byte 1 */
    /**
     * Indicates the type of connector:
     * - 00h        : No information.
     * - 01h        : SAS 4x receptacle external connector.
     * - 02h        : Mini SAS 4x receptacle external connector.
     * - 03h to 0Eh : Reserved for external connectors.
     * - 0Fh        : Vendor-specific external connector.
     * - 10h        : SAS 4i plug internal connector.
     * - 11h        : Mini SAS 4i receptacle internal connector.
     * - 12h to 1Fh : Reserved for internal wide connectors.
     * - 20h        : SAS Drive receptacle.
     * - 21h        : SATA host plug.
     * - 22h        : SAS Drive plug.
     * - 23h        : SATA device plug.
     * - 24h to 2Eh : Reserved for internal connectors to end devices.
     * - 2Fh        : SAS virtual connector.
     * - 30h to 3Eh : Reserved for internal connectors.
     * - 3Fh        : Vendor-specific internal connector.
     * - 40h to 6Fh : Reserved.
     * - 70h to 7Fh : Vendor specific.
     */
    U8 ConnectorType    : 7;
    /**
     * Indicates that the enclosure services process is identifying the element
     * by a visual indication.
     */
    U8 Ident            : 1;
    /* Byte 2 */
    /**
     * Indicates the physical link in the connector represented by this element.
     * A CONNECTOR PHYSICAL LINK field set to FFh indicates that the element
     * represents the entire connector, not just one physical link in the
     * connector.
     */
    U8 ConnectorPhysicalLink;
    /* Byte 3 */
    U8 Rsvd1            : 6;    /**< Reserved */
    /**
     * Indicates that the enclosure services process is identifying
     * the element with a visual failure indication.
     */
    U8 Fail             : 1;
    /**
     * Indicates whether the connector is mated.
     */
    U8 Mated            : 1;
}SES_CONNECTOR_ELEMENT_STATUS_DATA, *PTR_SES_CONNECTOR_ELEMENT_STATUS_DATA;


/**
 * The specific control data for CONNECTOR elements.
 * (See "SAS Connector control element" table)
 */
typedef __packed struct _SES_CONNECTOR_ELEMENT_CONTROL_DATA
{
    /* Byte 0 is the common control (SES_COMMON_CONTROL) */
    /* Byte 1 */
    U8 Rsvd     : 7;    /**< Reserved */
    /**
     * Requests that the enclosure services process
     * identify the element by a visual indication.
     */
    U8 RqstIdent: 1;
    /* Byte 2 */
    U8 Rsvd0;           /**< Reserved */
    /* Byte 3 */
    U8 Rsvd1    : 6;    /**< Reserved */
    /**
     * Requests that the enclosure services process enable
     * a visual indication that a failure is present in the element.
     */
    U8 RqstFail : 1;
    U8 Rsvd2    : 1;    /**< Reserved */
}SES_CONNECTOR_ELEMENT_CONTROL_DATA, *PTR_SES_CONNECTOR_ELEMENT_CONTROL_DATA;

/**
 * The control data from SES Control page for connectors.
 * (See "SAS Connector control element" table)
 */
typedef __packed struct _SES_CONNECTOR_CONTROL_DATA
{
    /**
     * Common control data
     */
    SES_COMMON_CONTROL CommonCntrlBits;

    /**
     * Connector specific control data.
     */
    SES_CONNECTOR_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;
}SES_CONNECTOR_CONTROL_DATA, *PTR_SES_CONNECTOR_CONTROL_DATA;


/**
 * The specific status data for Enclosure services controller electronics
 * elements.
 * (See "Enclosure Services Controller Electronics status element" table)
 */
typedef __packed struct _SES_ESCE_ELEMENT_STATUS_DATA
{
    /* Byte 0 is the common status (SES_COMMON_STATUS) */
    /* Byte 1 */
    U8 Rsvd     : 6;    /**< Reserved */
    /**
     * Indicates that the enclosure services process is identifying the element
     * with a visual failure indication.
     */
    U8 Fail     : 1;
    /**
     * Indicates that the enclosure services process is identifying the element
     * by a visual indication.
     */
    U8 Ident    : 1;
    /* Byte 2 */
    /**
     * Indicates that the processor circuitry described by this status element
     * is the active enclosure services process for the subenclosure.
     */
    U8 Report   : 1;
    U8 Rsvd1    : 7;    /**< Reserved */
    /* Byte 3 */
    U8 Rsvd2    : 7;    /**< Reserved */
    /**
     * Indicates that the element may be replaced without removing power from the
     * subenclosure that contains the element.
     */
    U8 HotSwap  : 1;
}SES_ESCE_ELEMENT_STATUS_DATA, *PTR_SES_ESCE_ELEMENT_STATUS_DATA;


/**
 * The specific control data for Enclosure services controller electronics
 * elements.
 * (See "Enclosure Services Controller Electronics control element" table)
 */
typedef __packed struct _SES_ESCE_ELEMENT_CONTROL_DATA
{
    /* Byte 0 is the common control (SES_COMMON_CONTROL) */
    /* Byte 1 */
    U8 Rsvd             : 6;    /**< Reserved */
    /**
     * Requests that the enclosure services process enable a visual indication
     * that a failure is present in the element.
     */
    U8 RqstFail         : 1;
    /**
     * Requests that the enclosure services process identify the element by a
     * visual indication.
     */
    U8 RqstIdent        : 1;
    /* Byte 2 */
    U8 SelectElement    : 1;
    U8 Rsvd1            : 7;    /**< Reserved */
    /* Byte 3 */
    U8 Rsvd2;                   /**< Reserved */
}SES_ESCE_ELEMENT_CONTROL_DATA, *PTR_SES_ESCE_ELEMENT_CONTROL_DATA;

/**
 * The control data from SES Control page for Enclosure services controller
 * electronics elements.
 * (See "Enclosure Services Controller Electronics control element" table)
 */
typedef __packed struct _SES_ESCE_CONTROL_DATA
{
    /**
     * Common control data
     */
    SES_COMMON_CONTROL CommonCntrlBits;

    /**
     * element specific control data.
     */
    SES_ESCE_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;

}SES_ESCE_CONTROL_DATA, *PTR_SES_ESCE_CONTROL_DATA;

/*** End of status/control data ************************************************/



/**
 * The CDB for SCSI RECEIVE DIAGNOSTIC RESULTS COMMAND.
 * (See "RECEIVE DIAGNOSTIC RESULTS command" table in SCSI Primary Commands SPC-5)
 */
typedef __packed struct _RECEIVE_DIAG_RESLT_COMMAND
{
    /* Byte 0 */
    U8 OpCode;        /**< Operation code. Always set to 1Ch. */
    /* Byte 1 */
    U8 PCV    : 1;    /**< Page code valid. */
    U8 Rsvd   : 7;    /**< Reserved */
    /* Byte 2 */
    /**
     * Device server returns the diagnostic page specified in the PAGE CODE
     * field. This happens only if page code valid bit is set.
     */
    U8 PageCode;
    /* Byte 3-4 */
    /**
     * Specifies the maximum number of bytes or blocks that an application client
     * has allocated in the Data-In Buffer.
     */
    U16 AllocLen;
    /* Byte 5 */
    /**
     * Specifies whether a normal auto contingent allegiance (NACA) is
     * established if the command terminates with CHECK CONITION status.
     */
    U8 Cntrl;
}RECEIVE_DIAG_RESLT_COMMAND, *PTR_RECEIVE_DIAG_RESLT_COMMAND;

/**
 * The CDB for SCSI SEND DIAGNOSTIC COMMAND.
 * (See "SEND DIAGNOSTIC command" table in SCSI Primary Commands SPC-5)
 */
typedef __packed struct _SEND_DIAG_COMMAND
{
    /* Byte 0 */
    U8 OpCode;          /**< Operation code. Always set to 1Dh. */
    /* Byte 1 */
    /**
     * Requests that the device server may perform a default self-test that
     * affects the user accessible medium on the logical unit.
     */
    U8 UnitOffL : 1;
    /**
     * Requests that the device server may perform a default self-test that
     * affects any logical unit in the SCSI target device.
     */
    U8 DevOffL  : 1;
    /**
     * Specifies whether the device server shall perform the default self-test.
     */
    U8 SelfTest : 1;
    U8 Rsvd     : 1;    /**< Reserved */
    /**
     * Page Format. Specifies the format of any parameter list sent by the
     * application client for a SEND DIAGNOSTIC command.
     */
    U8 PF       : 1;
    /**
     * Specifies:
     * - 000b : This value is used if an operation not described in this table is
     *             being requested.
     * - 001b : Background short self-test
     * - 010b : Background extended self-test
     * - 011b : Reserved
     * - 100b : Abort background self-test
     * - 101b : Foreground short self-test
     * - 110b : Foreground extended self-test
     * - 111b : Reserved
     */
    U8 SelfTestCode: 3;
    /* Byte 2 */
    U8 Rsvd0;           /**< Reserved */
    /* Byte 3-4 */
    /**
     * Specifies the length in bytes of the parameter list to be transferred from
     * the application client Data-Out Buffer to the device server.
     */
    U16 ParamListLen;
    /* Byte 5 */
    /**
     * Specifies whether a normal auto contingent allegiance (NACA) is
     * established if the command terminates with CHECK CONDITION status.
     */
    U8 Cntrl;
}SEND_DIAG_COMMAND, *PTR_SEND_DIAG_COMMAND;


/**
 * The additional status info header with EIP=1.
 * (See "Additional Element Status descriptor with the EIP bit set to one" table)
 */
typedef __packed struct _SES_ADDTNL_STATUS_INFO_GENERIC_HDR_EIP1
{
    /* Byte 0 */
    /**
     * Identifies the protocol of the device being described by the Additonal
     * Element Status descriptor.
     */
    U8 ProtoIdent   : 4;
    /** Indicates whether element index is present. Always set to 1b. */
    U8 EIP          : 1;
    U8 Rsvd         : 2;    /**< Reserved */
    /**
     * Indicates that the contents of the protocol-specific information are
     * invalid.
     */
    U8 Invalid      : 1;
    /* Byte 1 */
    /**
     * Indicates the number of bytes that follow in the Additional Element Status
     * descriptor.
     */
    U8 DescLen;
    /* Byte 2 */
    /**
     * Element Includes Overall Elements field indicates whether the values in
     * the ElemIndex field, and the Connector/Other Element Index fields in other
     * structs, include or exclude the overall status elements in their counts.
     * The EIIOE field should be set to 01b.
     */
    U8 Eiioe        : 2;
    U8 Rsvd0        : 6;    /**< Reserved */
    /* Byte 3 */
    /**
     * Indicates the index of the status element that this descriptor describes.
     */
    U8 ElemIndx;
}SES_ADDTNL_STATUS_INFO_GENERIC_HDR_EIP1,
 *PTR_SES_ADDTNL_STATUS_INFO_GENERIC_HDR_EIP1;


/**
 * The additional status info protocol specific header for PCIe protocol.
 * (See "Additional Element Status descriptor protocol-specific information for
 * NVMe" table)
 */
typedef __packed struct _SES_ADDTNL_STATUS_INFO_PROTOCOL_SPECIFIC_DATA_PCIE
{
    /* Byte 0 */
    /** Indicates how many physical PCIe ports are in the port descriptor list. */
    U8 NumPorts;
    /* Byte 1 */
    /** Indicates that all physical PCIe ports may or may not be described. */
    U8 NotAllPorts  : 1;
    U8 Rsvd         : 4;    /**< Reserved */
    /** Protocol type. Always set to 001b (SES_PCIE_PROTOCOL_TYPE). */
    U8 ProtocolType : 3;
    /* Byte 2 */
    U8 Rsvd0;               /**< Reserved */
    /* Byte 3 */
    /** Indicates the number of the device slot, if any. */
    U8 DeviceSlotNum;
    /* Bytes 4-5 */
    U16 Rsvd1;
    /* Bytes 6-7 */
    /** Vendor ID or 0xFFFF if ID is not reported. */
    U16 VendorId;
    /* Bytes 8-27 */
    /**
     * ASCII data identifying the serial number for the NVMe subsystem or ASCII
     * spaces if not reported.
     */
    U8 SerialNum[20];
    /* Bytes 28-67 */
    /**
     * ASCII data identifying the model number for the NVMe subsystem or ASCII
     * spaces if not reported.
     */
    U8 ModelNum[40];
}SES_ADDTNL_STATUS_INFO_PROTOCOL_SPECIFIC_DATA_PCIE,
 *PTR_SES_ADDTNL_STATUS_INFO_PROTOCOL_SPECIFIC_DATA_PCIE;


/**
 * Information corresponding to the additional status info for DEVICE and
 * ARRAY DEVICE elements.
 * This version of the structure uses the protocol-specific field for PCIe.
 * (See "Additional Element Status descriptor with the EIP bit set to one" table)
 */
typedef struct _SES_ADTNL_STAT_INFO_DEVICE_ARRAY_DEVICE_PCIE
{
    /**
     * Generic header, EIP == 1.
     */
    SES_ADDTNL_STATUS_INFO_GENERIC_HDR_EIP1 GenericHdrEIP1;

    /**
     * Protocol specific fields.
     */
    SES_ADDTNL_STATUS_INFO_PROTOCOL_SPECIFIC_DATA_PCIE ProtocolSpecific;

    /**
     * Descriptors list for Ports.
     */
    PTR_SES_NVME_PORT_DESCRIPTOR PtrPortStatusList;
}SES_ADTNL_STAT_INFO_DEVICE_ARRAY_DEVICE_PCIE,
 *PTR_SES_ADTNL_STAT_INFO_DEVICE_ARRAY_DEVICE_PCIE;


/**
 * The element type descriptor. (See "Type descriptor header format" table)
 */
typedef struct _SES_ELEMENT_TYPE_DESCRIPTOR
{
    /**
     * Element type SES code. (See "Element type codes" table)
     */
    U8 Type;
    /**
     * Number of possible element objects in sub enclosure
     */
    U8 NumElem;
    /**
     * ID of sub enclosure
     */
    U8 SubEnclsrId;
    /**
     * Description Text length of element type.
     */
    U8 TypeDescTxtLen;
}SES_ELEMENT_TYPE_DESCRIPTOR, *PTR_SES_ELEMENT_TYPE_DESCRIPTOR;


/**
 * The download microcode status descriptor.
 * (See "Download microcode status descriptor format" table)
 */
typedef struct _SES_DOWNLOAD_MICROCODE_STATUS_DESC
{
    U8 Reserved;    /**< Reserved */
    /**
     * Sub enclosure identifier
     */
    U8 SubEnclosureId;
    /**
     * Download microcode status
     */
    U8 DownloadMicroCodeStatus;
    /**
     * Download microcode additional status
     */
    U8 DownloadMicrocodeAdditionalStatus;
    /**
     * Max size of microcode accepted.
     */
    U32 MaxSizeMicroCode;
    U8 Rsvd[3];     /**< Reserved */
    /**
     * Expected buffer id.
     */
    U8 ExpectedBufferId;
    /**
     * Expected microcode buffer offset.
     */
    U32 ExpectedBufferOffset;
}SES_DOWNLOAD_MICROCODE_STATUS_DESC, *PTR_SES_DOWNLOAD_MICROCODE_STATUS_DESC;


/**@}*/
#endif

