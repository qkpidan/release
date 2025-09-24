/***************************************************************************
 *                                                                         *
 *  (c) 2009-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name: oemReadWriteBuffer.h
 *          Title: OEM Specific Read Write Buffer ID Handling
 *     Programmer: Tim Johnson
 *  Creation Date: Feb 19, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  09/11/24  SYI       DCSG01794387: Added ScsiWriteReadSmApiF1
 *  10/23/23  VPK       DCSG01549181: Added LogicalTraceDecodeF0 in
 *                      RW_BUFFER_ID_CONFIG.
 *  06/23/22  GH        DCSG01238608: Added oemRwGetPexRegAccess()
 *  05/17/21  ASV       DCSG00954233: CSET of DCSG00411863: Add RW_BUFFER_ID_CONFIG
 *                      to read from XML.
 *  06/23/16  JM        SCGCQ01040942: Support to remove extra trace messages
 *                      during firmware update.
 *  08/11/14  AVT       SCGCQ00738758: Copyright header updated.
 *  12/18/11  KP        Added oemRwBufferProcessConcatHeader interface function
 *  09/14/11  DJG       Added conditional code to rwBufferWrite() to check
 *                      the OemFamily and FwFamily values in the firmware
 *                      header against the boot loader at the time of the
 *                      write buffer operation. This can be enabled by
 *                      defining RWBUFFER_ENABLE_HDRCHECKS.
 *  02/11/10  VCP       Add APIs to support OEM opcodes for Command buffer Id.
 *  02/19/09  TJ        Initial version.
 *
 *
 * Description
 * ------------
 * This source file and the corresponding header file provide a common
 * interface for all OEM related read and write buffer operations.
 *
 * These functions can be used for implementing any OEM specific buffer ID(s).
 * They're separated from the standard buffer ID  handling functions to help
 * facilitate easier integration and merging between SDK releases.
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _OEMREADWRITEBUFFER_H
#define _OEMREADWRITEBUFFER_H



/** @addtogroup oemReadWriteBuffer Generic OEM Read Write Buffer Interface
 *  @{ */

/*
 * Set the preprocessor variable below to enable checking the OemFamily and
 * FwFamily fields in the firmware header during the writebuffer operation for
 * a firmware update.
 */
#define  RWBUFFER_ENABLE_HDRCHECKS  0

/**
 * RW buffer access configuration page
 */
#define RW_BUFFER_ID_CONFIG_PAGE 0xEE30
/**
 * RW buffer ID read/write permission flags
 */
#define RW_BUFF_ID_PERM_READ_MASK     (1 << 0)
#define RW_BUFF_ID_PERM_WRITE_MASK    (1 << 1)

typedef struct RW_BUFFER_ID_CONFIG
{
    U32 FlashAccessID80: 2;
    U32 FlashAccessID81: 2;
    U32 FlashAccessID82: 2;
    U32 FlashAccessID83: 2;
    U32 FlashAccessID84: 2;
    U32 FlashAccessID85: 2;
    U32 FlashAccessID86: 2;
    U32 FlashAccessID87: 2;
    U32 FlashAccessID88: 2;
    U32 FlashAccessID89: 2;
    U32 FlashAccessID8A: 2;
    U32 FlashAccessID8B: 2;
    U32 FlashAccessID8C: 2;
    U32 FlashAccessID8D: 2;
    U32 FlashAccessID8E: 2;
    U32 FlashAccessID8F: 2;

    U8 Access32BitIDC2:     2;
    U8 InbandUartC4:        2;
    U8 PlatformOperationE9: 2;
    U8 ReservedHalMem1:     2;

    U16 LogicalFwBackupE2:    2;
    U16 LogicalLogIDE5:       2;
    U16 LogicalRWCFGPageE6:   2;
    U16 LogicalTraceE7:       2;
    U16 LogicalLogDecodeEA:   2;
    U16 LogicalTraceDecodeF0: 2;
    U16 ScsiWriteReadSmApiF1: 2;
    U16 ReservedHal1:         2;

    U8 FwUpdate00:         2;
    U8 LogicalFwUpgradeEB: 2;
    U8 LogicalUnitDataEF:  2;
    U8 ReservedInternal:   2;

} RW_BUFFER_ID_CONFIG, *PTR_RW_BUFFER_ID_CONFIG;

/**
 * @Name:   oemRwBufferInit()
 *
 * @Description: This function handles any OEM specific initialization needs.
 *
 *****************************************************************************/
void oemRwBufferInit( void );


/**
 * @Name: oemRwBufferIdConfigRead()
 *
 * @Description: This API reads configuration parameters from SCSI RW Buffer ID
 *               Config Page and initializes the SCSI RW Buffer ID access.
 *
 * @retval #TRUE  Config page for SCSI RW Buffer ID read successfully.
 * @retval #FALSE Config page for SCSI RW Buffer ID not read successfully.
 *
 ***************************************************************************/
BOOL oemRwBufferIdConfigRead( void );


/**
 * @Name:   oemRwBufferWriteValidate()
 *
 * @Description: This function handles any OEM parameter validation required
 *             before a write buffer operation.
 *
 * @param - BufferId - Buffer ID about to be written.
 * @param - Offset - The starting buffer offset.
 * @param - Size - The size of the buffer operation.
 *
 * @return - status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS oemRwBufferWriteValidate( RW_BUFFER_ID BufferId,
                                           U32 Offset,
                                           U32 Size );

/**
 * @Name:   oemRwBufferReadValidate()
 *
 * @Description: This function handles any OEM parameter validation required
 *             before a read buffer operation.
 *
 * @param - BufferId - Buffer ID about to be read.
 * @param - Offset - The starting buffer offset.
 * @param - Size - The size of the buffer operation.
 *
 * @return - status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS oemRwBufferReadValidate( RW_BUFFER_ID BufferId,
                                          U32 Offset,
                                          U32 Size );

/**
 * @Name:   oemRwBufferWriteStart()
 *
 * @Description: This function handles write buffer initialization for OEM
 *             specific buffer ID(s).
 *
 * @param - BufferId - Buffer ID about to be written.
 * @param - Flags - Describes the type of initialization needed.
 *                  See RW_BUFFER_FLAGS defines.
 *
 * @return - status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS oemRwBufferWriteStart( RW_BUFFER_ID BufferId,
                                        U8 Flags );

/**
 * @Name:   oemRwBufferReadStart()
 *
 * @Description: This function handles read buffer initialization for OEM
 *             specific buffer ID(s).
 *
 * @param - BufferId - Buffer ID about to be read.
 * @param - Flags - Describes the type of initialization needed.
 *                  See RW_BUFFER_FLAGS defines.
 *
 * @return - status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS oemRwBufferReadStart( RW_BUFFER_ID BufferId,
                                       U8 Flags );

/**
 * @Name:   oemRwBufferWrite()
 *
 * @Description: This function handles write buffer operations for OEM
 *             specific buffer ID(s).
 *
 * @param - BufferId - Buffer ID to write
 * @param - PtrDstData - Location of the data to write
 * @param - Offset - Offset within the buffer to start writing to
 * @param - Size - Amount of data in bytes to write
 *
 * @return - status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS oemRwBufferWrite( RW_BUFFER_ID BufferId,
                                   void *PtrDstData,
                                   U32 Offset,
                                   U32 Size );

/**
 * @Name:   oemRwBufferRead()
 *
 * @Description: This function handles read buffer operations for OEM specific
 *             buffer ID(s).
 *
 * @param - BufferId - Buffer ID to read
 * @param - PtrDstData - Location to place the data being read
 * @param - Offset - Offset within the buffer to start reading from
 * @param - Size - Amount of data in bytes to read
 *
 * @return - status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS oemRwBufferRead( RW_BUFFER_ID BufferId,
                                  void *PtrDstData,
                                  U32 Offset,
                                  U32 Size );

/**
 * @Name:   oemRwBufferWriteEnd()
 *
 * @Description: This function handles any write buffer post-processing for OEM
 *             specific buffer ID(s).
 *
 * @param - BufferId - Buffer ID that was just written.
 * @param - Flags - Describes the type of post-processing needed.
 *                  See RW_BUFFER_FLAGS defines.
 *
 * @return - status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS oemRwBufferWriteEnd( RW_BUFFER_ID BufferId,
                                      U8 Flags );

/**
 * @Name:   oemRwBufferReadEnd()
 *
 * @Description: This function handles any read buffer post-processing for OEM
 *             specific buffer ID(s).
 *
 * @param - BufferId - Buffer ID that was just read.
 * @param - Flags - Describes the type of post-processing needed.
 *                  See RW_BUFFER_FLAGS defines.
 *
 * @return - status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS oemRwBufferReadEnd( RW_BUFFER_ID BufferId,
                                     U8 Flags );

/**
 * @Name:   oemRwBufferGetSize()
 *
 * @Description: This function returns the maximum size of the specified OEM
 *             buffer ID.
 *
 * @param - BufferId - Buffer ID to request the size of.
 *
 * @return - Size of the requested buffer in bytes, if the buffer is unknown or
 *         not available then an invalid size is returned.
 *
 *****************************************************************************/
U32 oemRwBufferGetSize( RW_BUFFER_ID BufferId );

/**
 * @Name:   oemRwBufferCommandWrite()
 *
 * @Description: This function handles write buffer operations
 *             for Command Buffer Id concerning to OEM opcodes.
 *
 * @param - PtrSrcData - Location of the data to write
 * @param - OpCode - Command operation type
 * @param - Size - Amount of payload data in bytes.
 *
 * @retval - status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS oemRwBufferCommandWrite( void *PtrSrcData, U32 OpCode, U32 Size );

/**
 * @Name:   oemRwBufferCommandReadGetSize()
 *
 * @Description: This function gives data size for OEM opcodes
 *             concerning to command buffer Id.
 *
 * @param - OpCode - Command operation type
 * @param - PtrDataSize - Amount of data in bytes to read is
 *        returned in this pointer
 *
 * @retval - status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS oemRwBufferCommandReadGetSize( U32 OpCode,
                                         PU32 PtrDataSize );

/**
 * @Name:   oemRwBufferCommandRead()
 *
 * @Description: This function handles read buffer operations
 *             for command buffer Id concerning to OEM opcodes.
 *
 * @param - PtrDstData - Location to place the data being read
 * @param - OpCode - Command operation type
 * @param - Size - Amount of data in bytes to read
 *
 * @return - status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS oemRwBufferCommandRead(  PU8 PtrDstData, U32 OpCode, U32 Size );


/**
 * @Name:   oemRwBufferProcessConcatHeader()
 *
 * @Description: Process concatenated header. Validate fields and return child buffer ID
 *               This function has been specifically written to facilitate download of
 *               a concatenated image that contains an OEM specific image.
 *               OEM needs to validate the header and qualify the image as valid
 *               OEM image. As a return value, a child buffer ID should be returned
 *               using which download needs to be done. If the image is not proper
 *               then RW_BUFFER_ID_INVALID should be returned.
 *               OEM can set PtrWriteHeaderFlag in case the header should get written
 *               to flash as well.
 *
 * @param - PtrChainedHeader     Pointer to chained header that needs to be processed.
 * @param - PtrWriteHeaderFlag   Flag that indicates whether header should be written
 *                               to flash. This value is output from this function.
 *                               In case header is getting written to flash, then
 *                               signature check could be done while writing header
 *                               to flash in child buffer ID write handler.
 *                               In case header is not getting written
 *                               to flash, signature check should happen here.
 *
 * @retval RW_BUFFER_ID - Child buffer ID using which the data should be downloaded.
 *                        In case header is not proper, then RW_BUFFER_ID_INVALID
 *                        should be returned.
 *
 *****************************************************************************/
RW_BUFFER_ID oemRwBufferProcessConcatHeader( PTR_CHAINED_HEADER PtrChainedHeader,
                                             PU8 PtrWriteHeaderFlag);


/**
 * @Name:   oemRwGetPexRegAccess()
 *
 * @Description: This function allows read/write access to certain PEX registers
 *               for external tools
 *
 * @param - AxiAddress - address to check for read/write access
 *
 * @return - status of the buffer operation.
 *          RW_BUFFER_STS_SUCCESS: read/write access allowed
 *          RW_BUFFER_STS_USE_DEFAULT: default to SDK behavior
 *
 *****************************************************************************/
RW_BUFFER_STATUS oemRwGetPexRegAccess( U32 AxiAddress );


/** @} */
#endif

