/***************************************************************************
 *                                                                         *
 *  (c) 2008-2020 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesControlPage.c
 *          Title:  SES control page implementation.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 11, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  06/23/20  JA    DCSG00227701: Removed Virtual slot from sesGenericInvokeControlFunc.
 *  01/31/19  PU    PEXSW-906: Fixed uninitialized variable compiler warnings
 *  12/10/18  VP    PEXSW-602: Fixed typo.
 *  08/02/18  HR    PEXSW-282: Fixed SES set ident command issue.
 *  03/16/17  BP    SCGCQ01301444: Removed superfluous status update call.
 *  04/26/16  BP    SCGCQ01049484: Added host visibility and virtual slot
 *                  support.
 *  12/09/15  BP    SCGCQ00983750: Updated to use SES_ELEMENT_LIST structs.
 *  11/20/15  BP    SCGCQ00954322: Incorporated StatusBits directly into
 *                  PTR_SES_CONTROL_DIAG_PAGE_HDR.
 *  11/11/15  BP    SCGCQ00949233: Reduced # of sub enclosures to one
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the functions to handle control page writes.
 *-------------------------------------------------------------------------
 */

#include "sesGeneric.h"
#include "sesTraceDebug.h"

/**
 * @Name:   sesGenericInvokeControlFunc()
 *
 * @Description: This function implements the logic to traverse
 *             a list of a specific 'generic' element types.
 *             If the control page has the select bit set to one
 *             for the specific instance of the element, the
 *             control function is invoked for the instance. The
 *             control data in the page is passed as parameter
 *             to function.
 *
 * @param PtrElemType - The type of element in the subenclosure to evaluate.
 * @param PPtrCntrlData - Pointer to pointer to control page
 *                      data. The pointer is incremented for
 *                      each instance of element in list.
 * @param PtrCntrlDataLastByte - Pointer to the last byte of the
 *                             control diagnostic page data.
 * @param PtrControlDataIsExhausted - Pointer to a boolean flag.
 *                                  This stores the value true if the
 *                                  data is exhausted, else false.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 * @retval SES_CNTRL_PG_HANDLING_SUCCESS Command executed successfully
 * @retval SES_CNTRL_PG_HANDLING_NO_ACCESS An access violation occurred
 *
 * @note This function has multiple returns.
 *****************************************************************************/
static CNTRL_DIAG_PG_HANDLING_STATUS sesGenericInvokeControlFunc(
                                    PTR_SES_ELEMENT_TYPE_LIST PtrElemType,
                                    PTR_SES_ELEMENT_CONTROL_DATA *PPtrCntrlData,
                                    PTR_SES_ELEMENT_CONTROL_DATA PtrCntrlDataLastByte,
                                    BOOL *PtrControlDataIsExhausted,
                                    U32 SesTargetId )
{
    PTR_SES_ELEMENT_LIST ptrElem = PtrElemType->PtrElementList;
    PTR_SES_ELEMENT_CONTROL_DATA ptrCntrlData = NULL;
    U32 endByteOfCntrlData = (U32)PtrCntrlDataLastByte;
    U32 counter = 0;
    U32 numElem;

    numElem = sesCountElementObjects(PtrElemType);

    /* Check whether any elements of this type are present */
    if( numElem == 0 )
    {
        /* No elements to evaluate */
        return( SES_CNTRL_PG_HANDLING_SUCCESS );
    }

    /* We are not intrested in the overall control data, so we skip it */
    (*PPtrCntrlData)++;

    /* SES zoning and other access checks. If for any element mentioned in
     * the control command, the select bit is set to 1 and the element is
     * not accessible due to zoning or any other access violations, then
     * terminate this command. */
    if( PtrElemType->PtrFunctions->PtrIsElementAccessibleFunc != NULL )
    {
        ptrCntrlData = *PPtrCntrlData;
        while( ptrElem != NULL )
        {
            /* Only evaluate elements visible to this host */
            if( IS_SES_VISIBLE(ptrElem->TargetMask, SesTargetId) )
            {
                /* Make sure there is control data for the element object */
                if( ( endByteOfCntrlData <= (U32)ptrCntrlData ) ||
                      ( ( endByteOfCntrlData - (U32)ptrCntrlData ) <
                          sizeof( SES_ELEMENT_CONTROL_DATA ) ) )
                {
                    /* There is no more control data */
                    break;
                }

                if( ( ptrCntrlData->CommonCntrl.Select == 1 ) &&
                    ( PtrElemType->PtrFunctions->
                      PtrIsElementAccessibleFunc( ptrElem ) == FALSE ) )
                {
                    return( SES_CNTRL_PG_HANDLING_NO_ACCESS );
                }
            } // end if(SesTargetId match)

            /* Increment Ctrl data pointer */
            ptrCntrlData++;

            ptrElem = ptrElem->PtrNext;
        } // end while(ptrElem)
    } // end if(PtrIsElementAccessibleFunc)

    /* Reset control data pointer */
    ptrCntrlData = *PPtrCntrlData;
    *PtrControlDataIsExhausted = FALSE;

    /* Iterate through each instance of the element type */
    ptrElem = PtrElemType->PtrElementList;

    while( ptrElem != NULL )
    {
        /* Only evaluate elements visible to this host */
        if( IS_SES_VISIBLE(ptrElem->TargetMask, SesTargetId) )
        {
            /* Make sure there is control data for the element object */
            if( endByteOfCntrlData <= (U32)ptrCntrlData  ||
                endByteOfCntrlData - (U32)ptrCntrlData <
                    sizeof(SES_ELEMENT_CONTROL_DATA) )
            {
                /* There is no more control data  */
                *PtrControlDataIsExhausted = TRUE;
                break;
            }
            SES_TRACE3_MACRO( HALI_TRACE_SEVERITY_DEBUG,       // Severity
                              SES_TRACE_STR_CNTRL_DIAG_REQ,    // Index
                              SES_TRACE_MASK_GENERAL,          // Mask
                              *(PU32)ptrCntrlData,             // Arg1
                              (U32)PtrElemType->ElementType,   // Arg2
                              counter );                       // Arg3
            /* Invoke control function if the 'select' bit is set and a control
             * function exists for the element type. */
            if( PtrElemType->PtrFunctions->PtrControlFunc != NULL  &&
                ptrCntrlData->CommonCntrl.Select == 1 )
            {
                /* Invoke control function, pass pointer to control data
                 * for this instance of element type. */
                PtrElemType->PtrFunctions->PtrControlFunc( *((PU32)ptrCntrlData),
                                                           ptrElem );
            }
        } // end if(SesTargetId match)

        /* Increment Ctrl data pointer */
        ptrCntrlData++;

        ptrElem = ptrElem->PtrNext;
    } // end while(ptrElem)

    /* Modify the pointer to control data to point to control data that is not
     * yet consumed. */
    (*PPtrCntrlData) = ptrCntrlData;

    return( SES_CNTRL_PG_HANDLING_SUCCESS );
}


/**
 * @Name:   sesGenericHndlCntrlDiagPg()
 *
 * @Description: This function implements traversal of the
 *             intermediate data structure describing the SES
 *             domain and invoking the control function of
 *             instances of element types if the 'select' bit
 *             corresponding to that element is set in the
 *             control diagnostic page. The data structure is
 *             traversed in the standard order described in the
 *             design document.
 *
 * @param PtrSESProcess - The pointer to the SES process
 *                      instance to which the control page is
 *                      written to.
 * @param PtrFrmBuf - The pointer to control data that is written.
 * @param BufLength - The length of data in bytes in the PtrFrmBuf.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 * @retval SES_CNTRL_PG_HANDLING_SUCCESS if command executed successfully
 * @retval SES_CNTRL_PG_HANDLING_ILLEGAL_LENGTH invalid page length
 * @retval SES_CNTRL_PG_HANDLING_ILLEGAL_GEN_COUNT inconsistent gen count
 * @retval SES_CNTRL_PG_HANDLING_NO_ACCESS other access violations
 *
 * @note The function has to be called with the intermediate
 *       data structure mutex lock taken. Also, it has multiple returns.
 *****************************************************************************/
CNTRL_DIAG_PG_HANDLING_STATUS sesGenericHndlCntrlDiagPg(
                                PTR_SES_PROCESS_DESC PtrSESProcess,
                                PU8 PtrFrmBuf,
                                U32 BufLength,
                                U32 SesTargetId)
{
    PTR_SES_CONTROL_DIAG_PAGE_HDR ptrCntrlDiagPgHdr = NULL;
    PTR_SES_ELEMENT_CONTROL_DATA ptrElemCntrl = NULL;
    PTR_SES_ELEMENT_CONTROL_DATA ptrElemCntrlEndLimit = NULL;
    PTR_SES_ELEMENT_TYPE_LIST ptrElemType = NULL;
    CNTRL_DIAG_PG_HANDLING_STATUS status;

    /* Verify that the buffer contains enough data to fill the header */
    if( BufLength < sizeof(SES_CONTROL_DIAG_PAGE_HDR) )
    {
        return SES_CNTRL_PG_HANDLING_ILLEGAL_LENGTH;
    }

    /* Assign a pointer to the last byte of control diagnostic page buffer */
    ptrElemCntrlEndLimit = (PTR_SES_ELEMENT_CONTROL_DATA)(PtrFrmBuf + BufLength);

    /* Assign the frame to the control diagonostic page header structure */
    ptrCntrlDiagPgHdr = (PTR_SES_CONTROL_DIAG_PAGE_HDR)PtrFrmBuf;

    /* Assign frame pointer */
    ptrElemCntrl = (PTR_SES_ELEMENT_CONTROL_DATA)
                        (PtrFrmBuf + sizeof(SES_CONTROL_DIAG_PAGE_HDR));

    /* Check the generation code */
    if( ptrCntrlDiagPgHdr->GenCode != PtrSESProcess->GenerationCode )
    {
        return SES_CNTRL_PG_HANDLING_ILLEGAL_GEN_COUNT;
    }

    /* Store INFO bit request */
    PtrSESProcess->ControlPageBitFields.Info = ptrCntrlDiagPgHdr->StatusBits.Info;

    /* Store NON-CRIT bit request */
    PtrSESProcess->ControlPageBitFields.NonCrit = ptrCntrlDiagPgHdr->StatusBits.NonCrit;
    /* Clear the preserved status if bit is cleared in control diag request */
    PtrSESProcess->PreservedStatusPageBitFields.NonCrit &=
        ptrCntrlDiagPgHdr->StatusBits.NonCrit;

    /* Store CRIT bit request */
    PtrSESProcess->ControlPageBitFields.Crit = ptrCntrlDiagPgHdr->StatusBits.Crit;
    /* Clear the preserved status if bit is cleared in control diag request */
    PtrSESProcess->PreservedStatusPageBitFields.Crit &=
        ptrCntrlDiagPgHdr->StatusBits.Crit;

    /* Store UNRECOV bit request */
    PtrSESProcess->ControlPageBitFields.UnRecov = ptrCntrlDiagPgHdr->StatusBits.UnRecov;
    /* Clear the preserved status if bit is cleared in control diag request */
    PtrSESProcess->PreservedStatusPageBitFields.UnRecov &=
        ptrCntrlDiagPgHdr->StatusBits.UnRecov;

    /* Traverse the subenclosure */
    if( PtrSESProcess->PtrPrimEnclsr != NULL )
    {
        /* Traverse the supported elements to form the element type headers */
        ptrElemType = PtrSESProcess->PtrPrimEnclsr->PtrElementTypes;
        while( ptrElemType != NULL )
        {
            BOOL ControlDataIsExhausted;

            /* Invoke the control function on the element objects of a type in
             * the subenclosure */
            status = sesGenericInvokeControlFunc( ptrElemType,
                                                 &ptrElemCntrl,
                                                  ptrElemCntrlEndLimit,
                                                 &ControlDataIsExhausted,
                                                  SesTargetId );

            if( SES_CNTRL_PG_HANDLING_SUCCESS != status )
            {
                return( status );
            }
            else if( ControlDataIsExhausted == TRUE )
            {
                /* No more control data */
                return SES_CNTRL_PG_HANDLING_SUCCESS;
            }
            ptrElemType = ptrElemType->PtrNext;
        }
    }

    return SES_CNTRL_PG_HANDLING_SUCCESS;
}
