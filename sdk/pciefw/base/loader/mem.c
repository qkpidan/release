/***************************************************************************
 *                                                                         *
 *  (c) 2022 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  mem.c
 *          Title:  Memory Management Interface function implementation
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
 *  09/30/22  JA    DCSG01335161: Initial Version
 *
 * Description
 * ------------
 *  This file contains bare metal implementation of Memory Management functions
 *  which doesn't use any run time C library.
 *
 *  These functions are intended to be used in pre-boot environment.
 *-------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "armMmu.h"
#include "mem.h"
#include <ctype.h>
#include <stdarg.h>

/* Fault code for Memory corruption */
#define MEM_CORRUPTION     0x123456

extern void loaderFault( U32 FaultCode );

#define ASSERT( Test, fmt... )                      \
            do                                      \
            {                                       \
                if( !(Test) )                       \
                {                                   \
                    loaderFault( MEM_CORRUPTION );  \
                }                                   \
            } while (0)


/* Memory pool used for Dynamic allocation */
static MEM_POOL sMemPool = {0};


/* Internal Function prototypes */
static void memMerge( MEM_BLOCK *PtrMb1, MEM_BLOCK *PtrMb2 );
static void dumpMemUsage( void );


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
void memInit( U32 HeapStart, U32 HeapEnd )
{
    U32         heapSize = HeapEnd - HeapStart;
    MEM_BLOCK  *ptrMb;

    /* Initialize the entire Heap memory to 0 */
    memSetVal( (void *)HeapStart, 0, heapSize );

    /* Always align up to L1 cache line size */
    ptrMb = (void *)ALIGN_BOUNDARY_P2( HeapStart, L1_CACHE_LINE_SIZE );

    /* Adjust the size */
    heapSize -= ((U32)ptrMb - HeapStart);

    /* First block is always free...entire pool */
    ptrMb->Tag = TAG_FREE;

    /* Make sure size is a multiple of cache line */
    ptrMb->Size = heapSize & ~(sizeof(t_cpuCacheLine)-1);

    /* Init the in-use list and free list*/
    linkedListSetup( &sMemPool.InUseList );
    linkedListSetup( &sMemPool.FreeList );

    /* Put this block in the free list */
    linkedListAppend( &ptrMb->Node, &sMemPool.FreeList );

    /* Set up memory pool */
    sMemPool.PtrMemBase = ptrMb;
    sMemPool.PtrMemEnd = (void *)((U32)sMemPool.PtrMemBase + ptrMb->Size);
    sMemPool.InitialSize = heapSize;
    sMemPool.CurrentlyAllocated = 0;
    sMemPool.MaxAllocated = 0;
}


/**
 *
 * @Name:  memAlloc()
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
void *memAlloc( const char *PtrTagStr, size_t Size )
{
    MEM_BLOCK       *ptrMb;
    MEM_BLOCK       *ptrMbNew;
    MEM_BLOCK       *ptrBestFit;
    MEM_BLOCK       *ptrMbTmpNext;
    size_t           blockSize;
    size_t           metaSize = 0;
    U32              tag = ((PACKED_TAG *)PtrTagStr)->Tag;

    /* Allocate the block from the first free block that is large enough. While
     * checking the blocks, we'll try to merge consecutive free blocks.
     */
    ASSERT( tag != TAG_FREE,  "Tag of 'FREE' is invalid\n" );
    ASSERT( tag != TAG_ALIGN, "Tag of 'ALGN' is invalid\n" ) ;

    metaSize = sizeof(*ptrMb);
    blockSize = Size + metaSize;

    /* Round up to force header alignment */
    blockSize = ROUND_UP( blockSize, metaSize );

    ptrBestFit = NULL;

    linkedListTraverse( ptrMb, ptrMbTmpNext, &sMemPool.FreeList, MEM_BLOCK, Node )
    {
        MEM_BLOCK   *ptrMbTmp;

        /* Try to merge contiguous free blocks */
        while( ((void *)(ptrMbTmp=(void *)((U32)ptrMb + ptrMb->Size)) < sMemPool.PtrMemEnd)  &&
                (ptrMbTmp->Tag == TAG_FREE) )
        {
            /* Merge these blocks */
            memMerge( ptrMb, ptrMbTmp);

            /* Need to update 'traverse' variable because we merged */
            ptrMbTmpNext = linkedListNextObject( &ptrMb->Node, MEM_BLOCK, Node );

            /* Update bestFit if bestFit is merged */
            if( ptrBestFit == ptrMbTmp )
            {
                ptrBestFit = ptrMb;
            }
        }

        /* Search for best fit.
         * If this block is large enough, then use it.
         */
        if( ptrMb->Size >= blockSize )
        {
            if( ptrBestFit == NULL || ptrMb->Size < ptrBestFit->Size )
            {
                ptrBestFit = ptrMb;

                /* This is good enough, don't be greedy */
                if( (ptrMb->Size - blockSize) <= metaSize )
                {
                    break;
                }
            }
        }
    }

    ptrMb = ptrBestFit;
    if( ptrMb == NULL )
    {
        printf("Malloc failed: Pool %p Tag=\"%s\" size=0x%x (empty? %d)\n",
               &sMemPool, PtrTagStr, Size, linkedListIsEmpty(&sMemPool.FreeList));
        dumpMemUsage();

        return NULL;    /* Not enough memory */
    }

    /* If this block is an "exact fit", then unlink it from the free list and
     * return. We will also check to see if this request would "nearly fill" this
     * block; if so, we'll use the full block.
     */
    if( (ptrMb->Size - blockSize) <= metaSize )
    {
        /* Remove from free list */
        listRemove(&sMemPool.FreeList, ptrMb);

        /* Add to in-use list */
        listAdd(&sMemPool.InUseList, ptrMb);

        /* Update the Tag */
        ptrMb->Tag = tag;

        sMemPool.CurrentlyAllocated += ptrMb->Size;
        if( sMemPool.CurrentlyAllocated > sMemPool.MaxAllocated )
        {
            sMemPool.MaxAllocated = sMemPool.CurrentlyAllocated;
        }

        return (ptrMb + 1);
    }

    /*
     * Carve a piece from this block for the allocation
     */
    ptrMbNew = (PTR_MEM_BLOCK)((U32)ptrMb + ptrMb->Size - blockSize);

    ptrMb->Size -= blockSize;              /* Reduce the parent block size */
    ptrMbNew->Size = blockSize;            /* Fill-in the new block size */
    ptrMbNew->Tag = tag;                   /* Fill-in the Tag */

    sMemPool.CurrentlyAllocated += ptrMbNew->Size;

    if( sMemPool.CurrentlyAllocated > sMemPool.MaxAllocated )
    {
        sMemPool.MaxAllocated = sMemPool.CurrentlyAllocated;
    }

    /* Add to the in-use list */
    listAdd( &sMemPool.InUseList, ptrMbNew );

    return (ptrMbNew + 1);
}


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
void *memCalloc( const char *PtrTagStr, size_t Num, size_t Size )
{
    void   *ptrMem;
    U32     bytes;

    bytes = Size * Num;

    ptrMem = memAlloc( PtrTagStr, bytes );

    if( ptrMem != NULL )
    {
        memSetVal( ptrMem, 0, bytes );
    }

    return ptrMem;
}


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
void memFree( const char *PtrTagStr, void *PtrMem )
{
    MEM_BLOCK   *ptrMemBlock = (PTR_MEM_BLOCK)((U32)PtrMem - sizeof(*ptrMemBlock));        /* Get pointer to memory block header */
    MEM_BLOCK   *ptrTmpMemBlk;
    U32          tag = ((PACKED_TAG *)PtrTagStr)->Tag;

    /* See if this block can be combined with the next one. If so, we'll combine
     * then. We can't combine with the previous one, because we don't know where
     * it would start. We'll try to do that combining during allocation.
     */
    if( ptrMemBlock->Tag == TAG_ALIGN )
    {
        /* Get pointer to original base */
        ptrMemBlock = (PTR_MEM_BLOCK)ptrMemBlock->Node.PtrPrev;
    }

    /* Make sure this caller allocated the block */
    if( ptrMemBlock->Tag != tag )
    {
        dumpMemUsage();
        ASSERT( ptrMemBlock->Tag == tag,
                "TAG (%x) doesn't match (%x)! mb=%x mem=%x\n",
                ptrMemBlock->Tag, tag, ptrMemBlock, PtrMem );
    }

    /* Mark the block as free */
    ptrMemBlock->Tag = TAG_FREE;

    /* Point to next header */
    ptrTmpMemBlk = (PTR_MEM_BLOCK)((U32)ptrMemBlock + ptrMemBlock->Size);

    sMemPool.CurrentlyAllocated -= ptrMemBlock->Size;

    /* Remove from the in-use list */
    listRemove( &sMemPool.InUseList, ptrMemBlock );

    /* Merge these blocks */
    if( (void *)ptrTmpMemBlk < sMemPool.PtrMemEnd && ptrTmpMemBlk->Tag == TAG_FREE )
    {
        memMerge( ptrMemBlock, ptrTmpMemBlk );
    }

    /* Add to the free list */
    listAdd(&sMemPool.FreeList, ptrMemBlock);

    return;
}


/**
 *
 * @Name:  memMerge()
 *
 * @Description: This function will merge two consecutive free blocks into one.
 *               Both are assumed to exist in the free list.
 *
 * @param PtrMb1 - First memory block
 * @param PtrMb2 - Second memory block
 *
 *****************************************************************************/
static void memMerge( MEM_BLOCK *PtrMb1, MEM_BLOCK *PtrMb2 )
{
    /* Make sure First memory block is the lowest */
    ASSERT( PtrMb1 < PtrMb2, "Merge blocks not ordered properly\n" );

    /* Make sure they are contiguous */
    ASSERT( ((U32)PtrMb1 + PtrMb1->Size) == (U32)PtrMb2, "Merge blocks not contiguous\n" );

    /* Remove Second memory block from the free list and clear Tag */
    listRemove( &sMemPool.FreeList, PtrMb2 );
    PtrMb1->Size += PtrMb2->Size;
    PtrMb2->Tag = 0;
}


/**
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
void *memSetVal( void *PtrBuf, U32 Value, U32 Size )
{
    volatile U8 *ptrTemp = (U8 *)PtrBuf;

    while( ptrTemp && Size > 0 )
    {
        *ptrTemp++ = Value;
        Size--;
    }

    return PtrBuf;
}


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
void *memCopy( void *PtrDest, const void *PtrSrc, U32 Size )
{
    U32 count;

    if( ((U32)PtrDest & 0x3) || ((U32)PtrSrc & 0x3) || ((U32)Size & 0x3) )
    {
        U8       *ptrDest = PtrDest;
        const U8 *ptrSrc  = PtrSrc;

        /* Do byte copy */
        for( count = 0; count < Size; count++ )
        {
            *ptrDest++ = *ptrSrc++;
        }
    }
    else
    {
        U32       *ptrDest = PtrDest;
        const U32 *ptrSrc  = PtrSrc;

        /* Do DWord copy */
        for( count = 0; count < BYTES_TO_DWORDS(Size); count++ )
        {
            *ptrDest++ = *ptrSrc++;
        }
    }

    return PtrDest;
}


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
int memCompare( const void *PtrStr1, const void *PtrStr2, size_t NumBytes )
{
    U32     count;
    U32     retVal = 0;

    if( ((U32)PtrStr1 & 0x3) || ((U32)PtrStr2 & 0x3) || ((U32)NumBytes & 0x3) )
    {
        const U8 *ptrStr1 = PtrStr1;
        const U8 *ptrStr2 = PtrStr2;

        /* Compare one byte at a time */
        for( count = 0; count < NumBytes; count++ )
        {
            if( *ptrStr1++ != *ptrStr2++ )
            {
                retVal = 1;
                break;
            }
        }
    }
    else    // DWord aligned
    {
        const U32 *ptrStr1 = PtrStr1;
        const U32 *ptrStr2  = PtrStr2;

        /* Compare one DWord at a time */
        for( count = 0; count < BYTES_TO_DWORDS(NumBytes); count++ )
        {
            if( *ptrStr1++ != *ptrStr2++ )
            {
                retVal = 1;
                break;
            }
        }
    }

    return retVal;
}


/**
 *
 * @Name:  dumpMemUsage()
 *
 * @Description: This function dumps the usage of the memory.
 *
 *****************************************************************************/
void dumpMemUsage( void )
{
    printf("MemUsage: CurAllocated %x MaxAllocated %x \r\n",
           sMemPool.CurrentlyAllocated, sMemPool.MaxAllocated);
}


/**
 * @Name: _itob()
 *
 * @Description: Convert the given integer to a string.  Ported from
 *               JMI C-Executive RTOS.
 *
 * @param S    - String containing ascii
 * @param N    - Value to convert
 * @param Base - If negative is signed else unsigned
 *
 * @return remainder
 *
 *****************************************************************************/
static  unsigned  _itob( char *S, long int N, int Base )
{
    unsigned long int val;
    int       neg = FALSE;
    char      c;
    unsigned  cv;
    char     *si = S;

    if( Base == 0 )
    {
        Base = -10;
    }
    
    if( N < 0 && Base < 0 )
    {
        val = -N, neg = TRUE, Base = -Base;
    }
    else
    {
        val = N;
    }
    
    if( Base < 0 )
    {
        Base = -Base;
    }

    do
    {
        if( Base == 16 )    /* Give compiler hint that base 16 is likely */
        {
            cv = val & 0xf;
        }
        else
        {
            cv = val % Base;
        }
        
        *S++ = cv >= 10 ? 'a' - 10 + cv : '0' + cv;

        if( Base == 16 )    /* Give compiler hint that base 16 is likely */
        {
            val >>= 4;
        }
        else
        {
            val /= Base;
        }
    } while( val != 0 );

    if( neg )
    {
        *S++ = '-';
    }

    val = S - si;
    while( --S > si )
    {
        c     = *si;
        *si++ = *S;
        *S    = c;
    }
    return val;
}


/**
 * @Name:  vsnprintf()
 *
 * @Description: Supporting function for snPrintf() to build the output buffer
 *
 * @param PtrBuf  - Pointer to the destination buffer
 * @param BufSize - Buffer size in bytes
 * @param PtrFmt  - Pointer to the C format string
 * @param Ap      - List of arguments
 *
 * @return number of bytes written
 *****************************************************************************/
static int vsnprintf( char *PtrBuf, size_t BufSize, const char *PtrFmt, va_list Ap )
{
    const char *pfmt;
    int         right;
    int         n, n2, width;
    unsigned    prec;
    static char buf[128]; /* Might want to get this off the stack */
    const char *pbuf;
    char       *bp;
    char        fill;
    char        fc;
    int         isLong;
    int         isShort;
    int         len = 0; /* Output string length */
    char       *outbuf = PtrBuf;
    const char *fmt    = PtrFmt;
    int         maxlen = BufSize - 1;

    for( ;; fmt = pfmt + 1 )
    {
        fill    = ' ';
        isLong  = FALSE;
        isShort = FALSE;
        right   = TRUE;

        /* Find a % (or not) */
        for( pfmt = fmt; (*pfmt && (*pfmt != '%') && (len < maxlen)); ++pfmt, ++outbuf)
        {
            *outbuf = *pfmt;
            len++;
        }

        /* If there were no more %'s done */
        if(( !*pfmt++ ))
        {
            /*
             * THIS is the exit condition (zero terminator)
             */
            break;
        }

        if( *pfmt == '-' ) /* Check for '-' to left just. */
        {
            right = FALSE, ++pfmt;
        }

        if( *pfmt == '0' ) /* Check for '0' to zero fill */
        {
            fill = '0', ++pfmt;
        }
        else if( *pfmt == ' ' ) /* Increment pointer if space fill */
        {
            ++pfmt;
        }

        if( *pfmt == '*' )
        {
            width = va_arg(Ap, int), pfmt++; /* Get the width from the input stream */
        }
        else
        {
            for( width = 0; isdigit(*pfmt); ++pfmt ) /* Get the width specification */
            {
                width = width * 10 + *pfmt - '0';
            }
        }
        prec = 0;          /* Default precision to none */
        if( *pfmt == '.' ) /* Check for and get precision spec */
        {
            if( *pfmt == '*' )
            {
                prec = va_arg(Ap, int),
                pfmt++; /* Get the precision from the input stream */
            }
            else
            {
                for( ++pfmt; isdigit(*pfmt); ++pfmt )
                {
                    prec = prec * 10 + *pfmt - '0';
                }
            }
        }
    longlong_int:
        if( *pfmt == 'l' ) /* Check for long specifier */
        {
            isLong = TRUE, ++pfmt;
        }
        else if( *pfmt == 'h' ) /* Check for "short" modifier */
        {
            isShort = TRUE, ++pfmt;
        }
        pbuf = buf;
        fc   = *pfmt;
        if( isupper(fc) ) /* Uppercase --> long */
        {
            isLong=TRUE;
        }

        switch( fc )
        {
            case 'd': /* Decimal output */
            {
                n2 = -10;
                goto cvt_int;
            }
            case 'u': /* Unsigned decimal */
            {
                n2 = 10;
                goto cvt_int;
            }
            case 'o': /* Octal */
            {
                n2 = 8;
                goto cvt_int;
            }
            case 'l': /* Long long int */
                goto longlong_int;
            case 'x': /* Hex */
            case 'p': /* Pointer (hex) */
            {
                n2 = 16;
            cvt_int:
                if( isLong )
                {
                    /* Formatted as long long */
                    n = _itob(buf, va_arg(Ap, long int), n2);
                }
                else
                {
                    if( isShort )
                    {
                        /* Formatted as short */
                        if( n2 > 0 )
                        {
                            n = _itob(buf, (unsigned short)va_arg(Ap, int), n2);
                        }
                        else
                        {
                            n = _itob(buf, (short)va_arg(Ap, int), n2);
                        }
                    }
                    else
                    {
                        /* Formatted as int */
                        if( n2 > 0 )
                        {
                            n = _itob(buf, va_arg(Ap, unsigned int), n2);
                        }
                        else
                        {
                            n = _itob(buf, va_arg(Ap, int), n2);
                        }
                    }
                }

                /* Check for upper case hex */
                if( *pfmt == 'X' ) 
                {
                    /* itob will not convert to a null terminated string */
                    for( bp = buf; bp < buf + n; bp++ ) 
                    {
                        *bp = toupper(*bp);
                    }
                }

                break;
            }

            case 'c': /* Character */
            {
                buf[0] = va_arg(Ap, int);
                n      = 1;
                break;
            }

            case 's': /* String */
            {
                pbuf = va_arg(Ap, char *);
                
                /* Handle NULL string pointers */
                if( pbuf == NULL )
                {
                    pbuf = "(null)";
                }
                
                /* Get string length */
                for( bp = (char *)pbuf; *bp; bp++ );
                n = bp - pbuf;

                if( prec && (unsigned)n > prec )
                {
                    n = prec;
                }
                break;
            }

            default:
            {
                pbuf = pfmt, n = 1;
            }
        }

        if( right )
        {
            /* Right justified */
            for( ; (width > n) && (len < maxlen); --width, ++outbuf, len++ )
            {
                *outbuf = fill;
            }
        }

        while( (n > 0) && (len < maxlen) )
        {
            *outbuf = *pbuf;
            outbuf++;
            pbuf++;
            len++;
            n--;
        }

        if( !right )
        {
            /* Left justified */
            for( ; (width > n) && (len < maxlen); --width, ++outbuf, len++ )
            {
                *outbuf = fill;
            }
        }
    }
    *outbuf = '\0';
    len++;
    return (len);
}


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
int snPrintf( char *PtrBuf, size_t BufSize, const char* PtrFmtstr, ... )
{
    va_list args;
    int     count;

    va_start(args, PtrFmtstr);
    count = vsnprintf(PtrBuf, BufSize, PtrFmtstr, args);
    va_end(args);
    return count;
}
