/***************************************************************************
 *                                                                         *
 *  (c) 2009-2015 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesSubEnclosureLowLevelDriver.h
 *          Title:  SES low level (platform level) driver for sub enclosures.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  April 02, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT Cmd Data struct to SCSI.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the function prototypes of exported functions by the
 * low level driver for sub enclosures. Also defines, enumerations and
 * structures used/exported by the low level driver for sub enclosures need
 * to be declared here.
 *-------------------------------------------------------------------------
 */
#ifndef _SESLOWLEVELSUBENCLOSUREHDR
#define _SESLOWLEVELSUBENCLOSUREHDR

#include "sesGeneric.h"

/*
* Download microcode modes
*/
#define SES_LOW_LEVEL_DOWNLOAD_MICROCODE_OFFSET_ACTIVATE 0x06
#define SES_LOW_LEVEL_DOWNLOAD_MICROCODE_OFFSET_SAVE_ACTIVATE 0x07
#define SES_LOW_LEVEL_DOWNLOAD_MICROCODE_OFFSET_SAVE_DEFER_ACTIVATE 0x0E
#define SES_LOW_LEVEL_ACTIVATE_DEFERRED_MICROCODE 0x0F

/*
* The offset of the microcode data in the Download microcode
* diag page.
*/
#define SES_LOW_LEVEL_DOWNLOAD_MICROCODE_DATA_OFFSET 24

/*
 * Defines for Nickname
 */
#define SUBENCLSR_NN_PG_ID 0xEE1F
#define CFG_WRITE_MULTIPLE_CONSTANT 4
#define NN_PERSISTENT_READ_RETRY_ATTEMPTS 3
#define NN_PERSISTENT_WRITE_RETRY_ATTEMPTS 3

/*
* Enumeration listing the return values from the platform specific
* function to download microcode from host and flash the same after
* validating buffer id, offset, etc.
*/
typedef enum _SES_LOW_LEVEL_DOWNLOAD_MICROCODE_STATUS
{
    /*Download and flash success*/
    SES_LOW_LEVEL_MICROCODE_FLASH_SUCCESS,
    /*Microcode image error*/
    SES_LOW_LEVEL_MICROCODE_IMAGE_ERROR,
    /*Microcode timeout occured*/
    SES_LOW_LEVEL_MICROCODE_TIMEOUT,
    /*Internal error occured during downloading no backup image*/
    SES_LOW_LEVEL_INTERNAL_ERROR_NO_BACKUP_IMAGE,
    /*Internal error but image safe hard reset power on OK*/
    SES_LOW_LEVEL_INTERNAL_ERROR_BACKUP_IMAGE_OK,
    /*Invalid buffer id*/
    SES_LOW_LEVEL_INVALID_BUFFER_ID,
    /*Invalid size of microcode data chunk*/
    SES_LOW_LEVEL_INVALID_MICROCODE_SIZE,
    /*Invalid total microcode image size*/
    SES_LOW_LEVEL_INVALID_TOTAL_MICROCODE_IMAGE_SIZE,
    /*Invalid offset*/
    SES_LOW_LEVEL_INVALID_OFFSET
}SES_LOW_LEVEL_DOWNLOAD_MICROCODE_STATUS;

/*
 * Structure format describing the Subenclosure Nickname Storage
 */
typedef struct _SES_SUBENCLSR_NICKNAME_DATA
{
    /*Byte0&1*/
    U16 LanguageCode;
    /*Byte2 to Byte 33*/
    U8 NickName[32];
}SES_SUBENCLSR_NICKNAME_DATA,*PTR_SES_SUBENCLSR_NICKNAME_DATA;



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
                                                     );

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
 *         #FALSE -  The mode is invalid and is not expected by
 *         platform.
 *
 *****************************************************************************/
BOOL sesReboot( PTR_SCSI_CMD_DATA PtrCmdData,
                U8 SubEnclosureId,
                U8 BufferId,
                U8 Mode
                );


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
                                    U32 SzMicroCodeDataInBytes);

/**
 * @Name:   sesPlatformSpecificGetStringInDataSize()
 *
 * @Description: The platform specific function is called by the Top Level
 *             Driver for string in diagnostic page handler to inform the data size.
 *
 * @retval Size of String In Data.
 *
 * @note This code is for simulation purpose only.
 *
 *****************************************************************************/
U16 sesPlatformSpecificGetStringInDataSize(void);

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
 * @return void
 *
 * @note This code is for simulation purpose only.
 *
 *****************************************************************************/
void sesPlatformSpecificGetStringInData( SES_PROCESS_DESC *PtrSESProcessDesc,
                                         PU8 PtrData );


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
 * @return void
 *
 * @note This code is for simulation purpose only.
 *
 *****************************************************************************/
void sesPlatformSpecificProcessStringOutData(
                 PTR_SES_PROCESS_DESC PtrSESProcessDesc,
                 PU8 PtrData,
                 U16 DataFrameSize );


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
 * @retval #SNNS_NO_ERROR - Operation compleated successfully.
 * @retval #SNNS_INTERNAL_ERROR_NN_LOST - Corruption occurs while
 *                                                  storing the nickname.
 * @retval #SNNS_INTERNAL_ERROR_PREVIOUS_NN_PRESERVED - Not able to
 *                                                  modify nickname.
 *
 *****************************************************************************/
SES_SUBENCLSR_NICKNAME_STATUS
sesPlatformSpecificStoreNicknamePersistent( U8 SubEnclsrId,
                                            PU8 PtrNickname,
                                            U16 NicknameLangCode,
                                            PU16 PtrRetryAttempts );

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
 * @retval #SNNS_INTERNAL_ERROR_NN_LOST - Operation is not able to
 *                                                  store the nickname.
 *
 *****************************************************************************/
SES_SUBENCLSR_NICKNAME_STATUS sesPlatformSpecificReadNicknamePersistent(
        U8 SubEnclsrId,
        PU8 PtrNickname,
        PU16 PtrNicknameLangCode );

#endif
