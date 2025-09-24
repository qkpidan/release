/***************************************************************************
 *                                                                         *
 *  (c) 2008-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliWorkarounds.h
 *          Title:  HAL Work Around for Hardware Bugs
 *     Programmer:
 *  Creation Date:   Jan 20, 2021
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  03/07/24  LT    DCSG01649883: Add HW workaround to mask off TIC parity error  
 *  11/23/21  MS    DCSG01080736: Added workaround for Padlength hardware issue
 *  01/20/21  AH    DCSG00436432: Add framework to manage hardware workaround implementation in firmware for different chip versions. 
 *  01/20/21  AH    Initial version adapted from Avenger code.
 *
 *
 * Description
 * ------------
 *  This file contains definitions for hardware workarounds.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_WORKAROUNDS_H
#define _HALI_WORKAROUNDS_H

/* Workaround function entry points: */

/******************************************************************************
 * @Name:            haliWorkaroundsInit()
 *
 * @Description:     Initialize the hardware workaround enable structure.
 *
 * @param           None 
 *
 * @retval          None
 *****************************************************************************/
void haliWorkaroundsInit(void);

/* Workaround macros: */

/*
 * Static workarounds:
 *
 * These can only be handled at build time. A dynamic workaround _MUST_ be used
 * if possible.
 */

/*
 * Each workaround _MUST_ have a detailed header describing the bug or feature.
 * If it is a bug, it must include the CQ HWBug number that HW uses to refer to
 * the bug. For third party issues, include the third party tracking number.
 *
 * Follow the comment format for dynamic workarounds, with the understanding
 * that this can impact components instead of chips.
 */


/*
 * Dynamic workarounds:
 *
 * These can be checked at runtime.
 */

typedef struct _SWITCH_HW_WORKAROUNDS_RUNTIME {
    U32 DmaParityErrorDisable                   : 1;  /* 0   DMA_PARITY_ERROR_DISABLE */
    U32 IncorrectSubSystemID                    : 1;  /* 1   INCORRECT_SUB_SYSTEM_ID */
    U32 PadLenSysDma                            : 1;  /* 2   SysDma Pad length issue */
    U32 TicNptagParityError                     : 1;  /* 3   TIC Nptag Parity Error */

    /* Note: Don't forget to add initialization values to gSwitchHwWorkaroundRuntimeMatrix in workarounds.c! */
    U32 LastDummyEntry                          : 1;  /* 4   Put all workarounds before this one! */
    U32 reserved                                : 27; /* for future use */
} SWITCH_HW_WORKAROUNDS_RUNTIME;

typedef enum
{
    SWITCH_HW_WORKAROUNDS_ATLAS2_A0                  = 0, /* Index for the work-arounds for Atlas2 A0 parts */
    SWITCH_HW_WORKAROUNDS_ATLAS2_B0                  = 1, /* Index for the work-arounds for Atlas2 B0 parts */
    SWITCH_HW_WORKAROUNDS_NUM_REVISION                    /* Always one greater than the last revision level */
} SWITCH_HW_WORKAROUNDS_ENUM;


/*
 * Structure to count workarounds taken. Can be used to audit workarounds
 * taken. For IO Path workarounds, counting can be skipped if it would be
 * believed to negatively impact performance.
 */

typedef struct _SWITCH_HW_WORKAROUNDS_COUNT {
    U32 DmaParityErrorDisable;                   /* 0   DMA_ENGINE_DIF_ERRORS */
    U32 IncorrectSubSystemID;                    /* 1   INCORRECT_SUB_SYSTEM_ID */
    U32 PadLenSysDma;                            /* 2   SysDma Pad length issue */
    U32 TicNptagParityError;                     /* 3   TIC Nptag Parity Error */
} SWITCH_HW_WORKAROUNDS_COUNT;

extern SWITCH_HW_WORKAROUNDS_RUNTIME        gSwitchHwWorkAroundRuntimeEnable;
extern SWITCH_HW_WORKAROUNDS_COUNT          gSwitchHwWorkaroundsCount;


/*
 * Each workaround _MUST_ have a detailed header describing the bug or feature.
 * If it is a bug, it must include the CQ _PARENT_ HWBug number that HW uses to
 * refer to the bug. It is important to include the parent as HWBugs often
 * appear in multiple chips.
 *
 * NOTE: We are periodically audited on our workaround compliance, this header
 * is a source for proving compliance.
 */

/*
 * Here is the template for each workaround entry. When creating a dynamic
 * entry, follow this process:
 *
 * 1. Add an entry for the new workaround to SWITCH_HW_WORKAROUNDS_RUNTIME.
 * 2. Add entries for the new workaround bit to all of the entries in
 * gSwitchHwWorkaroundRuntimeMatrix in workarounds.c.
 * 3. Create a new workaround entry in this file with a complete comment block
 * and the required defines.
 * 4. Surround any code for the workaround with
 *      #if SWITCH_WORKAROUND_XXX_COMPILED_IN
 * 5. Surround the execution flow for any code for the workaround with
 *      if (SWITCH_WORKAROUND_XXX)
 */

/* Chips affected:
 *      Fixed in :
 * HWBugParentCQ :
 * CQ Activity   :
 *
 * Description   :
 *
 * To Reproduce  :
 *
 * Workaround    :
 *
 * Any defines/macros required to implement the workaround. Note that the
 * workarounds use #if, not #ifdef.
 *
 * #if defined(COMPILE IN CRITERIA)
 * #define SWITCH_WORKAROUND_XXX_COMPILED_IN 1
 * #endif
 * #if defined(SWITCH_WORKAROUND_XXX_COMPILED_IN)
 * #define SWITCH_WORKAROUND_XXX    (Matrix Variable)
 * #else
 * #define SWITCH_WORKAROUND_XXX    FALSE
 * #endif
 */


/******************************************************************************
 * Start workaround documentation.
*******************************************************************************/

/*
 * Chips affected: Atlas2 A0
 *      Fixed in : Atlas2 B0
 * HWBugParentCQ : DCSG00952855
 * CQ Activity   : DCSG00946481
 *
 * Description   : Atlas2A0 false detects SysDMA parity error and SysDMA error
 *                 if SysDMA transmits any non-posted TLP on the PCIe side right
 *                 after power on reset deassertion. If the first SysDMA generated TLP
 *                 is a posted TLP, then there is no issue. 
 *
 * To Reproduce  : Atlas2A0 false reports SysDma errors if SysDMA initiates any non-posted TLP as a first SysDMA generated TLP.
 *
 * Workaround    :
 * Use any one of the following workarounds  
 *
 * 1. Use the Factory provided SBR image which initiates a posted TLP using SysDMA. 
 *    Here is the SBR image content which initiates SysDMA posted TLP.
 *          0x6080_0004    -> 0x10_0003
 *          0x6000_1200  -> 0x70_0000
 *          0x6000_1208 -> 0xC000_0000
 *          0x6000_1210   -> 0x10                       
 *          0x6000_1214   -> 0x8000_00F0
 *          0x6000_1204    -> 0x0
 *          0x6000_1204    -> 0x0 
 *          0x6000_1204    -> 0x0 
 *          0x6000_1204    -> 0x0 
 *          0x6000_1204    -> 0x0 
 *          0x6000_1204    -> 0x0     
 *          0x6000_121c  -> 0x2
 *          0x6000_121c  -> 0x1
 *          0x6080_0004  -> 0x10_0000
 *
 * 2. Firmware initiates a memory write TLP as a first SysDMA generated TLP
 *    (before setting the master_enable command register bits).
 *    Maverick simply drops this TLP, since bus_master_enable is 0.
 *    But this memory write TLP is used to initialize the SysDMA RAM
 *    to avoid reporting false parity error.
 *
 * 3. Disable SysDMA Parity handling (0x6000_10F8 bit[7] =1)
 *
 */
#define SWITCH_WORKAROUND_DMA_PARITY_ERROR_DISABLE_COMPILED_IN     (1)

#if defined(SWITCH_WORKAROUND_DMA_PARITY_ERROR_DISABLE_COMPILED_IN)
#define SWITCH_WORKAROUND_DMA_PARITY_ERROR_DISABLE()               (gSwitchHwWorkAroundRuntimeEnable.DmaParityErrorDisable)
#define SWITCH_WORKAROUND_DMA_PARITY_ERROR_DISABLE_COUNT()         (gSwitchHwWorkaroundsCount.DmaParityErrorDisable++)
#else
#define SWITCH_WORKAROUND_DMA_PARITY_ERROR_DISABLE()               FALSE
#define SWITCH_WORKAROUND_DMA_PARITY_ERROR_DISABLE_COUNT()         {}
#endif



/*
 * Chips affected: Atlas2 A0
 *      Fixed in : Atlas2 B0
 * HWBugParentCQ : DCSG00988329
 * CQ Activity   : DCSG00987602
 *
 * Description   : Atlas2A0 Subsystem ID doesn't specify the device configuration correctly.
 *                 Atlas2A0 configuration space register offset B7C[31:16] doesn't specify the device configuration as expected.
 *
 * To Reproduce  : Atlas2A0 reports the incorrect lanes on reading chip ID from Hardwired Rev Id Register (608F_FB7Ch[31:16])
 *
 * Workaround    :
 *                 Get Chip ID from PCIe VSEC of GEP parent DS port (608F_FB7Ch[31:16]):
 *                 When Atlas2A0 csr_B7C[31:16] = 0x0128, it is actually the 144 lane device.
 *                 When Atlas2A0 csr_B7C[31:16] = 0x0096, it is actually the 136 lane device.
 *                 When AtlasA0 csr_B7C[31:16] = 0x0080, it is actually the 104 lane device.
 *                 When AtlasA0 csr_B7C[31:16] = 0x0064, it is actually the 88 lane device.
 *                 When AtlasA0 csr_B7C[31:16] = 0x0048, it is actually the 72 lane device.
 */
#define SWITCH_WORKAROUND_INCORRECT_SUB_SYSTEM_ID_COMPILED_IN     (1)

#if defined(SWITCH_WORKAROUND_INCORRECT_SUB_SYSTEM_ID_COMPILED_IN)
#define SWITCH_WORKAROUND_INCORRECT_SUB_SYSTEM_ID()               (gSwitchHwWorkAroundRuntimeEnable.IncorrectSubSystemID)
#define SWITCH_WORKAROUND_INCORRECT_SUB_SYSTEM_ID_COUNT()         (gSwitchHwWorkaroundsCount.IncorrectSubSystemID++)
#else
#define SWITCH_WORKAROUND_INCORRECT_SUB_SYSTEM_ID()               FALSE
#define SWITCH_WORKAROUND_INCORRECT_SUB_SYSTEM_ID_COUNT()         {}
#endif



/*
 * Chips affected: Atlas2 A0
 *      Fixed in : Atlas2 B0
 * HWBugParentCQ : DCSG01001392
 * CQ Activity   : DCSG01001198
 *
 * Description   : Atlas2 A0: Unable to configure PCIe Tag (Pad length) byte for Msg TLP from SysDMA (on A0 boards)
 *
 * To Reproduce  : MCTP (PCIe-VDM) Discovery will not happen successfully on BMC Emulator and Host BMCs. 
 *
 * Workaround    :
 *                 Pad length bits are added to MCTP Base header reserved bits.
 *                 BMC Emulator firmware also added this workaround.
 *                 With workarounds in Atlas firmware and BMC emulator,
 *                 both the ends will check padlenth values in MCTP base header reserved bits.
 *                 Based on this MCTP(PCIe-VDM) discovery is performed.
 */
#define SWITCH_WORKAROUND_SYSDMA_PADLEN_NOT_SET_COMPILED_IN     (1)

#if defined(SWITCH_WORKAROUND_SYSDMA_PADLEN_NOT_SET_COMPILED_IN)
#define SWITCH_WORKAROUND_SYSDMA_PADLEN_NOT_SET()               (gSwitchHwWorkAroundRuntimeEnable.PadLenSysDma)
#define SWITCH_WORKAROUND_SYSDMA_PADLEN_NOT_SET_COUNT()         (gSwitchHwWorkaroundsCount.PadLenSysDma++)
#else
#define SWITCH_WORKAROUND_SYSDMA_PADLEN_NOT_SET()               FALSE
#define SWITCH_WORKAROUND_SYSDMA_PADLEN_NOT_SET_COUNT()         {}
#endif


/*
 * Chips affected: Atlas2 B0
 *      Fixed in : None
 * HWBugParentCQ : DCSG01649868
 * CQ Activity   : DCSG01649883
 *
 * Description   : Atlas2 B0: TIC NPTAG parity error was triggered for link down of the switch port without PERST assertion
 *
 * To Reproduce  : Reboot server without PERST assertion to the switch upstream port
 *
 * Workaround    : Mask the TIC NPTAG parity error for all the stations
 *                 
 */
#define SWITCH_WORKAROUND_TIC_NPTAG_PARITY_ERR_COMPILED_IN     (1)

#if defined(SWITCH_WORKAROUND_TIC_NPTAG_PARITY_ERR_COMPILED_IN)
#define SWITCH_WORKAROUND_TIC_NPTAG_PARITY_ERR()               (gSwitchHwWorkAroundRuntimeEnable.TicNptagParityError)
#define SWITCH_WORKAROUND_TIC_NPTAG_PARITY_ERR_COUNT()         (gSwitchHwWorkaroundsCount.TicNptagParityError++)
#else
#define SWITCH_WORKAROUND_TIC_NPTAG_PARITY_ERR()               FALSE
#define SWITCH_WORKAROUND_TIC_NPTAG_PARITY_ERR_COUNT()         {}
#endif

#endif // _HALI_WORKAROUNDS_H
