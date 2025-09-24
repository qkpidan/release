/***************************************************************************
 *                                                                         *
 *  (c) 2015-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliUplDl.c
 *          Title:  Command line interface - Upload/Download
 *     Programmer:  Shameer Puthalan
 *  Creation Date:  June 15, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  02/15/23  GH        DCSG01373140: Remove code for Ethernet support
 *  01/21/22  VP        DCSG01122035: Update CLI cmds for argument validation
 *  06/22/20  VP        DCSG00248855: Enhance error message when log is disabled
 *  04/23/19  HS        PEXSW-1026: Allow TCP/IP CLI commands if Ethernet is
 *                      enabled in SBR.
 *  05/10/17  DJG       SCGCQ01332193: Restored cli tcp/ip command support.
 *  03/31/16  BP        SCGCQ01046333: Renamed SSPT include to SCSI.
 *  03/28/16  BP        SCGCQ01046330: Added include for sspTCmdHandler.h
 *  02/24/15  KAM       Initial version for Tiger based on Cub
 *
 *
 * Description
 * ------------
 *  This file defines Upload/Download related CLI commands and functions
 *
 *-----------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "fileStructure.h"
#include "cliCore.h"
#include "cliCommon.h"
#include "cliUplDl.h"
#include "scsiCmdHandler.h"
#include "readWriteBuffer.h"
#include "xmodem.h"
#include "cliUart.h"


/*CLI Upload/Download related commands*/
const CLI_CMD_INFO gCliCmdFul       =   {
                                "ful",
                                "    File upload             ful <BufferID(H)> <Offset(H)> [<Size(D)>]\r\n\n",
                                2,
                                3,
                                cliFileUp
                            };

const CLI_CMD_INFO gCliCmdFdl       =   {
                                "fdl",
                                "    File download           fdl <BufferID(H)> <Offset(H)> <Erase(*)>\r\n"
                                "                             - Erase is replaced with \"Y\" or \"N\"\r\n\n",
                                3,
                                3,
                                cliFileDown
                            };

const CLI_CMD_INFO gCliCmdMul       =   {
                                "mul",
                                "    Memory upload           mul <MemoryAddress(H)> <Size(D)>\r\n\n",
                                2,
                                2,
                                cliMemUp
                            };

const CLI_CMD_INFO gCliCmdMdl       =   {
                                "mdl",
                                "    Memory download         mdl <MemoryAddress(H)>\r\n\n",
                                1,
                                1,
                                cliMemDown
                            };

const CLI_CMD_INFO gCliCmdBuffsize  =   {
                                "buffsize",
                                "    Show buffer size        buffsize <BufferID(H)>\r\n\n",
                                1,
                                1,
                                cliGetBufferSize
                            };


/**
 * @Name:   cliFileDown()
 *
 * @Description: This function will download file using XModem
 *             file transfer protocol. The parameter to
 *             xFileRcveByte are as follows.
 *
 *             bufferId   - Buffer identifier.
 *             bufferoffset - Starting offset with the buffer.
 *             fErase   - Erase flag to erase region before
 *                        write operation.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliFileDown( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U32     rcvBits = 0;
    S32     retFDVal = 0;
    U32     bufferId = RW_BUFFER_ID_INVALID;
    U8      invalidChar = 0;
    U8      fErase = 'Y';
    U32     bufferOffset = 0;
    PTR_FILE_RECORD ptrFileRecord;
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    fprintf(&(PtrSessionInfo->OutFileHandle),
           "\r\n Please Use XModem Protocol for File Transmission. \r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle),
           "\r\n Use Q Or q to quit Download before starting XModem. \r\n");
    fflush(&(PtrSessionInfo->OutFileHandle));

    retFDVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%x%c",
                     &bufferId, &invalidChar);
    if( ( retFDVal == 1 ) && ( bufferId < RW_BUFFER_ID_INVALID ) )
    {
        /* Get the bufferoffset, validation will be done in the R/W buffer API(s). */
        retFDVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%x%c",
                          &bufferOffset, &invalidChar);
        if( retFDVal == 1 )
        {
            /* Read erase option if user has provided one.
             * By default erase option is Yes
             */
            if( PtrSessionInfo->TokenInCmdRcd  > 3 )
            {
                retFDVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[3], "%c%c",
                             &fErase, &invalidChar);
            }

            ptrFileRecord = fileGetRecord(&(PtrSessionInfo->OutFileHandle));

            if( (retFDVal == 1) && (ptrFileRecord != NULL) &&
                (( fErase | 0x20 ) == 'y' ||  ( fErase | 0x20 ) == 'n') )
            {
                /* Read bytes using XModem protocol.*/
                if( (STDIO_UART_IO_HANDLE == ptrFileRecord->Header.InterfaceHandle) ||
                    (STDIO_FW_FAULT_IO_HANDLE == ptrFileRecord->Header.InterfaceHandle) )
                {
                    /** XMODEM file transfer over UART based cli session.
                     *  fault console is currently only on UART
                     */
                    rcvBits = xFileRcveByte(bufferId, bufferOffset, fErase,
                                cliUartXmodemCallback, PtrSessionInfo);
                }

                if( rcvBits == 0 )
                {
                    cliStatus = CLI_STATUS_XFER_FAILED;
                }
                else
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "\r\n\n Received %d Bytes", rcvBits);
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "\r\n Buffer Download Complete \r\n");
                }
            }
            else
            {
                cliStatus = CLI_STATUS_INVALID_ERASE_PARAM;
            }
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }
    }
    else
    {
        cliStatus = CLI_STATUS_INVALID_BUF_ID;
    }
    return cliStatus;
}


/**
 * @Name:   cliFileUp()
 *
 * @Description: This function will upload file using XModem
 *             file transfer protocol.The parameter to
 *             xFileTransByte are as follows.
 *
 *             bufferId   - Buffer identifier.
 *             bufferoffset - Starting offset with the buffer.
 *             fSize    - File size in Bytes.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliFileUp( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U32     txBits = 0;
    S32     retFDVal = 0;
    U32     bufferId = RW_BUFFER_ID_INVALID;
    U8      invalidChar = 0;
    U32     fSize = 0;
    U32     bufferOffset = 0;
    U32     bufferSize = 0;
    PTR_FILE_RECORD ptrFileRecord;
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    /* Get the Buffer ID. */
    retFDVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1],
                       "%x%c", &bufferId, &invalidChar);
    if( ( retFDVal == 1 ) && ( bufferId < RW_BUFFER_ID_INVALID ) )
    {
        ptrFileRecord = fileGetRecord(&(PtrSessionInfo->OutFileHandle));

        /* Get the bufferoffset, validation will be done in the R/W buffer API(s). */
        retFDVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%x%c",
                         &bufferOffset, &invalidChar);
        if( (retFDVal == 1) && (ptrFileRecord != NULL) )
        {
            if (((bufferId == RW_BUFFER_ID_LOGICAL_LOG_DECODE) ||
                 (bufferId == RW_BUFFER_ID_LOGICAL_LOG)          ) &&
                (haliLogGetBufferParameters(&bufferSize) == FALSE))
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "Logging Disabled\r\n\n");
                cliStatus = CLI_STATUS_SUCCESS;
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\n Please Use XModem Protocol to Receive File. \r\n");
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\n Use Q Or q to quit upload before starting XModem. \r\n");
                fflush(&(PtrSessionInfo->OutFileHandle));

                /* Get Size of File in bytes. */
                retFDVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[3], "%d%c",
                                     &fSize, &invalidChar);
                if( retFDVal == 1 )
                {
                    /* Transmit bytes using XModem protocol.*/
                    if( STDIO_UART_IO_HANDLE == ptrFileRecord->Header.InterfaceHandle )
                    {
                        /* XMODEM file transfer over UART based cli session.*/
                        txBits = xFileTransByte(bufferId, bufferOffset, fSize,
                                    cliUartXmodemCallback, PtrSessionInfo);
                    }

                    if( txBits == 0 )
                    {
                        cliStatus = CLI_STATUS_XFER_FAILED;
                    }
                    else
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                                "\r\n\n Transmitted %d Bytes \r", txBits);
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                                "\r\n Buffer Upload Complete \r\n");
                    }
                }
                else
                {
                    /*
                     * No size parameter was entered, use the maximum buffer size.
                     */
                    fSize = rwBufferGetSize( (RW_BUFFER_ID)bufferId, RW_BUFFER_OP_READ );

                    /* TokenInCmdRcd is verified to return error in case of
                     * invalid 4th token or more than 4 token.
                     */
                    if( ( fSize != RW_BUFFER_INVALID_SIZE ) && ( PtrSessionInfo->TokenInCmdRcd < 4) )
                    {
                        /* Transmit bytes using XModem protocol.*/
                        if( STDIO_UART_IO_HANDLE == ptrFileRecord->Header.InterfaceHandle )
                        {
                            /* UART based cli session.*/
                            txBits = xFileTransByte(bufferId, bufferOffset, fSize,
                                        cliUartXmodemCallback, PtrSessionInfo);
                        }

                        if( txBits == 0 )
                        {
                            cliStatus = CLI_STATUS_XFER_FAILED;
                        }
                        else
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "\r\n\n Transmitted %d Bytes \r", txBits);
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                   "\r\n Buffer Upload Complete \r\n");
                        }
                    }
                    else
                    {
                        cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    }
                }
            }
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_ADDRESS;
        }
    }
    else
    {
        cliStatus = CLI_STATUS_INVALID_BUF_ID;
    }
    return cliStatus;
}


/**
 * @Name:   cliMemDown()
 *
 * @Description: This function download file using XModem file transfer
 *               protocol.The parameter to xFileRcveByte are as follows.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliMemDown( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U32     rcvBits = 0;
    S32     retFDVal = 0;
    U8      invalidChar = 0;
    U32     bufferId = RW_BUFFER_ID_SPECIAL_8_BIT_ACCESS;
    U32     bufferOffset;
    U8      fErase = 'n';
    PTR_FILE_RECORD ptrFileRecord;
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    fprintf(&(PtrSessionInfo->OutFileHandle),
            "\r\n Please Use XModem Protocol for File Transmission. \r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle),
            "\r\n Use Q Or q to quit Download before starting XModem. \r\n");
    fflush(&(PtrSessionInfo->OutFileHandle));

    ptrFileRecord = fileGetRecord(&(PtrSessionInfo->OutFileHandle));

    /* Get the buffer offset, which corresponds to the memory address to download. */
    retFDVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%x%c",
                     &bufferOffset, &invalidChar);
    if( (retFDVal == 1) && (ptrFileRecord != NULL) )
    {
        /*
         * Read bytes using XModem protocol. The buffer API(s) will perform
         * validation on the input parameters.
         */
        if( STDIO_UART_IO_HANDLE == ptrFileRecord->Header.InterfaceHandle )
        {
            /* XMODEM file transfer over UART based cli session.*/
            rcvBits = xFileRcveByte(bufferId, bufferOffset, fErase,
                        cliUartXmodemCallback, PtrSessionInfo);
        }

        if( rcvBits == 0 )
        {
            cliStatus = CLI_STATUS_XFER_FAILED;
        }
        else
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    " \r\n\n Received %d Bytes", rcvBits);
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "\r\n Memory Download Complete \r\n");
        }
    }
    else
    {
        cliStatus = CLI_STATUS_INVALID_ADDRESS;
    }
    return cliStatus;
}


/**
 * @Name:   cliMemUp()
 *
 * @Description: This function Upload file using XModem file transfer
 *               protocol.The parameter to xFileTransByte are as follows.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliMemUp( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U32     txBits = 0;
    S32     retFDVal = 0;
    U32     bufferId = RW_BUFFER_ID_SPECIAL_8_BIT_ACCESS;
    U32     bufferOffset;
    U8      invalidChar = 0;
    U32     fSize = 0;
    PTR_FILE_RECORD ptrFileRecord;
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    fprintf(&(PtrSessionInfo->OutFileHandle),
            "\r\n Please Use XModem Protocol for File Transmission. \r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle),
            "\r\n Use Q Or q to quit upload before starting XModem. \r\n");
    fflush(&(PtrSessionInfo->OutFileHandle));

    /* Get the buffer offset, which corresponds to the memory address to upload. */
    retFDVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%x%c",
                      &bufferOffset, &invalidChar);
    if( retFDVal == 1 )
    {
        ptrFileRecord = fileGetRecord(&(PtrSessionInfo->OutFileHandle));

        /* Get Size of File in bytes. */
        retFDVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                          &fSize, &invalidChar);
        if( (retFDVal == 1) && (ptrFileRecord != NULL) )
        {
            /*
             * Transmit file using XModem protocol. The buffer API(s) will perform
             * validation on the input parameters.
             */
            if( STDIO_UART_IO_HANDLE == ptrFileRecord->Header.InterfaceHandle )
            {
                /* XMODEM file transfer over UART based cli session.*/
                txBits = xFileTransByte(bufferId, bufferOffset, fSize,
                            cliUartXmodemCallback, PtrSessionInfo);
            }

            if( txBits == 0 )
            {
                cliStatus = CLI_STATUS_XFER_FAILED;
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\n\n Transmitted %d Bytes \r", txBits);
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\n Memory Upload Complete \r\n");
            }
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_FILE_LEN;
        }
    }
    else
    {
        cliStatus = CLI_STATUS_INVALID_ADDRESS;
    }
    return cliStatus;
}


/**
 * @Name:   cliGetBufferSize()
 *
 * @Description: Command handler for buffsize CLI command. This function uses
 *               rwBufferGetSize() function to read buffer size of the specified
 *               buffer id and prints the same on the CLI screen.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *             structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliGetBufferSize( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U32 bufferId;
    char invalidChar;
    S32 retVal = 0;
    U32 buffSize = RW_BUFFER_INVALID_SIZE;
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    /* Get the buffer ID. */
    retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%x%c",
                      &bufferId, &invalidChar);
    if( retVal == 1 )
    {
        if( bufferId < RW_BUFFER_ID_INVALID )
        {
            /* use RW_BUFFER_OP_READ to get the size of read-only buffers as well */
            buffSize = rwBufferGetSize( (RW_BUFFER_ID)bufferId, RW_BUFFER_OP_READ );
            if( buffSize == RW_BUFFER_INVALID_SIZE )
            {
                cliStatus = CLI_STATUS_INVALID_BUF_ID;
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                                "\r\n\n Size in Bytes : %d \r\n",buffSize);
            }
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_BUF_ID;
        }
    }
    else
    {
        cliStatus = CLI_STATUS_INVALID_PARAMETER;
    }
    return cliStatus;
}




