/***************************************************************************
 *                                                                         *
 *  (c) 2015-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliCore.h
 *          Title:  Command Line Interface.
 *     Programmer:  Prashant Badgujar
 *  Creation Date:  March 27, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  12/15/23  GH   DCSG01611385: Add #define CLI_HISTORY_LENGTH
 *  02/10/22  SYI  DCSG01113340: CSET DCSG00969149: Added INVALID DOMAIN error
 *  01/21/22  VP   DCSG01122035: Update CLI cmd structure for argument validation
 *  01/18/22  SS   DCSG01119492: Add CLI_STATUS_INVALID_PORT error type
 *  11/12/20  VP   DCSG00324014: Removed GHS compiler specific definitions
 *  05/11/20  ASV  DCSG00211953 moving VT100_ESC_CLEAR_SCREEN defination from this file to basetypes.h
 *  08/28/19  SAN  PEXSW-1390: Add CLI 'clear' command to clear the terminal
 *  08/01/19  SAN  PEXSW-1362: Add extended key code definitions
 *  04/30/19  PU   PEXSW-682: Add CLI_STATUS_IN_USE error
 *  03/22/19  KF   PEXSW-1013: Increase CmdLine Length for Secure Key input
 *  12/12/18  KF   PEXSW-132: increase CmdLine Length for hash Key input
 *  02/06/18  BP   SCGCQ00997156: Removed unused CLI_STATUS values.
 *  05/22/17  SAN  SCGCQ01349996: Add definition for linefeed ASCII code
 *  05/10/17  DJG  SCGCQ01332193: Restored cli telnet and tftp support.
 *  04/14/17  JM   SCGCQ01204599: Change CLI_STATUS_INVALID_PORT to
 *                 CLI_STATUS_INVALID_INITIATOR for clarity.
 *  03/06/17  BP   SCGCQ01212526: Added CLI_STATUS_INVALID_OP_MODE
 *  04/19/16  BP   SCGCQ01051249: Cleaned up Doxygen tags.
 *  02/24/15  KAM  Initial version for Tiger based on Cub
 *
 *
 * Description
 * ------------
 *  This file contains API header for Command Line Interface.
 *
 *-----------------------------------------------------------------------------
 */


#if !defined _CLI_CORE_H
#define _CLI_CORE_H

#include "fileStructure.h"

/* Default IO Buffer sizes for the CLI IO buffering handling
 * The IO buffering will be used for telnet, ssh and all the
 * non-UART CLI transports. */
#define CLI_IO_BUFFER_SIZE              64

/* Set the define value to 1 for reporting the errors on UART terminal.
   Post development this define must be set to 0 to exclude the error
   reporting code. */
#define CLI_DEV_ERROR_REPORT            0

/* Various key codes
 * For special keys, such as UP/DOWN arrows, a sequence of 3 bytes
 * is supplied as input. These will be in the form:
 *
 *    ESC --> EXT_CODE --> KEY_CODE
 *
 * Other special keys, such as HOME/END, a sequence of 4 bytes
 * is supplied as input. These will be in the form:
 *
 *    ESC --> EXT_CODE --> KEY_CODE --> HALT_CODE
 *
 * Function keys result in a sequence of 5 bytes with a different
 * extended sequence code in the 3rd byte:
 *
 *    ESC --> EXT_CODE --> EXT_FN_SEQ_1 --> FN_CODE --> HALT_CODE   (F1-F8)
 *    ESC --> EXT_CODE --> EXT_FN_SEQ_2 --> FN_CODE --> HALT_CODE   (F9-F12)
 */
#define CLI_KEY_NULL                    '\0'
#define CLI_KEY_LF                      '\n'
#define CLI_KEY_CR                      '\r'
#define CLI_KEY_TAB                     '\t'
#define CLI_KEY_SPACE                   ' '
#define CLI_KEY_BACKSPACE               '\b'
#define CLI_KEY_EXT_BACKSPACE           127

/* Extended key sequence codes */
#define CLI_KEY_ESCAPE                  27
#define CLI_KEY_EXT_CODE                91     // '['
#define CLI_KEY_KEYPAD_CODE             79     // 'O'
#define CLI_KEY_EXT_FN_SEQ_1            49     // F1-F8
#define CLI_KEY_EXT_FN_SEQ_2            50     // F9-F12
#define CLI_KEY_EXT_SEQ_HALT            126    // '~'

/* 3-byte sequence keys */
#define CLI_KEY_ARROW_UP                65
#define CLI_KEY_ARROW_DOWN              66
#define CLI_KEY_ARROW_LEFT              68
#define CLI_KEY_ARROW_RIGHT             67
#define CLI_KEY_KEYPAD_DIV              81
#define CLI_KEY_KEYPAD_MULT             82
#define CLI_KEY_KEYPAD_SUB              83

/* 4-byte sequence keys */
#define CLI_KEY_HOME                    49
#define CLI_KEY_END                     52
#define CLI_KEY_INSERT                  50
#define CLI_KEY_DELETE                  51
#define CLI_KEY_PAGE_UP                 53
#define CLI_KEY_PAGE_DOWN               54

/* 5-byte sequence 1 keys */
#define CLI_KEY_FN_1                    49
#define CLI_KEY_FN_2                    50
#define CLI_KEY_FN_3                    51
#define CLI_KEY_FN_4                    52
#define CLI_KEY_FN_5                    53
#define CLI_KEY_FN_6                    55
#define CLI_KEY_FN_7                    56
#define CLI_KEY_FN_8                    57

/* 5-byte sequence 2 keys */
#define CLI_KEY_FN_9                    48
#define CLI_KEY_FN_10                   49
#define CLI_KEY_FN_11                   51
#define CLI_KEY_FN_12                   52

/* For legacy code */
#define CLI_LF                          CLI_KEY_LF
#define CLI_CR                          CLI_KEY_CR
#define CLI_BACKSPACE                   CLI_KEY_BACKSPACE
#define CLI_SPACE                       CLI_KEY_SPACE

/* #define values */
#define CLI_TX_NO_TIME_SLICE            0
#define CLI_THREAD_STACK_SIZE           4096
#define CLI_TX_INHERIT                  1
#define CLI_ON_BIT                      1
#define CLI_RX_BUFF_SIZE                32
#define CLI_MAX_CMD_LINE_LENGTH         121     /* cmd line of 120 plus 1 for NULL */
#define CLI_ONE_LINE_HELP_MAX_LENGTH    150
#define CLI_CMD_DELIMS                  " "
#define CLI_MAX_TOKEN_LENGTH            64

/* CLI Doorbell Signature. */
#define HAL_CLI_SIGNATURE               0x3E

/* Max no of token can be command length divide by 2 */
#define CLI_MAX_NUM_OF_TOKENS           (CLI_MAX_CMD_LINE_LENGTH >> 1)

/* Max tokens excluding the command */
#define CLI_MAX_NUM_OF_ARG              (CLI_MAX_NUM_OF_TOKENS - 1)

/* Number of commands kept in history */
#define CLI_HISTORY_LENGTH              32

/* Possible return values of CLI API. */
typedef enum _CLI_STATUS
{

    CLI_STATUS_SUCCESS          =0x00,
    CLI_STATUS_INVALID_SYNTAX,
    CLI_STATUS_INVALID_WRT_TYPE,
    CLI_STATUS_INVALID_ADDRESS,
    CLI_STATUS_INVALID_PARAMETER,
    CLI_STATUS_INVALID_MEM_LEN,
    CLI_STATUS_DATA_OVERFLOW_8,
    CLI_STATUS_DATA_OVERFLOW_16,
    CLI_STATUS_DATA_OVERFLOW_32,
    CLI_STATUS_INVALID_WRT_DATA,
    CLI_STATUS_THREAD_ERROR,
    CLI_STATUS_READ_CFG_ERR,
    CLI_STATUS_INVALID_PG_ID,
    CLI_STATUS_INVALID_REGION,
    CLI_STATUS_ERASE_FAILED,
    CLI_STATUS_INVALID_ERASE_PARAM,
    CLI_STATUS_RD_MFG_FAILED,
    CLI_STATUS_RD_LOG_ERROR,
    CLI_STATUS_INVALID_STRING,
    CLI_STATUS_NO_QUOTES,
    CLI_STATUS_LOG_ADD_ERR,
    CLI_STATUS_CLR_LOG_ERR,
    CLI_STATUS_TRACE_ERR,
    CLI_STATUS_CLEAR_TRACE_ERR,
    CLI_STATUS_ENTER_HEX,
    CLI_STATUS_TRACE_VALID_RANGE,
    CLI_STATUS_WRT_FAILED,
    CLI_STATUS_INVALID_TRCMASK,
    CLI_STATUS_INVALID_SUBSYSTEM,
    CLI_STATUS_BYTE_ERR,
    CLI_STATUS_INVALID_CHANNEL,
    CLI_STATUS_INSUFF_MEM,
    CLI_STATUS_UART_ONLY,
    CLI_STATUS_ETC_DISABLED,
    CLI_STATUS_ETC_DISABLE_FAIL,
    CLI_STATUS_INVALID_TIMEOUT,
    CLI_STATUS_INVALID_MODE,
    CLI_STATUS_INVALID_INTERFACE,
    CLI_STATUS_NO_SGX_DEVICES,
    CLI_STATUS_INVALID_INITIATOR,
    CLI_STATUS_XFER_FAILED,
    CLI_STATUS_INVALID_FILE_LEN,
    CLI_STATUS_INVALID_BUF_ID,
    CLI_STATUS_CREATE_THRD_FAILED,
    CLI_STATUS_FLASH_ERROR,
    CLI_STATUS_NO_FLASH,
    CLI_STATUS_INVALID_PARAM_NUM,
    CLI_STATUS_ILLEGAL_RESET_ARG,
    CLI_STATUS_INVALID_PKT_SIZE,
    CLI_STATUS_INVALID_DELAY_ARG,
    CLI_STATUS_INVALID_PATTERN_ARG,
    CLI_STATUS_INVALID_PARAM_SGPIO,
    CLI_STATUS_MEM_DL_FAILED,
    CLI_STATUS_MEM_UL_FAILED,
    CLI_STATUS_FW_DL_FAILED,
    CLI_STATUS_FW_UL_FAILED,
    CLI_STATUS_INVALID_BUF_OFFSET,
    CLI_STATUS_INVALID_MEM_ADDRESS,
    CLI_STATUS_INVALID_FILENAME,
    CLI_STATUS_INVALID_IP_ADDRESS,
    CLI_STATUS_INVALID_FILE_SIZE,
    CLI_STATUS_INVALID_OP_MODE,
    CLI_STATUS_SYNTAX,
    CLI_STATUS_FAILED,
    CLI_STATUS_INFO_NOT_AVAILABLE,
    CLI_STATUS_IN_USE,
    CLI_STATUS_INVALID_PORT,
    CLI_STATUS_INVALID_DOMAIN,
    CLI_STATUS_ERROR_PRINTED

} CLI_STATUS;

/* Declare a forward reference to the structure CLI_SESSION_INFO */
typedef struct CLI_SESSION_INFO CLI_SESSION_INFO, *PTR_CLI_SESSION_INFO;

/* Function Pointers to CLI commands executing functions.*/
typedef CLI_STATUS (* CLI_COMMAND_FUNCTION_PTR)( PTR_CLI_SESSION_INFO PtrSessionInfo );

/* Function pointer to CLI help display function. */
typedef CLI_STATUS (* PTR_CLI_DISPLAY_HELP)(PTR_CLI_SESSION_INFO PtrSessionInfo);

/* Function pointer to CLI get user command function. */
typedef void (* PTR_CLI_GET_COMMAND)(PU8 Choice, FILE *PtrOutFileHandle);

/* Function pointer to CLI command prompt function. */
typedef void (* PTR_CLI_CMD_PROMPT)( U32 ThreadInput );

/* CLI Command Node to hold CLI commands in CLI command linked list.*/
typedef struct _CLI_CMD_NODE CLI_CMD_NODE, *PTR_CLI_CMD_NODE, **PTR_PTR_CLI_CMD_NODE;

struct _CLI_CMD_NODE
{
    /* Pointer to command string.*/
    PU8  Command;

    /* Pointer to one line command help string .*/
    PU8  OneLineHelp;

    /* Required number of arguments */
    U8   MinArgCount;

    /* Maximum number of arguments including optional ones (-1 means no limit) */
    U8   MaxArgCount;

    /* command handler function pointer*/
    CLI_COMMAND_FUNCTION_PTR   PtrToFunCall;

    /* Pointer to next node in the list*/
    PTR_CLI_CMD_NODE    PtrNext;
};

/* This structure holds all registered CLI commands */
typedef struct _CLI_CMD_LIST
{
    /* No. of registered commands */
    U16 CliCommandCount;
    /* Command list head pointer */
    PTR_CLI_CMD_NODE PtrCliCmdListHead;

}CLI_CMD_LIST,*PTR_CLI_CMD_LIST;


/* Structure for CLI session thread input parameters.
   This shall be used by the CLI session thread function
   irrespective of the transport either UART or Ethernet.*/
struct CLI_SESSION_INFO
{
    /* Out file handle. For UART this shall be 0 and for
       Telnet based CLI this shall be the socket ID. */
    FILE OutFileHandle;

    /* Handle to CLI session thread */
    HALI_OS_HANDLE  CliThreadHandle;

    /* CLI session thread stack pointer */
    void *PtrCliThreadStack;

    /* Pointer to the help display function.*/
    PTR_CLI_DISPLAY_HELP fptrDisplyHelp;

    /* Pointer to the get command function.*/
    PTR_CLI_GET_COMMAND fptrGetCommandString;

    /* CliCmdList holds CLI commands registered with session*/
    CLI_CMD_LIST CliCmdList;

    /* Currently active command - cmd given on cmd prompt .*/
    PTR_CLI_CMD_NODE PtrCurCommand;

    /* Number of tokens in command received.*/
    U32 TokenInCmdRcd;

    /* Command string. */
    U8 inputString[CLI_MAX_CMD_LINE_LENGTH];

    /* This array will hold CLI command parameters.*/
    PU8 PtrCmdParams[CLI_MAX_NUM_OF_TOKENS];

    /* Flag to hold session state */
    BOOL SessionActive;

    /* Flag to show if there is an outstanding tftp command */
    BOOL TftpActive;

    /* Used to store session specfic private data.
     * Not used by CLI core
     */
    U32 PrivateData;
};


/**
 * @Name: cliCoreInit()
 *
 * @Description: This function Initializes the CLI Core and CLI command list.
 *              CLI core should be initialized before creating any
 *              CLI sessions (UART). This function makes use of
 *              cliReleaseInit()/cliDebugInit()/oemCliInit() to register
 *              Oem/debug/release CLI commands.
 *
 *****************************************************************************/
void cliCoreInit( void );


/**
 * @Name: cliCreateSession()
 *
 * @Description: This function creates a new cli Session.
 *              Initializes CLI session object, creates the cli thread for the session
 *               and attach the cli session object with the thread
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
 * @Note This function returns FALSE if memory allocation, object creation or thread
 *      creation fails
 *
 *****************************************************************************/
BOOL cliCreateSession( PTR_CLI_SESSION_INFO PtrCliSessionInfo,
                            const U8 * PtrCliSessionName,
                            PTR_CLI_GET_COMMAND FptrGetCmdString );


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
                                PTR_CLI_DISPLAY_HELP FptrOverrideDisplayHelp);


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
void cliInBandCommandPrompt( U32 ThreadInput );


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
BOOL cliInBandParseCmd( PU8 PtrString, PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 * @Name: cliCloseSession()
 *
 * @Description: This function closes the CLI session.
 *              CLI session thread is deleted and releases all resourses
 *              attached with the CLI session
 * @param PtrCliSessionInfo     - Pointer to the CLI Session Information structure
 *
 * @Note This function returns if CLI thread termination or deletion fails without
 *      proceeding further
 *****************************************************************************/
void cliCloseSession( PTR_CLI_SESSION_INFO PtrCliSessionInfo );


/**
 * @Name:   cliReleaseInit()
 *
 * @Description: This function is exported weakly. Default weak implementation
 *               does nothing. This WEAK function can be overridden by
 *               redefining the function to initialize and register release
 *               build specific CLI commands.
 *              Invoked by cliCoreInit() function
 *
 * @param PtrCliCmdList - Pointer to the CLI Command List
 *               structure.
 *
 *****************************************************************************/
WEAK void cliReleaseInit( PTR_CLI_CMD_LIST PtrCliCmdList );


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
WEAK void cliDebugInit( PTR_CLI_CMD_LIST PtrCliCmdList );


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
WEAK void oemCliInit( PTR_CLI_CMD_LIST PtrCliCmdList );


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
WEAK void cliFwFaultConsoleCmdRegister( PTR_CLI_CMD_LIST PtrCliCmdList );


/**
 * @Name: cliFwFaultConsoleInit()
 *
 * @Description: This function initializes the Command Line Interface for the
 *               firmware fault handler.
 *
 * @return - Pointer to the session information for the fault handler CLI
 *
 *****************************************************************************/
PTR_CLI_SESSION_INFO cliFwFaultConsoleInit( void );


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
void cliFaultConsoleTxBytes( U8 *PtrBuffer, U32 NumBytesToTransmit );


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
                             U32 Timeout );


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
 *****************************************************************************/
void cliCommandPrompt( U32 ThreadInput );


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
                               PTR_CLI_CMD_LIST  PtrCliCmdList );


/**
 * @Name:   cliParseCmd()
 *
 * @Description: This function parses the command line input and
 *             calls the corresponding function if parsing is
 *             done successfully.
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
BOOL cliParseCmd( PU8 String, PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 * @Name:   cliPrintHelp()
 *
 * @Description: This function displays CLI help. It displays
 *             command name and syntax for command.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliPrintHelp( PTR_CLI_SESSION_INFO PtrSessionInfo );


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
CLI_STATUS cliClearTerminal( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 * @Name:   cliGetString()
 *
 * @Description: This function reads user input string using getchar
 *            function. This is the default function used by
 *      CLI core to read input string.
 *
 * @param  PtrInputBuff - memory pointer to store user input string
 *
 * @param PtrOutFileHandle File Handle pointer
 *
 *****************************************************************************/
void cliGetString( PU8 PtrInputBuff, FILE *PtrOutFileHandle );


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
void cliInit(void);


/**
 * @Name:   cliMaxSessionsExceededHandler()
 *
 * @Description: This function display the max sessions exceeded notification, sleeps
 *               for some time to display the message and then closes the session.
 *
 * @param PtrCliSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @note This is passed as parameter to the cliCreateSessionEx() function to
 * override the cliPrintHelp() function which gets called at the begining
 * of a CLI session thread.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliMaxSessionsExceededHandler( PTR_CLI_SESSION_INFO PtrCliSessionInfo );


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
 *****************************************************************************/
void cliErrorHandler( CLI_STATUS RetStatus, PTR_CLI_SESSION_INFO PtrCliSessionInfo );

#endif /* _CLI_CORE_H */
