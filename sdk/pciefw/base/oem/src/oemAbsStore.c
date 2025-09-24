/***************************************************************************
 *                                                                         *
 *  (c) 2012-2016 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name: oemAbsStore.c
 *          Title: OEM Specific Abstract Storage Module
 *     Programmer: Lita Page
 *  Creation Date: Jan 18, 2012
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT include to SCSI.
 *  03/28/16  BP    SCGCQ01046330: Added include for sspTCmdHandler.h.
 *  03/28/16  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 * This source file and corresponding header file provide a means to redirect
 * access to the manufacturing image to either a different address space in
 * flash or an alternate storage device.
 *
 *-----------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "oemAbsStore.h"
#include "scsiCmdHandler.h"
#include "readWriteBuffer.h"


/**
 * @Name:  oemAbsStoreInitialize()
 *
 * @Description:   Initialize the persistent and manufacturing
 *                 configuration regions
 *
 * @return HALI_CFG_STATUS: The return status of the request
 *
 *
 *****************************************************************************/
HALI_CFG_STATUS oemAbsStoreInitialize( void )
{
    HALI_CFG_STATUS retStatus;

    /* Initialize the flash regions reserved for manufacturing as well as
     * the flash regions reserved for persistant storage, as defined
     * in the flash table.
     */
    retStatus = haliCfgFlashInitialize();

    /* If alternate storage devices or flash address space is used,
     * add code here to initialize the particular storage medium
     */

    return retStatus;
}



/**
 * @Name:                oemAbsStoreCfgReadBuffered()
 *
 * @Description:         Read data from a specific configuration region
 *
 * @param CfgRegion:     The HALI_CFG_REGION_TYPE region to read from
 * @param PageId:        The PageId to read
 * @param OffsetRdFlag:  Passed down from the buffered read API
 *                       ( Visible Header + Page Data ) - If RdFlag is set as
 *                       HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR
 *                       ( Page Data ) - If RdFlag is set as
 *                       HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR
 * @param PtrCfgPage: A pointer to the buffer to store the page read.
 * @param BufferSize: The size of the read buffer
 * @param PtrActualPageLength:  This is an OUT argument. Length of the actual
 *                       user data in the page. The length does NOT include the
 *                       length of visible header.

 * @return HALI_CFG_STATUS:   The return status for the read request
 *
 *****************************************************************************/
HALI_CFG_STATUS oemAbsStoreCfgReadBuffered( HALI_CFG_REGION_TYPE CfgRegion,
                                            HALI_CFG_PAGE_ID PageId,
                                            HALI_CFG_PAGE_RD_OFFSET_AND_FLAG OffsetRdFlag,
                                            PU8 PtrCfgPage,
                                            U32 BufferSize,
                                            PU32 PtrActualPageLength )
{
    HALI_CFG_STATUS retStatus;
    U32  startingFlashAddr;
    U32  flashLength;

    /* Read the requested page from the Flash region associated with the
     * Config region parameter
     *
     * If an alternate Flash address space is used, the startingFlashAddress
     * and flashLength should be updated accordingly.
     */

    startingFlashAddr = HALI_FLASH_INVALID_REGION_ADDRESS;
    flashLength = 0;

    /* Perform some basic error checking of the parameters */
    if( PtrCfgPage == NULL )
    {
        /* A read buffer was not supplied */
        retStatus = HALI_CFG_BAD_PTR;
    }
    else if( BufferSize == 0 )
    {
        /* the read buffer size is too small */
        retStatus = HALI_CFG_OVERFLOW;
    }
    else
    {
        /* SAMPLE CODE: The below code gives an example of redirecting MFG data
         * from in-place concatenated image. Here the MFG data will be tacked to the
         * end of the firmware image and gets downloaded to firmware region.
         */
#if 0
        #define MFG_REGION_HEADER_LENGTH                    8

        if( CfgRegion == HALI_CFG_MFG_REGION )
        {
            RW_BUFFER_STATUS subImageSearchStatus;
            PTR_CHAINED_HEADER ptrChainedMfgImageHeader;

            /* Get MFG image offset from currently active firmware region */
            subImageSearchStatus = rwBufferFindConcatSubImageByType( RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE,
                                                                     HEADER_TYPE_LSI,
                                                                     CONCAT_IMAGE_TYPE_MFG,
                                                                     (void**)&ptrChainedMfgImageHeader);
            if( subImageSearchStatus == RW_BUFFER_STS_SUCCESS )
            {
                /* Set starting flash address as offset to MFG image */
                startingFlashAddr =  (U32)(ptrChainedMfgImageHeader) +
                                     ptrChainedMfgImageHeader->OffsetToContent + MFG_REGION_HEADER_LENGTH;

                /* Set flash length as length of MFG image */
                flashLength = ptrChainedMfgImageHeader->ImageSize;
            }
        }
#endif
        /* Read the requested config page */
        retStatus = haliCfgFlashReadBuffered( CfgRegion, PageId, OffsetRdFlag,
                                              PtrCfgPage, BufferSize, PtrActualPageLength,
                                              startingFlashAddr, flashLength );
    }

    return retStatus;
}

