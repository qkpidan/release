/***************************************************************************
 *                                                                         *
 *  (c) 2009-2015 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesStringInDiagnosticPage.c
 *          Title:  SES string in diagnostic page implementation.
 *     Programmer:  Abhay Tayar
 *  Creation Date:  April 14, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  12/17/15  BP    SCGCQ00995324: Removed SES_STRING_IN_DIAG_PG #ifdefs.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the function to handle read request
 *  for String In Diagnostic Page.
 *-------------------------------------------------------------------------
 */

#include "sesGeneric.h"

/*
 * Include the structure containing reference for Top level functions of
 * String In Diagnostic Page.
 */
extern SES_TOP_LEVEL_DRIVER_STRING_IN gStringInTopLevelFunctions;

/**
 * @Name:   sesGenericCreateStringInDiagPg()
 *
 * @Description: This function creates the String In diagnostic
 *               page and returns the same. It also returns the size of the
 *               response as an out parameter.
 *
 * @param PtrSesProcess - Pointer to the SES process instance for which this
 *                        page is to be created.
 * @param PtrDiagPgSz   - Pointer to the U32 variable where the response size
 *                        will be returned.
 *
 * @return PU8 Pointer to the response buffer.
 *
 * @note The memory allocated in the function is released by us after the SSP
 *       Traget module transmits the data to the initiator.
 *      The function has to be called with the intermediate data structure mutex
 *      lock taken.
 *
 *****************************************************************************/
PU8 sesGenericCreateStringInDiagPg( PTR_SES_PROCESS_DESC PtrSesProcess,
                                    PU32 PtrDiagPgSz )
{
    PU8 ptrSendBuf = NULL;
    U16 bufferSize = 0;
    U32 pgHeaderSz = sizeof(SES_STRING_IN_OUT_DIAG_PAGE_HDR);
    PTR_SES_STRING_IN_OUT_DIAG_PAGE_HDR ptrFrameBuf = NULL;

    /*
     * Invoking vendor specific function to get the buffer length
     */
    if( gStringInTopLevelFunctions.PtrGetStringInDataSize != NULL )
    {
        bufferSize = gStringInTopLevelFunctions.PtrGetStringInDataSize();
    }


        /*
         * Allocate memory for string in diagnostic page
         */
        ptrSendBuf = (PU8)calloc( bufferSize + pgHeaderSz, 1 );

    if( ptrSendBuf )
    {
        /*
         * Fill up the fixed information in diagnostic page
         */
        ptrFrameBuf = (PTR_SES_STRING_IN_OUT_DIAG_PAGE_HDR)ptrSendBuf;
        ptrFrameBuf->PageCode = SES_STRING_IN_DIAG_PG;
        ptrFrameBuf->PageLength = BYTE_SWAP_SHORT( bufferSize );

        /*
         * If the buffer does not contain data no need to invoke vendor specific
         * function.
         */
        if( bufferSize )
        {
            /*
             * Invoke a vendor specific function for filling vendor specific
             * data.
             */
            if( gStringInTopLevelFunctions.PtrGetStringInData != NULL )
            {
                /*
                 * The PtrSesProcess is sent as a parameter so that a customized
                 * vendor specific function may update it's parameters as per
                 * requirement.
                 */
                gStringInTopLevelFunctions.PtrGetStringInData(
                    PtrSesProcess, &ptrSendBuf[pgHeaderSz] );
            }

            /*
             * Calculate total page size
             */
            *PtrDiagPgSz = bufferSize + pgHeaderSz;
        }
    }

    return ptrSendBuf;
}

