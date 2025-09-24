/***************************************************************************
 *                                                                         *
 *  (c) 2009-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name: oemReadWriteBuffer.c
 *          Title: OEM Specific Read Write Buffer ID Handling
 *     Programmer: Tim Johnson
 *  Creation Date: Feb 19, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  09/11/24  SYI   DCSG01794387: Added ScsiWriteReadSmApiF1 access check
 *  10/23/23  VPK   DCSG01549181: Modified oemRwBufferReadValidate to support
 *                  RW_BUFFER_ID_LOGICAL_TRACE_DECODE.
 *  09/22/22  SR    DSCG01312312: Added configuration update for any register access
 *                  bypass settings via the secure library.
 *  06/23/22  GH    DCSG01238608: Allow R/W access to certain PEX registers
 *                  for external tools
 *  06/03/22  AD    DCSG01216889: SDK behavior for buffer ID 0xC2 is made as
 *                                default behavior for OEM
 *  09/20/21  JA    DCSG00947751: Add buffer ID 0xEF to buffer ID read validate
 *  09/07/21  SS    DCSG00999439: CSET of DCSG00979394: Add buffer ID C4, E7, EA, EF to
 *                  Buffer ID R/W Validate
 *  09/17/21  DC    DCSG01030998: Push PLATFORM_OPERATIONS validation to
 *                                platform specific oemRwBufferWriteValidate().
 *  05/17/21  ASV   DCSG00954233: CSET of DCSG00321638: Added Buffer ID for Unit Data
 *  05/17/21  ASV   DCSG00954233: CSET of DCSG00411863: Read RW buffer ID config from XML
 *  05/17/21  ASV   DCSG00954233: CSET of DCSG00369426: Correct TSSDK oemRwBufferWriteEnd
 *                  logic for FW download.
 *  02/17/21  KB    DCSG00903495: Return success until OEM specifically
 *                  implements post processing of buffer IDs.
 *  07/13/20  VP    DCSG00283545: Add placeholder for read buffer validation
 *  06/10/20  KB    DCSG00235892: Added support to download the OEM specific
 *                  images to flash.
 *  05/19/20  VP    DCSG00226160: Update write buffer start function with
 *                  supported list of buffer IDs
 *  05/13/20  VP    DCSG00216922: Update write buffer validate function with
 *                  supported buffer ids for OEM operations
 *  06/23/16  JM    SCGCQ01040942: Support to remove extra trace messages
 *                  during firmware update.
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT include to SCSI.
 *  03/28/16  BP    SCGCQ01046330: Rearranged include order for SSPT.
 *  03/28/16  BP    Initial version for Dragon seeded from Cub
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

#include "haliApi.h"
#include "scsiCmdHandler.h"
#include "readWriteBuffer.h"
#include "oemReadWriteBuffer.h"
#include "seciApi.h"

RW_BUFFER_ID_CONFIG gReadWriteBufferIDConfig;

/**
 * @Name:   oemRwBufferInit()
 *
 * @Description: This function handles any OEM specific initialization needs.
 *
 *****************************************************************************/
void oemRwBufferInit( void )
{
    /* Populating in-memory buffer configuration structure with contents of 0xEE30
     * config page.This will be used to validate the access permissions for Read/write
     * buffer operations.
     */
    oemRwBufferIdConfigRead();

    /* Read any register access bypass settings defined via the secure library
     */
    seciRwAddressTableBypassConfigRead();
}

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
BOOL oemRwBufferIdConfigRead( void )
{
    HALI_CFG_STATUS status;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};

    /* Reading in SCSI RW Buffer ID config page into a global
     * structure
     */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;

    status = haliCfgReadBuffered(HALI_CFG_ANY_REGION,
                                 RW_BUFFER_ID_CONFIG_PAGE,
                                 offsetRdFlag,
                                 (PU8)&gReadWriteBufferIDConfig,
                                 sizeof(RW_BUFFER_ID_CONFIG),
                                 NULL);

    /* Read the config page */
    return ( status == HALI_CFG_SUCCESS );
}

/**
 * @Name:   oemBufferOemWriteValidate()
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
                                           U32 Size )
{
    RW_BUFFER_STATUS status = RW_BUFFER_STS_INVALID_ID;

    /*
     * OEM specific write buffer ID validation can be added here. If no OEM
     * specific ID(s) are supported, return an invalid buffer ID status.
     */

    switch( BufferId )
    {
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE:
            if (gReadWriteBufferIDConfig.LogicalFwUpgradeEB & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_SPECIAL_INBAND_UART:
            if (gReadWriteBufferIDConfig.InbandUartC4 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_SM_API:
            if (gReadWriteBufferIDConfig.ScsiWriteReadSmApiF1 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_OEM_FIRMWARE_UPDATE:
            if (gReadWriteBufferIDConfig.FwUpdate00 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP:
            if (gReadWriteBufferIDConfig.LogicalFwBackupE2 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_0:
            if (gReadWriteBufferIDConfig.FlashAccessID80 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_1:
            if (gReadWriteBufferIDConfig.FlashAccessID81 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_2:
            if (gReadWriteBufferIDConfig.FlashAccessID82 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_3:
            if (gReadWriteBufferIDConfig.FlashAccessID83 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_4:
            if (gReadWriteBufferIDConfig.FlashAccessID84 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_5:
            if (gReadWriteBufferIDConfig.FlashAccessID85 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_6:
            if (gReadWriteBufferIDConfig.FlashAccessID86 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_7:
            if (gReadWriteBufferIDConfig.FlashAccessID87 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_8:
            if (gReadWriteBufferIDConfig.FlashAccessID88 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_9:
            if (gReadWriteBufferIDConfig.FlashAccessID89 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_A:
            if (gReadWriteBufferIDConfig.FlashAccessID8A & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_B:
            if (gReadWriteBufferIDConfig.FlashAccessID8B & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_C:
            if (gReadWriteBufferIDConfig.FlashAccessID8C & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_D:
            if (gReadWriteBufferIDConfig.FlashAccessID8D & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_E:
            if (gReadWriteBufferIDConfig.FlashAccessID8E & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_F:
            if (gReadWriteBufferIDConfig.FlashAccessID8F & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE:
            if (gReadWriteBufferIDConfig.LogicalRWCFGPageE6 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_LOG:
            if (gReadWriteBufferIDConfig.LogicalLogIDE5 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;

        case RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS:
            /*
             * OEMs can return one of the below status values
             * to override 32-bit write access request
             * in the base SDK.
             *
             * RW_BUFFER_STS_INVALID_ID:
             *     Override SDK to block access
             * RW_BUFFER_STS_USE_DEFAULT:
             *     Default to SDK behavior
             * RW_BUFFER_STS_SUCCESS:
             *     Override SDK to allow access as long as the address is
             *     a valid memory address as determined by the base SDK
             */
            if (gReadWriteBufferIDConfig.Access32BitIDC2 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = oemRwGetPexRegAccess(Offset);
            }
            break;

        case RW_BUFFER_ID_PLATFORM_OPERATIONS:
            if (gReadWriteBufferIDConfig.PlatformOperationE9 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;

        case RW_BUFFER_ID_LOGICAL_UNIT_DATA:
            if (gReadWriteBufferIDConfig.LogicalUnitDataEF & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;

        default:
        {
            break;
        }
    }

    return( status );
}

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
                                          U32 Size )
{
    RW_BUFFER_STATUS status = RW_BUFFER_STS_INVALID_ID;

    /*
     * OEM specific read buffer ID validation can be added here. If no OEM
     * specific ID(s) are supported, return an invalid buffer ID status.
     */

    switch( BufferId )
    {
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE:
            if (gReadWriteBufferIDConfig.LogicalFwUpgradeEB & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_SPECIAL_INBAND_UART:
            if (gReadWriteBufferIDConfig.InbandUartC4 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_SM_API:
            if (gReadWriteBufferIDConfig.ScsiWriteReadSmApiF1 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_OEM_FIRMWARE_UPDATE:
            if (gReadWriteBufferIDConfig.FwUpdate00 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP:
            if (gReadWriteBufferIDConfig.LogicalFwBackupE2 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_0:
            if (gReadWriteBufferIDConfig.FlashAccessID80 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_1:
            if (gReadWriteBufferIDConfig.FlashAccessID81 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_2:
            if (gReadWriteBufferIDConfig.FlashAccessID82 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_3:
            if (gReadWriteBufferIDConfig.FlashAccessID83 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_4:
            if (gReadWriteBufferIDConfig.FlashAccessID84 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_5:
            if (gReadWriteBufferIDConfig.FlashAccessID85 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_6:
            if (gReadWriteBufferIDConfig.FlashAccessID86 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_7:
            if (gReadWriteBufferIDConfig.FlashAccessID87 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_8:
            if (gReadWriteBufferIDConfig.FlashAccessID88 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_9:
            if (gReadWriteBufferIDConfig.FlashAccessID89 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_A:
            if (gReadWriteBufferIDConfig.FlashAccessID8A & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_B:
            if (gReadWriteBufferIDConfig.FlashAccessID8B & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_C:
            if (gReadWriteBufferIDConfig.FlashAccessID8C & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_D:
            if (gReadWriteBufferIDConfig.FlashAccessID8D & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_E:
            if (gReadWriteBufferIDConfig.FlashAccessID8E & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_F:
            if (gReadWriteBufferIDConfig.FlashAccessID8F & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE:
            if (gReadWriteBufferIDConfig.LogicalRWCFGPageE6 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_LOG:
            if (gReadWriteBufferIDConfig.LogicalLogIDE5 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS:
            /*
             * OEMs can return one of the below status values
             * to override 32-bit read access request
             * in the base SDK.
             *
             * RW_BUFFER_STS_INVALID_ID:
             *     Override SDK to block access
             * RW_BUFFER_STS_USE_DEFAULT:
             *     Default to SDK behavior
             * RW_BUFFER_STS_SUCCESS:
             *     Override SDK to allow access as long as the address is
             *     a valid memory address as determined by the base SDK
             */
            if (gReadWriteBufferIDConfig.Access32BitIDC2 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = oemRwGetPexRegAccess(Offset);
            }
            break;

        case RW_BUFFER_ID_PLATFORM_OPERATIONS:
            if (gReadWriteBufferIDConfig.PlatformOperationE9 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_TRACE:
            if (gReadWriteBufferIDConfig.LogicalTraceE7 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_LOG_DECODE:
            if (gReadWriteBufferIDConfig.LogicalLogDecodeEA & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_TRACE_DECODE:
            if (gReadWriteBufferIDConfig.LogicalTraceDecodeF0 & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_UNIT_DATA:
            if (gReadWriteBufferIDConfig.LogicalUnitDataEF & RW_BUFF_ID_PERM_READ_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;

        default:
        {
            break;
        }
    }

    return( status );
}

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
                                               U8 Flags )
{
   RW_BUFFER_STATUS status = RW_BUFFER_STS_INVALID_ID;

    /*
     * OEM specific write buffer ID handling can be added here. If no OEM
     * specific ID(s) are supported, return an invalid buffer ID status.
     */

    switch( BufferId )
    {
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE:
            if (gReadWriteBufferIDConfig.LogicalFwUpgradeEB & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_SPECIAL_INBAND_UART:
            if (gReadWriteBufferIDConfig.InbandUartC4 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_SM_API:
            if (gReadWriteBufferIDConfig.ScsiWriteReadSmApiF1 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_OEM_FIRMWARE_UPDATE:
            if (gReadWriteBufferIDConfig.FwUpdate00 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP:
            if (gReadWriteBufferIDConfig.LogicalFwBackupE2 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_0:
            if (gReadWriteBufferIDConfig.FlashAccessID80 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_1:
            if (gReadWriteBufferIDConfig.FlashAccessID81 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_2:
            if (gReadWriteBufferIDConfig.FlashAccessID82 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_3:
            if (gReadWriteBufferIDConfig.FlashAccessID83 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_4:
            if (gReadWriteBufferIDConfig.FlashAccessID84 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_5:
            if (gReadWriteBufferIDConfig.FlashAccessID85 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_6:
            if (gReadWriteBufferIDConfig.FlashAccessID86 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_7:
            if (gReadWriteBufferIDConfig.FlashAccessID87 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_8:
            if (gReadWriteBufferIDConfig.FlashAccessID88 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_9:
            if (gReadWriteBufferIDConfig.FlashAccessID89 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_A:
            if (gReadWriteBufferIDConfig.FlashAccessID8A & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_B:
            if (gReadWriteBufferIDConfig.FlashAccessID8B & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_C:
            if (gReadWriteBufferIDConfig.FlashAccessID8C & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_D:
            if (gReadWriteBufferIDConfig.FlashAccessID8D & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_E:
            if (gReadWriteBufferIDConfig.FlashAccessID8E & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_F:
            if (gReadWriteBufferIDConfig.FlashAccessID8F & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE:
            if (gReadWriteBufferIDConfig.LogicalRWCFGPageE6 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_LOG:
            if (gReadWriteBufferIDConfig.LogicalLogIDE5 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS:
            /*
             * OEMs can return one of the below status values
             * to override 32-bit write access request
             * in the base SDK.
             *
             * RW_BUFFER_STS_INVALID_ID:
             *     Override SDK to block access
             * RW_BUFFER_STS_USE_DEFAULT:
             *     Default to SDK behavior
             * RW_BUFFER_STS_SUCCESS:
             *     Override SDK to allow access as long as the address is
             *     a valid memory address as determined by the base SDK
             */
            if (gReadWriteBufferIDConfig.Access32BitIDC2 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_USE_DEFAULT;
            }
            break;

        default:
        {
            break;
        }
    }

    return( status );
}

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
                                              U8 Flags )
{
    RW_BUFFER_STATUS status = RW_BUFFER_STS_SUCCESS;

    /*
     * OEM specific read buffer ID handling can be added here. If no OEM
     * specific ID(s) are supported, return an invalid buffer ID status.
     */

    switch( BufferId )
    {
        default:
        {
            status = RW_BUFFER_STS_INVALID_ID;
            break;
        }
    }

    return( status );
}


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
                                   void         *PtrDstData,
                                   U32          Offset,
                                   U32          Size )
{
   RW_BUFFER_STATUS status = RW_BUFFER_STS_SUCCESS;

    /*
     * OEM specific write buffer ID handling can be added here. If no OEM
     * specific ID(s) are supported, return an invalid buffer ID status.
     */

    switch( BufferId )
    {
        default:
        {
            status = RW_BUFFER_STS_INVALID_ID;
        }
    }

    return( status );
}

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
                                  void         *PtrDstData,
                                  U32          Offset,
                                  U32          Size )
{
    RW_BUFFER_STATUS status = RW_BUFFER_STS_SUCCESS;
    /*
     * OEM specific read buffer ID handling can be added here. If no OEM
     * specific ID(s) are supported, return an invalid buffer ID status.
     */
    switch( BufferId )
    {
        default:
        {
            status = RW_BUFFER_STS_INVALID_ID;
        }
    }
    return status;
}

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
                                      U8 Flags )
{
  RW_BUFFER_STATUS status = RW_BUFFER_STS_INVALID_ID;

    /*
     * OEM specific write buffer ID handling can be added here. If no OEM
     * specific ID(s) are supported, return an invalid buffer ID status.
     */

    switch( BufferId )
    {
        // Make sure FW flash doesn't get overwritten to STS_INVALID
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE:
            if (gReadWriteBufferIDConfig.LogicalFwUpgradeEB & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_SPECIAL_INBAND_UART:
            if (gReadWriteBufferIDConfig.InbandUartC4 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_SM_API:
            if (gReadWriteBufferIDConfig.ScsiWriteReadSmApiF1 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_OEM_FIRMWARE_UPDATE:
            if (gReadWriteBufferIDConfig.FwUpdate00 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_FIRMWARE_BACKUP:
            if (gReadWriteBufferIDConfig.LogicalFwBackupE2 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_0:
            if (gReadWriteBufferIDConfig.FlashAccessID80 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_1:
            if (gReadWriteBufferIDConfig.FlashAccessID81 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_2:
            if (gReadWriteBufferIDConfig.FlashAccessID82 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_3:
            if (gReadWriteBufferIDConfig.FlashAccessID83 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_4:
            if (gReadWriteBufferIDConfig.FlashAccessID84 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_5:
            if (gReadWriteBufferIDConfig.FlashAccessID85 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_6:
            if (gReadWriteBufferIDConfig.FlashAccessID86 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_7:
            if (gReadWriteBufferIDConfig.FlashAccessID87 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_8:
            if (gReadWriteBufferIDConfig.FlashAccessID88 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_9:
            if (gReadWriteBufferIDConfig.FlashAccessID89 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_A:
            if (gReadWriteBufferIDConfig.FlashAccessID8A & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_B:
            if (gReadWriteBufferIDConfig.FlashAccessID8B & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_C:
            if (gReadWriteBufferIDConfig.FlashAccessID8C & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_D:
            if (gReadWriteBufferIDConfig.FlashAccessID8D & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_E:
            if (gReadWriteBufferIDConfig.FlashAccessID8E & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_DIRECT_REGION_F:
            if (gReadWriteBufferIDConfig.FlashAccessID8F & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_RW_CFG_PAGE:
            if (gReadWriteBufferIDConfig.LogicalRWCFGPageE6 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_LOGICAL_LOG:
            if (gReadWriteBufferIDConfig.LogicalLogIDE5 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            break;
        case RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS:
            /*
             * OEMs can return one of the below status values
             * to override 32-bit write access request
             * in the base SDK.
             *
             * RW_BUFFER_STS_INVALID_ID:
             *     Override SDK to block access
             * RW_BUFFER_STS_USE_DEFAULT:
             *     Default to SDK behavior
             * RW_BUFFER_STS_SUCCESS:
             *     Override SDK to allow access as long as the address is
             *     a valid memory address as determined by the base SDK
             */
            if (gReadWriteBufferIDConfig.Access32BitIDC2 & RW_BUFF_ID_PERM_WRITE_MASK)
            {
                status = RW_BUFFER_STS_USE_DEFAULT;
            }
            break;
        default:
        {
            break;
        }
    }

    return( status );
}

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
                                     U8 Flags )
{
    RW_BUFFER_STATUS status = RW_BUFFER_STS_SUCCESS;

    /*
     * OEM specific read buffer ID handling can be added here. If no OEM
     * specific ID(s) are supported, return an invalid buffer ID status.
     */

    switch( BufferId )
    {
        default:
        {
            status = RW_BUFFER_STS_INVALID_ID;
            break;
        }
    }

    return( status );
}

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
U32 oemRwBufferGetSize( RW_BUFFER_ID BufferId )
{
    U32 buffSz;
    /*
     * OEM specific read buffer ID handling can be added here. If no OEM
     * specific ID(s) are supported, return a buffer size of zero.
     */
    switch( BufferId )
    {
        default:
        {
            buffSz = RW_BUFFER_INVALID_SIZE;
            break;
        }
    }

    return buffSz;
}

/**
 * @Name:   oemRwBufferCommandWrite()
 *
 * @Description: This function handles write buffer operations
 *             for Command Buffer Id pertaining to OEM opcodes.
 *
 * @param - PtrSrcData - Location of the data to write
 * @param - OpCode - Command operation type
 * @param - Size - Amount of payload data in bytes.
 *
 * @retval - status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS oemRwBufferCommandWrite( void *PtrSrcData, U32 OpCode, U32 Size )
{
    RW_BUFFER_STATUS status = RW_BUFFER_STS_SUCCESS;

    /*
     * OEM specific Write buffer ID handling for opcodes pertaining to command buffer Id
     * can be added here. If no OEM specific opcodes are supported,
     * return an invalid buffer ID status.
     */

    switch( OpCode )
    {
        default:
        {
            status = RW_BUFFER_STS_INVALID_ID;
            break;
        }
    }

    return( status );
}

/**
 * @Name:   oemRwBufferCommandRead()
 *
 * @Description: This function handles read buffer operations
 *             for command buffer Id pertaining to OEM opcodes.
 *
 * @param - PtrDstData - Location to place the data being read
 * @param - OpCode - Command operation type
 * @param - Size - Amount of data in bytes to read
 *
 * @return - status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS oemRwBufferCommandRead( PU8 PtrDstData,
                                         U32 OpCode,
                                         U32 Size )
{
    RW_BUFFER_STATUS status = RW_BUFFER_STS_SUCCESS;
    /*
     * OEM specific Read buffer ID handling for opcodes pertaining to command buffer Id
     * can be added here. If no OEM specific opcodes are supported,
     * return an invalid buffer ID status.
     */

    switch( OpCode )
    {
        default:
        {
            status = RW_BUFFER_STS_INVALID_ID;
            break;
        }
    }
    return( status );
}

/**
 * @Name:   oemRwBufferCommandReadGetSize()
 *
 * @Description: This function gives data size for OEM opcodes
 *             pertaining to command buffer Id.
 *
 * @param - OpCode - Command operation type
 * @param - PtrDataSize - Amount of data in bytes to read is
 *        returned in this pointer
 *
 * @retval - status of the buffer operation.
 *
 *****************************************************************************/
RW_BUFFER_STATUS oemRwBufferCommandReadGetSize( U32 OpCode,
                                                PU32 PtrDataSize )
{
    RW_BUFFER_STATUS status = RW_BUFFER_STS_SUCCESS;
    /*
     * OEM specific Read buffer ID handling for opcodes pertaining to command buffer Id
     * can be added here. If no OEM specific opcodes are supported,
     * return an invalid buffer ID status.
     */

    switch( OpCode )
    {
        default:
        {
            status = RW_BUFFER_STS_INVALID_ID;
            break;
        }
    }

    return( status );

}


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
                                             PU8 PtrWriteHeaderFlag)
{
    RW_BUFFER_ID childBufferId;

    /*
     * OEM specific processing of concatenated header is performed here.
     *
     * Validate header and return buffer ID.
     * An example would be, OEM has implemented a buffer ID OEM_ID_SEEPROM for downloading
     * custom SEEPROM data on OEM board. A concatenated image file is downloaded that
     * contains Firmware + MFG data + OEM SEEPROM data. At the time of download,
     * Firmware and MFG header would get processed inside rwBufferConcatImageWriteHandler
     * and since SDK isnt aware of OEM SEEPROM binary, SDK will call this function to
     * validate this header. This function would validate the SEEPROM header and if it
     * is found OK, then return OEM_ID_SEEPROM. SDK would perform write buffer operation
     * using OEM_ID_SEEPROM buffer ID.
     * Note that HeaderType flag should be set to RW_BUFFER_HEADER_TYPE_OEM in the concatented
     * header to qualify the image to be an OEM image.
     *
     * If no OEM specific images are implemented, RW_BUFFER_ID_INVALID should be
     * returned.
     *
     * By default, we allow all OEM specific images to be written to flash
     * If OEM wants to validate their signature or header, they can change here.
     */
    childBufferId       = RW_BUFFER_ID_LOGICAL_FIRMWARE_UPGRADE;
    *PtrWriteHeaderFlag = 1;

    return( childBufferId );
}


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
RW_BUFFER_STATUS oemRwGetPexRegAccess( U32 AxiAddress )
{
	// Address should be within PEX port space
	if ((AxiAddress >= PMG_BASE_REGS_PEX) &&
		(AxiAddress < (PMG_BASE_REGS_PEX + (PMG_MAX_PORT * PMG_PORT_REGS_SIZE))))
	{
		// Per port
		switch (AxiAddress & 0xFFF)
		{
			case 0x3F0: // "perf"
			case 0x768:
			case 0x3E0:
			case 0xF30:
			case 0xBF4: // error counters
			case 0xBC4:
			case 0xFAC:
			case 0xFB0:
			case 0x070: // error status
			case 0xFB8:
			case 0xFC4:
				return RW_BUFFER_STS_SUCCESS;
			default:
				break;
		}

		// Port 0 in each station
		switch (AxiAddress & 0xFFFF)
		{
			case 0xBB0: // "ltssm"
			case 0x254: // error counters
				return RW_BUFFER_STS_SUCCESS;
			default:
				break;
		}
	}

	// Not supported, default to SDK behavior
	return RW_BUFFER_STS_USE_DEFAULT;
}


