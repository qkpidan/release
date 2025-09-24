
/***************************************************************************
 *                                                                         *
 *  (c) 2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  halEventBuffer.c
 *          Title:  History Buffer module API
 *  Creation Date:  10 July 2024
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -----------------------------------------------------
 *  09/10/24  MG   DCSG01765244: Added enum for event categories
 *  09/03/24  RS   DCSG01773202: Added functions to get info and reset counters.
 *                               Renamed the functions and structures to history buffer
 *  08/05/24  RS   DCSG01760131: Added function prototype to retrieve entries
 *  07/09/24  RS   DCSG01754751: Initial version  to support event buffer
 *
 * Description
 * ------------
 *  This file contains data structures to support the History Buffer Implementation
 *
 *-------------------------------------------------------------------------
 */


#ifndef _HALI_EVENT_BUFFER_H
#define _HALI_EVENT_BUFFER_H

/** @addtogroup haliHistoryBuffer Data Structures and Definitions
 *
 * Provides structure definitions and function prototypes to support
 * History Buffer
 *
 *  @{ */


// Flag Definitions
#define HAL_HISTORY_BUFFER_EN           (1<<0)  // Enables the history buffer
#define HAL_HISTORY_BUFFER_OVERWRITE_EN (1<<1)  // Enables overwritting older events in the history buffer


// Configure entries from history buffer section in coredump
#define HAL_HISTORY_BUFFER_COREDUMP_SIZE        ((U32) 512)
#define HAL_HISTORY_BUFFER_COREDUMP_ENTRIES     ((U32) 10)
#define HAL_HISTORY_BUFFER_PAYLOAD_DW_PER_LINE  ((U32) 4)

// Macro Definitions
#define HAL_GET_HISTORY_BUFFER_PAYLOAD_SIZE_BYTES(ptrEntry)  \
    (((HALI_HISTORY_BUFFER_ENTRY_HEADER *)(ptrEntry))->PayloadLengthInDw * sizeof(U32))
#define HAL_GET_HISTORY_BUFFER_ENTRY_SIZE(ptrEntry)  \
    (HAL_GET_HISTORY_BUFFER_PAYLOAD_SIZE_BYTES(ptrEntry)+ sizeof(HALI_HISTORY_BUFFER_ENTRY_HEADER))

/** HALI History Buffer Categories */
typedef enum _HALI_HISTORY_BUFFER_CATEGORY
{
    HALI_HISTORY_BUFFER_CATEGORY_GENERIC      = 0,   /**< Generic Category */
    HALI_HISTORY_BUFFER_CATEGORY_PERF_MONITOR = 1,   /**< Performance Monitoring Category */
    HALI_HISTORY_BUFFER_CATEGORY_MAX                 /**< MAX Category */
} HALI_HISTORY_BUFFER_CATEGORY;

/** HALI History buffer status return codes */
typedef enum _HALI_HISTORY_BUFFER_STATUS
{
    HALI_HISTORY_BUFFER_SUCCESS = 0,              /**< Success                 */
    HALI_HISTORY_BUFFER_ERROR_INVALID_PARAMETER,  /**< Invalid parameter sent  */
    HALI_HISTORY_BUFFER_ERROR_FAILED,             /**< Failed                  */
    HALI_HISTORY_BUFFER_ERROR_NO_RESOURCE,        /**< No resource available   */
} HALI_HISTORY_BUFFER_STATUS;


/** HALI History Buffer entry header */
typedef struct _HALI_HISTORY_BUFFER_ENTRY_HEADER
{
    U8  PayloadLengthInDw;      /**< Payload size in DWORD excluding header */
    U8  Port;                   /**< Specifies the port number of this event */
    U16 Reserved;
                                /**< Do not move the first DWORD */
    U16 Category;               /**< History Category */
    U16 SubCategory;            /**< History Sub Category*/
    U32 TimestampHigh;          /**< Timestamp when failure occurs */
    U32 TimestampLow;           /**< Timestamp when failure occurs */
    U32 Reserved1;
} HALI_HISTORY_BUFFER_ENTRY_HEADER;


/** HALI History Buffer entry header */
typedef struct _HALI_HISTORY_BUFFER_INFO
{
    U32 TotalBufferSize;                       // Total Size of History Buffer
    U32 FreeBytesAtTail;                       // Remaining available size of History Buffer
    U16 Count;                                 // Number of events present in History Buffer
    U16 Flags;                                 // History Buffer Flags
    U16 BufferOverwriteCount;                  // Number of times History buffer overwritten
    U16 BufOverrunSinceLastRead;               // Number of times buffer overrun since last read
    U32 Reserved;
} HALI_HISTORY_BUFFER_INFO,*PTR_HALI_HISTORY_BUFFER_INFO;

/******************************************************************************
 *
 * @Name:   haliHistoryBufferInit()
 *
 * @Description: The function initalizes the History buffer
 *
 * @param HALI_CFG_STATUS Status of the Config read
 *
 * @retval HALI_HISTORY_BUFFER_SUCCESS           - Buffer is allocated and set up
 * @retval HALI_HISTORY_BUFFER_ERROR_NO_RESOURCE - Memory allocation failed
 *
 *****************************************************************************/
HALI_HISTORY_BUFFER_STATUS
haliHistoryBufferInit(
    HALI_CFG_STATUS Status
    );



/******************************************************************************
 *
 * @Name:   haliHistoryBufferClear()
 *
 * @Description: The function clears the History buffer
 *
 * @param void
 *
 * @retval HALI_HISTORY_BUFFER_SUCCESS     - Buffer is allocated and set up
 *
 *****************************************************************************/
HALI_HISTORY_BUFFER_STATUS
haliHistoryBufferClear(
    void
    );


/******************************************************************************
 *
 * @Name:   haliHistoryBufferAddEvent()
 *
 * @Description: The function adds an entry to the history buffer in the tail position
 *
 * @param PtrEventHdr - Pointer to event header
 *
 * @retval HALI_HISTORY_BUFFER_SUCCESS                 - History is added to the buffer
 * @retval HALI_HISTORY_BUFFER_ERROR_NO_RESOURCE       - Memory allocation failed
 * @retval HALI_HISTORY_BUFFER_ERROR_INVALID_PARAMETER - Parameter is invalid
 * @retval HALI_HISTORY_BUFFER_ERROR_FAILED            - Failed adding the event
 *
 *****************************************************************************/
HALI_HISTORY_BUFFER_STATUS
haliHistoryBufferAddEvent(
    HALI_HISTORY_BUFFER_ENTRY_HEADER *PtrEventHdr
    );


/******************************************************************************
 *
 * @Name:   haliHistortyBufferConfigure()
 *
 * @Description: The function configures the history buffer with the new options
 *
 * @U16  - History Buffer configuration flag to be set
 *
 * @retval HALI_HISTORY_BUFFER_SUCCESS  - Information is available in the structure
 * @retval HALI_HISTORY_BUFFER_ERROR_INVALID_PARAMETER - Invalid Parameter
 *
 *****************************************************************************/
HALI_HISTORY_BUFFER_STATUS
haliHistortyBufferConfigure(
    U16 Flags
    );


/******************************************************************************
 *
 * @Name:   haliHistoryBufferGetInfo()
 *
 * @Description: The function returns the information about history buffer like size, count, etc.
 *
 * @param PtrEventBufferInfo - Pointer to History Buffer Information structure
 *
 * @retval HALI_HISTORY_BUFFER_SUCCESS  - Information is available in the structure
 * @retval HALI_HISTORY_BUFFER_ERROR_INVALID_PARAMETER - Invalid Parameter
 *
 *****************************************************************************/
HALI_HISTORY_BUFFER_STATUS
haliHistoryBufferGetInfo(
    HALI_HISTORY_BUFFER_INFO *PtrEventBufferInfo
    );


/******************************************************************************
 *
 * @Name:   haliHistoryBufferGetEvents()
 *
 * @Description: The function is used to retrieve the specified number of entries from
 *               the history buffer. The caller of this function will provide the memory to
 *               retrieve the buffer and provide the pointer to it through PtrRetBuf and
 *               the caller is responsible free the memory as well
 *
 * @param NumberOfEvents - Number of events to be retrieved
 * @param LatestEvents   - TRUE: Get the latest events
 *                         FALSE: Get the oldest events
 * @param RetBufSize     - Size of the return buffer
 * @param PtrRetBuf      - Pointer to return buffer which is allocated and freed by the caller
 * @param PtrEventCount  - When the function is successed, this value will contain the
 *                         number of events in the return buffer
 * @param PtrReturnSize  - When the function is successed, this value will contains the
 *                         size of all the events in return buffer
 *
 * @retval HALI_HISTORY_BUFFER_SUCCESS                 - History is added to the buffer
 * @retval HALI_HISTORY_BUFFER_ERROR_FAILED            - Failed retrieving the event
 *
 *****************************************************************************/
HALI_HISTORY_BUFFER_STATUS
haliHistoryBufferGetEvents(
    U16  NumberOfEvents,
    BOOL LatestEvents,
    U32  RetBufSize,
    U8   *PtrRetBuf,
    U16  *PtrEventCount,
    U32  *PtrReturnSize
    );


/** @} */

#endif

