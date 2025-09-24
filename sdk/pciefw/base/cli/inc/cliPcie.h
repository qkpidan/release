/***************************************************************************
 *                                                                         *
 *  (c) 2016-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliPcie.h
 *          Title:  Command Line Interface - Pcie.
 *     Programmer:  Jeff Mattson
 *  Creation Date:  February 22, 2016
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  08/30/24  GH        DCSG01757193: Add cliCreditMonitor & cliLtssmMonitor
 *  08/08/24  SR        DCSG01722819: Add CLI command to generate LTR message
 *  06/13/24  GH        DCSG01728505: Add seedCounters CLI command
 *  02/02/23  LT        DCSG01314161: Add new CLI for vDSP binding and unbinding 
 *                      support   
 *  08/20/21  PT        DCSG00435636: Station reconfigure support
 *  04/23/21  DC        DCSG00815504: Port Fabric support from 4.4
 *  04/30/19  PU        PEXSW-682: Add new CLI commands for Switch Properties and
 *                      DS Port Assign/Release.
 *  12/18/17  KAM       SCGCQ01232381: Added pciemsg CLI command
 *  03/06/17  BP        SCGCQ01212526: Updated cliPcieHostView() header
 *  05/26/16  SAN       SCGCQ00950503: Handle pci.h move from hal/inc/hw --> hal/api
 *  05/04/16  SS        SCGCQ01046199: Implemented CLI commands to display PCIe
 *                      related information
 *  02/22/16  JM        SCGCQ01025147: Support for Performance Counters CLI cmd
 *  02/22/16  JM        Initial version for Dragon
 *
 *
 * Description
 * ------------
 *  This header file contains PCIe related CLI commands and function declaration.
 *
 *-----------------------------------------------------------------------------
 */

#if !defined _CLI_PCIE_H
#define _CLI_PCIE_H

/* Include Files */
#include "pci.h"

/* Performance Monitor CLI command */
extern const CLI_CMD_INFO gCliCmdPciePerf;

/* Port properties CLI command */
extern const CLI_CMD_INFO gCliCmdPciePortProp;

/* Host view CLI command */
extern const CLI_CMD_INFO gCliCmdPcieHostView;

/* Send msg CLI command */
extern const CLI_CMD_INFO gCliCmdPcieSendMsg;

/* Switch Info */
extern const CLI_CMD_INFO gCliCmdPcieSwitchInfo;

/* Bind Ds to vDSP */
extern const CLI_CMD_INFO gCliCmdPcieDsBindingToVdsp;

/* Unbind Ds from vDSP */
extern const CLI_CMD_INFO gCliCmdPcieVdspUnbind;

/* Attach Ds to Host */
extern const CLI_CMD_INFO gCliCmdPcieDsAssignToHost;

/* Detach Ds from Host */
extern const CLI_CMD_INFO gCliCmdPcieDsRelease;

/* Fabric view CLI command */
extern const CLI_CMD_INFO gCliCmdPcieFabricView;

/* Host port reconfiguration */
extern const CLI_CMD_INFO gCliCmdPcieStnReconfig;

/* Seed 64-bit counters of a specified type */
extern const CLI_CMD_INFO gCliCmdSeedCounters; 

/* Credit monitoring */
extern const CLI_CMD_INFO gCliCmdCreditMonitor;

/* LTSSM monitoring */
extern const CLI_CMD_INFO gCliCmdLtssmMonitor;


/* Emulate LTR message receive */
extern const CLI_CMD_INFO gCliCmdPcieLTRSendMsg;

#define pcieperfRefreshThreadStkSz 512

typedef struct _PCIE_PERF_DATA
{
    /* pointer to CLI session */
    PTR_CLI_SESSION_INFO PtrSessionInfo;
    /* Flag to exit memstat "self re-fresh" mode */ 
    BOOL ExitCommand;
}PCIE_PERF_DATA, *PTR_PCIE_PERF_DATA;

/**
 *
 * @Name:   cliPciePerf()
 *
 * @Description:    This command will display PCIe performance
 *                  statistics.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliPciePerf( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliPciePortProp()
 *
 * @Description:    This command will display PCIe port
 *                  properties.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS        The function returned successfully
 * @retval CLI_INVALID_PARAMETER     Invalid parameter passed in
 *
 * @retval CLI_STATUS_INVALID_SYNTAX Invalid syntax
 *
 *****************************************************************************/
CLI_STATUS cliPciePortProp( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliPcieHostView()
 *
 * @Description:    This command will display host view with
 *                  device information.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS          The function returned successfully
 * @retval CLI_INVALID_PARAMETER       Invalid parameter passed in
 * @retval CLI_INSUFF_MEM              Insufficient memory for
 *                                     allocation
 * @retval CLI_STATUS_INVALID_OP_MODE  Not operating in smart switch mode
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliPcieHostView( PTR_CLI_SESSION_INFO PtrSessionInfo );


/***
 *
 * @Name:   cliPcieSendMsg()
 *
 * @Description:    This command will send an MCPU message to a remote switch
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS          The function returned successfully
 * @retval CLI_INVALID_PARAMETER       Invalid parameter passed in
 * @retval CLI_INSUFF_MEM              Insufficient memory for allocation
 * @retval CLI_STATUS_INVALID_OP_MODE  Not operating in smart switch mode
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliPcieSendMsg( PTR_CLI_SESSION_INFO PtrSessionInfo );

/***
 *
 * @Name:   cliPcieSwitchInfo()
 *
 * @Description:    This command will display the Switch Properties
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS          The function returned successfully
 * @retval CLI_INSUFF_MEM              Insufficient memory for allocation
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliPcieSwitchInfo( PTR_CLI_SESSION_INFO PtrSessionInfo );

/***
 *
 * @Name:   cliPcieDsBindingToVdsp()
 *
 * @Description:    This command will bind a physical downstream port to a vDSP
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS           The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAMETER If parameters parsing/checks failed
 * @retval CLI_STATUS_INVALID_PORT      Invalid pDSP port or host port or vDSP Id
 * @retval CLI_STATUS_INVALID_OP_MODE   Invalid Operation Mode
 * @retval CLI_STATUS_IN_USE            If pDSP Port is already bound
 * @retval CLI_STATUS_FAILED            Operation Failed
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliPcieDsBindingToVdsp( PTR_CLI_SESSION_INFO PtrSessionInfo );

/***
 *
 * @Name:   cliPcieVdspUnbind()
 *
 * @Description:    This command will unbind the pDSP from vDSP in the specified
 *                  host domain
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS           The function returned successfully
 * @retval CLI_STATUS_INVALID_SYNTAX    Invalid number of parameters
 * @retval CLI_STATUS_INVALID_PARAMETER If parameters parsing/checks failed
 * @retval CLI_STATUS_INVALID_OP_MODE   Invalid Operation Mode
 * @retval CLI_STATUS_FAILED            Operation Failed
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliPcieVdspUnbind( PTR_CLI_SESSION_INFO PtrSessionInfo );

/***
 *
 * @Name:   cliPcieDsAssignToHost()
 *
 * @Description:    This command will assign a Downstream port to a host port
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS          The function returned successfully
 * @retval CLI_STATUS_INVALID_SYNTAX    Invalid number of parameters
 * @retval CLI_STATUS_INVALID_PARAMETER If parameters parsing/checks failed
 * @retval CLI_STATUS_INVALID_OP_MODE  Invalid Operation Mode
 * @retval CLI_STATUS_IN_USE           If DS Port is already assigned
 * @retval CLI_STATUS_FAILED           Operation Failed
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliPcieDsAssignToHost( PTR_CLI_SESSION_INFO PtrSessionInfo );

/***
 *
 * @Name:   cliPcieDsRelease()
 *
 * @Description:    This command will detaches a Downstream port from the host
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS           The function returned successfully
 * @retval CLI_STATUS_INVALID_SYNTAX    Invalid number of parameters
 * @retval CLI_STATUS_INVALID_PARAMETER If parameters parsing/checks failed
 * @retval CLI_STATUS_INVALID_OP_MODE   Invalid Operation Mode
 * @retval CLI_STATUS_FAILED            Operation Failed
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliPcieDsRelease( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliPcieFabricView()
 *
 * @Description:    This command will display fabric view with domain list.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS          The function returned successfully
 * @retval CLI_INVALID_PARAMETER       Invalid parameter passed in
 * @retval CLI_INSUFF_MEM              Insufficient memory for
 *                                     allocation
 * @retval CLI_STATUS_INVALID_OP_MODE  Not operating in smart switch mode
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliPcieFabricView( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliPcieStnReconfig()
 *
 * @Description:    This command will reconfigure the host ports on a
 *                  given station
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS               The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid parameter passed
 * @retval CLI_STATUS_INVALID_SYNTAX        Invalid command syntax
 * @retval CLI_STATUS_INSUFF_MEM            Insufficient memory for
 *                                          allocation
 * @retval CLI_STATUS_READ_ERR_CFG          Configuration read from XML failed
 * @retval CLI_STATUS_INVALID_OP_MODE       Not operating in smart switch mode
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliPcieStnReconfig( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliSeedCounters() 
 *
 * @Description:    This command seeds the counters of a specified type
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS               The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM     Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid parameter passed
 * @retval CLI_STATUS_INVALID_SYNTAX        Invalid command syntax
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliSeedCounters( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliCreditMonitor()
 *
 * @Description: This command sets up credit monitoring; prints out credit data
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS               The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM     Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid parameter passed
 *
 *****************************************************************************/
CLI_STATUS cliCreditMonitor( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliLtssmMonitor()
 *
 * @Description: This command sets up LTSSM monitoring; prints out LTSSM state
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS               The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM     Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid parameter passed
 *
 *****************************************************************************/
CLI_STATUS cliLtssmMonitor( PTR_CLI_SESSION_INFO PtrSessionInfo ); 


/***
 *
 * @Name:   cliPcieLTRSendMsg()
 *
 * @Description:    This command will simulate a LTR message from DS device
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS          The function returned successfully
 * @retval CLI_INVALID_PARAMETER       Invalid parameter passed in
 * @retval CLI_INSUFF_MEM              Insufficient memory for allocation
 * @retval CLI_STATUS_INVALID_OP_MODE  Not operating in smart switch mode
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliPcieLTRSendMsg( PTR_CLI_SESSION_INFO PtrSessionInfo );

#endif /*_CLI_PCIE_H*/
