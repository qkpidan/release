/***************************************************************************
 *                                                                         *
 *  (c) 2016-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  scsiPlatform.h
 *          Title:  SCSI Command Handler platform functions
 *     Programmer:  Bradley Perry
 *  Creation Date:  March 28, 2016
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  11/16/19  SAN  PEXSW-1516: Update SCSI chip ID string
 *  07/14/17  BP   SCGCQ01395903: Added return status to several headers.
 *  04/08/16  BP   SCGCQ01060050: Moved platform-specific code to
 *                 scsiCmdHandler.h.
 *  03/31/16  BP   SCGCQ01046333: Renamed SSPT defines to SCSI.
 *  03/28/16  BP   Initial version adapted from Cub code
 *
 *  Description
 *  ------------
 *  Contains SCSI functions for platform-specific access and information.
 *
 *-----------------------------------------------------------------------------
 */


#ifndef _SCSI_PLATFORM_H
#define _SCSI_PLATFORM_H

/** CHIP ID */
#define SCSI_CMD_HLR_CHIP_ID                "SW4-"
/** CHIP ID string length */
#define SCSI_CMD_HLR_CHIP_ID_LENGTH         (0x04)


/**
 * @Name:   scsiCmdCfgPagesInit()
 *
 * @Description:  This function will update the Inquiry and VPD Pages variables
 *                from config page. If the page is not present then deafult
 *                values will be assigned.
 *
 * @param  PtrCmdHlrGblVars - Ptr to cmd handler global variable to be populated.
 *
 * @return SCSI_CMD_STATUS
 *
 * @note This function has multiple returns.
 *****************************************************************************/
SCSI_CMD_STATUS scsiCmdCfgPagesInit( PTR_SCSI_GLOBAL_VARS PtrCmdHlrGblVars );

/**
 * @Name: scsiCmdGetChipId()
 *
 * @Description: Writes the four-byte Chip ID to the provided buffer.
 *               This ASCII designation is used in the vendor-specific
 *               area when responding to inquiry commands.
 *
 * @param PtrChipId Allocated buffer in which to write the four-byte Chip ID.
 *
 * @return void
 *****************************************************************************/
void scsiCmdGetChipId( PU8 PtrChipId );


/**
 * @Name: scsiGetClockMs()
 *
 * @Description: Return the current value of a system clock in milliseconds.
 *
 * @return The current value of the running clock in milliseconds
 *
 *****************************************************************************/
U64 scsiGetClockMs( void );


/**
 * @Name: scsiSetClockMs()
 *
 * @Description: Set the current value of a system clock in milliseconds.
 *
 * @param Milliseconds - The value of the system clock expressed as the number
 *                       of milliseconds
 *
 * @return void
 *****************************************************************************/
void scsiSetClockMs( U64 Milliseconds );


/**
 * @Name: scsiPostCmdProcess()
 *
 * @Description: Performs any platform-specific processing following
 *               completion of a SCSI command.
 *
 * @param ResponseStatus - Status code to completed command.
 *
 * @return void
 *****************************************************************************/
void scsiPostCmdProcess( SCSI_CMD_STATUS ResponseStatus );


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
BOOL scsiCmdPostMicroCodeUpdateHandler( PTR_SCSI_CMD_DATA PtrCmdData,
                                        U8 WriteBufMode,
                                        U8 BufferID,
                                        BOOL SendStatus );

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
 *                 3. It intenally allocates buffer of size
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
 *                                    SzOfTotalDataToDownload)is written to the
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
SCSI_CMD_STATUS scsiCmdDownloadAndWriteDataToBuffer(PTR_SCSI_CMD_DATA PtrCmdData,
                                                    U32  SzOfPartialDataFetchBuf,
                                                    U32  BufferID,
                                                    U32  BufferOffset,
                                                    U32  DataOffset,
                                                    U32  SzOfTotalDataToDownload);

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
                                             U32  AllocationLength );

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
                                          U32 AllocationLength );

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
SCSI_CMD_STATUS scsiCmdHlrProcessWriteCmd( PTR_SCSI_CMD_DATA PtrCmdData );

/**
 * @Name:   scsiCmdHlrProcessReadCmd()
 *
 * @Description:  This function process write cmd from host. It uses a allocated
 *                buffer to get the data transferred from the host through
 *                mechanism of sending XFR_RDY Frm, Data Frm Rcvd ISR and Event
 *                Block-Unblock ing. Once the buffer is filled (in Data Frm Rcvd
 *                ISR), thread gets unblocked and data from the buffer is copied
 *                back to the Flash. Buffer is now free again to complete the
 *                remaining data write requested by the SCSI cmd.
 *
 * @param   PtrCmdData - Pointer to SCSI command data structure
 *
 * @return  SCSI_CMD_STATUS indicating success or failure of IO.
 *
 * @note Variable RdWrtData is used for maintaining the state of data xmsn.
 *       This function has multiple returns.
 *
 *****************************************************************************/
SCSI_CMD_STATUS scsiCmdHlrProcessReadCmd(PTR_SCSI_CMD_DATA PtrCmdData);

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
SCSI_CMD_STATUS scsiAddLogEvent( PTR_SCSI_CMD_DATA PtrCmdData );

#endif

