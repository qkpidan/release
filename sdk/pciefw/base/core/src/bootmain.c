/***************************************************************************
 *                                                                         *
 *  (c) 2020-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  Bootmain.c
 *          Title:  MMU table and MMU enablement
 *     Programmer:
 *  Creation Date:  Aug 20, 2020
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  08/18/23  PT   DCGS01379926: Changes to fix ramdebug compilation
 *  02/03/23  MS   DCSG01429403: CSET DCSG01413953: Added non-secured uncached memory map
 *  12/05/22  PT   DCSG01314154: Changes for integrating SMM
 *  10/11/22  LT   DCSG01320558: Split OCM to secure and non-secure region
 *  08/16/22  SAN  DCSG01269311: Set MMU SPI0/CS0 entry to non-cached device type
 *  07/14/22  PS   DCSG01236035: Update the MMU mapping for SPI0 and SPI1.
 *  05/16/22  LT   DCSG01054702: Add fault handler for MMU initialization failure
 *  01/20/22  SAN  DCSG01112300: Fix variable used before set compiler warning
 *  08/13/21  LT   DCSG01003709: Add code to support to change MMU mapping
 *                               dynamically during SDK boot
 *  07/20/21  VP   DCSG00992732: Disable D-Cache on Atlas2 A0
 *  06/24/21  PS   DCSG00965004: Add separate MMU entries for SPI0 and SPI1
 *  02/18/21  PS   DCSG00775978: Changed the SPI Flash Cacheable region to RW
 *  11/12/20  VP   DCSG00324014: Add MMU entry for SPI0-CS0 uncached region
 *  08/20/20  SR   DCSG00315994: Initial version
 *
 *
 * Description
 * -----------------------------------------------------------------------
 *  This file contains MMU table entries and routine to enable MMU
 *  This file is newly added in Atlas 2 for MMU enablement and
 *  the content of this file is leveraged from Avenger controller
 *-------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "armMmu.h"

/*
 * The following array contains the regions that are needed.  Depending on how many are 2MB aligned
 * and how many levels are needed changes to this array may require an increase in ARM_MMU_TABLE_NUM
 * in armMmu.h.  If a IBRSTATUS_MMU_REGION_MAP_FAIL fault occurs there is a good chance it means
 * ARM_MMU_TABLE_NUM should be increased.
 */

extern U32 Image$$RAM_DATA$$Base;
extern U32 Image$$RAM_CODE$$Base;
extern U32 Image$$RAM_CODE$$Length;

/* Declare the function to be defined at armCommon.s */
extern void armCleanInvalidateCache(void);

/** Indicates the memory region has been mapped in the MMU. */
const U32 IOP_MEM_REGION_MAPPED             = 0x00000200;

/** The following flag is set for regions that are tested and fail */
const U32 IOP_MEM_REGION_TEST_FAILED        = 0x00000400;

/** MMU static table structure for SDK FW to build HW MMU entry pointed by TTBR */
const ATLAS2_MEM_REGION gArmBootBaseMap[] =
{
#if (RAMDEBUG)
    {
        /** ATLAS2_MEM_REGION_FLAGS_TYPE_NON_SECURE_OCM Cacheable */
        /** Below region is marked as non-secure region, ACP needs to work under non-secure region */
        (PU8)(ATLAS2_UNSECURE_RAM_BASE_EA_ADDR),
        (U32)(ATLAS2_UNSECURE_RAM_SIZE),
        (UL64)(ATLAS2_UNSECURE_RAM_BASE_RA_ADDR | ((ARM_MMU_LONG_BLOCK_DESC_MEMCODE_BASE3 & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_NON_SECURE_OCM | (ATLAS2_MEM_FAST | ATLAS2_MEMORY_ATTRIBUTE_DMA_ABLE | ATLAS2_MEMORY_ATTRIBUTE_CACHED ),
    },
#else  /* RAMDEBUG */
    {
        /** ATLAS2_MEM_REGION_FLAGS_TYPE_OCM - non secure region with Cacheable attribute */
        /* This region holds the memory block common to core 1 and core 0 used for SMM communications */
        (PU8)(ATLAS2_HW_CORE_COMMON_CRAM_BASE_EA_ADDR),
        (U32)(ATLAS2_HW_CORE_COMMON_CRAM_SIZE),
        (UL64)(ATLAS2_HW_CORE_COMMON_CRAM_BASE_EA_ADDR | ((ARM_MMU_LONG_BLOCK_DESC_MEMCODE_BASE3 & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_NS | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_OCM_CORE_COMMON | (ATLAS2_MEM_FAST | ATLAS2_MEMORY_ATTRIBUTE_DMA_ABLE | ATLAS2_MEMORY_ATTRIBUTE_CACHED ),
    },
    {
        /** ATLAS2_MEM_REGION_FLAGS_TYPE_NON_SECURE_OCM Cacheable */
        /** Below region is marked as non-secure region, ACP needs to work under non-secure region */
        (PU8)(ATLAS2_UNSECURE_RAM_BASE_EA_ADDR),
        (U32)(ATLAS2_UNSECURE_RAM_SIZE),
        (UL64)(ATLAS2_UNSECURE_RAM_BASE_RA_ADDR | ((ARM_MMU_LONG_BLOCK_DESC_MEMCODE_BASE3 & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_NS | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_NON_SECURE_OCM | (ATLAS2_MEM_FAST | ATLAS2_MEMORY_ATTRIBUTE_DMA_ABLE | ATLAS2_MEMORY_ATTRIBUTE_CACHED ),
    },
#endif /*RAMDEBUG */
    {
         /** ATLAS2_MEM_REGION_FLAGS_TYPE_OCM_UNCACHED(alias) Non-Cacheable */
         /** Ideally The alias uncached region won't be used at B0 of Atlas2, as all the memory should point to the cache region with ACP support.
             But since ACP hasn't been enabled fully for all the IO masters, so below alias uncached region is still needed **/
        (PU8)(ATLAS2_UNSEC_CRAM_BASE_UNCACHED_RA_ADDR),
        (U32)(ATLAS2_UNSEC_MAX_CRAM_UNCACHED_SIZE),
        (UL64)(ATLAS2_UNSEC_CRAM_BASE_UNCACHED_RA_ADDR | ((ARM_MMU_LONG_BLOCK_DESC_MEMUNCH_BASE3 & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_OCM_UNCACHED | (ATLAS2_MEM_FAST | ATLAS2_MEMORY_ATTRIBUTE_DMA_ABLE),
    },
    {
        /** ATLAS2_MEM_REGION_FLAGS_TYPE_BOOT_ROM */
        (PU8)(ATLAS2_HW_IBR_BOOT_ROM_EA_BASE),
        (U32)(ATLAS2_HW_IBR_BOOT_ROM_SIZE),
        (UL64)(ATLAS2_HW_IBR_BOOT_ROM_RA_BASE | ((ARM_MMU_LONG_BLOCK_DESC_MEMCODE_BASE3 & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RO_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_BOOT_ROM | (ATLAS2_MEM_FAST | ATLAS2_MEMORY_ATTRIBUTE_DMA_ABLE | ATLAS2_MEMORY_ATTRIBUTE_CACHED ),
    },
    {
        /** ATLAS2_MEM_REGION_FLAGS_TYPE_PBAM */
        (PU8)(ATLAS2_HW_PBAM_CORES_EA_BASE),
        (U32)(ATLAS2_HW_PBAM_SIZE),
        (UL64)(ATLAS2_HW_PBAM_CORES_RA_BASE | ((ARM_MMU_LONG_BLOCK_DESC_DEV_BASE & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_PBAM
    },
    {
        /* SPI FLASH (memory mapped SPI0 CS0 location, use device attribute to avoid cache and prefetch done by A15) */
        (PU8)(ATLAS2_HW_SPI_FLASH_EA_BASE),
        (U32)ATLAS2_HW_SPI_FLASH_REGION_SIZE,
        (UL64)(ATLAS2_HW_SPI_FLASH_RA_BASE | ((ARM_MMU_LONG_BLOCK_DESC_DEV_BASE & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_SPI,
    },
    {
        /** SPI0/CS0 BOOT ATLAS2_MEM_REGION_FLAGS_TYPE_SPI_UNCACHED (alias) with device attribute */
        (PU8)(ATLAS2_HW_SPI_FLASH_UNCACHED_EA_BASE),
        (U32)(ATLAS2_HW_SPI_FLASH_UNCACHED_REGION_SIZE),
        (UL64)(ATLAS2_HW_SPI_FLASH_UNCACHED_RA_BASE | ((ARM_MMU_LONG_BLOCK_DESC_DEV_BASE & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_SPI_UNCACHED
    },
    {
        /** SPI0/CS1 ATLAS2_MEM_REGION_FLAGS_TYPE_SPI0_CS1 with device attribute */
        (PU8)(ATLAS2_HW_SPI0_CS1_EA_BASE),
        (U32)(ATLAS2_HW_SPI0_CS1_REGION_SIZE),
        (UL64)(ATLAS2_HW_SPI0_CS1_RA_BASE | ((ARM_MMU_LONG_BLOCK_DESC_DEV_BASE & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_SPI0_CS1
    },
    {
        /** SPI0/CS1 ATLAS2_MEM_REGION_FLAGS_TYPE_SPI0_CS1_UNCACHED (alias) with device attribute*/
        (PU8)(ATLAS2_HW_SPI0_CS1_UNCACHED_EA_BASE),
        (U32)(ATLAS2_HW_SPI0_CS1_UNCACHED_REGION_SIZE),
        (UL64)(ATLAS2_HW_SPI0_CS1_UNCACHED_RA_BASE | ((ARM_MMU_LONG_BLOCK_DESC_DEV_BASE & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_SPI0_CS1_UNCACHED
    },
    {
        /** SPI0/CS2 ATLAS2_MEM_REGION_FLAGS_TYPE_NVSRAM_SPI0 with device attribute */
        (PU8)(ATLAS2_HW_SPI0_CS2_EA_BASE),
        (U32)(ATLAS2_HW_SPI0_CS2_REGION_SIZE),
        (UL64)(ATLAS2_HW_SPI0_CS2_RA_BASE | ((ARM_MMU_LONG_BLOCK_DESC_DEV_BASE & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_NVSRAM_SPI0 | (ATLAS2_MEM_FAST | ATLAS2_MEMORY_ATTRIBUTE_DMA_ABLE ),
    },
    {
        /** SPI1/CS0 ATLAS2_MEM_REGION_FLAGS_TYPE_SPI1_CS0 with device attribute */
        (PU8)(ATLAS2_HW_SPI1_CS0_EA_BASE),
        (U32)(ATLAS2_HW_SPI1_CS0_REGION_SIZE),
        (UL64)(ATLAS2_HW_SPI1_CS0_RA_BASE | ((ARM_MMU_LONG_BLOCK_DESC_DEV_BASE & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_SPI1_CS0
    },
    {
        /** SPI1/CS0 ATLAS2_MEM_REGION_FLAGS_TYPE_SPI1_CS0_UNCACHED (alias) with device attribute */
        (PU8)(ATLAS2_HW_SPI1_CS0_UNCACHED_EA_BASE),
        (U32)(ATLAS2_HW_SPI1_CS0_UNCACHED_REGION_SIZE),
        (UL64)(ATLAS2_HW_SPI1_CS0_UNCACHED_RA_BASE | ((ARM_MMU_LONG_BLOCK_DESC_DEV_BASE & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_SPI1_CS0_UNCACHED
    },
    {
        /** SPI1/CS1 ATLAS2_MEM_REGION_FLAGS_TYPE_NVSRAM_SPI1 with device attribute */
        (PU8)(ATLAS2_HW_SPI1_CS1_EA_BASE),
        (U32)(ATLAS2_HW_SPI1_CS1_REGION_SIZE),
        (UL64)(ATLAS2_HW_SPI1_CS1_RA_BASE | ((ARM_MMU_LONG_BLOCK_DESC_DEV_BASE & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_NVSRAM_SPI1 | (ATLAS2_MEM_FAST | ATLAS2_MEMORY_ATTRIBUTE_DMA_ABLE ),
    },
    {
        /** ATLAS2_MEM_REGION_FLAGS_TYPE_PSB0 (6MB) */
        (PU8)(ATLAS2_HW_PSB_REGS_EA_BASE),
        (U32)(ATLAS2_HW_PSB_REGS_SIZE),
        (UL64)(ATLAS2_HW_PSB_REGS_RA_BASE | ((ARM_MMU_LONG_BLOCK_DESC_DEV_BASE & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_PSB0
    },
    {
        /**ATLAS2_MEM_REGION_FLAGS_TYPE_CS_DBG */
        (PU8)(ATLAS2_HW_CS_DBG_REGS_BASE_EA_ADDR),
        (U32)(ATLAS2_HW_CS_DBG_REGS_SIZE),
        (UL64)(ATLAS2_HW_CS_DBG_REGS_BASE_RA_ADDR | ((ARM_MMU_LONG_BLOCK_DESC_DEV_BASE & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_CS_DBG
    },
    {
        /**ATLAS2_MEM_REGION_TYPE_GIC */
        (PU8)(ATLAS2_HW_ARMGIC_EA_BASE),
        (U32)(ATLAS2_HW_ARMGIC_SIZE),
        (UL64)(ATLAS2_HW_ARMGIC_RA_BASE | ((ARM_MMU_LONG_BLOCK_DESC_DEV_BASE & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_TYPE_GIC
    },
    {
        /** ATLAS2_MEM_REGION_FLAGS_TYPE_CRAM_CFG */
        (PU8)(ATLAS2_HW_CRAM_REGS_BASE_EA_ADDR),
        (U32)(ATLAS2_HW_CRAM_REGS_SIZE),
        (UL64)(ATLAS2_HW_CRAM_REGS_BASE_RA_ADDR | ((ARM_MMU_LONG_BLOCK_DESC_DEV_BASE & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_CRAM_CFG
    },
    {
        /** ATLAS2_MEM_REGION_FLAGS_TYPE_ETHERNET */
        (PU8)(ATLAS2_HW_ETHERNET_EA_BASE),
        (U32)(ATLAS2_HW_ETHERNET_SIZE),
        (UL64)(ATLAS2_HW_ETHERNET_RA_BASE | ((ARM_MMU_LONG_BLOCK_DESC_DEV_BASE & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_ETHERNET
    },
    {
        /** ATLAS2_MEM_REGION_FLAGS_TYPE_PSW (9MB) */
        (PU8)(ATLAS2_HW_PSW_EA_BASE),
        (U32)(ATLAS2_HW_PSW_SIZE),
        (UL64)(ATLAS2_HW_PSW_RA_BASE | ((ARM_MMU_LONG_BLOCK_DESC_DEV_BASE & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_PSW
    },
    {
        /** ATLAS2_MEM_REGION_FLAGS_TYPE_CCR */
        (PU8)(ATLAS2_CCR_REGS_EA_BASE),
        (U32)(ATLAS2_CCR_REGS_MAP_SIZE),
        (UL64)(ATLAS2_CCR_REGS_RA_BASE | ((ARM_MMU_LONG_BLOCK_DESC_DEV_BASE & ~((UL64)(ARM_MMU_LONG_BLOCK_DESC_AP_MASK))) | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_CCR
    },
    {
        (PU8)0,
        (U32)0,
        (UL64)0,
        (U32)0,
    }
};

/** MMU entry template for non-text section of SDK image */
const ATLAS2_MEM_REGION gRegionSDKDataTemplate =
    {
        /* SDK Data Template (it will be updated at main FW to refect the real physical address and length of the data section) */
        (PU8)(0),
        (U32)(0),
        (UL64)(((ARM_MMU_LONG_BLOCK_DESC_MEMCODE_BASE3 & ~ARM_MMU_LONG_BLOCK_DESC_AP_MASK) | (UL64)ARM_MMU_LONG_BLOCK_DESC_NO_EXEC_LL | (UL64)ARM_MMU_LONG_BLOCK_DESC_AP_RW_ANY)),
        (U32)ATLAS2_MEM_REGION_FLAGS_TYPE_SDK_DATA | (ATLAS2_MEM_FAST | ATLAS2_MEMORY_ATTRIBUTE_DMA_ABLE | ATLAS2_MEMORY_ATTRIBUTE_CACHED ),
    };

/**
 * @Name:   armInitAddRegion()
 *
 * @Description: This subroutine adds the source region to the memory
 *        info (region) array.
 *
 * @param PtrMemInfo  Pointer to region structures
 * @param PtrRegion   Pointer to region structure to add
 * @param IsDuplicate if TRUE no check for duplication will be made
 *
 * @return NULL if error, pointer to new region otherwise
 *
 * @note  PtrRegion points to the source region defined at gArmBootBaseMap and gRegionSDKDataTemplate
 *        PtrMemInfo points to the global structure gAtlas2BootParams, which holds the total memory
 *        region info defined by ATLAS2_MEM_REGION_TYPE_MAX.
 *        This function tries to check whether the source region has been added to the MMU table or not,
 *        if it's the new memory region, then FW copies the region info to the memory info array maintained
 *        by gAtlas2BootParams
 *
 * *****************************************************************************/
static ATLAS2_MEM_REGION * armInitAddRegion( ATLAS2_MEM_PARAMS *PtrMemInfo, const ATLAS2_MEM_REGION *PtrRegion, const U32 isDuplicate )
{
    U32 region;
    ATLAS2_MEM_REGION *ptrNewRegion;

    ptrNewRegion = NULL;

    if (PtrMemInfo->NumRegions < ATLAS2_MEM_REGIONS_MAX)
    {
        if (isDuplicate == FALSE)
        {
            for (region = 0; region < PtrMemInfo->NumRegions; region++)
            {
                if (ATLAS2_MEM_REGION_FLAGS_TYPE_GET_VAL(PtrMemInfo->Region[region].Flags) ==
                    ATLAS2_MEM_REGION_FLAGS_TYPE_GET_VAL(PtrRegion->Flags))
                {
                    /* Already included (return NULL)  */
                    return ptrNewRegion;
                }
            }
        }
        ptrNewRegion = &PtrMemInfo->Region[PtrMemInfo->NumRegions];
        memcpy(ptrNewRegion, PtrRegion, sizeof(PtrMemInfo->Region[0]));
        PtrMemInfo->NumRegions++;
    }

    return ptrNewRegion;
}



/**
 * @Name:   armMmuEnable()
 *
 * @Description: This subroutine initializes the mmu tables and finally enables
 *               the MMU if it's not enabled at the previous boot stage
 *
 * @param PtrMemInfo  Pointer to region structures
 *
 * *****************************************************************************/
void armMmuEnable( ATLAS2_MEM_PARAMS *PtrMemInfo )
{
    U32                            mair0, mair1;
    volatile U32                   SCTLR;
    volatile U32                   mmuTableBaseVar;
    ARM_MMU_LONG_BLOCK_DESCRIPTOR *ptrFirstTable;
    ATLAS2_MEM_REGION             *ptrRegion;
    const ATLAS2_MEM_REGION       *ptrSrcRegion;
    ARM_MMU_LONG_BLOCK_DESCRIPTOR *ptrLong;
    U32                            low;
    U32                            high;
    U32                            tableIndex;
#if !COSIM
    U32                            address;
    ATLAS2_MEM_REGION              region;
    U32                            secureOcmMappedSize;
#endif

    /** These below asserts just to make sure fowllowing TTB size is 4K aligned value
     *  and if any new MMU table is added ,ARM_MMU_TABLE_NUM  is to be increased
     *  and corresponding MEM_REGION is also to be introduced in ATLAS2_MEM_REGION_TYPE_ENUM
     */

    /** Assert to check if TTB size is 4K aligned */
    COMPILER_ASSERT((TTB_SIZE % 4096) == 0);

    /** Assert to check number of MMU table entry is less than or equals the number of MEM regions, there
     *  is an all zero region padded at the bottom of gArmBootBaseMap to make sure FW could judge
     *  the boundary of MMU static table that FW needs to build.
     */
    COMPILER_ASSERT((sizeof(gArmBootBaseMap))/sizeof(ATLAS2_MEM_REGION) <= ARM_MMU_TABLE_NUM);

    /* Initialize tables */
    armMmuTableQueueInit();

    /*
     * Cortex-A15 supports two translation tables
     * Configure translation table base (TTB) control register cp15,c2
     * to indicate we are using long format and TTB register 0.
     * ARM_MCR_TTBCR_T0SZ==0 && ARM_MCR_TTBCR_T1SZ == 0
     */
    armTTBCRSet(ARM_MCR_TTBCR_BASE_INIT);
    mair0 = ARM_MMU_MAIR0_ATTR_INIT;
    mair1 = ARM_MMU_MAIR1_ATTR_INIT;
    armMairSet(mair0,mair1);

    /*=================================================================== */
    /* Setup domain control register - Enable all domains to client mode */
    /*=================================================================== */
    armMmuDomainAccessSet(0x55555555);

    /* Allocate a table */
    ptrFirstTable = armMmuTableQueueAlloc();
    if (ptrFirstTable == NULL)
    {
        mmuDebugPrintf("Couldn't allocate the first MMU table pointer due to empty queue and put chip into recovery mode\r\n");
        armMmuFault();
        /* Fault should halt FW but return in case */
        return;
    }

    /* Save the MMU table pointer to the volatile variable to make sure the table address could
       be retrieved from memory when it needs to be used */
    mmuTableBaseVar = (U32)ptrFirstTable;

    /* Save the new SDK MMU table address for debug dump and MMU entry configuration */
    armMmuTableBaseInit((UL64)ptrFirstTable);

    /*=================================================================== */
    /* LONG FORM PAGE TABLE generation */
    /* The purpose behind using LONG form is so that we can optionally insert */
    /* a page table later to make certain sections read only (executable) */
    /* These will be 4K aligned boundaries so very flexible. */
    /* Because we programed the TTBCR as mentioned above the first level table */
    /* will be decoded as level 1 so 1G partitions. */
    /* */
    /* Initially the first level will be 2 block entries and 2 tables */
    /* The lower table will be used to map code and static data. */
    /* The middle entries will map large blocks of DDR (frames et al) */
    /* The top table will be used to map the various cores */
    /* */
    /* Memory usage - */
    /* First table - 8-byte (64-bit) * 3+1 = 32 bytes */
    /* Each Second level table - 512 entries * 8-byte = 4K bytes */
    /* */
    /*=================================================================== */

    /*=================================================================== */
    /* Setup 4 long form entries for 4G total (1G * 4)  */
    /*=================================================================== */
    /* NOTE: Conversion to U32 eliminates no-exec bits */
    low = ((U32)ARM_MMU_LONG_BLOCK_DESC_DEV_BASE) & ~ARM_MMU_LONG_BLOCK_DESC_AF;
    high = ARM_MMU_LONG_BLOCK_DESC_BASE_MSW;
    for (tableIndex = 0, ptrLong = ptrFirstTable; tableIndex < 4; tableIndex++, ptrLong++)
    {
        ptrLong->u.Dword[0] = low;
        ptrLong->u.Dword[1] = high;
        low += ARM_MMU_LONG_BLOCK_1G; /* next 1G physical address */
    }

    /* Set up initial region information based gArmBootBaseMap[] */
    ptrSrcRegion = &gArmBootBaseMap[0];
    while ( ptrSrcRegion->Size  != 0 )
    {
        /* Add this one to the regions */
        ptrRegion = armInitAddRegion(PtrMemInfo, ptrSrcRegion, FALSE);
        if (ptrRegion != NULL)
        {
            /* Add it to the tables */
            armMmuMapRegionNFault( ptrRegion, ARM_MMU_LONG_BLOCK_DESC_UNDEF_INDEX, TRUE );
            ptrRegion->Flags |= IOP_MEM_REGION_MAPPED;
        }
        else
        {
            mmuDebugPrintf("MMU region isn't added successfully and put chip into recovery mode\r\n");
            armMmuFault();
        }
        ptrSrcRegion++;
    }

#if !COSIM
    address = (U32)&Image$$RAM_DATA$$Base;

    /* Check the alignement of the RAM data section, it has to be 4K aligned defined at linker file */
    if (ALIGN_BOUNDARY_P2(address, 4096) != address)
    {
        mmuDebugPrintf("Unexpected RAM data alignment is detected and put chip into recovery mode\r\n");
        armMmuFault();
    }

    /* Check whether there is memory bubble between RAM_CODE and data section, default linker file shouldn't insert any section
     * between them, if customer needs to change linker file per SDK design, they need to be aware of this requirement, otherwise
     * related MMU code has to be modified, below check could be put into linker filer with ScatterAssert as well
     */
     if (ALIGN_BOUNDARY_P2((U32)&Image$$RAM_CODE$$Base + (U32)&Image$$RAM_CODE$$Length, 4096) != address)
     {
        mmuDebugPrintf("Unexpected section inserted between RAM_CODE and RAM_DATA and put chip into recovery mode\r\n");
        armMmuFault();
     }

     /* Get the SDK data template to build the MMU table entry at run time */
     region = gRegionSDKDataTemplate;

     secureOcmMappedSize = ATLAS2_SECURE_RAM_SIZE + ATLAS2_HW_CORE_COMMON_CRAM_SIZE;

     if (secureOcmMappedSize > address)
     {
         region.PtrEaBase     = (PU8)(address);
         region.Size = secureOcmMappedSize - address;
         region.PhyAddressBase &= ~ARM_MMU_LONG_BLOCK_DESC_PHYADDR_MASK;
         region.PhyAddressBase |= (UL64)(address);

         /* Add the region to the MMU tables and mark it as accessible
          * RAM_DATA section will be RW and XN and PXN attribute will be set
          */
         armMmuMapRegionNFault( &region, ARM_MMU_LONG_BLOCK_DESC_UNDEF_INDEX, TRUE );
         /* Set up new address value for the configuration of the non-secure region */
         address = secureOcmMappedSize;
     }

     region.PtrEaBase     = (PU8)(address);
     region.Size          = ATLAS2_HW_MAX_CRAM_SIZE - address;
     region.PhyAddressBase &= ~ARM_MMU_LONG_BLOCK_DESC_PHYADDR_MASK;
     region.PhyAddressBase |= (UL64)(address);
     /* Set up non-secure region flag */
     region.PhyAddressBase |= ARM_MMU_LONG_BLOCK_DESC_NS;

     armMmuMapRegionNFault( &region, ARM_MMU_LONG_BLOCK_DESC_UNDEF_INDEX, TRUE );

#if ARM_MMU_DEBUG_PRINTS
     /* Dump the local static MMU table */
     armMmuDump(TRUE);
#endif
#endif

    SCTLR = armSCTLRGet();
    /* MMU should be already enabled at IBR, so Dcache should be enabled as well, check
       Dcache and run the invalidation and flush operation after that */
    if (SCTLR & ARM_MCR_SCTLR_C)
    {
        /* Invalidate and flush all the cache */
        /* Please refer to the function defined at armCommmon.s for non-pic object */
        armCleanInvalidateCache();
    }

    /* TTBR0 contains the new address of the translation table base */
    armTTBR0Set(mmuTableBaseVar);

    /* For Cosim environment, the RAM and Flash image will be copied to OCM through backdoor method
       without IBR invovlement, so the MMU and cache need to be enabled at SDK FW */
    if (!(SCTLR & ARM_MCR_SCTLR_M))
    {
        SCTLR |= ARM_MCR_SCTLR_M | ARM_MCR_SCTLR_C | ARM_MCR_SCTLR_I | ARM_MCR_SCTLR_Z;
    }
    else
    {
        /* Ensure visibility of update to translation table walks */
        armMemorySync();
        /* Wait for update to complete  */
        armInstructionBarrier();
        /* TLBIALLI    invalidate associated tlbs */
        armMmuInvalidateAllTlbs();
        /* BPIALL      invalidate branch predication table */
        armCacheDataInvalidateBranchPredictor();
        /* Ensure visibility of update to translation table walks */
        armMemorySync();
        /* Synchronize context on this processor */
        armInstructionBarrier();
    }

    if ( (haliRegsAccessGetChipDevId() == PCI_DEVICE_ID_PEX89000_HLC) &&
         (haliRegsAccessGetChipRevLevel() == HAL_SWITCH_REVISION_A0) )
    {
        /* If HLC A0, then disable Dcache as the temp workaround due to ACP coherency issue */
        SCTLR &= ~ARM_MCR_SCTLR_C;
    }

    armSCTLRset(SCTLR);
}
