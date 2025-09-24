/***************************************************************************
 *                                                                         *
 *  (c) 2016-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  scsiPlatform.c
 *          Title:  SCSI Command Handler platform functions
 *     Programmer:  Bradley Perry
 *  Creation Date:  March 28, 2016
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   ------------------------------------------------------
 *  09/11/24  SYI   DCSG01794387: Add scsi read write 0xF1 buffer ID support to tunnel SMAPI
 *  09/03/24  VPK   DCSG01744004: Added logic to reject read write buffer access through SCSI
 *                                read, write and microcode download over send diagnostic command
 *  07/24/24  SYI   DCSG01757308: Change malloc to haliDmaMalloc for buffers related to sysdma
 *  04/08/24  KB    DCSG01652496: Add error handling for flash table validation
 *                                failure
 *  02/08/23  JA    DCSG01419552: CSET DCSG01407685: Add error handling for
 *                                SBR validation failure
 *  01/23/23  KB    DCSG01399331: Use uncached memory for sysDMA operation
 *  02/26/22  GH    DCSG01150776: (CSET) Enhanced SPI rate limit for new oob fw download
 *  09/20/21  JA    DCSG00947751: CSET of DCSG00379014: Allow Memory/Register access
 *                                bufferIDs only with vendor specific mode. Skip any
 *                                validation for mode 0xF
 *  09/07/21  SS    DCSG00999439: CSET of DCSG00970734: Rate limit SPI
 *                                Flash writes for firmware updates.
 *  05/17/21  ASV   DCSG00954233: CSET of DCSG00315593: Return error for the
 *                  FW image with bad signature.
 *  07/22/20  SAN   DCSG00301523: CSET DCSG0124986: Verify can reset before continue
 *  05/13/20  VP    DCSG00216922: Return HW error for post FW download failures
 *  04/25/20  JA    DCSG00118336: Added implementation for bufferId to access UDR
 *  06/17/19  HS    PEXSW-1249: Updated code to send the SAS address in big
 *                  endian format in response to inquiry cmd.
 *  04/03/19  PU    PEXSW-1037: Coverity Fixes for 22360 - Copy Designation
 *                  descriptors  separately to avoid overrun warning
 *  03/05/19  HS    PEXSW-954: Modified the MPI SCSI IO Request to honor
 *                  the Skip Count field.
 *  03/04/19  PRV   PEXSW-955: Invalidate initiator id after write is complete
 *  01/21/19  VP    PEXSW-813: Customize SAS addr in the Inquiry VPD
 *                  response for up to 15 SES virtual devices.
 *  03/05/18  BP    SCGCQ01581489: Updated log entry qualifier.
 *  12/11/17  BP    SCGCQ01468044: Removed support for mfg image download.
 *  09/13/17  BP    SCGCQ01449235: Removed obsolete buffer ID types.
 *  07/14/17  BP    SCGCQ01395903: Added null parameter checks.
 *  12/09/16  BP    SCGCQ01213755: Replaced SAS_ADDRESS struct with U64.
 *  11/07/16  BP    SCGCQ01092266: Added comments to oemGetSasAddressPage() call.
 *  06/23/16  JM    SCGCQ01040942: Support to remove extra trace messages
 *                  during firmware update.
 *  06/09/16  KAM   SCGCQ01112584: Update code that fetches the inquiry response
 *                  vendor/product/revision details from haliRegsAccessXXX()
 *  06/03/16  BP    SCGCQ01040147: Updated page ID defined names.
 *  06/02/16  BP    SCGCQ01086573: Added macros for SCSI sense data fields.
 *  05/18/16  SS    SCGCQ01040991: Enabled reg access functions.
 *  05/11/16  KAM   SCGCQ00896527: Updated the temporary Inquiry Vendor/Product/Rev fields
 *  05/11/16  BP    SCGCQ01040143: Cleaned up config page retrieval.
 *  05/04/16  BP    SCGCQ01074057: SCSI_STATUS_CMD_FAILURE_WITH_SENSE added.
 *  04/19/16  BP    SCGCQ01051249: Cleaned up Doxygen tags.
 *  04/08/16  BP    SCGCQ01060050: Moved platform-specific code from
 *                  scsiCmdHandler.c.
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT elements to SCSI.
 *  03/28/16  BP    Initial version adapted from Cub code
 *
 *  Description
 *  ------------
 *  Contains SCSI functions for platform-specific access and information.
 */

#include "haliApi.h"
#include "scsiCmdHandler.h"
#include "scsiUnitAttention.h"
#include "scsiTransport.h"
#include "readWriteBuffer.h"
#include "oemPlatform.h"
#include "inBandUart.h"
#include "scsiPlatform.h"
#include "mpiConfig.h"
#include "mpiMessaging.h"

/* Boot structure for getting the firmware version */
extern HALI_INIT_BOOT_INFO gFwBootInfo;


/**
 * @Name:   scsiCmdHlrSwapBuffer()
 *
 * @Description:  This function will swap bytes in each dword from the supplied
 *                buffer.
 *
 * @param PtrBuffer    - A pointer to the buffer we want to DWORD swap bytes on.
 *                       PtrBuffer must be DWORD aligned.
 *
 * @param SizeInDwords - The number of DWORDS is swap bytes in.
 *
 * @note  This function will fault if the PtrBuffer is NULL or not DWORD aligned
 *
 *****************************************************************************/
static void scsiCmdHlrSwapBuffer(void * PtrBuffer, U32 SizeInDwords)
{
    PU32    ptrBuffer = (PU32)PtrBuffer;

    if( PtrBuffer == NULL )
    {
        fwFault( FAULT_HAL_INVALID_NULL_PARAMETER );
    }
    /* Make sure the pointer is DWORD aligned */
    if( (U32)PtrBuffer & 0x3 )
    {
        /* Fault if the passed pointer is not DWORD aligned */
        fwFault( FAULT_HAL_POINTER_NOT_ALIGNED );
    }

    /* Do a DWORD sized byte swap on the entire buffer */
    while( SizeInDwords-- )
    {
        *ptrBuffer = SWAP_BYTES_IN_U32(*ptrBuffer);
        ptrBuffer++;
    }
}


/**
 * @Name:   scsiCmdCfgPagesInit()
 *
 * @Description:  This function will update the Inquiry and VPD Pages variables
 *                from config page. If the page is not present then default
 *                values will be assigned.
 *
 * @param  PtrCmdHlrGblVars - Ptr to cmd handler global variable to be populated.
 *
 * @return SCSI_CMD_STATUS
 *
 * @note This function has multiple returns
 *****************************************************************************/
SCSI_CMD_STATUS scsiCmdCfgPagesInit(PTR_SCSI_GLOBAL_VARS PtrCmdHlrGblVars)
{
    HALI_CFG_STATUS cfgRdStatus;
    U32 szOfDataToCpy;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_PAGE_VISIBLE_HEADER visibleHdr = {0};
    U64 sasAddr = {0};

    if( PtrCmdHlrGblVars == NULL )
    {
        return SCSI_STATUS_CMD_NULL_PARAM;
    }

    /* Retrieve our SAS Address */
    /* The return value of this call isn't used because sasAddr is still
     * populated with a good default value if the page retrieval fails */
    (void)oemGetSasAddressPage( &sasAddr, sizeof(sasAddr) );

    /* Checking if STANDARD INQUIRY DATA PAGE is present.  */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR;

    cfgRdStatus = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                       HALI_MFG_CONFIG_INQUIRY_ID,
                                       offsetRdFlag,
                                       (PU8)&visibleHdr,
                                       sizeof(HALI_CFG_PAGE_VISIBLE_HEADER),
                                       NULL);

    if( (cfgRdStatus == HALI_CFG_SUCCESS) || (cfgRdStatus == HALI_CFG_OVERFLOW) )
    {
        /* Computing minimum data length which we need to copy. Otherwise we
         * may risk copying grabage data into our structure
         */
        szOfDataToCpy = MIN((visibleHdr.PageLength),
                            (sizeof(SCSI_MANUFACTURE_INQUIRY_PAGE)));

        offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;

        cfgRdStatus = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                           HALI_MFG_CONFIG_INQUIRY_ID,
                                           offsetRdFlag,
                                           (PU8)&(PtrCmdHlrGblVars->InquiryData),
                                           szOfDataToCpy,
                                           NULL);
    }
    else
    {
        /* Setup Default Values for the Inquiry Data; details explained in file
         * scsiCmdHandler.h
         */
        PtrCmdHlrGblVars->InquiryData.PeriphrlDevTyp          = SCSI_INQRY_DEVICE_TYPE_SES;
        PtrCmdHlrGblVars->InquiryData.RemovableMedium         = SCSI_INQRY_BYTE_1;
        PtrCmdHlrGblVars->InquiryData.VerIsoAnsi              = SCSI_INQRY_BYTE_2;
        PtrCmdHlrGblVars->InquiryData.NormacaHisupRspDataFrmt = SCSI_INQRY_BYTE_3;
        PtrCmdHlrGblVars->InquiryData.SccsAccTpgs3pcProtct    = SCSI_INQRY_BYTE_5;
        PtrCmdHlrGblVars->InquiryData.EncservVsMultipAddr16   = SCSI_INQRY_BYTE_6;
        PtrCmdHlrGblVars->InquiryData.Wbus16SyncCmdqueVs      = SCSI_INQRY_BYTE_7;
    }

    /* Setting up VPD page 83h designation descriptor (NAA type) */
    PtrCmdHlrGblVars->VpdDesignDescptr.CodeSet
                       = SCSI_VPD_DESIGNATOR_CODE_SET_BINARY_VALUES;
    PtrCmdHlrGblVars->VpdDesignDescptr.ProtocolIdentifier
                       = SCSI_VPD_DESIGNATOR_PROTOCOL_IDENTIFIER_SAS;
    PtrCmdHlrGblVars->VpdDesignDescptr.DesignatorType
                       = SCSI_VPD_DESIGNATOR_TYPE_NAA;
    PtrCmdHlrGblVars->VpdDesignDescptr.Association
                       = SCSI_VPD_DESIGNATOR_ASSOCIATION_TRGT_PORT_RCVD_REQ;
    PtrCmdHlrGblVars->VpdDesignDescptr.PIV
                       = SCSI_VPD_DESIGNATOR_PIV_VALID_PROTOCOL_IDENTIFIER;
    PtrCmdHlrGblVars->VpdDesignDescptr.DesignatorLength
                       = SCSI_VPD_DESIGNATOR_LENGTH_NAA;

    /* Copy the SAS Address( in big endian DW order)to the designator field of
     * VPD page 83h.
     */
    memcpy( &(PtrCmdHlrGblVars->VpdDesignDescptr.Designator[0]),
            &sasAddr.Field.High,
            sizeof(U32) );

    memcpy( &(PtrCmdHlrGblVars->VpdDesignDescptr.Designator[4]),
            &sasAddr.Field.Low,
            sizeof(U32) );


    /* Swapping the designator data as we need to send the designator in
     * Big Endian format over SAS link.
     */
    scsiCmdHlrSwapBuffer((PtrCmdHlrGblVars->VpdDesignDescptr.Designator),
                         BYTES_TO_DWORDS(SCSI_VPD_DESIGNATOR_LENGTH_NAA));


    /* Setting up VPD page 83h designation descriptor which has association
     * with the logical unit
     */
    PtrCmdHlrGblVars->VpdLUNAssociatedDesignDescptr.CodeSet
                       = SCSI_VPD_DESIGNATOR_CODE_SET_BINARY_VALUES;
    PtrCmdHlrGblVars->VpdLUNAssociatedDesignDescptr.ProtocolIdentifier
                       = 0;
    PtrCmdHlrGblVars->VpdLUNAssociatedDesignDescptr.DesignatorType
                       = SCSI_VPD_DESIGNATOR_TYPE_NAA;
    PtrCmdHlrGblVars->VpdLUNAssociatedDesignDescptr.Association
                       = SCSI_VPD_DESIGNATOR_ASSOCIATION_LUN_RCVD_REQ;
    PtrCmdHlrGblVars->VpdLUNAssociatedDesignDescptr.PIV
                       = SCSI_VPD_DESIGNATOR_PIV_NOT_VALID;
    PtrCmdHlrGblVars->VpdLUNAssociatedDesignDescptr.DesignatorLength
                       = SCSI_VPD_DESIGNATOR_LENGTH_NAA;

    /* The SSP target SAS address will be used to show that the SES target is
     * unique to this platform.
     * SAS Address is copied in big endian DW order.
     */
    memcpy( &(PtrCmdHlrGblVars->VpdLUNAssociatedDesignDescptr.Designator[0]),
            &sasAddr.Field.High,
            sizeof(U32) );
    memcpy( &(PtrCmdHlrGblVars->VpdLUNAssociatedDesignDescptr.Designator[4]),
            &sasAddr.Field.Low,
            sizeof(U32) );


    /* Swapping the designator data as we need to send the desingator in
     * Big Endian format over SAS link.
     */
    scsiCmdHlrSwapBuffer((PtrCmdHlrGblVars->VpdLUNAssociatedDesignDescptr.Designator),
                         BYTES_TO_DWORDS(SCSI_VPD_DESIGNATOR_LENGTH_NAA));


    /* Assign additional descriptors data length */
    PtrCmdHlrGblVars->VpdAdditionalDescptr.DataLength =
        oemGetCfgPageSize(HALI_MFG_CONFIG_VPD_ADDITIONAL_DESCRIPTORS_ID);

    /* Get additional descriptors for Vpd Page 83h.  The pointer
     * to the memory allocated for oemGetInquiryVPDPage83Info() is
     * stored for use throughout runtime.  This memory will never
     * be freed.
     */
    PtrCmdHlrGblVars->VpdAdditionalDescptr.VpdAdditionalDescptrList =
        haliMallocDmaMemory( HALI_MEMORY_ID_IMEM, PtrCmdHlrGblVars->VpdAdditionalDescptr.DataLength );
    cfgRdStatus = oemGetInquiryVPDPage83Info(
        PtrCmdHlrGblVars->VpdAdditionalDescptr.VpdAdditionalDescptrList,
        PtrCmdHlrGblVars->VpdAdditionalDescptr.DataLength );
    if( cfgRdStatus != HALI_CFG_SUCCESS )
    {
        PtrCmdHlrGblVars->VpdAdditionalDescptr.DataLength = 0;
    }

    /* Checking if UNIT SERIAL NUMBER PAGE is present */
    cfgRdStatus = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                       HALI_MFG_CONFIG_VPD_UNIT_SERIAL_NUM_ID,
                                       offsetRdFlag,
                                       (PU8)&visibleHdr,
                                       sizeof(HALI_CFG_PAGE_VISIBLE_HEADER),
                                       NULL);

    if( (cfgRdStatus == HALI_CFG_SUCCESS) || (cfgRdStatus == HALI_CFG_OVERFLOW) )
    {
        PtrCmdHlrGblVars->Flags.VpdPage80Present = 1;
    }
    else
    {
        PtrCmdHlrGblVars->Flags.VpdPage80Present = 0;
    }

    return SCSI_STATUS_CMD_SUCCESS;
}


/**
 * @Name: scsiCmdGetChipId()
 *
 * @Description: Writes the four-byte Chip ID to the provided buffer.
 *               This ASCII designation is used in the vendor-specific
 *               area when responding to inquiry commands.
 *
 * @param PtrChipId Allocated buffer in which to write the four-byte Chip ID.
 *
 *****************************************************************************/
void scsiCmdGetChipId( PU8 PtrChipId )
{
    if( PtrChipId != NULL )
    {
        memcpy( PtrChipId, SCSI_CMD_HLR_CHIP_ID, SCSI_CMD_HLR_CHIP_ID_LENGTH );
    }
}


/**
 * @Name: scsiGetClockMs()
 *
 * @Description: Return the current value of a system clock in milliseconds.
 *
 * @return The current value of the running clock in milliseconds
 *
 *****************************************************************************/
U64 scsiGetClockMs( void )
{
    return haliOsGetSystemClock();
}


/**
 * @Name: scsiSetClockMs()
 *
 * @Description: Set the current value of a system clock in milliseconds.
 *
 * @param Milliseconds - The value of the system clock expressed as the number
 *                       of milliseconds
 *
 *****************************************************************************/
void scsiSetClockMs( U64 Milliseconds )
{
    haliOsSetSystemClock(Milliseconds, FALSE);
}

/**
 * @Name: scsiPostCmdProcess()
 *
 * @Description: Performs any platform-specific processing following
 *               completion of a SCSI command.
 *
 * @param ResponseStatus - Status code to completed command.
 *
 *****************************************************************************/
void scsiPostCmdProcess( SCSI_CMD_STATUS ResponseStatus )
{
    /* Reset platform functionality timer in command buffer ID */
    rwBufferPostProcess(ResponseStatus);
}


/**
 * @Name:   scsiCmdPostMicroCodeUpdateHandler()
 *
 * @Description:  This API will perform mode specific operation (reset) after
 *                the full microcode has been downloaded.
 *                1. OEM specific reset will be undertaken by this API.
 *                2. Saves state of microcode update for mode, 0xE so that reset
 *                   can be performed when SCSI cmd with mode 0xF is received
 *                   and this API is called.
 *                3. If SendStatus is set TRUE this API will send a response
 *                   (GOOD) to the host before reset.
 *
 * @param PtrCmdData - Pointer to SCSI command data received from host contains
 *                     the details of data write operation.
 *
 * @param WriteBufMode - Mode in which the microcode has been
 *                       downloaded.
 *
 * @param BufferID     - Download Buffer ID.
 *
 * @param SendStatus - If its value is TRUE, the GOOD response is
 *                     sent to the host (marking completion of microcode
 *                     download) before resetting.
 *
 * @retval FALSE - If reset can't be performed for mode 0xF (as mode 0xE was not
 *                 received)
 * @retval TRUE  - For all other cases. Default return type is true.
 *         Return type of this API should be checked for only mode 0xF
 *         processing
 *
 * @note IMP: This API should be called only when full microcode has been
 *       downloaded, otherwise this device may not boot due to firmware
 *       image corruption.
 *
 *****************************************************************************/
BOOL scsiCmdPostMicroCodeUpdateHandler(PTR_SCSI_CMD_DATA PtrCmdData,
                                       U8 WriteBufMode,
                                       U8 BufferID,
                                       BOOL SendStatus)
{
    BOOL returnStatus = TRUE, performReset = FALSE;
    PTR_SCSI_GLOBAL_VARS ptrCmdHlrGblVars = scsiGetCmdHlrGlobalVarPtrMacro();

    if( PtrCmdData == NULL )
    {
        fwFault( FAULT_HAL_INVALID_NULL_PARAMETER );
    }

    /* Checking for mode 4, 5, 6, 7 */
    if( ( WriteBufMode == SCSI3_WRITE_BUFFER_MODE_NO_OFFSET_NO_SAVE_ACTIVATE)   ||
        ( WriteBufMode == SCSI3_WRITE_BUFFER_MODE_OFFSET_NO_SAVE_ACTIVATE)      ||
        ( WriteBufMode == SCSI3_WRITE_BUFFER_MODE_NO_OFFSET_SAVE_OPT_ACTIVATE ) ||
        ( WriteBufMode == SCSI3_WRITE_BUFFER_MODE_OFFSET_SAVE_OPT_ACTIVATE ) )
    {
        /* Need to reset for mode 4, 5, 6, 7 */
        performReset = TRUE;
    }
    /* Checking for mode 0xE */
    else if( WriteBufMode == SCSI3_WRITE_BUFFER_MODE_OFFSET_SAVE_DEFER_ACTIVATE )
    {
        /* Saving state, so that SCSI cmd with mode 0xF can activate FW */
        ptrCmdHlrGblVars->Flags.WriteBufModeERcvd = 1;
    }

    /* Checking for mode 0xF */
    else if( WriteBufMode == SCSI3_WRITE_BUFFER_MODE_ACTIVATE_DEFERRED_MICRO_CODE )
    {
        /* Checking if SCSI cmd with mode 0xE is already received */
        if( ptrCmdHlrGblVars->Flags.WriteBufModeERcvd )
        {
            /* As saftey code resetting flag, ideally there should be reset */
            ptrCmdHlrGblVars->Flags.WriteBufModeERcvd = 0;

            /* Need to reset for mode 0xF */
            performReset = TRUE;
        }
        else
        {
            returnStatus = FALSE;
        }
    }

    /* Check if we need to reset */
    if( performReset )
    {
        /* Check if we need to send a response */
        if( SendStatus )
        {
            /* Sending GOOD Response */
            PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_SUCCESS;
            scsiSendStatus(PtrCmdData);
        }

        // TRUE if it's ok to continue with the ACTIVATE or FALSE if not ok
        if ( haliFwActiveReceivedNotify() == TRUE)
        {
            /* Calling OEM API for reset */
            switch(BufferID)
            {
                /* These buffer IDs map to the regions containing persistent
                 * manufacturing config page data that has been changed from
                 * the defaults. */
                case RW_BUFFER_ID_DIRECT_REGION_4:
                case RW_BUFFER_ID_DIRECT_REGION_5:
                case RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE:
                    oemProcessResetType(OEM_RESET_TYPE_MFG_DATA_UPDATE);
                    break;

                case RW_BUFFER_ID_OEM_FIRMWARE_UPDATE:
                case RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP:
                    oemProcessResetType(OEM_RESET_TYPE_CONCAT_UPDATE);
                    break;

                /* Default microcode update reset. Applicable to firmware update.
                 * By default ARM reset happens here. But reset type can be modified
                 * by modifying oemplatformcallback.c file
                 */
                default:
                    oemProcessResetType(OEM_RESET_TYPE_MICRO_CODE_UPDATE);
                    break;
            }
        }
    }
    return returnStatus;
}


/**
 * @Name:   scsiCmdDownloadAndWriteDataToBuffer()
 *
 * @Description: This function will download and write data to the buffer ID
 *               passed. It can be used for firmware and manufacturing image
 *               download. The details are:
 *                 1. This function validates if data can be written into the
 *                    buffer ID (I/P).
 *                 2. It fetches the requested size of data from the host and
 *                    writes (flashes/burns) the data it into buffer.
 *                    Fetching of data is done in chunks of
 *                    SzOfPartialDataFetchBuf (I/P Param).
 *                 3. It internally allocates buffer of size
 *                    SzOfPartialDataFetchBuf and gets the data transferred
 *                    (into buffer) from the host (through hal receive data
 *                    mechanism - sending XFR_RDY Frm, Data FrmRcvd ISR and
 *                    Event Block-Unblocking. Once the buffer gets filled by the
 *                    Data Frm Rcvd ISR, thread gets unblocked and data from the
 *                    buffer is written to the Flash). Buffer is now free again
 *                    to complete the the remaining data write requested by the
 *                    SCSI cmd.
 *
 * @param   PtrCmdData - Pointer to SCSI Command context in which to download data
 *
 * @param   SzOfPartialDataFetchBuf - Size of buffer which will be allocated by
 *                                    the API to fetch data from the host. The
 *                                    allocated buffer will be reused till all
 *                                    the data requested by the user (param
 *                                    SzOfTotalDataToDownload) is written to the
 *                                    buffer.
 *
 * @param   BufferID - Buffer ID into which data (firmware image) should be
 *                     written. It should be of type RW_BUFFER_ID.
 *
 * @param   BufferOffset - Offset (for a bufferID) from where the data will be
 *                         written.
 *
 * @param   DataOffset - Offset for host data buffer, maps to the requested
 *                       offset field of XFER_RDY IU.
 *
 * @param   SzOfTotalDataToDownload - Total size of data which will be
 *                                    downloaded and written into the flash.
 *
 * @retval  SCSI_CMD_STATUS Indicating success or failure of IO.
 * @retval  SCSI_STATUS_CMD_SCSI_CDB_INVALID   Buffer parameter i.e.
 *                                             Buffer ID or Buffer Size
 *                                             is/are invalid in CDB.
 * @retval  SCSI_STATUS_DATA_FLASH_WRT_ERR   There is error in writting
 *                                           data to the flash.
 * @retval  SCSI_STATUS_CMD_FAILURE_WITHOUT_SENSE   Memory allocation failed.
 * @retval  SCSI_STATUS_CMD_NULL_PARAM - Null parameter provided.
 *
 * @note This function has multiple returns.
 *****************************************************************************/
SCSI_CMD_STATUS
            scsiCmdDownloadAndWriteDataToBuffer(PTR_SCSI_CMD_DATA PtrCmdData,
                                                U32  SzOfPartialDataFetchBuf,
                                                U32  BufferID,
                                                U32  BufferOffset,
                                                U32  DataOffset,
                                                U32  SzOfTotalDataToDownload)
{
    PU8 ptrDataRcvBuf;            /* Pointer to the Write (Data Rcv) Buffer */
    RW_BUFFER_STATUS bufferStatus;
    SCSI_CMD_STATUS returnStatus = SCSI_STATUS_CMD_SUCCESS;

    if( PtrCmdData == NULL )
    {
        return SCSI_STATUS_CMD_NULL_PARAM;
    }

    /* Check if size of receive buffer is 0 */
    if( SzOfPartialDataFetchBuf )
    {
        /* Make default size of receive buffer = 4Kb */
        SzOfPartialDataFetchBuf = SCSI_MAX_RD_WRT_BUF_SIZE;
    }

    /* Check whether the Buffer ID access is disabled for the particular initiator.
     * First check whther the Buffer ID is allowed for this initiator. If yes do
     * any validation and initialization required before starting the
     * buffer operation.
     */
    if( mpiCheckReadWriteAccessDisabled( PtrCmdData->InitiatorId,
                                         (RW_BUFFER_ID)BufferID,
                                         RW_BUFFER_OP_WRITE ) )
    {
        bufferStatus = RW_BUFFER_STS_INVALID_ID;
    }
    else
    {
        bufferStatus = rwBufferWriteValidate( (RW_BUFFER_ID)BufferID,
                                              BufferOffset,
                                              SzOfTotalDataToDownload);
    }

    if( bufferStatus == RW_BUFFER_STS_SUCCESS )
    {
        /* Only perform an erase operation if starting from buffer offset
         * is 0.
         */
        if( BufferOffset == 0 )
        {
           bufferStatus = rwBufferWriteStart( (RW_BUFFER_ID)BufferID,
                                              RW_BUFFER_FLAGS_ERASE | RW_BUFFER_FLAGS_DISPLAY_TRACE );
        }
        else
        {
           bufferStatus = rwBufferWriteStart( (RW_BUFFER_ID)BufferID,
                                              RW_BUFFER_FLAGS_NONE );
        }
    }

    /* Checking if buffer is valid for operation */
    if( bufferStatus != RW_BUFFER_STS_SUCCESS )
    {
        if( bufferStatus == RW_BUFFER_STS_ARB_LOST )
        {
            returnStatus = SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
        }
        else if( bufferStatus == RW_BUFFER_STS_WRITE_INIT_FAILURE )
        {
            returnStatus = SCSI_STATUS_DATA_FLASH_WRT_ERR;
        }
        else
        {
            /* Return Invalid CDB */
            returnStatus = SCSI_STATUS_CMD_SCSI_CDB_INVALID;
        }
    }

    /* Check if buffer is valid */
    if( SCSI_IS_SUCCESS(returnStatus) )
    {
        /* Checking if the data remaining is less than the buffer size */
        if( SzOfTotalDataToDownload < SzOfPartialDataFetchBuf)
        {
            /* Making size of receive buffer is size of microcode */
            SzOfPartialDataFetchBuf = SzOfTotalDataToDownload;
        }

        /* Allocating memory to receive data in chunks of
         * SzOfPartialDataFetchBuf. Since, this memory is
         * used for sysDMA to receive the data -we need
         * to allocate memory from the uncached region.
         */
        ptrDataRcvBuf = (PU8) haliMallocDmaMemory(HALI_MEMORY_ID_IMEM, SzOfPartialDataFetchBuf);
        haliAssert(ptrDataRcvBuf != NULL, FAULT_HAL_MEMORY_ALLOC_FAILED);

        if( NULL != ptrDataRcvBuf )
        {
            /* Checking counter for data 'remaining'/'to be received' (initially =
             * SCSI requested data size) to see if all the data is received.
             * This loop will fetch and write data to the buffer.
             */
            while( SzOfTotalDataToDownload )
            {
                /* We are assuming succesful data reception and adjusting SCSI
                 * requested data size (SzOfTotalDataToDownload) with the size of
                 * buffer (SzOfPartialDataFetchBuf) in which data will be copied
                 * by scsiCmdReadData().
                 */
                if( SzOfTotalDataToDownload > SzOfPartialDataFetchBuf )
                {
                    /* Adjusting the data remaining variable with the size of data
                     * rcv buffer.
                     */
                    SzOfTotalDataToDownload -= SzOfPartialDataFetchBuf;
                }
                else
                {
                    /* Case of last set of data reception, so making Size of data
                     * receive buffer = size of data remaining and then, making
                     * data remaining variable = 0
                     */
                    SzOfPartialDataFetchBuf = SzOfTotalDataToDownload;
                    SzOfTotalDataToDownload = 0;
                }

                /* Request 'SzOfPartialDataFetchBuf' amount of data from the
                 * host. Host data will be copied in the buffer ptr passed. */
                returnStatus = scsiCmdReadData( ptrDataRcvBuf,
                                                DataOffset,
                                                SzOfPartialDataFetchBuf,
                                                PtrCmdData->PtrTransportData );

                if( SCSI_IS_SUCCESS(returnStatus) )
                {
                    /* This API will write the fetched data to flash */
                    bufferStatus = rwBufferWrite( (RW_BUFFER_ID)BufferID,
                                                  ptrDataRcvBuf,
                                                  BufferOffset,
                                                  SzOfPartialDataFetchBuf);

                    if( bufferStatus != RW_BUFFER_STS_SUCCESS )
                    {
                        if( bufferStatus == RW_BUFFER_STS_ARB_LOST )
                        {
                            returnStatus = SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
                        }
                        else if ( bufferStatus == RW_BUFFER_STS_INVALID_USD_IMAGE_HEADER )
                        {
                            returnStatus = SCSI_STATUS_CMD_INVALID_PARAM;
                        }
                        else
                        {
                            returnStatus = SCSI_STATUS_DATA_FLASH_WRT_ERR;
                        }

                        /* If the buffer write fails then break from the loop */
                        break;
                    }

                    /* Update the data offset with size of data received*/
                    DataOffset += SzOfPartialDataFetchBuf;

                    /* Update the buffer offset with size of data received */
                    BufferOffset += SzOfPartialDataFetchBuf;
                }
                else
                {
                    /* If the receive data fails then break from the loop */
                    break;
                }
            }

            /* Loop for fetching and writting data is over, so now freeing the
             * allocated memory.
             */
            haliFreeDmaMemory(ptrDataRcvBuf);

            /* Perform any clean up required after completing the buffer write. */
            bufferStatus = rwBufferWriteEnd( (RW_BUFFER_ID)BufferID,
                                                RW_BUFFER_FLAGS_DISPLAY_TRACE );

            /* All but write-protection errors are ignored in post processing functions */
            if (bufferStatus == RW_BUFFER_STS_WP_FAILURE)
            {
                /* If the OEM/platform fails to secure back the flash after FW
                 * FW download operation, return HARDWARE_ERROR sense key so
                 * the host can handle the failure.
                 */
                returnStatus = SCSI_STATUS_DATA_FLASH_WRT_ERR;
            }
            else if ( (bufferStatus == RW_BUFFER_STS_FW_IMG_AUTH_FAILED) ||
                      (bufferStatus == RW_BUFFER_STS_SBR_VALIDATION_FAILED) ||
                      (bufferStatus == RW_BUFFER_STS_FT_VALIDATION_FAILED) )
            {
                returnStatus = SCSI_STATUS_DATA_FW_SIG_FAILED;
            }
            else if ( bufferStatus == RW_BUFFER_STS_CANT_VERIFY_FW_IMG )
            {
                returnStatus = SCSI_STATUS_DATA_CANT_VERIFY_FW_SIG;
            }
        }
        else
        {
            /* Returning error on malloc failure.*/
            returnStatus = SCSI_STATUS_CMD_FAILURE_WITHOUT_SENSE;

            /* Perform any clean up required on malloc failure.  */
            rwBufferWriteEnd( (RW_BUFFER_ID)BufferID,
                               RW_BUFFER_FLAGS_MALLOC_FAILED | RW_BUFFER_FLAGS_DISPLAY_TRACE );
        }
    }

    return returnStatus;
}


/**
 * @Name:   scsiCmdHlrSendVpdInquiryRsp()
 *
 * @Description: Formats and transmits the supported VPD Pages.
 *
 * @param PtrCmdData - Pointer to the command data structure
 *
 * @param EVPDPageCode -  Page code whose data has to be sent to the host
 *
 * @param AllocationLength - The max number of bytes in the response.
 *
 * @return  SCSI_CMD_STATUS indicating success or failure of IO.
 *
 * @note    This function uses the InvalidLun Flag to determine how to build
 *          the inquiry.  If the LUN is invalid, we need to report via the
 *          inquiry that nothing is connected to the specified LUN.
 *          This function has multiple returns.
 *
 *****************************************************************************/
SCSI_CMD_STATUS scsiCmdHlrSendVpdInquiryRsp( PTR_SCSI_CMD_DATA PtrCmdData,
                                             U8   EVPDPageCode,
                                             U32  AllocationLength )
{
    U32 length=0;
    SCSI_CMD_STATUS returnStatus = SCSI_STATUS_CMD_SCSI_CDB_INVALID;
    PTR_SCSI_GLOBAL_VARS ptrCmdHlrGblVars = scsiGetCmdHlrGlobalVarPtrMacro();

    if( PtrCmdData == NULL )
    {
        return SCSI_STATUS_CMD_NULL_PARAM;
    }

    /* Populate data depending on the EVPD page code requested */
    switch ( EVPDPageCode )
    {
        /* VPD Page Code = 00h */
        case SCSI_VPD_PAGE_TYPE_SUPPORTD_VPD_PAGES:
        {
            SCSI_VPD_PAGE_SUPPORTED_PAGES vpdSuppPages;
            U32 index = 0;
            U32 pageLength = 2; /* at least 00h and 83h, which are mandatory */

            memset(&vpdSuppPages, 0, sizeof(SCSI_VPD_PAGE_SUPPORTED_PAGES));

            /* Assigning the peripheral type and page code. */
            vpdSuppPages.VpdPageHdr.Peripheral
                                 = ptrCmdHlrGblVars->InquiryData.PeriphrlDevTyp;
            vpdSuppPages.VpdPageHdr.PageCode = EVPDPageCode;

            /* If invalid LUN, set the device type as invalid */
            if( PtrCmdData->InvalidLun )
            {
                vpdSuppPages.VpdPageHdr.Peripheral
                                        = SCSI_INQRY_DEVICE_TYPE_INVALID;
            }

            /* Set up the data for response to Supported VPD Pages inquiry */
            vpdSuppPages.SupportedVPDPages[index++]
                                        = SCSI_VPD_PAGE_TYPE_SUPPORTD_VPD_PAGES;

            /* Check if the page 80h is present if so then send its code. If
             * usr wishes to add more pages it can be done this way by using a
             * flag which is initialized at the bootup by reading the
             * corresponding page and marking it as present or absent. This way
             * its faster to notify the host about the number of pages present.
             * Also variable SCSI_VPD_MAX_NUM_OF_SUPPORTED_PAGES needs to be
             * updated if more pages are added.
             */
            if( ptrCmdHlrGblVars->Flags.VpdPage80Present == 1 )
            {
                /* Add page 80h as a supported page when present */
                pageLength++;
                vpdSuppPages.SupportedVPDPages[index++]
                                        = SCSI_VPD_PAGE_TYPE_UNIT_SERIAL_NUM;
            }

            /* Add page 83h: the mandatory Device Identification Page */
            vpdSuppPages.SupportedVPDPages[index++]
                                        = SCSI_VPD_PAGE_TYPE_DEV_IDENTIFCN;

            /* Set the page length = Number of pages supported */
            vpdSuppPages.PageLength = pageLength;

            /* Set the data length to send and assign the data pointer */
            length = MIN( AllocationLength,
                          (sizeof(SCSI_VPD_PAGE_SUPPORTED_PAGES)-
                          (SCSI_VPD_MAX_NUM_OF_SUPPORTED_PAGES - pageLength)));

            returnStatus = scsiCmdWriteData( (PU8)&vpdSuppPages,
                                             PtrCmdData->SkipCount,
                                             length,
                                             PtrCmdData->PtrTransportData );

            /* Add data for new supported pages here */
            break;
        }

        /* VPD Page Code = 83h */
        case SCSI_VPD_PAGE_TYPE_DEV_IDENTIFCN:
        {
            SCSI_VPD_PAGE_DEVICE_IDENTIFICATION vpdDevIdnPage;
            U32 sendLength, lenAddDescriptors = 0;
            S32 allocRemaining = AllocationLength;
            memset(&vpdDevIdnPage, 0, sizeof(SCSI_VPD_PAGE_DEVICE_IDENTIFICATION));

            lenAddDescriptors = ptrCmdHlrGblVars->VpdAdditionalDescptr.DataLength;

            /* Assigning the peripheral type and page code. */
            vpdDevIdnPage.VpdPageHdr.Peripheral
                                 = ptrCmdHlrGblVars->InquiryData.PeriphrlDevTyp;
            vpdDevIdnPage.VpdPageHdr.PageCode = EVPDPageCode;

            /* If invalid LUN, set the device type as invalid */
            if( PtrCmdData->InvalidLun )
            {
                vpdDevIdnPage.VpdPageHdr.Peripheral
                                               = SCSI_INQRY_DEVICE_TYPE_INVALID;
            }

            /* NAA mandatory descriptor built at the time of initialization
             * initialized data for device identification and LUN Associated
             * Designation Descriptor
             */
            memcpy(&(vpdDevIdnPage.DesignDescptrList[0]),
                   &(ptrCmdHlrGblVars->VpdDesignDescptr),
                   sizeof(SCSI_VPD_DESIGNATION_DESCRIPTOR));

            memcpy(&(vpdDevIdnPage.DesignDescptrList[1]),
                   &(ptrCmdHlrGblVars->VpdLUNAssociatedDesignDescptr),
                   sizeof(SCSI_VPD_DESIGNATION_DESCRIPTOR));

            /* Customize the SAS address in VPD field for the IOC that sent the VPD request */
            mpiDeriveSasAddr(PtrCmdData->TargetId, (PU64)&(vpdDevIdnPage.DesignDescptrList[0].Designator[0]));
            mpiDeriveSasAddr(PtrCmdData->TargetId, (PU64)&(vpdDevIdnPage.DesignDescptrList[1].Designator[0]));

            /* Set the total page length in BigEndian format */
            vpdDevIdnPage.PageLength = SWAP_BYTES_IN_U32(
                ( sizeof(SCSI_VPD_DESIGNATION_DESCRIPTOR) * 2 )
                                    +
                lenAddDescriptors) >> 16;

            /* Compute data length to send and assign the data pointer */
            sendLength = MIN( AllocationLength,
                         (sizeof(SCSI_VPD_PAGE_DEVICE_IDENTIFICATION)));

            /* Send header + NAA descriptor */
            returnStatus = scsiCmdWriteData( (PU8)&vpdDevIdnPage,
                                             PtrCmdData->SkipCount,
                                             sendLength,
                                             PtrCmdData->PtrTransportData );
            allocRemaining -= sendLength;

            /* Send additional descriptors, if present and if we have
             *  remaining allocation length
             */
            if( (returnStatus == SCSI_STATUS_CMD_SUCCESS) &&
                (lenAddDescriptors > 0) &&
                (allocRemaining > 0) )
            {
                /* Finding send length */
                sendLength = MIN( allocRemaining, lenAddDescriptors);

                /* Send additional descriptors if present */
                returnStatus = scsiCmdWriteData(
                        ptrCmdHlrGblVars->VpdAdditionalDescptr.VpdAdditionalDescptrList,
                        sizeof(SCSI_VPD_PAGE_DEVICE_IDENTIFICATION),
                        sendLength,
                        PtrCmdData->PtrTransportData );
            }

            break;
        }

        /* VPD Page Code = 80h */
        case SCSI_VPD_PAGE_TYPE_UNIT_SERIAL_NUM:
        {
            HALI_CFG_STATUS cfgRdStatus;
            HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
            HALI_CFG_PAGE_VISIBLE_HEADER visibleHdr = {0};
            PU8 ptrPageBuffer = NULL;
            U32 pageLength;

            /* Read page header */
            offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR;

            cfgRdStatus = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                               HALI_MFG_CONFIG_VPD_UNIT_SERIAL_NUM_ID,
                                               offsetRdFlag,
                                               (PU8)&visibleHdr,
                                               sizeof(HALI_CFG_PAGE_VISIBLE_HEADER),
                                               NULL );

            if( (cfgRdStatus == HALI_CFG_SUCCESS) || (cfgRdStatus == HALI_CFG_OVERFLOW) )
            {
                /* Check if page contains enough data.
                 * The following check ensures that at least one character is
                 * available in the serial number field.
                 */

                if( visibleHdr.PageLength > (sizeof(HALI_CFG_PAGE_VISIBLE_HEADER) +
                    sizeof(SCSI_VPD_PAGE_UNIT_SERIAL_NUM)) )
                {
                    pageLength = visibleHdr.PageLength - sizeof(HALI_CFG_PAGE_VISIBLE_HEADER);
                }
                else
                {
                    /* When serial number is not available,
                     * sensekey SK_ILLEGAL_REQUEST(0x05) and additional sense code
                     * SCSI3_ASC_INVALID_FIELD_IN_CDB(0x24) are returned to host.
                     */
                    break;
                }

                ptrPageBuffer = haliMallocDmaMemory( HALI_MEMORY_ID_IMEM, pageLength );

                if( ptrPageBuffer != NULL )
                {
                    /* Code for copying product serial number from Config Page. The
                     * page data is initailized in the global structure only for the
                     * mandatory pages.
                     */

                    memset(ptrPageBuffer, 0, pageLength);

                    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;

                    cfgRdStatus = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                                       HALI_MFG_CONFIG_VPD_UNIT_SERIAL_NUM_ID,
                                                       offsetRdFlag,
                                                       (PU8)ptrPageBuffer,
                                                       pageLength,
                                                       &length );

                    if( cfgRdStatus == HALI_CFG_SUCCESS )
                    {
                        /* Get the relevant VPD page length.
                         * Config page contains maximum allowed characters as configured
                         * in XML schema. But it is possible for a particular platform
                         * customization to use less than maximum character for
                         * Platform Serial Number.
                         */

                        pageLength = sizeof(SCSI_VPD_PAGE_UNIT_SERIAL_NUM) +
                            ((PTR_SCSI_VPD_PAGE_UNIT_SERIAL_NUM)ptrPageBuffer)->PageLength;

                        /* Exclude excess characters at the end of Platform Serial Number. */
                        if( length > pageLength )
                        {
                            length = pageLength;
                        }

                        /* Assigning buffer and length of data to be sent to host */
                        length = MIN(AllocationLength, length);

                        /* If invalid LUN, set the device type as invalid */
                        if( PtrCmdData->InvalidLun )
                        {
                            ((PTR_SCSI_VPD_PAGE_UNIT_SERIAL_NUM)ptrPageBuffer)->
                                VpdPageHdr.Peripheral
                                = SCSI_INQRY_DEVICE_TYPE_INVALID;
                        }
                        returnStatus = scsiCmdWriteData( ptrPageBuffer,
                                                         PtrCmdData->SkipCount,
                                                         length,
                                                         PtrCmdData->PtrTransportData );
                    }

                    haliFreeDmaMemory(ptrPageBuffer);
                }
            }

            break;
        }

        default:
        /* Returning enum => command not supported */
        returnStatus = SCSI_STATUS_CMD_SCSI_CDB_INVALID;
            break;
    }
    return returnStatus;
}


/**
 * @Name:   scsiCmdHlrSendInquiryRsp()
 *
 * @Description: Formats and transmits the SCSI inquiry response.
 *
 * @param PtrCmdData - Pointer to the Cmd Data structure
 *
 * @param AllocationLength - The max number of bytes in the response.
 *
 * @return  SCSI_CMD_STATUS indicating success or failure of IO.
 *
 * @note    This function uses the InvalidLun Flag to determine  how to build
 *          the inquiry.  If the LUN is invalid, we need to report via the
 *          inquiry that nothing is connected to the specified LUN.
 *
 *****************************************************************************/
SCSI_CMD_STATUS scsiCmdHlrSendInquiryRsp( PTR_SCSI_CMD_DATA PtrCmdData,
                                          U32 AllocationLength )
{
    int  offset;
    PU8  ptrDataIU;
    U32  szDataIUInBytes;
    SCSI3_InquiryRsp_t *ptrScsiInqryRsp;
    SCSI_CMD_STATUS returnStatus;
    PTR_FW_HEADER ptrFwHeader = gFwBootInfo.PtrActiveFwHeader;
    /* Size of max payload should be 56 bytes. */
    U32 maxPayloadBytes = sizeof(SCSI3_InquiryRsp_t)
                          + (sizeof(FW_VERSION_STRUCT) * sizeof(U32))
                          + SCSI_CMD_HLR_CHIP_ID_LENGTH;
    PTR_SCSI_GLOBAL_VARS ptrCmdHlrGblVars = scsiGetCmdHlrGlobalVarPtrMacro();

    /* Compute the INQ Rsp Frm length we need to send for initializing the data */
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
    else if( PtrCmdData == NULL )
    {
        returnStatus = SCSI_STATUS_CMD_NULL_PARAM;
    }
    else
    {
        /* Allocating size of pool memory. */
        ptrDataIU = (PU8)haliMallocDmaMemory( HALI_MEMORY_ID_IMEM, maxPayloadBytes );
        haliAssert(ptrDataIU != NULL, FAULT_HAL_MEMORY_ALLOC_FAILED);

        if ( NULL != ptrDataIU )
        {
            /* Set the buffer to ASCII spaces */
            memset( ptrDataIU, ' ', maxPayloadBytes );

            /* Assigning data to SCSCI Inquiry Rsp Ptr */
            ptrScsiInqryRsp = (SCSI3_InquiryRsp_t *)ptrDataIU;

            /* Setup the first 8 bytes of the response */

            /* Checking the invalid LUN flag */
            if( PtrCmdData->InvalidLun == TRUE )
            {
                /* Response that we don't support a device on this LUN */
                ptrScsiInqryRsp->Peripheral = SCSI_INQRY_DEVICE_TYPE_INVALID;
            }
            else
            {
                ptrScsiInqryRsp->Peripheral = ptrCmdHlrGblVars->InquiryData.PeriphrlDevTyp;
            }

            /* Fields are expalined in details in .h file */
            ptrScsiInqryRsp->RmbDevTypeModifier
                            = ptrCmdHlrGblVars->InquiryData.RemovableMedium;

            ptrScsiInqryRsp->IsoAnsi = ptrCmdHlrGblVars->InquiryData.VerIsoAnsi;

            ptrScsiInqryRsp->AencTrmiopRespDataFormat
                            = ptrCmdHlrGblVars->InquiryData.NormacaHisupRspDataFrmt;

            /* Compute the additional length field. SPC-4 Spec states
             * Additional Length is n-4 where n is offset of the last byte
             * of the data payload. Size of the payload is actually n+1.
             * NOTE: Subtract one from MaxPayloadBytes to convert to a
             * value of n then subtract 4 more bytes off to get Additional
             * Length value.
             */
            ptrScsiInqryRsp->AdditionalLength = maxPayloadBytes - 1 - SCSI_INQRY_HEADER_SIZE;

            /* Fields are expalined in details in .h file */
            ptrScsiInqryRsp->Sccs
                            = ptrCmdHlrGblVars->InquiryData.SccsAccTpgs3pcProtct;

            ptrScsiInqryRsp->MiscControl1
                            = ptrCmdHlrGblVars->InquiryData.EncservVsMultipAddr16;

            ptrScsiInqryRsp->MiscControl2
                            = ptrCmdHlrGblVars->InquiryData.Wbus16SyncCmdqueVs;

            /* Get the offset of our current position in the buffer buffer
             * for populating vendor and product ID data.
             */
            offset = sizeof(SCSI_MANUFACTURE_INQUIRY_PAGE);

            /* Copy data starting at Vendor Identifier and up through the product
             * revision register.
             */
            haliRegsAccessGetVendorId(&ptrDataIU[offset],
                                      sizeof(((SCSI3_InquiryRsp_t*)NULL)->VendorID));
            offset += sizeof(((SCSI3_InquiryRsp_t*)NULL)->VendorID);

            haliRegsAccessGetProductId(&ptrDataIU[offset],
                                       sizeof(((SCSI3_InquiryRsp_t*)NULL)->ProductID));
            offset += sizeof(((SCSI3_InquiryRsp_t*)NULL)->ProductID);

            haliRegsAccessGetProductRevLevel(&ptrDataIU[offset],
                                             sizeof(((SCSI3_InquiryRsp_t*)NULL)->ProductRev));
            offset += sizeof(((SCSI3_InquiryRsp_t*)NULL)->ProductRev);

            /* Add the LSI version number in the vendor specific area and populate
             * the FW version into the vendor specific. The chip ID is always 4
             * ASCII characters.
             */
            scsiCmdGetChipId( &ptrDataIU[offset] );
            offset += SCSI_CMD_HLR_CHIP_ID_LENGTH;

            /* Verify we have a valid pointer to the FW header, which we should
             * except when running a RAM image */
            if( ptrFwHeader != NULL )
            {
                /* Accessing flash directly so lock */
                haliFlashLock( HALI_FLASH_ACCESS_READ );

                /* Convert FW version into a version string */
                offset += sprintf( (char *)&ptrDataIU[offset],
                                   "%d.%d.%d.%d", ptrFwHeader->FWVersion.Struct.Major,
                                   ptrFwHeader->FWVersion.Struct.Minor,
                                   ptrFwHeader->FWVersion.Struct.Unit,
                                   ptrFwHeader->FWVersion.Struct.Dev);

                /* Release Lock */
                haliFlashUnlock( HALI_FLASH_ACCESS_READ );
            }

            /* Send data to the host */
            returnStatus = scsiCmdWriteData( ptrDataIU,
                                             PtrCmdData->SkipCount,
                                             szDataIUInBytes,
                                             PtrCmdData->PtrTransportData );

            /* Freeing the allocated Data IU */
            haliFreeDmaMemory(ptrDataIU);

        }
        else
        {
            /* Returning error on malloc failure. */
            returnStatus = SCSI_STATUS_CMD_FAILURE_WITHOUT_SENSE;
        }

    }

    return returnStatus;
}


/**
 * @Name:   scsiCmdHlrProcessWriteCmd()
 *
 * @Description:  This function processes a write cmd from host. It uses an
 *                allocated buffer to get the data transferred from the host
 *                through mechanism of sending XFR_RDY Frm, Data Frm Rcvd ISR
 *                and Event Block-Unblocking. Once the buffer is filled (in Data
 *                Frm Rcvd ISR), thread gets unblocked and data from the buffer
 *                is copied back to the Flash. Buffer is now free again to
 *                complete the the remaining data write requested by the SCSI
 *                cmd.
 *
 * @param PtrCmdData - Pointer to SCSI command data received from host that
 *                     contains the details of data write operation.
 *                     The Response field, which is used for composing the
 *                     command's response to the host, will be populated. If
 *                     the RetTypCmdStatus member is set to
 *                     SCSI_STATUS_CMD_SEND_RESPONSE/SENSE_DATA,
 *                     then other member of the response should also
 *                     contain valid data. If no data fields are set
 *                     then no action (no response to the host) is required.
 *
 * @retval SCSI_STATUS_CMD_SUCCESS
 * @retval SCSI_STATUS_CMD_NULL_PARAM
 * @retval SCSI_STATUS_CMD_SCSI_CDB_INVALID
 *
 * @note IMP - Mode based reset/activate can only be performed for valid
 *       firmware images. No reset is performed for manufacturing image
 *       download.
 *       This function has multiple returns.
 *
 *****************************************************************************/
SCSI_CMD_STATUS scsiCmdHlrProcessWriteCmd(PTR_SCSI_CMD_DATA PtrCmdData)
{
    static U32 lastInitId = 0;
    U32 bufferOffset;         /* Buffer offset in Flash */
    RW_BUFFER_ID bufferID;
    BOOL returnStatus = TRUE;
    U32 dataRemainingInBytes; /* Num of bytes of data left to be copied/sent */
    PTR_SCSI_GLOBAL_VARS ptrCmdHlrGblVars = scsiGetCmdHlrGlobalVarPtrMacro();
    PU8 ptrTemp; /* General-purpose byte ptr */
    BOOL arbitrationWon;
    SCSI_READ_WRITE_BUFFER_t *ptrScsiWriteBuf;

    if( PtrCmdData == NULL )
    {
        return SCSI_STATUS_CMD_NULL_PARAM;
    }
    ptrScsiWriteBuf = (SCSI_READ_WRITE_BUFFER_t *)PtrCmdData->CDB;
    if( ptrScsiWriteBuf == NULL )
    {
        return SCSI_STATUS_CMD_SCSI_CDB_INVALID;
    }

    /* Computing the buffer offset variable */
    bufferOffset    = SCSI_GET_24BIT_NUM(ptrScsiWriteBuf->BufferOffset);

    /* Computing the 'data remaining'/'size of total data to be received'
     * variable
     */
    dataRemainingInBytes = SCSI_GET_24BIT_NUM(ptrScsiWriteBuf->AllocationLength);

    /* Assigning the Buffer ID */
    bufferID = (RW_BUFFER_ID)ptrScsiWriteBuf->BufferID;

    // Check whether the Buffer ID access is disabled for the particular initiator.
    if( mpiCheckReadWriteAccessDisabled( PtrCmdData->InitiatorId,
                                         bufferID,
                                         RW_BUFFER_OP_WRITE ) )
    {
        PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_SCSI_CDB_INVALID;
        return SCSI_STATUS_CMD_SCSI_CDB_INVALID;
    }

    /* As per SPC spec, for Activate Deferred Microcode Mode (0xF):
     * - Deferred microcode (if any),that has been saved using mode
     *   0xD or 0xE shall be activated and no longer considered deferred
     * - The BUFFER ID field, the BUFFER OFFSET field, and PARAMETER
     *   LIST LENGTH field shall be ignored.
     * So, call microcode update handler directly for Mode 0xF.
     */
    if( ptrScsiWriteBuf->Mode ==
                   SCSI3_WRITE_BUFFER_MODE_ACTIVATE_DEFERRED_MICRO_CODE )
    {
        /* Perform post download operation */
        returnStatus =
                scsiCmdPostMicroCodeUpdateHandler(PtrCmdData,
                                                  ptrScsiWriteBuf->Mode,
                                                  bufferID,
                                                  TRUE);

        /* Reaching here means reset was not successful..
         * returnStatus should ideally be FALSE when this code gets
         * executed (by this time there should be a platform reset).
         */
        if( returnStatus == FALSE )
        {
            /* Setting unit attention response */
            PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey
                      = SK_ILLEGAL_REQUEST;
            PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq
                      = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_COMMAND_SEQUENCE_ERROR);
            PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific
                      = 0;
            PtrCmdData->Response.RetTypCmdStatus
                      = SCSI_STATUS_CMD_FAILURE_WITH_SENSE;
        }
        else
        {
            /* Saftey code in case there is no reset */
            PtrCmdData->Response.RetTypCmdStatus
                                  = SCSI_STATUS_CMD_SUCCESS;
        }

        return SCSI_STATUS_CMD_SUCCESS;
    }

    /* Check if a vendor specific mode was specified */
    if( ptrScsiWriteBuf->Mode == SCSI3_READ_WRITE_BUFFER_MODE_VENDOR_SPECIFIC )
    {
        switch( bufferID )
        {
            case RW_BUFFER_ID_SPECIAL_8_BIT_ACCESS:
            case RW_BUFFER_ID_SPECIAL_16_BIT_ACCESS:
            case RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS:
            case RW_BUFFER_ID_SPECIAL_FLASH_ACCESS:
            {
                /* Adjust offset and length to allow access to a larger address
                 * range. The Allocation Length for these requests is limited
                 * to 16 bits and the Buffer Offset is a full 32 bits.
                 */
                bufferOffset = (bufferOffset << 8) |
                               (dataRemainingInBytes >> 16);
                dataRemainingInBytes &= 0xFFFF;

                break;
            }
            case RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE:
            {
                /* Get Page Id */
                ptrTemp = (PU8)&(ptrScsiWriteBuf->BufferOffset);
                bufferOffset = ((U32)(*(ptrTemp + 0)) << 8) |
                               ((U32)(*(ptrTemp + 1)) << 0);

                /* Get Page Len */
                dataRemainingInBytes = ((U32)(*(ptrTemp + 2)) << 8) |
                                       ((U32)(*(ptrTemp + 3)) << 0);

                break;
            }
        }
    }

    /* Only Vendor Specific Mode is supported for buffer ID(s):
     * - RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE (0xE6)
     * - HAL Memory/Register Access Buffer ID(s) (0xC0 - 0xDF)
     */
    if( ( ( bufferID == RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE ) ||
            rwBufferIsRegisterMemoryAccessBufferId( bufferID ) ) &&
        ( ptrScsiWriteBuf->Mode != SCSI3_READ_WRITE_BUFFER_MODE_VENDOR_SPECIFIC ) )
    {
        /* Return Invalid CDB */
        PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_SCSI_CDB_INVALID;
    }
    /* Check if right length parameter is received.*/
    else if( dataRemainingInBytes == 0 )
    {
        /* Return Cmd success to the host */
        PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_SUCCESS;
    }
    else if( ptrCmdHlrGblVars->ScsiCmdCntrl.u.Bits.WriteBuffer == FALSE )
    {
        /* Return Cmd failure to the host */
        PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_FAILURE_WITHOUT_SENSE;
    }
    else
    {
        /* Receive data from the host: Supported Modes are 1,2,4,5,7,0xE,0xF.
         * Checking for modes: 1,2,4,5,7,0xE.
         * Code supports reset for mode 0x4 and 0xE-0xF. According to SPC, the
         * mode 0x4 download, shall involve single Write Buffer command. Code
         * provides additional check to make sure full firmware is downloaded
         * (in single CDB) before reset can take place. This check is valid
         * only for firmware image.
         */
        if( (ptrScsiWriteBuf->Mode ==
                       SCSI3_READ_WRITE_BUFFER_MODE_VENDOR_SPECIFIC)        ||
            (ptrScsiWriteBuf->Mode ==
                       SCSI3_READ_WRITE_BUFFER_MODE_DATA)                   ||
            (ptrScsiWriteBuf->Mode ==
                       SCSI3_WRITE_BUFFER_MODE_NO_OFFSET_NO_SAVE_ACTIVATE)  ||
            (ptrScsiWriteBuf->Mode ==
                       SCSI3_WRITE_BUFFER_MODE_NO_OFFSET_SAVE_OPT_ACTIVATE) ||
            (ptrScsiWriteBuf->Mode ==
                       SCSI3_WRITE_BUFFER_MODE_OFFSET_SAVE_OPT_ACTIVATE)    ||
            (ptrScsiWriteBuf->Mode ==
                       SCSI3_WRITE_BUFFER_MODE_OFFSET_SAVE_DEFER_ACTIVATE) )
        {
            if ( (bufferID == RW_BUFFER_ID_OEM_FIRMWARE_UPDATE)     ||
                 (bufferID == RW_BUFFER_ID_DIRECT_REGION_0)         ||
                 (bufferID == RW_BUFFER_ID_DIRECT_REGION_1)         ||
                 (bufferID == RW_BUFFER_ID_DIRECT_REGION_2)         ||
                 (bufferID == RW_BUFFER_ID_DIRECT_REGION_3)         ||
                 (bufferID == RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP) ||
                 (bufferID == RW_BUFFER_ID_LOGICAL_UNIT_DATA) )
            {
                /* If the buffer offset is zero then this new download will
                 * preempt the previous download, if any.
                 */
                if( bufferOffset == 0 )
                {
                    lastInitId = PtrCmdData->InitiatorId;
                }

                /* If the initiator address is the same of the initiator
                 * associated with the current download, then this download
                 * is allowed to proceed. */
                if( lastInitId == PtrCmdData->InitiatorId )
                {
                    arbitrationWon = TRUE;
                }
                else
                {
                    arbitrationWon = FALSE;
                }
            }
            else if( bufferID == RW_BUFFER_ID_SPECIAL_INBAND_UART )
            {
                arbitrationWon = TRUE;
                ptrCmdHlrGblVars->InBandCliInitiatorId = PtrCmdData->InitiatorId;
            }
            else
            {
                arbitrationWon = TRUE;
            }

            if( arbitrationWon )
            {
                /* To receive and write data to/from flash */
                PtrCmdData->Response.RetTypCmdStatus =
                       scsiCmdDownloadAndWriteDataToBuffer(PtrCmdData,
                                                           SCSI_MAX_RD_WRT_BUF_SIZE,
                                                           (U32)bufferID,
                                                           bufferOffset,
                                                           0,
                                                           dataRemainingInBytes);

                if( bufferID == RW_BUFFER_ID_SPECIAL_INBAND_UART )
                {
                    /*Invalidate the initiator id*/
                    ptrCmdHlrGblVars->InBandCliInitiatorId = HALI_MAX_IOC;
                }

                if( SCSI_IS_SUCCESS(PtrCmdData->Response.RetTypCmdStatus) )
                {
                    if( (bufferID != RW_BUFFER_ID_SPECIAL_INBAND_UART) &&
                        (bufferID != RW_BUFFER_ID_SM_API) )
                    {
                        /* Firmware needs to keep track of size of image downloaded for
                         * 'download and activate' type microcode download modes.
                         * F/W download may need more than one WRITE BUFFER CDB. But when
                         * buffer offset is zero, it reliably indicates beginning of the
                         * download. Hence reset the SzOfFwDownloaded here.
                         */
                        if( bufferOffset == 0 )
                        {
                            ptrCmdHlrGblVars->SzOfFwDownloaded = 0;
                        }

                        /* Increment size downloaded */
                        ptrCmdHlrGblVars->SzOfFwDownloaded += dataRemainingInBytes;

                    }
                    /* We need to check for download completion for download and activate
                     * microcode update modes
                     */

                    /* Check if image is being downloaded to a firmware region. For
                     * firmware regions this could be single/concatenated image. Mechanism
                     * for detecting download completion is different for concatenated images.
                     */
                    if( rwBufferIsFirmwareId( bufferID ) == TRUE )
                    {
                        /* Check for download completion */
                        if( rwBufferIsConcatDownloadComplete( bufferID,
                                                ptrCmdHlrGblVars->SzOfFwDownloaded ) == TRUE )
                        {
                            /* Concat image download complete. Call post processing handler */
                            scsiCmdPostMicroCodeUpdateHandler(PtrCmdData,
                                                              ptrScsiWriteBuf->Mode,
                                                              ptrScsiWriteBuf->BufferID,
                                                              TRUE);
                        }
                    }
                    else
                    {
                        /* Calling API to check for resetting the platform, based
                         * on the mode received. For non-firmware buffer IDs, the
                         * post microcode update handler gets called at the end of
                         * the SCSI write buffer.
                         */
                        scsiCmdPostMicroCodeUpdateHandler(PtrCmdData,
                                                          ptrScsiWriteBuf->Mode,
                                                          ptrScsiWriteBuf->BufferID,
                                                          TRUE);
                    }
                }
                else
                {
                    /* According to SPC4, if a write command loses arbitration,
                     * then:
                     *  - status code must be CHECK CONDITION status,
                     *  - sense key must be set to ILLEGAL REQUEST and
                     *  - the additional sense code set to COMMAND SEQUENCE ERROR.
                     */
                    if( PtrCmdData->Response.RetTypCmdStatus ==
                        SCSI_STATUS_CMD_FAILURE_WITH_SENSE )
                    {
                        PtrCmdData->Response.StatusCode = SCSI3_STS_CHECK_CONDITION;

                        PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey =
                                          SK_ILLEGAL_REQUEST;

                        PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq =
                              SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_COMMAND_SEQUENCE_ERROR);
                    }
                }
            }
            else
            {
                /* Arbitration lost. */
                PtrCmdData->Response.RetTypCmdStatus = SCSI_STATUS_CMD_FAILURE_WITH_SENSE;

                PtrCmdData->Response.StatusCode = SCSI3_STS_CHECK_CONDITION;

                PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey =
                                  SK_ILLEGAL_REQUEST;

                PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq =
                          SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_COMMAND_SEQUENCE_ERROR );
            }
        }
        /* For all other modes return INVALID CDB */
        else
        {
            /* Return Invalid CDB */
            PtrCmdData->Response.RetTypCmdStatus
                                      = SCSI_STATUS_CMD_SCSI_CDB_INVALID;
        }
    }

    return SCSI_STATUS_CMD_SUCCESS;
}


/**
 * @Name:   scsiCmdHlrProcessReadCmd()
 *
 * @Description: This function process read cmd from host. It uses an allocated
 *               buffer to get the data transferred from the flash.
 *
 * @param   PtrCmdData - Pointer to SCSI command data structure
 *
 * @return  SCSI_CMD_STATUS indicating success or failure of IO.
 *
 * @note Variable RdWrtData is used for maintaining the state of data xmsn.
 *       This function has multiple returns.
 *
 *****************************************************************************/
SCSI_CMD_STATUS scsiCmdHlrProcessReadCmd(PTR_SCSI_CMD_DATA PtrCmdData)
{
    U32 bufferOffset;        /* Buffer offest in Flash*/
    U32 dataRemainingInBytes;/* Num of bytes of data remaing to be cpd/sent */
    U32 dataOffset;          /* Offset of data in buffer */
    PU8 ptrDataSendBuf;      /* Pointer to the Read (Data Send) Buffer */
    U32 szOfDataSendBuf;     /* Size of the read (Data Send) buffer */
    U32 bufferSize;          /* Size of specified buffer ID for mode buffer desc (3)*/
    PU8 ptrTemp;             /* General-purpose byte ptr */
    U32 dataAvail;
    U8  bufferModeDesc[SCSI_READ_CMD_MODE_DESCR_BUF_LEN];
    RW_BUFFER_STATUS bufferStatus;
    RW_BUFFER_ID bufferID;
    PTR_SCSI_GLOBAL_VARS ptrCmdHlrGblVars = scsiGetCmdHlrGlobalVarPtrMacro();
    SCSI_CMD_STATUS returnStatus = SCSI_STATUS_CMD_SUCCESS;
    SCSI_READ_WRITE_BUFFER_t *ptrScsiRdBuf;

    if( PtrCmdData == NULL )
    {
        return SCSI_STATUS_CMD_NULL_PARAM;
    }
    ptrScsiRdBuf = (SCSI_READ_WRITE_BUFFER_t *)PtrCmdData->CDB;
    if( ptrScsiRdBuf == NULL )
    {
        return SCSI_STATUS_CMD_SCSI_CDB_INVALID;
    }

    /* Computing the buffer offset variable */
    bufferOffset = SCSI_GET_24BIT_NUM(ptrScsiRdBuf->BufferOffset);

    /* Computing the 'data remaining'/'size of total data to be sent'
     * variable
     */
    dataRemainingInBytes = SCSI_GET_24BIT_NUM(ptrScsiRdBuf->AllocationLength);

    /* Assigning the Buffer ID and making Data Offset variable = 0 */
    bufferID = (RW_BUFFER_ID)ptrScsiRdBuf->BufferID;
    dataOffset = 0;

    // Check whether the Buffer ID access is disabled for the particular initiator.
    if( mpiCheckReadWriteAccessDisabled( PtrCmdData->InitiatorId,
                                         bufferID,
                                         RW_BUFFER_OP_READ ) )
    {
        return SCSI_STATUS_CMD_SCSI_CDB_INVALID;
    }

    /* Check if a Vendor specific mode is specified */
    if( ptrScsiRdBuf->Mode == SCSI3_READ_WRITE_BUFFER_MODE_VENDOR_SPECIFIC )
    {
        switch( bufferID )
        {
            case RW_BUFFER_ID_SPECIAL_8_BIT_ACCESS:
            case RW_BUFFER_ID_SPECIAL_16_BIT_ACCESS:
            case RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS:
            case RW_BUFFER_ID_SPECIAL_FLASH_ACCESS:
            {
                /* Adjust offset and length to allow access to a larger address
                 * range.  The  Allocation Length for these requests is limited
                 * to 16 bits and the Buffer Offset is a full 32 bits.
                 */
                bufferOffset = (bufferOffset << 8) | (dataRemainingInBytes >> 16);
                dataRemainingInBytes &= 0xFFFF;

                break;
            }

           case RW_BUFFER_ID_SPECIAL_INBAND_UART:
                /* Determine data available for
                 * inband CLI method.
                 */
                if( inBandUartDataAvail( &dataAvail ) == TRUE )
                {
                    /* We will only transmit up to the amount of data available
                     * in the response buffer + header or the allocation length.
                     */
                    dataRemainingInBytes = MIN(dataRemainingInBytes,
                                               dataAvail +
                                               sizeof(RW_BUFFER_INBAND_READ_DATA_HEADER));
                }
                else
                {
                    /* Will return response success with no data if
                     * thread does not exist.
                     */
                    dataRemainingInBytes = 0;
                }
                break;
            case RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE:
            {
                /* Get Page ID and region id where the page is to be searched.
                 * This data shall be packed in 'bufferOffset' so as to plug
                 * into the generic design.
                 */
                ptrTemp = (PU8)&(ptrScsiRdBuf->BufferOffset);
                bufferOffset = ((U32)(*(ptrTemp + 0)) << 24) |
                               ((U32)(*(ptrTemp + 1)) << 16) |
                               ((U32)(*(ptrTemp + 4)) <<  8);

                /* Get the number of bytes to read */
                dataRemainingInBytes = ((U32)(*(ptrTemp + 2)) << 8) |
                                       ((U32)(*(ptrTemp + 3)) << 0);

                break;
            }
        }
    }

    /* Only Vendor Specific Mode is supported for buffer ID(s):
     * - RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE (0xE6)
     * - HAL Memory/Register Access Buffer ID(s) (0xC0 - 0xDF)
     */
    if( ( ( bufferID == RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE ) ||
           rwBufferIsRegisterMemoryAccessBufferId( bufferID ) ) &&
        ( ptrScsiRdBuf->Mode != SCSI3_READ_WRITE_BUFFER_MODE_VENDOR_SPECIFIC ) )
    {
        /* Return Invalid CDB */
        returnStatus = SCSI_STATUS_CMD_SCSI_CDB_INVALID;
    }
    /* Check if right length parameter is received */
    else if( dataRemainingInBytes == 0 )
    {
        /* Return Cmd success to the host */
        returnStatus = SCSI_STATUS_CMD_SUCCESS;
    }
    else if( ptrCmdHlrGblVars->ScsiCmdCntrl.u.Bits.ReadBuffer == FALSE )
    {
        /* Return Cmd failure to the host */
        returnStatus = SCSI_STATUS_CMD_FAILURE_WITHOUT_SENSE;
    }
    else if( (ptrScsiRdBuf->Mode == SCSI3_READ_WRITE_BUFFER_MODE_DESCRIPTOR) &&
             (dataRemainingInBytes >= SCSI_READ_CMD_MODE_DESCR_BUF_LEN) )
    {
        /* Get the size of the requested buffer ID */
        bufferSize = rwBufferGetSize( bufferID, RW_BUFFER_OP_READ );
        if( bufferSize != RW_BUFFER_INVALID_SIZE )
        {
            /* OFFSET BOUNDARY -> Multiples of 2^Code (e.g., 00h means
             * multiples of 1 byte or no offset restrictions, 01h means
             * multiples of 2 bytes or even offsets, 02h means multiples of 4
             * bytes)
             */
            bufferModeDesc[SCSI_BYTE_0] = 0;
            /* Following three bytes are for BUFFER CAPACITY:
             * BUFFER CAPACITY field indicates the maximum size in bytes of the
             * buffer specified by the BUFFER ID field.
             */
            bufferModeDesc[SCSI_BYTE_1] = bufferSize >> 16;
            bufferModeDesc[SCSI_BYTE_2] = bufferSize >> 8;
            bufferModeDesc[SCSI_BYTE_3] = bufferSize;

            /* Send data to host */
            returnStatus = scsiCmdWriteData( bufferModeDesc,
                                             PtrCmdData->SkipCount,
                                             SCSI_READ_CMD_MODE_DESCR_BUF_LEN,
                                             PtrCmdData->PtrTransportData );
        }
        else
        {
            /* Invalid buffer region size => invalid buffer region received in
             * CDB
             */
            returnStatus = SCSI_STATUS_CMD_SCSI_CDB_INVALID;
        }
    }
    else if( ( ptrScsiRdBuf->Mode == SCSI3_READ_WRITE_BUFFER_MODE_DATA ) ||
             ( ptrScsiRdBuf->Mode == SCSI3_READ_WRITE_BUFFER_MODE_VENDOR_SPECIFIC) )
    {
        /* Perform any validation and initialization required before starting
         * the buffer read.
         */
        bufferStatus = rwBufferReadValidate( bufferID,
                                             bufferOffset,
                                             dataRemainingInBytes );

        if( bufferStatus == RW_BUFFER_STS_SUCCESS )
        {
            bufferStatus = rwBufferReadStart( bufferID, RW_BUFFER_FLAGS_NONE );
        }
        if( bufferStatus != RW_BUFFER_STS_SUCCESS )
        {
            /* Return Invalid CDB to host */
            returnStatus = SCSI_STATUS_CMD_SCSI_CDB_INVALID;
        }

        /* Verify SAS address of incoming read buffer request for the
         * in-band cli buffer.  If the SAS address doesn't match the
         * stored address of the active initiator then return an
         * error.  Only do this if rwBuffer validation has been
         * successful up to this point.
         */
        if( (bufferID == RW_BUFFER_ID_SPECIAL_INBAND_UART)   &&
            (returnStatus == SCSI_STATUS_CMD_SUCCESS)        &&
            (inBandUartValidateAddress(PtrCmdData->InitiatorId) == FALSE) )
        {
            returnStatus = SCSI_STATUS_CMD_FAILURE_WITHOUT_SENSE;
        }

        /* Do read operation only if the buffer validation is success */
        if( returnStatus == SCSI_STATUS_CMD_SUCCESS )
        {
            /* Checking if the data remaining is less than the buffer size */
            if( dataRemainingInBytes <= SCSI_MAX_RD_WRT_BUF_SIZE )
            {
                /* Having counter for data 'remaining'/'to be sent'(initially) =
                 * SCSI requested data size as data requested size is less.
                 */
                szOfDataSendBuf = dataRemainingInBytes;
            }
            else
            {
                /* Having counter for data 'remaining'/'to be sent'(initially) =
                 * MAX memory size defined for read and write buffer.
                 */
                szOfDataSendBuf = SCSI_MAX_RD_WRT_BUF_SIZE;
            }

            /* Allocate buffer memory. */
            ptrDataSendBuf = (PU8) haliMallocDmaMemory( HALI_MEMORY_ID_IMEM, szOfDataSendBuf );
            haliAssert(ptrDataSendBuf != NULL, FAULT_HAL_MEMORY_ALLOC_FAILED);

            if( NULL != ptrDataSendBuf )
            {
                /* Checking if all the data is sent */
                while( dataRemainingInBytes )
                {
                    /* We are assuming succesfull data xmsn and adjusting SCSI
                     * requested data size with the size of buffer szOfDataSendBuf
                     * (in which data will be sent after reading from Flash)
                     */
                    if( dataRemainingInBytes > szOfDataSendBuf)
                    {
                        /* Adjusting the data remaining variable with the size of
                         * data sent buffer
                         */
                        dataRemainingInBytes -= szOfDataSendBuf;
                    }
                    else
                    {
                        /* Case of last set of data reception, so making: Size of
                         * data send buffer = size of data remaining and then,
                         * making data remaining variable = 0
                         */
                        szOfDataSendBuf = dataRemainingInBytes;
                        dataRemainingInBytes = 0;
                    }

                    bufferStatus = rwBufferRead( bufferID,
                                                 ptrDataSendBuf,
                                                 bufferOffset,
                                                 szOfDataSendBuf);

                    if( bufferStatus == RW_BUFFER_STS_SUCCESS )
                    {
                        /* Buffer read was successful so send the data to the host. */
                        returnStatus = scsiCmdWriteData( ptrDataSendBuf,
                                                         dataOffset,
                                                         szOfDataSendBuf,
                                                         PtrCmdData->PtrTransportData );

                        if( SCSI_IS_SUCCESS(returnStatus) )
                        {
                            /* Update the data offset with size of data sent */
                            dataOffset += szOfDataSendBuf;

                            /* Update the buffer offset with size of data sent */
                            bufferOffset += szOfDataSendBuf;

                            /* Set flag for send success. */
                            if( bufferID == RW_BUFFER_ID_SPECIAL_INBAND_UART )
                            {
                                inBandUartSetSendSuccess( TRUE );
                            }
                        }
                        else
                        {
                            /* If the send data fails then break from the loop */
                            break;
                        }
                    }
                    else
                    {
                        /* If the flash read fails then break from the loop */
                        returnStatus = SCSI_STATUS_DATA_FLASH_RD_ERR;
                        break;
                    }
                }

                /* Freeing the allocated memory */
                haliFreeDmaMemory(ptrDataSendBuf);

                /* Perform any clean up required after completing the buffer
                 * read.
                 */
                rwBufferReadEnd( bufferID, RW_BUFFER_FLAGS_NONE );

            }
            else
            {
                /* Returning error on malloc failure. */
                returnStatus = SCSI_STATUS_CMD_FAILURE_WITHOUT_SENSE;

                /* Perform any clean up required on malloc failure.  */
                rwBufferReadEnd( bufferID, RW_BUFFER_FLAGS_MALLOC_FAILED );
            }
        }
    }
    else
    {
        /* This is case where we don't support the mode */
        returnStatus = SCSI_STATUS_CMD_SCSI_CDB_INVALID;
    }

    return returnStatus;
}


/**
 * @Name:   scsiAddLogEvent()
 *
 * @Description:  Logs the SCSI command with the platform's logging module. This
 *                is useful for situations in which a problem arises, such as a
 *                flash write error, that may be evaluated later.
 *
 * @param PtrCmdData - Pointer to the Cmd Data containing CDB, Host identifier
 *                     LUN status, etc. received from Host.
 *
 * @retval SCSI_STATUS_CMD_SUCCESS
 * @retval SCSI_STATUS_CMD_NULL_PARAM
 *****************************************************************************/
SCSI_CMD_STATUS scsiAddLogEvent( PTR_SCSI_CMD_DATA PtrCmdData )
{
    SCSI_CMD_STATUS status = SCSI_STATUS_CMD_SUCCESS;
    HALI_LOG_ENTRY_CDB_SENSE logEntryCdb;

    if( PtrCmdData == NULL )
    {
        status = SCSI_STATUS_CMD_NULL_PARAM;
    }
    else if( haliLogCreateEntry( &logEntryCdb, HALI_LOG_ENTRY_QUAL_BRCM_LOG_ENTRY ) )
    {
        logEntryCdb.LogDataHeader.LogCode = HALI_LOG_CODE_CDB;
        logEntryCdb.LogDataHeader.Locale = HALI_LOG_LOCALE_RWBUFFER;
        logEntryCdb.LogDataHeader.ArgumentType = HALI_LOG_ARGS_CDB_SENSE;
        logEntryCdb.LogDataHeader.LogClass = HALI_LOG_CLASS_CRITICAL;
        logEntryCdb.SenseKey = PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey;
        logEntryCdb.ASC = BYTE_N( PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq, 1 );
        logEntryCdb.ASCQ = BYTE_N( PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq, 0 );
        logEntryCdb.InitiatorId = PtrCmdData->InitiatorId;

        memcpy( logEntryCdb.CDB, (PU8)(PtrCmdData->CDB), 16 );

        haliLogAddEntry( &logEntryCdb );
    }
    return status;
}
