/***************************************************************************
 *                                                                         *
 *  (c) 2016-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliPcie.c
 *          Title:  Command line interface - Pcie
 *     Programmer:  Jeff Mattson
 *  Creation Date:  February 5, 2016
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  10/14/24  GH   DCSG01809030: In cliPciePerf print raw counter values in hex
 *  10/08/24  VPK  DCSG01803241: Corrected print for MPT PF host port configuration
 *  10/08/24  PK   DCSG01811450: Removed the comma at the end of port list
 *  10/02/24  SH   DCSG01806012: Add trace notifying no ports were found for pcieportprop
 *                               command running on BSW+FW mode.
 *  08/30/24  GH   DCSG01757193: Add cliCreditMonitor & cliLtssmMonitor
 *  08/30/24  GH   DCSG01784527: Remove "(Hex)" from printout in cliPciePerf
 *  09/09/24  VPK  DCSG01751759: Modified cliPcieSwitchInfo to dump MptPfHostPortNum
 *  08/08/24  SR   DCSG01722819: Add CLI command to generate LTR message
 *  07/08/24  GH   DCSG01754410: Unblock seedCounters for BSW mode
 *  06/13/24  GH   DCSG01728505: Add seedCounters debug CLI command
 *  06/12/24  GH   DCSG01733971: Modify format strings for perf counter printfs
 *  05/13/24  SS   DCSG01705416: Add smapi module creation related changes
 *  12/28/23  SS   DCSG01611373: Update pmgiQueryDsIoDeviceList parameters
 *  12/20/23  MG   DCSG01623916: updated output for sw prop flags in cliPcieSwitchInfo
 *  12/05/23  KS   DCSG01611635: Fix alignment of pcieperf table output
 *  10/21/23  GH   DCSG01560486: In cliPciePerf() modify format strings for UL64 type
 *  04/26/23  SYI  DCSG01483225: CSET DCSG01387192: Add parameter check for pm option
 *                               in clipcieperf
 *  04/24/23  SYI  DCSG01465652: Remove Atlas1 remote attached EP query logic
 *  04/18/23  GH   DCSG01467699: CSET DCSG01462650: Sample performance counters prior
 *                               to each iteration
 *  04/05/23  RS   DCSG01465609: CSET DCSG01386278: Change the gDma print format when
 *                               only one is assigned
 *  03/20/23  SR   DCSG01451411: Handle cliPciePerf command when all port masks options are zero
 *  03/13/23  SS   DCSG01448491: Check the port mask in pcieportprop cmd for base mode
 *  02/02/23  LT   DCSG01314161: Add new CLI for vDSP binding and unbinding support
 *  11/02/22  ASV  DCSG01329196: Perf counter profiling is enabled during FW init
 *  07/12/22  SAN  DCSG01258843: Don't display host BDF if host not enumerated dev yet
 *  04/19/22  SYI  DCSG01187863: Correct argument count for pciefabricview
 *  02/25/22  LT   DCSG01140863: Support 5 Portmasks based on the PMG_MAX_PORT
 *                               for cliPciePerf
 *  02/14/22  SAN  DCSG01113139: CSET DCSG00310787: Display new SRIS+SSC clock mode
 *  02/08/22  AKH  DCSG01122126: Pcieportprop: Fix the command output alignment
 *  01/21/22  VP   DCSG01122035: Update CLI cmds for argument validation
 *  08/20/21  PT   DCSG00435636: Station reconfigure support
 *  04/23/21  DC   DCSG00815504: Port Fabric support from 4.4
 *  04/16/21  KB   DCSG00949236: Improved error msg for unsupported commands
 *  03/23/21  KB   DCSG00930006: Atlas2- replace PMG_SW_MODE_BASE macro with
 *                               PMG_SW_MODE_BASE_WITH_FW for clarity
 *  03/10/21  SR   DCSG00923904: Remove station6 check as station6 is enabled in Atlas2
 *  02/22/21  SR   DCSG00908125: Display lane count as chipId value
 *  02/09/21  SR   DCSG00637990: Modify chipID to lane count calculation
 *  09/01/20  AKH  DCSG00318897: Remove reference to PMG_STN_NUM_2X1 and update reserved
 *                               quad settings as per Atlas2 spec
 *  05/01/20  SAN  DCSG00170985: Remove 2 x1 ports from performance counter display
 *  03/09/20  KD   DCSG00086926: Enhance pcieswinfo command help text
 *  01/29/20  SAN  PEXSW-1592: Enhanced switch properties output
 *  01/13/20  SAN  PEXSW-1580: Enhanced DS assign/release port num error check
 *  12/04/19  KF   PEXSW-1538: Correct pcieswinfo for Base Mode
 *  10/24/19  SAN  PEXSW-1479: Show EP device state even if not host-assigned
 *  10/18/19  SAN  PEXSW-1472: Add EP PCIe MRR & MPS columns to host view
 *  10/09/19  SAN  PEXSW-1461: Add global BDF column to host view
 *  09/11/19  SAN  PEXSW-1406: Display EP state in PCIe host view
 *  08/25/19  SAN  PEXSW-1050: Handle rename of BELOW_IOC -> SINGLE_MPT flag
 *  08/06/19  SAN  PEXSW-1367: Cleanup messages for PCIe DS assign/release
 *  08/05/19  SAN  PEXSW-1362: Fix properties missing sometimes in host view
 *  07/29/19  PU   PEXSW-1325: Modified to use new SM FW Version structure
 *  07/30/19  SAN  PEXSW-1227: Display per-port clock mode in port prop
 *  06/17/19  SAN  PEXSW-1259: Fix potential uninitialzed variable accessed
 *  05/19/19  SAN  PEXSW-100: Update due to PMG_SWITCH_PROP changes & some
 *                            code & formatting cleanup.
 *  05/10/19  PU   PEXSW-591: Adjust output format for pcieswinfo command
 *  04/30/19  PU   PEXSW-682: Add new CLI commands for Switch Properties and
 *                            DS Port Assign/Release.
 *  04/24/19  PRV  PEXSW-1112: Fix CID22315 Truncated return value
 *  03/19/19  PRV  PEXSW-994: Fix CID22318 Unchecked return value
 *  01/31/19  PU   PEXSW-906: Fixed uninitialized variable compiler warnings
 *  01/15/19  PU   PEXSW-713: Include smApiDefs.h for MCPU API Definitions
 *  01/16/19  SAN  PEXSW-844: Handle updated PMG_PORT_MASK_xx & enhance some output
 *  12/05/18  HS   PEXSW-444: Modified pcieportprop CLI command to expose all
 *                            endpoints per host
 *  07/06/18  SAN  PEXSW-456: Clarify MPT assignment display in host port details
 *  04/17/18  VP   SCGCQ01684246: Update pcieportprop link display to show
 *                                as G<speed>x<width>
 *  04/16/18  KAM  SCGCQ01718847: Add fabric port specific details to pcieportprop
 *  01/30/18  KAM  SCGCQ01576122: Updates to pciemsg command for framework changes
 *  12/18/17  KAM  SCGCQ01232381: Added pciemsg command for MCPU messaging
 *  05/22/17  SAN  SCGCQ01349996: Fix 'pcieportprop' incorrect host information
 *  03/06/17  BP   SCGCQ01212526: Added base mode support.
 *  02/14/17  JM   SCGCQ01276361: LedNum removed since InFrame mux removed.
 *  02/08/17  BP   SCGCQ01208481: Added support for additional ports
 *  12/05/16  SAN  SCGCQ01051222: Minor formatting changes for cleaner output
 *  09/08/16  SAN  SCGCQ01152325: Disable functions to defer Atlas support
 *  05/20/16  JM   SCGCQ01050623: Display current PCIe info for active
 *                                ports at top of pcieperf CLI command.
 *  05/04/16  SS   SCGCQ01046199: Implemented CLI commands to display PCIe
 *                                related information
 *  04/08/16  JM   SCGCQ01039141: Use PciMgr API call to allocate correct
 *                                amount of memory to process PCIe performance counters.
 *  02/08/16  JM   SCGCQ01025147: Initial version for Dragon
 *
 * Description
 * ------------
 *  This file defines PCIe related CLI commands and functions
 *
 *-----------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "pmgApi.h"
#include "oemPlatform.h"
#include "fileStructure.h"
#include "cliCore.h"
#include "cliCommon.h"
#include "cliPcie.h"
#include "cliPlatform.h"
#include <ctype.h>
#include "pmgTypes.h"
#include "smApiExt.h"
#include "smApiDefs.h"
#include "pmgApi.h"

#include "haliAladin.h"


/* Thread function from pcieperf thread  */
static void cliPcieperfThreadFunc( U32 ThreadInput );

void cliGroupDigitsWithTag( U64Math  Value, char *PtrStr );


const CLI_CMD_INFO gCliCmdPciePerf =   {
                                "pcieperf",
                                "    Display statistics      pcieperf it <Iterations(D)> [pm <PortMask4(H)>\r\n"
                                "    for PCIe performance             <PortMask3(H)> <PortMask2(H)> <PortMask1(H)> <PortMask0(H)>]\r\n"
                                "                                     [ms <MS(D)>] [raw]\r\n"
                                "                             - Iterations: How many times to loop.\r\n"
                                "                                  0=Until q/Q entered. Max=255.\r\n"
                                "                             - Portmasks: Ports to display. Default all ports\r\n"
                                "                             - MS: Time counters measured in ms. Default 1000\r\n"
                                "                                NOTE: Under heavy load counters wrap in ~2 sec\r\n"
                                "                             - raw: Displays counters instead of statistics\r\n\n",
                                2,
                                11,
                                cliPciePerf
                            };

const CLI_CMD_INFO gCliCmdPciePortProp = {
                              "pcieportprop",
                              "    Display port properties pcieportprop [port <portnum#(D)> | ds | host | fab ]\r\n"
                              "                              - If no arguments are specified all properties\r\n"
                              "                                of all downstream and host ports are displayed\r\n"
                              "                              - With port option display properties for portnum\r\n"
                              "                                specified\r\n"
                              "                              - With 'ds', display all the downstream ports\r\n"
                              "                                properties\r\n"
                              "                              - With 'host', display all the host ports properties\r\n"
                              "                              - With 'fab', display all the fabric ports properties\r\n\n",
                              0,
                              2,
                              cliPciePortProp
                          };

const CLI_CMD_INFO gCliCmdPcieHostView = {
                              "pciehostview",
                              "    Display device list     pciehostview\r\n"
                              "    with device information\r\n\n",
                              0,
                              0,
                              cliPcieHostView
                          };

const CLI_CMD_INFO gCliCmdPcieSendMsg = {
                              "pciemsg",
                              "    Send an MCPU message    pciemsg <domain(D)> <msgType(D)> <msgTypeSpec(D)>\r\n"
                              "    to a remote switch              <payloadLengthDw(D)> [<payload(D)>]\r\n"
                              "                               - If the message is an Echo API command and no payload\r\n"
                              "                                 is specified then a pattern payload will be generated.\r\n\n",
                              4,
                              5,
                              cliPcieSendMsg
                          };

const CLI_CMD_INFO gCliCmdPcieSwitchInfo = {
                              "pcieswinfo",
                              "    Display Switch          pcieswinfo\r\n"
                              "    Properties Like\r\n"
                              "    \"Switch ID\",\r\n"
                              "    \"Chip Type\",\r\n"
                              "    \"Stn Cnt\" and\r\n"
                              "    \"Port Cnt/Config\" etc.\r\n\n",
                              0,
                              0,
                              cliPcieSwitchInfo
                          };

const CLI_CMD_INFO gCliCmdPcieDsBindingToVdsp = {
                              "pciedsbinding",
                              "    Binding the physical downstream port and the devices to the vDSP of the specified host port\r\n"
                              "    Bind a DS Port to a     pciedsbinding <vDSP identifier> <DS Port Number> <Host Port Number> <BindingRule> \r\n"
                              "    vDSP in Host domain      - Input arguments are mandatory and they are HEX value\r\n\n",
                              4,
                              4,
                              cliPcieDsBindingToVdsp
                          };

const CLI_CMD_INFO gCliCmdPcieVdspUnbind = {
                              "pciedsunbinding",
                              "    Unbinding the devices bound to the vDSP of the specified host port\r\n"
                              "    Unbind a DS Port        pciedsunbinding <vDSP identifier> <Host Port Number> <unbindingRule> \r\n"
                              "    from vDSP                - Input arguments are mandatory and they are HEX value\r\n\n",
                              3,
                              3,
                              cliPcieVdspUnbind
                          };

const CLI_CMD_INFO gCliCmdPcieDsAssignToHost = {
                              "pciedsassign",
                              "    Assign a DS Port        pciedsassign <DS Port Number> <Host Port Number>\r\n"
                              "    to a host Port           - Both arguments are mandatory\r\n"
                              "                             - Fails if already assigned to a host\r\n"
                              "                            NOTE: The change will not persist after reset!!\r\n\n",
                              2,
                              2,
                              cliPcieDsAssignToHost
                          };

const CLI_CMD_INFO gCliCmdPcieDsRelease = {
                              "pciedsrelease",
                              "    Release a DS Port       pciedsrelease <DS Port Number>\r\n"
                              "    from Host                - Argument is mandatory\r\n"
                              "                            NOTE: The change will not persist after reset!!\r\n\n",
                              1,
                              1,
                              cliPcieDsRelease
                          };

const CLI_CMD_INFO gCliCmdPcieFabricView = {
                              "pciefabricview",
                              "    Display fabric          pciefabricview\r\n"
                              "    attached device information\r\n\n",
                              0,
                              0,
                              cliPcieFabricView
                          };

const CLI_CMD_INFO gCliCmdPcieStnReconfig = {
                              "pciestnreconfig",
                              "    Reconfigure the         pciestnreconfig <PEX station number> <Station quad configuration> \r\n"
                              "    host ports on a          - Both arguments are mandatory \r\n"
                              "    station                 Note: Only reconfiguration permitted is host port width and \r\n"
                              "                            count change by combining or splitting exisiting host ports. \r\n\n",
                              2,
                              2,
                              cliPcieStnReconfig
                          };

const CLI_CMD_INFO gCliCmdSeedCounters = {
                              "seedCounters",
                              "    Seeds the counters      seedCounters <counter type> \r\n"
                              "    of a specified type     seedCounters <counter type> <seeding value> \r\n"
                              "                             - counter type: \n\r\r"
                              "                               \"isr\" for interrupt counters \n\r\r"
                              "                               \"perf\" for performance counters \n\r\r"
                              "                             - seeding value in hex \n\r\r"
                              "                             Note: \n\r\r"
                              "                             - Counter type is mandatory \n\r\r"
                              "                             - Seeding value is optional. If it is not provided, \n\r\r"
                              "                               0xffffffff00000000 is assumed (see example below). \n\r\r"
                              "                             - For \"perf\" counters, the cmd seeds only the upper \n\r\r"
                              "                               32 bits of the 64-bit counters. The lower 32 bits \n\r\r"
                              "                               of the user provided seeding value are ignored. \n\r\r"
                              "                             - For \"isr\" counters, once seeded, \"Average Time\" \n\r\r"
                              "                               is no longer meaningful and should be ignored. \n\r\r"
                              "                             - Example usage: \n\r\r"
                              "                               \"seedCounters perf 0xffffffff00000000\" \n\r\r"
                              "                             - This cmd seeds the upper 32 bits of all 64-bit \n\r\r"
                              "                               performance counters with 1's. As soon as the lower \n\r\r"
                              "                             - 32 bits wrap, the 64-bit counter wraps as well; \n\r\r"
                              "                               the counter then starts over.\n\r\r"
                              "                             \r\n\n",
                              1,
                              2,
                              cliSeedCounters
                          };

const CLI_CMD_INFO gCliCmdCreditMonitor = {
        "monitorCredits",
        "    Samples available credits  monitorCredits   p  <port number (D)> \r\n"
        "    for a specified port                       pt <packet type (D)> \r\n"
        "                                               tr <enable trigger (D: 1/0)> \r\n"
        "                                               th <threshold (D)> \r\n"
        "                                               cn <number of entries (to display, D)> \r\n"
        "                                               it <number of iterations (D)>\r\n"
        "                               Examples: \r\n"
        "                               - monitorCredits p 16 pt 1 tr 1 th 3 cn 2 it 5 \r\n"
        "                               Notes: \r\n"
        "                               - all numbers are in decimal \r\n"
        "                               - packet type values: \r\n"
        "                                   0 : Near End Posted\r\n"
        "                                   1 : Near End NonPosted\r\n"
        "                                   2 : Near End Completion\r\n"
        "                                   3 :  Far End Posted\r\n"
        "                                   4 :  Far End NonPosted\r\n"
        "                                   5 :  Far End Completion\r\n"
        "                               - threshold values: \r\n"
        "                                   0 :  0% of initial credits\r\n"
        "                                   1 : 25% of initial credits\r\n"
        "                                   2 : 50% of initial credits\r\n"
        "                                   3 : 75% of initial credits\r\n"
        "                               - triggering applies to near end credits only \r\n"
        "                               - credits are sampled every second \r\n"
        "                               \r\n\n",
        12,
        12,
        cliCreditMonitor
    };
const CLI_CMD_INFO gCliCmdPcieLTRSendMsg = {
                              "pcieltrmsg",
                              "    Send an LTR message    pcieltrmsg <HostPort> <ltrVal>\r\n"
                              "    to simulate LTR from device - Both arguments are mandatory and are in hex \r\n"
                              "                               - Check PCIe specification section 6.18 \r\n"
                              "                                 for LTR message value format.\r\n\n",
                              2,
                              2,
                              cliPcieLTRSendMsg
                          };

const CLI_CMD_INFO gCliCmdLtssmMonitor = {
        "monitorLtssm",
        "    Monitor LTSSM state        monitorLtssm    p  <port number> \r\n"
        "                                               tr <enable trigger (1/0)> \r\n"
        "                                               th <trigger value (HEX)> \r\n"
        "                                               cn <number of entries (to display)> \r\n"
        "                                               it <number of iterations>\r\n"
        "                               Examples: \r\n"
        "                               - monitorLtssm p 16 tr 0 th 103 cn 2 it 5 \r\n"
        "                               Notes: \r\n"
        "                               - trigger value is in HEX, all else in decimal \r\n"
        "                               - triggering applies to near end credits only \r\n"
        "                               - credits are sampled every second \r\n"
        "                               \r\n\n",
        10,
        10,
        cliLtssmMonitor
    };


#define CLI_PCIE_PERF_ARG_ITERATIONS      "it"
#define CLI_PCIE_PERF_ARG_PORTMASK        "pm"
#define CLI_PCIE_PERF_ARG_MS              "ms"
#define CLI_PCIE_PERF_ARG_RAW             "raw"

#define CLI_PCIE_PORT_PROP_PORTNUM_STRING "port"
#define CLI_PCIE_PORT_PROP_DS_STRING      "ds"
#define CLI_PCIE_PORT_PROP_HOST_STRING    "host"
#define CLI_PCIE_PORT_PROP_FABRIC_STRING  "fab"


/**
 *
 * @Name:  cliGroupDigitsWithTag()
 *
 * @Description:  Formats a decimal integer with a text string tag to make more
 *                readable
 *
 * @param Value - Integer field to format as a decimal with string
 *
 * @param PtrStr - String to concatenate after the decimal value
 *
 *****************************************************************************/
void
cliGroupDigitsWithTag(
    U64Math Value,
    char *PtrStr
    )
{
    U64Math decimalValue;


    if( Value < (1 << 10) )              // bytes
    {
        sprintf(PtrStr, "%llu B", Value);
    }
    else if( Value < (1 << 20) )         // KB
    {
        decimalValue = (U64Math)Value / (1 << 10);
        sprintf(PtrStr, "%llu K", decimalValue);
    }
    else if( Value < ((U64Math)1 << 30) )    // MB
    {
        decimalValue = (U64Math)Value / (1 << 20);
        sprintf(PtrStr, "%llu M", decimalValue);
    }
    else if( Value < ((U64Math)1 << 40) )    // GB
    {
        decimalValue = (U64Math)Value / (1 << 30);
        sprintf(PtrStr, "%llu G", decimalValue);
    }
    else                                // TB
    {
        decimalValue = (U64Math)Value / ((U64Math)1 << 40);
        sprintf(PtrStr, "%llu T", decimalValue);
    }
}


/**
 *
 * @Name:   cliPcieperfThreadFunc()
 *
 * @Description: Thread function for pcieperf cli command
 *               handler thread. This function 'listens' for
 *               user input to exit pcieperf continuus loop.
 *
 * @param ThreadInput - Thread input param
 *
 ******************************************************************************/
void cliPcieperfThreadFunc(U32 ThreadInput)
{
    PTR_PCIE_PERF_DATA ptrPcieperfData = (PTR_PCIE_PERF_DATA)ThreadInput;
    S32 userInput;

    while( 1 )
    {
        userInput = fgetc(&ptrPcieperfData->PtrSessionInfo->OutFileHandle);
        if( userInput == 'Q' || userInput == 'q' || userInput == EOF )
        {
            ptrPcieperfData->ExitCommand = TRUE;
            break;
        }
    }
}


/**
 *
 * @Name:   cliPciePerf()
 *
 * @Description:    This command will display PCIe performance
 *                  statistics.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS          The function returned successfully
 * @retval CLI_INVALID_PARAMETER       Invalid parameter passed in
 * @retval CLI_INSUFF_MEM              Failure requesting memory
 * @retval CLI_STATUS_FAILED           Failure determining enabled ports
 *
 *****************************************************************************/
CLI_STATUS cliPciePerf( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS     cliStatus = CLI_STATUS_SUCCESS;
    BOOL           pmFlag = FALSE;
    BOOL           msFlag = FALSE;
    BOOL           rawFlag = FALSE;
    BOOL           itFlag = FALSE;
    BOOL           loopForever = FALSE;
    BOOL           firstTime = TRUE;
    U8             port;
    U8             invalidChar;
    U8             retVal;
    U8             count;
    U8             offset;
    U8             portsToDisplay;
    U8             portsToAllocMem;
    U8             params;
    U32            iterations;
    U32            timeToCount;
    U32            integer;
    U32            fraction;
    U32            inputMask;
    PMG_PORT_MASK_T( enabledPorts );
    PMG_PORT_MASK_T( displayPorts );
    PMG_PORT_MASK_T( portMask );
    PCIE_PERF_DATA pcieperfData;
    char           strTotalBytes[20];
    char           strTotalRate[20];
    char           strPayloadTotal[20];
    char           strPayloadRate[20];
    U32            elapsedTime_ms;
    U64            prevTime, endTime;
    PMG_STATUS     status;
    HALI_OS_STATUS osStatus;
    PMG_PERF_PROP  *ptrFirstPerfProp;
    PMG_PERF_PROP  *ptrPerfProp;
    PMG_PERF_STATS perfStats;
    PMG_SW_PORT_PROP portProp;
    HALI_OS_HANDLE threadHdl            = HALI_OS_INVALID_HANDLE;
    PU8            ptrPcieperfThreadStk = NULL;
    U32            portMaskDword;

    /* Default to display all ports */
    PMG_PORT_MASK_SET_ALL( portMask );

    /* Default to measure counters for 1000 ms */
    timeToCount = 1000;
    params = PtrSessionInfo->TokenInCmdRcd - 1;

    /* Check if above maximum parameters. 2(Iterations) + 6(PortMask) + 2(MS) + 1(raw) = 11 */
    if( ( params > 11 ) || ( params == 0 ) )
    {
        cliStatus = CLI_STATUS_INVALID_PARAMETER;
    }
    else
    {
        if (pmgiGetOperatingMode() != PMG_SW_MODE_SMART_SWITCH)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "Warning: In base mode, this command performs writes to registers that\r\n"
                    "may conflict with writes performed by other sources outside of Atlas");
        }

        /* Parse args */
        for( count = 1; count <= params; count++ )
        {
            /* User must specify number of iterations to perform */
            if( strcmp((const char *)PtrSessionInfo->PtrCmdParams[count],
                       CLI_PCIE_PERF_ARG_ITERATIONS) == 0 )
            {
                /* Double check "it" not specified more than once. */
                if( itFlag )
                {
                    cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }
                else
                {
                    itFlag = TRUE;
                    /* Read the iterations value(Decimal) */
                    retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[count+1], "%d%c",
                                             &iterations, &invalidChar);
                    if( retVal != 1 )
                    {
                        cliStatus = CLI_STATUS_INVALID_PARAMETER;
                        break;
                    }
                    /* Make sure parameter is in valid range */
                    if( iterations > 255 )
                    {
                        cliStatus = CLI_STATUS_INVALID_PARAMETER;
                        break;
                    }
                    /* Increment count for the value field we just parsed */
                    count++;
                }
            }
            /* Did user specify a Port mask? */
            else if( strcmp((const char *)PtrSessionInfo->PtrCmdParams[count],
                            CLI_PCIE_PERF_ARG_PORTMASK) == 0 )
            {
                /* Double check "pm" not specified more than once. */
                if( pmFlag )
                {
                    cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }
                else
                {
                    pmFlag = TRUE;
                    /* Read the port mask values (Hex).
                     * These values appear high to low, so they're loaded into portMask
                     * in reverse order. */
                    portMaskDword = ((PMG_MAX_PORT) + 31) / 32;
                    retVal = 1;

                    // If pm is used, PtrCmdParams needs to cover five dwords portMask4~portMask0
                    // count+1 is starting index, portMaskDword is count, so ending index is count+1+portMaskDword-1 = count + portMaskDword
                    // Check if ending index is larger than params (total index available for the command)
                    if ((count + portMaskDword) > params)
                    {
                        cliStatus = CLI_STATUS_INVALID_PARAMETER;
                        break;
                    }

                    for (offset = 0; offset < portMaskDword; offset++)
                    {
                        retVal &= sscanf((const char *)PtrSessionInfo->PtrCmdParams[count + offset + 1], "%x%c",
                                          &inputMask, &invalidChar);
                        PMG_PORT_MASK_SET_DW(portMask, portMaskDword - offset - 1, inputMask);
                    }

                    if( retVal != 1 )
                    {
                        cliStatus = CLI_STATUS_INVALID_PARAMETER;
                        break;
                    }

                    /* Increment count for the value fields we just parsed */
                    count += portMaskDword;
                }
            }
            /* Did user specify a time interval to measure in ms? */
            else if( (strcmp((const char *)PtrSessionInfo->PtrCmdParams[count],
                             CLI_PCIE_PERF_ARG_MS) == 0) )
            {
                /* Double check "ms" not specified more than once. */
                if( msFlag )
                {
                    cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }
                else
                {
                    msFlag = TRUE;
                    /* Read the time to measure in ms(Decimal) */
                    retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[count+1], "%d%c",
                                    &timeToCount, &invalidChar);
                    if( retVal != 1 )
                    {
                        cliStatus = CLI_STATUS_INVALID_PARAMETER;
                        break;
                    }
                    /* Increment count for the value field we just parsed */
                    count++;
                }
            }
            /* Did user specify a raw keyword? */
            else if( (strcmp((const char *)PtrSessionInfo->PtrCmdParams[count],
                             CLI_PCIE_PERF_ARG_RAW) == 0) )
            {
                /* Double check "raw" not specified more than once. */
                if( rawFlag )
                {
                    cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }
                else
                {
                    rawFlag = TRUE;
                }
            }
            else
            {
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
                break;
            }
        }
        /* Make sure required iteration parameter was entered */
        if( itFlag == FALSE )
        {
            cliStatus = CLI_STATUS_INVALID_SYNTAX;
        }

        /* Get enabled ports into mask bitmap */
        status = pmgiGetPortMask( PMG_PORT_MASK_FILTER_ENABLED, enabledPorts );
        if ( status != PMG_STATUS_SUCCESS )
        {
            /* At this time, there's no way for the previous call to fail,
             * so mark any failure as a generic failed status for now. */
            cliStatus = CLI_STATUS_FAILED;
            haliAssert( FALSE, FAULT_CODE_BUG );
        }
        else
        {
            /* 2 x1 port 116 & 117 counters not supported, so ensure not set */
            PMG_PORT_MASK_CLEAR( enabledPorts, 116 );
            PMG_PORT_MASK_CLEAR( enabledPorts, 117 );
        }
    }

    if( cliStatus == CLI_STATUS_SUCCESS )
    {
        /* Calculate how many enabled ports that user wants to display */
        portsToAllocMem = 0;
        PMG_PORT_MASK_CLEAR_ALL( displayPorts );
        for (port = 0; port < PMG_MAX_PORT; port++)
        {
            if( PMG_PORT_MASK_TEST( enabledPorts, port )  &&
                PMG_PORT_MASK_TEST( portMask, port) )
            {
                portsToAllocMem++;
                PMG_PORT_MASK_SET( displayPorts, port );
            }
        }

        /* Proceed only if post mask count is NON zero else exit with error */
        if( portsToAllocMem != 0 )
        {
            /* Get memory for PMG_PERF_PROP structs for ports requested. */
            ptrFirstPerfProp = haliMalloc( HALI_MEMORY_ID_IMEM,
                                           sizeof(PMG_PERF_PROP) * portsToAllocMem );
            if( ptrFirstPerfProp != NULL )
            {
                ptrPerfProp = ptrFirstPerfProp;
                portsToDisplay = 0;

                /* Do carrige return and new line in case displaying error message */
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");

                for( port = 0; port < PMG_MAX_PORT; port++ )
                {
                    if( PMG_PORT_MASK_TEST( displayPorts, port ) )
                    {
                        if ( pmgiGetOperatingMode() == PMG_SW_MODE_SMART_SWITCH )
                        {
                            /* Get information to display for this port.
                             * This function only works in smart switch mode. */
                            status = pmgiQueryPortProp( port, &portProp );
                            if (status == PMG_STATUS_SUCCESS)
                            {
                                /* Display port info for enabled ports */
                                fprintf(&(PtrSessionInfo->OutFileHandle),
                                        "Port %3d: ", port );
                                /* If LinkWidth = 0 then Link is Down */
                                if( portProp.Pcie.LinkWidth == 0 )
                                {
                                    fprintf(&(PtrSessionInfo->OutFileHandle),
                                            " --   / ");
                                }
                                else
                                {
                                    fprintf(&(PtrSessionInfo->OutFileHandle),
                                            "G%dx%d%s / ",
                                            portProp.Pcie.LinkSpeed, portProp.Pcie.LinkWidth,
                                            (portProp.Pcie.LinkWidth < 16) ? " " : "");
                                }
                                fprintf(&(PtrSessionInfo->OutFileHandle),
                                        "G%dx%d%s MPS=%dB/%dB MRR=%dB\r\n",
                                        portProp.Pcie.MaxLinkSpeed, portProp.Pcie.MaxLinkWidth,
                                        (portProp.Pcie.MaxLinkWidth < 16) ? " " : "",
                                        portProp.Pcie.MaxPayloadSize,
                                        portProp.Pcie.MaxPayloadSupported,
                                        portProp.Pcie.MaxReadReqSize);
                            }
                        }
                        else
                        {
                            /* In base mode, display basic port information
                             * pertaining to the queried ports */
                            PMG_SW_PORT_TYPE type = pmgiGetPortType( port );

                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "Port %3d: %s\r\n", port,
                                    (type == PMG_SW_PORT_TYPE_HOST) ?
                                        "Upstream" : "Downstream");
                        }

                        /* Initialize performance object */
                        status = pmgiPerfPropInit( port, &ptrPerfProp[portsToDisplay] );
                        if ( status != PMG_STATUS_SUCCESS )
                        {
                            /* Only display error if user specified portMask */
                            if( pmFlag == TRUE )
                            {
                                fprintf(&(PtrSessionInfo->OutFileHandle),
                                        "\tPort %d Disabled/Invalid/Link Down: Err=0x%x\r\n",
                                        port, status);
                            }
                            continue;
                        }

                        portsToDisplay++;
                        /* If we have run out of memory just display initialized ports
                         * so far. This should not happen since we don't support
                         * changing station config at runtime. But leaving this check
                         * so we will never try to use memory we have not allocated.
                         */
                        if( portsToDisplay >= portsToAllocMem )
                        {
                            break;
                        }
                    } /* end if(display port) */
                }

                if( iterations == 0 )
                {
                    pcieperfData.PtrSessionInfo = PtrSessionInfo;
                    pcieperfData.ExitCommand = FALSE;

                    threadHdl = haliOSAllocateObject(HALI_MEMORY_ID_IMEM, HALI_OS_THREAD);
                    if( threadHdl != HALI_OS_INVALID_HANDLE )
                    {
                        ptrPcieperfThreadStk = (PU8)malloc(pcieperfRefreshThreadStkSz);

                        if( ptrPcieperfThreadStk )
                        {
                            osStatus = haliOsThreadCreate(threadHdl, "pcieperf Thread",
                                                          cliPcieperfThreadFunc,
                                                          (U32)&pcieperfData,
                                                          ptrPcieperfThreadStk,
                                                          512,
                                                          CLI_THREAD_PRIORITY,
                                                          CLI_THREAD_PREEMPT_THRESH,
                                                          0,
                                                          HALI_OS_AUTO_START_ENABLE);
                            if( osStatus != HALI_OS_SUCCESS )
                            {
                                cliStatus = CLI_STATUS_CREATE_THRD_FAILED;
                                haliOsReleaseObject( threadHdl );
                                free(ptrPcieperfThreadStk);
                            }
                            else
                            {
                                fprintf(&(PtrSessionInfo->OutFileHandle),
                                        "\r\n\nPress Q or q to halt\r\n\n");

                                loopForever = TRUE;
                            }
                        }
                        else
                        {
                            /* release thread handle object */
                            haliOsReleaseObject( threadHdl );
                            cliStatus = CLI_STATUS_INSUFF_MEM;
                        }
                    }
                }

                /* Loop for iterations requested */
                while( ( iterations > 0 ) || ( loopForever == TRUE ) )
                {
                    /* Sample counters prior to each iteration */
                    /* This step populates ptrFirstPerfProp for the first iteration;
                       it's needed for subsequent iterations particularly at short intervals
                       as statistics calculation can take some 200ms and is not negligible */
                    status = pmgiPerfGetCounters(
                                 ptrFirstPerfProp,
                                 portsToDisplay     //  Number of valid PerfProp objects
                                 );

                    if( status == PMG_STATUS_SUCCESS )
                    {
                        /* Get starting time */
                        prevTime = haliOsGetTimeStamp();

                        haliOsThreadSleep( timeToCount );

                        /* Get counters */
                        status = pmgiPerfGetCounters(
                                     ptrFirstPerfProp,
                                     portsToDisplay     //  Number of valid PerfProp objects
                                     );
                    }

                    if( status == PMG_STATUS_SUCCESS )
                    {
                        /* Get end time */
                        endTime = haliOsGetTimeStamp();

                        /* Calculate elapsed time in milliseconds */
                        elapsedTime_ms =
                            TIME_TICKS_TO_MS( (U32)(endTime.Value - prevTime.Value) );

                        if( firstTime == TRUE )
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "\r\n%s\r\n"
                                    "Interval: %dms      ",
                                    gPtrCliPrintHeader, timeToCount);
                        }

                        ptrPerfProp = ptrFirstPerfProp;

                        /* If user wants to display statistics instead of raw counters */
                        if( !rawFlag )
                        {
                            /* We only display header once to facilitate importing data
                             * into spreadsheet */
                            if( firstTime == TRUE )
                            {
                                fprintf(&(PtrSessionInfo->OutFileHandle), "Statistics\r\n");
                                fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
                                fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "              Link       Total       Total     Payload      Payload      Payload\r\n"
                                    "Port          Util        Data        Rate      Total        Rate        Avg/TLP\r\n"
                                    );
                                fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
                            }

                            for( count = 0; count < portsToDisplay; count++ )
                            {
                                /* Calculate performance statistics */
                                status = pmgiPerfCalcStatistics(
                                             &ptrPerfProp[count],
                                             &perfStats,
                                             elapsedTime_ms
                                             );
                                if( status == PMG_STATUS_SUCCESS )
                                {
                                    /*
                                     * Ingress port
                                     */
                                    cliGroupDigitsWithTag(
                                        perfStats.IngressStats.TotalBytes,
                                        strTotalBytes
                                        );

                                    cliGroupDigitsWithTag(
                                        perfStats.IngressStats.TotalByteRate,
                                        strTotalRate
                                        );

                                    cliGroupDigitsWithTag(
                                        perfStats.IngressStats.PayloadTotalBytes,
                                        strPayloadTotal
                                        );

                                    cliGroupDigitsWithTag(
                                        perfStats.IngressStats.PayloadByteRate,
                                        strPayloadRate
                                        );

                                    /* Link Utilization was multiplied by 100 to capture
                                     * fraction of percent. Convert so that it displays
                                     * properly.
                                     */
                                    integer = (U32)perfStats.IngressStats.LinkUtilization / 100;
                                    fraction = (U32)perfStats.IngressStats.LinkUtilization % 100;

                                    /* Display Ingress statistics */
                                    fprintf(&(PtrSessionInfo->OutFileHandle),
                                        "%3d Ing: %6d.%02d%% %10s %10s/s %10s %10s/s %10d B\r\n",
                                        ptrPerfProp[count].PortNumber,
                                        integer,
                                        fraction,
                                        strTotalBytes,
                                        strTotalRate,
                                        strPayloadTotal,
                                        strPayloadRate,
                                        (U32)perfStats.IngressStats.PayloadAvgPerTlp
                                        );

                                    /*
                                     * Egress port
                                     */
                                    cliGroupDigitsWithTag(
                                        perfStats.EgressStats.PayloadByteRate,
                                        strPayloadRate
                                        );

                                    cliGroupDigitsWithTag(
                                        perfStats.EgressStats.TotalBytes,
                                        strTotalBytes
                                        );

                                    cliGroupDigitsWithTag(
                                        perfStats.EgressStats.PayloadTotalBytes,
                                        strPayloadTotal
                                        );

                                    cliGroupDigitsWithTag(
                                        perfStats.EgressStats.TotalByteRate,
                                        strTotalRate
                                        );

                                    /* Link Utilization was multiplied by 100 to capture
                                     * fraction of percent. Convert so that it displays
                                     * properly.
                                     */
                                    integer = (U32)perfStats.EgressStats.LinkUtilization / 100;
                                    fraction = (U32)perfStats.EgressStats.LinkUtilization % 100;

                                    /* Display Egress statistics */
                                    fprintf(&(PtrSessionInfo->OutFileHandle),
                                        "%3d Egr: %6d.%02d%% %10s %10s/s %10s %10s/s %10d B\r\n",
                                        ptrPerfProp[count].PortNumber,
                                        integer,
                                        fraction,
                                        strTotalBytes,
                                        strTotalRate,
                                        strPayloadTotal,
                                        strPayloadRate,
                                        (U32)perfStats.EgressStats.PayloadAvgPerTlp
                                        );
                                }
                                else
                                {
                                    fprintf(&(PtrSessionInfo->OutFileHandle), "Calc Stats Err:%d\r\n", status);
                                    cliStatus = CLI_STATUS_ERROR_PRINTED;
                                    /* Error so break out of loop displaying statistics */
                                    break;
                                }
                            }
                        }
                        else
                        {
                            /* We only display header once to facilitate importing data into spreadsheet */
                            if( firstTime == TRUE )
                            {
                                /* Display Raw data header */
                                fprintf(&(PtrSessionInfo->OutFileHandle), "Counters (Hex)\r\n");
                                fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader_long);
                                fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "%7s   %16s  %16s  %16s  %16s  %16s  %16s  %16s\r\n"
                                    "%7s   %16s  %16s  %16s  %16s  %16s  %16s  %16s\r\n",
                                    " ","Posted","Posted","Nonposted","NonPosted","Completn","Completn", " ",
                                    "Port","Headers","DWords","Headers","DWords","Headers","DWords","DLLPs"
                                    );
                                fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader_long);
                            }

                            /* Display Raw data */
                            for( count = 0; count < portsToDisplay; count++ )
                            {
                                fprintf(&(PtrSessionInfo->OutFileHandle),
                                        "%3d:Ing   %16llx  %16llx  %16llx  %16llx  %16llx  %16llx  %16llx\r\n",
                                        ptrPerfProp[count].PortNumber,
                                        ptrPerfProp[count].Counters.Ingress.PostedHeader,
                                        ptrPerfProp[count].Counters.Ingress.PostedDW,
                                        ptrPerfProp[count].Counters.Ingress.NonpostedHeader,
                                        ptrPerfProp[count].Counters.Ingress.NonpostedDW,
                                        ptrPerfProp[count].Counters.Ingress.CplHeader,
                                        ptrPerfProp[count].Counters.Ingress.CplDW,
                                        ptrPerfProp[count].Counters.Ingress.Dllp
                                        );
                                fprintf(&(PtrSessionInfo->OutFileHandle),
                                        "%3d:Egr   %16llx  %16llx  %16llx  %16llx  %16llx  %16llx  %16llx\r\n",
                                        ptrPerfProp[count].PortNumber,
                                        ptrPerfProp[count].Counters.Egress.PostedHeader,
                                        ptrPerfProp[count].Counters.Egress.PostedDW,
                                        ptrPerfProp[count].Counters.Egress.NonpostedHeader,
                                        ptrPerfProp[count].Counters.Egress.NonpostedDW,
                                        ptrPerfProp[count].Counters.Egress.CplHeader,
                                        ptrPerfProp[count].Counters.Egress.CplDW,
                                        ptrPerfProp[count].Counters.Egress.Dllp
                                        );
                            }
                        }

                        /* If looping forever then check if user has said to quit */
                        if( loopForever == TRUE )
                        {
                            if( pcieperfData.ExitCommand == TRUE )
                            {
                                /* Stop looping */
                                break;
                            }
                        }
                        else
                        {
                            /* If we are in a finite loop then decrement iterations */
                            iterations--;
                        }
                        /* Place a blank line in between iterations */
                        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n" );
                    }
                    else
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "Get Counters Err:%d\r\n", status);
                        cliStatus = CLI_STATUS_ERROR_PRINTED;
                        /* Error occurred stop looping */
                        break;
                    }

                    if( cliStatus != CLI_STATUS_SUCCESS )
                    {
                        break;
                    }
                    firstTime = FALSE;
                }

                /* Release memory after user elected to quit loop */
                if( loopForever == TRUE )
                {
                    /* User wants to exit */
                    /* terminate & delete thread that handled user input */
                    haliOsThreadTerminate(threadHdl );
                    haliOsThreadDelete(threadHdl );
                    /* release thread handle object */
                    haliOsReleaseObject( threadHdl );
                    /* Free stack */
                    free(ptrPcieperfThreadStk);
                }

                /* Free Performance data buffer */
                haliFree( ptrFirstPerfProp );
            }
            else
            {
                cliStatus = CLI_STATUS_INSUFF_MEM;
            }
        }
        else
        {
            /* pm option in command prompt contain only zero and hence it is invalid */
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }
    }

    return cliStatus;
}


/**
 *
 * @Name:   cliPciePortProp()
 *
 * @Description:    This command will display PCIe port
 *                  properties and remote DS property
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS        The function returned successfully
 * @retval CLI_INVALID_PARAMETER     Invalid parameter passed in
 *
 *****************************************************************************/
CLI_STATUS cliPciePortProp( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS        cliStatus = CLI_STATUS_SUCCESS;
    BOOL              allProp = FALSE;
    BOOL              specPort = FALSE;
    PMG_SW_PORT_PROP  portProp;
    PMG_STATUS        status;
    U8                params;
    U8                port;
    U8                portNum;
    U8                portCmd;
    U8                dsCmd = FALSE;
    U8                hostCmd = FALSE;
    U8                fabCmd = FALSE;
    U8                invalidChar;
    U8                retVal;
    U8                initPortNum;
    U8                endPortNum;
    U8                bitPos;
    U8                mptEpMask;
    U8                gdmaEpMask;
    U8                maxGdma;
    U8                minGdma;
    U32               devCount;
    PMG_SWITCH_ID     switchId;
    PMG_PORT_MASK_T( portMask );
    PMG_PORT_MASK_T( dsPortMask );

    /* Set default for total available ports */
    PMG_PORT_MASK_CLEAR_ALL( portMask );

    params = PtrSessionInfo->TokenInCmdRcd - 1;

    /* Parse user input*/
    if( params == 0 )
    {
        /* If no parameter is specified then set the flag to display all
           properties */
        allProp = TRUE;
    }
    else if( params == 2 )
    {
        portCmd = strncmp((const char *)(PtrSessionInfo->PtrCmdParams[1]), CLI_PCIE_PORT_PROP_PORTNUM_STRING,
                          sizeof(CLI_PCIE_PORT_PROP_PORTNUM_STRING)) == 0 ? TRUE : FALSE;

        if( portCmd == TRUE )
        {
            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                            (U32*)&portNum, &invalidChar);
            if( ( retVal == 1 ) && ( portNum < PMG_MAX_PORT ) )
            {
                /* When one specific port is specified, set the flag */
                specPort = TRUE;
            }
            else
            {
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
            }
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_SYNTAX;
        }
    }
    else if( params == 1 )
    {
         /* If ds or host or fab is specified, set the flags respectively */
         dsCmd = strncmp((const char *)(PtrSessionInfo->PtrCmdParams[1]), CLI_PCIE_PORT_PROP_DS_STRING,
                         sizeof(CLI_PCIE_PORT_PROP_DS_STRING)) == 0 ? TRUE : FALSE;

         hostCmd = strncmp((const char *)(PtrSessionInfo->PtrCmdParams[1]), CLI_PCIE_PORT_PROP_HOST_STRING,
                           sizeof(CLI_PCIE_PORT_PROP_HOST_STRING)) == 0 ? TRUE : FALSE;

         fabCmd = strncmp((const char *)(PtrSessionInfo->PtrCmdParams[1]), CLI_PCIE_PORT_PROP_FABRIC_STRING,
                           sizeof(CLI_PCIE_PORT_PROP_FABRIC_STRING)) == 0 ? TRUE : FALSE;

         if( ( dsCmd != TRUE ) && ( hostCmd != TRUE ) && ( fabCmd != TRUE ) )
         {
             cliStatus = CLI_STATUS_INVALID_PARAMETER;
         }
    }
    else if( params > 2 )
    {
        cliStatus = CLI_STATUS_INVALID_SYNTAX;
    }

    /* Parameter processing completed. Display port data according to the current
     * operating mode. */
    if (pmgiGetOperatingMode() == PMG_SW_MODE_SMART_SWITCH)
    {
        /* In smart switch mode, all port properties are readily accessible to
         * be displayed */
        if( ( specPort == TRUE ) || ( allProp == TRUE ) )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "%s\r\n"
                    "Port     GID     Type    Clock     MRR   MPS  MaxMPS    PCIe Link\r\n"
                    "%s\r\n", gPtrCliPrintHeader, gPtrCliPrintHeader);

            /* Set parameters to loop for all ports or only one port according to
               flags enabled */
            if( allProp == TRUE )
            {
                initPortNum = 0;
                endPortNum = PMG_MAX_PORT;
            }
            else
            {
                initPortNum = portNum;
                endPortNum = portNum + 1;
            }

            pmgiGetPortMask( PMG_PORT_MASK_FILTER_ENABLED, portMask );
            for( port = initPortNum; port < endPortNum; port++ )
            {
                /* If port is enabled or specific port is enabled get inside the
                   loop to display the properties */
                if( ( PMG_PORT_MASK_TEST( portMask, port ) ) || ( specPort == TRUE ) )
                {
                    status = pmgiQueryPortProp( port, &portProp );
                    if ( status != PMG_STATUS_SUCCESS )
                    {
                        /* This would only be displayed when one specific port is
                           to be displayed */
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                                "%4d   <DISABLED> (Err=%02Xh)\r\n", port, status);
                        continue;
                    }

                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "%3d %8.06Xh %7s %9s %5d %5d %6d    ",
                            port,
                            portProp.GID,
                            (portProp.Type == PMG_SW_PORT_TYPE_DS) ?       "  DS  " :
                              (portProp.Type == PMG_SW_PORT_TYPE_HOST) ?   " HOST " :
                              (portProp.Type == PMG_SW_PORT_TYPE_FABRIC) ? "FABRIC" :
                              "<N/A> ",
                            (portProp.ClockMode == PMG_PORT_CLOCK_MODE_COMMON) ? " COMMON " :
                              (portProp.ClockMode == PMG_PORT_CLOCK_MODE_SRIS) ? "  SRIS  " :
                              (portProp.ClockMode == PMG_PORT_CLOCK_MODE_SSC) ?  "  SSC   " :
                              (portProp.ClockMode == PMG_PORT_CLOCK_MODE_SRIS_SSC) ?  "SRIS+SSC" :
                              "   ??   ",
                            portProp.Pcie.MaxReadReqSize,
                            portProp.Pcie.MaxPayloadSize,
                            portProp.Pcie.MaxPayloadSupported
                            );
                    if( portProp.Pcie.LinkWidth == 0 )
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                                " --   / G%dx%d\r\n",
                                portProp.Pcie.MaxLinkSpeed,
                                portProp.Pcie.MaxLinkWidth
                                );
                    }
                    else
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                                "G%dx%d%s / G%dx%d\r\n",
                                portProp.Pcie.LinkSpeed,
                                portProp.Pcie.LinkWidth,
                                (portProp.Pcie.LinkWidth < 16) ? " " : "",
                                portProp.Pcie.MaxLinkSpeed,
                                portProp.Pcie.MaxLinkWidth
                                );
                    }
                }
            }
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n\n", gPtrCliPrintHeader);
        }

        if( ( dsCmd == TRUE ) || ( allProp == TRUE ) )
        {
            fprintf(
                &(PtrSessionInfo->OutFileHandle),
                "Downstream Ports\r\n"
                "%s\r\n"
                "                    Phys Slot   Device   Assigned\r\n"
                "Port    DS Buses     Number     Count    Host Port\r\n"
                "%s\r\n",
                gPtrCliPrintHeader, gPtrCliPrintHeader
                );

            pmgiGetPortMask( PMG_PORT_MASK_FILTER_DOWNSTREAM, portMask );
            for( port = 0; port < PMG_MAX_PORT; port++ )
            {
                /* Check mask for downstream ports */
                if( PMG_PORT_MASK_TEST( portMask, port ) )
                {
                    status = pmgiQueryPortProp( port, &portProp );
                    if( status != PMG_STATUS_SUCCESS )
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                                "%3d   <DISABLED> (Err=%02Xh)\r\n", port, status);
                        continue;
                    }

                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "%3d %5.02Xh->%.02Xh %8d %9d",
                            port,
                            portProp.u.Ds.GblBusSec, portProp.u.Ds.GblBusSub,
                            portProp.u.Ds.ChassisPhysSlotNum,
                            portProp.u.Ds.DevCount
                            );

                    // Only display HostPortNumber if host port domain is local switch domain since pcieportprop is for non-fabric display
                    if ((portProp.u.Ds.HostPortNum == PMG_DS_TO_HOST_UNASSIGNED) ||
                        (portProp.u.Ds.HostPortDomain != pmgiGetSwitchDomain()))
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "%10s\r\n", "--");
                    }
                    else
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                                "%10d\r\n", portProp.u.Ds.HostPortNum);
                    }
                }
            }
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n\n", gPtrCliPrintHeader);
        }

        if( ( hostCmd == TRUE ) || ( allProp == TRUE ) )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "Host Ports\r\n"
                    "%s\r\n"
                    "        Assigned   Virtual             Assigned   Assigned\r\n"
                    "Port   Global Bus   Slots   MPT  NT?   gDMA VF#   DS Ports\r\n"
                    "%s\r\n",
                    gPtrCliPrintHeader, gPtrCliPrintHeader
                    );

            pmgiGetPortMask( PMG_PORT_MASK_FILTER_HOST, portMask );
            for( port = 0; port < PMG_MAX_PORT; port++ )
            {
                /* Check mask for host ports */
                if( PMG_PORT_MASK_TEST( portMask, port ) )
                {
                    status = pmgiQueryPortProp( port, &portProp );
                    if( status != PMG_STATUS_SUCCESS )
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                                "%3d   <DISABLED> (Err=%02Xh)\r\n", port, status);
                        continue;
                    }

                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "%3d %8.02Xh %8d    ",
                            port,
                            portProp.u.Host.GblPciBus,
                            portProp.u.Host.VSlotCount
                            );

                    /* Display the MPT end points by parsing through the mask.
                     * MPT 0 is considered PF0 and 1-3 are considered VFs.
                     */
                    mptEpMask = portProp.u.Host.MptEpMask;
                    if( mptEpMask == 0 )
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "  - ");
                    }
                    else
                    {
                        for( bitPos = 0; bitPos < PMG_MPT_EP_MAX_COUNT; bitPos++ )
                        {
                            if( mptEpMask & (1 << bitPos) )
                            {
                                fprintf( &(PtrSessionInfo->OutFileHandle), " %s%d",
                                         (bitPos == 0) ? "PF" : "VF", bitPos );
                            }
                        }
                    }

                    /* Display Synthetic endpoints -NT */
                    fprintf(&(PtrSessionInfo->OutFileHandle),"   %c    ",
                            ((portProp.u.Host.Flags & PMG_HOST_PORT_FLAG_TWC) ? 'Y' : '-'));

                    /* Display Synthetic endpoints -gDMA */
                    if (portProp.u.Host.Flags & PMG_HOST_PORT_FLAG_GDMA)
                    {
                        gdmaEpMask = portProp.u.Host.GdmaEpMask;
                        minGdma = 0xFF;
                        maxGdma = 0xFF;
                        for( bitPos = 0; bitPos < (8 * sizeof(portProp.u.Host.GdmaEpMask)); bitPos++ )
                        {
                            if( gdmaEpMask & (1 << bitPos) )
                            {
                                maxGdma = bitPos;
                                if (minGdma == 0xFF)
                                {
                                    minGdma = bitPos;
                                }
                            }
                        }
                        if ((portProp.u.Host.Flags & PMG_HOST_PORT_FLAG_GDMA_MULT) &&
                            (minGdma != maxGdma))
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),"%4d-%d", minGdma, maxGdma);
                        }
                        else
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),"%5d ", minGdma);
                        }
                    }
                    else
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),"%6s", "---");
                    }
                    fprintf(&(PtrSessionInfo->OutFileHandle), "     ");

                    /* Display the assigned DS ports, wrapping if large number */
                    PMG_PORT_MASK_COPY( portProp.u.Host.DsPortMask, dsPortMask );
                    devCount = 0;
                    for( bitPos = 0; bitPos < PMG_MAX_PORT; bitPos++ )
                    {
                        if( PMG_PORT_MASK_TEST( dsPortMask, bitPos ) )
                        {
                            if ( (devCount > 0) && ((devCount % 8) == 0) )
                            {
                                fprintf( &(PtrSessionInfo->OutFileHandle), ",\r\n%49s", " " );
                            }
                            fprintf( &(PtrSessionInfo->OutFileHandle), "%s%d",
                                     ((devCount % 8) == 0) ? "" : ",", bitPos );
                            devCount++;
                        }
                    }
                    if( devCount == 0 )
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), " ---");
                    }
                    fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
                }
            }
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n\n", gPtrCliPrintHeader);
        }

        if( ( fabCmd == TRUE ) || ( allProp == TRUE ) )
        {
            /* Get the local domain and chip numbers */
            switchId = pmgiGetSwitchId();
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "Fabric Ports [Switch ID (Domain.Num) in Hex = %02x.%02x]\r\n"
                    "%s\r\n"
                    "          Peer      Peer   Valid ID\r\n"
                    "Port    Switch ID   Port   Exchange\r\n"
                    "%s\r\n",
                    switchId.u.DN.Domain, switchId.u.DN.Number,
                    gPtrCliPrintHeader, gPtrCliPrintHeader);

            pmgiGetPortMask( PMG_PORT_MASK_FILTER_FABRIC, portMask );

            if( PMG_PORT_MASK_TEST_ANY( portMask) == FALSE )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "  -- No ports configured as fabric --\r\n");
            }
            else
            {
                for( port = 0; port < PMG_MAX_PORT; port++ )
                {
                    /* Check mask for fabric ports */
                    if( PMG_PORT_MASK_TEST( portMask, port ) )
                    {
                        status = pmgiQueryPortProp( port, &portProp );
                        if( status != PMG_STATUS_SUCCESS )
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "%3d   <DISABLED> (Err=%02Xh)\r\n", port, status);
                            continue;
                        }

                        fprintf(&(PtrSessionInfo->OutFileHandle),
                                "%3d      %02x-%02x    %4d       %c\r\n",
                                port,
                                portProp.u.Fab.PeerID.u.DN.Domain,
                                portProp.u.Fab.PeerID.u.DN.Number,
                                portProp.u.Fab.PeerPort,
                                portProp.u.Fab.Valid ? 'Y' : 'N'
                                );
                    }
                }
            }
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
        }
    }
    else
    {
        /* In base mode, limited PMG API are available. Rather than returning
         * an operating mode error for this command, a reduced set of port
         * data is displayed instead. */
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "\r\n%s\r\n"
                 "Port     Type\r\n"
                 "%s\r\n",
                 gPtrCliPrintHeader, gPtrCliPrintHeader );

        devCount = 0;
        if( specPort == TRUE )
        {
            initPortNum = portNum;
            endPortNum = portNum + 1;
        }
        else
        {
            initPortNum = 0;
            endPortNum = PMG_MAX_PORT;
        }

        pmgiGetPortMask( PMG_PORT_MASK_FILTER_ENABLED, portMask );
        for( port = initPortNum; port < endPortNum; port++ )
        {
            /* Print only enabled ports */
            if( PMG_PORT_MASK_TEST( portMask, port ) == TRUE )
            {
                PMG_SW_PORT_TYPE type = pmgiGetPortType( port );

                if( (type != PMG_SW_PORT_TYPE_DISABLED) &&
                    (allProp == TRUE)   ||  (specPort == TRUE) ||
                    ( (dsCmd == TRUE)   &&  (type == PMG_SW_PORT_TYPE_DS) ) ||
                    ( (hostCmd == TRUE) &&  (type == PMG_SW_PORT_TYPE_HOST) ) )
                {
                    devCount++;
                    fprintf(&(PtrSessionInfo->OutFileHandle), "%3d      ", port);
                    switch( type )
                    {
                        case PMG_SW_PORT_TYPE_DS:
                            fprintf(&(PtrSessionInfo->OutFileHandle), "Downstream\r\n");
                            break;
                        case PMG_SW_PORT_TYPE_HOST:
                            fprintf(&(PtrSessionInfo->OutFileHandle), "Upstream\r\n");
                            break;
                        default:
                            /* No other type should occur in base mode */
                            fprintf(&(PtrSessionInfo->OutFileHandle), "[??Unknown??]\r\n");
                            break;
                    }
                }
            }
        } /* end for(port) */
        if (devCount == 0)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "  -- No port matching the input parameter exists --\r\n");
        }
    } /* end if (opMode) */
    return cliStatus;
}


/**
 *
 * @Name:   cliPcieHostView()
 *
 * @Description:    This command will display host view with
 *                  device information. Also support remote DS and remote Eps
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
CLI_STATUS cliPcieHostView( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS             cliStatus = CLI_STATUS_SUCCESS;
    PMG_DS_IO_DEVICE_LIST *ptrDevList = NULL;
    PMG_IO_DEVICE_PROP     devProp;
    PMG_SW_PORT_PROP       portProp;
    PMG_STATUS             status;
    U8                     port;
    U16                    devCount;
    U16                    maxDevCount = 1;
    U32                    structSize;
    PMG_PORT_MASK_T( portMask );

    if ( pmgiGetOperatingMode() == PMG_SW_MODE_BASE )
    {
        /* In base mode only a single host exists, so host visibility is
        * not applicable. */
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "Switch is in Base mode. Host visibility not supported.\r\n");
        return cliStatus;
    }

    /* Set default for total available ports */
    PMG_PORT_MASK_CLEAR_ALL( portMask );

    fprintf(&(PtrSessionInfo->OutFileHandle),
            "%s\r\n"
            " DS   Dev  Ven   Glbl                      Host   Host   Device\r\n"
            "Port  ID   ID    BDF        MPS      MRR   Port   BDF    State\r\n"
            "%s\r\n",
            gPtrCliPrintHeader, gPtrCliPrintHeader
            );

    /* Calculate maximum device count among all the ports, to be used for
     * allocating memory to query ds io device list
     */
    pmgiGetPortMask( PMG_PORT_MASK_FILTER_DOWNSTREAM, portMask );
    for( port = 0; port < PMG_MAX_PORT; port++ )
    {
        /* Check if it is a downstream port */
        if( PMG_PORT_MASK_TEST( portMask, port ) )
        {
            status = pmgiQueryPortProp( port, &portProp );
            if( status != PMG_STATUS_SUCCESS )
            {
                continue;
            }
            /* Update if new max device count */
            maxDevCount = MAX( maxDevCount, portProp.u.Ds.DevCount );
        }
    }

    /* Allocate memory for all devices. Space has to be allocated for max
     * downstream device count PMG_DS_IO_DEVICE_LIST has space for one.
     * We need to add space for the other devices.
     */
    structSize = sizeof( PMG_DS_IO_DEVICE_LIST ) + ( (maxDevCount - 1) * sizeof(U32));
    ptrDevList = haliMalloc( HALI_MEMORY_ID_IMEM, structSize );

    if( ptrDevList != NULL )
    {
        for( port = 0; port < PMG_MAX_PORT; port++ )
        {
            /* Check if it is a downstream port */
            if( PMG_PORT_MASK_TEST( portMask, port ) )
            {
                status = pmgiQueryPortProp( port, &portProp );
                if( status != PMG_STATUS_SUCCESS )
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             "%3d  -- <DISABLED> (status=%d) --\r\n", port, status);
                    continue;
                }

                /* If any devices, get list of endpoints */
                if( portProp.u.Ds.DevCount != 0 )
                {
                    memset( ptrDevList, 0, structSize );
                    status = pmgiQueryDsIoDeviceList( port, ptrDevList, structSize, FALSE );
                    if( status != PMG_STATUS_SUCCESS )
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                                "%3d  -- ERROR: Unable to get DS device list (status=%d) --\r\n",
                                port, status);
                        continue;
                    }
                }

                /* Handle no device or external switch with no endpoints */
                if( (portProp.u.Ds.DevCount == 0) || (ptrDevList->DevCount == 0) )
                {
                    /* No devices are present under the DS port */
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             "%3d %5s %4s %5s %10s %8s",
                             port, "--", "--", "--", "---", "--" );

                    // Only display HostPortNumber if host port domain is local switch domain since pciehostview is for non-fabric display
                    if( (portProp.u.Ds.HostPortNum != PMG_DS_TO_HOST_UNASSIGNED) &&
                        (portProp.u.Ds.HostPortDomain == pmgiGetSwitchDomain()))
                    {
                        fprintf( &(PtrSessionInfo->OutFileHandle), "%6d", portProp.u.Ds.HostPortNum );
                    }
                    else
                    {
                        fprintf( &(PtrSessionInfo->OutFileHandle), "%6s", "--" );
                    }

                    /* No device so blank host BDF & device state */
                    fprintf( &(PtrSessionInfo->OutFileHandle), "%7s %5s\r\n", "---", "--" );
                }
                else
                {
                    /* Display all endpoints */
                    for( devCount = 0; devCount < ptrDevList->DevCount; devCount++ )
                    {
                        status = pmgiQueryIoDeviceProp(ptrDevList->GID[devCount], &devProp);
                        if( status != PMG_STATUS_SUCCESS )
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "%3d  -- ERROR: Unable to get device %d properties (status=%d) --\r\n",
                                    port, devCount, status);
                            continue;
                        }

                        /* Display port number */
                        if (devCount == 0)
                        {
                            fprintf( &(PtrSessionInfo->OutFileHandle), "%3d ", port );
                        }
                        else
                        {
                            fprintf( &(PtrSessionInfo->OutFileHandle), "    " );
                        }

                        /* PCI ID, global BDF */
                        fprintf( &(PtrSessionInfo->OutFileHandle),
                                 "%6.04X %4.04X %02X:%02X.%X ",
                                 devProp.PciDevID, devProp.PciVenID,
                                 PCIE_TLP_RID_TO_BUS(devProp.GID),
                                 PCIE_TLP_RID_TO_DEVICE(devProp.GID),
                                 PCIE_TLP_RID_TO_FUNCTION(devProp.GID) );

                        /* PCIe MPS & MRR */
                        if( (devProp.Flags & PMG_IO_DEVICE_FLAGS_WORKING) &&
                            (devProp.PcieProp.MaxPayloadSize) &&
                            (devProp.PcieProp.MaxReadReqSize) )
                        {
                            fprintf( &(PtrSessionInfo->OutFileHandle),
                                     "%4dB/%4dB %4dB",
                                     devProp.PcieProp.MaxPayloadSize,
                                     devProp.PcieProp.MaxPayloadSupported,
                                     devProp.PcieProp.MaxReadReqSize );
                        }
                        else
                        {
                            // Don't display if in non-working state
                            fprintf( &(PtrSessionInfo->OutFileHandle),
                                     "%7s %8s ",
                                     "---", "--" );
                        }

                        /* Host assignment */
                        if( devProp.IsAssignedToHost )
                        {
                            /* Host properties & device state */
                            fprintf( &(PtrSessionInfo->OutFileHandle), "%5d  ", devProp.HostPortNum );
                            if (PCIE_TLP_RID_TO_BUS(devProp.HostTreeRID) == 0)
                            {
                                /* If bus is 0, host has not enumerated device yet */
                                fprintf( &(PtrSessionInfo->OutFileHandle), "  N/A    " );
                            }
                            else
                            {
                                fprintf( &(PtrSessionInfo->OutFileHandle),
                                         "%02X:%02X.%X  ",
                                         PCIE_TLP_RID_TO_BUS(devProp.HostTreeRID),
                                         PCIE_TLP_RID_TO_DEVICE(devProp.HostTreeRID),
                                         PCIE_TLP_RID_TO_FUNCTION(devProp.HostTreeRID) );
                            }
                        }
                        else
                        {
                            fprintf( &(PtrSessionInfo->OutFileHandle),
                                     "%5s %5s     ",
                                     "---", "--" );
                        }

                        // Device state
                        fprintf( &(PtrSessionInfo->OutFileHandle),
                                 "%s\r\n",
                                 (devProp.Flags & PMG_IO_DEVICE_FLAGS_ERR_STATE) ?
                                                          "Error/non-working" :
                                   (devProp.Flags & PMG_IO_DEVICE_FLAGS_RES_ERR) ?
                                                          "Resource assign error" :
                                   (devProp.Flags & PMG_IO_DEVICE_FLAGS_WORKING) ?
                                                          "Working" : "Unknown?" );
                    }
                }
            }
        }
    }
    else
    {
        cliStatus = CLI_STATUS_INSUFF_MEM;
    }

    /* Free device list buffer */
    if (ptrDevList != NULL)
    {
        haliFree(ptrDevList);
    }

    return cliStatus;
}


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
CLI_STATUS cliPcieSendMsg( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS            cliStatus = CLI_STATUS_SUCCESS;
    PMG_STATUS            status;
    U8                    retVal;
    U8                    invalidChar;
    U8                    currVal;
    U32                   payloadIndex;
    U32                   domain;
    U32                   msgType;
    U32                   msgTypeSpec;
    U32                   payloadSizeDw;
    U32                   allocLenDw = 0;
    PMG_SWITCH_ID         switchId;
    BOOL                  patternGen = FALSE;
    U32                   index;
    PTR_PMG_MCPU_MSG      ptrMcpuMsg;
    PTR_PMG_MCPU_MSG      ptrRspMsg;
    PTR_SM_API_CMD_RSP    ptrSmApiRsp;
    PTR_SMAPI_FW_VERSION  ptrFwRev;
    PTR_PMG_MCPU_MSG_API_CMD_RSP_HDR     ptrApiCmdRspHdr;

    if (pmgiGetOperatingMode() != PMG_SW_MODE_SMART_SWITCH)
    {
        /* The PMG API functions used by this command are not available
         * in base mode */
        return CLI_STATUS_INVALID_OP_MODE;
    }

        /* Parse command arguments */
    if( (PtrSessionInfo->TokenInCmdRcd < 5) )
    {
        cliStatus = CLI_STATUS_INVALID_SYNTAX;
    }
    else
    {
        retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%d%c",
                        &domain, &invalidChar);
        if( retVal == 1 )
        {
            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                            &msgType, &invalidChar);
            if( retVal == 1 )
            {
                retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[3], "%d%c",
                                &msgTypeSpec, &invalidChar);
                if( retVal == 1 )
                {
                    retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[4], "%d%c",
                                    &payloadSizeDw, &invalidChar);
                    if( retVal != 1 )
                    {
                        cliStatus = CLI_STATUS_INVALID_SYNTAX;
                    }
                }
                else
                {
                    cliStatus = CLI_STATUS_INVALID_SYNTAX;
                }
            }
            else
            {
                cliStatus = CLI_STATUS_INVALID_SYNTAX;
            }
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_SYNTAX;
        }
    }

    if( cliStatus == CLI_STATUS_SUCCESS )
    {
        /* If the message is an API command message then add one to the payload size
         * to account for the 1st dword being the message length
         */
        if( msgType == PMG_MCPU_MSG_TYPE_API )
        {
            allocLenDw = payloadSizeDw + 1;
        }
        else
        {
            allocLenDw = payloadSizeDw;
        }

        /* Check whether user provided payload matches payload size provided */
        if( (PtrSessionInfo->TokenInCmdRcd - 5) != payloadSizeDw )
        {
            if( (msgType == PMG_MCPU_MSG_TYPE_API) &&
                (msgTypeSpec == SMAPI_CMD_ECHO) )
            {
                /* The amount of provided payload does not match specified payload size
                   and the command is an Echo command so plan for pattern generation
                 */
                patternGen = TRUE;
            }
            else
            {
                /* Pattern generation is only supported with the Echo API command type message */
                cliStatus = CLI_STATUS_INVALID_SYNTAX;
            }
        }
    }

    if( cliStatus == CLI_STATUS_SUCCESS )
    {
        /* Allocate a message and gather any user provided payload */
        if( pmgiMcpuMsgAllocate(&ptrMcpuMsg, allocLenDw) == PMG_STATUS_SUCCESS )
        {
            if( patternGen == FALSE )
            {
                /* Gather the payload (series of 32-bit dwords) */
                for( currVal = 0; currVal < payloadSizeDw; currVal++ )
                {
                    /* If an API command message type then skip the first payload dword
                     * since it needs to be the message length
                     */
                    if( msgType == PMG_MCPU_MSG_TYPE_API )
                    {
                        payloadIndex = currVal + 1;
                    }
                    else
                    {
                        payloadIndex = currVal;
                    }
                    retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[currVal + 5], "%x",
                                    &(ptrMcpuMsg->MsgPayload[payloadIndex]));
                }
            }
        }
        else
        {
            cliStatus = CLI_STATUS_INSUFF_MEM;
        }
    }

    if( cliStatus == CLI_STATUS_SUCCESS )
    {
        /* Register with the MCPU messaging feature to obtain a handle for sending messages
         * (it allows the response message to be associated with our call to the send message API).
         * Note that this could just be done once at start of day if we were sending messages from
         * say a worker thread but here we are choosing to register and unregister our handle with
         * each invocation of this command.  This allows for sending MCPU messages via the CLI from
         * more than one source at a time (say multiple telnet sessions).
         */
        ptrMcpuMsg->McpuMsgHdl = pmgiMcpuMsgRegister();
        if( ptrMcpuMsg->McpuMsgHdl == NULL )
        {
            cliStatus = CLI_STATUS_INSUFF_MEM;
        }
    }

    if( cliStatus == CLI_STATUS_SUCCESS )
    {
        /* Start populating the message struct */
        ptrMcpuMsg->MsgType = (PMG_MCPU_MSG_TYPE)msgType;
        ptrMcpuMsg->MsgTypeSpec.Word = (U16)msgTypeSpec;

        /* Populate the source address descriptor */
        ptrMcpuMsg->SrcAddr.AddrType = PMG_MCPU_MSG_ADDRESS_TYPE_PCIE;

        /* Get the local domain number */
        switchId = pmgiGetSwitchId();
        ptrMcpuMsg->SrcAddr.Domain = switchId.u.DN.Domain;

        /* SrcAddr.Id is supposed to be source bus number.
         * Not sure how this would be used other than 0.
         */
        ptrMcpuMsg->SrcAddr.Id = 0;

        /* If supporting more than one Atlas in a domain then
         * SrcAddr.TypeSpecific would be switchId.u.DN.Number;
         */
        ptrMcpuMsg->SrcAddr.TypeSpecific = 0;

        /* Populate the destination address descriptor */
        ptrMcpuMsg->DestAddr.AddrType = PMG_MCPU_MSG_ADDRESS_TYPE_PCIE;
        ptrMcpuMsg->DestAddr.Domain = domain;

        /* DestAddr.Id would be a destination bus number if multiple Atlases per domain */
        ptrMcpuMsg->DestAddr.Id = 0;

        /* DestAddr.TypeSpecific would be a destination switch number if
         * multiple Atlases per domain
         */
        ptrMcpuMsg->DestAddr.TypeSpecific = 0;

        ptrMcpuMsg->MsgPayloadLenDw = allocLenDw;

        /* NOTE: ptrMsgMsg->PtrRspMsg will contain the response message.  The PMG
         * module will allocate the memory for the response when it arrives
         * (since that is when the response size is known).  We will be responsible for
         * free'ing the response message memory when we are done with it.  Use
         * Flags.ResponseExpected=TRUE to cause the send message API to block waiting
         * for a response.
         */
        ptrMcpuMsg->Flags.ResponseExpected = TRUE;

        /* Wait up to 5 seconds for the response to come back. */
        ptrMcpuMsg->TimeoutMs = 5000;

        /* If this is an API comamnd message then the message length is
         * also the 1st dword of payload
         */
        if( msgType == PMG_MCPU_MSG_TYPE_API )
        {
            ptrMcpuMsg->MsgPayload[0] = allocLenDw;
        }

        fprintf(&(PtrSessionInfo->OutFileHandle),
                "Sending message to domain %d with msgType=%d, msgTypeSpec=%d, length=%d dwords\r\n",
                domain, msgType, msgTypeSpec, allocLenDw);

        if( patternGen == TRUE )
        {
            /* Start index at one since we only do pattern generation for Echo API command
             * type messages and those have the message length as the first dword.
             * Create a pattern with the payload offset in the lower 16-bits of each dword
               and the payload offset MOD 16 in each nibble of the upper 16-bits.
             */
            for( index = 1; index < payloadSizeDw + 1; index++ )
            {
                ptrMcpuMsg->MsgPayload[index] = ( ( (U32)(index % 0x10) << 28 ) |
                                                  ( (U32)(index % 0x10) << 24 ) |
                                                  ( (U32)(index % 0x10) << 20 ) |
                                                  ( (U32)(index % 0x10) << 16 ) |
                                                  ( (U16)index << 0 ) );
            }
        }

        if( allocLenDw > 0 )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "Message Payload:\r\n");
            cliOutputHexDwords(PtrSessionInfo, &(ptrMcpuMsg->MsgPayload[0]), DWORDS_TO_BYTES(allocLenDw));
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
        }
        else
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "No message payload, sending header only\r\n");
        }

        /* Send message.  The call will block until a response is received. */
        fprintf(&(PtrSessionInfo->OutFileHandle), "Sending message...\r\n");
        status = pmgiSendMcpuMsg(ptrMcpuMsg);
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nDone.  Result Status: %d\r\n", (U8)status);

        if( status == PMG_STATUS_SUCCESS )
        {
            ptrRspMsg = ptrMcpuMsg->PtrRspMsg;

            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "\r\nMCPU message response received\r\n"
                    "** Message (Len=%d, MsgType=%x, MsgTypeSpec=%x)\r\n",
                    ptrRspMsg->MsgPayloadLenDw, ptrRspMsg->MsgType,
                    ptrRspMsg->MsgTypeSpec.Word);

            fprintf(&(PtrSessionInfo->OutFileHandle), "Message Payload:\r\n");

            for( index = 0; index < ptrRspMsg->MsgPayloadLenDw; index++ )
            {
                if( !(index & 0x3) )
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
                }
                fprintf(&(PtrSessionInfo->OutFileHandle), " %08x ", ptrRspMsg->MsgPayload[index]);
            }
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");

            if( ptrRspMsg->MsgType == PMG_MCPU_MSG_TYPE_API )
            {
                ptrApiCmdRspHdr = (PTR_PMG_MCPU_MSG_API_CMD_RSP_HDR)&(ptrRspMsg->MsgPayload[0]);
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "API Msg Type - command status=0x%x\r\n", ptrApiCmdRspHdr->Status);
            }

            if( (ptrRspMsg->MsgType == PMG_MCPU_MSG_TYPE_API) &&
                (ptrRspMsg->MsgTypeSpec.Api.MsgCmd == SMAPI_CMD_FW_REV) )
            {
                ptrSmApiRsp = (PTR_SM_API_CMD_RSP)&(ptrRspMsg->MsgPayload[0]);
                ptrFwRev    = (PTR_SMAPI_FW_VERSION)ptrSmApiRsp->Payload;
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "Remote switch is running firmware version %d.%d.%d.%d\r\n",
                        ptrFwRev->FwVer.Field.Major,
                        ptrFwRev->FwVer.Field.Minor,
                        ptrFwRev->FwVer.Field.Unit,
                        ptrFwRev->FwVer.Field.Dev);
            }

            /* We are responsible for freeing the memory allocated by PMG for the response
             * so do that now.  The message itself will be freed below.
             */
            pmgiMcpuMsgFree(ptrMcpuMsg->PtrRspMsg);
        }

        /* We are done with the message so it can be free'd now.
         * We also first unregister our MCPU messaging handle.  In a typical worker
         * thread the handle would likely remain allocated for the life of the thread
         * but for CLI purposes we are choosing to register/unregister for each
         * invocation of the CLI command.
         */
        pmgiMcpuMsgUnRegister(ptrMcpuMsg->McpuMsgHdl);
        pmgiMcpuMsgFree( ptrMcpuMsg );
    }

    return cliStatus;
}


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
CLI_STATUS cliPcieSwitchInfo( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U8              stnIdx;
    U8              stnQuad;
    CLI_STATUS      cliStatus = CLI_STATUS_SUCCESS;
    PMG_STATUS      status;
    PMG_SWITCH_PROP swProp;

    if (pmgiGetOperatingMode() != PMG_SW_MODE_SMART_SWITCH)
    {
        /* The PMG API functions used by this command are not available
         * in base mode */
        return CLI_STATUS_INVALID_OP_MODE;
    }

    status = pmgiQuerySwitchProp( &swProp );
    if (status != PMG_STATUS_SUCCESS)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "ERROR: Failed to get switch properties, status=%02d\r\n", status);
        cliStatus = CLI_STATUS_FAILED;
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nSwitch Properties\r\n"
                "-----------------\r\n"
                "Switch ID   : %04X\r\n"
                "Chip Type   : %04X rev %02X (ID=%04X)\r\n"
                "Act Stn Cnt : %d (%X lanes)\r\n"
                "Option Flags: %04Xh (",
                swProp.SwitchID.u.ID,
                swProp.ChipType, swProp.ChipRev, swProp.ChipID,
                swProp.StnCount, swProp.ChipID,
                swProp.Flags);

        /* Display any flags */
        fprintf( &(PtrSessionInfo->OutFileHandle), "%s",
                 (swProp.Flags & PMG_SW_PROP_FLAG_FORCE_NON_RLUT_MODE) ? " <Force Non-RLUT mode>" : "" );
        fprintf( &(PtrSessionInfo->OutFileHandle), "%s",
                 (swProp.Flags & PMG_SW_PROP_FLAG_HICUP_MSG_DISABLE) ? " <Disable HICUP messaging>" : "" );
        fprintf( &(PtrSessionInfo->OutFileHandle), "%s",
                 (swProp.Flags & PMG_SW_PROP_FLAG_SINGLE_MPT_MODE) ? " <Single MPT mode>" : "" );
        fprintf( &(PtrSessionInfo->OutFileHandle), "%s",
                 (swProp.Flags & PMG_SW_PROP_FLAG_VDSP_MAPPING) ? " <vDSP mapping support>" : "" );
        fprintf( &(PtrSessionInfo->OutFileHandle), "%s",
                 (swProp.Flags & PMG_SW_PROP_FLAG_PTP_MODE) ? " <Peer To Peer mode>" : "" );
        fprintf( &(PtrSessionInfo->OutFileHandle), "%s",
                 (swProp.Flags == PMG_SW_PROP_FLAG_NONE) ? " <None>" : "" );
        fprintf( &(PtrSessionInfo->OutFileHandle), " )\r\n\n" );

        /* Display host port configuration for MPT PF in mfg xml */
        fprintf( &(PtrSessionInfo->OutFileHandle), "MPT PF host port configuration in mfg xml: ");
        if (swProp.MptPfHostPortNum == PMG_MAX_PORT)
        {
            fprintf( &(PtrSessionInfo->OutFileHandle), "Not configured/invalid.\r\n" );
            fprintf( &(PtrSessionInfo->OutFileHandle), "                                           ");
            fprintf( &(PtrSessionInfo->OutFileHandle), "MPT PF assignment will follow default logic.\r\n\n" );
        }
        else
        {
            fprintf( &(PtrSessionInfo->OutFileHandle), "%u\r\n\n", swProp.MptPfHostPortNum );
        }

        fprintf(&(PtrSessionInfo->OutFileHandle),
                "          Port     Port\r\n"
                "Station   Count   Config\r\n"
                "-----------------------------------------\r\n");
        for (stnIdx = 0; stnIdx < PMG_MAX_STN; stnIdx++)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "%4d  %7d      ",
                    stnIdx, swProp.Stn[stnIdx].ActivePortCount);
            if (swProp.Stn[stnIdx].Config == PMG_ATLAS_STN_CFG_DISABLED)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), " -X-  (DISABLED)\r\n");
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "%04Xh (", swProp.Stn[stnIdx].Config);

                /* Station config made up of 4 quad configs */
                for (stnQuad = 0; stnQuad < 4; stnQuad++)
                {
                    switch ( (swProp.Stn[stnIdx].Config >> (stnQuad * 4)) & 0x7 )
                    {
                        // x16 & x8 are special cases where a single quad covers more than 4 ports/lanes
                        case PMG_ATLAS_STN_QUAD_CFG_x16:
                            if (stnQuad == 0)
                            {
                                fprintf(&(PtrSessionInfo->OutFileHandle), "x16");
                            }
                            break;

                        case PMG_ATLAS_STN_QUAD_CFG_x8:
                            if ((stnQuad == 0) || (stnQuad == 2))
                            {
                                fprintf(&(PtrSessionInfo->OutFileHandle), "x8");
                            }
                            break;

                        case PMG_ATLAS_STN_QUAD_CFG_x4:
                            fprintf(&(PtrSessionInfo->OutFileHandle), "x4");
                            break;

                        case PMG_ATLAS_STN_QUAD_CFG_x2x2:
                            fprintf(&(PtrSessionInfo->OutFileHandle), "x2x2");
                            break;

                        case PMG_ATLAS_STN_QUAD_CFG_x2x1x1:
                            fprintf(&(PtrSessionInfo->OutFileHandle), "x2x1x1");
                            break;

                        case PMG_ATLAS_STN_QUAD_CFG_x1x1x1x1:
                            fprintf(&(PtrSessionInfo->OutFileHandle), "x1x1x1x1");
                            break;

                        case PMG_ATLAS_STN_QUAD_CFG_x1x1x2:
                            fprintf(&(PtrSessionInfo->OutFileHandle), "x1x1x2");
                            break;

                        default:
                            fprintf(&(PtrSessionInfo->OutFileHandle), "--INVALID--");
                            break;
                    }
                }
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        ")%s\r\n",
                        (swProp.Stn[stnIdx].Flags & PMG_SW_STN_FLAG_DS_DPR_ENABLED) ?
                            " [DPR enabled]" : "");
            }
        }
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
    }

    return cliStatus;
}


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
CLI_STATUS cliPcieDsBindingToVdsp( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    PMG_STATUS                            pmgStatus;
    U8                                    retVal;
    U8                                    invalidChar;
    U8                                    pDSPPort;
    U8                                    hostPort;
    U8                                    vDSPId;
    U8                                    bindRule;
    SM_API_INTF_CMD_REQ                   smApiIntfCmdReq = {0};
    CLI_STATUS                            cliStatus = CLI_STATUS_SUCCESS;
    PTR_SMAPI_CMD_REQ_GET_SW_ATTR         ptrSwAttrReq  = NULL;
    PTR_SMAPI_CMD_REQ_GET_HOST_INFO       ptrHostInfoReq = NULL;
    PTR_SMAPI_CMD_REQ_GET_VDSP_MAP_ENTRY  ptrVdspMappingReq = NULL;
    PTR_SMAPI_CMD_REQ_BIND_DS_TO_VDSP     ptrBindDsToVdspReq = NULL;

    if (pmgiGetOperatingMode() != PMG_SW_MODE_SMART_SWITCH)
    {
        /* The PMG API functions used by this command are not available
         * in base mode */
        return CLI_STATUS_INVALID_OP_MODE;
    }

    /* Parse command arguments */
    if( (PtrSessionInfo->TokenInCmdRcd != 5) )
    {
        cliStatus = CLI_STATUS_INVALID_SYNTAX;
    }
    else
    {
        retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%x%c",
                        (U32*)&vDSPId, &invalidChar);
        if (retVal == 1)
        {
            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%x%c",
                            (U32*)&pDSPPort, &invalidChar);
            if(( retVal == 1 ) && ( pDSPPort < PMG_MAX_PORT ))
            {
                retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[3], "%x%c",
                                (U32*)&hostPort, &invalidChar);
                if(( retVal == 1 ) && ( hostPort < PMG_MAX_PORT ))
                {
                    retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[4], "%x%c",
                                    (U32*)&bindRule, &invalidChar);
                    if(( retVal != 1 ) || ( bindRule >= SMAPI_EP_ASSIGN_NUM_TYPES ))
                    {
                         cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    }
                }
                else
                {
                    cliStatus = CLI_STATUS_INVALID_PARAMETER;
                }
            }
            else
            {
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
            }
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }
    }

    if( cliStatus == CLI_STATUS_SUCCESS )
    {
        smApiIntfCmdReq.CliDebug = TRUE;
        smApiIntfCmdReq.TransRspHdrLenBytes = smApiIntfCmdReq.TransMaxPayloadBytes = 0;
        smApiIntfCmdReq.smApiSendRspCbFunc = NULL;
        smApiIntfCmdReq.Context = NULL;

        /* Get Switch Attributes */
        ptrSwAttrReq = (SMAPI_CMD_REQ_GET_SW_ATTR*)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_CMD_REQ_GET_SW_ATTR));
        if ( ptrSwAttrReq == NULL )
        {
            return CLI_STATUS_INSUFF_MEM;
        }

        memset(ptrSwAttrReq, 0, sizeof(SMAPI_CMD_REQ_GET_SW_ATTR));
        memcpy(&(ptrSwAttrReq->SwitchId), pmgiGetSwitchIdAddr(), sizeof(SMAPI_SWITCH_ID));

        /* SM "Get SW attribute" command */
        smApiIntfCmdReq.CmdId = SMAPI_CMD_GET_SW_ATTR;
        smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_CMD_REQ_GET_SW_ATTR);
        pmgStatus = smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrSwAttrReq);

        /* Free the memory resource of ptrSwAttrReq */
        haliFree(ptrSwAttrReq);

        if (pmgStatus != PMG_STATUS_SUCCESS)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: Get Switch Attributes failed (status=%d) when binding to vDSP\r\n",
                    pmgStatus);
            return CLI_STATUS_FAILED;
        }

        /* Get Host Information */
        ptrHostInfoReq = (SMAPI_CMD_REQ_GET_HOST_INFO*)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_CMD_REQ_GET_HOST_INFO));
        if ( ptrHostInfoReq == NULL )
        {
            return CLI_STATUS_INSUFF_MEM;
        }

        memset(ptrHostInfoReq, 0, sizeof(SMAPI_CMD_REQ_GET_HOST_INFO));
        //ptrHostInfoReq->HpSwitchId = pmgiGetSwitchId();
        memcpy(&(ptrHostInfoReq->HpSwitchId), pmgiGetSwitchIdAddr(), sizeof(SMAPI_SWITCH_ID));
        ptrHostInfoReq->HostPortNum = hostPort;
        /* SM "Get Host Info" command */
        smApiIntfCmdReq.CmdId = SMAPI_CMD_GET_HOST_INFO;
        smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_CMD_REQ_GET_HOST_INFO);
        pmgStatus = smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrHostInfoReq);

        /* Free the memory resource of ptrHostInfoReq */
        haliFree(ptrHostInfoReq);

        if (pmgStatus != PMG_STATUS_SUCCESS)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: Get Host Information failed (status=%d) when binding to vDSP\r\n",
                    pmgStatus);
            return CLI_STATUS_FAILED;
        }

        /* Get vDSP mapping entry information */
        ptrVdspMappingReq = (SMAPI_CMD_REQ_GET_VDSP_MAP_ENTRY*)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_CMD_REQ_GET_VDSP_MAP_ENTRY));
        if ( ptrVdspMappingReq == NULL )
        {
            return CLI_STATUS_INSUFF_MEM;
        }

        memset(ptrVdspMappingReq, 0, sizeof(SMAPI_CMD_REQ_GET_VDSP_MAP_ENTRY));

        ptrVdspMappingReq->PortHostGID.u.GID.SwitchNum = pmgiGetSwitchNumber();
        ptrVdspMappingReq->PortHostGID.u.GID.Domain = pmgiGetSwitchDomain();
        ptrVdspMappingReq->PortHostGID.u.GID.DevIden.port = hostPort;
        ptrVdspMappingReq->VdspIndex = 0x0;

        /* SM "Get vDSP mapping entry information" command */
        smApiIntfCmdReq.CmdId = SMAPI_CMD_GET_VDSP_MAPPING;
        smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_CMD_REQ_GET_VDSP_MAP_ENTRY);
        pmgStatus = smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrVdspMappingReq);

        /* Free the memory resource of ptrVdspMappingReq */
        haliFree(ptrVdspMappingReq);

        if (pmgStatus != PMG_STATUS_SUCCESS)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: Get vDSP mapping entry failed (status=%d) when binding to vDSP\r\n",
                    pmgStatus);
            return CLI_STATUS_FAILED;
        }

        ptrBindDsToVdspReq = (SMAPI_CMD_REQ_BIND_DS_TO_VDSP*)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_CMD_REQ_BIND_DS_TO_VDSP));
        if ( ptrBindDsToVdspReq == NULL )
        {
            return CLI_STATUS_INSUFF_MEM;
        }

        memset(ptrBindDsToVdspReq, 0, sizeof(SMAPI_CMD_REQ_BIND_DS_TO_VDSP));
        ptrBindDsToVdspReq->PortDsGID.u.GID.SwitchNum = pmgiGetSwitchNumber();
        ptrBindDsToVdspReq->PortDsGID.u.GID.Domain = pmgiGetSwitchDomain();
        ptrBindDsToVdspReq->PortDsGID.u.GID.DevIden.port = pDSPPort;

        ptrBindDsToVdspReq->PortHostGID.u.GID.SwitchNum = pmgiGetSwitchNumber();
        ptrBindDsToVdspReq->PortHostGID.u.GID.Domain = pmgiGetSwitchDomain();
        ptrBindDsToVdspReq->PortHostGID.u.GID.DevIden.port = hostPort;

        ptrBindDsToVdspReq->vDSPId = vDSPId;
        ptrBindDsToVdspReq->EpAssign = (SMAPI_EP_ASSIGN_RULE)bindRule;

        /* SM "Bind vDSP" command*/
        smApiIntfCmdReq.CmdId = SMAPI_CMD_BIND_VDSP;
        smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_CMD_REQ_BIND_DS_TO_VDSP);
        pmgStatus = smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrBindDsToVdspReq);

        /* Free the memory resource of ptrBindDsToVdspReq */
        haliFree(ptrBindDsToVdspReq);

        if (pmgStatus == PMG_STATUS_IN_USE)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: DS port %d is already bound. Must unbind from host first.\r\n",
                    pDSPPort);
            cliStatus = CLI_STATUS_IN_USE;
        }
        else if (pmgStatus == PMG_STATUS_INVALID_VDSP)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: vDSP Id %d is invalid.\r\n",
                    vDSPId);
            cliStatus = CLI_STATUS_INVALID_PORT;
        }
        else if (pmgStatus == PMG_STATUS_INVALID_PORT)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: DS port %d or host port %d is invalid.\r\n",
                    pDSPPort, hostPort);
            cliStatus = CLI_STATUS_INVALID_PORT;
        }
        else if (pmgStatus != PMG_STATUS_SUCCESS)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: DS port %d binding to vDSP %d in host domain with host port %d failed (status=%d)\r\n",
                    pDSPPort, vDSPId, hostPort, pmgStatus);
            cliStatus = CLI_STATUS_FAILED;
        }
        else
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "DS port %d is successfully bound to vDSP %d in host domain with Host port %d\r\n",
                    pDSPPort, vDSPId, hostPort);
        }
    }

    return cliStatus;
}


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
CLI_STATUS cliPcieVdspUnbind( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    PMG_STATUS                      pmgStatus;
    U8                              retVal;
    U8                              invalidChar;
    U8                              hostPort;
    U8                              vDSPId;
    U8                              unbindRule;
    CLI_STATUS                      cliStatus = CLI_STATUS_SUCCESS;
    SM_API_INTF_CMD_REQ             smApiIntfCmdReq = {0};
    PTR_SMAPI_CMD_REQ_UNBIND_VDSP  ptrUnbindDSPReq = NULL;


    if (pmgiGetOperatingMode() != PMG_SW_MODE_SMART_SWITCH)
    {
        /* The PMG API functions used by this command are not available
         * in base mode */
        return CLI_STATUS_INVALID_OP_MODE;
    }

    /* Parse command arguments */
    if( (PtrSessionInfo->TokenInCmdRcd != 4) )
    {
        cliStatus = CLI_STATUS_INVALID_SYNTAX;
    }
    else
    {
        retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%x%c",
                        (U32*)&vDSPId, &invalidChar);
        if (retVal == 1)
        {
            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%x%c",
                            (U32*)&hostPort, &invalidChar);
            if ((retVal == 1) && (hostPort < PMG_MAX_PORT))
            {
                retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[3], "%x%c",
                                (U32*)&unbindRule, &invalidChar);
            }
            else
            {
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
            }
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }
    }

    if( cliStatus == CLI_STATUS_SUCCESS )
    {

        smApiIntfCmdReq.CliDebug = TRUE;
        smApiIntfCmdReq.TransRspHdrLenBytes = smApiIntfCmdReq.TransMaxPayloadBytes = 0;
        smApiIntfCmdReq.smApiSendRspCbFunc = NULL;
        smApiIntfCmdReq.Context = NULL;

        ptrUnbindDSPReq = (SMAPI_CMD_REQ_UNBIND_VDSP*)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_CMD_REQ_UNBIND_VDSP));
        if ( ptrUnbindDSPReq == NULL )
        {
            return CLI_STATUS_INSUFF_MEM;
        }

        memset(ptrUnbindDSPReq, 0, sizeof(SMAPI_CMD_REQ_UNBIND_VDSP));
        ptrUnbindDSPReq->PortHostGID.u.GID.SwitchNum = pmgiGetSwitchNumber();
        ptrUnbindDSPReq->PortHostGID.u.GID.Domain = pmgiGetSwitchDomain();
        ptrUnbindDSPReq->PortHostGID.u.GID.DevIden.port = hostPort;

        ptrUnbindDSPReq->vDSPId = vDSPId;
        ptrUnbindDSPReq->EpAssign = (SMAPI_EP_ASSIGN_RULE)unbindRule;

        /* SM "Unbind vDSP" command*/
        smApiIntfCmdReq.CmdId = SMAPI_CMD_UNBIND_VDSP;
        smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_CMD_REQ_UNBIND_VDSP);
        pmgStatus = smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrUnbindDSPReq);
        /* Free the memory resource of ptrUnbindDSPReq */
        haliFree(ptrUnbindDSPReq);

        if (pmgStatus == PMG_STATUS_PENDING)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "Unbinding port from vDSP %d in host port %d is pending\r\n",
                     vDSPId, hostPort);
        }
        else if (pmgStatus != PMG_STATUS_SUCCESS)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: Unbinding port from vDSP %d in host port %d failed (status=%d)\r\n",
                     vDSPId, hostPort, pmgStatus);
            cliStatus = CLI_STATUS_FAILED;
        }
        else
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "DS port below vDSP %d is successfully unbound from the Host port %d\r\n",
                    vDSPId, hostPort);
        }
    }

    return cliStatus;
}


/**
 *
 * @Name:   cliPcieDsAssignToHost()
 *
 * @Description:    This command will assign a Downstream port to a host port
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS           The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAMETER If parameters parsing/checks failed
 * @retval CLI_STATUS_INVALID_OP_MODE   Invalid Operation Mode
 * @retval CLI_STATUS_IN_USE            If DS Port is already assigned
 * @retval CLI_STATUS_FAILED            Operation Failed
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliPcieDsAssignToHost( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    PMG_STATUS pmgStatus;
    U8         retVal;
    U8         invalidChar;
    U32        dsPort;
    U32        hostPort;

    if (pmgiGetOperatingMode() != PMG_SW_MODE_SMART_SWITCH)
    {
        /* The PMG API functions used by this command are not available
         * in base mode */
        return CLI_STATUS_INVALID_OP_MODE;
    }

    /* Parse command arguments */
    if( (PtrSessionInfo->TokenInCmdRcd < 3) )
    {
        cliStatus = CLI_STATUS_INVALID_SYNTAX;
    }
    else
    {
        retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%d%c",
                        (U32*)&dsPort, &invalidChar);
        if(( retVal == 1 ) && ( dsPort < PMG_MAX_PORT ))
        {
            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                            (U32*)&hostPort, &invalidChar);
            if(( retVal != 1 ) || ( hostPort >= PMG_MAX_PORT ))
            {
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
            }
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }
    }

    if( cliStatus == CLI_STATUS_SUCCESS )
    {
        pmgStatus = pmgiDsPortAssignToHost( (U8)dsPort, (U8)hostPort );
        if (pmgStatus == PMG_STATUS_IN_USE)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: DS port %d already assigned. Must release from host first.\r\n",
                    dsPort);
        }
        else if (pmgStatus != PMG_STATUS_SUCCESS)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: DS port %d assign --> Host %d failed (status=%d)\r\n",
                    dsPort, hostPort, pmgStatus);
        }
        else
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "DS port %d successfully assigned --> Host %d\r\n",
                    dsPort, hostPort);
        }
    }

    return cliStatus;
}


/**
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
CLI_STATUS cliPcieDsRelease( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    PMG_STATUS pmgStatus;
    U8         retVal;
    U8         invalidChar;
    U32        dsPort;

    if (pmgiGetOperatingMode() != PMG_SW_MODE_SMART_SWITCH)
    {
        /* The PMG API functions used by this command are not available
         * in base mode */
        return CLI_STATUS_INVALID_OP_MODE;
    }

    /* Parse command arguments */
    if( (PtrSessionInfo->TokenInCmdRcd < 2) )
    {
        cliStatus = CLI_STATUS_INVALID_SYNTAX;
    }
    else
    {
        retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%d%c",
                        (U32*)&dsPort, &invalidChar);
        if(( retVal != 1 ) || ( dsPort >= PMG_MAX_PORT ))
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }
    }

    if( cliStatus == CLI_STATUS_SUCCESS )
    {
        pmgStatus = pmgiDsPortRelease( (U8)dsPort );
        if (pmgStatus != PMG_STATUS_SUCCESS)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: DS port %d release failed (status=%d)\r\n",
                    dsPort, pmgStatus);
        }
        else
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "DS port %d successfully released from Host\r\n",
                    dsPort);
        }
    }

    return cliStatus;
}


/**
 *
 * @Name:   cliPcieFabricView()
 *
 * @Description:    This command will display fabric port information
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
CLI_STATUS cliPcieFabricView( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U8               port;
    CLI_STATUS       cliStatus = CLI_STATUS_SUCCESS;
    PMG_STATUS       status;
    PMG_SWITCH_ID    switchId;
    PMG_SW_PORT_PROP portProp;
    PMG_PORT_MASK_T( portMask );

    /* Set default for total available ports */
    PMG_PORT_MASK_CLEAR_ALL( portMask );

    if (pmgiGetOperatingMode() != PMG_SW_MODE_SMART_SWITCH)
    {
        /* The PMG API functions used by this command are not available
         * in base mode */
        return CLI_STATUS_INVALID_OP_MODE;
    }

    switchId = pmgiGetSwitchId();
    pmgiGetPortMask( PMG_PORT_MASK_FILTER_FABRIC, portMask );

    if( PMG_PORT_MASK_TEST_ANY( portMask) == FALSE )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "  -- No ports configured as fabric --\r\n");
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "Fabric Ports [Switch ID (Domain.Num) in Hex = %02x.%02x]\r\n"
            "%s\r\n"
            "         Peer      Peer   Valid ID\r\n"
            "Port   Switch ID   Port   Exchange\r\n"
            "%s\r\n",
            switchId.u.DN.Domain, switchId.u.DN.Number,
            gPtrCliPrintHeader, gPtrCliPrintHeader);

        for( port = 0; port < PMG_MAX_PORT; port++ )
        {
            /* Check mask for fabric ports */
            if( PMG_PORT_MASK_TEST( portMask, port ) )
            {
                status = pmgiQueryPortProp( port, &portProp );
                if( status != PMG_STATUS_SUCCESS )
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "%3d   <DISABLED> (Err=%02Xh)\r\n", port, status);
                    continue;
                }

                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "%3d      %02x-%02x    %4d       %c\r\n",
                        port,
                        portProp.u.Fab.PeerID.u.DN.Domain,
                        portProp.u.Fab.PeerID.u.DN.Number,
                        portProp.u.Fab.PeerPort,
                        portProp.u.Fab.Valid ? 'Y' : 'N'
                        );
            }
        }
    }

    fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");

    return cliStatus;
}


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
CLI_STATUS cliPcieStnReconfig( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS                          cliStatus = CLI_STATUS_SUCCESS;
    PMG_STATUS                          status = PMG_STATUS_SUCCESS;
    HALI_CFG_STATUS                     cfgStatus;
    U32                                 buffSize;
    U32                                 retval;
    U16                                 stnQuadConfig;
    U8                                  stnNum;
    U8                                  invalidChar;
    PTR_PMG_CFG_PAGE_HOST_SYNTH_OPT     ptrHostCfg = NULL;

    // Check for correct mode. Reconfiguration is not allowed in base mode
    if ( pmgiGetOperatingMode() != PMG_SW_MODE_SMART_SWITCH )
    {
        return CLI_STATUS_INVALID_OP_MODE;
    }
    /* Parse command arguments */
    if( (PtrSessionInfo->TokenInCmdRcd < 3) )
    {
        // Not all parameters are available
        cliStatus = CLI_STATUS_INVALID_SYNTAX;
    }
    else
    {
        // Get the station number reconfiguration
        retval = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%hhx%c",
                        (U8*)&stnNum, &invalidChar);
        if ( retval == 1 )
        {
            // Get the station quad configuration required
            retval = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%hx%c",
                        (U16*)&stnQuadConfig, &invalidChar);
        }

        if ( ( retval != 1 ) || (stnNum >= PMG_MAX_STN) )
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }
    }

    if ( cliStatus == CLI_STATUS_SUCCESS )
    {
        // Get PCIe Manager host port options
        buffSize = oemGetCfgPageSize(HALI_MFG_CONFIG_PMG_HOST_SYNTH_OPT_ID);
        ptrHostCfg = haliMalloc(HALI_MEMORY_ID_IMEM, buffSize);
        if ( ptrHostCfg == NULL )
        {
            cliStatus = CLI_STATUS_INSUFF_MEM;
        }
        else
        {
            cfgStatus = oemGetPcieMgrHostOptCfgPage(ptrHostCfg, buffSize);
            if ( cfgStatus != HALI_CFG_SUCCESS )
            {
                cliStatus = CLI_STATUS_READ_CFG_ERR;
            }
            else
            {
                status = pmgiStnReconfigure(stnNum, stnQuadConfig,
                                                 ptrHostCfg, buffSize);
                if (status != PMG_STATUS_SUCCESS)
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "Station reconfiguration failed for specified configuration. status:%x\r\n", status);
                    cliStatus = CLI_STATUS_FAILED;
                }
                else
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "Station reconfiguration complete.\r\n");
                }
            }
        }
    }

    if ( ptrHostCfg != NULL )
    {
        haliFree(ptrHostCfg);
    }

    return cliStatus;
}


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
CLI_STATUS cliSeedCounters( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    int                 retVal = 0;
    PMG_COUNTER_TYPE    counterType;
    UL64                seedingValue = 0;

    /* Check for minimum number of parameters */
    if ( PtrSessionInfo->TokenInCmdRcd < 2 )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help seedCounters\r\n");
        return CLI_STATUS_INVALID_PARAM_NUM;
    }

    /* Retrive counter type */
    if (strcasecmp((const char *)PtrSessionInfo->PtrCmdParams[1], "perf") == 0)
    {
        counterType = PMG_COUNTER_TYPE_PERF;
    }
#ifdef IRQ_PERFORMANCE_TRACKING
    else if (strcasecmp((const char *)PtrSessionInfo->PtrCmdParams[1], "isr") == 0)
    {
        counterType = PMG_COUNTER_TYPE_ISR;
    }
#endif
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help seedCounters\r\n");
        return CLI_STATUS_INVALID_PARAMETER;
    }

    /* Retrive seeding value */
    if ( PtrSessionInfo->TokenInCmdRcd == 2 )
    {
        // default to seeding the upper 32 bits
        seedingValue = 0xffffffff00000000;
        // make it explicit to the user
        fprintf(&(PtrSessionInfo->OutFileHandle), "Seeding the counters with %llx\n\r\r", seedingValue);
    }
    else
    {
        // read user specified value
        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2], "%llx", &seedingValue);
        if ( retVal != 1 )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help seedCounters\r\n");
            return CLI_STATUS_INVALID_PARAMETER;
        }
    }

    /* Seed the counters */
    pmgiSeedCounters(counterType, seedingValue);

    return CLI_STATUS_SUCCESS;
}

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
CLI_STATUS cliCreditMonitor( 
    PTR_CLI_SESSION_INFO PtrSessionInfo  
    )
{
    CLI_STATUS  status = CLI_STATUS_SUCCESS;
    int         retVal = 0;

    U32         portNum = 0;        /**< Request Port number for credit monitoring */
    U32         packetType = 0;     /**< Packet Type to monitor */
    U32         thresholdValue = 0; /**< Threshold value for credit monitoring */    
    U32         enableTrigger = 0;
    U32         isPercentage = 1; //default
    U32         iteration = 0, iterNum = 0;

    U32*        pDataLow = NULL;                        
    U32*        pDataHigh = NULL;     
    U32*        pDataFormat = NULL; 
    U32         numEntries = 0; // number of entries to retrieved 

    U32         index = 0;
    U32         count = 0;

    U8          params = 0;
    BOOL        pFlag  = FALSE;
    BOOL        ptFlag = FALSE;
    BOOL        trFlag = FALSE;
    BOOL        thFlag = FALSE;
    BOOL        itFlag = FALSE;
    BOOL        cnFlag = FALSE;
    
    params = PtrSessionInfo->TokenInCmdRcd - 1;

    /* Check if above maximum parameters */
    if( params > 14 )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help monitorCredits\r\n");
        return CLI_STATUS_INVALID_PARAM_NUM;
    }
    
    /* Parse args */
    for( count = 1; count <= params; count++ )
    {
        /* user must specify "p" (port number) */
        if( strcmp((const char *)PtrSessionInfo->PtrCmdParams[count], "p") == 0 )
        {
            if( pFlag ) // "p" is already specified 
            {
                status = CLI_STATUS_INVALID_PARAMETER;
            }
            else
            {
                pFlag = TRUE;
                retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[count+1], "%d", &portNum);
                if ( retVal != 1 )
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                }
            }
        }
        /* user must specify "pt" (packet type) */
        else if( strcmp((const char *)PtrSessionInfo->PtrCmdParams[count], "pt") == 0 )
        {
            if( ptFlag ) // "pt" is already specified
            {
                status = CLI_STATUS_INVALID_PARAMETER;
            }
            else
            {
                ptFlag = TRUE;
                retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[count+1], "%d", &packetType);
                if ( retVal != 1 )
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                }
            }
        }
        /* user must specify "tr" (enable trigger) */
        else if( strcmp((const char *)PtrSessionInfo->PtrCmdParams[count], "tr") == 0 )
        {
            if( trFlag ) // "tr" is already specified 
            {
                status = CLI_STATUS_INVALID_PARAMETER;
            }
            else
            {            
                trFlag = TRUE;
                retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[count+1], "%d", &enableTrigger);
                if ( retVal != 1 )
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                }
            }
        }
        /* user must specify "th" (enable trigger) */
        else if( strcmp((const char *)PtrSessionInfo->PtrCmdParams[count], "th") == 0 )
        {
            if( thFlag ) // "th" is already specified 
            {
                status = CLI_STATUS_INVALID_PARAMETER;
            }
            else
            {
                thFlag = TRUE;
                retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[count+1], "%d", &thresholdValue);
                if ( retVal != 1 )
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                }
            }
        }
        /* user must specify "cn" (number of entries) */
        else if( strcmp((const char *)PtrSessionInfo->PtrCmdParams[count], "cn") == 0 )
        {
            if( cnFlag ) // "cn" is already specified 
            {
                status = CLI_STATUS_INVALID_PARAMETER;
            }
            else
            {
                cnFlag = TRUE;
                retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[count+1], "%d", &numEntries);
                if ( retVal != 1 )
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                }
            }
        }
        /* user must specify "it" (number of iterations) */
        else if( strcmp((const char *)PtrSessionInfo->PtrCmdParams[count], "it") == 0 )
        {
            if( itFlag ) // "it" is already specified 
            {
                status = CLI_STATUS_INVALID_PARAMETER;
            }
            else
            {
                itFlag = TRUE;
                retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[count+1], "%d", &iterNum);
                if ( retVal != 1 )
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                }
            }
        }

        if (status != CLI_STATUS_SUCCESS)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help monitorCredits\r\n");
            return CLI_STATUS_INVALID_PARAMETER;
        }

        /* Increment count for the value field just parsed */
        count++;
    }
      
    /* Check if Aladin is enabled */
    if( !haliRegsAccessTmuxIsEnabled() )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nmonitorCredits: TMux is not enabled\r\n");
        return CLI_STATUS_FAILED;
    }

    // Allocate data buffers
    
    pDataLow    = haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(U32)*numEntries );
    pDataHigh   = haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(U32)*numEntries );
    pDataFormat = haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(U32)*numEntries );

    if (!pDataLow || !pDataHigh || !pDataFormat)
    {
        if (pDataLow)
        {
            haliFree(pDataLow);
        }
        if (pDataHigh)
        {
            haliFree(pDataHigh);
        }
        if (pDataFormat)
        {
            haliFree(pDataFormat);
        }
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nmonitorCredits: data buffer allocation failed\r\n");
        return CLI_STATUS_INSUFF_MEM;
    }
    
    // Setup for credit monitoring

    isPercentage = 1; // default for now
    
    printf("\r\n");

    switch ((CREDIT_PACKET_TYPE)packetType)
    {
    case PACKET_TYPE_NEAR_POSTED:
        printf(" Available Near End Credits: \r\n");
        printf(" Posted Header | Posted Payload \r\n");
        break;
    case PACKET_TYPE_NEAR_NONPOSTED:
        printf(" Available Near End Credits: \r\n");
        printf(" NonPosted Header | NonPosted Payload \r\n");
        break;
    case PACKET_TYPE_NEAR_COMPLETION:
        printf(" Available Near End Credits: \r\n");
        printf(" Completion Header | Completion Payload \r\n");
        break;
    case PACKET_TYPE_FAR_POSTED:
        printf(" Available FAR End Credits: \r\n");
        printf(" Posted Header | Posted Payload \r\n");
        break;
    case PACKET_TYPE_FAR_NONPOSTED:
        printf(" Available FAR End Credits: \r\n");
        printf(" NonPosted Header | NonPosted Payload \r\n");
        break;
    case PACKET_TYPE_FAR_COMPLETION:
        printf(" Available FAR End Credits: \r\n");
        printf(" Completion Header | Completion Payload \r\n");
        break;
    default:
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nInvalid packet type\r\n");
        return CLI_STATUS_INVALID_PARAMETER;
    }

    if (HaliAladinCreditSetup(portNum, (CREDIT_PACKET_TYPE)packetType, enableTrigger, 
                                thresholdValue, isPercentage) != HALI_ALADIN_STATUS_SUCCESS)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nmonitorCredits: setup failed\r\n");
        return CLI_STATUS_FAILED;
    }

    while( iteration < iterNum )
    {        
        //printf("cliCreditMonitor: iteration %d\n\r\r", iteration);
        printf(" \n\r\r");
        
        // reset
        memset(pDataLow, 0, sizeof(U32)*numEntries); 
        memset(pDataHigh, 0, sizeof(U32)*numEntries);
        memset(pDataFormat, 0, sizeof(U32)*numEntries); 

        if (enableTrigger)
        {
            if (HaliAladinIsTriggered(portNum)) 
            {                            
                count = 0;
                if ((HaliAladinDataGetRAM(portNum, pDataLow, pDataHigh, pDataFormat, 
                                        numEntries, &count) == HALI_ALADIN_STATUS_SUCCESS) && count)
                {           
                    for (index = 0; index < count; index++)
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "         %08X |          %08X \r\n",
                            pDataLow[index], 
                            pDataHigh[index]);   
                    }
                    // restart fresh
                    HaliAladinRearm(portNum); 
                }
                else
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nmonitorCredits: get data failed\r\n");
                    status = CLI_STATUS_FAILED;
                    break;
                }
            }
            else
            {
                printf("monitorCredits: waiting for trigger\n\r\r");
            }
        }
        else
        {
            count = 0;
            if ((HaliAladinDataGetLive(portNum, pDataLow, pDataHigh, numEntries, &count) ==
                HALI_ALADIN_STATUS_SUCCESS) && count)
            {
                for (index = 0; index < count; index++)
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle), "         %08X |          %08X \r\n",
                        pDataLow[index], 
                        pDataHigh[index]);   
                }
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nmonitorCredits: get data failed\r\n");
                status = CLI_STATUS_FAILED;
                break;
            }
        } 
        
        haliOsThreadSleep(1000);
        iteration++;
    }

    // Done
    HaliAladinStop(portNum);
    
    if (pDataLow)
    {
        haliFree(pDataLow);
    }
    if (pDataHigh)
    {
        haliFree(pDataHigh);
    }
    if (pDataFormat)
    {
        haliFree(pDataFormat);
    }
    return status;
}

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
CLI_STATUS cliLtssmMonitor( 
    PTR_CLI_SESSION_INFO PtrSessionInfo  
    )
{
    CLI_STATUS  status = CLI_STATUS_SUCCESS;
    int         retVal = 0;
    
    U32         portNum;            /**< Request Port number for LTSSM monitoring */
    U32         triggerValue;       /**< Threshold value for LTSSM monitoring */    
    U32         enableTrigger = FALSE;
    U32         iteration = 0, iterNum;

    U32*        pDataLow = NULL;                        
    U32*        pDataHigh = NULL;     
    U32*        pDataFormat = NULL; 
    U32         numEntries = 0; // number of entries to retrieved

    U32         index = 0;
    U32         count = 0;

    U8          params = 0;
    BOOL        pFlag  = FALSE;
    BOOL        trFlag = FALSE;
    BOOL        thFlag = FALSE; // for trigger value
    BOOL        itFlag = FALSE;
    BOOL        cnFlag = FALSE;
    
    params = PtrSessionInfo->TokenInCmdRcd - 1;

    /* Check if above maximum parameters */
    if( params > 12 )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help monitorLtssm\r\n");
        return CLI_STATUS_INVALID_PARAM_NUM;
    }
    
    /* Parse args */
    for( count = 1; count <= params; count++ )
    {
        /* user must specify "p" (port number) */
        if( strcmp((const char *)PtrSessionInfo->PtrCmdParams[count], "p") == 0 )
        {
            if( pFlag ) // "p" is already specified 
            {
                status = CLI_STATUS_INVALID_PARAMETER;
            }
            else
            {
                pFlag = TRUE;
                retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[count+1], "%d", &portNum);
                if ( retVal != 1 )
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                }
            }
        }
        /* user must specify "tr" (enable trigger) */
        else if( strcmp((const char *)PtrSessionInfo->PtrCmdParams[count], "tr") == 0 )
        {
            if( trFlag ) // "tr" is already specified 
            {
                status = CLI_STATUS_INVALID_PARAMETER;
            }
            else
            {            
                trFlag = TRUE;
                retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[count+1], "%d", &enableTrigger);
                if ( retVal != 1 )
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                }
            }
        }
        /* user must specify "th" (enable trigger) */
        else if( strcmp((const char *)PtrSessionInfo->PtrCmdParams[count], "th") == 0 )
        {
            if( thFlag ) // "th" is already specified 
            {
                status = CLI_STATUS_INVALID_PARAMETER;
            }
            else
            {
                thFlag = TRUE;
                retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[count+1], "%d", &triggerValue);
                if ( retVal != 1 )
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                }
            }
        }
        /* user must specify "cn" (number of entries) */
        else if( strcmp((const char *)PtrSessionInfo->PtrCmdParams[count], "cn") == 0 )
        {
            if( cnFlag ) // "cn" is already specified 
            {
                status = CLI_STATUS_INVALID_PARAMETER;
            }
            else
            {
                cnFlag = TRUE;
                retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[count+1], "%d", &numEntries);
                if ( retVal != 1 )
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                }
            }
        }
        /* user must specify "it" (number of iterations) */
        else if( strcmp((const char *)PtrSessionInfo->PtrCmdParams[count], "it") == 0 )
        {
            if( itFlag ) // "it" is already specified 
            {
                status = CLI_STATUS_INVALID_PARAMETER;
            }
            else
            {
                itFlag = TRUE;
                retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[count+1], "%d", &iterNum);
                if ( retVal != 1 )
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                }
            }
        }

        if (status != CLI_STATUS_SUCCESS)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help monitorLtssm\r\n");
            return CLI_STATUS_INVALID_PARAMETER;
        }

        /* Increment count for the value field just parsed */
        count++;
    }
    
    /* Check if Aladin is enabled */
    if( !haliRegsAccessTmuxIsEnabled() )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nmonitorLtssm: TMux is not enabled\r\n");
        return CLI_STATUS_FAILED;
    }

    // Allocate data buffers
    
    pDataLow    = haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(U32)*numEntries );
    pDataHigh   = haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(U32)*numEntries );
    pDataFormat = haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(U32)*numEntries );
       
    if (!pDataLow || !pDataHigh || !pDataFormat)
    {
        if (pDataLow)
        {
            haliFree(pDataLow);
        }
        if (pDataHigh)
        {
            haliFree(pDataHigh);
        }
        if (pDataFormat)
        {
            haliFree(pDataFormat);
        }
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nmonitorLtssm: data buffer allocation failed\r\n");
        return CLI_STATUS_INSUFF_MEM;
    }
    
    // Setup for LTSSM monitoring

    while( iteration < iterNum)
    {
        printf(" \n\r\r");

        if (HaliAladinLTSSMSetup(portNum, enableTrigger, triggerValue) != 
            HALI_ALADIN_STATUS_SUCCESS) 
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nmonitorLtssm: setup failed\r\n");
            return CLI_STATUS_FAILED;
        }
        
        if (enableTrigger)
        {
            if (HaliAladinIsTriggered(portNum)) 
            {
                count = 0;
                if ((HaliAladinDataGetRAM(portNum, pDataLow, pDataHigh, pDataFormat, 
                                        numEntries, &count) == HALI_ALADIN_STATUS_SUCCESS) && count)
                {
                    for (index = 0; index < count; index++)
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), 
                            "         %08X |          %08X \r\n\n",
                            pDataLow[index],
                            pDataHigh[index]);   
                    }                    
                    // restart fresh
                    HaliAladinRearm(portNum); 
                }
                else
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nmonitorLtssm: get data failed\r\n");
                    status = CLI_STATUS_FAILED;
                    break;
                }
            }
            else
            {
                printf("cliLtssmMonitor: waiting for trigger\n\r\r");
            }
        }
        else
        {            
            count = 0;
            if ((HaliAladinDataGetLive(portNum, pDataLow, pDataHigh, numEntries, &count) ==
                HALI_ALADIN_STATUS_SUCCESS) && count)
            {
                for (index = 0; index < count; index++)
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle), 
                        "         %08X |          %08X \r\n",
                        pDataLow[index],
                        pDataHigh[index]);   
                }
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nmonitorLtssm: get data failed\r\n");
                status = CLI_STATUS_FAILED;
                break;
            }
        }

        haliOsThreadSleep(1000);
        iteration++;
    }

    // Done
    HaliAladinStop(portNum);

    if (pDataLow)
    {
        haliFree(pDataLow);
    }
    if (pDataHigh)
    {
        haliFree(pDataHigh);
    }
    if (pDataFormat)
    {
        haliFree(pDataFormat);
    }
    return status;
}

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
CLI_STATUS cliPcieLTRSendMsg( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS            cliStatus = CLI_STATUS_SUCCESS;
    U8                    retVal;
    U8                    invalidChar;
    U32                   hostport;
    U32                   ltrval;

    if (pmgiGetOperatingMode() != PMG_SW_MODE_SMART_SWITCH)
    {
        /* The PMG API functions used by this command are not available
         * in base mode */
        return CLI_STATUS_INVALID_OP_MODE;
    }

        /* Parse command arguments */
    if( (PtrSessionInfo->TokenInCmdRcd < 3) )
    {
        cliStatus = CLI_STATUS_INVALID_SYNTAX;
    }
    else
    {
        retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%x%c",
                        &hostport, &invalidChar);
        if( retVal == 1 )
        {
            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%x%c",
                            &ltrval, &invalidChar);
            if( retVal != 1 )
            {
                cliStatus = CLI_STATUS_INVALID_SYNTAX;

            }
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_SYNTAX;
        }
    }

    if( cliStatus == CLI_STATUS_SUCCESS )
    {
        /* The port should be a US, ltrVal is passed as is, the value should be in the LTR format
         * as per section 6.18 PCIe specification 5.0.
         */
        if (pmgiGetPortType(hostport) != PMG_SW_PORT_TYPE_HOST)
        {
            return CLI_STATUS_INVALID_PORT;
        }
        else if ( pmgiSendLTRmsg(hostport, ltrval) != PMG_STATUS_SUCCESS)
        {
            return CLI_STATUS_FAILED;
        }
    }

    return cliStatus;
}


