/***************************************************************************
 *                                                                         *
 *  (c) 2009-2015 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesShortEnclsrStatusDiagPage.c
 *          Title:  SES short enclosure status diagnostic page implementation.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Feb 03, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  12/17/15  BP    SCGCQ00995324: Removed SES_SHORT_ENCLSR_STAT_DIAG_PG #ifdef.
 *  11/11/15  BP    SCGCQ00949233: Reduced # of sub enclosures to one
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the function to handle read request
 *  for short enclosure status diagnostic page.
 *-------------------------------------------------------------------------
 */
#include "sesGeneric.h"


 /**
 * @Name: sesGenericCreateShortEnclosureStatusDiagPg()
 *
 * @Description: Creates a short enclosure status diagnostic page.
 *
 * @param PtrSESProcess - The SES process whose short enclosure
 *                      status diagnostic page has to be created.
 * @param PtrDiagPgSz - The pointer to variable in which the
 *                    size of the page created is returned.
 *
 * @return PU8, pointer to the buffer that has the page.
 *
 *****************************************************************************/
PU8 sesGenericCreateShortEnclosureStatusDiagPg(PTR_SES_PROCESS_DESC PtrSESProcess,
                                               PU32 PtrDiagPgSz)
{
    PTR_SES_SHORT_ENCLSR_STATUS_DIAG_PAGE_HDR ptrPgHdr = NULL;
    PU8 ptrFrmBuf = NULL;
    U32 frameSz;

    /* Compute the size of the short enclosure status diagnostic page. */
    frameSz = sizeof(SES_SHORT_ENCLSR_STATUS_DIAG_PAGE_HDR);

    *PtrDiagPgSz = frameSz;

    /* Allocate the buffer to copy the page */
    ptrFrmBuf = (PU8)calloc(1,frameSz);
    if( ptrFrmBuf != NULL)
    {
        /* Assign header fields */
        ptrPgHdr = (PTR_SES_SHORT_ENCLSR_STATUS_DIAG_PAGE_HDR)ptrFrmBuf;
        ptrPgHdr->PageCode = SES_SHORT_ENCLSR_STAT_DIAG_PG;
        ptrPgHdr->PageLength = 0;
    }

    return ptrFrmBuf;
}

