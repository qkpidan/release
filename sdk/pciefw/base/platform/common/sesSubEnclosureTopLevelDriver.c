/***************************************************************************
 *                                                                         *
 *  (c) 2009-2016 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesSubEnclosureTopLevelDriver.c
 *          Title:  SES top level (platform level) driver for sub enclosures.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  April 02, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/06/16  BP    SCGCQ01081915: Recapitalized DownloadMicrocodeContext.
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT Cmd Data struct to SCSI.
 *  12/17/15  BP    SCGCQ00995324: Removed SES_xxx_DIAG_PG #ifdefs.
 *  12/09/15  BP    SCGCQ00983750: Changed capitalization on
 *                  DownloadMicrocodeContext.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the top level function implementation for the
 * sub enclosures in the SES domain. The top level functions are called
 * by the generic SES framework. The top level functions invoke platform
 * aware low level functions.
 *-------------------------------------------------------------------------
 */


/* Generic declarations of SES framework */
#include "sesGeneric.h"
#include "sesSubEnclosureLowLevelDriver.h"


/**
 * @Name:   sesRebootWithSavedMicrocode()
 *
 * @Description: The function is called by the SES framework's
 *             download microcode control page handler to inform
 *             the platform about the mode of the microcode that
 *             has been downloaded and reboot.
 *
 * @param PtrCmdData - Pointer to SCSI command context.
 * @param PtrSESProcessDesc - The pointer to the SES process
 *                          descriptor.
 * @param PtrSubEnclosureDesc - The pointer to the sub enclosure
 *                            whose buffer has been updated.
 * @param BufferId - Buffer id of sub enclosure that has been
 *                 updated.
 * @param Mode - The mode in which the buffer updating has taken
 *             place.
 *
 * @retval #TRUE - The mode is valid and expected by platform,
 *         suitable action has been take.
 * @retval #FALSE -  The mode is invalid and is not expected by
 *        platform.
 *
 *****************************************************************************/
static BOOL sesRebootWithSavedMicrocode(
                        PTR_SCSI_CMD_DATA PtrCmdData,
                        SES_PROCESS_DESC *PtrSESProcessDesc,
                        SES_SUB_ENCLOSURE_DESC *PtrSubEnclosureDesc,
                        U32 BufferId,
                        U8 Mode)
{
    /* Invoke the platform specific low level driver function
     * to update mode */
    return sesReboot(
        PtrCmdData,
        PtrSubEnclosureDesc->DownloadMicrocodeContext.
            DownLoadMicroCodeStatusDesc.SubEnclosureId,
        BufferId,
        Mode);
}


/**
 * @Name:   sesValidateDownloadMicrocodeMode()
 *
 * @Description: The function is called by the SES framework's
 *             download microcode control page handler when a
 *             command to download microcode is first received
 *             to ensure that the mode of downloading requested
 *             is supported by the platform.
 *
 * @param PtrSESProcessDesc - The pointer to the SES process
 *                          descriptor.
 * @param PtrSubEnclosureDesc - The pointer to the sub enclosure
 *                            whose buffer has been updated.
 * @param BufferId - Buffer id of sub enclosure that has been
 *                 updated.
 * @param SzTotalImage - The total size of the microcode that
 *                     needs to be downloaded and may be
 *                     delivered by host across multiple
 *                     download microcode control page.
 * @param Mode - The mode in which the buffer updating has taken place.
 *
 * @retval #TRUE - The mode of microcode downloading is supported.
 * @retval #FALSE - The mode of microcode downloading is unsupported.
 *
 *****************************************************************************/
static BOOL sesValidateDownloadMicrocodeMode(
                                    PTR_SES_PROCESS_DESC PtrSESProcessDesc,
                                    PTR_SES_SUB_ENCLOSURE_DESC PtrSubEnclosureDesc,
                                    U32 BufferId,
                                    U32 SzTotalImage,
                                    U8 Mode
                                    )
{
    /* Call the platform specifc low level driver function to validate the mode */
    return sesPlatfromSpecificValidateDownloadMicrocodeMode(
        PtrSubEnclosureDesc->DownloadMicrocodeContext.DownLoadMicroCodeStatusDesc.
            SubEnclosureId,
        BufferId,
        Mode );
}


/**
 * @Name:   sesFlashMicroCodeAfterDownLoading()
 *
 * @Description: The function is called by the SES framework's
 *             download microcode control page handler to invoke
 *             the platform specific driver to download and
 *             flash the actual microcode data that is with the
 *             host. This microcode data is utilized for next
 *             reboot based on the mode.
 *
 * @param PtrCmdData - The SCSI command context in which to download data.
 *
 * @param PtrSESProcessDesc - The pointer to the SES process
 *                          descriptor.
 * @param PtrSubEnclosureDesc - The pointer to the sub enclosure
 *                            whose buffer has been updated.
 * @param BufferId - Buffer id of sub enclosure that has been
 *                 updated.
 * @param BufferOffset - The offset of the buffer at which the
 *                     microcode has to be flashed.
 * @param SzMicroCodeDataInBytes - The total size of microcode
 *                               that needs to be downloaded
 *                               from host.
 * @param SzTotalImage - The total size of the microcode that
 *                     needs to be downloaded and may be
 *                     delivered by host across multiple
 *                     download microcode control page.
 * @retval #SES_MICROCODE_FLASH_SUCCESS - Download and flash
 *         success.
 * @retval #SES_MICROCODE_IMAGE_ERROR - Microcode image error.
 * @retval #SES_MICROCODE_TIMEOUT - Microcode timeout occured.
 * @retval #SES_INTERNAL_ERROR_NO_BACKUP_IMAGE - Internal error
 *         occured during downloading no backup image
 * @retval #SES_INTERNAL_ERROR_BACKUP_IMAGE_OK - Internal error
 *         but image safe hard reset power on OK.
 * @retval #SES_INVALID_BUFFER_ID - Invalid buffer id.
 * @retval #SES_INVALID_MICROCODE_SIZE - Invalid size
 *  of microcode data chunk.
 * @retval #SES_INVALID_TOTAL_MICROCODE_IMAGE_SIZE - Invalid
 *         total microcode image size.
 * @retval #SES_INVALID_OFFSET - Invalid offset specified.
 * @note The call to function can be time intensive as microcde
 *       downloads, erases buffer(if BufferOffset == 0) and gets
 *       written into flash in its context.
 *
 *****************************************************************************/
static SES_DOWNLOAD_MICROCODE_STATUS sesFlashMicroCodeAfterDownLoading(
                                    PTR_SCSI_CMD_DATA PtrCmdData,
                                    SES_PROCESS_DESC *PtrSESProcessDesc,
                                    SES_SUB_ENCLOSURE_DESC *PtrSubEnclosureDesc,
                                    U32 BufferId,
                                    U32 BufferOffset,
                                    U32 SzMicroCodeDataInBytes,
                                    U32 SzTotalImage
                                    )
{
    SES_DOWNLOAD_MICROCODE_STATUS downLoadStatus = SES_MICROCODE_FLASH_SUCCESS;
    SES_LOW_LEVEL_DOWNLOAD_MICROCODE_STATUS lowLevelDownloadingAndFlashingStatus;

    /* Check if the total size is more than what we can handle */
    if( SzTotalImage > BYTE_SWAP( PtrSubEnclosureDesc->DownloadMicrocodeContext.
        DownLoadMicroCodeStatusDesc.MaxSizeMicroCode ) )
    {
        downLoadStatus = SES_INVALID_TOTAL_MICROCODE_IMAGE_SIZE;
    }
    else
    {
        /* The platform dependent low level function is being
         * used to download the microcode data and flash it */
        lowLevelDownloadingAndFlashingStatus = sesPlatformSpecificDownloadAndFlash(
            PtrCmdData,
            PtrSubEnclosureDesc->DownloadMicrocodeContext.DownLoadMicroCodeStatusDesc.
                SubEnclosureId,
            BufferId,
            BufferOffset,
            SzMicroCodeDataInBytes);

        if( lowLevelDownloadingAndFlashingStatus ==
                                    SES_LOW_LEVEL_INVALID_BUFFER_ID )
        {
            downLoadStatus = SES_INVALID_BUFFER_ID;
        }
        else
        if( lowLevelDownloadingAndFlashingStatus ==
                                    SES_LOW_LEVEL_INTERNAL_ERROR_NO_BACKUP_IMAGE )
        {
            downLoadStatus = SES_INTERNAL_ERROR_NO_BACKUP_IMAGE;
        }
        else
        if( lowLevelDownloadingAndFlashingStatus ==
                                    SES_LOW_LEVEL_INTERNAL_ERROR_BACKUP_IMAGE_OK )
        {
            downLoadStatus = SES_INTERNAL_ERROR_BACKUP_IMAGE_OK;
        }
    }

    return downLoadStatus;
}


/**
 * This structure instance holds the pointer to top level platform dependent
 * drivers that need to be implemented to support the download microcode page.
 */
const SES_TOP_LEVEL_DRIVER_DOWNLOAD_MICROCODE gDownLoadMicrocodeTopLevelFunctions =
{
    sesValidateDownloadMicrocodeMode,
    sesFlashMicroCodeAfterDownLoading,
    sesRebootWithSavedMicrocode
};




/**
 * @Name:   sesGetStringInDataSize()
 *
 * @Description: The vendor specific function is called by the SES framework's
 *             string in diagnostic page handler to inform the data size.
 *
 * @return Size of String In Data.
 *
 *****************************************************************************/
static U16 sesGetStringInDataSize(void)
{
    /* Get the data size from Low level driver */
    return sesPlatformSpecificGetStringInDataSize();
}

/**
 * @Name:   sesGetStringInData()
 *
 * @Description: The function is called by the SES framework's
 *             string in diagnostic page handler to populate the data
 *             into page.
 *
 * @param PtrSESProcessDesc - The pointer to the SES process
 *                          descriptor.
 * @param PtrData - Buffer to upload a data.
 *
 *****************************************************************************/
static void sesGetStringInData( SES_PROCESS_DESC *PtrSESProcessDesc,
                                PU8 PtrData )
{
    /* Get the data from Low level Driver */
    sesPlatformSpecificGetStringInData( PtrSESProcessDesc, PtrData );
}

/**
 * This structure instance holds the pointer to top level platform dependent
 * drivers that need to be implemented to support the string in page.
 */
const SES_TOP_LEVEL_DRIVER_STRING_IN gStringInTopLevelFunctions =
{
    sesGetStringInDataSize,
    sesGetStringInData
};


/**
 * @Name:   sesProcessStringOutData()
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
 *****************************************************************************/
static void sesProcessStringOutData( SES_PROCESS_DESC *PtrSESProcessDesc,
                                     PU8 PtrData,
                                     U16 DataFrameSize )
{
    /* Call the LLD to proceess String Out Data */
    sesPlatformSpecificProcessStringOutData( PtrSESProcessDesc, PtrData,
                                             DataFrameSize );

}

/** This structure instance holds the pointer to top level platform dependent
 * drivers that need to be implemented to support the string out page.
 */
const SES_TOP_LEVEL_DRIVER_STRING_OUT gStringOutTopLevelFunctions =
{
    sesProcessStringOutData
};



/**
 * @Name:   sesStoreNicknamePersistent()
 *
 * @Description: The vendor specific function is called by the SES framework's
 *             sub enclosure nickname control diagnostic page handler to store
 *             data persistently.
 *
 * @param SubEnclsrId - Sub Encosure Identifier
 * @param PtrNickname - Pointer which hold the nick name of sub enclosure
 * @param NicknameLangCode - Language Element code.
 * @param PtrRetryAttempts - Number of Attempts the hardware tried to write on
 *                        persistent medium in case of error.
 *
 * @retval #SNNS_NO_ERROR - Operation compleated successfully.
 * @retval #SNNS_INTERNAL_ERROR_NN_LOST - Error occured while storing and
 *                                        original NN lost in operation.
 * @retval #SNNS_INTERNAL_ERROR_PREVIOUS_NN_PRESERVED -
 *            Error occured while storing but previous nickname is preserved.
 *
 *****************************************************************************/
SES_SUBENCLSR_NICKNAME_STATUS sesStoreNicknamePersistent( U8 SubEnclsrId,
                                                         PU8 PtrNickname,
                                                         U16 NicknameLangCode,
                                                         PU16 PtrRetryAttempts )
{
    SES_SUBENCLSR_NICKNAME_STATUS retVal = SNNS_NO_ERROR;

    /* Call the low level driver for storing the Nickname in Vendor Specific
     * method */
     retVal = sesPlatformSpecificStoreNicknamePersistent(
                                SubEnclsrId, PtrNickname, NicknameLangCode,
                                PtrRetryAttempts );

    return retVal;
}

/**
 * @Name:   sesReadNicknamePersistent()
 *
 * @Description: The vendor specific function is called by the SES framework's
 *             sub enclosure nickname status diagnostic page handler to read
 *             data from persistent storage.
 *
 * @param SubEnclsrId - Sub Encosure Identifier
 * @param PtrNickname - Pointer where the nick name of sub enclosure will be
 *                      updated
 * @param PtrNicknameLangCode - Pointer in which Language Element code is updated.
 *
 * @retval #SNNS_NO_ERROR - Operation compleated successfully.
 * @retval #SNNS_INTERNAL_ERROR_NN_LOST - Operation is not able to read the nickname.
 *
 *****************************************************************************/
SES_SUBENCLSR_NICKNAME_STATUS sesReadNicknamePersistent( U8 SubEnclsrId,
                                                         PU8 PtrNickname,
                                                         PU16 PtrNicknameLangCode )
{
    SES_SUBENCLSR_NICKNAME_STATUS retVal = SNNS_NO_ERROR;

    retVal = sesPlatformSpecificReadNicknamePersistent(
        SubEnclsrId, PtrNickname, PtrNicknameLangCode );

    return retVal;
}


/**
 * This structure instance holds the pointer to top level platform dependent
 * drivers that need to be implemented to support the sub enclosure nick name
 * staus page.
 */
const SES_TOP_LEVEL_DRIVER_SUBENCLSR_NICKNAME_STATUS
gSubEnclsrNNStatusTopLevelFunctions =
{
    sesReadNicknamePersistent
};

/**
 * This structure instance holds the pointer to top level platform dependent
 * drivers that need to be implemented to support the sub enclosure nick name
 * control page.
 */
const SES_TOP_LEVEL_DRIVER_SUBENCLSR_NICKNAME_CONTROL
gSubEnclsrNNControlTopLevelFunctions =
{
    sesStoreNicknamePersistent
};

