/***************************************************************************
 *                                                                         *
 *  (c) 2008-2021 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesGeneric.c
 *          Title:  SES generic implementation.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 11, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/17/21  ASV   DCSG00954233: CSET of DCSG00245649: Trace Buffer Module
 *                  Integration (MPT/ SES GENERIC).
 *  06/23/20  JA    DCSG00227701: Added sesCountElementObjects.
 *  03/05/19  HS    PEXSW-954: Modified the MPI SCSI IO Request to honor
 *                  the Skip Count field.
 *  02/06/18  BP    SCGCQ00997156: Removed test diagnostic page.
 *  05/22/17  BP    SCGCQ01350542: Added LastSendDiagPageCode for PCV=0 cases.
 *  03/16/17  BP    SCGCQ01301444: Removed sesGenericCopyStatusUpdate().
 *  06/09/16  VIM   SCGCQ01109101: Send diagnostic command with PF set to 1;
 *                  self-test code, self test, and parameter list length set
 *                  to 0 gets abort task.
 *                  PF bit set to 1 validation check is added per spc4r37 spec.
 *  06/06/16  AM    SCGCQ01107611: On receiving RECEIVE DIAGNOSTIC RESULTS
 *                  command with SES PAGE CODE field 3Fh, respond with ASC/ASCQ
 *                  as "Invalid field in CDB" and Sense Key as "Illegal Request".
 *  06/02/16  BP    SCGCQ01086573: Added macros for SCSI sense data fields.
 *  05/23/16  BP    SCGCQ01079106: Renamed callback function types.
 *  05/04/16  BP    SCGCQ01074057: SCSI_STATUS_CMD_FAILURE_WITH_SENSE added.
 *  04/26/16  BP    SCGCQ01049484: Removed SES_ACCESS_CONTROL. Added
 *                  sesCountMaskedElemObjs().
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT elements to SCSI.
 *  03/28/16  BP    SCGCQ01046330: Removed deprecated HALI_SSPT_CMD_STATUS_DATA.
 *  12/17/15  BP    SCGCQ00995324: Eliminated SES_xxx_DIAG_PG #ifdefs.
 *                  Consolidated SES mutexes into a single mutex. Applied mutex
 *                  to necessary function calls.
 *  12/09/15  BP    SCGCQ00983750: Added support for SES_ELEMENT_TYPE_LIST
 *                  and updated PtrCmdData param of SES callback function.
 *  11/20/15  BP    SCGCQ00954322: Eliminated SES_ELEMENTS_MANUFACTURING_PAGE_ID.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the functions to interface with the SSP Target and
 *  route the incoming commands to the various handlers. Also the
 *  initialization function is implemented in this file.
 *-------------------------------------------------------------------------
 */
#include "sesGeneric.h"
#include "sesTraceDebug.h"
#include "sesVersion.h"
#include "scsiTransport.h"


/* Extern declaration for the primary encloure status updation
 * thread.
 */
extern void sesGenericStatUpdateThreadEntry(U32 Param);

/*
 * Global handle for SES Process descriptor
 */
PTR_SES_PROCESS_DESC gPtrSESProcess;

/*
 * Enumeration for debug prints to identify the position.
 */

typedef enum _SES_TRACE_PRINT_POS
{
    SES_GENERIC_RETURN_POS_1 = 1,
    SES_GENERIC_RETURN_POS_2 = 2,
    SES_GENERIC_RETURN_POS_3 = 3,
    SES_GENERIC_RETURN_POS_4 = 4,
    SES_GENERIC_RETURN_POS_5 = 5,
    SES_GENERIC_RETURN_POS_6 = 6,
    SES_GENERIC_RETURN_POS_7 = 7,
    SES_GENERIC_RETURN_POS_8 = 8,
    SES_GENERIC_RETURN_POS_9 = 9,
    SES_GENERIC_RETURN_POS_10 = 10,
    SES_GENERIC_RETURN_POS_11 = 11,
    SES_GENERIC_RETURN_POS_12 = 12,
    SES_GENERIC_RETURN_POS_13 = 13,
    SES_GENERIC_RETURN_POS_14 = 14,
    SES_GENERIC_RETURN_POS_15 = 15,
    SES_GENERIC_RETURN_POS_16 = 16,
    SES_GENERIC_RETURN_POS_17 = 17,
    SES_GENERIC_RETURN_POS_18 = 18,
    SES_GENERIC_RETURN_POS_19 = 19,
    SES_GENERIC_RETURN_POS_20 = 20,
    SES_GENERIC_RETURN_POS_21 = 21,
    SES_GENERIC_RETURN_POS_22 = 22,
}SES_TRACE_PRINT_POS;

/**
 * @Name:   BYTE_SWAP()
 *
 * @Description: The function swaps 32 bit data.
 *
 * @param Data - The data to be swapped.
 *
 * @return U32 swapped data.
 *****************************************************************************/
U32 BYTE_SWAP(U32 Data)
{
    U8 temp;
    PU8 ptrTemp = (PU8)&Data;

    temp = ptrTemp[3];
    ptrTemp[3] = ptrTemp[0];
    ptrTemp[0] = temp;

    temp = ptrTemp[2];
    ptrTemp[2] = ptrTemp[1];
    ptrTemp[1] = temp;

    return Data;
}

/**
 * @Name:   BYTE_SWAP_SHORT()
 *
 * @Description: The function swaps 16 bit data.
 *
 * @param Data - The data to be swapped.
 *
 * @return U16 swapped data.
 *****************************************************************************/
U16 BYTE_SWAP_SHORT(U16 Data)
{
    U8 temp;
    PU8 ptrTemp = (PU8)&Data;

    temp = ptrTemp[1];
    ptrTemp[1] = ptrTemp[0];
    ptrTemp[0] = temp;

    return Data;
}


/**
 * @Name:   sesGenericProcessSendDiagnosticCommand()
 *
 * @Description: The function processes Send diagnostic SCSI
 *             command.
 *
 * @param PtrCmdData - The CDB and other data for the command and response.
 * @param PtrSESProcess - The SES process to which the command
 *                      is targeted.
 *
 * @note This function has multiple returns.
 *****************************************************************************/
static void sesGenericProcessSendDiagnosticCommand( PTR_SCSI_CMD_DATA PtrCmdData,
                                                    PTR_SES_PROCESS_DESC PtrSESProcess )
{
    PTR_SEND_DIAG_COMMAND ptrSndDgCmd =
        (PTR_SEND_DIAG_COMMAND)( PtrCmdData->CDB );

    /* Invalidate the previous send diagnostic page code */
    gPtrSESProcess->LastSendDiagPageCode = SES_INVALID_PG;

    if( ( 1 == ptrSndDgCmd->SelfTest ) && ( ptrSndDgCmd->SelfTestCode != 0 ) )
    {
        PtrCmdData->Response.RetTypCmdStatus =
            SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
        PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey =
            SK_ILLEGAL_REQUEST;
        PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq =
            SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);

        SES_TRACE2_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                          SES_TRACE_STR_SES_SCSI_RETURN_POS, SES_TRACE_MASK_GENERAL,
                          SES_GENERIC_RETURN_POS_1, PtrCmdData->TargetId );
        return;
    }
    else if( ( 1 == ptrSndDgCmd->SelfTest ) && ( 0 == ptrSndDgCmd->SelfTestCode ) )
    {
        /*  ptrSndDgCmd->ParamListLen needs to be byte-swapped for proper
         *  interpretation. However, here as we just need to do a zero test
         *  byte-swap won't matter.
         */
        if( 0 == ptrSndDgCmd->ParamListLen )
        {
            /* SELF-TEST request, simply return SUCCESS */
        }
        else
        {
            PtrCmdData->Response.RetTypCmdStatus =
                SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
            PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey =
                SK_ILLEGAL_REQUEST;
            PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq =
                SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
        }
        SES_TRACE2_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                          SES_TRACE_STR_SES_SCSI_RETURN_POS, SES_TRACE_MASK_GENERAL,
                          SES_GENERIC_RETURN_POS_2, PtrCmdData->TargetId );
        return;
    }
    else if( ( 0 == ptrSndDgCmd->SelfTest ) && ( ptrSndDgCmd->SelfTestCode != 0 ) )
    {
        /* We do not support the various self-tests yet */

        PtrCmdData->Response.RetTypCmdStatus =
            SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
        PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey =
            SK_ILLEGAL_REQUEST;
        PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq =
            SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);

        SES_TRACE2_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                          SES_TRACE_STR_SES_SCSI_RETURN_POS, SES_TRACE_MASK_GENERAL,
                          SES_GENERIC_RETURN_POS_3, PtrCmdData->TargetId );
        return;
    }
    else if( ( 0 == ptrSndDgCmd->SelfTest ) && ( 0 == ptrSndDgCmd->SelfTestCode ) )
    {
        if( ptrSndDgCmd->ParamListLen == 0 )
        {
            /* Send good response. This is required by the spec SPC-5 table
             * entitled, "The meanings of the SELF-TEST CODE field, the PF bit,
             * the SelfTest bit, and the PARAMETER LIST LENGTH field" */
            PtrCmdData->Response.StatusCode = SCSI3_STS_GOOD;
            PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_SUCCESS;
            SES_TRACE2_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                              SES_TRACE_STR_SES_SCSI_RETURN_POS, SES_TRACE_MASK_GENERAL,
                              SES_GENERIC_RETURN_POS_4, PtrCmdData->TargetId );
            return;
        }

        /*
         * Check if we support only short enclosure status page
         */
        if(PtrSESProcess->ShortEnclosurePageSupported == TRUE)
        {
            PtrCmdData->Response.RetTypCmdStatus =
                                SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
            PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey =
                                SK_ILLEGAL_REQUEST;
            PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq =
                               (SCSI3_ASC_ASCQ_UNSUPPORTED_ENCLSR_FUNCTION);
            PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific = 0;
            SES_TRACE2_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                              SES_TRACE_STR_SES_SCSI_RETURN_POS, SES_TRACE_MASK_GENERAL,
                              SES_GENERIC_RETURN_POS_5, PtrCmdData->TargetId );
            return;
        }

        if( ptrSndDgCmd->PF == 1 )
        {
            U32     parmListLen;
            U32     sesPageLen;
            PU8     ptrBuf = NULL;
            U8      pageCodeAnd3Bytes[4];
            U32     downLoadMicroCodeDataLen = 0;
            SCSI_CMD_STATUS retStatus;

            /*
             * The ParameterListLength is a 16 bit value in big
             * endian format.
             */
            parmListLen = BYTE_SWAP_SHORT(ptrSndDgCmd->ParamListLen);

            /*
             * Read the first 4 bytes of param data.
             * Though we just need the page code we must read 4 bytes
             * as the underlying XFER_READY must specify 4 bytes of data
             * to be read.
             */

            /* Defect fix SCGCQ00081326.
             * Check return value of scsiCmdReadData() */
            retStatus = scsiCmdReadData( pageCodeAnd3Bytes,
                                         PtrCmdData->SkipCount,
                                         sizeof( pageCodeAnd3Bytes ),
                                         PtrCmdData->PtrTransportData );
            if ( retStatus != SCSI_STATUS_CMD_SUCCESS )
            {
                /* Return with submitting only the failed status;
                 * sense data response will be prepared and sent by HAL.
                 */
                PtrCmdData->Response.RetTypCmdStatus = retStatus;
                SES_TRACE3_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                  SES_TRACE_STR_SCSI_SES_STATUS_POS, SES_TRACE_MASK_GENERAL,
                                  retStatus,  SES_GENERIC_RETURN_POS_6, PtrCmdData->TargetId );
                return;
            }

            /* Remember the value of the retrieved page code */
            gPtrSESProcess->LastSendDiagPageCode = pageCodeAnd3Bytes[0];

            /* Check if given Page Code is implemented and enabled */
            if( !sesIsSupportedDiagPage( pageCodeAnd3Bytes[ 0 ] ) )
            {
                PtrCmdData->Response.RetTypCmdStatus =
                    SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey =
                    SK_ILLEGAL_REQUEST;
                PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq =
                    SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_PARAM_LIST);
                PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific =
                    SES_SENSE_KEY_SPECIFIC_PARAM_LIST_BYTE0;
                SES_TRACE2_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                  SES_TRACE_STR_SES_SCSI_RETURN_POS, SES_TRACE_MASK_GENERAL,
                                  SES_GENERIC_RETURN_POS_7, PtrCmdData->TargetId );
                return;
            }

            /* Defect fix SCGCQ00081326. Validate page length. */
            sesPageLen = ( (U32)pageCodeAnd3Bytes[ 2 ] << 8 ) |
                         ( (U32)pageCodeAnd3Bytes[ 3 ] );
            if( parmListLen != ( sesPageLen + sizeof( pageCodeAnd3Bytes ) ) )
            {
                PtrCmdData->Response.RetTypCmdStatus =
                    SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey =
                    SK_ILLEGAL_REQUEST;
                PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq =
                    SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
                PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific =
                    SCSI3_ASCQ_NO_SENSE;
                SES_TRACE2_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                  SES_TRACE_STR_SES_SCSI_RETURN_POS, SES_TRACE_MASK_GENERAL,
                                  SES_GENERIC_RETURN_POS_8, PtrCmdData->TargetId );
                return;
            }

            /* Fix for defect SCGCQ00086186 */
            if( pageCodeAnd3Bytes[ 0 ] == SES_SUPPORTED_PAGES_PG )
            {
                /*  This  is  an  indication to prepare the list of supported
                 *  diag  pages. As we always have the list ready at startup,
                 *  we just return success in response from here. Page Length
                 *  must be zero, else we terminate with an error.  */
                if( sesPageLen != 0 )
                {
                    PtrCmdData->Response.RetTypCmdStatus =
                        SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                    PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey =
                        SK_ILLEGAL_REQUEST;
                    PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq =
                        SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_PARAM_LIST);

                }

                SES_TRACE2_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                  SES_TRACE_STR_SES_SCSI_RETURN_POS, SES_TRACE_MASK_GENERAL,
                                  SES_GENERIC_RETURN_POS_9, PtrCmdData->TargetId );

                return;
            }

            if(pageCodeAnd3Bytes[0] == SES_DOWNLOAD_MICROCODE_DIAG_PG)
            {
                downLoadMicroCodeDataLen = parmListLen;
                /* Read only the fixed header of download microcode page.
                 * The actual microcode data is read by the platform
                 * dependent part of code. This approach has been taken after
                 * taking into account the download microcode mode similarity
                 * of the SCSI write buffer command. The same infrastructure
                 * can be used by the SES download microcode command.
                 */
                parmListLen = sizeof(SES_DOWNLOAD_MICROCODE_CONTROL_DIAG_PAGE_HDR);
            }

            /* Allocate buffer for the data to receive */
            ptrBuf = calloc(parmListLen, 1);
            if( ptrBuf != NULL )
            {
                HALI_OS_STATUS mutexResult;

                /* Copy 4 bytes already read into buffer */
                memcpy(ptrBuf,pageCodeAnd3Bytes,sizeof(pageCodeAnd3Bytes));
                /* Get data from the host, following the page code */
                retStatus = scsiCmdReadData( ptrBuf + sizeof(pageCodeAnd3Bytes),
                                             sizeof(pageCodeAnd3Bytes),
                                             parmListLen - sizeof(pageCodeAnd3Bytes),
                                             PtrCmdData->PtrTransportData );
                if( retStatus != SCSI_STATUS_CMD_SUCCESS )
                {
                    SES_TRACE3_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                      SES_TRACE_STR_SCSI_SES_STATUS_POS, SES_TRACE_MASK_GENERAL, retStatus,
                                      SES_GENERIC_RETURN_POS_10, PtrCmdData->TargetId );
                    /* Return with submitting only the failed status;
                     * sense data response will be prepared and sent by HAL */
                    PtrCmdData->Response.RetTypCmdStatus = retStatus;
                    free( ptrBuf );
                    return;
                }
                SES_TRACE1_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                  SES_TRACE_STR_SEND_DIAG_CMD,
                                  SES_TRACE_MASK_GENERAL, ptrBuf[0] );

                /* Take the mutex lock */
                mutexResult = haliOsMutexGet( gPtrSESProcess->HndlDataSesMutex,
                                              HALI_OS_WAIT_FOREVER );

                if( mutexResult == HALI_OS_SUCCESS )
                {
                    /* Check if it is a Control page */
                    switch (ptrBuf[0])
                    {
                        case SES_ENCLSR_CNTRL_DIAG_PG:
                        {
                            CNTRL_DIAG_PG_HANDLING_STATUS status =
                                SES_CNTRL_PG_HANDLING_NO_ACCESS;

                            /* Process the received data */
                            status = sesGenericHndlCntrlDiagPg( PtrSESProcess,
                                                                ptrBuf,
                                                                parmListLen,
                                                                PtrCmdData->TargetId );

                            SES_TRACE3_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                              SES_TRACE_STR_SCSI_SES_STATUS_POS, SES_TRACE_MASK_GENERAL, status,
                                              SES_GENERIC_RETURN_POS_11, PtrCmdData->TargetId );

                            /* SES zoning or other access violation */
                            if( SES_CNTRL_PG_HANDLING_NO_ACCESS == status )
                            {
                                PtrCmdData->Response.RetTypCmdStatus =
                                    SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                                PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey =
                                    SK_ILLEGAL_REQUEST;
                                PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq =
                                    SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_PARAM_LIST);
                            }

                            if( status == SES_CNTRL_PG_HANDLING_ILLEGAL_LENGTH )
                            {
                                /* An invalid field is present in CDB */
                                PtrCmdData->Response.RetTypCmdStatus =
                                    SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.Sensekey = SK_ILLEGAL_REQUEST;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.AscAscq =
                                    SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.SenseKeySpecific =
                                    SES_SENSE_KEY_SPECIFIC_PARAM_LENGTH;
                            }

                            if( status == SES_CNTRL_PG_HANDLING_ILLEGAL_GEN_COUNT)
                            {
                                /* An invalid field is present in parameter list */
                                PtrCmdData->Response.RetTypCmdStatus =
                                    SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.Sensekey = SK_ILLEGAL_REQUEST;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.AscAscq =
                                    SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_PARAM_LIST);
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.SenseKeySpecific =
                                    SES_SENSE_KEY_SPECIFIC_PARAM_LIST_GEN_COUNT;

                            }

                            break;
                        }

                        case SES_DOWNLOAD_MICROCODE_DIAG_PG:
                        {
                            SES_DOWNLOAD_MICROCODE_DIAG_PG_HANDLING_STATUS status;

                            /* Process the received data */
                            status = sesGenericDownloadMicrocodeControlDiagPage(
                                    PtrCmdData,
                                    PtrSESProcess,
                                    ptrBuf,
                                    downLoadMicroCodeDataLen);

                            SES_TRACE3_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                              SES_TRACE_STR_SCSI_SES_STATUS_POS, SES_TRACE_MASK_GENERAL, status,
                                               SES_GENERIC_RETURN_POS_12, PtrCmdData->TargetId );

                            if( status == SES_DOWNLOAD_MICROCODE_PG_ILLEGAL_SUB_ENCLOSURE_ID )
                            {
                                /* An invalid field is present in parameter list */
                                PtrCmdData->Response.RetTypCmdStatus =
                                    SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.Sensekey =
                                    SK_ILLEGAL_REQUEST;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.AscAscq =
                                    SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_PARAM_LIST);
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.SenseKeySpecific =
                                    SES_SENSE_KEY_SPECIFIC_PARAM_LIST_SUBENCLSR_IDENTIFIER;
                            }

                            if( status == SES_DOWNLOAD_MICROCODE_PG_HANDLING_ILLEGAL_LENGTH )
                            {
                                /* An invalid field is present in CDB */
                                PtrCmdData->Response.RetTypCmdStatus =
                                    SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.Sensekey = SK_ILLEGAL_REQUEST;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.AscAscq =
                                    SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.SenseKeySpecific =
                                    SES_SENSE_KEY_SPECIFIC_PARAM_LENGTH;
                            }

                            if( status == SES_DOWNLOAD_MICROCODE_PG_ILLEGAL_GEN_COUNT )
                            {
                                /* An invalid field is present in parameter list */
                                PtrCmdData->Response.RetTypCmdStatus =
                                    SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.Sensekey = SK_ILLEGAL_REQUEST;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.AscAscq =
                                    SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_PARAM_LIST);
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.SenseKeySpecific =
                                    SES_SENSE_KEY_SPECIFIC_PARAM_LIST_GEN_COUNT;
                            }

                            break;
                        }

                        case SES_STRING_OUT_DIAG_PG:
                            sesGenericHndlStringOutControlDiagPg( PtrSESProcess,
                                                                  ptrBuf );
                            break;

                        case SES_THRESHOLD_OUT_DIAG_PG:
                        {
                            THRESHOLD_OUT_DIAG_PG_HANDLING_STATUS status;
                            status = sesGenericHndlThresholdOutControlDiagPg(
                                    PtrSESProcess, ptrBuf, parmListLen, PtrCmdData->TargetId );
                            SES_TRACE3_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                              SES_TRACE_STR_SCSI_SES_STATUS_POS, SES_TRACE_MASK_GENERAL, status,
                                               SES_GENERIC_RETURN_POS_13, PtrCmdData->TargetId);

                            if( status == SES_THRESHOLD_OUT_PG_HANDLING_ILLEGAL_LENGTH )
                            {
                                /* An invalid field is present in CDB */
                                PtrCmdData->Response.RetTypCmdStatus =
                                    SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.Sensekey = SK_ILLEGAL_REQUEST;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.AscAscq =
                                    SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.SenseKeySpecific =
                                    SES_SENSE_KEY_SPECIFIC_PARAM_LENGTH;
                            }

                            if( status == SES_THRESHOLD_OUT_PG_HANDLING_ILLEGAL_GEN_COUNT )
                            {
                                /* An invalid field is present in parameter list */
                                PtrCmdData->Response.RetTypCmdStatus =
                                    SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.Sensekey = SK_ILLEGAL_REQUEST;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.AscAscq =
                                    SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_PARAM_LIST);
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.SenseKeySpecific =
                                    SES_SENSE_KEY_SPECIFIC_PARAM_LIST_GEN_COUNT;
                            }
                            break;
                        }

                        case SES_SUBENCLSR_NICKNAME_CNTRL_DIAG_PG:
                        {
                            SES_SUBENCLSR_NICKNAME_STATUS status;
                            U16 retryCount = 0;

                            status = sesGenericHndlSubEnclsrNicknameControlDiagPg(
                                    PtrSESProcess, ptrBuf, &retryCount );

                            SES_TRACE3_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                              SES_TRACE_STR_SCSI_SES_STATUS_POS, SES_TRACE_MASK_GENERAL, status,
                                               SES_GENERIC_RETURN_POS_14, PtrCmdData->TargetId );

                            if( status == SNNS_PG_HANDLING_ILLEGAL_LENGTH )
                            {
                                /* An invalid field is present in parameter list */
                                PtrCmdData->Response.RetTypCmdStatus =
                                    SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.Sensekey = SK_ILLEGAL_REQUEST;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.AscAscq =
                                    SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_PARAM_LIST);
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.SenseKeySpecific =
                                    SES_SENSE_KEY_SPECIFIC_PARAM_LENGTH;
                            }

                            if( status == SNNS_ILLEGAL_GEN_COUNT )
                            {
                                /* An invalid field is present in parameter list */
                                PtrCmdData->Response.RetTypCmdStatus =
                                    SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.Sensekey =
                                    SK_ILLEGAL_REQUEST;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.AscAscq =
                                    SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_PARAM_LIST);
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.SenseKeySpecific =
                                    SES_SENSE_KEY_SPECIFIC_PARAM_LIST_GEN_COUNT;
                            }

                            if( status == SNNS_NICKNAME_OUT_OF_RANGE)
                            {
                                /* An invalid field is present in parameter list */
                                PtrCmdData->Response.RetTypCmdStatus =
                                    SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.Sensekey = SK_ILLEGAL_REQUEST;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.AscAscq =
                                    SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_PARAM_LIST);
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.SenseKeySpecific =
                                    SES_SENSE_KEY_SPECIFIC_PARAM_LIST_SUBENCLSR_NICKNAME;
                            }

                            if( status == SNNS_SUBENCLSR_ABSENT )
                            {
                                /* An invalid field is present in parameter list */
                                PtrCmdData->Response.RetTypCmdStatus =
                                    SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.Sensekey =
                                    SK_ILLEGAL_REQUEST;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.AscAscq =
                                    SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_PARAM_LIST);
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.SenseKeySpecific =
                                    SES_SENSE_KEY_SPECIFIC_PARAM_LIST_SUBENCLSR_IDENTIFIER;
                            }
                            if( status == SNNS_WRITING_ERROR )
                            {
                                PtrCmdData->Response.RetTypCmdStatus =
                                    SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.Sensekey = SK_HARDWARE_ERROR;
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.AscAscq =
                                    SCSI3_ASC_ASCQ_ENCLOSURE_SERVICES_FAILURE;
                                retryCount =  BYTE_SWAP_SHORT( retryCount );
                                PtrCmdData->Response.RspOrSnsData.
                                    SenseData.SenseKeySpecific =
                                    SES_SENSE_KEY_SPECIFIC_VALID |
                                    (retryCount << 8);
                            }

                            break;
                        }
                        default:
                        {
                            /* An invalid field is present in parameter list */
                            PtrCmdData->Response.RetTypCmdStatus =
                                SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                            PtrCmdData->Response.RspOrSnsData.
                                SenseData.Sensekey = SK_ILLEGAL_REQUEST;
                            PtrCmdData->Response.RspOrSnsData.
                                SenseData.AscAscq =
                                SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_PARAM_LIST);
                            PtrCmdData->Response.RspOrSnsData.
                                SenseData.SenseKeySpecific =
                                SES_SENSE_KEY_SPECIFIC_PARAM_LIST_BYTE0;
                            SES_TRACE2_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                              SES_TRACE_STR_SES_SCSI_RETURN_POS, SES_TRACE_MASK_GENERAL, 
                                              SES_GENERIC_RETURN_POS_15, PtrCmdData->TargetId );
                            break;
                        }
                    } // end switch
                    /* Release the mutex lock */
                    haliOsMutexPut( gPtrSESProcess->HndlDataSesMutex );
                } // end if(mutexResult)

                /* Free the allocated buffer */
                free(ptrBuf);
            } // end if(ptrBuf)
        }
        else
        {
            /* An invalid field is present in CDB */
            PtrCmdData->Response.RetTypCmdStatus =
                SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
            PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey =
                SK_ILLEGAL_REQUEST;
            PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq =
                SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
            PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific =
                SES_SENSE_KEY_SPECIFIC_PF_BIT;
            SES_TRACE2_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                              SES_TRACE_STR_SES_SCSI_RETURN_POS, SES_TRACE_MASK_GENERAL,
                              SES_GENERIC_RETURN_POS_16, PtrCmdData->TargetId) ;

        }
    }
}


/**
 * @Name:   sesGenericProcessRcvDiagnosticCommand()
 *
 * @Description: The function processes the RECEIVE DIAGNOSTIC
 *             RESULTS SCSI command.
 *
 * @param PtrCmdData - The CDB and other data for the command and response.
 * @param PtrSESProcess - The SES process to which the command is targeted.
 *****************************************************************************/
static void sesGenericProcessRcvDiagnosticCommand(
                                         PTR_SCSI_CMD_DATA PtrCmdData,
                                         PTR_SES_PROCESS_DESC PtrSESProcess)
{
    U32 diagPgSz;
    U32 transmitLen;
    PU8 ptrDiagPgBuf = NULL;
    PTR_RECEIVE_DIAG_RESLT_COMMAND ptrRcvDgRsltCmd =
        (PTR_RECEIVE_DIAG_RESLT_COMMAND)( PtrCmdData->CDB );
    U8  pageCode = ptrRcvDgRsltCmd->PageCode;
    U16 allocLen;
    PTR_SES_REBOOT_TO_DOWNLOADED_MICROCODE_FUNC ptrFuncReboot = NULL;
    PTR_SES_SUB_ENCLOSURE_DESC ptrSubEnclosure = NULL;
    U32 bufferId;
    SCSI_CMD_STATUS retStatus = SCSI_STATUS_CMD_SUCCESS;

    if( ptrRcvDgRsltCmd->PCV == 0  &&
        gPtrSESProcess->LastSendDiagPageCode == SES_INVALID_PG )
    {
        /* An invalid field is present in CDB */
        PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
        PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey =
            SK_ILLEGAL_REQUEST;
        PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq =
            SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
        PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific =
            SES_SENSE_KEY_SPECIFIC_PCV_BIT;
        SES_TRACE2_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                          SES_TRACE_STR_SES_SCSI_RETURN_POS, SES_TRACE_MASK_GENERAL,
                          SES_GENERIC_RETURN_POS_17, PtrCmdData->TargetId );
    }
    else
    {
        SES_TRACE1_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                          SES_TRACE_STR_RECV_DIAG_CMD,
                          SES_TRACE_MASK_GENERAL, pageCode );

        if( ptrRcvDgRsltCmd->PCV == 0 )
        {
            /* A page code valid bit set to zero specifies that the device
             * server return parameter data based on the most recent SEND
             * DIAGNOSTIC command. */
            pageCode = gPtrSESProcess->LastSendDiagPageCode;
        }

        if(PtrSESProcess->ShortEnclosurePageSupported == TRUE)
        {
            if( pageCode == SES_SUPPORTED_PAGES_PG )
            {
                ptrDiagPgBuf =
                    sesGenericCreateSupportedDiagPg( PtrSESProcess, &diagPgSz, pageCode );
                SES_TRACE2_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                  SES_TRACE_STR_SES_SCSI_RETURN_POS, SES_TRACE_MASK_GENERAL,
                                  SES_GENERIC_RETURN_POS_18, PtrCmdData->TargetId );
            }
            else
            {
                /* Respond with SES_SHORT_ENCLSR_STAT_DIAG_PG */
                ptrDiagPgBuf =
                    sesGenericCreateShortEnclosureStatusDiagPg( PtrSESProcess,
                                                               &diagPgSz );
                SES_TRACE2_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                  SES_TRACE_STR_SES_SCSI_RETURN_POS, SES_TRACE_MASK_GENERAL,
                                  SES_GENERIC_RETURN_POS_19, PtrCmdData->TargetId );

            }
        }
        else if( !sesIsSupportedDiagPage( pageCode ) )
        {
            /* Page code not supported */
            PtrCmdData->Response.RetTypCmdStatus =
                SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
            PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey =
                SK_ILLEGAL_REQUEST;
            PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq =
                SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
            PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific =
                SES_SENSE_KEY_SPECIFIC_PAGE_CODE;
            ptrDiagPgBuf = NULL;
            SES_TRACE2_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                              SES_TRACE_STR_SES_SCSI_RETURN_POS, SES_TRACE_MASK_GENERAL,
                               SES_GENERIC_RETURN_POS_20, PtrCmdData->TargetId );
        }
        else
        {
            HALI_OS_STATUS mutexResult;
            /* Take the mutex lock */
            mutexResult = haliOsMutexGet( gPtrSESProcess->HndlDataSesMutex,
                                     HALI_OS_WAIT_FOREVER );
            if( mutexResult == HALI_OS_SUCCESS )
            {
                /* PCV is set to one; switch on page code */
                switch( pageCode )
                {
                    case SES_CNFG_DIAG_PG:
                        ptrDiagPgBuf = sesGenericCreateConfigDiagPg( PtrSESProcess,
                                                                    &diagPgSz,
                                                                     PtrCmdData->TargetId );
                        break;
                    case SES_ENCLSR_STAT_DIAG_PG:
                        /* Process the received data */
                        ptrDiagPgBuf = sesGenericCreateStatusDiagPg( PtrSESProcess,
                                                                    &diagPgSz,
                                                                     PtrCmdData->TargetId );
                        break;
                    case SES_ADDTNL_STAT_INFO_DIAG_PG:
                        ptrDiagPgBuf = sesGenericCreateAddtnlStatInfoPg( PtrSESProcess,
                                &diagPgSz,
                                PtrCmdData->TargetId );
                        break;
                    case SES_THRESHOLD_IN_DIAG_PG:
                        ptrDiagPgBuf = sesGenericCreateThresholdInStatusDiagPg(
                                PtrSESProcess, &diagPgSz, PtrCmdData->TargetId );
                        break;
                    case SES_ELEM_DESC_DIAG_PG:
                        ptrDiagPgBuf = sesGenericCreateElemDescDiagPg(
                                PtrSESProcess, &diagPgSz, PtrCmdData->TargetId );
                        break;
                    case SES_DOWNLOAD_MICROCODE_DIAG_PG:
                        ptrDiagPgBuf = sesGenericCreateDownLoadMicroCodeStatusDiagPg(
                                PtrSESProcess,
                                &diagPgSz,
                                &ptrFuncReboot,
                                &ptrSubEnclosure,
                                &bufferId );
                        break;
                    case SES_SUPPORTED_SES_DIAG_PAGES:
                        ptrDiagPgBuf = sesGenericCreateSupportedDiagPg(
                                PtrSESProcess,
                                &diagPgSz,
                                pageCode );
                        break;
                    case SES_SUPPORTED_PAGES_PG:
                        ptrDiagPgBuf = sesGenericCreateSupportedDiagPg(
                                PtrSESProcess,
                                &diagPgSz,
                                pageCode );
                        break;
                    case SES_STRING_IN_DIAG_PG:
                        ptrDiagPgBuf =
                            sesGenericCreateStringInDiagPg( PtrSESProcess, &diagPgSz );
                        break;
                    case SES_SUBENCLSR_NICKNAME_STAT_DIAG_PG:
                        ptrDiagPgBuf = sesGenericCreateSubEnclsrNicknameStausDiagPg(
                                PtrSESProcess, &diagPgSz );
                        break;
                    default:
                        /* An invalid command opcode is present in CDB */
                        PtrCmdData->Response.RetTypCmdStatus =
                            SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                        PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey =
                            SK_ILLEGAL_REQUEST;
                        PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq =
                            SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
                        PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific =
                            SES_SENSE_KEY_SPECIFIC_PAGE_CODE;
                        ptrDiagPgBuf = NULL;
                        break;
                } /* end switch(PageCode) */
                /* Release the mutex lock */
                haliOsMutexPut( gPtrSESProcess->HndlDataSesMutex );
            } // end if(mutexResult)
        } // end if(supported page)
    }

    if( ptrDiagPgBuf != NULL)
    {
        allocLen = BYTE_SWAP_SHORT( ptrRcvDgRsltCmd->AllocLen );
        transmitLen = (allocLen < (U16)diagPgSz) ? allocLen : diagPgSz;

        retStatus = scsiCmdWriteData( ptrDiagPgBuf,
                                      PtrCmdData->SkipCount,
                                      transmitLen,
                                      PtrCmdData->PtrTransportData );

        if( retStatus != SCSI_STATUS_CMD_SUCCESS )
        {
            /* Submit only the failed status; sense data response will be
             * prepared and sent by HAL. */
                 PtrCmdData->Response.RetTypCmdStatus = retStatus;
            SES_TRACE3_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                              SES_TRACE_STR_SCSI_SES_STATUS_POS,
                              SES_TRACE_MASK_GENERAL, retStatus,
                              SES_GENERIC_RETURN_POS_21, PtrCmdData->TargetId );
        }
        free(ptrDiagPgBuf);

    }

    if( ( ptrFuncReboot != NULL ) &&
        ( retStatus == SCSI_STATUS_CMD_SUCCESS ) )
    {
        /* We have responded with status page now we need to reboot */
        ptrFuncReboot(PtrCmdData,
                      PtrSESProcess,
                      ptrSubEnclosure,
                      bufferId,
                      SES_DOWNLOAD_MICROCODE_OFFSET_ACTIVATE);
        SES_TRACE2_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                          SES_TRACE_STR_SES_SCSI_RETURN_POS, SES_TRACE_MASK_GENERAL,
                          SES_GENERIC_RETURN_POS_22, PtrCmdData->TargetId );

    }
}


/**
 * @Name:   sesGenericProcessCDB()
 *
 * @Description: The function processes the CDB that has been
 *             directed to SES process by the SSP Target.
 *
 * @param PtrCmdData - The CDB and other data for the command and response.
 * @param PtrSESProcess - The SES process to which the command is targeted.
 *****************************************************************************/
static void sesGenericProcessCDB(PTR_SCSI_CMD_DATA PtrCmdData,
                                 PTR_SES_PROCESS_DESC PtrSESProcess)
{
    U32 Command = (U32)( PtrCmdData->CDB[0] );

    /*
     * Initially set the return type as command success.
     */
    PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_SUCCESS;

    /*
     * Check TargetId validity and CDB type
     */
    if( PtrCmdData->TargetId >= SCSI_MAX_TARGET_ID )
    {
        /* Target ID is invalid, so this command cannot be processed. */
        haliAssert(FALSE, FAULT_CODE_BUG);

        /* Send check condition. */
        PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey
                       = SK_ILLEGAL_REQUEST;
        PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq
                       = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INTERNAL_TARGET_FAILURE);
        PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific
                       = 0;
        PtrCmdData->Response.RetTypCmdStatus
                       = SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
    }
    else if( Command == CMD_ReceiveDiagnostic )
    {
        /*
         * It is a RECEIVE DIAGNOSTIC RESULTS command - We send a diag page (status)
         */
        sesGenericProcessRcvDiagnosticCommand( PtrCmdData, PtrSESProcess );
    }
    else if( Command == CMD_SendDiagnostic )
    {
        /*
         * It is a SEND DIAGNOSTIC command - We perform a diagnostic (command)
         */
        sesGenericProcessSendDiagnosticCommand( PtrCmdData, PtrSESProcess );
    }
    else
    {
        /* Command handler is not registered, so this command is not
         * supported. Send check condition. */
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


/**
 * @Name:   sesGenericScsiTargetCallBack()
 *
 * @Description: The function is registered with SSP Target and invoked each
 *               time a SES command is received.
 *
 * @param PtrCmdData - The CDB and other data for the command.
 *
 * @note The function call can block.
 *****************************************************************************/
void sesGenericScsiTargetCallBack( PTR_SCSI_CMD_DATA PtrCmdData )
{
    sesGenericProcessCDB( PtrCmdData, gPtrSESProcess );
}


/**
 * @Name:   sesInit()
 *
 * @Description: The function is invoked during system startup
 *             to initialize SES module.
 *
 * @param ThreadPriority - Thread priority for the SES update thread.
 * @param PreemptionThreshold - Thread preemption threshold for the SES update
 *                            thread.
 *
 * @return PTR_SCSI_EXTND_CMD_HLR_CB Pointer to SES callback function.
 *****************************************************************************/
PTR_SCSI_EXTND_CMD_HLR_CB sesInit( U32 ThreadPriority,
                                   U32 PreemptionThreshold )
{
    PTR_SES_PROCESS_DESC ptrSESProcess = NULL;
    PTR_SCSI_EXTND_CMD_HLR_CB ptrSESCbk = sesGenericScsiTargetCallBack;
    SES_PARSER_STATUS parseResult;
    HALI_OS_STATUS retSESStat, mutexStatus;

    /* Perform dependency check */
    haliDepCheckModuleDependency( haliDepGetHalDependencyContext(),
                                  HALI_DEP_SES_ID,
                                  HALI_DEP_SES_DEPENDENCY_LIST );
    ptrSESProcess = calloc(sizeof(SES_PROCESS_DESC),1);
    gPtrSESProcess = ptrSESProcess;

    if( ptrSESProcess != NULL )
    {
        /* By default we do not support short enclosure page */
        ptrSESProcess->ShortEnclosurePageSupported = FALSE;

        /* Last SEND DIAGNOSTIC page code defaults to invalid */
        ptrSESProcess->LastSendDiagPageCode = SES_INVALID_PG;

        /* Allocate and create SES data structure protection mutex */
        ptrSESProcess->HndlDataSesMutex = haliOSAllocateObject(
                                            HALI_MEMORY_ID_IMEM,
                                            HALI_OS_MUTEX);
        mutexStatus = haliOsMutexCreate( ptrSESProcess->HndlDataSesMutex,
                                         (PU8) "SESDataStructProtectMutex",
                                         HALI_OS_PRIORITY_INHERITANCE_ENABLED );

        /* Parse the Manufacturing Page Data */
        parseResult = sesGenericParseManufacturingConfigData( ptrSESProcess );
        if( parseResult == SES_PARSER_CONCURRENT_ELEM_TYPE_UNSUPPORTED )
        {
            /* Unable to proceed with both DEVICE SLOT and ARRAY DEVICE enabled
             * concurrently */
            SES_TRACE0_MACRO( HALI_TRACE_SEVERITY_ERROR,
                              SES_TRACE_STR_DEVICE_ENABLE,
                              SES_TRACE_MASK_GENERAL );
        }
        else if( parseResult == SES_PARSER_NO_CONFIG_PAGE )
        {
            /* There is no SES manufacturing page. We will return the short
             * enclosure status diagnostic page.  */
            ptrSESProcess->ShortEnclosurePageSupported = TRUE;

            if( mutexStatus != HALI_OS_SUCCESS )
            {
                /* SES cannot come up!! */
                ptrSESCbk = NULL;
            }
        }
        else if( parseResult == SES_PARSER_SUCCESS  &&
                 mutexStatus == HALI_OS_SUCCESS )
        {
            /* Create the status update thread for primary sub enclsoure */
            ptrSESProcess->HndlDataStructThread = haliOSAllocateObject(
                    HALI_MEMORY_ID_IMEM, HALI_OS_THREAD);

            if( ptrSESProcess->HndlDataStructThread != HALI_OS_INVALID_HANDLE )
            {
                /* Allocate space for the stack */
                ptrSESProcess->PtrStatusUpdateThreadStack = (PU8)haliMalloc(
                        HALI_MEMORY_ID_IMEM,
                        SES_STATUS_UPDATE_THREAD_STACK_SIZE);

                if( ptrSESProcess->PtrStatusUpdateThreadStack != NULL )
                {
                    /* Create CLI thread - thread stack size is 4K, Preemption
                     * threshold, No time slice, and Auto start thread. */
                    retSESStat = haliOsThreadCreate(
                            ptrSESProcess->HndlDataStructThread, // thread
                            "SES Status Update",                 // name
                            sesGenericStatUpdateThreadEntry,     // funcPtr
                            (U32) ptrSESProcess,                 // param
                            ptrSESProcess->PtrStatusUpdateThreadStack, // stackPtr
                            SES_STATUS_UPDATE_THREAD_STACK_SIZE, // stack size
                            ThreadPriority,                      // thread prio
                            PreemptionThreshold,                 // preempt
                            0,                                   // time slice
                            HALI_OS_AUTO_START_ENABLE);          // start opt
                    if( retSESStat != HALI_OS_SUCCESS )
                    {
                        SES_TRACE1_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                                          SES_TRACE_STR_SES_THREAD_ERR,
                                          SES_TRACE_MASK_GENERAL,
                                          retSESStat);
                        printf("\r\nSESInit : Thread Create Error. Todo cleanup\r\n");
                        printf("\r\nError Code is - %d \r\n", retSESStat);
                    }
                }
            } // end if(thread allocate success)

        } // if (parser found config page)
    } // if (allocation successful)

    if( ptrSESCbk != NULL)
    {
        /* SES initialized */
        haliDepSetModuleInitialized( haliDepGetHalDependencyContext(),
                                     HALI_DEP_SES_ID );
    }

    /* Return pointer to the ses call back function.
     * this is a parameter to SSP Target initialization. */
    return ptrSESCbk;
}


/**
 *
 * @Name:   sesGetTraceString()
 *
 * @Description: This function allows caller to get SES trace
 *             string for given string index.
 *
 * @param  StringIndex - trace string index.
 *
 * @return  char* Pointer to trace string for given
 *          string index.
 *****************************************************************************/
char * sesGetTraceString( U16 StringIndex )
{
    char * ptrFmtString = NULL;
    if( StringIndex <= SES_DBG_STR_MAX_INDEX )
    {
        ptrFmtString = (char *)gSesTraceStrings[StringIndex];
    }
    return ptrFmtString;
}

/**
 *
 * @Name:   sesGetMaxTraceStrings()
 *
 * @Description: This function allows caller to know count of
 *             max SES trace strings.
 *
 * @return  U32 - Max number of SES trace strings.
 *****************************************************************************/
U32 sesGetMaxTraceStrings( )
{
    return SES_DBG_STR_MAX_INDEX;
}

/**
 * @Name:   sesGetLibRevision()
 *
 * @Description: This API gets the SDK's ses library revision info
 *
 * @return  sesLibRevision which gets populated with the revision info
 *
 * @note    the header is auto generated
 *****************************************************************************/
PTR_FW_VERSION sesGetLibRevision( void )
{
    static  FW_VERSION sSesFwVersion = {SES_FW_VERSION_DEV,
                         SES_FW_VERSION_UNIT,
                         SES_FW_VERSIOM_MINOR,
                         SES_FW_VERSION_MAJOR
                         };

    return (&sSesFwVersion);
}


/**
 * @Name: sesGetElementTypeDesc()
 *
 * @Description: Returns a pointer to the indicated element type's descriptor
 *               from the list of types in the subenclosure descriptor.
 *
 * @param PtrEncl - Pointer to the enclosure descriptor to search.
 * @param ElementType - Specifies the type of element (e.g., COOLING_ELEMENT).
 *
 * @return A pointer to the requested element type descriptor or NULL if no
 *         matching descriptor exists.
 *****************************************************************************/
PTR_SES_ELEMENT_TYPE_LIST sesGetElementTypeDesc(
                                        PTR_SES_SUB_ENCLOSURE_DESC PtrEncl,
                                        ELEMENT_TYPE_CODE ElementType )
{
    PTR_SES_ELEMENT_TYPE_LIST ptrIndex;

    ptrIndex = PtrEncl->PtrElementTypes;
    while( ptrIndex != NULL  &&  ptrIndex->ElementType != ElementType )
    {
        ptrIndex = ptrIndex->PtrNext;
    }
    return ptrIndex;
}


/**
 * @Name: sesCountMaskedElemObjs()
 *
 * @Description: Returns a count of the number of individual elements that match
 *               the provided host mask.
 *
 * @param PtrElement - List of element object descriptors to be counted.
 * @param SesTargetId - An ID to apply to each element object to determine whether
 *                      it should be counted.
 *
 * @return A count of the number of element objects matching the host mask. This
 *         value is zero if a null list was provided.
 *****************************************************************************/
U32 sesCountMaskedElemObjs( PTR_SES_ELEMENT_LIST PtrElement,
                            U32 SesTargetId )
{
    PTR_SES_ELEMENT_LIST ptrElem = PtrElement;
    U32 count = 0;

    while( ptrElem != NULL )
    {
        /* Check whether the object's host mask matches the parameter */
        if( IS_SES_VISIBLE(ptrElem->TargetMask, SesTargetId) )
        {
            count++;
        }
        ptrElem = ptrElem->PtrNext;
    }

    return count;
}


/**
 * @Name: sesCountElementObjects()
 *
 * @Description: Returns a count of the number of individual elements.
 *
 * @param PtrElemType - Pointer to the element type to be evaluated.
 *
 * @return A count of the number of individual elements.
 *****************************************************************************/
U32 sesCountElementObjects( PTR_SES_ELEMENT_TYPE_LIST PtrElemType )
{
    U32 numElementObjs = 0;

    /* Get the total number of element objects */
    numElementObjs = PtrElemType->NumElements;

    return numElementObjs;
}
