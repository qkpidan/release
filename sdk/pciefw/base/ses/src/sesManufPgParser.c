/***************************************************************************
 *                                                                         *
 *  (c) 2008-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesManufPgParser.c
 *          Title:  SES manufacturing page parser implementation.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 11, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  01/16/24  GS    DCSG01639717: Added trace entry for SES status in SES element page parsing
 *  10/24/23  GS    DCSG01549165: Added support to improve robustness of SES element
 *                                page processing
 *  11/21/22  VP    DCSG01353691: Fix invalid access caused by SES enclosure
 *                                pointer not set to NULL after it was freed
 *  09/20/21  KD    DCSG01041569: Fixed ELID parse error
 *  05/28/21  VP    DCSG00966203: Redefine PMG_SW_MODE_BASE to refer to the new mode 2
 *                                to avoid conflicts during common A1/A2 source-base initiative
 *  03/23/21  KB    DCSG00930006: Atlas2- replace PMG_SW_MODE_BASE macro with
 *                                PMG_SW_MODE_BASE_WITH_FW for clarity
 *  06/23/20  JA    DCSG00227701: Populate number of elements for each element type
 *  04/25/20  JA    DCSG00118336: Change oemGetReportGeneralConfigDataPage to
 *                                oemGetEnclosureLogicalIdConfigPage
 *  10/15/19  SAN   PEXSW-1442: Fix incorrect element pointer indexing
 *  06/05/19  VP    PEXSW-1235: Fixed the byte-order for product revision in
 *                              the Enclosure Header.
 *  01/31/19  PU    PEXSW-906: Initialize local variables to pacify compiler
 *  02/06/18  BP    SCGCQ00997156: Removed expander element support.
 *  11/02/17  BP    SCGCQ01470849: Deactivated SAS Expander element.
 *  03/06/17  BP    SCGCQ01212526: Added base mode support to TargetMask.
 *  12/09/16  BP    SCGCQ01213755: Replaced SAS_ADDRESS struct with U64.
 *  11/07/16  BP    SCGCQ01092266: Updated error handling for enclosure ID.
 *  07/11/16  BP    SCGCQ01049474: Storing device data as PCIe type.
 *  06/09/16  KAM   SCGCQ01113420: Update SES page offset/length calculations
 *                                 and resolve issue populating element type.
 *  06/02/16  BP    SCGCQ01078981: Extended EIIOE field to two bits.
 *  05/11/16  BP    SCGCQ01040143: Cleaned up config page retrieval.
 *  04/26/16  BP    SCGCQ01049484: Added check for enabled elements. Updated
 *                                 terminology (phy to port, bay to slot).
 *  01/27/16  BP    SCGCQ01018937: Fixed memory use before allocation issue.
 *  01/18/16  BP    SCGCQ01013854: Added reading EIIOE setting from config page.
 *                                 Removed support for Cub legacy XML config page.
 *  12/17/15  DJG   SCGCQ00994779: Cleaned up malloc failure error handling.
 *  12/17/15  BP    SCGCQ00995324: Removed SES_DOWNLOAD_MICROCODE_DIAGE_PG #ifdef.
 *                                 Added clarifying comments regarding thresholds.
 *  12/09/15  BP    SCGCQ00983750: Added support for linked-list structs
 *                                 SES_ELEMENT_LIST & SES_ELEMENT_TYPE_LIST. Helper
 *                                 functions sesFreeElemList() and sesFreeElemTypeList() added
 *  11/20/15  BP    SCGCQ00954322: Using #defined constants instead of
 *                                 PtrElementsManufacturingPgId. Renamed SES_PARSER_ERROR
 *                                 to SES_PARSER_STATUS.
 *  11/11/15  BP    SCGCQ00949233: Reduced # of sub enclosures to one
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the functions to parse the SES manufacturing
 *  configuration page and create the coupling data structure.
 *-------------------------------------------------------------------------
 */

#include "sesGeneric.h"
#include "pmgApi.h"
#include "pci.h"
#include "sesTraceDebug.h"

extern SES_TOP_LEVEL_DRIVER_DOWNLOAD_MICROCODE gDownLoadMicrocodeTopLevelFunctions;

/* External declaration for the top level driver functions database */
extern const SES_TOP_LEVEL_DRIVER_DB gElementDriverDatabase[];


/**
 * @Name: sesFreeElemList()
 *
 * @Description: Deallocates a linked list of PTR_SES_ELEMENT_LIST elements.
 *               The elements' Text and Element Description fields are also
 *               deallocated.
 *
 * @param PPtrElementList - List to be deallocated
 *
 *****************************************************************************/
static void sesFreeElemList( PTR_SES_ELEMENT_LIST *PPtrElementList )
{
    PTR_SES_ELEMENT_LIST ptrNext, ptrCurrent = *PPtrElementList;

    while( ptrCurrent != NULL )
    {
        free( ptrCurrent->PtrElemDesc );
        free( ptrCurrent->PtrText );
        ptrNext = ptrCurrent->PtrNext;
        free( ptrCurrent );
        ptrCurrent = ptrNext;
    }
    *PPtrElementList = NULL;
}


/**
 * @Name: sesFreeElemTypeList()
 *
 * @Description: Deallocates a linked list of PTR_SES_ELEMENT_TYPE_LIST elements
 *               types. The elemnt types' Type Description field and element
 *               object linked list are also deallocated.
 *
 * @param PPtrElTypeList - List to be deallocated
 *
 *****************************************************************************/
static void sesFreeElemTypeList( PTR_SES_ELEMENT_TYPE_LIST *PPtrElTypeList )
{
    PTR_SES_ELEMENT_TYPE_LIST ptrNext, ptrCurrent = *PPtrElTypeList;

    while( ptrCurrent != NULL )
    {
        sesFreeElemList( &ptrCurrent->PtrElementList );
        free( ptrCurrent->PtrTypeDescTxt );
        ptrNext = ptrCurrent->PtrNext;
        free( ptrCurrent );
        ptrCurrent = ptrNext;
    }
    *PPtrElTypeList = NULL;
}

/**
 * @Name:   sesCalcNumElements()
 *
 * @Description: This function is called to read the SES pages and find the
 *               size of content. Based on the size of content the number of
 *               elements is calculated.
 *
 * @param PtrElemType - Pointer to the element type to be read and populated.
 * @param PageID - The page ID of the element type page being parsed.
 * @param PtrCalcNumElements - Pointer to calculated number of elements.
 *
 * @return Status specifying the success/error in reading the page.
 *
 *****************************************************************************/
static SES_PARSER_STATUS sesCalcNumElements(
        PTR_SES_ELEMENT_TYPE_LIST PtrElemType,
        U32 PageID,
        PU8 PtrCalcNumElements )
{
    U32 hdrTxtLen;
    PU8 ptrRead = NULL;
    ELEMENT_TYPE_CODE elementType;
    HALI_CFG_STATUS halStatus;
    SES_PARSER_STATUS sesStatus = SES_PARSER_SUCCESS;
    PTR_HALI_CFG_USER_PAGE ptrCfgPage = NULL;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_PAGE_VISIBLE_HEADER visibleHdr = {0};
    SES_LOG_ENTRY logString;
    char logMsg[ HALI_LOG_ENTRY_STRING_ARG_LEN ];
    U32 totalHdrLen;
    U32 totalHdrLenByteAlign;
    U32 sesElemDataLen;
    U32 sesElemDataLenByteAlign;
    U32 numPorts;
    U32 txtLen;
    U32 monCntrlLen;
    U8  peripheralConfigDataLen;
    U8 calcNumElem = 0;

    /* Initialization */
    *PtrCalcNumElements = 0;
    /* Read the config page with parameter PageID */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR;
    halStatus = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                     PageID,
                                     offsetRdFlag,
                                     (PU8)&visibleHdr,
                                     sizeof(HALI_CFG_PAGE_VISIBLE_HEADER),
                                     NULL );
    /* totalHdrLen represents the total header length which is size of visible header
     * along with the size of SES element header. It is initialized with size of visible header.
     */

    totalHdrLen = sizeof(HALI_CFG_PAGE_VISIBLE_HEADER);
    do
    {
        if( (halStatus == HALI_CFG_SUCCESS) || (halStatus == HALI_CFG_OVERFLOW) )
        {
            ptrCfgPage = haliMalloc( HALI_MEMORY_ID_IMEM, visibleHdr.PageLength );

            if( ptrCfgPage == NULL )
            {
                sesStatus = SES_PARSER_NO_MEM;
                break;
            }
            halStatus = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                                PageID,
                                                offsetRdFlag,
                                                (PU8)ptrCfgPage,
                                                visibleHdr.PageLength,
                                                NULL );
        }

        /* Check for successful config page read. If unsuccessful, add log entry for
         * the same. */
        if( (halStatus != HALI_CFG_SUCCESS) || (ptrCfgPage == NULL) )
        {
            /* Adding log as SES element page is unreadable */
            sprintf( logMsg, "Unable to read SES cfg pg (ID 0x%000X)", PageID );
            if( sesLogCreateEntry( &logString,
                                HALI_LOG_CLASS_WARNING,
                                SES_LOG_CATEGORY_MSG,
                                logMsg ) )
            {
                haliLogAddEntry( &logString );
            }
            sesStatus = SES_PARSER_NO_CONFIG_PAGE;
            break;
        }

        ptrRead = ptrCfgPage->PageData;
        /* Get the element type */
        elementType = (ELEMENT_TYPE_CODE)(*ptrRead);
        /* Increment read pointer and update totalHdrLen */
        ptrRead += SES_ELHDR_ELEMENT_TYPE_NUM_BYTES;
        totalHdrLen += SES_ELHDR_ELEMENT_TYPE_NUM_BYTES;
        /* Check for consistency present between page and parameter */
        if( elementType != PtrElemType->ElementType )
        {
            sesStatus = SES_PARSER_INCONSISTENT_TYPE_AND_PAGE;
            break;
        }

        /* Increment read pointer to get over num elements, update totalHdrLen */
        ptrRead += SES_ELHDR_NUM_ELEMENTS_NUM_BYTES;
        totalHdrLen += SES_ELHDR_NUM_ELEMENTS_NUM_BYTES;

        /* Read type descriptor text length */
        hdrTxtLen = (U32)(*ptrRead);

        /* Increment read pointer to get over descriptor text length, update totalHdrLen */
        ptrRead += SES_ELHDR_TEXT_DESC_LEN_NUM_BYTES;
        totalHdrLen += SES_ELHDR_TEXT_DESC_LEN_NUM_BYTES;

        /* Increment read pointer to get over the type descriptor string, update totalHdrLen */
        ptrRead += hdrTxtLen;
        totalHdrLen += hdrTxtLen;

        /* Get the peripheral data length and update totalHdrLen */
        peripheralConfigDataLen = *ptrRead;
        ptrRead += SES_ELHDR_PERIPHERAL_LEN_NUM_BYTES;
        totalHdrLen += SES_ELHDR_PERIPHERAL_LEN_NUM_BYTES;

        /* If peripheral data length is non-zero then add this in totalHdrLen */
        if( peripheralConfigDataLen > 0 )
        {
            /* Increment read pointer and update totalHdrLen */
            ptrRead += peripheralConfigDataLen;
            totalHdrLen += peripheralConfigDataLen;
        }

        /* If page contains only SES header return number of elements as zero */
        totalHdrLenByteAlign = ALIGN_BOUNDARY_P2(totalHdrLen, SES_ELEMENT_PAGE_BYTE_ALIGN);
        if(totalHdrLenByteAlign == visibleHdr.PageLength)
        {
            *PtrCalcNumElements = 0;
            break;
        }
        else if(totalHdrLenByteAlign > visibleHdr.PageLength)
        {
            /* Entry in this section means the SES page length is not
             * consistent with the actual contents in binary file. The
             * contents in SES element header for this page need to be verify.
             */
            SES_TRACE3_MACRO( HALI_TRACE_SEVERITY_ERROR,
                              SES_TRACE_STR_PAGE_LENGTH_ERR_HDR,
                              SES_TRACE_MASK_GENERAL,
                              PageID, visibleHdr.PageLength,
                              totalHdrLenByteAlign);
            sesStatus = SES_PARSER_MISMATCH_PAGE_SIZE_AND_PAGE_DATA;
            break;
        }

        /* Further reading the page to verify the SES element data.
         * sesElemDataLen represents the cumulative bytes of read SES element data. */
        /* Initialization*/
        sesElemDataLen = 0;
        while(1)
        {
            /* ptrRead is pointing to the object descriptor*/
            /* Increment the read pointer to get over the subenclosure ID */
            ptrRead += SES_ELE_SUB_ENCLSR_ID_NUM_BYTES;
            /* Add this in sesElemDataLen */
            sesElemDataLen += SES_ELE_SUB_ENCLSR_ID_NUM_BYTES;

            if( elementType == DEVICE_SLOT_ELEMENT   ||
                elementType == ARRAY_DEVICE_ELEMENT  ||
                elementType == CONNECTOR_ELEMENT )
            {
                /* Increment the read pointer to get over the data byte
                 * to check if all ports in the drive are connected
                 * to us. This is 0 for CONNECTOR. Update sesElemDataLen.
                */
                ptrRead += SES_ELE_NOT_ALL_PORTS_NUM_BYTES;
                sesElemDataLen += SES_ELE_NOT_ALL_PORTS_NUM_BYTES;

                /* Increment the read pointer to get over the device
                 * slot number data byte. Update sesElemDataLen */
                ptrRead += SES_ELE_DEVICE_SLOT_NUM_BYTES;
                sesElemDataLen += SES_ELE_DEVICE_SLOT_NUM_BYTES;

                /* Read the number of ports */
                numPorts = (U32) (*ptrRead);
                if(numPorts == 0)
                {
                    /* numPorts is zero means no ses element data. It occurs if no SES
                     * element data in page and default contents come from Mfg.xsd. */
                    /* Break the while loop */
                    break;
                }
                /* Increment the read pointer to get over the number of ports data byte */
                ptrRead += SES_ELE_NUM_PORTS_NUM_BYTES;
                sesElemDataLen += SES_ELE_NUM_PORTS_NUM_BYTES;

                /* Increment the read pointer to get over the read ports data bytes */
                ptrRead += numPorts;
                sesElemDataLen += numPorts;
            }
            else
            {   /* For non drive/connector type elements, Skip past the threshold data.
                 * Increment the read pointer and update sesElemDataLen.
                 */
                ptrRead += SES_ELE_THRESHOLD_DATA_NUM_BYTES;
                sesElemDataLen += SES_ELE_THRESHOLD_DATA_NUM_BYTES;
            }

            /* Get the text length of this element object */
            txtLen = *ptrRead;
            if(txtLen == 0)
            {
                /* text length zero means no ses element data. It occurs if no SES
                 * element data in page and default contents come from Mfg.xsd. */
                /* Break the while loop */
                break;
            }

            /* Increment the read pointer and update sesElemDataLen */
            ptrRead += SES_ELE_ELEM_TXT_LEN_NUM_BYTES;
            sesElemDataLen += SES_ELE_ELEM_TXT_LEN_NUM_BYTES;

            /* Increment the read pointer to get over the text data, update sesElemDataLen */
            ptrRead += txtLen;
            sesElemDataLen += txtLen;

            /* Read the number of monitoring and control bytes */
            monCntrlLen = (U32) (*ptrRead);

            /* Increment the read pointer and update sesElemDataLen */
            ptrRead += (monCntrlLen + SES_ELE_MON_CNTRL_DATA_LEN_NUM_BYTES);
            sesElemDataLen += (monCntrlLen + SES_ELE_MON_CNTRL_DATA_LEN_NUM_BYTES);

            if( elementType != DEVICE_SLOT_ELEMENT   &&
                elementType != ARRAY_DEVICE_ELEMENT  &&
                elementType != CONNECTOR_ELEMENT )
            {
                U32 commProtoInfoLen;

                /* Read the number of communication protocol info bytes */
                commProtoInfoLen = (U32) (*ptrRead);

                /* Increment the read pointer and update sesElemDataLen */
                ptrRead += (commProtoInfoLen +
                                SES_ELE_COMM_PROTO_INFO_LEN_NUM_BYTES);
                sesElemDataLen += (commProtoInfoLen +
                                     SES_ELE_COMM_PROTO_INFO_LEN_NUM_BYTES);
            }
            if((sesElemDataLen + totalHdrLen) <= visibleHdr.PageLength)
            {
                calcNumElem++;
                sesElemDataLenByteAlign = ALIGN_BOUNDARY_P2((sesElemDataLen + totalHdrLen), SES_ELEMENT_PAGE_BYTE_ALIGN);
                if(sesElemDataLenByteAlign == visibleHdr.PageLength)
                {
                    /* Hit the end of page: break the while loop */
                    break;
                }
            }
            else
            {
                /* Entry in this section means the SES page length is not
                 * consistent with the actual contents in binary file. The
                 * contents in SES element data for this page need to be verify.
                */
                SES_TRACE3_MACRO( HALI_TRACE_SEVERITY_ERROR,
                                  SES_TRACE_STR_PAGE_LENGTH_ERR_ELEM,
                                  SES_TRACE_MASK_GENERAL,
                                  PageID, visibleHdr.PageLength,
                                  (sesElemDataLen + totalHdrLen));

                /* Setting Num element is zero to avoid dirty read */
                calcNumElem = 0;
                sesStatus = SES_PARSER_MISMATCH_PAGE_SIZE_AND_PAGE_DATA;
                /* Break the while loop */
                break;
            }
        }
        /* End of while loop */
        *PtrCalcNumElements = calcNumElem;
    } while (0);
    /* Clean up */
    if( ptrCfgPage != NULL )
    {
        free(ptrCfgPage);  /* free in either success or fail case */
    }
    return sesStatus;
}


/**
 * @Name:   sesGenericParseElementPage()
 *
 * @Description: This function is called to parse the data for elements which
 *               have been classified as 'Generic' by the SES framework.
 *
 * @param PtrElemType - Pointer to the element type to be read and populated.
 * @param PageID - The page ID of the element type page being parsed.
 *
 * @return Status specifying the success/error in parsing the page.
 *
 *****************************************************************************/
static SES_PARSER_STATUS sesGenericParseElementPage(
        PTR_SES_ELEMENT_TYPE_LIST PtrElemType,
        U32 PageID )
{
    U32 hdrTxtLen;
    PU8 ptrRead = NULL;
    ELEMENT_TYPE_CODE elementType;
    HALI_CFG_STATUS halStatus;
    SES_PARSER_STATUS sesStatus = SES_PARSER_SUCCESS;
    PTR_HALI_CFG_USER_PAGE ptrCfgPage = NULL;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_PAGE_VISIBLE_HEADER visibleHdr = {0};
    SES_LOG_ENTRY logString;
    char logMsg[ HALI_LOG_ENTRY_STRING_ARG_LEN ];
    U8 calcNumElements = 0;

    /* Read the enclosure manufacturing page ID */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR;
    halStatus = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                     PageID,
                                     offsetRdFlag,
                                     (PU8)&visibleHdr,
                                     sizeof(HALI_CFG_PAGE_VISIBLE_HEADER),
                                     NULL );

    do
    {
        if( (halStatus == HALI_CFG_SUCCESS) || (halStatus == HALI_CFG_OVERFLOW) )
        {
            ptrCfgPage = haliMalloc( HALI_MEMORY_ID_IMEM, visibleHdr.PageLength );

            if( ptrCfgPage == NULL )
            {
                sesStatus = SES_PARSER_NO_MEM;
                break;
            }
            halStatus = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                             PageID,
                                             offsetRdFlag,
                                             (PU8)ptrCfgPage,
                                             visibleHdr.PageLength,
                                             NULL );
        }

        /* Check for successful config page read. If unsuccessful, add log entry for
         * the same and skip this SES element for further processing of other
         * SES elements. */
        if( (halStatus != HALI_CFG_SUCCESS) || (ptrCfgPage == NULL) )
        {
            /* Adding log as SES element page is unreadable */
            sprintf( logMsg, "SES cfg pg (ID 0x%000X) is unreadable", PageID );
            if( sesLogCreateEntry( &logString,
                                   HALI_LOG_CLASS_WARNING,
                                   SES_LOG_CATEGORY_MSG,
                                   logMsg ) )
            {
                haliLogAddEntry( &logString );
            }

            /* As the config page is unreadable for this SES element, we skip this
             * element to process other SES elements. */
            sesStatus = SES_PARSER_SUCCESS;
            break;
        }

        ptrRead = ptrCfgPage->PageData;

        /* Get the element type */
        elementType = (ELEMENT_TYPE_CODE)(*ptrRead);
        /* Increment read pointer */
        ptrRead += SES_ELHDR_ELEMENT_TYPE_NUM_BYTES;

        /* Check for consistency present between page and parameter */
        if( elementType != PtrElemType->ElementType )
        {
            sesStatus = SES_PARSER_INCONSISTENT_TYPE_AND_PAGE;
            break;
        }

        /* Set the control functions for this element type */
        PtrElemType->PtrFunctions = (PTR_SES_TOP_LEVEL_DRIVER_DB)
                                     &gElementDriverDatabase[(U32)elementType];

        /* Get the number of elements */
        PtrElemType->NumElements = *ptrRead;
        /* Increment read pointer */
        ptrRead += SES_ELHDR_NUM_ELEMENTS_NUM_BYTES;

        sesStatus = sesCalcNumElements( PtrElemType, PageID, &calcNumElements );

        if( sesStatus != SES_PARSER_SUCCESS )
        {
            SES_TRACE2_MACRO( HALI_TRACE_SEVERITY_ERROR,
                              SES_TRACE_STR_SES_PARSE_MFG_PAGE,
                              SES_TRACE_MASK_GENERAL,
                              sesStatus, PageID );

            if( (sesStatus == SES_PARSER_NO_CONFIG_PAGE) ||
                (sesStatus == SES_PARSER_MISMATCH_PAGE_SIZE_AND_PAGE_DATA) )
            {
                /* As the config page is unreadable for this SES element OR
                 * the page has some wrong entries in MFG.xml, we skip this
                 * element to process other SES elements. */
                sesStatus = SES_PARSER_SUCCESS;
            }

            break;
        }

        if (calcNumElements != (PtrElemType->NumElements))
        {
            /* The data in this page is inconsistent. Need to verify the contents in this page. */
            SES_TRACE1_MACRO( HALI_TRACE_SEVERITY_ERROR,
                              SES_TRACE_STR_SES_MFG_PAGE_ELEMENT,
                              SES_TRACE_MASK_GENERAL,
                              PageID );
            /* Update NumElements with value zero and skip parsing this page */
            PtrElemType->NumElements = 0;
            break;
        }

        /* Read type descriptor text length */
        hdrTxtLen = (U32)(*ptrRead);
        /* Increment read pointer */
        ptrRead += SES_ELHDR_TEXT_DESC_LEN_NUM_BYTES;

        /* Allocate 4-byte-aligned size memory for the type descriptor string.
         * Copy type descriptor string into the allocated memory. */
        PtrElemType->TypeDescHeader.TypeDescTxtLen = hdrTxtLen;
        PtrElemType->PtrTypeDescTxt = calloc(1, hdrTxtLen);
        if( PtrElemType->PtrTypeDescTxt == NULL )
        {
            sesStatus = SES_PARSER_NO_MEM;
            break;
        }
        memcpy( PtrElemType->PtrTypeDescTxt, ptrRead, hdrTxtLen );
        /* Increment read pointer */
        ptrRead += hdrTxtLen;

        /* Currently we support a single subenclosure */
        PtrElemType->TypeDescHeader.SubEnclsrId = 0;

        /* Populate the element type in the descriptor */
        PtrElemType->TypeDescHeader.Type = (U8)elementType;

        /* The TypeDescHeader.NumElem field will not be poulated at this time. It is
         * computed and populated when needed to account for host visibility. */

        /* The read pointer will point to the overall configuration area.
         * Read the length first. Is data exists and a function is registered
         * for the type make the call. */
        PtrElemType->PeripheralConfigDataLen = *ptrRead;
        /* Increment the read pointer */
        ptrRead += SES_ELHDR_PERIPHERAL_LEN_NUM_BYTES;

        if( PtrElemType->PeripheralConfigDataLen > 0 )
        {
            /* If there is an overall init function for the element type, use it */
            if( PtrElemType->PtrFunctions->PtrOverallInitFunc != NULL )
            {
                PtrElemType->PtrFunctions->PtrOverallInitFunc( ptrRead );
            }
            /* Increment read pointer */
            ptrRead += PtrElemType->PeripheralConfigDataLen;
        }

        /* Check if there are objects of this element type */
        if( PtrElemType->NumElements > 0 )
        {
            U32 elemIdx;
            PTR_SES_ELEMENT_LIST ptrElem = NULL;

            for (elemIdx = 0; elemIdx < PtrElemType->NumElements; elemIdx++)
            {
                U32 sizeStruct = 0;
                U32 monCntrlLen;
                PU8 ptrElementObjectDesc = NULL;

                /* Allocate a new element */
                if( PtrElemType->PtrElementList == NULL )
                {
                    /* This is the first iteration of the loop, so we start
                     * a new list for the element type */
                    ptrElem = calloc(1, sizeof(SES_ELEMENT_LIST));
                    PtrElemType->PtrElementList = ptrElem;
                }
                else
                {
                    ptrElem->PtrNext = calloc(1, sizeof(SES_ELEMENT_LIST));
                    ptrElem = ptrElem->PtrNext;
                }

                if( ptrElem == NULL)
                {
                    sesStatus = SES_PARSER_NO_MEM;
                    break;
                }
                ptrElem->PtrParent = PtrElemType;

                if (pmgiGetOperatingMode() == PMG_SW_MODE_BASE)
                {
                    /* Default host mask as visible to all hosts because only
                     * one host exists in base mode. */
                    ptrElem->TargetMask = SES_TARGETMASK_ANY;
                }
                else
                {
                    /* Default host mask as invisible to all hosts until actual
                     * visibility status is queried later. */
                    ptrElem->TargetMask = SES_TARGETMASK_NONE;
                }

                switch( elementType )
                {
                    case DEVICE_SLOT_ELEMENT:
                        sizeStruct = sizeof(SES_DEVICE_ELEMENT);
                        break;

                    case ARRAY_DEVICE_ELEMENT:
                        sizeStruct = sizeof(SES_ARRAY_DEVICE_ELEMENT);
                        break;

                    case CONNECTOR_ELEMENT:
                        sizeStruct = sizeof(SES_CONNECTOR_ELEMENT);
                        break;

                    case POWER_SUPPLY_ELEMENT:
                        sizeStruct = sizeof(SES_POWER_SUPPLY_ELEMENT);
                        break;

                    case TEMP_SENSOR_ELEMENT:
                        sizeStruct = sizeof(SES_TEMP_SENSE_ELEMENT);
                        break;

                    case VOLTAGE_SENSOR_ELEMENT:
                        sizeStruct = sizeof(SES_VOLTAGE_SENSE_ELEMENT);
                        break;

                    case CURRENT_SENSOR_ELEMENT:
                        sizeStruct = sizeof(SES_CURRENT_SENSE_ELEMENT);
                        break;

                    case UPS_ELEMENT:
                        sizeStruct = sizeof(SES_UPS_ELEMENT);
                        break;

                    case ENCLOSURE_ELEMENT:
                        sizeStruct = sizeof(SES_ENCLOSURE_ELEMENT);
                        break;

                    case COOLING_ELEMENT:
                        sizeStruct = sizeof(SES_COOLING_ELEMENT);
                        break;

                    case ESCE_ELEMENT:
                        sizeStruct = sizeof(SES_ESCE_ELEMENT);
                        break;

                    default:
                        sesStatus = SES_PARSER_UNSUPPORTED_ELEM_TYPE;
                        break;
                }

                /* Break out early if the default statement above was triggered */
                if( sesStatus != SES_PARSER_SUCCESS )
                {
                    break;
                }

                /* Allocate the element type specific structure for the element object */
                ptrElem->PtrElemDesc = calloc(1, sizeStruct);
                if( ptrElem->PtrElemDesc == NULL )
                {
                    sesStatus = SES_PARSER_NO_MEM;
                    break;
                }

                /* Store the pointer to the object descriptor. This will be
                 * passed to initialization routine for the object. */
                ptrElementObjectDesc = ptrRead;

                /* Read the subenclosure ID for element object */
                ptrElem->SubEnclsrId = *ptrRead;
                /* Increment the read pointer */
                ptrRead += SES_ELE_SUB_ENCLSR_ID_NUM_BYTES;

                if( elementType == DEVICE_SLOT_ELEMENT   ||
                    elementType == ARRAY_DEVICE_ELEMENT  ||
                    elementType == CONNECTOR_ELEMENT )
                {
                    U32 notAllPorts, index, deviceSlotNum;
                    PU32 ptrNumPorts = NULL;
                    PU8 *pPtrPortList = NULL;
                    PTR_SES_ADTNL_STAT_INFO_DEVICE_ARRAY_DEVICE_PCIE ptrAddStatInfo = NULL;

                    switch( elementType )
                    {
                        case DEVICE_SLOT_ELEMENT:
                            ptrNumPorts = &(((PTR_SES_DEVICE_ELEMENT)
                                        ptrElem->PtrElemDesc))->NumPorts;
                            pPtrPortList = &(((PTR_SES_DEVICE_ELEMENT)
                                        ptrElem->PtrElemDesc))->PtrPortNums;
                            ptrAddStatInfo = &(((PTR_SES_DEVICE_ELEMENT)
                                        ptrElem->PtrElemDesc))->AddtnlStatInfo;
                            break;

                        case ARRAY_DEVICE_ELEMENT:
                            ptrNumPorts = &(((PTR_SES_ARRAY_DEVICE_ELEMENT)
                                        ptrElem->PtrElemDesc))->NumPorts;
                            pPtrPortList = &(((PTR_SES_ARRAY_DEVICE_ELEMENT)
                                        ptrElem->PtrElemDesc))->PtrPortNums;
                            ptrAddStatInfo = &(((PTR_SES_ARRAY_DEVICE_ELEMENT)
                                        ptrElem->PtrElemDesc))->AddtnlStatInfo;
                            break;

                        case CONNECTOR_ELEMENT:
                            ptrNumPorts = &(((PTR_SES_CONNECTOR_ELEMENT)
                                        ptrElem->PtrElemDesc))->NumPorts;
                            pPtrPortList = &(((PTR_SES_CONNECTOR_ELEMENT)
                                        ptrElem->PtrElemDesc))->PtrPortNums;
                            break;

                        default:
                            /* This line is unreachable due to the previous if
                             * statement */
                            break;
                    }

                    /* Read data byte to check if all ports in the drive are connected
                     * to us. This is 0 for CONNECTOR.  */
                    notAllPorts = (U32) (*ptrRead);
                    /* Increment the read pointer */
                    ptrRead += SES_ELE_NOT_ALL_PORTS_NUM_BYTES;

                    /* Read the slot number */
                    deviceSlotNum = (U32) (*ptrRead);
                    /* Increment the read pointer */
                    ptrRead += SES_ELE_DEVICE_SLOT_NUM_BYTES;

                    /* Read the number of ports */
                    *ptrNumPorts = (U32) (*ptrRead);
                    /* Increment the read pointer */
                    ptrRead += SES_ELE_NUM_PORTS_NUM_BYTES;

                    /* Allocate memory for the port list for the element object */
                    *pPtrPortList = calloc( *ptrNumPorts, sizeof(*pPtrPortList[0]) );
                    if( *pPtrPortList == NULL )
                    {
                        sesStatus = SES_PARSER_NO_MEM;
                        break;
                    }

                    /* Assign the port number(s) to the list of ports */
                    for( index = 0 ; index < *ptrNumPorts ; index++ )
                    {
                        (*pPtrPortList)[index] = ptrRead[index];
                    }
                    /* Increment the read pointer */
                    ptrRead += *ptrNumPorts;

                    if( elementType == CONNECTOR_ELEMENT )
                    {
                        /* These details only apply to the CONNECTOR element */
                        PTR_SES_CONNECTOR_ELEMENT ptrSESConnectorElement =
                            ((PTR_SES_CONNECTOR_ELEMENT)ptrElem->PtrElemDesc);

                        /* One connector element stands for each physical link */
                        ptrSESConnectorElement->ElementSpecificStatBits.ConnectorPhysicalLink = 0;

                        /* Assign the connector type */
                        ptrSESConnectorElement->ElementSpecificStatBits.ConnectorType =
                            notAllPorts >> SES_NOT_ALL_PORTS_NUM_BITS;

                        /* Store the Slot No associated with the CONNECTOR */
                        ptrSESConnectorElement->SlotNum = deviceSlotNum;
                    }
                    else /* ARRAY DEVICE and DEVICE ELEMENT */
                    {
                        /* Don't allocate the port status list at this time. It will
                         * be generated dynamically when page A is requested. */
                        ptrAddStatInfo->PtrPortStatusList = NULL;

                        /* Store the number of ports */
                        ptrAddStatInfo->ProtocolSpecific.NumPorts = *ptrNumPorts;
                        if( ( notAllPorts & SES_NOT_ALL_PORTS ) == SES_NOT_ALL_PORTS )
                        {
                            ptrAddStatInfo->ProtocolSpecific.NotAllPorts = 1;
                        }

                        /* Assign all the additional status info page data that is
                         * static and does not change */
                        ptrAddStatInfo->ProtocolSpecific.ProtocolType =
                            SES_PCIE_PROTOCOL_TYPE;
                        ptrAddStatInfo->ProtocolSpecific.DeviceSlotNum = (U8)deviceSlotNum;
                        /* Default Vendor ID to unreported. This will be dynamically
                         * repopulated when page 0xA is reported. */
                        ptrAddStatInfo->ProtocolSpecific.VendorId = 0xFFFF;
                        /* The serial number field is filled with ASCII spaces. This
                         * may change if the PCIe manager API offers a way to
                         * retrieve the serial number in the future. */
                        memset( ptrAddStatInfo->ProtocolSpecific.SerialNum,
                                ' ',
                                sizeof(ptrAddStatInfo->ProtocolSpecific.SerialNum) );
                        /* The model number field is filled with ASCII spaces. */
                        memset( ptrAddStatInfo->ProtocolSpecific.ModelNum,
                                ' ',
                                sizeof(ptrAddStatInfo->ProtocolSpecific.ModelNum) );

                        /* Assign the header info, which is also static */
                        ptrAddStatInfo->GenericHdrEIP1.DescLen =
                            (sizeof(SES_NVME_PORT_DESCRIPTOR) * *ptrNumPorts)
                            + sizeof(ptrAddStatInfo->ProtocolSpecific)
                            + (sizeof(ptrAddStatInfo->GenericHdrEIP1) - 1
                               - OFFSETOF(SES_ADDTNL_STATUS_INFO_GENERIC_HDR_EIP1, DescLen));
                        ptrAddStatInfo->GenericHdrEIP1.Invalid = 0;
                        ptrAddStatInfo->GenericHdrEIP1.EIP = 1;
                        ptrAddStatInfo->GenericHdrEIP1.ProtoIdent = SES_PCIE_PROTOCOL;
                    }
                }
                else
                {   /* For non drive/connector type elements */
                    /* Skip past the threshold data. For non-supported types, they
                     * are merely reserved fields. For supported types, they will be
                     * loaded in as part of the element's initialization via
                     * PtrInitFunc(). For example, temperature sensor thresholds are
                     * loaded via sesGenericInitializeTempSensorElement(), which is
                     * that element's PtrInitFunc. Consequently, we skip the
                     * threshold data here. */
                    ptrRead += SES_ELE_THRESHOLD_DATA_NUM_BYTES;
                }

                /* Get the text length of this element object */
                ptrElem->TxtLen = *ptrRead;
                /* Increment the read pointer */
                ptrRead += SES_ELE_ELEM_TXT_LEN_NUM_BYTES;

                /* Allocate 4-byte-aligned memory for the string.
                 * Copy string into the allocated memory. */
                ptrElem->PtrText = calloc( 1 , ptrElem->TxtLen );
                if( ptrElem->PtrText == NULL )
                {
                    sesStatus = SES_PARSER_NO_MEM;
                    break;
                }
                memcpy( ptrElem->PtrText, ptrRead, ptrElem->TxtLen );
                /* Increment the read pointer to get over the text data */
                ptrRead += ptrElem->TxtLen;

                if( PtrElemType->PtrFunctions->PtrInitFunc != NULL )
                {
                    /* Invoke the initialization function for this element type */
                    PtrElemType->PtrFunctions->PtrInitFunc( ptrElementObjectDesc,
                                                            ptrElem );
                }

                /* Read the number of monitoring and control bytes */
                monCntrlLen = (U32) (*ptrRead);
                /* Increment the read pointer */
                ptrRead += (monCntrlLen + SES_ELE_MON_CNTRL_DATA_LEN_NUM_BYTES);

                if( elementType != DEVICE_SLOT_ELEMENT   &&
                    elementType != ARRAY_DEVICE_ELEMENT  &&
                    elementType != CONNECTOR_ELEMENT )
                {
                    U32 commProtoInfoLen;

                    /* Read the number of communication protocol info bytes */
                    commProtoInfoLen = (U32) (*ptrRead);
                    /* Increment the read pointer */
                    ptrRead += (commProtoInfoLen +
                                SES_ELE_COMM_PROTO_INFO_LEN_NUM_BYTES);
                }
            } // end for(elemIdx)
        } // end if(numElements)
    } while (0);

    /* Clean up */
    if( ptrCfgPage != NULL )
    {
        free(ptrCfgPage);  /* free in either success or fail case */
    }
    return sesStatus;
}


/**
 * @Name:   sesGenericParseManufacturingConfigData()
 *
 * @Description: This function is called to parse the
 *             manufacturing configuration SES page. The
 *             function parses the page and creates the coupling
 *             data structure. For each element object the
 *             function calls the 'Initialize' routine supplied
 *             by the top level device driver of the element
 *             type, if any.
 *
 * @param PtrSESProcess - Pointer to SES process instance of the manufacturing
 *                        SES page.
 *
 * @return Status specifying the success/error in parsing the page.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericParseManufacturingConfigData(
            PTR_SES_PROCESS_DESC PtrSESProcess )
{
    U32 idx, count;
    U32 lenSupportedDiagPages;
    U32 totalTxtLen = 0;
    BOOL supportedPgDataPresent;
    PU8 ptrRead;
    U8 timeTicks[2];
    PU8 ptrSupportedList = NULL;
    U32 numSupported;
    HALI_CFG_STATUS halStatus;
    PTR_HALI_CFG_USER_PAGE ptrCfgPage = NULL;
    U16 padBytes;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_PAGE_VISIBLE_HEADER visibleHdr = {0};
    SES_PARSER_STATUS sesStatus = SES_PARSER_SUCCESS;

    /* Initialize PtrPrimEnclsr for error handling */
    PtrSESProcess->PtrPrimEnclsr = NULL;

    /* Read the enclosure manufacturing page ID */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR;

    halStatus = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                     SES_MFG_PAGE_ID_ENCLOSURE,
                                     offsetRdFlag,
                                     (PU8)&visibleHdr,
                                     sizeof(HALI_CFG_PAGE_VISIBLE_HEADER),
                                     NULL );

    do
    {
        if( (halStatus == HALI_CFG_SUCCESS) || (halStatus == HALI_CFG_OVERFLOW) )
        {
            ptrCfgPage = haliMalloc( HALI_MEMORY_ID_IMEM, visibleHdr.PageLength );
            if( ptrCfgPage == NULL )
            {
                sesStatus = SES_PARSER_NO_MEM;
                break;
            }

            halStatus = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                             SES_MFG_PAGE_ID_ENCLOSURE,
                                             offsetRdFlag,
                                             (PU8)ptrCfgPage,
                                             visibleHdr.PageLength,
                                             NULL );
        }

        if( (halStatus != HALI_CFG_SUCCESS) || (ptrCfgPage == NULL) )
        {
            /* Log when SES cfg page is not found / not readable */
            SES_LOG_ENTRY logString;
            char logMsg[ HALI_LOG_ENTRY_STRING_ARG_LEN ];

            sprintf( logMsg, "SES cfg pg (ID %000X) is unreadable",
                     SES_MFG_PAGE_ID_ENCLOSURE );
            if( sesLogCreateEntry( &logString,
                                    HALI_LOG_CLASS_WARNING,
                                    SES_LOG_CATEGORY_MSG,
                                    logMsg ) )
            {
                haliLogAddEntry( &logString );
            }

            sesStatus = SES_PARSER_NO_CONFIG_PAGE;
            break;
        }

        ptrRead = ptrCfgPage->PageData;

        /* Allocate all the SESEnclosure objects for the subenclosures */
        PtrSESProcess->PtrPrimEnclsr = calloc( 1, sizeof(SES_SUB_ENCLOSURE_DESC) );
        if( PtrSESProcess->PtrPrimEnclsr == NULL)
        {
            sesStatus = SES_PARSER_NO_MEM;
            break;
        }

        /* Currently the SES framework supports only a single subenclosure, so we
         * hardcode this to 1 */
        PtrSESProcess->NumSubEnclosure = 1;

        /* Read the time period of status update */
        timeTicks[0] = *ptrRead;
        timeTicks[1] = *(ptrRead + 1);
        PtrSESProcess->TimePeriodInTicksStatusUpdate = (*((PU16)timeTicks));
        /* Increment the read pointer */
        ptrRead += SES_CFG_STATUS_UPDATE_INTERVAL_NUM_BYTES;

        /* Get the number of supported types */
        numSupported = (U32)(*ptrRead);
        /* Increment the read pointer */
        ptrRead += SES_CFG_NUM_SUPPORTED_TYPES_NUM_BYTES;

        /* Place a pointer to mark the supported types list */
        ptrSupportedList = ptrRead;
        /* Increment the read pointer */
        ptrRead += numSupported;

        /* Parse the data for the subenclosure.
         * Strictly speaking, this if statement isn't necessary (we checked this
         * earlier already), but it's left here as a placeholder for if we later
         * have multiple subenclosures and want to iterate through them. */
        if( PtrSESProcess->PtrPrimEnclsr != NULL )
        {
            U32 supportIdx;
            U32 temp;
            U32 vendorSpecificInfoSz;
            U32 sesPageId = 0;
            HALI_MFG_CONFIG_ELI        mfgCfgEnclLogicalId;
            HALI_MFG_CONFIG_MFG_INFO   mfgCfgManufacturingInfo;
            HALI_CFG_STATUS            cfgStatus;
            PTR_SES_ELEMENT_TYPE_LIST  ptrElemType = NULL;
            PTR_SES_SUB_ENCLOSURE_DESC ptrSubenclsr = PtrSESProcess->PtrPrimEnclsr;

            /* Initialize the download microcode context for the subenclosure */
            memset( &ptrSubenclsr->DownloadMicrocodeContext, 0,
                    sizeof(ptrSubenclsr->DownloadMicrocodeContext) );
            ptrSubenclsr->DownloadMicrocodeContext.DownLoadMicroCodeStatusDesc.MaxSizeMicroCode
                              = BYTE_SWAP( haliFlashGetRegionSize( HALI_FLASH_FIRMWARE_COPY_1 ) );
            /* Update pointer to notify the platform of completion of the microcode
             * download */
            ptrSubenclsr->DownloadMicrocodeContext.PtrUseDownloadedMicrocode
                = gDownLoadMicrocodeTopLevelFunctions.PtrUseDownloadedMicrocode;
            /* Update the pointer to download and flash microcode with the
             * platform dependent top level function */
            ptrSubenclsr->DownloadMicrocodeContext.PtrDownLoadMicroCodeValidateAndFlash
                = gDownLoadMicrocodeTopLevelFunctions.PtrDownLoadMicroCodeValidateAndFlash;
            if( ptrSubenclsr->DownloadMicrocodeContext.PtrDownLoadMicroCodeValidateAndFlash
                == NULL )
            {
                sesStatus = SES_PARSER_NO_DOWNLOAD_MICROCODE_TOP_LEVEL_FUNCTION;
                break;
            }
            /* Update pointer to validate the mode of download */
            ptrSubenclsr->DownloadMicrocodeContext.PtrIsModeSupported =
                gDownLoadMicrocodeTopLevelFunctions.PtrValidateMode;


            /* Parse all the data for each of the Element types supported */
            for( supportIdx = 0 ; supportIdx < numSupported ; supportIdx++ )
            {
                if( ptrElemType == NULL )
                {
                    /* This is the first iteration of the loop, so we start
                     * a new list for the subenclosure */
                    ptrElemType = calloc( 1, sizeof(SES_ELEMENT_TYPE_LIST ));
                    ptrSubenclsr->PtrElementTypes = ptrElemType;
                }
                else
                {
                    ptrElemType->PtrNext = calloc( 1, sizeof(SES_ELEMENT_TYPE_LIST) );
                    ptrElemType = ptrElemType->PtrNext;
                }
                if( ptrElemType == NULL)
                {
                    sesFreeElemTypeList( &ptrSubenclsr->PtrElementTypes );
                    sesStatus = SES_PARSER_NO_MEM;
                    break;
                }

                ptrElemType->ElementType = (ELEMENT_TYPE_CODE)ptrSupportedList[supportIdx];

                /* Determine the page ID */
                switch( ptrElemType->ElementType )
                {
                    case SES_MFG_PAGE_ID_DEVICE_SLOT:
                        sesPageId = SES_MFG_PAGE_ID_DEVICE_SLOT;
                        break;

                    case ARRAY_DEVICE_ELEMENT:
                        sesPageId = SES_MFG_PAGE_ID_ARRAYDEVICE;
                        break;

                    case POWER_SUPPLY_ELEMENT:
                        sesPageId = SES_MFG_PAGE_ID_POWER_SUPPLY;
                        break;

                    case COOLING_ELEMENT:
                        sesPageId = SES_MFG_PAGE_ID_COOLING;
                        break;

                    case TEMP_SENSOR_ELEMENT:
                        sesPageId = SES_MFG_PAGE_ID_TEMPERATURE_SENSOR;
                        break;

                    case VOLTAGE_SENSOR_ELEMENT:
                        sesPageId = SES_MFG_PAGE_ID_VOLTAGE_SENSOR;
                        break;

                    case CURRENT_SENSOR_ELEMENT:
                        sesPageId = SES_MFG_PAGE_ID_CURRENT_SENSOR;
                        break;

                    case UPS_ELEMENT:
                        sesPageId = SES_MFG_PAGE_ID_UPS;
                        break;

                    case ENCLOSURE_ELEMENT:
                        sesPageId = SES_MFG_PAGE_ID_ENCLOSURE_ELMNT;
                        break;

                    case CONNECTOR_ELEMENT:
                        sesPageId = SES_MFG_PAGE_ID_CONNECTOR;
                        break;

                    case ESCE_ELEMENT:
                        sesPageId = SES_MFG_PAGE_ID_ESCE_ELEMENT;
                        break;

                    default:
                        /* An unsupported element type was encountered */
                        sesFreeElemTypeList(&ptrSubenclsr->PtrElementTypes);
                        sesStatus = SES_PARSER_UNSUPPORTED_ELEM_TYPE;
                        break;
                }
                /* Break out early if the default statement above was triggered */
                if( sesStatus != SES_PARSER_SUCCESS )
                {
                    break;
                }

                /* Parse the manufacturing page of element type */
                sesStatus = sesGenericParseElementPage( ptrElemType, sesPageId );
                if( sesStatus != SES_PARSER_SUCCESS )
                {
                    SES_TRACE2_MACRO( HALI_TRACE_SEVERITY_ERROR,
                              SES_TRACE_STR_SES_PARSE_ELEM_PAGE,
                              SES_TRACE_MASK_GENERAL,
                              sesStatus, sesPageId );
                    sesFreeElemTypeList( &ptrSubenclsr->PtrElementTypes );
                    break;
                }
                totalTxtLen += ptrElemType->TypeDescHeader.TypeDescTxtLen;
            }

            ptrSubenclsr->EnclosureHeader.NumProc = 1;       /* one SES process */
            ptrSubenclsr->EnclosureHeader.RltvProcId = 1;    /* first SES process */
            /* The EnclosureHeader.NumElemHdrs field will not be poulated at this
             * time. It is computed and populated when needed in order to account for
             * host visibility. */

            /* Get the enclosure logical ID */
            /* The return value of this call isn't used because mfgCfgEnclLogicalId is
             * still populated with a good default value if the page retrieval fails */
            (void)oemGetEnclosureLogicalIdConfigPage( &mfgCfgEnclLogicalId,
                                                      sizeof(mfgCfgEnclLogicalId) );

            /* Store the high enclosure logical identifier. Note that the enclosure
             * logical ID is stored in little endian format, so the value in the 'Low'
             * field of the U64 variable 'EnclosureLogicalId' actually needs to be the
             * higher bytes of the logical identifier. */
            temp = BYTE_SWAP( mfgCfgEnclLogicalId.EnclosureLogicalId.Field.Low );
            memcpy( &ptrSubenclsr->EnclosureHeader.EnclsrLogicId.byte[0 + sizeof(U32)],
                    &temp, sizeof(U32) );
            /* Store the low enclosure logical identifier. Note that the enclosure
             * logical ID is stored in little endian format, so the value in the 'High'
             * field of the U64 variable 'EnclosureLogicalId' actually needs to be the
             * lower bytes of the logical identifier. */
            temp = BYTE_SWAP( mfgCfgEnclLogicalId.EnclosureLogicalId.Field.High );
            memcpy( &ptrSubenclsr->EnclosureHeader.EnclsrLogicId.byte[0],
                    &temp, sizeof(U32) );

            /* Get the enclosure vendor ID */
            cfgStatus = oemGetManufacturingInfoPage( &mfgCfgManufacturingInfo,
                                                     sizeof(mfgCfgManufacturingInfo) );
            if( cfgStatus != HALI_CFG_SUCCESS )
            {
                sesStatus = SES_PARSER_NO_CONFIG_PAGE;
                break;
            }
            memcpy( ptrSubenclsr->EnclosureHeader.EnclsrVendorId.byte,
                    mfgCfgManufacturingInfo.VendorID,
                    sizeof(BYTE8) );
            /* Get the enclosure product ID */
            memcpy( ptrSubenclsr->EnclosureHeader.PrdtId.byte,
                    mfgCfgManufacturingInfo.ProductID,
                    sizeof(BYTE16) );

            /* Get the enclosure product revision level. No need to swap
             * the byte-order because it is already in big-endian format as expected
             * by Standard INquiry and SES Diagnostic Config pages. */
            memcpy( ptrSubenclsr->EnclosureHeader.PrdtRevLvl.byte,
                    &(mfgCfgManufacturingInfo.ProductRevLevel), sizeof(BYTE4) );

            /* Get vendor specific info size */
            vendorSpecificInfoSz = (U32)(*ptrRead);
            /* Increment read pointer */
            ptrRead += SES_CFG_VENDOR_SPECIFIC_DATA_LEN_NUM_BYTES;

            /* Get number of bytes to pad up to 4-byte boundary */
            padBytes = MOD_BY_4( 4 - MOD_BY_4(vendorSpecificInfoSz) );

            /* Allocate 4-byte-aligned memory for the vendor specific info.
             * Copy vendor specific info into the allocated memory. */
            ptrSubenclsr->PtrVendorSpecInfo = calloc( 1, vendorSpecificInfoSz + padBytes );
            if( ptrSubenclsr->PtrVendorSpecInfo == NULL )
            {
                sesFreeElemTypeList( &ptrSubenclsr->PtrElementTypes );
                sesStatus = SES_PARSER_NO_MEM;
                break;
            }
            memcpy( ptrSubenclsr->PtrVendorSpecInfo, ptrRead, vendorSpecificInfoSz );
            /* Increment the read pointer */
            ptrRead += vendorSpecificInfoSz;

            ptrSubenclsr->EnclosureHeader.SubEnclsrId = 0;

            /* The DescLen is the length of the full enclosure description, including
             * vendor info, less everything prior to EnclsrLogicId per SES spec */
            ptrSubenclsr->EnclosureHeader.DescLen =
                sizeof(SES_ENCLOSURE_DESC_CONFIG_PAGE)
                + vendorSpecificInfoSz + padBytes
                - OFFSETOF(SES_ENCLOSURE_DESC_CONFIG_PAGE, EnclsrLogicId);
        }

        supportedPgDataPresent = FALSE;
        lenSupportedDiagPages = 0;

        lenSupportedDiagPages = (U32)*ptrRead | ( (U32)*(ptrRead + 1) << 8 );
        /* Increment read pointer to point to supported pages list */
        ptrRead += SES_CFG_NUM_SUPPORTED_DIAG_PAGE_NUM_BYTES;

        /* We can support up to 256 diagnostic pages */
        if( ( lenSupportedDiagPages >= 1 ) && ( lenSupportedDiagPages <= 256 ) )
        {
            supportedPgDataPresent = TRUE;
        }

        if( supportedPgDataPresent )
        {
            /* Supported config pages data is available */

            /* Store the supported pages array */
            PtrSESProcess->PtrSupportedPages =
                                malloc( lenSupportedDiagPages * sizeof(U8) );
            if( PtrSESProcess->PtrSupportedPages == NULL )
            {
                sesStatus = SES_PARSER_NO_MEM;
                break;
            }
            memcpy( PtrSESProcess->PtrSupportedPages,
                    ptrRead,
                    lenSupportedDiagPages );
            PtrSESProcess->NumOfSupportedPages = lenSupportedDiagPages;

            /* Enable implemented diag pages as per cfg */
            for( idx = 0; idx < lenSupportedDiagPages; idx++ )
            {
                sesEnableSupportedPage( ptrRead[idx] );
            }
            /* Increment the read pointer */
            ptrRead += lenSupportedDiagPages;
        }
        else
        {
            /* Enable all implemented diag pages as a default */
            sesEnableAllSupportedPages();
        }

        /* Load the EIIOE setting for page 0xA */
        PtrSESProcess->Eiioe = *ptrRead;
        ptrRead += SES_CFG_EIIOE_NUM_BYTES;

        /* Allocate the buffer to store the strings of all the elements in this SES
         * domain */
        PtrSESProcess->PStringBuf = (PU8)calloc( 1, totalTxtLen );
        if( PtrSESProcess->PStringBuf == NULL )
        {
            sesStatus = SES_PARSER_NO_MEM;
            break;
        }

        /* Ensure that DEVICE SLOT and ARRAY DEVICE elements are not simultaneously
         * enabled. Dragon supports one type or the other, but not both at once, for
         * its multi-host virtual slots. */
        count = 0;
        for( idx = 0 ; idx < numSupported ; idx++ )
        {
            if ( (ELEMENT_TYPE_CODE)ptrSupportedList[idx] == DEVICE_SLOT_ELEMENT ||
                 (ELEMENT_TYPE_CODE)ptrSupportedList[idx] == ARRAY_DEVICE_ELEMENT )
            {
                count++;
            }
        }
        if ( count > 1 )
        {
            /* Multiple element types are enabled that the device doesn't support
             * concurrently. */
            sesStatus = SES_PARSER_CONCURRENT_ELEM_TYPE_UNSUPPORTED;
            break;
        }
    } while (0);

    if( ptrCfgPage != NULL )
    {
        free( ptrCfgPage );
    }

    /* Release primary enclosure buffer */
    if( sesStatus != SES_PARSER_SUCCESS )
    {
        if( PtrSESProcess->PtrPrimEnclsr != NULL )
        {
            free( PtrSESProcess->PtrPrimEnclsr );
            PtrSESProcess->PtrPrimEnclsr   = NULL;
            PtrSESProcess->NumSubEnclosure = 0;
        }
    }

    return sesStatus;
}
