/***************************************************************************
 *                                                                         *
 *  (c) 2008-2021 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliMemory.h
 *          Title:  Memory Allocation and Freeing API
 *     Programmer:  Rajesh Bhakta
 *  Creation Date:  February 11, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  03/28/23  SR    DCSG01443969: Removed haliMallocDmaMemoryEx()
 *  02/21/22  AD    DCSG01136176: Moved cache specific functions to haliArmCache
 *  07/20/21  VP    Added haliMallocDmaMemoryEx()
 *  05/24/19  PU    PEXSW-1203: Add doxygen module description.
 *  03/06/19  PRV   PEXSW-933: Removed haliMemInvalidateCacheAddress() and added
 *                  haliMemInvalidateCacheAddressSize()
 *  12/16/16  BH    SCGCQ01218680: modified haliMalloc, haliCalloc and haliFree
 *                  and moved malloc, calloc, and free to retarget.c as part
 *                  of secure boot support.
 *  08/29/16  BP    SCGCQ01170352: Updated Doxygen for Atlas.
 *  08/13/14  SVN   SCGCQ00738755: Copyright header updated.
 *  04/22/14  MPB   SCGCQ00665100: Added haliSyncDmaMemoryAsmMacro().
 *  07/19/13  AKS   ER SCGCQ00418657: Updated doxygen documentation.
 *  08/31/12  KP    Added haliMemInvalidateCacheAddress and haliMemInvalidateDataCache
 *  09/09/10  DJG   Added haliSyncDmaMemory()
 *  04/28/10  DJG   Added haliMallocDmaMemory() and haliFreeDmaMemory()
 *  09/25/08  MDJ   Removed haliOsBytePoolCreate() from haliMemInit()
 *                  Changed HALI_BYTE_POOL_INFO structure
 *  09/23/08  MDJ   Incorparated review comments.
 *                  Added halifree(), removed MemId macros,
 *                  Removed HALI_MAX_BYTE_POOLS upper limit.
 *  09/11/08  MDJ   Added halimalloc(),halicalloc() and haliMemChangePriority().
 *                  modified haliMemInit()
 *  06/03/08  KA    malloc, calloc and free function added.
 *  02/11/08  RB    Initial version.
 *
 *
 * Description
 * ------------
 *  This file contains the memory allocation and freeing structures.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_MEMORY_H
#define _HALI_MEMORY_H

/** @addtogroup haliMemory   Memory Access Interface
 *
 *  Memory access interface API provides structures and functions for memory
 *  allocation and freeing.
 *
 *  @{ */

/* Unused/Reset value of MALLOC/CALLOC Index */
#define HALI_MEMORY_ID_UNUSED (0xFFFFFFFF)

#define HAL_DMA_MALLOC_FLAG_NONE      (0)     /* Alias uncached memory(bypass L1&L2 cache) */
#define HAL_DMA_MALLOC_FLAG_CACHED    (1)     /* Cached memory */

/** Return types for hali Mem APIs */
typedef enum _HALI_MEM_RET_TYPES
{
    HALI_MEM_RET_TYPES_SUCCESS = 0x0,               /**< Operation successful. */
    HALI_MEM_RET_TYPES_INVALID_INPUT_PARAM = 0x01   /**< Invalid input parameter. */
}HALI_MEM_RET_TYPES;


/** Byte pool specific parameters */
typedef struct _HALI_BYTE_POOL_INFO
{
    /** NOTE: This is a place holder in user structure, for Byte Pool handle.
     *  User should create valid TX_BYTE_POOL control block,
     *  and pass the address here.
     *  HAL layer will use and maintain it.
     *  User code should NOT OVERWRITE, this variable.
     */
    HALI_OS_HANDLE   MemBytePoolHdl;

    /** This value suggests the capability/priority of this byte pool
     *  for dynamic memory allocation. This value is independant of MemId
     *  supplied by user.
     *  0x0  = malloc/calloc not permitted
     *  0x1  = malloc/calloc permitted (highest priority)
     *  0xFF = malloc/calloc permitted (lowest  priority)
     *
     *  NOTE: this value is set by user, by used by HAL internally.
     */
    U8     MallocCallocPriority;

    /** User ID of byte pool memory
     *  NOTE: Max Id = 0xFF
     *        This value is set by user and used by HAL internally.
     */
    U8      MemId;

    /** For Dword alignement */
    U16     Reserved;
}HALI_BYTE_POOL_INFO,*PTR_HALI_BYTE_POOL_INFO;

/** Actual Byte pool table definition.
 *  User needs to fill this table before calling haliMemInit().
 */
typedef struct _HALI_BYTE_POOL_TABLE
{
    /** user requested byte pools */
    U32 NumBytePools;

    /** Ptr holding byte pool information for
    Pools */
    PTR_HALI_BYTE_POOL_INFO PtrMemPoolInfo;

}HALI_BYTE_POOL_TABLE,*PTR_HALI_BYTE_POOL_TABLE;


/* haliMemory.c function prototypes */

/**
 * @Name: haliMalloc
 *
 * @Description: Allocates bytes of memory from desired memory identifier.
 *
 * @param MemId - User provided identifier for available memory banks.
 *
 * @param Size - Number of bytes to be allocated.
 *
 * @return Address of allocated area OR
 *         NULL if sufficient space is not available in specified memory type.
 *
 * @note Can be called from initialization and threads.
 *****************************************************************************/
void* haliMalloc(U8 MemId, U32 Size);

/**
 * @Name: haliCalloc
 *
 * @Description: Allocates bytes of memory from desired memory type.
 *
 * @param MemId - User provided identifier for available memory banks.
 *
 * @param NbrMemBlock - Number of Memory Blocks to be allocated.
 *
 * @param Size - Size of each memory block.
 *
 * @return Pointer of type void to the start of allocated area OR
 *         NULL if sufficient space is not available in specified memory type.
 *
 * @note Can be called from initialization and threads.
 *****************************************************************************/
void* haliCalloc(U8 MemId, U32 NbrMemBlock, U32 Size);

/**
 * @Name:   malloc()
 *
 * @Description:    Allocates space for an object whose size is specified by
 *                  'Size' and whose value is indeterminate.
 *
 * @param Size - Size of Memory Block to be allocated
 *
 * @return void* - Either a null pointer OR a pointer to the allocated space.
 *
 * @note   This will allocate memory from the user allocated memory pools.
 *         and priority/preference will be taken into consideration as set
 *         by user.
 *****************************************************************************/
void* malloc(size_t Size);

/**
 * @Name:   calloc()
 *
 * @Description: Allocates space for an array of NbrMemBlock objects,
 *               each of whose size is 'Size'. The space is initialised
 *               to all bits zero.
 *
 * @param NbrMemBlock - Number of Memory Blocks to be allocated
 *
 * @param Size - Size of Each Memory Block
 *
 * @return void* - Either a null pointer or a pointer to the allocated space.
 *
 * @note   This will allocate memory from the user allocated memory pools.
 *         and priority/preference will be taken into consideration as set
 *         by user.
 *****************************************************************************/
void* calloc(size_t NbrMemBlock, size_t Size);

/**
 * @Name:   free()
 *
 * @Description: Causes the space pointed to by Ptr to be deallocated (i.e.,
 *               made available for further allocation). If Ptr is a null
 *               pointer, no action occurs. Otherwise, if Ptr does not match
 *               a pointer earlier returned by calloc, malloc or realloc or
 *               if the space has been deallocated by a call to free or
 *               realloc, the behaviour is undefined.
 *
 * @param Ptr - Ptr to the memory space to be deallocated
 *
 *****************************************************************************/
void free(void * Ptr);

/**
 * @Name:   haliFree()
 *
 * @Description: Causes the space pointed to by Ptr to be deallocated (i.e.,
 *               made available for further allocation). If Ptr is a null
 *               pointer, no action occurs. Otherwise, if Ptr does not match
 *               a pointer earlier returned by calloc, malloc or realloc or
 *               if the space has been deallocated by a call to free or
 *               realloc, the behaviour is undefined.
 *
 * @param Ptr - Ptr to the memory space to be deallocated
 *
 *****************************************************************************/
void haliFree(void * Ptr);

/**
 * @Name:   haliMallocRetarget()
 *
 * @Description: Allocates space for an object whose size is specified by
 *               'Size' and whose value is indeterminate.
 *
 * @param  Size - Size of Memory Block to be allocated
 *
 * @return  Returns void pointer if memory allocation is
 *           succesful, else returns Null if insufficient
 *           memory.
 *
 * @note This implements the standard library malloc() function but the actual
 *       mapping of malloc occurs in retarget.c so that it can be remapped for
 *       other purposes.
 *****************************************************************************/
void* haliMallocRetarget(size_t Size);

/**
 * @Name:   haliCallocRetarget()
 *
 * @Description:    Allocates space for an array of NbrMemBlock objects,
 *                  each of whose size is 'Size'. The space is initialised
 *                  to all bits zero.
 *
 * @param NbrMemBlock   Number of Memory Blocks to be allocated
 *
 * @param Size          Size of Each Memory Block
 *
 * @return void*        Either a null pointer or a pointer to the allocated space.
 *
 * @note    - this will allocate memory from the user allocated memory pools.
 *            and priority/preference will be taken into consideration as set
 *            by user.
 *
 * @note This implements the standard library calloc() function but the actual
 *       mapping of calloc occurs in retarget.c so that it can be remapped for
 *       other purposes.
 *****************************************************************************/
void *haliCallocRetarget(size_t NbrMemBlock, size_t Size);

/**
 * @Name:   haliMemChangePriority()
 *
 * @Description: This function is used to change the priorities of
 *               existing byte pools.
 *
 * @param MemId - This is the Id for the memory, whose priority has to be changed.
 *
 * @param MemPriority - New priority value for the byte pool
 *
 * @return #HALI_MEM_RET_TYPES_INVALID_INPUT_PARAM if wrong MemId, else
 *         #HALI_MEM_RET_TYPES_SUCCESS
 *
 * @note   Once the new priority is loaded, this function will again sort the
 *         existing mem pool array in ascending order.
 *****************************************************************************/
HALI_MEM_RET_TYPES haliMemChangePriority(U8 MemId, U8 MemPriority);

/**
 * @Name:   haliMemInit()
 *
 * @Description:    This function sorts pre created dynamic memory pools in
 *                  ThreadX. All the variables inside the parameter, byte pool
 *                  table structure should be statically allocated.
 *
 *
 * @param PtrBytePoolTbl - Structure pointer holding Byte pool config data
 *
 * @return #HALI_MEM_RET_TYPES_INVALID_INPUT_PARAM if Null pointers or
 *         NumBytePools equal zero, else returns #HALI_MEM_RET_TYPES_SUCCESS
 *
 * @note   This API sorts the PtrBytePoolTbl as per MallocCallocPriority value,
 *         to achieve reduced searching during malloc()/calloc() calls.
 *         User should provide unique MemIds for Mem Pools,
 *         No checking done internally.
 *         Memory addressed by PtrBytePoolTbl should be on global space and
 *         not on stack.
 *****************************************************************************/
HALI_MEM_RET_TYPES haliMemInit(PTR_HALI_BYTE_POOL_TABLE PtrBytePoolTbl);

/**
 * @Name: haliMallocDmaMemory
 *
 * @Description: Allocates bytes of memory from desired memory identifier
 *               suitable for use with DMA peripherals.
 *
 * @param MemId - User provided identifier for available memory banks.
 *
 * @param Size - Number of bytes to be allocated.
 *
 * @return Address of allocated area OR
 *         NULL if sufficient space is not available in specified memory type.
 *
 * @note Can be called from initialization and threads.
 * @note This memory must be freed with haliFreeDmaMemory(), not haliFree().
 *****************************************************************************/
void* haliMallocDmaMemory(U8 MemId, U32 Size);

/**
 * @Name: haliCallocDmaMemory
 *
 * @Description: Allocates bytes of memory from desired memory type
 *               suitable for use with DMA peripherals.
 *
 * @param MemId - User provided identifier for available memory banks.
 *
 * @param NbrMemBlock - Number of Memory Blocks to be allocated.
 *
 * @param Size - Size of each memory block in bytes.
 *
 * @return Pointer of type void to the start of allocated area OR
 *         NULL if sufficient space is not available in specified memory type.
 *
 * @note Can be called from initialization and threads.
 * @note This memory must be freed with haliFreeDmaMemory(), not haliFree().
 *****************************************************************************/
void* haliCallocDmaMemory(U8 MemId, U32 NbrMemBlock, U32 Size);

/**
 * @Name:   haliFreeDmaMemory()
 *
 * @Description: Causes the space pointed to by Ptr to be deallocated (i.e.,
 *               made available for further allocation). If Ptr is a null
 *               pointer, no action occurs. Otherwise, if Ptr does not match
 *               a pointer earlier returned by calloc, malloc or
 *               if the space has been deallocated by a call to free
 *               the behaviour is undefined.
 *
 * @param Ptr - Ptr to the memory space to be deallocated
 *
 * @note This memory must have been allocated with one of the HAL DMA allocation
 *       APIs (haliMallocDmaMemory[Ex], or haliCallocDmaMemory).
 *****************************************************************************/
void haliFreeDmaMemory(void * Ptr);


/** @} */

#endif

