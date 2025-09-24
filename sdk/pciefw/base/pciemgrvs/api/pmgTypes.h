/***************************************************************************
 *                                                                         *
 *  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  pmgTypes.h
 *          Title:  PCIe Manager type definitions include file
 *     Programmer:  Sam Abu-Nassar
 *  Creation Date:  March 28, 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  10/01/24  SYI  DCSG01807996: CSET DCSG01785412: Added IDTRAP_EMPTY_PRIMARY macro
 *  09/25/24  SH   DCSG01802583: Migrated tagsbtimeout related definition from pmgDefs.h
 *  09/10/24  MG   DCSG01765244: Defined pmg struct as a parameter for task scheduler
 *  09/16/24  HN   DCSG01785412: Defined a value for IDTRAP_EMPTY_PRIMARY_TABLE_ENTRY
 *  09/06/24  ASV  DCSG01766230: Added error codes for M2M header validations
 *  09/09/24  VPK  DCSG01751759: Added field MptPfHostPortNum in structures PMG_SWITCH_PROP
 *                               and PMG_CFG_PAGE_GLOBAL_OPT
 *  08/28/24  KB   DCSG01751754: Add bit fields inside "Flags" field of vDSP
 *                               and pDSP mapping configuration page
 *  08/27/24  SYI  DCSG01768328: Add flags definition for skip address enumeration
 *  08/22/24  KD   DCSG01721782: Expanded the access bits for SMAPI commands
 *  08/13/24  SYI  DCSG01730411: Move PMG_ENUM_MODE enum to pmgDefs.h
 *  08/08/24  SR   DCSG01722819: Add XML host flag PMG_HOST_PORT_FLAG2_EN_L1_SUBSTATES_LTR to
 *                               control L1 substates and LTR feature.
 *  08/08/24  MG   DCSG01743826: Updated G2H and H2g structs to be dword aligned
 *  08/06/24  SYI  DCSG01771968: CSET DCSG01757168: Add enumeration mode enum
 *  08/02/24  SH   DCSG01770444: Replaced non breaking space character with regular space
 *  08/02/24  SH   DCSG01770431: Replaced non breaking space character to regular space character
 *  08/01/24  SH   DCSG01765552: Added station config structure for per station timeout support
 *  08/01/24  SYI  DCSG01770020: Revert DCSG01704664 coredump on error feature
 *  07/22/24  SYI  DCSG01757168: Add enumeration mode enum
 *  07/10/24  MG   DCSG01756521: Added enum for switch InstanceId method
 *  06/24/24  HN   DCSG01704664: Added more ENUMs for CoredumpOnError Errors
 *  06/21/24  MG   DCSG01743717: GlobalSmApiCmdEnabled is now 4 DWORDS
 *  06/13/24  GH   DCSG01728505: Add enum PMG_COUNTER_TYPE
 *  06/13/24  MG   DCSG01635973: Added structures for querying H2G and G2H entries
 *  05/21/24  RS   DCSG01723815: CSET DCSG01701437: Add host synthetic flag2 to
 *                               enable SFI capability
 *  05/13/24  SS   DCSG01705416: Add smapi module creation related changes
 *  05/16/24  SYI  DCSG01609958: Add PMG defines for hot plug failure entries
 *  04/16/24  KD   DCSG01687452: CSET DCSG01683348: Added PCIe host synthetic
 *                               flags2 define PMG_HOST_PORT_FLAG2_EN_MCTP_PCIE_VDM_FWD
 *  03/11/24  SS   DCSG01634770: Add support for OEM family Id check control flag
 *  03/12/24  VP   DCSG01673563: Add new PCIe switch flag bit 8 to support
 *                               Tag SB timeout values up to 25s
 *  03/12/24  SYI  DCSG01673522: Add TIMEOUT_HW_CMPL for hardware completion timeout
 *  02/20/24  SYI  DCSG01654171: Add fields in PMG structure to support OEM configured
 *                               SystemPageSize and NonPfRb Capability Max
 *  10/21/23  GH   DCSG01560486: Change fields in PMG_GENERIC_PERF_COUNTERS to UL64 type
 *  10/09/23  KB   DCSG01580475: Add TLP FIFO details structure
 *  07/24/23  SYI  DCSG01533873: Add PCIe Disable Resizable Bar flag to SW Prop2
 *  07/17/23  GS   DCSG01491636: Add support to enable/disable NPEM capability per host
 *                               through xml
 *  06/27/23  RS   DCSG01488334: Rename 'Use HW val' flag to 'Use HW Hot-Plug fields'
 *  05/05/23  ASV  DCSG01448955: API support for LTSSM, HW Eye, PRBS
 *  04/26/23  GH   DCSG01453928: Define delay granularity bit3 of PMG_SW_PROP_FLAGS2
 *  04/24/23  SYI  DCSG01465652: Remove Atlas1 fabric page structure
 *  02/10/23  LT   DCSG01314161: Add PMG_CFG_PAGE_VDSP_PDSP_MAPPING structure
 *  02/03/23  SYI  DCSG01420689: Add fields for Oem supplied host SSID/SSVID
 *  11/02/22  SYI  DCSG01352580: Add PMG_CFG_PAGE_SM_API_ACCESS structure
 *  10/24/22  VP   DCSG01335431: Add defines for the maximum supported MPT, GDMA EPs in LLC
 *  10/12/22  GH   DCSG01335517: CSET DCSG01327025: Rename PMG_EP_AER_REG_LEN & PMG_EP_BAR_MAX_LEN
 *                               to xxx_COUNT
 *  04/11/22  MS   DCSG01132838: CSET DCSG01113388: Add flag to track the
 *                               ongoing DS release operation
 *  04/04/22  RS   DCSG01113389: CSET DCSG00970733: Reuse the U8 reserved field
 *                               as HpInsertProbeDelayMS
 *  02/14/22  SAN  DCSG01113139: CSET DCSG00310787: Add port clock in PCIe port
 *                               options config page
 *  02/11/22  SYI  DCSG01139519: CSET DCSG01089971: Modify Global option page and
 *                               option page and expand fabric XSD before GCA
 *  02/10/22  SYI  DCSG01113340: CSET DCSG00969149: Add DLUT register ID for
 *                               DLUT dump in coredump and CLI
 *  02/02/22  GH   DCSG01113346: (CSET) Added PMG_ADDR_TRAP_INFO and PMG_ID_TRAP_INFO
 *  01/11/22  SAN  DCSG00987099: Add PCIe link state change struct type
 *  01/06/22  AKH  DCSG01111304: Add PMG_EP_DEV_PROP and PMG_MODE_TYPE
 *  11/11/21  SR   DCSG01051830: Add SwPropFlags2 additional SW operating flags
 *  09/06/21  SS   DCSG01001707: Atlas2- Add GDMA Ram error counter enum entries
 *  08/18/21  SS   DCSG00922715: Atlas2- Update comments for error counter enum definition
 *  08/09/21  SYI  DCSG01012195: Add fabric port property flag
 *  08/03/21  KB   DCSG00946465: Define callback type for PMG to call when MPT bus changes
 *  06/11/21  MC   DCSG00983362: Add PMG_GDMA_EP_MAX_COUNT macro
 *  05/28/21  VP   DCSG00966203: Update due to PMG_SW_MODE_BASE_WITH_FW ->
 *                               PMG_SW_MODE_BASE rename
 *  05/26/21  SAN  DCSG00969156: Add Non-RLUT mode flag in PCIe global switch config page
 *  04/24/21  VP   DCSG00971592: Remove Reserved02 in Global Opt page for Atlas1 compat
 *  04/16/21  DC   DCSG00815508: Add domain bitmap macros and fabric data structures
 *  03/23/21  KB   DCSG00930006: Add new operating mode PMG_SW_MODE_BASE_WITH_FW as per CCR EDS
 *  02/25/21  PT   DCSG00318983: Assign explicit values to enum definitions
 *  09/01/20  AKH  DCSG00318897: Update PCIe Manager type definitions as per Atlas2 spec
 *  07/16/20  SAN  DCSG00294146: Fix potential incorrect size in PMG_PORT_MASK_xx macros
 *  04/15/20  SAN  DCSG00143991: Add new switch flag to disable HICUP messaging
 *  03/26/20  SAN  DCSG00120463: Add new host flag to use HW values in synthetic
 *  12/08/19  SAN  PEXSW-1144: Add defs for some common station configs
 *  11/05/19  SAN  PEXSW-1488: Add flag to disable 2 x1 ports
 *  10/24/19  SAN  PEXSW-1479: Add WORKING flag for EPs & ABORT status
 *  10/02/19  SAN  PEXSW-1442: Add FW_FORCE_LINK_DOWN port flag
 *  09/17/19  SAN  PEXSW-683: Add support for 2 x1 ports
 *  09/11/19  SAN  PEXSW-1406: Add I/O device-specific flags
 *  08/19/19  SAN  PEXSW-1050: Support VMD LED control host option
 *  08/16/19  SAN  PEXSW-1376: Add pre-PCI enumeration delay option
 *  08/16/19  MS   PEXSW-819: Add OEM Subsystem ID support
 *  08/08/19  PU   PEXSW-1364: Added host flag to disable super host management
 *  08/08/19  SAN  PEXSW-1374: Add PMG_BITMASK_AND macro
 *  07/30/19  SAN  PEXSW-1227: Add port clock mode in port prop
 *  07/23/19  SAN  PEXSW-1331: Add station mask field to note enabled stations
 *  06/27/19  SAN  PEXSW-1279: Add chip revision definitions
 *  06/13/19  SH   PEXSW-631: Added host flag to limit MPS to 128B
 *  05/31/19  SAN  PEXSW-1232: Set station count to 1 for emulation platforms
 *  05/18/19  SAN  PEXSW-100: Add station-specific flags & revise structs
 *  05/10/19  PU   PEXSW-591: Add BITMASK macro for an OR operation
 *  04/24/19  PU   PEXSW-682: Add new types for Switch properties
 *  04/26/19  SAN  PEXSW-1116: Add RETRY status
 *  04/23/19  SAN  PEXSW-1111: Add new PCI config CTO config page option
 *  03/25/19  SAN  PEXSW-674: Add new I/O resource reservations to config pages
 *  03/21/19  SAN  PEXSW-1009: Add host flag to force 64b BARs as prefetchable
 *  01/24/19  SAN  PEXSW-891: Update BITMASK macro params due to compile warn
 *  01/15/19  PU   PEXSW-713: Remove MCPU Types and structures
 *                            (Moved to pmgMcpuMsgTypes.h and smApiDefs.h)
 *  01/16/19  SAN  PEXSW-844: Update PMG_PORT_MASK_xx to use PMG_BITMASK_xx
 *  01/14/19  SAN  PEXSW-826: Update config page structs for new 2^x exponent
 *  12/07/18  PU   PEXSW-750: Added New PMG_STATUS Code for Invalid Size
 *  11/24/18  SAN  PEXSW-109: Add flag for new 1:1 host mode option
 *  11/16/18  PU   PEXSW-712: Added Transport Handle to PMG_MCPU_MSG for HAM
 *  11/08/18  SAN  PEXSW-696: Add PMG_BITMASK_GET_SET_COUNT() macro
 *  09/12/18  SAN  PEXSW-381: Remove MPT count & add multi-GDMA flag
 *  09/06/18  PU   PEXSW-471: Add TWC per-host Peer GID Fields.
 *  03/16/18  SAN  SCGCQ01325607: Add per-host option for TWC BAR 2/3 size
 *  01/30/18  KAM  SCGCQ01576122: Updates for MCPU messaging model.
 *  12/18/17  KAM  SCGCQ01232381: Added support for MCPU messaging and basic
 *                                fabric port ID exchange with peer.
 *  11/02/17  SS   SCGCQ01049487: Added support for error counters
 *  11/05/17  SAN  SCGCQ01258258: Add host-specific flag for 2 synth switch levels
 *  09/10/17  SAN  SCGCQ01090932: Increase chassis slot number from 8b->16b
 *  08/20/17  SAN  SCGCQ01255892: Add macros to support arbitrary size bitmasks
 *  08/06/17  SAN  SCGCQ01073049: Add DS reserved resource group to host prop
 *  06/22/17  BP   SCGCQ01289013: Add PCIE_MPT_PROP
 *  05/22/17  SAN  SCGCQ01349996: Move PMG_MPT_EP_MAX_COUNT from pmgDefs.h
 *  03/09/17  SAN  SCGCQ01261251: Re-define PMG_MAX_PORT from a new HAL definition
 *  03/03/17  SAN  SCGCQ01289029: Update due to recent CCR register changes
 *  02/21/17  SAN  SCGCQ01073035: Add synthetic PCIe serial number in host prop
 *  02/14/17  JM   SCGCQ01276361: Fix merge issues.
 *  02/09/17  JM   SCGCQ01274377: Removed DS LED num from DS port prop & config
 *                                page options due to removal of InFrame Mux.
 *  02/08/17  BP   SCGCQ01208481: Added PMG_PORT_MASK_SET_ALL
 *  01/17/17  SAN  SCGCQ01232293: Add host port-specific flag definitions
 *  11/07/16  BP   SCGCQ01205045: Removed unused switch mode enumerations
 *  10/28/16  BP   SCGCQ01205038: Added OperatingMode to PMG_CFG_PAGE_GLOBAL_OPT
 *  08/23/16  SAN  SCGCQ01152325: Add initial support for Atlas
 *  07/11/16  BP   SCGCQ01049474: Updated name of PTR_PMG_DS_IO_DEVICE_LIST
 *  07/11/16  SAN  SCGCQ00870572: Switch to PCI/PCIe definitions from HAL pci.h
 *  04/19/16  SAN  SCGCQ01065834: Updates to PCIe Mgr config page options
 *  04/19/16  BP   SCGCQ01051249: Cleaned up Doxygen tags.
 *  03/10/16  SAN  SCGCQ01045806: Update for new port mask & port properties APIs
 *  02/27/16  SAN  SCGCQ01033812: Add PMG_STATUS_NULL_PARAM status code
 *  02/20/16  SAN  SCGCQ00868570: Add structures for PCIe Manager config pages
 *  02/16/16  JM   SCGCQ01025147: Add support for PCIe Performance counters
 *  10/07/15  SAN  SCGCQ00928550: Add support for dynamic chip configuration change
 *  09/29/15  AC   SCGCQ00867355: Added Doxygen support
 *  09/17/15  SAN  SCGCQ00915963: Remove TWC support (not needed for Dragon)
 *  09/09/15  SAN  SCGCQ00910430: Support for device->host sharing-related functions
 *  07/29/15  SAN  SCGCQ00871836: Update to account for changes from Capella-2-->Dragon
 *  03/28/15  SAN  SCGCQ00843279: Initial version
 *
 *
 * Description
 * ------------
 *  Contains PCIe Manager-specific types & definitions
 *
 *-------------------------------------------------------------------------
 */

/** @addtogroup pmgTypes PCIe Manager data types and definitions
 *  @{ */

#if !defined PMG_TYPES_H
#define PMG_TYPES_H


/* Include files */
#include <string.h>     /* For memset() */
#include "basetype.h"
#include "haliLists.h"  /* For LIST_NODEs */


/*****************************************
 * DEFINITIONS
 ****************************************/

/* For 32/64-bit code compatibility */
typedef signed long                             CPU_INT_PTR;  /** CPU int pointer size */
typedef unsigned long                           CPU_UINT_PTR; /** CPU unsigned ptr size */

/** Zero the memory for the defined 'count' number of bytes */
#define ZeroMemory(pDest, count)                memset((pDest), 0, (count))
/** Copy 'count' bytes from source to destination */
#define CopyMemory(pDest, pSrc, count)          memcpy((pDest), (pSrc), (count))
/** Fill the destination with the value up to 'count' bytes */
#define FillMemory(pDest, value, count)         memset((pDest), (value), (count))

/** Convert pointer to an integer */
#define PMG_PTR_TO_INT( ptr )                   ((CPU_UINT_PTR)(ptr))

/** Convert integer to a pointer */
#define PMG_INT_TO_PTR( val )                   ((VOID*)(CPU_UINT_PTR)(val))

#if defined(CPU_BIG_ENDIAN)
    /** Get the upper 32 bits from a 64-bit value (Big Endian platform) */
    #define PMG_64_HIGH_32(value)               ((U32)((UL64)value))
    /** Get the lower 32 bits from 64-bit value (Big Endian platform) */
    #define PMG_64_LOW_32(value)                ((U32)(((UL64)value) >> 32))

    /** Typecast 64-bit value to an 8-bit pointer (Big Endian platform) */
    #define PMG_CAST_64_TO_8_PTR( ptr64 )       (U8*) ((U8*)PMG_INT_TO_PTR(ptr64) + (7*sizeof(U8)))
    /** Typecast 64-bit value to a 16-bit pointer (Big Endian platform) */
    #define PMG_CAST_64_TO_16_PTR( ptr64 )      (U16*)((U8*)PMG_INT_TO_PTR(ptr64) + (6*sizeof(U8)))
    /** Typecast 64-bit value to a 32-bit pointer (Big Endian platform) */
    #define PMG_CAST_64_TO_32_PTR( ptr64 )      (U32*)((U8*)PMG_INT_TO_PTR(ptr64) + sizeof(U32))
    /** Get the bit position in little endian format (Big Endian platform) */
    #define PMG_LE_U32_BIT( pos )               ((U32)(1 << (31 - (pos))))
#else
    /** Get the upper 32 bits from a 64-bit value (Little Endian platform) */
    #define PMG_64_HIGH_32(value)               ((U32)(((UL64)value) >> 32))
    /** Get the lower 32 bits from a 64-bit value (Little Endian platform) */
    #define PMG_64_LOW_32(value)                ((U32)((UL64)value))
    /** Typecast 64-bit value to an 8-bit pointer (Little Endian platform) */
    #define PMG_CAST_64_TO_8_PTR( ptr64 )       (U8*) PMG_INT_TO_PTR(ptr64)
    /** Typecast 64-bit value to a 16-bit pointer (Little Endian platform) */
    #define PMG_CAST_64_TO_16_PTR( ptr64 )      (U16*)PMG_INT_TO_PTR(ptr64)
    /** Typecast 64-bit value to a 32-bit pointer (Little Endian platform) */
    #define PMG_CAST_64_TO_32_PTR( ptr64 )      (U32*)PMG_INT_TO_PTR(ptr64)
    /** Get the bit position in little endian format */
    #define PMG_LE_U32_BIT( pos )               ((U32)(1 << (pos)))
#endif

/** Max total ports in chip */
#define PMG_MAX_STN                     9                   /**< Max stations in chip */
#define PMG_MAX_PORT                    (144)               /**< Max port number, must match HALI_PCIE_MAX_PORT_COUNT */
#define PMG_MAX_STNPORT                 16                  /**< Max ports per station in chip */
#define PMG_MAX_PORT_MGMT               (PMG_MAX_PORT + 2)  /**< Max total ports inc Mgmt & parent DS */

#define PMG_PSB_STN_ID                  0xE   /**< On Atlas2 PSB is an internal station */

/** Max fabric domain */
#define PMG_MAX_DOMAIN                  (254) /**< Max domain ID value */
#define PMG_RESERVED_DOMAIN             (0)   /**< Reserved Domain ID for BMC or management host to communicate with local switch */

/** Maximum number of MPT endpoints available in HLC silicon */
#define PMG_MPT_EP_MAX_COUNT            HALI_MAX_IOC

/** Maximum number of MPT endpoints available in LLC silicon */
#define PMG_MPT_EP_MAX_COUNT_LLC        4

/** Maximum number of GDMA endpoints available in HLC silicon */
#define PMG_GDMA_EP_MAX_COUNT           8

/** Maximum number of GDMA endpoints available in LLC silicon */
#define PMG_GDMA_EP_MAX_COUNT_LLC       4

/** Used for downstream port -> Host sharing assignment */
#define PMG_DS_TO_HOST_UNASSIGNED       ((U8)0xFF)

/** Used to indicate physical downstream port not bound to virtual downstream port */
#define PMG_PDSP_TO_VDSP_UNBOUND        ((U8)0xFF)

/** Declare a generic bitmask variable with arbitrary size (auto-aligns to 32-bit multiple) */
#define PMG_BITMASK                     U32  /**< Should not be used for variable declarations */
#define PMG_BITMASK_T(Name,Bits)        U32 (Name)[ ((Bits) + 31) / 32 ]

/** Returns 32-bit DW port mask at provided DW index */
#define PMG_BITMASK_GET_DW(Mask,Idx)   ((Mask)[(Idx)])

/** Sets 32-bit DW port mask at provided DW index */
#define PMG_BITMASK_SET_DW(Mask,Idx,Val) ((Mask)[(Idx)] = (Val))

/** Set a bit in generic bitmask variable */
#define PMG_BITMASK_SET(Mask,Bit)       ( (Mask)[ (Bit) / 32 ] |= ((U32)1 << ((Bit) % 32)) )

/** Set all bits in generic bitmask variable */
#define PMG_BITMASK_SET_ALL(Mask)       memset( (Mask), 0xFF, sizeof((Mask)) )

/** Clear a bit in generic bitmask variable */
#define PMG_BITMASK_CLEAR(Mask,Bit)     ( (Mask)[ (Bit) / 32 ] &= ~((U32)1 << ((Bit) % 32)) )

/** Clear all bits in generic bitmask variable */
#define PMG_BITMASK_CLEAR_ALL(Mask)     memset( (Mask), 0, sizeof((Mask)) )

/** Copies one mask to another */
#define PMG_BITMASK_COPY(Src,Dest)      memcpy( (Dest), (Src), sizeof((Dest)) )

/** Test whether a specific bit is set in generic bitmask variable */
#define PMG_BITMASK_TEST(Mask,Bit)      ( ((Mask)[ (Bit) / 32 ] & ((U32)1 << ((Bit) % 32))) != 0 )

/** Test whether any bit is set in generic bitmask variable */
#define PMG_BITMASK_TEST_ANY(Mask)      __PMG_BITMASK_TEST_ANY( (Mask), sizeof( (Mask) ) )

/** The max number of entries for the EP property information */
#define PMG_EP_AER_REG_COUNT    (7)
#define PMG_EP_BAR_MAX_COUNT    (6) //PCI_CFG_TYPE0_HDR_MAX_BARS

/** The max number of PMG hot plug failure entries */
#define PMG_MAX_HP_FAILURE_ENTRY_COUNT (10)

/***************************************************************
 * The per-port default timeout in ms for any pending non-posted TLPs.
 * This value is overridable via a config page setting.
 * NOTE: This timeout affects non-posted TLPs (eg Mem read req) to
 * external devices [by hosts]. It should to be short enough to
 * ensure that host-issued TLPs do not result in completion timeout
 * (CTO). It should also be long enough to ensure a device is given
 * sufficient time to respond to the operation. Unstable links
 * could result in timeouts since it delays responses.
 **************************************************************/
#define PMG_DEF_TAG_SB_TIMEOUT_MS           150

// Some limits for validating config page option
#define PMG_TAG_SB_TIMEOUT_MIN_MS               1
#define PMG_TAG_SB_TIMEOUT_DEFAULT_MS           150    // Recommended default
#define PMG_TAG_SB_TIMEOUT_MAX_MS               25000
#define PMG_TAG_SB_TIMEOUT_MAX_100MS            \
        (PMG_TAG_SB_TIMEOUT_MAX_MS / PMG_PMG_TAGSB_TIMEOUT_UNIT_100MS)     // in 100ms timeout units (SwPropFlags2[8] = 1)

/** Helper function for PMG_BITMASK_TEST_ANY macro */
static INLINE BOOL __PMG_BITMASK_TEST_ANY( U32 *PtrBitMask, U32 ByteSize )
{
    U32 idx = 0;

    while ( idx < (ByteSize / sizeof(U32)) )
    {
        if (PtrBitMask[ idx ] != 0)
        {
            return TRUE;
        }
        idx++;
    }
    return FALSE;
}

/** OR two bit masks in a generic bitmask variable */
#define PMG_BITMASK_OR(Src, Dest)       __PMG_BITMASK_OR( (Src), (Dest), sizeof((Dest) ) )

/** Helper function for PMG_BITMASK_OR macro */
static INLINE void __PMG_BITMASK_OR( U32 *PtrBitMaskSrc, U32 *PtrBitMaskDest, U32 ByteSize )
{
    U32 idx;

    for (idx = 0; idx < (ByteSize / sizeof(U32)); idx++)
    {
        PtrBitMaskDest[ idx ] |= PtrBitMaskSrc[ idx ];
    }
}

/** AND two bit masks in a generic bitmask variable */
#define PMG_BITMASK_AND(Src, Dest)      __PMG_BITMASK_AND( (Src), (Dest), sizeof((Dest) ) )

/** Helper function for PMG_BITMASK_AND macro */
static INLINE void __PMG_BITMASK_AND( U32 *PtrBitMaskSrc, U32 *PtrBitMaskDest, U32 ByteSize )
{
    U32 idx;

    for (idx = 0; idx < (ByteSize / sizeof(U32)); idx++)
    {
        PtrBitMaskDest[ idx ] &= PtrBitMaskSrc[ idx ];
    }
}

/** INVERT (logical NOT) bit mask in a generic bitmask variable */
#define PMG_BITMASK_NOT(Src, Dest)      __PMG_BITMASK_NOT( (Src), (Dest), sizeof((Dest) ) )

/** Helper function for PMG_BITMASK_NOT macro */
static INLINE void __PMG_BITMASK_NOT( U32 *PtrBitMaskSrc, U32 *PtrBitMaskDest, U32 ByteSize )
{
    U32 idx;

    for (idx = 0; idx < (ByteSize / sizeof(U32)); idx++)
    {
        PtrBitMaskDest[ idx ] = ~PtrBitMaskSrc[ idx ];
    }
}

/** Return the count of set bits in a mask */
#define PMG_BITMASK_GET_SET_COUNT(Mask) __PMG_BITMASK_GET_SET_COUNT( (Mask), sizeof( (Mask) ) )

/** Helper function for PMG_BITMASK_GET_SET_COUNT macro */
static INLINE U32 __PMG_BITMASK_GET_SET_COUNT( U32 *PtrBitMask, U32 ByteSize )
{
    U32 bit = 0;
    U32 bitCount = 0;

    while (bit < (ByteSize * 8))
    {
        bitCount += PMG_BITMASK_TEST( PtrBitMask, bit );
        bit++;
    }
    return bitCount;
}


/** PMG_PORT_MASK_xx --> PMG_BITMASK conversions */
#define PMG_PORT_MASK                       U32    /**< Should not be used for variable declarations */
#define PMG_PORT_MASK_SIZE_BYTES            (ALIGN_BOUNDARY_P2(PMG_MAX_PORT, 32) / 8)
#define PMG_PORT_MASK_T( Name )             PMG_BITMASK_T( (Name), PMG_MAX_PORT )
#define PMG_PORT_MASK_CLEAR                 PMG_BITMASK_CLEAR
#define PMG_PORT_MASK_CLEAR_ALL( Mask )     memset( (Mask), 0, PMG_PORT_MASK_SIZE_BYTES )
#define PMG_PORT_MASK_SET                   PMG_BITMASK_SET
#define PMG_PORT_MASK_SET_ALL( Mask )       memset( (Mask), 0xFF, PMG_PORT_MASK_SIZE_BYTES )
#define PMG_PORT_MASK_COPY(Src,Dest)        memcpy( (Dest), (Src), PMG_PORT_MASK_SIZE_BYTES )
#define PMG_PORT_MASK_TEST                  PMG_BITMASK_TEST
#define PMG_PORT_MASK_TEST_ANY(Mask)        __PMG_BITMASK_TEST_ANY( (Mask), PMG_PORT_MASK_SIZE_BYTES )
#define PMG_PORT_MASK_GET_SET_COUNT(Mask)   __PMG_BITMASK_GET_SET_COUNT( (Mask), PMG_PORT_MASK_SIZE_BYTES )
#define PMG_PORT_MASK_OR(Src,Dest)          __PMG_BITMASK_OR( (Src), (Dest), PMG_PORT_MASK_SIZE_BYTES )
#define PMG_PORT_MASK_AND(Src,Dest)         __PMG_BITMASK_AND( (Src), (Dest), PMG_PORT_MASK_SIZE_BYTES )
#define PMG_PORT_MASK_NOT(Mask)             __PMG_BITMASK_NOT( (Mask), PMG_PORT_MASK_SIZE_BYTES )
#define PMG_PORT_MASK_GET_DW                PMG_BITMASK_GET_DW
#define PMG_PORT_MASK_SET_DW                PMG_BITMASK_SET_DW

#define PMG_DOMAIN_MASK                     U32   /**< Should not be used for variable declarations */
#define PMG_DOMAIN_MASK_SIZE_BYTES          ((PMG_MAX_DOMAIN + 7) / 8)
#define PMG_DOMAIN_MASK_T(Name)             PMG_BITMASK_T( (Name), PMG_MAX_DOMAIN )
#define PMG_DOMAIN_MASK_CLEAR               PMG_BITMASK_CLEAR
#define PMG_DOMAIN_MASK_CLEAR_ALL(Mask)     memset( (Mask), 0, PMG_DOMAIN_MASK_SIZE_BYTES )
#define PMG_DOMAIN_MASK_SET                 PMG_BITMASK_SET
#define PMG_DOMAIN_MASK_SET_ALL(Mask)       memset( (Mask), 0xFF, PMG_DOMAIN_MASK_SIZE_BYTES )
#define PMG_DOMAIN_MASK_COPY(Src,Dest)      memcpy( (Dest), (Src), PMG_DOMAIN_MASK_SIZE_BYTES )
#define PMG_DOMAIN_MASK_TEST                PMG_BITMASK_TEST
#define PMG_DOMAIN_MASK_TEST_ANY(Mask)      __PMG_BITMASK_TEST_ANY( (Mask), PMG_DOMAIN_MASK_SIZE_BYTES )
#define PMG_DOMAIN_MASK_GET_SET_COUNT(Mask) __PMG_BITMASK_GET_SET_COUNT( (Mask), PMG_DOMAIN_MASK_SIZE_BYTES )
#define PMG_DOMAIN_MASK_OR(Src,Dest)        __PMG_BITMASK_OR( (Src), (Dest), PMG_DOMAIN_MASK_SIZE_BYTES )
#define PMG_DOMAIN_MASK_AND(Src,Dest)       __PMG_BITMASK_AND( (Src), (Dest), PMG_DOMAIN_MASK_SIZE_BYTES )
#define PMG_DOMAIN_MASK_NOT(Mask)           __PMG_BITMASK_NOT( (Mask), PMG_DOMAIN_MASK_SIZE_BYTES )

/* Empty Primary Table Entry Value */
#define IDTRAP_EMPTY_PRIMARY_TABLE_ENTRY      (0x003F003F)

/** Return type */
typedef U16                                 PMG_STATUS;

/** Return Code Values */
typedef enum _PMG_STATUS_CODE
{
    PMG_STATUS_SUCCESS            = 0x00,       /**< Success */
    PMG_STATUS_FAILED             = 0x01,       /**< Failed */
    PMG_STATUS_UNSUPPORTED        = 0x02,       /**< Unsupported */
    PMG_STATUS_NULL_PARAM         = 0x03,       /**< Function parameter was NULL */
    PMG_STATUS_INVALID_ADDR       = 0x04,       /**< Invalid address */
    PMG_STATUS_INVALID_DATA       = 0x05,       /**< Invalid data */
    PMG_STATUS_NO_RESOURCE        = 0x06,       /**< No resource available */
    PMG_STATUS_TIMEOUT            = 0x07,       /**< Timeout */
    PMG_STATUS_IN_USE             = 0x08,       /**< In use */
    PMG_STATUS_DISABLED           = 0x09,       /**< Disabled */
    PMG_STATUS_PENDING            = 0x0A,       /**< Pending */
    PMG_STATUS_NOT_FOUND          = 0x0B,       /**< Not found */
    PMG_STATUS_INVALID_STATE      = 0x0C,       /**< Invalid state */
    PMG_STATUS_INVALID_PORT       = 0x0D,       /**< Invalid Port */
    PMG_STATUS_INVALID_OBJECT     = 0x0E,       /**< Invalid Object */
    PMG_STATUS_BUFFER_TOO_SMALL   = 0x0F,       /**< Supplied buffer too small for result */
    PMG_STATUS_INVALID_SIZE       = 0x10,       /**< Invalid Size */
    PMG_STATUS_RETRY              = 0x11,       /**< Retry */
    PMG_STATUS_ABORT              = 0x12,       /**< Abort */
    PMG_STATUS_UNASSIGNED_DOMAIN  = 0x13,       /**< No domain assigned */
    PMG_STATUS_INVALID_MSG_FORMAT = 0x14,       /**< Invalid MCPU MSG format */
    PMG_STATUS_INVALID_VDSP       = 0x15,       /**< Invalid vDSP */
    PMG_STATUS_PENDING_DPC_TRIG   = 0x16,       /**< Pending DPC trigger status set */
    PMG_STATUS_INVALID_PARAMETER  = 0x17,       /**< Invalid Parameter sent */
    PMG_STATUS_TIMEOUT_HW_CMPL    = 0x18        /**< Hardware Completion Timeout */
} PMG_STATUS_CODE;

/*
 * Enumeration of the SMAPI request response transport model error status
 */
typedef enum _PMG_M2M_STATUS
{
    /* Generic VDM status */
    PMG_M2M_STATUS_SUCCESS                  = 0x00,         /**< Success */
    PMG_M2M_STATUS_FAILED                   = 0x01,         /**< Failed */

      /* M2M Status */
    PMG_M2M_STATUS_OOO                      = 0xFF01,       /**< M2M - Out of order packet */
    PMG_M2M_STATUS_PEC_FAIL                 = 0xFF02,       /**< M2M - PEC Failure */
    PMG_M2M_STATUS_INVALID_PARAM            = 0xFF03,       /**< M2M - Invalid Parameter */
    PMG_M2M_STATUS_INVALID_HDR_VER          = 0xFF04,       /**< M2M - Invalid Header Version */
    PMG_M2M_STATUS_INVALID_PACKET_SIZE      = 0xFF05,       /**< M2M - Invalid Packet Size */
    PMG_M2M_STATUS_INVALID_PAYLOADSIZE      = 0xFF06,       /**< M2M - Invalid Payload Size */
    PMG_M2M_STATUS_INVALID_RESP_PL_SIZE     = 0xFF07,       /**< M2M - Invalid Response Payload Size */
    PMG_M2M_STATUS_INVALID_ML_PL_SIZE       = 0xFF08,       /**< M2M - Invalid Message or Payload Size */
    PMG_M2M_STATUS_PARTIAL_PACKET_SIZE      = 0xFF09,       /**< M2M - Partial Payload received */
    PMG_M2M_STATUS_TOO_MUCH_DATA            = 0xFF0A,       /**< M2M - Too much data received while packet assembly*/
    PMG_M2M_STATUS_INVALID_STATE            = 0xFF0B,       /**< M2M - Inavlid Context State */
    PMG_M2M_STATUS_INCOMPLETE_MSG           = 0xFF0C,       /**< M2M - Incomeplete message received */
    PMG_M2M_STATUS_ERROR_STATE              = 0xFF0D,       /**< M2M - Context is in error State */
    PMG_M2M_STATUS_REQTAG_INUSE             = 0xFF0E,       /**< M2M - Request tag in use */
    PMG_M2M_STATUS_RT_DOES_NOT_EXIST        = 0xFF0F,       /**< M2M - Request tag does not exist */
    PMG_M2M_STATUS_BUSY_RETRY               = 0xFF10,       /**< M2M - Busy. Retry needed */
    PMG_M2M_STATUS_PENDING                  = 0xFF11,       /**< M2M - Pending */
    PMG_M2M_STATUS_SERVICE_ERROR            = 0xFF12,       /**< M2M - Service error */
    PMG_M2M_STATUS_ABORT_IN_PROGRESS        = 0xFF13,       /**< M2M - Abort in progress */
    PMG_M2M_STATUS_RESET_IN_PROGRESS        = 0xFF14,       /**< M2M - Reset in progress */
    PMG_M2M_STATUS_INVALID_SRC_DOMAIN       = 0xFF15,       /**< M2M - Invalid Source Domain */
    PMG_M2M_STATUS_INVALID_SRC_IDENTIFIER   = 0xFF16,       /**< M2M - Invalid Source Identifier */
    PMG_M2M_STATUS_INVALID_SRC_ADDR_TYPE    = 0xFF17,       /**< M2M - Invalid Source address type */
    PMG_M2M_STATUS_INVALID_SRC_TYPE_SPEC    = 0xFF18,       /**< M2M - Invalid source type specific */
    PMG_M2M_STATUS_INVALID_MSG_TYPE         = 0xFF19,       /**< M2M - Invalid message type */
    PMG_M2M_STATUS_INVALID_MSG_FLAGS        = 0xFF1A,       /**< M2M - Invalid message flags */
    PMG_M2M_STATUS_INVALID_DEST_DOMAIN      = 0xFF1B,       /**< M2M - Invalid Dest Domain */
    PMG_M2M_STATUS_INVALID_DEST_IDENTIFIER  = 0xFF1C,       /**< M2M - Invalid Dest Identifier */
    PMG_M2M_STATUS_INVALID_DEST_ADDR_TYPE   = 0xFF1D,       /**< M2M - Invalid Dest address type */
    PMG_M2M_STATUS_INVALID_DEST_TYPE_SPEC   = 0xFF1E,       /**< M2M - Invalid Dest type specific */
    PMG_M2M_STATUS_INVALID_REQUEST_TAG      = 0xFF1F,       /**< M2M - Invalid Request Tag */
    PMG_M2M_STATUS_INVALID_MSG_TYPE_SPEC    = 0xFF20        /**< M2M - Invalid message type specific */
} PMG_M2M_STATUS;


/** Generic states that can be used for various state tracking */
typedef enum _PMG_STATE
{
    PMG_STATE_OK                 = 0x00,       /**< Normal okay state */
    PMG_STATE_NO_CHANGE          = 0x01,       /**< No change state */
    PMG_STATE_WORKING            = 0x02,       /**< Working state */
    PMG_STATE_ERROR              = 0x03,       /**< Error state */
    PMG_STATE_ENABLED            = 0x04,       /**< Enabled state */
    PMG_STATE_DISABLED           = 0x05,       /**< Disabled state */
    PMG_STATE_UNINITIALIZED      = 0x06,       /**< Uninitialized state */
    PMG_STATE_INITIALIZING       = 0x07,       /**< Initialization in progress */
    PMG_STATE_INITIALIZED        = 0x08,       /**< Initialization completed */
    PMG_STATE_IDLE               = 0x09,       /**< Idle state */
    PMG_STATE_BUSY               = 0x0A,       /**< Busy state */
    PMG_STATE_STARTED            = 0x0B,       /**< Started state */
    PMG_STATE_STARTING           = 0x0C,       /**< Starting state */
    PMG_STATE_STOPPED            = 0x0D,       /**< Stopped state */
    PMG_STATE_STOPPING           = 0x0E,       /**< Stopping in progress */
    PMG_STATE_CANCELED           = 0x0F,       /**< Canceled state */
    PMG_STATE_DELETED            = 0x10,       /**< Deleted state */
    PMG_STATE_MARKED_FOR_DELETE  = 0x11,       /**< Marked for deletion */
    PMG_STATE_OK_TO_DELETE       = 0x12,       /**< Ready to be deleted */
    PMG_STATE_TRIGGERED          = 0x13,       /**< Triggered state */
    PMG_STATE_PENDING            = 0x14,       /**< Pending state */
    PMG_STATE_WAITING            = 0x15,       /**< Waiting state */
    PMG_STATE_TIMEOUT            = 0x16,       /**< Timeout state */
    PMG_STATE_REQUESTING         = 0x17,       /**< Requesting state */
    PMG_STATE_REQUESTED          = 0x18,       /**< Requested state */
    PMG_STATE_ACCEPTING          = 0x19,       /**< Accepting state */
    PMG_STATE_ACCEPTED           = 0x1A,       /**< Accepted state */
    PMG_STATE_REJECTED           = 0x1B,       /**< Rejected state */
    PMG_STATE_COMPLETING         = 0x1C,       /**< Completion in progress */
    PMG_STATE_COMPLETED          = 0x1D,       /**< Completed state */
    PMG_STATE_CONNECTING         = 0x1E,       /**< Connecting state */
    PMG_STATE_CONNECTED          = 0x1F,       /**< Connection complete */
    PMG_STATE_DISCONNECTING      = 0x20,       /**< Disconnecting state */
    PMG_STATE_DISCONNECTED       = 0x21        /**< Disconnect complete */
} PMG_STATE;


/** Switch-specific flags */
typedef enum _PMG_SW_PROP_FLAGS
{
    PMG_SW_PROP_FLAG_NONE                = 0,        /**< No switch property flags */
    PMG_SW_PROP_FLAG_FORCE_NON_RLUT_MODE = (1 << 0), /**< [0] Force Non-RLUT mode in all stations */
    PMG_SW_PROP_FLAG_HICUP_MSG_DISABLE   = (1 << 1), /**< [1] Disable HICUP messaging */
    PMG_SW_PROP_FLAG_SINGLE_MPT_MODE     = (1 << 2), /**< [2] Only 1 MPT to cover all host ports */
    PMG_SW_PROP_FLAG_VDSP_MAPPING        = (1 << 3), /**< [3] Support vDSP mapping  */
    PMG_SW_PROP_FLAG_PTP_MODE            = (3 << 4)  /**< [5:4] Peer-to-Peer mode bits */
} PMG_SW_PROP_FLAGS;


/** Global extended flags */
typedef enum _PMG_SW_PROP_FLAGS2
{
    PMG_SW_PROP_FLAG2_NONE                   = 0,          /**< No switch property flags */
    PMG_SW_PROP_FLAG2_ENABLE_BSW_SLOT_NUM    = (1 << 0),   /**< [0] Enable slot numbers in BSW mode */
    PMG_SW_PROP_FLAG2_PCIE_LOW_RECVRY_TIME   = (1 << 1),   /**< [1] Use lower PCIe link recovery time in HW */
    PMG_SW_PROP_FLAG2_RESERVED_BIT_2         = (1 << 2),   /**< [2] Reserved for future use */
    PMG_SW_PROP_FLAG2_ENUM_DELAY_GRANULARITY = (1 << 3),   /**< [3] Pre-enum delay granularity */
    PMG_SW_PROP_FLAG2_PCIE_DISABLE_REBAR     = (1 << 4),   /**< [4] Disable Resizable Bar Support */
    PMG_SW_PROP_FLAG2_PF_NON_PF_RB_CAP_MAX   = (1 << 5),   /**< [5] PF non-prefetchable bar capability max control */
    PMG_SW_PROP_FLAG2_VF_NON_PF_RB_CAP_MAX   = (1 << 6),   /**< [6] VF non-prefetchable bar capability max control */
    PMG_SW_PROP_FLAG2_OEM_FAMILY_ID_CHECK    = (1 << 7),   /**< [7] Enabled OEM family ID check on firmware download */
    PMG_SW_PROP_FLAG2_TAGSB_TO_UNIT_100MS    = (1 << 8),   /**< [8] 100ms granularity for Tag Scoreboard timeout control */
    PMG_SW_PROP_FLAG2_SKIP_ADDRESS_ENUM      = (1 << 9),   /**< [9] TRUE, skip address assignment during enumeration */
    PMG_SW_PROP_FLAG2_RESERVED_BIT_10        = (1 << 10),  /**< [10] Reserved */
    PMG_SW_PROP_FLAG2_DISABLE_PERMON_TASK    = (1 << 11),  /**< [11] Disable Performance monitoring task */
    PMG_SW_PROP_FLAG2_RESERVED_BIT_12_to_31  = (1 << 12),  /**< [31:12] Reserved for future use */
} PMG_SW_PROP_FLAGS2;


/** Station-specific flags */
typedef enum _PMG_SW_STN_FLAGS
{
    PMG_SW_STN_FLAG_NONE                 = 0,        /**< No station flags */
    PMG_SW_STN_FLAG_DS_DPR_ENABLED       = (1 << 0), /**< DPR enabled in station */
    PMG_SW_STN_FLAG_NON_RLUT_MODE_EN     = (1 << 1)  /**< Non-RLUT mode enabled in station */
} PMG_SW_STN_FLAGS;


/** Per quad port/lane configuration for a station */
typedef enum _PMG_STN_QUAD_CFG
{
    PMG_ATLAS_STN_QUAD_CFG_x16           = 0,     /**< 1 port x16 */
    PMG_ATLAS_STN_QUAD_CFG_x4            = 1,     /**< 1 port x4 */
    PMG_ATLAS_STN_QUAD_CFG_x2x2          = 2,     /**< 2 port x2x2 */
    PMG_ATLAS_STN_QUAD_CFG_x2x1x1        = 3,     /**< 3 port x2x1x1 */
    PMG_ATLAS_STN_QUAD_CFG_x1x1x1x1      = 4,     /**< 4 port x1x1x1x1 */
    PMG_ATLAS_STN_QUAD_CFG_RESERVED_05   = 5,     /**< Reserved */
    PMG_ATLAS_STN_QUAD_CFG_x1x1x2        = 6,     /**< 3 port x1x1x2 */
    PMG_ATLAS_STN_QUAD_CFG_x8            = 7      /**< 1 port x8 */
} PMG_STN_QUAD_CFG;


/** Common station configurations after combining quads */
typedef enum _PMG_STN_CFG
{
    PMG_ATLAS_STN_CFG_1x16            = 0x0000,     /**< 1 port x16 */
    PMG_ATLAS_STN_CFG_4x4             = 0x1111,     /**< 4 port x4 */
    PMG_ATLAS_STN_CFG_x4x4x4x2x2      = 0x1112,     /**< 5 port x4x4x4x2x2 */
    PMG_ATLAS_STN_CFG_x4x4x2x2x4      = 0x1121,     /**< 5 port x4x4x2x2x4 */
    PMG_ATLAS_STN_CFG_x4x4x2x2x2x2    = 0x1122,     /**< 6 port x4x4x2x2x2x2 */
    PMG_ATLAS_STN_CFG_x4x2x2x4x4      = 0x1211,     /**< 5 port x4x2x2x4x4 */
    PMG_ATLAS_STN_CFG_x4x2x2x4x2x2    = 0x1212,     /**< 6 port x4x2x2x4x2x2 */
    PMG_ATLAS_STN_CFG_x4x2x2x2x2x4    = 0x1221,     /**< 6 port x4x2x2x2x2x4 */
    PMG_ATLAS_STN_CFG_x4x2x2x2x2x2x2  = 0x1222,     /**< 7 port x4x2x2x2x2x2x2 */
    PMG_ATLAS_STN_CFG_x2x2x4x4x4      = 0x2111,     /**< 5 port x2x2x4x4x4 */
    PMG_ATLAS_STN_CFG_x2x2x4x4x2x2    = 0x2112,     /**< 6 port x2x2x4x4x2x2 */
    PMG_ATLAS_STN_CFG_x2x2x4x2x2x4    = 0x2121,     /**< 6 port x2x2x4x2x2x4 */
    PMG_ATLAS_STN_CFG_x2x2x4x2x2x2x2  = 0x2122,     /**< 7 port x2x2x4x2x2x2x2 */
    PMG_ATLAS_STN_CFG_x2x2x2x2x4x4    = 0x2211,     /**< 6 port x2x2x2x2x4x4 */
    PMG_ATLAS_STN_CFG_x2x2x2x2x4x2x2  = 0x2212,     /**< 7 port x2x2x2x2x4x2x2 */
    PMG_ATLAS_STN_CFG_x2x2x2x2x2x2x4  = 0x2221,     /**< 7 port x2x2x2x2x2x2x4 */
    PMG_ATLAS_STN_CFG_8x2             = 0x2222,     /**< 8 port x2 */
    PMG_ATLAS_STN_CFG_x8x4x4          = 0x7711,     /**< 3 port x8x4x4 */
    PMG_ATLAS_STN_CFG_x8x4x2x2        = 0x7712,     /**< 4 port x8x4x2x2 */
    PMG_ATLAS_STN_CFG_x8x2x2x4        = 0x7721,     /**< 4 port x8x2x2x4 */
    PMG_ATLAS_STN_CFG_x8x2x2x2x2      = 0x7722,     /**< 5 port x8x2x2x2x2 */
    PMG_ATLAS_STN_CFG_x4x4x8          = 0x1177,     /**< 3 port x4x4x8 */
    PMG_ATLAS_STN_CFG_x4x2x2x8        = 0x1277,     /**< 4 port x4x2x2x8 */
    PMG_ATLAS_STN_CFG_x2x2x4x8        = 0x2177,     /**< 4 port x2x2x4x8 */
    PMG_ATLAS_STN_CFG_x2x2x2x2x8      = 0x2277,     /**< 5 port x2x2x2x2x8 */
    PMG_ATLAS_STN_CFG_2x8             = 0x7777,     /**< 2 port x8 */
    PMG_ATLAS_STN_CFG_UNKNOWN         = 0xFFEE,     /**< SW use only - Unknown config */
    PMG_ATLAS_STN_CFG_DISABLED        = 0xFFFF      /**< SW use only - All quads disabled */
} PMG_STN_CFG;


/** Switch port types */
typedef enum _PMG_SW_PORT_TYPE
{
    PMG_SW_PORT_TYPE_DS          = 0,       /**< Downstream Port type */
    PMG_SW_PORT_TYPE_FABRIC      = 1,       /**< Fabric Port type */
    PMG_SW_PORT_TYPE_MGMT        = 2,       /**< Management Port type */
    PMG_SW_PORT_TYPE_HOST        = 3,       /**< Host Port type */
    PMG_SW_PORT_TYPE_DISABLED    = 0xFF     /**< Disabled Port type */
} PMG_SW_PORT_TYPE;


/** Switch mode types */
typedef enum _PMG_SW_MODE
{
    PMG_SW_MODE_BASE_NO_FW       = 0,       /**< Standard PCIe fan-out (Pure BSW) */
    PMG_SW_MODE_SMART_SWITCH     = 1,       /**< Smart switch (iSSW) */
    PMG_SW_MODE_BASE             = 2,       /**< Base switch with FW (BSW) */
    PMG_SW_MODE_USE_DEFAULT      = 3        /**< Config page request to use default mode */
} PMG_SW_MODE;


/** PMG Mode type */
typedef enum _PMG_MODE_TYPE
{
    PMG_MODE_TYPE_TS             = 0,       /**< TS mode PMG */
    PMG_MODE_TYPE_VS             = 1        /**< VS mode PMG */
} PMG_MODE_TYPE;


/** Offset to calculate MPT EndPoint from PMG_PORT_NUM_MPT0 */
typedef enum _PMG_MPT_NUM
{
    PMG_MPT_NUM_0                = 0,      /**< MPT 0 EP */
    PMG_MPT_NUM_1                = 1,      /**< MPT 1 EP */
    PMG_MPT_NUM_2                = 2,      /**< MPT 2 EP */
    PMG_MPT_NUM_3                = 3,      /**< MPT 3 EP */
    PMG_MPT_NUM_4                = 4,      /**< MPT 4 EP */
    PMG_MPT_NUM_5                = 5,      /**< MPT 5 EP */
    PMG_MPT_NUM_6                = 6,      /**< MPT 6 EP */
    PMG_MPT_NUM_7                = 7       /**< MPT 7 EP */
} PMG_MPT_NUM;


/** Address Trap Entry Usage, TrapSource is 3 bits field, so max value allowed is 0x7 */
typedef enum _PMG_ADDRESS_TRAP_SOURCE
{
    PMG_ADDRESS_TRAP_SOURCE_UNUSED = 0x0,  // AddrTrap Entry is not used (free)
    PMG_ADDRESS_TRAP_SOURCE_STD    = 0x1,  // AddrTrap Entry is used by regular Bar
    PMG_ADDRESS_TRAP_SOURCE_P2P    = 0x2,  // AddrTrap Entry is used by P2P
    PMG_ADDRESS_TRAP_SOURCE_SRIOV  = 0x3,  // AddrTrap Entry is used by Sriov Bar
    PMG_ADDRESS_TRAP_SOURCE_USER   = 0x4,  // AddrTrap Entry is used by User
    PMG_ADDRESS_TRAP_SOURCE_MAX    = 0x7   // Max allowed value for 3 bits field
} PMG_ADDRESS_TRAP_SOURCE;


/** PageSmApiAccess Page GlobalFlags */
typedef enum _PMG_SM_API_GLOBAL_ACCESS_FLAGS
{
    PMG_SM_API_GLOBAL_ACCESS_DISABLED     = 0x0,      // No SM_API are allowed for all the transport
    PMG_SM_API_GLOBAL_ACCESS_ENABLED      = (1 << 0), // Selective SM_API are allowed for all the transport
                                                      // Allowed SM_API command bits are set in GlobalSmApiCmdMask
} PMG_SM_API_GLOBAL_ACCESS_FLAGS;


/** Peer To Peer Mode */
typedef enum _PMG_PEER_TO_PEER_MODE
{
    PMG_PEER_TO_PEER_DISABLED     = 0,      /**< Peer To Peer not enabled */
    PMG_PEER_TO_PEER_INTRA_HOST   = 1,      /**< Peer To Peer within single host domain */
    PMG_PEER_TO_PEER_INTER_HOST   = 2,      /**< Peer To Peer between all host domains */
    PMG_PEER_TO_PEER_INVALID      = 3       /**< Reserved value */
}PMG_PEER_TO_PEER_MODE;


/** Port-specific flags */
typedef enum _PMG_SW_PORT_FLAGS
{
    PMG_SW_PORT_FLAG_NONE                = 0,        /**< No port flags */
    PMG_SW_PORT_FLAG_FW_FORCE_LINK_DOWN  = (1 << 1), /**< FW forced link down */
    PMG_SW_PORT_FLAG_RELEASE_DS_FRM_HOST = (1 << 2)  /**< Release the port from host */
} PMG_SW_PORT_FLAGS;


/** Host port-specific flags */
typedef enum _PMG_HOST_PORT_FLAGS
{
    PMG_HOST_PORT_FLAG_NONE                     = 0,        /**< No host flags set */
    PMG_HOST_PORT_FLAG_DUAL_SYNTH               = (1 << 1), /**< Synthetic tree is 2 levels versus 1 */
    PMG_HOST_PORT_FLAG_MPT                      = (1 << 2), /**< Enable export of synthetic MPT EP */
    PMG_HOST_PORT_FLAG_TWC                      = (1 << 3), /**< Enable export of synthetic TWC EP */
    PMG_HOST_PORT_FLAG_GDMA                     = (1 << 4), /**< Enable export of synthetic gDMA EP */
    PMG_HOST_PORT_FLAG_GDMA_MULT                = (1 << 5), /**< Enable multi-gDMA endpoints per host t */
    PMG_HOST_PORT_FLAG_ONE_TO_ONE               = (1 << 6), /**< Enable 1:1 mode between synth/phys DS */
    PMG_HOST_PORT_FLAG_FORCE_64B_PF             = (1 << 7), /**< Force 64b BARs as prefetchable to hosts */
    PMG_HOST_PORT_FLAG_LIMIT_MPS_128B           = (1 << 8), /**< Set P2P bridge MPS to 128B */
    PMG_HOST_PORT_FLAG_DISABLE_MGMT             = (1 << 9), /**< Disable super-host Management (SwitchLib) */
    PMG_HOST_PORT_FLAG_VMD_LED_EN               = (1 << 10),/**< Enable VMD LED control instead of PCIe std */
    PMG_HOST_PORT_FLAG_USE_HW_HOTPLUG_FIELDS    = (1 << 11),/**< In 1:1 mode, host access to HPC, HPS fields in Slot Capability register
                                                                 of synthetic ports will be mapped to the corresponding physical
                                                                 downstream port registers */
    PMG_HOST_PORT_FLAG_A1_TS_RESERVED           = (1 << 12),/**< Reserved for A1 TS feature Device number order based on increasing slot number */
    PMG_HOST_PORT_FLAG_SSID_PRIMARY_USP         = (1 << 13),/**< Apply host SSID/SSVID only to synthetic primary USP */
    PMG_HOST_PORT_FLAG_COPY_SLOT_NUM            = (1 << 14), /**< When vDSP mapping page is valid, this field enables
                                                                 copying physical slot number from pDSP to vDSP when
                                                                 binding occurs */
    PMG_HOST_PORT_FLAG_NPEM_CAP_DISABLE         = (1 << 15) /**< This field is used to enable/disable NPEM capability
                                                                 for downstream ports */
} PMG_HOST_PORT_FLAGS;

/** Host port-specific flags2 */
typedef enum _PMG_HOST_PORT_FLAGS2
{
    PMG_HOST_PORT_FLAG2_NONE                    = 0,        /**< No host flags set */
    PMG_HOST_PORT_FLAG2_EN_SYSTEM_PAGE_SIZE_MAX = (1 << 0), /**< Enable EP System Page Size Max */
    PMG_HOST_PORT_FLAG2_EN_MCTP_PCIE_VDM_FWD    = (1 << 1), /**< Enable MCTP PCIe VDM Forwarding to & from the endpoints */
    PMG_HOST_PORT_FLAG2_EN_SFI_CAP              = (1 << 2), /**< This field is used to enable/disable SFI capability
                                                                 for downstream ports */
    PMG_HOST_PORT_FLAG2_EN_L1_SUBSTATES_LTR     = (1 << 3), /**< This field is used to enable/disable L1 substates and LTR msg */
    PMG_HOST_PORT_FLAG2_EN_INHERIT_LINK_SPEED   = (1 << 4), /**< This field is used to modify default speed for level-0 internal
                                                                 US and DS ports in Dual-level synthetic tree */
    PMG_HOST_PORT_FLAG2_RESERVED                = (1 << 15) /**< Reserved maximum value */
} PMG_HOST_PORT_FLAGS2;


/** I/O device-specific flags */
typedef enum _PMG_IO_DEVICE_FLAGS
{
    PMG_IO_DEVICE_FLAGS_NONE                    = 0,          /**< No flags set */
    PMG_IO_DEVICE_FLAGS_WORKING                 = (1 << 1),   /**< Device is in working state */
    PMG_IO_DEVICE_FLAGS_ERR_STATE               = (1 << 2),   /**< Device is an error state */
    PMG_IO_DEVICE_FLAGS_RES_ERR                 = (1 << 3),   /**< Resource assignment failed to device */
    PMG_IO_DEVICE_FLAGS_PCIE_CAP_NOT_SUPPORTED  = (1 << 4)    /**< PCIe capability not supported for device */
} PMG_IO_DEVICE_FLAGS;


/** Port mask filters */
typedef enum _PMG_PORT_MASK_FILTER
{
    PMG_PORT_MASK_FILTER_NO_PORTS   = 0,                           /**< No ports */
    PMG_PORT_MASK_FILTER_HOST       = ((U8)1 << 0),                /**< Host ports */
    PMG_PORT_MASK_FILTER_DOWNSTREAM = ((U8)1 << 1),                /**< Downstream ports */
    PMG_PORT_MASK_FILTER_FABRIC     = ((U8)1 << 2),                /**< Fabric ports */
    PMG_PORT_MASK_FILTER_ENABLED    = (PMG_PORT_MASK_FILTER_DOWNSTREAM |
                                       PMG_PORT_MASK_FILTER_FABRIC |
                                       PMG_PORT_MASK_FILTER_HOST)  /**< All ports */
} PMG_PORT_MASK_FILTER;


/** Port clocking mode types */
typedef enum _PMG_PORT_CLOCK_MODE
{
    PMG_PORT_CLOCK_MODE_COMMON    = 0,      /**< Normal/Common clock mode */
    PMG_PORT_CLOCK_MODE_SRIS      = 1,      /**< SRIS clock mode */
    PMG_PORT_CLOCK_MODE_SSC       = 2,      /**< SSC isolation clock mode */
    PMG_PORT_CLOCK_MODE_SRIS_SSC  = 3,      /**< SRIS + SSC clock mode */
    PMG_PORT_CLOCK_MODE_UNKNOWN   = 0xFF    /**< Unknown/invalid clock mode */
} PMG_PORT_CLOCK_MODE;


/** Performance monitor control */
typedef enum _PMG_PERF_CMD
{
    PMG_PERF_CMD_START,                    /**< Command to start Performance Monitor */
    PMG_PERF_CMD_STOP                      /**< Command to stop Performance Monitor */
} PMG_PERF_CMD;


/** Error counters */
typedef enum _PMG_ERR_COUNTER
{
    PORT_RECEIVER_ERROR_COUNTER             = 0x00,   /**< Port receiver error counter */
    BAD_TLP_ERROR_COUNTER                   = 0x01,   /**< Bad TLP error counter */
    BAD_DLLP_ERROR_COUNTER                  = 0x02,   /**< Bad DLLP error counter */
    RECOVERY_DIAG_ERROR_COUNTER             = 0x03,   /**< Recovery diagnostic error counter*/
    TEC_PLD_RAM0_INST0_ERROR_COUNTER        = 0x04,   /**< TEC PLD RAM0 instance 0 error counter */
    TEC_PLD_RAM0_INST1_ERROR_COUNTER        = 0x05,   /**< TEC PLD RAM0 instance 1 error counter - deprecated for Atlas2 */
    TEC_PLD_RAM1_INST0_ERROR_COUNTER        = 0x06,   /**< TEC PLD RAM1 instance 0 error counter - deprecated for Atlas2 */
    TEC_PLD_RAM1_INST1_ERROR_COUNTER        = 0x07,   /**< TEC PLD RAM1 instance 1 error counter - deprecated for Atlas2 */
    TEC_HDR_RAM0_INST0_ERROR_COUNTER        = 0x08,   /**< TEC HDR RAM0 instance 0 error counter */
    TEC_HDR_RAM0_INST1_ERROR_COUNTER        = 0x09,   /**< TEC HDR RAM0 instance 1 error counter - deprecated for Atlas2 */
    TEC_HDR_RAM1_INST0_ERROR_COUNTER        = 0x0A,   /**< TEC HDR RAM1 instance 0 error counter - deprecated for Atlas2 */
    TEC_HDR_RAM1_INST1_ERROR_COUNTER        = 0x0B,   /**< TEC HDR RAM1 instance 1 error counter - deprecated for Atlas2 */
    TEC_PLL_RAM_ERROR_COUNTER               = 0x0C,   /**< TEC PLL RAM error counter */
    MISC_DQD_RAM_ERROR_COUNTER              = 0x0D,   /**< Misc DQD RAM error counter */
    MISC_DQLL_RAM_ERROR_COUNTER             = 0x0E,   /**< Misc DQLL RAM error counter */
    MISC_SQLL_RAM_ERROR_COUNTER             = 0x0F,   /**< Misc SQLL RAM error counter */
    MISC_RETRY_BUF_RAM_ERROR_COUNTER        = 0x10,   /**< Misc retry buffer RAM error counter */
    RDR_MISC_DMA_RAM0_ERROR_COUNTER         = 0x11,   /**< RDR misc DMA RAM0 error counter - deprecated for Atlas2 */
    RDR_MISC_DMA_RAM1_ERROR_COUNTER         = 0x12,   /**< RDR misc DMA RAM1 error counter - deprecated for Atlas2 */
    RDR_MISC_ALUT_RAM_ERROR_COUNTER         = 0x13,   /**< RDR misc ALUT RAM error counter */
    RDR_MISC_TEC_GBL2LCL_RAM_ERROR_COUNTER  = 0x14,   /**< RDR misc TEC global to local RAM error counter */

    /* Atlas2 specific error counters */
    GDMA_ACTIVE_WREQ_SB_ERROR_COUNTER       = 0x15,   /**< GDMA active work request Scoreboard Ram error counter */
    GDMA_LOCAL_READ_SB_ERROR_COUNTER        = 0x16,   /**< GDMA local read Scoreboard Ram error counter */
    GDMA_REMOTE_READ_SB_ERROR_COUNTER       = 0x17,   /**< GDMA remote read Scoreboard Ram error counter */
    GDMA_TXCQ_INTR_MOD_ERROR_COUNTER        = 0x18,   /**< GDMA TxCQ Interrupt Moderation Ram error counter */
    GDMA_TXCQ_BAR_ERROR_COUNTER             = 0x19,   /**< GDMA TxCQ BAR Ram error counter */
    GDMA_TXQ_BAR_ERROR_COUNTER              = 0x1A,   /**< GDMA TxQ BAR Ram error counter */
    GDMA_TXQ_HEAD_PTR_ERROR_COUNTER         = 0x1B,   /**< GDMA TxQ Head Pointer Ram error counter */
    GDMA_TXQ_TAIL_PTR_ERROR_COUNTER         = 0x1C,   /**< GDMA TxQ Tail Pointer Ram error counter */
    GDMA_TXQ_WORK_OUT_ERROR_COUNTER         = 0x1D,   /**< GDMA TxQ Work Outstanding Ram error counter */
    ERROR_COUNTER_MAX
} PMG_ERR_COUNTER;


/** Bind/unbind command type */
typedef enum _BIND_UNBIND_CMD_TYPE
{
    vDSP_BINDING_PHYS_PORT      = 0,
    vDSP_UNBINDING_PHYS_PORT    = 1
} BIND_UNBIND_CMD_TYPE ;


/** Pre-enum delay granularity */
typedef enum _PMG_PRE_ENUM_DELAY_GRANULARITY
{
    PMG_PMG_PRE_ENUM_DELAY_GRANULARITY_1MS  = 1,     /**<  1ms */
    PMG_PMG_PRE_ENUM_DELAY_GRANULARITY_10MS = 10     /**< 10ms */
} PMG_PRE_ENUM_DELAY_GRANULARITY;

/** Tag scoreboard timeout unit granularity */
typedef enum _PMG_TAGSB_TIMEOUT_UNIT
{
    PMG_PMG_TAGSB_TIMEOUT_UNIT_1MS   = 1,     /**<   1ms */
    PMG_PMG_TAGSB_TIMEOUT_UNIT_100MS = 100    /**< 100ms */
} PMG_TAGSB_TIMEOUT_UNIT;


/*****************************************
 * STRUCTURES
 ****************************************/

/** PCIe-specific properties */
typedef struct _PCIE_PORT_PROP
{
    U8  PortType;                          /**< PCIe defined port type (PCIE_PORT_TYPE enum) */
    U8  PortNumber;                        /**< Internal port number */
    U8  LinkWidth;                         /**< Negotiated link width */
    U8  MaxLinkWidth;                      /**< Max link width device is capable of */
    U8  LinkSpeed;                         /**< Negotiated link speed */
    U8  MaxLinkSpeed;                      /**< Max link speed device is capable of */
    U16 MaxReadReqSize;                    /**< Max read request size allowed */
    U16 MaxPayloadSize;                    /**< Max payload size setting */
    U16 MaxPayloadSupported;               /**< Max payload size supported by device */
} PCIE_PORT_PROP, *PTR_PCIE_PORT_PROP;


/** MPT endpoint-specific properties */
typedef struct _PMG_PCIE_MPT_PROP
{
    U32 VenDevId;                          /**< Vendor ID and Device ID */
    U32 SubsysVenDevId;                    /**< Subsystem Vendor ID and Device ID */
    U64 PcieSN;                            /**< The PCIe serial number */
    U32 ClassCode;                         /**< The full class code */
    U8  Rev;                               /**< Revision ID */
} PMG_PCIE_MPT_PROP, *PTR_PMG_PCIE_MPT_PROP;


/** Switch ID unique within fabric */
typedef struct _PMG_SWITCH_ID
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
} PMG_SWITCH_ID, *PTR_PMG_SWITCH_ID;


/** Switch properties */
typedef struct _PMG_SWITCH_PROP
{
    PMG_SWITCH_ID SwitchID;                 /**< Switch ID */
    U16           ChipType;                 /**< Chip type from HW device ID */
    U16           ChipID;                   /**< Chip ID */
    U8            ChipRev;                  /**< Chip revision */
    U8            StnCount;                 /**< Number of stations in chip */
    U16           StnMask;                  /**< Mask to denote which stations enabled in chip */
    U8            PortsPerStn;              /**< Number of ports per station */
    U8            MgmtPortNum;              /**< Management(iSSW) / Upstream(BSW) port number */
    U8            Flags;                    /**< Switch-specific flags */
    U8            MptPfHostPortNum;         /**< The host port number the MPT PF is assigned */
    struct
    {
        U8  Flags;                          /**< Station-specific flags */
        U8  ActivePortCount;                /**< Number of active ports in station */
        U16 Config;                         /**< Station port configuration */
    } Stn[PMG_MAX_STN];
} PMG_SWITCH_PROP;


/** Downstream port properties */
typedef struct _PMG_DS_PORT_PROP
{
    U8  GblBusSec;                         /**< Global DS secondary bus */
    U8  GblBusSub;                         /**< Global DS subordinate bus */
    U8  HostPortNum;                       /**< Host port number assigned to, if any */
    U8  HostPortDomain;                    /**< Host port domain number assigned to, if any */
    U8  ResvResourceGroup;                 /**< Group number of reserved resources */
    U8  Reserved0[3];                      /**< Reserved (also for alignment) */
    U16 ChassisPhysSlotNum;                /**< Physical slot number assigned, if any */
    U16 DevCount;                          /**< Number of downstream devices present */
} PMG_DS_PORT_PROP, *PTR_PMG_DS_PORT_PROP;


/** Host port properties */
typedef struct _PMG_HOST_PORT_PROP
{
    U16  Flags;                            /**< Host-specific flags (eg MPT or TWC assigned) */
    U16  SynthSerialNum;                   /**< OEM-supplied portion of synthetic PCIe serial num */
    U8   GblPciBus;                        /**< Assigned reserved global bus */
    U8   VSlotCount;                       /**< Number of Virtual slots assigned */
    U8   DsResGrp;                         /**< Resource reservation group for synthetic DS ports */
    U8   MptEpMask;                        /**< Bitmask of MPT VFs assigned to host */
    U8   GdmaEpMask;                       /**< Bitmask of gDMA VFs assigned to host */
    U8   SystemPageSizeMax:5;              /**< User define SystemPageSize Max for SRIOV EP */
    U8   Reserved0:3;
    U16  Flags2;                           /**< Host-specific flags extension (eg Enable SystemPageSizeMax) */
    U16  OemHostSubVenID;                  /**< OEM supplied host subsystem vendor ID */
    U16  OemHostSubDevID;                  /**< OEM supplied host subsystem device ID */
    UL64 TwcBarSize;                       /**< If synthetic TWC enabled, size of its 64-bit BAR 2/3 */
    U32  TwcPeerGID;                       /**< TWC Peer GID used to pair */
    PMG_PORT_MASK_T( DsPortMask );         /**< Bitmask of DS ports assigned to host */
    GEN_LIST  VirtualDsList;               /**< Virtual DS ports list */
    GEN_LIST *PtrVirtualDsList;            /**< Virtual DS ports list pointer */
} PMG_HOST_PORT_PROP, *PTR_PMG_HOST_PORT_PROP;


/** Fabric port properties */
typedef struct _PMG_FAB_PORT_PROP
{
    U8            Valid      :1;           /**< Flag whether the connection is validated through HW exchange */
    U8            PcieMgrRdy :1;           /**< Flag whether FW is ready with all the remote DS information, flag is set toward end of pmgInit */
    U8            Reserved   :6;
    U8            PeerPort;                /**< Peer switch connected port number */
    PMG_SWITCH_ID PeerID;                  /**< Switch ID of connected peer switch */
    PMG_DOMAIN_MASK_T( DomainMask );       /**< Bitmask of domains reachable via this fabric port */
} PMG_FAB_PORT_PROP;


/** Switch port properties */
typedef struct _PMG_SW_PORT_PROP
{
    U8             Num;                    /**< Port number in switch */
    U8             Stn;                    /**< Station port is in */
    U8             StnPort;                /**< Port number in station */
    U8             Type;                   /**< Port type */
    U8             ClockMode;              /**< Port clock mode (Common/SRIS/SSC) */
    U32            Flags;                  /**< Flags */
    U32            GID;                    /**< Unique Global ID of port */
    PCIE_PORT_PROP Pcie;                   /**< PCIe properties of port */
    union
    {
        PMG_DS_PORT_PROP   Ds;             /**< Downstream port-specific */
        PMG_HOST_PORT_PROP Host;           /**< Host-port specific */
        PMG_FAB_PORT_PROP  Fab;            /**< Fabric port-specific */
    } u;
} PMG_SW_PORT_PROP, *PTR_PMG_SW_PORT_PROP;


/** Downstream port I/O device list */
typedef struct _PMG_DS_IO_DEVICE_LIST
{
    U32 GID_DsParent;                      /**< GID of parent downstream port */
    U16 DevCountActual;                    /**< Actual count of devices under port */
    U16 DevCount;                          /**< Count of valid devices in the list */
    U32 GID[1];                            /**< Array of device GIDs */
} PMG_DS_IO_DEVICE_LIST, *PTR_PMG_DS_IO_DEVICE_LIST;


/** I/O device properties */
typedef struct _PMG_IO_DEVICE_PROP
{
    U32            GID;                    /**< GID of the device in global space */
    U32            GID_DsParent;           /**< GID of internal parent downstream port */
    U32            Flags;                  /**< Function flags */
    U16            PciVenID;               /**< PCI Vendor ID */
    U16            PciDevID;               /**< PCI Device ID */
    U16            PciSubVenID;            /**< PCI Subsystem Vendor ID */
    U16            PciSubDevID;            /**< PCI Subsystem Device ID */
    U32            PciClass;               /**< PCI Class code */
    U8             IsAssignedToHost;       /**< Flag whether currently assigned to a host */
    U8             PciRev;                 /**< PCI revision */
    U8             HostPortNum;            /**< If assigned, host port number */
    U8             HostPortDomain;         /**< If assigned, host port domain ID */
    U16            HostSlotNum;            /**< If assigned, host virtual slot number */
    U16            HostTreeRID;            /**< If assigned, ReqID in host synthetic tree */
    PCIE_PORT_PROP PcieProp;               /**< PCIe properties of device */
} PMG_IO_DEVICE_PROP, *PTR_PMG_IO_DEVICE_PROP;


/** PCIe link state change tracking support */
typedef struct _PMG_PCIE_LINK_STATES
{
    PMG_PORT_MASK_T(LinkUpMask);           /**< Port bitmask of link up events */
    PMG_PORT_MASK_T(LinkDownMask);         /**< Port bitmask of link down events */
    PMG_PORT_MASK_T(LinkStateMask);        /**< Port bitmask of current state */
} PMG_PCIE_LINK_STATES;


/*****************************************
 * PCIe Manager Config Page Structures
 ****************************************/

/** Config page port clocking mode options */
typedef enum _PMG_CFG_PAGE_PMG_PORT_CLOCK_MODE
{
    PMG_CFG_PAGE_PORT_CLOCK_NO_MODIFY = 0,  /**< Don't modify - leave SBR value */
    PMG_CFG_PAGE_PORT_CLOCK_COMMON    = 1,  /**< Normal/Common clock mode */
    PMG_CFG_PAGE_PORT_CLOCK_SRIS      = 2,  /**< SRIS clock mode */
    PMG_CFG_PAGE_PORT_CLOCK_SSC       = 3,  /**< SSC isolation clock mode */
    PMG_CFG_PAGE_PORT_CLOCK_SRIS_SSC  = 4   /**< SRIS + SSC clock mode */
} PMG_CFG_PAGE_PMG_PORT_CLOCK_MODE;


/** Config page for per-physical port options */
typedef struct _PMG_CFG_PAGE_PORT_OPT
{
    U8  PortNum;                    /**< Port number */
    U8  PortType;                   /**< Port type (FFh=Disabled, 0=DS, 1=Fabric, 3=Host) */
    U8  PortClock;                  /**< Port clock (0=SBR value 1=Common 2=SRIS 3=SSC 4=SRIS+SSC */
    U8  Reserved00;                 /**< Reserved 8-bit value for future use */
    U16 ChassisPhysSlotNum;         /**< If DS, chassis physical slot number assigned */
    U16 Reserved01;                 /**< Reserved 16-bit value for future use */
    U32 Reserved02;                 /**< Reserved 32-bit value for future use */
    U32 Reserved03;                 /**< Reserved 32-bit value for future use */
    U32 Reserved04;                 /**< Reserved 32-bit value for future use */
    U32 Reserved05;                 /**< Reserved 32-bit value for future use */
} PMG_CFG_PAGE_PORT_OPT, *PTR_PMG_PAGE_CFG_PORT_OPT;


/** Config page for switch configuration & global options */
typedef struct _PMG_CFG_PAGE_GLOBAL_OPTIONS
{
    /* Operating mode - Leave at offset 0 since checked by Perl script during build */
    U8  OperatingMode   :2;         /**< Operating mode[1:0] (3h = no change) */
    U8  OperateOptFlags :6;         /**< Operation option flags [7:2] */
    U8  DomainId;                   /**< Assigned Domain ID for the switch in a fabric */

    /* Station configuration & global settings */
    U16 StnCfg[PMG_MAX_STN];        /**< Station configurations */

    /* Configuration settings */
    U8  TwcGblLutCfg;               /**< TWC ingress/egress LUT config (0-5) */
    U8  TagSBTimeout;               /**< Tag scoreboard timeout in ms */

    /* ARM-side PCI enumeration options */
    U8  EnumDsMinBusCount;          /**< Min bus count assigned to DS ports */
    U8  EnumDsMinNonPfMem;          /**< Min Non-Prefetchable mem assigned to DS ports (2^x) */
    U8  EnumDsMinPfMem;             /**< Min Prefetchable mem assigned to DS ports (2^x) */
    U8  EnumDsMinIoPort;            /**< Min I/O port space assigned to DS ports (2^x) */

    /* Synthetic Hot Plug event options */
    U16 SynthHpPostRemoveDelay;     /**< Min time in ms before next HP event after removal */
    U16 SynthHpPostInsertDelay;     /**< Min time in ms before next HP event after insert */
    U16 SynthHpPostAttnBttnDelay;   /**< Min time in ms before next HP event after Attn Button */
    U8  HpInsertProbeDelayMS;       /**< FW delay time (100ms intervals) after link up and before probe */

    /* PCI operations */
    U8  PciCfgCtoMs;                /**< Timeout in ms for PCI config accesses to phys device */

    /* DPC related options */
    U16 DpcEventClearDelay;         /**< Min time in ms before clear DPC event to allow link up */

    /* Additional ARM-side PCI enumeration option */
    U16 PrePciEnumDelayTimeMs;      /**< FW delay time before initial PCI enumeration,
                                         in 1ms or 10ms depending on delay granularity */

    /* OEM Subsystem IDs */
    U16 OemSubVenID;                /**< OEM-supplied subsystem vendor ID (0=N/A) */
    U16 OemSubDevID;                /**< OEM-supplied subsystem device ID (0=N/A) */

    U8  PfNonPfRbCapMax:4;          /**< Soft cap for EP PF non-prefetchable resizable bar capability max */
    U8  VfNonPfRbCapMax:4;          /**< Soft cap for EP VF non-prefetchable resizable bar capability max */
    U8  MptPfHostPortNum;           /**< The Host port number for which the MPT PF is assigned */
    U32 SwPropFlags2;               /**< Additional SW operational flags */

    /* Reserved values for future use */
    U32 Reserved03;                 /**< Reserved 32-bit value for future use */
    U32 Reserved04;                 /**< Reserved 32-bit value for future use */
    U32 Reserved05;                 /**< Reserved 32-bit value for future use */
    U32 Reserved06;                 /**< Reserved 32-bit value for future use */

    PMG_CFG_PAGE_PORT_OPT PortOpt[1]; /**< Options for each enabled port */
} PMG_CFG_PAGE_GLOBAL_OPT, *PTR_PMG_CFG_PAGE_GLOBAL_OPT;


/** Config page for per-host port synthetic trees & device assignment options */
typedef struct _PMG_CFG_PAGE_HOST_SYNTH_OPT
{
    U8   PortNum;                   /**< Port number */
    U8   DsSlotCount;               /**< Number of synthetic DS ports to assign to host */
    U16  Flags;                     /**< Flags for configuration & features */
    U16  Flags2;                    /**< Flags2 for configuration & features */
    U16  SynthDevSerialNum;         /**< User configurable portion of synthetic PCIe serial num */
    U8   SynthDsResNonPFMem;        /**< Synthetic DS Non-Prefetchable memory to reserve (2^x) */
    U8   SynthDsResPFMem;           /**< Synthetic DS Prefetchable memory to reserve (2^x) */
    U8   SynthDsResIoPort;          /**< Synthetic DS I/O port space to reserve (2^x) */
    U8   TwcBarSize;                /**< TWC BAR 2/3 size (2^x) */
    U32  TwcPeerGID;                /**< TWC Peer GID - Used in Pairing */
    U32  DsToHostMask[5];           /**< DS->Host port assignment mask (1-bit per port) */

    /* Reserved values for future use */
    U32 Reserved01;                 /**< Reserved 32-bit value for future use */
    U32 Reserved02;                 /**< Reserved 32-bit value for future use */
    U32 Reserved03;                 /**< Reserved 32-bit value for future use */
    U16 Reserved04;                 /**< Reserved 16-bit value for future use */
    U8  Reserved05;                 /**< Reserved 8-bit value for future use */
    U8  Reserved06:3;               /**< Reserved 3-bit value for future use */
    U8  SystemPageSizeMax:5;        /**< Customized SRIOV EP System Page Size Max */

    /* OEM Host Subsystem IDs */
    U16 OemHostSubVenID;            /**< OEM-supplied host subsystem vendor ID (0=N/A) */
    U16 OemHostSubDevID;            /**< OEM-supplied host subsystem device ID (0=N/A) */
} PMG_CFG_PAGE_HOST_SYNTH_OPT, *PTR_PMG_CFG_PAGE_HOST_SYNTH_OPT;

/**  Structure defining the flag in each vDSP entry */
typedef struct _PMG_VDSP_FLAGS
{
    union _PMG_VDSP_FLAGS_U
    {
        /* Structure for bitwise access */
        struct _PMG_VDSP_FLAGS_BITS
        {
            /* 0 = Attention Indicator Present and Power Indicator Present
             *     Bits enabled in Slot Capabilities Register
             * 1 = Attention Indicator Present and Power Indicator Present
             *     Bits disabled in Slot Capabilities Register
             */
            U8 DisableAttnPwrInd  :1;
            U8 Reserved0          :7;
        } Bits;  /* Bit access */
        U8 Byte; /* Byte access */
    } u;
} PMG_VDSP_FLAGS, *PTR_PMG_VDSP_FLAGS;

/** Config page for the vDSP mapping structure */
typedef struct _PMG_CFG_PAGE_VDSP_MAPPING_CONFIG
{
    U8              HostPortNum;   /**< Host Port number */
    U8              vDSPIndex;     /**< Indentifier of the virtual Downstream port */
    U16             vDSPSlotNum;   /**< Physical Slot Number assigned to the virtual Downstream port */
    U8              PhyPortNum;    /**< Physical Port Number bound to the virtual Downstream port */
    U8              DomainId;      /**< The fabric domain which has physical downstream port assigned to the local virtual
                                        Downstream port */
    U8              Reserved00;    /**< Reserved 8-bit value for future use */
    PMG_VDSP_FLAGS  Flags;         /**< value to specify feature configuration to vDSP */
    /* Reserved values for future use */
    U32             Reserved01;    /**< Reserved 32-bit value for future use */
    U32             Reserved02;    /**< Reserved 32-bit value for future use */
    U32             Reserved03;    /**< Reserved 32-bit value for future use */
    U32             Reserved04;    /**< Reserved 32-bit value for future use */
    U32             Reserved05;    /**< Reserved 32-bit value for future use */
} PMG_CFG_PAGE_VDSP_MAPPING_CONFIG, *PTR_PMG_CFG_PAGE_VDSP_MAPPING_CONFIG;


/** Structure containing the mapping page config for vDSP global control */
typedef struct _PMG_CFG_PAGE_GLOBAL_MAPPING_CONFIG
{
    /** mapping configuration union for bit and bytewise access */
    union _PMG_CFG_PAGE_GLOBAL_MAPPING_CONFIG_U
    {
        /** Bit access to mapping configuration */
        struct _PMG_CFG_PAGE_GLOBAL_MAPPING_CONFIG_BITS
        {
            /** Flag to indicate whether mapping page is valid */
            U32  MappingPageValid :1;
            U32  Reserved         :31;
        } Bits;
        U32      Dword;
    } u;
} PMG_CFG_PAGE_GLOBAL_MAPPING_CONFIG, *PTR_PMG_CFG_PAGE_GLOBAL_MAPPING_CONFIG;


/** vDSP and pDSP mapping page structure */
typedef struct _PMG_CFG_PAGE_VDSP_PDSP_MAPPING
{
    PMG_CFG_PAGE_GLOBAL_MAPPING_CONFIG MappingPageConfig;
    PMG_CFG_PAGE_VDSP_MAPPING_CONFIG   vDSPMapConfig[1];
}PMG_CFG_PAGE_VDSP_PDSP_MAPPING, *PTR_PMG_CFG_PAGE_VDSP_PDSP_MAPPING;


/** Config structure for the station specific setting */
typedef struct _PMG_CFG_STATION_CONFIG
{
    U8  StationNum;                 /**< Station Number */
    U8  Reserved00;                 /**< Reserved 8-bit value for future use */
    U16 TagSBTimeout;               /**< Timeout value for given station. Disabled if set to 0 */
    U32 Reserved01;                 /**< Reserved 32-bit value for future use */
    U32 Reserved02;                 /**< Reserved 32-bit value for future use */
    U32 Reserved03;                 /**< Reserved 32-bit value for future use */
    U32 Reserved04;                 /**< Reserved 32-bit value for future use */
} PMG_CFG_STATION_CONFIG, *PTR_PMG_CFG_STATION_CONFIG;

/** Stations config page structure */
typedef struct _PMG_CFG_PAGE_STATION_CONFIG
{
    U32 StationSBTimeoutEnabled  : 1;              /**< Bitflag denoting per station based tag SB timeout is enabled */
    U32 StationPropRsvd          :31;              /**< Station property flags reserved for future use */
    PMG_CFG_STATION_CONFIG StationConfig[1];       /**< Station specific configurations*/
} PMG_CFG_PAGE_STATION_CONFIG, *PTR_PMG_CFG_PAGE_STATION_CONFIG;


/** Main SM_API Access Config page  */
typedef struct _PMG_CFG_PAGE_SM_API_ACCESS
{
    U8  GlobalFlags;                  /**< PMG_SM_API_GLOBAL_ACCESS_FLAGS */
    U8  Reserved00;                   /**< Reserved for future use */
    U8  Reserved01;                   /**< Reserved for future use */
    U8  NumCmdEnabledDWords;          /**< Number of Dwords for GlobalSmApiCmdEnabled */
    U32 GlobalSmApiCmdEnabled[4];     /**< SM_API commands which are allowed */
                                      /**< Bits set means corresponding SM_API commands are allowed */
} PMG_CFG_PAGE_SM_API_ACCESS, *PTR_PMG_CFG_PAGE_SM_API_ACCESS;


/*****************************************
 * Performance Counters Structures
 ****************************************/

/** Performance Counters */
typedef struct _PMG_GENERIC_PERF_COUNTERS
{
    UL64 PostedHeader;                      /**< Number of Posted Headers */
    UL64 PostedDW;                          /**< Number of Posted Dwords */
    UL64 NonpostedHeader;                   /**< Number of Nonposted Headers */
    UL64 NonpostedDW;                       /**< Number of Nonposted Dwords */
    UL64 CplHeader;                         /**< Number of Completion Headers */
    UL64 CplDW;                             /**< Number of Completion Dwords */
    UL64 Dllp;                              /**< Number of DLLP */
} PMG_GENERIC_PERF_COUNTERS, *PTR_PMG_GENERIC_PERF_COUNTERS;


/** Ingress and Egress Performance Counters */
typedef struct _PMG_PERF_COUNTERS
{
    PMG_GENERIC_PERF_COUNTERS Ingress;     /**< Ingress performance counters */
    PMG_GENERIC_PERF_COUNTERS Egress;      /**< Egress performance counters */
} PMG_PERF_COUNTERS, *PTR_PMG_PERF_COUNTERS;


/** Performance Monitor Performance Properties for a port */
typedef struct _PMG_PERF_PROP
{
    U32               IsValidTag;          /**< Magic number to determine validity */
    U8                PortNumber;          /**< Port Number */
    U8                LinkWidth;           /**< PCIe lanes negotiated for link */
    U8                LinkSpeed;           /**< PCIe link speed */
    U8                Station;             /**< Station Number */
    U8                StationPort;         /**< Port within Station */
    PMG_PERF_COUNTERS Counters;            /**< Current Counters */
    PMG_PERF_COUNTERS PrevCounters;        /**< Previous Counters */
} PMG_PERF_PROP, *PTR_PMG_PERF_PROP;


/** Performance statistics for one direction */
typedef struct _PMG_GENERIC_PERF_STATS
{
    UL64 TotalBytes;                       /**< Total bytes including overhead */
    UL64 TotalByteRate;                    /**< Total byte rate */
    UL64 CplAvgPerReadReq;                 /**< Average number of completion TLPs for read requests */
    UL64 CplAvgBytesPerTlp;                /**< Average number of bytes per completion TLPs */
    UL64 PayloadReadBytes;                 /**< Payload bytes read (Completion TLPs) */
    UL64 PayloadReadBytesAvg;              /**< Average payload bytes for reads (Completion TLPs) */
    UL64 PayloadWriteBytes;                /**< Payload bytes written (Posted TLPs) */
    UL64 PayloadWriteBytesAvg;             /**< Average payload bytes for writes (Posted TLPs) */
    UL64 PayloadTotalBytes;                /**< Payload total bytes */
    UL64 PayloadAvgPerTlp;                 /**< Payload average size per TLP */
    UL64 PayloadByteRate;                  /**< Payload byte rate */
    UL64 LinkUtilization;                  /**< Total link utilization * 100 */
} PMG_GENERIC_PERF_STATS, *PTR_PMG_GENERIC_PERF_STATS;


/** Performance statistics for a port */
typedef struct _PMG_PERF_STATS
{
    PMG_GENERIC_PERF_STATS IngressStats;   /**< Ingress Statistics */
    PMG_GENERIC_PERF_STATS EgressStats;    /**< Egress Statistics */
} PMG_PERF_STATS, *PTR_PMG_PERF_STATS;


/** Structure defined to store and display CoreDump Traps Info, also used by CLI */
typedef struct _PMG_ADDR_TRAP_INFO
{
    U8  Station;                           /**< Station for address trap */
    U8  AutoDelete :1;                     /**< Only applied for user created traps, TRUE = Firmware delete traps when EP is reset or removed */
    U8  TrapSource :3;                     /**< Maps to PMG_ADDRESS_TRAP_SOURCE, 0 Unused, 1 STD, 2 P2P, 3 User */
    U8  Reserved   :4;
    U16 AddrTrapIndex;                     /**< Address trap index within the station */
                                           /**< OutBound Bits [63:12] output [ARM] address & size in [5:0] */
    U32 OutBoundLow;                       /**< Remaped address Low DWORD (Atlas assigned Global Address) */
    U32 OutBoundHigh;                      /**< Remaped address High DWORD (Atlas assigned Global Address) */
    U32 OutBoundAddrCtrl;                  /**< [15:8] Destination fabric domain, [7:0] Destination Atlas assigned Global bus */
                                           /**< InBound Bits [63:12] input address (Host assigned address) & Station port in [3:0] */
    U32 InBoundLow;                        /**< Input address (Host assigned address) Low DWORD */
    U32 InBoundHigh;                       /**< Input address (Host assigned address) High DWORD */
    U32 InBoundRequesterId;                /**< Input [31:19] Reserved, [18:17] CAM AT field, [16] CAM memw, Requester ID [15:0] */
                                           /**< Input address mask[63:12], valid[4], station port mask[3:0] */
    U32 InBoundMaskLow;                    /**< Input address mask Low DWORD */
    U32 InBoundMaskHigh;                   /**< Input address mask High DWORD */
    U32 InBoundRequesterIdMask;            /**< Input [31:19] Reserved, [18:17] CAM AT Mask field, [16] CAM memw, Requester ID Mask [15:0] */
} PMG_ADDR_TRAP_INFO, *PTR_PMG_ADDR_TRAP_INFO;


typedef struct _PMG_ID_TRAP_INFO
{
    U8  Station;        // Input Station to query
    U8  DevBus;
    U8  FabDomain;
    U8  DevBusGrp;
    U32 SecTableIndex;  // Input Secondary Table Index to query
    U32 SecTableRegVal; // Secondary Table RegVal read from HW
} PMG_ID_TRAP_INFO, *PTR_PMG_ID_TRAP_INFO;


// Global -> Host
// G2H LUT HW entry
typedef struct _PMG_G2H_LUT_INFO
{
    U8  Stn;                     // Stn
    U8  Reserved;
    U16 Idx;                     // Index in the table, 1k entries
    U8  HostBus;                 // Captured Host bus
    U8  Reserved1[3];
} PMG_G2H_LUT_INFO;

// G2H CAM HW Entry
typedef struct _PMG_G2H_CAM_INFO
{
    U8  Stn;                    // Stn
    U8  Reserved;
    U16 Idx;                    // Index in the table
    U8  Domain;                 // Domain of the switch (if does not match, the tlp is forwarded via fabric)
    U8  GlobalBus;              // Bus assigned by the switch
    U16 Reserved1;
} PMG_G2H_CAM_INFO;


// Host -> Global
// H2G HW Entry
typedef struct _PMG_H2G_INFO
{
    U8 Domain;    // Domain of the switch (if does not match, then tlp is forwarded via fabric)
    U8 GlobalBus; // Bus assigned by the switch
    U8 HostBus;   // Bus assigned by the host, also is an index of the entry in the G2H table
    U8 Reserved;
} PMG_H2G_INFO;


/** DLUT register ID */
typedef enum _DLUT_REG_TYPE
{
    DLUT_REG_TYPE_DOMAIN = 0,
    DLUT_REG_TYPE_BUS    = 1,
    DLUT_REG_TYPE_CHOICE = 2
} DLUT_REG_TYPE;


/** Misc flags about the end point */
typedef union _PMG_EP_PROP_FLAGS
{
   U32  DWord;
   struct
   {
       U32  EpStatus       : 8;            /**< End point status */
       U32  LinkStatus     : 1;            /**< Link status */
       U32  AerSupported   : 1;            /**< AER supported */
       U32  AssignedToHost : 1;            /**< Is assigned to host */
       U32  Reserved       : 21;           /**< Reserved bits */
   } Bits;
} PMG_EP_PROP_FLAGS;


/** EP PCI BAR properties */
typedef struct _PMG_EP_PROP_PCI_MG_BAR
{
    U32  BarAddr;                          /**< Physical address */
    U32  BarSize;                          /**< BAR size */
    U32  BarFlags;                         /**< Additional BAR properties */
    U32  BarMask;                          /**< Mask */
    U32  AddrLocal;                        /**< PCI BAR assigned */
    U32  AddrRemote;                       /**< PCI BAR assigned by remote host */
} PMG_EP_PROP_PCI_MG_BAR, *PTR_PMG_EP_PROP_PCI_MG_BAR;


/** Endpoint properties */
typedef struct _PMG_EP_DEV_PROP
{
    U8                      PortNum;       /**< Physical Port Num */
    U8                      SlotNum;       /**< Slot Num */
    U8                      HostPort;      /**< Host Port Num */
    U8                      Reserved;      /**< Reserved */
    PMG_EP_PROP_FLAGS       Flags;         /**< Misc flags of EP */
    U16                     VenId;         /**< EP Vendor ID */
    U16                     DevId;         /**< EP device ID */
    U32                     GID;           /**< Global GID */
    U32                     HostGID;       /**< Host GID */
    U32                     AerRegs[PMG_EP_AER_REG_COUNT];    /**< AER Registers  */
    PMG_EP_PROP_PCI_MG_BAR  Bars[PMG_EP_BAR_MAX_COUNT];       /**< EP Bars */
} PMG_EP_DEV_PROP, *PTR_PMG_EP_DEV_PROP;


/** vDSP bind/unbind command data structure */
typedef struct _BIND_UNBIND_CMD_INFO
{
    /* Indicate the binding type and unbinding action: 0: vDSP Binding for Physical Port; 1: vDSP Unbinding */
    BIND_UNBIND_CMD_TYPE            CommandType;
    /* Indicate the host port ID */
    U8                              HostPortID;
    /* Indicate the vDSP Id to bind the device or function or the vDSP Id to be unbound */
    U8                              vDSPId;
    /* Indicate the physical downstream port to be bound to the vDSP */
    U8                              pDSPPortId;
    /* Reserved for future extension. It can be DomainID to indicate the remote switch domain which has the host port associated with the
       local physical port and function */
    U8                              Reserved1;
    /* Reserved for future extension */
    U32                             Reserved2;
} BIND_UNBIND_CMD_INFO, *PTR_BIND_UNBIND_CMD_INFO;


/** TLP FIFO details */
typedef struct _PMG_TLP_FIFO_DETAILS
{
    PU8         PtrTlpBuffer;           /**< TLP redirection buffer size */
    U32         TlpEntryMax;            /**< Maximum number of TLP entries */
    U32         TlpEntryHead;           /**< TLP FIFO head */
    U32         TlpEntryTail;           /**< TLP FIFO tail */
    UL64        TlpCount;               /**< Total redirected TLPs through switch */
} PMG_TLP_FIFO_DETAILS, *PTR_PMG_TLP_FIFO_DETAILS;


/** MPT bus change registered callback function prototype */
typedef void (*FPTR_MPT_BUS_CHANGE_NOTIFICATION)( U8 MptNum, U16 PcieReqId, U8 PortNum );


/** PMG Trap Table change event Payload */
typedef union _PMG_TRAP_TABLE_CHANGE_EVENT_PAYLOAD
{
    struct _PMG_TRAP_TABLE_CHANGE_EVENT_PAYLOAD_BITS
    {
        U8        TableType    :1;       /**< 0 - address trap table, 1 - ID trap table */
        U8        Reserved     :7;
        U8        Station      :6;       /**< station where the change was detected */
        U8        Reserved1    :2;
        U16       TrapTableIdx :11;      /**< max: 1024 for addr trap table idx; 2048 for ID trap secondary table idx */
        U16       Reserved2    :5;
    } Bits;
    U32 DWord;
} PMG_TRAP_TABLE_CHANGE_EVENT_PAYLOAD, *PTR_PMG_TRAP_TABLE_CHANGE_EVENT_PAYLOAD;


/** PMG event object */
typedef struct _EVENT_OBJECT
{
    U8 type; /**< event Type, See PMG_MCPU_EVENT_TYPE enum*/
    union
    {
        PMG_TRAP_TABLE_CHANGE_EVENT_PAYLOAD trapTableChange; /**< specific payload to use for trap table change event*/
        // future event type payloads should be added here
    } payload;
} EVENT_OBJECT, *PTR_EVENT_OBJECT;


/** PMG failure entry enum and structure definition  */
typedef enum _PMG_FAILURE_CATEGORY
{
    PMG_FAILURE_CATEGORY_HP_SM = 0x00,                /**< Failure category hot plug or hot remove state machine */
    PMG_FAILURE_CATEGORY_MAX   = 0xFF
} PMG_FAILURE_CATEGORY;


/** PMG hot plug state machine failure detected location */
typedef enum _PMG_INSERT_REMOVE_SM_LOC
{
    PMG_INS_REM_SM_LOC_SYNTH_REMOVE_MSI_ENAB  = 0x00, /**< Link up after remove enabler EP is done and send MSI */
    PMG_INS_REM_SM_LOC_SYNTH_REMOVE_MSI       = 0x01, /**< Link down after last device is removed and send MSI */
    PMG_INS_REM_SM_LOC_SYNTH_INSERT_MSI_ENAB  = 0x02, /**< Link down after enabler EP is isnerted and send MSI */
    PMG_INS_REM_SM_LOC_HOST_DEV_INSERT_MSI    = 0x03, /**< Link up first tagged device have waited for all device to be inserted, send MSI */
    PMG_INS_REM_SM_LOC_SYNTH_REMOVE_TO        = 0x04, /**< Link Down, function timeout waiting for peer to be removed */
    PMG_INS_REM_SM_LOC_HOST_DEV_NONF0_TO      = 0x05, /**< Link Up, Non Function0 device timeout waiting for enabler EP removal */
    PMG_INS_REM_SM_LOC_SYNTH_REMOVE_MSI_ENAB2 = 0x06, /**< Link up after remove enabler EP, somehow child is no longer NULL */
    PMG_INS_REM_SM_LOC_DPC_SEND_NOTIFY        = 0x07, /**< DPC send notification tracking MSI send status */
    PMG_INS_REM_SM_LOC_MAX                    = 0xFF
} PMG_INSERT_REMOVE_SM_LOC;


/** PMG Send MSI failure status */
typedef enum _PMG_MSI_SEND_STATUS
{
    PMG_MSI_SEND_SUCCESS                        = 0x00,  /**< MSI Send status success */
    PMG_MSI_SEND_SET_EVENT_HOST_LINK_DOWN       = 0x01,  /**< MSI Send bail due to host port link down */
    PMG_MSI_SEND_SET_EVENT_DS_NO_CHILD_FAIL     = 0x02,  /**< MSI Send bail out when node has no child */
    PMG_MSI_SEND_SET_EVENT_DS_CHILD_FAIL        = 0x03,  /**< MSI Send bail out when node has child */

    PMG_MSI_SEND_CHK_EVENT_CAP_SLOT_NOT_IMPL    = 0x04,  /**< MSI Send bail out due to Synthetic DSP Slot implemented is not set */
    PMG_MSI_SEND_CHK_EVENT_SLOT_CTRL_HP_INT_OFF = 0x05,  /**< MSI Send bail due to Slot Control Hp Interrupt not set */
    PMG_MSI_SEND_CHK_EVENT_HOST_LINK_DOWN       = 0x06,  /**< MSI Send bail due to host port link down */
    PMG_MSI_SEND_CHK_EVENT_SLOT_CTRL_FAIL       = 0x07,  /**< MSI Send bail due to Slot Control register results in no active */
    PMG_MSI_SEND_NO_SYNTH_MSI                   = 0x08,  /**< MSI Send bail due to MSI not enable or MSI address not assign */
    PMG_MSI_SEND_WAIT_P2M_FIFO_TIMEOUT          = 0x09,  /**< MSI Send bail due to HW p2m resource is busy */

    PMG_MSI_SEND_DPC_NOTIFY_HOST_LINK_DOWN      = 0x0A,  /**< MSI Send bail due to host port link down */
    PMG_MSI_SEND_DPC_NOTIFY_DPC_CTRL_INT_OFF    = 0x0B,  /**< MSI Send bail out due to Synthetic DSP DPC Control Interrupt is off */
    PMG_MSI_SEND_DPC_NOTIFY_OTHER_INT_ACTIVE    = 0x0C,  /**< MSI Send bail out due to Synthetic DSP Slot Control other interrupt active */

    PMG_MSI_SEND_INVALID                        = 0xFF   /**< MSI Send status invalid */
} PMG_MSI_SEND_STATUS;


/** PMG failure entry header */
typedef struct _PMG_FAILURE_ENTRY_HEADER
{
    U32 TimestampHigh;                        /**< Timestamp when failure occurs */
    U32 TimestampLow;                         /**< Timestamp when failure occurs */
    U8  FailureCategory;                      /**< Failure Category, PMG_FAILURE_CATEGORY */
    U8  Location;                             /**< Location where failure is detected, PMG_INSERT_REMOVE_SM_LOC */
    U8  EntryLengthInDw;                      /**< Payload size in DWORD excluding header */
    U8  Reserved;
} PMG_FAILURE_ENTRY_HEADER;


/** PMG Hot Plug failure entry */
typedef struct _PMG_HOT_PLUG_FAILURE_ENTRY
{
    PMG_FAILURE_ENTRY_HEADER Hdr;             /**< Failure Entry Header, refer to PMG_FAILURE_ENTRY_HEADER */
    U8                       DevBus;          /**< Device Bus when the failure entry is generated */
    U8                       DevSlot;         /**< Device Slot when the failure entry is generated */
    U8                       DevFunc;         /**< Device Func when the failure entry is generated */
    U8                       DevParentBus;    /**< Device Parent Bus when the failure entry is generated */
    U8                       DevParentSlot;   /**< Device Parent Slot when the failure entry is generated */
    U8                       DevParentFunc;   /**< Device Parent Func when the failure entry is generated */
    U16                      Reserved;
    U32                      Value0;          /**< Value0, usage depends on FailureCategory and Location */
    U32                      Value1;          /**< Value1, usage depends on FailureCategory and Location */
    U32                      Value2;          /**< Value2, usage depends on FailureCategory and Location */
    U32                      Value3;          /**< Value3, usage depends on FailureCategory and Location */
    U32                      Value4;          /**< Value4, usage depends on FailureCategory and Location */
} PMG_HOT_PLUG_FAILURE_ENTRY, *PTR_PMG_HOT_PLUG_FAILURE_ENTRY;


/* Counter types for the CLI 'seedCounters' command */
typedef enum _PMG_COUNTER_TYPE
{
    PMG_COUNTER_TYPE_ISR,
    PMG_COUNTER_TYPE_PERF
} PMG_COUNTER_TYPE;

/** Supported methods to source the switch instance id information */
typedef enum _PMG_FW_INSTANCE_ID_TYPE
{
    PMG_FW_UPDATE_DISABLED_INSTANCE_ID = 0, /**< Feature is not used, default InstanceId is 0 */
    PMG_FW_UPDATE_SW_INSTANCE_ID       = 1, /**< Software based InstanceId */
    PMG_FW_UPDATE_GPIO_INSTANCE_ID     = 2  /**< GPIO pin based InstanceId */
} PMG_FW_INSTANCE_ID_TYPE;


/** Bitmask for identifying which Performance data to
 *  be collected specified in the request */
typedef struct _PERF_MASK
{
    union
    {
        U32 PerfDataBitmask;
        struct
        {
            U32 InPostedHeader      :1;
            U32 InPostedDW          :1;
            U32 InNonPostedHeader   :1;
            U32 InNonPostedDW       :1;
            U32 InCplHeader         :1;
            U32 InCplDW             :1;
            U32 InDllp              :1;
            U32 Reserved            :1;
            U32 Reserved1           :8;
            U32 EgPostedHeader      :1;
            U32 EgPostedDW          :1;
            U32 EgNonPostedHeader   :1;
            U32 EgNonPostedDW       :1;
            U32 EgCplHeader         :1;
            U32 EgCplDW             :1;
            U32 EgDllp              :1;
            U32 Reserved2           :1;
            U32 Reserved3           :8;
        } b;
    } u;
} PERF_MASK;

/** Task Scheduler parameters:
 *  Collect performance monitoring data */
typedef struct _PMG_PARAMS_PERF_MONITOR
{
    U32 Iterations;         /**< Number of iterations */
    U32 Interval;           /**< Interval to probe data in ms */
    PERF_MASK PerfMask;     /**< Mask for requested performance registers */
    U32 NumOfPorts : 8;     /**< Number of ports to sample data for */
    U32 Reserved   : 24;    /**< Reserved */
    U32 PortMask[5];        /**< PortMask */
    U32 Reserved1[6];       /**< Reserved */
} PMG_PARAMS_PERF_MONITOR;


/** @} */

#endif /* !defined PMG_TYPES_H */
