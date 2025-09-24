/***************************************************************************
 *                                                                         *
 *  (c) 2016-2017 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  scsiTransport.c
 *          Title:  SCSI Command Handler transport functions
 *     Programmer:  Bradley Perry
 *  Creation Date:  March 28, 2016
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   ------------------------------------------------------
 *  07/14/17  BP    SCGCQ01395903: Added null parameter checks.
 *  05/17/16  KAM   SCGCQ01088830: Add SCSI IO response trace message
 *  05/11/16  KAM   SCGCQ00896527: Updates to support the MPI transport
 *  05/04/16  BP    SCGCQ01074057: Clarified SCSI status enumerations.
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT elements to SCSI.
 *  03/28/16  BP    Initial version
 *
 *  Description
 *  ------------
 *  Contains functions for accessing the initiator transport protocols
 *  for SCSI commands.
 */

#include "haliApi.h"
#include "scsiCmdHandler.h"
#include "scsiUnitAttention.h"
#include "scsiTransport.h"
#include "mpiMessaging.h"
#include "fwTraceDebug.h"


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
 *****************************************************************************/
SCSI_CMD_STATUS scsiCmdSendResponse( PTR_SCSI_CMD_RESPONSE PtrResponse,
                                     void *PtrTransportSpecificData )
{
    SCSI_CMD_STATUS status = SCSI_STATUS_CMD_SUCCESS;
    if( PtrResponse == NULL )
    {
        status = SCSI_STATUS_CMD_NULL_PARAM;
    }
    else
    {
        FW_TRACE4_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                        FW_TRACE_STR_SCSI_CMD_RESPONSE,
                        FW_TRACE_MASK_GENERAL,
                        PtrResponse->RetTypCmdStatus, PtrResponse->StatusCode,
                        PtrResponse->SenseDataPresent,
                        PtrResponse->RspOrSnsData.SenseData.Sensekey << 24 |
                        PtrResponse->RspOrSnsData.SenseData.AscAscq );

        /* If multiple transport protocols are in use, a switch statement may
         * be added here. */

        if ( mpiScsiIoSendResponse( PtrResponse, PtrTransportSpecificData ) == FALSE )
        {
            status = SCSI_STATUS_CMD_FAILURE_WITHOUT_SENSE;
        }
    }
    return status;
}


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
 *****************************************************************************/
SCSI_CMD_STATUS scsiCmdReadData( PU8 PtrBuffer,
                                 U32 Offset,
                                 U32 BufferNumBytes,
                                 void *PtrTransportSpecificData )
{
    /* If multiple transport protocols are in use, a switch statement may
     * be added here. */

    return mpiScsiIoXferData( HALI_PCIE_MEMMOVE_FLAGS_HOST_TO_IOC, PtrBuffer,
                              Offset, BufferNumBytes, PtrTransportSpecificData )
           ? SCSI_STATUS_CMD_SUCCESS : SCSI_STATUS_CMD_FAILURE_WITHOUT_SENSE;
}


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
 *****************************************************************************/
SCSI_CMD_STATUS scsiCmdWriteData( PU8 PtrBuffer,
                                  U32 Offset,
                                  U32 BufferNumBytes,
                                  void *PtrTransportSpecificData )
{
    /* If multiple transport protocols are in use, a switch statement may
     * be added here. */

    return mpiScsiIoXferData( HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST, PtrBuffer,
                              Offset, BufferNumBytes, PtrTransportSpecificData )
           ? SCSI_STATUS_CMD_SUCCESS : SCSI_STATUS_CMD_FAILURE_WITHOUT_SENSE;
}

