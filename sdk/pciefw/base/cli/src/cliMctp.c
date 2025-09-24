/***************************************************************************
 *                                                                         *
 *  (c) 2017-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliMctp.c
 *          Title:  Command line interface - Mctp CLI source file
 *     Programmer:  Vishwanath Hosur Mayi Gowda
 *  Creation Date:  Oct 11, 2017
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  11/03/22  PRV  DCSG01352552: Use OEM function for MCTP page read
 *  02/03/22  KB   DCSG01078506: Fix compilation issue on argument validation
 *  01/21/22  VP   DCSG01122035: Update CLI cmds for argument validation
 *  12/29/21  MS   DCSG01108067: Updated config page reads calls and page numbers
 *  12/23/21  KB   DCSG01101836: Read config pages to get MCTP info as headers
 *                               in obshim INC directory are not accessible
 *  10/29/21  KB   DCSG01070402: Enable MCTP CLI for OOB based MCTP-I2C. Support
 *                               for PCIe VDM would be enabled when PCIe VDM code
 *                               is checked in.
 *  02/25/21  KB   DCSG00916663: Display MCTP CLI help when "mctp" is typed in CLI
 *  02/07/21  KB   DCSG00832103: Added MCTP over I2C command support
 *  01/18/21  KB   DCSG00382639: Revert DCSG00382637 as now I2C has its own CLI
 *  01/06/21  MS   DCSG00382631: Added MCTP command support
 *  12/28/20  KB   DCSG00382637: Use I2C Channel 5 as slave for MCTP/I2C test harness
 *  12/09/20  MS   DCSG00382633: Added function for printing MCTP response over PCIe VDM
 *  08/01/19  SAN  PEXSW-1362: Use new TIME() conversion macro
 *  03/19/19  PRV  PEXSW-994: Fix CID 22348 and 22340 Dereference after null check
 *  01/31/19  PU   PEXSW-906: Add Check for NULL after malloc in cliMctpCmdProcess
 *  07/26/17  VHM  SCGCQ01473057: Initial version for Atlas MCTP
 *
 * Description
 * ------------
 *  This file defines MCTP related CLI commands and functions
 *
 *-----------------------------------------------------------------------------
 */

#include "cliMctp.h"
#include "fwTraceDebug.h"

/* Buffer length received */
#define CLI_MCTP_RX_BUF_LEN                 ( 64 )
/* Max MCTP response time */
#define  MCTP_MAX_RESPONSE_TIME_IN_MSEC     ( 10 )
/* MCTP Header size for PCIe VDM and SMBus */
#define CLI_MCTP_TLP_HDR_DWORDS             ( 4 )
#define CLI_MCTP_SMBUS_HDR_BYTES            ( 8 )
/* MCTP Loopback test: request sent to internal MCTP module  */
#define MCTP_PCI_INT_TEST_PORT              ( 150 )

/* Number of retries that a ISTWI command should be performed upon failure  */
#define CLI_MCTP_ISTWI_RETRIES                            ( 8 )
/* Wait time between ISTWI retries. Default 5msec. */
#define CLI_MCTP_ISTWI_RETRY_WAIT_TIME_IN_MSEC            ( 5 )

/*Calculate Byte count value for the Header */
#define MCTP_I2C_PUT_PHY_HDR_BYTE_COUNT(MctpPktSize)      ((MctpPktSize) - sizeof(MCTP_I2C_PHY_MEDIUM_HDR_PAYLOAD) + 1)

/* Macro to check if a MCTP binding type is enabled */
#define MCTP_BINDING_TYPE_ENABLED                       (0x01)

/*
 * CLI command for performing MCTP loopback test
 * This test command sends MCTP requests based on I2C/SMBUS or PCIe VDM binding
 */
const CLI_CMD_INFO gCliMctpReqRspCmd =    {
                                "mctp",
                                "    MCTP Request Command    mctp <Binding Type(D)> <Binding Param(D)>\r\n"
                                "                                 req <Message(H)> <LoopCnt(D)>\r\n"
                                "                            - Binding Type:\r\n"
                                "                              I2C/SMBus = 1 PCIe VDM = 2\r\n"
                                "                            - Parameter as per Binding Type:\r\n"
                                "                              I2C/SMBus: 0-7 Valid ISTWI Channel\r\n"
                                "                                (It must be other channel loopbacked\r\n"
                                "                                 to the channel in MCTP ISTWI cfg page)\r\n"
                                "                              PCIe VDM: 0-127 Valid Switch Port number\r\n"
                                "                                (Enter port number 150 for PCIe internal\r\n"
                                "                                loopback test using I2C channel)\r\n"
                                "                            - Message:\r\n"
                                "                                Must be in Hex stream\r\n"
                                "                            - LoopCnt:\r\n"
                                "                                Number of times a request test to run\r\n"
                                "                                Minimum loop count is 1 and maximum is 100\r\n"
                                "                            Example:\r\n"
                                "                                mctp 1 5 req 0f0aab010506c8008001010a 1\r\n"
                                "                                mctp 2 12 req 7200000cc000007f040cb41ac8090101008001010b 1\r\n"
                                "    MCTP Command Select     mctp <Binding Type(D)> <Binding Param(D)>\r\n"
                                "                                 cmd <CmdNum(D)> <LoopCnt(D)> <RequestorId(H)> <TargetId(H)>\r\n"
                                "                            - Binding Type:\r\n"
                                "                              I2C/SMBus = 1 PCIe VDM = 2\r\n"
                                "                            - Parameter as per Binding Type:\r\n"
                                "                              I2C/SMBus: 0-7 Valid ISTWI Channel\r\n"
                                "                                (It must be other channel loopbacked\r\n"
                                "                                 to the channel in MCTP ISTWI cfg page)\r\n"
                                "                              PCIe VDM: 0-127 Valid Switch Port number\r\n"
                                "                                (Enter port number 150 for PCIe internal\r\n"
                                "                                loopback test using I2C channel)\r\n"
                                "                            - CmdNum: Enter request command number\r\n"
                                "                                1) Set Endpoint ID\r\n"
                                "                                2) Get Endpoint ID\r\n"
                                "                                4) Get MCTP Version Support\r\n"
                                "                                5) Get Message Type Support\r\n"
                                "                                6) Get Vendor Defined Message Support\r\n"
                                "                                0) Run all the supported commands\r\n"
                                "                            - LoopCnt:\r\n"
                                "                                Number of times a request test to run\r\n"
                                "                                Minimum loop count is 1 and maximum is 100\r\n"
                                "                            - RequestorId (PCIe only):\r\n"
                                "                                BDF of the managed endpoint sending the message.\r\n"
                                "                            - TargetId (PCIe only):\r\n"
                                "                                BDF that is the physical address of the target endpoint\r\n"
                                "                            Example:\r\n"
                                "                                mctp 1 5 cmd 2 5\r\n"
                                "                                mctp 2 12 cmd 2 5 0002 040c\r\n",
                                5,
                                7,
                                cliMctpCmdProcess
                            };


/*
 * This array holds all Mctp CLI commands.
 */
static const CLI_CMD_INFO *sPtrCliMctpCmdList[] = {
                                                       /* Mctp Istwi verify */
                                                       &gCliMctpReqRspCmd,
                                                  };

static HALI_ISTWI_ADDRESS sCliMctpAddress;
static HALI_ISTWI_ADDRESS sAtlasSlaveAddr;

static PU8                sPtrCliMctpRxBuf = NULL;
static PU8                sPtrCliMctpRegisterBuf = NULL;

/* store Requestor BDF and Target BDF information */
U16 gReqId = 0, gTarId = 0;


/**
 * @Name:   cliMctpInit()
 *
 * @Description: This function initializes MCTP test harness. It allocates
 *               memory buffers and registers slave ISTWI channels for
 *               receiving MCTP test commands.
 * @param[in]    PtrCliCmdList - Pointer to the CLI Command List
 *               structure.
 *****************************************************************************/
void cliMctpInit( PTR_CLI_CMD_LIST PtrCliCmdList )
{
    U16 inx;
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    do
    {
        /* No. of entries in sPtrCliMctpCmdList */
        const U16 cmdCount = sizeof(sPtrCliMctpCmdList)/sizeof(sPtrCliMctpCmdList[0]);

        /* Traverse through the list and register all commands with CLI core */
        for( inx = 0; inx < cmdCount; inx++ )
        {
            cliRegisterCommand( sPtrCliMctpCmdList[inx]->PtrCmdName,
                                sPtrCliMctpCmdList[inx]->PtrOneLineHelp,
                                sPtrCliMctpCmdList[inx]->MinArgCount,
                                sPtrCliMctpCmdList[inx]->MaxArgCount,
                                sPtrCliMctpCmdList[inx]->PtrToFunCall,
                                PtrCliCmdList );
        }
        /* ISTWI MCTP CLI environment creation */
        sCliMctpAddress.Addr1.Byte = MCTPCLI_TEST_I2C_ADDRESS;

        /* Allocate memory for buffer used by Istwi Slave */
        if( NULL == sPtrCliMctpRegisterBuf )
        {
            sPtrCliMctpRegisterBuf = (PU8)haliCalloc(HALI_MEMORY_ID_IMEM, 1, (CLI_MCTP_RX_BUF_LEN) * sizeof(U8));
            if( NULL == sPtrCliMctpRegisterBuf )
            {
                FW_TRACE0_MACRO( HALI_TRACE_SEVERITY_ERROR,
                                 FW_TRACE_STR_MCTPCLI_REG_BUF_ALLOC_FAIL,
                                 FW_TRACE_MASK_GENERAL );
                cliStatus = CLI_STATUS_FAILED;
                break;
            }
        }
        /*
         * Allocate memory for Rx channel buffer
         */
        if( NULL == sPtrCliMctpRxBuf )
        {
            sPtrCliMctpRxBuf = (PU8)haliCalloc(HALI_MEMORY_ID_IMEM, 1, (CLI_MCTP_RX_BUF_LEN) * sizeof(U8));
            if( NULL == sPtrCliMctpRxBuf )
            {
                FW_TRACE0_MACRO( HALI_TRACE_SEVERITY_ERROR,
                                 FW_TRACE_STR_MCTPCLI_RX_BUF_ALLOC_FAIL,
                                 FW_TRACE_MASK_GENERAL );
                cliStatus = CLI_STATUS_FAILED;
                break;
            }
        }

    }while(0);

    if( cliStatus == CLI_STATUS_FAILED )
    {
        if( NULL != sPtrCliMctpRxBuf )
        {
            free( sPtrCliMctpRxBuf );
        }

        if( NULL != sPtrCliMctpRegisterBuf )
        {
            free( sPtrCliMctpRegisterBuf );
        }
    }
}


/**
 * @Name:   cliMctpPcieTestPrintRsp()
 *
 * @Description: Print response packet payload if request was sent and response is expected.
 *
 * @param[in]   PtrPkt  Pointer to a response packet.
 * @param[in]   PktLen  Packet length
 * @param[in]   PtrSessionInfo  Pointer to the CLI session information structure.
 *
 *
 *******************************************************************************************/
VOID cliMctpPcieTestPrintRsp(void * PtrPkt, U32 PktLen, PTR_CLI_SESSION_INFO PtrSessionInfo)
{
    U32 index;
    PU32 rspData = (PU32)PtrPkt;

    /*
     * Print the received response
     */
    fprintf(&(PtrSessionInfo->OutFileHandle),"\r\nReceived response data \r\n--------------\r");
    for( index = 0; index < PktLen/4 ; index++ )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r [%08x]\r\n", SWAP_BYTES_IN_U32( (U32)rspData[index] ) );
    }
}


/**
 * @Name:   cliMctpVerifyRsp()
 *
 * @Description: Verifies Response packet/payload as per command number
 *
 * @param[in]   BindingType     MCTP binding type (I2C or PCI)
 * @param[in]   PtrSessionInfo  Pointer to the CLI session information structure.
 * @param[in]   PtrPkt          Pointer to a response packet.
 * @param[in]   PktLen          Packet length
 *
 * @return      Result of command execution.
 *
 *******************************************************************************************/
CLI_STATUS cliMctpVerifyRsp(MCTP_PHYS_TRANSPORT_BINDING_TYPE BindingType,
             PTR_CLI_SESSION_INFO PtrSessionInfo, void * PtrPkt, U32 PktLen)
{
    PTR_MCTP_BASE_HDR ptrMctpBaseHdr = NULL;
    PTR_MCTP_CTRL_MSG_HDR ptrMCTPCtrlMsgHdr = NULL;
    CLI_STATUS cliStatus = CLI_STATUS_FAILED;
    MCTP_STATUS mctpStatus;
    PTR_MCTP_APP_DATA ptrMctpAppData;

    fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nVerify MCTP Response packet \r\n" );

    if (BindingType == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_SMBUS)
    {
        PTR_MCTP_I2C_PHY_MEDIUM_HDR_PAYLOAD ptrMCTPI2CPkt = (PTR_MCTP_I2C_PHY_MEDIUM_HDR_PAYLOAD)PtrPkt;
        ptrMctpBaseHdr = (PTR_MCTP_BASE_HDR)((PU8)ptrMCTPI2CPkt + sizeof(MCTP_I2C_PHY_MEDIUM_HDR_PAYLOAD));
        ptrMCTPCtrlMsgHdr = (PTR_MCTP_CTRL_MSG_HDR)((PU8)ptrMctpBaseHdr + sizeof(MCTP_BASE_HDR));

        /* verify basic required MCTP I2C header parameters */
        if(ptrMCTPI2CPkt->u.Bits.CmdCode != MCTP_I2C_PHY_MEDIUM_HDR_CMDCODE )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid MCTP I2C cmd received: %#x\r\n",
                ptrMCTPI2CPkt->u.Bits.CmdCode);
        }
        else if( ptrMCTPI2CPkt->u.Bits.SrcAddrRW != MCTP_I2C_PHY_MEDIUM_HDR_SRCADDRRW )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid MCTP I2C source address RW bit received: %#x\r\n",
                ptrMCTPI2CPkt->u.Bits.SrcAddrRW);
        }
        else if( ptrMCTPI2CPkt->u.Bits.SrcAddr != sAtlasSlaveAddr.Addr1.Bits.Address )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid MCTP I2C source address: %#x\r\n",
                ptrMCTPI2CPkt->u.Bits.SrcAddr);
        }
        else
        {
            cliStatus = CLI_STATUS_SUCCESS;
        }
    }
    else
    {
        #if ENABLE_MCTP_CLI_FOR_PCIE_VDM /* TBD - This will be enabled when MCTP CLI support is added for PCIe VDM */
            PTR_MCTP_PCI_HDR ptrMCTPPCIPkt = (PTR_MCTP_PCI_HDR)PtrPkt;
            ptrMctpBaseHdr = MCTP_PCI_GET_MCTP_BASE_HDR(PtrPkt);
            ptrMCTPCtrlMsgHdr = MCTP_PCI_GET_MCTP_CTRL_MSG_HDR(PtrPkt);

            /* verify basic required PCIe VDM header parameters*/
            if(ptrMCTPPCIPkt->u.Bits.Type != (MCTP_PCI_TYPE_MSG_REQUEST | MCTP_PCI_TYPE_ROUTE_BY_ID))
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid PCIe Msg Type received: %#x\r\n",
                        ptrMCTPPCIPkt->u.Bits.Type);
            }
            else if (ptrMCTPPCIPkt->u.Bits.Format != DEFAULT_MCTP_FORMAT)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid MCTP format flag received: %#x\r\n",
                        ptrMCTPPCIPkt->u.Bits.Format);
            }
            else if (ptrMCTPPCIPkt->u.Bits.TrafficClass != DEFAULT_MCTP_TRAFFICCLASS)
            {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid PCIe TrafficClass Flag received: %#x\r\n",
                        ptrMCTPPCIPkt->u.Bits.TrafficClass);
            }
            else if (ptrMCTPPCIPkt->u.Bits.ErrorPresent != DEFAULT_MCTP_ERRORPRESENT)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid ErrorPresent Flag received: %#x\r\n",
                        ptrMCTPPCIPkt->u.Bits.ErrorPresent);
            }
            else if (ptrMCTPPCIPkt->u.Bits.MCTPVDMCode != DEFAULT_MCTP_MCTPVDMCODE)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid MCTP VDM Code received: %#x\r\n",
                        ptrMCTPPCIPkt->u.Bits.MCTPVDMCode);
            }
            else if (ptrMCTPPCIPkt->u.Bits.MsgCode != DEFAULT_MCTP_MSGCODE)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid PCIe Msg Code received: %#x\r\n",
                        ptrMCTPPCIPkt->u.Bits.MsgCode);
            }
            else if (ptrMCTPPCIPkt->u.Bits.VendorID != SWAP_BYTES_IN_U16(DEFAULT_MCTP_VENDORID))
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nError Vendor ID mismatch. Vendor Id received: %#x\r\n",
                        ptrMCTPPCIPkt->u.Bits.VendorID);
            }
            else
            {
                cliStatus = CLI_STATUS_SUCCESS;
            }
        #endif
    }

    /* verify basic required MCTP Base header parameters */
    if (cliStatus == CLI_STATUS_SUCCESS)
    {
        if ((ptrMctpBaseHdr->u.Bits.StartOfMsg != TRUE) || (ptrMctpBaseHdr->u.Bits.EndOfMsg != TRUE))
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid MCTP Msg \r\n");
            cliStatus = CLI_STATUS_FAILED;
        }
        else if(ptrMctpBaseHdr->u.Bits.HdrVersion != MCTP_HEADER_VERSION)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid MCTP Header version: %#x\r\n",
                                                  ptrMctpBaseHdr->u.Bits.HdrVersion);
            cliStatus = CLI_STATUS_FAILED;
        }
        else if(ptrMctpBaseHdr->u.Bits.TagOwner == MCTP_TRUE) /* Tag owner should not be set for response */
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid MCTP Msg Tag Owner\r\n");
            cliStatus = CLI_STATUS_FAILED;
        }
        else if(ptrMCTPCtrlMsgHdr->u.Bits.Request != FALSE)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid MCTP Control Msg Type received\r\n");
            cliStatus = CLI_STATUS_FAILED;
        }
    }

    /* MCTP Header validation failed */
    if (cliStatus == CLI_STATUS_FAILED)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nResponse: Failed validating MCTP packet headers\r\n");
        return cliStatus;
    }

    /* Re-initialize cliStatus for further verification use */
    cliStatus = CLI_STATUS_FAILED;

    /* Verify response payload data as per command code */
    switch( ptrMCTPCtrlMsgHdr->u.Bits.CmdCode )
    {
        case MCTP_CTRL_CMD_SET_ENDPOINT_ID:
        {
            PTR_MCTP_MSG_CTRL_SET_EID ptrMCTPCtrlSetEID =
                    (PTR_MCTP_MSG_CTRL_SET_EID)((PU8)ptrMCTPCtrlMsgHdr +
                    sizeof(MCTP_CTRL_MSG_HDR));

            if (ptrMCTPCtrlSetEID->u.Resp.CompletionCode != MCTP_CTRL_CMD_CMPLT_CODE_SUCCESS)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid Completion Code for Cmd=%#x, CompletionCode=%#x\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrMCTPCtrlSetEID->u.Resp.CompletionCode);
            }
            else if (ptrMCTPCtrlSetEID->u.Resp.EIDAssignStatus != MCTP_SET_EID_EIDASSIGNSTATUS_ACCEPTED)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nCmd = %#x, Invalid EIDAssignStatus = %#x\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrMCTPCtrlSetEID->u.Resp.EIDAssignStatus);
            }
            else if (ptrMCTPCtrlSetEID->u.Resp.EIDAllocStatus != MCTP_SET_EID_EIDALLOCSTATUS_NO_POOL)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nCmd = %#x,Invalid EIDAllocStatus = %#x\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrMCTPCtrlSetEID->u.Resp.EIDAllocStatus);
            }
            else if (ptrMCTPCtrlSetEID->u.Resp.EIDSetting != MCTPCLI_TEST_EID)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nCmd = %#x, Invalid EIDSetting = %#x\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrMCTPCtrlSetEID->u.Resp.EIDSetting);
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nResponse data(cmd=%#x) verified successfully!\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode);
                cliStatus = CLI_STATUS_SUCCESS;
            }
            break;
        }

        case MCTP_CTRL_CMD_GET_ENDPOINT_ID:
        {
            PTR_MCTP_CTRL_MSG_GET_EID ptrMCTPCtrlGetEID =
                    (PTR_MCTP_CTRL_MSG_GET_EID)((PU8)ptrMCTPCtrlMsgHdr +
                    sizeof(MCTP_CTRL_MSG_HDR));

            if (ptrMCTPCtrlGetEID->u.Resp.CompletionCode != MCTP_CTRL_CMD_CMPLT_CODE_SUCCESS)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid Completion Code for Cmd = %#x, CompletionCode = %#x\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrMCTPCtrlGetEID->u.Resp.CompletionCode);
            }
            else if (ptrMCTPCtrlGetEID->u.Resp.EID != MCTPCLI_TEST_EID)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nGot invalid EID: Read Eid = %#x Expected EID = %#x\r\n",
                    ptrMCTPCtrlGetEID->u.Resp.EID, MCTPCLI_TEST_EID);
            }
            else if (ptrMCTPCtrlGetEID->u.Resp.EIDType != MCTP_GET_EID_EIDTYPE_DYNAMIC_ONLY)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nCmd = %#x, Invalid EIDType = %#x\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrMCTPCtrlGetEID->u.Resp.EIDType);
            }
            else if (ptrMCTPCtrlGetEID->u.Resp.EndpointType != MCTP_GET_EID_ENDPOINTTYPE_SIMPLE_ENDPOINT)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nCmd = %#x, Invalid EndpointType = %#x\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrMCTPCtrlGetEID->u.Resp.EndpointType);
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nResponse data(cmd=%#x) verified successfully!\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode);
                cliStatus = CLI_STATUS_SUCCESS;
            }
            break;
        }

        case MCTP_CTRL_CMD_GET_MCTP_VERSION_SUPPORT:
        {
            PTR_MCTP_CTRL_MSG_GET_MCTP_VER_SUP ptrMCTPCtrlGetMCTPVerSup =
                    (PTR_MCTP_CTRL_MSG_GET_MCTP_VER_SUP)((PU8)ptrMCTPCtrlMsgHdr +
                    sizeof(MCTP_CTRL_MSG_HDR));

            PTR_MCTP_VER32 ptrVerNumberEntry =
                    ptrMCTPCtrlGetMCTPVerSup->u.Resp.VerEntry;

            /* Get Respective MCTP app data.*/
            mctpStatus = mctpiAppDataGet(MCTP_MSG_TYPE_CONTROL, &ptrMctpAppData);

            if ( mctpStatus != MCTP_STATUS_OK )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nUnable to get the MCTP Ctrl msg version \r\n");
            }
            else if (ptrMCTPCtrlGetMCTPVerSup->u.Resp.CompletionCode != MCTP_CTRL_CMD_CMPLT_CODE_SUCCESS)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid Completion Code for Cmd = %#x, CompletionCode = %#x\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrMCTPCtrlGetMCTPVerSup->u.Resp.CompletionCode);
            }
            else if (ptrMCTPCtrlGetMCTPVerSup->u.Resp.VerNumCount != ptrMctpAppData->MctpAppVersionCount)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nCmd = %#x, Invalid VerNumCount = %#x\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrMCTPCtrlGetMCTPVerSup->u.Resp.VerNumCount);
            }
            else if ( (ptrVerNumberEntry[0].Major != ptrMctpAppData->MctpAppVersion[0].Major) ||
                      (ptrVerNumberEntry[0].Minor != ptrMctpAppData->MctpAppVersion[0].Minor) ||
                      (ptrVerNumberEntry[0].Update != ptrVerNumberEntry[0].Update) ||
                      (ptrVerNumberEntry[0].Alpha != ptrVerNumberEntry[0].Alpha) )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nCmd = %#x, Invalid Version[0]: %#x, %#x,%#x,%#x\r\n",
                        ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrVerNumberEntry[0].Major,ptrVerNumberEntry[0].Minor,
                        ptrVerNumberEntry[0].Update,ptrVerNumberEntry[0].Alpha);
            }
            else if ( (ptrVerNumberEntry[1].Major !=ptrMctpAppData->MctpAppVersion[1].Major) ||
                      (ptrVerNumberEntry[1].Minor != ptrMctpAppData->MctpAppVersion[1].Minor) ||
                      (ptrVerNumberEntry[1].Update != ptrMctpAppData->MctpAppVersion[1].Update) ||
                      (ptrVerNumberEntry[1].Alpha != ptrMctpAppData->MctpAppVersion[1].Alpha) )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nCmd = %#x, Invalid Version[1]: %#x, %#x,%#x,%#x\r\n",
                        ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrVerNumberEntry[1].Major,ptrVerNumberEntry[1].Minor,
                        ptrVerNumberEntry[1].Update,ptrVerNumberEntry[1].Alpha);
            }
            else if ( (ptrVerNumberEntry[2].Major != ptrMctpAppData->MctpAppVersion[2].Major) ||
                      (ptrVerNumberEntry[2].Minor != ptrMctpAppData->MctpAppVersion[2].Minor) ||
                      (ptrVerNumberEntry[2].Update != ptrMctpAppData->MctpAppVersion[2].Update) ||
                      (ptrVerNumberEntry[2].Alpha !=ptrMctpAppData->MctpAppVersion[2].Alpha) )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nCmd = %#x, Invalid Version[2]: %#x, %#x,%#x,%#x\r\n",
                        ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrVerNumberEntry[2].Major,ptrVerNumberEntry[2].Minor,
                        ptrVerNumberEntry[2].Update,ptrVerNumberEntry[2].Alpha);
            }
            else if ( (ptrVerNumberEntry[3].Major != ptrMctpAppData->MctpAppVersion[3].Major) ||
                      (ptrVerNumberEntry[3].Minor != ptrMctpAppData->MctpAppVersion[3].Minor) ||
                      (ptrVerNumberEntry[3].Update != ptrMctpAppData->MctpAppVersion[3].Update) ||
                      (ptrVerNumberEntry[3].Alpha !=ptrMctpAppData->MctpAppVersion[3].Alpha) )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nCmd = %#x, Invalid Version[3]: %#x, %#x,%#x,%#x\r\n",
                        ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrVerNumberEntry[3].Major,ptrVerNumberEntry[3].Minor,
                        ptrVerNumberEntry[3].Update,ptrVerNumberEntry[3].Alpha);
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nResponse data(cmd=%#x) verified successfully!\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode);
                cliStatus = CLI_STATUS_SUCCESS;
            }
            break;
        }

        case MCTP_CTRL_CMD_GET_MSG_TYPE_SUPPORT:
        {
            PTR_MCTP_CTRL_MSG_GET_MSGTYPE_SUP ptrMCTPCtrlGetMsgTypeSup =
                    (PTR_MCTP_CTRL_MSG_GET_MSGTYPE_SUP)((PU8)ptrMCTPCtrlMsgHdr +
                    sizeof(MCTP_CTRL_MSG_HDR));

            if (ptrMCTPCtrlGetMsgTypeSup->u.Resp.CompletionCode != MCTP_CTRL_CMD_CMPLT_CODE_SUCCESS)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid Completion Code for Cmd = %#x, CompletionCode = %#x\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrMCTPCtrlGetMsgTypeSup->u.Resp.CompletionCode);
            }
            /* We support MCTP control message type and PLDM message type */
            else if (ptrMCTPCtrlGetMsgTypeSup->u.Resp.MctpMsgTypeCount != 2)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nCmd = %#x, Invalid MCTPMsgTypeCount = %#x\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrMCTPCtrlGetMsgTypeSup->u.Resp.MctpMsgTypeCount);
            }
            else if (ptrMCTPCtrlGetMsgTypeSup->u.Resp.MsgTypeList[0] != MCTP_MSG_TYPE_CONTROL)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nCmd = %#x, Invalid MsgType = %#x\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrMCTPCtrlGetMsgTypeSup->u.Resp.MsgTypeList[0]);
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nResponse data(cmd=%#x) verified successfully!\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode);
                cliStatus = CLI_STATUS_SUCCESS;
            }
            break;
        }

        case MCTP_CTRL_CMD_GET_VDM_SUPPORT:
        {
            PTR_MCTP_CTRL_MSG_GET_VDM_SUP ptrMCTPCtrlGetVDMSup =
                        (PTR_MCTP_CTRL_MSG_GET_VDM_SUP)((PU8)ptrMCTPCtrlMsgHdr +
                        sizeof(MCTP_CTRL_MSG_HDR));

            if (ptrMCTPCtrlGetVDMSup->u.Resp.CompletionCode != MCTP_CTRL_CMD_CMPLT_CODE_SUCCESS)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid Completion Code for Cmd = %#x, CompletionCode = %#x\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrMCTPCtrlGetVDMSup->u.Resp.CompletionCode);
            }
            else if (ptrMCTPCtrlGetVDMSup->u.Resp.VendorIDFormat != MCTP_GET_VDM_SUP_VENDORID_FORMAT_PCI)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nCmd = %#x, Invalid VendorIDFormat = %#x\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrMCTPCtrlGetVDMSup->u.Resp.VendorIDFormat);
            }
            else if (ptrMCTPCtrlGetVDMSup->u.Resp.VendorIDSetSel != 0x01)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nCmd = %#x, Invalid VendorIDSetSel = %#x\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode, ptrMCTPCtrlGetVDMSup->u.Resp.VendorIDSetSel);
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nResponse data(cmd=%#x) verified successfully!\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode);
                cliStatus = CLI_STATUS_SUCCESS;
            }
            break;
        }

        default:
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nResponse: Invalid command received = %#x\r\n",
                    ptrMCTPCtrlMsgHdr->u.Bits.CmdCode);
            break;
    }

    return cliStatus;
}


/**
 * @Name:   cliMctpCreateReqCmd()
 *
 * @Description: Creates Request packet/payload as per command number (input parameter)
 *
 * @param[in]   BindingType     MCTP binding type (I2C or PCI)
 * @param[in]   CmdNum          Request command number
 * @param[in]   PtrSessionInfo  Pointer to the CLI session information structure.
 * @param[in]   PtrData         Pointer to a request packet.
 * @param[in]   PtrDataLen      Packet length
 *
 *******************************************************************************************/
VOID cliMctpCreateReqCmd(MCTP_PHYS_TRANSPORT_BINDING_TYPE BindingType, U32 CmdNum,
              PTR_CLI_SESSION_INFO PtrSessionInfo,  PU8 *PtrData, PU32 PtrDataLen )
{
    PU8 ptrMsg = NULL;
    PTR_MCTP_I2C_PHY_MEDIUM_HDR_PAYLOAD ptrMCTPI2CPkt;
    PTR_MCTP_BASE_HDR   ptrMctpBaseHdr;
    PTR_MCTP_CTRL_MSG_HDR ptrMCTPCtrlMsgPkt;
    U32 dataLength = 0;
    U32 maxDataLength = 0;

    /* Create request packet as per binding type */
    if (BindingType == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_SMBUS)
    {
        maxDataLength = sizeof(MCTP_I2C_PHY_MEDIUM_HDR_PAYLOAD) + sizeof(MCTP_BASE_HDR) +
            sizeof(MCTP_CTRL_MSG_HDR) + MCTPCLI_MAX_I2C_DATA_PAYLOAD_SIZE + MCTPCLI_SIZE_OF_PEC_BYTE;
        ptrMsg =   (PU8)haliCalloc(HALI_MEMORY_ID_IMEM, 1, (maxDataLength) * sizeof(U8));
        if ( ptrMsg == NULL )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nFailed to allocate memory for MCTP over I2C\r\n" );
            return;
        }

        ptrMCTPI2CPkt = (PTR_MCTP_I2C_PHY_MEDIUM_HDR_PAYLOAD)ptrMsg;
        ptrMctpBaseHdr = (PTR_MCTP_BASE_HDR)((PU8)ptrMsg + sizeof(MCTP_I2C_PHY_MEDIUM_HDR_PAYLOAD));
        ptrMCTPCtrlMsgPkt = (PTR_MCTP_CTRL_MSG_HDR)((PU8)ptrMctpBaseHdr + sizeof(MCTP_BASE_HDR));
        /* Input data for MCTP I2C header */

        ptrMCTPI2CPkt->u.Bits.SrcAddr = sCliMctpAddress.Addr1.Bits.Address;
        ptrMCTPI2CPkt->u.Bits.SrcAddrRW = MCTP_I2C_PHY_MEDIUM_HDR_SRCADDRRW;
        ptrMCTPI2CPkt->u.Bits.CmdCode =  MCTP_I2C_PHY_MEDIUM_HDR_CMDCODE;


        dataLength = sizeof(MCTP_I2C_PHY_MEDIUM_HDR_PAYLOAD) + sizeof(MCTP_BASE_HDR) + sizeof(MCTP_CTRL_MSG_HDR);
    }
    else if (BindingType == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_PCIE_VDM)
    {
        #if ENABLE_MCTP_CLI_FOR_PCIE_VDM /* TBD - This will be enabled when MCTP CLI support is added for PCIe VDM */
            ptrMsg = (PU8)malloc(HALI_PCIEMSG_RX_TLP_MAX_PAYLOAD);
            if ( ptrMsg == NULL )
            {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nFailed to allocate memory for PCIe VDM\r\n" );
            return;
            }

            memset(ptrMsg , 0, HALI_PCIEMSG_RX_TLP_MAX_PAYLOAD);
            ptrMCTPPCIPkt = (PTR_MCTP_PCI_HDR)ptrMsg;
            ptrMctpBaseHdr = MCTP_PCI_GET_MCTP_BASE_HDR(ptrMsg);
            ptrMCTPCtrlMsgPkt = MCTP_PCI_GET_MCTP_CTRL_MSG_HDR(ptrMsg);

            /* Input data for MCTP PCIe VDM header */
            ptrMCTPPCIPkt->u.Bits.Type = MCTP_PCI_TYPE_MSG_REQUEST | MCTP_PCI_TYPE_ROUTE_BY_ID;
            ptrMCTPPCIPkt->u.Bits.Format = DEFAULT_MCTP_FORMAT;
            ptrMCTPPCIPkt->u.Bits.TrafficClass = DEFAULT_MCTP_TRAFFICCLASS;
            ptrMCTPPCIPkt->u.Bits.ErrorPresent = DEFAULT_MCTP_ERRORPRESENT;
            ptrMCTPPCIPkt->u.Bits.MCTPVDMCode = DEFAULT_MCTP_MCTPVDMCODE;
            ptrMCTPPCIPkt->u.Bits.MsgCode = DEFAULT_MCTP_MSGCODE;
            ptrMCTPPCIPkt->u.Bits.VendorID = DEFAULT_MCTP_VENDORID;
            ptrMCTPPCIPkt->u.Bits.PCIRequestorID = gReqId;
            ptrMCTPPCIPkt->u.Bits.PCITargetID = gTarId;

            dataLength = sizeof(MCTP_PCI_HDR) + sizeof(MCTP_BASE_HDR) + sizeof(MCTP_CTRL_MSG_HDR);
        #endif
    }

    /* Input data for MCTP Base header */
    ptrMctpBaseHdr->u.Bits.StartOfMsg = TRUE;
    ptrMctpBaseHdr->u.Bits.EndOfMsg = TRUE;
    ptrMctpBaseHdr->u.Bits.HdrVersion = MCTP_HEADER_VERSION;
    ptrMctpBaseHdr->u.Bits.TagOwner = MCTP_TRUE;
    ptrMctpBaseHdr->u.Bits.DstEID = MCTPCLI_TEST_DST_ID;
    ptrMctpBaseHdr->u.Bits.SrcEID = MCTPCLI_TEST_SRC_ID;

    /* Input data for MCTP control message header */
    ptrMCTPCtrlMsgPkt->u.Bits.Request = TRUE;

    switch( CmdNum )
    {
        case MCTP_CTRL_CMD_SET_ENDPOINT_ID:
        {
            PTR_MCTP_MSG_CTRL_SET_EID ptrMCTPCtrlSetEID;
            ptrMCTPCtrlSetEID = (PTR_MCTP_MSG_CTRL_SET_EID)(ptrMsg + dataLength);

            /* Force this EID despite previous assignment */
            ptrMCTPCtrlSetEID->u.Req.Operation = MCTP_SET_EID_OPERATION_FORCE_EID;
            ptrMCTPCtrlSetEID->u.Req.EID = MCTPCLI_TEST_EID;
            dataLength += sizeof(ptrMCTPCtrlSetEID->u.Req);

            /* set cmd number to MCTP control message header */
            ptrMCTPCtrlMsgPkt->u.Bits.CmdCode = MCTP_CTRL_CMD_SET_ENDPOINT_ID;
            break;
        }

        case MCTP_CTRL_CMD_GET_ENDPOINT_ID:
        {
            /* set cmd number to MCTP control message header */
            ptrMCTPCtrlMsgPkt->u.Bits.CmdCode = MCTP_CTRL_CMD_GET_ENDPOINT_ID;
            break;
        }

        case MCTP_CTRL_CMD_GET_MCTP_VERSION_SUPPORT:
        {
            PTR_MCTP_CTRL_MSG_GET_MCTP_VER_SUP ptrMCTPCtrlGetMCTPVerSup;
            ptrMCTPCtrlGetMCTPVerSup = (PTR_MCTP_CTRL_MSG_GET_MCTP_VER_SUP)(ptrMsg + dataLength);

            /* MsgTypeNumber for MCTP Base Spec version info.*/
            ptrMCTPCtrlGetMCTPVerSup->u.Req.MsgType = MCTP_MSG_TYPE_CONTROL;
            dataLength += sizeof(ptrMCTPCtrlGetMCTPVerSup->u.Req);

            /* set cmd number to MCTP control message header */
            ptrMCTPCtrlMsgPkt->u.Bits.CmdCode = MCTP_CTRL_CMD_GET_MCTP_VERSION_SUPPORT;
            break;
        }
        case MCTP_CTRL_CMD_GET_MSG_TYPE_SUPPORT:
        {
            /* set cmd number to MCTP control message header */
            ptrMCTPCtrlMsgPkt->u.Bits.CmdCode = MCTP_CTRL_CMD_GET_MSG_TYPE_SUPPORT;
            break;
        }

        case MCTP_CTRL_CMD_GET_VDM_SUPPORT:
        {
            PTR_MCTP_CTRL_MSG_GET_VDM_SUP ptrMCTPCtrlGetVDMSup;
            ptrMCTPCtrlGetVDMSup = (PTR_MCTP_CTRL_MSG_GET_VDM_SUP)(ptrMsg + dataLength);
            /* Vendor ID Set Selector: No one or more capability sets supported */
            ptrMCTPCtrlGetVDMSup->u.Req.VendorIDSetSel = 0x00;
            dataLength += sizeof(ptrMCTPCtrlGetVDMSup->u.Req);

            /* set cmd number to MCTP control message header */
            ptrMCTPCtrlMsgPkt->u.Bits.CmdCode = MCTP_CTRL_CMD_GET_VDM_SUPPORT;
            break;
        }

        default:
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid command \r\n");
            if (ptrMsg != NULL)
            {
                free(ptrMsg);
                ptrMsg = NULL;
            }
            break;
    }

    if (ptrMsg != NULL)
    {
        if (BindingType == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_PCIE_VDM)
        {
            #if ENABLE_MCTP_CLI_FOR_PCIE_VDM /* TBD - This will be enabled when MCTP CLI support is added for PCIe VDM */
                /* calculate 'Length' of PCIe VDM data in Dwords */
                ptrMCTPPCIPkt->u.Bits.Length0to7 =
                    (dataLength - sizeof(MCTP_PCI_HDR))/sizeof(U32) +
                    (((dataLength - sizeof(MCTP_PCI_HDR))%sizeof(U32))?1:0);

                /* number of pad(00) bytes added to make the packet dword aligned */
                ptrMCTPPCIPkt->u.Bits.PadLen =
                    sizeof(U32) - (dataLength - sizeof(MCTP_PCI_HDR))%sizeof(U32);
            #endif
        }
        else if (BindingType == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_SMBUS)
        {

        /*
         * ByteCount value is the count of bytes that follow the Byte Count field up to,
         * but not including, the PEC byte. When used without PEC -it excludes all bytes
         * except the last byte (Source Slave Address).
         */
            ptrMCTPI2CPkt->u.Bits.ByteCount = MCTP_I2C_PUT_PHY_HDR_BYTE_COUNT(dataLength);
        }

        *PtrData = ptrMsg;
        *PtrDataLen = dataLength;
    }

    return;
}


/**
 *
 * @Name:   cliMctpCmdProcess()
 *
 * @Description:    This CLI function sends the MCTP packet through ISWTI channel,
  *                 process the MCTP packet, and receives the packet through ISWTI channel.
 *                  It accepts the MCTP packet for both the binding type.
 *                  This function uses the actual physical interface.
 *
 * @param[in]       PtrSessionInfo  Pointer to the CLI session information
 *                  structure.
 *
 * @return          Result of command execution.
 *
 * @note This function is just to test the MCTP request response in firmware.
 *
 *****************************************************************************/
CLI_STATUS cliMctpCmdProcess( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    PU8  ptrData = NULL;
    U8  retVal = 0,idx=0,index = 0,invalidChar,retryCount,count;
    U32 dataLength = 0, cmdNumber = 0,cmdIdx = 0, loopCnt = 0, cmdCnt = 0;
    MCTP_PHYS_TRANSPORT_BINDING_TYPE bindingType;
    char msg[128];
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    HALI_ISTWI_STATUS istwiStatus = HALI_ISTWI_STATUS_SUCCESS;
    PTR_HALI_ISTWI_SLAVE_HANDLE ptrSlaveHandle;
    U32 isGeneralCall;
    U32 isRepeatedStart;
    U32 dataXferDirection;
    U32 actRxDataLen;
    U32 isReadComplete;
    HALI_PCIE_STATUS retPcieStatus = HALI_PCIE_STATUS_SUCCESS;
    PTR_HALI_PCIE_MSG_RX_TLP ptrMsg = NULL;
    PU32 ptrHdrDw;
    PU32 ptrTlpDw;
    U8 portNum;
    HALI_ISTWI_CHANNEL istwiTxChannel;
    BOOL isRawPkt = TRUE;
    U16 reqId = 0, tarId = 0;
    HALI_ISTWI_CHANNEL i2cSlaveChannel;
    static BOOL i2cSlaveChannelRegistered = FALSE;
    PU8  ptrI2CData = NULL;
    U32 i2cDataLength = 0;
    HAL_ISTWI_SMBUS_PARAMS slaveSmbusParams;
    HAL_ISTWI_SMBUS_PARAMS masterSmbusParams;
    U32 Timeout  = TIME_SEC_TO_TICKS(30);
    HALI_CFG_STATUS cfgStatus;
    PTR_HALI_MFG_CONFIG_MCTP ptrMctpCfg =  NULL;
    PTR_HALI_MFG_CONFIG_MCTP_ISTWI  ptrMctpIstwiCfg = NULL ;

    memset(&slaveSmbusParams, 0, sizeof(HAL_ISTWI_SMBUS_PARAMS));
    memset(&masterSmbusParams, 0, sizeof(HAL_ISTWI_SMBUS_PARAMS));

    do
    {
        /* When user enters "mctp" in cli - user should be provided with mctp help message
         * We return CLI_STATUS_INVALID_PARAMETER in this case- so that cliErrorHandler
         * function can print the default mctp cli help message
         */
        if( ( PtrSessionInfo->TokenInCmdRcd != MCTPCLI_MAX_NUM_PARAM_RAW_DATA_AND_I2C) &&
            ( PtrSessionInfo->TokenInCmdRcd != MCTPCLI_MAX_NUM_PARAM_CMD_SELECT_PCIE_VDM) )
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
            break;
        }

        /* Read the binding type */
        retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%d%c",
                                         (U32*)&bindingType, &invalidChar);

        if ( (retVal != 1) ||
            ( (bindingType != MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_SMBUS) && (bindingType != MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_PCIE_VDM) ) )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    " \r\nInvalid Binding Type input\r\n");
            cliStatus = CLI_STATUS_FAILED;
            break;
        }

        if( ( (PtrSessionInfo->TokenInCmdRcd !=  MCTPCLI_MAX_NUM_PARAM_RAW_DATA_AND_I2C) && (bindingType == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_SMBUS) ) ||
            ( (PtrSessionInfo->TokenInCmdRcd < MCTPCLI_MAX_NUM_PARAM_RAW_DATA_AND_I2C ) && (bindingType == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_PCIE_VDM) ) )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    " \r\nInvalid number of parameter\r\n");
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
            break;
        }

        if (bindingType == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_SMBUS)
        {
            /*
             * istwiTxChannel is used to transfer the MCTP-I2C request packet
             * from "CLI" thread to "MCTP-I2C Slave Receive" thread via
             * loopbacked I2C channels.
             *
             *  i2cSlaveChannel is used to transfer the MCTP-I2C response
             * packet from "MCTP-I2C Slave Receive" thread to "CLI" thread
             * via loopbacked I2C channels.
             *
             */
            retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                                                 (U32*)&istwiTxChannel, &invalidChar);
            if ((retVal != 1) || (istwiTxChannel >= HALI_ISTWI_CHANNEL_MAX))
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                    " \r\nMCTP CLI Invalid Tx channel = %d Binding = %d \r\n",
                    istwiTxChannel, bindingType );
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
                break;
            }
            i2cSlaveChannel = istwiTxChannel;
        }
        else if (bindingType == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_PCIE_VDM)
        {
            /*
             * Use the same Istwi channel used by the MCTP over I2C/SMBus.
             * This channel will be used to transfer the MCTP packet which in turn
             * invokes the MCTP Istwi thread.
             *
             */
            retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                                             (U32*)&portNum, &invalidChar);
            if ((retVal != 1) || ((portNum >= PMG_MAX_PORT) && (portNum != MCTP_PCI_INT_TEST_PORT)))
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                    " \r\nMCTP CLI Invalid Port Number = %d Binding = %d \r\n",
                    portNum, bindingType );
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
                break;
            }
        }

        /* Request command - raw payload as per user input */
        if( PtrSessionInfo->PtrCmdParams[3] &&
            !memcmp(PtrSessionInfo->PtrCmdParams[3], MCTP_REQ_STRING, sizeof( MCTP_REQ_STRING ) ) )
        {
            if( PtrSessionInfo->TokenInCmdRcd != MCTPCLI_MAX_NUM_PARAM_RAW_DATA_AND_I2C )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                    " \r\nInvalid number of parameter\r\n");
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
                break;
            }

            isRawPkt = TRUE;
            retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[4], "%s%c",
                                         (char *)msg, &invalidChar );
            if( retVal == 1 )
            {
                /* Will drop an extra character.  Must have two characters per byte. */
                dataLength = strlen( msg )/2;
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nMCTP Msg length %d\r\n", dataLength);

                /* Requiring a 4 32-bit word minimum for PCIe VDM + 1 Byte for Message type */
                if( ( dataLength < ( DWORDS_TO_BYTES(CLI_MCTP_TLP_HDR_DWORDS) + 1 ) ) && bindingType == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_PCIE_VDM )
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             "\r\nMCTP Msg Invalid length %d for Binding %d\r\n",
                             dataLength,bindingType );
                    cliStatus = CLI_STATUS_FAILED;
                    break;
                }
                /* Requiring a 2 32-bit word minimum for SMBus + 1 Byte for Message type */
                if( ( dataLength < (CLI_MCTP_SMBUS_HDR_BYTES + 1 ) ) && bindingType == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_SMBUS )
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             "\r\nMCTP Msg Invalid length %d for Binding %d\r\n",
                             dataLength,bindingType );
                    cliStatus = CLI_STATUS_FAILED;
                    break;
                }

                /* Allocate memory to form the actual packet which the MCTP module
                 * understands. An extra byte is allocated to provide a space in which
                 * I2C HW can write the calculated PEC
                 */
                if( dataLength != 0 && ( ptrData = (PU8)haliCalloc( HALI_MEMORY_ID_IMEM, 1, dataLength + 1 ) ) == NULL )
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nFailed to allocate memory for the packet\r\n" );
                    cliStatus = CLI_STATUS_FAILED;
                    break;
                }

                /* Convert the data from string of hex to an array. */
                for( index = 0; index < (dataLength); index++ )
                {
                    char charArray[3];
                    charArray[2] = '\0';

                    memcpy(charArray, &msg[index * 2], 2);

                    ptrData[ index ] = strtoul(charArray, NULL, 0x10);
                }
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid Request Message\r\n");
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
                break;
            }
        }
        /* Request command - request command selected by user */
        else if( PtrSessionInfo->PtrCmdParams[3] &&
                !memcmp(PtrSessionInfo->PtrCmdParams[3], MCTP_CMD_STRING, sizeof( MCTP_CMD_STRING ) ) )
        {
            isRawPkt = FALSE;

            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[4], "%d%c",
                                (U32*)&cmdNumber, &invalidChar);

            if( (retVal != 1) || ( cmdNumber > MCTP_CTRL_CMD_GET_VDM_SUPPORT ) ||
                ( cmdNumber == MCTP_CTRL_CMD_GET_ENDPOINT_UUID ))
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid command input\r\n");
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
                break;
            }

            if ( bindingType == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_PCIE_VDM)
            {
                if( PtrSessionInfo->TokenInCmdRcd != MCTPCLI_MAX_NUM_PARAM_CMD_SELECT_PCIE_VDM )
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                        " \r\nInvalid number of parameter\r\n");
                    cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }

                /* Get Requestor ID */
                retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[6], "%x%c",
                                    (U32*)&reqId, &invalidChar);
                if ( retVal != 1 )
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\nUnable to get Requestor ID\r\n");
                    loopCnt = 1;
                    break;
                }

                /* Get Target ID */
                retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[7], "%x%c",
                                    (U32*)&tarId, &invalidChar);
                if ( retVal != 1 )
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\nUnable to get Target ID\r\n");
                    loopCnt = 1;
                    break;
                }

                /* store Requestor BDF and Target BDF information */
                gReqId = reqId;
                gTarId = tarId;
            }
        }
        else
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid input parameter\r\n");
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
            break;
        }

        /* Get loop counter number */
        retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[5], "%d%c",
                             (U32*)&loopCnt, &invalidChar);
        if ( retVal != 1 )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nUnable to get loop count. Using loop count value = 1\r\n");
            loopCnt = 1;
        }

        if ((loopCnt < MCTPCLI_TEST_MIN_LOOPCOUNT) || (loopCnt > MCTPCLI_TEST_MAX_LOOPCOUNT))
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                " \r\nMCTP CLI Invalid Loop Count = %d \r\n", loopCnt);
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
            break;
        }

        fprintf(&(PtrSessionInfo->OutFileHandle), " \r\nStarting MCTP CLI Test Harness\r\n");

        /* Read the MCTP configuration page */
        ptrMctpCfg = haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(HALI_MFG_CONFIG_MCTP) );
        if( ptrMctpCfg != NULL )
        {
            cfgStatus = oemGetMctpCfgPage( ptrMctpCfg,
                                           sizeof(HALI_MFG_CONFIG_MCTP));
            if( cfgStatus != HALI_CFG_SUCCESS )
            {
                /* Failed to read the MCTP config page */
                FW_TRACE0_MACRO( HALI_TRACE_SEVERITY_ERROR,
                                 FW_TRACE_STR_MCTPCLI_CFG_PAGE_RD_ERR,
                                 FW_TRACE_MASK_GENERAL);
                haliFree(ptrMctpCfg);
                cliStatus = CLI_STATUS_READ_CFG_ERR;
                break;
            }
        }
        else
        {
            /* Memory allocation for mctp cfg page fail */
            FW_TRACE0_MACRO( HALI_TRACE_SEVERITY_ERROR,
                             FW_TRACE_STR_MCTPCLI_CFG_PAGE_ALLOC_FAIL,
                             FW_TRACE_MASK_GENERAL );
            cliStatus = CLI_STATUS_READ_CFG_ERR;
            break;
        }

        if (bindingType == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_SMBUS)
        {
            /* Read the MCTP ISTWI configuration page */
            ptrMctpIstwiCfg = haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(HALI_MFG_CONFIG_MCTP_ISTWI) );
            if( ptrMctpIstwiCfg != NULL )
            {
                cfgStatus = oemGetMctpIstwiCfgPage( ptrMctpIstwiCfg,
                                                    sizeof(HALI_MFG_CONFIG_MCTP_ISTWI));
                if( cfgStatus != HALI_CFG_SUCCESS )
                {
                    /* Failed to read the MCTP ISTWI config page */
                    FW_TRACE0_MACRO( HALI_TRACE_SEVERITY_ERROR,
                                    FW_TRACE_STR_MCTPCLI_ISTWI_CFG_PAGE_RD_ERR,
                                    FW_TRACE_MASK_GENERAL );
                    haliFree( ptrMctpIstwiCfg );
                    cliStatus = CLI_STATUS_READ_CFG_ERR;
                    break;
                }
            }
            else
            {
                /* Failed to allocate memory for HALI_MFG_CONFIG_MCTP_ISTWI_PAGE */
                FW_TRACE0_MACRO( HALI_TRACE_SEVERITY_ERROR,
                                FW_TRACE_STR_MCTPCLI_MEM_ALLOC_FAIL,
                                FW_TRACE_MASK_GENERAL );
                cliStatus = CLI_STATUS_READ_CFG_ERR;
                break;
            }

            /* Check if MCTP-I2C binding is enabled*/
            if ( !( (ptrMctpCfg->Binding1Flags == MCTP_BINDING_TYPE_ENABLED) &&
                    (ptrMctpCfg->MctpBindingType1 == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_SMBUS) ||
                    (ptrMctpCfg->Binding2Flags == MCTP_BINDING_TYPE_ENABLED) &&
                    (ptrMctpCfg->MctpBindingType2 == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_SMBUS) ) )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle)," \r\nMCTP-I2C binding is disabled\r\n");
                cliStatus = CLI_STATUS_FAILED;
                break;
            }

            /* Populate parameters for I2C binding */
            sAtlasSlaveAddr.Addr1.Byte = ptrMctpIstwiCfg->SlaveAddress;
            if ( ptrMctpIstwiCfg->MasterCfgParams.Bits.I2cPecType ==  MCTP_I2C_PEC_TYPE_HW )
            {
                masterSmbusParams.Flags.Bits.PecEnable = 1;
            }

            if ( ptrMctpIstwiCfg->SlaveCfgParams.Bits.I2cPecType ==  MCTP_I2C_PEC_TYPE_HW )
            {
                slaveSmbusParams.Flags.Bits.PecEnable = 1;
            }

            /* Register I2C channel as slave only if it is not registered earlier */
            if (!i2cSlaveChannelRegistered)
            {
                /*Register this channel as slave.*/
                istwiStatus = haliSmbusSlaveRegApp( i2cSlaveChannel,
                                                    sCliMctpAddress,
                                                    sPtrCliMctpRegisterBuf,
                                                    CLI_MCTP_RX_BUF_LEN,
                                                    0,
                                                    NULL,
                                                    &slaveSmbusParams );
                if( HALI_ISTWI_STATUS_SUCCESS != istwiStatus )
                {
                    FW_TRACE0_MACRO( HALI_TRACE_SEVERITY_ERROR,
                                    FW_TRACE_STR_MCTPCLI_SLAVE_REG_FAIL,
                                    FW_TRACE_MASK_GENERAL );

                    cliStatus = CLI_STATUS_FAILED;
                    break;
                }
                i2cSlaveChannelRegistered = TRUE;
            }
        }
        /* Start sending MCTP request for loopCnt count*/
        for (idx = 0; idx < loopCnt; idx++)
        {
            /* Verify all supported request commands */
            if ((cmdNumber == 0) && (isRawPkt == FALSE))
            {
                cmdCnt = MCTP_CTRL_CMD_GET_VDM_SUPPORT + 1;
                cmdIdx = 1;
            }
            else /* Verify only user input request command or raw-data */
            {
                cmdCnt = 1;
                cmdIdx = 0;
            }

            for(; cmdIdx<cmdCnt; cmdIdx++)
            {
                if (isRawPkt == FALSE)
                {
                    if(cmdIdx == MCTP_CTRL_CMD_GET_ENDPOINT_UUID)
                    {
                        continue;
                    }

                    /* Create Request packet/payload as per command number (input parameter) */
                    cliMctpCreateReqCmd(bindingType, (cmdNumber+cmdIdx), PtrSessionInfo, &ptrData, &dataLength);
                    if ((ptrData != NULL) && (bindingType == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_PCIE_VDM))
                    {
                        ptrHdrDw = (PU32)ptrData;
                        /* Set up the endianness of MCTP Base header */
                        ptrHdrDw[3] = SWAP_BYTES_IN_U32( ptrHdrDw[3] );
                    }
                }

                /* Check if request packet/payload is ready to send */
                if (ptrData != NULL)
                {
                    /* I2C/SMBus */
                    if( bindingType == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_SMBUS )
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                            " \r\nSending MCTP data over I2C \r\n");
                        ptrI2CData = ptrData;
                        i2cDataLength = dataLength + 1;

                        for( retryCount = 0; retryCount < CLI_MCTP_ISTWI_RETRIES; retryCount++ )
                        {
                            /* Send MCTP packet through ISTWI write */
                            istwiStatus = haliSmbusWrite( istwiTxChannel,
                                                          sAtlasSlaveAddr,
                                                          ptrI2CData,
                                                          i2cDataLength,
                                                          HALI_OS_NO_WAIT,
                                                          haliIstwiDefaultHwTimeout(istwiTxChannel),
                                                          &masterSmbusParams );
                            if( HALI_ISTWI_STATUS_SUCCESS == istwiStatus )
                            {
                                retVal = TRUE;
                                break;
                            }
                            else
                            {
                                fprintf(&(PtrSessionInfo->OutFileHandle),"\r\nistwiStatus = %#x . Retry attempt =  %d \r\n", istwiStatus, retryCount+1);
                                /* Sleep for 5ms before retrying */
                                haliOsThreadSleep( CLI_MCTP_ISTWI_RETRY_WAIT_TIME_IN_MSEC );
                            }
                        }
                    }
                    else if( bindingType == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_PCIE_VDM )
                    {
                        /* Internal Loopback Test: Send MCTP request to internal MCTP module */
                        if (portNum == MCTP_PCI_INT_TEST_PORT)
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                " \r\nVerifying MCTP (PCIe VDM) through internal I2C loopback \r\n");
                            ptrMsg = (PTR_HALI_PCIE_MSG_RX_TLP )malloc(sizeof( HALI_PCIE_MSG_RX_TLP ) );
                            if ( ptrMsg == NULL )
                            {
                                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nFailed to allocate memory for PCIe VDM\r\n" );
                                cliStatus = CLI_STATUS_FAILED;
                                break;
                            }

                            memset(ptrMsg , 0, sizeof( HALI_PCIE_MSG_RX_TLP ));
                            ptrMsg->SrcPortNum= MCTP_PCI_INT_TEST_PORT;
                            memcpy( &ptrMsg->TlpHeader[0], &ptrData[0], DWORDS_TO_BYTES(CLI_MCTP_TLP_HDR_DWORDS) );
                            memcpy( &ptrMsg->TlpPayload[0],&ptrData[16], dataLength - DWORDS_TO_BYTES(CLI_MCTP_TLP_HDR_DWORDS) );
                            ptrHdrDw = (PU32)ptrMsg->TlpHeader;

                            ptrHdrDw[0] = SWAP_BYTES_IN_U32( ptrHdrDw[0] );
                            ptrHdrDw[1] = SWAP_BYTES_IN_U32( ptrHdrDw[1] );
                            ptrHdrDw[2] = SWAP_BYTES_IN_U32( ptrHdrDw[2] );
                            ptrHdrDw[3] = SWAP_BYTES_IN_U32( ptrHdrDw[3] );

                            ptrHdrDw = (PU32)ptrMsg->TlpHeader;
                            ptrTlpDw = (PU32)ptrMsg->TlpPayload;
                            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nMCTP TLP HDR\r\n");

                            for( index = 0; index < CLI_MCTP_TLP_HDR_DWORDS ; index++ )
                            {
                                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n[%08x]\r\n", (U32)ptrHdrDw[index] );
                            }

                            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nMCTP TLP Payload\r\n");

                            for( index = 0; index < ( dataLength -  DWORDS_TO_BYTES(CLI_MCTP_TLP_HDR_DWORDS) )/4 ; index++ )
                            {
                                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n[%08x]\r\n", SWAP_BYTES_IN_U32( (U32)ptrTlpDw[index] ) );
                            }

                            retPcieStatus = haliPCIeMsgAddToRxQueue( ( PTR_HALI_PCIE_MSG_RX_TLP ) &ptrMsg[0] );
                            if( retPcieStatus != HALI_PCIE_STATUS_SUCCESS )
                            {
                                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nAdd MCTP message to PCIe msg queue fail\r\n");
                                cliStatus = CLI_STATUS_FAILED;
                                break;
                            }
                        }
                        else /* Send MCTP Request to external Endpoint */
                        {
                            #if ENABLE_MCTP_CLI_FOR_PCIE_VDM /* TBD - This will be enabled when MCTP CLI support is added for PCIe VDM */
                                MCTP_STATUS retStatus = MCTP_STATUS_SUCCESS;
                                fprintf(&(PtrSessionInfo->OutFileHandle),
                                    " \r\nSending MCTP data over PCIe VDM \r\n");
                                retStatus = mctpPCITransmit( ptrData, dataLength, portNum);
                                if( retStatus != MCTP_STATUS_SUCCESS )
                                {
                                    fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nPCIE MCTP message send fail\r\n");
                                    cliStatus = CLI_STATUS_FAILED;
                                    break;
                                }
                            #endif
                        }
                    }

                    /* Wait for response from other end */
                    if (( bindingType == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_SMBUS ) || (portNum == MCTP_PCI_INT_TEST_PORT))
                    {
                        /* haliIstwiOpenAccept waits for 20ms for the ISTWI master device to
                         * start a transaction.
                         * This will receive the response for both PCIe VDM and ISTWI MCTP response
                         */
                        istwiStatus = haliIstwiOpenAccept( i2cSlaveChannel,
                                                           sCliMctpAddress,
                                                           &dataXferDirection,
                                                           &isRepeatedStart,
                                                           &isGeneralCall,
                                                           &ptrSlaveHandle,
                                                           Timeout );
                        if( HALI_ISTWI_STATUS_SUCCESS == istwiStatus )
                        {
                            /*
                             * Determining direction of transaction.
                             * A zero value is considered a slave write.
                             */
                            if(  dataXferDirection )
                            {
                                istwiStatus = haliIstwiSlaveReceive( ptrSlaveHandle,
                                                                     sPtrCliMctpRxBuf,
                                                                     CLI_MCTP_RX_BUF_LEN,
                                                                     &actRxDataLen,
                                                                     &isReadComplete );
                                if( HALI_ISTWI_STATUS_SUCCESS == istwiStatus )
                                {
                                    /*
                                     * Print the received response
                                     */
                                    if (isRawPkt == TRUE)
                                    {
                                        fprintf(&(PtrSessionInfo->OutFileHandle),
                                            "\r\nReceived Data for Binding Type = %d:\r\n--------------\r",
                                            bindingType );
                                        for( count = 0; count < actRxDataLen ; count++)
                                        {
                                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                                "\r [%02d]  :  0x%02x\r\n",
                                                count, sPtrCliMctpRxBuf[count]);
                                        }
                                    }
                                    else
                                    {
                                        cliStatus = cliMctpVerifyRsp(bindingType, PtrSessionInfo,(void *)sPtrCliMctpRxBuf, actRxDataLen);
                                        if (cliStatus == CLI_STATUS_FAILED)
                                        {
                                            break;
                                        }
                                        fprintf(&(PtrSessionInfo->OutFileHandle),"\r\nistwiStatus = %#x\r\n", istwiStatus);
                                    }
                                }
                                else
                                {
                                    fprintf(&(PtrSessionInfo->OutFileHandle),
                                        "\r\nSlave receive failed.  istwiStatus = 0x%08x\r\n", istwiStatus);

                                }
                            }
                        }
                        else if( HALI_ISTWI_OPENACCEPT_TIMEOUT == istwiStatus )
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),"\r\nTime Out occurred\r\n");
                        }
                        else
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                "\r\nCLI MCTP command read fail IstwiStatus = 0x%08x\r\n", istwiStatus);
                        }
                    }
                    else if (bindingType == MCTP_PHYS_TRANSPORT_BINDING_MCTP_OVER_PCIE_VDM)
                    {
                        #if ENABLE_MCTP_CLI_FOR_PCIE_VDM /* TBD - This will be enabled when MCTP CLI support is added for PCIe VDM */
                            /* MCTP Cli waits on receive queue for command response */
                            osStatus = haliOsQueueReceive(gMctpCliQueue.MctpQueue, &ptrMctpRx, TIME_MS_TO_TICKS( MCTP_MAX_RESPONSE_TIME_IN_MSEC ));
                            if (( osStatus == HALI_OS_SUCCESS ) && (ptrMctpRx != NULL))
                            {
                                /* print command response received */
                                if (isRawPkt == TRUE)
                                {
                                    cliMctpPcieTestPrintRsp(ptrMctpRx->PtrMsg, ptrMctpRx->Length, PtrSessionInfo);
                                }
                                else
                                {
                                    cliStatus = cliMctpVerifyRsp(bindingType, PtrSessionInfo, ptrMctpRx->PtrMsg, ptrMctpRx->Length);
                                    if (cliStatus == CLI_STATUS_FAILED)
                                    {
                                        break;
                                    }
                                }
                                /* "Free" the message (after data received) by marking it unused else
                                * queue buffer will not be available for sending the messages
                                */
                                ptrMctpRx->IsInUse = FALSE;
                            }
                            else
                            {
                                fprintf(&(PtrSessionInfo->OutFileHandle),"\r\nNo response data received\r\n");
                            }
                        #endif
                    }
                    if (isRawPkt == FALSE)
                    {
                        free( ptrData );
                        ptrData = NULL;
                    }
                }
            }
            /* test failed break out of the overall loop test */
            if (cliStatus == CLI_STATUS_FAILED)
            {
                break;
            }
        }
    } while( 0 );

    if( ptrData)
    {
        free( ptrData );
    }

    if( ptrMsg )
    {
        free( ptrMsg );
    }

    if( ptrMctpCfg )
    {
        free( ptrMctpCfg );
    }

    if( ptrMctpIstwiCfg )
    {
        free( ptrMctpIstwiCfg );
    }

    return cliStatus;
}

