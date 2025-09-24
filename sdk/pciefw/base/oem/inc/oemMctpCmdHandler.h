/***************************************************************************
 *                                                                         *
 *  (c) 2017 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name: oemMctpCmdHandler.c
 *          Title: OEM Command layer handler header file
 *     Programmer: Vishwanath Hosur Mayi Gowda
 *  Creation Date: June 21, 2017
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  09/07/17  VHM   SCGCQ01233853: Defined prototype of Set and Get MCTP vendor ID APIs
 *                                 to support OEM defined messages.
 *  06/23/17  VHM   SCGCQ01233847: Initial version for MCTP command handlers.
 *
 *
 * Description
 * ------------
 * This header file provide a common interface for all MCTP related commands.
 *
 *-----------------------------------------------------------------------------
 */
     
#ifndef _OEM_MCTP_CMD_HANDLER_H_
#define _OEM_MCTP_CMD_HANDLER_H_

#include "haliApi.h"
#include "mctpMain.h"


/*
 * Enumeration of the OEM specific MCTP Command
 */
typedef enum _OEM_MCTP_CMD_ENUM
{
    OEM_MCTP_CMD_GET_MCTP_VERSION        = 0x01, /* Get the version number of this MCTP derived protocol */
    OEM_MCTP_CMD_INVALID                 = 0xFF, /* Invalid OEM command */
} OEM_MCTP_CMD_ENUM;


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
void oemMctpSetVendorId( U32 BindingType, U16 VendorId );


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
U16 oemMctpGetVendorId( U32 BindingType );


/**
 * @Name:   oemMctpMsgHandlerVersion()
 *
 * @Description: This function handles MCTP command for obtaining MCTP version.
 *
 * @param[in] PtrCtx  MCTP Message context
 * @param[in] PtrRequest  MCTP request message
 *
 * @return  Status of the Command response transmit.
 *
 *****************************************************************************/
U32 oemMctpMsgHandlerVersion( PTR_MCTPMSG_CTX PtrCtx, PTR_MCTP_MSG PtrRequest );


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
U32 oemMctpMsgCmdHandler( U16 VendorID, const U8 CmdCode, PTR_MCTPMSG_CTX PtrCtx, PTR_MCTP_MSG PtrRequest );


#endif

