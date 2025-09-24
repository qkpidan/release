/***************************************************************************
 *                                                                         *
 *  (c) 2015-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliFwFaultConsole.c
 *          Title:  Command line interface - F/W Fault Console command register
 *     Programmer:  Shameer Puthalan
 *  Creation Date:  June 15, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  01/21/22  VP        DCSG01122035: Update CLI registration for new arguments
 *  09/12/17  JM        SCGCQ01443298: Enabled memstat, reset and coredump.
 *  06/16/16  KAM       SCGCQ01040946: Enabled additional commands.
 *  03/28/16  BP        SCGCQ01046330: Removed #include cliSas.h
 *  02/24/15  KAM       Initial version for Tiger based on Cub
 *
 *
 * Description
 * ------------
 *  This file implements weak function cliFwFaultConsoleCmdRegister()
 *  declared in cliCore.h.
 *
 *-----------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "fileStructure.h"
#include "cliCore.h"
#include "cliCommon.h"
#include "cliPlatform.h"
#include "cliUplDl.h"
#include "cliMisc.h"


/*
 * This list holds all f/w fault console specific CLI commands
 * Add f/w fault console specific CLI commandinfo Pointer (PTR_CLI_CMD_INFO) to this array.
 * cliFwFaultConsoleCmdRegister() registers all commands in this list with CLI core
 */
static const CLI_CMD_INFO *sPtrFwFaultConsoleCmdList[] =
    {
        /* Memory commands */
        &gCliCmdMr8,
        &gCliCmdMr16,
        &gCliCmdMr32,
        &gCliCmdMw8,
        &gCliCmdMw16,
        &gCliCmdMw32,
        /* CLI commands - Platform */
        &gCliCmdThread,
        /* CLI - Trace */
        &gCliCmdShowtrace,
        &gCliCmdRev,
        &gCliCmdRreg,
        /* CLI - Logs */
        &gCliCmdShowlogs,
        /* CLI - Flash*/
        &gCliCmdFdl,
        &gCliCmdRegerase,
        /* CLI Flash Table */
        &gCliCmdFlashtblinfo,
        /* CLI - Memory Stats */
        &gCliCmdMemstat,
        /* CLI - Coredump */
        &gCliCmdCoreDump,
        /* CLI - Reset */
        /* NOTE: 'reset' with no parameters
           works. 'reset watchdog' is inoperational
           for fault console. This is because the
           Fault console is only active in debug builds
           and watchdog timer is disabled for debug
           builds to allow debugger to use breakpoints
           and pause the CPU. */
        &gCliCmdReset
    };


/**
 * @Name:   cliFwFaultConsoleCmdRegister()
 *
 * @Description: This function registers all CLI commands specific to CLI
 *              f/w fault console.Invoked by cliFwFaultConsoleInit()
 * @param PtrCliCmdList - Pointer to the CLI Command List
 *               structure.
 *
 *****************************************************************************/
void cliFwFaultConsoleCmdRegister( PTR_CLI_CMD_LIST PtrCliCmdList )
{
    U16 cmdCount;
    U16 inx;

    /* No. entries in PtrReleaseBldCliCmdList */
    cmdCount = sizeof(sPtrFwFaultConsoleCmdList)/sizeof(sPtrFwFaultConsoleCmdList[0]);

    /* Travese through the list and register all commands with CLI core */
    for( inx = 0; inx < cmdCount; inx++ )
    {
        cliRegisterCommand(sPtrFwFaultConsoleCmdList[inx]->PtrCmdName,
                           sPtrFwFaultConsoleCmdList[inx]->PtrOneLineHelp,
                           sPtrFwFaultConsoleCmdList[inx]->MinArgCount,
                           sPtrFwFaultConsoleCmdList[inx]->MaxArgCount,
                           sPtrFwFaultConsoleCmdList[inx]->PtrToFunCall,
                           PtrCliCmdList);
    }
}


/**
 *
 * @Name:   cliFaultConsoleTxBytes()
 *
 * @Description: This function sends data over UART using low level UART Tx API
 *
 * @param PtrBuffer - Caller supplied buffer pointer containing
 *                    data to be transmitted.
 *
 * @param NumBytesToTransmit - Number of bytes to be transmitted.
 *
 * @note The function uses UART in polling mode and should be used only in fault
 *       console. This function is not intended to be used during normal firmware
 *       operation.
 *
 *****************************************************************************/
void cliFaultConsoleTxBytes( U8 *PtrBuffer, U32 NumBytesToTransmit )
{
    int byteIndex;

    for( byteIndex = 0; byteIndex < NumBytesToTransmit; byteIndex++ )
    {
        /* Send character one by one */
        haliUartLowLevelPutChar(PtrBuffer[byteIndex]);
    }
}


/**
 *
 * @Name:   cliFaultConsoleRxBytes()
 *
 * @Description: This function receives data over UART using low level UART Rx API
 *
 * @param PtrBuffer - Caller supplied buffer pointer where data will be stored
 *
 * @param NumBytesToReceive - Number of bytes to receive.
 *
 * @param PtrActualNumBytesRcvd -  Pointer to actual number of bytes received. This
 *                                 value will be updated by this function.
 *
 * @param Timeout - Maximum number of milliseconds to wait for.
 *
 * @note The function uses UART in polling mode and should be used only in fault
 *       console. This function is not intended to be used during normal firmware
 *       operation.
 *
 *****************************************************************************/
void cliFaultConsoleRxBytes( U8 *PtrBuffer, U32 NumBytesToReceive, PU32 PtrActualNumBytesRcvd,
                             U32 Timeout )
{
    int byteIndex, delayLoopCount;
    S32 rxData;

    *PtrActualNumBytesRcvd = 0;

    /* Receive bytes one by one */
    for( byteIndex = 0; byteIndex < NumBytesToReceive; byteIndex++ )
    {
        delayLoopCount = 0;

        /* Inner loop. Implements basic timeout using haliDelayUSec function */
        while(1)
        {
            /* Check Rx FIFO for byte received */
            rxData = haliUartLowLevelGetChar();

            /* No byte received, try again after 1 usec*/
            if( rxData == EOF )
            {
                if( delayLoopCount > ( Timeout * 1000 ) )
                {
                    break;
                }
                else
                {
                    haliDelayUSec(1);
                    delayLoopCount++;
                    continue;
                }
            }
            else
            {
                /* Byte received. Store the byte received in user supplied buffer */
                PtrBuffer[byteIndex] = rxData;
                *PtrActualNumBytesRcvd = *PtrActualNumBytesRcvd + 1;

                /* This breaks from the inner loop and continues for reception of
                 * next character
                 */
                break;
            }
        }

        if( delayLoopCount > ( Timeout * 1000 ) )
        {
            /* Timeout detected in inner loop. So break from the outer loop as well */
            break;
        }
    }
}
