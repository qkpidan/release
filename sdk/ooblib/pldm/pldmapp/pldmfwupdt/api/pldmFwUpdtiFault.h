/**
 * @file pldmFwUpdtiFault.h
 *
 * @brief Fault code definitions that are used by the PLDM firmare update module.
 *
 * @details This file contains definitions for fault codes in the PLDM Firmware
 *          Update module and related definitions.
 *
 * @copyright Copyright 2022 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _PLDM_FW_UPDT_FAULT_H
#define _PLDM_FW_UPDT_FAULT_H

/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */

/**
 * @addtogroup oobFaultCodes Fault Code Definitions for OOB Modules
 * @{
 */


/**
 * @defgroup pldmFwUpdtModuleFaultCodes Fault Code Definitions for PLDM Firmware Update Module
 * @brief Fault code definitions used for the PLDM firmware update module.
 * @details Defines all possible faults IDs for the PLDM firmware update module.
 *          Fault ID is a 16-bit value. Bits 12-15 represent the OOB assigned module
 *          number of the PLDM module, Bits 8-11 represent the PLDM submodule number
 *          in case the PLDM module is divided into submodules and Bits 0-7
 *          represent the unique fault number within a PLDM submodule. The PLDM firmware update
 *          module is a submodule within the PLDM module with PLDM message type 5.
 *          In general, the PLDM Type 5 fault ID layout is as follows:\n
 *          Fault ID = ((Module_Num << 12) | (Sub_Module_Num << 8) | Fault_Number within a submodule).\n
 *          Fault ID for PLDM Firmware Update module:<b><i>Module_Num = 0x2(OOB_SUB_MODULE_PLDM) and Sub_Module_Num = 0x5(PLDM Type 5)</i></b>
 *          is calculated and starts from the following number: \n
 *          Fault ID = ((2 << 12) | (5 << 8) | 0)= 0x2500\n
 * @{
 */

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

#define    PLDM_FWUPDT_FAULT_ID_GENERIC                                    (0x2500) /**< Generic Fault ID. This fault ID can be used for debug purposes.*/
#define    PLDM_FWUPDT_FAULT_ID_REG_WITH_BASE_FAILED                       (0x2501) /**< PLDM Type 5 application registration with the PLDM base failed.*/
#define    PLDM_FWUPDT_FAULT_ID_FRAME_GET_FAILED1                          (0x2502) /**< PLDM Type 5 message frame allocation failed with an invalid message type or quota over.*/
#define    PLDM_FWUPDT_FAULT_ID_FRAME_GET_FAILED2                          (0x2503) /**< PLDM Type 5 message frame allocation failed for the response message frame as retval is not okay.*/
#define    PLDM_FWUPDT_FAULT_ID_REQ_SEND_FAILED                            (0x2504) /**< PLDM Type 5 request message send failed with an error or invalid parameter.*/
#define    PLDM_FWUPDT_FAULT_INVALID_APP_ID                                (0x2505) /**< PLDM Type 5 message received an invalid APP ID.*/
#define    PLDM_FWUPDT_FAULT_ID_RESP_SEND_FAILED                           (0x2506) /**< PLDM Type 5 response message send failed.*/
#define    PLDM_FWUPDT_FAULT_ID_TIMER_START_FAILED                         (0x2507) /**< PLDM Type 5 request message timer start failed.*/
#define    PLDM_FWUPDT_FAULT_ID_GET_FW_BUILD_DETAILS_FAILED                (0x2508) /**< PLDM Type 5 getting firmware build details from the platform failed.*/
#define    PLDM_FWUPDT_FAULT_ID_COMMAND_TIMEOUT_OCCURED                    (0x2509) /**< PLDM Type 5 commands sent to the update agent (UA) timed out.*/
#define    PLDM_FWUPDT_FAULT_ID_CORRUPT_RESP                               (0x250A) /**< PLDM Type 5 command response received from the UA is corrupted.*/
#define    PLDM_FWUPDT_FAULT_ID_EXIT_FW_UPDT_FAILED                        (0x250B) /**< Exiting firmware update process failed.*/
#define    PLDM_FWUPDT_FAULT_ID_INTERNAL_CANCEL_FAILED                     (0x250C) /**< PLDM Type 5 internal cancel request with the shim layer failed.*/
#define    PLDM_FWUPDT_FAULT_ID_RSP_FRAME_SIZE_GET_FAILED                  (0x250D) /**< PLDM Type 5 response frame size is less than the expected value. */

/** @} pldmFwUpdtModuleFaultCodes*/
/** @} oobFaultCodes*/
#endif // _PLDM_FW_UPDT_FAULT_H
