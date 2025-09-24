/***************************************************************************
 *                                                                         *
 *  (c) 2022 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliArmCache.h
 *          Title:  ARM Cache Specific APIs
 *     Programmer:  Alfred Premnath Durairaj
 *  Creation Date:  Feb 19,2022
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  09/07/22  SYI   DCSG01288578: Add prototype for haliMemGetCacheLineSizeAsm
 *  02/21/22  AD    DCSG01136176: Initial version. Ported from halMemory.h
 *
 * Description
 * ------------
 *  This file includes the prototype for the ARM cache specific functionalities
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_ARM_CACHE_H
#define _HALI_ARM_CACHE_H

/**
 * @Name:   haliSyncDmaMemory()
 *
 * @Description: Synchronizes the system memory, CPU write buffer, and CPU
 *               instruction stream with the current state of memory.
 *
 * @note This must be used to coordinate shared memory between the CPU and
 *       DMA peripherals such as ethernet and USB
 *****************************************************************************/
void haliSyncDmaMemory(void);


/**
 * @Name:   haliSyncDmaMemoryAsmMacro()
 *
 * @Description: This API is functionally simillar to haliSyncDmaMemory().
 *               Its purpose is to force use of inline assembly. This is
 *               particularly useful in a scenario where use of thread stack
 *               by haliSyncDmaMemory() is not acceptable.
 *****************************************************************************/
#if __ARMCC_VERSION
#define haliSyncDmaMemoryAsmMacro()     __dsb(0xf);
#endif
#if __ghs__
#define haliSyncDmaMemoryAsmMacro()     asm("DSB");
#endif


/**
 * @Name:   haliMemInvalidateDataCache()
 *
 * @Description: Invalidates the data cache.
 *
 * @note This must be used to coordinate memory accesses from multiple address spaces
 *       Flash memory is one such example.
 *
 *****************************************************************************/
void haliMemInvalidateDataCache(void);


/**
 * @Name:   haliMemGetCacheLineSizeAsm()
 *
 * @Description: Obtain the line size of the cache.
 *
 * @return Returns the size of the cache lines in bytes.
 *
 * @note This must be used to coordinate memory accesses from multiple address spaces
 *       Flash memory is one such example.
 *
 *****************************************************************************/
__asm U32 haliMemGetCacheLineSizeAsm(void);


/**
 * @Name:   haliMemInvalidateCacheAddressSize()
 *
 * @Description: Invalidates the given address location from cache for a
 *             specified number of bytes.
 *
 * @param Address Address to be invalidated.
 * @param Size Size of the address buffer to invalidate in bytes.
 *
 * @note This must be used to coordinate memory accesses from multiple address spaces
 *       Flash memory is one such example.
 *       If size is 0, for cache un-aligned address, one cache
 *       line will get invalidated
 *
 *****************************************************************************/
void haliMemInvalidateCacheAddressSize(U32 Address, U32 Size);

/**
 * @Name:   haliDataCacheWriteback()
 *
 * @Description: Flushing L1/L2 data cache to point of Coherency (DDR/SRAM) using a buffer.
 *
 *****************************************************************************/
 void haliDataCacheFlush(U32 Address, U32 Size);

/**
 * @Name:   haliDataCacheWritebackInvalidate()
 *
 * @Description: Flush and invalidate L1/L2 data cache to point of Coherency (DDR/SRAM) using a buffer.
 *
 *****************************************************************************/
void haliDataCacheFlushAndInvalidate(U32 Address, U32 Size);

#endif

