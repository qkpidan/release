/***************************************************************************
 *                                                                         *
 *  (c) 2018-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  backplaneApiTypes.h
 *          Title:  Include file for backplane support
 *     Programmer:  Srinivas Desai
 *  Creation Date:  December 21, 2018
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  05/17/23  SS    DCSG01489001: Remove reference to HBA platform
 *  02/23/23  SS    DCSG01412914: Add support for direct attach backplane type
 *  11/17/22  VP    DCSG01364764: Use BPLANE type FFh to skip the probe on connectors
 *                                not cabled to any backplane
 *  06/16/22  RS    DCSG01219996: Added new states for backplane
 *  06/07/21  SR    DCSG00920492: Add new status code for backplane reset(2w reset)
 *  03/11/21  SYI   DCSG00923897: Revert skip toggling GPIO polarity logic
 *  02/23/21  SYI   DCSG00916308: Add new backplane status for GPIO debounce re-check case
 *  09/27/21  KB    DCSG01046738: Update doxygen documentation
 *  01/06/20  VP    PEXSW-1574: Add more LED states for UBM BP as defined in SES-4
 *  12/15/19  VP    PEXSW-1312: Updated to capture Host I/F for LED state change
 *  11/05/19  VP    PEXSW-1386: Update data structure for PERST & RefClk control
 *  10/23/19  VP    PEXSW-1415: Update for VPP port map & BP_TYPE override flags
 *  10/09/19  PU    PEXSW-1455: Use PCI define for max physical slot number
 *  08/05/19  PU    PEXSW-1349: Added new Backplane status code
 *  07/17/19  VP    PEXSW-1319: Remove redundant Slot Preparation failure status
 *  07/15/19  VP    PEXSW-1311: Added Connector configuration Flags definition
 *  07/11/19  VP    PEXSW-1304: Added new backplane status codes
 *  05/21/19  SH    PEXSW-1103: Added I2C-HP(SEP) BP support
 *  06/16/19  VP    PEXSW-610:  Added structures and defines to support PwrDIS.
 *                  Added a new state to denote backplane probe completion.
 *  05/21/19  VP    PEXSW-1170: Added new macro to build LED state string
 *  05/15/19  VP    PEXSW-1164: Define a new backplane status (MORE_WORK) to indicate
 *                  that there are new outstanding events that need to be processed.
 *  01/24/19  SRD   PEXSW-508:  Identify and Develop Configuration for UBM LED Management
 *  01/14/19  SRD   PEXSW-416:  Added new status to represent unresponsive slave
 *  12/21/18  SRD   PEXSW-50:   Initial version
 *
 * Description
 * ------------
 *  This file contains backplane specific API types
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _BACKPLANEAPITYPES_H
#define _BACKPLANEAPITYPES_H

#include "basetype.h"
#include "pci.h"

/** @addtogroup backplaneAPI Backplane Data Types
 *
 * Contains the data type definitions necessary to interface
 * with Backplane Services
 *
 *  @{ */

/** Convert pointer to an integer */
#define BPL_PTR_TO_INT( ptr )                   ((CPU_UINT_PTR)(ptr))

/** Convert integer to a pointer */
#define BPL_INT_TO_PTR( val )                   ((VOID*)(CPU_UINT_PTR)(val))

#if defined(CPU_BIG_ENDIAN)
    /** Get the upper 32 bits from a 64-bit value (Big Endian platform) */
    #define BPL_64_HIGH_32(value)               ((U32)((UL64)value))
    /** Get the lower 32 bits from 64-bit value (Big Endian platform) */
    #define BPL_64_LOW_32(value)                ((U32)(((UL64)value) >> 32))

    /** Typecast 64-bit value to an 8-bit pointer (Big Endian platform) */
    #define BPL_CAST_64_TO_8_PTR( ptr64 )       (U8*) ((U8*)BPL_INT_TO_PTR(ptr64) + (7*sizeof(U8)))
    /** Typecast 64-bit value to a 16-bit pointer (Big Endian platform) */
    #define BPL_CAST_64_TO_16_PTR( ptr64 )      (U16*)((U8*)BPL_INT_TO_PTR(ptr64) + (6*sizeof(U8)))
    /** Typecast 64-bit value to a 32-bit pointer (Big Endian platform) */
    #define BPL_CAST_64_TO_32_PTR( ptr64 )      (U32*)((U8*)BPL_INT_TO_PTR(ptr64) + sizeof(U32))
    /** Get the bit position in little endian format (Big Endian platform) */
    #define BPL_LE_U32_BIT( pos )               ((U32)(1 << (31 - (pos))))
#else
    /** Get the upper 32 bits from a 64-bit value (Little Endian platform) */
    #define BPL_64_HIGH_32(value)               ((U32)(((UL64)value) >> 32))
    /** Get the lower 32 bits from a 64-bit value (Little Endian platform) */
    #define BPL_64_LOW_32(value)                ((U32)((UL64)value))
    /** Typecast 64-bit value to an 8-bit pointer (Little Endian platform) */
    #define BPL_CAST_64_TO_8_PTR( ptr64 )       (U8*) BPL_INT_TO_PTR(ptr64)
    /** Typecast 64-bit value to a 16-bit pointer (Little Endian platform) */
    #define BPL_CAST_64_TO_16_PTR( ptr64 )      (U16*)BPL_INT_TO_PTR(ptr64)
    /** Typecast 64-bit value to a 32-bit pointer (Little Endian platform) */
    #define BPL_CAST_64_TO_32_PTR( ptr64 )      (U32*)BPL_INT_TO_PTR(ptr64)
    /** Get the bit position in little endian format */
    #define BPL_LE_U32_BIT( pos )               ((U32)(1 << (pos)))
#endif

/** Maximum time to wait (in seconds) for backplane probe to complete */
#define BPLANE_PROBE_WAIT_TIME_SEC                  5

/** Maximum Retry for backplane operations
 * On DFC interrupt (drive plug/pull), the backplane will
 * try to acknowledge (plug) or release drive from reset (pull)
 * these many times before giving up
 */
#define BPLANE_MAX_RETRY_DFC_INTERRUPT_PROCESSING   4

/** LED state strings */
#define BPLANE_LED_STATE_STRING(state)      \
            (((state) == BPLANE_LED_STATE_OFF)              ? "All OFF" :           \
            ((state) == BPLANE_LED_STATE_LOCATE_OFF)        ? "Locate OFF" :        \
            ((state) == BPLANE_LED_STATE_LOCATE_ON)         ? "Locate ON" :         \
            ((state) == BPLANE_LED_STATE_REBUILD_OFF)       ? "Rebuild OFF" :       \
            ((state) == BPLANE_LED_STATE_REBUILD_ON)        ? "Rebuild ON" :        \
            ((state) == BPLANE_LED_STATE_FAULT_OFF)         ? "Fault OFF" :         \
            ((state) == BPLANE_LED_STATE_FAULT_ON)          ? "Fault ON" :          \
            ((state) == BPLANE_LED_STATE_DEVICE_OFF)        ? "Device OFF" :        \
            ((state) == BPLANE_LED_STATE_DEVICE_ON)         ? "Device ON" :         \
            ((state) == BPLANE_LED_STATE_OK_OFF )           ? "RqstOK OFF" :        \
            ((state) == BPLANE_LED_STATE_OK_ON )            ? "RqstOK ON" :         \
            ((state) == BPLANE_LED_STATE_RSVD_DEVICE_OFF)   ? "RsvdDevice OFF" :    \
            ((state) == BPLANE_LED_STATE_RSVD_DEVICE_ON)    ? "RsvdDevice ON" :     \
            ((state) == BPLANE_LED_STATE_HOT_SPARE_OFF)     ? "HotSpare OFF" :      \
            ((state) == BPLANE_LED_STATE_HOT_SPARE_ON)      ? "HotSpare ON" :       \
            ((state) == BPLANE_LED_STATE_CONS_CHECK_OFF)    ? "ConsCheck OFF" :     \
            ((state) == BPLANE_LED_STATE_CONS_CHECK_ON)     ? "ConsCheck ON" :      \
            ((state) == BPLANE_LED_STATE_CRIT_ARRAY_OFF)    ? "InCritArray OFF" :   \
            ((state) == BPLANE_LED_STATE_CRIT_ARRAY_ON)     ? "InCritArray ON" :    \
            ((state) == BPLANE_LED_STATE_FAILED_ARRAY_OFF)  ? "InFailedArray OFF" : \
            ((state) == BPLANE_LED_STATE_FAILED_ARRAY_ON)   ? "InFailedArray ON" :  \
            ((state) == BPLANE_LED_STATE_RR_ABORT_OFF)      ? "RRAbort OFF" :       \
            ((state) == BPLANE_LED_STATE_RR_ABORT_ON)       ? "RRAbort ON" :        \
            ((state) == BPLANE_LED_STATE_ACTIVE_OFF)        ? "RRActive OFF" :      \
            ((state) == BPLANE_LED_STATE_ACTIVE_ON)         ? "RRActive ON" :       \
            ((state) == BPLANE_LED_STATE_DNR_OFF)           ? "DoNotRemove OFF" :   \
            ((state) == BPLANE_LED_STATE_DNR_ON)            ? "DoNotRemove ON" :    \
            ((state) == BPLANE_LED_STATE_MISSING_OFF)       ? "Missing OFF" :       \
            ((state) == BPLANE_LED_STATE_MISSING_ON)        ? "Missing ON" :        \
            ((state) == BPLANE_LED_STATE_INSERT_OFF)        ? "Insert OFF" :        \
            ((state) == BPLANE_LED_STATE_INSERT_ON)         ? "Insert ON" :         \
            ((state) == BPLANE_LED_STATE_REMOVE_OFF)        ? "Remove OFF" :        \
            ((state) == BPLANE_LED_STATE_REMOVE_ON)         ? "Remove ON" :         \
            ((state) == BPLANE_LED_STATE_PRDFAIL_OFF)       ? "PrdFail OFF" :       \
            ((state) == BPLANE_LED_STATE_PRDFAIL_ON)        ? "PrdFail ON" :        \
            "Invalid State")

/** LED host i/f name */
#define BPLANE_LED_HOST_IF_NAME(source)     (((source) == BPLANE_LED_SOURCE_SHPC)       ? "SHPC" :    \
                                             ((source) == BPLANE_LED_SOURCE_VMD)        ? "VMD" :     \
                                             ((source) == BPLANE_LED_SOURCE_NPEM)       ? "NPEM" :    \
                                             ((source) == BPLANE_LED_SOURCE_SES)        ? "SES" :     \
                                             ((source) == BPLANE_LED_SOURCE_CLI)        ? "CLI" :     \
                                             ((source) == BPLANE_LED_SOURCE_INTERNAL)   ? "Init" :    \
                                            "Invalid Source")

/** Supported interrupt modes */
typedef enum _BPLANE_INTERRUPT_MODE
{
    BPLANE_INTERRUPT_MODE_NONE,             /**< No support to detect drive presence change via sideband */
    BPLANE_INTERRUPT_MODE_POLL,             /**< Poll GPIO or BP register to detect drive present status */
    BPLANE_INTERRUPT_MODE_CPRSNT,           /**< Classic interrupt mechanism via CPRSNT# signal */
    BPLANE_INTERRUPT_MODE_CHANGE_DETECT     /**< CHANGE_DETECT# UBM interrupt mechanism */
} BPLANE_INTERRUPT_MODE;

/** Backplane Communication Modes */
#define BPLANE_COMM_MODE_SGPIO                      (0x00)
#define BPLANE_COMM_MODE_ISTWI                      (0x01)
#define BPLANE_COMM_MODE_UNKNOWN                    (0x02)

/** Backplane types */
typedef enum _BPLANE_TYPE
{
    BPLANE_TYPE_AUTO_DETECT = 0x00,
    BPLANE_TYPE_UBM         = 0x01,
    BPLANE_TYPE_VPP         = 0x02,
    BPLANE_TYPE_SEP         = 0x03,
    BPLANE_TYPE_DIRECT      = 0x04,
    BPLANE_TYPE_UNKNOWN     = 0xFD, /**< Either BP connector hasn't started probe or it is in-progress */
    BPLANE_TYPE_NONE        = 0xFE, /**< No BP connected or detected */
    BPLANE_TYPE_SKIP_PROBE  = 0xFF  /**< Used when the BP probing needs to be skipped on a connector */
}BPLANE_TYPE;

#define BPLANE_PHYS_SLOT_NUM_UNASSIGNED              PCI_CFG_PCIE_SLOT_CAP_PHYS_SLOT_NUM_MAX_VAL

/** Return type for backplane APIs */
typedef int BPLANE_STATUS;

/** Control of PERSTn side-band signal */
typedef enum _BPLANE_PERST_FLAGS
{
    BPLANE_PERST_ASSERT     = 0,            /**< Assert/Pull-down. Transition to '0'(Low) */
    BPLANE_PERST_DEASSERT   = 1             /**< Deassert/Pull-up. Transition to '1'(High) */
} BPLANE_PERST_FLAGS;

/** Backplane detection states */
typedef enum _BPLANE_STATES
{
    BPLANE_STATE_INIT = 0,                  /**< Initial state  */
    BPLANE_STATE_NO_CONFIG,                 /**< No Backplane Config page  */
    BPLANE_STATE_CONFIG_READ_FAILED,        /**< Unable to read NVDATA config */
    BPLANE_STATE_NOT_PROBED,                /**< BP probe not initiated */
    BPLANE_STATE_PROBE_IN_PROGRESS,         /**< Backplane probe was scheduled */
    BPLANE_STATE_PROBE_FAILED,              /**< Backplane detected but probe failed */
    BPLANE_STATE_PROBE_SKIPPED,             /**< Backplane probe was skipped */
    BPLANE_STATE_PROBE_DONE                 /**< BP probe completed */
} BPLANE_STATES;

/** Return code values */
typedef enum _BPLANE_STATUS_CODE
{
    BPLANE_STATUS_SUCCESS,                  /**< Success */
    BPLANE_STATUS_FAILED,                   /**< Failed */
    BPLANE_STATUS_UNSUPPORTED,              /**< Unsupported */
    BPLANE_STATUS_NULL_PARAM,               /**< Function parameter was NULL */
    BPLANE_STATUS_INVALID_LANE,             /**< Invalid Connector Lane */
    BPLANE_STATUS_CONFIG_READ_FAIL,         /**< Unable to read NVDATA config */
    BPLANE_STATUS_SLAVE_NOT_RESPONDING,     /**< ISTWI slave device not responding */
    BPLANE_STATUS_MORE_WORK,                /**< More work is outstanding */
    BPLANE_STATUS_NO_RESOURCE,              /**< No resource available */
    BPLANE_STATUS_PROBE_SCHEDULED,          /**< Backplane Probe has been scheduled */
    BPLANE_STATUS_NOT_ENABLED,              /**< No supported backplane on this connector */
    BPLANE_STATUS_IN_USE,                   /**< In use */
    BPLANE_STATUS_BPLANE_NOT_DETECTED,      /**< Backplane not detected based on Config page read failure */
    BPLANE_STATUS_DEBOUNCE_SCHEDULE,        /**< VPP Backplane module schedule a timer to recheck PRSNT to avoid debounce noise */
    BPLANE_STATUS_NEED_RESET                /**< Backplane ISTWI interface reset needed for the recovery */
} BPLANE_STATUS_CODE;

/** Platform Physical Connector Characteristics */
typedef enum _BPLANE_CONNECTOR_FLAGS
{
    BPLANE_CONNECTOR_FLAG_NONE                  = (0),       /**< No connector flags set */
    BPLANE_CONNECTOR_FLAG_LANE_REVERSED         = (1 << 0),  /**< Lanes on the connectors are reversed */
    BPLANE_CONNECTOR_FLAG_VPP_PORT_MAP          = (1 << 1),  /**< PCA9555 Register Port 0 or 1 */
    BPLANE_CONNECTOR_FLAG_BPTYPE_HIGH_OVERRIDE  = (1 << 2),  /**< Lanes on the connectors are reversed */
    BPLANE_CONNECTOR_FLAG_REFCLK_ALWAYS_ON      = (1 << 3),  /**< RefClk is always enabled */
    BPLANE_CONNECTOR_FLAG_REFCLK_OVERRIDE       = (1 << 4),  /**< Override default RefClk control */
    BPLANE_CONNECTOR_FLAG_TRIGGER_PERST_ON_SBR  = (1 << 5)   /**< Trigger PERST along with SBR */
} BPLANE_CONNECTOR_FLAGS;

/** These values are taken from SFF-TA-1005 standard */
typedef enum _BPLANE_DRIVES_TYPE
{
    BPLANE_DRIVE_TYPE_UNDEFINED_1,
    BPLANE_DRIVE_TYPE_SFF_TA_1001_PCIE,
    BPLANE_DRIVE_TYPE_UNDEFINED_2,
    BPLANE_DRIVE_TYPE_GEN_Z,
    BPLANE_DRIVE_TYPE_SAS_SATA,
    BPLANE_DRIVE_TYPE_QUAD_PCIE,
    BPLANE_DRIVE_TYPE_UNDEFINED_3,
    BPLANE_DRIVE_TYPE_SLOT_EMPTY,
    BPLANE_DRIVE_TYPE_UNSUPPORTED
}BPLANE_DRIVES_TYPE;


/**
 *  Excerpt of LED bitmask for Locate, Fault, Rebuild and Device Power
 *     35            21     20     19     18             3      2      1     0
 *  |------|------|------|------|------|------|------|------|------|------|------|
 *  |  Inv | .... | Pwr+ | Rbd+ | Flt+ | Loc+ | .... | Rbd- | Flt- | Loc- | Off- |
 *  |------|------|--------------------------------------------------------------|
 *
 *  BPLANE_LED_STATE_OFF must be the first entry. This special entry
 *  is used to clear any current cached values, prior to applying new
 *  state.
 */
#define     BPLANE_LED_STATE_NONE               (0)
#define     BPLANE_LED_STATE_OFF                ((UL64)1 << 0)   /**< Must be the FIRST entry. Read note above */
#define     BPLANE_LED_STATE_LOCATE_OFF         ((UL64)1 << 1)
#define     BPLANE_LED_STATE_FAULT_OFF          ((UL64)1 << 2)
#define     BPLANE_LED_STATE_REBUILD_OFF        ((UL64)1 << 3)
#define     BPLANE_LED_STATE_DEVICE_OFF         ((UL64)1 << 4)
#define     BPLANE_LED_STATE_OK_OFF             ((UL64)1 << 5)
#define     BPLANE_LED_STATE_RSVD_DEVICE_OFF    ((UL64)1 << 6)
#define     BPLANE_LED_STATE_HOT_SPARE_OFF      ((UL64)1 << 7)
#define     BPLANE_LED_STATE_CONS_CHECK_OFF     ((UL64)1 << 8)
#define     BPLANE_LED_STATE_CRIT_ARRAY_OFF     ((UL64)1 << 9)
#define     BPLANE_LED_STATE_FAILED_ARRAY_OFF   ((UL64)1 << 10)
#define     BPLANE_LED_STATE_RR_ABORT_OFF       ((UL64)1 << 11)
#define     BPLANE_LED_STATE_ACTIVE_OFF         ((UL64)1 << 12)
#define     BPLANE_LED_STATE_DNR_OFF            ((UL64)1 << 13)
#define     BPLANE_LED_STATE_MISSING_OFF        ((UL64)1 << 14)
#define     BPLANE_LED_STATE_INSERT_OFF         ((UL64)1 << 15)
#define     BPLANE_LED_STATE_REMOVE_OFF         ((UL64)1 << 16)
#define     BPLANE_LED_STATE_PRDFAIL_OFF        ((UL64)1 << 17)
#define     BPLANE_LED_STATE_LOCATE_ON          ((UL64)1 << 18)
#define     BPLANE_LED_STATE_FAULT_ON           ((UL64)1 << 19)
#define     BPLANE_LED_STATE_REBUILD_ON         ((UL64)1 << 20)
#define     BPLANE_LED_STATE_DEVICE_ON          ((UL64)1 << 21)
#define     BPLANE_LED_STATE_OK_ON              ((UL64)1 << 22)
#define     BPLANE_LED_STATE_RSVD_DEVICE_ON     ((UL64)1 << 23)
#define     BPLANE_LED_STATE_HOT_SPARE_ON       ((UL64)1 << 24)
#define     BPLANE_LED_STATE_CONS_CHECK_ON      ((UL64)1 << 25)
#define     BPLANE_LED_STATE_CRIT_ARRAY_ON      ((UL64)1 << 26)
#define     BPLANE_LED_STATE_FAILED_ARRAY_ON    ((UL64)1 << 27)
#define     BPLANE_LED_STATE_RR_ABORT_ON        ((UL64)1 << 28)
#define     BPLANE_LED_STATE_ACTIVE_ON          ((UL64)1 << 29)
#define     BPLANE_LED_STATE_DNR_ON             ((UL64)1 << 30)
#define     BPLANE_LED_STATE_MISSING_ON         ((UL64)1 << 31)
#define     BPLANE_LED_STATE_INSERT_ON          ((UL64)1 << 32)
#define     BPLANE_LED_STATE_REMOVE_ON          ((UL64)1 << 33)
#define     BPLANE_LED_STATE_PRDFAIL_ON         ((UL64)1 << 34)
#define     BPLANE_LED_STATE_INVALID            ((UL64)1 << 35)    /**< used to detect last valid state */

/**
 * Host Interface LED control methods
 */
typedef enum _BPLANE_LED_CONTROL_SOURCE
{
    BPLANE_LED_SOURCE_SHPC,
    BPLANE_LED_SOURCE_VMD,
    BPLANE_LED_SOURCE_NPEM,
    BPLANE_LED_SOURCE_SES,
    BPLANE_LED_SOURCE_CLI,
    BPLANE_LED_SOURCE_INTERNAL
}BPLANE_LED_CONTROL_SOURCE, *PTR_BPLANE_LED_CONTROL_SOURCE;

/**
 * Structure representing backplane specific information
 * for each of the drive slots after probing for
 * supported backplanes.
 */
typedef struct _BPLANE_SLOT_INFO
{
    /** Derived slot number of associated with the port. */
    U16 SlotNumber;

    /** Maximum supported link width */
    U8 MaxLinkWidth;

    /** Maximum supported link speed */
    U8 MaxLinkSpeed;

    /** Slot support for Power Controller capability */
    BOOL PowerControlCapable;

    /** Device slot is turned Off or not */
    BOOL DeviceOff;
} BPLANE_SLOT_INFO, *PTR_BPLANE_SLOT_INFO;

/** @} */

#endif /** #ifndef _BACKPLANEAPITYPES_H */
