/***************************************************************************
 *                                                                         *
 *  (c) 2022 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  mem.h
 *          Title:  Memory management Interface module
 *     Programmer:  Jaideep Aswal
 *  Creation Date:  September 30, 2022
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  12/10/22  JA    DCSG01379806: Add snPrintf implementation
 *  11/14/22  JA    DCSG01335158: Updated memcompare to match memcmp definition
 *  09/30/22  JA    Initial version
 *
 * Description
 * ------------
 *  Macro and prototype declarations for Memory Management.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _MEM_H
#define _MEM_H

#include "linkedList.h"

/* Define Internal macros */

/* Tag for unallocated block 'FREE' */
#define TAG_FREE                0x45455246

/* Tag for align MB (preceeding alignment block) 'ALGN' */
#define TAG_ALIGN               0x4E474C41

/* Round "n" up to next multiple or "r" */
#define ROUND_UP(n,r)           (((n)+(r)-1) / (r) * (r))


/**
 * Structure describing the Memory Pool
 */
typedef struct _MEM_POOL
{
    LINKED_LIST_NODE   FreeList;           /* 0x00 - Root node of free list for this pool */
    LINKED_LIST_NODE   InUseList;          /* 0x08 - Root node of allocated list for this pool */
    void              *PtrMemBase;         /* 0x10 - Base of memory for this pool */
    void              *PtrMemEnd;          /* 0x14 - End of memory for this pool */

    /* Below fields are used for statictics */
    U32                InitialSize;        /* 0x18 - Size of memory region when originally declared */
    U32                CurrentlyAllocated; /* 0x1C - Total bytes (including headers) currently allocated */
    U32                MaxAllocated;       /* 0x20 - Maximum bytes (including headers) allocated at any one time */
} MEM_POOL, *PTR_MEM_POOL;


/**
 * MEM_BLOCK is a structure located at the start of each
 * allocated (or free) section of memory.
 */
typedef struct _MEM_BLOCK
{
    U32                Tag;                /* 0x00 - Four-character allocator identification Tag */
    U32                Size;               /* 0x04 - Size of this block including memory and sizeof(MEM_BLOCK) */
    LINKED_LIST_NODE   Node;               /* 0x0C - Next/prev pointers for linked list */
} MEM_BLOCK, *PTR_MEM_BLOCK;


/* Structure to allow unaligned reference to Tag string */
typedef struct __attribute__((__packed__)) _PACKED_TAG
{
    U32                Tag;
} PACKED_TAG;



/* Function prototypes */


/**
 *
 * @Name:  listAdd()
 *
 * @Description: Wrapper to add a MEM_BLOCK to one of the lists
 *
 * @param PtrHeader - Pointer to linked list header
 * @param PtrBlock  - Pointer to a memory block descriptor
 *
 * @return INLINE MEM_BLOCK*
 *
 *****************************************************************************/
INLINE MEM_BLOCK *listAdd( LINKED_LIST_NODE *PtrHeader, MEM_BLOCK *PtrBlock )
{
    linkedListAppend( &PtrBlock->Node, PtrHeader );
    return PtrBlock;
}

/**
 *
 * @Name:  listRemove()
 *
 * @Description: Wrapper to remove a MEM_BLOCK to one of the lists
 *
 * @param PtrHeader - Pointer to linked list header (unused)
 * @param PtrBlock  - Pointer to a memory block descriptor
 *
 * @return INLINE MEM_BLOCK*
 *
 *****************************************************************************/
INLINE MEM_BLOCK *listRemove( LINKED_LIST_NODE *PtrHeader, MEM_BLOCK *PtrBlock )
{
    linkedListDetach( &PtrBlock->Node );
    return PtrBlock;
}

/**
 *
 * @Name:  memInit()
 *
 * @Description: This function initializes memory with '0' and initialize
 *               OCM memory allocation functions.
 *
 * @param HeapStart - Start address of Heap
 * @param HeapEnd   - End address of Heap
 *
 *****************************************************************************/
void memInit( U32 HeapStart, U32 HeapEnd );

/**
 *
 * @Name:  memAlloc
 *
 * @Description: This function will allocate a block of memory of the
 *               specified size (plus tracking structures)
 *
 * @param PtrTagStr - Pointer to a 4 character ASCII constant
 *                    describing the allocation
 * @param Size      - Size of Memory Block to be allocated
 *
 * @return void* - Returns void pointer if memory allocation is successful,
 *                 else returns Null if insufficient memory.
 *
 *****************************************************************************/
void *memAlloc( const char *PtrTagStr, size_t Size );

/**
 *
 * @Name:  memCalloc()
 *
 * @Description: Allocates space for an array of Num objects, each of whose
 *               size is 'Size'. The space is initialized to all bits zero.
 *
 * @param PtrTagStr - Pointer to a 4 character ASCII constant
 *                    describing the allocation.
 * @param Num       - Number of blocks to be allocated
 * @param Size      - Size of each Memory Block
 *
 * @return void* - Returns void pointer if memory allocation is successful,
 *                 else returns Null if insufficient memory.
 *
 *****************************************************************************/
void *memCalloc( const char *PtrTagStr, size_t Num, size_t Size );

/**
 *
 * @Name:  memFree()
 *
 * @Description: This function will free a previously allocated block.
 *
 * @param PtrTagStr - Pointer to a 4 character ASCII constant describing
 *                    the allocation.
 * @param PtrMem    - Pointer to the memory to be freed
 *
 *****************************************************************************/
void memFree( const char *PtrTagStr, void *PtrMem );

/**
 *
 * @Name:  memSetVal()
 *
 * @Description: This function writes a pattern of value into the memory
 *               location pointed by PtrBuf without optimizing the code
 *               so that it can no longer be recovered even if the program
 *               memory is later compromised. When Firmware uses memset(),
 *               there is possibility that the compiler will optimize the
 *               code and it may remove memset() operation itself. Using
 *               volatile pointer in memSetVal(), the compiler will not
 *               optimize the code.
 *
 * @param PtrBuf - Pointer to the block of memory to fill
 * @param Value  - Value to be set
 * @param Size   - Number of bytes to be set to the value
 *
 * @return Pointer to the memory area PtrBuf
 *
 ******************************************************************************/
void *memSetVal( void *PtrBuf, U32 Value, U32 Size );

/**
 *
 * @Name: memCopy()
 *
 * @Description: Memory copy from source address to destination address. If the
 *               destination and source address are 4 byte aligned, and the size
 *               of  the  buffer is a multiple of 4, then a faster DWord copy is
 *               used otherwise a byte copy is done.
 *
 * @param PtrDest - Destination address of memory copy
 * @param PtrSrc  - Source address of memory to copy
 * @param Size    - Size in bytes to copy
 *
 * @return Pointer to the memory area PtrDest
 *
 ******************************************************************************/
void *memCopy( void *PtrDest, const void *PtrSrc, U32 Size );

/**
 *
 * @Name: memCompare()
 *
 * @Description: Compares first 'NumBytes' bytes of memory area 'PtrStr1'
 *               and 'PtrStr2'.  If the PtrStr1 and PtrStr2 are 4 byte
 *               aligned and the NumBytes is a multiple of 4, then
 *               comparison happens DWord by Dword else byte by byte.
 *
 * @param PtrStr1  - Pointer to a block of memory
 * @param PtrStr2  - Pointer to a block of memory
 * @param NumBytes - Number of bytes to be compared
 *
 * @return int- 0 if PtrStr1 is equal to PtrStr2 else 1.
 *
 ******************************************************************************/
int memCompare( const void *PtrStr1, const void *PtrStr2, size_t NumBytes );

/**
 * @Name:  snPrintf()
 *
 * @Description: Build a formatted string to a buffer of limited size to
 *               replace the C library implementation
 *
 * @param PtrBuf    - Pointer to the destination buffer
 * @param BufSize   - Buffer size in bytes
 * @param PtrFmtstr - Pointer to the C format string
 * @param ...       - Optional parameters for formatting
 *
 * @return number of bytes written
 *
 *****************************************************************************/
int snPrintf( char *PtrBuf, size_t BufSize, const char* PtrFmtstr, ... );

#endif  /* _MEM_H */
