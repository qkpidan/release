/***************************************************************************
 *                                                                         *
 *  (c) 2009-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliMisc.h
 *          Title:  Command Line Interface - Miscellaneous CLI commands.
 *     Programmer:  Shameer Puthalan
 *  Creation Date:  June 15, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  03/22/23  PT        DCSG01452742: Removed SMM test interface code.
 *  12/05/22  PT        DCSG01314154: Added prototype for SMM IPC test
 *  01/25/19  PU        PEXSW-537: Added Prototype for SysDMA Request CLI Command
 *  02/24/15  KAM       Initial version for Tiger based on Cub
 *
 *
 * Description
 * ------------
 *  This header file contains all CLI commands and function declaration
 *  that does not fall to any specific category.
 *
 *-----------------------------------------------------------------------------
 */

#if !defined _CLI_MISC_H
#define _CLI_MISC_H


/*CLI command list*/
extern const CLI_CMD_INFO gCliCmdFan;
extern const CLI_CMD_INFO gCliCmdFauLt;
extern const CLI_CMD_INFO gCliCmdSysDma;

/**
 * @Name:   cliFanControl()
 *
 * @Description:    This CLI command controls the speed of the fan and
 *                  reads the speed in RPM.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @retval #CLI_STATUS_SUCCESS                 CLI command is executed successfully
 * @retval #CLI_STATUS_INVALID_PARAMETER       Input parameter is not valid
 *
 *
 *****************************************************************************/
CLI_STATUS cliFanControl( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 * @Name:   cliFaultFirmware()
 *
 * @Description:    This CLI API faults the firmware.  This is for debug and
 *                  test usage only.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliFaultFirmware( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliSysDmaTest()
 *
 * @Description:   Trigger a continuous SysDMA Test
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 ******************************************************************************/
CLI_STATUS cliSysDmaTest( PTR_CLI_SESSION_INFO PtrSessionInfo );

#endif /* _CLI_MISC_H*/
