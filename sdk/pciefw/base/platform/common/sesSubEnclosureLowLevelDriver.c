/***************************************************************************
 *                                                                         *
 *  (c) 2009-2016 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesSubEnclosureLowLevelDriver.c
 *          Title:  SES low level (platform level) driver for sub enclosures.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  April 02, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  05/06/16  BP    SCGCQ01081915: Added include for scsiPlatform.h.
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT elements to SCSI.
 *  02/04/16  KAM   SCGCQ01024853: Remove reference to rwBufferIsBootId()
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the low level function implementation for the
 * sub enclosures in the SES domain.
 *-------------------------------------------------------------------------
 */


#include "haliApi.h"
#include "sesSubEnclosureLowLevelDriver.h"
/*
 * In the eval board platform we
 * are using functions exported
 * by SCSI command handler
 */
#include "scsiCmdHandler.h"
/*
 * we use the api from readWritebuffer.h
 * to get the boot region Id.
 */
#include "readWriteBuffer.h"
#include "scsiPlatform.h"

/*
 * Array holding the valid modes that are supported by platform
 */
U8 gSupportedDownloadMicrocodeModes[] = {
    SES_LOW_LEVEL_DOWNLOAD_MICROCODE_OFFSET_ACTIVATE,
    SES_LOW_LEVEL_DOWNLOAD_MICROCODE_OFFSET_SAVE_ACTIVATE,
    SES_LOW_LEVEL_DOWNLOAD_MICROCODE_OFFSET_SAVE_DEFER_ACTIVATE,
    SES_LOW_LEVEL_ACTIVATE_DEFERRED_MICROCODE
};

/**
 * @Name:   sesPlatfromSpecificValidateDownloadMicrocodeMode()
 *
 * @Description: The function is called by the SES framework to
 *             validate that the platform supports the given
 *             download microcode mode for the subencloaure and
 *             buffer id combination.
 *
 * @param SubEnclosureId - The sub enclosure for which the
 *                       function is being invoked.
 * @param BufferId - Buffer id of sub enclosure that is to be
 *                 written with downloaded microcode.
 * @param Mode - The mode in which the microcode has to be
 *             downloaded.
 *
 * @retval #TRUE - The mode is supported by platform.
 * @retval #FALSE -  The mode is not supported by the platform.
 *
 *****************************************************************************/
BOOL sesPlatfromSpecificValidateDownloadMicrocodeMode( U8 SubEnclosureId,
                                                     U8 BufferId,
                                                     U8 Mode
                                                     )
{
    U32 counter;
    BOOL isModeSupported = FALSE;

    /*
    * Traverse through array of modes supported and check if the
    * requested mode is supported.
    */
    for( counter = 0; counter < sizeof( gSupportedDownloadMicrocodeModes );
         counter++ )
    {
        if( Mode == gSupportedDownloadMicrocodeModes[counter] )
        {
            isModeSupported = TRUE;
        }
    }

    return isModeSupported;
}

/**
 * @Name:   sesReboot()
 *
 * @Description: The function is called by the SES framework to
 *             reboot based on the
 *             mode being passed.
 *
 * @param PtrCmdData - Pointer to SCSI command context.
 * @param SubEnclosureId - The sub enclosure for which the
 *                       function is being invoked.
 * @param BufferId - Buffer id of sub enclosure that has been
 *                 updated.
 * @param Mode - The mode which the buffer updating has taken
 *             place.
 *
 * @retval #TRUE - The mode is valid and expected by platform.
 * @retval #FALSE -  The mode is invalid and is not expected by
 *         platform.
 *
 *****************************************************************************/
BOOL sesReboot( PTR_SCSI_CMD_DATA PtrCmdData,
                U8 SubEnclosureId,
                U8 BufferId,
                U8 Mode )
{
    BOOL result = TRUE;
    BOOL sendGoodResponse = TRUE;

    /*
     * This call reboots the system based on the Mode. System doesnt reboot
     * for Mode == 0xE.
     */
    result = scsiCmdPostMicroCodeUpdateHandler(PtrCmdData,
                                               Mode,
                                               BufferId,
                                               sendGoodResponse);

    return result;
}

/**
 * @Name:   sesPlatformSpecificDownloadAndFlash()
 *
 * @Description: The function is called by the SES framework to
 *             download the microcode data from host after
 *             validating the buffer id and offset. After
 *             downloading the microcode data the same is
 *             flashed.
 *
 * @param PtrCmdData - The SCSI command context in which to download data.
 *
 * @param SubEnclosureId - The sub enclosure for which the
 *                       function is being invoked.
 * @param BufferId - Buffer id of sub enclosure that has to be
 *                 updated.
 * @param BufferOffset - The offset at which updation of
 *                     microcode has to be done.
 * @param SzMicroCodeDataInBytes - The size of the microcode
 *                               data to be downloaded and
 *                               flashed.
 *
 * @retval #SES_MICROCODE_LOW_LEVEL_FLASH_SUCCESS - Download and
 *         flash success.
 * @retval #SES_MICROCODE_LOW_LEVEL_IMAGE_ERROR - Microcode
 *         image error.
 * @retval #SES_MICROCODE_LOW_LEVEL_TIMEOUT - Microcode timeout
 *         occured.
 * @retval #SES_INTERNAL_LOW_LEVEL_ERROR_NO_BACKUP_IMAGE -
 *         Internal error occured during downloading no backup
 *         image
 * @retval #SES_INTERNAL_LOW_LEVEL_ERROR_BACKUP_IMAGE_OK -
 *         Internal error but image safe hard reset power on
 *         OK.
 * @retval #SES_INVALID_LOW_LEVEL_BUFFER_ID - Invalid buffer id.
 * @retval #SES_INVALID_LOW_LEVEL_MICROCODE_SIZE - Invalid size
 *  of microcode data chunk.
 * @retval #SES_INVALID_LOW_LEVEL_TOTAL_MICROCODE_IMAGE_SIZE -
 *         Invalid total microcode image size.
 * @retval #SES_LOW_LEVEL_INVALID_OFFSET - Invalid offset
 *         specified.
 * @note The call to function can be time intensive as it
 *       downloads, erases buffer(if BufferOffset == 0) and
 *       writes flash starting at BufferOffset.
 *
 *****************************************************************************/
SES_LOW_LEVEL_DOWNLOAD_MICROCODE_STATUS sesPlatformSpecificDownloadAndFlash(
                                    PTR_SCSI_CMD_DATA PtrCmdData,
                                    U32 SubEnclosureId,
                                    U32 BufferId,
                                    U32 BufferOffset,
                                    U32 SzMicroCodeDataInBytes
                                    )
{
    SES_LOW_LEVEL_DOWNLOAD_MICROCODE_STATUS status =
                                    SES_LOW_LEVEL_MICROCODE_FLASH_SUCCESS;
    SCSI_CMD_STATUS scsiStatus;

    scsiStatus = scsiCmdDownloadAndWriteDataToBuffer(PtrCmdData,
                                   SCSI_MAX_RD_WRT_BUF_SIZE,
                                   BufferId,
                                   BufferOffset,
                                   SES_LOW_LEVEL_DOWNLOAD_MICROCODE_DATA_OFFSET,
                                   SzMicroCodeDataInBytes);
    if( scsiStatus == SCSI_STATUS_CMD_SCSI_CDB_INVALID )
    {
        /*
        * Currently the low level API is able to check only if
        * buffer id is valid. If we have this response we say that
        * buffer id is invalid.
        */
        status = SES_LOW_LEVEL_INVALID_BUFFER_ID;
    }
    else
    if( scsiStatus != SCSI_STATUS_CMD_SUCCESS )
    {
        /**
         *  Fix for SCGCQ00082423. See notes on defect for details.
         */
        /* status = SES_LOW_LEVEL_INTERNAL_ERROR_NO_BACKUP_IMAGE; */
        status = SES_LOW_LEVEL_INTERNAL_ERROR_BACKUP_IMAGE_OK;
    }
    return status;
}

/*
 * Declare array to send the data
 */
static U8 gStringInSimulationArray[] = "We have implemented String In Diagnostic Page";

/**
 * @Name:   sesPlatformSpecificGetStringInDataSize()
 *
 * @Description: The platform specific function is called by the Top Level
 *             Driver for string in diagnostic page handler to inform the data size.
 *
 * @return Size of String In Data.
 *
 * @note This code is for simulation purpose only.
 *
 *****************************************************************************/
U16 sesPlatformSpecificGetStringInDataSize(void)
{
    return sizeof(gStringInSimulationArray);
}

/**
 * @Name:   sesPlatformSpecificGetStringInData()
 *
 * @Description: The function is called by the SES TLD's for the sting in
 *              diagnostic page handler to populate the data into page.
 *
 * @param PtrSESProcessDesc - The pointer to the SES process
 *                          descriptor.
 * @param PtrData - Buffer to upload a data.
 *
 * @note This code is for simulation purpose only.
 *
 *****************************************************************************/
void sesPlatformSpecificGetStringInData
                (SES_PROCESS_DESC *PtrSESProcessDesc,
                 PU8 PtrData)
{
     memcpy( PtrData, gStringInSimulationArray, sizeof(gStringInSimulationArray) );
}


/**
 * @Name:   sesPlatformSpecificProcessStringOutData()
 *
 * @Description: The function is called by the SES framework's
 *             string out diagnostic page handler to procees the data
 *             from application client.
 *
 * @param PtrSESProcessDesc - The pointer to the SES process
 *                          descriptor.
 * @param PtrData - Buffer containing data to download.
 * @param DataFrameSize - The size of the received data frame.
 *
 * @note This code is for simulation purpose only.
 *
 *****************************************************************************/
void sesPlatformSpecificProcessStringOutData(
                 PTR_SES_PROCESS_DESC PtrSESProcessDesc,
                 PU8 PtrData,
                 U16 DataFrameSize )
{
    if( DataFrameSize < sizeof(gStringInSimulationArray) )
    {
        memcpy( gStringInSimulationArray, PtrData, DataFrameSize );
        memset( &gStringInSimulationArray[DataFrameSize], ' ',
            sizeof(gStringInSimulationArray) - DataFrameSize );
    }
    else
    {
        memcpy( gStringInSimulationArray, PtrData, sizeof(gStringInSimulationArray) );
    }
}

/**
 * @Name:   sesPlatformSpecificStoreNicknamePersistent()
 *
 * @Description: The vendor specific function is called by the SES framework's
 *             sub enclosure nickname control diagnostic page handler to store
 *             data persistently.
 *
 * @param SubEnclsrId - Sub Encosure Identifier
 * @param PtrNickname - Pointer which hold the nick name of sub enclosure
 * @param NicknameLangCode - Language Element code.
 * @param PtrRetryAttempts - Number of attempts the hardware tried to write on
 *                        persistent medium in case of error.
 *
 * @retval #SNNS_NO_ERROR - Operation completed successfully.
 * @retval #SNNS_INTERNAL_ERROR_NN_LOST - Corruption occurs while
 *                                                  storing the nickname.
 * @retval #SNNS_INTERNAL_ERROR_PREVIOUS_NN_PRESERVED - Not able to modify
 *                                                      nickname.
 *
 *****************************************************************************/
SES_SUBENCLSR_NICKNAME_STATUS
sesPlatformSpecificStoreNicknamePersistent( U8 SubEnclsrId,
                                            PU8 PtrNickname,
                                            U16 NicknameLangCode,
                                            PU16 PtrRetryAttempts )
{
    PU8 ptrPGData = NULL;
    U16 dataSz = 0;
    HALI_CFG_STATUS status;
    PTR_HALI_CFG_USER_PAGE ptrNicknamePg = NULL;
    PTR_SES_SUBENCLSR_NICKNAME_DATA ptrNicknameData = NULL;
    SES_SUBENCLSR_NICKNAME_STATUS retVal;
    U8 retryAttempts = 0;

    retVal = SNNS_INTERNAL_ERROR_PREVIOUS_NN_PRESERVED;

    dataSz = sizeof(ptrNicknameData->NickName) + sizeof(ptrNicknameData->
             LanguageCode) + sizeof(HALI_CFG_PAGE_VISIBLE_HEADER);

    /*
     * Data size should be multiple of 4 to perform haliCfgWrite
     */
    if( dataSz % CFG_WRITE_MULTIPLE_CONSTANT != 0 )
    {
        dataSz = dataSz + (CFG_WRITE_MULTIPLE_CONSTANT -
                (dataSz % CFG_WRITE_MULTIPLE_CONSTANT));
    }
    ptrPGData = (PU8)calloc( dataSz, 1 );

    /* Construct a Page for nickname in persistent region */
    if( ptrPGData != NULL )
    {
        ptrNicknamePg = (PTR_HALI_CFG_USER_PAGE)ptrPGData;
        ptrNicknamePg->VisibleHdr.PageLength = dataSz;
        ptrNicknamePg->VisibleHdr.PageId = SUBENCLSR_NN_PG_ID;
        ptrNicknameData =
            (PTR_SES_SUBENCLSR_NICKNAME_DATA)ptrNicknamePg->PageData;
        ptrNicknameData->LanguageCode = NicknameLangCode;

        /* Write the nickname from byte 6 to 37 */
        memcpy( ptrNicknameData->NickName, PtrNickname,
                    sizeof(ptrNicknameData->NickName ) );
        /*
         * Retry till Write Attempts if writing on persistent region fails
         */
         do
         {
            status = haliCfgWrite(ptrNicknamePg);
            if( status == HALI_CFG_SUCCESS )
            {
                retVal = SNNS_NO_ERROR;
                break;
            }
            retryAttempts++;
         }while( retryAttempts < NN_PERSISTENT_WRITE_RETRY_ATTEMPTS );

        *PtrRetryAttempts = retryAttempts;
        free(ptrPGData);
    }
    return retVal;
}


/**
 * @Name:   sesPlatformSpecificReadNicknamePersistent()
 *
 * @Description: The vendor specific function is called by the TLD of sub
 *             enclosure nickname status diagnostic page handler to read
 *             data from persistent storage.
 *
 * @param SubEnclsrId - Sub Encosure Identifier
 * @param PtrNickname - Pointer where the nick name of sub enclosure will be
 *                      updated
 * @param PtrNicknameLangCode - Pointer in which Language Element code is updated.
 *
 * @retval #SNNS_NO_ERROR - Operation compleated successfully.
 * @retval #SNNS_INTERNAL_ERROR_NN_LOST - Operation is not able to store the
 *                                                   nickname.
 *
 *****************************************************************************/
SES_SUBENCLSR_NICKNAME_STATUS
sesPlatformSpecificReadNicknamePersistent(
                                            U8 SubEnclsrId,
                                            PU8 PtrNickname,
                                            PU16 PtrNicknameLangCode )
{
    PTR_HALI_CFG_USER_PAGE ptrNicknamePg = NULL;
    HALI_CFG_STATUS status;
    SES_SUBENCLSR_NICKNAME_STATUS retVal;
    PTR_SES_SUBENCLSR_NICKNAME_DATA ptrNicknameData = NULL;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_PAGE_VISIBLE_HEADER visibleHdr = {0};

    retVal = SNNS_INTERNAL_ERROR_NN_LOST;

    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR;

    status = haliCfgReadBuffered(HALI_CFG_ANY_REGION,
                                 SUBENCLSR_NN_PG_ID,
                                 offsetRdFlag,
                                 (PU8)&visibleHdr,
                                 sizeof(HALI_CFG_PAGE_VISIBLE_HEADER),
                                 NULL);

    if( (status == HALI_CFG_SUCCESS) || (status == HALI_CFG_OVERFLOW) )
    {
        ptrNicknamePg = haliMalloc( HALI_MEMORY_ID_IMEM, visibleHdr.PageLength );

        if( ptrNicknamePg != NULL )
        {
            status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                          SUBENCLSR_NN_PG_ID,
                                          offsetRdFlag,
                                          (PU8)ptrNicknamePg,
                                          visibleHdr.PageLength,
                                          NULL );

            if( status == HALI_CFG_SUCCESS )
            {
                ptrNicknameData = (PTR_SES_SUBENCLSR_NICKNAME_DATA)
                                    ptrNicknamePg->PageData;

                *PtrNicknameLangCode = ptrNicknameData->LanguageCode;

                /* Write the nickname from byte 6 to 37 */
                memcpy(PtrNickname, ptrNicknameData->NickName,
                       sizeof(ptrNicknameData->NickName));

                retVal = SNNS_NO_ERROR;
            }
        }

    }

    /* Freeing config page buffer */
    if( ptrNicknamePg != NULL )
    {
        free(ptrNicknamePg);
    }

    return retVal;
}

