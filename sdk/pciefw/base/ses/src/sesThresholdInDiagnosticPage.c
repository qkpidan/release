/***************************************************************************
 *                                                                         *
 *  (c) 2010-2020 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesStatusPage.c
 *          Title:  SES Threshold In page handler implementation.
 *     Programmer:  Vidyadhar Pinglikar
 *  Creation Date:  Jan 25, 2010
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  06/23/20  JA    DCSG00227701: Removed Virtual slot from sesGenericCreateThresholdInStatusDiagPg.
 *  05/23/16  BP    SCGCQ01079106: Renamed callback function types.
 *  04/26/16  BP    SCGCQ01049484: Added host visibility and virtual slot
 *                  support.
 *  12/17/15  BP    SCGCQ00995324: Removed SES_THRESHOLD_IN_DIAG_PG #ifdef.
 *  12/09/15  BP    SCGCQ00983750: Updated to use SES_ELEMENT_LIST structs.
 *  11/20/15  BP    SCGCQ00954322: Updated DEVICE to DEVICE_SLOT_ELEMENT and
 *                  ARRAY_DEVICE to ARRAY_DEVICE_ELEMENT.
 *  11/11/15  BP    SCGCQ00949233: Reduced # of sub enclosures to one
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the functions to handle the request to read the SES
 *  threshold in diagnostic page.
 *-------------------------------------------------------------------------
 */
#include "sesGeneric.h"


/**
 * @Name: sesGenericCopyThresholdInData()
 *
 * @Description: The function copies the threshold In data for
 *             element list that has been classifed as Generic
 *             by the LSI SES framework.
 *
 * @param PtrElemList - Pointer to element list whose object
 *                    status data is to be copied.
 * @param PPtrFrame - Write pointer to Status Page buffer.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 *****************************************************************************/
static void sesGenericCopyThresholdInData( PTR_SES_ELEMENT_LIST PtrElemList,
                                           PU8 *PPtrFrame,
                                           U32 SesTargetId )
{
    PTR_SES_ELEMENT_LIST ptrElem = PtrElemList;

    if( PtrElemList != NULL )
    {
        /* Increment the pointer corresponding to the overall status data */
        *PPtrFrame += sizeof(SES_ELEMENT_THRESHOLD_IN_DATA);

        while( ptrElem != NULL )
        {
            /* Ensure this element object is visible to the requesting host */
            if( IS_SES_VISIBLE(ptrElem->TargetMask, SesTargetId) )
            {
                PTR_SES_THRESHOLD_IN_FUNC ptrThresholdInFunc;
                ptrThresholdInFunc = ptrElem->PtrParent->PtrFunctions->PtrThresholdInFunc;
                if( ptrThresholdInFunc != NULL )
                {
                    /* Copy the threshold data for the element */
                    ptrThresholdInFunc(*PPtrFrame, ptrElem);
                }
            }

            /* Increment frame pointer */
            *PPtrFrame += sizeof(SES_ELEMENT_THRESHOLD_IN_DATA);

            ptrElem = ptrElem->PtrNext;
        }
    } // end while(ptrElem)
}


/**
 * @Name:   sesComputeThresholdInDiagPgFrameSz()
 *
 * @Description: The function computes the size of the Threshold
 *             In diagnostic page for the SES process.
 *
 * @param PtrSESProcess - Pointer to SES process descriptor for
 *                      which Threshold In page size is to be
 *                      computed.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 * @return Size, in bytes, of threshold in SES diagnostic page.
 *****************************************************************************/
static U32 sesComputeThresholdInDiagPgFrameSz(PTR_SES_PROCESS_DESC PtrSESProcess,
                                              U32 SesTargetId)
{
    PTR_SES_ELEMENT_TYPE_LIST ptrElemType;
    U32 size, numElem;

    /* Add size for fixed header */
    size = sizeof(SES_THRESHOLD_IN_DIAG_PAGE_HDR);

    if ( PtrSESProcess->PtrPrimEnclsr != NULL )
    {
        ptrElemType = PtrSESProcess->PtrPrimEnclsr->PtrElementTypes;

        while( ptrElemType != NULL )
        {
            numElem = sesCountElementObjects(ptrElemType);

            /* If any individual elements of this type are present,
             * add the element description size */
            if( numElem > 0 )
            {
                /* If any element objects exist, add size for a header */
                size += sizeof(SES_ELEMENT_THRESHOLD_IN_DATA);

                /* Add size for each element object */
                size += sizeof(SES_ELEMENT_THRESHOLD_IN_DATA) * numElem;
            }

            /* Move to the next element data */
            ptrElemType = ptrElemType->PtrNext;
        }
    }
    return size;
}


/**
 * @Name:   sesGenericCreateThresholdInStatusDiagPg()
 *
 * @Description: The function creates the threshold In
 *             diagnostic page.
 *
 * @param PtrSESProcess - Pointer to SES process descriptor for
 *                      which status page size is to be created.
 * @param PtrDiagPgSz - Pointer to U32 variable which is used to
 *                    return the size of the page created.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 * @return Pointer to SES threshold data.
 *
 * @note Returned data must be deallocated by user.
 *       This function has multiple returns.
 *
 *****************************************************************************/
PU8 sesGenericCreateThresholdInStatusDiagPg( PTR_SES_PROCESS_DESC PtrSESProcess,
                                             PU32 PtrDiagPgSz,
                                             U32 SesTargetId )
{
    PTR_SES_ELEMENT_TYPE_LIST ptrElemType;
    PTR_SES_THRESHOLD_IN_DIAG_PAGE_HDR ptrThresholdInDiagPgHdr = NULL;
    PU8 ptrTempFrmBuf = NULL;
    PU8 ptrFrmBuf = NULL;
    U32 thresholdInFrmSz;

    thresholdInFrmSz = sesComputeThresholdInDiagPgFrameSz(PtrSESProcess,
                                                          SesTargetId);
    *PtrDiagPgSz = thresholdInFrmSz;

    ptrFrmBuf = (PU8) calloc(thresholdInFrmSz,1);
    if( ptrFrmBuf == NULL )
    {
        return NULL;
    }

    ptrThresholdInDiagPgHdr = (PTR_SES_THRESHOLD_IN_DIAG_PAGE_HDR)ptrFrmBuf;

    /* Assign the fields */
    ptrThresholdInDiagPgHdr->PageCode = SES_THRESHOLD_IN_DIAG_PG;
    ptrThresholdInDiagPgHdr->GenCode = BYTE_SWAP(PtrSESProcess->GenerationCode);
    ptrThresholdInDiagPgHdr->PageLength = BYTE_SWAP_SHORT(thresholdInFrmSz - 4);
    ptrThresholdInDiagPgHdr->Invop = 0;

    /* Point to location to begin writing */
    ptrTempFrmBuf = ptrFrmBuf + sizeof(SES_THRESHOLD_IN_DIAG_PAGE_HDR);

    /* Traverse through the subenclosure */
    if( PtrSESProcess->PtrPrimEnclsr != NULL )
    {
        ptrElemType = PtrSESProcess->PtrPrimEnclsr->PtrElementTypes;

        while( ptrElemType != NULL )
        {
            /* Check whether any elements of this type are present */
            if( sesCountElementObjects(ptrElemType) > 0 )
            {
                /* Copy status data of element object in the subenclosure */
                sesGenericCopyThresholdInData(ptrElemType->PtrElementList,
                                          &ptrTempFrmBuf,
                                          SesTargetId );
            }

            ptrElemType = ptrElemType->PtrNext;
        }
    }

    /* Clear the INVOP bit if set */
    if( PtrSESProcess->StatusPageBitFields.Invop == 1 )
    {
        PtrSESProcess->StatusPageBitFields.Invop = 0;
    }

    return ptrFrmBuf;
}
