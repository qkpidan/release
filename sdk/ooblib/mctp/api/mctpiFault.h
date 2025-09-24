/**
 * @file mctpiFault.h
 *
 * @brief FaultCode definitions that are used by all MCTP modules.
 *
 * @details This file contains fault code definitions used in all MCTP modules.
 *
 *
 * @copyright Copyright 2022-2024 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _MCTP_FAULT_H
#define _MCTP_FAULT_H


/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */
/**
 * @addtogroup oobFaultCodes Fault Code Definitions for OOB Modules
 * @{
 */

/**
 * @defgroup mctpModuleFaultCodes Fault Code Definitions for MCTP Modules
 * @brief   Fault code definitions used for the MCTP modules.
 * @details Defines all possible fault IDs for the MCTP module.
 *          Fault ID is a 16-bit value. Bit 12-15 represent the OOB assigned module
 *          number of the MCTP module. Bits 8-11 represent the MCTP submodule number
 *          in case the MCTP module is divided into submodules, and Bits 0-7
 *          represent the unique fault number within a MCTP submodule.
 *          In general,  the OOB fault ID layout is as follows:\n
 *          Fault ID = ((Module_Num << 12) | (Sub_Module_Num << 8) | Fault_Number within a submodule).\n
 *          Fault ID for the MCTP module:<b><i>Module_Num = 0x1(OOB_SUB_MODULE_MCTP) and Sub_Module_Num = 0x0</i></b>
 *          is calculated and starts from the following number:\n
 *          Fault ID = ((1 << 12) | (0 << 8) | 0)= 0x1000\n
 * @{
 */

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */
#define    MCTP_FAULT_ID_GENREIC                                      (0x1000)   /**< Generic Fault ID. This fault ID can be used for debug purposes.*/
#define    MCTP_FAULT_ID_MCTP_MSGTAG_IS_FREE                          (0x1001)   /**< Indicates there is an attempt to free an unallocated MCTP message tag.*/
#define    MCTP_FAULT_ID_MCTP_MSGTAG_ALLOC_FAILED                     (0x1002)   /**< MCTP message tag allocation failure while sending a Discovery Notify command in MCTP Type 0 message handler.*/
#define    MCTP_FAULT_ID_EID_MAP_UPDATE_FAILED                        (0x1003)   /**< Indicates failure to update the EID-to-physical-transport information mapping while sending a Discovery Notify command in MCTP Type0 message handler.*/
#define    MCTP_FAULT_ID_NETWORK_INFO_FAILED                          (0x1004)   /**< MCTP network information allocation failure.*/
#define    MCTP_FAULT_ID_APP_NOT_FOUND_FOR_EXISTING_ASSEMBLY          (0x1005)   /**< Indicates a scenario where MCTP message assembly is in progress for a nonregistered MCTP application.*/
#define    MCTP_FAULT_ID_MSG_ASSEMBLY_TERMINATION_FAILED              (0x1006)   /**< MCTP message assembly termination failed in the MCTP APP.*/
#define    MCTP_FAULT_ID_MSG_RCVD_BY_APP_FAILED                       (0x1007)   /**< MCTP application encountered an error while receiving an assembled message.*/
#define    MCTP_FAULT_ID_MSG_SEND_COMPLETION_FAILED                   (0x1008)   /**< MCTP application encountered an error while receiving the send-completion of a message.*/
#define    MCTP_FAULT_ID_MSG_BUF_NOT_ALIGNED                          (0x1009)   /**< MCTP packet send failed with a nonaligned buffer.*/
#define    MCTP_FAULT_ID_I2C_STATUS_UNHANDLED                         (0x100A)   /**< Converting MCTP I2C status to MCTP send status failed due to an unhandled I2C status.*/
#define    MCTP_FAULT_ID_I2C_SEND_STATUS_UNHANDLED                    (0x100B)   /**< Converting MCTP send status to MCTP I2C status failed due to an unhandled MCTP status.*/
#define    MCTP_FAULT_ID_I2C_TIMER_NOT_STARTED                        (0x100C)   /**< MCTP I2C timer is not started.*/
#define    MCTP_FAULT_ID_MCTP_INSTANCE_ID_TIMER_NOT_STARTED           (0x100D)   /**< MCTP Instance ID timer is not started.*/
#define    MCTP_FAULT_ID_MCTP_ASSEMBLY_CTX_IN_USE                     (0x100E)   /**< MCTP Assembly Message Context in use during an assembly timeout condition check.*/
#define    MCTP_FAULT_ID_MCTP_WRONG_STATE                             (0x100F)   /**< MCTP Ctrl Message in the wrong state.*/
#define    MCTP_FAULT_ID_MCTP_WRONG_REQ_TYPE                          (0x1010)   /**< MCTP Ctrl Message incorrect request type. */
#define    MCTP_FAULT_ID_TRANS_MEDIUM_NOT_FOUND                       (0x1011)   /**< MCTP transport medium was not found during set EID.*/
#define    MCTP_FAULT_ID_WRONG_MSG_TYPE                               (0x1012)   /**< Wrong MCTP message type received while sending an MCTP Type 6 message.*/
#define    MCTP_FAULT_ID_INVALID_SEND_CTX                             (0x1013)   /**< Invalid send context while sending an MCTP Type 6 message.*/
#define    MCTP_FAULT_ID_INVALID_APP_IDX                              (0x1014)   /**< Invalid destination app index while routing an MCTP type 6 message.*/
#define    MCTP_FAULT_ID_SM_SPDM_MSG_SEND_COMPLETION_FAILED           (0x1015)   /**< Failure in processing of a send completion in the MCTP type 6 layer.*/
#define    MCTP_FAULT_ID_UNSUPPORTED_BINDING_TYPE                     (0x1016)   /**< Unsupported binding type received in the MCTP packet.*/
#define    MCTP_FAULT_ID_I3C_STATUS_UNHANDLED                         (0x1017)   /**< Converting MCTP I3C status to MCTP send status failed due to an unhandled I3C status.*/
#define    MCTP_FAULT_ID_I3C_SEND_STATUS_UNHANDLED                    (0x1018)   /**< Converting MCTP send status to MCTP I3C status failed due to an unhandled MCTP status.*/
#define    MCTP_FAULT_ID_I3C_TIMER_NOT_STARTED                        (0x1019)   /**< MCTP I3C timer is not started.*/
#define    MCTP_FAULT_ID_I3C_INVALID_FAIL_PKT_INDEX                   (0x101A)   /**< MCTP I3C invalid failed packet index received from platform.*/
#define    MCTP_FAULT_ID_SM_SPDM_MSG_ROUTING_FAILED                   (0x101B)   /**< SM SPDM message routing termination failed.*/
#define    MCTP_FAULT_ID_I2C_INVALID_FAIL_PKT_INDEX                   (0x101C)   /**< MCTP I2C invalid failed packet index received from platform.*/
#define    MCTP_FAULT_ID_MCTP_TX_RATE_LIMIT_TIMER_NOT_STARTED         (0x101D)   /**< MCTP TX RATE LIMIT timer is not started.*/


/** @} mctpModuleFaultCodes*/
/** @} oobFaultCodes*/
#endif //_MCTP_FAULT_H
