/***************************************************************************
 *                                                                         *
 *  (c) 2009-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliUplDl.h
 *          Title:  Command Line Interface - Upload/Download.
 *     Programmer:  Shameer Puthalan
 *  Creation Date:  June 15, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  02/15/23  GH        DCSG01373140: Remove code for Ethernet support
 *  05/10/17  DJG       SCGCQ01332193: Restored tftp functionality.
 *  02/24/15  KAM       Initial version for Tiger based on Cub
 *
 *
 * Description
 * ------------
 *  This header file contains upload/Download related CLI commands and function declaration.
 *
 *-----------------------------------------------------------------------------
 */

#if !defined _CLI_UPLOAD_DOWNLOAD_H
#define _CLI_UPLOAD_DOWNLOAD_H


/*CLI upload/Download command list*/
extern const CLI_CMD_INFO gCliCmdFul;
extern const CLI_CMD_INFO gCliCmdFdl;
extern const CLI_CMD_INFO gCliCmdMul;
extern const CLI_CMD_INFO gCliCmdMdl;
extern const CLI_CMD_INFO gCliCmdBuffsize;


/**
 * @Name:   cliFileDown()
 *
 * @Description: This function will download file using XModem
 *             file transfer protocol.The parameter to
 *             xFileRcveByte are as follows.
 *
 *             regNum   - Flash Region Number.
 *             fAddress - Flash region Address.
 *             fErase   - Erase flag to erase region before
 *                        write operation.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/

CLI_STATUS cliFileDown( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 * @Name:   cliFileUp()
 *
 * @Description: This function will upload file using XModem
 *             file transfer protocol.The parameter to
 *             xFileTransByte are as follows.
 *
 *             regNum   - Flash Region Number.
 *             fAddress - Flash region Address.
 *             fSize    - File size in Bytes.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliFileUp( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 * @Name:   cliMemDown()
 *
 * @Description: This function download file using XModem file transfer
 *               protocol.The parameter to xFileRcveByte are as follows.
 *
 *          regNum  - Dummy input parameter with garbage data(Flash Specific Input).
 *          expAdd  - Expander Address.
 *          fErase  - Dummy input parameter with invalid data(Flash Specific Input).
 *          memType - This parameter must be M for Memory write.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliMemDown( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 * @Name:   cliMemUp()
 *
 * @Description: This function Upload file using XModem file transfer
 *               protocol.The parameter to xFileTransByte are as follows.
 *
 *          regNum  - Dummy input parameter with garbage data(Flash Specific Input).
 *          expAdd  - Expander Address.
 *          fSize   - File size in Bytes.
 *          memType - This parameter must be M for Memory write.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliMemUp( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 * @Name:   cliGetBufferSize()
 *
 * @Description: Command handler for buffsize CLI command. This function uses
 *               rwBufferGetSize() function to read buffer size of the specified
 *               buffer id and prints the same of CLI screen.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *             structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliGetBufferSize( PTR_CLI_SESSION_INFO PtrSessionInfo );


#endif /*_CLI_UPLOAD_DOWNLOAD_H*/



