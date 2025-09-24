/**************************************************************************************
 *                                                                                    *
 *  @copyright (c) 2019-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.              *
 *                                                                                    *
 **************************************************************************************
 *
 *        @file  :  smApiDefs.h
 *        @brief :  System Manager API Definitions that are exposed to other internal
 *                  like fwInit and cli modules
 *     Programmer:  Prashantha HS
 *  Creation Date:  April 17, 2024
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  09/11/24  SYI  DCSG01794387: Add SMAPI function prototype used by scsi module
 *  07/09/24  KS   DCSG01743932: Add data structures for Switch Set Time API
 *  07/17/24  MG   DCSG01757552: Changed default for Event Notification HostPort to 0xFFFF
 *  04/17/24  SS   DCSG01669102: Separate Switch Management API files from PcieMgr Module.
 *
 *
 * @brief     This file consists of SwitchLib API Definitions that are exposed to other
 *            internal modules
 *
 *------------------------------------------------------------------------------------
 **/

#ifndef SM_API_EXT_H
#define SM_API_EXT_H

/**
 * @note All API Request and Response structures need to be packed
 *       Save current pragma state to be restored after all structure definitions
 **/
#pragma push
#pragma pack(4)


/** SM API Flags for send reply callback */
typedef enum _SM_API_CB_FLAGS
{
    SM_MSG_REPLY_SEND_FLAG_NONE     =  0, // No flags
    SM_MSG_REPLY_SEND_FLAG_WAIT_DONE,     // Do not return until reply sent
    SM_MSG_REPLY_SEND_FLAG_NO_WAIT,       // Function can return before reply fully sent
} SM_API_CB_FLAGS;

/** SM API callback function to send response */
typedef U16 (*SM_API_SEND_FUNC_PTR)(
            U32      Context,
            PU8      PtrPayload,
            U32      PayloadLen,
            U16      Status,
            U32      Flags               // Flags of enum SM_API_CB_FLAGS
            );


/** SM API Interface Request definitions */
typedef struct _SM_API_INTF_CMD_REQ
{
    U16   TransRspHdrLenBytes;               // This field is total size of transport data.
    U16   TransMaxPayloadBytes;              // A value 0 means the SMAPI is free to allocate and respond
                                             // with the size required to complete this command. A non-zero
                                             // value will be used by firmware as maximum payload size
                                             // allowed by transport. FW will only return the data with
                                             // size specified in this field.
    U16   CmdId;                             // Command Id for the payload.
    U16   ReqId;                             // PCIe requestor ID
    U16   DstPort;                           // Destination port
    U8    CliDebug:1;                        // TRUE if caller is CLI
    U8    SmApiCmdAllowed:1;                 // TRUE, SM_API command can be executed
                                             // FALSE, SM_API commadn should be failed
    U8    SmApiResponseSent:1;               // TRUE, If SMAPI command handler sent a response.
                                             // False, If SMAPI command handler has not sent response.
    U8    Reserved:5;
    U8    Reserved2;                         // Reserved
    U32   Context;                           // To be copied back in the output structure.
    U32   PacketLenBytes;                    // size of the SM Cmd request payload.
    SM_API_SEND_FUNC_PTR smApiSendRspCbFunc; // This is a function pointer to send response.
} SM_API_INTF_CMD_REQ, *PTR_SM_API_INTF_CMD_REQ;


/** SM API MCPU MSG payload definition */
typedef struct _SM_API_CMD_RSP
{
    PMG_MCPU_MSG_API_CMD_RSP_HDR CmdHdr;
    U8                           Payload[1];
} SM_API_CMD_RSP, *PTR_SM_API_CMD_RSP;

#define DEFAULT_EVENT_NOTIFICATION_HOST_PORT    0xFFFF
#define SMAPI_EVENT_BITFIELD_SIZE               2    /**< Size for event bitfield array in DWORDs (32 bits) */
/* typedef for enabling Event Notifications, little endian */
typedef struct _SM_ENABLED_EVENTS_BITFIELD {
    union {
        U32 eventBitfield[SMAPI_EVENT_BITFIELD_SIZE];
        struct
        {
            U32 trapTableChangeEvent :1;
            U32 ReservedLow :31;
            U32 ReservedHigh;
        }event;
    } u;
} SM_ENABLED_EVENTS_BITFIELD;

// Recurring time sync most be 2 days or more frequent than that.
// 172800000 = 48 hours. if this value is changed, also update the trace.
#define MAX_HOLD_TIME_SYNC_DURATION_MS 172800000
#define DEFAULT_BLOCKING_ISSUER_ID  0xFFFFFFFF //issuerID used by fw when no issuer ID is blocking

/** Interface function SM API Entry */
/******************************************************************************
 *
 * @Name:   smApiCmdHandler()
 *
 * @Description: Processes received System Management API Messages. The handler
 *               takes interface request structure and passes it down to the
 *               underlying SM API handler. The request structure has the callback
 *               function to process the send response.
 *
 * @param PtrSmApiIntfCmdReq - [In] Pointer to the interface request structure.
 * @param PtrPacket          - [In] Pointer to the SM API packet buffer.
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 *****************************************************************************/
PMG_STATUS
smApiCmdHandler(
    PTR_SM_API_INTF_CMD_REQ    PtrSmApiIntfCmdReq,
    PU8                        PtrPacket
    );



/******************************************************************************
 *
 * @Name:   smApiGetPayloadLen()
 *
 * @Description: This function returns the total request payload length and
 *               response payload length by peeking into SMAPI header.
 *
 * @param PtrPacket  - [In] Pointer to the request payload.
 * @param PtrReqLen  - [Out] Pointer to the request payload length.
 * @param PtrRespLen - [Out] Pointer to the response payload length.
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 * @note Function has multiple returns
 *
 *****************************************************************************/
PMG_STATUS
smApiGetPayloadLen(
    PU8       PtrPacket,
    PU32      PtrReqLen,
    PU32      PtrRespLen
    );



/******************************************************************************
 *
 * @Name:   smApiInit()
 *
 * @Description: This function is called from the firmware initialization and
 *               it creates necessary resources for SMAPI module.
 *
 * @param  - None
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 *****************************************************************************/
PMG_STATUS smApiInit(void);




/******************************************************************************
 *
 * @Name:   smApiHandleScsiWriteCmd()
 *
 * @Description: This function handles SCSI write tunneled SMAPI command
 *               Interaface request structure is allocated locally on the stack and is
 *               initialized and passed into SMAPI handler. The handler routine returns
 *               and allocated response structure and invoke smApiHandleScsiWriteResp
 *
 * @param Size - Size of PtrSrcData buffer
 * @param PtrSrcData - Pointer to the scsi write command payload buffer
 *
 *****************************************************************************/
U16
smApiHandleScsiWriteCmd(
    U32 Size,
    PU8 PtrSrcData
    );




/******************************************************************************
 *
 * @Name:   smApiHandleScsiReadCmd()
 *
 * @Description: This function handles SCSI read buffer command to fetch SMAPI response
 *
 * @param Offset - Scsi read buffer offset from CDB, treat as offset within SMAPI response
 * @param PtrPmgProp - Size of scsi read command buffer
 * @param PtrDstData - Pointer to scsi read command buffer
 *
 *****************************************************************************/
PMG_STATUS
smApiHandleScsiReadCmd(
    U32 Offset,
    U32 Size,
    PU8 PtrDstData
    );

#pragma pop

/** @} */

#endif /* !defined SM_API_EXT_H */


