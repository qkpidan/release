/***************************************************************************
 *                                                                         *
 *  (c) 2008-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesGeneric.h
 *          Title:  SES declarations used by the SES Generic block code.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 12, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  10/24/23  GS    DCSG01549165: Added SES page 4 bytes alignment macro
 *  09/27/22  AD    DCSG01329108: CSET of DCSG01322177: Increased the SES thread 
 *                                stack size to 2K
 *  06/23/20  JA    DCSG00227701: Added numElements in SES_ELEMENT_TYPE_LIST
 *                  and removed VirtualSlotByHost from SES_PROCESS_DESC.
 *  05/29/19  VP    PEXSW-1204: Add Doxygen module description
 *  12/10/18  VP    PEXSW-602: Fixed typo.
 *  02/06/18  BP    SCGCQ00997156: Removed unused elements.
 *  11/02/17  BP    SCGCQ01470849: Deactivated SES_EXPANDER_ELEMENT.
 *  05/22/17  BP    SCGCQ01350542: Added LastSendDiagPageCode field.
 *  03/16/17  BP    SCGCQ01301444: Removed sesGenericCopyStatusUpdate().
 *                  Added sesGenericPerformStatUpdate().
 *  07/11/16  BP    SCGCQ01049474: Updated naming for ports and PCIE structs.
 *  06/02/16  BP    SCGCQ01078981: Extended EIIOE field to two bits. Moved
 *                  SES spec defines to sesProtocolSpecific.h
 *  05/23/16  BP    SCGCQ01079106: Renamed callback function types.
 *  05/11/16  BP    SCGCQ01040143: Removed mfgConfig.h include.
 *  04/26/16  BP    SCGCQ01049484: Added target masking. Updated terminology.
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT elements to SCSI.
 *  03/28/16  BP    SCGCQ01046330: Removed SourcePhy and SourceZoningGroup
 *                  members from SES_ACCESS_CONTROL.
 *  01/18/16  BP    SCGCQ01013854: Added EIIOE bit support
 *  12/17/15  BP    SCGCQ00995324: Removed SES_SUPPORT_ #ifdefs. Consolidated
 *                  both SES mutexes to HndlDataSesMutex.
 *  12/09/15  BP    SCGCQ00983750: Replaced SES_COMMON_ELEMENT_OBJECT_DESC
 *                  with SES_ELEMENT_TYPE_LIST. Vastly reduced
 *                  SES_SUB_ENCLOSURE_DESC. Eliminated SES_PHY_DESC in favor
 *                  of a U8 array.
 *  11/20/15  BP    SCGCQ00954322: Reorganized _NUM_BYTES definitions. Moved
 *                  page definitions to sesProtocolSpecific.h. Renamed
 *                  SES_PARSER_ERROR structure to SES_PARSER_STATUS.
 *  11/11/15  BP    SCGCQ00949233: Modified subenclosure descriptor to be a
 *                  single subenclosure rather than a list.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the declarations used by the SES Generic block code.
 *-------------------------------------------------------------------------
 */
#ifndef _SES_GENERIC
#define _SES_GENERIC

#include "stdio.h"
#include "string.h"
#include "haliApi.h"
#include "scsi3.h"
#include "sesDataTypes.h"
#include "sesProtocolSpecific.h"
#include "sesApi.h"
#include "sesManufacturingPage.h"
#include "sesLogging.h"
#include "scsiUnitAttention.h" /* For SCSI_MAX_TARGET_ID */

/* For SES, we need SCSI command handler */
#include "scsiCmdHandler.h"

/** @addtogroup sesGeneric SES Generic API
 *
 * SES Generic API contains structure definitions and functions necessary
 * to interface with SES Generic block module
 *
 *  @{ */


/* Parser specific defines:
 * These defines are used by the manufacturing page parser.
 * The defines are coupled to the format of the manufacturing page. */

/* Layout for SES_MFG_PAGE_ID_ENCLOSURE config page */
#define SES_CFG_STATUS_UPDATE_INTERVAL_NUM_BYTES    2
#define SES_CFG_NUM_SUPPORTED_TYPES_NUM_BYTES       1
//      SUPPORTED ELEMENT TYPES                     X
#define SES_CFG_VENDOR_SPECIFIC_DATA_LEN_NUM_BYTES  1
//      VENDOR SPECIFIC DATA                        X
#define SES_CFG_NUM_SUPPORTED_DIAG_PAGE_NUM_BYTES   2
//      SUPPORTED DIAG PAGES                        X
#define SES_CFG_EIIOE_NUM_BYTES                     1


/* Layout for all Element headers */
#define SES_ELHDR_ELEMENT_TYPE_NUM_BYTES            1  // see "Element type codes"
#define SES_ELHDR_NUM_ELEMENTS_NUM_BYTES            1
#define SES_ELHDR_TEXT_DESC_LEN_NUM_BYTES           1
//      TEXT DESCRIPTION                            X
#define SES_ELHDR_PERIPHERAL_LEN_NUM_BYTES          1
//      PERIPHERAL DATA                             X


/* Layout for all Elements */
#define SES_ELE_SUB_ENCLSR_ID_NUM_BYTES             1
#define SES_ELE_NOT_ALL_PORTS_NUM_BYTES             1 // Array/device/connector only
#define SES_ELE_DEVICE_SLOT_NUM_BYTES               1 // Array/device/connector only
#define SES_ELE_NUM_PORTS_NUM_BYTES                 1 // Array/device/connector only
//      PORT IDENTIFIERS                            X // Array/device/connector only
#define SES_ELE_THRESHOLD_DATA_NUM_BYTES            4 // Non array/device/connector only
#define SES_ELE_ELEM_TXT_LEN_NUM_BYTES              1
//      ELEMENT TEXT (NAME)                         X
#define SES_ELE_MON_CNTRL_DATA_LEN_NUM_BYTES        1
//      MONITOR/CONTROL DATA                        X
#define SES_ELE_COMM_PROTO_INFO_LEN_NUM_BYTES       1 // Non array/device/connector only
//      COMMUNICATION PROTOCOL INFO                 X // Non array/device/connector only


#define SES_MON_CNTRL_INFO_SZ_NUM_BYTES  1
#define SES_COMM_PROTO_INFO_SZ_NUM_BYTES 1
/* Byte alignment in SES element page.
 */
#define SES_ELEMENT_PAGE_BYTE_ALIGN 4
/*
 * Macros for Supported Diag Pages feature
 */
#define SES_PAGE_DISABLE       0
#define SES_PAGE_ENABLE        1
#define SES_PAGE_CODE_INDEX    0
#define SES_PAGE_ENABLE_INDEX  1
#define SES_SUPPORTED_PAGES_COUNT( PageList ) ( sizeof( PageList ) / 2 )
#define IS_SES_DIAG_PAGE( PageCode ) ( ( PageCode >= 0x01 ) && ( PageCode <= 0x2F ) )

/** Macro for checking if SES element is visible to host */
#define IS_SES_VISIBLE( TargetMask, SesTargetId )  ((TargetMask & ((U32)1 << SesTargetId)) != 0)


/* Defines for use in nickname diag page processing */
#define SUBENCLSR_NICKNAME_FIX_HEADER_SIZE      4
#define SUBENCLSR_NICKNAME_BUFFER_LENGTH        0x24
#define SUBENCLSR_NICKNAME_NN_FIELD_ERR         8
#define SUBENCLSR_NICKNAME_GENERATION_CODE_ERR  4
#define SUBENCLSR_NICKNAME_PAGE_LENGTH_ERR      2
#define SUBENCLSR_NICKNAME_ENCLSRNUM_ERR        1
#define SUBENCLSR_NICKNAME_DEFAULT_LANGUAGE     0

/** Minimum page ID for vendor-specific Diagnostic pages. */
#define SES_VENDOR_SPECIFIC_PAGE_ID_MIN       0x80
/** Maximum page ID for vendor-specific Diagnostic pages. */
#define SES_VENDOR_SPECIFIC_PAGE_ID_MAX       0xFF

/** Minimum page ID for vendor-specific SES Diagnostic pages. */
#define SES_VENDOR_SPECIFIC_SES_PAGE_ID_MIN   0x10
/** Maximum page ID for vendor-specific SES Diagnostic pages. */
#define SES_VENDOR_SPECIFIC_SES_PAGE_ID_MAX   0x1F

/** The maximum image size that download microcode can support */
#define SES_MAX_DOWNLOAD_MICROCODE_IMAGE_SIZE 0x1000000

/** Offset of SUBENCLOSURE IDENTIFIER field in Download microcode control page. */
#define SES_SUB_ENCLOSURE_ID_OFFSET           0x01
/** Offset of PAGE LENGTH field in Download microcode control page. */
#define SES_PAGE_LENGTH_OFFSET                0x02
/** Offset of EXPECTED GENERATION CODE field in Download microcode control page. */
#define SES_GEN_CODE_FIELD_OFFSET             0x04
/** Offset of DOWNLOAD MICROCODE MODE field in Download microcode control page. */
#define SES_MODE_FIELD_OFFSET                 0x08
/** Offset of BUFFER ID field in Download microcode control page. */
#define SES_BUFFER_ID_FIELD_OFFSET            0x0B
/** Offset of BUFFER OFFSET field in Download microcode control page. */
#define SES_BUFFER_OFFSET_FIELD_OFFSET        0x0C
/** Offset of MICROCODE IMAGE SIZE field in Download microcode control page. */
#define SES_MICROCODE_IMAGE_SIZE_OFFSET       0x10
/** Offset of MICROCODE DATA LENGTH field in Download microcode control page. */
#define SES_MICROCODE_DATA_LENGTH_OFFSET      0x14

/** Define for SES device & aray device descriptor type. */
#define SES_DESC_TYPE_DEVICE_AND_ARRAY_DEVICE 0x0
/** Define for SES Expander descriptor type. */
#define SES_DESC_TYPE_EXPANDER                0x1

/** Allocated stack size for SES status update thread. */
#define SES_STATUS_UPDATE_THREAD_STACK_SIZE   2048

/** EIIOE field for indexing with overall status elements on all types */
#define SES_EIIOE_WITH_OVERALL_ALL            (1)
/** EIIOE field for indexing with overall status elements on all types except
 *  connectors and expanders (i.e. on device slots and array devices). */
#define SES_EIIOE_WITH_OVERALL_DEVICES        (3)

/** SES TargetMask for "visible to all targets." */
#define SES_TARGETMASK_ANY                    ((U32)0xFFFFFFFF)
/** SES TargetMask for "visible to no targets." */
#define SES_TARGETMASK_NONE                   (0)

/* Forward declarations */
struct _SES_PROCESS_DESC;
struct _SES_SUB_ENCLOSURE_DESC;
struct _SES_ELEMENT_LIST;
struct _SES_ELEMENT_TYPE_LIST;
struct _SES_ACCESS_CONTROL;


/** Enumeration listing the errors that can occur during parsing. */
/* Definition for this enum should before that of PTR_SES_INITIALIZE_FUNC.
 * It keeps doxygen documentation sane. */
typedef enum _SES_PARSER_STATUS
{
    /** The parser was successful. */
    SES_PARSER_SUCCESS,
    /** Memory allocation failed during parsing. */
    SES_PARSER_NO_MEM,
    /** LSI SES framework does not support the element type. */
    SES_PARSER_UNSUPPORTED_ELEM_TYPE,
    /** The parser could not read the manufacturing page. */
    SES_PARSER_NO_CONFIG_PAGE,
    /** The manufacturing page element type and the element type being
     *  parsed is not consistent. */
    SES_PARSER_INCONSISTENT_TYPE_AND_PAGE,
    /** The top level platform specific driver for download microcode
     *  page is absent. */
    SES_PARSER_NO_DOWNLOAD_MICROCODE_TOP_LEVEL_FUNCTION,
    /** Multiple element types are enabled that the device doesn't support being
     *  enabled concurrently. */
    SES_PARSER_CONCURRENT_ELEM_TYPE_UNSUPPORTED,
    /** The manufacturing page element content read exceeds the page size */
    SES_PARSER_MISMATCH_PAGE_SIZE_AND_PAGE_DATA,
}SES_PARSER_STATUS;


/**
 * @Name: PTR_SES_CONTROL_FUNC()
 *
 * @Description: Function pointer to invoke an SES control action on an element,
 *               acting on the control bits.
 *               its own element type.
 *
 * @param ControlData - The control data of the element object sent by initiator.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
typedef void (*PTR_SES_CONTROL_FUNC)( U32 ControlData,
                                      struct _SES_ELEMENT_LIST *PtrElem );


/**
 * @Name: PTR_SES_UPDATE_FUNC()
 *
 * @Description: Function pointer to invoke status update on an element. Each
 *               declared function handles only a single element type. They
 *               are typically called periodically by the status updation
 *               thread.
 *
 * @param PtrSESProcess - SES process descriptor containing control data.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
typedef void (*PTR_SES_UPDATE_FUNC)( struct _SES_PROCESS_DESC *PtrSESProcess,
                                     struct _SES_ELEMENT_LIST *PtrElem );

/**
 * @Name: PTR_SES_INITIALIZE_FUNC()
 *
 * @Description: Function pointer to initialize SES elements. Each declared
 *               function handles only a single element type. They generate
 *               context data for the element.
 *
 * @param PtrData - The manufacturing configuration data for this element object.
 * @param PtrElem - The element object instance.
 *
 * @retval #SES_PARSER_NO_MEM - Unable to make context info
 * @retval #SES_PARSER_SUCCESS - Successful initialization.
 *
 *****************************************************************************/
typedef SES_PARSER_STATUS (*PTR_SES_INITIALIZE_FUNC)( PU8 PtrData,
                                    struct _SES_ELEMENT_LIST *PtrElem );

/**
 * @Name: PTR_SES_ACCESS_CHECK_FUNC()
 *
 * @Description: Function pointer to determine the accessibility of SES elements.
 *               This includes determinations such as zoning accessibility.
 *
 * @param PtrElem - SES element for which the access is to be checked.
 *
 * @retval TRUE if the SES element is accessible as per zoning config or
 *              if the SES element is an internal (not phy connected) element.
 * @retval FALSE if the SES element is not accessible as per zoning config.
 *
 *****************************************************************************/
typedef BOOL (*PTR_SES_ACCESS_CHECK_FUNC)( struct _SES_ELEMENT_LIST *PtrElem );

/**
 * @Name: PTR_SES_THRESHOLD_IN_FUNC()
 *
 * @Description: Function pointer for performing threshold in on an element. Each
 *               declared function handles a only a single element type. They
 *               are called when a Threshold In diagnostic page is requested.
 *
 * @param PtrThresholdInBuf - Pointer to Threshold status diagnostic page data.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
typedef void (*PTR_SES_THRESHOLD_IN_FUNC)( PU8 PtrThresholdInBuf,
                                           struct _SES_ELEMENT_LIST *PtrElem );

/**
 * @Name: PTR_SES_THRESHOLD_OUT_FUNC()
 *
 * @Description: Function pointer for performing threshold out on an element.
 *               Each declared function handles a only a single element type.
 *               They are called when a Threshold Out diagnostic page is
 *               requested.
 *
 * @param PtrThresholdOutBuf - Pointer to Threshold status diagnostic page data.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
typedef void (*PTR_SES_THRESHOLD_OUT_FUNC)( PU8 PtrThresholdOutBuf,
                                            struct _SES_ELEMENT_LIST *PtrElem );

/**
 * @Name: PTR_SES_OVERALL_INIT_FUNC()
 *
 * @Description: Function pointer to perform overall initialization on an SES
 *               element type.
 *
 * @param PtrData - Peripheral configuration data.
 *
 *****************************************************************************/
typedef void (*PTR_SES_OVERALL_INIT_FUNC)( PU8 PtrData );


/**
 * Enum describing the return codes of flashing function
 * of download microcode page.
 */
typedef enum _SES_DOWNLOAD_MICROCODE_STATUS
{
    /** Download and flash success */
    SES_MICROCODE_FLASH_SUCCESS,
    /** Microcode image error */
    SES_MICROCODE_IMAGE_ERROR,
    /** Microcode timeout occured */
    SES_MICROCODE_TIMEOUT,
    /** Internal error occured during downloading no backup image */
    SES_INTERNAL_ERROR_NO_BACKUP_IMAGE,
    /** Internal error but image safe hard reset power on OK */
    SES_INTERNAL_ERROR_BACKUP_IMAGE_OK,
    /** Invalid buffer ID */
    SES_INVALID_BUFFER_ID,
    /** Invalid size of microcode data chunk */
    SES_INVALID_MICROCODE_SIZE,
    /** Invalid total microcode image size */
    SES_INVALID_TOTAL_MICROCODE_IMAGE_SIZE,
    /** Invalid offset */
    SES_INVALID_OFFSET
}SES_DOWNLOAD_MICROCODE_STATUS;

/**
 * @Name: PTR_SES_VALIDATE_MODE_FUNC()
 *
 * @Description: Function pointer to ensure mode of download microcode is
 *               supported by this platform.
 *
 * @param PtrSESProcessDesc - The pointer to the SES process descriptor.
 * @param PtrSubEnclosureDesc - The pointer to the subenclosure whose buffer
 *                              has been updated.
 * @param BufferId - Buffer ID of subenclosure that has been updated.
 * @param SzTotalImage - The total size of the microcode that need to be
 *                       downloaded and may be delivered by host across multiple
 *                       download microcode control pages.
 * @param Mode - The mode in which the buffer updating has taken place.
 *
 * @retval #TRUE - The mode of microcode downloading is supported.
 * @retval #FALSE - The mode of microcode downloading is unsupported.
 *
 *****************************************************************************/
typedef BOOL ( *PTR_SES_VALIDATE_MODE_FUNC )
                    ( struct _SES_PROCESS_DESC *PtrSESProcessDesc,
                      struct _SES_SUB_ENCLOSURE_DESC *PtrSubEnclosureDesc,
                      U32 BufferId,
                      U32 SzTotalImage,
                      U8 Mode );

/**
 * @Name: PTR_SES_DOWNLOAD_MICROCODE_FUNC()
 *
 * @Description: Function pointer to download microcode from host. After
 *               downloading, the platform may validate and save the microcode
 *               in flash.
 *
 * @param PtrCmdData - The SCSI command context in which to download data.
 * @param PtrSESProcessDesc - The pointer to the SES process descriptor.
 * @param PtrSubEnclosureDesc - The pointer to the subenclosure whose buffer
 *                              has been updated.
 * @param BufferId - Buffer ID of subenclosure that has been updated.
 * @param BufferOffset - The offset of the buffer at which the microcode is to be
 *                       flashed.
 * @param SzMicroCodeDataInBytes - The total size of microcode to be downloaded.
 * @param SzTotalImage - The total size of the microcode to be downloaded across
 *                       multiple download microcode control pages.
 *
 * @retval #SES_MICROCODE_FLASH_SUCCESS - Download and flash success.
 * @retval #SES_MICROCODE_IMAGE_ERROR - Microcode image error.
 * @retval #SES_MICROCODE_TIMEOUT - Microcode timeout occured.
 * @retval #SES_INTERNAL_ERROR_NO_BACKUP_IMAGE - Internal error occurred during
 *                                               downloading backup image.
 * @retval #SES_INTERNAL_ERROR_BACKUP_IMAGE_OK - Internal error, but image is
 *                                               safe to use.
 * @retval #SES_INVALID_BUFFER_ID - Invalid buffer ID.
 * @retval #SES_INVALID_MICROCODE_SIZE - Invalid size of microcode data chunk.
 * @retval #SES_INVALID_TOTAL_MICROCODE_IMAGE_SIZE - Invalid total image size.
 * @retval #SES_INVALID_OFFSET - Invalid offset specified.
 *
 *****************************************************************************/
typedef SES_DOWNLOAD_MICROCODE_STATUS ( *PTR_SES_DOWNLOAD_MICROCODE_FUNC )
                    ( PTR_SCSI_CMD_DATA PtrCmdData,
                      struct _SES_PROCESS_DESC *PtrSESProcessDesc,
                      struct _SES_SUB_ENCLOSURE_DESC *PtrSubEnclosureDesc,
                      U32 BufferId,
                      U32 BufferOffset,
                      U32 SzMicroCodeDataInBytes,
                      U32 SzTotalImage );
/**
 * @Name: PTR_SES_REBOOT_TO_DOWNLOADED_MICROCODE_FUNC()
 *
 * @Description: Function pointer to reboot the platform using microcode that has
 *               been downloaded.
 *
 * @param PtrCmdData - Pointer to SCSI command context.
 * @param PtrSESProcessDesc - The pointer to the SES process descriptor.
 * @param PtrSubEnclosureDesc - The pointer to the subenclosure whose buffer has
 *                              been updated.
 * @param BufferId - Buffer ID of subenclosure that has been updated.
 * @param Mode - The mode in which the buffer updating has taken place.
 *
 * @retval #TRUE - The mode is valid and expected by platform.
 * @retval #FALSE -  The mode is invalid and is not expected by platform.
 *
 *****************************************************************************/
typedef BOOL ( *PTR_SES_REBOOT_TO_DOWNLOADED_MICROCODE_FUNC )
                    ( PTR_SCSI_CMD_DATA PtrCmdData,
                      struct _SES_PROCESS_DESC *PtrSESProcessDesc,
                      struct _SES_SUB_ENCLOSURE_DESC *PtrSubEnclosureDesc,
                      U32 BufferId,
                      U8 Mode );

/**
 * @Name: PTR_SES_GET_STRING_LEN_FUNC()
 *
 * @Description: Function pointer to determine vendor-specific buffer length for
 *               String In diagnostic page.
 *
 * @return Buffer length in bytes.
 *
 *****************************************************************************/
typedef U16 (*PTR_SES_GET_STRING_LEN_FUNC)();

/**
 * @Name: PTR_SES_GET_STRING_DATA_FUNC()
 *
 * @Description: Function pointer to get vendor-specific buffer data for the
 *               String In diagnostic page.
 *
 * @param PtrSESProcessDesc - Pointer to the SES process instance that may be
 *                            used by a customized, vendor-specific function to
 *                            update its parameters.
 * @param PtrData - Pointer to allocated buffer to be populated with string
 *                  data.
 *
 *****************************************************************************/
typedef void (*PTR_SES_GET_STRING_DATA_FUNC)
                ( struct _SES_PROCESS_DESC *PtrSESProcessDesc,
                  PU8 PtrData);

/**
 * @Name: PTR_SES_PROCESS_STRING_DATA_FUNC()
 *
 * @Description: Function pointer to set vendor-specific buffer data for the
 *               String Out diagnostic page.
 *
 * @param PtrSESProcessDesc - Pointer to the SES process instance for the String
 *                            out diagnostic page.
 * @param PtrData - Pointer to allocated buffer to be populated with vendor-
 *                  specific page data.
 * @param DataFrameLength - Size of PtrData allocation in bytes.
 *
 *****************************************************************************/
typedef void (*PTR_SES_PROCESS_STRING_DATA_FUNC)
                ( struct _SES_PROCESS_DESC *PtrSESProcessDesc,
                  PU8 PtrData,
                  U16 DataFrameLength );

/**
 * @Name: PTR_SES_STORE_NICKNAME_FUNC()
 *
 * @Description: Function pointer to store a given nickname persistently as part
 *               of the Nickname diagnostic page.
 *
 * @param SubEnclsrId - Subenclosure ID from which data is to be read.
 * @param PtrNickname - Pointer to nickname data to write.
 * @param NicknameLangCode - Pointer to write language code.
 * @param PtrRetryAttempts - Number of attempts the hardware tried to write on
 *                           persistent medium in case of error.
 *
 * @retval SNNS_NO_ERROR - Successful completion.
 * @retval SNNS_NICKNAME_OUT_OF_RANGE - Nickname contains ASCII out of range.
 * @retval SNNS_INTERNAL_ERROR_PREVIOUS_NN_PRESERVED - Unable to write to
 *              persistent storage, but previous nickname can still be read.
 * @retval SNNS_INTERNAL_ERROR_NN_LOST - Unable to write to persistent storage
 *              and previous nickname is not recoverable.
 * @retval SNNS_ILLEGAL_GEN_COUNT - The generation code did not match.
 *
 *****************************************************************************/
typedef SES_SUBENCLSR_NICKNAME_STATUS (*PTR_SES_STORE_NICKNAME_FUNC)
                ( U8 SubEnclsrId,
                  PU8 PtrNickname,
                  U16 NicknameLangCode,
                  PU16 PtrRetryAttempts );

/**
 * @Name: PTR_SES_READ_NICKNAME_FUNC()
 *
 * @Description: Function pointer to read nickname data from persistent memory
 *               for the nickname diagnostic page.
 *
 * @param SubEnclsrId - Subenclosure ID from which data is to be read.
 * @param PtrNickname - Pointer to allocated buffer to be populated with nickname
 *                      data
 * @param PtrNicknameLangCode - Pointer to read language code.
 *
 * @return SES_SUBENCLSR_NICKNAME_STATUS
 *
 *****************************************************************************/
typedef SES_SUBENCLSR_NICKNAME_STATUS (*PTR_SES_READ_NICKNAME_FUNC)
                    ( U8 SubEnclsrId,
                      PU8 PtrNickname,
                      PU16 PtrNicknameLangCode );


/**
 * The descriptor of the POWER SUPPLY element object. The common element
 * descriptor corresponding to the poswer supply element object will hold
 * a pointer to an instance of this structure.
 */
typedef struct _SES_POWER_SUPPLY_ELEMENT
{
    /**
     * The status bits corresponding to POWER SUPPLY elements.
     */
    SES_POWER_SUPPLY_ELEMENT_STATUS_DATA ElementSpecificStatBits;

    /**
     * The control bits corresponding to POWER SUPPLY elements.
     */
    SES_POWER_SUPPLY_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;

}SES_POWER_SUPPLY_ELEMENT,*PTR_SES_POWER_SUPPLY_ELEMENT;


/**
 * The descriptor of the COOLING element object. The common element
 * descriptor corresponding to the cooling element object will hold
 * a pointer to an instance of this structure.
 */
typedef struct _SES_COOLING_ELEMENT
{
    /**
     * The status bits corresponding to COOLING elements.
     */
    SES_COOLING_ELEMENT_STATUS_DATA ElementSpecificStatBits;

    /**
     * The control bits corresponding to COOLING elements.
     */
    SES_COOLING_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;

}SES_COOLING_ELEMENT,*PTR_SES_COOLING_ELEMENT;


/**
 * The descriptor of the ENCLOSURE element object. The common element
 * descriptor corresponding to the enclosure element object will hold
 * a pointer to an instance of this structure.
 */
typedef struct _SES_ENCLOSURE_ELEMENT
{
    /**
     * The status bits corresponding to ENCLOSURE elements.
     */
    SES_ENCLOSURE_ELEMENT_STATUS_DATA ElementSpecificStatBits;

    /**
     * The control bits corresponding to ENCLOSURE elements.
     */
    SES_ENCLOSURE_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;
}SES_ENCLOSURE_ELEMENT,*PTR_SES_ENCLOSURE_ELEMENT;


/**
 * The descriptor of the TEMPERATURE SENSOR element object. The common element
 * descriptor corresponding to the temperature sensor element object will hold
 * a pointer to an instance of this structure.
 */
typedef struct _SES_TEMP_SENSE_ELEMENT
{
    /**
    * The status bits corresponding to TEMPERATURE SENSOR elements.
    */
    SES_TEMP_SENSOR_ELEMENT_STATUS_DATA ElementSpecificStatBits;

    /**
    * The control bits corresponding to TEMPERATURE SENSOR elements.
    */
    SES_TEMP_SENSOR_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;
}SES_TEMP_SENSE_ELEMENT,*PTR_SES_TEMP_SENSE_ELEMENT;


/**
 * The descriptor of the VOLTAGE SENSOR element object. The common element
 * descriptor corresponding to the voltage sensor element object will hold
 * a pointer to an instance of this structure.
 */
typedef struct _SES_VOLTAGE_SENSE_ELEMENT
{
    /**
     * The status bits corresponding to VOLTAGE SENSOR elements.
     */
    SES_VOLTAGE_SENSOR_ELEMENT_STATUS_DATA ElementSpecificStatBits;

    /**
     * The control bits corresponding to VOLTAGE SENSOR elements.
     */
    SES_VOLTAGE_SENSOR_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;
}SES_VOLTAGE_SENSE_ELEMENT,*PTR_SES_VOLTAGE_SENSE_ELEMENT;


/**
 * The descriptor of the CURRENT SENSOR element object. The common element
 * descriptor corresponding to the voltage sensor element object will hold
 * a pointer to an instance of this structure.
 */
typedef struct _SES_CURRENT_SENSE_ELEMENT
{
    /**
     * The status bits corresponding to CURRENT SENSOR elements.
     */
    SES_CURRENT_SENSOR_ELEMENT_STATUS_DATA ElementSpecificStatBits;

    /**
     * The control bits corresponding to CURRENT SENSOR elements.
     */
    SES_CURRENT_SENSOR_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;
}SES_CURRENT_SENSE_ELEMENT,*PTR_SES_CURRENT_SENSE_ELEMENT;


/**
 * The descriptor of the UPS element object. The common element descriptor
 * corresponding to the UPS element object will hold a pointer to an
 * instance of this structure.
 */
typedef struct _SES_UPS_ELEMENT
{
    /**
     * The status bits corresponding to UPS elements.
     */
    SES_UPS_ELEMENT_STATUS_DATA ElementSpecificStatBits;

    /**
     * The control bits corresponding to UPS elements.
     */
    SES_UPS_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;

} SES_UPS_ELEMENT, *PTR_SES_UPS_ELEMENT;


/**
 * The descriptor of the CONNECTOR element object. The common element
 * descriptor corresponding to the connector element object will hold
 * a pointer to an instance of this structure.
 */
typedef struct _SES_CONNECTOR_ELEMENT
{
    /**
     * The control bits corresponding to CONNECTOR elements.
     */
    SES_CONNECTOR_ELEMENT_STATUS_DATA ElementSpecificStatBits;

    /**
     * The status bits corresponding to CONNECTOR elements.
     */
    SES_CONNECTOR_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;

    /** Number of ports. */
    U32 NumPorts;

    /**
     * Pointer to an array of ports associated with this CONNECTOR element.
     */
    PU8 PtrPortNums;

    /**
     * The slot number associated with the CONNECTOR object.
     */
    U32 SlotNum;
}SES_CONNECTOR_ELEMENT,*PTR_SES_CONNECTOR_ELEMENT;


/**
 * The descriptor of the Enclosure Services Controller Electronics element object.
 * The common element descriptor corresponding to the Enclosure Services Controller
 * Electronics element object will hold a pointer to an instance of this structure.
 */
typedef struct _SES_ESCE_ELEMENT
{
    /**
     * The status bits corresponding to Enclosure Services Controller Electronics elements.
     */
    SES_ESCE_ELEMENT_STATUS_DATA ElementSpecificStatBits;

    /**
     * The control bits corresponding to Enclosure Services Controller Electronics elements.
     */
    SES_ESCE_CONTROL_DATA ElementSpecificCntrlBits;


}SES_ESCE_ELEMENT,*PTR_SES_ESCE_ELEMENT;


/**
 * The descriptor of the DEVICE SLOT element object. The common element
 * descriptor corresponding to the device element object will hold a pointer
 * to an instance of this structure.
 */
typedef struct _SES_DEVICE_ELEMENT
{
    /**
     * The status bits corresponding to DEVICE SLOT elements.
     */
    SES_DEVICE_SLOT_ELEMENT_STATUS_DATA ElementSpecificStatBits;

    /**
     * The control bits corresponding to DEVICE SLOT elements.
     */
    SES_DEVICE_SLOT_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;

    /** Number of ports. */
    U32 NumPorts;

    /**
     * Pointer to an array of ports associated with this DEVICE SLOT element.
     */
    PU8 PtrPortNums;

    /**
     * Instance of Additional Status Information for DEVICE SLOT
     * type element objects.
     */
    SES_ADTNL_STAT_INFO_DEVICE_ARRAY_DEVICE_PCIE AddtnlStatInfo;
}SES_DEVICE_ELEMENT,*PTR_SES_DEVICE_ELEMENT;


/**
 * The descriptor of the ARRAY DEVICE element object. The common element
 * descriptor corresponding to the array device element object will hold
 * a pointer to an instance of this structure.
 */
typedef struct _SES_ARRAY_DEVICE_ELEMENT
{
    /**
     * The status bits corresponding to ARRAY DEVICE elements.
     */
    SES_ARRAY_DEVICE_ELEMENT_STATUS_DATA ElementSpecificStatBits;

    /**
     * The control bits corresponding to ARRAY DEVICE elements.
     */
    SES_ARRAY_DEVICE_ELEMENT_CONTROL_DATA ElementSpecificCntrlBits;

    /** Number of Ports. */
    U32 NumPorts;

    /**
     * Pointer to an array of ports associated with this ARRAY DEVICE element.
     */
    PU8 PtrPortNums;

    /**
     * Instance of Additional Status Information for ARRAY DEVICE
     * type element objects.
     */
    SES_ADTNL_STAT_INFO_DEVICE_ARRAY_DEVICE_PCIE AddtnlStatInfo;
}SES_ARRAY_DEVICE_ELEMENT,*PTR_SES_ARRAY_DEVICE_ELEMENT;


/**
 * Structure describing a download microcode page context. Each
 * subenclosure descriptor supporting download microcode will have an
 * instance of this structure.
 */
typedef struct _SES_DOWNLOAD_MICROCODE_CONTEXT
{
    /**
     * Download in progress flag. Set to TRUE when there is a
     * microcode download happening for the subenclosure. Currently
     * microcode download for only one Buffer ID is allowed at any given time.
     * If the flag is TRUE the data in the 'DownLoadMicroCodeStatusDesc' is valid
     * and can be used.
     */
    BOOL DownLoadInProgressFlag;
    /**
     * Deferred microcode is downloaded.
     */
    BOOL DeferredMicroCodeSaved;
    /**
     * The mode of the download microcode operation.
     */
    U8 Mode;
    /**
     * Pointer to platform-dependent function to flash microcode after downloading
     * validating buffer ID and offset.
     */
    PTR_SES_DOWNLOAD_MICROCODE_FUNC PtrDownLoadMicroCodeValidateAndFlash;
    /**
     * Pointer to platform-dependent function to reboot using the
     * microcode that has been downloaded.
     */
    PTR_SES_REBOOT_TO_DOWNLOADED_MICROCODE_FUNC PtrUseDownloadedMicrocode;
    /**
     * Pointer to platform dependent function to validate if the mode of
     * download microcode is supported.
     */
    PTR_SES_VALIDATE_MODE_FUNC PtrIsModeSupported;
    /**
     * Download microcode status descriptor for subenclosure. This data is
     * copied into the Download microcode status page.
     */
    SES_DOWNLOAD_MICROCODE_STATUS_DESC DownLoadMicroCodeStatusDesc;
}SES_DOWNLOAD_MICROCODE_CONTEXT,*PTR_SES_DOWNLOAD_MICROCODE_CONTEXT;


/** Top level driver functions for element types, function database. */
typedef struct _SES_TOP_LEVEL_DRIVER_DB
{
    /** Function to invoke control action on objects of an element type */
    PTR_SES_CONTROL_FUNC PtrControlFunc;
    /** Function to invoke status update on objects of an element type */
    PTR_SES_UPDATE_FUNC PtrStatusUpdateFunc;
    /** Function to initialize objects of an element type */
    PTR_SES_INITIALIZE_FUNC PtrInitFunc;
    /** Function to do overall initialize on all objects of an element type */
    PTR_SES_OVERALL_INIT_FUNC PtrOverallInitFunc;
    /** SES zoning and other element access checks */
    PTR_SES_ACCESS_CHECK_FUNC PtrIsElementAccessibleFunc;
    /** Function to get threshold data on objects of an element type */
    PTR_SES_THRESHOLD_IN_FUNC PtrThresholdInFunc;
    /** Function to set threshold data on objects of an element type */
    PTR_SES_THRESHOLD_OUT_FUNC PtrThresholdOutFunc;
}SES_TOP_LEVEL_DRIVER_DB, *PTR_SES_TOP_LEVEL_DRIVER_DB;


/** Common descriptor for the the individual elements of a given element type.
 * Each instance holds a pointer to the specific element type object
 * descriptor. */
typedef struct _SES_ELEMENT_LIST
{
    /** Common control data */
    SES_COMMON_CONTROL CommonCntrlBits;
    /** Common status data */
    SES_COMMON_STATUS  CommonStatusBits;

    /** Parameter for PTR_DEVICE_CONTEXT_INFO. Populated by driver's init function. */
    void * PtrControlUpdateParam;

    /** The subenclosure ID in which the element object is housed */
    U8 SubEnclsrId;

    /** The length of PtrText */
    U8  TxtLen;
    /** Text descriptor */
    PU8 PtrText;

    /** Pointer to specific element descriptor (i.e. SES_xxx_ELEMENT). */
    void * PtrElemDesc;

    /** Target mask for determining this object's visibility to the various hosts */
    U32 TargetMask;

    /** Pointer to the parent element type for accessing common element type data */
    struct _SES_ELEMENT_TYPE_LIST * PtrParent;
    /** Pointer to the next element of this type */
    struct _SES_ELEMENT_LIST * PtrNext;
} SES_ELEMENT_LIST, *PTR_SES_ELEMENT_LIST;


/** Contains information pertinent to the element types and a pointer to the
 * actual elements of that type */
typedef struct _SES_ELEMENT_TYPE_LIST
{
    ELEMENT_TYPE_CODE ElementType;    /**< Specifies type of element */
    PTR_SES_ELEMENT_LIST PtrElementList; /**< Linked list of individual elements */

    /* These members are used in creating Page 01. See the "Configuration
     * diagnostic page" table. */
    SES_ELEMENT_TYPE_DESCRIPTOR TypeDescHeader; /**< Type descriptor header */
    PU8 PtrTypeDescTxt; /**< Type descriptor text. Length val in TypeDescHeader */

    PTR_SES_TOP_LEVEL_DRIVER_DB PtrFunctions;  /**< Top level driver functions */
    U8  PeripheralConfigDataLen;  /**< Peripheral config page data length */
    U8  NumElements;    /**< Number of element objects */

    struct _SES_ELEMENT_TYPE_LIST * PtrNext;
} SES_ELEMENT_TYPE_LIST, *PTR_SES_ELEMENT_TYPE_LIST;


/** Descriptor for the subenclosure in an SES process */
typedef struct _SES_SUB_ENCLOSURE_DESC
{
    SES_ENCLOSURE_DESC_CONFIG_PAGE EnclosureHeader; /**< Enclosure Descriptor  */
    PU8 PtrVendorSpecInfo; /**< Vendor-specific information for subenclosure   */
    PTR_SES_ELEMENT_TYPE_LIST PtrElementTypes; /**< Linked list of element types  */

    SES_DOWNLOAD_MICROCODE_CONTEXT DownloadMicrocodeContext; /**< Context data */
} SES_SUB_ENCLOSURE_DESC, *PTR_SES_SUB_ENCLOSURE_DESC;


/**
 * Structure to hold the error that occured in the Subenclosure Nickname
 * control DP. The same will be reported in the Subenclosure Nickname
 * status DP.
 */
typedef struct _SES_SUBENCLSR_NICKNAME_LAST_ERROR
{
    /** Subenclosure ID of the enclosure for which the error state is saved. */
    U8 SubenclsrNNId;
    /** Subenclosure nickname status */
    SES_SUBENCLSR_NICKNAME_STATUS SubenclsrNNStatus;
    /**
     * Subenclosure nickname additional status.
     * When the SubenclsrNNStatus is set to 0x80, there is some error in one or
     * more of the Subenclosure Nickname Control diagnostic page fields. The
     * SubenclsrNNAddStatus shall be set to the offset of the lowest byte of
     * the field in the Subenclosure Nickname Control diagnostic page that has
     * an error.
     */
    U8 SubenclsrNNAddStatus;
}SES_SUBENCLSR_NICKNAME_LAST_ERROR,*PTR_SES_SUBENCLSR_NICKNAME_LAST_ERROR;


/**
 * This structure contains context information for the SES process thread.
 */
typedef struct _SES_PROCESS_DESC
{
    /**
     * The latest generation code for the SES process. Must be BYTE_SWAP()'ed
     * prior to use/comparison in SES pages.
     */
    U32 GenerationCode;

    /**
     * The bit field structure of the status diagnostic page of the SES process.
     */
    SES_STATUS_PAGE_BIT_FIELDS StatusPageBitFields;

    /**
     * The preserved bit field structure of the status diagnostic page of the
     * SES process. It is specifically used to preserve status of CRIT / NON-CRIT
     * /UNRECOV bits. When all conditions corresponding to a particuar bit have
     * been corrected in the enclosure, that bit status should not be cleared
     * unless a control diagnostic request resets it.
     * Refer the SES spec section 6.1.4 for additional details.
     */
    SES_STATUS_PAGE_BIT_FIELDS PreservedStatusPageBitFields;

    /**
     * The bit field structure of the status diagnostic page of the SES process.
     */
    SES_CONTROL_PAGE_BIT_FIELDS ControlPageBitFields;

    /**
     * Number of subenclosure
     */
    U8 NumSubEnclosure;

    /**
     * Pointer to the (primary) subenclosure in the SES domain that this SES
     * process controls.
     */
    PTR_SES_SUB_ENCLOSURE_DESC PtrPrimEnclsr;

    /**
     * Pointer to buffer which holds element descriptor text string for
     * elements types in this SES domain.
     */
    PU8 PStringBuf;

    /**
     * Intermediate coupling data structure protection mutex. This is used
     * during SES accesses to prevent a thread from writing data while another
     * thread is reading or writing.
     */
    HALI_OS_HANDLE HndlDataSesMutex;

    /**
     * Handle to status updation thread for the SES process.
     */
    HALI_OS_HANDLE HndlDataStructThread;

    /**
     * Pointer to status updation thread stack.
     */
    PU8 PtrStatusUpdateThreadStack;

    /**
     * Number of supported Diagnostic Pages.
     */
    U32 NumOfSupportedPages;

    /**
     * Array of supported diagnostic pages.
     */
    PU8 PtrSupportedPages;

    /**
     * Time period after which the status update thread wakes up.
     */
    U16 TimePeriodInTicksStatusUpdate;

    /**
     * The flag used to determine if BROADCAST SES is to be sent.
     */
    BOOL SendBroadCastSES;

    /**
     * The flag for short enclosure page.
     */
    BOOL ShortEnclosurePageSupported;

    /**
     * Value of the EIIOE field for page 0xA (Additional Status)
     */
    U8 Eiioe;

    /**
     * Errors in Subenclosure Nickname control DP is reported in the
     * Subenclosure Nickname status DP. The following structure instance
     * holds the error.
     */
    SES_SUBENCLSR_NICKNAME_LAST_ERROR NicknameLastErr;

    /**
     * The page code of the last SEND DIAGNOSTIC command, or
     * SES_INVALID_PG if no such valid page code exists.
     */
    U8 LastSendDiagPageCode;
}SES_PROCESS_DESC,*PTR_SES_PROCESS_DESC;

/**
 * Top level driver functions for download microcode.
 */
typedef struct _SES_TOP_LEVEL_DRIVER_DOWNLOAD_MICROCODE
{
    /**
     * Platform-specific function to check if the mode is
     * supported by platform.
     */
    PTR_SES_VALIDATE_MODE_FUNC PtrValidateMode;
    /**
     * Platform-specific function pointer to download the microcode
     * data from host, validate the buffer ID and offset and flash the
     * microcode.
     */
    PTR_SES_DOWNLOAD_MICROCODE_FUNC PtrDownLoadMicroCodeValidateAndFlash;
    /**
     * Function to reboot using the downloaded microcode.
     */
    PTR_SES_REBOOT_TO_DOWNLOADED_MICROCODE_FUNC PtrUseDownloadedMicrocode;

}SES_TOP_LEVEL_DRIVER_DOWNLOAD_MICROCODE,
*PTR_SES_TOP_LEVEL_DRIVER_DOWNLOAD_MICROCODE;

/**
 * Top Level functions for string in diagnostic page
 */
typedef struct _SES_TOP_LEVEL_DRIVER_STRING_IN
{
    /**
     * Pointer to vendor-specific function to get the buffer size
     */
     PTR_SES_GET_STRING_LEN_FUNC PtrGetStringInDataSize;
     /**
      * Pointer to vendor-specific function to get the buffer data
      */
     PTR_SES_GET_STRING_DATA_FUNC PtrGetStringInData;
}SES_TOP_LEVEL_DRIVER_STRING_IN, *PTR_SES_TOP_LEVEL_DRIVER_STRING_IN;

/**
 * Top Level function for string out diagnostic page
 */
typedef struct _SES_TOP_LEVEL_DRIVER_STRING_OUT
{
    /**
     * Pointer to vendor-specific function to process the buffer data
     */
    PTR_SES_PROCESS_STRING_DATA_FUNC PtrProcessStringOutData;
}SES_TOP_LEVEL_DRIVER_STRING_OUT, *PTR_SES_TOP_LEVEL_DRIVER_STRING_OUT;


/**
 * Top Level function for subenclosure nickname control diagnostic page
 */
typedef struct _SES_TOP_LEVEL_DRIVER_SUBENCLSR_NICKNAME_CONTROL
{
    /**
     * Pointer to vendor-specific function to store the nickname persistently
     */
    PTR_SES_STORE_NICKNAME_FUNC PtrStoreNicknamePersistent;
}SES_TOP_LEVEL_DRIVER_SUBENCLSR_NICKNAME_CONTROL,
 *PTR_SES_TOP_LEVEL_DRIVER_SUBENCLSR_NICKNAME_CONTROL;


/**
 * Top Level function for subenclosure nickname status diagnostic page
 */
typedef struct _SES_TOP_LEVEL_DRIVER_SUBENCLSR_NICKNAME_STATUS
{
    /**
     * Pointer to vendor-specific function to read the stored nickname
     */
    PTR_SES_READ_NICKNAME_FUNC PtrReadNicknamePersistent;
}SES_TOP_LEVEL_DRIVER_SUBENCLSR_NICKNAME_STATUS,
*PTR_SES_TOP_LEVEL_DRIVER_SUBENCLSR_NICKNAME_STATUS;


/**
 * Enumeration listing the possible errors that can occur while
 * handling a threshold out diagnostic page write request.
 */
typedef enum _THRESHOLD_OUT_DIAG_PG_HANDLING_STATUS
{
    /**
     * Everything OK
     */
    SES_THRESHOLD_OUT_PG_HANDLING_SUCCESS,
    /**
     * The length of the page is shorter than
     * the CONTROL page fixed header
     */
    SES_THRESHOLD_OUT_PG_HANDLING_ILLEGAL_LENGTH,
    /**
     * The generation count is inconsistent.
     */
    SES_THRESHOLD_OUT_PG_HANDLING_ILLEGAL_GEN_COUNT,

}THRESHOLD_OUT_DIAG_PG_HANDLING_STATUS;


/**
 * Enumeration listing the possible errors that can occur while
 * handling a Control diagnostic page write request.
 */
typedef enum _CNTRL_DIAG_PG_HANDLING_STATUS
{
    /**
     * Everything OK
     */
    SES_CNTRL_PG_HANDLING_SUCCESS,
    /**
     * The length of the page is shorter than
     * the CONTROL page fixed header
     */
    SES_CNTRL_PG_HANDLING_ILLEGAL_LENGTH,
    /**
     * The generation count is inconsistent.
     */
    SES_CNTRL_PG_HANDLING_ILLEGAL_GEN_COUNT,

    /**
     *  Resource access violation other than zoning.
     */
    SES_CNTRL_PG_HANDLING_NO_ACCESS
}CNTRL_DIAG_PG_HANDLING_STATUS;


/**
 * Enumeration listing the possible errors that can occur while
 * handling a Download Microcode page write request.
 */
typedef enum _SES_DOWNLOAD_MICROCODE_DIAG_PG_HANDLING_STATUS
{
    /**
     * Everything OK
     */
    SES_DOWNLOAD_MICROCODE_PG_HANDLING_SUCCESS,
    /**
     * The length of the data parameter is shorter than
     * the download microcode control page fixed header
     */
    SES_DOWNLOAD_MICROCODE_PG_HANDLING_ILLEGAL_LENGTH,
        /**
         * The generation count is inconsistent.
         */
    SES_DOWNLOAD_MICROCODE_PG_ILLEGAL_GEN_COUNT,
        /**
         * Illegal subenclosure ID specified.
         */
    SES_DOWNLOAD_MICROCODE_PG_ILLEGAL_SUB_ENCLOSURE_ID,
        /**
         * Illegal page length.
         */
    SES_DOWNLOAD_MICROCODE_PG_ILLEGAL_PAGE_LENGTH,
        /**
         * Inconsistent mode
         */
    SES_DOWNLOAD_MICROCODE_PG_INCONSISTENT_MODE,
        /**
         * Inconsistent buffer ID
         */
    SES_DOWNLOAD_MICROCODE_PG_INCONSISTENT_BUFFER_ID,
        /**
         * Inconsistent buffer offset
         */
    SES_DOWNLOAD_MICROCODE_PG_INCONSISTENT_BUFFER_OFFSET,
        /**
         * The platform does not support the image size being downloaded.
         */
    SES_DOWNLOAD_MICROCODE_OVER_SIZED_MICROCODE,
}SES_DOWNLOAD_MICROCODE_DIAG_PG_HANDLING_STATUS;


/**
 * In case of String Out Diagnostic Page there is no error expected
 * as far as SES standard is considered. This status is enumerated
 * so that String Out D.P. will be in line with other control D.P.
 */
typedef enum _SES_STRING_OUT_DIAGNOSTIC_PAGE_STATUS
{
    SES_STRING_OUT_PG_HANDLING_SUCCESS, /**< Success */
}SES_STRING_OUT_DIAGNOSTIC_PAGE_STATUS;


/**
 * @Name:   sesGenericParseManufacturingConfigData()
 *
 * @Description: This function is called to parse the
 *             manufacturing configuration SES page. The
 *             function parses the page and creates the coupling
 *             data structure. For each element object the
 *             function calls the 'Initialize' routine supplied
 *             by the top level device driver of the element
 *             type, if any.
 *
 * @param PtrSESProcess - Pointer to SES process instance to
 *                      which the manufacting SES page belongs.
 *
 * @return Status specifying the success/error in parsing the page.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericParseManufacturingConfigData(
            PTR_SES_PROCESS_DESC PtrSESProcess );

/**
 * @Name:   sesGenericCreateSupportedDiagPg()
 *
 * @Description: Creates supported diagnostic pages page.
 *
 * @param PtrSESProcess - The SES process whose supported pages
 *                      diagnostic page has to be created.
 * @param PtrDiagPgSz - The pointer to variable in which the
 *                    size of the page created is returned.
 * @param RequestedPage - The page code that was requested
 *                      0x0 \ 0xD.
 *
 * @return PU8, pointer to the buffer that has the page.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
PU8 sesGenericCreateSupportedDiagPg(PTR_SES_PROCESS_DESC PtrSESProcess,
                                    PU32 PtrDiagPgSz,
                                    U8 RequestedPage);

 /**
 * @Name:   sesGenericCreateShortEnclosureStatusDiagPg()
 *
 * @Description: Creates a short enclosure status diagnostic page.
 *
 * @param PtrSESProcess - The SES process whose short enclosure
 *                      status diagnostic page has to be created.
 * @param PtrDiagPgSz - The pointer to variable in which the
 *                    size of the page created is returned.
 *
 * @return PU8, pointer to the buffer that has the page.
 *
 *****************************************************************************/
PU8 sesGenericCreateShortEnclosureStatusDiagPg(PTR_SES_PROCESS_DESC PtrSESProcess,
                                               PU32 PtrDiagPgSz);

/**
 * @Name:   sesGenericCreateAddtnlStatInfoPg()
 *
 * @Description: This function traverses the coupling data structure and creates
 *               the additional status info page.
 *
 * @param PtrSESProcess - The pointer to the SES process descriptor whose
 *                        additional status info page is to be created.
 * @param PtrDiagPgSz - The pointer to a U32 in which the size of the page
 *                      created is returned.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 * @return PU8  The pointer to the buffer in which the additional status info
 *              page created is stored.
 *
 * @note The memory allocated in the function is released by us after the SSP
 *       Target module transmits the data to the initiator.
 *       The function has to be called with the intermediate data structure
 *       mutex lock taken.
 *       The pointer returned has to be freed by the caller.
 ****************************************************************************/
PU8 sesGenericCreateAddtnlStatInfoPg(PTR_SES_PROCESS_DESC PtrSESProcess,
                                     PU32 PtrDiagPgSz,
                                     U32 SesTargetId );


/**
 * @Name:   sesGenericCreateDownLoadMicroCodeStatusDiagPg()
 *
 * @Description: This function implements traversal of the
 *             intermediate data structure describing the SES
 *             domain and copying the download microcode status
 *             descriptor of each subenclosure in the domain.
 *
 * @param PtrSESProcess - The pointer to the SES process
 *                      instance whose SES download microcode
 *                      status diagnostic page is to be
 *                      generated.
 * @param PtrDiagPgSz - The pointer into a U32 variable using
 *                    which the size of the download microcode
 *                    status diag page is returned. This value
 *                    is used for transmitting the response.
 * @param PPtrFunc - Pointer to platform dependent function to
 *                 reboot using the downloaded microcode. If no
 *                 reboot is needed the value at pointer is not
 *                 updated.
 * @param PPtrSubEnclosure - Pointer to subenclosure to which
 *                         microcode has been downloaded. If no
 *                         reboot is needed the value at pointer
 *                         is not updated.
 * @param PtrBufferId - Pointer to the buffer ID of sub
 *                    enclosure using which the reboot has to be
 *                    done.If no reboot is needed the value at
 *                    pointer is not updated.
 * @return A pointer to the buffer holding the download
 *         microcode status page.
 *
 * @note The memory allocated in the function is released by
 *       caller after the SSP Traget module transmits the data
 *       to the initiator.
 *       The function has to be called with the intermediate
 *       data structure mutex lock taken.
 *       This function has multiple returns.
 *
 *****************************************************************************/
PU8 sesGenericCreateDownLoadMicroCodeStatusDiagPg(
                            PTR_SES_PROCESS_DESC PtrSESProcess,
                            PU32 PtrDiagPgSz,
                            PTR_SES_REBOOT_TO_DOWNLOADED_MICROCODE_FUNC *PPtrFunc,
                            PTR_SES_SUB_ENCLOSURE_DESC *PPtrSubEnclosure,
                            PU32 PtrBufferId );

/**
 * @Name:   sesGenericCreateStatusDiagPg()
 *
 * @Description: The function creates the Status diagnostic page.
 *
 * @param PtrSESProcess - Pointer to SES process descriptor for
 *                      which status page size is to be created.
 * @param PtrDiagPgSz - Pointer to U32 variable which is used to
 *                    return the size of the page created.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 * @return PU8 Pointer to generated page.
 *
 * @note The function has to be called with the coupling data
 *       structure mutex lock taken. It has multiple returns.
 *
 *****************************************************************************/
PU8 sesGenericCreateStatusDiagPg(PTR_SES_PROCESS_DESC PtrSESProcess,
                                 PU32 PtrDiagPgSz,
                                 U32 SesTargetId );


/**
 * @Name:   sesGenericHndlCntrlDiagPg()
 *
 * @Description: This function implements traversal of the
 *             intermediate data structure describing the SES
 *             domain and invoking the control function of
 *             instances of element types if the 'select' bit
 *             corresponding to that element is set in the
 *             control diagnostic page. The data structure is
 *             traversed in the standard order described in the
 *             design document.
 *
 * @param PtrSESProcess - The pointer to the SES process
 *                      instance to which the control page is
 *                      written to.
 * @param PtrFrmBuf - The pointer to control data that is
 *                  written.
 * @param BufLength - The length of data in bytes in the
 *                  PtrFrmBuf.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 * @retval #SES_CNTRL_PG_HANDLING_SUCCESS if command executed successfully
 * @retval #SES_CNTRL_PG_HANDLING_ILLEGAL_LENGTH invalid page length
 * @retval #SES_CNTRL_PG_HANDLING_ILLEGAL_GEN_COUNT inconsistent gen count
 * @retval #SES_CNTRL_PG_HANDLING_NO_ACCESS other access violations
 *
 * @note The function has to be called with the intermediate data structure
 *       mutex lock taken.
 *
 *****************************************************************************/
CNTRL_DIAG_PG_HANDLING_STATUS sesGenericHndlCntrlDiagPg(
                                PTR_SES_PROCESS_DESC PtrSESProcess,
                                PU8 PtrFrmBuf,
                                U32 BufLength,
                                U32 SesTargetId);


/**
 * @Name:   sesGenericCreateConfigDiagPg()
 *
 * @Description: This function implements traversal of the
 *             intermediate data structure describing the SES
 *             domain and copying the configuration data of each
 *             instance of the supported element types. The
 *             data structure is traversed in the standard order
 *             described in the design document.
 *
 * @param PtrSESProcess - The pointer to the SES process
 *                      instance whose SES configuration
 *                      diagnostic page is to be generated.
 * @param PtrDiagPgSz - The pointer into a U32 variable using
 *                    which the size of the configuration page
 *                    is returned. This value is used for
 *                    transmitting the response.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 * @return A pointer to the buffer holding the configuration
 *         diagnostic page (page 1).
 *
 * @note The memory allocated in the function is released by us
 *       after the SSP Traget module transmits the data to the
 *       initiator.
 *       The function has to be called with the intermediate data structure
 *       mutex lock taken.
 *       This function has multiple returns.
 *
 *****************************************************************************/
PU8 sesGenericCreateConfigDiagPg(PTR_SES_PROCESS_DESC PtrSESProcess,
                                 PU32 PtrDiagPgSz,
                                 U32 SesTargetId);

/**
 * @Name:   sesGenericDownloadMicrocodeControlDiagPage()
 *
 * @Description: This function implements handling of download
 *             microcode control diagnostic page.
 *
 * @param PtrCmdData - Pointer to SCSI command context.
 *
 * @param PtrSESProcess - The pointer to the SES process
 *                      instance to which the download microcode
 *                      control page is written to.
 * @param PtrFrmBuf - The pointer to download microcode control
 *                  data that is written.
 * @param BufLength - The length of data in bytes in the
 *                  PtrFrmBuf.
 *
 * @retval #SES_DOWNLOAD_MICROCODE_PG_HANDLING_SUCCESS - The
 *     page has been handled. In case of error the status
 *     descriptor of the subenclosure is updated accordingly.
 * @retval #SES_DOWNLOAD_MICROCODE_PG_ILLEGAL_SUB_ENCLOSURE_ID -
 *     The subenclosure ID was invalid or unable to be accessed
 *     because an expected pointer was null.
 * @retval #SES_DOWNLOAD_MICROCODE_PG_HANDLING_ILLEGAL_LENGTH -
 *     The length of the data parameter is shorter than
 *    the download microcode control page fixed header of
 *    download microcode page.
 * @retval #SES_DOWNLOAD_MICROCODE_PG_ILLEGAL_GEN_COUNT - The
 *         generation count is illegal.
 *
 *       The function has to be called with the intermediate data structure
 *       mutex lock taken. Also the function returns from multiple locations.
 *
 *****************************************************************************/
SES_DOWNLOAD_MICROCODE_DIAG_PG_HANDLING_STATUS
                                sesGenericDownloadMicrocodeControlDiagPage(
                                PTR_SCSI_CMD_DATA PtrCmdData,
                                PTR_SES_PROCESS_DESC PtrSESProcess,
                                PU8 PtrFrmBuf,
                                U32 BufLength );

/**
 * @Name:   sesGenericCreateElemDescDiagPg()
 *
 * @Description: This function creates the Element Descriptor diagnostic page
 *               and returns the same. It also returns the size of the response
 *               as an out parameter.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for which this
 *                        page is to be created.
 * @param PtrDiagPgSz   - Pointer to the U32 variable where the response size
 *                        will be returned.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 * @return PU8 Pointer to the response buffer on success.
 *             NULL in case there was an error.
 *
 * @note The memory allocated in the function is released by caller after the
 *       SSP Traget module transmits the data to the initiator.
 *       The function has to be called with the intermediate data structure
 *       mutex lock taken.
 *       This function has multiple returns.
 *
 *****************************************************************************/
PU8 sesGenericCreateElemDescDiagPg(PTR_SES_PROCESS_DESC PtrSESProcess,
                                   PU32 PtrDiagPgSz,
                                   U32 SesTargetId );

/**
 * @Name:   sesGenericCreateSubEnclsrNicknameStausDiagPg()
 *
 * @Description: This function creates the Subenclosure Nickname status
 *               diagnostic page and returns the same. It also returns the size
 *               of the response as an out parameter.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for which this
 *                        page is to be created.
 * @param PtrDiagPgSz   - Pointer to the U32 variable where the response size
 *                        will be returned.
 *
 * @return PU8 Pointer to the response buffer on success.
 *             NULL in case there was an error.
 *
 * @note The memory allocated in the function is released by caller after the
 *       SSP Traget module transmits the data to the initiator.
 *       The function has to be called with the intermediate data structure
 *       mutex lock taken.
 *       This function has multiple returns.
 *
 *****************************************************************************/
PU8 sesGenericCreateSubEnclsrNicknameStausDiagPg(
    PTR_SES_PROCESS_DESC PtrSESProcess,
    PU32 PtrDiagPgSz );


/**
 * @Name:   sesGenericHndlSubEnclsrNicknameControlDiagPg()
 *
 * @Description: This function implements handling of subenclosure nick name
 *               control diagnostic page.
 *
 * @param PtrSesProcess - Pointer to the SES process instance for which this
 *                        page is to be created.
 * @param PtrBuf - The pointer which contains control data.
 * @param PtrRetryAttempts - Number of attempts the hardware tried to write on
 *                        persistent medium in case of error.
 *
 * @retval #SNNS_NO_ERROR - The page has been handled successfully.
 * @retval #SNNS_NICKNAME_OUT_OF_RANGE - Nickname value contains ASCII out of range.
 * @retval #SNNS_WRITING_ERROR - Unable to write the data to persistent storage.
 * @retval #SNNS_ILLEGAL_GEN_COUNT - Generation code mismatch.
 * @retval #SNNS_PG_HANDLING_ILLEGAL_LENGTH - Page length does not match.
 * @retval #SNNS_SUBENCLSR_ABSENT - Invalid subenclosure sent from client.
 *
 * @note The function has to be called with the intermediate data structure
 *       mutex lock taken.
 *
 *****************************************************************************/
SES_SUBENCLSR_NICKNAME_STATUS sesGenericHndlSubEnclsrNicknameControlDiagPg(
                                 PTR_SES_PROCESS_DESC PtrSesProcess,
                                 PU8 PtrBuf,
                                 PU16 PtrRetryAttempts );

/**
 * @Name:   sesGenericCreateStringInDiagPg()
 *
 * @Description: This function creates the String In diagnostic
 *               page and returns the same. It also returns the size of the
 *               response as an out parameter.
 *
 * @param PtrSesProcess - Pointer to the SES process instance for which this
 *                        page is to be created.
 * @param PtrDiagPgSz   - Pointer to the U32 variable where the response size
 *                        will be returned.
 *
 * @return PU8 Pointer to the response buffer.
 *
 * @note The memory allocated in the function is released by us after the SSP
 *       Traget module transmits the data to the initiator.
 *       The function has to be called with the intermediate data structure mutex
 *       lock taken.
 *
 *****************************************************************************/
PU8 sesGenericCreateStringInDiagPg( PTR_SES_PROCESS_DESC PtrSesProcess,
                                    PU32 PtrDiagPgSz );

/**
 * @Name:   sesGenericHndlStringOutControlDiagPg()
 *
 * @Description: This function implements handling of string out control
 *               diagnostic page.
 *
 * @param PtrSesProcess - Pointer to the SES process instance for this
 *                        page.
 * @param PtrBuf - The pointer to  control data.
 *
 * @retval #SES_STRING_OUT_PG_HANDLING_SUCCESS - The page has been handled
 *         successfully.
 *
 * @note The function has to be called with the intermediate data structure
 *       mutex lock taken.
 *
 *****************************************************************************/
SES_STRING_OUT_DIAGNOSTIC_PAGE_STATUS
      sesGenericHndlStringOutControlDiagPg( PTR_SES_PROCESS_DESC PtrSesProcess,
                                            PU8 PtrBuf );


/**
 * @Name:   BYTE_SWAP()
 *
 * @Description: The function swaps 32 bit data.
 *
 * @param Data - The data to be swapped.
 *
 * @return U32 swapped data.
 *
 *****************************************************************************/
U32 BYTE_SWAP(U32 Data);

/**
 * @Name:   BYTE_SWAP_SHORT()
 *
 * @Description: The function swaps 16 bit data.
 *
 * @param Data - The data to be swapped.
 *
 * @return U16 swapped data.
 *
 *****************************************************************************/
U16 BYTE_SWAP_SHORT(U16 Data);

/**
 * @Name:   sesSetINVOPBit()
 *
 * @Description: The function sets the INVOP bit of the SES
 *             Process descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesSetINVOPBit(PTR_SES_PROCESS_DESC PtrSESProcess);

/**
 * @Name:   sesReSetINVOPBit()
 *
 * @Description: The function resets the INVOP bit of the SES
 *             Process descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesReSetINVOPBit(PTR_SES_PROCESS_DESC PtrSESProcess);

/**
 * @Name:   sesSetINFOBit()
 *
 * @Description: The function sets the INFO bit of the SES
 *             Process descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesSetINFOBit(PTR_SES_PROCESS_DESC PtrSESProcess);

/**
 * @Name:   sesReSetINFOBit()
 *
 * @Description: The function resets the INFO bit of the SES
 *             Process descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesReSetINFOBit(PTR_SES_PROCESS_DESC PtrSESProcess);

/**
 * @Name:   sesSetNONCRITBit()
 *
 * @Description: The function sets the NONCRIT bit of the SES Process
 *             descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesSetNONCRITBit(PTR_SES_PROCESS_DESC PtrSESProcess);

/**
 * @Name:   sesReSetNONCRITBit()
 *
 * @Description: The function resets the NONCRIT bit of the SES Process
 *             descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesReSetNONCRITBit(PTR_SES_PROCESS_DESC PtrSESProcess);

/**
 * @Name:   sesSetCRITBit()
 *
 * @Description: The function sets the CRIT bit of the SES
 *             Process descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesSetCRITBit(PTR_SES_PROCESS_DESC PtrSESProcess);

/**
 * @Name:   sesReSetCRITBit()
 *
 * @Description: The function resets the CRIT bit of the SES
 *             Process descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesReSetCRITBit(PTR_SES_PROCESS_DESC PtrSESProcess);

/**
 * @Name:   sesSetUNRECOVBit()
 *
 * @Description: The function sets the UNRECOV bit of the SES
 *             Process descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesSetUNRECOVBit(PTR_SES_PROCESS_DESC PtrSESProcess);

/**
 * @Name:   sesReSetUNRECOVBit()
 *
 * @Description: The function resets the UNRECOV bit of the SES
 *             Process descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesReSetUNRECOVBit(PTR_SES_PROCESS_DESC PtrSESProcess);


/**
 * @Name: sesCheckOverrideForDisplayCondition()
 * @Description: For a given control page request This function checks
 *           the current condition code with previously displayed
 *           condtions doe display override.
 *
 * @param PtrCurDisplayConditions - Pointer to array of already displayed
 *       conditions with which current condtion to be checked for override.
 *
 * @param DisplayCounter -  counter for the number of conditions
 *                 displayed for current control request.
 *
 * @param  CurCondition -  condition to be checked for override.
 *
 * @retval TRUE - No override found.
 * @retval FALSE - Override found.
 *
 *****************************************************************************/
BOOL sesCheckOverrideForDisplayCondition( PU8 PtrCurDisplayConditions,
           U8 DisplayCounter, U8 CurCondition );

/**
 * @Name: sesPriorityConditionDisplay()
 * @Description: This function is used to display maximum possible
 *           set conditions for a given control page request.
 *
 * @param   PtrContextInfo - pointer to context info structure
 *                  for low level driver.
 * @param   PtrCondStatus -  Pointer to Array of status info for all the
 *                  conditions for a given control page request.
 * @param   PtrCondPriorityIndex - Pointer to array of indexes for
 *                   prioritized conditions.
 *
 *****************************************************************************/
void sesPriorityConditionDisplay( void * PtrContextInfo,
                                  PU8 PtrCondStatus,
                                  PU8 PtrCondPriorityIndex );

/**
 * @Name:   sesPreparePrioritizedConditionIndex()
 * @Description: This function prioritizes the conditions from priorities given
 *               in the ses config page and prepares the array of indexes for
 *               prioritized conditions.
 *
 * @param PtrCondPriorities  Pointer to array of condition priorities as input
 *                           which need to be sorted
 * @param PtrCondPriorityIndex  Pointer to array of indexes which need to be
 *                              prepared for prioritized conditions as output.
 * @param MaxSize  maximum number of available conditions for an element.
 *
 *****************************************************************************/
void sesPreparePrioritizedConditionIndex( PU8 PtrCondPriorities,
           PU8 PtrCondPriorityIndex, U8 MaxSize );


/**
 * @Name: sesCheckDeviceOverrideForDisplayCondition()
 * @Description: For a given control page request this function checks
 *               the current condition code with previously displayed
 *               conditions for display override.
 *
 * @param  PtrCurDisplayConditions - Pointer to array of already displayed
 *                                   conditions with which current condition to
 *                                   be checked for override.
 *
 * @param  DisplayCounter - Counter for the number of conditions
 *                          displayed for current control request.
 *
 * @param  CurCondition - Condition to be checked for override.
 *
 * @retval #TRUE - No override found.
 * @retval #FALSE - Override found.
 *
 *****************************************************************************/
BOOL sesCheckDeviceOverrideForDisplayCondition( PU8 PtrCurDisplayConditions,
           U8 DisplayCounter, U8 CurCondition );

/**
 * @Name: sesDevicePriorityConditionDisplay()
 * @Description: This function is used to display maximum possible
 *               set conditions for a given control page request.
 *
 * @param  PtrContextInfo - Pointer to context info structure
 *                          for low level driver.
 * @param  PtrCondStatus - Pointer to Array of status info for all the
 *                         conditions for a given control page request.
 * @param  PtrCondPriorityIndex - Pointer to array of indexes for
 *                                prioritized conditions.
 *
 *****************************************************************************/
void sesDevicePriorityConditionDisplay( void * PtrContextInfo,
                                        PU8 PtrCondStatus,
                                        PU8 PtrCondPriorityIndex );


/**
 *  Utility functions for Supported Diag pages feature
 */

/**
 * @Name: sesEnableSupportedPage()
 *
 * @Description: If  the  provided PageCode is implemented/supported, marks the
 *               corresponding entry as ENABLED, so that it is considered while
 *               building the supported pages list.
 *
 * @param PageCode Diag page code to enable.
 *
 *
 * @note This  function  is  called while parsing the SES cfg page so that diag
 *       pages can be enabled selectively based on provided cfg.
 *
 *****************************************************************************/
void sesEnableSupportedPage( U8 PageCode );


/**
 * @Name: sesEnableAllSupportedPages()
 *
 * @Description: Enables  all  the  implemented/supported diag pages so that all
 *               of them are considered while building the supported pages list.
 *
 *
 * @note This function is called while parsing the SES cfg page when it is found
 *       that  diag pages info is missing in the cfg page and so all implemented
 *       diag pages are to be enabled as a default action.
 *
 *****************************************************************************/
void sesEnableAllSupportedPages( void );


/**
 * @Name: sesIsSupportedDiagPage()
 *
 * @Description: The function indicates if the given diagnostic page code is
 *               supported or not
 *
 * @param PageCode Diagnostic page code
 *
 * @retval #TRUE if the given diagnostic page is supported, or if there was no
 *         supported pages info available in config page.
 * @retval #FALSE if the given diagnostic page is not supported.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
BOOL sesIsSupportedDiagPage( U8 PageCode );


/**
 * @Name:   sesGenericHndlThresholdOutControlDiagPg()
 *
 * @Description: This function implements traversal of the
 *             intermediate data structure describing the SES
 *             domain and invoking the control function of
 *             instances of element types if the 'select' bit
 *             corresponding to that element is set in the
 *             control diagnostic page. The data structure is
 *             traversed in the standard order described in the
 *             design document.
 *
 * @param PtrSESProcess - The pointer to the SES process
 *                      instance to which the control page is
 *                      written to.
 * @param PtrFrmBuf - The pointer to control data that is
 *                  written.
 * @param BufLength - The length of data in bytes in the
 *                  PtrFrmBuf.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 * @retval #SES_THRESHOLD_OUT_PG_HANDLING_SUCCESS if command
 *         executed successfully
 * @retval #SES_THRESHOLD_OUT_PG_HANDLING_ILLEGAL_LENGTH invalid
 *         page length
 * @retval #SES_THRESHOLD_OUT_PG_HANDLING_ILLEGAL_GEN_COUNT
 *         inconsistent gen count
 *
 *****************************************************************************/
THRESHOLD_OUT_DIAG_PG_HANDLING_STATUS sesGenericHndlThresholdOutControlDiagPg(
                                PTR_SES_PROCESS_DESC PtrSESProcess,
                                PU8 PtrFrmBuf,
                                U32 BufLength,
                                U32 SesTargetId );

/**
 * @Name:   sesGenericCreateThresholdInStatusDiagPg()
 *
 * @Description: The function creates the threshold In
 *             diagnostic page.
 *
 * @param PtrSESProcess - Pointer to SES process descriptor for
 *                      which status page size is to be created.
 * @param PtrDiagPgSz - Pointer to U32 variable which is used to
 *                    return the size of the page created.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 * @return Pointer to SES threshold data.
 *
 * @note Returned data must be deallocated by user.
 *       This function has multiple returns.
 *
 *****************************************************************************/
PU8 sesGenericCreateThresholdInStatusDiagPg( PTR_SES_PROCESS_DESC PtrSESProcess,
                                             PU32 PtrDiagPgSz,
                                             U32 SesTargetId );

/**
 * @Name:   sesGetLibRevision()
 *
 * @Description: This API gets the SDK's ses library revision info
 *
 * @return  PTR_FW_VERSION which gets populated with the revision info
 *
 * @note The sesVersion.h header file is auto generated
 *
 *****************************************************************************/
PTR_FW_VERSION sesGetLibRevision( void );

/**
 * @Name: sesGetElementTypeDesc()
 *
 * @Description: Returns a pointer to the indicated element type's descriptor
 *               from the list of types in the subenclosure descriptor.
 *
 * @param PtrEncl - Pointer to the enclosure descriptor to search.
 * @param ElementType - Specifies the type of element (e.g., COOLING_ELEMENT).
 *
 * @return A pointer to the requested element type descriptor or NULL if no
 *         matching descriptor exists.
 *****************************************************************************/
PTR_SES_ELEMENT_TYPE_LIST sesGetElementTypeDesc(
                                        PTR_SES_SUB_ENCLOSURE_DESC PtrEncl,
                                        ELEMENT_TYPE_CODE ElementType );

/**
 * @Name: sesCountMaskedElemObjs()
 *
 * @Description: Returns a count of the number of individual elements that match
 *               the provided host mask.
 *
 * @param PtrElement - List of element object descriptors to be counted.
 * @param SesTargetId - An ID to apply to each element object to determine whether
 *                      it should be counted.
 *
 * @return A count of the number of element objects matching the host mask. This
 *         value is zero if a null list was provided.
 *****************************************************************************/
U32 sesCountMaskedElemObjs( PTR_SES_ELEMENT_LIST PtrElement,
                            U32 SesTargetId );

/**
 * @Name: sesCountElementObjects()
 *
 * @Description: Returns a count of the number of individual elements.
 *
 * @param PtrElemType - Pointer to the element type to be evaluated.
 *
 * @return A count of the number of individual elements.
 *****************************************************************************/
U32 sesCountElementObjects( PTR_SES_ELEMENT_TYPE_LIST PtrElemType );

/**
 * @Name: sesGenericPerformStatUpdate()
 *
 * @Description: Performs status and target mask updates for all elements.
 *               This function is called regularly by the SES update thread
 *               and by the diagnostic page when needed.
 *
 * @param PtrSESProcess - Pointer to SES process descriptor.
 *
 * @note This function should only be called with the SES data structure
 *       mutex reserved.
 *
 *****************************************************************************/
void sesGenericPerformStatUpdate( PTR_SES_PROCESS_DESC PtrSESProcess );

/**@}*/
#endif
