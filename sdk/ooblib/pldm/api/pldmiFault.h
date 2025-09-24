/**
 * @file pldmiFault.h
 *
 * @brief Fault code definitions that are used by the PLDM Base module.
 *
 * @details This file contains definitions for fault codes in the PLDM base
 *          module and related definitions.
 *
 * @copyright Copyright 2022 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _PLDM_FAULT_H
#define _PLDM_FAULT_H

/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */
/**
 * @addtogroup oobFaultCodes Fault Code Definitions for OOB Modules
 * @{
 */


/**
 * @defgroup pldmBaseModuleFaultCodes Fault Code Definitions for the PLDM Base Module
 * @brief Fault code definitions used for the PLDM Base module.
 * @details Defines all possible fault IDs for the PLDM base module.
 *          Fault ID is a 16-bit value. Bits 12-15 represent the OOB assigned module
 *          number of the PLDM module, Bits 8-11 represent the PLDM submodule number
 *          in case the PLDM module is divided into submodules, and Bits 0-7
 *          represent the unique fault number within a PLDM submodule. The PLDM base module
 *          is a submodule of the PLDM module with PLDM message type 0.
 *          In general, the PLDM fault ID layout is as follows:\n
 *          Fault ID = ((Module_Num << 12) | (Sub_Module_Num << 8) | Fault_Number within a submodule).\n
 *          Fault ID for PLDM module:<b><i>Module_Num = 0x2(OOB_SUB_MODULE_PLDM) and Sub_Module_Num = 0 (PLDM Type 0)</i></b>
 *          is calculated and starts from the following number: \n
 *          Fault ID = ((2 << 12) | (0 << 8) | 0)= 0x2000\n
 * @{
 */


/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

#define    PLDM_FAULT_ID_GENERIC                                      (0x2000)   /**< Generic Fault ID. This fault ID can be used for debug purposes.*/
#define    PLDM_FAULT_ID_INSTANCE_ID_ALLOC_FAILED                     (0x2001)   /**< Fault ID for a PLDM instance ID allocation failure.*/
#define    PLDM_FAULT_ID_INSTANCE_ID_ALREADY_FREE                     (0x2002)   /**< Fault ID for an instance ID already free. */
#define    PLDM_FAULT_ID_CMD_CTX_NULL                                 (0x2003)   /**< Fault ID for attempting to access a NULL PLDM command context.*/
#define    PLDM_FAULT_ID_MSG_ABORT_FAILED                             (0x2004)   /**< Fault ID for when the PLDM application failed to abort a message.*/
#define    PLDM_FAULT_ID_MSG_ABORT_FAILED_1                           (0x2005)   /**< Fault ID for when the PLDM application failed to abort a message.*/
#define    PLDM_FAULT_ID_APP_NUM_REQRCV_NOT_POSITIVE                  (0x2006)   /**< Number of PLDM requests received by an application become nonpositive when the number should be a positive number.*/
#define    PLDM_FAULT_ID_APP_NUM_REQRCV_NOT_POSITIVE_1                (0x2007)   /**< Number of PLDM requests received by an application become nonpositive when the number should be a positive number.*/
#define    PLDM_FAULT_ID_APP_NUM_REQRCV_NOT_POSITIVE_2                (0x2008)   /**< Number of PLDM requests received by an application become nonpositive when the number should be a positive number.*/
#define    PLDM_FAULT_ID_APP_NUM_REQSEND_NOT_POSITIVE                 (0x2009)   /**< Number of PLDM requests sent by an application become nonpositive when the number should be a positive number.*/
#define    PLDM_FAULT_ID_APP_NUM_REQSEND_NOT_POSITIVE_1               (0x200A)   /**< Number of PLDM requests sent by an application become nonpositive when the number should be a positive number.*/
#define    PLDM_FAULT_ID_TERMINUS_NUM_REQRCV_NOT_POSITIVE             (0x200B)   /**< Number of PLDM requests received by a PLDM terminus become nonpositive when the number should be a positive number.*/
#define    PLDM_FAULT_ID_TERMINUS_NUM_REQRCV_NOT_POSITIVE_1           (0x200C)   /**< Number of PLDM requests received by a PLDM terminus become nonpositive when the number should be a positive number.*/
#define    PLDM_FAULT_ID_TERMINUS_NUM_REQRCV_NOT_POSITIVE_2           (0x200D)   /**< Number of PLDM requests received by a PLDM terminus become nonpositive when the number should be a positive number.*/
#define    PLDM_FAULT_ID_TERMINUS_NUM_REQSEND_NOT_POSITIVE            (0x200E)   /**< Number of PLDM requests sent by a PLDM terminus become nonpositive when the number should be a positive number.*/
#define    PLDM_FAULT_ID_TERMINUS_NUM_REQSEND_NOT_POSITIVE_1          (0x200F)   /**< Number of PLDM requests sent by a PLDM terminus become nonpositive when the number should be a positive number.*/
#define    PLDM_FAULT_ID_INSTANCEID_TIMER_FAILED_TO_STOP              (0x2010)   /**< Instance ID expiration timer could not be stopped.*/
#define    PLDM_FAULT_ID_INSTANCEID_TIMER_FAILED_TO_START             (0x2011)   /**< Instance ID expiration timer could not be started.*/
#define    PLDM_FAULT_ID_RETRY_TIMER_FAILED_TO_STOP                   (0x2012)   /**< PLDM request retry timer could not be stopped.*/
#define    PLDM_FAULT_ID_RETRY_TIMER_FAILED_TO_START                  (0x2013)   /**< PLDM request retry timer could not be started.*/
#define    PLDM_FAULT_ID_TIMEOUT_MSG_PROCESS_FAILED                   (0x2014)   /**< PLDM application failed to process a timeout request message.*/
#define    PLDM_FAULT_ID_RESP_MSG_PROCESS_FAILED                      (0x2015)   /**< PLDM application failed to process the response of a request message that it had sent.*/
#define    PLDM_FAULT_ID_MSG_FRAME_ALLOC_FAILED                       (0x2016)   /**< Fault ID for a PLDM message frame allocation failure.*/
#define    PLDM_FAULT_ID_MSG_FRAME_ALLOC_FAILED_1                     (0x2017)   /**< Fault ID for a PLDM message frame allocation failure (used in separate location).*/
#define    PLDM_FAULT_ID_MSG_CTX_ALLOC_FAILED                         (0x2018)   /**< Fault ID for a PLDM command context allocation failure.*/
#define    PLDM_FAULT_ID_MSG_CTX_ALLOC_FAILED_1                       (0x2019)   /**< Fault ID for a PLDM command context allocation failure (used separate location).*/
#define    PLDM_FAULT_ID_IN_WRONG_FUNCTION                            (0x201A)   /**< In a function that should never be called.*/
#define    PLDM_FAULT_ID_MSG_FREE_COUNT_NOT_POSITIVE                  (0x201B)   /**< PLDM free message count become nonpositive when the count should be a positive number.*/
#define    PLDM_FAULT_ID_NUM_REQ_FRAME_ALLOCATED_NOT_POSITIVE         (0x201C)   /**< Allocated PLDM request message frame count become nonpositive when the count should be a positive number.*/
#define    PLDM_FAULT_ID_NUM_RESP_FRAME_ALLOCATED_NOT_POSITIVE        (0x201D)   /**< Allocated PLDM response message frame count become nonpositive when the count should be a positive number.*/
#define    PLDM_FAULT_ID_MCTP_MSG_INFO_INDEX_BEYOND_RANGE             (0x201E)   /**< Attempt to use an out-of-range index for the MCTP message information structure.*/
#define    PLDM_FAULT_ID_MCTP_MSG_INFO_NOT_IN_USE                     (0x201F)   /**< Attempt to free MCTP message information that is not in use.*/
#define    PLDM_FAULT_ID_VALID_MCTP_MSG_INFO_NOT_FOUND                (0x2020)   /**< Attempt to access nonvalid MCTP message information.*/
#define    PLDM_FAULT_ID_MCTP_MSG_TAG_ALLOC_FAILED                    (0x2021)   /**< Fault ID for MCTP message tag allocation failure.*/
#define    PLDM_FAULT_ID_INVALID_PARAM_FOR_GET_DESC                   (0x2022)   /**< Fault ID for giving invalid parameters while getting dev ID record descriptors. */
#define    PLDM_FAULT_ID_RSP_MSG_FRAME_FREE_IN_WRONG_STATE            (0x2023)   /**< Fault ID for the wrong state while freeing the response message frame. */
#define    PLDM_FAULT_ID_SEND_COMP_REQ_FAILED                         (0x2024)   /**< Fault ID for a request send completion failure to the PLDM application. */
#define    PLDM_FAULT_ID_SEND_COMP_WRONG_STATE                        (0x2025)   /**< Fault ID for the wrong state in send completion. */
#define    PLDM_FAULT_ID_SEND_COMP_RSP_FAILED                         (0x2026)   /**< Fault ID for a response send completion failure to the PLDM application. */

/** @} pldmBaseModuleFaultCodes*/
/** @} oobFaultCodes*/
#endif // _PLDM_FAULT_H
