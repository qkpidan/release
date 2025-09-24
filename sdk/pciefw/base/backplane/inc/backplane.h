/***************************************************************************
 *                                                                         *
 *  (c) 2018-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  backplane.h
 *          Title:  Include file for backplane support
 *     Programmer:  Srinivas Desai
 *  Creation Date:  December 21, 2018
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  01/21/22  SR    DCSG01115761: Add prototypes for GPIO expander configuration and operation
 *  08/02/21  SR    DCSG00128901: Add prototype for 2Wire reset timer control function.
 *  05/28/21  PN    DCSG00969146: Add BP MGMT Debug information to Core Dump
 *  05/10/21  SR    DCSG00920492: Remove unused platform component parameters from two functions.
 *  05/11/20  ASV   DCSG00211953: Moving VT100_ESC_CLEAR_SCREEN definition from this file to basetypes.h
 *  12/15/19  VP    PEXSW-1312: Add prototypes for deferred task handlers and fsm
 *  12/04/19  VP    PEXSW-1537: Add prototype to convert GPIO# -> BP Connector
 *  11/05/19  VP    PEXSW-1386: Add prototype to control PERSTn side-band signal
 *  10/14/19  VP    PEXSW-1458: Add prototype for I2C channel reset function
 *  10/14/19  VP    PEXSW-1458: Update bplaneGetLedStatus() to take VMD state
 *  09/04/19  VP    PEXSW-1397: To support BP auto probe, updated the i/f APIs
 *                  to derive the correct I2C channel based on the BP type.
 *  07/30/19  VP    PEXSW-1341: Added prototype to get the BP connector PRSNT GPIO#
 *  07/17/19  VP    PEXSW-1319: Added new prototypes for ISR registration and
 *                              thread creation tasks
 *  07/11/19  VP    PEXSW-1304: Added new enhanced deferred task scheduling function
 *  07/09/19  SH    PEXSW-814:  Added function prototype related to Reference clock
 *  06/13/19  SH    PEXSW-1103: Added function needed to support I2CHP BP
 *  06/16/19  VP    PEXSW-610:  Rename PTR_BACKPLANE_SLOT_INFO structure and add
 *                              a function to get connected backplane type.
 *  01/05/19  VP    PEXSW-1170: Added Debug macros to support BPL_DEBUG_LEVEL make
 *                              option and few helper functions for bpl operations.
 *  01/30/19  SRD   PEXSW-801:  Add prototypes for deferred VPP initialization support
 *  01/24/19  SRD   PEXSW-508:  Identify and Develop Configuration for UBM LED Management
 *  01/23/19  SRD   PEXSW-373:  Added support for surprise add/remove of drive on
 *                              UBM backplane
 *  01/09/19  SRD   PEXSW-416:  Added internal wrapper functions for Istwi access
 *  12/21/18  SRD   PEXSW-50:   Initial version
 *
 * Description
 * ------------
 *  This file contains prototypes for core backplane functions
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _BACKPLANE_H
#define _BACKPLANE_H
#define ENABLE_BACKPLANE_SUPPORT 1

#include "backplaneApiTypes.h"
#include "backplaneApi.h"
#include "backplaneTypes.h"

/*****************************************
 * DEFINITIONS
 ****************************************/

// Macros for debug levels
#if (BPL_DEBUG_LEVEL == 2)
    // Full debug output
    #define DebugPrintf(arg)                _Debug_Print_Macro arg
    #define DebugPrintf_Cont(arg)           _Debug_Print_Cont_Macro arg
    #define Debug_ClearSerialTerminal()     InfoPrintf_Cont(( VT100_ESC_CLEAR_SCREEN ))
    #define InfoPrintf(arg)                 _Debug_Print_Macro arg
    #define InfoPrintf_Cont(arg)            _Debug_Print_Cont_Macro arg
    #define WarningPrintf(arg)              _Debug_Print_Macro arg
    #define WarningPrintf_Cont(arg)         _Debug_Print_Cont_Macro arg
    #define ErrorPrintf(arg)                _Debug_Print_Macro arg
    #define ErrorPrintf_Cont(arg)           _Debug_Print_Cont_Macro arg
#elif (BPL_DEBUG_LEVEL == 1)
    // Minimal & error logging
    #define DebugPrintf(arg)                do { } while(0)
    #define DebugPrintf_Cont(arg)           do { } while(0)
    #define Debug_ClearSerialTerminal()     InfoPrintf_Cont(( VT100_ESC_CLEAR_SCREEN ))
    #define InfoPrintf(arg)                 _Debug_Print_Macro arg
    #define InfoPrintf_Cont(arg)            _Debug_Print_Cont_Macro arg
    #define WarningPrintf(arg)              _Debug_Print_Macro arg
    #define WarningPrintf_Cont(arg)         _Debug_Print_Cont_Macro arg
    #define ErrorPrintf(arg)                _Debug_Print_Macro arg
    #define ErrorPrintf_Cont(arg)           _Debug_Print_Cont_Macro arg
#else
    // Standard build - no debug logging
    #define DebugPrintf(arg)                do { } while(0)
    #define DebugPrintf_Cont(arg)           do { } while(0)
    #define Debug_ClearSerialTerminal()     do { } while(0)
    #define InfoPrintf(arg)                 do { } while(0)
    #define InfoPrintf_Cont(arg)            do { } while(0)
    #define WarningPrintf(arg)              do { } while(0)
    #define WarningPrintf_Cont(arg)         do { } while(0)
    #define ErrorPrintf(arg)                do { } while(0)
    #define ErrorPrintf_Cont(arg)           do { } while(0)
#endif

// Common macros for debug output
#define _Debug_Print_Macro(fmt, args...)        do { printf("\rBPL: " fmt, ## args); } while(0)
#define _Debug_Print_Cont_Macro(fmt, args...)   do { printf(fmt, ## args); } while(0)

/* Backplane connector status check interval */
#define BPLANE_STATUS_CHECK_INTERVAL (200)

/*****************************************
 * Finite State Machine Definitions
 ****************************************/

#define BPL_SM_SET_STATE(_obj, _state)      ((_obj)->Fsm = (FPTR_BPL_FSM_FN)_state)
#define BPL_SM_SEND_EVENT(_obj, _event)     ((_obj)->Fsm((_obj), (_event)))
#define BPL_SM_GET_STATE(_obj)              ((_obj)->Fsm)
#define BPL_SM_CMP_STATE(_obj, _state)      ((_obj)->Fsm == (FPTR_BPL_FSM_FN)_state)

/** Invalid FSM state */
#define BPL_SM_INVALID_STATE                (NULL)

/*****************************************
 * FUNCTIONS
 ****************************************/

char *
bplaneFsmToState(
    PTR_BPL_FSM_TABLE Fsmtab,
    FPTR_BPL_FSM_FN Fsm
    );

BPLANE_STATUS
bplanePrepareBackplane(void);

BPLANE_STATUS
bplaneInitializeModule(void);

BPLANE_STATUS
bplanePrepareManagedHfcs(
    PTR_BPLANE_INFO PtrBplane
    );

BPLANE_STATUS
bplaneReadPlatformConfigPage(
    PTR_BPLANE_INFO PtrBplane
    );

BPLANE_STATUS
bplaneReadConnectorConfigPage(
    PTR_BPLANE_INFO PtrBplane
    );

void
bplaneInitDataStructure(
    PTR_BPLANE_INFO PtrBplane
    );

void
bplaneReleaseDataStructure(
    PTR_BPLANE_INFO PtrBplane
    );

void
bplaneReleasePlatformListElements(
    PTR_BPLANE_PLATFORM_COMPONENTS PtrPlatformComponents
    );

void
bplaneReleaseDeferredTaskListElements(
    GEN_LIST *PtrElementsList
    );

void
bplaneReleaseConnectorListElements(
    GEN_LIST *PtrElementsList
    );

void
bplaneReleaseSideBandSignalElements(
    GEN_LIST *PtrElementsList
    );

PTR_BPLANE_ISTWI_ELEMENT
bplaneGetMatchingIstwiElement(
    GEN_LIST *PtrElementsList,
    U16       IstwiId
    );

BPLANE_STATUS
bplanePerstControl(
    PTR_BPLANE_CONNECTOR PtrConnector,
    U8 DeAssert
    );

BPLANE_TYPE
bplaneGetBackplaneType(
    U8 StartLaneNum
    );

BPLANE_STATUS
bplaneQueryLaneCapability(
    U8  StartLaneNum,
    U8 *PtrLaneWidth,
    U8 *ptrLinkSpeed
    );

BPLANE_DRIVES_TYPE
bplaneQueryDriveStatus(
    U8 StartLaneNum
    );

BOOL
bplaneIsSlotPowerCapable(
    U8 StartLaneNum
    );

BOOL
bplaneIsDeviceOff(
    U8 StartLaneNum
    );

BPLANE_STATUS
bplaneDeviceTurnOn(
    U8 StartLaneNum
    );

BPLANE_STATUS
bplaneDeviceTurnOff(
    U8 StartLaneNum
    );

BOOL
bplaneToggleTimerCreate(void);

void
bplaneDelayTimerControl(
    BPLANE_DELAY_TIMER_STATE State
    );

BPLANE_STATUS
bplaneGetSlotInfo(
    U8 StartLaneNum,
    PTR_BPLANE_SLOT_INFO PtrSlotInfo
    );

BPLANE_STATUS
bplaneIstwiRead(
    PTR_BPLANE_CONNECTOR PtrConnector,
    U8                   IstwiAddress,
    PU8                  PtrBuffer,
    U32                  NumBytes,
    BPLANE_TYPE          BplaneType
    );

BPLANE_STATUS
bplaneIstwiWrite(
    PTR_BPLANE_CONNECTOR PtrConnector,
    U8                   IstwiAddress,
    PU8                  PtrBuffer,
    U32                  NumBytes,
    BOOL                 ChecksumEnabled,
    BPLANE_TYPE          BplaneType
    );

BPLANE_STATUS
bplaneIstwiWriteReadSequence(
    PTR_BPLANE_CONNECTOR PtrConnector,
    U8                   IstwiAddress,
    PU8                  PtrWriteBuffer,
    U32                  WriteByteCount,
    PU8                  PtrReadBuffer,
    U32                  ReadByteCount,
    BOOL                 ChecksumEnabled,
    BPLANE_TYPE          BplaneType
    );

HALI_ISTWI_CHANNEL
bplaneGetIstwiChannelForCommunication(
    PTR_BPLANE_CONNECTOR            PtrConnector,
    U8                              CommSidebandType
    );

HALI_GPIO_PIN
bplaneGetConnectorPrsntGpioPin(
    PTR_BPLANE_CONNECTOR ptrConnector
    );

PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT
bplaneGetSidebandElementByType(
    GEN_LIST *PtrElementsList,
    U8        SignalType
    );

BPLANE_STATUS
bplanePreparePlatformForCommunication(
    PTR_BPLANE_CONNECTOR            PtrConnector,
    U8                              CommSidebandType
    );

void
bplaneResetIstwiChannel(
    HALI_ISTWI_CHANNEL Channel
    );


BPLANE_STATUS
bplaneGetMode(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

BPLANE_STATUS
bplaneDeferredTaskInitialize(
    void
    );

void
bplaneThreadDeferredTaskHandler(
    U32 Context
    );

BPLANE_STATUS
bplaneThreadsInitialize(
    PTR_BPLANE_INFO PtrBplane
    );

BPLANE_STATUS
bplaneGpioIsrRegister(
    void
    );

void
bplaneFreeMutex(
    HALI_OS_HANDLE *PtrMutexHandle
    );

void
bplaneDriveStatusChangeHandler(
    void
    );

void bplaneIsrDriveStatusChange(
    HALI_GPIO_PIN GPIOPinPos
    );

PTR_BPLANE_CONNECTOR
bplaneGetConnector(
    HALI_GPIO_PIN GPIOPinPos
    );

U32
bplaneTaskSetLedState(
    BOOL                    BoolTerminate,
    PTR_BPLANE_TASK_LED     PtrParams
    );

U32 bplaneGpioToggleTaskFunc(
    BOOL          BoolTerminate,
    void          *PtrContext
    );

PTR_BPLANE_CONNECTOR
bplaneGetHfcConnector(
    U8 StartLane
    );

BPLANE_DRIVES_TYPE
bplaneDriveTypeInstalled(
    U32 LaneNum
    );

BPLANE_STATUS
bplaneDeferredTaskSchedule(
    FPTR_BPLANE_TASK_FN  FPtrFn,
    void                *PtrContext,
    U32                  StartDelayMs
    );

char *
bplaneConvertStatusToMessage(
    BPLANE_STATUS Status
    );

UL64
bplaneGetLedStatus(
    U32 TlpValue,
    U8 boolVmdEn
    );

BPLANE_STATUS
bplaneRefClockControl(
    PTR_BPLANE_CONNECTOR PtrConnector,
    BOOL Enable
    );

U32
bplaneBuildCoreDumpSection(
    U32 ImageOffset
    );

BPLANE_STATUS
bplaneGpioExpanderConfigure(
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT PtrSidebandSignalElement
    );

BPLANE_STATUS
bplaneGpioExpanderDataOutput(
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT PtrSidebandSignalElement,
    HALI_GPIO_SETTING NewValue
    );

U32
bplaneConnectorStateCheckTask(
    BOOL                    BoolTerminate,
    PTR_BPLANE_TASK_INIT    PtrParams
    );

#endif /* #ifndef _BACKPLANE_H */

