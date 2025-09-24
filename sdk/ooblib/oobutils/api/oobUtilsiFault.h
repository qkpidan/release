/**
 * @file oobUtilsiFault.h
 *
 * @brief Fault code definitions that are used by OOB utils module and its related
 *        definitions.
 *
 * @details This file contains fault-code related definitions used in all OOB modules.
 *
 * @copyright Copyright 2022 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _OOB_UTILS_FAULT_H
#define _OOB_UTILS_FAULT_H


/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */
#include "oobUtilsiTypes.h"

/**
 * @addtogroup oobFaultCodes Fault Code Definitions for OOB Modules
 * @{
 */

/**
 * @defgroup oobUtilsModuleFaultCodes  Fault Code Definitions for OOB Utils Module
 * @brief The fault code definitions used for the OOB Utils module.
 * @details OOB_UTILS_FAULT_ID defines all possible faults IDs for the OOB Utils module.
 *          The fault ID is a 16-bit value. Bits 12-15 represent the OOB assigned module
 *          number of the OOB Utils module. Bits 8-11 represent the OOB Utils submodule number
 *          in case the OOB Utils module is divided into submodules. Bits 0-7
 *          represent the unique fault number within a OOB Utils submodule. Currently the
 *          OOB Utils module does not have any submodules.\n
 *          In general, the OOB Utils fault ID layout is as follows:\n
 *          Fault ID = ((Module_Num << 12) | (Sub_Module_Num << 8) | Fault_Number within a submodule).\n
 *          Fault ID for OOB Utils module:<b><i>Module_Num = 0x0(OOB_SUB_MODULE_OOB_UTILS) and Sub_Module_Num = 0x0</i></b>
 *          calculated and starts from the following number:\n
 *          Fault ID = ((0 << 12) | (0 << 8) | 0)= 0x0000\n
 * @{
 */

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

#define    OOB_UTILS_FAULT_ID_GENERIC                 (0x0000)   /**< Generic Fault ID. This fault ID can be used for debug purposes.*/
#define    OOB_UTILS_FAULT_ID_REGISTRATON_FAILED      (0x0001)   /**< Fault ID for the OOB utilities registration with the platform failed.*/

/** @} oobUtilsModuleFaultCodes*/
/** @} oobFaultCodes*/

#endif // _OOB_UTILS_FAULT_H

