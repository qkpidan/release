/**
 * @file oobUtilsiApi.h
 *
 * @brief     Interfaces Between OOB Utilities Module and OOB Applications
 *
 * @details   This file defines the API and data structures between OOB Utilities Module
 *            and OOB Application module.
 *
 * @copyright Copyright 2019-2024 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _OOB_UTILS_API_H
#define _OOB_UTILS_API_H

/**
 * @defgroup utilsiApi Interfaces between OOB Utilities and OOB Modules
 * @brief    Definitions for APIs and Data Structures between OOB Utilities and OOB Modules.
 *           This chapter mainly describes initialization related routines of the OOB Utilities
 *           Modules.
 * @{
 **/

/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */

#include "oobUtilsiTypes.h"
#include "oobUtilsiDefs.h"
#include "oobUtilsiFault.h"
#include "oobUtilsiFwApi.h"

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

/**
 * @brief OOBOFFSETOF() Given a  data structure type and a field name within the data structure,
 *                      return the offset of the field from the beginning of the data structure.
 *
 * @param type          The data structure type containing the "field".
 * @param field         The field name within the data structure "type".
 */
#define OOBOFFSETOF(type, field) ((OOB_U32)&((type *)0)->field)

/**
 * @brief Find maximum of two unsigned integers.
 *
 * @param  a         Parameter is a first unsigned integer
 * @param  b         Parameter is a second unsigned integer
 *
 */
#define OOB_MAX(a, b) ( ((a) > (b)) ? (a) : (b) )

/**
 * @brief Find minimum of two unsigned integers.
 *
 * @param[in]  a         Parameter is a first unsigned integer
 * @param[in]  b         Parameter is a second unsigned integer
 *
 */
#define OOB_MIN(a, b) ( ((a) < (b)) ? (a) : (b) )

/**
 * @brief oobLinkedListNextObject() Given a list pointer, return the address of the first/next node's
                                    containing structure
 *
 * @param LIST                      The pointer to the list itself
 * @param STRUCT_TYPE               The data structure type containing the node entry
 * @param NODE_NAME                 The field name within STRUCT_TYPE of this node
 */
#define oobLinkedListNextObject(LIST, STRUCT_TYPE, NODE_NAME)     ((STRUCT_TYPE *)((OOB_U32)(LIST)->Next - OOBOFFSETOF(STRUCT_TYPE, NODE_NAME)))

/** Number of bits in a byte. */
#define OOB_BITS_IN_BYTE   (8U)
/** Number of bits in a word. */
#define OOB_BITS_IN_WORD   (16U)
/** Number of bits in a Dword. */
#define OOB_BITS_IN_DWORD  (32U)
/** Number of bytes in DWORD */
#define OOB_BYTES_IN_DWORD  (4)
/** Number of bytes in WORD */
#define OOB_BYTES_IN_WORD   (2)
/** Value of log(32U) */
#define POW_OF_TWO_OOB_BITS_IN_DWORD 5


/*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */

#pragma pack(1)

/**
 * @brief OOB_LINKED_LIST_NODE defines a structure to represent a linked list node-entry.
 */
typedef struct _OOB_LINKED_LIST_NODE
{
    struct _OOB_LINKED_LIST_NODE    *Next;   /**< Pointer to link next node in the linked list.*/
    struct _OOB_LINKED_LIST_NODE    *Prev;   /**< Pointer to link previous node in the linked list.*/
} OOB_LINKED_LIST_NODE, *PTR_OOB_LINKED_LIST_NODE;

/*******************************************************************************
 * Inline functions                                                            *
 *******************************************************************************
 */

/**
 * @brief     oobLinkedListSetup() Setup a new linked list.
 *
 * @param[in] List                 Pointer to the "root" node of the list
 * @return                         None
 */
OOB_INLINE void oobLinkedListSetup(OOB_LINKED_LIST_NODE *List)
{
    List->Next = List;
    List->Prev = List;
}

/**
 * @brief     oobLinkedListIsEmpty() Check for empty list.
 *
 * @param[in] List                   List which needs to be checked
 *
 * @retval    0                      If list is not empty
 * @retval    1                      If list is empty
 *
 */
OOB_INLINE OOB_BOOL8 oobLinkedListIsEmpty(OOB_LINKED_LIST_NODE *List)
{
    return ((List->Next == List) && (List->Prev == List));
}

/**
 * @brief     oobLinkedListAppend()  Add new linked node at the end of a list.
 *
 * @param[in] Node                   Node which needs to be added
 * @param[in] List                   List to which the node would be appended
 *
 * @return                           None
 */
OOB_INLINE void oobLinkedListAppend(OOB_LINKED_LIST_NODE *Node, OOB_LINKED_LIST_NODE *List)
{
    Node->Next = List;
    Node->Prev = List->Prev;
    List->Prev->Next = Node;
    List->Prev = Node;
}

/**
 * @brief     oobLinkedListRemove() Remove an existing nodes from the list
 *
 * @param[in] Node                  The node which needs to be removed. Since, this nodes is a doubly
 *                                  linked list node, we do not need a pointer to the list itself.
 *
 * @return                          None
 */
OOB_INLINE void oobLinkedListRemove(OOB_LINKED_LIST_NODE *Node)
{
    Node->Prev->Next = Node->Next;
    Node->Next->Prev = Node->Prev;
}

/**
 * @brief oobLinkedListDetach() Remove an existing nodes from the list and initialize the node
 *
 * @param Node                  The node which needs to be removed. Since, this nodes is a doubly linked list node,
 *                              we do not need a pointer to the list itself.
 * @return                      None
 */
OOB_INLINE  void oobLinkedListDetach(OOB_LINKED_LIST_NODE *Node)
{
    oobLinkedListRemove(Node);
    oobLinkedListSetup(Node);
}

/**
 * @brief      oobiMax() is an inline function to find maximum of two unsigned integers.
 *
 * @details              This routine finds out maximum of two unsigned integers.
 *
 * @param[in]  a         Parameter is a first unsigned integer
 * @param[in]  b         Parameter is a second unsigned integer
 *
 * @retval               Maximum of two unsigned integers.
 *
 */
OOB_INLINE OOB_U32 oobiMax(OOB_U32 a, OOB_U32 b)
{
    return ( ((a) > (b)) ? (a) : (b) );
}

/**
 * @brief      oobiMin() is an inline function to find minimum of two unsigned integers.
 *
 * @details              This routine finds out minimum of two unsigned integers.
 *
 * @param[in]  a         Parameter is a first unsigned integer
 * @param[in]  b         Parameter is a second unsigned integer
 *
 * @retval               Minimum of two unsigned integers.
 *
 */
OOB_INLINE OOB_U32 oobiMin(OOB_U32 a, OOB_U32 b)
{
    return ( ((a) < (b)) ? (a) : (b) );
}

/**
 * @brief      oobiBitmapDWordArrayBitSet() is an inline function which is used to
 *                                          set the specified bit in the bitmap array.
 *
 * @details                                 This function is used to set the specified bit in
 *                                          the bitmap array.
 *
 * @param[in]  Bitmap                       Parameter is a pointer to Dword bitmap array
 * @param[in]  Bit                          Parameter is a bit number to set
 *
 * @retval     None
 *
 */
OOB_INLINE void oobiBitmapDWordArrayBitSet(OOB_U32 Bitmap[], OOB_U32 Bit)
{
    Bitmap[Bit >> POW_OF_TWO_OOB_BITS_IN_DWORD] |= 1<<(Bit% OOB_BITS_IN_DWORD);
}

/**
 * @brief      oobiBitmapDWordArrayBitClear() is an inline function which is used to clear
 *                                            the specified bit in the bitmap array.
 *
 * @details                                   This function is used to clear the specified bit in
 *                                            the bitmap array.
 *
 * @param[in]  Bitmap                         Parameter is a pointer to Dword bitmap array
 * @param[in]  Bit                            Parameter is a bit number to clear
 *
 * @retval     None
 *
 */
OOB_INLINE void oobiBitmapDWordArrayBitClear(OOB_U32 Bitmap[], OOB_U32 Bit)
{
    Bitmap[Bit >> POW_OF_TWO_OOB_BITS_IN_DWORD] &= ~(1<<(Bit % OOB_BITS_IN_DWORD));
}

/**
 * @brief      oobiBitmapDWordArrayIsSet() is an inline function which is used to check whether
                                           the specified bit is set or unset in the bitmap array.
 *
 * @details                                This function is used to check whether the specified bit
 *                                         is set or unset in the bitmap array.
 *
 * @param[in]  Bitmap                      Parameter is a pointer to Dword bitmap array
 * @param[in]  Bit                         Parameter is a bit number to check
 *
 * @retval     TRUE  (if bit is set)
 * @retval     FALSE (if bit is unset)
 *
 */
OOB_INLINE OOB_BOOL8 oobiBitmapDWordArrayIsSet(OOB_U32 Bitmap[], OOB_U32 Bit)
{
    return Bitmap[Bit >> POW_OF_TWO_OOB_BITS_IN_DWORD] >> (Bit % OOB_BITS_IN_DWORD) & 0x01;
}

/*******************************************************************************
 * Public function prototypes from associated C files                          *
 *******************************************************************************
 */

/**
 * @brief       oobiTimerStart() function is used to start a timer.
 *
 * @param[in]   FPtrTimerFunc is function pointer of type @ref FPTR_OOB_TIMER_FUNC and
 *              will be called on the timer expiration.
 * @param[in]   TimerFuncArg is user-supplied argument and will be passed in the
 *              timer callback function.
 * @param[in]   TimerFlags defined as @ref OOB_TIMER_FLAGS
 * @param[in]   TimeBase defined as @ref OOB_TIME_TIMEBASE
 * @param[in]   PtrTimeBaseUnits is the requested interval of the timer in units of TimeBase.
 * @param[out]  PtrTimeBaseUnits is actual interval (in units of TimeBase) of the timer
 *              that is created if return status is OOB_STATUS_OK.
 *              PtrTimeBaseUnits is minimum timer-interval supported by firmware if
 *              return status is OOB_STATUS_TIMER_TIMEBASE_NOT_SUPPORTED.
 * @param[in]   PtrTimerId is unique identifier of a timer that needs to be re-started.
 *              This field is valid if  @ref OOB_TIMER_FLAGS.OobTimerStartOps = @ref OOB_TIMER_RESTART_TIMER.
 * @param[out]  PtrTimerId is unique identifier of a timer that is created. This field is
 *              valid only if return status is OOB_STATUS_OK.
 *
 * @note        In case PtrTimeBaseUnits is not the multiple of timer-interval(s)
 *              that are supported by a firmware, then it should take the floor
 *              value of PtrTimeBaseUnits (|_*PtrTimeBaseUnits_|) as timer-interval.
 *              In case PtrTimeBaseUnits is less than the minimum timer-interval
 *              supported by firmware, then it should fail the operation with
 *              the return status OOB_STATUS_TIMER_TIMEBASE_NOT_SUPPORTED.
 *
 * @retval      OOB_STATUS_OK (@ref OOB_STATUS)
 * @retval      OOB_STATUS_TIMER_CREATION_FAILED (@ref OOB_STATUS)
 * @retval      OOB_STATUS_TIMER_TYPE_NOT_SUPPORTED (@ref OOB_STATUS)
 * @retval      OOB_STATUS_TIMER_TIMEBASE_NOT_SUPPORTED (@ref OOB_STATUS)
 * @retval      OOB_STATUS_TIMER_ID_NOT_FOUND (@ref OOB_STATUS)
 */
OOB_STATUS oobiTimerStart(FPTR_OOB_TIMER_FUNC FPtrTimerFunc,
                                OOB_U32 TimerFuncArg, OOB_TIMER_FLAGS TimerFlags, OOB_TIME_TIMEBASE TimeBase,
                                OOB_U32 *PtrTimeBaseUnits, PTR_OOB_TIMER_ID PtrTimerId);


/**
 * @brief       oobiTimerStop()                Function is used stop a timer.
 *
 * @param[in]   TimerId is the timer ID that identifies the timer that needs to be stopped
 * @param[in]   NeedToBeDeallocated tells whether the timer need to be deallocated or not.
 * @retval      OOB_STATUS_OK (@ref OOB_STATUS) - Timer stopped successfully
 *              but not deallocated.
 * @retval      OOB_STATUS_TIMER_DEALLOCATED (@ref OOB_STATUS) - Timer is stopped
 *              and deallocated successfully.
 * @retval      OOB_STATUS_TIMER_ID_NOT_FOUND (@ref OOB_STATUS)
 *
 * @note        If a firmware doesn't have separate timer-operations for "only stop" and "deallocate",
 *              then it should stop and deallocate even if  NeedToBeDeallocated = 0; and return
 *              @ref OOB_STATUS_TIMER_DEALLOCATED.
 */
OOB_STATUS oobiTimerStop(OOB_TIMER_ID TimerId, OOB_BOOL8 NeedToBeDeallocated);

/**
 * @brief       oobiTimerIsActive() is used to check if a timer ID is active.
 *
 * @param[in]   TimerId             is the timer ID that identifies the timer that needs to be checked
 *
 * @retval      TRUE                Timer Id is active
 * @retval      FALSE               Timer Id is not active
 */
OOB_BOOL8 oobiTimerIsActive(OOB_TIMER_ID TimerId);

/**
 * @brief       mctpiCurTimeGet() is used to get the current time in seconds
 *
 * @return      Current Timestamp in seconds
 */
OOB_U32 oobiCurTimeGet(void);

/**
 * @brief     oobUtilsScheduleTask() is an API for the OOB Applications to schedule a task.
 *
 * @param[in] FPtrTaskFunc           is a function pointer of type @ref FPTR_OOB_TASK_FUNC.
 *            FPtrTaskFunc           is function that needs to be scheduled.
 *
 * @param[in] TaskFuncArg            is user-supplied argument and will be passed in the callback
 *                                   function (FPtrTaskFunc).
 * @return                           None
 */
void oobiScheduleTask(FPTR_OOB_TASK_FUNC FPtrTaskFunc, OOB_U32 TaskFuncArg);

/** Memory Utilities */

/**
 * @brief       oobiMemAllocAlign() is used to allocate a block
 *              of memory aligned on the given boundary(Align).
 *
 * @param[in]   MemSize specifies the size in Bytes of the memory needs to be allocated.
 *
 * @param[in]   PtrMemAlign specifies the align requirement in Bytes.
 *
 * @param[out]  PtrMemAlign specifies the minimum supported alignment in Bytes in case
 *              it returns OOB_STATUS_MEM_ALIGNMENT_NOT_SUPPORTED.
 *              PtrMemAlign specifies the alignment in Bytes of the allocated memory
 *              block in case it returns OOB_STATUS_OK.
 *
 * @param[in]   MemAttr specifies the speed and type of the memory needed using
 *              @ref OOB_MEM_ATTRIBUTE_SPEED.
 *
 * @param[out]  MemAddr is the base address of the allocated memory block. This field is
 *              valid only if return status is OOB_STATUS_OK.
 *
 * @retval      OOB_STATUS_OK (@ref OOB_STATUS)
 * @retval      OOB_STATUS_MEM_ALLOC_FAILED (@ref OOB_STATUS)
 * @retval      OOB_STATUS_MEM_ALIGNMENT_NOT_SUPPORTED (@ref OOB_STATUS)
 *
 */
OOB_STATUS oobiMemAllocAlign(OOB_U32 MemSize, OOB_MEM_ATTRIBUTE_ALIGN *PtrMemAlign, OOB_MEM_ATTRIBUTE_SPEED MemAttr, void **MemAddr);

/**
 * @brief       oobiMemFree() Function for the OOB Applications to free a previously
 *                            allocated memory block.
 *
 * @param[in]   PtrMem        is the pointer of the memory that needs to be freed.
 * @return                    None
 */
void oobiMemFree(void *PtrMem);

/**
 * @brief     oobiMemcpy() Performs memcpy.
 *
 * @param[in] PtrDst       is the destination address
 *
 * @param[in] PtrSrc       is the source address
 *
 * @param[in] Size         Number of bytes need to be copied from PtrSrc to PtrDst.
 *
 * @return                 Pointer of the destination address.
 */
void* oobiMemCpy(void *PtrDst, const void *PtrSrc, OOB_U32 Size);

/**
 * @brief     OobiMemSet()   Performs memset.
 *
 * @param[in] PtrDst         Address to memset
 * @param[in] Data           Value to write to each byte
 * @param[in] Size           Byte count
 * @return                   None
 */
void oobiMemSet(void *PtrDst, char Data, OOB_U32 Size);

/**
 * @brief     oobiMemCmp() Performs memory comparison.
 *
 * @param[in] PtrS1         Address of first block of memory which needs to be compared
 * @param[in] PtrS2         Address of second block of memory which needs to be compared with the first one
 * @param[in] Size         Byte count
 *
 * @retval                 0 if PtrS1 and PtrS2 are equal, > 0 if PtrS1 > PtrS2, < 0 if PtrS1< PtrS2
 */
OOB_S8 oobiMemCmp(const void* PtrS1, const void* PtrS2, OOB_U32 Size);

/**
 * @brief       oobiGenCrc32Seed() will generate a 32-bit CRC byte for the given buffer.
 *                                 The starting CRC is passed in.
 *
 * @param[in]   Buff               Pointer to buffer for which Crc needs to be generated.
 * @param[in]   Len                Length of the buffer.
 * @param[in]   Crc                The starting Crc that is passed in.
 *
 * @retval                         Crc value.
 */
OOB_U32 oobiGenCrc32Seed(void *Buff, OOB_U32 Len, OOB_U32 Crc);

/**
 * @brief       oobiStrncmp() Performs string comparison of Num bytes.
 *
 * @param[in]   PtrS1         is the address of string to compare with PtrS2.
 * @param[in]   PtrS2         is the address of string to compare with PtrS1
 * @param[in]   Num           is number of bytes need to be compared from PtrS1 to PtrS2.
 *
 * @retval      0             PtrS1 and PtrS2 are equal.
 *              1             The stopping character in PtrS1 was less than the stopping character in PtrS2.
 *             -1             The stopping character in PtrS1 was greater than the stopping character in PtrS2.
 */
OOB_S32 oobiStrnCmp(const char *PtrS1, const char *PtrS2, OOB_U32 Num);

/**
 * @brief       oobiStrLen() Performs string length operation.
 *
 * @param[in]   PtrS1         is the address of string for which length need to be calculated.
 *
 * @retval      Length of string
 */
OOB_S32 oobiStrLen(const char *PtrS1);

/**
 * @brief      oobiDumpMemoryBytes() Dumps given memory block.
 *
 * @details                          This API routine dumps memory bytes in hex format. Address
 *                                   display for each line will be relative offset from start of dump.
 *
 * @param[in]  Addr                  Parameter is a pointer to memory address to dump.
 * @param[in]  CountBytesToDump      Parameter holds value of number of bytes to dump.
 *
 * @return     None
 *
 */
void oobiDumpMemoryBytes(void *Addr, OOB_U32 CountBytesToDump);

/**
 * @brief      oobiMemoryDumpWords() Dumps given memory block in DWords.
 *
 * @details                          This API routine dumps memory bytes in hex format. Address
 *                                   display for each line will be relative offset from start of dump.
 *
 * @param[in]  PtrAddr               Parameter is a pointer to memory address to dump.
 * @param[in]  CountBytesToDump      Parameter holds value of number of bytes to dump.
 * @param[in]  FilterLevel (@ref OOB_DEBUG_FILTER)provide the filter level to allow the
 *             platform to control the print frequency/density.
 *
 */
void oobiMemoryDumpWords(void *PtrAddr, OOB_U32 CountBytesToDump, OOB_DEBUG_FILTER FilterLevel);

/**
 * @brief      oobiHex32MemoryDump() dumps given memory block in hex 32.
 *
 * @details    This API routine dumps memory bytes in hex 32 format. Address
 *             display for each line will be relative offset from start of dump.
 *
 * @param[in]  Addr parameter is a pointer to memory address to dump.
 * @param[in]  CountBytesToDump parameter holds value of number of bytes to dump.
 *
 * @retval     None
 *
 */
void oobiHex32MemoryDump(void *Addr, OOB_U32 CountBytesToDump);

/**
 * @brief      oobiRightMostSetBitPosGet get the right most bit position set.
 *
 * @param[in]  Num  unsigned integer in which right most set bit postion is returned
 *
 * @retval     OOB_S32  bit position or -1 if there is no further bits are set
 *
 */
OOB_S32 oobiRightMostSetBitPosGet(OOB_U32 Num);

/**
 * @brief     oobiAssertFailed()  Function will be called when an assertion fails.
 *                               It will print FaultId and halt the system.
 *
 * @param[in] FaultId        (@ref OOB_FAULT_ID) is the unique identifier of the
 *                           fault that triggers the assertion.
 * @param[in] SubModule      BitMap containing details of submodules which needs to dump data
 * @param[in] PtrFaultArg    contains a pointer to fault specific data which can be
                             used for further debugging.
 *
 * @retval                   None
 */
void oobiAssertFailed(OOB_FAULT_ID FaultId, OOB_U32 SubModule, void* PtrFaultArg);


/**
 * @brief     oobiNvramInfoGet Get the NVRAM information for various OOB Modules from the platform firmware
 *
 * @param[out] PtrDst    is the Destination address
 * @param[in]  Offset    in the NVRAM OOB Lib Structure
 * @param[in]  Size      Number of bytes need to be copied from Offset to PtrDst.
 *
 * @retval    OOB_STATUS_OK (@ref OOB_STATUS)
 * @retval    OOB_STATUS_ERROR (@ref OOB_STATUS)
 */
OOB_STATUS oobiNvramInfoGet(void *PtrDst, OOB_U32 Offset, OOB_U32 Size);

/**
 * @brief     oobiNvramInfoSet Set the NVRAM information for various OOB Modules
 *
 * @param[in] PtrData   is the data address
 * @param[in] Offset    in the NVRAM OOB Lib Structure
 * @param[in] Size      Number of bytes need to be copied from PtrData.
 *
 * @retval    OOB_STATUS_OK (@ref OOB_STATUS)
 * @retval    OOB_STATUS_ERROR (@ref OOB_STATUS)
 */
OOB_STATUS oobiNvramInfoSet(void *PtrData, OOB_U32 Offset, OOB_U32 Size);

/**
 * @brief     oobiNvramInfoDynGet Get the NVRAM information for various OOB Modules from the platform firmware
 *
 * @param[out] PtrDst    is the Destination address
 * @param[in]  SectionType @ref OOB_NVRAM_DYN_SECTION_TYPE
 * @param[in]  Offset    in the NVRAM OOB Lib Structure
 * @param[in]  Size      Number of bytes need to be copied from Offset to PtrDst.
 *
 * @retval    OOB_STATUS_OK (@ref OOB_STATUS)
 * @retval    OOB_STATUS_ERROR (@ref OOB_STATUS)
 */
OOB_STATUS oobiNvramInfoDynGet(void *PtrDst, OOB_NVRAM_DYN_SECTION_TYPE SectionType, OOB_U32 Offset, OOB_U32 Size);

/**
 * @brief     oobiNvramInfoDynSet Set the NVRAM information for various OOB Modules
 *
 * @param[in] PtrData   is the data address
 * @param[in] SectionType @ref OOB_NVRAM_DYN_SECTION_TYPE
 * @param[in] Offset    in the NVRAM OOB Lib Structure
 * @param[in] Size      Number of bytes need to be copied from PtrData
 *
 * @retval    OOB_STATUS_OK (@ref OOB_STATUS)
 * @retval    OOB_STATUS_ERROR (@ref OOB_STATUS)
 */
OOB_STATUS oobiNvramInfoDynSet(void *PtrData, OOB_NVRAM_DYN_SECTION_TYPE SectionType, OOB_U32 Offset, OOB_U32 Size);

/**
 * @brief This function provides the random numbers based on the
 *        size provided.
 *
 * @param[out] PtrRandomDataBuff Pointer to copy the randon number data.
 * @param[in] RandomDataSize Number of bytes of randon number data required
 *                 and it should be in multiple of sizeof(OOB_U32).
 *
 * @retval OOB_STATUS_OK if random data are available. (@ref OOB_STATUS)
 * @retval OOB_STATUS_ERROR (@ref OOB_STATUS)
 *
 * @note The caller should pass the valid buffer and the size should be
 *       in multiples of sizeof(OOB_U32).
 */
OOB_STATUS oobiRandomDataGet(POOB_U8 PtrRandomDataBuff, OOB_U32 RandomDataSize);

/**
 * @brief      oobiUUIDGet Get the UUID information for various OOB Modules
 *             from the platform firmware
 *
 * @param[out] PtrUUID is a pointer to @ref OOB_UUID structure
 *             which will hold the UUID information
 *
 * @retval     OOB_STATUS_OK (@ref OOB_STATUS)
 * @retval     OOB_STATUS_ERROR (@ref OOB_STATUS)
 */
OOB_STATUS oobiUUIDGet(PTR_OOB_UUID PtrUUID);

/**
 * @brief      oobiTimestamp104Get Get the timestamp104 information for
 *             various OOB Modules from the platform firmware
 *
 * @param[out] PtrUTCTime is a pointer to @ref OOB_UTC_TIME structure
 *             which will hold the timestamp104 information
 */
void oobiTimestamp104Get(PTR_OOB_UTC_TIME PtrUTCTime);

/**
 * @brief       oobiStrncpy Performs string copy up to 'Num' characters
 *              from 'source' to 'destination' string
 *
 * @param[out]  PtrDst is address of the destination string
 * @param[in]   PtrSrc is address of the source string
 * @param[in]   Num is number of characters to be copied from source to destination string.
 *
 * @return      Address of the destination string
 *
 * @note        This function always return the address of the destination string
 *              irrespective of any validations. If the destination address passed
 *              by the caller is NULL, then the return address of this function
 *              will also be NULL.
 */
char *oobiStrncpy(char *PtrDst, const char *PtrSrc, OOB_U32 Num);

/*******************************************************************************
 * Externally referenced global variables                                      *
 *******************************************************************************
 */

/**
* @brief  oobiPrint is used for print and formatting.
* @note   OOB Modules will maintain a table of all pre-formatted strings
*         that the module can prints. It will pass in the index of the pre-formatted string
*         to the print-function. Firmware can get the actual string.
          Arguments will be restricted to 4 and all arguments will be
*         of type @ref OOB_U32.
*         If the format specifier is %s, Number of arguments is restricted to 1.
*         For %s the printindex should be ORed with @ref OOB_DBG_PRINT_IDX_STR_BIT.
*/
extern FPTR_OOB_PRINT_FUNC oobiPrint;

#pragma pack()

/** @} utilsiApi*/

#endif //_OOB_UTILS_API_H
