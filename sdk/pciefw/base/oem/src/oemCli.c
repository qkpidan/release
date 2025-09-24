/***************************************************************************
 *                                                                         *
 *  (c) 2016-2012 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  oemCli.c
 *          Title:  Command line interface - OEM Init
 *     Programmer:  Shameer Puthalan
 *  Creation Date:  July 30, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  01/21/22  VP        DCSG01122035: Update  CLI registration for new arguments
 *  04/19/16  BP        SCGCQ01051249: Cleaned up Doxygen tags.
 *  04/19/16  BP        Initial version for Dragon adapted from Cub.
 *
 *
 * Description
 * ------------
 *  This file implements weak function oemCliInit() declared in cliCore.h.
 *
 *-----------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "fileStructure.h"
#include "cliCore.h"
#include "cliCommon.h"


/* OEMs can place pointers to OEM specific CLI commands in sPtrOemCliCmdList
 * and define ENABLE_OEM_CLI_CMD as 1 to register OEM CLI commands with CLI core.
 */
 #define ENABLE_OEM_CLI_CMD 0

 #if( ENABLE_OEM_CLI_CMD )

 /* Example CLI command handler function declaration */
 static CLI_STATUS oemCliSampleCmdHandler( PTR_CLI_SESSION_INFO PtrSessionInfo );

 /* Example OEM CLI command to demonstrate how to add new OEM
  * CLI commands
  */
 const CLI_CMD_INFO gOemCliSampleCmd = {
     /* command name */
     "oemclisample",

     /* command help string */
     "    Sample OEM CLI command   oemclisample\r\n\n",

     /* required numer of parameters */
     0,

     /* maximum numer of parameters */
     0,

     /* command handler function pointer */
     oemCliSampleCmdHandler
 };



/*
 * This array holds all OEM specific CLI commands.
 * OEMs can place pointers to OEM specific CLI commands in this array.
 * oemCliInit() registers all CLI commands in the array with CLI Core.
 *
 * Pointer to a sample OEM CLI command is placed in this array to demonstrate
 * the usage. This sample CLI command will be available in CLI sessions if
 * ENABLE_OEM_CLI_CMD is enabled
 */
static const CLI_CMD_INFO *sPtrOemCliCmdList[] ={ &gOemCliSampleCmd };

/**
 * @Name:   oemCliInit()
 *
 * @Description: This function is exported weakly by CLI core (cliCore.c).
 *               This function is redefined to register OEM specific
 *               CLI commands.
 *
 * @param PtrCliCmdList - Pointer to the CLI Command List
 *               structure.
 *
 *****************************************************************************/
void oemCliInit( PTR_CLI_CMD_LIST PtrCliCmdList )
{
    U16 cmdCount;
    U16 inx;

    /* No. of entries in sPtrOemCliCmdList */
    cmdCount = sizeof(sPtrOemCliCmdList)/sizeof(sPtrOemCliCmdList[0]);

    /* Traverse through the list and register all commands with CLI core */
    for( inx = 0; inx < cmdCount; inx++ )
    {
        cliRegisterCommand(sPtrOemCliCmdList[inx]->PtrCmdName,
                           sPtrOemCliCmdList[inx]->PtrOneLineHelp,
                           sPtrOemCliCmdList[inx]->MinArgCount,
                           sPtrOemCliCmdList[inx]->MaxArgCount,
                           sPtrOemCliCmdList[inx]->PtrToFunCall,
                           PtrCliCmdList);
    }
}


/**
 * @Name:   oemCliSampleCmdHandler()
 *
 * @Description: This function is added to demonstrate how to add new OEM
 *               specific CLI commands.
 *
 * @param PtrSessionInfo - Pointer to the CLI Command List
 *                         structure.
 *
 ******************************************************************************/
CLI_STATUS oemCliSampleCmdHandler( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    /* Print something on display */
     fprintf( &(PtrSessionInfo->OutFileHandle),
        "Hello from Sample OEM CLI command\n" );

     return CLI_STATUS_SUCCESS;
}

#endif /* ENABLE_OEM_CLI_CMD */
