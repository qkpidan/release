/***************************************************************************
 *                                                                         *
 *  (c) 2016 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  scsiTransport.h
 *          Title:  SCSI Command Handler transport functions
 *     Programmer:  Bradley Perry
 *  Creation Date:  March 28, 2016
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   ------------------------------------------------------
 *  05/04/16  BP    SCGCQ01074057: Added status return to scsiCmdSendResponse().
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT elements to SCSI.
 *  03/28/16  BP    Initial version
 *
 *  Description
 *  ------------
 *  Contains functions for accessing the initiator transport protocols
 *  for SCSI commands.
 */

#ifndef _SCSI_TRANSPORT_H
#define _SCSI_TRANSPORT_H

/**
 * @Name: scsiCmdSendResponse()
 *
 * @Description: Handles the transport protocol's response to a SCSI command.
 *               PtrCmdData and its Response member must be populated prior to
 *               calling this function.
 *
 * @param PtrResponse - Contains response data to be sent to the initiator.
 * @param PtrTransportSpecificData - Pointer to transport-specific data provided
 *               by the transport to the SCSI command handler. It provides
 *               context information that the transport layer may use to identify
 *               the SCSI command and ITQ nexus relating to the operation.
 *
 * @return SCSI_CMD_STATUS describes the success/fail of the operation.
 *
 *****************************************************************************/
SCSI_CMD_STATUS scsiCmdSendResponse( PTR_SCSI_CMD_RESPONSE PtrResponse,
                                     void *PtrTransportSpecificData );


/**
 * @Name: scsiCmdReadData()
 *
 * @Description: Callback function definition for reading from the transport
 *               protocol layer. The transport's data is copied into the
 *               provided buffer.
 *
 * @param PtrBuffer - Pointer to an allocated buffer in which to store data.
 * @param Offset - Specifies where in the transport's data to begin the read.
 *                 This is typically zero unless the function is called as a
 *                 series of data transfers.
 * @param BufferNumBytes - The number of bytes to transfer to the buffer.
 * @param PtrTransportSpecificData - Pointer to transport-specific data provided
 *               by the transport to the SCSI command handler. It provides
 *               context information that the transport layer may use to identify
 *               the SCSI command and ITQ nexus relating to the operation.
 *
 * @return SCSI_CMD_STATUS describes the success/fail of the operation.
 *
 *****************************************************************************/
SCSI_CMD_STATUS scsiCmdReadData( PU8 PtrBuffer,
                                 U32 Offset,
                                 U32 BufferNumBytes,
                                 void *PtrTransportSpecificData );


/**
 * @Name: scsiCmdWriteData()
 *
 * @Description: Callback function definition for writing to the transport
 *               protocol layer. Data is transferred from the provided buffer to
 *               the transport layer.
 *
 * @param PtrBuffer - A buffer of data to be written to the transport layer.
 * @param Offset - Specifies where in the transport's data to begin the write.
 *                 This is typically zero unless the function is called as a
 *                 series of data transfers.
 * @param BufferNumBytes - The number of bytes to transfer to/from the buffer.
 * @param PtrTransportSpecificData - Pointer to transport-specific data provided
 *               by the transport to the SCSI command handler. It provides
 *               context information that the transport layer may use to identify
 *               the SCSI command and ITQ nexus relating to the operation.
 *
 * @return SCSI_CMD_STATUS describes the success/fail of the operation.
 *
 *****************************************************************************/
SCSI_CMD_STATUS scsiCmdWriteData( PU8 PtrBuffer,
                                  U32 Offset,
                                  U32 BufferNumBytes,
                                  void *PtrTransportSpecificData );

#endif

