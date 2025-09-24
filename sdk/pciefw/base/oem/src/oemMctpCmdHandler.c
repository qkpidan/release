/***************************************************************************
 *                                                                         *
 *  (c) 2017 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name: oemMctpCmdHandler.c
 *          Title: OEM Command layer handler
 *     Programmer: Vishwanath Hosur Mayi Gowda
 *  Creation Date: June 21, 2017
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  09/07/17  VHM   SCGCQ01233853: Define Set and Get MCTP vendor ID APIs
 *                                 to support OEM defined messages.
 *  06/23/17  VHM   SCGCQ01233847: Initial version for MCTP command handlers.
 *
 *
 * Description
 * ------------
 * This source file and the corresponding header file provide a common
 * interface for all MCTP related commands.
 *
 *-----------------------------------------------------------------------------
 */

#include "oemMctpCmdHandler.h"
#include "oemTraceDebug.h"

/**
 * @Name: oemMctpSetVendorId()
 *
 * @Description: This is an oem routine for setting a Vendor ID to support the
 *               vendor defined message type(0x7E).
 *
 * @param[in]    VendorId     - Vendor ID to be set.
 * @param[in]    BindingType -  Binding can be I2C/SMBus or PCIe VDM
 *
 *****************************************************************************/
void oemMctpSetVendorId( U32 BindingType, U16 VendorId )
{
    mctpMsgSetVendorId( BindingType, VendorId );
}


/**
 * @Name: oemMctpGetVendorId()
 *
 * @Description: This is an OEM routine for getting a Vendor ID to support the
 *               vendor defined message type(0x7E).
 *
 * @param[in]   BindingType -  Binding can be I2C/SMBus or PCIe VDM
 * @return      Returns the vendor ID based on the binding
 *
 *****************************************************************************/
U16 oemMctpGetVendorId( U32 BindingType )
{
    U16 vendorId;

    vendorId = mctpMsgGetVendorId( BindingType );

    return vendorId;
}


/**
 * @Name:   oemMctpMsgHandlerVersion()
 *
 * @Description: This function handles MCTP vendor defined command for obtaining MCTP version
 *               supported by the SDK.
 *
 * @param[in]  PtrCtx       MCTP Message context
 * @param[in]  PtrRequest   MCTP request message
 *
 * @return     Status of the Command response transmit.
 *
 *****************************************************************************/
U32 oemMctpMsgHandlerVersion( PTR_MCTPMSG_CTX PtrCtx, PTR_MCTP_MSG PtrRequest )
{
    MCTP_MSG_VERSION msgVer;
    U16 replyLen= 0;

    msgVer.u.Bits.Major = LSI_SCS_MCTP_VER_MAJOR;
    msgVer.u.Bits.Minor = LSI_SCS_MCTP_VER_MINOR;
    msgVer.u.Bits.Unit  = LSI_SCS_MCTP_VER_UNIT;
    msgVer.u.Bits.Dev   = LSI_SCS_MCTP_VER_DEV;

    if( (PtrCtx->ResponseLen ) > 0 )
    {
        memcpy( PtrCtx->PtrReply, &msgVer, MIN( PtrCtx->ResponseLen, sizeof( msgVer ) ) );
        replyLen += sizeof(msgVer);
    }

    /* Send the reply */
    return ( mctpMsgPreReply( replyLen, PtrCtx ) );
}


/**
 * @Name:   oemMctpMsgCmdHandler()
 *
 * @Description: This function invokes command handler for the MCTP OEM defined commands.
 *
 * @param[in]  VendorID     Vendor ID of the OEMs
 * @param[in]  CmdCode      Command code for which the handler has to be invoked.
 * @param[in]  PtrCtx       MCTP Message context
 * @param[in]  PtrRequest   MCTP request message
 *
 * @return     Status of the Command response transmit.
 *
 * @note       This handler wil be called for all the non LSI Vendor ID(0x1000) for the
 *             MCTP VDM message type (0x7E)
 ******************************************************************************************/
U32 oemMctpMsgCmdHandler( U16 VendorID, const U8 CmdCode, PTR_MCTPMSG_CTX PtrCtx, PTR_MCTP_MSG PtrRequest )
{
    U32 retStatus;

    /* OEM can use this vendor Id to invoke handler for sepecific command code.
     * oemMctpGetVendorId() and oemMctpSetVendorId() can be used to get and set 
     * the OEM specific vendor ID.
     */
    VendorID = VendorID;

    switch( CmdCode )
    {
        case OEM_MCTP_CMD_GET_MCTP_VERSION:
        {
            retStatus = oemMctpMsgHandlerVersion( PtrCtx, PtrRequest);
            break;
        }
        default:
            OEM_TRACE3_MACRO( HALI_TRACE_SEVERITY_ERROR,
                              OEM_TRACE_STR_MCTP_CMD_NOT_HANDLED,
                              OEM_TRACE_MASK_GENERAL,
                              VendorID, CmdCode, PtrCtx->AppMsgTag );
            retStatus = MCTP_STATUS_NOT_HANDLED;
            break;
    }

     return retStatus;
}

