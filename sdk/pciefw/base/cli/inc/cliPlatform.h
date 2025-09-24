/***************************************************************************
 *                                                                         *
 *  (c) 2009-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliPlatform.h
 *          Title:  Command Line Interface - Platform.
 *     Programmer:  Shameer Puthalan
 *  Creation Date:  June 15, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who    Description
 *  --------  ----   -------------------------------------------------------
 *  09/30/24  SH     DCSG01801701: Added command for setting link width and speed
 *  09/10/24  MG     DCSG01765244: Added function to setup performance monitoring
 *  09/03/24  RS     DCSG01773202: Added function for history buffer
 *  08/19/24  SH     DCSG01776599: Added function for setting and getting TagSBTimeout
 *  08/14/24  KS     DCSG01760111: Added function for diagnostic port link down condition
 *  08/12/24  MG     DCSG01758733: Updated return values for cliSwitchInstanceId
 *  08/12/24  PK     DCSG01749545: Added CreditsGet CLI command
 *  08/01/24  SYI    DCSG01770020: Revert DCSG01704664 coredump on error feature
 *  07/17/24  SB     DCSG01729168: Added function for displaying NP TLP round trip time
 *  07/16/24  RW     DCSG01743734: Added gCliCmdSetHealthCfg and gCliCmdGetHealthCfg
 *  07/10/24  MG     DCSG01756521: Added function for querying switch InstanceId
 *  06/24/24  HN     DCSG01704664: Added the function cliSetCoredumpOnError
 *  06/13/24  MG     DCSG01635973: Added function for displaying H2G and G2H tables
 *  06/07/24  AD     DCSG01729641: TCM registers are not applicable for A15 CPU
 *  05/16/24  SYI    DCSG01609958: Add debug CLI command for hot plug failure entry
 *  02/12/24  KB     DCSG01599723: Add prototype for debug CLI command to test
 *                                 PCIe capability access via SMAPI
 *  01/10/24  MG     DCSG01607821: Add gCliCmdSetEventNotification command for
 *                                 enabling/disabling event notificatons
 *  12/15/23  GH     DCSG01611385: Add cliCmdHistory for "history" command
 *  11/03/23  MG     DCSG01572600: Add prototype for idtrap
 *  08/07/23  SYI    DCSG01541472: CSET DCSG01532070: Add prototype for addrtrapex
 *  04/24/23  SYI    DCSG01465652: Remove ShowRouteTblCmd
 *  02/15/23  GH     DCSG01373140: Remove code for Ethernet support
 *  11/21/22  AD     DCSG01360670: Add prototype to show debug port configuration
 *  11/02/22  SYI    DCSG01352580: Add prototype for CLI addrtrap and choicedlut
 *  10/26/22  GH     DCSG01319783: Add cliDecodeFaultStatusRegister()
 *  07/22/22  AH     DCSG01192845: Add CLI commands to display the SPDM security info
 *                                 and slot status
 *  05/09/22  AD     DCSG01020828: Add CLI command to display the secure boot info
 *  05/04/22  SS     DCSG01191891: Add cli command to get minimum host diag
 *                                 buffer size required to get the trace
 *  02/10/22  SYI    DCSG01113340: CSET DCSG00969149: Add DLUT register dump to
 *                                 coredump and CLI. Add fabric route table dump in CLI
 *  02/02/22  GH     DCSG01113346: (CSET) Add CLI command to display trap registers
 *  05/10/21  LT     DCSG00951063: Expose VTMON CLI to support VTMON feature
 *  11/12/20  HS     DCSG00340971: Add gpiorundiag CLI command
 *  05/12/20  PS     DCSG00217195: Update Mfg Rev command name
 *  05/06/20  JY     DCSG00187187: Add gpiosetting CLI command to debug builds
 *  12/26/19  KF     PEXSW-1571: Modify Verbose param in cliDisplayIpCfg()
 *  11/18/19  PS     PEXSW-1370: Add CLI commands to access SPI devices
 *  09/18/19  KF     PEXSW-1424: add MacConfig cmd
 *  06/26/19  PU     PEXSW-538: Add prototype for cliVpdShow and cliVpdWrite
 *  01/12/19  KF     PEXSW-782: add cliFwRevisionInfoNoHdr for CLI startup
 *  12/12/18  KF     PEXSW-132: add gCliCmdeFuseAccess
 *  02/16/18  JM     SCGCQ01576886: Implemented cliEccInfo.
 *  11/02/17  SS     SCGCQ01049487: Added support for error counters
 *  11/15/17  BP     SCGCQ01233830: Added cliSerdesInfo()
 *  07/24/17  JM     SCGCQ01204606: Support new ADC hardware. Changed ADC Cli
 *                   command from adcread to adc. And have new ADC cmd syntax.
 *  06/21/17  DJG    SCGCQ01380016: Restored reset command support.
 *  05/10/17  DJG    SCGCQ01332193: Restored cli tcp/ip command support.
 *  04/14/17  JM     SCGCQ01204599: Change SGPIO Port naming to SGPIO
 *                   Initiator for clarity.
 *  12/05/16  SAN    SCGCQ01051222: Minor formatting changes for cleaner output
 *  08/27/15  JM     SCGCQ00903035: Add support for 4 SGPIO masters
 *  07/24/15  JTC    SCGCQ00894240: Added code for GPIO pin CLI commands
 *  02/24/15  KAM    Initial version for Tiger based on Cub
 *
 *
 * Description
 * ------------
 *  This header file contains Platform related CLI commands and function
 *  declarations.
 *
 *-----------------------------------------------------------------------------
 */
#if ( ENABLE_SES )
#include "sesApi.h"
#endif
#if !defined _CLI_PLATFORM_H
#define _CLI_PLATFORM_H

/** CLI Log display Level */
#define CLI_SHOWLOG_HEX "hex"
#define CLI_SHOWLOG_DEFAULT "default"
#define CLI_SHOWLOG_DETAIL "detail"

/** CLI Trace Capture options */
#define CLI_TRACE_CAPTURE_ARG_PAUSE      "pause"
#define CLI_TRACE_CAPTURE_ARG_RESTART    "restart"
#define CLI_TRACE_CAPTURE_ARG_RESUME     "resume"
#define CLI_TRACE_CAPTURE_ARG_WRAP       "wrap"
#define CLI_TRACE_CAPTURE_ARG_NOWRAP     "nowrap"
#define CLI_TRACE_CAPTURE_ARG_TRIG_REG   "reg"
#define CLI_TRACE_CAPTURE_ARG_TRIG_UNREG "unreg"

/** CLI Ecc info options */
#define CLI_ECCINFO_ARG_SEC              "sec"
#define CLI_ECCINFO_ARG_GETERRORS        "geterrors"
#define CLI_ECCINFO_ARG_CLEAR            "clear"

/* Convert bytes to MB */
#define CONVERT_BYTES_TO_MBYTES( Value )    ((Value) >> 20)
/* Convert bytes to KB */
#define CONVERT_BYTES_TO_KBYTES( Value )    ((Value) >> 10)

/*CLI Platform command list*/
extern const CLI_CMD_INFO gCliCmdMr8;
extern const CLI_CMD_INFO gCliCmdMr16;
extern const CLI_CMD_INFO gCliCmdMr32;
extern const CLI_CMD_INFO gCliCmdMw8;
extern const CLI_CMD_INFO gCliCmdMw16;
extern const CLI_CMD_INFO gCliCmdMw32;
extern const CLI_CMD_INFO gCliCmdThread;
extern const CLI_CMD_INFO gCliCmdVtmon;

extern const CLI_CMD_INFO gCliCmdRdcfg;
extern const CLI_CMD_INFO gCliCmdRev;
extern const CLI_CMD_INFO gCliCmdShowMfg;
extern const CLI_CMD_INFO gCliCmdPostStatus;
extern const CLI_CMD_INFO gCliCmdeFuseAccess;

extern const CLI_CMD_INFO gCliCmdReset;
extern const CLI_CMD_INFO gCliCmdRreg;
extern const CLI_CMD_INFO gCliCmdRegerase;
extern const CLI_CMD_INFO gCliCmdSgxInfo;
extern const CLI_CMD_INFO gCliCmdSgpioInfo;
extern const CLI_CMD_INFO gCliCmdEccInfo;
extern const CLI_CMD_INFO gCliCmdLog;
extern const CLI_CMD_INFO gCliCmdClearlogs;
extern const CLI_CMD_INFO gCliCmdShowlogs;
extern const CLI_CMD_INFO gCliCmdTrace;
extern const CLI_CMD_INFO gCliCmdShowtrace;
extern const CLI_CMD_INFO gCliCmdCleartrace;
extern const CLI_CMD_INFO gCliCmdTracesev;
extern const CLI_CMD_INFO gCliCmdSethealthcfg;
extern const CLI_CMD_INFO gCliCmdGethealthcfg;
extern const CLI_CMD_INFO gCliCmdTracemask;
extern const CLI_CMD_INFO gCliCmdTracetimestamp;
extern const CLI_CMD_INFO gCliCmdTracecapture;
/*ISTWI commands*/
extern const CLI_CMD_INFO gCliCmdIicr;
extern const CLI_CMD_INFO gCliCmdIicw;
extern const CLI_CMD_INFO gCliCmdIicwr;
/* memstat command */
extern const CLI_CMD_INFO gCliCmdMemstat;

extern const CLI_CMD_INFO gCliCmdDiagBufSize;

/* Flash Table Information CLI Command */
extern const CLI_CMD_INFO gCliCmdFlashtblinfo;

/* Date CLI Command */
extern const CLI_CMD_INFO gCliCmdDate;

#ifdef IRQ_PERFORMANCE_TRACKING
extern const CLI_CMD_INFO gCliCmdIsrPerf;
#endif /* IRQ_PERFORMANCE_TRACKING */

/* coredump CLI command */
extern const CLI_CMD_INFO gCliCmdCoreDump;

/* Get GPIO pin configuration CLI command */
extern const CLI_CMD_INFO gCliCmdGetGpioPin;

/* Set GPIO pin configuration CLI command */
extern const CLI_CMD_INFO gCliCmdSetGpioPin;

/* GPIO setting CLI command */
extern const CLI_CMD_INFO gCliCmdGpioSetting;

/* GPIO run diagnostic CLI command */
extern const CLI_CMD_INFO gCliCmdGpioRunDiag;

/* PSW status command */
extern const CLI_CMD_INFO gCliCmdSerdesInfo;

extern const CLI_CMD_INFO gCliCmdErrCntrs;

extern const CLI_CMD_INFO gCliCmdVpdShow;
extern const CLI_CMD_INFO gCliCmdVpdWrite;

extern const CLI_CMD_INFO gCliCmdSpiDeviceWrite;
extern const CLI_CMD_INFO gCliCmdSpiDeviceRead;
extern const CLI_CMD_INFO gCliCmdSpiDeviceErase;

extern const CLI_CMD_INFO gCliCmdDisplaytraps;

extern const CLI_CMD_INFO gCliCmdShowDlutTbl;

extern const CLI_CMD_INFO gCliCmdShowSecBootInfo;
extern const CLI_CMD_INFO gCliCmdShowDbgPortInfo;

extern const CLI_CMD_INFO gCliCmdShowSpdmSecInfo;
extern const CLI_CMD_INFO gCliCmdShowSlotStatus;

extern const CLI_CMD_INFO gCliCmdAddrTrap;
extern const CLI_CMD_INFO gCliCmdAddrTrapEx;
extern const CLI_CMD_INFO gCliCmdIdTrap;
extern const CLI_CMD_INFO gCliCmdChoiceDlut;

extern const CLI_CMD_INFO gCliCmdHistory;

extern const CLI_CMD_INFO gCliCmdSetEventNotification;

extern const CLI_CMD_INFO gCliPortPcieCapAccess;
extern const CLI_CMD_INFO gCliCmdHotPlugFailure;

extern const CLI_CMD_INFO gCliCmdDisplayGlobalBusTables;

extern const CLI_CMD_INFO gCliCmdSwitchInstanceId;

extern const CLI_CMD_INFO gCliCmdTlpRoundTrip;

extern const CLI_CMD_INFO gCliCmdDiagPortLinkDownCond;

extern const CLI_CMD_INFO gCliCmdCreditsGet;

extern const CLI_CMD_INFO gCliCmdHistoryBuffer;

extern const CLI_CMD_INFO gCliCmdGetSBTimeout;

extern const CLI_CMD_INFO gCliCmdSetSBTimeout;

extern const CLI_CMD_INFO gCliSetupPerfMonitoring;

extern const CLI_CMD_INFO gCliSetLinkSpeed;

extern const CLI_CMD_INFO gCliSetLinkWidth;

extern const CLI_CMD_INFO gCliCmdSetErrorInjection;

extern const CLI_CMD_INFO gCliCmdGetErrorInjection;

/*
 * This structure gives information about ARM registers and Co Processor registers.
 * R0 is not saved as argument is passed via R0.
 *
 * Note - This structure is specific to ARM 926 EJ-S and may not be applicable
 *        to other ARM processor core.
 */
typedef volatile struct  _CLI_ARM_REGISTERS
 {
    /* Ignoring registers R0 to R3 as they are used for argument passing, */
     U32 Register4;
     U32 Register5;
     U32 Register6;
     U32 Register7;
     U32 Register8;
     U32 Register9;
     U32 Register10;
     U32 Register11;
     U32 Register12;                /* IP register */
     U32 Register13;                /* Stack pointer */
     U32 Register14;                /* Link register */
     U32 Register15;                /* Program Counter */
     U32 StatusRegister;            /* Processor status register */
     U32 CPIDCodeReg;
     U32 CPCacheTypeReg;
     U32 CPTCMStatusReg;
     U32 CPControlReg;
     U32 Reserved1;                 /* reserved for future use */
     U32 Reserved2;                 /* reserved for future use */
     U32 CPDataFaultStatusReg;
     U32 CPInstructionFaultStatusReg;
     U32 CPFaultAddressReg;
     U32 CPIFaultAddressReg;
     U32 Reserved4;                 /* Reserved for future use */
     U32 Reserved5;                 /* Reserved for future use */
     U32 Reserved6;                 /* Reserved for future use */
     U32 Reserved7;                 /* Reserved for future use */
     U32 CPCycleCountReg;
     U32 CPProcessIDFCSEReg;
     U32 CPContextIDReg;

}CLI_ARM_REGISTERS, *PTR_CLI_ARM_REGISTERS;

/* struct holds OS handle and handle type information */
typedef struct _CLI_HANDLE_INFO
{
    /* OS Handle */
    HALI_OS_HANDLE Handle;
    /* Handle Type */
    HALI_OS_HANDLE_TYPE HandleType;

}CLI_HANDLE_INFO,*PTR_CLI_HANDLE_INFO;

/* defines for the CLI 'date' command */
typedef enum _CLI_DATE_ARG
{
    CLI_DATE_ARG_DEFAULT,
    CLI_DATE_ARG_SET,
    CLI_DATE_ARG_SEND,
    CLI_DATE_ARG_RECV,
    CLI_DATE_ARG_HELP
} CLI_DATE_ARG, *PTR_CLI_DATE_ARG;

#define CLI_DATE_TOKEN_SET   "set"
#define CLI_DATE_TOKEN_SEND  "send"
#define CLI_DATE_TOKEN_RECV  "recv"
#define CLI_DATE_TOKEN_HELP  "help"

#define CLI_DATE_YEAR_MIN 1970
#define CLI_DATE_YEAR_MAX 2100

#define CLI_DATE_MONTH_MIN 1
#define CLI_DATE_MONTH_MAX 12

#define CLI_DATE_DAY_MIN 1
#define CLI_DATE_DAY_MAX 31

#define CLI_DATE_HOUR_MIN 0
#define CLI_DATE_HOUR_MAX 23

#define CLI_DATE_MINUTES_MIN 0
#define CLI_DATE_MINUTES_MAX 59

#define CLI_DATE_SEC_MIN 0
#define CLI_DATE_SEC_MAX 59

/* The maximum number of retries to attempt to send
 * a SET/REPORT TIMESTAMP before giving up
 * (due to unit attention)
 */
#define MAX_NUM_TIMESTAMP_IO_RETRIES    (5)

/* Defines for the sgpioinfo command */
#define CLI_SGPIO_CFG0_CLKDIVIDE_MAX    (0x0005F5E0)    // Approx 32 HZ
#define CLI_SGPIO_CFG0_CLKDIVIDE_MIN    (0x0000007D)    // Approx 100 KHZ
#define CLI_MAX_BYTES_RCVD_DATA_BUFSIZE 32              // One byte per PCIE lane

/**
 *
 * @Name:   cliMemDump()
 *
 * @Description: This function displays formatted hexdump from address specified
 *               of length specified.
 *
 * @param  PtrSessionInfo - Pointer to the CLI session information structure.
 * @param  HdrType - Column width
 * @param  PtrMemAddress - Pointer to address location to display
 * @param  Len -  Number of units of HdrType to display
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
void cliMemDump( PTR_CLI_SESSION_INFO PtrSessionInfo,
                 HEADER_TYPE HdrType,
                 PU8 PtrMemAddress,
                 U32 Len );

/**
 * @Name:   cliReadMemory()
 *
 * @Description: This function will read memory from specified
 *             address in word, dword, and double dword format.
 *             Memory start address, number of element & data
 *             size are the command line input parameter to
 *             this function.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliReadMemory( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 * @Name:   cliWriteMemory()
 *
 * @Description: This function will write memory in byte, word,
 *               and double word format. Memory start address,
 *               data element size & data are the command line
 *               input parameter to this function.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliWriteMemory( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 * @Name:   cliThreadInfo()
 *
 * @Description: This function displays firmware thread
 *             information including threadId, thread name,
 *             priority, run time, state, preemption threshold,
 *             time slice, next ececuting thread & pointer to
 *             next thread handle.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliThreadInfo( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliReadCfgPages()
 *
 * @Description:    This function handles rdcfg CLI command. Reads the
 *                  config page from persistant region and displays the
 *                  contents on CLI screen
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliReadCfgPages( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliFwRevisionInfo()
 *
 * @Description: This function displays revision information for the different
 *               firmware images.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliFwRevisionInfo( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliFwRevisionInfoNoHdr()
 *
 * @Description: This function displays revision information for the different
 *               firmware images.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *        bCompact - compact format of output
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliFwRevisionInfoNoHdr( PTR_CLI_SESSION_INFO PtrSessionInfo, BOOL bCompact );


/**
 *
 * @Name:   cliResetSwitch()
 *
 * @Description:    This CLI API resets the PCIe switch.  This
 *                  is for debug and test usage only.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
  *****************************************************************************/
CLI_STATUS cliResetSwitch( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   clieFuseAccess()
 *
 * @Description:    Access eFuse Encryption Info. This
 *                  is for debug and test usage only.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
  *****************************************************************************/
CLI_STATUS clieFuseAccess( PTR_CLI_SESSION_INFO PtrSessionInfo );


  /**
 *
 * @Name:   cliPrintMfgRevision()
 *
 * @Description:    This CLI API prints the Mfg page information such as revision,product ID etc..
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                         structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
  CLI_STATUS cliPrintMfgRevision( PTR_CLI_SESSION_INFO PtrSessionInfo );

 /**
 *
 * @Name:   cliPrintPostInfo()
 *
 * @Description:    This CLI API prints the POST test results of Bobcat On-Chip
 *                  Devices
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
  CLI_STATUS cliPrintPostInfo( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliReadReg()
 *
 * @Description: This function reads Processor and Co-processor Registers .
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliReadReg(PTR_CLI_SESSION_INFO PtrSessionInfo);


/**
 *
 * @Name:   cliFlashRegionErase()
 *
 * @Description:    This CLI API erase region of flash. Region number is
 *                  provided by user as input parameter to flash region erase
 *                  API.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliFlashRegionErase( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliLogString()
 *
 * @Description:    This CLI API logs a string in the FW log.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliLogString( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliLogShow()
 *
 * @Description:    This CLI API displays the current FW logs
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliLogShow( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliLogClear()
 *
 * @Description:    This CLI API clears the current FW logs
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliLogClear( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliAddTrace()
 *
 * @Description:    This CLI API displays the current FW logs
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliAddTrace( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliShowTrace()
 *
 * @Description:    This CLI API displays the current trace buffer.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliShowTrace( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliClearTrace()
 *
 * @Description:    This CLI API clears the current trace
 *             buffer.
 *
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 **/
CLI_STATUS cliClearTrace( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliTraceSeverity()
 *
 * @Description:    This CLI API displays the current trace severity and allows
 *             it to be adjusted.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliTraceSeverity( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliSetHealthCfg()
 *
 * @Description:    This CLI API sets health config page options,
 *                  currently tracesev or a subsys tracemask. Can update
 *                  the runtime value, flash memory value, or both.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliSetHealthCfg( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliGetHealthCfg()
 *
 * @Description:    This CLI API retrieves a current runtime value
 *                  of the health config page, currently tracesev
 *                  or a subsystem trace mask.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliGetHealthCfg( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliTraceMask()
 *
 * @Description:    This command will allow the user to set the current trace
 *             mask.  It will optionally update the trace mask stored in the
 *             config health config page as well.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @note: This function has multiple returns.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliTraceMask( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliTraceTimestamp()
 *
 * @Description:    This command will allow the user to determine whether or
 *             each trace entry should be prefixed with a timestamp.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliTraceTimestamp( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliTraceCapture()
 *
 * @Description:    This command will allow the user to pause or restart the
 *                  trace capture.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliTraceCapture( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliReadIstwiMemory()
 *
 * @Description: This function reads data from the specified ISTWI slave device.
 *               The parameters to IIC/ISTWI write are as follows.
 *
 *               SlaveAddress - IIC/ISTWI Address.
 *               ChannelNum - IIC/ISTWI Channel [0 - 2].
 *               NumBytesToRead - Number to bytes to Read.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliReadIstwiMemory( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliWriteReadIstwiMemory()
 *
 * @Description: This function will do write followed by read
 *             operation on IIC slave device. The parameters to
 *             IIC/ISTWI write are as follows.
 *
 *             SlaveAddress - IIC/ISTWI Address.
 *             ChannelNum - IIC/ISTWI Channel [0 - 2].
 *             BytesToRead - Number to bytes to Read.
 *             WriteData - Write Data in Byte format.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliWriteReadIstwiMemory( PTR_CLI_SESSION_INFO PtrSessionInfo );



/**
 *
 * @Name:   cliWriteIstwiMemory()
 *
 * @Description: This function writes data to IIC slave
 *             device.The parameters to IIC/ISTWI write are as
 *             follows.
 *
 *             SlaveAddress - IIC/ISTWI Address [0xa0/0xa1].
 *             ChannelNum - IIC/ISTWI Channel [0 - 2].
 *             WriteData - Write Data Values in Byte format
 *                          only.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliWriteIstwiMemory( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   exitCliSession()
 *
 * @Description: This function Closes the telnet/SSH client
 *               session.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *               structure.
 *
 * @return result of command execution.
 *
 ******************************************************************************/
CLI_STATUS exitCliSession( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliDisplayMemoryStatistics()
 *
 * @Description:   memstat CLI command handler. This function prints the
 *                  current memory usage statistics on CLI screen.
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 ******************************************************************************/
CLI_STATUS cliDisplayMemoryStatistics( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliDisplayMemPoolUsageInfo()
 *
 * @Description: This function displays memory byte pool usage information of all the
 *               byte pools in the system
 *
 * @param PtrSessionInfo - Pointer to CLI session info struct
 *
 * @return result of command execution.
 *
 ******************************************************************************/
CLI_STATUS cliDisplayMemPoolUsageInfo( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliDisplayThreadStackInfo()
 *
 * @Description: This function displays the stack usage statistics all the threads
 *              in the system
 *
 *@param PtrSessionInfo - Pointer to CLI session info structure
 *
 * @return result of command execution.
 *
 ******************************************************************************/
CLI_STATUS cliDisplayThreadStackInfo( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliDisplayNetxPktPoolInfo()
 *
 * @Description: This function displays information on all the netx packets
 *              in the system
 *
 * @param PtrSessionInfo - Pointer to CLI session info struct
 *
 * @return result of command execution.
 *
 ******************************************************************************/
CLI_STATUS cliDisplayNetxPktPoolInfo( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliDisplayHandleMemUsageInfo()
 *
 * @Description: This function prints memory usage of all specified handles
 *
 * @param NumHandles - Number of handes in PtrHandleInfo array
 *
 * @param PtrHandleInfo Pointer to list of handles
 *
 * @param PtrSessionInfo Pointer to CLI session info struct
 *
 * @return result of command execution.
 *
 ******************************************************************************/
CLI_STATUS cliDisplayHandleMemUsageInfo( U32 NumHandles,
                                            PTR_CLI_HANDLE_INFO PtrHandleInfo,
                                            PTR_CLI_SESSION_INFO PtrSessionInfo );



/**
 * @Name:   cliEctEnableCmdHandler()
 *
 * @Description: This function performs ethernet compliance test.
 *               It takes pattern(dword), delay(ms) and packet size as command
 *               argumments.
 *               It configures the MAC driver so that raw data pattern can be
 *               send. It disables reception interrupts and only
 *               transmit interrupts are enabled.
 *               It displays "." character after a packet is sent and displays
 *               total number of packets trasmitted.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                         structure.
 *
 * @note
 *      By calling this we are disabling all TCP/IP functionality. It shall
 *      only be used for ethernet compliance testing.
 *
 * @return result of command execution.
 *
 ******************************************************************************/
CLI_STATUS cliEctEnableCmdHandler( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 * @Name:   cliEctDisableCmdHandler()
 *
 * @Description: This command handler will enable TCP/IP functionality.
 *               It calls HAL API to re-initialize transmit and receive
 *               Buffer Memory Descriptors and enable interrupts.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                         structure.
 *
 * @return result of command execution.
 *
 ******************************************************************************/
CLI_STATUS cliEctDisableCmdHandler( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliAdc()
 *
 * @Description:    This CLI function is for ADC related debug purpose. The CLI
 *                  function configures ADC and displays current reading if available.
 *                  The command is 'adc'. All parameters are in decimal format.
 *                  Syntax is as follows:
 *
 *                  adc  read    BlockNumber [ChannelNumber]
 *                            or
 *                  adc  config  BlockNumber   Ch0Mode Ch1Mode Ch2Mode Ch3Mode
 *                               Ch4Mode Ch5Mode Ch6Mode  Ch7Mode
 *
 *                  ChXMode: 0-Temp, 1-Voltage, 2-Channel not used
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliAdc( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliVtmon()
 *
 * @Description:    This CLI function is for VTMON related debug purpose.
 *                  All parameters are in decimal format.
 *                  Syntax is as follows:
 *
 *                  Dump VTMON sensor       vtmon  sensorDisplay
 *                  Read VTMON              vtmon  read  <register address of VTMON>
 *                  IRQ/ALARM Config        vtmon  alarmIrqConfig <0: High Trip; 1: Low Trip> <11 bits Trip point value>
 *                  Sensor Selection forIRQ/ALARM   vtmon  alarmIrqSel <bitmask to select Voltage/Temperature sensor>
 *
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval #CLI_STATUS_SUCCESS                 CLI command is executed successfully
 * @retval #CLI_STATUS_INVALID_PARAMETER       Input parameter is not valid
 * @retval #CLI_STATUS_INVALID_PARAM_NUM       Input parameter number is not correct
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliVtmon( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 * @Name: cliSgxInfo()
 *
 * @Description: This function shall print data for sgx devices.
 *              This data will be saved during initialization in
 *              a global variable for this command to access.
 *
 * @param PtrSessionInfo - Pointer to the CLI session input
 *                       paramters.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliSgxInfo( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:                  cliDisplayFlashTableInfo()
 *
 * @Description:           This Function Displays Flash Table Information such as
 *                         flash type, size, mode, sector map and region table
 *                         information.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 ******************************************************************************/
CLI_STATUS cliDisplayFlashTableInfo( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 * @Name: cliSgpioInfo()
 *
 * @Description: This function shall print data for led patterns, configuration
 *               settings, bit order select and SGPIO RX field information for
 *               SGPIO Initiators. This function is the main
 *               handler for 'sgpioinfo' CLI command.
 *
 * @param PtrSessionInfo - Pointer to the CLI session input parameters.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliSgpioInfo( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 * @Name: cliEccInfo()
 *
 * @Description: This function shall print a count of single bit errors for
 *               for each bank, prints current OCM ECC errors, and allows
 *               clearing the current OCM errors.
 *
 * @param PtrSessionInfo - Pointer to the CLI session input parameters.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliEccInfo( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliDate()
 *
 * @Description: This command allows the user to display or set the local
 *               expander system clock
 *
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliDate( PTR_CLI_SESSION_INFO PtrSessionInfo );


#ifdef IRQ_PERFORMANCE_TRACKING
/**
 *
 * @Name:   cliIsrPerfCmdHandler()
 *
 * @Description: This command prints the profiling data for all of the
 *               expander interrupt sources.  This includes the count of the
 *               number of times an ISR has executed as well as the max, min,
 *               and average times spent in the ISRs.  The user can also specify
 *               an optional 'reset' argument which will reset all the data.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliIsrPerfCmdHandler( PTR_CLI_SESSION_INFO PtrSessionInfo );
#endif /* IRQ_PERFORMANCE_TRACKING */

/**
 *
 * @Name:   cliCoreDump()
 *
 * @Description: This command checks for a valid saved coredump and if found
 *               outputs the decoded contents of the coredump image.  The
 *               'generate' parameter allows for the creation of a new coredump.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliCoreDump( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliGetGpioPin()
 *
 * @Description: This command is used to read the configuration of a GPIO pin
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliGetGpioPin( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliSetGpioPin()
 *
 * @Description: This command is used to change the configuration of a GPIO
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliSetGpioPin( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliGpioSetting()
 *
 * @Description: This command is used to read the setting of a GPIO or
 *             change setting.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliGpioSetting( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliGpioRunDiag()
 *
 * @Description: This command is used to run the GPIO diagnostic input output
 *             test
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliGpioRunDiag( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliSerdesInfo()
 *
 * @Description: This command displays PCIe SerDes Wrapper (PSW) status
 *               information used for debugging the PSW.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliSerdesInfo( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliErrorCounters()
 *
 * @Description: This command is used to display/reset the error counters
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliErrorCounters( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliVpdShow()
 *
 * @Description:    This CLI API Read the VPD data from a NV device specific
 *                  to a platform.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliVpdShow( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliVpdWrite()
 *
 * @Description:    This CLI API Writes VPD data to a NV device specific
 *                  to a platform.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliVpdWrite( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliSpiDeviceWrite()
 *
 * @Description:    This CLI API Writes data to SPI device
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliSpiDeviceWrite( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliSpiDeviceRead()
 *
 * @Description:    This CLI API Reads data from SPI device
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliSpiDeviceRead( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliSpiDeviceErase()
 *
 * @Description:    This CLI API clears/erase data from SPI device
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliSpiDeviceErase( PTR_CLI_SESSION_INFO PtrSessionInfo );

/******************************************************************************
 *
 * @Name:   cliDisplayTraps()
 *
 * @Description: This function displays valid address trap and id trap registers for each station
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliDisplayTraps( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliShowDlutTbl()
 *
 * @Description:    This CLI API displays DLUT table from HW regs
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliShowDlutTbl( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliDiagBufSize()
 *
 * @Description:    This CLI API displays minimum size of Host diag
 *                  buffer required.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliDiagBufSize( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliShowSecBootInfo()
 *
 * @Description:    This CLI API shows the secure boot information
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliShowSecBootInfo( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliShowDbgPortInfo()
 *
 * @Description:    This CLI API shows the curent debug port configuration
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliShowDbgPortInfo( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliShowSpdmSecInfo()
 *
 * @Description:    This CLI API shows the SPDM security protocol information
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliShowSpdmSecInfo( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliShowSlotStatus()
 *
 * @Description:    This CLI API shows certificate slot chain status.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliShowSlotStatus( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliAddrTrap()
 *
 * @Description:    This command will support addrtrap query/add/delete operation
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS               The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM     Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid parameter passed
 * @retval CLI_STATUS_INVALID_SYNTAX        Invalid command syntax
 * @retval CLI_STATUS_INSUFF_MEM            Insufficient memory for
 *                                          allocation
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliAddrTrap( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliIdTrap()
 *
 * @Description:    This command will support idtrap query operation
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS               The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM     Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid parameter passed
 * @retval CLI_STATUS_INVALID_SYNTAX        Invalid command syntax
 * @retval CLI_STATUS_INSUFF_MEM            Insufficient memory for
 *                                          allocation
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliIdTrap( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliAddrTrapEx()
 *
 * @Description:    This command will support addrtrapex query/add operation
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS               The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM     Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid parameter passed
 * @retval CLI_STATUS_INVALID_SYNTAX        Invalid command syntax
 * @retval CLI_STATUS_INSUFF_MEM            Insufficient memory for
 *                                          allocation
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliAddrTrapEx( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliGetPortPcieCapAccess()
 *
 * @Description:    This command will support reading and writing of CSR of ports
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS               The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM     Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid parameter passed
 * @retval CLI_STATUS_INVALID_SYNTAX        Invalid command syntax
 * @retval CLI_STATUS_INSUFF_MEM            Insufficient memory for
 *                                          allocation
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliGetPortPcieCapAccess( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliChoiceDlut()
 *
 * @Description:    This command will support choicedlut query/choice/dlut operation
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS               The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM     Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid parameter passed
 * @retval CLI_STATUS_INVALID_SYNTAX        Invalid command syntax
 * @retval CLI_STATUS_INSUFF_MEM            Insufficient memory for
 *                                          allocation
 * @retval CLI_STATUS_READ_ERR_CFG          Configuration read from XML failed
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliChoiceDlut( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
*
* @Name:   cliDecodeFaultStatusRegister()
*
* @Description: This function decodes the bits in a data or instruction fault status
*               register and prints an information string in the coredump output.
*
* @param  PtrSessionInfo - Pointer to the CLI session information structure.
* @param  Registers - REGFILE struct containing values of various CPU registers
* @param  DataFault - TRUE if this is a data fault, FALSE otherwise
*
*****************************************************************************/
void cliDecodeFaultStatusRegister( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                                REGFILE Registers,
                                                BOOL    DataFault);

/**
 *
 * @Name:   cliCmdHistory()
 *
 * @Description: This function lists commands in history
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliCmdHistory( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliSetEventNotification()
 *
 * @Description: This function is used in cli and either prints current event bitfield
 *               or sets new value for the event bitfield
 *               or sets the host port value (recommended for use in debugging)
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS               The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM     Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid parameter passed
 * @retval CLI_STATUS_INVALID_SYNTAX        Invalid command syntax
 * @retval CLI_STATUS_INSUFF_MEM            Insufficient memory for
 *                                          allocation
 *
 * @note This function has multiple returns
 *****************************************************************************/
CLI_STATUS cliSetEventNotification( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 *
 * @Name:   cliHpFailureEntry()
 *
 * @Description:    This command will display PMG hot plug failure entries
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS               The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM     Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid parameter passed
 * @retval CLI_STATUS_INVALID_SYNTAX        Invalid command syntax
 * @retval CLI_STATUS_INSUFF_MEM            Insufficient memory for
 *                                          allocation
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliHpFailureEntry( PTR_CLI_SESSION_INFO PtrSessionInfo );


/*******************************************************************************
 *
 * @Name:   cliDisplayGlobalBusTables()
 *
 * @Description: This function is used in cli to display registers G2H and H2G.
 *               Prints G2H table and H2G (purely from Hardware Tables)
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS               The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM     Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid parameter passed
 * @retval CLI_STATUS_INVALID_SYNTAX        Invalid command syntax
 * @retval CLI_STATUS_INSUFF_MEM            Insufficient memory for
 *                                          allocation
 *
 * @note This function has multiple returns
 *****************************************************************************/
CLI_STATUS cliDisplayGlobalBusTables( PTR_CLI_SESSION_INFO PtrSessionInfo );

/**
 *
 * @Name:   cliCreditsGet()
 *
 * @Description:    This command will support getting credit data
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS               The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM     Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid parameter passed
 * @retval CLI_STATUS_INVALID_SYNTAX        Invalid command syntax
 * @retval CLI_STATUS_INSUFF_MEM            Insufficient memory for
 *                                          allocation
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliCreditsGet( PTR_CLI_SESSION_INFO PtrSessionInfo );

/*******************************************************************************
 *
 * @Name:   cliSwitchInstanceId()
 *
 * @Description: This function is used in cli to query InstanceId of the
 *               switch with SMAPI
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS               The function returned successfully
 * @retval CLI_STATUS_FAILED                SMAPI call returned an error code
 * @retval CLI_STATUS_INVALID_SYNTAX        Invalid input for the cli command
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid values for input parameters
 *
 * @note This function has multiple returns
 *****************************************************************************/
CLI_STATUS cliSwitchInstanceId( PTR_CLI_SESSION_INFO PtrSessionInfo );

/*******************************************************************************
 * @Name:   cliTlpRoundTrip()
 *
 * @Description: This function is used in cli to monitor TLP Round Trip time.
 *               Configures and reads the non-posted TLP round trip min or max time.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS                 The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM       Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER       Invalid parameter passed
 * @retval CLI_STATUS_INVALID_SYNTAX          Invalid command syntax
 * @retval CLI_STATUS_INSUFF_MEM              Insufficient memory for allocation
 *
 * @note This function has multiple returns
 *****************************************************************************/
CLI_STATUS cliTlpRoundTrip( PTR_CLI_SESSION_INFO PtrSessionInfo );

/*****************************************************************************************
 * @Name cliDiagPortLinkDownCond()
 *
 * @Description: This function is used for testing the Diagnostic Port Link Down functionality.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure
 *
 * @retval CLI_STATUS_SUCCESS for success, otherwise error
 * @retval CLI_STATUS_INVALID_PARAM_NUM Incorrect number of parameters passed
 * @retval CLI_STATUS_INVALID_PARAMETER Invalid parameter passed
 * @retval CLI_STATUS_FAILED SMAPI command returned unexpected SMAPI Status
 * @retval CLI_STATUS_INVALID_MODE SMAPI command not enabled
 *
 * @note This function has multiple returns
 *****************************************************************************************/
CLI_STATUS cliDiagPortLinkDownCond( PTR_CLI_SESSION_INFO PtrSessionInfo );

/*******************************************************************************
 *
 * @Name:   cliHistoryBuffer()
 *
 * @Description:    This command will display History buffer entries
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS               The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM     Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid parameter passed
 * @retval CLI_STATUS_INVALID_SYNTAX        Invalid command syntax
 * @retval CLI_STATUS_INSUFF_MEM            Insufficient memory for
 *                                          allocation
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliHistoryBuffer( PTR_CLI_SESSION_INFO PtrSessionInfo );

/*******************************************************************************
 * @Name:   cliGetTagSBTimeout()
 *
 * @Description:  This function is used in cli to monitor TagSBTimeout.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS                 The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAMETER       Invalid parameter passed
 *
 * @note This function has multiple returns
 *****************************************************************************/
CLI_STATUS cliGetTagSBTimeout( PTR_CLI_SESSION_INFO PtrSessionInfo );

/*******************************************************************************
 * @Name:   cliSetTagSBTimeout()
 *
 * @Description:  This function is used in cli to configure TagSBTimeout.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS                 The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAMETER       Invalid parameter passed
 *
 * @note This function has multiple returns
 *****************************************************************************/
CLI_STATUS cliSetTagSBTimeout( PTR_CLI_SESSION_INFO PtrSessionInfo );

/*****************************************************************************************
 * @Name cliSetupPerfMonitoring()
 *
 * @Description: This function is used for setting up the performance 
 *               monitoring for ports with SMAPI.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure
 *
 * @retval CLI_STATUS_SUCCESS               - For success
 * @retval CLI_STATUS_INVALID_PARAMETER     - Invalid parameter passed
 * @retval CLI_STATUS_FAILED                - SMAPI returned failed SMAPI Status
 *
 * @note This function has multiple returns
 *****************************************************************************************/
CLI_STATUS cliSetupPerfMonitoring( PTR_CLI_SESSION_INFO PtrSessionInfo );

/*****************************************************************************************
 * @Name gCliSetLinkSpeed()
 *
 * @Description: This function is used for setting new auto negotiated link speed
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure
 *
 * @retval CLI_STATUS_SUCCESS               - For success
 * @retval CLI_STATUS_INVALID_PARAMETER     - Invalid parameter passed
 * @retval CLI_STATUS_FAILED                - Failed to modify register
 *
 * @note This function has multiple returns
 *****************************************************************************************/
CLI_STATUS cliSetLinkSpeed( PTR_CLI_SESSION_INFO PtrSessionInfo );

/*****************************************************************************************
 * @Name gCliSetLinkWidth()
 *
 * @Description: This function is used for set width of the link
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure
 *
 * @retval CLI_STATUS_SUCCESS               - For success
 * @retval CLI_STATUS_INVALID_PARAMETER     - Invalid parameter passed
 * @retval CLI_STATUS_FAILED                - Failed to modify register
 *
 * @note This function has multiple returns
 *****************************************************************************************/
CLI_STATUS cliSetLinkWidth( PTR_CLI_SESSION_INFO PtrSessionInfo );

/*****************************************************************************************
 * @Name cliSetErrorInjection()
 *
 * @Description: This function is used for setting up the Error Injection
 *               with SMAPI.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure
 *
 * @retval CLI_STATUS_SUCCESS               - For success
 * @retval CLI_STATUS_INVALID_PARAM_NUM     - Invalid number of parameters
 * @retval CLI_STATUS_INVALID_PARAMETER     - Invalid parameter passed
 * @retval CLI_STATUS_IN_USE                - Other link training is in process
 *
 * @note This function has multiple returns
 *****************************************************************************************/
CLI_STATUS cliSetErrorInjection( PTR_CLI_SESSION_INFO PtrSessionInfo );

/*****************************************************************************************
 * @Name cliGetErrorInjection()
 *
 * @Description: This function is used for getting the Error Injection
 *               with SMAPI.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure
 *
 * @retval CLI_STATUS_SUCCESS               - For success
 * @retval CLI_STATUS_INVALID_PARAM_NUM     - Invalid number of parameters
 * @retval CLI_STATUS_INVALID_PARAMETER     - Invalid parameter passed
 * @retval CLI_STATUS_IN_USE                - Other link training is in process
 *
 * @note This function has multiple returns
 *****************************************************************************************/
CLI_STATUS cliGetErrorInjection( PTR_CLI_SESSION_INFO PtrSessionInfo );

#endif /*_CLI_PLATFORM_H*/

