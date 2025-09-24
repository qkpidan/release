/***************************************************************************
 *                                                                         *
 *  (c) 2009-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  fwHealth.c
 *          Title:  Firmware Health Handler
 *     Programmer:  Brett Henning
 *  Creation Date:  February 24, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/02/24  HN    DCSG01684715: Added Filename, Line and Fault code to Trace buffer during fwFault
 *  10/23/23  VPK   DCSG01549181: Defined structure gTraceDecodeReadContext
 *  08/18/23  PT    DCGS01379926: Changes to fix ramdebug compilation
 *  05/15/23  JA    DCSG01491360: CSET DCSG01485445: Skip enabling debug ports for the SMM fault
 *  03/20/23  JA    DCSG01453831: CSET DCSG01438388: API changes for configureDebugPortFromSbr
 *  12/05/22  PT    DCSG01314154: Added changes for SMM traces
 *  11/31/22  JA    DCSG01335158: Remove secure erase data operation from main FW
 *  11/17/22  KB    DCSG01363617: API updates for security code refactor
 *  11/17/22  AD    DCSG01360670: Incorporated the modified haliSecBoot API
 *  09/12/22  KB    DCSG01302701: Add security library support and use new
 *                                trace APIs for ooblib
 *  09/01/22  AD    DCSG01310735: Set FW DB to error state when it faults
 *  06/21/22  AD    DCSG01246141: Enable the debug ports as specified in SBR if
 *                                firmware faults to ease the recovery
 *  06/07/22  SS    DCSG01228041: Check trace buffer wrap around case correctly
 *                                and start diag buffer copy from traceHead
 *  05/04/22  SS    DCSG01191891: Add helper function to get the minimum host
 *                                diag buffer size required
 *  03/03/22  DC    DCSG91137457: Add SPI lib trace support in FW trace
 *  02/04/22  VP    DCSG01113195: CSET DCSG00398153: Coverity fix for CID 27429
 *  02/03/22  KB    DCSG01078506: Removed older oob_common based PLDM support
 *  02/03/22  MS    DCSG01128966: Updated to insert dummystring if backplane
 *                                library is disabled by the platform
 *  01/12/22  AD    DCSG01075653: Enhance host diag buffer support to copy the
 *                                previously stored traces
 *  12/01/21  SR    DCSG01086095: Remove BP module specific conditional compilation
 *  11/04/21  KB    DCSG01040994: Add OOB shim library support
 *  10/25/21  AD    DCSG00920238: Enable host diagnostic buffer support in Atlas 2
 *  10/20/21  MS    DCSG00945623: Removed ooblib check for OOB feature support
 *  08/13/21  KB    DCSG01017050: Return true from fwTracePrepareDatabase
 *                  even when OOB and PLDM are disabled.
 *  07/26/21  KB    DCSG00946465: Add OOB library support
 *  04/19/21  SAN   DCSG00951127: DCSG00305997: Remove now unused function
 *                  fwCoreDumpGetLibRevs()
 *  03/09/21  MC    DCSG00831326: Added PTrace trace support
 *  04/24/20  KB    DCSG00151557: Assigned Dummy trace string to ptrFormatString when PLDM
 *                  is disabled
 *  04/15/20  KB    DCSG00137177: Included Backplane API call only when Backplane is enabled
 *  04/14/20  MS    DCSG00137046: Included PLDM calls only if PLDM is enabled
 *  03/11/20  JY    PEXSW-1627: Fix coverity 50170(Missing break in switch)
 *  10/13/19  SAN   PEXSW-1461: Fix clobber on ENTER due to no LF
 *  07/09/19  MS    PEXSW-323: Added Trace string support for PLDM
 *  06/25/19  SAN   PEXSW-1279: Remove conditional for backplane support
 *  06/04/19  PU    PEXSW-1197: Ported Expander issueFwFault code
 *  05/21/19  VP    PEXSW-1170: Update tracing infrastructure to handle the
 *                  addition of backplane module.
 *  04/08/19  PU    PEXSW-1037: Fix Coverity 22312 - Restrict size to allow
 *                  for NULL termination in buffer.
 *  10/10/18  PU    PEXSW-564: Replaced haliPCIeSysDma to haliPCIeSysDmaIocReq
 *  03/05/18  BP    SCGCQ01581489: Updated log event qualifier.
 *  02/07/18  SAN   SCGCQ01580399: Update call to haliUartLowLevelConfigure()
 *                  with new parameter containing UART config options
 *  08/09/17  BP    SCGCQ01040984: Enabled release fault behavior with LEDs.
 *  06/27/17  BP    SCGCQ01316723: Added adjustable diag buffer threshold.
 *  04/10/17  BP    SCGCQ01318556: Separate OEM function into oemHealth.c.
 *  03/31/17  BP    SCGCQ01289320: Created thread for diag buffers.
 *  09/13/16  BP    SCGCQ00897915: Added support functions for diag buffers.
 *  08/24/16  BP    SCGCQ00929832: Added oemLogAddEntryMpiEvent().
 *  05/06/16  BP    SCGCQ01081915: Added variable for ENABLE_SES compile.
 *  04/19/16  BP    SCGCQ01051249: Cleaned up Doxygen tags.
 *  04/15/16  BP    SCGCQ01040175: Declared sFwFaultVars and function
 *                  logFlashInitializeRegion static to ensure appropriate
 *                  use of access functions.
 *  03/28/16  BP    SCGCQ01046330: HALI_LOG_ARGS_CDB_SENSE uses a 32-bit
 *                  initiator ID rather than a SAS address.
 *  11/06/15  KAM   SCGCQ00947150: Enable coredump generation during fault.
 *  11/05/15  KAM   SCGCQ00945752: update issueFwFault() to avoid calling
 *                  unimplemented routines and force use of the debug CLI
 *                  for all build types.
 *  10/23/15  KAM   SCGCQ00938813: Add PMG tracing support.
 *  06/29/15  MJK   SCGCQ00878852: Added call to FMU during fault.
 *  02/24/15  KAM   Initial version for Dragon seeded from Cub.
 *
 * Description
 * ------------
 *  This file contains the firmware fault and health handler.
 *
 *-------------------------------------------------------------------------
 */


#include "haliApi.h"
#include "stdio.h"
#include "string.h"
#include "cliCore.h"
#include "fwTraceDebug.h"
#include "cliCommon.h"
#include "cliPlatform.h"
#include "fwInit.h"
#if ( ENABLE_SES )
#include "sesGeneric.h"
#endif
#include "pmgApi.h"
#include "backplaneApi.h"
#include "seciApi.h"
#include "mpiMessaging.h"
#include "shaliSmmFwShimApi.h"

#if ( ENABLE_PTRACE )
#include "ptraceMain.h"
#endif

#if (  ENABLE_MCTP )
#include "oobShimApi.h"
#include "oobUtilsiDefs.h"
#include "oobUtilsiFwApi.h"
#endif


/* Determines how the debug CLI is included in the code.  If set to DEBUG, the
 * debug CLI will be used for debug and ramdebug builds, and normal handling
 * will be used for release.  This can be set to 0 or 1 to debug the two
 * available fault behaviors.  A value of 0 will cause the release handler to
 * be available in a debug build.
 */
#define USE_DEBUG_CLI   (DEBUG)

/*
 * Definitions and structure used for outputting the error codes to LED(s).
 */
typedef enum _FAULT_LED_STATE
{
    FAULT_LED_FAST_BLINK_ON_SEQUENCE  = 0,
    FAULT_LED_FAST_BLINK_OFF_SEQUENCE = 1,
    FAULT_LED_PAUSE_BEFORE_ERROR_CODE = 2,
    FAULT_LED_PAUSE_BEFORE_ERROR_BIT  = 3,
    FAULT_LED_OUTPUT_SET_ERROR_BIT    = 4,
    FAULT_LED_OUTPUT_CLEAR_ERROR_BIT  = 5,
    FAULT_LED_PAUSE_AFTER_ERROR_BIT   = 6
} FAULT_LED_STATE;

#define FAULT_LED_NUMBER_OF_FAST_BLINKS  (10)

typedef struct _S_FAULT_LED_STATE_MACHINE
{
    U32  timerValue;
    U32  iteration;
    U32  blinkState;
} FAULT_LED_STATE_MACHINE;

/* Global struct to store all of the values for the FW health functions */
FW_FAULT_LOCAL_GLOBALS gFwFaultVars;
/* Global array to store max num of trace string details for all existing
 * subsystems */
U32 gFwTraceSubsystemMaxIndexArray[HALI_PRINT_SUBSYS_MAX];

/* Store the context of Log decode buffer's read operation */
FW_HEALTH_LOG_DECODE_COPY_CONTEXT gLogDecodeReadContext;

/* Store the context of trace decode buffer read operation */
FW_HEALTH_TRACE_DECODE_COPY_CONTEXT gTraceDecodeReadContext;

/* Fault Debug Variables */
#if USE_DEBUG_CLI
U32  gDebugFaultCode;        /* Used for debugging to save the fault code */
U32  gDebugFaultReturnAddr;  /* Used for debugging to save the link register */
/* If TRUE, reset the chip to leave the fault. */
U32  gFaultResetChip = FALSE; /* For debugger to allow a chip reset */

static FAULT_LED_STATE_MACHINE sFaultLedState;
#endif

/**
  * The trace subsystem is designed to have one string by default which is
  * defined as a new line. That is the first string in the array of trace
  * strings. Though it is not to be used, the trace subsystem requires it.
  * Hence a dummy string is defined here to contain the default new
  * line string to be used when either SES, Backplane, MCTP or Ptrace is
  * compiled out.
  */
static const char *sDummyTraceString = "\n";


/* Fault Debug Routines */
#if USE_DEBUG_CLI
static void fwHealthFaultMonitor( U32 FaultCode, char *ModuleName, int LineNumber );
static BOOL fwHealthGetCliCommand( PTR_CLI_SESSION_INFO PtrSessionInfo, PU32 PtrIndex );
static void fwHealthUpdateLeds( U32 FaultCode );
#endif

/* Pointer to fault CLI console session. This session gets created during firmware
 * initialization
 */
PTR_CLI_SESSION_INFO gPtrFaultSessionInfo;


/**
 *
 * @Name:   getArmReg()
 *
 * @Description: This Assembly function Reads Processor as well as Co-Processor
 *               Registers.
 *
 * @param prtArmRegs - ARM Processor Register structure pointer.
 *
 * @note This function in defined in register.s file in /core/src directory.
 *****************************************************************************/
extern void getArmReg(PTR_CLI_ARM_REGISTERS prtArmRegs);

/**
 *
 * @Name:   issueFwFault()
 *
 * @Description: This is the fault handler.  It should not be called directly,
 *               but via the fwFault() macro.  OEMs will change this function
 *               to fit their needs.
 *
 * @param FaultCode - HAL Fault code
 * @param ModuleName - The filename that called fault.
 * @param LineNumber - The line number in ModuleName that called fault.
 *
 * @note  The default version of this function contains the code used for the
 *        LSI eval card.  The code in here will output the fault code to the
 *        UART, flash the fault code twice on the heartbeat LED, and then reset
 *        the switch.
 *        This function does not return.
 *
 *****************************************************************************/
void issueFwFault(U32 FaultCode, char *ModuleName, int LineNumber)
{
    HALI_LOG_ENTRY_FAULT_DIAG_INFO logFaultEvent = {0};
    char fileString[48];
    char *cptr = NULL;
    int lengthToCopy = 0;


    /* Update the FW state in FW scratchpad register */
    haliMgmtArmDoorbellStateSet( HALI_MGMT_ARM_DB_FW_TOOLS_SYNC,
                                 HALI_MGMT_ARM_DB_STATE_ERROR );

    /* Normally it is not safe to use character strings in Traces. In this case
     * the __MODULE__  name string is pre-allocated by the compiler in the string
     * literal section (not in the stack or heap), and hence safe to use as
     * trace argument
     */


    lengthToCopy = MIN( sizeof(fileString) - 1, strlen(ModuleName));

    if ( strlen(ModuleName) >  sizeof(fileString)) {
        cptr = ModuleName + ( strlen(ModuleName) - sizeof(fileString)) + 1; // We can copy only fileString -1 chars to leave space for \0
    }
    else {
        cptr = ModuleName; 
    }


    strncpy(fileString, cptr , lengthToCopy);
    fileString[sizeof(fileString) - 1] = '\0';
    FW_TRACE3_MACRO( HALI_TRACE_SEVERITY_ERROR,
        FW_TRACE_STR_FW_FAULT_FILE_NAME,
        FW_TRACE_MASK_GENERAL,
        FaultCode, fileString,
        LineNumber );
    /* Character strings are not safe to use from the Heap or the Stack */




#if !(RAMDEBUG)
    /*
     * There could be a chance the debug ports could have been disabled in the
     * secure mode. As the FW is going to fault, it's better to enable the debug
     * ports as specified in SBR to ease the debugging and to allow downloading
     * new image.
     * Since SMM will always enable debug ports before sending an exception request
     * to secondary core when it hits fault, so main FW can skip if fault is on SMM core.
     */
    if( (haliRegsAccessSecBootIsEnabled() == TRUE) &&
        (FaultCode != FAULT_SMM_CORE_EXCEPTION))
    {
        /*
         * Configure the debug ports as specified in the SBR which will allow to
         * pull the debug information
         */
        DBG_PORT_CFG_STATUS  dbgPortCfgSts = configureDebugPortFromSbr(NULL);
        if( dbgPortCfgSts != DBG_PORT_CFG_STS_SUCCESS )
        {
            FW_TRACE1_MACRO( HALI_TRACE_SEVERITY_ERROR,
                             FW_TRACE_STR_DBG_PORT_CFG_ERR,
                             FW_TRACE_MASK_GENERAL,
                             dbgPortCfgSts );
        }
    }
#endif /* RAMDEBUG */

    /*
     * Disable flash locking so that logging can proceed.
     */
    haliFlashLockControl( FALSE );

    /*
     * Reset the watchdog counter so that we have the full watchdog interval
     * to create a log and a crash dump.
     */
    haliWatchdogTimerRestart();

    /* Log fault code to persistent flash log location */
    if( haliLogCreateEntry(&logFaultEvent, HALI_LOG_ENTRY_QUAL_BRCM_LOG_ENTRY) )
    {
        logFaultEvent.LogDataHeader.LogCode = HALI_LOG_CODE_FAULT_DIAGNOSTIC_INFO_1;
        logFaultEvent.LogDataHeader.Locale = HALI_LOG_LOCALE_FAULT;
        logFaultEvent.LogDataHeader.ArgumentType = HALI_LOG_ARGS_FAULT_DIAG_INFO;
        logFaultEvent.LogDataHeader.LogClass = HALI_LOG_CLASS_FATAL;
        logFaultEvent.FaultDiag.Info1.FaultCode = FaultCode;
        logFaultEvent.FaultDiag.Info1.CallingLine = LineNumber;
        logFaultEvent.FaultDiag.Info1.ReturnAddress = __return_address();

        strncpy(logFaultEvent.FaultDiag.Info1.CallingModule, ModuleName,
                    sizeof(logFaultEvent.FaultDiag.Info1.CallingModule) - 1);

        haliLogAddEntry(&logFaultEvent);
    }


    /* Since the LogFault was added to flash, we can re-use the structure */
    if( haliLogCreateEntry(&logFaultEvent, HALI_LOG_ENTRY_QUAL_BRCM_LOG_ENTRY) )
    {
        logFaultEvent.LogDataHeader.LogCode = HALI_LOG_CODE_FAULT_DIAGNOSTIC_INFO_2;
        logFaultEvent.LogDataHeader.Locale = HALI_LOG_LOCALE_FAULT;
        logFaultEvent.LogDataHeader.ArgumentType = HALI_LOG_ARGS_FAULT_DIAG_INFO;
        logFaultEvent.LogDataHeader.LogClass = HALI_LOG_CLASS_FATAL;

        memcpy(logFaultEvent.FaultDiag.Info2.StackTrace,
               (void *)((U32)__return_address() - sizeof(logFaultEvent.FaultDiag.Info2.StackTrace)),
               sizeof(logFaultEvent.FaultDiag.Info2.StackTrace));

        haliLogAddEntry(&logFaultEvent);
    }

    /* Generate a coredump image and save it.  We have no valid
     * register data so just send a NULL.
     */
    if( haliCoreDumpIsEnabled() )
    {
        haliCoreDumpGenerate(HALI_COREDUMP_SOURCE_FWFAULT, NULL);
    }

    /* For the debug build, write the fault code and return address to
     * a global variable.
     */
#if USE_DEBUG_CLI
    gDebugFaultCode = FaultCode;
    gDebugFaultReturnAddr = __return_address();
#endif

    /* Notify the hosts of the fault condition. */
    haliPCIeFmuFault( FMUI_IOC_NUM_ALL, FaultCode );

#if USE_DEBUG_CLI
    /* If this is a debug build, enter the indefinite fault monitor loop. */
    fwHealthFaultMonitor( FaultCode, ModuleName, LineNumber );
#else
    /* Clear the output with a blank line then output the fault code. */
    {
        PTR_CLI_SESSION_INFO ptrSessionInfo = gPtrFaultSessionInfo;
        if( ptrSessionInfo != NULL )
        {
            /* Clear the output with a blank line. */
            fprintf(&ptrSessionInfo->OutFileHandle, "\r\n");
            fprintf(&ptrSessionInfo->OutFileHandle, "FIRMWARE FAULT CODE: 0x%04x\r\n", FaultCode);
            fprintf(&ptrSessionInfo->OutFileHandle, "FAULT LOCATION: %s (%d)\r\n", ModuleName, LineNumber);
        }
    }

    /*
     *  NOTE: the OEM could choose to implement code to indicate a fault here.
     *        For example, flash an LED code, light a special LED, or signal a BMC.
     */

    /*
     *  Cause watchdog driven system reset. This means that this function will not return.
     */
    haliForceWatchdogReset();

#endif
} // end issueFwFault


#if USE_DEBUG_CLI
/**
 *
 * @Name:   fwHealthFaultMonitor()
 *
 * @Description: This function implements the firmware fault monitor for debug
 *             builds. After a fault occurs, the fault monitor is entered. The
 *             fault monitor provides some basic CLI commands to assist with
 *             debugging and recovery.
 *
 * @param FaultCode - HAL Fault code
 * @param ModuleName - The filename that called fault.
 * @param LineNumber - The line number in ModuleName that called fault.
 *
 * @note This function does not return.
 *
 *****************************************************************************/
static void fwHealthFaultMonitor( U32 FaultCode, char *ModuleName, int LineNumber )
{
    static PTR_CLI_SESSION_INFO ptrSessionInfo = NULL;
    BOOL cliCommandToProcess = FALSE;
    U32 index;
    HALI_UART_CONFIG uartConfig;

    /*
     * Check if a nested fault has occurred and we're already in this routine.
     */
    if( ptrSessionInfo != NULL )
    {
        /* Indicate that a fault occurred within the fault monitor. */
        fprintf(&ptrSessionInfo->OutFileHandle, "\r\nNESTED FAULT\r\n");
        fprintf(&ptrSessionInfo->OutFileHandle, "FIRMWARE FAULT CODE: 0x%04x\r\n", FaultCode);
        fprintf(&ptrSessionInfo->OutFileHandle, "FAULT LOCATION: %s (%d)\r\n", ModuleName, LineNumber);
        return;
    }
    haliOsInterruptControl(HALI_OS_INTERRUPT_DISABLE);

    /*
     * In case the fault occurred before the UART was initialized, call the
     * low-level UART configuration API.
     */
    memset( &uartConfig, 0, sizeof(HALI_UART_CONFIG) );
    uartConfig.BaudRate    = HALI_UART_BAUD_115200;
    uartConfig.DataBits    = HALI_UART_DATA_BITS_8;
    uartConfig.Parity      = HALI_UART_PARITY_NONE;
    uartConfig.StopBits    = HALI_UART_STOP_BITS_1;
    uartConfig.FlowControl = HALI_UART_FLOW_CONTROL_DISABLED;
    haliUartLowLevelConfigure( &uartConfig );

    /*
     * The fault console session gets initialized at the start of the day.
     * gPtrFaultSessionInfo points to the session on a successful initialization.
     */
    ptrSessionInfo = gPtrFaultSessionInfo;

    if( ptrSessionInfo != NULL )
    {
        /* Clear the output with a blank line. */
        fprintf(&ptrSessionInfo->OutFileHandle, "\r\n");
        fprintf(&ptrSessionInfo->OutFileHandle, "FIRMWARE FAULT CODE: 0x%04x\r\n", FaultCode);
        fprintf(&ptrSessionInfo->OutFileHandle, "FAULT LOCATION: %s (%d)\r\n\n", ModuleName, LineNumber);
    }
    memset( &sFaultLedState, 0, sizeof(sFaultLedState) );
    sFaultLedState.blinkState = FAULT_LED_FAST_BLINK_ON_SEQUENCE;

    while( 1 )
    {
        /*
         * If the CLI initialization was successful, poll for command requests.
         */
        if( ptrSessionInfo != NULL )
        {
            fprintf(&ptrSessionInfo->OutFileHandle, "dbg> ");
            /*
             * Clear the command line input string before parsing each new
             * command.
             */
            memset(ptrSessionInfo->inputString, 0, CLI_MAX_CMD_LINE_LENGTH);
            index = 0;
            cliCommandToProcess = FALSE;
            while( cliCommandToProcess == FALSE )
            {
                cliCommandToProcess = fwHealthGetCliCommand( ptrSessionInfo, &index );
                /* Has the heartbeat been enabled? */
                if( haliHeartbeatIsEnabled() == TRUE )
                {
                    fwHealthUpdateLeds( FaultCode );
                }
            }
            /* check if command is not empty then process it. */
            if( (ptrSessionInfo->inputString[0] != 0x00) &&
                (ptrSessionInfo->inputString[0] != 0x13)   )
            {
                if( cliParseCmd(ptrSessionInfo->inputString, ptrSessionInfo) == FALSE )
                {
                    fprintf(&ptrSessionInfo->OutFileHandle,
                            " \r\nInvalid Command, Use help to list commands.\r\n" );
                }
            }
        }
        else
        {
            /* Has the heartbeat been enabled? */
            if( haliHeartbeatIsEnabled() == TRUE )
            {
                fwHealthUpdateLeds( FaultCode );
            }
        }
    }
}


/**
 *
 * @Name:   fwHealthGetCliCommand()
 *
 * @Description: This function implements the fault monitor's command line
 *             processor. It collects single characters until an entire command
 *             line is assembled or an error occurs. It only collects a single
 *             character so that the LED control can be interleaved with the
 *             command processing.
 *
 * @param PtrSessionInfo - Pointer to the fault monitor's CLI session.
 * @param PtrIndex - Pointer to the current command line character.
 *
 * @return BOOL - True indicates there is a command line to process.
 *
 *****************************************************************************/
static BOOL fwHealthGetCliCommand( PTR_CLI_SESSION_INFO PtrSessionInfo, PU32 PtrIndex )
{
    BOOL commandReady;
    S32 userInput;

    userInput = fgetc( &PtrSessionInfo->OutFileHandle );
    if( (((*PtrIndex) == 0) && (userInput == CLI_KEY_BACKSPACE)) || (userInput == EOF) )
    {
        /*
         * Do not echo when a backspace is entered on an empty command line
         * or no input is available.
         */
        commandReady = FALSE;
    }
    else
    {
        /* Echo back any character that's received. */
        fputc( userInput, &PtrSessionInfo->OutFileHandle );
        if( userInput == CLI_KEY_CR )
        {
            /* After user presses enter, echo line feed to go to next line */
            fputc(CLI_KEY_LF, &PtrSessionInfo->OutFileHandle);

            /* A CR was entered so there's a command to parse. */
            commandReady = TRUE;
        }
        else if( (*PtrIndex) >= (CLI_MAX_CMD_LINE_LENGTH - 1) )
        {
            /* Clear the command if it's too long. */
            (*PtrIndex) = 0;
            memset(PtrSessionInfo->inputString, 0, CLI_MAX_CMD_LINE_LENGTH);
            fprintf(&PtrSessionInfo->OutFileHandle, "\r\n Command too long.\r\n");
            fprintf(&PtrSessionInfo->OutFileHandle, "dbg> ");
            commandReady = FALSE;
        }
        else
        {
            /* If input is Backspace, then clear last character read. */
            if( (userInput == CLI_KEY_BACKSPACE) && ((*PtrIndex) > 0) )
            {
                (*PtrIndex)--;
                PtrSessionInfo->inputString[(*PtrIndex)] = '\0';

                /* This will display the back space operation */
                fputc(CLI_SPACE, &PtrSessionInfo->OutFileHandle);
                fputc(CLI_BACKSPACE, &PtrSessionInfo->OutFileHandle);
            }
            else
            {
                /* Read user uput character into our buffer.*/
                PtrSessionInfo->inputString[(*PtrIndex)] = userInput;
                (*PtrIndex)++;
            }
            commandReady = FALSE;
        }
    }
    return( commandReady );
}


/**
 *
 * @Name:   fwHealthUpdateLeds()
 *
 * @Description: This function will handle blinking the LED(s) within the fault
 *             monitor. It needs to run in parallel with the CLI processing, so
 *             it's implemented via a state machine.
 *
 * @param FaultCode - The fault code that needs displayed on the LED(s).
 *
 *****************************************************************************/
static void fwHealthUpdateLeds( U32 FaultCode )
{
    U32 value;

    /*
     * The LED update sequence needs to be performed at least once every
     * microsecond. A simple SW counter is used then used to time the LED
     * blink sequences.
     */
    haliDelayUSec( 1 );

    /* The state machine does the following with the heartbeat LED:
     *   A) 2 seconds of 5Hz blinking
     *   B) 2 second of LED off
     *   C) Displaying short/long pulses to represent low/high bits
     *      of the FaultCode, starting with the least significant
     *   [Repeats entire sequence]
     */
    switch( sFaultLedState.blinkState )
    {
        case FAULT_LED_FAST_BLINK_ON_SEQUENCE:
            haliHeartbeatTurnLEDOn();
            if( sFaultLedState.timerValue++ >= 100000 )    /* 0.1 Seconds */
            {
                sFaultLedState.timerValue = 0;
                sFaultLedState.blinkState = FAULT_LED_FAST_BLINK_OFF_SEQUENCE;
            }
            break;

        case FAULT_LED_FAST_BLINK_OFF_SEQUENCE:
            haliHeartbeatTurnLEDOff();
            if( sFaultLedState.timerValue++ >= 100000 )    /* 0.1 Seconds */
            {
                sFaultLedState.timerValue = 0;
                sFaultLedState.iteration++;
                if( sFaultLedState.iteration < FAULT_LED_NUMBER_OF_FAST_BLINKS )
                {
                    sFaultLedState.blinkState = FAULT_LED_FAST_BLINK_ON_SEQUENCE;
                }
                else
                {
                    sFaultLedState.blinkState = FAULT_LED_PAUSE_BEFORE_ERROR_CODE;
                }
            }
            break;

        case FAULT_LED_PAUSE_BEFORE_ERROR_CODE:
            haliHeartbeatTurnLEDOff();
            if( sFaultLedState.timerValue++ >= 2000000 )   /* 2.0 Seconds */
            {
                sFaultLedState.timerValue = 0;
                sFaultLedState.blinkState = FAULT_LED_PAUSE_BEFORE_ERROR_BIT;
                sFaultLedState.iteration = 0;
            }
            break;

        case FAULT_LED_PAUSE_BEFORE_ERROR_BIT:
            haliHeartbeatTurnLEDOn();
            if( sFaultLedState.timerValue++ >= 250000 )    /* .25 Seconds */
            {
                sFaultLedState.timerValue = 0;
                /* Get the bit to output based on the iteration. */
                value = (((U16)FaultCode) >> (15 - sFaultLedState.iteration)) & 0x1;
                if( value )
                {
                    sFaultLedState.timerValue = 0;
                    sFaultLedState.blinkState = FAULT_LED_OUTPUT_SET_ERROR_BIT;
                }
                else
                {
                    sFaultLedState.blinkState = FAULT_LED_OUTPUT_CLEAR_ERROR_BIT;
                }
                sFaultLedState.iteration++;
            }
            break;


        case FAULT_LED_OUTPUT_SET_ERROR_BIT:
            haliHeartbeatTurnLEDOn();
            if( sFaultLedState.timerValue++ >= 500000 )    /* .50  Seconds */
            {
                sFaultLedState.timerValue = 0;
                sFaultLedState.blinkState = FAULT_LED_PAUSE_AFTER_ERROR_BIT;
            }
            break;

        case FAULT_LED_OUTPUT_CLEAR_ERROR_BIT:
            sFaultLedState.timerValue = 0;
            sFaultLedState.blinkState = FAULT_LED_PAUSE_AFTER_ERROR_BIT;
            break;

        case FAULT_LED_PAUSE_AFTER_ERROR_BIT:
            haliHeartbeatTurnLEDOff();
            if( sFaultLedState.timerValue++ >= 2500000 )    /* 2.5 Sec */
            {
                sFaultLedState.timerValue = 0;
                if( sFaultLedState.iteration > 15 )
                {
                    /* The error code output is done, go to fast blinking. */
                    sFaultLedState.blinkState = FAULT_LED_FAST_BLINK_ON_SEQUENCE;
                    sFaultLedState.iteration = 0;
                }
                else
                {
                    /* The error code is not done, do the next bit. */
                    sFaultLedState.blinkState = FAULT_LED_PAUSE_BEFORE_ERROR_BIT;
                }
            }
            break;

        default:
            /*
             * There's an error in the state, start over.
             */
            sFaultLedState.blinkState = FAULT_LED_FAST_BLINK_ON_SEQUENCE;
            sFaultLedState.timerValue = 0;
            sFaultLedState.iteration = 0;
            break;
    }
}
#endif


/**
 *
 * @Name:   fwTraceBufferDistanceCalc()
 *
 * @Description: This function is a worker that finds the distance between
 *               the two trace buffer pointers, typically the head and tail
 *               pointers. The distance is measured in DWORDs. Both PtrFrom
 *               and PtrTo must fall between gFwFaultVars.PtrTraceRegionBase
 *               and gFwFaultVars.PtrTraceRegionEnd, inclusive.
 *
 * @param PtrFrom - The pointer to measure from (e.g., tail pointer)
 * @param PtrTo - To pointer to measure to (e.g., head pointer)
 *
 * @return  The number of DWORDs between PtrFrom and PtrTo.
 *
 * @note Interrupts must be disabled prior to calling this function.
 *
 *****************************************************************************/
U32 fwTraceBufferDistanceCalc( PU32 PtrFrom, PU32 PtrTo )
{
    U32 totalDist = 0;
    U32 topDist;
    U32 bottomDist;

    /* If the pointers don't wrap around, this is a simple calculation */
    if( PtrTo >= PtrFrom )
    {
        totalDist = PtrTo - PtrFrom;
    }
    /* Else PtrTo has wrapped around */
    else
    {
        bottomDist = PtrTo - gFwFaultVars.PtrTraceRegionBase;
        topDist = gFwFaultVars.PtrTraceRegionEnd - PtrFrom;
        totalDist = topDist + bottomDist;
    }
    return totalDist;
} // end traceBufferDistanceCalc


/**
 *
 * @Name:   fwTraceAdvanceOneEntry()
 *
 * @Description: This function is a worker that advances a pointer by one
 *               entry in the trace queue. If called as part of the trace
 *               buffer management, the entry advanced over may be optionally
 *               cleared using the corresponding parameter.
 *
 * @param PPtrToAdvance - A pointer to a trace entry that is to be
 *                        advanced by one trace entry. See note for details
 *                        on behavior when &gFwFaultVars.PtrTraceHead is provided.
 *
 * @return U32 Number of DWords advanced.
 *
 * @note  This routine is destructive when &gFwFaultVars.PtrTraceHead is provided
 *        as the parameter: TraceEntryCount will be decremented for each
 *        non-blank, non-timestamp entry advanced over and the area over which the
 *        pointer is advanced will be cleared. This occurs in case there are
 *        leftover DWords after the new entry is added so they won't appear to be
 *        false data.
 *        When any other pointer is provided (even if it otherwise points at the
 *        same memory location), the buffer's contents, flags, and entry
 *        count remain unchanged.
 *        Interrupts must be disabled prior to calling this function.
 *
 *****************************************************************************/
U32 fwTraceAdvanceOneEntry( PU32 *PPtrToAdvance )
{
    PTR_HALI_TRACE_ENTRY_0 ptrTraceEntry;
    U32 dwordsToAdvance = 0;
    U32 retDwordsAdvanced = 0;
    HALI_TRACE_CAPTURE traceCaptureState;
    BOOL eraseEntry = (PPtrToAdvance == &gFwFaultVars.PtrTraceHead);

    /* If buffer is full then it can't advance, so return a zero value.
     * BufferFull == TRUE can only happen in nowrap mode.
     */
    if( haliTraceGetBufferFull() == FALSE  ||  eraseEntry == FALSE )
    {
        ptrTraceEntry = (PTR_HALI_TRACE_ENTRY_0)*PPtrToAdvance;

        /* Check the pointer to make sure everything is safe. */
        if( ptrTraceEntry->Header.u.Bytes.NumArguments >
            HALI_TRACE_MAX_PARAMETERS_PER_ENTRY )
        {
            /* This should never happen, but if it does, move the pointer by 5
             * DWORDs and go on.
             */
            haliAssert(FALSE, FAULT_CODE_BUG);
            ptrTraceEntry->Header.u.Bytes.NumArguments =
                HALI_TRACE_MAX_PARAMETERS_PER_ENTRY;
        }

        traceCaptureState = haliTraceGetCaptureState();
        dwordsToAdvance = ptrTraceEntry->Header.u.Bytes.NumArguments + 1;
        if( ( eraseEntry == TRUE ) &&
            ( ptrTraceEntry->Header.u.Dword != 0 ) &&
            ( ptrTraceEntry->Header.u.Bytes.Subsystem != HALI_PRINT_SUBSYS_TSTAMP ) )
        {
            gFwFaultVars.TraceEntryCount--;
        }
        while( dwordsToAdvance )
        {
            if( eraseEntry == TRUE )
            {
                /* Clear the value at this location */
                **PPtrToAdvance = 0;
            }
            /* Advance the pointer */
            (*PPtrToAdvance)++;
            /* Keep track of dwords advanced */
            retDwordsAdvanced++;

            /* Check if at end of buffer. */
            if( *PPtrToAdvance >= gFwFaultVars.PtrTraceRegionEnd )
            {
                /* Wrap pointer to start of buffer */
                *PPtrToAdvance = gFwFaultVars.PtrTraceRegionBase;

                /* If NoWrap mode */
                if( eraseEntry == TRUE  && !haliTraceIsWrapMacro( traceCaptureState ) )
                {
                    /* Set Buffer Full Flag. This will stop tracing. */
                    haliTraceSetBufferFull( TRUE );
                    /* Change trace state to pause. Keep mode the same at nowrap. */
                    haliTraceSetCaptureState( HALI_TRACE_CAPTURE_NOWRAP_PAUSE );
                }
            }
            dwordsToAdvance--;
        }
    }

    return( retDwordsAdvanced );
} // end traceAdvanceOneEntry


/**
 *
 * @Name:   fwTraceStringArrayCopy()
 *
 * @Description: This function is a worker that copies the contents of a
 *               debug string array to a memory location.  It copies each
 *               string separated by a NULL character.
 *
 * @param Subsystem - Subsystem ID.
 * @param MaxIndex - Index of the last string in PtrStringArray
 * @param PtrDest - A pointer to the destination memory
 * @param DestSize - The maximum available memory in PtrDest
 * @param PtrOffsetRemaining - Pointer to offset after which
 *        actual copy data starts.
 *
 * @return Number of bytes actually copied for given offset
 *
 *****************************************************************************/
U32 fwTraceStringArrayCopy( U8 Subsystem, U16 MaxIndex,
                            PU8 PtrDest, U32 DestSize, PU32 PtrOffsetRemaining )
{
    U32 index;
    U32 size = 0;
    char *ptrWalker;
    U32 offsetRemaining = *PtrOffsetRemaining;

    /* The search is bounded by <= NumEntries because the value that is passed
     * in is the max index, not the number of entries.
     */
    for( index = 0;
         index <= MaxIndex && size < DestSize;
         index++ )
    {
        ptrWalker = fwTraceGetString( Subsystem, index );

        if( ptrWalker != NULL )
        {
            /* Copy the string to the destination, and make it safe by limiting
             * the copy to the memory remaining.
             */
            if( offsetRemaining < ( strlen(ptrWalker) + sizeof(char) ) )
            {
                if( offsetRemaining < strlen(ptrWalker) )
                {
                    U32 numBytes;
                    /* Determine number of bytes to transfer in a safe manner */
                    if( strlen(ptrWalker) <= (DestSize - size) )
                    {
                        numBytes = ( strlen(ptrWalker) - offsetRemaining );
                    }
                    else
                    {
                        numBytes = MIN(( DestSize - size ),( strlen(ptrWalker) - offsetRemaining ) );
                    }
                    strncpy((char *)(PtrDest + size), ptrWalker + offsetRemaining, numBytes);
                    size += numBytes;
                }
                if( ( DestSize - size ) >= sizeof(char) )
                {
                    /* Add the NULL to the end of this string. */
                    PtrDest[size] = '\0';
                    size += sizeof(char);
                }
                offsetRemaining = 0;
            }
            else
            {
                offsetRemaining -= ( strlen(ptrWalker) + sizeof(char) );
            }
        }
    }
    *PtrOffsetRemaining = offsetRemaining;

    return size;
} // end traceStringArrayCopy


/**
 * @Name:   fwTraceGetDiagBufferSize()
 *
 * @Description: Calculates the size of the Diag buffer required in bytes.
 *
 * @param None
 *
 * @return U32 Size of the Diag Buffer required in bytes
 *
 *****************************************************************************/
U32 fwTraceGetDiagBufferSize( void )
{
    U32       subsystem;
    U32       stringSize, maxIndex;
    U32       traceBufferSize;
    U32       totalSize    = 0;
    const U32 SYS_ID_SIZE  = 4;
    const U32 HEADERS_SIZE = sizeof(DIAG_BUFFER_START) +
                               sizeof(DIAG_HEADER_TRACE);

    /* Size required for the trace strings*/
    for( subsystem = 0; subsystem < HALI_PRINT_SUBSYS_MAX; subsystem++ )
    {
        maxIndex = gFwTraceSubsystemMaxIndexArray[subsystem];
        stringSize = SYS_ID_SIZE + fwTraceArraySize(subsystem, maxIndex);
        totalSize += stringSize;
    }

    if( MOD_BY_4(totalSize) > 0 )
    {
        totalSize += 4 - MOD_BY_4(totalSize);
    }

    /* Size required for the headers */
    totalSize += HEADERS_SIZE;

    /* Size required for the tracebuffer */
    traceBufferSize = fwTraceBufferSizeGet();
    if( (traceBufferSize % DIAG_BUFFER_SEGMENT_SIZE) > 0 )
    {
        traceBufferSize += (DIAG_BUFFER_SEGMENT_SIZE -
                            (traceBufferSize % DIAG_BUFFER_SEGMENT_SIZE));
    }

    totalSize += traceBufferSize;

    return totalSize;
}


/**
 *
 * @Name:   fwTraceStringCopyAll()
 *
 * @Description: Copies all debug strings to a memory location in a manner
 *               compliant with the MPI diagnostic buffer layout. Each
 *               subsystem's block of strings are identified with a 4-char
 *               code preceding it.
 *
 * @param PtrDest - A pointer to the destination memory
 * @param DestSize - The maximum available memory in PtrDest
 *
 * @return U32 Number of bytes actually copied
 *
 *****************************************************************************/
U32 fwTraceStringCopyAll( PU8 PtrDest, U32 DestSize )
{
    const U32 SYS_ID_SIZE = 4;
    U32 remainingSize = DestSize;
    U32 subsystem;
    PU8 ptrCurrentPosition = PtrDest;

    if ( PtrDest != NULL )
    {
        for( subsystem = 0; subsystem < HALI_PRINT_SUBSYS_MAX; subsystem++ )
        {
            /* Add subsystem header */
            if( remainingSize >= SYS_ID_SIZE )
            {
                U32 addedSize;
                U32 zero = 0;

                /* Add 4-character subsystem identifier */
                switch( subsystem )
                {
                    case HALI_PRINT_SUBSYS_HALI:
                        sprintf((char*)ptrCurrentPosition, "\"HAL");
                        break;
                    case HALI_PRINT_SUBSYS_FW_CORE:
                        sprintf((char*)ptrCurrentPosition, "\" FW");
                        break;
                    case HALI_PRINT_SUBSYS_SES:
                        sprintf((char*)ptrCurrentPosition, "\"SES");
                        break;
                    case HALI_PRINT_SUBSYS_PMG:
                        sprintf((char*)ptrCurrentPosition, "\"PMG");
                        break;
                    case HALI_PRINT_SUBSYS_OEM:
                        sprintf((char*)ptrCurrentPosition, "\"OEM");
                        break;
                    case HALI_PRINT_SUBSYS_TSTAMP:
                        sprintf((char*)ptrCurrentPosition, "\"TIM");
                        break;
                    case HALI_PRINT_SUBSYS_BPL:
                        sprintf((char*)ptrCurrentPosition, "\"BPL");
                        break;
                    case HALI_PRINT_SUBSYS_PDI:
                        sprintf((char*)ptrCurrentPosition, "\"PDI");
                        break;
                    case HALI_PRINT_SUBSYS_OOB:
                        sprintf((char*)ptrCurrentPosition, "\"OOB");
                        break;
                    case HALI_PRINT_SUBSYS_OOBSHIM:
                        sprintf((char*)ptrCurrentPosition, "\"OSM");
                        break;
                    case HALI_PRINT_SUBSYS_SPI:
                        sprintf((char*)ptrCurrentPosition, "\"SPI");
                        break;
                    case HALI_PRINT_SUBSYS_SECURITY:
                        sprintf((char*)ptrCurrentPosition, "\"SEC");
                        break;
                    case HALI_PRINT_SUBSYS_SMM:
                        sprintf((char*)ptrCurrentPosition, "\"SMM");
                        break;

                    default:
                        sprintf((char*)ptrCurrentPosition, "\"???");
                }
                remainingSize -= SYS_ID_SIZE;
                ptrCurrentPosition += SYS_ID_SIZE;

                /* Add the strings for this subsystem */
                addedSize = fwTraceStringArrayCopy( subsystem,
                                                    gFwTraceSubsystemMaxIndexArray[subsystem],
                                                    ptrCurrentPosition,
                                                    remainingSize,
                                                    &zero );
                remainingSize -= addedSize;
                ptrCurrentPosition += addedSize;
            }
        }
    }
    return (DestSize - remainingSize);
} // end traceStringCopyAll


/**
 *
 * @Name:   fwTraceDmaStringTable()
 *
 * @Description: Copies all debug strings to given host memory location in a
 *               manner compliant with the MPI diagnostic buffer layout. Each
 *               subsystem's block of strings are identified with a 4-char
 *               code preceding it.
 *
 * @param IocNum - MPT Host number (0 - HALI_MAX_IOC)
 * @param HostBuffAddr - Host diagnostic buffer address to copy string table
 * @param HostBuffSz - Host diagnostic buffer size in bytes to copy string table
 *
 * @return U32 Length of the Debug String table
 *
 *****************************************************************************/
U32 fwTraceDmaStringTable( U8 IocNum,
                           U64 HostBuffAddr,
                           U32 HostBuffSz )
{
    const U32   SYS_ID_SIZE = 4;
    U32         remainingSize;
    U32         subsystem;
    PU8         ptrCurrentPosition;
    PU8         ptrStrBuff;
    U32         strBuffSz = 1 * 1024;
    U64         adjustedAddr = HostBuffAddr;
    U32         strTblSz = 0;

    /* Allocate local buffer to copy the strings */
    ptrStrBuff = haliMalloc(HALI_MEMORY_ID_IMEM, strBuffSz);
    if ( ptrStrBuff == NULL )
    {
        /* Reduce the memory requirement to 128 bytes */
        strBuffSz = 128;
        ptrStrBuff = haliMalloc(HALI_MEMORY_ID_IMEM, strBuffSz);
        if ( ptrStrBuff == NULL )
        {
            /* Looks like memory leak issue. We can't handle this error */
            fwFault(FAULT_CODE_BUG);
        }
    }
    remainingSize = strBuffSz;
    ptrCurrentPosition = ptrStrBuff;

    /* Copy the strings */
    for ( subsystem = 0; subsystem < HALI_PRINT_SUBSYS_MAX; subsystem++ )
    {
        U32 addedSize;
        U32 cpyFrmOffset = 0;
        U32 temp;
        U32 bytesToCopy = 0;

        /* Add 4-character subsystem identifier */
        switch( subsystem )
        {
            case HALI_PRINT_SUBSYS_HALI:
                sprintf((char*)ptrCurrentPosition, "\"HAL");
                break;
            case HALI_PRINT_SUBSYS_FW_CORE:
                sprintf((char*)ptrCurrentPosition, "\" FW");
                break;
            case HALI_PRINT_SUBSYS_SES:
                sprintf((char*)ptrCurrentPosition, "\"SES");
                break;
            case HALI_PRINT_SUBSYS_PMG:
                sprintf((char*)ptrCurrentPosition, "\"PMG");
                break;
            case HALI_PRINT_SUBSYS_OEM:
                sprintf((char*)ptrCurrentPosition, "\"OEM");
                break;
            case HALI_PRINT_SUBSYS_TSTAMP:
                sprintf((char*)ptrCurrentPosition, "\"TIM");
                break;
            case HALI_PRINT_SUBSYS_BPL:
                sprintf((char*)ptrCurrentPosition, "\"BPL");
                break;
            case HALI_PRINT_SUBSYS_PDI:
                sprintf((char*)ptrCurrentPosition, "\"PDI");
                break;
            case HALI_PRINT_SUBSYS_OOB:
                sprintf((char*)ptrCurrentPosition, "\"OOB");
                break;
            case HALI_PRINT_SUBSYS_OOBSHIM:
                sprintf((char*)ptrCurrentPosition, "\"OSM");
                break;
            case HALI_PRINT_SUBSYS_SPI:
                sprintf((char*)ptrCurrentPosition, "\"SPI");
                break;
            case HALI_PRINT_SUBSYS_SECURITY:
                sprintf((char*)ptrCurrentPosition, "\"SEC");
                break;
            case HALI_PRINT_SUBSYS_SMM:
                sprintf((char*)ptrCurrentPosition, "\"SMM");
                break;
            default:
                sprintf((char*)ptrCurrentPosition, "\"???");
        }
        remainingSize -= SYS_ID_SIZE;
        ptrCurrentPosition += SYS_ID_SIZE;
        bytesToCopy += SYS_ID_SIZE;

        /* Transfer the strings for this subsystem by using the small buffer */
        do
        {
            temp = cpyFrmOffset;
            addedSize = fwTraceStringArrayCopy( subsystem,
                                                gFwTraceSubsystemMaxIndexArray[subsystem],
                                                ptrCurrentPosition,
                                                remainingSize,
                                                &temp );
            remainingSize -= addedSize;
            ptrCurrentPosition += addedSize;
            bytesToCopy += addedSize;
            strTblSz += bytesToCopy;
            cpyFrmOffset += addedSize;

            /* Transfer the data to host */
            if ( HostBuffSz >= bytesToCopy )
            {
                haliPCIeSysDmaIocReq( IocNum,
                                      bytesToCopy,
                                      HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST,
                                      adjustedAddr,
                                      ptrStrBuff );
                HostBuffSz -= bytesToCopy;

                /* Adjust the host buffer address */
                adjustedAddr.Field.Low += bytesToCopy;
                if ( HostBuffAddr.Field.Low > adjustedAddr.Field.Low )
                {
                    /* We wrapped a U32 boundary */
                    adjustedAddr.Field.High++;
                }
            }

            /* Reset the trackers for the next iteration */
            if ( remainingSize != 0 )
            {
                /*
                 * Done reading all the strings for this sub system.
                 * Exit the while loop.
                 */
                addedSize = 0; // Set this to zero to break the loop
            }
            remainingSize = strBuffSz;
            ptrCurrentPosition = ptrStrBuff;
            bytesToCopy = 0;
        } while (addedSize != 0);
    }

    /* Release the allocated memory */
    haliFree(ptrStrBuff);

    return strTblSz;
}

/**
 *
 * @Name:   fwTraceBufferSizeGet()
 *
 * @Description: Gets the TRACE buffer size
 *
 * @return U32 Length of the Trace Buffer Size in bytes
 *
 *****************************************************************************/
U32 fwTraceBufferSizeGet( VOID )
{
    return (gFwFaultVars.PtrTraceRegionEnd - gFwFaultVars.PtrTraceRegionBase) * sizeof(U32);
}


/**
 *
 * @Name:   fwTraceCopyRemainingDiagBuffer()
 *
 * @Description: A wrapper function for fwTraceCopyToDiagBuffer() that inserts
 *               the start and end pointers needed to copy the remaining
 *               trace entries to a diagnostic buffer prior to releasing
 *               the buffer.
 *
 * @param[in] TotalSegments - Total number of buffer segments
 * @param[in] BufferAddr - Host diagnostic buffer address
 * @param[in] IocNum - MPT Host number (0 - HALI_MAX_IOC)
 * @param[in,out] PtrActiveSegment - Pointer to current segment number being populated
 * @param[in,out] PtrPositionInSegment - Pointer to current dword index within the
 *                                       segment
 * @param[in,out] PtrNumEntries - Number of entries in current segment
 *
 * @return U32 Number of bytes actually copied
 *
 *****************************************************************************/
U32 fwTraceCopyRemainingDiagBuffer( U32  TotalSegments,
                                    U64  BufferAddr,
                                    U32  IocNum,
                                    PU32 PtrActiveSegment,
                                    PU32 PtrPositionInSegment,
                                    PU32 PtrNumEntries )
{
    PU32 ptrStart, ptrEnd;
    HALI_OS_INTERRUPT_POSTURE oldPosture;

    /* Copy takes place from the point of last update to the trace tail
     * at the time of function call. The last update pointer is kept
     * within a buffer slice of the tail pointer to ensure the tail doesn't
     * wrap the last update pointer. */
    oldPosture = haliOsInterruptControl( HALI_OS_INTERRUPT_DISABLE );
    ptrStart = gFwFaultVars.PtrLastDiagBufferUpdate;
    ptrEnd = gFwFaultVars.PtrTraceTail;
    haliOsInterruptControl( oldPosture );

    return fwTraceCopyToDiagBuffer( ptrStart,
                                    ptrEnd,
                                    TotalSegments,
                                    BufferAddr,
                                    IocNum,
                                    PtrActiveSegment,
                                    PtrPositionInSegment,
                                    PtrNumEntries );
}


/**
 *
 * @Name:   fwTraceCopyToDiagBuffer()
 *
 * @Description: Copies all trace entries between PtrStart and PtrEnd to
 *               the diagnostic buffer provided. The start and end pointers
 *               must fall between gFwFaultVars.PtrTraceRegionBase and
 *               gFwFaultVars.PtrTraceRegionEnd, inclusive.
 *               Data is copied one entry at a time until the segment of
 *               the target diagnostic buffer cannot fit more entries,
 *               then the next segment is cleared and used.
 *
 * @param[in] PtrStart - Pointer to the starting position (i.e. the position of the
 *                       last diag buffer update)
 * @param[in] PtrEnd - Pointer to the ending position (i.e. the trace tail)
 * @param[in] TotalSegments - Total number of buffer segments
 * @param[in] BufferAddr - Host diagnostic buffer address
 * @param[in,out] PtrActiveSegment - Pointer to current segment number being populated
 * @param[in,out] PtrPositionInSegment - Pointer to current dword index within the
 *                                       segment
 * @param[in,out] PtrNumEntries - Number of entries in current segment
 *
 * @return U32 Number of bytes actually copied
 *
 *****************************************************************************/
U32 fwTraceCopyToDiagBuffer( PU32 PtrStart,
                             PU32 PtrEnd,
                             U32  TotalSegments,
                             U64  BufferAddr,
                             U32  IocNum,
                             PU32 PtrActiveSegment,
                             PU32 PtrPositionInSegment,
                             PU32 PtrNumEntries )
{
    volatile PTR_DIAG_BUFFER_SEGMENT ptrDiagSegment = NULL;
    U32 remainingDWordsInSegment, dwordsToCopy;
    U32 retBytesCopied = 0;

    /* Calculate DWords remaining in the target segment */
    remainingDWordsInSegment = BYTES_TO_DWORDS(sizeof(ptrDiagSegment[0].Data))
                               - *PtrPositionInSegment;
    /* Calculate number of DWords to copy, from the last point copied (PtrStart)
     * through the end of the most recent trace entry (PtrEnd) */
    if ( PtrEnd >= PtrStart )
    {
        dwordsToCopy = PtrEnd - PtrStart;
    }
    else
    {
        /* Data to copy wraps around the buffer. Interrupts are not disabled
         * while accessing the region boundary pointers because these values
         * are not expected to change. */
        dwordsToCopy = gFwFaultVars.PtrTraceRegionEnd - PtrStart +
                       PtrEnd - gFwFaultVars.PtrTraceRegionBase;
    }

    /* Iterate through segments until all pending entries have been copied over */
    while ( dwordsToCopy > 0 )
    {
        /* Find index of last entry that will fit in the remaining segment space */
        U32 numEntriesAdded = 0;
        PU32 ptrCopyToThisPoint = PtrStart;
        PU32 ptrLast = ptrCopyToThisPoint;
        /* Keep advancing one pending entry at a time until they no longer fit
         * in the current segment */
        U32 dwordsAdvanced = 0;
        while ( dwordsAdvanced < remainingDWordsInSegment  &&
                dwordsAdvanced < dwordsToCopy )
        {
            ptrLast = ptrCopyToThisPoint;
            dwordsAdvanced += fwTraceAdvanceOneEntry( &ptrCopyToThisPoint );
            numEntriesAdded++;
        }
        if ( dwordsAdvanced > remainingDWordsInSegment )
        {
            /* Back up by one entry to the point where everything still fits in
             * the current segment */
            ptrCopyToThisPoint = ptrLast;
            numEntriesAdded--;
        }

        if ( ptrCopyToThisPoint > PtrStart)
        {
            U32 dwordCount = ptrCopyToThisPoint - PtrStart;
            /* Copy remaining data in one fell swoop */
            U64 adjustedAddr = BufferAddr;
            U32 lastLow = adjustedAddr.Field.Low;
            /* Adjust to active segment */
            adjustedAddr.Field.Low += sizeof(DIAG_BUFFER_SEGMENT)*(*PtrActiveSegment);
            /* Adjust to position within data of active segment */
            adjustedAddr.Field.Low += DWORDS_TO_BYTES(*PtrPositionInSegment);
            if ( lastLow > adjustedAddr.Field.Low )
            {
                /* We wrapped a U32 boundary */
                adjustedAddr.Field.High++;
            }
            haliPCIeSysDmaIocReq( IocNum,
                                  DWORDS_TO_BYTES( dwordCount ),
                                  HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST,
                                  adjustedAddr,
                                  PtrStart );
            dwordsToCopy -= dwordCount;
            retBytesCopied += DWORDS_TO_BYTES( dwordCount );
            *PtrPositionInSegment += dwordCount;
        }
        else if ( numEntriesAdded > 0 )
        {
            /* Data to be copied wrap around the end of the buffer, so it must be
             * copied in two passes */
            U32 dwordCount = gFwFaultVars.PtrTraceRegionEnd - PtrStart;
            U64 adjustedAddr = BufferAddr;
            U32 lastLow = adjustedAddr.Field.Low;
            /* Adjust to active segment */
            adjustedAddr.Field.Low += sizeof(DIAG_BUFFER_SEGMENT)*(*PtrActiveSegment);
            /* Adjust to position within data of active segment */
            adjustedAddr.Field.Low += DWORDS_TO_BYTES(*PtrPositionInSegment);
            if ( lastLow > adjustedAddr.Field.Low )
            {
                /* We wrapped a U32 boundary */
                adjustedAddr.Field.High++;
            }
            haliPCIeSysDmaIocReq( IocNum,
                                  DWORDS_TO_BYTES( dwordCount ),
                                  HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST,
                                  adjustedAddr,
                                  PtrStart );
            dwordsToCopy -= dwordCount;
            retBytesCopied += DWORDS_TO_BYTES( dwordCount );
            *PtrPositionInSegment += dwordCount;

            dwordCount = ptrCopyToThisPoint - gFwFaultVars.PtrTraceRegionBase,
            adjustedAddr = BufferAddr;
            lastLow = adjustedAddr.Field.Low;
            /* Adjust to active segment */
            adjustedAddr.Field.Low += sizeof(DIAG_BUFFER_SEGMENT)*(*PtrActiveSegment);
            /* Adjust to position within data of active segment */
            adjustedAddr.Field.Low += DWORDS_TO_BYTES(*PtrPositionInSegment);
            if ( lastLow > adjustedAddr.Field.Low )
            {
                /* We wrapped a U32 boundary */
                adjustedAddr.Field.High++;
            }
            haliPCIeSysDmaIocReq( IocNum,
                                  DWORDS_TO_BYTES( dwordCount ),
                                  HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST,
                                  adjustedAddr,
                                  gFwFaultVars.PtrTraceRegionBase );
            dwordsToCopy -= dwordCount;
            retBytesCopied += DWORDS_TO_BYTES( dwordCount );
            *PtrPositionInSegment += dwordCount;
        }
        /* Update segment data with timestamp and number of recorded entries */
        PtrStart = ptrCopyToThisPoint;
        *PtrNumEntries += numEntriesAdded;
        {
            U64 sysTime = haliOsGetSystemClock();
            U64 adjustedAddr = BufferAddr;
            U32 lastLow = adjustedAddr.Field.Low;
            /* Adjust to active segment */
            adjustedAddr.Field.Low += sizeof(DIAG_BUFFER_SEGMENT) * (*PtrActiveSegment);
            /* Adjust to EntryCount */
            adjustedAddr.Field.Low += sizeof(ptrDiagSegment[0].Data);
            if ( lastLow > adjustedAddr.Field.Low )
            {
                /* We wrapped a U32 boundary */
                adjustedAddr.Field.High++;
            }
            haliPCIeSysDmaIocReq( IocNum,
                                  sizeof( ptrDiagSegment[0].EntryCount ),
                                  HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST,
                                  adjustedAddr,
                                  PtrNumEntries );
            /* Adjust to TimeStamp */
            adjustedAddr.Field.Low += sizeof(ptrDiagSegment[0].EntryCount);
            haliPCIeSysDmaIocReq( IocNum,
                                  sizeof( ptrDiagSegment[0].TimeStamp ),
                                  HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST,
                                  adjustedAddr,
                                  &sysTime );
        }

        if ( dwordsToCopy > 0 )
        {
            /* Segment is now full. Increment active segment, wrapping if necessary. */
            (*PtrActiveSegment)++;
            if ( *PtrActiveSegment >= TotalSegments )
            {
                *PtrActiveSegment = 0;
            }
            *PtrPositionInSegment = 0;
            *PtrNumEntries = 0;

            /* Prepare to zero out segment using several block writes */
            {
                U32 *ptrZeroBuff;
                U32 zeroBlockSz = 1024;
                U64 adjustedAddr = BufferAddr;
                U32 numBlocks;
                U32 lastLow = adjustedAddr.Field.Low;

                /* Allocate memory for zero block */
                ptrZeroBuff = haliMalloc(HALI_MEMORY_ID_IMEM, zeroBlockSz);
                if ( ptrZeroBuff == NULL )
                {
                    /* Reduce the memory requirement to 128 bytes */
                    zeroBlockSz = 128;
                    ptrZeroBuff = haliMalloc(HALI_MEMORY_ID_IMEM, zeroBlockSz);
                    if (ptrZeroBuff == NULL)
                    {
                        /* Looks like memory leak issue. We can't handle this error */
                        fwFault(FAULT_CODE_BUG);
                    }
                }
                memset(ptrZeroBuff, 0, zeroBlockSz);

                /* Adjust to active segment */
                adjustedAddr.Field.Low += sizeof(DIAG_BUFFER_SEGMENT)*(*PtrActiveSegment);
                if ( lastLow > adjustedAddr.Field.Low )
                {
                    /* We wrapped a U32 boundary */
                    adjustedAddr.Field.High++;
                }

                for (numBlocks=0; numBlocks < DIAG_BUFFER_SEGMENT_SIZE / zeroBlockSz; numBlocks++)
                {
                    haliPCIeSysDmaIocReq( IocNum,
                                          zeroBlockSz,
                                          HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST,
                                          adjustedAddr,
                                          ptrZeroBuff );
                    /* Adjust to next block */
                    lastLow = adjustedAddr.Field.Low;
                    adjustedAddr.Field.Low += zeroBlockSz;
                    if ( lastLow > adjustedAddr.Field.Low )
                    {
                        /* We wrapped a U32 boundary */
                        adjustedAddr.Field.High++;
                    }
                }

                /* Free the allocated memory */
                haliFree(ptrZeroBuff);
            }
            /* Update remaining DWords to show the entire segment is available */
            remainingDWordsInSegment = BYTES_TO_DWORDS(sizeof(ptrDiagSegment[0].Data));
        }
    }

    return retBytesCopied;
} // end traceCopyToDiagBuffer



/**
 *
 * @Name:   fwTraceCopyToDiagBufferTrigger()
 *
 * @Description: Triggers the TRACE_DIAGBUFF_EVENT_UPDATE event so that host
 *               diagnostic buffer thread performs the required operation.
 *               It's useful in the scenario where a new host diagnotic buffer
 *               is registered and the existing traces need to be copied.
 *
 *****************************************************************************/
VOID fwTraceCopyToDiagBufferTrigger( VOID )
{
    haliOsEventFlagsSet( gFwFaultVars.DiagBuffWaitEvent,
                         TRACE_DIAGBUFF_EVENT_UPDATE,
                         HALI_OS_ANY );
}



/**
 *
 * @Name:   fwTraceFillHeadersAndData()
 *
 * @Description: This function is a worker that copies a string header and a
 *               string array into the destination buffer.  There are 5
 *               string arrays, and this copies one of them.
 *
 * @param MaxIndex - Index of the last string in PtrStringArray
 * @param PtrBuffer - A pointer to the destination memory
 * @param Subsystem - The subsystem of the array being copied
 * @param PtrBytesRemaining - The maximum available memory in PtrBuffer,
 *                   which is updated as data is added to PtrBuffer
 * @param PtrOffsetRemaining - Pointer to offset after which
 *        actual copy data starts.
 *
 *****************************************************************************/
void fwTraceFillHeadersAndData( U16 MaxIndex,
                                PU8 *PtrBuffer, U8 Subsystem, PS32 PtrBytesRemaining,
                                PU32 PtrOffsetRemaining )
{
    HALI_TRACE_BUFFER_STRINGS_IMAGE stringsHeader;
    U32 bytesToCopy;
    U32 offsetRemaining = *PtrOffsetRemaining;
    /* Fill in the each string header */
    if( *PtrBytesRemaining > 0 )
    {
        /* Copy the header */
        stringsHeader.SubSystem = Subsystem;
        stringsHeader.Reserved00 = 0;
        /* Add one because this is the max index, there is a string at offset
         * 0 that is not counted, but is in the array.
         */
        stringsHeader.NumStrings = MaxIndex + 1;
        stringsHeader.StringLength = fwTraceArraySize(Subsystem, MaxIndex);
        stringsHeader.TraceMask = haliTraceGetTraceMask(Subsystem);
        stringsHeader.Reserved0C = 0;

        /* Copy the header */
        if( offsetRemaining < ( sizeof(stringsHeader) - sizeof(PU8) ))
        {
            bytesToCopy = MIN(*PtrBytesRemaining,
                          ( sizeof(stringsHeader) - sizeof(PU8) - offsetRemaining ));
            memcpy( *PtrBuffer, ((PU8)&stringsHeader + offsetRemaining ), bytesToCopy );
            *PtrBytesRemaining -= bytesToCopy;
            *PtrBuffer += bytesToCopy;
            offsetRemaining = 0;
        }
        else
        {
            offsetRemaining -=  ( sizeof(stringsHeader) - sizeof(PU8) );
        }
    }

    if( *PtrBytesRemaining > 0 )
    {
        U32 bytesCopied;
        /* Copy the strings */
        bytesToCopy = MIN( *PtrBytesRemaining,
                          fwTraceArraySize(Subsystem,
                                           MaxIndex));

        bytesCopied = fwTraceStringArrayCopy(Subsystem, MaxIndex,
                         *PtrBuffer, bytesToCopy, &offsetRemaining );
        *PtrBytesRemaining -= bytesCopied;
        *PtrBuffer += bytesCopied;
    }
    *PtrOffsetRemaining = offsetRemaining;
} // end traceFillHeadersAndData


/**
 *
 * @Name:   fwTraceCopyHeader()
 *
 * @Description: This function is a worker that copies the header data into
 *               the target buffer.  The data is the header and all of the
 *               string arrays, along with their headers.
 *
 * @param PtrBuffer - The buffer into which to copy the data
 * @param PtrOffsetRemaining - Pointer to offset after which
 *        actual copy data starts.
 * @param Size - The size of PtrBuffer
 *
 * @return The return is the number of bytes added to
 *        PtrBuffer.
 *
 *****************************************************************************/
U32 fwTraceCopyHeader( PU8 PtrBuffer, PU32 PtrOffsetRemaining, U32 Size )
{
    S32 bytesRemaining = Size;     /* The number of bytes remaining in PtrBuffer */
    PU8 ptrSrcBuffer;
    U32 bytesToCopy;
    HALI_TRACE_BUFFER_HEADER bufferHeader;
    U32 traceTotalSize, traceDataSize;
    U32 offsetRemaining = 0;

    U8 subSystem;

    if( PtrOffsetRemaining )
    {
        offsetRemaining = *PtrOffsetRemaining;
    }
    /* PtrBuffer is advanced as part of this, but the pointer itself was
     * passed by value, so it will not be a permanent change.
     */
    if( ( haliTraceGetBufferParameters(&traceTotalSize, FALSE ) == TRUE  ) &&
          ( haliTraceGetBufferParameters(&traceDataSize, TRUE ) == TRUE  ) )
    {
        if( offsetRemaining < sizeof( bufferHeader ) )
        {
            /* Fill out the buffer header. */
            memset(&bufferHeader, 0, sizeof(bufferHeader));
            bufferHeader.TraceVersion = HALI_TBH_TRACE_VERSION_0001;
            bufferHeader.TraceLength = traceTotalSize;
            bufferHeader.Flags.bits.StringsIncluded = 1;
            bufferHeader.TraceEmbStringsLength =
                    ( traceTotalSize - traceDataSize - sizeof( bufferHeader ) );
            ptrSrcBuffer = (PU8)&bufferHeader;
            bytesToCopy = MIN(bytesRemaining, ( sizeof(bufferHeader) - offsetRemaining ));
            memcpy(PtrBuffer, ptrSrcBuffer + offsetRemaining, bytesToCopy);
            bytesRemaining -= bytesToCopy;
            PtrBuffer += bytesToCopy;
            offsetRemaining = 0;
        }
        else
        {
            offsetRemaining -= sizeof( bufferHeader );
        }
        for( subSystem = 0 ;subSystem < HALI_PRINT_SUBSYS_MAX; subSystem++ )
        {
            fwTraceFillHeadersAndData( gFwTraceSubsystemMaxIndexArray[subSystem],
                                      &PtrBuffer,
                                       subSystem,
                                      &bytesRemaining,
                                      &offsetRemaining );
        }
    }
    /* If overall strings size is not zero alignment need to be
     * done.  */

    if( bytesRemaining % 4 )
    {
        /* We will come here when all
         * emebedded strings are copied and we want to move into
         * trace entries. we first pad the strings */
        U8 padBytes = bytesRemaining % 4 ;
        memset( PtrBuffer, 0, padBytes );
        bytesRemaining -= padBytes;
    }
    /* Align the size  */
    if( offsetRemaining % 4 )
    {
        /* We shall come here when offset is more than size of
         * embedded strings, in that case, apply the padding */
        offsetRemaining -= ( offsetRemaining % 4 ) ;
    }
    *PtrOffsetRemaining = offsetRemaining;

    return Size - bytesRemaining;
} // end traceCopyHeader


/**
 *
 * @Name:   fwTraceArraySize()
 *
 * @Description: This function is a worker that calculates the size of a two
 *               dimensional string array.  It counts the NULL characters as
 *               they must also be copied.
 *
 * @param Subsystem - Subsystem Id.
 * @param MaxIndex - Index of the last string in PtrStringArray
 *
 * @return  The return is the number of bytes in PtrStringArray.
 *
 *****************************************************************************/
U32 fwTraceArraySize( U8 Subsystem, U16 MaxIndex )
{
    U32 index;
    U32 size = 0;
    char *ptrWalker;

    /* The search is bounded by <= NumEntries because the value that is passed
     * in is the max index, not the number of entries.
     */
    for( index = 0; index <= MaxIndex; index++ )
    {
        ptrWalker = fwTraceGetString(Subsystem, index);
        /* Add one to the strlen to account for the NULL. */
        size += (strlen(ptrWalker) + 1);
    }
    return size;
} // end traceArraySize


/**
 *
 * @Name:   fwTracePrepareDatabase()
 *
 * @Description:    This API is used during trace initialization to gather
 *              the trace details of each subsystem. Currently
 *              it gathers individual max string count of all
 *              the trace subsystems.
 *
 * @retval  TRUE - successfully able to gather all the trace
 *          data details.
 * @retval  FALSE - Not able to gather all the trace data
 *          details.
 *
 *****************************************************************************/
BOOL fwTracePrepareDatabase(void)
{
    U8 subsystem;
    BOOL status = TRUE;

    for( subsystem = 0; subsystem < HALI_PRINT_SUBSYS_MAX; subsystem++ )
    {
        switch( subsystem )
        {
            case HALI_PRINT_SUBSYS_HALI:
                gFwTraceSubsystemMaxIndexArray[subsystem] = haliHealthGetMaxTraceStrings();
                break;
            case HALI_PRINT_SUBSYS_TSTAMP:
                gFwTraceSubsystemMaxIndexArray[subsystem] = haliHealthGetMaxTraceTimeStampStrings();
                break;
            case HALI_PRINT_SUBSYS_OEM:
                gFwTraceSubsystemMaxIndexArray[subsystem] = oemGetMaxTraceStrings();
                break;
            case HALI_PRINT_SUBSYS_SES:
#if ( ENABLE_SES )
                gFwTraceSubsystemMaxIndexArray[subsystem] = sesGetMaxTraceStrings();
#endif
                break;
            case HALI_PRINT_SUBSYS_BPL:
                gFwTraceSubsystemMaxIndexArray[subsystem] = bplaneiGetMaxTraceStrings();
                break;
            case HALI_PRINT_SUBSYS_PMG:
                gFwTraceSubsystemMaxIndexArray[subsystem] = pmgiGetMaxTraceStrings();
                break;
            case HALI_PRINT_SUBSYS_FW_CORE:
                gFwTraceSubsystemMaxIndexArray[subsystem] = fwTraceGetMaxStrings();
                break;
            case HALI_PRINT_SUBSYS_OOB:
#if ( ENABLE_MCTP )
                oobiPrintGetNumEntries( &gFwTraceSubsystemMaxIndexArray[subsystem] );
#endif
                break;

            case HALI_PRINT_SUBSYS_OOBSHIM:
#if ( ENABLE_MCTP )
                gFwTraceSubsystemMaxIndexArray[subsystem] = oobShimiGetMaxTraceStrings();
#endif
                break;

            case HALI_PRINT_SUBSYS_PDI:
#if ( ENABLE_PTRACE )
                gFwTraceSubsystemMaxIndexArray[subsystem] = pdiGetMaxTraceStrings();
#endif
                break;

            case HALI_PRINT_SUBSYS_SPI:
                gFwTraceSubsystemMaxIndexArray[subsystem] = haliGetSpi2MaxTraceStrings();
                break;

            case HALI_PRINT_SUBSYS_SECURITY:
                gFwTraceSubsystemMaxIndexArray[subsystem] = seciGetMaxTraceStrings();
                break;

            case HALI_PRINT_SUBSYS_SMM:
#if ( RAMDEBUG ) // For ramdebug, there is no SMM. Handle the traces accordingly
                gFwTraceSubsystemMaxIndexArray[subsystem] = 0;
#else
                gFwTraceSubsystemMaxIndexArray[subsystem] = shaliSmmFwMaxTraceStringCountGet();
#endif /* RAMDEBUG */
                break;

            default:
                status = FALSE;
        }
    }
    return status;
}


/**
 *
 * @Name:   fwTraceGetSubsystemString()
 *
 * @Description:  This function allows caller to get FW trace
 *             string for given string index.
 *
 * @param  StringIndex - trace string index.
 *
 * @return  char * - Pointer to trace string for given
 *          string index.
 *
 *****************************************************************************/
char * fwTraceGetSubsystemString( U16 StringIndex )
{
    char * fmtString = NULL;
    if( StringIndex <= FW_DBG_STR_MAX_INDEX )
    {
        fmtString = (char *)gFwTraceStrings[StringIndex];
    }
    return fmtString;
}


/**
 *
 * @Name:   fwTraceGetMaxStrings()
 *
 * @Description:  This function allows caller to know count of
 *             max FW trace strings.
 *
 * @return  U32 - Max number of FW trace strings.
 *
 *****************************************************************************/
U32 fwTraceGetMaxStrings( void )
{
    return FW_DBG_STR_MAX_INDEX;
}


/**
 *
 * @Name:   fwTraceGetString()
 *
 * @Description:  This function allows caller to get access to
 *                FW trace data details.
 *
 * @param  Subsystem - trace subsystem Id
 * @param  StringIndex - String index for given trace subsystem.
 *
 * @return  char * - pointer to trace string for given subsystem
 *          and string index.
 *
 *****************************************************************************/
char * fwTraceGetString( U8 Subsystem, U16 StringIndex )
{
    char * ptrFormatString = NULL;
    if( Subsystem < HALI_PRINT_SUBSYS_MAX )
    {
        switch( Subsystem )
        {
            case HALI_PRINT_SUBSYS_HALI:
                ptrFormatString = haliHealthGetTraceString(StringIndex);
                break;
            case HALI_PRINT_SUBSYS_TSTAMP:
                ptrFormatString = haliHealthGetTraceTimeStampString(StringIndex);
                break;
            case HALI_PRINT_SUBSYS_OEM:
                ptrFormatString = oemGetTraceString(StringIndex);
                break;
            case HALI_PRINT_SUBSYS_PMG:
                ptrFormatString = pmgiGetTraceString(StringIndex);
                break;
            case HALI_PRINT_SUBSYS_FW_CORE:
                ptrFormatString = fwTraceGetSubsystemString(StringIndex);
                break;
#if ( ENABLE_SES )
            case HALI_PRINT_SUBSYS_SES:
                ptrFormatString = sesGetTraceString(StringIndex);
                break;
#endif
            case HALI_PRINT_SUBSYS_BPL:
                ptrFormatString = bplaneiGetTraceString(StringIndex);
                /* Format string is set to NULL means backplane module
                 * is disabled,so set Dummy string i.e. "/n"
                 */
                if (ptrFormatString == NULL)
                {
                    ptrFormatString = (char *)sDummyTraceString;
                }

                break;
#if ( ENABLE_MCTP )
            case HALI_PRINT_SUBSYS_OOB:
                oobiPrintFmtGet( StringIndex, &ptrFormatString);

                break;

            case HALI_PRINT_SUBSYS_OOBSHIM:
                ptrFormatString = oobShimiGetTraceString(StringIndex);
                break;
#endif

#if ( ENABLE_PTRACE )
            case HALI_PRINT_SUBSYS_PDI:
                ptrFormatString = pdiGetTraceString(StringIndex);
                break;
#endif
            case HALI_PRINT_SUBSYS_SPI:
                ptrFormatString = haliGetSpi2TraceString(StringIndex);
                break;

            case HALI_PRINT_SUBSYS_SECURITY:
                ptrFormatString = seciGetTraceString(StringIndex);
                break;

            case HALI_PRINT_SUBSYS_SMM:
#if ( RAMDEBUG )    /* For ramdebug, there is no SMM. Handle the traces accordingly */
                ptrFormatString = (char *)sDummyTraceString;
#else
                ptrFormatString = shaliSmmFwDebugTraceStringGet(StringIndex);
#endif /* RAMDEBUG */
                break;

            default:
                /*
                 * The trace subsystem is designed to have atleast one string by
                 * default, it is the first string in the array and is always
                 * a newline.
                 */
                if( StringIndex == 0)
                {
                    ptrFormatString = (char *)sDummyTraceString;
                }
        }
    }
    return ptrFormatString;
}


/**
 * @Name: fwTraceDiagBufferThread()
 *
 * @Description: Monitors the trace entry buffer and periodically transfers
 *               the buffer contents to any active IOC diagnostic buffers,
 *               ensuring they stay updated.
 *
 * @param Context - The context provided when thread was created (unused)
 *
 *****************************************************************************/
void fwTraceDiagBufferThread( U32 Context )
{
    U32 origActiveBufferSlice, newActiveBufferSlice;
    U32 diagBuffCount, iocNum;
    U32 eventFlags;
    PU32 ptrOrigTail, ptrNewTail;
    BOOL updatePointers;
    BOOL found;
    U64 bufferAddr;
    PU32 ptrCpyStart;
    PU32 ptrCpyEnd;
    U32 activeSegment;
    U32 posInSegment;
    U32 totalSegments;
    U32 transferLength;
    U32 numEntries;
    HALI_OS_STATUS haliStatus;
    BOOL traceBufferWrapped = FALSE;

    /* Track which slice of the trace buffer is in use. This is compared
     * later to determine whether this slice of the buffer has filled
     * completely, which is the indication to copy the data over to the
     * diagnostic buffers. */
    ptrOrigTail = gFwFaultVars.PtrTraceRegionBase;
    origActiveBufferSlice = 0;

    while (1)
    {
        /* Wait for an event indicating a new trace, buffer clear, or
         * buffer wrapping condition */
        haliStatus =
            haliOsEventFlagsGet( gFwFaultVars.DiagBuffWaitEvent,
                                 TRACE_DIAGBUFF_EVENT_UPDATE  | TRACE_DIAGBUFF_EVENT_WRAPPED |
                                     TRACE_DIAGBUFF_EVENT_CLEAR,
                                 HALI_OS_ANY_CLEAR,
                                 &eventFlags,
                                 HALI_OS_WAIT_FOREVER);

        // The call cannot fail with a "wait forever" option. If it does, log a trace
        // and retry
        if ( haliStatus != HALI_OS_SUCCESS )
        {
            haliAssert(FALSE, FAULT_CODE_BUG);
            continue;
        }

        if( eventFlags & TRACE_DIAGBUFF_EVENT_CLEAR )
        {
            /* A trace clear has occurred.
             * Interrupts are not disabled for this because
             * the base address doesn't change. */
            ptrOrigTail = gFwFaultVars.PtrTraceRegionBase;
            origActiveBufferSlice = 0;
            traceBufferWrapped = FALSE;
        }

        /* Update local copy of tail pointer.
         * Interrupts are not disabled because a U32 read occurs in a single
         * instruction and is considered atomic on single-processor systems
         * for aligned reads.
         * TraceSliceSize is checked to ensure non-zero value during init. */
        ptrNewTail = gFwFaultVars.PtrTraceTail;
        newActiveBufferSlice = ((PU8)ptrNewTail - (PU8)gFwFaultVars.PtrTraceRegionBase)
                               / gFwFaultVars.TraceSliceSize;

        /* Pointers aren't updated except under certain conditions,
         * like if a buffer copy occurs */
        updatePointers = FALSE;

        if( ptrNewTail < ptrOrigTail )
        {
            /* This indicates that fw tracebuffer has wrapped atleast once */
            traceBufferWrapped = TRUE;
        }

        /* Determine number of active diagnostic buffers to
         * determine if any are active */
        diagBuffCount = 0;
        for (iocNum=0; iocNum < HALI_MAX_IOC; iocNum++)
        {
            found = mpiGetDiagBufferConfig( iocNum,
                                            MPI2_DIAG_BUF_TYPE_TRACE,
                                            &activeSegment,
                                            &posInSegment,
                                            &totalSegments,
                                            &transferLength,
                                            &numEntries,
                                            &bufferAddr
                                            );

            /*
             * New host diagnostic buffer found. Copy the traces, which is already
             * existing in internal buffer before this host diag buffer is
             * registered. Copy upto the point PtrLastDiagBufferUpdate as rest
             * of the entries will be copied by other part of this function.
             */
            if( found && numEntries == 0 )
            {
                if( traceBufferWrapped == TRUE )
                {
                    /* Copy the traces from PtrTraceHead to PtrLastDiagBufferUpdate */
                    ptrCpyStart = gFwFaultVars.PtrTraceHead;
                }
                else
                {
                    /* Copy the traces from PtrTraceRegionBase to PtrLastDiagBufferUpdate */
                    ptrCpyStart = gFwFaultVars.PtrTraceRegionBase;
                }
                ptrCpyEnd = gFwFaultVars.PtrLastDiagBufferUpdate;

                transferLength += fwTraceCopyToDiagBuffer(  ptrCpyStart,
                                                            ptrCpyEnd,
                                                            totalSegments,
                                                            bufferAddr,
                                                            iocNum,
                                                           &activeSegment,
                                                           &posInSegment,
                                                           &numEntries );

                /* Update the buffer with changes */
                mpiSetDiagBufferConfig( iocNum,
                                        MPI2_DIAG_BUF_TYPE_TRACE,
                                        activeSegment,
                                        transferLength,
                                        posInSegment,
                                        numEntries );
            }

            diagBuffCount += (found == TRUE);
        }

        if( diagBuffCount == 0 )
        {
            /* No diagnostic buffers are active. If a wrapped condition
             * occurred, it is disregarded because it didn't affect
             * anything. */
            updatePointers = TRUE;
        }
        else if( origActiveBufferSlice != newActiveBufferSlice  &&
                 !(eventFlags & TRACE_DIAGBUFF_EVENT_WRAPPED) )
        {
            /* If the active buffer slice has changed, this indicates the previous
             * buffer slice has filled completely. If so, we copy the entries to
             * the diagnostic buffers. This is similar to how ping-pong buffers
             * work, especially when there are only two slices. It allows batching
             * diag buffer updates together rather than continuous, tiny updates. */

            /* Perform diagnostic buffer updates for each registered IOC */
            for (iocNum=0; iocNum < HALI_MAX_IOC; iocNum++)
            {
                /* Determine whether this IOC has an active diag buffer */
                found = mpiGetDiagBufferConfig( iocNum,
                                                MPI2_DIAG_BUF_TYPE_TRACE,
                                                &activeSegment,
                                                &posInSegment,
                                                &totalSegments,
                                                &transferLength,
                                                &numEntries,
                                                &bufferAddr
                                                );
                if( found == TRUE )
                {
                    /* Found an active buffer. Update the buffer with the latest
                     * traces. */
                    transferLength += fwTraceCopyToDiagBuffer(  ptrOrigTail,
                                                                ptrNewTail,
                                                                totalSegments,
                                                                bufferAddr,
                                                                iocNum,
                                                               &activeSegment,
                                                               &posInSegment,
                                                               &numEntries );
                    /* Update the buffer with changes */
                    mpiSetDiagBufferConfig( iocNum,
                                            MPI2_DIAG_BUF_TYPE_TRACE,
                                            activeSegment,
                                            transferLength,
                                            posInSegment,
                                            numEntries );
                }
            }

            /* After all buffers have been copied, update the pointers */
            updatePointers = TRUE;
        }
        else if( ptrNewTail < ptrOrigTail ||
                 (eventFlags & TRACE_DIAGBUFF_EVENT_WRAPPED) )
        {
            /* If the active buffer slice seems unchanged, but the tail pointer
             * has moved backwards, this indicates that the tail pointer has
             * almost entirely wrapped around since it was last checked, resulting
             * in skipped trace entries. Pointers are updated to the current
             * trace position and a trace is added to make diagnostic buffers
             * aware. */

            FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_WARNING,
                            FW_TRACE_STR_TRACE_DATA_SKIPPED,
                            FW_TRACE_MASK_GENERAL);
            updatePointers = TRUE;
        }

        if( updatePointers == TRUE )
        {
            ptrOrigTail = ptrNewTail;
            origActiveBufferSlice = newActiveBufferSlice;
            /* Interrupts are not disabled because a U32 write occurs in a single
             * instruction and is considered atomic on single-processor systems
             * for aliged writes. */
            gFwFaultVars.PtrLastDiagBufferUpdate = ptrNewTail;
        }
    } /* end while(1) */
}
