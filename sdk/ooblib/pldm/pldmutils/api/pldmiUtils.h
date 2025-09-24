/**
 * @file pldmiUtils.h
 *
 * @brief PLDM utility functions
 *
 * @details This file defines some frequently used utility functions like memcpy, memset
 *
 * @copyright Copyright 2019-2024 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 *
 */

#ifndef _PLDM_UTILS_H
#define _PLDM_UTILS_H

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

/** It defines the invalid Timer Id */
#define PLDM_TIMER_ID_INVALID   (0x0)

/**
 * @brief Given a  data structure type and a field name within the data structure,
 *        return the offset of the field from the begining of the data structure.
 *
 * @param type      The data structure type containing the "field".
 * @param field     The field name within the data structure "type".
 */
#define pldmoffsetof(type, field) OOBOFFSETOF(type, field)

/**
 * @brief Given a list pointer, return the address of the first/next node's containing structure
 *
 * @param LIST            The pointer to the list itself
 * @param STRUCT_TYPE     The data structure type containing the node entry
 * @param NODE_NAME       The field name within STRUT_TYPE of this node
 */
#define PldmLinkedListNextObject(LIST, STRUCT_TYPE, NODE_NAME)     ((STRUCT_TYPE *)((PLDM_U32)(LIST)->Next - pldmoffsetof(STRUCT_TYPE, NODE_NAME)))

/** Number of bits in a byte. */
#define PLDM_BITS_IN_BYTE   (OOB_BITS_IN_BYTE)
/** Number of bits in a word. */
#define PLDM_BITS_IN_WORD   (OOB_BITS_IN_WORD)
/** Number of bits in a Dword. */
#define PLDM_BITS_IN_DWORD  (OOB_BITS_IN_DWORD)
/** Define macro to make a 32 bit number from 2 16 bit numbers */
#define PLDM_MAKE32(s1,s2)           (OOB_MAKE32(s1, s2))
/** Define mcro to get the upper 16 bits from a 32 bit number */
#define PLDM_GET32_HIGH(i32)         (OOB_GET32_HIGH(i32))
/** Define mcro to get the lower 16 bits from a 32 bit number */
#define PLDM_GET32_LOW(i32)          (OOB_GET32_LOW(i32))


/** To determine the count of objects in a statically declared array*/
#define pldmcountof(xx) (sizeof(xx) / sizeof(xx[0]))

/** Macro for PLDM Debug Print */
#define pldmiPrint(_debugIndex, _filterLevel...) do {                                                   \
                                                                oobiPrint(_debugIndex, OOB_SUB_MODULE_PLDM,(OOB_DEBUG_FILTER) _filterLevel); \
                                                            } while(0)

/**
 * @brief Traverse linked list. The current node can be removed while this traversal.
 *
 * @param[in] retObj       User-provided pointer that will point to each successive node being traversed
 * @param[in] tmpObj       User-provided temporary pointer used to traverse the list
 * @param[in] LIST         List to be traversed
 * @param[in] STRUCT_TYPE  Object type
 * @param[in] NODE_NAME    Name of the member
 */
#define PldmLinkedListTraverse(retObj, tmpObj, LIST, STRUCT_TYPE, NODE_NAME)                                        \
    for (retObj = PldmLinkedListNextObject(LIST, STRUCT_TYPE, NODE_NAME),               /* get list head */         \
         tmpObj = PldmLinkedListNextObject(&retObj->NODE_NAME, STRUCT_TYPE, NODE_NAME); /* get next node */         \
        &retObj->NODE_NAME != LIST;                                                     /* check for end of list */ \
         retObj = tmpObj, tmpObj = PldmLinkedListNextObject(&tmpObj->NODE_NAME, STRUCT_TYPE, NODE_NAME))

/*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */

/** Type of a timer handle used to identify an active timer. */
typedef PLDM_U16  PLDM_TIMER_ID;
/** Type of a timer handle pointer used to identify an active timer. */
typedef PLDM_TIMER_ID *PTR_PLDM_TIMER_ID;

/**
 * @brief PLDM_MSG_FRAME_TYPE enum defines PLDM message frame type used for PLDM
 *        request/response/error transactions
 */
typedef enum _PLDM_MSG_FRAME_TYPE
{
    PLDM_MSG_FRAME_TYPE_OUTB_REQ   = 0x0, /**< Outbound Request Frame Type */
    PLDM_MSG_FRAME_TYPE_OUTB_RESP  = 0x1, /**< Outbound Response Frame Type */
    PLDM_MSG_FRAME_TYPE_INB_REQ    = 0x2, /**< Inbound Request Frame Type */
    PLDM_MSG_FRAME_TYPE_INB_RESP   = 0x3, /**< Inbound Response Frame Type */
    PLDM_MSG_FRAME_TYPE_ERROR_REQ  = 0x4, /**< Error Request Frame Type */
    PLDM_MSG_FRAME_TYPE_ERROR_RESP = 0x5, /**< Error Response Frame Type */
    PLDM_MSG_FRAME_TYPE_MAX               /**< Indicates the maximum value */
} PLDM_MSG_FRAME_TYPE;

/**
 * @brief PLDM_MSG_POOL_TYPE enum defines PLDM message pools used for PLDM
 *        request/response/error transactions
 */
typedef enum _PLDM_MSG_POOL_TYPE
{
    PLDM_MSG_POOL_TYPE_OUTB_REQ    = 0x0, /**< Outbound Request message pool */
    PLDM_MSG_POOL_TYPE_OUTB_RESP   = 0x1, /**< Outbound Response message pool */
    PLDM_MSG_POOL_TYPE_INB         = 0x2, /**< Inbound message Pool - Inbound request, response and Error request messages */
    PLDM_MSG_POOL_TYPE_ERROR_RESP  = 0x3, /**< Error response message Pool */
    PLDM_MSG_POOL_TYPE_MAX                /**< Indicates the maximum value */
} PLDM_MSG_POOL_TYPE;

/**
 * @brief PLDM_TIME_TIMEBASE enum defines the time base used in the timer functions
 */
typedef enum _PLDM_TIME_TIMEBASE
{
    PLDM_TIME_TIMEBASE_MSECS    = OOB_TIME_TIMEBASE_MSECS, /**< Time is in milliseconds */
    PLDM_TIME_TIMEBASE_SECS     = OOB_TIME_TIMEBASE_SECS,  /**< Time is in seconds */
    PLDM_TIME_TIMEBASE_COUNT                               /**< Max value of timebase enum */
} PLDM_TIME_TIMEBASE;

/**
 * @brief PLDM_TIMER_TYPE enum defines the Pldm timer types.
 */
typedef enum _PLDM_TIMER_TYPE
{
    PLDM_TIMER_TYPE_ONESHOT  = OOB_TIMER_TYPE_ONESHOT,  /**< Timer that can be configured to fire once.*/
    PLDM_TIMER_TYPE_PERIODIC = OOB_TIMER_TYPE_PERIODIC, /**< Timer that can be configured to fire repeatedly with same interval.*/
    PLDM_TIMER_TYPE_COUNT                               /**< Max value of timer type */
} PLDM_TIMER_TYPE;

/**
 * @brief PLDM_TIMER_START_OPERATIONS enum defines number of ways a PLDM timer can be started.
 */
typedef enum _PLDM_TIMER_START_OPERATIONS
{
    PLDM_TIMER_START_NEW_TIMER = OOB_TIMER_START_NEW_TIMER, /**< Start a new timer*/
    PLDM_TIMER_RESTART_TIMER   = OOB_TIMER_RESTART_TIMER,   /**< Restart a existing timer.*/
    PLDM_TIMER_OPS_COUNT                                    /**< Max value of timer operations count */
} PLDM_TIMER_START_OPERATIONS;


/**
 * @brief PLDM_TIMER_FLAGS structure defines PLDM timer flags
 */
typedef struct _PLDM_TIMER_FLAGS
{
    PLDM_TIMER_TYPE             PldmTimerType;          /**< Pldm timer type as defined by @ref PLDM_TIMER_TYPE.*/
    PLDM_TIMER_START_OPERATIONS PldmTimerStartOps;      /**< Tells how to start a timer as defined by @ref PLDM_TIMER_START_OPERATIONS.*/
} PLDM_TIMER_FLAGS, * PTR_PLDM_TIMER_FLAGS;

/**
 * @brief PLDM_DEBUG_FILTER enum defines number of debug filters used by
 *        platform firmware to decide if a debug statement needs to be printed/stored.
 */
typedef enum _PLDM_DEBUG_FILTER
{
   PLDM_DEBUG_FILTER_NONE     = OOB_DEBUG_FILTER_NONE,     /**< Indicates that the debug statement doesn't contain importance information.*/
   PLDM_DEBUG_FILTER_VERBOSE  = OOB_DEBUG_FILTER_VERBOSE,  /**< Indicates that the debug statement contains verbose information that is diagnostically helpful.*/
   PLDM_DEBUG_FILTER_DEBUG    = OOB_DEBUG_FILTER_DEBUG,    /**< Indicates that the debug statement contains information that is diagnostically helpful.*/
   PLDM_DEBUG_FILTER_INFO     = OOB_DEBUG_FILTER_INFO,     /**< Indicates that the debug statement contains general useful inromation.*/
   PLDM_DEBUG_FILTER_WARN     = OOB_DEBUG_FILTER_WARN,     /**< Indicates that the debug statement contains information that can potentially cause */
                                                           /**< application oddities, but for it is automatically recovering.*/
   PLDM_DEBUG_FILTER_CRITICAL = OOB_DEBUG_FILTER_CRITICAL, /**< Indicates that the debug statement contains critical information.*/
   PLDM_DEBUG_FILTER_ERROR    = OOB_DEBUG_FILTER_ERROR,    /**< Indicates that the debug statement contains error information.*/
   PLDM_DEBUG_FILTER_COUNT,
} PLDM_DEBUG_FILTER;

/**
 * @brief PLDM_NVRAM_INFO contains information which needs to be retained across OCR
 *        for PLDM Module.
 *
 * @note  PLDM_NVRAM_INFO is the place holder for all information that needs to be persisted for all PLDM Modules.
 *        Any application should not update/reset entire PLDM_NVRAM_INFO and should update/reset only application specific member.
 *
 */
typedef struct _PLDM_NVRAM_INFO
{
    PLDM_U8 PldmFwUpdtReasonCode;  /**< PLDM Firmware update reason code */
    PLDM_U8 PldmFwUpdtPrevState;   /**< PLDM Firmware udpate previous state */
} PLDM_NVRAM_INFO;

/** Definition of task argument type */
typedef PLDM_U32      TASK_ARG;
/** Definition of task function type. */
typedef void  (* PLDM_TASK_FUNC) (TASK_ARG TaskFuncArg1);

/**
 * @brief       PLDM_TIMER_FUNC defines timer callback function.
 *
 * @param[in]   TimerFuncArg is user-supplied argument used for the timer function.
 */
typedef void (* PLDM_TIMER_FUNC) (PLDM_U32 TimerFuncArg);

/**
 * @brief PLDM_LINKED_LIST_NODE defines a structure to represent a linked list node-entry.
 */
typedef OOB_LINKED_LIST_NODE PLDM_LINKED_LIST_NODE;

/**
 * @brief Pointer to PLDM_LINKED_LIST_NODE defines a structure to represent a linked list node-entry.
 */
typedef PTR_OOB_LINKED_LIST_NODE PTR_PLDM_LINKED_LIST_NODE;

/*******************************************************************************
 * Inline functions                                                            *
 *******************************************************************************
 */

/**
 * @brief Setup a new linked list.
 *
 * @param[in] List    pointer to the "root" node of the list
 **/
PLDM_INLINE void pldmiLinkedListSetup(PLDM_LINKED_LIST_NODE *List)
{
    oobLinkedListSetup(List);
}

/**
 * @brief Check for empty list.
 *
 * @param[in] List    List which needs to be checked
 *
 * @retval       PLDM_TRUE (if list is empty)
 * @retval       PLDM_FALSE (if list is not empty)
 *
 **/
PLDM_INLINE PLDM_BOOL8 pldmiLinkedListIsEmpty(PLDM_LINKED_LIST_NODE *List)
{
    return oobLinkedListIsEmpty(List);
}

/**
 * @brief Add new linked node at the end of a list.
 *
 * @param[in] Node    Node which needs to be added
 * @param[in] List    List to which the node would be appended
 **/
PLDM_INLINE  void    pldmiLinkedListAppend(PLDM_LINKED_LIST_NODE *Node, PLDM_LINKED_LIST_NODE *List)
{
    oobLinkedListAppend(Node, List);
}

/**
 * @brief Remove an existing nodes from the list
 *
 * @param[in] Node  The node which needs to be removed. Since, this nodes is a doubly
 *                  linked list node, we do not need a pointer to the list itself.
 **/
PLDM_INLINE  void    pldmiLinkedListRemove(PLDM_LINKED_LIST_NODE *Node)
{
    oobLinkedListRemove(Node);
}

/**
 * @brief Remove an existing nodes from the list and initialize the node
 *
 * @param Node   The node which needs to be removed. Since, this nodes is a doubly linked list node,
 *               we do not need a pointer to the list itself.
 **/
PLDM_INLINE  void    pldmiLinkedListDetach(PLDM_LINKED_LIST_NODE *Node)
{
    oobLinkedListDetach(Node);
}

/**
 * @brief      PldmiMax() is an inline function to find maximum of two integers.
 *
 * @details    This routine finds out maximum of two integers.
 *
 * @param[in]  a parameter is a first integer
 * @param[in]  b parameter is a second integer
 *
 * @retval     Maximum of two integers.
 *
 */
PLDM_INLINE PLDM_U32 pldmiMax(PLDM_U32 a, PLDM_U32 b)
{
    return oobiMax(a,b);
}

/**
 * @brief      PldmiMin() is an inline function to find minimum of two integers.
 *
 * @details    This routine finds out minimum of two integers.
 *
 * @param[in]  a parameter is a first integer
 * @param[in]  b parameter is a second integer
 *
 * @retval     Minimum of two integers.
 *
 */
PLDM_INLINE PLDM_U32 pldmiMin(PLDM_U32 a, PLDM_U32 b)
{
    return oobiMin(a, b);
}

/**
 * @brief      pldmiBitmapDWordArrayBitSet() is an inline function which
 *             is used to set the specified bit in the bitmap array.
 *
 * @details    This function is used to set the specified bit in
 *             the bitmap array.
 *
 * @param[in]  Bitmap parameter is a pointer to Dword bitmap array
 * @param[in]  Bit parameter is a bit number to set
 *
 * @retval     None
 *
 */
PLDM_INLINE void pldmiBitmapDWordArrayBitSet(PLDM_U32 Bitmap[], PLDM_U32 Bit)
{
    oobiBitmapDWordArrayBitSet(Bitmap, Bit);
}

/**
 * @brief      pldmiBitmapDWordArrayBitClear() is an inline function which
 *             is used to clear the specified bit in the bitmap array.
 *
 * @details    This function is used to clear the specified bit in
 *             the bitmap array.
 *
 * @param[in]  Bitmap parameter is a pointer to Dword bitmap array
 * @param[in]  Bit parameter is a bit number to clear
 *
 * @retval     None
 *
 */
PLDM_INLINE void pldmiBitmapDWordArrayBitClear(PLDM_U32 Bitmap[], PLDM_U32 Bit)
{
    oobiBitmapDWordArrayBitClear(Bitmap, Bit);
}

/**
 * @brief      pldmiBitmapDWordArrayIsSet() is an inline function which
 *             is used to check whether the specified bit is set or unset
 *             in the bitmap array.
 *
 * @details    This function is used to check whether the specified bit
 *             is set or unset in the bitmap array.
 *
 * @param[in]  Bitmap parameter is a pointer to Dword bitmap array
 * @param[in]  Bit parameter is a bit number to check
 *
 * @retval     TRUE (if bit is set)
 * @retval     FALSE(if bit is unset)
 *
 */
PLDM_INLINE PLDM_BOOL8 pldmiBitmapDWordArrayIsSet(PLDM_U32 Bitmap[], PLDM_U32 Bit)
{
    return oobiBitmapDWordArrayIsSet(Bitmap, Bit);
}

/**
 * @brief     pldmiMemcpy() Performs memcpy.
 *
 * @param[in] PtrDst is the destination address
 * @param[in] PtrSrc is the source address
 * @param[in] Size   Number of bytes need to be copied from PtrSrc to PtrDst.
 *
 * @retval    Pointer of the destination address.
 */
PLDM_INLINE void *pldmiMemcpy(void *PtrDst, const void *PtrSrc, PLDM_U32 Size)
{
    return oobiMemCpy(PtrDst, PtrSrc, Size);
}
/**
 * @brief     pldmiMemset() Performs memset.
 *
 * @param[in] PtrDst Address to memset
 * @param[in] Data   Value to write to each byte
 * @param[in] Size   Byte count
 */
PLDM_INLINE void pldmiMemset(void *PtrDst, char Data, PLDM_U32 Size)
{
   oobiMemSet(PtrDst, Data, Size);
}

/**
 * @brief     pldmiMemcmp() Performs memcmp.
 *
 * @param[in] Str1 Address of first block of memory which needs to be compared
 * @param[in] Str2 Address of second block of memory which needs to be compared with the first one
 * @param[in] Size Byte count
 *
 * @retval    0 if Str1 and Str2 are equal, > 0 if Str1 > Str2, < 0 if Str1< Str2
 */
PLDM_INLINE PLDM_S8 pldmiMemcmp(const void *Str1, const void *Str2, PLDM_U32 Size)
{
    return (PLDM_S8) oobiMemCmp(Str1, Str2, Size);
}

/**
 * @brief     pldmiGenCrc32Seed() will generate a 32-bit CRC byte for the given buffer.  The
 *            "standard" polynomial id used (whatever that is!!). The starting CRC is passed in.
 *
 * @param[in] Buff Pointer to buffer for which Crc needs to be generated.
 * @param[in] Len  Length of the bugger.
 * @param[in] Crc  The starting Crc that is passed in.
 *
 * @retval    Crc value.
 */
PLDM_INLINE PLDM_U32 pldmiGenCrc32Seed(void *Buff, PLDM_U32 Len, PLDM_U32 Crc)
{
    return (PLDM_U32) oobiGenCrc32Seed(Buff, Len, Crc);
}

/**
 * @brief     pldmiStrncmp performs string comparison of n bytes.
 *
 * @param[in] s1 is the address of string to compare with s2
 * @param[in] s2 is the address of string to compare with s1
 * @param[in] n is number of bytes need to be compared from s1 to s2.
 *
 * @retval    0 - s1 and s2 are equal.
 *            1 - The stopping character in s1 was less than the stopping character in s2 .
 *           -1 - The stopping character in s1 was greater than the stopping character in s2
 */
PLDM_INLINE PLDM_S32 pldmiStrncmp(const char *s1, const char *s2, PLDM_U32 n)
{
    return (PLDM_S32) oobiStrnCmp(s1, s2, n);
}

/**
 * @brief      pldmiDumpMemoryBytes() dumps given memory block.
 *
 * @details    This API routine dumps memory bytes in hex format. Address
 *             display for each line will be relative offset from start of dump.
 *
 * @param[in]  Addr parameter is a pointer to memory address to dump.
 * @param[in]  CountBytesToDump parameter holds value of number of bytes to dump.
 *
 * @retval     None
 *
 */
PLDM_INLINE void pldmiDumpMemoryBytes(void *Addr, PLDM_U32 CountBytesToDump)
{
    oobiDumpMemoryBytes(Addr, CountBytesToDump);
}

/**
 * @brief      pldmiHex32MemoryDump() Dumps given memory block in 32 byte words.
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
PLDM_INLINE void pldmiHex32MemoryDump(void *Addr, PLDM_U32 CountBytesToDump)
{
    oobiHex32MemoryDump(Addr, CountBytesToDump);
}

/**
 * @brief       pldmiTimerStart() function is used to start
 *              a timer.
 *
 * @param[in]   FPtrTimerFunc is function pointer of type @ref PLDM_TIMER_FUNC and
 *              will be called on the timer expiration.
 * @param[in]   TimerFuncArg is user-supplied argument and will be passed in the
 *              timer callback function.
 * @param[in]   TimerFlags defined as @ref PLDM_TIMER_FLAGS
 * @param[in]   TimeBase defined as @ref PLDM_TIME_TIMEBASE
 * @param[in]   PtrTimeBaseUnits is the requested interval of the timer in units of TimeBase.
 * @param[out]  PtrTimeBaseUnits is actual interval (in units of TimeBase) of the timer
 *              that is created if return status is PLDM_STATUS_OK.
 *              PtrTimeBaseUnits is minimum timer-interval supported by firmware if
 *              return status is PLDM_STATUS_TIMER_TIMEBASE_NOT_SUPPORTED.
 * @param[in]   PtrTimerId is unique identifier of a timer that needs to be re-started.
 *              This field is valid if  @ref PLDM_TIMER_FLAGS.PldmTimerStartOps = @ref PLDM_TIMER_RESTART_TIMER.
 * @param[out]  PtrTimerId is unique identifier of a timer that is created. This field is
 *              valid only if return status is PLDM_STATUS_OK.
 *
 * @note        In case PtrTimeBaseUnits is not the multiple of timer-interval(s)
 *              that are supported by a firmware, then it should take the floor
 *              value of PtrTimeBaseUnits (|_*PtrTimeBaseUnits_|) as timer-interval.
 *              In case PtrTimeBaseUnits is less than the minimum timer-interval
 *              supported by firmware, then it should failed the operation with
 *              the return status PLDM_STATUS_TIMER_TIMEBASE_NOT_SUPPORTED.
 *
 * @retval      PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval      PLDM_STATUS_TIMER_CREATION_FAILED (@ref PLDM_STATUS)
 * @retval      PLDM_STATUS_TIMER_TYPE_NOT_SUPPORTED (@ref PLDM_STATUS)
 * @retval      PLDM_STATUS_TIMER_TIMEBASE_NOT_SUPPORTED (@ref PLDM_STATUS)
 * @retval      PLDM_STATUS_TIMER_ID_NOT_FOUND (@ref PLDM_STATUS)
 */
PLDM_INLINE PLDM_STATUS pldmiTimerStart (PLDM_TIMER_FUNC FPtrTimerFunc,
                       PLDM_U32 TimerFuncArg, PLDM_TIMER_FLAGS TimerFlags, PLDM_TIME_TIMEBASE TimeBase,
                       PLDM_U32 *PtrTimeBaseUnits, PTR_PLDM_TIMER_ID PtrTimerId)
{
    OOB_TIMER_FLAGS oobTimerFlags;

    oobTimerFlags.OobTimerType = (OOB_TIMER_TYPE) TimerFlags.PldmTimerType;
    oobTimerFlags.OobTimerStartOps = (OOB_TIMER_START_OPERATIONS)TimerFlags.PldmTimerStartOps;

    return (PLDM_STATUS) oobiTimerStart((FPTR_OOB_TIMER_FUNC) FPtrTimerFunc,
        TimerFuncArg, oobTimerFlags, (OOB_TIME_TIMEBASE) TimeBase,
        PtrTimeBaseUnits, PtrTimerId);
}

/**
 * @brief       pldmiTimerStop()function is used to stop and deallocate (as applicable) an timer.
 *
 * @param[in]   TimerId is the timer ID that identifies the timer that needs to be stopped
 * @param[in]   NeedToBeDeallocated tells whether the timer need to be deallocated or not.
 * @retval      PLDM_STATUS_OK (@ref PLDM_STATUS) - Timer stopped successfully
 *              but not deallocated.
 * @retval      PLDM_STATUS_TIMER_DEALLOCATED (@ref PLDM_STATUS) - Timer is stopped
 *              and deallocated successfully.
 * @retval      PLDM_STATUS_TIMER_ID_NOT_FOUND (@ref PLDM_STATUS)
 *
 * @note        If a firmware doesn't have separate timer-operations for "only stop" and "deallocate",
 *              then it should stop and deallocate even if  NeedToBeDeallocated = 0; and return
 *              @ref PLDM_STATUS_TIMER_DEALLOCATED.
 */
PLDM_INLINE PLDM_STATUS pldmiTimerStop (PLDM_TIMER_ID TimerId, PLDM_BOOL8 NeedToBeDeallocated)
{
    return (PLDM_STATUS) oobiTimerStop(TimerId, NeedToBeDeallocated);
}

/**
 * @brief       pldmiTimerIsActive() is an API for the PLDM Applications to check if
 *              a timer ID is active.
 * @param[in]   TimerId is the timer ID that identifies the timer that needs to be checked
 *
 * @retval      TRUE    Timer Id is active
 * @retval      FALSE   Timer Id is not active
 */
PLDM_INLINE PLDM_BOOL8 pldmiTimerIsActive(PLDM_TIMER_ID TimerId)
{
    return oobiTimerIsActive(TimerId);
}

/**
 * @brief     pldmScheduleTask() is an API for the PLDM Applications to schedule a task.
 *
 * @param[in] FPtrTaskFunc is a function pointer of type @ref PLDM_TASK_FUNC.
 *            FPtrTaskFunc is function that needs to be scheduled.
 * @param[in] TaskFuncArg1 is user-supplied argument and will be passed in the callback
 *            function (FPtrTaskFunc).
 */
PLDM_INLINE void pldmiScheduleTask (PLDM_TASK_FUNC FPtrTaskFunc, PLDM_U32 TaskFuncArg1)
{
    oobiScheduleTask(FPtrTaskFunc, TaskFuncArg1);
}

/**
 * @brief       pldmiMemAllocAlign() function is used to allocate a block
 *              of memory aligned on the given boundary(Align).
 *
 * @param[in]   MemSize specifies the size in Bytes of the memory needs to be allocated.
 * @param[in]   PtrMemAlign specifies the align requirement in Bytes.
 * @param[out]  PtrMemAlign specifies the minimum supported alignment in Bytes in case
 *              it returns PLDM_STATUS_MEM_ALIGNMENT_NOT_SUPPORTED.
 *              PtrMemAlign specifies the alignment in Bytes of the allocated memory
 *              block in case it returns PLDM_STATUS_OK.
 * @param[in]   MemAttr specifies the speed and type of the memory needed using
 *              @ref PLDM_MEM_ATTRIBUTE.
 * @param[out]  MemAddr is the base address of the allocated memory block. This field is
 *              valid only if return status is PLDM_STATUS_OK.
 *
 * @retval      PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval      PLDM_STATUS_MEM_ALLOC_FAILED (@ref PLDM_STATUS)
 * @retval      PLDM_STATUS_MEM_ATTR_SPEED_FAST_NOT_AVAILABLE (@ref PLDM_STATUS)
 * @retval      PLDM_STATUS_MEM_ATTR_SPEED_SLOW_NOT_AVAILABLE (@ref PLDM_STATUS)
 * @retval      PLDM_STATUS_MEM_ALIGNMENT_NOT_SUPPORTED (@ref PLDM_STATUS)
 *
 * @note        If requested alignment is less than the minimum supported alignment,
 *              then this function shall allocate memory with an alignment that is multiple of
 *              requested alignment.
 *
 */
PLDM_INLINE PLDM_STATUS pldmiMemAllocAlign (PLDM_U32 MemSize, PLDM_U32 * PtrMemAlign, PLDM_MEM_ATTRIBUTE MemAttr,
                                             void ** MemAddr)
{
    return (PLDM_STATUS) oobiMemAllocAlign(MemSize, (OOB_MEM_ATTRIBUTE_ALIGN *)PtrMemAlign, (OOB_MEM_ATTRIBUTE_SPEED) MemAttr,
                                             MemAddr);
}

/**
 * @brief       pldmiMemFree() is an API for the PLDM Applications to free a previously
 *              allocated memory block.
 *
 * @param[in]   PtrMem is the pointer of the memory that needs to be freed.
 */
PLDM_INLINE void pldmiMemFree (void *PtrMem)
{
    oobiMemFree (PtrMem);
}

/**
 * @brief    pldmiAssertFailed() Function will be called when an assertion fails.
 *           It will print FaultId and halt the system.
 * @param[in] FaultId        (@ref PLDM_FAULT_ID) is the unique identifier of the
 *                           fault that triggers the assertion.
 * @param[in] SubModule      BitMap containing details of submodules which needs to dump data
 * @param[in] FaultArg       contains a pointer to fault specific data which can be
                             used for further debugging.
 * @return    None
 */
PLDM_INLINE void pldmiAssertFailed(PLDM_U32 FaultId, PLDM_U32 SubModule, void* FaultArg)
{
    oobiAssertFailed((OOB_FAULT_ID)FaultId, SubModule, FaultArg);
}

/**
 * @brief     pldmiNvramInfoSet Set the NVRAM information in Static Section for PLDM Update Module
 *
 * @param[in] PtrData   is the data address
 * @param[in] Offset    in the NVRAM OOB Lib Structure
 * @param[in] Size      Number of bytes need to be copied from PtrData
 *
 * @retval    PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval    PLDM_STATUS_ERROR (@ref PLDM_STATUS)
 */
PLDM_INLINE PLDM_STATUS pldmiNvramInfoSet(void *PtrData, PLDM_U32 Offset, PLDM_U32 Size)
{
    return (PLDM_STATUS)oobiNvramInfoSet(PtrData, Offset, Size);
}

/**
 * @brief     pldmiNvramInfoGet Get the NVRAM information in Static Section for PLDM Update Module
 *
 * @param[in] PtrData   is the data address
 * @param[in] Offset    in the NVRAM OOB Lib Structure
 * @param[in] Size      Number of bytes need to be read from Offset to PtrData
 *
 * @retval    PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval    pldm_STATUS_ERROR (@ref PLDM_STATUS)
 */
PLDM_INLINE PLDM_STATUS pldmiNvramInfoGet(void *PtrData, PLDM_U32 Offset, PLDM_U32 Size)
{
    return (PLDM_STATUS)oobiNvramInfoGet(PtrData, Offset, Size);
}

/**
 * @brief      pldmiDumpMemoryWords() Dumps given memory block in 32 byte words.
 *
 * @details    This API routine dumps memory bytes in hex 32 format. Address
 *             display for each line will be relative offset from start of dump.
 *
 * @param[in]  Addr                  Parameter is a pointer to memory address to dump.
 * @param[in]  CountBytesToDump      Parameter holds value of number of bytes to dump.
 * @param[in]  FilterLevel (OOB_DEBUG_FILTER)provide the filter level to allow the
 *             platform to control the print frequency/density.
 *
 */
PLDM_INLINE void pldmiDumpMemoryWords(void *Addr, PLDM_U32 CountBytesToDump, PLDM_DEBUG_FILTER FilterLevel)
{
    oobiMemoryDumpWords(Addr, CountBytesToDump, (OOB_DEBUG_FILTER)FilterLevel);
}

/**
 * @brief      pldmiUUIDGet() is an API for PLDM Applications to get the UUID.
 *             This information is used by different Applications of PLDM layer.
 *
 * @param[out] PtrUUID is a pointer to @ref PLDM_UUID structure
 *             which will hold the UUID information
 *
 * @retval     PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval     PLDM_STATUS_ERROR (@ref PLDM_STATUS)
 */
PLDM_INLINE PLDM_STATUS pldmiUUIDGet(PTR_PLDM_UUID PtrUUID)
{
    return (PLDM_STATUS)oobiUUIDGet((PTR_OOB_UUID)PtrUUID);
}

/**
 * @brief      pldmiTimestamp104Get() is an API for PLDM Applications to get the timestamp104.
 *             This information is used by different Applications of PLDM layer.
 *
 * @param[out] PtrUTCTime is a pointer to @ref PLDM_UTC_TIME structure
 *             which will hold the timestamp104 information
 */
PLDM_INLINE void pldmiTimestamp104Get(PTR_PLDM_UTC_TIME PtrUTCTime)
{
    oobiTimestamp104Get((PTR_OOB_UTC_TIME)PtrUTCTime);
}

/**
 * @brief      pldmiStrncpy function performs string copy up to 'Num' characters
 *             from 'source' to 'destination' string.
 *
 * @param[out] PtrDst is address of the destination string
 * @param[in]  PtrSrc is address of the source string
 * @param[in]  Num is number of characters to be copied from source to destination string.
 *
 * @return     Address of the destination string
 */
PLDM_INLINE char *pldmiStrncpy(char *PtrDst, const char *PtrSrc, PLDM_U32 Num)
{
    return oobiStrncpy(PtrDst, PtrSrc, Num);
}

/**
 * @brief     pldmiStrlen function returns the length of the given string.
 *
 * @param[in] PtrStr is address of the string
 *
 * @return    Length of the given string
 */
PLDM_INLINE PLDM_S32 pldmiStrlen(const char *PtrStr)
{
    return (PLDM_S32)oobiStrLen(PtrStr);
}

/*******************************************************************************
 * Public function prototypes from associated C files                          *
 *******************************************************************************
 */

/**
 * @brief      pldmiMsgFrameGet() is an API for the PLDM Applications
 *             to get a PLDM message frame that PLDM Application will use
 *             to prepare the PLDM request or response message.
 * @details    PLDM base module will maintain a common list of PLDM message
 *             frames to be used by PLDM applications. PLDM base module will
 *             allocate these message frames during the initialization phase
 *             of the module (at SOD time).
 * @note       This approach help to achieve PLDM request-to-response time (from
 *             the end of the reception of the PLDM request to the beginning of
 *             the transmission of the response) requirement by eliminating the
 *             uncertainties of run-time memory availability.
 *
 * @param[in]  PldmMsgType (@ref PLDM_MSG_TYPE) identifies the PLDM application
 *             that is requesting for a PLDM message frame.
 * @param[in]  PldmMsgFrameType tells whether the PLDM Application will use the message
 *             frame for request/response/error message.
 * @param[out] PtrPldmMsgFrame is the pointer to the allocated message frame. This is
 *             valid only for PLDM_STATUS_OK.
 * @param[out] PldmMsgFrameSize is size of the allocated message frame in bytes.
 *             This is valid only for PLDM_STATUS_OK.
 * @retval     PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval     PLDM_STATUS_INVALID_MSG_TYPE (@ref PLDM_STATUS)
 * @retval     PLDM_STATUS_MSG_FRAME_NOT_AVAIABLE (@ref PLDM_STATUS)
 */
PLDM_STATUS pldmiMsgFrameGet(PLDM_MSG_TYPE PldmMsgType, PLDM_MSG_FRAME_TYPE PldmMsgFrameType,
                                 void **PtrPldmMsgFrame, PLDM_U32 *PldmMsgFrameSize);

/**
 * @brief      pldmiMsgFrameFree() is an API for the PLDM Applications
 *             to free a allocated PLDM message frame.
 * @param[in]  PldmMsgType (@ref PLDM_MSG_TYPE) identifies the PLDM application
 *             that is freeing  the PLDM message frame.
 * @param[in]  PldmMsgFrameType tells whether the PLDM Application will use the message
 *             frame for request/response/error message.
 * @param[in]  PtrPldmMsgFrame is the pointer of the message frame that need to
 *             be freed.
 * @retval     PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval     PLDM_STATUS_INVALID_MSG_TYPE (@ref PLDM_STATUS)
 * @retval     PLDM_STATUS_MSG_FRAME_ALREADY_FREED (@ref PLDM_STATUS)
 */
PLDM_STATUS pldmiMsgFrameFree(PLDM_MSG_TYPE PldmMsgType, PLDM_MSG_FRAME_TYPE PldmMsgFrameType,
                                   void* PtrPldmMsgFrame);

#endif //_PLDM_UTILS_H
