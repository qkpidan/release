/***************************************************************************
 *                                                                         *
 *  (c) 2007-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliOs.h
 *          Title:  OS Abstraction layer API
 *     Programmer:  Abhijeet Aphale
 *  Creation Date:  Oct 24, 2007
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  09/20/24  PK   DCSG01798498: Added timezone support
 *  09/12/24  MS   DCSG01790304: Added Callback support for System time update
 *  12/05/22  PT   DCSG01314154: Updated interrupt priorities to align with
 *                                definitions for non-secure firmware.
 *  02/22/22  DC   DCSG01141529: CSET DCSG01030827: Add HALI_OS_THREAD_STATE_CURRENT_FLAG
 *  09/27/21  KB   DCSG01046738: Update doxygen documentation
 *  08/17/21  SAN  DCSG01019925: CSET DCSG00944692: Add defs for thread priorities
 *  07/12/21  PS   DCSG00982027: Added a macro HALI_OS_TIMER_INTR_PRIORITY
 *                               to define OS tick timer interrupt.
 *  07/09/20  SAN  DCSG00233823: Add enum for interrupt state in exception case
 *  05/24/19  PU   PEXSW-1203: Add doxygen module description.
 *  08/29/16  BP   SCGCQ01170352: Updated Doxygen for Atlas.
 *  04/19/16  BP   SCGCQ01051249: Cleaned up Doxygen tags.
 *  04/19/16  BP   Initial version for Dragon adapted from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains API for accessing RTOS functions.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_OS_H
#define _HALI_OS_H

#include "basetype.h"
#include <tx_api.h>
#include "haliLists.h"

/** @addtogroup haliOs RTOS Wrapper API
 *
 * RTOS Wrapper API provides abstraction for the underlying RTOS functions.
 *
 *  @{ */

#ifdef __cplusplus
/* Yes, C++ compiler is present.  Use standard C.  */
extern   "C" {
#endif

/**
 * Modify this variable depending upon the clock of the platform
 */
#define MICROSECONDS_PER_TICK           (1000)

/*
 * HW timer used for timing of OS operations
 * This timer configuration during OS initialization
 * decides the OS timer tick value.
 */
#define HALI_OS_TIMER_NUM               HALI_TIMER_1

/*
 * Interrupt priority of HW timer used for timing of OS operations
 * The priority is set such that it is higher than other interrupts.
 */
#define HALI_OS_TIMER_INTR_PRIORITY     HALI_INTR_PRIORITY_HIGH_1

/**
 * Enumeration listing the types of OS objects that can be created
 * using haliOs API
 */
typedef enum _HALI_OS_OBJECT
{
    /** Minimum Id for object type */
    HALI_OS_OBJECT_TYPE_MIN = 0,
    /** Byte pool object type */
    HALI_OS_BYTE_POOL,
    /** Block pool object type */
    HALI_OS_BLOCK_POOL,
    /** Event group object type */
    HALI_OS_EVENT_GROUP,
    /** Queue object type */
    HALI_OS_QUEUE,
    /** Semaphore object type */
    HALI_OS_SEMAPHORE,
    /** Mutex object type */
    HALI_OS_MUTEX,
    /** Thread object type */
    HALI_OS_THREAD,
    /** Timer object type */
    HALI_OS_TIMER,
    /** TFTP object type */
    HALI_OS_TFTP_CLIENT,
    /** Maximum Id for object type */
    HALI_OS_OBJECT_TYPE_MAX
} HALI_OS_OBJECT;


/**
 * Enumeration listing the option for waiting on multiple events.
 * User can wait for ALL the events specified in the event mask to be set before
 * unblocking. User can wait for ANY of the events specified in
 * the event mask. The wait is complete as soon as any one of
 * the event flags is set.
 */
typedef enum _HALI_OS_ANY_OR_ALL_FLAGS {
    /** Wait for any events specified in event mask. */
    HALI_OS_ANY = 0,
    /** Wait is complete as soon as any one of event flag is set. */
    HALI_OS_ANY_CLEAR,
    /** Wait for all events specified in event mask. */
    HALI_OS_ALL,
    /** Wait is complete when all event flags are set. */
    HALI_OS_ALL_CLEAR
} HALI_OS_ANY_OR_ALL_FLAGS;


/**
 * Inheritance options that can be specified while creating a mutex.
 * Priority inheritance, when enabled, avoids the possibility of priority
 * inversion and allows for bounded timing analysis. Priority
 * inheritance, when disabled, leaves the possibility of
 * priority inversion open and does not allow bounded timing
 * analysis.
 */
typedef enum _HALI_OS_INHERITANCE_OPTION
{
   /*
    * Chances of priority inversion remain.
    */
    HALI_OS_PRIORITY_INHERITANCE_DISABLED = 0,

    /* Avoids the possibility of priority inversion and
     * allows for bounded timing analysis.
     */
     HALI_OS_PRIORITY_INHERITANCE_ENABLED
} HALI_OS_INHERITANCE_OPTION;


/**
 * Possible return values of haliOs API.
 */
typedef enum _HALI_OS_STATUS
{
    HALI_OS_SUCCESS             = 0x00,    /**< Operation was successful. */
    HALI_OS_DELETED             = 0x01,    /**< Deleted. */
    HALI_OS_NO_MEMORY           = 0x10,    /**< No memory. */
    HALI_OS_POOL_ERROR          = 0x02,    /**< Pool Error. */
    HALI_OS_PTR_ERROR           = 0x03,    /**< Pointer error. */
    HALI_OS_WAIT_ERROR          = 0x04,    /**< wait error. */
    HALI_OS_SIZE_ERROR          = 0x05,    /**< size error. */
    HALI_OS_GROUP_ERROR         = 0x06,    /**< group error. */
    HALI_OS_NO_EVENTS           = 0x07,    /**< No events. */
    HALI_OS_OPTION_ERROR        = 0x08,    /**< option error. */
    HALI_OS_QUEUE_ERROR         = 0x09,    /**< Queue error. */
    HALI_OS_QUEUE_EMPTY         = 0x0A,    /**< Queue empty. */
    HALI_OS_QUEUE_FULL          = 0x0B,    /**< Queue full. */
    HALI_OS_SEMAPHORE_ERROR     = 0x0C,    /**< Semaphore error. */
    HALI_OS_NO_INSTANCE         = 0x0D,    /**< No instance. */
    HALI_OS_THREAD_ERROR        = 0x0E,    /**< thread error. */
    HALI_OS_PRIORITY_ERROR      = 0x0F,    /**< Priority error. */
    HALI_OS_START_ERROR         = 0x10,    /**< Start error. */
    HALI_OS_DELETE_ERROR        = 0x11,    /**< Delete error. */
    HALI_OS_RESUME_ERROR        = 0x12,    /**< Resume error. */
    HALI_OS_CALLER_ERROR        = 0x13,    /**< Caller error. */
    HALI_OS_SUSPEND_ERROR       = 0x14,    /**< Suspend error. */
    HALI_OS_TIMER_ERROR         = 0x15,    /**< Timer error. */
    HALI_OS_TICK_ERROR          = 0x16,    /**< Tick error. */
    HALI_OS_ACTIVATE_ERROR      = 0x17,    /**< Activate error. */
    HALI_OS_THRESH_ERROR        = 0x18,    /**< Thresh error. */
    HALI_OS_SUSPEND_LIFTED      = 0x19,    /**< Suspend lifted. */
    HALI_OS_WAIT_ABORTED        = 0x1A,    /**< Wait aborted. */
    HALI_OS_WAIT_ABORT_ERROR    = 0x1B,    /**< Abort error. */
    HALI_OS_MUTEX_ERROR         = 0x1C,    /**< Mutex error. */
    HALI_OS_NOT_AVAILABLE       = 0x1D,    /**< Not available. */
    HALI_OS_NOT_OWNED           = 0x1E,    /**< Not owned. */
    HALI_OS_INHERIT_ERROR       = 0x1F,    /**< Inherit error. */
    HALI_OS_FEATURE_NOT_ENABLED = 0xFF     /**< OS feature not enabled. */
} HALI_OS_STATUS;


/**
 * Timer and thread auto-start-upon-creation option.
 */
typedef enum _HALI_OS_AUTO_START
{
    HALI_OS_AUTO_START_DISABLE = 0,     /**< Auto start disable. */
    HALI_OS_AUTO_START_ENABLE           /**< Auto start enable. */
} HALI_OS_AUTO_START;


#define HALI_OS_THREAD_STATE_CURRENT_FLAG   (0x80)  /**< Broadcom specific flag to mark current thread */

/**
 * States a thread can be into.
 */
typedef enum _HALI_OS_THREAD_STATE
{
    HALI_OS_THREAD_STATE_READY            = 0x00,   /**< Ready state. */
    HALI_OS_THREAD_STATE_COMPLETED        = 0x01,   /**< Completed state. */
    HALI_OS_THREAD_STATE_TERMINATED       = 0x02,   /**< Terminated state. */
    HALI_OS_THREAD_STATE_SUSPENDED        = 0x03,   /**< Suspended state. */
    HALI_OS_THREAD_STATE_SLEEP            = 0x04,   /**< Sleep state. */
    HALI_OS_THREAD_STATE_QUEUE_SUSP       = 0x05,   /**< Queue suspended state. */
    HALI_OS_THREAD_STATE_SEMAPHORE_SUSP   = 0x06,   /**< Semaphore suspended state. */
    HALI_OS_THREAD_STATE_EVENT_FLAG       = 0x07,   /**< Event flag. */
    HALI_OS_THREAD_STATE_BLOCK_MEMORY     = 0x08,   /**< Block memory. */
    HALI_OS_THREAD_STATE_BYTE_MEMORY      = 0x09,   /**< Byte memory. */
    HALI_OS_THREAD_STATE_MUTEX_SUSP       = 0x0D,   /**< Mutex suspended. */
    HALI_OS_THREAD_STATE_IO_DRIVER        = 0x0A    /**< IO driver. */
} HALI_OS_THREAD_STATE;


/**
 * States a timer can be into.
 */
typedef enum _HALI_OS_TIMER_STATE
{
    HALI_OS_TIMER_STATE_INACTIVE    = 0x00,     /**< Timer inactive */
    HALI_OS_TIMER_STATE_ACTIVE      = 0x01      /**< Timer active */
} HALI_OS_TIMER_STATE;


/**
 * Enumeration for interrupt postures
 */
typedef enum _HALI_OS_INTERRUPT_POSTURE
{
    HALI_OS_INTERRUPT_ENABLE            = 0x00, /**< IRQ and FIQ enable */
    HALI_OS_INTERRUPT_DISABLE_STD_ONLY  = 0x80, /**< IRQ disable, FIQ enable */
    HALI_OS_INTERRUPT_DISABLE_FAST_ONLY = 0x40, /**< IRQ enable, FIQ disable */
    HALI_OS_INTERRUPT_DISABLE_ALL       = 0xC0, /**< IRQ and FIQ disable */
    HALI_OS_INTERRUPT_DISABLE           = HALI_OS_INTERRUPT_DISABLE_ALL /* For legacy compatibility */
} HALI_OS_INTERRUPT_POSTURE;


/** Enumeration lists OS Handle types */
typedef enum _HALI_OS_HANDLE_TYPE
{
    HALI_OS_HANDLE_TYPE_UNKNOWN,       /**< Unnkown handle type. */
    HALI_OS_HANDLE_TYPE_THREAD,        /**< Thread handle type. */
    HALI_OS_HANDLE_TYPE_BYTE_POOL,     /**< Byte pool handle type. */
    HALI_OS_HANDLE_TYPE_BLOCK_POOL,    /**< Block pool handle type. */
    HALI_OS_HANDLE_TYPE_EVENT_GROUP,   /**< Event group handle type. */
    HALI_OS_HANDLE_TYPE_QUEUE,         /**< Queue handle type. */
    HALI_OS_HANDLE_TYPE_SEMAPHORE,     /**< Semaphore handle type. */
    HALI_OS_HANDLE_TYPE_MUTEX,         /**< Mutex handle type. */
    HALI_OS_HANDLE_TYPE_TIMER,         /**< Timer handle type. */
    HALI_OS_HANDLE_TYPE_NETX_PKT_POOL  /**< Netx packet pool handle type. */
} HALI_OS_HANDLE_TYPE;


/** Enumeration for current context that is running */
typedef enum _HALI_OS_CURRENT_CONTEXT
{
    HALI_OS_THREAD_CONTEXT,         /**< Thread context */
    HALI_OS_ISR_CONTEXT             /**< ISR/interrupt context */
} HALI_OS_CURRENT_CONTEXT;


/** System lock status. */
typedef enum _HALI_SYSCLOCK_STATUS
{
    HALI_SYSCLOCK_SUCCESS,          /**< success */
    HALI_SYSCLOCK_NOT_IMPLEMENTED,  /**< HW RTC not available */
    HALI_SYSCLOCK_HW_ERROR          /**< Hardware error fetching RTC value */
} HALI_SYSCLOCK_STATUS, *PTR_HALI_SYSCLOCK_STATUS;


/** FW Thread stack parameters */
typedef struct _HALI_OS_THREAD_STACK_PARAMS
{
    PU8 ThreadName;             /**< Thread Name */
    U32 ThreadStackStart;       /**< Thread stack start */
    U32 ThreadStackSize;        /**< Thread stack size */
    U32 ThreadStackHighestPtr;  /**< Thread stack Highest Pointer */
} HALI_OS_THREAD_STACK_PARAMS, *PTR_HALI_OS_THREAD_STACK_PARAMS;


/** Handle to RTOS objects */
typedef void* HALI_OS_HANDLE;


/** Type for FW stack overflow callback */
typedef void (*PTR_HALI_OS_THRD_STK_OVFL_CB)(HALI_OS_HANDLE ThreadHandle);


/** Type for Time update callback */
typedef void (*PTR_HALI_OS_TIME_UPDT_CB)(void);

/** Generic System Time Update Handler structure */
typedef struct _HALI_OS_SYSTIME_UPDT_HNDL
{
    GEN_LIST                       CallbackList;   /**< Linked list for System Time Update Handlers */
    PTR_HALI_OS_TIME_UPDT_CB       FPtrCallback;   /**< Registered Callback functions */
} HALI_OS_SYSTIME_UPDT_HNDL, *PTR_HALI_OS_SYSTIME_UPDT_HNDL;


/** "NO_WAIT" define */
#define HALI_OS_NO_WAIT         (0x00000000)
/** "WAIT_FOREVER" define */
#define HALI_OS_WAIT_FOREVER    (0xFFFFFFFF)


/** Pre-determined definitions for thread priorities at 25% granularity */
#define HALI_OS_THREAD_PRIORITY_HIGH            1
#define HALI_OS_THREAD_PRIORITY_MEDIUM_HIGH     8
#define HALI_OS_THREAD_PRIORITY_MEDIUM          16
#define HALI_OS_THREAD_PRIORITY_MEDIUM_LOW      24
#define HALI_OS_THREAD_PRIORITY_LOW             31


/** Invalid handle value */
#define HALI_OS_INVALID_HANDLE   ((HALI_OS_HANDLE)(0xFFFFFFFF))

/** Macro to check if OBJ allocation failed. */
#define HALI_OS_OBJ_ALLOC_FAILURE(retVal)       (retVal == HALI_OS_INVALID_HANDLE)
/** Macro to check if OBJ allocation succeeded. */
#define HALI_OS_OBJ_ALLOC_SUCCESS(retVal)       (!(retVal == HALI_OS_INVALID_HANDLE))

/** Macros to check if RTOS Wrapper API returned failure. */
#define HALI_OS_API_FAILURE(retVal)             (retVal != HALI_OS_SUCCESS)
/** Macros to check if RTOS Wrapper API returned success. */
#define HALI_OS_API_SUCCESS(retVal)             (retVal == HALI_OS_SUCCESS)

/* Enhancement request SCGCQ00171206:
   - Wrapper for OS native objects to avoid direct access of threadx
     native objects. */
#define HALI_OS_OBJECT_THREAD                   TX_THREAD
#define PTR_HALI_OS_OBJECT_THREAD               TX_THREAD *

#define HALI_OS_OBJECT_BYTE_POOL                TX_BYTE_POOL
#define PTR_HALI_OS_OBJECT_BYTE_POOL            TX_BYTE_POOL *

#define HALI_OS_OBJECT_BLOCK_POOL               TX_BLOCK_POOL
#define PTR_HALI_OS_OBJECT_BLOCK_POOL           TX_BLOCK_POOL *

#define HALI_OS_OBJECT_EVENT_FLAGS_GROUP        TX_EVENT_FLAGS_GROUP
#define PTR_HALI_OS_OBJECT_EVENT_FLAGS_GROUP    TX_EVENT_FLAGS_GROUP *

#define HALI_OS_OBJECT_QUEUE                    TX_QUEUE
#define PTR_HALI_OS_OBJECT_QUEUE                TX_QUEUE *

#define HALI_OS_OBJECT_SEMAPHORE                TX_SEMAPHORE
#define PTR_HALI_OS_OBJECT_SEMAPHORE            TX_SEMAPHORE *

#define HALI_OS_OBJECT_MUTEX                    TX_MUTEX
#define PTR_HALI_OS_OBJECT_MUTEX                TX_MUTEX *

#define HALI_OS_OBJECT_TIMER                    TX_TIMER
#define PTR_HALI_OS_OBJECT_TIMER                TX_TIMER *

/** @addtogroup BytePool Byte Pool
 *  @{ */

//==============================================================================
//                                  Byte pool API
//==============================================================================
/**
 *
 * @Name: haliOsBytePoolCreate()
 *
 * @Description: This service creates a memory pool in the area specified.
 *      Initially the pool consists of basically one very large free
 *      block. However, the pool is broken into smaller blocks as
 *      allocations are made.
 *
 *
 * @param BytePool - Pointer to a memory pool control block.
 * @param PtrBytePoolName - String name of the byte pool. *MUST* be a pointer to
 *                          persistent buffer and not a stack buffer because
 *                          only the pointer is stored and not a copy of the string.
 * @param PtrStartAddress - Starting address of the memory pool.
 * @param PoolSize - Total number of bytes available for the memory pool.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_POOL_ERROR
 * @retval #HALI_OS_PTR_ERROR
 * @retval #HALI_OS_SIZE_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from initialization and threads
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsBytePoolCreate(HALI_OS_HANDLE  BytePool,
                                    U8              *PtrBytePoolName,
                                    void            *PtrStartAddress,
                                    U32             PoolSize);



/**
 *
 * @Name: haliOsBytePoolDelete()
 *
 * @Description: This service deletes the specified memory
 *      pool. All threads suspended waiting for memory from this
 *      pool are resumed and given a TX_DELETED return status.
 *      It is the application's responsibility to manage the
 *      memory area associated with the pool, which is available
 *      after this service completes.In addition, the
 *      application must prevent use of a deleted pool or memory
 *      previously allocated from it.
 *
 * @param BytePool - Pointer to a previously created memory pool
 *                 control block.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_POOL_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from threads only.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsBytePoolDelete(HALI_OS_HANDLE BytePool);

/**
 *
 * @Name: haliOsByteAllocate()
 *
 * @Description: This service allocates the specified number of
 *      bytes from the specified byte-memory pool. The
 *      performance of this service is function of the block
 *      size and the amount of fragmentation in the pool. Hence,
 *      this service should not be used during time-critical
 *      threads of execution.
 *
 * @param BytePool - Pointer to a previously created memory pool
 *                 control block.
 *
 * @param PtrBufferAddress - Pointer to a destination memory
 *         pointer. On successful allocation, the address of the
 *         allocated memory area is placed where this
 *         parameter points to.
 *
 * @param NumBytesRequested - Number of bytes requested.
 *
 * @param Timeout - Time in ticks for which the caller blocks
 *         when there is no memory available. A value of 0
 *         denotes 'no wait' while 0xffffffff denotes 'wait
 *         forever'
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_POOL_ERROR
 * @retval #HALI_OS_PTR_ERROR
 * @retval #HALI_OS_WAIT_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 * @retval #HALI_OS_DELETED
 * @retval #HALI_OS_WAIT_ABORTED
 * @retval #HALI_OS_NO_MEMORY
 *
 * @note Can be called from initialization and threads.Only
 *       'no wait' option is allowed from initialization.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsByteAllocate(HALI_OS_HANDLE BytePool,
                                  void  **PtrBufferAddress,
                                  U32   NumBytesRequested,
                                  U32   Timeout);

/**
 *
 * @Name: haliOsByteRelease()
 *
 * @Description: This service releases a previously allocated
 *      memory area back to its associated pool. If there are
 *      one or more threads suspended waiting for memory from
 *      this pool, each suspended thread is given memory and
 *      resumed until the memory is exhausted or until there are
 *      no more suspended threads. This process of allocating
 *      memory to suspended threads always begins with the first
 *      thread suspended. The application must prevent using the
 *      memory area after it is released.
 *
 * @param PtrBufferAddress - Pointer to the previously allocated
 *                         memory area.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_CALLER_ERROR
 * @retval #HALI_OS_PTR_ERROR
 * @note Can be called from initialization and threads.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsByteRelease(void *PtrBufferAddress);

/**
 *
 * @Name: haliOsBytePoolInfoGet()
 *
 * @Description: This service retrieves information about the
 *              pecified memory byte pool.
 *
 * @param BytePool - Pointer to byte pool
 * @param PtrBytePoolName - Pointer to destination for the pointer to
 *                the byte pool's name.
 * @param PtrBytesAvailable - Pointer to destination for the
 *                          number of available bytes in the
 *                          pool.
 * @param PtrNumberOfFragments - Pointer to destination for the
 *                             total number of memory fragments
 *                             in the byte pool.
 * @param PtrFirstSuspendedThread - Pointer to destination for
 *                    the pointer to the thread that is first on
 *                    the suspension list of this byte pool.
 * @param PtrNumThreadsSuspended - Pointer to destination for
 *            the number of threads currently suspended on this
 *            byte pool.
 * @param PtrNextBytePool - Pointer to destination for the
 *                        pointer of the next created byte pool.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_POOL_ERROR
 * @retval #HALI_OS_PTR_ERROR
 *
 * @note Can be called from Initialization, threads, timers,
 *       and ISRs
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsBytePoolInfoGet(HALI_OS_HANDLE BytePool,
                                     U8 **PtrBytePoolName,
                                     U32 *PtrBytesAvailable,
                                     U32 *PtrNumberOfFragments,
                                     HALI_OS_HANDLE *PtrFirstSuspendedThread,
                                     U32 *PtrNumThreadsSuspended,
                                     HALI_OS_HANDLE *PtrNextBytePool);

/**
 *
 * @Name: haliOsBytePoolPrioritize()
 *
 * @Description: This service places the highest priority
 *      thread suspended for memory on this pool at the front of
 *      the suspension list. All other threads remain in the
 *      same FIFO order they were suspended in.
 *
 * @param BytePool - Pointer to a memory pool control block.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_POOL_ERROR
 *
 * @note Can be called from Initialization, threads, timers,
 *       and ISRs.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsBytePoolPrioritize(HALI_OS_HANDLE BytePool);

/** @} */

/** @addtogroup BlockPoolApi Block Pool
 *  @{ */

//==============================================================================
//                              Block pool API
//==============================================================================

/**
 *
 * @Name: haliOsBlockPoolCreate()
 *
 * @Description: This service creates a pool of fixed-size
 *      memory blocks. The memory area specified is divided into
 *      as many fixed-size memory blocks as possible using the
 *      formula: total blocks = (total bytes) / (block size +
 *      sizeof(void *)) Each memory block contains one pointer
 *      of overhead that is invisible to the user and is
 *      represented by the sizeof(void *)in the preceding
 *      formula.
 *
 * @param BlockPool - Pointer to a memory block pool control
 *                  block.
 * @param PtrBlockPoolName - String name of the block pool.
 * @param BlockSize - Size in bytes of each block
 * @param PtrPoolBufferAddress - Starting address of the memory
 *                             block pool.
 * @param PoolSize - Total number of bytes available for the
 *                 memory block pool.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_POOL_ERROR
 * @retval #HALI_OS_PTR_ERROR
 * @retval #HALI_OS_SIZE_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from initialization and threads.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsBlockPoolCreate(HALI_OS_HANDLE BlockPool,
                                     U8  *PtrBlockPoolName,
                                     U32  BlockSize,
                                     void *PtrPoolBufferAddress,
                                     U32  PoolSize);

/**
 *
 * @Name: haliOsBlockPoolDelete()
 *
 * @Description: This service deletes the specified
 *      block-memory pool. All threads suspended waiting for a
 *      memory block from this pool are resumed and given a
 *      TX_DELETED return status. It is the application's
 *      responsibility to manage the memory area associated with
 *      the pool, which is available after this service
 *      completes. In addition, the application must prevent use
 *      of a deleted pool or its former memory blocks.
 *
 * @param BlockPool - Pointer to a memory block pool control
 *                  block.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_POOL_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from threads.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsBlockPoolDelete(HALI_OS_HANDLE BlockPool);

/**
 *
 * @Name: haliOsBlockAllocate()
 *
 * @Description: This service allocates a fixed-size memory
 *      block from the specified memory pool. The actual size of
 *      the memory block is determined during memory pool
 *      creation.
 *
 * @param BlockPool - Pointer to a memory block pool control
 *                  block.
 * @param PtrBlockBufferAddress - Pointer to a destination block
 *          pointer. On successful allocation, the address of
 *          the allocated memory block is placed where this
 *          parameter points to.
 *
 * @param Timeout - Time in ticks for which the caller blocks.A
 *          value of 0 denotes 'no wait' while 0xffffffff
 *          denotes 'wait forever'.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_POOL_ERROR
 * @retval #HALI_OS_PTR_ERROR
 * @retval #HALI_OS_WAIT_ERROR
 * @retval #HALI_OS_DELETED
 * @retval #HALI_OS_WAIT_ABORTED
 * @retval #HALI_OS_NO_MEMORY
 *
 * @note Can be called from Initialization, threads, timers,
 *       and ISRs
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsBlockAllocate(HALI_OS_HANDLE BlockPool,
                                   void **PtrBlockBufferAddress,
                                   U32 Timeout);


/**
 *
 * @Name: haliOsBlockRelease()
 *
 * @Description: This service releases a previously allocated
 *      block back to its associated memory pool. If there are
 *      one or more threads suspended waiting for memory block
 *      from this pool, the first thread suspended is given this
 *      memory block and resumed. The application must prevent
 *      using a memory block area after it has been released
 *      back to the pool.
 *
 * @param PtrBlockAddress - Pointer to the previously allocated
 *                        memory block.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_PTR_ERROR
 *
 * @note Can be called from Initialization, threads, timers,
 *       and ISRs
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsBlockRelease(void *PtrBlockAddress);

/**
 *
 * @Name: haliOsBlockPoolInfoGet()
 *
 * @Description: This service retrieves information about the
 *              specified block memory pool.
 *
 * @param BlockPool - Pointer to a memory block pool control
 *                  block.
 * @param PtrBlockPoolName - Pointer to destination for the pointer to
 *                the block pool's name.
 * @param PtrNumFreeBlocks - Pointer to destination for the
 *                         number of available blocks in the
 *                         block pool.
 * @param PtrNumTotalBlocks - Pointer to destination for the
 *                          total number of blocks in the block
 *                          pool.
 * @param PtrFirstSuspendedThread - Pointer to destination for
 *          the pointer to the thread that is first on the
 *          suspension list of this block pool.
 * @param PtrNumThreadsSuspended - Pointer to destination for
 *          the number of threads currently suspended on this
 *          block pool.
 * @param PtrNextBlockPool - Pointer to destination for the
 *          pointer of the next created block pool.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_POOL_ERROR
 * @retval #HALI_OS_PTR_ERROR
 *
 * @note Can be called from Initialization, threads, timers,
 *       and ISRs.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsBlockPoolInfoGet(HALI_OS_HANDLE BlockPool,
                                      U8 **PtrBlockPoolName,
                                      U32 *PtrNumFreeBlocks,
                                      U32 *PtrNumTotalBlocks,
                                      HALI_OS_HANDLE *PtrFirstSuspendedThread,
                                      U32 *PtrNumThreadsSuspended,
                                      HALI_OS_HANDLE *PtrNextBlockPool);

/**
 *
 * @Name: haliOsBlockPoolPrioritize()
 *
 * @Description: This service places the highest priority
 *      thread suspended for a block of memory on this pool at
 *      the front of the suspension list. All other threads
 *      remain in the same FIFO order they were suspended in.
 *
 * @param BlockPool - Pointer to a memory block pool control
 *                  block.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_POOL_ERROR
 *
 * @note Can be called from Initialization, threads, timers,
 *        and ISRs
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsBlockPoolPrioritize(HALI_OS_HANDLE BlockPool);

/** @} */

/** @addtogroup EventApi Event Flags
 *  @{ */
//==============================================================================
//                                  Events API
//==============================================================================
/**
 *
 * @Name: haliOsCreateEventGroup()
 *
 * @Description: This API creates the event group.
 *
 * @param EventGroup - Pointer to event group.
 * @param PtrEventName - String name.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_GROUP_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note This API can be called only fron initialization and
 *      threads. Also ensure that this API was not previously
 *      called for the given event group.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsCreateEventGroup(HALI_OS_HANDLE EventGroup,
                                      U8 *PtrEventName);

/**
 *
 * @Name: haliOsDeleteEventGroup()
 *
 * @Description: This API deletes the event group.
 *
 * @param EventGroup - The created event group.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_GROUP_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note This API can be called only from threads. Also
 *      ensure that this API is called for the given event group
 *      which has been already created.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsDeleteEventGroup(HALI_OS_HANDLE EventGroup);

/**
 *
 * @Name: haliOsEventFlagsGet()
 *
 * @Description: This API blocks on the event flag based on
 *       the waitTimeout parameter.
 *
 * @param EventGroup - Pointer to the event group.
 * @param RequiredFlags - The flag bits to be tested e.g. to
 *                      test 0,4,8 flag bits the value is 0x111.
 * @param GetOption - If the flag bits that have been set are
 *                  reset before returning from API.
 * @param PtrActualFlags - Pointer to the memory where the event
 *                       group is stored upon return from API.
 * @param WaitTimeout - Time in ticks for which the
 *                 caller blocks. A value of 0 denotes 'no wait'
 *                 while 0xffffffff denotes 'wait forever'
 *
 * @retval #HALI_OS_SUCCESS        Operation was successful.
 *
 * @retval #HALI_OS_DELETED        Deleted.
 *
 * @retval #HALI_OS_NO_EVENTS      No events.
 *
 * @retval #HALI_OS_WAIT_ABORTED   Wait aborted.
 *
 * @retval #HALI_OS_GROUP_ERROR    Group error.
 *
 * @retval #HALI_OS_PTR_ERROR      Pointer error.
 *
 * @retval #HALI_OS_WAIT_ERROR     Wait error.
 *
 * @retval #HALI_OS_OPTION_ERROR   Option error.
 *
 * @note Can be called from Initialization, threads, Timers
 *      and ISRs. When called from non threads the waitTimeout
 *      parameter is always 0.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsEventFlagsGet(HALI_OS_HANDLE EventGroup,
                                   U32 RequiredFlags,
                                   U32 GetOption,
                                   U32 *PtrActualFlags,
                                   U32 WaitTimeout);

/**
 *
 * @Name: haliOsEventFlagsSet()
 *
 * @Description: This API is used to set specific event flag
 *              bits.
 *
 * @param EventGroup - Pointer to the event group.
 * @param FlagsToSet - The flag bits to be set e.g. to set 0,4,8
 *                   flag bits the value is 0x111.
 * @param SetOption - For setting all the bits in the
 *                   FlagsToSet into EventGroup, use
 *                   #HALI_OS_ANY.
 *                   For clearing all the bits in the
 *                   FlagsToSet from EventGroup, use
 *                   #HALI_OS_ALL.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_GROUP_ERROR
 * @retval #HALI_OS_OPTION_ERROR
 *
 * @note Can be called from Initialization, threads,
 *           timers, and ISRs
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsEventFlagsSet(HALI_OS_HANDLE EventGroup,
                                   U32 FlagsToSet, U32 SetOption);




/**
 *
 * @Name: haliOsEventFlagsInfoGet()
 *
 * @Description: This API gets information associated with an
 *              event group.
 *
 * @param EventGroup - Pointer to event group.
 * @param PtrEventName - Pointer to destination memory where name is
 *                stored.
 * @param PtrCurrentFlags - Pointer to destination for the
 *                          current set flags in the event flag
 *                          group.
 * @param PtrFirstSuspendedThread - Pointer to destination for
 *                                  the pointer to the thread
 *                                  that is first on the
 *                                  suspension list of this
 *                                  event flag group.
 * @param PtrNumThreadsSuspended - Pointer to destination for
 *                  the number of threads currently suspended on
 *                  this event flag group.
 * @param PtrNextEventGroup - Pointer to destination for the
 *                          pointer of the next created event
 *                          flag group.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_GROUP_ERROR
 * @retval #HALI_OS_PTR_ERROR
 *
 * @note Can be called from Initialization, threads, timers,
 *       and ISRs.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsEventFlagsInfoGet(HALI_OS_HANDLE EventGroup,
                                       U8 **PtrEventName,
                                       U32 *PtrCurrentFlags,
                                       HALI_OS_HANDLE *PtrFirstSuspendedThread,
                                       U32 *PtrNumThreadsSuspended,
                                       HALI_OS_HANDLE *PtrNextEventGroup);


/** @} */

/** @addtogroup QueueApi Message Queue
 *  @{ */

//==============================================================================
//                              Queue API
//==============================================================================
/**
 *
 * @Name: haliOsQueueCreate()
 *
 * @Description: Creates a queue instance and associates it with the
 *       pointer(handle) passed.
 *
 * @param Queue - Pointer to queue being created.
 * @param PtrQueueName - String name of queue.
 * @param MessageSize - Size of message valid values being 1, 2, 4,
 *                      8 and 16.
 * @param PtrQueueBuffer - Pointer to buffer associated with queue.
 * @param QueueSize - Size of memory bytes available for queue,
 *                 pointed to by 'PtrQueueBuffer'.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_QUEUE_ERROR
 * @retval #HALI_OS_SIZE_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Calling allowed only from initialization and threads.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsQueueCreate(HALI_OS_HANDLE Queue,
                                 U8 *PtrQueueName,
                                 U32 MessageSize,
                                 void *PtrQueueBuffer,
                                 U32 QueueSize);

/**
 *
 * @Name: haliOsQueueDelete()
 *
 * @Description: Deletes queue instance associated with the
 *              pointer(handle) passed.
 *
 * @param Queue - Pointer to queue being deleted.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_QUEUE_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Calling allowed only from threads.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsQueueDelete(HALI_OS_HANDLE Queue);

/**
 *
 * @Name: haliOsQueueReceive()
 *
 * @Description: This API retrieves a message from the
 *      specified message queue. The retrieved message is copied
 *      from the queue into the memory area specified by the
 *      destination pointer. That message is then removed from
 *      the queue.
 *
 * @param Queue - Pointer to queue from which message is to be
 *              received.
 * @param PtrReceiveBuffer - Buffer into which message will be
 *                         received.
 * @param Timeout - Time in ticks for which the caller blocks.A
 *                 value of 0 denotes 'no wait' while 0xffffffff
 *                 denotes 'wait forever'.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_DELETED
 * @retval #HALI_OS_QUEUE_EMPTY
 * @retval #HALI_OS_WAIT_ABORTED
 * @retval #HALI_OS_QUEUE_ERROR
 * @retval #HALI_OS_PTR_ERROR
 * @retval #HALI_OS_WAIT_ERROR
 *
 * @note Can be called from Initialization, threads, Timers, and
 *      ISRs. When called from non-threads, the Timeout parameter
 *      is always 0.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsQueueReceive(HALI_OS_HANDLE Queue,
                                  void *PtrReceiveBuffer,
                                  U32 Timeout);

/**
 *
 * @Name: haliOsQueueSend()
 *
 * @Description: This API sends a message to the specified
 *      message queue. The sent message is copied to the queue
 *      from the memory area specified by the source pointer.
 *
 * @param Queue - Pointer to queue to which message is to be
 *              sent.
 * @param PtrSendBuffer - Buffer containing messages to be sent.
 * @param Timeout - Time in ticks for which the caller blocks. A
 *                 value of HALI_OS_NO_WAIT (0) denotes 'no wait' while
 *                 HALI_OS_WAIT_FOREVER (0xffffffff) denotes 'wait forever'.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_DELETED
 * @retval #HALI_OS_QUEUE_FULL
 * @retval #HALI_OS_WAIT_ABORTED
 * @retval #HALI_OS_QUEUE_ERROR
 * @retval #HALI_OS_PTR_ERROR
 * @retval #HALI_OS_WAIT_ERROR
 *
 * @note Can be called from Initialization, threads, Timers, and
 *      ISRs. When called from non-threads, the Timeout parameter
 *      is always 0.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsQueueSend(HALI_OS_HANDLE Queue,
                               void *PtrSendBuffer,
                               U32 Timeout);

/**
 *
 * @Name: haliOsQueueFrontSend()
 *
 * @Description: This API sends a message to the front location
 *      of the specified message queue. The message is copied to
 *      the front of the queue from the memory area specified by
 *      the source pointer.
 *
 * @param Queue - Pointer to queue to which message is to be
 *              sent.
 * @param PtrSendBuffer - Buffer containing messages to be
 *                      sent.
 * @param Timeout - Time in ticks for which the caller blocks. A
 *                 value of HALI_OS_NO_WAIT (0) denotes 'no wait' while
 *                 HALI_OS_WAIT_FOREVER (0xffffffff) denotes 'wait forever'.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_DELETED
 * @retval #HALI_OS_QUEUE_FULL
 * @retval #HALI_OS_WAIT_ABORTED
 * @retval #HALI_OS_QUEUE_ERROR
 * @retval #HALI_OS_PTR_ERROR
 * @retval #HALI_OS_WAIT_ERROR
 *
 * @note Can be called from Initialization, threads, timers
 *      and ISRs. When called from non threads the Timeout
 *      parameter is always 0.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsQueueFrontSend(HALI_OS_HANDLE Queue,
                                    void *PtrSendBuffer,
                                    U32 Timeout);

/**
 *
 * @Name: haliOsQueueFlush()
 *
 * @Description: This API deletes all messages stored in the
 * specified message queue. If the queue is full, messages of
 * all suspended threads are discarded. Each suspended thread is
 * then resumed with a return status that indicates the message
 * send was successful. If the queue is empty, this service does
 * nothing.
 *
 * @param Queue - Pointer to queue to be flushed.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_QUEUE_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from Initialization, threads, timers
 *       and ISRs.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsQueueFlush(HALI_OS_HANDLE Queue);

/**
 *
 * @Name: haliOsQueuePrioritize()
 *
 * @Description: This API places the highest priority thread
 * suspended for a message (or to place a message) on this queue
 * at the front of the suspension list. All other threads remain
 * in the same FIFO order they were suspended in.
 *
 * @param Queue - Pointer to queue to be prioritized.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_QUEUE_ERROR
 *
 * @note Can be called from Initialization, threads, timers
 *       and ISRs.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsQueuePrioritize(HALI_OS_HANDLE Queue);

/**
 *
 * @Name: haliOsQueueInfoGet()
 *
 * @Description: This API retrieves information about the
 *              specified message queue.
 *
 * @param Queue - Pointer to queue whose information is to be
 *              retrieved.
 * @param PtrQueueName - Pointer to destination for the pointer to
 *                the queue's name.
 * @param PtrNumEnqueued - Pointer to destination for the number
 *                     of messages currently in the queue.
 * @param PtrNumSlotsAvailable - Pointer to destination for the
 *                     number of messages the queue currently
 *                     has space for.
 * @param PtrFirstSuspendedThread - Pointer to destination of
 *                                the first suspended thread on
 *                                the queue.
 * @param PtrNumThreadsSuspended - Pointer to destination for
 *                     the number of the threads suspended on
 *                     the queue.
 * @param PtrNextQueue - Pointer to destination to next queue
 *                     handle.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_QUEUE_ERROR
 * @retval #HALI_OS_PTR_ERROR
 *
 * @note Can be called from Initialization, threads, timers
 *       and ISRs.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsQueueInfoGet(HALI_OS_HANDLE Queue,
                                  U8 **PtrQueueName,
                                  U32 *PtrNumEnqueued,
                                  U32 *PtrNumSlotsAvailable,
                                  HALI_OS_HANDLE *PtrFirstSuspendedThread,
                                  U32 *PtrNumThreadsSuspended,
                                  HALI_OS_HANDLE *PtrNextQueue);



/** @} */

/** @addtogroup SemaphoreApi Semaphore
 *  @{ */

//==============================================================================
//                                  Semaphore API
//==============================================================================
/**
 *
 * @Name: haliOsSemaphoreCreate()
 *
 * @Description: This API creates a counting semaphore for inter-thread
 * synchronization. The initial semaphore count is specified as an input
 * parameter.
 *
 * @param Semaphore - Pointer to the Semaphore that will be created.
 * @param PtrSemaphoreName - String name given to the Semaphore.
 * @param InitialCount - Initial count of the Semaphore. Legal values range
 *             from 0 to 0xffffffff.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_SEMAPHORE_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from Initialization, threads, timers and ISRs.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsSemaphoreCreate(HALI_OS_HANDLE Semaphore,
                                     U8 *PtrSemaphoreName,
                                     U32 InitialCount);

/**
 *
 * @Name: haliOsSemaphoreDelete()
 *
 * @Description: This API deletes the specified counting
 *      semaphore. All threads suspended waiting for a semaphore
 *      instance are resumed and a return status of
 *      #HALI_OS_DELETED is returned to them.
 *
 * @param Semaphore - Pointer to the Semaphore that has to be
 *                  crated.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_SEMAPHORE_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from threads alone.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsSemaphoreDelete(HALI_OS_HANDLE Semaphore);

/**
 *
 * @Name: haliOsSemaphoreGet()
 *
 * @Description: This API retrieves an instance (a single
 *      count) from the specified counting semaphore. As a
 *      result, the specified semaphore's count is decreased by
 *      one.
 *
 * @param Semaphore - Pointer to the Semaphore that has to
 *                     acquired.
 * @param Timeout - Time in ticks for which the caller blocks.A
 *             value of 0 denotes 'no wait' while 0xffffffff
 *             denotes 'wait forever'.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_DELETED
 * @retval #HALI_OS_NO_INSTANCE
 * @retval #HALI_OS_WAIT_ABORTED
 * @retval #HALI_OS_SEMAPHORE_ERROR
 * @retval #HALI_OS_WAIT_ERROR
 *
 * @note Can be called from Initialization, threads, timers
 *     and ISRs. However non threads have to give a Timeout
 *     value of 0 i.e 'no wait'.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsSemaphoreGet(HALI_OS_HANDLE Semaphore, U32 Timeout);

/**
 *
 * @Name: haliOsSemaphorePut()
 *
 * @Description: This API puts an instance into the specified
 *      counting semaphore, which in reality increments the
 *      counting semaphore by one.
 *
 * @param Semaphore - Pointer to the Semaphore that has to
 *                  released.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_SEMAPHORE_ERROR
 *
 * @note Can be called from Initialization, threads, timers
 *       and ISRs.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsSemaphorePut(HALI_OS_HANDLE Semaphore);

/**
 *
 * @Name: haliOsSemaphorePrioritize()
 *
 * @Description: This API places the highest priority thread
 *      suspended for an instance of the semaphore at the front
 *      of the suspension list. All other threads remain in the
 *      same FIFO order they were suspended in.
 *
 * @param Semaphore - Pointer to the Semaphore that has to
 *                  prioritized.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_SEMAPHORE_ERROR
 *
 * @note Can be called from Initialization, threads, timers
 *       and ISRs.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsSemaphorePrioritize(HALI_OS_HANDLE Semaphore);

/**
 *
 * @Name: haliOsSemaphoreInfoGet()
 *
 * @Description: This service retrieves information about the
 *              specified semaphore.
 *
 * @param Semaphore - Pointer to semaphore whose information is
 *                  to be retrieved.
 * @param PtrSemaphoreName - Pointer to destination for the pointer to
 *                the semaphore's name.
 * @param PtrCurrentSemaphoreCountValue - Pointer to destination
 *                                      for the current count of
 *                                      semaphore.
 * @param PtrFirstSuspendedThread - Pointer to destination of
 *                       the first suspended thread on the
 *                       semaphore.
 * @param PtrNumThreadsSuspended - Pointer to destination for
 *                       the number of the threads suspended on
 *                       the semaphore.
 * @param PtrNextSemaphore - Pointer to destination to next
 *                       semaphore handle.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_SEMAPHORE_ERROR
 * @retval #HALI_OS_PTR_ERROR
 *
 * @note Can be called from Initialization, threads, timers
 *       and ISRs.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsSemaphoreInfoGet(HALI_OS_HANDLE Semaphore,
                                      U8 **PtrSemaphoreName,
                                      U32 *PtrCurrentSemaphoreCountValue,
                                      HALI_OS_HANDLE *PtrFirstSuspendedThread,
                                      U32 *PtrNumThreadsSuspended,
                                      HALI_OS_HANDLE *PtrNextSemaphore);


/** @} */

/** @addtogroup MutexApi Mutex
 *  @{ */

//==============================================================================
//                                  Mutex
//==============================================================================
/**
 *
 * @Name: haliOsMutexCreate()
 *
 * @Description: This service creates a mutex for inter-thread mutual exclusion
 *      for resource protection.
 *
 * @param Mutex - Pointer to Mutex to be created.
 * @param PtrMutexName - String name given to Mutex.
 * @param InheritanceOption - Specifies whether or not this mutex supports
 *                 priority inheritance. If this value is
 *                 HALI_OS_PRIORITY_INHERITANCE_ENABLED, then priority
 *                 inheritance is supported. However, if
 *                 HALI_OS_PRIORITY_INHERITANCE_DISABLED is specified,
 *                 priority inheritance is not supported
 *                 by this mutex.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_MUTEX_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 * @retval #HALI_OS_INHERIT_ERROR
 *
 * @note Can be called from Initialization and threads.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsMutexCreate(HALI_OS_HANDLE Mutex,
                                 U8 *PtrMutexName,
                                 HALI_OS_INHERITANCE_OPTION InheritanceOption);

/**
 *
 * @Name: haliOsMutexDelete()
 *
 * @Description: This service deletes the specified mutex. All
 *      threads suspended waiting for the mutex are resumed and
 *      given a #HALI_OS_DELETED return status.
 *
 * @param Mutex - Pointer to Mutex to be deleted.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_MUTEX_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from threads only.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsMutexDelete(HALI_OS_HANDLE Mutex);

/**
 *
 * @Name: haliOsMutexGet()
 *
 * @Description: This service attempts to obtain exclusive
 *      ownership of the specified mutex. If the calling thread
 *      already owns the mutex, an internal counter is
 *      incremented and a successful status is returned. If the
 *      mutex is owned by another thread and this thread is
 *      higher priority and priority inheritance was specified
 *      at mutex create, the lower priority thread's priority
 *      will be temporarily raised to that of the calling
 *      thread.Note that the priority of the lower-priority
 *      thread owning a mutex with priority-inheritance should
 *      never be modified by an external thread during mutex
 *      ownership.
 *
 * @param Mutex - Pointer to the previously created mutex.
 * @param Timeout - Time in ticks for which the caller blocks. A
 *              value of 0 denotes 'no wait' while 0xffffffff
 *              denotes 'wait forever'.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_DELETED
 * @retval #HALI_OS_NOT_AVAILABLE
 * @retval #HALI_OS_WAIT_ABORTED
 * @retval #HALI_OS_MUTEX_ERROR
 * @retval #HALI_OS_WAIT_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 *
 * @note Can be called from Initialization, threads, and
 *       timers.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsMutexGet(HALI_OS_HANDLE Mutex, U32 Timeout);

/**
 *
 * @Name: haliOsMutexPut()
 *
 * @Description: This service decrements the ownership count of
 *      the specified mutex. If the ownership count is zero, the
 *      mutex is made available.If priority inheritance was
 *      selected during mutex creation, the priority of the
 *      releasing thread will be restored to the priority it had
 *      when it originally obtained ownership of the mutex. Any
 *      other priority changes made to the releasing thread
 *      during ownership of the mutex may be undone.
 *
 * @param Mutex - Pointer to the previously created mutex.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_NOT_OWNED
 * @retval #HALI_OS_MUTEX_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from Initialization and threads.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsMutexPut(HALI_OS_HANDLE Mutex);

/**
 *
 * @Name: haliOsMutexPrioritize()
 *
 * @Description: This API places the highest priority thread
 *      suspended for ownership of the mutex at the front of the
 *      suspension list. All other threads remain in the same
 *      FIFO order they were suspended in.
 *
 * @param Mutex - Pointer to the previously created mutex.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_MUTEX_ERROR
 *
 * @note Can be called from Initialization, threads, timers,
 *       and ISRs.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsMutexPrioritize(HALI_OS_HANDLE Mutex);

/**
 *
 * @Name: haliOsMutexInfoGet()
 *
 * @Description: This API retrieves information from the
 *              specified mutex.
 *
 * @param Mutex - Pointer to mutex.
 * @param PtrMutexName - Pointer to destination for the pointer to
 *                the mutex name.
 * @param PtrCurrentOwnershipCount - Pointer to destination for
 *                                  the ownership count of the
 *                                  mutex.
 * @param PtrOwnerThread - Pointer to destination for the owning
 *                       thread pointer.
 * @param PtrFirstSuspendedThread - Pointer to destination for
 *                   the pointer to the thread that is first on
 *                   the suspension list of this mutex.
 * @param PtrNumThreadsSuspended - Pointer to destination for
 *                      the number of threads currently
 *                      suspended on this mutex.
 * @param PtrNextMutex - Pointer to destination for the pointer
 *                     of the next created mutex.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_MUTEX_ERROR
 * @retval #HALI_OS_PTR_ERROR
 *
 * @note Can be called from Initialization, threads, timers,
 *       and ISRs.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsMutexInfoGet(HALI_OS_HANDLE    Mutex,
                                  U8                **PtrMutexName,
                                  U32               *PtrCurrentOwnershipCount,
                                  HALI_OS_HANDLE    *PtrOwnerThread,
                                  HALI_OS_HANDLE    *PtrFirstSuspendedThread,
                                  U32               *PtrNumThreadsSuspended,
                                  HALI_OS_HANDLE    *PtrNextMutex);


/** @} */

/** @addtogroup ThreadApi Thread
 *  @{ */

//==============================================================================
//                               Thread API
//==============================================================================
/**
 *
 * @Name: haliOsThreadCreate()
 *
 * @Description: This service creates an application thread that starts
 *      execution at the specified task entry function. The stack, priority,
 *      preemption-threshold, and time-slice are among the attributes
 *      specified by the input parameters.In addition, the initial execution
 *      state of the thread is also specified.
 *
 * @param Thread - Pointer to thread to be created.
 * @param PtrThreadName - String name of the thread.
 * @param EntryPoint - Pointer to threads entry function.
 * @param InputParameter - A 32-bit value that is passed to the thread
 *                 entry function when it first executes.
 * @param PtrStackStartAddress - Starting address of the stack memory area.
 * @param StackSize - Number bytes in the stack memory area. The
 *                 thread stack area must be large enough to
 *                 handle its worst-case function call nesting and
 *                 local variable usage.
 * @param ThreadPriority -- Numerical priority of thread. Legal values range
 *                 from 0 through 31, where a value of 0 represents
 *                 the highest priority.
 * @param PreemptionThreshold - Highest priority level (0-31) of disabled
 *                 preemption. Only priorities higher than this level
 *                 are allowed to preempt this thread. This value
 *                 must be less than or equal to the specified priority.
 *                 A value equal to the thread priority disables
 *                 preemption-threshold.
 * @param TimeSliceInterval - Number of timer-ticks this thread is allowed to
 *                 run before other ready threads of the same
 *                 priority are given a chance to run. Note that
 *                 using preemption-threshold disables time-slicing.
 *                 Legal time-slices selections range from 0 through
 *                 0xFFFFFFFF. A value of 0 disables time slicing.
 * @param AutoStartOption - Specifies whether the thread starts immediately
 *                 or is placed in a suspended state, upon creation.
 *                 Legal options are TX_AUTO_START (0x01) and
 *                 TX_DONT_START (0x00). If TX_DONT_START is
 *                 specified, the application must later call
 *                 haliOsThreadResume in order for the
 *                 thread to run.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_THREAD_ERROR
 * @retval #HALI_OS_PTR_ERROR
 * @retval #HALI_OS_SIZE_ERROR
 * @retval #HALI_OS_PRIORITY_ERROR
 * @retval #HALI_OS_THRESH_ERROR
 * @retval #HALI_OS_START_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from Initialization and threads
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsThreadCreate(HALI_OS_HANDLE  Thread,
                                  U8*             PtrThreadName,
                                  void(*EntryPoint)(U32),
                                  U32             InputParameter,
                                  void            *PtrStackStartAddress,
                                  U32             StackSize,
                                  U32             ThreadPriority,
                                  U32             PreemptionThreshold,
                                  U32             TimeSliceInterval,
                                  HALI_OS_AUTO_START AutoStartOption);

/**
 *
 * @Name: haliOsThreadDelete()
 *
 * @Description: This service deletes the specified application
 *      thread. Since the specified thread must be in a
 *      terminated or completed state, this service cannot be
 *      called from a thread attempting to delete itself. It is
 *      the application's responsibility to manage the memory
 *      area associated with the thread stack, which is
 *      available after this service completes. In addition, the
 *      application must prevent use of a deleted thread.
 *
 * @param Thread - Pointer to thread to be deleted.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_THREAD_ERROR
 * @retval #HALI_OS_DELETE_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from threads and timers.
 *
 *****************************************************************************/
HALI_OS_STATUS  haliOsThreadDelete(HALI_OS_HANDLE Thread);

/**
 *
 * @Name: haliOsThreadIdentify()
 *
 * @Description: This service returns a pointer to the
 *      currently executing thread. If no thread is executing,
 *      this service returns a null pointer. If this service is
 *      called from an ISR, the return value represents the
 *      thread running prior to the executing interrupt handler.
 *
 * @return  #HALI_OS_HANDLE to the currently executing thread.
 *     If no thread is executing, the return value is 0.
 *
 * @note Can be called from threads and ISRs.
 *
 *****************************************************************************/
HALI_OS_HANDLE haliOsThreadIdentify(void);

/**
 *
 * @Name: haliOsThreadInfoGet()
 *
 * @Description: This service retrieves information about the
 *              specified thread.
 *
 * @param Thread - Pointer to thread whose information is to
 *                 be derived.
 * @param PtrThreadName - Pointer to destination memory where
 *                      the string name of thread will be
 *                      returned.
 * @param PtrThreadState - A value of type THREAD_STATE denoting
 *                       the current state of the thread.
 * @param PtrNumTimesThreadRan - Pointer to destination for the
 *                             thread's run count.
 * @param PtrThreadPriority - Pointer to destination for the
 *                          thread's priority.
 * @param PtrPreemptionThreshold - Pointer to destination for
 *                               the thread's
 *                               preemption-threshold.
 * @param PtrTimeSliceInterval - Pointer to destination for the
 *                             thread's time-slice.
 * @param PtrNextThread - Pointer to destination for next
 *                      created thread pointer.
 * @param PtrNextSuspendedThread - Pointer to destination for
 *                               pointer to next thread in
 *                               suspension list.
 *
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_THREAD_ERROR
 * @retval #HALI_OS_PTR_ERROR
 *
 * @note Can be called from Initialization, threads, timers,
 *       and ISRs.
 *
 *****************************************************************************/
HALI_OS_STATUS  haliOsThreadInfoGet(HALI_OS_HANDLE      Thread,
                                    U8                  **PtrThreadName,
                                    HALI_OS_THREAD_STATE *PtrThreadState,
                                    U32                 *PtrNumTimesThreadRan,
                                    U32                 *PtrThreadPriority,
                                    U32                 *PtrPreemptionThreshold,
                                    U32                 *PtrTimeSliceInterval,
                                    HALI_OS_HANDLE      *PtrNextThread,
                                    HALI_OS_HANDLE      *PtrNextSuspendedThread);

/**
 *
 * @Name: haliOsThreadPreemptionChange()
 *
 * @Description: This service changes the preemption-threshold
 *      of the specified thread. The preemption-threshold
 *      prevents preemption of the specified thread by threads
 *      equal to or less than the preemption-threshold value.
 *      Note that using preemption-threshold disables
 *      time-slicing for the specified thread.
 *
 * @param Thread - Pointer to thread whose preemption threshold
 *               is to be changed.
 * @param NewPreemptionThreshold - New preemption-threshold
 *                               priority level (0-31).
 * @param PtrOldPreemptionThreshold - Pointer to a location to
 *                                  return the previous
 *                                  preemption-threshold.
 *
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_THREAD_ERROR
 * @retval #HALI_OS_THRESH_ERROR
 * @retval #HALI_OS_PTR_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from threads and timers.
 *
 *****************************************************************************/
HALI_OS_STATUS  haliOsThreadPreemptionChange(HALI_OS_HANDLE Thread,
                                             U32 NewPreemptionThreshold,
                                             U32 *PtrOldPreemptionThreshold);

/**
 *
 * @Name: haliOsThreadPriorityChange()
 *
 * @Description: This service changes the priority of the
 *      specified thread. Valid priorities range from 0 through
 *      31, where 0 represents the highest priority level. The
 *      preemption-threshold of the specified thread is
 *      automatically set to the new priority. If a new
 *      threshold is desired, the haliOsThreadPreemptionChange()
 *      service must be used after this call.
 *
 * @param Thread - Pointer to thread whose priority is to be
 *               changed.
 * @param NewPriority - The new priority to be assigned to
 *                    thread.
 * @param PtrOldPriority - Pointer to destination where the old
 *                       priority is returned.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_THREAD_ERROR
 * @retval #HALI_OS_PRIORITY_ERROR
 * @retval #HALI_OS_PTR_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from threads and timers.
 *
 *****************************************************************************/
HALI_OS_STATUS  haliOsThreadPriorityChange(HALI_OS_HANDLE Thread,
                                           U32 NewPriority,
                                           U32 *PtrOldPriority);

/**
 *
 * @Name: haliOsThreadRelinquish()
 *
 * @Description: This service relinquishes processor control
 *      to other ready-to-run threads at the same or higher
 *      priority.
 *
 * @note Can be called from threads only.
 *
 *****************************************************************************/
void haliOsThreadRelinquish(void);

/**
 *
 * @Name: haliOsThreadResume()
 *
 * @Description: This service resumes or prepares for
 *      execution a thread that was previously suspended by a
 *      haliOsThreadSuspend() call. In addition, this service
 *      resumes threads that were created without an automatic
 *      start.
 *
 * @param Thread - Handle to the thread that is to be resumed.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_SUSPEND_LIFTED
 * @retval #HALI_OS_THREAD_ERROR
 * @retval #HALI_OS_RESUME_ERROR
 *
 * @note Can be called from Initialization, threads, timers,
 *       and ISRs
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsThreadResume(HALI_OS_HANDLE Thread);

/**
 *
 * @Name: haliOsThreadSleep()
 *
 * @Description: This service causes the calling thread to
 *      suspend for the specified number of timer ticks. The
 *      amount of physical time associated with a timer tick is
 *      application specific. This service can only be called
 *      only from an application thread.
 *
 * @param NumOsTicks - The number of timer ticks to suspend the
 *              calling application thread, ranging from 0
 *              through 0xFFFFFFFF. If 0 is specified, the
 *              service returns immediately.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_WAIT_ABORTED
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from threads only.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsThreadSleep(U32 NumOsTicks);

/**
 *
 * @Name: haliOsThreadSuspend()
 *
 * @Description: This service suspends the specified
 *      application thread. A thread may call this service to
 *      suspend itself. If the specified thread is already
 *      suspended for another reason, this suspension is held
 *      internally until the prior suspension is lifted. When
 *      that happens, this unconditional suspension of the
 *      specified thread is performed. Further unconditional
 *      suspension requests have no effect. Once suspended, the
 *      thread must be resumed by 'haliOsThreadResume' in order
 *      to execute again.
 *
 * @param Thread - Pointer to application thread that is to be
 *               suspended.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_THREAD_ERROR
 * @retval #HALI_OS_SUSPEND_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from threads and timers.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsThreadSuspend(HALI_OS_HANDLE Thread);

/**
 *
 * @Name: haliOsThreadTerminate()
 *
 * @Description: This service terminates the specified
 *              application thread regardless of whether the
 *              thread is suspended or not. A thread may call
 *              this service to terminate itself. Once
 *              terminated, the thread must be deleted and
 *              re-created in order for it to execute again.
 *
 * @param Thread - Pointer to application thread.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_THREAD_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from threads and timers.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsThreadTerminate(HALI_OS_HANDLE Thread);

/**
 *
 * @Name: haliOsThreadTimeSliceChange()
 *
 * @Description: This service changes the time-slice of the
 *      specified application thread. Selecting a time-slice for
 *      a thread insures that it won't execute more than the
 *      specified number of timer ticks before other threads of
 *      the same or higher priorities have a chance to execute.
 *      Note that using preemption-threshold disables
 *      time-slicing for the specified thread.
 *
 * @param Thread - Pointer to application thread.
 * @param NewTimeSliceInterval - New time slice value. Legal
 *                values include 0 'no time slice' and numeric
 *                values from 1 through 0xFFFFFFFF.
 * @param PtrOldTimeSliceInterval - Pointer to hold the old time
 *                                slice interval.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_THREAD_ERROR
 * @retval #HALI_OS_PTR_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from threads and timers.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsThreadTimeSliceChange(HALI_OS_HANDLE Thread,
                                           U32 NewTimeSliceInterval,
                                           U32 *PtrOldTimeSliceInterval);

/**
 *
 * @Name: haliOsThreadWaitAbort()
 *
 * @Description: This API aborts sleep or any other object
 *      suspension of the specified thread. If the wait is
 *      aborted, a #HALI_OS_WAIT_ABORTED value is returned from
 *      the service that the thread was waiting on. Note that
 *      this service does not release pure suspension that is
 *      made by the tx_thread_suspend service.
 *
 * @param Thread - Pointer to a previously created application
 *               thread.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_THREAD_ERROR
 * @retval #HALI_OS_WAIT_ABORT_ERROR
 *
 * @note Can be called from Initialization, threads, timers,
 *       and ISRs.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsThreadWaitAbort(HALI_OS_HANDLE Thread);

/**
 *
 * @Name: haliOsThreadGetCurrentContext()
 *
 * @Description: This service retrieves information about
 *              whether currently running in a thread or ISR.
 *
 * @retval #HALI_OS_THREAD_CONTEXT Current context is thread context.
 * @retval #HALI_OS_ISR_CONTEXT Current context is ISR context.
 *
 * @note Can be called from Initialization, threads, timers,
 *       and ISRs.
 *
 *****************************************************************************/
HALI_OS_CURRENT_CONTEXT haliOsThreadGetCurrentContext(void);

/** @} */

/** @addtogroup TickApi RTOS Timer Tick
 *  @{ */

/**
 *
 * @Name: haliOsGetMicrosecPerTick()
 *
 * @Description: Returns Micro Second Per Tick.
 *
 * @return The Microsecond-per-tick Value
 *
 * @note Gives system clock information such as micro second
 *       per tick.
 *****************************************************************************/
U32 haliOsGetMicrosecPerTick(void);

/**
 *
 * @Name: haliOsGetUsTimeStamp()
 *
 * @Description: Information about current time stamp in micro seconds since
 *                start of the day.
 *
 * @return Value of current time stamp in micro seconds.
 *
 *****************************************************************************/
U64 haliOsGetUsTimeStamp(void);

/**
 *
 * @Name: haliOsGetTimeStamp()
 *
 * @Description: Information about current time stamp in terms of number of ticks.
 *                The tick is incremented by one each time the timer interrupt
 *                is serviced.
 *
 *                Timing in terms of microseconds of can be calculated using
 *                the below formula,
 *
 * Time in microseconds     =    Timestamp value
 *                   (returned by haliOsGetTimeStamp API)
 *                                     X
 *                        Number of microseconds per tick
 *                   (returned by haliOsGetMicrosecPerTick API)
 *
 * @return Value of current time stamp in terms of number of ticks.
 *
 *****************************************************************************/
U64 haliOsGetTimeStamp(void);

/**
 *
 * @Name: haliOsSetTimeStamp()
 *
 * @Description: Sets time stamp.
 *                Timestamp is represented here in terms of number of ticks.
 *
 *                Timestamp relates to actual time as per below formula,
 *
 * Time in microseconds     =    Timestamp value
 *                   (returned by haliOsGetTimeStamp API)
 *                                     X
 *                        Number of microseconds per tick
 *                   (returned by haliOsGetMicrosecPerTick API)
 *
 * @param TimeStamp - Time stamp to be set.
 *
 *****************************************************************************/
void haliOsSetTimeStamp( U64 TimeStamp );


/**
 *
 * @Name: haliOsGetSystemClock()
 *
 * @Description: Return the current value of the system clock in
 *                terms of the number of milliseconds since the Unix epoch
 *                (midnight Jan 1, 1970 UT).  The returned value will
 *                represent the switch's uptime (number of milliseconds since
 *                power-on) if the system clock has not been initialized at
 *                least once via a call to the haliOsSetSystemClock() API routine.
 *
 * @return The current value of the system clock
 *
 *****************************************************************************/
U64 haliOsGetSystemClock( void );


/**
 *
 * @Name: haliOsSetSystemClock()
 *
 * @Description: Set the current value of the system clock in terms
 *                of the number of milliseconds since the Unix epoch
 *                (midnight Jan 1, 1970 UT).  Until the system clock has been
 *                initialized with at least one call to this API the corresponding
 *                API haliOsGetSystemClock() will return the switch's uptime
 *                (number of milliseconds since power-on).
 *
 * @param SystemClock - The value of the system clock expressed as the number
 *                      of milliseconds since the Unix epoch
 *
 * @param UpdateFwSysClockOnly - If set to #TRUE then the internal firmware clock
 *                               will be set but the OEM routine (oemSetSystemClock())
 *                               will not be called.  This could be used during start
 *                               of day to seed the internal firmware clock with a
 *                               hardware RTC value or during runtime for clock
 *                               skew correction.
 *
 *****************************************************************************/
void haliOsSetSystemClock( U64 SystemClock, BOOL UpdateFwSysClockOnly );

/**
 * @Name:        haliOsTimeUpdtCbRegister()
 *
 * @Description: This function registers callback handler for system time update.
 *               These registered callbacks are called whenever System time is updated.
 *
 * @param[in]    FPtrAppCallback - Callback function pointer (of type PTR_HALI_OS_TIME_UPDT_CB)
 *
 * @param[out]   PtrTimeUpdtHndl - System Time Update handle
 *
 * @retval       HALI_OS_SUCCESS is returned on successful operation.
 * @retval       HALI_OS_NO_MEMORY is returned if memory allocation fails.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsTimeUpdtCbRegister(
                                       PTR_HALI_OS_TIME_UPDT_CB  FPtrAppCallback,
                                       void                      **PtrTimeUpdtHndl );


/**
 * @Name:        haliOsTimeUpdtCbUnRegister()
 *
 * @Description: This function unregisters callback handler for system time update.
 *
 * @param        PtrTimeUpdtHndl - System Time Update handle
 *
 *****************************************************************************/
void haliOsTimeUpdtCbUnRegister( void *PtrTimeUpdtHndl );


/** @} */

/** @addtogroup TimerApi RTOS Timer
 *  @{ */

/**
 *
 * @Name: haliOsTimerActivate()
 *
 * @Description: This service activates the specified application timer. The
 *      expiration routines of timers that expire at the same time
 *      are executed in the order they were activated.
 * @param Timer - Pointer to a previously created application
 *             timer.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_TIMER_ERROR
 * @retval #HALI_OS_ACTIVATE_ERROR
 *
 * @note Can be called from Initialization, threads, timers,
 *       and ISRs
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsTimerActivate(HALI_OS_HANDLE Timer);

/**
 *
 * @Name: haliOsTimerChange()
 *
 * @Description: This service changes the expiration
 *      characteristics of the specified application timer. The
 *      timer must be deactivated prior to calling this service.
 *      A call to the 'haliOsTimerActivate' service is required
 *      after this service in order to start the timer again.
 *
 * @param Timer - Pointer to timer.
 * @param InitialExpirationTicks - Specifies the initial number
 *                  of ticks for timer expiration. Legal values
 *                  range from 1 through 0xFFFFFFFF.
 * @param PeriodicExpirationTicks - Specifies the number of
 *                  ticks for all timer expirations after the
 *                  first. A zero for this parameter makes the
 *                  timer a one-shot timer. Otherwise, for
 *                  periodic timers, legal values range from 1
 *                  through 0xFFFFFFFF.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_TIMER_ERROR
 * @retval #HALI_OS_TICK_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from threads, timers and ISRs.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsTimerChange(HALI_OS_HANDLE Timer,
                                 U32 InitialExpirationTicks,
                                 U32 PeriodicExpirationTicks);

/**
 *
 * @Name: haliOsTimerCreate()
 *
 * @Description: Creates timer.
 *
 * @param Timer - Pointer to timer.
 * @param PtrTimerName - String name of timer.
 * @param PtrTimerFunction - function to call when timer
 *                         expires.
 * @param InputParameter - Input to pass to expiration
 *                 function when timer expires.
 * @param InitialExpirationTicks - Specifies the initial number
 *                 of ticks for timer expiration. Legal values
 *                 range from 1 through 0xFFFFFFFF.
 * @param PeriodicExpirationTicks - Specifies the number of
 *                 ticks for all timer expirations after the
 *                 first. A zero for this parameter makes the
 *                 timer a one-shot timer. Otherwise, for
 *                 periodic timers, legal values range from 1
 *                 through 0xFFFFFFFF.
 * @param AutoStartOption - Determines if the timer is
 *                 automatically activated during creation. If
 *                 this value is TIMER_STATE_ACTIVE(0x01) the
 *                 timer is made active. Otherwise, if the value
 *                 TIMER_STATE_INACTIVE (0x00) is selected, the
 *                 timer is created in a non-active state. In
 *                 this case, a subsequent haliOsTimerActivate()
 *                 service call is necessary to get the timer
 *                 actually started.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_TIMER_ERROR
 * @retval #HALI_OS_TICK_ERROR
 * @retval #HALI_OS_ACTIVATE_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from Initialization and threads
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsTimerCreate(HALI_OS_HANDLE    Timer,
                                 U8                *PtrTimerName,
                                 void              (*PtrTimerFunction)(U32),
                                 U32               InputParameter,
                                 U32               InitialExpirationTicks,
                                 U32               PeriodicExpirationTicks,
                                 HALI_OS_AUTO_START AutoStartOption);

/**
 *
 * @Name: haliOsTimerDeActivate()
 *
 * @Description: This service deactivates the specified
 *      application timer. If the timer is already deactivated,
 *      this service has no effect.
 *
 * @param Timer - The pointer to timer that has to be
 *              deactivated.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_TIMER_ERROR
 *
 * @note Can be called from threads, timers and ISRs.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsTimerDeActivate(HALI_OS_HANDLE Timer);

/**
 *
 * @Name: haliOsTimerDelete()
 *
 * @Description: This service deletes the specified application
 *      timer. It is the application's responsibility to prevent
 *      use of a deleted timer.
 *
 * @param Timer - The pointer to timer that has to be deleted.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_TIMER_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 *
 * @note Can be called from threads.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsTimerDelete(HALI_OS_HANDLE Timer);

/**
 * @Name: haliOsTimerInfoGet()
 *
 * @Description: Get Timer information.
 *
 * @param Timer - Pointer to timer
 * @param PtrTimerName - Pointer to destination for the pointer
 *                     to the timer's name.
 * @param PtrTimerState - Pointer to destination for the timer
 *            active indication. If the timer is inactive or
 *            this service is called from the timer itself, a
 *            TIMER_STATE_INACTIVE value is returned. Otherwise,
 *            if the timer is active, a TX_TRUE value is
 *            returned.
 * @param PtrNumRemainingTimerTicksBeforeExpiry - Pointer to
 *            destination for the number of timer ticks left
 *            before the timer expires.
 * @param PtrIntervalTime - Pointer to destination for the
 *            number of timer ticks that will be used to
 *            automatically reschedule this timer. If the value
 *            is zero, then the timer is a one-shot and won't be
 *            rescheduled.
 * @param PtrNextTimer - Pointer to destination for the pointer
 *                     of the next created application timer.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_TIMER_ERROR
 * @retval #HALI_OS_PTR_ERROR
 *
 *
 * @note Can be called from threads, timers and ISRs.
 *****************************************************************************/
HALI_OS_STATUS haliOsTimerInfoGet(HALI_OS_HANDLE Timer,
                                  U8           **PtrTimerName,
                                  HALI_OS_TIMER_STATE* PtrTimerState,
                                  U32 *PtrNumRemainingTimerTicksBeforeExpiry,
                                  U32          *PtrIntervalTime,
                                  HALI_OS_HANDLE *PtrNextTimer);

/** @} */

/** @addtogroup ObjectAllocApi Object Allocation
 *  @{ */

//==============================================================================
//                                  Generic API
//==============================================================================
/**
 * @Name: haliOsGetSizeofObject()
 *
 * @Description: Gets the size of an object type
 *
 * @param OsObjectType - Type of object declared in enum
 *        OBJECT_TYPE
 *
 * @return Size of the object of object type,
 *          else 0 if OsObjectType is invalid.
 *
 * @note Can be called from threads, timers and ISRs.
 *****************************************************************************/
U32 haliOsGetSizeofObject(HALI_OS_OBJECT OsObjectType);


/**
 * @Name: haliOSAllocateObject()
 *
 * @Description: Allocates objects in desired memory
 *
 * @param MemId - Memory Pool Identifier supplied by user.
 *
 * @param OsObjectType - Type of object declared in enum
 *        OBJECT_TYPE.
 * @return Pointer to object else 0xffffffff is returned if OsObject
 *         can not be allocated.
 *
 * @note Can be called from initialization and threads.
 *****************************************************************************/
HALI_OS_HANDLE haliOSAllocateObject(U8 MemId,
                                    HALI_OS_OBJECT OsObjectType);


/**
 * @Name: haliOsReleaseObject()
 *
 * @Description: Frees Object allocated by
 *                haliOSAllocateObject.
 *
 * @param Object - Pointer to previously allocated memory area.
 *
 * @note Can be called from initialization and threads.
 *****************************************************************************/
void haliOsReleaseObject(HALI_OS_HANDLE Object);


/**
 * @Name: haliOsGetHandleType()
 *
 * @Description: This function returns the type of OS Handle
 *
 * @param OsHandle - OS Handle
 *
 * @retval Handle type
 *          HALI_OS_HANDLE_TYPE_UNKNOWN is returned if invalid handle is passed
 *
 * @note Can be called from threads, timers and ISRs.
 *****************************************************************************/
HALI_OS_HANDLE_TYPE haliOsGetHandleType(HALI_OS_HANDLE OsHandle );
/** @} */

/** @addtogroup Interrupt Interrupt Control
 *  @{ */

/**
 * @Name: haliOsInterruptControl()
 *
 * @Description: Sets the interrupt posture. This API is used
 *              to enable and disable interrupts.
 *
 * @param NewPosture - New interrupt posture.
 *
 * @return #HALI_OS_INTERRUPT_POSTURE - Previous interrupt
 *         posture.
 *
 * @note The caller of this API shall not assume the value of
 *       interrupt posture before calling this function.
 *       Therefore, the caller must store the return value of
 *       this API at the time of changing the interrupt posture
 *       and shall restore the interrupt posture to the previous
 *       value (returned on the first invokation).
 *
 * @note Typically, this API will be used to disable interrupts
 *       to protect access to certain shared resources
 *       (typically global variables and registers). The caller
 *       would then want to enable interrupts after the updation
 *       of shared data is complete.
 *
 * @note The recommended usage of this API is as follows:
 *       + HALI_OS_INTERRUPT_POSTURE oldPosture =
 *       haliOsInterruptControl(HALI_OS_INTERRUPT_DISABLE);
 *       + // Code to access shared resources goes here.
 *       + haliOsInterruptControl(oldPosture);
 *
 * @note Note that the caller does not call
 *       haliOsInterruptControl(HALI_OS_INTERRUPT_ENABLE) to
 *       restore the state of interrupts. Had
 *       #HALI_OS_INTERRUPT_ENABLE been specified, it could
 *       inadvertantly enable interrupts in a nested Disable
 *       interrupts scenario.
 *****************************************************************************/
HALI_OS_INTERRUPT_POSTURE haliOsInterruptControl(HALI_OS_INTERRUPT_POSTURE NewPosture);

/**
 * @Name: haliOsThreadStackErrorNotify()
 *
 * @Description: This function registers thread stack overflow callback
 *                handler. If threadx library is built using
 *                TX_ENABLE_STACK_CHECKING macro switch,
 *                then callback will be registered. Otherwise this function
 *                will return with error, without registering any callback.
 *
 * @param CallbackFunction - Function to be registered as stack
 *                           overflow callback.
 *
 * @retval   HALI_OS_SUCCESS is returned on successful operation.
 * @retval   HALI_OS_FEATURE_NOT_ENABLED is returned otherwise.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsThreadStackErrorNotify(
                                  PTR_HALI_OS_THRD_STK_OVFL_CB CallbackFunction);

/**
 * @Name: haliOsGetThreadStackParams()
 *
 * @Description: This function populates thread stack parameters.
 *
 * @param ThreadHandle - Thread handle.
 *
 * @param PtrThreadParams - Pointer to thread parameters structure.
 *
 * @retval SUCCESS is returned on successful operation.
 *
 *****************************************************************************/
BOOL haliOsGetThreadStackParams(HALI_OS_HANDLE ThreadHandle,
                                PTR_HALI_OS_THREAD_STACK_PARAMS PtrThreadParams);

/** @} */

/** @} */

#ifdef __cplusplus
/* Yes, C++ compiler is present.  Use standard C.  */
}
#endif

#endif
