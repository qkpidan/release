/***************************************************************************
 *                                                                         *
 *  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliRelease.c
 *          Title:  Command line interface - Release init
 *     Programmer:  Shameer Puthalan
 *  Creation Date:  June 15, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  09/10/24  MG    DCSG01765244: Added cli to setup performance monitoring
 *  08/01/24  SYI   DCSG01770020: Revert DCSG01704664 coredump on error feature
 *  08/08/24  SR    DCSG01722819: Add CLI command to generate LTR message
 *  06/19/24  HN    DCSG01704664: Add CLI to set/display Coredump On error features
 *  06/13/24  MG    DCSG01635973: Add cli command for displaying H2G and G2H
 *  05/16/24  SYI   DCSG01609958: Add CLI to display in memory hot plug failure entries
 *  02/15/24  SS    DCSG01646356: Update PTrace CLI command list
 *  01/04/24  GH    DCSG01632979: Reorder CLI commands so cmd list is alphabetical
 *  12/15/23  GH    DCSG01611385: Add cliCmdHistory to CLI command list
 *  04/24/23  SYI   DCSG01465652: Remove ShowRouteTblCmd
 *  02/15/23  GH    DCSG01373140: Remove code for Ethernet support
 *  11/21/22  AD    DCSG01360670: Add debug port configuration to command list
 *  07/22/22  AH    DCSG01192845: Add SPDM security info and slot status commands
 *  05/09/22  AD    DCSG01020828: Add Secure Boot Info display command
 *  05/04/22  SS    DCSG01191891: Add cli command to get minimum host diag
 *                                buffer size required to get the trace
 *  02/10/22  SYI   DCSG01113340: CSET DCSG00969149: Added DLUT register dump to
 *                                coredump and CLI. Added fabric route table dump in CLI
 *  02/03/22  KB    DCSG01078506: Removed unused MCTP CLI cmd to print queue
 *                  elements.
 *  02/02/22  GH   DCSG01113346: (CSET) Add CLI command to display trap registers
 *  01/21/22  VP    DCSG01122035: Update  CLI registration for new arguments
 *  12/21/21  KB    DCSG01101836: Removed MCTP CLI header
 *  08/05/21  KB    DCSG00946465: MCTP CLI not yet supported with ooblib
 *                  For now, it works only with oob_common library
 *  05/10/21  LT    DCSG00951063: Expose VTMON CLI to support VTMON feature
 *  03/09/21  MC    DCSG00831326: Added CLI PTrace commands.
 *  05/11/20  PS    DCSG00217195: Update the CLI command list
 *  11/18/19  PS    PEXSW-1370: Added CLI commands to access SPI device
 *  09/18/19  KF    PEXSW-1424: Add MacConfig cmd
 *  06/26/19  PU    PEXSW-538: Add Vpd commands to Release CLI List
 *  04/30/19  PU    PEXSW-682: Add new CLI commands for Switch Properties and
 *                  DS Port Assign/Release.
 *  04/10/19  KF    PEXSW-1018: clean-up CLI commands (move to Debug build)
 *  12/12/18  KF    PEXSW-132: add eFuse access for Secure Boot
 *  06/14/18  AJ    PEXSW-230: Reorder CLI commands alphabetically.
 *  03/09/18  KAM   SCGCQ01624794: Enable ethernet related commands.
 *  02/16/18  JM    SCGCQ01576886: Implemented cliEccInfo.
 *  12/18/17  KAM   SCGCQ01232381: Added pciemsg CLI command.
 *  11/02/17  SS    SCGCQ01049487: Added support for error counters
 *  11/15/17  BP    SCGCQ01233830: Support new serdes status CLI command.
 *  07/26/17  VHM   SCGCQ01473057: Support new MCTP CLI command.
 *  07/25/17  JM    SCGCQ01204606: Support new ADC CLI command.
 *  06/21/17  DJG   SCGCQ01380016: Restored reset command support.
 *  12/13/16  JM    SCGCQ01204610: Add support for CLI "fan" command.
 *  06/16/16  KAM   SCGCQ01040946: Enabled additional commands.
 *  05/09/16  JM    SCGCQ01040596: Enable iicw, iicr, and iicwr CLI commands
 *  05/04/16  SS    SCGCQ01046199: Implemented CLI commands to display pcie
 *                  related information
 *  04/15/16  BP    SCGCQ01040175: Enabled flash logging commands
 *  03/28/16  BP    SCGCQ01046330: Removed #include cliSas.h
 *  02/16/16  JM    SCGCQ01025147: Add support for pcieperf CLI command
 *  02/16/16  KAM   SCGCQ01031004: Enable the rdcfg and showmfg commands.
 *  12/21/15  JM    SCGCQ00998563: Enable sgxinfo CLI command.
 *  11/06/15  KAM   SCGCQ00947150: Enabled coredump and fauLt commands
 *  11/05/15  KAM   SCGCQ00945717: Enable additional CLI commands:
 *                  fdl, ful, memstat, flashtblinfo, date, rev, regerase
 *  08/17/15  JM    SCG903035: Add support for 4 SGPIO masters
 *  07/24/15  JTC   SCGCQ00894240: Added code for GPIO pin CLI commands
 *  02/24/15  KAM   Initial version for Tiger based on Cub
 *
 * Description
 * ------------
 *  This file implements weak function cliReleaseInit() declared in cliCore.h.
 *
 *-----------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "oemPlatform.h"
#include "fileStructure.h"
#include "cliCore.h"
#include "cliCommon.h"
#include "cliPlatform.h"
#include "cliUplDl.h"
#include "cliPcie.h"
#include "cliMisc.h"

#if ( ENABLE_PTRACE )
#include "cliPtrace.h"
#endif

/*
This list holds all Release build CLI commands.
Add Release only CLI command info Pointer (PTR_CLI_CMD_INFO) to this array.
cliReleaseInit() registers all commands in this list with CLI core

All CLI commands are in reverse alphabetical order. This will ensure commands
will be printed in alphabetical order.
If any new command is added. It has to be put considering reverse
alphabetical order.
*/
static const CLI_CMD_INFO *sPtrReleaseBldCliCmdList[] = {

    /* CLI - Write VPD */
    &gCliCmdVpdWrite,
    /* CLI - Show VPD */
    &gCliCmdVpdShow,
    /* VTMON read command */
    &gCliCmdVtmon,
    /* CLI - Trace */
    &gCliCmdTracetimestamp,
    &gCliCmdTracesev,
    &gCliCmdTracemask,
    &gCliCmdTracecapture,
    &gCliCmdTrace,
    /* Thread information command */
    &gCliCmdThread,
    /* CLI - Trace */
    &gCliCmdShowtrace,
    /* Display SPDM security protocol info */
    &gCliCmdShowSpdmSecInfo,
    /* Display certificate slot chain status */
    &gCliCmdShowSlotStatus,
    /* Display secure boot info command */
    &gCliCmdShowSecBootInfo,
    /* Show manufacturing */
    &gCliCmdShowMfg,
    /* CLI - Logs */
    &gCliCmdShowlogs,
    /* DLUT table */
    &gCliCmdShowDlutTbl,
    /* Display debug port info command */
    &gCliCmdShowDbgPortInfo,
    /* Sgx command */
    &gCliCmdSgxInfo,
    /* Sgpio Info command */
    &gCliCmdSgpioInfo,
    /* Serdes info command for PSW status */
    &gCliCmdSerdesInfo,
    /* Firmware revision */
    &gCliCmdRev,
    /* Read config pages */
    &gCliCmdRdcfg,

#if 0 //KAM
    /* Post status */
    &gCliCmdPostStatus,
#endif //KAM

    /* PCIe Switch Info command */
    &gCliCmdPcieSwitchInfo,
    /* PCIe Port properties command */
    &gCliCmdPciePortProp,
    /* PCIe send msg command */
    &gCliCmdPcieSendMsg,
    /* Performance Monitor command */
    &gCliCmdPciePerf,
    /* PCIe Host view command */
    &gCliCmdPcieHostView,
    /* PCIe Host Fabric view command */
    &gCliCmdPcieFabricView,
    /* Setup performance monitoring */
    &gCliSetupPerfMonitoring,
    /* memstat command */
    &gCliCmdMemstat,
    /* CLI - Logs */
    &gCliCmdLog,

#ifdef IRQ_PERFORMANCE_TRACKING
    /* ISR Profiling CLI command */
    &gCliCmdIsrPerf,
#endif /* IRQ_PERFORMANCE_TRACKING */

    /* ISTWI commands */
    &gCliCmdIicwr,
    &gCliCmdIicw,
    &gCliCmdIicr,

#if ( ENABLE_PTRACE )
    /* Ptrace commands */
    &gCliCmdIALa,
    &gCliCmdIALc,
    &gCliCmdIALi,
    &gCliCmdIALn,
    &gCliCmdIALp,
    &gCliCmdIALr,
#endif

    /* Host diag Buffer size */
    &gCliCmdDiagBufSize,
    /* Cmd history */
    &gCliCmdHistory,
    /* Get GPIO pin configuration */
    &gCliCmdGetGpioPin,
    /* CLI - Upload */
    &gCliCmdFul,
    /* CLI Flash Table */
    &gCliCmdFlashtblinfo,
    /* CLI - Download */
    &gCliCmdFdl,
    /* CLI - Tach/PWM */
    &gCliCmdFan,
    /* Error counters */
    &gCliCmdErrCntrs,
    /* ECC Info for OCM command */
    &gCliCmdEccInfo,
    /* Display traps command */
    &gCliCmdDisplaytraps,
    /* Display G2H and H2G tables*/
    &gCliCmdDisplayGlobalBusTables,
    /* date CLI command */
    &gCliCmdDate,
    /* Coredump CLI command */
    &gCliCmdCoreDump,
    /* CLI - Trace */
    &gCliCmdCleartrace,
    /* CLI - Logs */
    &gCliCmdClearlogs,
    /* Read/write buffer size query */
    &gCliCmdBuffsize,
    /* Hot plug failure entry */
    &gCliCmdHotPlugFailure,
    /* Emulate the LTR receive message scenerio */
    &gCliCmdPcieLTRSendMsg,
};

/**
 * @Name:   cliReleaseInit()
 *
 * @Description: This function registers all CLI Release build commands with CLI core.
 *              Invoked from cliCoreInit()
 * @param PtrCliCmdList - Pointer to the CLI Command List
 *               structure.
 *
  *****************************************************************************/
void cliReleaseInit( PTR_CLI_CMD_LIST PtrCliCmdList )
{
    U16 cmdCount;
    U16 inx;

    /* No. entries in sPtrReleaseBldCliCmdList */
    cmdCount = sizeof(sPtrReleaseBldCliCmdList)/sizeof(sPtrReleaseBldCliCmdList[0]);

    /* Travese through the list and register all commands with CLI core */
    for( inx = 0; inx < cmdCount; inx++ )
    {
        cliRegisterCommand(sPtrReleaseBldCliCmdList[inx]->PtrCmdName,
                            sPtrReleaseBldCliCmdList[inx]->PtrOneLineHelp,
                            sPtrReleaseBldCliCmdList[inx]->MinArgCount,
                            sPtrReleaseBldCliCmdList[inx]->MaxArgCount,
                            sPtrReleaseBldCliCmdList[inx]->PtrToFunCall,
                            PtrCliCmdList);
    }
}
