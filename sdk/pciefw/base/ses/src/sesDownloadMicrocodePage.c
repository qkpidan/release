/***************************************************************************
 *                                                                         *
 *  (c) 2009-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesDownloadMicrocodePage.c
 *          Title:  Download microcode page handling implementation.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  March 26, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  04/12/22  KB    DCSG01179979: Update arguments in FW image validation
 *                  function
 *  02/11/22  MS    DCSG01136139: CSET Port DCSG01113470
 *                  Port Coverity defect fixes reported in Atlas1 4.6 stream
 *  05/22/17  BP    SCGCQ01350542: Cleaned up error checking in
 *                  sesGenericDownloadMicrocodeControlDiagPage().
 *  05/23/16  BP    SCGCQ01079106: Renamed callback function types.
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT elements to SCSI.
 *  03/28/16  BP    SCGCQ01046330: Added include for sspTCmdHandler.h.
 *  12/17/15  BP    SCGCQ00995324: Removed SES_MICROCODE_DIAG_PG #ifdef.
 *  12/09/15  BP    SCGCQ00983750: Changed capitalization on
 *                  DownloadMicrocode.
 *  11/11/15  BP    SCGCQ00949233: Reduced # of sub enclosures to one
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the functions to handle Download microcode page
 *  control and status requests.
 *-------------------------------------------------------------------------
 */
#include "sesGeneric.h"
#include "scsiCmdHandler.h"
#include "readWriteBuffer.h"

/**
 * @Name: sesIsMicrocodeValid()
 *
 * @Description: Vendor-specific sanity check for downloaded microcode.
 *
 * @param BufferId
 *
 * @retval #TRUE If microcode is found to be valid.
 * @retval #FALSE If microcode is found to be invalid.
 *
 *****************************************************************************/
BOOL sesIsMicrocodeValid( U8 BufferId )
{
    BOOL retval = rwBufferIsImageValid( BufferId, TRUE );

    return( retval );
}

/**
 * @Name:   sesGenericDownloadMicrocodeControlDiagPage()
 *
 * @Description: This function implements handling of download
 *             microcode control diagnostic page.
 *
 * @param PtrCmdData - Pointer to SCSI command context.
 *
 * @param PtrSESProcess - The pointer to the SES process
 *                      instance to which the download microcode
 *                      control page is written to.
 * @param PtrFrmBuf - The pointer to download microcode control
 *                  data that is written.
 * @param BufLength - The length of data in bytes in the
 *                  PtrFrmBuf.
 *
 * @retval #SES_DOWNLOAD_MICROCODE_PG_HANDLING_SUCCESS - The
 *     page has been handled. In case of error the status
 *     descriptor of the subenclosure is updated accordingly.
 * @retval #SES_DOWNLOAD_MICROCODE_PG_ILLEGAL_SUB_ENCLOSURE_ID -
 *     The subenclosure ID was invalid or unable to be accessed
 *     because an expected pointer was null.
 * @retval #SES_DOWNLOAD_MICROCODE_PG_HANDLING_ILLEGAL_LENGTH -
 *     The length of the data parameter is shorter than
 *     the download microcode control page fixed header of
 *     download microcode page.
 * @retval #SES_DOWNLOAD_MICROCODE_PG_ILLEGAL_GEN_COUNT - The
 *         generation count is illegal.
 *
 * @note The function has to be called with the intermediate
 *       data structure mutex lock taken.
 *       Also, the function returns from multiple locations.
 *
 *****************************************************************************/
SES_DOWNLOAD_MICROCODE_DIAG_PG_HANDLING_STATUS
                                sesGenericDownloadMicrocodeControlDiagPage(
                                PTR_SCSI_CMD_DATA PtrCmdData,
                                PTR_SES_PROCESS_DESC PtrSESProcess,
                                PU8 PtrFrmBuf,
                                U32 BufLength )
{
    PTR_SES_DOWNLOAD_MICROCODE_CONTROL_DIAG_PAGE_HDR ptrDownLoadMicroCodePg =
                (PTR_SES_DOWNLOAD_MICROCODE_CONTROL_DIAG_PAGE_HDR)PtrFrmBuf;
    SES_DOWNLOAD_MICROCODE_DIAG_PG_HANDLING_STATUS status
                                 = SES_DOWNLOAD_MICROCODE_PG_HANDLING_SUCCESS;
    U16 pageLength = 0;
    PTR_SES_SUB_ENCLOSURE_DESC ptrSubEnclosure = NULL;
    PTR_SES_DOWNLOAD_MICROCODE_CONTEXT ptrDownLoadMicroCodeCntxt = NULL;
    SES_DOWNLOAD_MICROCODE_STATUS downLoadMicroCodeStatus =
                                            SES_MICROCODE_FLASH_SUCCESS;
    U32 szMicroCodeDataInBytes = 0;
    U32 totalImageSize = 0;
    BOOL sendErrorDiagPage = FALSE;

    do
    {
        if( PtrSESProcess == NULL )
        {
            /* If PtrSESProcess is null then the diagnostic page
             * can't be populated. Just return an error status.  */
            status = SES_DOWNLOAD_MICROCODE_PG_ILLEGAL_SUB_ENCLOSURE_ID;
            sendErrorDiagPage = FALSE;
            break;
        }
        if( PtrSESProcess->PtrPrimEnclsr == NULL )
        {
            /* If the pointer to the primary subenclosure is invalid then
             * the diagnostic page can't be populated.  */
            status = SES_DOWNLOAD_MICROCODE_PG_ILLEGAL_SUB_ENCLOSURE_ID;
            sendErrorDiagPage = FALSE;
            break;
        }

        /* Ensure that the subenclosure ID is valid */
        if( (ptrDownLoadMicroCodePg == NULL) ||
            (PtrSESProcess->NumSubEnclosure <= ptrDownLoadMicroCodePg->SubEnclosureId) )
        {
            status = SES_DOWNLOAD_MICROCODE_PG_ILLEGAL_SUB_ENCLOSURE_ID;
            /* Return error in the microcode download context */
            sendErrorDiagPage = TRUE;
            break;
        }

        /* Check whether the pointer to the subenclosure ID is valid */
        ptrSubEnclosure = PtrSESProcess->PtrPrimEnclsr +
                    ptrDownLoadMicroCodePg->SubEnclosureId;
        if( ptrSubEnclosure == NULL )
        {
            /* Subenclosure is invalid */
            status = SES_DOWNLOAD_MICROCODE_PG_ILLEGAL_SUB_ENCLOSURE_ID;
            /* Return error in the microcode download context */
            sendErrorDiagPage = TRUE;
            break;
        }

        /* Parameter checking completed successfully */
        status = SES_DOWNLOAD_MICROCODE_PG_HANDLING_SUCCESS;
    } while (0);

    /* Check if there was an error and return error status */
    if( status != SES_DOWNLOAD_MICROCODE_PG_HANDLING_SUCCESS )
    {
        /* Send error diagnotic page if the sendErrorDiagPage flag is set */
        if( sendErrorDiagPage == TRUE )
        {
            ptrDownLoadMicroCodeCntxt = &PtrSESProcess->PtrPrimEnclsr->
                DownloadMicrocodeContext;
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicroCodeStatus
                        = SES_DOWNLOAD_MICROCODE_DIAG_PAGE_FIELD_ERROR;
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicrocodeAdditionalStatus
                        = SES_SUB_ENCLOSURE_ID_OFFSET;
        }

        return status;
    }

    /* Get pointer to the microcode download context */
    ptrDownLoadMicroCodeCntxt = &ptrSubEnclosure->DownloadMicrocodeContext;

    /* Get the number of actual microcode data. The last 2 bits of the buffer
     * length field give the pad size. */
    szMicroCodeDataInBytes = BYTE_SWAP( ptrDownLoadMicroCodePg->DataLength );

    /* Get the total image size */
    totalImageSize =  BYTE_SWAP( ptrDownLoadMicroCodePg->ImageLength );

    /* Check if 'image length' is good */
    if( totalImageSize > BYTE_SWAP( ptrDownLoadMicroCodeCntxt->
                                    DownLoadMicroCodeStatusDesc.MaxSizeMicroCode ) )
    {
        /* Image size is greater than max supported microcode size */

        ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
            DownloadMicroCodeStatus = SES_DOWNLOAD_MICROCODE_DIAG_PAGE_FIELD_ERROR;
        ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
            DownloadMicrocodeAdditionalStatus = SES_MICROCODE_IMAGE_SIZE_OFFSET;

        return( status );
    }

    /*  Check if 'buffer offset' is good.
     *  Buffer offset should be aligned on DWORD boundary.
     *  Buffer offset should not exceed microcode image length. */
    if( ( BYTE_SWAP( ptrDownLoadMicroCodePg->BufferOffset ) > totalImageSize ) ||
        ( BYTE_SWAP( ptrDownLoadMicroCodePg->BufferOffset ) % 4 ) )
    {
        /* Buffer offset is greater than image size */

        ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
            DownloadMicroCodeStatus = SES_DOWNLOAD_MICROCODE_DIAG_PAGE_FIELD_ERROR;
        ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
            DownloadMicrocodeAdditionalStatus = SES_BUFFER_OFFSET_FIELD_OFFSET;

        return( status );
    }

    /* Check if 'data length' is good */
    if( szMicroCodeDataInBytes > totalImageSize )
    {
        /* Data length is inconsistent with respect to Image length */
        ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
            DownloadMicroCodeStatus = SES_DOWNLOAD_MICROCODE_DIAG_PAGE_FIELD_ERROR;
        ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
            DownloadMicrocodeAdditionalStatus = SES_MICROCODE_DATA_LENGTH_OFFSET;

        return( status );
    }

    if( ( BYTE_SWAP( ptrDownLoadMicroCodePg->BufferOffset ) + szMicroCodeDataInBytes )
            > totalImageSize )
    {
        /* Data length is inconsistent with respect to Image length */
        ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
            DownloadMicroCodeStatus = SES_DOWNLOAD_MICROCODE_DIAG_PAGE_FIELD_ERROR;
        ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
            DownloadMicrocodeAdditionalStatus = SES_MICROCODE_DATA_LENGTH_OFFSET;

        return( status );
    }

    /* Is it a request to do a deferred microcode activate request? */
    if( ptrDownLoadMicroCodePg->Mode == SES_ACTIVATE_DEFERRED_MICROCODE )
    {
        /* Check if we had downloaded microcode previously with mode
         * 0x0E (SES_DOWNLOAD_MICROCODE_OFFSET_SAVE_DEFER_ACTIVATE).
         * Only if we had done so, the current request to activate
         * with the save and defer microcode will be treated as valid.
         * The flag 'DeferredMicroCodeSaved' is TRUE if a save and defer
         * activate microcode has been downloaded for the subenclosure. */
        if( ptrDownLoadMicroCodeCntxt->DeferredMicroCodeSaved == TRUE )
        {
            /* Valid deferred activate request */
            if( ptrDownLoadMicroCodeCntxt->PtrUseDownloadedMicrocode != NULL )
            {
                ptrSubEnclosure->DownloadMicrocodeContext.PtrUseDownloadedMicrocode(
                                    PtrCmdData,
                                    PtrSESProcess,
                                    ptrSubEnclosure,
                                    ptrDownLoadMicroCodePg->BufferId,
                                    ptrDownLoadMicroCodePg->Mode );
            }

            ptrDownLoadMicroCodeCntxt->DeferredMicroCodeSaved = FALSE;

        }
        else
        {
            /* There is no deferred microcode, but we got a request */
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicroCodeStatus
                = SES_PROCESSED_DEFERRED_ACTIVATE_WITHOUT_MICROCODE;
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicrocodeAdditionalStatus
                = 0x0;
        }

        return status;

    }

    /* Verify that the buffer has data at least equal to the download
     * microcode control diagnostic page header before we do any operation */
    if( BufLength <  sizeof( SES_DOWNLOAD_MICROCODE_CONTROL_DIAG_PAGE_HDR ) )
    {
        return SES_DOWNLOAD_MICROCODE_PG_HANDLING_ILLEGAL_LENGTH;
    }

    /* Check the generation code */
    if( BYTE_SWAP( ptrDownLoadMicroCodePg->GenCode ) != PtrSESProcess->GenerationCode )
    {
        /* Incorrect generation code */
        ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                        DownloadMicroCodeStatus
                    = SES_DOWNLOAD_MICROCODE_DIAG_PAGE_FIELD_ERROR;
        ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
            DownloadMicrocodeAdditionalStatus
                    = SES_GEN_CODE_FIELD_OFFSET;
        return SES_DOWNLOAD_MICROCODE_PG_ILLEGAL_GEN_COUNT;
    }

    /* Ensure that the page length field is correct */
    pageLength = BYTE_SWAP_SHORT( ptrDownLoadMicroCodePg->PageLength );
    if( ( pageLength + sizeof( ptrDownLoadMicroCodePg->PageCode ) +
          sizeof( ptrDownLoadMicroCodePg->SubEnclosureId ) +
          sizeof( ptrDownLoadMicroCodePg->PageLength ) ) != BufLength )
    {
        /* The pageLength and buffer length does not match */
        ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
            DownloadMicroCodeStatus
                    = SES_DOWNLOAD_MICROCODE_DIAG_PAGE_FIELD_ERROR;
        ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
            DownloadMicrocodeAdditionalStatus
                    = SES_PAGE_LENGTH_OFFSET;
        return status;
    }


    /* Check if there is a download in progress */
    if( ptrDownLoadMicroCodeCntxt->DownLoadInProgressFlag == TRUE )
    {
        /* We need to check the various fields of the download status
         * descriptor for consistency */
        if( ptrDownLoadMicroCodeCntxt->Mode != ptrDownLoadMicroCodePg->Mode )
        {
            /* The mode is inconsistent */
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicroCodeStatus
                    = SES_DOWNLOAD_MICROCODE_DIAG_PAGE_FIELD_ERROR;
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicrocodeAdditionalStatus
                    = SES_MODE_FIELD_OFFSET;
            return status;
        }

        /* We need to check if the buffer ID is as expected */
        if( ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
            ExpectedBufferId != ptrDownLoadMicroCodePg->BufferId )
        {
            /* The buffer ID is inconsistent */
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicroCodeStatus
                = SES_DOWNLOAD_MICROCODE_DIAG_PAGE_FIELD_ERROR;
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicrocodeAdditionalStatus
                = SES_BUFFER_ID_FIELD_OFFSET;
            return status;
        }

        /* We need to check if the offset is as expected */
        if( ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
            ExpectedBufferOffset != ptrDownLoadMicroCodePg->BufferOffset )
        {
            /* The buffer offset is inconsistent */
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicroCodeStatus
                = SES_DOWNLOAD_MICROCODE_DIAG_PAGE_FIELD_ERROR;
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicrocodeAdditionalStatus
                = SES_BUFFER_OFFSET_FIELD_OFFSET;
            return status;
        }

    }
    else
    {
        /* This is a first download microcode request which may be followed by
         * more download microcode control pages. Now is a good time to check if
         * the mode of download microcode is supported. */
        if( ptrSubEnclosure->DownloadMicrocodeContext.PtrIsModeSupported != NULL )
        {
            BOOL isModeSupported;

            isModeSupported = ptrSubEnclosure->DownloadMicrocodeContext.
                PtrIsModeSupported(
                    PtrSESProcess,
                    ptrSubEnclosure,
                    ptrDownLoadMicroCodePg->BufferId,
                    totalImageSize,
                    ptrDownLoadMicroCodePg->Mode);

            if( isModeSupported == FALSE )
            {
                /* The mode is unsupported */
                ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                    DownloadMicroCodeStatus
                        = SES_DOWNLOAD_MICROCODE_DIAG_PAGE_FIELD_ERROR;
                ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                    DownloadMicrocodeAdditionalStatus
                        = SES_MODE_FIELD_OFFSET;
                return status;
            }
        }

        /* Go ahead with the download; update mode in context. */
        ptrSubEnclosure->DownloadMicrocodeContext.Mode =
            ptrDownLoadMicroCodePg->Mode;
    }


    /* Everything is good; flash the data */
    if( ptrSubEnclosure->DownloadMicrocodeContext.
        PtrDownLoadMicroCodeValidateAndFlash != NULL )
    {
        downLoadMicroCodeStatus =
        ptrSubEnclosure->DownloadMicrocodeContext.
            PtrDownLoadMicroCodeValidateAndFlash(
                                    PtrCmdData,
                                    PtrSESProcess,
                                    ptrSubEnclosure,
                                    ptrDownLoadMicroCodePg->BufferId,
                                    BYTE_SWAP( ptrDownLoadMicroCodePg->BufferOffset ),
                                    szMicroCodeDataInBytes,
                                    totalImageSize);
    }


    if( downLoadMicroCodeStatus == SES_MICROCODE_FLASH_SUCCESS )
    {
        U32 expectedBufferOffset =
        BYTE_SWAP(
            ptrSubEnclosure->DownloadMicrocodeContext.
            DownLoadMicroCodeStatusDesc.ExpectedBufferOffset
                );

        /* Increment the expected buffer offset */
        expectedBufferOffset += szMicroCodeDataInBytes;

        /* Update the fields in the context data */
        ptrSubEnclosure->DownloadMicrocodeContext.
            DownLoadMicroCodeStatusDesc.ExpectedBufferId
            = ptrDownLoadMicroCodePg->BufferId;
        /* Update the expected offset */
        ptrSubEnclosure->DownloadMicrocodeContext.
            DownLoadMicroCodeStatusDesc.ExpectedBufferOffset
            = BYTE_SWAP( expectedBufferOffset );

        /* Verify the entire microcode image has been sent
         * or there is more to come in successive Download
         * Microcode control page request(s) */
        if( expectedBufferOffset <
            BYTE_SWAP( ptrDownLoadMicroCodePg->ImageLength ) )
        {
            /* We will be getting more microcode data in successive
             * Download Microcode control page request(s) */
            ptrSubEnclosure->DownloadMicrocodeContext.
                DownLoadMicroCodeStatusDesc.DownloadMicroCodeStatus
                = SES_DOWNLOAD_MICROCODE_IN_PROGRESS;

            ptrDownLoadMicroCodeCntxt->DownLoadInProgressFlag = TRUE;
        }
        else
        {
            BOOL isModeOK;

            /* This was the last microcode data chunk that we received */
            ptrDownLoadMicroCodeCntxt->DownLoadInProgressFlag = FALSE;

            /* Verify microcode checksum */
            if( !sesIsMicrocodeValid( ptrDownLoadMicroCodePg->BufferId ) )
            {
                ptrDownLoadMicroCodeCntxt->
                    DownLoadMicroCodeStatusDesc.DownloadMicroCodeStatus =
                    SES_DOWNLOAD_MICROCODE_IMAGE_ERROR;

                ptrDownLoadMicroCodeCntxt->
                    DownLoadMicroCodeStatusDesc.
                    DownloadMicrocodeAdditionalStatus = 0;

                return( status );
            }

            /* Set the status based on the mode */
            if( ptrDownLoadMicroCodePg->Mode ==
                SES_DOWNLOAD_MICROCODE_OFFSET_ACTIVATE )
            {
                /* This is mode 0x06. We will use the microcode after we respond
                 * to the status request */
                ptrSubEnclosure->DownloadMicrocodeContext.
                    DownLoadMicroCodeStatusDesc.DownloadMicroCodeStatus
                = SES_STANDALONE_USE_MICROCODE_NEXT_HARD_RESET_POWER_ON_STATUS_RESPONSE;
            }
            else
            if( ptrDownLoadMicroCodePg->Mode ==
                SES_DOWNLOAD_MICROCODE_OFFSET_SAVE_ACTIVATE )
            {
                /* This is mode 0x07. We will use the microcode when we
                 * are powered-up/reset. */
                ptrSubEnclosure->DownloadMicrocodeContext.
                    DownLoadMicroCodeStatusDesc.DownloadMicroCodeStatus
                    = SES_STANDALONE_USE_MICROCODE_NEXT_HARD_RESET_POWER_ON;
            }
            else
            if( ptrDownLoadMicroCodePg->Mode ==
                SES_DOWNLOAD_MICROCODE_OFFSET_SAVE_DEFER_ACTIVATE )
            {
                /* This mode is 0xE. We have saved the microcode and will
                 * use the same when we receive a download microcode control
                 * page request with mode 0xF.
                 * Make the differed microcode down complete flag to TRUE.
                 * This flag is checked when a deferred microcode activate
                 * request is received. */
                ptrSubEnclosure->DownloadMicrocodeContext.DeferredMicroCodeSaved
                    = TRUE;
                ptrSubEnclosure->DownloadMicrocodeContext.
                    DownLoadMicroCodeStatusDesc.DownloadMicroCodeStatus
                    = SES_STANDALONE_USE_MICROCODE_DEFERRED_NEXT_HARD_RESET_POWER_ON;
            }

            /* For mode == 0xE update the platform about the mode of the
             * microcode that has been downloaded and saved. The platform will
             * take the actions it needs to take. */
            if( ptrSubEnclosure->DownloadMicrocodeContext.PtrUseDownloadedMicrocode != NULL &&
                ptrDownLoadMicroCodePg->Mode == SES_DOWNLOAD_MICROCODE_OFFSET_SAVE_DEFER_ACTIVATE )
            {
                isModeOK = ptrSubEnclosure->DownloadMicrocodeContext.
                    PtrUseDownloadedMicrocode(
                                    PtrCmdData,
                                    PtrSESProcess,
                                    ptrSubEnclosure,
                                    ptrDownLoadMicroCodePg->BufferId,
                                    ptrDownLoadMicroCodePg->Mode
                                    );

                if( isModeOK == FALSE )
                {
                    /* The platform didnt expect the mode parameter passed */
                    ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                    DownloadMicroCodeStatus
                        = SES_DOWNLOAD_MICROCODE_DIAG_PAGE_FIELD_ERROR;
                    ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                        DownloadMicrocodeAdditionalStatus
                        = SES_MODE_FIELD_OFFSET;
                    return status;
                }
            }
        }

    }
    else
    {
        /* Flashing function failure, check the return type and update status */
        if( downLoadMicroCodeStatus == SES_INVALID_BUFFER_ID )
        {
            /* The buffer ID is not valid */
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicroCodeStatus
            = SES_DOWNLOAD_MICROCODE_DIAG_PAGE_FIELD_ERROR;
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicrocodeAdditionalStatus
            = SES_BUFFER_ID_FIELD_OFFSET;
        }
        else
        if( downLoadMicroCodeStatus == SES_INVALID_MICROCODE_SIZE )
        {
            /* The size of microcode data in the chunck is not valid */
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicroCodeStatus
            = SES_DOWNLOAD_MICROCODE_DIAG_PAGE_FIELD_ERROR;
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicrocodeAdditionalStatus
            = SES_MICROCODE_DATA_LENGTH_OFFSET;
        }
        else
        if( downLoadMicroCodeStatus == SES_INVALID_OFFSET )
        {
            /* The buffer ID offset where we wish to write is not valid */
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicroCodeStatus
            = SES_DOWNLOAD_MICROCODE_DIAG_PAGE_FIELD_ERROR;
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicrocodeAdditionalStatus
            = SES_BUFFER_OFFSET_FIELD_OFFSET;
        }
        else
        if( downLoadMicroCodeStatus == SES_INVALID_TOTAL_MICROCODE_IMAGE_SIZE )
        {
            /* The microcode image is bigger than what we can handle */
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicroCodeStatus
            = SES_DOWNLOAD_MICROCODE_DIAG_PAGE_FIELD_ERROR;
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicrocodeAdditionalStatus
            = SES_MICROCODE_IMAGE_SIZE_OFFSET;
        }
        else
        if( downLoadMicroCodeStatus == SES_MICROCODE_IMAGE_ERROR )
        {
            /* The microcode image is bigger than what we can handle */
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicroCodeStatus
            = SES_DOWNLOAD_MICROCODE_IMAGE_ERROR;
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicrocodeAdditionalStatus
            = 0x0;
        }
        else
        if( downLoadMicroCodeStatus == SES_MICROCODE_TIMEOUT )
        {
            /* A timeout occured while waiting for the next chunk
             * of microcode data in successive download microcode
             * control page request */
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicroCodeStatus
            = SES_DOWNLOAD_MICROCODE_TIMEOUT_OCCURED;
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicrocodeAdditionalStatus
            = 0x0;
        }
        else
        if( downLoadMicroCodeStatus == SES_INTERNAL_ERROR_NO_BACKUP_IMAGE )
        {
            /* An internal error occured while downloading and saving
             * microcode data. We do not have a backup image left to
             * boot up with */
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicroCodeStatus
            = SES_DOWNLOAD_MICROCODE_INTERNAL_ERROR_NO_BACKUP_ROM;
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicrocodeAdditionalStatus
            = 0x0;
        }else
        if( downLoadMicroCodeStatus == SES_INTERNAL_ERROR_BACKUP_IMAGE_OK )
        {
            /* An internal error occured while downloading and saving
             * microcode data. We do have a backup image left to
             * boot up with */
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicroCodeStatus
            = SES_DOWNLOAD_MICROCODE_INTERNAL_ERROR_BACKUP_ROM_OK;
            ptrDownLoadMicroCodeCntxt->DownLoadMicroCodeStatusDesc.
                DownloadMicrocodeAdditionalStatus
            = 0x0;
        }
    }

    return status;
}


/**
 * @Name:   sesGenericComputeDownLoadMicroCodeStatusPgFrameSize()
 *
 * @Description: This function computes the size of the SES
 *             download microcode status diagnostic page for a
 *             SES process.
 *
 * @param PtrSESProcess - The pointer to the SES process
 *                      instance whose SES download microcode status
 *                      diagnostic page size is to be computed.
 * @return A value of type U32 that specifies the size of the of
 *         the download microcode status diagnostic page of the SES process.
 *
 *****************************************************************************/
static U32 sesGenericComputeDownLoadMicroCodeStatusPgFrameSize(
                                        PTR_SES_PROCESS_DESC PtrSESProcess)
{
    U32 size = sizeof( SES_DOWNLOAD_MICROCODE_STATUS_HEADER );

    /* The remaining status page is the download microcode status descriptor
     * for each subenclosure */
    size += sizeof( SES_DOWNLOAD_MICROCODE_STATUS_DESC ) *
                                        PtrSESProcess->NumSubEnclosure;
    return size;
}


/**
 * @Name:   sesGenericCreateDownLoadMicroCodeStatusDiagPg()
 *
 * @Description: This function implements traversal of the
 *             intermediate data structure describing the SES
 *             domain and copying the download microcode status
 *             descriptor of each subenclosure in the domain.
 *
 * @param PtrSESProcess - The pointer to the SES process
 *                      instance whose SES download microcode
 *                      status diagnostic page is to be
 *                      generated.
 * @param PtrDiagPgSz - The pointer into a U32 variable using
 *                    which the size of the download microcode
 *                    status diag page is returned. This value
 *                    is used for transmitting the response.
 * @param PPtrFunc - Pointer to platform dependent function to
 *                 reboot using the downloaded microcode. If no
 *                 reboot is needed the value at pointer is not
 *                 updated.
 * @param PPtrSubEnclosure - Pointer to subenclosure to which
 *                         microcode has been downloaded. If no
 *                         reboot is needed the value at pointer
 *                         is not updated.
 * @param PtrBufferId - Pointer to the buffer ID of sub
 *                    enclosure using which the reboot has to be
 *                    done.If no reboot is needed the value at
 *                    pointer is not updated.
 * @return A pointer to the buffer holding the download
 *         microcode status page.
 *
 * @note The memory allocated in the function is released by
 *       caller after the SSP Traget module transmits the data
 *       to the initiator.
 *       The function has to be called with the intermediate
 *       data structure mutex lock taken.
 *       This function has multiple returns.
 *
 *****************************************************************************/
PU8 sesGenericCreateDownLoadMicroCodeStatusDiagPg(
                            PTR_SES_PROCESS_DESC PtrSESProcess,
                            PU32 PtrDiagPgSz,
                            PTR_SES_REBOOT_TO_DOWNLOADED_MICROCODE_FUNC *PPtrFunc,
                            PTR_SES_SUB_ENCLOSURE_DESC *PPtrSubEnclosure,
                            PU32 PtrBufferId )
{
    PTR_SES_DOWNLOAD_MICROCODE_STATUS_HEADER
        ptrDownloadMicrocodeStatusPg = NULL;
    PU8 ptrTempBufDownloadMicrocodeStatusPg = NULL;
    PU8 ptrFrmBuf = NULL;
    /* Compute the size of the configuration diagnostic page of SES domain */
    U32 frameSz =
        sesGenericComputeDownLoadMicroCodeStatusPgFrameSize(PtrSESProcess);

    /* Allocate the buffer to copy the page */
    ptrFrmBuf = (PU8)calloc(frameSz,1);
    if( ptrFrmBuf == NULL)
    {
        return NULL;
    }

    /* Update size of page */
    *PtrDiagPgSz = frameSz;

    /* Assign the buffer to the download microcode status page header pointer */
    ptrDownloadMicrocodeStatusPg =
                        (PTR_SES_DOWNLOAD_MICROCODE_STATUS_HEADER)ptrFrmBuf;

    /* Assign the fixed header data */
    ptrDownloadMicrocodeStatusPg->PageCode = SES_DOWNLOAD_MICROCODE_DIAG_PG;
    ptrDownloadMicrocodeStatusPg->NumSecondarySubEnclosures
                                        = PtrSESProcess->NumSubEnclosure - 1;
    ptrDownloadMicrocodeStatusPg->PageLength =
      BYTE_SWAP_SHORT( frameSz - ( sizeof(ptrDownloadMicrocodeStatusPg->PageCode)
              +   sizeof(ptrDownloadMicrocodeStatusPg->NumSecondarySubEnclosures)
              +   sizeof(ptrDownloadMicrocodeStatusPg->PageLength)) );
    ptrDownloadMicrocodeStatusPg->GenerationCount =
                                    BYTE_SWAP( PtrSESProcess->GenerationCode );

    /* Point the temporary pointer to buffer position where
     * the data is to be copied */
    ptrTempBufDownloadMicrocodeStatusPg = ptrFrmBuf +
                                sizeof( SES_DOWNLOAD_MICROCODE_STATUS_HEADER );

    /* Copy the subenclosure's download microcode status descriptor */
    if( PtrSESProcess->PtrPrimEnclsr != NULL )
    {
        memcpy( ptrTempBufDownloadMicrocodeStatusPg,
                &PtrSESProcess->PtrPrimEnclsr->DownloadMicrocodeContext.
                DownLoadMicroCodeStatusDesc,
                sizeof( SES_DOWNLOAD_MICROCODE_STATUS_DESC ));

        /* Increment pointer to buffer */
        ptrTempBufDownloadMicrocodeStatusPg +=
            sizeof( SES_DOWNLOAD_MICROCODE_STATUS_DESC );

        /* If status is 0x10 for any of the subenclosure status descriptor
         * we will be needing to reboot after returning status */
        if( PtrSESProcess->PtrPrimEnclsr->DownloadMicrocodeContext.
                DownLoadMicroCodeStatusDesc.DownloadMicroCodeStatus ==
            SES_STANDALONE_USE_MICROCODE_NEXT_HARD_RESET_POWER_ON_STATUS_RESPONSE )
        {
            *PPtrFunc = PtrSESProcess->PtrPrimEnclsr->DownloadMicrocodeContext.
                PtrUseDownloadedMicrocode;
            *PtrBufferId = PtrSESProcess->PtrPrimEnclsr->DownloadMicrocodeContext.
                DownLoadMicroCodeStatusDesc.ExpectedBufferId;
            *PPtrSubEnclosure = PtrSESProcess->PtrPrimEnclsr;
        }

        /* After having framed the response, reset fields of status descriptor if
         * the download microcode status is greater than interim status.
         * NOTE: Certain platform may want to change this policy if the want to use
         * codes that are not yet defined in the spec. */
        if( PtrSESProcess->PtrPrimEnclsr->DownloadMicrocodeContext.
                    DownLoadMicroCodeStatusDesc.DownloadMicroCodeStatus >
            SES_DOWNLOAD_MICROCODE_UPDATING_DEFERRED_MICROCODE )
        {
            PtrSESProcess->PtrPrimEnclsr->DownloadMicrocodeContext.
                    DownLoadMicroCodeStatusDesc.ExpectedBufferOffset = 0;
            PtrSESProcess->PtrPrimEnclsr->DownloadMicrocodeContext.
                    DownLoadMicroCodeStatusDesc.ExpectedBufferId = 0;
            PtrSESProcess->PtrPrimEnclsr->DownloadMicrocodeContext.
                    DownLoadMicroCodeStatusDesc.DownloadMicrocodeAdditionalStatus = 0;
            PtrSESProcess->PtrPrimEnclsr->DownloadMicrocodeContext.
                    DownLoadMicroCodeStatusDesc.DownloadMicroCodeStatus = 0;
        }
    }

    return ptrFrmBuf;
}

