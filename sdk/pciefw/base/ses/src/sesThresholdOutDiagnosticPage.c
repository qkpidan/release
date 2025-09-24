/***************************************************************************
 *                                                                         *
 *  (c) 2010-2020 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesThresholdOutPage.c
 *          Title:  SES threshold out diagnostic page implementation.
 *     Programmer:  Vidyadhar Pinglikar
 *  Creation Date:  Jan 25, 2010
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  06/23/20  JA    DCSG00227701: Removed Virtual slot from sesGenericInvokeThresholdOutFunc.
 *  05/23/16  BP    SCGCQ01079106: Renamed callback function types.
 *  04/26/16  BP    SCGCQ01049484: Added host visibility and virtual slot
 *                  support.
 *  12/17/15  BP    SCGCQ00995324: Removed SES_THRESHOLD_OUT_DIAG_PG #ifdef.
 *  12/09/15  BP    SCGCQ00983750: Updated to use SES_ELEMENT_LIST structs.
 *  11/20/15  BP    SCGCQ00954322: Updated DEVICE to DEVICE_SLOT_ELEMENT and
 *                  ARRAY_DEVICE to ARRAY_DEVICE_ELEMENT.
 *  11/11/15  BP    SCGCQ00949233: Reduced # of sub enclosures to one
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the functions to handle theshold out diagnostic page writes.
 *-------------------------------------------------------------------------
 */
#include "sesGeneric.h"


/**
 * @Name:   sesGenericInvokeThresholdOutFunc()
 *
 * @Description: This function implements the logic to traverse
 *             a list of a specific 'generic' element type and
 *             if the control page has the select bit set to one
 *             for the specific instance of the element, the
 *             control function is invoked for the instance, the
 *             control data in the page is passed as parameter
 *             to function.
 *
 * @param PtrElemType - The type of element in the subenclosure to evaluate.
 * @param PPtrThresholdOutData - Pointer to pointer to
 *                      threshold out page data. The pointer is
 *                      incremented for each instance of element
 *                      in list.
 * @param PtrThresholdOutDataLastByte - Pointer to a boolean flag.
 *                                  This stores the value true
 *                                  if the data is exhausted
 *                                  else false.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 * @param PtrThresholdOutDataIsExhausted - Boolean returning
 *                                       TRUE if less data is
 *                                       provided.
 *
 * @retval SES_THRESHOLD_OUT_PG_HANDLING_SUCCESS - command executed successfully
 *
 * @note This function has multiple returns.
 *****************************************************************************/
static THRESHOLD_OUT_DIAG_PG_HANDLING_STATUS sesGenericInvokeThresholdOutFunc(
                             PTR_SES_ELEMENT_TYPE_LIST PtrElemType,
                             PTR_SES_ELEMENT_THRESHOLD_OUT_DATA *PPtrThresholdOutData,
                             PTR_SES_ELEMENT_THRESHOLD_OUT_DATA  PtrThresholdOutDataLastByte,
                             U32 SesTargetId,
                             BOOL *PtrThresholdOutDataIsExhausted )
{
    PTR_SES_ELEMENT_LIST ptrElem = PtrElemType->PtrElementList;
    PTR_SES_ELEMENT_THRESHOLD_OUT_DATA ptrThresholdOutData = NULL;
    U32 endByteOfThresholdOutData = (U32)PtrThresholdOutDataLastByte;
    U32 numElem;

    numElem = sesCountElementObjects(PtrElemType);

    /* Ensure at least one element is present */
    if ( numElem == 0 )
    {
        return SES_THRESHOLD_OUT_PG_HANDLING_SUCCESS;
    }

    /* Skip overall control data that we don't care about */
    (*PPtrThresholdOutData)++;

    *PtrThresholdOutDataIsExhausted = FALSE;
    ptrThresholdOutData = *PPtrThresholdOutData;

    while( ptrElem != NULL )
    {
        /* Only evaluate elements visible to this host */
        if( IS_SES_VISIBLE(ptrElem->TargetMask, SesTargetId) )
        {
            PTR_SES_THRESHOLD_OUT_FUNC ptrThresholdOutFunc;
            ptrThresholdOutFunc = PtrElemType->PtrFunctions->PtrThresholdOutFunc;

            /* Make sure there is threshould out data for the element object */
            if( endByteOfThresholdOutData <= (U32)ptrThresholdOutData ||
                endByteOfThresholdOutData - (U32)ptrThresholdOutData <
                sizeof(SES_ELEMENT_THRESHOLD_OUT_DATA))
            {
                /* There is no more threshold out data */
                *PtrThresholdOutDataIsExhausted = TRUE;
                break;
            }

            /* Invoke threshold out function if the threshold out control
             * function exists for the element type */
            if( ptrThresholdOutFunc != NULL )
            {
               /* Invoke threshould out control function, pass pointer to
                * threshold data for this instance of element type */
                ptrThresholdOutFunc( (PU8)ptrThresholdOutData, ptrElem );
            }
        } // end if(SesTargetId match)

        /* Increment threshold out data pointer for this instance of
         * element type */
        ptrThresholdOutData++;

        ptrElem = ptrElem->PtrNext;
    } // end while(ptrElem)

    /* Modify the pointer to threshold out control data to point at control
     * data that is not yet consumed */
    (*PPtrThresholdOutData) = ptrThresholdOutData;

    return( SES_THRESHOLD_OUT_PG_HANDLING_SUCCESS );
}


/**
 * @Name:   sesGenericHndlThresholdOutControlDiagPg()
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
 * @param PtrFrmBuf - The pointer to control data that is
 *                  written.
 * @param BufLength - The length of data in bytes in the
 *                  PtrFrmBuf.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 * @retval SES_THRESHOLD_OUT_PG_HANDLING_SUCCESS - Command executed successfully.
 * @retval SES_THRESHOLD_OUT_PG_HANDLING_ILLEGAL_LENGTH - Invalid page length.
 * @retval SES_THRESHOLD_OUT_PG_HANDLING_ILLEGAL_GEN_COUNT - Inconsistent gen
 *         count.
 *
 * @note This function has multiple returns.
 *****************************************************************************/
THRESHOLD_OUT_DIAG_PG_HANDLING_STATUS sesGenericHndlThresholdOutControlDiagPg(
                                PTR_SES_PROCESS_DESC PtrSESProcess,
                                PU8 PtrFrmBuf,
                                U32 BufLength,
                                U32 SesTargetId )
{
    PTR_SES_ELEMENT_TYPE_LIST ptrElemType;
    PTR_SES_THRESHOLD_OUT_DIAG_PAGE_HDR ptrThresholdOutDiagPgHdr = NULL;
    PTR_SES_ELEMENT_THRESHOLD_OUT_DATA ptrElemThresholdOut = NULL;
    PTR_SES_ELEMENT_THRESHOLD_OUT_DATA ptrElemThresholdOutEndLimit = NULL;
    THRESHOLD_OUT_DIAG_PG_HANDLING_STATUS status;

    /* Verify that the buffer has data at least equal to the threshold out
     * diagnostic page header before we do any operation */
    if( BufLength <  sizeof( SES_THRESHOLD_OUT_DIAG_PAGE_HDR) )
    {
        return SES_THRESHOLD_OUT_PG_HANDLING_ILLEGAL_LENGTH;
    }

    /* Assign a pointer to the last byte of the threshold out diagnostic page
     * buffer */
    ptrElemThresholdOutEndLimit = (PTR_SES_ELEMENT_THRESHOLD_OUT_DATA)(PtrFrmBuf + BufLength);

    /* Assign the frame to the threshold out diagonostic page header structure */
    ptrThresholdOutDiagPgHdr = (PTR_SES_THRESHOLD_OUT_DIAG_PAGE_HDR)PtrFrmBuf;

    /* Check the generation code */
    if( ptrThresholdOutDiagPgHdr->GenCode != PtrSESProcess->GenerationCode )
    {
        return SES_THRESHOLD_OUT_PG_HANDLING_ILLEGAL_GEN_COUNT;
    }

    /* Increment the frame buffer pointer */
    PtrFrmBuf += sizeof(SES_THRESHOLD_OUT_DIAG_PAGE_HDR);

    /* Assign frame pointer */
    ptrElemThresholdOut = (PTR_SES_ELEMENT_THRESHOLD_OUT_DATA)PtrFrmBuf;

    /* Traverse through the subenclosure */
    if( PtrSESProcess->PtrPrimEnclsr != NULL )
    {
        ptrElemType = PtrSESProcess->PtrPrimEnclsr->PtrElementTypes;
        while( ptrElemType != NULL )
        {
            BOOL thresholdOutDataIsExhausted = FALSE;

            /* Invoke the threshold out control function on the element objects
             * of a type in the subenclosure */
            status = sesGenericInvokeThresholdOutFunc(ptrElemType,
                                                 &ptrElemThresholdOut,
                                                  ptrElemThresholdOutEndLimit,
                                                  SesTargetId,
                                                 &thresholdOutDataIsExhausted );

            if( status != SES_THRESHOLD_OUT_PG_HANDLING_SUCCESS )
            {
                return( status );
            }

            if( thresholdOutDataIsExhausted == TRUE )
            {
                /* No more control data */
                return SES_THRESHOLD_OUT_PG_HANDLING_SUCCESS;
            }

            ptrElemType = ptrElemType->PtrNext;
        }
    }

    return SES_THRESHOLD_OUT_PG_HANDLING_SUCCESS;
}
