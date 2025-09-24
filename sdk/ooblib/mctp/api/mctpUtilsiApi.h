/**
 * @file mctpUtilsiApi.h
 *
 * @brief     Utils Interfaces for all MCTP modules
 * @details   This file defines utils interfaces for MCTP modules including sub-modules such as
 *            MCTP Control msg handler, MCTP I2C and PCIe binding layer etc.
 *
 * @copyright Copyright 2019-2023 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _MCTP_UTILS_API_H
#define _MCTP_UTILS_API_H


/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */

 /**
  * @defgroup mctpUtilsApi Interfaces for utilities for all MCTP modules
  * @brief    Definitions for utils interfaces for MCTP modules including
  *           sub-modules such as MCTP Control msg handler, MCTP I2C and
  *           PCIe VDM binding layer.
  * @{
  **/

 /** To determine the count of objects in a statically declared array*/
#define mctpcountof(xx) (sizeof(xx) / sizeof(xx[0]))
 /** software-only Byte swap macros */
#define MCTPSWAB2(x)  (MCTP_U16)(   ((((MCTP_U32)(x)) & 0x000000ff) << 8) \
                      | ((((MCTP_U32)(x)) & 0x0000ff00) >> 8)   )
/** software-only Dword Byte swap macros */
#define MCTPSWAB4(x)  (MCTP_U32)(((((MCTP_U32)(x)) & 0x000000ff) << 24u) \
                      | ((((MCTP_U32)(x)) & 0x0000ff00) << 8u) \
                      | ((((MCTP_U32)(x)) & 0x00ff0000) >> 8u) \
                      | ((((MCTP_U32)(x)) & 0xff000000) >> 24u)  )

/**
 * @brief MCTPOFFSETOF() Given a  data structure type and a field name within the data structure,
 *                      return the offset of the field from the begining of the data structure.
 *
 * @param type          The data structure type containing the "field".
 * @param field         The field name within the data structure "type".
 */
#define MCTPOFFSETOF(type, field) OOBOFFSETOF(type, field)

/**
 * @brief MCTP_VALUE_ALIGN() Returns the aligned value provided the alignment and the value
 *
 * @param[in] VALUE Data which needs to aligned
 * @param[in] ALIGN_SIZE Size alignment atrribute. This parameter should be power of 2 value.
 */
#define MCTP_VALUE_ALIGN(VALUE, ALIGN_SIZE) ((VALUE + (1 << ALIGN_SIZE) - 1) & ~((1 << ALIGN_SIZE) - 1))

/**
 * @brief Find maximum of two unsigned integers.
 *
 * @param  a         Parameter is a first unsigned integer
 * @param  b         Parameter is a second unsigned integer
 *
 */
#define MCTP_MAX(a, b) OOB_MAX(a, b)

/**
 * @brief Find minimum of two unsigned integers.
 *
 * @param[in]  a         Parameter is a first unsigned integer
 * @param[in]  b         Parameter is a second unsigned integer
 *
 */
#define MCTP_MIN(a, b) OOB_MIN(a, b);

/** Number of bits in a byte.*/
#define MCTP_BITS_IN_BYTE OOB_BITS_IN_BYTE
/** Number of bits in a word.*/
#define MCTP_BITS_IN_WORD OOB_BITS_IN_WORD
/** Number of bits in a Dword.*/
#define MCTP_BITS_IN_DWORD OOB_BITS_IN_DWORD
 /** Macro for number of bytes in dward*/
#define MCTP_BYTES_IN_DWORD 0x4

/* MCTP Debug Print Flags */

/** This debug macro is used to print none.*/
#define MCTP_DEBUG_NONE         0x00000000
/** This debug macro is used to print generic information while a processing a incoming/out-going MCTP msg.*/
#define MCTP_DEBUG_INFO         0x00000001
/** This debug macro is used to print MCTP Ctrl and Discovery information.*/
#define MCTP_DEBUG_DISCOVERY    0x00000002
/** This debug macro is used to print MCTP  Module initialization information.*/
#define MCTP_DEBUG_INIT         0x00000004
/** This debug macro is used to print error informtion.*/
#define MCTP_DEBUG_ERROR        0x00000008
/** This debug macro is used to print error informtion.*/
#define MCTP_DEBUG_TRANSPORT_BINDING 0x00000010
/** This debug macro is used to print Debug Dump informtion.*/
#define MCTP_DEBUG_DUMP         0x00000020


/** Macro to enable print implementation */
#define MCTP_PRINT_IMPLEMENTATION 1
/** Macro to enable assert implementation */
#define MCTP_ASSERT_IMPLEMENTATION 1
/** Define invalid TIMER ID for MCTP */
#define MCTP_INVALID_TIMER_ID (OOB_TIMER_ID_INVALID)

#ifdef MCTP_PRINT_IMPLEMENTATION
/** Macro for MCTP Debug Print */
#define MctpPrintf(_debugIndex,_dbgLevel, _filterLevel...) do {                                                  \
                                                                   if(gMctpDebug) {                                          \
                                                                       if (gMctpDebug & _dbgLevel) {                         \
                                                                           oobiPrint(_debugIndex, gMctpModuleNum,(OOB_DEBUG_FILTER) _filterLevel); \
                                                                       }                                                     \
                                                                   }                                                         \
                                                               }while (0)

/** MCTP Debug Dump Macro */
#define MctpiDumpMemoryWords(PtrAddr, BytesToDump, _dbgLevel, _filterLevel)  do {                                                                \
                                                                                    if (gMctpDebug & _dbgLevel) {                                \
                                                                                        mctpiDumpMemoryWords(PtrAddr, BytesToDump, _filterLevel); \
                                                                                    }                                                              \
                                                                                } while (0)
#else
/** Macro for MCTP Debug Print in case print needs to be disbled.*/
#define MctpPrintf(_debugIndex,_dbgLevel, _subModule, _filterLevel...) do { } while(0)
/** MCTP Debug Dump Macro */
#define MctpiDumpMemoryWords(PtrAddr, BytesToDump, _dbgLevel, _filterLevel)  do { } while(0)
#endif

#ifdef MCTP_ASSERT_IMPLEMENTATION
/** Macro for MCTP Assert */
#define MCTP_ASSERT(cond, _faultId, _debugIndex, faultSpecificArg, _filterLevel...)                                                   \
                                                                     do {                                                       \
                                                                         if (!(cond)) {                                         \
                                                                             oobiPrint(_debugIndex, gMctpModuleNum, (OOB_DEBUG_FILTER)_filterLevel); \
                                                                             mctpiAssertFailed(_faultId,(1 << OOB_SUB_MODULE_MCTP) | (1 << OOB_SUB_MODULE_OOBUTIL),(void*)faultSpecificArg);                       \
                                                                         }                                                      \
                                                                     } while (0)
#else
/** Macro for MCTP Assert in case assert needs to be disabled.*/
#define MCTP_ASSERT(cond, _faultCode, _debugIndex, _filterLevel...)  do {if (cond == 0);} while(0)
#endif

/*******************************************************************************
* Global typedefs referenced by other files                                    *
********************************************************************************
*/

/** Type of a timer handle used to identify an active timer.*/
typedef OOB_TIMER_ID  MCTP_TIMER_ID;
/** Type of a timer handle pointer used to identify an active timer.*/
typedef MCTP_TIMER_ID *PTR_MCTP_TIMER_ID;

/** Definition of task argument type */
typedef MCTP_U32      TASK_ARG;
/** Definition of task function type. */
typedef void  (* FPTR_MCTP_TASK_FUNC) (TASK_ARG TaskFuncArg1);

#pragma pack(1)
/**
 * @brief MCTP_TIME_TIMEBASE enum defines the time base used in the timer functions
 */
typedef enum _MCTP_TIME_TIMEBASE
{
    MCTP_TIME_TIMEBASE_USECS    = OOB_TIME_TIMEBASE_USECS,    /**< Time is in microseconds */
    MCTP_TIME_TIMEBASE_MSECS    = OOB_TIME_TIMEBASE_MSECS,    /**< Time is in milliseconds */
    MCTP_TIME_TIMEBASE_SECS     = OOB_TIME_TIMEBASE_SECS,     /**< Time is in seconds */
    MCTP_TIME_TIMEBASE_COUNT
} MCTP_TIME_TIMEBASE;

/**
 * @brief MCTP_TIMER_TYPE enum defines the mctp timer types.
 */
typedef enum _MCTP_TIMER_TYPE
{
    MCTP_TIMER_TYPE_ONESHOT  = OOB_TIMER_TYPE_ONESHOT,  /**< Timer that can be configured to fire once.*/
    MCTP_TIMER_TYPE_PERIODIC = OOB_TIMER_TYPE_PERIODIC, /**< Timer that can be configured to fire repeatedly with same interval.*/
    MCTP_TIMER_TYPE_COUNT
} MCTP_TIMER_TYPE;

/**
 * @brief MCTP_TIMER_START_OPERATIONS enum defines number of ways a MCTP timer can be started.
 */
typedef enum _MCTP_TIMER_START_OPERATIONS
{
    MCTP_TIMER_START_NEW_TIMER = OOB_TIMER_START_NEW_TIMER, /**< Start a new timer*/
    MCTP_TIMER_RESTART_TIMER   = OOB_TIMER_RESTART_TIMER,   /**< Restart a existing timer.*/
    MCTP_TIMER_OPS_COUNT
} MCTP_TIMER_START_OPERATIONS;

/**
 * @brief MCTP_TIMER_FLAGS structure defines MCTP timer flags
 */
typedef struct _MCTP_TIMER_FLAGS
{
    MCTP_TIMER_TYPE             MctpTimerType;          /**< mctp timer type as defined by @ref MCTP_TIMER_TYPE.*/
    MCTP_TIMER_START_OPERATIONS MctpTimerStartOps;      /**< Tells how to start a timer as defined by @ref MCTP_TIMER_START_OPERATIONS.*/
} MCTP_TIMER_FLAGS, * PTR_MCTP_TIMER_FLAGS;

/**
 * @brief MCTP_DEBUG_FILTER enum defines number of debug filters used by
 *        platform firmware to decide if a debug statement needs to be printed/stored.
 */
typedef enum _MCTP_DEBUG_FILTER
{
   MCTP_DEBUG_FILTER_NONE     = OOB_DEBUG_FILTER_NONE,     /**< Indicates that the debug statement doesn't contain importance information.*/
   MCTP_DEBUG_FILTER_VERBOSE  = OOB_DEBUG_FILTER_VERBOSE,  /**< Indicates that the debug statement contains verbose information that is diagnostically helpful.*/
   MCTP_DEBUG_FILTER_DEBUG    = OOB_DEBUG_FILTER_DEBUG,    /**< Indicates that the debug statement contains information that is diagnostically helpful.*/
   MCTP_DEBUG_FILTER_INFO     = OOB_DEBUG_FILTER_INFO,     /**< Indicates that the debug statement contains general useful inromation.*/
   MCTP_DEBUG_FILTER_WARN     = OOB_DEBUG_FILTER_WARN,     /**< Indicates that the debug statement contains information that can potentially cause */
                                                           /**< application oddities, but for it is automatically recovering.*/
   MCTP_DEBUG_FILTER_CRITICAL = OOB_DEBUG_FILTER_CRITICAL, /**< Indicates that the debug statement contains critical information.*/
   MCTP_DEBUG_FILTER_ERROR    = OOB_DEBUG_FILTER_ERROR,    /**< Indicates that the debug statement contains error information.*/
   MCTP_DEBUG_FILTER_COUNT,
} MCTP_DEBUG_FILTER;

/**
 * @brief MCTP Nvram Dynamic Section Type.
 *
 * @note Any new section added here should be added at the end.
 *
 */
typedef enum _MCTP_NVRAM_DYN_SECTION_TYPE
{
    MCTP_NVRAM_MCTP_PHY_TRANSPORT_BINDING = OOB_NVRAM_MCTP_PHY_TRANSPORT_BINDING, /**< MCTP Nvram Phy Transport Binding Section Type */
} MCTP_NVRAM_DYN_SECTION_TYPE;

/**
 * @brief       MCTP_TIMER_FUNC defines timer callback function.
 *
 * @param[in]   TimerFuncArg is user-supplied argument used for the timer function.
 */
typedef void (* MCTP_TIMER_FUNC) (MCTP_U32 TimerFuncArg);

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

/*******************************************************************************
 * Public function prototypes from associated C files                          *
 *******************************************************************************
 */

/**
 * @brief     mctpiAssertFailed() Function will be called when an assertion fails.
 *                         It will print FaultId and halt the system.
 *
 * @param[in] FaultId      is the unique identifier of the fault that triggers the assertion.
 * @param[in] SubModule    BitMap containing details of submodules which needs to dump data.
 * @param[in] PtrFaultArg  contains a pointer to fault specific data which can be
                           used for further debugging.
 * @return    None
 */
MCTP_INLINE void mctpiAssertFailed(MCTP_U32 FaultId,MCTP_U32 SubModule,void* PtrFaultArg)
{
    oobiAssertFailed((OOB_FAULT_ID)FaultId,SubModule,PtrFaultArg);
}

/**
 * @brief       mctpiTimerStart() function is used to start
 *              a timer.
 *
 * @param[in]   FPtrTimerFunc is function pointer of type @ref MCTP_TIMER_FUNC and
 *              will be called on the timer expiration.
 * @param[in]   TimerFuncArg is user-supplied argument and will be passed in the
 *              timer callback function.
 * @param[in]   TimerFlags defined as @ref MCTP_TIMER_FLAGS
 * @param[in]   TimeBase defined as @ref MCTP_TIME_TIMEBASE
 * @param[in]   PtrTimeBaseUnits is the requested interval of the timer in units of TimeBase.
 * @param[out]  PtrTimeBaseUnits is actual interval (in units of TimeBase) of the timer
 *              that is created if return status is MCTP_STATUS_OK.
 *              PtrTimeBaseUnits is minimum timer-interval supported by fimrware if
 *              return status is MCTP_STATUS_TIMER_TIMEBASE_NOT_SUPPORTED.
 * @param[in]   PtrTimerId is unique identifier of a timer that needs to be re-started.
 *              This field is valid if  @ref MCTP_TIMER_FLAGS.MctpTimerStartOps = @ref MCTP_TIMER_RESTART_TIMER.
 * @param[out]  PtrTimerId is unique identifier of a timer that is created. This field is
 *              valid only if return status is MCTP_STATUS_OK.
 *
 * @note        In case PtrTimeBaseUnits is not the multiple of timer-interval(s)
 *              that are supproted by a firmware, then it should take the floor
 *              value of PtrTimeBaseUnits (|_*PtrTimeBaseUnits_|) as timer-interval.
 *              In case PtrTimeBaseUnits is less than the minimum timer-interval
 *              supported by fimrware, then it should failed the operation with
 *              the return status MCTP_STATUS_TIMER_TIMEBASE_NOT_SUPPORTED.
 *
 * @retval      MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval      MCTP_STATUS_TIMER_CREATION_FAILED (@ref MCTP_STATUS)
 * @retval      MCTP_STATUS_TIMER_TYPE_NOT_SUPPORTED (@ref MCTP_STATUS)
 * @retval      MCTP_STATUS_TIMER_TIMEBASE_NOT_SUPPORTED (@ref MCTP_STATUS)
 * @retval      MCTP_STATUS_TIMER_ID_NOT_FOUND (@ref MCTP_STATUS)
 */

MCTP_INLINE MCTP_STATUS mctpiTimerStart(MCTP_TIMER_FUNC FPtrTimerFunc,
                       MCTP_U32 TimerFuncArg, MCTP_TIMER_FLAGS TimerFlags, MCTP_TIME_TIMEBASE TimeBase,
                       MCTP_U32 *PtrTimeBaseUnits, PTR_MCTP_TIMER_ID PtrTimerId)
{
    OOB_TIMER_FLAGS oobTimerFalgs;
    oobTimerFalgs.OobTimerStartOps = (OOB_TIMER_START_OPERATIONS)TimerFlags.MctpTimerStartOps;
    oobTimerFalgs.OobTimerType = (OOB_TIMER_TYPE)TimerFlags.MctpTimerType;

    return (MCTP_STATUS) oobiTimerStart((FPTR_OOB_TIMER_FUNC) FPtrTimerFunc,
                       TimerFuncArg, oobTimerFalgs, (OOB_TIME_TIMEBASE) TimeBase,
                       PtrTimeBaseUnits, PtrTimerId);
}



/**
 * @brief       mctpiTimerStop() Function is used stop and a timer.
 *
 * @param[in]   TimerId         is the timer ID that identifies the timer that needs to be stopped
 * @param[in]   NeedToBeDeallocated tells whether the timer need to be deallocated or not.
 *
 * @retval      MCTP_STATUS_OK   (@ref MCTP_STATUS) - Timer stopped successfully
 * @retval      MCTP_STATUS_TIMER_DEALLOCATED (@ref MCTP_STATUS) - Timer is stopped
 *              and deallocated successfully.
 * @retval      MCTP_STATUS_TIMER_ID_NOT_FOUND (@ref MCTP_STATUS)
 *
 */
MCTP_INLINE MCTP_STATUS mctpiTimerStop(MCTP_TIMER_ID TimerId, MCTP_BOOL8 NeedToBeDeallocated)
{
    return (MCTP_STATUS) oobiTimerStop(TimerId, NeedToBeDeallocated);
}

/**
 * @brief       mctpiTimerIsActive() is an API for the MCTP Applications to check if
 *              a timer ID is active.
 * @param[in]   TimerId is the timer ID that identifies the timer that needs to be checked
 *
 * @retval      TRUE    Timer Id is active
 * @retval      FALSE   Timer Id is not active
 */
MCTP_INLINE MCTP_BOOL8 mctpiTimerIsActive(MCTP_TIMER_ID TimerId)
{
    return oobiTimerIsActive(TimerId);
}

/**
 * @brief       mctpiCurTimeGet() is an API for the MCTP Applications to get the current time in seconds
 *
 * @return      Current Timestamp in seconds
 */
MCTP_INLINE MCTP_U32 mctpiCurTimeGet(void)
{
    return oobiCurTimeGet();
}

/**
 * @brief     mctpiScheduleTask() is an API for the MCTP Applications to schedule a task.
 *
 * @param[in] FPtrTaskFunc      is a function pointer of type @ref FPTR_MCTP_TASK_FUNC.
 *            FPtrTaskFunc      is function that needs to be scheduled.
 * @param[in] TaskFuncArg1      is user-supplied argument and will be passed in the callback
 *                              function (FPtrTaskFunc).
 */
MCTP_INLINE void mctpiScheduleTask(FPTR_MCTP_TASK_FUNC FPtrTaskFunc, MCTP_U32 TaskFuncArg1)
{
    oobiScheduleTask(FPtrTaskFunc, TaskFuncArg1);
}

/** Memory Utitilies */
/**
 * @brief       mctpiMemAllocAlign() function is used to allocate a block
 *              of memory aligned on the given boundary(Align).
 *
 * @param[in]   MemSize specifies the size in Bytes of the memory needs to be allocated.
 * @param[in]   PtrMemAlign specifies the align requirement in Bytes.
 * @param[out]  PtrMemAlign specifies the minimum supported alignment in Bytes in case
 *              it returns MCTP_STATUS_MEM_ALIGNMENT_NOT_SUPPORTED.
 *              PtrMemAlign specifies the alignment in Bytes of the allocated memory
 *              block in case it returns MCTP_STATUS_OK.
 * @param[in]   MemAttr specifies the speed and type of the memory needed using
 *              @ref MCTP_MEM_ATTRIBUTE.
 * @param[out]  MemAddr is the base address of the allocated memory block. This field is
 *              valid only if return status is MCTP_STATUS_OK.
 *
 * @retval      MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval      MCTP_STATUS_MEM_ALLOC_FAILED (@ref MCTP_STATUS)
 * @retval      MCTP_STATUS_MEM_ATTR_SPEED_FAST_NOT_AVAILABLE (@ref MCTP_STATUS)
 * @retval      MCTP_STATUS_MEM_ATTR_SPEED_SLOW_NOT_AVAILABLE (@ref MCTP_STATUS)
 * @retval      MCTP_STATUS_MEM_ALIGNMENT_NOT_SUPPORTED (@ref MCTP_STATUS)
 *
 * @note        If requested alignment is less than the minimum supported alignment,
 *              then this function shall allocate memory with an alignment that is multiple of
 *              requested alignment.
 *
 */
MCTP_INLINE MCTP_STATUS mctpiMemAllocAlign(MCTP_U32 MemSize, MCTP_U32 * PtrMemAlign, MCTP_MEM_ATTRIBUTE MemAttr,
                                             void ** MemAddr)
{
    return (MCTP_STATUS) oobiMemAllocAlign(MemSize, (OOB_MEM_ATTRIBUTE_ALIGN *)PtrMemAlign, (OOB_MEM_ATTRIBUTE_SPEED) MemAttr,
                                             MemAddr);
}


/**
 * @brief       mctpiMemFree() Function for the MCTP Applications to free a previously
 *                            allocated memory block.
 *
 * @param[in]   PtrMem        is the pointer of the memory that needs to be freed.
 */
MCTP_INLINE void mctpiMemFree(void *PtrMem)
{
    oobiMemFree (PtrMem);
}

/**
 * @brief     mctpiMemcpy() Performs memcpy.
 *
 * @param[in] PtrDst       is the destination address
 *
 * @param[in] PtrSrc       is the source address
 *
 * @param[in] Size         Number of bytes need to be copied from PtrSrc to PtrDst.
 *
 * @retval                 Pointer of the destination address.
 */
MCTP_INLINE void *mctpiMemcpy(void *PtrDst, const void *PtrSrc, MCTP_U32 Size)
{
    return oobiMemCpy(PtrDst, PtrSrc, Size);
}

/**
 * @brief     mctpiMemset()   Performs memset.
 *
 * @param[in] PtrDst         Address to memset
 *
 * @param[in] Data           Value to write to each byte
 *
 * @param[in] Size           Byte count
 */
MCTP_INLINE void mctpiMemset(void *PtrDst, char Data, MCTP_U32 Size)
{
    oobiMemSet(PtrDst, Data, Size);
}

/**
 * @brief     mctpiMemcmp() Performs memcmp.
 *
 * @param[in] Str1         Address of first block of memory which needs to be compared
 *
 * @param[in] Str2         Address of second block of memory which needs to be compared with the first one
 *
 * @param[in] Size         Byte count
 *
 * @retval                 0 if Str1 and Str2 are equal, > 0 if Str1 > Str2, < 0 if Str1< Str2
 */
MCTP_INLINE MCTP_S8 mctpiMemcmp(const void *Str1, const void *Str2, MCTP_U32 Size)
{
    return (MCTP_S8) oobiMemCmp(Str1, Str2, Size);
}

/**
 * @brief       mctpiGenCrc32Seed() will generate a 32-bit CRC byte for the given buffer.  The
 *                                 "standard" polynomial id used (whatever that is!!).
 *                                 The starting CRC is passed in.
 *
 * @param[in]   Buff               Pointer to buffer for which Crc needs to be generated.
 *
 * @param[in]   Len                Length of the bugger.
 *
 * @param[in]   Crc                The starting Crc that is passed in.
 *
 * @retval                         Crc value.
 */
MCTP_INLINE MCTP_U32 mctpiGenCrc32Seed(void *Buff, MCTP_U32 Len, MCTP_U32 Crc)
{
    return (MCTP_U32) oobiGenCrc32Seed(Buff, Len, Crc);
}

/**
 * @brief       mctpiStrncmp() Performs string comparision of Num bytes.
 *
 * @param[in]   PtrS1         is the address of string to compare with PtrS1.
 *
 * @param[in]   PtrS2         is the address of string to compare with PtrS1
 *
 * @param[in]   n             is number of bytes need to be compared from PtrS1 to PtrS1.
 *
 * @retval      0             PtrS1 and PtrS2 are equal.
 *              1             The stopping character in s1 was less than the stopping character in PtrS2.
 *             -1             The stopping character in s1 was greater than the stopping character in PtrS2.
 */
MCTP_INLINE MCTP_S32 mctpiStrncmp(const char *PtrS1, const char *PtrS2, MCTP_U32 n)
{
    return (MCTP_S32) oobiStrnCmp(PtrS1, PtrS2, n);
}

/**
 * @brief      mctpiDumpMemoryBytes() Dumps given memory block.
 *
 * @details                          This API routine dumps memory bytes in hex format. Address
 *                                   display for each line will be relative offset from start of dump.
 *
 * @param[in]  Addr                  Parameter is a pointer to memory address to dump.
 * @param[in]  CountBytesToDump      Parameter holds value of number of bytes to dump.
 *
 * @retval     None
 *
 */
MCTP_INLINE void mctpiDumpMemoryBytes(void *Addr, MCTP_U32 CountBytesToDump)
{
    oobiDumpMemoryBytes(Addr, CountBytesToDump);
}

/**
 * @brief      mctpiHex32MemoryDump() Dumps given memory block in 32 byte words.
 *
 * @details    This API routine dumps memory bytes in hex 32 format. Address
 *             display for each line will be relative offset from start of dump.
 *
 * @param[in]  Addr                  Parameter is a pointer to memory address to dump.
 * @param[in]  CountBytesToDump      Parameter holds value of number of bytes to dump.
 *
 * @retval     None
 *
 */
MCTP_INLINE void mctpiHex32MemoryDump(void *Addr, MCTP_U32 CountBytesToDump)
{
    oobiHex32MemoryDump(Addr, CountBytesToDump);
}

/**
 * @brief      mctpiDumpMemoryWords() dumps given memory block in Dwords.
 * @brief      mctpiMemoryDumpWords() dumps given memory block in Dwords.
 *
 * @details    This API routine dumps memory bytes in hex 32 format. Address
 *             display for each line will be relative offset from start of dump.
 *
 * @param[in]  Addr parameter is a pointer to memory address to dump.
 * @param[in]  CountBytesToDump parameter holds value of number of bytes to dump.
 * @param[in]  FilterLevel (OOB_DEBUG_FILTER)provide the filter level to allow the
 *             platform to control the print frequency/density.
 *
 */
MCTP_INLINE void mctpiDumpMemoryWords(void *Addr, MCTP_U32 CountBytesToDump, MCTP_DEBUG_FILTER FilterLevel)
{
    oobiMemoryDumpWords(Addr, CountBytesToDump, (OOB_DEBUG_FILTER)FilterLevel);
}

/**
 * @brief     mctpiNvramInfoDynSet Set the NVRAM information in Dynamic Section for various MCTP Module
 *
 * @param[in] PtrData   is the data address
 * @param[in] SectionType @ref MCTP_NVRAM_DYN_SECTION_TYPE
 * @param[in] Offset    in the NVRAM OOB Lib Structure
 * @param[in] Size      Number of bytes need to be copied from PtrData
 *
 * @retval    MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval    MCTP_STATUS_ERROR (@ref MCTP_STATUS)
 */
MCTP_INLINE MCTP_STATUS mctpiNvramInfoDynSet(void *PtrData, MCTP_NVRAM_DYN_SECTION_TYPE SectionType, MCTP_U32 Offset, MCTP_U32 Size)
{
    return (MCTP_STATUS)oobiNvramInfoDynSet(PtrData, (OOB_NVRAM_DYN_SECTION_TYPE)SectionType, Offset, Size);
}

/**
 * @brief     mctpiNvramInfoSet Set the NVRAM information in Static Section for various MCTP Module
 *
 * @param[in] PtrData   is the data address
 * @param[in] Offset    in the NVRAM OOB Lib Structure
 * @param[in] Size      Number of bytes need to be copied from PtrData
 *
 * @retval    MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval    MCTP_STATUS_ERROR (@ref MCTP_STATUS)
 */
MCTP_INLINE MCTP_STATUS mctpiNvramInfoSet(void *PtrData, MCTP_U32 Offset, MCTP_U32 Size)
{
    return (MCTP_STATUS)oobiNvramInfoSet(PtrData, Offset, Size);
}

#pragma pack()

/** @} mctpUtilsApi*/

#endif //_MCTP_UTILS_API_H
