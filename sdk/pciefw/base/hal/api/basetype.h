/***************************************************************************
 *                                                                         *
 *  (c) 2002-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  basetypes.h
 *          Title:  Header File for ARM base types
 *     Programmer:
 *  Creation Date:  October 23, 2002
 *
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  07/13/23  SYI  DCSG01522739: Add constants for 4GB
 *  05/16/22  SAN  DCSG01214690: CSET DCSG01119870: Add constants for 1KB/1MB/1GB
 *  03/08/22  RS   DCSG01156506: Coverity fixes
 *  01/04/22  JA   DCSG01101852: Added macros for 16 bit manipulation
 *  12/16/21  KB   DCSG01096604: Add macro for nanoseconds per seconds
 *  09/27/21  KB   DCSG01046738: Update doxygen documentation
 *  09/22/21  KB   DCSG00948052: Add macro for nanoseconds per microseconds
 *  06/10/21  SAN  DCSG00933020: Add new macro for finding first set MSB bit
 *  11/12/20  VP   DCSG00324014: Add macro to find # of elements in an array
 *  05/10/20  SAN  DCSG00171087: Consolidate VT100 terminal ASCII codes here
 *  01/23/20  SAN  PEXSW-537: Fix ROUND_UP_P2() macro & add ALIGN_BOUNDARY_P2()
 *  10/08/19  PS   PEXSW-1416: Added header files
 *  08/05/19  PU   PEXSW-1325: Rename macro SIZEOF to SIZEOF_STRUCT_MEMBER
 *  06/25/19  SAN  PEXSW-1279: Additional ticks to time conversion macros
 *  06/17/19  SAN  PEXSW-1259: Use compiler-defined types for portability
 *  06/05/19  VP   PEXSW-1235: New macros to extract nibbles from a byte
 *  05/23/19  KF   PEXSW-1202: Add Doxygen descriptions
 *  04/23/19  SAN  PEXSW-1111: Add native 64b types & time conversions macros
 *  03/05/19  MS   PEXSW-725: Added timer in milliseconds to microseconds
 *  12/06/16  BP   SCGCQ01231285: Added ROUND_UP_P2
 *  08/29/16  BP   SCGCQ01170352: Updated doxygen comments
 *  01/08/16  BP   SCGCQ01004870: Added COMPILER_ASSERT
 *  04/14/15  MJK  SCGCQ00845787: Add #define MPI_TYPE_H to allow including MPI
 *                                header files
 *  01/15/15  KAM  Tiger initial version seeded from Cub
 *  10/23/02  BDB  Initial version
 *
 * Description
 * ------------
 *  This include file contains the ARM type definitions.
 *
 *-------------------------------------------------------------------------
 */

#ifndef BASETYPE_H_INCLUDED
#define BASETYPE_H_INCLUDED


/** Include compiler-specified types for portability */
#ifdef __ARMCC_VERSION   /** Set to PMMbbbb (P=Major MM=Minor bbbb=Build) */
    #include <stdint.h>  /** Contains ARM compiler type defs (int8_t, uint32_t, etc) */
#endif
#include <stdio.h>
#include <string.h>


/** Define MPI_TYPE_H to indicate to the MPI header files not to double-define
 * basic types. */
#define MPI_TYPE_H

/** @addtogroup halBaseType Basic Types
 *
 * Basic ARM Type Definitions
 *
 *  @{ */

#if __ghs__
    #define __MODULE__   (__BASE__)
#endif


/** Define Basic Types */

/** Type for 8 bit signed data */
typedef int8_t              S8;

/** Type for 8 bit unsigned data */
typedef uint8_t             U8;

/** Type for 16 bit signed data */
typedef int16_t             S16;

/** Type for 16 bit unsigned data */
typedef uint16_t            U16;

/** Type for 32 bit signed data */
typedef int32_t             S32;

/** Type for 32 bit unsigned data */
typedef uint32_t            U32;

/** Native 64-bit types */
typedef int64_t             SL64;    /**< Signed 64-bit */
typedef uint64_t            UL64;    /**< Unsigned 64-bit */
typedef uint64_t            U64Math; /**< Unsigned 64-bit */

/** Type for 64 bit signed data. */
typedef struct _S64
{
    /** Lower 32 bits */
    U32  Low;
    /** Higher 32 bits */
    S32  High;
} S64;

/** Type for 64 bit unsigned data. */
typedef union _U64
{
    /** Dword wise access */
    struct _U64_FIELD
    {
        /** Lower 32 bits */
        U32  Low;
        /** Higher 32 bits */
        U32  High;
    } Field;

    /** 64 bit wise access */
    unsigned long long Value;

    /** 32 bit wise access */
    U32 Word[2];
} U64;

/** Type for 96 bit unsigned data */
typedef struct _U96
{
    U32  Word0;             /**< Word0 */
    U32  Word1;             /**< Word1 */
    U32  Word2;             /**< Word2 */
} U96;

/** Type for 128 bit unsigned data */
typedef struct _U128
{
    U32  Word0;             /**< Word0 */
    U32  Word1;             /**< Word1 */
    U32  Word2;             /**< Word2 */
    U32  Word3;             /**< Word3 */
} U128;

/** Define Pointers to Basics Types */
typedef S8      *PS8;       /**< Pointer to signed 8 bit of data */
typedef U8      *PU8;       /**< Pointer to unsigned 8 bit of data */
typedef S16     *PS16;      /**< Pointer to signed 16 bit of data */
typedef U16     *PU16;      /**< Pointer to unsigned 16 bit of data */
typedef S32     *PS32;      /**< Pointer to signed 32 bit of data */
typedef U32     *PU32;      /**< Pointer to unsigned 32 bit of data */
typedef SL64    *PSL64;     /**< Pointer to signed 64 bit of data */
typedef UL64    *PUL64;     /**< Pointer to unsigned 64 bit of data */
typedef S64     *PS64;      /**< Pointer to signed 64 bit data structure */
typedef U64     *PU64;      /**< Pointer to unsigned 64 bit data structure */
typedef U96     *PU96;      /**< Pointer to unsigned 96 bit data structure */
typedef U128    *PU128;     /**< Pointer to unsigned 128 bit data structure */

/** Type for boolean data */
typedef U32     BOOL;


/** Define size_t only if it is not already defined by the compiler include */
#if !defined(_SIZE_T) && !defined(_SIZE_T_DEFINED)
    #define _SIZE_T
    #define _SIZE_T_DEFINED
    /** Type to store size in bytes */
    typedef U32     size_t;
#endif

/** Define some constant types */
#ifndef NULL
    /** Definition for NULL */
    #define NULL    (0U)
#endif

/** Definition for TRUE result */
#define TRUE    (1U)
/** Definition for FALSE result */
#define FALSE   (0U)

/** Definition for successful operation */
#define SUCCESS (1U)
/** Definition for failed operation */
#define FAILURE (0U)


/** Minimum of two values */
#define MIN(a, b)   (((a) < (b)) ? (a) : (b))

/** Maximum of two values */
#define MAX(a, b)   (((a) > (b)) ? (a) : (b))

/** Difference between two values */
#define DIFFERENCE(a, b) (((a) > (b)) ? ((a) - (b)) : ((b) - (a)))

/**  In order to determine the offset of an element of a structure, use the
 *  following macro as shown:
 *
 *  typedef struct _ABC
 *  {
 *      UINT    A;
 *      UINT    B;
 *      UINT    C;
 *  } ABC, * PTR_ABC
 *
*  OFFSETOF( struct _ABC, C )
 */
#define OFFSETOF( typ, id )               ((unsigned int)&(((typ*)0)->id))

/** Determines the size of a structure member */
#define SIZEOF_STRUCT_MEMBER( typ, id )   (sizeof(((typ*)0)->id))

/** Number of elements in an array */
#define COUNT_OF(Array)                   (sizeof(Array) / sizeof((Array)[0]))

/**
 * Use this to prevent compiler warnings for unused parameters.
 * The compiler should be smart enough that this doesn't create any extra code.
 */
#define UNUSED_PARAMETER(Param)         (Param=Param)

/**
 * Use this to prevent compiler warnings for unused parameters.
 * The compiler should be smart enough that this doesn't create any extra code.
 */
#define UNUSED_VARIABLE(Var)            (Var=Var)

/** Produces a compile-time error if the constant evaluates as false */
#define COMPILER_ASSERT(Test)           { typedef char _tmp_array_[ ((Test) ? 1 : -1) ]; }

/** Macros for 16-bit manipulation */
#define MAKE_U16( Value1, Value2 )          (((U16)(Value1)<<8) | (U16)(U8)(Value2))
#define GET8_HIGH_FROM_16BITS( Value_16 )   ((U8)((Value_16)>>8))
#define GET8_LOW_FROM_16BITS( Value_16 )    ((U8)(Value_16))

/** Bytes to Dwords conversion */
#define BYTES_TO_DWORDS( Value )        ((Value) >> 2)

/** Dwords to Bytes conversion */
#define DWORDS_TO_BYTES( Value )        ((Value) << 2)

/** Converts MegaBytes to DWords */
#define MB_TO_DWORDS( MegaBytes )       ((MegaBytes) << 18)

/** Macro to fetch value of a given byte in specified value */
#define BYTE_N( value, byteNo )         ( (U8)( (value) >> ( (byteNo) << 3 ) ) )

/** Lower Nibble */
#define LOWER_NIBBLE_IN_BYTE( Value )   ((Value) & 0xF)

/** Upper Nibble */
#define UPPER_NIBBLE_IN_BYTE( Value )   (((Value) >> 4) & 0xF)

/** Round up a value to the next size-aligned boundary (size must be power of 2) */
#define ROUND_UP_P2( Val, Size )        ( ((Val) + (Size)) & ~((Size) - 1) )

/** Align a value, if necessary, to a size-aligned boundary (size must be power of 2) */
#define ALIGN_BOUNDARY_P2( Val, Size )  ( ((Val) + ((Size) - 1)) & ~((Size) - 1) )

/** Size of Word in Bits */
#define WORD_LENGTH                     ( 16 )

/** Size of DWord in Bits */
#define DWORD_LENGTH                    ( 32 )

/** Common size constants */
#define CONST_VAL_1KB                   ((U32)1 << 10)   /** 1KB */
#define CONST_VAL_1MB                   ((U32)1 << 20)   /** 1MB */
#define CONST_VAL_1GB                   ((U32)1 << 30)   /** 1GB */
#define CONST_VAL_4GB                   ((UL64)1 << 32)  /** 4GB */

/** Swap U32
 * @note  This function can be used to swap 16 and 24 bit values, just be sure
 *        to shift out the unused bytes.  For a U16 value, you need to right
 *        shift the result by 16, and for a 24-bit value, right shift by 8.
 */
#define SWAP_BYTES_IN_U32(x)  ( (((x) & 0xFF000000) >> 24) |\
                                (((x) & 0x00FF0000) >> 8 ) |\
                                (((x) & 0x0000FF00) << 8 ) |\
                                (((x) & 0x000000FF) << 24) )

/** Swap U16 - Swap bytes within a U16 */
#define SWAP_BYTES_IN_U16(x)  ((U16)(((U16)(x)) >> 8) | (U16)(((U16)(x)) << 8))

/** Multiplication and division routine */
#define DIV_BY_2(x)     ((x) >> 1)      /**< Divide value by 2 */
#define MUL_BY_2(x)     ((x) << 1)      /**< Multiply value by 2 */
#define MOD_BY_2(x)     ((x) & 0x1)     /**< Modulus value by 2 */

#define MUL_BY_4(x)     ((x) << 2)      /**< Multiply value by 4 */
#define DIV_BY_4(x)     ((x) >> 2)      /**< Divide value by 4 */
#define MOD_BY_4(x)     ((x) &  0x3)    /**< Modulus value by 4 */

#define MUL_BY_8(x)     ((x) << 3)      /**< Multiply value by 8 */
#define DIV_BY_8(x)     ((x) >> 3)      /**< Divide value by 8 */

/** Added macro for phy group operation related optimization as it is also used
 *  in ISR
 */
#define MUL_BY_32(x)    ((x) << 5)      /**< Multiply value by 32 */
#define DIV_BY_32(x)    ((x) >> 5)      /**< Divide value by 32 */
#define MOD_BY_32(x)    ((x) & (31))    /**< Modulus value by 32 */

#define MUL_BY_64(x)    ((x) << 6)      /**< Multiply value by 64 */
#define DIV_BY_64(x)    ((x) >> 6)      /**< Divide value by 64 */
#define MOD_BY_64(x)    ((x) & (63))    /**< Modulus value by 64 */


/** Macro to get a 64 bit number with a specific bit set by providing bit position to set.
 *  Remaining bits in the number will be zero.
 */
#define SET_BIT_U64(BitPosition)    (1ULL << BitPosition)

#if __ARMCC_VERSION
    #define haliGetFirstMsbSetBitPosU32( Param )    (31 - __builtin_clz( (Param) ))
#elif __ghs__
    #define haliGetFirstMsbSetBitPosU32( Param )    (31 - __CLZ32( (Param) ))
#endif

/**
 *  @param BitNum - Bit Position of first 1 from MSB (0-31)
 *
 *  @param Param  - 32 bit number whose MSB bit position will be returned in
 *                 BitNum
 *  @note 0xFFFFFFFF will be returned when Param is 0.
 *        To avoid this user can check Param for value 0.
 * @note  Macro will deprecated due to its code readability confusion
 *        (modifies 1st param), do not use.
 *
 * Bit position :
 *
 * <table> <tr> <td> <kbd>
 *   31 | 30 | 29 | 28 | 27 | 26 | ..... |  6 |  5 |  4 |  3 |  2 |  1 | 0
 * </kbd> </td> </tr> </table>
 */
#define haliBaseTypeGetBitPositionMacro(BitNum, Param) \
               (BitNum) = haliGetFirstMsbSetBitPosU32( (Param) )

#ifdef __cplusplus
    #define __clnk extern "C"
#else
    #define __clnk
#endif

#ifdef __GNUC__
    /** Static definition required for GCC inline funcs to prevent multiple-definition errors across object modules */
    #define INLINE static __inline__
#else
    #define INLINE __inline
#endif

/** WEAK macro definitions */
#ifdef __CC_ARM
    /** This keyword instructs the compiler to export symbols weakly */
    #define WEAK __weak
#else
    #define WEAK __attribute__((weak))
#endif

/** Intrinsic function to get return address of current function in GHS*/
#if __ghs__
    #define __return_address() (U32)__builtin_return_address(0)
#endif

/** Value to scale a timer in seconds to nanoseconds */
#define NANOSECOND_PER_SECOND           (1000000000)

/** Value to scale a timer in seconds to microseconds */
#define MICROSECOND_PER_SECOND          (1000000)

/** Value to scale a timer in seconds to milliseconds */
#define MILLISECOND_PER_SECOND          (1000)

/** Value to scale a timer in milliseconds to microseconds */
#define MICROSECOND_PER_MILLISECOND     (1000)

/** Value to scale a timer in microseconds to nanoseconds */
#define NANOSECOND_PER_MICROSECOND      (1000)

/** Time scale conversions */
#define TIME_MS_TO_US( TimeMs )         ( (TimeMs) * MICROSECOND_PER_MILLISECOND )
#define TIME_US_TO_MS( TimeUs )         ( (TimeUs) / MICROSECOND_PER_MILLISECOND )
#define TIME_SEC_TO_MS( TimeSec )       ( (TimeSec) * MILLISECOND_PER_SECOND )
#define TIME_MS_TO_SEC( TimeMs )        ( (TimeMs) / MILLISECOND_PER_SECOND )
#define TIME_SEC_TO_US( TimeSec )       ( TIME_MS_TO_US( TIME_SEC_TO_MS( (TimeSec) ) ) )
#define TIME_US_TO_SEC( TimeUs )        ( TIME_MS_TO_SEC( TIME_US_TO_MS( (TimeUs) ) ) )

/** Time to OS tick conversions */
#define TIME_US_TO_TICKS( TimeUs )      ( (TimeUs) / MICROSECONDS_PER_TICK )
#define TIME_MS_TO_TICKS( TimeMs )      ( TIME_US_TO_TICKS( TIME_MS_TO_US( (TimeMs) ) ) )
#define TIME_SEC_TO_TICKS( TimeSec )    ( TIME_US_TO_TICKS( TIME_SEC_TO_US( (TimeSec) ) ) )

#define TIME_TICKS_TO_US( Ticks )       ( (Ticks) * MICROSECONDS_PER_TICK )
#define TIME_TICKS_TO_MS( Ticks )       ( TIME_US_TO_MS( TIME_TICKS_TO_US( (Ticks) ) ) )
#define TIME_TICKS_TO_SEC( Ticks )      ( TIME_US_TO_SEC( TIME_TICKS_TO_US( (Ticks) ) ) )


/** VT100 escape codea for terminal control */
#define VT100_ESC_CLEAR_TERMINAL        "\033[2J"       /**< VT100 ASCII clear terminal */
#define VT100_ESC_CURSOR_UPP_LEFT       "\033[H"        /**< VT100 ASCII put cursor in upper left */
#define VT100_ESC_CLEAR_SCREEN          "\033[2J\033[H" /**< VT100 ASCCI clears screen & cursor in upper left */


#if __ARMCC_VERSION
    #define ASM(X)        __asm{ X;}
#else
    #define ASM(X)        __asm ("X");
#endif

/**@}*/
#endif
