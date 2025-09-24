/***************************************************************************
 *                                                                         *
 *  (c) 2015-2020 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  mpiConfig.c
 *          Title:  MPI Configuration Page
 *  Creation Date:  6 November 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date       Who       Description
 *  --------   ---   -----------------------------------------------------
 *  09/03/24   VPK   DCSG01744004: Added code to give MPI2_IOCSTATUS_CONFIG_INVALID_PAGE
 *                                 response for SAS pages in mpiMsgHandlerConfig if the
 *                                 MPI management access control configuration is set to
 *                                 MPI_MGMT_ACCESS_CONFIG_NO_FUNCTIONALITY
 *  04/25/20   JA    DCSG00118336: Read both MFG and USD for MPI default read request
 *  12/10/19   VP    PEXSW-1546: Updated SASaddr customization to OR 3-bits
 *  04/01/19   PS    PEXSW-1017: Fix Coverity CID 22339- Explicit null dereferenced
 *  03/11/19   HS    PEXSW-975: Resolves Coverity:22401, 22407, 22419, 22415,
 *                   22410,22403, 22418, 22411, 22402
 *  01/21/19   VP    PEXSW-813: Added mpiDeriveSasAddr() to customize the
 *                   SAS address for up to 15 SES device handles.
 *  09/17/18   PU    PEXSW-376:Corrected Flags Type Shift in three locations
 *  02/14/18   KAM   SCGCQ01593588: Fix in mpiConfigFindCurrentPage() to
 *                   correctly return a pointer to the page.
 *  12/11/17   BP    SCGCQ01521381: Changed mpiConfig() parameters.
 *  08/09/17   BP    SCGCQ01040984: Updated calls to fwFault().
 *  07/07/17   BP    SCGCQ01389541: Corrected page header inconsistency.
 *  06/21/17   BP    SCGCQ01289013: Corrected config page reads and writes.
 *  03/09/17   SAN   SCGCQ01261251: Change HALI_NUM_IOCS_MAX -> HALI_MAX_IOC
 *  03/06/17   BP    SCGCQ01290826: Corrected MPI page read for NVMe and
 *                   default reads. Added NULL func pointer protection.
 *  12/09/16   BP    SCGCQ01213755: Replaced SAS_ADDRESS struct with U64.
 *  11/07/16   BP    SCGCQ01092266: Moved default SAS address to
 *                   oemPlatformCallback.c
 *  06/07/16   KAM   SCGCQ01110325: Clean up SAS address and ELI handling
 *  05/11/16   BP    SCGCQ01040143: Cleaned up config page retrieval.
 *  04/19/16   BP    SCGCQ01051249: Cleaned up Doxygen tags.
 *  11/06/15   JTC   SCGCQ00897913: Initial version for Dragon
 *
 * Description
 * ------------
 *  This file contains the code to properly initialize the MPI Config Page
 *  structures and connect it to the rest of the firmware.
 *
 *-------------------------------------------------------------------------
 */
#include "haliApi.h"
/* This file is defined by hardware so we cannot allow the compiler to pack
 * the structures, specifically U64, to an 8 byte boundary. */
#pragma pack(4)
#include "mpi2.h"
#include "mpi2_ioc.h"
#include "mpi2_cnfg.h"
#include "iopiConfig.h"
#include "mpiIocLogInfo.h"
#pragma pack()
#include "mpiConfig.h"
#include "mpiMessaging.h"
#include "fwTraceDebug.h"

extern MPI_CFG_PAGE_ROUTER_TABLE gMpiConfigPageRouterTable;
MPI_CFG_INFO    gMpiCfgInfo;

/* MPI CONFIGURATION PAGES - MEMORY LAYOUT AND READ/WRITE PROCEDURES
 *
 *   Each MPI cfg page is stored in NVRAM (flash memory) starting with its HAL
 *   visible header (HALI_CFG_PAGE_VISIBLE_HEADER) followed by the entire page,
 *   which includes the page's header. When pages are retrieved from NVRAM
 *   using mpiConfigReadHALIPage(), the HAL visible header is automatically
 *   skipped unless MPI2_CONFIG_ACTION_PAGE_HEADER is specified.
 *
 *   "Current" MPI cfg pages are stored in RAM. There is no HAL header, but the
 *   page is stored in its entirety, including the page's header.
 *
 *   When a page is requested over MPI, the entire page is read from memory
 *   (RAM or flash), but the page's header is disregarded and dynamically
 *   generated and sent as part of the mpiConfigReadXfer() call.
 *
 *   When a page is updated using MPI, the page's header is disregarded by
 *   mpiConfigWriteXfer() and is dynamically generated and stored in memory.
 *   This ensures that the page's header in memory cannot be corrupted by a
 *   page write/update.
 */


/**
 * @Name: mpiDeriveSasAddr()
 *
 * @Description: This function customizes the SAS Address for the IOC instance
 *
 * @param IocNum The IOC to return the SAS Address for
 * @param PtrSasAddr Location to store the SAS Address
 *
 * @note 1) PtrSasAddr is not checked for NULL.  It must be a valid pointer.
 *       2) PtrSasAddr Must be in BIG ENDIAN format.
 *       3) SAS Address customization is to be done only for SES target devices
 *          and it must not be modified for that of the PCIe switch.
 */
void mpiDeriveSasAddr(U32 IocNum, PU64 PtrSasAddr)
{
    haliAssert(IocNum < HALI_MAX_IOC, FAULT_CODE_BUG);

    /* Use reserved lowermost 3 bits of Big Endian MSB to formulate
     * a unique SAS address for the SES device*/
    PtrSasAddr->Field.Low &= (U32)0xF8FFFFFF;
    PtrSasAddr->Field.Low |= (IocNum << 24);
}


/**
 * @Name: mpiGetSasAddr()
 *
 * @Description: This function returns the SAS Address of a specific DevHandle.
 *
 * @param DevH The DevHandle to return the SAS Address for
 * @param IocNum The IOC to return the SAS Address for
 * @param PtrSasAddr Location to store the SAS Address
 *
 * @note PtrSasAddr is not checked for NULL.  It must be a valid pointer.
 */
void mpiGetSasAddr(PLI_DEV_HANDLE DevH, U32 IocNum, PU64 PtrSasAddr)
{
    U64 sasAddr;

    haliAssert(PtrSasAddr != NULL, FAULT_CODE_BUG);

    /* The return value of this call isn't used because sasAddr is still
     * populated with a good default value if the page retrieval fails */
    (void)oemGetSasAddressPage( &sasAddr, sizeof(sasAddr) );

    /* Check for the SCSI target dev handle */
    if ( DevH == MPI_SES_DEV_HANDLE )
    {
        PtrSasAddr->Field.High = SWAP_BYTES_IN_U32(sasAddr.Field.High);
        PtrSasAddr->Field.Low = SWAP_BYTES_IN_U32((sasAddr.Field.Low));

        /*
         * Derive the SCSI target SAS address by OR'ing IocNum
         * in the reserved 3 bits
         */
        mpiDeriveSasAddr(IocNum, PtrSasAddr);
    }
    else
    {
        /* The address of the switch itself */
        PtrSasAddr->Field.High = SWAP_BYTES_IN_U32(sasAddr.Field.High);
        PtrSasAddr->Field.Low = SWAP_BYTES_IN_U32(sasAddr.Field.Low);
    }
}

/**
 * @Name: mpiConfigValidateRequest()
 *
 * @Description: This function validates the MPI Config Page Request.
 *
 * @param IocNum Function which posted the request to the IOC.
 * @param Action The MPI Configuration Page Action of the request
 * @param PageAddress Page address of the page to access.
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 *
 * @retval MPI_CFG_STATUS_INVALID_ACTION - Invalid Action parameter
 * @retval MPI_CFG_STATUS_CANT_COMMIT - Flash not present to commit data
 * @retval MPI_CFG_STATUS_INVALID_TYPE - Page type is not supported
 * @retval MPI_CFG_STATUS_INVALID_PAGE - Invalid page parameter
 */
MPI_CFG_STATUS mpiConfigValidateRequest( U32 IocNum, U32 Action, U32 PageAddress, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry )
{
    MPI_CFG_STATUS status = MPI_CFG_STATUS_SUCCESS;
    U8      attribute = PtrPageRouterEntry->PageAttribs;
    U32     maxInstance;

    /*
     * All combinations of Action vs PageAttribute are legal except for the
     * following combinations.
     * ACTION    is what is requested in the Config Page request.
     * ATTRIBUTE is that which is allowed for the Config Page.
     *
     *                                            Action
     *                -----------------------------------------------------------------------
     *                | Page    | Read      | Read      | Write     | Read  | Write | Page
     *  Attribute     | Header  | Default   | Current   | Current   | NVRAM | NVRAM | Default
     *  --------------|----------------------------------------------------------------------
     *  READ_ONLY     | Yes     | NO        | Yes       | NO        | NO    | NO    | NO
     *  CHANGEABLE    | Yes     | Yes       | Yes       | Yes       | NO    | NO    | Yes
     *  PERSISTENT    | Yes     | Yes       | Yes       | Yes       | Yes   | Yes   | Yes
     */
    if (    (Action == MPI2_CONFIG_ACTION_PAGE_WRITE_CURRENT && attribute == MPI2_CONFIG_PAGEATTR_READ_ONLY)
        ||  (Action == MPI2_CONFIG_ACTION_PAGE_READ_NVRAM    && attribute == MPI2_CONFIG_PAGEATTR_READ_ONLY)
        ||  (Action == MPI2_CONFIG_ACTION_PAGE_READ_NVRAM    && attribute == MPI2_CONFIG_PAGEATTR_CHANGEABLE)
        ||  (Action == MPI2_CONFIG_ACTION_PAGE_WRITE_NVRAM   && attribute == MPI2_CONFIG_PAGEATTR_READ_ONLY)
        ||  (Action == MPI2_CONFIG_ACTION_PAGE_WRITE_NVRAM   && attribute == MPI2_CONFIG_PAGEATTR_CHANGEABLE)
        ||  (Action == MPI2_CONFIG_ACTION_PAGE_DEFAULT       && attribute == MPI2_CONFIG_PAGEATTR_READ_ONLY) )
    {
        status = MPI_CFG_STATUS_INVALID_ACTION;
    }

    /* CFGI had a check here to return an error for IocNum!=0 and Action=Write.  Only IocNum 0
     * was allowed to write.  Not true in this product.  There is no IocNum specific page
     * right now either.  Add here if it ever becomes a requirement. */

    /*
     * If the request is for NVRAM, then prevent it if NVRAM is not present.
     */
    if (    (Action == MPI2_CONFIG_ACTION_PAGE_READ_NVRAM)
        ||  (Action == MPI2_CONFIG_ACTION_PAGE_WRITE_NVRAM) )
    {
        if ( gMpiCfgInfo.Flags.Bits.FlashInUse == FALSE )
        {
            status = (Action == MPI2_CONFIG_ACTION_PAGE_READ_NVRAM ? MPI_CFG_STATUS_INVALID_ACTION : MPI_CFG_STATUS_CANT_COMMIT);
        }
    }

    /* Determine the max instance being requested */
    switch (PtrPageRouterEntry->PageType)
    {
        /* The MPI Driver Mapping page isn't available in this product.  Should never get here. */
        case MPI2_CONFIG_EXTPAGETYPE_DRIVER_MAPPING:
        {
            haliAssert(0, FAULT_CODE_BUG);
            status = MPI_CFG_STATUS_INVALID_TYPE;
            break;
        }
        /* The MPI Ethernet page isn't available in this product.  Should never get here. */
        case MPI2_CONFIG_EXTPAGETYPE_ETHERNET:
        {
            haliAssert(0, FAULT_CODE_BUG);
            status = MPI_CFG_STATUS_INVALID_TYPE;
            break;
        }
        default:
        {
            /* Generically we just mask off the form and assume instance number is lower bits */
            maxInstance = PageAddress & ~MPI2_SAS_PHY_PGAD_FORM_MASK;
            /* If the request is for a page with multiple instances, check the PageAddress */
            if (    PtrPageRouterEntry->PageOwnerHelperFlags & MPI_CFG_CONFIG_PAGE_INSTANCE_PER_NUMI
                    /* The PageAddress is zero based!!!!! */
                &&  maxInstance >= PtrPageRouterEntry->NumInstances )
            {
                status = MPI_CFG_STATUS_INVALID_PAGE;
            }
            break;
        }
    }

    /* If the request is for a page that is dependent on IOCNum, check it */
    if ( PtrPageRouterEntry->PageOwnerHelperFlags & MPI_CFG_CONFIG_PAGE_INSTANCE_PER_IOC)
    {
        if ( IocNum > (haliMpiGetNumIocs()-1) )
        {
            status = MPI_CFG_STATUS_INVALID_PAGE;
        }
    }

    return( status );
}

/**
 * @Name: mpiConfigGetRequestedLength()
 *
 * @Description: This function obtains the length of the page from the request.
 *
 * @param PtrMsg Pointer to the message containing the request.
 *
 * @return The length of the page in bytes.
 */
U32 mpiConfigGetRequestedLength( PTR_MSG_IOC PtrMsg )
{
    U32 retVal;

    if ( (PtrMsg->Config.Header.PageType & MPI2_CONFIG_PAGETYPE_MASK) < MPI2_CONFIG_PAGETYPE_EXTENDED )
    {
        retVal = PtrMsg->Config.Header.PageLength * sizeof(U32);
    }
    else
    {
        retVal = PtrMsg->Config.ExtPageLength * sizeof(U32);
    }
    return retVal;
}

/**
 * @Name: mpiBuildConfigPageHeader()
 *
 * @Description: This function is used to construct the header for a page.
 *
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 * @param PageType The MPI Page Type of the page to build the header.
 * @param PtrHeader Optional location to save the header built
 *
 * @return The size of the page's header in bytes.
 */
U32 mpiBuildConfigPageHeader( PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U8 PageType, PTR_MPI2_CONFIG_EXT_PAGE_HEADER_UNION PtrHeader )
{
    U32 headerSize;

    /*
     * Build the Header from the values in the Config Page Routing Table.
     */
    if ( PageType < MPI2_CONFIG_PAGETYPE_EXTENDED )
    {
        headerSize = sizeof(MPI2_CONFIG_PAGE_HEADER);

        if ( PtrHeader != NULL )
        {
            PtrHeader->Struct.PageType      = PtrPageRouterEntry->PageType | PtrPageRouterEntry->PageAttribs;
            PtrHeader->Struct.PageNumber    = PtrPageRouterEntry->PageNum;
            PtrHeader->Struct.PageVersion   = PtrPageRouterEntry->PageVersion;
            PtrHeader->Struct.PageLength    = PtrPageRouterEntry->PageSize;
        }
    }
    else
    {
        headerSize = sizeof(MPI2_CONFIG_EXTENDED_PAGE_HEADER);

        if ( PtrHeader != NULL )
        {
            PtrHeader->Ext.PageType     = MPI2_CONFIG_PAGETYPE_EXTENDED | PtrPageRouterEntry->PageAttribs;
            PtrHeader->Ext.PageNumber   = PtrPageRouterEntry->PageNum;
            PtrHeader->Ext.Reserved1    = 0;
            PtrHeader->Ext.PageVersion  = PtrPageRouterEntry->PageVersion;
            PtrHeader->Ext.ExtPageType  = PtrPageRouterEntry->PageType;
            PtrHeader->Ext.Reserved2    = 0;
            /* Driver Mapping pages are not supported.  Code for this page's length would go here. */
            PtrHeader->Ext.ExtPageLength = PtrPageRouterEntry->PageSize;
        }
    }

    return ( headerSize );
}

/**
 * @Name: mpiConfigHelper()
 * @Description: This function is called by all routines when a helper
 *               action might be requested by the user's routing structure.  If
 *               the helper flags in the router indicate that HelperAction is
 *               associated with this config page then it will call the helper
 *               function.
 *
 * @param PtrMsg pointer to the original message that started the config request
 * @param IocNum Ioc requesting this action
 * @param PtrPageRouterEntry The router entry associated with the request.
 * @param HelperAction The current helper action requested.
 *
 * @return MPI_CFG_STATUS_SUCCESS The helper function was successfully executed
 *         or there was no helper to execute.
 * @return MPI_CFG_STATUS_FAILURE The helper function failed and has an error
 *         reply to return.
 */
MPI_CFG_STATUS mpiConfigHelper( PTR_MSG_IOC PtrMsg, U32 IocNum, MPI_CFG_PAGE_ROUTER_ENTRY * PtrPageRouterEntry, U32 HelperAction )
{
    U16 iocStatus = MPI2_IOCSTATUS_SUCCESS;
    MPI_CFG_STATUS status = MPI_CFG_STATUS_SUCCESS;

    /* Does this Config Page have a Helper Function for the requested HelperAction */
    if ( (PtrPageRouterEntry->PageOwnerHelperFlags & HelperAction) == HelperAction )
    {
        /* Call the helper... */
        if  ( PtrPageRouterEntry->PtrHelperFunction != NULL )
        {
            iocStatus = ((MPI_CFG_HELPER_FUNC)PtrPageRouterEntry->PtrHelperFunction)(PtrMsg, IocNum, PtrPageRouterEntry, HelperAction);
        }
        else
        {
            iocStatus = MPI2_IOCSTATUS_INVALID_FUNCTION;
        }

        /* Was the Helper Function successful?  Note, not actively checking for SCSI underrun
         * IOCStatus.  The PageLength should be modified instead to refect the real length. */
        PtrMsg->ConfigReply.IOCStatus = iocStatus;
        if ( (iocStatus & MPI2_IOCSTATUS_FLAG_LOG_INFO_AVAILABLE) != MPI2_IOCSTATUS_SUCCESS )
        {
            status = MPI_CFG_STATUS_FAILURE;
        }
        /* If the IOCStatus does not indicate there is an IOCLogInfo available, then
         * clear it out.  Otherwise, leave it alone. */
        if ( (iocStatus & MPI2_IOCSTATUS_FLAG_LOG_INFO_AVAILABLE) == 0 )
        {
            PtrMsg->ConfigReply.IOCLogInfo = 0;
        }
    }

    return ( status );
}

/**
 * @Name: mpiConfigWriteHALIPage()
 *
 * @Description: This function writes a page to persistent memory through the
 *              HALI interface.
 *
 * @param PtrBuffer A location to the buffer with the copy of the page to write.
 *
 * @return The MPI2_IOCSTATUS_* of the operation.  MPI2_IOCSTATUS_SUCCESS means
 *         the operation was successful, and all others are to indicate an
 *         error.
 *
 * @note The return value is used to populate the MPI Reply's IOCStatus field.
 */
U16 mpiConfigWriteHALIPage(PTR_HALI_CFG_USER_PAGE PtrBuffer)
{
    HALI_CFG_STATUS haliCfgStatus;
    U16 iocStatus;

    haliCfgStatus = haliCfgWrite(PtrBuffer);
    /* Convert the HALI_CFG_STATUS into the proper IOCStatus, or ignore. */
    switch( haliCfgStatus )
    {
        case HALI_CFG_SUCCESS:
        {
            iocStatus = MPI2_IOCSTATUS_SUCCESS;
            break;
        }
        /* Most errors are globbed as invalid page in the controller.  Using internal
         * error as well to try and help differentiate. */
        case HALI_CFG_OVERFLOW:
        case HALI_CFG_PAGE_NOT_FOUND:
        {
            iocStatus = MPI2_IOCSTATUS_CONFIG_INVALID_PAGE;
            break;
        }
        /* This really shouldn't happen. */
        case HALI_CFG_INVALID_OFFSET:
        {
            iocStatus = MPI2_IOCSTATUS_INVALID_FIELD;
            break;
        }
        case HALI_CFG_BAD_PTR:
        case HALI_CFG_BAD_CHECKSUM:
        case HALI_CFG_INIT_NOT_DONE: /* Shouldn't really happen.  Need CFG pages for MPI to work. */
        case HALI_CFG_MEDIA_ERROR:
        default: /* A bit lame, but not much else to do. */
        {
            iocStatus = MPI2_IOCSTATUS_INTERNAL_ERROR;
            break;
        }
    }

    return ( iocStatus );
}

/**
 * @Name: mpiConfigReadHALIPage()
 *
 * @Description: This function reads a page through the HALI interface.
 *              - For Default: Read Mfg region first and then Unit
 *                specific region.
 *              - For Header and NVRAM: Read MFG region first, then UNIT
 *                specific region and at last persistent region.
 *
 * @param Action The MPI Configuration Page Action of the request.
 * @param PageNum The configuration page's page number.
 * @param PageType MPI configuration page type of the page.
 * @param PtrBuffer A location to the buffer to put a copy of the page into.
 * @param BufferLen The length of the buffer.
 * @param Offset The number of bytes to start reading into the page.
 *
 * @return The MPI2_IOCSTATUS_* of the operation.  MPI2_IOCSTATUS_SUCCESS means
 *         the operation was successful, and all others are to indicate an
 *         error.
 *
 * @note The return value is used to populate the MPI Reply's IOCStatus field.
 */
U16 mpiConfigReadHALIPage(U8 Action, U8 PageNum, U8 PageType, PU32 PtrBuffer, U32 BufferLen, U32 Offset)
{
    HALI_CFG_REGION_TYPE regionType = HALI_CFG_INVALID_REGION;
    HALI_CFG_STATUS haliCfgStatus;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetAndFlag;
    U32 actualLen;
    U16 iocStatus;

    if ( Action == MPI2_CONFIG_ACTION_PAGE_READ_DEFAULT )
    {
        /* For the default, Read Mfg region first and then Unit specific region.*/
        regionType = HALI_CFG_ANY_DEFAULT_REGION;
    }
    if (    Action == MPI2_CONFIG_ACTION_PAGE_READ_NVRAM
        ||  Action == MPI2_CONFIG_ACTION_PAGE_HEADER )
    {
        /* Read Mfg region, then Unit specific region and at last persistent region.*/
        regionType = HALI_CFG_ANY_REGION;
    }
    offsetAndFlag.Offset = Offset;
    /* No point in reading the HAL visible header if reading the rest of the page. */
    offsetAndFlag.RdFlag = Action != MPI2_CONFIG_ACTION_PAGE_HEADER ? HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR : HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR;
    haliCfgStatus = haliCfgReadBuffered(regionType,
                                        (PageType<<8) | PageNum,
                                        offsetAndFlag,
                                        (PU8)PtrBuffer,
                                        BufferLen,
                                        &actualLen );
    switch( haliCfgStatus )
    {
        case HALI_CFG_SUCCESS:
        {
            iocStatus = MPI2_IOCSTATUS_SUCCESS;
            break;
        }
        /* Earlier checks will prevent this from happening. Only reads for just the header
         * would cause this, which is not a real error here. */
        case HALI_CFG_OVERFLOW:
        {
            if ( Action == MPI2_CONFIG_ACTION_PAGE_HEADER )
            {
                iocStatus = MPI2_IOCSTATUS_SUCCESS;
            }
            else
            {
                iocStatus = MPI2_IOCSTATUS_INVALID_FIELD;
            }
            break;
        }
        /* Most errors are globbed as invalid page in the controller.  Using internal
         * error as well to try and help differentiate. */
        case HALI_CFG_PAGE_NOT_FOUND:
        {
            iocStatus = MPI2_IOCSTATUS_CONFIG_INVALID_PAGE;
            break;
        }
        /* This really shouldn't happen. */
        case HALI_CFG_INVALID_OFFSET:
        {
            iocStatus = MPI2_IOCSTATUS_INVALID_FIELD;
            break;
        }
        case HALI_CFG_INVALID_REGION_TYPE:
        case HALI_CFG_BAD_PTR:
        case HALI_CFG_BAD_CHECKSUM:
        case HALI_CFG_INIT_NOT_DONE: /* Shouldn't really happen.  Need CFG pages for MPI to work. */
        case HALI_CFG_MEDIA_ERROR:
        default: /* A bit lame, but not much else to do. */
        {
            iocStatus = MPI2_IOCSTATUS_INTERNAL_ERROR;
            break;
        }
    }
    return ( iocStatus );
}


/**
 * @Name: mpiConfigReadXfer()
 *
 * @Description: This function will copy a page from a local buffer to a data
 *               location specified by the configuration request.
 *
 * @param PtrMsg Pointer to the configuration request
 * @param IocNum IOC associated with this message
 * @param PtrPageRouterEntry Pointer to the router entry to use
 * @param PtrBuffer The buffer to copy the data from.
 *
 * @return Returns MPI_CFG_STATUS, and MPI_CFG_STATUS_SUCCESS means the
 *         operation succeeded.  All others indicate failure.
 */
MPI_CFG_STATUS mpiConfigReadXfer(MSG_IOC *PtrMsg, U32 IocNum, MPI_CFG_PAGE_ROUTER_ENTRY *PtrPageRouterEntry, PU32 PtrBuffer)
{
    U32                 transferSize;
    U32                 skipCount;
    S32                 bytesLeft;
    MPI2_CONFIG_EXT_PAGE_HEADER_UNION header;
    U32                 headerSize;
    U16                 iocStatus = MPI2_IOCSTATUS_SUCCESS;
    U32                 dataTransfered;
    MPI_CFG_STATUS      status = MPI_CFG_STATUS_SUCCESS;

    headerSize = mpiBuildConfigPageHeader( PtrPageRouterEntry, PtrPageRouterEntry->PageType, &header );
    bytesLeft = mpiConfigGetRequestedLength( PtrMsg ) - headerSize;
    if ( bytesLeft > 0 )
    {
        HALI_PCIE_STATUS pcieStatus;
        /* Write the header LAST, skip it for now */
        transferSize = (PtrPageRouterEntry->PageSize * sizeof(U32)) - headerSize;
        skipCount = headerSize;

        do
        {
             /* Call the Pre Read DMA Helper Function.  To patch up anything before the DMA. */
            status = mpiConfigHelper( PtrMsg, IocNum, PtrPageRouterEntry, MPI_CFG_CONFIG_PAGE_HELPER_PRE_RD_DMA );
            if ( status != MPI_CFG_STATUS_SUCCESS )
            {
                break;
            }

            pcieStatus = haliPCIeMemoryMove( PtrMsg->Config.VF_ID,
                                             &PtrMsg->Config.PageBufferSGE,
                                             PtrBuffer,
                                             MIN(transferSize,bytesLeft),
                                             skipCount,
                                             &dataTransfered,
                                             (((U32)PtrMsg->Config.SGLFlags << HALI_PCIE_MEMMOVE_FLAGS_TYPE_SHIFT ) |
                                                                           HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST) );

            if ( pcieStatus != HALI_PCIE_STATUS_SUCCESS )
            {
                iocStatus = MPI2_IOCSTATUS_INVALID_SGL;
                status = MPI_CFG_STATUS_FAILURE;
                break;
            }

            skipCount      += dataTransfered;
            bytesLeft      -= dataTransfered;
        } while ( 0 );

        if ( status == MPI_CFG_STATUS_SUCCESS )
        {
            if ( PtrPageRouterEntry->PageType > MPI2_CONFIG_PAGETYPE_EXTENDED )
            {
                header.Ext.ExtPageLength = skipCount/sizeof(U32);
            }
            else
            {
                header.Struct.PageLength = skipCount/sizeof(U32);
            }
            /* Copy header to the host */
            pcieStatus = haliPCIeMemoryMove( PtrMsg->Config.VF_ID,
                                             &PtrMsg->Config.PageBufferSGE,
                                             &header,
                                             headerSize,
                                             0,
                                             &dataTransfered,
                                             (((U32)PtrMsg->Config.SGLFlags << HALI_PCIE_MEMMOVE_FLAGS_TYPE_SHIFT) |
                                                                           HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST) );

            if ( pcieStatus != HALI_PCIE_STATUS_SUCCESS )
            {
                iocStatus = MPI2_IOCSTATUS_INVALID_SGL;
            }
        }
    }
    else
    {
        iocStatus = MPI2_IOCSTATUS_INVALID_FIELD;
    }
    /* Check if we hit an error condition where the callee didn't populate the IOCStatus. */
    if ( iocStatus != MPI2_IOCSTATUS_SUCCESS )
    {
        status = MPI_CFG_STATUS_FAILURE;
        PtrMsg->ConfigReply.IOCStatus  = iocStatus;
    }
    return ( status );
}


/**
 * @Name: mpiPageReadAction()
 *
 * @Description: This function handles read actions of config pages.
 *
 * @param PtrMsg Pointer to MPI message
 * @param IocNum IOC From which the message came
 * @param PtrPageRouterEntry Pointer to router entry of the given page
 *
 * @return Returns MPI_CFG_STATUS enumeration values.
 *
 * @note This function has multiple returns.
 */
MPI_CFG_STATUS mpiPageReadAction( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry )
{
    MPI_CFG_STATUS      status = MPI_CFG_STATUS_SUCCESS;
    U32                 headerSize;
    PU8                 ptrCurrentPage = (PU8)PtrPageRouterEntry->PtrCurrPageAddr;
    MPI2_CONFIG_EXT_PAGE_HEADER_UNION header;

    /* 1. Defaults are simply returned from the HAL's copy regardless of the "owner" of the page.
     * 2. Go to pages owned by the IOP (all pages currently).
     * 3. All pages not owned by the IOP but have a Read NVRAM Action are also processed by IOP.
     */
    if (    PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_READ_DEFAULT
        ||  (PtrPageRouterEntry->PageOwnerHelperFlags & MPI_CFG_CONFIG_PAGE_OWNER_MASK) == MPI_CFG_CONFIG_PAGE_OWNER_IOP
        || (    ((PtrPageRouterEntry->PageOwnerHelperFlags & MPI_CFG_CONFIG_PAGE_OWNER_MASK) != MPI_CFG_CONFIG_PAGE_OWNER_IOP )
            &&  (PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_READ_NVRAM) ) )
    {
        /* Errors will fill this out and overwrite these values. */
        PtrMsg->ConfigReply.IOCStatus  = MPI2_IOCSTATUS_SUCCESS;
        PtrMsg->ConfigReply.IOCLogInfo = 0;
    }
    /* PL owned pages READ_HEADER and READ_CURRENT only!
     * Currently, these don't exist, so return an error.*
     * If PL is ever added, then this would change to a check against the Page Addressing's
     * validity, and then call pliConfig(). */
    else if ( (PtrPageRouterEntry->PageOwnerHelperFlags & MPI_CFG_CONFIG_PAGE_OWNER_MASK) == MPI_CFG_CONFIG_PAGE_OWNER_PL )
    {
        PtrMsg->ConfigReply.IOCStatus  = MPI2_IOCSTATUS_CONFIG_INVALID_PAGE;
        status = MPI_CFG_STATUS_FAILURE;
        return status;
    }
    /* This and the above case is really the same, but breaking out for clarity. */
    else
    {
        PtrMsg->ConfigReply.IOCStatus  = MPI2_IOCSTATUS_CONFIG_INVALID_PAGE;
        status = MPI_CFG_STATUS_FAILURE;
        return status;
    }

    /*
     * If it is a read-only page, fill in the page header based on route entry.
     * Read-only pages use a shared buffer for scratch space.
     */
    headerSize = mpiBuildConfigPageHeader( PtrPageRouterEntry, PtrPageRouterEntry->PageType, &header );
    if ( PtrPageRouterEntry->PageAttribs == MPI2_CONFIG_PAGEATTR_READ_ONLY )
    {
        memcpy( ptrCurrentPage, &header, headerSize );
    }

    /*
     * Call the Pre-Read Helper Function.  This will get any additional info needed
     * to complete the Read Request prior to DMAing the data.
     */
    status = mpiConfigHelper( PtrMsg, IocNum, PtrPageRouterEntry, MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ );
    if ( status != MPI_CFG_STATUS_SUCCESS )
    {
        return( status );
    }

    switch ( PtrMsg->Config.Action )
    {
        case MPI2_CONFIG_ACTION_PAGE_HEADER:
        {
            /*
             * Return the current Header for this requested page.
             */
            *(PU32)&PtrMsg->ConfigReply.Header.PageVersion = *(PU32)&header.Struct.PageVersion;

            if ( PtrPageRouterEntry->PageType > MPI2_CONFIG_PAGETYPE_EXTENDED )
            {
                PtrMsg->Config.ExtPageLength = header.Ext.ExtPageLength;
                PtrMsg->Config.ExtPageType   = header.Ext.ExtPageType;
            }
            break;
        }
        case MPI2_CONFIG_ACTION_PAGE_READ_CURRENT:
        {
            if ( status == MPI_CFG_STATUS_SUCCESS)
            {
                /* Copy the page to the requestor's buffer. The function
                 * automatically adds a generated header in the requestor's
                 * buffer, so we skip the header when passing the parameter. */
                status = mpiConfigReadXfer(PtrMsg,
                                           IocNum,
                                           PtrPageRouterEntry,
                                           ((PU32)ptrCurrentPage) + (headerSize/sizeof(32)) );
            }
            break;
        }
        case MPI2_CONFIG_ACTION_PAGE_READ_DEFAULT:
        {
            if ( PtrPageRouterEntry->PageAttribs == MPI2_CONFIG_PAGEATTR_READ_ONLY )
            {
                /* Read-only pages don't have defaults. */
                PtrMsg->ConfigReply.IOCStatus = MPI2_IOCSTATUS_FLAG_LOG_INFO_AVAILABLE | MPI2_IOCSTATUS_CONFIG_INVALID_ACTION;
                PtrMsg->ConfigReply.IOCLogInfo = IOC_LOGINFO_PREFIX_IOP | IOP_LOGINFO_CODE_CONFIG_INVALID_PAGE_DEFAULT;
            }
            else
            {
                U16 iocStatus;
                /* Read the page from the HAL.
                 * The read skips the HAL visible header (HALI_CFG_PAGE_VISIBLE_HEADER),
                 * returning the page itself, including the page header. */
                iocStatus = mpiConfigReadHALIPage(PtrMsg->Config.Action, PtrPageRouterEntry->PageNum,
                                                  PtrPageRouterEntry->PageType, gMpiCfgInfo.PtrTempRWPageBuffer,
                                                  gMpiCfgInfo.MaxPersistPageSzBytes, 0 );
                if ( iocStatus != MPI2_IOCSTATUS_SUCCESS )
                {
                    PtrMsg->ConfigReply.IOCStatus = iocStatus;
                }
                else
                {
                    /* Copy the page to the requestor's buffer. The function
                     * automatically adds a generated header in the requestor's
                     * buffer, so we skip the header when passing the parameter. */
                    status = mpiConfigReadXfer( PtrMsg,
                                                IocNum,
                                                PtrPageRouterEntry,
                                                gMpiCfgInfo.PtrTempRWPageBuffer + (headerSize/sizeof(32)) );
                }
            }
            break;
        }
        case MPI2_CONFIG_ACTION_PAGE_READ_NVRAM:
        {
             if ( gMpiCfgInfo.Flags.Bits.FlashInUse == TRUE )
             {
                U16 iocStatus;
                /* Read the page from the HAL.
                 * The read skips the HAL visible header (HALI_CFG_PAGE_VISIBLE_HEADER),
                 * returning the page itself, including the page header. */
                iocStatus = mpiConfigReadHALIPage(PtrMsg->Config.Action, PtrPageRouterEntry->PageNum,
                                                  PtrPageRouterEntry->PageType, gMpiCfgInfo.PtrTempRWPageBuffer,
                                                  gMpiCfgInfo.MaxPersistPageSzBytes, 0 );
                if ( iocStatus != MPI2_IOCSTATUS_SUCCESS )
                {
                    PtrMsg->ConfigReply.IOCStatus = iocStatus;
                }
                else
                {
                    /* Copy the page to the requestor's buffer. The function
                     * automatically adds a generated header in the requestor's
                     * buffer, so we skip the header when passing the parameter. */
                    status = mpiConfigReadXfer( PtrMsg,
                                                IocNum,
                                                PtrPageRouterEntry,
                                                gMpiCfgInfo.PtrTempRWPageBuffer + (headerSize/sizeof(32)) );
                }
            }
            else
            {
                PtrMsg->ConfigReply.IOCStatus = MPI2_IOCSTATUS_CONFIG_INVALID_ACTION;
            }
            break;
        }
        /* This case can't happen. */
        default:
        {
            fwFault(FAULT_CODE_BUG);
            break;
        }
    }

    if (    status == MPI_CFG_STATUS_SUCCESS
        &&  PtrMsg->ConfigReply.IOCStatus == MPI2_IOCSTATUS_SUCCESS )
    {
        /* Set in the Reply the number of 32-bit words of actual page size.
         *
         *  Note:  For READ_HEADER, the Reply was set to the Actual Page Length
         * so no need to set it here.
         */
        if ( PtrMsg->Config.Action != MPI2_CONFIG_ACTION_PAGE_HEADER )
        {
            if ( (PtrMsg->Config.Header.PageType & MPI2_CONFIG_PAGETYPE_MASK) < MPI2_CONFIG_PAGETYPE_EXTENDED )
            {
                PtrMsg->ConfigReply.Header.PageLength = PtrPageRouterEntry->PageSize;
            }
            else
            {
                PtrMsg->ConfigReply.ExtPageLength = PtrPageRouterEntry->PageSize;
            }
        }

        /*
         * Call the Post-Read Helper Function.  This will perform any additional functions
         * needed after the data is DMAed
         */
        status = mpiConfigHelper( PtrMsg, IocNum, PtrPageRouterEntry, MPI_CFG_CONFIG_PAGE_HELPER_POST_READ );
    }

    return( status );
}



/**
 * @Name: mpiConfigWriteXfer()
 *
 * @Description: This function will copy a page from a data location specified
 *             by the configuration request to a local buffer.
 *
 * @param PtrMsg Pointer to the configuration request
 * @param IocNum IOC associated with this message
 * @param PtrPageRouterEntry Pointer to the router entry to use
 * @param PtrBuffer The buffer to copy the data to.
 *
 * @return Returns MPI_CFG_STATUS, and MPI_CFG_STATUS_SUCCESS means the
 *         operation succeeded.  All others indicate failure.
 */
MPI_CFG_STATUS mpiConfigWriteXfer(PTR_MSG_IOC PtrMsg, U32 IocNum, MPI_CFG_PAGE_ROUTER_ENTRY *PtrPageRouterEntry, PU8 PtrBuffer)
{
    U32                 transferSize;
    U32                 skipCount;
    S32                 bytesLeft;
    U32                 headerSize;
    U16                 iocStatus = MPI2_IOCSTATUS_SUCCESS;
    U32                 dataTransfered;
    MPI_CFG_STATUS      status = MPI_CFG_STATUS_SUCCESS;

    headerSize = mpiBuildConfigPageHeader( PtrPageRouterEntry, PtrPageRouterEntry->PageType, NULL );
    bytesLeft = mpiConfigGetRequestedLength( PtrMsg );
    transferSize = PtrPageRouterEntry->PageSize * sizeof(U32);

    /*
     * If the Host issues a write of less data than the actual page size, then
     * send back an error.  The host must always write complete pages.
     * For pages that support variable size it must be the exact size of the
     * data requested.  (The bounds of the page address was previously checked).
     */
    if ( bytesLeft != transferSize )
    {
        /* The host sent down incomplete page */
        iocStatus = MPI2_IOCSTATUS_CONFIG_INVALID_DATA;
    }

    bytesLeft -= headerSize;

    if (    bytesLeft > 0
        &&  iocStatus == MPI2_IOCSTATUS_SUCCESS )
    {
        do
        {
            HALI_PCIE_STATUS pcieStatus;
            MPI_CFG_STATUS mpiStatus;
            skipCount = headerSize;

            pcieStatus = haliPCIeMemoryMove( PtrMsg->Config.VF_ID,
                                             &PtrMsg->Config.PageBufferSGE,
                                             PtrBuffer,
                                             MIN(transferSize,bytesLeft),
                                             skipCount,
                                             &dataTransfered,
                                             ((U32)PtrMsg->Config.SGLFlags << HALI_PCIE_MEMMOVE_FLAGS_TYPE_SHIFT) |
                                                                          HALI_PCIE_MEMMOVE_FLAGS_HOST_TO_IOC );

            if ( pcieStatus != MPI_CFG_STATUS_SUCCESS )
            {
                iocStatus = MPI2_IOCSTATUS_INVALID_SGL;
                break;
            }

            /* Call the Post-Read Helper Function to finish up any remaining writing. */
            mpiStatus = mpiConfigHelper( PtrMsg, IocNum, PtrPageRouterEntry, MPI_CFG_CONFIG_PAGE_HELPER_POST_WR_DMA );
            if ( mpiStatus != MPI_CFG_STATUS_SUCCESS )
            {
                break;
            }

            skipCount      += dataTransfered;
            bytesLeft      -= dataTransfered;
        } while ( 0 );
    }
    else if ( iocStatus == MPI2_IOCSTATUS_SUCCESS )
    {
        iocStatus = MPI2_IOCSTATUS_INVALID_SGL;
    }
    if ( iocStatus != MPI2_IOCSTATUS_SUCCESS )
    {
        PtrMsg->ConfigReply.IOCStatus = iocStatus;
        status = MPI_CFG_STATUS_FAILURE;
    }
    return (status);
}

/**
 * @Name: mpiGetActualPageType()
 *
 * @Description: Obtain the page type of the page in an MPI Config Page Request.
 *
 * @param PtrMsg Pointer to MPI message
 *
 * @return Returns the MPI Page Type or MPI Extended Page Type.
 */
U8 mpiGetActualPageType( PTR_MSG_IOC PtrMsg )
{
    U32 retVal;

    if ( (PtrMsg->Config.Header.PageType & MPI2_CONFIG_PAGETYPE_MASK) < MPI2_CONFIG_PAGETYPE_EXTENDED )
    {
        retVal = (U32)(PtrMsg->Config.Header.PageType & MPI2_CONFIG_PAGETYPE_MASK);
    }
    else
    {
        retVal = (U32)PtrMsg->Config.ExtPageType;
    }
    return retVal;
}

/**
 * @Name: mpiPageWriteAction()
 *
 * @Description: This function handles the write actions to a config page.
 *
 *  @param PtrMsg Pointer to MPI message
 *  @param IocNum IOC From which the message came
 *  @param PtrPageRouterEntry Pointer to router entry of the given page
 *
 *  @return Returns MPI_CFG_STATUS enumeration values.
 *
 *  @note This function has multiple returns.
 */
MPI_CFG_STATUS mpiPageWriteAction( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry )
{
    MPI_CFG_STATUS     status = MPI_CFG_STATUS_SUCCESS;
    PU8                ptrCurrentPage = (PU8)PtrPageRouterEntry->PtrCurrPageAddr;
    U32                pageHeaderSize;

    /*
     * Call the Pre-Write Helper Function.  This will get any additional info needed
     * to complete the Write Request prior to DMAing the data from the Host.
     */
    status = mpiConfigHelper( PtrMsg, IocNum, PtrPageRouterEntry, MPI_CFG_CONFIG_PAGE_HELPER_PRE_WRITE );
    if ( status != MPI_CFG_STATUS_SUCCESS )
    {
        return( status );
    }

    /*
     * Assuming that all will go correct, set the status values now, then,
     * if an error occurs, these values will be changed.
     */
    PtrMsg->ConfigReply.IOCStatus  = MPI2_IOCSTATUS_SUCCESS;
    PtrMsg->ConfigReply.IOCLogInfo = 0;

    switch ( PtrMsg->Config.Action )
    {
        case MPI2_CONFIG_ACTION_PAGE_WRITE_CURRENT:
        {
            /* Check for log write, log write is handled in helper */
            if(PtrMsg->Config.ExtPageType != MPI2_CONFIG_EXTPAGETYPE_LOG)
            {
                /* Generate the page header directly in the current page. */
                pageHeaderSize = mpiBuildConfigPageHeader( PtrPageRouterEntry,
                                                           PtrPageRouterEntry->PageType,
                                                           (PTR_MPI2_CONFIG_EXT_PAGE_HEADER_UNION)ptrCurrentPage );
                /* Copy straight to the current page.  If it has a read only attribute,
                 * then earlier validation should have caught it.
                 * The transfer skips over the page header, so we skip past it
                 * in the buffer pointer so the data will line up. */
                PtrMsg->ConfigReply.IOCStatus = mpiConfigWriteXfer(PtrMsg,
                                                                   IocNum,
                                                                   PtrPageRouterEntry,
                                                                   ptrCurrentPage + pageHeaderSize);
                if ( PtrMsg->ConfigReply.IOCStatus == MPI2_IOCSTATUS_SUCCESS )
                {
                    /* Call the Post-Write DMA Helper Function to patch up writing.*/
                    status = mpiConfigHelper( PtrMsg, IocNum, PtrPageRouterEntry, MPI_CFG_CONFIG_PAGE_HELPER_POST_WR_DMA );
                }

                /*
                 * For pages that were written, PL would have to be informed of the change so
                 * any actions needed by PL would be done.  Not true here.  That will now be
                 * done by the Post Write DMA Helper code.
                 */
            }
            break;
        }
        case MPI2_CONFIG_ACTION_PAGE_WRITE_NVRAM:
        {
            U16 iocStatus;
            U32 pageSize;
            const U32 haliCfgHdrSz = sizeof(HALI_CFG_PAGE_VISIBLE_HEADER);

            /* High level of the below process:
             * 1. Check flash presence and ensure the page write doesn't exceed
             *    actual page size.
             * 2. Read the header as it is in the HALI Config Page interface and store
             *    it in a common buffer.
             * 3. Read the page from the host into the same common buffer.
             * 4. Write the combined page back into the HALI Config Page interface.
             */

            /* Abort if FLASH isn't present. */
            if ( gMpiCfgInfo.Flags.Bits.FlashInUse == FALSE )
            {
                PtrMsg->ConfigReply.IOCStatus = MPI2_IOCSTATUS_CONFIG_INVALID_ACTION;
                break;
            }

            /* Check the written page size against the actual page size */
            pageSize = mpiConfigGetRequestedLength( PtrMsg );
            if ( pageSize > DWORDS_TO_BYTES(PtrPageRouterEntry->PageSize) )
            {
                PtrMsg->ConfigReply.IOCStatus = MPI2_IOCSTATUS_CONFIG_CANT_COMMIT;
                break;
            }

            /* Get the HAL visible header (HALI_CFG_PAGE_VISIBLE_HEADER) */
            iocStatus = mpiConfigReadHALIPage(MPI2_CONFIG_ACTION_PAGE_HEADER,
                                              PtrPageRouterEntry->PageNum,
                                              PtrPageRouterEntry->PageType,
                                              gMpiCfgInfo.PtrTempRWPageBuffer,
                                              haliCfgHdrSz, 0);
            if ( iocStatus != MPI2_IOCSTATUS_SUCCESS )
            {
                PtrMsg->ConfigReply.IOCStatus = iocStatus;
                break;
            }

            /* Generate the page header */
            pageHeaderSize = mpiBuildConfigPageHeader( PtrPageRouterEntry,
                                                       PtrPageRouterEntry->PageType,
                                                       (PTR_MPI2_CONFIG_EXT_PAGE_HEADER_UNION)((PU8)gMpiCfgInfo.PtrTempRWPageBuffer + haliCfgHdrSz));
            /* Read the the page to write from the requester. The transfer skips
             * the page header, so we skip both the HAL and page headers in the
             * buffer pointer to the data lines up. */
            iocStatus = mpiConfigWriteXfer(PtrMsg,
                                           IocNum,
                                           PtrPageRouterEntry,
                                           (PU8)gMpiCfgInfo.PtrTempRWPageBuffer + haliCfgHdrSz + pageHeaderSize);
            if ( iocStatus != MPI2_IOCSTATUS_SUCCESS )
            {
                PtrMsg->ConfigReply.IOCStatus = iocStatus;
                break;
            }

            /* Write the page. */
            iocStatus = mpiConfigWriteHALIPage((PTR_HALI_CFG_USER_PAGE)gMpiCfgInfo.PtrTempRWPageBuffer);
            break;
        }
        case MPI2_CONFIG_ACTION_PAGE_DEFAULT:
        {
            U16 iocStatus;

            /* Rebuild the Current Page from the Default Page.
             * Only the data portion is copied, not the header.
             *
             * Currently, only one instance of a persistent page is
             * supported per limitations in how the HAL manages
             * Configuration Pages. */
            pageHeaderSize = mpiBuildConfigPageHeader( PtrPageRouterEntry, PtrPageRouterEntry->PageType, NULL );
            /* This read will pull the Default Page including the page header.
             * MPI2_CONFIG_ACTION_PAGE_DEFAULT is not an appropriate action for
             * this call. An explicit READ action must be specified. */
            iocStatus = mpiConfigReadHALIPage(MPI2_CONFIG_ACTION_PAGE_READ_DEFAULT,
                                              PtrPageRouterEntry->PageNum,
                                              PtrPageRouterEntry->PageType,
                                              gMpiCfgInfo.PtrTempRWPageBuffer,
                                              gMpiCfgInfo.MaxPersistPageSzBytes, 0 );

            if ( iocStatus != MPI2_IOCSTATUS_SUCCESS )
            {
                PtrMsg->ConfigReply.IOCStatus = MPI2_IOCSTATUS_FLAG_LOG_INFO_AVAILABLE | iocStatus;
                PtrMsg->ConfigReply.IOCLogInfo = IOC_LOGINFO_PREFIX_IOP | IOP_LOGINFO_CODE_CONFIG_INVALID_PAGE_DEFAULT;
                break;
            }
            /* Skip the page header of both the Current Page and the
             * temporary buffer, which contains the Default Page.
             * Copy the remaining data. */
            memcpy((PU8)ptrCurrentPage + pageHeaderSize,
                   (PU8)gMpiCfgInfo.PtrTempRWPageBuffer + pageHeaderSize,
                   DWORDS_TO_BYTES(PtrPageRouterEntry->PageSize) - pageHeaderSize );

            break;
        }
    }/* End switch */

    /*
     * Call the Post-Write Helper Function.  This will perform any additional functions
     * needed after the data is DMAed from the Host
     */
    if ( status == MPI_CFG_STATUS_SUCCESS )
    {
        status = mpiConfigHelper( PtrMsg, IocNum, PtrPageRouterEntry, MPI_CFG_CONFIG_PAGE_HELPER_POST_WRITE );
    }

    return( status );
}

/**
 *
 * @Name: mpiGetRoutingTableEntry()
 *
 * @Description: This function searches for the specified configuration pages
 *               routing table entry.
 *
 * @param PageType MPI configuration page type
 * @param PageNum The configuration page's page number
 * @param PtrEntry An optional location to copy the entry data into.  Is NULL if
 *                 no entry was found.
 *
 * @retval Pointer to the configuration page's routing table entry
 * @retval NULL pointer is returned if the page is not found in the routing
 *         table
 */
PTR_MPI_CFG_PAGE_ROUTER_ENTRY mpiGetRoutingTableEntry( U8 PageType, U32 PageNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrEntry )
{
    U32     idx;
    PTR_MPI_CFG_PAGE_ROUTER_ENTRY ptrPageRouterEntry = NULL;

    ptrPageRouterEntry = (PTR_MPI_CFG_PAGE_ROUTER_ENTRY)&gMpiConfigPageRouterTable.PtrTable[0];
    for( idx=0; idx < gMpiConfigPageRouterTable.NumRouterEntries; idx++, ptrPageRouterEntry++ )
    {
        if (    PageType == ptrPageRouterEntry->PageType
            &&  PageNum  == ptrPageRouterEntry->PageNum )
        {
            break;
        }
    }
    if ( PtrEntry != NULL )
    {
        if ( idx < gMpiConfigPageRouterTable.NumRouterEntries )
        {
            memcpy(PtrEntry, ptrPageRouterEntry, sizeof(*PtrEntry));
        }
        else
        {
            memset(PtrEntry, NULL, sizeof(*PtrEntry));
        }
    }
    return ( ptrPageRouterEntry );
}

/**
 * @Name: mpiConfigCurrPageAddrUpdate()
 *
 * @Description: This function calculates the address of a page instance within
 *             that page's current buffer.
 *
 *  @param IocNum IOC that the instance of the page belongs to.
 *  @param PtrPageRouterEntry Pointer to router entry of the given page.
 */
void mpiConfigCurrPageAddrUpdate( U32 IocNum, MPI_CFG_PAGE_ROUTER_ENTRY *PtrPageRouterEntry )
{
    U32 pageIndex;
    U32 pageSizeBytes;

    /* Default to the first buffer */
    pageIndex = 0;
    /*
     * Each page is of size
     * pageSize = PtrPageRouterEntry->PageSize*sizeof(U32);
     * For pages which support multiple per IOC and multiple per NumInstance the array is essentially
     * typedef struct U8 Page[pageSize];
     * Page Buffer[NumIocs][NumInstances];
     * For pages which only support IOC's then it is
     * Page Buffer[NumIocs] or Page Buffer[NumIocs][1]
     * For pages which only support NumInstaces it is
     * Page Buffer[NumInstances] or Page Buffer[1][NumInstances]
     *
     * The following code translates PtrCurrPageAddr to the base of the first page for the IOC
     * Few other pages use "instance" paging so it will be done elsewhere
     */
    if ( PtrPageRouterEntry->PageOwnerHelperFlags & MPI_CFG_CONFIG_PAGE_INSTANCE_PER_IOC)
    {
        pageIndex = IocNum * PtrPageRouterEntry->NumInstances;
    }

    pageSizeBytes = PtrPageRouterEntry->PageSize*sizeof(U32);
    PtrPageRouterEntry->PtrCurrPageAddr = (PAGE_IOC *)((U8 *)PtrPageRouterEntry->PtrCurrPageAddr + pageSizeBytes * pageIndex);
}


/**
 *
 * @Name: mpiMsgHandlerConfig()
 *
 * @Description: This function handles an MPI Request for a Configuration Page
 *              action.
 *
 * @param IocNum Function which posted the request to the IOC.
 * @param PtrMsg Pointer to the message containing the request.  The function
 *               will overwrite the request and place the reply in this message.
 *
 * @return U32 The length of the MPI Reply Frame in bytes.  0 means there is no
 *         reply frame for the caller to transmit.
 *
 * @note This function has multiple returns.
 */
U32 mpiMsgHandlerConfig( const U32 IocNum, PTR_MSG_IOC PtrMsg )
{
    MPI_CFG_STATUS status;
    MPI_CFG_PAGE_ROUTER_ENTRY tempPageRouterEntry;
    U8 pageType;
    U8 proxyVF;

    pageType = mpiGetActualPageType( PtrMsg );

    FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                     FW_TRACE_STR_MPI_CFGPG_RCVD,
                     FW_TRACE_MASK_GENERAL,
                     (U32)PtrMsg,
                     pageType, PtrMsg->Config.Header.PageNumber,
                     PtrMsg->Config.Action );

    if ( gMpiCfgInfo.Flags.Bits.Initialized == FALSE )
    {
        PtrMsg->ConfigReply.IOCStatus = MPI2_IOCSTATUS_INVALID_STATE;
        return ( sizeof(MPI2_CONFIG_REPLY) );
    }

    /* In CFGI there would be a check against a "VF" trying to look at other VF's view of
     * Config Pages, and block it.  Allowing it for now as that may help with debug later.
     * So far there isn't a good reason to block each IOC from viewing other IOC's pages.
     * There may be a good argument for blocking writing. */

    /* Figure out which VF the page request should go to. */
    if ( PtrMsg->Config.ProxyVF_ID != 0 )
    {
        proxyVF = PtrMsg->Config.ProxyVF_ID;
    }
    else
    {
        proxyVF = IocNum;
    }

    /* Check whether MPI interface is configured to have no SCSI functionality.
     * If yes return invalid config page if the request came for related pages.
     */
    if( ( mpiCheckMgmtAccessControlFlag( proxyVF, MPI_MGMT_ACCESS_CONFIG_NO_FUNCTIONALITY ) ) &&
        ( (pageType == MPI2_CONFIG_EXTPAGETYPE_SAS_IO_UNIT)  ||
          (pageType == MPI2_CONFIG_EXTPAGETYPE_SAS_EXPANDER) ||
          (pageType == MPI2_CONFIG_EXTPAGETYPE_SAS_PHY)      ||
          (pageType == MPI2_CONFIG_EXTPAGETYPE_SAS_DEVICE)   ||
          (pageType == MPI2_CONFIG_EXTPAGETYPE_SAS_PORT)     ||
          (pageType == MPI2_CONFIG_EXTPAGETYPE_ENCLOSURE) ) )
    {
        FW_TRACE2_MACRO( HALI_TRACE_SEVERITY_DEBUG,
                         FW_TRACE_STR_MPI_ACCESS_NO_FUNCTIONALITY,
                         FW_TRACE_MASK_GENERAL,
                         proxyVF, 1 );
        PtrMsg->ConfigReply.IOCStatus  = MPI2_IOCSTATUS_FLAG_LOG_INFO_AVAILABLE | MPI2_IOCSTATUS_CONFIG_INVALID_PAGE;
        PtrMsg->ConfigReply.IOCLogInfo = IOC_LOGINFO_PREFIX_IOP | IOP_LOGINFO_CODE_CONFIG_INVALID_PAGE_RT | pageType;
        return ( sizeof(MPI2_CONFIG_REPLY) );
    }

    /* Get a copy of the entry in the Routing Table for the requested Config Page */
    mpiGetRoutingTableEntry(pageType, PtrMsg->Config.Header.PageNumber, &tempPageRouterEntry);

    /* If this is an error, reply to the host */
    if ( (*(PU32)&tempPageRouterEntry) == NULL )
    {
        /*
         * When IOP config request is sent with invalid page type, FW must differentiate
         * between an invalid page, and an invalid page type.
         */
        /*
         * TO-DO: Update the pageType check to include product specific page types.
         */
        if (    (pageType != MPI2_CONFIG_PAGETYPE_IOC)
            &&  (pageType != MPI2_CONFIG_PAGETYPE_IO_UNIT)
            &&  (pageType != MPI2_CONFIG_PAGETYPE_RAID_VOLUME)
            &&  (pageType != MPI2_CONFIG_PAGETYPE_BIOS)
            &&  (pageType != MPI2_CONFIG_PAGETYPE_MANUFACTURING)
            &&  (pageType != MPI2_CONFIG_PAGETYPE_RAID_PHYSDISK)
            &&  (   (pageType < MPI2_CONFIG_EXTPAGETYPE_SAS_IO_UNIT)
                ||  (pageType > MPI2_CONFIG_EXTPAGETYPE_EXT_MANUFACTURING) ) )
        {
            PtrMsg->ConfigReply.IOCStatus  = MPI2_IOCSTATUS_FLAG_LOG_INFO_AVAILABLE | MPI2_IOCSTATUS_CONFIG_INVALID_TYPE;
        }
        else
        {
            PtrMsg->ConfigReply.IOCStatus  = MPI2_IOCSTATUS_FLAG_LOG_INFO_AVAILABLE | MPI2_IOCSTATUS_CONFIG_INVALID_PAGE;
        }
        PtrMsg->ConfigReply.IOCLogInfo = IOC_LOGINFO_PREFIX_IOP | IOP_LOGINFO_CODE_CONFIG_INVALID_PAGE_RT | pageType;
        return ( sizeof(MPI2_CONFIG_REPLY) );
    }

    /* Validate that the REQUEST is legal */
    status = mpiConfigValidateRequest( proxyVF, PtrMsg->Config.Action, PtrMsg->Config.PageAddress, &tempPageRouterEntry );
    if ( status != MPI_CFG_STATUS_SUCCESS )
    {
        /* Translate the return statuses into IOCStatus values. */
        PtrMsg->ConfigReply.IOCStatus = (status == MPI_CFG_STATUS_INVALID_TYPE ? MPI2_IOCSTATUS_CONFIG_INVALID_TYPE :
                                         status == MPI_CFG_STATUS_INVALID_PAGE ? MPI2_IOCSTATUS_CONFIG_INVALID_PAGE :
                                         status == MPI_CFG_STATUS_CANT_COMMIT  ? MPI2_IOCSTATUS_CONFIG_CANT_COMMIT  : MPI2_IOCSTATUS_CONFIG_INVALID_ACTION);
        PtrMsg->ConfigReply.IOCLogInfo = 0;

        return ( sizeof(MPI2_CONFIG_REPLY) );
    }

    /*
     * OK - theoretically we should be able to handle this request now.
     * In order to avoid calculating PtrCurrPageAddr (the "current" buffer
     * address) in many different places, calculate it once for the
     * temporary router table entry
     */
    mpiConfigCurrPageAddrUpdate( proxyVF, &tempPageRouterEntry );

    /* Call either the Read or Write function depending on Action */
    if (    (PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_HEADER)
        ||  (PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_READ_CURRENT)
        ||  (PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_READ_DEFAULT)
        ||  (PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_READ_NVRAM) )
    {
        status = mpiPageReadAction( PtrMsg, proxyVF, &tempPageRouterEntry );
    }
    else
    {
        status = mpiPageWriteAction( PtrMsg, proxyVF, &tempPageRouterEntry );
    }

    /* This handler always returns with a reply populated. */
    return ( sizeof(MPI2_CONFIG_REPLY) );
}

/**
 * @Name: mpiConfig()
 *
 * @Description: This function handles an MPI Request for a Configuration Page
 *              action.
 *
 * @param IocNum Function which posted the request to the IOC.
 * @param Action The MPI Configuration Page Action of the request.
 * @param PageType MPI configuration page type of the page.
 * @param PageNum The configuration page's page number.
 * @param PageAddress Page address of the page to access.
 * @param PtrLength This is the length of the buffer to read/write the page
 *                  (PtrIocConfig), and also returns the length of the page
 *                  upon a successful operation for read actions.
 * @param PtrIocConfig Location to read/write the page to/from.
 *
 * @return The status returned is the MPI_CFG_STATUS enumeration. Fully
 *         successful operations must return MPI_CFG_STATUS_SUCCESS.
 *
 * @note This function has multiple returns.
 */
MPI_CFG_STATUS mpiConfig(U32 IocNum, U32 Action, U32 PageType, U32 PageNum, U32 PageAddress, PU32 PtrLength, PTR_PAGE_IOC PtrIocConfig)
{
    PTR_MSG_IOC ptrMsg;
    PTR_MPI2_DEFAULT_REPLY ptrReply;
    FMU_MID mid;
    HALI_PCIE_STATUS pcieStatus;
    MPI_CFG_STATUS status = MPI_CFG_STATUS_SUCCESS;
    U32     direction;

    if ( gMpiCfgInfo.Flags.Bits.Initialized == FALSE )
    {
        return ( MPI_CFG_STATUS_NOT_INITIALIZED );
    }
    /* Get message frame */
    pcieStatus = haliFrameAlloc(FMUI_SUBSYSTEM_IOP, &ptrMsg, &mid, TRUE);
    if ( pcieStatus != HALI_PCIE_STATUS_SUCCESS )
    {
        status = MPI_CFG_STATUS_RESOURCE_UNAVAILABLE; /* need to wait for frame to be available */
    }
    else
    {
        ptrReply = (PTR_MPI2_DEFAULT_REPLY)ptrMsg;

        /*
         * Build an Internal Config Page request.
         * haliFrameAlloc initializes it to 0
         */
        ptrMsg->Config.Action   = Action;
        ptrMsg->Config.SGLFlags = MPI2_SGLFLAGS_IOCPLB_ADDRESS_SPACE;
        ptrMsg->Config.Function = MPI2_FUNCTION_CONFIG;

        if ( PageType < MPI2_CONFIG_PAGETYPE_EXTENDED )
        {
            ptrMsg->Config.Header.PageType   = PageType;
            ptrMsg->Config.Header.PageLength = (*PtrLength) >> 2;
        }
        else
        {
            ptrMsg->Config.Header.PageType   = MPI2_CONFIG_PAGETYPE_EXTENDED;
            ptrMsg->Config.ExtPageType       = PageType;
            ptrMsg->Config.ExtPageLength     = (*PtrLength) >> 2;
        }

        ptrMsg->Config.Header.PageNumber     = PageNum;
        ptrMsg->Config.PageAddress           = PageAddress;

        if (    (Action == MPI2_CONFIG_ACTION_PAGE_HEADER)
            ||  (Action == MPI2_CONFIG_ACTION_PAGE_READ_CURRENT)
            ||  (Action == MPI2_CONFIG_ACTION_PAGE_READ_DEFAULT)
            ||  (Action == MPI2_CONFIG_ACTION_PAGE_READ_NVRAM) )
        {
            direction = MPI2_SGE_FLAGS_IOC_TO_HOST;
        }
        else
        {
            direction = MPI2_SGE_FLAGS_HOST_TO_IOC;
        }

        ptrMsg->Config.PageBufferSGE.MpiSimple.FlagsLength = ((  MPI2_SGE_FLAGS_LAST_ELEMENT
                                                               | MPI2_SGE_FLAGS_END_OF_BUFFER
                                                               | MPI2_SGE_FLAGS_SIMPLE_ELEMENT
                                                               | MPI2_SGE_FLAGS_LOCAL_ADDRESS
                                                               | direction
                                                               | MPI2_SGE_FLAGS_END_OF_LIST) << MPI2_SGE_FLAGS_SHIFT)
                                                               | *PtrLength;

        ptrMsg->Config.PageBufferSGE.MpiSimple.u.Address32 = (U32)PtrIocConfig;

        mpiMsgHandlerConfig( IocNum, ptrMsg );

        if ( ptrReply->IOCStatus == MPI2_IOCSTATUS_SUCCESS )
        {
            if ( PageType < MPI2_CONFIG_PAGETYPE_EXTENDED )
            {
                *PtrLength = ptrMsg->Config.Header.PageLength << 2;
            }
            else
            {
                *PtrLength = ptrMsg->Config.ExtPageLength << 2;
            }
            status = MPI_CFG_STATUS_SUCCESS;
        }
        else
        {
            *PtrLength = 0;
            /* Based on the IOCStatus figure out the return value. */
            switch ( ptrReply->IOCStatus & MPI2_IOCSTATUS_MASK )
            {
                case MPI2_IOCSTATUS_CONFIG_INVALID_ACTION:
                {
                    status = MPI_CFG_STATUS_INVALID_ACTION;
                    break;
                }
                case MPI2_IOCSTATUS_CONFIG_INVALID_DATA:
                {
                    status = MPI_CFG_STATUS_INVALID_DATA;
                    break;
                }
                case MPI2_IOCSTATUS_CONFIG_INVALID_PAGE:
                {
                    status = MPI_CFG_STATUS_INVALID_PAGE;
                    break;
                }
                case MPI2_IOCSTATUS_CONFIG_INVALID_TYPE:
                {
                    status = MPI_CFG_STATUS_INVALID_TYPE;
                    break;
                }
                case MPI2_IOCSTATUS_INVALID_FIELD:
                {
                    status = MPI_CFG_STATUS_INVALID_FIELD;
                    break;
                }
                case MPI2_IOCSTATUS_INTERNAL_ERROR:
                {
                    status = MPI_CFG_STATUS_INTERNAL_ERROR;
                    break;
                }
                case MPI2_IOCSTATUS_INVALID_SGL:
                {
                    status = MPI_CFG_STATUS_INVALID_SGL;
                    break;
                }
                case MPI2_IOCSTATUS_CONFIG_CANT_COMMIT:
                {
                    status = MPI_CFG_STATUS_CANT_COMMIT;
                    break;
                }
                default:
                {
                    status = MPI_CFG_STATUS_FAILURE;
                    break;
                }
            }
        }

        /* Free the allocated frame.  The frame was allocated in this function,
         * so only a corruption would cause this to fail. */
        (void)haliFrameFree(ptrMsg, mid);
    }

    return ( status );
}

/**
 * @Name: mpiConfigPageRouterSize()
 *
 * @Description: This function reads the entries in the router entry table
 *               pointed to by PtrTable and determines the amount of memory
 *               needed for the Read-only config buffer and the current versions
 *               of the other config buffers in RAM.
 *
 * @param PtrTable Pointer to router table
 *
 * @return Number of bytes required for persistent config page buffers
 */
U32 mpiConfigPageRouterSize(PTR_MPI_CFG_PAGE_ROUTER_TABLE PtrTable)
{
    PTR_MPI_CFG_PAGE_ROUTER_ENTRY ptrPageRouterEntry = PtrTable->PtrTable;
    U32 numInstances;
    U32 size = 0;
    U32 idx;

    /*
     * This loop runs through the constant router table entries and does three
     * things:
     * 1) Calculates the amount of memory needed for current config page buffers
     *    for persistent pages. This is the return value for the function (size).
     * 2) Calculates the buffer size needed as scratch space for read-only
     *    config pages and stores it in gCfgiROConfigPageSize.
     * 3) Calculates the number of additional router table entries needed to
     *    support all the functions.
     */
    gMpiCfgInfo.MaxROPageSzBytes = 0;
    gMpiCfgInfo.MaxPersistPageSzBytes = 0;

    for (idx = 0; idx < PtrTable->NumRouterEntries; idx++, ptrPageRouterEntry++)
    {
        numInstances = 1;
        if (ptrPageRouterEntry->PageOwnerHelperFlags & MPI_CFG_CONFIG_PAGE_INSTANCE_PER_IOC)
        {
            numInstances = gMpiCfgInfo.NumIocs;
        }
        /* Take into account special pages (numInstances) */
        if (ptrPageRouterEntry->PageOwnerHelperFlags & MPI_CFG_CONFIG_PAGE_INSTANCE_PER_NUMI)
        {
            numInstances *= ptrPageRouterEntry->NumInstances;
        }

        /*
         * Only add size to the buffer if it needs a "current" buffer
         * Otherwise we'll use a scratch buffer
         */
        if (ptrPageRouterEntry->PageAttribs != MPI2_CONFIG_PAGEATTR_READ_ONLY)
        {
            /* Take into account multi-IOC/instance pages */
            size += ptrPageRouterEntry->PageSize * sizeof(U32) * numInstances;
            if ( gMpiCfgInfo.MaxPersistPageSzBytes < (ptrPageRouterEntry->PageSize * sizeof(U32)) )
            {
                gMpiCfgInfo.MaxPersistPageSzBytes = ptrPageRouterEntry->PageSize * sizeof(U32);
            }
        }
        else
        {
            /* Determine the minimum size for a RO config page "current" buffer */
            if ( gMpiCfgInfo.MaxROPageSzBytes < (ptrPageRouterEntry->PageSize * sizeof(U32)) )
            {
                gMpiCfgInfo.MaxROPageSzBytes = ptrPageRouterEntry->PageSize * sizeof(U32);
            }
        }
    }
    /* Include the size of the visible header until the visible header and MPI header are
     * unified. */
    gMpiCfgInfo.MaxPersistPageSzBytes += sizeof(HALI_CFG_PAGE_VISIBLE_HEADER);

    return ( size );
}

/**
 * @Name: mpiConfigCreatePageRouter()
 *
 * @Description: This function creates the config page routing table from the base table
 *               plus global parameters.
 *
 * @param PtrBufferMem Pointer to memory allocated to hold current config page
 *              data for all persistent config pages, plus a scratch buffer for
 *              read-only pages.
 * @param PtrDstTable The table of entries to save off the current pages into
 *
 */
void mpiConfigCreatePageRouter(PU32 PtrBufferMem, PTR_MPI_CFG_PAGE_ROUTER_TABLE PtrDstTable)
{
    PTR_MPI_CFG_PAGE_ROUTER_ENTRY ptrDst;
    PU32 ptrReadOnlyBuffer;
    U32 numInstances;
    U32 idx;
    PU32 ptrBufferMem = PtrBufferMem;

    /* Reserve space for the RO page "current" buffer.  These pages are separate because
     * it is common for some RO pages to call a persistent page to complete the building of
     * the read-only ephemeral page.  Generically, ephemeral pages should not call on each
     * other since they all should have access to the same data. */
    ptrReadOnlyBuffer               = ptrBufferMem;
    gMpiCfgInfo.PtrTempROPageBuffer = ptrBufferMem;
    ptrBufferMem += gMpiCfgInfo.MaxROPageSzBytes / sizeof(U32);
    /* Reserve space for pages being read in and out of flash. */
    gMpiCfgInfo.PtrTempRWPageBuffer = ptrBufferMem;
    ptrBufferMem += gMpiCfgInfo.MaxPersistPageSzBytes / sizeof(U32);

    /*
     * This routine will loop through all of the structures and allocate memory to each
     * routing block. For multi-function pages it leaves space between pages so that
     * memory for a given page type will be contiguous.
     *
     * First allocate the base memory addresses ...
     */
    ptrDst = &PtrDstTable->PtrTable[0];
    for (idx = 0; idx < PtrDstTable->NumRouterEntries; idx++,ptrDst++)
    {
        if (ptrDst->PageAttribs != MPI2_CONFIG_PAGEATTR_READ_ONLY)
        {
            ptrDst->PtrCurrPageAddr = (PAGE_IOC *)ptrBufferMem;
            numInstances = 1;
            if ( (ptrDst->PageOwnerHelperFlags & MPI_CFG_CONFIG_PAGE_INSTANCE_PER_IOC) != 0 )
            {
                /* Create buffers equal to the number of functions */
                numInstances *= gMpiCfgInfo.NumIocs;
            }
            if ( (ptrDst->PageOwnerHelperFlags & MPI_CFG_CONFIG_PAGE_INSTANCE_PER_NUMI) != 0 )
            {
                /* Create buffers equal to the number of functions */
                numInstances *= ptrDst->NumInstances;
            }
            ptrBufferMem += ptrDst->PageSize * numInstances;
        }
        else
        {
            ptrDst->PtrCurrPageAddr = (PAGE_IOC *)ptrReadOnlyBuffer;
        }
    }
}

/**
 * @Name: mpiConfigInitCurrentPages()
 *
 * @Description: This function initializes the current version of each Config
 *             Page that has a persistent version using the persistent version
 *             as a seed.
 *
 * @param PtrDstTable The table of Config Page entries.
 *
 * @retval MPI_CFG_STATUS_SUCCESS - Successful intialization
 * @retval MPI_CFG_STATUS_FAILURE - Failed to read config page
 *
 */
MPI_CFG_STATUS mpiConfigInitCurrentPages( PTR_MPI_CFG_PAGE_ROUTER_TABLE PtrDstTable )
{
    U32 pageIdx;
    U32 status;
    MPI_CFG_STATUS retStatus = MPI_CFG_STATUS_SUCCESS;
    PTR_MPI_CFG_PAGE_ROUTER_ENTRY ptrTempEntry = PtrDstTable->PtrTable;

    for ( pageIdx=0; pageIdx < PtrDstTable->NumRouterEntries; pageIdx++, ptrTempEntry++ )
    {
        /* Read only (or "ephemeral") pages only require a current page.
         * Changeable pages only have a current page, not a persistent
         * page. For example, the MPI Log page is "changeable" and is
         * generated on the fly when requested. */
        if ( ptrTempEntry->PageAttribs != MPI2_CONFIG_PAGEATTR_READ_ONLY  &&
             ptrTempEntry->PageAttribs != MPI2_CONFIG_PAGEATTR_CHANGEABLE )
        {
            status = mpiConfigReadHALIPage(MPI2_CONFIG_ACTION_PAGE_READ_NVRAM,
                                           ptrTempEntry->PageNum,
                                           ptrTempEntry->PageType,
                                           (PU32)ptrTempEntry->PtrCurrPageAddr,
                                           ptrTempEntry->PageSize<<2,0);

            if ( status != MPI2_IOCSTATUS_SUCCESS )
            {
                retStatus = MPI_CFG_STATUS_FAILURE;
                break;
            }
        }
    }
    return retStatus;
}


/**
 *
 * @Name: mpiConfigFindCurrentPage()
 *
 * @Description: This function find the current page.  Only use this for
 *             persistent pages, especially those with only one instance.
 *
 * @param PageType MPI configuration page type of the page.
 * @param PageNum The configuration page's page number.
 *
 * @return NULL if the current page was not found, and otherwise the address to
 *         the current page.
 *
 * @note This function has multiple returns.
 */
void * mpiConfigFindCurrentPage(U32 PageType, U32 PageNum)
{
    U32 idx;
    PTR_MPI_CFG_PAGE_ROUTER_ENTRY ptrEntry = gMpiConfigPageRouterTable.PtrTable;

    for (idx = 0; idx < gMpiConfigPageRouterTable.NumRouterEntries; idx++, ptrEntry++)
    {
        if (    (ptrEntry->PageAttribs & MPI2_CONFIG_PAGEATTR_MASK) == MPI2_CONFIG_PAGEATTR_PERSISTENT
            &&  ptrEntry->PageType == PageType
            &&  ptrEntry->PageNum == PageNum )
        {
            /* It is bad FW if we are trying to find the current page of one that has multiple instances. */
            if ( ptrEntry->NumInstances != 1)
            {
                haliAssert(0, FAULT_CODE_BUG);
                return NULL;
            }

            return (ptrEntry->PtrCurrPageAddr);
        }
    }
    return ( NULL );
}

/**
 *
 * @Name: mpiConfigInit()
 *
 * @Description: This function initializes the MPI Configuration Request
 *              interface.
 *
 * @retval MPI_CFG_STATUS_SUCCESS Initialized the MPI Configuration Request
 *         interface.
 * @retval MPI_CFG_STATUS_FAILURE Failed to initialize the MPI Configuration
 *         Request interface.
 */
MPI_CFG_STATUS mpiConfigInit(void)
{
    U32 totalSize;
    MPI_CFG_STATUS status;

    memset(&gMpiCfgInfo, 0, sizeof(gMpiCfgInfo));
    /* Avoid another call to the HAL. */
    gMpiCfgInfo.Flags.Bits.FlashInUse = haliFlashDevicePresent();

    gMpiCfgInfo.NumIocs = HALI_MAX_IOC;

    gMpiCfgInfo.PtrRouterTable = &(gMpiConfigPageRouterTable);

    /* Figure out how much memory is needed for the current pages. */
    totalSize = mpiConfigPageRouterSize(gMpiCfgInfo.PtrRouterTable);
    /* Allocate that memory. */
    gMpiCfgInfo.PtrWorkAndCurrentMem = haliMallocDmaMemory(HALI_MEMORY_ID_IMEM, totalSize + gMpiCfgInfo.MaxROPageSzBytes + gMpiCfgInfo.MaxPersistPageSzBytes );
    /* Distribute the memory. */
    if ( gMpiCfgInfo.PtrWorkAndCurrentMem != NULL )
    {
        mpiConfigCreatePageRouter(gMpiCfgInfo.PtrWorkAndCurrentMem,
                                  gMpiCfgInfo.PtrRouterTable );
        status = mpiConfigInitCurrentPages( gMpiCfgInfo.PtrRouterTable );
        if ( status == MPI_CFG_STATUS_SUCCESS )
        {
            gMpiCfgInfo.Flags.Bits.Initialized = TRUE;
        }
    }
    else
    {
        status = MPI_CFG_STATUS_FAILURE;
    }

    return ( status );
}


