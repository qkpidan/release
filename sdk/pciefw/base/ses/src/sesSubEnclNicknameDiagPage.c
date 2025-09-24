/***************************************************************************
 *                                                                         *
 *  (c) 2009-2015 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesSubEnclNicknameDiagPage.c
 *          Title:  Subenclosure Nickname Diagnostic Page implementation.
 *     Programmer:  Rajendra Divecha
 *  Creation Date:  April 14, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  12/17/15  BP    SCGCQ00995324: Removed SES_xxx_DIAG_PG #ifdefs.
 *  12/09/15  BP    SCGCQ00983750: SES_SUB_ENCLOSURE_DESC member updated to
 *                                 EnclosureHeader from EnclsrDesc.
 *  11/11/15  BP    SCGCQ00949233: Reduced # of sub enclosures to one
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the function to handle the Subenclosure Nickname
 *  diagnostic page requests.
 *
 *-----------------------------------------------------------------------------
 */
#include "sesGeneric.h"

extern SES_TOP_LEVEL_DRIVER_SUBENCLSR_NICKNAME_STATUS
    gSubEnclsrNNStatusTopLevelFunctions;
extern SES_TOP_LEVEL_DRIVER_SUBENCLSR_NICKNAME_CONTROL
    gSubEnclsrNNControlTopLevelFunctions;


/**
 * @Name:   sesGenericCreateSubEnclsrNicknameStausDiagPg()
 *
 * @Description: This function creates the Subenclosure Nickname status
 *               diagnostic page and returns the same. It also returns the size
 *               of the response as an out parameter.
 *
 * @param PtrSesProcess - Pointer to the SES process instance for which this
 *                        page is to be created.
 * @param PtrDiagPgSz   - Pointer to the U32 variable where the response size
 *                        will be returned.
 *
 * @return PU8 Pointer to the response buffer on success.
 *             NULL in case there was an error.
 *
 * @note The memory allocated in the function is released by caller after the
 *       SSP Traget module transmits the data to the initiator.
 *       The function has to be called with the intermediate data structure
 *       mutex lock taken.
 *       This function has multiple returns.
 *
 *****************************************************************************/
PU8 sesGenericCreateSubEnclsrNicknameStausDiagPg(
                                      PTR_SES_PROCESS_DESC PtrSesProcess,
                                      PU32 PtrDiagPgSz )
{
    U16 frmBufSz = 0;
    PU8 ptrFrmBuf = NULL;
    PTR_SES_SUBENCLSR_NICKNAME_STATUS_DESC ptrSubenclsrNNStatDesc;
    PTR_SES_SUBENCLSR_NICKNAME_STATUS_DIAG_PAGE_HDR ptrSubenclNicknamePageHdr;
    PTR_SES_SUBENCLSR_NICKNAME_LAST_ERROR ptrNicknameLastErr;
    U32 status;

    /* Compute the page size and allocate memory for the frame buffer.
     * Add a byte for the page code, one for number of secondary subenclosure,
     * two for page length and four for generation code.
     * Add 40 bytes each per enclosure. */
    frmBufSz = sizeof(SES_SUBENCLSR_NICKNAME_STATUS_DIAG_PAGE_HDR) +
                   PtrSesProcess->NumSubEnclosure *
                   sizeof(SES_SUBENCLSR_NICKNAME_STATUS_DESC);

    /* Allocate the frame buffer. This will be populated here and returned to
     * the calling function. The memory will be released by the calling
     * function itself. */
    ptrFrmBuf = (PU8)calloc( 1, frmBufSz );
    if( ptrFrmBuf == NULL )
    {
        *PtrDiagPgSz = 0;
        return NULL;
    }

    /* Write bytes 0-7 of the response. */
    ptrSubenclNicknamePageHdr =
        (PTR_SES_SUBENCLSR_NICKNAME_STATUS_DIAG_PAGE_HDR)ptrFrmBuf;

    ptrSubenclNicknamePageHdr->PageCode = SES_SUBENCLSR_NICKNAME_STAT_DIAG_PG;

    /* Note:
     * The NUMBER OF SECONDARY SUBENCLOSURES field indicates the number of
     * secondary subenclosure nickname status descriptor values that are
     * included, not including the primary subenclosure.
     * The NUMBER OF SECONDARY SUBENCLOSURES field shall be set to the same
     * value as the NUMBER OF SECONDARY SUBENCLOSURES field in the
     * Configuration diagnostic page.
     * PtrSESProcess->NumSubEnclosure gives the total number of enclosures.
     * We need substract one from it to get the number of secondary
     * subenclosures.  */
    ptrSubenclNicknamePageHdr->NumOfSecSubenclsr =
        PtrSesProcess->NumSubEnclosure - 1;

    ptrSubenclNicknamePageHdr->PageLength =
        BYTE_SWAP_SHORT( frmBufSz - SUBENCLSR_NICKNAME_FIX_HEADER_SIZE );

    ptrSubenclNicknamePageHdr->GenCode =
        BYTE_SWAP( PtrSesProcess->GenerationCode );

    /* Get a pointer to the structure instance that holds the error status of
     * the last Subenclosure Nickname control DP */
    ptrNicknameLastErr = &PtrSesProcess->NicknameLastErr;

    /* Point to byte 8. The primary enclosure nickname status descriptor
     * starts here. */
    ptrSubenclsrNNStatDesc = (PTR_SES_SUBENCLSR_NICKNAME_STATUS_DESC)
                            (ptrFrmBuf +
                            sizeof(SES_SUBENCLSR_NICKNAME_STATUS_DIAG_PAGE_HDR));

    /* Evaluate the primary enclosure descriptor (the subenclosure) */
    if( PtrSesProcess->PtrPrimEnclsr != NULL )
    {
        /* Write the subenclosure nickname status descriptors in the status
         * descriptor structure */

        ptrSubenclsrNNStatDesc->SubEnclsrIdentifier =
            PtrSesProcess->PtrPrimEnclsr->EnclosureHeader.SubEnclsrId;

        /* In case there was an error in the last subenclosure nickname control
         * DP, the error will be held in the PtrSESProcess->NicknameLastErr
         * structure instance. The same has to be reported here and reseted.
         * The error will be reported in the subenclosure nickname status
         * descriptor of the enclosure for which the last error was reported.
         * However, if the last error is not associated to any enclosure, the
         * same will be reported in the subenclosure nickname status descriptor
         * of the primary enclosure. Ex. if the subenclosure id or the page
         * length or the expected generation code field had an invalid value,
         * the error is not associated with any enclosure.  */
        if( ptrNicknameLastErr->SubenclsrNNStatus != SNNS_NO_ERROR &&
            ptrNicknameLastErr->SubenclsrNNId ==
            ptrSubenclsrNNStatDesc->SubEnclsrIdentifier )
        {
            /* Report the subenclosure enclosure nickname status in byte 2 */
            ptrSubenclsrNNStatDesc->SubEnclsrNicknameStatus =
                ptrNicknameLastErr->SubenclsrNNStatus;

            /* Report the subenclosure enclosure nickname additional status in
             * byte 3 */
            ptrSubenclsrNNStatDesc->SubEnclsrNicknameAddtnlStatus =
                ptrNicknameLastErr->SubenclsrNNAddStatus;

            /* Once the error is reported, reset these variables. */
            ptrNicknameLastErr->SubenclsrNNId = 0;
            ptrNicknameLastErr->SubenclsrNNStatus = SNNS_NO_ERROR;
            ptrNicknameLastErr->SubenclsrNNAddStatus = 0;
        }

        /* Bytes 4 & 5 are reserved. */

        /* Write the nickname language code to byte 6 & 7 */
        /* Write the nickname from byte 8 to byte 39 */
        if( gSubEnclsrNNStatusTopLevelFunctions.
            PtrReadNicknamePersistent != NULL )
        {
            status =
            gSubEnclsrNNStatusTopLevelFunctions.PtrReadNicknamePersistent(
                PtrSesProcess->PtrPrimEnclsr->EnclosureHeader.SubEnclsrId,
                ptrSubenclsrNNStatDesc->NickNameArr,
                (PU16)&ptrSubenclsrNNStatDesc->LanguageCode );

            if( status != SNNS_NO_ERROR )
            {
                /* Nickname is lost as it is not able to read from persistent
                 * storage */
                ptrSubenclsrNNStatDesc->SubEnclsrNicknameStatus = status;
                ptrSubenclsrNNStatDesc->SubEnclsrNicknameAddtnlStatus =
                    SUBENCLSR_NICKNAME_NN_FIELD_ERR;
            }
        }

        /* Point to the location where the next descriptor can be written. */
        ptrSubenclsrNNStatDesc++;
    }

    /* Return the frame buffer and its size. */
    *PtrDiagPgSz = frmBufSz;
    return ptrFrmBuf;
}


/**
 * @Name:   sesGenericHndlSubEnclsrNicknameControlDiagPg()
 *
 * @Description: This function implements handling of subenclosure nick name
 *               control diagnostic page.
 *
 * @param PtrSesProcess - Pointer to the SES process instance for which this
 *                        page is to be created.
 * @param PtrBuf - The pointer which contains control data.
 * @param PtrRetryAttempts - Number of attempts the hardware tried to write on
 *                        persistent medium in case of error.
 *
 * @retval #SNNS_NO_ERROR - The page has been handled successfully.
 * @retval #SNNS_NICKNAME_OUT_OF_RANGE - Nickname value contains ASCII out of range.
 * @retval #SNNS_WRITING_ERROR - Unable to write the data to persistent storage.
 * @retval #SNNS_ILLEGAL_GEN_COUNT - Generation code mismatch.
 * @retval #SNNS_PG_HANDLING_ILLEGAL_LENGTH - Page length does not match.
 * @retval #SNNS_SUBENCLSR_ABSENT - Invalid subenclosure sent from client.
 *
 * @note The function has to be called with the intermediate data structure
 *       mutex lock taken.
 *
 *****************************************************************************/
SES_SUBENCLSR_NICKNAME_STATUS sesGenericHndlSubEnclsrNicknameControlDiagPg(
                                 PTR_SES_PROCESS_DESC PtrSesProcess,
                                 PU8 PtrBuf,
                                 PU16 PtrRetryAttempts )
{
    PTR_SES_SUBENCLSR_NICKNAME_LAST_ERROR ptrNicknameLastErr;
    PTR_SES_SUBENCLSR_NICKNAME_CONTROL_DIAG_PAGE_HDR ptrSubenclNicknamePageHdr;
    SES_SUBENCLSR_NICKNAME_STATUS retVal = SNNS_NO_ERROR;
    U32 subEnclsrFound = FALSE;
    U32 language = 0;
    U32 status = FALSE;
    U16 bufLength;

    /* Get a pointer to the structure instance that holds the error status of
     * the last Subenclosure Nickname control DP */
    ptrNicknameLastErr = &PtrSesProcess->NicknameLastErr;
    /* Inititalise the last error structure */
    ptrNicknameLastErr->SubenclsrNNId = 0;
    ptrNicknameLastErr->SubenclsrNNStatus = SNNS_NO_ERROR;
    ptrNicknameLastErr->SubenclsrNNAddStatus = 0;

    ptrSubenclNicknamePageHdr =
        (PTR_SES_SUBENCLSR_NICKNAME_CONTROL_DIAG_PAGE_HDR)PtrBuf;

    /* Test if it's the subenclosure for which this control diagnostic page
     * needs to be implemented */
    if( PtrSesProcess->PtrPrimEnclsr != NULL )
    {
        /* Check whether valid subenclosure id is received */
        if( PtrSesProcess->PtrPrimEnclsr->EnclosureHeader.SubEnclsrId ==
            ptrSubenclNicknamePageHdr->SubenclsrId )
        {
            /* Valid subenclosure control request */
            subEnclsrFound = TRUE;

            /* Assign subenclosure Id to ptrNicknameLastErr */
            ptrNicknameLastErr->SubenclsrNNId =
                ptrSubenclNicknamePageHdr->SubenclsrId;
            bufLength = BYTE_SWAP_SHORT( ptrSubenclNicknamePageHdr->PageLength );

            if( bufLength == SUBENCLSR_NICKNAME_BUFFER_LENGTH )
            {
                if(  PtrSesProcess->GenerationCode ==
                    (BYTE_SWAP( ptrSubenclNicknamePageHdr->ExpectedGenCode )) )
                {
#ifdef SES_SUPPORT_LANGUAGE_ELEMENT
/* Logic should be implemented to extract the language element code */
#else
                    language = SUBENCLSR_NICKNAME_DEFAULT_LANGUAGE;
#endif
                    if( gSubEnclsrNNControlTopLevelFunctions.
                        PtrStoreNicknamePersistent != NULL )
                    {
                        status = gSubEnclsrNNControlTopLevelFunctions.
                            PtrStoreNicknamePersistent(
                                ptrSubenclNicknamePageHdr->SubenclsrId,
                                ptrSubenclNicknamePageHdr->SubenclsrNickName,
                                language, PtrRetryAttempts );
                    }
                    if( status == SNNS_NICKNAME_OUT_OF_RANGE)
                    {
                        /* If Nickname value contains ascii out of range, store it
                         *  persistently for subsequent command requests */
                        ptrNicknameLastErr->SubenclsrNNStatus =
                            SNNS_ERROR_IN_SUBENCLSR_NN_CTRL_DP_FIELDS;
                        ptrNicknameLastErr->SubenclsrNNAddStatus =
                            SUBENCLSR_NICKNAME_NN_FIELD_ERR;
                        retVal = SNNS_NICKNAME_OUT_OF_RANGE;

                    }
                    if( status == SNNS_INTERNAL_ERROR_PREVIOUS_NN_PRESERVED )
                    {
                        /* Unable to write the data to persistent storage
                         * but able to read previous nickname */
                        ptrNicknameLastErr->SubenclsrNNStatus =
                        SNNS_INTERNAL_ERROR_PREVIOUS_NN_PRESERVED;
                        ptrNicknameLastErr->SubenclsrNNAddStatus =
                            SUBENCLSR_NICKNAME_NN_FIELD_ERR;
                        retVal = SNNS_WRITING_ERROR;
                    }
                    if( status == SNNS_INTERNAL_ERROR_NN_LOST )
                    {
                        /* Unable to write the data to persistent storage
                         * and unable to read previous nickname */
                        ptrNicknameLastErr->SubenclsrNNStatus =
                        SNNS_INTERNAL_ERROR_NN_LOST;
                        ptrNicknameLastErr->SubenclsrNNAddStatus =
                            SUBENCLSR_NICKNAME_NN_FIELD_ERR;
                        retVal = SNNS_WRITING_ERROR;
                    }
                }
                else
                {
                    /* Generation code mismatch */
                    ptrNicknameLastErr->SubenclsrNNStatus =
                    SNNS_ERROR_IN_SUBENCLSR_NN_CTRL_DP_FIELDS;
                    ptrNicknameLastErr->SubenclsrNNAddStatus =
                        SUBENCLSR_NICKNAME_GENERATION_CODE_ERR;
                    retVal = SNNS_ILLEGAL_GEN_COUNT;
                }
            }
            else
            {
                /* Page length does not match */
                ptrNicknameLastErr->SubenclsrNNStatus =
                    SNNS_ERROR_IN_SUBENCLSR_NN_CTRL_DP_FIELDS;
                ptrNicknameLastErr->SubenclsrNNAddStatus =
                    SUBENCLSR_NICKNAME_PAGE_LENGTH_ERR;
                retVal = SNNS_PG_HANDLING_ILLEGAL_LENGTH;
            }
        }
    }

    if( subEnclsrFound == FALSE )
    {
        /* Invalid subenclosure sent from application client */
        ptrNicknameLastErr->SubenclsrNNStatus =
        SNNS_ERROR_IN_SUBENCLSR_NN_CTRL_DP_FIELDS;
        ptrNicknameLastErr->SubenclsrNNAddStatus =
            SUBENCLSR_NICKNAME_ENCLSRNUM_ERR;
        retVal = SNNS_SUBENCLSR_ABSENT;
    }

    return retVal;
}

