/**
 * @file oobUtilsiDefs.h
 *
 * @brief Interface definitions that are used by all Modules
 *
 * @details This file contains various definitions used in all OOB modules.
 *          These definitions are used to described constants, data structures,
 *          custom types, and enumerations used by the OOB Utils base/Application/Firmware
 *          when processing requests/responses from the other layers.
 *
 * @copyright Copyright 2019-2024 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _OOB_UTILS_DEF_H
#define _OOB_UTILS_DEF_H


/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */
#include "oobUtilsiTypes.h"

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

/*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */

#pragma pack(1)

/*
 * Define 32-bit manipulation macros
 */
/** Define macro to make a 32 bit number from 2 16 bit numbers */
#define OOB_MAKE32(s1,s2)           (((OOB_U32)(s1)<<16) | (OOB_U32)(OOB_U16)(s2))
/** Define mcro to get the upper 16 bits from a 32 bit number */
#define OOB_GET32_HIGH(i32)         ((OOB_U16)((i32)>>16))
/** Define mcro to get the lower 16 bits from a 32 bit number */
#define OOB_GET32_LOW(i32)          ((OOB_U16)(i32))

/*
 * Define 64-bit manipulation macros
 */
/** Define Macro to make a 64bit number from 2 32bit numbers */
#define OOB_MAKE64(w1,w2)           (((OOB_U64)(w1)<<32) | (OOB_U32)(w2))
/** Define Macro to make a 64bit number from 4 16bit numbers */
#define OOB_MAKE64_W(w1,w2,w3,w4)   (((OOB_U64)(w4)<<48) | ((OOB_U64)(OOB_U16)(w3)<<32) | ((OOB_U64)(OOB_U16)(w2)<<16) | ((OOB_U64)(OOB_U16)(w1)))
/** Define Macro Get upper 32bit half of a 64bit number */
#define OOB_GET64_HIGH(i64)         ((OOB_U32)((i64)>>32))
/** Define Macro Get lower 32bit half of a 64bit number */
#define OOB_GET64_LOW(i64)          ((OOB_U32)(i64))


/** start index of of OOB Utils statuses */
#define OOB_STATUS_START  0x0

/** OOB define to represent number of milliseconds in one second */
#define OOB_TIME_SEC_TO_MS 1000

/** OOB define for one second */
#define OOB_TIME_ONE_SEC   0x1

/** OOB define for Assert */
#define OOB_UTILS_ASSERT(cond, _faultCode, _debugIndex, _filterLevel...)                                               \
                                                                     do {                                                         \
                                                                         if (!(cond)) {                                           \
                                                                             oobiPrint(_debugIndex, OOB_SUB_MODULE_OOBUTIL, _filterLevel);                \
                                                                             oobiAssertFailed((OOB_FAULT_ID)_faultCode, (OOB_U32)(1 << OOB_SUB_MODULE_OOBUTIL),OOB_NULL);    \
                                                                         }                                                        \
                                                                     } while (0)

/** Number of bit used in fault ID to represent a OOB modules.*/
#define UTILS_FAULT_ID_NUM_BIT_FOR_MODULE       0x04
/** Number of bit used in fault ID to represent a OOB sub-modules.*/
#define UTILS_FAULT_ID_NUM_BIT_FOR_SUB_MODULE   0x04
/** Number of bit used in fault ID to represent the fault identifier within a OOB sub-modules.*/
#define UTILS_FAULT_ID_NUM_BIT_FOR_FAULTID      0x08
/** Definition of Module bit shift within the 16 bits fault ID.*/
#define UTILS_FAULT_ID_MODULE_BITS_SHIFT                (UTILS_FAULT_ID_NUM_BIT_FOR_SUB_MODULE + UTILS_FAULT_ID_NUM_BIT_FOR_FAULTID)

/**
 * @brief This MACRO is used to get the 16 bit fault code with oob assigned module
 *        info included [15:12], [11:8] UTILS sub-module number along with actual fault code [7:0].
 */
#define OOB_GET_SUBMODULE_FAULTID(submodule,faultId)  (submodule << UTILS_FAULT_ID_MODULE_BITS_SHIFT | faultId)


/**
 * @brief The OOB_STATUS enumeration creates a definition
 *        for all possible return status for APIs provided
 *        by General services module.
 *
 *@note   Any new OOB status needs to be appended to the status list and
 *        should not be added in between.
 */
typedef enum _OOB_STATUS
{
    OOB_STATUS_OK                                     = OOB_STATUS_START + 0x1,  /**< Status ok */
    OOB_STATUS_RESOURCE_NOT_AVAILABLE                 = OOB_STATUS_START + 0x2,  /**< Don't have enough resource to sent out this request.*/
    OOB_STATUS_ERROR                                  = OOB_STATUS_START + 0x3,  /**< An error caused by miscellaneous reason.*/
    OOB_STATUS_MEM_ALLOC_FAILED                       = OOB_STATUS_START + 0x4,  /**< Memory allocation failed.*/
    OOB_STATUS_MEM_ATTR_SPEED_FAST_NOT_AVAILABLE      = OOB_STATUS_START + 0x5,  /**< Fasted memory region is not available.*/
    OOB_STATUS_MEM_ATTR_SPEED_SLOW_NOT_AVAILABLE      = OOB_STATUS_START + 0x6,  /**< Slow memory region is not available.*/
    OOB_STATUS_MEM_ATTR_NOT_SUPPORTED                 = OOB_STATUS_START + 0x7,
    OOB_STATUS_MEM_ALIGNMENT_NOT_SUPPORTED            = OOB_STATUS_START + 0x8,  /**< Requested memory alignment is not supported.*/
    OOB_STATUS_TIMER_CREATION_FAILED                  = OOB_STATUS_START + 0x9,  /**< Firmware could not create a timer. Need to be retried later.*/
    OOB_STATUS_TIMER_TYPE_NOT_SUPPORTED               = OOB_STATUS_START + 0xA,  /**< Firmware does not have support for Periodic timer.*/
    OOB_STATUS_TIMER_TIMEBASE_NOT_SUPPORTED           = OOB_STATUS_START + 0XB,  /**< Firmware does not have support for high resolution timer to support requested interval.*/
    OOB_STATUS_TIMER_ID_NOT_FOUND                     = OOB_STATUS_START + 0xC,  /**< Timer ID does not exist.*/
    OOB_STATUS_TIMER_DEALLOCATED                      = OOB_STATUS_START + 0xD,  /**< Timer is stopped and deallocated successfully.*/
    OOB_STATUS_FMTSTRING_INVALID_INDEX                = OOB_STATUS_START + 0xE,  /**< Invalid index for pre-formatted string.*/
    OOB_STATUS_INIT_MODULE_FAILED                     = OOB_STATUS_START + 0xF,  /**< Initialization of a module failed.*/
    OOB_STATUS_COUNT                                                             /**< OOB status count */
} OOB_STATUS;

/**
 * @brief OOB_SUB_MODULES enum defines OOB sub module which is used by
 *        debug interface routines to identify from which module corresponding
 *        prints or faults are generated
 */
typedef enum _OOB_SUB_MODULE
{
    OOB_SUB_MODULE_OOBUTIL                 = 0x0, /**< Defines the oob utils submodule.*/
    OOB_SUB_MODULE_MCTP                    = 0x1, /**< Defines the MCTP submodule.*/
    OOB_SUB_MODULE_PLDM                    = 0x2, /**< Defines the PLDM submodule.*/
    OOB_SUB_MODULE_FWSHIM                  = 0x3, /**< Defines the Firmware shim submodule.*/
    OOB_SUB_MODULE_BRCMVDM                 = 0x4, /**< Defines the BRCM VDM submodule.*/
    OOB_SUB_MODULE_SPDM                    = 0x5, /**< Defines the spdm submodule.*/
    OOB_SUB_MODULE_SM_SPDM                 = 0x6, /**< Defines the SM_SPDM submodule.*/
    OOB_SUB_MODULE_RSVD_8                  = 0x7, /**< reserved for future use */
    OOB_SUB_MODULE_RSVD_9                  = 0x8, /**< reserved for future use */
    OOB_SUB_MODULE_RSVD_10                 = 0x9, /**< reserved for future use */
    OOB_SUB_MODULE_RSVD_11                 = 0xa, /**< reserved for future use */
    OOB_SUB_MODULE_RSVD_12                 = 0xb, /**< reserved for future use */
    OOB_SUB_MODULE_RSVD_13                 = 0xc, /**< reserved for future use */
    OOB_SUB_MODULE_RSVD_14                 = 0xd, /**< reserved for future use */
    OOB_SUB_MODULE_RSVD_15                 = 0xe, /**< reserved for future use */
    OOB_SUB_MODULE_COUNT,                         /**< defined for total sub module counts */
} OOB_SUB_MODULE;

/**
 * @brief base type of OOB Fault ID
 */
 typedef OOB_U32 OOB_FAULT_ID;

#pragma pack()

#endif // _OOB_UTILS_DEF_H

