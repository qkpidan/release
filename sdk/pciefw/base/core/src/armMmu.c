/***************************************************************************
 *                                                                         *
 *  (c) 2020-2022 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  armMmu.c
 *          Title:  ARM Cache and MMU handling routines
 *     Programmer:
 *  Creation Date:  Aug 20, 2020
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  03/16/22  LT    DCSG01160935: Coverity fix: Remove the unused function 
 *                  armMmuMap to avoid coverity issue
 *  08/13/21  LT    DCSG01003709: Update MMU new design: configure MMU without
                    disable/enable at the middle of the boot
 *  08/20/20  SR    DCSG00315994: Initial version
 *
 *
 * Description
 * -----------------------------------------------------------------------
 *  This file contains defines and strutures for ARM Cache and MMU
 *  handling routines
 *  This file is newly added in Atlas 2 for MMU enablement and
 *  the content of this file is leveraged from Avenger controller
 *-------------------------------------------------------------------------
 */


#include "haliApi.h"
#include "armMmu.h"
#include "cliCore.h"

static ARM_MMU_LONG_BLOCK_DESCRIPTOR  *gArmMmuTables[ARM_MMU_TABLE_NUM+1];
static ARM_MMU_LONG_BLOCK_DESCRIPTOR  **gPtrArmMmuTableTail;
static ARM_MMU_LONG_BLOCK_DESCRIPTOR  **gPtrArmMmuTableHead;

static UL64 gLocalTTBR0;

/*
 * Need to place these constants in RAM for certain cases
 */
const ARM_MMU_TABLE_SIZE_STRUCT gArmMmuTableSizes[ARM_MMU_LONG_MAX_LEVELS] =
    {
        {ARM_MMU_LONG_BLOCK_1G, ARM_MMU_LONG_BLOCK_1G_MAX, 30},
        {ARM_MMU_LONG_BLOCK_2MB, ARM_MMU_LONG_BLOCK_2MB_MAX, 21}
#if ARM_MMU_LONG_MAX_LEVELS > 2
        ,{ARM_MMU_LONG_BLOCK_4K, ARM_MMU_LONG_4K_LEV3_MAX, 12}
#endif
    };

const ARM_MMU_LONG_DESC_TYPE gArmLongDescType[ARM_MMU_LONG_MAX_LEVELS] =
    {
        {ARM_MMU_LONG_TABLE_DESC_TYPE_BLOCK,    ARM_MMU_LONG_TABLE_DESC_TYPE_TABLE,
         ARM_MMU_LONG_TABLE_DESC_TYPE_IGNORE,   ARM_MMU_LONG_TABLE_DESC_TYPE_RESERVE },
        {ARM_MMU_LONG_TABLE_DESC_TYPE_BLOCK,    ARM_MMU_LONG_TABLE_DESC_TYPE_TABLE,
         ARM_MMU_LONG_TABLE_DESC_TYPE_IGNORE,   ARM_MMU_LONG_TABLE_DESC_TYPE_RESERVE }
#if ARM_MMU_LONG_MAX_LEVELS > 2
       ,{ARM_MMU_LONG_TABLE_DESC_TYPE3_BLOCK,    0xFFFFFFFF, /* impossible value */
         ARM_MMU_LONG_TABLE_DESC_TYPE3_IGNORE0,  ARM_MMU_LONG_TABLE_DESC_TYPE3_RESERVE }
#endif
    };

/** TTBR0 base address is always 4K aligned with AlignExpr function used at scatter file for mmu_table */
#define ARM_MMU_TABLE_BASE (U8 *)((U32)&gAtlas2MmuTables[0])

/**
 * @Name: armMmuTableQueueAlloc()
 *
 * @Description: This function Returns a pointer to a MMU table region.
 *
 * @param void
 *
 * @return NULL if error, pointer to table regions otherwise
 * *****************************************************************************/

ARM_MMU_LONG_BLOCK_DESCRIPTOR * armMmuTableQueueAlloc(void)
{
    ARM_MMU_LONG_BLOCK_DESCRIPTOR **ptrTail;
    ARM_MMU_LONG_BLOCK_DESCRIPTOR  *ptrLong;

    ptrTail = gPtrArmMmuTableTail;
    /** Check for empty */
    if (ptrTail == gPtrArmMmuTableHead)
    {
        /** Queue is already empty, error */
        return NULL;
    }
    ptrLong = *ptrTail;
    /** Pre-Increment head with rollover to check for full */
    ptrTail = ptrTail + 1;
    if (ptrTail >= &gArmMmuTables[ARM_MMU_TABLE_NUM+1])
    {
        ptrTail = &gArmMmuTables[0];
    }

    /** All is well, update the queue */
    gPtrArmMmuTableTail = ptrTail;
    return ptrLong;
}


/**
 * @Name: armMmuTableQueueFree()
 *
 * @Description:  Add Descriptor to the queue of table memory.
 *
 * @param PtrLong pointer to Descriptor to be added to the table memory
 *
 * @return zero if successful, non-zero otherwise
 ******************************************************************************/
static U32 armMmuTableQueueFree(ARM_MMU_LONG_BLOCK_DESCRIPTOR *PtrLong)
{
    ARM_MMU_LONG_BLOCK_DESCRIPTOR **ptrHead;
    ARM_MMU_LONG_BLOCK_DESCRIPTOR **ptrOldHead;

    ptrOldHead = gPtrArmMmuTableHead;

    /* Pre-Increment head with rollover to check for full */
    ptrHead    = ptrOldHead + 1;
    if (ptrHead >= &gArmMmuTables[ARM_MMU_TABLE_NUM+1])
    {
        ptrHead = &gArmMmuTables[0];
    }

    /** Check for full */
    if (ptrHead == gPtrArmMmuTableTail)
    {
        /** Queue is already full, error */
        return 1;
    }

    /** All is well, update the queue */
    *ptrOldHead = PtrLong;
    gPtrArmMmuTableHead = ptrHead;
    return 0;
}

/**
 * @Name: armMmuTableQueueInit()
 *
 * @Description: This function Initialize the queue of MMU tables
 * *****************************************************************************/

void armMmuTableQueueInit(void)
{
    ARM_MMU_LONG_BLOCK_DESCRIPTOR       *ptrBlock;
    U32                                  tableNum;

    /** Set the queue to empty */
    gPtrArmMmuTableTail = &gArmMmuTables[0];
    gPtrArmMmuTableHead = &gArmMmuTables[0];

    /** add all unused tables from the the table region */
    ptrBlock  = (ARM_MMU_LONG_BLOCK_DESCRIPTOR *)(ARM_MMU_TABLE_BASE + (ARM_MMU_TABLE_SIZE*ARM_MMU_TABLE_NUM_PREALLOC));

    /** NOTE: Don't put the last table on the stack as speculative fetches seem to cause problems */
    for (tableNum = ARM_MMU_TABLE_NUM_PREALLOC; tableNum < ARM_MMU_TABLE_NUM;
            tableNum++,
            ptrBlock += ARM_MMU_LONG_MAX_ELEMENTS)
    {
        /** Add linker allocated table areas to the queue*/
        armMmuTableQueueFree(ptrBlock);
    }
}


/**
 * @Name: armMmuTableBase()
 *
 * @Description: this funcion retrieves the base of the appropriate MMU table
 *
 * @param  VirtAddr 32-bit virtual address (My not be used
 *                  unless multiple tables)
 *
 * @return Hardware Pointer to MMU Table
 *******************************************************************************/
INLINE ARM_MMU_LONG_BLOCK_DESCRIPTOR * armMmuTableBase(U32 VirtAddr)
{
    UL64 ttbr0;
    UL64 address;
    ARM_MMU_LONG_BLOCK_DESCRIPTOR *ptrLong;

    ttbr0   = armGetLocalTTBR0();
    address = ttbr0 & ARM_MCR_TTBR0_64_ADDRESS_MASK;
    /** Assume 1:1 mapping for tables */
    ptrLong = (ARM_MMU_LONG_BLOCK_DESCRIPTOR *)((U32)address);

    return ptrLong;
}


#if ARM_MMU_INTERATIVE_WALK
/**
 * @Name:   armMmuTableWalk()
 *
 * @Description: Find the block element related to VirtAddr in the MMU
 *        tables (iterative version, slow)
 *
 * @param  VirtOffset 32-bit virtual address
 * @param  VirtAddr   Targeted Virtual Address base
 * @param  PtrParam   Input: Pointer to first table descriptor,
 *
 * @return NULL on error, PtrParam otherwise
 *******************************************************************************/
static ARM_MMU_LONG_BLOCK_PARAM * armMmuTableWalk(U64 VirtOffset, U32 VirtAddr, ARM_MMU_LONG_BLOCK_PARAM *PtrParam)
{
    U64                                tabAddr;
    U64                                address;
    ARM_MMU_LONG_BLOCK_DESCRIPTOR         *ptrLong;
    ARM_MMU_LONG_TABLE_DESCRIPTOR         *ptrTable;
    const ARM_MMU_TABLE_SIZE_STRUCT       *ptrTableParams;
    U32                                    ix;
    U32                                    descType;
    U32                                    level;
    ARM_MMU_LONG_BLOCK_PARAM              *result;

    ptrLong = PtrParam->ptrDescriptor;
    level   = PtrParam->level;

    ptrTableParams = armMmuTableSize(level);
    if (ptrTableParams == NULL)
    {
        return NULL;
    }

    /* Walk this particular table to find the location */
    for (ix = 0, address  = VirtOffset; ix < ptrTableParams->MaxElements; ix++, address += ptrTableParams->ElementSize, ptrLong++)
    {
        /* Is this Virtual Address contained in this memory block? */
        if (VirtAddr >= address  && VirtAddr < (address + ptrTableParams->ElementSize) )
        {
            /* Yes, find block or table within */
            descType = ptrLong->u.Dword[0] & ARM_MMU_LONG_BLOCK_DESC_TYPE_MASK;
            if (descType == gArmLongDescType[level].Block)
            {
                /* Found the block, return a pointer to it */
                PtrParam->ptrDescriptor = ptrLong;
                PtrParam->level         = level;
                PtrParam->ElementSize   = ptrTableParams->ElementSize;
                PtrParam->MaxElements   = ptrTableParams->MaxElements;
                PtrParam->ElementIndex  = ix;
                return PtrParam;
            }
            else if (descType == gArmLongDescType[level].Table)
            {
                /* Get the address of the table for the next level */
                ptrTable = (ARM_MMU_LONG_TABLE_DESCRIPTOR *)ptrLong;
                tabAddr = ptrTable->u.Qword & ARM_MMU_LONG_TABLE_DESC_PHYADDR_MASK;
                /* NOTE: assume 1:1 mapping ... */
                PtrParam->ptrDescriptor = (ARM_MMU_LONG_BLOCK_DESCRIPTOR *)(U32)tabAddr;
                PtrParam->level += 1;
                /* block flag should be the same */
                result = armMmuTableWalk(address, VirtAddr, PtrParam);
                if (result != NULL && (PtrParam->flags & ARM_MMU_LONG_BLOCK_PARAM_FLAGS_TYPE_MASK)==ARM_MMU_LONG_BLOCK_PARAM_FLAGS_TYPE_TABLE)
                {
                    /*
                     * This might be the return of a recursive call.  Only modify the entry if this is the first level, i.e.
                     * If this cannot be a table because the level is > supported level (this covers differing type format) or
                     * if the descriptor returned is a block
                     */
                    if (result->level > ARM_MMU_LONG_MAX_TABLE_LEVEL ||
                        (result->ptrDescriptor->u.Dword[0] & ARM_MMU_LONG_TABLE_DESC_TYPE_MASK) == ARM_MMU_LONG_TABLE_DESC_TYPE_BLOCK)
                    {
                        /* If the table entry was requested change the result before returning */
                        result->ptrDescriptor = ptrLong;
                        result->level         = level;
                        result->ElementSize   = ptrTableParams->ElementSize;
                        result->MaxElements   = ptrTableParams->MaxElements;
                        result->ElementIndex  = ix;
                    }
                }
                return result;
            }
            else
            {
                mmuDebugPrintf("ERROR - bad block type %08x\r\n", ptrLong->u.Dword[0]);
                return NULL;
            }
        }
    }
    return NULL;
}
#else  /* ARM_MMU_INTERATIVE_WALK */

/**
 * @Name: armMmuTableWalk()
 *
 * @Description: Find the block element related to VirtAddr in the MMU
 *        tables (iterative version, slow)
 *
 * @param  VirtOffset 32-bit virtual address
 * @param  VirtAddr   Targeted Virtual Address base
 * @param  PtrParam   Input: Pointer to first table descriptor,
 *
 * @return NULL on error, PtrParam otherwise
 ************************************************************************************/
static ARM_MMU_LONG_BLOCK_PARAM * armMmuTableWalk(UL64 VirtOffset, U32 VirtAddr, ARM_MMU_LONG_BLOCK_PARAM *PtrParam)
{
    UL64                                   tabOffset;
    UL64                                   tabAddr;
    UL64                                   address;
    ARM_MMU_LONG_BLOCK_DESCRIPTOR         *ptrLong;
    ARM_MMU_LONG_TABLE_DESCRIPTOR         *ptrTable;
    const ARM_MMU_TABLE_SIZE_STRUCT       *ptrTableParams;
    U32                                    ix;
    U32                                    descType;
    U32                                    level;
    ARM_MMU_LONG_BLOCK_PARAM              *result;

    ptrLong = PtrParam->ptrDescriptor;
    level   = PtrParam->level;

    ptrTableParams = armMmuTableSize(level);
    if (ptrTableParams == NULL)
    {
        return NULL;
    }

    /* Calculate table entry based upon address and element size */
    tabOffset = (VirtAddr - VirtOffset);
    ix        = tabOffset >> ptrTableParams->Shift;
    if (ix >= ptrTableParams->MaxElements)
    {
        return NULL; /* out of table range */
    }
    ptrLong  += ix;
    address   = VirtOffset + ptrTableParams->ElementSize * ix;

    armMemoryBarrier();
    armDataSync();

    /** Yes, find block or table within */
    descType = ptrLong->u.Dword[0] & ARM_MMU_LONG_BLOCK_DESC_TYPE_MASK;
    if (descType == gArmLongDescType[level].Block)
    {
        /* Found the block, return a pointer to it */
        PtrParam->ptrDescriptor = ptrLong;
        PtrParam->level         = level;
        PtrParam->ElementSize   = ptrTableParams->ElementSize;
        PtrParam->MaxElements   = ptrTableParams->MaxElements;
        PtrParam->ElementIndex  = ix;
        return PtrParam;
    }
    else if (descType == gArmLongDescType[level].Table)
    {
        /* Get the address of the table for the next level */
        ptrTable = (ARM_MMU_LONG_TABLE_DESCRIPTOR *)ptrLong;
        tabAddr = ptrTable->u.Qword & ARM_MMU_LONG_TABLE_DESC_PHYADDR_MASK;
        /* NOTE: assume 1:1 mapping ... */
        PtrParam->ptrDescriptor = (ARM_MMU_LONG_BLOCK_DESCRIPTOR *)(U32)tabAddr;
        PtrParam->level += 1;
        /* block flag should be the same */
        result = armMmuTableWalk(address, VirtAddr, PtrParam);
        if (result != NULL && (PtrParam->flags & ARM_MMU_LONG_BLOCK_PARAM_FLAGS_TYPE_MASK)==ARM_MMU_LONG_BLOCK_PARAM_FLAGS_TYPE_TABLE)
        {
            /*
             * This might be the return of a recursive call.  Only modify the entry if this is the first level, i.e.
             * If this cannot be a table because the level is > supported level (this covers differing type format) or
             * if the descriptor returned is a block
             */
            if (result->level > ARM_MMU_LONG_MAX_TABLE_LEVEL ||
                (result->ptrDescriptor->u.Dword[0] & ARM_MMU_LONG_TABLE_DESC_TYPE_MASK) == ARM_MMU_LONG_TABLE_DESC_TYPE_BLOCK)
            {
                /* If the table entry was requested change the result before returning */
                result->ptrDescriptor = ptrLong;
                result->level         = level;
                result->ElementSize   = ptrTableParams->ElementSize;
                result->MaxElements   = ptrTableParams->MaxElements;
                result->ElementIndex  = ix;
            }
        }
        return result;
    }
    else
    {
        mmuDebugPrintf("ERROR - bad block type %08x\r\n", ptrLong->u.Dword[0]);
        return NULL;
    }
}
#endif /* ARM_MMU_INTERATIVE_WALK */

/**
 * @Name: armMmuVtoP()
 *
 * @Description: This function find the block descriptor associated
 *               with the given virtual address.
 *
 * @param  PtrVirt - virtual address
 * @param  PtrLongParam - pointer to long param memory for return result
 *
 * @return NULL on error, pointer to descriptor otherwise
 ******************************************************************************/

ARM_MMU_LONG_BLOCK_PARAM * armMmuVtoP(void *PtrVirt, ARM_MMU_LONG_BLOCK_PARAM *PtrLongParam)
{
    ARM_MMU_LONG_BLOCK_DESCRIPTOR     *ptrTableStart;

    /* Get the table base */
    ptrTableStart = armMmuTableBase((PTR_SIZED_INT)PtrVirt);
    PtrLongParam->ptrDescriptor = ptrTableStart;
    PtrLongParam->level         = 0;
    PtrLongParam->flags         = ARM_MMU_LONG_BLOCK_PARAM_FLAGS_TYPE_BLOCK;
    /* Look for the base of the region */
    return armMmuTableWalk(0, (PTR_SIZED_INT)PtrVirt, PtrLongParam);
}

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

U32 mmuVirtualToPhysical(PTR_SIZED_INT PtrVirt, PU64 PtrPhyAddr)
{
#if !ARM_MMU_USE_HARDWARE_VIRTUAL_TO_PHYSICAL
    ARM_MMU_LONG_BLOCK_PARAM           longParam;
    ARM_MMU_LONG_BLOCK_PARAM          *ptrLongParam;
#endif
    UL64                            phyAddr;

#if ARM_MMU_USE_HARDWARE_VIRTUAL_TO_PHYSICAL
    phyAddr = armMmuVirtToPhysical((U8 *)PtrVirt);
    *(UL64 *)PtrPhyAddr = (phyAddr & ARM_MMU_64BIT_PAR_PA);
    PtrPhyAddr->Field.Low |= (PtrVirt & (PTR_SIZED_INT)(~ARM_MMU_64BIT_PAR_PA));
    return ((phyAddr & ARM_MMU_64BIT_PAR_FAULT)?-1:0);
#else
    /** Get the long descriptor */
    PtrPhyAddr->Field.High = 0;
    PtrPhyAddr->Field.Low  = 0;
    ptrLongParam = armMmuVtoP((void *)PtrVirt, &longParam);
    if (ptrLongParam != NULL)
    {
        /** Eliminate the descriptor parameter bits from the address */
        phyAddr = (longParam.ptrDescriptor->u.Qword & ARM_MMU_LONG_TABLE_DESC_PHYADDR_MASK);
        /** Or in the lower bits */
        phyAddr |= (PtrVirt & (PTR_SIZED_INT)(~ARM_MMU_LONG_TABLE_DESC_PHYADDR_MASK));
        PtrPhyAddr->Field.High = phyAddr >> 32;
        PtrPhyAddr->Field.Low  = (U32)phyAddr;
    }
    /** Generate a boolean output for compatibility */
    return (ptrLongParam == NULL);
#endif
}


/**
 * @Name:   mmuVirtualToPhysical()
 *
 * @Description: Determines the maximum alignment that may be used for the
 *        given target
 *
 * @param  Address Input address
 *
 * @return The maximum table element size that will match the
 *         input. NULL on error, table size pointer otherwise
 ******************************************************************************/
static const ARM_MMU_TABLE_SIZE_STRUCT * armMmuAlignment(U32 Address)
{
    U32 level;

    for (level = 0; level < ARM_MMU_LONG_MAX_LEVELS; level++)
    {
        if ( (Address & (gArmMmuTableSizes[level].ElementSize-1)) == 0)
        {
            return &gArmMmuTableSizes[level];
        }
    }
    return 0;
}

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

ARM_MMU_LONG_TABLE_DESCRIPTOR * armMmuCreateTable(U32 VirtAddr,
                                                      ARM_MMU_LONG_BLOCK_DESCRIPTOR *PtrMem,
                                                      U32 MemSize)
{
    ARM_MMU_LONG_BLOCK_PARAM             longParam;
    ARM_MMU_LONG_BLOCK_PARAM            *ptrlongParam;
    U32                                  elem;
    ARM_MMU_LONG_BLOCK_DESCRIPTOR       *ptrLong;
    ARM_MMU_LONG_TABLE_DESCRIPTOR       *ptrTable;
    const ARM_MMU_TABLE_SIZE_STRUCT     *ptrTableParams;
    UL64                                 phyAddr;

    ptrTable     = NULL;
    if ((PTR_SIZED_INT)PtrMem & ARM_MMU_LONG_TABLE_DESC_PHYADDR_ALIGN)
    {
        /* Alignment error */
        return NULL;
    }

    /** Get the table base */
    longParam.ptrDescriptor = armMmuTableBase(VirtAddr);
    longParam.level         = 0;
    longParam.flags         = ARM_MMU_LONG_BLOCK_PARAM_FLAGS_TYPE_BLOCK;
    ptrlongParam = armMmuTableWalk(0,VirtAddr, &longParam);
    if (ptrlongParam != NULL)
    {
        /* Found a block of memory, first create the invalidated entries in the memory */
        ptrTableParams = armMmuTableSize(longParam.level+1);
        if (ptrTableParams == NULL)
        {
            return ptrTable;
        }
        if (ptrTableParams->MaxElements * sizeof(ARM_MMU_LONG_BLOCK_DESCRIPTOR) > MemSize)
        {
            return ptrTable;
        }

        ptrLong = PtrMem;
        /** If next level is 3 then we must change to type3 block */
        if (ptrlongParam->level >= 1)
        {
            /* Reset type for level 3 */
            longParam.ptrDescriptor->u.Dword[0] &= ~ARM_MMU_LONG_BLOCK_DESC_TYPE_MASK;
            longParam.ptrDescriptor->u.Dword[0] |= ARM_MMU_LONG_BLOCK_DESC_TYPE3_BLOCK;
        }
        /** phy addr used to initialize each new descriptor as it is already the base (leave flags alone mostly) */
        phyAddr = longParam.ptrDescriptor->u.Qword;

        for (elem = 0; elem < ptrTableParams->MaxElements; elem++)
        {
            ptrLong->u.Qword = phyAddr;
            /* Next physical address */
            phyAddr += ptrTableParams->ElementSize;
            /* Next element */
            ptrLong++;
        }

        /** Now point this to the new memory segment  */
        ptrTable = (ARM_MMU_LONG_TABLE_DESCRIPTOR *)longParam.ptrDescriptor;
        ptrTable->u.Dword[0] = (PTR_SIZED_INT)PtrMem | ARM_MMU_LONG_TABLE_DESC_TYPE_TABLE;
        ptrTable->u.Dword[1] = ARM_MMU_LONG_TABLE_DESC_AP_NO_EFFECT;
        /** TLB maintenance process see ARM ARM G.5.3 */
        armCacheVisibilityAll();
    }
    return ptrTable;
}


/**
 * @Name:   armMmuTableToBlock()
 *
 * @Description:Free the table pointed to by the long element in PtrLongParam
 *    and change the associated table entry to a block entry
 *    (if possible)
 *
 * @param  PtrLongParam Must be the information returned by
 *                armCacheTableWalk Index must be 0
 *
 * @return NULL on error pointer to converted block entry
 *         otherwise
 ****************************************************************************************/
static ARM_MMU_LONG_BLOCK_PARAM * armMmuTableToBlock(ATLAS2_MEM_REGION *PtrRegion, ARM_MMU_LONG_BLOCK_PARAM *PtrLongParam)
{
    ARM_MMU_LONG_BLOCK_PARAM   *ptrlongParam;
    ATLAS2_MEM_REGION              localRegion;

    /* Create a local copy in case we need to modify it */
    localRegion = *PtrRegion;

    /* Get the table base */
    PtrLongParam->ptrDescriptor = armMmuTableBase((PTR_SIZED_INT)localRegion.PtrEaBase);
    PtrLongParam->level         = 0;
    PtrLongParam->flags         = ARM_MMU_LONG_BLOCK_PARAM_FLAGS_TYPE_TABLE;
    ptrlongParam                = armMmuTableWalk(0, (PTR_SIZED_INT)localRegion.PtrEaBase, PtrLongParam);
    if (ptrlongParam != NULL)
    {
        /* Free the associated table memory (assume it is 1:1 mapped) */
        if ( armMmuTableQueueFree((ARM_MMU_LONG_BLOCK_DESCRIPTOR *)(PTR_SIZED_INT)(PtrLongParam->ptrDescriptor->u.Qword & ARM_MMU_LONG_TABLE_DESC_PHYADDR_MASK)) )
        {
            return NULL; /* couldn't free it */
        }
        /* This will change the descriptor to a block type */
        PtrLongParam->ptrDescriptor->u.Qword = localRegion.PhyAddressBase;
    }
    return PtrLongParam;
}

/**
 * @Name: armMmuMapRegion()
 *
 * @Description: Map (or unmap) the region described by the region info
 *
 * @param  PtrRegion  pointer to region information.
 *
 * @return NULL on error pointer to first block descriptor
 *         otherwise
 ********************************************************************************************/
ARM_MMU_LONG_BLOCK_DESCRIPTOR * armMmuMapRegion(const ATLAS2_MEM_REGION *PtrRegion )
{
    ARM_MMU_LONG_BLOCK_PARAM           longParam;
    ARM_MMU_LONG_BLOCK_PARAM          *ptrlongParam;
    const ARM_MMU_TABLE_SIZE_STRUCT   *ptrVirtBaseAlign;
    const ARM_MMU_TABLE_SIZE_STRUCT   *ptrPhyBaseAlign;
    const ARM_MMU_TABLE_SIZE_STRUCT   *ptrSizeAlign;
    UL64                               baseAlign;
    ARM_MMU_LONG_TABLE_DESCRIPTOR     *result;
    ARM_MMU_LONG_BLOCK_DESCRIPTOR     *ptrTableStart;
    S32                                bytesLeft;
    U32                                ix;
    ATLAS2_MEM_REGION                  localRegion;
    ARM_MMU_LONG_BLOCK_DESCRIPTOR     *ptrBlock;
    U32                                descType;


    /* Make a local copy we can modify */
    localRegion = *PtrRegion;

    if (localRegion.Size > 0x7FFFF000)
    {
        /* This does not currently support sizes > 0x7FFFF000 due to signed logic  */
        return NULL;
    }

    /* Round region size up to the smallest segment size available */
    localRegion.Size = ALIGN_BOUNDARY_P2(localRegion.Size, gArmMmuTableSizes[ARM_MMU_LONG_MAX_LEVELS-1].ElementSize);

    /* The alignment of the base must be the minimum of the maximum supported */
    ptrVirtBaseAlign = armMmuAlignment((PTR_SIZED_INT)localRegion.PtrEaBase);
    ptrPhyBaseAlign  = armMmuAlignment((PTR_SIZED_INT)(localRegion.PhyAddressBase & ARM_MMU_LONG_BLOCK_DESC_PHYADDR_MASK));
    if (ptrVirtBaseAlign == NULL ||
        ptrPhyBaseAlign == NULL)
    {
        return NULL;
    }

    baseAlign = MIN(ptrVirtBaseAlign->ElementSize,ptrPhyBaseAlign->ElementSize);
    if (baseAlign == 0)
    {
        return NULL;
    }

    /* Get the table base */
    ptrTableStart = armMmuTableBase((PTR_SIZED_INT)localRegion.PtrEaBase);
    longParam.ptrDescriptor = ptrTableStart;
    longParam.level         = 0;
    longParam.flags         = ARM_MMU_LONG_BLOCK_PARAM_FLAGS_TYPE_BLOCK;
    /* Look for the base of the region */
    ptrlongParam = armMmuTableWalk(0, (PTR_SIZED_INT)localRegion.PtrEaBase, &longParam);

    if (ptrlongParam != NULL)
    {
        /* if the size is contained in this block we must include the final alignement */
        if (localRegion.Size < (longParam.MaxElements-longParam.ElementIndex)*longParam.ElementSize)
        {
            /* Check to see if the ending within this table needs to be aligned */
            ptrSizeAlign = armMmuAlignment((U32)localRegion.Size);
            baseAlign    = MIN(ptrSizeAlign->ElementSize, baseAlign);
        }

        /* loop until we have covered all the bytes (must use rounded up value for loop completion)  */
        bytesLeft = localRegion.Size;
        while(bytesLeft > 0)
        {
            /* If the base alignment required is < the size we must create another level */
            while (baseAlign < longParam.ElementSize)
            {
                ptrBlock = armMmuTableQueueAlloc();
                if (ptrBlock == NULL)
                {
                    return NULL;
                }
                /* Change mapping to finer resolution with same params */
                result = armMmuCreateTable((PTR_SIZED_INT)localRegion.PtrEaBase, ptrBlock, sizeof(ARM_MMU_LONG_BLOCK_DESCRIPTOR)*ARM_MMU_LONG_MAX_ELEMENTS);
                if (result == NULL)
                {
                    /* Couldn't create table, exit */
                    return NULL;
                }

                /* Look for the base of the region */
                longParam.ptrDescriptor = ptrTableStart;
                longParam.level         = 0;
                longParam.flags         = ARM_MMU_LONG_BLOCK_PARAM_FLAGS_TYPE_BLOCK;
                ptrlongParam = armMmuTableWalk(0, (PTR_SIZED_INT)localRegion.PtrEaBase, &longParam);
                if (ptrlongParam == NULL)
                {
                    return NULL; /* logic error not found */
                }
            }

            /*
             * COMPRESSION  -
             * If the size of this new region encompasses this whole table, free this table
             * and use a block.
             */
            if (longParam.ElementIndex == 0 &&                                  /* virtual address starts at base of table */
                bytesLeft >= longParam.MaxElements * longParam.ElementSize &&   /* amount left to map is >= size of table   */
                longParam.ElementSize < ptrPhyBaseAlign->ElementSize )          /* the physical address is aligned to the next level size */
            {
                ptrlongParam = armMmuTableToBlock(&localRegion, &longParam);
                if (ptrlongParam == NULL)
                {
                    return NULL;
                }
            }

            localRegion.PhyAddressBase &= ~ARM_MMU_LONG_BLOCK_DESC_TYPE_MASK;
            if (longParam.level >= 2)
            {
                /* Reset type for level 3 */
                localRegion.PhyAddressBase |= ARM_MMU_LONG_BLOCK_DESC_TYPE3_BLOCK;
            }
            else
            {
                /* Reset type for level 3 */
                localRegion.PhyAddressBase |= ARM_MMU_LONG_BLOCK_DESC_TYPE_BLOCK;
            }


             /** Now things are set up for the start address, start unmapping */
            ix = longParam.ElementIndex;
            while (bytesLeft >= longParam.ElementSize && ix < longParam.MaxElements)
            {
                /* Flush any information in cache */
                /* TO DO: Figure out the range of this flush */
                // NOTE: May need to make this condition or we will have to check to see if it is AF'd
                //armCacheDataFlushInvalidateVA((void *)localRegion.ptrVirtAddress);
                /* Update the descriptor with new address/flags */
                longParam.ptrDescriptor->u.Qword = localRegion.PhyAddressBase;
                /* Next Descriptor */
                ix++;
                longParam.ptrDescriptor++;
                /* Next physical address */
                localRegion.PhyAddressBase += longParam.ElementSize;
                /* Subtract number of bytes unmapped so far */
                bytesLeft -= longParam.ElementSize;
                /* Update virtual base in case we need to go to next table (also for flush) */
                localRegion.PtrEaBase += longParam.ElementSize;

                /* Make sure the next entry is a block */
                descType = longParam.ptrDescriptor->u.Dword[0] & ARM_MMU_LONG_BLOCK_DESC_TYPE_MASK;
                if (gArmLongDescType[longParam.level].Block != descType )
                {
                    break;
                }
            }
            /* TLB maintenance process see ARM ARM G.5.3 */
            armCacheVisibilityAll();

            /*
             * If we have crossed a table border then we need to find the next base before looping back
             * (i.e. we need to set up longParam)
             */
            if (bytesLeft > 0)
            {
                /* Look for the base of the region */
                longParam.ptrDescriptor = ptrTableStart;
                longParam.level         = 0;
                longParam.flags         = ARM_MMU_LONG_BLOCK_PARAM_FLAGS_TYPE_BLOCK;
                ptrlongParam = armMmuTableWalk(0, (PTR_SIZED_INT)localRegion.PtrEaBase, &longParam);
                if (ptrlongParam == NULL)
                {
                    return NULL; /* logic error not found */
                }

                /* Recalculate base alignments as we are on a 2^x border */
                ptrVirtBaseAlign = armMmuAlignment((PTR_SIZED_INT)localRegion.PtrEaBase);
                ptrPhyBaseAlign  = armMmuAlignment((PTR_SIZED_INT)(localRegion.PhyAddressBase & ARM_MMU_LONG_BLOCK_DESC_PHYADDR_MASK));
                if (ptrVirtBaseAlign == NULL ||
                    ptrPhyBaseAlign == NULL)
                {
                    return NULL;
                }

                baseAlign     = MIN(ptrVirtBaseAlign->ElementSize,ptrPhyBaseAlign->ElementSize);

                /* If the base aligned size is now >= element size then we won't create a table, check size */
                if (bytesLeft < baseAlign)
                {
                    /* Check to see if the ending within this table needs to be aligned */
                    ptrSizeAlign = armMmuAlignment((U32)bytesLeft);
                    baseAlign    = MIN(ptrSizeAlign->ElementSize, baseAlign);
                }
                /* else just use the baseAlign for size because we will just go to next sector */
            }
        }
    }

    /* If we get this far look up the first block (for now) as a check */
    longParam.ptrDescriptor = ptrTableStart;
    longParam.level         = 0;
    longParam.flags         = ARM_MMU_LONG_BLOCK_PARAM_FLAGS_TYPE_BLOCK;
    ptrlongParam = armMmuTableWalk(0, (PTR_SIZED_INT)PtrRegion->PtrEaBase, &longParam);
    if (ptrlongParam == NULL)
    {
        return NULL; /* logic error not found */
    }

    return longParam.ptrDescriptor;

}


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
ARM_MMU_LONG_BLOCK_DESCRIPTOR * armMmuMapRegionNFault(ATLAS2_MEM_REGION *PtrRegion, U32 AttrIndex, U32 AccessEnable )
{
    ARM_MMU_LONG_BLOCK_DESCRIPTOR *ptrStatus;
    UL64                           address;

    static const UL64           attrTypes[ARM_MMU_LONG_BLOCK_DESC_MAX_INDEX+1] =
        {
             (ARM_MMU_LONG_BLOCK_DESC_CODE_BASE    & ~(UL64)ARM_MMU_LONG_BLOCK_DESC_AF),
             ((ARM_MMU_LONG_BLOCK_DESC_MEM_BASE    & ~(UL64)ARM_MMU_LONG_BLOCK_DESC_AF) | ARM_MMU_LONG_BLOCK_DESC_NO_EXEC_LL),
             ((ARM_MMU_LONG_BLOCK_DESC_DEV_BASE    & ~(UL64)ARM_MMU_LONG_BLOCK_DESC_AF) | ARM_MMU_LONG_BLOCK_DESC_NO_EXEC_LL),
             ((ARM_MMU_LONG_BLOCK_DESC_MEMUNCH_BASE  & ~(UL64)ARM_MMU_LONG_BLOCK_DESC_AF) )
        };

   /* Modification requested? */
    if (AttrIndex <= ARM_MMU_LONG_BLOCK_DESC_MAX_INDEX)
    {
        /** Get the physical address */
        address = PtrRegion->PhyAddressBase & ((UL64)ARM_MMU_LONG_BLOCK_DESC_PHYADDR_MASK);
        /*
         * Get attributes minus the access flag
         * Note: ARM_MMU_LONG_BLOCK_DESC_TYPE_MASK bits will be modified so problems with level
         *       must be resolved by the mapping function (i.e. differing block type per level)
         */
        PtrRegion->PhyAddressBase = address | attrTypes[AttrIndex] |
                                    ((AccessEnable)?((UL64)ARM_MMU_LONG_BLOCK_DESC_AF):(0));
    }

    ptrStatus = armMmuMapRegion(PtrRegion);
    if (ptrStatus == NULL)
    {
        mmuDebugPrintf("MMU entry table isn't built successfully and put chip into recovery mode\r\n");
        armMmuFault();
    }
    
    /* To give more flexility to the user to call this function at run time to dynamically add or modify
     * MMU entry, TLB maintence should be called everytime when table walk is needed to add new MMU entry 
     * when MMU mapping is changed, TLB has to be flushed, and Branch prediction may have to be flushed
     * as well, for instruction and data cache, it depends on the region, FW code who will call armMmuMapRegionNFault
     * to modify the MMU table entry needs to be careful to invalidate data or instruction cache after that
     */
    armCacheVisibilityAll();

    return ptrStatus;
}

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
void armMmuTableBaseInit( UL64 NewTTBR0)
{
    gLocalTTBR0 = NewTTBR0;
}

/**
 *
 * @Name:   armGetLocalTTBR0()
 *
 * @Description: returns the current value of the local TTBR0 virtual
 *               value
 *
 * @return UL64 representing TTBR0
 * *****************************************************************************/ 
UL64 armGetLocalTTBR0(void)
{
    return gLocalTTBR0;
}

