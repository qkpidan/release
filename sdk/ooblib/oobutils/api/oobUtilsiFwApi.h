/**
 * @file oobUtilsiFwApi.h
 *
 * @brief Interfaces Between OOB Utilities module and Firmware.
 *
 * @details This file contains interface and data structure definition between OOB
 *          module and Firmware. This includes APIs for fw services that will be
 *          used by OOB Utilities module.
 *
 * @copyright Copyright 2019-2024 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _OOB_UTILS_FW_API_H
#define _OOB_UTILS_FW_API_H

/**
 * @defgroup oobUtilsFwApi Interfaces between OOB Utilities and Firmware
 * @brief    Definitions for APIs and Data Structures between OOB Utilities and Firmware.
 *           This chapter mainly describes initialization related routines of the OOB Utilities Firmware Interface
 *           Modules.
 * @{
 **/


/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

/** It defines the invalid Timer Id */
#define OOB_TIMER_ID_INVALID         (0x0)
#define OOB_PLDM_NVRAM_INFO_SIZE     2    /**< PLDM Nvram Information Size In Bytes */
#define OOB_BRCM_VDM_NVRAM_INFO_SIZE 4    /**< Brcm VDM Nvram Information Size In Bytes */
#define OOB_NVRAM_MCTP_PHYS_TRANSPORT_BINDING_NVRAM_INFO_SIZE  32  /**< MCTP Phy Transport Binding Dynamic Section Size */
#define OOB_NVRAM_MAX_MCTP_PHY_BINDING      4     /**< Max Supported MCTP Physical Binding */
#define OOB_DBG_PRINT_IDX_STR_BIT          (0x80000000)  /**< Print index bit to denote the %s format specifier in the prints */

/*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */

#pragma pack(1)

/** Type of a timer handle used to identify an active timer. */
typedef OOB_U16  OOB_TIMER_ID;
/** Type of a timer handle pointer used to identify an active timer. */
typedef OOB_TIMER_ID *PTR_OOB_TIMER_ID;

/**
 * @brief OOB_TIME_TIMEBASE enum defines the time base used in the timer functions
 */
typedef enum _OOB_TIME_TIMEBASE
{
    OOB_TIME_TIMEBASE_USECS    = 0,    /**< Time is in microseconds */
    OOB_TIME_TIMEBASE_MSECS    = 1,    /**< Time is in milliseconds */
    OOB_TIME_TIMEBASE_SECS     = 2,    /**< Time is in seconds */
    OOB_TIME_TIMEBASE_COUNT
} OOB_TIME_TIMEBASE;

/**
 * @brief OOB_TIMER_TYPE enum defines the oob timer types.
 */
typedef enum _OOB_TIMER_TYPE
{
    OOB_TIMER_TYPE_ONESHOT  = 0, /**< Timer that can be configured to fire once.*/
    OOB_TIMER_TYPE_PERIODIC = 1, /**< Timer that can be configured to fire repeatedly with same interval.*/
    OOB_TIMER_TYPE_COUNT
} OOB_TIMER_TYPE;

/**
 * @brief OOB_TIMER_START_OPERATIONS enum defines number of ways a OOB timer can be started.
 */
typedef enum _OOB_TIMER_START_OPERATIONS
{
    OOB_TIMER_START_NEW_TIMER = 0, /**< Start a new timer*/
    OOB_TIMER_RESTART_TIMER   = 1, /**< Restart a existing timer.*/
    OOB_TIMER_OPS_COUNT
} OOB_TIMER_START_OPERATIONS;

/**
 * @brief OOB Nvram Dynamic Section Type.
 *
 * @note Any new section added here should be added at the end.
 *
 */
typedef enum _OOB_NVRAM_DYN_SECTION_TYPE
{
    OOB_NVRAM_MCTP_PHY_TRANSPORT_BINDING = 0x00, /**< MCTP Nvram Phy Transport Binding Section Type */
} OOB_NVRAM_DYN_SECTION_TYPE;

/**
 * @brief OOB_TIMER_FLAGS structure defines OOB timer flags
 */
typedef struct _OOB_TIMER_FLAGS
{
    OOB_TIMER_TYPE             OobTimerType;          /**< oob timer type as defined by @ref OOB_TIMER_TYPE.*/
    OOB_TIMER_START_OPERATIONS OobTimerStartOps;      /**< Tells how to start a timer as defined by @ref OOB_TIMER_START_OPERATIONS.*/
} OOB_TIMER_FLAGS, * PTR_OOB_TIMER_FLAGS;

/**
 * @brief OOB_DEBUG_FILTER enum defines number of debug filters used by
 *        platform firmware to decide if a debug statement needs to be printed/stored.
 */
typedef enum _OOB_DEBUG_FILTER
{
    OOB_DEBUG_FILTER_NONE     = 0, /**< Indicates that the debug statement doesn't contain importance information.*/
    OOB_DEBUG_FILTER_VERBOSE  = 1, /**< Indicates that the debug statement contains verbose information that is diagnostically helpful.*/
    OOB_DEBUG_FILTER_DEBUG    = 2, /**< Indicates that the debug statement contains information that is diagnostically helpful.*/
    OOB_DEBUG_FILTER_INFO     = 3, /**< Indicates that the debug statement contains general useful information.*/
    OOB_DEBUG_FILTER_WARN     = 4, /**< Indicates that the debug statement contains information that can potentially cause
                                        application oddities, but for it is automatically recovering.*/
    OOB_DEBUG_FILTER_CRITICAL = 5, /**< Indicates that the debug statement contains critical information.*/
    OOB_DEBUG_FILTER_ERROR    = 6, /**< Indicates that the debug statement contains error information.*/
    OOB_DEBUG_FILTER_COUNT,        /**< Indicates total number of OOB debug filter types */
} OOB_DEBUG_FILTER;




/**
 * @brief Memory attributes used by OOB Utils base/app modules - Speed field.
 */
typedef enum  _OOB_MEM_ATTRIBUTE_SPEED
{
    OOB_MEM_ATTR_RESERVED_0           = 0x00, /**< Memory Reserved value for the speed field. */
    OOB_MEM_ATTR_SPEED_FAST           = 0x01, /**< Memory shall be allocated in the fastest memory region. */
    OOB_MEM_ATTR_SPEED_PREFERRED_FAST = 0x02, /**< Memory should be allocated in the fastest memory region if possible. */
    OOB_MEM_ATTR_SPEED_DONT_CARE      = 0x03, /**< Memory shall be allocated in the slow memory region. */
    OOB_MEM_ATTR_SPEED_SLOW           = 0x04, /**< Memory can come from any region. */
} OOB_MEM_ATTRIBUTE_SPEED;

/**
 * @brief Memory attributes used by OOB Utils base/app modules - Allignment field.
 * @note  Alignment values defined below must be power of 2
 */
typedef enum  _OOB_MEM_ATTRIBUTE_ALIGN
{
    OOB_MEM_ATTR_ALIGN_NONE          = 0x00, /**< No alignment requirements on this memory block */
    OOB_MEM_ATTR_ALIGN_4BYTE         = 0x01, /**< Memory block must be at least 4 byte aligned */
    OOB_MEM_ATTR_ALIGN_16BYTE        = 0x02, /**< Memory block must be at least 16 byte aligned */
    OOB_MEM_ATTR_ALIGN_32BYTE        = 0x03, /**< Memory block must be at least 32 byte aligned */
    OOB_MEM_ATTR_ALIGN_2K            = 0x04, /**< Memory block must be at least 2KB aligned */
    OOB_MEM_ATTR_ALIGN_4K            = 0x05, /**< Memory block must be at least 4KB aligned */
    OOB_MEM_ATTR_ALIGN_16K           = 0x06, /**< Memory block must be at least 16KB aligned */
    OOB_MEM_ATTR_ALIGN_32K           = 0x07, /**< Memory block must be at least 16KB aligned */
    OOB_MEM_ATTR_ALIGN_64K           = 0x08, /**< Memory block must be at least 64KB aligned */
} OOB_MEM_ATTRIBUTE_ALIGN;

/**
 * @brief   The OOB_UTC_RESOLUTION enumeration defines UTC resolution
 *          defined in DSP0240 1.0.0
 */
enum _OOB_UTC_RESOLUTION
{
    OOB_UTC_UNSPECIFIED = 0x0, /**< OOB UTC resolution unspecified */
    OOB_UTC_MINUTE      = 0x1, /**< OOB UTC resolution in minutes */
    OOB_UTC_10_MINUTE   = 0x2, /**< OOB UTC resolution in 10 minutes */
    OOB_UTC_HOUR        = 0x3  /**< OOB UTC resolution in hour */
};
/** Defines a type for OOB UTC resolution */
typedef OOB_U8 OOB_UTC_RESOLUTION;

/**
 * @brief   The OOB_TIME_RESOLUTION enumeration defines time resolution
 *          defined in DSP0240 1.0.0
 */
enum _OOB_TIME_RESOLUTION
{
    OOB_TR_MICROSECOND      = 0x0, /**< OOB Time resolution in microseconds */
    OOB_TR_10_MICROSECOND   = 0x1, /**< OOB Time resolution in 10 microseconds */
    OOB_TR_100_MICROSECOND  = 0x2, /**< OOB Time resolution in 100 microseconds */
    OOB_TR_MILLISECOND      = 0x3, /**< OOB Time resolution in Milliseconds */
    OOB_TR_10_MILLISECOND   = 0x4, /**< OOB Time resolution in 10 Milliseconds */
    OOB_TR_100_MILLISECOND  = 0x5, /**< OOB Time resolution in 100 Milliseconds */
    OOB_TR_SECOND           = 0x6, /**< OOB Time resolution in seconds */
    OOB_TR_10_SECOND        = 0x7, /**< OOB Time resolution in 10 seconds */
    OOB_TR_MINUTE           = 0x8, /**< OOB Time resolution in Minutes */
    OOB_TR_10_MINUTE        = 0x9, /**< OOB Time resolution in 10 Minutes */
    OOB_TR_HOUR             = 0xA, /**< OOB Time resolution in Hour */
    OOB_TR_DAY              = 0xB, /**< OOB Time resolution in day */
    OOB_TR_MONTH            = 0xC, /**< OOB Time resolution in Month */
    OOB_TR_YEAR             = 0xD  /**< OOB Time resolution in Year */
};

/** Defines a type for OOB time resolution */
typedef OOB_U8 OOB_TIME_RESOLUTION;

/**
 * @brief OOB_LIB_NVRAM_DETAIL contains information which needs to be retained across OCR
 *        for all oob library.
 */
typedef struct _OOB_LIB_NVRAM_DETAIL
{
    OOB_U8 MctpBindingNvramInfo[OOB_NVRAM_MCTP_PHYS_TRANSPORT_BINDING_NVRAM_INFO_SIZE*OOB_NVRAM_MAX_MCTP_PHY_BINDING];  /**< MCTP Nvram Information */
    OOB_U8 BrcmVdmInfo[OOB_BRCM_VDM_NVRAM_INFO_SIZE];  /**< BRCM VDM Nvram Information */
    OOB_U8 PldmNvramInfo[OOB_PLDM_NVRAM_INFO_SIZE];    /**< PLDM Nvram Information */
} OOB_LIB_NVRAM_DETAIL;

/**
 * @brief OOB_UUID defines the UUID data type format
 *        (version 1 (0001b) ("time based")) as
 *        described in PLDM Base Specification(DSP0240).
 */
typedef struct _OOB_UUID
{
    /** Union of field TimeFormat and 16 byte value. */
    union
    {
        OOB_U8 UUIDValue[16];               /**< OOB UUID value as complete 16 byte value */
        struct
        {
            OOB_U8 TimeLow[4];              /**< OOB Time Low in Time Format */
            OOB_U8 TimeMid[2];              /**< OOB Time Mid in Time Format */
            OOB_U8 TimeHighAndVersion[2];   /**< OOB Time High and version in Time Format */
            OOB_U8 ClockSeqHighAndReserved; /**< OOB clock seq high and reserved in Time Format */
            OOB_U8 ClockSeqLow;             /**< OOB clock seq low in Time Format */
            OOB_U8 Node[6];                 /**< OOB node in Time Format */
        } UUIDTimeFormat;
    } u;
} OOB_UUID, *PTR_OOB_UUID;

/**
 * @brief OOB_UTC_TIME defines the timestamp104 data type format
 *        as described in PLDM Base Specification(DSP0240).
 */
typedef struct _OOB_UTC_TIME
{
    OOB_S16                UTCOffset;          /**< OOB UTC offset in minutes */
    OOB_U8                 MicroSecond[3];     /**< OOB Micro seconds */
    OOB_U8                 Seconds;            /**< OOB Seconds */
    OOB_U8                 Minute;             /**< OOB Minute */
    OOB_U8                 Hour;               /**< OOB Hour */
    OOB_U8                 Day;                /**< OOB Day */
    OOB_U8                 Month;              /**< OOB Month */
    OOB_U16                Year;               /**< OOB Year */
    OOB_TIME_RESOLUTION    TimeResolution : 4; /**< OOB Time resolution */
    OOB_UTC_RESOLUTION     UTCResolution  : 4; /**< OOB UTC resolution */
} OOB_UTC_TIME, *PTR_OOB_UTC_TIME;

/**
 * @brief       FPTR_OOB_TIMER_FUNC defines timer callback function.
 *
 * @param[in]   TimerFuncArg is user-supplied argument used for the timer function.
 *
 * @note        Only one argument is added for timer function to be compatible with platform specific timer functions.
 *              That is, if platform does not support more than one argument for a timer, then library cannot
 *              define multiple arguments and pass them to platform. It is assumed any timer function supports atleast one
 *              argument to process, so defining least number of arguments for library's timer function which is 1 here.
 *
 * @return      None
 */
typedef void (*FPTR_OOB_TIMER_FUNC) (OOB_U32 TimerFuncArg);

/**
 * @brief       Function pointer of type FPTR_OOB_TIMER_START_FUNC is used to start
 *              a timer. Firmware shim layer needs to register an implementation
 *              of this function with the OOB module at the Start of the Day (SOD)
 *              using OobiFwServicesReg() function.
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
 *              supported by firmware, then it should failed the operation with
 *              the return status OOB_STATUS_TIMER_TIMEBASE_NOT_SUPPORTED.
 *
 * @retval      OOB_STATUS_OK (@ref OOB_STATUS)
 * @retval      OOB_STATUS_TIMER_CREATION_FAILED (@ref OOB_STATUS)
 * @retval      OOB_STATUS_TIMER_TYPE_NOT_SUPPORTED (@ref OOB_STATUS)
 * @retval      OOB_STATUS_TIMER_TIMEBASE_NOT_SUPPORTED (@ref OOB_STATUS)
 * @retval      OOB_STATUS_TIMER_ID_NOT_FOUND (@ref OOB_STATUS)
 */
typedef OOB_STATUS (*FPTR_OOB_TIMER_START_FUNC) (FPTR_OOB_TIMER_FUNC FPtrTimerFunc,
                       OOB_U32 TimerFuncArg, OOB_TIMER_FLAGS TimerFlags, OOB_TIME_TIMEBASE TimeBase,
                       OOB_U32 *PtrTimeBaseUnits, PTR_OOB_TIMER_ID PtrTimerId);

/**
 * @brief       Function pointer of type FPTR_OOB_TIMER_STOP_FUNC is used to stop and
 *              deallocate (as applicable) an timer. Firmware shim layer needs to register an
 *              implementation of this function with the OOB module at the Start of
 *              the Day (SOD) using OobiFwServicesReg() function.
 *
 * @param[in]   TimerId is the timer ID that identifies the timer that needs to be stopped
 * @param[in]   NeedToBeDeallocated tells whether the timer need to be deallocated or not.
 *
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
typedef OOB_STATUS (*FPTR_OOB_TIMER_STOP_FUNC) (OOB_TIMER_ID TimerId, OOB_BOOL8 NeedToBeDeallocated);

/**
 * @brief       Function pointer of type FPTR_OOB_TIMER_IS_ACTIVE_FUNC is used to check if
 *              a timer ID is active. Firmware shim layer needs to register an implementation
 *              of this function with the PLDM modeule at the Start of the Day (SOD)
 *              using pldmiFwServicesReg() function.
 *
 * @param[in]   TimerId is the timer ID that identifies the timer that needs to be checked
 *
 * @retval      TRUE                Timer Id is active
 * @retval      FALSE               Timer Id is not active
 */
typedef OOB_BOOL8 (*FPTR_OOB_TIMER_IS_ACTIVE_FUNC) (OOB_TIMER_ID TimerId);

/**
 * @brief       Function pointer of type FPTR_OOB_CUR_TIME_GET_FUNC is used to get the current timestamp
 *              in seconds. Firmware shim layer needs to register an implementation
 *              of this function with the PLDM modeule at the Start of the Day (SOD)
 *              using pldmiFwServicesReg() function.
 *
 * @retval      current timestamp in seconds
 */
typedef OOB_U32 (*FPTR_OOB_CUR_TIME_GET_FUNC) (void);

/** Definition of task argument type */
typedef OOB_U32 TASK_ARG;

/**
 * @brief     FPTR_OOB_TASK_FUNC Definition of task function type
 *
 * @param[in] TaskFuncArg is user-supplied argument and will be passed in the callback function (FPtrTaskFunc).
 *
 * @return    None
 */
typedef void  (*FPTR_OOB_TASK_FUNC) (TASK_ARG TaskFuncArg);

/**
 * @brief     Function pointer of type FPTR_OOB_SCHEDULE_TASK_FUNC is used to schedule a task.
 *            Firmware shim layer will register an implementation of this
 *            function with the OOB module at the Start of the Day (SOD)
 *            using oobiFwServicesReg() function if the firmware has a scheduler.
 *
 * @param[in] FPtrTaskFunc is a function pointer of type @ref FPTR_OOB_TASK_FUNC.
 *            FPtrTaskFunc is function that needs to be scheduled.
 * @param[in] TaskFuncArg is user-supplied argument and will be passed in the callback function (FPtrTaskFunc).
 *
 * @retval    TRUE   - Added the task to the list successfully.
 * @retval    FALSE  - Could not add the Task to the list.

 * @note      Only one argument is added for timer function to be compatible with platform specific timer functions.
 *            That is, if platform does not support more than one argument for a task scheduler, then library cannot
 *            define multiple arguments and pass them to platform. It is assumed any scheduler/task function supports atleast one
 *            argument to process, so defining least number of arguments for library's timer function which is 1 here.
 */
typedef void (*FPTR_OOB_SCHEDULE_TASK_FUNC) (FPTR_OOB_TASK_FUNC FPtrTaskFunc, TASK_ARG TaskFuncArg);

/**
 * @brief     Function pointer of type FPTR_OOB_PRINT_FUNC is used for print and formatting.
 *            Firmware shim layer needs to register an implementation of this
 *            function with the OOB module at the Start of the Day (SOD)
 *            using oobFwServicesReg() function.
 *
 * @note      OOB Modules will maintain a table of all pre-formatted strings
 *            that the module can prints. It will pass in the index of the pre-formatted string
 *            to the print-function. Firmware can get the actual string
 *
 * @param[in] PrintIndex is the index of the pre-formatted string that need to printed.
 *            For the prints that contains the %s, the printindex must be
 *            ORed with @ref OOB_DBG_PRINT_IDX_STR_BIT value to denote this print contains string.
 * @param[in] Filter (@ref OOB_DEBUG_FILTER)provide the filter level to allow the
 *            platform to control the print frequency/density.
 * @param[in] SubModule @ref OOB_SUB_MODULE
 * @param[in] ... list of arguments.
 *
 * @note      Number of arguments will be restricted to 4 and all arguments will be
 *            of type @ref OOB_U32.
 *            If the format specifier is %s, Number of arguments is restricted to 1.
 *            For %s the printindex should be ORed with @ref OOB_DBG_PRINT_IDX_STR_BIT.
 *
 * @return    None
 */
typedef void  (*FPTR_OOB_PRINT_FUNC) (OOB_U32 PrintIndex, OOB_SUB_MODULE SubModule, OOB_DEBUG_FILTER Filter, ...);

/**
 * @brief       Function pointer of type FPTR_OOB_MEM_ALLOC_FUNC is used to allocate a block
 *              of memory aligned on the given boundary(Align).
 *              Firmware shim layer needs to register an implementation of this
 *              function with the OOB module at the Start of the Day (SOD)
 *              using OobiFwServicesReg() function.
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
typedef OOB_STATUS (*FPTR_OOB_MEM_ALLOC_FUNC) (OOB_U32 MemSize, OOB_MEM_ATTRIBUTE_ALIGN* PtrMemAlign, OOB_MEM_ATTRIBUTE_SPEED MemAttr,
                                             void** MemAddr);

/**
 * @brief       Function pointer of type FPTR_OOB_MEM_FREE_FUNC is used to free a previously
 *              allocated memory block. Firmware shim layer needs to register an implementation of this
 *              function with the OOB Module at the Start of the Day (SOD)
 *              using oobFwServicesReg() function
 *
 * @param[in]   PtrMem is the pointer of the memory that needs to be freed.
 *
 * @return      None
 */
typedef void (*FPTR_OOB_MEM_FREE_FUNC) (void *PtrMem);

/**
 * @brief     Function pointer of type FPTR_OOB_ASSERT_FAILED_FUNC is called when an assertion fails.
 *            It will print FaultId and halt the system.Firmware shim layer needs to register an
 *            implementation of this function with the OOB module at the Start of the Day (SOD)
 *            using oobFwServicesReg() function.
 *
 * @param[in] FaultId   is the unique identifier of the fault that triggers the assertion.
 * @param[in] SubModule BitMap containing details of submodules which needs to dump data
 * @param[in] PtrFaultArg  contains a pointer to fault specific data which can be
                           used for further debugging.
 *
 * @return    None
 */
typedef void (*FPTR_OOB_ASSERT_FAILED_FUNC)(OOB_U32 FaultId, OOB_U32 SubModule, void* PtrFaultArg);

/**
 * @brief       Function pointer of type FPTR_OOB_GEN_CRC32_SEED_FUNCwill generate a 32-bit
 *              CRC byte for the given buffer.  The "standard" polynomial id used
 *              (whatever that is!!). The starting CRC is passed in.
 *
 * @param[in]   Buff               Pointer to buffer for which Crc needs to be generated.
 * @param[in]   Len                Length of the bugger.
 * @param[in]   Crc                The starting Crc that is passed in.
 *
 * @retval                         Crc value.
 */
typedef OOB_U32 (*FPTR_OOB_GEN_CRC32_SEED_FUNC) (void *Buff, OOB_U32 Len, OOB_U32 Crc);

/**
 * @brief     Function pointer of type FPTR_OOB_NVRAM_INFO_GET_FUNC fetch the NVRAM
 *            information for various OOB Modules from the platform firmware
 *
 * @param[out] PtrDst    is the destination address
 * @param[in]  Offset    in the NVRAM OOB Lib Structure
 * @param[in]  Size      Number of bytes need to be copied from Offset to PtrDst.
 *
 * @retval      OOB_STATUS_OK (@ref OOB_STATUS)
 * @retval      OOB_STATUS_ERROR (@ref OOB_STATUS)
 */
typedef OOB_STATUS (*FPTR_OOB_NVRAM_INFO_GET_FUNC) (void *PtrDst, OOB_U32 Offset, OOB_U32 Size);

/**
 * @brief     Function pointer of type FPTR_OOB_NVRAM_INFO_SET_FUNC Set the NVRAM
 *            information for various OOB Modules from the platform firmware
 *
 * @param[in] PtrData   is the data address
 * @param[in] Offset    in the NVRAM OOB Lib Structure
 * @param[in] Size      Number of bytes need to be copied from PtrData.
 *
 * @retval      OOB_STATUS_OK (@ref OOB_STATUS)
 * @retval      OOB_STATUS_ERROR (@ref OOB_STATUS)
 */
typedef OOB_STATUS (*FPTR_OOB_NVRAM_INFO_SET_FUNC) (void *PtrData, OOB_U32 Offset, OOB_U32 Size);

/**
 * @brief     Function pointer of type FPTR_OOB_NVRAM_INFO_GET_FUNC fetch the NVRAM
 *            information for various OOB Modules from the platform firmware
 *
 * @param[out] PtrDst   is the destination address
 * @param[in] SecionType @ref OOB_NVRAM_DYN_SECTION_TYPE
 * @param[in] Offset    in the NVRAM OOB Lib Structure
 * @param[in] Size      Number of bytes need to be copied from Offset to PtrDst.
 *
 * @retval      OOB_STATUS_OK (@ref OOB_STATUS)
 * @retval      OOB_STATUS_ERROR (@ref OOB_STATUS)
 */
typedef OOB_STATUS (*FPTR_OOB_NVRAM_INFO_DYN_GET_FUNC) (void *PtrDst, OOB_NVRAM_DYN_SECTION_TYPE SectionType, OOB_U32 Offset, OOB_U32 Size);

/**
 * @brief     Function pointer of type FPTR_OOB_NVRAM_INFO_SET_FUNC Set the NVRAM
 *            information for various OOB Modules from the platform firmware
 *
 * @param[in] PtrData   is the data address
 * @param[in] SecionType @ref OOB_NVRAM_DYN_SECTION_TYPE
 * @param[in] Offset    in the NVRAM OOB Lib Structure
 * @param[in] Size      Number of bytes need to be copied from PtrData.
 *
 * @retval      OOB_STATUS_OK (@ref OOB_STATUS)
 * @retval      OOB_STATUS_ERROR (@ref OOB_STATUS)
 */
typedef OOB_STATUS (*FPTR_OOB_NVRAM_INFO_DYN_SET_FUNC) (void *PtrSrc, OOB_NVRAM_DYN_SECTION_TYPE SectionType, OOB_U32 Offset, OOB_U32 Size);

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
typedef OOB_STATUS (*FPTR_OOB_RANDOM_DATA_GET_FUNC) (POOB_U8 PtrRandomDataBuff, OOB_U32 RandomDataSize);

/**
 * @brief      Function pointer of type FPTR_OOB_UUID_GET_FUNC to get the UUID
 *             information for various OOB Modules from the platform firmware
 *
 * @param[out] PtrUUID is a pointer to @ref OOB_UUID structure
 *             which will hold the UUID information
 *
 * @retval     OOB_STATUS_OK (@ref OOB_STATUS)
 * @retval     OOB_STATUS_ERROR (@ref OOB_STATUS)
 */
typedef OOB_STATUS (*FPTR_OOB_UUID_GET_FUNC) (PTR_OOB_UUID PtrUUID);

/**
 * @brief      Function pointer of type FPTR_OOB_TIMESTAMP104_GET_FUNC to get the
 *             timestamp104 information for various OOB Modules from the platform firmware
 *
 * @param[out] PtrUTCTime is a pointer to @ref OOB_UTC_TIME structure
 *             which will hold the timestamp104 information
 */
typedef void (*FPTR_OOB_TIMESTAMP104_GET_FUNC) (PTR_OOB_UTC_TIME PtrUTCTime);

/**
 * @brief   OOB_FW_API_INTERFACE structure contains function pointers that is used
 *          by the OOB module to communicate with the base Firmware for various firmware
 *          services. Firmware Shim module needs to register the implementation of these
 *          function pointers with OOB module at Start Of the Day (SOD) using oobFwServicesReg() API.
 *
 * @note    This approach helps in keeping the OOB and Firmware interface common across
 *          different Firmware implementations.
 */
typedef struct  _OOB_FW_API_INTERFACE
{
    FPTR_OOB_TIMER_START_FUNC              FPtrOobTimerStartFunc;       /**< This function is used to start a timer.*/
    FPTR_OOB_TIMER_STOP_FUNC               FPtrOobTimerStopFunc;        /**< This function is used to stop a active timer.*/
    FPTR_OOB_TIMER_IS_ACTIVE_FUNC          FPtrOobTimerIsActiveFunc;    /**< This function is used to check if the timer is active */
    FPTR_OOB_CUR_TIME_GET_FUNC             FPtrOobCurTimeGetFunc;       /**< This function is used to get the current time in seconds */
    FPTR_OOB_SCHEDULE_TASK_FUNC            FPtrOobScheduleTaskFunc;     /**< This function is used to schedule task.*/
    FPTR_OOB_PRINT_FUNC                    FPtrOobPrintFunc;            /**< This function is used for print and formatting.*/
    FPTR_OOB_MEM_ALLOC_FUNC                FPtrOobMemAllocFunc;         /**< This function is used to allocate memory */
    FPTR_OOB_MEM_FREE_FUNC                 FPtrOobMemFreeFunc;          /**< This function is used to free an allocated memory */
    FPTR_OOB_ASSERT_FAILED_FUNC            FPtrOobAssertFunc;           /**< This function is called when an assertion fails.*/
    FPTR_OOB_GEN_CRC32_SEED_FUNC           FPtrOobGenCrc32SeedFunc;     /**< This function generated crc for data passed */
    FPTR_OOB_NVRAM_INFO_GET_FUNC           FPtrOobNvramInfoGetFunc;     /**< This function is used to fetch the nvram information */
    FPTR_OOB_NVRAM_INFO_SET_FUNC           FPtrOobNvramInfoSetFunc;     /**< This function is used to set the nvram information */
    FPTR_OOB_NVRAM_INFO_DYN_GET_FUNC       FPtrOobNvramInfoDynGetFunc;  /**< This function is used to fetch the dynamic nvram information */
    FPTR_OOB_NVRAM_INFO_DYN_SET_FUNC       FPtrOobNvramInfoDynSetFunc;  /**< This function is used to set the dynamic nvram information */
    FPTR_OOB_RANDOM_DATA_GET_FUNC          FPtrOobRandomDataGetFunc;    /**< This function is used to get the random data for Seed */
    FPTR_OOB_UUID_GET_FUNC                 FPtrOobUUIDGetFunc;          /**< This function is used to get UUID */
    FPTR_OOB_TIMESTAMP104_GET_FUNC         FPtrOobTimestamp104GetFunc;  /**< This function is used to get Timestamp104 */
} OOB_FW_API_INTERFACE, *PTR_OOB_FW_API_INTERFACE;

/*******************************************************************************
 * Public function prototypes from associated C files                          *
 *******************************************************************************
 */

/**
 * @brief       oobiFwServicesReg() is the API function for the Firmware to
 *              register all the Firmware service functions with the OOB module.
 *
 * @param[in]   PtrFwServices pointer of @ref OOB_FW_API_INTERFACE.
 *
 * @retval      OOB_STATUS_OK (@ref OOB_STATUS)
 * @retval      OOB_STATUS_INIT_MODULE_FAILED
 *
 */
OOB_STATUS oobiFwServicesReg(PTR_OOB_FW_API_INTERFACE PtrFwServices);

/**
 * @brief      oobiPrintFmtGet() is an API for Firmware to get the pre-formatted string.
 *
 * @param[in]  PrintIndex is the index of the pre-formatted string that need to return.
 * @param[out] Ptrfmt is pointer of the pre-formatted string.
 *
 * @retval      OOB_STATUS_OK (@ref OOB_STATUS)
 * @retval      OOB_STATUS_FMTSTRING_INVALID_INDEX (@ref OOB_STATUS)
 */
OOB_STATUS oobiPrintFmtGet(OOB_U32 PrintIndex, char ** Ptrfmt);

/**
 * @brief      oobiPrintNumArgsGet() is an API for Firmware to get number of arguments required
 *             for a pre-formatted string identified by PrintIndex.
 *
 * @param[in]  PrintIndex is the identifier of the pre-formatted string.
 * @param[out] PtrNumArgs is output parameter to get the number of arguments required
 *             for a pre-formatted string.
 *
 * @retval     OOB_STATUS_OK (@ref OOB_STATUS)
 * @retval     OOB_STATUS_FMTSTRING_INVALID_INDEX (@ref OOB_STATUS)
 */
OOB_STATUS oobiPrintNumArgsGet(OOB_U32 PrintIndex, OOB_U32 *PtrNumArgs);

/**
 * @brief     oobiPrintGetNumEntries() is an API for Firmware to get the number of entries
 *            part of oob library print-format-table.
 *
 * @param[in] PtrNumEntries  is the number of entries part of oob library print-format-table.
 *
 * @return     None
 */
void oobiPrintGetNumEntries(OOB_U32* PtrNumEntries);

/**
 * @brief     oobiPrintFmtTableGet() is an API for Firmware to get the access to entire
 *            print-format-table that PLDM will use to keep all pre-formatted strings.
 *
 * @param[in] PtrPrintFmtTable is base address of print-format-table that OOB will
 *            use to keep all pre-formatted strings.
 * @param[in] PtrNumEntries is total number of pre-formatted strings.
 * @param[in] PtrPrintFmtTableSize is size in bytes of print-format-table
 *             pointed by PtrPrintFmtTable.
 *
 * @return     None
 */
void oobiPrintFmtTableGet(OOB_U8*** PtrPrintFmtTable, OOB_U32* PtrNumEntries, OOB_U32* PtrPrintFmtTableSize);

/**
 * @brief     oobiArgsFmtTableGet() is an API for Firmware to get the access to entire
 *            Argument-format-table that OOB will use to keep all pre-formatted strings.
 *
 * @param[in] PtrArgsTable is base address of args-format-table that OOB will
 *             use to keep all pre-formatted Arguments.
 *
 * @return    None
 */
void oobiArgsFmtTableGet(OOB_U32** PtrArgsTable);

/**
 * @brief      oobiDumpMemoryBytes() dumps given memory block.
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
void oobiDumpMemoryBytes(void *Addr, OOB_U32 CountBytesToDump);

#pragma pack()
/** @} oobUtilsFwApi*/
#endif // _OOB_UTILS_FW_API_H

