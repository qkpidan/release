/***************************************************************************
 *                                                                         *
 *  (c) 2013-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  pci.h
 *          Title:  PCI and PCIe Definitions
 *     Programmer:  Luke McKay
 *  Creation Date:  August 08, 2013
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  09/30/24  SH   DCSG01801701: Add register definition for target link width and link training
 *  08/08/24  SR   DCSG01722819: Add LTR extended capability structure definition
 *  06/10/24  SR   DCSG01695152: Add definitions for L1 PM Substates and LTR
 *  02/27/24  RS   DCSG01549405: Add SFI register definitions
 *  02/20/24  SYI  DCSG01654171: Add macro for RB related usage
 *  02/12/24  KB   DCSG01599723: Add max offset for PCIe and PCIe extended
 *                               capabilities
 *  07/25/23  SS   DCSG01491633: Add Presence Detect related offsets and masks
 *  07/12/23  SYI  DCSG01522739: Add additional Resizable Bar field mask and shift
 *  08/02/22  SAN  DCSG01200166: Add ASPM capability defs & Doxygen cleanup
 *  05/16/22  SAN  DCSG01214683: CSET DCSG01150644: Additional Expansion ROM
 *                               BAR definitions
 *  12/01/21  SAN  DCSG01043215: Add macros/defs for 10-bit tag support
 *  07/01/21  SAN  DCSG00933025: Add TLP prefix & header defs & macros
 *  04/29/21  SYI  DCSG00815502: Port SRIOV STAT/CTRL define from Atlas1
 *  06/12/20  SAN  DCSG00243130: Fix ACS defs & add new bits from PCIe 5.0
 *  04/20/20  SAN  DCSG00159317: Add some DW & RW1C definitions
 *  01/30/20  SAN  PEXSW-1595: Add new Gen5 capability IDs & ACS capability defs
 *  01/21/20  SAN  PEXSW-1587: Add bits for Secondary & PCIe cap device status
 *  01/15/20  SAN  PEXSW-1586: Add AER status register RW1C masks
 *  09/30/19  SAN  PEXSW-1392: Add expansion ROM related structures
 *  09/11/19  SAN  PEXSW-1406: Add PCI configuration TLP types
 *  08/28/19  SAN  PEXSW-108: Update PCI VPD related definitions
 *  08/24/19  SAN  PEXSW-1050: Add standard PCIe & IBPI (for VMD) LED defines
 *  07/13/19  SAN  PEXSW-1320: Add PCI read error & CRS return values
 *  04/22/19  SAN  PEXSW-1109: Add PCIe link cap reg port number shift
 *  02/28/19  SAN  PEXSW-951: Add more PCIe capability slot regs definitions
 *  01/09/19  PU   PEXSW-107: Disable PCI TLP Structures to avoid Endian Issues
 *  01/03/19  SAN  PEXSW-679: Additional PCIe link control/status 2 definitions
 *  11/28/18  SAN  PEXSW-109: Add missing PCI bridge control definitions
 *  09/18/18  SAN  PEXSW-551: Add PCIe capability IDs 23h-29h & NPEM definitions
 *  06/01/18  MS   PEXSW-294: Added MACRO for DMTF VDM Vendor ID
 *  05/01/18  SAN  SCGCQ01325607: Add defs for memory BAR size limits
 *  06/02/17  SAN  SCGCQ01356742: Add PCI SIG vendor IDs & message routing defs
 *  03/06/17  BP   SCGCQ01212526: Added PCIe Cap register slotNum shift
 *  12/06/16  BP   SCGCQ01231285: Updated TLP header structs
 *  08/23/16  SAN  SCGCQ01152325: Correct PCI Type 1 Mem & I/O Base/Limit masks
 *  07/11/16  SAN  SCGCQ00870572: Add missing PCI/PCIe defs from PCIe Manager
 *  06/17/16  SAN  SCGCQ01065897: Add power management Dxx-state definitions
 *  06/08/16  SAN  SCGCQ01065884: Fix MSI-X table size mask & add BDF/RID macro
 *  04/22/16  SAN  SCGCQ01065834: Add PCIe capability physical slot number max
 *  03/08/16  JM   SCGCQ01025147: Add PCIe link speed definition
 *  02/11/16  SAN  SCGCCQ1012239: Fix name of ASPM supported in PCIe Link Cap
 *  01/06/16  SAN  SCGCQ01003384: Add PCIe DPC & some other new definitions
 *  06/08/15  JTC  SCGCQ00866326: Added PCIe TLP header structures and
 *                 Completion Status defines
 *  04/01/15  MJK  SCGCQ00845787: Initial version based on Ventura.
 *
 *
 * Description
 * ------------
 * Generic definitions related to the PCI and PCIe specifications.
 *
 ***************************************************************************
 */

#ifndef __PCI_H_INCLUDED
#define __PCI_H_INCLUDED


/** Size of config space (PCI=256B PCIe=4K) */
#define PCI_CONFIG_SPACE_SIZE                             (256)
#define PCIE_CONFIG_SPACE_SIZE                            (4 * 1024)

/** Max PCI bus/dev/func counts */
#define PCI_MAX_BUS_COUNT                                 256
#define PCI_MAX_DEV_COUNT                                 32
#define PCI_MAX_FUNC_COUNT                                8
#define PCI_MAX_FUNC_COUNT_ARI                            256

/** Bus is 8 bits so the maximum value is 255 */
#define PCI_MAX_BUS_NUMBER                                (PCI_MAX_BUS_COUNT - 1)

/** Standard return value for PCI config, mem, or I/O read errors */
#define PCI_RD_ERR_VAL_8                                  ((U8)0xFF)
#define PCI_RD_ERR_VAL_16                                 ((U16)0xFFFF)
#define PCI_RD_ERR_VAL_32                                 ((U32)0xFFFFFFFF)

/** If CRS, PCIe spec defines a reserved read value for VenID in certain cases */
#define PCI_CFG_RD_VID_CRS_VAL                            ((U16)0x0001) /** VID reserved value for CRS */
#define PCI_CFG_RD_VID_DID_CRS_VAL                        ((U32)0xFFFF0000 | \
                                                                PCI_CFG_RD_VID_CRS_VAL)

/** Some useful PCI SIG Vendor IDs */
#define PCI_VENDOR_ID_BROADCOM              0x1000  /** Broadcom */
#define PCI_VENDOR_ID_LSI                   PCI_VENDOR_ID_BROADCOM  /** LSI Logic */
#define PCI_VENDOR_ID_PLX                   0x10B5  /** PLX Technology */
#define PCI_VENDOR_ID_HINT                  0x3388  /** HiNT corporation */
#define PCI_VENDOR_ID_INTEL                 0x8086  /** Intel corp */

/** Device IDs */
#define PCI_DEVICE_ID_PEX88000              0xC010  /** Switch PEX88000 */
#define PCI_DEVICE_ID_SEC_PEX88000          0xC012  /** Switch PEX88000 Secure boot */
#define PCI_DEVICE_ID_PEX89000_HLC          0xC030  /** Switch PEX89000 HLC */
#define PCI_DEVICE_ID_PEX89000              PCI_DEVICE_ID_PEX89000_HLC
#define PCI_DEVICE_ID_PEX89000_LLC          0xC034  /** Switch PEX89000 LLC */

/** PCI Config Space Registers - Type 0/1 Common Configuration Space */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_HEADER_GENERIC
{
    U16 VendorId;                   /* 0x00 */
    U16 DeviceId;                   /* 0x02 */
    U16 Command;                    /* 0x04 */
    U16 Status;                     /* 0x06 */
    U8  RevisionID;                 /* 0x08 */
    U8  ClassCode_Interface;        /* 0x09 */
    U8  ClassCode_SubClass;         /* 0x0A */
    U8  ClassCode_Base;             /* 0x0B */
    U8  CacheLineSize;              /* 0x0C */
    U8  LatencyTimer;               /* 0x0D */
    U8  HeaderType;                 /* 0x0E */
    U8  BIST;                       /* 0x0F */
    U8  Reserved10to34[0x24];       /* 0x10 - 0x33 */
    U8  CapPointer;                 /* 0x34 */
    U8  Reserved35to3C[0x07];       /* 0x35 - 0x3B */
    U8  InterruptLine;              /* 0x3C */
    U8  InterruptPin;               /* 0x3D */
    U8  Reserved3Eto40[0x02];       /* 0x3E - 0x3F */
} PCI_CFG_HEADER_GENERIC, *PTR_PCI_CFG_HEADER_GENERIC;
#endif /* #if  !defined(__LANGUAGE_ASM__) */


/** Address 0x0000 - Vendor ID and Device ID */
#if  !defined(__LANGUAGE_ASM__)
/* This is a union to force DWORD access and make it compatible
   with previous PCE hw file versions */
typedef struct _PCI_CFG_REG_VID_DID
{
    union
    {
        struct
        {
            U16 VendorId;
            U16 DeviceId;
        } Bits;
        U32 Word;
    } u;
} PCI_CFG_REG_VID_DID, *PTR_PCI_CFG_REG_VID_DID;

#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_VID_DID_ADDR            (0x0000)
#define PCI_CFG_VENDOR_ID_MASK          (0x0000FFFF)
#define PCI_CFG_VENDOR_ID_SHIFT         (0)
#define PCI_CFG_DEVICE_ID_MASK          (0xFFFF0000)
#define PCI_CFG_DEVICE_ID_SHIFT         (16)


/** Address 0x0004 - Command and Status */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_REG_COMMAND_STATUS
{
    U16 Command;
    U16 Status;
} PCI_CFG_REG_COMMAND_STATUS, *PTR_PCI_CFG_REG_COMMAND_STATUS;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_COMMAND_STATUS_ADDR     (0x0004)
#define PCI_CFG_COMMAND_MASK            (0x0000FFFF)
#define PCI_CFG_COMMAND_SHIFT           (0)
#define PCI_CFG_STATUS_MASK             (0xFFFF0000)
#define PCI_CFG_STATUS_SHIFT            (16)

#define PCI_CFG_CMD_IO_SPACE_EN         (0x0001)
#define PCI_CFG_CMD_MEM_SPACE_EN        (0x0002)
#define PCI_CFG_CMD_BUS_MASTER_EN       (0x0004)
#define PCI_CFG_CMD_PARITY_ERR_RE       (0x0040)
#define PCI_CFG_CMD_SERR_EN             (0x0100)
#define PCI_CFG_CMD_INT_DISABLE         (0x0400)

#define PCI_CFG_STATUS_INT_STATUS       (0x0008)
#define PCI_CFG_STATUS_CAP_LIST         (0x0010)
#define PCI_CFG_STATUS_MDATA_PAR_ERR    (0x0100)
#define PCI_CFG_STATUS_SIG_TARG_ABORT   (0x0800)
#define PCI_CFG_STATUS_REC_TARG_ABORT   (0x1000)
#define PCI_CFG_STATUS_REC_MAST_ABORT   (0x2000)
#define PCI_CFG_STATUS_SIG_SYS_ERR      (0x4000)
#define PCI_CFG_STATUS_DET_PAR_ERR      (0x8000)

/** RW1C status bits */
#define PCI_CFG_STATUS_W1C_BITS_MASK    (PCI_CFG_STATUS_MDATA_PAR_ERR \
                                          | PCI_CFG_STATUS_SIG_TARG_ABORT \
                                          | PCI_CFG_STATUS_REC_TARG_ABORT \
                                          | PCI_CFG_STATUS_REC_MAST_ABORT \
                                          | PCI_CFG_STATUS_SIG_SYS_ERR \
                                          | PCI_CFG_STATUS_DET_PAR_ERR)

#define PCI_CFGDW_STATUS_INT_STATUS     (0x00080000)
#define PCI_CFGDW_STATUS_CAP_LIST       (0x00100000)
#define PCI_CFGDW_STATUS_MDATA_PAR_ERR  (0x01000000)
#define PCI_CFGDW_STATUS_SIG_TARG_ABORT (0x08000000)
#define PCI_CFGDW_STATUS_REC_TARG_ABORT (0x10000000)
#define PCI_CFGDW_STATUS_REC_MAST_ABORT (0x20000000)
#define PCI_CFGDW_STATUS_SIG_SYS_ERR    (0x40000000)
#define PCI_CFGDW_STATUS_DET_PAR_ERR    (0x80000000)

/** DW RW1C status bits */
#define PCI_CFGDW_STATUS_W1C_BITS_MASK  ((U32)PCI_CFG_STATUS_W1C_BITS_MASK \
                                               << PCI_CFG_STATUS_SHIFT)

/** Address 0x0008 - Revision ID and Class Code */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_REG_REVID_CLASSCODE
{
    U8  RevId;
    U8  ClassCode[3];
} PCI_CFG_REG_REVID_CLASSCODE, *PTR_PCI_CFG_REG_REVID_CLASSCODE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_REVID_CLASSCODE_ADDR                (0x0008)
#define PCI_CFG_REVID_MASK                          (0x000000FF)
#define PCI_CFG_REVID_SHIFT                         (0)
#define PCI_CFG_CLASSCODE_MASK                      (0xFFFFFF00)
#define PCI_CFG_CLASSCODE_SHIFT                     (8)
#define PCI_CFG_CLASSCODE_BASE_MASK                 (0xFF000000)
#define PCI_CFG_CLASSCODE_BASE_SHIFT                (24)
#define PCI_CFG_CLASSCODE_SUBCLASS_MASK             (0x00FF0000)
#define PCI_CFG_CLASSCODE_SUBCLASS_SHIFT            (16)
#define PCI_CFG_CLASSCODE_INTERFACE_MASK            (0x0000FF00)
#define PCI_CFG_CLASSCODE_INTERFACE_SHIFT           (8)

/** Base Classes */
#define PCI_BASE_CLASS_UNDEFINED                    (0x00)
#define PCI_BASE_CLASS_MASS_STORAGE_CONTROLLER      (0x01)
#define PCI_BASE_CLASS_NETWORK_CONTROLLER           (0x02)
#define PCI_BASE_CLASS_DISPLAY_CONTROLLER           (0x03)
#define PCI_BASE_CLASS_MULTIMEDIA_CONTROLLER        (0x04)
#define PCI_BASE_CLASS_MEMORY_CONTROLLER            (0x05)
#define PCI_BASE_CLASS_BRIDGE_DEVICE                (0x06)
#define PCI_BASE_CLASS_SIMPLE_COMM_CONTRLLER        (0x07)
#define PCI_BASE_CLASS_BASE_SYSTEM_PERIPHERALS      (0x08)
#define PCI_BASE_CLASS_INPUT_DEVICES                (0x09)
#define PCI_BASE_CLASS_DOCKING_STATIONS             (0x0A)
#define PCI_BASE_CLASS_PROCESSORS                   (0x0B)
#define PCI_BASE_CLASS_SERIAL_BUS_CONTROLLERS       (0x0C)
#define PCI_BASE_CLASS_WIRELESS_CONTROLLER          (0x0D)
#define PCI_BASE_CLASS_INTELLIGENT_IO_CONTROLLERS   (0x0E)
#define PCI_BASE_CLASS_SATELLITE_COMM_CONTROLLERS   (0x0F)
#define PCI_BASE_CLASS_ENCRYPTION_DECRYPTION_CONT   (0x10)
#define PCI_BASE_CLASS_DATA_ACQ_AND_SIG_PROC_CONT   (0x11)
#define PCI_BASE_CLASS_PROCESSING_ACCELERATORS      (0x12)
#define PCI_BASE_CLASS_DEVICE_DOES_NOT_FIT_DEFINED  (0xFF)

/** Sub-Classes for Base Type: Mass Storage Controller */
#define PCI_SUBCLASS_MSC_SCSI_BUS_CONTROLLER        (0x00)
#define PCI_SUBCLASS_MSC_IDE_CONTROLLER             (0x01)
#define PCI_SUBCLASS_MSC_FLOPPY_CONTROLLER          (0x02)
#define PCI_SUBCLASS_MSC_IPI_BUS_CONTROLLER         (0x03)
#define PCI_SUBCLASS_MSC_RAID_CONTROLLER            (0x04)
#define PCI_SUBCLASS_MSC_ATA_CONTROLLER             (0x05)
#define PCI_SUBCLASS_MSC_SATA_CONTROLLER            (0x06)  /* Subclass for AHCI endpoints */
#define PCI_SUBCLASS_MSC_SAS_CONTROLLER             (0x07)
#define PCI_SUBCLASS_MSC_NON_VOLATILE_MEM_CONT      (0x08)  /* Subclass for NVME endpoints */
#define PCI_SUBCLASS_MSC_OTHER_STORAGE_CONTROLLER   (0x80)

/** Interfaces for Subclass: SCSI Bus Controller */
/** @todo @note SOP interfaces are not yet in specification! Keep an eye out for updates. 11MAY12 */
#define PCI_INTERFACECLASS_MSC_SCSI_SCSI_CONTROLLER (0x00)
#define PCI_INTERFACECLASS_MSC_SCSI_SOP_DEVICE      (0x11)  /* SOP Storage Device, using PQI */
#define PCI_INTERFACECLASS_MSC_SCSI_SOP_CONTROLLER  (0x12)  /* SOP Storage Controller, using PQI */
#define PCI_INTERFACECLASS_MSC_SCSI_SOP_DEV_CONT    (0x13)  /* SOP Storage Device & Controller, using PQI */
#define PCI_INTERFACECLASS_MSC_SCSI_SOP_NVME        (0x21)  /* SOP Storage Device, using NVM Express */

/** Interfaces for Subclass: SATA Controller */
#define PCI_INTERFACECLASS_MSC_SATA_AHCI_1_0        (0x01)  /* AHCI Major Revision 1 */

/** Interfaces for Subclass: Non-Volatile Memory Controller */
#define PCI_INTERFACECLASS_MSC_NVMC_SOLID_STATE     (0x00)
#define PCI_INTERFACECLASS_MSC_NVMC_NVMHCI_1_0      (0x01)  /* NVMHCI */
#define PCI_INTERFACECLASS_MSC_NVMC_NVM_EXPRESS     (0x02)  /* NVM Express (aka Enterprise NVMHCI) */

/** Interfaces for Subclass: Other Storage Controller */
#define PCI_INTERFACECLASS_MSC_OTHER_AHCI_OTHER     (0x00)

/** Sub-Classes for Base Type: Bridge Device */
#define PCI_SUBCLASS_BRI_DEV_PCI_TO_PCI_BRIDGE      (0x04)

/** Address 0x000C - Header Type */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_REG_HEADER_TYPE
{
    U8  CacheLineSize;
    U8  MasterLatencyTimer;
    U8  HeaderType;
    U8  Bist;
} PCI_CFG_REG_HEADER_TYPE, *PTR_PCI_CFG_REG_HEADER_TYPE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_HEADER_TYPE_ADDR      (0x000C)
#define PCI_CFG_CACHELINE_SIZE_MASK   (0x000000FF)
#define PCI_CFG_CACHELINE_SIZE_SHIFT  (0)
#define PCI_CFG_LATENCY_TIMER_MASK    (0x0000FF00)
#define PCI_CFG_LATENCY_TIMER_SHIFT   (8)
#define PCI_CFG_HEADER_TYPE_MASK      (0x007F0000)
#define PCI_CFG_HEADER_TYPE_SHIFT     (16)
#define PCI_CFG_HEADER_MULTIFUN_MASK  (0x00800000)          /* header type multifunction bit */
#define PCI_CFG_HEADER_MULTIFUN_SHIFT (23)
#define PCI_CFG_BIST_MASK             (0xFF000000)
#define PCI_CFG_BIST_SHIFT            (24)

#define PCI_CFG_HEADER_TYPE_FUNCTION  (0x00)                /* Standard Function Header */
#define PCI_CFG_HEADER_TYPE_BRIDGE    (0x01)                /* Standard Bridge Header */
#define PCI_CFG_HEADER_TYPE_CARDBUS   (0x02)                /* PCI Cardbus Header */


/** Address 0x0034 - Capabilities Pointer */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_REG_CAP_POINTER
{
    U8  CapPointer;
    U8  Reserved35;
    U8  Reserved36;
    U8  Reserved37;
} PCI_CFG_REG_CAP_POINTER, *PTR_PCI_CFG_REG_CAP_POINTER;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_CAP_PTR_ADDR          (0x0034)
#define PCI_CFG_CAP_PTR_MASK          (0x000000FC)          /* Lower two bits are reserved */
#define PCI_CFG_CAP_PTR_SHIFT         (0)


/** Address 0x003C - Interrupt Line and Pin */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_REG_INT_LINE_PIN
{
    U8  InterruptLine;
    U8  InterruptPin;
    U8  Reserved3E;
    U8  Reserved3F;
} PCI_CFG_REG_INT_LINE_PIN, *PTR_PCI_CFG_REG_INT_LINE_PIN;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_INT_LINE_PIN_ADDR     (0x003C)
#define PCI_CFG_INT_LINE_MASK         (0x000000FF)
#define PCI_CFG_INT_LINE_SHIFT        (0)
#define PCI_CFG_INT_PIN_MASK          (0x0000FF00)
#define PCI_CFG_INT_PIN_SHIFT         (8)

#define PCI_CFG_INT_PIN_NO_LEGACY     (0x00)                /* Legacy Interrupts not supported */
#define PCI_CFG_INT_PIN_A             (0x01)                /* Legacy interrupt via INTA Message */
#define PCI_CFG_INT_PIN_B             (0x02)                /* Legacy interrupt via INTB Message */
#define PCI_CFG_INT_PIN_C             (0x03)                /* Legacy interrupt via INTC Message */
#define PCI_CFG_INT_PIN_D             (0x04)                /* Legacy interrupt via INTD Message */


/** Type 0/1 shared */

/** Definition of a PCI BAR */
#define PCI_CFG_BAR_TYPE_MASK               (0x00000001)
#define PCI_CFG_BAR_TYPE_SHIFT              (0)
#define PCI_CFG_BAR_TYPE_MEM_SPACE          (0x0)
#define PCI_CFG_BAR_TYPE_IO_SPACE           (0x1)
#define PCI_CFG_BAR_MEM_ADDR_SIZE_MASK      (0x00000006)
#define PCI_CFG_BAR_MEM_ADDR_SIZE_SHIFT     (1)
#define PCI_CFG_BAR_MEM_ADDR_SIZE_32BIT     (0x0)
#define PCI_CFG_BAR_MEM_ADDR_SIZE_64BIT     (0x2)
#define PCI_CFG_BAR_MEM_PREFETECH_MASK      (0x00000008)
/** Mask for everything except prefetch property */
#define PCI_CFG_BAR_MEM_TYPE_MASK           (PCI_CFG_BAR_TYPE_MASK | PCI_CFG_BAR_MEM_ADDR_SIZE_MASK)
#define PCI_CFG_BAR_MEM_TYPE_64BIT          ((PCI_CFG_BAR_MEM_ADDR_SIZE_64BIT << PCI_CFG_BAR_MEM_ADDR_SIZE_SHIFT) | PCI_CFG_BAR_TYPE_MEM_SPACE)
#define PCI_CFG_BAR_MEM_TYPE_32BIT          ((PCI_CFG_BAR_MEM_ADDR_SIZE_32BIT << PCI_CFG_BAR_MEM_ADDR_SIZE_SHIFT) | PCI_CFG_BAR_TYPE_MEM_SPACE)
#define PCI_CFG_BAR_MEM_TYPE_IOSPACE        ((PCI_CFG_BAR_MEM_ADDR_SIZE_32BIT << PCI_CFG_BAR_MEM_ADDR_SIZE_SHIFT) | PCI_CFG_BAR_TYPE_IO_SPACE)
#define PCI_CFG_BAR_MEM_PREFETCH_SHIFT      (3)
#define PCI_CFG_BAR_MEM_NON_PREFETCHABLE    (0x0)
#define PCI_CFG_BAR_MEM_PREFETCHABLE        (0x1)
#define PCI_CFG_BAR_MEM_ENCODING_INFO_BITS  (0x0000000F)    /* [3:0]  Memory BAR encoding bits */
#define PCI_CFG_BAR_BASE_ADDRESS_LOW_MASK   (0xFFFFFFF0)    /* [31:4] Memory BAR address mask (lower 32-bit) */
#define PCI_CFG_BAR_IO_ENCODING_INFO_BITS   (0x00000003)    /* [1:0]  I/O BAR encoding bits */
#define PCI_CFG_BAR_IO_ADDRESS_MASK         (0xFFFFFFFC)    /* [31:2] I/O BAR address mask */
#define PCI_CFG_BAR_IO_IGNORED_ADDR_BITS    (0xFFFF0000)
#define PCI_CFG_BAR_SIZE_DISCOVERY_WRITE    (0xFFFFFFFF)    /* Value typically written to a BAR to probe size */

/** PCI 32/64-bit BAR mem size limits */
#define PCI_CFG_BAR_MEM_SIZE_MIN            (16)                /* 16B is lowest possible BAR size */
#define PCI_CFG_BAR_MEM_32_SIZE_MAX         ((U32)1 << 31)      /* 32-bit BAR max size is 2^31 */
#define PCI_CFG_BAR_MEM_64_SIZE_MAX         ((UL64)1 << 63)     /* 64-bit BAR max size is 2^63 */

/** Below only works up to 2GB BAR Size */
#define PCI_CFG_BAR_MEM_SIZE_CALCULATE(returnData)  (~(returnData & ~PCI_CFG_BAR_MEM_ENCODING_INFO_BITS)+1)
#define PCI_CFG_BAR_IO_SIZE_CALCULATE(returnData)   (~(returnData & ~PCI_CFG_BAR_MEM_ENCODING_INFO_BITS)+1)

#define PCI_CFG_ROM_BAR_ENABLE_MASK         (0x00000001)    /* [0] EROM enable */
#define PCI_CFG_ROM_BAR_ENABLE_SHIFT        (0)
#define PCI_CFG_ROM_BAR_VALID_STATUS_MASK   (0x0000000E)    /* PCIe 4+: [3:1] EROM validation status */
#define PCI_CFG_ROM_BAR_VALID_DETAILS_MASK  (0x000000F0)    /* PCIe 4+: [7:4] EROM validation details */
#define PCI_CFG_ROM_BAR_RESERVED            (0x00000700)    /* PCIe 4+: [10:8] EROM reserved bits */
#define PCI_CFG_ROM_BAR_BASE_ADDRESS_MASK   (0xFFFFF800)    /* [31:11] EROM address mask */
#define PCI_CFG_ROM_BAR_ENCODING_INFO_MASK  (0x000007FF)    /* [10:0]  EROM encoding bits */

#define PCI_CFG_TYPE0_HDR_MAX_BARS          (6)
#define PCI_CFG_TYPE1_HDR_MAX_BARS          (2)

/** PCI Config Space Registers - Type 0 Configuration Space */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_HEADER_FUNCTION
{
    U16 VendorId;                   /* 0x00 */
    U16 DeviceId;                   /* 0x02 */
    U16 Command;                    /* 0x04 */
    U16 Status;                     /* 0x06 */
    U8  RevisionID;                 /* 0x08 */
    U8  ClassCode_Interface;        /* 0x09 */
    U8  ClassCode_SubClass;         /* 0x0A */
    U8  ClassCode_Base;             /* 0x0B */
    U8  CacheLineSize;              /* 0x0C */
    U8  LatencyTimer;               /* 0x0D */
    U8  HeaderType;                 /* 0x0E */
    U8  BIST;                       /* 0x0F */
    U32 BAR[6];                     /* 0x10 - 0x27 */
    U32 CardBusCisPtr;              /* 0x28 */
    U16 SubsysVendorId;             /* 0x2C */
    U16 SubsysDeviceId;             /* 0x2E */
    U32 ExpansionRomBAR;            /* 0x30 */
    U8  CapPointer;                 /* 0x34 */
    U8  Reserved35to3C[0x07];       /* 0x35 - 0x3B */
    U8  InterruptLine;              /* 0x3C */
    U8  InterruptPin;               /* 0x3D */
    U8  Min_Gnt;                    /* 0x3E */
    U8  Max_Lat;                    /* 0x3F */
} PCI_CFG_HEADER_FUNCTION, *PTR_PCI_CFG_HEADER_FUNCTION;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_FUNCTION_BAR0_ADDR    (0x0010)
#define PCI_CFG_FUNCTION_BAR1_ADDR    (0x0014)
#define PCI_CFG_FUNCTION_BAR2_ADDR    (0x0018)
#define PCI_CFG_FUNCTION_BAR3_ADDR    (0x001C)
#define PCI_CFG_FUNCTION_BAR4_ADDR    (0x0020)
#define PCI_CFG_FUNCTION_BAR5_ADDR    (0x0024)
#define PCI_CFG_CIS_PTR_ADDR          (0x0028)



/** Type 0 - Address 0x002C - Subsystem Vendor ID and Subsystem Device ID */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_REG_SSVID_SSDID
{
    U16 SubsysVendorId;
    U16 SubsysDeviceId;
} PCI_CFG_REG_SSVID_SSDID, *PTR_PCI_CFG_REG_SSVID_SSDID;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_SSVID_SDID_ADDR       (0x002C)
#define PCI_CFG_SSVID_MASK            (0x0000FFFF)
#define PCI_CFG_SSVID_SHIFT           (0)
#define PCI_CFG_SSDID_MASK            (0xFFFF0000)
#define PCI_CFG_SSDID_SHIFT           (16)

/** Expansion ROM base addresses vary depending upon header type */
#define PCI_CFG_TYPE0_EXP_ROM         (0x0030)
#define PCI_CFG_TYPE1_EXP_ROM         (0x0038)

#define PCI_CFG_RESERVED_38_ADDR      (0x0038)


/** Type 0 - Address 0x003C - IntLine, IntPin, MinGnt, and MaxLat */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_REG_INT_LINE_PIN_TYPE0
{
    U8  InterruptLine;
    U8  InterruptPin;
    U8  Min_Gnt;
    U8  Max_Lat;
} PCI_CFG_REG_INT_LINE_PIN_TYPE0, *PTR_PCI_CFG_REG_INT_LINE_PIN_TYPE0;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_INT_LINE_TYPE0_ADDR   (PCI_CFG_INT_LINE_PIN_ADDR)

/** InterruptLine and InterruptPin defined in shared section */
#define PCI_CFG_MIN_GNT_TYPE_MASK     (0x00FF0000)
#define PCI_CFG_MIN_GNT_TYPE_SHIFT    (16)
#define PCI_CFG_MAX_LAT_MASK          (0xFF000000)
#define PCI_CFG_MAX_LAT_SHIFT         (24)


/** PCI Config Space Registers - Type 1 Configuration Space */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_HEADER_BRIDGE
{
    U16 VendorId;                   /* 0x00 */
    U16 DeviceId;                   /* 0x02 */
    U16 Command;                    /* 0x04 */
    U16 Status;                     /* 0x06 */
    U8  RevisionID;                 /* 0x08 */
    U8  ClassCode_Interface;        /* 0x09 */
    U8  ClassCode_SubClass;         /* 0x0A */
    U8  ClassCode_Base;             /* 0x0B */
    U8  CacheLineSize;              /* 0x0C */
    U8  PrimaryLatencyTimer;        /* 0x0D */
    U8  HeaderType;                 /* 0x0E */
    U8  BIST;                       /* 0x0F */
    U32 BAR[2];                     /* 0x10 - 0x17 */
    U8  PrimaryBusNum;              /* 0x18 */
    U8  SecondaryBusNum;            /* 0x19 */
    U8  SubordinateBusNum;          /* 0x1A */
    U8  SecondaryLatencyTimer;      /* 0x1B */
    U8  IoBase;                     /* 0x1C */
    U8  IoLimit;                    /* 0x1D */
    U16 SecondaryStatus;            /* 0x1E */
    U16 MemBase;                    /* 0x20 */
    U16 MemLimit;                   /* 0x22 */
    U16 PrefetchableMemBase;        /* 0x24 */
    U16 PrefetchableMemLimit;       /* 0x26 */
    U32 PrefetchableBaseUpper;      /* 0x28 */
    U32 PrefetchableLimitUpper;     /* 0x2C */
    U16 IoBaseUpper;                /* 0x30 */
    U16 IoLimitUpper;               /* 0x32 */
    U8  CapPointer;                 /* 0x34 */
    U8  Reserved35to3C[0x03];       /* 0x35 - 0x37 */
    U32 ExpansionRomBAR;            /* 0x38 */
    U8  InterruptLine;              /* 0x3C */
    U8  InterruptPin;               /* 0x3D */
    U16 BridgeControl;              /* 0x3E */
} PCI_CFG_HEADER_BRIDGE, *PTR_PCI_CFG_HEADER_BRIDGE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */


/** Type 1 - Address 0x0018 - Bus Nums, Secondary Latency */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_REG_BUS_NUMS
{
    U8  PrimaryBusNum;
    U8  SecondaryBusNum;
    U8  SubordinateBusNum;
    U8  SecondaryLatencyTimer;
} PCI_CFG_REG_BUS_NUMS, *PTR_PCI_CFG_REG_BUS_NUMS;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_BUS_NUMS_ADDR         (0x0018)
#define PCI_CFG_PRIMARY_BUS_NUM_MASK  (0x000000FF)
#define PCI_CFG_PRIMARY_BUS_NUM_SHIFT (0)
#define PCI_CFG_SECOND_BUS_NUM_MASK   (0x0000FF00)
#define PCI_CFG_SECOND_BUS_NUM_SHIFT  (8)
#define PCI_CFG_SUBORD_BUS_NUM_MASK   (0x00FF0000)
#define PCI_CFG_SUBORD_BUS_NUM_SHIFT  (16)
#define PCI_CFG_SEC_LAT_TIM_MASK      (0xFF000000)
#define PCI_CFG_SEC_LAT_TIM_SHIFT     (24)


/** Type 1 - Address 0x001C - IO Base/Limit, Secondary Status */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_REG_IO_BASELIMIT_SEC_STATUS
{
    U8  IoBase;
    U8  IoLimit;
    U16 SecondaryStatus;
} PCI_CFG_REG_IO_BASELIMIT_SEC_STATUS, *PTR_PCI_CFG_REG_IO_BASELIMIT_SEC_STATUS;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_IO_BASE_SEC_STAT_ADDR           (0x001C)
#define PCI_CFG_IO_BASE_MASK                    (0x000000F0)    /* Only upper 4-bits of I/O base/limit are RW,  */
#define PCI_CFG_IO_BASE_SHIFT                   (0)             /* translating to bits [15:12] & [7:4] in reg.  */
#define PCI_CFG_IO_LIMIT_MASK                   (0x0000F000)    /* Refer to PCI-to-PCI bridge spec for details. */
#define PCI_CFG_IO_LIMIT_SHIFT                  (8)
#define PCI_CFG_SECONDARY_STATUS_MASK           (0xFFFF0000)
#define PCI_CFG_SECONDARY_STATUS_SHIFT          (16)

/** Type 1 Secondary Status bits (15:0]) */
#define PCI_CFG_SEC_STAT_66MHZ_CAP_MASK         (0x0020)
#define PCI_CFG_SEC_STAT_FAST_B2B_CAP_MASK      (0x0080)
#define PCI_CFG_SEC_STAT_MSTR_PRTY_ERR_MASK     (0x0100)
#define PCI_CFG_SEC_STAT_DEVSEL_TIMING_MASK     (0x0600)
#define PCI_CFG_SEC_STAT_SIG_TRGT_ABT_MASK      (0x0800)
#define PCI_CFG_SEC_STAT_RX_TRGT_ABT_MASK       (0x1000)
#define PCI_CFG_SEC_STAT_RX_MSTRT_ABT_MASK      (0x2000)
#define PCI_CFG_SEC_STAT_RX_SYS_ERR_MASK        (0x4000)
#define PCI_CFG_SEC_STAT_DET_PRTY_ERR_MASK      (0x8000)

/** RW1C status bits */
#define PCI_CFG_SEC_STAT_W1C_BITS_MASK          (PCI_CFG_SEC_STAT_MSTR_PRTY_ERR_MASK \
                                                  | PCI_CFG_SEC_STAT_SIG_TRGT_ABT_MASK \
                                                  | PCI_CFG_SEC_STAT_RX_TRGT_ABT_MASK \
                                                  | PCI_CFG_SEC_STAT_RX_MSTRT_ABT_MASK \
                                                  | PCI_CFG_SEC_STAT_RX_SYS_ERR_MASK \
                                                  | PCI_CFG_SEC_STAT_DET_PRTY_ERR_MASK)

/** Type 1 Secondary Status bits (31:15]) in DW 1Ch */
#define PCI_CFGDW_SEC_STAT_66MHZ_CAP_MASK       (0x00200000)
#define PCI_CFGDW_SEC_STAT_FAST_B2B_CAP_MASK    (0x00800000)
#define PCI_CFGDW_SEC_STAT_MSTR_PRTY_ERR_MASK   (0x01000000)
#define PCI_CFGDW_SEC_STAT_DEVSEL_TIMING_MASK   (0x06000000)
#define PCI_CFGDW_SEC_STAT_SIG_TRGT_ABT_MASK    (0x08000000)
#define PCI_CFGDW_SEC_STAT_RX_TRGT_ABT_MASK     (0x10000000)
#define PCI_CFGDW_SEC_STAT_RX_MSTRT_ABT_MASK    (0x20000000)
#define PCI_CFGDW_SEC_STAT_RX_SYS_ERR_MASK      (0x40000000)
#define PCI_CFGDW_SEC_STAT_DET_PRTY_ERR_MASK    (0x80000000)

/** DW RW1C status bits */
#define PCI_CFGDW_SEC_STAT_W1C_BITS_MASK        ((U32)PCI_CFG_SEC_STAT_W1C_BITS_MASK \
                                                       << PCI_CFG_SECONDARY_STATUS_SHIFT)

#define PCI_CFG_BRIDGE_IO_ENCODING_MASK                                 (0x0F)
#define PCI_CFG_BRIDGE_IO_ENCODING_32BIT                                (0x1)       /* Used to determine if IO address base and limit are 32bit and upper addresses are used */
#define PCI_CFG_BRIDGE_IO_BASE_CALCULATE16BIT(ioBase)                   ((ioBase & ~PCI_CFG_BRIDGE_IO_ENCODING_MASK) << 8)
#define PCI_CFG_BRIDGE_IO_LIMIT_CALCULATE16BIT(ioLimit)                 (((ioLimit & ~PCI_CFG_BRIDGE_IO_ENCODING_MASK) << 8) & 0x0FFF)
#define PCI_CFG_BRIDGE_IO_BASE_CALCULATE32BIT(ioBase,ioBaseUpper)       (ioBaseUpper << 16) & PCI_CFG_BRIDGE_IO_BASE_CALCULATE16BIT(ioBase)
#define PCI_CFG_BRIDGE_IO_LIMIT_CALCULATE32BIT(ioLimit,ioLimitUpper)    (ioLimitUpper << 16) & PCI_CFG_BRIDGE_IO_LIMIT_CALCULATE16BIT(ioLimit)
/** Secondary Status is examined like function status, see function status bits. */


/** Type 1 - Address 0x0020 - MemBase, MemLimit */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_REG_MEMBASE_MEMLIMIT
{
    U16 MemBase;
    U16 MemLimit;
} PCI_CFG_REG_MEMBASE_MEMLIMIT, *PTR_PCI_CFG_REG_MEMBASE_MEMLIMIT;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_MEMBASE_MEMLIMIT_ADDR   (0x0020)
#define PCI_CFG_MEMBASE_MASK            (0x0000FFF0)    /* Only [31:20] of base/limit addresses are RW, */
#define PCI_CFG_MEMLIMIT_MASK           (0xFFF00000)    /* translating to bits [31:20] & [15:4] in reg. */
#define PCI_CFG_MEMLIMIT_SHIFT          (16)            /* Refer to PCI-to-PCI bridge spec for details. */

/** Type 1 - Address 0x0024 - Prefetchable MemBase, Prefetchable MemLimit */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_REG_PREF_MEMBASE_MEMLIMIT
{
    U16 PrefetchableMemBase;
    U16 PrefetchableMemLimit;
} PCI_CFG_REG_PREF_MEMBASE_MEMLIMIT, *PTR_PCI_CFG_REG_PREF_MEMBASE_MEMLIMIT;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_PREF_MEMBASE_MEMLIMIT_ADDR          (0x0024)
#define PCI_CFG_PREF_MEMBASE_MASK                   (0x0000FFF0)    /* Only [31:20] of base/limit addresses are RW, */
#define PCI_CFG_PREF_MEMLIMIT_MASK                  (0xFFF00000)    /* translating to bits [31:20] & [15:4] in reg. */
#define PCI_CFG_PREF_MEMLIMIT_SHIFT                 (16)            /* Refer to PCI-to-PCI bridge spec for details. */

#define PCI_CFG_BRIDGE_MEM_B_L_ENCODING_MASK        (0x000F)
#define PCI_CFG_BRIDGE_MEM_B_L_ENCODING_64BIT       (0x1)       /* Used to determine if Prefetchable base and limit are 64bit and upper addresses are used */


#define PCI_CFG_PREF_BASE_UPPER_ADDR                (0x0028)
#define PCI_CFG_PREF_LIMIT_UPPER_ADDR               (0x002C)


/** Type 1 - Address 0x0024 - IO Base Upper, IO Limit Upper */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_REG_IOBASE_UPPER_IOLIMIT_UPPER
{
    U16 IoBaseUpper;
    U16 IoLimitUpper;
} PCI_CFG_REG_IOBASE_UPPER_IOLIMIT_UPPER, *PTR_PCI_CFG_REG_IOBASE_UPPER_IOLIMIT_UPPER;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_IO_BASE_UPPER_ADDR                  (0x0030)
#define PCI_CFG_IO_BASE_UPPER_MASK                  (0x0000FFFF)
#define PCI_CFG_IO_LIMIT_UPPER_MASK                 (0xFFFF0000)
#define PCI_CFG_IO_LIMIT_UPPER_SHIFT                (16)


/** Type 1 - P2P Bridge Base/Limit alignment requirements per PCI register definitions */
#define PCI_CFG_TYPE1_MEM_BASE_LIM_ALIGN            (1 * 1024 * 1024)   /* P2P Pref & Non-PF Mem alignment (1MB) */
#define PCI_CFG_TYPE1_IO_BASE_LIM_ALIGN             (4 * 1024)          /* P2P I/O alignment (4KB) */

/** Type 1 - Address 0x003C - IntLine, IntPin, Bridge Control */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_REG_INT_AND_BRIDGE_CONTROL
{
    U8  InterruptLine;
    U8  InterruptPin;
    U16 BridgeControl;
} PCI_CFG_REG_INT_AND_BRIDGE_CONTROL, *PTR_PCI_CFG_REG_INT_AND_BRIDGE_CONTROL;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_INT_BRIDGE_CONTROL_ADDR       (PCI_CFG_INT_LINE_PIN_ADDR)
/** InterruptLine and InterruptPin defined in shared section */
#define PCI_CFG_BRIDGE_CONTROL_MASK           (0xFFFF0000)
#define PCI_CFG_BRIDGE_CONTROL_SHIFT          (16)

#define PCI_CFG_BRIDGE_CTRL_PRTY_ERR_RSP_EN   (0x0001)  /* Controls the logging of poisoned TLPs in the MDPE bit */
#define PCI_CFG_BRIDGE_CTRL_SERR_EN           (0x0002)  /* When Set, this bit enables reporting errors */
#define PCI_CFG_BRIDGE_CTRL_ISA_EN            (0x0004)  /* ISA enable */
#define PCI_CFG_BRIDGE_CTRL_VGA_EN            (0x0008)  /* VGA enable */
#define PCI_CFG_BRIDGE_CTRL_VGA_16B_DEC       (0x0010)  /* VGA 16-bit decode */
#define PCI_CFG_BRIDGE_CTRL_MAS_ABT_MODE      (0x0020)  /* Master-Abort mode */
#define PCI_CFG_BRIDGE_CTRL_SEC_BUS_RESET     (0x0040)  /* Setting this bit triggers hot reset, ensure Trst, and honor first access after reset */
#define PCI_CFG_BRIDGE_CTRL_FAST_B2B_EN       (0x0080)  /* Fast back-to-back enable */
#define PCI_CFG_BRIDGE_CTRL_PR_DISC_TMR       (0x0100)  /* Primary discard timer */
#define PCI_CFG_BRIDGE_CTRL_SEC_DISC_TMR      (0x0200)  /* Secondary discard timer */
#define PCI_CFG_BRIDGE_CTRL_DISC_TMR_STAT     (0x0400)  /* Discard timer status */
#define PCI_CFG_BRIDGE_CTRL_DT_SERR_EN        (0x0800)  /* Discard timer SERR# enable */

/** DWord definitions for 16-bit PCI bridge control register */
#define PCI_CFGDW_BRIDGE_CTRL_PRTY_ERR_RSP_EN ((U32)PCI_CFG_BRIDGE_CTRL_PRTY_ERR_RSP_EN << PCI_CFG_BRIDGE_CONTROL_SHIFT)
#define PCI_CFGDW_BRIDGE_CTRL_SERR_EN         ((U32)PCI_CFG_BRIDGE_CTRL_SERR_EN << PCI_CFG_BRIDGE_CONTROL_SHIFT)
#define PCI_CFGDW_BRIDGE_CTRL_ISA_EN          ((U32)PCI_CFG_BRIDGE_CTRL_ISA_EN << PCI_CFG_BRIDGE_CONTROL_SHIFT)
#define PCI_CFGDW_BRIDGE_CTRL_VGA_EN          ((U32)PCI_CFG_BRIDGE_CTRL_VGA_EN << PCI_CFG_BRIDGE_CONTROL_SHIFT)
#define PCI_CFGDW_BRIDGE_CTRL_VGA_16B_DEC     ((U32)PCI_CFG_BRIDGE_CTRL_VGA_16B_DEC << PCI_CFG_BRIDGE_CONTROL_SHIFT)
#define PCI_CFGDW_BRIDGE_CTRL_MAS_ABT_MODE    ((U32)PCI_CFG_BRIDGE_CTRL_MAS_ABT_MODE << PCI_CFG_BRIDGE_CONTROL_SHIFT)
#define PCI_CFGDW_BRIDGE_CTRL_SEC_BUS_RESET   ((U32)PCI_CFG_BRIDGE_CTRL_SEC_BUS_RESET << PCI_CFG_BRIDGE_CONTROL_SHIFT)
#define PCI_CFGDW_BRIDGE_CTRL_FAST_B2B_EN     ((U32)PCI_CFG_BRIDGE_CTRL_FAST_B2B_EN << PCI_CFG_BRIDGE_CONTROL_SHIFT)
#define PCI_CFGDW_BRIDGE_CTRL_PR_DISC_TMR     ((U32)PCI_CFG_BRIDGE_CTRL_PR_DISC_TMR << PCI_CFG_BRIDGE_CONTROL_SHIFT)
#define PCI_CFGDW_BRIDGE_CTRL_SEC_DISC_TMR    ((U32)PCI_CFG_BRIDGE_CTRL_SEC_DISC_TMR << PCI_CFG_BRIDGE_CONTROL_SHIFT)
#define PCI_CFGDW_BRIDGE_CTRL_DISC_TMR_STAT   ((U32)PCI_CFG_BRIDGE_CTRL_DISC_TMR_STAT << PCI_CFG_BRIDGE_CONTROL_SHIFT)
#define PCI_CFGDW_BRIDGE_CTRL_DT_SERR_EN      ((U32)PCI_CFG_BRIDGE_CTRL_DT_SERR_EN << PCI_CFG_BRIDGE_CONTROL_SHIFT)


/*****************************************************************************
*
*        P C I    C a p a b i l i t i e s
*
*****************************************************************************/

/** 0 signifies the end of the list */
#define PCI_CFG_CAPABILITY_END_OF_LIST      (0x00)

/** Type 0 and 1 headers are both 64 bytes */
#define PCI_CFG_CAPABILITY_MIN_OFFSET       (0x40)

/** Max 48 capabilities can exist ((256 - 64) / 4) */
#define PCI_CFG_CAPABILITY_MAX              (48)

/** Address varies - Generic Capabilities List */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_REG_CAP_LIST
{
    U8  CapId;
    U8  NextCapPtr;
    U8  ReservedA;
    U8  ReservedB;
} PCI_CFG_REG_CAP_LIST, *PTR_PCI_CFG_REG_CAP_LIST;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_CAP_LIST_CAP_ID_MASK                     (0x000000FF)
#define PCI_CFG_CAP_LIST_CAP_ID_SHIFT                    (0)
#define PCI_CFG_CAP_LIST_PTR_MASK                        (0x0000FC00)
#define PCI_CFG_CAP_LIST_PTR_SHIFT                       (8)

/** PCI Extended Capabilities */
#define PCI_CFG_CAP_ID_RESERVED                          (0x00)
#define PCI_CFG_CAP_ID_PCI_PM_IF                         (0x01)
#define PCI_CFG_CAP_ID_AGP                               (0x02)
#define PCI_CFG_CAP_ID_VPD                               (0x03)
#define PCI_CFG_CAP_ID_SLOT_ID                           (0x04)
#define PCI_CFG_CAP_ID_MSI                               (0x05)
#define PCI_CFG_CAP_ID_COMPACTPCI_HOT_SWAP               (0x06)
#define PCI_CFG_CAP_ID_PCI_X                             (0x07)
#define PCI_CFG_CAP_ID_HYPERTRANSPORT                    (0x08)
#define PCI_CFG_CAP_ID_VENDOR_SPECIFIC                   (0x09)
#define PCI_CFG_CAP_ID_DEBUG_PORT                        (0x0A)
#define PCI_CFG_CAP_ID_COMPACTPCI                        (0x0B)
#define PCI_CFG_CAP_ID_PCI_HOT_PLUG                      (0x0C)
#define PCI_CFG_CAP_ID_PCI_BRIDGE_SSVID                  (0x0D)
#define PCI_CFG_CAP_ID_AGP_8X                            (0x0E)
#define PCI_CFG_CAP_ID_SECURE_DEVICE                     (0x0F)
#define PCI_CFG_CAP_ID_PCI_EXPRESS                       (0x10)
#define PCI_CFG_CAP_ID_MSI_X                             (0x11)
#define PCI_CFG_CAP_ID_SATA_HBA                          (0x12)
#define PCI_CFG_CAP_ID_ADV_FEATURES                      (0x13)
#define PCI_CFG_CAP_ID_ENHANCED_ALLOCATION               (0x14)
#define PCI_CFG_CAP_ID_FLATTENING_PORTAL_BRIDGE          (0x15)

/** Max offset for PCI/PCIe Capabilities */
#define PCI_CFG_CAP_ID_PCI_PM_IF_MAX_OFFSET              (0x08)
#define PCI_CFG_CAP_ID_PCI_EXPRESS_MAX_OFFSET            (0x3C)
#define PCI_CFG_CAP_ID_MSI_MAX_OFFSET                    (0x14)
#define PCI_CFG_CAP_ID_PCI_BRIDGE_SSVID_MAX_OFFSET       (0x08)
#define PCI_CFG_CAP_ID_VENDOR_SPECIFIC_MAX_OFFSET        (0x10)


/** PCI Power Management Capability */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_CAP_PCI_PM_STRUCTURE
{
    U8  CapId;                          /* Offset */
    U8  NextCapPtr;                     /* Offset + 0x01 */
    U16 PM_Cap;                         /* Offset + 0x02 */
    U32 PM_StatusControl;               /* Offset + 0x04 */
} PCI_CFG_CAP_PCI_PM_STRUCTURE, *PTR_PCI_CFG_CAP_PCI_PM_STRUCTURE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_PM_CAP_REG_MASK              (0xFFFF0000)
#define PCI_CFG_PM_CAP_REG_SHIFT             (16)
#define PCI_CFG_PM_CAP_REG_VER_MASK          (0x0007)
#define PCI_CFG_PM_CAP_REG_PME_CLK_MASK      (0x0008)
#define PCI_CFG_PM_CAP_REG_DSI_MASK          (0x0020)
#define PCI_CFG_PM_CAP_REG_AUX_CUR_MASK      (0x01C0)
#define PCI_CFG_PM_CAP_REG_D1_SUP_MASK       (0x0200)
#define PCI_CFG_PM_CAP_REG_D2_SUP_MASK       (0x0400)
#define PCI_CFG_PM_CAP_REG_PME_SUP_MASK      (0xF800)

#define PCI_CFGDW_PM_CAP_REG_VER_MASK        (0x00070000)
#define PCI_CFGDW_PM_CAP_REG_VER_SHIFT       (16)
#define PCI_CFGDW_PM_CAP_REG_PME_CLK_MASK    (0x00080000)
#define PCI_CFGDW_PM_CAP_REG_DSI_MASK        (0x00200000)
#define PCI_CFGDW_PM_CAP_REG_AUX_CUR_MASK    (0x01C00000)
#define PCI_CFGDW_PM_CAP_REG_D1_SUP_MASK     (0x02000000)
#define PCI_CFGDW_PM_CAP_REG_D2_SUP_MASK     (0x04000000)
#define PCI_CFGDW_PM_CAP_REG_PME_SUP_MASK    (0xF8000000)
#define PCI_CFGDW_PM_CAP_REG_PME_SUP_SHIFT   (27)

/** PME Supported states decode */
#define PCI_CFG_PME_FROM_D0                  (0x01)
#define PCI_CFG_PME_FROM_D1                  (0x02)
#define PCI_CFG_PME_FROM_D2                  (0x04)
#define PCI_CFG_PME_FROM_D3_HOT              (0x08)
#define PCI_CFG_PME_FROM_D3_COLD             (0x10)

/** PME Version decode */
#define PCI_CFG_PME_VERSION_1_2              (0x3)

#define PCI_CFG_PM_STAT_CTRL_OFFSET          (0x04)          /* PMCSR Offset from base of capability */
#define PCI_CFG_PM_PWR_STATE_MASK            (0x00000003)
#define PCI_CFG_PM_PWR_STATE_SHIFT           (0)
#define PCI_CFG_PM_NO_SOFT_RESET_MASK        (0x00000008)
#define PCI_CFG_PM_NO_SOFT_RESET_SHIFT       (3)
#define PCI_CFG_PM_PME_EN_MASK               (0x00000100)
#define PCI_CFG_PM_PME_EN_SHIFT              (8)
#define PCI_CFG_PM_DATA_SELECT_MASK          (0x00001E00)
#define PCI_CFG_PM_DATA_SELECT_SHIFT         (9)
#define PCI_CFG_PM_DATA_SCALE_MASK           (0x00006000)
#define PCI_CFG_PM_DATA_SCALE_SHIFT          (13)
#define PCI_CFG_PM_PME_STATUS_MASK           (0x00008000)
#define PCI_CFG_PM_PME_STATUS_SHIFT          (15)
#define PCI_CFG_PM_B2_B3_SUPPORT_MASK        (0x00400000)
#define PCI_CFG_PM_B2_B3_SUPPORT_SHIFT       (22)
#define PCI_CFG_PM_BUS_PWR_CLK_CTRL_EN_MASK  (0x00800000)
#define PCI_CFG_PM_BUS_PWR_CLK_CTRL_EN_SHIFT (23)
#define PCI_CFG_PM_DATA_MASK                 (0xFF000000)
#define PCI_CFG_PM_DATA_SHIFT                (24)

/** Power Management states */
#define PCI_CFG_PM_PWR_STATE_D0              (0x00)
#define PCI_CFG_PM_PWR_STATE_D1              (0x01)
#define PCI_CFG_PM_PWR_STATE_D2              (0x02)
#define PCI_CFG_PM_PWR_STATE_D3_HOT          (0x03)


/** Message Signaled Interrupts Capability - MSI Capability */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_CAP_MSI_32BIT_STRUCTURE
{
    U8  CapId;                          /* Offset */
    U8  NextCapPtr;                     /* Offset + 0x01 */
    U16 MessageControl;                 /* Offset + 0x02 */
    U32 MessageAddress;                 /* Offset + 0x04 */
    U16 MessageData;                    /* Offset + 0x08 */
    U16 ReservedMSI;                    /* Offset + 0x0A */     /* Only Present with Per-vector Masking */
    U32 MaskBits;                       /* Offset + 0x0C */     /* Only Present with Per-vector Masking */
    U32 PendingBits;                    /* Offset + 0x10 */     /* Only Present with Per-vector Masking */
} PCI_CFG_CAP_MSI_32BIT_STRUCTURE, *PTR_PCI_CFG_CAP_MSI_32BIT_STRUCTURE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_CAP_MSI_64BIT_STRUCTURE
{
    U8  CapId;                          /* Offset */
    U8  NextCapPtr;                     /* Offset + 0x01 */
    U16 MessageControl;                 /* Offset + 0x02 */
    U32 MessageAddress;                 /* Offset + 0x04 */
    U32 MessageAddressUpper;            /* Offset + 0x08 */
    U16 MessageData;                    /* Offset + 0x0C */
    U16 ReservedMSI;                    /* Offset + 0x0E */     /* Only Present with Per-vector Masking */
    U32 MaskBits;                       /* Offset + 0x10 */     /* Only Present with Per-vector Masking */
    U32 PendingBits;                    /* Offset + 0x14 */     /* Only Present with Per-vector Masking */
} PCI_CFG_CAP_MSI_64BIT_STRUCTURE, *PTR_PCI_CFG_CAP_MSI_64BIT_STRUCTURE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_MSI_CNTL_OFFSET                             (0x0000)
#define PCI_CFG_MSI_MSG_CTRL_MASK                           (0xFFFF0000)
#define PCI_CFG_MSI_MSG_CTRL_SHIFT                          (16)

#define PCI_CFG_MSI_MSG_CTRL_MSI_CTRL_EN_MASK               (0x0001)
#define PCI_CFG_MSI_MSG_CTRL_MULTI_MSG_CAP_MASK             (0x000E)
#define PCI_CFG_MSI_MSG_CTRL_MULTI_MSG_ENABLE_MASK          (0x0070)
#define PCI_CFG_MSI_MSG_CTRL_64BIT_CAP_MASK                 (0x0080)
#define PCI_CFG_MSI_MSG_CTRL_PER_VECTOR_MASKING_CAP_MASK    (0x0100)

#define PCI_CFGDW_MSI_MSG_CTRL_MSI_CTRL_EN_MASK             (0x00010000)
#define PCI_CFGDW_MSI_MSG_CTRL_MULTI_MSG_CAP_MASK           (0x000E0000)
#define PCI_CFGDW_MSI_MSG_CTRL_MULTI_MSG_CAP_SHIFT          (17)
#define PCI_CFGDW_MSI_MSG_CTRL_MULTI_MSG_ENABLE_MASK        (0x00700000)
#define PCI_CFGDW_MSI_MSG_CTRL_MULTI_MSG_ENABLE_SHIFT       (20)
#define PCI_CFGDW_MSI_MSG_CTRL_64BIT_CAP_MASK               (0x00800000)
#define PCI_CFGDW_MSI_MSG_CTRL_PER_VECTOR_MASKING_CAP_MASK  (0x01000000)

/** 64-bit MSI */
#define PCI_CFG_MSI_LO_ADDR_OFFSET                          (0x0004)
#define PCI_CFG_MSI_HI_ADDR_OFFSET                          (0x0008)
#define PCI_CFG_MSI_DATA_OFFSET                             (0x000C)
#define PCI_CFG_MSI_MASK_OFFSET                             (0x0010)
#define PCI_CFG_MSI_PENDING_OFFSET                          (0x0014)

/** 32-bit MSI */
#define PCI_CFG_MSI_32BIT_LO_ADDR_OFFSET                    (0x0004)
#define PCI_CFG_MSI_32BIT_DATA_OFFSET                       (0x0008)
#define PCI_CFG_MSI_32BIT_MASK_OFFSET                       (0x000C)
#define PCI_CFG_MSI_32BIT_PENDING_OFFSET                    (0x0010)


/** MSI-X Capability */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_CAP_MSIX_STRUCTURE
{
    U8  CapId;                          /* Offset */
    U8  NextCapPtr;                     /* Offset + 0x01 */
    U16 MessageControl;                 /* Offset + 0x02 */
    U32 TableOffset;                    /* Offset + 0x04 */
    U32 PbaOffset;                      /* Offset + 0x08 */
} PCI_CFG_CAP_MSIX_STRUCTURE, *PTR_PCI_CFG_CAP_MSIX_STRUCTURE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_MSIX_MSG_CTRL_OFFSET            (0x0000)
#define PCI_CFG_MSIX_MSG_CTRL_MASK              (0xFFFF0000)
#define PCI_CFG_MSIX_MSG_CTRL_SHIFT             (16)

#define PCI_CFG_MSIX_MSG_CTRL_ENABLE            (0x8000)
#define PCI_CFG_MSIX_MSG_CTRL_FUNC              (0x4000)
#define PCI_CFG_MSIX_MSG_CTRL_TBL_SZ            (0x07FF)

#define PCI_CFGDW_MSIX_EN_MASK                  (0x80000000)
#define PCI_CFGDW_MSIX_EN_SHIFT                 (31)
#define PCI_CFGDW_MSIX_FUNC_MASK                (0x40000000)
#define PCI_CFGDW_MSIX_FUNC_SHIFT               (30)
#define PCI_CFGDW_MSIX_TABLE_SIZE_MASK          (0x07FF0000)
#define PCI_CFGDW_MSIX_TABLE_SIZE_SHIFT         (16)

/** The following macro calculates the number of elements in the MSIX table */
#define PCI_CFG_MSIX_NUM_TBL_ENTRIES(CTL)       (((PCI_CFGDW_MSIX_TABLE_SIZE_MASK & (CTL)) \
                                                       >> PCI_CFGDW_MSIX_TABLE_SIZE_SHIFT) + 1)

#define PCI_CFG_MSIX_TBL_LOC_OFFSET             (0x0004)
#define PCI_CFG_MSIX_TBL_LOC_BAR                (0x00000007)  /* Mask for associated BAR # */
#define PCI_CFG_MSIX_TBL_LOC_MASK               (0xFFFFFFF8)  /* Mask for byte offset from start of BAR */
#define PCI_CFG_MSIX_PBA_LOC_OFFSET             (0x0008)
#define PCI_CFG_MSIX_PBA_LOC_BAR                (0x00000007)  /* Mask for associated BAR # */
#define PCI_CFG_MSIX_PBA_LOC_MASK               (0xFFFFFFF8)  /* Mask for byte offset from start of BAR */

/** The following macro calculates the config address of the BAR utilized for MSIX */
#define PCI_CFG_MSIX_BAR_CALC(RDDATA)           (0x10 + (4 * (RDDATA & PCI_CFG_MSIX_TBL_LOC_BAR)))

#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_MEM_MSIX_TABLE_STRUCTURE
{
    U64 Address;        /* Address to which the data is posted */
    U32 Data;           /* Data to post */
    U32 VectorControl;  /* 0x0000_0000=enabled (unmasked), 0x0000_0001=disabled (masked), all others reserved */
} PCI_MEM_MSIX_TABLE_STRUCTURE, *PTR_PCI_MEM_MSIX_TABLE_STRUCTURE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_MEM_MSIX_ADDR_LOWER_OFFSET          (0x0)
#define PCI_MEM_MSIX_ADDR_UPPER_OFFSET          (0x4)
#define PCI_MEM_MSIX_DATA_OFFSET                (0x8)
#define PCI_MEM_MSIX_VECT_CTRL_OFFSET           (0xC)
#define PCI_MEM_MSIX_VECT_CTRL_ENABLE_MASK      (0x00000001)
#define PCI_MEM_MSIX_VECT_CTRL_ENABLE_SHIFT     (0)
#define PCI_MEM_MSIX_VECT_CTRL_ST_LOWER_MASK    (0x00FF0000)
#define PCI_MEM_MSIX_VECT_CTRL_ST_LOWER_SHIFT   (16)
#define PCI_MEM_MSIX_VECT_CTRL_ST_UPPER_MASK    (0xFF000000)
#define PCI_MEM_MSIX_VECT_CTRL_ST_UPPER_SHIFT   (24)



/** Vital Product Data Capability - VPD Capability */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_CAP_VPD_STRUCTURE
{
    U8  CapId;                          /* Offset */
    U8  NextCapPtr;                     /* Offset + 0x01 */
    U16 VpdAddress;                     /* Offset + 0x02 */
    U32 VpdData;                        /* Offset + 0x04 */
} PCI_CFG_CAP_VPD_STRUCTURE, *PTR_PCI_CFG_CAP_VPD_STRUCTURE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

/** PCI VPD Product Data Control */
#define PCI_CFG_VPD_ADDR_OFFSET                 (0x00)
#define PCI_CFG_VPD_ADDR_MASK                   (0x7FFC0000)  /* Must be DW aligned */
#define PCI_CFG_VPD_ADDR_SHIFT                  (16)

#define PCI_CFGDW_VPD_RW_FLAG_MASK              (0x80000000)

/** VPD helper macros for address & operation based on flag (Read=0 Write=1) */
#define PCI_CFG_VPD_GET_ADDRESS( VpdReg )       (((VpdReg) & PCI_CFG_VPD_ADDR_MASK) >> \
                                                                 PCI_CFG_VPD_ADDR_SHIFT)
#define PCI_CFG_VPD_OP_IS_READ( VpdReg )        (((VpdReg) & PCI_CFGDW_VPD_RW_FLAG_MASK) == 0)
#define PCI_CFG_VPD_OP_IS_WRITE( VpdReg )       (((VpdReg) & PCI_CFGDW_VPD_RW_FLAG_MASK) != 0)

#define PCI_CFG_VPD_DATA_OFFSET                 (0x04)


/** PCI Express Capability */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCI_CFG_CAP_PCIE_STRUCTURE
{
    U8  CapId;                          /* Offset */
    U8  NextCapPtr;                     /* Offset + 0x01 */
    U16 PciExperssCapReg;               /* Offset + 0x02 */
    U32 DeviceCap;                      /* Offset + 0x04 */
    U16 DeviceControl;                  /* Offset + 0x08 */
    U16 DeviceStatus;                   /* Offset + 0x0A */
    U32 LinkCap;                        /* Offset + 0x0C */
    U16 LinkControl;                    /* 0ffset + 0x10 */
    U16 LinkStatus;                     /* Offset + 0x12 */
    U32 SlotCap;                        /* Offset + 0x14 */
    U16 SlotControl;                    /* Offset + 0x18 */
    U16 SlotStatus;                     /* Offset + 0x1A */
    U16 RootControl;                    /* Offset + 0x1C */
    U16 RootCap;                        /* Offset + 0x1E */
    U32 RootStatus;                     /* 0ffset + 0x20 */
    U32 DeviceCap2;                     /* Offset + 0x24 */
    U16 DeviceControl2;                 /* Offset + 0x28 */
    U16 DeviceStatus2;                  /* Offset + 0x2A */
    U32 LinkCap2;                       /* Offset + 0x2C */
    U16 LinkControl2;                   /* Offset + 0x30 */
    U16 LinkStatus2;                    /* Offset + 0x32 */
    U32 SlotCap2;                       /* Offset + 0x34 */
    U16 SlotControl2;                   /* Offset + 0x38 */
    U16 SlotStatus2;                    /* Offset + 0x3A */
} PCI_CFG_CAP_PCIE_STRUCTURE, *PTR_PCI_CFG_CAP_PCIE_STRUCTURE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCI_CFG_PCIE_PCIE_CAP_REG_MASK                         (0xFFFF0000)
#define PCI_CFG_PCIE_PCIE_CAP_REG_SHIFT                        (16)

#define PCI_CFG_PCIE_CAP_REG_VERSION_MASK                      (0x000F)
#define PCI_CFG_PCIE_CAP_REG_DEVICE_PORT_MASK                  (0x00F0)
#define PCI_CFG_PCIE_CAP_REG_DEVICE_PORT_SHIFT                 (4)
#define PCI_CFG_PCIE_CAP_REG_SLOT_IMPLEMENTED_MASK             (0x0100)
#define PCI_CFG_PCIE_CAP_REG_INT_MSG_NUM                       (0x3700)

/** DW access to PCIe capability header upper 16-bits */
#define PCI_CFGDW_PCIE_CAP_REG_VERSION_MASK                    (0x000F0000)
#define PCI_CFGDW_PCIE_CAP_REG_DEVICE_PORT_MASK                (0x00F00000)
#define PCI_CFGDW_PCIE_CAP_REG_SLOT_IMPLEMENTED_MASK           (0x01000000)
#define PCI_CFGDW_PCIE_CAP_REG_INT_MSG_NUM                     (0x37000000)

#define PCIE_DEVICE_PORT_TYPE_PCIE_ENDPOINT                    (0x0)
#define PCIE_DEVICE_PORT_TYPE_LEGACY_PCIE_ENDPOINT             (0x1)
#define PCIE_DEVICE_PORT_TYPE_ROOT_PORT_OF_PCIE_ROOT           (0x4)
#define PCIE_DEVICE_PORT_TYPE_SWITCH_UPSTREAM_PORT             (0x5)
#define PCIE_DEVICE_PORT_TYPE_SWITCH_DOWNSTREAM_PORT           (0x6)
#define PCIE_DEVICE_PORT_TYPE_PCIE_TO_PCI_X_BRIDGE             (0x7)
#define PCIE_DEVICE_PORT_TYPE_PCI_X_TO_PCIE_BRIDGE             (0x8)
#define PCIE_DEVICE_PORT_TYPE_ROOT_INTEGRATED_ENDPOINT         (0x9)
#define PCIE_DEVICE_PORT_TYPE_ROOT_EVENT_COLLECTOR             (0xA)

/** PCIe capability device capability */
#define PCI_CFG_PCIE_DEV_CAP_REG_OFFSET                        (0x04)
#define PCI_CFG_PCIE_DEV_CAP_REG_MAX_PAYLOAD_SUPPORTED_MASK    (0x00000007)
#define PCI_CFG_PCIE_DEV_CAP_REG_PHANTOM_FUNC_SUPPORTED_MASK   (0x00000018)
#define PCI_CFG_PCIE_DEV_CAP_REG_EXTENDED_TAG_SUPPORTED_MASK   (0x00000020)
#define PCI_CFG_PCIE_DEV_CAP_REG_L0S_ACCEPTABLE_LAT_MASK       (0x000001C0)
#define PCI_CFG_PCIE_DEV_CAP_REG_L1_ACCEPTABLE_LAT_MASK        (0x00000E00)
#define PCI_CFG_PCIE_DEV_CAP_REG_ROLE_BASED_ERR_REPORTING_MASK (0x00008000)
#define PCI_CFG_PCIE_DEV_CAP_REG_ERR_COR_SUBCLASS_CAPABLE      (0x00010000)
#define PCI_CFG_PCIE_DEV_CAP_REG_CAPT_SLOT_PWR_LIMIT_VAL_MASK  (0x03FC0000)
#define PCI_CFG_PCIE_DEV_CAP_REG_CAPT_SLOT_PWR_LIMIT_SC_MASK   (0x0C000000)
#define PCI_CFG_PCIE_DEV_CAP_REG_FLR_CAP_MASK                  (0x10000000)

/** From PCIe Base Specifications - Section 7.8.9 */
#define PCI_CFG_PCIE_DEV_CAP_REG_MAX_LOW_CAPT_SLOT_PWR_LIMIT   (0xEF)
#define PCI_CFG_PCIE_DEV_CAP_REG_CAPT_SLOT_PWR_LIMIT_VAL_250W  (0xF0)
#define PCI_CFG_PCIE_DEV_CAP_REG_CAPT_SLOT_PWR_LIMIT_VAL_275W  (0xF1)
#define PCI_CFG_PCIE_DEV_CAP_REG_CAPT_SLOT_PWR_LIMIT_VAL_300W  (0xF2)

#define PCI_CFG_PCIE_DEV_CAP_REG_CAPT_SLOT_PWR_INVALID         (0)
#define PCI_CFG_PCIE_DEV_CAP_REG_CAPT_SLOT_PWR_250W            (250)
#define PCI_CFG_PCIE_DEV_CAP_REG_CAPT_SLOT_PWR_275W            (275)
#define PCI_CFG_PCIE_DEV_CAP_REG_CAPT_SLOT_PWR_300W            (300)

typedef enum _PCI_CFG_PCIE_DEV_CAP_REG_CAPT_SLOT_PWR_LIMIT_SC
{
    CAPT_SLOT_PWR_LIMIT_SC_WATT         = 0,
    CAPT_SLOT_PWR_LIMIT_SC_DECIWATT     = 1,
    CAPT_SLOT_PWR_LIMIT_SC_CENTIWATT    = 2,
    CAPT_SLOT_PWR_LIMIT_SC_MILLIWATT    = 3
} PCI_CFG_PCIE_DEV_CAP_REG_CAPT_SLOT_PWR_LIMIT_SC;

#define CONV_WATT_TO_MILLIWATT         (1000)
#define CONV_DECIWATT_TO_MILLIWATT     (100)
#define CONV_CENTIWATT_TO_MILLIWATT    (10)


/** PCIe capability device control/status */
#define PCI_CFG_PCIE_DEV_CTRL_STAT_REG_OFFSET                   (0x08)
#define PCI_CFG_PCIE_DEV_CTRL_REG_MASK                          (0x0000FFFF)
#define PCI_CFG_PCIE_DEV_STAT_REG_MASK                          (0xFFFF0000)
#define PCI_CFG_PCIE_DEV_STAT_REG_SHIFT                         (16)
#define PCI_CFG_PCIE_DEV_CTRL_REG_COR_ERR_EN_MASK               (0x0001)
#define PCI_CFG_PCIE_DEV_CTRL_REG_NON_FATAL_ERR_REP_EN_MASK     (0x0002)
#define PCI_CFG_PCIE_DEV_CTRL_REG_FATAL_ERR_REP_EN_MASK         (0x0004)
#define PCI_CFG_PCIE_DEV_CTRL_REG_UNSUP_REQ_REP_EN_MASK         (0x0008)
#define PCI_CFG_PCIE_DEV_CTRL_REG_ERR_REPORTING_MASK            (0x000F)
#define PCI_CFG_PCIE_DEV_CTRL_REG_EN_RELAXED_ORDERING_MASK      (0x0010)
#define PCI_CFG_PCIE_DEV_CTRL_REG_MAX_PAYLOAD_SIZE_MASK         (0x00E0)
#define PCI_CFG_PCIE_DEV_CTRL_REG_EXTENDED_TAG_EN_MASK          (0x0100)
#define PCI_CFG_PCIE_DEV_CTRL_REG_PHANTOM_FUNC_EN_MASK          (0x0200)
#define PCI_CFG_PCIE_DEV_CTRL_REG_AUX_PWR_PM_EN_MASK            (0x0400)
#define PCI_CFG_PCIE_DEV_CTRL_REG_EN_NO_SNOOP_MASK              (0x0800)
#define PCI_CFG_PCIE_DEV_CTRL_REG_MAX_RD_REQ_SIZE_MASK          (0x7000)
#define PCI_CFG_PCIE_DEV_CTRL_REG_INITIATE_FLR                  (0x8000)
#define PCI_CFG_PCIE_DEV_CTRL_REG_BRIDGE_CONFIG_RETRY_EN_MASK   (0x8000)

/** PCIe device status bit positions */
#define PCI_CFG_PCIE_DEV_STAT_REG_COR_ERR_DET_MASK              (0x0001)
#define PCI_CFG_PCIE_DEV_STAT_REG_NON_FATAL_ERR_DET_MASK        (0x0002)
#define PCI_CFG_PCIE_DEV_STAT_REG_FATAL_ERR_DET_MASK            (0x0004)
#define PCI_CFG_PCIE_DEV_STAT_REG_UNSUP_REQ_DET_MASK            (0x0008)
#define PCI_CFG_PCIE_DEV_STAT_REG_AUX_PWR_DET_MASK              (0x0010)
#define PCI_CFG_PCIE_DEV_STAT_REG_TRANS_PEND_MASK               (0x0020)

#define PCI_CFG_PCIE_DEV_STAT_CTRL_REG_W1C_BITS_MASK            (PCI_CFG_PCIE_DEV_STAT_REG_COR_ERR_DET_MASK       |\
                                                                 PCI_CFG_PCIE_DEV_STAT_REG_NON_FATAL_ERR_DET_MASK |\
                                                                 PCI_CFG_PCIE_DEV_STAT_REG_FATAL_ERR_DET_MASK     |\
                                                                 PCI_CFG_PCIE_DEV_STAT_REG_UNSUP_REQ_DET_MASK)

/** PCIe device status DW bit positions */
#define PCI_CFGDW_PCIE_DEV_STAT_REG_COR_ERR_DET_MASK            (0x00010000)
#define PCI_CFGDW_PCIE_DEV_STAT_REG_NON_FATAL_ERR_DET_MASK      (0x00020000)
#define PCI_CFGDW_PCIE_DEV_STAT_REG_FATAL_ERR_DET_MASK          (0x00040000)
#define PCI_CFGDW_PCIE_DEV_STAT_REG_UNSUP_REQ_DET_MASK          (0x00080000)
#define PCI_CFGDW_PCIE_DEV_STAT_REG_AUX_PWR_DET_MASK            (0x00100000)
#define PCI_CFGDW_PCIE_DEV_STAT_REG_TRANS_PEND_MASK             (0x00200000)

#define PCI_CFGDW_PCIE_DEV_STAT_CTRL_REG_W1C_BITS_MASK          ((U32)PCI_CFG_PCIE_DEV_STAT_CTRL_REG_W1C_BITS_MASK \
                                                                          << PCI_CFG_PCIE_DEV_STAT_REG_SHIFT)

#define PCI_CFG_PCIE_DEV_CTRL_MAX_PAYLOAD_128_BYTES             (0x00)
#define PCI_CFG_PCIE_DEV_CTRL_MAX_PAYLOAD_256_BYTES             (0x01)
#define PCI_CFG_PCIE_DEV_CTRL_MAX_PAYLOAD_512_BYTES             (0x02)
#define PCI_CFG_PCIE_DEV_CTRL_MAX_PAYLOAD_1K_BYTES              (0x03)
#define PCI_CFG_PCIE_DEV_CTRL_MAX_PAYLOAD_2K_BYTES              (0x04)
#define PCI_CFG_PCIE_DEV_CTRL_MAX_PAYLOAD_4K_BYTES              (0x05)

/** Enum used for both max payload and max read request size */
typedef enum _PCIE_MAX_PAYLOAD_SIZES_ENUM
{
    PCIE_MAX_PAYLOAD_128_BYTES = PCI_CFG_PCIE_DEV_CTRL_MAX_PAYLOAD_128_BYTES,
    PCIE_MAX_PAYLOAD_256_BYTES = PCI_CFG_PCIE_DEV_CTRL_MAX_PAYLOAD_256_BYTES,
    PCIE_MAX_PAYLOAD_512_BYTES = PCI_CFG_PCIE_DEV_CTRL_MAX_PAYLOAD_512_BYTES,
    PCIE_MAX_PAYLOAD_1K_BYTES  = PCI_CFG_PCIE_DEV_CTRL_MAX_PAYLOAD_1K_BYTES,
    PCIE_MAX_PAYLOAD_2K_BYTES  = PCI_CFG_PCIE_DEV_CTRL_MAX_PAYLOAD_2K_BYTES,
    PCIE_MAX_PAYLOAD_4K_BYTES  = PCI_CFG_PCIE_DEV_CTRL_MAX_PAYLOAD_4K_BYTES
} PCIE_MAX_PAYLOAD_SIZES_ENUM;

/** Convert encoding of MPS/MRR to bytes (128 * (2 ^ encoded_val)) */
#define PCIE_MPS_MRR_TO_BYTES(val)                              ( 128 * (1 << (val)) )

/** PCIe capability link capability */
#define PCI_CFG_PCIE_LNK_CAP_REG_OFFSET                         (0x0C)
#define PCI_CFG_PCIE_LNK_CAP_REG_MAX_LNK_SPEED_MASK             (0x0000000F)
#define PCI_CFG_PCIE_LNK_CAP_REG_MAX_LNK_SPEED_SHIFT            (0)
#define PCI_CFG_PCIE_LNK_CAP_REG_MAX_LNK_WIDTH_MASK             (0x000003F0)
#define PCI_CFG_PCIE_LNK_CAP_REG_MAX_LNK_WIDTH_SHIFT            (4)
#define PCI_CFG_PCIE_LNK_CAP_REG_ASPM_SUP_MASK                  (0x00000C00)
#define PCI_CFG_PCIE_LNK_CAP_REG_ASPM_SUP_SHIFT                 (10)
#define PCI_CFG_PCIE_LNK_CAP_REG_L0S_EXIT_LAT_MASK              (0x00007000)
#define PCI_CFG_PCIE_LNK_CAP_REG_L1_EXIT_LAT_MASK               (0x00038000)
#define PCI_CFG_PCIE_LNK_CAP_REG_CLK_PM_MASK                    (0x00040000)
#define PCI_CFG_PCIE_LNK_CAP_REG_SURPRISE_DOWN_ERR_REP_CAP_MASK (0x00080000)
#define PCI_CFG_PCIE_LNK_CAP_REG_DATA_LNK_ACTIVE_REP_CAP_MASK   (0x00100000)
#define PCI_CFG_PCIE_LNK_CAP_REG_LNK_BANDWIDTH_NOTIF_CAP_MASK   (0x00200000)
#define PCI_CFG_PCIE_LNK_CAP_REG_ASPM_OPT_COMPLIANCE_MASK       (0x00400000)
#define PCI_CFG_PCIE_LNK_CAP_REG_PORT_NUMBER_MASK               (0xFF000000)
#define PCI_CFG_PCIE_LNK_CAP_REG_PORT_NUMBER_SHIFT              (24)

#define PCI_CFG_PCIE_LNK_CAP_GET_MAX_LNK_SPEED_VECTOR(LNKCAPREG) \
                        ((U32)1 << ((LNKCAPREG & PCI_CFG_PCIE_LNK_CAP_REG_MAX_LNK_SPEED_MASK) - 1))

/** PCIe link capability ASPM support types */
#define PCI_CFG_PCIE_LINK_CAP_ASPM_SUPP_NONE                    (0x0)
#define PCI_CFG_PCIE_LINK_CAP_ASPM_SUPP_L0S                     (0x1)
#define PCI_CFG_PCIE_LINK_CAP_ASPM_SUPP_L1                      (0x2)
#define PCI_CFG_PCIE_LINK_CAP_ASPM_SUPP_L0S_L1                  (0x3)

/** PCIe capability link control/status */
#define PCI_CFG_PCIE_LNK_CTRL_STAT_REG_OFFSET                   (0x10)
#define PCI_CFG_PCIE_LNK_CTRL_REG_ASPM_CTRL_MASK                (0x00000003)
#define PCI_CFG_PCIE_LNK_CTRL_REG_RCB_MASK                      (0x00000008)
#define PCI_CFG_PCIE_LNK_CTRL_REG_LNK_DISABLE_MASK              (0x00000010)
#define PCI_CFG_PCIE_LNK_CTRL_REG_RETRAIN_LNK_MASK              (0x00000020)
#define PCI_CFG_PCIE_LNK_CTRL_REG_COM_CLK_CONFIG_MASK           (0x00000040)
#define PCI_CFG_PCIE_LNK_CTRL_REG_EXTEND_SYNC_MASK              (0x00000080)
#define PCI_CFG_PCIE_LNK_CTRL_REG_EN_CLK_PWR_MGNT_MASK          (0x00000100)
#define PCI_CFG_PCIE_LNK_CTRL_REG_HW_AUTO_WIDTH_DIS_MASK        (0x00000200)
#define PCI_CFG_PCIE_LNK_CTRL_REG_LNK_BAND_MGMT_INT_EN_MASK     (0x00000400)
#define PCI_CFG_PCIE_LNK_CTRL_REG_LNK_AUTO_BAND_INT_EN_MASK     (0x00000800)
#define PCI_CFG_PCIE_LNK_CTRL_REG_LNK_TRAINING_STAT             (0x08000000)

/** PCIe link control ASPM control values */
#define PCI_CFG_PCIE_ASPM_CTRL_MODE_DISABLED                    (0x0)
#define PCI_CFG_PCIE_ASPM_CTRL_MODE_L0S_ENABLED                 (0x1)
#define PCI_CFG_PCIE_ASPM_CTRL_MODE_L1_ENABLED                  (0x2)
#define PCI_CFG_PCIE_ASPM_CTRL_MODE_L0S_L1_ENABLED              (0x3)

#define PCI_CFG_PCIE_LNK_STAT_REG_MASK                          (0xFFFF0000)
#define PCI_CFG_PCIE_LNK_STAT_REG_SHIFT                         (16)
#define PCI_CFG_PCIE_LNK_STAT_REG_CUR_LNK_SPEED_MASK            (0x000F)
#define PCI_CFG_PCIE_LNK_STAT_REG_NEG_LNK_WIDTH_MASK            (0x03F0)
#define PCI_CFG_PCIE_LNK_STAT_REG_LNK_TRAINING_MASK             (0x0800)
#define PCI_CFG_PCIE_LNK_STAT_REG_SLOT_CLK_CONFIG_MASK          (0x1000)
#define PCI_CFG_PCIE_LNK_STAT_REG_DATA_LL_LNK_ACTIVE_MASK       (0x2000)
#define PCI_CFG_PCIE_LNK_STAT_REG_LNK_BAND_MGMT_STAT_MASK       (0x4000)
#define PCI_CFG_PCIE_LNK_STAT_REG_LNK_AUTO_BAND_STAT_MASK       (0x8000)
#define PCI_CFGDW_PCIE_LNK_STAT_REG_CUR_LNK_SPEED_MASK          (0x000F0000)
#define PCI_CFGDW_PCIE_LNK_STAT_REG_CUR_LNK_SPEED_SHIFT         (16)
#define PCI_CFGDW_PCIE_LNK_STAT_REG_NEG_LNK_WIDTH_MASK          (0x03F00000)
#define PCI_CFGDW_PCIE_LNK_STAT_REG_NEG_LNK_WIDTH_SHIFT         (20)
#define PCI_CFGDW_PCIE_LNK_STAT_REG_LNK_TRAINING_MASK           (0x08000000)
#define PCI_CFGDW_PCIE_LNK_STAT_REG_LNK_TRAINING_SHIFT          (27)
#define PCI_CFGDW_PCIE_LNK_STAT_REG_SLOT_CLK_CONFIG_MASK        (0x10000000)
#define PCI_CFGDW_PCIE_LNK_STAT_REG_SLOT_CLK_CONFIG_SHIFT       (28)
#define PCI_CFGDW_PCIE_LNK_STAT_REG_DATA_LL_LNK_ACTIVE_MASK     (0x20000000)
#define PCI_CFGDW_PCIE_LNK_STAT_REG_DATA_LL_LNK_ACTIVE_SHIFT    (29)
#define PCI_CFGDW_PCIE_LNK_STAT_REG_LNK_BAND_MGMT_STAT_MASK     (0x40000000)
#define PCI_CFGDW_PCIE_LNK_STAT_REG_LNK_BAND_MGMT_STAT_SHIFT    (30)
#define PCI_CFGDW_PCIE_LNK_STAT_REG_LNK_AUTO_BAND_STAT_MASK     (0x80000000)
#define PCI_CFGDW_PCIE_LNK_STAT_REG_LNK_AUTO_BAND_STAT_SHIFT    (31)

#define PCI_CFG_PCIE_LNK_STAT_GET_CURRENT_LNK_SPEED_VECTOR(LNKSTATREG)  \
                    ((U32)1 << (LNKSTATREG & PCI_CFG_PCIE_LNK_STAT_REG_CUR_LNK_SPEED_MASK))
#define PCI_CFGDW_PCIE_LNK_STAT_GET_CURRENT_LNK_SPEED_VECTOR(LNKCTRLSTATREG) \
                    ((U32)1 << ((LNKCTRLSTATREG & PCI_CFGDW_PCIE_LNK_STAT_REG_CUR_LNK_SPEED_MASK) \
                                                >> PCI_CFGDW_PCIE_LNK_STAT_REG_CUR_LNK_SPEED_SHIFT))

/** PCI Express Link Speeds from Link Status Register */
typedef enum _PCI_CFG_PCIE_LNK_STAT_REG_LINK_SPEED
{
    PCIE_LINK_SPEED_2_5_GBPS     = 1,
    PCIE_LINK_SPEED_5_0_GBPS     = 2,
    PCIE_LINK_SPEED_8_0_GBPS     = 3,
    PCIE_LINK_SPEED_16_0_GBPS    = 4,
    PCIE_LINK_SPEED_32_0_GBPS    = 5,
    PCIE_LINK_SPEED_GEN_1        = PCIE_LINK_SPEED_2_5_GBPS,
    PCIE_LINK_SPEED_GEN_2        = PCIE_LINK_SPEED_5_0_GBPS,
    PCIE_LINK_SPEED_GEN_3        = PCIE_LINK_SPEED_8_0_GBPS,
    PCIE_LINK_SPEED_GEN_4        = PCIE_LINK_SPEED_16_0_GBPS,
    PCIE_LINK_SPEED_GEN_5        = PCIE_LINK_SPEED_32_0_GBPS,
    /* Deprecated values below for existing code */
    PCIE_GEN_1_0                 = PCIE_LINK_SPEED_2_5_GBPS,
    PCIE_GEN_2_0                 = PCIE_LINK_SPEED_5_0_GBPS,
    PCIE_GEN_3_0                 = PCIE_LINK_SPEED_8_0_GBPS,
    PCIE_GEN_4_0                 = PCIE_LINK_SPEED_16_0_GBPS
} PCI_CFG_PCIE_LNK_STAT_REG_LINK_SPEED;


/** PCIe capability slot capability */
#define PCI_CFG_PCIE_SLOT_CAP_REG_OFFSET                        (0x14)
#define PCI_CFG_PCIE_SLOT_CAP_REG_ATTN_BTN_PRES_MASK            (0x00000001)
#define PCI_CFG_PCIE_SLOT_CAP_REG_PWR_CTRL_PRES_MASK            (0x00000002)
#define PCI_CFG_PCIE_SLOT_CAP_REG_MRL_SENS_PRES_MASK            (0x00000004)
#define PCI_CFG_PCIE_SLOT_CAP_REG_ATTN_IND_PRES_MASK            (0x00000008)
#define PCI_CFG_PCIE_SLOT_CAP_REG_PWR_IND_PRES_MASK             (0x00000010)
#define PCI_CFG_PCIE_SLOT_CAP_REG_HOT_PLUG_SURP_MASK            (0x00000020)
#define PCI_CFG_PCIE_SLOT_CAP_REG_HOT_PLUG_CAP_MASK             (0x00000040)
#define PCI_CFG_PCIE_SLOT_CAP_REG_SLOT_PWR_LIM_VAL_MASK         (0x00007F80)
#define PCI_CFG_PCIE_SLOT_CAP_REG_SLOT_PWR_LIM_VAL_SHIFT        (7)
#define PCI_CFG_PCIE_SLOT_CAP_REG_SLOT_PWR_LIM_SCA_MASK         (0x00018000)
#define PCI_CFG_PCIE_SLOT_CAP_REG_SLOT_PWR_LIM_SCA_SHIFT        (15)
#define PCI_CFG_PCIE_SLOT_CAP_REG_EM_INTERLOCK_PRES_MASK        (0x00020000)
#define PCI_CFG_PCIE_SLOT_CAP_REG_NO_CMD_COMPLETED_SUP_MASK     (0x00040000)
#define PCI_CFG_PCIE_SLOT_CAP_REG_PHYS_SLOT_NUM_MASK            (0xFFF80000)
#define PCI_CFG_PCIE_SLOT_CAP_REG_PHYS_SLOT_NUM_SHIFT           (19)

/** PCIe physical slot number max value is 13-bits (1FFFh) */
#define PCI_CFG_PCIE_SLOT_CAP_PHYS_SLOT_NUM_MAX_VAL             (0x1FFF)

/** 00b = 1.0x 01b = 0.1x 10b = 0.01x 11b = 0.001x */
#define PCI_CFG_PCIE_SLOT_CAP_REG_PWR_LIMIT_SCALE_UNITY         (0x0)
#define PCI_CFG_PCIE_SLOT_CAP_REG_PWR_LIMIT_SCALE_TENTH         (0x1)
#define PCI_CFG_PCIE_SLOT_CAP_REG_PWR_LIMIT_SCALE_HUNDREDTH     (0x2)
#define PCI_CFG_PCIE_SLOT_CAP_REG_PWR_LIMIT_SCALE_THOUSANDTH    (0x3)

/** PCIe capability slot control/status */
#define PCI_CFG_PCIE_SLOT_CTRL_STAT_REG_OFFSET                  (0x18)
#define PCI_CFG_PCIE_SLOT_CTRL_REG_MASK                         (0x0000FFFF)
#define PCI_CFG_PCIE_SLOT_CTRL_REG_ATTN_BTN_PRES_EN_MASK        (0x00000001)
#define PCI_CFG_PCIE_SLOT_CTRL_REG_PWR_CTRL_DET_EN_MASK         (0x00000002)
#define PCI_CFG_PCIE_SLOT_CTRL_REG_MRL_SENS_CHA_EN_MASK         (0x00000004)
#define PCI_CFG_PCIE_SLOT_CTRL_REG_PRES_DET_CHA_EN_MASK         (0x00000008)
#define PCI_CFG_PCIE_SLOT_CTRL_REG_CMD_COMP_INT_EN_MASK         (0x00000010)
#define PCI_CFG_PCIE_SLOT_CTRL_REG_HOT_PLUG_INT_EN_MASK         (0x00000020)
#define PCI_CFG_PCIE_SLOT_CTRL_REG_ATTN_IND_CTRL_MASK           (0x000000C0)
#define PCI_CFG_PCIE_SLOT_CTRL_REG_ATTN_IND_CTRL_SHIFT          (6)
#define PCI_CFG_PCIE_SLOT_CTRL_REG_PWR_IND_CTRL_MASK            (0x00000300)
#define PCI_CFG_PCIE_SLOT_CTRL_REG_PWR_IND_CTRL_SHIFT           (8)
#define PCI_CFG_PCIE_SLOT_CTRL_REG_PWR_CTRL_CTRL_MASK           (0x00000400)
#define PCI_CFG_PCIE_SLOT_CTRL_REG_PWR_CTRL_CTRL_SHIFT          (10)
#define PCI_CFG_PCIE_SLOT_CTRL_REG_EM_INTERLOCK_CTRL_MASK       (0x00000800)
#define PCI_CFG_PCIE_SLOT_CTRL_REG_DATA_LL_CHNG_EN_MASK         (0X00001000)
#define PCI_CFG_PCIE_SLOT_CTRL_REG_INBAND_PD_DISABLE_MASK       (0X00004000)

#define PCI_CFG_PCIE_SLOT_STAT_REG_OFFSET                       (0x1A)
#define PCI_CFG_PCIE_SLOT_STAT_REG_MASK                         (0xFFFF0000)
#define PCI_CFG_PCIE_SLOT_STAT_REG_SHIFT                        (16)
#define PCI_CFG_PCIE_SLOT_STAT_REG_ATTN_BTN_PRESSED_MASK        (0x0001)
#define PCI_CFG_PCIE_SLOT_STAT_REG_PWR_FAULT_DETECTED_MASK      (0x0002)
#define PCI_CFG_PCIE_SLOT_STAT_REG_MRL_SENS_CHANGED_MASK        (0x0004)
#define PCI_CFG_PCIE_SLOT_STAT_REG_PRES_DET_CHANGED_MASK        (0x0008)
#define PCI_CFG_PCIE_SLOT_STAT_REG_CMD_COMPLETED_MASK           (0x0010)
#define PCI_CFG_PCIE_SLOT_STAT_REG_MRL_SENS_STATE_MASK          (0x0020)
#define PCI_CFG_PCIE_SLOT_STAT_REG_PRES_DET_STATE_MASK          (0x0040)
#define PCI_CFG_PCIE_SLOT_STAT_REG_EM_INTERLOCK_STAT_MASK       (0x0080)
#define PCI_CFG_PCIE_SLOT_STAT_REG_DATA_LL_STATE_CHANGE_MASK    (0x0100)

#define PCI_CFGDW_PCIE_SLOT_STAT_REG_ATTN_BTN_PRESSED_MASK      (0x00010000)
#define PCI_CFGDW_PCIE_SLOT_STAT_REG_PWR_FAULT_DETECTED_MASK    (0x00020000)
#define PCI_CFGDW_PCIE_SLOT_STAT_REG_MRL_SENS_CHANGED_MASK      (0x00040000)
#define PCI_CFGDW_PCIE_SLOT_STAT_REG_PRES_DET_CHANGED_MASK      (0x00080000)
#define PCI_CFGDW_PCIE_SLOT_STAT_REG_CMD_COMPLETED_MASK         (0x00100000)
#define PCI_CFGDW_PCIE_SLOT_STAT_REG_MRL_SENS_STATE_MASK        (0x00200000)
#define PCI_CFGDW_PCIE_SLOT_STAT_REG_PRES_DET_STATE_MASK        (0x00400000)
#define PCI_CFGDW_PCIE_SLOT_STAT_REG_EM_INTERLOCK_STAT_MASK     (0x00800000)
#define PCI_CFGDW_PCIE_SLOT_STAT_REG_DATA_LL_STATE_CHANGE_MASK  (0x01000000)

/** PCIe slot control power control states */
#define PCI_CFG_PCIE_SLOT_CTRL_PWR_CTRL_OFF                     1
#define PCI_CFG_PCIE_SLOT_CTRL_PWR_CTRL_ON                      0

/** PCIe slot control standard LED states for attention and power indicators */
#define PCI_CFG_PCIE_SLOT_CTRL_LED_IND_RSVD                     0
#define PCI_CFG_PCIE_SLOT_CTRL_LED_IND_ON                       1
#define PCI_CFG_PCIE_SLOT_CTRL_LED_IND_BLINK                    2
#define PCI_CFG_PCIE_SLOT_CTRL_LED_IND_OFF                      3

/*
 * Helper macros/defs to set/get attn/power indicator LED states
 */

/** PCIe slot control LED indicator fields mask */
#define PCI_CFG_PCIE_SLOT_CTRL_LED_IND_MASK   \
             (PCI_CFG_PCIE_SLOT_CTRL_REG_ATTN_IND_CTRL_MASK | \
              PCI_CFG_PCIE_SLOT_CTRL_REG_PWR_IND_CTRL_MASK)

/** Get LED indicator fields from PCIe slot control register value */
#define PCI_CFG_PCIE_SLOT_CTRL_LED_IND_GET( ScReg )   \
             ((ScReg) & PCI_CFG_PCIE_SLOT_CTRL_LED_IND_MASK)

/** Get/Set Attention indicator LED state in PCIe slot control register value */
#define PCI_CFG_PCIE_SLOT_CTRL_ATTN_LED_GET( ScReg )   \
             ((ScReg) & PCI_CFG_PCIE_SLOT_CTRL_REG_ATTN_IND_CTRL_MASK)

#define PCI_CFG_PCIE_SLOT_CTRL_ATTN_LED_SET( ScReg, PcieLedState )   \
             ( ((ScReg) & ~PCI_CFG_PCIE_SLOT_CTRL_REG_ATTN_IND_CTRL_MASK) | \
               ((PcieLedState) << PCI_CFG_PCIE_SLOT_CTRL_REG_ATTN_IND_CTRL_SHIFT) )

/** Get/Set Power indicator LED state in PCIe slot control register value */
#define PCI_CFG_PCIE_SLOT_CTRL_PWR_LED_GET( ScReg )   \
             ((ScReg) & PCI_CFG_PCIE_SLOT_CTRL_REG_PWR_IND_CTRL_MASK)

#define PCI_CFG_PCIE_SLOT_CTRL_PWR_LED_SET( ScReg, PcieLedState )   \
             ( ((ScReg) & ~PCI_CFG_PCIE_SLOT_CTRL_REG_PWR_IND_CTRL_MASK) | \
               ((PcieLedState) << PCI_CFG_PCIE_SLOT_CTRL_REG_PWR_IND_CTRL_SHIFT) )


/******************************************************************************
 * For Intel VPP, a VMD LED control re-purposes the PCIe attention and power
 * indicators for IBPI LED states.
 *
 *   IBPI       Attention    Power         LED
 *   State      Indicater   Indcator       State
 *  ------------------------------------------------
 *   OK            OFF        OFF           OFF
 *   Locate        OFF        ON         4HZ BLINK
 *   Fault         ON         OFF           ON
 *   Rebuild       ON         ON         1HZ BLINK
 *
 *****************************************************************************/

/*
 * Helper macros/defs to convert attn/power indicators -> VMD LED state
 */

/** Set VMD LED state in PCIe slot control register value */
#define PCI_CFG_PCIE_SLOT_CTRL_VMD_LED_SET( ScReg, VmdLedState )   \
             ( ((ScReg) & ~PCI_CFG_PCIE_SLOT_CTRL_LED_IND_MASK) | (VmdLedState) )

/** Build VMD LED status encoding for PCIe slot control */
#define PCI_CFG_PCIE_SLOT_CTRL_VMD_LED_ENCODE( Attn, Pwr )  \
            ( ((Attn) << PCI_CFG_PCIE_SLOT_CTRL_REG_ATTN_IND_CTRL_SHIFT) | \
              ((Pwr) << PCI_CFG_PCIE_SLOT_CTRL_REG_PWR_IND_CTRL_SHIFT) )

/** VMD LED states */
#define PCI_CFG_PCIE_SLOT_CTRL_VMD_LED_IND_OFF  \
    PCI_CFG_PCIE_SLOT_CTRL_VMD_LED_ENCODE( PCI_CFG_PCIE_SLOT_CTRL_LED_IND_OFF, \
                                           PCI_CFG_PCIE_SLOT_CTRL_LED_IND_OFF )

#define PCI_CFG_PCIE_SLOT_CTRL_VMD_LED_IND_ON  \
    PCI_CFG_PCIE_SLOT_CTRL_VMD_LED_ENCODE( PCI_CFG_PCIE_SLOT_CTRL_LED_IND_ON, \
                                           PCI_CFG_PCIE_SLOT_CTRL_LED_IND_OFF )

#define PCI_CFG_PCIE_SLOT_CTRL_VMD_LED_IND_BLINK_4HZ  \
    PCI_CFG_PCIE_SLOT_CTRL_VMD_LED_ENCODE( PCI_CFG_PCIE_SLOT_CTRL_LED_IND_OFF, \
                                           PCI_CFG_PCIE_SLOT_CTRL_LED_IND_ON )

#define PCI_CFG_PCIE_SLOT_CTRL_VMD_LED_IND_BLINK_1HZ  \
    PCI_CFG_PCIE_SLOT_CTRL_VMD_LED_ENCODE( PCI_CFG_PCIE_SLOT_CTRL_LED_IND_ON, \
                                           PCI_CFG_PCIE_SLOT_CTRL_LED_IND_ON )


/** PCIe capability root control */
#define PCI_CFG_PCIE_ROOT_CTRL_REG_OFFSET                       (0x1C)


/** PCIe capability root status */
#define PCI_CFG_PCIE_ROOT_STAT_REG_OFFSET                       (0x20)


/** PCIe capability device capability 2 */
#define PCI_CFG_PCIE_DEV_CAP2_REG_OFFSET                        (0x24)
#define PCI_CFG_PCIE_DEV_CAP2_REG_COMP_TO_RANG_SUP_MASK         (0x0000000F)
#define PCI_CFG_PCIE_DEV_CAP2_REG_COMP_TO_DIS_SUP_MASK          (0x00000010)
#define PCI_CFG_PCIE_DEV_CAP2_REG_ARI_FWD_SUP_MASK              (0x00000020)
#define PCI_CFG_PCIE_DEV_CAP2_REG_ATOMICOP_RT_SUP_MASK          (0x00000040)
#define PCI_CFG_PCIE_DEV_CAP2_REG_32B_AUTOMICOP_COMP_SUP_MASK   (0x00000080)
#define PCI_CFG_PCIE_DEV_CAP2_REG_64B_AUTOMICOP_COMP_SUP_MASK   (0x00000100)
#define PCI_CFG_PCIE_DEV_CAP2_REG_128B_CAS_COMP_SUP_MASK        (0x00000200)
#define PCI_CFG_PCIE_DEV_CAP2_REG_NO_RO_EN_PR_PR_PASS_MASK      (0x00000400)
#define PCI_CFG_PCIE_DEV_CAP2_REG_LTR_MECH_SUP_MASK             (0x00000800)
#define PCI_CFG_PCIE_DEV_CAP2_REG_TPH_COMP_SUP_MASK             (0x00003000)
#define PCI_CFG_PCIE_DEV_CAP2_REG_LN_SYS_CLS_MASK               (0x0000C000)
#define PCI_CFG_PCIE_DEV_CAP2_REG_10B_TAG_CPL_SUPP_MASK         (0x00010000)
#define PCI_CFG_PCIE_DEV_CAP2_REG_10B_TAG_REQ_SUPP_MASK         (0x00020000)
#define PCI_CFG_PCIE_DEV_CAP2_REG_OBFF_SUP_MASK                 (0x000C0000)
#define PCI_CFG_PCIE_DEV_CAP2_REG_EXT_FMT_FLD_SUP_MASK          (0x00100000)
#define PCI_CFG_PCIE_DEV_CAP2_REG_END_END_TLP_PRE_SUP_MASK      (0x00200000)
#define PCI_CFG_PCIE_DEV_CAP2_REG_MAX_END_END_TLP_PRE_MASK      (0x00C00000)
#define PCI_CFG_PCIE_DEV_CAP2_REG_EMGCY_PWR_RED_SUPP_MASK       (0x03000000)
#define PCI_CFG_PCIE_DEV_CAP2_REG_EMGCY_PWR_RED_INIT_REQ_MASK   (0x04000000)
#define PCI_CFG_PCIE_DEV_CAP2_REG_RSVD_27_TO_30_MASK            (0x78000000)
#define PCI_CFG_PCIE_DEV_CAP2_REG_FRS_SUPP_MASK                 (0x80000000)

/** PCIe Capability - Device Capability 2 Completion Timeout (CTO) ranges supported */
#define PCI_CFG_PCIE_DEV_CAP2_REG_CTO_UNSUPP                    (0x00)  /* Programming unsupported (50us -> 50ms) */
#define PCI_CFG_PCIE_DEV_CAP2_REG_CTO_RANGE_A                   (0x01)  /* Range A supported (50us -> 10ms) */
#define PCI_CFG_PCIE_DEV_CAP2_REG_CTO_RANGE_B                   (0x02)  /* Range B supported (10ms -> 250ms) */
#define PCI_CFG_PCIE_DEV_CAP2_REG_CTO_RANGE_C                   (0x04)  /* Range C supported (250ms -> 4s) */
#define PCI_CFG_PCIE_DEV_CAP2_REG_CTO_RANGE_D                   (0x08)  /* Range D supported (4s -> 64s) */


/** PCIe capability device control 2 */
#define PCI_CFG_PCIE_DEV_CTRL2_REG_OFFSET                       (0x28)
#define PCI_CFG_PCIE_DEV_CTRL2_REG_COMP_TO_VALUE_MASK           (0x0000000F)
#define PCI_CFG_PCIE_DEV_CTRL2_REG_COMP_TO_DIS_MASK             (0x00000010)
#define PCI_CFG_PCIE_DEV_CTRL2_REG_ARI_FWD_EN_MASK              (0x00000020)
#define PCI_CFG_PCIE_DEV_CTRL2_REG_ATOMICOP_REQ_EN_MASK         (0x00000040)
#define PCI_CFG_PCIE_DEV_CTRL2_REG_ATOMICOP_EGRESS_BLOCK_MASK   (0x00000080)
#define PCI_CFG_PCIE_DEV_CTRL2_REG_IDO_REQ_EN_MASK              (0x00000100)
#define PCI_CFG_PCIE_DEV_CTRL2_REG_IDO_COMP_EN_MASK             (0x00000200)
#define PCI_CFG_PCIE_DEV_CTRL2_REG_LTR_MECH_EN_MASK             (0x00000400)
#define PCI_CFG_PCIE_DEV_CTRL2_REG_EMGCY_PWR_RED_REQ_MASK       (0x00000800)
#define PCI_CFG_PCIE_DEV_CTRL2_REG_10B_TAG_REQ_ENABLE_MASK      (0x00001000)
#define PCI_CFG_PCIE_DEV_CTRL2_REG_OBFF_EN_MASK                 (0x00006000)
#define PCI_CFG_PCIE_DEV_CTRL2_REG_END_END_TLP_PRE_BLOCK_MASK   (0x00008000)

/** PCIe Capability - Device Control 2 Completion Timeout (CTO) values */
#define PCI_CFG_PCIE_DEV_CTRL2_REG_CTO_VAL_DEFAULT              (0x00)  /* Default/unsupported range (50us -> 10ms) */
#define PCI_CFG_PCIE_DEV_CTRL2_REG_CTO_VAL_A_SHORT              (0x01)  /* Range A short value (50us -> 100us) */
#define PCI_CFG_PCIE_DEV_CTRL2_REG_CTO_VAL_A_LONG               (0x02)  /* Range A long value (1ms -> 10ms) */
#define PCI_CFG_PCIE_DEV_CTRL2_REG_CTO_VAL_B_SHORT              (0x05)  /* Range B short value (16ms -> 55ms) */
#define PCI_CFG_PCIE_DEV_CTRL2_REG_CTO_VAL_B_LONG               (0x06)  /* Range B long value (65ms -> 210ms) */
#define PCI_CFG_PCIE_DEV_CTRL2_REG_CTO_VAL_C_SHORT              (0x09)  /* Range C short value (260ms -> 900ms) */
#define PCI_CFG_PCIE_DEV_CTRL2_REG_CTO_VAL_C_LONG               (0x0A)  /* Range C long value (1s -> 3.5s) */
#define PCI_CFG_PCIE_DEV_CTRL2_REG_CTO_VAL_D_SHORT              (0x0D)  /* Range D short value (4s -> 13s) */
#define PCI_CFG_PCIE_DEV_CTRL2_REG_CTO_VAL_D_LONG               (0x0E)  /* Range D long value (17s -> 64s) */


/** PCIe capability link capability 2 */
#define PCI_CFG_PCIE_LNK_CAP2_REG_OFFSET                        (0x2C)
#define PCI_CFG_PCIE_LNK_CAP2_REG_SUP_LNK_SPEEDS_VECTOR_MASK    (0x000000FE)
#define PCI_CFG_PCIE_LNK_CAP2_REG_SUP_LNK_SPEEDS_VECTOR_SHIFT   (1)
#define PCI_CFG_PCIE_LNK_CAP2_REG_CROSSLINK_SUP_MASK            (0x00000100)
#define PCI_CFG_PCIE_LNK_CAP2_REG_CROSSLINK_SUP_SHIFT           (8)
#define PCI_CFG_PCIE_LNK_CAP2_REG_RETIMER_PRES_DETECT_SUP_MASK  (1 << 23)
#define PCI_CFG_PCIE_LNK_CAP2_REG_TWO_RETIMER_PRES_DET_SUP_MASK (1 << 24)

/** PCIe Capability - Link Capability 2 Supported link speed vector definitions (2Ch[7:1]) */
#define PCI_CFG_PCIE_LNK_CAP2_SUPP_SPEED_VEC_2_5_GTS            (1 << 0)    /* Bit 0: Gen 1 */
#define PCI_CFG_PCIE_LNK_CAP2_SUPP_SPEED_VEC_5_0_GTS            (1 << 1)    /* Bit 1: Gen 2 */
#define PCI_CFG_PCIE_LNK_CAP2_SUPP_SPEED_VEC_8_0_GTS            (1 << 2)    /* Bit 2: Gen 3 */
#define PCI_CFG_PCIE_LNK_CAP2_SUPP_SPEED_VEC_16_0_GTS           (1 << 3)    /* Bit 3: Gen 4 */
#define PCI_CFG_PCIE_LNK_CAP2_SUPP_SPEED_VEC_32_0_GTS           (1 << 4)    /* Bit 4: Gen 5 */
#define PCI_CFG_PCIE_LNK_CAP2_SUPP_SPEED_VEC_RES_BIT5           (1 << 5)    /* Bit 5: Reserved */
#define PCI_CFG_PCIE_LNK_CAP2_SUPP_SPEED_VEC_RES_BIT6           (1 << 6)    /* Bit 6: Reserved */

#define PCI_CFG_PCIE_LNK_CAP2_GET_SUP_LNK_SPEED_VECTORS( RegLinkCap2 )  \
            ((RegLinkCap2 & PCI_CFG_PCIE_LNK_CAP2_REG_SUP_LNK_SPEEDS_VECTOR_MASK) \
                             >> PCI_CFG_PCIE_LNK_CAP2_REG_SUP_LNK_SPEEDS_VECTOR_SHIFT)


/** PCIe capability link control/status 2 */
#define PCI_CFG_PCIE_LNK_CTRL2_REG_OFFSET                       (0x30)
#define PCI_CFG_PCIE_LNK_CTRL2_REG_TARGET_LNK_SPEED_MASK        (0x0000000F)
#define PCI_CFG_PCIE_LNK_CTRL2_REG_ENTER_COMPLIANCE_MASK        (0x00000010)
#define PCI_CFG_PCIE_LNK_CTRL2_REG_HW_AUTO_SPEED_DIS_MASK       (0x00000020)
#define PCI_CFG_PCIE_LNK_CTRL2_REG_SEL_DEEMPH_MASK              (0x00000040)
#define PCI_CFG_PCIE_LNK_CTRL2_REG_TX_MARGIN_MASK               (0x00000380)
#define PCI_CFG_PCIE_LNK_CTRL2_REG_ENER_MOD_COMPLIANCE_MASK     (0x00000400)
#define PCI_CFG_PCIE_LNK_CTRL2_REG_COMPLIANCE_SOS_MASK          (0x00000800)
#define PCI_CFG_PCIE_LNK_CTRL2_REG_COMPLIANCE_PRE_DEEMPH_MASK   (0x0000F000)

/** PCIe Capability - Link Control 2 Target link speed vector encodings (30h[3:0]) */
#define PCI_CFG_PCIE_LNK_CTRL2_TGT_LINK_SPEED_VEC_GEN1          (0x0001)    /* Gen 1 */
#define PCI_CFG_PCIE_LNK_CTRL2_TGT_LINK_SPEED_VEC_GEN2          (0x0002)    /* Gen 2 */
#define PCI_CFG_PCIE_LNK_CTRL2_TGT_LINK_SPEED_VEC_GEN3          (0x0003)    /* Gen 3 */
#define PCI_CFG_PCIE_LNK_CTRL2_TGT_LINK_SPEED_VEC_GEN4          (0x0004)    /* Gen 4 */
#define PCI_CFG_PCIE_LNK_CTRL2_TGT_LINK_SPEED_VEC_GEN5          (0x0005)    /* Gen 5 */


#define PCI_CFG_PCIE_TARGET_LINK_WIDTH_0_REG_OFFSET             (0x48)
#define PCI_CFG_PCIE_TARGET_LINK_WIDTH_0_REG_PORT_0_MASK        (0x0000001F)
#define PCI_CFG_PCIE_TARGET_LINK_WIDTH_0_REG_PORT_0_0           (0x00000000)
#define PCI_CFG_PCIE_TARGET_LINK_WIDTH_0_REG_PORT_0_1           (0x00000001)
#define PCI_CFG_PCIE_TARGET_LINK_WIDTH_0_REG_PORT_0_2           (0x00000002)
#define PCI_CFG_PCIE_TARGET_LINK_WIDTH_0_REG_PORT_0_4           (0x00000004)
#define PCI_CFG_PCIE_TARGET_LINK_WIDTH_0_REG_PORT_0_8           (0x00000008)
#define PCI_CFG_PCIE_TARGET_LINK_WIDTH_0_REG_PORT_0_16          (0x00000010)

#define PCI_CFG_PCIE_LNK_STAT2_REG_MASK                         (0xFFFF0000)
#define PCI_CFG_PCIE_LNK_STAT2_REG_SHIFT                        (16)
#define PCI_CFG_PCIE_LNK_STAT2_REG_CUR_DEEMPH_LVL_MASK          (0x0001)
#define PCI_CFG_PCIE_LNK_STAT2_REG_EQU_COMPLETE_MASK            (0x0002)
#define PCI_CFG_PCIE_LNK_STAT2_REG_EQU_PH1_SUCCESS_MASK         (0x0004)
#define PCI_CFG_PCIE_LNK_STAT2_REG_EQU_PH2_SUCCESS_MASK         (0x0008)
#define PCI_CFG_PCIE_LNK_STAT2_REG_EQU_PH3_SUCCESS_MASK         (0x0010)
#define PCI_CFG_PCIE_LNK_STAT2_REG_LNK_EQU_REQ_MASK             (0x0020)
#define PCI_CFG_PCIE_LNK_STAT2_REG_DS_COMP_PRES_MASK            (0x7000)
#define PCI_CFG_PCIE_LNK_STAT2_REG_DRS_MSG_RCVD_MASK            (0x8000)
#define PCI_CFG_PCIE_LNK_STAT2_REG_W1C_BITS_MASK                (PCI_CFG_PCIE_LNK_STAT2_REG_LNK_EQU_REQ_MASK | \
                                                                 PCI_CFG_PCIE_LNK_STAT2_REG_DRS_MSG_RCVD_MASK)

#define PCI_CFGDW_PCIE_LNK_STAT_CTRL2_REG_CUR_DEEMPH_LVL_MASK   (0x00010000)
#define PCI_CFGDW_PCIE_LNK_STAT_CTRL2_REG_EQU_COMPLETE_MASK     (0x00020000)
#define PCI_CFGDW_PCIE_LNK_STAT_CTRL2_REG_EQU_PH1_SUCCESS_MASK  (0x00040000)
#define PCI_CFGDW_PCIE_LNK_STAT_CTRL2_REG_EQU_PH2_SUCCESS_MASK  (0x00080000)
#define PCI_CFGDW_PCIE_LNK_STAT_CTRL2_REG_EQU_PH3_SUCCESS_MASK  (0x00100000)
#define PCI_CFGDW_PCIE_LNK_STAT_CTRL2_REG_LNK_EQU_REQ_MASK      (0x00200000)
#define PCI_CFGDW_PCIE_LNK_STAT_CTRL2_REG_DS_COMP_PRES_MASK     (0x70000000)
#define PCI_CFGDW_PCIE_LNK_STAT_CTRL2_REG_DRS_MSG_RCVD_MASK     (0x80000000)
#define PCI_CFGDW_PCIE_LNK_STAT_CTRL2_REG_W1C_BITS_MASK         (PCI_CFGDW_PCIE_LNK_STAT_CTRL2_REG_LNK_EQU_REQ_MASK | \
                                                                 PCI_CFGDW_PCIE_LNK_STAT_CTRL2_REG_DRS_MSG_RCVD_MASK)

#define PCI_CFG_PCIE_SLOT_CAP2_REG_OFFSET                       (0x34)
#define PCI_CFG_PCIE_SLOT_CAP2_REG_MASK                         (0x00000001)
#define PCI_CFG_PCIE_SLOT_CAP2_REG_INBAND_PD_DIS_SUPP_MASK      (0x00000001)

#define PCI_CFG_PCIE_SLOT_CTRL_STAT2_REG_OFFSET                 (0x38)

#define PCIE_CFG_EXTCAP_BASE_OFFSET                             (0x0100)      /* Standard Base Offset for Extended Capabilities */

#define PCIE_CFG_EXTCAP_MAX_CAPABILITY_COUNT                    (480)         /* Max of (4096-256) / 8 = 480 extended capabilities */

/** Address varies - Generic PCIe Extended Capabilities List header DW */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCIE_CFG_REG_EXTCAP_LIST
{
    U16 CapId;
    U16 VersionAndNextCapPtr;
} PCIE_CFG_REG_EXTCAP_LIST, *PTR_PCIE_CFG_REG_EXTCAP_LIST;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

/** Standard PCIe Extended Capabilities header */
#define PCIE_CFG_EXTCAP_HEADER_OFFSET                (0x0000)        /* Offset to header structure (CapID, CapVersion, NextOffset) */
#define PCIE_CFG_EXTCAP_HEADER_NEXTCAP_MASK          (0xFFC00000)    /* Bits associated with next capability offset */
#define PCIE_CFG_EXTCAP_HEADER_NEXTCAP_SHIFT         (20)            /* Bits to shift Next Capability masked result */
#define PCIE_CFG_EXTCAP_HEADER_VERSION_MASK          (0x000F0000)    /* Capability Version bits */
#define PCIE_CFG_EXTCAP_HEADER_VERSION_SHIFT         (16)            /* Bits to shift VER masked result */
#define PCIE_CFG_EXTCAP_HEADER_CAP_ID_MASK           (0x0000FFFF)    /* PCI Express Extended Capability ID Bits */
#define PCIE_CFG_EXTCAP_HEADER_CAP_ID_SHIFT          (0)             /* PCI Express Extended Capability ID Shift */
#define PCIE_CFG_EXTCAP_ID(Header)                   (((Header) & PCIE_CFG_EXTCAP_HEADER_CAP_ID_MASK)  >> PCIE_CFG_EXTCAP_HEADER_CAP_ID_SHIFT )/* Return the Extended Capability ID */
#define PCIE_CFG_EXTCAP_VERSION(Header)              (((Header) & PCIE_CFG_EXTCAP_HEADER_VERSION_MASK) >> PCIE_CFG_EXTCAP_HEADER_VERSION_SHIFT)/* Return the Extended Capability Version Number */
#define PCIE_CFG_EXTCAP_NEXT(Header)                 (((Header) & PCIE_CFG_EXTCAP_HEADER_NEXTCAP_MASK) >> PCIE_CFG_EXTCAP_HEADER_NEXTCAP_SHIFT)/* Return the Next Capability Offset */



/*****************************************************************************
*
*        P C I e   E x t e n d e d   C a p a b i l i t i e s
*
*****************************************************************************/

#define PCIE_CFG_EXTCAP_END_OF_LIST                    (0x0000)
#define PCIE_CFG_EXTCAP_ADV_ERR_REPORTING              (0x0001)
#define PCIE_CFG_EXTCAP_VIRTUAL_CHANNEL                (0x0002)
#define PCIE_CFG_EXTCAP_DEVICE_SERIAL_NUMBER           (0x0003)
#define PCIE_CFG_EXTCAP_POWER_BUDGETING                (0x0004)
#define PCIE_CFG_EXTCAP_ROOT_LINK_DECLARATION          (0x0005)
#define PCIE_CFG_EXTCAP_ROOT_INTERNAL_LINK_CONTROL     (0x0006)
#define PCIE_CFG_EXTCAP_ROOT_EVENT_COLLECTOR_EP_ASSCN  (0x0007)
#define PCIE_CFG_EXTCAP_MFVC                           (0x0008)
#define PCIE_CFG_EXTCAP_VIRTUAL_CHANNEL_WITH_MFVC      (0x0009)
#define PCIE_CFG_EXTCAP_RCRB_HEADER                    (0x000A)
#define PCIE_CFG_EXTCAP_VENDOR_SPECIFIC                (0x000B)
#define PCIE_CFG_EXTCAP_CORRELATION_ACCESS             (0x000C)
#define PCIE_CFG_EXTCAP_ACS                            (0x000D) /* Access Control Services (ACS) */
#define PCIE_CFG_EXTCAP_ARI                            (0x000E) /* Alternative Routing-ID Interpretation (ARI) */
#define PCIE_CFG_EXTCAP_ATS                            (0x000F) /* Address Translation Services (ATS) */
#define PCIE_CFG_EXTCAP_SRIOV                          (0x0010)
#define PCIE_CFG_EXTCAP_MRIOV                          (0x0011)
#define PCIE_CFG_EXTCAP_MULTICAST                      (0x0012)
#define PCIE_CFG_EXTCAP_ATS_PAGE_REQUEST_IF            (0x0013) /* ATS Page Request Interface */
#define PCIE_CFG_EXTCAP_RESIZEABLE_BAR                 (0x0015)
#define PCIE_CFG_EXTCAP_DPA                            (0x0016) /* Dynamic Power Allocation (DPA) */
#define PCIE_CFG_EXTCAP_TPH_REQUESTER                  (0x0017)
#define PCIE_CFG_EXTCAP_LTR                            (0x0018) /* Latency Tolerance Reporting (LTR) */
#define PCIE_CFG_EXTCAP_SECONDARY_PCIE                 (0x0019)
#define PCIE_CFG_EXTCAP_PMUX_EXTENDED                  (0x001A)
#define PCIE_CAP_EXTCAP_PASID                          (0x001B) /* Process Address Space ID (PASID) */
#define PCIE_CAP_EXTCAP_LNR                            (0x001C) /* Lightweight Notification Requester (LNR) */
#define PCIE_CAP_EXTCAP_DPC                            (0x001D) /* Downstream Port Containment (DPC) */
#define PCIE_CAP_EXTCAP_L1PM                           (0x001E) /* L1 PM substrates (L1PM) */
#define PCIE_CAP_EXTCAP_PTM                            (0x001F) /* Precision Time Management (PTM) */
#define PCIE_CAP_EXTCAP_M_PCIE                         (0x0020) /* PCIe over M-PHY (M-PCIe) */
#define PCIE_CAP_EXTCAP_FRS_QUEUEING                   (0x0021) /* Function Readiness Status (FRS) Queueing */
#define PCIE_CAP_EXTCAP_READINESS_TIME_REPORTING       (0x0022)
#define PCIE_CAP_EXTCAP_DESIGNATED_VEND_SPECIFIC       (0x0023)
#define PCIE_CAP_EXTCAP_VF_RESIZABLE_BAR               (0x0024) /* VF resizable BAR */
#define PCIE_CAP_EXTCAP_DATA_LINK_FEATURE              (0x0025) /* Data Link Feature */
#define PCIE_CAP_EXTCAP_PHYS_LAYER_16GT                (0x0026) /* Physical Layer 16 GT/s */
#define PCIE_CAP_EXTCAP_PHYS_LAYER_16GT_MARGINING      (0x0027) /* Physical Layer 16 GT/s Margining */
#define PCIE_CAP_EXTCAP_HIERARCHY_ID                   (0x0028) /* Hierarchy ID */
#define PCIE_CAP_EXTCAP_NATIVE_PCIE_ENCL_MGMT          (0x0029) /* Native PCIe Enclosure Management (NPEM) */
#define PCIE_CAP_EXTCAP_PHYS_LAYER_32GT                (0x002A) /* Physical Layer 32 GT/s */
#define PCIE_CAP_EXTCAP_ALTERNATE_PROTOCOL             (0x002B) /* Alternate Protocol */
#define PCIE_CAP_EXTCAP_SFI                            (0x002C) /* System Firmware Intermediary */

/*****************************************************************************
*
*                 Max offset for PCIe extended capabilities
*
*****************************************************************************/
#define PCIE_CFG_EXTCAP_DEVICE_SERIAL_NUMBER_MAX_OFFSET        (0x0C)
#define PCIE_CFG_EXTCAP_ADV_ERR_REPORTING_MAX_OFFSET           (0x48)
#define PCIE_CFG_EXTCAP_POWER_BUDGETING_MAX_OFFSET             (0x10)
#define PCIE_CFG_EXTCAP_SECONDARY_PCIE_MAX_OFFSET              (0x4C)
#define PCIE_CFG_EXTCAP_VIRTUAL_CHANNEL_MAX_OFFSET             (0x1C) /* Firmware uses 0x1C bytes for Virtual Channel (160h-17Bh) */
#define PCIE_CFG_EXTCAP_VIRTUAL_CHANNEL_MAX_OFFSET_HW          (0xB0) /* Hardware uses 0xB0 bytes for Virtual Channel (148h-1F8h) */
#define PCIE_CAP_EXTCAP_DATA_LINK_FEATURE_MAX_OFFSET           (0x0C)
#define PCIE_CAP_EXTCAP_PHYS_LAYER_16GT_MAX_OFFSET             (0x40)
#define PCIE_CAP_EXTCAP_PHYS_LAYER_16GT_MARGINING_MAX_OFFSET   (0x48)
#define PCIE_CAP_EXTCAP_PHYS_LAYER_32GT_MAX_OFFSET             (0x40)
#define PCIE_CFG_EXTCAP_VENDOR_SPECIFIC_MAX_OFFSET             (0x14)
#define PCIE_CFG_EXTCAP_ACS_MAX_OFFSET                         (0x10)
#define PCIE_CAP_EXTCAP_DPC_MAX_OFFSET                         (0x44)
#define PCIE_CAP_EXTCAP_NATIVE_PCIE_ENCL_MGMT_MAX_OFFSET       (0x10)
#define PCIE_CAP_EXTCAP_SYS_FW_INTERMEDIARY_MAX_OFFSET         (0x14)
#define PCIE_CAP_EXTCAP_L1_PM_SUBSTATES_MAX_OFFSET             (0x10)
#define PCIE_CAP_EXTCAP_LTR_CAP_MAX_OFFSET                     (0x04)


/** PCIe Extended Capability: Advanced Error Reporting */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCIE_CFG_CAP_AER_STRUCTURE
{
    U32 PcieExtCapHdr;                  /* Offset */
    U32 UncorErrStatReg;                /* Offset + 0x04 */
    U32 UncorErrMaskReg;                /* Offset + 0x08 */
    U32 UncorErrSevReg;                 /* Offset + 0x0C */
    U32 CorErrStatReg;                  /* Offset + 0x10 */
    U32 CorErrMaskReg;                  /* Offset + 0x14 */
    U32 AdvErrCapCtrlReg;               /* Offset + 0x18 */
    U32 HdrLogReg[4];                   /* 0ffset + 0x1C */
    U32 RootErrCmd;                     /* Offset + 0x2C */
    U32 RootErrStat;                    /* Offset + 0x30 */
    U16 CorErrSrcIdReg;                 /* Offset + 0x34 */
    U16 ErrSrcIdReg;                    /* Offset + 0x36 */
    U32 TLP_PrefixLogReg[4];            /* Offset + 0x38 */
} PCIE_CFG_CAP_AER_STRUCTURE, *PTR_PCIE_CFG_CAP_AER_STRUCTURE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

/** Uncorrectable Error Status, Mask, and Severity registers */
#define PCIE_CFG_AER_UNCOR_ERR_STAT_OFFSET               (0x04)
#define PCIE_CFG_AER_UNCOR_ERR_MASK_OFFSET               (0x08)
#define PCIE_CFG_AER_UNCOR_ERR_SEV_OFFSET                (0x0C)

#define PCIE_CFG_AER_UNDEFINED                           (0x00000001)  /* Formerly a Link Training Error, now not defined, should not be used. */
#define PCIE_CFG_AER_DATA_LNK_PROT_ERR                   (0x00000010)
#define PCIE_CFG_AER_SURPRISE_DOWN_ERR                   (0x00000020)
#define PCIE_CFG_AER_POISONED_TLP                        (0x00001000)
#define PCIE_CFG_AER_FLOW_CTRL_PROT_ERR                  (0x00002000)
#define PCIE_CFG_AER_COMPLETION_TIMEOUT                  (0x00004000)
#define PCIE_CFG_AER_COMPLETER_ABORT                     (0x00008000)
#define PCIE_CFG_AER_UNEXPECTED_COMPLETION               (0x00010000)
#define PCIE_CFG_AER_RX_OVERFLOW                         (0x00020000)
#define PCIE_CFG_AER_MALFORMED_TLP                       (0x00040000)
#define PCIE_CFG_AER_ECRC_ERR                            (0x00080000)
#define PCIE_CFG_AER_UNSUPPORTED_REQ_ERR                 (0x00100000)
#define PCIE_CFG_AER_ACS_VIOLATION                       (0x00200000)
#define PCIE_CFG_AER_UNCOR_INTERNAL_ERR                  (0x00400000)
#define PCIE_CFG_AER_MC_BLOCKED_TLP                      (0x00800000)
#define PCIE_CFG_AER_ATOMICOP_EGRESS_BLOCKED             (0x01000000)
#define PCIE_CFG_AER_TLP_PREFIX_BLOCKED_ERR              (0x02000000)
#define PCIE_CFG_AER_POISONED_TLP_EGRESS_BLOCKED_ERR     (0x04000000)

/** All uncorrectable error bits for status, mask & severity */
#define PCIE_CFG_AER_UNCORR_ERR_BITS_MASK                (0x07FFF031)

/** Correctable Error Status and Mask registers */
#define PCIE_CFG_AER_COR_ERR_STAT_OFFSET                 (0x10)
#define PCIE_CFG_AER_COR_ERR_MASK_OFFSET                 (0x14)

#define PCIE_CFG_AER_RX_ERR                              (0x00000001)
#define PCIE_CFG_AER_BAD_TLP                             (0x00000040)
#define PCIE_CFG_AER_BAD_DLLP                            (0x00000080)
#define PCIE_CFG_AER_REPLAY_NUM_ROLLOVER                 (0x00000100)
#define PCIE_CFG_AER_REPLAY_TIMER_TIMEOUT                (0x00001000)
#define PCIE_CFG_AER_ADVISORY_NON_FATAL_ERR              (0x00002000)
#define PCIE_CFG_AER_CORRECTED_INTERNAL_ERR              (0x00004000)
#define PCIE_CFG_AER_HDR_LOG_OVERFLOW                    (0x00008000)

/** All correctable error bits for status & mask */
#define PCIE_CFG_AER_COR_ERR_BITS_MASK                   (0x0000F1C1)

/** AER Capabilities and Control Register */
#define PCIE_CFG_AER_ADV_ERR_CAP_CTRL_OFFSET             (0x18)

#define PCIE_CFG_AER_FIRST_ERR_PTR_MASK                  (0x0000001F)
#define PCIE_CFG_AER_ECRC_GEN_CAP_MASK                   (0x00000020)
#define PCIE_CFG_AER_ECRC_GEN_EN_MASK                    (0x00000040)
#define PCIE_CFG_AER_ECRC_CHECK_CAP_MASK                 (0x00000080)
#define PCIE_CFG_AER_ECRC_CHECK_EN_MASK                  (0x00000100)
#define PCIE_CFG_AER_MULTI_HDR_REC_CAP_MASK              (0x00000200)
#define PCIE_CFG_AER_MULTI_HDR_REC_EN_MASK               (0x00000400)
#define PCIE_CFG_AER_TLP_PREFIX_LOG_PRES_MASK            (0x00000800)

/** Header Log Register(s) */
#define PCIE_CFG_AER_HDR_LOG_REG0_OFFSET                 (0x1C)
#define PCIE_CFG_AER_HDR_LOG_REG1_OFFSET                 (0x20)
#define PCIE_CFG_AER_HDR_LOG_REG2_OFFSET                 (0x24)
#define PCIE_CFG_AER_HDR_LOG_REG3_OFFSET                 (0x28)

/** Root Error Command Register (0x2C) */
#define PCIE_CFG_AER_ROOT_ERR_CMD_OFFSET                 (0x2C)
#define PCIE_CFG_AER_ROOT_ERR_CMD_CORR_ERR_REP_EN        (0x00000001)
#define PCIE_CFG_AER_ROOT_ERR_CMD_NFATAL_ERR_REP_EN      (0x00000002)
#define PCIE_CFG_AER_ROOT_ERR_CMD_FATAL_ERR_REP_EN       (0x00000004)
#define PCIE_CFG_AER_ROOT_ERR_CMD_ALL_REP_EN             (PCIE_CFG_AER_ROOT_ERR_CMD_CORR_ERR_REP_EN   |\
                                                          PCIE_CFG_AER_ROOT_ERR_CMD_NFATAL_ERR_REP_EN |\
                                                          PCIE_CFG_AER_ROOT_ERR_CMD_FATAL_ERR_REP_EN)

/** Root Error Status Register (0x30) */
#define PCIE_CFG_AER_ROOT_ERR_STAT_OFFSET                       (0x30)
#define PCIE_CFG_AER_ROOT_ERR_STAT_ERR_COR_RCVD                 (0x00000001)
#define PCIE_CFG_AER_ROOT_ERR_STAT_MULT_ERR_COR_RCVD            (0x00000002)
#define PCIE_CFG_AER_ROOT_ERR_STAT_CORR_ERR_BITS_MASK           (PCIE_CFG_AER_ROOT_ERR_STAT_ERR_COR_RCVD | PCIE_CFG_AER_ROOT_ERR_STAT_MULT_ERR_COR_RCVD)
#define PCIE_CFG_AER_ROOT_ERR_STAT_ERR_F_NF_RCVD                (0x00000004)
#define PCIE_CFG_AER_ROOT_ERR_STAT_MULT_ERR_F_NF_RCVD           (0x00000008)
#define PCIE_CFG_AER_ROOT_ERR_STAT_FIRST_UNCOR_FATAL            (0x00000010)
#define PCIE_CFG_AER_ROOT_ERR_STAT_NF_ERR_MSGS_RCVD             (0x00000020)
#define PCIE_CFG_AER_ROOT_ERR_STAT_F_ERR_MSGS_RCVD              (0x00000040)
#define PCIE_CFG_AER_ROOT_ERR_STAT_ADV_ERR_INT_MSG_NUM_MASK     (0xF8000000)

/** Error Source Identification Register (0x34) */
#define PCIE_CFG_AER_ERR_SRC_ID_OFFSET                          (0x34)
#define PCIE_CFG_AER_ERR_SRC_ID_ERR_COR_MASK                    (0x0000FFFF)
#define PCIE_CFG_AER_ERR_SRC_ID_ERR_COR_SHIFT                   (0)
#define PCIE_CFG_AER_ERR_SRC_ID_ERR_F_NF_MASK                   (0xFFFF0000)
#define PCIE_CFG_AER_ERR_SRC_ID_ERR_F_NF_SHIFT                  (16)

/** TLP Prefix Log Register(s) */
#define PCIE_CFG_AER_TLP_PREFIX_LOG_REG0_OFFSET                 (0x38)
#define PCIE_CFG_AER_TLP_PREFIX_LOG_REG1_OFFSET                 (0x3C)
#define PCIE_CFG_AER_TLP_PREFIX_LOG_REG2_OFFSET                 (0x40)
#define PCIE_CFG_AER_TLP_PREFIX_LOG_REG3_OFFSET                 (0x44)


/** PCIe Extended Capability: Device Serial Number */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCIE_CFG_CAP_SN_STRUCTURE
{
    U32 PcieExtCapHdr;                  /* Offset */
    U32 SerialNumLow;                   /* Offset + 0x04 */
    U32 SerialNumHigh;                  /* Offset + 0x08 */
} PCIE_CFG_CAP_SN_STRUCTURE, *PTR_PCIE_CFG_CAP_SN_STRUCTURE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCIE_CFG_SN_LOW_REG_OFFSET          (0x04)
#define PCIE_CFG_SN_HIGH_REG_OFFSET         (0x08)


/** PCIe Extended Capability: ACS */
#define PCIE_CFG_ACS_CAP_CTRL_OFFSET             (0x04)
#define PCIE_CFG_ACS_CAP_MASK                    (0x0000FFFF)
#define PCIE_CFG_ACS_CAP_SHIFT                   (0)
#define PCIE_CFG_ACS_CAP_SRC_VALIDATE_MASK       (0x0001)
#define PCIE_CFG_ACS_CAP_SRC_VALIDATE_SHIFT      (0)
#define PCIE_CFG_ACS_CAP_TRANS_BLOCK_MASK        (0x0002)
#define PCIE_CFG_ACS_CAP_TRANS_BLOCK_SHIFT       (1)
#define PCIE_CFG_ACS_CAP_P2P_REQ_REDIR_MASK      (0x0004)
#define PCIE_CFG_ACS_CAP_P2P_REQ_REDIR_SHIFT     (2)
#define PCIE_CFG_ACS_CAP_P2P_CPL_REDIR_MASK      (0x0008)
#define PCIE_CFG_ACS_CAP_P2P_CPL_REDIR_SHIFT     (3)
#define PCIE_CFG_ACS_CAP_UPSTREAM_FWD_MASK       (0x0010)
#define PCIE_CFG_ACS_CAP_UPSTREAM_FWD_SHIFT      (4)
#define PCIE_CFG_ACS_CAP_P2P_EGR_CTRL_MASK       (0x0020)
#define PCIE_CFG_ACS_CAP_P2P_EGR_CTRL_SHIFT      (5)
#define PCIE_CFG_ACS_CAP_DIR_TRANS_P2P_MASK      (0x0040)
#define PCIE_CFG_ACS_CAP_DIR_TRANS_P2P_SHIFT     (6)
#define PCIE_CFG_ACS_CAP_ENHANCED_CAP_MASK       (0x0080)   /* Added in PCIe 5.0 */
#define PCIE_CFG_ACS_CAP_ENHANCED_CAP_SHIFT      (7)
#define PCIE_CFG_ACS_CAP_EGR_CTRL_VEC_SZ_MASK    (0xFF00)
#define PCIE_CFG_ACS_CAP_EGR_CTRL_VEC_SZ_SHIFT   (8)

/** ACS control */
#define PCIE_CFG_ACS_CTRL_MASK                   (0xFFFF0000)
#define PCIE_CFG_ACS_CTRL_SHIFT                  (16)
#define PCIE_CFG_ACS_CTRL_SRC_VALIDATE_MASK      (0x0001)
#define PCIE_CFG_ACS_CTRL_SRC_VALIDATE_SHIFT     (0)
#define PCIE_CFG_ACS_CTRL_TRANS_BLOCK_MASK       (0x0002)
#define PCIE_CFG_ACS_CTRL_TRANS_BLOCK_SHIFT      (1)
#define PCIE_CFG_ACS_CTRL_P2P_REQ_REDIR_MASK     (0x0004)
#define PCIE_CFG_ACS_CTRL_P2P_REQ_REDIR_SHIFT    (2)
#define PCIE_CFG_ACS_CTRL_P2P_CPL_REDIR_MASK     (0x0008)
#define PCIE_CFG_ACS_CTRL_P2P_CPL_REDIR_SHIFT    (3)
#define PCIE_CFG_ACS_CTRL_UPSTREAM_FWD_MASK      (0x0010)
#define PCIE_CFG_ACS_CTRL_UPSTREAM_FWD_SHIFT     (4)
#define PCIE_CFG_ACS_CTRL_P2P_EGR_CTRL_MASK      (0x0020)
#define PCIE_CFG_ACS_CTRL_P2P_EGR_CTRL_SHIFT     (5)
#define PCIE_CFG_ACS_CTRL_DIR_TRANS_P2P_MASK     (0x0040)
#define PCIE_CFG_ACS_CTRL_DIR_TRANS_P2P_SHIFT    (6)
#define PCIE_CFG_ACS_CTRL_IO_REQ_BLOCK_EN_MASK   (0x0080)   /* [12:7] Added in PCIe 5.0 */
#define PCIE_CFG_ACS_CTRL_IO_REQ_BLOCK_EN_SHIFT  (7)
#define PCIE_CFG_ACS_CTRL_DS_TGT_ACC_CTRL_MASK   (0x0300)
#define PCIE_CFG_ACS_CTRL_DS_TGT_ACC_CTRL_SHIFT  (8)
#define PCIE_CFG_ACS_CTRL_UP_TGT_ACC_CTRL_MASK   (0x0C00)
#define PCIE_CFG_ACS_CTRL_UP_TGT_ACC_CTRL_SHIFT  (10)
#define PCIE_CFG_ACS_CTRL_UNCL_REQ_REDIR_MASK    (0x1000)
#define PCIE_CFG_ACS_CTRL_UNCL_REQ_REDIR_SHIFT   (12)

/** ACS control DW access */
#define PCIE_CFGDW_ACS_CTRL_SRC_VALIDATE_MASK    (0x00010000)
#define PCIE_CFGDW_ACS_CTRL_TRANS_BLOCK_MASK     (0x00020000)
#define PCIE_CFGDW_ACS_CTRL_P2P_REQ_REDIR_MASK   (0x00040000)
#define PCIE_CFGDW_ACS_CTRL_P2P_CPL_REDIR_MASK   (0x00080000)
#define PCIE_CFGDW_ACS_CTRL_UPSTREAM_FWD_MASK    (0x00100000)
#define PCIE_CFGDW_ACS_CTRL_P2P_EGR_CTRL_MASK    (0x00200000)
#define PCIE_CFGDW_ACS_CTRL_DIR_TRANS_P2P_MASK   (0x00400000)
#define PCIE_CFGDW_ACS_CTRL_IO_REQ_BLOCK_EN_MASK (0x00800000)
#define PCIE_CFGDW_ACS_CTRL_DS_TGT_ACC_CTRL_MASK (0x03000000)
#define PCIE_CFGDW_ACS_CTRL_UP_TGT_ACC_CTRL_MASK (0x0C000000)
#define PCIE_CFGDW_ACS_CTRL_UNCL_REQ_REDIR_MASK  (0x10000000)

/** ACS first egress control vector, if supported */
#define PCIE_CFG_ACS_EGR_CTRL_VECTOR_OFFSET      (0x08)



/** PCIe Extended Capability: ARI */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCIE_CFG_CAP_ARI_STRUCTURE
{
    U32 PcieExtCapHdr;                  /* Offset */
    U16 ARI_CapReg;                     /* Offset + 0x04 */
    U16 ARI_CtrlReg;                    /* Offset + 0x06 */
} PCIE_CFG_CAP_ARI_STRUCTURE, *PTR_PCIE_CFG_CAP_ARI_STRUCTURE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */


#define PCIE_CFG_ARI_CAP_CTRL_OFFSET         (0x04)
#define PCIE_CFG_ARI_CAP_MASK                (0x0000FFFF)
#define PCIE_CFG_ARI_CAP_SHIFT               (0)
#define PCIE_CFG_ARI_CAP_MFVC_FUNC_GRP_MASK  (0x0001)           /* Supports Function Group level arbitration via its Multi-Function Virtual Channel Capability */
#define PCIE_CFG_ARI_CAP_ACS_FUNC_GRP_MASK   (0x0002)           /* Supports Function Group level granularity for ACS P2P Egress Control via ACS Capability */
#define PCIE_CFG_ARI_CAP_NXT_FUNC_NUM_MASK   (0xFF00)           /* Indicates function number of the next higher function, 0x00 means no higher functions */
#define PCIE_CFG_ARI_CTRL_MASK               (0xFFFF0000)
#define PCIE_CFG_ARI_CTRL_SHIFT              (16)
#define PCIE_CFG_ARI_CTRL_FUNC_GRP_MASK      (0x0070)           /* Assigns a Function Group Number, only valid if Function Group capable */
#define PCIE_CFG_ARI_CTRL_MFVC_FUNC_GRP_MASK (0x0001)           /* Enables Funtion Group level arbitration via its Multi-Function Virtual Channel Capability */
#define PCIE_CFG_ARI_CTRL_ACS_FUNC_GRP_MASK  (0x0002)           /* Enables Function Group level granularity for ACS P2P Egress Control via ACS Capability */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCIE_CFG_ARI_CAP_CTRL
{
    U16 ARI_CapReg;
    U16 ARI_CtrlReg;
} PCIE_CFG_ARI_CAP_CTRL, *PTR_PCIE_CFG_ARI_CAP_CTRL;
#endif /* #if  !defined(__LANGUAGE_ASM__) */


#define PCIE_CFGDW_ARI_CTRL_FUNC_GRP_MASK      (0x00700000)
#define PCIE_CFGDW_ARI_CTRL_MFVC_FUNC_GRP_MASK (0x00010000)
#define PCIE_CFGDW_ARI_CTRL_ACS_FUNC_GRP_MASK  (0x00020000)



/** PCIe Extended Capability: Resizable BAR */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCIE_CFG_CAP_REBAR_CAP_CTRL
{
    U32 ResizableBAR_CapReg;
    U32 ResizableBAR_CtrlReg;
} PCIE_CFG_CAP_REBAR_CAP_CTRL, *PTR_PCIE_CFG_CAP_REBAR_CAP_CTRL;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCIE_CFG_RBAR_CONTROL_MAX       (6)

#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCIE_CFG_CAP_REBAR_STRUCTURE
{
    U32 PcieExtCapHdr;                      /* Offset */
    PCIE_CFG_CAP_REBAR_CAP_CTRL RBAR[PCIE_CFG_RBAR_CONTROL_MAX];    /* Offset + 0x04 */
    /* Note: There exists only the number of resizable bars as there are bars in configuration space */
} PCIE_CFG_CAP_REBAR_STRUCTURE, *PTR_PCIE_CFG_CAP_REBAR_STRUCTURE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCIE_CFG_FIRST_RRBAR_CAP_OFFSET     (0x04)
#define PCIE_CFG_FIRST_RRBAR_CTRL_OFFSET    (0x08)
#define PCIE_CFG_RBAR_CAP_AND_CTRL_SIZE     (8)             /* One pair of RBAR Capability and RBAR Control Size */
#define PCIE_CFG_RBAR_BASE_SIZE             (0x00100000)    /* Smallest size is 1MB */
#define PCIE_CFG_RBAR_BASE_SIZE_LSB         (4)             /* Smallest size capability bit for RBAR Capability */
#define PCIE_CFG_RBAR_BASE_SIZE_MSB         (15)            /* Largest size capability bit for RBAR Capability */

#define PCIE_CFG_RBAR_1MB_CAPABLE           (0x00000010)
#define PCIE_CFG_RBAR_2MB_CAPABLE           (0x00000020)
#define PCIE_CFG_RBAR_4MB_CAPABLE           (0x00000040)
#define PCIE_CFG_RBAR_8MB_CAPABLE           (0x00000080)
#define PCIE_CFG_RBAR_16MB_CAPABLE          (0x00000100)
#define PCIE_CFG_RBAR_32MB_CAPABLE          (0x00000200)
#define PCIE_CFG_RBAR_64MB_CAPABLE          (0x00000400)
#define PCIE_CFG_RBAR_128MB_CAPABLE         (0x00000800)
#define PCIE_CFG_RBAR_256MB_CAPABLE         (0x00001000)
#define PCIE_CFG_RBAR_512MB_CAPABLE         (0x00002000)
#define PCIE_CFG_RBAR_1GB_CAPABLE           (0x00004000)
#define PCIE_CFG_RBAR_2GB_CAPABLE           (0x00008000)
#define PCIE_CFG_RBAR_4GB_CAPABLE           (0x00010000)
#define PCIE_CFG_RBAR_8GB_CAPABLE           (0x00020000)
#define PCIE_CFG_RBAR_16GB_CAPABLE          (0x00040000)
#define PCIE_CFG_RBAR_32GB_CAPABLE          (0x00080000)
#define PCIE_CFG_RBAR_64GB_CAPABLE          (0x00100000)
#define PCIE_CFG_RBAR_128GB_CAPABLE         (0x00200000)
#define PCIE_CFG_RBAR_256GB_CAPABLE         (0x00400000)
#define PCIE_CFG_RBAR_512GB_CAPABLE         (0x00800000)
#define PCIE_CFG_RBAR_1TB_CAPABLE           (0x01000000)
#define PCIE_CFG_RBAR_2TB_CAPABLE           (0x02000000)
#define PCIE_CFG_RBAR_4TB_CAPABLE           (0x04000000)
#define PCIE_CFG_RBAR_8TB_CAPABLE           (0x08000000)
#define PCIE_CFG_RBAR_16TB_CAPABLE          (0x10000000)
#define PCIE_CFG_RBAR_32TB_CAPABLE          (0x20000000)
#define PCIE_CFG_RBAR_64TB_CAPABLE          (0x40000000)
#define PCIE_CFG_RBAR_128TB_CAPABLE         (0x80000000)

#define PCIE_CFG_RBAR_CTRL_BAR_ID_MASK      (0x00000007)
#define PCIE_CFG_RBAR_CTRL_RESERVED_3_4     (0x00000018)
#define PCIE_CFG_RBAR_CTRL_NUM_RBAR_MASK    (0x000000E0)    /* Only valid for RBAR[0] */
#define PCIE_CFG_RBAR_CTRL_NUM_RBAR_SHIFT   (5)
#define PCIE_CFG_RBAR_CTRL_BAR_SIZE_MASK    (0x00003F00)    /* Bar Size in hex is: 1MB*(2^thisValue), value of 0 is 1MB, 2 is 2MB etc */
#define PCIE_CFG_RBAR_CTRL_BAR_SIZE_SHIFT   (8)
#define PCIE_CFG_RBAR_CTRL_RESERVED_3_5     (0x0000C000)
#define PCIE_CFG_RBAR_CTRL_CAP_MASK         (0xFFFF0000)
#define PCIE_CFG_RBAR_CTRL_CAP_MASK_SHIFT   (16)

#define PCIE_CFG_RBAR_256TB_CAPABLE         (0x00010000)
#define PCIE_CFG_RBAR_512TB_CAPABLE         (0x00020000)
#define PCIE_CFG_RBAR_1PB_CAPABLE           (0x00040000)
#define PCIE_CFG_RBAR_2PB_CAPABLE           (0x00080000)
#define PCIE_CFG_RBAR_4PB_CAPABLE           (0x00100000)
#define PCIE_CFG_RBAR_8PB_CAPABLE           (0x00200000)
#define PCIE_CFG_RBAR_16PB_CAPABLE          (0x00400000)
#define PCIE_CFG_RBAR_32PB_CAPABLE          (0x00800000)
#define PCIE_CFG_RBAR_64PB_CAPABLE          (0x01000000)
#define PCIE_CFG_RBAR_128PB_CAPABLE         (0x02000000)
#define PCIE_CFG_RBAR_256PB_CAPABLE         (0x04000000)
#define PCIE_CFG_RBAR_512PB_CAPABLE         (0x08000000)
#define PCIE_CFG_RBAR_1EB_CAPABLE           (0x10000000)
#define PCIE_CFG_RBAR_2EB_CAPABLE           (0x20000000)
#define PCIE_CFG_RBAR_4EB_CAPABLE           (0x40000000)
#define PCIE_CFG_RBAR_8EB_CAPABLE           (0x80000000)

/** PCIe Extended Capability: L1 PM Substates */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCIE_CFG_CAP_L1_PM_SUBSTATES_STRUCTURE
{
    U32 PcieExtCapHdr;                  /* Offset */
    U32 L1PmSubCap;                     /* Offset + 0x04 */
    U32 L1PmSubCtrl1;                   /* Offset + 0x08 */
    U32 L1PmSubCtrl2;                   /* Offset + 0x0C */
    U32 L1PmSubStatus;                  /* Offset + 0x10 */
} PCIE_CFG_CAP_L1_PM_SUBSTATES_STRUCTURE, *PTR__PCIE_CFG_CAP_L1_PM_SUBSTATES_STRUCTURE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCIE_CFG_L1_PM_SUB_ST_CAP_OFFSET               (0x04)
#define PCIE_CFG_L1_PM_SUB_ST_CAP_PCI_PM_L1_2_MASK     (0x00000001)
#define PCIE_CFG_L1_PM_SUB_ST_CAP_PCI_PM_L1_1_MASK     (0x00000002)
#define PCIE_CFG_L1_PM_SUB_ST_CAP_ASPM_PM_L1_2_MASK    (0x00000004)
#define PCIE_CFG_L1_PM_SUB_ST_CAP_ASPM_PM_L1_1_MASK    (0x00000008)
#define PCIE_CFG_L1_PM_SUB_ST_CAP_L1_PM_SUB_SUPP_MASK  (0x00000010)
#define PCIE_CFG_L1_PM_SUB_ST_CAP_LINK_ACTIVATION_MASK (0x00000020)
#define PCIE_CFG_L1_PM_SUB_ST_CAP_PRT_CMN_MDE_RT_MASK  (0x0000FF00)
#define PCIE_CFG_L1_PM_SUB_ST_CAP_PRT_T_PWR_SCALE_MASK (0x00030000)
#define PCIE_CFG_L1_PM_SUB_ST_CAP_PRT_T_PWR_VALUE_MASK (0x00F80000)

#define PCIE_CFG_L1_PM_SUB_ST_CTRL1_OFFSET              (0x08)
#define PCIE_CFG_L1_PM_SUB_ST_CTRL_PCI_PM_L1_2_EN       (0x00000001)
#define PCIE_CFG_L1_PM_SUB_ST_CTRL_PCI_PM_L1_1_EN       (0x00000002)
#define PCIE_CFG_L1_PM_SUB_ST_CTRL_ASPM_PM_L1_2_EN      (0x00000004)
#define PCIE_CFG_L1_PM_SUB_ST_CTRL_ASPM_PM_L1_1_EN      (0x00000008)
#define PCIE_CFG_L1_PM_SUB_ST_CTRL_LINK_ACT_INTR_EN     (0x00000010)
#define PCIE_CFG_L1_PM_SUB_ST_CTRL_LINK_ACT_CONTROL     (0x00000020)
#define PCIE_CFG_L1_PM_SUB_ST_CTRL_PRT_CMN_MDE_RT_MASK  (0x0000FF00)
#define PCIE_CFG_L1_PM_SUB_ST_CTRL_L1_2_THRES_VAL_MASK  (0x03FF0000)
#define PCIE_CFG_L1_PM_SUB_ST_CTRL_L1_2_THRES_SCL_MASK  (0xE0000000)

#define PCIE_CFG_L1_PM_SUB_ST_CTRL2_OFFSET               (0x0C)
#define PCIE_CFG_L1_PM_SUB_ST_CTRL2_PRT_T_PWR_SCALE_MASK (0x00000003)
#define PCIE_CFG_L1_PM_SUB_ST_CTRL2_PRT_T_PWR_VALUE_MASK (0x000000F8)

#define PCIE_CFG_L1_PM_SUB_ST_STATUS_OFFSET              (0x10)
#define PCIE_CFG_L1_PM_SUB_ST_LINK_ACTIVATION_STATUS     (0x00000001)

/** PCIe Extended Capability: Latency Tolerance Reporting (LTR). */
#if  !defined(__LANGUAGE_ASM__)

typedef struct _PCIE_CFG_CAP_LTR_MAX_LATENCY
{
    union
    {
        struct
        {
            U32 SnoopLatency  :10;  // bits [9:0]
            U32 SnoopScale    :3;   // bits [12:10]
            U32 Reserved1     :3;   // bits [15:13]
            U32 NoSnoopLatency:10;  // bits [25:16]
            U32 NoSnoopScale  :3;   // bits [28:26]
            U32 Reserved2     :3;   // bits [31:29]
        }Bits;
        U32 Dword;
        U16 Word[2];
        U8  Byte[4];
    }u;
}PCIE_CFG_CAP_LTR_MAX_LATENCY;
typedef struct _PCIE_CFG_CAP_LTR_STRUCTURE
{
    U32                          PcieExtCapHdr; /* Offset */
    PCIE_CFG_CAP_LTR_MAX_LATENCY MaxLatency;    /* Offset + 0x04 */
} PCIE_CFG_CAP_LTR_STRUCTURE, *PTR__PCIE_CFG_CAP_LTR_STRUCTURE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */

#define PCIE_CFG_LTR_MAX_LATENCY_OFFSET               (0x04)
#define PCIE_CFG_LTR_MAX_SNOOP_LATENCY_VALUE          (0x000003FF)
#define PCIE_CFG_LTR_MAX_SNOOP_LATENCY_SCALE          (0x00001C00)
#define PCIE_CFG_LTR_MAX_NOSNOOP_LATENCY_VALUE        (0x03FF0000)
#define PCIE_CFG_LTR_MAX_NOSNOOP_LATENCY_SCALE        (0x1C000000)

/** PCIe Extended Capability: Secondary PCI Express */
/** Code should leave this define set to one and find the number of lanes at runtime. */
#define PCIE_CFG_SEC_PCIE_NUM_LANES                 (1)
#define PCIE_CFG_SEC_PCIE_MAX_LANES                 (32)
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCIE_CFG_CAP_SECONDARY_PCIE_STRUCTURE
{
    U32 PcieExtCapHdr;                  /* Offset */
    U32 LnkCtrl3Reg;                    /* Offset + 0x04 */
    U32 LaneErrStatReg;                 /* Offset + 0x08 */
    U16 LaneEquCtrlReg[PCIE_CFG_SEC_PCIE_NUM_LANES];      /* Offset + 0x0C */
} PCIE_CFG_CAP_SECONDARY_PCIE_STRUCTURE, *PTR_PCIE_CFG_CAP_SECONDARY_PCIE_STRUCTURE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */


#define PCIE_CFG_SEC_PCIE_LNK_CTRL3_REG_OFFSET              (0x04)
#define PCIE_CFG_SEC_PCIE_PERFORM_EQU_MASK                  (0x00000001)
#define PCIE_CFG_SEC_PCIE_LNK_EQU_REQ_INT_EN_MASK           (0x00000002)


#define PCIE_CFG_SEC_PCIE_LANE_ERR_STAT_REG_OFFSET          (0x08)
#define PCIE_CFG_SEC_PCIE_LANE0_EQU_CTRL_REG_OFFSET         (0x0C)

#define PCIE_CFG_SEC_PCIE_LANE_EQU_DS_TX_PRESET_MASK        (0x000F)
#define PCIE_CFG_SEC_PCIE_LANE_EQU_DS_RX_PRESET_HINT_MASK   (0x0070)
#define PCIE_CFG_SEC_PCIE_LANE_EQU_US_TX_PRESET_MASK        (0x0F00)
#define PCIE_CFG_SEC_PCIE_LANE_EQU_US_RX_PRESET_HINT_MASK   (0x7000)



/** PCIe Extended Capability: Dynamic Power Allocation (DPA) */
/** Code should leave this define set to one and check subState Max at runtime. */
#define PCIE_CFG_CAP_DPA_NUM_POWER_SUBSTATES    (1)
#define PCIE_CFG_CAP_DPA_MAX_POWER_SUBSTATES    (0x1F)
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCIE_CFG_CAP_DPA_STRUCTURE
{
    U32 PcieExtCapHdr;                  /* Offset */
    U32 DPA_Cap;                        /* Offset + 0x04 */
    U32 DPA_LatInd;                     /* Offset + 0x08 */
    U16 DPA_Stat;                       /* Offset + 0x0C */
    U16 DPA_Ctrl;                       /* Offset + 0x0E */
    U8  DPA_PwrAllocArray[PCIE_CFG_CAP_DPA_NUM_POWER_SUBSTATES];
} PCIE_CFG_CAP_DPA_STRUCTURE, *PTR_PCIE_CFG_CAP_DPA_STRUCTURE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */


#define PCIE_CFG_DPA_CAPABILITY_OFFSET              (0x04)
#define PCIE_CFG_DPA_CAP_SUBSTATE_MAX_MASK          (0x0000001F)
#define PCIE_CFG_DPA_CAP_SUBSTATE_MAX_SHIFT         (0)
#define PCIE_CFG_DPA_CAP_TRAN_LAT_UNIT_MASK         (0x00000300)
#define PCIE_CFG_DPA_CAP_TRAN_LAT_UNIT_SHIFT        (8)
#define PCIE_CFG_DPA_CAP_PWR_ALLOC_SCALE_MASK       (0x00003000)
#define PCIE_CFG_DPA_CAP_PWR_ALLOC_SCALE_SHIFT      (12)
#define PCIE_CFG_DPA_CAP_TRAN_LAT_VAL0_MASK         (0x00FF0000)
#define PCIE_CFG_DPA_CAP_TRAN_LAT_VAL0_SHIFT        (16)
#define PCIE_CFG_DPA_CAP_TRAN_LAT_VAL1_MASK         (0xFF000000)
#define PCIE_CFG_DPA_CAP_TRAN_LAT_VAL1_SHIFT        (24)

#define PCIE_CFG_DPA_TRAN_LAT_UNIT_1MS              (0x0)
#define PCIE_CFG_DPA_TRAN_LAT_UNIT_10MS             (0x1)
#define PCIE_CFG_DPA_TRAN_LAT_UNIT_100MS            (0x2)
#define PCIE_CFG_DPA_PWR_ALLOC_SCALE_UNIT_10X       (0x0)   /* 10.0x  */
#define PCIE_CFG_DPA_PWR_ALLOC_SCALE_UNIT_1X        (0x1)   /*  1.0x  */
#define PCIE_CFG_DPA_PWR_ALLOC_SCALE_UNIT_01X       (0x0)   /*  0.1x  */
#define PCIE_CFG_DPA_PWR_ALLOC_SCALE_UNIT_001X      (0x0)   /*  0.01x */
#define PCIE_CFG_DPA_GET_TRAN_LAT_TIME_IN_MS(VALNUM,DWORD)  (((DWORD>>(16+8*VALNUM))&0x000000FF) * (10^((DWORD&PCIE_CFG_DPA_CAP_TRAN_LAT_UNIT_MASK)>>PCIE_CFG_DPA_CAP_TRAN_LAT_UNIT_SHIFT)))


#define PCIE_CFG_DPA_LAT_INDICATOR_OFFSET           (0x08)
#define PCIE_CFG_DPA_GET_TRAN_LAT_VAL_NUM(SUBSTATE,DWORD)   ((DWORD>>SUBSTATE) & 0x00000001)


#define PCIE_CFG_DPA_CTRL_STAT_OFFSET               (0x0C)
#define PCIE_CFG_DPA_STAT_CUR_SUBSTATE_MASK         (0x0000001F)
#define PCIE_CFG_DPA_STAT_CUR_SUBSTATE_SHIFT        (0)
#define PCIE_CFG_DPA_STAT_SUBSTATE_CTRL_EN_MASK     (0x00000100)
#define PCIE_CFG_DPA_STAT_SUBSTATE_CTRL_EN_SHIFT    (8)
#define PCIE_CFG_DPA_CTRL_SUBSTATE_SEL_MASK         (0x001F)
#define PCIE_CFGDW_DPA_CTRL_SUBSTATE_SEL_MASK       (0x001F0000)
#define PCIE_CFGDW_DPA_CTRL_SUBSTATE_SEL_SHIFT      (16)



/** PCIe Extended Capability: Single Root IO Virtualization (SRIOV) */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCIE_CFG_CAP_SRIOV_STRUCTURE
{
    U32 PcieExtCapHdr;                  /* Offset */
    U32 SriovCap;                       /* Offset + 0x04 */
    U16 SriovCtrl;                      /* Offset + 0x08 */
    U16 SriovStat;                      /* Offset + 0x0A */
    U16 InitialVFs;                     /* Offset + 0x0C */
    U16 TotalVFs;                       /* Offset + 0x0E */
    U16 NumVFs;                         /* Offset + 0x10 */
    U8  FuncDepLnk;                     /* Offset + 0x12 */
    U8  Reserved13;                     /* Offset + 0x13 */
    U16 FirstVFOffset;                  /* Offset + 0x14 */
    U16 VFStride;                       /* Offset + 0x16 */
    U16 Reserved18;                     /* Offset + 0x18 */
    U16 VFDeviceID;                     /* Offset + 0x1A */
    U32 SupPageSize;                    /* Offset + 0x1C */
    U32 SysPageSize;                    /* Offset + 0x20 */
    U32 VF_BAR[6];                      /* Offset + 0x24 - 0x38 */
    U32 VF_MigrStateArrayOffset;        /* Offset + 0x3C */
} PCIE_CFG_CAP_SRIOV_STRUCTURE, *PTR_PCIE_CFG_CAP_SRIOV_STRUCTURE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */


#define PCIE_CFG_SRIOV_FLAGS_OFFSET           (0x0004)        /* Offset to SRIOV capabilities flags */
#define PCIE_CFG_SRIOV_FLAGS_VFMIGRATION      (0x00000001)    /* VF Migration Capable flag */
#define PCIE_CFG_SRIOV_FLAGS_RSVD             (0x000FFFFE)    /* Reserved */
#define PCIE_CFG_SRIOV_FLAGS_MSIX_VECTOR      (0xFFF00000)    /* MSI-X vector used for migration interrupts (zero) */


#define PCIE_CFG_SRIOV_CTRLSTAT_OFFSET        (0x0008)        /* Offset to SRIOV Control/Status Flags (Use this to access both the Status and Control flags for U32 access) */
#define PCIE_CFG_SRIOV_STAT_MASK              (0xFFFF0000)    /* SRIOV Status mask */
#define PCIE_CFG_SRIOV_STAT_SHIFT             (16)            /* SRIOV Status shift */
#define PCIE_CFG_SRIOV_CTRL_MASK              (0x0000FFFF)    /* SRIOV Control mask */
#define PCIE_CFG_SRIOV_CTRL_VF_ENABLE         (0x0001)        /* VF Enable */
#define PCIE_CFG_SRIOV_CTRL_VF_MIG_EN         (0x0002)        /* VF Migration Enable */
#define PCIE_CFG_SRIOV_CTRL_VF_MIGINT_EN      (0x0004)        /* VF Migration Interrupt Enable */
#define PCIE_CFG_SRIOV_CTRL_VF_MSE            (0x0008)        /* VF Memory Space Enable */
#define PCIE_CFG_SRIOV_CTRL_ARI               (0x0010)        /* ARI Capable Hierarchy */
#define PCIE_CFG_SRIOV_STAT_VF_MIG            (0x0001)        /* Migration Status bit */
#define PCIE_CFGDW_SRIOV_STAT_VF_MIG          (0x00010000)    /* Migration Status bit when accessed as dword */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCIE_CFG_SRIOV_CTRL_STAT
{
    U16 Control;
    U16 Status;
} PCIE_CFG_SRIOV_CTRL_STAT, *PTR_PCIE_CFG_SRIOV_CTRL_STAT;
#endif /* #if  !defined(__LANGUAGE_ASM__) */


#define PCIE_CFG_SRIOV_INITTOT_OFFSET         (0x000C)        /* SRIOV Initial and Total VF's offset */
#define PCIE_CFG_SRIOV_TOTALVF_MASK           (0xFFFF0000)    /* Total VFs mask */
#define PCIE_CFG_SRIOV_TOTALVF_SHIFT          (16)            /* Total VFs shift */
#define PCIE_CFG_SRIOV_INITIALVF_MASK         (0x0000FFFF)    /* Initial VFs Mask */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCIE_CFG_SRIOV_INITVF_TOTVF
{
    U16 InitialVFs;
    U16 TotalVFs;
} PCIE_CFG_SRIOV_INITVF_TOTVF, *PTR_PCIE_CFG_SRIOV_INITVF_TOTVF;
#endif /* #if  !defined(__LANGUAGE_ASM__) */


#define PCIE_CFG_SRIOV_NUMFDEP_OFFSET         (0x0010)        /* SRIOV Function Dependency/NumVF's register offset */
#define PCIE_CFG_SRIOV_FUNCDEP_MASK           (0xFFFF0000)    /* Function Dependency Field */
#define PCIE_CFG_SRIOV_FUNCDEP_SHIFT          (16)            /* Function Dependency Shift */
#define PCIE_CFG_SRIOV_NUMVFS_MASK            (0x0000FFFF)    /* Num VFs */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCIE_CFG_SRIOV_NUMVFS_FUNC_DEP
{
    U16 NumVFs;
    U16 FuncDepLnk;
} PCIE_CFG_SRIOV_NUMVFS_FUNC_DEP, *PTR_PCIE_CFG_SRIOV_NUMVFS_FUNC_DEP;
#endif /* #if  !defined(__LANGUAGE_ASM__) */


#define PCIE_CFG_SRIOV_STRIDEOFF_OFFSET       (0x0014)        /* Stride, First VF Offset */
#define PCIE_CFG_SRIOV_STRIDE_MASK            (0xFFFF0000)    /* VF stride */
#define PCIE_CFG_SRIOV_STRIDE_SHIFT           (16)            /* VF Stride Shift */
#define PCIE_CFG_SRIOV_FIRSTVF_OFFSET_MASK    (0x0000FFFF)    /* Offset from PF to ARI */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCIE_CFG_SRIOV_FIRSTOFF_VFSTRIDE
{
    U16 FirstVFOffset;
    U16 VFStride;
} PCIE_CFG_SRIOV_FIRSTOFF_VFSTRIDE, *PTR_PCIE_CFG_SRIOV_FIRSTOFF_VFSTRIDE;
#endif /* #if  !defined(__LANGUAGE_ASM__) */


#define PCIE_CFG_SRIOV_DEVID_OFFSET           (0x0018)        /* VF Device ID offset */
#define PCIE_CFG_SRIOV_VF_DEVICEID_MASK       (0xFFFF0000)    /* VF Device ID Mask */
#define PCIE_CFG_SRIOV_VF_DEVICEID_SHIFT      (16)            /* VF Device ID Shift */
#if  !defined(__LANGUAGE_ASM__)
typedef struct _PCIE_CFG_SRIOV_VFDEVID
{
    U16 Reserved13;
    U16 VFDeviceID;
} PCIE_CFG_SRIOV_VFDEVID, *PTR_PCIE_CFG_SRIOV_VFDEVID;
#endif /* #if  !defined(__LANGUAGE_ASM__) */


/** if bit n is set this supports 2**(n+12) (4K == bit 0) */
#define PCIE_CFG_SRIOV_SUP_PGSIZE_OFFSET      (0x001C)        /* VF Supported Page Sizes offset */
#define PCIE_CFG_SRIOV_SYS_PGSIZE_OFFSET      (0x0020)        /* VF System Page Sizes offset (set by host)*/
#define PCIE_CFG_SRIOV_BAR0_OFFSET            (0x0024)        /* BARs are for NumVFs * SysPgSz mem */
#define PCIE_CFG_SRIOV_BAR1_OFFSET            (0x0028)        /* BARs are for NumVFs * SysPgSz mem */
#define PCIE_CFG_SRIOV_BAR2_OFFSET            (0x002C)        /* BARs are for NumVFs * SysPgSz mem */
#define PCIE_CFG_SRIOV_BAR3_OFFSET            (0x0030)        /* BARs are for NumVFs * SysPgSz mem */
#define PCIE_CFG_SRIOV_BAR4_OFFSET            (0x0034)        /* BARs are for NumVFs * SysPgSz mem */
#define PCIE_CFG_SRIOV_BAR5_OFFSET            (0x0038)        /* BARs are for NumVFs * SysPgSz mem */

/** VF Migration State Array Offset (0x3C) */
#define PCIE_CFG_SRIOV_MIGSTATE_OFFSET        (0x003C)        /* VF Migration State Array Offset Offset */


/** PCIe DPC Capability */
#define PCIE_CFG_DPC_CTRL_CAP_OFFSET                        (0x04)  /* DPC Control [31:16] & Capability [15:0] */
#define PCIE_CFG_DPC_SRC_ID_STAT_OFFSET                     (0x08)  /* Error Source ID [31:16] & Status [15:0] */
#define PCIE_CFG_DPC_RP_PIO_STAT_OFFSET                     (0x0C)  /* Root Port PIO Status */
#define PCIE_CFG_DPC_RP_PIO_MASK_OFFSET                     (0x10)  /* Root Port PIO Mask */
#define PCIE_CFG_DPC_RP_PIO_SEVERITY_OFFSET                 (0x14)  /* Root Port PIO Severity */
#define PCIE_CFG_DPC_RP_PIO_SYS_ERR_OFFSET                  (0x18)  /* Root Port PIO System Error */
#define PCIE_CFG_DPC_RP_PIO_EXCEPTN_OFFSET                  (0x1C)  /* Root Port PIO Exception */
#define PCIE_CFG_DPC_RP_PIO_TLP_HDR_LOG_0_OFFSET            (0x20)  /* Root Port PIO TLP Header Log (DW 0-3) */
#define PCIE_CFG_DPC_RP_PIO_TLP_HDR_LOG_1_OFFSET            (0x24)
#define PCIE_CFG_DPC_RP_PIO_TLP_HDR_LOG_2_OFFSET            (0x28)
#define PCIE_CFG_DPC_RP_PIO_TLP_HDR_LOG_3_OFFSET            (0x2C)
#define PCIE_CFG_DPC_RP_PIO_IMPL_SPEC_LOG_OFFSET            (0x30)  /* Root Port PIO Implementation-Specific Log */
#define PCIE_CFG_DPC_RP_PIO_TLP_PREF_LOG_OFFSET             (0x34)  /* Root Port PIO TLP Prefix Log */

/** DPC Control & Capabilities register */
#define PCIE_CFG_DPC_CTRL_CAP_CAP_SHIFT                     (0)
#define PCIE_CFG_DPC_CTRL_CAP_CAP_MASK                      (0x0000FFFF)
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_SHIFT                    (16)
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_MASK                     (0xFFFF0000)

/** DPC Capabilities-specific fields */
#define PCIE_CFG_DPC_CTRL_CAP_CAP_INT_MSG_NUM_SHIFT         0       /* [4:0] Interrupt msg number */
#define PCIE_CFG_DPC_CTRL_CAP_CAP_INT_MSG_NUM_MASK          (0x001F)
#define PCIE_CFG_DPC_CTRL_CAP_CAP_RP_EXT_SHIFT              5       /* [5] Root Port extensions supported */
#define PCIE_CFG_DPC_CTRL_CAP_CAP_RP_EXT_MASK               (0x0020)
#define PCIE_CFG_DPC_CTRL_CAP_CAP_POISND_TLP_BLK_SHIFT      6       /* [6] Block poisoned TLPs supported */
#define PCIE_CFG_DPC_CTRL_CAP_CAP_POISND_TLP_BLK_MASK       (0x0040)
#define PCIE_CFG_DPC_CTRL_CAP_CAP_SW_TRIGGER_SHIFT          7       /* [7] Software trigger supported */
#define PCIE_CFG_DPC_CTRL_CAP_CAP_SW_TRIGGER_MASK           (0x0080)
#define PCIE_CFG_DPC_CTRL_CAP_CAP_RP_PIO_LOG_SIZE_SHIFT     8       /* [11:8] Root port PIO header log size */
#define PCIE_CFG_DPC_CTRL_CAP_CAP_RP_PIO_LOG_SIZE_MASK      (0x0F00)
#define PCIE_CFG_DPC_CTRL_CAP_CAP_DL_ACT_ERR_COR_SHIFT      12      /* [12] DL_Active ERR_COR signaling supported */
#define PCIE_CFG_DPC_CTRL_CAP_CAP_DL_ACT_ERR_COR_MASK       (0x1000)

/** DPC Control-specific fields */
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_DPC_EN_SHIFT             0       /* [1:0] DPC enable */
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_DPC_EN_MASK              (0x0003)
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_CPL_CTRL_SHIFT           2       /* [2] DPC completion control */
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_CPL_CTRL_MASK            (0x0004)
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_INT_EN_SHIFT             3       /* [3] DPC interrupt enable */
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_INT_EN_MASK              (0x0008)
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_ERR_COR_MSG_EN_SHIFT     4       /* [4] Enable ERR_COR msg send on trigger */
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_ERR_COR_MSG_EN_MASK      (0x0010)
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_POISND_TLP_BLK_EN_SHIFT  5       /* [5] Enable Poisoned TLP egress blocking */
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_POISND_TLP_BLK_EN_MASK   (0x0020)
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_SW_TRIGGER_SHIFT         6       /* [6] Manually trigger DPC event */
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_SW_TRIGGER_MASK          (0x0040)
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_DL_ACT_ERR_COR_EN_SHIFT  7       /* [7] Enable DL_Active ERR_COR signaling */
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_DL_ACT_ERR_COR_EN_MASK   (0x0080)

/** DPC Control - DW access */
#define PCIE_CFGDW_DPC_CTRL_CAP_CTRL_DPC_EN_MASK            (0x00030000)
#define PCIE_CFGDW_DPC_CTRL_CAP_CTRL_CPL_CTRL_MASK          (0x00040000)
#define PCIE_CFGDW_DPC_CTRL_CAP_CTRL_INT_EN_MASK            (0x00080000)
#define PCIE_CFGDW_DPC_CTRL_CAP_CTRL_ERR_COR_MSG_EN_MASK    (0x00100000)
#define PCIE_CFGDW_DPC_CTRL_CAP_CTRL_POISND_TLP_BLK_EN_MASK (0x00200000)
#define PCIE_CFGDW_DPC_CTRL_CAP_CTRL_SW_TRIGGER_MASK        (0x00400000)
#define PCIE_CFGDW_DPC_CTRL_CAP_CTRL_DL_ACT_ERR_COR_EN_MASK (0x00800000)
#define PCIE_CFGDW_DPC_CTRL_CAP_CTRL_DPC_SIG_SFW_EN_MASK    (0x01000000)

/** DPC enable encodings */
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_DPC_EN_DISABLE           (0x0)   /* DPC disabled */
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_DPC_EN_UNCOR_FATAL       (0x1)   /* Trigger on uncorrectable or FATAL err msg */
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_DPC_EN_UNCOR_ERR_MSG     (0x2)   /* Trigger on uncorrectable or either err msg */
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_DPC_EN_RESERVED          (0x3)   /* Reserved */

/** DPC completion control encodings */
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_CPL_CTRL_CPL_ABORT       (0x0)   /* Complete TLPs with Completer Abort (CA) */
#define PCIE_CFG_DPC_CTRL_CAP_CTRL_CPL_CTRL_UNSUPP_REQ      (0x1)   /* Complete TLPs with Unsupported Req (UR) */

/** DPC Source ID & Status register */
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_SHIFT                 (0)
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_MASK                  (0x0000FFFF)
#define PCIE_CFG_DPC_SRC_ID_STAT_SRC_ID_SHIFT               (16)
#define PCIE_CFG_DPC_SRC_ID_STAT_SRC_ID_MASK                (0xFFFF0000)

/** DPC Status-specific fields */
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_TRIGGERED_SHIFT       0       /* [0] DPC in triggered state */
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_TRIGGERED_MASK        (0x0001)
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_TRIG_REASON_SHIFT     1       /* [2:1] DPC trigger reason */
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_TRIG_REASON_MASK      (0x0006)
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_INT_ACTIVE_SHIFT      3       /* [3] DPC interrupt active status */
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_INT_ACTIVE_MASK       (0x0008)
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_RP_BUSY_SHIFT         4       /* [4] Root Port busy status */
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_RP_BUSY_MASK          (0x0010)
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_TRIG_RSN_EXT_SHIFT    5       /* [6:5] DPC trigger reason extension */
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_TRIG_RSN_EXT_MASK     (0x0060)
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_RP_PIO_1ST_ERR_SHIFT  8       /* [12:8] Root port PIO 1st error pointer */
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_RP_PIO_1ST_ERR_MASK   (0x1F00)

/** DPC trigger reason encodings */
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_TRIG_REASON_UNCORR    (0x0)   /* DPC triggered due to uncorrectable error */
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_TRIG_REASON_ERR_NF    (0x1)   /* DPC triggered due to ERR_NON_FATAL msg */
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_TRIG_REASON_ERR_FATAL (0x2)   /* DPC triggered due to ERR_FATAL msg */
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_TRIG_REASON_REF_EXT   (0x3)   /* DPC trigger specified in reason extension */

/** DPC trigger reason extension encodings */
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_TRIG_RSN_EXT_RP_ERR   (0x0)   /* DPC triggered due to Root Port PIO error */
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_TRIG_RSN_EXT_SW       (0x1)   /* DPC triggered manually by SW trigger bit */
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_TRIG_RSN_EXT_RSVD1    (0x2)   /* Reserved */
#define PCIE_CFG_DPC_SRC_ID_STAT_STAT_TRIG_RSN_EXT_RSVD2    (0x3)   /* Reserved */

/** PCIe SFI Capablity */
#define PCIE_CFG_SFI_CTRL_CAP_OFFSET                        (0x04)  /* SFI Control [31:16] & Capability [15:0] */
#define PCIE_CFG_SFI_STAT_OFFSET                            (0x08)  /* SFI Status [15:0] */
#define PCIE_CFG_SFI_CAM_ADDR_OFFSET                        (0x0C)  /* SFI CAM Address [27:0] */
#define PCIE_CFG_SFI_CAM_DATA_OFFSET                        (0x10)  /* SFI CAM Data [31:0] */

/** SFI Control & Capabilities register */
#define PCIE_CFG_SFI_CTRL_CAP_CAP_SHIFT                     (0)
#define PCIE_CFG_SFI_CTRL_CAP_CAP_MASK                      (0x0000FFFF)
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_SHIFT                    (16)
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_MASK                     (0xFFFF0000)

/** SFI Capabilities-specific fields */
#define PCIE_CFG_SFI_CTRL_CAP_CAP_OOB_PD_SUPPORT_SHIFT      0       /* [0] SFI OOB PD Supported */
#define PCIE_CFG_SFI_CTRL_CAP_CAP_OOB_PD_SUPPORT_MASK       (0x0001)

/** SFI Control-specific fields */
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_PD_STATE_MASK_SHIFT      0       /* [0] SFI PD State Mask */
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_PD_STATE_MASK_MASK       (0x0001)
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_DLL_STATE_MASK_SHIFT     1       /* [1] SFI DLL State Mask */
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_DLL_STATE_MASK_MASK      (0x0002)
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_OOB_PD_CHGD_EN_SHIFT     2       /* [2] SFI OOB PD Changed Enable */
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_OOB_PD_CHGD_EN_MASK      (0x0004)
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_DLL_ST_CHGD_EN_SHIFT     3       /* [3] SFI DLL State Changed Enable */
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_DLL_ST_CHGD_EN_MASK      (0x008)
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_DPF_CONTROL_SHIFT        4       /* [5:4] SFI DPF Control */
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_DPF_CONTROL_MASK         (0x0030)
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_HPS_SUPPRESS_SHIFT       6       /* [6] SFI HPS Suppress */
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_HPS_SUPPRESS_MASK        (0x0040)
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_DRS_MASK_SHIFT           7       /* [7] SFI DRS Mask */
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_DRS_MASK_MASK            (0x0080)
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_DRS_SIGNAL_EN_SHIFT      8       /* [8] SFI DRS Signaling Enable */
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_DRS_SIGNAL_EN_MASK       (0x0100)
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_DRS_TRIGGER_SHIFT        9       /* [9] SFI DRS Trigger */
#define PCIE_CFG_SFI_CTRL_CAP_CTRL_DRS_TRIGGER_MASK         (0x0200)

/** SFI Status fields */
#define PCIE_CFG_SFI_STAT_PD_STATE_SHIFT                    0       /* [0] SFI PD State */
#define PCIE_CFG_SFI_STAT_PD_STATE_MASK                     (0x0001)
#define PCIE_CFG_SFI_STAT_OOB_PD_STATE_SHIFT                1       /* [1] SFI OOB PD State */
#define PCIE_CFG_SFI_STAT_OOB_PD_STATE_MASK                 (0x0002)
#define PCIE_CFG_SFI_STAT_OOB_PD_CHGD_SHIFT                 2       /* [2] SFI OOB PD Changed */
#define PCIE_CFG_SFI_STAT_OOB_PD_CHGD_MASK                  (0x0004)
#define PCIE_CFG_SFI_STAT_DLL_STATE_SHIFT                   3       /* [3] SFI DLL State */
#define PCIE_CFG_SFI_STAT_DLL_STATE_MASK                    (0x0008)
#define PCIE_CFG_SFI_STAT_DLL_STATE_CHANGED_SHIFT           4       /* [4] SFI DLL State Changed */
#define PCIE_CFG_SFI_STAT_DLL_STATE_CHANGED_MASK            (0x0010)
#define PCIE_CFG_SFI_STAT_DRS_RECEIVED_SHIFT                5       /* [5] SFI DRS Received */
#define PCIE_CFG_SFI_STAT_DRS_RECEIVED_MASK                 (0x0020)


#define PCIE_CFG_SFI_STAT_RW1C_BITS                         (PCIE_CFG_SFI_STAT_OOB_PD_CHGD_MASK | \
                                                             PCIE_CFG_SFI_STAT_DLL_STATE_CHANGED_MASK | \
                                                             PCIE_CFG_SFI_STAT_DRS_RECEIVED_MASK)

/** SFI CAM Address register */
#define PCIE_CFG_SFI_CAM_ADDR_SHIFT                         (0)     /* [27:0] SFI CAM Address */
#define PCIE_CFG_SFI_CAM_ADDR_MASK                          (0x0FFFFFFF)

#define PCIE_TLP_BDF_FROM_CAM_ADDR(addr)                    (addr >> 12)
#define PCIE_TLP_REG_OFFSET_FROM_CAM_ADDR(addr)             (addr & 0xFFF)

/** SFI DPF Control filters */
#define PCIE_CFG_SFI_DPF_FILTER_DISABLE                     (0)
#define PCIE_CFG_SFI_DPF_FILTER_ALL_TLPS                    (1)
#define PCIE_CFG_SFI_DPF_FILTER_CFG_REQ_TLPS                (2)

/** SFI Control - DW access */
#define PCIE_CFGDW_SFI_CTRL_CAP_CTRL_PD_STATE_MASK          (0x00010000)
#define PCIE_CFGDW_SFI_CTRL_CAP_CTRL_DLL_STATE_MASK         (0x00020000)
#define PCIE_CFGDW_SFI_CTRL_CAP_CTRL_OOB_PD_CHGD_EN_MASK    (0x00040000)
#define PCIE_CFGDW_SFI_CTRL_CAP_CTRL_DLL_ST_CHGD_EN_MASK    (0x00080000)
#define PCIE_CFGDW_SFI_CTRL_CAP_CTRL_DPF_CONTROL_MASK       (0x00300000)
#define PCIE_CFGDW_SFI_CTRL_CAP_CTRL_HPS_SUPPRESS_MASK      (0x00400000)
#define PCIE_CFGDW_SFI_CTRL_CAP_CTRL_DRS_MASK               (0x00800000)
#define PCIE_CFGDW_SFI_CTRL_CAP_CTRL_DRS_SIGNAL_EN_MASK     (0x01000000)
#define PCIE_CFGDW_SFI_CTRL_CAP_CTRL_DRS_TRIGGER_MASK       (0x02000000)


/** PCIe Native PCIe Enclosure Management (NPEM) Capability */
#define PCIE_CFG_NPEM_CAP_OFFSET                            (0x04)  /* NPEM Capability */
#define PCIE_CFG_NPEM_CTRL_OFFSET                           (0x08)  /* NPEM Control */
#define PCIE_CFG_NPEM_STAT_OFFSET                           (0x0C)  /* NPEM Status */

/** NPEM commands shared by the various registers (command # = common reg bit position */
#define PCIE_CFG_NPEM_CMD_INITIATE_RESET                    1
#define PCIE_CFG_NPEM_CMD_OK                                2
#define PCIE_CFG_NPEM_CMD_LOCATE                            3
#define PCIE_CFG_NPEM_CMD_FAIL                              4
#define PCIE_CFG_NPEM_CMD_REBUILD                           5
#define PCIE_CFG_NPEM_CMD_PFA                               6
#define PCIE_CFG_NPEM_CMD_HOT_SPARE                         7
#define PCIE_CFG_NPEM_CMD_IN_CRIT_ARRAY                     8
#define PCIE_CFG_NPEM_CMD_IN_FAILED_ARRAY                   9
#define PCIE_CFG_NPEM_CMD_INV_DEV_TYPE                      10
#define PCIE_CFG_NPEM_CMD_DISABLED                          11

/** NPEM Capability register */
#define PCIE_CFG_NPEM_CAP_NPEM_CAPABLE_SHIFT                0            /* [0] NPEM capable */
#define PCIE_CFG_NPEM_CAP_NPEM_CAPABLE_MASK                 ((U32)1 << 0)
#define PCIE_CFG_NPEM_CAP_INITIATE_RESET_SHIFT              1            /* [1] Reset capable */
#define PCIE_CFG_NPEM_CAP_INITIATE_RESET_MASK               ((U32)1 << 1)
#define PCIE_CFG_NPEM_CAP_OK_SHIFT                          2            /* [2] OK capable */
#define PCIE_CFG_NPEM_CAP_OK_MASK                           ((U32)1 << 2)
#define PCIE_CFG_NPEM_CAP_LOCATE_SHIFT                      3            /* [3] Locate capable */
#define PCIE_CFG_NPEM_CAP_LOCATE_MASK                       ((U32)1 << 3)
#define PCIE_CFG_NPEM_CAP_FAIL_SHIFT                        4            /* [4] Fail capable */
#define PCIE_CFG_NPEM_CAP_FAIL_MASK                         ((U32)1 << 4)
#define PCIE_CFG_NPEM_CAP_REBUILD_SHIFT                     5            /* [5] Rebuild capable */
#define PCIE_CFG_NPEM_CAP_REBUILD_MASK                      ((U32)1 << 5)
#define PCIE_CFG_NPEM_CAP_PFA_SHIFT                         6            /* [6] PFA capable */
#define PCIE_CFG_NPEM_CAP_PFA_MASK                          ((U32)1 << 6)
#define PCIE_CFG_NPEM_CAP_HOT_SPARE_SHIFT                   7            /* [7] Hot Spare capable */
#define PCIE_CFG_NPEM_CAP_HOT_SPARE_MASK                    ((U32)1 << 7)
#define PCIE_CFG_NPEM_CAP_IN_CRIT_ARRAY_SHIFT               8            /* [8] In a Critical Array capable */
#define PCIE_CFG_NPEM_CAP_IN_CRIT_ARRAY_MASK                ((U32)1 << 8)
#define PCIE_CFG_NPEM_CAP_IN_FAILED_ARRAY_SHIFT             9            /* [9] In a Failed Array capable */
#define PCIE_CFG_NPEM_CAP_IN_FAILED_ARRAY_MASK              ((U32)1 << 9)
#define PCIE_CFG_NPEM_CAP_INV_DEV_TYPE_SHIFT                10           /* [10] Invalid Device Type capable */
#define PCIE_CFG_NPEM_CAP_INV_DEV_TYPE_MASK                 ((U32)1 << 10)
#define PCIE_CFG_NPEM_CAP_DISABLED_SHIFT                    11           /* [11] Disabled capable */
#define PCIE_CFG_NPEM_CAP_DISABLED_MASK                     ((U32)1 << 11)
#define PCIE_CFG_NPEM_CAP_ENCLOSURE_SPEC_MASK               (0xFF000000) /* [31:24] Enclosure-spec cap mask */

/** NPEM Control register */
#define PCIE_CFG_NPEM_CTRL_NPEM_ENABLE_SHIFT                 0            /* [0] NPEM enable */
#define PCIE_CFG_NPEM_CTRL_NPEM_ENABLE_MASK                  ((U32)1 << 0)
#define PCIE_CFG_NPEM_CTRL_INITIATE_RESET_SHIFT              1            /* [1] Initiate Reset */
#define PCIE_CFG_NPEM_CTRL_INITIATE_RESET_MASK               ((U32)1 << 1)
#define PCIE_CFG_NPEM_CTRL_OK_SHIFT                          2            /* [2] OK control */
#define PCIE_CFG_NPEM_CTRL_OK_MASK                           ((U32)1 << 2)
#define PCIE_CFG_NPEM_CTRL_LOCATE_SHIFT                      3            /* [3] Locate control */
#define PCIE_CFG_NPEM_CTRL_LOCATE_MASK                       ((U32)1 << 3)
#define PCIE_CFG_NPEM_CTRL_FAIL_SHIFT                        4            /* [4] Fail control */
#define PCIE_CFG_NPEM_CTRL_FAIL_MASK                         ((U32)1 << 4)
#define PCIE_CFG_NPEM_CTRL_REBUILD_SHIFT                     5            /* [5] Rebuild control */
#define PCIE_CFG_NPEM_CTRL_REBUILD_MASK                      ((U32)1 << 5)
#define PCIE_CFG_NPEM_CTRL_PFA_SHIFT                         6            /* [6] PFA control */
#define PCIE_CFG_NPEM_CTRL_PFA_MASK                          ((U32)1 << 6)
#define PCIE_CFG_NPEM_CTRL_HOT_SPARE_SHIFT                   7            /* [7] Hot Spare control */
#define PCIE_CFG_NPEM_CTRL_HOT_SPARE_MASK                    ((U32)1 << 7)
#define PCIE_CFG_NPEM_CTRL_IN_CRIT_ARRAY_SHIFT               8            /* [8] In a Critical Array control */
#define PCIE_CFG_NPEM_CTRL_IN_CRIT_ARRAY_MASK                ((U32)1 << 8)
#define PCIE_CFG_NPEM_CTRL_IN_FAILED_ARRAY_SHIFT             9            /* [9] In a Failed Array control */
#define PCIE_CFG_NPEM_CTRL_IN_FAILED_ARRAY_MASK              ((U32)1 << 9)
#define PCIE_CFG_NPEM_CTRL_INV_DEV_TYPE_SHIFT                10           /* [10] Inavlid Device Type control */
#define PCIE_CFG_NPEM_CTRL_INV_DEV_TYPE_MASK                 ((U32)1 << 10)
#define PCIE_CFG_NPEM_CTRL_DISABLED_SHIFT                    11           /* [11] Disabled control */
#define PCIE_CFG_NPEM_CTRL_DISABLED_MASK                     ((U32)1 << 11)
#define PCIE_CFG_NPEM_CTRL_ENCLOSURE_SPEC_MASK               (0xFF000000) /* [31:24] Enclosure-spec control mask */

/** NPEM Status register */
#define PCIE_CFG_NPEM_STAT_CMD_COMPLETED_SHIFT               0            /* [0] Command completed */
#define PCIE_CFG_NPEM_STAT_CMD_COMPLETED_MASK                ((U32)1 << 0)
#define PCIE_CFG_NPEM_STAT_ENCLOSURE_SPEC_MASK               (0xFF000000) /* [31:24] Enclosure-spec status mask */


/** PCI Express Message Codes */
#define PCIE_MSG_CODE_UNLOCK                (0x00)  /* Unlock */
#define PCIE_MSG_CODE_INV_REQ_MSG           (0x01)  /* Invalidate Request Message (ATS) */
#define PCIE_MSG_CODE_INV_CMPL_MSG          (0x02)  /* Invalidate Completion Message (ATS) */
#define PCIE_MSG_CODE_PAGE_REQ_MSG          (0x04)  /* Page Request Message (ATS) */
#define PCIE_MSG_CODE_PRG_RESP_MSG          (0x05)  /* PRG Response Message (ATS) */
#define PCIE_MSG_CODE_LTR_MSG               (0x10)  /* Latency Tolerance Reporting (LTR) Message */
#define PCIE_MSG_CODE_OBFF_MSG              (0x12)  /* Optimized Buffer Flush/Fill (OBFF) Message */
#define PCIE_MSG_CODE_PM_ACTIVE_STATE_NAK   (0x14)  /* PM_Active_State_Nak */
#define PCIE_MSG_CODE_PM_PME                (0x18)  /* PM_PME */
#define PCIE_MSG_CODE_PME_TURN_OFF          (0x19)  /* PM_Turn_Off */
#define PCIE_MSG_CODE_PME_TO_ACK            (0x1B)  /* PME_TO_Ack */
#define PCIE_MSG_CODE_ASSERT_INTA           (0x20)  /* Assert_INTA */
#define PCIE_MSG_CODE_ASSERT_INTB           (0x21)  /* Assert_INTB */
#define PCIE_MSG_CODE_ASSERT_INTC           (0x22)  /* Assert_INTC */
#define PCIE_MSG_CODE_ASSERT_INTD           (0x23)  /* Assert_INTD */
#define PCIE_MSG_CODE_DEASSERT_INTA         (0x24)  /* Deassert_INTA */
#define PCIE_MSG_CODE_DEASSERT_INTB         (0x25)  /* Deassert_INTB */
#define PCIE_MSG_CODE_DEASSERT_INTC         (0x26)  /* Deassert_INTC */
#define PCIE_MSG_CODE_DEASSERT_INTD         (0x27)  /* Deassert_INTD */
#define PCIE_MSG_CODE_ERR_COR               (0x30)  /* ERR_COR */
#define PCIE_MSG_CODE_ERR_NONFATAL          (0x31)  /* ERR_NONFATAL */
#define PCIE_MSG_CODE_ERR_FATAL             (0x33)  /* ERR_FATAL */
#define PCIE_MSG_CODE_SET_SLOT_PWR_LIMIT    (0x50)  /* Set_Slot_Power_Limit */
#define PCIE_MSG_CODE_VENDOR_TYPE_0         (0x7E)  /* Vendor_Defined Type 0 */
#define PCIE_MSG_CODE_VENDOR_TYPE_1         (0x7F)  /* Vendor_Defined Type 1 */

/** TLP header size */
#define PCIE_TLP_MSG_HDR_DW_COUNT           (4)

/** TLP header formats */
#define PCIE_TLP_FORMAT_3DW_NO_DATA         (0x0)
#define PCIE_TLP_FORMAT_4DW_NO_DATA         (0x1)
#define PCIE_TLP_FORMAT_3DW_DATA            (0x2)
#define PCIE_TLP_FORMAT_4DW_DATA            (0x3)
#define PCIE_TLP_FORMAT_TLP_PREFIX          (0x4)

/** TLP Prefix types */
#define PCIE_TLP_PFX_LOC_MRIOV              (0x00)  /* Local: MR-IOV */
#define PCIE_TLP_PFX_LOC_VEN_L0             (0x0E)  /* Local: Vendor-defined 0 */
#define PCIE_TLP_PFX_LOC_VEN_L1             (0x0F)  /* Local: Vendor-defined 1 */
#define PCIE_TLP_PFX_E2E_EXT_PTH            (0x10)  /* End-End: Extended TPH */
#define PCIE_TLP_PFX_E2E_PASID              (0x11)  /* End-End: PASID */
#define PCIE_TLP_PFX_E2E_VEN_E0             (0x1E)  /* End-End: Vendor-defined 0 */
#define PCIE_TLP_PFX_E2E_VEN_E1             (0x1F)  /* End-End: Vendor-defined 1 */

/** Macros to get TLP fields from header DW0 */
#define PCIE_TLP_DW_HDR_FORMAT_GET(dw0)     (((dw0) >> 29) & 0x7)  /* [31:29] Format */
#define PCIE_TLP_DW_HDR_TYPE_GET(dw0)       (((dw0) >> 24) & 0x1F) /* [28:24] Type */
#define PCIE_TLP_DW_HDR_TC_GET(dw0)         (((dw0) >> 20) & 0x7)  /* [22:20] Traffic Class */
#define PCIE_TLP_DW_HDR_AT_GET(dw0)         (((dw0) >> 10) & 0x3)  /* [11:10] Address Translation */
#define PCIE_TLP_DW_HDR_PYLD_DW_GET(dw0)    (((dw0) >> 0) & 0x3FF) /*   [9:0] Payload length in DW */
#define PCIE_TLP_DW_HDR_ATTR_GET(dw0)       ((((dw0) >> 16) & 0x4) | \
                                             (((dw0) >> 12) & 0x3)) /* [18,13:12] Attributes */

/** Convert payload DW to bytes */
#define PCIE_TLP_DW_HDR_PYLD_BYTES_GET(dw0) DWORDS_TO_BYTES( PCIE_TLP_DW_HDR_PYLD_DW_GET( (dw0) ))

/** TLP header flags */
#define PCIE_TLP_DW_HDR_FLAG_EP_MASK        ((U32)1 << 14)  /* [14]: Error poisoned (EP) */
#define PCIE_TLP_DW_HDR_FLAG_DIGEST_MASK    ((U32)1 << 15)  /* [15]: Digest (ECRC) present */
#define PCIE_TLP_DW_HDR_FLAG_TPH_MASK       ((U32)1 << 16)  /* [16]: TLP Processing Hint (TPH) present */
#define PCIE_TLP_DW_HDR_FLAG_LN_MASK        ((U32)1 << 17)  /* [17]: Lightweight Notification */

/** TLP 10-bit tag ([9:0]) in 2 DW ([9]:DW0[23] [8]:DW0[19] [7:0]:DW1/DW2[15:8]) */
#define PCIE_TLP_DW_HDR_TAG_GET(dw0, dw1_2) ( (((dw1_2) >> 8) & 0xFF) | \
                                              (((dw0) >> (19 - 8)) & 0x100) | \
                                              (((dw0) >> (23 - 9)) & 0x200) )

/** Macro to set upper bits [9:8] of 10-bit tag in DW0[23,19] respectively. Final DW returned. */
#define PCIE_TLP_DW_HDR_TAG_HIGH_SET_GET_DW(dw0, tag) \
                                            ( ((dw0) & 0xFF77FFFF) | \
                                              (((U32)(tag) & 0x100) << (19 - 8)) | \
                                              (((U32)(tag) & 0x200) << (23 - 9)) )

/** Macro to set lower bits [7:0] of 10-bit tag in DW1/DW2[15:8] respectively. Final DW returned. */
#define PCIE_TLP_DW_HDR_TAG_LOW_SET_GET_DW(dw1_2, tag) \
                                            ( ((dw1_2) & 0xFFFF00FF) | \
                                              (((U32)(tag) & 0xFF) << 8) )

/** TLP ReqID in DW1 or DW2 [31:16] */
#define PCIE_TLP_DW_HDR_REQID_GET(dw)       (((dw) >> 16) & 0xFFFF)
#define PCIE_TLP_DW_HDR_REQID_SET_GET(dw, rid) \
                                            ( ((dw) & 0x0000FFFF) | \
                                              ((U32)(rid) << 16) )

/** TLP ECS Coding in DW3 */
#define PCIE_TLP_TYPE_MSG_ECS_SIG_SFW_MASK  ((U32)1 << 29)

/** TLP types (includes format & type fields) */
#define PCIE_TLP_TYPE_MEM_RD_32             (0x00)
#define PCIE_TLP_TYPE_MEM_RD_64             (0x20)
#define PCIE_TLP_TYPE_MEM_RD_LOCKED_32      (0x01)
#define PCIE_TLP_TYPE_MEM_RD_LOCKED_64      (0x21)
#define PCIE_TLP_TYPE_MEM_WR_32             (0x40)
#define PCIE_TLP_TYPE_MEM_WR_64             (0x60)
#define PCIE_TLP_TYPE_IO_RD                 (0x02)
#define PCIE_TLP_TYPE_IO_WR                 (0x42)
#define PCIE_TLP_TYPE_CFG_RD_TYPE0          (0x04)
#define PCIE_TLP_TYPE_CFG_WR_TYPE0          (0x44)
#define PCIE_TLP_TYPE_CFG_RD_TYPE1          (0x05)
#define PCIE_TLP_TYPE_CFG_WR_TYPE1          (0x45)
#define PCIE_TLP_TYPE_MSG_TO_ROOT           (0x30)
#define PCIE_TLP_TYPE_MSG_TO_ADDR           (0x31)
#define PCIE_TLP_TYPE_MSG_TO_ID             (0x32)
#define PCIE_TLP_TYPE_MSG_BCST_FRM_ROOT     (0x33)
#define PCIE_TLP_TYPE_MSG_LOCAL             (0x34)
#define PCIE_TLP_TYPE_MSG_GTHR_TO_ROOT      (0x35)
#define PCIE_TLP_TYPE_MSGD_TO_ROOT          (0x70)
#define PCIE_TLP_TYPE_MSGD_TO_ADDR          (0x71)
#define PCIE_TLP_TYPE_MSGD_TO_ID            (0x72)
#define PCIE_TLP_TYPE_MSGD_BCST_FRM_ROOT    (0x73)
#define PCIE_TLP_TYPE_MSGD_LOCAL            (0x74)
#define PCIE_TLP_TYPE_MSGD_GTHR_TO_ROOT     (0x75)
#define PCIE_TLP_TYPE_CPL                   (0x0A)
#define PCIE_TLP_TYPE_CPL_WITH_DATA         (0x4A)
#define PCIE_TLP_TYPE_CPL_LOCKED            (0x0B)
#define PCIE_TLP_TYPE_CPL_LOCKED_WITH_DATA  (0x4B)
#define PCIE_TLP_TYPE_FETCHADD_32           (0x4C)
#define PCIE_TLP_TYPE_FETCHADD_64           (0x6C)
#define PCIE_TLP_TYPE_SWAP_32               (0x4D)
#define PCIE_TLP_TYPE_SWAP_64               (0x6D)
#define PCIE_TLP_TYPE_CAS_32                (0x4E)
#define PCIE_TLP_TYPE_CAS_64                (0x6E)


/** DMTF VDM Vendor ID */
#define PCIE_DMTF_VDM_VENDORID              (0x1AB4)

/** For PCIe Message TLPs, routing is specified in lower 3-bits of Type field (r[2:0]) */
#define PCIE_TLP_TYPE_MSG_ROUTING_MASK      (0x07)  /* r[2:0] determine routing mechanism. See PCIe 3.0 sec 2.2.8 p84-85 */
#define PCIE_TLP_TYPE_MSG_ROUTE_TO_RC       (0x00)  /* Route to Root Complex */
#define PCIE_TLP_TYPE_MSG_ROUTE_BY_ADDR     (0x01)  /* Route by Address */
#define PCIE_TLP_TYPE_MSG_ROUTE_BY_ID       (0x02)  /* Route by ID (ID in DW2[31:16]) */
#define PCIE_TLP_TYPE_MSG_ROUTE_BC_FROM_RC  (0x03)  /* Broadcast from Root Complex */
#define PCIE_TLP_TYPE_MSG_ROUTE_LOCAL       (0x04)  /* Local - Terminate at receiver */
#define PCIE_TLP_TYPE_MSG_ROUTE_GATHER_RC   (0x05)  /* Gather & route to Root Complex */

/** Address translation */
#define PCIE_TLP_AT_UNTRANSLATED            (0x0)
#define PCIE_TLP_AT_TRANSLATION_REQ         (0x1)
#define PCIE_TLP_AT_TRANSLATED              (0x2)
#define PCIE_TLP_AT_RESERVED                (0x3)

/** Completion TLP status */
#define PCIE_TLP_CPL_STAT_SUCCESS           (0x0)  /* Success (SC) */
#define PCIE_TLP_CPL_STAT_UR                (0x1)  /* Unsupported Request (UR) */
#define PCIE_TLP_CPL_STAT_CRS               (0x2)  /* Configuration Request Retry Status (CRS) */
#define PCIE_TLP_CPL_STAT_CA                (0x4)  /* Completer Abort (CA) */

/** RequesterID to BDF macros */
#define PCIE_TLP_RID_TO_BUS(RID)            ((U8)((RID) >> 8) & 0xFF)
#define PCIE_TLP_RID_TO_DEVICE(RID)         ((U8)((RID) >> 3) & 0x1F)
#define PCIE_TLP_RID_TO_FUNCTION(RID)       ((U8)((RID) >> 0) & 0x7)
#define PCIE_TLP_BDF_TO_RID(Bus,Dev,Fn)     ((((U16)(Bus) & 0xFF) << 8) | \
                                                  (((Dev) & 0x1F) << 3) | \
                                                  (((Fn)  & 0x7)  << 0))

/** PCI configuration types */
#define PCIE_TLP_CFG_TYPE_0                 (0x0)
#define PCIE_TLP_CFG_TYPE_1                 (0x1)

/** LTR latency structure */


#define PCIE_LATENCY_SCALE_1NS              (000)
#define PCIE_LATENCY_SCALE_32NS             (001)
#define PCIE_LATENCY_SCALE_1024NS           (010)
#define PCIE_LATENCY_SCALE_32768NS          (011)
#define PCIE_LATENCY_SCALE_1048576NS        (100)
#define PCIE_LATENCY_SCALE_33554432NS       (101)
typedef struct _PCI_MSG_LTR_VALUE
{
    union
    {
        struct
        {
            U32 NoSnoopLatency :10;  /* [Bytes 0:1 bit 9:0] No Snoop latency Value */
            U32 NoSnoopScale   :3;   /* [Byte  1 bit 12:10] No Snoop scale Value */
            U32 Reserved1      :2;   /* [Byte  1 bit 13:14] Reserved */
            U32 NoSnoopReq     :1;   /* [Byte  1 bit 15] No Snoop requirement */
            U32 SnoopLatency   :10;  /* [Bytes 2:3 bit 25:16] Snoop latency Value */
            U32 SnoopScale     :3;   /* [Byte  3 bit 28:26] Snoop scale Value */
            U32 Reserved2      :2;   /* [Byte  3 bit 13:14] Reserved */
            U32 SnoopReq       :1;   /* [Byte  3 bit 31] Snoop requirement */
        }Bits;
        U32 Dword;
        U16 Word[2];
        U8  Byte[4];
    }u;
} PCI_MSG_LTR_VALUE, *PTR_PCI_MSG_LTR_VALUE;

/*
 * WARNING - Do not use this structures until Endianess is fixed for overlay
 *           When these structures are used to overlay over a TLP Buffer,
 *           endian issues were discovered.
 */
#if 0
typedef struct _PCI_TLP_MSG_HDR
{
    U32 Fmt           : 3;  /* [Byte 0, bit 7:5] Format field, defining header length/data */
    U32 Type          : 5;  /* [Byte 0, bit 4:0] Type field */
    U32 Reserved0     : 1;  /* [Byte 1, bit 7] Reserved */
    U32 Tc            : 3;  /* [Byte 1, bit 6:4] Traffic Class */
    U32 Reserved1     : 1;  /* [Byte 1, bit 3] Reserved */
    U32 AttrHigh      : 1;  /* [Byte 1, bit 2] High bit (bit 2) of Attributes */
    U32 Ln            : 1;  /* [Byte 1, bit 1] LN Read/Write/Completion */
    U32 Th            : 1;  /* [Byte 1, bit 0] TLP Processing Hints */
    U32 Td            : 1;  /* [Byte 2, bit 7] TLP Digest presence */
    U32 Ep            : 1;  /* [Byte 2, bit 6] TLP Poisoned indicator */
    U32 AttrLow       : 2;  /* [Byte 2, bit 5:4] Low bits (bits 1:0) of Attributes */
    U32 At            : 2;  /* [Byte 2, bit 3:2] Address Type */
    U32 Length        :10;  /* [Bytes 3:4] Length of payload in dwords */
    U16 RequesterID;        /* The BDF (in routing ID format) the PCIe message is from */
    U8  Tag;                /* The PCIe tag of the request */
    U8  MsgCode;            /* The PCIe message code identifying the type of message */
    U32 Reserved2;          /* The 3rd 32-bit word */
    U32 Reserved3;          /* The 4th 32-bit word */
} PCI_TLP_MSG_HDR, *PTR_PCI_TLP_MSG_HDR;

typedef struct _PCI_TLP_CFG_HDR
{
    U32 Fmt           : 3;  /* [Byte 0, bit 7:5] Format field, defining header length/data */
    U32 Type          : 5;  /* [Byte 0, bit 4:0] Type field */
    U32 Reserved0     : 1;  /* [Byte 1, bit 7] Reserved */
    U32 Tc            : 3;  /* [Byte 1, bit 6:4] Traffic Class */
    U32 Reserved1     : 1;  /* [Byte 1, bit 3] Reserved */
    U32 AttrHigh      : 1;  /* [Byte 1, bit 2] High bit (bit 2) of Attributes */
    U32 Ln            : 1;  /* [Byte 1, bit 1] LN Read/Write/Completion */
    U32 Th            : 1;  /* [Byte 1, bit 0] TLP Processing Hints */
    U32 Td            : 1;  /* [Byte 2, bit 7] TLP Digest presence */
    U32 Ep            : 1;  /* [Byte 2, bit 6] TLP Poisoned indicator */
    U32 AttrLow       : 2;  /* [Byte 2, bit 5:4] Low bits (bits 1:0) of Attributes */
    U32 At            : 2;  /* [Byte 2, bit 3:2] Address Type */
    U32 Length        :10;  /* [Bytes 3:4] Length of payload in dwords */
    U16 RequesterID;        /* The BDF (in routing ID format) the PCIe message is from */
    U8  Tag;                /* The PCIe tag of the request */
    U8  LastFirstDW;        /* The LastDW and FirstDW fields */
    U16 BDF;                /* The Bus/Device/Function number the Configuration Request goes to */
    U8  ExtRegNumber;       /* Lower 4 bits are the Extended Register Number */
    U8  RegNumber;          /* Upper 6 bits are the Register Number */
} PCI_TLP_CFG_HDR, *PTR_PCI_TLP_CFG_HDR;

typedef struct _PCI_TLP_CMPLT_HDR
{
    U32 Fmt           : 3;  /* [Byte 0, bit 7:5] Format field, defining header length/data */
    U32 Type          : 5;  /* [Byte 0, bit 4:0] Type field */
    U32 Reserved0     : 1;  /* [Byte 1, bit 7] Reserved */
    U32 Tc            : 3;  /* [Byte 1, bit 6:4] Traffic Class */
    U32 Reserved1     : 1;  /* [Byte 1, bit 3] Reserved */
    U32 AttrHigh      : 1;  /* [Byte 1, bit 2] High bit (bit 2) of Attributes */
    U32 Ln            : 1;  /* [Byte 1, bit 1] LN Read/Write/Completion */
    U32 Th            : 1;  /* [Byte 1, bit 0] TLP Processing Hints */
    U32 Td            : 1;  /* [Byte 2, bit 7] TLP Digest presence */
    U32 Ep            : 1;  /* [Byte 2, bit 6] TLP Poisoned indicator */
    U32 AttrLow       : 2;  /* [Byte 2, bit 5:4] Low bits (bits 1:0) of Attributes */
    U32 At            : 2;  /* [Byte 2, bit 3:2] Address Type */
    U32 Length        :10;  /* [Bytes 3:4] Length of payload in dwords */
    U16 CompleterID;        /* The BDF (in routing ID format) the Completion is from */
    U8  CmplStatBcmByteCnt; /* The Completion Status, BCM, and ByteCount[8:11] fields */
    U8  ByteCount;          /* The ByteCount[0:7] field */
    U16 RequesterID;        /* The BDF (in routing ID format) the Configuration Request came from */
    U8  Tag;                /* The Tag from the original request */
    U8  LowerAddr;          /* The lower 7 bits are the Lower Address of the original request */
} PCI_TLP_CMPLT_HDR, *PTR_PCI_TLP_CMPLT_HDR;
#endif /* WARNING: Do not use until endian issues are fixed */

#define PCIE_TLP_CMPLT_CMPLTSTATUS_BYTE_MASK            (0xE0)
#define PCIE_TLP_CMPLT_CMPLTSTATUS_BYTE_OFFSET          (5)

#define PCIE_TLP_CMPLT_CMPLTSTATUS_SUCCESSFUL           (0x0)
#define PCIE_TLP_CMPLT_CMPLTSTATUS_UNSUPP_REQ           (0x1)
#define PCIE_TLP_CMPLT_CMPLTSTATUS_CFG_REQ_RETRY_STATUS (0x2)
#define PCIE_TLP_CMPLT_CMPLTSTATUS_CMPLTER_ABORT        (0x4)

#if !defined(__LANGUAGE_ASM__)

typedef union _PCI_CFG_HDR
{
    PCI_CFG_HEADER_GENERIC    CfgHdrGeneric;       /* PCI Configuration Header (Common) */
    PCI_CFG_HEADER_BRIDGE     CfgHdrBridge;        /* PCI Configuration Header (Bridge/Switch) */
    PCI_CFG_HEADER_FUNCTION   CfgHdrFunction;      /* PCI Configuration Header (Endpoint) */
} PCI_CFG_HDR, *PTR_PCI_CFG_HDR;

typedef union _PCI_CFG_U32
{
    PCI_CFG_REG_VID_DID                     VidDid;
    PCI_CFG_REG_COMMAND_STATUS              CmdStat;
    PCI_CFG_REG_REVID_CLASSCODE             ClassCode;
    PCI_CFG_REG_HEADER_TYPE                 HeaderType;
    PCI_CFG_REG_CAP_POINTER                 CapPointer;
    PCI_CFG_REG_CAP_LIST                    CapList;
    PCI_CFG_REG_INT_LINE_PIN                IntLinePin;
    PCI_CFG_REG_SSVID_SSDID                 SsvidSsdid;
    PCI_CFG_REG_INT_LINE_PIN_TYPE0          Type0IntLinePin;
    PCI_CFG_REG_BUS_NUMS                    BusNums;
    PCI_CFG_REG_IO_BASELIMIT_SEC_STATUS     IoBaseLimit;
    PCI_CFG_REG_MEMBASE_MEMLIMIT            MemBaseLimit;
    PCI_CFG_REG_PREF_MEMBASE_MEMLIMIT       PrefMemBaseLimit;
    PCI_CFG_REG_IOBASE_UPPER_IOLIMIT_UPPER  IoBaseLimitUpper;
    PCI_CFG_REG_INT_AND_BRIDGE_CONTROL      Type1IntBridgeCtrl;
    PCIE_CFG_REG_EXTCAP_LIST                ExtCapList;
    PCIE_CFG_ARI_CAP_CTRL                   AriCapCtrl;
    PCIE_CFG_SRIOV_CTRL_STAT                SriovCtrlStat;
    PCIE_CFG_SRIOV_INITVF_TOTVF             SriovInitTotVF;
    PCIE_CFG_SRIOV_NUMVFS_FUNC_DEP          SriovNumVFs;
    PCIE_CFG_SRIOV_FIRSTOFF_VFSTRIDE        SriovFirstOff;
    PCIE_CFG_SRIOV_VFDEVID                  SriovVFdevId;
    U32                                     Word;
} PCI_CFG_U32;

/** Expansion ROM header */
typedef struct _PCI_EXP_ROM_HDR
{
    U16 Signature;              /* 00h Valid = AA55h */
    U8  Reserved_02h_17h[22];   /* 02h-17h - Reserved for processor-specific */
    U16 PciDataStructPtr;       /* 18h - PCI data struct pointer */
} PCI_EXP_ROM_HDR, *PTR_PCI_EXP_ROM_HDR;

/** Expansion ROM header signature */
#define PCI_EROM_HDR_SIGNATURE          0xAA55

/** Expansion ROM PCI data structure v2.x */
typedef struct _PCI_EXP_ROM_DATA_STRUCT_V2
{
    U32 Signature;              /* 00h Valid = 'PCIR' */
    U16 VendorID;               /* 04h */
    U16 DeviceID;               /* 06h */
    U16 Reserved_08;            /* 08h */
    U16 StructLength;           /* 0Ah */
    U8  StructRevision;         /* 0Ch */
    U8  ClassCode[3];           /* 0Dh */
    U16 ImageLength;            /* 10h */
    U16 VendorRevision;         /* 12h */
    U8  CodeType;               /* 14h */
    U8  LastImageIndicator;     /* 15h */
    U16 Reserved_16h;           /* 16h */
} PCI_EXP_ROM_DATA_STRUCT_V2, *PTR_PCI_EXP_ROM_DATA_STRUCT_V2;

/* Expansion ROM PCI data structure v3.x */
typedef struct _PCI_EXP_ROM_DATA_STRUCT_V3
{
    U32 Signature;              /* 00h Valid = 'PCIR' */
    U16 VendorID;               /* 04h */
    U16 DeviceID;               /* 06h */
    U16 DeviceListPtr;          /* 08h */
    U16 StructLength;           /* 0Ah */
    U8  StructRevision;         /* 0Ch */
    U8  ClassCode[3];           /* 0Dh */
    U16 ImageLength;            /* 10h */
    U16 VendorRevision;         /* 12h */
    U8  CodeType;               /* 14h */
    U8  LastImageIndicator;     /* 15h */
    U16 MaxRuntimeImageLength;  /* 16h */
    U16 CfgUtilityCodeHdrPtr;   /* 18h */
    U16 DmtfClpEntryPointPtr;   /* 1Ah */
} PCI_EXP_ROM_DATA_STRUCT_V3, *PTR_PCI_EXP_ROM_DATA_STRUCT_V3;

/** Expansion ROM PCI data structure signature */
#define PCI_EXP_ROM_DATA_STRUCT_SIG     0x52494350  /* 'PCIR' */

/** Expansion ROM image code types */
#define PCI_EXP_ROM_CODE_TYPE_X86       0   /* x86, PC-AT compatible */
#define PCI_EXP_ROM_CODE_TYPE_OPEN_FW   1   /* PCI Open FW standard */
#define PCI_EXP_ROM_CODE_TYPE_HP_PA     2   /* Helett-Packard PA RISC */
#define PCI_EXP_ROM_CODE_TYPE_UEFI      3   /* EFI/UEFI */

/** Expansion ROM flag to denote last image in Indicator field */
#define PCI_EXP_ROM_LAST_IMAGE_FLAG     (1 << 7)

#endif /* #if  !defined(__LANGUAGE_ASM__) */


#endif /* #ifndef __PCI_H_INCLUDED */
