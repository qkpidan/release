/***************************************************************************
 *                                                                         *
 *  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliCore.c
 *          Title:  Command line interface
 *     Programmer:  Prashant Badgujar
 *  Creation Date:  March 27, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  07/10/24  GH   DCSG01754410: Correct previous CSET DCSG01733859 (of DCSG01718435) 
 *  06/13/24  GH   DCSG01733859: CSET of DCSG01718435: Exclude cmds from pTrace CLI 
 *                               from cmd history
 *  06/06/24  GH   DCSG01730412: Improve handling of up & down arrows for cmd history
 *  01/09/24  GH   DCSG01633283: Store only cmd different from the last in history 
 *  12/15/23  GH   DCSG01611385: Add support for "history" command
 *  02/15/23  GH   DCSG01373140: Remove code for Ethernet support
 *  02/08/23  JA   DCSG01419559: CSET DCSG01416230: Corrected the help text for 'reset' command
 *  12/26/22  JA   DCSG01388563: Fix CLI parse code to skip execution for a command
 *                               with no token count
 *  03/16/22  GH   DCSG01159263: Fixed inband cli issues on "clear" and param # check
 *  03/08/22  RS   DCSG01156506: Coverity fixes.
 *  02/10/22  SYI  DCSG01113340: CSET DCSG00969149: Added INVALID DOMAIN
 *                               error for showroutetbl cli cmd
 *  01/21/22  VP   DCSG01122035: Update CLI registration for new arguments
 *  10/22/21  MC   DCSG01052811: Fix bug in checking the extended key code logic
 *  04/16/21  KB   DCSG00949236: Improved error strings for unsupported commands
 *  01/18/21  KB   DCSG00382639: Added I2C CLI support
 *  12/18/20  PS   DCSG00420140: Update cliCommandPrompt to check MemTest Flag
 *  08/20/20  SR   DCSG00315994:Pcie switch version changed in Atlas2 banner
 *  11/25/19  PS   PEXSW-1528: Updated expander to switch for sgxinfo istwi
 *  08/28/19  SAN  PEXSW-1390: Add CLI 'clear' command to clear the terminal
 *  08/05/19  SAN  PEXSW-1362: Add framework for supporting extended key inputs
 *  05/22/19  PS   PEXSW-1167:Port Changes from CQ ID SCGCQ01731293
 *                 - Telnet sessions when closed by the client may
 *                   not always release all resources
 *  04/30/19  PU   PEXSW-682: Add string for CLI_STATUS_IN_USE
 *  04/24/19  PRV  PEXSW-1112: Fix CID13866 Truncated return value
 *  01/12/19  KF   PEXSW-782: add Revision info to CLI signon
 *  02/06/18  BP   SCGCQ00997156: Remove unused errorString and status entries.
 *  12/14/17  JM   SCGCQ01533294: Change CLI start banner to display
 *                 'PEX88000 Series PCIe 4.0 Switch'.
 *  10/11/17  VHM  SCGCQ01473057: Added MCTP Cli initialization call.
 *  05/22/17  SAN  SCGCQ01349996: Fix user command getting clobbered on ENTER
 *  05/10/17  DJG  SCGCQ01332193: Restored cli telnet and tftp support.
 *  04/14/17  JM   SCGCQ01204599: Changed CLI_STATUS_INVALID_PORT to
 *                 CLI_STATUS_INVALID_INITIATOR for clarity.
 *  03/06/17  BP   SCGCQ01212526: Added CLI_STATUS_INVALID_OP_MODE
 *  12/05/16  SAN  SCGCQ01051222: Minor formatting changes for cleaner output
 *  08/29/16  BP   SCGCQ01170352: Updated naming for Atlas
 *  04/19/16  BP   SCGCQ01051249: Cleaned up Doxygen tags.
 *  02/24/15  KAM  Initial version for Tiger based on Cub
 *
 *
 * Description
 * ------------
 *  This file contains API for command line interface.
 *
 *  NOTE:   When adding calls to haliAssert or haliFault within this module,
 *          be aware that some functions within this file are called from the
 *          fault handler itself.
 *
 *          To add CLI commands to the firmware fault handling monitor, add
 *          them in the cliFwFaultConsoleCmdRegister function.
 *
 *-----------------------------------------------------------------------------
 */


#include "string.h"
#include "haliApi.h"
#include "fileStructure.h"
#include "cliCore.h"
#include "fwInit.h"
#include "cliCommon.h"
#include "cliPlatform.h"
#include "cliUplDl.h"
#include "inBandUart.h"
#include "oemPlatform.h"
#include "fwTraceDebug.h"
#if ( ENABLE_MCTP_TEST_HARNESS )
#include "cliMctp.h"
#endif
#if ( COSIM && ENABLE_I2C_TEST_HARNESS )
#include "cliI2c.h"
#endif

/* Time in milliseconds for which the maximum telnet/SSH connections exceeded
 * message should be displayed before closing the connection.
 */
#define MAX_SESSION_EXCEEDED_MSG_DISPLAY_MS (2000U)


/* Help command info */
#define CMD_HELP_MIN_ARG_COUNT  0U
#define CMD_HELP_MAX_ARG_COUNT  1U

static const PU8 sCmdHelp = "help";
static const PU8 sHlpHelp = "    CLI Help                help [Command]\r\n"
                            "                                - X means a mandatory argument described as x\r\n"
                            "                                - [X] means an optional argument\r\n"
                            "                                - <X> means replace argument with value\r\n"
                            "                                - X(D) means a decimal value\r\n"
                            "                                - X(H) means a hexadecimal value\r\n"
                            "                                - X(*) means special formatting is specified\r\n"
                            "                                - X(s) means a decimal value in seconds\r\n"
                            "                                - X(ms) means a decimal value in milliseconds\r\n"
                            "                                - opt1|opt2|opt3 means literally specify\r\n"
                            "                                  \"opt1\", \"opt2\", or \"opt3\"\r\n"
                            "                                - X1 X2 ... means a variable number\r\n"
                            "                                  of arguments\r\n\n";
static const PU8 sPtrHelpHeader = "    Test                    Command";

/* 'Clear' command info */
#define CMD_CLEAR_MIN_ARG_COUNT  0U
#define CMD_CLEAR_MAX_ARG_COUNT  0U

static const PU8 sCmdClear = "clear";
static const PU8 sHlpClear = "    Clears the terminal     clear\r\n\n";

static const PU8 sPtrCliCmdNotFound = "Invalid command. Use 'help' for CLI command reference.\r\n";

/* This object holds all common CLI commands registered with CLI core */
static CLI_CMD_LIST sCliCmdList = {0};

/* These structures hold the session information and the command table for the
 * fault handler CLI interface.
 */
static CLI_SESSION_INFO     sCliFwFaultSessionInfo;
/* Flag to avoid multiple initialization of CLI Core */
static BOOL sCliCoreInitialized = FALSE;

/* Command history related */
#define ASCII_BEL       (0x07)       // (Bell) 
static char    gCliHistory[CLI_HISTORY_LENGTH][CLI_MAX_CMD_LINE_LENGTH];
static U32     gCliHistoryAddToIndex;
static U32     gCliHistoryIterateIndex;
static U32     gTotalCmd; // # of cmds in history buffer, up to CLI_HISTORY_LENGTH,  
                          // introduced to allow wrapping around fewer cmds
char* cliHistoryGetNext(void);
char* cliHistoryGetPrevious(void);


static const char *errorString[] =
{
    {""},                                                       //CLI_STATUS_SUCCESS
    {"Invalid Command Syntax!"},                                //CLI_STATUS_INVALID_SYNTAX
    {"Invalid Write Type!"},                                    //CLI_STATUS_INVALID_WRT_TYPE
    {"Invalid Address!"},                                       //CLI_STATUS_INVALID_ADDRESS
    {"Invalid Parameter!"},                                     //CLI_STATUS_INVALID_PARAMETER
    {"Invalid Memory Length!"},                                 //CLI_STATUS_INVALID_MEM_LEN
    {"Data Overflow. Valid Range is 00 to FF."},                //CLI_STATUS_DATA_OVERFLOW_8
    {"Data Overflow. Valid Range is 0000 to FFFF."},            //CLI_STATUS_DATA_OVERFLOW_16
    {"Data Overflow. Valid Range is 00000000 to FFFFFFFF."},    //CLI_STATUS_DATA_OVERFLOW_32
    {"Invalid Write data!"},                                    //CLI_STATUS_INVALID_WRT_DATA
    {"Failed - Thread Get Info Error."},                        //CLI_STATUS_THREAD_ERROR
    {"Failed to read configuration page."},                     //CLI_STATUS_READ_CFG_ERR
    {"Invalid Page Id."},                                       //CLI_STATUS_INVALID_PAGE_ID
    {"Invalid Region Number."},                                 //CLI_STATUS_INVALID_REGION
    {"Erase flash region failed"},                              //CLI_STATUS_ERASE_FAILED
    {"Invalid Erase Parameter!"},                               //CLI_STATUS_INVALID_ERASE_PARAM
    {"Failed to read Mfg config Version page 0xFF0F."},         //CLI_STATUS_RD_MFG_FAILED
    {"Error reading log."},                                     //CLI_STATUS_RD_LOG_ERROR
    {"Invalid String length."},                                 //CLI_STATUS_INVALID_STRING
    {"Error quotes around string not found."},                  //CLI_STATUS_NO_QUOTES
    {"Error adding log."},                                      //CLI_STATUS_LOG_ADD_ERR
    {"Error clearing log."},                                    //CLI_STATUS_CLR_LOG_ERR
    {"Error reading trace."},                                   //CLI_STATUS_TRACE_ERR
    {"Error clearing trace."},                                  //CLI_STATUS_CLEAR_TRACE_ERR
    {"Please provide a hex number."},                           //CLI_STATUS_ENTER_HEX
    {"Invalid severity!  Valid severity range is (0-3)."},      //CLI_STATUS_TRACE_VALID_RANGE
    {"Failed to write config page."},                           //CLI_STATUS_WRT_FAILED
    {"Invalid Tracemask."},                                     //CLI_STATUS_INVALID_TRCMASK
    {"Invalid Subsystem."},                                     //CLI_STATUS_INVALID_SUBSYSTEM
    {"Invalid Byte Number!"},                                   //CLI_STATUS_BYTE_ERR
    {"Invalid Channel!"},                                       //CLI_STATUS_INVALID_CHANNEL
    {"Insufficient Memory, can not continue"},                  //CLI_STATUS_INSUFF_MEM
    {"Ethernet compliance test command only on UART."},         //CLI_STATUS_UART_ONLY
    {"Ethernet compliance test already disabled"},              //CLI_STATUS_ETC_DISABLED
    {"Failed to disable Ethernet compliance test."},            //CLI_STATUS_ETC_DISABLE_FAIL
    {"Incorrect Timeout Value"},                                //CLI_STATUS_INVALID_TIMEOUT
    {"Invalid Mode Value"},                                     //CLI_STATUS_INVALID_MODE
    {"Invalid Interface"},                                      //CLI_STATUS_INVALID_INTERFACE
    {"This switch does not have any configured SGX devices attached"},    //CLI_STATUS_NO_SGX_DEVICES
    {"Invalid Initiator"},                                      //CLI_STATUS_INVALID_INITIATOR
    {"Xmodem Transfer Failed"},                                 //CLI_STATUS_XFER_FAILED
    {"Invalid File Length."},                                   //CLI_STATUS_INVALID_FILE_LEN
    {"Invalid Buffer ID."},                                     //CLI_STATUS_INVALID_BUF_ID
    {"Error Creating Thread."},                                 //CLI_STATUS_CREATE_THRD_FAILED
    {"Error while accessing Flash details."},                   //CLI_STATUS_FLASH_ERROR
    {"Flash device not present."},                              //CLI_STATUS_NO_FLASH
    {"Invalid Number of Parameters!"},                          //CLI_STATUS_INVALID_PARAM_NUM
                                                                //CLI_STATUS_ILLEGAL_RESET_ARG
    {"Illegal Argument!\r\n"\
     "\r\nReset Usage:  reset (perform chip reset)"\
     "\r\n              reset watchdog (perform watchdog based chip reset)"},
                                                                //CLI_STATUS_INVALID_PKT_SIZE
    {"Invalid Packet Size, "\
     "Provide packet size greater than or equal to 60 and less then or equal to 1024"},
    {"Invalid Delay, Provide delay in milliseconds"},           //CLI_STATUS_INVALID_DELAY_ARG
    {"Invalid Pattern, Provide pattern in a dword"},            //CLI_STATUS_INVALID_PATTERN_ARG
    {"Invalid parameter given to Sgpio Read Request."},         //CLI_STATUS_INVALID_PARAM_SGPIO
    {"Memory Download Failed"},                                 //CLI_STATUS_MEM_DL_FAILED
    {"Memory Upload Failed"},                                   //CLI_STATUS_MEM_UL_FAILED
    {"Firmware Download Failed"},                               //CLI_STATUS_FW_DL_FAILED
    {"Firmware Upload Failed"},                                 //CLI_STATUS_FW_UL_FAILED
    {"Invalid Buffer Offset"},                                  //CLI_STATUS_INVALID_BUF_OFFSET
    {"Invalid Memory address"},                                 //CLI_STATUS_INVALID_MEM_ADDRESS
    {"Invalid Filename Parameter"},                             //CLI_STATUS_INVALID_FILENAME
    {"Invalid IP Address"},                                     //CLI_STATUS_INVALID_IP_ADDRESS
    {"Invalid File Size"},                                      //CLI_STATUS_INVALID_FILE_SIZE
    {"Command not supported in current operating mode"},        //CLI_STATUS_INVALID_OP_MODE
    {"Command Syntax:"},                                        //CLI_STATUS_SYNTAX
    {"Command Failed!"},                                        //CLI_STATUS_FAILED
    {"Info not available"},                                     //CLI_STATUS_INFO_NOT_AVAILABLE
    {"Resource In Use"},                                        //CLI_STATUS_IN_USE
    {"Invalid Port"},                                           //CLI_STATUS_INVALID_PORT
    {"Invalid Domain"},                                         //CLI_STATUS_INVALID_DOMAIN
    {""}                                                        //CLI_STATUS_ERROR_PRINTED

};

/* This list holds all cli commands not supported by the in-band cli. */
static const CLI_CMD_INFO *sPtrUnSupportedCliCmdList[] = {
                                                        /* CLI - Upload/Download */
                                                            &gCliCmdFul,
                                                            &gCliCmdFdl,
                                                            &gCliCmdMul,
                                                            &gCliCmdMdl,
                                                            /* memstat command */
                                                            &gCliCmdMemstat,
                                                        };

/* Interface function to create UART based CLI session. This is used by obsolete
 * function cliInit()
 */
extern BOOL cliUartInitSession(void);


/*
 * Function protoypes for functions that are static to this module.
 */
static CLI_STATUS cliPrintFirstHelpMsg( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 * @Name: cliCoreInit()
 *
 * @Description: This function Initializes the CLI Core and CLI command list.
 *               CLI core should be initialized before creating any
 *               CLI sessions (UART). This function makes use of
 *               cliReleaseInit()/cliDebugInit()/oemCliInit() to register
 *               Oem/debug/release CLI commands.
 *
 *****************************************************************************/
void cliCoreInit( void )
{
    /* Perform dependency check */
    haliDepCheckModuleDependency( haliDepGetHalDependencyContext(),
                                  HALI_DEP_CLI_ID,
                                  HALI_DEP_CLI_DEPENDENCY_LIST );

    /* Make sure that CLI core is initialized ONLY ONCE */
    if( sCliCoreInitialized == FALSE )
    {
        sCliCmdList.CliCommandCount = 0;
        sCliCmdList.PtrCliCmdListHead = NULL;

        /* Register help command - Help command is registered from core itself */
        cliRegisterCommand( sCmdHelp, sHlpHelp,
                            CMD_HELP_MIN_ARG_COUNT, CMD_HELP_MAX_ARG_COUNT,
                            cliPrintHelp, &sCliCmdList );

        /* Register 'clear' command */
        cliRegisterCommand( sCmdClear, sHlpClear,
                            CMD_CLEAR_MIN_ARG_COUNT, CMD_CLEAR_MAX_ARG_COUNT,
                            cliClearTerminal, &sCliCmdList );

        /* Initialize and Register Debug/Release/OEM specific CLI commands */
        cliReleaseInit(&sCliCmdList);
        cliDebugInit(&sCliCmdList);
        oemCliInit(&sCliCmdList);
#if ( ENABLE_MCTP_TEST_HARNESS )
        /* Initializes MCTP cli commands */
        cliMctpInit(&sCliCmdList);
#endif

#if ( COSIM && ENABLE_I2C_TEST_HARNESS )
        /* Initializes I2C cli commands */
        cliI2cInit(&sCliCmdList);
#endif

        /* Mark CLI core as initialized */
        sCliCoreInitialized = TRUE;

        /* CLI initialized */
        haliDepSetModuleInitialized( haliDepGetHalDependencyContext(),
                                     HALI_DEP_CLI_ID );
    }
}


/**
 * @Name: cliCreateSession()
 *
 * @Description: This function creates a new cli Session.
 *              Initializes CLI session object, creates the cli thread for
 *              the session and attach the cli session object with the thread
 * @param PtrCliSessionInfo     - Pointer to the CLI Session Information structure
 *
 * @param PtrCliSessionName     - String name of this CLI session
 *
 * @param FptrGetCmdString  - Pointer to function to read CLI commands for the new
 *                              CLI session. Can be NULL. if NULL, default function,
 *                              cliGetString() is used
 *
 * @return TRUE if CLI session created successfully.
 *
 * @Note This function returns FALSE if memory allocation, object creation
 *      or thread creation fails.
 *      Session specific I/O Hanlder in PtrCliSessionInfo should be set
 *      before invoking this function.
 *****************************************************************************/
BOOL cliCreateSession( PTR_CLI_SESSION_INFO PtrCliSessionInfo,
                       const U8 * PtrCliSessionName,
                       PTR_CLI_GET_COMMAND FptrGetCmdString )
{
    return cliCreateSessionEx( PtrCliSessionInfo,
                               PtrCliSessionName,
                               NULL,
                               FptrGetCmdString,
                               NULL );
}


/**
 * @Name: cliCreateSessionEx()
 *
 * @Description: This function creates a new cli Session. It is an
 *              extended version of cliCreateSession() with addional parameter
 *              to override the display help function that is called at the begining
 *              of a session from the CLI session thread.
 *              Initializes CLI session object, creates the cli thread for
 *              the session and attach the cli session object with the thread.
 *
 * @param PtrCliSessionInfo  -  Pointer to the CLI Session Information structure
 *
 * @param PtrCliSessionName  -  String name of this CLI session
 *
 * @param FptrCmdPrompt      -  Pointer to function to use for cli thread entry
 *                              function.  Can be null. If null, default
 *                              function, cliCommandPrompt(), is used.
 *
 * @param FptrGetCmdString  -   Pointer to function to read CLI commands for the new
 *                              CLI session. Can be NULL. if NULL, default function,
 *                              cliGetString() is used.
 *
 * @param FptrOverrideDisplayHelp - Function to override the default Display-Help
 *                              function that usually gets called at the start of
 *                              CLI session thread. If NULL is passed in this
 *                              parameter then the default Display-Help
 *                              function would get called else the function that
 *                              is passed here.
 *
 * @return TRUE if CLI session created successfully.
 *
 * @Note This function returns FALSE if memory allocation, object creation
 *      or thread creation fails.
 *      Session specific I/O Hanlder in PtrCliSessionInfo should be set
 *      before invoking this function.
 *****************************************************************************/
BOOL cliCreateSessionEx( PTR_CLI_SESSION_INFO PtrCliSessionInfo,
                         const U8 * PtrCliSessionName,
                         PTR_CLI_CMD_PROMPT FptrCmdPrompt,
                         PTR_CLI_GET_COMMAND FptrGetCmdString,
                         PTR_CLI_DISPLAY_HELP FptrOverrideDisplayHelp )
{
    HALI_OS_STATUS  retCliStat = HALI_OS_NO_MEMORY;
    PTR_CLI_CMD_PROMPT fptrCommandPrompt;

    /* Allocate space for the CLI session thread object */
    PtrCliSessionInfo->CliThreadHandle = haliOSAllocateObject(HALI_MEMORY_ID_IMEM,
                                            HALI_OS_THREAD);

    if( PtrCliSessionInfo->CliThreadHandle == HALI_OS_INVALID_HANDLE )
    {
        return FALSE;
    }

    /* Allocate space for the stack */
    if( (PtrCliSessionInfo->PtrCliThreadStack = malloc(CLI_THREAD_STACK_SIZE))
        == NULL )
    {
        /* Release thread handle object */
        haliOsReleaseObject(PtrCliSessionInfo->CliThreadHandle);
        return FALSE;
    }

    /* Initialize CLI session .*/
    if(FptrOverrideDisplayHelp != NULL)
    {
        /* Call the overriding function at the begining of CLI thread.*/
        PtrCliSessionInfo->fptrDisplyHelp = FptrOverrideDisplayHelp;
    }
    else
    {
        /* Call the default function to display help.*/
        PtrCliSessionInfo->fptrDisplyHelp = cliPrintFirstHelpMsg;
    }
    PtrCliSessionInfo->fptrGetCommandString =
        (FptrGetCmdString) ? FptrGetCmdString : cliGetString;
    PtrCliSessionInfo->TokenInCmdRcd  = 0;

     /* By default, use the command list genereated by core.
      * Can be extended, if needed, using cliRegisterCommand()
      */
    if( PtrCliSessionInfo->CliCmdList.CliCommandCount == 0 )
    {
        PtrCliSessionInfo->CliCmdList = sCliCmdList;
    }

    PtrCliSessionInfo->PtrCurCommand = NULL;

    /* clear inputString & command param buffers */
    memset( PtrCliSessionInfo->inputString, 0, sizeof(U8)*CLI_MAX_CMD_LINE_LENGTH );
    memset( PtrCliSessionInfo->PtrCmdParams, 0, sizeof(PU8)*CLI_MAX_NUM_OF_TOKENS );
    PtrCliSessionInfo->TokenInCmdRcd = 0;

    /* Mark the session as active */
    PtrCliSessionInfo->SessionActive = TRUE;

    /* Determine cli thread entry function to use when creating thread. */
    fptrCommandPrompt = (FptrCmdPrompt) ? FptrCmdPrompt : cliCommandPrompt;

    /* Create a new thread to handle this new CLI session */
    retCliStat = haliOsThreadCreate(PtrCliSessionInfo->CliThreadHandle,
                                    (U8*)PtrCliSessionName, /* CLI session thread name */
                                    fptrCommandPrompt,     /* thread function*/
                                    (U32)PtrCliSessionInfo, /* input param */
                                    PtrCliSessionInfo->PtrCliThreadStack, /* stack */
                                    CLI_THREAD_STACK_SIZE,
                                    CLI_THREAD_PRIORITY,
                                    CLI_THREAD_PREEMPT_THRESH,
                                    0,
                                    HALI_OS_AUTO_START_ENABLE);

    if( retCliStat != HALI_OS_SUCCESS )
    {
        /* Add trace containing error. */
        FW_TRACE1_MACRO(HALI_TRACE_SEVERITY_ERROR,
                        FW_TRACE_STR_CLI_THREAD_ERROR,
                        FW_TRACE_MASK_GENERAL,
                        retCliStat );

        /* Release thread handle object */
        haliOsReleaseObject(PtrCliSessionInfo->CliThreadHandle);
        /* Free stack */
        free(PtrCliSessionInfo->PtrCliThreadStack);
        return FALSE;
    }
    return TRUE;
}


/**
 * @Name:   cliInBandParseCmd()
 *
 * @Description: This function parses the command line input and
 *             calls the corresponding command handler function
 *             if parsing is done successfully.
 *
 * @param PtrString - Command line input command.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return - Returns status of command parsing i.e.
 *          TRUE - Command parsed successfully.
 *          FALSE - Command parsing failed.
 *
 * @note Parsing will fail if the executing command is part of
 *       the unsupported in-band command list.
 *
 *****************************************************************************/
BOOL cliInBandParseCmd( PU8 PtrString, PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    /* Counters for looping, token count & token length resp.*/
    U32     loopCount, tkCount, tkLen;
    PU8     ptrToken = NULL;
    CLI_STATUS      retStatus;
    U32 counter = 0;
    U16 cmdCount = 0;

    tkCount = 0;
    tkLen = 0;

    /* Initialize the Command Param array with null string */
    for( loopCount = 0 ; loopCount < CLI_MAX_NUM_OF_TOKENS; loopCount++ )
    {
        PtrSessionInfo->PtrCmdParams[loopCount] = NULL;
    }

    /* Separate out the tokens in the command line input.*/
    ptrToken = (PU8)strtok( (char *)PtrString, CLI_CMD_DELIMS );

    while( ptrToken != NULL )
    {
        tkLen = strlen((const char*)ptrToken);

        if( tkLen >= CLI_MAX_TOKEN_LENGTH || tkCount == CLI_MAX_NUM_OF_TOKENS )
        {
            /*
             * if token length is bigger than maximum token buffer
             * then it will return error.
             */
            return FALSE;
        }

        PtrSessionInfo->PtrCmdParams[tkCount] = (PU8)ptrToken;
        tkCount++;

        ptrToken = (PU8)strtok( NULL, CLI_CMD_DELIMS );
    }

    /* Number of unsupported commands */
    cmdCount = sizeof(sPtrUnSupportedCliCmdList)/sizeof(sPtrUnSupportedCliCmdList[0]);

    /*
     * Traverse through unsupported command list to determine if this command
     * can be executed.
     */
    for( counter = 0; counter < cmdCount; counter++ )
    {
        /* If we find a positive match we will return failed status. */
        if( strncmp((char *)sPtrUnSupportedCliCmdList[counter]->PtrCmdName,
            (const char *)(PtrSessionInfo->PtrCmdParams[0]),
            CLI_MAX_TOKEN_LENGTH ) == 0 )
        {
            /*
             * Exceptions to the unsupported list are added here.
             */

            /* memstat command is allowed but only if the user does not
             * require the user to provide additional input during command
             * execution.  The memstat command requires additional input
             * whenever its spawns an additional thread to output memstat
             * info on an interval for a specific handle.  This occurs when
             * the commands token count is greater than one.
             */
            if( (strncmp( (const char *)PtrSessionInfo->PtrCmdParams[0],
                          (const char *)gCliCmdMemstat.PtrCmdName,
                          CLI_MAX_TOKEN_LENGTH) == 0 ) &&
                ( tkCount < 2 ) )
            {
                break;
            }
            else
            {
                /* Do not allow command to be executed. */
                return FALSE;
            }
        }
    }

    /*
     * Traverse through CLI command linked list to find a matching command string
     */
    for( PtrSessionInfo->PtrCurCommand = PtrSessionInfo->CliCmdList.PtrCliCmdListHead;
         PtrSessionInfo->PtrCurCommand != NULL;
         PtrSessionInfo->PtrCurCommand = PtrSessionInfo->PtrCurCommand->PtrNext )
    {
        if( strncmp((char *)(PtrSessionInfo->PtrCurCommand->Command),
                    (const char *)PtrSessionInfo->PtrCmdParams[0],
                    CLI_MAX_TOKEN_LENGTH) == 0 )
        {
            PtrSessionInfo->TokenInCmdRcd = tkCount;

            /* Check whether Pointer to function is NULL. */
            if( PtrSessionInfo->PtrCurCommand->PtrToFunCall != NULL )
            {
                /* Validate that the number of arguments specified are within the
                 * boundaries of the CLI command syntax.
                 */
                if( ((tkCount - 1) >= PtrSessionInfo->PtrCurCommand->MinArgCount) &&
                    ((tkCount - 1) <= PtrSessionInfo->PtrCurCommand->MaxArgCount) )
                {
                    /* Call Corresponding callback function. */
                    retStatus = PtrSessionInfo->PtrCurCommand->PtrToFunCall(PtrSessionInfo);
                }
                else
                {
                    /* parameter validation error */
                    retStatus = CLI_STATUS_INVALID_PARAM_NUM;
                }
                cliErrorHandler( retStatus, PtrSessionInfo );
            }

            break;
        }
    }
    /*
     * Parser status. True - Command found in command database,
     * False - command not found.
     */
    return (PtrSessionInfo->PtrCurCommand != NULL);
}


/**
 * @Name:   cliInBandCommandPrompt()
 *
 * @Description: This function reads command using session specific interface function
 *          to wait for input string to be copied into command
 *          buffer and pass the string to cli command string
 *          parser (cliInBandParseCmd())
 *
 * @param  ThreadInput - CLI Thread entry function input parameter
 *          Holds a pointer of type PTR_CLI_SESSION_INFO. Contains CLI session
 *          specific information
 *
 *****************************************************************************/
void cliInBandCommandPrompt( U32 ThreadInput )
{
    PTR_CLI_SESSION_INFO ptrSessionInfo = NULL;
    HALI_OS_STATUS osStatus;

    ptrSessionInfo = (PTR_CLI_SESSION_INFO)ThreadInput;

    /* Block till FW initialization completes.*/
    osStatus  = haliDepSyncWait( HALI_DEP_SYNC_FW_INIT_COMPLETE_EVT,
                                 HALI_OS_WAIT_FOREVER );

    haliAssert( HALI_OS_API_SUCCESS(osStatus), FAULT_HAL_DEP_WAIT_FAILURE );

    /* While session is active */
    while( ptrSessionInfo->SessionActive == TRUE )
    {
        osStatus = inBandUartReadCommandBuffer( ptrSessionInfo->inputString );
        if( osStatus == HALI_OS_SUCCESS )
        {
            /* check if command is not empty or CR or HALI_EOF then process it.
             * HALI_EOF is treated as end of CLI session and we don't want to process it
             * HALI_EOF instead of EOF is used because the buffers are U8 and EOF is (-1).
             */
            if( (ptrSessionInfo->inputString[0] != 0x00) &&
                (ptrSessionInfo->inputString[0] != CLI_KEY_CR) &&
                (ptrSessionInfo->inputString[0] != HALI_EOF) )
            {
                if( cliInBandParseCmd(ptrSessionInfo->inputString, ptrSessionInfo)
                        == FALSE )
                {
                    fprintf(&(ptrSessionInfo->OutFileHandle), \
                            (const char*)sPtrCliCmdNotFound);
                }

                /* Cli has completed execution of command. */
                inBandUartSetTransferComplete( TRUE );

                /* After each CLI command yield to the other threads. This will
                 * keep the CLI from consuming all the CPU cycles. */
                haliOsThreadRelinquish();
            }
        }
        else
        {
            break;
        }
    }
}


/**
 * @Name: cliCloseSession()
 *
 * @Description: This function closes the CLI session.
 *              CLI session thread is deleted and releases all resources
 *              attached with the CLI session
 * @param PtrCliSessionInfo - Pointer to the CLI Session Information structure
 *
 *****************************************************************************/
void cliCloseSession( PTR_CLI_SESSION_INFO PtrCliSessionInfo )
{
    HALI_OS_THREAD_STATE thrdState;

    /* Clear the active flag so any tftp operation will stop at the next
     * opportunity.  This also cause the CLI command prompt loop to exit
     */
    PtrCliSessionInfo->SessionActive = FALSE;

    haliOsThreadInfoGet(PtrCliSessionInfo->CliThreadHandle,
                        NULL,
                        &thrdState,
                        NULL,
                        NULL,
                        NULL,
                        NULL,
                        NULL,
                        NULL);

    /* Wait until the thread is in completed state and any Tftp sessions are
     * finished.
     *
     * We wait here so that the thread serving the client will complete
     * gracefully.
     *
     * NX_PACKET resource and memory resources may be lost if the client thread
     * is forcibly terminated by the server thread.
     */
    while( PtrCliSessionInfo->TftpActive ||
            ( thrdState != HALI_OS_THREAD_STATE_COMPLETED
            && thrdState != HALI_OS_THREAD_STATE_TERMINATED )
            )
    {
        /* Check every millisecond, we don't want to excessively delay new telnet
         * sessions from starting.
         */
        haliOsThreadSleep( TIME_MS_TO_TICKS( 1 ) );
        haliOsThreadInfoGet(PtrCliSessionInfo->CliThreadHandle,
                            NULL,
                            &thrdState,
                            NULL,
                            NULL,
                            NULL,
                            NULL,
                            NULL,
                            NULL);
    }

    /* Terminate the thread. */
    haliOsThreadTerminate(PtrCliSessionInfo->CliThreadHandle);

    /* Delete the thread which was serving this CLI Sesstion */
    haliOsThreadDelete(PtrCliSessionInfo->CliThreadHandle);

    /* Release the Object handle for this particular thread */
    haliOsReleaseObject(PtrCliSessionInfo->CliThreadHandle);

    /* Free the stack memory for this deleted thread */
    if( PtrCliSessionInfo->PtrCliThreadStack )
    {
        free(PtrCliSessionInfo->PtrCliThreadStack);
    }
}


/**
 * @Name:   cliReleaseInit()
 *
 * @Description: This function is exported weakly. Default weak implementation
 *               does nothing. This WEAK function can be overridden by
 *               redefining the function to initialize and register release
 *               build specific CLI commands.
 *               Invoked by cliCoreInit() function
 *
 * @param PtrCliCmdList - Pointer to the CLI Command List structure.
 *
 *****************************************************************************/
WEAK void cliReleaseInit( PTR_CLI_CMD_LIST PtrCliCmdList )
{
}


/**
 * @Name:   cliDebugInit()
 *
 * @Description: This function is exported weakly. Default weak implementation
 *               does nothing. This WEAK function can be overridden by
 *               redefining the function to initialize and register debug
 *               build specific CLI commands.
 *              Invoked by cliCoreInit() function
 *
 * @param PtrCliCmdList - Pointer to the CLI Command List
 *               structure.
 *
 *****************************************************************************/
WEAK void cliDebugInit( PTR_CLI_CMD_LIST PtrCliCmdList )
{
}


/**
 * @Name:   oemCliInit()
 *
 * @Description: This function is exported weakly. Default weak implementation
 *               does nothing. This WEAK function can be overridden by
 *               redefining the function to initialize and register OEM
 *               specific CLI commands.
 *              Invoked by cliCoreInit() function
 *
 * @param PtrCliCmdList - Pointer to the CLI Command List
 *               structure.
 *
 *****************************************************************************/
WEAK void oemCliInit( PTR_CLI_CMD_LIST PtrCliCmdList )
{
}


/**
 * @Name:   cliFwFaultConsoleCmdRegister()
 *
 * @Description: This function is exported weakly. Default weak implementation
 *               does nothing. This WEAK function can be overridden by
 *               redefining the function to initialize and register fw fault
 *               specific CLI commands.
 *               Invoked by cliFwFaultConsoleInit()
 *
 * @param PtrCliCmdList - Pointer to the CLI Command List
 *               structure.
 *
 *****************************************************************************/
WEAK void cliFwFaultConsoleCmdRegister( PTR_CLI_CMD_LIST PtrCliCmdList )
{
}


/**
 * @Name: cliFwFaultConsoleInit()
 *
 * @Description: This function initializes the Command Line Interface for the
 *               firmware fault handler.
 *
 * @return - Pointer to the session information for the fault handler CLI
 *
 *****************************************************************************/
PTR_CLI_SESSION_INFO cliFwFaultConsoleInit( void )
{
    PTR_CLI_SESSION_INFO ptrSessionInfo = &sCliFwFaultSessionInfo;

    memset( ptrSessionInfo, 0, sizeof(CLI_SESSION_INFO) );

    if ( fileAddRecord(&(ptrSessionInfo->OutFileHandle), STDIO_FW_FAULT_IO_HANDLE) ==
         FILE_STATUS_SUCCESS )
    {
        ptrSessionInfo->fptrDisplyHelp = cliPrintFirstHelpMsg;
        ptrSessionInfo->SessionActive = TRUE;

        /* Register help command - Help command is registered from core itself */
        cliRegisterCommand( sCmdHelp, sHlpHelp,
                            CMD_HELP_MIN_ARG_COUNT, CMD_HELP_MAX_ARG_COUNT,
                            cliPrintHelp, &ptrSessionInfo->CliCmdList );

        /* Register 'clear' command */
        cliRegisterCommand( sCmdClear, sHlpClear,
                            CMD_CLEAR_MIN_ARG_COUNT, CMD_CLEAR_MAX_ARG_COUNT,
                            cliClearTerminal, &ptrSessionInfo->CliCmdList );

        /* Register FW fault console specific CLI commands */
        cliFwFaultConsoleCmdRegister(&ptrSessionInfo->CliCmdList);
    }
    else
    {
        /* When the fault console is not initialized, the firmware should be
         * allowed to continue, but register a warning.
         */
        FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_WARNING,
                        FW_TRACE_STR_FAULT_CONSOLE_NOT_INIT,
                        FW_TRACE_MASK_GENERAL);
    }

    return( ptrSessionInfo );
}


/**
 * @Name:   cliCommandPrompt()
 *
 * @Description: This function reads command using session specific interface function
 *          to read input string and pass the string to cli command string
 *          parser (cliParseCmd())
 *
 * @param  ThreadInput - CLI Thread entry function input parameter
 *          Holds a pointer of type PTR_CLI_SESSION_INFO. Contains CLI session
 *          specific information
 *
 *****************************************************************************/
void cliCommandPrompt( U32 ThreadInput )
{
    PTR_CLI_SESSION_INFO ptrSessionInfo;
    HALI_OS_STATUS retStatus;
    PTR_FILE_RECORD ptrFileRecord;
    U32 postStatusInfo;

    ptrSessionInfo = (PTR_CLI_SESSION_INFO)ThreadInput;

    /* Block till FW initialization completes.*/
    retStatus = haliDepSyncWait( HALI_DEP_SYNC_FW_INIT_COMPLETE_EVT,
                                 HALI_OS_WAIT_FOREVER );

    haliAssert( HALI_OS_API_SUCCESS(retStatus), FAULT_HAL_DEP_WAIT_FAILURE );

    /* Display header */
    fprintf(&(ptrSessionInfo->OutFileHandle),"\r\n\n%s\r\n"
            "\t\t\t PEX89000 Series PCIe 5.0 Switch\r\n",
            gPtrCliPrintHeader);

    /* Display Revision info in compact form */
    cliFwRevisionInfoNoHdr( ptrSessionInfo, TRUE );

    /* Only display POST status if the display help function is
     * cliPrintFirstHelpMsg. For example, if the maximum number of telnet
     * sessions is reached then the display help function is overridden with
     * cliMaxSessionsExceededHandler function. In this case, POST status
     * should not be displayed.
     */
    if( (ptrSessionInfo->fptrDisplyHelp) == &cliPrintFirstHelpMsg )
    {
        /* Firmware init done, check for post errors */
        if( CCR_SBR_POST_MEM_TEST_IS_ENABLED )
        {
            postStatusInfo = haliPostStatusGet();
            if( HALI_POST_STATUS_SUCCESS != postStatusInfo )
            {
                cliPrintPostInfo(ptrSessionInfo);
            }
        }
    }

    /* Display Initial Help for User. */
    (ptrSessionInfo->fptrDisplyHelp)( ptrSessionInfo );
    fprintf(&(ptrSessionInfo->OutFileHandle), "\r\n");

    ptrFileRecord = fileGetRecord(&(ptrSessionInfo->OutFileHandle));
    if( ptrFileRecord != NULL )
    {
        /* Release firmware initialization resources while
           starting UART CLI so that this is done only once. */
        if( STDIO_UART_IO_HANDLE == ptrFileRecord->Header.InterfaceHandle )
        {
            while( fwInitFreeRsrc() != FW_INIT_RSRC_FREED )
            {
                haliOsThreadSleep(500);
            }
        }
    }

    /* While session is active */
    while( ptrSessionInfo->SessionActive == TRUE )
    {
        fprintf(&(ptrSessionInfo->OutFileHandle), "cmd> ");
        /* Clear the choice array which hold the cli command input. */
        memset(ptrSessionInfo->inputString, 0, CLI_MAX_CMD_LINE_LENGTH);

        /* Get user input command from socket. */
        ptrSessionInfo->fptrGetCommandString( ptrSessionInfo->inputString,
                                              &(ptrSessionInfo->OutFileHandle) );

        fflush( &(ptrSessionInfo->OutFileHandle) ); /* make sure newline is echoed */
        /* Check every millisecond, we don't want to excessively delay new telnet
         * sessions from starting.
         */
        haliOsThreadSleep( TIME_MS_TO_TICKS( 1 ) );

        /* check if command is not empty or CR or EOF then process it. */
        if( (ptrSessionInfo->inputString[0] != 0x00) &&
            (ptrSessionInfo->inputString[0] != CLI_KEY_CR) )
        {
            if( cliParseCmd(ptrSessionInfo->inputString, ptrSessionInfo)
                    == FALSE )
            {
                fprintf(&(ptrSessionInfo->OutFileHandle),
                        (const char*)sPtrCliCmdNotFound);
            }
            /* After each CLI command yield to the other threads. This will
             * keep the CLI from consuming all the CPU cycles. */
            haliOsThreadRelinquish();
        }
    }
}


/**
 * @Name:   cliRegisterCommand()
 *
 * @Description: This function registers the command string, the help string
 *               and the Command Handler function into CLI command list.
 *
 * @param PtrCmdName - Command name string
 *
 * @param PtrOneLineHelp - One line help String.
 *
 * @param MinArguments - Minimum number of parameters required
 *
 * @param MaxArguments - Maximum number of parameters including optional ones
 *
 * @param PtrToFunCall - Command Handler function pointer.
 *
 * @param PtrCliCmdList - Pointer to CLI command List
 *               structure.
 *
 * @return - Status of Command registration - Pass/Fail.
 *
 *****************************************************************************/
CLI_STATUS cliRegisterCommand( PU8 PtrCmdName, PU8 PtrOneLineHelp,
                               U8 MinArguments, U8 MaxArguments,
                               CLI_COMMAND_FUNCTION_PTR PtrToFunCall,
                               PTR_CLI_CMD_LIST  PtrCliCmdList )
{
    PTR_CLI_CMD_NODE ptrCliCmdNode;

    /* Allocate memory for new CLI command node */
    if( (ptrCliCmdNode = (PTR_CLI_CMD_NODE)malloc(sizeof(CLI_CMD_NODE))) == NULL )
    {
        return CLI_STATUS_FAILED;
    }

    /* initialize CLI command node */
    ptrCliCmdNode->Command      = PtrCmdName;
    ptrCliCmdNode->OneLineHelp  = PtrOneLineHelp;
    ptrCliCmdNode->MinArgCount  = MinArguments;
    ptrCliCmdNode->MaxArgCount  = MaxArguments;
    ptrCliCmdNode->PtrToFunCall = PtrToFunCall;

    /* Add new CLI command node at the head of the list */
    ptrCliCmdNode->PtrNext           = PtrCliCmdList->PtrCliCmdListHead;
    PtrCliCmdList->PtrCliCmdListHead = ptrCliCmdNode;

    /* Increment CLI command count */
    PtrCliCmdList->CliCommandCount++;

    return CLI_STATUS_SUCCESS;
}


/**
 * @Name:   cliParseCmd()
 *
 * @Description: This function parses the command line input and
 *             calls the corresponding command handler function
 *             if parsing is done successfully.
 *
 * @param String - Command line input command.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return - Returns status of command parsing i.e.
 *          TRUE - Command parsed successfully.
 *          FALSE - Command parsing failed.
 *
 *****************************************************************************/
BOOL cliParseCmd( PU8 String, PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    /* Counters for looping, token count & token length resp.*/
    U32     loopCount, tkCount, tkLen;
    PU8     ptrToken = NULL;
    CLI_STATUS retStatus;

    tkCount = 0;
    tkLen = 0;

    /* Initialize the Command Param array with null string */
    for( loopCount = 0 ; loopCount < CLI_MAX_NUM_OF_TOKENS; loopCount++ )
    {
        PtrSessionInfo->PtrCmdParams[loopCount] = NULL;
    }

    /* Separate out the tokens in the command line input.*/
    ptrToken = (PU8)strtok( (char *)String, CLI_CMD_DELIMS );

    while( ptrToken != NULL )
    {
        tkLen = strlen((const char*)ptrToken);

        if( tkLen >= CLI_MAX_TOKEN_LENGTH || tkCount == CLI_MAX_NUM_OF_TOKENS )
        {
            /*
             * if token length is bigger than maximum token buffer
             * then it will return error.
             */
            return FALSE;
        }

        PtrSessionInfo->PtrCmdParams[tkCount] = (PU8)ptrToken;
        tkCount++;

        ptrToken = (PU8)strtok( NULL, CLI_CMD_DELIMS );
    }

    /* Return if token count is 0 */
    if( tkCount == 0 )
    {
        return FALSE;
    }

    /*
     * Traverse through CLI command linked list to find a matching command string
     */
    for( PtrSessionInfo->PtrCurCommand = PtrSessionInfo->CliCmdList.PtrCliCmdListHead;
         PtrSessionInfo->PtrCurCommand != NULL;
         PtrSessionInfo->PtrCurCommand = PtrSessionInfo->PtrCurCommand->PtrNext )
    {
        if( strncmp((char *)(PtrSessionInfo->PtrCurCommand->Command),
                    (const char *)PtrSessionInfo->PtrCmdParams[0],
                    CLI_MAX_TOKEN_LENGTH) == 0 )
        {
            PtrSessionInfo->TokenInCmdRcd = tkCount;

            /* Check whether Pointer to function is NULL. */
            if( PtrSessionInfo->PtrCurCommand->PtrToFunCall != NULL )
            {
                /* Validate that the number of arguments specified are within the
                 * boundaries of the CLI command syntax.
                 */
                if( ((tkCount - 1) >= PtrSessionInfo->PtrCurCommand->MinArgCount) &&
                    ((tkCount - 1) <= PtrSessionInfo->PtrCurCommand->MaxArgCount) )
                {
                    /* Call Corresponding callback function. */
                    retStatus = PtrSessionInfo->PtrCurCommand->PtrToFunCall(PtrSessionInfo);
                }
                else
                {
                    /* parameter validation error */
                    retStatus = CLI_STATUS_INVALID_PARAM_NUM;
                }
                cliErrorHandler( retStatus, PtrSessionInfo );
            }

            break;
        }
    }
    /*
     * Parser status. True - Command found in command database,
     * False - command not found.
     */
    return (PtrSessionInfo->PtrCurCommand != NULL);
}


/**
 *
 * @Name:   cliPrintFirstHelpMsg()
 *
 * @Description: This function displays the first single line help message at the
 *               start of a new CLI session.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 *****************************************************************************/
static CLI_STATUS cliPrintFirstHelpMsg( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    /* Display Initial Help for User. */
    fprintf(&(PtrSessionInfo->OutFileHandle),
            "Enter 'help' to display a list of commands\r\n");

    return CLI_STATUS_SUCCESS;
}

 
/**
 *
 * @Name:   cliPrintHelp()
 *
 * @Description: This function displays CLI help. It displays
 *               command name and syntax for command.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @Note: This function displays help string of the specified command. All registered
 *  commands help strings are displayed if no command is specified as cmd parameter
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliPrintHelp( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    PTR_CLI_CMD_NODE PtrCmdNode = PtrSessionInfo->CliCmdList.PtrCliCmdListHead;

    /* Display the help Menu. */
    fprintf(&(PtrSessionInfo->OutFileHandle),"\r\n\n%s\r\n\n%s\r\n\n%s\r\n\n",
            gPtrCliPrintHeader,sPtrHelpHeader,gPtrCliPrintHeader);

    /* Print help string of all registred command if no argument is passed */
    if( PtrSessionInfo->PtrCmdParams[1] == NULL )
    {
        for( ; PtrCmdNode ; PtrCmdNode = PtrCmdNode->PtrNext )
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     (const char *)(PtrCmdNode->OneLineHelp) );
        }
    }
    else
    {
        for( ; PtrCmdNode ; PtrCmdNode = PtrCmdNode->PtrNext )
        {
            if( strncmp((char *)(PtrCmdNode->Command),
                        (const char *)PtrSessionInfo->PtrCmdParams[1],
                        CLI_MAX_TOKEN_LENGTH) == 0 )
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         (const char *)(PtrCmdNode->OneLineHelp) );
                break;
            }
        }

        /* Print error msg is the specified command not found */
        if( !PtrCmdNode )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), (const char*)sPtrCliCmdNotFound);
        }
    }

    fprintf(&(PtrSessionInfo->OutFileHandle),"%s\r\n", gPtrCliPrintHeader);

    return CLI_STATUS_SUCCESS;
}


/**
 *
 * @Name:   cliClearTerminal()
 *
 * @Description: Issues VT100 escape codes to clear the terminal.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS
 *
 *****************************************************************************/
CLI_STATUS cliClearTerminal( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    PTR_FILE_RECORD ptrFileRecord;

    /* Only issue clear if UART session */
    ptrFileRecord = fileGetRecord(&(PtrSessionInfo->OutFileHandle));
    if( (ptrFileRecord != NULL) &&
        (ptrFileRecord->Header.InterfaceHandle == STDIO_UART_IO_HANDLE) )
    {
        /* Issue escape code to clear terminal */
        fprintf( &(PtrSessionInfo->OutFileHandle), VT100_ESC_CLEAR_SCREEN );
    }
    return CLI_STATUS_SUCCESS;
}


/**
 * @Name:   cliGetString()
 *
 * @Description: This function reads user input string using getchar
 *              function. This is the default function used by
 *              CLI core to read input string.
 *
 * @param  PtrInputBuff - memory pointer to store user input string. The
 *              character read, or HALI_EOF for an end-of-file condition, is
 *              returned in *PtrInputBuff.
 *
 * @param PtrOutFileHandle File Handle pointer
 *
 *****************************************************************************/
void cliGetString( PU8 PtrInputBuff, FILE *PtrOutFileHandle )
{
    S32 prevInput;
    S32 userInput = 0;
    U32 indexCounter = 0;
    BOOL escKeyInExtKey = FALSE; 
    char* ptrCommand = NULL;
    U32 i = 0;
    U32 prevIndex = 0;

    do
    {
        /* Store previous value */
        prevInput = userInput;

        /* Read User Input - one char at a time. */
        userInput = fgetc(PtrOutFileHandle);

        /* If extended code for backspace used, convert */
        if (userInput == CLI_KEY_EXT_BACKSPACE)
        {
            userInput = CLI_KEY_BACKSPACE;
        }

        /* Do not echo backspace when command is empty. */
        if( (indexCounter == 0) && (userInput == CLI_KEY_BACKSPACE) )
        {
            continue;
        }

        /* Translate EOF to HALI_EOF */
        if( userInput == EOF )
        {
            PtrInputBuff[0] = HALI_EOF;
            break;
        }

        /* Handle extended key inputs */
        if( userInput == CLI_KEY_ESCAPE )
        {
            /* Continue to get extended key code */
            continue;
        }
        else if ( (userInput == CLI_KEY_EXT_CODE) ||
                  (userInput == CLI_KEY_KEYPAD_CODE) )
        {
            /* Verify previous key was an ESC */
            if (prevInput == CLI_KEY_ESCAPE)
            {
                /* Set this flag to identify ESC in the extended key code */
                escKeyInExtKey = TRUE;

                /* Continue to get special key code */
                continue;
            }
        }
        else if ( (escKeyInExtKey == TRUE) &&
                  ((prevInput == CLI_KEY_EXT_CODE) ||
                   (prevInput == CLI_KEY_KEYPAD_CODE)) )
        {
            /* For keypad math operators, convert & pass through */
            if (userInput == CLI_KEY_KEYPAD_DIV)
            {
                userInput = '/';
            }
            else if (userInput == CLI_KEY_KEYPAD_MULT)
            {
                userInput = '*';
            }
            else if (userInput == CLI_KEY_KEYPAD_SUB)
            {
                userInput = '-';
            }
            else if ( (userInput == CLI_KEY_ARROW_UP) ||
                      (userInput == CLI_KEY_ARROW_DOWN) )
            {
                if (gTotalCmd != 0)
                {
                    ptrCommand = (userInput == CLI_KEY_ARROW_UP) ? 
                                cliHistoryGetPrevious() : cliHistoryGetNext();
                }
                
                if ((gTotalCmd == 0) || (ptrCommand == NULL))
                {
                    // Ring the bell. Previous command does not exist
                    fputc(ASCII_BEL, PtrOutFileHandle);
                }
                else
                {
                    // Backspace if a command was already started
                    while( indexCounter != 0 )
                    {
                        fputc(CLI_BACKSPACE, PtrOutFileHandle);
                        fputc(CLI_SPACE, PtrOutFileHandle);
                        fputc(CLI_BACKSPACE, PtrOutFileHandle);
                        PtrInputBuff[--indexCounter] = 0;
                    }

                    for( i = 0; i < strlen(ptrCommand); i++ )
                    {
                        fputc(ptrCommand[i], PtrOutFileHandle);
                    }

                    memcpy(PtrInputBuff, ptrCommand, strlen(ptrCommand));
                    indexCounter = strlen(ptrCommand);
                }
                continue;
            }
            else if ( (userInput == CLI_KEY_ARROW_LEFT) ||
                      (userInput == CLI_KEY_ARROW_RIGHT) )
            {
                /* 3-byte sequence complete */
                continue;
            }
            else if ( (userInput == CLI_KEY_HOME)    ||
                      (userInput == CLI_KEY_END)     ||
                      (userInput == CLI_KEY_INSERT)  ||
                      (userInput == CLI_KEY_DELETE)  ||
                      (userInput == CLI_KEY_PAGE_UP) ||
                      (userInput == CLI_KEY_PAGE_DOWN) )
            {
                /* 4-byte sequence keys */

                /* Get the sequence terminating character */
                userInput = fgetc(PtrOutFileHandle);
                if (userInput == CLI_KEY_EXT_SEQ_HALT)
                {
                    /* 4-byte sequence complete */
                    continue;
                }

                /* 5-byte sequence keys */
                if ( (userInput == CLI_KEY_FN_1)  ||
                     (userInput == CLI_KEY_FN_2)  ||
                     (userInput == CLI_KEY_FN_3)  ||
                     (userInput == CLI_KEY_FN_4)  ||
                     (userInput == CLI_KEY_FN_5)  ||
                     (userInput == CLI_KEY_FN_6)  ||
                     (userInput == CLI_KEY_FN_7)  ||
                     (userInput == CLI_KEY_FN_8)  ||
                     (userInput == CLI_KEY_FN_9)  ||
                     (userInput == CLI_KEY_FN_10) ||
                     (userInput == CLI_KEY_FN_11) ||
                     (userInput == CLI_KEY_FN_12) )
                {
                    /* Get the sequence terminating character */
                    userInput = fgetc(PtrOutFileHandle);
                    if (userInput == CLI_KEY_EXT_SEQ_HALT)
                    {
                        /* 5-byte sequence complete */
                        continue;
                    }
                }
            }

            escKeyInExtKey = FALSE;
        }

        /* Echo back the character received */
        fputc(userInput, PtrOutFileHandle);

        /* After user presses enter, echo line feed to go to next line */
        if( userInput == CLI_KEY_CR )
        {
            fputc(CLI_KEY_LF, PtrOutFileHandle);
        }

        /* Read input from command line until user press Enter.*/
        if( (userInput != CLI_KEY_CR) &&
            (indexCounter < CLI_MAX_CMD_LINE_LENGTH) )
        {
            /* If input is Backspace, then clear last character read. */
            if( (userInput == CLI_KEY_BACKSPACE) && (indexCounter > 0) )
            {
                indexCounter--;
                PtrInputBuff[indexCounter] = '\0';

                /* This will show the action of back space in user input program */
                fputc(CLI_KEY_SPACE, PtrOutFileHandle);
                fputc(CLI_KEY_BACKSPACE, PtrOutFileHandle);
            }
            else
            {
                /* save user input.*/
                PtrInputBuff[indexCounter] = (U8)userInput;
                indexCounter++;
            }
        }
    }while( (userInput != CLI_KEY_CR) && (indexCounter < CLI_MAX_CMD_LINE_LENGTH) );

    if( indexCounter == CLI_MAX_CMD_LINE_LENGTH )
    {
        /* Clear the command.*/
        PtrInputBuff[0] = '\0';
        fprintf(PtrOutFileHandle, "\r\n Command too long.\r\n");
    }
    else if ( indexCounter != 0 ) 
    {
        gCliHistoryIterateIndex = gCliHistoryAddToIndex;

        // save to history, if it's a new cmd, and not a cmd from PTrace tools starting "IAL"
        prevIndex = (gCliHistoryAddToIndex + CLI_HISTORY_LENGTH - 1) % CLI_HISTORY_LENGTH;

        if (strcmp(gCliHistory[prevIndex], (const char*)PtrInputBuff) &&
            (PtrInputBuff[0]!='I') && (PtrInputBuff[0]!='A') && (PtrInputBuff[0]!='L'))
        {
            memcpy(gCliHistory[gCliHistoryAddToIndex], PtrInputBuff, indexCounter);
            gCliHistory[gCliHistoryAddToIndex][indexCounter] = 0; // put NULL terminator at the end
        
            if ( gCliHistoryAddToIndex == (CLI_HISTORY_LENGTH - 1) )
            {
                gCliHistoryAddToIndex = 0;
            }
            else
            {
                gCliHistoryAddToIndex++;
            }
            
            if (gTotalCmd < CLI_HISTORY_LENGTH)
            {
                gTotalCmd++;
            }
            gCliHistoryIterateIndex = gCliHistoryAddToIndex;            
        }
    }
}


/**
 *
 * @Name: cliInit()
 *
 * @Description: This function Initializes the CLI Core and creates UART based
 *                CLI session.
 *
 * @Note: This function is OBSOLETE and retained only for backward compatibility
 *
 ******************************************************************************/
void cliInit(void)
{
    /* Initialize CLI Core */
    cliCoreInit();

    /* Create UART based CLI session */
    cliUartInitSession();
}


/**
 * @Name:   cliMaxSessionsExceededHandler()
 *
 * @Description: This function display the max sessions exceeded notification, sleeps
 *               for some time to display the message and then closes the session.
 *
 * @param PtrCliSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 * @note This is passed as parameter to the cliCreateSessionEx() function to
 *       override the cliPrintHelp() function which gets called at the begining
 *       of a CLI session thread.
 *****************************************************************************/
CLI_STATUS cliMaxSessionsExceededHandler( PTR_CLI_SESSION_INFO PtrCliSessionInfo )
{
    PTR_FILE_RECORD ptrFileRecord;

    ptrFileRecord = fileGetRecord(&(PtrCliSessionInfo->OutFileHandle));

    if( ptrFileRecord != NULL )
    {
        fprintf(&(PtrCliSessionInfo->OutFileHandle),
                "Maximum number of %s sessions has been exceeded.\r\n ",
                ( ptrFileRecord->Header.InterfaceHandle == STDIO_SSH_IO_HANDLE)?
                "SSH" : "telnet" );

        fflush(&(PtrCliSessionInfo->OutFileHandle));
        haliOsThreadSleep( TIME_MS_TO_TICKS( MAX_SESSION_EXCEEDED_MSG_DISPLAY_MS ) );
    }

    /* Close the client socket. This will further cause the
     * end connection callback to be invoked.
     */
    exitCliSession(PtrCliSessionInfo);

    return CLI_STATUS_SUCCESS;
}


/**
 * @Name:   cliErrorHandler()
 *
 * @Description: This function is a common function to print errors that occur in
 *               cli command execution
 *
 * @param RetStatus - Status that was returned from the cli command function
 *
 * @param PtrCliSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 *****************************************************************************/
void cliErrorHandler( CLI_STATUS RetStatus, PTR_CLI_SESSION_INFO PtrCliSessionInfo )
{
     BOOL   syntax = FALSE; /* Flag to determine if syntax of command should be printed.*/
     static const char *errMessage = "";


     /*find what the return status of the command was.*/
     switch( RetStatus )
     {
        case CLI_STATUS_SUCCESS:
            errMessage = errorString[CLI_STATUS_SUCCESS];
            break;

        case CLI_STATUS_FAILED:
            errMessage = errorString[CLI_STATUS_FAILED];
            break;

        case CLI_STATUS_SYNTAX:
            errMessage = errorString[CLI_STATUS_SYNTAX];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_WRT_TYPE:
            errMessage = errorString[CLI_STATUS_INVALID_WRT_TYPE];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_ADDRESS:
            errMessage = errorString[CLI_STATUS_INVALID_ADDRESS];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_SYNTAX:
            errMessage = errorString[CLI_STATUS_INVALID_SYNTAX];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_PARAMETER:
            errMessage = errorString[CLI_STATUS_INVALID_PARAMETER];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_MEM_LEN:
            errMessage = errorString[CLI_STATUS_INVALID_MEM_LEN];
            syntax = TRUE;
            break;

        case CLI_STATUS_DATA_OVERFLOW_8:
            errMessage = errorString[CLI_STATUS_DATA_OVERFLOW_8];
            syntax = TRUE;
            break;

        case CLI_STATUS_DATA_OVERFLOW_16:
            errMessage = errorString[CLI_STATUS_DATA_OVERFLOW_16];
            syntax = TRUE;
            break;
        case CLI_STATUS_DATA_OVERFLOW_32:
            errMessage = errorString[CLI_STATUS_DATA_OVERFLOW_32];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_WRT_DATA:
            errMessage = errorString[CLI_STATUS_INVALID_WRT_DATA];
            syntax = TRUE;
            break;

        case CLI_STATUS_THREAD_ERROR:
            errMessage = errorString[CLI_STATUS_THREAD_ERROR];
            syntax = TRUE;
            break;

        case CLI_STATUS_READ_CFG_ERR:
            errMessage = errorString[CLI_STATUS_READ_CFG_ERR];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_PG_ID:
            errMessage = errorString[CLI_STATUS_INVALID_PG_ID];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_REGION:
            errMessage = errorString[CLI_STATUS_INVALID_REGION];
            syntax = TRUE;
            break;

        case CLI_STATUS_ERASE_FAILED:
            errMessage = errorString[CLI_STATUS_ERASE_FAILED];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_ERASE_PARAM:
            errMessage = errorString[CLI_STATUS_INVALID_ERASE_PARAM];
            syntax = TRUE;
            break;

        case CLI_STATUS_RD_MFG_FAILED:
            errMessage = errorString[CLI_STATUS_RD_MFG_FAILED];
            break;

        case CLI_STATUS_RD_LOG_ERROR:
            errMessage = errorString[CLI_STATUS_RD_LOG_ERROR];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_STRING:
            errMessage = errorString[CLI_STATUS_INVALID_STRING];
            syntax = TRUE;
            break;

        case CLI_STATUS_NO_QUOTES:
            errMessage = errorString[CLI_STATUS_NO_QUOTES];
            syntax = TRUE;
            break;

        case CLI_STATUS_LOG_ADD_ERR:
            errMessage = errorString[CLI_STATUS_LOG_ADD_ERR];
            syntax = TRUE;
            break;

        case CLI_STATUS_CLR_LOG_ERR:
            errMessage = errorString[CLI_STATUS_CLR_LOG_ERR];
            syntax = TRUE;
            break;

        case CLI_STATUS_CLEAR_TRACE_ERR:
            errMessage = errorString[CLI_STATUS_CLEAR_TRACE_ERR];
            syntax = TRUE;
            break;

        case CLI_STATUS_ENTER_HEX:
            errMessage = errorString[CLI_STATUS_ENTER_HEX];
            syntax = TRUE;
            break;

        case CLI_STATUS_TRACE_ERR:
            errMessage = errorString[CLI_STATUS_TRACE_ERR];
            syntax = TRUE;
            break;

        case CLI_STATUS_TRACE_VALID_RANGE:
            errMessage = errorString[CLI_STATUS_TRACE_VALID_RANGE];
            syntax = TRUE;
            break;

        case CLI_STATUS_WRT_FAILED:
            errMessage = errorString[CLI_STATUS_WRT_FAILED];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_TRCMASK:
            errMessage = errorString[CLI_STATUS_INVALID_TRCMASK];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_SUBSYSTEM:
            errMessage = errorString[CLI_STATUS_INVALID_SUBSYSTEM];
            syntax = TRUE;
            break;

        case CLI_STATUS_BYTE_ERR:
            errMessage = errorString[CLI_STATUS_BYTE_ERR];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_CHANNEL:
            errMessage = errorString[CLI_STATUS_INVALID_CHANNEL];
            syntax = TRUE;
            break;

        case CLI_STATUS_INSUFF_MEM:
            errMessage = errorString[CLI_STATUS_INSUFF_MEM];
            break;

        case CLI_STATUS_UART_ONLY:
            errMessage = errorString[CLI_STATUS_UART_ONLY];
            break;

        case CLI_STATUS_ETC_DISABLED:
            errMessage = errorString[CLI_STATUS_ETC_DISABLED];
            break;

        case CLI_STATUS_ETC_DISABLE_FAIL:
            errMessage = errorString[CLI_STATUS_ETC_DISABLE_FAIL];
            break;

        case CLI_STATUS_INVALID_TIMEOUT:
            errMessage = errorString[CLI_STATUS_INVALID_TIMEOUT];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_MODE:
            errMessage = errorString[CLI_STATUS_INVALID_MODE];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_INTERFACE:
            errMessage = errorString[CLI_STATUS_INVALID_INTERFACE];
            syntax = TRUE;
            break;

        case CLI_STATUS_NO_SGX_DEVICES:
            errMessage = errorString[CLI_STATUS_NO_SGX_DEVICES];
            break;

        case CLI_STATUS_INVALID_INITIATOR:
            errMessage = errorString[CLI_STATUS_INVALID_INITIATOR];
            syntax = TRUE;
            break;

        case CLI_STATUS_XFER_FAILED:
            errMessage = errorString[CLI_STATUS_XFER_FAILED];
            break;

        case CLI_STATUS_INVALID_FILE_LEN:
            errMessage = errorString[CLI_STATUS_INVALID_FILE_LEN];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_BUF_ID:
            errMessage = errorString[CLI_STATUS_INVALID_BUF_ID];
            syntax = TRUE;
            break;

        case CLI_STATUS_CREATE_THRD_FAILED:
            errMessage = errorString[CLI_STATUS_CREATE_THRD_FAILED];
            break;

        case CLI_STATUS_FLASH_ERROR:
            errMessage = errorString[CLI_STATUS_FLASH_ERROR];
            break;

        case CLI_STATUS_NO_FLASH:
            errMessage = errorString[CLI_STATUS_NO_FLASH];
            break;

        case CLI_STATUS_INVALID_PARAM_NUM:
            errMessage = errorString[CLI_STATUS_INVALID_PARAM_NUM];
            syntax = TRUE;
            break;

        case CLI_STATUS_ILLEGAL_RESET_ARG:
            errMessage = errorString[CLI_STATUS_ILLEGAL_RESET_ARG];
            break;

        case CLI_STATUS_INVALID_PKT_SIZE:
            errMessage = errorString[CLI_STATUS_INVALID_PKT_SIZE];
            break;

        case CLI_STATUS_INVALID_DELAY_ARG:
            errMessage = errorString[CLI_STATUS_INVALID_DELAY_ARG];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_PATTERN_ARG:
            errMessage = errorString[CLI_STATUS_INVALID_PATTERN_ARG];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_PARAM_SGPIO:
            errMessage = errorString[CLI_STATUS_INVALID_PARAM_SGPIO];
            syntax = TRUE;
            break;

        case CLI_STATUS_INFO_NOT_AVAILABLE:
            errMessage = errorString[CLI_STATUS_INFO_NOT_AVAILABLE];
            break;

        case CLI_STATUS_ERROR_PRINTED:
            errMessage = errorString[CLI_STATUS_ERROR_PRINTED];
            break;

        case CLI_STATUS_MEM_DL_FAILED:
            errMessage = errorString[CLI_STATUS_MEM_DL_FAILED];
            break;

        case CLI_STATUS_MEM_UL_FAILED:
            errMessage = errorString[CLI_STATUS_MEM_UL_FAILED];
            break;

        case CLI_STATUS_FW_DL_FAILED:
            errMessage = errorString[CLI_STATUS_FW_DL_FAILED];
            break;

        case CLI_STATUS_FW_UL_FAILED:
            errMessage = errorString[CLI_STATUS_FW_UL_FAILED];
            break;

        case CLI_STATUS_INVALID_BUF_OFFSET:
            errMessage = errorString[CLI_STATUS_INVALID_BUF_OFFSET];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_MEM_ADDRESS:
            errMessage = errorString[CLI_STATUS_INVALID_MEM_ADDRESS];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_FILENAME:
            errMessage = errorString[CLI_STATUS_INVALID_FILENAME];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_IP_ADDRESS:
            errMessage = errorString[CLI_STATUS_INVALID_IP_ADDRESS];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_FILE_SIZE:
            errMessage = errorString[CLI_STATUS_INVALID_FILE_SIZE];
            syntax = TRUE;
            break;

        case CLI_STATUS_INVALID_OP_MODE:
            errMessage = errorString[CLI_STATUS_INVALID_OP_MODE];
            break;
 
        case CLI_STATUS_IN_USE:
            errMessage = errorString[CLI_STATUS_IN_USE];
            break;

        case CLI_STATUS_INVALID_PORT:
            errMessage = errorString[CLI_STATUS_INVALID_PORT];
            break;

        case CLI_STATUS_INVALID_DOMAIN:
            errMessage = errorString[CLI_STATUS_INVALID_DOMAIN];
            break;

        default:
            break;
    }

    /*print required message from the command return.*/
    if (errMessage[0] != '\0')
    {
        fprintf(&(PtrCliSessionInfo->OutFileHandle), "\r\n%s\r\n", errMessage);
    }

    /*verify syntax of the command should be printed.*/
    if ( syntax == TRUE )
    {
        /*print one line help for command syntax in event of invalid command input.*/
        fprintf(&(PtrCliSessionInfo->OutFileHandle), "\r\n%s\r\n%s",
                errorString[CLI_STATUS_SYNTAX], PtrCliSessionInfo->PtrCurCommand->OneLineHelp);
    }
}


/**
 *
 * @Name: cliHistoryGetNext()
 *
 * @Description: This helper function returns the previous command in history
 *
 ******************************************************************************/
char* cliHistoryGetPrevious(void)
{
    U32 tmpIndex;

    tmpIndex = gCliHistoryIterateIndex;
    
    if (tmpIndex == 0) 
    {
        tmpIndex = gTotalCmd-1;
    } 
    else
    {
        tmpIndex--;
    }

    gCliHistoryIterateIndex = tmpIndex;
    return (gCliHistory[tmpIndex]);
}


/**
 *
 * @Name: cliHistoryGetNext()
 *
 * @Description: This helper function returns the next command in history
 *
 ******************************************************************************/
char* cliHistoryGetNext(void)
{
    U32 tmpIndex;

    if ((gTotalCmd < CLI_HISTORY_LENGTH) &&
        (gCliHistoryIterateIndex == gCliHistoryAddToIndex))
    {
        // history index synced with add index, set it back
        gCliHistoryIterateIndex--;
    }

    tmpIndex = gCliHistoryIterateIndex;

    if (tmpIndex == (gTotalCmd-1)) 
    {
        tmpIndex = 0;
    }
    else
    { 
        tmpIndex++; 
    }

    gCliHistoryIterateIndex = tmpIndex;
    return (gCliHistory[tmpIndex]);
}


/**
 *
 * @Name: cliHistoryGetNext()
 *
 * @Description: This function returns the command in history at an index
 *
 * @param index - index of the command to return in history structure
 *                
 * @return - returns the command in history at the provided index
 *           
 ******************************************************************************/
char * cliHistoryGetByIndex(U32 index)
{
    if ((index >= CLI_HISTORY_LENGTH) ||
        (gCliHistory[index][0] == 0))
    {
        return NULL;
    }
    
    return (gCliHistory[index]);
}


/**
 *
 * @Name: cliHistoryGetCurrentIndex()
 *
 * @Description: This function returns the current index in history
 *
 ******************************************************************************/
U32 cliHistoryGetCurrentIndex(void)
{
    return gCliHistoryAddToIndex;
}

