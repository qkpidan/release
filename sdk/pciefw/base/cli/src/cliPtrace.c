/***************************************************************************
 *                                                                         *
 *  (c) 2021-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliPTrace.c
 *          Title:  Command line interface - PTrace source file
 *     Programmer:  Josh Sinykin / Mahantesh Chikkanaragund
 *  Creation Date:  March 12, 2021
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who     Description
 *  --------  ---     -------------------------------------------------------
 *  02/15/24  SS      DCSG01646356: Update PTrace CLI commands for new PDI
 *                    packet IDs
 *  02/18/22  SS      DCSG01137292: Set min and max arg count for Ptrace
 *                    commands to 1
 *  01/21/22  VP      DCSG01122035: Update CLI cmds for argument validation
 *  03/09/21  MC      DCSG00831326: Added CLI PTrace commands
 *
 * Description
 * ------------
 *  This file defines PTrace related CLI PDI Packet commands and functions
 *
 *-----------------------------------------------------------------------------
 */

#include "cliPtrace.h"
#include "ptraceApi.h"


#if ( ENABLE_PTRACE )

 /* PTrace - UART Send PDI ACK Packet handler */
const CLI_CMD_INFO gCliCmdIALa = {
                        "IALa",
                        "    PDI ACK Command         IALa <param>\r\n"
                        "                            Reserved - Used by PTrace Device Interpreter Library\r\n\n",
                        1,
                        1,
                        cliIALa
};

/* PTrace - UART Send PDI Begin Packet handler */
const CLI_CMD_INFO gCliCmdIALc = {
                        "IALc",
                        "    PDI Complete Command    IALc <param>\r\n"
                        "                            Reserved - Used by PTrace Device Interpreter Library\r\n",
                        1,
                        1,
                        cliIALc
};

/* PTrace - UART Send PDI Continue Packet handler */
const CLI_CMD_INFO gCliCmdIALi = {
                        "IALi",
                        "    PDI Incomplete Command  IALi <param>\r\n"
                        "                            Reserved - Used by PTrace Device Interpreter Library\r\n",
                        1,
                        1,
                        cliIALi
};

/* PTrace - UART Send PDI NAK Packet handler */
const CLI_CMD_INFO gCliCmdIALn = {
                        "IALn",
                        "    PDI NAK Command         IALn <Param>\r\n"
                        "                            Reserved - Used by PTrace Device Interpreter Library\r\n",
                        1,
                        1,
                        cliIALn
};

/* PTrace - UART PDI Ping Packet handler */
const CLI_CMD_INFO gCliCmdIALp = {
                        "IALp",
                        "    PDI Ping Command        IALp <Param>\r\n"
                        "                            Reserved - Used by PTrace Device Interpreter Library\r\n",
                        1,
                        1,
                        cliIALp
};

/* PTrace - UART Send UART Retransmit Packet handler */
const CLI_CMD_INFO gCliCmdIALr = {
                        "IALr",
                        "    PDI Retransmit Command  IALr <Param>\r\n"
                        "                            Reserved - Used by PTrace Device Interpreter Library\r\n",
                        1,
                        1,
                        cliIALr
};
#endif


/**
*
* @Name:   cliIALa()
*
* @Description:    This function sends PDI ACK Packet to the PDI
*                   FW library.
*
* @param PtrSessionInfo - Pointer to the CLI session information
*                   structure.
*
* @return result of command execution.
*
*****************************************************************************/
CLI_STATUS cliIALa(PTR_CLI_SESSION_INFO PtrSessionInfo)
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    pdiUartRx(PDI_PACKET_ACK, (const char *)PtrSessionInfo->PtrCmdParams[1]);

    return cliStatus;
}


/**
*
* @Name:   cliIALc()
*
* @Description:    This function sends PDI Complete Packet to the PDI
*                   FW library.
*
* @param PtrSessionInfo - Pointer to the CLI session information
*                   structure.
*
* @return result of command execution.
*
*****************************************************************************/
CLI_STATUS cliIALc(PTR_CLI_SESSION_INFO PtrSessionInfo)
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    pdiUartRx(PDI_PACKET_COMPLETE, (const char *)PtrSessionInfo->PtrCmdParams[1]);

    return cliStatus;
}


/**
*
* @Name:   cliIALi()
*
* @Description:    This function sends PDI Incomplete Packet to the PDI
*                   FW library.
*
* @param PtrSessionInfo - Pointer to the CLI session information
*                   structure.
*
* @return result of command execution.
*
*****************************************************************************/
CLI_STATUS cliIALi(PTR_CLI_SESSION_INFO PtrSessionInfo)
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    pdiUartRx(PDI_PACKET_INCOMPLETE, (const char *)PtrSessionInfo->PtrCmdParams[1]);

    return cliStatus;
}


/**
*
* @Name:   cliIALn()
*
* @Description:    This function sends PDI NAK Packet to the PDI
*                   FW library.
*
* @param PtrSessionInfo - Pointer to the CLI session information
*                   structure.
*
* @return result of command execution.
*
*****************************************************************************/
CLI_STATUS cliIALn(PTR_CLI_SESSION_INFO PtrSessionInfo)
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    pdiUartRx(PDI_PACKET_NAK, (const char *)PtrSessionInfo->PtrCmdParams[1]);

    return cliStatus;
}


/**
*
* @Name:   cliIALp()
*
* @Description:    This function sends PDI Ping Packet to the PDI
*                   FW library.
*
* @param PtrSessionInfo - Pointer to the CLI session information
*                   structure.
*
* @return result of command execution.
*
*****************************************************************************/
CLI_STATUS cliIALp(PTR_CLI_SESSION_INFO PtrSessionInfo)
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    pdiUartRx(PDI_PACKET_PING, (const char *)PtrSessionInfo->PtrCmdParams[1]);

    return cliStatus;
}


/**
*
* @Name:   cliIALr()
*
* @Description:    This function sends PDI Retransmit Packet to the PDI
*                   FW library.
*
* @param PtrSessionInfo - Pointer to the CLI session information
*                   structure.
*
* @return result of command execution.
*
*****************************************************************************/
CLI_STATUS cliIALr(PTR_CLI_SESSION_INFO PtrSessionInfo)
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    pdiUartRx(PDI_PACKET_RETRANSMIT, (const char *)PtrSessionInfo->PtrCmdParams[1]);

    return cliStatus;
}

