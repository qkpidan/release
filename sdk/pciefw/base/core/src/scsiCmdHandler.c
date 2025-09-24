/***************************************************************************
 *                                                                         *
 *  (c) 2008-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  scsiCmdHandler.c
 *          Title:  SCSI Cmd Target Handler
 *     Programmer:  Shankar More
 *  Creation Date:  March 4th, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   ------------------------------------------------------
 *  04/08/19  PU    PEXSW-1037: Fixed Coverity 22346 - Null Pointer Dereference
 *  03/05/19  HS    PEXSW-954: Modified the MPI SCSI IO Request to honor
 *                  the Skip Count field.
 *  07/14/17  BP    SCGCQ01395903: Added null parameter checks.
 *  06/02/16  BP    SCGCQ01086573: Added macros for SCSI sense data fields.
 *  05/11/16  KAM   SCGCQ00896527: Fixed unit attention initialization
 *  05/04/16  BP    SCGCQ01074057: Clarified SCSI status enumerations.
 *  04/08/16  BP    SCGCQ01060050: Moved platform-specific code to
 *                  scsiPlatform.c.
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT elements to SCSI.
 *  03/28/16  BP    SCGCQ01046330: Changed SSPT into a protocol-agnostic
 *                  SCSI command handler.
 *  03/14/16  BP    SCGCQ01046327: Declared functions static. Corrected
 *                  Doxygen-style comments.
 *  02/04/16  KAM   SCGCQ01024657: In sspTCmdHlrSendInquiryRsp() ensure
 *                  ptrFwHeader is not NULL (as it will be when a RAM image
 *                  is active) before trying to fetch a firmware version.
 *                  Removed a reference to RW_BUFFER_ID_LOGICAL_BOOT_LOADER.
 *  12/09/15  BP    SCGCQ00983750: PtrExtndCmdHlrCb() no longer requires
 *                  parameter cast to PU8.
 *  02/24/15  KAM   Initial version for Dragon seeded from Cub.
 *
 *  Description
 *  ------------
 *  This file implements functionality for processing of SCSI Cmds.
 */

#include "stdio.h"             /* For sprintf usage            */
#include "string.h"            /* For memcpy and memset usage  */
#include "haliApi.h"           /* For haliAssert()             */
#include "scsiCmdHandler.h"
#include "scsiUnitAttention.h"
#include "scsiTransport.h"
#include "fwTraceDebug.h"
#include "scsiPlatform.h"

/* SCSI Cmd Handler Related Global Variable */
SCSI_GLOBAL_VARS    gScsiCmdHlrGlobalVar;

/* SCSI Unit Attention */
extern PTR_SCSI_UA gPtrScsiUa;

/** @addtogroup scsiCmdHandler
 *  @{ */

/**
 * @Name:   scsiCmdHlrSendReportLunsRsp()
 *
 * @Description:  Formats and transmits the SCSI report luns response.
 *
 * @param PtrCmdData       - Pointer to command data structure
 *
 * @param AllocationLength - The max number of bytes in the response.
 *
 * @return  SCSI_CMD_STATUS indicating success or failure of IO.
 *
 *****************************************************************************/
static SCSI_CMD_STATUS
    scsiCmdHlrSendReportLunsRsp(PTR_SCSI_CMD_DATA PtrCmdData,
                                U32 AllocationLength)
{
    PU8 ptrDataIU;
    U32 szDataIUInBytes;
    PTR_SCSI_LUN_REPORT_t ptrScsiReportLunsRsp;
    SCSI_CMD_STATUS returnStatus;
    const int maxPayloadBytes = sizeof(SCSI_LUN_REPORT_t);

    haliAssert( PtrCmdData, FAULT_CODE_BUG );

    /* Compute the Report LUN Rsp Frm length we need to send for initializing
     * the data
     */
    szDataIUInBytes = MIN( AllocationLength, maxPayloadBytes );

    /* Check if allocation length is 0 */
    if( szDataIUInBytes == 0 )
    {
        /* An allocation length of zero specifies that no data shall be
         * transferred. This condition shall not be considered as an error.
         * Return no response to the host.
         */
        returnStatus = SCSI_STATUS_CMD_SUCCESS;
    }
    else
    {
        /* Allocating size of pool memory. */
        ptrDataIU = (PU8) malloc(maxPayloadBytes);

        if( NULL != ptrDataIU )
        {
            /* Set the buffer to zero */
            memset( ptrDataIU, 0, szDataIUInBytes);

            ptrScsiReportLunsRsp = (PTR_SCSI_LUN_REPORT_t)&ptrDataIU[SCSI_BYTE_0];

            /* We only need to set the LunListLength because we only support lun 0
             * and all fields are already Zero
             */
            ptrScsiReportLunsRsp->LunListLength
                                     = SWAP_BYTES_IN_U32(sizeof(SCSI_LUN_LEVELS_t));

            /* Send data to the host */
            returnStatus = scsiCmdWriteData( ptrDataIU,
                                             PtrCmdData->SkipCount,
                                             szDataIUInBytes,
                                             PtrCmdData->PtrTransportData );

            /* Freeing the allocated Data IU */
            free(ptrDataIU);

        }
        else
        {
            /* Returning error on malloc failure */
            returnStatus = SCSI_STATUS_CMD_FAILURE_WITHOUT_SENSE;
        }

    }

    return returnStatus;
}


/**
 * @Name:   scsiCmdHlrProcessInquiryCmd()
 *
 * @Description:  This function process CDB and sends data for Inquiry cmd to
 *                the host.
 *
 * @param PtrCmdData - Pointer to the Cmd Data containing CDB, Host identifier,
 *                     LUN status, etc. received from Host. The Response field,
 *                     which is used for composing the command's response to
 *                     the host, will be populated with the result.
 *
 * @note PtrCmdData->Response.RetTypCmdStatus contains value of
 *       SCSI_CMD_STATUS
 *
 *****************************************************************************/
static void scsiCmdHlrProcessInquiryCmd( PTR_SCSI_CMD_DATA PtrCmdData )
{
    PU8 ptrCDB;
    U32 allocationLength;
    BOOL flagReturnCheckCondition = FALSE;
    PTR_SCSI_GLOBAL_VARS ptrCmdHlrGblVars = scsiGetCmdHlrGlobalVarPtrMacro();
    SCSI3_InquiryCDB_t * ptrInquiry;

    haliAssert( PtrCmdData, FAULT_CODE_BUG );
    /* Getting pointer to the CDB to be processed from the Cmd Data */
    ptrCDB = PtrCmdData->CDB;

    /* Make sure the VPD bit isn't set */
    ptrInquiry = (SCSI3_InquiryCDB_t *)ptrCDB;

    /* Make sure the inquiry isn't requesting a EVPD page */
    if( (ptrInquiry->LUN_EVPD == 0) && (ptrInquiry->EVPDPageCode == 0) )
    {
        allocationLength = ptrCDB[SCSI_BYTE_3] << 8 | ptrCDB[SCSI_BYTE_4];

        /* Compose the standard inquiry response */
        PtrCmdData->Response.RetTypCmdStatus =
                         scsiCmdHlrSendInquiryRsp(PtrCmdData,
                                                  allocationLength );
    }
    else
    {
        /* Sanity check for the EVPD bit and related fields; if the EVPD bit is
         * set to 0 then the EVPDPageCode field MUST be set to 0.
         */
        if( (ptrInquiry->LUN_EVPD == 0) && (ptrInquiry->EVPDPageCode != 0))
        {
            PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey
                            = SK_ILLEGAL_REQUEST;
            PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq
                            = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
            PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific
                            = 0;
            PtrCmdData->Response.RetTypCmdStatus
                            = SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
        }
        else
        {
            /* Check if we support the requested code */
            if( (ptrInquiry->EVPDPageCode == SCSI_VPD_PAGE_TYPE_SUPPORTD_VPD_PAGES) ||
                (ptrInquiry->EVPDPageCode == SCSI_VPD_PAGE_TYPE_DEV_IDENTIFCN)      ||
                (ptrInquiry->EVPDPageCode == SCSI_VPD_PAGE_TYPE_UNIT_SERIAL_NUM) )
            {
                /* Check to see if page 80h data is present, if not then we
                 * can't service a page 80h request.
                 */
                if( (ptrCmdHlrGblVars->Flags.VpdPage80Present == 0) &&
                    (ptrInquiry->EVPDPageCode == SCSI_VPD_PAGE_TYPE_UNIT_SERIAL_NUM) )
                {
                    flagReturnCheckCondition = TRUE;
                }
            }
            else
            {
                /* This is a non-supported VPD page */
                flagReturnCheckCondition = TRUE;
            }

            /* Process the Inquiry or return a check cond depending on flag */
            if( flagReturnCheckCondition == FALSE )
            {
                allocationLength = ptrCDB[SCSI_BYTE_3] << 8 | ptrCDB[SCSI_BYTE_4];

                /* Compose the EVPD inquiry response */
                PtrCmdData->Response.RetTypCmdStatus =
                  scsiCmdHlrSendVpdInquiryRsp(PtrCmdData,
                                              ptrInquiry->EVPDPageCode,
                                              allocationLength);
            }
            else
            {
                PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey
                            = SK_ILLEGAL_REQUEST;
                PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq
                            = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
                PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific
                            = 0;
                PtrCmdData->Response.RetTypCmdStatus
                            = SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
            }
        }
    }
}


/**
 * @Name:   scsiCmdHlrProcessMaintenanceIn()
 *
 * @Description:  This function processes MAINTENANCE IN CDB format commmands
 *                from host.
 *
 * @param   PtrCmdData - Pointer to SCSI command data structure
 *
 *****************************************************************************/
static void scsiCmdHlrProcessMaintenanceIn( PTR_SCSI_CMD_DATA PtrCmdData )
{
    U32 allocLength;
    U32 size;
    PTR_SCSI_GLOBAL_VARS ptrCmdHlrGblVars = scsiGetCmdHlrGlobalVarPtrMacro();
    PTR_SCSI_MAINTENANCE_IN_CDB ptrScsiCmd;

    haliAssert( PtrCmdData, FAULT_CODE_BUG );
    ptrScsiCmd = (PTR_SCSI_MAINTENANCE_IN_CDB)PtrCmdData->CDB;

    /* Handle the Service Action */
    switch( ptrScsiCmd->ServiceAction )
    {
        case SA_REPORT_TIMESTAMP:
        {
            PTR_SCSI_REPORT_TIMESTAMP_CMD ptrReportTimeStampCmd;
            SCSI_REPORT_TIMESTAMP_RESPONSE response;
            U64 systemClock;

            ptrReportTimeStampCmd = (PTR_SCSI_REPORT_TIMESTAMP_CMD)ptrScsiCmd;
            allocLength = SWAP_BYTES_IN_U32(ptrReportTimeStampCmd->AllocationLength);

            systemClock = scsiGetClockMs();

            size = MIN(allocLength, sizeof(response));

            memset(&response, 0, sizeof(response));

            /* Param data length is a U16 that must be byte swapped */
            response.TimeStampParamDataLen =
                SWAP_BYTES_IN_U16(REPORT_TIMESTAMP_PARAM_DATA_LENGTH);

            response.TimeStampOrigin = ptrCmdHlrGblVars->TimestampOrigin;

            /* Set the time stamp */
            response.TimeStamp[0] = (systemClock.Field.High & 0x0000FF00) >> 8;
            response.TimeStamp[1] =  systemClock.Field.High & 0x000000FF;
            response.TimeStamp[2] = (systemClock.Field.Low  & 0xFF000000) >> 24;
            response.TimeStamp[3] = (systemClock.Field.Low  & 0x00FF0000) >> 16;
            response.TimeStamp[4] = (systemClock.Field.Low  & 0x0000FF00) >> 8;
            response.TimeStamp[5] =  systemClock.Field.Low  & 0x000000FF;

            /* Send the data to the requesting initiator */
            PtrCmdData->Response.RetTypCmdStatus =
                scsiCmdWriteData( (PU8)&response,
                                   PtrCmdData->SkipCount,
                                   size,
                                   PtrCmdData->PtrTransportData );
            break;
        }
        default:
        {
            PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey
                            = SK_ILLEGAL_REQUEST;
            PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq
                            = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
            PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific
                            = 0;
            PtrCmdData->Response.RetTypCmdStatus
                            = SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
        }
    }

    return;
}


/**
 * @Name:   scsiCmdHlrProcessMaintenanceOut()
 *
 * @Description:  This function processes MAINTENANCE OUT CDB format commmands
 *                from host.
 *
 * @param   PtrCmdData - Pointer to SCSI command data structure
 *
 *****************************************************************************/
static void scsiCmdHlrProcessMaintenanceOut( PTR_SCSI_CMD_DATA PtrCmdData )
{
    U32 paramLength;
    PTR_SCSI_GLOBAL_VARS ptrCmdHlrGblVars = scsiGetCmdHlrGlobalVarPtrMacro();
    SCSI_CMD_STATUS cmdStatus;
    PTR_SCSI_MAINTENANCE_OUT_CDB ptrScsiCmd;

    haliAssert( PtrCmdData, FAULT_CODE_BUG );
    ptrScsiCmd = (PTR_SCSI_MAINTENANCE_OUT_CDB)PtrCmdData->CDB;

    /* Handle the Service Action */
    switch( ptrScsiCmd->ServiceAction )
    {
        case SA_SET_TIMESTAMP:
        {
            PTR_SCSI_SET_TIMESTAMP_CMD ptrSetTimeStampCmd;
            SCSI_SET_TIMESTAMP_DATA timeStampData;
            U64 systemClock;

            ptrSetTimeStampCmd = (PTR_SCSI_SET_TIMESTAMP_CMD)ptrScsiCmd;
            paramLength = SWAP_BYTES_IN_U32(ptrSetTimeStampCmd->ParamListLength);

            if( paramLength == 0 )
            {
                /* It's not illegal to have paramLength == 0; just do nothing */
                PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_SUCCESS;
            }
            else if( paramLength != sizeof(SCSI_SET_TIMESTAMP_DATA) )
            {
                PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey
                            = SK_ILLEGAL_REQUEST;
                PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq
                            = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
                PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific
                            = 0;
                PtrCmdData->Response.RetTypCmdStatus
                            = SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
            }
            else
            {
                memset(&timeStampData, 0, sizeof(timeStampData));

                /* Read timestamp data from the host. */
                cmdStatus = scsiCmdReadData( (PU8)&timeStampData,
                                              PtrCmdData->SkipCount,
                                              sizeof(timeStampData),
                                              PtrCmdData->PtrTransportData );
                if( SCSI_IS_SUCCESS(cmdStatus) )
                {
                    /* Per SCSI spec, if high order timestamp byte is greater
                     * than 0xF0, then return a check condition.
                     */
                    if( timeStampData.TimeStamp[0] > 0xF0 )
                    {
                        PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey
                            = SK_ILLEGAL_REQUEST;
                        PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq
                            = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_PARAM_LIST);
                        PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific
                            = 0;
                        PtrCmdData->Response.RetTypCmdStatus
                            = SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                    }
                    else
                    {
                        systemClock.Field.High = timeStampData.TimeStamp[0] << 8 |
                                                 timeStampData.TimeStamp[1];

                        systemClock.Field.Low =  timeStampData.TimeStamp[2] << 24 |
                                                 timeStampData.TimeStamp[3] << 16 |
                                                 timeStampData.TimeStamp[4] << 8 |
                                                 timeStampData.TimeStamp[5];

                        scsiSetClockMs(systemClock);
                        ptrCmdHlrGblVars->TimestampOrigin = TS_INITIALIZED_BY_SET_CMD;

                        /* Per SCSI spec, establish unit attention with all initiators
                         * other than the one that issued the SET TIMESTAMP command
                         */
                        scsiSetUnitAttention(PtrCmdData->TargetId,
                                             PtrCmdData->InitiatorId,
                                             SCSI_UA_EXCLUDE_INITIATOR,
                                             SCSI3_ASC_ASCQ_TIMESTAMP_CHANGED);

                        /* Indicate success */
                        PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_SUCCESS;
                    }
                }
                else
                {
                    /* Pass the failure status back up the chain */
                    PtrCmdData->Response.RetTypCmdStatus = cmdStatus;
                }
            }
            break;
        }
        default:
        {
            PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey
                            = SK_ILLEGAL_REQUEST;
            PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq
                            = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
            PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific
                            = 0;
            PtrCmdData->Response.RetTypCmdStatus
                            = SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
        }
    }
    return;
}


/**
 * @Name:   scsiCmdHlrProcessOtherCmds()
 *
 * @Description: Handles SCSI target command. If we can handle this command,
 *               we do, otherwise we call the registered handler to handle it.
 *               We will respond to Inquiry, Test Unit Ready, Sense Request,
 *               Report LUN. We will also make sure we have issued Unit Attention
 *               to all Initiators in our initiator list. If a handler hasn't
 *               been registered and the request is not handled by the HAL, the
 *               HAL will send a check condition response.
 *
 * @param PtrCmdData - Pointer to the Cmd Data containing CDB, Host identifier,
 *                     LUN status, etc. received from Host. The Response field,
 *                     which is used for composing the command's response to
 *                     the host, will be populated with the result.
 *
 * @note PtrCmdData->Response.RetTypCmdStatus contains value of
 *       SCSI_CMD_STATUS
 *
 *****************************************************************************/
static void scsiCmdHlrProcessOtherCmds( PTR_SCSI_CMD_DATA PtrCmdData )
{
    PU8 ptrCDB;
    U32 command;
    PTR_SCSI_GLOBAL_VARS ptrCmdHlrGblVars = scsiGetCmdHlrGlobalVarPtrMacro();

    haliAssert( PtrCmdData, FAULT_CODE_BUG );
    /* Getting pointer to the CDB */
    ptrCDB = PtrCmdData->CDB;

    /* Pick up the SCSI cmd from the CDB command array */
    command = ptrCDB[SCSI_BYTE_0];

    /* Check for Test Unit Ready */
    if ( ptrCmdHlrGblVars->ScsiCmdCntrl.u.Bits.TestUnitReady &&
        (command == CMD_TestUnitReady) )
    {
        /* Generate the response */
        PtrCmdData->Response.StatusCode = SCSI3_STS_GOOD;
        PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_SUCCESS;
    }

    /* We need to handle this command because we are not currently working on
     * anything.
     */
    else
    {
        /* We need to check to see if we have a callback for SES. If not, we need
         * to send a response cmd not supported.
         */
        if ( ptrCmdHlrGblVars->PtrExtndCmdHlrCb != NULL )
        {
            /* Calling registered extended cmd handler callback for SCSI cmd
             * handling
             */
            ptrCmdHlrGblVars->PtrExtndCmdHlrCb(PtrCmdData);
        }
        else
        {
            /* Command handler is not registered, so this command is not
             * supported. Send check condition
             */
            PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey
                        = SK_ILLEGAL_REQUEST;
            PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq
                        = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_COMMAND_OP_CODE);
            PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific
                        = 0;
            PtrCmdData->Response.RetTypCmdStatus
                        = SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
        }
    }

    return;
}


/**
 * @Name:   scsiCmdHlrSendSenseData()
 *
 * @Description: Formats a data to send sense data with
 *             sense condition
 *
 * @param   PtrCmdData       - Pointer to command data structure
 * @param   SenseKey         - Sense key to be sent
 * @param   AscAscq          - Additional Sense code qualifier
 *
 *****************************************************************************/
static void scsiCmdHlrSendSenseData(PTR_SCSI_CMD_DATA PtrCmdData, U8 SenseKey, U16 AscAscq)
{
    U32 sendlen;
    SCSI3_Sense_Data_t senseData;
    U32 allocationLength = PtrCmdData->CDB[SCSI_BYTE_4];

    haliAssert( PtrCmdData, FAULT_CODE_BUG );
    /* Zero sense buffer */
    memset((PU8)&senseData, 0, sizeof(SCSI3_Sense_Data_t));

    /* Current errors */
    senseData.ErrorCode = SCSI3_ERRCODE_CURRENT_ERRORS;

    /* Assign the sense value */
    senseData.SenseKey         = SenseKey;

    senseData.ASC              = SCSI_ASCASCQ_TO_ASC(AscAscq);
    senseData.ASCQ             = SCSI_ASCASCQ_TO_ASCQ(AscAscq);

    /* Assign additional length field */
    SCSI3_ADDITIONAL_LENGTH_SET(&senseData, (SCSI_STD_SENSE_BYTES-1));
    sendlen = MIN(SCSI_STD_SENSE_BYTES, allocationLength);

    /* Send data */
    scsiCmdWriteData( (PU8)&senseData, PtrCmdData->SkipCount, sendlen, PtrCmdData->PtrTransportData );
}


/**
 * @Name:   scsiCmdHlrCheckControl()
 *
 *
 * @Description:  Checks the control byte from the SCSI command received from
 *                the Host/Initiator. The control byte is located in a different
 *                byte of the CDB depending upon the command type. It must be
 *                zero for this implementation.
 *
 * @param PtrCdb - Pointer to the CDB
 *
 * @retval  TRUE - Valid Control field (0)
 * @retval  FALSE - Invalid Control filed (non-zero).
 *
 * @note    The caller must return Check Condition, Illegal Request,
 *          Invalid Field in CDB if this routine returns False.
 *
 *****************************************************************************/
static BOOL scsiCmdHlrCheckControl( PU8 PtrCdb )
{
    BOOL retStatus = FALSE;

    haliAssert( PtrCdb, FAULT_CODE_BUG );
    /* determine CDB type */
    switch( PtrCdb[0] & CDB_GROUP_CODE_MASK )
    {
        case CDB_6BYTE_CMD:
            if( PtrCdb[5] == 0 )    /* control is in the last byte */
            {
                retStatus = TRUE;
            }
            break;

        case CDB_10BYTE_CMD1:
        case CDB_10BYTE_CMD2:
            if( PtrCdb[9] == 0 )    /* control is in the last byte */
            {
                retStatus = TRUE;
            }
            break;

        case CDB_12BYTE_CMD:
            if( PtrCdb[11] == 0 )    /* control is in the last byte */
            {
                retStatus = TRUE;
            }
            break;

        case CDB_16BYTE_CMD:
            if( PtrCdb[15] == 0 )    /* control is in the last byte */
            {
                retStatus = TRUE;
            }
            break;

        case CDB_VAR_CMD:
            if( PtrCdb[1] == 0 )    /* control is in the 2nd byte */
            {
                retStatus = TRUE;
            }
            break;

        default:                    /* Vendor Specific Length & control byte is not defined */
            retStatus = TRUE;
            break;
    }

    return( retStatus );
}

/**
 * @Name:   scsiCmdHlrProcessCmdData()
 *
 * @Description:  Processes SCSI Cmd received from Host/Initiator.
 *                SCSI Read and Write cmd are processed by separate API while
 *                other set of cmd are processed by a separate API. Cmd which
 *                are not handled by SCSI Handler are forwarded to SES layer.
 *                Response after processing cmd are sent based on the result of
 *                processing.
 *
 * @param PtrCmdData - Pointer to the Cmd Data containing CDB, Host identifier
 *                     LUN status, etc. received from Host. CDB will be
 *                     processed and response data will be populated in the
 *                     structure.
 *
 * @return  SCSI_CMD_STATUS
 *
 *****************************************************************************/
static SCSI_CMD_STATUS scsiCmdHlrProcessCmdData(PTR_SCSI_CMD_DATA PtrCmdData)
{
    PU8 ptrCDB;
    U32 allocationLength, command;
    SCSI_CMD_STATUS retStatus;
    BOOL addLogEntry = FALSE;

    haliAssert( PtrCmdData, FAULT_CODE_BUG );
    /* Pick up the SCSI cmd from the CDB command array */
    command = PtrCmdData->CDB[SCSI_BYTE_0];

    /* Setting the default data into the cmd status */
    memset(&PtrCmdData->Response.RspOrSnsData, 0, sizeof(SCSI_RSP_OR_SENSE_DATA_U));
    PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_SUCCESS;

    /* Check for a valid control field in the command */
    if( scsiCmdHlrCheckControl( PtrCmdData->CDB ) == FALSE )
    {
        PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_SCSI_CDB_INVALID;
    }
    /* Start processing the SCSI commands. Inquiry is given priority over other
     * command
     */
    else if( command == CMD_Inquiry )
    {
        /* Process Inquiry command */
        scsiCmdHlrProcessInquiryCmd(PtrCmdData);
    }

    /* Check for an invalid LUN if we're configured to support LUN checking */
    else if( PtrCmdData->InvalidLun == TRUE )
    {
        /* We have processed Inquiry even if LUN is invalid. */
        PtrCmdData->Response.StatusCode = SCSI3_STS_INVALID_LUN;
        PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_LUN_INVALID;
    }

    /* Checkingfor Report Luns. SPC4, If a REPORT LUNS command is received from
     * an I_T nexus with a pending unit attention condition (i.e., before the
     * device server reports CHECK CONDITION status), the device server shall
     * perform the REPORT LUNS command.
     */
    else if ( command == CMD_ReportLuns )
    {
        /* Getting pointer to the CDB to be processed from the Cmd Data */
        ptrCDB = PtrCmdData->CDB;

        allocationLength = ( ptrCDB[SCSI_BYTE_6] << 24 ) |
                           ( ptrCDB[SCSI_BYTE_7] << 16 ) |
                           ( ptrCDB[SCSI_BYTE_8] <<  8 ) |
                             ptrCDB[SCSI_BYTE_9];

        /* SELECT REPORT (CDB byte 2): Types of logical unit that should be
         * Reported. Checking for SELECT REPORT filed for valid values.
         */
        if( ptrCDB[SCSI_BYTE_2] <= 2 &&
            /* The allocationLength should be a minimum of 16 bytes. */
            allocationLength   >= 16 )
        {
            /* Calling function report LUN response handling */
            PtrCmdData->Response.RetTypCmdStatus =
                              scsiCmdHlrSendReportLunsRsp(PtrCmdData,
                                                          allocationLength);
        }
        else
        {
            /* Returning invalid CDB as response */
            PtrCmdData->Response.RetTypCmdStatus =
                              SCSI_STATUS_CMD_SCSI_CDB_INVALID;
        }
    }

    /* Processing all other command for which pending unit attention is checked
     * first. If UA is pending then its response is sent.
     */
    /* Process Request Sense command */
    else if( command == CMD_RequestSense )
    {
        /* 1)Check if descriptor format sense data is expected,
         *   we dont support this format hence return check condition
         * 2)Check outstanding unit attention,
         *   If yes, send data with UA condition
         * 3)Send GOOD response
         */

        /* Check if descriptor format sense data is expected */
        if( PtrCmdData->CDB[SCSI_BYTE_1] & 0x01 )
        {
            /* Returning Invalid CDB as we don't support returning
             * descriptor format sense data
             */
            PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_SCSI_CDB_INVALID;
        }
        else
        {
            SCSI_UA_DATA uAData;

            uAData = scsiCheckUnitAttention( PtrCmdData->TargetId,
                                             PtrCmdData->InitiatorId );

            /* Check outstanding unit attention for this initiator */
            if( uAData.UAValid )
            {
                /* Send data with unit attention */
                scsiCmdHlrSendSenseData(PtrCmdData,
                                        SK_UNIT_ATTENTION,
                                        uAData.AscAscq.Word);
            }
            else
            {
                /* Send data with NO_SENSE */
                scsiCmdHlrSendSenseData(PtrCmdData,
                                        SK_NO_SENSE,
                                        SCSI3_ASCQ_NO_SENSE);
            }
            /* Send GOOD response */
            PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey
                                           = SK_NO_SENSE;
            PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq
                                           = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_NO_SENSE);
            PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific
                                           = 0;

            /* Send GOOD status as there is nothing wrong with the request sense command itself
             * even if we have outstanding unit attention
             */
            PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_SUCCESS;
        }
    }
    /* Check to see if we need to return a unit attention */
    else
    {
        SCSI_UA_DATA uAData;

        uAData = scsiCheckUnitAttention( PtrCmdData->TargetId,
                                         PtrCmdData->InitiatorId );

        if( uAData.UAValid )
        {
            /* Setting unit attention response */
            PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey
                                       = SK_UNIT_ATTENTION;
            PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq
                                       = uAData.AscAscq.Word;
            PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific
                                       = 0;
            PtrCmdData->Response.RetTypCmdStatus
                                       = SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
        }
        else
        {
            switch(command)
            {
                case CMD_WriteBuffer:
                {
                    /* Calling SCSI Write Cmd handler. */
                    scsiCmdHlrProcessWriteCmd( PtrCmdData );

                    if( PtrCmdData->Response.RetTypCmdStatus !=
                        SCSI_STATUS_CMD_SUCCESS )
                    {
                        /* Log in case of flash write failure */
                        addLogEntry = TRUE;
                    }

                    break;
                }

                case CMD_ReadBuffer:
                {
                    /* Calling SCSI Read Cmd handler. */
                    PtrCmdData->Response.RetTypCmdStatus =
                        scsiCmdHlrProcessReadCmd(PtrCmdData);
                    break;
                }

                case CMD_MaintenanceIn:
                {
                    /* Calling SCSI MAINTENANCE IN handler. */
                    scsiCmdHlrProcessMaintenanceIn(PtrCmdData);
                    break;
                }

                case CMD_MaintenanceOut:
                {
                    /* Calling SCSI MAINTENANCE OUT handler. */
                    scsiCmdHlrProcessMaintenanceOut(PtrCmdData);
                    break;
                }

                case CMD_ModeSense6:
                {
                    /* Calling SCSI MODE SENSE (6) handler. */
                    scsiCmdHlrProcessModeSense6(PtrCmdData);
                    break;
                }

                case CMD_ModeSelect6:
                {
                    /* Calling SCSI MODE SELECT (6) handler. */
                    scsiCmdHlrProcessModeSelect6(PtrCmdData);
                    break;
                }

                case CMD_ModeSense10:
                {
                    /* Calling SCSI MODE SENSE (10) handler. */
                    scsiCmdHlrProcessModeSense10(PtrCmdData);
                    break;
                }

                case CMD_ModeSelect10:
                {
                    /* Calling SCSI MODE SELECT (10) handler. */
                    scsiCmdHlrProcessModeSelect10(PtrCmdData);
                    break;
                }

                default:
                {
                    /* For processing others cmds calling Native SCSI Cmd
                     * handler.
                     */
                    scsiCmdHlrProcessOtherCmds(PtrCmdData);
                    break;
                }
            }
        }
    }

    retStatus = scsiSendStatus(PtrCmdData);

    /* Log in case of flash write failure. Logging is done after sending status
     * to avoid delay because of flash write.
     */
    if( addLogEntry )
    {
        scsiAddLogEvent( PtrCmdData );
    }

    /* Do any post processing required by the platform for the request */
    scsiPostCmdProcess(retStatus);

    return retStatus;
}


/**
 * @Name:   scsiCommandHandler()
 *
 * @Description:  The entry function for the SCSI command handler. This should
 *                be called directly from the transport layer.
 *
 * @param PtrCmdData - Pointer to the command data and response. This parameter
 *                     is used as both an input and output.
 *                     The transport layer must populate all members of the
 *                     structure except the Response prior to calling this
 *                     function. The SCSI layer will populate the entire Response
 *                     member of this structure prior to returning.
 *
 *****************************************************************************/
void scsiCommandHandler( PTR_SCSI_CMD_DATA PtrCmdData )
{
    /* Validate the IOControl block and input */
    if( gPtrScsiUa == NULL  ||  PtrCmdData == NULL )
    {
        /* Assert will fault in debug build and add a trace in release build
         * Both of these indicate line number for error */
        haliAssert(0, FAULT_CODE_BUG);
    }
    else
    {
        /* Initialize response data */
        PtrCmdData->Response.StatusCode = SCSI3_STS_GOOD;

        /* Add trace indicating that processing of a particular command
         * has started. This trace and the command processing ended trace
         * would enable correlating firmware trace with a transport trace.
         */
        FW_TRACE1_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                        FW_TRACE_STR_SCSI_SCSI_CMD_STARTED,
                        FW_TRACE_MASK_GENERAL,
                        PtrCmdData->InitiatorId);
        /* Trace the CDB information */
        FW_TRACE4_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                        FW_TRACE_STR_SCSI_CDB,
                        FW_TRACE_MASK_GENERAL,
                        SWAP_BYTES_IN_U32(*(PU32)&PtrCmdData->CDB[0]),
                        SWAP_BYTES_IN_U32(*(PU32)&PtrCmdData->CDB[4]),
                        SWAP_BYTES_IN_U32(*(PU32)&PtrCmdData->CDB[8]),
                        SWAP_BYTES_IN_U32(*(PU32)&PtrCmdData->CDB[12]));

        /* Process the command */
        scsiCmdHlrProcessCmdData(PtrCmdData);
    }

    /* Update timestamp to indicate we had IO with this initiator. This will
     * update timestamp for SCSI commands like INQUIRY for which we do not
     * send a unit attention. But even for these commands we update the
     * timestamp so that these as IO get counted by the LRU algorithm.
     */
    if (PtrCmdData != NULL)
    {
        scsiUpdateInitiatorTimestamp( PtrCmdData->TargetId, PtrCmdData->InitiatorId );
    }
}


/**
 * @Name:   scsiCmdHlrInit()
 *
 * @Description:  This is the first function which should be called to start the
 *                SCSI command functionality. It initializes SCSI command
 *                parameters and registers the extended command handler callback.
 *
 * @param  PtrExtndCmdHlrCb - Ptr to SES Callback function, which will be
 *                            registered with SCSI Cmd Handler block.
 *
 *****************************************************************************/
void scsiCmdHlrInit(PTR_SCSI_EXTND_CMD_HLR_CB PtrExtndCmdHlrCb)
{
    PTR_SCSI_GLOBAL_VARS ptrCmdHlrGblVars = scsiGetCmdHlrGlobalVarPtrMacro();
    int idx;

    /* Enabling processing of following SCSI Cmd's */
    ptrCmdHlrGblVars->ScsiCmdCntrl.u.Bits.TestUnitReady          = TRUE;
    ptrCmdHlrGblVars->ScsiCmdCntrl.u.Bits.Inquiry                = TRUE;
    ptrCmdHlrGblVars->ScsiCmdCntrl.u.Bits.TaskManagement         = TRUE;
    ptrCmdHlrGblVars->ScsiCmdCntrl.u.Bits.InvalidLunChecking     = TRUE;
    ptrCmdHlrGblVars->ScsiCmdCntrl.u.Bits.RequestSense           = TRUE;
    ptrCmdHlrGblVars->ScsiCmdCntrl.u.Bits.ReadBuffer             = TRUE;
    ptrCmdHlrGblVars->ScsiCmdCntrl.u.Bits.WriteBuffer            = TRUE;
    ptrCmdHlrGblVars->ScsiCmdCntrl.u.Bits.ReportLuns             = TRUE;
    ptrCmdHlrGblVars->ScsiCmdCntrl.u.Bits.ModeSense6             = TRUE;
    ptrCmdHlrGblVars->ScsiCmdCntrl.u.Bits.ModeSelect6            = TRUE;
    ptrCmdHlrGblVars->ScsiCmdCntrl.u.Bits.ModeSense10            = TRUE;
    ptrCmdHlrGblVars->ScsiCmdCntrl.u.Bits.ModeSelect10           = TRUE;
    ptrCmdHlrGblVars->ScsiCmdCntrl.u.Bits.Reserved               = FALSE;

    /* Default configuring for debug state */
    ptrCmdHlrGblVars->Flags.WriteBufModeERcvd    = 0;

    /* Resetting F/W download related variable to zero */
    ptrCmdHlrGblVars->SzOfFwDownloaded = 0;

    /* Registering the SCSI Extended Cmd (SES) handler function */
    ptrCmdHlrGblVars->PtrExtndCmdHlrCb = PtrExtndCmdHlrCb;

    /* initialize the system clock's origin */
    ptrCmdHlrGblVars->TimestampOrigin = TS_INITIALIZED_AT_BOOT;

    /* Initializing unit attention */
    scsiUaInit();

    /* Resetting the initiator lists.  This relies on unit attention
     * being initialized so it should be done after scsiUaInit()
     */
    for (idx=0; idx<SCSI_MAX_TARGET_ID; idx++)
    {
        scsiResetInitiatorList( idx );
    }

    /* Intializing platform data from Config Pages */
    scsiCmdCfgPagesInit(ptrCmdHlrGblVars);
}


/**
 * @Name:   scsiCmdHlrProcessModeSense6()
 *
 * @Description:  This function processes MODE SENSE(6) CDB format
 *                commmands from host.
 *
 * @param   PtrCmdData - Pointer to SCSI command data structure
 *
 *****************************************************************************/
static void scsiCmdHlrProcessModeSense6( PTR_SCSI_CMD_DATA PtrCmdData )
{
    PTR_SCSI_MODE_SENSE_6_CDB ptrModeSenseCdb;

    /* saves allocated buffer length specifed in command CDB */
    U16 allocationLength;

    /* the size of the response */
    U16 size = 0;

    /* These pointers keep track of the head (first byte)
     * and tail (first byte past the end) of the Mode Parameter list data
     */
    PU8 ptrModeParamListHead = NULL;
    PU8 ptrModeParamListTail = NULL;

    /* We will need a pointer to the mode parameter in order
     * to update the Mode Data Length field
     */
    PTR_SCSI3_MODE_PARAMETER_HEADER_6 ptrModeParameterHeader;

    /* If there is a problem with the Mode Sense CDB, flagReturnCheckCondition
     * will be set to TRUE and ascAscq will be updated with the appropriate
     * additional sense code
     */
    BOOL flagReturnCheckCondition = FALSE;
    U8  senseKey = SK_NO_SENSE;
    U16 ascAscq = SCSI3_ASC_ASCQ_NO_SENSE;

    haliAssert( PtrCmdData, FAULT_CODE_BUG );

    /* Set pointer to CDB */
    ptrModeSenseCdb = (PTR_SCSI_MODE_SENSE_6_CDB)PtrCmdData->CDB;

    /* Check CDB for validity */
    if( ptrModeSenseCdb->PageControl == SCSI_MODESENSE_CDB_PAGE_CONTROL_CHANGEABLE )
    {
        flagReturnCheckCondition = TRUE;
        senseKey = SK_ILLEGAL_REQUEST;
        ascAscq = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
    }
    else if(ptrModeSenseCdb->PageControl == SCSI_MODESENSE_CDB_PAGE_CONTROL_SAVED )
    {
        flagReturnCheckCondition = TRUE;
        senseKey = SK_ILLEGAL_REQUEST;
        ascAscq = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_SAVING_PARAMS_NOT_SUPPORTED);
    }
    /* The CDB passes various validity tests above, so build mode parameter
     * data according to the Page Code and Subpage Code.  Current and Default
     * values are identical, so there is no need to differentiate in the response
     */
    /* Validity checking of the Page Code and Subpage Code is performed by the
     * mode parameter building function */
    else
    {
        U8 pageCode = ptrModeSenseCdb->PageCode;
        U8 subpageCode = ptrModeSenseCdb->SubpageCode;

        allocationLength = ptrModeSenseCdb->AllocationLength;

        /* Allocate the maximum response data size and init memory */
        size = MAX_MODE_PARAMETER_LIST_SIZE;
        ptrModeParamListHead = calloc(1, size);

        /* Only perform these steps if we were able to allocate memory */
        if ( ptrModeParamListHead )
        {
            /* The parameter list is currently empty, so
             * tail and head point to the same location
             */
            ptrModeParamListTail = ptrModeParamListHead;

            /* Configure our header pointer */
            ptrModeParameterHeader = (PTR_SCSI3_MODE_PARAMETER_HEADER_6)ptrModeParamListHead;

            /* Insert the mode parameter header */
            ptrModeParamListTail = scsiAppendModeParameter6Header( ptrModeParamListTail );

            /* Our implementation does not support block descriptors, but if
             * they were included, we would add them here. */
            /* Insert mode block descriptors */
            /* update block descriptor length */

            /* Insert mode pages */
            ptrModeParamListTail = scsiAppendModeParameterList( ptrModeParamListTail, pageCode,
                                                                subpageCode, &ascAscq );

            /* Check to make sure the returning function didn't set an ascAscq */
            if ( ascAscq != SCSI3_ASC_ASCQ_NO_SENSE )
            {
                senseKey = SK_ILLEGAL_REQUEST;
                flagReturnCheckCondition = TRUE;
            }
            else
            {
                /* The final data size is the difference between the head and tail
                 * pointers, but we also need to truncate to allocation length if necessary
                 */
                size = MIN( ( ptrModeParamListTail - ptrModeParamListHead ) , allocationLength );

                /* Update the Mode Data Length to be the entire data size
                 * less the mode data length field.
                 */
                if( size > sizeof(ptrModeParameterHeader->ModeDataLength) )
                {
                    ptrModeParameterHeader->ModeDataLength =
                        ( size - sizeof(ptrModeParameterHeader->ModeDataLength) );
                }
            }
        }
        /* If we were unable to alloc memory */
        else
        {
            flagReturnCheckCondition = TRUE;
            senseKey = SK_HARDWARE_ERROR;
            ascAscq = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INTERNAL_TARGET_FAILURE);

            FW_TRACE0_MACRO( HALI_TRACE_SEVERITY_ERROR,
                             FW_TRACE_STR_SCSI_MODESENSE_ALLOC_FAILURE,
                             FW_TRACE_MASK_GENERAL );

        }
    }

    /* At this point, the response data is fully formed */
    if ( flagReturnCheckCondition )
    {
        PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey = senseKey;
        PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq = ascAscq;
        PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific = 0;
        PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
    }
    else
    {
        /* Send the response */
        PtrCmdData->Response.RetTypCmdStatus =
            scsiCmdWriteData( ptrModeParamListHead,
                              PtrCmdData->SkipCount,
                              size,
                              PtrCmdData->PtrTransportData );
    }

    /* If we allocated memory, free it now */
    if( ptrModeParamListHead != NULL )
    {
        free( ptrModeParamListHead );
    }

    return;
}

/**
 * @Name:   scsiCmdHlrProcessModeSelect6()
 *
 * @Description:  This function processes MODE SELECT(6) CDB format
 *                commmands from host.
 *
 * @param   PtrCmdData - Pointer to SCSI command data structure
 *
 *****************************************************************************/
static void scsiCmdHlrProcessModeSelect6( PTR_SCSI_CMD_DATA PtrCmdData )
{
    U8 paramListLength;
    SCSI_MODE_SELECT_6_CDB *ptrModeSelectCdb;

    haliAssert( PtrCmdData, FAULT_CODE_BUG );
    ptrModeSelectCdb = (PTR_SCSI_MODE_SELECT_6_CDB)PtrCmdData;

    /* Mode select 6 has only 1-byte parameter list length,
     * so we don't need to worry about endian-ness */
    paramListLength = ptrModeSelectCdb->ParameterListLength;

    /* Begin CDB Checking */
    /* If "Save Pages" or "Parameter List Length" is non-zero, return an error */
    if( ptrModeSelectCdb->SavePages || paramListLength )
    {
        /* Return Invalid Field in CDB */
        PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey
                                   = SK_ILLEGAL_REQUEST;
        PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq
                                   = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
        PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific
                                   = 0;
        PtrCmdData->Response.RetTypCmdStatus
                                   = SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
    }
    else
    {
        /* The CDB has Parameter List length = 0, which is not an error. */
        PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_SUCCESS;
    }
    return;
}

/**
 * @Name:   scsiCmdHlrProcessModeSense10()
 *
 * @Description:  This function processes MODE SENSE(10) CDB format
 *                commmands from host.
 *
 * @param   PtrCmdData - Pointer to SCSI command data structure
 *
 *****************************************************************************/
static void scsiCmdHlrProcessModeSense10( PTR_SCSI_CMD_DATA PtrCmdData )
{
    PTR_SCSI_MODE_SENSE_10_CDB ptrModeSenseCdb;

    /* saves allocated buffer length specifed in command CDB */
    U16 allocationLength;

    /* the size of the response */
    U16 size = 0;

    /* These pointers keep track of the head (first byte)
     * and tail (first byte past the end) of the Mode Parameter list data
     */
    PU8 ptrModeParamListHead = NULL;
    PU8 ptrModeParamListTail = NULL;

    /* We will need a pointer to the mode parameter in order
     * to update the Mode Data Length field
     */
    PTR_SCSI3_MODE_PARAMETER_HEADER_10 ptrModeParameterHeader;

    /* If there is a problem with the Mode Sense CDB, flagReturnCheckCondition
     * will be set to TRUE and ascAscq will be updated with the appropriate
     * additional sense code
     */
    BOOL flagReturnCheckCondition = FALSE;
    U8  senseKey = SK_NO_SENSE;
    U16 ascAscq = SCSI3_ASC_ASCQ_NO_SENSE;

    haliAssert( PtrCmdData, FAULT_CODE_BUG );

    /* Set pointer to CDB */
    ptrModeSenseCdb = (PTR_SCSI_MODE_SENSE_10_CDB)PtrCmdData->CDB;

    /* Check CDB for validity */
    if( ptrModeSenseCdb->PageControl == SCSI_MODESENSE_CDB_PAGE_CONTROL_CHANGEABLE )
    {
        flagReturnCheckCondition = TRUE;
        senseKey = SK_ILLEGAL_REQUEST;
        ascAscq = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
    }
    else if(ptrModeSenseCdb->PageControl == SCSI_MODESENSE_CDB_PAGE_CONTROL_SAVED )
    {
        flagReturnCheckCondition = TRUE;
        senseKey = SK_ILLEGAL_REQUEST;
        ascAscq = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_SAVING_PARAMS_NOT_SUPPORTED);
    }
    /* The CDB passes various validity tests above, so build mode parameter
     * data according to the Page Code and Subpage Code.  Current and Default
     * values are identical, so there is no need to differentiate in the response
     */
    /* Validity checking of the Page Code and Subpage Code is performed by the
     * mode parameter building function */
    else
    {
        U8 pageCode = ptrModeSenseCdb->PageCode;
        U8 subpageCode = ptrModeSenseCdb->SubpageCode;

        allocationLength = (U16)( ptrModeSenseCdb->AllocationLength[0]<<8 );
        allocationLength += (U16)( ptrModeSenseCdb->AllocationLength[1] );

        /* Allocate the maximum response data size and init memory */
        size = MAX_MODE_PARAMETER_LIST_SIZE;
        ptrModeParamListHead = malloc(size);
        if ( ptrModeParamListHead )
        {
            memset(ptrModeParamListHead, 0, size);


            /* The parameter list is currently empty, so
             * tail and head point to the same location
             */
            ptrModeParamListTail = ptrModeParamListHead;

            /* Configure our header pointer */
            ptrModeParameterHeader = (PTR_SCSI3_MODE_PARAMETER_HEADER_10)ptrModeParamListHead;

            /* Insert the mode parameter header */
            ptrModeParamListTail = scsiAppendModeParameter10Header( ptrModeParamListTail );

            /* Our implementation does not support block descriptors, but if
             * they were included, we would add them here. */
            /* Insert mode block descriptors */
            /* update block descriptor length */

            /* Insert mode pages */
            ptrModeParamListTail = scsiAppendModeParameterList( ptrModeParamListTail, pageCode,
                                                                subpageCode, &ascAscq );

            /* Check to make sure the returning function didn't set an ascAscq */
            if ( ascAscq )
            {
                senseKey = SK_ILLEGAL_REQUEST;
                flagReturnCheckCondition = TRUE;
            }
            else
            {
                /* The final data size is the difference between the head and tail
                 * pointers, but we also need to truncate to allocation length if necessary
                 */
                size = MIN( ( ptrModeParamListTail - ptrModeParamListHead ) , allocationLength );

                /* Update the Mode Data Length to be the number of bytes
                 * following the mode data length field.
                 */
                if( size > sizeof(ptrModeParameterHeader->ModeDataLength) )
                {
                    U16 temp = ( size - sizeof(ptrModeParameterHeader->ModeDataLength) );
                    ptrModeParameterHeader->ModeDataLength = SWAP_BYTES_IN_U16(temp);
                }
            }
        }
        /* If we are unable to alloc memory */
        else
        {
            flagReturnCheckCondition = TRUE;
            senseKey = SK_HARDWARE_ERROR;
            ascAscq = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INTERNAL_TARGET_FAILURE);

            FW_TRACE0_MACRO( HALI_TRACE_SEVERITY_ERROR,
                             FW_TRACE_STR_SCSI_MODESENSE_ALLOC_FAILURE,
                             FW_TRACE_MASK_GENERAL );
        }
    }

    /* At this point, the response data is fully formed */
    if ( flagReturnCheckCondition )
    {
        PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey = senseKey;
        PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq = ascAscq;
        PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific = 0;
        PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
    }
    else
    {
        /* Send the response */
        PtrCmdData->Response.RetTypCmdStatus =
            scsiCmdWriteData( ptrModeParamListHead,
                              PtrCmdData->SkipCount,
                              size,
                              PtrCmdData->PtrTransportData );
    }

    /* If we allocated memory, free it now */
    if( ptrModeParamListHead != NULL )
    {
        free( ptrModeParamListHead );
    }

    return;
}

/**
 * @Name:   scsiCmdHlrProcessModeSelect10()
 *
 * @Description:  This function processes MODE SELECT(10) CDB format
 *                commmands from host.
 *
 * @param   PtrCmdData - Pointer to SCSI command data structure
 *
 *****************************************************************************/
static void scsiCmdHlrProcessModeSelect10( PTR_SCSI_CMD_DATA PtrCmdData )
{
    U16 paramListLength;
    SCSI_MODE_SELECT_10_CDB *ptrModeSelectCdb;

    haliAssert( PtrCmdData, FAULT_CODE_BUG );
    ptrModeSelectCdb = (PTR_SCSI_MODE_SELECT_10_CDB)PtrCmdData;

    /* Mode select 10 has 2-byte parameter list length */
    paramListLength = ptrModeSelectCdb->ParameterListLength[0]<<8;
    paramListLength += ptrModeSelectCdb->ParameterListLength[1];

    /* Begin CDB Checking */
    /* If "Save Pages" or "Parameter List Length" is non-zero, return an error */
    if( ptrModeSelectCdb->SavePages || paramListLength )
    {
        /* Return Invalid Field in CDB */
        PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey
                                   = SK_ILLEGAL_REQUEST;
        PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq
                                   = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
        PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific
                                   = 0;
        PtrCmdData->Response.RetTypCmdStatus
                                   = SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
    }
    else
    {
        /* The CDB has Parameter List length = 0, which is not an error. */
        PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_SUCCESS;
    }
    return;
}

/**
 * @Name:   scsiAppendModeParameter6Header()
 *
 * @Description:  Inserts a mode parameter data header into the location
 *             PtrBytePosition.
 *
 * @param    PtrBytePosition    Pointer to memory where page should be
 *                              inserted.
 *
 * @return  PU8  Returns a new pointer to the first byte past the inserted
 *              page.
 *
 *****************************************************************************/
static PU8 scsiAppendModeParameter6Header( PU8 PtrBytePosition )
{
    PU8 ptrTail = PtrBytePosition;
    PTR_SCSI3_MODE_PARAMETER_HEADER_6 ptrModeParameterHeader;

    haliAssert( PtrBytePosition, FAULT_CODE_BUG );
    ptrModeParameterHeader = (PTR_SCSI3_MODE_PARAMETER_HEADER_6)PtrBytePosition;

    /* The mode data length will have to be updated by the caller
     * because we do not have knowledge of the mode data length
     * until the page is fully formed */

    ptrModeParameterHeader->MediumType = SCSI3_MODESENSE_MEDIUM_TYPE_DEFAULT;
    ptrModeParameterHeader->DeviceSpecificParam = SCSI3_MODESENSE_DEFAULT_DEV_SPECIFIC_PARAM;
    ptrModeParameterHeader->BlockDescriptorLength = SCSI3_MODESENSE_DEFAULT_BLOCK_DESC_LENGTH;

    ptrTail += sizeof(SCSI3_MODE_PARAMETER_HEADER_6);

    return ptrTail;
}

/**
 * @Name:   scsiAppendModeParameter10Header()
 *
 * @Description:  Inserts a mode parameter data header into the location
 *             PtrBytePosition.
 *
 * @param    PtrBytePosition    Pointer to memory where page should be
 *                              inserted.
 *
 * @return  PU8  Returns a new pointer to the first byte past the inserted
 *              page.
 *
 *****************************************************************************/
static PU8 scsiAppendModeParameter10Header( PU8 PtrBytePosition )
{
    PU8 ptrTail = PtrBytePosition;
    PTR_SCSI3_MODE_PARAMETER_HEADER_10 ptrModeParameterHeader;

    haliAssert( PtrBytePosition, FAULT_CODE_BUG );
    ptrModeParameterHeader = (PTR_SCSI3_MODE_PARAMETER_HEADER_10)PtrBytePosition;

    /* The mode data length will have to be updated by the caller
     * because we do not have knowledge of the mode data length
     * until the page is fully formed */

    ptrModeParameterHeader->MediumType = SCSI3_MODESENSE_MEDIUM_TYPE_DEFAULT;
    ptrModeParameterHeader->DeviceSpecificParam = SCSI3_MODESENSE_DEFAULT_DEV_SPECIFIC_PARAM;
    ptrModeParameterHeader->BlockDescriptorLength = SCSI3_MODESENSE_DEFAULT_BLOCK_DESC_LENGTH;

    ptrTail += sizeof(SCSI3_MODE_PARAMETER_HEADER_10);

    return ptrTail;
}


/**
 * @Name:   scsiAppendModeParameterList()
 *
 * @Description:  Inserts a mode parameter list into the location pointed to
 *             by PtrModeParamListHead.  This could be a single mode
 *             page/subpage, or it could be a series of subpages depending on
 *             the passed page code and subpage code.  If a passed mode page/
 *             subpage combination are not supported, AscAscq will be updated
 *             with a non-zero value, and no pages will be appended.
 *
 * @param    PtrModeParamListHead    Pointer to memory where mode page should
 *                                  be inserted.
 *
 * @param    PageCode   The page code from the Mode Sense command CDB, or the
 *                      mode page code of the mode page you would like to
 *                      write to memory at the designated pointer.
 *
 * @param    SubpageCode   The subpage code from the Mode Sense command CDB
 *
 * @param    PtrAscAscq    Pointer to a U16.  The value at that address will
 *                         be updated with an appropriate AscAscq if an
 *                         invalid page code or subpage code is provided.
 *                         Otherwise, the value will not be updated.
 *
 * @return  PU8  Returns a new pointer to the first byte past the end all
 *              appended data
 *
 *****************************************************************************/
static PU8 scsiAppendModeParameterList( PU8 PtrModeParamListHead, U8 PageCode,
                                        U8 SubpageCode, PU16 PtrAscAscq )
{
    PU8 ptrModePageListTail = PtrModeParamListHead;

    haliAssert( PtrAscAscq, FAULT_CODE_BUG );
    /* Append mode pages until the response data */
    /* The following nested switch:case statement first
     * tests the Page Code and then the Subpage Code
     */
    switch( PageCode )
    {
        /* These pages are handled together right now, so the case
         * statements all fall through to the same block
         */
        case SCSI3_MODESENSE6CDB_PAGE_CODE_PS_LOGICAL_UNIT:
        case SCSI3_MODESENSE6CDB_PAGE_CODE_PS_PORT:
        case SCSI3_MODESENSE6CDB_PAGE_CODE_ALL_PAGES:

            /* Supported subpage codes can be added here. */

            /* An unsupported subpage was requested */
            *PtrAscAscq = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
            break;

        default:
            /* An unsupported Page Code was requested */
            *PtrAscAscq = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
            break;
    }/* End Switch case pageCode */
    return ptrModePageListTail;
}

/** @} */
