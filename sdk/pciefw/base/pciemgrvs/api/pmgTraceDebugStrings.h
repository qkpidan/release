/***************************************************************************
 *                                                                         *
 *  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  pmgTraceDebugStrings.h
 *          Title:  PCIe Manager Debug and Print routines
 *     Programmer:  Kevin Mocklin
 *  Creation Date:  October 20, 2015
 *
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  10/22/24  VPK  DCSG01815948: Added trace for MPT0 host port configuration
 *  10/10/24  SBM  DCSG01811495: Fixed typo errors
 *  10/02/24  SH   DCSG01802515: Added error trace for flash level write of Set TagSBTimeout
 *                               when device timeout mode is enabled
 *  09/25/24  SYI  DCSG01804199: Added warning trace Hot Plug enable or disable failure
 *  09/23/24  VPK  DCSG01784199: Added trace strings for NT TX FIFO full status handling
 *  09/18/24  MG   DCSG01794918: Added error trace for reporting gpio instance id details
 *  09/17/24  SH   DCSG01794605: Added debug traces denoting unsupported mode for Get/Set TagSBTimeout
 *  09/11/24  SYI  DCSG01794387: Added debug traces for SCSI tunneled SMAPI commands
 *  09/09/24  HN   DCSG01786824: Add a trace log when DS MSI is not supported or fail to be enabled
 *  09/03/24  RS   DCSG01773202: Added trace messages for history buffer
 *  09/10/24  MG   DCSG01765244: Added trace for indicating the status of adding performance
 *                               monitoring entries into event buffer
 *  09/01/24  VM   DCSG01786820: Add SMAPIs to dump SPDM/Attestation debug information
 *  09/03/24  VM   DCSG01786818: Add SMAPI to dump secure boot debug information
 *  09/05/24  SH   DCSG01776599: Added traces for SMAPI GetTagSBTimeout and SetTagSBTimeout
 *  08/21/24  SR   DCSG01776383: Added trace message for SPDM certificate import error
 *  08/21/24  KB   DCSG01765942: Add traces for port index validation failures
 *  08/23/24  SYI  DCSG01782072: Add VF MSE Enable and Disable traces
 *  08/21/24  KB   DCSG01778550: CSET DCSG01765942: Add traces for lane index
 *  09/09/24  VPK  DCSG01751759: Added trace strings PMG_TRACE_STR_HOST_INVALID_MPT0_HOST,
 *                               and PMG_TRACE_STR_HOST_MPT_MULTIPLE_REQUEST
 *  08/27/24  SYI  DCSG01768328: Add traces for feature conflicts in skip address enum mode
 *  08/22/24  SH   DCSG10775932: CSET DCSG01770431: Replaced non breaking space
 *                               character to regular space character
 *  08/22/24  KD   DCSG01721782: Included trace messages for get SerDes info API
 *  08/21/24  SR   DCSG01776383: Added trace message for SPDM certificate import error
 *  08/21/24  MG   DCSG01775897: CSET DCSG01752358 Add trace for G2hCapturedBusCleanUp
 *  08/21/24  SH   DCSG01775935: CSET DCSG01771493: Updated set station timeout log
 *  08/21/24  KB   DCSG01778546: CSET DCSG01765942: Add traces for lane index
 *                               validation failures
 *  08/16/24  SS   DCSG01733612: Add trace for config read from Physical EndPoint
 *  08/14/24  KS   DCSG01760111: Added traces for SMAPI for Diagnostic Port Link Down Condition
 *  08/13/24  SYI  DCSG01730411: Add traces for cases where EPs below external switch
 *                               are included in DSP traps creation
 *  08/12/24  MG   DCSG01758733: Added status to multiswitch update trace
 *  08/12/24  PK   DCSG01749545: Added Credits SMAPI error codes
 *  08/07/24  SH   DCSG01771493: Updated set station timeout log
 *  08/08/24  SR   DCSG01722819: Add traces to track LTR message handling
 *  08/06/24  SYI  DCSG01771968: CSET DCSG01757168: Add traces for enum mode,
 *                               global ACS Control and warning cases
 *  08/02/24  SH   DCSG01770444: Replaced non breaking space character with regular space
 *  08/02/24  SH   DCSG01770431: Replaced non breaking space character to regular space character
 *  08/01/24  SH   DCSG01765552: Added trace for loading station config from flash
 *  08/01/24  SYI  DCSG01770020: Revert DCSG01704664 coredump on error feature
 *  07/31/24  MG   DCSG01752358: Add trace for G2hCapturedBusCleanUp
 *  07/24/24  KD   DCSG01760408: Add trace for invalid M2M packet source address type validation
 *  07/24/24  KD   DCSG01760408: Add trace for invalid M2M packet source address type validation
 *  07/22/24  RW   DCSG01764326: Added additional trace for setting config page in smApiSetHealthCfgPage
 *  07/22/24  KS   DCSG01764969: Clean up traces for Set Switch Time API
 *  07/18/24  SYI  DCSG01757168: Add traces for enum mode, global ACS Control and warning cases
 *  07/17/24  SB   DCSG01729168: Added traces for NP TLP round trip time
 *  07/16/24  KS   DCSG01743932: Added traces for switch set time API
 *  07/16/24  RW   DCSG01743734: Added trace strings for smApiSetHealthCfgPage and smApiGetHealthCfgPage
 *  07/10/24  MG   DCSG01756521: Added traces for reporting switch InstanceId
 *  07/17/24  MG   DCSG01757552: Updated some traces to print portnum in hex
 *  07/16/24  SR   DCSG01753836: Add trace for malformed M2M packet validation
 *  07/10/24  LT   DCSG01753445: Add new trace to track the config request with unexpected
 *                               First Dword Byte Enable value
 *  07/05/24  KD   DCSG01744897: Added query port prop failure error trace messages
 *                               for various SM APIs and cleanup non required traces
 *  06/26/24  MG   DCSG01743717: Updated traces for SM_API Access Page values
 *  06/24/24  HN   DCSG01704664: Added more trace strings forthe coredumpOnError functionality
 *  06/28/24  SR   DCSG01750632: Add log messages for error cases. Coverity ID 1771513
 *  06/27/24  MG   DCSG01743848: Added traces for overlapping ranges of address traps
 *  06/21/24  SYI  DCSG01745516: Modify SM_ERR_PMG_API trace
 *  06/20/24  KD   DCSG01743174: Updated parameter validation error trace message
 *                               of LTSSM get data API
 *  06/13/24  MG   DCSG01635973: Added trace for invalid G2H CAM entry
 *  06/14/24  VPK  DCSG01687490: Modified trace for PCIe capability access via
 *                               SMAPI functionality
 *  06/10/24  SR   DCSG01695152: Add trace strings for L1 substates and LTR support
 *  06/12/24  GH   DCSG01729090: Modify trace messages for performance counters/monitoring
 *  06/10/24  KD   DCSG01725899: Added invalid parameter trace messages for various SM APIs
 *  06/06/24  GH   DCSG01721264: Add string for use in BAR read to show dev BAR changed
 *  06/03/24  MG   DCSG01727571: CSET DCSG01711759: Added Event notif no TWC assigned error trace
 *  06/03/24  RS   DCSG01725876: Added Flag2 in create host trace
 *  06/03/24  RW   DCSG01722368: CSET DCSG01697733: Updated event notification trace to be more detailed
 *  05/20/24  LT   DCSG01709554: Expose multiple FW trace for bad device handling
 *  05/23/24  HN   DCSG01710368: Added Trace String for printing the Event Notification Host
 *  05/03/24  VPK  DCSG01654167: Added trace strings for error injection SMAPI command
 *  05/17/24  KD   DCSG01678314: Added error trace message for invalid LTSSM trigger value
 *                               and trace message for using its default setting
 *  05/15/24  GH   DCSG01654173: Add trace messages for performance counters/monitoring
 *  05/16/24  SYI  DCSG01609958: Modify insertion and removal trace for better debug
 *  05/14/24  SYI  DCSG01679069: Add trace for internal PMG PCI Reg read, write failure
 *  04/30/24  MG   DCSG01636589: Add trace for RxDet lanes status
 *  04/17/24  KS   DCSG01694918: Add more detail to event notification trace
 *  04/15/24  SYI  DCSG01692653: CSET DCSG01688928: Modify host mask update trace to
 *                               print bitNumSet
 *  04/10/24  KD   DCSG01661719: CSET DCSG01658916: Added error trace messages
 *                               related to BMC discovery broadcast VDM TLP
 *                               fwd to downstream endpoints
 *  04/02/24  SS   DCSG01688051: Update OEM Family ID check trace message
 *  03/27/24  SYI  DCSG01685333: Add address trap deletion trace from Atlas1
 *  03/25/24  KS   DCSG01585484: Added string for trap table change and event notification
 *  03/21/24  KD   DCSG01682530: Removed not required error trace message
 *  03/20/24  SS   DCSG01634770: Add trace to print message when OEM family Id check is enabled
 *  03/21/24  KD   DCSG01611961: Added trace messages for PRBS single bit error
 *                               injection firmware support
 *  03/20/24  KD   DCSG01610552: Added trace messages for generic utility SMAPI command
 *                               option to get manufacturing version info
 *  03/12/24  SYI  DCSG01673522: Improve PCI Cfg Failed error trace
 *  03/07/24  LT   DCSG01618364: Add new trace for NPEM port error
 *  02/20/24  SYI  DCSG01654171: Add warning trace for custom SystemPageSize and NonPfRB Cap Max
 *  02/02/24  KB   DCSG01599727: Add traces for SMAPI to enable or disable port
 *  02/12/24  KB   DCSG01599723: Add traces needed for PCIe capability access via
 *                               SMAPI functionality
 *  01/11/24  MG   DCSG01607821: Added trace for event bitfield values to be printed and
 *                               event notification host port error
 *  11/28/23  MG   DCSG01572600: Added strings for id trap query trace messages
 *  11/08/23  KD   DCSG01549151: Added vdm send fail TLP error trace message
 *  09/11/23  KD   DCSG01553163: Updated SBR not supported error message
 *  09/07/23  SYI  DCSG01558549: CSET DCSG01555244: Modify and add traces for G2H skip removal
 *  09/07/23  KD   DCSG01558084: CSET of DCSG01530513: Add error traces for VDM & M2M
 *                               validation failures
 *  09/01/23  SYI  DCSG01554529: Add warning trace for 1:1 = off scenario
 *  08/23/23  SYI  DCSG01550043: Add Resizable Bar Invalid Bar Number trace
 *  08/07/23  SYI  DCSG01548056: Add BDF print for non-prefetchable memory run out case
 *  08/07/23  SYI  DCSG01541472: CSET DCSG01532070: Add debug traces for new addrtrap sm api
 *  08/03/23  AH   DCSG01470697: Add support for PCIE to PCI-X bridge
 *  07/27/23  KD   DCSG01533937: CSET DCSG01511850: Add error traces for DPR enabled
 *                 station property get failures
 *  07/12/23  SYI  DCSG01522739: Add Resizable Bar related traces
 *  07/05/23  LT   DCSG01522376: CSET DCSG01520002:Add and change some vDSP related trace
 *                               for debug
 *  06/16/23  KB   DCSG01499474: CSET DCSG01490019: Add mcpu error traces for
 *                 debug improvement
 *  06/01/23  RS   DCSG01449071: Debug traces for setting and resetting 10-bit TagSB
 *  06/05/23  SS   DCSG01499545: Add trace for failure on reserving NonPF memory for P2P
 *  05/30/23  ASV  DCSG01448958: Added debug traces related to Generic utility SMAPI.
 *  05/29/23  ASV  DCSG01488194: Added debug traces related to PRBS SMAPI
 *  05/07/23  ASV  DCSG01488007: Debug Traces for Link training and Hardware Eye Features
 *  04/24/23  SYI  DCSG01465652: Remove unused Atlas1 fabric traces
 *  04/17/23  SR   DCSG01458173: Add mcpu invalid length error trace.
 *  04/04/23  GS   DCSG01467353: Add mcpu msg type & msg send error trace messages
 *  03/30/23  SYI  DCSG01456970: CSET DCSG01442554: Add Trace for EP skip removal corner case
 *  03/27/23  KD   DCSG01459157: Add mcpu msg payload error trace messages.
 *  03/01/23  GS   DCSG01436330: Add traces to enhance debug efficiency in SMAPI
 *  02/21/23  KD   DCSG01385629: SM API SPDM Certificate provisioning trace defines
 *  02/15/23  RS   DCSG01409752: CSET DCSG01396207: Add a trace to report autonomous
 *                               power-on of SHPC slot
 *  02/10/23  LT   DCSG01314161: Add traces to support vDSP binding/unbinding feature
 *  02/06/23  GH   DCSG01385683: Add trace messages for HAM message interrupt support
 *  02/02/23  SYI  DCSG01417147: CSET DCSG01392288: Add detail trace for allocation failure case
 *  12/13/22  SYI  DCSG01377538: Modify trace print to avoid possible NULL pointer access
 *  11/25/22  AD   DCSG01369219: CSET of DCSG01352747: Add traces related to
 *                               HP handling
 *  11/11/22  SAN  DCSG01358623: CSET DCSG01343184: Traces to report
 *                               phys -> synth P2P mapping
 *  11/02/22  ASV  DCSG01329196: Traces for port performance counters SM API
 *  11/02/22  SYI  DCSG01352580: Add traces for AddrTrap, ChoiceDlut SM_API, and
 *                               SM_API Access Page
 *  08/05/22  SAN  DCSG01284967: Traces for TLP FIFO FW-detected errors
 *  07/25/22  PS   DCSG01268138: CSET DCSG00970731:Add warning trace for
 *                               DS which does not support ARI capability
 *  07/07/22  SYI  DCSG01260723: Add trace for invalid ACS setting for DS address traps
 *  06/10/22  SR   DCSG01209522: Add a generic SM API error string.
 *  06/01/22  PN   DCSG01215731: CSET DCSG01081973: Added trace for link
 *                               training change in PCIe SBR
 *  05/27/22  SYI  DCSG01215723: CSET DCSG01098433: Add traces for FW initiated DS SBR
 *  05/20/22  GH   DCSG01215711: CSET DCSG01148580: Added trace for TLP msg
 *                               forwarding across fabric not supported
 *  05/18/22  SYI  DCSG01113431: CSET DCSG01036776: Added trace for tracking dev HP
 *                               and fabric notification
 *  05/16/22  SAN  DCSG01214690: CSET DCSG01119870: Traces to display PCI BAR KB/MB/GB
 *  04/13/22  SR   DCSG01120095: Add trace messages for mutex failures
 *  04/11/22  MS   DCSG01132838: CSET DCSG01113388: DS Link State Handling
 *                               Enhancement Traces
 *  04/04/22  SS   DCSG01131686: Re-base latest SM related traces from Atlas1
 *  04/04/22  RS   DCSG01113389: CSET DCSG00970733: Add trace for user defined delay
 *                               before device probe
 *  03/25/22  MS   DCSG01131506: CSET DCSG01113394: Add traces for link reset
 *                               state machine
 *  02/14/22  SAN  DCSG01113139: CSET DCSG00310787: Traces for port clock from port
 *                               options config page
 *  02/14/22  SYI  DCSG01113306: Add trace for Fabric
 *  02/11/22  SYI  DCSG01139519: CSET DCSG01005514: Add trace for Fabric route cfg errors
 *                               Relocate MaxFabricHash and MaxRouteCount from
 *                               global parameter cfg page to page 0xEE30.
 *                               Renamed page 0xEE30 from DomainList to FabricOpt
 *  02/10/22  AD   DCSG01136801: Add trace for station table mutex
 *  02/10/22  SYI  DCSG01113365: CSET DCSG00983307: Modify trace for fabric link
 *                               exchange failure
 *  02/08/22  SYI  DCSG01136312: CSET DCSG00834909: Modify FLR trace to display IsFabricEp
 *  01/20/22  SAN  DCSG01112300: Traces for P2M FIFO full & MSI send
 *  01/17/22  SAN  DCSG00987099: Update BSW specific traces
 *  11/11/21  SR   DCSG01051830: Add traces for PEX station port reg update
 *  08/22/21  SAN  DCSG01019925: CSET DCSG00944692: Traces for task scheduling failures
 *  08/20/21  PT   DCSG00435636: Add traces for host port reconfiguration
 *  08/06/21  SYI  DCSG01012195: Add trace to indicate TLP completion send fail
 *  07/01/21  SAN  DCSG00933025: Traces for ATS invalidate req TLP tracking
 *  06/24/21  SYI  DCSG00989386: Add trace for no available address trap error
 *  06/11/21  MC   DCSG00983362: Add trace to indicate GDMA resource unavailable
 *  05/26/21  SAN  DCSG00969156: Traces for Non-RLUT mode
 *  04/29/21  SYI  DCSG00815502: Port SRIOV Trace from Atlas1
 *  04/27/21  ASV  DCSG00382644: Trace Messages for clearing MPT CRS in BSW Mode
 *  04/16/21  KB   DCSG00949236: Updated strings for switch operating modes
 *  03/23/21  JY   DCSG00930827: CSET DCSG00428037 synthetic MPT PCIe AER capability
 *  02/22/21  SR   DCSG00908125: Change format specifier for lane count display
 *  05/29/20  VP   DCSG00233398: Add trace for runtime disable of MPT EP
 *  04/20/20  SAN  DCSG00159317: Add strings for external switch ports
 *  03/16/20  VP   PEXSW-1629: Traces for DPC events
 *  01/16/20  SAN  PEXSW-1587: Traces for PCIe message forwarding
 *  12/19/19  HS   PEXSW-1518: Add SM traces for DS port assign/release
 *  12/26/19  SAN  PEXSW-1419: Traces for requested reset type probe errors
 *  12/19/19  SAN  PEXSW-1553: Include command ID in HICUP error trace messages
 *  12/06/19  SAN  PEXSW-1144: Add HICUP related traces
 *  12/06/19  SAN  PEXSW-1542: Trace for RcTx DMA busy during PCI config operation
 *  11/04/19  MC   PEXSW-1491: Trace message for Port and Port Lane Error Counters
 *  10/22/19  SAN  PEXSW-1475: Trace for initial link status probe pre-delay
 *  10/18/19  SAN  PEXSW-1472: Traces for link up/down timeouts during SBR
 *  10/02/19  SAN  PEXSW-1442: Traces for more errors & EP resets
 *  09/30/19  SAN  PEXSW-1392: Add expansion ROM related traces
 *  09/17/19  SAN  PEXSW-683: Trace message for 2 x1 ports
 *  08/24/19  SAN  PEXSW-1050: Trace messages for station port config
 *  08/16/19  SAN  PEXSW-1376: Trace message for PCI enum start & pre-delay
 *  08/14/19  SAN  PEXSW-1375: Trace message for additional error conditions
 *  08/08/19  PU   PEXSW-1364: Trace message for disabled super host management
 *  08/02/19  SAN  PEXSW-1332: Trace message for CRS timeout on HP insert
 *  07/29/19  PU   PEXSW-1325: Added SM related Debug/Error strings
 *  07/22/19  SAN  PEXSW-1290: Revise some config page mask warning messages
 *  07/15/19  SAN  PEXSW-1320: Strings for additional enum resource issues
 *  05/19/19  SAN  PEXSW-100: String for per-station DPR enable
 *  03/25/19  SAN  PEXSW-674: Strings for enumeration details & errors
 *  03/13/19  SAN  PEXSW-980: Strings for physical EP in bad state
 *  03/07/19  SAN  PEXSW-968: Strings for switch ID update & switch reset
 *  02/21/19  SAN  PEXSW-910: Strings for physical endpoint reset
 *  02/15/19  SAN  PEXSW-927: Strings to report link prop & register logging
 *  01/29/19  SAN  PEXSW-847: Add string for fabric exchange schedule error
 *  01/15/19  PU   PEXSW-713: Add Debug String for SM API
 *  01/14/19  SAN  PEXSW-826: Update enum mem strings to use 2^x
 *  12/26/18  SAN  PEXSW-679: Add strings for link BW notification
 *  12/07/18  PU   PEXSW-750: Add More HAM Trace Debug Strings
 *  11/24/18  SAN  PEXSW-109: Add host flags when new host created
 *  11/16/18  PU   PEXSW-712: Add HAM Trace Debug Strings
 *  11/08/18  SAN  PEXSW-696: Add message to log management port tagSB value
 *  09/13/18  SAN  PEXSW-381: Add log messages for multi-gDMA errors
 *  08/16/18  SAN  PEXSW-513: Change lane count format from HEX -> DEC
 *  08/10/18  SAN  PEXSW-411: Add log messages for MPT resource assign issues
 *  07/24/18  SAN  PEXSW-442: Add log messages for why station reset needed
 *  01/30/18  KAM  SCGCQ01576122: Updates for MCPU messaging
 *  11/05/17  SAN  SCGCQ01258258: Update DS count string & other minor updates
 *  06/08/17  SAN  SCGCQ01356742: Add string to show switch mode details
 *  05/01/17  SAN  SCGCQ01232346: Add synthetic gDMA related strings
 *  02/14/17  JM   SCGCQ01276361: Fix merge issues.
 *  02/09/17  JM   SCGCQ01274377: Removed Port LED Num strings related to
 *                                support for InFrame Mux.
 *  01/30/17  SAN  SCGCQ01232293: Add TWC related string
 *  12/15/16  SAN  SCGCQ01208459: Add string for reporting chip HW IDs
 *  12/06/16  SAN  SCGCQ01051222: Add messages for PCIe VDM TLP handling
 *  11/07/16  BP   SCGCQ01205045: Added invalid operation mode message
 *  08/23/16  SAN  SCGCQ01152325: Update some entries for Atlas
 *  06/02/16  SAN  SCGCQ01065884: Add MSI/MSI-X related strings
 *  05/19/16  SAN  SCGCQ01044018: EP->Host INTx TLP forwarding error strings
 *  05/11/16  SAN  SCGCQ01085147: Add TLP FIFO overflow error string
 *  04/19/16  SAN  SCGCQ01065834: Additional config page options error strings
 *  02/20/16  SAN  SCGCQ00868570: Add PCIe Manager config page trace strings
 *  02/08/16  SAN  SCGCCQ1012239: Add PCIe MPS related trace strings
 *  01/20/16  SAN  SCGCQ01012051: Add PCIe Hot Plug trace strings
 *  01/05/16  SAN  SCGCQ01003384: Add PCIe DPC trace strings
 *  10/20/15  KAM  SCGCQ00938813: Initial Version
 *
 * Description
 * ------------
 * This file contains PCIe Manager debug and print strings
 *
 *-------------------------------------------------------------------------
 */

#ifndef PMG_TRACEDEBUGSTRINGS_H_INCL
#define PMG_TRACEDEBUGSTRINGS_H_INCL


/** Note: the content of this file should not be used directly.
 *  The build process uses this to create pmgTraceDebug.c and
 *  pmgTraceDebug.h, which should be used.
 *
 *  These should be used like this:
 *  PMG_TRACE4_MACRO(PMG_TRACE_STR_STARTIO,
 *  PMG_TRACE_IOPATH_MED, ((DevHandle << 16) | Mid),
 *  ptrDevice->Flags.Word, cdb, lba );
 *
 *  NOTE: ALL constants MUST start with PMG_TRACE_STR_ in order
 *  to be used for pmgTraceDebug.c/pmgTraceDebug.h
 */
#define PMG_TRACE_STR_TIMESTAMP                     "[%d:%d]: "
#define PMG_TRACE_STR_INIT_START                    "Init start [Mode:Virtual Switch(VS) TraceMask:%04Xh]\r\n"
#define PMG_TRACE_STR_INIT_END                      "...init complete\r\n"
#define PMG_TRACE_STR_SHUTDOWN_START                "Initiate shutdown...\r\n"
#define PMG_TRACE_STR_SHUTDOWN_END                  "...shutdown complete\r\n"
#define PMG_TRACE_STR_DBG_REG_READ                  "REG_RD(%08X)=%08X\r\n"
#define PMG_TRACE_STR_DBG_REG_WRITE                 "REG_WR(%08X, %08X)\r\n"
#define PMG_TRACE_STR_CFG_RESET_SWITCH              "CFG: Reset switch due to configuration changes\r\n"
#define PMG_TRACE_STR_CFG_CLEAR_SBR_RESETS          "CFG: Release resets set by SBR\r\n"
#define PMG_TRACE_STR_STN_RESET_SBR                 "CFG: Stations placed under reset by SBR:%04Xh\r\n"
#define PMG_TRACE_STR_STN_RESET_ASSERT              "CFG: Assert reset for station %02d\r\n"
#define PMG_TRACE_STR_STN_RESET_CLEAR               "CFG: Clear reset for station %02d\r\n"
#define PMG_TRACE_STR_PSB_MAV_RESET_ASSERT          "CFG: Assert reset for PSB & Maverick\r\n"
#define PMG_TRACE_STR_PSB_MAV_RESET_CLEAR           "CFG: Clear reset for PSB & Maverick\r\n"
#define PMG_TRACE_STR_PRE_DELAY_FOR_LINKS           "CFG: Pre-delay %dms for links to come up\r\n"
#define PMG_TRACE_STR_CFG_SET_UP_TO_MGMT            "CFG: Set upstream port to management (%02Xh --> %02Xh)\r\n"
#define PMG_TRACE_STR_CFG_SET_STN_CFG               "CFG: Set stn %d config %04Xh --> %04Xh\r\n"
#define PMG_TRACE_STR_CFG_SKIP_STN_CFG_DPR_EN       "CFG: -- S%d DPR enabled, *SKIP* set config %04Xh --> %04Xh --\r\n"
#define PMG_TRACE_STR_CFG_SET_STN_PORT_TYPES        "CFG: Set stn %d port types %08Xh --> %08Xh\r\n"
#define PMG_TRACE_STR_CFG_SET_PORT_CLOCK_MODES      "CFG: Set port clock mode %d (%08Xh --> %08Xh)\r\n"
#define PMG_TRACE_STR_CFG_SET_PORT_FORCE_DISABLE    "CFG: Force disable P%02d (specified per config)\r\n"
#define PMG_TRACE_STR_STN_PORT_CONFIG               "CFG: S%d: Port Config = %04Xh\r\n"
#define PMG_TRACE_STR_STN_PORT_CONFIG_DISABLED      "CFG: S%d: Port Config =  -X-  (DISABLED)\r\n"
#define PMG_TRACE_STR_STN_DPR_EN_MASK               "CFG: DPR enabled in station(s) (mask=%04Xh)\r\n"
#define PMG_TRACE_STR_STN_NON_RLUT_MODE_EN_MASK     "CFG: Non-RLUT mode enabled in station(s) (mask=%04Xh)\r\n"
#define PMG_TRACE_STR_CFG_SET_SWITCH_ID             "CFG: Set switch ID: Domain=%d SwNum=%d (%08Xh=%04Xh)\r\n"
#define PMG_TRACE_STR_CFG_TMUX_NOT_ENABLED          "CFG: TMUX Not Enabled\r\n"
#define PMG_TRACE_STR_SET_STN_TAGSB                 "CFG: Set tagSB in station %02d = %dms (0=Disabled)\r\n"
#define PMG_TRACE_STR_SET_DEV_TAGSB                 "CFG: Set tagSB of device = %dms (0=Disabled) \r\n"
#define PMG_TRACE_STR_SET_MGMT_TAGSB                "CFG: Set management port tagSB = %dus (%dms)\r\n"
#define PMG_TRACE_STR_DS_TAGSB_CTRL_LIMIT_8BIT      "P%02d: Limit DS tagSB to 8b (connected dev [%02X:%02X] is Gen%d)\r\n"
#define PMG_TRACE_STR_DS_TAGSB_CTRL_RESTORE         "P%02d: Restore DS port tagSB to 8b/10b per requester\r\n"
#define PMG_TRACE_STR_CFG_PAGE_INVALID_OP_MODE      "CFG: Invalid operating mode (%02Xh), revert to Smart Switch mode\r\n"
#define PMG_TRACE_STR_CFG_PAGE_CHANGE_OP_MODE       "CFG: Change chip mode: %cSW(%d) --> %cSW(%d)\r\n"
#define PMG_TRACE_STR_CFG_PAGE_DISPLAY_OP_MODE      "CFG: Chip mode: %cSW(%d)\r\n"
#define PMG_TRACE_STR_CFG_PAGE_SINGLE_MPT_MODE      "CFG: Operating in Single MPT mode (1 MPT for all hosts)\r\n"
#define PMG_TRACE_STR_CFG_PAGE_HICUP_MSG_DISABLE    "CFG: Disabled HICUP messaging\r\n"
#define PMG_TRACE_STR_CFG_PAGE_FORCE_NON_RLUT_MODE  "CFG: Enable Non-RLUT mode in all stations\r\n"
#define PMG_TRACE_STR_CFG_PAGE_NO_GBL_OPT           "CFG: Switch config & global opt not provided, revert to defaults\r\n"
#define PMG_TRACE_STR_CFG_PAGE_USE_DEF_STN_CFG      "CFG: Invalid station %d config (%02Xh), revert to default (%02Xh)\r\n"
#define PMG_TRACE_STR_CFG_PAGE_TAGSB_LOW            "CFG: Tag scoreboard value (%dms) exceeds min, override to %dms\r\n"
#define PMG_TRACE_STR_CFG_PAGE_TAGSB_HIGH           "CFG: Tag scoreboard value (%dms) exceeds max, override to %dms\r\n"
#define PMG_TRACE_STR_CFG_PAGE_STN_INVALID_INDX     "CFG: Station[%d] is not valid station number, entry shall be ignored\r\n"
#define PMG_TRACE_STR_CFG_PAGE_STN_DUP              "CFG: Duplicate config entry for station[%d], latest entry shall be applied\r\n"
#define PMG_TRACE_STR_CFG_PAGE_STN_TAGSB_LOW        "CFG: Station[%d] tag scoreboard value (%dms) exceeds min, override to %dms\r\n"
#define PMG_TRACE_STR_CFG_PAGE_STN_TAGSB_HIGH       "CFG: Station[%d] tag scoreboard value (%dms) exceeds max, override to %dms\r\n"
#define PMG_TRACE_STR_CFG_PAGE_ENUM_RSV_BUS_LOW     "CFG: PCI enum reserved bus count (%d) less than min, override to %d\r\n"
#define PMG_TRACE_STR_CFG_PAGE_ENUM_RSV_BUS_HIGH    "CFG: PCI enum reserved bus count (%d) exceeds max, override to %d\r\n"
#define PMG_TRACE_STR_CFG_PAGE_ENUM_RSV_NONPF_LOW   "CFG: PCI enum resv Non-PF (2^%d) mem less than min, override to 2^%d\r\n"
#define PMG_TRACE_STR_CFG_PAGE_ENUM_RSV_NONPF_HIGH  "CFG: PCI enum resv Non-PF (2^%d) mem exceeds max, override to 2^%d\r\n"
#define PMG_TRACE_STR_CFG_PAGE_ENUM_RSV_PF_LOW      "CFG: PCI enum resv PF mem (2^%d)less than min, override to 2^%d\r\n"
#define PMG_TRACE_STR_CFG_PAGE_ENUM_RSV_PF_HIGH     "CFG: PCI enum resv PF mem (2^%d) exceeds max, override to 2^%d\r\n"
#define PMG_TRACE_STR_CFG_PAGE_ENUM_RSV_IO_LOW      "CFG: PCI enum resv I/O port space (2^%d) less than min, override to 2^%d\r\n"
#define PMG_TRACE_STR_CFG_PAGE_ENUM_RSV_IO_HIGH     "CFG: PCI enum resv I/O port space (2^%d) exceeds max, override to 2^%d\r\n"
#define PMG_TRACE_STR_CFG_PAGE_HP_REM_DELAY_LOW     "CFG: Synth HP delay after remove (%dms) exceeds min, override to %dms\r\n"
#define PMG_TRACE_STR_CFG_PAGE_HP_REM_DELAY_HIGH    "CFG: Synth HP delay after remove (%dms) exceeds max, override to %dms\r\n"
#define PMG_TRACE_STR_CFG_PAGE_HP_INS_DELAY_LOW     "CFG: Synth HP delay after insert (%dms) exceeds min, override to %dms\r\n"
#define PMG_TRACE_STR_CFG_PAGE_HP_INS_DELAY_HIGH    "CFG: Synth HP delay after insert (%dms) exceeds max, override to %dms\r\n"
#define PMG_TRACE_STR_CFG_PAGE_HP_ATTN_DELAY_LOW    "CFG: Synth HP delay after Attn button (%dms) exceeds min, override to %dms\r\n"
#define PMG_TRACE_STR_CFG_PAGE_HP_ATTN_DELAY_HIGH   "CFG: Synth HP delay after Attn button (%dms) exceeds max, override to %dms\r\n"
#define PMG_TRACE_STR_CFG_PAGE_DPC_CLEAR_DELAY_LOW  "CFG: DPC event clear delay (%dms) exceeds min, override to %dms\r\n"
#define PMG_TRACE_STR_CFG_PAGE_DPC_CLEAR_DELAY_HIGH "CFG: DPC event clear delay (%dms) exceeds max, override to %dms\r\n"
#define PMG_TRACE_STR_CFG_PAGE_PORTS_MISSING        "CFG: WARN: Port opt missing in P%d->%d (A=%08Xh M=%08Xh)\r\n"
#define PMG_TRACE_STR_CFG_PAGE_PORT_NUM_ERR         "CFG: ERROR: Port number %d invalid in entry %d\r\n"
#define PMG_TRACE_STR_CFG_PAGE_PORT_TYPE_ERR        "CFG: ERROR: Port type %02d invalid for P%d in entry %d\r\n"
#define PMG_TRACE_STR_CFG_PAGE_PORT_OPT_PROVIDED    "CFG: ERROR: P%d opt in entry %d already provided in a prev entry\r\n"
#define PMG_TRACE_STR_CFG_PAGE_PORT_CLOCK_MODE_ERR  "CFG: ERROR: P%d clock mode (%d) invalid in entry %d\r\n"
#define PMG_TRACE_STR_CFG_PAGE_PORT_PHYS_NUM_ERR    "CFG: ERROR: DS phys slot # %02Xh invalid for P%d in entry %d\r\n"
#define PMG_TRACE_STR_CFG_PAGE_PORT_PHYS_NUM_NONE   "CFG: ERROR: DS phys slot # for P%d not provided in entry %d\r\n"
#define PMG_TRACE_STR_CFG_PAGE_PORT_PHYS_NUM_RSVD   "CFG: ERROR: DS phys slot num %.04Xh for P%d in entry %d is reserved\r\n"
#define PMG_TRACE_STR_CFG_PAGE_PORT_PHYS_NUM_USED   "CFG: WARN: DS phys slot # %02Xh for P%d in entry %d already used. Check config for correctness\r\n"
#define PMG_TRACE_STR_CFG_PAGE_NO_HOST_OPT          "CFG: WARN: Host synthetic opt not provided, revert to defaults\r\n"
#define PMG_TRACE_STR_CFG_PAGE_HOST_PORTS_MISSING   "CFG: WARN: Host opt missing in %d->%d (A=%08Xh M=%08Xh)\r\n"
#define PMG_TRACE_STR_CFG_PAGE_NOT_HOST_PORT        "CFG: ERROR: P%d in Host opt entry %d is not a host port\r\n"
#define PMG_TRACE_STR_CFG_PAGE_HOST_OPT_PROVIDED    "CFG: ERROR: Host %d opt in entry %d already provided in a prev entry\r\n"
#define PMG_TRACE_STR_CFG_PAGE_NOT_1TO1             "CFG: WARN: H%02d: 1:1 off mode is no longer supported, default to 1:1 mode (entry %d)\r\n"
#define PMG_TRACE_STR_CFG_PAGE_HOST_HW_VAL_NOT_1TO1 "CFG: H%02d: ERROR: Use HW values flag only supported in 1:1 mode (entry %d)\r\n"
#define PMG_TRACE_STR_CFG_PAGE_DS_COUNT_LOW         "CFG: WARN: H%02d synth DS count(%d) lower than assigned phys port count(%d)\r\n"
#define PMG_TRACE_STR_CFG_PAGE_DS_COUNT_HIGH        "CFG: ERROR: H%02d synth DS count(%d) too high, limiting to max(%d)\r\n"
#define PMG_TRACE_STR_CFG_PAGE_GDMA_MULT_WARN       "CFG: WARN: Multi-gDMA set but gDMA disabled in host opt entry %d\r\n"
#define PMG_TRACE_STR_CFG_PAGE_MASK_NOT_DS_PORT     "CFG: WARN: #%d: Ports in DS->H mask %d->%d not DS (M=%08Xh)\r\n"
#define PMG_TRACE_STR_CFG_PAGE_MASK_DS_ASSIGNED     "CFG: WARN: #%d: Ports in DS->H mask %d->%d already assigned (M=%08Xh)\r\n"
#define PMG_TRACE_STR_CFG_PAGE_OEM_FAMILY_CHECK_EN  "CFG: OEM Family ID check enabled, OEM family ID: %04Xh\r\n"
#define PMG_TRACE_STR_CFG_PAGE_INSTANCE_ID_DISABLED "CFG: Failed to read Multiswitch Firmware Update Page. Status:0x%X\r\n"
#define PMG_TRACE_STR_CFG_BSW_SET_DS_SLOT           "CFG: DS P%d phys slot #%02Xh (Set?:%c)\r\n"
#define PMG_TRACE_STR_CFG_PAGE_HP_INSERT_DELAY      "CFG: Device probe will be delayed by %d ms on HP insert event\r\n"
#define PMG_TRACE_STR_CFG_BSW_CLEAR_MPT_CRS         "CFG: Released MPT CRS in Base mode\r\n"
#define PMG_TRACE_STR_CFG_BSW_PCIE_RESET_CB_ERR     "CFG: ERROR: Unable to register CB for BSW PCIe reset events\r\n"
#define PMG_TRACE_STR_CFG_LINK_EVENT_CB_ERR         "CFG: ERROR: Unable to register CB for PCIe link events\r\n"
#define PMG_TRACE_STR_CFG_ERR_BCST_CTX_INFO_FAIL    "CFG: ERROR: Memory alloc failed for global MCTP disc bcst cmd ctx/s tracker\r\n"
#define PMG_TRACE_STR_CFG_ERR_BCST_CTX_ALLOC_FAIL   "CFG: ERROR: Memory alloc failed for global MCTP disc bcst cmd ctx/s\r\n"
#define PMG_TRACE_STR_CFG_RLUT_FULL_EVENT_CB_ERR    "CFG: ERROR: Unable to register CB for RLUT full events\r\n"
#define PMG_TRACE_STR_ENUM_START                    "Enumerate PCI bus...\r\n"
#define PMG_TRACE_STR_EROM_FLASH_COPY               "EROM: Copy %dKB from flash (%08Xh-->%06Xh)\r\n"
#define PMG_TRACE_STR_EROM_MEM_ALLOC_ERROR          "EROM: ERROR: Unable to allocate  %dKB for MPT Expansion ROM\r\n"
#define PMG_TRACE_STR_ENUM_PROBE_BUS_LIMIT_ERROR    "Enum: ERROR: Probe of bus %02Xh exceeds bus resource limit (%02Xh)\r\n"
#define PMG_TRACE_STR_ENUM_SRIOV_INV_SYSPS_ERROR    "Enum: ERROR: SRIOV BDF %06X DsParentPort:hostPort %04X EpSupPageSz %08X with invalid maxSysPageSzShift %02X\r\n"
#define PMG_TRACE_STR_ENUM_SRIOV_USER_SYSPS         "Enum: SRIOV: BDF %06X DsParentPort:hostPort:maxSysPageSzShift %06X EpSupPageSz %08X MaxSupPageSz %08X\r\n"
#define PMG_TRACE_STR_ENUM_SRIOV_USER_SYSPS_WARN    "Enum: WARN: SRIOV: EpSupPageSz %08X MaxSupPageSz %08X does not comply to Spec SysPageSz Support requirement\r\n"
#define PMG_TRACE_STR_ENUM_ADD_P2P_INTERNAL         "Enum: Add %02X:%02X.0: %08X (Int P%d)\r\n"
#define PMG_TRACE_STR_ENUM_ADD_P2P_EXTERNAL         "Enum: Add %02X:%02X.%X: %08X (Ext P2P)\r\n"
#define PMG_TRACE_STR_ENUM_ADD_EP                   "Enum: Add %02X:%02X.%X: %08X (EP)\r\n"
#define PMG_TRACE_STR_ENUM_BAR_ASSIGN_BYTES         "Enum:   B%d: %02X_%08X %3dB\r\n"
#define PMG_TRACE_STR_ENUM_BAR_ASSIGN_KILOBYTES     "Enum:   B%d: %02X_%08X %3dK\r\n"
#define PMG_TRACE_STR_ENUM_BAR_ASSIGN_MEGABYTES     "Enum:   B%d: %02X_%08X %3dM\r\n"
#define PMG_TRACE_STR_ENUM_BAR_ASSIGN_GIGABYTES     "Enum:   B%d: %02X_%08X %3dG\r\n"
#define PMG_TRACE_STR_ENUM_SRIOV_PCIE_QUERY         "Enum: SRIOV: Query BDF %06X barOffset:barNum %06X i %02X barVal %08X\r\n"
#define PMG_TRACE_STR_ENUM_FOUND_LARGER_RB_CAP      "Enum: Found Larger RB IsSriovBar:BarNum %04X cur BarSize %08X_%08X flags %x\r\n"
#define PMG_TRACE_STR_ENUM_BAR_ASSIGN_FAIL          "Enum:   B%d: <ERROR>   %3d%c (Exceeds limit) [EP_%04X]\r\n"
#define PMG_TRACE_STR_ENUM_BAR_ASSIGN_FAIL_DETAIL   "Enum:   barAddr %08X_%08X barLimit %08X_%08X\r\n"
#define PMG_TRACE_STR_ENUM_SRIOV_BAR_FAIL_DETAIL    "Enum:   Flags %08X TotalVFs %04X\r\n"
#define PMG_TRACE_STR_ENUM_16B_IO_BAR               "Enum:   B%d: <ERROR>   %3dB (16b I/O unsupported) [EP_%04X]\r\n"
#define PMG_TRACE_STR_ENUM_RES_ASSIGN_FAIL          "Enum: [%02X:%02X.%X]: WARN: Resources assign failed\r\n"
#define PMG_TRACE_STR_ENUM_CRS_TIMEOUT              "Enum: [%02X:%02X.%X]: Timeout (%dms) waiting for CRS to halt\r\n"
#define PMG_TRACE_STR_ENUM_CRS_LONG_TIME            "Enum: [%02X:%02X.%X]: Required %dms until CRS replies stopped\r\n"
#define PMG_TRACE_STR_ENUM_SLOT_SHPC_MANAGED        "Enum: %02X:%02X.%X: DS P%d managed by SHPC\r\n"
#define PMG_TRACE_STR_ENUM_FEATURE_CONFLICT_1       "Enum: Skip Address Assignment Mode Conflict with H%02d SystemPageSizeMaxEn force off\r\n"
#define PMG_TRACE_STR_ENUM_FEATURE_CONFLICT_2       "Enum: Skip Address Assignment Mode Conflict with PfNonPfRbCapMaxEn:VfNonPfRbCapMaxEn %04X force off\r\n"
#define PMG_TRACE_STR_ENUM_DISPLAY_MODE             "Enum: Mode(U8):StartBit(U8):GExtDsACSCtrl(U8) %06X CfgPg CustomAddrEn(U8):Param0(U8):gExtDsACSCtrl(U8) %06X ParamErr %02X\r\n"
#define PMG_TRACE_STR_ENUM_MODE_GACS_WARN           "Enum: WARN Mode %02X with no global external DS ACS Control Set\r\n"
#define PMG_TRACE_STR_ENUM_MODE_32BIT_BAR_WARN      "Enum: WARN Mode %02X with bar %d as 32bit mem bar\r\n"
#define PMG_TRACE_STR_PCIE_L1_SUBSTATES_ENUM_DS     "Enum: %02X:%02X.%X:DS P%d: L1 Substates enabled\r\n"
#define PMG_TRACE_STR_PCIE_L1_SUBSTATES_ENUM_US     "Enum: %02X:%02X.%X:US P%d: L1 Substates enabled\r\n"
#define PMG_TRACE_STR_MSI_VECTOR_REGISTER_ISR       "Dev %04X: Reg ISR for MSI[%Xh] (A=%08Xh D=%02Xh)\r\n"
#define PMG_TRACE_STR_MSI_VECTOR_DEREGISTER_ISR     "[%02X:%02X.%X]: Deregister ISR for MSI[%Xh]\r\n"
#define PMG_TRACE_STR_MSI_VECTOR_DEREGISTER_ISR_ERR "[%02X:%02X.%X]: ERROR: Unable to deregister ISR for MSI[%Xh]\r\n"
#define PMG_TRACE_STR_MSI_FAILED_MSG                "DS BDF %06X OffsetPciMsi %02X registerMsiFailed %d status = %0X. Hot plugs may not be detected.\r\n"
#define PMG_TRACE_STR_CHIP_HW_ID                    "HW ID: Chip=%04X %02X Lanes=%X Stations=%d\r\n"
#define PMG_TRACE_STR_PORT_TYPE_HDR                 "-- PORT TYPES (0=DS 1=Fabric 2=Mgmt 3=Host) --\r\n"
#define PMG_TRACE_STR_PORT_PROP                     "P%02d (S%d P%02d): Type=%d\r\n"
#define PMG_TRACE_STR_PCIE_PROP_INT_PORT_INVALID    "ERROR: Attempt to update PCIe prop of int port(%d) outside valid range(%d)\r\n"
#define PMG_TRACE_STR_HOST_GBUS_ASSIGN              "H%02d: Assigned reserved bus %02Xh\r\n"
#define PMG_TRACE_STR_HOST_GBUS_RES_ERROR           "H%02d: ERROR: No reserved bus available\r\n"
#define PMG_TRACE_STR_HOST_CREATE                   "H%02d: Created Host (Tree levels=%d (Flags2[31:16],Flags[15:0])=%08Xh DsCount=%d)\r\n"
#define PMG_TRACE_STR_HOST_PORT_RELEASE_CRS         "H%02d: Release CFG retry (S%dP%d)\r\n"
#define PMG_TRACE_STR_HOST_MPT_SINGLE_MPT0_ALLOCED  "ERROR: MPT 0 already allocated to a host (Single MPT mode)\r\n"
#define PMG_TRACE_STR_MPT_GBUS_ASSIGN               "MPT %d: Assigned reserved bus %02Xh\r\n"
#define PMG_TRACE_STR_MPT_NO_GBUS_ERROR             "ERROR: No reserved buses available for MPT EPs\r\n"
#define PMG_TRACE_STR_MPT_GBUS_ASSIGN_ERROR         "MPT %d: ERROR: No reserved bus available\r\n"
#define PMG_TRACE_STR_HOST_NO_MPT_RES               "H%02d: ERROR: No MPT resource available for host\r\n"
#define PMG_TRACE_STR_HOST_MPT_ASSIGN_ERR           "H%02d: ERROR: Unable to assign MPT %d to host (status=%d)\r\n"
#define PMG_TRACE_STR_HOST_INVALID_MPT0_HOST        "Invalid host port number %u configured for MPT 0\r\n"
#define PMG_TRACE_STR_HOST_MPT_MULTIPLE_REQUEST     "ERROR: MPT 0 is already allocated to a the configured host port\r\n"
#define PMG_TRACE_STR_HOST_MPT0_CONFIG              "MPT 0 is configured for host port %u\r\n"
#define PMG_TRACE_STR_HOST_NO_GDMA_RES              "H%02d: ERROR: No GDMA resource available for host\r\n"
#define PMG_TRACE_STR_HOST_GDMA_ASSIGN_ERR          "H%02d: ERROR: Unable to assign gDMA VF%d to host\r\n"
#define PMG_TRACE_STR_SYNTH_PORT_CREATE_UP          "H%02d: Created Synth UP (ptrMgDev=%p)\r\n"
#define PMG_TRACE_STR_SYNTH_PORT_CREATE_DS          "H%02d: Created Synth DS P%02d (ptrMgDev=%p)\r\n"
#define PMG_TRACE_STR_LINK_UP                       "~~ Port %d: Link UP ~~\r\n"
#define PMG_TRACE_STR_LINK_DOWN                     "~~ Port %d: Link DOWN ~~\r\n"
#define PMG_TRACE_STR_DS_INT_FIFO_FULL              "ERROR: No space in DS int FIFO for [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_DS_MSI_NOT_ASSIGNED           "ERROR: MSI not assigned to DS P%02d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_INT_P2P_ASSIGN                "H%02d: <== Assign int P2P Port:BDF %08X (%04X_%04X)\r\n"
#define PMG_TRACE_STR_EXT_P2P_ASSIGN                "H%02d: <== Assign ext P2P Port:BDF %08X (%04X_%04X)\r\n"
#define PMG_TRACE_STR_SYNTH_EN_EP_ASSIGN            "H%02d: <== Assign Enabler EP (%04X_%04X)\r\n"
#define PMG_TRACE_STR_SYNTH_MPT_ASSIGN              "H%02d: <== Assign MPT %d EP (%04X_%04X)\r\n"
#define PMG_TRACE_STR_DS_DEV_ASSIGN                 "H%02d: <== Assign EP %08X [%02X:%02X]\r\n"
#define PMG_TRACE_STR_HOST_PHYS_DEV_ASSIGN_TOTAL    "Assigned %d physical device(s) p2pCount %d fnCount %d --> Hosts\r\n"
#define PMG_TRACE_STR_DS_DEV_ASSIGN_ERROR           "H%02d: ERROR: Unable to assign %08X [RID:%04X] (status=%d)\r\n"
#define PMG_TRACE_STR_INT_PHYS_P2P_MAPPED           "H%02d: Mapped int phys UP/DS P%d --> synth P%d\r\n"
#define PMG_TRACE_STR_EXT_PHYS_P2P_MAPPED           "H%02d: Mapped ext phys UP/DS/PCIE-PCIX Type:%x P%d --> synth P%d\r\n"
#define PMG_TRACE_STR_INT_PHYS_P2P_UNMAPPED         "H%02d: Unmapped int phys UP/DS P%d from synth P%d\r\n"
#define PMG_TRACE_STR_EXT_PHYS_P2P_UNMAPPED         "H%02d: Unmapped ext phys UP/DS/PCIE-PCIX Type:%x P%d from synth P%d\r\n"
#define PMG_TRACE_STR_PHYS_DEV_MAP_ERROR            "H%02d: Unable to map phys UP/DS [%02X:%02X.%X] to synthetic port\r\n"
#define PMG_TRACE_STR_DS_DEV_ASSIGN_FN0_EXIST_ERR   "H%02d: ERROR: Fn0 under Synth DS P%d exists & is not Enabler EP\r\n"
#define PMG_TRACE_STR_DS_DEV_ASSIGN_NO_LOCATION_ERR "H%02d: ERROR: No location found in tree to insert %08X [%02X:%02X]\r\n"
#define PMG_TRACE_STR_INT_P2P_REMOVE                "H%02d: ==> Remove int P2P P%d (%08X) under synth P2P P%d\r\n"
#define PMG_TRACE_STR_EXT_P2P_REMOVE                "H%02d: ==> Remove ext P2P P%d (%08X) under synth P2P P%d\r\n"
#define PMG_TRACE_STR_SYNTH_EN_EP_REMOVE            "H%02d: ==> Remove Enabler EP (%04X_%04X) under synth DS P%d\r\n"
#define PMG_TRACE_STR_SYNTH_MPT_EP_REMOVE           "H%02d: ==> Remove MPT %d EP (%08X) under synth DS P%d\r\n"
#define PMG_TRACE_STR_DS_DEV_REMOVE                 "H%02d: ==> Remove EP %06X (%08X) under synth DS P%d\r\n"
#define PMG_TRACE_STR_SYNTH_TREE_PLACE_INT_P2P      "H%02d: Place int P2P P%d under synth P2P P%d BDF %06X\r\n"
#define PMG_TRACE_STR_SYNTH_TREE_PLACE_EXT_P2P      "H%02d: Place ext P2P P%d under synth P2P P%d BDF %06X\r\n"
#define PMG_TRACE_STR_SYNTH_TREE_PLACE_ENABLER_EP   "H%02d: Place Enabler EP under synth DS P%d BDF %06X\r\n"
#define PMG_TRACE_STR_SYNTH_TREE_PLACE_MPT_EP       "H%02d: Place MPT %d EP under synth DS P%d\r\n"
#define PMG_TRACE_STR_SYNTH_TREE_PLACE_EP           "H%02d: Place EP under synth DS P%d BDF %06X\r\n"
#define PMG_TRACE_STR_MPT_EP_DISABLED_BYHOST        "H%02d: MPT EP [%02X:%02X.%X] disabled permanently by Host\r\n",
#define PMG_TRACE_STR_DS_TAGSB_SET                  "[%02X:%02X.%X]: Setting 10-bit TagSB (Max Link Speed - Gen%d)\r\n"
#define PMG_TRACE_STR_DS_TAGSB_RESET                "[%02X:%02X.%X]: Resetting TagSB to 8-bit\r\n"
#define PMG_TRACE_STR_PHYS_DEV_ERR_SYSDMA_ERR       "ERROR: Config failed with status 0x%x when access dev [%02X:%02X.%X], adjust cfg timer or replace the device\r\n"
#define PMG_TRACE_STR_PHYS_DEV_ERR_PEX_SB_TIMEOUT   "ERROR: Config failed due to PEX tag SB timeout when access dev [%02X:%02X.%X], adjust cfg timer or replace the device\r\n"
#define PMG_TRACE_STR_DS_DEV_MPS_SET                "[%02X:%02X.%X]: Set max MPS to %dB in EP --> Host path\r\n"
#define PMG_TRACE_STR_DS_DEV_MPS_ERROR              "[%02X:%02X.%X]: ERROR: Unable to set optimal MPS in EP --> H%02d path\r\n"
#define PMG_TRACE_STR_DS_DEV_MPS_NO_HOST_ERROR      "[%02X:%02X.%X]: ERROR: MPS update failed, EP not assigned to host\r\n"
#define PMG_TRACE_STR_EN_EP_CREATE_ERROR            "H:%02d: ERROR: Unable to create enabler EP under synth DS P%d (status=%d)\r\n"
#define PMG_TRACE_STR_PHYS_EP_RESET_SUPP_NONE       "[%02X:%02X.%X]: WARN: No supported reset type detected\r\n"
#define PMG_TRACE_STR_PHYS_EP_RESET_SUPP_FLR        "[%02X:%02X.%X]: EP supports FLR reset type\r\n"
#define PMG_TRACE_STR_PHYS_EP_RESET_SUPP_PM         "[%02X:%02X.%X]: EP supports PM reset type\r\n"
#define PMG_TRACE_STR_PHYS_EP_RESET_SUPP_AF_FLR     "[%02X:%02X.%X]: EP supports PCI AF FLR\r\n"
#define PMG_TRACE_STR_PHYS_EP_RESET_SUPP_SBR        "[%02X:%02X.%X]: SBR reset type is supported to this EP\r\n"
#define PMG_TRACE_STR_PHYS_EP_RESET_REQ_INVALID     "[%02X:%02X.%X]: ERROR: Invalid reset type requested (%03Xh)\r\n"
#define PMG_TRACE_STR_PHYS_EP_RESET_REQ_UNSUPP      "[%02X:%02X.%X]: ERROR: EP doesn't support req reset type (%03Xh)\r\n"
#define PMG_TRACE_STR_PHYS_EP_RESET_FLR             "[%02X:%02X.%X]: Initiate PCIe FLR IsFabricEp %x\r\n"
#define PMG_TRACE_STR_PHYS_EP_RESET_PM              "[%02X:%02X.%X]: Initiate PCI PM D0->D3->D0 reset\r\n"
#define PMG_TRACE_STR_PHYS_EP_RESET_SBR             "[%02X:%02X.%X]: Initiate SBR/Hot Reset from parent DS\r\n"
#define PMG_TRACE_STR_LINK_TRAINING_IN_PROG         "[%02X:%02X.%X]: Link training is still in progress\r\n"
#define PMG_TRACE_STR_LINK_TRAINING_TIMEOUT         "[%02X:%02X.%X]: WARN: Timeout (%dms) for link training, skip wait\r\n"
#define PMG_TRACE_STR_PHYS_EP_RESET_LINK_DN_TIMEOUT "[%02X:%02X.%X]: WARN: Timeout (%dms) for link down after SBR, skip wait\r\n"
#define PMG_TRACE_STR_PHYS_EP_RESET_LINK_UP_TIMEOUT "[%02X:%02X.%X]: ERROR: Timeout (%dms) for link up after SBR release\r\n"
#define PMG_TRACE_STR_PHYS_EP_RESET_RESP_TIMEOUT    "[%02X:%02X.%X]: ERROR: Timeout (%dms) for dev response after SBR release\r\n"
#define PMG_TRACE_STR_PHYS_EP_RESET_PEND_IO_TIMEOUT "[%02X:%02X.%X]: WARN: Timeout (%dms) for pending I/O, skip wait\r\n"
#define PMG_TRACE_STR_PHYS_EP_RESET_TIMEOUT         "[%02X:%02X.%X]: ERROR: Timeout waiting for EP reset to complete\r\n"
#define PMG_TRACE_STR_PHYS_EP_RESET_COMPLETE        "[%02X:%02X.%X]: EP reset completed in %dms\r\n"
#define PMG_TRACE_STR_PHYS_EP_DIS_FAILED_BEF_RESET  "[%02X:%02X.%X]: EP disable before reset failed, status=%d\r\n"
#define PMG_TRACE_STR_PHYS_EP_PCIE_LEGACY_EP        "[%02X:%02X.%X]: NOTE: Override PCIe legacy EP --> standard EP\r\n"
#define PMG_TRACE_STR_PHYS_EP_PCIE_CAP_ERR          "[%02X:%02X.%X]: ERROR: Phys device PCIe capability access failed status %d\r\n"
#define PMG_TRACE_STR_PHYS_EP_PCIE_CAP_ABSENT       "[%02X:%02X.%X]: NOTE: Phys device PCIe capability is not supported\r\n"
#define PMG_TRACE_STR_PHYS_EP_NOT_WORKING_STATE     "H%02d: ERROR: Phys device %04X_%04X under DS P%d not in working state\r\n"
#define PMG_TRACE_STR_PHYS_EP_NO_LONGER_WORKING     "ERROR: Phys device %04X_%04X under DS P%d no longer in working state\r\n"
#define PMG_TRACE_STR_PHYS_EP_PCI_CFG_DMA_BUSY      "[%02X:%02X.%X]: ERROR: HW resource busy for PCI config (status=%d)\r\n"
#define PMG_TRACE_STR_PHYS_EP_PCI_CFG_ERR           "[%06X]: ERROR: PCI config IsRead:Size:Offset %08X failed (status=%d) State %02X\r\n"
#define PMG_TRACE_STR_PHYS_FW_RESET_SBR             "SBR_RESET: Initiate SBR/Hot Reset from internal DS P%02d\r\n"
#define PMG_TRACE_STR_PHYS_FW_RESET_SBR_COMPLETE    "SBR_RESET: ...DS SBR complete\r\n"
#define PMG_TRACE_STR_MUTEX_GET_FAILED              "ERROR: Mutex acquire failed (status=%d)\r\n"
#define PMG_TRACE_STR_MUTEX_PUT_FAILED              "ERROR: Mutex release failed (status=%d)\r\n"
#define PMG_TRACE_STR_REG_MUTEX_GET_FAILED          "ERROR: Reg access mutex acquire failed (status=%d)\r\n"
#define PMG_TRACE_STR_REG_MUTEX_PUT_FAILED          "ERROR: Reg access mutex release failed (status=%d)\r\n"
#define PMG_TRACE_STR_STN_TBL_MUTEX_FAILED          "ERROR: Station Table Mutex(%c) failed, Sts %x, Line# %u\r\n"
#define PMG_TRACE_STR_PHYS_EP_REG_MUTEX_GET_FAILED  "[%02X:%02X.%X]: ERROR: Phys EP RegAccess Mutex(Get) failed, Sts %x\r\n"
#define PMG_TRACE_STR_PHYS_EP_REG_MUTEX_PUT_FAILED  "[%02X:%02X.%X]: ERROR: Phys EP RegAccess Mutex(Put) failed, Sts %x\r\n"
#define PMG_TRACE_STR_PHYS_DEV_LIST_MUTEX_FAILED    "ERROR: Phys Dev List Mutex(%c) failed, Sts %02Xh, Line# %u\r\n"
#define PMG_TRACE_STR_HOST_SYN_TREE_MUTEX_FAILED    "ERROR: H%02d: Synthetic Tree Mutex(%c) failed, Sts %d\r\n"
#define PMG_TRACE_STR_PCI_REG_READ_FAILED           "[%06X]: WARN: internal PCI read failed in %s:%d, status %d\r\n"
#define PMG_TRACE_STR_PCI_REG_WRITE_FAILED          "[%06X]: WARN: internal PCI write failed in %s:%d, status %d\r\n"
#define PMG_TRACE_STR_PCI_CFG_DMA_GENERAL_ERR       "P%02d: ERROR: PCI CFG general DMA failed (HAL status=%02d)\r\n"
#define PMG_TRACE_STR_HOST_BARS_0_2                 "H%02d: BARs 0=%08X 1=%08X 2=%08X\r\n"
#define PMG_TRACE_STR_HOST_BARS_3_5                 "          3=%08X 4=%08X 5=%08X IsSriovBar %x\r\n"
#define PMG_TRACE_STR_ADDRTRAP_NO_RESOURCE          "[%02X:%02X.%X]: ERROR: Stn:Bar:Src %06X No available Address Trap Index\r\n"
#define PMG_TRACE_STR_PCIE_PORT_RX_DET              "P%02d: RxDet 0x%04X\r\n"
#define PMG_TRACE_STR_PCIE_PORT_LINK_PROP           "Linked @ G%dx%-2d / G%dx%d\r\n"
#define PMG_TRACE_STR_PCIE_PORT_LINK_PROP_DOWN      "Linked @  ---  / G%dx%d\r\n"
#define PMG_TRACE_STR_PCIE_PROP1                    "Dev_%04X: MPS=%dB/%dB  MRR=%dB\r\n"
#define PMG_TRACE_STR_PCIE_PROP2                    "          Link=G%dx%d / G%dx%d\r\n"
#define PMG_TRACE_STR_STN_CFG_PROP_GET_FAILED       "ERROR: DPR enabled station config get failed (status=%d)\r\n"
#define PMG_TRACE_STR_STN_ACTPORT_CNT_GET_FAILED    "ERROR: DPR enabled station active port count get failed (status=%d)\r\n"
#define PMG_TRACE_STR_TLP_RAW                       "TLP DW: %08X %08X %08X %08X\r\n"
#define PMG_TRACE_STR_TLP_BUFFER                    "TLP: Buffer @ %08X %dKB (%d TLPs)\r\n"
#define PMG_TRACE_STR_TLP_ERR_TLP_SKIP_ENTRY        "ERROR: TLP Skipped (HW=%04X FW=%04X)\r\n"
#define PMG_TRACE_STR_TLP_INFO_NO_TLP_IN_ENTRY      "No TLP - Spurious Interrupt (HW=%04X FW=%04X)\r\n"
#define PMG_TRACE_STR_TLP_ERR_DBG_HW_SKIP_ENTRIES   "HW skipped %d FIFO entry(s)\r\n"
#define PMG_TRACE_STR_TLP_ERR_DBG_DIPLAY_ENTRY_DW   "%08X: Src:%04X TLP:%08X %08X ...\r\n"
#define PMG_TRACE_STR_TLP_ERR_RX_INVALID_SRC        "TLP: ERROR: Source P%02d exceeds max (%02d) in entry %02Xh\r\n"
#define PMG_TRACE_STR_TLP_CFG_READ                  "TLP: CFG_RD %02X:%04X Off:%03Xh Ret:%04Xh\r\n"
#define PMG_TRACE_STR_TLP_CFG_READ_UNSUPP_REQ       "TLP: CFG_RD %02X:%04X Off:%03Xh ~UR~\r\n"
#define PMG_TRACE_STR_TLP_CFG_UNSUPP_REQ            "TLP: CFG %02X:%04X Off:%03Xh with First DW BE %02X is unsupported\r\n"
#define PMG_TRACE_STR_TLP_IO_UNSUPP_REQ             "TLP: IO Address 0x%08X with First DW BE %02X is unsupported\r\n"
#define PMG_TRACE_STR_TLP_CFG_WRITE                 "TLP: CFG_WR %02X:%04X Off:%03Xh Val:%04Xh\r\n"
#define PMG_TRACE_STR_TLP_CFG_WRITE_UNSUPP_REQ      "TLP: CFG_WR %02X:%04X Off:%03Xh Val:%04Xh ~UNSUPP REQ~\r\n"
#define PMG_TRACE_STR_TLP_ERR_RX_NOT_SUPP           "TLP: ERROR: Rx unsupported TLP (PortType=%d SrcPort=%d)\r\n"
#define PMG_TRACE_STR_TLP_FIFO_OVERFLOW             "TLP: ERROR: Detected TLP FIFO overflow at entry %d (Offset:%04Xh)\r\n"
#define PMG_TRACE_STR_TLP_P2M_FIFO_READY_TIMEOUT    "P%02d: ERROR: Timeout for P2M FIFO ready to send synth TLP with FIFO status %08Xh\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_RX               "P%02d: Rx PCIe msg from global [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_RX_ERR_CORR      "P%02d: Rx ERR_CORR from global [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_RX_ERR_NON_FATAL "P%02d: Rx ERR_NON_FATAL from global [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_RX_ERR_FATAL     "P%02d: Rx ERR_FATAL from global [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_RX_ASRT_INTX     "P%02d: Rx ASRT_INTX from global [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_RX_DEASRT_INTX   "P%02d: Rx DEASRT_INTX from global [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_RX_INTX_UNSUPP   "ERROR: INTx (%02Xh) from ext switch [%02X:%02X.%X] not supported\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_FORWARD          "H%02d: Forward PCIe msg from synth dev [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_FORWARD_BLOCKED  "H%02d: PCIe msg forward blocked by synth US/DS [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_NO_DEVICE        "P%02d: ERROR: Rx PCIe msg from unknown global device [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_DEV_NOT_ASSIGNED "P%02d: ERROR: Global dev [%02X:%02X.%X] not assigned to host, cannot forward msg\r\n",
#define PMG_TRACE_STR_TLP_PCIE_MSG_FWD_FAB_UNSUPP   "P%02d: Rx message from Global dev [%02X:%02X.%X], forwarding not supported across fabric\r\n"
#define PMG_TRACE_STR_TLP_VDM_RX                    "P%02d: Rx VDM_T%d msg from ReqID %04X\r\n"
#define PMG_TRACE_STR_TLP_VDM_ERR_ROUTING           "P%02d: ERROR: VDM TLP not routed by ID, ignore\r\n"
#define PMG_TRACE_STR_TLP_VDM_ERR_TOO_LARGE         "P%02d: ERROR: VDM TLP payload (%dB) exceeds max (%dB)\r\n"
#define PMG_TRACE_STR_TLP_VDM_ERR_NOT_HOST          "P%02d: ERROR: VDM not from host port, ignore\r\n"
#define PMG_TRACE_STR_TLP_VDM_ERR_NO_MPT_ASSIGNED   "H%02d: ERROR: No MPT endpoint assigned for MCTP VDM\r\n"
#define PMG_TRACE_STR_TLP_VDM_ERR_TARGET_NOT_FOUND  "H%02d: ERROR: VDM target [%02X:%02X.%X] not found in synth tree\r\n"
#define PMG_TRACE_STR_TLP_VDM_ERR_NOT_MPT           "H%02d: ERROR: VDM target [%02X:%02X.%X] is not synthetic MPT EP\r\n"
#define PMG_TRACE_STR_TLP_VDM_ERR_NO_RX_TLP_BUFFER  "ERROR: No Rx TLP buffer to copy VDM into\r\n"
#define PMG_TRACE_STR_TLP_VDM_ERR_ADD_TO_QUEUE      "ERROR: Unable to add VDM to Rx processing queue\r\n"
#define PMG_TRACE_STR_TLP_VDM_ERR_PCI_VDM_SEND_FAIL "ERROR: PCIe VDM Send Fail, TargetId 0x%x (status=%d)\r\n"
#define PMG_TRACE_STR_TLP_VDM_ERR_CMD_CTX_ALLOC     "ERROR: Unable to allocate MCTP disc bcst cmd ctx from global pool (status=%d)\r\n"
#define PMG_TRACE_STR_TLP_VDM_ERR_CMD_CTX_FIND      "ERROR: Unable to find free MCTP disc bcst cmd ctx from global pool\r\n"
#define PMG_TRACE_STR_TLP_VDM_ERR_SCHED_TASK_FAIL   "H%02d: ERROR: Unable to schedule task to send MCTP disc bcst to endpoints\r\n"
#define PMG_TRACE_STR_TLP_EROM_NO_MPT_ASSIGNED      "H%02d: ERROR: No MPT assigned to decode EROM mem read\r\n"
#define PMG_TRACE_STR_TLP_EROM_MPT_EROM_DISABLED    "H%02d: ERROR: Mem read failed. MPT EROM BAR (%08Xh) disabled or unassigned.\r\n"
#define PMG_TRACE_STR_TLP_EROM_MEM_RD_NOT_IN_RANGE  "H%02d: ERROR: Mem addr (%08Xh) doesn't target MPT EROM (%08Xh->%08Xh)\r\n"
#define PMG_TRACE_STR_TLP_EROM_MEM_RD               "H%02d: EROM mem read %04X=%02X\r\n"
#define PMG_TRACE_STR_TLP_ATS_INV_REQ_RX            "H%02d: Rx ATS inv req (ITag=%d) from RID %04Xh -> target %04Xh\r\n"
#define PMG_TRACE_STR_TLP_ATS_INV_REQ_FWD           "P%02d: Fwd synth ATS inv req TLP -> EP [%02X:%02X] (PID=%02X)\r\n"
#define PMG_TRACE_STR_TLP_ATS_INV_REQ_COMPLETE      "ATS: Inv req complete (Dev=%04Xh ITag=%d PASID=%04Xh)\r\n"
#define PMG_TRACE_STR_TLP_ATS_INV_REUSE_TRACK_OBJ   "ATS: Reuse identical inv req (Dev=%04Xh ITag=%d Addr=%02X_%08X)\r\n"
#define PMG_TRACE_STR_TLP_ATS_INV_ERR_NOT_HOST      "P%02d: ERROR: ATS inv req not from host port, ignore\r\n"
#define PMG_TRACE_STR_TLP_ATS_INV_ERR_STN_RLUT_MODE "H%02d: ERROR: Stn %d not in Non-RLUT mode. ATS tracking not supported.\r\n"
#define PMG_TRACE_STR_TLP_ATS_INV_ERR_TGT_NOT_FOUND "H%02d: ERROR: ATS inv target [%02X:%02X.%X] not found in synth tree\r\n"
#define PMG_TRACE_STR_TLP_ATS_INV_ERR_NOT_PHYS_EP   "H%02d: ERROR: ATS target [%02X:%02X.%X] not phys EP in synth tree\r\n"
#define PMG_TRACE_STR_TLP_ATS_INV_ERR_TRACK_ALLOC   "ERROR: Unable to allocate ATS inv req tracking object\r\n"
#define PMG_TRACE_STR_TLP_ATS_INV_ERR_TIMEOUT       "ERROR: ATS inv req timed out (Dev=%04Xh ITag=%d Addr=%02X_%08X)\r\n"
#define PMG_TRACE_STR_TLP_ATS_CPL_RX                "P%02d: Rx ATS cpl from global %04Xh (CC=%d IT_Vec=%08Xh)\r\n"
#define PMG_TRACE_STR_TLP_ATS_CPL_FWD               "H%02d: Fwd synth ATS cpl TLP -> Host requester [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_TLP_ATS_CPL_ERR_NOT_DS        "P%02d: ERROR: ATS cpl not from DS port, ignore\r\n"
#define PMG_TRACE_STR_TLP_ATS_CPL_ERR_NO_REQ_MATCH  "ERROR: ATS cpl did not match any pending inv req\r\n"
#define PMG_TRACE_STR_TLP_MSI_SEND                  "H%02d: Send MSI from RID %04Xh (Addr:xx_%04Xh Data:%04Xh)\r\n"
#define PMG_TRACE_STR_TLP_SBR_NOT_SUPPORTED         "[%02X:%02X.%X]: %08X SBR is not supported\r\n"
#define PMG_TRACE_STR_PCIE_LINK_BW_TRIGGERED_INT    "PCIe: Link BW event triggered in int DS P%02d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_PCIE_LINK_BW_TRIGGERED_EXT    "PCIe: Link BW event triggered in ext DS P%02d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_SYNTH_CAP_BUS_UPDATE          "Synth %06X: Update G<->H cap bus %02Xh GblBus %02Xh IsVfCapBus %x\r\n"
#define PMG_TRACE_STR_SYNTH_CAP_BUS_UPDATE_G_H      "Synth %06X: SecCapBusCount:stn:index %08Xh capbus:GblBus:IsVfCapBus %06Xh regValue %08Xh G_H commit\r\n"
#define PMG_TRACE_STR_SYNTH_CAP_BUS_UPDATE_H_G      "Synth %06X: Capbus:GblBus:IsVfCapBus %06Xh regValue %08Xh index %d H_G commit\r\n"
#define PMG_TRACE_STR_SYNTH_CAP_BUS_CLEAR_SKIP      "Synth %06X: Skip Clear SecCapBusCount %02Xh Place:GblBus:index %08Xh IsVfCapBus %xh\r\n"
#define PMG_TRACE_STR_SYNTH_CAP_BUS_CLEAR_SKIP_H2G  "Synth %06X: G2H LUT table has duplicate HostBus, skip overwriting H2G entry. Stn %Xh G2H idx %d\r\n"
#define PMG_TRACE_STR_SYNTH_CAP_BUS_CLEAR           "Synth %06X: Clear capbus:secCapBusCount %04Xh GblBus:index %06Xh IsVfCapBus %xh\r\n"
#define PMG_TRACE_STR_SYNTH_CAP_BUS_CLEAR_G_H       "Synth %06X: Clear G2H capbus:secCapBusCount %04Xh GblBus:index %06Xh IsVfCapBus %x\r\n"
#define PMG_TRACE_STR_SYNTH_CAP_BUS_CLEAR_H_G       "Synth %06X: Clear H2G capbus:capBus %04Xh index %d regval 0x%08X\r\n"
#define PMG_TRACE_STR_TLP_FWD_DETECT_BUS_CHG_ERR    "TLP: Bus Change ERROR ptrChild RBDF %06Xh GBDF %06Xh SecCapBus:SecCapBusC %04Xh\r\n"
#define PMG_TRACE_STR_TLP_FWD_DETECT_BUS_CHG        "TLP: Bus Change PtrMgDev BDF %06X ptrChild (RBDF %06Xh GBDF %06Xh) OldBus:NewBus:SecCapBus:SecCapBusC %04Xh\r\n"
#define PMG_TRACE_STR_HP_ENABLE_INTERNAL            "HP: Enable in internal DS P%02d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_HP_ENABLE_EXTERNAL            "HP: Enable in external DS P%02d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_HP_DISABLE_INTERNAL           "HP: Disable in internal DS P%02d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_HP_DISABLE_EXTERNAL           "HP: Disable in external DS P%02d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_HP_ENABLE_DISABLE_FAIL        "HP: WARN DS BDF %06X BoolEnable %02X failed with status %x\r\n"
#define PMG_TRACE_STR_HP_REMOVE_INTERNAL            "HP: Device removed from internal DS P%02d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_HP_REMOVE_EXTERNAL            "HP: Device removed from external DS P%02d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_HP_REMOVE_FAB                 "HP: Device removed from fabric DS P%02d [%02X:%02X]\r\n"
#define PMG_TRACE_STR_HP_INSERT_INTERNAL            "HP: Device inserted under internal DS P%02d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_HP_INSERT_EXTERNAL            "HP: Device inserted under external DS P%02d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_HP_INSERT_FAB                 "HP: Device inserted under fabric DS P%02d [%02X:%02X]\r\n"
#define PMG_TRACE_STR_HP_DS_NO_RESP                 "HP: No device response under DS [%02X:%02X.%X] after link up (stat=%d)\r\n"
#define PMG_TRACE_STR_HP_DS_CRS_TIMEOUT             "HP: ERROR: Device CRS timeout (%dms) under DS port [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_HP_ENUM_PROBE_ERR_INTERNAL    "HP: ERROR: Unable to probe bus %d under int DS P%02d (stat=%d)\r\n"
#define PMG_TRACE_STR_HP_ENUM_PROBE_ERR_EXTERNAL    "HP: ERROR: Unable to probe bus %d under ext DS P%02d (stat=%d)\r\n"
#define PMG_TRACE_STR_DPC_ENABLE_INTERNAL           "DPC: Enable in internal DS P%02d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_DPC_ENABLE_EXTERNAL           "DPC: Enable in external DS P%02d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_DPC_DISABLE_INTERNAL          "DPC: Disable in internal DS P%02d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_DPC_DISABLE_EXTERNAL          "DPC: Disable in external DS P%02d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_DPC_TRIGGERED_INTERNAL        "DPC: Triggered in internal DS P%02d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_DPC_TRIGGERED_EXTERNAL        "DPC: Triggered in external DS P%02d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_DPC_SOURCE_ID                 "DPC: Trapped PCIe error message from global [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_DPC_TRIGGER_ERR_UNCORR        "DPC: PCIe uncorrectable error detected\r\n"
#define PMG_TRACE_STR_DPC_TRIGGER_ERR_NON_FATAL     "DPC: PCIe ERR_NON_FATAL message detected\r\n"
#define PMG_TRACE_STR_DPC_TRIGGER_ERR_FATAL         "DPC: PCIe ERR_FATAL message detected\r\n"
#define PMG_TRACE_STR_DPC_TRIGGER_SW                "DPC: Triggered manually by software\r\n"
#define PMG_TRACE_STR_DPC_TRIGGER_UNKNOWN           "DPC: ERROR: Unknown/unsupported DPC extension cause (%d)\r\n"
#define PMG_TRACE_STR_SYNTH_DPCINT_MASKEDBY_HP      "DPC: Synth %04X [%02X:%02X.%X]: HP interrupt already active. Pend DPC int\r\n"
#define PMG_TRACE_STR_SYNTH_DPCINT_SIGNALHOST       "H%02d: Forward DPC int from synth DS [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_DPC_ERR_LINK_NOT_DOWN_INT     "DPC: ERROR: Internal DS P%02d [%02X:%02X.%X] link not down\r\n"
#define PMG_TRACE_STR_DPC_ERR_LINK_NOT_DOWN_EXT     "DPC: ERROR: External DS P%02d [%02X:%02X.%X] link not down\r\n"
#define PMG_TRACE_STR_NPEM_PORT_TYPE_ERR            "ERR: NPEM control: H%02d with Dev(%p) DevType:PortNum:PortType(%08X) BDF(%04X)\r\n"
#define PMG_TRACE_STR_TWC_ALREADY_ASSIGNED          "H%02d: TWC EP already assigned\r\n"
#define PMG_TRACE_STR_FAB_DS_DEV_ASSIGN             "P%02d: Assign ==> Domain:%02X Host:%02d\r\n"
#define PMG_TRACE_STR_FAB_ID_TRAP_ADDED             "HOST[D:B[%04X]] <-[FABRIC]-> DS[D:B[%04X]] DS port:%02d\r\n"
#define PMG_TRACE_STR_FAB_NO_DEV_FOUND_IN_LINK_UP   "ERROR: No PhyDev found attached to DS port:%02d\r\n"
#define PMG_TRACE_STR_FAB_XMIT_LINKSTS_CHNG_FAILED  "ERROR: Send Link State %02X Port %02d Status %02X\r\n"
#define PMG_TRACE_STR_FAB_XCHG_TASK_ERROR           "P%02d: ERROR: Unable to schedule fabric link up or down (%x) exchange task\r\n"
#define PMG_TRACE_STR_FAB_TLP_SEND_CMPL_FAIL        "FAB: TLP Send Cpl fail status %d offset:IsRead %06X Gbl BDF %04X Rem BDF %04X\r\n"
#define PMG_TRACE_STR_FAB_DS_INT_TASK_ERROR         "P%02d: ERROR: Schedule fabric DS port intr task FAILED (%d)\r\n"
#define PMG_TRACE_STR_NO_GDMA_FOR_ODD_PORT          "H%02d: ERROR: gDMA EP not supported for odd numbered ports\r\n"
#define PMG_TRACE_STR_MCPUMSG_NO_REG_USER_FOUND     "MCPUMSG: ERROR: MCPU msg thread - No matching registered user found\r\n"
#define PMG_TRACE_STR_HAM_XFER                      "HAM: XFR: Port:%d : Index:%d : RID:%X : ToHost:%d\r\n"
#define PMG_TRACE_STR_HAM_XFER_SYSADDR              "HAM: SYS: Port:%d : Size:%d : SysAddr:%08X_%08X\r\n"
#define PMG_TRACE_STR_HAM_XFER_LCLADDR              "HAM: LCL: Port:%d : Size:%d : LclAddr:%08X_%08X\r\n"
#define PMG_TRACE_STR_HAM_RX                        "HAM: Rx : Port:%d : Head:%d : Tail:%d NumEntries:%d\r\n"
#define PMG_TRACE_STR_HAM_RX2                       "HAM: Rx2: Port:%d : Tag:%d : Pkt#:%d PktLen:%d\r\n"
#define PMG_TRACE_STR_HAM_TX                        "HAM: Tx : Port:%d : Head:%d : Tail:%d Avl:%d\r\n"
#define PMG_TRACE_STR_HAM_TX2                       "HAM: Tx2: Port:%d : Tag:%d : MsgLen:%d\r\n"
#define PMG_TRACE_STR_HAM_ERR_RSP                   "HAM: Err: Port:%d : Tag:%d : Status:%d\r\n"
#define PMG_TRACE_STR_HAM_MGMT_DISABLED             "H%02d: HAM: Management capability is disabled\r\n"
#define PMG_TRACE_STR_HAM_SEND_MCTP_MSG             "HAM: Sending MCPU msg to MCTP dest (%d) of Msgtype %d (len=%d)\r\n"
#define PMG_TRACE_STR_HAM_SEND_MALLOC_ERR           "HAM: Error allocating DMA memory to send MCPU MSG\r\n"
#define PMG_TRACE_STR_HAM_NO_REG_FUN_ERR            "HAM: No registered function found to send the message\r\n"
#define PMG_TRACE_STR_HAM_TX_FIFO_FULL_SET          "HAM: TX FIFO full status set. Port:%d : Head:%d : Tail:%d\r\n"
#define PMG_TRACE_STR_HAM_TX_FIFO_FULL_CLEARED      "HAM: FIFO full status cleared. Port:%d\r\n"
#define PMG_TRACE_STR_HAM_TX_TAIL_IDX_WRITE_IGNORED "HAM: FIFO is full. Config write for NT TX FIFO tail index update ignored. Port:%d\r\n"
#define PMG_TRACE_STR_SM_CMD                        "SM: CMD:%d : SRC:D-%d ID-%d : SRCTYPE:%d\r\n"
#define PMG_TRACE_STR_SM_GENERIC_ERR                "SMERR: CMD:%d : Status:%d\r\n"
#define PMG_TRACE_STR_SM_RSP_BUFF_SMALL             "SMERR: Response buffer is small Reqlen:%d: Actuallen:%d\r\n"
#define PMG_TRACE_STR_SM_ERR_UNSUPPORTED            "SMERR: Unsupported : Tag:%d : DESTADDRTYPE:%d : STATUS:%d\r\n"
#define PMG_TRACE_STR_SM_ERR_INVALID_TRANS          "SMERR: Invalid transport type:%d\r\n"
#define PMG_TRACE_STR_SM_ERR_INVALID_DEST_TYPE      "SMERR: Invalid DestAddrType : Tag:%d : DESTADDRTYPE:%d : STATUS:%d\r\n"
#define PMG_TRACE_STR_SM_ERR_MEM_ALLOC_FAILED       "SMERR: Buffer not provided to send response (Tag:%d CMD:%d Status:%d)\r\n"
#define PMG_TRACE_STR_SM_ERR_QUERY_PORT_PROP_FAILED "SMERR: Failed to Query Port Properties Tag:%d, SwId:%04Xh, Port:%d\r\n"
#define PMG_TRACE_STR_SM_ERR_GET_SW_PROP_FAILED     "SMERR: Failed to Get Switch Properties Tag:%d\r\n"
#define PMG_TRACE_STR_SM_ERR_GET_PORT_RCV_ERR_CNT   "SMERR: Failed to Get Port Receiver Error Count Tag:%d, SwId:%04Xh, Port:%d\r\n"
#define PMG_TRACE_STR_SM_ERR_GET_BAD_TLP_ERR_CNT    "SMERR: Failed to Get Bad TLP Error Count Tag:%d, SwId:%04Xh, Port:%d\r\n"
#define PMG_TRACE_STR_SM_ERR_GET_BAD_DLLP_ERR_CNT   "SMERR: Failed to Get Bad DLLP Error Count Tag:%d, SwId:%04Xh, Port:%d\r\n"
#define PMG_TRACE_STR_SM_ERR_GET_REC_DIAG_ERR_CNT   "SMERR: Failed to Get Recovery Diag Error Count Tag:%d, SwId:%04Xh, Port:%d\r\n"
#define PMG_TRACE_STR_SM_ERR_RELEASE_DS_PORT        "SMERR: Failed to Release DS Port Tag:%d, SwId:%04Xh, DsPort:%d\r\n"
#define PMG_TRACE_STR_SM_ERR_ASSIGN_DS_HS_PORT      "SMERR: Tag:%d, SwId:%04Xh, Failed to assign DS P%02d -> Host P%02d\r\n"
#define PMG_TRACE_STR_SM_ERR_GET_CHIP_TEMP          "SMERR: Failed to Get Chip Temp Tag:0x%x, SwId:0x%x, VTMONStatus:0x%x, apbAddr:0x%x\r\n"
#define PMG_TRACE_STR_SM_ERR_CFG_READ_FAILED        "SMERR: Failed to read CFG page - Tag:0x%x, SwId:0x%x, CMD:%d, Status:0x%x\r\n"
#define PMG_TRACE_STR_SM_ERR_CFG_WRITE_FAILED       "SMERR: Failed to write CFG page - Tag:0x%x, SwId:0x%x, CMD:%d, Status:0x%x\r\n"
#define PMG_TRACE_STR_SM_ERR_GET_SW_MFG_INFO        "SMERR: Failed to Get Switch Mfg Info - Tag:0x%x\r\n"
#define PMG_TRACE_STR_SM_ERR_WRITE_BUFFER_FAIL      "SMERR: Write Buffer failed Location(16):Status(16)0x%08x\r\n"
#define PMG_TRACE_STR_SM_ERR_READ_BUFFER_FAIL       "SMERR: Read Buffer failed Location(16):Status(16)0x%08x\r\n"
#define PMG_TRACE_STR_SM_CB_TRACE_BUFFER            "SMERR: RW Buff Trace buffer released by timer callback\r\n"
#define PMG_TRACE_STR_SM_TIMER_INIT_FAILED          "SMERR: RW Buff Trace buffer read timer init failed at =%x\r\n"
#define PMG_TRACE_STR_SM_ERR_INVALID_PORT           "SMERR: Port %d Disabled/Invalid/LinkDown: Err=0x%x\r\n"
#define PMG_TRACE_STR_SM_ERR_GET_PORT_PERF_FAIL     "SMERR: Failed to retrieve Performance Counters Port:0x%x, Status:0x%x\r\n"
#define PMG_TRACE_STR_SM_RW_BUFFER_REQ_1            "SMERR: RW Buff Req: BufferID:0x%x, Operation(16):Mode(16)0x%08x Offset=0x%x\r\n"
#define PMG_TRACE_STR_SM_RW_BUFFER_REQ_2            "SMERR: RW Buff Req: Payload Lengths: Request:0x%x, Response=0x%x\r\n"
#define PMG_TRACE_STR_SM_ERR_UNSUPPORTED_REQ        "SMERR: Unsupported RWBuffReq: BufferID:0x%x, Operation(16):Mode(16)0x%08x\r\n"
#define PMG_TRACE_STR_EVENT_HOST_PORT               "SMERR: This Host (Port:%02d) is not an Event Notification Host. Command is valid only for host on port:%02d\r\n"
#define PMG_TRACE_STR_SM_API_MEM_ALLOC_FAIL         "SMERR: Memory allocation for %d bytes failed. location = %d\r\n"
#define PMG_TRACE_STR_SM_PCIE_CAP_PAGE_READ_FAIL    "SMERR: SM_API PCIe capability page read failed. Status=0x%x\r\n"
#define PMG_TRACE_STR_SM_PCIE_CAP_PAGE_DISABLE      "SMDBG: PCIe capability access via SM_API is disabled\r\n"
#define PMG_TRACE_STR_SM_DBG_INDIRECT_PYLD          "SMDBG: SysAddr: %02X_%08Xh Loc: %08Xh  Size:%dB\r\n"
#define PMG_TRACE_STR_SM_CMD_COMPL_STATUS           "SM: CMD:%d  response pyld size:%d completed with Status:%d\r\n"
#define PMG_TRACE_STR_SM_ERR_PMG_API                "SMERR: Failed for SM_API PMG Cmd 0x%x Status 0x%x - Tag:0x%x\r\n"
#define PMG_TRACE_STR_SM_ADDRTRAP_QUERY             "SM: AddrTrap Query Req Stn:AddrTrapIdx %06X TrapSource:Status %06X Station:StnPort:AddrTrapIdx %08X Pow:DestDomain:DestGbl %06X\r\n"
#define PMG_TRACE_STR_SM_ADDRTRAP_QUERY_2           "SM: AddrTrap Query HostAddr %08X_%08X GblAddr %08X_%08X\r\n"
#define PMG_TRACE_STR_SM_ADDRTRAP_QUERY_3           "SM: AddrTrap Query ReqId %08X ReqIdMask %08X\r\n"
#define PMG_TRACE_STR_SM_ADDRTRAP_DELETE            "SM: AddrTrap Delete Station %02X AddrTrapIdx %04X Status %02X ptrAddrTrapDelReq %x\r\n"
#define PMG_TRACE_STR_SM_ADDRTRAP_ADD               "SM: AddrTrap Add HostAddr %08X_%08X GblAddr %08X_%08X\r\n"
#define PMG_TRACE_STR_SM_ADDRTRAP_ADD_2             "SM: AddrTrap Add Pow:DestGblBus:DestDomain %06X TargetPort %04X Flags %08X\r\n"
#define PMG_TRACE_STR_SM_ADDRTRAP_ADD_3             "SM: AddrTrap ReqId %08X ReqIdMask %08X\r\n"
#define PMG_TRACE_STR_SM_ADDRTRAP_ADD_4             "SM: AddrTrap Add Status %04X Station:AddrTrapIdx %06X\r\n"
#define PMG_TRACE_STR_SM_ADDRTRAP_DUPLICATE_HOST    "SM: AddrTrap Duplicate. hostAddr:0x%08X_%08X hostAddrEnd:0x%08X_%08X overlapped ...\r\n"
#define PMG_TRACE_STR_SM_ADDRTRAP_DUPLICATE_INBND   "... in the range of inBoundHostAddr:0x%08X_%08X inBoundHostAddrEnd:0x%08X_%08X\r\n"
#define PMG_TRACE_STR_SM_ADDRTRAP_REQID_VALID       "SM: AddrTrap ReqId/Mask [31:19] bits invalid values. ReqId:%08X ReqIdMask:%08X\r\n"
#define PMG_TRACE_STR_SM_CHOICE_QUERY               "SM: Choice Query Stn %02X Resp Choice[3~0]:%08X Choice[7~4]:%08X Choice[11~8]:%08X\r\n"
#define PMG_TRACE_STR_SM_IDTRAP_QUERY               "SM: IdTrap Query Stn %02Xh IdTrapIdx %04X Status %02Xh DevBus %02Xh\r\n"
#define PMG_TRACE_STR_SM_IDTRAP_QUERY_1             "SM: IdTrap Query FabDomain %02Xh GlobalHostBus %04Xh NumAdditionalBuses %d HostPort %d\r\n"
#define PMG_TRACE_STR_SM_DLUT_QUERY                 "SM: DLUT[%d]:%04X DLUT[%d]:%04X\r\n"
#define PMG_TRACE_STR_SM_CHOICE_MODIFY              "SM: Modify Choice Req Stn:ChoiceIdx:FabPortNum %06X Resp status %x\r\n"
#define PMG_TRACE_STR_SM_DLUT_MODIFY                "SM: Modify DLUT Req Stn:Domain %04X regVal %08X Resp status %x\r\n"
#define PMG_TRACE_STR_SM_EVENT_BITFIELD             "SM: Event bitfield contents Low:0x%08X High:0x%08X Event Notification HostPort:0x%X\r\n"
#define PMG_TRACE_STR_SM_EVENT_MSG_STATUS           "SM: Event SendMsg Status:0x%X HostPort:0x%X EventType:%02d 1stDWORD:0x%08X\r\n"
#define PMG_TRACE_STR_SM_EVENT_ENABLED_STATUS       "SM: HostPort:0x%X does not have TWC assigned. Events are disabled. Status:0x%X EventType:%02d\r\n"
#define PMG_TRACE_STR_SM_EVENT_FAIL                 "SM: Failed to alloc mcpuMsg for an event. Status:0x%X HostPort:0x%X EventType:%02d\r\n"
#define PMG_TRACE_STR_SM_ERR_HEALTH_CFG_WRITE_FAIL  "SMERR: Failed to write health config page. Status=0x%x\r\n"
#define PMG_TRACE_STR_SM_ERR_HEALTH_INVALID_OPT     "SMERR: Invalid health config page option! Valid range is (0-1). Input was: %d\r\n"
#define PMG_TRACE_STR_SM_ERR_TRACESEV_INVALID_RANGE "SMERR: Invalid trace severity threshold! Valid range is (0-3). Input was: %d\r\n"
#define PMG_TRACE_STR_SM_ERR_INVALID_SUBSYSTEM      "SMERR: Invalid subsystem! Valid range is (0-9). Input was: %d\r\n"
#define PMG_TRACE_STR_SM_ERR_RD_MFG_FAILED          "SMERR: Failed to read Mfg config Version page 0xFF0F. Status=0x%x\r\n"
#define PMG_TRACE_STR_SM_SEV_LEVEL_SET              "SM: Trace severity changed to %d\r\n"
#define PMG_TRACE_STR_SM_CFG_SEV_LEVEL_SET          "SM: Persistent trace severity level changed to %d\r\n"
#define PMG_TRACE_STR_SM_TRACEMASK_SET              "SM: %s trace mask changed to %08xh\r\n"
#define PMG_TRACE_STR_SM_CFG_TRACEMASK_SET          "SM: Persistent %s trace mask changed to %08xh\r\n"
#define PMG_TRACE_STR_SM_SEV_LEVEL_QUERY            "SM: Trace severity level: %d\r\n"
#define PMG_TRACE_STR_SM_TRACEMASK_QUERY            "SM: %s trace mask: %08xh\r\n"
#define PMG_TRACE_STR_SM_FAILED_PORT_PROP           "PMG: Failed to get port prop. Status:%02d Port:0x%X\r\n"
#define PMG_TRACE_STR_ADDR_TRAP_CHANGE              "PMG: Trap Table changed. TableType:%02d Station:%02d Index:%02d\r\n"
#define PMG_TRACE_STR_G2H_CAM_INVALID_ENTRY         "PMG: G2H CAM table has an invalid entry. Stn:%02d index:%02d regval:%08X\r\n"
#define PMG_TRACE_STR_SM_API_ACCESS_PAGE            "SM_API Access Page: NumCmdEnabledDWords %d GlobalFlags %04X buffSize %x\r\n"
#define PMG_TRACE_STR_SM_API_ENABLED                "SM_API Access Page: GEnabled[0]:%08X [1]:%08X [2]:%08X [3]:%08X\r\n"
#define PMG_TRACE_STR_SM_API_ACCESS_BLOCKED         "SM_API Blocked: SmApiCmd:MaskIdx:bit %08X\r\n"
#define PMG_TRACE_STR_SM_PRBS_TX_RATE               "SM Prbs: Prbs Tx Rate Change Station=%x, Lane=%x, Rate=%x\r\n"
#define PMG_TRACE_STR_SM_PRBS_ERR_RATE              "SM Prbs: Input TX PRBS rate is illegal. Input rate = %x\r\n"
#define PMG_TRACE_STR_SM_PRBS_TX_INIT               "SM Prbs: Prbs Tx Init Station=%x, Lane=%x, Rate=%x\r\n"
#define PMG_TRACE_STR_SM_PRBS_TXINITSTS             "SM Prbs: Prbs Tx Init Status = %x\r\n"
#define PMG_TRACE_STR_SM_PRBS_ERR_UNDRATE           "SM Prbs: Undefined rate\r\n"
#define PMG_TRACE_STR_SM_PRBS_ERR_RXIGPTRN          "SM Prbs: Input Rx PRBS pattern is illegal. Input pattern = %x\r\n"
#define PMG_TRACE_STR_SM_PRBS_ERR_INITGENFAIL       "SM Prbs: Init PRBS generator fails\r\n"
#define PMG_TRACE_STR_SM_PRBS_FINGENINIT            "SM Prbs: Finished PRBS generator initialization\r\n"
#define PMG_TRACE_STR_SM_PRBS_FINGENEN              "SM Prbs: PRBS generator is enabled\r\n"
#define PMG_TRACE_STR_SM_PRBS_RXRATE                "SM Prbs: Prbs Rx Rate Change Station=%x, Lane=%x, Rate=%x\r\n"
#define PMG_TRACE_STR_SM_PRBS_ERR_RXRATE            "SM Prbs: Input Rx PRBS rate is illegal. Input rate = %x\r\n"
#define PMG_TRACE_STR_SM_PRBS_RXINIT                "SM Prbs: Prbs Rx Init Station=%x, Lane=%x, Rate=%x\r\n"
#define PMG_TRACE_STR_SM_PRBS_ERR_RXINIT            "SM Prbs: Prbs Rx Init rate change failed Status = %x\r\n"
#define PMG_TRACE_STR_SM_PRBS_RX_READAPT            "SM Prbs: Prbs Rx spiPrbsRxReAdapt Station=%x, Lane=%x\r\n"
#define PMG_TRACE_STR_SM_PRBS_RX_READAPTSTS         "SM Prbs: Prbs Rx spiPrbsRxReAdapt status = %x\r\n"
#define PMG_TRACE_STR_SM_PRBS_RX_READAPTERRSTS      "SM Prbs: Prbs Rx spiPrbsRxReAdapt Error status = %x\r\n"
#define PMG_TRACE_STR_SM_READ_REG                   "SM API:  Reg Read Addr = %x regval = %x\r\n"
#define PMG_TRACE_STR_SM_WRITE_REG                  "SM API:  Reg Write Addr = %x regval = %x\r\n"
#define PMG_TRACE_STR_SM_PRBS_INITCHKR              "SM Prbs: Prbs Init Checker Station=%x, Lane=%x, PRBS=%x\r\n"
#define PMG_TRACE_STR_SM_PRBS_INITCHKRWC            "SM Prbs: Prbs Init Checker wordCount=%x, Infinite=%x, InvertPolarity=%x\r\n"
#define PMG_TRACE_STR_SM_PRBS_ENCHKR                "SM Prbs: Prbs Enable Checker Station=%x, Lane=%x, WaitForSync=%x\r\n"
#define PMG_TRACE_STR_SM_PRBS_CHKEN                 "SM Prbs: Prbs Check Enable Invalid Rate=%x, Status=%x\r\n"
#define PMG_TRACE_STR_SM_PRBS_RXPTRNIG              "SM Prbs: Input Rx PRBS pattern is illegal. Input pattern = %x\r\n"
#define PMG_TRACE_STR_SM_PRBS_ERR_INITRX            "SM Prbs: Init Rx fails Status = %x\r\n"
#define PMG_TRACE_STR_SM_PRBS_FINCHKRINIT           "SM Prbs: Finished PRBS checker initialization\r\n"
#define PMG_TRACE_STR_SM_PRBS_ERR_CHKRINIT          "SM Prbs: Init PRBS checker fails Status = %x\r\n"
#define PMG_TRACE_STR_SM_PRBS_CHKRLNDIS             "SM Prbs: Checker for lane %d is not enabled. Status = %x\r\n"
#define PMG_TRACE_STR_SM_PRBS_STS_STS               "SM Prbs: CheckStatus Dword = %x\r\n"
#define PMG_TRACE_STR_SM_PRBS_CHKSTS                "SM Prbs: CheckStatus = %x\r\n"
#define PMG_TRACE_STR_SM_PRBS_RDCHKRCNT             "SM Prbs: Check Read Checker Counter (Status = %x)\r\n"
#define PMG_TRACE_STR_SM_PRBS_CHKROOS               "SM Prbs: Checker is out of sync or error! Status = %x\r\n"
#define PMG_TRACE_STR_SM_PRBS_WRDCNT                "SM Prbs: WCount0 %x, WCount1 %x, WCount2 %x, ECount %x\r\n"
#define PMG_TRACE_STR_SM_PRBS_SAMPCNT               "SM Prbs: SCount0 %x, SCount1 %x, SCount2 %x\r\n"
#define PMG_TRACE_STR_SM_PRBS_INV_STATE             "SM Prbs: PRBS generator is not running - Station=0x%x, Lane=0x%x \r\n"
#define PMG_TRACE_STR_SM_PRBS_ERR_INJ_SUCCESS       "SM Prbs: Insert a single-bit error into the PRBS generator is successful \r\n"
#define PMG_TRACE_STR_SM_PRBS_INVDEVTYP             "SM Prbs: Invalid Device type %x\r\n"
#define PMG_TRACE_STR_SM_PRBS_UNKNOWNOPT            "SM Prbs: Option Unknown\r\n"
#define PMG_TRACE_STR_SM_PRBS_STS                   "SM Prbs: Status= %x\r\n"
#define PMG_TRACE_STR_SM_HW_EYE_SERDES              "SM Serdes: PI=%x, POff=%x, PSTA=%x, PLaneInSt=%x\r\n"
#define PMG_TRACE_STR_SM_LANE_INDEX_INVALID         "SM Invalid lane index:0x%x, caller:%d\r\n"
#define PMG_TRACE_STR_SM_STATION_DISABLED           "SM Invalid lane index:0x%x, station:%d is disabled, caller:%d\r\n"
#define PMG_TRACE_STR_SM_HW_EYE_START               "SM Hardware Eye Start: LaneIndex=%x, TargetBER=%x\r\n"
#define PMG_TRACE_STR_SM_HW_EYE_START1              "SM Hardware Eye Start: station=%d lane=%d\r\n"
#define PMG_TRACE_STR_SM_HW_EYE_START_STS           "SM Hardware Eye Start: Status=%x\r\n"
#define PMG_TRACE_STR_SM_HW_EYE_POLL                "SM Hardware Eye Poll: LaneIndex=%x\r\n"
#define PMG_TRACE_STR_SM_HW_EYE_POLL1               "SM Hardware Eye Poll: status=%x respdone=%x rspabort=%x regVal=%x\r\n"
#define PMG_TRACE_STR_SM_HW_EYE_POLL_STS            "SM Hardware Eye Poll: Status=%x\r\n"
#define PMG_TRACE_STR_SM_HW_EYE_GET                 "SM Hardware Eye Get: LaneIndex=%x\r\n"
#define PMG_TRACE_STR_SM_HW_EYE_GET1                "SM Hardware Eye Get: MLeft=%x, MRight=%x, MTop=%x, MBottom=%x\r\n"
#define PMG_TRACE_STR_SM_HW_EYE_GETSTS              "SM Hardware Eye Get: status=%x\r\n"
#define PMG_TRACE_STR_SM_HW_EYE_CLEAN               "SM Hardware Eye Clean: Port = %x status=%x\r\n"
#define PMG_TRACE_STR_SM_HW_EYE_CLEANSTS            "SM Hardware Eye Clean: status = %x\r\n"
#define PMG_TRACE_STR_SM_LTSSM_PORT_PROP_FAIL       "SM Ltssm: Failed to query port (0x%x) properties, status 0x%x\r\n"
#define PMG_TRACE_STR_SM_LTSSM_SET                  "SM Ltssm Setup: PortIndex=%x\r\n"
#define PMG_TRACE_STR_SM_LTSSM_SETSTS               "SM Ltssm Setup: status=%x\r\n"
#define PMG_TRACE_STR_SM_LTSSM_SET_INV_TRIG_VAL     "SM Ltssm Setup: Un-supported LTSSM trigger value 0x%x \r\n"
#define PMG_TRACE_STR_SM_LTSSM_SET_DEF_TRIG_VAL     "SM Ltssm Setup: Un-supported LTSSM trigger value, setting it to default \"Polling.Active\"\r\n"
#define PMG_TRACE_STR_SM_LTSSM_STPATRS              "SM Ltssm StopAladinTrace: Station=0x%x\r\n"
#define PMG_TRACE_STR_SM_LTSSM_ISTRIG               "SM Ltssm Is Triggerred: Port=0x%x CapStSreg: 0x%x\r\n"
#define PMG_TRACE_STR_SM_LTSSM_ISTRIGSTS            "SM Ltssm Is Triggerred: status=0x%x\r\n"
#define PMG_TRACE_STR_SM_LTSSM_GETMETA              "SM Ltssm Get MetaData: (Port=0x%x) Cap StS reg: 0x%x\r\n"
#define PMG_TRACE_STR_SM_LTSSM_GETMETAERR           "SM Ltssm Get MetaData: LTSSM not triggered\r\n"
#define PMG_TRACE_STR_SM_LTSSM_GETMETARSP           "SM Ltssm Get MetaData: Wrap=%x Ramoffset=%x\r\n"
#define PMG_TRACE_STR_SM_LTSSM_GETMETASTS           "SM Ltssm Get MetaData: status=0x%x\r\n"
#define PMG_TRACE_STR_SM_LTSSM_GETDATA              "SM Ltssm Get Data: Port=0x%x RamAddr: 0x%x\r\n"
#define PMG_TRACE_STR_SM_LTSSM_GETDATARSP           "SM Ltssm Get Data: RamReadDataLow=0x%x, RamReadDataHigh = %x FormatData = %x\r\n"
#define PMG_TRACE_STR_SM_LTSSM_GETDATASTS           "SM Ltssm Get Data: status=0x%x\r\n"
#define PMG_TRACE_STR_SMAPI_GET_PYLD_LEN            "SM: Decode v8 HDR = DW0[0x%08x] DW1[0x%08x]\r\n"
#define PMG_TRACE_STR_SMAPI_GU_UNSUPP_OPCODE_PL     "SM Generic Utility Invalid opcode parameter for length %x\r\n"
#define PMG_TRACE_STR_SMAPI_GU_INVALID_PARAM        "SM Generic Utility Invalid request parameter sts = %x\r\n"
#define PMG_TRACE_STR_SMAPI_GU_DISABLED             "SM Generic Utility SMAPI is disabled\r\n"
#define PMG_TRACE_STR_SMAPI_GU_SUPP_OPCODE_MASK     "SM Generic Utility Supported opcode mask = %x\r\n"
#define PMG_TRACE_STR_SMAPI_GU_DEFAULT_SBR_OPCODE   "SM Generic Utility Default SBR Value = %x\r\n"
#define PMG_TRACE_STR_SMAPI_GU_OEM_SBR_OPCODE       "SM Generic Utility OEM SBR Value = %x\r\n"
#define PMG_TRACE_STR_SMAPI_GU_CFG_READ_FAILED      "SM Generic Utility Unable to read CFG Page 0x%x status %x\r\n"
#define PMG_TRACE_STR_SMAPI_GU_MFG_CFG_VERSION      "SM Generic Utility Mfg Revision      : %03d:%03d:%03d:%03d \r\n"
#define PMG_TRACE_STR_SMAPI_GU_MFG_FW_VERSION       "SM Generic Utility Associated FW ver : %03d:%03d:%03d:%03d \r\n"
#define PMG_TRACE_STR_SMAPI_GU_INVALID_PARM         "SM Generic Utility Invalid opcode parameter %x\r\n"
#define PMG_TRACE_STR_SMAPI_GU_STS                  "SM Generic Utility SMAPI status %x\r\n"
#define PMG_TRACE_STR_SMAPI_PORT_CONTROL_FAIL       "SM Port control failed. Status:0x%x\r\n"
#define PMG_TRACE_STR_SMAPI_PORT_TYPE_UNSUPPORTED   "SM Port control: Port type:0x%02x not supported\r\n"
#define PMG_TRACE_STR_SMAPI_CMD_DISABLED            "Error: SM command 0x%x dropped as command is disabled from config page\r\n"
#define PMG_TRACE_STR_SM_PCIE_CAP_ACCESS_ENT1       "SM PCIe Cap rw req: Port=0x%02x, Write=%d, ExtCap=%d\r\n"
#define PMG_TRACE_STR_SM_PCIE_CAP_ACCESS_ENT2       "SM PCIe Cap rw req: ByteEnable=0x%1x, Offset=0x%04x, CapId=0x%04x, WriteData=0x%08x\r\n"
#define PMG_TRACE_STR_SM_PCIE_CAP_ACCESS_EXT        "SM PCIe Cap rw resp: ReadData=0x%08x, Status=0x%04X, CplStatus=0x%04X\r\n"
#define PMG_TRACE_STR_SM_PCIE_CAP_ACCESS_BLOCKED    "SM PCIe Cap rw blocked: CapId=0x%04x, Port=0x%2x, ExtCap=%d, Write=%d\r\n"
#define PMG_TRACE_STR_SM_PCIE_CAP_NOT_FOUND         "SM PCIe Cap not found: CapId=0x%04x, Port=0x%2x, ExtCap=%d, Write=%d\r\n"
#define PMG_TRACE_STR_SM_PCIE_CAP_INVALID_BE        "SM PCIe Cap rw: Invalid ByteEnable=%1X\r\n"
#define PMG_TRACE_STR_SM_PCIE_CAP_GET_HOST_FAIL     "SM PCIe Cap rw: Unable to get remote BDF and host assigned to port=0x%2x\r\n"
#define PMG_TRACE_STR_SM_PCIE_CAP_GET_DEV_FAIL      "SM PCIe Cap rw: Unable to get pcie device details for port=0x%2x, caller=%u\r\n"
#define PMG_TRACE_STR_SM_PCIE_CAP_GET_FAIL          "SM PCIe Cap rw failed. Status=%04X. CplStatus=%04X\r\n"
#define PMG_TRACE_STR_SM_PCIE_CAP_PORT_TYPE_INVALID "SM PCIe Cap rw not supported for port type=0x%2x, port=0x%2x\r\n"
#define PMG_TRACE_STR_SM_PCIE_CAP_PORT_NUM_INVALID  "SM PCIe Cap rw: Invalid port=0x%2x\r\n"
#define PMG_TRACE_STR_HICUP_RX_MSG                  "H%02d: HICUP: Rx msg (Cmd=%02d Pyld=%dDW)\r\n"
#define PMG_TRACE_STR_HICUP_TX_REPLY_MSG            "H%02d: HICUP: Tx reply msg (Stat=%02d Pyld=%dDW)\r\n"
#define PMG_TRACE_STR_HICUP_RX_CMD_UNSUPPORTED      "H%02d: HICUP: ERROR: Unsupported msg command code (%02d)\r\n"
#define PMG_TRACE_STR_HICUP_RX_CMD_LEN_ERR          "H%02d: HICUP: ERROR: Invalid payload length (%dDW) for command %02d\r\n"
#define PMG_TRACE_STR_HICUP_RX_CMD_PARAM_ERR        "H%02d: HICUP: ERROR: Invalid parameter(s) for command %02d\r\n"
#define PMG_TRACE_STR_PTP_DISPLAY_MODE              "PTP: Mode set to %02d (OptFlags[7:2]=%02Xh)\r\n"
#define PMG_TRACE_STR_PTP_ADDRTRAP_OPERATION        "PTP: [OP:%c] [PowOfTwo:0x%x] [AddrTrapIndex:0x%x] Target DS P%d\r\n"
#define PMG_TRACE_STR_PTP_ADDRTRAP_STN_PARAMS       "PTP: CreatedBy [Stn:%d DS:%d] Trap On[Stn:%d DS:%d]\r\n"
#define PMG_TRACE_STR_PTP_ADDRTRAP_DISP_ADDRS_INFO  "PTP: GblAddr: %02X_%08Xh  HostAddr: %02X_%08Xh\r\n"
#define PMG_TRACE_STR_PTP_ADDRTRAP_DISP_FAIL_STS    "PTP: AddrTrap Op:%c Sts:%d\r\n"
#define PMG_TRACE_STR_PTP_ADDRTRAP_INVALID_ACS      "PTP: TargetDSP%d with invalid synthDsAcsCtrl %04X setting for P2P. Check BIOS setting for ACS\r\n"
#define PMG_TRACE_STR_PTP_ADDRTRAP_EXT_BRIDGE       "PTP: Detected EP BDF %06X HBDF %06X under ext bridge 1stPcieDevType:EpDsPortNum %04X allow self trapping\r\n"
#define PMG_TRACE_STR_PTP_ADDRTRAP_DS_EP_LIST_INC   "PTP: Include DSP BDF %06X HBDF %06X 1stPcieDevType:targetDsPortNum %04X EP list for update or removal CreateAddrTrap %02X\r\n"
#define PMG_TRACE_STR_SRIOV_ADDRTRAP_SUMMARY        "SRIOV ADDRTRAP: addrTrapIdx %x powOfTwoToUse(U8):BarNum(U8) %x remSzToTrap %x addrTrapSzToUse %x\r\n"
#define PMG_TRACE_STR_SRIOV_ADDRTRAP_ADDRESS        "SRIOV ADDRTRAP: [%X_%08X-->%X_%08X]\r\n"
#define PMG_TRACE_STR_SRIOV_ADDRTRAP_DEL_PARAMS     "SRIOV ADDRTRAP: Delete addrTrapIdx %x stn %x BarNum %x\r\n"
#define PMG_TRACE_STR_SRIOV_VF_ENABLE               "SRIOV: VFEN: HBDF %06X NumVF(U16):HostNumBuses(U8) 0x%06X VFStride(U16):FirstVFOffset(U16) 0x%08X CtrlReg 0x%04X\r\n"
#define PMG_TRACE_STR_SRIOV_VF_DISABLE              "SRIOV: VFDIS: HBDF %06X NumVF(U16):HostNumBuses(U8) 0x%06X VFStride(U16):FirstVFOffset(U16) 0x%08X CtrlReg 0x%04X\r\n"
#define PMG_TRACE_STR_SRIOV_VF_MSE_ENABLE           "SRIOV: VFMSEEN: HBDF %06X NumVF 0x%x status %x CtrlReg 0x%x\r\n"
#define PMG_TRACE_STR_SRIOV_VF_MSE_DISABLE          "SRIOV: VFMSEDIS: HBDF %06X NumVF 0x%x CtrlReg 0x%x\r\n"
#define PMG_TRACE_STR_SRIOV_VF_BAR_RESTORE          "SRIOV: VF BAR Offset: %02X Val:%02X_%08X [EP_%04x]\r\n"
#define PMG_TRACE_STR_SRIOV_UPDATE_HOST_MASK        "SRIOV: HBDF %06X HostFlags:barNum %06X HostMask %08X updated with BitNumSet %02X\r\n"
#define PMG_TRACE_STR_SRIOV_HOST_SYSPZ_INVALID      "SRIOV: ERROR: HBDF %06X Detect invalid host SysPageSize %08X UserSupPageSize %08X\r\n"
#define PMG_TRACE_STR_SRIOV_HOST_SYSPZ_VFRB_CHK     "SRIOV: WARN: HBDF %06X System Page Size Update HostFlags:barNum:BitNumSet %08X curBarSize %08X_%08X < RB size\r\n"
#define PMG_TRACE_STR_SRIOV_HOST_SYSPZ_VFRB_CHK_2   "SRIOV: WARN: curResizeBarSize %08X_%08X\r\n"
#define PMG_TRACE_STR_SRIOV_EP_SUP_SYSPZ_ZERO_CHK   "SRIOV: WARN: EP BDF %06X with unexpected SupPageSize 0x%08X, use bit0 for SR-IOV bar mask\r\n"
#define PMG_TRACE_STR_MPT_RESET_TASK_ERROR          "ERROR: Unable to schedule reset task for MPT %d\r\n"
#define PMG_TRACE_STR_MPT_REMOVAL_TASK_ERROR        "ERROR: Unable to schedule MPT removal task\r\n"
#define PMG_TRACE_STR_MPT_BUS_CHG_NOTIFY_TASK_ERROR "ERROR: Unable to schedule MPT %d bus number change notify task\r\n"
#define PMG_TRACE_STR_PHYS_EP_REMOVAL_TASK_ERROR    "ERROR: Unable to schedule device removal task\r\n"
#define PMG_TRACE_STR_HAM_RX_NOTIFY_TASK_ERROR      "ERROR: Unable to schedule HAM Rx notify task\r\n"
#define PMG_TRACE_STR_PHYS_EP_FLR_TASK_ERROR        "ERROR: Unable to schedule reset task for a device\r\n"
#define PMG_TRACE_STR_SM_SERDES_STS                 "SM SerDes Info: Status= %x\r\n"
#define PMG_TRACE_STR_SM_SERDES_PORT_PROP_FAIL      "SM SerDes: Failed to query port (0x%x) properties, status 0x%x\r\n"
#define PMG_TRACE_STR_SM_SERDES_UNKNOWN_REQ_OPT     "SM SerDes: Unknown command request option\r\n"
#define PMG_TRACE_STR_SM_SERDES_INVALID_TX_EQ_OPT   "SM SerDes: Invalid TX equlization option 0x%x\r\n"
#define PMG_TRACE_STR_SM_SERDES_PORT_WIDTH_FAIL     "SM SerDes: Failed to get port (0x%x) width, status 0x%x\r\n"

#define PMG_TRACE_STR_REBAR_PCIE_INVALID_BAR_NUM    "REBAR: ERROR: Invalid BarNum PCI Query BDF %06X RBCapOff:IsVfRb %06X resizableBarCtrl %x status %x\r\n"
#define PMG_TRACE_STR_REBAR_PCIE_QUERY              "REBAR: PCI Query BDF %06X RBCapOff:IsVfRb:i %08X RbCap %08X RbCtrl %08X\r\n"
#define PMG_TRACE_STR_REBAR_NONPF_USER_CAP_WARN     "REBAR: WARN: BDF %06X Case:UsrShift:Sriov:Bar %08X epRbCapReg %08X CurNonPfRbMaxCapSz %08X UserNonPfMaxCap invalid\r\n"
#define PMG_TRACE_STR_REBAR_NONPF_USER_CAP          "REBAR: BDF %06X UsrShift:Sriov:Bar %06X epRbCapReg %08X updatedRbCapReg %08X\r\n"
#define PMG_TRACE_STR_REBAR_PCI_CAP_LIMIT           "REBAR: WARN: BDF %06X checkUserNonPfRb:IsSriov:Bar %06X CapReg %08X CtrlReg %08X exceed 128TB BAR support limit\r\n"
#define PMG_TRACE_STR_REBAR_INVALID_OFFSET          "REBAR: ERROR: Invalid Offset from HBDF %06X GBDF %06X Offset:rbOffset %08X capOffset:IsVfRb:numberOfRb %08X\r\n"
#define PMG_TRACE_STR_REBAR_INVALID_BAR_NUM         "REBAR: ERROR: Invalid BarNum from GBDF %06X capOffset:rbOffset %08X regVal %x status %x\r\n"
#define PMG_TRACE_STR_REBAR_INVALID_BAR             "REBAR: ERROR: Detect >= 4GB resize for none 64 bits bar HBDF %06X Flags:RbSize:RbBarNum %08X IsVfRb %02X\r\n"
#define PMG_TRACE_STR_REBAR_SMALLER_RB              "REBAR: Detect < Resized Bar Size from HBDF %06X GBDF %06X Flags:RbSize:RbBarNum %08X IsVfRb %02X\r\n"
#define PMG_TRACE_STR_REBAR_EXCEED_ENUM_SIZE        "REBAR: ERROR: Detect > Enum Bar Size from HBDF %06X IsVfRb:RbSize:RbBarNum %06X enumSize %08X_%08X\r\n"
#define PMG_TRACE_STR_REBAR_BAR_MASK_UPDATE         "REBAR: HBDF %06X IsVfRb:RbSize:RbBarNum %06X Updated Mask %08X_%08X\r\n"
#define PMG_TRACE_STR_REBAR_TRAP_VF_EXCEED_ENUM_SZ  "REBAR: ERROR: HBDF %06X NumVF:TotalVF %08X Detect TrapSize %08X_%08X > (EnumBarSize * TotalVF)\r\n"
#define PMG_TRACE_STR_REBAR_TRAP_PF_EXCEED_ENUM_SZ  "REBAR: ERROR: HBDF %06X Src:Flags:BarNum %08X Detect CurBarSize %08X_%08X > EnumBarSize\r\n"
#define PMG_TRACE_STR_REBAR_CFG_RD_NONPF_CAP_MAX    "REBAR: NonPf HBDF %06X rbOffset:IsVfRb:resizeBarNum %06X return user cap max Value %08X MaskBE %08X\r\n"
#define PMG_TRACE_STR_REBAR_CFG_RD_CAP_LIMIT        "REBAR: WARN: HBDF %06X IsVfRb:rbOffset %06X CfgRd EpCap %08X MaskBE %08X exceed 128TB BAR support limit\r\n"

#define PMG_TRACE_STR_SM_CP_CMD_ALREADY_IN_PROG     "ERROR: Certificate Provisioning command already in progress\r\n"
#define PMG_TRACE_STR_SM_CP_CMD_IN_PROG_ABORT       "ERROR: Aborting incomplete command 0x%x state 0x%x\r\n"
#define PMG_TRACE_STR_SM_CP_INVALID_PAYLOAD_TYPE    "ERROR: Invalid RW buffer payload type for Certificate Provisioning operation\r\n"
#define PMG_TRACE_STR_SM_CP_INVALID_PAYLOAD_SZ      "ERROR: Invalid payload size 0x%x\r\n"
#define PMG_TRACE_STR_SM_CP_INVALID_OFFSET_VALUE    "ERROR: Invalid offset value 0x%x\r\n"
#define PMG_TRACE_STR_SM_CP_INVALID_OFFSET_SZ_VAL   "ERROR: Invalid offset 0x%x and size 0x%x value\r\n"
#define PMG_TRACE_STR_SM_CP_ALLOC_MEM_FAIL          "ERROR: Certificate Provisioning staging buffer memory alloc failed\r\n"
#define PMG_TRACE_STR_SM_CP_ALLOC_RES_FAIL          "ERROR: Certificate Provisioning command alloc resources failed\r\n"
#define PMG_TRACE_STR_SM_CP_EXPORT_CSR_API_FAIL     "ERROR: Export csr abort, API failed.\r\n"
#define PMG_TRACE_STR_SM_CP_READ_CSR_API_FAIL       "ERROR: Read cert abort, API failed.\r\n"
#define PMG_TRACE_STR_SM_CP_IMPORT_CSR_API_FAIL     "ERROR: Import certificate abort, API failed.\r\n"
#define PMG_TRACE_STR_SM_CP_INVALID_CMD_STATE       "ERROR: Invalid cmd state 0x%x\r\n"
#define PMG_TRACE_STR_SM_CP_INVALID_CERT_LEN        "ERROR: Invalid certificate chain length 0x%x\r\n"
#define PMG_TRACE_STR_SM_CP_READ_CMD_ARGS           "READ CMD ARGS: Offset 0x%x, SlotGroup 0x%x, Slot 0x%x, Operation 0x%x\r\n"
#define PMG_TRACE_STR_SM_CP_WRITE_CMD_ARGS          "WRITE CMD ARGS: Offset 0x%x, SlotGroup 0x%x, Slot 0x%x, Operation 0x%x\r\n"
#define PMG_TRACE_STR_SM_CP_IMPORT_CSR_OFF_ERR      "ERROR: Import certificate abort, incorrect offset (expecting offset=0)\r\n"

#define PMG_TRACE_STR_LINK_RESET_ISSUE_HOT_RESET    "Link Reset SM: Trigger Secondary Bus Reset for port %d\r\n"
#define PMG_TRACE_STR_LINK_RESET_DONT_ADD_EN_EP     "Port is under Recovery, Do Not add enabler EP\r\n"
#define PMG_TRACE_STR_LINK_RESET_LINK_DN_TIMEOUT    "ERROR: Post recovery reset- Link is Down for %d ms\r\n"
#define PMG_TRACE_STR_LINK_RESET_MALLOC_FAILURE     "ERROR: Unable to allocate memory for Link Reset task for port %d\r\n"
#define PMG_TRACE_STR_LINK_RESET_TASK_ERROR         "ERROR: Unable to schedule Link Reset task for port %d (status=%d)\r\n"
#define PMG_TRACE_STR_PORT_RECONFIG                 "SRCFG: Reconfig S%02d: %04Xh -> %04Xh (HostMask:%04Xh)\r\n"
#define PMG_TRACE_STR_PORT_RECONFIG_ERR             "SRCFG: ERROR: S%02d reconfiguration failed (status=%d)\r\n"
#define PMG_TRACE_STR_PORT_RECONFIG_PORT_ADD        "SRCFG: Add new host P%02d\r\n"
#define PMG_TRACE_STR_PORT_RECONFIG_PORT_DEL        "SRCFG: Remove host P%02d\r\n"
#define PMG_TRACE_STR_PORT_RECONFIG_PORT_ADD_ERR    "SRCFG: ERROR: Host P%02d add failed (status=%d)\r\n"
#define PMG_TRACE_STR_PORT_RECONFIG_PORT_DEL_ERR    "SRCFG: ERROR: Host P%02d removal failed (status=%d)\r\n"
#define PMG_TRACE_STR_PORT_RECONFIG_CFG             "SRCFG: Reconfigure S%02d cfg:%04Xh portTypes:%08Xh clkMode:%08Xh\r\n"

#define PMG_TRACE_STR_HP_INT_DS_TASK_CR_FAILED      "HP: ERROR: Internal DS port %d [%02X:%04X] task creation failed (stat=%d)\r\n"
#define PMG_TRACE_STR_HP_EXT_DS_TASK_CR_FAILED      "HP: ERROR: External DS port [%02X:%04X] task creation failed (stat=%d)\r\n"

#define PMG_TRACE_STR_HOST_DEV_INSERT_INFO_1        "H%02d: Insert DevType:PortNum:PortType(%08X) BDF %06X--\r\n"
#define PMG_TRACE_STR_HOST_DEV_INSERT_INFO_2        "----->under DevType:PortNum:PortType(%08X) BDF %06X HBDF %06X\r\n"
#define PMG_TRACE_STR_HOST_DEV_INSERT_TASK_1        "H%02d: Insert Dev BDF %06X under Dev BDF %06X Task Triggered, InsReqCnt:%d\r\n"
#define PMG_TRACE_STR_HOST_DEV_INSERT_TASK_2        "H%02d: Insert Dev BDF %06X under Dev BDF %06X Task Completed, InsCmpCnt:%d\r\n"
#define PMG_TRACE_STR_HOST_DEV_INSERT_SM_PAUSE      "H%02d: InsertSM Dev BDF %06X P2P Dev BDF %06X Rmv ReqCnt:CmpCnt %04X is paused (Link down priority)\r\n"
#define PMG_TRACE_STR_HOST_DEV_INSERT_SM_ABRT_1     "H%02d: InsertSM Dev BDF %06X under Dev BDF %06X is aborted (Task Terminated)\r\n"
#define PMG_TRACE_STR_HOST_DEV_INSERT_SM_ABRT_2     "H%02d: InsertSM Dev BDF %06X under Dev BDF %06X is aborted (Dev/Parent under removal)\r\n"
#define PMG_TRACE_STR_HOST_DEV_INSERT_ERR_TASK      "H%02d: ERROR: Unable to insert BDF %06X (task unavailable) (status=%d)\r\n"
#define PMG_TRACE_STR_HOST_DEV_INSERT_ERR_SM        "H%02d: ERROR: Unable to insert Dev Type:PortNum:PortType(%08X) BDF(%06X) (status=%d)\r\n"
#define PMG_TRACE_STR_HOST_DEV_INSERT_SM_UPAUSE     "InsertSM is unpaused:Dev BDF %06X PBDF %06X\r\n"

#define PMG_TRACE_STR_HOST_DEV_REMOVE_INFO_1        "H%02d: Remove DevType:PortNum:PortType(%08X) BDF %06X HBDF %06X--\r\n"
#define PMG_TRACE_STR_HOST_DEV_REMOVE_INFO_2        "------>from DevType:PortNum:PortType(%08X) BDF %06X HBDF %06X\r\n"
#define PMG_TRACE_STR_HOST_DEV_REMOVE_TASK_1        "H%02d: Remove Dev BDF %06X from Dev BDF %06X Task Triggered, RmvReqCnt:%d\r\n"
#define PMG_TRACE_STR_HOST_DEV_REMOVE_TASK_2        "H%02d: Remove Dev BDF %06X from Dev BDF %06X Task Completed, RmvCmpCnt:%d\r\n"
#define PMG_TRACE_STR_HOST_DEV_REMOVE_DS_REL        "H%02d: DS P%02d released in removal SM\r\n"
#define PMG_TRACE_STR_HOST_DEV_REMOVE_SM_ABRT       "H%02d: RemoveSM Dev BDF %06X from Dev BDF %06X is aborted (Task Terminated)\r\n"
#define PMG_TRACE_STR_HOST_DEV_REMOVE_SM_SM_PAUSE   "RemoveSM is paused: InsReqCnt:%d, InsCmpCnt:%d, RmvReqCnt:%d, RmvCmpCnt:%d\r\n"
#define PMG_TRACE_STR_HOST_DEV_REMOVE_ERR_TASK      "H%02d: ERROR: Unable to remove BDF[%06X] (task unavailable) (status=%d)\r\n"
#define PMG_TRACE_STR_HOST_DEV_REMOVE_ERR_SM        "H%02d: ERROR: Unable to remove Dev Type:PortNum:PortType(%08X) BDF(%06X) (status=%d)\r\n"
#define PMG_TRACE_STR_HOST_DEV_REMOVE_ERR_SM_PH     "H%02d: ERROR: Unable to insert PH for DevType:PortNum:PortType(%08X) BDF(%06X) (status=%d)\r\n"
#define PMG_TRACE_STR_HOST_DEV_MSI_SUCCESS          "MSI_SENT: from Dev BDF %06X PBDF %06X Loc %02X\r\n"

#define PMG_TRACE_STR_HOST_DEV_REM_SM_PAUSE_1       "RemoveHostDevSM is paused: Dev BDF %06X Child BDF %06X DevType Dev:Child %08X\r\n"
#define PMG_TRACE_STR_HOST_DEV_REM_SM_PAUSE_2       "RemoveHostDevSM is paused: Dev BDF %06X Ins Req:Cmpl %04X Rem Req:Cmpl %04X\r\n"
#define PMG_TRACE_STR_HOST_DEV_REM_SM_UN_PAUSE      "RemoveHostDevSM is unpaused: Dev BDF %06X Pause Reason %04X\r\n"

#define PMG_TRACE_STR_HOST_DEV_INS_ENB_SM_PAUSE_1   "InsertEnbSM is paused: InsReqCnt:%d, InsCmpCnt:%d, RmvReqCnt:%d, RmvCmpCnt:%d\r\n"
#define PMG_TRACE_STR_HOST_DEV_INS_ENB_SM_PAUSE_2   "InsertEnbSM is paused: LnkCtlReg: %x, BridgeCtlReg: %x, DpcStsReg: %x\r\n"
#define PMG_TRACE_STR_HOST_DEV_INS_ENB_SM_UPAUSE_1  "InsertEnbSM is unpaused: InsReqCnt:%d, InsCmpCnt:%d, RmvReqCnt:%d, RmvCmpCnt:%d\r\n"
#define PMG_TRACE_STR_HOST_DEV_INS_ENB_SM_UPAUSE_2  "InsertEnbSM is unpaused: LnkCtlReg: %x, BridgeCtlReg: %x, DpcStsReg: %x\r\n"

#define PMG_TRACE_STR_HOST_DEV_INS_ENB_SM_ABRT_1    "H%02d: InsertEnbSM Dev BDF %06X under Dev BDF %06X is aborted (Task Terminated)\r\n"
#define PMG_TRACE_STR_HOST_DEV_INS_ENB_SM_ABRT_2    "H%02d: InsertEnbSM Dev BDF %06X under Dev BDF %06X is aborted (Enabler not required)\r\n"

#define PMG_TRACE_STR_HOST_DEV_HP_FAIL_ENTRY_SKIP   "HPFAIL: BDF %06X PBDF %06X Location:msiStatus %04X skip\r\n"
#define PMG_TRACE_STR_HOST_DEV_HP_FAIL_ENTRY_ADD    "HPFAIL: BDF %06X PBDF %06X Idx:EntryLenInDw:Location %06X Value0 %08X added\r\n"
#define PMG_TRACE_STR_HOST_DEV_HP_FAIL_ENTRY_ADD_2  "HPFAIL: Value1 %08X Value2 %08X\r\n"

#define PMG_TRACE_STR_DS_LNK_MGMT_CTX_MUTEX_FAILED  "ERROR: DS Link Mgmt Contex Mutex(%c) failed, (status=%d), Line# %u\r\n"
#define PMG_TRACE_STR_HP_LNK_DN_DS_LIST_UPDATE_PEND "HP: Link Down DS P%02d [%02X:%02X.%X] DevList Update Pending\r\n"
#define PMG_TRACE_STR_HP_LNK_UP_DS_LIST_UPDATE_PEND "HP: Link Up DS P%02d [%02X:%02X.%X] DevList Update Pending\r\n"
#define PMG_TRACE_STR_INIT_DS_LIST_UPDATE_PEND      "INIT: DS P%02d [%02X:%02X.%X] DevList Update Pending\r\n"

#define PMG_TRACE_STR_INT_PHYS_DS_LINK_UP_SM_ABRT   "LinkUp SM aborted for internal DS P%d [%02X:%02X.%X](Task Terminated)\r\n"
#define PMG_TRACE_STR_EXT_PHYS_DS_LINK_UP_SM_ABRT   "LinkUp SM aborted for external DS P%d [%02X:%02X.%X](Task Terminated)\r\n"

#define PMG_TRACE_STR_BLOCKED_MUTEX_INFO_PRINT_1    "Blocked MutexHandle %x info retrieval status %d\r\n"
#define PMG_TRACE_STR_BLOCKED_MUTEX_INFO_PRINT_2    "MutexName- %c%c%c%c\r\n"
#define PMG_TRACE_STR_BLOCKED_MUTEX_INFO_PRINT_3    "OwnerThread %x OwnerCnt %d nextMutex %x\r\n"
#define PMG_TRACE_STR_BLOCKED_MUTEX_INFO_PRINT_4    "FirstSuspendedThread %x SuspendedThreadCnt %d\r\n"
#define PMG_TRACE_STR_PHYS_EP_PARENT_DS_ARI_WARN    "WARN: ARI device BDF %04X with DS BDF %04X AriFwd Capability off\r\n"

#define PMG_TRACE_STR_PCI_DEV_MUTEX_FAILED          "ERROR: PCI Dev Mutex(%c) failed, (status=%d)\r\n"
#define PMG_TRACE_STR_DS_PCI_DEV_LST_MALLOC_FAILURE "ERROR: Memory allocation failed to process [%02X:%02X] DS P%02d devlist\r\n"
#define PMG_TRACE_STR_DS_PCI_DEV_LST_TASK_CR_FAIL   "ERROR: Task creation failed to process [%02X:%02X] DS P%02d devlist\r\n"
#define PMG_TRACE_STR_DS_PCI_DEV_LST_PROCESS_INFO   "Process DS [%02X:%02X] P%02d BusSec:Sub (%08X)\r\n"
#define PMG_TRACE_STR_SYNTH_HAMINT_SIGNALHOST       "H%02d: HAM interrupt sent from NT endpoint [%02X:%02X.%X]\r\n"

#define PMG_TRACE_STR_CFG_PAGE_VDSP_ACCESS_ERR      "CFG: ERROR: vDSP configuration page access got failure with Status:0x%x\r\n"
#define PMG_TRACE_STR_CFG_PAGE_VDSP_HOST_PORT_WRONG "CFG: WARN: vDSP entry %02Xh has invalid host port num %02Xh, the vDSP will be skipped\r\n"
#define PMG_TRACE_STR_CFG_PAGE_VDSP_PHY_PORT_WRONG  "CFG: WARN: vDSP entry %02Xh has invalid pDSP num %02Xh, the pDSP will be marked as unbound at vDSP entry\r\n"
#define PMG_TRACE_STR_CFG_PAGE_VDSP_DUPLICATE_IDX   "CFG: WARN: vDSP id %02Xh is duplicated in entry %02Xh, the new entry will be skipped\r\n"
#define PMG_TRACE_STR_CFG_PAGE_VDSP_SLOT_FULL       "CFG: WARN: vDSP slot assigned to host port %02Xh is full, vDSP entry with index %02Xh from cfg page is skipped\r\n"
#define PMG_TRACE_STR_CFG_PAGE_VDSP_ENTRY_ALLOC_ERR "CFG: ERROR: Unable to allocate memory for vDSP index %d in entry %d\r\n"
#define PMG_TRACE_STR_CFG_PAGE_VDSP_ALLOC_ERR       "CFG: ERROR: Unable to allocate memory for vDSP mapping page with size %d\r\n"
#define PMG_TRACE_STR_CFG_PAGE_VDSP_SLOT_ALLOC_ERR  "CFG: ERROR: Unable to allocate memory for vDSP slot array with size %d\r\n"
#define PMG_TRACE_STR_CFG_PAGE_VDSP_MAPPING_LOADED  "CFG: vDSP mapping page has been loaded successfully\r\n"
#define PMG_TRACE_STR_CFG_PAGE_STATION_ACCESS_ERR   "CFG: ERROR: station configuration page access got failure with Status:0x%x\r\n"
#define PMG_TRACE_STR_CFG_PAGE_STATION_ALLOC_ERR    "CFG: ERROR: Unable to allocate memory for station page with size %d\r\n"
#define PMG_TRACE_STR_DS_DEVICE_NUMBER              "DS%02d: Physical Port Device Cnt %02d, Synthetic tree Device Cnt %02d\r\n"
#define PMG_TRACE_STR_TLP_COR_ERR_MSG_SEND          "H%02d: Correctable Error Message with tag %02X and reqId %02X is sent to the host\r\n"
#define PMG_TRACE_STR_DPC_SW_TRIG_SUCCESS           "DPC: Trig success: DsResGrp:%02X, msgSent:%02X, Dev Ctrl Reg:%02X, DPC cap reg:%02X\r\n"
#define PMG_TRACE_STR_DPC_SW_STATUS_CLEAR_SUCCESS   "DPC: Status Clear success: DsResGrp:%02X, Link Status Reg:%02X\r\n"
#define PMG_TRACE_STR_DPC_SW_TRIG_EMU_UNSUPPORT     "DPC: Unsupported: vDSP mapping valid bit:%02X, Port type:%02X, P2P flag:%02X, flags:%02X\r\n"
#define PMG_TRACE_STR_DPC_SW_TRIG_UNEXPECTED_STATE  "DPC: Unexpected Trig State: DsResGrp:%02X, Link Status Reg:%02X, Child Dev Type:%02X\r\n"
#define PMG_TRACE_STR_DPC_SW_CLEAR_UNEXPECTED_STATE "DPC: Unexpected Clear State: DsResGrp:%02X, Link Status Reg:%02X\r\n"
#define PMG_TRACE_STR_DPC_SW_CLEAR_NO_ENABLER_EP    "DPC: No Enabler EP after clearing DPC status: DsResGrp:%02X, Link Status Reg:%02X\r\n"
#define PMG_TRACE_STR_SM_QUERY_PORT_PROP_VDSP       "SM: Query VDSP Prop: idx:0x%02x, vDSP ID:0x%02x, Physical Port with domain:0x%08x\r\n"
#define PMG_TRACE_STR_SW_QUERY_VDSP_NUM             "H%02d: Number of vDSP: (%04X)\r\n"
#define PMG_TRACE_STR_SM_ERR_UNBIND_VDSP            "SMERR: Failed to Unbind vDSP Tag:%d, SwId:%04Xh, vDSP ID:%d, Status:0x%x\r\n"
#define PMG_TRACE_STR_SM_ERR_GET_VDSP_ENTRY         "SMERR: Failed to retrieve vDSP entry with Index :%d, numvDSPs:%d\r\n"
#define PMG_TRACE_STR_SM_ERR_BIND_DS_VDSP           "SMERR: SwId:%04Xh, Failed to Bind DS P%02d -> vDSP P%02d with Status:0x%x\r\n"
#define PMG_TRACE_STR_SM_ERR_BINDING_PARAMETER      "SMERR: Failed to Bind vDSP P%02d with Host Port P%02d, Tag:0x%x, SwId:0x%x\r\n"
#define PMG_TRACE_STR_SM_ERR_UNBINDING_PARAMETER    "SMERR: Failed to Unbind vDSP P%02d with Host Port P%02d, Tag:0x%x, SwId:0x%x\r\n"
#define PMG_TRACE_STR_VDSP_BINDING_DPC_TRIG         "vDSP binding: vDSP %02Xh has pending DPC trigger event when binding DS port %02Xh\r\n"
#define PMG_TRACE_STR_VDSP_BINDING_VDSP_INVALID     "vDSP binding ERR: vDSP %02Xh is invalid or it's in use when binding DS port %02Xh to Host domain %02Xh\r\n"
#define PMG_TRACE_STR_VDSP_BINDING_VDSP_IN_USE      "vDSP binding ERR: DS port %02Xh in Host domain %02Xh was already bound to vDSP %02Xh\r\n"
#define PMG_TRACE_STR_VDSP_BINDING_PORT_IN_USE      "vDSP binding ERR: DS port %02Xh in Host domain %02Xh was used\r\n"
#define PMG_TRACE_STR_VDSP_BINDING_DS_UNRELEASED    "vDSP binding ERR: DS port %02Xh hasn't been released from another vDSP with flag %02Xh\r\n"
#define PMG_TRACE_STR_VDSP_BINDING_DS_IN_PROGRESS   "vDSP binding: DS port %02Xh has been bound to the Host domain %02Xh with the vDSP %02Xh\r\n"
#define PMG_TRACE_STR_VDSP_UNBINDING_DS_UNBOUND     "vDSP unbinding: DS port %02Xh has been unbound from the Host domain %02Xh with the vDSP %02Xh\r\n"
#define PMG_TRACE_STR_MCPUMSG_MUTEX_CREATE_FAIL     "MCPUMSG: ERROR: Create mutex failed at 0x%x\r\n"
#define PMG_TRACE_STR_MCPUMSG_MUTEX_ALLOC_FAIL      "MCPUMSG: ERROR: Allocate mutex failed at 0x%x\r\n"
#define PMG_TRACE_STR_MCPUMSG_EVNT_ALLOC_FAIL       "MCPUMSG: ERROR: Allocate event failed at 0x%x\r\n"
#define PMG_TRACE_STR_MCPUMSG_EVNT_CREATE_FAIL      "MCPUMSG: ERROR: Create event failed at 0x%x\r\n"
#define PMG_TRACE_STR_MCPUMSG_ERR_INVALID_LEN       "MCPUMSG: ERROR: Invalid pcktPayloadLen 0x%x is received.ID:0x%x\r\n"
#define PMG_TRACE_STR_MCPUMSG_INVALID_PAYLOAD_LEN   "MCPUMSG: ERROR: Length:0x%x exceeds max allowed value:0x%x.ID:0x%x\r\n"
#define PMG_TRACE_STR_MCPUMSG_NEW_MSG_NO_NEW_PCKT   "MCPUMSG: ERROR: New Message but PacketNum=0x%x\r\n"
#define PMG_TRACE_STR_MCPUMSG_ERR_INVALID_MSG_LEN   "MCPUMSG: ERROR: Invalid MsgLen(0x%x) received. Location = 0x%x\r\n"
#define PMG_TRACE_STR_MCPUMSG_ERR_NOT_ALL_DATA      "MCPUMSG: ERROR: Last packet, not all data received. ptrMsgCntxt:0x%x, CurrPayloadOffset:0x%x, MsgPayloadLenDw:0x%x\r\n"
#define PMG_TRACE_STR_MCPUMSG_ERR_MSG_CTX_MEM_ALOC  "MCPUMSG: ERROR: Memory allocation for message context failed\r\n"
#define PMG_TRACE_STR_MCPUMSG_ERR_MSG_MEM_ALOC      "MCPUMSG: ERROR: Memory allocation for message failed\r\n"
#define PMG_TRACE_STR_MCPUMSG_ERR_HDR_VER_MISMATCH  "MCPUMSG: ERROR: Incorrect header version 0x%x. Expected: 0x%x.Location = 0x%x\r\n"
#define PMG_TRACE_STR_MCPUMSG_ERR_PKT_OUT_OF_ORDER  "MCPUMSG: ERROR: Out of order packet received. ptrMsgCntxt:0x%x, PacketNum:0x%x, CurrPacketNum:0x%x\r\n"
#define PMG_TRACE_STR_MCPUMSG_ERR_TOO_MUCH_DATA     "MCPUMSG: ERROR: Too much data received. ptrMsgCntxt:0x%x, CurrPayloadOffset:0x%x, pcktPayloadLen:0x%x, MsgPayloadLenDw:0x%x\r\n"
#define PMG_TRACE_STR_MCPUMSG_ERR_MALFORMED_PKT     "MCPUMSG: ERROR: Malformed packet received. (Bytes recvd)PktMsgLen:0x%x, (M2M header)msgLen:0x%x, Loc:%d\r\n"
#define PMG_TRACE_STR_MCPUMSG_ERR_INVALID_SRC_ADDR  "MCPUMSG: ERROR: Invalid source address type received. PktMsgSrc:0x%x, (M2M header)SrcAddrType:0x%x, Loc:%d\r\n"
#define PMG_TRACE_STR_MCPUMSG_REQUEST_INSERT        "MCPUMSG: Insert Mcpu packet in Mcpu Msg Rcvd list Msg Pkt Hdr DW0: 0x%08x DW1: 0x%08x DW2: 0x%08x\r\n"
#define PMG_TRACE_STR_MCPUMSG_RCVD_MUTEX            "MCPUMSG: ERROR: Failed to get Mcpu message mutex. haliStatus:0x%x McpuMsgMutex:0x%x Status:0x%x\r\n"
#define PMG_TRACE_STR_MCPUMSG_RECVD_EVENTS          "MCPUMSG: Mcpu Msg handler received the event HdlMcpuMsgRecvdEvents eventFlags:0x%08x\r\n"
#define PMG_TRACE_STR_MCPUMSG_EVENT_READ            "MCPUMSG: Mcpu Msg handler ListMcpuMsgsRecvd Msg Pkt Hdr DW0: 0x%08x DW1: 0x%08x DW2: 0x%08x\r\n"
#define PMG_TRACE_STR_MCPU_MSG_TYPE_ERROR           "MCPUMSG: ERROR: Unsupported Message Type: 0x%08x. Msg Pkt Hdr DW0: 0x%08x DW1: 0x%08x DW2: 0x%08x\r\n"
#define PMG_TRACE_STR_MCPU_MSG_SEND_ERROR           "MCPUMSG: ERROR: Failed to Send MCPU Msg traceDW: 0x%08x. Msg Pkt Hdr DW0: 0x%08x DW1: 0x%08x DW2: 0x%08x\r\n"
#define PMG_TRACE_STR_MCPUMSG_SMAPI_RECVD_EVENTS    "MCPUMSG: SmAPI Mcpu Msg handler received the event HdlSmAPIMsgRecvdEvents eventFlags:0x%08x\r\n"
#define PMG_TRACE_STR_MCPUMSG_SMAPI_EVENT_READ      "MCPUMSG: SmAPI Mcpu Msg handler ListSmApiPacketsRecvd Msg Pkt Hdr DW0: 0x%08x DW1: 0x%08x DW2: 0x%08x\r\n"
#define PMG_TRACE_STR_MCPUMSG_EVENT_API_HNDL        "MCPUMSG: Mcpu API Msg type handler found entry ptrMsgCntxt:0x%08x, MsgLen:0x%08x CurrPayloadOffset:0x%08x CurrPacketNum:0x%x\r\n"
#define PMG_TRACE_STR_MCPUMSG_EVENT_NEW_MSG_CNTXT   "MCPUMSG: New msg context ptrMsgCntxt:0x%08x, pcktPayloadLen:0x%08x CurrPayloadOffset:0x%08x apiPayloadLen:0x%08x\r\n"
#define PMG_TRACE_STR_MCPUMSG_COMPLETE_MSG          "MCPUMSG: Complete message received. RequestTag:0x%x, apiPayloadLen:0x%08x CurrPayloadOffset:0x%08x CurrPacketNum:0x%x\r\n"
#define PMG_TRACE_STR_MCPUMSG_GET_MUTEX             "MCPUMSG: ERROR: Failed to get Mcpu message mutex. haliStatus:0x%x McpuMsgMutex:0x%x Status:0x%x\r\n"
#define PMG_TRACE_STR_MCPUMSG_SEND_MCPU_MSG         "MCPUMSG: Sending a Mcpu msg to domain(0x%x) dest(0x%x) Msgtype (0x%x) (len=0x%x)\r\n"
#define PMG_TRACE_STR_MCPUMSG_SEND_MCPU_HDR         "MCPUMSG: pmgMcpuMsgSend Msg Pkt Hdr DW0: 0x%08x DW1: 0x%08x DW2: 0x%08x\r\n"
#define PMG_TRACE_STR_MCPUMSG_SEND_MCTP_MSG         "MCPUMSG: Sending a Mctp msg to domain(0x%x) dest(0x%x) Msgtype (0x%x) (len=0x%x)\r\n"
#define PMG_TRACE_STR_MCPUMSG_SEND_MCTP_HDR         "MCPUMSG: pmgMctpMsgSend Msg Pkt Hdr DW0: 0x%08x DW1: 0x%08x DW2: 0x%08x\r\n"
#define PMG_TRACE_STR_SMAPI_GET_HNDLR_MUTEX         "SMERR: Failed to get SmApi handler mutex. haliStatus:0x%x smApiHandlerMutex:0x%x Status:0x%x\r\n"
#define PMG_TRACE_STR_SMAPI_CMD_HNDLR               "SM: SmAPI command handler: CmdId:0x%x Status:0x%x\r\n"
#define PMG_TRACE_STR_SMAPI_SEND_RSP                "SM: SmAPI send response: Found entry Context:0x%x PtrCmdRsp:0x%x RspPayloadLen:0x%x Status:0x%x\r\n"
#define PMG_TRACE_STR_HAM_RESP_MSG                  "HAM: Sending a HAM reply msg to domain(0x%x) dest(0x%x) Msgtype (0x%x) (len=0x%x)\r\n"
#define PMG_TRACE_STR_HAM_RQST_MSG                  "HAM: Sending a HAM request msg to domain(0x%x) dest(0x%x) Msgtype (0x%x) (len=0x%x)\r\n"
#define PMG_TRACE_STR_HAM_MSG_SEND                  "HAM: pmgHamMsgSend Msg Pkt Hdr DW0: 0x%08x DW1: 0x%08x DW2: 0x%08x\r\n"
#define PMG_TRACE_STR_DS_DEV_UPDATE_EP_SKIP_REM     "DIAG: EP skipped removal BDF %06X Source:Cnt %04X\r\n"
#define PMG_TRACE_STR_P2P_NONPF_MEM_ALLOC_FAIL      "WARN: Out of NonPF memory for P2P BDF %06X: Addr %08X Limit %08X Size Requested %08X\r\n"
#define PMG_TRACE_STR_SFI_CAM_WRITE_FAIL            "WARN: SFI CAM Write on BDF %06X: reg %08X value %08X failed\r\n"
#define PMG_TRACE_STR_SMAPI_SET_ERR_INJ_ERROR       "SM Set error injection failed. Status:0x%X\r\n"
#define PMG_TRACE_STR_SMAPI_GET_ERR_INJ_ERROR       "SM Get error injection failed. Status:0x%X\r\n"
#define PMG_TRACE_STR_SMAPI_GET_ERR_INJ_PORT_RESP   "SM Get port error injection response. ErrInjSupport=0x%08X, ErrorInjCtrl=0x%X\r\n"
#define PMG_TRACE_STR_SMAPI_GET_ERR_INJ_LANE_RESP   "SM Get lane error injection response. ErrInjSupport=0x%08X\r\n"
#define PMG_TRACE_STR_PERF_COUNTER_GET_FAIL         "ERROR: Failed to retrieve Performance Counters for Port: 0x%x, Status: 0x%x\r\n"
#define PMG_TRACE_STR_PERF_MONITOR_TASK_FAIL        "ERROR: Failed to create Performance Monitoring task, Status: 0x%x\r\n"
#define PMG_TRACE_STR_PERF_PROP_INIT_FAIL           "ERROR: Failed to init Performance Properties for Port: 0x%x, Status: 0x%x\r\n"
#define PMG_TRACE_STR_ALLO_BAD_BDF_FAIL             "ERROR: Failed to allocate BDF object for VF 0x%04x\r\n"
#define PMG_TRACE_STR_BAD_BDF_ALREADY_EXIST         "ERROR: Bad BDF object with 0x%04x already exist in the tree\r\n"
#define PMG_TRACE_STR_PCI_DEV_OBJ_NULL              "ERROR: PCIe device object is NULL\r\n"
#define PMG_TRACE_STR_NEW_TIME_SUCCESS_ISSUER       "SM: Issuer ID %d changed switch time.\r\n"
#define PMG_TRACE_STR_NEW_TIME_SUCCESS_COMPARE      "SM: Time change (Old: 0x%08X %08X ms, New 0x%08X %08X ms)\r\n"
#define PMG_TRACE_STR_RECURRING_TIME_SYNC           "SM: Issuer ID %d started a recurring time sync. It will end in %d seconds.\r\n"
#define PMG_TRACE_STR_ADJUST_TRACETIME              "SM: Trace timestamps %sadjusted to new time. Status: 0x%X\r\n"
#define PMG_TRACE_STR_NEW_TIME_ERROR                "SM: SMAPI SetSwitchTime received but time not adjusted due to error. Error: 0x%X\r\n"
#define PMG_TRACE_STR_NEW_TIME_BLOCKED              "SM: SMAPI SetSwitchTime received and blocked. BlockingIssuerID: %d, Expiration: 0x%08X %08X ms after Unix Epoch\r\n"
#define PMG_TRACE_STR_TIME_DURATION_CAP             "SM: SMAPI SetSwitchTime only supports <2 days between recurring time sync. HoldTimeDuration was shortened to 2 days.\r\n"
#define PMG_TRACE_STR_DIAG_PORT_EGRESS_TIMEOUT_DIS  "SM: Diagnostic Port Link Down on Egress Timeout was disabled for port %d\r\n"
#define PMG_TRACE_STR_DIAG_PORT_EGRESS_TIMEOUT_EN   "SM: Diagnostic Port Link Down on Egress Timeout was enabled for port %d. Timeout period is %d ms.\r\n"
#define PMG_TRACE_STR_DIAG_PORT_EVENT_OCCURRED      "SM: Diagnostic Port Link Down Event Occured on Port %d is %x\r\n"
#define PMG_TRACE_STR_SFI_DPF_ENABLED               "WARN: SFI Downstream Port Filtering is enabled on DS port %02Xh\r\n"
#define PMG_TRACE_STR_SFI_DPF_DISABLED              "INFO: SFI Downstream Port Filtering is disabled on DS port %02Xh\r\n"
#define PMG_TRACE_STR_PCI_DEV_ERR_CFG_REQ           "ERROR: MaskBE:0x%08x with AccessSize: 0x%02x is detected for target BDF 0x%04x\r\n"
#define PMG_TRACE_STR_PCI_DEV_ERR_IO_REQ            "ERROR: MaskBE:0x%08x with AccessSize: 0x%02x is detected for IO Address 0x%08x\r\n"
#define PMG_TRACE_STR_BAR_READ_CHANGED              "Phy BAR Changed: Global BDF %06X barOffset:barNum:IsSriovBar %08X savedVal 0x%08X devValue 0x%08X\r\n"
#define PMG_TRACE_STR_CFG_READ_CHANGED              "Phy CFG Changed: Global BDF %06X CfgOffset %08X savedVal 0x%08X devValue 0x%08X\r\n"
#define PMG_TRACE_STR_MULTISW_FW_UPDATE             "Multiswitch fw update MethodOption:%d InstanceId:0x%04X Status:0x%X\r\n"
#define PMG_TRACE_STR_SWITCH_INSTANCEID             "Multiswitch fw update Vendor:Device:%08X SubVendor:SubDevice:0x%08X InstanceId:0x%04X\r\n"
#define PMG_TRACE_STR_MULTISWITCH_UPDATE_PAGE       "Multiswitch fw update MethodOption:%X SwInstanceId:0x%X GPIOPins[0-31]:0x%08X [32-63]:0x%08X\r\n"
#define PMG_TRACE_STR_MULTISWITCH_GPIO_ERROR        "ERROR: gpiopin is not input. The value will be ignored. GpioId:%d Direction:%d BitLoc:%d InstanceId:0x%x\r\n"
#define PMG_TRACE_STR_MULTISWITCH_GPIO_WARN         "WARN: max allowed gpiopins are set:%d. The rest will be ignored."
#define PMG_TRACE_STR_PCIE_L1_SUBSTATES_ADD_CAP     "P%02d L1 Substates capability inserted offset: 0x%03X\r\n"
#define PMG_TRACE_STR_PCIE_L1_SUBSTATES_REM_CAP     "P%02d L1 Substates capability removed offset: 0x%03X\r\n"
#define PMG_TRACE_STR_PCIE_L1_SUB_REG_READ_ERR      "ERROR: P%02d reading L1 substates extended capabilites offset 0x%03X\r\n"
#define PMG_TRACE_STR_PCIE_LINK_ACTIVATION_TRIG     "PCIe: L1 PM Link Activation Success on DS P%02d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_PCIE_LINK_ACTIVATION_FAIL     "P%02d: L1 PM Link Activation MSI Wr failed on Bus:Slot [%02X:%02X] MSI errCode %d\r\n"
#define PMG_TRACE_STR_PCIE_NO_SYNTH_DEV_FOUND       "P%02d: No Synth (Mg)dev found\r\n"
#define PMG_TRACE_STR_PCIE_LINK_ACTIVATION_ERR      "Error: L1 PM Link Activation clear(W1C) status failed on DS P%02d\r\n"
#define PMG_TRACE_STR_PCIE_L1_PM_LINK_ERROR         "Error: L1 PM Link Activation error on DS P%02d L1PmSubCtrl1:0x%08X\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_LTR_RECVD        "P%02d: LTR Message received DW[0]:0x%08X, DW[1]:0x%08X, DW[3]:0x%08X\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_LTR_NOT_EN       "P%02d: LTR disabled DevCtrl2 0x%08x, LTR value: 0x%08x\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_LTR_NO_HOST      "P%02d: LTR update 0x%08x ignored, No valid host port associated\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_LTR_DIS_HOST     "P%02d: LTR update 0x%08x ignored, feature disabled on the host\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_LTR_NOT_DS       "P%02d: LTR ignored, Not from a DS port\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_LTR_UP_HOST      "P%02d: LTR value 0x%08x, update host %02d tree\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_LTR_NEW_VAL      "P%02d: LTR conglomerated val:0x%08x, new conglomerated val:0x%08x, ExtCap:0x%08x\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_LTR_SEND_TLP     "LTR Message sent CtrlDw:0x%08x, DW[0]:0x%08X, DW[1]:0x%08X, DW[3]:0x%08X\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_LTR_SEND_ERR     "P%02d: Error (0x%x) in forwarding LTR Message to host\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_LTR_STATE        "P%02d: LTR (0x%08x) request. current state is disabled(%d)\r\n"
#define PMG_TRACE_STR_TLP_PCIE_MSG_LTR_NO_VAL       "P%02d: LTR (0x%08x) SnoopReq (%d) NoSnoopReq (%d), Ignore LTR.\r\n"
#define PMG_TRACE_STR_TLP_ROUND_TRIP_TIME           "NP TLP Type %u Format %u Round Trip Time(Min/Max) 0x%X/0x%X ns\r\n"
#define PMG_TRACE_STR_SM_CREDIT_SET                 "SM Credit Setup: PortIndex=0x%x PacketType=0x%x\r\n"
#define PMG_TRACE_STR_SM_CREDIT_SETSTS              "SM Credit Setup: status=0x%x\r\n"
#define PMG_TRACE_STR_SM_CREDIT_GETDATA             "SM Credit Get Data: Port=0x%x\r\n"
#define PMG_TRACE_STR_SM_CREDIT_GETDATARSP          "SM Credit Get Data:  LiveDataLow=0x%x, LiveDataHigh = 0x%x,  FormatData = 0x%x\r\n"
#define PMG_TRACE_STR_SM_CREDIT_GETDATASTS          "SM Credit Get Data: status=0x%x\r\n"
#define PMG_TRACE_STR_SM_CREDIT_PORT_PROP_FAIL      "SM Credit Port %d properties Get: status=0x%x\r\n"
#define PMG_TRACE_STR_SM_CREDIT_OPCODE_FAIL         "SM Credit opcode %d: status=0x%x\r\n"
#define PMG_TRACE_STR_SM_CREDIT_PACKET_TYPE_FAIL    "SM Credit Packet Type %d: status=0x%x\r\n"
#define PMG_TRACE_STR_GET_SPDM_LENGTH_FAILED        "SM failed to get security info payload length status:0x%x\r\n"
#define PMG_TRACE_STR_GET_SPDM_SEC_INFO_FAILED      "SM failed to get SPDM security info\r\n"
#define PMG_TRACE_STR_SPDM_MEM_ALLOC_FAILED         "SM failed to allocate memory for SPDM security info\r\n"
#define PMG_TRACE_STR_SECBOOT_MEM_ALLOC_FAILED      "SM failed to allocate memory for secure boot info\r\n"
#define PMG_TRACE_STR_SM_TIMEOUT_INVALID_STN        "SM TagSBTimeout : Invalid station index.\r\n"
#define PMG_TRACE_STR_SM_TIMEOUT_INVALID_MODE       "SM TagSBTimeout : Invalid mode selected.\r\n"
#define PMG_TRACE_STR_SM_TIMEOUT_SUPPORTED_MODE     "SM TagSBTimeout : Command only supported in SSW.\r\n"
#define PMG_TRACE_STR_SM_TIMEOUT_SUPPORTED_STN_MODE "SM TagSBTimeout : Flash level write only supported on per station mode.\r\n"
#define PMG_TRACE_STR_SM_TIMEOUT_GET                "SM TagSBTimeout : QueryLevel : %d TimeoutMode : %d Stn Number : %d Timeout : %d\r\n"
#define PMG_TRACE_STR_SM_PERF_MON_ENTRY_STATUS      "SMAPI PerfMon: Adding Event Buffer Entry for Port:%d eventBufferStatus:0x%x\r\n"
#define PMG_TRACE_STR_SMAPI_STATUS_PERF_MON         "SMAPI PerfMon: command status:0x%x\r\n"
#define PMG_TRACE_STR_SMAPI_PERF_MON_INVALID_PORT   "SMAPI PerfMon: Port %d is not enabled\r\n"


#define PMG_TRACE_STR_SM_HISTORY_BUFFER_CLR_ERR     "ERROR: Failed to clear the history buffer BufferId: %d Status: %Xh \r\n"
#define PMG_TRACE_STR_SM_HISTORY_BUFFER_CFG_ERR     "ERROR: Failed to configure the history buffer BufferId: %d Status: %Xh \r\n"
#define PMG_TRACE_STR_SM_HISTORY_BUFFER_ATTR_ERR    "ERROR: Failed to get history buffer attributes Status: %Xh \r\n"
#define PMG_TRACE_STR_SM_HISTORY_BUFFER_GET_ERR     "ERROR: Failed to get the history buffer entries BufferId: %d Count %d Status: %Xh \r\n"

#define PMG_TRACE_STR_SM_CMD_SCSI_WRITE_DBG         "SM: SCSI_WR: AllocationLenBytes:PayloadLenBytes 0x%08X CmdCode 0x%04X *payloadPtr %08X *payloadPtr+1 %08X\r\n"
#define PMG_TRACE_STR_SM_CMD_SCSI_WRITE_RESP_DBG    "SM: SCSI_WR_RESP: Context %08X PtrPayload %x PayloadLen %08X Status %04X\r\n"
#define PMG_TRACE_STR_SM_CMD_SCSI_READ_DBG_ERR_0    "SM: SCSI_RD: ERR No response from previous scsi write SM API command\r\n"
#define PMG_TRACE_STR_SM_CMD_SCSI_READ_DBG_ERR_1    "SM: SCSI_RD: ERR Offset %x gScsiWriteSmApiRespLen %x\r\n"
#define PMG_TRACE_STR_SM_CMD_SCSI_READ_DBG          "SM: SCSI_RD: Offset %x Size %x PtrDstData %x dataSizeToCopy %04X\r\n"
#define PMG_TRACE_STR_SM_CMD_SCSI_COMPL_STATUS      "SM: CMD:%d  Response Length | Status :0x%08X Payload: 0x%08X 0x%08X\r\n"

#define PMG_TRACE_STR_HP_PROBE_HANDLE_SLOTCS          "HP: DS P%d ProbeAndHandleInt SlotCS 0x%x\r\n"
#define PMG_TRACE_STR_HP_PROBE_HANDLE_NO_HP_EVENTS    "HP: ProbeAndHandleInt: No HP events reported in DS P%d [%02X:%02X.%X]\r\n"
#define PMG_TRACE_STR_HP_PROBE_HANDLE_MSI_SEND        "DS P%d ProbeAndHandleInt Send MSI notification\r\n"
#define PMG_TRACE_STR_HP_CHECK_EVENT_LINK_DOWN        "DS P%d SlotCS=0x%X. HP notification can't be sent. Host PCIe link is down\r\n"
#define PMG_TRACE_STR_HP_CHECK_EVENT_HP_INT_DISABLED  "DS P%d SlotCS=0x%X. HP notification can't be sent. Host hasn't enabled the Global HP interrupt\r\n"
#define PMG_TRACE_STR_HP_CHECK_EVENT_NO_INTERRUPT     "DS P%d HP_CheckEvent No active Interrupt 0x%x\r\n"
#define PMG_TRACE_STR_HP_CHECK_EVENT_SLOTCS           "DS P%d HP_CheckEvent Slot CS=0x%08X\r\n"
#define PMG_TRACE_STR_HP_CHECK_EVENT_MSI_SEND_SUCCESS "DS P%d HP_CheckEvent MSI Send Success\r\n"
#define PMG_TRACE_STR_HP_CHECK_EVENT_MSI_SEND_FAILED  "DS P%d HP_CheckEvent MSI Send Failed\r\n"
#define PMG_TRACE_STR_HP_SEND_NOTIF_LINK_DOWN         "DS P%d Hp_SendNotification Do nothing, PCIe link down\r\n"
#define PMG_TRACE_STR_HP_SEND_NOTIF_HP_INTR_DISABLED  "DS P%d Hp_SendNotification Do nothing, HP Intr Disabled\r\n"
#define PMG_TRACE_STR_HP_SEND_NOTIF_SLOTCS            "DS P%d Hp_SendNotification regSlotCS=0x%08X hpIntActive %d\r\n"
#endif // PMG_TRACEDEBUGSTRINGS_H_INCL
