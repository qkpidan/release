/***************************************************************************
 *                                                                         *
 *  (c) 2008-2018 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesStatusUpdation.c
 *          Title:  SES supported diagnostic pages, page implementation.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 14, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  02/06/18  BP    SCGCQ00997156: Removed test diagnostic page.
 *  12/17/15  BP    SCGCQ00995324: Removed SES_xxx_DIAG_PG #ifdefs. Made
 *                  gSesSupportedPages static.
 *  12/09/15  BP    SCGCQ00983750: Clarified comment regarding supported
 *                  page ordering.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the function to handle read request
 *  for supported diagnostic pages.
 *-------------------------------------------------------------------------
 */
#include "sesGeneric.h"

static U8 sSesSupportedPages[][2] =
{
    /* { <Page Code>, <0=Enable/1=Disable> } */

    /*  NOTE: Maintain this list in ascending order of Page Codes. Spec requires
     *  that the list of supported diag pages be reported in ascending order of
     *  Page Codes. Maintaining this list in ascending order eliminates the need
     *  to sort.
     */

    /* Diag Page 0 support is mandatory */
    { SES_SUPPORTED_PAGES_PG,              SES_PAGE_ENABLE  },
    { SES_CNFG_DIAG_PG,                    SES_PAGE_DISABLE },
    { SES_ENCLSR_STAT_DIAG_PG,             SES_PAGE_DISABLE },
    { SES_STRING_IN_DIAG_PG,               SES_PAGE_DISABLE },
    { SES_THRESHOLD_IN_DIAG_PG,            SES_PAGE_DISABLE },
    { SES_ELEM_DESC_DIAG_PG,               SES_PAGE_DISABLE },
    { SES_ADDTNL_STAT_INFO_DIAG_PG,        SES_PAGE_DISABLE },
    { SES_SUPPORTED_SES_DIAG_PAGES,        SES_PAGE_DISABLE },
    { SES_DOWNLOAD_MICROCODE_DIAG_PG,      SES_PAGE_DISABLE },
    { SES_SUBENCLSR_NICKNAME_STAT_DIAG_PG, SES_PAGE_DISABLE },
};

/* Global handle for SES Process descriptor */
extern PTR_SES_PROCESS_DESC gPtrSESProcess;


/**
 * @Name: sesEnableSupportedPage()
 *
 * @Description: If  the  provided PageCode is implemented/supported, marks the
 *               corresponding entry as ENABLED, so that it is considered while
 *               building the supported pages list.
 *
 * @param PageCode Diag page code to enable.
 *
 *
 * @note This  function  is  called while parsing the SES cfg page so that diag
 *       pages can be enabled selectively based on provided cfg.
 *
 *****************************************************************************/
void sesEnableSupportedPage( U8 PageCode )
{
    int n = SES_SUPPORTED_PAGES_COUNT( sSesSupportedPages );
    while( --n >= 0 )
    {
        if( PageCode == sSesSupportedPages[n][SES_PAGE_CODE_INDEX] )
        {
            sSesSupportedPages[n][SES_PAGE_ENABLE_INDEX] = SES_PAGE_ENABLE;
        }
    }
}


/**
 * @Name: sesEnableAllSupportedPages()
 *
 * @Description: Enables  all  the  implemented/supported diag pages so that all
 *               of them are considered while building the supported pages list.
 *
 *
 * @note This function is called while parsing the SES cfg page when it is found
 *       that  diag pages info is missing in the cfg page and so all implemented
 *       diag pages are to be enabled as a default action.
 *
 *****************************************************************************/
void sesEnableAllSupportedPages( void )
{
    int n = SES_SUPPORTED_PAGES_COUNT( sSesSupportedPages );

    while( --n >= 0 )
    {
        sSesSupportedPages[n][SES_PAGE_ENABLE_INDEX] = SES_PAGE_ENABLE;
    }
}


/**
 * @Name: sesIsSupportedDiagPage()
 *
 * @Description: The function indicates if the given diagnostic page code is
 *               supported or not
 *
 * @param PageCode Diagnostic page code
 *
 * @retval #TRUE if the given diagnostic page is supported, or if there was no
 *         supported pages info available in config page.
 * @retval #FALSE if the given diagnostic page is not supported.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
BOOL sesIsSupportedDiagPage( U8 PageCode )
{
    int n = SES_SUPPORTED_PAGES_COUNT( sSesSupportedPages );

    while( --n >= 0 )
    {
        if( PageCode == sSesSupportedPages[n][SES_PAGE_CODE_INDEX] )
        {
            if( SES_PAGE_ENABLE == sSesSupportedPages[n][SES_PAGE_ENABLE_INDEX] )
            {
                /* Page code is implemented and enabled */
                return( TRUE );
            }
            else
            {
                /* Page code is implemented but disabled */
                return( FALSE );
            }
        }
    }

    /* Page code is not implemented */
    return( FALSE );
}


/**
 * @Name: sesGetSupportedDiagPagesCount()
 *
 * @Description: Returns number of supported diag pages.
 *
 * @param RequestedPage - SES page number requested.
 * @param SimpleSubEnclosure - If true, ignores RequestedPage return 2
 *                             (representing pages 0 and 8).
 *
 * @return Number of supported diagnostic pages.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
static U32 sesGetSupportedDiagPagesCount( U8 RequestedPage,
                                          BOOL SimpleSubEnclosure )
{
    U32 pageCount = 0, index;
    int pageIdx;

    if( SimpleSubEnclosure )
    {
        /* Only pages 00h and 08h are supported in a simple sub-enclosure */

        return( 2 );
    }

    pageIdx = SES_SUPPORTED_PAGES_COUNT( sSesSupportedPages );

    if( RequestedPage == SES_SUPPORTED_PAGES_PG )
    {
        while( --pageIdx >= 0 )
        {
            if( SES_PAGE_ENABLE == sSesSupportedPages[pageIdx][SES_PAGE_ENABLE_INDEX] )
            {
                pageCount++;

            }
        }
        /* Update page count by checking the supported pages list in
         *  config page for vendor specific diagnostic pages */
        for( index = 0; index < gPtrSESProcess->NumOfSupportedPages; index++ )
        {
            if( ( gPtrSESProcess->PtrSupportedPages[index] >= SES_VENDOR_SPECIFIC_PAGE_ID_MIN ) &&
                ( gPtrSESProcess->PtrSupportedPages[index] <= SES_VENDOR_SPECIFIC_PAGE_ID_MAX ) )
            {
                /* Page ID is of vendor specific Diagnostic page */
                pageCount++;
            }
            else if( ( gPtrSESProcess->PtrSupportedPages[index] >= SES_VENDOR_SPECIFIC_SES_PAGE_ID_MIN ) &&
                ( gPtrSESProcess->PtrSupportedPages[index] <= SES_VENDOR_SPECIFIC_SES_PAGE_ID_MAX ) )
            {
                /* Page ID is of vendor specific SES diagnostic page */
                pageCount++;
            }
        }
    }
    else if( SES_SUPPORTED_SES_DIAG_PAGES == RequestedPage )
    {
        while( --pageIdx >= 0 )
        {
            if( ( SES_PAGE_ENABLE == sSesSupportedPages[pageIdx][SES_PAGE_ENABLE_INDEX] ) &&
                IS_SES_DIAG_PAGE( sSesSupportedPages[pageIdx][SES_PAGE_CODE_INDEX] ) )
            {
                pageCount++;
            }
        }
        /* Update page count by checking the supported pages list in
         *  config page for vendor specific SES diagnostic pages */
        for( index = 0; index < gPtrSESProcess->NumOfSupportedPages; index++ )
        {
            if( ( gPtrSESProcess->PtrSupportedPages[index] >= SES_VENDOR_SPECIFIC_SES_PAGE_ID_MIN ) &&
                ( gPtrSESProcess->PtrSupportedPages[index] <= SES_VENDOR_SPECIFIC_SES_PAGE_ID_MAX ) )
            {
                /* Page ID is of vendor specific SES diagnostic page */
                pageCount++;
            }
        }
    }

    return( pageCount );
}


/**
 * @Name: sesCopySupportedDiagPageCodes()
 *
 * @Description: Copies the codes for supported diag pages in provided buffer.
 *
 * @param RequestedPage - SES page number requested.
 * @param SimpleSubEnclosure - If true, ignores RequestedPage and provides pages
 *                             0 and 8.
 * @param PtrBuffer - Buffer into which page data is to be copied.
 *
 *****************************************************************************/
static void sesCopySupportedDiagPageCodes( U8 RequestedPage,
                                           BOOL SimpleSubEnclosure,
                                           PU8 PtrBuffer )
{
    int numPages;
    int idx;

    if( SimpleSubEnclosure )
    {
        /* Only pages 00h and 08h are supported in a simple sub-enclosure */

        *PtrBuffer = SES_SUPPORTED_PAGES_PG;
        PtrBuffer++;
        *PtrBuffer = SES_SHORT_ENCLSR_STAT_DIAG_PG;
        return;
    }

    numPages = SES_SUPPORTED_PAGES_COUNT( sSesSupportedPages );

    if( SES_SUPPORTED_PAGES_PG == RequestedPage )
    {
        for( idx = 0; idx < numPages; idx++ )
        {
            if( SES_PAGE_ENABLE == sSesSupportedPages[idx][SES_PAGE_ENABLE_INDEX] )
            {
                *PtrBuffer = sSesSupportedPages[idx][SES_PAGE_CODE_INDEX];
                PtrBuffer++;
            }
        }
        /* Add Vendor specific diagnostic page IDs by checking the
         *  supported pages list in config page for vendor specific
         *  diagnostic pages */
        for( idx = 0; idx < gPtrSESProcess->NumOfSupportedPages; idx++ )
        {
            if( ( gPtrSESProcess->PtrSupportedPages[idx] >= SES_VENDOR_SPECIFIC_PAGE_ID_MIN ) &&
                ( gPtrSESProcess->PtrSupportedPages[idx] <= SES_VENDOR_SPECIFIC_PAGE_ID_MAX ) )
            {
                /* Page ID is of vendor specific Diagnostic page */
                *PtrBuffer = gPtrSESProcess->PtrSupportedPages[idx];
                PtrBuffer++;
            }
            else if( ( gPtrSESProcess->PtrSupportedPages[idx] >= SES_VENDOR_SPECIFIC_SES_PAGE_ID_MIN ) &&
                ( gPtrSESProcess->PtrSupportedPages[idx] <= SES_VENDOR_SPECIFIC_SES_PAGE_ID_MAX ) )
            {
                /* Page ID is of vendor specific SES Diagnostic page */
                *PtrBuffer = gPtrSESProcess->PtrSupportedPages[idx];
                PtrBuffer++;
            }
        }
    }
    else if( SES_SUPPORTED_SES_DIAG_PAGES == RequestedPage )
    {
        for( idx = 0; idx < numPages; idx++ )
        {
            if( ( SES_PAGE_ENABLE == sSesSupportedPages[idx][SES_PAGE_ENABLE_INDEX] ) &&
                IS_SES_DIAG_PAGE( sSesSupportedPages[idx][SES_PAGE_CODE_INDEX] ) )
            {
                *PtrBuffer = sSesSupportedPages[idx][SES_PAGE_CODE_INDEX];
                PtrBuffer++;
            }
        }
        /* Add Vendor specific SES diagnostic page IDs by checking the
         * supported pages list in config page for vendor specific
         * diagnostic pages */
        for( idx = 0; idx < gPtrSESProcess->NumOfSupportedPages; idx++ )
        {
            if( ( gPtrSESProcess->PtrSupportedPages[idx] >= SES_VENDOR_SPECIFIC_SES_PAGE_ID_MIN ) &&
                ( gPtrSESProcess->PtrSupportedPages[idx] <= SES_VENDOR_SPECIFIC_SES_PAGE_ID_MAX ) )
            {
                /* Page ID is of vendor specific SES Diagnostic page */
                *PtrBuffer = gPtrSESProcess->PtrSupportedPages[idx];
                PtrBuffer++;
            }
        }
    }
}


/**
 * @Name: sesGenericCreateSupportedDiagPg()
 *
 * @Description: Creates supported diagnostic pages page.
 *
 * @param PtrSESProcess The SES process whose supported pages diagnostic page
 *                      has to be created.
 * @param PtrDiagPgSz   The pointer to variable in which the size of the page
 *                      created is returned.
 * @param RequestedPage The page code that was requested 0x00/0x0D.
 *
 * @return PU8 Pointer to the buffer holding the created page.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
PU8 sesGenericCreateSupportedDiagPg( PTR_SES_PROCESS_DESC PtrSESProcess,
                                     PU32 PtrDiagPgSz,
                                     U8 RequestedPage  )
{
    PU8 ptrFrameBuffer, ptrPageList;
    U32 pageCount;
    /* Variables used for sorting */
    U32 pageIndex, pageSwapIndex, temp;

    /* -- Validate args -- */
    if( ( NULL == PtrSESProcess ) || ( NULL == PtrDiagPgSz ) )
    {
        return( NULL );
    }

    if( RequestedPage != SES_SUPPORTED_PAGES_PG  &&
        RequestedPage != SES_SUPPORTED_SES_DIAG_PAGES )
    {
        return( NULL );
    }

    if( ( PtrSESProcess->ShortEnclosurePageSupported ) &&
        ( RequestedPage != SES_SUPPORTED_PAGES_PG ) )
    {
        /* Simple sub-enclosure mode. Only Page 00h can be processed here. */
        return( NULL );
    }

    /* -- Calculate Page Size -- */

    *PtrDiagPgSz = sesGetSupportedDiagPagesCount( RequestedPage,
                       PtrSESProcess->ShortEnclosurePageSupported );

    if( 0 == *PtrDiagPgSz )
    {
        /* something went wrong */
        return( NULL );
    }
    pageCount = *PtrDiagPgSz;
    if( SES_SUPPORTED_SES_DIAG_PAGES == RequestedPage )
    {
        /* Supported SES Pages data needs 4-byte alignment as per spec */
        *PtrDiagPgSz = ( *PtrDiagPgSz + 3 ) & 0xfffffffc;
    }

    *PtrDiagPgSz += sizeof( SES_SUPPORTED_PAGES_DIAG_PAGE_HDR );

    /* Generate the page */
    ptrFrameBuffer = (PU8)calloc( *PtrDiagPgSz, 1 );
    if( NULL == ptrFrameBuffer )
    {
        /* not enough memory */
        return( NULL );
    }

    /* Write the page header */
    ((PTR_SES_SUPPORTED_PAGES_DIAG_PAGE_HDR)ptrFrameBuffer)->PageCode
        = RequestedPage;
    ((PTR_SES_SUPPORTED_PAGES_DIAG_PAGE_HDR)ptrFrameBuffer)->PageLength
        = BYTE_SWAP_SHORT( *PtrDiagPgSz - sizeof( SES_SUPPORTED_PAGES_DIAG_PAGE_HDR ) );

    /* Write the page codes */
    sesCopySupportedDiagPageCodes( RequestedPage,
        PtrSESProcess->ShortEnclosurePageSupported,
        ptrFrameBuffer + sizeof( SES_SUPPORTED_PAGES_DIAG_PAGE_HDR ) );

    ptrPageList = ptrFrameBuffer + sizeof( SES_SUPPORTED_PAGES_DIAG_PAGE_HDR );
    /* Perform sorting of page numbers, if vendor specific pages
     * are not listed in ascending order in config page,
     * resultant response should serialize them in ascending
     * order */
    for( pageIndex = 0; pageIndex < pageCount - 1; pageIndex++ )
    {
        for( pageSwapIndex = pageIndex + 1; pageSwapIndex < pageCount;
                pageSwapIndex++ )
        {
            if( ptrPageList[pageIndex] > ptrPageList[pageSwapIndex] )
            {
                temp = ptrPageList[pageIndex];
                ptrPageList[pageIndex] = ptrPageList[pageSwapIndex];
                ptrPageList[pageSwapIndex] = temp;
            }
        }
    }
    return( ptrFrameBuffer );
}

