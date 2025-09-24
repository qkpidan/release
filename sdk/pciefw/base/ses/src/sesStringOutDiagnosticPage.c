/***************************************************************************
 *                                                                         *
 *  (c) 2009-2015 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesStringOutDiagnosticPage.c
 *          Title:  SES string out diagnostic page implementation.
 *     Programmer:  Abhay Tayar
 *  Creation Date:  April 20, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  12/17/15  BP    SCGCQ00995324: Removed SES_STRING_OUT_DIAG_PG #ifdef.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the function to handle the request for string out
 *  diagnostic page.
 *-------------------------------------------------------------------------
 */

#include "sesGeneric.h"


/* Include the structure containing reference for Top level functions of
 * String Out Diagnostic Page. */
extern SES_TOP_LEVEL_DRIVER_STRING_OUT gStringOutTopLevelFunctions;

/**
 * @Name:   sesGenericHndlStringOutControlDiagPg()
 *
 * @Description: This function implements handling of string out control
 *               diagnostic page.
 *
 * @param PtrSesProcess - Pointer to the SES process instance for this
 *                        page.
 * @param PtrBuf - The pointer which contains string out control page info.
 *
 * @retval #SES_STRING_OUT_PG_HANDLING_SUCCESS - The page has been handled
 *         successfully.
 *
 * @note The function has to be called with the intermediate data structure
 *       mutex lock taken.
 *
 *****************************************************************************/
SES_STRING_OUT_DIAGNOSTIC_PAGE_STATUS
    sesGenericHndlStringOutControlDiagPg( PTR_SES_PROCESS_DESC PtrSesProcess,
                                          PU8 PtrBuf )
{
    U32 bufLength = 0;
    U32 pgHeaderSz = sizeof(SES_STRING_IN_OUT_DIAG_PAGE_HDR);
    PTR_SES_STRING_IN_OUT_DIAG_PAGE_HDR ptrFrameBuf = NULL;

    /* Validate parameters. */
    if( PtrSesProcess != NULL && PtrBuf != NULL )
    {
        ptrFrameBuf = (PTR_SES_STRING_IN_OUT_DIAG_PAGE_HDR)PtrBuf;
        bufLength = BYTE_SWAP_SHORT( ptrFrameBuf->PageLength );

        if( bufLength != 0 )
        {
            /* Invoke a vendor specific function for filling vendor specific
             * data. */
            if( gStringOutTopLevelFunctions.PtrProcessStringOutData != NULL )
            {
                gStringOutTopLevelFunctions.PtrProcessStringOutData(
                    PtrSesProcess, &PtrBuf[pgHeaderSz], bufLength );
            }
        }
    }

    return SES_STRING_OUT_PG_HANDLING_SUCCESS;
}

