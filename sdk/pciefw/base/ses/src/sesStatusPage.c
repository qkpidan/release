/***************************************************************************
 *                                                                         *
 *  (c) 2008-2021 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesStatusPage.c
 *          Title:  SES Status page handler implementation.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 12, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/17/21  ASV   DCSG00954233: CSET of DCSG00396998: Coverity fixes for
 *                  CIDs 122999, 131458
 *  05/28/20  JA    DCSG00227701: In diag page 0x02, Set 'NOT_INSTALLED' for
 *                  device array/slot element which are not visible to host.
 *  05/18/20  JA    DCSG00167340: Corrected diag page's size calculation and
 *                  Increment pointer only if atleast one elements is visible.
 *  03/16/17  BP    SCGCQ01301444: Added status update call to prevent stale
 *                  page data.
 *  06/09/16  KAM   SCGCQ01113420: Miscellaneous error handling improvements.
 *  05/23/16  BP    SCGCQ01079106: Renamed callback function types.
 *  04/26/16  BP    SCGCQ01049484: Added host visibility and virtual slot
 *                  support.
 *  12/17/15  BP    SCGCQ00995324: Removed SES_ENCLSR_STAT_DIAG_PG #ifdef.
 *  12/09/15  BP    SCGCQ00983750: Updated to use SES_ELEMENT_LIST structs.
 *  11/20/15  BP    SCGCQ00954322: Incorporated StatusBits directly into
 *                  SES_STATUS_DIAG_PAGE_HDR.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the functions to handle the request to read the SES
 *    status page.
 *-------------------------------------------------------------------------
 */
#include "sesGeneric.h"


/**
 * @Name:   sesGenericCopyStatusData()
 *
 * @Description: The function copies the status data for element
 *               list that has been classified as Generic by the
 *               LSI SES framework.
 *
 * @param PtrElemList - Pointer to element list whose objects'
 *                      status data is to be copied.
 * @param PPtrFrame   - Write pointer to Status page buffer.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 *****************************************************************************/
static void sesGenericCopyStatusData( PTR_SES_ELEMENT_LIST PtrElemList,
                                      PU8 *PPtrFrame,
                                      U32 SesTargetId)
{
    PTR_SES_ELEMENT_LIST ptrElem  = PtrElemList;

    /* Ensure at least one element is present */
    if( PtrElemList != NULL )
    {
        /* Increment the pointer corresponding to the overall status data */
        *PPtrFrame += sizeof(SES_COMMON_STATUS);

        while( ptrElem != NULL )
        {
            /* Check whether this element is visible to the host */
            if( IS_SES_VISIBLE(ptrElem->TargetMask, SesTargetId) )
            {
                PTR_SES_ACCESS_CHECK_FUNC ptrIsElemAccessibleFunc =
                    ptrElem->PtrParent->PtrFunctions->PtrIsElementAccessibleFunc;

                /* SES zoning and other access checks */
                if( ptrIsElemAccessibleFunc == NULL  ||
                    ptrIsElemAccessibleFunc(ptrElem) )
                {
                    /* Copy the status data for the element */
                    memcpy( *PPtrFrame, &ptrElem->CommonStatusBits,
                            sizeof(ptrElem->CommonStatusBits) );
                }
                else
                {
                    /* Note- All bits must be initialized in the status field */
                    SES_COMMON_STATUS commonStatus = {0};

                    commonStatus.ElemStatCode = SES_NO_ACCESS_ALLOWED;

                    memcpy( *PPtrFrame, &commonStatus,
                            sizeof( SES_COMMON_STATUS ) );
                }
            }
            else
            {
                /* Note- All bits must be initialized in the status field */
                SES_COMMON_STATUS commonStatus = {0};

                commonStatus.ElemStatCode = SES_NOT_INSTALLED;

                memcpy( *PPtrFrame, &commonStatus,
                        sizeof( SES_COMMON_STATUS ) );
            }

            /* Increment frame pointer */
            *PPtrFrame += sizeof(SES_COMMON_STATUS);

            /* Move to the next element object */
            ptrElem = ptrElem->PtrNext;
        } // end while(ptrElem)
    }
}


/**
 * @Name:   sesComputeStatusDiagPgFrameSz()
 *
 * @Description: The function computes the size of the status
 *               diagnostic page for the SES process.
 *
 * @Note: Algorithm for diagnostic page's size calculation-
 *        Size of Fixed header + Size of Overall status for each
 *        element + Size of Overall status for each element object.
 *
 * @param PtrSESProcess - Pointer to SES process descriptor for which
 *                        status page size is to be computed.
 * @param SesTargetId   - Which SES instance is targeted by the request,
 *                        determines which elements are visisble in this
 *                        context. This parameter is not checked for
 *                        validity in this function.
 *
 * @return U32 Size of page in bytes.
 *
 *****************************************************************************/
static U32 sesComputeStatusDiagPgFrameSz(PTR_SES_PROCESS_DESC PtrSESProcess,
                                         U32 SesTargetId)
{
    PTR_SES_ELEMENT_TYPE_LIST ptrElemType;
    U32  size;
    U32  numElem;

    /* Add size for fixed header. */
    size = sizeof(SES_STATUS_DIAG_PAGE_HDR);

    if ( PtrSESProcess->PtrPrimEnclsr != NULL )
    {
        /* Iterate through all supported element types */
        ptrElemType = PtrSESProcess->PtrPrimEnclsr->PtrElementTypes;

        while( ptrElemType != NULL )
        {
            numElem = sesCountElementObjects(ptrElemType);

            /* Ensure at least one element is present */
            if( numElem > 0 )
            {
                /* There will be an overall status field if there are any elements */
                size += sizeof(SES_COMMON_STATUS);

                /* Add size for each element object */
                size += sizeof(SES_COMMON_STATUS) * numElem;
            }

            /* Move to the next element data */
            ptrElemType = ptrElemType->PtrNext;
        } // end while(ptrElemType)
    } // end if(primEnclsr)

    return size;
}


/**
 * @Name:   sesGenericCreateStatusDiagPg()
 *
 * @Description: The function creates the Status diagnostic page.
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
 * @return PU8 Pointer to generated page.
 *
 * @note The function has to be called with the coupling data
 *       structure mutex lock taken. It has multiple returns.
 *
 *****************************************************************************/
PU8 sesGenericCreateStatusDiagPg( PTR_SES_PROCESS_DESC PtrSESProcess,
                                  PU32 PtrDiagPgSz,
                                  U32 SesTargetId )
{
    PTR_SES_ELEMENT_TYPE_LIST ptrElemType;
    PTR_SES_STATUS_DIAG_PAGE_HDR ptrStatDiagPgHdr = NULL;
    PU8 ptrTempFrmBuf = NULL;
    PU8 ptrFrmBuf = NULL;
    U32 statusFrmSz;

    /* Update the status of all elements prior to composing the page.
     * The update thread does this at regular intervals, but performing
     * it now ensures the data won't be stale.
     * The requisite mutex has already been taken per this function's @note. */
    sesGenericPerformStatUpdate( PtrSESProcess );

    statusFrmSz = sesComputeStatusDiagPgFrameSz(PtrSESProcess, SesTargetId);
    *PtrDiagPgSz = statusFrmSz;

    ptrFrmBuf = (PU8) calloc(statusFrmSz,1);
    if( ptrFrmBuf == NULL)
    {
        return NULL;
    }

    ptrStatDiagPgHdr = (PTR_SES_STATUS_DIAG_PAGE_HDR)ptrFrmBuf;

    /* Assign the fields */
    ptrStatDiagPgHdr->PageCode = SES_ENCLSR_STAT_DIAG_PG;
    ptrStatDiagPgHdr->GenCode = BYTE_SWAP(PtrSESProcess->GenerationCode);
    ptrStatDiagPgHdr->PageLength = BYTE_SWAP_SHORT(statusFrmSz - 4);
    ptrStatDiagPgHdr->StatusBits.UnRecov =
                        ( PtrSESProcess->StatusPageBitFields.UnRecov  |
                          PtrSESProcess->ControlPageBitFields.UnRecov |
                          PtrSESProcess->PreservedStatusPageBitFields.UnRecov );
    ptrStatDiagPgHdr->StatusBits.Crit =
                        ( PtrSESProcess->StatusPageBitFields.Crit  |
                          PtrSESProcess->ControlPageBitFields.Crit |
                          PtrSESProcess->PreservedStatusPageBitFields.Crit );
    ptrStatDiagPgHdr->StatusBits.NonCrit =
                        ( PtrSESProcess->StatusPageBitFields.NonCrit  |
                          PtrSESProcess->ControlPageBitFields.NonCrit |
                          PtrSESProcess->PreservedStatusPageBitFields.NonCrit );
    ptrStatDiagPgHdr->StatusBits.Info =
                        ( PtrSESProcess->StatusPageBitFields.Info |
                          PtrSESProcess->ControlPageBitFields.Info ) ;
    ptrStatDiagPgHdr->StatusBits.Invop = PtrSESProcess->StatusPageBitFields.Invop;

    /* Clear the INFO bit if set. */
    if( ptrStatDiagPgHdr->StatusBits.Info == 1 )
    {
        PtrSESProcess->ControlPageBitFields.Info = 0;
        PtrSESProcess->StatusPageBitFields.Info = 0;
    }

    /* Point to location to begin writing */
    ptrTempFrmBuf = ptrFrmBuf + sizeof(SES_STATUS_DIAG_PAGE_HDR);

    /* Traverse through the subenclosure. */
    if( PtrSESProcess->PtrPrimEnclsr != NULL )
    {
        ptrElemType = PtrSESProcess->PtrPrimEnclsr->PtrElementTypes;

        while( ptrElemType != NULL )
        {
            /* Check whether any elements of this type are present */
            if( sesCountElementObjects(ptrElemType) > 0 )
            {
                 /* Copy status data of element object in the subenclosure. */
                sesGenericCopyStatusData(ptrElemType->PtrElementList,
                                         &ptrTempFrmBuf,
                                         SesTargetId);
            }

            ptrElemType = ptrElemType->PtrNext;
        }
    }

    /* Clear the INVOP bit if set. */
    if( PtrSESProcess->StatusPageBitFields.Invop == 1)
    {
        PtrSESProcess->StatusPageBitFields.Invop = 0;
    }

    return ptrFrmBuf;
}
