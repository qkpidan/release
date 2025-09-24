/***************************************************************************
 *                                                                         *
 *  (c) 2017-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  oemPcieVdmEcho.c
 *          Title:  Implmentation file for the PCIe VDM Echo sample handler
 *     Programmer:  Sam Abu-Nassar
 *  Creation Date:  June 02, 2017
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  03/21/19  KF    PEXSW-1045: Fix Coverity CID 22352- Array compare not useful
 *  01/31/19  PU    PEXSW-906: Fixed uninitialized variable compiler warnings
 *  07/18/17  VHM   SCGCQ01235876: Changed oemPcieVdmEchoCallback() as per the
 *                  new function pointer prototype.
 *  06/02/17  SAN   SCGCQ01356742: Initial version
 *
 *
 * Description
 * ------------
 *  This file contains the PCIe VDM Echo registration and callback handler
 *  functions. This is a sample to demonstrate OEM VDM handling.
 *
 *-------------------------------------------------------------------------
 */

#include "oemPcieVdmEcho.h"
#include "oemTraceDebug.h"
#include "pmgApi.h"



/**
 *
 * @Name: oemPcieVdmEchoRegister()
 *
 * @Description: Sample function to demonstrate registration of a callback
 *               function for reception of PCIe Vendor-Defined Message (VDM).
 *               The callback function is expected to implement an ECHO reply
 *               by returning a copy of the received payload back to the sender.
 *
 * @return HALI_PCIE_STATUS_SUCCESS on success or a HALI_PCIE_STATUS error code otherwise
 *
 * @note The HiNT corporation (owned by Broadcom/PLX Technology) vendor ID (3388h)
 *       is used for this specific echo message. This guarantees no conflict with
 *       other IDs.
 *
 *****************************************************************************/
HALI_PCIE_STATUS oemPcieVdmEchoRegister( void )
{
    HALI_PCIE_STATUS haliStatus;

    /* The registration function works by PCIe message code.  Since VDMs support
     * two types of message (TYPE_0 & TYPE_1), we must register for both.
     */

    /* Register callback handler for receiving our desired VDM Type 0 messages */
    haliStatus = haliPCIeMsgRxRegister( PCIE_MSG_CODE_VENDOR_TYPE_0,
                                        PCI_VENDOR_ID_HINT,
                                        oemPcieVdmEchoCallback );

    if (haliStatus != HALI_PCIE_STATUS_SUCCESS)
    {
        /* VDM Type 0 registration failed */
        OEM_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            OEM_TRACE_STR_VDM_ECHO_REGISTER_ERR,
            OEM_TRACE_MASK_GENERAL,
            0, haliStatus
            );
    }
    else
    {
        /* Register callback handler for receiving our desired VDM Type 1 messages */
        haliStatus = haliPCIeMsgRxRegister( PCIE_MSG_CODE_VENDOR_TYPE_1,
                                            PCI_VENDOR_ID_HINT,
                                            oemPcieVdmEchoCallback );

        if (haliStatus != HALI_PCIE_STATUS_SUCCESS)
        {
            /* VDM Type 1 registration failed */
            OEM_TRACE2_MACRO(
                HALI_TRACE_SEVERITY_ERROR,
                OEM_TRACE_STR_VDM_ECHO_REGISTER_ERR,
                OEM_TRACE_MASK_GENERAL,
                1, haliStatus
                );
        }
    }

    return haliStatus;
}



/**
 *
 * @Name: oemPcieVdmEchoCallback()
 *
 * @Description: Sample callback function to handle receipt of PCIe Vendor-Defined
 *               Message (VDM) using HiNT PCI vendor ID (3388h). The function will
 *               implement an ECHO reply by returning a corresponding VDM to the
 *               sender, containin a copy of the payload in the received VDM.
 *
 * @param PtrMsg Pointer to the received PCIe TLP message.
 * @param PayloadBytes The payload size in bytes
 *
 *****************************************************************************/
void oemPcieVdmEchoCallback( PTR_HALI_PCIE_MSG_RX_TLP PtrMsg, U32 PayloadBytes )
{
    U8                  msgCode;
    U16                 targetBDF;
    PU32                ptrHdrDw;
    BOOL                boolStatus;
    PMG_SW_PORT_PROP    portProp;
    HALI_PCIE_STATUS    haliStatus;
    HAL_PCIE_MSG_TX_VDM vdmReply;


    /* Assume success */
    boolStatus = TRUE;
    targetBDF = 0; // Pacify Compiler Warning

    /* Set a DWord pointer to PCIe TLP header */
    ptrHdrDw = (PU32) PtrMsg->TlpHeader;

    /* Extract message code (DW1[7:0]) */
    msgCode = (U8)ptrHdrDw[1];

    OEM_TRACE3_MACRO(
        HALI_TRACE_SEVERITY_INFO,
        OEM_TRACE_STR_VDM_ECHO_RX_TLP,
        OEM_TRACE_MASK_GENERAL,
        (msgCode == PCIE_MSG_CODE_VENDOR_TYPE_0) ? 0 : 1,
        (U16)(ptrHdrDw[2] >> 0), // Vendor ID
        (U16)(ptrHdrDw[2] >> 16) // Target BDF
        );

    /* Verify this is a VDM echo message by checking Vendor ID (DW2[15:0]) */
    if ( (U16)ptrHdrDw[2] != PCI_VENDOR_ID_HINT )
    {
        boolStatus = FALSE;
    }
    else if ( ((ptrHdrDw[0] >> 24) & PCIE_TLP_TYPE_MSG_ROUTING_MASK) !=
                                            PCIE_TLP_TYPE_MSG_ROUTE_BY_ID )
    {
        /* Only VDMs routed by ID (DW0[26:24]=2) are supported */
        boolStatus = FALSE;
    }
    else if ( PayloadBytes > HALI_PCIE_MSG_TLP_MAX_PAYLOAD_SIZE )
    {
        /* Make sure we don't exceed our max allowed payload size for the reply */
        boolStatus = FALSE;
    }
    else
    {
        /* Target ID is in DW2[31:16] */
        targetBDF = (U16)(ptrHdrDw[2] >> 16);

        // For SSW mode, verify incoming port is a host port & has an MPT assigned
        if (pmgiGetOperatingMode() == PMG_SW_MODE_SMART_SWITCH)
        {
            if ( pmgiQueryPortProp( PtrMsg->SrcPortNum, &portProp ) != PMG_STATUS_SUCCESS)
            {
                boolStatus = FALSE;
            }
            else if (portProp.Type != PMG_SW_PORT_TYPE_HOST)
            {
                boolStatus = FALSE;
            }
            else if (portProp.u.Host.MptEpMask == 0)
            {
                boolStatus = FALSE;
            }

            /* NOTE: The target BDF is currently assumed to be one of the MPT
             * endpoints in the host heirarchy. This is not currently verified.
             */
        }
    }

    if (boolStatus == FALSE)
    {
        /* If this a TYPE_0 VDM, treat as UR per PCIe if unsupported */
        if (msgCode == PCIE_MSG_CODE_VENDOR_TYPE_0)
        {
            /* An unsupported TYPE_0 VDM is treated as an Unsupported Request (UR)
             * per PCIe spec. This means the TLP is handled per PCIe error handling
             * rules, which could include things like sending a PCIe Non-Fatal
             * error message, setting AER error event, etc. This handling, however,
             * is beyond the scope of this sample & the VDM is just discarded.
             **/
        }

        OEM_TRACE0_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            OEM_TRACE_STR_VDM_ECHO_RX_ERR,
            OEM_TRACE_MASK_GENERAL
            );
    }
    else
    {
        /* Send a reply VDM back to sender with a copy of the payload */
        memset( &vdmReply, 0, sizeof(HAL_PCIE_MSG_TX_VDM) );

        /* Set the reply VDM properties */
        vdmReply.DstPort     = PtrMsg->SrcPortNum;
        vdmReply.RequesterId = targetBDF;
        vdmReply.VendorId    = PCI_VENDOR_ID_HINT;
        vdmReply.PayloadSize = PayloadBytes;

        /* VDM reply targets sender, which is ReqID from Rx TLP (DW1[31:16]) */
        vdmReply.TargetId = (U16)(ptrHdrDw[1] >> 16);

        /* Use same VDM message code type received in reply */
        vdmReply.VdmType = msgCode;

        /* Copy the original payload to reply, including header DW3 */
        vdmReply.VendorDefined = ptrHdrDw[3];
        if (PayloadBytes != 0)
        {
            memcpy( vdmReply.Payload, &PtrMsg->TlpPayload[0], PayloadBytes );
        }

        OEM_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_INFO,
            OEM_TRACE_STR_VDM_ECHO_TX_REPLY,
            OEM_TRACE_MASK_GENERAL,
            (msgCode == PCIE_MSG_CODE_VENDOR_TYPE_0) ? 0 : 1
            );

        /* Send the VDM reply */
        haliStatus = haliPCIeVdmSend( &vdmReply );
        if (haliStatus != HALI_PCIE_STATUS_SUCCESS)
        {
            /* ERROR - Unable to send VDM reply message */
            OEM_TRACE1_MACRO(
                HALI_TRACE_SEVERITY_ERROR,
                OEM_TRACE_STR_VDM_ECHO_TX_REPLY_ERR,
                OEM_TRACE_MASK_GENERAL,
                haliStatus
                );
        }
    }
}
