/***************************************************************************
 *                                                                         *
 *  (c) 2022-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *
 *           Name:  shaliSmmFwShimApi.h
 *          Title:  SMM integration prototypes
 *     Programmer:  Pulkit Tanwar
 *  Creation Date:  November 22, 2022
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  05/15/23  JA   DCSG01491361: CSET DCSG01476668: Changes to shaliSmmFwSmmInitialize API
 *  11/22/22  PT   DCSG01314154: Initial version.
 *
 *
 * Description
 * ------------
 * This file contains the prototypes and definitions for integrating the main
 * firmware with SMM.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _SHALISMMFWSHIM_H
#define _SHALISMMFWSHIM_H

#include "smmiIpcInterface.h"


/** Firmware status for SHAL SMM interface */
typedef enum _SHALI_SMMFW_STATUS
{
    SHALI_SMMFW_STATUS_SUCCESS           = 0x00, /**< Success Status */
    SHALI_SMMFW_STATUS_FAILED            = 0x01, /**< Generic Error Status */
    SHALI_SMMFW_STATUS_QFULL             = 0x02, /**< IPC queue for requests full */
    SHALI_SMMFW_STATUS_QEMPTY            = 0x03, /**< IPC queue empty */
    SHALI_SMMFW_STATUS_INVALID_PARAMETER = 0x04, /**< Invalid parameter in request */
    SHALI_SMMFW_STATUS_NO_RESOURCE       = 0x05, /**< Operation failed due to resource constraint */
    SHALI_SMMFW_STATUS_INIT_PENDING      = 0x06, /**< Initialization pending */
    SHALI_SMMFW_STATUS_MAX                       /**< Delimiter for status values */
} SHALI_SMMFW_STATUS;

/**
 *
 * @Name: shaliSmmFwSPDMProcess()
 *
 * @Description: This function sends a SPDM type 5 request to SMM for
 *               processing. This function returns immediately to the caller.
 *               The caller will receive the request response asynchronously via
 *               a different call when the the response is received from SMM.
 *
 * @param PtrSpdmMessage  Pointer to the SPDM request to be sent to SMM. This
 *               needs to be defined by the SPDM layer in the firmware.
 *
 * @return #SHALI_SMMFW_STATUS based on operation status
 *
 * @note This function has multiple returns
 * @note This API will be defined only for main firmware.
 ******************************************************************************/
SHALI_SMMFW_STATUS shaliSmmFwSPDMProcess(void *PtrSpdmMessage);


/**
 *
 * @Name: shaliSmmSpdmRespProcess
 *
 * @Description: This function sends a SPDM type 5 response from SMM
 *               to SPDM-MCTP layer (of main firmware).
 *
 * @param PtrSpdmMessage  Pointer to the SPDM response to be sent to
 *                        SPDM-MCTP layer (of main firmware)
 *                        This function is deined in the SPDM-MCTP layer
 *                        of the main firmware.
 *
 * @retval SHALI_SMMFW_STATUS_SUCCESS The response was sent succesfully by SPDM-MCTP layer (of main firmware).
 * @retval SHALI_SMMFW_STATUS_FAILED  Failed to send response message..
 *
******************************************************************************/
SHALI_SMMFW_STATUS shaliSmmSpdmRespProcess(void *PtrSpdmMessage);

/**
 *
 * @Name: shaliSmmFwSmmInitialize()
 *
 * @Description: This function performs the start of day initialization required
 *               to process the SMM requests and responses in the main firmware.
 *
 * @param[in] PtrSmmInitParam - Ptr to @ref SMMI_INIT_PARAM
 *
 * @retval SHALI_SMMFW_STATUS_SUCCESS Initialization completed
 * @retval SHALI_SMMFW_STATUS_FAILED Initialization failed
 * @retval SHALI_SMMFW_STATUS_NO_RESOURCE One of the resources required is not available
 *
 * @note This function has multiple returns.
 * @note This API will be defined only for main firmware.
 ******************************************************************************/
SHALI_SMMFW_STATUS shaliSmmFwSmmInitialize(PTR_SMMI_INIT_PARAM PtrSmmInitParam);

/**
 *
 * @Name: shaliSmmFwSecSvcFrameAlloc()
 *
 * @Description: This function allocates a frame for the SVC SMM request.
 *
 * @param[out] PtrFrame  Pointer to the allocated frame
 *
 * @retval SHALI_SMMFW_STATUS_SUCCESS Frame allocated
 * @retval SHALI_SMMFW_STATUS_FAILED Frame allocation failed
 * @retval SHALI_SMMFW_STATUS_INVALID_PARAMETER Initialization pending
 * @retval SHALI_SMMFW_STATUS_INIT_PENDING SMM initialization pending
 *
 * @note This function has multiple returns
 * @note This API will be defined only for main firmware.
 ******************************************************************************/
SHALI_SMMFW_STATUS shaliSmmFwSecSvcFrameAlloc(PTR_SMMI_SVC_REQUEST *PtrFrame);

/**
 *
 * @Name: shaliSmmFwSecSvcFrameFree()
 *
 * @Description: This function frees an allocated SVC request frame
 *
 * @param PtrFrame  Pointer to frame to be freed
 * @note This API will be defined only for main firmware.
 ******************************************************************************/
void shaliSmmFwSecSvcFrameFree(PTR_SMMI_SVC_REQUEST PtrFrame);

/**
 *
 * @Name shaliSmmFwSecureTaskProcess()
 *
 * @Description This function sends a secure service task to SMM for processing.
 *              To emulate the synchronus processing by HAL for these tasks, this
 *              routine will block and wait for the response from SMM before
 *              before returning back to the caller.
 *
 * @param PtrSvcReq Pointer to @ref SMMI_SVC_REQUEST
 *
 * @retval SHALI_SMMFW_STATUS_SUCCESS Request processed successfully.
 * @retval SHALI_SMMFW_STATUS_INVALID_PARAMETER Input parameters invalid.
 * @retval SHALI_SMMFW_STATUS_NO_RESOURCE Mutex get failed.
 * @retval SHALI_SMMFW_STATUS_INIT_PENDING SMM initialization pending
 * @retval SHALI_SMMFW_STATUS_FAILED Failed to process request.
 *
 * @note This function has multiple returns
 * @note This API will be defined only for main firmware.
 ******************************************************************************/
SHALI_SMMFW_STATUS shaliSmmFwSecureTaskProcess(PTR_SMMI_SVC_REQUEST PtrSvcReq);

/**
 *
 * @Name:   shaliSmmFwDebugTraceStringGet()
 *
 * @Description:  This function allows caller to get a SMM trace
 *                string for given string index.
 *
 * @param  StringIndex - trace string index
 *
 * @return char * - Pointer to trace string for given string index.
 * @note This API will be defined only for main firmware.
 ******************************************************************************/
char *shaliSmmFwDebugTraceStringGet(U16 StringIndex);

/**
 *
 * @Name:   shaliSmmFwMaxTraceStringCountGet()
 *
 * @Description:  This function returns the max number of SMM trace strings.
 *
 * @return  U32 - Max number of SMM trace strings.
 * @note This API will be defined only for main firmware.
 ******************************************************************************/
U32 shaliSmmFwMaxTraceStringCountGet(void);

/**
 *
 * @Name:   shaliSmmFwSendKeepAlive()
 *
 * @Description:  This function sends the keep alive message to SMM
 * @note This API will be defined only for main firmware.
 ******************************************************************************/
void shaliSmmFwSendKeepAlive(void);

/**
 *
 * @Name:   shaliSmmFwGetWatchDogCount()
 *
 * @Description:  This function sends the keep alive message to SMM
 *
 * @return Returns the value of the watchdog count maintained between FW and SMM
 * @note This API will be defined only for main firmware.*
 ******************************************************************************/
U32 shaliSmmFwGetWatchDogCount(void);

/**
 *
 * @Name shaliSmmFwSecureTaskBootTimeProcess()
 *
 * @Description This function allows initial boot time secure services for
 *              limited operations before the complete send recieve interface
 *              which relies on threads is setup. This is only for operations
 *              critial for boot time recovery. SMM will already be up and can
 *              process the request. This function will not use threads and
 *              block on the request for completion in a tight while loop.
 *              Since the frame allocation is not complete yet, the caller should
 *              build the frame from its own stack/memory and send it.
 *
 * @param PtrSvcReq Pointer to @ref SMMI_SVC_REQUEST
 *
 * @retval #SHALI_SMMFW_STATUS Based on operation status
 *
 * @note This interface is available only for #SMMI_SVC_OP_SEC_BOOT_STATUS_UPDATE
 *       for now.
 ******************************************************************************/
SHALI_SMMFW_STATUS shaliSmmFwSecureTaskBootTimeProcess(PTR_SMMI_SVC_REQUEST PtrSvcReq);

#endif // _SHALISMMFWSHIM_H
