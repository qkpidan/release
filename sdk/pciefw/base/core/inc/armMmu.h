/***************************************************************************
 *                                                                         *
 *  (c) 2020-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  armMmu.h
 *          Title:  Arm cache and MMU handling definitions
 *     Programmer:
 *  Creation Date:  Aug 20, 2020
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  08/18/23  PT    DCSG01379926: Changes for ramdebug compilation
 *  02/03/23  MS    DCSG01429403: CSET DCSG01413953: Added non-secured uncached memory map macros
 *  12/05/22  PT    DCSG01314154: Changes for integrating SMM
 *  11/11/22  LT    DCSG01320558: Put the cached memory region to inner shareable
 *                                for ACP design
 *  11/04/22  VP    DCSG01321708: Add macro to compute PSW base address from station
 *  10/21/22  JA    DCSG01335161: Add defines for L1/L2 cache line size
 *  05/16/22  LT    DCSG01054702: Add fault handler for MMU initialization failure
 *  03/16/22  LT    DCSG01160935: Coverity fix: Remove the unused function
 *                  armMmuMap to avoid coverity issue
 *  08/13/21  LT    DCSG01003709: Update MMU new design: configure MMU without
                    disable/enable at the middle of the boot
 *  06/24/21  PS    DCSG00965004: Add separate MMU entries for SPI0 and SPI1
 *  05/19/21  VP    DCSG00961679: Configure flash mem with WB+RA+WA attributes
 *  12/9/20   PS    DCSG00332791: Update SPI0/SPI1 Flash region Size
 *  11/12/20  VP    DCSG00324014: Add MMU entry for SPI0-CS0 uncached region
 *  08/20/20  SR    DCSG00315994: Initial version
 *
 *
 * Description
 * -----------------------------------------------------------------------
 *  This file contains defines and structures for ARM Cache and MMU
 *  handling routines
 *  This file is newly added in Atlas 2 for MMU enablement and
 *  the content of this file is leveraged from Avenger controller
 *-------------------------------------------------------------------------
 */

#ifndef _ARM_MMU_H
#define _ARM_MMU_H

#ifndef _ARM_LD_SCAT_H
#include "armCpu.h"

typedef U32 PTR_SIZED_INT;
extern UL64 gAtlas2MmuTables[] __attribute__((section("mmu_table"), zero_init));
#endif

#ifndef ARM_MMU_DEBUG_PRINTS
#define ARM_MMU_DEBUG_PRINTS 0
#endif

#define _PACKED_
#define ARM_CLANG_PACKED             __attribute__((packed))

/**
 *  Each MMU region corresponding to one table, and the size of each table is 4K
 *  Below table size covers 21 entries 21 * 4K = 0x15000 defined at ATLAS2_MEM_REGION_TYPE_ENUM.
 *  FW also reserves another 4K to make sure the whole MMU table could be aligned with 4K boundary
 *  when considering the boot_info section defined at link file. To add a new MMU entry,
 *  below size has to be incremented by 4K
 */
#define TTB_SIZE               (0x16000)

/** divide by 8 considering the size of MMU desc is 64 bit */
#define ATLAS2_MMU_TTB_SIZE     ((TTB_SIZE - 0x1000) >> 3)

/** each table entry size is 4k (512 *8) and hence divide TTB size by 12 */
#define ARM_MMU_TABLE_NUM       ((TTB_SIZE - 0x1000) >> 12 )


/*
 * NOTE:  RA = Real Address or address on the AXI bus
 *        EA = Effective Address or the Processor 32-bit virtual address
 *        The below MMU table values are defined in Atlas2 EDS spec
 */

/**  Total OCM size */
#define ATLAS2_HW_MAX_CRAM_SIZE                   (0x800000)

/** Total Secure OCM used by SMM */
/* This is the secure memory footprint of SMM. This should be in sync with
 * SMMI_SECURE_NON_SECURE_MEM_VA_ADDR defined by SMM.
 */
#define ATLAS2_SMM_SECURE_MEM_SIZE                (0xB3000)

#if (RAMDEBUG)
/*
 * For RAMDEBUG, there is no OCM secured by the other core. The entire OCM is
 * owned by the main firmware. As such, map the OCM directly from OCM offset 0
 */

/**  Secure OCM MMU address range */
#define ATLAS2_HW_CRAM_BASE_RA_ADDR               (0x00000000)
#define ATLAS2_HW_CRAM_BASE_EA_ADDR               (0x00000000)
#define ATLAS2_SECURE_RAM_SIZE                    (0)

/* No core-common region as well. Set the size to 0 to reflect the same
 * The location is kept consistent between the ram and flash builds by
 * using ATLAS2_SMM_SECURE_MEM_SIZE as offset from start of OCM (which will
 * also be the start of secure OCM always). This ensures that the SMM code does
 * not need to change between flash and ram builds - smm is not used in ram
 * builds.
 */
/* Core Common OCM */
#define ATLAS2_HW_CORE_COMMON_CRAM_BASE_RA_ADDR   (ATLAS2_HW_CRAM_BASE_RA_ADDR + ATLAS2_SMM_SECURE_MEM_SIZE)
#define ATLAS2_HW_CORE_COMMON_CRAM_BASE_EA_ADDR   (ATLAS2_HW_CORE_COMMON_CRAM_BASE_RA_ADDR)
#define ATLAS2_HW_CORE_COMMON_CRAM_SIZE           (0)

#else /* RAMDEBUG */

/**  Secure OCM MMU address range */
#define ATLAS2_HW_CRAM_BASE_RA_ADDR               (0x00000000)
#define ATLAS2_HW_CRAM_BASE_EA_ADDR               (0x00000000)
#define ATLAS2_SECURE_RAM_SIZE                    (ATLAS2_SMM_SECURE_MEM_SIZE)

/* Core Common OCM */
#define ATLAS2_HW_CORE_COMMON_CRAM_BASE_RA_ADDR   (ATLAS2_HW_CRAM_BASE_RA_ADDR + ATLAS2_SMM_SECURE_MEM_SIZE)
#define ATLAS2_HW_CORE_COMMON_CRAM_BASE_EA_ADDR   (ATLAS2_HW_CORE_COMMON_CRAM_BASE_RA_ADDR)
#define ATLAS2_HW_CORE_COMMON_CRAM_SIZE           (4 * 1024)

#endif /* RAMDEBUG */

/**  Unsecure OCM MMU address range */
#define ATLAS2_UNSECURE_RAM_BASE_RA_ADDR          (ATLAS2_HW_CRAM_BASE_RA_ADDR + ATLAS2_SECURE_RAM_SIZE + ATLAS2_HW_CORE_COMMON_CRAM_SIZE)
#define ATLAS2_UNSECURE_RAM_BASE_EA_ADDR          (ATLAS2_UNSECURE_RAM_BASE_RA_ADDR)
#define ATLAS2_UNSECURE_RAM_SIZE                  (ATLAS2_HW_MAX_CRAM_SIZE - ATLAS2_SECURE_RAM_SIZE)

/** OCM ALIAS non-secure address range (uncached)*/
#define ATLAS2_UNSEC_CRAM_BASE_UNCACHED_RA_ADDR   (0x08000000 + ATLAS2_SECURE_RAM_SIZE + ATLAS2_HW_CORE_COMMON_CRAM_SIZE)
#define ATLAS2_UNSEC_CRAM_BASE_UNCACHED_EA_ADDR   (0x08000000 + ATLAS2_SECURE_RAM_SIZE + ATLAS2_HW_CORE_COMMON_CRAM_SIZE)
#define ATLAS2_UNSEC_MAX_CRAM_UNCACHED_SIZE       (ATLAS2_HW_MAX_CRAM_SIZE - ATLAS2_SECURE_RAM_SIZE - ATLAS2_HW_CORE_COMMON_CRAM_SIZE)

/**  SPI-FLASH (SPI0-CS0) address range */
#define ATLAS2_HW_SPI_FLASH_RA_BASE               (0x10000000)
#define ATLAS2_HW_SPI_FLASH_EA_BASE               (0x10000000)
// SPI0 Boot Flash region is 128MB.
#define ATLAS2_HW_SPI_FLASH_REGION_SIZE           (0x08000000)


/** this compilation macro is defined in .ld files(scat)  for regular FW src code compilation,
 * this macro is undefined .we just want to make sure the address map definitions used in
 * ld files(scat)is refered from a single file so that ld file no need to have its own #define for
 * any address map regions used in there
 */
#ifndef _ARM_LD_SCAT_H

/**  SPI-FLASH (SPI0-CS0) address range (Uncached) */
#define ATLAS2_HW_SPI_FLASH_UNCACHED_RA_BASE      (0x30000000)
#define ATLAS2_HW_SPI_FLASH_UNCACHED_EA_BASE      (0x30000000)
// SPI0 Boot Flash region is 128MB.
#define ATLAS2_HW_SPI_FLASH_UNCACHED_REGION_SIZE  (0x08000000)

/**  OCM ALIAS MMU address range (Uncached) */
#define ATLAS2_HW_CRAM_BASE_UNCACHED_RA_ADDR      (0x08000000)
#define ATLAS2_HW_CRAM_BASE_UNCACHED_EA_ADDR      (0x08000000)
#define ATLAS2_HW_MAX_CRAM_UNCACHED_SIZE          (ATLAS2_HW_MAX_CRAM_SIZE)

/**  SPI-FLASH (SPI0-CS1) address range */

#define ATLAS2_HW_SPI0_CS1_RA_BASE                (0x18000000)
#define ATLAS2_HW_SPI0_CS1_EA_BASE                (0x18000000)
#define ATLAS2_HW_SPI0_CS1_REGION_SIZE            (0x04000000)

/**  SPI-FLASH (SPI0-CS1) address range (Uncached) */

#define ATLAS2_HW_SPI0_CS1_UNCACHED_RA_BASE       (0x38000000)
#define ATLAS2_HW_SPI0_CS1_UNCACHED_EA_BASE       (0x38000000)
#define ATLAS2_HW_SPI0_CS1_UNCACHED_REGION_SIZE   (0x04000000)

/**  SPI-NVSRAM (SPI0-CS2) address range */

#define ATLAS2_HW_SPI0_CS2_RA_BASE                (0x1C000000)
#define ATLAS2_HW_SPI0_CS2_EA_BASE                (0x1C000000)
#define ATLAS2_HW_SPI0_CS2_REGION_SIZE            (0x04000000)


/**  SPI-FLASH (SPI1-CS0) address range */

#define ATLAS2_HW_SPI1_CS0_RA_BASE                (0x20000000)
#define ATLAS2_HW_SPI1_CS0_EA_BASE                (0x20000000)
#define ATLAS2_HW_SPI1_CS0_REGION_SIZE            (0x04000000)

/**  SPI-FLASH (SPI1-CS0) address range (Uncached) */

#define ATLAS2_HW_SPI1_CS0_UNCACHED_RA_BASE       (0x40000000)
#define ATLAS2_HW_SPI1_CS0_UNCACHED_EA_BASE       (0x40000000)
#define ATLAS2_HW_SPI1_CS0_UNCACHED_REGION_SIZE   (0x04000000)

/**  SPI1 NVSRAM(SPI1-CS1) address range */

#define ATLAS2_HW_SPI1_CS1_RA_BASE                (0x24000000)
#define ATLAS2_HW_SPI1_CS1_EA_BASE                (0x24000000)
#define ATLAS2_HW_SPI1_CS1_REGION_SIZE            (0x04000000)


/**  Boot ROM (Secure Boot) address range */

#define ATLAS2_HW_IBR_BOOT_ROM_EA_BASE            (0x29C00000)
#define ATLAS2_HW_IBR_BOOT_ROM_RA_BASE            (0x29C00000)
#define ATLAS2_HW_IBR_BOOT_ROM_SIZE               (0x00200000)

/**  PBAM modules address range */

#define ATLAS2_HW_PBAM_CORES_RA_BASE              (0x2A000000)
#define ATLAS2_HW_PBAM_CORES_EA_BASE              (0x2A000000)
#define ATLAS2_HW_PBAM_SIZE                       (0x00100000)

/**  PSB core registers address range */

#define ATLAS2_HW_PSB_REGS_RA_BASE                (0x60000000)
#define ATLAS2_HW_PSB_REGS_EA_BASE                (0x60000000)
#define ATLAS2_HW_PSB_REGS_SIZE                   (0x02000000)

/**  Coresight debug registers address range */

#define ATLAS2_HW_CS_DBG_REGS_BASE_RA_ADDR        (0x62000000)
#define ATLAS2_HW_CS_DBG_REGS_BASE_EA_ADDR        (0x62000000)
#define ATLAS2_HW_CS_DBG_REGS_SIZE                (0x01000000)

/**  ARM GIC registers address range */

#define ATLAS2_HW_ARMGIC_EA_BASE                  (0x64000000)
#define ATLAS2_HW_ARMGIC_RA_BASE                  (0x64000000)
#define ATLAS2_HW_ARMGIC_SIZE                     (0x00100000)


/** AXI OCM Registers (4 x 256K)
 *  Per Daneil Wu: AXI-OCM's 1MB region is split as follows
 * Slice 0 Secure Reg 128KB
 * Slice 0 non-secure reg 128KB
 * Slice 1 non-secure reg 256KB
 * AXI2APB 512KB
 */

#define ATLAS2_HW_CRAM_REGS_BASE_RA_ADDR          (0x64900000)
#define ATLAS2_HW_CRAM_REGS_BASE_EA_ADDR          (0x64900000)
#define ATLAS2_HW_CRAM_REGS_SIZE                  (0x00100000)

/**  Ethernet module address range */

#define ATLAS2_HW_ETHERNET_EA_BASE                (0x68000000)
#define ATLAS2_HW_ETHERNET_RA_BASE                (0x68000000)
#define ATLAS2_HW_ETHERNET_SIZE                   (0x00100000)

/**  PSW registers address range  total 9 PSW blocks (0-8).each block consume 1 MB each*/

#define ATLAS2_HW_PSW_EA_BASE                     (0x70000000)
#define ATLAS2_HW_PSW_RA_BASE                     (0x70000000)
#define ATLAS2_HW_PSW_SIZE                        (0x00900000)

/** PSW Base Address for a station */
#define ATLAS2_HW_STN_PSW_SIZE                    (0x100000)
#define ATLAS2_HW_STN_PSW_EA_BASE(stn)            (ATLAS2_HW_PSW_EA_BASE + (stn) * ATLAS2_HW_STN_PSW_SIZE)
#define ATLAS2_HW_STN_PSW_RA_BASE(stn)            (ATLAS2_HW_PSW_RA_BASE + (stn) * ATLAS2_HW_STN_PSW_SIZE)

/**  CCR registers address range */

#define ATLAS2_CCR_REGS_EA_BASE                   (0xFFE00000)
#define ATLAS2_CCR_REGS_RA_BASE                   (0xFFE00000)
#define ATLAS2_CCR_REGS_MAP_SIZE                  (0x00200000)

/**  IIC UART Timers registers address range */

#define ATLAS2_HW_APB_CORES_RA_ERPN               (0x00000000)
#define ATLAS2_HW_APB_CORES_RA_BASE               (ATLAS2_HW_PBAM_CORES_EA_BASE)
#define ATLAS2_HW_APB_CORES_EA_BASE               (ATLAS2_HW_PBAM_CORES_EA_BASE)
#define PBAM_APB_BRIDGE_BASE                      (ATLAS2_HW_PBAM_CORES_RA_BASE)
#define PBAM_APB_BRIDGE_SIZE                      (0x1000)

/**  Coresight IPC registers registers address range */

#define ATLAS2_HW_CS_IPC_REGS_BASE_RA_ADDR        (0x64100000)
#define ATLAS2_HW_CS_IPC_REGS_BASE_EA_ADDR        (0x64100000)
#define ATLAS2_HW_CS_IPC_REGS_SIZE                (0x00100000)



/** N O T E before changing this structure
 * One must make like changes to the following areas and subsequent areas associated with them:
 * 1) define a ATLAS2_MEM_REGION_FLAGS_TYPE_xxx flag below
 * 2) add an entry of ATLAS2_MEM_REGION if the memory region is
 *    not defined in the gArmBootBaseMap[] array
 */
typedef enum _ATLAS2_MEM_REGION_TYPE_ENUM
{
    ATLAS2_MEM_REGION_TYPE_UNKNOWN      = 0 ,    /**< MEM_REGIONS_TYPE UNKNOWN_DUMMY_ENTRY */
    ATLAS2_MEM_REGION_TYPE_BOOT_ROM         ,    /**< MEM_REGIONS_TYPE FOR IBR */
    ATLAS2_MEM_REGION_TYPE_CCR              ,    /**< MEM_REGIONS_TYPE FOR CCR */
    ATLAS2_MEM_REGION_TYPE_CRAM_CFG         ,    /**< MEM_REGIONS_TYPE OCM_CONFIG_REG */
    ATLAS2_MEM_REGION_TYPE_GIC              ,    /**< MEM_REGIONS_TYPE FOR A15 GIC */
    ATLAS2_MEM_REGION_TYPE_PSB0             ,    /**< MEM_REGIONS_TYPE FOR IBR */
    ATLAS2_MEM_REGION_TYPE_PBAM             ,    /**< MEM_REGIONS_TYPE FOR PSB CORE */
    ATLAS2_MEM_REGION_TYPE_CS_DBG           ,    /**< MEM_REGIONS_TYPE FOR CORESIGHT DBG */
    ATLAS2_MEM_REGION_TYPE_NVSRAM_SPI0      ,    /**< MEM_REGIONS_TYPE FOR SPI0 NVSRAM */
    ATLAS2_MEM_REGION_TYPE_NVSRAM_SPI1      ,    /**< MEM_REGIONS_TYPE FOR SPI1 NVSRAM */
    ATLAS2_MEM_REGION_TYPE_SPI0_CS1         ,    /**< MEM_REGIONS_TYPE FOR SPI0 CS1 FLASH */
    ATLAS2_MEM_REGION_TYPE_SPI0_CS1_UNCACHED,    /**< MEM_REGIONS_TYPE FOR SPI0 CS1 FLASH (ALIAS) */
    ATLAS2_MEM_REGION_TYPE_SPI1_CS0         ,    /**< MEM_REGIONS_TYPE FOR SPI1 CS0 FLASH */
    ATLAS2_MEM_REGION_TYPE_SPI1_CS0_UNCACHED,    /**< MEM_REGIONS_TYPE FOR SPI1 CS0 FLASH (ALIAS) */
    ATLAS2_MEM_REGION_TYPE_SPI              ,    /**< MEM_REGIONS_TYPE FOR SPI FLASH */
    ATLAS2_MEM_REGION_TYPE_SPI_UNCACHED     ,    /**< MEM_REGIONS_TYPE FOR SPI FLASH (ALIAS) */
    ATLAS2_MEM_REGION_TYPE_CRAM_CC          ,    /**< MEM_REGIONS_TYPE FOR OCM core common */
    ATLAS2_MEM_REGION_TYPE_NON_SECURE_CRAM  ,    /**< MEM_REGIONS_TYPE FOR NON SECURE OCM */
    ATLAS2_MEM_REGION_TYPE_CRAM_UNCACHED    ,    /**< MEM_REGIONS_TYPE FOR OCM (ALIAS) */
    ATLAS2_MEM_REGION_TYPE_SDK_DATA         ,    /**< MEM_REGIONS_TYPE FOR SDK Data */
    ATLAS2_MEM_REGION_TYPE_ETHERNET         ,    /**< MEM_REGIONS_TYPE FOR ETHERNET */
    ATLAS2_MEM_REGION_TYPE_PSW              ,    /**< MEM_REGIONS_TYPE FOR PSW */
    ATLAS2_MEM_REGION_TYPE_MAX                   /**< MEM_REGIONS_TYPE_MAX_END */
} ATLAS2_MEM_REGION_TYPE_ENUM;


#define ATLAS2_MEM_REGION_FLAGS_TYPE_MASK       (0xFF000000)
#define ATLAS2_MEM_REGION_FLAGS_TYPE_SHIFT      (24)
#define ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(X)     ((U32)(X)<<ATLAS2_MEM_REGION_FLAGS_TYPE_SHIFT)
#define ATLAS2_MEM_REGION_FLAGS_TYPE_GET_VAL(X) ((U32)((X) & ATLAS2_MEM_REGION_FLAGS_TYPE_MASK)>>ATLAS2_MEM_REGION_FLAGS_TYPE_SHIFT)

/** ATLAS2_MEM_REGION_FLAGS for each MEM REGION TYPEs defined in ATLAS2_MEM_REGION_TYPE_ENUM*/

#define ATLAS2_MEM_REGION_FLAGS_TYPE_OCM_CORE_COMMON      ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_CRAM_CC           )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_NON_SECURE_OCM       ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_NON_SECURE_CRAM   )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_OCM_UNCACHED         ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_CRAM_UNCACHED     )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_BOOT_ROM             ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_BOOT_ROM          )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_PSB0                 ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_PSB0              )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_PBAM                 ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_PBAM              )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_NVSRAM_SPI0          ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_NVSRAM_SPI0       )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_NVSRAM_SPI1          ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_NVSRAM_SPI1       )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_SPI0_CS1             ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_SPI0_CS1          )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_SPI0_CS1_UNCACHED    ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_SPI0_CS1_UNCACHED )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_SPI1_CS0             ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_SPI1_CS0          )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_SPI1_CS0_UNCACHED    ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_SPI1_CS0_UNCACHED )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_SPI                  ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_SPI               )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_SPI_UNCACHED         ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_SPI_UNCACHED      )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_CS_DBG               ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_CS_DBG            )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_GIC                  ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_GIC               )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_CRAM_CFG             ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_CRAM_CFG          )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_SDK_DATA             ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_SDK_DATA          )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_CCR                  ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_CCR               )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_ETHERNET             ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_ETHERNET          )
#define ATLAS2_MEM_REGION_FLAGS_TYPE_PSW                  ATLAS2_MEM_REGION_FLAGS_TYPE_VAL(ATLAS2_MEM_REGION_TYPE_PSW               )


#define  ATLAS2_MEMORY_ATTRIBUTE_ACCESS_SPEED_REQUIRED_FAST   0x01 /**< Memory must be allocated in the fastest memory region. */

/** Memory must be in a region that is safe for DMA operations. For instance, the effective address and
 * the real address of the memory must be identical.
 * @note This was previously called IOPI_MEM_REGION_DMABLE.
 */
#define  ATLAS2_MEMORY_ATTRIBUTE_DMA_ABLE                     0x10


/** @brief Indicates this memory region is requested to have caching enabled.
 *
 * @note If locked data cache is supported the user MUST NOT do a generic data
 *       cache flush. non-cached - no flushing necessary before hardware access.
 */
#define  ATLAS2_MEMORY_ATTRIBUTE_CACHED                       0x40


#define ATLAS2_MEM_FAST               ((U32)ATLAS2_MEMORY_ATTRIBUTE_ACCESS_SPEED_REQUIRED_FAST) /**< @deprecated Must have fast memory. */


#define ARM_MMU_LONG_BLOCK_PARAM_FLAGS_TYPE_MASK     (0x0001)    /* 1: target is the block, 0: target is the table entry */
#define ARM_MMU_LONG_BLOCK_PARAM_FLAGS_TYPE_BLOCK       (0x1)
#define ARM_MMU_LONG_BLOCK_PARAM_FLAGS_TYPE_TABLE       (0x0)


/** these are the first and second level sizes for A15
 * NOTE: First level 1GB up to 512GB.
 * Second 2MB up to 1GB unless you skip a level
*/
#define ARM_MMU_LONG_MAX_LEVELS       3             /**< max table levels supported */
#define ARM_MMU_LONG_MAX_TABLE_LEVEL  1             /**< max table level (referenced to zero) */
#define ARM_MMU_LONG_LEVEL_INDENT     2             /**< spaces used to indicate level in dump */
#define ARM_MMU_LONG_BLOCK_1G         (0x40000000)
#define ARM_MMU_LONG_BLOCK_2MB        (0x00200000)
#define ARM_MMU_LONG_BLOCK_1G_MAX     (4)           /**< spec says 512 but only need 4G for 32 bit*/
#define ARM_MMU_LONG_BLOCK_2MB_MAX    (ARM_MMU_LONG_BLOCK_1G/ARM_MMU_LONG_BLOCK_2MB)

#define ARM_MMU_LONG_BLOCK_4K         (0x0000000000001000)
#define ARM_MMU_LONG_4K_LEV3_MAX      (ARM_MMU_LONG_BLOCK_2MB/ARM_MMU_LONG_BLOCK_4K) /**< bits 20:12 512 Entries */
#define ARM_MMU_LONG_MAX_ELEMENTS     (ARM_MMU_LONG_4K_LEV3_MAX)    /**< Max of all levels is 512 */

/** I'd like to use sizeof(ARM_MMU_LONG_BLOCK_DESCRIPTOR) here instead of 8 but this is used in assembly so */
#define ARM_MMU_TABLE_SIZE         (8*ARM_MMU_LONG_MAX_ELEMENTS) /* 0x200*8=0x1000=4K*/
#define ARM_MMU_TABLE_NUM_PREALLOC (0) /* Number preallocated by assembly language */
#define ARM_MMU_TABLES_SIZE        (ARM_MMU_TABLE_SIZE * ARM_MMU_TABLE_NUM)

#define armMmuTableSize(LEVEL)  ((LEVEL < ARM_MMU_LONG_MAX_LEVELS)?&gArmMmuTableSizes[LEVEL]:NULL)

#define MMU_MIN_PAGE_SIZE           (gArmMmuTableSizes[ARM_MMU_LONG_MAX_LEVELS-1].ElementSize)



/** These are the long descriptor defines we SHOULD use Types for levels 1 and 2 */
#define ARM_MMU_LONG_BLOCK_DESC_TYPE_MASK         (0x00000003)
#define ARM_MMU_LONG_BLOCK_DESC_TYPE_IGNORE       (0x00000000)
#define ARM_MMU_LONG_BLOCK_DESC_TYPE_BLOCK        (0x00000001)
#define ARM_MMU_LONG_BLOCK_DESC_TYPE_RESERVE      (0x00000002)
#define ARM_MMU_LONG_BLOCK_DESC_TYPE_TABLE        (0x00000003)

/** Types for third level 4KB */
#define ARM_MMU_LONG_BLOCK_DESC_TYPE3_IGNORE0     (0x00000000)
#define ARM_MMU_LONG_BLOCK_DESC_TYPE3_RESERVE     (0x00000001)
#define ARM_MMU_LONG_BLOCK_DESC_TYPE3_IGNORE1     (0x00000002)
#define ARM_MMU_LONG_BLOCK_DESC_TYPE3_BLOCK       (0x00000003)

#define ARM_MMU_LONG_BLOCK_DESC_LOWER_ATTRIB      (0x00000FFC)
#define ARM_MMU_LONG_BLOCK_DESC_ATTR_INDEX        (0x0000001C)  /**< attributes for the memory region (see MAIR) */
#define ARM_MMU_LONG_BLOCK_DESC_ATTR_INDEX_SH     (2)
#define ARM_MMU_LONG_BLOCK_DESC_ATTR_MAIR0        (0x00000000)  /**< Use Memory Attr Ind Reg 0  (0-3) */
#define ARM_MMU_LONG_BLOCK_DESC_ATTR_MAIR1        (0x00000010)  /**< Use Memory Attr Ind Reg 1  (4-7) */
#define ARM_MMU_LONG_BLOCK_DESC_NS                (0x00000020)  /**< non-secure */
#define ARM_MMU_LONG_BLOCK_DESC_AP_MASK           (0x000000C0)
#define ARM_MMU_LONG_BLOCK_DESC_AP_SH             (6)
#define ARM_MMU_LONG_BLOCK_DESC_AP_RW_PL1         (0x00)
#define ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY         (0x40)
#define ARM_MMU_LONG_BLOCK_DESC_AP_RO_PL1         (0x80)
#define ARM_MMU_LONG_BLOCK_DESC_AP_RO_ANY         (0xC0)

#define ARM_MMU_LONG_BLOCK_DESC_SH_MASK           (0x00000300)    /**< Shareability */
#define ARM_MMU_LONG_BLOCK_DESC_SH_SHIFT          (8)
#define ARM_MMU_LONG_BLOCK_DESC_SH_NOT_SHARED     (0x000000)
#define ARM_MMU_LONG_BLOCK_DESC_SH_BAD_STATE      (0x000100)
#define ARM_MMU_LONG_BLOCK_DESC_SH_OUTER          (0x000200)
#define ARM_MMU_LONG_BLOCK_DESC_SH_INNER          (0x000300)
#define ARM_MMU_LONG_BLOCK_DESC_AF                (0x00000400)    /**< Access Flag */
#define ARM_MMU_LONG_BLOCK_DESC_nG                (0x00000800)      /* Not Global */

#define ARM_MMU_LONG_BLOCK_DESC_PHYADDR_MASK  (0x000000FFFFFFF000)
#define ARM_MMU_LONG_BLOCK_DESC_PHYADDR_MASK1 (0x000000FFC0000000)    /**< 1st level 1GB [39:30] */
#define ARM_MMU_LONG_BLOCK_DESC_PHYADDR_MASK2 (0x000000FFFFE00000)    /**< 2nd level 2MB [39:21] */
#define ARM_MMU_LONG_BLOCK_DESC_PHYADDR_MASK3 (0x000000FFFFFFF000)    /**< 3rd level 4K  [39:12] */

#define ARM_MMU_LONG_BLOCK_DESC_PHYADDR_HI    (0x000000FF)
#define ARM_MMU_LONG_BLOCK_DESC_SBZ2          (0x000FFF00)
#define ARM_MMU_LONG_BLOCK_DESC_UPPER_ATTRIB  (0xFFF00000)
#define ARM_MMU_LONG_BLOCK_DESC_CONTIG_HINT   (0x00100000)
#define ARM_MMU_LONG_BLOCK_DESC_CONTIG_SIZE   (16)              /* Number of contiguous entries and alignment value */
#define ARM_MMU_LONG_BLOCK_DESC_CONTIG_HINT_LL (0x0010000000000000)

#define ARM_MMU_LONG_BLOCK_DESC_PXN           (0x00200000)
#define ARM_MMU_LONG_BLOCK_DESC_PXN_LL        (0x0020000000000000)
#define ARM_MMU_LONG_BLOCK_DESC_XN            (0x00400000)
#define ARM_MMU_LONG_BLOCK_DESC_XN_LL         (0x0040000000000000)
#define ARM_MMU_LONG_BLOCK_DESC_XN_MASK       (0x00600000)


#define ARM_MMU_LONG_BLOCK_DESC_NO_EXEC       (ARM_MMU_LONG_BLOCK_DESC_PXN | ARM_MMU_LONG_BLOCK_DESC_XN)
#define ARM_MMU_LONG_BLOCK_DESC_NO_EXEC_LL    ((UL64)ARM_MMU_LONG_BLOCK_DESC_NO_EXEC<<32)


#define ARM_MMU_LONG_BLOCK_DESC_CODE_INDEX      (0)    /**< MAIR index for flash memory        */
#define ARM_MMU_LONG_BLOCK_DESC_MEM_INDEX       (1)    /**< MAIR index for OCM cached memory   */
#define ARM_MMU_LONG_BLOCK_DESC_DEV_INDEX       (2)    /**< MAIR index for device memory       */
#define ARM_MMU_LONG_BLOCK_DESC_MEMUNCH_INDEX   (3)    /**< MAIR index for OCM uncached memory */

#define ARM_MMU_LONG_BLOCK_DESC_MAX_INDEX       (ARM_MMU_LONG_BLOCK_DESC_MEMUNCH_INDEX)
#define ARM_MMU_LONG_BLOCK_DESC_UNDEF_INDEX     (ARM_MMU_LONG_BLOCK_DESC_MEMUNCH_INDEX+1)

#define ARM_MMU_LONG_BLOCK_DESC_BASE_MSW      (ARM_MMU_LONG_BLOCK_DESC_NO_EXEC)
/** Memory using these attributes are non-coherent for performance purposes */
#define ARM_MMU_LONG_BLOCK_DESC_BASE_PROP     (ARM_MMU_LONG_BLOCK_DESC_SH_NOT_SHARED | ARM_MMU_LONG_BLOCK_DESC_AF | ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)
#define ARM_MMU_LONG_BLOCK_DESC_BASE          (ARM_MMU_LONG_BLOCK_DESC_BASE_PROP | ARM_MMU_LONG_BLOCK_DESC_TYPE_BLOCK)
#define ARM_MMU_LONG_BLOCK_DESC_BASE3         (ARM_MMU_LONG_BLOCK_DESC_BASE_PROP | ARM_MMU_LONG_BLOCK_DESC_TYPE3_BLOCK)
/** Memory using these attributes are coherent (broadcast enabled due to outer shared) */
/*
 * Use inner shareable when ACP is enabled, as PD didn't verify outer shareable case.
 * So here just for safe, firmware switches to use inner shareable, which is valid for
 * Atlas2 as both L1&L2 cache are in the same cluster
 */
#define ARM_MMU_LONG_BLOCK_DESC_BASE_PROP_COH (ARM_MMU_LONG_BLOCK_DESC_SH_INNER | ARM_MMU_LONG_BLOCK_DESC_AF | ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)
#define ARM_MMU_LONG_BLOCK_DESC_BASE_COH      (ARM_MMU_LONG_BLOCK_DESC_BASE_PROP_COH | ARM_MMU_LONG_BLOCK_DESC_TYPE_BLOCK)
#define ARM_MMU_LONG_BLOCK_DESC_BASE3_COH     (ARM_MMU_LONG_BLOCK_DESC_BASE_PROP_COH | ARM_MMU_LONG_BLOCK_DESC_TYPE3_BLOCK)
#define ARM_MMU_LONG_BLOCK_DESC_CODE_BASE     (ARM_MMU_LONG_BLOCK_DESC_BASE | (ARM_MMU_LONG_BLOCK_DESC_CODE_INDEX << ARM_MMU_LONG_BLOCK_DESC_ATTR_INDEX_SH))
#define ARM_MMU_LONG_BLOCK_DESC_MEM_BASE      (ARM_MMU_LONG_BLOCK_DESC_NO_EXEC_LL | (ARM_MMU_LONG_BLOCK_DESC_BASE_COH | (ARM_MMU_LONG_BLOCK_DESC_MEM_INDEX << ARM_MMU_LONG_BLOCK_DESC_ATTR_INDEX_SH)))
#define ARM_MMU_LONG_BLOCK_DESC_MEMUNCH_BASE  (ARM_MMU_LONG_BLOCK_DESC_NO_EXEC_LL | (ARM_MMU_LONG_BLOCK_DESC_BASE | (ARM_MMU_LONG_BLOCK_DESC_MEMUNCH_INDEX << ARM_MMU_LONG_BLOCK_DESC_ATTR_INDEX_SH)))
#define ARM_MMU_LONG_BLOCK_DESC_DEV_BASE      (ARM_MMU_LONG_BLOCK_DESC_NO_EXEC_LL | (ARM_MMU_LONG_BLOCK_DESC_BASE | (ARM_MMU_LONG_BLOCK_DESC_DEV_INDEX << ARM_MMU_LONG_BLOCK_DESC_ATTR_INDEX_SH)))

#define ARM_MMU_LONG_BLOCK_DESC_CODE_BASE3    (ARM_MMU_LONG_BLOCK_DESC_BASE3 | (ARM_MMU_LONG_BLOCK_DESC_CODE_INDEX << ARM_MMU_LONG_BLOCK_DESC_ATTR_INDEX_SH))
#define ARM_MMU_LONG_BLOCK_DESC_MEM_BASE3     (ARM_MMU_LONG_BLOCK_DESC_BASE3_COH | ARM_MMU_LONG_BLOCK_DESC_XN_LL | (ARM_MMU_LONG_BLOCK_DESC_MEM_INDEX << ARM_MMU_LONG_BLOCK_DESC_ATTR_INDEX_SH))
#define ARM_MMU_LONG_BLOCK_DESC_MEMCODE_BASE3 (ARM_MMU_LONG_BLOCK_DESC_BASE3_COH | (ARM_MMU_LONG_BLOCK_DESC_MEM_INDEX << ARM_MMU_LONG_BLOCK_DESC_ATTR_INDEX_SH))
#define ARM_MMU_LONG_BLOCK_DESC_DEV_BASE3     (ARM_MMU_LONG_BLOCK_DESC_BASE3 | ARM_MMU_LONG_BLOCK_DESC_XN_LL | (ARM_MMU_LONG_BLOCK_DESC_DEV_INDEX << ARM_MMU_LONG_BLOCK_DESC_ATTR_INDEX_SH))
#define ARM_MMU_LONG_BLOCK_DESC_MEMUNCH_BASE3 (ARM_MMU_LONG_BLOCK_DESC_NO_EXEC_LL | (ARM_MMU_LONG_BLOCK_DESC_BASE3 | (ARM_MMU_LONG_BLOCK_DESC_MEMUNCH_INDEX << ARM_MMU_LONG_BLOCK_DESC_ATTR_INDEX_SH)))
#define ARM_MMU_LONG_BLOCK_DESC_MEM_NS        (ARM_MMU_LONG_BLOCK_DESC_BASE3 | ARM_MMU_LONG_BLOCK_DESC_XN_LL | (ARM_MMU_LONG_BLOCK_DESC_MEM_INDEX << ARM_MMU_LONG_BLOCK_DESC_ATTR_INDEX_SH))

#define ARM_MMU_MAIR_ATTR_OUTER_NON_CACHE     (0x40) /**< Outer non cacheable */
#define ARM_MMU_MAIR_ATTR_OUTER_WBT           (0x40) /**< Outer WB Transient */
#define ARM_MMU_MAIR_ATTR_OUTER_WB_CACHE      (0xC0) /**< Write back cacheable */
#define ARM_MMU_MAIR_ATTR_INNER_DEVICE        (0x04) /**< Device memory */
#define ARM_MMU_MAIR_ATTR_INNER_READ_ALLOC    (0x2)  /**< Inner read allocate */
#define ARM_MMU_MAIR_ATTR_INNER_WRITE_ALLOC   (0x1)  /**< Inner write allocate */
#define ARM_MMU_MAIR_ATTR_INNER_NORM_IN_NON   (0x4)  /**< Normal memory, inner non-cacheable  */
#define ARM_MMU_MAIR_ATTR_INNER_NORM_WT_TR    (0x0)  /**< Normal memory, inner WT Transient  */
#define ARM_MMU_MAIR_ATTR_INNER_NORM_WB_TR    (0x4)  /**< Normal memory, inner WB Transient  */
#define ARM_MMU_MAIR_ATTR_INNER_NORM_WT       (0x8)  /**< Normal memory, inner WT Cacheable */
#define ARM_MMU_MAIR_ATTR_INNER_NORM_WB       (0xC)  /**< Normal memory, inner WB Cacheable */


/** Memory attributes register settings */

#define ARM_MMU_MAIR_ATTR_NON_CACHE         (ARM_MMU_MAIR_ATTR_OUTER_NON_CACHE | ARM_MMU_MAIR_ATTR_INNER_NORM_IN_NON)
#define ARM_MMU_MAIR_ATTR_OUT_NC_IN_WB      (ARM_MMU_MAIR_ATTR_OUTER_NON_CACHE |ARM_MMU_MAIR_ATTR_INNER_NORM_WB | ARM_MMU_MAIR_ATTR_INNER_WRITE_ALLOC | ARM_MMU_MAIR_ATTR_INNER_READ_ALLOC)
/** The following is suggested for normal data memory */
#define ARM_MMU_MAIR_ATTR_IWB_WA_OIWB_NOWA  (ARM_MMU_MAIR_ATTR_OUTER_WB_CACHE | ARM_MMU_MAIR_ATTR_INNER_NORM_WB)

#define ARM_MMU_MAIR_ATTR_IWB_WA_OIWB_WA    (ARM_MMU_MAIR_ATTR_OUTER_WBT         | \
                                             ARM_MMU_MAIR_ATTR_INNER_NORM_WB     | \
                                             ARM_MMU_MAIR_ATTR_INNER_WRITE_ALLOC | \
                                             ARM_MMU_MAIR_ATTR_INNER_READ_ALLOC)

/** The following sets up ATTR0 as code, ATTR1 as data(OCM cached), ATTR2 as device, ATTR3 as OCM uncached  */
#define ARM_MMU_MAIR0_ATTR_INIT    ( (U32)ARM_MMU_MAIR_ATTR_IWB_WA_OIWB_WA        | \
                                     ((U32)ARM_MMU_MAIR_ATTR_IWB_WA_OIWB_WA<<8)   | \
                                     ((U32)ARM_MMU_MAIR_ATTR_INNER_DEVICE<<16)    | \
                                     ((U32)ARM_MMU_MAIR_ATTR_NON_CACHE<<24)    )
#define ARM_MMU_MAIR1_ATTR_INIT    ( (U32)ARM_MMU_MAIR_ATTR_IWB_WA_OIWB_NOWA       | \
                                     ((U32)ARM_MMU_MAIR_ATTR_IWB_WA_OIWB_NOWA<<8)  | \
                                     ((U32)ARM_MMU_MAIR_ATTR_IWB_WA_OIWB_NOWA<<16) | \
                                     ((U32)ARM_MMU_MAIR_ATTR_IWB_WA_OIWB_NOWA<<24)    )

/* Types for levels 1 and 2 */
#define ARM_MMU_LONG_TABLE_DESC_TYPE_MASK     (0x00000003)
#define ARM_MMU_LONG_TABLE_DESC_TYPE_IGNORE   (0x00000000)
#define ARM_MMU_LONG_TABLE_DESC_TYPE_BLOCK    (0x00000001)
#define ARM_MMU_LONG_TABLE_DESC_TYPE_RESERVE  (0x00000002)
#define ARM_MMU_LONG_TABLE_DESC_TYPE_TABLE    (0x00000003)

/* Types for third level 4KB */
#define ARM_MMU_LONG_TABLE_DESC_TYPE3_IGNORE0 (0x00000000)
#define ARM_MMU_LONG_TABLE_DESC_TYPE3_RESERVE (0x00000001)
#define ARM_MMU_LONG_TABLE_DESC_TYPE3_IGNORE2 (0x00000002)
#define ARM_MMU_LONG_TABLE_DESC_TYPE3_BLOCK   (0x00000003)

#define ARM_MMU_LONG_TABLE_DESC_IGNORED       (0x00000FFC)
#define ARM_MMU_LONG_TABLE_DESC_PHYADDR_LO    (0xFFFFF000)
#define ARM_MMU_LONG_TABLE_DESC_PHYADDR_ALIGN (0x00000FFF)
#define ARM_MMU_LONG_TABLE_DESC_PHYADDR_MASK  (0x000000FFFFFFF000)

#define ARM_MMU_LONG_TABLE_DESC_PHYADDR_HI    (0x000000FF)
#define ARM_MMU_LONG_TABLE_DESC_SBZ2          (0x000FFF00)
#define ARM_MMU_LONG_TABLE_DESC_IGNORED2      (0x07F00000)
#define ARM_MMU_LONG_TABLE_DESC_PXN           (0x08000000)    /* P execute not for subsequent levels */
#define ARM_MMU_LONG_TABLE_DESC_XN            (0x10000000)    /* Execute Not for subsequent levels */
#define ARM_MMU_LONG_TABLE_DESC_AP_MASK       (0x60000000)    /* APTable[62:61] */
#define ARM_MMU_LONG_TABLE_DESC_AP_SH         (29)
#define ARM_MMU_LONG_TABLE_DESC_NS            (0x80000000)    /* security level for subsequent levels */

#define ARM_MMU_LONG_TABLE_DESC_AP_NO_EFFECT    (0x00000000)

/* ARM CP15 Register Definitions */

/** TTBCR register attributes*/

#define ARM_MCR_TTBCR_EAE           (0x80000000)    /**< When long form is implemented, this enables long form (else SBZ) resets 0 */
#define ARM_MCR_TTBCR_IRGN0_NON          (0x000)    /**< Inner non-cacheable */
#define ARM_MCR_TTBCR_IRGN0_WB_WA        (0x100)    /**< Inner Write-Back Write Allocate cacheable */
#define ARM_MCR_TTBCR_ORGN0_NON          (0x000)    /**< Outer non-cacheable */
#define ARM_MCR_TTBCR_ORGN0_WB_WA        (0x400)    /**< Outer Write-Back Write Allocate cacheable */
#define ARM_MCR_TTBCR_SH0_INNER         (0x2000)
#define ARM_MCR_TTBCR_IRGN1_NON      (0x0000000)    /**< Inner non-cacheable */
#define ARM_MCR_TTBCR_ORGN1_NON      (0x0000000)    /**< Outer non-cacheable */
#define ARM_MCR_TTBCR_SH1_OUTER        (0x30000000)
#define ARM_MCR_TTBCR_EAE           (0x80000000)    /**< (repeated here for convenience) */


#define ARM_MCR_TTBCR_BASE_INIT     (   ARM_MCR_TTBCR_EAE |       \
                                        ARM_MCR_TTBCR_SH1_OUTER | \
                                        ARM_MCR_TTBCR_ORGN1_NON | \
                                        ARM_MCR_TTBCR_IRGN1_NON | \
                                        ARM_MCR_TTBCR_SH0_INNER | \
                                        ARM_MCR_TTBCR_ORGN0_NON | \
                                        ARM_MCR_TTBCR_IRGN0_NON    )

#define ARM_MCR_TTBCR_BASE_CACHED     (   ARM_MCR_TTBCR_EAE       | \
                                        ARM_MCR_TTBCR_SH1_OUTER   | \
                                        ARM_MCR_TTBCR_ORGN1_NON   | \
                                        ARM_MCR_TTBCR_IRGN1_NON   | \
                                        ARM_MCR_TTBCR_SH0_INNER   | \
                                        ARM_MCR_TTBCR_ORGN0_WB_WA | \
                                        ARM_MCR_TTBCR_IRGN0_WB_WA       )


#define ARM_MCR_SCTLR_C             (0x00000004)    /**< Cache Enable */
#define ARM_MCR_SCTLR_A             (0x00000002)    /**< Alignment check enable  */
#define ARM_MCR_SCTLR_M             (0x00000001)    /**< MMU Enable  */


/* 64-bit TTBR0 */
#define ARM_MCR_TTBR0_64_ADDRESS_MASK      (0x000000FFFFFFFF80)

#define ARM_MMU_USE_HARDWARE_VIRTUAL_TO_PHYSICAL        (1)

/* 64-bit PAR - holds the result of the hardware Virtual to Physical conversion */
#define ARM_MMU_64BIT_PAR_FAULT                 (0x0000000000000001)    /**<  0 if successful 1 if aborted  */
#define ARM_MMU_64BIT_PAR_PA                    (0x000000FFFFFFF000)    /**< Physical Address */

/*
 * Translation Table Base Control Register, VMSA
 * (TTBCR) (P15, 0, rx, c2, c0, 2) in v7
 * (TCR_EL1 in v8)
 * When using short format (v7 only) defined as follows:
 */
#define ARM_MCR_TTBCR_N             (0x00000007)    /* Width of address in TTBR0 (bits[32:14-N)) (reset=0) */
#define ARM_MCR_TTBCR_SBZ1          (0x00000008)
#define ARM_MCR_TTBCR_PD0           (0x00000010)    /* If security extensions (else SBZ) , 0: Perform TTBR0 walks, 1: translation fault */
#define ARM_MCR_TTBCR_PD1           (0x00000020)    /* If security extensions (else SBZ) , 0: Perform TTBR1 walks, 1: translation fault */
#define ARM_MCR_TTBCR_SBZ_6_30      (0x7FFFFFC0)
#define ARM_MCR_TTBCR_EAE           (0x80000000)    /* When long form is implemented, this enables long form (else SBZ) resets 0 */

/* When using long format defined as follows */
#define ARM_MCR_TTBCR_T0SZ          (0x00000007)    /* size offset of memory region addressed by TTBR0 (2^(32-T0SZ)) */
#define ARM_MCR_TTBCR_SBZ2          (0x00000078)    /* should be zero */
#define ARM_MCR_TTBCR_EPD0          (0x00000080)    /* If security extensions (else SBZ) , 0: Perform TTBR0 walks, 1: translation fault */
#define ARM_MCR_TTBCR_IRGN0         (0x00000300)    /* Inner cacheability attributes TTBR0 */
#define ARM_MCR_TTBCR_IRGN0_NON          (0x000)    /* Inner non-cacheable */
#define ARM_MCR_TTBCR_IRGN0_WB_WA        (0x100)    /* Inner Write-Back Write Allocate cacheable */
#define ARM_MCR_TTBCR_IRGN0_WT           (0x200)    /* Inner Write Through Cacheable */
#define ARM_MCR_TTBCR_IRGN0_WB_NWA       (0x300)    /* Inner Write-BAck no Write Allocate cacheable */
#define ARM_MCR_TTBCR_ORGN0         (0x00000C00)    /* Outer cacheability attributes TTBR0 */
#define ARM_MCR_TTBCR_ORGN0_NON          (0x000)    /* Outer non-cacheable */
#define ARM_MCR_TTBCR_ORGN0_WB_WA        (0x400)    /* Outer Write-Back Write Allocate cacheable */
#define ARM_MCR_TTBCR_ORGN0_WT           (0x800)    /* Outer Write Through Cacheable */
#define ARM_MCR_TTBCR_ORGN0_WB_NWA       (0xC00)    /* Outer Write-BAck no Write Allocate cacheable */
#define ARM_MCR_TTBCR_SH0           (0x00003000)    /* Shareability attribute for TTBR0 */
#define ARM_MCR_TTBCR_SH0_NON           (0x0000)
#define ARM_MCR_TTBCR_SH0_UNPRED        (0x1000)
#define ARM_MCR_TTBCR_SH0_INNER         (0x2000)
#define ARM_MCR_TTBCR_SH0_OUTER         (0x3000)
#define ARM_MCR_TTBCR_SBZ3          (0x0000C000)
#define ARM_MCR_TTBCR_T1SZ          (0x00070000)    /* size offset of memory region addressed by TTBR1 (2^(32-T1SZ)) */
#define ARM_MCR_TTBCR_T1SZ_SH       (16)
#define ARM_MCR_TTBCR_SBZ4          (0x00380000)    /* */
#define ARM_MCR_TTBCR_A1            (0x00400000)    /* 0: TTBR0.ASID defines ASID, else TTBR1.ASID (ASID == process ID) */
#define ARM_MCR_TTBCR_EPD1          (0x00800000)    /* If security extensions (else SBZ) , 0: Perform TTBR1 walks, 1: translation fault */
#define ARM_MCR_TTBCR_IRGN1         (0x03000000)    /* Inner cacheability attributes TTBR1 */
#define ARM_MCR_TTBCR_IRGN1_NON      (0x0000000)    /* Inner non-cacheable */
#define ARM_MCR_TTBCR_IRGN1_WB_WA    (0x1000000)    /* Inner Write-Back Write Allocate cacheable */
#define ARM_MCR_TTBCR_IRGN1_WT       (0x2000000)    /* Inner Write Through Cacheable */
#define ARM_MCR_TTBCR_IRGN1_WB_NWA   (0x3000000)    /* Inner Write-BAck no Write Allocate cacheable */
#define ARM_MCR_TTBCR_ORGN1         (0x0C000000)    /* Outer cacheability attributes TTBR1 */
#define ARM_MCR_TTBCR_ORGN1_NON      (0x0000000)    /* Outer non-cacheable */
#define ARM_MCR_TTBCR_ORGN1_WB_WA    (0x4000000)    /* Outer Write-Back Write Allocate cacheable */
#define ARM_MCR_TTBCR_ORGN1_WT       (0x8000000)    /* Outer Write Through Cacheable */
#define ARM_MCR_TTBCR_ORGN1_WB_NWA   (0xC000000)    /* Outer Write-BAck no Write Allocate cacheable */
#define ARM_MCR_TTBCR_SH1           (0x30000000)    /* Shareability attribute for TTBR1 */
#define ARM_MCR_TTBCR_SH1_NON          (0x00000000)
#define ARM_MCR_TTBCR_SH1_UNPRED       (0x10000000)
#define ARM_MCR_TTBCR_SH1_INNER        (0x20000000)
#define ARM_MCR_TTBCR_SH1_OUTER        (0x30000000)
#define ARM_MCR_TTBCR_IMP_DEF       (0x40000000)
#define ARM_MCR_TTBCR_EAE           (0x80000000)    /* (repeated here for convenience) */

/*
 * System Control Register
 * SCTLR (p15,0,rx, c1,c0,0)
 * SCTLR_EL3 - most of the bits become reserved  (or one)
 *           - instead of making this messy just ifdef out bits
 *           - RES pattern is also given
 */
#define ARM_MCR_SCTLR_SBZP_31       (0x80000000)
#define ARM_MCR_SCTLR_TE            (0x40000000)    /* Thumb Exception Enable - 0:Exceptions taken in ARM 1:Thumb*/
#define ARM_MCR_SCTLR_AFE           (0x20000000)    /* Access Flag Enable - 0:AP[0] access permissions 1: it is AF (AF if TTBCR.EAE==1) */
#define ARM_MCR_SCTLR_TRE           (0x10000000)    /* TEX Remap Enable - 0:Disabled 1:Enabled (TEX[2:1] used by OS) */
#define ARM_MCR_SCTLR_NMFI          (0x08000000)    /* NonMaskable FIQ support  */
#define ARM_MCR_SCTLR_SBZP_26       (0x04000000)
#define ARM_MCR_SCTLR_EE            (0x02000000)    /* Exception Endianness - 0: Little 1: big */
#define ARM_MCR_SCTLR_VE            (0x01000000)    /* Interrupt Vectors Enable - 0: use FIQ/IRQ from table (see V bit), 1: IMP DEF */
#define ARM_MCR_SCTLR_SBOP_23       (0x00800000)    /* Should be ?? O */
#define ARM_MCR_SCTLR_U             (0x00400000)    /* use of alignment model A3.2 only describes SCTLR.A? */
#define ARM_MCR_SCTLR_FI            (0x00200000)    /* Fast Interrupts - 0: All perf features enabled 1:Low Interrupt Latency */
#define ARM_MCR_SCTLR_UWXN          (0x00100000)    /* 0: Unpriv Writes not XN 1: Foriced to XN for PL1 acesses  */
#define ARM_MCR_SCTLR_WXN           (0x00080000)    /* 0: All writes not XN 1: all writes forced to XN  */
#define ARM_MCR_SCTLR_SBZP_18       (0x00040000)
#define ARM_MCR_SCTLR_HA            (0x00020000)    /* 0: HW Access flag disabled 1: Enabled */
#define ARM_MCR_SCTLR_SBOP_16       (0x00010000)
#define ARM_MCR_SCTLR_SBZP_15       (0x00008000)
#define ARM_MCR_SCTLR_RR            (0x00004000)    /* Round Robin Select - 0:Normal cache replacement 1: Round Robin */
#define ARM_MCR_SCTLR_V             (0x00002000)    /* Vectors Bit - 0: Vectors at 0x00000000 1: Vectors at 0xFFFF0000 */
#define ARM_MCR_SCTLR_I             (0x00001000)    /* Instruction Cache Enable - 0: Disabled 1: enabled  */
#define ARM_MCR_SCTLR_Z             (0x00000800)    /* Branch Prediction Enable - 0: Disabled 1: enabled  */
#define ARM_MCR_SCTLR_SW            (0x00000400)    /* Enables SWP and SWPB instructions  */
#define ARM_MCR_SCTLR_SBZP_8_9      (0x00000300)
#define ARM_MCR_SCTLR_B             (0x00000080)    /* endianess model */
#define ARM_MCR_SCTLR_SBOP_6        (0x00000040)
#define ARM_MCR_SCTLR_CP15BEN       (0x00000020)    /* CP15 barrier enable (reset to 1) */
#define ARM_MCR_SCTLR_SBOP_4_3      (0x00000018)
#define ARM_MCR_SCTLR_C             (0x00000004)    /* Cache Enable */
#define ARM_MCR_SCTLR_A             (0x00000002)    /* Alignment check enable  */
#define ARM_MCR_SCTLR_M             (0x00000001)    /* MMU Enable  */

/*
 * ARM Cortex-A15 Register
 */
/*
 * CLIDR, Cache Level ID Register, VMSA
 */
#define ARM_CACHE_LEVEL_ID_CTYPE1               (0x00000007)    /* Cache type level 1 */
#define ARM_CACHE_LEVEL_ID_CTYPE_NONE           (0x0)           /* No cache */
#define ARM_CACHE_LEVEL_ID_CTYPE_INST           (0x1)           /* Instruction cache only */
#define ARM_CACHE_LEVEL_ID_CTYPE_DATA           (0x2)           /* Data cache only */
#define ARM_CACHE_LEVEL_ID_CTYPE_BOTH           (0x3)           /* Harvard (both inst and data ) */
#define ARM_CACHE_LEVEL_ID_CTYPE_UNIFIED        (0x4)           /* Unified - no particular type of data */

#define ARM_CACHE_LEVEL_ID_CTYPE2               (0x00000038)    /* Cache type level 2 */
#define ARM_CACHE_LEVEL_ID_CTYPE3               (0x000001C0)    /* Cache type level 3 */
#define ARM_CACHE_LEVEL_ID_CTYPE4               (0x00000E00)    /* Cache type level 4 */
#define ARM_CACHE_LEVEL_ID_CTYPE5               (0x00007000)    /* Cache type level 5 */
#define ARM_CACHE_LEVEL_ID_CTYPE6               (0x00038000)    /* Cache type level 6 */
#define ARM_CACHE_LEVEL_ID_CTYPE7               (0x001C0000)    /* Cache type level 7 */
#define ARM_CACHE_LEVEL_ID_CTYPE_SHIFT(LEVEL)   (3*(LEVEL))     /* NOTE: level1==0 ... Bits to shift cache by level */
#define ARM_CACHE_LEVEL_ID_GET_CTYPE(LEVELID,LEVEL)   (((LEVELID)>>ARM_CACHE_LEVEL_ID_CTYPE_SHIFT(LEVEL))& ARM_CACHE_LEVEL_ID_CTYPE1)
#define ARM_CACHE_LEVEL_ID_LOUIS                (0x00E00000)    /* Level of Unification Inner Shareable for the cache hierarchy */
#define ARM_CACHE_LEVEL_ID_LOC                  (0x07000000)    /* Level of Coherency for the cache hierarchy */
#define ARM_CACHE_LEVEL_ID_LOC_SH               (24)
#define ARM_CACHE_LEVEL_ID_GET_LOC(LEVELID)     ((LEVELID & ARM_CACHE_LEVEL_ID_LOC)>>ARM_CACHE_LEVEL_ID_LOC_SH)

#define ARM_CACHE_LEVEL_ID_LOUU                 (0x38000000)    /* Level of Unification Uniprocessor for the cache hierarchy */
#define ARM_CACHE_LEVEL_ID_RESERVED_30_31       (0xC0000000)

/*
 * CSSELR, Cache Size Selection Register, VMSA
 */
#define ARM_CACHE_SIZE_SEL_IND                  (0x00000001)    /* Instruction not data bit, 1:Instruction, 0:Unified or data */
#define ARM_CACHE_SIZE_SEL_LEVEL                (0x0000000E)    /* Cache level.. 0==level1 1==level2 ... */
#define ARM_CACHE_SIZE_SEL_LEVEL_SH             (1)
#define ARM_CACHE_SIZE_SEL_RESERVED_4_31        (0xFFFFFFF0)

/*
 * CCSIDR, Cache Size ID register - returns various cache properties
 */
#define ARM_CACHE_SIZE_ID_LINESIZE_MASK         (0x00000007)    /* bits  0:2 log2(#words in cache line) - 2 */
#define ARM_CACHE_SIZE_ID_LINESIZE_LOG2()       ((getCacheSizeID() & ARM_CACHE_SIZE_ID_LINESIZE_MASK)+2)
#define ARM_CACHE_SIZE_ID_LINESIZE()            (1 << ARM_CACHE_SIZE_ID_LINESIZE_LOG2())
#define ARM_CACHE_SIZE_ID_ASSOCIATIVITY_MASK    (0x00001FF8)    /* bits  3:12 associativity of cache -1 */
#define ARM_CACHE_SIZE_ID_ASSOCIATIVITY_SHIFT   (3)
#define ARM_CACHE_SIZE_ID_ASSOCIATIVITY()       ((getCacheSizeID() & ARM_CACHE_SIZE_ID_ASSOCIATIVITY_MASK) >> ARM_CACHE_SIZE_ID_ASSOCIATIVITY_SHIFT)
#define ARM_CACHE_SIZE_ID_NUMSETS_MASK          (0x0FFFE000)    /* bits 13:27 number of sets - 1 */
#define ARM_CACHE_SIZE_ID_NUMSETS_SHIFT         (13)
#define ARM_CACHE_SIZE_ID_NUMSETS()             ((getCacheSizeID() & ARM_CACHE_SIZE_ID_NUMSETS_MASK) >> ARM_CACHE_SIZE_ID_NUMSETS_SHIFT)
#define ARM_CACHE_SIZE_ID_WA_SUPPORTED          (0x10000000)    /* 1: write allocation supported */
#define ARM_CACHE_SIZE_ID_RA_SUPPORTED          (0x20000000)    /* 1: read allocation supported */
#define ARM_CACHE_SIZE_ID_WB_SUPPORTED          (0x40000000)    /* 1: write back supported */
#define ARM_CACHE_SIZE_ID_WT_SUPPORTED          (0x80000000)    /* 1: write through supported */

/* ARM Cache line size in bytes */
#if ARM_CACHE_LINE_SIZE_THE_ARM_RECOMMENDED_WAY
#define CPU_CACHE_LINE_SIZE         (ARM_CACHE_SIZE_ID_LINESIZE() * sizeof(U32))
#else
#define CPU_CACHE_LINE_SIZE         (0x40)
#endif
#define L1_CACHE_LINE_SIZE          (CPU_CACHE_LINE_SIZE)
#define L1_CACHE_LINE_SIZE_MASK     (L1_CACHE_LINE_SIZE - 1)
#define L2_CACHE_LINE_SIZE          (CPU_CACHE_LINE_SIZE)
#define L2_CACHE_LINE_SIZE_MASK     (L2_CACHE_LINE_SIZE - 1)

/* DCCISW WO Clean and Invalidate data or unified cache line by set/way. */
#define ARM_CACHE_CLEAN_INV_SETWAY_LEVEL                (0x0000000E)
#define ARM_CACHE_CLEAN_INV_SETWAY_LEVEL_SHIFT          (1)
/* WAYBITS = Log2(NUMWAYS) */
#define ARM_CACHE_CLEAN_INV_SETWAY_WAY_SHIFT(WAYBITS)   (32-WAYBITS)
#define ARM_CACHE_CLEAN_INV_SETWAY_WAY_MASK(WAYBITS)    ((0xFFFFFFFF)<<ARM_CACHE_CLEAN_INV_SETWAY_WAY_SHIFT(WAYBITS))
/* LINELENBITS=Log2(LINELEN) */
#define ARM_CACHE_CLEAN_INV_SETWAY_SET_SHIFT(LINELENBITS) (LINELENBITS-1)


/** Cache Levels for ARM A15 */
typedef enum _ARM_CACHE_LEVEL
{
    ARM_L1_CACHE_LEVEL = 0,    /**< ARM L1 Core Cache   */
    ARM_L2_CACHE_LEVEL = 1     /**< ARM L2 Shared Cache */
} ARM_CACHE_LEVEL;


/* Declaration used mainly for size */
typedef U8 t_cpuCacheLine[L1_CACHE_LINE_SIZE];


/** Large descriptor translation table entries */

typedef  struct _ARM_MMU_LONG_BLOCK_DESCRIPTOR
{
    union
    {
#if !defined(__TINYC__) && !defined(__GNUC__)
        _PACKED_ struct ARM_CLANG_PACKED {
            U32     Type1           :2;     /**<  0-1    - (always 1) Short table type first level decode */
            U32     AttrIndx        :3;     /**<  2-4    - AttrIndx[2:0] - ??? */
            U32     NS              :1;     /**<  5      - NonSecure */
            U32     AP              :2;     /**<  6-7    - AP[2:1] */
            U32     SH              :2;     /**<  8-9    - Shared[1:0] - */
            U32     AF              :1;     /**<  10     - AF - access flag - indicates when a page of memory is accessed for the first time */
            U32     nG              :1;     /**<  11     - nG - not global bit */
            U32     SBZ             :9;     /**< 12-20   - should be zero */
            U32     PhyAddress      :19;    /**< 21-39   - PhyAddr[39:30] */
            U32     SBZ2            :12;    /**< 40-51   - should be zero */
            U32     ContigHint      :1;     /**< 52      - Contiguous Hint - indicates 16 entries are contiguous */
            U32     PXN             :1;     /**< 53      - Priviledged execute never */
            U32     XN              :1;     /**< 54      - Execute never  */
            U32     SoftwareUse     :4;     /**< 55-58   - software use bits */
            /** These are ignored for second level */
            U32     NextPXN         :1;     /**< 59      - PXN limit for subsequent levels of lookup */
            U32     NextXN          :1;     /**< 60      - XN limit for subseqent levels of lookup  */
            U32     NextAP          :2;     /**< 61-62   - Access permissions for subsequent levels of lookup  */
            U32     NextNS          :1;     /**< 63      - From secure state, specifies security level for subsequent levels */
        } Bits;
#endif /* TINYC */
        UL64 Qword;
        U32 Dword[2];
    } u;
} ARM_MMU_LONG_BLOCK_DESCRIPTOR, *PTR_ARM_MMU_LONG_BLOCK_DESCRIPTOR;

typedef struct _ARM_MMU_LONG_BLOCK_PARAM
{
    ARM_MMU_LONG_BLOCK_DESCRIPTOR   *ptrDescriptor;  /**< Descriptor found in search */
    U16                              level;          /**< Level at which it was found */
    U16                              flags;          /**< misc modal flags */
    UL64                             ElementSize;    /**< Same as table params below */
    U32                              MaxElements;
    U32                              ElementIndex;   /**< Index into table */
} ARM_MMU_LONG_BLOCK_PARAM;

typedef struct _ARM_MMU_TABLE_SIZE_STRUCT
{
    UL64    ElementSize;     /**< Number of bytes per block descriptor at this level */
    U32     MaxElements;     /**< Number of elements in the table */
    U32     Shift;           /**< Number of zero bits */
} ARM_MMU_TABLE_SIZE_STRUCT;

typedef struct _ARM_MMU_LONG_TABLE_DESCRIPTOR
{
    union
    {
#if !defined(__TINYC__) && !defined(__GNUC__)
        _PACKED_ struct ARM_CLANG_PACKED {
            U32     Type1           :2;     /**<  0-1    - (always 1) Short table type first level decode */
            U32     Ignored         :10;    /**<  2-11   - Ignored */
            U32     PhyAddress      :28;    /**< 12-39   - PhyAddr[39:30] */
            U32     SBZ2            :12;    /**< 40-51   - should be zero */
            U32     Ignored2        :7;     /**< 52-58   - Ignored */
            U32     PXN             :1;     /**< 59      - Priviledged execute never  */
            U32     XN              :1;     /**< 60      - execute never */
            U32     AP              :2;     /**< 61-62   - AP bits (attribute)  */
            U32     NS              :1;     /**< 63      - Non-Secure */
        } Bits;
#endif /* TINYC */
        UL64 Qword;
        U32 Dword[2];
    } u;
}ARM_MMU_LONG_TABLE_DESCRIPTOR, *PTR_ARM_MMU_LONG_TABLE_DESCRIPTOR;

typedef struct _ARM_MMU_LONG_DESC_TYPE
{
    U32    Block;
    U32    Table;
    U32    Ignore;
    U32    Reserved;
} ARM_MMU_LONG_DESC_TYPE;

typedef union _ARM_MMU_LONG_DESC_TRANSLATION
{
    ARM_MMU_LONG_BLOCK_DESCRIPTOR     Block;
    ARM_MMU_LONG_TABLE_DESCRIPTOR     Table;
} ARM_MMU_LONG_DESC_TRANSLATION, *PTR_ARM_MMU_LONG_DESC_TRANSLATION;

/** MMU table queue structure*/
typedef struct _ARM_MMU_TABLE_QUEUE
{
    struct _ARM_MMU_TABLE_QUEUE   *ptrNext;
    ARM_MMU_LONG_BLOCK_DESCRIPTOR *ptrLongBlock;
} ARM_MMU_TABLE_QUEUE;

/** Atlas2_MEM_REGION structure*/
typedef struct _ATLAS2_MEM_REGION
{
    PU8     PtrEaBase;          /**< Virtual address for this region */
    U32     Size;               /**< If zero there is no memory available for this region */
    UL64    PhyAddressBase;     /**< Physical address for this region*/
    U32     Flags;              /**< Flags indicating attributes of this memory section */
} ATLAS2_MEM_REGION, *PTR_ATLAS2_MEM_REGION;

/** Atlas2_MEM_PARAMS structure*/
typedef struct
{
    U8                              NumRegions;
    ATLAS2_MEM_REGION               Region[ATLAS2_MEM_REGION_TYPE_MAX];
} ATLAS2_MEM_PARAMS;


/** Force all previous instructions, load, and stores to complete before
 *  proceeding.  This instruction is a context synchronizing instruction.
 *  armMemorySync()
 *  NOTE: Device type accesses in ARM already have synchronization so
 *       this may not be required for some places it was in PPC
 */
#define armMemorySync()  armDataSync()


/** isync provides an ordering function for the effects of all instructions
 *  executed by the processor. Executing isync insures that all instructions
 *  preceding the isync instruction execute before isync completes, except
 *  that storage accesses caused by those instructions need not have
 *  completed. Furthermore, all instructions preceding the isync are
 *  guaranteed to be unaffected by any context changes initiated by
 *  instructions after the isync.
 *  For ARM use this for coprocessor instruction side effects etc.
 */
#define armInstructionSync()  armInstructionBarrier()


/** You don't need to sync TLB's in ARM because the cache uses physical addresses for caching
 *  Synching is only needed when you are changing things that use instructions (shouldn't occur real time)
 *  The places in the code that use this are really intending on making certain a
 *  write made it to FLASH before the next step.This would require only a armMemorySync() probably
 *  however, it's not a performance path so use the strictest one (no instruction barrier though)
 */
#define armTLBSync() armDataSync()


#define ATLAS2_MEM_REGIONS_MAX (ATLAS2_MEM_REGION_TYPE_MAX)


extern const ARM_MMU_TABLE_SIZE_STRUCT gArmMmuTableSizes[ARM_MMU_LONG_MAX_LEVELS];
extern const ARM_MMU_LONG_DESC_TYPE gArmLongDescType[ARM_MMU_LONG_MAX_LEVELS];

/**
 * @Name:   armMmuMapRegionNFault()
 *
 * @Description: this function map the region as requested, modifying the attributes
 *        per the arguments
 *
 * @param  PtrRegion - pointer to region information.  On entry this must have
 * @param  AttrIndex - Indicates the type of memory attributes based on an index
 *             if > ARM_MMU_LONG_BLOCK_DESC_MAX_INDEX then don't modify attributes
 * @param  AccessEnable - if modifying attributes .. 1 if accesses are enabled, 0 if not
 *                  ignored if not modifying attributes
 *
 * @return pointer to first block descriptor otherwise, faults
 *         on error
 * *****************************************************************************/

ARM_MMU_LONG_BLOCK_DESCRIPTOR * armMmuMapRegionNFault(ATLAS2_MEM_REGION *PtrRegion, U32 AttrIndex, U32 AccessEnable );

/**
 * @Name:   armMmuEnable()
 *
 * @Description: This subroutine initializes the mmu tables and finally enables
 *               the MMU if it's not enabled at the previous boot stage
 *
 * @param PtrMemInfo  Pointer to region structures
 *
 * *****************************************************************************/
void armMmuEnable( ATLAS2_MEM_PARAMS *PtrMemInfo ) ;

/**
 * @Name:  mmuDebugPrintf()
 *
 * @Description: output the formatted string to the UART
 *
 * @param FormatString - C format string
 *
 * @note  This API function is used to print the MMU table info and output error
 *        message at MMU initialization. At early SDK FW initialization stage,
 *        FW hasn't done the full UART initialization yet, including calling retarget.c
 *        to redirect fputs and fgets function to/from UART, and SDK FW's fputs/fgets
 *        redirect function involves a couple info related to threadx, interrupt, etc.
 *        All these info are not available at MMU init, so FW cannot call retarget.c
 *        directly, instead current solution creates the new low level API mmuDebugPrintf
 *        to output character to the UART directly at early stage
 *
 ******************************************************************************/
void mmuDebugPrintf( const char * FormatString, ... );

/**
 *
 * @Name:  armMmuFault()
 *
 * @Description: Handler for the Fault detected during MMU initalization
 *
 * @note  This API function is potentially used only at MMU initialization. It will be called
 *        when FW detects some unexpected return status
 *
 *******************************************************************************/
void armMmuFault(void);


/**
 * @Name:   armMmuVtoP()
 *
 * @Description: This function find the block descriptor associated
 *               with the given virtual address.
 *
 * @param  PtrVirt - virtual address
 * @param  PtrLongParam - pointer to long param memory for return result
 *
 * @return NULL on error, pointer to descriptor otherwise
 * *****************************************************************************/

ARM_MMU_LONG_BLOCK_PARAM        * armMmuVtoP(void *PtrVirt, ARM_MMU_LONG_BLOCK_PARAM *);

/**
 * @Name:   mmuVirtualToPhysical()
 *
 * @Description: This function find the appropriate descriptor and return the
 *        physical address.
 *
 * @param  PtrVirt  virtual address (input)
 * @param  PtrPhyAddr  pointer to phy address memory (U64struct
 *                     output)
 *
 * @return zero if successful, non-zero on error
 * *****************************************************************************/

U32                               mmuVirtualToPhysical(PTR_SIZED_INT PtrVirt, U64 *PtrPhyAddr);


/**
 * @Name:   armMmuCreateTable()
 *
 * @Description: This function finds the block associated with the VirtAddr and
 *   creates a new table entry.  It will create a table with all entries set the same
 *   in PtrMem memory.  It will check to see if Bytes is sufficient
 *   for the entire table.   PtrMem must be in Virt=Phy memory for the moment
 *   as the physical address needs to be used
 *
 * @param  VirtAddr  32-bit virtual address
 * @param  PtrMem    Pointer to memory in which it will create a
 *                   new table
 * @param  MemSize   size of sector
 *
 * @return NULL on error, Pointer to the descriptor otherwise
 * *****************************************************************************/

ARM_MMU_LONG_TABLE_DESCRIPTOR   * armMmuCreateTable(U32 VirtAddr,
                                                      ARM_MMU_LONG_BLOCK_DESCRIPTOR *PtrMem,
                                                      U32 MemSize);

/**
 * @Name:   armMmuTableQueueInit()
 *
 * @Description: This function Initialize the queue of MMU tables
 * *****************************************************************************/

void                              armMmuTableQueueInit(void);

/**
 * @Name:   armMmuTableQueueAlloc()
 *
 * @Description: This function Returns a pointer to a MMU table region.
 *
 * @param void
 *
 * @return NULL if error, pointer to table regions otherwise
 * *****************************************************************************/

ARM_MMU_LONG_BLOCK_DESCRIPTOR * armMmuTableQueueAlloc(void);

/**
 *
 * @Name:   armMmuTableBaseInit()
 *
 * @Description: If NOT using TTBR0 hardware as the source for the base
 *        of the MMU tables then this function should be used to
 *        initialize the base used for creating/updating/reading
 *        the tables
 *
 * @param NewTTBR0 - Value to use for TTBR0.
 *
 * *****************************************************************************/
void armMmuTableBaseInit( UL64 NewTTBR0);

/**
 *
 * @Name:   armGetLocalTTBR0()
 *
 * @Description: returns the current value of the local TTBR0 virtual
 *               value
 *
 * @return UL64 representing TTBR0
 * *****************************************************************************/
UL64 armGetLocalTTBR0(void);

/**
 * @Name:  armMmuDump()
 *
 * @Description:  Dump MMU tables for the currently running processor
 *
 * @param UseLocalTTBR0 FALSE: Use current ARM TTBR0 value (active table) as the table base,
 *                      TRUE : User FW maintained TTBR0 value as the table base
 *
 * @note  This API function can only be used to dump the MMU table info at MMU FW init when
 *        the user sets 1 to ARM_MMU_DEBUG_PRINTS and recompiles the FW
 *
 *******************************************************************************/
void armMmuDump(BOOL UseLocalTTBR0);


/* ICIALLU - Invalidate instruction cache and flush branch target cache */

/**
 *
 * @Name:   armCacheDataInvalidateInstructionCache()
 *
 * @Description: Cache maintenance operation, ICIALLU-Invalidate all instruction
 *               caches to PoU, if branch predictors are architecturally-visible,
 *               also flushes branch predictors.
 *****************************************************************************/
INLINE void armCacheDataInvalidateInstructionCache(void)
{
    int r0 = 0;
    __asm
    {
        MCR     p15, 0, r0, c7, c5, 0
    }
}

/**
 *
 * @Name:   getCacheLevelID()
 *
 * @Description: CLIDR, Cache Level ID Register
 *
 * @return unsigned long - cache level ID
 *****************************************************************************/
INLINE unsigned long getCacheLevelID(void)
{
    unsigned long cacheLevelID;

    __asm
    {
            MRC p15, 1,cacheLevelID, c0, c0, 1
    }

    return cacheLevelID;
}

/**
 *
 * @Name:   getCacheSizeID()
 *
 * @Description: CCSIDR, Cache Size ID Registers
 *
 * @return unsigned long - cache size ID
 *****************************************************************************/
INLINE unsigned long getCacheSizeID(void)
{
    unsigned long cacheSizeID;

    __asm
    {
            MRC p15, 1, cacheSizeID, c0, c0, 0
    }

    return cacheSizeID;
}

/**
 *
 * @Name:   setCacheSizeSelection()
 *
 * @Description: CSSELR, Cache Size Selection Register
 *
 * @param size - specify the required cache level
 *
 *****************************************************************************/
INLINE void setCacheSizeSelection(U32 size)
{
    __asm
    {
           MCR p15, 2,size, c0, c0, 0
    }
}

/**
 *
 * @Name:   armCacheDataFlushInvalidateSetWay()
 *
 * @Description: DCCISW, Clean and invalidate data cache line by set/way
 *
 * @param SetWay - data register to specify set/way/cache level parameter
 *
 *****************************************************************************/
INLINE void armCacheDataFlushInvalidateSetWay(U32 SetWay)
{
    __asm
    {
        MCR     p15, 0, SetWay, c7, c14, 2
    }
}

/**
 *
 * @Name:   armCacheDataInvalidateBranchPredictor()
 *
 * @Description: BPIALL, Invalidate entire branch predictor array
 *
 *****************************************************************************/
INLINE void armCacheDataInvalidateBranchPredictor(void)
{
    int r0 = 0;
    __asm
    {
        MCR     p15, 0, r0, c7, c5, 6
    }
}


/**
 *
 * @Name:   armMmuInvalidateAllTlbs()
 *
 * @Description: This function invalidate I-TLB and D-TLB and
 *               invalidate unified TLB.
 *
 *****************************************************************************/

INLINE void armMmuInvalidateAllTlbs(void)
{
    int r0 = 0;
    __asm
    {
        MCR     p15, 0, r0, c8, c7, 0
    }
}

/**
 *
 * @Name:   armCacheDataFlushVAU()
 *
 * @Description: DCCMVAU - Clean Data Cache by Modified virtual address to Point of Unification
 *
 * @param  Cache address
 *
 * @note  MVA(Modified Virtual Address) relates to the Fast Context Switch Extension(FCSE)
 *        When the FCSE is absent or disabled, the MVA and VA have the same value. However
 *        the term MVA is used throughout the ARMv7 reference manual for cache and TLB
 *        operations.
 *        Please refer to section 4.2.7 C7 registers of ARM Cortex A15 Reference Manual(r4p0)
 *        for more detailed info of DCCMVAU operation
 *
 *****************************************************************************/
INLINE void armCacheDataFlushVAU(void *Address)
{
    __asm
    {
        MCR     p15, 0, Address, c7, c11, 1
    }
}


/**
 *
 * @Name:   armCacheVisibilityAll()
 *
 * @Description: This function invalidate all Translation Lookaside Buffers(TLB) entries
 *               and branch predictor entries
 *
 * @note  Branch predictor hardware typically uses a form of cache to hold branch
 *        information. The ARM architecture permits this branch predictor hardware
 *        to be visible to software, this function will perform branch predictor
 *        maintenance to avoid incorrect execution caused by out-of-date entries
 *        in the branch predictor. Translation Lookaside Buffers(TLB) are an
 *        implementation technique that caches translations or translation table
 *        entries, this function will invalidate all TLB to make sure processor will
 *        get new MMU table entry to the "cache"(TLB) when it accesses the memory regions.
 *
 *****************************************************************************/
INLINE void armCacheVisibilityAll(void)
{
    armDataSync();                                 /* ensure  visibility of the update to translation table walks */
    armMmuInvalidateAllTlbs();                     /* TLBIALL reload TLBS */
    armCacheDataInvalidateBranchPredictor();       /* BPIALL  invalidate branch predication table */
    armDataSync();                                 /* ensure completion of the BP and TLB invalidation */
    armInstructionBarrier();                       /* synchronize context on this processor */
}


/**
 *
 * @Name:   armMmuDomainAccessSet()
 *
 * @Description: This function updates Domain Access Control Register
 *
 * @param Value - value to enable domain access
 *
 *****************************************************************************/
INLINE void armMmuDomainAccessSet(U32 Value)
{
    __asm
    {
        MCR     p15, 0, Value, c3, c0, 0
    }
}

/**
 *
 * @Name:   armMmuVirtToPhysical()
 *
 * @Description: This function use ATS1CYR and PAR to translate virtual address
 *               to physical address.
 *
 * @param VirtualAddress - pointer holds the virtual address
 *
 * @return UL64 - converted physical address
 *
 *****************************************************************************/

INLINE UL64 armMmuVirtToPhysical(void * VirtualAddress)
{
    U32 high;
    U32 low;
    /* Name     CRn opc1 CRm opc2 Width  Type Description
     * ATS1CUR  c7  0    c8  2    32-bit WO   Stage 1 current state unprivileged (PL0) read.
     * ATS1CPR  c7  0    c8  0    32-bit WO   Stage 1 Current state PL1 read
     * PAR      c7  0    c4  0    32-bit RW   Physical Address Register
     * PAR       -  0    c7  -    64-bit RW   Physical Address Register */
    __asm
    {
        MCR p15, 0, VirtualAddress, c7, c8, 0
        ISB
        MRRC p15, 0, low, high, c7
    }

    return (UL64)low | ((UL64)high << 32);
}


#endif /*_ARM_LD_SCAT_H */
#endif /* _ARM_MMU_H */

