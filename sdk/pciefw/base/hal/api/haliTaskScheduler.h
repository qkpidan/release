/***************************************************************************
 *                                                                         *
 *  (c) 2021-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliTaskScheduler.h
 *          Title:  Hal Task Scheduler API
 *     Programmer:  Jaideep Aswal
 *  Creation Date:  May 18, 2021
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  03/03/22  SS   DCSG01139997: CSET DCSG01030475: Add support to include
 *                               task scheduler section in coredump
 *  09/27/21  KB   DCSG01046738: Update doxygen documentation
 *  08/17/21  SAN  DCSG01019925: CSET DCSG00944692: Initial version
 *
 *
 * Description
 * ------------
 * The API include file for task scheduler APIs & definitions.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_TASK_SCHEDULER_H
#define _HALI_TASK_SCHEDULER_H


/** Task scheduler function call delay return values */
#define HALI_TASK_SCHEDULE_DELAY_NONE          0
#define HALI_TASK_SCHEDULE_TERMINATE           ((U32)-1)


/**
 *
 * @brief Task function pointer type for scheduling a mini scheduler task.
 *
 * @details:     The function will execute with a cooperative scheduler with,
 *               potentially, numerous other tasks that also need to execute.
 *               Since all scheduled tasks will execute in the same thread,
 *               each one is expected to return within a reasonable amount of
 *               time to avoid starving other tasks. Follow the guidelines below:
 *
 *                - Tasks are only guaranteed to be scheduled after minium requested delay.
 *                  If other tasks consume significant time, these may delay desired
 *                  scheduled time.
 *
 *                - Tasks should perform operations as quickly as possible to ensure control
 *                  is released back to the scheduler in a reasonble time. If any operation
 *                  requires significant time, model the task to return within reasonable
 *                  time & re-schedule itself if required.
 *
 *                - Avoid sleeps if possible & rely on the re-schedule feature instead.
 *                  If any sleep or delay cannot be avoided, these should be minimal time.
 *
 *                - Any mutex used should be guaranteed to be acquired in minimal time.
 *                  Recommendation is to release any mutex prior to returning control
 *                  to the scheduler to avoid issues with other tasks also using the mutex.
 *
 *                - Tasks should not dynamically change thread priority.
 *
 *                - Tasks must properly handle scheduler exit notification & terminate
 *                  as quickly as possible.
 *
 * @param BoolTerminate - FALSE: Task should execute normally
 *                        TRUE: Notifies that the scheduler is exiting, so the task
 *                              should perform any required cleanup and terminate as
 *                              quickly as possible. This indicates the final call for
 *                              the task. In this case, the task may be called prior to
 *                              its desired scheduled time.
 * @param PtrContext - The supplied context when task was initially scheduled. May be NULL.
 *
 * @return The task should return the number of milliseconds to elapse before
 *         the task is allowed to execute again. If the task no longer needs
 *         to execute, it should return HALI_TASK_SCHEDULE_TERMINATE.
 *
 ************************************************************************/
typedef U32 (*FPTR_HALI_TASK_FN)( BOOL BoolTerminate, void *PtrContext );


/**
 *
 * @brief The function pointer type for event callback function.
 *
 * @details:     The function will execute with a cooperative scheduler with,
 *               potentially, numerous other tasks that also need to execute.
 *               Since all scheduled tasks will execute in the same thread,
 *               each one is expected to return within a reasonable amount of
 *               time to avoid starving other tasks. Follow the guidelines below:
 *
 *                - Perform operations as quickly as possible to ensure control is
 *                  released back to the scheduler in a reasonble time. If any operation
 *                  requires significant additional time, schedule another task to
 *                  complete such operations.
 *
 *                - Avoid sleeps & delays if possible. If these cannot be avoided,
 *                  they should be minimal time.
 *
 *                - Any mutex used should be guaranteed to be acquired in minimal time
 *                  and should be released prior to terminating.
 *
 *                - Do not dynamically change thread priority.
 *
 * @param PtrContext - The supplied context when event was registered. May be NULL.
 *
 ************************************************************************/
typedef void (*FPTR_HALI_EVENT_CB_FN)( void *PtrContext );


/** HAL Task Scheduler Status Return Values */
typedef enum _HALI_TASK_SCHEDULER_STATUS
{
    HALI_TASK_SCHEDULER_STATUS_SUCCESS       = 0,    /**< Task scheduled successfully */
    HALI_TASK_SCHEDULER_STATUS_FAILED        = 1,    /**< Failed */
    HALI_TASK_SCHEDULER_STATUS_NULL_PARAM    = 2,    /**< Parameter is NULL */
    HALI_TASK_SCHEDULER_STATUS_INVALID_DATA  = 3,    /**< Invalid data */
    HALI_TASK_SCHEDULER_STATUS_NO_RESOURCE   = 4,    /**< No resource available */
    HALI_TASK_SCHEDULER_STATUS_IN_USE        = 5,    /**< In use */
    HALI_TASK_SCHEDULER_STATUS_NOT_READY     = 6,    /**< Framework not ready */
    HALI_TASK_SCHEDULER_STATUS_MUTEX_FAILURE = 7     /**< Mutex operation failed */
} HALI_TASK_SCHEDULER_STATUS;


/** Opaque Callback object */
typedef struct _HALI_CB_OBJ
{
    U8  EventFlag;                      /**< Store the event flag assigned to this callback */
} HALI_CB_OBJ, *PTR_HALI_CB_OBJ;


/** Enumeration defines priorities for callback execution */
typedef enum _HALI_EVENT_CB_PRIORITY
{
    HALI_EVENT_CB_PRIORITY_LOW         = 0,
    HALI_EVENT_CB_PRIORITY_MED         = 1,
    HALI_EVENT_CB_PRIORITY_HIGH        = 2,
    HALI_EVENT_CB_PRIORITY_MAX         = 3
} HALI_EVENT_CB_PRIORITY;



/* Function prototypes */


/**
 *
 * @Name:  haliTaskSchedulerInitialize
 *
 * @Description: This is a wrapper function to initialize task scheduler thread
 *               related data structure and set up the task scheduler thread.
 *               In case of failure, this function logs an event.
 *
 *****************************************************************************/
void haliTaskSchedulerInitialize( void );


/**
 *
 * @Name:  haliTaskSchedule()
 *
 * @Description: Schedules a new task to execute by the mini-scheduler. The task
 *               is added to the task list & the scheduler is notified to execute
 *               it at the desired time.
 *
 * @param FPtrFn - Pointer to the function to be called when the task is processed
 *                 by mini-scheduler. The function must be of type FPTR_HALI_TASK_FN.
 *                 It should return the number of milliseconds to delay before next
 *                 execution or HALI_TASK_SCHEDULE_TERMINATE to terminate the task.
 * @param PtrContext - Context to pass as an argument to the registered task function.
 *                     May be NULL.
 * @param StartDelayMs - Number of milliseconds to delay before executing the task or
 *                       HALI_TASK_SCHEDULE_DELAY_NONE for immediate execution.
 *
 * @retval HALI_TASK_SCHEDULER_STATUS_SUCCESS - Task was successfully added to task list
 * @retval HALI_TASK_SCHEDULER_STATUS_NOT_READY - Task scheduler thread is not running or
 *                                                getting terminated due to shutdown.
 * @retval HALI_TASK_SCHEDULER_STATUS_NULL_PARAM - Required task function pointer is NULL
 * @retval HALI_TASK_SCHEDULER_STATUS_NO_RESOURCE - Unable to allocate task list object
 * @retval HALI_TASK_SCHEDULER_STATUS_MUTEX_FAILURE - Mutex acquire/release operation failed.
 *
 * @note Function has multiple returns
 * @note This API should be not called from interrupt context
 *
 *****************************************************************************/
HALI_TASK_SCHEDULER_STATUS haliTaskSchedule(
    FPTR_HALI_TASK_FN  FPtrFn,
    void              *PtrContext,
    U32                StartDelayMs
    );


/**
 *
 * @Name:  haliEventCbRegister()
 *
 * @Description: This API register a callback function for an event, which may
 *               be triggered later via haliEventCbTrigger API.
 *               It allocates a memory for callback object and place it to the
 *               destination memory pointer (PtrPtrCb) which may be later used
 *               to trigger the callback and will be freed while de-registering
 *               the callback.
 *
 * @param[in] Priority - Event priority to request. The initial implementation ignores
 *                       this parameter, although any code calling this API should supply
 *                       an appropriate priority as range checking done against PRIORITY_MAX.
 * @param[in] FPtrFn - Function to be called when the event is signaled. The function
 *                     must be of type FPTR_HALI_EVENT_CB_FN (check definition for
 *                     guidelines to follow). It should not be NULL.
 * @param[in] PtrContext - Context to pass as an argument to the registered callback
 *                         function. It may be NULL.
 * @param[out] PtrPtrCb - Opaque pointer to a pointer to a HALI_CB_OBJ structure, which will
 *                        contain the callback object on success.
 *
 * @retval HALI_TASK_SCHEDULER_STATUS_SUCCESS - Callback registered succesfully.
 * @retval HALI_TASK_SCHEDULER_STATUS_NOT_READY - Task scheduler thread is not running or
 *                                                getting terminated due to shutdown.
 * @retval HALI_TASK_SCHEDULER_STATUS_INVALID_DATA - Priority is not within expected range.
 * @retval HALI_TASK_SCHEDULER_STATUS_NULL_PARAM - Required task function pointer or PtrPtrCb is NULL.
 * @retval HALI_TASK_SCHEDULER_STATUS_MUTEX_FAILURE - Mutex acquire/release operation failed
 * @retval HALI_TASK_SCHEDULER_STATUS_NO_RESOURCE - No resource available to register a new CB event.
 *
 * @note Function has multiple returns
 * @note Should be not called from interrupt context
 * @note The returned callback object is opaque & should not be modified
 *
 *****************************************************************************/
HALI_TASK_SCHEDULER_STATUS haliEventCbRegister(
    HALI_EVENT_CB_PRIORITY  Priority,
    FPTR_HALI_EVENT_CB_FN   FPtrFn,
    void                   *PtrContext,
    HALI_CB_OBJ           **PtrPtrCb
    );


/**
 *
 * @Name: haliEventCbTrigger()
 *
 * @Description: This API triggers a registered callback.
 *
 * @param PtrCb - Pointer to a valid callback object
 *
 * @retval HALI_TASK_SCHEDULER_STATUS_SUCCESS - Callback is unregistered succesfully.
 * @retval HALI_TASK_SCHEDULER_STATUS_NOT_READY - Task scheduler thread is not running or
 *                                                getting terminated due to shutdown.
 * @retval HALI_TASK_SCHEDULER_STATUS_NULL_PARAM - Callback object is NULL.
 * @retval HALI_TASK_SCHEDULER_STATUS_FAILED - Event is not registered.
 *
 * @note Function has multiple returns
 * @note May be called from thread or interrupt context
 *
 *****************************************************************************/
HALI_TASK_SCHEDULER_STATUS haliEventCbTrigger(
    HALI_CB_OBJ *PtrCb
    );


/**
 *
 * @Name:  haliEventCbDeRegister()
 *
 * @Description: De-registers a previously registered callback.
 *               Once the event is de-registered, the callback object will no
 *               longer be valid and its resources released.
 *
 * @param PtrCb - Pointer to a valid callback object
 *
 * @retval HALI_TASK_SCHEDULER_STATUS_SUCCESS - Callback is deregistered succesfully.
 * @retval HALI_TASK_SCHEDULER_STATUS_NOT_READY - Task scheduler thread is not running or
 *                                                getting terminated due to shutdown.
 * @retval HALI_TASK_SCHEDULER_STATUS_NULL_PARAM - Callback object is NULL.
 * @retval HALI_TASK_SCHEDULER_STATUS_FAILED - Event is not registered
 * @retval HALI_TASK_SCHEDULER_STATUS_MUTEX_FAILURE - Mutex acquire/release operation failed
 *
 * @note Function has multiple returns
 * @note Should be not called from interrupt context
 * @note De-registering during a callback trigger may result in undefined
 *       behavior, so should be avoided.
 *
 *****************************************************************************/
HALI_TASK_SCHEDULER_STATUS haliEventCbDeRegister(
    HALI_CB_OBJ *PtrCb
    );


/******************************************************************************
 *
 * @Name:   haliTaskSchedulerBuildCoreDumpInfo()
 *
 * @Description: This API dumps the Function pointers of the registered events and
 *               scheduled task under task scheduler to the coredump region of flash.
 *
 * @param  ImageOffset - The offset in the coredump image to the start of the
 *                       task scheduler section.
 * @param  Source - The source requesting the coredump generation.
 *
 * @return U32 - An updated coredump image offset which indicates the end of
 *               the task scheduler section.
 *
 *****************************************************************************/
U32 haliTaskSchedulerBuildCoreDumpInfo( U32 ImageOffset, HALI_COREDUMP_SOURCE Source );


#endif
