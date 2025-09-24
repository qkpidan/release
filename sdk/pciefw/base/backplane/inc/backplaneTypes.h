/***************************************************************************
 *                                                                         *
 *  (c) 2018-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  backplaneTypes.h
 *          Title:  Include file for backplane support
 *     Programmer:  Srinivas Desai
 *  Creation Date:  December 21, 2018
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  06/16/22  RS    DCSG01219996: Moved some definitions to public API header
 *  02/20/22  SS    DCSG01129873: Add gpioDirection to ISTWI element Config Page
 *  01/21/22  SR    DCSG01115761: Add a macro for GPIO expander output port register
 *  09/22/21  SR    DCSG00952830: Increase Event mask to include up to 9 stations
 *  05/10/21  SR    DCSG00920492: Add a variable to hold currently active 2W mux channel
 *  02/23/21  SYI   DCSG00916308: Add DebounceDelayTimeMs used by VPP in BPLANE_CONNECTOR
 *  01/25/21  KD    DCSG00815474: Add bplane platform reserved element size definitions
 *  11/06/20  DC    DCSG00370443: Enhance I2C arb lost recovery for platform
 *                  with I2C mux to backplane
 *  05/26/20  SR    DCSG00114471: Added a bplane level mutex in BPLANE_INFO
 *  12/15/19  VP    PEXSW-1312: Add FSM and connection state structs
 *  12/04/19  VP    PEXSW-1537: Add hot-plug interrupt tracking counters
 *  11/04/19  VP    PEXSW-1386: Update for PCIe reset delay, interrupt mode
 *  10/14/19  VP    PEXSW-1458: Remove global tracking of VMD state in BP struct
 *  10/09/19  VP    PEXSW-1455: Add new state to track when probe is in progress
 *  09/15/19  VP    PEXSW-1420: Remove unsafe BP function pointer macros
 *  09/04/19  VP    PEXSW-1397: Add new side-band types to support BP auto probe
 *                  and RefClk control on the connectors
 *  07/19/19  VP    PEXSW-1319: Add define for backplane main thread exit delay
 *  07/15/19  VP    PEXSW-1311: Updates to parse the Flags field in Page 0xE01B
 *  07/11/19  VP    PEXSW-1304: Updates for new deferred task scheduling model
 *  06/13/19  SH    PEXSW-1103: Added I2CHP BP support
 *  06/16/19  VP    PEXSW-610:  Add new callback function to retrieve backplane
 *                  specific slot information. Move BPLANE_TYPE_* to Api header.
 *  01/05/16  VP    PEXSW-1170: Added utility macros to look up
 *                  backplane-specific callback functions.
 *  03/27/19  VP    PEXSW-972:  Updated connector element data structure
 *                  to controller slave address from XML.
 *  01/30/19  SRD   PEXSW-801:  Defined time-to-tick conversion macros
 *  01/24/19  SRD   PEXSW-508:  Added new function fields for LED control
 *                  callback registration.
 *  01/23/19  SRD   PEXSW-373:  Added support for surprise add/remove of drive on
 *                              UBM backplane
 *  01/09/19  SRD   PEXSW-416:  Added GPIO expander register definitions
 *                  and new backplane support functions.
 *  12/21/18  SRD   PEXSW-50:   Initial version
 *
 * Description
 * ------------
 *  This file contains structure declarations and utilities for backplane module
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _BACKPLANETYPES_H
#define _BACKPLANETYPES_H

#include "basetype.h"
#include "haliApi.h"


/* Platform configuration page element size */
#define BPLANE_PLATFORM_ELEMENT_ID_SIZE              (0x02)
#define BPLANE_PLATFORM_ELEMENT_ADDRESS_SIZE         (0x01)
#define BPLANE_PLATFORM_ELEMENT_CHANNEL_SIZE         (0x01)
#define BPLANE_PLATFORM_ELEMENT_GPIOPIN_SIZE         (0x01)
#define BPLANE_PLATFORM_ELEMENT_GPIO_DIRECTION_SIZE  (0x01)
#define BPLANE_PLATFORM_ELEMENT_RESV_SIZE            (0x02)


/* Connector configuration page elements size */
#define BPLANE_DEFAULT_CONFIG_PAGE_DWORD_BOUNDARY    (0x08)
#define BPLANE_CONNECTOR_ELEMENT_TEXT_LEN_SIZE       (0x01)
#define BPLANE_CONNECTOR_ELEMENT_START_LANE_SIZE     (0x01)
#define BPLANE_CONNECTOR_ELEMENT_LANE_WIDTH_SIZE     (0x01)
#define BPLANE_CONNECTOR_ELEMENT_BPLANE_TYPE_SIZE    (0x01)
#define BPLANE_CONNECTOR_ELEMENT_CNTLR_ADDR_SIZE     (0x01)
#define BPLANE_CONNECTOR_ELEMENT_FLAGS_SIZE          (0x02)
#define BPLANE_CONNECTOR_ELEMENT_RST_DELAY_SIZE      (0x02)
#define BPLANE_CONNECTOR_ELEMENT_CONFIG_RESV1_SIZE   (0x01)
#define BPLANE_CONNECTOR_ELEMENT_DEBOUNCE_DELAY_SIZE (0x02)
#define BPLANE_CONNECTOR_ELEMENT_SIDEBAND_TYPE_SIZE  (0x01)
#define BPLANE_CONNECTOR_ELEMENT_MUX_CHANNEL_SIZE    (0x01)
#define BPLANE_CONNECTOR_ELEMENT_ISTWI_ID_SIZE       (0x02)
#define BPLANE_CONNECTOR_ELEMENT_GPIO_POS_SIZE       (0x01)
#define BPLANE_CONNECTOR_ELEMENT_RESERVED_BYTES      (0x03)

/* Backplane thread macros */
#define BPLANE_THREAD_STR_MAX                        (0x28)
#define BPLANE_THREAD_NOT_CREATED                    (0x00)
#define BPLANE_THREAD_RUNNING                        (0x01)
#define BPLANE_THREAD_EXITING                        (0x02)

#define BPLANE_THREAD_DEFER_TASK_STACK_SIZE          (0x1000)
#define BPLANE_WAIT_THREAD_DELAY_US                  (0x3E8)
#define BPLANE_THREAD_PRIORITY_LOW                   (31)

#define BPLANE_DEFER_TASK_DELAY_NONE                 (0)
#define BPLANE_DEFER_TASK_DELAY_1MS                  (1)
#define BPLANE_DEFER_TASK_TERMINATE                  ((U32)-1)

/* Backplane thread delay (in msecs) used when destroying threads */
#define BPLANE_THREAD_EXIT_DELAY_MS                  (2)

#define BPLANE_THREAD_SLEEP_INTERVAL_MS              TIME_MS_TO_TICKS(5)
#define BPLANE_PROBE_SLEEP_INTERVAL_MS               TIME_MS_TO_TICKS(200)

/* Backplane thread events */
#define BPLANE_INT_EVENT_NONE                        (0)
#define BPLANE_INT_EVENT_EXIT                        ((U32)1 << 0)
#define BPLANE_INT_EVENT_DRIVE_STATUS_CHANGE         ((U32)1 << 1)
#define BPLANE_INT_EVENT_DEFERRED_TASK               ((U32)1 << 2)

/* PCA9555 GPIO Expander register info */
#define GPIO_EXPANDER_INPUT_PORT_REGISTER            (0x00)
#define GPIO_EXPANDER_OUTPUT_PORT_REGISTER           (0x01)
#define GPIO_EXPANDER_CONFIG_REGISTER                (0x03)
#define GPIO_EXPANDER_WRITE_CONFIG_SIZE              (0x02)
#define GPIO_EXPANDER_READ_CONFIG_SIZE               (0x01)

/* Side band signal type */
#define BPLANE_SIDEBAND_SIGNAL_INVALID               (0xFF)

/* ISTWI operation directions */
#define BPLANE_ISTWI_WRITE_OPERATION                 (0x00)
#define BPLANE_ISTWI_READ_OPERATION                  (0x01)

/* ISTWI component types */
#define BPLANE_ISTWI_MUX                             (0x01)
#define BPLANE_ISTWI_GPIO_EXPANDER                   (0x02)
#define BPLANE_ISTWI_CLOCK_BUFFER                    (0x03)
#define BPLANE_ISTWI_TYPE_START_POS                  (0x08)
#define BPLANE_ISTWI_TYPE_WIDTH                      (0x08)

/* 2w reset gpio toggle delay in MS */
#define BPLANE_TOGGLE_DELAY_INIT_VALUE               (0)
#define BPLANE_TOGGLE_DELAY_2MS                      (2)
#define BPLANE_TOGGLE_DELAY_3MS                      (BPLANE_TOGGLE_DELAY_2MS + 1)

#define INVALID_START_LANE                           (0xFF)

#define INVALID_GPIO_PIN_POS                         (0xFF)

/* Utility macros */
#define BPLANE_GET_ALL_ONES(Width)                  ( (1 << (Width)) - 1)
#define BPLANE_EXTRACT_BITS(Num, Pos, Width)        (  ((Num) & (BPLANE_GET_ALL_ONES(Width) << (Pos))) >> (Pos) )
#define BPLANE_ZERO_MEMORY(Ptr, Size)               (memset ((Ptr), 0U, (Size)))
#define BPLANE_ROUND_UP_NUM(Num, Boundary)          ( ((Num) % (Boundary) == 0) ? (Num) :         \
                                                      ((Num) + ((Boundary) - (Num) % (Boundary))) \
                                                    )
#define BPLANE_IS_VALID_ISTWI_ID(IstwiId)           ( BPLANE_EXTRACT_BITS(IstwiId, BPLANE_ISTWI_TYPE_START_POS, BPLANE_ISTWI_TYPE_WIDTH) == BPLANE_ISTWI_MUX           || \
                                                      BPLANE_EXTRACT_BITS(IstwiId, BPLANE_ISTWI_TYPE_START_POS, BPLANE_ISTWI_TYPE_WIDTH) == BPLANE_ISTWI_GPIO_EXPANDER || \
                                                      BPLANE_EXTRACT_BITS(IstwiId, BPLANE_ISTWI_TYPE_START_POS, BPLANE_ISTWI_TYPE_WIDTH) == BPLANE_ISTWI_CLOCK_BUFFER     \
                                                    )
#define BPLANE_GET_BIT(bitPos, dataByte)            (((dataByte) & (1UL << (bitPos))) >> (bitPos))

#define BPLANE_START_LANE_MASK_CLEAR_ALL(mask)      do { \
                                                    (mask).LaneMask[0] = 0; \
                                                    (mask).LaneMask[1] = 0; \
                                                    (mask).LaneMask[2] = 0; \
                                                    (mask).LaneMask[3] = 0; \
                                                    (mask).LaneMask[4] = 0; \
                                                    } while (0)

#define BPLANE_START_LANE_MASK_TEST_ANY(mask)       ( ((mask).LaneMask[0] != 0) ||      \
                                                      ((mask).LaneMask[1] != 0) ||      \
                                                      ((mask).LaneMask[2] != 0) ||      \
                                                      ((mask).LaneMask[3] != 0) ||      \
                                                      ((mask).LaneMask[4] != 0) )

#define BPLANE_START_LANE_MASK_TEST(mask,lane)      ( (mask).LaneMask[ (lane) / 32 ] & \
                                                    ((U32)1 << ((lane) % 32)) )

#define BPLANE_START_LANE_MASK_CLEAR(mask,lane)     ( (mask).LaneMask[ (lane) / 32 ] &= \
                                                     ~((U32)1 << ((lane) % 32)) )

#define BPLANE_START_LANE_MASK_SET(mask,lane)       ( (mask).LaneMask[ (lane) / 32 ] |= \
                                                    ((U32)1 << ((lane) % 32)) )

#define BPLANE_TIME_IS_EXCEEDED(oldTicks, newTicks, compInSec)     \
                ( ((newTicks).Value - (oldTicks).Value) >= TIME_SEC_TO_TICKS(compInSec) )

#define BPLANE_TIME_IS_EXCEEDED_INMS(oldTicks, newTicks, compInMs)     \
                ( ((newTicks).Value - (oldTicks).Value) >= TIME_MS_TO_TICKS(compInMs) )

/* Attention and Power Indicator bits of Slot Status and Control Reg */
#define AI_PI_STATE_OFF                      ( 0x0F )
#define AI_PI_STATE_ON                       ( 0x0D )
#define AI_PI_STATE_1HZ_BLINK                ( 0x05 )
#define AI_PI_STATE_4HZ_BLINK                ( 0x07 )
#define AI_PI_OFFSET                         ( 0x06 )

#define AI_STATE_ON                          ( 0x01 )
#define AI_STATE_4HZ_BLINK                   ( 0x02 )
#define AI_STATE_OFF                         ( 0x03 )
#define AI_STATE_RESERVED                    ( 0x00 )
#define LED_STATUS_MASK                      ( 0xF )
#define LED_PCIE_STD_STATUS_MASK             ( 0x3 )

/* NPEM Register Information */
#define NPEM_IS_OK_ON(RegValue)              (((RegValue) & (1 << 2)) != 0)
#define NPEM_IS_LOCATE_ON(RegValue)          (((RegValue) & (1 << 3)) != 0)
#define NPEM_IS_FAIL_ON(RegValue)            (((RegValue) & (1 << 4)) != 0)
#define NPEM_IS_REBUILD_ON(RegValue)         (((RegValue) & (1 << 5)) != 0)

/*************************************************************************
 * Deferred task function pointer type for scheduling a task. The function
 * should follow the parameters & guidelines below:
 *
 * Description: The function will execute in a low priority backplane thread
 *              context. The same backplane thread is also used by several
 *              other blocks within the backplane module requiring delayed
 *              callback services. Hence this function MUST complete its
 *              processing within a reasonable amount of time to avoid
 *              starving other pending tasks. In case the processing will
 *              consume significant time, then the function needs to be
 *              designed to sequence the processing in smaller blocks
 *              (state machine approach is one way) so that each block
 *              will complete within reasonable time and then re-schedule
 *              itself to transition to the next state.
 *
 * param BoolTerminate - FALSE: if task should execute normally
 *                       TRUE:  if the function is called because the task
 *                              thread is exiting. This will be the final
 *                              call so the task should perform any cleanup.
 *                              In this case, task may execute prior to its
 *                              scheduled time.
 * param PtrContext - The supplied context when task was initially scheduled
 *
 * return The task should return the number of milliseconds to elapse before
 *        the task is allowed to execute again. If the task no longer needs
 *        to execute, it should return BPLANE_DEFER_TASK_TERMINATE.
 ************************************************************************/
typedef U32
        (*FPTR_BPLANE_TASK_FN)(
            BOOL BoolTerminate,
            void *PtrContext);

typedef BPLANE_STATUS
        (*PTR_SET_LED_FUNC)(
            void *PtrConnector,
            U8 LaneNum,
            UL64 LedState);

typedef BOOL
        (*PTR_GET_LED_FUNC)(
            void *PtrConnector,
            U8 LaneNum,
            UL64 *PtrLedState);

typedef void
        (*PTR_BRING_UP_FUNC)(
            void *PtrConnector);

typedef void
        (*PTR_BRING_DOWN_FUNC)(
            void *PtrConnector);

typedef U8
        (*PTR_CALC_CHECKSUM_FUNC)(
            U8 *PtrBuffer,
            U32 BuffSize,
            U8 Seed);

typedef BPLANE_STATUS
        (*PTR_HANDLE_DRIVE_STATUS_CHANGE)(
            void *PtrConnector);

typedef BPLANE_STATUS
        (*PTR_UPDATE_LED_STATE_CACHE)(
            void            *PtrConnector,
            U32             StartLane,
            UL64            LedStateToUpdate,
            BPLANE_LED_CONTROL_SOURCE Source);

typedef BPLANE_STATUS
        (*PTR_WRITE_LED_STATE_ON_BACKPLANE)(
            void *PtrConnector,
            U32   StartLane,
            BPLANE_LED_CONTROL_SOURCE Source);

typedef BPLANE_DRIVES_TYPE
        (*PTR_GET_DRIVE_TYPE_INSTALLED)(
            void *PtrConnector,
            U32 StartLane);

typedef BPLANE_STATUS
        (*PTR_GET_SLOT_INFO)(
            void * PtrConnector,
            U32 StartLane,
            PTR_BPLANE_SLOT_INFO PtrSlotInfo);

typedef BOOL
        (*PTR_RESET_BACKPLANE_CONTROLLER)(
            void * PtrConnector,
            void * PtrContext);

/*****************************************
 * Finite State Machine Definitions
 ****************************************/
typedef void (*FPTR_BPL_FSM_FN)(void *obj, int event);

// State Machine function to state decode
typedef struct _BPL_FSM_TABLE
{
    FPTR_BPL_FSM_FN Fsm;     /**< state machine function */
    char            *State;  /**< human readable state name */
}BPL_FSM_TABLE, *PTR_BPL_FSM_TABLE;

typedef struct _BPLANE_FUNCTIONS
{
    PTR_SET_LED_FUNC                 PtrBplaneSetLed;                   /**< Function to set LED state                            */
    PTR_GET_LED_FUNC                 PtrBplaneGetLed;                   /**< Function to get LED state                            */
    PTR_BRING_DOWN_FUNC              PtrBplaneBringDownHfc;             /**< Function to free up the managed HFC                  */
    PTR_BRING_UP_FUNC                PtrBplaneBringUpHfc;               /**< Function to bring up the HFC                         */
    PTR_CALC_CHECKSUM_FUNC           PtrBplaneCalculateChecksum;        /**< Function to calculate the checksum                   */
    PTR_HANDLE_DRIVE_STATUS_CHANGE   PtrHandleDriveStatusChange;        /**< Function to handle drive state change on hotplug     */
    PTR_UPDATE_LED_STATE_CACHE       PtrBplaneUpdateCacheLedState;      /**< Function to update LED state of the drive            */
    PTR_WRITE_LED_STATE_ON_BACKPLANE PtrBplaneWriteCacheLedState;       /**< Function to write updated LED state on the backplane */
    PTR_GET_DRIVE_TYPE_INSTALLED     PtrBplaneGetDriveTypeInstalled;    /**< Function to get the drive type install               */
    PTR_GET_SLOT_INFO                PtrBplaneGetSlotInfo;              /**< Function to retrieve backplane slot specific information */
    PTR_RESET_BACKPLANE_CONTROLLER   PtrBplaneResetController;          /**< Function to reset backplane controller */
}BPLANE_FUNCTIONS, *PTR_BPLANE_FUNCTIONS;

typedef enum _BPLANE_TASK_CONTEXT
{
    BPLANE_INIT_CONTEXT,                    /**< Backplane initialization context @ sod */
    BPLANE_HOST_LED_CONTROL_CONTEXT,        /**< Backplane host LED control (VMD,NPEM,SES..) context */
    BPLANE_DRIVE_STATE_CHANGE_CONTEXT       /**< Backplane drive status change (push/pull) handling context */
} BPLANE_TASK_CONTEXT;

typedef enum _BPLANE_RESET_STATE
{
    BPLANE_NO_RESET_OR_RESET_DONE_STATE,       /**< NO reset in progress or Reset is done */
    BPLANE_RESET_STARTED_TIMER_ACTIVE_STATE,   /**< Reset started .Toggle timer is activated */
    BPLANE_RESET_DONE_SWITCH_I2C_RESET_START   /**< Timer's job is done GPIO De-asserted .Atlas i2c interface reset yet to start */
} BPLANE_RESET_STATE;

typedef enum _BPLANE_RESET_LEVEL
{
    BPLANE_ON_CHIP_I2C_CORE_RESET,                  /**< Reset only on chip I2c core  */
    BPLANE_ISTWI_MUX_AND_ON_CHIP_I2C_CORE_RESET     /**< Reset i2c mux (if supported) in addition with on chip I2c core */
} BPLANE_RESET_LEVEL;

typedef enum _BPLANE_RECOVERY_STATUS
{
    BPLANE_RECOVERY_SUCCESS,                         /**< Recovery Success */
    BPLANE_RECOVERY_FAILED,                          /**< Recovery failed */
    BPLANE_RECOVERY_ERROR_NULL_CONNECTOR,            /**< NULL PTR_BPLANE_CONNECTOR passed */
    BPLANE_RECOVERY_ERROR_UNSUPPORTED_RESETLEVEL,    /**< Unsupported ResetLevel passed */
    BPLANE_RECOVERY_ERROR_INCORRECT_SIDEBAND_CONFIG, /**< Sideband signal element is not properly configured */
    BPLANE_RECOVERY_ERROR_NO_ISTWI_MUX               /**< ISTWI mux is not available on this platform */
} BPLANE_RECOVERY_STATUS;

typedef enum _BPLANE_DELAY_TIMER_STATE
{
    BPLANE_DELAY_TIMER_STATE_DEACTIVE,               /**< Timer deactive state */
    BPLANE_DELAY_TIMER_STATE_ACTIVE                  /**< Timer active state */
} BPLANE_DELAY_TIMER_STATE;

typedef struct _BPLANE_CONNECTOR
{
    GEN_LIST_NODE              ListNode;                            /**< Node in the connectors list               */
    U8                         CommunicationMode;                   /**< Mode of communication,2-Wire or GPIO      */
    U8                         ConnectorNameLen;                    /**< Length of connector name                  */
    U8                         StartLane;                           /**< Starting lane of this connector           */
    U8                         ConnectorWidth;                      /**< Lane width of this connector              */
    BPLANE_TYPE                BplaneType;                          /**< Type of backplane connected               */
    U8                         ControllerAddr;                      /**< I2C slave address of backplane controller */
    U16                        Flags;                               /**< Host Connector configuration options      */
    U16                        RstDelayTimeMs;                      /**< Time delay(ms) before PERSTn de-assertion */
    U16                        DebounceDelayTimeMs;                 /**< Time delay(ms) before recheck PRSNT signal */
    U8                         HfcChangeCount;                      /**< HFC ChangeCount                           */
    U8                        *PtrConnectorName;                    /**< Connector Name                            */
    U8                         State;                               /**< BP probe state                            */
    U8                         InterruptMode;                       /**< bitmask of slots where drive is present   */
    U32                        DrivePresenseMask;                   /**< bitmask of slots where drive is present   */
    U32                        ReceivedInterruptCount;              /**< total GPIO interrupts received            */
    U32                        ProcessedInterruptCount;             /**< total hot-plug events processed by BP     */
    void                      *PtrManagedHfc;                       /**< Backplane Host Facing Connector           */
    BPLANE_FUNCTIONS           BplaneMonitorFunctions;              /**< Backplane Monitoring functions            */
    GEN_LIST                   SideBandSignalsList;                 /**< List of side band signals carried         */
    FPTR_BPL_FSM_FN            Fsm;                                 /**< Finite State Machine                      */
    U8                         BplaneResetCurrState;                /**< Current states of 2W/I2C reset            */
    U8                         ToggleDelayInMs;                     /**< Timer tick in MS used for GPIO toggle     */
}BPLANE_CONNECTOR, *PTR_BPLANE_CONNECTOR;

// Connector States
typedef enum _BPLANE_CON_STATE
{
    BPL_CON_STATE_IDLE,                         /**< Not initialized yet */
    BPL_CON_STATE_FIRST_STAGE_INIT_COMPLETE,    /**< 1st stage init complete, not fully initialized */
    BPL_CON_STATE_READY,                        /**< fully initialized and ready to handle hot-plug events */
    BPL_CON_STATE_PERST_DEASSERT_PENDING,       /**< drive needs to be released from reset */
    BPL_CON_STATE_WAITING                       /**< Waiting for timeout to occur */
}BPLANE_CON_STATE;

// Deferred task list item
typedef struct _BPLANE_DEFERRED_TASK
{
    GEN_LIST_NODE        ListNode;             /**< Entry in group list             */
    FPTR_BPLANE_TASK_FN  FPtrFn;               /**< Function to call                */
    void                *PtrContext;           /**< Function call context parameter */
    U64                  NextStartTime;        /**< Next time task should start     */
}BPLANE_DEFERRED_TASK, *PTR_BPLANE_DEFERRED_TASK;

// Task params: BP Initialization
typedef struct _BPLANE_TASK_INIT
{
    /** BP connector corresponding to the drive slot to be initialized */
    PTR_BPLANE_CONNECTOR    PtrBplConnector;

    /** Initial time stamp when BP module started */
    U64                     InitTimeStamp;

    /** sub-states to track during init */
    BPLANE_CON_STATE        CurState;
}BPLANE_TASK_INIT, *PTR_BPLANE_TASK_INIT;

// Task params: Drive Presence Poll
typedef struct _BPLANE_TASK_POLL
{
    /** BP connector corresponding to the drive slot */
    PTR_BPLANE_CONNECTOR    PtrBplConnector;

    /** sub-states to track during polling */
    BPLANE_CON_STATE        CurState;
}BPLANE_TASK_POLL, *PTR_BPLANE_TASK_POLL;

// Task params: LED Control
typedef struct _BPLANE_TASK_LED
{
    /** BP connector corresponding to the drive slot */
    PTR_BPLANE_CONNECTOR        PtrBplConnector;

    /** host i/f that triggered the LED update */
    BPLANE_LED_CONTROL_SOURCE   Source;

    /** Lane identifying the specific drive slot behind the BP connector */
    U32                         StartLane;
}BPLANE_TASK_LED, *PTR_BPLANE_TASK_LED;

typedef struct _BPLANE_TOGGLE_GPIO_TASK
{
    U8                      Context;                           /**< Backplane module context */
    PTR_BPLANE_CONNECTOR    PtrConnector;                      /**< Connector thru which 2w reset is performed */
    PTR_BPLANE_TASK_LED     PtrLedTaskContext;                 /**< Pointer for LED task context */
}BPLANE_TOGGLE_GPIO_TASK, *PTR_BPLANE_TOGGLE_GPIO_TASK;

typedef enum _BPLANE_SIDEBAND_SIGNAL
{
    BPLANE_SIDEBAND_SIGNAL_CONTROLLER_COMMN_UBM  = 0x00,
    BPLANE_SIDEBAND_SIGNAL_CONTROLLER_COMMN_OEM  = 0x01,
    BPLANE_SIDE_BAND_SIGNAL_PRSNT                = 0x02,
    BPLANE_SIDE_BAND_SIGNAL_PERST                = 0x03,
    BPLANE_SIDE_BAND_SIGNAL_I2C_RESET            = 0x04,
    BPLANE_SIDE_BAND_SIGNAL_BPLANE_MODE          = 0x05,
    BPLANE_SIDE_BAND_SIGNAL_CLOCK_BUFFER         = 0x06,
    BPLANE_SIDEBAND_SIGNAL_COUNT
} BPLANE_SIDEBAND_SIGNAL, *PTR_BPLANE_SIDEBAND_SIGNAL;

typedef struct _BPLANE_DEFERRED_TASKS
{
    GEN_LIST                   TasksList;                           /**< List of deferred tasks            */
    HALI_OS_HANDLE             TaskMutex;                           /**< Mutex to manage deferred task list*/
}BPLANE_DEFERRED_TASKS;

typedef struct _BPLANE_LANE_MASK
{
    U32                        LaneMask[5];                         /**< Event mask for each physical lane */
}BPLANE_LANE_MASK, *PTR_BPLANE_LANE_MASK;

typedef struct _BPLANE_THREAD
{
   HALI_OS_HANDLE              ThreadHandle;                        /**< Event handler thread handle           */
   char                        ThreadName[BPLANE_THREAD_STR_MAX];   /**< Event handler thread name             */
   void                       *PtrStack;                            /**< Stack pointer of event handler thread */
   U8                          ThreadState;                         /**< Initialization state of the thread    */
}BPLANE_THREAD, *PTR_BPLANE_THREAD;

typedef struct _BPLANE_EVENTS
{
    BPLANE_THREAD              EventThreadInfo;                     /**< Information about event handler thread */
    HALI_OS_HANDLE             EventGroup;                          /**< Event group for backplane events       */
    BPLANE_LANE_MASK           ActiveEvents;                        /**< Bit mask of active events              */
    BPLANE_LANE_MASK           RecoveryEvents;                      /**< Bit mask of recovery events            */
    BPLANE_DEFERRED_TASKS      DeferredTasks;                       /**< Deferred task information              */
}BPLANE_EVENTS, *PTR_BPLANE_EVENTS;

typedef struct _BPLANE_ISTWI_ELEMENT
{
    GEN_LIST_NODE              ListNode;                            /**< Node in the 2-Wire list           */
    U8                         GPIOPinPos;                          /**< Mux 2-Wire reset GPIO pin position (if supported) */
    U8                         GPIODirection;                       /**< GPIO Input Direction bits */
    U8                         Address;                             /**< 7 bit 2-Wire address of component */
    U16                        IstwiId;                             /**< Unique ID of 2-Wire component     */
    HALI_ISTWI_CHANNEL         Channel;                             /**< 2-Wire channel number on platform */
}BPLANE_ISTWI_ELEMENT, *PTR_BPLANE_ISTWI_ELEMENT;

typedef struct _BPLANE_SIDEBAND_SIGNAL_ELEMENT
{
    GEN_LIST_NODE              ListNode;                            /**< Node in the side band signals list           */
    U8                         MuxChannel;                          /**< Mux channel to use to talk to the backplane  */
    U8                         GPIOPinPos;                          /**< GPIO pin position to use                     */
    U8                         SignalType;                          /**< Type of side band signal                     */
    PTR_BPLANE_ISTWI_ELEMENT   PtrIstwiElement;                     /**< 2-Wire element managing the side band signal */
}BPLANE_SIDEBAND_SIGNAL_ELEMENT, *PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT;

typedef struct _BPLANE_PLATFORM_COMPONENTS
{
    GEN_LIST                   IstwiElements;                       /**< List of 2-Wire components on the platform */
}BPLANE_PLATFORM_COMPONENTS, *PTR_BPLANE_PLATFORM_COMPONENTS;

typedef struct _BPLANE_INFO
{
    U64                        InitTimeStamp;                       /**< Initial Time stamp of backplane module                          */
    U8                         ConnectorsCount;                     /**< Slimline connector count                                        */
    U8                         ActiveMuxChannel;                    /**< Current active channel in i2c mux                               */
    BPLANE_STATUS              OverallStatus;                       /**< Preparation/Initialization status of backplane                  */
    BPLANE_PLATFORM_COMPONENTS PlatformInfo;                        /**< Information about platform components                           */
    BPLANE_EVENTS              EventsInfo;                          /**< Backplane events information                                    */
    GEN_LIST                   ConnectorsList;                      /**< List of slim line connectors                                    */
    HALI_OS_HANDLE             IstwiThreadLevelMutex;               /**< Mutex to synchronize the threads to access the I2C mux hardware */
    HALI_OS_HANDLE             ToggleGpioTimerHdl;                  /**< Timer handle used for 2w reset                                  */
}BPLANE_INFO, *PTR_BPLANE_INFO;

#endif /* #ifndef _BACKPLANETYPES_H */
