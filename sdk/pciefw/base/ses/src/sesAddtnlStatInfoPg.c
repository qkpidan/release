/***************************************************************************
 *                                                                         *
 *  (c) 2008-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesAddtnlStatInfoPg.c
 *          Title:  SES platform independent additional status info page
 *                  implementations.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 11, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  02/02/23  SYI   DCSG01417187: CSET DCSG01411379: Improve SES Page 0xA handling
 *                  using NotAllPorts
 *  03/15/22  SR    DCSG01161532: Assign either valid slot number returned by
 *                  pmgiQueryDsPort or unassigned slot number (0X1FFF) in SES page
 *  05/28/21  VP    DCSG00966203: Redefine PMG_SW_MODE_BASE to refer to the new mode 2
 *                  to avoid conflicts during common A1/A2 source-base initiative
 *  03/23/21  KB    DCSG00930006: Atlas2- replace PMG_SW_MODE_BASE macro with
 *                  PMG_SW_MODE_BASE_WITH_FW for clarity
 *  05/28/20  JA    DCSG00227701: In diag page 0x0A, Set 'INVALID' for device
 *                  array/slot element which are not visible to host.
 *  06/18/20  JA    DCSG00241008: Overwrite deviceSlotNum with PhysSlotNum in page A.
 *  05/10/19  PU    PEXSW-591: Update INVALID bit functionality for PCIe Switches
 *  03/11/19  HS    PEXSW-975: Resolves Coverity 22417
 *  02/27/19  HS    PEXSW-946: Modified SES page 0xA to correct indexing
 *  12/10/18  VP    PEXSW-602: Set invalid bit for unpopulated slots in page 2.
 *  02/06/18  BP    SCGCQ00997156: Removed SAS expander support.
 *  11/02/17  BP    SCGCQ01470849: Deactivated SAS Expander element type.
 *  05/22/17  BP    SCGCQ01350542: Fixed ptrElem loop increment.
 *  03/16/17  BP    SCGCQ01301444: Added validity checks to sesPopulateSasDevice().
 *  03/06/17  BP    SCGCQ01212526: Added base mode support.
 *  07/11/16  BP    SCGCQ01049474: Added PCIe/NVMe element reporting.
 *  06/09/16  KAM   SCGCQ01113420: Update SES page offset/length calculations.
 *  06/02/16  BP    SCGCQ01078981: EIIOE support for 2-bit field.
 *  04/26/16  BP    SCGCQ01049484: Added host visibility and virtual slot
 *                  support.
 *  01/18/16  BP    SCGCQ01013854: Added EIIOE bit support; correct indexing
 *                  for expanders used in either bit mode
 *  12/09/15  BP    SCGCQ00983750: Updated to use SES_ELEMENT_LIST structs.
 *  11/20/15  BP    SCGCQ00954322: Updated DEVICE to DEVICE_SLOT_ELEMENT and
 *                  ARRAY_DEVICE to ARRAY_DEVICE_ELEMENT.
 *  11/11/15  BP    SCGCQ00949233: Reduced # of sub enclosures to one
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the functions to create additional status info page.
 *-------------------------------------------------------------------------
 */
#include "sesGeneric.h"
#include "pmgApi.h"
#include "pci.h"


/* Static function prototypes */
static U32 sesGenericComputeAddtnlStatInfoPgFrameSize(
        PTR_SES_PROCESS_DESC PtrSESProcess,
        U32 SesTargetId );

static void sesPopulatePcieDevice(PU8 *PPtrBuffer,
        PTR_SES_ADTNL_STAT_INFO_DEVICE_ARRAY_DEVICE_PCIE PtrAdditionalStatusInfo,
        PU8 PtrPortNums );


/**
 * @Name:   sesGenericComputeAddtnlStatInfoPgFrameSize()
 *
 * @Description: This function computes the additional status
 *             info page frame size.
 *
 * @param PtrSESProcess - The pointer to the SES process
 *                      descriptor whose additional status info
 *                      page size is to be computed.
 * @param SesTargetId - Which SES instance is targeted by the request,
 *                      determines which elements are visisble in this
 *                      context. This parameter is not checked for
 *                      validity in this function.
 *
 * @return U32  The size of the page.
 ****************************************************************************/
static U32 sesGenericComputeAddtnlStatInfoPgFrameSize(
                                        PTR_SES_PROCESS_DESC PtrSESProcess,
                                        U32 SesTargetId )
{
    U32 size;
    PTR_SES_ELEMENT_TYPE_LIST ptrElemType;
    PTR_SES_ELEMENT_LIST ptrElem;

    /* Add the constant header size */
    size = sizeof(SES_ADDITIONAL_STATUS_INFO_DIAG_PAGE_HDR);

    if( PtrSESProcess->PtrPrimEnclsr != NULL )
    {
        ptrElemType = PtrSESProcess->PtrPrimEnclsr->PtrElementTypes;

        while( ptrElemType != NULL )
        {
            /* Check whether any elements of this type are present */
            if( sesCountElementObjects(ptrElemType) > 0 )
            {
                switch( ptrElemType->ElementType )
                {
                    /* Additional Element Status only applies to device slots,
                     * array device slots and expanders */
                    case DEVICE_SLOT_ELEMENT:  /* These two cases are similar, so */
                    case ARRAY_DEVICE_ELEMENT: /* we handle them together.        */
                    {
                        /* Traverse all element objects of this type */
                        ptrElem = ptrElemType->PtrElementList;

                        while( ptrElem != NULL )
                        {
                            if( IS_SES_VISIBLE(ptrElem->TargetMask, SesTargetId) )
                            {
                                U8 numPorts;

                                if ( ptrElemType->ElementType == DEVICE_SLOT_ELEMENT )
                                {
                                    numPorts = ((PTR_SES_DEVICE_ELEMENT)(ptrElem->PtrElemDesc))
                                        ->AddtnlStatInfo.ProtocolSpecific.NumPorts;
                                }
                                else /* Otherwise, ARRAY_DEVICE_ELEMENT */
                                {
                                    numPorts = ((PTR_SES_ARRAY_DEVICE_ELEMENT)(ptrElem->PtrElemDesc))
                                        ->AddtnlStatInfo.ProtocolSpecific.NumPorts;
                                }

                                /* Increment the size by the generic header EIP 1 and
                                 * protocol specific data (for NVMe) */
                                size += sizeof(SES_ADDTNL_STATUS_INFO_GENERIC_HDR_EIP1)
                                        + sizeof(SES_ADDTNL_STATUS_INFO_PROTOCOL_SPECIFIC_DATA_PCIE);
                                /* Increment the size for the port descriptors */
                                size += sizeof(SES_NVME_PORT_DESCRIPTOR) * numPorts;
                            } // end if(SesTargetId match)
                            else
                            {
                                /* If element not visible to host, Increment the size by the
                                 * generic header EIP 1 and protocol specific data that will
                                 * be reported as 'INVALID' to the host */
                                size += sizeof(SES_ADDTNL_STATUS_INFO_GENERIC_HDR_EIP1)
                                        + sizeof(SES_ADDTNL_STATUS_INFO_PROTOCOL_SPECIFIC_DATA_PCIE);
                            }

                            ptrElem = ptrElem->PtrNext;
                        } // end while(ptrElem)
                        break;
                    }
                    default:
                        break; /* Nothing to do for other element types */
                } // end switch(elementType)
            }
            ptrElemType = ptrElemType->PtrNext;
        } // end while(ptrElemType)
    } // end if(PtrPrimEnclsr)

    return size;
}


/**
 * @Name:   sesGenericCreateAddtnlStatInfoPg()
 *
 * @Description: This function traverses the coupling data structure and creates
 *               the additional status info page.
 *
 * @param PtrSESProcess - The pointer to the SES process descriptor whose
 *                        additional status info page is to be created.
 * @param PtrDiagPgSz   - The pointer to a U32 in which the size of the page
 *                        created is returned.
 * @param SesTargetId   - Which SES instance is targeted by the request,
 *                        determines which elements are visisble in this
 *                        context. This parameter is not checked for
 *                        validity in this function.
 *
 * @return PU8  The pointer to the buffer in which the additional status info
 *              page created is stored.
 *
 * @note The memory allocated in the function is released by us after the SSP
 *       Target module transmits the data to the initiator.
 *       The function has to be called with the intermediate data structure
 *       mutex lock taken.
 *       The pointer returned has to be freed by the caller.
 *       This function has multiple returns.
 ****************************************************************************/
PU8 sesGenericCreateAddtnlStatInfoPg( PTR_SES_PROCESS_DESC PtrSESProcess,
                                      PU32 PtrDiagPgSz,
                                      U32 SesTargetId )
{
    PTR_SES_ELEMENT_TYPE_LIST ptrElemType;
    PTR_SES_ELEMENT_LIST ptrElem;
    PTR_SES_ADDITIONAL_STATUS_INFO_DIAG_PAGE_HDR ptrAddtnlStatInfoPgHdr = NULL;
    PU8 ptrTempFrmBuf = NULL;
    PU8 ptrFrmBuf = NULL;
    U8  indexWithOverall = 0;
    U8  indexWithoutOverall = 0;

    /* Compute the size of the configuration diagnostic page of SES domain */
    U32 frameSz = sesGenericComputeAddtnlStatInfoPgFrameSize( PtrSESProcess,
                                                              SesTargetId );

    /* Allocate the buffer to copy the page */
    ptrFrmBuf = (PU8)calloc(1, frameSz);
    if( ptrFrmBuf == NULL)
    {
        return NULL;
    }
    *PtrDiagPgSz = frameSz;

    /* Assign the header fields of configuration diag page */
    ptrAddtnlStatInfoPgHdr = (PTR_SES_ADDITIONAL_STATUS_INFO_DIAG_PAGE_HDR)ptrFrmBuf;
    ptrAddtnlStatInfoPgHdr->PageCode = SES_ADDTNL_STAT_INFO_DIAG_PG;
    ptrAddtnlStatInfoPgHdr->GenCode = BYTE_SWAP(PtrSESProcess->GenerationCode);
    ptrAddtnlStatInfoPgHdr->PageLength = BYTE_SWAP_SHORT(frameSz - 4);

    /* Point to location to begin writing */
    ptrTempFrmBuf = ptrFrmBuf + sizeof(SES_ADDITIONAL_STATUS_INFO_DIAG_PAGE_HDR);

    /* An enclosure can support both, either, or neither DEVICE SLOT and ARRAY
     * DEVICE element types. Per SES rules, both element types need to be listed
     * before any other types. This ordering is determined by the "Supported
     * Elements" field of page EE04 of the XML. */

    /* If element is not visible to host, they are marked invalid here (and "not
     * installed" in page 2). This allows the visibility of an element to change
     * without changing the SES topology and generation code. */

    if( PtrSESProcess->PtrPrimEnclsr != NULL )
    {
        ptrElemType = PtrSESProcess->PtrPrimEnclsr->PtrElementTypes;

        while( ptrElemType != NULL )
        {
            /* Check whether any elements of this type are present */
            if( sesCountElementObjects(ptrElemType) > 0)
            {
                /* Account for the overall element index from page 2 */
                indexWithOverall++;

                switch( ptrElemType->ElementType )
                {
                    /* Additional Element Status only applies to device slots,
                     * array device slots and expanders */
                    case DEVICE_SLOT_ELEMENT:  /* These two cases are similar, so */
                    case ARRAY_DEVICE_ELEMENT: /* we handle them together.        */
                    {
                        /* Traverse all element objects of this type */
                        ptrElem = ptrElemType->PtrElementList;
                        while( ptrElem != NULL )
                        {
                            PTR_SES_ADTNL_STAT_INFO_DEVICE_ARRAY_DEVICE_PCIE ptrAdditionalStatusInfo;
                            PU8 ptrPortNums;

                            if ( ptrElemType->ElementType == DEVICE_SLOT_ELEMENT )
                            {
                                ptrAdditionalStatusInfo =
                                    &(((PTR_SES_DEVICE_ELEMENT)
                                        ptrElem->PtrElemDesc)->AddtnlStatInfo);
                                ptrPortNums = ((PTR_SES_DEVICE_ELEMENT)
                                        ptrElem->PtrElemDesc)->PtrPortNums;
                            }
                            else /* Otherwise, ARRAY_DEVICE_ELEMENT */
                            {
                                ptrAdditionalStatusInfo =
                                    &(((PTR_SES_ARRAY_DEVICE_ELEMENT)
                                        ptrElem->PtrElemDesc)->AddtnlStatInfo);
                                ptrPortNums = ((PTR_SES_ARRAY_DEVICE_ELEMENT)
                                        ptrElem->PtrElemDesc)->PtrPortNums;
                            }


                            ptrAdditionalStatusInfo->GenericHdrEIP1.Eiioe =
                                PtrSESProcess->Eiioe;

                            /* Assign the index */
                            if ( PtrSESProcess->Eiioe == SES_EIIOE_WITH_OVERALL_ALL  ||
                                 PtrSESProcess->Eiioe == SES_EIIOE_WITH_OVERALL_DEVICES )
                            {
                                ptrAdditionalStatusInfo->GenericHdrEIP1.ElemIndx =
                                        indexWithOverall;
                            }
                            else
                            {
                                ptrAdditionalStatusInfo->GenericHdrEIP1.ElemIndx =
                                        indexWithoutOverall;
                            }

                            indexWithOverall++;
                            indexWithoutOverall++;


                            /* Check if this element is visible to the host */
                            if( IS_SES_VISIBLE(ptrElem->TargetMask, SesTargetId) )
                            {
                                /* SES zoning and other access checks */
                                if ( (ptrElemType->PtrFunctions->PtrIsElementAccessibleFunc
                                       == NULL) ||
                                     (ptrElemType->PtrFunctions->PtrIsElementAccessibleFunc(
                                       ptrElem)) )
                                {
                                    sesPopulatePcieDevice( &ptrTempFrmBuf,
                                                           ptrAdditionalStatusInfo,
                                                           ptrPortNums );
                                }
                                else
                                {
                                    /*  Element access violation, so just set the
                                     *  INVALID bit to 1 and do not reveal any
                                     *  other data. */

                                    /* Copy the complete EIP header, which is needed by
                                     * tools to parse the frame correctly */
                                    memcpy( ptrTempFrmBuf, ptrAdditionalStatusInfo,
                                            sizeof( ptrAdditionalStatusInfo->
                                                    GenericHdrEIP1 ) );
                                    /* Set the INVALID bit */
                                    ((PTR_SES_ADDTNL_STATUS_INFO_GENERIC_HDR_EIP1)
                                      ptrTempFrmBuf)->Invalid = 1;

                                    ptrTempFrmBuf +=
                                        sizeof( ptrAdditionalStatusInfo->GenericHdrEIP1 )
                                        + sizeof( SES_ADDTNL_STATUS_INFO_PROTOCOL_SPECIFIC_DATA_PCIE )
                                        + ( sizeof( PTR_SES_NVME_PORT_DESCRIPTOR ) *
                                          ptrAdditionalStatusInfo->ProtocolSpecific.NumPorts );
                                }
                            }// end if(SesTargetId match)
                            else
                            {
                                /* Send blank (Invalid) elements for non-visible element */

                                memcpy( ptrTempFrmBuf, ptrAdditionalStatusInfo,
                                        sizeof( ptrAdditionalStatusInfo->
                                                GenericHdrEIP1 ) );

                                /* Set the INVALID bit */
                                ((PTR_SES_ADDTNL_STATUS_INFO_GENERIC_HDR_EIP1)
                                      ptrTempFrmBuf)->Invalid = 1;

                                ((PTR_SES_ADDTNL_STATUS_INFO_GENERIC_HDR_EIP1)
                                  ptrTempFrmBuf)->DescLen =
                                        (sizeof(SES_ADDTNL_STATUS_INFO_GENERIC_HDR_EIP1)
                                         - 1
                                         - OFFSETOF(SES_ADDTNL_STATUS_INFO_GENERIC_HDR_EIP1, DescLen));

                                ptrTempFrmBuf += sizeof( ptrAdditionalStatusInfo->GenericHdrEIP1 );
                            }

                            ptrElem = ptrElem->PtrNext;
                        } // end while(ptrElem)
                        break;
                    }
                    default:
                    {
                        /* Indexing must account for elements shown in page 0x2,
                         * even if they are not displayed in this page */
                        ptrElem = ptrElemType->PtrElementList;
                        while( ptrElem != NULL )
                        {
                            indexWithOverall++;
                            indexWithoutOverall++;
                            ptrElem = ptrElem->PtrNext;
                        }
                        break;
                    }
                } // end switch(elementType)
                ptrElemType = ptrElemType->PtrNext;
            }
            else
            {
                /* Nothing to do with this element type. Skip to the next one. */
                ptrElemType = ptrElemType->PtrNext;
                continue;
            }
        }// end while(ptrElemType)
    } // end if(primEnclsr)

    return ptrFrmBuf;
}


/**
 * @Name: sesPopulatePcieDevice()
 *
 * @Description: Populates the additional element status descriptor to the
 *               pointer provided, then advances the pointer to the byte
 *               following the descriptor.
 *
 * @param PPtrBuffer - Points to the buffer pointer. The buffer will be populated
 *                     with the descriptor and its pointer advanced.
 * @param PtrAdditionalStatusInfo - Points to the additional status info of the
 *                                  DEVICE or DEVICE ARRAY to be used.
 * @param PtrPortNums - Points to a list of switch port IDs associated with the
 *                      element.
 *
 * @note This function currently only supports direct-attached NVMe drives.
 *****************************************************************************/
static void sesPopulatePcieDevice(PU8 *PPtrBuffer,
        PTR_SES_ADTNL_STAT_INFO_DEVICE_ARRAY_DEVICE_PCIE PtrAdditionalStatusInfo,
        PU8 PtrPortNums )
{
    PTR_SES_ADTNL_STAT_INFO_DEVICE_ARRAY_DEVICE_PCIE ptrCopiedStatusData;
    U8 portIdx;
    PMG_SW_PORT_PROP pcieDsPortProp = {0};
    PMG_SW_PORT_PROP pcieHostPortProp = {0};

    /* Copy the header and additional status info data */
    memcpy(*PPtrBuffer, PtrAdditionalStatusInfo,
           sizeof(PtrAdditionalStatusInfo->GenericHdrEIP1) +
           sizeof(PtrAdditionalStatusInfo->ProtocolSpecific));
    /* Save pointer to the copied data */
    ptrCopiedStatusData = (PTR_SES_ADTNL_STAT_INFO_DEVICE_ARRAY_DEVICE_PCIE)*PPtrBuffer;
    ptrCopiedStatusData->ProtocolSpecific.VendorId = 0xFFFF; /* SES-defined default value */
    /* Increment the frame pointer past the portion just populated */
    (*PPtrBuffer) +=
        sizeof(PtrAdditionalStatusInfo->GenericHdrEIP1) +
        sizeof(PtrAdditionalStatusInfo->ProtocolSpecific);

    /* Populate ports */
    for (portIdx = 0; portIdx < PtrAdditionalStatusInfo->ProtocolSpecific.NumPorts; portIdx++)
    {
        U8         notAllPorts = FALSE;
        U16        pciBDF;
        U16        vendorId;
        U16        slotNum = PCI_CFG_PCIE_SLOT_CAP_PHYS_SLOT_NUM_MAX_VAL;
        PMG_STATUS status;
        SES_NVME_PORT_DESCRIPTOR portDesc = {0};

        /* Retrieve b/d/f and physical slot number.
         * If this call does not succeed, portDesc's validity bits default to
         * 'invalid'. */
        status = pmgiQueryDsPort( PtrPortNums[portIdx], &notAllPorts, &pciBDF, &slotNum, &vendorId );

        /* pmgiQueryDsPort API will not update slotNum variable when PMG_STATUS_INVALID_STATE,PMG_STATUS_NULL_PARAM
         * and PMG_STATUS_INVALID_PORT errors are returned. For other error and successful cases, a valid slot
         * number will be populated in the variable. So either valid slot number returned by pmgiQueryDsPort
         * or 0X1FFF is assigned to slot number of SES additional status page here. Unless INVALID bit is clear,
         * the slot number assigned here is not valid in the SES page.
         * SES Page 0xA protocol specific field DeviceSlotNum is only U8, so FW can only store U8
         */
        ptrCopiedStatusData->ProtocolSpecific.DeviceSlotNum = (U8)slotNum;

        /* Not All Ports = TRUE scenario:
         * 1. Below intDSP, Type0 Fn is presented and FW found MF presence, algorithm on finding MF presence
         *    is in pmgiQueryDsPort for Smart Mode, pmgiBswQueryDsPort in Base Mode.
         * 2. Below intDSP, external USP is found, set notAllPorts as FW not sure what will be present under
         *    external switch
         */
        ptrCopiedStatusData->ProtocolSpecific.NotAllPorts = (notAllPorts)? TRUE:FALSE;

        if ( status == PMG_STATUS_SUCCESS )
        {
            ptrCopiedStatusData->ProtocolSpecific.VendorId = vendorId;

            portDesc.BdfValid  = 1; /* Bus, Device, and Func nums are valid */
            portDesc.BusNum    = PCIE_TLP_RID_TO_BUS( pciBDF );
            portDesc.DeviceNum = PCIE_TLP_RID_TO_DEVICE( pciBDF );
            portDesc.FuncNum   = PCIE_TLP_RID_TO_FUNCTION( pciBDF );

            portDesc.PsnValid    = 1; /* Physical slot number is valid */
            portDesc.PhysSlotNum = slotNum;
        }
        else
        {
            /* Set INVALID bit to one to indicate that the protocol specific information
             * is invalid.
             * SES-4: The enclosure services process may set the INVALID bit to one
             * if the ELEMENT SATUS CODE field in the element status for the associated
             * element (see table 74) is set to Not Installed, ...
             */
            /* NOTE: For PCIE Switch Operation in Synthetic switch mode,
             *       INVALID Bit will not be set if a 1:1 mapping mode
             *       (physical slot to virtual slot) is enabled. This mode
             *       is enabled in XML using the FLAGS fields in Host Synthetic
             *       Configuration Page. When the 1:1 mapping mode is disabled,
             *       the INVALID bit will be set when there is no device installed.
             *
             *       In Base Switch Mode, the INVALID bit is never set since the
             *       slot is always assumed to be valid.
             */
            if( pmgiGetOperatingMode() == PMG_SW_MODE_BASE)
            {
                ptrCopiedStatusData->GenericHdrEIP1.Invalid = 0;
            }
            else
            {
                /* Failure to retrieve the DS Port or the Host Port Attributes
                 * will set the Invalid bit.
                 */
                ptrCopiedStatusData->GenericHdrEIP1.Invalid = 1;

                /* Query the DS Port Properties to get the assigned Host Port */
                if( pmgiQueryPortProp( PtrPortNums[portIdx], &pcieDsPortProp )
                                    == PMG_STATUS_SUCCESS )
                {
                    if( pmgiQueryPortProp( pcieDsPortProp.u.Ds.HostPortNum,
                                           &pcieHostPortProp ) == PMG_STATUS_SUCCESS )
                    {
                        if( pcieHostPortProp.u.Host.Flags & PMG_HOST_PORT_FLAG_ONE_TO_ONE )
                        {
                            ptrCopiedStatusData->GenericHdrEIP1.Invalid = 0;
                        }
                    }
                }
            }
        }

        /* Copy the port descriptor */
        memcpy( *PPtrBuffer, &portDesc, sizeof(portDesc) );
        /* Increment the frame pointer */
        (*PPtrBuffer) += sizeof(portDesc);
    } /* end for(portIdx) */
}
