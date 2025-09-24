/***************************************************************************
 *                                                                         *
 *  (c) 2021-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliPTrace.h
 *          Title:  Command Line Interface - PTrace header file.
 *     Programmer:  Josh Sinykin / Mahantesh Chikkanaragund
 *  Creation Date:  Feb 03, 2021
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who     Description
 *  --------  ---     -------------------------------------------------------
 *  02/15/24  SS      DCSG01646356: Update PTrace CLI commands for new PDI
 *                    packet IDs
 *  03/09/21  MC      DCSG00831326: Added CLI PTrace commands
 *
 *
 * Description
 * ------------
 *  This header file contains PTrace related CLI PDI packet commands and function
 *      declaration.
 *
 *-----------------------------------------------------------------------------
 */

#if !defined _CLI_PTRACE_H
#define _CLI_PTRACE_H

/* Include Files */
#include "haliApi.h"
#include "cliCore.h"
#include "cliCommon.h"


/* PTrace Commands*/
#if ( ENABLE_PTRACE )
extern const CLI_CMD_INFO gCliCmdIALa;
extern const CLI_CMD_INFO gCliCmdIALc;
extern const CLI_CMD_INFO gCliCmdIALi;
extern const CLI_CMD_INFO gCliCmdIALn;
extern const CLI_CMD_INFO gCliCmdIALp;
extern const CLI_CMD_INFO gCliCmdIALr;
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
CLI_STATUS cliIALa(PTR_CLI_SESSION_INFO PtrSessionInfo);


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
CLI_STATUS cliIALc(PTR_CLI_SESSION_INFO PtrSessionInfo);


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
CLI_STATUS cliIALi(PTR_CLI_SESSION_INFO PtrSessionInfo);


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
CLI_STATUS cliIALn(PTR_CLI_SESSION_INFO PtrSessionInfo);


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
CLI_STATUS cliIALp(PTR_CLI_SESSION_INFO PtrSessionInfo);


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
CLI_STATUS cliIALr(PTR_CLI_SESSION_INFO PtrSessionInfo);


#endif /*_CLI_PTRACE_H*/

