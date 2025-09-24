/***************************************************************************
 *                                                                         *
 *  (c) 2009-2020 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesElemDescDiagPage.c
 *          Title:  Element Descriptor Diagnostic Page implementation.
 *     Programmer:  Rajendra Divecha
 *  Creation Date:  April 13, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  06/23/20  JA    DCSG00227701: Removed Virtual slot from SES functions.
 *  08/05/19  PU    PEXSW-1325: Modified macro use from SIZEOF to SIZEOF_STRUCT_MEMBER
 *  04/26/16  BP    SCGCQ01049484: Added host visibility and virtual slot
 *                  support.
 *  12/17/15  BP    SCGCQ00995324: Removed SES_ELEM_DESC_DIAG_PG #ifdef.
 *  12/09/15  BP    SCGCQ00983750: Updated to use SES_ELEMENT_LIST structs.
 *  11/20/15  BP    SCGCQ00954322: Update DEVICE to DEVICE_SLOT_ELEMENT and
 *                  ARRAY_DEVICE to ARRAY_DEVICE_ELEMENT.
 *  11/11/15  BP    SCGCQ00949233: Reduced # of sub enclosures to one
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the function to handle the Element Descriptor
 *  diagnostic Page requests.
 *
 *-----------------------------------------------------------------------------
 */

#include "sesGeneric.h"


/**
 * @Name:   sesComputeElemDescPageSize()
 *
 * @Description: This function computes the Element Descriptor diagnostic page
 *               size and returns the same.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for which the
 *                        page size is to be computed.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 * @return U16 The computed page size.
 *
 *****************************************************************************/
static U16 sesComputeElemDescPageSize( PTR_SES_PROCESS_DESC PtrSESProcess,
                                       U32 SesTargetId )
{
    U16 size;

    /* Add size for the status page's header */
    size = sizeof(SES_ELEM_DESC_DIAG_PAGE_HDR);

    /* Evaluate the primary enclosure descriptor (the subenclosure). */
    if ( PtrSESProcess->PtrPrimEnclsr != NULL )
    {
        /* We iterate through all the supported element types */
        PTR_SES_ELEMENT_TYPE_LIST ptrElemType;
        PTR_SES_ELEMENT_LIST ptrElem;

        ptrElemType = PtrSESProcess->PtrPrimEnclsr->PtrElementTypes;

        while( ptrElemType != NULL )
        {
            /* Check whether any elements of this type are present */
            if( sesCountElementObjects(ptrElemType) > 0 )
            {
                /* Add size of the overall descriptor: The two reserved bytes
                 * and two descriptor length bytes from the struct, but not the
                 * struct's descriptor placeholder padding bytes, then add the
                 * rest of the descriptor itself.
                 *
                 * NOTE: We send the Element Type descriptor as the Overall
                 * descriptor.  */
                size += sizeof(SES_ELEM_DESC) -
                        SIZEOF_STRUCT_MEMBER(SES_ELEM_DESC, Descriptor) +
                        ptrElemType->TypeDescHeader.TypeDescTxtLen;

                ptrElem = ptrElemType->PtrElementList;

                while( ptrElem != NULL )
                {
                    if( IS_SES_VISIBLE(ptrElem->TargetMask, SesTargetId) )
                    {
                        /* Add size of the element descriptor: Again, the struct
                         * size less its padding bytes plus the rest of the
                         * descriptor itself. */
                        size += sizeof(SES_ELEM_DESC) -
                                SIZEOF_STRUCT_MEMBER(SES_ELEM_DESC, Descriptor) +
                                ptrElem->TxtLen;
                    }
                    else
                    {
                        /* Add size if element is not visible to Host as it will
                         * be populated with blank descriptors */
                        size += sizeof(SES_ELEM_DESC) -
                                SIZEOF_STRUCT_MEMBER(SES_ELEM_DESC, Descriptor);
                    }
                    ptrElem = ptrElem->PtrNext; /* Select next element */
                } // end while(ptrElem)
            } // end if(sesCountElementObjects)
            ptrElemType = ptrElemType->PtrNext;
        } // end while(ptrElemType)
    } // end if(primEnclsr)

    /* Return the computed frame buffer size. */
    return size;
}


/**
 * @Name:   sesGenericCreateElemDescDiagPg()
 *
 * @Description: This function creates the Element Descriptor diagnostic page
 *               and returns the same. It also returns the size of the response
 *               as an out parameter.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for which this
 *                        page is to be created.
 * @param PtrDiagPgSz   - Pointer to the U32 variable where the response size
 *                        will be returned.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 * @return PU8 Pointer to the response buffer on success.
 *             NULL in case there was an error.
 *
 * @note The memory allocated in the function is released by caller after the
 *       SSP Traget module transmits the data to the initiator.
 *       The function has to be called with the intermediate data structure
 *       mutex lock taken.
 *       This function has multiple returns.
 *
 *****************************************************************************/
PU8 sesGenericCreateElemDescDiagPg( PTR_SES_PROCESS_DESC PtrSESProcess,
                                    PU32 PtrDiagPgSz,
                                    U32 SesTargetId )
{
    U16 frmBufSz = 0;
    PU8 ptrFrmBuf = NULL;
    PTR_SES_ELEM_DESC ptrElemDesc = NULL;
    PTR_SES_ELEM_DESC_DIAG_PAGE_HDR ptrElemDescPageHdr = NULL;

    /* Compute the page size for frame buffer memory allocation */
    frmBufSz = sesComputeElemDescPageSize( PtrSESProcess, SesTargetId );

    /* Allocate the frame buffer. This will be populated here and returned to
     * the calling function. The memory will be released by the calling
     * function itself.
     */
    ptrFrmBuf = (PU8)calloc( frmBufSz, 1 );

    if( ptrFrmBuf == NULL)
    {
        *PtrDiagPgSz = 0;
        return NULL;
    }

    ptrElemDescPageHdr = (PTR_SES_ELEM_DESC_DIAG_PAGE_HDR)ptrFrmBuf;

    ptrElemDescPageHdr->PageCode = SES_ELEM_DESC_DIAG_PG;

    /* Page length is the number of bytes following the Page Length field.
     * This is equal to frmBufSz - 4 OR frmBufSz - offset of Generation Code
     * field.
     */
    ptrElemDescPageHdr->PageLength = BYTE_SWAP_SHORT( frmBufSz -
                            OFFSETOF(SES_ELEM_DESC_DIAG_PAGE_HDR, GenCode) );

    ptrElemDescPageHdr->GenCode = BYTE_SWAP( PtrSESProcess->GenerationCode );

    /* Point to byte 8. The first element descriptor starts here. */
    ptrElemDesc = (PTR_SES_ELEM_DESC)(ptrFrmBuf +
                        sizeof(SES_ELEM_DESC_DIAG_PAGE_HDR));

    /* Evaluate the primary enclosure descriptor (the subenclosure). */
    if( PtrSESProcess->PtrPrimEnclsr != NULL )
    {
        /* We iterate through all the supported element types */
        PTR_SES_ELEMENT_TYPE_LIST ptrElemType;
        PTR_SES_ELEMENT_LIST ptrElem;
        U32 elemTypeDescLen;

        ptrElemType = PtrSESProcess->PtrPrimEnclsr->PtrElementTypes;

        while( ptrElemType != NULL )
        {
            /* Write the element descriptors in the same order as that of the
             * configuration diagnostic page (the order added to the Element
             * Type List). */

            /* Check whether any elements of this type are present */
            if( sesCountElementObjects(ptrElemType) > 0 )
            {
                /* Write the overall descriptor
                 * NOTE: We send the Element Type descriptor as the Overall
                 * descriptor. */

                /* Write the descriptor length */
                elemTypeDescLen = ptrElemType->TypeDescHeader.TypeDescTxtLen;
                ptrElemDesc->DescriptorLength = BYTE_SWAP_SHORT( elemTypeDescLen );

                /* Write the descriptor */
                memcpy( ptrElemDesc->Descriptor,
                        ptrElemType->PtrTypeDescTxt,
                        elemTypeDescLen );

                /* Point to the location where the first element descriptor is to
                 * be copied. Skip to the next element by advancing the length of
                 * the current element and its description, less the reserved
                 * bytes for struct boundary alignment. */
                ptrElemDesc = (PTR_SES_ELEM_DESC)((PU8)ptrElemDesc
                                                + sizeof(SES_ELEM_DESC)
                                                - sizeof(ptrElemDesc->Descriptor)
                                                + elemTypeDescLen);

                /* Write the element descriptors of all the possible elements. */
                ptrElem = ptrElemType->PtrElementList;

                while( ptrElem != NULL )
                {
                    /* Only add elements that are visible to the host */
                    if( IS_SES_VISIBLE(ptrElem->TargetMask, SesTargetId) )
                    {
                        /* Write the descriptor length */
                        ptrElemDesc->DescriptorLength =
                            BYTE_SWAP_SHORT( ptrElem->TxtLen );

                        /* Write the descriptor */
                        memcpy( ptrElemDesc->Descriptor,
                                ptrElem->PtrText,
                                ptrElem->TxtLen );

                        /* Point to the location where the next element
                         * descriptor is to be copied. Skip to the next element
                         * by advancing the length of the current element and its
                         * description, less the reserved bytes for struct
                         * bounary alignment. */
                        ptrElemDesc = (PTR_SES_ELEM_DESC)((PU8)ptrElemDesc
                                                + sizeof(SES_ELEM_DESC)
                                                - sizeof(ptrElemDesc->Descriptor)
                                                + ptrElem->TxtLen);
                    } // end if(SesTargetId match)
                    else
                    {
                        /* If element not visible to host, Skip the entries.
                         * They're already zeroed out from the earlier calloc()
                         * call, which is what is needed for such entries */
                        ptrElemDesc = (PTR_SES_ELEM_DESC)( (PU8)ptrElemDesc +
                                                + sizeof(SES_ELEM_DESC)
                                                - sizeof(ptrElemDesc->Descriptor) );
                    }

                    ptrElem = ptrElem->PtrNext;  /* Select next element. */
                } // end while(ptrElem)
            } // end if(sesCountElementObjects)

            ptrElemType = ptrElemType->PtrNext;
        } // end while(elemType)
    } // end if (primEnclsr)

    /* Return the frame buffer and its size. */
    *PtrDiagPgSz = frmBufSz;

    return ptrFrmBuf;
}
