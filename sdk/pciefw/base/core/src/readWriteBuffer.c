/***************************************************************************
 *                                                                         *
 *  (c) 2009-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name: readWriteBuffer.c
 *          Title: API(s) to Process Read and Write Buffer Requests
 *     Programmer: Tim Johnson
 *  Creation Date: Feb 19, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  09/11/24  SYI       DCSG01794387: Add scsi read write 0xF1 buffer ID support to tunnel SMAPI
 *  09/03/24  VPK       DCSG01744004: Added definition for readWriteBufferIdAccessDisabled
 *  07/23/24  VPK       DCSG01763267: CSET DCSG01753232: Updated arguments passed
 *                                    to haliTraceDecodeBufferRead
 *  05/23/24  MG        DCSG01721305: Update thread preemption logic for different buffer IDs
 *  04/05/24  KB        DCSG01652496: Validate flash table during fw download
 *  03/11/24  SS        DCSG01634770: Add support for OEM family Id check on firmware download
 *  10/23/23  VPK       DCSG01549181: Updated rwBuffer functions to support
 *                                    RW_BUFFER_ID_LOGICAL_TRACE_DECODE.
 *  01/09/23  ASV       DCSG01533948: CSET DCSG01524093: Write buffer command logs incorrect
 *                                    trace message when register writes "C2" buffer ID is used.
 *  02/08/23  JA        DCSG01419552: CSET DCSG01407685: Validate SBR during FW
 *                                    download even if security is disabled
 *  12/12/22  JA        DCSG01379949: Add Main FW image type support
 *  12/05/22  PT        DCSG01314154: Add SMM image type support
 *  11/17/22  KB        DCSG01363617: API updates for security code refactoring
 *  10/21/22  JA        DCSG01335161: Update haliVerifySignedImage to haliSecBootAuthSignedImage
 *  09/28/22  KB        DCSG01333649: Fix handling of repeated offset during fw
 *                                    download
 *  09/22/22  SR        DSCG01312312: Added dynamic page 0xF002 to bypass permissions for
 *                                    RW buffer access in RwAddressAccessTable.
 *  08/26/22  SS        DCSG01302701: Move Certificate provisioning to security library
 *  08/10/22  GH        DCSG01288021: Log FW_TRACE_STR_RW_BUFFER_END_DOWN as a debug msg
 *  07/26/22  RS        DCSG01271614: Fix coverity issues on unchecked return value
 *  07/19/22  AD        DCSG01267167: Allocate 4 more bytes to get the secure
 *                                    boot info through inband interface
 *  07/12/22  SS        DCSG01263653: Enable Mfg Certificate Provisioning Support
 *  06/27/22  AD        DCSG01249968: Incorporate the signed image verification
 *                                    API change
 *  06/10/22  AH        DCSG01238773: Disable Mfg Certificate Provisioning Support
 *  05/24/22  AD        DCSG01216889: Add restriction for secure address range
 *                                    add corrected RwAddressAccessTable
 *  06/06/22  AD        DCSG01233942: Limited SVN error log string within 40 bytes
 *  06/02/22  AH        DCSG01147886: Add support for Certificate Provisioning operations.
 *  05/10/22  ASV       DCSG01214199: Secure Authentication error handling
 *  05/09/22  AD        DCSG01020828: Query secure boot info through inband
 *  05/05/22  AD        DCSG01136178: Incorporated the Secure Boot API name change
 *  04/22/22  GH        DCSG01172013: Add log entries upon secure boot related failures
 *  04/19/22  KD        DCSG01179849: Ignore internal FW header write in case of FW update without
 *                      reboot count handling.
 *  04/12/22  KB        DCSG01179979: Update FW validation function to account
 *                      for FW header in OCM during FW download
 *  04/11/22  ASV       DCSG01179567: Adding Generic signature type as known image type.
 *  04/01/22  ASV       DCSG01177096: Enable config page signing during Firmware Download
 *  03/30/22  LT        DCSG01020820: Add FW support to check security version number
 *                      during FW update
 *  03/06/22  ASV       DCSG01111165: Secure Boot: Configuration Image Signing Support
 *  03/08/22  GH        DCSG01158616: FW update limited to 10 loops but fails in 10th loop itself.
 *  02/26/22  GH        DCSG01150776: (CSET) Enhanced SPI rate limit for new oob fw download
 *  02/21/22  AD        DCSG01136176: Modified the usage of get secure mode API
 *  02/11/22  PS        DCSG01112242: Update rwBufferUpdateSbrAndBootloader() to
 *                      check if FT/BL and SBR regions update is needed

 *  01/25/22  CA        DCSG01125086: CSET of DCSG01059748: Enhanced FW download state machine
 *                                    to recognize KeyUpdate header type
 *  01/07/22  PS        DCSG01111173: Remove the CRC check in
 *                      rwBufferUpdateSbrAndBootloader
 *  10/21/21  PS        DCSG00548440: Update rwBufferUpdateSbrAndBootloader() to check CRC
 *  09/20/21  JA        DCSG00947751: CSET of DCSG00379014: For bufferID 0xE6 READ,
 *                                    validate regionID from where page needs to be read
 *  09/20/21  JA        DCSG00947751: CSET of DCSG00322172: Erase UNIT DATA region
 *                                    before writing.
 *  09/07/21  SS        DCSG00999439: CSET of DCSG00970734: Rate limit SPI Flash writes
 *                      for firmware updates.
 *  09/07/21  SS        DCSG00999439: CSET of DCSG00979394: Add buffer ID C4, E7, EA, EF to
 *                      Buffer ID R/W Validate.
 *  09/07/21  SS        DCSG00999439: CSET of DCSG00555953: UART showtrace showing
 *                      Unrecognized image type: 3 with successful FW download.
 *  09/17/21  DC        DCSG01030998: Push PLATFORM_OPERATIONS validation to
 *                                    platform specific oemRwBufferWriteValidate().
 *  08/19/21  CA        DCSG01018162: Added SBR boot addr check for the downloaded image.
 *  07/20/21  CA        DCSG00999809 : Disabled secure boot authentication for B0.
 *  05/27/21  ASV       DCSG00954233: CSET of DCSG00432004: Trigger appropriate Atlas reset
 *  05/17/21  ASV       DCSG00954233: CSET of DCSG99519613: Modified rwBufferReadValidate()
 *                      to check FlashAccessID8x from XML config before granting access.
 *  05/17/21  ASV       DCSG00954233: CSET of DCSG00422025: Support FW download over
 *                      multiple chunks
 *  05/17/21  ASV       DCSG00954233: CSET of DCSG00394561: Always invoke OEM WriteEnd()
 *                      to finalize
 *  05/17/21  ASV       DCSG00954233: CSET of DCSG00383114: Schedule scsi reset
 *                      operation in thread context instead of timer context
 *  05/17/21  ASV       DCSG00954233: CSET of DCSG00315593: Authenticate the downloaded
 *                      FW image
 *  03/30/21  VP        DCSG00930658: Fix SBR checksum offset calculation logic
 *  02/17/21  KB        DCSG00903495: Verify FW download completion and checksum
 *                      before updating SBR and bootloader region.
 *  11/12/20  VP        DCSG00324014: Updated for Atlas2 SBR structure changes
 *  07/13/20  VP        DCSG00283545: Add SCSI buffer id address validation
 *  05/13/20  VP        DCSG00216922: Updated framework to delegate buffer ID
 *                      validation to OEM functions
 *  04/25/20  JA        DCSG00118336: Added code for UNIT DATA bufferId to access UDR
 *  04/07/20  VP        DCSG00134369: Remove support for 8/16-bit memory access,
 *                      block 32-bit access (via C2h buffer id) to flash memory
 *  01/05/20  KF        PEXSW-1453: access to Unit Data region
 *  10/30/19  PS        PEXSW-1438: Support expansion ROM image in FW
 *  03/05/18  VP        SCGCQ01319529: Fixed the checksum offset calculation for SBR
 *                                     to properly handle ignored sections.
 *  01/11/18  BP        SCGCQ01488564: Added size validity checks to
 *                                     rwBufferFindConcatSubImageByType()
 *  12/11/17  BP        SCGCQ01468044: Removed support for mfg image download.
 *  09/13/17  BP        SCGCQ01449235: Added support for updated image ID value.
 *  07/18/17  BH        SCGCQ01374695: Modified rwBufferUpdateSbrAndBootloader
 *                      to obtain SBR from the new chained image.
 *  06/26/17  BH        SCGCQ01382698: changed rwBufferEraseAndComplementFwSignature
 *                      to look for a status image in the active FW region.
 *  02/01/17  BH        SCGCQ01255690: Modifications due to new status image.
 *  09/19/16  BH        SCGCQ01185364: Updated for Atlas SBR.
 *  06/23/16  JM        SCGCQ01040942: Support to remove extra trace messages
 *                      during firmware update.
 *  05/31/16  BP        SCGCQ01084761: Added comments to rwBufferPostProcess().
 *  05/11/16  BP        SCGCQ01040143: Removed mfgConfig.h include.
 *  04/19/16  BP        SCGCQ01051249: Cleaned up Doxygen tags.
 *  03/31/16  BP        SCGCQ01046333: Renamed SSPT elements to SCSI.
 *  03/30/16  KAM       SCGCQ01058425: Fix ARM exception due to use of
 *                      uninitialized pointer during firmware update.
 *  03/28/16  BP        SCGCQ01046330: Changed include order for SCSI handler.
 *  02/16/16  KAM       SCGCQ01031004: Remove ENABLE_UNIT_SPECIFIC_BACKUP_RESTORE
 *                      related code as well as write support for mfg region
 *                      related buffer IDs.
 *  02/04/16  KAM       SCGCQ01024853: Support the new flash layout and firmware
 *                      payload model.
 *  02/24/15  KAM       Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 * This source file and the corresponding header file provide a common
 * interface for all read and write buffer operations.
 *
 *-----------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "scsiCmdHandler.h" /* for SCSI_MAX_RD_WRT_BUF_SIZE */
#include "readWriteBuffer.h"
#include "oemReadWriteBuffer.h"
#include "fwTraceDebug.h"
#include "inBandUart.h"
#include "armMmu.h"
#include "seciApi.h"
#include "smApiExt.h"

/*
 *  File static vars for config page add/modify feature
 */
static PTR_HALI_CFG_USER_PAGE sPtrCfgPageWr;
static PTR_HALI_CFG_USER_PAGE sPtrCfgPageRd;
/* sPtrCfgPageWrDataOffset points to current position in sPtrCfgPageWr for buffered writes */
static PU8 sPtrCfgPageWrDataOffset;
/* sPtrCfgPageRdDataOffset points to current position in sPtrCfgPageRd for buffered reads */
static PU8 sPtrCfgPageRdDataOffset;
/* A page access is buffered if its size exceeds SCSI_MAX_RD_WRT_BUF_SIZE */
static BOOL sCfgPageIsBuffered;
/* Context info for "Reset expander" through command buffer ID */
static RW_BUFFER_COMMAND_RESET_EXPANDER_CNTXT sCmdResetExpanderCntxt;

/*
 * Buffer Id used for download event
 */
static RW_BUFFER_ID sBufferId = RW_BUFFER_ID_INVALID;

/*
 * Boot structure ssed for determining where the current firmware image is
 * executing from.
 */
extern HALI_INIT_BOOT_INFO gFwBootInfo;

/* Maximum number of times FW update is allowed without reboot */
#define MAX_FIRMWARE_UPDATE_WITHOUT_REBOOT      (10)

#define HALI_FLASH_CPU_BOOT_ADDRESS_OFFSET      (0x4BC)

/* Variable keeping track of the number of times FW updated without reboot */
static U8 fwUpdateCount;

/*
 * This union allows a pointer to be aliased to different data types without
 * the need for a cast.
 */
typedef union _RW_BUFFER_POINTER
{
    void *PtrVoid;
    PU32 PtrLongWord;
    PU16 PtrShort;
    PU8  PtrByte;

} RW_BUFFER_POINTER;

/*
 *  Concatenated image download bookkeeping data.
 */
static RW_BUFFER_CONCAT_DOWNLOAD_DATA sRWBufferConcatDownloadData;

/*
 *  Thread currently downloading an image. NULL value means no
 *  download is in progress.
 */
static HALI_OS_HANDLE sCurrentDownloadThreadHandle;

/*
 *  Init for config page write sequence.
 */
static RW_BUFFER_STATUS rwBufferCfgPageWriteInit( U32 PageLen );

/*
 *  Validates data related to config page R/W request.
 */
static RW_BUFFER_STATUS rwBufferVerifyCfgPageData( U32 PageId,
                                                   U32 PageLen,
                                                   RW_BUFFER_OPERATION
                                                       Operation );

/*
 * When a normal read of buffer 0 is performed, it should return the current
 * executing firmware. When a read of buffer 0 is performed after a write to
 * buffer 0 however, it should return the downloaded firmeware so that the
 * download can be verified. This variable keeps track of the location of that
 * should be used for a read of buffer 0.
 */
static HALI_FLASH_REGION_TYPE gOemReadBufferZeroFlashId;

/*
 * Performs the Buffer ID to Flash Region ID translation for those buffers that
 * are in Flash.
 */
static HALI_FLASH_REGION_TYPE rwBufferIdToFlashId( RW_BUFFER_ID BufferId,
                                                   RW_BUFFER_OPERATION Operation );
/*
 * This function performs offset and length validation for buffer ID(s) that
 * are in flash.
 */
static RW_BUFFER_STATUS rwBufferVerifyFlashRegionParameters( RW_BUFFER_ID BufferId,
                                                             U32 Offset,
                                                             U32 Size,
                                                             RW_BUFFER_OPERATION Operation );
/*
 * Manages the firmware images during an update so that the latest image will be
 * the one that booted.
 */
static RW_BUFFER_STATUS rwBufferEraseAndComplementFwSignature( RW_BUFFER_ID BufferId );

/*
 * Checks whether BufferId is to write to fw update region in flash
 */
static BOOL rwBufferIdWriteToFwUpdateRegionLimited(RW_BUFFER_ID BufferId);

/*
 * @Name:   rwBufferSaveFwHeader()
 *
 * @Description: Cache the received firmware header to structure FirmwareHeaderData
 *
 * @param  PtrRwBuffer        - Pointer to download data structure
 *
 * Notes: The firmware signature check and image checksum will be done in haliValidateFirmwareRegion
 * after the composite image is programmed successfully. PtrRwBuffer->ReceivedHeaderData included
 * the whole FW HEADER based on current FW download state machine design
 *****************************************************************************/
static void rwBufferSaveFwHeader(  RW_BUFFER_CONCAT_DOWNLOAD_DATA *PtrRwBuffer)
{
    PTR_CHAINED_HEADER PtrChainedHeader = (PTR_CHAINED_HEADER)&PtrRwBuffer->ReceivedHeaderData;

    /*
     * Check whether the received header is the firmware header or not, firmware header added to the firmware image should always start from
     * offset zero(PtrRwBuffer->ChildDownloadOffset)
     */
    if ((PtrChainedHeader->ChainedHeaderId.HeaderType == HEADER_TYPE_FIRMWARE) && (PtrRwBuffer->ChildDownloadOffset == 0))
    {
         if (sRWBufferConcatDownloadData.ReceivedHeaderLength != sizeof(FW_HEADER))
         {
             /*
              * When this function is called, it means ReceivedHeaderData field is already filled with complete FW header
              * and ReceivedHeaderLength should already be updated properly as well, so if it didn't match the size of FW header,
              * then FW should trigger fault and never return
              */
             fwFault( FAULT_HAL_INVALID_FRAME_LENGTH );
         }

         /* Save the firmware header info to the structure FirmwareHeaderData */
         memcpy(((PU8)&(sRWBufferConcatDownloadData.FirmwareHeaderData)),
                 ((PU8)&(sRWBufferConcatDownloadData.ReceivedHeaderData)), sizeof(FW_HEADER));
    }
}

/*
 * @Name:   rwBufferSecVerNumValidate()
 *
 * @Description: Validate security version number(SVN) of FW header
 *
 * @param  PtrRwBuffer        - Pointer to download data structure
 *
 * @retval #RW_BUFFER_STS_FW_SEC_VER_AUTH_FAILED   security version check fails
 * @retval #RW_BUFFER_STS_SUCCESS                  security version check is done successfully
 *
 * Notes: The firmware signature check and image checksum will be done in haliValidateFirmwareRegion
 * after the composite image(except of the FW header) is programmed to the SPI Flash successfully
 *****************************************************************************/
static RW_BUFFER_STATUS rwBufferSecVerNumValidate(  RW_BUFFER_CONCAT_DOWNLOAD_DATA *PtrRwBuffer)
{
    RW_BUFFER_STATUS status = RW_BUFFER_STS_SUCCESS;
    PTR_FW_HEADER    ptrFwHeader;
    U32 otpSecVer = 0;

    PTR_CHAINED_HEADER PtrChainedHeader = (PTR_CHAINED_HEADER)&PtrRwBuffer->ReceivedHeaderData;

    /*
     * The check policy of the security version number will be only applied to the FW header(start from offset 0x0) of firmware image
     * and when secure boot is enabled, for the FW header added on the top of Bootloader image,
     * FW won't check the security version number to reject image programming
     */
    if ((PtrChainedHeader->ChainedHeaderId.HeaderType == HEADER_TYPE_FIRMWARE) && (PtrRwBuffer->ChildDownloadOffset == 0))
    {
        if (haliRegsAccessSecBootIsEnabled() == TRUE)
        {
            /* Get the FW header info if the header type is 0xEA, which corresponding to the code of ARM instruction 'B' */
            ptrFwHeader = (PTR_FW_HEADER)PtrChainedHeader;
            /* Retrieve the security version number from SRK OTP */
            if( shaliEfuseReadSecVerNum(&otpSecVer, NULL) == SHALI_EFUSE_STATUS_SUCCESS )
            {
                /*
                 * Check whether the security version number within FW header is less than the one from OTP or not,
                 * meanwhile fw needs to check whether the security version number within FW header is bigger than 64 or not,
                 * FW will reject image update when either condition is met
                 */
                if ((ptrFwHeader->SecurityVersionNumber < otpSecVer) ||
                       (ptrFwHeader->SecurityVersionNumber > SHALI_EFUSE_SEC_VER_TOTAL_NUM))
                {
                    status = RW_BUFFER_STS_FW_SEC_VER_AUTH_FAILED;
                }

                /*
                 * For other cases, like SecurityVersionNumber is set to zero and security version number of OTP is not programmed yet,
                 * then FW should still allow the update to be proceeded, it's valid case. For the security version number between 1-64,
                 * the update policy will depend on the value from OTP to decide whether it's allowed or not.
                 */
            }
            else
            {
                /*
                 * In case SRK OTP is not ready to be read, treat this case similar with
                 * security version authentication failure case. Logicaly it shouldn't happen
                 */
                 status = RW_BUFFER_STS_FW_SEC_VER_AUTH_FAILED;
            }
        }
    }

    return status;
}


/*
 * @Name:   rwBufferValidateOEMFamily()
 *
 * @Description: Validate OEM family ID in the concatenated header. Validates the OEM family
 *               ID of the concatenated header against the OEM family in the active image.
 *
 * @param PtrChainedHeader   - Pointer to chained header that needs to be processed.
 *
 * @return TRUE              - OEM Family ID is valid or OEM family check flag is disabled.
 *         FALSE             - OEM Family ID is invalid and OEM family check flag is enabled.
 *
 *****************************************************************************/
static BOOL rwBufferValidateOEMFamily( PTR_CHAINED_HEADER PtrChainedHeader)
{
    BOOL         OEMFamilyValid = FALSE;
    BOOL         retVal = TRUE;

    /* Check the OEM family id */
    if( gFwBootInfo.OEMFamilyId == PtrChainedHeader->OEMFamily )
    {
            OEMFamilyValid = TRUE;
    }

    if( OEMFamilyValid == FALSE )
    {
        if( pmgiOEMFamilyIdCheckFlag() == TRUE )
        {
            FW_TRACE3_MACRO( HALI_TRACE_SEVERITY_ERROR,
                             FW_TRACE_STR_RW_BUFFER_OEM_ID_MISMATCH,
                             FW_TRACE_MASK_GENERAL,
                             PtrChainedHeader->ImageIdentifier.ImageType,
                             gFwBootInfo.OEMFamilyId,
                             PtrChainedHeader->OEMFamily);
            retVal = FALSE;
        }
        else
        {
            FW_TRACE3_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                             FW_TRACE_STR_RW_BUFFER_OEM_ID_MISMATCH,
                             FW_TRACE_MASK_GENERAL,
                             PtrChainedHeader->ImageIdentifier.ImageType,
                             gFwBootInfo.OEMFamilyId,
                             PtrChainedHeader->OEMFamily);
        }
    }

    return retVal;
}


/*
 * @Name:   rwBufferProcessConcatHeader()
 *
 * @Description: Process concatenated header, validate fields and find out buffer ID
 *               to use for downloading the upcoming image.
 *
 * @param PtrChainedHeader   - Pointer to chained header that needs to be processed.
 * @param PtrWriteHeaderFlag - Flag that indicates whether header should be written
 *                               to flash. This value is output from this function.
 *                               In case header is getting written to flash, then
 *                               signature check could be done while writing header
 *                               to flash in child buffer ID write handler.
 *                               In case header is not getting written to flash,
 *                               then signature check should happen in this function.
 * @param offset             - The buffer offset to program image
 *
 * @return RW_BUFFER_ID - Child buffer ID to be used for downloading the image.
 *                        In case header is not proper, then RW_BUFFER_ID_INVALID
 *                        is returned.
 *
 *****************************************************************************/
static RW_BUFFER_ID rwBufferProcessConcatHeader( PTR_CHAINED_HEADER PtrChainedHeader,
                                                 PU8 PtrWriteHeaderFlag,
                                                 U32 offset)
{
    HALI_LOG_ENTRY_STRING logString;
    RW_BUFFER_ID childBufferId = RW_BUFFER_ID_INVALID;

    if( PtrChainedHeader->ChainedHeaderId.HeaderType == HEADER_TYPE_FIRMWARE )
    {
        /* The image is firmware. Download this as a logical firmware upgrade
         * buffer ID which downloads to backup region. This child
         * buffer ID is specifically for downloading firmware portion of a
         * concatenated image and not for external use.
         */
        childBufferId = RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE;

        /*
         * Firmware will keep the firmware header at OCM and programs the firmware image first,
         * later when firmware image programming is done and the image plus firmware header is authenticated successfully,
         * then firmware header will be programmed to the SPI flash
         */
        if (offset == 0)
        {
            *PtrWriteHeaderFlag = 0;
        }
    }
    else
    {
        /* Concatenated Chained Image. Now check whether LSI image or OEM image */
        if( PtrChainedHeader->ChainedHeaderId.HeaderType == HEADER_TYPE_LSI )
        {
            BOOL isSignatureGood = TRUE;

            switch( PtrChainedHeader->ImageIdentifier.ImageType )
            {
                case CONCAT_IMAGE_TYPE_MFG:
                    if( PtrChainedHeader->IdSpecificData == CONCAT_IMAGE_MFG_SIGNATURE )
                    {
                        childBufferId = RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE;
                        *PtrWriteHeaderFlag = 1;
                    }
                    else
                    {
                        isSignatureGood = FALSE;
                    }
                    break;
                case CONCAT_IMAGE_TYPE_FT_BL:
                    if( PtrChainedHeader->IdSpecificData == CONCAT_IMAGE_FT_BL_SIGNATURE )
                    {
                        childBufferId = RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE;
                        *PtrWriteHeaderFlag = 1;
                    }
                    else
                    {
                        isSignatureGood = FALSE;
                    }
                    break;
                case CONCAT_IMAGE_TYPE_FWSTATUS:
                    if( PtrChainedHeader->IdSpecificData == CONCAT_IMAGE_FWSTATUS_SIGNATURE )
                    {
                        childBufferId = RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE;
                        *PtrWriteHeaderFlag = 1;
                    }
                    else
                    {
                        isSignatureGood = FALSE;
                    }
                    break;
                case CONCAT_IMAGE_TYPE_SBR:
                    if( PtrChainedHeader->IdSpecificData == CONCAT_IMAGE_SBR_SIGNATURE )
                    {
                        childBufferId = RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE;
                        *PtrWriteHeaderFlag = 1;
                    }
                    else
                    {
                        isSignatureGood = FALSE;
                    }
                    break;
                case CONCAT_IMAGE_TYPE_EROM:
                    if( PtrChainedHeader->IdSpecificData == CONCAT_IMAGE_EROM_HDR_SIGNATURE)
                    {
                        childBufferId = RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE;
                        *PtrWriteHeaderFlag = 1;
                    }
                    else
                    {
                        isSignatureGood = FALSE;
                    }
                    break;
                case CONCAT_IMAGE_TYPE_SIGNATURE:
                case CONCAT_IMAGE_TYPE_KEYUPDATE:
                case CONCAT_IMAGE_TYPE_GENERIC_SIG:
                case CONCAT_IMAGE_TYPE_SMM:
                case CONCAT_IMAGE_TYPE_MAIN_FW:
                    childBufferId = RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE;
                    *PtrWriteHeaderFlag = 1;
                    break;
                default:
                    /* This is an image of an unknown type--possibly a new type.
                     * Ultimately, the new image type should be included as one
                     * of the case statements above so its signature is checked.
                     * Until that change occurs, new image types are simply
                     * accepted. */
                    FW_TRACE1_MACRO( HALI_TRACE_SEVERITY_WARNING,
                                     FW_TRACE_STR_RW_BUFFER_BAD_IMAGETYPE,
                                     FW_TRACE_MASK_GENERAL,
                                     PtrChainedHeader->ImageIdentifier.ImageType );
                    childBufferId = RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE;
                    *PtrWriteHeaderFlag = 1;
                    break;
            }
            if ( isSignatureGood == FALSE )
            {
                /* Bad signature. Add log indicating signature check failed */
                if( haliLogCreateStringLogEntry(
                        &logString,
                        HALI_LOG_LOCALE_RWBUFFER,
                        HALI_LOG_CLASS_CRITICAL,
                        "Concat Image Signature Check Failed") == TRUE )
                {
                    /* Add log entry. If write buffer was inband, the SSP target would also add
                     * another check condition log entry with CDB details.
                     */
                    haliLogAddEntry(&logString);
                }
            }

            /* Code to check the PreferredDownloadBufferId may be added here if
             * additional handling is required for specific PreferredDownloadBufferId
             * values. */
        }
        else if( PtrChainedHeader->ChainedHeaderId.HeaderType == HEADER_TYPE_OEM )
        {
            /* The image is OEM specific.
             * Call the OEM function to set childBufferId and PtrWriteHeaderFlag. */
            childBufferId =
                    oemRwBufferProcessConcatHeader(PtrChainedHeader, PtrWriteHeaderFlag);

            if( childBufferId == RW_BUFFER_ID_INVALID )
            {
                /* Unknown OEM image. Add log indicating the error. */
                if( haliLogCreateStringLogEntry(
                        &logString,
                        HALI_LOG_LOCALE_RWBUFFER,
                        HALI_LOG_CLASS_CRITICAL,
                        "OEM Type Unknown Concat Image Error") == TRUE )
                {
                    /* Add log entry. If write buffer was inband, the SSP target would also add
                     * another check condition log entry with CDB details.
                     */
                    haliLogAddEntry(&logString);
                }
            }
        }
        else
        {
            /* Image validation failed. Create log entry indicating image validation failed */
            if( haliLogCreateStringLogEntry(
                    &logString,
                    HALI_LOG_LOCALE_RWBUFFER,
                    HALI_LOG_CLASS_CRITICAL,
                    "Concat ImageType Check Failed") == TRUE )
            {
                /* Add log entry. If write buffer was inband, the SSP target would also add
                 * another check condition log entry with CDB details.
                 */
                haliLogAddEntry(&logString);
            }
        }
    }

    return( childBufferId );
}


/**
 * @Name:   rwBufferConcatImageWriteHandler()
 *
 * @Description: This function performs concatenated image download.
 *               The function acts as an intermediate abstraction layer that
 *               translates the concatenated image download operation into multiple
 *               child write buffer operations.
 *               The concatenated image could be spawned over multiple CDBs or
 *               transactions and the bookkeeping data structure keeps track of progress.
 *
 * @param PtrSrcData Location of the data to write
 * @param Offset     Offset within the buffer to start writing to
 * @param Size       Amount of data in bytes to write
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
static RW_BUFFER_STATUS rwBufferConcatImageWriteHandler( void *PtrSrcData,
                                                         U32 Offset,
                                                         U32 Size )
{
    HALI_FLASH_REGION_TYPE flashRegionId;
    RW_BUFFER_STATUS status = RW_BUFFER_STS_SUCCESS;
    U32 headerCopyLength, writeSize, pendingDataLen = Size;
    PU8 ptrCurrentData = PtrSrcData;
    U8 writeHeaderToFlash = 0;
    RW_BUFFER_ID childBufferId = RW_BUFFER_ID_INVALID;
    U8 childEraseFlag = RW_BUFFER_FLAGS_NONE;
    BOOL fallthrough = FALSE;
    HALI_LOG_ENTRY_STRING logString;
    char logMsg[ HALI_LOG_ENTRY_STRING_ARG_LEN ] = {0};

    /* This function handles only concatenated image. It gets called from write
     * function when offset, size and also more importantly the actual buffer is
     * available with us. Buffer is actually needed to find image type which can be
     * done only by looking inside the header(s). It also aids to perform an
     * 'image offset' to 'child buffer ID offset' translation.
     * Once child buffer ID is found, entire write buffer process is carried out
     * for the child buffer ID. This function makes sure that validation of write
     * buffer, start of write buffer, buffer write, end of write happens for all
     * child buffer IDs in the concatenated image.
     */
    if( Offset == 0 )
    {
        /* Force state to zero for fresh download. This might be inconsistent state in
         * case the previous download had failed due to transport errors.
         */
        sRWBufferConcatDownloadData.StateMachineState = RW_BUFFER_CONCAT_STATE_RESET;

        /* Reset the download complete flag */
        sRWBufferConcatDownloadData.LastDownloadCompletedFlag = FALSE;
    }

    /* pendingDataLen keeps getting updated as and when we process out bytes from
     * the current parent write buffer chunk. This happens in loop below.
     * Note that single parent write buffer chunk may contain any number of header
     * and images and the header and image might start or truncate at the end of
     * parent chunk boundary.
     */
    while( (pendingDataLen > 0) && (status == RW_BUFFER_STS_SUCCESS) )
    {
        fallthrough = FALSE;

        switch ( sRWBufferConcatDownloadData.StateMachineState )
        {
            case RW_BUFFER_CONCAT_STATE_RESET:
            {
                /* Parent offset zero always indicates fresh download. */
                if( Offset == 0 )
                {
                    /* Reset state variables.
                     * This is needed because in case previous download had failed,
                     * these variables could be in inconsistent state.
                     */
                    memset(&sRWBufferConcatDownloadData, 0, sizeof(sRWBufferConcatDownloadData));

                    sRWBufferConcatDownloadData.ChildBufferId = RW_BUFFER_ID_INVALID;
                }

                /* Change state to receiving header and continue from that state */
                sRWBufferConcatDownloadData.StateMachineState = RW_BUFFER_CONCAT_STATE_PARTIAL_HDR_RCVD;
                continue;
            }

            case RW_BUFFER_CONCAT_STATE_PARTIAL_HDR_RCVD:
            {
                if( Offset < sRWBufferConcatDownloadData.ReceivedHeaderLength )
                {
                    /* We must be getting a repeat of some data...prepare accordingly.  It should
                     * be safe to back up our received length because we have not written anything
                     * to flash yet.
                     */
                    sRWBufferConcatDownloadData.ReceivedHeaderLength = Offset;
                }

                /* Calculate how much of header we are yet to receive and how much is
                 * available in buffer
                 */
                headerCopyLength =
                    MIN( (sizeof(CHAINED_HEADER) - sRWBufferConcatDownloadData.ReceivedHeaderLength), pendingDataLen);

                /* Copy available header data from buffer */
                memcpy(((PU8)&(sRWBufferConcatDownloadData.ReceivedHeaderData))+sRWBufferConcatDownloadData.ReceivedHeaderLength,
                       ptrCurrentData, headerCopyLength);

                /* Increment current data pointer */
                ptrCurrentData += headerCopyLength;

                /* Subtract copied header length from pending data length */
                pendingDataLen -= headerCopyLength;

                /* Increment received header length */
                sRWBufferConcatDownloadData.ReceivedHeaderLength += headerCopyLength;

                /* Check if we have received complete header */
                if( sRWBufferConcatDownloadData.ReceivedHeaderLength == sizeof(CHAINED_HEADER) )
                {
                    /* Complete header received. This needs to be processed */
                    sRWBufferConcatDownloadData.StateMachineState = RW_BUFFER_CONCAT_STATE_COMPLETE_HDR_RCVD;

                    /* This is a fallthrough in switch case to process header */
                }
                else
                {
                    /* We are still receiving header so do not fall through.
                     * We break here out of the switch. Since we copied header
                     * but the header is not complete, so this must be the end
                     * of parent data chunk as well.
                     * This happens when header falls over boundary of current
                     * parent data chunk.
                     */
                    break;
                }
            }
            /* This code will fall through to next case after receiving complete header */
            case RW_BUFFER_CONCAT_STATE_COMPLETE_HDR_RCVD:
            {
                /* Process chained header */
                childBufferId = rwBufferProcessConcatHeader(&sRWBufferConcatDownloadData.ReceivedHeaderData,
                                                            &writeHeaderToFlash,
                                                            sRWBufferConcatDownloadData.ChildDownloadOffset);

                if( childBufferId == RW_BUFFER_ID_INVALID )
                {
                    /* LSI/OEM does not understand the image. Fail the download */
                    sRWBufferConcatDownloadData.StateMachineState = RW_BUFFER_CONCAT_STATE_RESET;

                    status = RW_BUFFER_STS_UNSUPPORTED_ID;
                    break;
                }

                /* Check OEM family id */
                if( rwBufferValidateOEMFamily(&sRWBufferConcatDownloadData.ReceivedHeaderData) == FALSE )
                {
                    if( haliLogCreateStringLogEntry(
                        &logString,
                        HALI_LOG_LOCALE_RWBUFFER,
                        HALI_LOG_CLASS_CRITICAL,
                        "FW download failed, Invalid OEM family") == TRUE )
                    {
                        haliLogAddEntry(&logString);
                    }
                    sRWBufferConcatDownloadData.StateMachineState = RW_BUFFER_CONCAT_STATE_RESET;
                    status = RW_BUFFER_STS_FW_IMG_AUTH_FAILED;
                    break;
                }


                /* Check if we want to continue writing to the same Child Buffer ID.
                 * This will happen in case of in-place concatenated image. All subimages
                 * will get written to the same region.
                 */
                if( sRWBufferConcatDownloadData.ChildBufferId == childBufferId )
                {
                    /* Child Buffer ID same as previous Child Buffer ID. Continue writing
                     * ahead from the previous ChildDownloadOffset.
                     * Set childEraseFlag to RW_BUFFER_FLAGS_NONE so that region does not
                     * get erased. We just want to keep appending next child image at the
                     * end of the region.
                     */
                    childEraseFlag = RW_BUFFER_FLAGS_NONE;
                }
                else
                {
                    /* Child Buffer ID different from previous Child Buffer ID.
                     * Since we are beginning to write this region, erase the child
                     * region before download.
                     */
                    childEraseFlag = RW_BUFFER_FLAGS_ERASE;

                    /*
                     * Start writing from child offset of zero.
                     */
                    sRWBufferConcatDownloadData.ChildDownloadOffset = 0;

                    /* Update child buffer ID bookkeeping variable */
                    sRWBufferConcatDownloadData.ChildBufferId = childBufferId;
                }

                sRWBufferConcatDownloadData.ChildImageSize = sRWBufferConcatDownloadData.ReceivedHeaderData.ImageSize;
            }
            /* Fallthrough to child validation */
            case RW_BUFFER_CONCAT_STATE_CHILD_VALIDATE_WRT_START:
            {
                /* Check the security version number of the FW header to see whether it's valid */
                status = rwBufferSecVerNumValidate(&sRWBufferConcatDownloadData);
                if ( status == RW_BUFFER_STS_SUCCESS)
                {
                    /* Validate child. This is top level validation that happens for complete
                     * size of child image
                     */
                     status = rwBufferWriteValidate(sRWBufferConcatDownloadData.ChildBufferId,
                                               sRWBufferConcatDownloadData.ChildDownloadOffset,
                                               sRWBufferConcatDownloadData.ChildImageSize);

                    if( status == RW_BUFFER_STS_SUCCESS )
                    {
                        /* Validation OK. Call write start. */
                        status = rwBufferWriteStart(sRWBufferConcatDownloadData.ChildBufferId,
                                                childEraseFlag );

                        if( status == RW_BUFFER_STS_SUCCESS )
                        {
                            /* This will fallthrough to write part. In case of
                             * firmware image, we want to also write firmware header
                             * to flash
                             */
                             sRWBufferConcatDownloadData.StateMachineState = RW_BUFFER_CONCAT_STATE_CHILD_WRITE_HEADER;
                        }
                        else
                        {
                            /* Write start failed. We abort the write buffer.
                             * Reset state to reset.
                             */
                             sRWBufferConcatDownloadData.StateMachineState = RW_BUFFER_CONCAT_STATE_RESET;

                            /* Break out of the switch */
                            break;
                        }
                    }
                    else
                    {
                        /* Validation failed. We abort the write buffer.
                         * Reset state to reset.
                         */
                         sRWBufferConcatDownloadData.StateMachineState = RW_BUFFER_CONCAT_STATE_RESET;

                         /* Break out of the switch */
                         break;
                    }
                }
                else
                {
                    /* SVN validation failed, firmware terminates the download process and returns error status to the caller */
                    sRWBufferConcatDownloadData.StateMachineState = RW_BUFFER_CONCAT_STATE_RESET;

                    sprintf(logMsg, "SVN validation failed status:0x%08X", status);

                    if (haliLogCreateStringLogEntry(
                            &logString,
                            HALI_LOG_LOCALE_RWBUFFER,
                            HALI_LOG_CLASS_CRITICAL,
                            logMsg ) == TRUE )
                    {
                       haliLogAddEntry(&logString);
                    }

                    /* Break out of the switch */
                    break;
                }
            }
            /* Fallthrough to writing header. Header will get written to flash in case of firmware image */
            case RW_BUFFER_CONCAT_STATE_CHILD_WRITE_HEADER:
            {
                if( writeHeaderToFlash == 1 )
                {
                    status = rwBufferWrite(sRWBufferConcatDownloadData.ChildBufferId,
                                           &sRWBufferConcatDownloadData.ReceivedHeaderData,
                                           sRWBufferConcatDownloadData.ChildDownloadOffset,
                                           sizeof(CHAINED_HEADER));
                }
                else
                {
                    /* FW saves the received firmware header info to the structure FirmwareHeaderData */
                    rwBufferSaveFwHeader(&sRWBufferConcatDownloadData);
                    status = RW_BUFFER_STS_SUCCESS;
                }

                if( status == RW_BUFFER_STS_SUCCESS )
                {
                    /* Update offset. After writing/saving header we want to continue from this offset */
                    sRWBufferConcatDownloadData.ChildDownloadOffset += sizeof(CHAINED_HEADER);
                    sRWBufferConcatDownloadData.ChildDownloadedSize += sizeof(CHAINED_HEADER);
                }
                else
                {
                    /* Write failed. We abort the write buffer.
                     * Reset state to reset.
                     */
                    sRWBufferConcatDownloadData.StateMachineState = RW_BUFFER_CONCAT_STATE_RESET;

                    /* Break out of the switch */
                    break;
                }
                /* We are done with header writing. Go to writing state */
                sRWBufferConcatDownloadData.StateMachineState = RW_BUFFER_CONCAT_STATE_CHILD_WRITE_IN_PROGRESS;

                /* Check if there is no residual data remaining after writing header */
                if( pendingDataLen == 0 )
                {
                    /* No residual data remaining to be written. We break from here so next time
                     * we start with RW_BUFFER_CONCAT_STATE_CHILD_WRITE_IN_PROGRESS state.
                     */
                    break;
                }
                /* Set a flag indicating that we are falling through to the next case statement. */
                fallthrough = TRUE;
            }
            /* There is still data to be written after writing header. Fallthrough to writing state. */
            case RW_BUFFER_CONCAT_STATE_CHILD_WRITE_IN_PROGRESS:
            {
                if( !fallthrough && (Offset < sRWBufferConcatDownloadData.ChildDownloadOffset) )
                {
                    /* We must be getting a repeat of some data...prepare accordingly.  As long as
                     * the data is a repeat as opposed to different data then there should be no
                     * issue re-writing flash with the same values without needing to erase flash.
                     */
                    sRWBufferConcatDownloadData.ChildDownloadOffset = Offset;
                    sRWBufferConcatDownloadData.ChildDownloadedSize = Offset;
                }

                /* Find write size. */
                writeSize = MIN(
                            (sRWBufferConcatDownloadData.ChildImageSize -
                                sRWBufferConcatDownloadData.ChildDownloadedSize),
                             pendingDataLen);

                /* Write child. */
                status = rwBufferWrite(sRWBufferConcatDownloadData.ChildBufferId,
                                       ptrCurrentData,
                                       sRWBufferConcatDownloadData.ChildDownloadOffset,
                                       writeSize);

                if( status == RW_BUFFER_STS_SUCCESS )
                {
                    /* Data written successfully.*/
                    sRWBufferConcatDownloadData.ChildDownloadOffset += writeSize;
                    sRWBufferConcatDownloadData.ChildDownloadedSize += writeSize;
                    ptrCurrentData += writeSize;
                    pendingDataLen -= writeSize;

                    /* Check for child completion.*/
                    if( sRWBufferConcatDownloadData.ChildDownloadedSize == sRWBufferConcatDownloadData.ChildImageSize )
                    {
                        /* Child write completed. Change state and fallthrough to write end */
                        sRWBufferConcatDownloadData.StateMachineState = RW_BUFFER_CONCAT_STATE_CHILD_WRITE_END;
                    }
                    else
                    {
                        /* Child write still not complete. Stay in writing in progress state */
                        break;
                    }
                }
                else
                {
                    /* Write failed. We abort the write buffer.
                     * Reset state to reset.
                     */
                    sRWBufferConcatDownloadData.StateMachineState = RW_BUFFER_CONCAT_STATE_RESET;

                    /* Break out of the switch */
                    break;
                }
            }

            /* Fallthrough to write end in case write completed */
            case RW_BUFFER_CONCAT_STATE_CHILD_WRITE_END:
            {
                /* Child write end */
                status = rwBufferWriteEnd(sRWBufferConcatDownloadData.ChildBufferId,
                                          RW_BUFFER_FLAGS_NONE);

                /* For future development, a validation of the image's secure image
                 * authentication may occur here, displaying a warning if the written
                 * image's authentication fails and will not work from a secure boot. */

                if( status == RW_BUFFER_STS_SUCCESS )
                {
                    /* Write success. Current child write has completed.
                     * Check whether this is last image.
                     */
                    if( (sRWBufferConcatDownloadData.ReceivedHeaderData.NextImageOffset == 0x00000000) ||
                        (sRWBufferConcatDownloadData.ReceivedHeaderData.NextImageOffset == 0xFFFFFFFF) )
                    {
                        /* Log Firmware Download Completed Event */
                        flashRegionId = rwBufferIdToFlashId( sRWBufferConcatDownloadData.ChildBufferId,
                                                             RW_BUFFER_OP_WRITE );
                        /* This function checks region ID and logs if it is for firmware */
                        rwBufferLogFwDownloadEvent(flashRegionId, FALSE);

                        /* This was the last image chunk. Go back to idle state and discard pending data
                         * if any. pendingDataLen will be non-zero especially in case of XMODEM download
                         * because the last XMODEM packet gets padded with 0x1A characters to make a 128
                         * byte data packet.
                         */
                        sRWBufferConcatDownloadData.StateMachineState = RW_BUFFER_CONCAT_STATE_RESET;
                        pendingDataLen = 0;

                        /* Mark download complete*/
                        sRWBufferConcatDownloadData.LastDownloadCompletedFlag = TRUE;
                    }
                    else
                    {
                        /* Another image is due. Get header */
                        sRWBufferConcatDownloadData.StateMachineState = RW_BUFFER_CONCAT_STATE_PARTIAL_HDR_RCVD;
                    }

                    /* Write end for current child buffer ID. Reset progress variables. */
                    sRWBufferConcatDownloadData.ChildDownloadedSize = 0;
                    sRWBufferConcatDownloadData.ChildImageSize      = 0;
                    sRWBufferConcatDownloadData.ReceivedHeaderLength = 0;
                }
                else
                {
                    /* Write failed. We abort the write buffer.
                     * Reset state to reset.
                     */
                    sRWBufferConcatDownloadData.StateMachineState = RW_BUFFER_CONCAT_STATE_RESET;
                }
                /* Break out of the switch */
                break;
            }
        }
    }

    return status;
}


/**
 * @Name:   rwBufferIsConcatDownloadComplete()
 *
 * @Description: This function returns whether download of last concatenated image
 *               has completed.
 *
 * @param BufferId There are different methods to check completion. These depend on
 *                 BufferId being used for the download.
 *
 * @param ValidImageSize Size of image downloaded. Used to ensure that the subimage
 *                       parsing code walks only the flash portion that has been
 *                       written and does not wander off into empty flash portions.
 *
 * @retval TRUE  Download completed.
 *
 * @retval FALSE Download not completed.
 *
 * @note The BufferId MUST be a firmware type buffer Id. This function is not intended
 *       to be used for any other buffer Ids.
 *
 *****************************************************************************/
BOOL rwBufferIsConcatDownloadComplete( RW_BUFFER_ID BufferId, U32 ValidImageSize )
{
    BOOL downloadCompleted = FALSE;
    HALI_FLASH_REGION_TYPE flashRegionId;
    U32 flashAbsoluteAddress, subImageOffset;
    PTR_CHAINED_HEADER ptrChainedHeader;

    switch ( BufferId )
    {
        case RW_BUFFER_ID_OEM_FIRMWARE_UPDATE:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP:

            /* These buffer IDs parse the firmware/chained headers during download of
             * split-concatenated images and in-place concatenated images. For these Ids,
             * the concatenated download state machine sets LastDownloadCompletedFlag to
             * indicate download completion.
             */
            downloadCompleted = sRWBufferConcatDownloadData.LastDownloadCompletedFlag;
            break;

        case RW_BUFFER_ID_DIRECT_REGION_0:
        case RW_BUFFER_ID_DIRECT_REGION_1:
        case RW_BUFFER_ID_DIRECT_REGION_2:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE:

            /* Other buffer Ids that translate to the firmware region do not parse the
             * firmware/chained headers. For example, direct access buffer Ids.
             * Since this function also gets called at the time the image is partially
             * downloaded, we need to check while parsing whether the chained subimages
             * are really written in flash.
             *
             * Download completion mechanism checks how much image has now been downloaded
             * and whether successive chained headers in concatenated chain have really
             * been downloaded etc.
             */
             flashRegionId = rwBufferIdToFlashId( BufferId, RW_BUFFER_OP_READ );
             flashAbsoluteAddress =  haliFlashGetRegionAddress( flashRegionId );

             subImageOffset = 0;

             /* Parse the concatenated image chain */
             while( subImageOffset < ValidImageSize )
             {
                ptrChainedHeader = (PTR_CHAINED_HEADER)(flashAbsoluteAddress+subImageOffset);

                if( (subImageOffset + sizeof(CHAINED_HEADER)) <= ValidImageSize )
                {
                   /* This header falls inside the downloaded image and is valid.
                    *
                    * Check if this is the last image.
                    */
                    if( (ptrChainedHeader->NextImageOffset == 0x00000000) ||
                        (ptrChainedHeader->NextImageOffset == 0xFFFFFFFF) )
                    {
                        if( (subImageOffset + ptrChainedHeader->ImageSize) == ValidImageSize )
                        {
                            /* This is the exact condition for download completion.
                             * The function returns failed otherwise.
                             */
                            downloadCompleted = TRUE;
                        }
                        break;
                    }
                    /* Go to next image */
                    subImageOffset += ptrChainedHeader->NextImageOffset;
                }
                else
                {
                    /* Next chained header has not yet been downloaded */
                    break;
                }
            }
            break;
        }

    return( downloadCompleted );
}

/**
 * @Name:   rwBufferInit()
 *
 * @Description: This function is called during the initialization process to
 *             assign OEM buffer handling callbacks and to provide status of
 *             the currently executing firmware image.
 *
 *
 *****************************************************************************/
void rwBufferInit( void )
{
    /* No download is currently in progress */
    sCurrentDownloadThreadHandle = NULL;

    if( gFwBootInfo.ActiveFwImage == HALI_INIT_FIRMWARE_IMAGE_2 )
    {
        gOemReadBufferZeroFlashId = HALI_FLASH_FIRMWARE_COPY_2;
    }
    else
    {
        gOemReadBufferZeroFlashId = HALI_FLASH_FIRMWARE_COPY_1;
    }
    oemRwBufferInit( );
}


/**
 * @Name: rwBufferCfgPageWriteInit()
 *
 * @Description: This function initializes the config page which is to be added/
 *               modified using buffer ID RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE.
 *
 * @param PageLen Length in bytes of the config page.
 *
 * @retval RW_BUFFER_STS_SUCCESS if config page init is successful.
 * @retval RW_BUFFER_STS_WRITE_FAILURE if config page init fails.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
static RW_BUFFER_STATUS rwBufferCfgPageWriteInit( U32 PageLen )
{
    sCfgPageIsBuffered = FALSE;

    if( PageLen > SCSI_MAX_RD_WRT_BUF_SIZE )
    {
        sCfgPageIsBuffered = TRUE;

        sPtrCfgPageWr = (PTR_HALI_CFG_USER_PAGE)malloc( PageLen );
        if( NULL == sPtrCfgPageWr )
        {
            return( RW_BUFFER_STS_WRITE_FAILURE );
        }
    }

    return( RW_BUFFER_STS_SUCCESS );
}


/**
 * @Name: rwBufferVerifyCfgPageData()
 *
 * @Description: This function verifies if provided config page data is valid.
 *
 * @param PageId ID of the config page.
 * @param PageLen Length in bytes of the config page.
 * @param Operation Specifies if read or write operation.
 *
 * @retval RW_BUFFER_STS_SUCCESS if provided config page data is ok.
 * @retval RW_BUFFER_STS_WRITE_SIZE_ERROR if write command with zero length.
 * @retval RW_BUFFER_STS_READ_SIZE_ERROR if read command with zero length.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
static RW_BUFFER_STATUS rwBufferVerifyCfgPageData( U32 PageId,
                                                   U32 PageLen,
                                                   RW_BUFFER_OPERATION Operation )
{
    /* Validation checks -
     *  - Cfg Page ID must be <= 0xFFFE
     *  - Cfg Page len must be > 0
     */

    if( PageId > 0xFFFE )
    {
        if( RW_BUFFER_OP_WRITE == Operation )
        {
            return( RW_BUFFER_STS_WRITE_INIT_FAILURE );
        }
        else
        {
            return( RW_BUFFER_STS_READ_INIT_FAILURE );
        }
    }

    if( 0 == PageLen )
    {
        if( RW_BUFFER_OP_WRITE == Operation )
        {
            return( RW_BUFFER_STS_WRITE_SIZE_ERROR );
        }
        else
        {
            return( RW_BUFFER_STS_READ_SIZE_ERROR );
        }
    }

    return( RW_BUFFER_STS_SUCCESS );
}


/**
 * @Name:   rwBufferWriteValidate()
 *
 * @Description: This function handles any parameter validation required before
 *             a write buffer operation.
 *
 * @param BufferId - Buffer ID about to be written.
 * @param Offset - The starting buffer offset.
 * @param Size - The size of the buffer operation.
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferWriteValidate( RW_BUFFER_ID BufferId,
                                        U32 Offset,
                                        U32 Size )
{
    RW_BUFFER_STATUS status;

    status = RW_BUFFER_STS_SUCCESS;
    switch( BufferId )
    {
        case RW_BUFFER_ID_DIRECT_REGION_0:
            /*
             * Do not place any restrictions on updating via region 0. The
             * region sizes are dictated by the flash table.
             * Performing strict checking against the flash table would prevent
             * allowing the flash table to ever be changed. For example,
             * increasing the size of the firmware regions.
             */
            status = oemRwBufferWriteValidate( BufferId, Offset, Size );
            break;

        case RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE:
        case RW_BUFFER_ID_DIRECT_REGION_1:
        case RW_BUFFER_ID_DIRECT_REGION_2:
        case RW_BUFFER_ID_DIRECT_REGION_3:
        case RW_BUFFER_ID_DIRECT_REGION_4:
        case RW_BUFFER_ID_DIRECT_REGION_5:
        case RW_BUFFER_ID_DIRECT_REGION_6:
        case RW_BUFFER_ID_DIRECT_REGION_7:
        case RW_BUFFER_ID_DIRECT_REGION_8:
        case RW_BUFFER_ID_DIRECT_REGION_9:
        case RW_BUFFER_ID_DIRECT_REGION_A:
        case RW_BUFFER_ID_DIRECT_REGION_B:
        case RW_BUFFER_ID_DIRECT_REGION_C:
        case RW_BUFFER_ID_DIRECT_REGION_D:
        case RW_BUFFER_ID_DIRECT_REGION_E:
        case RW_BUFFER_ID_DIRECT_REGION_F:
        case RW_BUFFER_ID_LOGICAL_UNIT_DATA:
        {
            /*
             * Check if this buffer ID is supported by an OEM function.
             */
            status = oemRwBufferWriteValidate( BufferId, Offset, Size );
            if( RW_BUFFER_STS_SUCCESS == status )
            {
                /*
                 * For buffers in flash, check that the offset and length do not
                 * extend beyond the flash region.
                 */
                status = rwBufferVerifyFlashRegionParameters( BufferId,
                                                              Offset,
                                                              Size,
                                                              RW_BUFFER_OP_WRITE );
            }
            break;
        }

        case RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE:
        {
            /*
             * Check if this buffer ID is supported by an OEM function.
             */
            status = oemRwBufferWriteValidate( BufferId, Offset, Size );
            if( RW_BUFFER_STS_SUCCESS == status )
            {
                status = rwBufferVerifyCfgPageData( Offset, Size,
                                                    RW_BUFFER_OP_WRITE );

                if( RW_BUFFER_STS_SUCCESS == status )
                {
                    status = rwBufferCfgPageWriteInit( Size );
                }
            }
            break;
        }

        case RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS:
        {
            status = oemRwBufferWriteValidate( BufferId, Offset, Size );

            if( status == RW_BUFFER_STS_INVALID_ID )
            {
                // OEM function chose to block the write request
                break;
            }

            /* *****************************************************************
             * 1. If OEM function returns USE_DEFAULT, then the access will
             *    be decided by the permissions in the RW access table.
             *
             * 2. If OEM returns STS_SUCCESS, then the access will be allowed
             *    as long as the address falls within the table regardless of
             *    the permissions.
             * 3. Call secure library routine to look up permissions for this
             *    address range, if the OEM routine returned RW_BUFFER_STS_SUCCESS
             *    then set SkipRwAddressTable flag to only validate the address
             *    range and skip permissions lookup as mentioned in the comment #2
             ********************************************************************/
            if ( seciRwAccessWriteValidate(Offset, Size,
                            (status == RW_BUFFER_STS_SUCCESS)?TRUE:FALSE ) )
            {
                // Access is granted
                status = RW_BUFFER_STS_SUCCESS;
            }
            else
            {
                status = RW_BUFFER_STS_INVALID_ID;
            }
            break;
        }

        case RW_BUFFER_ID_SPECIAL_INBAND_UART:
        {
            status = oemRwBufferWriteValidate( BufferId, Offset, Size );
            if( RW_BUFFER_STS_SUCCESS == status )
            {
                /*
                 *  In-band cli buffer id is a special case.  We will allow a
                 *  command to be executed if the buffer offset is zero and the
                 *  allocation length is within defined parameters, otherwise we
                 *  return an error.
                 */
                if( (Offset == 0) &&
                    ( (Size >= RW_BUFFER_INBAND_MIN_WRITE_LEN) &&
                      (Size <= RW_BUFFER_INBAND_MAX_WRITE_LEN) ) )
                {
                    status = RW_BUFFER_STS_SUCCESS;
                }
                else
                {
                    status = RW_BUFFER_STS_WRITE_FAILURE;
                }
            }
            break;
        }

        case RW_BUFFER_ID_SM_API:
        {
            status = oemRwBufferWriteValidate( BufferId, Offset, Size );
            break;
        }

        case RW_BUFFER_ID_SPECIAL_NETWORK_INFO:
        {
            /*
             *  RW_BUFFER_ID_SPECIAL_NETWORK_INFO is not a valid buffer ID for
             *  write requests.
             */
             status = RW_BUFFER_STS_WRITE_FAILURE;
             break;
        }

        case RW_BUFFER_ID_SPECIAL_8_BIT_ACCESS:
        case RW_BUFFER_ID_SPECIAL_16_BIT_ACCESS:
        case RW_BUFFER_ID_SPECIAL_FLASH_ACCESS:
        case RW_BUFFER_ID_LOGICAL_TRACE:
        case RW_BUFFER_ID_LOGICAL_LOG_DECODE:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE:
        case RW_BUFFER_ID_LOGICAL_TRACE_DECODE:
        {
            /*
             * These buffer ID(s) are not currently implemented.
             */
            status = RW_BUFFER_STS_UNSUPPORTED_ID;
            break;
        }

        case RW_BUFFER_ID_OEM_FIRMWARE_UPDATE:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP:
        {
            /*
             *  This could be single image or could be concatenated images.
             *  Nothing is required to be done here. Validation happens at later
             *  stage for individual images. We cannot know in advance whether
             *  the image can be downloaded to individual regions without actually
             *  looking at the concatenated headers.
             */
            break;
        }

        default:
        {
            /*
             * Check if this buffer ID is supported by an OEM function.
             */
            status = oemRwBufferWriteValidate( BufferId, Offset, Size );
            break;
        }
    }

    /*
     * Additional check for security purpose;
     * there is a max # of times allowed for fw update without reboot
     */
    if (status == RW_BUFFER_STS_SUCCESS)
    {
        if ((fwUpdateCount >= MAX_FIRMWARE_UPDATE_WITHOUT_REBOOT) &&
            rwBufferIdWriteToFwUpdateRegionLimited(BufferId) &&
            (Offset == 0) && (Size != sizeof(FW_HEADER)))
        {
            status = RW_BUFFER_STS_FLASHUPDATE_FAILED;
        }
    }

    return( status );
}

/**
 * @Name:   rwBufferReadValidate()
 *
 * @Description: This function handles any parameter validation required before
 *             a read buffer operation.
 *
 * @param BufferId - Buffer ID about to be read.
 * @param Offset - The starting buffer offset.
 * @param Size - The size of the buffer operation.
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferReadValidate( RW_BUFFER_ID BufferId,
                                       U32 Offset,
                                       U32 Size )
{
    RW_BUFFER_STATUS status;
    U32 bufferSize;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_PAGE_VISIBLE_HEADER visibleHdr = {0};

    status = RW_BUFFER_STS_SUCCESS;

    switch( BufferId )
    {
        case RW_BUFFER_ID_DIRECT_REGION_0:
        case RW_BUFFER_ID_DIRECT_REGION_1:
        case RW_BUFFER_ID_DIRECT_REGION_2:
        case RW_BUFFER_ID_DIRECT_REGION_3:
        case RW_BUFFER_ID_DIRECT_REGION_4:
        case RW_BUFFER_ID_DIRECT_REGION_5:
        case RW_BUFFER_ID_DIRECT_REGION_6:
        case RW_BUFFER_ID_DIRECT_REGION_7:
        case RW_BUFFER_ID_DIRECT_REGION_8:
        case RW_BUFFER_ID_DIRECT_REGION_9:
        case RW_BUFFER_ID_DIRECT_REGION_A:
        case RW_BUFFER_ID_DIRECT_REGION_B:
        case RW_BUFFER_ID_DIRECT_REGION_C:
        case RW_BUFFER_ID_DIRECT_REGION_D:
        case RW_BUFFER_ID_DIRECT_REGION_E:
        case RW_BUFFER_ID_DIRECT_REGION_F:
        case RW_BUFFER_ID_OEM_FIRMWARE_UPDATE:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP:
        case RW_BUFFER_ID_LOGICAL_UNIT_DATA:
        {
            status = oemRwBufferReadValidate( BufferId, Offset, Size );
            if (status != RW_BUFFER_STS_SUCCESS)
            {
                break;
            }
            /* Drop through to verify FLASH Region parameters */
        }
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE:
        {
            /*
             * For buffers in flash, check that the offset and length do not
             * extend beyond the flash region.
             */
            status = rwBufferVerifyFlashRegionParameters( BufferId,
                                                          Offset, Size,
                                                          RW_BUFFER_OP_READ );
            break;
        }

        case RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE:
        {
            U32 cfgPageId;
            U32 cfgRegionId;

            status = oemRwBufferReadValidate( BufferId, Offset, Size );
            if (status != RW_BUFFER_STS_SUCCESS)
            {
                // OEM function chose to block the read request
                break;
            }

            /* Unpack the Offset field to fetch Page Id and Region Id */
            cfgPageId = Offset >> 16;

            cfgRegionId = (Offset & 0x0000FF00) >> 8;

            /*
             *  Region ID specified in CDB is mapped as follows. This mapping
             *  is done so that region specified in CDB is independent of the
             *  internal enum values used, just in case they change in future
             *  - Region specified in CDB = RW_BUF_CFG_PAGE_ANY_REGION
             *        : read from ANY region
             *  - Region specified in CDB = RW_BUF_CFG_PAGE_PERSISTENT_REGION
             *        : read  from Persistent region
             *  - Region specified in CDB = RW_BUF_CFG_PAGE_MFG_REGION
             *        : read from Manufacturing region
             *  - Region specified in CDB = RW_BUF_CFG_PAGE_UNIT_DATA_REGION
             *        : read from Unit Specific Data region
             *  - Region specified in CDB = RW_BUF_CFG_PAGE_ANY_DEFAULT_REGION
             *        : read from ANY_DEFAULT region
             *  - If any other value is specified, command will be failed with
             *    Check Condition as sense key as 5/24/0 (Illegal request/Invalid
             *    Field in CDB
             */
            switch( cfgRegionId )
            {
                case RW_BUF_CFG_PAGE_ANY_REGION:
                {
                    cfgRegionId = HALI_CFG_ANY_REGION;
                    break;
                }
                case RW_BUF_CFG_PAGE_PERSISTENT_REGION:
                {
                    cfgRegionId = HALI_CFG_PERSISTENT_REGION;
                    break;
                }
                case RW_BUF_CFG_PAGE_MFG_REGION:
                {
                    cfgRegionId = HALI_CFG_MFG_REGION;
                    break;
                }
                case RW_BUF_CFG_PAGE_UNIT_DATA_REGION:
                {
                    cfgRegionId = HALI_CFG_USD_REGION;
                    break;
                }
                case RW_BUF_CFG_PAGE_ANY_DEFAULT_REGION:
                {
                    cfgRegionId = HALI_CFG_ANY_DEFAULT_REGION;
                    break;
                }
                default:
                {
                    cfgRegionId = HALI_CFG_INVALID_REGION;

                    /* Region ID in CDB is invalid. Set status as READ_FAILURE
                     * which will fail the READ command with Invalid CDB */
                    status = RW_BUFFER_STS_READ_FAILURE;

                    break;
                }
            }

            if( RW_BUFFER_STS_SUCCESS == status )
            {
                status = rwBufferVerifyCfgPageData( cfgPageId, Size,
                                                    RW_BUFFER_OP_READ );
            }

            if( RW_BUFFER_STS_SUCCESS == status )
            {
                HALI_CFG_STATUS cfgPageReadStatus;

                offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR;

                cfgPageReadStatus = haliCfgReadBuffered( (HALI_CFG_REGION_TYPE)cfgRegionId,
                                                         (HALI_CFG_PAGE_ID)cfgPageId,
                                                         offsetRdFlag,
                                                         (PU8)&visibleHdr,
                                                         sizeof(HALI_CFG_PAGE_VISIBLE_HEADER),
                                                         NULL);

                if( (cfgPageReadStatus == HALI_CFG_SUCCESS) ||
                    (cfgPageReadStatus == HALI_CFG_OVERFLOW) )
                {
                    sPtrCfgPageRd = haliMalloc( HALI_MEMORY_ID_IMEM, visibleHdr.PageLength);

                    if( sPtrCfgPageRd != NULL )
                    {
                        cfgPageReadStatus = haliCfgReadBuffered( (HALI_CFG_REGION_TYPE)cfgRegionId,
                                                                 (HALI_CFG_PAGE_ID)cfgPageId,
                                                                 offsetRdFlag,
                                                                 (PU8)sPtrCfgPageRd,
                                                                 visibleHdr.PageLength,
                                                                 NULL);
                    }
                }

                if( ( cfgPageReadStatus != HALI_CFG_SUCCESS ) ||
                    ( sPtrCfgPageRd == NULL) ||
                    ( Size > visibleHdr.PageLength ) )
                {
                    status = RW_BUFFER_STS_READ_FAILURE;

                    /* Freeing buffer if read failed */
                    if( sPtrCfgPageRd != NULL )
                    {
                        free(sPtrCfgPageRd);
                        sPtrCfgPageRd = NULL;
                    }
                }
            }

            break;
        }

        case RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS:
        {
            status = oemRwBufferReadValidate( BufferId, Offset, Size );
            if (status == RW_BUFFER_STS_INVALID_ID)
            {
                // OEM function chose to block the read request
                break;
            }

            /* *****************************************************************
             * 1. If OEM function returns USE_DEFAULT, then the access will
             *    be decided by the permissions in the RW access table.
             *
             * 2. If OEM returns STS_SUCCESS, then the access will be allowed
             *    as long as the address falls within the table regardless of
             *    the permissions.
             * 3. Call secure library routine to look up permissions for this
             *    address range, if the OEM routine returned RW_BUFFER_STS_SUCCESS
             *    then set SkipRwAddressTable flag to only validate the address
             *    range and skip permissions lookup as mentioned in the comment #2
             ********************************************************************/
            if ( seciRwAccessReadValidate(Offset, Size,
                            (status == RW_BUFFER_STS_SUCCESS)?TRUE:FALSE ) )
            {
                // Access is granted
                status = RW_BUFFER_STS_SUCCESS;
            }
            else
            {
                status = RW_BUFFER_STS_INVALID_ID;
            }
            break;
        }

        case RW_BUFFER_ID_LOGICAL_LOG:
        {
            status = oemRwBufferReadValidate( BufferId, Offset, Size );
            if (status == RW_BUFFER_STS_SUCCESS)
            {
                /* For log buffers, get the size, and there is only one buffer */
                if( haliLogGetBufferParameters(&bufferSize) )
                {
                    /* See if the total request runs off the end of the buffer. */
                    if( (Offset + Size) > bufferSize )
                    {
                        status = RW_BUFFER_STS_READ_SIZE_ERROR;
                    }
                }
                else
                {
                    status = RW_BUFFER_STS_READ_FAILURE;
                }
            }

            break;
        }

        case RW_BUFFER_ID_LOGICAL_TRACE:
        {
            status = oemRwBufferReadValidate( BufferId, Offset, Size );
            if (status == RW_BUFFER_STS_SUCCESS)
            {
                /* Read the size of the buffer - the DataOnly flag is false for RW
                 * buffer.
                 */
                if( haliTraceGetBufferParameters(&bufferSize, FALSE) )
                {
                    if( Offset != 0 )
                    {
                        status = RW_BUFFER_STS_READ_SIZE_ERROR;
                    }
                }
                else
                {
                    status = RW_BUFFER_STS_READ_FAILURE;
                }
            }

            break;
        }

        case RW_BUFFER_ID_SPECIAL_8_BIT_ACCESS:
        case RW_BUFFER_ID_SPECIAL_16_BIT_ACCESS:
        case RW_BUFFER_ID_SPECIAL_FLASH_ACCESS:
        {
            /*
             * These buffer ID(s) are not currently implemented.
             */
            status = RW_BUFFER_STS_UNSUPPORTED_ID;
            break;
        }

        case RW_BUFFER_ID_SPECIAL_INBAND_UART:
        {
            status = oemRwBufferReadValidate( BufferId, Offset, Size );
            if (status == RW_BUFFER_STS_SUCCESS)
            {
                /* validate the read buffer request fields. */
                status = inBandUartReadValidate( Offset, Size );
            }
            break;
        }

        case RW_BUFFER_ID_SM_API:
        {
            status = oemRwBufferReadValidate( BufferId, Offset, Size );
            break;
        }

        case RW_BUFFER_ID_SPECIAL_NETWORK_INFO:
        {
            if( ( Offset != 0 ) ||
                ( Size < ( sizeof(RW_BUFFER_NETWORK_INFO) ) ) )
            {
                status = RW_BUFFER_STS_READ_SIZE_ERROR;
            }
            break;
        }

        case RW_BUFFER_ID_LOGICAL_LOG_DECODE:
        {
            status = oemRwBufferReadValidate( BufferId, Offset, Size );
            if (status == RW_BUFFER_STS_SUCCESS)
            {
                if( haliLogDecodeBufferReadValidate(Offset, Size) == FALSE )
                {
                    status = RW_BUFFER_STS_READ_INIT_FAILURE;
                }
            }
            break;
        }

        case RW_BUFFER_ID_LOGICAL_TRACE_DECODE:
        {
            status = oemRwBufferReadValidate( BufferId, Offset, Size );
            if (status == RW_BUFFER_STS_SUCCESS)
            {
                if( haliTraceDecodeBufferReadValidate(Offset, Size) == FALSE )
                {
                    status = RW_BUFFER_STS_READ_INIT_FAILURE;
                }
            }
            break;
        }

        case RW_BUFFER_ID_PLATFORM_OPERATIONS:
        default:
        {
            /*
             * Check if this buffer ID is supported by an OEM function.
             */
            status = oemRwBufferReadValidate( BufferId, Offset, Size );
            break;
        }
    }

    return( status );
}

/**
 * @Name:   rwBufferWriteStart()
 *
 * @Description: This function handles any pre-processing that's needed before a
 *               write buffer operation.
 *
 * @param BufferId - Buffer ID about to be written.
 * @param Flags - Describes the type of initialization needed.
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferWriteStart( RW_BUFFER_ID BufferId,
                                     U8 Flags )
{
    HALI_FLASH_REGION_TYPE flashRegionId;
    HALI_FLASH_STATUS flashStatus;
    RW_BUFFER_STATUS status = RW_BUFFER_STS_SUCCESS;
    HALI_OS_HANDLE currentThread;

    currentThread = haliOsThreadIdentify();

    /* Set sCurrentDownloadThreadHandle to currentThread for firmware upgrade/update buffer IDs */
    if( rwBufferIsFwDownloadId(BufferId) == TRUE )
    {
        if( sCurrentDownloadThreadHandle != currentThread )
        {
            if( sCurrentDownloadThreadHandle == NULL )
            {
                if( Flags & RW_BUFFER_FLAGS_DISPLAY_TRACE )
                {
                    /* New download about to start */
                    FW_TRACE2_MACRO( HALI_TRACE_SEVERITY_INFO,
                                     FW_TRACE_STR_RW_BUFFER_NEW_DOWN,
                                     FW_TRACE_MASK_GENERAL,
                                     BufferId,
                                     currentThread );
                }
            }
            else if( Flags & RW_BUFFER_FLAGS_DISPLAY_TRACE )
            {
                /* There was a download in progress that was preempted in
                 * favor of this one about to start.
                 */
                FW_TRACE3_MACRO( HALI_TRACE_SEVERITY_INFO,
                                 FW_TRACE_STR_RW_BUFFER_NEW_DOWN_PREEMPT,
                                 FW_TRACE_MASK_GENERAL,
                                 BufferId,
                                 currentThread,
                                 sCurrentDownloadThreadHandle );
            }

            /* Set the current download with the current thread handle */
            sCurrentDownloadThreadHandle = currentThread;
        }
    }

    switch( BufferId )
    {
        case RW_BUFFER_ID_DIRECT_REGION_0:
            /*
             * Place no restrictions on updating if starting from the beginning of flash
             * and erase it as new data arrives.
             */
            break;

        /* These cases fallthrough to a common erase operation. */
        case RW_BUFFER_ID_DIRECT_REGION_1:
        case RW_BUFFER_ID_DIRECT_REGION_2:
        case RW_BUFFER_ID_DIRECT_REGION_3:
        case RW_BUFFER_ID_DIRECT_REGION_4:
        case RW_BUFFER_ID_DIRECT_REGION_5:
        case RW_BUFFER_ID_DIRECT_REGION_6:
        case RW_BUFFER_ID_DIRECT_REGION_7:
        case RW_BUFFER_ID_DIRECT_REGION_8:
        case RW_BUFFER_ID_DIRECT_REGION_9:
        case RW_BUFFER_ID_DIRECT_REGION_A:
        case RW_BUFFER_ID_DIRECT_REGION_B:
        case RW_BUFFER_ID_DIRECT_REGION_C:
        case RW_BUFFER_ID_DIRECT_REGION_D:
        case RW_BUFFER_ID_DIRECT_REGION_E:
        case RW_BUFFER_ID_DIRECT_REGION_F:
        {
            /*
             * Check if the caller is requesting to erase the region.
             */
            if( (Flags & RW_BUFFER_FLAGS_ERASE) != 0 )
            {
                flashRegionId = rwBufferIdToFlashId( BufferId, RW_BUFFER_OP_WRITE );
                flashStatus = haliFlashRegionErase( flashRegionId );
                if( flashStatus != HALI_FLASH_SUCCESS )
                {
                    status = RW_BUFFER_STS_WRITE_INIT_FAILURE;
                }
            }
            break;
        }

        case RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE:
        {
            if( sCfgPageIsBuffered )
            {
                sPtrCfgPageWrDataOffset = (PU8)sPtrCfgPageWr;
            }
            break;
        }

        case RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE:
        {
            /*
             * Check if the caller is requesting to erase the region.
             */
            if( (Flags & RW_BUFFER_FLAGS_ERASE) != 0 )
            {
                /*
                 * Before writing the firmware image areas, complement the other
                 * image's firmware signature as a part erase procedure so the
                 * newly loaded image will be the one that's executed.
                 */
                status = rwBufferEraseAndComplementFwSignature( BufferId );
            }
            break;
        }

        case RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS:
        case RW_BUFFER_ID_SPECIAL_INBAND_UART:
        case RW_BUFFER_ID_SM_API:
        case RW_BUFFER_ID_SPECIAL_NETWORK_INFO:
        case RW_BUFFER_ID_LOGICAL_LOG:
        case RW_BUFFER_ID_LOGICAL_UNIT_DATA:
        {
            /*
             * There is nothing to do for these buffers.
             */
            break;
        }

        case RW_BUFFER_ID_SPECIAL_8_BIT_ACCESS:
        case RW_BUFFER_ID_SPECIAL_16_BIT_ACCESS:
        case RW_BUFFER_ID_SPECIAL_FLASH_ACCESS:
        case RW_BUFFER_ID_LOGICAL_TRACE:
        case RW_BUFFER_ID_LOGICAL_LOG_DECODE:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE:
        case RW_BUFFER_ID_LOGICAL_TRACE_DECODE:
        {
            /*
             * These buffer ID(s) are not currently implemented.
             */
            status = RW_BUFFER_STS_UNSUPPORTED_ID;
            break;
        }

        case RW_BUFFER_ID_PLATFORM_OPERATIONS:
        {
            /* Nothing is required to be done */
            break;
        }

        case RW_BUFFER_ID_OEM_FIRMWARE_UPDATE:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP:
        {
            /*
             *  This could be single image or could be concatenated images.
             *  Nothing is required to be done here. Write start happens at later
             *  stage for individual images. We cannot know in advance to which regions
             *  the image is getting downloaded without looking at the concatenated headers.
             */
            status = oemRwBufferWriteStart( BufferId, Flags );
            break;
        }

        default:
        {
            /*
             * Check if this buffer ID is supported by an OEM function.
             */
            status = oemRwBufferWriteStart( BufferId, Flags );
            break;
        }
    }
    return(status);
}

/**
 * @Name:   rwBufferReadStart()
 *
 * @Description: This function handles any pre-processing that's needed before a
 *             write buffer operation.
 *
 * @param BufferId - Buffer ID about to be read.
 * @param Flags - Describes the type of initialization needed.
 *                See RW_BUFFER_FLAGS defines.
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferReadStart( RW_BUFFER_ID BufferId,
                                    U8 Flags )
{
    RW_BUFFER_STATUS status;

    status = RW_BUFFER_STS_SUCCESS;
    switch( BufferId )
    {
        case RW_BUFFER_ID_OEM_FIRMWARE_UPDATE:
        case RW_BUFFER_ID_DIRECT_REGION_0:
        case RW_BUFFER_ID_DIRECT_REGION_1:
        case RW_BUFFER_ID_DIRECT_REGION_2:
        case RW_BUFFER_ID_DIRECT_REGION_3:
        case RW_BUFFER_ID_DIRECT_REGION_4:
        case RW_BUFFER_ID_DIRECT_REGION_5:
        case RW_BUFFER_ID_DIRECT_REGION_6:
        case RW_BUFFER_ID_DIRECT_REGION_7:
        case RW_BUFFER_ID_DIRECT_REGION_8:
        case RW_BUFFER_ID_DIRECT_REGION_9:
        case RW_BUFFER_ID_DIRECT_REGION_A:
        case RW_BUFFER_ID_DIRECT_REGION_B:
        case RW_BUFFER_ID_DIRECT_REGION_C:
        case RW_BUFFER_ID_DIRECT_REGION_D:
        case RW_BUFFER_ID_DIRECT_REGION_E:
        case RW_BUFFER_ID_DIRECT_REGION_F:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP:
        case RW_BUFFER_ID_LOGICAL_UNIT_DATA:
        case RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS:
        case RW_BUFFER_ID_SPECIAL_INBAND_UART:
        case RW_BUFFER_ID_SM_API:
        case RW_BUFFER_ID_SPECIAL_NETWORK_INFO:
        case RW_BUFFER_ID_LOGICAL_LOG:
        case RW_BUFFER_ID_LOGICAL_LOG_DECODE:
        case RW_BUFFER_ID_LOGICAL_TRACE_DECODE:
        {
            /*
             * Currently no need to do anything to these buffers before reading.
             */
            break;
        }

        case RW_BUFFER_ID_SPECIAL_8_BIT_ACCESS:
        case RW_BUFFER_ID_SPECIAL_16_BIT_ACCESS:
            /*
             * These buffer ID(s) are not currently implemented.
             */
            status = RW_BUFFER_STS_UNSUPPORTED_ID;
            break;

        case RW_BUFFER_ID_LOGICAL_TRACE:
        {
            if( haliTraceGetTraceBufferLock() == FALSE)
            {
                status = RW_BUFFER_STS_READ_INIT_FAILURE;
            }
            break;
        }

        case RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE:
        {
            sPtrCfgPageRdDataOffset = (PU8)sPtrCfgPageRd;
            break;
        }

        case RW_BUFFER_ID_SPECIAL_FLASH_ACCESS:
        {
            /*
             * These buffer ID(s) are not currently implemented.
             */
            status = RW_BUFFER_STS_UNSUPPORTED_ID;
            break;
        }

        case RW_BUFFER_ID_PLATFORM_OPERATIONS:
        {
            /* Nothing is required to be done */
            break;
        }

        default:
        {
            /*
             * Check if this buffer ID is supported by an OEM function.
             */
            status = oemRwBufferReadStart( BufferId, Flags );
            break;
        }
    }
    return(status);
}

/**
 * @Name:   rwBufferWrite()
 *
 * @Description: This function handles a write buffer request. The specified
 *               amount of data is written to the given buffer ID.
 *
 * @param BufferId - Buffer ID to write
 * @param PtrSrcData - Location of the data to write
 * @param Offset - Offset within the buffer to start writing to
 * @param Size - Amount of data in bytes to write
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferWrite( RW_BUFFER_ID BufferId,
                                void *PtrSrcData,
                                U32 Offset,
                                U32 Size )
{
    HALI_FLASH_REGION_TYPE flashRegionId;
    RW_BUFFER_STATUS status;
    HALI_FLASH_STATUS flashStatus;
    RW_BUFFER_POINTER srcBuffer, dstBuffer;
    LOG_STATUS logStatus;
    U32 flashOffset;
    U32 i;
    HALI_OS_HANDLE currentThread;

    currentThread = haliOsThreadIdentify();

    /* Set sCurrentDownloadThreadHandle to currentThread for firmware upgrade/update buffer IDs */
    if( rwBufferIsFwDownloadId(BufferId) == TRUE )
    {
        if( sCurrentDownloadThreadHandle == NULL )
        {
            /* This is a new download */
            sCurrentDownloadThreadHandle = currentThread;
        }
        else if( (sCurrentDownloadThreadHandle != currentThread) && (Offset == 0) )
        {
            /* If this download comes from a different source than the current one
             * but it has an offset zero then this download preempts the current
             * one.
             */
            FW_TRACE3_MACRO( HALI_TRACE_SEVERITY_INFO,
                             FW_TRACE_STR_RW_BUFFER_NEW_DOWN_PREEMPT,
                             FW_TRACE_MASK_GENERAL,
                             BufferId,
                             currentThread,
                             sCurrentDownloadThreadHandle );

            sCurrentDownloadThreadHandle = currentThread;
        }
    }

    if( (sCurrentDownloadThreadHandle == currentThread) ||
        (rwBufferIsFwDownloadId(BufferId) == FALSE) )
    {
        status = rwBufferWriteValidate( (RW_BUFFER_ID)BufferId, Offset, Size);
        if( RW_BUFFER_STS_SUCCESS == status )
        {
            switch( BufferId )
            {
                case RW_BUFFER_ID_DIRECT_REGION_0:
                {
                    /*
                     * Updating the boot loader is handled differently. The boot loader
                     * contains the flash table which dictates the flash layout. Since
                     * changes may need to be made to the flash table itself on an update,
                     * the information in the table can't be used. So when updating the
                     * boot loader each chunk is erased on the fly.
                     */
                    flashOffset =  haliFlashGetRegionAddress( HALI_FLASH_SBR_BOOTLOADER_1 );
                    flashOffset -= gFwBootInfo.FlashBaseAdd;
                    /*
                     * FlashOffset will be zero for the current boot loader region.
                     */
                    flashOffset += Offset;
                    flashStatus = haliFlashEraseAndWrite( PtrSrcData, flashOffset, Size );
                    if( flashStatus != HALI_FLASH_SUCCESS )
                    {
                        status = RW_BUFFER_STS_WRITE_FAILURE;
                    }

                    break;
                }

                case RW_BUFFER_ID_DIRECT_REGION_1:
                case RW_BUFFER_ID_DIRECT_REGION_2:
                case RW_BUFFER_ID_DIRECT_REGION_3:
                case RW_BUFFER_ID_DIRECT_REGION_4:
                case RW_BUFFER_ID_DIRECT_REGION_5:
                case RW_BUFFER_ID_DIRECT_REGION_6:
                case RW_BUFFER_ID_DIRECT_REGION_7:
                case RW_BUFFER_ID_DIRECT_REGION_8:
                case RW_BUFFER_ID_DIRECT_REGION_9:
                case RW_BUFFER_ID_DIRECT_REGION_A:
                case RW_BUFFER_ID_DIRECT_REGION_B:
                case RW_BUFFER_ID_DIRECT_REGION_C:
                case RW_BUFFER_ID_DIRECT_REGION_D:
                case RW_BUFFER_ID_DIRECT_REGION_E:
                case RW_BUFFER_ID_DIRECT_REGION_F:
                {
                    flashRegionId = rwBufferIdToFlashId( BufferId, RW_BUFFER_OP_WRITE );

                    if( (0x00 == Offset) && (FALSE == rwBufferIsConcatBufferId()) )
                    {
                        sBufferId = BufferId;
                    }

                    flashStatus = haliFlashRegionWrite( PtrSrcData, flashRegionId, Offset, Size );
                    if( flashStatus != HALI_FLASH_SUCCESS )
                    {
                        status = RW_BUFFER_STS_WRITE_FAILURE;
                    }
                    break;
                }

                case RW_BUFFER_ID_LOGICAL_UNIT_DATA:
                {
                    flashRegionId = rwBufferIdToFlashId( BufferId, RW_BUFFER_OP_WRITE );

                    /* Validate incoming USD image header */
                    if ( Offset == 0x00 )
                    {
                        if ( haliIsUnitSpecificImageHeaderValid( PtrSrcData ) == FALSE )
                        {
                            status = RW_BUFFER_STS_INVALID_USD_IMAGE_HEADER;
                        }
                        else
                        {
                            /* Erase Unit Specific region, before writing */
                            flashStatus = haliFlashRegionErase( flashRegionId );

                            if ( flashStatus != HALI_FLASH_SUCCESS )
                            {
                                status = RW_BUFFER_STS_WRITE_INIT_FAILURE;
                            }
                        }
                    }

                    if ( status == RW_BUFFER_STS_SUCCESS )
                    {
                        flashStatus = haliFlashRegionWrite( PtrSrcData, flashRegionId, Offset, Size );

                        if ( flashStatus != HALI_FLASH_SUCCESS )
                        {
                            status = RW_BUFFER_STS_WRITE_FAILURE;
                        }
                    }

                    break;
                }

                case RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE:
                {
                    if( sCfgPageIsBuffered )
                    {
                        memcpy( sPtrCfgPageWrDataOffset, PtrSrcData, Size );
                        sPtrCfgPageWrDataOffset += Size;
                    }
                    else
                    {
                        /* Page is smaller than 4K so buffering is not needed
                         * and write shall be done in a single shot now.
                         */
                        sPtrCfgPageWr = (PTR_HALI_CFG_USER_PAGE)PtrSrcData;
                        if( haliCfgWrite( sPtrCfgPageWr ) != HALI_CFG_SUCCESS )
                        {
                            status = RW_BUFFER_STS_WRITE_FAILURE;
                        }
                    }

                    break;
                }

                case RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE:
                {
                    /* This is an internal BufferId case used when processing
                     * a concatenated header and image */
                    flashRegionId = rwBufferIdToFlashId( BufferId, RW_BUFFER_OP_WRITE );

#if RWBUFFER_ENABLE_HDRCHECKS
                    /*
                     * If this is the first firmware block, check the header for
                     * validity.
                     */
                    if( Offset == 0 )
                    {
                        PTR_FW_HEADER ptrFwHeader = NULL;
                        U32 fwFamily, oemFamily;

                        /* Getting firmware region base address */
                        ptrFwHeader = (PTR_FW_HEADER) PtrSrcData;

                        /* Lock flash access for read */
                        haliFlashLock( HALI_FLASH_ACCESS_READ );

                        /*
                         *  Verify the firmware signature and firmware size are valid.
                         */
                        if( !(( ptrFwHeader->Signature0  == MPI_FW_HEADER_SIGNATURE_0 ) &&
                              ( ptrFwHeader->Signature1  == MPI_FW_HEADER_SIGNATURE_1 ) &&
                              ( ptrFwHeader->Signature2  == MPI_FW_HEADER_SIGNATURE_2 ) &&
                              ( ptrFwHeader->FwImageSize != HALI_FLASH_INVALID_REGION_ADDRESS )) )
                        {
                            /* invalid header, error */
                            status = RW_BUFFER_STS_WRITE_FAILURE;
                        }

                        /* Release this Read Lock instance on flash */
                        haliFlashUnlock( HALI_FLASH_ACCESS_READ );

                        if ( status != RW_BUFFER_STS_SUCCESS )
                        {
                            break;
                        }
                    }
#endif

                    flashStatus = haliFlashRegionWrite( PtrSrcData, flashRegionId, Offset, Size );
                    if( flashStatus != HALI_FLASH_SUCCESS )
                    {
                        status = RW_BUFFER_STS_WRITE_FAILURE;
                    }

                    /*
                     * Change Read Buffer 0 to now point to the buffer being written.
                     */
                    gOemReadBufferZeroFlashId = flashRegionId;
                    break;
                }

                case RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS:
                {
                    dstBuffer.PtrLongWord = (PU32)Offset;
                    srcBuffer.PtrVoid = PtrSrcData;
                    for( i = 0; i < Size; i+= sizeof(U32) )
                    {
                        *dstBuffer.PtrLongWord = *srcBuffer.PtrLongWord;
                        dstBuffer.PtrLongWord++;
                        srcBuffer.PtrLongWord++;
                    }
                    break;
                }

                case RW_BUFFER_ID_SPECIAL_INBAND_UART:
                {
                    /* Handle writing command from SCSI write data. */
                    status = inBandUartWriteCommandBuffer( Size, PtrSrcData );
                    break;
                }

                case RW_BUFFER_ID_SM_API:
                {
                    status = (RW_BUFFER_STATUS)smApiHandleScsiWriteCmd( Size, PtrSrcData );
                    break;
                }

                case RW_BUFFER_ID_SPECIAL_NETWORK_INFO:
                {
                    /* Nothing to do for this buffer ID */
                    break;
                }

                case RW_BUFFER_ID_LOGICAL_LOG:
                {
                    /* The write buffer for the log logical ID ignores size and
                     * offset.  Once the write buffer is sent, the logs are cleared.
                     */
                    logStatus = haliLogClearLogs();
                    if( logStatus == LOG_STATUS_SUCCESS )
                    {
                        status = RW_BUFFER_STS_SUCCESS;
                    }
                    else
                    {
                        status = RW_BUFFER_STS_WRITE_FAILURE;
                    }
                    break;
                }

                case RW_BUFFER_ID_SPECIAL_8_BIT_ACCESS:
                case RW_BUFFER_ID_SPECIAL_16_BIT_ACCESS:
                case RW_BUFFER_ID_SPECIAL_FLASH_ACCESS:
                case RW_BUFFER_ID_LOGICAL_TRACE:
                case RW_BUFFER_ID_LOGICAL_LOG_DECODE:
                case RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE:
                case RW_BUFFER_ID_LOGICAL_TRACE_DECODE:
                {
                    /*
                     * These buffer ID(s) are not currently implemented.
                     */
                    status = RW_BUFFER_STS_UNSUPPORTED_ID;
                    break;
                }

                case RW_BUFFER_ID_PLATFORM_OPERATIONS:
                {
                    U32 opCode = Offset;
                    status = rwBufferCommandWrite(PtrSrcData, opCode, Size);
                    break;
                }

                case RW_BUFFER_ID_OEM_FIRMWARE_UPDATE:
                case RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP:
                {
                    /*
                     *  Supply the data to concatenated image write handler. This will
                     *  internally write to child buffer IDs.
                     */
                    sBufferId = BufferId;
                    if( Offset == 0 )
                    {
                        /* Log Firmware Download Initiated Event*/
                        flashRegionId = rwBufferIdToFlashId( BufferId,
                                                             RW_BUFFER_OP_WRITE );
                        rwBufferLogFwDownloadEvent( flashRegionId, TRUE );
                    }

                    status = rwBufferConcatImageWriteHandler( PtrSrcData,
                                                              Offset,
                                                              Size );
                    sBufferId = RW_BUFFER_ID_INVALID;
                    break;
                }

                default:
                {
                    /*
                     * Check if this buffer ID is supported by an OEM function.
                     */
                    status = oemRwBufferWrite( BufferId, PtrSrcData, Offset, Size );
                    break;
                }
            }
        }
    }
    else
    {
        /* This download is not the current one and does not start with offset
         * zero. Therefore it loses the arbitration.
         */
        FW_TRACE3_MACRO( HALI_TRACE_SEVERITY_INFO,
                         FW_TRACE_STR_RW_BUFFER_THREAD_DENIED,
                         FW_TRACE_MASK_GENERAL,
                         currentThread,
                         Offset,
                         sCurrentDownloadThreadHandle );

        status = RW_BUFFER_STS_ARB_LOST;
    }

    /* If FW region is updated in flash, increment update count at the start */
    if ((Offset == 0) &&
        rwBufferIdWriteToFwUpdateRegionLimited(BufferId))
    {
        fwUpdateCount++;
    }

    return( status );
}

/**
 * @Name:   rwBufferRead()
 *
 * @Description: This function handles a read buffer request. The specified
 *             amount of data is read from the given buffer ID.
 *
 * @param BufferId - Buffer ID to read
 * @param PtrDstData - Location to place the data being read
 * @param Offset - Offset within the buffer to start reading from
 * @param Size - Amount of data in bytes to read
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferRead( RW_BUFFER_ID BufferId,
                               void *PtrDstData,
                               U32 Offset,
                               U32 Size )
{
    HALI_FLASH_REGION_TYPE flashRegionId;
    RW_BUFFER_STATUS status;
    HALI_FLASH_STATUS flashStatus;
    RW_BUFFER_POINTER srcBuffer, dstBuffer;
    U32 flashOffset;
    U32 i;

    status = RW_BUFFER_STS_SUCCESS;
    switch( BufferId )
    {
        case RW_BUFFER_ID_DIRECT_REGION_0:
        {
            /*
             * Do not place any restrictions on reading from the beginning of flash
             * Performing strict checking against the flash table would prevent
             * reading after its been changed. For example, verification after
             * increasing the size of the firmware regions.
             */
            flashOffset =  haliFlashGetRegionAddress( HALI_FLASH_SBR_BOOTLOADER_1 );
            flashOffset -= gFwBootInfo.FlashBaseAdd;
            /*
             * FlashOffset will be zero for the current boot loader region.
             */
            flashOffset += Offset;
            flashStatus = haliFlashRead( PtrDstData, flashOffset, Size );
            if( flashStatus != HALI_FLASH_SUCCESS )
            {
                status = RW_BUFFER_STS_READ_FAILURE;
            }
            break;
        }

        case RW_BUFFER_ID_OEM_FIRMWARE_UPDATE:
        case RW_BUFFER_ID_DIRECT_REGION_1:
        case RW_BUFFER_ID_DIRECT_REGION_2:
        case RW_BUFFER_ID_DIRECT_REGION_3:
        case RW_BUFFER_ID_DIRECT_REGION_4:
        case RW_BUFFER_ID_DIRECT_REGION_5:
        case RW_BUFFER_ID_DIRECT_REGION_6:
        case RW_BUFFER_ID_DIRECT_REGION_7:
        case RW_BUFFER_ID_DIRECT_REGION_8:
        case RW_BUFFER_ID_DIRECT_REGION_9:
        case RW_BUFFER_ID_DIRECT_REGION_A:
        case RW_BUFFER_ID_DIRECT_REGION_B:
        case RW_BUFFER_ID_DIRECT_REGION_C:
        case RW_BUFFER_ID_DIRECT_REGION_D:
        case RW_BUFFER_ID_DIRECT_REGION_E:
        case RW_BUFFER_ID_DIRECT_REGION_F:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP:
        case RW_BUFFER_ID_LOGICAL_UNIT_DATA:
        {
            flashRegionId = rwBufferIdToFlashId( BufferId, RW_BUFFER_OP_READ );
            flashStatus = haliFlashRegionRead( PtrDstData, flashRegionId, Offset, Size );
            if( flashStatus != HALI_FLASH_SUCCESS )
            {
                status = RW_BUFFER_STS_READ_FAILURE;
            }
            break;
        }

        case RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE:
        {
            dstBuffer.PtrVoid = PtrDstData;
            srcBuffer.PtrByte = sPtrCfgPageRdDataOffset;
            for( i = Size; i != 0; i-- )
            {
                *dstBuffer.PtrByte = *srcBuffer.PtrByte;
                dstBuffer.PtrByte++;
                srcBuffer.PtrByte++;
            }

            sPtrCfgPageRdDataOffset += Size;

            break;
        }

        case RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS:
        {
            U32 flashStartCached, flashEndCached;
            U32 flashStartUncached, flashEndUncached;
            U32 flashSize;

            /* Get flash base address for cached and uncached accesses */
            flashStartCached    = haliFlashGetFlashBaseAddress();
            flashStartUncached  = flashStartCached + HALI_FLASH_OFFSET_TO_SPI_ALIAS;

            flashSize = haliFlashGetFlashSize();

            /* Get flash ceiling address adding size */
            flashEndCached      = flashStartCached + flashSize;
            flashEndUncached    = flashEndCached + HALI_FLASH_OFFSET_TO_SPI_ALIAS;

            /* Check if address resides in flash memory */
            if ((( flashStartCached <= Offset) && ( Offset + Size < flashEndCached)) ||
                (( flashStartUncached <= Offset) && ( Offset + Size < flashEndUncached)))
            {
                haliFlashRead(PtrDstData, (Offset & (flashSize - 1)), Size);
            }
            else
            {
                haliMemcpy(PtrDstData, (const void *)Offset, Size);
            }
            break;
        }

        case RW_BUFFER_ID_SPECIAL_INBAND_UART:
        {
            /*
             * Call function to handle read operation for in-band
             * cli method.
             */
            inBandUartReadResponseBuffer( Size, PtrDstData);
            break;
        }

        case RW_BUFFER_ID_SM_API:
        {
            smApiHandleScsiReadCmd( Offset, Size, PtrDstData );
            break;
        }

        case RW_BUFFER_ID_LOGICAL_LOG:
        {
            /* Use the hali/OEM worker to fill in the data */
            if( !haliLogCopyBuffer(PtrDstData, Offset, Size) )
            {
                status = RW_BUFFER_STS_READ_FAILURE;
            }
            else
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        }

        case RW_BUFFER_ID_LOGICAL_TRACE:
        {
            /* Use the hali/OEM worker to fill in the data.  The DataOnly flag
             * is FALSE for RW buffer accesses.
             */
            if( !haliTraceCopyBuffer(PtrDstData, Offset, Size, FALSE) )
            {
                status = RW_BUFFER_STS_READ_FAILURE;
            }
            else
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        }

        case RW_BUFFER_ID_LOGICAL_LOG_DECODE:
        {
            if( haliLogDecodeBufferRead( PtrDstData, Offset, Size ) == FALSE )
            {
                status = RW_BUFFER_STS_READ_FAILURE;
            }
            break;
        }

        case RW_BUFFER_ID_LOGICAL_TRACE_DECODE:
        {
            if( haliTraceDecodeBufferRead( PtrDstData, Offset, Size ) == FALSE )
            {
                status = RW_BUFFER_STS_READ_FAILURE;
            }
            break;
        }

        case RW_BUFFER_ID_SPECIAL_8_BIT_ACCESS:
        case RW_BUFFER_ID_SPECIAL_16_BIT_ACCESS:
        case RW_BUFFER_ID_SPECIAL_FLASH_ACCESS:
        {
            /*
             * These buffer ID(s) are not currently implemented.
             */
            status = RW_BUFFER_STS_UNSUPPORTED_ID;
            break;
        }

        case RW_BUFFER_ID_PLATFORM_OPERATIONS:
        {
            U32 opCode = Offset;
            status = rwBufferCommandRead(PtrDstData, opCode, Size);
            break;
        }

        default:
        {
            /*
             * Check if this buffer ID is supported by an OEM function.
             */
            status = oemRwBufferRead( BufferId, PtrDstData, Offset, Size );
            break;
        }
    }

    return( status );
}

/**
 * @Name:   rwBufferWriteEnd()
 *
 * @Description: This function handles any post-processing that's needed after a
 *               write buffer operation.
 *
 * @param BufferId - Buffer ID that was just written.
 * @param Flags - Describes the type of post-processing needed.
 *                See RW_BUFFER_FLAGS defines.
 *
 * @return status of the buffer operation.
 *
 * @note RW_BUFFER_FLAGS_MALLOC_FAILED flag might have got set before entering
 *       this function. The function returns RW_BUFFER_STS_MALLOC_FAILURE in case
 *       the flag has been set.
 * @note Other error status codes for example RW_BUFFER_STS_UNSUPPORTED_ID might
 *       take priority over RW_BUFFER_STS_MALLOC_FAILURE in case of multiple fail
 *       conditions.
 * @note Some additional processing/cleanup might be needed in case malloc
 *       failure flag has been set. This should always be kept in mind while adding
 *       code for new buffer IDs to avoid any erroneous processing after malloc
 *       failure.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferWriteEnd( RW_BUFFER_ID BufferId,
                                   U8 Flags )
{

    RW_BUFFER_STATUS status, oemStatus;
    HALI_LOG_ENTRY_STRING logString;
    char logMsg[ HALI_LOG_ENTRY_STRING_ARG_LEN ] = {0};

    /* Check if malloc failure flag has been previously set.
     * Set return status to RW_BUFFER_STS_MALLOC_FAILURE in case of malloc fail
     * Even if malloc failure happened, we do not return here. The malloc failure
     * flag is checked in the below post processing code again if needed by the case.
     * If there are other errors, for example, RW_BUFFER_STS_UNSUPPORTED_ID, these
     * might take priority over malloc failure return status
     */
    if( Flags & RW_BUFFER_FLAGS_MALLOC_FAILED )
    {
        status = RW_BUFFER_STS_MALLOC_FAILURE;
    }
    else
    {
        status = RW_BUFFER_STS_SUCCESS;
    }

    switch( BufferId )
    {
        case RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS:
        case RW_BUFFER_ID_SPECIAL_INBAND_UART:
        case RW_BUFFER_ID_SM_API:
        case RW_BUFFER_ID_SPECIAL_NETWORK_INFO:
        case RW_BUFFER_ID_PLATFORM_OPERATIONS:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE:
        {
            /*
             * Currently no Buffer IDs in this range require post processing.
             */
            break;
        }

        case RW_BUFFER_ID_DIRECT_REGION_0:
        case RW_BUFFER_ID_DIRECT_REGION_1:
        case RW_BUFFER_ID_DIRECT_REGION_2:
        case RW_BUFFER_ID_DIRECT_REGION_3:
        case RW_BUFFER_ID_DIRECT_REGION_4:
        case RW_BUFFER_ID_DIRECT_REGION_5:
        case RW_BUFFER_ID_DIRECT_REGION_6:
        case RW_BUFFER_ID_DIRECT_REGION_7:
        case RW_BUFFER_ID_DIRECT_REGION_8:
        case RW_BUFFER_ID_DIRECT_REGION_9:
        case RW_BUFFER_ID_DIRECT_REGION_A:
        case RW_BUFFER_ID_DIRECT_REGION_B:
        case RW_BUFFER_ID_DIRECT_REGION_C:
        case RW_BUFFER_ID_DIRECT_REGION_D:
        case RW_BUFFER_ID_DIRECT_REGION_E:
        case RW_BUFFER_ID_DIRECT_REGION_F:
        case RW_BUFFER_ID_LOGICAL_LOG:
        {
            /*
             * Currently no Buffer IDs in this range require post processing.
             */
            break;
        }

        case RW_BUFFER_ID_LOGICAL_UNIT_DATA:
        {
            /* Verify Unit specific data region to check if USD binary is written properly */
            if ( haliIsUnitSpecificDataRegionValid() )
            {
                /* Set Unit Data Region valid */
                haliSetUnitSpecificDataRegionValid();
            }

            break;
        }

        case RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE:
        {
            /* Check for malloc failed status, if config page was already buffered
             * then we need to free that memory to avoid a memory leak
             */
            if( (TRUE == sCfgPageIsBuffered) &&
                (Flags & RW_BUFFER_FLAGS_MALLOC_FAILED) )
            {
                if( NULL != sPtrCfgPageWr )
                {
                    free( sPtrCfgPageWr );
                    sPtrCfgPageWr = NULL;
                }
            }
            else if( TRUE == sCfgPageIsBuffered )
            {
                /* Config page data is larger than 4K, so data to write
                 * has been buffered. Write the buffered page data now.
                 */
                if( haliCfgWrite( sPtrCfgPageWr ) != HALI_CFG_SUCCESS )
                {
                    status = RW_BUFFER_STS_WRITE_FAILURE;
                }

                free( sPtrCfgPageWr );
                sPtrCfgPageWr = NULL;
            }

            break;
        }

        case RW_BUFFER_ID_SPECIAL_8_BIT_ACCESS:
        case RW_BUFFER_ID_SPECIAL_16_BIT_ACCESS:
        case RW_BUFFER_ID_SPECIAL_FLASH_ACCESS:
        case RW_BUFFER_ID_LOGICAL_TRACE:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE:
        {
            /*
             * These buffer ID(s) are not currently implemented.
             */
            status = RW_BUFFER_STS_UNSUPPORTED_ID;
            break;
        }

        case RW_BUFFER_ID_LOGICAL_LOG_DECODE:
        case RW_BUFFER_ID_LOGICAL_TRACE_DECODE:
        {
            /*
             * The buffer ID is not currently implemented.
             */
            status = RW_BUFFER_STS_UNSUPPORTED_ID;
            break;
        }

        case RW_BUFFER_ID_OEM_FIRMWARE_UPDATE:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP:
        {
            HALI_FLASH_REGION_TYPE  flashRegType;
            U32                     flashRegAddr;
            SECI_AUTH_STS           authSts = {0};
            PTR_FW_HEADER           ptrFwHeader;
            HALI_FLASH_STATUS       validSts = HALI_FLASH_FAILURE;

            /* Get the FW Header */
            flashRegType = rwBufferIdToFlashId( BufferId, RW_BUFFER_OP_WRITE );
            flashRegAddr = haliFlashGetRegionAddress( flashRegType );
            if ( flashRegAddr == HALI_FLASH_INVALID_REGION_ADDRESS )
            {
                /* Looks like flash map or given buffer id is corrupted */
                haliAssert( FALSE, FAULT_CODE_BUG );
                status = RW_BUFFER_STS_CANT_VERIFY_FW_IMG;
            }
            else
            {
                ptrFwHeader = (PTR_FW_HEADER) (&sRWBufferConcatDownloadData.FirmwareHeaderData);
                /*
                 * Verify FW download is completed, as host tools could have opted
                 * for sending the FW image in multiple chunks
                 */
                if ( rwBufferIsConcatDownloadComplete( BufferId,
                                                       ptrFwHeader->FwImageSize ) == TRUE )
                {
                    /* Validate the checksum of the newly downloaded image */
                    validSts = haliValidateFirmwareRegion( (PU32)ptrFwHeader,
                                                           haliFlashGetRegionSize(flashRegType),
                                                           (PU32)flashRegAddr );
                    if ( validSts != HALI_FLASH_SUCCESS )
                    {
                        /* Log the error if validation failed */
                        FW_TRACE1_MACRO( HALI_TRACE_SEVERITY_ERROR,
                                         FW_TRACE_STR_RW_BUFFER_FW_VALIDATION_FAIL,
                                         FW_TRACE_MASK_GENERAL,
                                         validSts );

                        status = RW_BUFFER_STS_FW_IMG_AUTH_FAILED;
                    }
                    else
                    {
                        /* Validate the Flash table and SBR image component in the newly downloaded image */
                        validSts = haliValidateFtSbrInChainedImage( (PU32)ptrFwHeader,
                                                                    (PU32)flashRegAddr );
                        if ( validSts != HALI_FLASH_SUCCESS )
                        {
                            if( (validSts == HALI_FLASH_INVALID_FT_VERSION) ||
                                (validSts == HALI_FLASH_INVALID_FT_CHECKSUM) ||
                                (validSts == HALI_FLASH_INVALID_FT_REG_LENGTH) )
                            {
                                /* Log the error if Flash table validation failed */
                                FW_TRACE1_MACRO( HALI_TRACE_SEVERITY_ERROR,
                                                 FW_TRACE_STR_RW_BUFFER_FT_VALIDATION_FAIL,
                                                 FW_TRACE_MASK_GENERAL,
                                                 validSts );
                                status = RW_BUFFER_STS_FT_VALIDATION_FAILED;
                            }
                            else
                            {
                                /* Log the error if SBR validation failed */
                                FW_TRACE1_MACRO( HALI_TRACE_SEVERITY_ERROR,
                                                 FW_TRACE_STR_RW_BUFFER_SBR_VALIDATION_FAIL,
                                                 FW_TRACE_MASK_GENERAL,
                                                 validSts );

                                status = RW_BUFFER_STS_SBR_VALIDATION_FAILED;
                            }
                        }
                    }

                    /* If basic validation is successful, then authenticate the signature of newly downloaded image for secured chip */
                    if ( (status == RW_BUFFER_STS_SUCCESS) &&
                         (haliRegsAccessSecBootIsEnabled() == TRUE) )
                    {
                        /* During FW download all the image components (FW Loader, FT/BL, SBR, MFG, SMM, MainFW)
                         * are verified.
                         */
                         authSts = seciBootAuthSignedImage( ptrFwHeader, (PTR_FW_HEADER)flashRegAddr, NULL,
                                                            (HALI_AUTH_FW_LDR_IMAGE_COMP | HALI_AUTH_FT_BL_IMAGE_COMP |
                                                             HALI_AUTH_SBR_IMAGE_COMP | HALI_AUTH_MFG_IMAGE_COMP |
                                                             HALI_AUTH_SMM_IMAGE_COMP | HALI_AUTH_MAIN_FW_IMAGE_COMP) );

                        /* Log the error if image authentication failed */
                        if( secIsAuthStatusSuccessMacro(authSts) == FALSE )
                        {
                            seciUpdateAuthErrStsMacro(authSts, SEC_AUTH_ERR_STS_AUTH_FAILURE);
                            seciUpdateAuthStsSrcMacro(authSts, SEC_STS_SRC_FIRMWARE);

                            FW_TRACE1_MACRO( HALI_TRACE_SEVERITY_ERROR,
                                             FW_TRACE_STR_RW_BUFFER_FW_AUTH_FAIL,
                                             FW_TRACE_MASK_GENERAL,
                                             authSts.u.Dword);

                            sprintf(logMsg, "FW Image Authentication Failed :0x%08X", authSts.u.Dword);
                            if (haliLogCreateStringLogEntry(
                                    &logString,
                                    HALI_LOG_LOCALE_CONFIG,
                                    HALI_LOG_CLASS_CRITICAL,
                                    logMsg ) == TRUE )
                            {
                               haliLogAddEntry(&logString);
                            }

                            /*
                             * If authentication failed because of the internal errors, assert the FW.
                             * Otherwise return error to the application.
                             * The list of Internal firmware Errors that can happen during
                             * Composite Image Authentication.
                             * "SEC_STS_MEM_ALLOC_FAILURE"
                             * "SEC_STS_RSA_PUBKEY_INIT_FAILED"
                             * "SHALI_SHA_STATUS_HW_BAD_STATE"
                             * "SHALI_SHA_STATUS_MUTEX_ERROR"
                             * "SHALI_SHA_STATUS_TIMEOUT"
                             */
                            if( seciBootIsInternalErr(authSts) )
                            {
                                haliAssert( FALSE, FAULT_CODE_BUG );
                                status = RW_BUFFER_STS_CANT_VERIFY_FW_IMG;
                            }
                            else
                            {
                                status = RW_BUFFER_STS_FW_IMG_AUTH_FAILED;
                            }
                        }
                    }
                }

                /* An external FW download agent (such as g4Xdiagnostics in-band from Host)
                 * may send the FW in multiple chunks using more than one SCSI Write Buffer
                 * commands, so do not flag any errors. If the agent transfer only partial FW
                 * (e.g., due to transport failures or intentional user abort), then the new FW
                 * will not be made effective (rwBufferUpdateSbrAndBootloader will be invoked
                 * only when complete FW image is successfully downloaded and flashed).
                 */
            }

            /*
             * For the authentication failure case, firmware won't write firmware header to the SPI Flash,
             * so the recovery check could skip this region, as the firmware header part saved at SPI Flash should
             * be all 0xF with the erased state.
             */
            if ((status == RW_BUFFER_STS_SUCCESS) && (validSts == HALI_FLASH_SUCCESS))
            {
                /*
                 * If the authentication and checksum are passed, then firmware should program the firmware header to the SPI
                 * Flash first
                 */
                status = rwBufferWrite(sRWBufferConcatDownloadData.ChildBufferId,
                                       &sRWBufferConcatDownloadData.FirmwareHeaderData,
                                       0x0,
                                       sizeof(FW_HEADER));

                if (status == RW_BUFFER_STS_SUCCESS)
                {
                    /* We are using essentially a combination of in-place and split
                     * concatenated images.  At this point our conatentated image
                     * has been written in-place to one of the firmware regions.  Now
                     * we need to do the work of checking whether the flash table/SBR/bootloader
                     * regions need to be updated with the image we placed in the firmware
                     * region
                     */
                    status = rwBufferUpdateSbrAndBootloader( BufferId, HALI_FLASH_SBR_BOOTLOADER_1 );
                    if( status == RW_BUFFER_STS_SUCCESS )
                    {
                        /* We store identical copies of the image in both of the SBR regions */
                        status = rwBufferUpdateSbrAndBootloader( BufferId, HALI_FLASH_SBR_BOOTLOADER_2 );
                    }
                }
            }
            oemStatus = oemRwBufferWriteEnd( BufferId, Flags );

            /* OEM status overrides the SDK only when it reports an error */
            status = (oemStatus != RW_BUFFER_STS_SUCCESS) ? oemStatus : status;

            break;
        }

        default:
        {
            /*
             * Check if this buffer ID is supported by an OEM function.
             */
            status = oemRwBufferWriteEnd( BufferId, Flags );
            break;
        }
    }

    if( rwBufferIsFwDownloadId(BufferId) == TRUE )
    {
        if( Flags & RW_BUFFER_FLAGS_DISPLAY_TRACE )
        {
            FW_TRACE1_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                             FW_TRACE_STR_RW_BUFFER_END_DOWN,
                             FW_TRACE_MASK_GENERAL,
                             haliOsThreadIdentify() );
        }

        /* No download in progress */
        sCurrentDownloadThreadHandle = NULL;
    }

    return( status );
}

/**
 * @Name:   rwBufferReadEnd()
 *
 * @Description: This function handles any post-processing that's needed after a
 *             read buffer operation.
 *
 * @param BufferId - Buffer ID that was just read.
 * @param Flags - Describes the type of post-processing needed.
 *                See RW_BUFFER_FLAGS defines.
 *
 * @return status of the buffer operation.
 *
 * @note RW_BUFFER_FLAGS_MALLOC_FAILED flag might have got set before entering
 *       this function. The function returns RW_BUFFER_STS_MALLOC_FAILURE in case
 *       the flag has been set.
 * @note Other error status codes for example RW_BUFFER_STS_UNSUPPORTED_ID might
 *       take priority over RW_BUFFER_STS_MALLOC_FAILURE in case of multiple fail
 *       conditions.
 * @note Some additional processing/cleanup might be needed in case malloc
 *       failure flag has been set. This should always be kept in mind while adding
 *       code for new buffer IDs to avoid any erraneous processing after malloc
 *       failure.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferReadEnd( RW_BUFFER_ID BufferId,
                                  U8 Flags )
{
    RW_BUFFER_STATUS status;

    /* Check if malloc failure flag has been previously set.
     * Set return status to RW_BUFFER_STS_MALLOC_FAILURE in case of malloc fail
     * Even if malloc failure happened, we do not return here. The malloc failure
     * flag might be checked in the below post processing code again if needed
     * by the case. If there are other errors, for example,
     * RW_BUFFER_STS_UNSUPPORTED_ID, these might take priority over malloc
     * failure return status
     */
    if( Flags & RW_BUFFER_FLAGS_MALLOC_FAILED )
    {
        status = RW_BUFFER_STS_MALLOC_FAILURE;
    }
    else
    {
        status = RW_BUFFER_STS_SUCCESS;
    }

    switch( BufferId )
    {
        case RW_BUFFER_ID_OEM_FIRMWARE_UPDATE:

        case RW_BUFFER_ID_DIRECT_REGION_0:
        case RW_BUFFER_ID_DIRECT_REGION_1:
        case RW_BUFFER_ID_DIRECT_REGION_2:
        case RW_BUFFER_ID_DIRECT_REGION_3:
        case RW_BUFFER_ID_DIRECT_REGION_4:
        case RW_BUFFER_ID_DIRECT_REGION_5:
        case RW_BUFFER_ID_DIRECT_REGION_6:
        case RW_BUFFER_ID_DIRECT_REGION_7:
        case RW_BUFFER_ID_DIRECT_REGION_8:
        case RW_BUFFER_ID_DIRECT_REGION_9:
        case RW_BUFFER_ID_DIRECT_REGION_A:
        case RW_BUFFER_ID_DIRECT_REGION_B:
        case RW_BUFFER_ID_DIRECT_REGION_C:
        case RW_BUFFER_ID_DIRECT_REGION_D:
        case RW_BUFFER_ID_DIRECT_REGION_E:
        case RW_BUFFER_ID_DIRECT_REGION_F:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP:
        case RW_BUFFER_ID_LOGICAL_UNIT_DATA:
        case RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS:
        case RW_BUFFER_ID_SPECIAL_NETWORK_INFO:
        case RW_BUFFER_ID_LOGICAL_LOG:
        {
            /*
             * Currently no Buffer IDs in this range require post processing.
             */
            break;
        }

        case RW_BUFFER_ID_SPECIAL_INBAND_UART:
        {
            /* Call function to handle read end modifications */
            inBandUartReadResponseBufferEnd();
            break;
        }

        case RW_BUFFER_ID_SM_API:
        {
            break;
        }

        case RW_BUFFER_ID_LOGICAL_TRACE:
        {
            haliTraceReleaseTraceBufferLock();
            break;
        }

        case RW_BUFFER_ID_LOGICAL_LOG_DECODE:
        {
            if( haliLogDecodeBufferReadEnd() == FALSE )
            {
                status = RW_BUFFER_STS_READ_FAILURE;
            }
            break;
        }

        case RW_BUFFER_ID_LOGICAL_TRACE_DECODE:
        {
            if( haliTraceDecodeBufferReadEnd() == FALSE )
            {
                status = RW_BUFFER_STS_READ_FAILURE;
            }
            break;
        }

        case RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE:
        {
            /* Freeing cfg page buffer */
            if( sPtrCfgPageRd != NULL )
            {
                free(sPtrCfgPageRd);
                sPtrCfgPageRd = NULL;
            }
            break;
        }

        case RW_BUFFER_ID_SPECIAL_FLASH_ACCESS:
        {
            /*
             * These buffer ID(s) are not currently implemented.
             */
            status = RW_BUFFER_STS_UNSUPPORTED_ID;
            break;
        }

        case RW_BUFFER_ID_PLATFORM_OPERATIONS:
        {
            /* Nothing is required to be done */
            break;
        }

        default:
        {
            /*
             * Check if this buffer ID is supported by an OEM function.
             */
            status = oemRwBufferReadEnd( BufferId, Flags );
            break;
        }
    }
    return( status );
}

/**
 * @Name:   rwBufferGetSize()
 *
 * @Description: This function returns the maximum size of the specified buffer
 *             ID.
 *
 * @param BufferId - Buffer ID to request the size of.
 * @param Operation - Type of buffer operation.
 *
 * @return Size of the requested buffer in bytes, if the buffer is unknown or
 *         not available then an invalid size is returned.
 *
 *****************************************************************************/
U32 rwBufferGetSize( RW_BUFFER_ID BufferId, RW_BUFFER_OPERATION Operation )
{
    HALI_FLASH_REGION_TYPE flashRegionId;
    U32 bufferSize;

    switch( BufferId )
    {
        case RW_BUFFER_ID_OEM_FIRMWARE_UPDATE:
        case RW_BUFFER_ID_DIRECT_REGION_0:
        case RW_BUFFER_ID_DIRECT_REGION_1:
        case RW_BUFFER_ID_DIRECT_REGION_2:
        case RW_BUFFER_ID_DIRECT_REGION_3:
        case RW_BUFFER_ID_DIRECT_REGION_4:
        case RW_BUFFER_ID_DIRECT_REGION_5:
        case RW_BUFFER_ID_DIRECT_REGION_6:
        case RW_BUFFER_ID_DIRECT_REGION_7:
        case RW_BUFFER_ID_DIRECT_REGION_8:
        case RW_BUFFER_ID_DIRECT_REGION_9:
        case RW_BUFFER_ID_DIRECT_REGION_A:
        case RW_BUFFER_ID_DIRECT_REGION_B:
        case RW_BUFFER_ID_DIRECT_REGION_C:
        case RW_BUFFER_ID_DIRECT_REGION_D:
        case RW_BUFFER_ID_DIRECT_REGION_E:
        case RW_BUFFER_ID_DIRECT_REGION_F:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE:
        case RW_BUFFER_ID_LOGICAL_UNIT_DATA:
        {
            flashRegionId = rwBufferIdToFlashId( BufferId, Operation );
            bufferSize = haliFlashGetRegionSize( flashRegionId );
            if( bufferSize == HALI_FLASH_INVALID_REGION_SIZE )
            {
                bufferSize = 0;
            }
            break;
        }

        case RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE:
        {
            /* This function is not supported for
             * RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE
             */
            bufferSize = RW_BUFFER_INVALID_SIZE;
            break;
        }

        case RW_BUFFER_ID_LOGICAL_LOG:
        {
            /* Get the size of the buffer.  Only read is supported. */
            if( !haliLogGetBufferParameters(&bufferSize) ||
                (Operation == RW_BUFFER_OP_WRITE) )
            {
                bufferSize = 0;
            }

            break;
        }

        case RW_BUFFER_ID_LOGICAL_TRACE:
        {
            /* Get the size of the buffer.  Only read is supported. */
            if( !haliTraceGetBufferParameters(&bufferSize, FALSE) ||
                (Operation == RW_BUFFER_OP_WRITE) )
            {
                bufferSize = 0;
            }
            break;
        }

        case RW_BUFFER_ID_LOGICAL_LOG_DECODE:
        {
            if( haliLogDecodeGetBufferParameters(&bufferSize) == FALSE )
            {
                bufferSize = RW_BUFFER_INVALID_SIZE;
            }
            break;
        }

        case RW_BUFFER_ID_LOGICAL_TRACE_DECODE:
        {
            if( haliTraceDecodeGetBufferParameters(&bufferSize) == FALSE )
            {
                bufferSize = RW_BUFFER_INVALID_SIZE;
            }
            break;
        }

        case RW_BUFFER_ID_SPECIAL_8_BIT_ACCESS:
        case RW_BUFFER_ID_SPECIAL_16_BIT_ACCESS:
        case RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS:
        case RW_BUFFER_ID_SPECIAL_FLASH_ACCESS:
        case RW_BUFFER_ID_PLATFORM_OPERATIONS:
        {
            bufferSize = RW_BUFFER_INVALID_SIZE;
            break;
        }

        default:
        {
            /*
             * Check if this buffer ID is supported by an OEM function.
             */
            bufferSize = oemRwBufferGetSize( BufferId );
            break;
        }
    }
    return( bufferSize );
}

/**
 * @Name:   rwBufferGetFwSize()
 *
 * @Description: This function returns F/W size for the buffer ID passed. If
 *               the F/W size/region if invalid then size returned will be 0.
 *
 * @param BufferId - Buffer ID containing F/W, whose size will be returned.
 *
 * @return Size of the firmware header in bytes, if the buffer is unknown or
 *        not available or F/W is not flashed, then an size 0 is returned.
 *
 *****************************************************************************/
U32 rwBufferGetFwSize( RW_BUFFER_ID BufferId )
{
    U32 szOfFirmware = 0;
    PTR_FW_HEADER ptrFwHeader = NULL;
    HALI_FLASH_REGION_TYPE flashRegionId;

    flashRegionId = rwBufferIdToFlashId(BufferId, RW_BUFFER_OP_WRITE);

    /*
     * Checking if the region requested is valid firmware region. Valid regions
     * are: 1. FW copy 1 2. FW copy 2
     */
    if( ( flashRegionId == HALI_FLASH_FIRMWARE_COPY_1 ) ||
        ( flashRegionId == HALI_FLASH_FIRMWARE_COPY_2 ) )
    {
        /* Getting firmware region base address */
        ptrFwHeader = (PTR_FW_HEADER)haliFlashGetRegionAddress(flashRegionId);

        /*
         * Checking if firmware base address is valid.
         */
        if( (U32)ptrFwHeader != HALI_FLASH_INVALID_REGION_ADDRESS )
        {
            /* Accessing flash directly so lock */
            haliFlashLock( HALI_FLASH_ACCESS_READ );
            /*
             *  Sending valid firmware size only if firmware signature and
             *  firmware size is valid.
             */
            if( ( ptrFwHeader->Signature0  == MPI_FW_HEADER_SIGNATURE_0 ) &&
                ( ptrFwHeader->Signature1  == MPI_FW_HEADER_SIGNATURE_1 ) &&
                ( ptrFwHeader->Signature2  == MPI_FW_HEADER_SIGNATURE_2 ) &&
                ( ptrFwHeader->FwImageSize != HALI_FLASH_INVALID_REGION_ADDRESS )
              )
            {
                /* Assigning firmware size */
                szOfFirmware = ptrFwHeader->FwImageSize;
            }
            /* Release this Read lock instance on flash */
            haliFlashUnlock( HALI_FLASH_ACCESS_READ );
        }
    }

    return szOfFirmware;
}

/**
 * @Name:   rwBufferIdToFlashId()
 *
 * @Description: This function performs the Buffer ID to Flash Region ID
 *             translation for those buffer ID(s) that are in Flash.
 *
 * @param BufferId - Buffer ID that needs translated.
 * @param Operation - Specifies whether to write for legacy buffer ID.
 *
 * @return The Flash region ID corresponding to that Buffer ID, if any.
 *
 *****************************************************************************/
static HALI_FLASH_REGION_TYPE rwBufferIdToFlashId( RW_BUFFER_ID BufferId,
                                                   RW_BUFFER_OPERATION Operation )
{
    HALI_FLASH_REGION_TYPE flashRegionId;

    switch(BufferId)
    {
        case RW_BUFFER_ID_DIRECT_REGION_0:
        case RW_BUFFER_ID_DIRECT_REGION_1:
        case RW_BUFFER_ID_DIRECT_REGION_2:
        case RW_BUFFER_ID_DIRECT_REGION_3:
        case RW_BUFFER_ID_DIRECT_REGION_4:
        case RW_BUFFER_ID_DIRECT_REGION_5:
        case RW_BUFFER_ID_DIRECT_REGION_6:
        case RW_BUFFER_ID_DIRECT_REGION_7:
        case RW_BUFFER_ID_DIRECT_REGION_8:
        case RW_BUFFER_ID_DIRECT_REGION_9:
        case RW_BUFFER_ID_DIRECT_REGION_A:
        case RW_BUFFER_ID_DIRECT_REGION_B:
        case RW_BUFFER_ID_DIRECT_REGION_C:
        case RW_BUFFER_ID_DIRECT_REGION_D:
        case RW_BUFFER_ID_DIRECT_REGION_E:
        case RW_BUFFER_ID_DIRECT_REGION_F:
        {
            flashRegionId = (BufferId - RW_BUFFER_ID_DIRECT_REGION_0);
            break;
        }

        case RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE:
        {
            /*
             * The request is for the "active" firmware. Depending on where the
             * code is executing, choose that flash region.
             */
            if( gFwBootInfo.ActiveFwImage == HALI_INIT_FIRMWARE_IMAGE_2 )
            {
                flashRegionId = HALI_FLASH_FIRMWARE_COPY_2;
            }
            else
            {
                flashRegionId = HALI_FLASH_FIRMWARE_COPY_1;
            }
            break;
        }

        case RW_BUFFER_ID_OEM_FIRMWARE_UPDATE:
        {
            if( Operation == RW_BUFFER_OP_WRITE )
            {
                /*
                 * The request is for the "backup" firmware. Depending on where
                 * the code is executing, choose the opposite flash region.
                 */
                if( gFwBootInfo.ActiveFwImage == HALI_INIT_FIRMWARE_IMAGE_2 )
                {
                    flashRegionId = HALI_FLASH_FIRMWARE_COPY_1;
                }
                else
                {
                    flashRegionId = HALI_FLASH_FIRMWARE_COPY_2;
                }
            }
            else
            {
                /*
                 * This is a read buffer operation for buffer 0; use the variable.
                 *
                 */
                flashRegionId = gOemReadBufferZeroFlashId;
            }
            break;
        }

        case RW_BUFFER_ID_LOGICAL_UNIT_DATA:
        {
            flashRegionId = HALI_FLASH_UNIT_DATA;
            break;
        }

        case RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE:
        {
            /*
             * The request is for the "backup" firmware. Depending on where the
             * code is executing, choose the opposite flash region.
             */
            if( gFwBootInfo.ActiveFwImage == HALI_INIT_FIRMWARE_IMAGE_2 )
            {
                flashRegionId = HALI_FLASH_FIRMWARE_COPY_1;
            }
            else
            {
                flashRegionId = HALI_FLASH_FIRMWARE_COPY_2;
            }
            break;
        }

        default:
        {
            flashRegionId = HALI_FLASH_INVALID;
            break;
        }
    }
    return( flashRegionId );
}

/**
 * @Name:   rwBufferVerifyFlashRegionParameters()
 *
 * @Description: This function performs offset and length validation for buffer
 *              ID(s) that are in flash. For buffers in flash, check that the
 *              offset and length do not extend beyond the flash region.
 *
 * @param BufferId - Buffer ID about to be written.
 * @param Offset - Requested Buffer Offset
 * @param Size - Requested Buffer operation length
 * @param Operation - The type of buffer operation; read or write.
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
static RW_BUFFER_STATUS rwBufferVerifyFlashRegionParameters( RW_BUFFER_ID BufferId,
                                                             U32 Offset,
                                                             U32 Size,
                                                             RW_BUFFER_OPERATION Operation )
{
    HALI_FLASH_REGION_TYPE flashRegionId;
    RW_BUFFER_STATUS status;
    U32 bufferSize;
    U32 lastBufferOffset;

    lastBufferOffset = Offset + Size; /* the last offset you will read or write to */
    flashRegionId = rwBufferIdToFlashId( BufferId, Operation );
    bufferSize = haliFlashGetRegionSize( flashRegionId );
    if( (bufferSize == HALI_FLASH_INVALID_REGION_SIZE) ||
        ( lastBufferOffset > bufferSize ) )
    {
        status = RW_BUFFER_STS_WRITE_SIZE_ERROR;
    }
    else
    {
        status = RW_BUFFER_STS_SUCCESS;
    }
    return(status);
}

/**
 * @Name:   rwBufferEraseAndComplementFwSignature()
 *
 * @Description:  When a firmware update is being performed, this function
 *                can be called to "initialize" the firmware header signature
 *                in the "other" image so that the newly updated image will be
 *                the one that will be booted.
 *
 * @param BufferId - Buffer ID that's being updated.
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
static RW_BUFFER_STATUS rwBufferEraseAndComplementFwSignature( RW_BUFFER_ID BufferId )
{
    HALI_FLASH_REGION_TYPE flashRegionId;
    RW_BUFFER_STATUS status;
    HALI_FLASH_STATUS flashStatus;
    PTR_FWSTATUS_IMAGE    ptrFwImageStatus;
    PTR_CHAINED_HEADER    ptrChainedHeader;

    flashRegionId = rwBufferIdToFlashId( BufferId, RW_BUFFER_OP_WRITE );
    flashStatus = haliFlashRegionErase( flashRegionId );

    if( flashStatus == HALI_FLASH_SUCCESS )
    {
        /* Find the FWSTATUS image in the Active FW region.  This is where we will
         * update the status.  Note that this is opposite region of the flashRegionId
         * that we just erased above.
         */
        status = rwBufferFindConcatSubImageByType(RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE,
                                                  HEADER_TYPE_LSI,
                                                  CONCAT_IMAGE_TYPE_FWSTATUS,
                                                  (void**)&ptrChainedHeader);

        if (status == RW_BUFFER_STS_SUCCESS)
        {
            ptrFwImageStatus = (PTR_FWSTATUS_IMAGE)((U32)ptrChainedHeader +
                                                    ptrChainedHeader->OffsetToContent);

            flashStatus = haliFlashFwStatusTblUpdate(ptrFwImageStatus);
            if (flashStatus != HALI_FLASH_SUCCESS)
            {
                status = RW_BUFFER_STS_WRITE_INIT_FAILURE;
            }
        }
        else
        {
            /* If we don't find the FW STATUS image, it is not a failure.
             * We just don't perform the above steps.
             */
            status = RW_BUFFER_STS_SUCCESS;
        }
    }
    else
    {
        status = RW_BUFFER_STS_WRITE_INIT_FAILURE;
    }
    return( status );
}


/**
 * @Name:   rwBufferLogFwDownloadEvent()
 *
 * @Description: This function logs the firmware image download events.
 *
 * @param   FlashRegionId - The Flash region ID that needs to be displayed
 * @param   FdlStarted - Boolean value indicating whether the firmware download
 *                       has started (TRUE) or completed (FALSE).
 *
 * @retval #TRUE If log added successfully.
 * @retval #FALSE If log addition fails.
 *
 *****************************************************************************/
BOOL rwBufferLogFwDownloadEvent( HALI_FLASH_REGION_TYPE FlashRegionId,
                                 BOOL FdlStarted )
{
    HALI_LOG_ENTRY_STRING logString;
    char logMsg[HALI_LOG_ENTRY_STRING_ARG_LEN] = { 0 };
    BOOL retStatus = FALSE;

    do
    {
        /* Verify that buffer ID is a firmware ID */
        if( FALSE == rwBufferIsFirmwareId( sBufferId ) )
        {
            break;
        }

        /* Verify flash region ID is a firmware ID */
        if( (FlashRegionId != HALI_FLASH_FIRMWARE_COPY_1)  &&
            (FlashRegionId != HALI_FLASH_FIRMWARE_COPY_2) )
        {
            break;
        }

        /* Check whether download started or finished. */
        if( TRUE == FdlStarted )
        {
            sprintf(logMsg, "FW download Start:Region %X BufferId %02X",
                    FlashRegionId, sBufferId);
        }
        else
        {
            sprintf(logMsg, "FW download End:Region %X BufferId %02X",
                    FlashRegionId, sBufferId);
        }

        if( haliLogCreateStringLogEntry(
                &logString,
                HALI_LOG_LOCALE_RWBUFFER,
                HALI_LOG_CLASS_INFO,
                logMsg ) == FALSE )
        {
            break;
        }

        if( LOG_STATUS_SUCCESS != haliLogAddEntry( &logString ) )
        {
            break;
        }

        retStatus = TRUE;

    }while( 0 );

    return retStatus;
}


/**
 * @Name: rwBufferIsFirmwareId()
 *
 * @Description: This API verfies if given Buffer Id corresponds to a firmware region
 *
 * @param BufferId - Buffer Id to be verified as firmware Id
 *
 * @retval TRUE - Given buffer Id corresponds to a firmware region
 *
 * @retval FALSE - Given buffer Id does not correspond to a firmware region
 *
 ***************************************************/
BOOL rwBufferIsFirmwareId( RW_BUFFER_ID BufferId )
{
    BOOL retStatus = FALSE;
    HALI_FLASH_REGION_TYPE flashRegionId;

    flashRegionId = rwBufferIdToFlashId( BufferId, RW_BUFFER_OP_WRITE );
    if( (flashRegionId == HALI_FLASH_FIRMWARE_COPY_1) ||
        (flashRegionId == HALI_FLASH_FIRMWARE_COPY_2) )
    {
        retStatus = TRUE;
    }
    return retStatus;
}

/**
 * @Name: rwBufferIsFwDownloadId()
 *
 * @Description: This API verifies if given Buffer Id corresponds to a firmware upgrade/update buffer ID.
 *
 * @param BufferId - Buffer Id to be verified as firmware upgrade/update buffer ID
 *
 * @retval TRUE - Given buffer Id corresponds to a firmware upgrade/update buffer ID
 *
 * @retval FALSE - Given buffer Id does not correspond to a firmware upgrade/update buffer ID
 *
 ******************************************************************************/
BOOL rwBufferIsFwDownloadId( RW_BUFFER_ID BufferId )
{
    BOOL retStatus = TRUE;

    if( (BufferId != RW_BUFFER_ID_OEM_FIRMWARE_UPDATE) &&
        (BufferId != RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE) )
    {
        retStatus = FALSE;
    }

    return retStatus;
}



/**
 * @Name: rwBufferIsImageValid()
 *
 * @Description: Sanity check for image corresponding to given Buffer ID.
 *
 * @param BufferId - Buffer to be checked
 * @param FwHeaderWrittenInFlash - Indicates if FW header is written to flash or not
 *
 * @retval #TRUE If image is found to be valid.
 * @retval #FALSE If image is found to be invalid.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
BOOL rwBufferIsImageValid( U8 BufferId, BOOL FwHeaderWrittenInFlash )
{
    HALI_FLASH_REGION_TYPE regionId;
    PTR_FW_HEADER ptrFirmwareHeader;
    U32 flashRegAddr;
    U32 len;
    U32 checksum = 0;
    U32 *ptrDwordAddr;
    U32 dataLen = 0;
    BOOL status = FALSE;

    /*
     * First, decide if this is a buffer ID that has an image header and
     * a checksum.
     */
    switch( BufferId )
    {
        case RW_BUFFER_ID_OEM_FIRMWARE_UPDATE:
        {
            /* For buffer id to update FW, we store the FW header in the OCM
             * first. Later, when we verify that FW is correct, we write the
             * firmware header from OCM to flash. So, for this buffer id, we
             * need to get the firmware header from OCM.
             */
            if ( !FwHeaderWrittenInFlash )
            {
                ptrFirmwareHeader = (PTR_FW_HEADER) (&sRWBufferConcatDownloadData.FirmwareHeaderData);
                regionId = rwBufferIdToFlashId( (RW_BUFFER_ID)BufferId, RW_BUFFER_OP_WRITE );
                flashRegAddr = haliFlashGetRegionAddress( regionId );
                if ( flashRegAddr == HALI_FLASH_INVALID_REGION_ADDRESS )
                {
                    /* Looks like flash map or given buffer id is corrupted */
                    haliAssert( FALSE, FAULT_CODE_BUG );
                }
                break;
            }
            /* If the above condition fails, let it fall-through
             * where, we calculate ptrFirmwareHeader
             */
        }
        case RW_BUFFER_ID_DIRECT_REGION_0:
        case RW_BUFFER_ID_DIRECT_REGION_1:
        case RW_BUFFER_ID_DIRECT_REGION_2:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE:
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP:
        {
            regionId = rwBufferIdToFlashId( (RW_BUFFER_ID)BufferId,
                                            RW_BUFFER_OP_READ );
            ptrFirmwareHeader = (PTR_FW_HEADER)haliFlashGetRegionAddress( regionId );
            /* If we reach here, it means we already have firmware header in
             * flash, so flashRegAddr and ptrFirmwareHeader are same address
             */
            flashRegAddr = (U32)ptrFirmwareHeader;
            break;
        }

        default:
        {
            return( TRUE );
        }
    }

    /* Only read the data from valid address. If the address is not valid, we
     * should not try to read from invalid address and cause the arm exception
     * Here, if the address is invalid, we return failure instead of trying
     * to calculate checksum from invalid address and crashing the system.
     */
    if( HALI_FLASH_INVALID_REGION_ADDRESS != flashRegAddr )
    {
        /* Accessing Flash directly so Lock */
        haliFlashLock( HALI_FLASH_ACCESS_READ );
        /* Validate the firmware header signature */
        if( ( ptrFirmwareHeader->Signature0 == MPI_FW_HEADER_SIGNATURE_0  ) &&
            ( ptrFirmwareHeader->Signature1 == MPI_FW_HEADER_SIGNATURE_1  ) &&
            ( ptrFirmwareHeader->Signature2 == MPI_FW_HEADER_SIGNATURE_2  ) )
        {
            /*
             * Make sure that the area to be checksummed fits in this region.
             * Don't restrict region 0 because we may be changing the
             * region map.
             */
            if( !( (BufferId != RW_BUFFER_ID_DIRECT_REGION_0) &&
                   (ptrFirmwareHeader->FwImageSize >
                    rwBufferGetSize((RW_BUFFER_ID)BufferId, RW_BUFFER_OP_READ))) )
            {
                len = ptrFirmwareHeader->FwImageSize;

                /* Convert length to dword */
                len = BYTES_TO_DWORDS( len );
                ptrDwordAddr = (U32 *)ptrFirmwareHeader;

                /* checksum image */
                while( len-- )
                {
                    checksum += *ptrDwordAddr++;
                    dataLen++;
                    /* For buffer ID - RW_BUFFER_ID_OEM_FIRMWARE_UPDATE, if firmare header
                     * is in OCM and the firmware contents is in flash,  account for that
                     * during checksum calculation
                     */
                    if ( (!FwHeaderWrittenInFlash) &&
                         (BufferId == RW_BUFFER_ID_OEM_FIRMWARE_UPDATE) &&
                         (dataLen == BYTES_TO_DWORDS(sizeof(FW_HEADER))) )
                    {
                        /* After the firmware header's data is caculated, move the
                         * pointer to the firmware image located at SPI Flash
                         */
                        ptrDwordAddr = (PU32)(flashRegAddr + sizeof(FW_HEADER));
                    }
                }

                if( checksum == 0 )
                {
                    status = TRUE;
                }
            }
        }
        /* Release this Read lock instance on flash */
        haliFlashUnlock( HALI_FLASH_ACCESS_READ );
    }
    return( status );
}

/**
 * @Name:   rwBufferCommandGetFwIdentForRegion()
 *
 * @Description: This function handles read buffer operations
 *             for command buffer ID to Get firmware
 *             revision for Given firmware region.
 *
 * @param PtrFwRevisionData - Current read Data buffer Pointer
 * @param RegionId - Region ID for which to get the firmware
 *        revision info.
 *
 * @retval status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferCommandGetFwIdentForRegion( PTR_RW_BUFFER_COMMAND_FW_REVISION
                                                  PtrFwRevisionData, U32 RegionId )
{
    RW_BUFFER_STATUS status = RW_BUFFER_STS_SUCCESS;
    PTR_FW_HEADER ptrFwHeader;
    U32 baseAddress;
    PTR_RW_BUFFER_COMMAND_FW_REVISION ptrFwRevisionForRegion =
        PtrFwRevisionData;

    baseAddress = haliFlashGetRegionAddress(RegionId);
    if( ( baseAddress != HALI_FLASH_INVALID_REGION_ADDRESS ) && ( ptrFwRevisionForRegion != NULL ) )
    {
        /* Accessing flash directly so lock */
        haliFlashLock( HALI_FLASH_ACCESS_READ );
        ptrFwHeader = (PTR_FW_HEADER)baseAddress;
        ptrFwRevisionForRegion->FwRevision.Struct.Major = ptrFwHeader->FWVersion.Struct.Major;
        ptrFwRevisionForRegion->FwRevision.Struct.Minor = ptrFwHeader->FWVersion.Struct.Minor;
        ptrFwRevisionForRegion->FwRevision.Struct.Unit = ptrFwHeader->FWVersion.Struct.Unit;
        ptrFwRevisionForRegion->FwRevision.Struct.Dev = ptrFwHeader->FWVersion.Struct.Dev;
        ptrFwRevisionForRegion->FwFamily = ptrFwHeader->FwFamily;
        ptrFwRevisionForRegion->OEMFamily = ptrFwHeader->OEMFamily;
        /* Release this Read lock instance on flash */
        haliFlashUnlock( HALI_FLASH_ACCESS_READ );
    }
    else
    {
        status = RW_BUFFER_STS_INVALID_ID;
    }
    return status;
}

/**
 * @Name:   rwBufferCommandGetFwIdentData()
 *
 * @Description: This function handles read buffer operations
 *             for command buffer ID to Get firmware
 *             revision for three firmware regions and executing firmware ID.
 *
 * @param PtrData - read Data buffer
 * @param Size - Amount of data to be read.
 *
 * @retval status of the buffer operation.
 *
 * @note A Size value of 0 is not considered as error as per spec.
 *       So this function returns success without copying the data
 *       when Size value of 0 is passed.
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferCommandGetFwIdentData( void *  PtrData, U32 Size )
{
    RW_BUFFER_STATUS status = RW_BUFFER_STS_SUCCESS;
    PU8 ptrDst;
    RW_BUFFER_COMMAND_FW_REVISION fwRevisionData;

    /* Variable to hold length of complete version information structure. */
    U32 sizeOfIdentData;
    U32 activeFwIndex;
    U32 remainingBuffSize;

    if( Size && (PtrData == NULL) )
    {
        status = RW_BUFFER_STS_INVALID_ADDR;
    }

    if( (RW_BUFFER_STS_SUCCESS == status) && Size )
    {
        /* Compute total size of command data for Size verification */
        sizeOfIdentData = sizeof(sizeOfIdentData) /* Total size of verison info */
                            /* Version info for 3 regions */
                          + 3 * sizeof(RW_BUFFER_COMMAND_FW_REVISION)
                            /* Last Dword contains active FW region ID */
                          + sizeof(activeFwIndex);

        remainingBuffSize = Size;
        ptrDst = (PU8) PtrData;

        /* Copy total size information. */
        /* Note - The macro advances destination pointer and decrements
                  remaining buffer size. */
        RW_BUFFER_ADV_COPY_MACRO(ptrDst, remainingBuffSize,
            &sizeOfIdentData, sizeof(sizeOfIdentData) );

        /* Copy the Region 1 FW revision information. */
        if( remainingBuffSize )
        {
            status = rwBufferCommandGetFwIdentForRegion( &fwRevisionData,
                                           HALI_FLASH_FIRMWARE_COPY_1 );
            if( status == RW_BUFFER_STS_SUCCESS )
            {
                RW_BUFFER_ADV_COPY_MACRO(ptrDst, remainingBuffSize,
                    &fwRevisionData, sizeof(fwRevisionData) );
            }
        }

        /* Copy the Region 2 FW revision information. */
        if( remainingBuffSize )
        {
            status = rwBufferCommandGetFwIdentForRegion( &fwRevisionData,
                                           HALI_FLASH_FIRMWARE_COPY_2 );
            if( status == RW_BUFFER_STS_SUCCESS )
            {
                RW_BUFFER_ADV_COPY_MACRO(ptrDst, remainingBuffSize,
                    &fwRevisionData, sizeof(fwRevisionData) );
            }
        }

        /* Copy active firmware region ID. */
        if( remainingBuffSize )
        {
            activeFwIndex = gFwBootInfo.ActiveFwImage;
            if( HALI_INIT_FIRMWARE_IMAGE_RAM == activeFwIndex )
            {
                activeFwIndex = RW_BUFFER_COMMAND_ACT_FW_IS_RAM_DBG;
            }
            RW_BUFFER_ADV_COPY_MACRO(ptrDst, remainingBuffSize,
                &activeFwIndex, sizeof(activeFwIndex) );
        }
    }

    return status;
}


/**
 * @Name:   rwBufferCommandGetSecureBootData()
 *
 * @Description: This function handles read buffer operations for command
 *               buffer ID (0xE9) with opcode 0x2, to get secure boot specific
 *               information
 *
 * @param[out] PtrData - Read Data buffer
 * @param[in]  Size - Amount of data to be read.
 *
 * @retval status of the buffer operation.
 *
 * @note A Size value of 0 is not considered an error as per spec.
 *       So this function returns success without copying the data
 *       when Size value of 0 is passed.
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferCommandGetSecureBootData( void *  PtrData, U32 Size )
{
    PU8                     ptrDst;
    PTR_SECI_BOOT_INFO      ptrSecBootInfo = NULL;
    RW_BUFFER_STATUS        status = RW_BUFFER_STS_SUCCESS;

    /* Variable to hold length of complete secure boot information structure */
    U32                     sizeOfSecureData;
    U32                     remainingBuffSize;

    if( Size && (PtrData == NULL) )
    {
        status = RW_BUFFER_STS_INVALID_ADDR;
    }
    /*
     * The host should send MIN 4 bytes to copy the size of the secure boot info.
     * Otherwise just return the status as success but don't copy anything
     */
    else if( Size >= sizeof(U32) )
    {
        /* Allocate the memory to hold size(U32) and the secure boot information */
        ptrSecBootInfo = calloc(1, sizeof(SECI_BOOT_INFO) + sizeof(U32));
        if( ptrSecBootInfo == NULL )
        {
            status = RW_BUFFER_STS_MALLOC_FAILURE;
        }
        else
        {
            /* Populate the information in the locally allocated buffer */
            sizeOfSecureData = seciBootGetInfo(ptrSecBootInfo);
            sizeOfSecureData += sizeof(sizeOfSecureData); /* size parameter */

            /* Copy the data upto the point which can fit in the host buffer */
            remainingBuffSize = Size;
            ptrDst = (PU8) PtrData;

            RW_BUFFER_ADV_COPY_MACRO( ptrDst, remainingBuffSize,
                &sizeOfSecureData, sizeof(sizeOfSecureData) );

            if( remainingBuffSize )
            {
                RW_BUFFER_ADV_COPY_MACRO( ptrDst, remainingBuffSize,
                    ptrSecBootInfo, sizeOfSecureData );
            }

            /* Free the allocated buffer */
            free(ptrSecBootInfo);
        }
    }

    return status;
}


/**
 * @Name:   rwBufferCommandResetExpander()
 *
 * @Description: This function handles write buffer operations
 *             for command buffer ID to reset expander.
 *
 * @param PtrData - Payload Data buffer
 * @param Size - Amount of payload data
 *
 * @retval status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferCommandResetExpander( void *  PtrData, U32 Size )
{
    RW_BUFFER_STATUS status = RW_BUFFER_STS_INVALID_ID;
    PTR_RW_BUFFER_COMMAND_PAYLOAD_RESET PtrPayloadReset =
        (PTR_RW_BUFFER_COMMAND_PAYLOAD_RESET)PtrData;

    if( ( sizeof(RW_BUFFER_COMMAND_PAYLOAD_RESET) == Size )
                && ( PtrData != NULL ) )
    {
        OEM_PLATFORM_RESET_TYPE resetType = PtrPayloadReset->ResetType;
        U32 delayMsecs = PtrPayloadReset->DelayMsecLsb |
                         ( PtrPayloadReset->DelayMsecMsb << 8 );

        if( delayMsecs > 0 )
        {
            /* Convert delay into ticks */
            sCmdResetExpanderCntxt.TimerTicks =
                ( 1000 * delayMsecs )/ haliOsGetMicrosecPerTick() ;
        }
        else
        {
            sCmdResetExpanderCntxt.TimerTicks = 1;
        }

        /* Following will cause an expander reset
         * after sending SSP command response.
         */
        if( ( OEM_RESET_TYPE_CHIP_RESET == resetType ) ||
            ( OEM_RESET_TYPE_ARM_RESET == resetType ) )
        {
           sCmdResetExpanderCntxt.ResetType = resetType;
           status = RW_BUFFER_STS_SUCCESS;
           sCmdResetExpanderCntxt.IsResetCommandRecvd = TRUE;
        }
    }
    return status;
}

/**
 * @Name:   rwBufferCommandWrite()
 *
 * @Description: This function handles write buffer operations
 *             for Command Buffer Id.
 *
 * @param PtrSrcData - Location of the data to write
 * @param OpCode - Command operation type
 * @param Size - Amount of payload data in bytes.
 *
 * @retval status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferCommandWrite( void *PtrSrcData,
                                          U32 OpCode,
                                          U32 Size )
{
    RW_BUFFER_STATUS status = RW_BUFFER_STS_INVALID_ID;
    U8 operation;
    U8 slot, slotGroup;
    /* slotGroup and slot are used for Certificate Provisioning operations */
    slotGroup = ((OpCode >> 8) & 0xFF);  // Opcode Bits [8:15] represents slotGroup
    slot = ((OpCode >> 16) & 0xFF);      // Opcode Bits [16:23] represents slot

    /* Platform specific operation */
    operation = (OpCode & 0xFF);         // Opcode Bits [0:7] represents operation


    switch( operation )
    {
        case RW_BUF_CMD_PLATFORM_OPERATION_RESET_EXPANDER:
        {
            /* Reset expander */
            status = rwBufferCommandResetExpander( PtrSrcData, Size );
            break;
        }
        case RW_BUF_CMD_PLATFORM_OPERATION_IMPORT_CERT:
        {
            /* Perform Import certificate operation */
            if( seciImportCert(slotGroup, slot, PtrSrcData, Size) == SEC_STATUS_GOOD )
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            else
            {
                status = RW_BUFFER_STS_WRITE_FAILURE;
            }
            break;
        }
        case RW_BUF_CMD_PLATFORM_OPERATION_SLOT_MGMT:
        {
            if( seciSlotMgmt(slotGroup, slot, (SEC_SLOT_MGMT_ACTION)(*((PU32)PtrSrcData))) == SEC_STATUS_GOOD )
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            else
            {
                status = RW_BUFFER_STS_READ_FAILURE;
            }
            break;
        }
        default:
        {
            status = oemRwBufferCommandWrite( PtrSrcData, OpCode, Size );
            break;
        }
    }

    return( status );
}

/**
 * @Name:   rwBufferCommandRead()
 *
 * @Description: This function handles read buffer operations
 *             for command buffer Id
 *
 * @param PtrDstData - Location to place the data being read
 * @param OpCode - Command operation type
 * @param Size - Amount of data in bytes to read
 *
 * @return status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferCommandRead(  void *PtrDstData,
                                         U32 OpCode,
                                         U32 Size )
{
    RW_BUFFER_STATUS status = RW_BUFFER_STS_INVALID_ID;
    U8 operation;
    U8 slot, slotGroup;
    /* slotGroup and slot are used for Certificate Provisioning operations */
    slotGroup = ((OpCode >> 8) & 0xFF);  // Opcode Bits [8:15] represents slotGroup
    slot = ((OpCode >> 16) & 0xFF);      // Opcode Bits [16:23] represents slot

    /* Platform specific operation */
    operation = (OpCode & 0xFF);         // Opcode Bits [0:7] represents operation


    switch( operation )
    {
        case RW_BUF_CMD_PLATFORM_OPERATION_FW_REVISION:
        {
            status = rwBufferCommandGetFwIdentData( PtrDstData, Size );
            break;
        }
        case RW_BUF_CMD_PLATFORM_OPERATION_GET_SEC_INFO:
        {
            if( seciCertInfoGet(PtrDstData, Size) == SEC_STATUS_GOOD )
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            else
            {
                status = RW_BUFFER_STS_READ_FAILURE;
            }
            break;
        }
        case RW_BUF_CMD_PLATFORM_OPERATION_EXPORT_CSR:
        {
            if( seciExportCsr(slotGroup, slot, PtrDstData, Size) == SEC_STATUS_GOOD )
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            else
            {
                status = RW_BUFFER_STS_READ_FAILURE;
            }
            break;
        }
        case RW_BUF_CMD_PLATFORM_OPERATION_READ_CERT:
        {
            if( seciReadCert(slotGroup, slot, PtrDstData, Size) == SEC_STATUS_GOOD )
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            else
            {
                status = RW_BUFFER_STS_READ_FAILURE;
            }
            break;
        }
        case RW_BUF_CMD_PLATFORM_OPERATION_SECURITY_INFO:
        {
            status = rwBufferCommandGetSecureBootData( PtrDstData, Size );
            break;
        }
        default:
        {
            /* Currently SDK supported Read commands accept only two
             * sizes for read request.
             * 1. 4 bytes - Here total read data size infomration is
             * placed. The reason is to allow user to specify the correct
             * size for given command if not known previously.
             *
             * 2. ( Read Size + 4 Bytes) - Here first four bytes contain
             * the total read data size along with 4 byte header.
             *
             * Now in default case we handle the OEM commands. Here we
             * first request from the OEM whats the read data size for
             * given command. We then prepare the header for this read
             * data. Then we request actual data from the OEM. This data
             * we append to the header. Now this request is processed
             * only if correct size is given through CDB.
             */
            U32 dataSize = 0;
            status = oemRwBufferCommandReadGetSize( OpCode, &dataSize );
            if ( ( status == RW_BUFFER_STS_SUCCESS ) &&
                 ( ( Size == sizeof(dataSize) ) ||
                   ( Size ==  ( dataSize + sizeof(dataSize) ) ) ) )
            {
                *(PU32)PtrDstData = dataSize + sizeof(dataSize);
                if( Size == ( dataSize + sizeof(dataSize)) )
                {
                    PU8 ptrReadData = (PU8)PtrDstData;
                    ptrReadData += sizeof(dataSize);
                    status = oemRwBufferCommandRead( ptrReadData, OpCode, Size );
                }
            }
           break;
        }
    }

    return status;
}

/**
 * @Name:  rwBufferResetCommandPostProcess()
 *
 * @Description: This API is called to process Reset Switch
 *               command's delay and give the expected reset
 *               which is issued in a thread context.
 *               This is called after status is sent to
 *               the initiator.
 *
 * @note This should be called only from rwBufferPostProcess()
 *
 *****************************************************************/
void rwBufferResetCommandPostProcess()
{
    haliWatchdogScheduleDeferredReset(
        sCmdResetExpanderCntxt.TimerTicks,
    (U8)sCmdResetExpanderCntxt.ResetType );
}

/**
 * @Name: rwBufferCommandResetExpanderCb()
 *
 * @Description: This is a callback routine for Reset Expander
 *             delay timer in command buffer id.
 *
 * @param CallbackData: Pointer given to Callback routine
 *
 * @note This routine is called from interrupt context.
 * It should not sleep and executes quickly.
 *
 ***************************************************************************/
void rwBufferCommandResetExpanderCb ( U32 CallbackData )
{
   oemProcessResetType( sCmdResetExpanderCntxt.ResetType );
}

/**
 * @Name:  rwBufferPostProcess()
 *
 * @Description: This API is called from SCSI handler when
 *              status is sent to initiator. this is to do any
 *              post processing for given request.
 *
 * @param ResponseStatus - Return Status of the scsiSendStatus.
 *
 *****************************************************************/
void rwBufferPostProcess( SCSI_CMD_STATUS ResponseStatus )
{
    /* IsResetCommandRecvd is true only for a valid SCSI command under
     * the following conditions:
     *   1) The SCSI command Operation Code was CMD_WriteBuffer (0x3B)
     *   2) The Buffer ID was RW_BUFFER_ID_PLATFORM_OPERATIONS (0xE9),
     *      a vendor-specific value
     *   3) The buffer data accompanying the SCSI command had a reset
     *      type of OEM_RESET_TYPE_CHIP_RESET or
     *      OEM_RESET_TYPE_ARM_RESET
     *
     * If IsResetCommandRecvd is set, we then check that the SCSI
     * response was successfully sent (ResponseStatus) prior to
     * performing a reset.
     *
     * (Note that other reset avenues, such as Mode 0xF, are handled
     * separately.) */
    if( sCmdResetExpanderCntxt.IsResetCommandRecvd == TRUE )
    {
        sCmdResetExpanderCntxt.IsResetCommandRecvd = FALSE;
        if( ResponseStatus == SCSI_STATUS_CMD_SUCCESS )
        {
            rwBufferResetCommandPostProcess();
        }
    }
}


/**
 * @Name:  rwBufferFindConcatSubImageByType()
 *
 * @Description: Finds a concatenated sub-image for a given Header Type and Image Type.
 *                The region to be used for searching would be specified by BufferId.
 *
 * @param BufferId   Buffer ID inside which to perform search. For example to search
 *                   within currently running firmware region,
 *                   RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE would
 *                   be used.
 *
 * @param HeaderType HEADER_TYPE_FIRMWARE or
 *                   HEADER_TYPE_LSI or
 *                   HEADER_TYPE_OEM
 *
 * @param ImageType  Image type identifier. To find LSI type manufacturing image
 *                   for example, use CONCAT_IMAGE_TYPE_MFG.
 *                   This parameter is ignored for HeaderType of HEADER_TYPE_FIRMWARE.
 *
 * @param PtrImageInFlash Out parameter where pointer to subimage in flash will be
 *                        returned. Note that this points to the start of header and not
 *                        to the start of image. OffsetToContent field inside the chained
 *                        header can be used to locate actual image content.
 *
 * @retval #RW_BUFFER_STS_SUCCESS      Success. PtrImageInFlash is valid.
 * @retval #RW_BUFFER_STS_INVALID_ID   BufferID parameter is invalid.
 * @retval #RW_BUFFER_STS_END_OF_IMAGES Sub-image could not be located within region
 *                                      specified by BufferID parameter
 * @retval #RW_BUFFER_STS_READ_SIZE_ERROR  Subimage contains an invalid size field
 *
 *****************************************************************/
RW_BUFFER_STATUS rwBufferFindConcatSubImageByType( RW_BUFFER_ID BufferId,
                                                   U8 HeaderType,
                                                   U8 ImageType,
                                                   void **PtrImageInFlash )
{
    RW_BUFFER_STATUS status = RW_BUFFER_STS_SUCCESS;
    HALI_FLASH_STATUS flashStatus = HALI_FLASH_SUCCESS;
    HALI_FLASH_REGION_TYPE flashRegion;
    const U32 MAX_IMG_SIZE = haliFlashGetRegionSize(HALI_FLASH_FIRMWARE_COPY_1);

    /* First find the flash region */
    flashRegion = rwBufferIdToFlashId( BufferId, RW_BUFFER_OP_READ );

    if( (flashRegion == HALI_FLASH_FIRMWARE_COPY_1) ||
        (flashRegion == HALI_FLASH_FIRMWARE_COPY_2) )
    {
        /* Parse the concatenated image chain to locate the required sub image */
        flashStatus = haliFlashFindSubImageByType(haliFlashGetRegionAddress( flashRegion ),
                                                HeaderType,
                                                ImageType,
                                                PtrImageInFlash);

        if (flashStatus == HALI_FLASH_INVALID_IMAGE_OFFSET)
        {
            status = RW_BUFFER_STS_READ_SIZE_ERROR;
        }
        else if (flashStatus == HALI_FLASH_INVALID_IMAGE_TYPE)
        {
            status = RW_BUFFER_STS_END_OF_IMAGES;
        }
        else if (flashStatus == HALI_FLASH_INVALID_PARAM)
        {
            status = RW_BUFFER_STS_INVALID_ID;
        }
    }
    else
    {
        /* This is not a firmware region. Return buffer ID invalid. */
        status = RW_BUFFER_STS_INVALID_ID;
    }

    return status;
}


/**
 * @Name:  rwBufferGetNextConcatSubImage()
 *
 * @Description: The API finds successive sub-images within a concatenated image
 *                and can be used for walking the sub-images.
 *
 * @param BufferId   Buffer ID inside which to perform search. For example to search
 *                   within currently running firmware region,
 *                   RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE would
 *                   be used.
 *
 * @param PtrImageInFlash In Out parameter pointing to location of sub-image in flash.
 *                        While calling the function, pointer to current sub-image
 *                        would be provided and the function will return with this
 *                        pointer pointing to the next sub-image.
 *                        If the pointer points to NULL, the function would provide
 *                        pointer to the first sub-image in the concatenated image.
 *                        Note that this pointer points to the Chained Header/Firmware
 *                        Header in flash and not to the actual image. OffsetToContent
 *                        field inside the header can be used to locate the actual
 *                        image content.
 *
 * @retval #RW_BUFFER_STS_SUCCESS      Success. PtrImageInFlash is valid.
 * @retval #RW_BUFFER_STS_INVALID_ID   BufferID parameter corresponds to a region
 *                                     that does not support in-place images. This
 *                                     would happen in case a non-firmware buffer ID
 *                                     is passed as parameter.
 * @retval #RW_BUFFER_STS_END_OF_IMAGES Sub-image could not be located within region
 *                                      specified by BufferID parameter
 *
 *****************************************************************/
RW_BUFFER_STATUS rwBufferGetNextConcatSubImage( RW_BUFFER_ID BufferId,
                                                void **PtrImageInFlash )
{
    RW_BUFFER_STATUS status;
    HALI_FLASH_REGION_TYPE flashRegion;
    PTR_CHAINED_HEADER ptrChainedHeader;

    /* First find the flash region */
    flashRegion = rwBufferIdToFlashId( BufferId, RW_BUFFER_OP_READ );

    if( (flashRegion == HALI_FLASH_FIRMWARE_COPY_1) ||
        (flashRegion == HALI_FLASH_FIRMWARE_COPY_2) )
    {
        /* Parse the concatenated image chain to locate the required sub image */
        ptrChainedHeader = (PTR_CHAINED_HEADER)haliFlashGetRegionAddress( flashRegion );

        status = RW_BUFFER_STS_END_OF_IMAGES;

        /* Accessing Flash directly so Lock */
        haliFlashLock( HALI_FLASH_ACCESS_READ );

        /* The in-place concatenated image MUST start with a firmware image. This
         * check guards against walking an empty region.
         */
        if( ptrChainedHeader->ChainedHeaderId.HeaderType ==  HEADER_TYPE_FIRMWARE )
        {
            /* Check if incoming address is null. */
            if( (*PtrImageInFlash) == 0x00000000 )
            {
                /* The incoming address is null. Return address to the first image */
                *PtrImageInFlash = ptrChainedHeader;
                 status = RW_BUFFER_STS_SUCCESS;
            }
            else
            {
                /* The incoming address is not null. Parse image from provided offset. */
                ptrChainedHeader = (PTR_CHAINED_HEADER)*PtrImageInFlash;

                if( (ptrChainedHeader->NextImageOffset == 0x00000000) || (ptrChainedHeader->NextImageOffset == 0xFFFFFFFF) )
                {
                    /* No next image. This would return with RW_BUFFER_STS_READ_FAILURE */
                    *PtrImageInFlash = 0x00000000;
                }
                else
                {
                    /* Next image present. Return success with address to next image.
                     * The NextImageOffset is a U32 number so for pointer addition we
                     * first cast it to U32 and then perform incrementing and then
                     * cast it back to PTR_CHAINED_HEADER.
                     */
                    *PtrImageInFlash = (PTR_CHAINED_HEADER)((U32)ptrChainedHeader + ptrChainedHeader->NextImageOffset);
                     status = RW_BUFFER_STS_SUCCESS;
                }
            }
        }
        /* Release this instance of the lock */
        haliFlashUnlock( HALI_FLASH_ACCESS_READ );
    }
    else
    {
        /* This is not a firmware region. Return buffer ID invalid. */
        status = RW_BUFFER_STS_INVALID_ID;
    }

    return status;
}


/**
 * @Name: rwBufferIsConcatBufferId()
 *
 * @Description: Check if buffer ID is for concatenated image.
 *
 * @retval #TRUE If buffer ID is for concatenated image.
 * @retval #FALSE If buffer ID is not for concatenated image.
 *
 *****************************************************************************/
BOOL rwBufferIsConcatBufferId( void )
{
    BOOL status = FALSE;

    if( (RW_BUFFER_ID_OEM_FIRMWARE_UPDATE == sBufferId) ||
        (RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP == sBufferId) )
    {
        status = TRUE;
    }

    return status;
}


/**
 * @Name: rwBufferIsRegisterMemoryAccessBufferId()
 *
 * @Description: Checks if buffer ID is HAL Memory and Register Access
 *               Buffer ID (0xC0 - 0xDF)
 *
 * @param BufferId - The BufferId to be checked
 *
 * @retval #TRUE If buffer ID is in the range of 0xC0 - 0xDF
 * @retval #FALSE If buffer ID is not in the range of 0xC0 - 0xDF
 *
 *****************************************************************************/
BOOL rwBufferIsRegisterMemoryAccessBufferId( RW_BUFFER_ID BufferId )
{
    BOOL status = FALSE;

    if( (BufferId >= RW_BUFFER_ID_SPECIAL_8_BIT_ACCESS) &&
        (BufferId <= RW_BUFFER_ID_SPECIAL_LAST) )
    {
        status = TRUE;
    }

    return status;
}


/**
 * @Name: rwBufferUpdateSbrAndBootloader()
 *
 * @Description: Update the specified flashtable/SBR/bootloader region
 *               by erasing the region and then copying the image contents
 *               from the Region associated with BufferId to the SbrRegion region
 *
 * @param BufferId - The BufferId associated with the current firmware update.
 * @param SbrRegion - An SBR flash region to update.
 *
 * @return RW_BUFFER_STS_SUCCESS if the update is successful and an appropriate
 *         error value if the update failed.
 *
 *****************************************************************************/
RW_BUFFER_STATUS rwBufferUpdateSbrAndBootloader( RW_BUFFER_ID BufferId,
                                                 HALI_FLASH_REGION_TYPE SbrRegion )
{
    RW_BUFFER_STATUS status = RW_BUFFER_STS_SUCCESS;
    PTR_CHAINED_HEADER ptrFtBlImage = NULL;
    PTR_CHAINED_HEADER ptrSbrImage = NULL;
    PTR_FLASHTBL_BOOTLDR_HEADER ptrFlashTableImageHeader;
    HALI_FLASH_STATUS flashStatus;
    PU8 ptrSrcAddr;
    PTR_SBR_HEADER ptrSbrHeader;
    U32 checksumOffset;
    U32 sbrChecksum;
    U32 destOffset;
    U32 remainingBytes;
    PU8 ptrImageStart;
    U32 imageSize;
    PU8 ptrFlashAddress;
    U32 misCompare = 0;
    U32 cpuBootAddrOffset;

    do
    {
       status = rwBufferFindConcatSubImageByType( BufferId, HEADER_TYPE_LSI,
                                                  CONCAT_IMAGE_TYPE_FT_BL,
                                                  (void **)&ptrFtBlImage );

       if( status != RW_BUFFER_STS_SUCCESS )
       {
           break;
       }

       ptrFlashTableImageHeader =
           (PTR_FLASHTBL_BOOTLDR_HEADER)((PU8)ptrFtBlImage + ptrFtBlImage->OffsetToContent);

       ptrImageStart = (PU8)ptrFlashTableImageHeader + ptrFlashTableImageHeader->FlashTableOffset;
       imageSize = ptrFlashTableImageHeader->FlashTableLength;
       ptrFlashAddress = (PU8)(haliFlashGetRegionAddress( SbrRegion ) + HALI_FLASH_FLASHTABLE_OFFSET);

       // Compare the Flash table region in the downloaded FW image with the Flash table region on Flash
       misCompare = memcmp(ptrImageStart, ptrFlashAddress, imageSize);

       status = rwBufferFindConcatSubImageByType( BufferId, HEADER_TYPE_LSI,
                                                  CONCAT_IMAGE_TYPE_SBR,
                                                  (void **)&ptrSbrImage );

       if( status != RW_BUFFER_STS_SUCCESS )
       {
           break;
       }

       ptrSbrHeader =
           (PTR_SBR_HEADER)((PU8)ptrSbrImage + ptrSbrImage->OffsetToContent);

       // Compare the SBR region in the downloaded FW image with the SBR region on Flash
       if(!misCompare)
       {
           ptrImageStart = (PU8)ptrSbrHeader;
           ptrFlashAddress = (PU8)(haliFlashGetRegionAddress( SbrRegion ) + HALI_FLASH_SBR_START_OFFSET);
           imageSize = ptrSbrImage->ImageSize - sizeof(CHAINED_HEADER);
           misCompare = memcmp(ptrImageStart, ptrFlashAddress, imageSize);
       }

       // Compare the bootloader region in the downloaded FW image with the bootloader region on Flash
       if(!misCompare)
       {
           ptrImageStart = (PU8)ptrFlashTableImageHeader + ptrFlashTableImageHeader->BootLoaderOffset;
           haliFlashRead((PU8)&cpuBootAddrOffset, HALI_FLASH_CPU_BOOT_ADDRESS_OFFSET, 4);
           ptrFlashAddress = (PU8)cpuBootAddrOffset + haliFlashGetRegionAddress( SbrRegion );
           imageSize = ptrFlashTableImageHeader->BootLoaderLength;
           misCompare = memcmp(ptrImageStart, ptrFlashAddress, imageSize);
       }

       // If there is no miscompare, skip the update for regions FT/BL and SBR
       // else continue to update these regions
       if(!misCompare )
       {
           return RW_BUFFER_STS_SUCCESS;
       }

       /* Start by erasing the SBR region */
       flashStatus = haliFlashRegionErase(SbrRegion);
       if( flashStatus != HALI_FLASH_SUCCESS )
       {
           status = RW_BUFFER_STS_WRITE_FAILURE;
           break;
       }

       /* The first DWORD of the region contains a CRC value.  This value is computed at build time over the
        * image contents (not including the chained image header or flashtable/SBR/bootloader header).  We
        * copy this pre-computed value to the SBR region as a sort of unique hash which can be used to
        * determine whether a new SBR image is different than the one in the SBR region.
        *
        * Note that because there may be gaps once the contents are placed in the SBR region (i.e. such
        * as between the end of the flash table and the beginning of the SBR) trying to recompute a matching
        * CRC of the contents in the SBR region would need to be done with care.
        */
       destOffset = 0;
       ptrSrcAddr = (PU8)(&(ptrFlashTableImageHeader->CRC));

       /* The SPI flash library uses an intermediate SRAM buffer when doing writes so there should not be
        * any issue with having the source address be reading from another area of flash.
        */
       flashStatus = haliFlashRegionWrite(ptrSrcAddr, SbrRegion, destOffset, sizeof(U32));
       if( flashStatus != HALI_FLASH_SUCCESS )
       {
           status = RW_BUFFER_STS_WRITE_FAILURE;
           break;
       }

       /* program the flash table next.  It starts at offset 4 of the region */
       destOffset = HALI_FLASH_FLASHTABLE_OFFSET;
       ptrSrcAddr = (PU8)((PU8)ptrFlashTableImageHeader + ptrFlashTableImageHeader->FlashTableOffset);

       /* The SPI flash library uses an intermediate SRAM buffer when doing writes so there should not be
        * any issue with having the source address be reading from another area of flash.
        */
       flashStatus = haliFlashRegionWrite(ptrSrcAddr, SbrRegion, destOffset,
                                          ptrFlashTableImageHeader->FlashTableLength );
       if( flashStatus != HALI_FLASH_SUCCESS )
       {
           status = RW_BUFFER_STS_WRITE_FAILURE;
           break;
       }

       /* Now write the SBR.  We do this in 2 chunks so we can intercept the checksum and
        * skip programming it until the very end as a safety mechanism against a failed update.
        */
       destOffset = HALI_FLASH_SBR_START_OFFSET;
       ptrSrcAddr = (PU8)(ptrSbrHeader);

       /* We need to calculate where the checksum is in the SBR.  It is stored immediately after
        * all the HW settings sections
        * SBR sections with offset is 0 and size != 0 needs to be ignored in the calculation below.
        */
       checksumOffset = sizeof(SBR_HEADER) +
                        SBR_SOC_HW_SETTINGS_SIZE +
                        (ptrSbrHeader->PcieStnHwSettingsOffset  ? ptrSbrHeader->PcieStnHwSettingsSize : 0) +
                        (ptrSbrHeader->Psw0HwSettingsOffset     ? ptrSbrHeader->Psw0HwSettingsSize : 0) +
                        (ptrSbrHeader->Psw1HwSettingsOffset     ? ptrSbrHeader->Psw1HwSettingsSize : 0) +
                        (ptrSbrHeader->Psw2HwSettingsOffset     ? ptrSbrHeader->Psw2HwSettingsSize : 0) +
                        (ptrSbrHeader->Psw3HwSettingsOffset     ? ptrSbrHeader->Psw3HwSettingsSize : 0) +
                        (ptrSbrHeader->Psw4HwSettingsOffset     ? ptrSbrHeader->Psw4HwSettingsSize : 0) +
                        (ptrSbrHeader->Psw5HwSettingsOffset     ? ptrSbrHeader->Psw5HwSettingsSize : 0) +
                        (ptrSbrHeader->Psw6HwSettingsOffset     ? ptrSbrHeader->Psw6HwSettingsSize : 0) +
                        (ptrSbrHeader->Psw7HwSettingsOffset     ? ptrSbrHeader->Psw7HwSettingsSize : 0) +
                        (ptrSbrHeader->Psw8HwSettingsOffset     ? ptrSbrHeader->Psw8HwSettingsSize : 0) +
                        (ptrSbrHeader->SerdesHwSettingsOffset   ? ptrSbrHeader->SerdesHwSettingsSize : 0) +
                        (ptrSbrHeader->M0ProcessorImageOffset   ? ptrSbrHeader->M0ProcessorImageSize : 0) ;

       /* Bytes 1FC-1FFh are used for HW checksum field when only SoC HW settings is present in SBR index.
        * It is otherwise reserved if any additional sections are present (PCIE STN HW, Serdes HW or
        * any of the PSW sections). Add 4 bytes to account for the reserved bytes.
        */

       if (checksumOffset  >  (sizeof(SBR_HEADER) + SBR_SOC_HW_SETTINGS_SIZE + sizeof(U32)))
       {
            checksumOffset += 4;
       }

       /* store the SBR Checksum to write later */
       sbrChecksum = *((PU8)(ptrSrcAddr + checksumOffset));

       /* Copy the SBR up to the checksum field */
       flashStatus = haliFlashRegionWrite(ptrSrcAddr, SbrRegion, destOffset, checksumOffset);
       if( flashStatus != HALI_FLASH_SUCCESS )
       {
           status = RW_BUFFER_STS_WRITE_FAILURE;
           break;
       }

       /* Now copy the rest of the SBR, skipping the checksum field */
       destOffset += checksumOffset + sizeof(U32);

       /* A production SBR image including Serdes settings would guarantee that we still had data to write.
        * Additionally there will be more data when there is padding between the SBR and bootloader in place.
        * However, a minimum SBR image includes just the SBR HW Signature, the SBR Index, a
        * PCIE Stn HW settings section, and the checksum.  In this case we will already be done
        * writing the SBR data.  Check for this scenario.
        */
       remainingBytes = ptrSbrImage->ImageSize - sizeof(CHAINED_HEADER) - checksumOffset - sizeof(U32);
       if( remainingBytes )
       {
           ptrSrcAddr = (PU8)((PU8)ptrSbrHeader + checksumOffset + sizeof(U32));

           flashStatus = haliFlashRegionWrite(ptrSrcAddr, SbrRegion, destOffset, remainingBytes);

           if( flashStatus != HALI_FLASH_SUCCESS )
           {
               status = RW_BUFFER_STS_WRITE_FAILURE;
               break;
           }

           destOffset += remainingBytes;
       }

       /* The bootloader gets written next.  It resides right after the end of the SBR */
       ptrSrcAddr = (PU8)((PU8)ptrFlashTableImageHeader + ptrFlashTableImageHeader->BootLoaderOffset);

       flashStatus = haliFlashRegionWrite(ptrSrcAddr, SbrRegion, destOffset,
                                          ptrFlashTableImageHeader->BootLoaderLength );
       if( flashStatus != HALI_FLASH_SUCCESS )
       {
           status = RW_BUFFER_STS_WRITE_FAILURE;
           break;
       }

       /* Last thing to do is go back and write in the checksum to "activate" this image */
       flashStatus = haliFlashRegionWrite((PU8)&sbrChecksum,
                                          SbrRegion,
                                          HALI_FLASH_SBR_START_OFFSET + checksumOffset,
                                          sizeof(U32));
       if( flashStatus != HALI_FLASH_SUCCESS )
       {
           status = RW_BUFFER_STS_WRITE_FAILURE;
           break;
       }
    } while (0);

    return status;
}


/**
 * @Name:   rwBufferIdWriteToFwUpdateRegionLimited()
 *
 * @Description: This function checks whether certain BufferId is rate limited
 *               for download to FW regions in flash
 *
 * @param BufferId - The BufferId to be checked
 *
 * @return - TRUE if BufferId is subject to rate limit, else FALSE.
 *
 * @note Rate limit applies to only 3 buffer IDs, below. All other IDs, such as
 *       HAL flash direct access IDs 0x82 and 0x83, are not limited.
 *
 *****************************************************************************/
static BOOL rwBufferIdWriteToFwUpdateRegionLimited(RW_BUFFER_ID BufferId)
{
    if ((BufferId == RW_BUFFER_ID_OEM_FIRMWARE_UPDATE) ||
        (BufferId == RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE) ||
        (BufferId == RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP))
    {
        return TRUE;
    }
    
    return FALSE;
}


/**
 * @Name:   readWriteBufferIdAccessDisabled()
 *
 * @Description: This function checks whether specified access is disabled for the specified buffer ID.
 *
 * @param PtrReadWriteConfig - The pointer to the read write configuration structure
 * @param BufferId - The BufferId to be checked
 * @param RwBufferOp - Indicates the access requested is write
 *
 * @return - TRUE if BufferId access is disabled
 * @return - FALSE if the BufferId access is not disabled
 *
 *****************************************************************************/
BOOL readWriteBufferIdAccessDisabled(
    PTR_MPI_MGMT_ACCESS_CONFIG_PORT_READ_WRITE PtrReadWriteConfig,
    RW_BUFFER_ID BufferID,
    RW_BUFFER_OPERATION RwBufferOp )
{
    BOOL status = FALSE;
    U8 checkMask;

    // Initialize the checkMask based on the access type
    if( RwBufferOp == RW_BUFFER_OP_WRITE )
    {
        // Bit 0 is for write disable
        checkMask = 1 << 1;
    }
    else
    {
        // Bit 1 is for read disable
        checkMask = 1 << 0;
    }

    switch( BufferID )
    {
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE:
            if( PtrReadWriteConfig->DisableLogicalFwUpgradeEB & checkMask )
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_SPECIAL_INBAND_UART:
            if( PtrReadWriteConfig->DisableInbandUartC4 & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_OEM_FIRMWARE_UPDATE:
            if( PtrReadWriteConfig->DisableFwUpdate00 & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP:
            if( PtrReadWriteConfig->DisableLogicalFwBackupE2 & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_0:
            if( PtrReadWriteConfig->DisableFlashAccessID80 & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_1:                    
            if( PtrReadWriteConfig->DisableFlashAccessID81 & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_2:
            if( PtrReadWriteConfig->DisableFlashAccessID82 & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_3:
            if( PtrReadWriteConfig->DisableFlashAccessID83 & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_4:
            if( PtrReadWriteConfig->DisableFlashAccessID84 & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_5:
            if( PtrReadWriteConfig->DisableFlashAccessID85 & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_6:
            if( PtrReadWriteConfig->DisableFlashAccessID86 & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_7:
            if( PtrReadWriteConfig->DisableFlashAccessID87 & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_8:
            if( PtrReadWriteConfig->DisableFlashAccessID88 & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_9:
            if( PtrReadWriteConfig->DisableFlashAccessID89 & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_A:
            if( PtrReadWriteConfig->DisableFlashAccessID8A & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_B:
            if( PtrReadWriteConfig->DisableFlashAccessID8B & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_C:
            if( PtrReadWriteConfig->DisableFlashAccessID8C & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_D:
            if( PtrReadWriteConfig->DisableFlashAccessID8D & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_E:
            if( PtrReadWriteConfig->DisableFlashAccessID8E & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_F:
            if( PtrReadWriteConfig->DisableFlashAccessID8F & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE:
            if( PtrReadWriteConfig->DisableLogicalRWCFGPageE6 & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_LOG:
            if( PtrReadWriteConfig->DisableLogicalLogIDE5 & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS:
            if( PtrReadWriteConfig->DisableAccess32BitIDC2 & checkMask)
            {
                status = TRUE;
            }
            break;

        case RW_BUFFER_ID_PLATFORM_OPERATIONS:
            if( PtrReadWriteConfig->DisablePlatformOperationE9 & checkMask)
            {
                status = TRUE;
            }
            break;

        case RW_BUFFER_ID_LOGICAL_UNIT_DATA:
            if( PtrReadWriteConfig->DisableLogicalUnitDataEF & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_TRACE:
            if( PtrReadWriteConfig->DisableLogicalTraceE7 & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_LOG_DECODE:
            if( PtrReadWriteConfig->DisableLogicalLogDecodeEA & checkMask)
            {
                status = TRUE;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_TRACE_DECODE:
            if( PtrReadWriteConfig->DisableLogicalTraceDecodeF0 & checkMask)
            {
                status = TRUE;
            }
            break;
        default:
            {
                break;
            }
    }

    return status;
}
