/***************************************************************************
 *                                                                         *
 *  (c) 2008-2020 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesConfigPage.c
 *          Title:  SES configuration page implementation.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 11, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  06/23/20  JA    DCSG00227701: Removed Virtual slot from SES functions.
 *  06/22/20  JA    DCSG00231233: Do not overwrite device array/slot index
 *                  defined in XML with virtual slot
 *  06/09/16  KAM   SCGCQ01113420: Update SES page offset/length calculations.
 *  04/26/16  BP    SCGCQ01049484: Added host visibility and virtual slot
 *                  support.
 *  12/17/15  BP    SCGCQ00995324: Removed SES_CNFG_DIAG_PG #ifdef.
 *  12/09/15  BP    SCGCQ00983750: Updated to use SES_ELEMENT_LIST structs.
 *  11/20/15  BP    SCGCQ00954322: Update DEVICE to DEVICE_SLOT_ELEMENT and
 *                  ARRAY_DEVICE to ARRAY_DEVICE_ELEMENT.
 *  11/11/15  BP    SCGCQ00949233: Reduced # of sub enclosures to one
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the functions to create configuration page.
 *-------------------------------------------------------------------------
 */
#include "sesGeneric.h"


/**
 * @Name:   sesGenericComputeConfigDiagPgFrameSize()
 *
 * @Description: This function computes the size of the SES
 *             configuration diagnostic page for an SES process.
 *
 * @param PtrSESProcess - The pointer to the SES process
 *                      instance whose SES configuration
 *                      diagnostic page size is to be computed.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visible in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 * @return A value of type U32 that specifies the size of the of
 *         the configuration diagnostic page of the SES process.
 *****************************************************************************/
static U32 sesGenericComputeConfigDiagPgFrameSize(
                                        PTR_SES_PROCESS_DESC PtrSESProcess,
                                        U32 SesTargetId )
{
    PTR_SES_ELEMENT_TYPE_LIST ptrElemType;
    U32 size = 0;

    /* Add the configuration diag page header. */
    size = sizeof(SES_CONFIG_DIAG_PAGE_HDR);

    /* Increase size for all element descriptors in the subenclosure */
    if( PtrSESProcess->PtrPrimEnclsr != NULL )
    {
        /* Iterate through all supported element types */
        ptrElemType = PtrSESProcess->PtrPrimEnclsr->PtrElementTypes;
        while( ptrElemType != NULL )
        {
            /* If any individual elements of this type are present,
             * add the element description size */
            if( sesCountElementObjects(ptrElemType) > 0 )
            {
                size += sizeof(ptrElemType->TypeDescHeader);
                size += ptrElemType->TypeDescHeader.TypeDescTxtLen;
            }

            ptrElemType = ptrElemType->PtrNext;
        } // end while(ptrElemType)

        /* The enclosure descriptor of the subenclosure and its vendor-specific
         * info are added. This is equivalent to DescLen plus the offset of
         * EnclsrLogicId. (See SES spec Enclosure Descriptor Length definition.) */
        size += OFFSETOF(SES_ENCLOSURE_DESC_CONFIG_PAGE, EnclsrLogicId)
                + PtrSESProcess->PtrPrimEnclsr->EnclosureHeader.DescLen;

    } // end if(primEnclsr)

    return size;
}


/**
 * @Name:   sesGenericCreateConfigDiagPg()
 *
 * @Description: This function implements traversal of the
 *             intermediate data structure describing the SES
 *             domain and copying the configuration data of each
 *             instance of the supported element types. The
 *             data structure is traversed in the standard order
 *             described in the design document.
 *
 * @param PtrSESProcess - The pointer to the SES process
 *                      instance whose SES configuration
 *                      diagnostic page is to be generated.
 * @param PtrDiagPgSz - The pointer into a U32 variable using
 *                    which the size of the configuration page
 *                    is returned. This value is used for
 *                    transmitting the response.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 * @return A pointer to the buffer holding the configuration
 *         diagnostic page (page 1).
 *
 * @note The memory allocated in the function is released by
 *       caller after the SSP Traget module transmits the data
 *       to the initiator.
 *       The function has to be called with the intermediate
 *       data structure mutex lock taken.
 *       This function has multiple returns.
 *****************************************************************************/
PU8 sesGenericCreateConfigDiagPg( PTR_SES_PROCESS_DESC PtrSESProcess,
                                  PU32 PtrDiagPgSz,
                                  U32 SesTargetId )
{
    PTR_SES_ELEMENT_TYPE_LIST ptrElemType = NULL;  // element type iterator
    PTR_SES_CONFIG_DIAG_PAGE_HDR ptrConfigDiagPgHdr = NULL; // for header casting
    PU8 ptrTempFrmBuf = NULL;   // pointer for iterating through allocation
    PU8 ptrTempTxtFrmWr = NULL; // pointer for text portion of allocation
    PU8 ptrFrmBuf = NULL;       // pointer for allocated data
    U32 vendorInfoSz;           // stores the size of the vendor info portion
    U32 totalTxtLen = 0;        // total length of element descriptor text
    PU8 ptrNumElemHdrs = NULL;  // pointer to NumElemHdrs member

    /* Compute the size of the configuration diagnostic page of SES domain */
    U32 frameSz = sesGenericComputeConfigDiagPgFrameSize(PtrSESProcess, SesTargetId);

    /* Allocate the buffer to copy the page */
    ptrFrmBuf = (PU8)calloc(frameSz,1);
    if( ptrFrmBuf == NULL)
    {
        return NULL;
    }

    *PtrDiagPgSz = frameSz;

    /* Point to start of the text data for SES domain */
    ptrTempTxtFrmWr = PtrSESProcess->PStringBuf;

    /* Assign the header fields of configuration diag page */
    ptrConfigDiagPgHdr = (PTR_SES_CONFIG_DIAG_PAGE_HDR)ptrFrmBuf;
    ptrConfigDiagPgHdr->PageCode = SES_CNFG_DIAG_PG;
    ptrConfigDiagPgHdr->GenCode = BYTE_SWAP(PtrSESProcess->GenerationCode);
    ptrConfigDiagPgHdr->NumSubEnclsrs = PtrSESProcess->NumSubEnclosure-1;
    ptrConfigDiagPgHdr->PageLength = BYTE_SWAP_SHORT(frameSz -
                                          (sizeof(SES_CONFIG_DIAG_PAGE_HDR) -
                                           sizeof(ptrConfigDiagPgHdr->GenCode)));

    /* Point to location to begin writing */
    ptrTempFrmBuf = ptrFrmBuf + sizeof(SES_CONFIG_DIAG_PAGE_HDR);

    /* Copy enclosure description page of subenclosure */
    if( PtrSESProcess->PtrPrimEnclsr != NULL )
    {
        /* Copy the enclosure descriptor header for the subenclosure */
        memcpy(ptrTempFrmBuf, &PtrSESProcess->PtrPrimEnclsr->EnclosureHeader,
               sizeof(PtrSESProcess->PtrPrimEnclsr->EnclosureHeader));
        /* Set a pointer to the new EnclosureHeader.NumElemHdrs so we can update
         * it later */
        ptrNumElemHdrs = &( ((PTR_SES_ENCLOSURE_DESC_CONFIG_PAGE)ptrTempFrmBuf)->
                            NumElemHdrs );
        *ptrNumElemHdrs = 0;

        /* Increment the frame pointer */
        ptrTempFrmBuf += sizeof(PtrSESProcess->PtrPrimEnclsr->EnclosureHeader);

        /* The size of the vendor specific info is the total length of the
         * enclosure descriptor (the Descriptor Length plus the offset of
         * EnclsrLogicId; see SES spec definition of Enclosure Descriptor Length)
         * less the non-vendor portion (the header). */
        vendorInfoSz = OFFSETOF(SES_ENCLOSURE_DESC_CONFIG_PAGE, EnclsrLogicId)
                       + PtrSESProcess->PtrPrimEnclsr->EnclosureHeader.DescLen
                       - sizeof(PtrSESProcess->PtrPrimEnclsr->EnclosureHeader);

        /* Copy vendor specific info */
        memcpy(ptrTempFrmBuf, PtrSESProcess->PtrPrimEnclsr->PtrVendorSpecInfo,
               vendorInfoSz);

        /* Increment the frame pointer */
        ptrTempFrmBuf += vendorInfoSz;

        /* Traverse the supported elements to form the element type headers */
        ptrElemType = PtrSESProcess->PtrPrimEnclsr->PtrElementTypes;
        while( ptrElemType != NULL )
        {
            U32 numElems;

            numElems = sesCountElementObjects(ptrElemType);

            /* Ensure at least one element is present */
            if( numElems > 0 )
            {
                (*ptrNumElemHdrs)++;

                /* Populate the NumElem field for this host before copying the
                 * data */
                ptrElemType->TypeDescHeader.NumElem = (U8)numElems;
                /* For the element type copy the type descriptor for the element */
                memcpy( ptrTempFrmBuf,
                        &ptrElemType->TypeDescHeader,
                        sizeof(SES_ELEMENT_TYPE_DESCRIPTOR) );
                /* Reset the original NumElem field back to zero */
                ptrElemType->TypeDescHeader.NumElem = 0;

                /* Increment frame pointer */
                ptrTempFrmBuf += sizeof(SES_ELEMENT_TYPE_DESCRIPTOR);

                /* Copy the text for this element type */
                memcpy( ptrTempTxtFrmWr,
                        ptrElemType->PtrTypeDescTxt,
                        ptrElemType->TypeDescHeader.TypeDescTxtLen );

                /* Increment the write pointer of text buffer */
                ptrTempTxtFrmWr += ptrElemType->TypeDescHeader.TypeDescTxtLen;

                /* Increment size of text data */
                totalTxtLen += ptrElemType->TypeDescHeader.TypeDescTxtLen;
            }

            ptrElemType = ptrElemType->PtrNext;
        } // end while(elemType)
    } // end if(primEnclsr)


    /* Now that all the type descriptors of elements are copied, copy the text
     * associated with the elements into frame.  */
    memcpy( ptrTempFrmBuf,
            PtrSESProcess->PStringBuf,
            totalTxtLen );

    return ptrFrmBuf;
}
