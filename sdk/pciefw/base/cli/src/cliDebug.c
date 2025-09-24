/***************************************************************************
 *                                                                         *
 *  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliDebug.c
 *          Title:  Command line interface - Debug init
 *     Programmer:  Shameer Puthalan
 *  Creation Date:  June 15, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  09/30/24  SH        DCSG01801701: Added command for setting link width and speed
 *  09/03/24  RS        DCSG01773202: Added support for history buffer
 *  08/30/24  GH        DCSG01757193: Add gCliCmdCreditMonitor & gCliCmdLtssmMonitor
 *  08/19/24  SH        DCSG01776599: Add debug clicommand for sm api get and set TagSBTimeout
 *  08/14/24  KS        DCSG01760111: Add debug cli command for sm api diag port link down cond
 *  08/12/24  PK        DCSG01749545: Added CreditsGet CLI command
 *  08/01/24  SYI       DCSG01770020: Revert DCSG01704664 coredump on error feature
 *  07/17/24  SB        DCSG01729168: Add debug CLI command for displaying NP TLP round
 *                                    trip time
 *  07/16/24  RW        DCSG01743734: Added gCliCmdSetHealthCfg and gCliCmdGetHealthCfg
 *  07/10/24  MG        DCSG01756521: Add function for querying switch InstanceId
 *  06/24/24  HN        DCSG01704664: Added the hook to call the function cliSetCoredumpOnError
 *  06/13/24  GH        DCSG01728505: Add gCliCmdSeedCounters
 *  02/22/24  MG        DCSG01661690: CSET DCSG01635974: changed gpiorundiag to be only
 *                                    available for COSIM platform
 *  02/12/24  KB        DCSG01599723: Add debug CLI command to test PCIe
 *                                    capability access via SMAPI
 *  01/10/24  MG        DCSG01607821: Add new cli for gCliCmdSetEventNotification
 *  01/04/24  GH        DCSG01632979: Remove cliCmdHistory from command list;
 *                      reorder CLI commands so cmd list is alphabetical
 *  12/15/23  GH        DCSG01611385: Add cliCmdHistory to CLI command list
 *  11/03/23  MG        DCSG01572600: Add support for idtrap
 *  08/07/23  SYI       DCSG01541472: CSET DCSG01532070: Add support for addrtrapex
 *  03/22/23  PT        DCSG01452742: Removed SMM test interface code.
 *  02/02/23  LT        DCSG01314161: Add new CLI for vDSP binding and unbinding
 *                      support
 *  12/05/22  PT        DCSG01314154: Added SMM test interface changes.
 *  10/12/22  SYI       DCSG01352580: Add debug CLI for addrtrap and choicedlut
 *  01/21/22  VP        DCSG01122035: Update CLI registration for new arguments
 *  12/10/21  CA        DCSG01045491: Removed efuse access functions for security reasons.
 *  08/20/21  PT        DCSG00435636: Station reconfigure support
 *  12/18/20  PS        DCSG00420140: Add gCliCmdPostStatus command to debug build
 *  11/12/20  HS        DCSG00340971: Add gpiorundiag CLI command to debug builds
 *  05/11/20  PS        DCSG00217195: Update debug only CLI commands list
 *  05/06/20  JY        DCSG00187187: Add gpiosetting CLI command to debug builds
 *  11/18/19  PS        PEXSW-1370: Added CLI commands to access SPI device
 *  04/17/19  KF        PEXSW-1093: Correct cmd ordering
 *  04/04/19  KF        PEXSW-1018: Moved some cli commands to debug build
 *  03/04/19  PU        PEXSW-537: Add sysdma cli command to debug builds
 *  03/28/16  BP        SCGCQ01046330: Removed #include cliSas.h
 *  02/24/15  KAM       Initial version for Tiger based on Cub
 *
 *
 * Description
 * ------------
 *  This file implements weak function cliDebugInit() declared in cliCore.h.
 *  This file is compiled only in debug build
 *
 *-----------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "fileStructure.h"
#include "cliCore.h"
#include "cliCommon.h"
#include "cliPlatform.h"
#include "cliMisc.h"
#include "cliPcie.h"
#include "cliUplDl.h"






/*
 * This list holds all debug build ONLY CLI commands.
 * Add Debug only CLI command info Pointer (PTR_CLI_CMD_INFO) to this array.
 * cliDebugInit() registers all commands in this list with CLI core
 */
static const CLI_CMD_INFO *sPtrDebugBldCliCmdList[] =   {
    /* SysDMA read/write */
    &gCliCmdSysDma,
    /* CLI - Write SPI Device */
    &gCliCmdSpiDeviceWrite,
    /* CLI - Read SPI Device */
    &gCliCmdSpiDeviceRead,
    /* CLI - Erase SPI Device */
    &gCliCmdSpiDeviceErase,
    /* Read processor registers */
    &gCliCmdRreg,
    /* CLI - Reset */
    &gCliCmdReset,
    /* Region Erase */
    &gCliCmdRegerase,
    /* Show Post*/
    &gCliCmdPostStatus,
    /* Port Reconfiguration */
    &gCliCmdPcieStnReconfig,
    /* PCIe unbind DS from vDSP */
    &gCliCmdPcieVdspUnbind,
    /* PCIe bind DS to vDSP */
    &gCliCmdPcieDsBindingToVdsp,
    /* PCIe Release DS port */
    &gCliCmdPcieDsRelease,
    /* PCIe Assign DS port to a host */
    &gCliCmdPcieDsAssignToHost,
    /* PCIe capabilities access via SM_API */
    &gCliPortPcieCapAccess,
    /* Memory commands */
    &gCliCmdMw32,
    &gCliCmdMw16,
    &gCliCmdMw8,
    /* Memory upload */
    &gCliCmdMul,
    /* Memory commands */
    &gCliCmdMr32,
    &gCliCmdMr16,
    &gCliCmdMr8,
    /* Memory download */
    &gCliCmdMdl,
    /* Id Trap Operation */
    &gCliCmdIdTrap,
    /* CLI - GPIO setting */
    &gCliCmdGpioSetting,
    /* CLI - get Switch InstanceId */
    &gCliCmdSwitchInstanceId,
#if COSIM
    /* CLI - GPIO diagnostics */
    &gCliCmdGpioRunDiag,
#endif
    /* CLI - Fault */
    &gCliCmdFauLt,
    /* Set values for Event Notification bitfield */
    &gCliCmdSetEventNotification,
    /* Choice Dlut Operation */
    &gCliCmdChoiceDlut,
    /* Address Traps Ex Operation support ReqId/ReqIdMask input*/
    &gCliCmdAddrTrapEx,
    /* Address Traps Operation */
    &gCliCmdAddrTrap,
    /* Seed counters of a specified type */
    &gCliCmdSeedCounters,
    /* Set an option on health cfg page - update runtime, cfg page, or both */
    &gCliCmdSethealthcfg,
    /* Get current runtime val of an option on health cfg page */
    &gCliCmdGethealthcfg,
    /* Monitor NP TLP round trip time */
    &gCliCmdTlpRoundTrip,
    /* Diagnostic Port Link Down Condition*/
    &gCliCmdDiagPortLinkDownCond,
    /* Query far and near credits per packet type */
    &gCliCmdCreditsGet,
    /* History Buffer */
    &gCliCmdHistoryBuffer,
    /* Monitor TagSBTimeout of overall device and each station */
    &gCliCmdGetSBTimeout,
    /* Set TagSBTimeout of overall device and each station */
    &gCliCmdSetSBTimeout,
    /* Credit monitoring */
    &gCliCmdCreditMonitor,
    /* LTSSM monitoring */
    &gCliCmdLtssmMonitor,
    /* Modify autonegotiated link speed */
    &gCliSetLinkSpeed,
    /* Enable/Disable link */
    &gCliSetLinkWidth,
    /* Get GPIO pin configuration */
    &gCliCmdSetGpioPin,
    /* Set Error Injection */
    &gCliCmdSetErrorInjection,
    /* Get Error Injection */
    &gCliCmdGetErrorInjection,
    NULL /* Added NULL to avoid compilation errors */
};

/**
 * @Name:   cliDebugInit()
 *
 * @Description: This function registers all CLI Debug build commands with CLI core.
 *              Invoked by cliCoreInit()
 *
 * @param PtrCliCmdList - Pointer to the CLI Command List
 *               structure.
 *
 *****************************************************************************/
void cliDebugInit( PTR_CLI_CMD_LIST PtrCliCmdList )
{
    U16 cmdCount;
    U16 inx;

    /* No. entries in sPtrDebugBldCliCmdList */
    cmdCount = sizeof(sPtrDebugBldCliCmdList)/sizeof(sPtrDebugBldCliCmdList[0]);

    /* Traverse through the list and register all commands with CLI core */
    for( inx = 0; inx < cmdCount; inx++ )
    {
        if( sPtrDebugBldCliCmdList[inx] )
        {
            cliRegisterCommand(sPtrDebugBldCliCmdList[inx]->PtrCmdName,
                               sPtrDebugBldCliCmdList[inx]->PtrOneLineHelp,
                               sPtrDebugBldCliCmdList[inx]->MinArgCount,
                               sPtrDebugBldCliCmdList[inx]->MaxArgCount,
                               sPtrDebugBldCliCmdList[inx]->PtrToFunCall,
                               PtrCliCmdList);
        }
    }
}
