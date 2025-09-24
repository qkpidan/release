/***************************************************************************
 *                                                                         *
 *  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliMfgConfig.h
 *          Title:  Atlas HAL MFG config data access API
 *     Programmer:  Kevin Mocklin
 *  Creation Date:  February 23, 2015
 *
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  08/23/24  PK    DCSG01774678:  Added CompressThreshold field to Health trace config.
 *  09/03/24  VPK   DCSG01744004:  Added definitions for MPI management access
 *                                 control support
 *  09/06/24  ASV   DCSG01766230:  Payload ID selection for Request/Response communication model.
 *  08/23/24  PK    DCSG01774678:  Added CompressThreshold field to Health trace config.
 *  08/12/24  MG    DCSG01756521:  Add Multiswitch Firmware Update Page (E025)
 *  08/02/24  SH    DCSG01770431:  Replaced non breaking space character to regular space character
 *  08/01/24  SH    DCSG01765552:  Add station config page (0xE026)
 *  07/31/24  SH    DCSG01769494:  Reverted DCSG01765552
 *  07/30/24  RS    DCSG01765005:  Added page (E024) and structure _HALI_EVENT_HISTORY_CFG 
 *                                 for Event history configuration parameters
 *  02/12/24  KB    DCSG01599723:  Add SMAPI PCIe Capability Access Configuration
 *                                 Page (E023)
 *  04/24/23  SYI   DCSG01465652:  Add comments for Atlas1 0xE030~0xE032 fabric pages
 *  02/28/23  GH    DCSG01437777:  Add comments for Ethernet page IDs E014,15,16
 *  02/23/23  ASV   DCSG01427095:  CSET of DCSG01361360:  MCTP Master address and data
 *                                 NACK delay field unit changed
 *  02/02/23  LT    DCSG01314161:  Add vDSP and pDSP mapping Page (0xE022)
 *  12/06/22  SYI   DCSG01376758:  Change SM_API Global Access Page ID to 0xE021
 *  11/03/22  PRV   DCSG01352552:  Add MCTP Page Id used by OOB Shim layer
 *  11/02/22  SYI   DCSG01352580:  Add SM_API Transport Access Page ID (0xE020)
 *  09/09/22  KB    DCSG01302701:  Add tracemask for security library
 *  06/02/22  AH    DCSG01147886:  Define maximum platform serial number length
 *  03/24/22  MS    DCSG01131506:  CSET DCSG01113394: Add config page for DMA
 *                                 recovery support
 *  03/03/22  DC    DCSG91137457:  Add SpiTraceMask to HALI_MFG_CONFIG_HEALTH_TRACING
 *  02/25/22  KD    DCSG01101850:  OOB trace mask handling
 *  02/11/22  SYI   DCSG01139519:  CSET DCSG01005514 Renamed page 0xEE30 from
 *                                 DomainList to FabricOpt
 *  12/23/21  KB    DCSG01101836:  Update MCTP ISTWI config page
 *  10/25/21  MS    DCSG00945623:  Updated MCTP config page based on OOB library
 *  10/07/21  KB    DCSG01070402:  Update MCTP ISTWI config page
 *  06/01/21  JY    DCSG00960559:  Update GPIO config for Atlas2
 *  04/16/21  DC    DCSG00815508:  Add config pages to support fabric
 *  06/23/20  MS    DCSG00247981:  Added entry for Addr NACK retry timer
 *  04/25/20  JA    DCSG00118336:  Change HALI_MFG_CONFIG_REPORT_GENERAL to
 *                                 HALI_MFG_CONFIG_ELI
 *  11/18/19  PS    PEXSW-1370:    Added Non-volatile config page to support
 *                                 multiple SPI devices
 *  05/22/19  MS    PEXSW-323:     Added PLDM support config page IDs
 *  05/21/19  VP    PEXSW-1170:    Add backplance trace mask to Health config
 *  12/21/18  SRD   PEXSW-50:      Added backplane support config page IDs
 *  06/11/18  VP    PEXSW-335:     PullUpPullDown and TerminationCtl in GPIO
 *                                 pin config bit positions needed to be swapped
 *                                 to match XML configuration files
 *  02/06/18  BP    SCGCQ00997156: Removed unused defines.
 *  01/22/18  BP    SCGCQ01040965: Updated comment in HALI_MFG_CONFIG_MFG_INFO.
 *  11/22/17  VHM   SCGCQ01513633: Support MCTP discovery over PCIe VDM.
 *                                 Add parameter settings structure related to
 *                                 discovery.
 *  11/20/17  JM    SCGCQ01499052: Remove support for I2C DMA feature.
 *  08/10/17  JM    SCGCQ01385689: Updated GPIO Pin Config struct to support
 *                                 hardware register changes.
 *  07/17/17  DJG   SCGCQ01310363: Add support for BCM54216E.
 *  07/03/17  VHM   SCGCQ01233847: Add MCTP cfg page IDs and data structures.
 *  06/27/17  BP    SCGCQ01316723: Added TraceNumSlices.
 *  05/10/17  DJG   SCGCQ01332193: Restored NetX and Telnet server support.
 *  04/27/17  JM    SCGCQ01333018: Updated HALI_MFG_CONFIG_GPIO structure.
 *  03/24/17  DJG   SCGCQ01049639: Add watchdog timer support.
 *  11/07/16  BP    SCGCQ01092266: Updated Enclosure Logic ID comment.
 *  10/18/16  JM    SCGCQ01176750: Added GPIO Pin Configuration page.
 *  08/30/16  KAM   SCGCQ01171343: Removed phy enable and routing page
 *  08/29/16  BP    SCGCQ01170352: Updated Doxygen for Atlas and removed
 *                                 obsolete defines.
 *  06/29/16  BP    SCGCQ01043991: Remove HALI_MFG_CONFIG_MEMORY_ACCESS_ID.
 *  06/30/16  JM    SCGCQ01044005: Remove refs to HAL_EXP_NUM_PHYS.
 *  06/07/16  KAM   SCGCQ01110325: Remove connector info page.
 *  06/07/16  KAM   SCGCQ01040605: Remove port layer code
 *  06/03/16  BP    SCGCQ01040147: Updated page IDs to comply with MPI spec.
 *  05/11/16  BP    SCGCQ01040143: Removed unused page references.
 *  03/28/16  JM    SCGCQ01040107: Modify SGPIO config page to contain an
 *                  SGPIO block number and utilize single config page ID
 *                  FF1C.
 *  02/20/16  SAN   SCGCQ00868570: Add PCIe Manager config pages FF33h & FF34h
 *  01/20/16  JTC   SCGCQ00897913: Added initial persistent MPI Config Pages.
 *  10/23/15  KAM   SCGCQ00938813: Add PMG tracing support.
 *  08/17/15  BP    SCGCQ00903158: GPIO configuration page 0xFF30 added.
 *  06/22/15  JTC   SCGCQ00879345: Added field to enable ISTWI DMA
 *  02/23/15  KAM   Initial version for Dragon from Cub.
 *
 * Description
 * ------------
 *  This file contains API for accessing HAL specific config page data.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_MFG_CONFIG_H
#define _HALI_MFG_CONFIG_H

/** @addtogroup haliMfgConfig HAL Manufacturing Config Page Data Access API
 * @brief MFG PAGES: Page IDs for configuration page data, used by
 * oemPlatformCallback.c.
 *  @{ */

/**
 *  Starting SDK page ID for Unit Specific Configuration pages.
 *  All SDK Unit Specific Configuration pages must be above this MIN.
 */
#define HALI_SDK_MFG_UNIT_SPECIFIC_PAGE_ID_MIN        0xE000
/**
 *  Maximum SDK page ID for Unit Specific Configuration pages
 *  All SDK Unit Specific Configuration pages must be below this MAX.
 */
#define HALI_SDK_MFG_UNIT_SPECIFIC_PAGE_ID_MAX        0xE0FF


/**
 *  Starting OEM page ID range for Unit Specific Configuration pages
 *  All OEM Unit Specific Configuration pages must be above this MIN.
 */
#define HALI_OEM_MFG_UNIT_SPECIFIC_PAGE_ID_MIN        0xF000
/**
 *  Maximum OEM page ID range for Unit Specific Configuration pages
 *  All OEM Unit Specific Configuration pages must be below this MAX.
 */
#define HALI_OEM_MFG_UNIT_SPECIFIC_PAGE_ID_MAX        0xFFFE

 /** Invalid page ID. */
#define HALI_MFG_CONFIG_INVALID_PAGE_ID               0xFFFF

/**
 *  Configuration pages are comprised of an 8-bit page type combined
 *  with an 8-bit page number. This macro provides a simple way to
 *  combine the page type and number.
 */
#define HALI_MFG_PAGE_ID(PageType,PageNum)           ( ((PageType)<<8) | (PageNum) )


 /** Page type for configuration pages */
#define HALI_MFG_CONFIG_SDK_PAGETYPE                  0xE0

 /** Unit Specific Configuration Page for SAS address. */
#define HALI_MFG_CONFIG_SAS_ADDRESS_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x00)
 /** Unit Specific Configuration Page for enclosure logical ID. */
#define HALI_MFG_CONFIG_ELI_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x01)
 /** Unit Specific Configuration Page for serial number. */
#define HALI_MFG_CONFIG_VPD_UNIT_SERIAL_NUM_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x02)
 /** Unit Specific Configuration Page for VPD additional descriptors */
#define HALI_MFG_CONFIG_VPD_ADDITIONAL_DESCRIPTORS_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x03)
 /** Manufacturing information page identifier. */
#define HALI_MFG_CONFIG_MFG_INFO_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x04)
 /** Health page identifier. */
#define HALI_MFG_CONFIG_HEALTH_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x06)
 /** Manufacturing image version. */
#define HALI_MFG_CONFIG_MFG_IMG_VER_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x07)
 /** ISTWI configuration page identifier. */
#define HALI_MFG_CONFIG_ISTWI_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x08)
 /** LED page identifier */
#define HALI_LED_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x09)
 /** SGPIO configuration page identifier */
#define HALI_SGPIO_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x0A)
 /** SGX SGPIO page identifier. */
#define HALI_MFG_CONFIG_SGX_SGPIO_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x0B)
 /** SGX ISTWI page identifier. */
#define HALI_MFG_CONFIG_SGX_ISTWI_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x0C)
 /** GPIO configuration page identifier. */
#define HALI_MFG_CONFIG_GPIO_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x0D)
 /** PCIe Manager global options page identifier. */
#define HALI_MFG_CONFIG_PMG_GLOBAL_OPT_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x0E)
 /** PCIe Manager host synthetic options page identifier. */
#define HALI_MFG_CONFIG_PMG_HOST_SYNTH_OPT_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x0F)
 /** Command line interface application page identifier. */
#define HALI_MFG_CONFIG_CLI_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x10)
 /** Inquiry application page identifier. */
#define HALI_MFG_CONFIG_INQUIRY_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x11)
 /** Arbitrary reg settings application page identifier. */
#define HALI_MFG_CONFIG_ARBITRARY_REG_SETTINGS_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x12)
 /** GPIO Mux page identifier. */
#define HALI_MFG_CONFIG_GPIO_PIN_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x13)

/** TCP/IP page identifier.
 *  These pages are currently used in Atlas1 but not in Atlas2 */
#define HALI_MFG_CONFIG_TCPIP_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x14)
 /** Ethernet Settings page identifier */
#define HALI_MFG_CONFIG_ETHERNET_MISC_SETTINGS_ID \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x15)
 /** Ethernet Unique MAC Address page identifier */
#define HALI_MFG_CONFIG_ETHERNET_MAC_PAGE_ID \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x16)

 /** MCTP page identifier. Marked as reserved as only PEX89000
  *  specific page ID to be used */
#define HALI_MFG_CONFIG_MCTP_PAGE_ID_RESERVED  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x17)
 /** MCTP ISTWI page identifier. Marked as reserved as only
  *  PEX89000 specific page ID to be used */
#define HALI_MFG_CONFIG_MCTP_ISTWI_PAGE_ID_RESERVED  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x18)
 /** MCTP PCIe Disc page identifier. */
#define HALI_MFG_CONFIG_MCTP_PCIE_DISC_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x19)
 /** Backplane ISTWI page identifier. */
#define HALI_MFG_CONFIG_BPLANE_ISTWI_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x1A)
 /** Backplane Connector  page identifier. */
#define HALI_MFG_CONFIG_BPLANE_CONNECTOR_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x1B)
 /** PLDM Configuration page identifier. */
#define HALI_MFG_CONFIG_PLDM_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x1C)
 /** PLDM Temperature Threshold page identifier. */
#define HALI_MFG_CONFIG_PLDM_TEMP_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x1D)
 /** Non-Volatile configuration Page. */
#define HALI_MFG_SPI_DEVICE_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x1E)
 /** HAL DMA Misc Settings configuration page identifier. */
#define HALI_MFG_HAL_DMA_MISC_CONFIG_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x1F)
 /** TWC/NT2.0 Ingress A-LUT configuration page identifier.
  *  Currently unused for Atlas2 */
#define HALI_MFG_CONFIG_TWC_ING_ALUT_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x20)
 /** HAL SM_API Global Access configuration page identifier. */
#define HALI_MFG_CONFIG_SM_API_GLOBAL_ACCESS_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x21)
 /** vDSP and pDSP mapping page identifier. */
#define HALI_MFG_CONFIG_PMG_VDSP_PDSP_MAPPING_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x22)
 /** SM_API PCIe Capability configuration page identifier. */
#define HALI_MFG_CONFIG_SM_API_PCIE_CAP_ACCESS_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x23)
 /** PCIe Event History configuration page identifier. */
#define HALI_MFG_CONFIG_EVENT_HISTORY_BUFFER  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x24)
 /** Multiswitch firmware update page. */
#define HALI_MFG_CONFIG_MULTISWITCH_FW_UPDATE_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x25)
 /** Station specific config page identifier */
#define HALI_MFG_CONFIG_STATION_CONFIG_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x26)
 /** MPI interaface access control configuration page identifier. */
#define HALI_MFG_CONFIG_MPI_MGMT_ACCESS_CONTROL_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x27)

/** 0xE030~0xE032 is used by Atlas1 TS Fabric Implementation.
 * Unused for Atlas2, keep the ID here to avoid reusing the same IDs */
#define HALI_MFG_CONFIG_FABRIC_OPTIONS_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x30)
#define HALI_MFG_CONFIG_PMG_HOST_SYNTH_REMOTE_DS_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x31)
#define HALI_MFG_CONFIG_PMG_REMOTE_HOST_SYNTH_DS_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x32)



/** OOB Shim layer config pages specific to PEX89000 */
/** MCTP main configuration page identifier. */
#define HALI_OOB_MFG_CONFIG_MCTP_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x117)
/** MCTP ISTWI (I2C/SMBus) page identifier. */
#define HALI_OOB_MFG_CONFIG_MCTP_ISTWI_PAGE_ID  \
            HALI_MFG_PAGE_ID(HALI_MFG_CONFIG_SDK_PAGETYPE, 0x118)


/** MPI Config Pages that require persistence have their page identifier
 *  assigned by the formula: (PageType/ExtPageType << 16) + PageNum.
 */
#define HALI_MFG_CONFIG_MPI_MFG_PAGE_0_ID             0x0900
#define HALI_MFG_CONFIG_MPI_MFG_PAGE_1_ID             0x0901
#define HALI_MFG_CONFIG_MPI_MFG_PAGE_7_ID             0x0907
#define HALI_MFG_CONFIG_MPI_IOC_PAGE_8_ID             0x0108
#define HALI_MFG_CONFIG_MPI_IO_UNIT_PAGE_11_ID        0x0008
#define HALI_MFG_CONFIG_MPI_SAS_IO_UNIT_PAGE_1_ID     0x1001

 /** Vendor Id length. */
#define HALI_MFG_CONFIG_VENDOR_ID_LEN                 (8)
 /** Product Id length. */
#define HALI_MFG_CONFIG_PRODUCT_ID_LEN                (16)
 /** Vendor specific length. */
#define HALI_MFG_CONFIG_VENDOR_SPECIFIC_LEN           (8)
 /** Product revision level length. */
#define HALI_MFG_CONFIG_PRODUCT_REV_LEVEL_LEN         (4)

 /** Ethernet DHCP hostname length. */
#define HALI_MFG_CONFIG_ETHER_DHCP_HOST_NAME_LEN      (24)

 /** Maximum Platform Serial Number length */
#define HALI_MFG_CONFIG_SERIAL_NUM_LEN                (24)

 /** Product Id length. */
#define MFG_IMAGE_VERSION_INFO_PAGE_PRODUCT_ID_LEN    (20)
 /** Platform Id length. */
#define MFG_IMAGE_VERSION_INFO_PAGE_PLATFORM_ID_LEN   (20)

/******************************************************************************/
/*                    ENCLOSURE LOGICAL ID CONFIG PAGE                        */
/******************************************************************************/

/**
 * Structure describing the Enclosure Logical ID
 */
typedef struct _HALI_MFG_CONFIG_ELI
{
    U64 EnclosureLogicalId;

}HALI_MFG_CONFIG_ELI, *PTR_HALI_MFG_CONFIG_ELI;


/******************************************************************************/
/*                        ISTWI CHANNEL PAGE                                  */
/******************************************************************************/

/**
 * Structure describing the ISTWI channel configuration
 */
typedef struct _HALI_MFG_CONFIG_ISTWI_CHANNEL
{
    U32              WrapperSpikeFilter;  /**< Wrapper spike filer. */
    U32              ClockDivider;        /**< Clock divider.       */
    U32              WaitTimer;           /**< Wait timer.          */
    U32              WrapperSdaSetup;     /**< Wrapper SDA setup.   */
    U32              WrapperSdaHold;      /**< Wrapper SDA hold.    */
    U32              WrapperSclHigh;      /**< Wrapper SCL high.    */
    U32              WrapperSclLow;       /**< Wrapper SCL low.     */
}HALI_MFG_CONFIG_ISTWI_CHANNEL, *PTR_HALI_MFG_CONFIG_ISTWI_CHANNEL;


/******************************************************************************/
/*                        MEMORY ACCESS PAGE                                  */
/******************************************************************************/

/**
 * Structure describing the memory access configuration
 */
typedef struct _HALI_MFG_CONFIG_MEMORY_ACCESS
{
    U32   FlashConfig;                 /**< Flash configuration. */
    U32   FlashSize;                   /**< Flash size. */
    U32   GeneralPurposeConfig0;       /**< General purpose configuration 0. */
    U32   GeneralPurpose0Size;         /**< General purpose 0 size. */
    U32   GeneralPurposeConfig1;       /**< General purpose configuration 1. */
    U32   GeneralPurpose1Size;         /**< General purpose 1 size. */
    U32   GeneralPurposeConfig2;       /**< General purpose configuration 2. */
    U32   GeneralPurpose2Size;         /**< General purpose 2 size. */
    U32   GeneralPurposeConfig3;       /**< General purpose configuration 3. */
    U32   GeneralPurpose3Size;         /**< General purpose 3 size. */

}HALI_MFG_CONFIG_MEMORY_ACCESS, *PTR_HALI_MFG_CONFIG_MEMORY_ACCESS;


/******************************************************************************/
/*                        MFG INFO PAGE                                       */
/******************************************************************************/

/**
 * Structure describing the manufacture configuration information
 */
typedef struct _HALI_MFG_CONFIG_MFG_INFO
{
    /** Vendor Identification */
    U8  VendorID[HALI_MFG_CONFIG_VENDOR_ID_LEN];

    /** Product Identification */
    U8  ProductID[HALI_MFG_CONFIG_PRODUCT_ID_LEN];

    /** Product Revision Level */
    U32 ProductRevLevel;

    /** Vendor Specific Data */
    U8  VendorSpecific[HALI_MFG_CONFIG_VENDOR_SPECIFIC_LEN];

} HALI_MFG_CONFIG_MFG_INFO, *PTR_HALI_MFG_CONFIG_MFG_INFO;


/******************************************************************************/
/*                        ARBITRARY REGISTER SETTINGS PAGE                    */
/******************************************************************************/

/** Enum describing the possible operations while storing the data */
typedef enum _HALI_MFG_CONFIG_ARBITRARY_REG_OPERATIONS
{
    /** Assign operation. */
    HALI_MFG_CONFIG_ARBITRARY_REG_OP_ASSIGN = 0x0,
    /** OR operation. */
    HALI_MFG_CONFIG_ARBITRARY_REG_OP_OR,
    /** AND operation. */
    HALI_MFG_CONFIG_ARBITRARY_REG_OP_AND,
    /** NOT operation. */
    HALI_MFG_CONFIG_ARBITRARY_REG_OP_NOT,
    /** Exclusive OR operation. */
    HALI_MFG_CONFIG_ARBITRARY_REG_OP_EXOR,
} HALI_MFG_CONFIG_ARBITRARY_REG_OPERATIONS;

/** Structure describing the Arbitrary Reg Settings */
typedef struct _HALI_MFG_CONFIG_ARBITRARY_REGS
{
    PU32 Address;   /**< Memory mapped address. */
    U32  Data;      /**< Data to be stored/read. */
    U16  Operation; /**< Operation to be performed. */
    U16  Width;     /**< Width of data. */
} HALI_MFG_CONFIG_ARBITRARY_REGS, *PTR_HALI_MFG_CONFIG_ARBITRARY_REGS;


/******************************************************************************/
/*                        ETHERNET MAC ADDRESS UNIT SPECIFIC CONFIG PAGE      */
/******************************************************************************/

/**
 * Structure describing the Ethernet MAC address
 */
typedef struct _HALI_MFG_CONFIG_TCPIP_MACADDR
{
    /** Union for struct & bytewise access. */
    union _HALI_MFG_CONFIG_TCPIP_MACADDR_U
    {
        /** Struct for Ethernet MAC address. */
        struct _HALI_MFG_CONFIG_TCPIP_MACADDR_BYTES
        {
            U8  Byte0;   /**< byte 0, highest order byte */
            U8  Byte1;   /**< byte 1 */
            U8  Byte2;   /**< byte 2 */
            U8  Byte3;   /**< byte 3 */
            U8  Byte4;   /**< byte 4 */
            U8  Byte5;   /**< byte 5, lowest order byte */
        } Bytes;
        /** Bytewise access to MAC address. */
        U8      Byte[6];
    } u;
    /** Reserved. */
    U16 reserved;
} HALI_MFG_CONFIG_TCPIP_MACADDR, *PTR_HALI_MFG_CONFIG_TCPIP_MACADDR;


/******************************************************************************/
/*                        NETX CONFIG PAGE                                    */
/******************************************************************************/

/**
 * Structure describing the Ethernet IP address
 */
typedef struct _HALI_MFG_CONFIG_TCPIP_IPADDR
{
    /** Union for struct, dword & bytewise access. */
    union _HALI_MFG_CONFIG_TCPIP_IPADDR_U
    {
        /** Struct access to IP address. */
        struct _HALI_MFG_CONFIG_TCPIP_IPADDR_BYTES
        {
            U8  Byte0;   /**< byte 0, highest order byte */
            U8  Byte1;   /**< byte 1 */
            U8  Byte2;   /**< byte 2 */
            U8  Byte3;   /**< byte 3, lowest order */
        } Bytes;
        /** Bytewise access to IP address. */
        U8      Byte[4];
        /** Dwordwise access to IP address. */
        U32     Dword;
    } u;
} HALI_MFG_CONFIG_TCPIP_IPADDR, *PTR_HALI_MFG_CONFIG_TCPIP_IPADDR;

/**
 * Structure describing the Ethernet PHY address
 */
typedef struct _HALI_MFG_CONFIG_TCPIP_PHYADDR
{
    /** Union for struct, dword & bytewise access. */
    union _HALI_MFG_CONFIG_TCPIP_PHYADDR_U
    {
        /** Struct access to phy address. */
        struct _HALI_MFG_CONFIG_TCPIP_PHYADDR_BITS
        {
            U32 Address   : 5; /**< Address of the Ethernet PHY device. (0 - 31). */
            U32 Reserved31_5 : 27; /**< Reserved. */
        } Bits;
        /** Dwordwise access to phy address. */
        U32     Dword;
    } u;
} HALI_MFG_CONFIG_TCPIP_PHYADDR, *PTR_HALI_MFG_CONFIG_TCPIP_PHYADDR;

/**
 * Structure describing the Ethernet PHY address
 */
typedef struct _HALI_MFG_CONFIG_TCPIP_VLAN
{
    /** Union for struct, dword & bytewise access. */
    union _HALI_MFG_CONFIG_TCPIP_VLAN_U
    {
        /** Struct access to VLAN configuration. */
        struct _HALI_MFG_CONFIG_TCPIP_VLAN_BITS
        {
            /** VLAN Identifier (VID): A 12-bit field specifying the VLAN ID.
             *  A value of 0 means that the frame doesn't belong to any VLAN;
             *  in this case the 802.1Q tag specifies only a priority and is
             *  referred to as a priority tag. A value of hex FFF is reserved
             *  for implementation use. All other values may be used as VLAN
             *  identifiers, allowing up to 4094 VLANs. On bridges, VLAN 1 is
             *  often reserved for management.
             */
            U32 VlanId        : 12;

            /** Priority Code Point (PCP): A 3-bit field which refers to the
             *  IEEE 802.1p priority. It indicates the frame priority level
             *  from 0 (lowest) to 7 (highest).
             */
            U32 Pcp           : 3;

            /** Canonical Format Indicator (CFI): A 1-bit field. If the value
             *  of this field is 1, the MAC address is in non-canonical format.
             *  If the value is 0, the MAC address is in canonical format. It
             *  is always set to zero for Ethernet switches. CFI is used for
             *  compatibility between Ethernet and Token Ring networks. If a
             *  frame received at an Ethernet port has a CFI set to 1, then that
             *  frame should not be bridged to an untagged port.
             */
            U32 Cfi           : 1;

            /** VLAN enable /disable. (0 = Disable, Any other value = Enable) */
            U32 VlanEnable    : 1;

            U32 Reserved31_17 : 15;     /**< Reserved. */
        } Bits;
        /** Wordwise access to VLAN configuration. */
        U16     Word[2];
        /** Dwordwise access to VLAN configuration. */
        U32     Dword;
    } u;
} HALI_MFG_CONFIG_TCPIP_VLAN, *PTR_HALI_MFG_CONFIG_TCPIP_VLAN;


/**
 * Structure describing the TCP IP KeepAlive Timeout
 */
typedef struct _HALI_MFG_CONFIG_TCPIP_KEEPALIVE
{
    /** Number of seconds for initial keepalive expiration, the default is 2 hours (120 min)*/
    U32 InitialTimeoutSeconds;

    /**  After initial keepalive time expiration, keepalive probe is retired at this interval. Default is 75 seconds. */
    U32 RetryPeriodSeconds;

    /** Number of times to retry the keepalive probe. Default is 10 times. */
    U32 RetryAttempts;

} HALI_MFG_CONFIG_TCPIP_KEEPALIVE, *PTR_HALI_MFG_CONFIG_TCPIP_KEEPALIVE;

/**
 * Structure describing the WOL configuration page.
 */
typedef struct _HALI_MFG_CONFIG_ETHER_WOL
{
    /** Union for struct, dword & bytewise access. */
    union _HALI_MFG_CONFIG_ETHER_WOL_U
    {
        /** Struct access to WOL configuration. */
        struct _HALI_MFG_CONFIG_ETHER_WOL_BITS
        {
            U32 UnicastMatch:1;      /**< 0=Disable; 1=Enable */
            U32 MagicPacketMatch:1;  /**< 0=Disable; 1=Enable  */
            U32 Reserved31_2 :30;    /**< Reserved. */
        } Bits;
        /** Dwordwise access to WOL configuration. */
        U32     Dword;
    } u;

} HALI_MFG_CONFIG_ETHER_WOL, *PTR_HALI_MFG_CONFIG_ETHER_WOL;



/*
 * TCPIP Configuration page related defined values.
 */

/** Static IP configuration. */
#define HALI_MFG_CONFIG_TCPIP_STATIC_IP                  (0x00)

/** Dynamic IP configuration using DHCP protocol. */
#define HALI_MFG_CONFIG_TCPIP_DHCP_ENABLED               (0x01)

/** Dynamic IP configuration using AUTOIP protocol. */
#define HALI_MFG_CONFIG_TCPIP_AUTOIP_ENABLED             (0x02)

/**
 * Dynamic IP configuration using DHCP and AUTOIP protocols both
 * active simultaneously.
 *
 * When DHCP server is available IP address shall be assigned
 * using DHCP protocol, otherwise AUTOIP protocol shall be
 * used to assign IP address in the range of 169.254.0.1 to
 * 169.254.254.255.
 *
 * With AUTOIP address assigned, if DHCP server becomes available,
 * IP assignment by DHCP shall override AUTOIP address assignment.
 *
 * With DHCP address assigned, if DHCP server goes down, the DHCP
 * assigned IP address shall be held till DHCP lease expires and only
 * after which AUTOIP shall override the DHCP address assignment.
 */
#define HALI_MFG_CONFIG_TCPIP_BOTH_DHCP_AUTOIP_ENABLED   \
        ( HALI_MFG_CONFIG_TCPIP_DHCP_ENABLED | \
          HALI_MFG_CONFIG_TCPIP_AUTOIP_ENABLED )

/* DHCP enable configuration value validity check mask. */
#define HALI_MFG_CONFIG_TCPIP_DHCPENABLE_VALID_MASK      (0x03)


/**
 * Structure describing the NetX configuration page.
 */
typedef struct _HALI_MFG_CONFIG_TCPIP
{
    /** Byte0 ,Byte1, Byte2, Byte3 => Byte0 : Byte1 : Byte2 : Byte3*/
    HALI_MFG_CONFIG_TCPIP_IPADDR  IpAddress;

    /** Byte0 ,Byte1, Byte2, Byte3 => Byte0 : Byte1 : Byte2 : Byte3*/
    HALI_MFG_CONFIG_TCPIP_IPADDR  IpSubNetMask;

    /** Byte0 ,Byte1, Byte2, Byte3 => Byte0 : Byte1 : Byte2 : Byte3*/
    HALI_MFG_CONFIG_TCPIP_IPADDR  IpGatewayAddress;

    /** Byte0 ,Byte1, Byte2, Byte3, Byte4, Byte5
        => Byte0 - Byte1 - Byte2 - Byte3 - Byte4 - Byte5*/
    HALI_MFG_CONFIG_TCPIP_MACADDR MacAddress;

    /**
     *  Address of the Ethernet PHY device. (0 - 31)
     *  Note that this field is obsolete with the new detection code.
     */
    HALI_MFG_CONFIG_TCPIP_PHYADDR PhyAddress;

    /** DHCP enable /disable.
        0 = Disable (Static IP),
        1 = Enable Only DHCP Protocol,
        2 = Enable Only AUTO IP Protocol,
        3 = Enable Both DHCP and AUTO IP Protocols
        All other values are reserved. */
    U32 DhcpEnable;

    /** VLAN configuration. */
    HALI_MFG_CONFIG_TCPIP_VLAN VlanCfg;

    /** Enumeration for Ethernet PHY initial speed and duplex setting */
    /*
    0 - Autonegotiation operation
    1 - 1000 MBPS Full duplex operation
    2 - 100 MBPS Full duplex operation
    3 - 10 MBPS Full duplex operation
    4 - 100 MBPS Half duplex operation
    5 - 10 MBPS Half duplex operation
    */
    U32 PhyInitMode;

    /** Netx TCP IP Keep Alive Timeout applicable to all TCP sockets:
     *  InitialTimeoutSeconds    (DWORD0)
     *  RetryPeriodSeconds       (DWORD1)
     *  RetryAttempts            (DWORD2)
     */
    HALI_MFG_CONFIG_TCPIP_KEEPALIVE TcpKeepAliveTimeout;

    /** Wake On Lan configuration */
    HALI_MFG_CONFIG_ETHER_WOL WolConfig;

    /** Periodic timer value used to check Ethernet link state.
     *  Specified in seconds(Default is 1 sec).
     */
    U32 LinkStateTimerValue;

    /** Host Name to be used by DHCP client to send Request to DHCP server
     *  The DHCP server issue IP register command to DNS server for entry in
     *  look-up table for this IP address & host name
     */
    U8 DhcpHostName[HALI_MFG_CONFIG_ETHER_DHCP_HOST_NAME_LEN];

} HALI_MFG_CONFIG_TCPIP, *PTR_HALI_MFG_CONFIG_TCPIP;


/**
 * Structure describing the Ethernet miscellaneous settings configuration page.
 */
typedef struct _HALI_MFG_CONFIG_ETHERNET_MISC_SETTINGS
{
    /**
     *  Address of the Ethernet PHY device. (0 - 31)
     *  Note that this field is obsolete with the new detection code.
     */
    HALI_MFG_CONFIG_TCPIP_PHYADDR PhyAddress;

    /** Netx TCP IP Keep Alive Timeout applicable to all TCP sockets:
     *  InitialTimeoutSeconds    (DWORD0)
     *  RetryPeriodSeconds       (DWORD1)
     *  RetryAttempts            (DWORD2)
     */
    HALI_MFG_CONFIG_TCPIP_KEEPALIVE TcpKeepAliveTimeout;

    /** Periodic timer value used to check Ethernet link state.
     *  Specified in seconds(Default is 1 sec).
     */
    U32 LinkStateTimerValue;

} HALI_MFG_CONFIG_ETHERNET_MISC_SETTINGS, *PTR_HALI_MFG_CONFIG_ETHERNET_MISC_SETTINGS;


/******************************************************************************/
/*                              HEALTH CONFIG PAGE                            */
/******************************************************************************/

/*
 * Health config page defined values.
 */
#define HALI_MFG_CONFIG_HEALTH_HB_GPIO_NONE                 (0xFF)
#define HALI_MFG_CONFIG_HEALTH_HB_DISABLE_MS_TOGGLE         (0x0000)

/** No logging memory. */
#define HALI_MFG_CONFIG_HEALTH_LOGGING_MEMORY_TYPE_NONE     (0x0)
/** Use flash as logging memory. */
#define HALI_MFG_CONFIG_HEALTH_LOGGING_MEMORY_TYPE_FLASH    (0x2)


/**
 * Structure containing the heartbeat configuration options.  A DWORD value of
 * 0 disables the heartbeat.
 */
typedef struct _HALI_MFG_CONFIG_HEALTH_HEARTBEAT
{
    /** Union for struct, dword & bytewise access. */
    union _HALI_MFG_CONFIG_HEALTH_HEARTBEAT_U
    {
        /** Struct access to heartbeat configuration. */
        struct _HALI_MFG_CONFIG_HEALTH_HEARTBEAT_BYTE
        {
            /** The toggle period in milliseconds. */
            U16 ToggleMs;       /* [15:0] */
            U8  Reserved;       /* [23:16] */   /**< Reserved. */
            /** The GPIO pin to use for the heartbeat.  A value of 0xFF leaves
             *  heartbeat enabled, but not using a GPIO output. */
            U8  GpioPin;        /* [31:24] */
        } Bytes;

        /** Dwordwise access to heartbeat configuration. */
        U32 Dword;
    } u;
} HALI_MFG_CONFIG_HEALTH_HEARTBEAT, *PTR_HALI_MFG_CONFIG_HEALTH_HEARTBEAT;

/** Structure containing the coredump configuration options */
typedef struct _HALI_MFG_CONFIG_HEALTH_COREDUMP_CONFIG
{
    /** Coredump configuration union for bit and bytewise access. */
    union _HALI_MFG_CONFIG_HEALTH_COREDUMP_U
    {
        /** Bit access to coredump configuration. */
        struct _HALI_MFG_CONFIG_HEALTH_COREDUMP_BITS
        {
            /** Flag to indicate whether to generate coredumps during
             *  fatal firmware events
             */
            U8  CoreDumpEnable :1;
            U8  Reserved       :7;
        } Bits;
        U8 Byte;
    } u;
} HALI_MFG_CONFIG_HEALTH_COREDUMP_CONFIG, *PTR_HALI_MFG_CONFIG_HEALTH_COREDUMP_CONFIG;

/**
 * Structure containing the watchdog configuration options.
 */
typedef struct _HALI_MFG_CONFIG_HEALTH_WATCHDOG
{
    /** Union for struct, dword & bytewise access. */
    union _HALI_MFG_CONFIG_HEALTH_WATCHDOG_U
    {
        /** Struct access to watchdog configuration. */
        struct _HALI_MFG_CONFIG_HEALTH_WATCHDOG_BITS
        {
            /** Reserved */
            U32 Reserved1      :16;     /* [15:0] */
            /** Coredump configuration */
            HALI_MFG_CONFIG_HEALTH_COREDUMP_CONFIG CoreDumpConfig;  /* [23:16] */
            /** Reserved */
            U32 Reserved2      :5;      /* [28:24] */
            /** Controls whether or not the HW watchdog results in an ARM reset. */
            U32 ArmResetEnable :1;      /* [29] */
            /** Controls whether or not the HW watchdog results in a switch reset. */
            U32 ChipResetEnable:1;      /* [30] */
            /** Controls whether or not the watchdog is enabled.*/
            U32 WatchdogEnable :1;      /* [31] */

            /** The expiration time of the SW timer in seconds.  Must be
             *  shorter than the HW expiration.  Expiration results in a call
             *  to the watchdog expiration callback. */
            U32 SwTimerExpirationSec       :8;   /* [7:0] */
            /** Reserved */
            U32 Reserved3                  :8;   /* [15:8] */
            /** The expiration time of the ARM Reset timer in seconds.
             *  Must be longer than the ARM Interrupt timer.
             *  Expiration results in an ARM reset if enabled.
             */
            U32 ArmResetTimerExpirationSec :8; /* [23:16] */
            /** The expiration time of the Chip Reset timer in seconds.
             *  Must be longer than the ARM Reset timer.
             *  Expiration results in an chip reset if enabled.
             */
            U32 ChipResetTimerExpirationSec:8; /* [31:24] */
        } Bits;

        /** Bytewise access to watchdog configuration. */
        U8 Bytes[8];
        /** Dwordwise access to watchdog configuration. */
        U32 Dword[2];
    } u;
    /** Reserved. */
    U32 Reserved4;
} HALI_MFG_CONFIG_HEALTH_WATCHDOG, *PTR_HALI_MFG_CONFIG_HEALTH_WATCHDOG;

/** Structure containing the logging configuration options.  A value of 0 in the
 *  upper DWORD disables logging.
 */
typedef struct _HALI_MFG_CONFIG_HEALTH_LOGGING
{
    /** Union for struct, dword & bytewise access. */
    union _HALI_MFG_CONFIG_HEALTH_LOGGING_REGIONS_U
    {
        /** Struct access to logging configuration. */
        struct _HALI_MFG_CONFIG_HEALTH_LOGGING_REGIONS_BYTES
        {
            /** Reserved. */
            U16 Reserved1;      /* [15:0] */
            /** Log threshold. */
            U8  LogThreshold;   /* [23:16] */
            /** Log memory type. */
            U8  LogMemoryType;  /* [31:24] */
        } Bytes;
        /** Dwordwise access to logging configuration. */
        U32 Dword;
    } u;

    /** Reserved. */
    U32 Reserved1;
} HALI_MFG_CONFIG_HEALTH_LOGGING, *PTR_HALI_MFG_CONFIG_HEALTH_LOGGING;

/** Structure containing the trace configuration options.
 */
typedef struct _HALI_MFG_CONFIG_HEALTH_TRACE_OPTIONS
{
    U8 MemRegion;               /**< Memory region. */
    U8 SeverityThreshold;       /**< Severity threshold. */
    U8 CompressThreshold;       /**< Repeated trace compression message threshold. */
    U8 Reserved0;               /**< Reserved. */
} HALI_MFG_CONFIG_HEALTH_TRACE_OPTIONS,
    *PTR_HALI_MFG_CONFIG_HEALTH_TRACE_OPTIONS;

/** Structure containing the tracing configuration options. */
typedef struct _HALI_MFG_CONFIG_HEALTH_TRACING
{
    HALI_MFG_CONFIG_HEALTH_TRACE_OPTIONS TraceOptions;  /**< Trace options. */
    U32 TraceBufferSize;       /**< Trace buffer size. */
    U32 TraceNumSlices;        /**< Number of slices to use for diag buffer updates. */
    U32 HaliTraceMask;         /**< HAL trace mask. */
    U32 FwCoreTraceMask;       /**< Firmware core trace mask. */
    U32 SesTraceMask;          /**< SES trace mask. */
    U32 PmgTraceMask;          /**< PMG trace mask. */
    U32 OemTraceMask;          /**< OEM trace mask. */
    U32 BplTraceMask;          /**< BP trace mask. */
    U32 OobTraceMask;          /**< OOB trace mask. */
    U32 SpiTraceMask;          /**< SPI trace mask. */
    U32 SecTraceMask;          /**< Security trace mask. */
    U32 SmmTraceMask;          /**< SMM trace mask */
} HALI_MFG_CONFIG_HEALTH_TRACING, *PTR_HALI_MFG_CONFIG_HEALTH_TRACING;


/** Structure containing system health information.
  */
typedef struct _HALI_MFG_CONFIG_HEALTH
{
    /** Heartbeat settings. */
    HALI_MFG_CONFIG_HEALTH_HEARTBEAT    HeartbeatSettings;
    /** Watchdog settings. */
    HALI_MFG_CONFIG_HEALTH_WATCHDOG     WatchdogSettings;
    /** Logging settings. */
    HALI_MFG_CONFIG_HEALTH_LOGGING      LoggingSettings;
    /** Tracing settings. */
    HALI_MFG_CONFIG_HEALTH_TRACING      TracingSettings;

} HALI_MFG_CONFIG_HEALTH, *PTR_HALI_MFG_CONFIG_HEALTH;


/**
 * Structure containing the timestamp information at the time of
 * creation of the Mfg image.
 */
typedef struct _HALI_MFG_CONFIG_TIMESTAMP_INFO
{
    /** Union for struct, dword & bytewise access. */
    union
    {
        /** Struct access to timestamp configuration. */
        struct
        {
            U32 CurrentYear           :8;  /* 7:0 */
            U32 Month                 :4;  /* 8: 11 */
            U32 DayOfTheMonth         :5;  /* 12:16 */
            U32 Hour                  :5;  /* 17:21 */
            U32 Minutes               :6;  /* 22:27 */
            U32 reserved              :4;  /* 28:31 */
        } Bits;
        /** Dwordwise access to timestamp configuration. */
        U32     Dword;
        /** Wordwise access to timestamp configuration. */
        U16     Word[2];
        /** Bytewise access to timestamp configuration. */
        U8      Byte[4];
    } u;

} HALI_MFG_CONFIG_TIMESTAMP_INFO, *PTR_HALI_MFG_CONFIG_TIMESTAMP_INFO;

/**
 * This structure contains manufacturing page versioning and customer platform versioning
 * information.
 */
typedef struct _HALI_MFG_CONFIG_MFG_PAGE_VERSION_INFO
{
    /** Union for struct, dword & bytewise access. */
    union _HALI_MFG_CONFIG_MFG_PAGE_VERSION_INFO_U
    {
        /** Struct access to page version information. */
        struct _HALI_MFG_CONFIG_MFG_PAGE_VERSION_INFO_BYTE
        {

            U8  MpMajor;  /* [7:0] */      /**< manufacturing page versioning information. */
            U8  MpMinor;  /* [15:8] */     /**< manufacturing page versioning information. */
            U8  Pmajor;   /* [23:16] */    /**< customer platform versioning information. */
            U8  Pminor;   /* [31:24] */    /**< customer platform versioning information. */

        } Bytes;
        /** Dwordwise access to page version information. */
        U32 Dword;
    } u;
} HALI_MFG_CONFIG_MFG_PAGE_VERSION_INFO, *PTR_HALI_MFG_CONFIG_MFG_PAGE_VERSION_INFO;

/**
 * Structure containing Firmware image revision information.
 */
typedef struct _HALI_MFG_CONFIG_FIRMWARE_VERSION_INFO
{
    /** Union for struct, dword & bytewise access. */
    union _HALI_MFG_CONFIG_FIRMWARE_VERSION_INFO_U
    {
        /** Struct access to firmware version information. */
        struct _HALI_MFG_CONFIG_FIRMWARE_VERSION_INFO_BYTE
        {

            U8  FwMajor;  /* [7:0] */     /**< Firmware major version. */
            U8  FwMinor;  /* [15:8] */    /**< Firmware minor version. */
            U8  FwUnit;   /* [23:16] */   /**< Firmware unit version. */
            U8  FwDev;    /* [31:24] */   /**< Firmware developer version. */

        } Bytes;
        /** Dwordwise access to firmware version information. */
        U32 Dword;
    } u;
} HALI_MFG_CONFIG_FIRMWARE_VERSION_INFO, *PTR_HALI_MFG_CONFIG_FIRMWARE_VERSION_INFO;

/**
 * Structure containing the Product ID and platform ID
 */
typedef struct _HALI_MFG_CONFIG_PRODUCT_PLATFORM_INFO
{
    /** Union for struct, dword & bytewise access. */
    union _HALI_MFG_CONFIG_PRODUCT_PLATFORM_INFO_U
    {
        /** Struct access to product platform information. */
        struct _HALI_MFG_CONFIG_PRODUCT_PLATFORM_INFO_BYTE
        {
            U8    ProductId;       /* [7:0] */          /**< Product Id. */
            U8    PlatformId;      /* [15:8] */         /**< Platform Id. */
            U16   Reserved;        /* [31:16] */        /**< Reserved. */
        } Bytes;

        /** Dwordwise access to product platform information. */
        U32 Dword;
    } u;
} HALI_MFG_CONFIG_PRODUCT_PLATFORM_INFO, *PTR_HALI_MFG_CONFIG_PRODUCT_PLATFORM_INFO;

/**
 * Structure containing Manufacturing Image Version Information Page
 */
typedef struct _HALI_MFG_CONFIG_VERSION_INFORMATION
{
    /** ProductID & Platform ID */
    HALI_MFG_CONFIG_PRODUCT_PLATFORM_INFO     ProductPlatformId;

    /** The Firmware version with which the image is created.
     *  The format of the firmware version is
     *  FWMAJOR, FWMINOR, FWUNIT, and FWDEV */
    HALI_MFG_CONFIG_FIRMWARE_VERSION_INFO      FirmwareVersionId;

    /** Manufacturing page version information such as MPMAJOR and MPMINOR and
      *  Customer platform versioning information such as PMAJOR and PMINOR */
    HALI_MFG_CONFIG_MFG_PAGE_VERSION_INFO      MfgPageVersionId;

    /** The time stamp at the time of creating manufacturing image  */
    HALI_MFG_CONFIG_TIMESTAMP_INFO             TimeStampInfo;

    /** Product name*/
    U8 ProductNameInfo[MFG_IMAGE_VERSION_INFO_PAGE_PRODUCT_ID_LEN];

    /** Platform name */
    U8 PlatformNameInfo[MFG_IMAGE_VERSION_INFO_PAGE_PLATFORM_ID_LEN];

} HALI_MFG_CONFIG_VERSION_INFORMATION, *PTR_HALI_MFG_CONFIG_VERSION_INFORMATION;



/******************************************************************************/
/*                        ISTWI PAGE FOR MULTIPLE CHANNELS                    */
/******************************************************************************/

/**
 * Structure describing the ISTWI channel configuration
 */
typedef struct _HALI_MFG_CONFIG_ISTWI
{
    /** bitmask of channels these apply to */
    U32                             ChannelMask;
    /** The ISTWI settings for this set of channels */
    HALI_MFG_CONFIG_ISTWI_CHANNEL   IstwiChannelPage;
} HALI_MFG_CONFIG_ISTWI, *PTR_HALI_MFG_CONFIG_ISTWI;


/******************************************************************************/
/*              GPIO CONFIGURATION INFORMATION                                */
/******************************************************************************/
typedef struct _HALI_MFG_CONFIG_GPIO
{

    /** Output mode for GPIO15-GPIO0, GPIO31-GPIO16, GPIO47-GPIO32, GPIO63-GPIO48 (2 bits per
     *  GPIO) */
    U32 GpioOutputMode[4];

    /** System LED configuration bit mask:
      _____________________________________________________________________________________________
      |31  - 25 |     24      | 23 - 17 |    16      | 15 - 9  |     8    | 7 - 2   |    1 - 0    |
      |Reserved3|SysLedDataOut|Reserved2|SysLedDataIn|Reserved1|SysLedInEn|Reserved0|SysLedOutMode|
      _____________________________________________________________________________________________
      */
    U32 SysLedOutMode      :  2; // bits  0..1
    U32 Reserved0          :  6; // bits  2..7
    U32 SysLedInEn         :  1; // bit      8
    U32 Reserved1          :  7; // bits  9..15
    U32 SysLedDataIn       :  1; // bit      16
    U32 Reserved2          :  7; // bits 17..23
    U32 SysLedDataOut      :  1; // bit      24
    U32 Reserved3          :  7; // bits 25..31

    /** Input enable for GPIO31-GPIO0, GPIO63-GPIO32  (1=enabled, 0=disabled) */
    U32 GpioInputEnable[2];

    /** Data in for GPIO31-GPIO0, GPIO63-GPIO32  (1=high, 0=low; only applies if
     *  output enabled) */
    U32 GpioDataIn[2];

    /** Data out for GPIO31-GPIO0, GPIO63-GPIO32  (1=high, 0=low; only applies if
     *  output enabled) */
    U32 GpioDataOut[2];

    /** Data output atomic register:
        ___________________________________________________
        | 31  - 30 | 29 - 24 | 23 - 16 | 15 - 8   | 7 - 0 |
        |Reserved5 |  Shift  |Reserved4 |   Mask   | Value |
        ___________________________________________________
        */
    U32 GpioAtomicValue    :  8; // bits  0..7
    U32 GpioAtomicMask     :  8; // bits  8..15
    U32 Reserved4          :  8; // bits  16..23
    U32 GpioAtomicShift    :  6; // bits  24..29
    U32 Reserved5          :  2; // bits  30..31

    /** Polarity for GPIO31-GPIO0, GPIO63-GPIO32 interrupts (1=rising_edge,
     *  0=falling_edge) */
    U32 GpioPolarity[2];

    /** Edge/level Interrupt for GPIO31-GPIO0, GPIO63-GPIO32 (1=Edge-triggered,
     *  0=Level-triggered) */
    U32 GpioEdge[2];

    /** Resync select for GPIO31-GPIO0, GPIO63-GPIO32 (1=enabled, 0=disabled) */
    U32 GpioResync[2];

    /** Interrupt enable for GPIO31-GPIO0, GPIO63-GPIO32 (1=enabled, 0=disabled) */
    U32 GpioIntEn[2];

    /** Interrupt enable clear for GPIO31-GPIO0, GPIO63-GPIO32 (1=enabled, 0=disabled) */
    U32 GpioIntEnClr[2];

    /** Interrupt status for GPIO31-GPIO0, GPIO63-GPIO32 (1=enabled, 0=disabled) */
    U32 GpioIntSts[2];

    /** Raw interrupt status for GPIO31-GPIO0, GPIO63-GPIO32 (1=enabled, 0=disabled) */
    U32 GpioRawIntSts[2];

} HALI_MFG_CONFIG_GPIO, *PTR_HALI_MFG_CONFIG_GPIO;

/******************************************************************************/
/*              GPIO PIN MUX CONFIGURATION INFORMATION                                */
/******************************************************************************/

/** This is the structure defining the GPIO pin bit flags */
typedef struct _HALI_GPIO_PIN_FLAGS
{
    union _HALI_GPIO_PIN_FLAGS_U
    {
        /** Structure for bitwise access. */
        struct _HALI_GPIO_PIN_FLAGS_BITS
        {
            U8 PullUpPullDown  :1; /**< 0=Pulldown enabled, 1=Pullup enabled */
            U8 TerminationCtrl :1; /**< 0=Termination disabled, 1=enabled */
            U8 Reserved0       :6; /**< Reserved */
        } Bits; /**< Bit access. */
        U8 Byte; /**< Byte access. */
    } u;
} HALI_GPIO_PIN_FLAGS, *PTR_HALI_GPIO_PIN_FLAGS;

/** This is the GPIO Pin Configuration structure for a specific pin */
typedef struct _HALI_GPIO_PIN_CONFIG
{
    U8  GpioNum;                            /**< GPIO number that will be configured
                                                 with below settings. */
    U8  AltDataSelect;                      /**< Selected subsystem to control the pin.
                                                 See the hardware specifications for the muxing values. */
    U8  DriveCtl;                           /**< Drive strength of the pin.
                                                 See HALI_GPIO_PIN_DRIVECTL for valid values. */
    U8  PciePort;                           /**< This field is applicable when the AltDataSelect field
                                                 is configured to direct HP_PRSNT, SHPC_PERST,
                                                 or LinkUp signals from the PCIe port number
                                                 specified to the GPIO pin. If not applicable
                                                 then use HALI_GPIO_PIN_PCIE_PORT_NOT_MAPPED. */
    HALI_GPIO_PIN_FLAGS  Flags;             /**< Flags
                                                 See HALI_GPIO_PIN_FLAGS */
    U8  Reserved0;                          /**< Reserved */
    U16 Reserved1;                          /**< Reserved */
} HALI_GPIO_PIN_CONFIG, *PTR_HALI_GPIO_PIN_CONFIG;

/** This is the HAL GPIO Pin Configuration Page structure */
typedef struct _HALI_GPIO_PIN_CFG_PAGE
{
    U8  NumGpio;                            /**< Number of GPIOs in the page */
    U8  Reserved0;                          /**< Reserved */
    U16 Reserved1;                          /**< Reserved */
    U32 Reserved2;                          /**< Reserved */
    U32 Reserved3;                          /**< Reserved */
    HALI_GPIO_PIN_CONFIG GPIOPinConfig[1];  /**< Array of the GPIO Pin Configs of length NumGpio */
} HALI_GPIO_PIN_CFG_PAGE, *PTR_HALI_GPIO_PIN_CFG_PAGE;

/** Multiswitch Firmware Update Configuration Page structure */
typedef struct _HALI_MULTISWITCH_FW_UPDATE_CFG_PAGE
{
    U8 MethodOption :2;         /**< Options for the InstanceId type to be used */
    U8 Reserved0 :6;            /**< Reserved */
    U8 Reserved1[3];            /**< Reserved */
    U16 InstanceId;             /**< Software based Instance Id */
    U16 Reserved2;              /**< Reserved */
    U32 AssignedGPIOpins[2];    /**< GPIO based Instance Id, up to 64 GPIO pins */
    U32 Reserved3[2];           /**< Reserved */
} HALI_MULTISWITCH_FW_UPDATE_CFG_PAGE, *PTR_HALI_MULTISWITCH_FW_UPDATE_CFG_PAGE;

/******************************************************************************/
/*              SM_API CSR ACCESS CONFIGURATION INFORMATION                    */
/******************************************************************************/

/** This is the structure defining the SM_API PCIe Cap Id bit flags */
typedef struct _HALI_SMAPI_PCIE_CAP_ID_FLAGS
{
    union _HALI_SMAPI_PCIE_CAP_ID_FLAGS_U
    {
        /** Structure for bitwise access. */
        struct _HALI_SMAPI_PCIE_CAP_ID_FLAGS_BITS
        {
            U8 ReadAccessEnable  :1;    /**< 0 = Read access disabled, 1 = Read access enabled */
            U8 WriteAccessEnable :1;    /**< 0 = Write access disabled, 1 = Write access enabled */
            U8 CapIdType         :1;    /**< 0 = PCIe Capability ID, 1 = Extended PCIe Capability ID */
            U8 Reserved0         :5;    /**< Reserved */
        } Bits; /**< Bit access. */
        U8 Byte; /**< Byte access. */
    } u;
} HALI_SMAPI_PCIE_CAP_ID_FLAGS, *PTR_HALI_SMAPI_PCIE_CAP_ID_FLAGS;

/** This is the configuration structure for a specific capability ID */
typedef struct _HALI_SMAPI_CAP_ID_CONFIG
{
    U16                             CapId;      /**< PCIe Capability ID or PCIe extended capability ID
                                                     whose CSR access is needed from SM_API */
    U8                              PortType;   /**< Port type supported for specific capability */
    HALI_SMAPI_PCIE_CAP_ID_FLAGS    Flags;      /**< Flags indicating access and capability type */

} HALI_SMAPI_CAP_ID_CONFIG, *PTR_HALI_SMAPI_CAP_ID_CONFIG;

/** This is the SM_API PCIe Cap Id Configuration Page structure */
typedef struct _HALI_SMAPI_PCIE_CAP_ACCESS_CFG_PAGE
{
    HALI_SMAPI_CAP_ID_CONFIG SmapiCapIdConfig[1];   /**< Array of the SM_API Cap Id config of length NumPcieCapId */
} HALI_SMAPI_PCIE_CAP_ACCESS_CFG_PAGE, *PTR_HALI_SMAPI_PCIE_CAP_ACCESS_CFG_PAGE;

/** These are the supported values for "Type7EPayloadSupport" field */
typedef enum _Type7EPayloadSupportedValues
{
    TYPE_7E_DEFAULT_MODEL   = 0,        /** Default 7E Model, current default is datagram model */
    TYPE_7E_DATAGRAM_MODEL  = 0x40,     /** Datagram model */
    TYPE_7E_REQ_RESP_MODEL  = 0x50      /** Request Response model */
} Type7EPayloadSupportedValues;

/**
 * Structure describing the MCTP configuration (required for OOB common library)
 */
typedef struct _HALI_MFG_CONFIG_MCTP
{

    U8     MaxNumSupportedMctpNetworks;    /**< Maximum number of supported MCTP Networks. */
    U8     MaxNumMctpEndpoints;            /**< Maximum number of MCTP end-points supported */
    U8     NumPhyTransportBinding;         /**< Number of supported Physical transport binding layer */
    U8     Type7EPayloadSupport;           /**< 0x40/0x0 Datagram model, 0x50 Request Response model*/
    U16    AssemblyMsgTMO;                 /**< MCTP Assembly Message Timeout In seconds.*/
    U16    Reserved0;                      /**< Reserved */
    U32    Reserved1;                      /**< Reserved */
    U16    Binding1Flags;                  /**< indicates the physical binding specific flags. */
    U16    Reserved2;                      /**< Reserved */
    U8     MctpBindingType1;               /**< MCTP Physical Transport Binding Type supported */
    U8     MctpMTUSize1;                   /**< Maximum Transmission size for the Binding Type1*/
    U8     StaticEid1;                     /**< This field defines Static Endpoint ID. If set to 0, means EID will be dynamically set*/
    U8     Reserved3;                      /**< Reserved */
    U32    Reserved4;                      /**< Reserved */
    U16    Binding2Flags;                  /**< indicates the physical binding specific flags for other binding type */
    U16    Reserved5;                      /**< Reserved */
    U8     MctpBindingType2;               /**< Other MCTP Physical Transport Binding Type supported */
    U8     MctpMTUSize2;                   /**< Maximum Transmission size for the other Binding Type supported */
    U8     StaticEid2;                     /**< Static Endpoint ID for other supported binding type.If set to 0, means EID will be dynamically set*/
    U8     Reserved6;                      /**< Reserved */
} HALI_MFG_CONFIG_MCTP, *PTR_HALI_MFG_CONFIG_MCTP;


/** This is the structure defining the MCTP ISTWI control flags
 *  Currently it supports only MCTP mode. Other bitfields can be
 *  added to it based on future requirements.
*/
typedef union _HALI_MCTP_SMBUS_FLAGS
{
    /** Structure for bitwise access. */
    struct _HALI_MCTP_SMBUS_FLAGS_BITS
    {
        U16 MctpMode  :2; /**< 0 = physical address based routing, 1= eid based routing */
        U16 Reserved  :14;
    } Bits;   /**< Bit access. */
    U16 Word; /**< Word access. */
} HALI_MCTP_SMBUS_FLAGS, *PTR_HALI_MCTP_SMBUS_FLAGS;


typedef union _HALI_MCTP_SMBUS_MASTER_CONFIG
{   struct
    {
        U8 I2cPecType            :2;       /**< PEC Calculation Type for I2C MCTP Packet */
        U8 ClkStretchEnable      :1;       /**< Clock Stretch Enable/Disable Flag */
        U8 FairnessArbEnable     :1;       /**< TRUE - Fairness Arbitration Support needs to be enabled  */
        U8 Reserved              :4;       /**< Reserved for future */
    } Bits;
    U8     Byte;                           /**< Byte access */
} HALI_MCTP_SMBUS_MASTER_CONFIG, *PTR_HALI_MCTP_SMBUS_MASTER_CONFIG;


typedef union _HALI_MCTP_SMBUS_SLAVE_CONFIG
{   struct
    {
        U8 I2cPecType            :2;       /**< PEC Calculation Type for I2C MCTP Packet */
        U8 ClkStretchEnable      :1;       /**< Clock Stretch Enable/Disable Flag */
        U8 Reserved              :5;       /**< Reserved for future */
    } Bits;
    U8     Byte;                           /**< Byte access */
} HALI_MCTP_SMBUS_SLAVE_CONFIG, *PTR_HALI_MCTP_SMBUS_SLAVE_CONFIG;


/**
 * Structure describing the MCTP ISTWI channel configuration
 */
typedef struct _HALI_MFG_CONFIG_MCTP_ISTWI
{
    U8                              Channel;                            /**< Channels used for MCTP over SMBus */
    U8                              Reserved0;                          /**< Reserved for future use*/
    HALI_MCTP_SMBUS_FLAGS           MctpSMBusFlags;                     /**< Control flags for MCTP SMBus */
    HALI_MCTP_SMBUS_MASTER_CONFIG   MasterCfgParams;                    /**< Master configuration Parameter Value */
    U8                              MasterDataNackRetryCnt;             /**< DATA NACK Retry Count */
    U8                              MasterAddrNackRetryCnt;             /**< Address NACK Retry Count */
    U8                              MasterBusStuck0RecTriggerTMOInSec;  /**< BusStuck Recovery time in Sec Value 0 means, no BusStuck0 Recovery */
    U16                             MasterClkStretchTMOInUs;            /**< Clock Stretch TimeOut in Us */
    U16                             MasterAddrNackDelayInMs;            /**< ADDR NACK Retry Delay in Ms between each retry. Value 0 means, immediate retry */
    U16                             MasterDataNackDelayInMs;            /**< DATA NACK Retry Delay in Ms between each retry. Value 0 means, immediate retry */
    U16                             MasterAvgByteBusTmoInUs;            /**< Average Byte transfer timeout in Us */
    HALI_MCTP_SMBUS_SLAVE_CONFIG    SlaveCfgParams;                     /**< Slave configuration Parameter Value */
    U8                              SlaveAddress;                       /**< Slave address for the switch */
    U16                             SlaveClkStretchTMOInUs;             /**< Clock Stretch TimeOut in Us */
} HALI_MFG_CONFIG_MCTP_ISTWI, *PTR_HALI_MFG_CONFIG_MCTP_ISTWI;

/**
 * Structure of the discovery parameter settings.
 */
typedef struct _HALI_MFG_MCTP_PCIE_DISC_PARAM_SETTINGS
{
    U32                            MctpPcieDiscCtrlFlags;   /** Control flags for the PCIe discovery */
    U32                            TimeoutForCmd;           /** Timeout for command in ms */
    U8                             MaxAttempts;             /**< Maximum number of attempts on a specific request command, unless starting all over. */
    U8                             EID;                     /**< EID of the Bus Owner. */
    U16                            Reserved;                /**< Reserved */
} HALI_MFG_MCTP_PCIE_DISC_PARAM_SETTINGS, *PTR_HALI_MFG_MCTP_PCIE_DISC_PARAM_SETTINGS;



/**
 * Structure for PLDM configuration
 */
typedef struct _HALI_MFG_CONFIG_PLDM
{
    U32                                 PldmCtrlFlags;      /**< PLDM control flags */
    /* PLDM Configuration related should be added to this list */
} HALI_MFG_CONFIG_PLDM, *PTR_HALI_MFG_CONFIG_PLDM;


/**
 * Structure for list PLDM supported Temperature Sensor Thresholds
 */
typedef struct _HALI_MFG_PLDM_TEMP_THRESHOLDS
{
    U32                                 Hysteresis;
    U32                                 NominalValue;
    U32                                 NormalMax;
    U32                                 UpperWarnThres;  /* Upper Warning Threshold */
    U32                                 UpperCritThres;     /* Upper Criticial Threshold */
    U32                                 UpperFatThres;     /* Upper Fatal Threshold */
    U32                                 LowerWarnThres;  /* Lower Warning Threshold */
    U32                                 LowerCritThres;     /* Lower Criticial Threshold */
    U32                                 LowerFatThres;     /* Lower Fatal Threshold */
} HALI_MFG_PLDM_TEMP_THRESHOLDS, *PTR_HALI_MFG_PLDM_TEMP_THRESHOLDS;


/** 
 * Structure to hold read write buffer ID configurations
 * for MPI Mnagement Access configuration.
 */
typedef struct _MPI_MGMT_ACCESS_CONFIG_PORT_READ_WRITE
{
    // Flags to control the read write buffer access
    U32 DisableFlashAccessID80: 2;
    U32 DisableFlashAccessID81: 2;
    U32 DisableFlashAccessID82: 2;
    U32 DisableFlashAccessID83: 2;
    U32 DisableFlashAccessID84: 2;
    U32 DisableFlashAccessID85: 2;
    U32 DisableFlashAccessID86: 2;
    U32 DisableFlashAccessID87: 2;
    U32 DisableFlashAccessID88: 2;
    U32 DisableFlashAccessID89: 2;
    U32 DisableFlashAccessID8A: 2;
    U32 DisableFlashAccessID8B: 2;
    U32 DisableFlashAccessID8C: 2;
    U32 DisableFlashAccessID8D: 2;
    U32 DisableFlashAccessID8E: 2;
    U32 DisableFlashAccessID8F: 2;
    U8 DisableAccess32BitIDC2:     2;
    U8 DisableInbandUartC4:        2;
    U8 DisablePlatformOperationE9: 2;
    U8 Reserved0:                  2;
	U16 DisableLogicalFwBackupE2:    2;
    U16 DisableLogicalLogIDE5:       2;
    U16 DisableLogicalRWCFGPageE6:   2;
    U16 DisableLogicalTraceE7:       2;
    U16 DisableLogicalLogDecodeEA:   2;
	U16 DisableLogicalTraceDecodeF0: 2;
	U16 Reserved1:                   4;
    U8 DisableFwUpdate00:         2;
    U8 DisableLogicalFwUpgradeEB: 2;
    U8 DisableLogicalUnitDataEF:  2;
    U8 Reserved2:                 2;

    U32 Reserved3[2];   /**< Reserved for future use. */
} MPI_MGMT_ACCESS_CONFIG_PORT_READ_WRITE,
 *PTR_MPI_MGMT_ACCESS_CONFIG_PORT_READ_WRITE;

/**
 * Structure to hold MPI Management Access configuration of one host port
 */
typedef struct _MPI_MGMT_ACCESS_CONFIGURATION_PORT
{
    U8 HostPortNum;                 /**< The host port number for which the configuration need to be applied */
    U8 MpiMgmtAccessControlFlag: 2; /**< The flag to control the access */
    U8 Reserved0:                6; /**< Reserved for future use */
    U16 Reserved1;                  /**< Reserved for future use */

    /** Read write buffer ID access configuration */
    MPI_MGMT_ACCESS_CONFIG_PORT_READ_WRITE readWriteAccessConfig;
} MPI_MGMT_ACCESS_CONFIGURATION_PORT,
 *PTR_MPI_MGMT_ACCESS_CONFIGURATION_PORT;

/**
 * Structure to hold MPI Management Access Control Page header
 */
typedef struct _MPI_MGMT_ACCESS_CONFIGURATION_HEADER
{
    U8 NumHostPorts;   /**< Number of host ports for which the configuration is available */
    U8 Reserved[3];    /**< Reserved for future use */
} MPI_MGMT_ACCESS_CONFIGURATION_HEADER,
 *PTR_MPI_MGMT_ACCESS_CONFIGURATION_HEADERR;

/**
 * Structure to hold a copy of MPI Management Access Control Page
 */
typedef struct _MPI_MGMT_ACCESS_CONFIGURATION
{
    MPI_MGMT_ACCESS_CONFIGURATION_HEADER Header;

    // Pointer to the array of port configuration structures
    PTR_MPI_MGMT_ACCESS_CONFIGURATION_PORT PtrHostPortConfig;
} MPI_MGMT_ACCESS_CONFIGURATION,
 *PTR_MPI_MGMT_ACCESS_CONFIGURATION;

/**
 * Structure for Event history buffer configuration
 */
typedef struct _HALI_EVENT_HISTORY_CFG
{
    U32                            BuffSize;  /**< size of the event buffer */
    U16                            BuffFlag;  /**< buffer control bitmaps */
    U8                             BuffId;    /**< Event Buffer Id */
    U8                             Reserved0; /**< Reserved for future*/
    U32                            Reserved1; /**< Reserved for future*/
    U32                            Reserved2; /**< Reserved for future*/
    U32                            Reserved3; /**< Reserved for future*/
    U32                            Reserved4; /**< Reserved for future*/
    U32                            Reserved5; /**< Reserved for future*/
    U32                            Reserved6; /**< Reserved for future*/
} HALI_EVENT_HISTORY_CFG, *PTR_HALI_EVENT_HISTORY_CFG;

/**
 * Structure for array of Event history buffers for each event type
 */
typedef struct _HALI_EVENT_HISTORY_CFG_PAGE
{
    U8                         NumEventTypes;          /**< number of valid event buffer types */
    PTR_HALI_EVENT_HISTORY_CFG PtrEventHistoryConfig;  /**< Pointer for Event config parameters for each event type */
}HALI_EVENT_HISTORY_CFG_PAGE, *PTR_HALI_EVENT_HISTORY_CFG_PAGE;

/** @} */

#endif

