/***************************************************************************
 *                                                                         *
 *  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliPlatform.c
 *          Title:  Command line interface - Platform
 *     Programmer:  Kevin Mocklin
 *  Creation Date:  February 24, 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  10/10/24  VM   DCSG01808486: Dump certificate and SPDM debug in CLI
 *                               only when enabled in MFG page.
 *  10/08/24  VPK  DCSG01803241: Corrected print for MPT PF host port configuration
 *                               in pcie switch info
 *  10/02/24  SH   DCSG01802515: Deprecated flash level write of setsbtimeout
 *                               when firmware is running in device timeout mode
 *  10/02/24  SH   DCSG01801701: Added command for setting link width and speed
 *  09/25/24  SH   DCSG01802583: Added input validation for get/set tag sb timeout
 *  09/24/24  KD   DCSG01801866: SerDes info coredump section has been updated to include
 *                               additional amp and qskew parameters
 *  09/20/24  PK   DCSG01798498: Added timezone support to SMAPI_CMD_SET_SWITCH_TIME
 *  09/10/24  MG   DCSG01765244: Added function to setup performance monitoring
 *  09/09/24  RS   DCSG01790645: Fixed operation field usage of cliDiagPortLinkDownCond
 *  09/03/24  RS   DCSG01773202: Added Debug CLI functions for history buffer
 *  09/04/24  SS   DCSG01786823: Add sysDMA Length to sysDMA section of coredump
 *  09/05/24  SH   DCSG01776599: Added command for setting and getting TagSBTimeout
 *  08/27/24  PK   DCSG01784859: Fixed the invalid ports error message
 *  08/26/24  PK   DCSG01779267: Fixed the port num and count ranges in error messages
 *  08/26/24  PK   DCSG01782636: Fixed the range for Packet Type in error message
 *  08/26/24  PK   DCSG01782636: Added packet type to CreditsGet output
 *  09/11/24  MG   DCSG01785397: In H2G&G2H used num of ports/stations specific for the platform
 *  09/09/24  VPK  DCSG01751759: Modified cliCoreDumpPrintSwInfo to dump MptPfHostPortNum
 *  08/30/24  KD   DCSG01784652: SerDes info command has been updated to process
 *                               lanes based on supported chip lane count
 *  08/26/24  PK   DCSG01779030: Removed the comma at the end of port list output
 *                               for pcieportprop host command
 *  08/26/24  MG   DCSG01784311: Updated coredump output for index in traps section
 *  08/21/24  MG   DCSG01776008: FW stops reading traps section if
 *                               the coredump does not support G2H and H2G
 *  08/18/24  KD   DCSG01721782: SerDes info command has been updated to include
 *                               additional required parameters
 *  08/16/24  PK   DCSG01775700: Changed EntriesCount to Number of entries and Synth
 *                               EPs to Synth Host Port devices
 *  08/15/24  PK   DCSG01771619: Changed clock to show UTC time always
 *  08/14/24  KS   DCSG01760111: Add command for diagnostic port link down condition
 *  08/13/24  RW   DCSG01774113: Reordered tracemask output to match XML order
 *  08/12/24  MG   DCSG01758733: Updated InstanceId function to use SM API
 *  08/12/24  PK   DCSG01749545: Added CreditsGet CLI command
 *  08/08/24  MG   DCSG01743826: Updated coredump section for traps with H2G and G2H
 *  08/09/24  KS   DCSG01772382: Update error checking for cli date command new parameters
 *  08/09/24  SS   DCSG01757308: Add hardware info section to coredump to dump the
 *                               hardware registers
 *  08/08/24  MG   DCSG01743826: Updated coredump section for traps with H2G and G2H
 *  08/05/24  RS   DCSG01760131: Add coredump section for event buffer
 *  08/01/24  SYI  DCSG01770020: Revert DCSG01704664 coredump on error feature
 *  07/29/24  RW   DCSG01766813: Added input validation to sethealthcfg UpdateOpt
 *  07/26/24  HN   DCSG01767288: Addressed the issues raised by the Static Analysis tool
 *  07/24/24  RW   DCSG01761566: Corrected alignment of isrstat table header
 *  07/23/24  SYI  DCSG01763484: Add print for hot plug failure entry clear
 *  07/19/24  RW   DCSG01764248: Added subsys list to gethealthcfg help message.
 *  07/17/24  MG   DCSG01757552: Global for Event Notification host port is U16 now
 *  07/16/24  HN   DCSG01754855: Fixed the CLI messages to be more precise and meaningful
 *  07/16/24  HN   DCSG01754868: Added verification for error type for coredump on errors
 *  07/17/24  SB   DCSG01729168: Cli command for NP TLP round trip time monitor
 *  07/16/24  KS   DCSG01743932: Make cli command 'date' use smAPI internally. Add optional arguments.
 *  07/16/24  RW   DCSG01743734: Added cliSetHealthCfg and cliGetHealthCfg
 *  07/10/24  MG   DCSG01756521: Added function for querying switch InstanceId
 *  07/08/24  PK   DCSG01752330: Changed the print format of slot number to hex in PCIE PORT PROP
 *  06/24/24  HN   DCSG01704664: Added the functions to set and get the coredump on errors
 *  06/24/24  MG   DCSG01746562: Enhance the output for addtrap and addrtrapex cli commands
 *  06/24/24  PK   DCSG01745605: Added lane count to Switch Properties in coredump
 *  06/21/24  MG   DCSG01742812: Fix alignment for G2H and H2G cli output
 *  06/17/24  KS   DCSG01685394: Add print information for skipped Forced Ecc Test in POST
 *  06/18/24  PK   DCSG01735927: Align column headers of ISR PROFILING DETAILS with data
 *  06/13/24  GH   DCSG01728505: Modify help string of gCliCmdIsrPerf
 *  06/13/24  MG   DCSG01635973: Cli command for displaying H2G and G2H tables
 *  06/13/24  KS   DCSG01740014: Specify Power of Two arg should be hex in addrtrap help info
 *  06/13/24  MG   DCSG01676282: Input checking for AT CAM fields in P2P address trap
 *  06/11/24  KS   DCSG01733988: Add response for eccinfo clear command
 *  06/10/24  SS   DCSG01733941: Update high and low fields of 64bit values to
 *                               high32 and low32 as per latest SMAPI release
 *  06/07/24  HN   DCSG01730678: Fixed the print format in THREAD DETAILS in coredump
 *  06/07/24  AD   DCSG01729641: TCM registers are not applicable for A15 CPU
 *  06/05/24  MG   DCSG01727571: CSET DCSG01711759: Disable event notifications when switch is reset
 *  05/29/24  KS   DCSG01728652: Update decimal prints to unsigned int prints where necessary
 *  05/21/24  KS   DCSG01722726: Update help info for isrstat to reflect 64 bits
 *  05/13/24  SS   DCSG01705416: Add smapi module creation related changes
 *  05/16/24  SYI  DCSG01609958: Add CLI to display in memory or coredump hot plug failure entries
 *  05/14/24  RS   DCSG01708269: CSET DCSG01688860: Fix the serdes number display in coredump
 *  05/08/24  GH   DCSG01703904: Update following type change to UL64 of ISR  count
 *                               and total time in related structures
 *  05/06/24  KS   DCSG01695537: Reintroduce timer tests to POST result printing
 *  04/02/24  SS   DCSG01688051: Print fw family and OEM family in hexadecimal values
 *  03/25/24  KS   DCSG01585484: Clear event notifications during cli reset
 *  02/22/24  MG   DCSG01661690: CSET DCSG01635974: fixed gpiorundiag so it does not hang
 *  02/23/24  SYI  DCSG01661695: CSET DCSG01638978: Add CLI display for ID Trap
 *                               Secondary Table Refcount
 *  02/12/24  KB   DCSG01599723: Add debug CLI command to test PCIe
 *                               capability access via SMAPI
 *  01/10/24  MG   DCSG01607821: Add support for gCliCmdSetEventNotification command
 *  01/15/24  SS   DCSG01638358: Print success/failure messages on clearlog command
 *  01/05/24  GH   DCSG01632979: Add missing cmd in "history" cmd description;
 *                               additional minor changes for improved CLI "help" string
 *  01/05/24  SYI  DCSG01621168: Handle new oemTraceModifyTimeStamp return status
 *  12/20/23  MG   DCSG01623916: Updated coredump output for flag in SW_PROP: vDSP mapping
 *  12/15/23  GH   DCSG01611385: Add cliCmdHistory, support for "history" command
 *  11/03/23  MG   DCSG01572600: Add CLI support for idtrap
 *  11/03/23  SS   DCSG01588939: CSET of DCSG01581634: Fix typo in SPDM info while
 *                               displaying coredump
 *  09/27/23  KB   DCSG01580475: Add SlotCap, SlotCtrlStat regs and TLP FIFO to
 *                               coredump
 *  10/05/23  KB   DCSG01524532: CSET DCSG01511488: Maintain compatibility for
 *                               MPT register dump in coredump w.r.to different
 *                               FW versions
 *  10/05/23  AH   DCSG01537244: CSET of DCSG01528854: Modify coredump to display host
 *                               BDF correctly
 *  09/08/23  SYI  DCSG01557206: Modify CLI Coredump Print PCIe Port Prop functions to use
 *                               HAL Coredump PCIe Port Prop structure
 *  08/09/23  SS   DCSG01533939: CSET of DCSG01515860: Update the log message when no
 *                               valid backplane connectors are found in coredump
 *  08/07/23  SYI  DCSG01541472: CSET DCSG01532070: Add CLI addrtrapex support
 *  06/01/23  KB   DCSG01494059: Add MPT section to coredump
 *  04/25/23  KB   DCSG01448765: Add sysDMA section to coredump
 *  04/24/23  SYI  DCSG01465652: Remove ShowRouteTblCmd
 *  04/05/23  RS   DCSG01465609: CSET DCSG01386278: Change the gDma print format
 *                               when only one is assigned.
 *  03/15/23  GH   DCSG01451013: Exclude Ethernet related error counters from coredump
 *  03/09/23  MS   DCSG01440808: Removed not-applicable SPDM flags from coredump
 *  03/01/23  SS   DCSG01412914: Add direct attach backplane support in coredump
 *  02/28/23  LT   DCSG01429841: CSET DCSG01391381: Add the invalid parameter check
 *                               before reading sscanf
 *  02/16/23  MS   DCSG01424736: Added SPDM coredump support
 *  02/15/23  GH   DCSG01373140: Remove code for Ethernet support
 *  02/08/23  JA   DCSG01419559: CSET DCSG01416230: Removed unsupported option and
 *                               fixed NULL pointer de-reference for 'reset' command
 *  12/14/22  RS   DCSG01368551: Fix coverity issue (1717265) on unchecked return value
 *  12/20/22  MS   DCSG01383629: Updated MinArgCount for trace command
 *  12/19/22  AH   DCSG01384301: Added newline characters for each slot data printed.
 *  12/13/22  SYI  DCSG01377538: Remove pointer print, correct variable names
 *  12/06/22  PT   DCSG01314154: Added changes for SMM tracemask handling.
 *                               Fixed NULL access in tracesev functionality.
 *  12/06/22  KB   DCSG01363617: API updates for security code refactoring
 *  11/28/22  KB   DCSG01352826: CSET DCSG01340662: Use mutex to prevent simultaneous
 *                               read and write of coredump from CLI
 *  11/21/22  AD   DCSG01360670: Display debug port configuration
 *  11/18/22  GS   DCSG01364363: Updated error handling in cliVpdShow ()
 *  11/07/22  GS   DCSG01353560: CSET of DCSG01308548: Display all trace mask values in capital letters in hex format
 *  11/02/22  SYI  DCSG01352580: Add debug CLI command addrtrap and choicedlut
 *  11/07/22  GS   DCSG01353560: CSET DCSG01308548: Display all trace mask values in
 *                               capital letters in hex format
 *  11/02/22  SYI  DCSG01352580: Add debug CLI command addrtrap and choicedlut
 *  10/26/22  GH   DCSG01319783: Add ARM exception type and decode DFSR/IFSR in coredump output
 *  10/13/22  RS   DCSG01337186: CSET DCSG01340798: Fix for Coverity issue (CID 1717267) on
 *                               uninitialized variable
 *  10/12/22  GH   DCSG01335517: CSET DCSG01327025: Use renamed PMG_EP_BAR_MAX_COUNT
 *  08/30/22  GS   DCSG01308548: Display all trace mask values in capital letters in hex format
 *  08/26/22  SS   DCSG01302701: Move Certificate provisioning to security library
 *  08/19/22  GH   DCSG01288861: Add 72-bit unique silicon ID to FW revision and coredump
 *  08/16/22  SAN  DCSG01269311: Report elapsed time to generate coredump
 *  08/15/22  SYI  DCSG01288023: Modify valid bits and add port field in displaytraps command
 *  08/10/22  PN   DCSG01275269: Fix coverity issue: initialized istwiAddress.Addr2.Byte
 *  07/25/22  SAN  DCSG01272211: Fix coredump wrap issue & additional output cleanup
 *  07/22/22  AH   DCSG01192845: Add CLI commands to display the SPDM security info
 *                               and slot status
 *  07/12/22  RS   DCSG01259946: Change PCIe manager type to a descriptive text and moved the
 *                               Switch properties to Firware Revision section
 *  07/15/22  SAN  DCSG01258843: Coredump output cleanup in stack & host port sections
 *  07/08/22  GS   DCSG01258970: Fixed the misalignment in the Print the device state
 *  06/16/22  RS   DCSG01219996: Display specific details when backplane not supported and
 *                               added user friendly values for other fields
 *  05/24/22  AD   DCSG01216889: Add restrictions to CLI read/write commands
 *  05/27/22  SAN  DCSG01227251: Revise 'tracemask' command display & fix lane
 *                               count not shown in coredump display
 *  05/26/22  AD   DCSG01224515: Fixed the showsecinfo display
 *  05/24/22  SYI  DCSG01215710: CSET DCSG01148419: Update display message for showroutetbl
 *  05/19/22  SYI  DCSG01186446: Remove smart mode check for cliErrorCounters
 *  05/09/22  AD   DCSG01020828: Display secure boot info
 *  05/09/22  LT   DCSG01182133: Use Hex value as the input parameter for cliVtmon
 *  05/04/22  SS   DCSG01191891: Add cli command to show the minimum host diag buffer size
 *                               required to get the trace
 *  05/05/22  AD   DCSG01136178: Incorporated the Secure Boot API name change
 *  05/02/22  GH   DCSG01200126: Display FW secure mode along with switch operation mode in cli
 *  04/14/22  GH   DCSG01183211: Coredump no longer generates registers for disabled stations
 *  04/13/22  GH   DCSG01186265: showdluttbl no longer generates registers for disabled stations;
                                 also blocked in BSW mode
 *  04/12/22  GH   DCSG01187107: Block CLI showroutetbl for fabric route tables in BSW mode
 *  04/08/22  PS   DCSG01183210: Update cliErrorCounters for base switch mode
 *  04/07/22  GH   DCSG01180321: Block CLI cmd displaytraps in BSW mode as not supported
 *  03/31/22  ASV  DCSG01135086: (CSET) Added a change to return informative error description
 *                               when FW CLI command vpdshow reads from blank NV chip
 *  03/31/22  AD   DCSG01175709: Fix trace function in cliAddTrace
 *  03/30/22  LT   DCSG01020820: Modify API haliValidateFirmwareRegion() to support firmware header
 *                               saved at OCM or flash region
 *  03/23/22  GH   DCSG01113178: (CSET) Update thread info formatting in coredump display
 *  03/18/22  RS   DCSG01160957: Capture CPU Extended registers
 *  03/11/22  PS   DCSG01157629: Fix memory pool section display in memstat
 *  03/08/22  RS   DCSG01156506: Coverity fixes.
 *  03/08/22  SYI  DCSG01153346: Fix incorrect offset used in cliShowDlutTbl
 *  03/03/22  DC   DCSG91137457: Modify tracemask and showtrace to support SPI lib trace
 *  03/03/22  SS   DCSG01139997: Add CLI functions to read task scheduler
 *                               section from coredump
 *  03/04/22  AKH  DCSG01151044: Fix rev command to use correct Active FW version
 *  03/03/22  KD   DCSG01150928: Include PLDM cmd RWBuffer status in OOB coredump
 *  02/28/22  PN   DCSG01126545: Update cliResetSwitch() to use watchdog system
 *                               reset type.  Watchdog CPU reset type is no longer supported.
 *  02/25/22  KD   DCSG01101850: Enhance coredump to include OOB debug information and
 *                               OOB tracemask handling
 *  02/22/22  DC   DCSG91141529: CSET DCSG01030827: Add code to support thread-stack coredump
 *  02/17/22  KB   DCSG01131357: Fixed reuse of variable without using the old value
 *  02/14/22  SAN  DCSG01113139: Convert "\r\n" -> " \n" on Cosim in trace display
 *  02/21/22  AD   DCSG01136176: Modified the usage of get secure mode API
 *  02/10/22  SYI  DCSG01113340: CSET DCSG00969149: Added DLUT register dump to
 *                               coredump and CLI. Added fabric route table dump to CLI
 *  02/09/22  SYI  DCSG01113402: CSET DCSG01071375: Coredump incorrectly shows
 *                               fabric mapped ports with local host port
 *  02/09/22  SYI  DCSG01113401: CSET DCSG01037648: Correct remote host port
 *                               & host BDF reported in PCIE ENDPOINT details
 *  02/08/22  AKH  DCSG01122126: Fix rev command to populate correct FW version
 *  02/07/22  PS   DCSG01113351: CSET DCSG00972296: Added formatting to
 *                               SECTOR_MAP_ENTRY
 *  02/02/22  GH   DCSG01113346: (CSET) Add CLI command to display trap registers
 *  02/02/22  LT   DCSG01113399: CSET DCSG01016304: sgpioinfo CLI should have proper bracket
 *                               to wrap the command parameter like 'led' and 'sgpio'
 *  01/21/22  VP   DCSG01122035: Update CLI cmds for argument validation
 *  01/19/22  JA   DCSG01119157: Modified read handler function of EP prop and PCIe
 *                               debug register section to take switchMode as argument
 *  01/18/22  SS   DCSG01119492: Add checks for Error counter commands.
 *                               This includes the following,
 *                               CSET of DCSG00369267: Correct print for invalid
 *                               port number param in errcounters command
 *  01/17/22  JA   DCSG01116781: Enhanced CLI display for FlashTblInfo and
 *                               Memory Pool information
 *  01/06/22  AKH  DCSG01111304: (CSET of DCSG00245651 & DCSG00985136): Add Endpoint
 *                                properties section and PCIe Debug registers in Coredump.
 *  01/04/22  SS   DCSG01101851: Add backplane info section in coredump
 *  01/04/22  JA   DCSG01101852: Add CLI function to read Error counters and
 *                               Serdes info section from coredump
 *  12/14/21  CA   DCSG01082571: Updated Secure mode print in fw rev section.
 *  10/22/21  PS   DCSG01064478: Update Product and Switch details in Rev
 *                               and Coredump command
 *  10/25/21  LT   DCSG01048092: Use the correct alignment to display header of
 *                               byte pool info
 *  10/18/21  CA   DCSG01049401: Added SecureMode status to the  Fw Rev print.
 *  09/06/21  SS   DCSG01001707: Add GDMA error counter support for Atlas2
 *  08/30/21  PS   DCSG01016958: Fix formatting issues and interrupt source count
 *                               in coreDump command
 *  08/27/21  VP   DCSG01010640: Display chip secure mode in "rev" CLI output
 *  08/18/21  SS   DCSG00922715: Fix formatting issue when port error counter
 *                               read fails
 *  07/19/21  LT   DCSG00996404: Add one row to explain each column meaning for
                                 "vtmon sensorDisplay" CLI
 *  07/07/21  JY   DCSG00986558: Display Shared Peripheral Interrupt only for IRQ performance tracking
 *  07/02/21  LT   DCSG00989162: Remove optional parentheses for the CLI command
                                 "trace <Number(H)>"
 *  06/08/21  LT   DCSG00951063: Expose VTMON CLI to support VTMON feature
 *  05/28/21  VP   DCSG00966203: Update due to PMG_SW_MODE_BASE_WITH_FW ->
 *                               PMG_SW_MODE_BASE rename
 *  04/19/21  SAN  DCSG00951127: CSET DCSG00305997: Support SPI version now in coredump
 *  04/19/21  VP   DCSG00949214: Display compiler info from platformVer.h
 *  04/16/21  KB   DCSG00949236: Corrected error code for invalid param
 *  03/23/21  KB   DCSG00930006: Atlas2- replace PMG_SW_MODE_BASE macro with
 *                               PMG_SW_MODE_BASE_WITH_FW for clarity
 *  02/25/21  PS   DCSG00673834: Update SPI access CLI commands for Atlas2
 *  02/09/21  SR   DCSG00637990: Modify bond option string for 3 stn COSIM setup
 *  12/18/20  PS   DCSG00420140: Update cliPrintPostInfo command
 *  11/12/20  HS   DCSG00340971: Add gpiorundiag CLI command
 *  11/12/20  VP   DCSG00324014: Removed GHS compiler specific definitions
 *  09/01/20  AKH  DCSG00318897: Update Bond Option strings per Atlas2 spec
 *  07/21/20  SAN  DCSG00299473: Display FW version for RAM images
 *  06/29/20  SAN  DCSG00266540: CSET of DCSG00245646 to add PCIe prop to coredump
 *  06/22/20  VP   DCSG00243009: Enhance 'log' CLI to handle invalid inputs
 *  05/22/20  JY   DCSG00218477: Removed comma at the end of LED OUTPUT
 *  05/12/20  PS   DCSG00217195: Update Mfg Rev command name
 *  05/06/20  JY   DCSG00187187: Add gpiosetting CLI command to debug builds
 *  04/25/20  JA   DCSG00118336: Enhanced rdcfg and flashtblinfo, regerase command for UDR
 *  03/17/20  MS   DCSG00105376: Updated "Start Sector" column alignment
 *  03/11/20  JY   PEXSW-1627: Fix coverity 13898(Logically dead code)
 *  03/11/20  ASV  DCSG00075276: FW CLI is populating incomplete information for "Station RAM Error Counters"
 *  03/04/20  KD   DCSG00085896: Firmware revision command help message modify
 *  03/04/20  JA   DCSG00077965: Change 'Nvsram' keyword to 'SPI Device'
 *  02/27/20  SAN  PEXSW-1616: Remove disabled ports from serdes/PHY display
 *  01/16/20  HS   PEXSW-1588: Enhance tracesev CLI command error checking
 *  01/14/20  PS   PEXSW-1583: Update the display message for SPI devices
 *  01/06/20  KF   PEXSW-1453: Enhance rdcfg command & help
 *  12/26/19  KF   PEXSW-1571: macconfig: Display only MAC
 *  12/19/19  PS   PEXSW-1551: To check if SPI device chip select
 *                             is initialized
 *  12/16/19  KF   PEXSW-1556: Widen Errcounters Port # column
 *  12/2/19   PS   PEXSW-1534: Update the valid column in flashtblinfo
 *                             command to content
 *  12/2/19   PS   PEXSW-1528: Fix formatting issues with SPI device
 *                             and sgpioinfo led CLI commands
 *  11/26/19  KF   PEXSW-1526: Widen coredump Thread 'name' column
 *  11/22/19  KF   PEXSW-1524: Correct Vpdshow / Write help & error checking
 *  11/22/19  PS   PEXSW-1520: Update the help command description
 *                             for SPI access commands
 *  11/19/19  PS   PEXSW-1370: Add CLI commands to access SPI devices
 *  11/19/19  SAN  PEXSW-1516: Cleanup version display
 *  11/05/19  SAN  PEXSW-1488: Fix formatting issues with flash table info
 *  10/17/19  HS   PEXSW-1470: Minor format change to thread info display
 *  09/18/19  KF   PEXSW-1424: add macconfig cmd
 *  09/09/19  KF   PEXSW-1404: DCSG00023962 if Log disabled, do not error
 *  08/21/19  SAN  PEXSW-1382: Fix serdes info to display all valid ports
 *  08/01/19  SAN  PEXSW-1362: Use new TIME() conversion macro
 *  08/01/19  SAN  PEXSW-1348: Handle single char invalid length param to mrXX
 *  06/26/19  PU   PEXSW-538: Add cliVpdShow and cliVpdWrite Commands
 *  07/23/19  SAN  PEXSW-1330: Handle invalid length param to mrXX commands
 *  07/22/19  KF   PEXSW-1328: SCGCQ02177411 "serdesinfo" crashes for PEX88064
 *  07/11/19  PS   PEXSW-1310: Remove expander text in date & help CLI commands
 *  05/22/19  PS   PEXSW-1167: Port Changes from CQ ID SCGCQ01731293
 *                             Fix the userInput check to EOF instead of HAL_EOF
 *                             in cliMemstatThreadFunc
 *  05/21/19  VP   PEXSW-1170: Update 'tracemask' for addition of BPL module
 *  04/24/19  PRV  PEXSW-1112: Fix CID22319 Unchecked return value
 *  04/23/19  HS   PEXSW-1026: Allow TCP/IP CLI commands if Ethernet is
 *                             enabled in SBR.
 *  03/22/19  KF   PEXSW-1013: Add 'eFuse find' cmd
 *  02/25/19  PU   PEXSW-938: Add support to display B0 Chip Revision
 *  01/31/19  PU   PEXSW-906: Initialize local variables to avoid compiler warning
 *  01/31/19  PRV  PEXSW-783: Fix in clieccinfo address other warnings on
 *                            errorcounter handler
 *  01/22/19  PRV  PEXSW-840: Change to use bitOrderSelect as 8-bit field
 *  01/16/19  SAN  PEXSW-844: Incorporate updated PMG_PORT_MASK_xx macros
 *  01/12/19  KF   PEXSW-782: modify xxRevision display for CLI signon usage
 *  01/15/19  VP   PEXSW-603: Add newlines to cleanup sgpio display output
 *  01/04/19  PRV  PEXSW-216: Update cliFwRevisionInfo to report spi lib version
 *  12/12/18  KF   PEXSW-132: Add clieFuseAccess
 *  11/23/18  SP   PEXSW-601: Changes for single-ended ADC measurements
 *  09/17/18  KF   PEXSW-398: Enhance CLI WatchDog Timer Commands
 *  08/10/18  SP   PEXSW-118: Changes to ADC read output display
 *  06/19/18  AJ   PEXSW-215: Removed reg/unreg options from tracecap help.
 *  06/14/18  AJ   PEXSW-230: CLI format cleanup.
 *  05/29/18  HR   PEXSW-189: Fix help for eccinfo.
 *  03/13/18  JM   SCGCQ01629064: Fix merging error from SCGCQ01629064.
 *  02/16/18  JM   SCGCQ01576886: Implemented cliEccInfo.
 *  03/05/18  BP   SCGCQ01581489: Updated log entry qualifier.
 *  01/22/18  BP   SCGCQ01040965: Implemented cliPrintHwRevision.
 *  11/02/17  SS   SCGCQ01049487: Added support for error counters
 *  12/06/17  JM   SCGCQ01506654: Fixed thread command so at completion the
 *                                CLI prompt displays in column 0.
 *  11/15/17  BP   SCGCQ01233830: Added cliSerdesInfo().
 *  08/10/17  JM   SCGCQ01385689: Update gpiopin CLI command for hardware changes
 *  07/24/17  JM   SCGCQ01204606: Support new ADC hardware. Changed ADC Cli
 *                                command from adcread to adc. And have new ADC cmd syntax.
 *  07/19/17  SS   SCGCQ01351764: Updated coredump function with newly added
 *                                bond option field
 *  06/21/17  DJG  SCGCQ01380016: Restored reset command support.
 *  05/24/17  KAM  SCGCQ01351753: Removed call to haliRegsAccessGetBondOption()
 *                                from the coredump display code.
 *  05/10/17  DJG  SCGCQ01332193: Restored cli tcp/ip command support.
 *  04/13/17  JM   SCGCQ01204599: Use Sgpio Initiator naming instead of Sgpio
 *                                Port because Sgpio BitOrderSelect uses port naming and
 *                                don't want the two to get confused.
 *  04/12/17  BP   SCGCQ01318556: Updated fwTraceGetString() call.
 *  03/29/17  SS   SCGCQ01232362: Atlas bond option support added
 *  12/05/16  SAN  SCGCQ01051222: Rewrite MemDump() for cleaner output
 *  11/07/16  BP   SCGCQ01205045: Added mode display to active image report.
 *  09/28/16  BP   SCGCQ01041005: Moved cliValidateChainedImages() to
 *                                haliValidateFirmwareRegion().
 *  09/01/16  BH   SCGCQ01040954: Enhanced cliDisplayFlashTableInfo for
 *                                validity checking of chained FW images, SBR, bootloader,
 *                                and flash table.
 *  05/18/16  SS   SCGCQ01040991: Updated FW rev dump for Dragon.
 *  05/11/16  BP   SCGCQ01040143: Removed mfgConfigGetPage().
 *  04/19/16  BP   SCGCQ01051249: Cleaned up Doxygen tags.
 *  03/31/16  BP   SCGCQ01046333: Renamed SSPT include to SCSI.
 *  03/28/16  BP   SCGCQ01046330: Removed #include cliSas.h
 *  02/04/16  KAM  SCGCQ01024657: Updated flashtblinfo to account for the new
 *                                default flash table.  Utilized new hali API for getting
 *                                the flash base address.
 *  12/21/15  JM   SCGCQ00998563: Enhance sgxinfo to support 4 SGPIO ports.
 *  11/12/15  JM   SCGCQ00947103: Fix sgpioinfo CLI command which was not
 *                                displaying bit order select and RX data info for all devices
 *  11/06/15  KAM  SCGCQ00947150: Enable coredump and minor cleanup.
 *  11/05/15  KAM  SCGCQ00945717: Enable additional CLI commands.
 *  10/23/15  KAM  SCGCQ00938813: Add PMG tracing support.
 *  09/02/15  SS   Updated for the Dragon apAdc hardware (SCGCQ00920009).
 *  09/30/15  BP   SCGCQ00926666: Updated cliDisplayFlashTableInfo() to use
 *                                new haliFlashGetEraseBlockTable() definition
 *  08/27/15  JTC  SCGCQ00907727: Remove causes of compiler warnings
 *  08/25/15  JM   CGCQ00903035: Add support for 4 SGPIO masters
 *  08/17/15  BP   SCGCQ00903158: Updated GPIO constant HALI_GPIO_MAX
 *  07/24/15  JTC  SCGCQ00894240: Added code for GPIO pin CLI commands
 *  02/24/15  KAM  Initial version for Tiger based on Cub
 *
 *
 * Description
 * ------------
 *  This file defines Platform related CLI commands and functions
 *
 *-----------------------------------------------------------------------------
 */

#include <time.h>
#include "haliApi.h"
#include "fileStructure.h"
#include "cliCore.h"
#include "fwInit.h"
#include "cliCommon.h"
#include "cliPlatform.h"
#include "fwTraceDebug.h"
#include "oemPlatform.h"
#include "platformVer.h"
#include "scsiCmdHandler.h"
#include "pmgApi.h"
#include "readWriteBuffer.h"
#include "backplaneApi.h"
#include "seciApi.h"
#include "smApiExt.h"
#include "smApiDefs.h"
#include "oobShimApi.h"

/* Local Macro definitions */
/** Size of block to read from trace buffer.  Must be an even number of
 *  DWORDs and it allocated on the stack, so it is size sensitive.
 */
#define CLI_SHOW_TRACE_BLOCK_SIZE       (64)

/** Max size of a single entry.  Must be an even number of DWORDs. */
#define CLI_SHOW_TRACE_MAX_ENTRY_SIZE   (20)

/** Default number of entries to print if head or tail is specified. */
#define CLI_SHOW_TRACE_DEFAULT_PRINT_LIMIT  (50)

/** Max size of a tracemask token */
#define CLI_TRACEMASK_MAX_TKN 30

/** Size of stack buffer for DLUT reg (IN DWORDS) */
#define CLI_DLUT_BUFFER_SIZE (64)

#define TEST_INTERNAL_RAM_TEST_STATUS_BITS      0xF
#define TEST_FORCED_ECC_ERROR_TEST_STATUS_BITS  0xF0

/* Definition for registering broadcast reserve 3 and broadcast reserve 4 */
#define CLI_REGISTERED_BROADCAST_TYPES (HALI_BROADCAST_TYPE_RESERVED_3 | \
                                        HALI_BROADCAST_TYPE_RESERVED_4)
/* Flash Table Header */
#define CLI_FLASHTBLINFO_HEADER_1     "                                            START    SECTOR   SIZE"
#define CLI_FLASHTBLINFO_HEADER_2     " REGION ID    REGION TYPE      OFFSET       SECTOR   COUNT    (KB)   CONTENT"
#define FLASH_REGION_PARAMETERS_ENTRY "    %2d        %-14s   0x%06x       %3d      %3d   %5d   %s"

/* SGPIO and LED Table Headers */
#define CLI_SGPIO_LED_OEMPAT_HEADER_1    "PATTERN     BIT PATTERN     LENGTH      RATE        LED OUTPUT"
#define CLI_SGPIO_LED_OEMPAT_HEADER_2    "NUMBER      (hex)           (bits)      (ms/bit)"

#define CLI_SGPIO_LED_EXT_INT_PAT_HEADER_1    "PORT        EXTRN_LED_BANK_1        EXTRN_LED_BANK_2        EXTRN_LED_BANK_3"
#define CLI_SGPIO_LED_EXT_INT_PAT_HEADER_2    "ID          PATTERN     INV         PATTERN     INV         PATTERN     INV"
#define CLI_SGPIO_LED_EXT_INT_PAT_HEADER_3    "            SELECT      Y/N         SELECT      Y/N         SELECT      Y/N"

#define CLI_SGPIO_BITORDER_SGPIORX_HEADER_1    "BITORDERSEL    PHY       SGPIO_RX"
#define CLI_SGPIO_BITORDER_SGPIORX_HEADER_2    "SGPIO_%d        ID        SGPIO_%d "

/* Sector Map Table Header */
#define CLI_SECTOR_MAP_TBL_HEADER     "    ERASE BLOCK REGION     SECTOR SIZE(KB)    ERASE BLK SECTOR COUNT"
#define SECTOR_MAP_ENTRY "           %3d                %7d            %10d"

/* Global for enabling event notifications */
extern SM_ENABLED_EVENTS_BITFIELD gEventNotificationBitfield;

/* Global for Event Notification host port to report the events to the designated host */
extern U16 gEventNotificationHostPort;

/* CLI memory read byte command */
const CLI_CMD_INFO gCliCmdMr8 = {
        "mr8",
        "    Memory read 8-bit       mr8  <Address(H)> [<CountToRead(D)>]\r\n"
        "                            NOTE: Values displayed in HEX format\r\n\n",
        1,
        2,
        cliReadMemory
    };

/* CLI memory read half word command */
const CLI_CMD_INFO gCliCmdMr16 = {
        "mr16",
        "    Memory read 16-bit      mr16 <Address(H)> [<CountToRead(D)>]\r\n"
        "                            NOTE: Values displayed in HEX format.\r\n"
        "                            Address must be aligned on 16-bit boundary\r\n\n",
        1,
        2,
        cliReadMemory
    };

/* CLI memory read word command */
const CLI_CMD_INFO gCliCmdMr32 = {
        "mr32",
        "    Memory read 32-bit      mr32 <Address(H)> [<CountToRead(D)>]\r\n"
        "                            NOTE: Values displayed in HEX format.\r\n"
        "                            Address must be aligned on 32-bit boundary\r\n\n",
        1,
        2,
        cliReadMemory
    };

/* CLI memory write byte command */
const CLI_CMD_INFO gCliCmdMw8 = {
        "mw8",
        "    Memory write 8-bit      mw8  <Address(H)> <WriteData(H)>\r\n\n",
        2,
        2,
        cliWriteMemory
    };

/* CLI memory write half word command */
const CLI_CMD_INFO gCliCmdMw16 = {
        "mw16",
        "    Memory write 16-bit     mw16 <Address(H)> <WriteData(H)>\r\n"
        "                            NOTE: Address must be aligned on 16-bit boundary\r\n\n",
        2,
        2,
        cliWriteMemory
    };

/* CLI memory write word command */
const CLI_CMD_INFO gCliCmdMw32 = {
        "mw32",
        "    Memory write 32-bit     mw32 <Address(H)> <WriteData(H)>\r\n"
        "                            NOTE: Address must be aligned on 32-bit boundary\r\n\n",
        2,
        2,
        cliWriteMemory
    };

/* CLI Thread information command */
const CLI_CMD_INFO gCliCmdThread = {
        "thread",
        "    Show thread info        thread\r\n\n",
        0,
        0,
        cliThreadInfo
    };

/* CLI VTMON read command */
const CLI_CMD_INFO gCliCmdVtmon = {
        "vtmon",
        "    Dump VTMON Sensor               vtmon  sensorDisplay\r\n"
        "    Read VTMON                      vtmon  read  <Hex value of APB register address of VTMON>\r\n"
        "    ALARM Config                    vtmon  alarmConfig <0: High Trip; 1: Low Trip> <Hex value of 11 bits Trip point>\r\n"
        "    IRQ Config                      vtmon  irqConfig <0: High Trip; 1: Low Trip> <Hex value of 11 bits Trip point>\r\n"
        "    Sensor Selection forIRQ/ALARM   vtmon  alarmIrqSel <Hex value of bitmask to select Voltage/Temperature sensor>\r\n\n",
        1,
        3,
        cliVtmon
    };

const CLI_CMD_INFO gCliCmdRdcfg = {
        "rdcfg",
        "    Read config pages       rdcfg <PageId(H)> [ <RegionType(H)> ]\r\n"
        "        RegionType: 0x40 = ANY DEFAULT; 0x30 = UNIT DATA; 0x20 = CONFIG; 0x10 = MFG; 0x00 = ANY\r\n\n",
        1,
        2,
        cliReadCfgPages
    };

const CLI_CMD_INFO gCliCmdRev = {
        "rev",
        "    Show firmware revision  rev\r\n\n",
        0,
        0,
        cliFwRevisionInfo
    };

const CLI_CMD_INFO gCliCmdShowMfg = {
        "showmfg",
        "    Show manufacturing      showmfg\r\n"
        "    revision\r\n\n",
        0,
        0,
        cliPrintMfgRevision
    };

const CLI_CMD_INFO gCliCmdPostStatus = {
        "showpost",
        "    Show POST info          showpost\r\n\n",
        0,
        0,
        cliPrintPostInfo
    };

const CLI_CMD_INFO gCliCmdReset = {
        "reset",
        "    Reset the switch        reset [watchdog] [test]\r\n"
        "                             - watchdog : Perform chip reset using the\r\n"
        "                                          watchdog hardware.\r\n"
        "                             - test : If timer enabled, let timer expire\r\n"
        "                                      to perform chip reset.\r\n\n",
        0,
        2,
        cliResetSwitch
    };

const CLI_CMD_INFO gCliCmdRreg = {
        "rreg",
        "    Read CPU register       rreg\r\n\n",
        0,
        0,
        cliReadReg
    };

const CLI_CMD_INFO gCliCmdRegerase = {
        "regerase",
        "    Flash region erase      regerase <RegionNumber(D)>\r\n\n",
        1,
        1,
        cliFlashRegionErase
    };

const CLI_CMD_INFO gCliCmdSgxInfo = {
        "sgxinfo",
        "    Get SGX device data     sgxinfo istwi|sgpio [<index(D)>] [<SGPIONum(D)>]\r\n\n",
        1,
        3,
        cliSgxInfo
    };

const CLI_CMD_INFO gCliCmdSgpioInfo = {
        "sgpioinfo",
        "    Display info for        sgpioinfo <led>|<sgpio 0|1|2|3>\r\n"
        "    LED banks and            - led : Displays led blink pattern for all banks\r\n"
        "    SGPIO devices            - sgpio : Displays config settings for SGPIO, bit\r\n"
        "                               order select & SGPIO RX data\r\n"
        "                                   - 0: Display data for SGPIO Initiator 0\r\n"
        "                                   - 1: Display data for SGPIO Initiator 1\r\n"
        "                                   - 2: Display data for SGPIO Initiator 2\r\n"
        "                                   - 3: Display data for SGPIO Initiator 3\r\n\n",
        1,
        2,
        cliSgpioInfo
    };

const CLI_CMD_INFO gCliCmdEccInfo = {
        "eccinfo",
        "    Display info for        eccinfo sec|geterrors|clear\r\n"
        "    ECC on OCM               - sec       : Displays single bit error count for each OCM slice\r\n"
        "                             - geterrors : Displays current OCM errors\r\n"
        "                             - clear     : Clears OCM errors\r\n\n",
        1,
        1,
        cliEccInfo
    };

const CLI_CMD_INFO gCliCmdFlashtblinfo = {
        "flashtblinfo",
        "    Show flash table info   flashtblinfo\r\n\n",
        0,
        0,
        cliDisplayFlashTableInfo
    };

/* CLI Log commands */
const CLI_CMD_INFO gCliCmdLog = {
        "log",
        "    Log a string            log <String(*)>\r\n"
        "                             - <String(*)> is any sequence of up to 40 ASCII characters\r\n"
        "                               surrounded by quotation marks.\r\n\n",
        1,
        CLI_MAX_NUM_OF_ARG,
        cliLogString
    };

const CLI_CMD_INFO gCliCmdClearlogs = {
        "clearlogs",
        "    Clear the logs          clearlogs\r\n\n",
        0,
        0,
        cliLogClear
    };

const CLI_CMD_INFO gCliCmdShowlogs = {
        "showlogs",
        "    Show the current logs   showlogs [hex|detail|default]\r\n\n",
        0,
        1,
        cliLogShow
    };

/* CLI Trace commands */
const CLI_CMD_INFO gCliCmdTrace = {
        "trace",
        "    Enter number in trace   trace <Number(H)>\r\n\n",
        1,
        1,
        cliAddTrace
    };

const CLI_CMD_INFO gCliCmdShowtrace = {
        "showtrace",
        "    Show the trace buffer   showtrace [head|tail [Number(D)]]\r\n"
        "                             - If head|tail is not specified, prints all entries\r\n"
        "                             - Number is the maximum number of entries to print\r\n"
        "                               from the specified end of the trace buffer\r\n"
        "                               (defaults to 50 if head|tail is specified)\r\n\n",
        0,
        2,
        cliShowTrace
    };

const CLI_CMD_INFO gCliCmdCleartrace = {
        "cleartrace",
        "    Clear the trace buffer  cleartrace\r\n\n",
        0,
        0,
        cliClearTrace
    };

const CLI_CMD_INFO gCliCmdTracesev = {
        "tracesev",
        "    Set or read the trace   tracesev [<Level(D)>]\r\n"
        "    buffer severity          - No argument displays the setting\r\n"
        "                             - Levels are:\r\n"
        "                               0(Debug), 1(Info), 2(Warning), 3(Error)\r\n\n",
        0,
        1,
        cliTraceSeverity
    };

const CLI_CMD_INFO gCliCmdSethealthcfg = {
        "sethealthcfg",
        "   Set a health config     sethealthcfg <SetOpt(D)> <UpdateOpt(D)> <Arg0(D)> [Arg1(H)]\r\n "
        "   page option             - SetOpt should be 0 or 1:\r\n"
        "                               -0: set trace severity.\r\n"
        "                               -1: set a trace mask.\r\n"
        "                           - UpdateOpt should be 1-3:\r\n"
        "                               -bit[0]: only runtime var will be updated.\r\n"
        "                               -bit[1]: only config page will be updated.\r\n"
        "                               -Both set: both runtime var and config page will be updated.\r\n"
        "                           - If setting trace sev, Arg0 is the new trace sev (0-3) to be set. No Arg1.\r\n"
        "                           - If setting trace mask, Arg0 is the subsystem (0-9), and Arg1 is the new mask\r\n\n",
        3,
        4,
        cliSetHealthCfg
};

const CLI_CMD_INFO gCliCmdGethealthcfg = {
        "gethealthcfg",
        "   Get a health config     gethealthcfg <GetOpt(D)> [Arg0(D)]\r\n "
        "    page option                - GetOpt should be 0 or 1:\r\n"
        "                                   -0: get trace severity. Arg0 is unused.\r\n"
        "                                   -1: get a trace mask. Arg0 is the subsystem to get mask of (0-9).\r\n"
        "                                   -Subystem list:\r\n"
        "                                       0: HALI\r\n"
        "                                       1: FWCORE\r\n"
        "                                       2: SES\r\n"
        "                                       3: PMG\r\n"
        "                                       4: OEM\r\n"
        "                                       5: BPL\r\n"
        "                                       6: OOB\r\n"
        "                                       7: SPI\r\n"
        "                                       8: SEC\r\n"
        "                                       9: SMM\r\n\n",
        1,
        2,
        cliGetHealthCfg
};

const CLI_CMD_INFO gCliCmdTracemask = {
        "tracemask",
        "    Set or read masks for   tracemask [<Subsystem> [<Mask(H)> [<Persist>]]]\r\n"
        "    the trace buffer\r\n"
        "                             - <Subsystem> takes the name of a firmware\r\n"
        "                               subsystem. For list of possible subsystems,\r\n"
        "                               run the tracemask command with no arguments\r\n"
        "                             - Replace \"Persist\" with \"y\" to retain across\r\n"
        "                               resets\r\n\n",
        0,
        3,
        cliTraceMask
    };

const CLI_CMD_INFO gCliCmdTracetimestamp = {
        "tracetimestamp",
        "    Set or read the trace   tracetimestamp [on|off]\r\n"
        "    timestamp flag\r\n\n",
        0,
        1,
        cliTraceTimestamp
    };

const CLI_CMD_INFO gCliCmdTracecapture = {
        "tracecap",
        "    Control the behavior    tracecap [wrap|nowrap|pause|resume]\r\n"
        "    of trace capture\r\n"
        "                            - wrap will configure circular trace buffer\r\n"
        "                            - nowrap causes tracing to stop when buffer full\r\n"
        "                            - pause stops tracing\r\n"
        "                            - resume starts tracing again unless buffer full\r\n\n",
        0,
        1,
        cliTraceCapture
    };

/* ISTWI Read command */
const CLI_CMD_INFO gCliCmdIicr = {
        "iicr",
        "    ISTWI Read              iicr <SlaveAddress(H)> <ChannelNumber(D)>\r\n"
        "                                 <NumBytesToRead(D)>\r\n"
        "                             - ChannelNumber is a valid i2c channel\r\n"
        "                             - NumBytesToRead must be 1 - 32 bytes\r\n\n",
        3,
        3,
        cliReadIstwiMemory
    };

/* ISTWI Write command */
const CLI_CMD_INFO gCliCmdIicw = {
        "iicw",
        "    ISTWI Write             iicw <SlaveAddress(H)> <ChannelNumber(D)>\r\n"
        "                                 <WriteData(H) ...>\r\n"
        "                             - ChannelNumber is a valid i2c channel\r\n"
        "                             - WriteData is a whitespace delimited list\r\n"
        "                               of 8 bit values\r\n\n",
        3,
        CLI_MAX_NUM_OF_ARG,
        cliWriteIstwiMemory
    };

/* ISTWRI WriteRead command */
const CLI_CMD_INFO gCliCmdIicwr = {
        "iicwr",
        "    ISTWRI WriteRead        iicwr <SlaveAddress(H)> <ChannelNumber(D)>\r\n"
        "                                  <NumBytesToRead(D)> <WriteData(H) ...>\r\n"
        "                             - ChannelNumber is a valid i2c channel\r\n"
        "                             - NumBytesToRead must be 1 - 32 bytes\r\n"
        "                             - WriteData is a whitespace delimited list\r\n"
        "                               of 8 bit values\r\n\n",
        4,
        CLI_MAX_NUM_OF_ARG,
        cliWriteReadIstwiMemory
    };

/* memstat CLI command */
const CLI_CMD_INFO gCliCmdMemstat = {
        "memstat",
        "    Show memory usage       memstat [<Handle1(*)> [<Handle2(*)>]...]\r\n"
        "    statistics                      [i=<RefreshInterval(ms)>]\r\n"
        "                             - A list of handles can be specified for monitoring\r\n"
        "                               Handles should be input exactly as they appear in\r\n"
        "                               the default memstat command output\r\n\n",
        0,
        CLI_MAX_NUM_OF_ARG,
        cliDisplayMemoryStatistics
    };

const CLI_CMD_INFO gCliCmdDate = {
        "date",
        "    Show/Set the current    date [ set <newdate(*)> [IssuerID, HoldTimeDuration] ]\r\n"
        "    date and time\r\n"
        "                             - no arguments, output UTC date/time\r\n"
        "                               and uptime\r\n"
        "                             - 'set <newdate(*)>' Set UTC date/time\r\n"
        "                               using format for <newdate> of YYYYMMDDHHMMSS\r\n"
        "                             - optional argument IssuerID <0=Other,1=Host,2=CLI,3=BMC>\r\n"
        "                             - optional argument HoldTimeDuration <0-172800000>, requires IssuerID\r\n"
        "                             - if two above optional args not specified, CLI and 0 are used\r\n",
        0,
        4,
        cliDate
    };

#ifdef IRQ_PERFORMANCE_TRACKING
const CLI_CMD_INFO gCliCmdIsrPerf = {
        "isrstat",
        "    ISR Profiling Data      isrstat [reset]\r\n"
        "                             - no arguments displays profile data\r\n"
        "                             - optional 'reset' argument resets all profile data\r\n"
        "                            NOTE: If Count reaches the max value of\r\n"
        "                                  0xFFFF'FFFF'FFFF'FFFF, the Count will be displayed\r\n"
        "                                  as -1 and Avg Time will indicate 'overflow'.  If the\r\n"
        "                                  accumulated total time reaches the max value of\r\n"
        "                                  0xFFFF'FFFF'FFFF'FFFF then the Avg Time will\r\n"
        "                                  indicate 'overflow' as well.\r\n\n",
        0,
        1,
        cliIsrPerfCmdHandler
    };
#endif /* IRQ_PERFORMANCE_TRACKING */

const CLI_CMD_INFO gCliCmdCoreDump = {
        "coredump",
        "    Display coredumps       coredump [generate]\r\n"
        "                             - With no arguments check for a valid coredump\r\n"
        "                               and if found print decoded contents\r\n"
        "                             - If 'generate' is specified then generate a\r\n"
        "                               coredump and save it.\r\n"
        "                               NOTE: Any existing coredump will be overwritten.\r\n\n",
        0,
        1,
        cliCoreDump
    };

const CLI_CMD_INFO gCliCmdGetGpioPin = {
        "getgpiopin",
        "    Display GPIO pin config  getgpiopin [<GPIO#(D)>]\r\n"
        "                             - With no arguments, dump the pin configuration for\r\n"
        "                               all pins.\r\n"
        "                             - With the 'GPIO' argument, dump pin configuration\r\n"
        "                               for the specified pin.\r\n",
        0,
        1,
        cliGetGpioPin
    };

const CLI_CMD_INFO gCliCmdSetGpioPin = {
        "setgpiopin",
        "    Change GPIO pin config   setgpiopin <mux|portmap|drive|term|pull>\r\n"
        "                                         <GPIO#(D)> <value(D)>\r\n"
        "                             - set a setting for a pin specified in GPIO field.\r\n"
        "                                 <value> options:\r\n"
        "                                 - portmap: pcieport to get misc signals\r\n"
        "                                 - drive: 0 - 105 Ohm, 1 - 55 Ohm,\r\n"
        "                                          2 - 38 Ohm,  3 - 30 Ohm\r\n"
        "                                 - mux: See product documentation\r\n"
        "                                 - term: 0 - Disabled, 1 - Enabled\r\n"
        "                                 - pull: 0 - Pulled down, 1 - Pulled up\r\n\n",
        3,
        3,
        cliSetGpioPin
    };

const CLI_CMD_INFO gCliCmdGpioSetting = {
        "gpiosetting",
        "    GPIO setting            gpiosetting [get <GPIO#(D)> |\r\n"
        "                                         set <GPIO#(D)> <value(D)>]\r\n"
        "                             - With no arguments, dump the gpio setting\r\n"
        "                               for all gpios\r\n"
        "                             - With the 'get' argument, dump specified gpio\r\n"
        "                               setting\r\n"
        "                             - With the 'set' argument, set specified gpio\r\n"
        "                               setting\r\n\n",
        0,
        3,
        cliGpioSetting
    };

const CLI_CMD_INFO gCliCmdGpioRunDiag = {
        "gpiorundiag",
        "    GPIO Run Diagnostics    gpiorundiag <value(D)>\r\n"
        "                             - With the '0' value, gpio input test\r\n"
        "                             - With the '1' value, gpio output test\r\n",
        1,
        1,
        cliGpioRunDiag
    };

const CLI_CMD_INFO gCliCmdSerdesInfo = {
        "serdesinfo",
        "    PSW Status              serdesinfo [<PhyId1(D)> [<PhyId2(D)>...]]\r\n"
        "                             - Retrieves status/debug information related to\r\n"
        "                               the PCIe Serdes Wrapper (PSW)\r\n"
        "                             - If the specified Phy IDs are part of enabled\r\n"
        "                               ports, all Phy IDs of those ports are displayed\r\n"
        "                             - If no Phy IDs are specified, all are displayed\r\n\n",
        0,
        CLI_MAX_NUM_OF_ARG,
        cliSerdesInfo
    };

const CLI_CMD_INFO gCliCmdErrCntrs = {
        "errcounters",
        "    Display/reset error     errcounters [display | reset [port <port#> |\r\n"
        "    counters                             serdes | ram]]\r\n"
        "                             - No arguments will display all the error\r\n"
        "                               counters except RAM soft error counters\r\n"
        "                             - 'display' and reset' subcommands displays and\r\n"
        "                                resets the specified error\r\n"
        "                                counters respectively\r\n"
        "                                 - port: All the port related error counters\r\n"
        "                                   will be displayed/reset for port number\r\n"
        "                                   specified. If port number is not specified,\r\n"
        "                                   error counters for all ports will be\r\n"
        "                                   displayed/reset\r\n"
        "                                 - serdes: serdes error counters will be\r\n"
        "                                   displayed/reset\r\n"
        "                                 - ram: ram soft errors will be\r\n"
        "                                   displayed/reset\r\n\n",
        0,
        3,
        cliErrorCounters
    };

const CLI_CMD_INFO gCliCmdVpdShow = {
        "vpdshow",
        "    Show VPD Data           vpdshow <NumBytesToRead(D)> <offset(H)>\r\n"
        "                                 - NumBytesToRead in Decimal\r\n"
        "                                 - offset in Hex\r\n\n",
        2,
        2,
        cliVpdShow
    };

const CLI_CMD_INFO gCliCmdVpdWrite = {
        "vpdwrite",
        "    Write VPD Data          vpdwrite <NumBytesToWrite(D)> <offset(H)> [<pattern(H)>]\r\n"
        "                                 - NumBytesToWrite in Decimal\r\n"
        "                                 - offset in Hex\r\n"
        "                                 - Pattern Definitions\r\n"
        "                                   No pattern specified defaults to Sequential values.\r\n"
        "                                   Specify 8 bit pattern in hex to be repeated.\r\n\n",
        2,
        3,
        cliVpdWrite
    };

const CLI_CMD_INFO gCliCmdSpiDeviceWrite = {
        "SpiDeviceWrite",
        "    Write 4 bytes of Data   SpiDeviceWrite <SpiCoreNum(D)> <ChipSelect(D)> <offset(H)> <data(H)>\r\n"
        "    to SPI Device              - Spi Core Number in Decimal\r\n"
        "                               - ChipSelect Number in Decimal\r\n"
        "                               - offset in Hex\r\n"
        "                               - Data to be written in Hex\r\n\n",
        4,
        4,
        cliSpiDeviceWrite
    };

const CLI_CMD_INFO gCliCmdSpiDeviceRead = {
        "SpiDeviceRead",
        "    Read Data from          SpiDeviceRead <SpiCoreNum(D)> <ChipSelect(D)> <offset(H)> <NumBytesToRead(H)>\r\n"
        "    SPI Device                 - Spi Core Number in Decimal\r\n"
        "                               - ChipSelect Number in Decimal\r\n"
        "                               - offset in Hex\r\n"
        "                               - NumBytesToRead in Hex\r\n\n",
        4,
        4,
        cliSpiDeviceRead
    };

const CLI_CMD_INFO gCliCmdSpiDeviceErase = {
        "SpiDeviceErase",
        "    Erase SPI Device        SpiDeviceErase <SpiCoreNum(D)> <ChipSelect(D)> <offset(H)> <NumBytesToErase(H)>\r\n"
        "                               - Spi Core Number in Decimal\r\n"
        "                               - ChipSelect Number in Decimal\r\n"
        "                               - offset in Hex\r\n"
        "                               - NumBytesToErase in Hex\r\n\n",
        4,
        4,
        cliSpiDeviceErase
    };

const CLI_CMD_INFO gCliCmdShowDlutTbl = {
        "showdluttbl",
        "    Show DLUT Table         showdluttbl [<Station#(D)>]\r\n"
        "                               - Station Number in Decimal\r\n"
        "                               - If no station is specified, DLUT table\r\n"
        "                                 of all stations are displayed.\r\n\n",
        0,
        1,
        cliShowDlutTbl
    };

const CLI_CMD_INFO gCliCmdAddrTrap =  {
        "addrtrap",
        "    Query Station Address Traps    addrtrap query <Station> <AddrTrapIdx(H)>\r\n"
        "                                                   Valid Station (0~8)\r\n"
        "    Add Address Traps              addrtrap add <HostAddr(H)> <GblAddr(H)> <PowOfTwoTrapSize(H)>\r\n"
        "                                                <DestGblBus(H)> <DestDomain(H)> <Flags(H)> <TargetPort(H)>\r\n"
        "                                                Flags: bit[0] AutoDelet = True, traps created will be auto-deleted by FW\r\n"
        "                                                when EP is reset or removed. User is responsible to re-create\r\n"
        "                                                traps after EP is restored\r\n"
        "    Delete Address Traps           addrtrap delete <Station> <AddrTrapIdx(H)>\r\n\n",
        3,
        8,
        cliAddrTrap
    };

const CLI_CMD_INFO gCliCmdIdTrap =  {
        "idtrap",
        "    Query Station Id Traps  idtrap query <Station> <IdTrapIdx(H)>\r\n"
        "                                                   Valid Station (0~8)\r\n",
        3,
        3,
        cliIdTrap
    };

const CLI_CMD_INFO gCliCmdAddrTrapEx =  {
        "addrtrapex",
        "    Query Station Address Traps    addrtrapex query <Station> <Flag> <AddrTrapIdx(H)>\r\n"
        "                                                     Valid Station (0~8)\r\n"
        "    Add Address Traps              addrtrapex add <HostAddr(H)> <GblAddr(H)> <PowOfTwoTrapSize(H)>\r\n"
        "                                                <DestGblBus(H)> <DestDomain(H)> <Flags(H)> <TargetPort(H)>\r\n"
        "                                                <ReqId(H)> <ReqIdMask(H)>\r\n"
        "                                                Flags: bit[0] AutoDelet = True, traps created will be auto-deleted by FW\r\n"
        "                                                when EP is reset or removed. User is responsible to re-create\r\n"
        "                                                traps after EP is restored\r\n\n",
        4,
        10,
        cliAddrTrapEx
    };

const CLI_CMD_INFO gCliPortPcieCapAccess =  {
        "getpciecap",
        "    Get DS port pcie capability access    getpciecap <PortNum(D)> <IsWrite> <IsExtendedCap>\r\n"
        "                                                     <PcieCapId(H)> <ByteEnable(H)> <Offset(H)>\r\n"
        "                                                     <WriteData(H)>\r\n",
        7,
        7,
        cliGetPortPcieCapAccess
    };

const CLI_CMD_INFO gCliCmdChoiceDlut =  {
        "choicedlut",
        "    Query Station Choice/DLUT      choicedlut query <Station>\r\n"
        "    Modify Station Choice Reg      choicedlut choice <Station> <ChoiceIndex> <FabricPort>\r\n"
        "                                   Valid Station (0~8), ChoiceIndex (0~11), FabricPort (0~143)\r\n"
        "    Modify Station Dlut Reg        choicedlut dlut <Station> <DomainId(H)> <DlutRegVal(H)>\r\n"
        "                                   Valid Station (0~8), Valid DomainId (0~255)\r\n"
        "                                   DlutRegVal (0xFFFF or each hex digit with values less than 12(Dec))\r\n\n",
        2,
        4,
        cliChoiceDlut
    };

const CLI_CMD_INFO gCliCmdDisplaytraps = {
        "displaytraps",
        "    Display addr/ID traps   displaytraps\r\n\n",
        0,
        0,
        cliDisplayTraps
    };

const CLI_CMD_INFO gCliCmdDiagBufSize = {
        "hostdiagbufsize",
        "    Show minimum host diag  hostdiagbufsize\r\n"
        "    buffer size required\r\n\n",
        0,
        0,
        cliDiagBufSize
    };

const CLI_CMD_INFO gCliCmdShowSecBootInfo = {
        "showsecinfo",
        "    Show Secure Boot Info   showsecinfo\r\n\n",
        0,
        0,
        cliShowSecBootInfo
    };

const CLI_CMD_INFO gCliCmdShowDbgPortInfo = {
        "showdbgportinfo",
        "    Show Debug Port Info    showdbgportinfo\r\n\n",
        0,
        0,
        cliShowDbgPortInfo
    };

const CLI_CMD_INFO gCliCmdShowSpdmSecInfo = {
        "showspdmsecinfo",
        "    Show SPDM Security Protocol Info     showspdmsecinfo\r\n\n",
        0,
        0,
        cliShowSpdmSecInfo
    };

const CLI_CMD_INFO gCliCmdShowSlotStatus = {
        "showslotstatus",
        "    Show Certificate Slot Chain Status     showslotstatus <SlotGroup(D)> <Slot(D)>\r\n"
        "                                               - Slot Group in Decimal\r\n"
        "                                               - Slot in Decimal\r\n\n",
        2,
        2,
        cliShowSlotStatus
    };

const CLI_CMD_INFO gCliCmdHistory = {
        "history",
        "    Show command history    history\r\n\n",
        0,
        0,
        cliCmdHistory
    };

const CLI_CMD_INFO gCliCmdSetEventNotification = {
        "setevent",
        "    Print current Event bitfield   setevent\r\n"
        "    Set notif for certain Events   setevent set <EventBitfieldLow(H)> <EventBitfieldHigh(H)>\r\n"
        "                                                  - EventBitfieldX in Hex\r\n"
        "                                                  - Note: only existing events will be enabled!\r\n"
        "    Set Event Notif HostPort       setevent sethost <HostPort(D)>\r\n"
        "    (for Cli debug)                               - HostPort in Decimal\r\n\n",
        0,
        3,
        cliSetEventNotification
    };

const CLI_CMD_INFO gCliCmdHotPlugFailure = {
        "hpfail",
        "    Display Hot Plug Failure Entry      hpfail\r\n"
        "    Clear All Hot Plug Failure Entries  hpfail clear\r\n"
        "                                                    \r\n\n",
        0,
        1,
        cliHpFailureEntry
    };

const CLI_CMD_INFO gCliCmdDisplayGlobalBusTables = {
        "displaygb",
        "    Display H2G&G2H        displaygb\r\n\n",
        0,
        0,
        cliDisplayGlobalBusTables
    };

const CLI_CMD_INFO gCliCmdSwitchInstanceId = {
        "instanceid",
        "    Display InstanceId      instanceid  <Option(D)>\r\n"
        "                                   - 0 for Switch InstanceId\r\n"
        "                                   - 1 for Multiswitch FW update MFG Page\r\n\n",
        1,
        1,
        cliSwitchInstanceId
    };

const CLI_CMD_INFO gCliCmdTlpRoundTrip = {
        "tlproundtrip",
        "    Config NP TLP Type and Format for    tlproundtrip config <portNum(D)> <type(D)> <format(D)>\r\n"
        "    round trip time monitor              - Specify a port number\r\n"
        "                                         - Type and format are NP TLP type and format\r\n"
        "    Read min and max round trip time     tlproundtrip read <portNum(D)>\r\n"
        "    for configured NP TLP                - Port number same as configured port\r\n\n",
        2,
        4,
        cliTlpRoundTrip
    };

const CLI_CMD_INFO gCliCmdDiagPortLinkDownCond = {
        "diagportlinkdowncond",
        "   Diagnostic helper to enable or          diagportlinkdowncond <operation (hex)><port num(D)><timeout period (D)>\r\n"
        "   disable port link down on certain       -Operation: Get Status (0), Enable Link Down (1). Disable Link Down (2).\r\n"
        "                                                       Set a 1 on the indicated \r\n"
        "   error conditions                                    bit position to do the operation. Enable AND Disable not allowed.\r\n"
        "                                                       Eg. for both get status and enable link down, use 0x03\r\n"
        "                                           -Egress Credit Timeout Periods: 1ms (0), 2ms (1), 4ms (2), 8ms (3), 16ms(4),\r\n"
        "                                                       32 ms (5), 512ms(6), 1024ms(7)\r\n"
        "                                                       Timeout period is only used if EnableLinkDown is 1\r\n",
        3,
        3,
        cliDiagPortLinkDownCond
    };

const CLI_CMD_INFO gCliCmdCreditsGet =  {
        "CreditsGet",
        "    Query current credits  CreditsGet <port#(D)> <PacketType(D)> <count(D)>\r\n"
        "                                 - port# in Decimal\r\n"
        "                                 - PacketType is\r\n"
        "                                      - 0 : Near End Posted\r\n"
        "                                      - 1 : Near End Non Posted\r\n"
        "                                      - 2 : Near End Completion\r\n"
        "                                      - 3 : Far End Posted\r\n"
        "                                      - 4 : Far End Non Posted\r\n"
        "                                      - 5 : Far End Completion\r\n"
        "                                 - count in Decimal (1 - 20)\r\n",
        3,
        3,
        cliCreditsGet
    };

const CLI_CMD_INFO gCliCmdHistoryBuffer =  {
        "historybuffer",
        "    Displays the History Buffer attributes  historybuffer\r\n"
        "    Clears all the History Buffer Entries   historybuffer clear <bufferId (D)>\r\n"
        "                                              - bufferId is Ignored for now\r\n"
        "    Configures the History Buffer           historybuffer configure <bufferId (D)> <configOptions (H)>\r\n"
        "                                              - bufferId is Ignored for now\r\n"
        "                                              - configOptions (0x0 - Disables overwriting of older entries) \r\n"
        "                                                              (0x2 - Enables overwriting of older entries) \r\n"
        "                                                              (Other Entries are invalid) \r\n"
        "    Add an entry to History Buffer          historybuffer addentry <bufferId (D)> <portNum (D)> <eventId (H)> <payloadSizeDw (D)>\r\n"
        "                                              - bufferId is Ignored for now\r\n"
        "                                              - portNum ( Valid values : 0 - 144)\r\n"
        "                                              - eventId ( Length of 32 bits with Category (Lower 16 bits ) and Sub Category (Upper 16 bits) )\r\n"
        "                                              - payloadSize in number of double words ( Valid value : 0 - 255)\r\n"
        "    Retrieves entries from History Buffer   historybuffer getentries <bufferId (D)> <counts (D)>\r\n"
        "                                              - bufferId is Ignored for now\r\n"
        "                                              - counts ( Valid values : 0 - 10)\r\n"
        "                                                    \r\n\n",
        0,
        5,
        cliHistoryBuffer
    };

const CLI_CMD_INFO gCliCmdGetSBTimeout = {
        "getsbtimeout",
        "    Query TagSBTimeout of given station    getsbtimeout <StationNum(D)>\r\n"
        "    if station based timeout is enabled.   - Specify station number \r\n"
        "    Otherwise, fetch device TagSBTimeout\r\n",
        1,
        1,
        cliGetTagSBTimeout
    };

const CLI_CMD_INFO gCliCmdSetSBTimeout = {
        "setsbtimeout",
        "    Set TagSBTimeout of given station      setsbtimeout <UpdateMode(D)> <StationNum(D)> <TimeoutVal(D)> \r\n"
        "    if station based timeout is enabled.   - Update Mode 0 for run time, 1 for flash, 2 for both \r\n"
        "    If device timeout is enabled, set      - Specify station number, \r\n"
        "    overall device time. However, writing  - Specify timeout value to be assigned in ms\r\n"
        "    to flash (mode 1 and 2) is not \r\n"
        "    permitted for device timeout\r\n",
        3,
        3,
        cliSetTagSBTimeout
    };

const CLI_CMD_INFO gCliSetupPerfMonitoring = {
        "perfmonitor",
        "   Start performance monitoring          perfmonitor  <interval (D)> <iterations (D)> <perfdataBitmask (H)>\r\n"
        "                                         <PortMask0(H)> <PortMask1(H)> <PortMask2(H)> <PortMask3(H)> <PortMask4(H)>\r\n"
        "                                         - Iterations: currently only 2 iterations allowed.\r\n"
        "                                         - Interval: value is in ms.\r\n"
        "                                         - PortMask: only enabled ports will be reported.\r\n",
        8,
        8,
        cliSetupPerfMonitoring
    };

const CLI_CMD_INFO gCliSetLinkSpeed = {
        "setlinkspeed",
        "    Modifty the autonegotiated link speed   setlinkspeed <PortNumber(D)> <Speed(D)>\r\n"
        "                                            - Specify port number, \r\n"
        "                                            - Specify link speed (1 for Gen 1, 2 for Gen 2 etc etc)\r\n",
        2,
        2,
        cliSetLinkSpeed
    };

const CLI_CMD_INFO gCliSetLinkWidth = {
        "setlinkwidth",
        "    Modify link width by disabling          setlinkwidth <StationNumber(D)> <LaneWidth(D)>\r\n"
        "    or enabling lanes                       - Specify station number, \r\n"
        "                                            - Specify lane width 1, 2, 4, 8, and 16\r\n\r\n",
        2,
        2,
        cliSetLinkWidth
    };

const CLI_CMD_INFO gCliCmdSetErrorInjection = {
        "seterrorinjection",
        "    Set injection class for port errors     seterrorinjection port <PortNum(D)> <PortType(D)> <InjCtrl(D)>\r\n"
        "                                            - Specify Port Number in decimal, \r\n"
        "                                            - Specify Port Type in decimal, \r\n"
        "                                            - Specify Injection Control in decimal \r\n"
        "    Set injection class for lane errors     seterrorinjection lane <LaneNum(D)> <LaneType(D)> <Enable(D)> <Frequency(D)>\r\n"
        "                                            - Specify Lane Number in decimal, \r\n"
        "                                            - Specify Lane Type in decimal, \r\n"
        "                                            - Specify Enable(1) or Disable(0), \r\n"
        "                                            - Specify Frequency in decimal \r\n",
        4,
        5,
        cliSetErrorInjection
    };

const CLI_CMD_INFO gCliCmdGetErrorInjection = {
        "geterrorinjection",
        "    Get injection class for port errors     geterrorinjection port <PortNum(D)> <PortType(D)> <GetStatus(D)>\r\n"
        "                                            - Specify Port Number in decimal, \r\n"
        "                                            - Specify Port Type in decimal, \r\n"
        "                                            - Specify Get Injection Status (0 / 1) \r\n"
        "    Get injection class for lane errors     geterrorinjection lane <LaneNum(D)> <LaneType(D)> <GetStatus(D)>\r\n"
        "                                            - Specify Lane Number in decimal, \r\n"
        "                                            - Specify Lane Type in decimal, \r\n"
        "                                            - Specify Get Injection Status (0 / 1) \r\n",
        4,
        4,
        cliGetErrorInjection
    };

/* Command strings for showtrace command. */
static char *sPtrShowTraceCmdHead   = "head";
static char *sPtrShowTraceCmdTail   = "tail";

/* Command strings for coredump command. */
static char *sPtrCoreDumpCmdGenerate   = "generate";

/* Sgx Cli string definitions */
#define SGX_SGPIO_STRING "sgpio"
#define SGX_ISTWI_STRING "istwi"

/* sgpio Cli string definitions */
#define SGPIO_LED_STRING                "led"
#define SGPIO_INITIATOR_STRING          "sgpio"
#define ADC_READ_STRING                 "read"
#define ADC_CONFIG_STRING               "config"
#define VTMON_SENSORDISPLAY_STRING      "sensorDisplay"
#define VTMON_READ_STRING               "read"
#define VTMON_IRQ_CONFIG_STRING         "irqConfig"
#define VTMON_ALARM_CONFIG_STRING       "alarmConfig"
#define VTMON_ALARMIRQ_SEL_STRING       "alarmIrqSel"

#define SGPIO_CONFIG_STRING             "SGPIO CONFIG"
#define SGPIO_ENABLE_STRING             "SgpioEnable"
#define SGPIO_DRV_CNT_STRING            "DriveCount"
#define SGPIO_VENDOR_SPECIFIC_0_STRING  "SGPIO VENDOR SPECIFIC_0"
#define SGPIO_CLK_EN_STRING             "ClkEnable"
#define SGPIO_SIO_CTRL_OD_EN_STRING     "SioCtrlODEn"
#define SGPIO_SIO_CTRLDOUT_OD_EN_STRING "SioCtrlDoutODEn"
#define SGPIO_CLK_DIVIDE_STRING         "ClkDivide"
#define SGPIO_VENDOR_SPECIFIC_1_STRING  "SGPIO VENDOR SPECIFIC_1"
#define SGPIO_DEV_CNT_STRING            "DeviceCount"
#define SGPIO_SLOAD_MODE_STRING         "SLoadMode"
#define SGPIO_GPMODE_CNTRL_STRING       "GPModeCtrl"
#define SGPIO_DIN_LATCH_MODE_STRING     "DinLatchMode"

#define SGPIO_CONFIG_STRINGS_MAX 13

const char *ptrSgpioConfigStr[SGPIO_CONFIG_STRINGS_MAX] = {
        SGPIO_CONFIG_STRING,
        SGPIO_ENABLE_STRING,
        SGPIO_DRV_CNT_STRING,
        SGPIO_VENDOR_SPECIFIC_0_STRING,
        SGPIO_CLK_EN_STRING,
        SGPIO_SIO_CTRL_OD_EN_STRING,
        SGPIO_SIO_CTRLDOUT_OD_EN_STRING,
        SGPIO_CLK_DIVIDE_STRING,
        SGPIO_VENDOR_SPECIFIC_1_STRING,
        SGPIO_DEV_CNT_STRING,
        SGPIO_SLOAD_MODE_STRING,
        SGPIO_GPMODE_CNTRL_STRING,
        SGPIO_DIN_LATCH_MODE_STRING
    };


/* Data buffer for ISTWI  Operations.*/
static U8 sData[CLI_MAX_NUM_OF_TOKENS];

/* GPIO pin strings */
#define GPIOPIN_SET_STRING          "set"
#define GPIOPIN_GET_STRING          "get"
#define GPIOPIN_SET_PINPORT_STRING  "portmap"
#define GPIOPIN_SET_PINDRIVE_STRING "drive"
#define GPIOPIN_SET_PINMUX_STRING   "mux"
#define GPIOPIN_SET_PINTERM_STRING  "term"
#define GPIOPIN_SET_PINPULL_STRING  "pull"

/* Error counter strings */
#define CLI_ERROR_CNTRS_DISPLAY_STRING "display"
#define CLI_ERROR_CNTRS_RESET_STRING   "reset"
#define CLI_ERROR_CNTRS_PORT_STRING    "port"
#define CLI_ERROR_CNTRS_SERDES_STRING  "serdes"
#define CLI_ERROR_CNTRS_RAM_STRING     "ram"


/* The struct is used to pass thread input to memstat thread */
typedef struct _MEMSTAT_DATA
{
    /* pointer to CLI session */
    PTR_CLI_SESSION_INFO PtrSessionInfo;
    /* Flag to exit memstat "self re-fresh" mode */
    BOOL ExitCommand;
} MEMSTAT_DATA, *PTR_MEMSTAT_DATA;

extern HALI_INIT_BOOT_INFO gFwBootInfo;

/* Display a firmware image's revision information */
static CLI_STATUS cliPrintFwRevision( FILE *PtrFileHandle,
                                      U32 FwRegion,
                                      const char *PtrImageName );

/* Display hardware revision information */
static CLI_STATUS cliPrintHwRevision( FILE *PtrFileHandle, BOOL Compact );

/* helper  function to print one section of the trace  buffer */
static U32 cliPrintTraceBufferSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                       PU32 PtrBuffer, U32 BufferSize,
                                       PU32 PtrPrintLimit, PU32 PtrSkipCount );

/* helper  function prints one entry from the tracebuffer */
static void cliPrintTraceBufferEntry( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                      PTR_HALI_TRACE_ENTRY_0 PtrEntryHeader );

/* Thread function from memstat thread  */
static void cliMemstatThreadFunc( U32 ThreadInput );

/* Display Flash Region Parameters  */
static void cliDisplayFlashRegionParameters( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                             U8 RegionIndex,
                                             char *PtrImgValidityStatus );

/* Display the current state of trace capture. */
static void cliPrintTraceCaptureState( PTR_CLI_SESSION_INFO PtrSessionInfo );

/* Reads blink rate in ms/bit */
static U32 cliSgpioGetBlinkRate( U8 BlinkRate );

/* Displays the LED OUTPUT */
static void cliSgpioDisplayLEDOutput( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                      HALI_LED_BLINK_PATTERN PatternInfo, U32 Rate );

/* Prints the formatted LED OUTPUT data */
static void cliSgpioPrintLEDOutput( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                    U32 Rate, BOOL BitData, U8 LedOutputCount, U8 BitCount, BOOL LastBit );

/* Read SGPIO configuration settings */
static void cliSgpioReadConfigData( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                    HALI_SGPIO_INITIATOR_NUM SgpioInitiator, PTR_HALI_SGPIO_CONFIG_0 PtrSgpioConfigReg,
                                    PTR_HALI_SGPIO_VENDOR_SPECIFIC_0 PtrSgpioVendorSpecific0,
                                    PTR_HALI_SGPIO_VENDOR_SPECIFIC_1 PtrSgpioVendorSpecific1 );

/* Reads and displays the SGPIO Bit Order Select and SGPIO RX information */
static void cliSgpioBitOrderSelRxInfo( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                       HALI_SGPIO_INITIATOR_NUM SgpioInitiator );

/* Displays the SGPIO Bit Order Select and SGPIO RX information */
static void cliSgpioPrintBitOderSelRxData( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                           U8 DriveCount, U8 BitOrder, U8 DrvRcv );

/* Displays the SGPIO Blink pattern information */
static void cliSgpioPrintLEDBlinkPatternInfo( PTR_CLI_SESSION_INFO PtrSessionInfo );

/* Displays the SGPIO LED Bank pattern information */
static void cliSgpioPrintBankPattern( PTR_CLI_SESSION_INFO PtrSessionInfo );

/* Reads and displays the SGPIO Initiator information. */
static void cliSgpioPrintInitiatorInfo( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                        HALI_SGPIO_INITIATOR_NUM SgpioInitiator );

/* Displays the SGPIO configuration settings information. */
static void cliSgpioPrintConfigSettings( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                         const char *PtrStr, U32 DefaultSgpioRegData );

/* Calculates frequency from clock divide for SGPIO. */
static U32 cliSgpioCalFreq( U32 ClkDivide );

/* Displays the SGPIO LED pattern ID string for Internal and External Group. */
static void cliSgpioPrintPattern( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                  U32 Data );

/* Displays the port error counters */
static void cliDisplayPortCntrs( PTR_CLI_SESSION_INFO PtrSessionInfo, U8 StartPortNum, U8 EndPortNum );

/* Displays the serdes error counters */
static void cliDisplaySerdesCntrs( PTR_CLI_SESSION_INFO PtrSessionInfo );

/* Displays the RAM error counters */
static void cliDisplayRamCntrs( PTR_CLI_SESSION_INFO PtrSessionInfo );

/* Resets the Port Error counters */
static void cliResetPortCntrs( U8 StartPortNum, U8 EndPortNum );

/* Resets the Serdes error counters */
static void cliResetSerdesCntrs( void );

/* Resets the RAM error counters */
static void cliResetRamCntrs( void );

/* Outputs the contents of switch information */
static CHAR * cliCoreDumpPrintSwInfo( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                      U32 SwInfoOffset,
                                      U8 SwitchOpMode  );

/* This structure is used to pass context to certain History Buffer SMAPIs callback function */
typedef struct _HISTORY_BUFFER_CONTEXT
{
    U16                  CmdId;
    PTR_CLI_SESSION_INFO PtrSessionInfo;
} HISTORY_BUFFER_CONTEXT, *PTR_HISTORY_BUFFER_CONTEXT;


/* This structure is used to pass context to smApiCreditGetData call back function */
typedef struct _CREDITSGET_CONTEXT
{
    U16                  CmdId;
    PTR_CLI_SESSION_INFO PtrSessionInfo;
} CREDITSGET_CONTEXT, *PTR_CREDITSGET_CONTEXT;

static U16 cliCreditsGetCB( U32 Context, PU8 PtrPayload, U32 PayloadLen, U16 Status, U32 Flags);
static U16 cliHistoryBufferCB( U32 Context, PU8 PtrPayload, U32 PayloadLen, U16 Status, U32 Flags);

/* what string to identify the toolchain. */
#define WHAT_IDENTIFIER         "@(#)"
#define TOOL_STRING_OFFSET      (4)
#if __ARMCC_VERSION
    #define TOOL_STRING         (WHAT_IDENTIFIER "ARM RVDS")
    #define TOOL_VERSION        (__ARMCC_VERSION)
#endif

char gToolIdentString[] = TOOL_STRING;

/* Define macros to retrieve secure boot specific strings */
#define SECURE_BOOT_HASH_STR_GET(HashAlgo)      \
        ((HashAlgo) == SHALI_HASH_ENTRY_ALGORITM_SHA3_512) ? "SHA3-512" : \
        ((HashAlgo) == SHALI_HASH_ENTRY_ALGORITM_SHA3_384) ? "SHA3-384" : "Unknown"

#define SECURE_BOOT_ENCRYPT_STR_GET(EncryptAlgo)    \
        ((EncryptAlgo) == SHALI_HASH_ENTRY_ENC_RSA3072) ? "RSA-3K" : \
        ((EncryptAlgo) == SHALI_HASH_ENTRY_ENC_RSA4096) ? "RSA-4K" : "Unknown"

extern char* cliHistoryGetByIndex(U32 index);
extern U32   cliHistoryGetCurrentIndex(void);



/**
 *
 * @Name:   getArmReg()
 *
 * @Description: This Assembly function Reads Processor as well as Co-Processor
 *               Registers.
 *
 * @param PtrArmRegs - ARM Processor Register structure pointer.
 *
 * @note - This function in defined in register.s file in /core/src directory.
 *
 *****************************************************************************/
extern void getArmReg(PTR_CLI_ARM_REGISTERS PtrArmRegs);


/**
 *
 * @Name:   cliMemDump()
 *
 * @Description: This function displays formatted hexdump from address specified
 *               of length specified.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param HdrType - Column width
 * @param PtrMemAddress - Pointer to starting address location to display
 * @param Len - Number of units of HdrType to display
 *
 * @note The memory address must be aligned to an access size boundary, otherwise,
 *       an error message is displayed & the function returns immediately. Unaligned
 *       accesses are illegal bus operations that cause CPU exceptions. The access
 *       size (32/16/8-bit) is determined by the header type parameter.
 * @note This function has multiple returns
 *
 *****************************************************************************/
void cliMemDump( PTR_CLI_SESSION_INFO PtrSessionInfo,
                 HEADER_TYPE HdrType,
                 PU8 PtrMemAddress,
                 U32 Len )
{
    U8    accessSize;
    U8   *ptrFlashBase;
    U8   *ptrFlashCeiling;
    U8   *ptrDisplayFormat;
    U32   offset;
    U32   offsetEnd;
    U32   displayVal;
    BOOL  boolWithinFlash;
    FILE *ptrFileHandle;

    /* Do nothing if no output handle or no data to read */
    ptrFileHandle = &PtrSessionInfo->OutFileHandle;
    if( (ptrFileHandle == NULL) || (Len == 0) )
    {
        return;
    }

    /* If HdrType invalid then default to HDR_32 type */
    if( HdrType > HDR_32 )
    {
        HdrType = HDR_32;
    }

    /* Set access type */
    accessSize = (HdrType / 8);

    /* Set display format & verify alignment to avoid CPU bus errors */
    if( accessSize == sizeof(U8) )
    {
        ptrDisplayFormat = " %02X";
    }
    else if( accessSize == sizeof(U16) )
    {
        /* 16-bit access must be aligned on 0, 2, 4, 6, etc */
        if ((U32)PtrMemAddress & 0x1)
        {
            fprintf(ptrFileHandle,
                    "\r\nError: Address must be aligned on 16-bit boundary\r\n");
            return;
        }
        ptrDisplayFormat = " %04X";
    }
    else // sizeof(U32)
    {
        /* 32-bit access must be aligned on 0, 4, 8, etc */
        if ((U32)PtrMemAddress & 0x3)
        {
            fprintf(ptrFileHandle,
                    "\r\nError: Address must be aligned on 32-bit boundary\r\n");
            return;
        }
        ptrDisplayFormat = " %08X";
    }

    /* Calculate final offset */
    offsetEnd = (Len * accessSize);

    /* Get flash address range to handle special access to flash */
    ptrFlashBase    = (U8*)haliFlashGetFlashBaseAddress();
    ptrFlashCeiling = ptrFlashBase + haliFlashGetFlashSize();

    /* Display values, up to 16B per line*/
    for( offset = 0;
         ((offset < offsetEnd) && PtrSessionInfo->SessionActive);
         offset += accessSize )
    {
        /* Display address at beginning of each new line */
        if( (offset % 16) == 0 )
        {
            fprintf(ptrFileHandle, "\r%s%p:",
                    (offset == 0) ? "" : "\n", PtrMemAddress);
        }

        /* Check if current access within flash */
        if( (ptrFlashBase <= PtrMemAddress) && (PtrMemAddress < ptrFlashCeiling) )
        {
            boolWithinFlash = TRUE;
        }
        else
        {
            boolWithinFlash = FALSE;
        }

        /* If reading flash lock access to it */
        if( boolWithinFlash )
        {
            haliFlashLock( HALI_FLASH_ACCESS_READ );
        }

        /* Read data */
        switch (accessSize)
        {
            case sizeof(U8):
                displayVal = *((PU8)PtrMemAddress);
                break;

            case sizeof(U16):
                displayVal = *((PU16)PtrMemAddress);
                break;

            case sizeof(U32):
            default:
                displayVal = *((PU32)PtrMemAddress);
                break;
        }

        /* Release flash lock if necessary */
        if( boolWithinFlash )
        {
            haliFlashUnlock( HALI_FLASH_ACCESS_READ );
        }

        /* Display value */
        fprintf( ptrFileHandle, (const char *)ptrDisplayFormat, displayVal );

        /* Move to next location */
        PtrMemAddress = PtrMemAddress + accessSize;
    }

    fprintf( ptrFileHandle, "\r\n" );
}


/**
 *
 * @Name:   cliReadMemory()
 *
 * @Description: This function reads and displays memory contents as per the
 *               user specified data width (8/16 or 32 bits). The input
 *               parameters to Read Memory are as follows -
 *
 *               StartAddress- Read Start Address [00000000 - FFFFFFFF].
 *               NumDataElement- Number of element to read.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *               structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliReadMemory( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS  cliStatus = CLI_STATUS_SUCCESS;

#if (DEBUG)
    U64     addressArg;
    S32     length;
    S32     retReadVal = 0;
    U8      invalidChar;
    /* Set hdrType here to silence ARM warning message */
    HEADER_TYPE hdrType = HDR_32;

    /* Get the Read address. */
    retReadVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%llx%c",
                         &addressArg.Value, &invalidChar);

    /* Check to see if address is between 0x00000000 and 0xFFFFFFFF */
    if( (retReadVal == 1) && (addressArg.Value <= 0xFFFFFFFF) )
    {
        /* Check if length parameter provided */
        if (PtrSessionInfo->PtrCmdParams[2] == NULL)
        {
            /* Default to length of 1 if not supplied */
            retReadVal = 1;
            length     = 1;
        }
        else
        {
            /* Get Length of data elements to read. */
            retReadVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                                 &length, &invalidChar);
        }

        /* Verify valid length argument supplied */
        if( (retReadVal != 1) ||
            ((retReadVal == 1) && (length <= 0)) )
        {
            cliStatus = CLI_STATUS_INVALID_MEM_LEN;
        }

        /* Determine access size based on command */
        if( cliStatus == CLI_STATUS_SUCCESS )
        {
            if( strncmp((const char *)PtrSessionInfo->PtrCmdParams[0],
                (const char *)gCliCmdMr8.PtrCmdName, 3) == 0 )
            {
                hdrType = HDR_8;
            }
            else if( strncmp((const char *)PtrSessionInfo->PtrCmdParams[0],
                    (const char *)gCliCmdMr16.PtrCmdName, 3) == 0 )
            {
                hdrType = HDR_16;
            }
            else if(!( strncmp((const char *)PtrSessionInfo->PtrCmdParams[0],
                    (const char *)gCliCmdMr32.PtrCmdName, 3) == 0 ))
            {
                cliStatus = CLI_STATUS_INVALID_SYNTAX;
            }
        }

        /* Determine if the address can be accessed */
        if( cliStatus == CLI_STATUS_SUCCESS )
        {
            RW_BUFFER_STATUS rwBuffSts;

            rwBuffSts = rwBufferReadValidate(
                            RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS,
                            addressArg.Field.Low,
                            length
                            );
            if( rwBuffSts != RW_BUFFER_STS_SUCCESS )
            {
                cliStatus = CLI_STATUS_INVALID_ADDRESS;
            }
        }

        /* Valid address */
        if( cliStatus == CLI_STATUS_SUCCESS )
        {
            /* Display memory */
            cliMemDump( PtrSessionInfo, hdrType, (U8*)addressArg.Field.Low, length );
        }
    }
    else
    {
        cliStatus = CLI_STATUS_INVALID_ADDRESS;
    }
#endif

    return cliStatus;
}


/**
 *
 * @Name:   cliWriteMemory()
 *
 * @Description: This function will write firmware memory in
 *               byte, word, and double word format.
 *
 *             The input parameters to Write Memory are as
 *             follows -
 *
 *             StartAddress- Write Start Address [0x00000000 -
 *                                               0xFFFFFFFF].
 *             WriteData - Write data element in specified
 *                          element type format.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliWriteMemory( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS  cliStatus = CLI_STATUS_SUCCESS;

#if (DEBUG)
    void    *ptrMem = NULL;
    U64     addressArg;
    U64     data;
    S32     retWriteVal;
    U8      invalidChar;
    BOOL    flashWrite = FALSE;
    U32     flashBase;
    U32     flashCeiling;

    /* Get Write Address */
    retWriteVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%llx%c",
                          &addressArg.Value, &invalidChar);

    /* Check if address is retrieved properly */
    if( retWriteVal != 1 )
    {
        cliStatus = CLI_STATUS_INVALID_ADDRESS;
    }

    /* Determine if the address can be accessed */
    if( cliStatus == CLI_STATUS_SUCCESS )
    {
        RW_BUFFER_STATUS    rwBuffSts;
        S32                 length;

        /* Get the length of the byte(s) to write */
        if( strncmp((const char *)PtrSessionInfo->PtrCmdParams[0],
            (const char *)gCliCmdMw8.PtrCmdName, 3) == 0 )
        {
            length = sizeof(U8);
        }
        else if( strncmp((const char *)PtrSessionInfo->PtrCmdParams[0],
                (const char *)gCliCmdMw16.PtrCmdName, 3) == 0 )
        {
            length = sizeof(U16);
        }
        else
        {
            length = sizeof(U32);
        }

        rwBuffSts = rwBufferWriteValidate(
                        RW_BUFFER_ID_SPECIAL_32_BIT_ACCESS,
                        addressArg.Field.Low,
                        length
                        );
        if( rwBuffSts != RW_BUFFER_STS_SUCCESS )
        {
            cliStatus = CLI_STATUS_INVALID_ADDRESS;
        }
    }

    /* Valid address */
    if( (cliStatus == CLI_STATUS_SUCCESS) )
    {
        ptrMem = (void *)addressArg.Field.Low;
        /* Get write data*/
        retWriteVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%llx%c",
                              &data.Value, &invalidChar);
        if( retWriteVal == 1 )
        {
            /* Determine if writing flash */
            /* First get flash base address. */
            flashBase = haliFlashGetFlashBaseAddress();
            /* Now get flash ceiling addr by first getting size then adding base addr */
            flashCeiling = flashBase + haliFlashGetFlashSize();

            /* Now do boundary checks to see if accessing memory within flash */
            /* Check if write address within flash range */
            if (( flashBase <= addressArg.Field.Low ) &&
                ( addressArg.Field.Low < flashCeiling ))
            {
                flashWrite = TRUE;
            }

            /* If writing flash lock access for it */
            if( flashWrite == TRUE )
            {
                haliFlashLock( HALI_FLASH_ACCESS_WRITE );
            }

            if( strncmp((const char *)PtrSessionInfo->PtrCmdParams[0],
                (const char *)gCliCmdMw8.PtrCmdName, 3) == 0 )
            {
                if( data.Value <= 0xFF )
                {
                    /* Write 8-bit value */
                    *(PU8)ptrMem = (U8)data.Field.Low;
                }
                else
                {
                    cliStatus = CLI_STATUS_DATA_OVERFLOW_8;
                }
            }
            else if( strncmp((const char *)PtrSessionInfo->PtrCmdParams[0],
                    (const char *)gCliCmdMw16.PtrCmdName, 3) == 0 )
            {
                /* Check for 16-bit address alignment */
                if( (U32)ptrMem & 0x1 )
                {
                    cliStatus = CLI_STATUS_INVALID_MEM_ADDRESS;
                }
                else if( data.Value <= 0xFFFF )
                {
                    /* Write 16-bit data */
                    *((PU16)ptrMem) = (U16)data.Field.Low;
                }
                else
                {
                    cliStatus = CLI_STATUS_DATA_OVERFLOW_16;
                }
            }
            else if( strncmp((const char *)PtrSessionInfo->PtrCmdParams[0],
                    (const char *)gCliCmdMw32.PtrCmdName, 3) == 0 )
            {
                /* Check for 32-bit address alignment */
                if( (U32)ptrMem & 0x3 )
                {
                    cliStatus = CLI_STATUS_INVALID_MEM_ADDRESS;
                }
                else if( data.Value <= 0xFFFFFFFF )
                {
                    /* Write 32-bit data */
                    *((PU32)ptrMem) = data.Field.Low;
                }
                else
                {
                    cliStatus = CLI_STATUS_DATA_OVERFLOW_32;
                }
            }
            else
            {
                cliStatus = CLI_STATUS_INVALID_WRT_TYPE;
            }

            /* If flash locked above then unlock since we are finished writing */
            if( flashWrite == TRUE )
            {
                haliFlashUnlock( HALI_FLASH_ACCESS_WRITE );
            }
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_WRT_DATA;
        }
    }
    else
    {
        cliStatus = CLI_STATUS_INVALID_ADDRESS;
    }
#endif

    return cliStatus;
}


/**
 *
 * @Name:   cliThreadInfo()
 *
 * @Description: This function displays firmware thread
 *             information including threadId, thread name,
 *             priority, run time, state, preemption threshold,
 *             time slice, next executing thread & pointer to
 *             next thread handle.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliThreadInfo( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U32                  threadStat;
    PU8                  ptrThreadName;
    U32                  numTimesThreadRan;
    U32                  threadPriority;
    U32                  timeSliceInterval;
    U32                  preemptionThreshold;
    HALI_OS_THREAD_STATE threadState;
    HALI_OS_HANDLE       nextThread;
    HALI_OS_HANDLE       nextSuspendedThread;
    HALI_OS_HANDLE       tmpThreadID;
    HALI_OS_HANDLE       thisThreadID;
    CLI_STATUS           cliStatus = CLI_STATUS_SUCCESS;

    /* Get the current thread pointer. */
    thisThreadID = haliOsThreadIdentify();
    tmpThreadID = thisThreadID;

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\r\n"
             "%s\r\n"
             "                                          Run        Pre-  Time\r\n"
             "ID     Name                     State     Count  Pri Thrsh Slice NextID  SuspID\r\n"
             "%s\r\n",
             gPtrCliPrintHeader, gPtrCliPrintHeader );

    /* This loop will scan all the system thread for information. */
    do
    {
        /* Read the thread information with halos calls. */
        threadStat = haliOsThreadInfoGet( tmpThreadID, &ptrThreadName, &threadState,
                                          &numTimesThreadRan, &threadPriority,
                                          &preemptionThreshold, &timeSliceInterval,
                                          &nextThread, &nextSuspendedThread );
        if( threadStat == CLI_STATUS_SUCCESS )
         {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "%06X %-26s %2x %11u %3d  %3d  %3d   %06X  %06X\r\n",
                     (U32)tmpThreadID, ptrThreadName, threadState, numTimesThreadRan,
                     threadPriority, preemptionThreshold, timeSliceInterval,
                     (U32)nextThread, (U32)nextSuspendedThread );
        }
        else
        {
            cliStatus = CLI_STATUS_THREAD_ERROR;
            break;
        }

        tmpThreadID = nextThread;
    } while( nextThread != thisThreadID);

    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
    return cliStatus;
}


/**
 *
 * @Name:   cliReadCfgPage()
 *
 * @Description:  This function handles rdcfg CLI command. Reads the config page
 *                from regionId specified by user and displays the contents on CLI screen
 *
 * @Note:       If regionId is:-
 *              - Not specified : Search page in all thee region and display wherever it exists.
 *              - ANY(0x00)     : Search page in all three region (first MFG, then Unit specific
 *                                region to oerwrite data if found and persistent at last to
 *                                overwrite content if found) and display the updated content.
 *              - MFG(0x10)     : Reads page from MFG region and display if present.
 *              - CONFIG(0x20)  : Reads page from Persistent region and display if present.
 *              - USD(0x30)     : Reads page from Unit specific region and display if present.
 *              - ANY DEFAULT(0x40): Reads page first from MFG and then Unit specific region to
 *                                   overwrite MFG data and display the updated content
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 * @param cfgPgId - Config Page ID to retrieve
 * @param RegId - Region ID to retrieve from
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliReadCfgPage( PTR_CLI_SESSION_INFO PtrSessionInfo,
                           HALI_CFG_PAGE_ID cfgPgId, U32 RegId )
{
    HALI_CFG_REGION_TYPE    cfgRegId;
    HALI_CFG_STATUS         retCfgStat = HALI_CFG_SUCCESS;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_PAGE_VISIBLE_HEADER visibleHdr = {0};
    PTR_HALI_CFG_USER_PAGE  ptrCfgPage = NULL;
    PU32                    ptrPageBuf = NULL;
    U32                     count = 0, dataLen = 0;
    CLI_STATUS              cliStatus = CLI_STATUS_SUCCESS;
    char *                  strRegionName;

    cfgRegId = (HALI_CFG_REGION_TYPE) RegId;
    switch (cfgRegId)
    {
        case HALI_CFG_ANY_REGION:
            strRegionName = "-any-";
            break;
        case HALI_CFG_MFG_REGION:
            strRegionName = "MFG";
            break;
        case HALI_CFG_PERSISTENT_REGION:
            strRegionName = "Config";
            break;
        case HALI_CFG_USD_REGION:
            strRegionName = "Unit Data";
            break;
        case HALI_CFG_ANY_DEFAULT_REGION:
            strRegionName = "Any Default";
            break;
        default:
            strRegionName = "-unknown-";
            break;
    }

    /* Read data from persistent storage.*/
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR;

    /* Reading Header */
    retCfgStat = haliCfgReadBuffered( cfgRegId,
                                      cfgPgId,
                                      offsetRdFlag,
                                      (PU8)&visibleHdr,
                                      sizeof(HALI_CFG_PAGE_VISIBLE_HEADER),
                                      NULL );

    if( (retCfgStat == HALI_CFG_SUCCESS) || (retCfgStat == HALI_CFG_OVERFLOW) )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),"Read from '%s' region (x%X):\r\n", strRegionName, RegId);

        /* Allocating buffer space for cfg read*/
        ptrCfgPage = haliMalloc( HALI_MEMORY_ID_IMEM, visibleHdr.PageLength);

        if( ptrCfgPage != NULL )
        {
            retCfgStat = haliCfgReadBuffered( cfgRegId,
                                              cfgPgId,
                                              offsetRdFlag,
                                              (PU8)ptrCfgPage,
                                              visibleHdr.PageLength,
                                              NULL);
        }
    }

    if( (retCfgStat != HALI_CFG_SUCCESS) || (ptrCfgPage == NULL) )
    {
        cliStatus = CLI_STATUS_READ_CFG_ERR;
    }
    else
    {
        haliAssert( ptrCfgPage,FAULT_CODE_BUG );

        /* Get the page data length from the visible header */
        dataLen = BYTES_TO_DWORDS(ptrCfgPage->VisibleHdr.PageLength);
        ptrPageBuf = (PU32)ptrCfgPage;

        cliPrintHeader( HDR_32, dataLen, &(PtrSessionInfo->OutFileHandle) );

        for( count = 0; count < dataLen; count++ )
        {
            if( count % 4 == 0 )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n%08x", (count << 2));
            }
            fprintf(&(PtrSessionInfo->OutFileHandle),"%2s0x%08x",
                    " ", *ptrPageBuf);
            ptrPageBuf = ptrPageBuf + 1;
        }
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n%s\r\n", gPtrCliPrintHeader);
    }

    /* Freeing buffer */
    if( ptrCfgPage != NULL )
    {
        free(ptrCfgPage);
    }

    return cliStatus;
}


/**
 *
 * @Name:   cliReadCfgPages()
 *
 * @Description:  This function handles rdcfg CLI command. Reads the config page
 *                from region specified by user and displays the contents on CLI screen
 *
 * @Note:       If region is:-
 *              - Not specified : Search page in all thee region and display wherever it exists.
 *              - ANY(0x00)     : Search page in all three region (first MFG, then Unit specific
 *                                region to oerwrite data if found and persistent at last to
 *                                overwrite content if found) and display the updated content.
 *              - MFG(0x10)     : Reads page from MFG region and display if present.
 *              - CONFIG(0x20)  : Reads page from Persistent region and display if present.
 *              - USD(0x30)     : Reads page from Unit specific region and display if present.
 *              - ANY DEFAULT(0x40): Reads page first from MFG and then Unit specific region to
 *                                   overwrite MFG data and display the updated content
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliReadCfgPages( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
   HALI_CFG_PAGE_ID        cfgPgId;
   U32                     pageId;
   U32                     regId;
   HALI_CFG_STATUS         retCfgStat = HALI_CFG_SUCCESS;
   HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
   HALI_CFG_PAGE_VISIBLE_HEADER visibleHdr = {0};
   U8                      retCfgVal;
   U8                      invalidChar = 0;
   CLI_STATUS              cliStatus = CLI_STATUS_SUCCESS;

    /* Get the Page ID */
   retCfgVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%x%c",
                      &pageId, &invalidChar);
   if( (retCfgVal == 1) && ( retCfgVal < 10) )
   {
        cfgPgId = (HALI_CFG_PAGE_ID)pageId;

        if (PtrSessionInfo->TokenInCmdRcd < 3)
        {
            /* No region specified, search ALL regions */
            offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR;

            /* Read header Only */
            retCfgStat = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                              cfgPgId,
                                              offsetRdFlag,
                                              (PU8)&visibleHdr,
                                              sizeof(HALI_CFG_PAGE_VISIBLE_HEADER),
                                              NULL );

            if( (retCfgStat == HALI_CFG_SUCCESS) || (retCfgStat == HALI_CFG_OVERFLOW) )
            {
                // cfg page exists in Some region, query ALL regions and display it
                cliReadCfgPage( PtrSessionInfo, cfgPgId, HALI_CFG_MFG_REGION );
                cliReadCfgPage( PtrSessionInfo, cfgPgId, HALI_CFG_USD_REGION );
                cliReadCfgPage( PtrSessionInfo, cfgPgId, HALI_CFG_PERSISTENT_REGION );
            }
            else
            {
                cliStatus = CLI_STATUS_INVALID_PG_ID;
            }
        }
        else
        {
            /* Get Region number.*/
            retCfgVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%x%c",
                               &regId, &invalidChar);

            if( retCfgVal == 1 )
            {
                cliStatus = cliReadCfgPage( PtrSessionInfo, cfgPgId, regId );
            }
            else
            {
                cliStatus = CLI_STATUS_INVALID_REGION;
            }
        }
    }
    else
    {
        cliStatus = CLI_STATUS_INVALID_PG_ID;
    }

    return cliStatus;
}


/**
 *
 * @Name:   cliFwRevisionInfoNoHdr()
 *
 * @Description: This function displays revision information for the different
 *               firmware images.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *        Compact - compact format of output
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliFwRevisionInfoNoHdr( PTR_CLI_SESSION_INFO PtrSessionInfo, BOOL Compact )
{
    FW_VERSION verInfo = {0};

    /* Display HW revision info */
    cliPrintHwRevision( &(PtrSessionInfo->OutFileHandle), Compact );

    if (!Compact)
    {
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "\r\n%s\r\n"
                 "Firmware Information\r\n"
                 "%s\r\n\n",
                 gPtrCliPrintHeader, gPtrCliPrintHeader );
    }

    /* Get active FW version */
    oemGetPlatformActiveFwVersion( &verInfo );

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "Active Firmware : %s ver %d.%d.%d.%d (Mode: %s switch)\r\n",
             (gFwBootInfo.ActiveFwImage == HALI_INIT_FIRMWARE_IMAGE_BOOT) ? "Boot image" :
               (gFwBootInfo.ActiveFwImage == HALI_INIT_FIRMWARE_IMAGE_1) ? "Firmware copy 1" :
               (gFwBootInfo.ActiveFwImage == HALI_INIT_FIRMWARE_IMAGE_2) ? "Firmware copy 2" :
               (gFwBootInfo.ActiveFwImage == HALI_INIT_FIRMWARE_IMAGE_RAM) ? "RAM image" :
               "Unknown image",
             verInfo.Struct.Major, verInfo.Struct.Minor,
             verInfo.Struct.Unit, verInfo.Struct.Dev,
            (pmgiGetOperatingMode() == PMG_SW_MODE_SMART_SWITCH) ? "Smart" : "Base" );

    if (!Compact)
    {
        cliPrintFwRevision( &(PtrSessionInfo->OutFileHandle),
                            HALI_FLASH_FIRMWARE_COPY_1, "Firmware Copy 1 " );
        cliPrintFwRevision( &(PtrSessionInfo->OutFileHandle),
                            HALI_FLASH_FIRMWARE_COPY_2, "Firmware Copy 2 " );

        /* SDK component versions */
        fprintf( &(PtrSessionInfo->OutFileHandle), "SDK components  : " );

        verInfo.Word = haliGetLibRevision()->Word;
        fprintf( &(PtrSessionInfo->OutFileHandle),"HAL: %d.%d.%d.%d    ",
                 verInfo.Struct.Major, verInfo.Struct.Minor,
                 verInfo.Struct.Unit, verInfo.Struct.Dev );

        haliGetSpiLibRevision( &verInfo );
        fprintf( &(PtrSessionInfo->OutFileHandle),"SPI: %d.%d.%d.%d    ",
                 verInfo.Struct.Major, verInfo.Struct.Minor,
                 verInfo.Struct.Unit, verInfo.Struct.Dev );

        /* Print SES library Revision information */
        oemGetPlatformSesVersion( &verInfo );
        if (verInfo.Word != 0)
        {
            fprintf( &(PtrSessionInfo->OutFileHandle), "SES: %d.%d.%d.%d\r\n",
                     verInfo.Struct.Major, verInfo.Struct.Minor,
                     verInfo.Struct.Unit, verInfo.Struct.Dev );
        }
        else
        {
            fprintf( &(PtrSessionInfo->OutFileHandle), "SES: N/A\r\n" );
        }

        fprintf( &(PtrSessionInfo->OutFileHandle), "Toolchain       : %s\r\n",
                 COMPILER_INFO );
    }
    fprintf( &(PtrSessionInfo->OutFileHandle), "\n%s\r\n\n", gPtrCliPrintHeader );

    return CLI_STATUS_SUCCESS;
}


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
CLI_STATUS cliFwRevisionInfo( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    /* Expanded display format */
    return ( cliFwRevisionInfoNoHdr( PtrSessionInfo, FALSE ) );
}


/**
 *
 * @Name:   cliResetSwitch()
 *
 * @Description:    This CLI API resets the PCIe switch.  This is for debug and
 *                  test usage only.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliResetSwitch( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    SYS_RESET_TYPE resetToken = 0;
    SYS_RESET_TYPE retVal;

    if( PtrSessionInfo->TokenInCmdRcd < 2 )
    {
        /** If function called with just "reset" then process it via
         *  software based reset
         */
        fprintf(&(PtrSessionInfo->OutFileHandle),"\r\n");

        /** Waiting 1 msec for return characters to be printed */
        haliOsThreadSleep( TIME_MS_TO_TICKS(1) );

        haliHardReset();
        fprintf(&(PtrSessionInfo->OutFileHandle),"Chip Reset via Hardware failed\r\n");
    }
    else
    {
        if( strncmp((char *)PtrSessionInfo->PtrCmdParams[1],"watchdog",
                         CLI_MAX_TOKEN_LENGTH) == 0 )
        {
            resetToken = SYS_RESET_TYPE_WATCHDOG_SYS_RESET;
        }
        else
        {
            /* else print usage guide */
            cliStatus = CLI_STATUS_ILLEGAL_RESET_ARG;
        }

        if (CLI_STATUS_ILLEGAL_RESET_ARG != cliStatus)
        {
            if( PtrSessionInfo->TokenInCmdRcd > 2 )
            {
                if( strncmp((char *)PtrSessionInfo->PtrCmdParams[2],"test",
                            CLI_MAX_TOKEN_LENGTH) == 0 )
                {
                    resetToken |= SYS_RESET_TYPE_TEST;
                    fprintf(&(PtrSessionInfo->OutFileHandle), "Waiting for Reset\r\n");
                }
            }

            /* If watchdog specified, handle via watchdog reset method */
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
            retVal = haliWatchdogReset( resetToken );

            if ( SYS_RESET_TYPE_WATCHDOG_CPU_RESET == retVal )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "WatchDog CPU Reset is not supported\r\n");
            }
            else if ( SYS_RESET_TYPE_WATCHDOG_SYS_RESET == retVal )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "WatchDog based Chip Reset is not enabled\r\n");
            }
        }
    }

    return cliStatus;
}


/**
 *
 * @Name:   cliFlashRegionErase()
 *
 * @Description:    This CLI API erase region of flash. Region
 *                  number is provided by user as input parameter
 *                  to flash region erase API.
 *
 * @Note:           Unit specific region will not be allowed to erase
 *                  from CLI.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliFlashRegionErase( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U8                retVal;
    U8                invalidChar;
    S32               regionId;
    CLI_STATUS        cliStatus = CLI_STATUS_SUCCESS;
    HALI_FLASH_STATUS retFlashStat;


    /* Get the Region ID */
    retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%d%c",
                    &regionId, &invalidChar);
    if( retVal == 1 )
    {
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "Erase flash region %d.... ", regionId );

        /* Unit specific Region is not allowed to erase */
        if( regionId == HALI_FLASH_UNIT_DATA )
        {
            fprintf( &(PtrSessionInfo->OutFileHandle), "ERROR: Erase of Unit Data not supported\r\n" );
        }
        else
        {
            /* Erase the flash for specified region */
            retFlashStat = haliFlashRegionErase( (HALI_FLASH_REGION_TYPE)regionId );
            if( retFlashStat == HALI_FLASH_SUCCESS )
            {
                fprintf( &(PtrSessionInfo->OutFileHandle), "OK\r\n" );
            }
            else if( retFlashStat == HALI_FLASH_INVALID_REGION_TYPE )
            {
                fprintf( &(PtrSessionInfo->OutFileHandle), "ERROR: Invalid region number\r\n" );
            }
            else
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "ERROR: Unable to erase (status=%d)\r\n", retFlashStat );
            }
        }
    }
    else
    {
        cliStatus = CLI_STATUS_INVALID_PARAMETER;
    }
    return cliStatus;
}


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
 * @note                   The content column display the below for flash regions
 *                         EMPTY - No data is present
 *                         VALID - For regions that require verification
 *                         (SBR/FW/CONFIG/BL) & data is present & valid
 *                         INVALID- For regions that require verification
 *                         (SBR/FW/CONFIG/BL) & data is present & not valid
 *                         YES- For regions that dont need verification
 *                         (LOG/COREDUMP/OEM) and any data is present.
 *
 ******************************************************************************/
CLI_STATUS cliDisplayFlashTableInfo( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U32 sizeInMB = 0;
    U32 sectorCount = 0;
    U8 idx = 0;
    U8 regionIndex = 0;
    char *ptrImgValidityStatus;
    HALI_FLASH_ERASE_BLOCK_TABLE flashEraseBlockTable;
    HALI_FLASH_STATUS flashStatus;
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    flashStatus = haliFlashGetEraseBlockTable(&flashEraseBlockTable);
    /* Check if flash device present */
    if( haliFlashDevicePresent() == TRUE )
    {
        /* If Flash present, get Flash Erase block table */
        if( flashStatus == HALI_FLASH_SUCCESS )
        {
            /* Display flash size in MB */
            sizeInMB =
                CONVERT_BYTES_TO_MBYTES( flashEraseBlockTable.FlashSize );
            fprintf(&( PtrSessionInfo->OutFileHandle ),
                    "  FLASH SIZE:         %d MB\r\n", sizeInMB);

            /* Display flash start address */
            fprintf(&( PtrSessionInfo->OutFileHandle ),
                    "  START ADDRESS:      0x%08x\r\n",
                    gFlashInitInfo.FlashBaseAddr );

            /* Calculate flash total number of sector */
            for( idx = 0;
                 idx < flashEraseBlockTable.NbrEraseBlockRegions;
                 idx++ )
            {
                sectorCount +=
                    flashEraseBlockTable.EraseBlock[idx].NbrOfBlocks;
            }

            /* Display sector count */
            fprintf(&( PtrSessionInfo->OutFileHandle ),
                    "  FLASH SECTOR COUNT: %d\r\n\n",
                    sectorCount);

            /* Display sector map */
            fprintf(&( PtrSessionInfo->OutFileHandle ),
                    "  SECTOR MAP:\r\n"
                    "%s\r\n"
                    CLI_SECTOR_MAP_TBL_HEADER "\r\n"
                    "%s\r\n",
                    gPtrCliPrintHeader, gPtrCliPrintHeader);

            /* Display sector map parameters */
            for( idx = 0;
                 idx < flashEraseBlockTable.NbrEraseBlockRegions;
                 idx++ )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        SECTOR_MAP_ENTRY,(idx),
                        (CONVERT_BYTES_TO_KBYTES( flashEraseBlockTable.EraseBlock[idx].EraseBlockSize )),
                        flashEraseBlockTable.EraseBlock[idx].NbrOfBlocks);
            }
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n%s\r\n\n",
                    gPtrCliPrintHeader);

             /* Display flash region table */
            fprintf(&( PtrSessionInfo->OutFileHandle ),
                    "  FLASH REGIONS (Table @ %06Xh):\r\n"
                    "%s\r\n"
                    CLI_FLASHTBLINFO_HEADER_1 "\r\n"
                    CLI_FLASHTBLINFO_HEADER_2 "\r\n"
                    "%s\r\n",
                    (U32)gFwBootInfo.PtrFlashTable,
                    gPtrCliPrintHeader, gPtrCliPrintHeader
                    );

            /* Display flash table parameters */
            for( regionIndex = 0;
                 regionIndex < gFlashInitInfo.FlashMaxRegions;
                 regionIndex++ )
            {
                /*
                 * Check if flash region is empty
                 */
                if( haliFlashIsRegionEmpty(
                    gFlashInitInfo.FlashRegionTablePtr[regionIndex].RegionType )
                    == TRUE )
                {
                    /* The flash image not present in
                     * the flash region, display EMPTY
                     */
                    ptrImgValidityStatus = "EMPTY";
                }
                else
                {
                    switch( gFlashInitInfo.FlashRegionTablePtr[regionIndex].RegionType )
                    {
                        case HALI_FLASH_SBR_BOOTLOADER_1:
                        case HALI_FLASH_SBR_BOOTLOADER_2:
                            if( haliValidateFirmwareSbr(
                                    gFlashInitInfo.FlashRegionTablePtr[regionIndex].RegionType)
                                == HALI_FLASH_SUCCESS )
                            {
                                ptrImgValidityStatus = "VALID";
                            }
                            else
                            {
                                ptrImgValidityStatus = "INVALID";
                            }
                            break;

                        case HALI_FLASH_FIRMWARE_COPY_1:
                        case HALI_FLASH_FIRMWARE_COPY_2:
                        {
                            HALI_FLASH_STATUS status;
                            PU32 ptrFirmwareHeader = (PU32)haliFlashGetRegionAddress(
                                    gFlashInitInfo.FlashRegionTablePtr[regionIndex].RegionType );
                            U32 regionSize = haliFlashGetRegionSize(
                                    gFlashInitInfo.FlashRegionTablePtr[regionIndex].RegionType );

                            status = haliValidateFirmwareRegion(ptrFirmwareHeader, regionSize, ptrFirmwareHeader);
                            if( status == HALI_FLASH_SUCCESS )
                            {
                                ptrImgValidityStatus = "VALID";
                            }
                            else
                            {
                                ptrImgValidityStatus = "INVALID";
                            }
                            break;
                        }

                        case HALI_FLASH_CONFIG_1:
                        case HALI_FLASH_CONFIG_2:
                        {
                            /*
                             * Checking the validity of the persistent
                             * region image
                             */
                            if( haliIsPersistentRegionValid(
                                gFlashInitInfo.FlashRegionTablePtr[regionIndex].RegionType )
                                == TRUE )
                            {
                                ptrImgValidityStatus = "VALID";
                            }
                            else
                            {
                                ptrImgValidityStatus = "INVALID";
                            }
                            break;
                        }

                        case HALI_FLASH_UNIT_DATA:
                        {
                            /*
                             * Checking the validity of the Unit Specific
                             * data region image
                             */
                            if( haliIsUnitSpecificDataRegionValid() )
                            {
                                ptrImgValidityStatus = "VALID";
                            }
                            else
                            {
                                ptrImgValidityStatus = "INVALID";
                            }

                            break;
                        }

                        case HALI_FLASH_LOG_1:
                        case HALI_FLASH_LOG_2:
                        case HALI_FLASH_OEM_1:
                        case HALI_FLASH_OEM_2:
                        case HALI_FLASH_COREDUMP:
                        default:
                        {
                            /*
                             * Validity check is not applicable for these
                             * regions if region is not found empty
                             */
                            ptrImgValidityStatus = "YES";
                            break;
                        }
                    }
                }
                /* Display flash table parameter */
                cliDisplayFlashRegionParameters(
                    PtrSessionInfo, regionIndex, ptrImgValidityStatus );
            }
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "%s\r\n",
                    gPtrCliPrintHeader);
        }
        else
        {
            cliStatus = CLI_STATUS_FLASH_ERROR;
        }
    }
    else
    {
        cliStatus = CLI_STATUS_NO_FLASH;
    }
    return cliStatus;
}


/**
 *
 * @Name:                     cliDisplayFlashRegionParameters()
 *
 * @Description:              This function display Flash Region Parameters
 *                            like region id, region type, offset, region
 *                            size, start sector, sector count and region
 *                            validity status.
 *
 * @param PtrSessionInfo      Pointer to the CLI session information structure.
 * @param RegionIndex         Region Index to display parameters of that region.
 * @param PtrImgValidityStatus Pointer to string that contain validity of region.
 *
 *****************************************************************************/
void cliDisplayFlashRegionParameters( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                      U8 RegionIndex,
                                      char *PtrImgValidityStatus )
{
    U32   regionSize;
    U8    regionId = RegionIndex;
    char *ptrRegionType;

    /* Region type */
    switch( gFlashInitInfo.FlashRegionTablePtr[RegionIndex].RegionType )
    {
        case HALI_FLASH_SBR_BOOTLOADER_1:
        {
            ptrRegionType = "SBR/BOOTLDR 1";
            break;
        }

        case HALI_FLASH_SBR_BOOTLOADER_2:
        {
            ptrRegionType = "SBR/BOOTLDR 2";
            break;
        }

        case HALI_FLASH_FIRMWARE_COPY_1:
        {
            ptrRegionType = "FW COPY 1";
            break;
        }

        case HALI_FLASH_FIRMWARE_COPY_2:
        {
            ptrRegionType = "FW COPY 2";
            break;
        }

        case HALI_FLASH_CONFIG_1:
        {
            ptrRegionType = "CONFIG 1";
            break;
        }

        case HALI_FLASH_CONFIG_2:
        {
            ptrRegionType = "CONFIG 2";
            break;
        }

        case HALI_FLASH_LOG_1:
        {
            ptrRegionType = "LOG 1";
            break;
        }

        case HALI_FLASH_LOG_2:
        {
            ptrRegionType = "LOG 2";
            break;
        }

        case HALI_FLASH_OEM_1:
        {
            ptrRegionType = "OEM 1";
            break;
        }

        case HALI_FLASH_OEM_2:
        {
            ptrRegionType = "OEM 2";
            break;
        }

        case HALI_FLASH_COREDUMP:
        {
            ptrRegionType = "COREDUMP";
            break;
        }

        case HALI_FLASH_UNIT_DATA:
        {
            regionId = HALI_FLASH_UNIT_DATA;
            ptrRegionType = "UNIT DATA";
            break;
        }

        default:
        {
           ptrRegionType = "UNKNOWN";
           break;
        }
    }
    regionSize =
            (CONVERT_BYTES_TO_KBYTES( gFlashInitInfo.FlashRegionTablePtr[RegionIndex].RegionLength ));

    /* Display region ID, type, offset, start sector,sector count, size
     * and validity status */
    fprintf(&(PtrSessionInfo->OutFileHandle),
            FLASH_REGION_PARAMETERS_ENTRY "\r\n",
            regionId,
            ptrRegionType,
            gFlashInitInfo.FlashRegionTablePtr[RegionIndex].Offset,
            gFlashInitInfo.FlashRegionTablePtr[RegionIndex].StartSegment,
            gFlashInitInfo.FlashRegionTablePtr[RegionIndex].NbrOfSegments,
            regionSize,
            PtrImgValidityStatus);
}


/**
 *
 * @Name:   cliPrintPostInfo()
 *
 * @Description:    This CLI API prints the POST test status of switch
 *                  on-chip devices.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliPrintPostInfo( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    extern HALI_ECC_ERROR_TEST_INFO     gEccErrorTestInfo;
    extern HALI_ECC_ERROR_TEST_STATUS   gEccErrorTestStatus;
    U32                                 postStatusInfo = gFwBootInfo.PostStatus;
   #ifdef ATLAS2_CHECK_LATER
    U32                                 istwiChannel;
    U32                                 istwiChannelPostId;
    #endif
    BOOL                                internalRAMTestFailed = FALSE;

    if (!(CCR_SBR_POST_MEM_TEST_IS_ENABLED))
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "\r\n\n POST test not enabled to display status \n");
        return CLI_STATUS_FAILED;
    }

    fprintf(&(PtrSessionInfo->OutFileHandle),
            "%-45s",
            "\r\n\nPOST status of on-chip devices");

    fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n\n\n%s\r\n\n", gPtrCliPrintHeader);
    fprintf(&(PtrSessionInfo->OutFileHandle), "%-25s", "On-Chip Device");
    fprintf(&(PtrSessionInfo->OutFileHandle), " POST Status\r\n\n");

    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n\n", gPtrCliPrintHeader);

#ifdef ATLAS2_CHECK_LATER

    /* SMART Serial */

    fprintf(&(PtrSessionInfo->OutFileHandle), "%-25s:", "Smart Serial");

    if( (postStatusInfo & HALI_POST_STATUS_FAILED_SMART_SERIAL) )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Fail\r\n");
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "PASS\r\n");
    }
#endif
    /* Watchdog timer */

    fprintf(&(PtrSessionInfo->OutFileHandle), "%-25s:", "Watchdog Timer");
    if( (postStatusInfo & HALI_POST_STATUS_FAILED_WATCHDOG) )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Fail\r\n");
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "PASS\r\n");
    }

    /* Timer 1 */

    fprintf(&(PtrSessionInfo->OutFileHandle), "%-25s:", "Timer 1");
    if( (postStatusInfo & HALI_POST_STATUS_FAILED_TIMER1) )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Fail\r\n");
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "PASS\r\n");
    }

    /* Timer 2 */

    fprintf(&(PtrSessionInfo->OutFileHandle), "%-25s:", "Timer 2");
    if( (postStatusInfo & HALI_POST_STATUS_FAILED_TIMER2) )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Fail\r\n");
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "PASS\r\n");
    }

    /* Timer 3 */

    fprintf(&(PtrSessionInfo->OutFileHandle), "%-25s:", "Timer 3");
    if( (postStatusInfo & HALI_POST_STATUS_FAILED_TIMER3) )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Fail\r\n");
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "PASS\r\n");
    }

    /* Timer 4 */

    fprintf(&(PtrSessionInfo->OutFileHandle), "%-25s:", "Timer 4");
    if( (postStatusInfo & HALI_POST_STATUS_FAILED_TIMER4) )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Fail\r\n");
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "PASS\r\n");
    }
#ifdef ATLAS2_CHECK_LATER
    /* Interrupts */

    fprintf(&(PtrSessionInfo->OutFileHandle), "%-25s:", "Interrupt");
    if( (postStatusInfo & HALI_POST_STATUS_FAILED_INTERRUPT) )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Fail\r\n");
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "PASS\r\n");
    }

    /* PHY Loopback */

    fprintf(&(PtrSessionInfo->OutFileHandle), "%-25s:", "Phy Loopback");
    if( (postStatusInfo & HALI_POST_STATUS_FAILED_PHY_LOOPBACK) )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Fail\r\n");
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "PASS\r\n");
    }

    /* ISTWI */

    for( istwiChannel = 0; istwiChannel < HALI_ISTWI_MAX_NUMBER_OF_CHANNELS; istwiChannel++ )
    {
        istwiChannelPostId = (HALI_POST_STATUS_FAILED_ISTWI_CHANNEL_0 << istwiChannel);

        fprintf(&(PtrSessionInfo->OutFileHandle), "ISTWI Channel %02d         :", istwiChannel );
        if( postStatusInfo & istwiChannelPostId )
        {
            fprintf( &(PtrSessionInfo->OutFileHandle), "Fail\r\n" );
        }
        else
        {
            fprintf( &(PtrSessionInfo->OutFileHandle), "PASS\r\n" );
        }
    }

    /* TRNG */

    fprintf(&(PtrSessionInfo->OutFileHandle), "%-25s:", "True Random Num Generator");
    if( (postStatusInfo & HALI_POST_STATUS_FAILED_TRNG) )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Fail\r\n");
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "PASS\r\n");
    }
#endif
    /* IRAM */

    fprintf(&(PtrSessionInfo->OutFileHandle), "%-25s:", "Internal RAM Test");
    if( (gEccErrorTestStatus.u.Dword & TEST_INTERNAL_RAM_TEST_STATUS_BITS) == 0 )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "PASS\r\n");
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Fail\r\n");

        internalRAMTestFailed = TRUE;

#if 0    // TBD: Post for ECC will have to be addressed when Post is implemented
        /* Test for each bit and display result */

        if( gEccErrorTestStatus.u.Bits.SingleBitErrorBank0Status != 0 )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                "    Bank 0 Single Bit Error Count = %x\r\n",
                gEccErrorTestInfo.EccTestResults[ HALI_ECC_IMEM_SLICE_ID_0 ].SingleBitErrorCount);
        }

        if( gEccErrorTestStatus.u.Bits.DoubleBitErrorBank0Status != 0 )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                "    Bank 0 Double Bit Error Count = %x\r\n",
                gEccErrorTestInfo.EccTestResults[ HALI_ECC_IMEM_SLICE_ID_0 ].DoubleBitErrorCount );
        }

        if( gEccErrorTestStatus.u.Bits.SingleBitErrorBank1Status != 0 )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                "    Bank 1 Single Bit Error Count = %x\r\n",
                gEccErrorTestInfo.EccTestResults[ HALI_ECC_IMEM_SLICE_ID_1 ].SingleBitErrorCount);
        }

        if( gEccErrorTestStatus.u.Bits.DoubleBitErrorBank1Status != 0 )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                "    Bank 1 Double Bit Error Count = %x\r\n",
                gEccErrorTestInfo.EccTestResults[ HALI_ECC_IMEM_SLICE_ID_1 ].DoubleBitErrorCount );
        }

        if( (gEccErrorTestStatus.u.Bits.SingleBitErrorBank0Status != 0) ||
            (gEccErrorTestStatus.u.Bits.SingleBitErrorBank1Status != 0) )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                "    Total Single bit error count (Bank0 + Bank1) = %x\r\n",
                ( gEccErrorTestInfo.EccTestResults[ HALI_ECC_IMEM_SLICE_ID_0 ].SingleBitErrorCount +
                  gEccErrorTestInfo.EccTestResults[ HALI_ECC_IMEM_SLICE_ID_1 ].SingleBitErrorCount ));
        }

        if( (gEccErrorTestStatus.u.Bits.DoubleBitErrorBank0Status != 0) ||
            (gEccErrorTestStatus.u.Bits.DoubleBitErrorBank1Status != 0) )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                "    Total Double bit error count (Bank0 + Bank1) = %x\r\n",
                ( gEccErrorTestInfo.EccTestResults[ HALI_ECC_IMEM_SLICE_ID_0 ].DoubleBitErrorCount +
                  gEccErrorTestInfo.EccTestResults[ HALI_ECC_IMEM_SLICE_ID_1 ].DoubleBitErrorCount ));
        }
#endif
    }

    /* IRAM forced ECC */

    fprintf(&(PtrSessionInfo->OutFileHandle), "%-25s:", "Forced ECC Error Test");

    if( internalRAMTestFailed == TRUE )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "SKIPPED\r\n");
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "    Internal RAM test has failed\r\n");
    }
    else if (gEccErrorTestStatus.u.Bits.ForcedEccTestSkipped == TRUE){
        fprintf(&(PtrSessionInfo->OutFileHandle), "SKIPPED\r\n");
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "    Test was skipped due to internal logic.\r\n    Pre-existing ECC errors may exist. Check eccinfo.\r\n");
    }
    else if( (gEccErrorTestStatus.u.Dword & TEST_FORCED_ECC_ERROR_TEST_STATUS_BITS) == 0 )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "PASS\r\n");
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Fail\r\n");

        /* Test for each bit and display result */

        if( gEccErrorTestStatus.u.Bits.ForcedSingleBitErrorBank0Status != 0 )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                "    Failed for Slice 0 Single Bit Error\r\n" );
        }

        if( gEccErrorTestStatus.u.Bits.ForcedDoubleBitErrorBank0Status != 0 )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                "    Failed for Slice 0 Double Bit Error\r\n" );
        }

        if( gEccErrorTestStatus.u.Bits.ForcedSingleBitErrorBank1Status != 0 )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                "    Failed for Slice 1 Single Bit Error\r\n" );
        }

        if( gEccErrorTestStatus.u.Bits.ForcedDoubleBitErrorBank1Status != 0 )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                "    Failed for Slice 1 Double Bit Error\r\n" );
        }
    }
#ifdef ATLAS2_CHECK_LATER

    /* SXP Buffers */

    fprintf(&(PtrSessionInfo->OutFileHandle), "%-25s:", "SXP Port Buffers Test");
    if( (postStatusInfo & HALI_POST_STATUS_FAILED_SXP) )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Fail\r\n");
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "PASS\r\n");
    }

    #if ENABLE_FORWARD_LOOPBACK_POST
    /* Forward Loopback */
    fprintf(&(PtrSessionInfo->OutFileHandle), "%-25s:", "Forward Loopback Test");
    if( (postStatusInfo & HALI_POST_STATUS_FAILED_FORWARD_LOOPBACK) )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Fail\r\n");
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "PASS\r\n");
    }
    #endif
#endif
    fprintf( &(PtrSessionInfo->OutFileHandle), "\r\n%s\r\n", gPtrCliPrintHeader);

    return CLI_STATUS_SUCCESS;
}


/**
 *
 * @Name:   cliPrintMfgRevision()
 *
 * @Description:    This CLI API prints the Mfg page information like revision,product ID etc..
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliPrintMfgRevision( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    char        tmpStr[100];
    CLI_STATUS  cliStatus = CLI_STATUS_SUCCESS;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG    offsetRdFlag = {0};
    HALI_MFG_CONFIG_VERSION_INFORMATION mfgConfigVersionInfo;

    /* Read data from mfg region */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    if (haliCfgReadBuffered( HALI_CFG_MFG_REGION,
                             HALI_MFG_CONFIG_MFG_IMG_VER_ID,
                             offsetRdFlag,
                             (PU8)&mfgConfigVersionInfo,
                             sizeof(HALI_MFG_CONFIG_VERSION_INFORMATION),
                             NULL ) != HALI_CFG_SUCCESS )
    {
        cliStatus = CLI_STATUS_RD_MFG_FAILED;
    }
    else
    {
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "\r\n%s\r\n"
                 "Manufacturing Image Version Information\r\n"
                 "%s\r\n",
                 gPtrCliPrintHeader, gPtrCliPrintHeader );

        /* Product ID */
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "Product ID        : %d\r\n",
                 mfgConfigVersionInfo.ProductPlatformId.u.Bytes.ProductId );

        /* Platform ID */
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "Platform ID       : %d\r\n",
                 mfgConfigVersionInfo.ProductPlatformId.u.Bytes.PlatformId );

        /* Firmware Version */
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "Associated FW ver : %d:%d:%d:%d\r\n",
                 mfgConfigVersionInfo.FirmwareVersionId.u.Bytes.FwMajor,
                 mfgConfigVersionInfo.FirmwareVersionId.u.Bytes.FwMinor,
                 mfgConfigVersionInfo.FirmwareVersionId.u.Bytes.FwUnit,
                 mfgConfigVersionInfo.FirmwareVersionId.u.Bytes.FwDev );

        /* Manufacturing version */
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "Mfg Revision      : %d:%d:%d:%d\r\n",
                  mfgConfigVersionInfo.MfgPageVersionId.u.Bytes.MpMajor,
                  mfgConfigVersionInfo.MfgPageVersionId.u.Bytes.MpMinor,
                  mfgConfigVersionInfo.MfgPageVersionId.u.Bytes.Pmajor,
                  mfgConfigVersionInfo.MfgPageVersionId.u.Bytes.Pminor );

        /* Product name */
        memcpy( tmpStr, mfgConfigVersionInfo.ProductNameInfo,
                MFG_IMAGE_VERSION_INFO_PAGE_PRODUCT_ID_LEN );
        tmpStr[MFG_IMAGE_VERSION_INFO_PAGE_PRODUCT_ID_LEN] = '\0';
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "Product Name      : %s\r\n", tmpStr );

        /* Platform name */
        memcpy( tmpStr, mfgConfigVersionInfo.PlatformNameInfo,
                MFG_IMAGE_VERSION_INFO_PAGE_PLATFORM_ID_LEN );
        tmpStr[MFG_IMAGE_VERSION_INFO_PAGE_PLATFORM_ID_LEN] = '\0';
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "Platform Name     : %s\r\n", tmpStr );

        /* Timestamp */
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "Mfg image created : %02d/%02d/20%02d %d:%02d%s\r\n",
                 mfgConfigVersionInfo.TimeStampInfo.u.Bits.Month,
                 mfgConfigVersionInfo.TimeStampInfo.u.Bits.DayOfTheMonth,
                 mfgConfigVersionInfo.TimeStampInfo.u.Bits.CurrentYear,
                 (mfgConfigVersionInfo.TimeStampInfo.u.Bits.Hour > 12) ?
                   (mfgConfigVersionInfo.TimeStampInfo.u.Bits.Hour - 12) :
                   mfgConfigVersionInfo.TimeStampInfo.u.Bits.Hour,
                 mfgConfigVersionInfo.TimeStampInfo.u.Bits.Minutes,
                 (mfgConfigVersionInfo.TimeStampInfo.u.Bits.Hour > 12) ? "pm" : "am"
                 );

        fprintf( &(PtrSessionInfo->OutFileHandle), "%s\r\n\n", gPtrCliPrintHeader );
    }

    return cliStatus;
}


/**
 *
 * @Name:   cliReadRegShowRegisters()
 *
 * @Description:    This CLI API prints the  information about ARM registers
 *                  and Co Processor registers.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure
 * @param PtrArmRegs - ARM Processor Register structure pointer.
 *
 * @return result of command execution.
 *
 * @note  This infomation is specific to ARM 926 EJ-S and may not be applicable
 *        to other ARM processor core.
 *
 *****************************************************************************/
CLI_STATUS cliReadRegShowRegisters( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                    PTR_CLI_ARM_REGISTERS PtrArmRegs )
{
    if( PtrArmRegs )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "\r\n%s\n", gPtrCliPrintHeader);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "\r                 Processor Register Set\r\n");
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "              Registers          Values In Hex\r\n");
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "%s\r\n", gPtrCliPrintHeader);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "                   R4  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->Register4);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "                   R5  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->Register5);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "                   R6  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->Register6);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "                   R7  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->Register7);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "                   R8  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->Register8);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "                   R9  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->Register9);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "                  R10  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->Register10);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "                  R11  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->Register11);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "                  R12  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->Register12);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "                  R13  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->Register13);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "                  R14  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->Register14);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "                  R15  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->Register15);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "               Status  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->StatusRegister);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "%s\r\n", gPtrCliPrintHeader);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "\r                 Co-Processor Register Set\r\n");
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "              Registers          Values In Hex\r\n");
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "%s\r\n", gPtrCliPrintHeader);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "              ID Code  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->CPIDCodeReg);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "          Catche Type  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->CPCacheTypeReg);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "           TCM Status  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->CPTCMStatusReg);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "              Control  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->CPControlReg);

        fprintf(&(PtrSessionInfo->OutFileHandle),
            "    Data Fault Status  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->CPDataFaultStatusReg);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "   Inst. Fault Status  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->CPInstructionFaultStatusReg);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "   Data Fault Address  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->CPFaultAddressReg);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "  Inst. Fault Address  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->CPIFaultAddressReg);

        fprintf(&(PtrSessionInfo->OutFileHandle),
            "          Cycle Count  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->CPCycleCountReg);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "      Process ID FCSE  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->CPProcessIDFCSEReg);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "           Context ID  -    %5s0x%08x\r\n", " ",
                                            PtrArmRegs->CPContextIDReg);
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "%s\r\n", gPtrCliPrintHeader);
    }

    return CLI_STATUS_SUCCESS;
}


/**
 *
 * @Name:   cliReadReg()
 *
 * @Description: This function reads Processor and Co-processor Registers .
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliReadReg( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    PTR_CLI_ARM_REGISTERS   ptrArmRegs;

    ptrArmRegs = (PTR_CLI_ARM_REGISTERS)malloc(sizeof(CLI_ARM_REGISTERS));

    /* Read the ARM Processor register through assembly function.
     * Note - Ro register is used to store structure pointer address in calling
     *        function.
     */
    getArmReg(ptrArmRegs);
    cliReadRegShowRegisters(PtrSessionInfo, ptrArmRegs );
    free((void *)ptrArmRegs);

    return CLI_STATUS_SUCCESS;
}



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
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliLogString( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    HALI_LOG_ENTRY_STRING logString;
    char *ptrParsedString;
    LOG_STATUS status = LOG_STATUS_MEMORY_ALLOC_ERROR;
    U32 index, k;
    U32 openQuote = 0;
    BOOL foundQuote = FALSE;
    CLI_STATUS  cliStatus = CLI_STATUS_SUCCESS;
    BOOL invalidString = FALSE;
    BOOL invalidSyntax = FALSE;

    if (PtrSessionInfo->TokenInCmdRcd < 2)
    {
        /* Invalid number of arguments */
        return CLI_STATUS_INVALID_PARAM_NUM;
    }

    /* Create a buffer to hold the string. */
    ptrParsedString =
        (char *)malloc((CLI_MAX_CMD_LINE_LENGTH + 1) * sizeof(char));
    if( ptrParsedString != NULL )
    {
        memset(ptrParsedString, 0, CLI_MAX_CMD_LINE_LENGTH * sizeof(char));

        for( index = 0; index < CLI_MAX_CMD_LINE_LENGTH; index++ )
        {
            /* Parse the string looking for everything between the open and
             * close quotes.  The command parser stripped out spaces, so put
             * them back in.  Anything that is a NULL character between the
             * quotes is replaced with a space.
             */
            if( (openQuote > 0) &&
                (PtrSessionInfo->inputString[index] != '"') )
            {
                if( PtrSessionInfo->inputString[index] == '\0' )
                {
                    ptrParsedString[index - openQuote] = ' ';
                }
                else
                {
                    ptrParsedString[index - openQuote] =
                        PtrSessionInfo->inputString[index];
                }
            }
            else if( (openQuote == 0) &&
                     (PtrSessionInfo->inputString[index] == '"') )
            {
                openQuote = index + 1;

                for (k= strlen("log") + 1; k < index; k++)
                {
                    if (PtrSessionInfo->inputString[k] != ' ')
                    {
                        /* non-space stray tokens between the command and
                         * the quoted string argument */
                        invalidSyntax = TRUE;
                        break;
                    }
                }

                if (k < index)
                {
                    break;
                }
            }
            else if( (openQuote > 0) &&
                     (PtrSessionInfo->inputString[index] == '"') )
            {
                for (k = index + 1; k < CLI_MAX_CMD_LINE_LENGTH; k++)
                {
                    if ((PtrSessionInfo->inputString[k] != '\0') &&
                        (PtrSessionInfo->inputString[k] != ' '))
                    {
                        /* non-space trailing characters afer quoted string */
                        invalidSyntax = TRUE;
                        break;
                    }
                }
                if (k == CLI_MAX_CMD_LINE_LENGTH)
                {
                    foundQuote = TRUE;
                }
                break;
            }
        }

        if(foundQuote == TRUE)
        {
            if( (index - openQuote) < HALI_LOG_ENTRY_STRING_ARG_LEN )
            {
                /* Create the log entry and add it to the log. */
                if( haliLogCreateStringLogEntry(
                        &logString,
                        HALI_LOG_LOCALE_CLI,
                        HALI_LOG_CLASS_INFO,
                        ptrParsedString) == TRUE )
                {
                    status = haliLogAddEntry(&logString);
                }
            }
            else
            {
                /*Set flags to allow continuance through code without having to return here.*/
                status = LOG_STATUS_FAILED;
                invalidString = TRUE;
            }
        }

        free(ptrParsedString);
    }
    else
    {
        status = LOG_STATUS_MEMORY_ALLOC_ERROR;
    }

    if( status != LOG_STATUS_SUCCESS )
    {
        if (invalidSyntax == TRUE)
        {
            cliStatus = CLI_STATUS_INVALID_SYNTAX;
        }
        else if (foundQuote == FALSE)
        {
            cliStatus = CLI_STATUS_NO_QUOTES;
        }
        else if (invalidString == TRUE)
        {
            cliStatus = CLI_STATUS_INVALID_STRING;
        }
        else if (LOG_STATUS_DISABLED == status)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "Logging Disabled\r\n\n");
        }
        else
        {
            cliStatus = CLI_STATUS_LOG_ADD_ERR;
        }
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\n\n Log added\r\n");
    }

    return cliStatus;
}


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
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliLogShow( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    HALI_LOG_ENTRY_NONE logEntry;
    LOG_STATUS status;
    U8 decodeMode = FW_DECODE_NORMAL;
    U32 decodeSize = 0;
    void * ptrLogDecodeBuf = NULL;
    CLI_STATUS  cliStatus = CLI_STATUS_SUCCESS;
    U16 nextSequence = 0;

    /* Perform parameter validation */
    if ( PtrSessionInfo->PtrCmdParams[1] &&
         memcmp(PtrSessionInfo->PtrCmdParams[1], CLI_SHOWLOG_HEX,
                sizeof(CLI_SHOWLOG_HEX)) &&
         memcmp(PtrSessionInfo->PtrCmdParams[1], CLI_SHOWLOG_DETAIL,
                sizeof(CLI_SHOWLOG_DETAIL)) &&
         memcmp(PtrSessionInfo->PtrCmdParams[1], CLI_SHOWLOG_DEFAULT,
                sizeof(CLI_SHOWLOG_DEFAULT)) )
    {
        return CLI_STATUS_INVALID_PARAMETER;
    }

    /* Pull off the first entry to seed the while loop. Then loop throught the
     * entries until reaching the end of the list.
     */
    status = haliLogReadEntry(&logEntry, LOG_RECORD_FIRST, 0);

    if (LOG_STATUS_DISABLED == status)
    {
         fprintf(&(PtrSessionInfo->OutFileHandle), "Logging Disabled\r\n\n");
         return cliStatus;
    }

    ptrLogDecodeBuf = calloc( 1, MAX_LOG_ENTRY_DECODE_SIZE);
    if( ptrLogDecodeBuf != NULL )
    {
        while( (status == LOG_STATUS_SUCCESS) ||
               (status == LOG_STATUS_NO_MORE_ITEMS) )
        {
            nextSequence = logEntry.LogEntryHeader.LogSequence + 1;
            /* Sanity check - make sure that the qualifier is not 0xFFFF. */
            if( logEntry.LogEntryHeader.LogEntryQualifier !=
                    HALI_LOG_ENTRY_QUAL_UNUSED )
            {
                /* If this is an LSI string log, then it can be decoded.  All
                 * other logs are printed in hex format.
                 */
                if( (logEntry.LogEntryHeader.LogEntryQualifier ==
                            HALI_LOG_ENTRY_QUAL_BRCM_LOG_ENTRY) )
                {

                    if( PtrSessionInfo->PtrCmdParams[1] &&
                                !memcmp(PtrSessionInfo->PtrCmdParams[1], CLI_SHOWLOG_HEX,
                                         sizeof(CLI_SHOWLOG_HEX) ) )
                    {
                        decodeMode = FW_DECODE_HEX;
                    }
                    else if( PtrSessionInfo->PtrCmdParams[1] &&
                                !memcmp(PtrSessionInfo->PtrCmdParams[1], CLI_SHOWLOG_DETAIL,
                                         sizeof(CLI_SHOWLOG_DETAIL) ))
                    {
                        decodeMode = FW_DECODE_DETAIL;
                    }
                    decodeSize = fwLogDecodeEntry(ptrLogDecodeBuf, (PU8)&logEntry, decodeMode );
                    if( decodeSize > 0 )
                    {
                         fprintf(&(PtrSessionInfo->OutFileHandle),"%s",
                            (char *)ptrLogDecodeBuf);
                    }
                }/* Decoding for LSI qualified entries */
            }

            /* If the status is no more items, that entry was OK, but the next one
             * isn't, so break out of the loop.
             */
            if( status == LOG_STATUS_NO_MORE_ITEMS )
            {
                break;
            }
            status = haliLogReadEntry(&logEntry, LOG_RECORD_NEXT,
                                      logEntry.LogEntryHeader.LogSequence);

            /* Make sure that this is the expected log.  If the log region
             * being read is changed and an unexpected log is returned,
             * stop and return read error.
             */
            if( logEntry.LogEntryHeader.LogSequence != nextSequence )
            {
                cliStatus = CLI_STATUS_RD_LOG_ERROR;
                break;
            }
        }

        if( ( status != LOG_STATUS_NO_MORE_ITEMS ) &&
            ( status != LOG_STATUS_REGION_EMPTY ) )
        {
            cliStatus = CLI_STATUS_RD_LOG_ERROR;
        }

        free(ptrLogDecodeBuf);
    }
    else
    {
        cliStatus = CLI_STATUS_INSUFF_MEM;
    }

    return cliStatus;
}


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
CLI_STATUS cliLogClear( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    LOG_STATUS status;
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    /* Let the HALI do the work of clearing the logs. */
    status = haliLogClearLogs();

    if (status == LOG_STATUS_DISABLED)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Logging Disabled\r\n\n");
    }
    else if( status != LOG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Clear log..... Error %d\r\n\n", status);
        cliStatus = CLI_STATUS_CLR_LOG_ERR;
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Clear log..... Done\r\n\n");
    }

    return cliStatus;
}


/**
 *
 * @Name:   cliPrintFwRevision()
 *
 * @param PtrFileHandle File Handle pointer to the IO file.
 * @param FwRegion - The region number of the firmware.
 * @param PtrImageName - The "name" of the image being displayed.
 *
 * @Description: This function displays revision information for a single
 *               firmware image.
 *
 * @return result of command execution.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
static CLI_STATUS cliPrintFwRevision( FILE *PtrFileHandle,
                                      U32 FwRegion,
                                      const char *PtrImageName )
{
    U8 *ptrBaseAddress;
    FW_HEADER          fwHeader;
    FW_ADDITIONAL_INFO fwAdditionalInfo;
    char temp[ FW_NAME_LENGTH + 1 ];
    U32 regionSize = haliFlashGetRegionSize(FwRegion);
    BOOL invalidPlatformName = FALSE;
    BOOL invalidVersionName = FALSE;
    BOOL invalidFwHeader = FALSE;

    ptrBaseAddress = (U8*)haliFlashGetRegionAddress(FwRegion);
    if( ptrBaseAddress != (U8*)HALI_FLASH_INVALID_REGION_ADDRESS )
    {
        /* Copy FW header out of flash then access it */
        haliFlashLock( HALI_FLASH_ACCESS_READ );
        memcpy( &fwHeader, ptrBaseAddress, sizeof(FW_HEADER) );
        haliFlashUnlock( HALI_FLASH_ACCESS_READ );

        /* Validate the image prior to accessing potentially out of range fields */
        /* Validate the firmware header signature */
        if( ( fwHeader.Signature0 != MPI_FW_HEADER_SIGNATURE_0  ) ||
            ( fwHeader.Signature1 != MPI_FW_HEADER_SIGNATURE_1  ) ||
            ( fwHeader.Signature2 != MPI_FW_HEADER_SIGNATURE_2  ) )
        {
            invalidFwHeader = TRUE;
        }
        /* Check if the image length does not exceed the region size */
        else if( ( 0 != regionSize ) && ( fwHeader.FwImageSize > regionSize ))
        {
            invalidFwHeader = TRUE;
        }

        fprintf(PtrFileHandle, "%s: ", PtrImageName);
        if ( invalidFwHeader )
        {
            fprintf(PtrFileHandle, "<INVALID>\r\n");
            return CLI_STATUS_FAILED;
        }

        fprintf(PtrFileHandle, "\r\n  Revision: %d.%d.%d.%d\r\n",
                fwHeader.FWVersion.Struct.Major,
                fwHeader.FWVersion.Struct.Minor,
                fwHeader.FWVersion.Struct.Unit,
                fwHeader.FWVersion.Struct.Dev);

        if( fwHeader.AdditionalFWInfoOffset >= regionSize )
        {
            /*
             * AdditionalFWInfoOffset is greater than region size. It could be
             * because of a corrupt image or no image or an older firmware image
             * in which Additional FW Info is not available.
             */
            invalidPlatformName = TRUE;
            invalidVersionName = TRUE;
        }
        else
        {
            /* Copy additional info out of flash then access it. */
            haliFlashLock( HALI_FLASH_ACCESS_READ );
            memcpy( &fwAdditionalInfo,
                    (ptrBaseAddress + fwHeader.AdditionalFWInfoOffset),
                    sizeof(FW_ADDITIONAL_INFO) );
            haliFlashUnlock( HALI_FLASH_ACCESS_READ );

            /*
             * Copy the string data into a local array in case the flash region is
             * erased. An extra byte is added to the temporary array so that its
             * guaranteed to be null terminated.
             */
            if( fwAdditionalInfo.VendorName.Signature == FW_HEADER_WHAT_SIGNATURE )
            {
                memset(temp, 0, sizeof(temp));
                strncpy(temp, (char *)fwAdditionalInfo.VendorName.Name,
                              sizeof(fwAdditionalInfo.VendorName.Name) );
                fprintf(PtrFileHandle, "  Platform: %s\r\n", temp);
            }
            else
            {
                invalidPlatformName = TRUE;
            }

            if( (fwHeader.AdditionalFWInfoOffset != 0xFFFFFFFF) &&
                (fwAdditionalInfo.VersionName.Signature == FW_HEADER_WHAT_SIGNATURE) )
            {
                memset(temp, 0, sizeof(temp));
                strncpy(temp, (char *)fwAdditionalInfo.VersionName.Name,
                              sizeof(fwAdditionalInfo.VersionName.Name) );
                fprintf(PtrFileHandle, "  Build   : %s\r\n", temp);
            }
            else
            {
                invalidVersionName = TRUE;
            }

            if( invalidPlatformName == TRUE )
            {
                fprintf(PtrFileHandle, "  Platform: <N/A>\r\n");
            }

            if( invalidVersionName == TRUE )
            {
                fprintf(PtrFileHandle, "  Build   : <N/A>\r\n");
            }

            fprintf(PtrFileHandle, "  Family  : %04Xh   OEM Family: %04Xh\r\n\n",
                    fwHeader.FwFamily, fwHeader.OEMFamily);
        }
    }
    else
    {
        fprintf(PtrFileHandle, "\r\n  Error: Failed to get %s address!\r\n",
                PtrImageName);
    }

    return CLI_STATUS_SUCCESS;
}


/**
 *
 * @Name:   cliPrintHwRevision()
 *
 * @Description: This function displays revision information for
 *             the hardware.
 *
 * @param PtrFileHandle File Handle pointer to the IO file.
 *        Compact - compact format of output
 *
 * @return result of command execution.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
CLI_STATUS cliPrintHwRevision( FILE *PtrFileHandle, BOOL Compact )
{
    U8   index;
    char tmpStr[100];
    PMG_SWITCH_PROP swProp;
    HALI_UNIQUE_SILICON_ID siliconID;
    HALI_MFG_CONFIG_MFG_INFO mfgConfigInfo;

    if (oemGetManufacturingInfoPage( &mfgConfigInfo, sizeof(mfgConfigInfo) ) != HALI_CFG_SUCCESS )
    {
        return CLI_STATUS_READ_CFG_ERR;
    }

    fprintf( PtrFileHandle, "\r\n" );
    if (! Compact)
    {
        fprintf( PtrFileHandle,
                 "%s\r\n"
                 "Hardware Information\r\n"
                 "%s\r\n\n",
                 gPtrCliPrintHeader, gPtrCliPrintHeader );
    }

    /* Vendor ID */
    memcpy( tmpStr, mfgConfigInfo.VendorID, HALI_MFG_CONFIG_VENDOR_ID_LEN );
    tmpStr[HALI_MFG_CONFIG_VENDOR_ID_LEN] = '\0';
    fprintf( PtrFileHandle, "Vendor ID       : %s\r\n", tmpStr );

    /* Product ID */
    memcpy( tmpStr, mfgConfigInfo.ProductID, HALI_MFG_CONFIG_PRODUCT_ID_LEN );
    tmpStr[HALI_MFG_CONFIG_PRODUCT_ID_LEN] = '\0';
    fprintf( PtrFileHandle, "Product ID      : %s ", tmpStr);

    /* Product revision level */
    memcpy( tmpStr, (U8*)&mfgConfigInfo.ProductRevLevel, sizeof(U32) );
    tmpStr[sizeof(U32)] = '\0';
    fprintf( PtrFileHandle, "Rev: %s\r\n", tmpStr );

    /* Get switch properties */
    if( pmgiQuerySwitchProp( &swProp ) != PMG_STATUS_SUCCESS )
    {
        fprintf(PtrFileHandle,
                "ERROR: Failed to get switch properties\r\n");
        return CLI_STATUS_FAILED;
    }

    fprintf( PtrFileHandle, "Switch          : PEX%s %02X (%X lane, %s part)\r\n",
             (swProp.ChipType == PCI_DEVICE_ID_PEX89000_HLC) ? "89000 HLC" :
               (swProp.ChipType == PCI_DEVICE_ID_PEX89000_LLC) ? "89000 LLC" : "???",
             swProp.ChipRev,
             swProp.ChipID,
             (haliRegsAccessSecBootIsEnabled() == TRUE) ? "Secure" : "Non-Secure" );

    /* Print unique silicon ID */
    haliRegsAccessGetSiliconID( &siliconID );
    fprintf( PtrFileHandle, "Unique 72-bit ID: %02X-%08X-%08X\r\n",
             siliconID.SiliconIdComponent_Byte8,
             siliconID.SiliconIdComponent_DW1,
             siliconID.SiliconIdComponent_DW0 );

    /* Vendor specific data */
    if (! Compact)
    {
        fprintf( PtrFileHandle, "Vendor Specific : " );
        for ( index = 0; index < HALI_MFG_CONFIG_VENDOR_SPECIFIC_LEN; index++ )
        {
            fprintf( PtrFileHandle, "%02X", mfgConfigInfo.VendorSpecific[index] );
        }
        fprintf( PtrFileHandle, "\r\n" );
    }

    return CLI_STATUS_SUCCESS;
}


/**
 *
 * @Name:   cliAddTrace()
 *
 * @Description:    This CLI API adds a trace to the buffer.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliAddTrace( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U32 traceParam = 0;
    U8  invalidChar = 0;
    U8  retVal = 0;
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    HALI_TRACE_CAPTURE traceCaptureState;

    /* Get the trace number. */
    retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%x%c",
                                     &traceParam, &invalidChar);
    if( retVal == 1 )
    {
        /* This trace is added at the highest level so that it cannot be
         * masked.
         */
        FW_TRACE1_MACRO(HALI_TRACE_SEVERITY_ERROR,
                        FW_TRACE_STR_CLI,
                        FW_TRACE_MASK_GENERAL,
                        traceParam);

        /* Check the current status of trace capture and display the message
         * accordingly.
         */
        traceCaptureState = haliTraceGetCaptureState();
        if( haliTraceIsRunningMacro( traceCaptureState ))
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "\r\n\n Trace added\r\n");
        }
        else
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "\r\n\n Trace capture is paused. Trace not added.\r\n");
        }
    }
    else
    {
        cliStatus = CLI_STATUS_ENTER_HEX;
    }
    return cliStatus;
}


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
CLI_STATUS cliShowTrace( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    BOOL status = FALSE;
    U8  invalidChar = 0;
    U32 size;
    PU32 ptrBuffer;
    U32 offset = 0;
    U32 remaining;
    U8 startingOffset = 0;
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    U8  retVal;

    U32 printHeadEntries = FALSE;
    U32 printTailEntries = FALSE;
    /* The number of non timestamp trace entries currently in the trace buffer. */
    U32 traceEntryCount;
    /* The specified number of entries to print, either from the beginning
     * or the end of the trace buffer.
     */
    U32 numberToPrint;
    /* Only the first headPrintLimit entries will be displayed. */
    U32 headPrintLimit;
    /* Only the last traceEntryCount - traceSkipCount entries will be displayed. */
    U32 traceSkipCount;

    /* Must be an even number of DWORDs */
    U16 blockSize = CLI_SHOW_TRACE_BLOCK_SIZE;
    /* The memory that will be used for reading the trace buffer.  It is
     * allocated on the stack so that this command will work from the fault
     * CLI.  It is important to conserve memory on the stack because of this
     * buffer.  Even if redefined to use external memory, U16 counters are
     * used, so the buffer can be no bigger than ~64 KB.
     */
    U8 bufferMemory[CLI_SHOW_TRACE_BLOCK_SIZE + CLI_SHOW_TRACE_MAX_ENTRY_SIZE];

    /* The length of buffer to print. */
    U16 bufferValidLen;

    /* The length of buffer to read.  This can be different than
     * bufferValidLen because bufferValidLen includes leftovers from the last
     * read.
     */
    U16 bufferReadLen;

    /* Parse command arguments */
    if( PtrSessionInfo->TokenInCmdRcd > 3 )
    {
        cliStatus = CLI_STATUS_INVALID_SYNTAX;
    }
    /* Check for optional arguments */
    else if( PtrSessionInfo->TokenInCmdRcd > 1 )
    {
        if( !strncmp( (const char *)PtrSessionInfo->PtrCmdParams[1],
                      sPtrShowTraceCmdHead, CLI_MAX_TOKEN_LENGTH ) )
        {
            printHeadEntries = TRUE;
        }
        else if( !strncmp( (const char *)PtrSessionInfo->PtrCmdParams[1],
                           sPtrShowTraceCmdTail, CLI_MAX_TOKEN_LENGTH ) )
        {
            printTailEntries = TRUE;
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_SYNTAX;
        }

        /* Check for the print limit argument */
        if( ( cliStatus == CLI_STATUS_SUCCESS ) &&
            ( PtrSessionInfo->TokenInCmdRcd == 3 ) )
        {
            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                             &numberToPrint, &invalidChar);
            if( retVal != 1 )
            {
                cliStatus = CLI_STATUS_INVALID_SYNTAX;
            }
        }
        else
        {
            numberToPrint = CLI_SHOW_TRACE_DEFAULT_PRINT_LIMIT;
        }
    }

    /* Assign a pointer to the allocated memory. */
    ptrBuffer = (PU32)bufferMemory;

    if( ( cliStatus == CLI_STATUS_SUCCESS ) && ( ptrBuffer != NULL ) )
    {
        /* Figure out how big the buffer is. */
        status = haliTraceGetBufferParameters( &size, TRUE );

        if( status == TRUE )
        {
            /* Grab the trace mutex to ensure exclusive access. */
            status = haliTraceGetTraceBufferLock();
            if( status == TRUE )
            {
                /* Set entry printing limits - default case is no skipping
                 * and printing every trace entry.
                 */
                traceSkipCount = 0;
                /* The smallest trace entries are a dword, so the most entries
                 * that can fit in the buffer is its size in dwords.
                 */
                headPrintLimit = BYTES_TO_DWORDS( size );
                if( printHeadEntries )
                {
                    headPrintLimit = numberToPrint;
                }
                if( printTailEntries )
                {
                    /* Get the total number of non timestamp trace entries
                     * in order to calculate how many come before the last
                     * numberToPrint entries.
                     */
                    traceEntryCount = haliTraceGetEntryCount( );
                    traceSkipCount = ( traceEntryCount > numberToPrint ) ?
                        ( traceEntryCount - numberToPrint ) : 0;
                }

                remaining = size;

                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\nTrace Buffer:\r\n");

                /* Read the entire trace buffer and print the specified trace
                 * entries from the buffer.
                 */
                while( (status == TRUE) && remaining )
                {
                    /* Figure out how much data to read.  The buffer can
                     * support the minimum of the remaining bytes in the
                     * local buffer or the remaining bytes in the
                     * trace buffer.
                     */
                    bufferReadLen = MIN(
                        blockSize - (startingOffset * sizeof(U32)),
                        remaining);

                    /* Clear the buffer so old trace info doesn't get stuck on
                     * the last read.
                     */
                    memset(ptrBuffer + startingOffset, 0, bufferReadLen);

                    /* Read the next 1024 bytes of the buffer. */
                    status = haliTraceCopyBuffer(ptrBuffer + startingOffset,
                                                 offset,
                                                 bufferReadLen,
                                                 TRUE);
                    /* Figure out how much of the buffer is valid, either the
                     * max + the leftover, or the bytes remaining.
                     */
                    bufferValidLen =
                        bufferReadLen + (sizeof(U32) * startingOffset);

                    if( status == TRUE )
                    {
                        PU32 ptrTemp;
                        startingOffset = cliPrintTraceBufferSection(
                            PtrSessionInfo, ptrBuffer, bufferValidLen,
                            &headPrintLimit, &traceSkipCount );

                        /* Copy the leftover bytes to the beginning of the
                         * buffer.
                         */
                        ptrTemp = &ptrBuffer[bufferValidLen / sizeof(U32)] -
                                  startingOffset;
                        memcpy(ptrBuffer,
                               ptrTemp,
                               startingOffset * sizeof(U32));

                        /* Decrement the valid buffer length safely. */
                        if( remaining >= bufferReadLen )
                        {
                            remaining -= bufferReadLen;
                        }
                        else
                        {
                            remaining = 0;
                        }
                        offset += bufferReadLen;
                    }
                }
                haliTraceReleaseTraceBufferLock();
            }

            /* Display the current status of trace capture after displaying all
             * traces.
             */
            cliPrintTraceCaptureState( PtrSessionInfo );
        }
    }

    if( ( cliStatus == CLI_STATUS_SUCCESS ) && ( status == FALSE ) )
    {
        cliStatus = CLI_STATUS_TRACE_ERR;
    }
    return cliStatus;
}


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
 *****************************************************************************/
CLI_STATUS cliClearTrace( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    fprintf(&(PtrSessionInfo->OutFileHandle), "Clear trace..... ");
    if( haliTraceClearTrace() != TRUE)
    {
        cliStatus = CLI_STATUS_CLEAR_TRACE_ERR;
    }
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n\n",
            (cliStatus == CLI_STATUS_SUCCESS) ? "Done" : "Error");
    return cliStatus;
}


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
CLI_STATUS cliTraceSeverity( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U32 traceSev = 0;
    U8  invalidChar = 0;
    U8  retVal = 0;
    CLI_STATUS  cliStatus = CLI_STATUS_SUCCESS;

    if(PtrSessionInfo->TokenInCmdRcd > 1 )
    {
        /* Get the severity. */
        retVal = sscanf(
            (const char *)PtrSessionInfo->PtrCmdParams[1],
            "%d%c",
            &traceSev,
            &invalidChar
        );

        if( retVal == 0 )
        {
            /* To differntiate between tracesev with invalid parameter and no parameter
        * no parameter, print current setting and return; invalid parameter like abc,
        * return invalid parameter*/
            cliStatus = CLI_STATUS_TRACE_VALID_RANGE;

            /* only print the current setting and return */
            /* cliStatus is already set to succes */
        }
        else if( retVal == 1 )
        {
            /* Keep the user safe from a bad value.  Since it is an unsigned int,
        * it has to be greater than or equal to 0.
        * checking the tokens rcvd so we throw invalid error when more
        * than one parameter is entered "tracesev 1 2 3",etc
        */
            if( traceSev <= HALI_TRACE_SEVERITY_ERROR &&
                PtrSessionInfo->TokenInCmdRcd == 2 )
            {
                FW_TRACE1_MACRO(
                    HALI_TRACE_SEVERITY_ERROR,
                    FW_TRACE_STR_SEV_LEVEL,
                    FW_TRACE_MASK_GENERAL,
                    traceSev
                );

                /* Update the severity threshold */
                haliTraceSetSeverityThreshold(traceSev);
            }
            else
            {
                cliStatus = CLI_STATUS_TRACE_VALID_RANGE;
            }
        }
        else
        {
            cliStatus = CLI_STATUS_TRACE_VALID_RANGE;
        }
    }

    traceSev = haliTraceGetSeverityThreshold();
    fprintf(&(PtrSessionInfo->OutFileHandle),
            "Trace Severity Level: %s\r\n",
            (traceSev == HALI_TRACE_SEVERITY_DEBUG) ? "DEBUG" :
              (traceSev == HALI_TRACE_SEVERITY_INFO) ? "INFO" :
              (traceSev == HALI_TRACE_SEVERITY_WARNING) ? "WARNING" :
              (traceSev == HALI_TRACE_SEVERITY_ERROR) ? "ERROR" : "UNKNOWN"
            );

    return cliStatus;
}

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
CLI_STATUS cliSetHealthCfg( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    SM_API_INTF_CMD_REQ smApiIntfCmdReq                 = {0};
    PTR_SMAPI_CMD_SET_HEALTH_CFG_REQ ptrSetHealthCfgReq = NULL;
    CLI_STATUS  cliStatus                               = CLI_STATUS_SUCCESS;
    U8 invalidChar                                      = 0;
    U8 retVal                                           = 0;
    U32 holder                                          = 0;

    if( (PtrSessionInfo->TokenInCmdRcd >= 4) &&
        (PtrSessionInfo->TokenInCmdRcd < 6) )
    {
        // Call smApi here
        smApiIntfCmdReq.CliDebug = TRUE;

        // No transport header needed for CLI
        smApiIntfCmdReq.TransRspHdrLenBytes = smApiIntfCmdReq.TransMaxPayloadBytes = 0;
        smApiIntfCmdReq.smApiSendRspCbFunc = NULL;
        smApiIntfCmdReq.Context = 0;
        smApiIntfCmdReq.CmdId = SMAPI_CMD_SET_HEALTH_CFG_PAGE;
        smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_CMD_SET_HEALTH_CFG_REQ);

        ptrSetHealthCfgReq = (PTR_SMAPI_CMD_SET_HEALTH_CFG_REQ)haliMalloc(
            HALI_MEMORY_ID_IMEM, sizeof(SMAPI_CMD_SET_HEALTH_CFG_REQ));
        if ( ptrSetHealthCfgReq == NULL )
        {
            return CLI_STATUS_INSUFF_MEM;
        }

        memset(ptrSetHealthCfgReq, 0, sizeof(SMAPI_CMD_SET_HEALTH_CFG_REQ));

        retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[1], "%u%c",
                    &holder, &invalidChar );
        if (retVal != 1)
        {
            haliFree(ptrSetHealthCfgReq);
            return CLI_STATUS_INVALID_PARAMETER;
        }
        ptrSetHealthCfgReq->SetOption = (U8)holder;

        retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[2], "%u%c",
                    &holder, &invalidChar );
        if ( (retVal != 1) ||
             (holder < 1)  ||
             (holder > 3) )
        {
            haliFree(ptrSetHealthCfgReq);
            return CLI_STATUS_INVALID_PARAMETER;
        }
        ptrSetHealthCfgReq->UpdateOption = (U8)holder;

        retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[3], "%u%c",
                    &holder, &invalidChar );
        if (retVal != 1)
        {
            haliFree(ptrSetHealthCfgReq);
            return CLI_STATUS_INVALID_PARAMETER;
        }
        ptrSetHealthCfgReq->Arg0 = (U8)holder;

        if ( (ptrSetHealthCfgReq->SetOption == 0) &&
             (PtrSessionInfo->TokenInCmdRcd != 4) )
        {
            haliFree(ptrSetHealthCfgReq);
            return CLI_STATUS_INVALID_PARAM_NUM;
        }
        else if (ptrSetHealthCfgReq->SetOption == 1 )
        {
            if ( PtrSessionInfo->TokenInCmdRcd != 5 )
            {
                haliFree(ptrSetHealthCfgReq);
                return CLI_STATUS_INVALID_PARAM_NUM;
            }
            else
            {
                retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[4], "%x%c",
                        &ptrSetHealthCfgReq->Arg1, &invalidChar );
                if (retVal != 1)
                {
                    haliFree(ptrSetHealthCfgReq);
                    return CLI_STATUS_INVALID_PARAMETER;
                }
            }
        }

        smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrSetHealthCfgReq);
        haliFree(ptrSetHealthCfgReq);
    }
    else
    {
        cliStatus = CLI_STATUS_INVALID_PARAM_NUM;
    }

    return cliStatus;
}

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
CLI_STATUS cliGetHealthCfg( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    SM_API_INTF_CMD_REQ smApiIntfCmdReq                 = {0};
    PTR_SMAPI_CMD_GET_HEALTH_CFG_REQ ptrGetHealthCfgReq = NULL;
    CLI_STATUS  cliStatus                               = CLI_STATUS_SUCCESS;
    U32  holder                                         = 0;
    char invalidChar                                    = 0;
    U8   retVal                                         = 0;

    if ( (PtrSessionInfo->TokenInCmdRcd >= 2) &&
         (PtrSessionInfo->TokenInCmdRcd < 4) )
    {
        // Call smApi here
        smApiIntfCmdReq.CliDebug = TRUE;

        // No transport header needed for CLI
        smApiIntfCmdReq.TransRspHdrLenBytes = smApiIntfCmdReq.TransMaxPayloadBytes = 0;
        smApiIntfCmdReq.smApiSendRspCbFunc = NULL;
        smApiIntfCmdReq.Context = 0;
        smApiIntfCmdReq.CmdId = SMAPI_CMD_GET_HEALTH_CFG_PAGE;
        smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_CMD_GET_HEALTH_CFG_REQ);

        ptrGetHealthCfgReq = (PTR_SMAPI_CMD_GET_HEALTH_CFG_REQ)haliMalloc(
            HALI_MEMORY_ID_IMEM, sizeof(SMAPI_CMD_GET_HEALTH_CFG_REQ));
        if ( ptrGetHealthCfgReq == NULL )
        {
            return CLI_STATUS_INSUFF_MEM;
        }

        memset(ptrGetHealthCfgReq, 0, sizeof(SMAPI_CMD_GET_HEALTH_CFG_REQ));

        retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[1], "%u%c",
                    &holder, &invalidChar );
        if (retVal != 1)
        {
            haliFree(ptrGetHealthCfgReq);
            return CLI_STATUS_INVALID_PARAMETER;
        }
        ptrGetHealthCfgReq->GetOption = (U8)holder;

        if ( ( ptrGetHealthCfgReq->GetOption == 0) &&
             (PtrSessionInfo->TokenInCmdRcd != 2) )
        {
            haliFree(ptrGetHealthCfgReq);
            return CLI_STATUS_INVALID_PARAM_NUM;
        }
        else if (ptrGetHealthCfgReq->GetOption == 1 )
        {
            if ( PtrSessionInfo->TokenInCmdRcd != 3 )
            {
                haliFree(ptrGetHealthCfgReq);
                return CLI_STATUS_INVALID_PARAM_NUM;
            }
            else
            {
                retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[2], "%u%c",
                       &holder, &invalidChar );
                if (retVal != 1)
                {
                    haliFree(ptrGetHealthCfgReq);
                    return CLI_STATUS_INVALID_PARAMETER;
                }
                ptrGetHealthCfgReq->Arg0 = (U8)holder;
            }
        }

        smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrGetHealthCfgReq);
        haliFree(ptrGetHealthCfgReq);
    }
    else
    {
        cliStatus = CLI_STATUS_INVALID_PARAM_NUM;
    }

    return cliStatus;
}

/**
 *
 * @Name:   cliTraceMask()
 *
 * @Description: This command will allow the user to set the current trace
 *               mask.  It will optionally update the trace mask stored in the
 *               config health config page as well.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return #CLI_STATUS_SUCCESS on success or a CLI_STATUS error code otherwise
 *
 *****************************************************************************/
CLI_STATUS cliTraceMask( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U8   traceSubsys;
    U32 *ptrSubsysMask;
    U32  retVal;
    U32  pageLength;
    U64  traceMask;
    char invalidChar;
    BOOL updateConfigPage = FALSE;
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    HALI_MFG_CONFIG_HEALTH *ptrConfigHealth = NULL;
    HALI_CFG_USER_PAGE *ptrUserPage = NULL;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};


    /* Verify max parameters */
    if( PtrSessionInfo->TokenInCmdRcd > 4 )
    {
        cliStatus = CLI_STATUS_INVALID_PARAMETER;
    }

    /* If 3rd parameter exists & is a 'y', then updating the underlying config page */
    if( PtrSessionInfo->TokenInCmdRcd == 4 )
    {
        if( !strncasecmp( (const char *)PtrSessionInfo->PtrCmdParams[3],
                          "y", CLI_TRACEMASK_MAX_TKN) )
        {
            /* Updating config page so read current one */
            pageLength = sizeof(HALI_MFG_CONFIG_HEALTH) +
                         sizeof(HALI_CFG_PAGE_VISIBLE_HEADER);

            ptrUserPage = haliMalloc( HALI_MEMORY_ID_IMEM, pageLength );
            if( ptrUserPage == NULL )
            {
                cliStatus = CLI_STATUS_RD_MFG_FAILED;
            }
            else
            {
                /* Read current page */
                offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR;

                if( haliCfgReadBuffered(
                        HALI_CFG_ANY_REGION,
                        HALI_MFG_CONFIG_HEALTH_ID,
                        offsetRdFlag,
                        (PU8)ptrUserPage,
                        pageLength,
                        NULL ) != HALI_CFG_SUCCESS )
                {
                    cliStatus = CLI_STATUS_RD_MFG_FAILED;
                }
                else
                {
                    ptrConfigHealth = (PTR_HALI_MFG_CONFIG_HEALTH)&ptrUserPage->PageData;

                    /* Flag to update and indicate everything is valid */
                    updateConfigPage = TRUE;
                }
            }
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }
    }

    /* Handle 1-3 parameters */
    if( (cliStatus == CLI_STATUS_SUCCESS) &&
        (PtrSessionInfo->TokenInCmdRcd >= 2) )
    {
        /* Verify param 1 is a valid subsystem */
        if( !strncasecmp( (const char *)PtrSessionInfo->PtrCmdParams[1],
                          "hali", CLI_TRACEMASK_MAX_TKN) )
        {
            traceSubsys   = HALI_PRINT_SUBSYS_HALI;
            ptrSubsysMask = &ptrConfigHealth->TracingSettings.HaliTraceMask;
        }
        else if( !strncasecmp( (const char *)PtrSessionInfo->PtrCmdParams[1],
                               "fwcore", CLI_TRACEMASK_MAX_TKN) )
        {
            traceSubsys   = HALI_PRINT_SUBSYS_FW_CORE;
            ptrSubsysMask = &ptrConfigHealth->TracingSettings.FwCoreTraceMask;
        }
        else if( !strncasecmp( (const char *)PtrSessionInfo->PtrCmdParams[1],
                               "ses", CLI_TRACEMASK_MAX_TKN) )
        {
            traceSubsys   = HALI_PRINT_SUBSYS_SES;
            ptrSubsysMask = &ptrConfigHealth->TracingSettings.SesTraceMask;
        }
        else if( !strncasecmp( (const char *)PtrSessionInfo->PtrCmdParams[1],
                               "pmg", CLI_TRACEMASK_MAX_TKN) )
        {
            traceSubsys   = HALI_PRINT_SUBSYS_PMG;
            ptrSubsysMask = &ptrConfigHealth->TracingSettings.PmgTraceMask;
        }
        else if( !strncasecmp( (const char *)PtrSessionInfo->PtrCmdParams[1],
                               "bpl", CLI_TRACEMASK_MAX_TKN) )
        {
            traceSubsys   = HALI_PRINT_SUBSYS_BPL;
            ptrSubsysMask = &ptrConfigHealth->TracingSettings.BplTraceMask;
        }
        else if( !strncasecmp( (const char *)PtrSessionInfo->PtrCmdParams[1],
                               "oem", CLI_TRACEMASK_MAX_TKN) )
        {
            traceSubsys   = HALI_PRINT_SUBSYS_OEM;
            ptrSubsysMask = &ptrConfigHealth->TracingSettings.OemTraceMask;
        }
        else if( !strncasecmp( (const char *)PtrSessionInfo->PtrCmdParams[1],
                               "oob", CLI_TRACEMASK_MAX_TKN) )
        {
            traceSubsys   = HALI_PRINT_SUBSYS_OOBSHIM;
            ptrSubsysMask = &ptrConfigHealth->TracingSettings.OobTraceMask;
        }
        else if( !strncasecmp( (const char *)PtrSessionInfo->PtrCmdParams[1],
                               "spi", CLI_TRACEMASK_MAX_TKN) )
        {
            traceSubsys   = HALI_PRINT_SUBSYS_SPI;
            ptrSubsysMask = &ptrConfigHealth->TracingSettings.SpiTraceMask;
        }
        else if( !strncasecmp( (const char *)PtrSessionInfo->PtrCmdParams[1],
                               "sec", CLI_TRACEMASK_MAX_TKN) )
        {
            traceSubsys   = HALI_PRINT_SUBSYS_SECURITY;
            ptrSubsysMask = &ptrConfigHealth->TracingSettings.SecTraceMask;
        }
        else if( !strncasecmp( (const char *)PtrSessionInfo->PtrCmdParams[1],
                               "smm", CLI_TRACEMASK_MAX_TKN) )
        {
            traceSubsys   = HALI_PRINT_SUBSYS_SMM;
            ptrSubsysMask = &ptrConfigHealth->TracingSettings.SmmTraceMask;
        }

        else
        {
            cliStatus     = CLI_STATUS_INVALID_SUBSYSTEM;
            /* Assign defaults to avoid compiler warnings, even though won't be accessed */
            traceSubsys   = HALI_PRINT_SUBSYS_MAX;
            ptrSubsysMask = NULL;
        }

        if( cliStatus == CLI_STATUS_SUCCESS )
        {
            /* Have 1-3 parameters here */
            if( PtrSessionInfo->TokenInCmdRcd == 2 )
            {
                /* If only subsystem provided, only display trace for that */
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "Trace mask for '%s': %08Xh\r\n\n",
                         (const char *)PtrSessionInfo->PtrCmdParams[1],
                         haliTraceGetTraceMask( traceSubsys ) );
            }
            else
            {
                /* Read the trace mask up to 64-bit value */
                retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[2], "%llx%c",
                                                  &traceMask.Value, &invalidChar );

                if(( retVal == 1 ) && ( traceMask.Field.High == 0) )
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             "Updated '%s' trace mask (%08Xh -> %08Xh) Persist?:%c\r\n\n",
                             (const char *)PtrSessionInfo->PtrCmdParams[1],
                             haliTraceGetTraceMask( traceSubsys ), traceMask.Field.Low,
                             (updateConfigPage == TRUE) ? 'Y' : 'N' );

                    /* Update the mask */
                    haliTraceUpdateTraceMask( traceSubsys, traceMask.Field.Low );

                    /* Write the config page to the persistent store if requested */
                    if (updateConfigPage == TRUE)
                    {
                        /* Update mask in configuration page */
                        *ptrSubsysMask = traceMask.Field.Low;

                        /* Make consistent */
                        if (haliCfgWrite( ptrUserPage ) != HALI_CFG_SUCCESS)
                        {
                            cliStatus = CLI_STATUS_WRT_FAILED;
                        }
                    }
                }
                else
                {
                    cliStatus = CLI_STATUS_INVALID_TRCMASK;
                }
            }
        }
    }

    /* If no additional parameters, display all masks */
    if( (cliStatus == CLI_STATUS_SUCCESS) && (PtrSessionInfo->TokenInCmdRcd == 1) )
    {
        /* Print the current trace masks */
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "\r\n"
                 "SUBSYS   TRACEMASK(H)   LOCATION OF MASK DEFINITIONS\r\n"
                 "-------------------------------------------------\r\n"
                 "hali     %08X       haliTraceDebugTmpl.hst\r\n"
                 "fwcore   %08X       fwTraceDebugTmpl.hst\r\n"
                 "ses      %08X       sesTraceDebugTmpl.hst\r\n"
                 "pmg      %08X       pmgTraceDebugTmpl.hst\r\n"
                 "oem      %08X       oemTraceDebugTmpl.hst\r\n"
                 "bpl      %08X       bplTraceDebugTmpl.hst\r\n"
                 "oob      %08X       oobShimDebugTmpl.hst\r\n"
                 "spi      %08X       halFlash.h\r\n"
                 "sec      %08X       secDebugTmpl.hst\r\n"
                 "smm      %08X       smmiTraceDebugTmpl.hst\r\n\n",
                 haliTraceGetTraceMask( HALI_PRINT_SUBSYS_HALI ),
                 haliTraceGetTraceMask( HALI_PRINT_SUBSYS_FW_CORE ),
                 haliTraceGetTraceMask( HALI_PRINT_SUBSYS_SES ),
                 haliTraceGetTraceMask( HALI_PRINT_SUBSYS_PMG ),
                 haliTraceGetTraceMask( HALI_PRINT_SUBSYS_OEM ),
                 haliTraceGetTraceMask( HALI_PRINT_SUBSYS_BPL ),
                 haliTraceGetTraceMask( HALI_PRINT_SUBSYS_OOBSHIM ),
                 haliTraceGetTraceMask( HALI_PRINT_SUBSYS_SPI ),
                 haliTraceGetTraceMask( HALI_PRINT_SUBSYS_SECURITY ),
                 haliTraceGetTraceMask( HALI_PRINT_SUBSYS_SMM ) );
    }

    /* Free config page buffer */
    if( ptrUserPage != NULL )
    {
        free( ptrUserPage );
    }

    return cliStatus;
}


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
CLI_STATUS cliTraceTimestamp( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    /* If this command contains a second token, it could be a flag
     * update command.
     */

    if( PtrSessionInfo->TokenInCmdRcd > 2 )
    {
        cliStatus = CLI_STATUS_INVALID_PARAMETER;
    }
    else if( PtrSessionInfo->TokenInCmdRcd == 2 )
    {
        if( !strncmp((const char *)PtrSessionInfo->PtrCmdParams[1],
                      "on", CLI_TRACEMASK_MAX_TKN) )
        {
            haliTraceUpdateTimestamp(TRUE);
        }
        else if( !strncmp((const char *)PtrSessionInfo->PtrCmdParams[1],
                          "off", CLI_TRACEMASK_MAX_TKN) )
        {
            haliTraceUpdateTimestamp(FALSE);
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }
    }

    fprintf(&(PtrSessionInfo->OutFileHandle),
            "\r\n Timestamp state: ");

    if( haliTraceGetTimestamp() == TRUE )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "on\r\n");
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "off\r\n");
    }
    return cliStatus;
}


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
CLI_STATUS cliTraceCapture( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    U8         stateMode, initialState;
    HALI_OS_INTERRUPT_POSTURE oldPosture;

    /* Disable interrupts */
    oldPosture = haliOsInterruptControl( HALI_OS_INTERRUPT_DISABLE );
    /* Get the old state/mode so it can be updated below if requested. */
    initialState = stateMode = haliTraceGetCaptureState();
    if( PtrSessionInfo->TokenInCmdRcd == 1 )
    {
        /* Command is called with just "tracecap" (without any argument) then
         * display the current state of trace capture. It will be displayed
         * after this big if else if statement.
         */
    }
    else if( PtrSessionInfo->TokenInCmdRcd == 2 )
    {
        /* Does user want to Pause the trace capture? */
        if( strcmp((const char *)PtrSessionInfo->PtrCmdParams[1],
                CLI_TRACE_CAPTURE_ARG_PAUSE) == 0 )
        {
            /* Change state to Pause while keeping mode the same */
            haliTraceSetPauseMacro( stateMode );
        }
        /* Does user want to Resume the trace capture? */
        else if( (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1],
                     CLI_TRACE_CAPTURE_ARG_RESTART) == 0) ||
                 (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1],
                     CLI_TRACE_CAPTURE_ARG_RESUME) == 0) )
        {
            /* If in nowrap mode and buffer is full then fail resume */
            if( !haliTraceIsWrapMacro( stateMode ) &&
                haliTraceGetBufferFull() )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),"\r\n\nTrace capture "
                        "resume failed since buffer is full in nowrap mode.\r\n");
                cliStatus = CLI_STATUS_FAILED;
            }
            else
            {
                /* Change state to Running while keeping mode the same */
                haliTraceSetRunningMacro( stateMode );
            }
        }
        /* Does user want to change trace buffer mode to wrap? */
        else if( strcmp((const char *)PtrSessionInfo->PtrCmdParams[1],
                CLI_TRACE_CAPTURE_ARG_WRAP) == 0 )
        {
            /* Change mode to wrap while keeping state the same */
            haliTraceSetWrapMacro( stateMode );
        }
        /* Does user want to change trace buffer mode to nowrap? */
        else if( strcmp((const char *)PtrSessionInfo->PtrCmdParams[1],
                CLI_TRACE_CAPTURE_ARG_NOWRAP) == 0 )
        {
            /* Change mode to nowrap while keeping state the same */
            haliTraceSetNoWrapMacro( stateMode );
        }
        else
        {
            /* Any parameter other than valid options */
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }
    }
    else
    {
        /* Any parameter other than valid options */
        cliStatus = CLI_STATUS_INVALID_PARAMETER;
    }

    /* Set state if valid request and state changed */
    if(( cliStatus == CLI_STATUS_SUCCESS ) && ( initialState != stateMode ))
    {
        /* Set the new mode/state */
        haliTraceSetCaptureState( (HALI_TRACE_CAPTURE) stateMode );
    }

    /* Enable interrupts */
    haliOsInterruptControl( oldPosture );

    /* Display the trace capture state and mode on valid commands */
    if( cliStatus == CLI_STATUS_SUCCESS )
    {
        cliPrintTraceCaptureState(PtrSessionInfo);
    }

    return cliStatus;
}


/**
 *
 * @Name:   cliPrintTraceCaptureState()
 *
 * @Description: This function displays the current status of trace capture.
 *
 * @param PtrSessionInfo - Session info containing the OutFileHandle.
 *
 *****************************************************************************/
void cliPrintTraceCaptureState( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    HALI_TRACE_CAPTURE traceCaptureState;

    fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTrace Capture State : ");

    /* Get the status of trace capture and print the same. */
    traceCaptureState = haliTraceGetCaptureState();

    if( haliTraceIsRunningMacro( traceCaptureState ))
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Running\r\n");
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Paused\r\n");
    }

    fprintf(&(PtrSessionInfo->OutFileHandle), "Trace Capture Mode  : ");

    if( haliTraceIsWrapMacro( traceCaptureState ))
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Wrap\r\n");
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "NoWrap");
        if( haliTraceGetBufferFull() == TRUE )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), " -- Buffer Full");
        }
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
    }
}


/**
 *
 * @Name:   cliPrintTraceBufferSection()
 *
 * @Description:    This CLI worker function prints one section of the trace
 *                  buffer.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 * @param PtrBuffer - The buffer that contains the trace data
 *
 * @param BufferSize - The size of the valid data in PtrBuffer
 *
 * @param PtrPrintLimit - Pointer to the maximum number of non timestamp trace
 *                        entries that will be printed, starting from the
 *                        beginning of the trace buffer
 *
 * @param PtrSkipCount - Pointer to the number of entries that will not be
 *                       printed, starting from the beginning of the trace buffer
 *
 * @return : The number of DWORDs that were unused at the end of PtrBuffer
 *
 *****************************************************************************/
U32 cliPrintTraceBufferSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                PU32 PtrBuffer, U32 BufferSize,
                                PU32 PtrPrintLimit, PU32 PtrSkipCount )
{
    PTR_HALI_TRACE_ENTRY_0 ptrEntryHeader;
    U32 remaining;

    /* The most DWORDs that can be remaining. */
    remaining = BYTES_TO_DWORDS(BufferSize);

    ptrEntryHeader = (PTR_HALI_TRACE_ENTRY_0)PtrBuffer;

    /* Make sure there is enough data left to print another entry. */
    while( remaining >= ( ptrEntryHeader->Header.u.Bytes.NumArguments + TRACE_HEADER_DWORDS ) )
    {
        /* Only print an entry if the limit hasn't been reached. */
        if( *PtrPrintLimit > 0 )
        {
            /* Check if there is an entry here */
            if( ptrEntryHeader->Header.u.Dword != 0 )
            {
                /* Only print an entry if it isn't being skipped */
                if( *PtrSkipCount == 0 )
                {
                    cliPrintTraceBufferEntry(PtrSessionInfo, ptrEntryHeader);
                    /* If a non timestamp entry was printed, decrement print limit */
                    if( ptrEntryHeader->Header.u.Bytes.Subsystem != HALI_PRINT_SUBSYS_TSTAMP )
                    {
                        (*PtrPrintLimit)--;
                    }
                }
                /* If a non timestamp entry was skipped, decrement skip counter */
                else if( ptrEntryHeader->Header.u.Bytes.Subsystem != HALI_PRINT_SUBSYS_TSTAMP )
                {
                    (*PtrSkipCount)--;
                }
            }
        }
        /* Update the remaining DWORDs count. */
        remaining -= (ptrEntryHeader->Header.u.Bytes.NumArguments + TRACE_HEADER_DWORDS );
        /* Advance the buffer pointer (passed by value). */
        ptrEntryHeader += (ptrEntryHeader->Header.u.Bytes.NumArguments + TRACE_HEADER_DWORDS );
    }

    return remaining;
}


/**
 *
 * @Name:   cliPrintTraceBufferEntry()
 *
 * @Description:    This CLI worker function prints one entry from the trace
 *                  buffer.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 * @param PtrEntryHeader - The header for this entry
 *
 * @note  The caller is responsible to ensure that the entry contains enough
 *        valid data to print.
 *
 *****************************************************************************/
void cliPrintTraceBufferEntry( PTR_CLI_SESSION_INFO PtrSessionInfo,
                               PTR_HALI_TRACE_ENTRY_0 PtrEntryHeader )
{
    char *ptrFormatString;
    PTR_HALI_TRACE_ENTRY_1 ptrEntry1;
    PTR_HALI_TRACE_ENTRY_2 ptrEntry2;
    PTR_HALI_TRACE_ENTRY_3 ptrEntry3;
    PTR_HALI_TRACE_ENTRY_4 ptrEntry4;
    U64 timestamp;
    char dateStr[80];

    /* First check if this is a timestamp entry and if so handle specially */
    if( (PtrEntryHeader->Header.u.Bytes.Subsystem == HALI_PRINT_SUBSYS_TSTAMP) &&
        (PtrEntryHeader->Header.u.Bytes.NumArguments == 2) )
    {
        ptrEntry2 = (PTR_HALI_TRACE_ENTRY_2)PtrEntryHeader;
        timestamp.Field.High = ptrEntry2->Parameter0;
        timestamp.Field.Low = ptrEntry2->Parameter1;

        haliHealthCreateTimeStampString( timestamp, dateStr );
        fprintf(&(PtrSessionInfo->OutFileHandle), "<%s> ", dateStr);
    }
    else
    {
        /* Look up the format string from the appropriate array. */
        if( ( ptrFormatString = fwTraceGetString(
                    PtrEntryHeader->Header.u.Bytes.Subsystem,
                    PtrEntryHeader->Header.u.Bytes.StringIndex )) == NULL )
        {
            return;
        }
        else
        {
#if COSIM
            size_t strLength;

            /* On Cosim, \r\n ends up as 2 carriage returns, so replace ending */
            strLength = strlen( ptrFormatString );
            if (strLength >= 2)
            {
                // Convert "\r\n" -> " \n"
                if ( (ptrFormatString[strLength - 2] == '\r') &&
                     (ptrFormatString[strLength - 1] == '\n') )
                {
                    ptrFormatString[strLength - 2] = ' ';
                }
            }
#endif

            /* Print the string with the right number of arguments. */
            switch( PtrEntryHeader->Header.u.Bytes.NumArguments )
            {
                case 0:
                    fprintf(&(PtrSessionInfo->OutFileHandle), ptrFormatString);
                    break;

                case 1:
                    ptrEntry1 = (PTR_HALI_TRACE_ENTRY_1)PtrEntryHeader;
                    fprintf(&(PtrSessionInfo->OutFileHandle), ptrFormatString,
                            ptrEntry1->Parameter0);
                    break;

                case 2:
                    ptrEntry2 = (PTR_HALI_TRACE_ENTRY_2)PtrEntryHeader;
                    fprintf(&(PtrSessionInfo->OutFileHandle), ptrFormatString,
                            ptrEntry2->Parameter0, ptrEntry2->Parameter1);
                    break;

                case 3:
                    ptrEntry3 = (PTR_HALI_TRACE_ENTRY_3)PtrEntryHeader;
                    fprintf(&(PtrSessionInfo->OutFileHandle), ptrFormatString,
                            ptrEntry3->Parameter0, ptrEntry3->Parameter1,
                            ptrEntry3->Parameter2);
                    break;

                case 4:
                    ptrEntry4 = (PTR_HALI_TRACE_ENTRY_4)PtrEntryHeader;
                    fprintf(&(PtrSessionInfo->OutFileHandle), ptrFormatString,
                            ptrEntry4->Parameter0, ptrEntry4->Parameter1,
                            ptrEntry4->Parameter2, ptrEntry4->Parameter3);
                    break;

                default:
                    break;
            }

            if( PtrEntryHeader->Header.u.Bytes.Subsystem == HALI_PRINT_SUBSYS_SPI )
            {
                /* SPI lib debug strings are missing CR at EOL.
                 * This code appends a CR following any string
                 * belonging to SPI lib that terminates without CR.
                 */
                U32 formatStringLen = strlen( ptrFormatString );
                if( formatStringLen >= 2 )
                {
                    if( ( ptrFormatString[formatStringLen - 1] == '\n' ) &&
                        ( ptrFormatString[formatStringLen - 2] != '\r' ) )
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "\r" );
                    }
                }
            }   // end if ( HALI_PRINT_SUBSYS_SPI )
        }
    }
}


/**
 *
 * @Name:    cliReadIstwiMemory()
 *
 * @Description: This function reads data from the specified ISTWI slave device.
 *                The parameters to IIC/ISTWI write are as follows.
 *
 *                SlaveAddress - IIC/ISTWI Address.
 *                ChannelNum - IIC/ISTWI Channel [0 - 3].
 *                NumBytesToRead - Number to bytes to Read.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                 structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliReadIstwiMemory( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    HALI_ISTWI_CHANNEL   istwiChannel;
    HALI_ISTWI_STATUS    istwiStat;
    HALI_ISTWI_ADDRESS   istwiAddress = {0};
    U32                 count;
    S32                 dispNumOfBytes = 0;
    S32                 channel = 0;
    U32                 memAddr;
    S32                 retRiicVal;
    U8                  invalidChar;
    CLI_STATUS          cliStatus = CLI_STATUS_SUCCESS;
    PU8                 ptrRxBuffer = NULL;

    /* Get Address of Memory location to Read and validate it.*/
    retRiicVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%x%c",
                         &memAddr, &invalidChar);
    if( retRiicVal == 1 )
    {
        /* Store ISTWI/IIC Slave Address.*/
        istwiAddress.Addr1.Byte = memAddr;

        /* Get the ISTWI channel. It must be between 0 to HALI_ISTWI_MAX_NUMBER_OF_CHANNELS - 1.*/
        retRiicVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                             &channel, &invalidChar);
        if( (retRiicVal == 1) && ((channel >= 0) && (channel < HALI_ISTWI_MAX_NUMBER_OF_CHANNELS)) )
        {
            /* Store ISTWI/IIC Channel.*/
            istwiChannel = (HALI_ISTWI_CHANNEL)channel;

            /* Get No Of bytes to Read */
            retRiicVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[3], "%d%c",
                                 &dispNumOfBytes, &invalidChar);
            if( (retRiicVal == 1) &&
                    ((dispNumOfBytes > 0) && (dispNumOfBytes <= CLI_RX_BUFF_SIZE)) )
            {
                ptrRxBuffer = (PU8)malloc(dispNumOfBytes);

                if( NULL != ptrRxBuffer )
                {
                    /* Initialize the receive buffer. */
                    memset( ptrRxBuffer, 0, dispNumOfBytes);

                    /* Read IIC Specified Channel & Address. */
                    istwiStat = haliIstwiRead( istwiChannel, istwiAddress,
                                               (PU8)ptrRxBuffer, dispNumOfBytes, ~0,
                                               haliIstwiDefaultHwTimeout(istwiChannel) );
                    if( istwiStat != HALI_ISTWI_STATUS_SUCCESS )
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n\nISTWI Read Error - %x\r\n\n", istwiStat);
                        cliStatus = CLI_STATUS_INVALID_SYNTAX;
                    }
                    else
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n\n");
                        /* Display the IIC data. */
                        for( count = 0; count < dispNumOfBytes; count++ )
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle), " Data [%d] = %x\r\n", count, ptrRxBuffer[count]);
                        }
                    }

                    free(ptrRxBuffer);
                }
            }
            else
            {
                cliStatus = CLI_STATUS_BYTE_ERR;
            }
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_CHANNEL;
        }
    }
    else
    {
        cliStatus = CLI_STATUS_INVALID_ADDRESS;
    }
    return cliStatus;
}


/**
 *
 * @Name:    cliWriteReadIstwiMemory()
 *
 * @Description: This function will do write followed by read
 *              operation on IIC slave device. The parameters to
 *              IIC/ISTWI write are as follows.
 *
 *              SlaveAddress - IIC/ISTWI Address.
 *              ChannelNum - IIC/ISTWI Channel [0 - 3].
 *              BytesToRead - Number to bytes to Read.
 *              WriteData - Write Data in Byte format.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                 structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliWriteReadIstwiMemory( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    HALI_ISTWI_CHANNEL   istwiChannel;
    HALI_ISTWI_STATUS    istwiStat;
    HALI_ISTWI_ADDRESS   istwiAddress = {0};
    U32                 memAddr;
    U32                 count, numOfBytesToWrite = 0, readByte;
    S32                 channel = 0;
    S32                 readCount;
    U32                 temp;
    U8                  invalidChar;
    CLI_STATUS          cliStatus = CLI_STATUS_SUCCESS;
    PU8                 ptrRxBuffer = NULL;

    /* Get the write address */
    readCount = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%x%c",
                          &memAddr, &invalidChar);
    if( readCount == 1 )
    {
        /* Store ISTWI/IIC Slave Address. */
        istwiAddress.Addr1.Byte = memAddr;

        /* Get the channel number */
        readCount = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                              &channel, &invalidChar);
        if( (readCount == 1) && ((channel >= 0) && (channel < HALI_ISTWI_MAX_NUMBER_OF_CHANNELS)) )
        {
            /* Store ISTWI/IIC Channel. */
            istwiChannel = (HALI_ISTWI_CHANNEL)channel;

            /* Get the number of read bytes */
            readCount = sscanf((const char *)PtrSessionInfo->PtrCmdParams[3], "%d%c",
                               &readByte, &invalidChar);
            if( (readCount == 1) &&
                ((readByte > 0) && (readByte <= CLI_RX_BUFF_SIZE)) )
            {
                /* Get the write data. Data starts from index 4, so count = 4. */
                for( count = 4; count < PtrSessionInfo->TokenInCmdRcd; count++ )
                {
                    readCount = sscanf((const char *)PtrSessionInfo->PtrCmdParams[count],
                                       "%x%c", &temp, &invalidChar);
                    if( (readCount == 1) && (temp <= 0xFF) )
                    {
                        /* Store the data for ISTWI write. */
                        sData[count - 4] = (U8)temp;
                        numOfBytesToWrite++;
                    }
                }

                /* Check to see if any data was given in command, if not Write Data is invalid*/
                if ( numOfBytesToWrite == 0 )
                {
                    cliStatus = CLI_STATUS_INVALID_WRT_DATA;
                }

                if( cliStatus == CLI_STATUS_SUCCESS )
                {
                    ptrRxBuffer = (PU8)malloc( readByte);

                    if( NULL != ptrRxBuffer )
                    {
                        /* Initialize the receive buffer. */
                        memset( ptrRxBuffer, 0, readByte);

                        /* ISTWI write and Read function. */
                        istwiStat = haliIstwiWriteReadSequence( istwiChannel,
                                                                istwiAddress,
                                                                sData,
                                                                numOfBytesToWrite,
                                                                (PU8)ptrRxBuffer,
                                                                readByte, ~0,
                                                                haliIstwiDefaultHwTimeout(istwiChannel) );
                        if( istwiStat != HALI_ISTWI_STATUS_SUCCESS )
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n\nISTWI Write Read Failed - %x\r\n" ,
                                    istwiStat);
                        }
                        else
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n\n");
                            for( count = 0; count < readByte; count++ )
                            {
                                /* Display the Read data by ISTWI/IIC Channel.*/
                                fprintf(&(PtrSessionInfo->OutFileHandle), "Data [%d] = %x\r\n", count, ptrRxBuffer[count]);
                            }
                        }

                        free(ptrRxBuffer);
                    }
                }
            }
            else
            {
                cliStatus = CLI_STATUS_BYTE_ERR;
            }
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_CHANNEL;
        }
    }
    else
    {
        cliStatus = CLI_STATUS_INVALID_ADDRESS;
    }
    return cliStatus;
}


/**
 *
 * @Name:    cliWriteIstwiMemory()
 *
 * @Description: This function writes data to IIC slave
 *              device.The parameters to IIC/ISTWI write are as
 *              follows.
 *
 *              SlaveAddress - IIC/ISTWI Address.
 *              ChannelNum - IIC/ISTWI Channel [0 - 3].
 *              WriteData - Write Data Values in Byte format
 *                           only.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                 structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliWriteIstwiMemory( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    HALI_ISTWI_CHANNEL   istwiChannel;
    HALI_ISTWI_STATUS    istwiStat;
    HALI_ISTWI_ADDRESS   istwiAddress = {0};
    U32                 count, numOfBytesToWrite = 0;
    U32                 memAddr = 0x00;
    U32                 channel, temp;
    S32                 readCount;
    U8                  invalidChar;
    CLI_STATUS          cliStatus = CLI_STATUS_SUCCESS;

    /* Get the ISTWI write address */
    readCount = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%x%c",
                         &memAddr, &invalidChar);
    if( readCount == 1 )
    {
        /* Store ISTWI/IIC Slave Address. */
        istwiAddress.Addr1.Byte = memAddr;

        /* Get the ISTWI channel */
        readCount = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                             &channel, &invalidChar);
        if( (readCount == 1) && (channel < HALI_ISTWI_MAX_NUMBER_OF_CHANNELS) )
        {
            /* Store ISTWI/IIC Channel.*/
            istwiChannel = (HALI_ISTWI_CHANNEL)channel;

            /* Get the write data. Write data start from command index 3. */
            for( count = 3; count < PtrSessionInfo->TokenInCmdRcd; count++ )
            {
                readCount = sscanf((const char *)PtrSessionInfo->PtrCmdParams[count], "%x%c",
                                     &temp, &invalidChar);
                if( (readCount == 1) && (temp <= 0xFF) )
                {
                    /* Store the data for ISTWI write call. */
                    sData[count - 3] = (U8)temp;
                    numOfBytesToWrite++;
                }
            }

            /* Check to see if any data was given in command, if not Write Data is invalid*/
            if ( numOfBytesToWrite == 0 )
            {
                cliStatus = CLI_STATUS_INVALID_WRT_DATA;
            }

            if( cliStatus == CLI_STATUS_SUCCESS )
            {
                /* Write To IIC/ISTWI Channel. */
                istwiStat = haliIstwiWrite (istwiChannel, istwiAddress, sData ,
                                            numOfBytesToWrite, ~0,
                                            haliIstwiDefaultHwTimeout(istwiChannel) );
                if( istwiStat != HALI_ISTWI_STATUS_SUCCESS )
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n\n ISTWI Write Is Failed - %x\r\n", istwiStat );
                }
            }
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_CHANNEL;
        }
    }
    else
    {
        cliStatus = CLI_STATUS_INVALID_ADDRESS;
    }

    return cliStatus;
}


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
 * @note Multiple returns
 *
 ******************************************************************************/
CLI_STATUS exitCliSession( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    return CLI_STATUS_SUCCESS;
}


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
CLI_STATUS cliDisplayMemoryStatistics( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    #define CLI_CHAR_PER_HANDLE          13
    #define CLI_MAX_HANDLES               6
    #define CLI_REFRESH_THREAD_STACK_SZ 512

    HALI_OS_HANDLE_TYPE handleType;
    U32 interval = 1000; /* default interval is one sec (1000 ticks) */
    HALI_OS_STATUS status;
    HALI_OS_HANDLE threadHdl;
    PU8 ptrMemstatThreadStk;
    MEMSTAT_DATA memstatData;
    char backSpaceStr[CLI_CHAR_PER_HANDLE];
    CLI_HANDLE_INFO handleInfo[CLI_MAX_HANDLES];
    U32 handleCount = 0;
    U32 inx;
    U32 handle;
    U32 handleIndex;
    char invalidChar;
    U8 retVal;
    BOOL bValidParams = TRUE;
    U8 handleStr[12];
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    /* if no arguments passed to memstat command,
     * display info on all byte pools and thread stacks
     */
    if( PtrSessionInfo->TokenInCmdRcd < 2 )
    {
        /* Display byte pool info header and print info on all bye pools in the system */
        cliDisplayMemPoolUsageInfo( PtrSessionInfo );

        cliDisplayThreadStackInfo( PtrSessionInfo );

        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
    }
    else
    {
        for( inx = 1; (inx < PtrSessionInfo->TokenInCmdRcd - 1); inx++ )
        {
            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[inx],
                                "%x%c",
                                &handle, &invalidChar);
            if( retVal == 1 &&
                handleCount < CLI_MAX_HANDLES &&
                ((handleType = haliOsGetHandleType( (HALI_OS_HANDLE)handle )) !=
                                HALI_OS_HANDLE_TYPE_UNKNOWN) )
            {
                handleInfo[handleCount].HandleType = handleType;
                handleInfo[handleCount].Handle = (HALI_OS_HANDLE)handle;
                handleCount++;
            }
            else
            {
                bValidParams = FALSE;
                break;
            }
        }
        /* see if last entry is a handle or optional interval value */
        if( bValidParams &&
            (memcmp( PtrSessionInfo->PtrCmdParams[inx], "i=", 2) == 0) )
        {
            char *ptrInt = (char *)PtrSessionInfo->PtrCmdParams[inx];
            ptrInt += 2; /* skip "i=" */

            retVal = sscanf( ptrInt ,
                             "%d%c",
                             &interval, &invalidChar);
            if( retVal == 1 )
            {
                /* interval should be non-zero and atleast one handle should be specified */
                bValidParams = (interval != 0 && handleCount != 0 );
            }
        }
        /* Last entry is also a handle. interval is not specified */
        else if( bValidParams )
        {
            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[inx],
                            "%x%c",
                            &handle, &invalidChar);
            if( retVal == 1 &&
                handleCount < CLI_MAX_HANDLES &&
                ((handleType = haliOsGetHandleType( (HALI_OS_HANDLE)handle )) !=
                            HALI_OS_HANDLE_TYPE_UNKNOWN) )
            {
                handleInfo[handleCount].HandleType = handleType;
                handleInfo[handleCount].Handle = (HALI_OS_HANDLE)handle;
                handleCount++;
            }
            else
            {
                bValidParams = FALSE;
            }
        }

        if( bValidParams )
        {
            /* Enter self refresh mode.
             *
             * A sperate thread is created to listen for user input.
             * If Q/q key input  is detected, the new thread is
             * deleted and this function returns
             */
            memset( backSpaceStr, CLI_KEY_BACKSPACE, sizeof(backSpaceStr) );
            backSpaceStr[CLI_CHAR_PER_HANDLE-1] = 0;

            memstatData.PtrSessionInfo = PtrSessionInfo;
            memstatData.ExitCommand = FALSE;

            threadHdl = haliOSAllocateObject(HALI_MEMORY_ID_IMEM, HALI_OS_THREAD);
            ptrMemstatThreadStk = (PU8)malloc(CLI_REFRESH_THREAD_STACK_SZ);

            if( threadHdl != HALI_OS_INVALID_HANDLE && ptrMemstatThreadStk )
            {
                status = haliOsThreadCreate(threadHdl, "memstat Thread",
                                            cliMemstatThreadFunc,
                                            (U32)&memstatData,
                                            ptrMemstatThreadStk,
                                            CLI_REFRESH_THREAD_STACK_SZ,
                                            CLI_THREAD_PRIORITY,
                                            CLI_THREAD_PREEMPT_THRESH,
                                            0,
                                            HALI_OS_AUTO_START_ENABLE);
                if( status != HALI_OS_SUCCESS )
                {
                    cliStatus = CLI_STATUS_CREATE_THRD_FAILED;
                    haliOsReleaseObject( threadHdl );
                    free(ptrMemstatThreadStk);
                }
                else
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             "\r\n\nPress Q or q to exit the command\r\n\n" );

                    /* Display header for "self refresh" mode */
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             "%s\r\n", gPtrCliPrintHeader );
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             "%47s\r\n", "OS Handle List" );

                    /* Print handle value in header */
                    for( inx = 0; (inx < handleCount); inx++ )
                    {
                        sprintf( (char *)handleStr,"0x%p",handleInfo[inx].Handle );
                        fprintf( &(PtrSessionInfo->OutFileHandle),
                                 "%12s",handleStr );
                    }

                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             "\r\n%s\r\n", gPtrCliPrintHeader );

                    while( memstatData.ExitCommand == FALSE )
                    {
                        cliDisplayHandleMemUsageInfo( handleCount,
                                                      handleInfo,
                                                      PtrSessionInfo );
                        /* Snooze.... */
                        haliOsThreadSleep( interval );

                        /* Insert backspace to clear line
                         * Each iteration of loop clears value displayed for
                         * one handle.
                         */
                        for( handleIndex = 0; handleIndex < handleCount; handleIndex++ )
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle), "%s", backSpaceStr);
                        }
                    }
                    /* terminate & delete memstat thread */
                    haliOsThreadTerminate(threadHdl );
                    haliOsThreadDelete(threadHdl );
                    /* release thread handle object */
                    haliOsReleaseObject( threadHdl );
                    /* Free stack */
                    free(ptrMemstatThreadStk);
                }
            }
            else
            {
                cliStatus = CLI_STATUS_CREATE_THRD_FAILED;
                free(ptrMemstatThreadStk);
                if( threadHdl != HALI_OS_INVALID_HANDLE )
                {
                    haliOsReleaseObject( threadHdl );
                }
            }
        }
        else
        {
            /* Invalid Params */
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }
    }
    return cliStatus;
}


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
CLI_STATUS cliDisplayMemPoolUsageInfo( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    HALI_OS_HANDLE bytePoolHdl;
    HALI_OS_HANDLE nextBytePoolHdl;
    HALI_OS_HANDLE startBytePoolHdl;
    HALI_OS_STATUS status;
    U8* ptrPoolName;
    U32 bytesAvail;
    U32 numFragments;
    extern PTR_HALI_OS_OBJECT_BYTE_POOL _tx_byte_pool_created_ptr;
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    /* Continue only if atleast one byte pool is created */
    if( _tx_byte_pool_created_ptr )
    {
        startBytePoolHdl = (HALI_OS_HANDLE)_tx_byte_pool_created_ptr;
        bytePoolHdl = startBytePoolHdl;

        /* Display header for printing byte pool info */
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\n%s\r\n", gPtrCliPrintHeader);

        fprintf(&(PtrSessionInfo->OutFileHandle),
                "Byte                             Free    Num\r\n"
                "Pool ID  Name                    Bytes   Fragments\r\n");

        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "%s\r\n", gPtrCliPrintHeader);

        do
        {
            status = haliOsBytePoolInfoGet( bytePoolHdl,
                                            &ptrPoolName,
                                            &bytesAvail,
                                            &numFragments,
                                            NULL,
                                            NULL,
                                            &nextBytePoolHdl );

            if( status != HALI_OS_SUCCESS )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\n\n haliOsBytePoolInfoGet : Failed - BytePool Get Info Error"
                        "\r\n");
                break;
            }

            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "%06X   %-21s %8d %5d\r\n",
                    (U32)bytePoolHdl, ptrPoolName, bytesAvail, numFragments);

            bytePoolHdl = nextBytePoolHdl;
        } while( bytePoolHdl != startBytePoolHdl );
    }

    return cliStatus;
}


/**
 *
 * @Name:   cliDisplayThreadStackInfo()
 *
 * @Description: This function displays the stack usage statistics all the threads
 *              in the system
 *
 * @param PtrSessionInfo - Pointer to CLI session info structure
 *
 * @return result of command execution.
 *
 ******************************************************************************/
CLI_STATUS cliDisplayThreadStackInfo( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    HALI_OS_STATUS threadStat;
    PU8            ptrThreadName;
    HALI_OS_HANDLE nextThread;
    HALI_OS_HANDLE tmpThreadID;
    HALI_OS_HANDLE startThreadID;
    PTR_HALI_OS_OBJECT_THREAD ptrThread;
    U8 *ptrThreadStack;
    U32 idx;
    const U8 txStkFill = 0xEF;

    startThreadID = haliOsThreadIdentify();
    tmpThreadID   = startThreadID;

    /* Display header */
    fprintf(&(PtrSessionInfo->OutFileHandle),
            "\r\n%s\r\n", gPtrCliPrintHeader);

    fprintf(&(PtrSessionInfo->OutFileHandle),
            "                                   Stack Max\r\n"
             "ID     Name                        Size  Used\r\n");


    fprintf(&(PtrSessionInfo->OutFileHandle),
            "%s\r\n", gPtrCliPrintHeader );

    do
    {
        /* Read the thread information with halos calls. */
        threadStat = haliOsThreadInfoGet(tmpThreadID, &ptrThreadName, NULL,
                                         NULL, NULL,
                                         NULL, NULL,
                                         &nextThread, NULL);

        if( threadStat != HALI_OS_SUCCESS )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "\r\n\n haliOsThreadInfoGet : Failed - Thread Get Info Error\r\n");
            break;
        }

        ptrThread      = (PTR_HALI_OS_OBJECT_THREAD)tmpThreadID;
        ptrThreadStack = (U8*)ptrThread->tx_thread_stack_start;
        for( idx = 0; (idx < ptrThread->tx_thread_stack_size); idx++ )
        {
            if( ptrThreadStack[idx] != txStkFill )
            {
                break;
            }
        }

        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "%06X %-26s %5d %5d\r\n",
                 (U32)tmpThreadID, ptrThreadName, ptrThread->tx_thread_stack_size,
                 ptrThread->tx_thread_stack_size - idx );

        tmpThreadID = nextThread;
    } while( tmpThreadID != startThreadID );

    return CLI_STATUS_SUCCESS;
}


/**
 *
 * @Name:   cliDisplayHandleMemUsageInfo()
 *
 * @Description: This function prints memory usage of all specified handles
 *
 * @param NumHandles -  Number of handes in PtrHandleInfo array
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
                                         PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U32 inx;
    U32 stkInx;
    PTR_HALI_OS_OBJECT_THREAD ptrThread;
    U8 *ptrThreadStack;
    const U8 txStkFill = 0xEF;
    U32 bytesAvail = 0;

    for( inx = 0; (inx < NumHandles); inx++, PtrHandleInfo++ )
    {
        switch( PtrHandleInfo->HandleType )
        {
            case HALI_OS_HANDLE_TYPE_THREAD:
                ptrThread = (PTR_HALI_OS_OBJECT_THREAD)PtrHandleInfo->Handle;
                ptrThreadStack = (U8*)ptrThread->tx_thread_stack_start;

                for( stkInx = 0; stkInx < ptrThread->tx_thread_stack_size; stkInx++ )
                {
                    if( ptrThreadStack[stkInx] != txStkFill )
                    {
                        break;
                    }
                }
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "%12d",
                         ptrThread->tx_thread_stack_size - stkInx );
                break;

            case HALI_OS_HANDLE_TYPE_BYTE_POOL:
                haliOsBytePoolInfoGet(PtrHandleInfo->Handle,
                                      NULL,
                                      &bytesAvail,
                                      NULL,
                                      NULL,
                                      NULL,
                                      NULL);

                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "%12d", bytesAvail );
                break;
        }
    }
    return CLI_STATUS_SUCCESS;
}


/**
 *
 * @Name:   cliMemstatThreadFunc()
 *
 * @Description: Thread function for memstat cli command handler thread. This
 *               function 'listens' for user input to exit memstat
 *               "self re-fresh" mode.
 *
 * @param ThreadInput - Thread input param
 *
 ******************************************************************************/
void cliMemstatThreadFunc( U32 ThreadInput )
{
    PTR_MEMSTAT_DATA ptrMemstatData = (PTR_MEMSTAT_DATA)ThreadInput;
    S32 userInput;

    while( 1 )
    {
        userInput = fgetc(&ptrMemstatData->PtrSessionInfo->OutFileHandle);
        if( userInput == 'Q' || userInput == 'q' || userInput == EOF )
        {
            ptrMemstatData->ExitCommand = TRUE;
            break;
        }
    }
}


/**
 *
 * @Name:   cliVtmon()
 *
 * @Description:    This CLI function is for VTMON related debug purpose.
 *                  All parameters are in decimal format.
 *                  Syntax is as follows:
 *
 *                  vtmon  sensorDisplay
 *                  vtmon  read           reg
 *                  vtmon  IrqConfig      type value
 *                  vtmon  alarmConfig    type value
 *                  vtmon  alarmIrqSel    value
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliVtmon( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U8  retVal = 0;
    U8  invalidChar;
    U32 type = 0;
    U32 writeValue;
    U32 apbRead;
    U32 voltage;

    HALI_VTMON_STATUS retVtmonApiStatus;
    U32 rawVtmonvalue = 0;
    HALI_VTMON_APB_ADDR apbAddr;
    S32 temperatureInCelcius;
    const char *sensorStr;
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    /* Check for minimum number of parameters */
    if( PtrSessionInfo->TokenInCmdRcd >= 2 )
    {
        /* Get VTMON Operation: sensorDisplay */
        if( 0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1],
                        VTMON_SENSORDISPLAY_STRING) )
        {
             if( PtrSessionInfo->TokenInCmdRcd > 2 )
             {
                 return( CLI_STATUS_INVALID_PARAM_NUM );
             }

             fprintf( &(PtrSessionInfo->OutFileHandle),
                      "\r\n"
                      "-------------------------\r\n"
                      "Temp & Voltage Sensor Info Details\r\n"
                      "-------------------------\r\n\n" );

             fprintf(&(PtrSessionInfo->OutFileHandle),
                     " %32s | %13s | %12s | %8s\r\n\n",
                     "Sensor Type", "Raw ADC value", "Sensor value", "Unit");

             for (apbAddr = HALI_VTMON_MAIN_TEMP_SENSOR; apbAddr <= HALI_VTMON_VOLTAGE_3P3V_SENSOR; apbAddr++)
             {
                 if (apbAddr <= HALI_VTMON_REMOTE_TEMP_SENSOR_3)
                 {
                     switch( apbAddr )
                     {
                          case HALI_VTMON_MAIN_TEMP_SENSOR:
                               sensorStr = "Temperature Sensor";
                               break;

                          case HALI_VTMON_LOCAL_DIODE_SENSOR:
                               sensorStr = "Local Diode";
                               break;

                          case HALI_VTMON_REMOTE_TEMP_SENSOR_0:
                               sensorStr = "Remote Temperature Sensor 0";
                               break;

                          case HALI_VTMON_REMOTE_TEMP_SENSOR_1:
                               sensorStr = "Remote Temperature Sensor 1";
                               break;

                          case HALI_VTMON_REMOTE_TEMP_SENSOR_2:
                               sensorStr = "Remote Temperature Sensor 2";
                               break;

                          case HALI_VTMON_REMOTE_TEMP_SENSOR_3:
                               sensorStr = "Remote Temperature Sensor 3";
                               break;

                          default:
                               sensorStr = "ERROR: Unknown sensor";
                               break;
                     }

                     retVtmonApiStatus = haliVtmonRead(apbAddr, &rawVtmonvalue);

                     if (retVtmonApiStatus == HALI_VTMON_STATUS_SUCCESS)
                     {
                          fprintf(&(PtrSessionInfo->OutFileHandle),
                                  " %32s | %13d |",
                                  sensorStr, rawVtmonvalue);

                          temperatureInCelcius = haliVtmonConvertToTemperature(rawVtmonvalue);
                          fprintf(&(PtrSessionInfo->OutFileHandle),
                                  "%11d.%d | %8s\r\n",
                                  temperatureInCelcius / 10,
                                  abs(temperatureInCelcius % 10), "Celsius");
                     }
                     else
                     {
                          fprintf(&(PtrSessionInfo->OutFileHandle),
                                 " %9s | %20s | %13s | %12s | %8s\r\n",
                                 "FAILURE", "..", "..", "..", "..");
                     }
                 }
                 else
                 {
                     switch( apbAddr )
                     {
                          case HALI_VTMON_VOLTAGE_1V_SENSOR_0:
                               sensorStr = "ADCTEMP_VINP0 Connected Voltage";
                               break;

                          case HALI_VTMON_VOLTAGE_1V_SENSOR_2:
                               sensorStr = "Analog Voltage Supply(0.8v)";
                               break;

                          case HALI_VTMON_VOLTAGE_1V_SENSOR_3:
                               sensorStr = "Main Core Supply(0.8v)";
                               break;

                          case HALI_VTMON_VOLTAGE_1P8V_SENSOR:
                               sensorStr = "I/O Voltage Supply(1.8v)";
                               break;

                          default:
                               sensorStr = "ERROR: Unknown sensor";
                               break;
                      }

                      /* Make sure only below voltage sensor will call VTMON function, as they are valid sensor on the Atlas2 */
                      if ((apbAddr == HALI_VTMON_VOLTAGE_1V_SENSOR_0) ||
                          (apbAddr == HALI_VTMON_VOLTAGE_1V_SENSOR_2) ||
                          (apbAddr == HALI_VTMON_VOLTAGE_1V_SENSOR_3) ||
                          (apbAddr == HALI_VTMON_VOLTAGE_1P8V_SENSOR))
                      {
                          retVtmonApiStatus = haliVtmonRead(apbAddr, &rawVtmonvalue);

                          if (retVtmonApiStatus == HALI_VTMON_STATUS_SUCCESS)
                          {
                               fprintf(&(PtrSessionInfo->OutFileHandle),
                                       " %32s | %13d |",
                                       sensorStr, rawVtmonvalue);

                               haliVtmonConvertToVoltage(rawVtmonvalue, apbAddr, &voltage);
                               fprintf(&(PtrSessionInfo->OutFileHandle),
                                       "%13d | %8s\r\n",
                                       voltage, "mv");
                          }
                          else
                          {
                               fprintf(&(PtrSessionInfo->OutFileHandle),
                                      " %9s | %20s | %13s | %12s | %8s\r\n",
                                      "FAILURE", "..", "..", "..", "..");
                          }
                      }
                 }
             }
        }
        /* Get VTMON Operation: read  */
        else if( 0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1],
                        VTMON_READ_STRING) )
        {
            /* Read Mode, make sure correct number of parameters */
            if( PtrSessionInfo->TokenInCmdRcd != 3 )
            {
                return( CLI_STATUS_INVALID_PARAM_NUM );
            }

            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%x%c", (U32*)&apbRead, &invalidChar);

            if( retVal != 1)
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            if (apbRead > HALI_VTMON_VOLTAGE_3P3V_SENSOR)
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            retVtmonApiStatus = haliVtmonRead((HALI_VTMON_APB_ADDR)apbRead, &rawVtmonvalue);

            if (retVtmonApiStatus == HALI_VTMON_STATUS_SUCCESS)
            {
                 fprintf(&(PtrSessionInfo->OutFileHandle),
                         " %9s | %13d |",
                         "SUCCESS", rawVtmonvalue);

                 if ((apbRead >= HALI_VTMON_MAIN_TEMP_SENSOR) && (apbRead <= HALI_VTMON_REMOTE_TEMP_SENSOR_7))
                 {
                     temperatureInCelcius = haliVtmonConvertToTemperature(rawVtmonvalue);
                     fprintf(&(PtrSessionInfo->OutFileHandle),
                              " %8s | %6d.%2d | %8s\r\n",
                              "VTMON TEMP", temperatureInCelcius / 10,
                              abs(temperatureInCelcius % 10), "Celsius");
                 }
                 else if ((apbRead >= HALI_VTMON_VOLTAGE_1V_SENSOR_0) && (apbRead <= HALI_VTMON_VOLTAGE_3P3V_SENSOR))
                 {
                     haliVtmonConvertToVoltage(rawVtmonvalue, (HALI_VTMON_APB_ADDR)apbRead, &voltage);
                     fprintf(&(PtrSessionInfo->OutFileHandle),
                             " %8s | %9d | %8s\r\n",
                             "VTMON VOLT", voltage, "mv");
                 }
                 else
                 {
                     fprintf(&(PtrSessionInfo->OutFileHandle),
                             " %8s | %9s\r\n",
                             "Other VTMON Reg", "..");
                 }
            }
            else
            {
                 fprintf(&(PtrSessionInfo->OutFileHandle),
                        " %9s | %13s | %8s | %9s | %8s\r\n",
                        "FAILURE", "..", "..", "..", "..");
            }
        }
        else if( 0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1],
                             VTMON_ALARM_CONFIG_STRING) )
        {
            /* Alarm/Irq Configuration Operation, make sure correct number of parameters */
            if( PtrSessionInfo->TokenInCmdRcd != 4 )
            {
                return( CLI_STATUS_INVALID_PARAM_NUM );
            }

            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%x%c", (U32*)&type, &invalidChar);
            if( retVal != 1)
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            if (type > HALI_VTMON_LOW_TRIP)
            {
               return( CLI_STATUS_INVALID_PARAMETER );
            }

            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[3], "%x%c", (U32*)&writeValue, &invalidChar);
            if( retVal != 1)
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            if (writeValue > APB_VTMON_TRIP_POINT_MASK)
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            /* Write the value to configure ALARM */
            retVtmonApiStatus = haliVtmonIrqAlarmConfig(HALI_VTMON_ALARM_CONFIGURATION_REG, (HALI_VTMON_TRIP_POINT_TYPE)type, writeValue);

            if (retVtmonApiStatus == HALI_VTMON_STATUS_SUCCESS)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                       " %9s | %13s | %8s | %9s | %8s\r\n",
                       "FAILURE", "..", "..", "..", "..");
            }
        }
        else if( 0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1],
                             VTMON_IRQ_CONFIG_STRING) )
        {
            /* Alarm/Irq Configuration Operation, make sure correct number of parameters */
            if( PtrSessionInfo->TokenInCmdRcd != 4 )
            {
                return( CLI_STATUS_INVALID_PARAM_NUM );
            }

            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%x%c", (U32*)&type, &invalidChar);
            if( retVal != 1)
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            if (type > HALI_VTMON_LOW_TRIP)
            {
               return( CLI_STATUS_INVALID_PARAMETER );
            }

            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[3], "%x%c", (U32*)&writeValue, &invalidChar);
            if( retVal != 1)
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            if (writeValue > APB_VTMON_TRIP_POINT_MASK)
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            /* Write the value to configure IRQ */
            retVtmonApiStatus = haliVtmonIrqAlarmConfig(HALI_VTMON_IRQ_CONFIGURATION_REG, (HALI_VTMON_TRIP_POINT_TYPE)type, writeValue);

            if (retVtmonApiStatus == HALI_VTMON_STATUS_SUCCESS)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                       " %9s | %13s | %8s | %9s | %8s\r\n",
                       "FAILURE", "..", "..", "..", "..");
            }
        }
        else if( 0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1],
                             VTMON_ALARMIRQ_SEL_STRING) )
        {
            /* Alarm/Irq Selection Operation, make sure correct number of parameters */
            if( PtrSessionInfo->TokenInCmdRcd != 3 )
            {
                return( CLI_STATUS_INVALID_PARAM_NUM );
            }

            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%x%c", (U32*)&writeValue, &invalidChar);
            if( retVal != 1)
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            if (writeValue > (APB_VTMON_TEMP_MASK | APB_VTMON_VOLTAGE_MASK))
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            /* Write the value to enable IRQ/ALARM monitor the selected sensor */
            retVtmonApiStatus = haliVtmonIrqAlarmSel(writeValue);

            if (retVtmonApiStatus == HALI_VTMON_STATUS_SUCCESS)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
            }
            else if (retVtmonApiStatus == HALI_VTMON_STATUS_INIT_FAILED)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                       " %9s | %13s | %8s | %9s | %8s\r\n",
                       "FAILURE", "..", "..", "..", "..");
            }
            else
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }
        }
        else
        {
            /* The second parameter to adc command can either be read or config
             * Other parameters are invalid.
            */
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }
    }
    else
    {
        cliStatus = CLI_STATUS_INVALID_PARAM_NUM;
    }

    return cliStatus;
}


/**
 *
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
CLI_STATUS cliSgxInfo( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    S32 regIndex = 0;
    U32 phyCount = 0;
    S32 sgpioInitiator = 0;
    U8 counter = 0;
    U8 invalidChar;
    S32 retReadVal = 0;
    U32 regCount;
    HALI_SGPIO_STATUS sgpioStatus;
    SGX_SGPIO_DATA sgpioData = { 0 };
    PTR_SGX_FLAG_ARRAY ptrSgxFlags = NULL;
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    /* Getting configuration data */
    ptrSgxFlags = sgxGetCfgData();

    /* Get the interface type */
    if( PtrSessionInfo->PtrCmdParams[1] &&
        !memcmp(PtrSessionInfo->PtrCmdParams[1], SGX_SGPIO_STRING, sizeof(SGX_SGPIO_STRING) ) )
    {
        if( ptrSgxFlags != NULL )
        {
            retReadVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%x%c",
                                &regIndex, &invalidChar);

            if( retReadVal != 1 )
            {
                /* Setting to default control register to read */
                regIndex = SGX_SIO_MUX_ID_REVISION;
            }

            retReadVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[3], "%x%c", &sgpioInitiator, &invalidChar);

            if( retReadVal != 1 )
            {
                /* Setting to default sgpio initiator */
                sgpioInitiator = HALI_SGPIO_INITIATOR_NUM_0;
            }

            if( (regIndex > 0) && (regIndex < SGX_NUM_SIO_REG) )
            {
                memset( &sgpioData, 0, sizeof(SGX_SGPIO_DATA) );

                if( (sgpioInitiator >= HALI_SGPIO_INITIATOR_NUM_0) && (sgpioInitiator < HALI_SGPIO_INITIATOR_NUM_MAX) )
                {
                    /* Checking if interface is valid based on given initiator */
                    if( ptrSgxFlags->SgpioIntValid & (1 << sgpioInitiator) )
                    {
                        phyCount = haliSgpioGetDriveCount( (HALI_SGPIO_INITIATOR_NUM)sgpioInitiator );
                        regCount = ((( phyCount * 3 ) + 31 )/ 32);
                        sgpioStatus = sgxSgpioRead( regIndex,
                                                    phyCount,
                                                    (HALI_SGPIO_INITIATOR_NUM)sgpioInitiator,
                                                    &sgpioData );

                        if( sgpioStatus == HALI_SGPIO_SUCCESS )
                        {
                            fprintf( &(PtrSessionInfo->OutFileHandle),
                                     "\r\nSgpio Initiator: %01x"
                                     "\r\nSgx Register                RxData"
                                     "\r\n    %02x      ",
                                     sgpioInitiator, regIndex );
                            for(counter=0; counter < regCount; counter++)
                            {
                                fprintf(&(PtrSessionInfo->OutFileHandle), " %08x ", sgpioData.SData[counter] );
                            }
                        }
                        else
                        {
                            cliStatus = CLI_STATUS_INVALID_PARAM_SGPIO;
                        }
                    }
                    else
                    {
                        cliStatus = CLI_STATUS_INVALID_INTERFACE;
                    }
                }
                else
                {
                    cliStatus = CLI_STATUS_INVALID_INITIATOR;
                }
            }
            else
            {
                cliStatus = CLI_STATUS_INVALID_REGION;
            }
        }
        else
        {
            cliStatus = CLI_STATUS_NO_SGX_DEVICES;
        }
    }
    else if( PtrSessionInfo->PtrCmdParams[1] &&
             !memcmp(PtrSessionInfo->PtrCmdParams[1], SGX_ISTWI_STRING, sizeof(SGX_ISTWI_STRING) ) )
    {
        if( ptrSgxFlags != NULL )
        {
            if( ptrSgxFlags->IstwiIntValid == TRUE )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\n   Address  Channel  AddrValid  Configured  ChannelInit  PinOwnership\r\n");

                for( counter = 0; counter < SGX_MAX_DEV_CNT; counter++ )
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "      %02x       %02x         %02x",
                            ptrSgxFlags->IstwiDevice[counter].Addr.Addr1.Byte,
                            ptrSgxFlags->IstwiDevice[counter].Channel,
                            ptrSgxFlags->IstwiDevice[counter].IstwiAddrValid);

                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "          %02x          %02x          %02x\r\n",
                            ptrSgxFlags->IstwiDevice[counter].DeviceConf,
                            ptrSgxFlags->IstwiDevice[counter].ChannelInit,
                            ptrSgxFlags->IstwiDevice[counter].PinOwnValid);
                }
            }
            else
            {
                cliStatus = CLI_STATUS_INVALID_INTERFACE;
            }
        }
        else
        {
            cliStatus = CLI_STATUS_NO_SGX_DEVICES;
        }
    }
    else
    {
        cliStatus = CLI_STATUS_INVALID_SYNTAX;
    }
    return cliStatus;
}


/**
 *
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
CLI_STATUS cliSgpioInfo( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    U8 invalidChar;
    S32 retReadVal = 0;
    U32 sgpioInitiator = 0;
    BOOL showLedInfo = FALSE;
    BOOL showSGPIOInfo = FALSE;

    do
    {
        switch( PtrSessionInfo->TokenInCmdRcd )
        {
            case 2:
            {
                /* LED sub command */
                if( 0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1],
                        SGPIO_LED_STRING) )
                {
                    showLedInfo = TRUE;
                }
                else
                {
                    cliStatus = CLI_STATUS_INVALID_SYNTAX;
                }
                break;
            }
            case 3:
            {
                /* SGPIO sub command with Initiator number */
                if( 0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1],
                                SGPIO_INITIATOR_STRING) )
                {
                    retReadVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2],
                                        "%d%c", &sgpioInitiator, &invalidChar);

                    if( (1 != retReadVal) ||
                        (HALI_SGPIO_INITIATOR_NUM_MAX <= sgpioInitiator) )
                    {
                        cliStatus = CLI_STATUS_INVALID_SYNTAX;
                    }
                    else
                    {
                        showSGPIOInfo = TRUE;
                    }
                }
                else
                {
                    cliStatus = CLI_STATUS_INVALID_SYNTAX;
                }
                break;
            }
            default:
            {
                cliStatus = CLI_STATUS_INVALID_SYNTAX;
                break;
            }
        }

        if( CLI_STATUS_INVALID_SYNTAX == cliStatus )
        {
            break;
        }

        if( TRUE == showLedInfo )
        {
            /* Display LED Blink pattern information */
            cliSgpioPrintLEDBlinkPatternInfo( PtrSessionInfo );
        }

        if( TRUE == showSGPIOInfo )
        {
            /* Display SGPIO Initiator information */
            cliSgpioPrintInitiatorInfo( PtrSessionInfo, (HALI_SGPIO_INITIATOR_NUM)sgpioInitiator );
        }
    }while( 0 );

    return cliStatus;
}


/**
 *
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
CLI_STATUS cliEccInfo( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    HALI_ECC_BANK_ERR_DETAILS errDetails;
    U32 bank0Cnt, bank1Cnt, eccErrType0, eccErrType1;

    /* Command name and one parameter */
    if( PtrSessionInfo->TokenInCmdRcd == 2 )
    {
        if( strncmp((const char *)PtrSessionInfo->PtrCmdParams[1],
                                   CLI_ECCINFO_ARG_SEC,4) == 0 )
        {
            bank0Cnt = haliEccGetSingleBitErr( HALI_ECC_IMEM_SLICE_ID_0 );
            bank1Cnt = haliEccGetSingleBitErr( HALI_ECC_IMEM_SLICE_ID_1 );
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "Single bit errors: Slice0:0x%08x, Slice1:0x%08x\r\n",
                    bank0Cnt, bank1Cnt );
        }
        else if( strncmp((const char *)PtrSessionInfo->PtrCmdParams[1],
                         CLI_ECCINFO_ARG_GETERRORS,10) == 0 )
        {
            haliEccGetErrDetails( HALI_ECC_IMEM_SLICE_ID_0,
                                  HALI_ECC_ERR_CURRENT,
                                  &errDetails );
            eccErrType0 = errDetails.u.EccErrType;
            haliEccGetErrDetails( HALI_ECC_IMEM_SLICE_ID_1,
                                  HALI_ECC_ERR_CURRENT,
                                  &errDetails );
            eccErrType1 = errDetails.u.EccErrType;
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "OCM errors: Slice0:0x%08x, Slice1:0x%08x\r\n",
                    eccErrType0, eccErrType1 );
        }
        else if( strncmp((const char *)PtrSessionInfo->PtrCmdParams[1],
                                               CLI_ECCINFO_ARG_CLEAR,6) == 0 )
        {
            haliEccClearAllErrors(); //void, does not return success or failure
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "All OCM errors have been cleared on both On Chip Memory banks.\r\n");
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

    return cliStatus;
}


/**
 *
 * @Name:   cliSgpioReadConfigData()
 *
 * @Description: This function reads the SGPIO config data. This function is the
 *               helper function for cliSgpioInfo().
 *
 * @param PtrSessionInfo - Pointer to the CLI session input parameters.
 *
 * @param SgpioInitiator HALI_SGPIO_INITIATOR_NUM_0 for
 *          interface 0, HALI_SGPIO_INITIATOR_NUM_1 for
 *          interface 1, up to HALI_SGPIO_INITIATOR_3 .
 *
 * @param PtrSgpioConfigReg Pointer to SGPIO Config 0
 *
 * @param PtrSgpioVendorSpecific0 Pointer to read Vendor Specific 0 information
 *
 * @param PtrSgpioVendorSpecific1 Pointer to read Vendor Specific 1 information
 *
 *****************************************************************************/
static void cliSgpioReadConfigData(
        PTR_CLI_SESSION_INFO PtrSessionInfo,
        HALI_SGPIO_INITIATOR_NUM SgpioInitiator,
        PTR_HALI_SGPIO_CONFIG_0 PtrSgpioConfigReg,
        PTR_HALI_SGPIO_VENDOR_SPECIFIC_0 PtrSgpioVendorSpecific0,
        PTR_HALI_SGPIO_VENDOR_SPECIFIC_1 PtrSgpioVendorSpecific1 )
{
    /* Read SGPIO Config 0 Information */
    haliSgpioGetSFF8485Regs( HALI_SGPIO_SELECT_CONFIG_SGPIO, 0, 1,
                             (PTR_HALI_SFF_REGS)PtrSgpioConfigReg,
                             SgpioInitiator );

    /* If SGPIO is disabled, clear the data */
    if( FALSE == PtrSgpioConfigReg->Bits.Enable )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\nSGPIO %d is Disabled\r\n", SgpioInitiator);
        fprintf(&(PtrSessionInfo->OutFileHandle),"\r\n%s\r\n",
                gPtrCliPrintHeader);
        PtrSgpioConfigReg->Dword = 0;
        PtrSgpioVendorSpecific0->Dword = 0;
        PtrSgpioVendorSpecific1->Dword = 0;
    }
    else
    {
        /* Read Vendor Specific 0 and Vendor Specific 1 information */
        haliSgpioGetVendorSpecific( SgpioInitiator, PtrSgpioVendorSpecific0,
                                    PtrSgpioVendorSpecific1 );
    }
}


/**
 *
 * @Name:   cliSgpioBitOrderSelRxInfo()
 *
 * @Description: This function reads and displays the Bit Order Select and
 *               SGPIO RX information. This function is the helper function for
 *               cliSgpioInfo().
 *
 * @param PtrSessionInfo - Pointer to the CLI session input parameters.
 *
 * @param SgpioInitiator HALI_SGPIO_INITIATOR_NUM_0,
 *                       HALI_SGPIO_INITIATOR_NUM_1,
 *                       HALI_SGPIO_INITIATOR_NUM_2, or
 *                       HALI_SGPIO_INITIATOR_NUM_3.
 *
 *****************************************************************************/
static void cliSgpioBitOrderSelRxInfo( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                       HALI_SGPIO_INITIATOR_NUM SgpioInitiator )
{
    HALI_SGPIO_BIT_ORDER_SELECT_REGISTER bitOrderSelect;
    PTR_HALI_SGPIO_BIT_ORDER_SELECT_REGISTER ptrBitOrderSelect = NULL;
    HALI_SGPIO_RX_REGISTERS rxDeviceData;
    PTR_HALI_SGPIO_RX_REGISTERS ptrRxDeviceData = NULL;
    U8 driveCount = 0;
    U8 driveIdx;
    U8 port_count = 0;
    U32 count;
    U32 tempData;
    U8 bitOrder;
    U8 drvRcv;

    fprintf(&( PtrSessionInfo->OutFileHandle ),
            "\r\n\nBit Order Select and SGPIO RX for SGPIO %d :-\r\n"
            "%s\r\n",
            SgpioInitiator, gPtrCliPrintHeader);

    /* Display Bit Order Select and SGPIO RX Header For SGPIO */
    fprintf(&( PtrSessionInfo->OutFileHandle ),
            CLI_SGPIO_BITORDER_SGPIORX_HEADER_1 "\r\n");
    fprintf(&( PtrSessionInfo->OutFileHandle ),
            CLI_SGPIO_BITORDER_SGPIORX_HEADER_2 "\r\n", SgpioInitiator, SgpioInitiator);
    fprintf(&(PtrSessionInfo->OutFileHandle),"%s\r\n", gPtrCliPrintHeader);

    /* Get SGPIO drive count */
    driveIdx = driveCount = haliSgpioGetDriveCount( SgpioInitiator );

    /* Read SGPIO RX Data for SGPIO Initiator */
    haliSgpioGetRcvdDeviceData( &(rxDeviceData.Dwords[0]),
                                CLI_MAX_BYTES_RCVD_DATA_BUFSIZE, SgpioInitiator);

    ptrRxDeviceData = &rxDeviceData;

    /* Display Bit Order Select and SGPIO RX data */
    for( count = 0; count < driveCount; count += 4 )
    {
        tempData = count / 4;
        /* Read Bit Order Select for SGPIO Initiator */
        bitOrderSelect = haliSgpioReadBitOrderSelect(
                             (HALI_SGPIO_BIT_ORDER_SELECT_NUMBER)tempData,
                             SgpioInitiator );

        ptrBitOrderSelect = &bitOrderSelect;

        /* Print bit Order Select and SGPIO RX Data */
        for( port_count = 0; port_count < 4; port_count++ )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),"\r\n%02d",
                    count + port_count);

            /* Read 8 bit data of Bit Order Select for each port */
            bitOrder = port_count * 8;
            bitOrder = (U8)((ptrBitOrderSelect->Dword >> bitOrder) & 0xff) ;

            /* Read 3 bit data of ReceiveN for each port */
            drvRcv = port_count * 8;
            drvRcv =
                (U8)(ptrRxDeviceData->ByPort.Receive[tempData].Dword >> drvRcv);
            drvRcv = drvRcv & 0x07;

            /* Print Bit Order Select and RX Data for SGPIO */
            cliSgpioPrintBitOderSelRxData( PtrSessionInfo, driveIdx,
                                           bitOrder, drvRcv );
            if( 0 != driveIdx )
            {
                driveIdx--;
            }
        }
    }

    fprintf(&(PtrSessionInfo->OutFileHandle),"\r\n%s\r\n", gPtrCliPrintHeader);
}


/**
 *
 * @Name:   cliSgpioPrintBitOderSelRxData()
 *
 * @Description: This function displays the Bit Order Select and SGPIO RX
 *               information. This function is the helper function for
 *               cliSgpioInfo().
 *
 * @param PtrSessionInfo - Pointer to the CLI session input parameters.
 *
 * @param DriveCount Drive count for SGPIO
 *
 * @param BitOrder Bit order select for SGPIO
 *
 * @param DrvRcv SGPIO RX data for drive for SGPIO
 *
 *****************************************************************************/
static void cliSgpioPrintBitOderSelRxData( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                           U8 DriveCount, U8 BitOrder, U8 DrvRcv )
{
    /* Display bit order select and SGPIO RX data for SGPIO */
    if( 0 != DriveCount )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "             %02d        0x%02X", BitOrder, DrvRcv);
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "             --        ----");
    }
}


/**
 *
 * @Name:   cliSgpioGetBlinkRate()
 *
 * @Description: This function returns the blink rate in ms/bit. This function
 *               is the helper function for cliSgpioInfo().
 *
 * @param BlinkRate - Pattern per bit
 *
 * @return  rate  Blink rate in ms/bit
 *
 *****************************************************************************/
static U32 cliSgpioGetBlinkRate( U8 BlinkRate )
{
    U32 rate = 0;

    /* Get the value of rate in ms/bit */
    switch( BlinkRate )
    {
        case 1:
        {
            rate = 500;
            break;
        }
        case 2:
        {
            rate = 250;
            break;
        }
        case 3:
        {
            rate = 125;
            break;
        }
        case 4:
        {
            rate = 100;
            break;
        }
        case 5:
        {
            rate = 50;
            break;
        }
        case 6:
        {
            rate = 25;
            break;
        }
        default:
        {
            rate = 0;
            break;
        }
    }

    return rate;
}


/**
 *
 * @Name:   cliSgpioPrintLEDOutput()
 *
 * @Description: This function displays the ON/OFF time for LED generic blink
 *               patterns. This function is the helper function for
 *               cliSgpioInfo().
 *
 * @param PtrSessionInfo - Pointer to the CLI session input parameters.
 *
 * @param Rate - Blink Rate in ms/bit
 *
 * @param BitData - Bit value to display LED status ON/OFF
 *
 * @param LedOutputCount - Output count to display a pair of ON and OFF on
 *          single line
 *
 * @param BitCount - Total bit count for which output is displayed.
 *
 * @param LastBit - Indicates the last bit of the pattern
 *
 *****************************************************************************/
static void cliSgpioPrintLEDOutput( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                    U32 Rate, BOOL BitData,
                                    U8 LedOutputCount, U8 BitCount, BOOL LastBit )
{
    char str[6] = {0};

    if( 1 == BitData )
    {
        strcpy(str, "ON");
    }
    else
    {
        strcpy(str, "OFF");
    }

    /* Only ON/OFF pair is displayed on single line. The next LED OUTPUT
     * data will be displayed on next line.
     */
    if( 2 == LedOutputCount )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),"%s",
                "\r\n                                                    ");
    }

    fprintf(&(PtrSessionInfo->OutFileHandle),
            "%dms %s%s ", BitCount * Rate, str,
            (LastBit == TRUE) ? "" : "," );
}


/**
 *
 * @Name:   cliSgpioDisplayLEDOutput()
 *
 * @Description: This function checks the blink pattern for given length of bits
 *               and displays the ON/OFF time for LED. This function is the
 *               helper function for cliSgpioInfo().
 *
 * @param PtrSessionInfo - Pointer to the CLI session input parameters.
 *
 * @param PatternInfo - OEM Blink Pattern for LED
 *
 * @param Rate - Blink Rate in ms/bit
 *
 *****************************************************************************/
static void cliSgpioDisplayLEDOutput( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                      HALI_LED_BLINK_PATTERN PatternInfo, U32 Rate )
{
    U8 ledOutputCount = 0;
    U8 bitposition = 0;
    U8 currBit = 0;
    U8 prevBit = 0;
    U8 bitCount = 0;

    currBit = PatternInfo.Bits.BitPattern & 0x01;
    prevBit = currBit;
    bitCount = 1;

    for( bitposition = 1;
         bitposition < PatternInfo.Bits.Length;
         bitposition++ )
    {
        currBit = (PatternInfo.Bits.BitPattern >> bitposition) & 1;

        if( currBit != prevBit )
        {
            /* Print LED Output for the bits covered till now. */
            cliSgpioPrintLEDOutput( PtrSessionInfo, Rate, prevBit,
                                    ledOutputCount, bitCount, FALSE );

            if( 2 == ledOutputCount )
            {
                ledOutputCount = 0;
            }
            bitCount = 1;
            ledOutputCount++;
            prevBit = currBit;
        }
        else
        {
            /* Count the bits of same value */
            bitCount++;
        }
    }

    /* Again check for previous bits to ensure output for last set of same bit
     * values is displayed.
     * e.g. For bit pattern 0xF0, the output for 'F' is printed here.
     */
    cliSgpioPrintLEDOutput( PtrSessionInfo, Rate, prevBit,
                            ledOutputCount, bitCount, TRUE );
}


/**
 *
 * @Name:   cliSgpioPrintLEDBlinkPatternInfo()
 *
 * @Description: This function displays the Blink pattern information. This
 *               function is the helper function for cliSgpioInfo().
 *
 * @param PtrSessionInfo - Pointer to the CLI session input parameters.
 *
 *****************************************************************************/
static void cliSgpioPrintLEDBlinkPatternInfo( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    HALI_LED_BLINK_PATTERN genericPatternInfo;
    U8 count = 0;
    U32 rate = 0;

    /* Display OEM blink patters */
    fprintf(&( PtrSessionInfo->OutFileHandle ),
            "\r\n\nOEM Blink Pattern :-\r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle),"%s\r\n",
            gPtrCliPrintHeader);
    fprintf(&( PtrSessionInfo->OutFileHandle ),
            CLI_SGPIO_LED_OEMPAT_HEADER_1 "\r\n");
    fprintf(&( PtrSessionInfo->OutFileHandle ),
            CLI_SGPIO_LED_OEMPAT_HEADER_2 "\r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle),"%s",
            gPtrCliPrintHeader);

    for( count = HALI_LED_BLINK_PATTERN_0;
         count < HALI_LED_BLINK_PATTERN_MAX;
         count++ )
    {
        /* Read OEM blink patterns from registers */
        haliLedGetUserDefinedBlinkPattern( (HALI_LED_BLINK_PATTERN_NUM)count,
                                           &genericPatternInfo );

        /* Display Pattern in hex and bit length */
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\n%d           0x%-14X%-12d",
                count, genericPatternInfo.Bits.BitPattern,
                genericPatternInfo.Bits.Length);

        /* Get Pattern blink rate in ms/bit */
        rate = cliSgpioGetBlinkRate( genericPatternInfo.Bits.Rate );

        fprintf(&(PtrSessionInfo->OutFileHandle), "%-12d", rate);

        /* Test mode. In this case frequency is 75MHz */
        if( 7 == genericPatternInfo.Bits.Rate )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),"Test Mode");
        }
        /* In case if pattern is disabled with rate = 0 or if bit length = 0 */
        else if( (0 == rate) || (0 == genericPatternInfo.Bits.Length) )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),"-");
        }
        else
        {
            cliSgpioDisplayLEDOutput( PtrSessionInfo, genericPatternInfo, rate );
        }
    }

    fprintf(&(PtrSessionInfo->OutFileHandle),"\r\n%s\r\n", gPtrCliPrintHeader);

    /* Display External and Internal Group Pattern */
    cliSgpioPrintBankPattern( PtrSessionInfo );
}


/**
 *
 * @Name:   cliSgpioPrintBankPattern()
 *
 * @Description: This function displays the Group pattern information. This
 *               function is the helper function for cliSgpioInfo().
 *
 * @param PtrSessionInfo - Pointer to the CLI session input parameters.
 *
 *****************************************************************************/
static void cliSgpioPrintBankPattern( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U32 count = 0;
    HALI_LED_BANK bankIdx;
    HALI_LED_STATUS status = HALI_LED_SUCCESS;
    HALI_LED_PATTERN_IDS patternId;
    BOOL invertPattern;
    U8 invChar;

    /* Display External Group Pattern Headers */
    fprintf(&( PtrSessionInfo->OutFileHandle ),
            "\r\n\nExternal Bank Pattern :-\r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle),"%s\r\n",
            gPtrCliPrintHeader);
    fprintf(&( PtrSessionInfo->OutFileHandle ),
            CLI_SGPIO_LED_EXT_INT_PAT_HEADER_1 "\r\n");
    fprintf(&( PtrSessionInfo->OutFileHandle ),
            CLI_SGPIO_LED_EXT_INT_PAT_HEADER_2 "\r\n");
    fprintf(&( PtrSessionInfo->OutFileHandle ),
            CLI_SGPIO_LED_EXT_INT_PAT_HEADER_3 "\r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle),"%s",
            gPtrCliPrintHeader);

    /* Display Patterns for External Banks */
    for( count = 0;
         count < HALI_LED_BANK_MAX_INDEXES;
         count++ )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\n%3d          ", count);

        for( bankIdx = HALI_LED_BANK_1_EXTERNAL;
             bankIdx <= HALI_LED_BANK_3_EXTERNAL;
             bankIdx++ )
        {
            /* External LED Group 1 Configuration */
            status = haliLedGetPatternId( bankIdx,
                    count, &patternId, &invertPattern );
            if( HALI_LED_SUCCESS == status )
            {
                /* Print corresponding pattern ID */
                cliSgpioPrintPattern( PtrSessionInfo,
                        patternId.ExtPattern );

                /* Print invert pattern flag */
                invChar = ( TRUE == invertPattern ) ? 'Y' : 'N';
                fprintf(&(PtrSessionInfo->OutFileHandle), "%c          ", invChar );
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "---          " );
                fprintf(&(PtrSessionInfo->OutFileHandle), "-          " );
            }
        }
    }

    fprintf(&(PtrSessionInfo->OutFileHandle),"\r\n%s\r\n", gPtrCliPrintHeader);
}


/**
 *
 * @Name:   cliSgpioPrintInitiatorInfo()
 *
 * @Description: This function reads and displays the SGPIO configuration
 *               information. This function is the helper function for
 *               cliSgpioInfo().
 *
 * @param PtrSessionInfo - Pointer to the CLI session input parameters.
 *
 * @param SgpioInitiator HALI_SGPIO_INITIATOR_NUM_0,
 *                       HALI_SGPIO_INITIATOR_NUM_1,
 *                       HALI_SGPIO_INITIATOR_NUM_2, or
 *                       HALI_SGPIO_INITIATOR_NUM_3.
 *
 *****************************************************************************/
static void cliSgpioPrintInitiatorInfo( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                        HALI_SGPIO_INITIATOR_NUM SgpioInitiator )
{
    HALI_SGPIO_CONFIG_0 sgpioConfigReg;
    HALI_SGPIO_VENDOR_SPECIFIC_0 sgpioVendorSpecific0;
    HALI_SGPIO_VENDOR_SPECIFIC_1 sgpioVendorSpecific1;
    U8 count;
    U32 tempData0 = 0;

    sgpioConfigReg.Dword = 0;
    do
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\n\nConfiguration settings for SGPIO %d :-\r\n",
                SgpioInitiator );
        fprintf(&(PtrSessionInfo->OutFileHandle),"%s\r\n", gPtrCliPrintHeader);

        /* Read SGPIO Initiator configuration */
        cliSgpioReadConfigData( PtrSessionInfo, SgpioInitiator,
                                &sgpioConfigReg, &sgpioVendorSpecific0,
                                &sgpioVendorSpecific1 );

        /* Return in case of requested SGPIO Initiator is disabled */
        if( FALSE == sgpioConfigReg.Bits.Enable )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),"Initiator Disabled\r\n");
            break;
        }

        for( count = 0; count < SGPIO_CONFIG_STRINGS_MAX; count++ )
        {
            switch( count )
            {
                case 0:
                {
                    /* Display SGPIO CONFIG 0 */
                    tempData0 = sgpioConfigReg.Dword;
                    break;
                }
                case 1:
                {
                    /* Display SgpioEnable */
                    tempData0 = sgpioConfigReg.Bits.Enable;
                    break;
                }
                case 2:
                {
                    /* Display DriveCount */
                    tempData0 = sgpioConfigReg.Bits.DriveCount;
                    break;
                }
                case 3:
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),"\r\n");
                    /* Display SGPIO VENDOR SPECIFIC 0 */
                    tempData0 = sgpioVendorSpecific0.Dword;
                    break;
                }
                case 4:
                {
                    /* Display ClkEnable */
                    tempData0 = sgpioVendorSpecific0.Bits.ClkEnable;
                    break;
                }
                case 5:
                {
                    /* Display SioCtrlODEn */
                    tempData0 = sgpioVendorSpecific0.Bits.SioCtrlOdEn;
                    break;
                }
                case 6:
                {
                    /* Display SioCtrlDoutODEn */
                    tempData0 = sgpioVendorSpecific0.Bits.SioCtrlDoutOdEn;
                    break;
                }
                case 7:
                {
                    /* Display ClkDivide */
                    tempData0 = sgpioVendorSpecific0.Bits.ClkDivide;
                    break;
                }
                case 8:
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),"\r\n");
                    /* Display SGPIO VENDOR SPECIFIC 1 */
                    tempData0 = sgpioVendorSpecific1.Dword;
                    break;
                }
                case 9:
                {
                    /* Display DeviceCount */
                    tempData0 = sgpioVendorSpecific1.Bits.DeviceCount;
                    break;
                }
                case 10:
                {
                    /* Display SLoadMode */
                    tempData0 = sgpioVendorSpecific1.Bits.SloadMode;
                    break;
                }
                case 11:
                {
                    /* Display GPModeCtrl */
                    tempData0 = sgpioVendorSpecific1.Bits.GpModeCtrl;
                    break;
                }
                case 12:
                {
                    /* Display DinLatchMode */
                    tempData0 = sgpioVendorSpecific1.Bits.DinLatchMode;
                    break;
                }
                default:
                {
                    haliAssert( FALSE, FAULT_HAL_UNEXPECTED_VALUE );
                    break;
                }
            }

            cliSgpioPrintConfigSettings( PtrSessionInfo,
                                         ptrSgpioConfigStr[count], tempData0 );
        }

        fprintf(&(PtrSessionInfo->OutFileHandle),"\r\n%s\r\n", gPtrCliPrintHeader);

        cliSgpioBitOrderSelRxInfo( PtrSessionInfo, SgpioInitiator);
    } while( 0 );
}


/**
 *
 * @Name:   cliSgpioPrintConfigSettings()
 *
 * @Description: This function displays the SGPIO configuration information. This
 *               function is the helper function for cliSgpioInfo().
 *
 * @param PtrSessionInfo - Pointer to the CLI session input parameters.
 *
 * @param PtrStr String to display
 *
 * @param SgpioRegData SGPIO Register data. For printing
 *          data for single SGPIO (SGPIO 0,1,2 or 3), this will
 *          hold the data for that SGPIO.
 *
 *****************************************************************************/
static void cliSgpioPrintConfigSettings( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                         const char *PtrStr, U32 SgpioRegData )
{
    U32 freq0 = 0;
    char str0[30] = {0};

    fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n%-28s", PtrStr );

    if( (0 == strcmp(SGPIO_CONFIG_STRING, (const char *)PtrStr)) ||
        (0 == strcmp(SGPIO_VENDOR_SPECIFIC_0_STRING, (const char *)PtrStr)) ||
        (0 == strcmp(SGPIO_VENDOR_SPECIFIC_1_STRING, (const char *)PtrStr)) )
    {
        /* Display the raw hex data present in the register */
        fprintf(&(PtrSessionInfo->OutFileHandle), ": 0x%08X", SgpioRegData );
    }
    else if( 0 == strcmp(SGPIO_CLK_DIVIDE_STRING, (const char *)PtrStr) )
    {
        /* Display '-' if ClkDivide value is out of range */
        if( (CLI_SGPIO_CFG0_CLKDIVIDE_MIN > SgpioRegData) || (CLI_SGPIO_CFG0_CLKDIVIDE_MAX < SgpioRegData) )
        {
            sprintf(str0, "%s", "-");
        }
        else
        {
            /* Calculate frequency from ClkDivide for given SGPIO master */
            freq0 = cliSgpioCalFreq( SgpioRegData );
            if( 1000 <= freq0 )
            {
                sprintf(str0, "%d.%dkHz (0x%X)",
                        freq0 / 1000, freq0 % 1000, SgpioRegData);
            }
            else
            {
                sprintf(str0, "%dHz (0x%X)", freq0, SgpioRegData);
            }
        }

        fprintf(&(PtrSessionInfo->OutFileHandle), ": %s", str0 );
    }
    else
    {
        /* Display the data for single SGPIO (SGPIO 0 or 1) */
        fprintf(&(PtrSessionInfo->OutFileHandle), ": %d", SgpioRegData );
    }
}


/**
 *
 * @Name:   cliSgpioCalFreq()
 *
 * @Description: This function calculates frequency from clock divide. This
 *               function is the helper function for cliSgpioInfo().
 *
 * @param ClkDivide Clock divide value for the Sio Clock
 *
 * @return  Frequency Value in Hz.
 *
 *****************************************************************************/
static U32 cliSgpioCalFreq( U32 ClkDivide )
{
    U32 freq = 0;

    /* Calculate the frequency of SioClk
     * Ref. EDS 3.0 for Vendor Specific 0
     */
    freq = ( ClkDivide * 8 ) + 1;
    freq *= 2;
    freq = 300000000 / freq;
    return freq;
}


/**
 *
 * @Name:   cliSgpioPrintPattern()
 *
 * @Description: This function displays the LED pattern ID
 *               string. This function is the helper function
 *               for cliSgpioInfo().
 *
 * @param PtrSessionInfo - Pointer to the CLI session input parameters.
 *
 * @param Data Pattern IDs for External LED Bank
 *
 *****************************************************************************/
static void cliSgpioPrintPattern( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                  U32 Data )
{
    U32 tempData;
    char str[14] = {0};

    /* Check for Pattern IDs for Internal and External Group */
    switch( Data )
    {
        case HALI_LED_PATTERN_OFF:
        {
            strcpy(str, "OFF");
            break;
        }
        case HALI_LED_PATTERN_ON:
        {
            strcpy(str, "ON");
            break;
        }
        /* Generic Blink Pattern Generator for internal and
         * external groups
         */
        case HALI_LED_USER_DEFINED_PATTERN_0:
        case HALI_LED_USER_DEFINED_PATTERN_1:
        case HALI_LED_USER_DEFINED_PATTERN_2:
        case HALI_LED_USER_DEFINED_PATTERN_3:
        case HALI_LED_USER_DEFINED_PATTERN_4:
        case HALI_LED_USER_DEFINED_PATTERN_5:
        case HALI_LED_USER_DEFINED_PATTERN_6:
        case HALI_LED_USER_DEFINED_PATTERN_7:
        {
            tempData = Data - HALI_LED_USER_DEFINED_PATTERN_0;
            snprintf(str, 6, "PAT_%d", tempData);
            break;
        }
        case HALI_LED_ACTIVITY:
        {
            strcpy(str, "PORT_ACT");
            break;
        }
        case HALI_LED_ACTIVITY_TRAILING_EDGE:
        {
            strcpy(str, "TRL_EDGE");
            break;
        }
        case HALI_LED_EXT_DATA_BANK_1:
        {
            strcpy(str, "BANK_1");
            break;
        }
        case HALI_LED_EXT_DATA_BANK_2:
        {
            strcpy(str, "BANK_2");
            break;
        }
        default:
        {
            strcpy(str, "0");
            break;
        }
    }
    fprintf(&(PtrSessionInfo->OutFileHandle), "%-13s", str);
}


/**
 *
 * @Name:   cliDate()
 *
 * @Description: This command allows the user to display or set the UTC
 *               system clock
 *
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliDate( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U64 currSysClock, currUptime;
    U64 newSysClock;
    time_t currTimeInSecs, newTimeInSecs;
    struct tm newDate;
    U8  invalidChar = 0;
    char *strDate;
    CLI_DATE_ARG arg;
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    U32 IssuerID;
    U32 HoldTimeSyncDuration;
    SM_API_INTF_CMD_REQ smApiIntfCmdReq = {0};
    SMAPI_SET_SWITCH_TIME_REQ setSwitchTimeReq;
    SMAPI_STATUS status;

    arg = CLI_DATE_ARG_DEFAULT;

    memset((void *)&newDate, 0, sizeof(struct tm));

    if(PtrSessionInfo->TokenInCmdRcd > 1)
    {
        /* number of tokens must be greater than one */

        /* analyze the 2nd token */

        if( (strcmp(CLI_DATE_TOKEN_HELP, (const char *)PtrSessionInfo->PtrCmdParams[1]) == 0) )
        {
            arg = CLI_DATE_ARG_HELP;
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n Command Syntax:\r\n %s\r\n",
                    PtrSessionInfo->PtrCurCommand->OneLineHelp);
        }
        else if( (strcmp(CLI_DATE_TOKEN_SET, (const char *)PtrSessionInfo->PtrCmdParams[1]) == 0) )
        {
            arg = CLI_DATE_ARG_SET;
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }

        /* check for a 3rd token */
        if( cliStatus == CLI_STATUS_SUCCESS )
        {
            if(  PtrSessionInfo->TokenInCmdRcd > 2 )
            {
                if( arg == CLI_DATE_ARG_DEFAULT )
                {
                    cliStatus = CLI_STATUS_INVALID_PARAMETER;
                }
                else if( arg == CLI_DATE_ARG_SET )
                {
                    if( (sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%4d%2d%2d%2d%2d%2d%c",
                                &(newDate.tm_year), &(newDate.tm_mon), &(newDate.tm_mday),
                                &(newDate.tm_hour), &(newDate.tm_min), &(newDate.tm_sec),
                                &invalidChar) != 6) )
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nERROR - Couldn't parse the input date/time\r\n");
                        cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    }
                    else
                    {
                        /* Now check each time/date component for appropriate range values */
                        if( (newDate.tm_year < CLI_DATE_YEAR_MIN) || (newDate.tm_year > CLI_DATE_YEAR_MAX) )
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "\r\n\nInput Year (%d) is not valid.  Year must be %d - %d\r\n",
                                    newDate.tm_year, CLI_DATE_YEAR_MIN, CLI_DATE_YEAR_MAX);
                            cliStatus = CLI_STATUS_INVALID_PARAMETER;
                        }
                        if( (newDate.tm_mon < CLI_DATE_MONTH_MIN) || (newDate.tm_mon > CLI_DATE_MONTH_MAX) )
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "\r\n\nInput Month (%d) is not valid.  Month must be %d - %d\r\n",
                                    newDate.tm_mon, CLI_DATE_MONTH_MIN, CLI_DATE_MONTH_MAX);
                            cliStatus = CLI_STATUS_INVALID_PARAMETER;
                        }
                        if( (newDate.tm_mday < CLI_DATE_DAY_MIN) || (newDate.tm_mday > CLI_DATE_DAY_MAX) )
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "\r\n\nInput Day (%d) is not valid.  Day must be %d - %d\r\n",
                                    newDate.tm_mday, CLI_DATE_DAY_MIN, CLI_DATE_DAY_MAX);
                            cliStatus = CLI_STATUS_INVALID_PARAMETER;
                        }
                        if( (newDate.tm_hour < CLI_DATE_HOUR_MIN) || (newDate.tm_hour > CLI_DATE_HOUR_MAX) )
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "\r\n\nInput Hour (%d) is not valid.  Hour must be %d - %d\r\n",
                                    newDate.tm_hour, CLI_DATE_HOUR_MIN, CLI_DATE_HOUR_MAX);
                            cliStatus = CLI_STATUS_INVALID_PARAMETER;
                        }
                        if( (newDate.tm_min < CLI_DATE_MINUTES_MIN) || (newDate.tm_min > CLI_DATE_MINUTES_MAX) )
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "\r\n\nInput Minutes (%d) is not valid.  Minutes must be %d - %d\r\n",
                                    newDate.tm_min, CLI_DATE_MINUTES_MIN, CLI_DATE_MINUTES_MAX);
                            cliStatus = CLI_STATUS_INVALID_PARAMETER;
                        }
                        if( (newDate.tm_sec < CLI_DATE_SEC_MIN) || (newDate.tm_sec > CLI_DATE_SEC_MAX) )
                        {
                            fprintf( &( PtrSessionInfo->OutFileHandle ),
                                     "\r\n\nInput Seconds (%d) is not valid.  Seconds must be %d - "
                                     "%d\r\n",
                                     newDate.tm_sec, CLI_DATE_SEC_MIN, CLI_DATE_SEC_MAX );
                            cliStatus = CLI_STATUS_INVALID_PARAMETER;
                        }
                    }
                    // optional arguments for smAPI command. if not specified, use default values of
                    // CLI and 0.
                    if( PtrSessionInfo->TokenInCmdRcd > 3 )
                    {
                        if( sscanf( (const char *)PtrSessionInfo->PtrCmdParams[3], "%d%c",
                                    &IssuerID , &invalidChar) != 1 )
                        {
                            cliStatus = CLI_STATUS_INVALID_PARAMETER;
                        }
                    }
                    else
                    {
                        IssuerID = SMAPI_SWITCH_TIME_ISSUER_CLI;
                    }
                    if( PtrSessionInfo->TokenInCmdRcd > 4 )
                    {
                        if( sscanf( (const char *)PtrSessionInfo->PtrCmdParams[4], "%d%c",
                                    &HoldTimeSyncDuration, &invalidChar ) != 1 )
                        {
                            cliStatus            = CLI_STATUS_INVALID_PARAMETER;
                            HoldTimeSyncDuration = 0;
                        }
                        if( HoldTimeSyncDuration > MAX_HOLD_TIME_SYNC_DURATION_MS )
                        {
                            fprintf(
                                &( PtrSessionInfo->OutFileHandle ),
                                "\r\n\nHoldTimeSyncDuration Input is too high. \r\nTime Sync command will proceed "
                                    "with max value HoldTimeSyncDuration of %d ms.\r\n",
                                MAX_HOLD_TIME_SYNC_DURATION_MS );
                        }
                    }
                    else
                    {
                        HoldTimeSyncDuration = 0;
                    }
                }
                else
                {
                    cliStatus = CLI_STATUS_INVALID_PARAMETER;
                }
            }
            else if( arg == CLI_DATE_ARG_SET )
            {
                /* the 'set' argument requires an argument after it but one wasn't found */
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
            }
        }
    }

    if( cliStatus == CLI_STATUS_SUCCESS )
    {
        if( arg == CLI_DATE_ARG_DEFAULT )
        {
            /* display the UTC current date/time and uptime */
            currSysClock = haliOsGetSystemClock();
            currTimeInSecs = currSysClock.Value / 1000ULL;
            strDate = ctime(&currTimeInSecs);

            if( strDate != NULL )
            {
               *(strchr(strDate, '\n')) = '\0';
               fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n\n%s (UTC)\r\n",strDate);
            }

            /* calculate uptime as milliseconds */
            currUptime.Value = TIME_TICKS_TO_MS( haliOsGetTimeStamp().Value );

            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "Current uptime is %llu days, %llu hours, %llu minutes, %llu seconds\r\n",
                    currUptime.Value / (24 * 60 * 60 * 1000),
                    (currUptime.Value / (60 * 60 * 1000)) % 24,
                    (currUptime.Value / (60 * 1000)) % 60,
                    (currUptime.Value / 1000) % 60);
        }
        else if( arg == CLI_DATE_ARG_SET )
        {
            /* attempt to set the UTC system clock to a new value */

            /* The tm_year field in the tm struct is defined as the number of years since 1900 */
            newDate.tm_year -= 1900;

            /* The tm_mon field is zero based so adjust our 1-based value */
            newDate.tm_mon -= 1;

            newTimeInSecs = mktime(&newDate);

            if( (int)newTimeInSecs == -1 )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\n\nProblem converting input to a time value (%lu)\r\n", newTimeInSecs);
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
            }
            else
            {
                newSysClock.Value = newTimeInSecs * 1000ULL;

                // call SM API for time sync
                smApiIntfCmdReq.CliDebug = TRUE;
                // No transport header needed for CLI
                smApiIntfCmdReq.TransRspHdrLenBytes = smApiIntfCmdReq.TransMaxPayloadBytes = 0;
                smApiIntfCmdReq.smApiSendRspCbFunc = NULL;
                smApiIntfCmdReq.Context = NULL;

                smApiIntfCmdReq.CmdId = SMAPI_CMD_SET_SWITCH_TIME;
                smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_SET_SWITCH_TIME_REQ);

                setSwitchTimeReq.HoldTimeSyncDuration = HoldTimeSyncDuration;
                setSwitchTimeReq.IssuerID = IssuerID;
                setSwitchTimeReq.NewTimeStamp.high32 = newSysClock.Field.High;
                setSwitchTimeReq.NewTimeStamp.low32 = newSysClock.Field.Low;

                status = smApiCmdHandler(&smApiIntfCmdReq, (PU8)(&setSwitchTimeReq));

                switch(status)
                {
                    case SMAPI_STATUS_DISABLED:
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\nSM API for setting switch time must be enabled to change the switch time. Time not updated.\r\n");
                        break;
                    }
                    case SMAPI_STATUS_SUCCESS:
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\nTime updated successfully. Check fwtrace for trace timestamp status.\r\n");
                        break;
                    }
                    case SMAPI_STATUS_NO_RESOURCE:
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\nTime update was blocked. Check fwtrace for details.\r\n");
                        break;
                    }
                    case SMAPI_STATUS_UNSUPPORTED:
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\nTime not updated. Host must use HoldTimeSyncDuration of 0.\r\n");
                        break;
                    }
                    case SMAPI_STATUS_INVALID_DATA:
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\nTime not updated. IssuerID is invalid. Check 'help date' for details.\r\n");
                        break;
                    }
                    default:
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\nTime not updated. Check fwtrace for details.\r\n");
                    }

                }

            }
        }
    }
    return cliStatus;
}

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
CLI_STATUS cliIsrPerfCmdHandler( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U32 intSource;
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;

    if( PtrSessionInfo->TokenInCmdRcd > 1 )
    {
        if( (strcmp("reset", (const char *)PtrSessionInfo->PtrCmdParams[1]) == 0) )
        {
            for( intSource = 0; intSource < HALI_INTR_NUM_SOURCES; intSource++ )
            {
                gIsrPerformanceTiming[intSource].Count = 0;
                gIsrPerformanceTiming[intSource].MinTime = 0xFFFF;
                gIsrPerformanceTiming[intSource].MaxTime = 0;
                gIsrPerformanceTiming[intSource].TotalTime = 0;
            }
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "\r\n Interrupt profiling data successfully reset\r\n");
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }
    }
    else
    {
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "\r\n\nInterrupt Source                               Count     Max Time     Min Time     Avg Time\r\n"
                 "========================================================================================================\r\n" );
        for( intSource = 0; intSource < HALI_INTR_NUM_SOURCES; intSource++ )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "%-30.30s",
                    gIsrPerformanceTiming[intSource].IrqName);
            fprintf(&(PtrSessionInfo->OutFileHandle), "%20llu     ",
                    gIsrPerformanceTiming[intSource].Count);
            fprintf(&(PtrSessionInfo->OutFileHandle), "%5d us     ",
                    gIsrPerformanceTiming[intSource].MaxTime);
            fprintf(&(PtrSessionInfo->OutFileHandle), "%5d us     ",
                    gIsrPerformanceTiming[intSource].MinTime == 0xFFFF ? 0 : gIsrPerformanceTiming[intSource].MinTime);

            /* Check for a max'd out total time or count.  We can't get an accurate average if the total time or
             * count has maxed out.
             */
            if( (gIsrPerformanceTiming[intSource].TotalTime == 0xFFFFFFFFFFFFFFFF) ||
                (gIsrPerformanceTiming[intSource].Count == 0xFFFFFFFFFFFFFFFF) )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "overflow\r\n");
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "%5lld us\r\n",
                        gIsrPerformanceTiming[intSource].TotalTime / gIsrPerformanceTiming[intSource].Count);
            }
        }
    }

    return cliStatus;
}

#endif /* IRQ_PERFORMANCE_TRACKING */


/* Buffer size for reading chunks of the coredump image.  This should be
 * divisible by 4.
 */
#define COREDUMP_BUF_LEN     (512)

/**
 *
 * @Name:   cliCoreDumpPrintFwRevSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of a firmware revision section of a coredump image.
 *
 * @param PtrSessionInfo    - Pointer to the CLI session information structure.
 * @param PtrSectionHeader  - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 * @param PtrSwitchOpMode   - Pointer to be populated with switch operating mode
 *                            at the time of coredump generation
 *
 *****************************************************************************/
void cliCoreDumpPrintFwRevSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                   PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                   U32 SectionDataOffset,
                                   PU8 PtrSwitchOpMode )
{
    HALI_COREDUMP_SECTION_FWREV fwRevData;
    CHAR *ptrErrStr = NULL;

    if (oemCoreDumpReadHandler(
            SectionDataOffset,
            sizeof(HALI_COREDUMP_SECTION_FWREV),
            (PU8)&fwRevData ) == HALI_COREDUMP_STATUS_SUCCESS )
    {
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "\r\n"
                 "-------------------------\r\n"
                 "HW & FW DETAILS\r\n"
                 "-------------------------\r\n\n" );

        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "Switch          : PEX%s %02X (%s lane, %s part)\r\n",
                 (fwRevData.ChipDevID == PCI_DEVICE_ID_PEX89000_HLC) ? "89000 HLC" :
                   (fwRevData.ChipDevID == PCI_DEVICE_ID_PEX89000_LLC) ? "89000 LLC" : "???",
                 fwRevData.ChipRevLevel,
                 (fwRevData.HwBondOption == HALI_BOND_OPTION_16) ? "16" :
                   (fwRevData.HwBondOption == HALI_BOND_OPTION_24) ? "24" :
                   (fwRevData.HwBondOption == HALI_BOND_OPTION_32) ? "32" :
                   (fwRevData.HwBondOption == HALI_BOND_OPTION_48) ? "48" :
                   (fwRevData.HwBondOption == HALI_BOND_OPTION_72) ? "72" :
                   (fwRevData.HwBondOption == HALI_BOND_OPTION_88) ? "88" :
                   (fwRevData.HwBondOption == HALI_BOND_OPTION_104) ? "104" :
                   (fwRevData.HwBondOption == HALI_BOND_OPTION_136) ? "136" :
                   (fwRevData.HwBondOption == HALI_BOND_OPTION_144) ? "144" :
                   "??",
                 (fwRevData.SecureMode == TRUE) ? "Secure" : "Non-Secure" );

        /* Unique silicon ID */
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "Unique 72-bit ID: %02X-%08X-%08X\r\n",
                 fwRevData.UniqueSiliconID.SiliconIdComponent_Byte8,
                 fwRevData.UniqueSiliconID.SiliconIdComponent_DW1,
                 fwRevData.UniqueSiliconID.SiliconIdComponent_DW0 );

        /* Return the operating mode of switch at the time of coredump generation */
        *PtrSwitchOpMode = fwRevData.OperatingMode;

        fprintf( &(PtrSessionInfo->OutFileHandle), "Active Firmware : %s (Mode: %s)\r\n",
                 (fwRevData.ActiveFwRegion == HALI_COREDUMP_ACTIVE_FWREGION_BOOT) ? "Boot Image" :
                   (fwRevData.ActiveFwRegion == HALI_COREDUMP_ACTIVE_FWREGION_COPY1) ? "Firmware Copy 1" :
                   (fwRevData.ActiveFwRegion == HALI_COREDUMP_ACTIVE_FWREGION_COPY2) ? "Firmware Copy 2" :
                   (fwRevData.ActiveFwRegion == HALI_COREDUMP_ACTIVE_FWREGION_RAM) ? "RAM Image" :
                   "Unknown Image",
                 (fwRevData.OperatingMode == PMG_SW_MODE_BASE) ? "Base Switch (BSW)" :
                   (fwRevData.OperatingMode == PMG_SW_MODE_SMART_SWITCH) ? "Smart Switch (SSW)" :
                   "Unknown" );

        fprintf(&(PtrSessionInfo->OutFileHandle), "Firmware Version: ");
        if( fwRevData.FWVersion.Word != 0 )
        {
            fprintf( &(PtrSessionInfo->OutFileHandle), "%d.%d.%d.%d\r\n",
                     fwRevData.FWVersion.Struct.Major,
                     fwRevData.FWVersion.Struct.Minor,
                     fwRevData.FWVersion.Struct.Unit,
                     fwRevData.FWVersion.Struct.Dev );
        }
        else
        {
            fprintf( &(PtrSessionInfo->OutFileHandle), "<N/A>\r\n" );
        }

        /* SDK component versions */
        fprintf( &(PtrSessionInfo->OutFileHandle), "SDK components  : " );

        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "HAL: %d.%d.%d.%d    ",
                 fwRevData.HalLibVersion.Struct.Major,
                 fwRevData.HalLibVersion.Struct.Minor,
                 fwRevData.HalLibVersion.Struct.Unit,
                 fwRevData.HalLibVersion.Struct.Dev );

        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "SPI: %d.%d.%d.%d    ",
                 fwRevData.SpiLibVersion.Struct.Major,
                 fwRevData.SpiLibVersion.Struct.Minor,
                 fwRevData.SpiLibVersion.Struct.Unit,
                 fwRevData.SpiLibVersion.Struct.Dev );

        if( fwRevData.SesLibVersion.Word != 0 )
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "SES: %d.%d.%d.%d\r\n",
                     fwRevData.SesLibVersion.Struct.Major,
                     fwRevData.SesLibVersion.Struct.Minor,
                     fwRevData.SesLibVersion.Struct.Unit,
                     fwRevData.SesLibVersion.Struct.Dev );
        }
        else
        {
            fprintf( &(PtrSessionInfo->OutFileHandle), "SES: N/A\r\n" );
        }
    }
    else
    {
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "ERROR: Unable to read firmware revision section information\r\n" );
    }

    SectionDataOffset += sizeof(HALI_COREDUMP_SECTION_FWREV);

    ptrErrStr = cliCoreDumpPrintSwInfo( PtrSessionInfo,
                                        SectionDataOffset,
                                        fwRevData.OperatingMode);
    if( ptrErrStr != NULL )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), ptrErrStr);
    }
}


/**
 *
 * @Name:   cliCoreDumpPrintHwRegSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of an hardware registers section of a coredump image.
 *
 * @param PtrSessionInfo    - Pointer to the CLI session information structure.
 * @param PtrSectionHeader  - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
void cliCoreDumpPrintHwRegSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                   PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                   U32 SectionDataOffset)
{
    HALI_COREDUMP_SECTION_HW_REGS_HEADER hwRegsHdr;
    PTR_HALI_COREDUMP_SECTION_HW_REGS    ptrHwRegs;
    U32                                  count;

    if( oemCoreDumpReadHandler(
            SectionDataOffset,
            sizeof(HALI_COREDUMP_SECTION_HW_REGS_HEADER),
            (PU8)&hwRegsHdr ) == HALI_COREDUMP_STATUS_SUCCESS )
    {
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "\r\n"
                 "-------------------------\r\n"
                 "Hardware Register DETAILS\r\n"
                 "-------------------------\r\n\n" );
        if( hwRegsHdr.RegCount == 0 || hwRegsHdr.RegCount == 0xFFFF )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "Unable to read the number of registers\r\n");
            return;
        }

        ptrHwRegs = haliMalloc( HALI_MEMORY_ID_IMEM, (hwRegsHdr.RegCount * sizeof(HALI_COREDUMP_SECTION_HW_REGS)) );
        if( ptrHwRegs == NULL )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "Temporary buffer allocation failed: hw info dump aborted\r\n");
            return;
        }

        if( oemCoreDumpReadHandler(
                (SectionDataOffset + sizeof(HALI_COREDUMP_SECTION_HW_REGS_HEADER)),
                (hwRegsHdr.RegCount * sizeof(HALI_COREDUMP_SECTION_HW_REGS)),
                (PU8)ptrHwRegs ) == HALI_COREDUMP_STATUS_SUCCESS )
        {
            for( count=0; count < hwRegsHdr.RegCount; count++)
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "0x%08X: 0x%08X      ",
                         (U32)(ptrHwRegs[count].Addr), ptrHwRegs[count].Val );

                if( count % 3 == 2)
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle), "\n\r");
                }
            }
        }
        else
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                    "ERROR: Unable to read Hardware Registers section\r\n" );
        }

        haliFree( ptrHwRegs );
    }
    else
    {
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "ERROR: Unable to read Hardware Registers section information\r\n" );
    }
}


/**
 *
 * @Name:   cliCoreDumpPrintExecContextSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of an execution context section of a coredump image.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param PtrSectionHeader - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 *
 *****************************************************************************/
void cliCoreDumpPrintExecContextSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                         PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                         U32 SectionDataOffset )
{
    HALI_COREDUMP_STATUS readStatus;
    U8 buffer[COREDUMP_BUF_LEN];
    PU8 ptrMem;
    PTR_HALI_COREDUMP_SECTION_EXEC_CONTEXT ptrECData;
    U32 numBuffers;
    U32 partialBufSize;
    U32 stackDataOffset;
    U32 stackAddress;
    U32 bytesToCopy;
    U32 bufCount;
    U32 bufLen;
    U32 count;

    /* Read up to the stack data portion of the section */
    readStatus = oemCoreDumpReadHandler(SectionDataOffset,
                                        OFFSETOF(HALI_COREDUMP_SECTION_EXEC_CONTEXT, StackData),
                                        buffer);

    if( readStatus == HALI_COREDUMP_STATUS_SUCCESS )
    {
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "\r\n-------------------------\r\n"
                 "EXECUTION CONTEXT DETAILS\r\n"
                 "-------------------------\r\n\n" );

        ptrECData = (PTR_HALI_COREDUMP_SECTION_EXEC_CONTEXT)&buffer;

        if( ptrECData->Flags.Bits.Valid == TRUE )
        {
            /* stash the stack pointer address */
            stackAddress = ptrECData->Registers.r13_prev;

            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "CPU Registers:\r\n"
                     "   R0: 0x%08X    R1: 0x%08X\r\n"
                     "   R2: 0x%08X    R3: 0x%08X\r\n"
                     "   R4: 0x%08X    R5: 0x%08X\r\n"
                     "   R6: 0x%08X    R7: 0x%08X\r\n"
                     "   R8: 0x%08X    R9: 0x%08X\r\n"
                     "  R10: 0x%08X   R11: 0x%08X\r\n"
                     "  R12: 0x%08X   R13: 0x%08X (Stack Ptr)\r\n"
                     "  R14: 0x%08X (Link Reg - Prev: 0x%08X)\r\n"
                     " SPSR: 0x%08X\r\n",
                     ptrECData->Registers.r0, ptrECData->Registers.r1,
                     ptrECData->Registers.r2, ptrECData->Registers.r3,
                     ptrECData->Registers.r4, ptrECData->Registers.r5,
                     ptrECData->Registers.r6, ptrECData->Registers.r7,
                     ptrECData->Registers.r8, ptrECData->Registers.r9,
                     ptrECData->Registers.r10, ptrECData->Registers.r11,
                     ptrECData->Registers.r12, ptrECData->Registers.r13_prev,
                     ptrECData->Registers.r14, ptrECData->Registers.r14_prev,
                     ptrECData->Registers.cpsr_prev );

            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "\r\n"
                     "Extended CPU Registers:\r\n"
                     "   DFSR: 0x%08X   DFAR: 0x%08X\r\n"
                     "   IFSR: 0x%08X   IFAR: 0x%08X\r\n"
                     "  SCTLR: 0x%08X   ISR: 0x%08X\r\n\n",
                     ptrECData->Registers.dfsr, ptrECData->Registers.dfar,
                     ptrECData->Registers.ifsr, ptrECData->Registers.ifar,
                     ptrECData->Registers.sctlr, ptrECData->Registers.isr );

            // Display ARM Exception type
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     ARM_EXCEPTION_TYPE_STR(ptrECData->Registers.Exception));

            // Decode data fault or instruction fault register
            if ((ptrECData->Registers.Exception == ARM_ABORT_EXCEPTION) ||
                (ptrECData->Registers.Exception == ARM_PREFETCH_EXCEPTION))
            {
                cliDecodeFaultStatusRegister(PtrSessionInfo, ptrECData->Registers,
                            (ptrECData->Registers.Exception == ARM_ABORT_EXCEPTION) ? TRUE : FALSE );
            }

            if( ptrECData->Registers.pexdataabort )
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "DataAbort accessing PEX, all PEX register access will be skipped\r\n" );
            }
            else
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "AXI to AI (604010xxh): 0x%08X 0x%08X 0x%08X 0x%08X\r\n",
                         ptrECData->Registers.axi2ai_reg0,
                         ptrECData->Registers.axi2ai_reg1,
                         ptrECData->Registers.axi2ai_reg2,
                         ptrECData->Registers.axi2ai_reg3 );
            }

            /* Display the SMM watchdog counters */
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "SMM watchdog cntrs: 0x%08X\r\n",
                     ptrECData->Registers.smmWd );

            /* We read the stack data in chunks to save memory on the local stack.  Calculate
             * the number of chunks we need
             */
            bufLen = sizeof(buffer);
            numBuffers = HALI_COREDUMP_EXEC_CONTEXT_STACK_SIZE / bufLen;
            partialBufSize = HALI_COREDUMP_EXEC_CONTEXT_STACK_SIZE % bufLen;
            if( partialBufSize != 0 )
            {
                numBuffers++;
            }

            stackDataOffset = SectionDataOffset +
                              OFFSETOF(HALI_COREDUMP_SECTION_EXEC_CONTEXT, StackData);

            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "\nStack Data:\r\n"
                     "\r\n Address %9s%d%9s%d%9s%d%8s%d\r\n"
                     "==================================================",
                     " ", 0, " ", 4, " ", 8, " ", 12 );

            for( bufCount = 0; bufCount < numBuffers; bufCount++ )
            {
                memset(buffer, 0, bufLen);

                if( (bufCount == numBuffers - 1) && (partialBufSize != 0) )
                {
                    bytesToCopy = partialBufSize;
                }
                else
                {
                    bytesToCopy = bufLen;
                }
                readStatus = oemCoreDumpReadHandler(stackDataOffset, bytesToCopy, buffer);

                if( readStatus == HALI_COREDUMP_STATUS_SUCCESS )
                {
                    ptrMem = buffer;
                    for( count = 0; count < BYTES_TO_DWORDS( bytesToCopy ); count++ )
                    {
                        /* Print Address using the SP value from the execution context */
                        if( (count % 4) == 0 )
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n%08x ", stackAddress);
                        }

                        /* Display memory contents. */
                        fprintf(&(PtrSessionInfo->OutFileHandle), "  %08X", *((PU32)ptrMem));

                        /* Move to Next memory location. */
                        ptrMem       += sizeof(U32);
                        stackAddress += sizeof(U32);
                    }
                }
                else
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "Problem reading execution context section information\r\n");
                }

                stackDataOffset += bytesToCopy;
            }
            /* Move cursor to next line */
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
        }
        else
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "No valid execution context found\r\n");
        }
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "Problem reading execution context section information\r\n");
    }
}


/**
 *
 * @Name:   cliCoreDumpPrintThreadStack()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of a thread's stack data in coredump image.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 *
 * @return U32 - Number of bytes processed in the section,
 *               '0' denotes no additional data can be processed;
 *               this can be due to end-of-image or some run time error.
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
U32 cliCoreDumpPrintThreadStack( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                 U32 SectionDataOffset )
{
    PU8 ptrBuffer;
    PU8 ptrMem;
    PTR_HALI_COREDUMP_SECTION_THREAD_STACK_HDR ptrThreadStackHdr;
    U32 numBuffers;
    U32 partialBufSize;
    U32 updatedImageOffset;
    U32 stackAddress;
    U32 stackUsed;
    U32 bytesToCopy;
    U32 bufCount;
    U32 count;

    ptrBuffer = haliMalloc(HALI_MEMORY_ID_IMEM, COREDUMP_BUF_LEN);
    if( ptrBuffer == NULL )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "Temporary buffer allocation failed: thread stack dump aborted\r\n");
        return( 0 );    /* return '0' to indicate failure */
    }

    updatedImageOffset = SectionDataOffset;

    /* read thread stack meta data (everything preceeding actual stack data) */
    count = sizeof(HALI_COREDUMP_SECTION_THREAD_STACK_HDR);
    if( oemCoreDumpReadHandler(
            updatedImageOffset,
            count,
            ptrBuffer ) == HALI_COREDUMP_STATUS_SUCCESS )
    {
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "\n%s\r\n"
                 "  ID    Name                       Start    Curr Ptr   Size   Max Used\r\n"
                 "%s\r\n",
                 gPtrCliPrintHeader,
                 gPtrCliPrintHeader );

        ptrThreadStackHdr = (PTR_HALI_COREDUMP_SECTION_THREAD_STACK_HDR)ptrBuffer;
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "%07X %-26s %07X  %07X %7d  %7d\r\n",
                 (U32)ptrThreadStackHdr->Id, ptrThreadStackHdr->Name,
                 (U32)ptrThreadStackHdr->StackStart, (U32)ptrThreadStackHdr->StackPtr,
                 ptrThreadStackHdr->StackSize, ptrThreadStackHdr->MaxStackUsage );

        updatedImageOffset += count;

        /* compute size of actual thread stack data captured */
        stackUsed = ptrThreadStackHdr->StackStart +
                    ptrThreadStackHdr->StackSize - ptrThreadStackHdr->StackPtr;

        numBuffers = stackUsed / COREDUMP_BUF_LEN;
        partialBufSize = stackUsed % COREDUMP_BUF_LEN;
        if( partialBufSize != 0 )
        {
            numBuffers++;
        }

        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "\r\n"
                 "Address        0        4        8       C        10       14       18       1C\r\n"
                 "%s\r\n",
                 gPtrCliPrintHeader );

        stackAddress = (U32)ptrThreadStackHdr->StackPtr;
        for( bufCount = 0; bufCount < numBuffers; bufCount++ )
        {
            memset(ptrBuffer, 0, COREDUMP_BUF_LEN);
            if(( bufCount == numBuffers - 1 ) && ( partialBufSize != 0 ))
            {
                bytesToCopy = partialBufSize;
            }
            else
            {
                bytesToCopy = COREDUMP_BUF_LEN;
            }

            if( oemCoreDumpReadHandler(
                    updatedImageOffset,
                    bytesToCopy,
                    ptrBuffer ) == HALI_COREDUMP_STATUS_SUCCESS )
            {
                ptrMem = ptrBuffer;
                for( count = 0; count < BYTES_TO_DWORDS( bytesToCopy ); count++ )
                {
                    /* Print Address using the SP value from the execution context */
                    if( (count % 8) == 0 )
                    {
                        fprintf( &(PtrSessionInfo->OutFileHandle), "%s%07X",
                                 (count == 0) ? "" : "\r\n", stackAddress );
                    }

                    /* Display memory contents */
                    fprintf( &(PtrSessionInfo->OutFileHandle), " %08X", *((PU32)ptrMem) );

                    /* Move to next memory location */
                    ptrMem       += sizeof(U32);
                    stackAddress += sizeof(U32);
                }
                fprintf( &(PtrSessionInfo->OutFileHandle), "\r\n" );
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "Problem reading thread stack data information\r\n");
                /* Overwrite current image offset so that we return '0' to caller */
                updatedImageOffset = SectionDataOffset;
                break;
            }

            updatedImageOffset += bytesToCopy;
        }
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "Problem reading thread stack information\r\n");
    }

    haliFree(ptrBuffer);

    return( updatedImageOffset - SectionDataOffset );
}


/**
 *
 * @Name:   cliCoreDumpPrintThreadStackSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of thread stacks data section of a coredump image.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param PtrSectionHeader - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 *
 *****************************************************************************/
void cliCoreDumpPrintThreadStackSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                         PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                         U32 SectionDataOffset )
{
    U32 dataProcessed;
    U32 dataRemaining;

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\r\n"
             "-------------------------\r\n"
             "THREAD STACK DETAILS\r\n"
             "-------------------------\r\n");

    dataRemaining = DWORDS_TO_BYTES(PtrSectionHeader->SectionLength) -
                            sizeof(HALI_COREDUMP_SECTION_HEADER);
    while( dataRemaining )
    {
        dataProcessed = cliCoreDumpPrintThreadStack( PtrSessionInfo, SectionDataOffset );
        if( dataProcessed != 0 )
        {
            if( dataProcessed <= dataRemaining )
            {
                SectionDataOffset += dataProcessed;
                dataRemaining -= dataProcessed;
                continue;
            }
        }

        /* if execution reaches here, there is some kind of encoding error in coredump image;
         * do not continue processing.
         */
        break;
    }
}


/**
 *
 * @Name:   cliCoreDumpPrintThreadSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of a threads section of a coredump image.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param PtrSectionHeader - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 *
 *****************************************************************************/
void cliCoreDumpPrintThreadSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                    PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                    U32 SectionDataOffset )
{
    U32 index;
    U32 threadCount;
    U32 currSectionOffset;
    HALI_COREDUMP_THREAD thread;

    /* Determine number of threads stored */
    threadCount = ( DWORDS_TO_BYTES(PtrSectionHeader->SectionLength) -
                    sizeof(HALI_COREDUMP_SECTION_HEADER) ) /
                    sizeof(HALI_COREDUMP_THREAD );

    currSectionOffset = SectionDataOffset;

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\r\n"
             "-------------------------\r\n"
             "THREAD DETAILS\r\n"
             "-------------------------\r\n"
             "\n"
             "%s=================\r\n"
             "                                             Run        Pre-  Time                   Stack  Max\r\n"
             "  ID    Name                       State     Count  Pri Thrsh Slice  NextID  SuspID  Size   Used\r\n"
             "%s=================\r\n",
             gPtrCliPrintHeader, gPtrCliPrintHeader );

    for( index = 0; index < threadCount; index++ )
    {
        memset((void *)&thread, 0, sizeof(HALI_COREDUMP_THREAD));

        if (oemCoreDumpReadHandler( currSectionOffset,
                                    sizeof(HALI_COREDUMP_THREAD),
                                    (PU8)&thread ) == HALI_COREDUMP_STATUS_SUCCESS )
        {
            /* For thread state, mask off current thread flag appended when coredump was created */
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "%07X %-27s %2d%c %10u  %3d  %3d   %3d   %07X %07X %5d %5d\r\n",
                     (U32)thread.ID, thread.Name,
                     (thread.State & ~HALI_OS_THREAD_STATE_CURRENT_FLAG),
                     (thread.State & HALI_OS_THREAD_STATE_CURRENT_FLAG) ? '*' : ' ',
                     thread.NumTimesRan,
                     thread.Priority, thread.PreemptionThreshold, thread.TimeSlice,
                     (U32)thread.NextID, (U32)thread.NextSuspendedID,
                     thread.StackSize, thread.MaxStackUsage );
        }
        else
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "ERROR: Unable to read thread section information (thread %d)\r\n", (index + 1) );
        }
        currSectionOffset += sizeof(HALI_COREDUMP_THREAD);
    }

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "%s=================\r\n", gPtrCliPrintHeader );
}


/**
 *
 * @Name:   cliCoreDumpPrintMemorySection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of a memory pool section of a coredump image.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param PtrSectionHeader - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 *
 *****************************************************************************/
void cliCoreDumpPrintMemorySection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                    PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                    U32 SectionDataOffset )
{
    HALI_COREDUMP_STATUS readStatus;
    U32 currSectionOffset;
    U32 lastSectionOffset;
    U8 buffer[sizeof(HALI_COREDUMP_BYTEPOOL)];
    PTR_HALI_COREDUMP_MEMPOOL_COMMON ptrPoolCommon;
    PTR_HALI_COREDUMP_BYTEPOOL ptrBytePool;

    currSectionOffset = SectionDataOffset;
    lastSectionOffset = SectionDataOffset +
                        DWORDS_TO_BYTES(PtrSectionHeader->SectionLength) -
                        sizeof(HALI_COREDUMP_SECTION_HEADER);

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\r\n-------------------------\r\n"
             "MEMORY POOL DETAILS\r\n"
             "-------------------------\r\n\n" );

    readStatus = oemCoreDumpReadHandler(currSectionOffset, sizeof(HALI_COREDUMP_BYTEPOOL), buffer);
    currSectionOffset += sizeof(HALI_COREDUMP_BYTEPOOL);

    if( readStatus == HALI_COREDUMP_STATUS_SUCCESS )
    {
        ptrPoolCommon = (PTR_HALI_COREDUMP_MEMPOOL_COMMON)buffer;

        /* make sure we have at least one byte pool to display */
        if( ptrPoolCommon->MemoryType == HALI_COREDUMP_MEMORYTYPE_BYTE )
        {
            ptrBytePool = (PTR_HALI_COREDUMP_BYTEPOOL)buffer;

            fprintf( &(PtrSessionInfo->OutFileHandle),
                      "%s\r\n"
                      "Byte                             Free    Num\r\n"
                      "Pool ID  Name                    Bytes   Fragments\r\n"
                      "%s\r\n",
                      gPtrCliPrintHeader, gPtrCliPrintHeader );

            do
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "%06X   %-21s %8d %5d\r\n",
                         (U32)(ptrBytePool->Common.ID), ptrBytePool->Name,
                         ptrBytePool->BytesAvailable, ptrBytePool->NumFragments );

                memset(buffer, 0, sizeof(buffer));
                readStatus = oemCoreDumpReadHandler( currSectionOffset,
                                                     sizeof(HALI_COREDUMP_BYTEPOOL),
                                                     buffer );
                currSectionOffset += sizeof(HALI_COREDUMP_BYTEPOOL);

            } while( (readStatus == HALI_COREDUMP_STATUS_SUCCESS) &&
                     (ptrPoolCommon->MemoryType == HALI_COREDUMP_MEMORYTYPE_BYTE) &&
                     (currSectionOffset <= lastSectionOffset) );
        }
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "Problem reading memory pool section information\r\n");
    }
}


/**
 *
 * @Name:   cliCoreDumpPrintIsrProfilingSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of an ISR profiling section of a coredump image.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param PtrSectionHeader - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 *
 *****************************************************************************/
void cliCoreDumpPrintIsrProfilingSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                          PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                          U32 SectionDataOffset )
{
    HALI_COREDUMP_STATUS readStatus;
    HALI_COREDUMP_SECTION_IRQ_PROFILE_DATA irqStat;
    U32 intSource;
    U32 numSources;
    U32 currSectionOffset;

    numSources = ( (DWORDS_TO_BYTES(PtrSectionHeader->SectionLength) -
                    sizeof(HALI_COREDUMP_SECTION_HEADER)) /
                    sizeof(HALI_COREDUMP_SECTION_IRQ_PROFILE_DATA) );

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\r\n-------------------------\r\n"
             "ISR PROFILING DETAILS\r\n"
             "-------------------------\r\n\n" );

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "Interrupt Source                              Count  Max Time(us)  Min Time(us)     Avg(us)\r\n"
             "===========================================================================================\r\n" );

    currSectionOffset = SectionDataOffset;
    for( intSource = 0; intSource < numSources; intSource++ )
    {
        memset( (void *)&irqStat, 0, sizeof(HALI_COREDUMP_SECTION_IRQ_PROFILE_DATA) );
        readStatus = oemCoreDumpReadHandler( currSectionOffset,
                                             sizeof(HALI_COREDUMP_SECTION_IRQ_PROFILE_DATA),
                                             (PU8)&irqStat);

        currSectionOffset += sizeof(HALI_COREDUMP_SECTION_IRQ_PROFILE_DATA);

        if( readStatus == HALI_COREDUMP_STATUS_SUCCESS )
        {
            /* IRQ name needs to be referred from global array, as it's not written to coredump */
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "%-30s %20llu    %10d    %10d  ",
                     gIsrPerformanceTiming[intSource].IrqName,
                     irqStat.Count, irqStat.MaxTime,
                     (irqStat.MinTime == 0xFFFF) ? 0 : irqStat.MinTime );

            /* Check for a max'd out total time or count.  We can't get an
             * accurate average if the total time or count has maxed out.
             */
            if( (irqStat.TotalTime == 0xFFFFFFFFFFFFFFFF) || (irqStat.Count == 0xFFFFFFFFFFFFFFFF) )
            {
                fprintf( &(PtrSessionInfo->OutFileHandle), " -OVERFLOW-\r\n" );
            }
            else
            {
                fprintf( &(PtrSessionInfo->OutFileHandle), "%9lld\r\n",
                         (irqStat.TotalTime / irqStat.Count) );
            }
        }
        else
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "Problem reading ISR profiling section information\r\n");
        }
    }
}


/**
 *
 * @Name:   cliCoreDumpPrintTraceLogSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of a trace log section of a coredump image.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param PtrSectionHeader - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 *
 *****************************************************************************/
void cliCoreDumpPrintTraceLogSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                      PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                      U32 SectionDataOffset )
{
    HALI_COREDUMP_STATUS readStatus;
    U32 offset;
    U32 remaining;
    char oneChar;

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\r\n-------------------------\r\n"
             "TRACE LOG DETAILS\r\n"
             "-------------------------\r\n\n" );

    /* number of trace buffer bytes to process */
    remaining = DWORDS_TO_BYTES(PtrSectionHeader->SectionLength) -
                                sizeof(HALI_COREDUMP_SECTION_HEADER);

    readStatus = HALI_COREDUMP_STATUS_SUCCESS;

    offset = 0;
    while( (readStatus == HALI_COREDUMP_STATUS_SUCCESS) && remaining )
    {
        readStatus = oemCoreDumpReadHandler( SectionDataOffset + offset, 1, (PU8)&oneChar );

        offset++;
        remaining--;
        fprintf(&(PtrSessionInfo->OutFileHandle), "%c", oneChar);
    }

    if( readStatus != HALI_COREDUMP_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nERROR: There was a problem reading the trace log data."
                "  Output may be trunctated.\r\n");
    }
}


/**
 *
 * @Name        cliCoreDumpPrintBaseModePorts()
 *
 * @Description A helper function for cliCoreDump which outputs the contents
 *              of base switch mode ports.
 *
 * @param       PtrSessionInfo - Pointer to the CLI session information structure.
 * @param       PortMask       - Port Enabled Mask (Host, Downstream)
 * @param       PciePortOffset - The offset in the coredump image for PortProp
 *
 * @retval      Pointer to the error string. NULL will be returned if no error.
 *
 *****************************************************************************/
CHAR * cliCoreDumpPrintBaseModePorts( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                      PMG_PORT_MASK_T( PortMask ),
                                      U32 PciePortOffset )
{
    U32                  offset;
    U16                  port;
    HALI_COREDUMP_STATUS readStatus;
    CHAR                *ptrErrStr = NULL;
    HALI_COREDUMP_SECTION_PCIE_SW_PORT_PROP portProp;

    /* Print the header */
    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\r\n%s\r\n"
             "Port     Type\r\n"
             "%s\r\n",
             gPtrCliPrintHeader, gPtrCliPrintHeader );

    /* Print the port properties */
    offset = PciePortOffset;
    for( port = 0; port < PMG_MAX_PORT; port++ )
    {
        /* Print only enabled ports */
        if( PMG_PORT_MASK_TEST( PortMask, port ) == FALSE )
        {
            continue;
        }

        /* Get the port property */
        readStatus = oemCoreDumpReadHandler( offset, sizeof(portProp), (PU8)&portProp );
        if (readStatus != HALI_COREDUMP_STATUS_SUCCESS)
        {
            ptrErrStr = "\r\nERROR: There was a problem reading the port property\r\n";
            break;
        }
        offset += sizeof(portProp);

        /* Print the port property */
        fprintf(&(PtrSessionInfo->OutFileHandle), "%3d      ", port);

        switch( portProp.Type )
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

    /* Print the terminator */
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n\n", gPtrCliPrintHeader);

    return ptrErrStr;
}


/**
 *
 * @Name        cliCoreDumpPrintSynthModePorts()
 *
 * @Description A helper function for cliCoreDump which outputs the contents
 *              of synthetic switch mode ports.
 *
 * @param       PtrSessionInfo - Pointer to the CLI session information structure.
 * @param       PortMask       - Port Enabled Mask (Host, Downstream, Fabric)
 * @param       PciePortOffset - The offset in the coredump image for PortProp
 *
 * @retval      Pointer to the error string. NULL will be returned if no error.
 *
 *****************************************************************************/
CHAR * cliCoreDumpPrintSynthModePorts( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                       PMG_PORT_MASK_T( PortMask ),
                                       U32 PciePortOffset )
{
    U32                  offset;
    U16                  port;
    HALI_COREDUMP_STATUS readStatus = HALI_COREDUMP_STATUS_SUCCESS;
    CHAR                *ptrErrStr = NULL;
    HALI_COREDUMP_SECTION_PCIE_SW_PORT_PROP portProp;

    /* Print the header */
    fprintf( &(PtrSessionInfo->OutFileHandle),
             "%s\r\n"
             "Port  GID   Type   Clock   MRR   MPS  MaxMPS    PCIe Link\r\n"
             "%s\r\n", gPtrCliPrintHeader, gPtrCliPrintHeader );

    /* Get the port property */
    offset = PciePortOffset;
    for( port = 0; port < PMG_MAX_PORT; port++ )
    {
        /* Print only enabled ports */
        if( PMG_PORT_MASK_TEST( PortMask, port ) == FALSE )
        {
            continue;
        }

        /* Get the port property */
        readStatus = oemCoreDumpReadHandler( offset, sizeof(portProp), (PU8)&portProp );
        if (readStatus != HALI_COREDUMP_STATUS_SUCCESS)
        {
            ptrErrStr = "\r\nERROR: There was a problem reading the port property\r\n";
            break;
        }
        offset += sizeof(portProp);

        /* Print the port property */
        if (portProp.Type == PMG_SW_PORT_TYPE_DISABLED)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "%4d   <DISABLED>\r\n", port);
            continue;
        }

        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "%3d %4.02Xh %7s %6s %5d %5d %6d   ",
                 port,
                 portProp.GID,
                 (portProp.Type == PMG_SW_PORT_TYPE_DS) ?       "  DS  " :
                   (portProp.Type == PMG_SW_PORT_TYPE_HOST) ?   " HOST " :
                   (portProp.Type == PMG_SW_PORT_TYPE_FABRIC) ? "FABRIC" :
                   "<N/A> ",
                 (portProp.ClockMode == PMG_PORT_CLOCK_MODE_COMMON) ? "COMN" :
                   (portProp.ClockMode == PMG_PORT_CLOCK_MODE_SRIS) ? "SRIS" :
                   (portProp.ClockMode == PMG_PORT_CLOCK_MODE_SSC) ?  " SSC" :
                   " ?? ",
                 portProp.MaxReadReqSize,
                 portProp.MaxPayloadSize,
                 portProp.MaxPayloadSupported );
        if( portProp.LinkWidth == 0 )
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     " --   / G%dx%d\r\n",
                     portProp.MaxLinkSpeed,
                     portProp.MaxLinkWidth );
        }
        else
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "G%dx%d%s / G%dx%d\r\n",
                     portProp.LinkSpeed,
                     portProp.LinkWidth,
                     (portProp.LinkWidth < 16) ? " " : "",
                     portProp.MaxLinkSpeed,
                     portProp.MaxLinkWidth );
        }
    }

    /* Print the terminator */
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n\n", gPtrCliPrintHeader);

    return ptrErrStr;
}


/**
 *
 * @Name        cliCoreDumpPrintSynthModeDsPorts()
 *
 * @Description A helper function for cliCoreDump which outputs the contents
 *              of synthetic switch mode downstream ports.
 *
 * @param       PtrSessionInfo - Pointer to the CLI session information structure.
 * @param       PortMask       - Port Enabled Mask (Host, Downstream, Fabric)
 * @param       PciePortOffset - The offset in the coredump image for PortProp
 *
 * @retval      Pointer to the error string. NULL will be returned if no error.
 *****************************************************************************/
CHAR * cliCoreDumpPrintSynthModeDsPorts( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                         PMG_PORT_MASK_T( PortMask ),
                                         U32 PciePortOffset )
{
    U32                  offset;
    U16                  port;
    HALI_COREDUMP_STATUS readStatus = HALI_COREDUMP_STATUS_SUCCESS;
    CHAR                *ptrErrStr = NULL;
    HALI_COREDUMP_SECTION_PCIE_SW_PORT_PROP portProp;

    /* Print the header */
    fprintf( &(PtrSessionInfo->OutFileHandle),
             "Downstream Ports\r\n"
             "%s\r\n"
             "                   Phys Slot   Device   Assigned\r\n"
             "Port   DS Buses     Number     Count    Host Port\r\n"
             "%s\r\n",
             gPtrCliPrintHeader, gPtrCliPrintHeader );

    /* Get the port property */
    offset = PciePortOffset;
    for( port = 0; port < PMG_MAX_PORT; port++ )
    {
        /* Print only enabled ports */
        if( PMG_PORT_MASK_TEST( PortMask, port ) == FALSE )
        {
            continue;
        }

        /* Get the port property */
        readStatus = oemCoreDumpReadHandler( offset, sizeof(portProp), (PU8)&portProp );
        if (readStatus != HALI_COREDUMP_STATUS_SUCCESS)
        {
            ptrErrStr = "\r\nERROR: There was a problem reading the port property\r\n";
            break;
        }
        offset += sizeof(portProp);

        /* Print the port property */
        if (portProp.Type == PMG_SW_PORT_TYPE_DISABLED)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "%3d   <DISABLED>\r\n", port);
            continue;
        }
        else if (portProp.Type == PMG_SW_PORT_TYPE_DS)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "%3d %5.02Xh->%.02Xh      %.04Xh %9d",
                    port,
                    portProp.u.Ds.GblBusSec, portProp.u.Ds.GblBusSub,
                    portProp.u.Ds.ChassisPhysSlotNum,
                    portProp.u.Ds.DevCount);
            if ( (portProp.u.Ds.HostPortNum == PMG_DS_TO_HOST_UNASSIGNED) ||
                 (portProp.u.Ds.HostPortDomain != pmgiGetSwitchDomain()) )
            {
                fprintf( &(PtrSessionInfo->OutFileHandle), "%10s\r\n", "--" );
            }
            else
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "%10d\r\n", portProp.u.Ds.HostPortNum );
            }
        }
    }

    /* Print the terminator */
    fprintf( &(PtrSessionInfo->OutFileHandle), "%s\r\n\n", gPtrCliPrintHeader );

    return ptrErrStr;
}


/**
 *
 * @Name        cliCoreDumpPrintSynthModeHostPorts()
 *
 * @Description A helper function for cliCoreDump which outputs the contents
 *              of synthetic switch mode host ports.
 *
 * @param       PtrSessionInfo - Pointer to the CLI session information structure.
 * @param       PortMask       - Port Enabled Mask (Host, Downstream, Fabric)
 * @param       PciePortOffset - The offset in the coredump image for PortProp
 *
 * @retval      Pointer to the error string. NULL will be returned if no error.
 *****************************************************************************/
CHAR * cliCoreDumpPrintSynthModeHostPorts( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                           PMG_PORT_MASK_T( PortMask ),
                                           U32 PciePortOffset )
{
    U32                  offset;
    U16                  port;
    HALI_COREDUMP_STATUS readStatus = HALI_COREDUMP_STATUS_SUCCESS;
    CHAR                *ptrErrStr = NULL;
    U32                  devCount;
    U8                   mptEpMask;
    U8                   bitPos;
    U8                   gdmaEpMask;
    U8                   maxGdma;
    U8                   minGdma;
    PMG_PORT_MASK_T( dsPortMask );
    HALI_COREDUMP_SECTION_PCIE_SW_PORT_PROP portProp;

    /* Print the header */
    fprintf( &(PtrSessionInfo->OutFileHandle),
             "Host Ports\r\n"
             "%s\r\n"
             "       Assigned   Virtual             Assigned   Assigned\r\n"
             "Port  Global Bus   Slots   MPT  NT?   gDMA VF#   DS Ports\r\n"
             "%s\r\n",
             gPtrCliPrintHeader, gPtrCliPrintHeader );

    /* Get the port property */
    offset = PciePortOffset;
    for( port = 0; port < PMG_MAX_PORT; port++ )
    {
        /* Print only enabled ports */
        if( PMG_PORT_MASK_TEST( PortMask, port ) == FALSE )
        {
            continue;
        }

        /* Get the port property */
        readStatus = oemCoreDumpReadHandler( offset, sizeof(portProp), (PU8)&portProp );
        if (readStatus != HALI_COREDUMP_STATUS_SUCCESS)
        {
            ptrErrStr = "\r\nERROR: There was a problem reading the port property\r\n";
            break;
        }
        offset += sizeof(portProp);

        /* Print the port property */
        if (portProp.Type == PMG_SW_PORT_TYPE_DISABLED)
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "%3d   <DISABLED>\r\n", port );
            continue;
        }
        else if (portProp.Type == PMG_SW_PORT_TYPE_HOST)
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "%3d %8.02Xh %8d    ",
                     port,
                     portProp.u.Host.GblPciBus,
                     portProp.u.Host.VSlotCount );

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
            fprintf( &(PtrSessionInfo->OutFileHandle),"   %c    ",
                     ((portProp.u.Host.Flags & PMG_HOST_PORT_FLAG_TWC) ? 'Y' : '-') );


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

    /* Print the terminator */
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n\n", gPtrCliPrintHeader);

    return ptrErrStr;
}


/**
 *
 * @Name        cliCoreDumpPrintSynthModeFabricPorts()
 *
 * @Description A helper function for cliCoreDump which outputs the contents
 *              of synthetic switch mode fabric ports.
 *
 * @param       PtrSessionInfo - Pointer to the CLI session information structure.
 * @param       PortMask       - Port Enabled Mask (Host, Downstream, Fabric)
 * @param       PciePortOffset - The offset in the coredump image for PortProp
 *
 * @retval      Pointer to the error string. NULL will be returned if no error.
 *****************************************************************************/
CHAR * cliCoreDumpPrintSynthModeFabricPorts( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                             PMG_PORT_MASK_T( PortMask ),
                                             U32 PciePortOffset,
                                             U16 SwitchId )
{
    U8                   fabPortCnt = 0;
    U16                  port;
    U32                  offset;
    PMG_SWITCH_ID        switchId;
    HALI_COREDUMP_STATUS readStatus = HALI_COREDUMP_STATUS_SUCCESS;
    CHAR                *ptrErrStr = NULL;
    HALI_COREDUMP_SECTION_PCIE_SW_PORT_PROP portProp;

    /* Print the header */
    switchId.u.ID = SwitchId;
    fprintf( &(PtrSessionInfo->OutFileHandle),
             "Fabric Ports [Switch ID (Domain.Num) = %02x.%02x]\r\n"
             "%s\r\n"
             "         Peer      Peer   Valid ID\r\n"
             "Port   Switch ID   Port   Exchange\r\n"
             "%s\r\n",
             switchId.u.DN.Domain, switchId.u.DN.Number,
             gPtrCliPrintHeader, gPtrCliPrintHeader );

    /* Get the port property */
    offset = PciePortOffset;
    for( port = 0; port < PMG_MAX_PORT; port++ )
    {
        /* Print only enabled ports */
        if( PMG_PORT_MASK_TEST( PortMask, port ) == FALSE )
        {
            continue;
        }

        /* Get the port property */
        readStatus = oemCoreDumpReadHandler( offset, sizeof(portProp), (PU8)&portProp );
        if (readStatus != HALI_COREDUMP_STATUS_SUCCESS)
        {
            ptrErrStr = "\r\nERROR: There was a problem reading the port property\r\n";
            break;
        }
        offset += sizeof(portProp);

        /* Print the port property */
        if (portProp.Type == PMG_SW_PORT_TYPE_DISABLED)
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "%3d   <DISABLED>\r\n", port );
            continue;
        }
        else if (portProp.Type == PMG_SW_PORT_TYPE_FABRIC)
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "%3d      %02x-%02x    %4d       %c\r\n",
                     port,
                     portProp.u.Fab.Domain,
                     portProp.u.Fab.Number,
                     portProp.u.Fab.PeerPort,
                     portProp.u.Fab.Valid ? 'Y' : 'N' );
            fabPortCnt++;
        }
    }

    if (fabPortCnt == 0)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "  -- No ports configured as Fabric --\r\n");
    }
    fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");

    /* Print the terminator */
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n\n", gPtrCliPrintHeader);

    return ptrErrStr;
}


/**
 *
 * @Name:   cliCoreDumpPrintPciePortPropSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of a PCIe port prop section of a coredump image.
 *
 * @param PtrSessionInfo    - Pointer to the CLI session information structure.
 * @param PtrSectionHeader  - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 * @param SwitchOpMode      - Switch operating mode when coredump was generated
 *
 *****************************************************************************/
void cliCoreDumpPrintPciePortPropSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                          PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                          U32 SectionDataOffset,
                                          U8  SwitchOpMode )
{
    HALI_COREDUMP_STATUS    readStatus;
    PMG_SWITCH_ID           switchId;
    CHAR                    *ptrErrStr = NULL;
    U32                     offset = SectionDataOffset;
    PMG_PORT_MASK_T( portMask );

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\r\n-------------------------\r\n"
             "PCIE PORT PROP DETAILS\r\n"
             "-------------------------\r\n\n" );

    /*
     * Retrieve the pcie port prop from the coredump section
     * HAL_COREDUMP_SECTION_PCIE_PORT_PROP
     */
    do
    {
        /* Get the Switch ID */
        readStatus = oemCoreDumpReadHandler( offset, sizeof(switchId), (PU8)&switchId );
        if( readStatus != HALI_COREDUMP_STATUS_SUCCESS )
        {
            ptrErrStr = "\r\nERROR: There was a problem reading the switch ID\r\n";
            break;
        }
        offset += sizeof(switchId);

        /* Skip the Reserved field */
        offset += 2;

        /* Get the port mask */
        readStatus = oemCoreDumpReadHandler( offset, sizeof(portMask), (PU8)&portMask );
        if (readStatus != HALI_COREDUMP_STATUS_SUCCESS)
        {
            ptrErrStr = "\r\nERROR: There was a problem reading the port mask\r\n";
            break;
        }
        offset += sizeof(portMask);

        /* Print the data according to the switchOpMode */
        if( SwitchOpMode == PMG_SW_MODE_SMART_SWITCH )
        {
            /* Port properties */
            ptrErrStr = cliCoreDumpPrintSynthModePorts( PtrSessionInfo,
                                                        portMask,
                                                        offset );
            if( ptrErrStr != NULL )
            {
                break;
            }

            /* Downstream ports */
            ptrErrStr = cliCoreDumpPrintSynthModeDsPorts( PtrSessionInfo,
                                                          portMask,
                                                          offset );
            if( ptrErrStr != NULL )
            {
                break;
            }

            /* Host ports */
            ptrErrStr = cliCoreDumpPrintSynthModeHostPorts( PtrSessionInfo,
                                                            portMask,
                                                            offset );
            if( ptrErrStr != NULL )
            {
                break;
            }

            /* Fabric ports */
            ptrErrStr = cliCoreDumpPrintSynthModeFabricPorts( PtrSessionInfo,
                                                              portMask,
                                                              offset,
                                                              switchId.u.ID );
            if( ptrErrStr != NULL )
            {
                break;
            }
        }
        else
        {
            ptrErrStr = cliCoreDumpPrintBaseModePorts( PtrSessionInfo,
                                                       portMask,
                                                       offset );
            if( ptrErrStr != NULL )
            {
                break;
            }
        }
    } while (0);

    if( ptrErrStr )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), ptrErrStr);
    }
}


/**
 *
 * @Name:   cliCoreDumpPrintSerdesInfoSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of Serdes information section of a coredump image.
 *
 * @param PtrSessionInfo    - Pointer to the CLI session information structure.
 * @param PtrSectionHeader  - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 * @param SwitchOpMode      - Switch operating mode when coredump was generated
 *
 *****************************************************************************/
void cliCoreDumpPrintSerdesInfoSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                        PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                        U32 SectionDataOffset,
                                        U8  SwitchOpMode )
{
    HALI_COREDUMP_SECTION_SERDES_INFO_DETAILS serdesDetails;
    HALI_COREDUMP_STATUS    readStatus;
    CHAR    *ptrErrStr = NULL;
    U32     pswVersion;
    U8      numSerdesEntry;
    U8      idx;
    U32     serdesIdx;
    U16     serdesNum = 0;
    U16     prevPortNum = 0xFF;
    U32     offset = SectionDataOffset;

    do
    {
        /* Get the PSW version */
        readStatus = oemCoreDumpReadHandler( offset, sizeof(pswVersion), (PU8)&pswVersion );
        if( readStatus != HALI_COREDUMP_STATUS_SUCCESS )
        {
            ptrErrStr = "\r\nERROR: There was a problem reading the PSW version number\r\n";
            break;
        }
        offset += sizeof(pswVersion);

        /* Get the Enabled port number */
        readStatus = oemCoreDumpReadHandler( offset, sizeof(numSerdesEntry), (PU8)&numSerdesEntry );
        if( readStatus != HALI_COREDUMP_STATUS_SUCCESS )
        {
            ptrErrStr = "\r\nERROR: There was a problem reading the number of available ports\r\n";
            break;
        }
        offset += sizeof(numSerdesEntry);

        fprintf(&(PtrSessionInfo->OutFileHandle),
            "\r\n-------------------------\r\n"
            "PCIE SERDES INFORMATION\r\n"
            "-------------------------\r\n\n");

        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\rPSW Version  : %04X\r\n",
                pswVersion) ;

        /* Print header, listing Phy ID, Tx params and Rx params */
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\n"
                "  Phy     =-- TX ------=  =-------------------------- RX ---------------------------------------------=\r\n"
                " ID Port  c0 cp1 cm1 amp  DLEVO DLEVE   H2   H3   H4   H5   H6   H7   H8   H9  VGA  AEQ  H1P  H1N Qskew\r\n"
                "=======================================================================================================\r\n"
                );

        /* Display all selected serdes */
        for( serdesIdx = 0; serdesIdx < numSerdesEntry; serdesIdx++ )
        {
            /* Get the port Serdes Info */
            readStatus = oemCoreDumpReadHandler( offset, sizeof(serdesDetails), (PU8)&serdesDetails );
            if( readStatus != HALI_COREDUMP_STATUS_SUCCESS )
            {
                ptrErrStr = "\r\nERROR: There was a problem reading the port's serdes info\r\n";
                break;
            }
            offset += sizeof(serdesDetails);

            if( serdesDetails.portNum != 0xFF )
            {
                /* Port number will match the lowest serdes number */
                if (prevPortNum != serdesDetails.portNum)
                {
                    prevPortNum = serdesDetails.portNum;
                    serdesNum = prevPortNum;
                }
                else if (prevPortNum == serdesDetails.portNum)
                {
                    serdesNum++;
                }

                /* Display phy index and port number */
                fprintf(&(PtrSessionInfo->OutFileHandle), "%3d  %3d",
                        serdesNum, serdesDetails.portNum);

                /* Display Tx Equalization information */
                fprintf(&(PtrSessionInfo->OutFileHandle), "%4d%4d%4d%4d ",
                        serdesDetails.txEqVals.C0, serdesDetails.txEqVals.Cp1, serdesDetails.txEqVals.Cm1, serdesDetails.txEqVals.Amp);

                /* Display Rx Equalization values (Except QSKEW) */
                for( idx = 0; idx < (HALI_COREDUMP_SERDES_RX_PARAMS -1); idx++ )
                {
                    if( idx < 2 ) /* The first two parameters have different spacing */
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "%6d",
                                serdesDetails.RxEqVals[idx]);
                    }
                    else
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "%5d",
                                serdesDetails.RxEqVals[idx]);
                    }
                }
                /* QSKEW value have different spacing */
                fprintf(&(PtrSessionInfo->OutFileHandle), "%6d",
                        serdesDetails.RxEqVals[idx]);
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
            }
        }
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
    } while (0);

    if( ptrErrStr )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), ptrErrStr);
    }
}


/*****************************************************************************
 *
 * @Name:   cliCoreDumpPrintTrapsSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of traps section of a coredump image.
 *
 * @param PtrSessionInfo    - Pointer to the CLI session information structure.
 * @param PtrSectionHeader  - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 * @param SwitchOpMode      - Switch operating mode when coredump was generated
 *
 *****************************************************************************/
void cliCoreDumpPrintTrapsSection(PTR_CLI_SESSION_INFO PtrSessionInfo,
                                  PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                  U32 SectionDataOffset,
                                  U8 SwitchOpMode)
{
    CHAR *ptrErrStr = NULL;
    U16 idx;
    U16 trapCount, entriesCount;
    U32 offset = SectionDataOffset;
    U32 trapsCoreDumpSecSz;
    PMG_ADDR_TRAP_INFO addrTrapInfoEntry = {0};
    PMG_ID_TRAP_INFO  idTrapInfoEntry = {0};
    HALI_COREDUMP_SECTION_G2HLUT_REG_DETAILS   g2hLutInfoEntry = {0};
    HALI_COREDUMP_SECTION_G2HCAM_REG_DETAILS   g2hCamInfoEntry = {0};
    HALI_COREDUMP_SECTION_H2G_REG_DETAILS      h2gInfoEntry = {0};
    HALI_COREDUMP_SECTION_SYNTH_EP_REG_DETAILS synthEpEntry = {0};

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\r\n"
             "---------------------------------------------\r\n"
             "ADDRESS & ID TRAP DETAILS, G2H and H2G tables\r\n"
             "---------------------------------------------\r\n\n" );

    /*
     * Retrieve the traps information from the coredump section
     * HALI_COREDUMP_SECTIONTYPE_TRAPS_REG
     */
    do
    {
        if ( SwitchOpMode == PMG_SW_MODE_SMART_SWITCH )
        {
            /* Get the number of address traps entry */
            if( oemCoreDumpReadHandler(
                    offset,
                    sizeof(U16),
                    (PU8)&trapCount ) != HALI_COREDUMP_STATUS_SUCCESS )
            {
                ptrErrStr = "\r\nERROR: Unable to read address trap count\r\n";
                break;
            }
            offset += sizeof(U16);

            if (trapCount == 0)
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "%s\r\n"
                         " --- No address traps setup ---\r\n"
                         "%s\r\n",
                         gPtrCliPrintHeader, gPtrCliPrintHeader );
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "%s=========================================================\r\n"
                        "Stn  Port  Index OutBound_H  OutBound_L  OutBound_C  InBound_H  InBound_L  InBound_REQ  InBoundMask_H  InBoundMask_L  InBound_REQMask  Traps_By\r\n"
                        "%s=========================================================\r\n",
                        gPtrCliPrintHeader, gPtrCliPrintHeader);

                for (idx = 0; idx < trapCount; idx++)
                {
                    if( oemCoreDumpReadHandler(
                            offset,
                            sizeof(addrTrapInfoEntry),
                            (PU8)&addrTrapInfoEntry ) != HALI_COREDUMP_STATUS_SUCCESS )
                    {
                        ptrErrStr = "\r\nERROR: There was a problem reading the address trap entry\r\n";
                        break;
                    }

                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            " %02X   %02X   %04X  %08X    %08X    %08X    %08X   %08X   %08X     %08X       %08X       %08X",
                            addrTrapInfoEntry.Station,
                            (addrTrapInfoEntry.Station * PMG_MAX_STNPORT) + (addrTrapInfoEntry.InBoundLow & (0xF)), // Inbound U64 - Station port in [3:0]
                            addrTrapInfoEntry.AddrTrapIndex,
                            addrTrapInfoEntry.OutBoundHigh,
                            addrTrapInfoEntry.OutBoundLow,
                            addrTrapInfoEntry.OutBoundAddrCtrl,
                            addrTrapInfoEntry.InBoundHigh,
                            addrTrapInfoEntry.InBoundLow,
                            addrTrapInfoEntry.InBoundRequesterId,
                            addrTrapInfoEntry.InBoundMaskHigh,
                            addrTrapInfoEntry.InBoundMaskLow,
                            addrTrapInfoEntry.InBoundRequesterIdMask);
                    fprintf(&(PtrSessionInfo->OutFileHandle), "         %s\r\n",
                            (addrTrapInfoEntry.TrapSource == PMG_ADDRESS_TRAP_SOURCE_SRIOV) ? "[SRIOV]" :
                            (addrTrapInfoEntry.TrapSource == PMG_ADDRESS_TRAP_SOURCE_P2P) ? "[P2P]" :
                            ((addrTrapInfoEntry.TrapSource == PMG_ADDRESS_TRAP_SOURCE_USER) && (addrTrapInfoEntry.AutoDelete)) ? "[USER_A]" :
                            (addrTrapInfoEntry.TrapSource == PMG_ADDRESS_TRAP_SOURCE_USER)? "[USER]":"[EP]");
                    offset += sizeof(addrTrapInfoEntry);
                }
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "%s=========================================================\r\n",
                        gPtrCliPrintHeader);
            }
            fprintf( &(PtrSessionInfo->OutFileHandle), "\n" );

            /* Get the number of ID traps entry */
            if( oemCoreDumpReadHandler(
                    offset,
                    sizeof(U16),
                    (PU8)&trapCount ) != HALI_COREDUMP_STATUS_SUCCESS )
            {
                ptrErrStr = "\r\nERROR: Unable to read ID trap count\r\n";
                break;
            }
            offset += sizeof(U16);

            if (trapCount == 0)
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "\n%s\r\n"
                         " --- No ID traps setup ---\r\n"
                         "%s\r\n",
                         gPtrCliPrintHeader, gPtrCliPrintHeader );
            }
            else
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "\n%s\r\n"
                         "Stn  Bus Domain  BusGrp  SecTableIndex  SecTableRegVal\r\n"
                         "%s\r\n",
                         gPtrCliPrintHeader, gPtrCliPrintHeader );

                for (idx = 0; idx < trapCount; idx++)
                {
                    if( oemCoreDumpReadHandler(
                            offset,
                            sizeof(idTrapInfoEntry),
                            (PU8)&idTrapInfoEntry ) != HALI_COREDUMP_STATUS_SUCCESS )
                    {
                        ptrErrStr = "\r\nERROR: There was a problem reading the ID trap entry\r\n";
                        break;
                    }

                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             " %02X  %02X  %02X      %02X      %08X       %08X\r\n",
                             idTrapInfoEntry.Station,
                             idTrapInfoEntry.DevBus,
                             idTrapInfoEntry.FabDomain,
                             idTrapInfoEntry.DevBusGrp,
                             idTrapInfoEntry.SecTableIndex,
                             idTrapInfoEntry.SecTableRegVal );

                    offset += sizeof(idTrapInfoEntry);
                }
            }
            fprintf( &(PtrSessionInfo->OutFileHandle), "\n" );

            trapsCoreDumpSecSz = offset - (SectionDataOffset - sizeof(HALI_COREDUMP_SECTION_HEADER));
            trapsCoreDumpSecSz = ALIGN_BOUNDARY_P2(trapsCoreDumpSecSz, sizeof(U32));

            if ( PtrSectionHeader->SectionLength <= BYTES_TO_DWORDS(trapsCoreDumpSecSz) )
            {
                /* Finish early if Firmware has read amount of data based on PtrSectionHeader->SectionLength
                 * and return after id traps have been read since coredump will not have G2H/H2G.*/
                fprintf( &(PtrSessionInfo->OutFileHandle), "\r\nNo G2H&H2G subsection found.\r\n" );
                break;
            }
            /* Get the number of G2H LUT traps entry */
            if( oemCoreDumpReadHandler(
                    offset,
                    sizeof(entriesCount),
                    (PU8)&entriesCount ) != HALI_COREDUMP_STATUS_SUCCESS )
            {
                ptrErrStr = "\r\nERROR: Unable to read G2H LUT count\r\n";
                break;
            }

            offset += sizeof(entriesCount);
            fprintf( &(PtrSessionInfo->OutFileHandle), "Number of entries for G2H LUT %d\r\n", entriesCount );

            if (entriesCount == 0)
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "\n%s\r\n"
                         " --- No G2H LUT entries ---\r\n"
                         "%s\r\n",
                         gPtrCliPrintHeader, gPtrCliPrintHeader );
            }
            else
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "\r\n%s\r\nG2H LUT\r\n"
                         "Stn  Index  HostBus\r\n"
                         "%s\r\n",
                         gPtrCliPrintHeader, gPtrCliPrintHeader );

                for (idx = 0; idx < entriesCount; idx++)
                {
                    if( oemCoreDumpReadHandler(
                            offset,
                            sizeof(g2hLutInfoEntry),
                            (PU8)&g2hLutInfoEntry ) != HALI_COREDUMP_STATUS_SUCCESS )
                    {
                        ptrErrStr = "\r\nERROR: There was a problem reading the G2H LUT entry\r\n";
                        break;
                    }

                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             " %2d  %4d   %03X\r\n",
                             g2hLutInfoEntry.Stn,
                             g2hLutInfoEntry.Idx,
                             g2hLutInfoEntry.HostBus);

                    offset += sizeof(g2hLutInfoEntry);
                }
            }
            fprintf( &(PtrSessionInfo->OutFileHandle), "\n" );

            entriesCount = 0;
            // G2H CAM
            /* Get the number of G2H CAM traps entries */
            if( oemCoreDumpReadHandler(
                    offset,
                    sizeof(entriesCount),
                    (PU8)&entriesCount ) != HALI_COREDUMP_STATUS_SUCCESS )
            {
                ptrErrStr = "\r\nERROR: Unable to read G2H CAM count\r\n";
                break;
            }

            offset += sizeof(entriesCount);
            fprintf( &(PtrSessionInfo->OutFileHandle), "Number of entries for G2H CAM %d\r\n", entriesCount );

            if (entriesCount == 0)
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "\r\n%s\r\n"
                         " --- No G2H CAM entries ---\r\n"
                         "%s\r\n",
                         gPtrCliPrintHeader, gPtrCliPrintHeader );
            }
            else
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "\r\n%s\r\nG2H CAM\r\n"
                         "Stn  Index Domain GlobalBus\r\n"
                         "%s\r\n",
                         gPtrCliPrintHeader, gPtrCliPrintHeader );

                for (idx = 0; idx < entriesCount; idx++)
                {
                    if( oemCoreDumpReadHandler(
                            offset,
                            sizeof(g2hCamInfoEntry),
                            (PU8)&g2hCamInfoEntry ) != HALI_COREDUMP_STATUS_SUCCESS )
                    {
                        ptrErrStr = "\r\nERROR: There was a problem reading the G2H CAM entry\r\n";
                        break;
                    }

                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             " %2d  %4d  %03X    %03X\r\n",
                             g2hCamInfoEntry.Stn,
                             g2hCamInfoEntry.Idx,
                             g2hCamInfoEntry.Domain,
                             g2hCamInfoEntry.GlobalBus);

                    offset += sizeof(g2hCamInfoEntry);
                }
            }
            fprintf( &(PtrSessionInfo->OutFileHandle), "\n" );

            entriesCount = 0;

            // H2G
            /* Get the number of H2G traps entries */
            if( oemCoreDumpReadHandler(
                    offset,
                    sizeof(entriesCount),
                    (PU8)&entriesCount ) != HALI_COREDUMP_STATUS_SUCCESS )
            {
                ptrErrStr = "\r\nERROR: Unable to read H2G count\r\n";
                break;
            }

            offset += sizeof(entriesCount);
            fprintf( &(PtrSessionInfo->OutFileHandle), "Number of entries for H2G %d\r\n", entriesCount );

            if (entriesCount == 0)
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "\r\n%s\r\n"
                         " --- No H2G entries ---\r\n"
                         "%s\r\n",
                         gPtrCliPrintHeader, gPtrCliPrintHeader );
            }
            else
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "\r\n%s\r\nH2G\r\n"
                         "Stn  HostBus Domain GlobalBus\r\n"
                         "%s\r\n",
                         gPtrCliPrintHeader, gPtrCliPrintHeader );

                for (idx = 0; idx < entriesCount; idx++)
                {
                    if( oemCoreDumpReadHandler(
                            offset,
                            sizeof(h2gInfoEntry),
                            (PU8)&h2gInfoEntry ) != HALI_COREDUMP_STATUS_SUCCESS )
                    {
                        ptrErrStr = "\r\nERROR: There was a problem reading the H2G entry\r\n";
                        break;
                    }

                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             " %02X  %04X    %03X    %03X\r\n",
                             h2gInfoEntry.Stn,
                             h2gInfoEntry.HostBus,
                             h2gInfoEntry.Domain,
                             h2gInfoEntry.GlobalBus);

                    offset += sizeof(h2gInfoEntry);
                }
            }
            fprintf( &(PtrSessionInfo->OutFileHandle), "\n" );

            entriesCount = 0;
            // GDMA TWC CapBus
            /* Get the number of synth hostport devices entries */

            if( oemCoreDumpReadHandler(
                    offset,
                    sizeof(entriesCount),
                    (PU8)&entriesCount ) != HALI_COREDUMP_STATUS_SUCCESS )
            {
                ptrErrStr = "\r\nERROR: Unable to read Synth Host port device entries count\r\n";
                break;
            }

            offset += sizeof(entriesCount);
            fprintf( &(PtrSessionInfo->OutFileHandle), "Number of entries for synth Host port devices %d\r\n", entriesCount );

            if (entriesCount == 0)
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "\r\n%s\r\n"
                         " --- No Synth Host port devices entries ---\r\n"
                         "%s\r\n",
                         gPtrCliPrintHeader, gPtrCliPrintHeader );
            }
            else
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "\r\n%s\r\nSynth Host Port devices\r\n"
                         "HostPort CapBus TWC  GDMA\r\n"
                         "%s\r\n",
                         gPtrCliPrintHeader, gPtrCliPrintHeader );

                for (idx = 0; idx < entriesCount; idx++)
                {
                    if( oemCoreDumpReadHandler(
                            offset,
                            sizeof(synthEpEntry),
                            (PU8)&synthEpEntry ) != HALI_COREDUMP_STATUS_SUCCESS )
                    {
                        ptrErrStr = "\r\nERROR: There was a problem reading the Synth Host port devices entry\r\n";
                        break;
                    }

                    fprintf(&(PtrSessionInfo->OutFileHandle), "%3d", synthEpEntry.Port );
                    // hostcapbus
                    if (synthEpEntry.HostPortCapBus != 0)
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "      %04X", synthEpEntry.HostPortCapBus);
                    }
                    else
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "%10s", "----");
                    }

                    // twc
                    if (synthEpEntry.TWCCapBus != 0)
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "   %04X", synthEpEntry.TWCCapBus);
                    }
                    else
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "%7s", "----");
                    }

                    // gdma
                    if (synthEpEntry.GDMACapBus != 0)
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), " %04X\r\n", synthEpEntry.GDMACapBus);
                    }
                    else
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "%5s\r\n", "----");
                    }

                    offset += sizeof(synthEpEntry);
                }
            }
            fprintf( &(PtrSessionInfo->OutFileHandle), "\n" );
        }
        else
        {
            fprintf( &(PtrSessionInfo->OutFileHandle), "Address & ID Traps, G2H and H2G tables are not supported in BSW mode\r\n" );
            break;
        }
    } while (0);

    if (ptrErrStr)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), ptrErrStr);
    }
}


/**
 *
 * @Name:  cliCoreDumpPrintPortCntrs()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of port error counters.
 *
 * @param PtrSessionInfo   - Pointer to the CLI session information structure.
 * @param PtrErrCntrOffset - The offset in the coredump image for Port error counters.
 *                           This offset will be incremented with the size of Port
 *                           error counter information that was read.
 * @param PortMask         - Port Enabled Mask (Host, Downstream, Fabric)
 *
 * @retval: Pointer to the error string. NULL will be returned if no error.
 *
 *****************************************************************************/
CHAR * cliCoreDumpPrintPortCntrs( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                  U32 * PtrErrCntrOffset,
                                  PMG_PORT_MASK_T(PortMask) )
{
    HALI_COREDUMP_STATUS readStatus = HALI_COREDUMP_STATUS_SUCCESS;
    HALI_COREDUMP_SECTION_ERR_COUNTERS_PORT errCntrPort;
    CHAR *ptrErrStr = NULL;
    U32  offset;
    U16  port;

    /* Print the header */
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
    fprintf(&(PtrSessionInfo->OutFileHandle), "PORT Counters\r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
    fprintf(&(PtrSessionInfo->OutFileHandle), "Port     Port Receiver   Bad TLP   Bad DLLP   Recovery Diag\r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle), "Num         Errors        Errors    Errors        Errors\r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);

    /* Get the port error counters and display */
    offset = *PtrErrCntrOffset;

    for( port = 0; port < PMG_MAX_PORT; port++ )
    {
        /* Print only enabled ports */
        if( PMG_PORT_MASK_TEST(PortMask, port) == FALSE )
        {
            continue;
        }

        /* Get the port error counters */
        readStatus = oemCoreDumpReadHandler( offset, sizeof(errCntrPort), (PU8)&errCntrPort );
        if( readStatus != HALI_COREDUMP_STATUS_SUCCESS )
        {
            ptrErrStr = "\r\nERROR: There was a problem reading the port counter\r\n";
            break;
        }
        offset += sizeof(errCntrPort);

        /* Print the port error counters */
        fprintf(&(PtrSessionInfo->OutFileHandle), "%3d", port);
        fprintf(&(PtrSessionInfo->OutFileHandle), "%13d", errCntrPort.RxErr);
        fprintf(&(PtrSessionInfo->OutFileHandle), "%14d", errCntrPort.BadTLP);
        fprintf(&(PtrSessionInfo->OutFileHandle), "%12d", errCntrPort.BadDLLP);
        fprintf(&(PtrSessionInfo->OutFileHandle), "%13d", MAKE_U16(errCntrPort.RecDiagHigh, errCntrPort.RecDiagLow));
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
    }

    /* Update the traversed offset */
    *PtrErrCntrOffset = offset;

    return ptrErrStr;
}


/**
 *
 * @Name:  cliCoreDumpPrintSerdesCntrs()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of serdes error counters.
 *
 * @param PtrSessionInfo   - Pointer to the CLI session information structure.
 * @param PtrErrCntrOffset - The offset in the coredump image for Serdes error counters.
 *                           This offset will be incremented with the size of serdes
 *                           error counter information that was read.
 *
 * @retval: Pointer to the error string. NULL will be returned if no error.
 *
 *****************************************************************************/
CHAR * cliCoreDumpPrintSerdesCntrs( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                    U32 * PtrErrCntrOffset )
{
    HALI_COREDUMP_SECTION_ERR_COUNTERS_SERDES errCntrSerdes;
    CHAR *ptrErrStr = NULL;
    U32  offset;
    U8   serdes;
    U8   stn;

    /* Print the header */
    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\n%s\r\n"
             "SERDES Counters\r\n"
             "%s\r\n"
             "Phy ID     Port     Error Cntr Value\r\n"
             "%s\r\n",
             gPtrCliPrintHeader, gPtrCliPrintHeader, gPtrCliPrintHeader );

    /* Get the serdes error counters and display */
    offset = *PtrErrCntrOffset;
    if( oemCoreDumpReadHandler(
            offset,
            sizeof(errCntrSerdes),
            (PU8)&errCntrSerdes ) == HALI_COREDUMP_STATUS_SUCCESS )
    {
        offset += sizeof(errCntrSerdes);

        /* Display the error counter value for each serdes in the each station */
        for( stn = 0; stn < PMG_MAX_STN; stn++ )
        {
            for( serdes = 0; serdes < PMG_MAX_STNPORT; serdes++ )
            {
                /* Serdes is mapped to the port */
                if( errCntrSerdes.AssignedPort[((stn * PMG_MAX_STNPORT) + serdes)] != 0xFF )
                {
                    /* Display Phy ID */
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             "%4d      %4d %16d\r\n",
                             ((stn * PMG_MAX_STNPORT) + serdes),
                             errCntrSerdes.AssignedPort[((stn * PMG_MAX_STNPORT) + serdes)],
                             errCntrSerdes.Err[((stn * PMG_MAX_STNPORT) + serdes)] );
                }
            }
        }
    }
    else
    {
        ptrErrStr = "\r\nERROR: There was a problem reading the serdes counter\r\n";
    }

    /* Update the traversed offset */
    *PtrErrCntrOffset = offset;

    return ptrErrStr;
}


/**
 *
 * @Name:  cliCoreDumpPrintGdmaRamCntrs()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of GDMA RAM error counters.
 *
 * @param PtrSessionInfo   - Pointer to the CLI session information structure.
 * @param PtrErrCntrOffset - The offset in the coredump image for GDMA RAM error
 *                           counters. This offset will be incremented with size
 *                           of GDMA RAM error counter information that was read.
 * @param SwitchOpMode     - Switch operating mode when coredump was generated
 *
 * @retval: Pointer to the error string. NULL will be returned if no error.
 *
 *****************************************************************************/
CHAR * cliCoreDumpPrintGdmaRamCntrs( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                     U32 *PtrErrCntrOffset,
                                     U8  SwitchOpMode )
{
    HALI_COREDUMP_SECTION_ERR_COUNTERS_RAM_GDMA errCntrRamGdma;
    HALI_COREDUMP_STATUS readStatus;
    CHAR *ptrErrStr = NULL;
    U32  offset;

    /* Print the header */
    fprintf(&(PtrSessionInfo->OutFileHandle), "GDMA RAM Counters\r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);

    /* Get the GDM RAM error counter and display */
    offset = *PtrErrCntrOffset;

    if( SwitchOpMode == PMG_SW_MODE_SMART_SWITCH )
    {
        readStatus = oemCoreDumpReadHandler( offset, sizeof(errCntrRamGdma), (PU8)&errCntrRamGdma );
        if( readStatus != HALI_COREDUMP_STATUS_SUCCESS )
        {
            ptrErrStr = "\r\nERROR: There was a problem reading the GDMA RAM counter\r\n";
        }
        else
        {
            /* Display the error counter value for each station */
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "GDMA Active Work Req Scoreboard Error Counter %2d\r\n", errCntrRamGdma.ActiveWorkReqSB);
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "GDMA Local Read Scoreboard Error Counter %7d\r\n", errCntrRamGdma.LocalReadSB);
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "GDMA Remote Read Scoreboard Error Counter %6d\r\n", errCntrRamGdma.RemoteReadSB);
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "GDMA TxCQ Interrupt Moderation Error Counter %3d\r\n", errCntrRamGdma.TxCQInterruptMod);
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "GDMA TxCQ BAR Ram error counter %16d\r\n", errCntrRamGdma.TxCQBar);
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "GDMA TxQ BAR Ram error counter %17d\r\n", errCntrRamGdma.TxQBar);
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "GDMA TxQ Head Pointer Ram error counter %8d\r\n", errCntrRamGdma.TxQHeadPtr);
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "GDMA TxQ Tail Pointer Ram error counter %8d\r\n", errCntrRamGdma.TxQTailPtr);
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "GDMA TxQ Work Outstanding Ram error counter %4d\r\n", errCntrRamGdma.TxQWorkOustanding);
        }

        offset += sizeof(errCntrRamGdma);
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "GDMA is not supported in BSW mode\r\n");
    }

    /* Print the terminator */
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);

    /* Update the traversed offset */
    *PtrErrCntrOffset = offset;

    return ptrErrStr;
}


/**
 *
 * @Name:  cliCoreDumpPrintStnRamCntrs()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of station specific RAM error counters.
 *
 * @param PtrSessionInfo   - Pointer to the CLI session information structure.
 * @param PtrErrCntrOffset - The offset in the coredump image for station RAM error
 *                           counters. This offset will be incremented with the size
 *                           of station RAM error counter information that was read.
 *
 * @retval: Pointer to the error string. NULL will be returned if no error.
 *
 *****************************************************************************/
CHAR * cliCoreDumpPrintStnRamCntrs( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                    U32 * PtrErrCntrOffset )
{
    HALI_COREDUMP_STATUS readStatus = HALI_COREDUMP_STATUS_SUCCESS;
    HALI_COREDUMP_SECTION_ERR_COUNTERS_RAM errCntrRam;
    CHAR *ptrErrStr = NULL;
    U32  offset;

    /* Get the station RAM error counter and display */
    offset = *PtrErrCntrOffset;

    readStatus = oemCoreDumpReadHandler( offset, sizeof(errCntrRam), (PU8)&errCntrRam );
    if( readStatus != HALI_COREDUMP_STATUS_SUCCESS )
    {
        ptrErrStr = "\r\nERROR: There was a problem reading the station RAM counter\r\n";
    }
    else
    {
        /* Display the error counter value for each station */
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "TEC Payload RAM0 Instance0 Error Counter %7d\r\n", errCntrRam.TecPldRam0Inst0);
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "TEC Header RAM0 Instance0 Error Counter %8d\r\n", errCntrRam.TecHdrRam0Inst0);
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "TEC PLL RAM Error Counter %22d\r\n", errCntrRam.TecPll);
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "MISC DQD RAM Error Counter %21d\r\n", errCntrRam.DqdRam);
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "MISC DQLL RAM Error Counter %20d\r\n", errCntrRam.DqllRam);
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "MISC SQLL RAM Error Counter %20d\r\n", errCntrRam.SqllRam);
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "MISC Retry buffer RAM Error Counter %12d\r\n", errCntrRam.RetryBufRam);
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "RDR MISC ALUT RAM Error Counter %16d\r\n", errCntrRam.RdrAlut);
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "RDR MISC TEC global to local RAM Error Counter %d\r\n", errCntrRam.TecGblL2LCL);
    }

    offset += sizeof(errCntrRam);

    /* Update the traversed offset */
    *PtrErrCntrOffset = offset;

    return ptrErrStr;
}


/**
 *
 * @Name:  cliCoreDumpPrintRamCntrs()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of RAM error counters section.
 *
 * @param PtrSessionInfo   - Pointer to the CLI session information structure.
 * @param PtrErrCntrOffset - The offset in the coredump image for RAM error counters
 *                           This offset will be incremented with the size of RAM
 *                           error counter information that was read.
 * @param ActiveStnMask    - Bitmask of active stations
 *
 * @retval: Pointer to the error string. NULL will be returned if no error.
 *
 *****************************************************************************/
CHAR * cliCoreDumpPrintRamCntrs( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                 U32 * PtrErrCntrOffset,
                                 U16 ActiveStnMask )
{
    CHAR *ptrErrStr = NULL;
    U32  offset;
    U8   stn;

    /* Print the header */
    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\n%s\r\n"
             "RAM Counters\r\n"
             "%s\r\n",
             gPtrCliPrintHeader, gPtrCliPrintHeader );

    /* Get the RAM error counter and display */
    offset = *PtrErrCntrOffset;
    for( stn = 0; stn < PMG_MAX_STN; stn++ )
    {
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "Station %d RAM Counters\r\n"
                 "%s\r\n",
                 stn, gPtrCliPrintHeader );

        /* Print only active stations */
        if( (ActiveStnMask & (1 << stn)) == FALSE )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "Station  - %d -  (DISABLED)\r\n", stn);
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
            continue;
        }

        ptrErrStr = cliCoreDumpPrintStnRamCntrs( PtrSessionInfo, &offset );

        /* Print the terminator */
        fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);

        if( ptrErrStr != NULL )
        {
            break;
        }
    }

    /* Check for any failure with previous read operation */
    if( ptrErrStr == NULL )
    {
        /* Display Ram error counters for the internal PSB station */
        fprintf(&(PtrSessionInfo->OutFileHandle), "PSB Station RAM Counters\r\n");
        fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);

        ptrErrStr = cliCoreDumpPrintStnRamCntrs( PtrSessionInfo, &offset );

        /* Print the terminator */
        fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
    }

    /* Update the traversed offset */
    *PtrErrCntrOffset = offset;

    return ptrErrStr;
}


/**
 *
 * @Name:  cliCoreDumpPrintNonStnRamCntrs()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of non-station RAM error counters.
 *
 * @param PtrSessionInfo   - Pointer to the CLI session information structure.
 * @param PtrErrCntrOffset - The offset in the coredump image for non-station RAM error
 *                           counters. This offset will be incremented with the size of
 *                           non-station RAM error counter information that was read.
 *
 * @retval: Pointer to the error string. NULL will be returned if no error.
 *
 *****************************************************************************/
CHAR * cliCoreDumpPrintNonStnRamCntrs( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                       U32 *PtrErrCntrOffset )
{
    U32 offset;
    HALI_COREDUMP_STATUS readStatus = HALI_COREDUMP_STATUS_SUCCESS;
    CHAR *ptrErrStr = NULL;
    HALI_COREDUMP_SECTION_ERR_COUNTERS_RAM_NON_STN errCntNonStnRam;

    /* Print the header */
    fprintf(&(PtrSessionInfo->OutFileHandle), "Non-Station RAM Counters\r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);

    /* Get the non-station ram error counters and display */
    offset = *PtrErrCntrOffset;
    readStatus = oemCoreDumpReadHandler( offset, sizeof(errCntNonStnRam), (PU8)&errCntNonStnRam );
    if( readStatus == HALI_COREDUMP_STATUS_SUCCESS )
    {
        offset += sizeof(errCntNonStnRam);

        fprintf(&(PtrSessionInfo->OutFileHandle),
                "RegFile RAM Error Counter %22d\r\n", errCntNonStnRam.RamErrRegFile);
    }
    else
    {
        ptrErrStr = "\r\nERROR: There was a problem reading the Non-Station RAM counter\r\n";
    }

    /* Print the terminator */
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);

    /* Update the traversed offset */
    *PtrErrCntrOffset = offset;

    return ptrErrStr;
}


/**
 *
 * @Name:   cliCoreDumpPrintErrCntrSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of error counter section of a coredump image.
 *
 * @param PtrSessionInfo    - Pointer to the CLI session information structure.
 * @param PtrSectionHeader  - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 * @param SwitchOpMode      - Switch operating mode when coredump was generated
 *
 *****************************************************************************/
void cliCoreDumpPrintErrCntrSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                     PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                     U32 SectionDataOffset,
                                     U8  SwitchOpMode )
{
    HALI_COREDUMP_STATUS readStatus;
    U32 offset = SectionDataOffset;
    PMG_PORT_MASK_T(portMask);
    HALI_COREDUMP_SECTION_ERR_COUNTERS_HDR errCntrHdr;
    CHAR *ptrErrStr = NULL;

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\r\n"
             "-------------------------\r\n"
             "ERROR COUNTER DETAILS\r\n"
             "-------------------------\r\n\n" );

    /* Retrieve the error counter from the coredump section */
    do
    {
        /* Get the Error Counter Header */
        readStatus = oemCoreDumpReadHandler( offset, sizeof(errCntrHdr),
                                             (PU8)&errCntrHdr );
        if( readStatus != HALI_COREDUMP_STATUS_SUCCESS )
        {
            ptrErrStr = "\r\nERROR: There was a problem reading the ErrCntr Header\r\n";
            break;
        }
        offset += sizeof(errCntrHdr);
        memcpy( &portMask, errCntrHdr.ActivePortMask, sizeof(errCntrHdr.ActivePortMask) );

        /* Get the Port Error Counters */
        ptrErrStr = cliCoreDumpPrintPortCntrs( PtrSessionInfo,
                                               &offset,
                                               portMask );
        if( ptrErrStr != NULL )
        {
            break;
        }

        /* Get the Serdes Error Counters */
        ptrErrStr = cliCoreDumpPrintSerdesCntrs( PtrSessionInfo,
                                                 &offset );
        if( ptrErrStr != NULL )
        {
            break;
        }

        /* Get the Station RAM Error Counters*/
        ptrErrStr = cliCoreDumpPrintRamCntrs( PtrSessionInfo,
                                              &offset,
                                              errCntrHdr.ActiveStnMask );
        if( ptrErrStr != NULL )
        {
            break;
        }

        /* Get the Non Station RAM Error Counters */
        ptrErrStr = cliCoreDumpPrintNonStnRamCntrs( PtrSessionInfo,
                                                    &offset );
        if( ptrErrStr != NULL )
        {
            break;
        }

        /* Get the GDMA Error Counters */
        ptrErrStr = cliCoreDumpPrintGdmaRamCntrs( PtrSessionInfo,
                                                  &offset,
                                                  SwitchOpMode );
        if( ptrErrStr != NULL )
        {
            break;
        }

    } while (0);

    if( ptrErrStr )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), ptrErrStr);
    }
}


/**
 *
 * @Name:  cliCoreDumpPrintSwInfo()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of switch information.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param SwInfoOffset   - The offset in the coredump image for switch info
 *
 * @retval: Pointer to the error string. NULL will be returned if no error.
 *
 *****************************************************************************/
CHAR * cliCoreDumpPrintSwInfo( PTR_CLI_SESSION_INFO PtrSessionInfo,
                               U32 SwInfoOffset,
                               U8 SwitchOpMode  )
{
    U8                         stnIdx;
    U8                         stnQuad;
    PMG_SWITCH_PROP            swProp;
    CHAR                       *ptrErrStr = NULL;
    HALI_COREDUMP_STATUS       readStatus;
    U32                        offset;
    U8                         pmgType;

    offset = SwInfoOffset;

    do
    {
        /* Get PCIe Manager Type */
        readStatus = oemCoreDumpReadHandler( offset, sizeof(pmgType), &pmgType );
        if( readStatus != HALI_COREDUMP_STATUS_SUCCESS )
        {
            ptrErrStr = "\r\nERROR: There was a problem reading PCIe Manager Type.\r\n";
            break;
        }

        offset += sizeof(pmgType);

        /* Get switch properties */
        readStatus = oemCoreDumpReadHandler( offset, sizeof(swProp),
                                             (PU8)&swProp );
        if( readStatus != HALI_COREDUMP_STATUS_SUCCESS )
        {
            ptrErrStr = "\r\nERROR: There was a problem reading switch info properties.\r\n";
            break;
        }

        offset += sizeof(swProp);

        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "\r\nSwitch Properties\r\n"
                 "-----------------\r\n"
                 "PCIe Fabric ID   : %04X\r\n"
                 "Switch Mode      : %s\r\n"
                 "PCIe Manager     : %s\r\n"
                 "Active Stn Count : %d (%X lanes)\r\n"
                 "Option Flags     : %04Xh (",
                 swProp.SwitchID.u.ID,
                 (SwitchOpMode == PMG_SW_MODE_BASE) ? "Base Mode with FW (BSW)" : "Smart Switch (SSW)",
                 (SwitchOpMode == PMG_SW_MODE_BASE) ? "N/A" :
                  ((pmgType == PMG_MODE_TYPE_VS) ? "Virtual Switch (VS)" : "Traditional Switch (TS)"),
                 swProp.StnCount, swProp.ChipID,
                 swProp.Flags );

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

        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "          Port     Port\r\n"
                 "Station   Count   Config\r\n"
                 "-----------------------------------------\r\n" );
        for( stnIdx = 0; stnIdx < PMG_MAX_STN; stnIdx++ )
        {
            fprintf( &(PtrSessionInfo->OutFileHandle), "%4d  %7d      ",
                     stnIdx, swProp.Stn[stnIdx].ActivePortCount );
            if( swProp.Stn[stnIdx].Config == PMG_ATLAS_STN_CFG_DISABLED )
            {
                fprintf( &(PtrSessionInfo->OutFileHandle), " -X-  (DISABLED)\r\n" );
            }
            else
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "%04Xh (", swProp.Stn[stnIdx].Config );

                /* Station config made up of 4 quad configs */
                for( stnQuad = 0; stnQuad < 4; stnQuad++ )
                {
                    switch( (swProp.Stn[stnIdx].Config >> (stnQuad * 4)) & 0x7 )
                    {
                        // x16 & x8 are special cases where a single quad covers more than 4 ports/lanes
                        case PMG_ATLAS_STN_QUAD_CFG_x16:
                            if( stnQuad == 0 )
                            {
                                fprintf( &(PtrSessionInfo->OutFileHandle), "x16" );
                            }
                            break;

                        case PMG_ATLAS_STN_QUAD_CFG_x8:
                            if( (stnQuad == 0) || (stnQuad == 2) )
                            {
                                fprintf( &(PtrSessionInfo->OutFileHandle), "x8" );
                            }
                            break;

                        case PMG_ATLAS_STN_QUAD_CFG_x4:
                            fprintf( &(PtrSessionInfo->OutFileHandle), "x4" );
                            break;

                        case PMG_ATLAS_STN_QUAD_CFG_x2x2:
                            fprintf( &(PtrSessionInfo->OutFileHandle), "x2x2" );
                            break;

                        case PMG_ATLAS_STN_QUAD_CFG_x2x1x1:
                            fprintf( &(PtrSessionInfo->OutFileHandle), "x2x1x1" );
                            break;

                        case PMG_ATLAS_STN_QUAD_CFG_x1x1x2:
                            fprintf( &(PtrSessionInfo->OutFileHandle), "x1x1x2" );
                            break;

                        case PMG_ATLAS_STN_QUAD_CFG_x1x1x1x1:
                            fprintf( &(PtrSessionInfo->OutFileHandle), "x1x1x1x1" );
                            break;

                        default:
                            fprintf( &(PtrSessionInfo->OutFileHandle), "--INVALID--" );
                            break;
                    }
                }
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         ")%s\r\n",
                         (swProp.Stn[stnIdx].Flags & PMG_SW_STN_FLAG_DS_DPR_ENABLED) ?
                         " [DPR enabled]" : "" );
            }
        }
        fprintf( &(PtrSessionInfo->OutFileHandle), "\r\n" );
    } while(0);

    return ptrErrStr;
}


/**
 *
 * @Name:  cliCoreDumpPrintDebugRegInfo()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of PCIe debug registers infomation.
 *
 * @param PtrSessionInfo    - Pointer to the CLI session information structure.
 * @param PortMask          - Port Enabled Mask (Downstream)
 * @param PtrDebugRegOffset - The offset in the coredump image for debug register.
 *                            This offset will be incremented with the size of
 *                            debug register information that was read.
 *
 * @retval: Pointer to the error string. NULL will be returned if no error.
 *
 *****************************************************************************/
CHAR * cliCoreDumpPrintDebugRegInfo( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                     PMG_PORT_MASK_T( PortMask ),
                                     U32 * PtrDebugRegOffset )
{
    U32                                                      offset;
    HALI_COREDUMP_SECTION_PCIE_PORT_DEBUG_REG_DETAILS        portReg;
    U16                                                      port;
    HALI_COREDUMP_STATUS                                     readStatus = HALI_COREDUMP_STATUS_SUCCESS;
    CHAR                                                     *ptrErrStr = NULL;

    /* Print the header */
    fprintf( &(PtrSessionInfo->OutFileHandle),
            "\r\n"
            "==================================================================================================\r\n"
            "Port Type DevCap   DevCtrl  LinkCap  LinkCtrl SlotCap  SlotCtrl LinkCap2 LinkCtrl Second   Framing\r\n"
            "                   Stat              Stat              Stat              Stat2    LinkStat Error  \r\n"
            "==================================================================================================\r\n");

    /* Get the port property */
    offset = *PtrDebugRegOffset;
    for( port = 0; port < PMG_MAX_PORT; port++ )
    {
        /* Print only enabled ports */
        if( PMG_PORT_MASK_TEST( PortMask, port ) == FALSE )
        {
            continue;
        }

        /* Get the PCIe debug registers details */
        readStatus = oemCoreDumpReadHandler( offset, sizeof(HALI_COREDUMP_SECTION_PCIE_PORT_DEBUG_REG_DETAILS), (PU8)&portReg );
        if( readStatus != HALI_COREDUMP_STATUS_SUCCESS )
        {
            ptrErrStr = "\r\nERROR: There was a problem reading the port debug register\r\n";
            break;
        }
        offset += sizeof(portReg);

        /* Print the port debug registers */
        if( portReg.Type == PMG_SW_PORT_TYPE_DISABLED )
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "%4d   <DISABLED>\r\n", port );
            continue;
        }

        fprintf( &(PtrSessionInfo->OutFileHandle),
                 " %3d %02X   %08X %08X %08X %08X %08X %08X %08X %08X %04X     %d\r\n",
                 port,
                 portReg.Type,
                 portReg.DeviceCap,
                 portReg.DeviceCtrlStat,
                 portReg.LinkCap,
                 portReg.LinkCtrlStat,
                 portReg.SlotCap,
                 portReg.SlotCtrlStat,
                 portReg.LinkCap2,
                 portReg.LinkCtrlStat2,
                 portReg.ExtCapaLaneErrorStat,
                 portReg.FramingErrorStat );
    }

    /* Print the terminator */
    fprintf( &(PtrSessionInfo->OutFileHandle),
         "==================================================================================================\r\n\n" );

    /* Update the traversed offset */
    *PtrDebugRegOffset = offset;

    return ptrErrStr;
}


/**
 *
 * @Name:   cliCoreDumpPrintPcieDebugRegSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of miscellaneous PCIe debug register section of a coredump image.
 *
 * @param PtrSessionInfo    - Pointer to the CLI session information structure.
 * @param PtrSectionHeader  - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 * @param SwitchOpMode      - Switch operating mode when coredump was generated
 *
 *****************************************************************************/
void cliCoreDumpPrintPcieDebugRegSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                          PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                          U32 SectionDataOffset,
                                          U8 SwitchOpMode )
{
    HALI_COREDUMP_STATUS    readStatus;
    CHAR                    *ptrErrStr = NULL;
    U32                     offset = SectionDataOffset;
    PMG_PORT_MASK_T( portMask );

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\r\n"
             "-------------------------\r\n"
             "PCIE DEBUG REGISTER DETAILS\r\n"
             "-------------------------\r\n\n" );

    /*
     * Retrieve the PCIe debug registers from the coredump section
     * HALI_COREDUMP_SECTIONTYPE_PCIE_DEBUG_REG
     */
    do
    {
        /* Get the port mask */
        readStatus = oemCoreDumpReadHandler( offset, sizeof(portMask), (PU8)&portMask );
        if( readStatus != HALI_COREDUMP_STATUS_SUCCESS )
        {
            ptrErrStr = "\r\nERROR: There was a problem reading the port mask\r\n";
            break;
        }
        offset += sizeof(portMask);

        /* Print port debug registers */
        ptrErrStr = cliCoreDumpPrintDebugRegInfo( PtrSessionInfo,
                                                  portMask,
                                                  &offset );
        if( ptrErrStr != NULL )
        {
            break;
        }
    } while( 0 );

    if( ptrErrStr )
    {
        fprintf( &(PtrSessionInfo->OutFileHandle), ptrErrStr );
    }
}


/**
 *
 * @Name:   cliCoreDumpPrintDlutRegSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of DLUT register section of a coredump image.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param PtrSectionHeader - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 * @param SwitchOpMode      - Switch operating mode when coredump was generated
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
void cliCoreDumpPrintDlutRegSection(PTR_CLI_SESSION_INFO PtrSessionInfo,
                                    PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                    U32 SectionDataOffset,
                                    U8 SwitchOpMode)
{
    HALI_COREDUMP_STATUS status;
    PMG_STATUS           pmgStatus;
    U32 length;
    U32 offset = SectionDataOffset;
    U8  stn;
    U16 idx;
    U16 numRegs;
    U32 remainder;
    U16 regIdx;
    U16 maxRegPerBuffer;
    U32 buffer[CLI_DLUT_BUFFER_SIZE];
    PTR_HALI_COREDUMP_SECTION_DLUT_REG_DETAILS ptrDlutRegDetails;
    PMG_PORT_MASK_T(portMask);
    PMG_SWITCH_PROP swProp;

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\r\n"
             "-------------------------\r\n"
             "DLUT REGISTER DETAILS\r\n"
             "-------------------------\r\n\n" );

    // check switch mode
    if( SwitchOpMode != PMG_SW_MODE_SMART_SWITCH )
    {
        fprintf( &(PtrSessionInfo->OutFileHandle), "DLUT Registers are not supported in BSW mode\r\n" );
        return;
    }

    // get fabric port mask
    pmgStatus = pmgiGetPortMask(PMG_PORT_MASK_FILTER_FABRIC, portMask);
    if (pmgStatus == PMG_STATUS_SUCCESS)
    {
        if (PMG_PORT_MASK_TEST_ANY(portMask) == FALSE)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    " - No fabric port enabled -\r\n");
            return;
        }
    }
    else
    {
        /* unable to acquire port mask for Fabric port, abort */
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "ERROR: There was a problem locating Fabric port\r\n");
        return;
    }

    // retrieve switch properties
    pmgStatus = pmgiQuerySwitchProp( &swProp );
    if( pmgStatus != PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "ERROR: Failed to get switch properties, pmgStatus=%02d\r\n", pmgStatus);
        return;
    }

    maxRegPerBuffer = BYTES_TO_DWORDS(sizeof(buffer));

    for (stn = 0; stn < PMG_MAX_STN; ++stn)
    {
        /* remainder is the number of datum left to process in current station's DLUT */
        ptrDlutRegDetails = (PTR_HALI_COREDUMP_SECTION_DLUT_REG_DETAILS)buffer;

        // skip if station is disabled
        if( swProp.Stn[stn].Config == PMG_ATLAS_STN_CFG_DISABLED )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "Station %02d -  (DISABLED)\r\n", stn);
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
            offset += DWORDS_TO_BYTES(sizeof(HALI_COREDUMP_SECTION_DLUT_REG_DETAILS));
            continue;
        }

        /*
         * Retrieve the DLUT choice tbl from coredump image
         *
         * set length to everything up to DomainTbl defined in
         * struct (should containing station number and choice tbl)
         *
         * DomainTbl is too large to fit in the buffer, so it is
         * processed separately.
         */
        regIdx = 0;
        length = OFFSETOF(HALI_COREDUMP_SECTION_DLUT_REG_DETAILS, DomainTbl);
        status = oemCoreDumpReadHandler(offset, length, (PU8)ptrDlutRegDetails);
        if (status != HALI_COREDUMP_STATUS_SUCCESS)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "\r\nERROR: There was a problem reading the DLUT choice registers\r\n");
            return;
        }

        offset += length;
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nStation %02d\r\n"
                "-----------------\r\n"
                "Choice Registers\r\n"
                "-----------------\r\n",
                ptrDlutRegDetails->Num); //ptrDlutRegDetails->Num = stn

        for (idx = 0; idx < HALI_COREDUMP_DLUT_CHOICE_TBL_SIZE; ++idx, ++regIdx)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    " %02d    %08Xh\r\n",
                    idx,
                    ptrDlutRegDetails->ChoiceReg[idx]);
        }

        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nDomain Registers\r\n"
                "%s",
                gPtrCliPrintHeader);

        /*
         * Retrieve the DLUT domain tbl from the coredump image
         */
        regIdx = 0;
        remainder = HALI_COREDUMP_DLUT_DOMAIN_TBL_SIZE;

        do
        {
            /* numRegs counts DWORDs, length counts BYTEs */
            numRegs = MIN(remainder, maxRegPerBuffer);
            length = DWORDS_TO_BYTES(numRegs);
            status = oemCoreDumpReadHandler(offset, length, (PU8)buffer);
            if (status != HALI_COREDUMP_STATUS_SUCCESS)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\nERROR: There was a problem reading the DLUT domain registers\r\n");
                return;
            }

            offset += length;
            remainder -= numRegs;

            for (idx = 0; idx < numRegs; ++idx, ++regIdx)
            {
                /* display up to 8 entries per line
                 * so insert newline and label every 8 datum */
                if ((regIdx % 8) == 0)
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "\r\n %02X: ", regIdx);
                }
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "%08X ", buffer[idx]);
            }

            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
        } while (remainder != 0);

        fprintf(&(PtrSessionInfo->OutFileHandle),
                "%s\r\n", gPtrCliPrintHeader);
    }
}


/**
 *
 * @Name:  cliCoreDumpPrintSingleEndPointProp()
 *
 * @Description A helper function for cliCoreDump which outputs the contents
 *              of end point properties
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param EndPointOffset - The offset in the coredump image for EndPointProp
 *
 * @retval: Pointer to the error string. NULL will be returned if no error.
 *
 *****************************************************************************/
void * cliCoreDumpPrintSingleEndPointProp( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                           U32 EndPointOffset )
{
    U8                   idx;
    U32                  offset;
    PMG_EP_DEV_PROP      epProp;
    HALI_COREDUMP_STATUS readStatus = HALI_COREDUMP_STATUS_SUCCESS;
    CHAR                 *ptrErrStr = NULL;

    /* Print the header */
    fprintf( &(PtrSessionInfo->OutFileHandle),
             "%s\r\n"
             "DS     Dev    Ven    Glbl       Slot   Host   Host       Assigned   Device\r\n"
             "Port   ID     ID     BDF        Num    Port   BDF        to Host    State\r\n"
             "%s\r\n",
             gPtrCliPrintHeader, gPtrCliPrintHeader );

    offset = EndPointOffset;

    /* Get the endpoint property */
    readStatus = oemCoreDumpReadHandler( offset, sizeof(PMG_EP_DEV_PROP), (PU8)&epProp );
    if( readStatus != HALI_COREDUMP_STATUS_SUCCESS )
    {
        ptrErrStr = "\r\nERROR: There was a problem reading the EndPoint property\r\n";
    }

    /* Print the end point details */
    fprintf( &(PtrSessionInfo->OutFileHandle), "%04d   %04X   %04X   %02X:%02X.%X    %04d ",
             epProp.PortNum, epProp.DevId, epProp.VenId,
             PCIE_TLP_RID_TO_BUS(epProp.GID),
             PCIE_TLP_RID_TO_DEVICE(epProp.GID),
             PCIE_TLP_RID_TO_FUNCTION(epProp.GID),
             epProp.SlotNum
            );

    /* Host assignment */
    if( epProp.Flags.Bits.AssignedToHost )
    {
        if( PCIE_TLP_RID_TO_BUS(epProp.HostGID) == 0 )
        {
            /* If bus is 0, host has not enumerated device yet */
            fprintf( &(PtrSessionInfo->OutFileHandle),
                       "%4d     N/A        ",
                       epProp.HostPort
                    );
        }
        else
        {
            /* Host properties & device state */
            fprintf( &(PtrSessionInfo->OutFileHandle),
                       "%4d     %02X:%02X.%X    ",
                       epProp.HostPort,
                       PCIE_TLP_RID_TO_BUS(epProp.HostGID),
                       PCIE_TLP_RID_TO_DEVICE(epProp.HostGID),
                       PCIE_TLP_RID_TO_FUNCTION(epProp.HostGID)
                    );
        }
    }
    else
    {
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "%4s     %s         ",
                 "--", "--" );
    }

    fprintf( &(PtrSessionInfo->OutFileHandle),
              "%5s      ",
              (epProp.Flags.Bits.AssignedToHost == TRUE) ? "TRUE " :
               "FALSE" );

    /* Print the device state */
    fprintf( &(PtrSessionInfo->OutFileHandle),
             "%s\r\n",
             (epProp.Flags.Bits.EpStatus == PMG_IO_DEVICE_FLAGS_WORKING) ? "Working" :
             (epProp.Flags.Bits.EpStatus == PMG_IO_DEVICE_FLAGS_ERR_STATE) ? "Error/non-working" :
             (epProp.Flags.Bits.EpStatus == PMG_IO_DEVICE_FLAGS_RES_ERR)   ? "Resource assign error" :
             "Unknown" );

    /* Print the header */
    fprintf( &(PtrSessionInfo->OutFileHandle),
             "%s\r\n"
             " BAR   Addr       Size       Flags    Host Addr\r\n"
             "%s\r\n",
             gPtrCliPrintHeader, gPtrCliPrintHeader );

    for( idx = 0; idx < PMG_EP_BAR_MAX_COUNT; idx++ )
    {
        if (epProp.Bars[idx].BarAddr != 0)
        {
            fprintf( &(PtrSessionInfo->OutFileHandle), "%3d    %08X   %08X   %04X     %08X\r\n",
                     idx,
                     epProp.Bars[idx].BarAddr,
                     epProp.Bars[idx].BarSize,
                     epProp.Bars[idx].BarFlags,
                     epProp.Bars[idx].AddrRemote );
        }
    }

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "--------------------------------------------------------------------------------\r\n");

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "AER Regs: %08X  %08X  %08X  %08X  %08X  %08X  %08X\r\n",
             epProp.AerRegs[0], epProp.AerRegs[1], epProp.AerRegs[2],
             epProp.AerRegs[3], epProp.AerRegs[4], epProp.AerRegs[5], epProp.AerRegs[6] );

    /* Print the terminator */
    fprintf( &(PtrSessionInfo->OutFileHandle), "%s\r\n\n", gPtrCliPrintHeader );
    return ptrErrStr;
}


/**
 *
 * @Name: cliCoreDumpPrintEndPointPropSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of all valid endpoint props section of a coredump image.
 *
 * @param PtrSessionInfo    - Pointer to the CLI session information structure.
 * @param PtrSectionHeader  - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 * @param SwitchOpMode      - Switch operating mode when coredump was generated
 *
 *****************************************************************************/
void cliCoreDumpPrintEndPointPropSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                          PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                          U32 SectionDataOffset,
                                          U8 SwitchOpMode )
{
    U8                      epIndex;
    U8                      epNums;
    HALI_COREDUMP_STATUS    readStatus;
    CHAR                    *ptrErrStr = NULL;
    U32                     offset = SectionDataOffset;

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\r\n-------------------------\r\n"
             "PCIE ENDPOINT PROPERTIES\r\n"
             "-------------------------\r\n\n" );

    do
    {
        /* Print the data according to the switchOpMode */
        if( SwitchOpMode == PMG_SW_MODE_SMART_SWITCH )
        {
            /* Get the number of EPs */
            readStatus = oemCoreDumpReadHandler( offset, sizeof(epNums), (PU8)&epNums );
            if( readStatus != HALI_COREDUMP_STATUS_SUCCESS )
            {
                ptrErrStr = "\r\nERROR: There was a problem reading the total number of EPs\r\n";
                break;
            }
            offset += sizeof(epNums);
            offset += 2; // Skip the Reserved field

            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "Available EP Count : %d\r\n\n",
                     epNums );

            /* EndPoint properties */
            for( epIndex = 0; epIndex < epNums; epIndex++ )
            {
                ptrErrStr = cliCoreDumpPrintSingleEndPointProp( PtrSessionInfo, offset );
                if( ptrErrStr != NULL )
                {
                    break;
                }
                offset += sizeof( PMG_EP_DEV_PROP );
            }
        }
        else
        {
            fprintf( &(PtrSessionInfo->OutFileHandle), "EP properties is not supported in BSW mode\r\n" );
        }
    } while( 0 );

    if( ptrErrStr )
    {
        fprintf( &(PtrSessionInfo->OutFileHandle), ptrErrStr );
    }
}


/**
 *
 * @Name:   cliCoreDumpPrintOOBInfoSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of OOB info section of a coredump image.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param PtrSectionHeader - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 *
 *****************************************************************************/
void cliCoreDumpPrintOOBInfoSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                     PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                     U32 SectionDataOffset )
{
    PTR_HALI_COREDUMP_SECTION_OOB_INFO ptrOOBInfoCoreDump;
    HALI_COREDUMP_STATUS readStatus;
    U32 offset = SectionDataOffset;
    CHAR *ptrErrStr = NULL;
    U8 index = 0, index1 = 0;
    U8 isAnyPendingCmdCtx = FALSE;

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\r\n"
             "-------------------------\r\n"
             "OOB INFO\r\n"
             "-------------------------\r\n\n" );

    /*
     * Retrieve the OOB info from the coredump section
     */
    do
    {
        /* Allocate heap mem to store OOB info for retrieving OOB info section of core dump */
        ptrOOBInfoCoreDump = haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(HALI_COREDUMP_SECTION_OOB_INFO));
        if( ptrOOBInfoCoreDump == NULL )
        {
            ptrErrStr = "\r\nERROR: There was a problem allocating heap memory to store OOB info core dump\r\n";
            break;
        }

        /* Get the entire OOB info of core dump structure */
        readStatus = oemCoreDumpReadHandler(offset, sizeof(HALI_COREDUMP_SECTION_OOB_INFO),
                                            (PU8)ptrOOBInfoCoreDump);
        if( readStatus != HALI_COREDUMP_STATUS_SUCCESS )
        {
            ptrErrStr = "\r\nERROR: There was a problem reading the OOB info section of core dump\r\n";

            /* Release heap mem */
            haliFree(ptrOOBInfoCoreDump);

            break;
        }

        fprintf(&(PtrSessionInfo->OutFileHandle), "-----MCTP INFO-----\r\n");
        fprintf(&(PtrSessionInfo->OutFileHandle), "MaxNumSupportedMctpNetworks = %d\r\n", ptrOOBInfoCoreDump->MctpInfo.MaxNumSupportedMctpNetworks);
        fprintf(&(PtrSessionInfo->OutFileHandle), "MaxNumMctpEndpoints = %d\r\n", ptrOOBInfoCoreDump->MctpInfo.MaxNumMctpEndpoints);
        fprintf(&(PtrSessionInfo->OutFileHandle), "NumPhyTransportBinding = %d\r\n", ptrOOBInfoCoreDump->MctpInfo.NumPhyTransportBinding);
        fprintf(&(PtrSessionInfo->OutFileHandle), "AssemblyMsgTMO = %d secs\r\n\n", ptrOOBInfoCoreDump->MctpInfo.AssemblyMsgTMO);


        fprintf(&(PtrSessionInfo->OutFileHandle), "-----MCTP I2C INFO-----\r\n");
        fprintf(&(PtrSessionInfo->OutFileHandle), "Channel = 0x%x, SlaveAddress = 0x%x\r\n", ptrOOBInfoCoreDump->MctpInfo.MctpIstwiCfgInfo.Channel,
                                                                                              ptrOOBInfoCoreDump->MctpInfo.MctpIstwiCfgInfo.SlaveAddress);
        fprintf(&(PtrSessionInfo->OutFileHandle), "MasterAvgByteBusTmoInUs = %d\r\n", ptrOOBInfoCoreDump->MctpInfo.MctpIstwiCfgInfo.MasterAvgByteBusTmoInUs);
        fprintf(&(PtrSessionInfo->OutFileHandle), "MasterSmbusParamTlowClkExtValUs = 0x%x, MasterSmbusParamTTmoTimerValUs = 0x%x\r\n", ptrOOBInfoCoreDump->MctpInfo.MctpIstwiCfgInfo.MasterSmbusParamTlowClkExtValUs,
                                                                                                                        ptrOOBInfoCoreDump->MctpInfo.MctpIstwiCfgInfo.MasterSmbusParamTTmoTimerValUs);
        fprintf(&(PtrSessionInfo->OutFileHandle), "MasterSmbusParamFlags = 0x%x\r\n\n", ptrOOBInfoCoreDump->MctpInfo.MctpIstwiCfgInfo.MasterSmbusParamFlags);

        fprintf(&(PtrSessionInfo->OutFileHandle), "-----MCTP PHYS BINDING INFO-----\r\n");
        /* Print the header */
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "%s\r\n"
                "BindingType   ConfigFlags  EndpointID   MaxMTUSize\r\n"
                "%s\r\n",
                gPtrCliPrintHeader, gPtrCliPrintHeader);

        for( index = 0; index < HALI_COREDUMP_OOB_MAX_MCTP_BINDINGS; index++ )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "%s           0x%08X   0x%02X         0x%08X\r\n",
                    ptrOOBInfoCoreDump->MctpInfo.MctpBindingInfo[index].BindingType?"I2C":"PCI",
                    ptrOOBInfoCoreDump->MctpInfo.MctpBindingInfo[index].Flags,
                    ptrOOBInfoCoreDump->MctpInfo.MctpBindingInfo[index].EndpointID,
                    ptrOOBInfoCoreDump->MctpInfo.MctpBindingInfo[index].MaxMTUSize);
        }

        /* Print the terminator */
        fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n\n", gPtrCliPrintHeader);

        fprintf(&(PtrSessionInfo->OutFileHandle), "-----PLDM INFO-----\r\n");

        fprintf(&(PtrSessionInfo->OutFileHandle), "PldmFWDLStatus = 0x%x\r\n", ptrOOBInfoCoreDump->PldmInfo.PldmFWDLInfo.PldmFWDLStatus);
        fprintf(&(PtrSessionInfo->OutFileHandle), "PldmFWDLPrevStatus = 0x%x\r\n", ptrOOBInfoCoreDump->PldmInfo.PldmFWDLInfo.PldmFWDLPrevStatus);
        fprintf(&(PtrSessionInfo->OutFileHandle), "PldmFWDLTotalImageSize = 0x%x\r\n", ptrOOBInfoCoreDump->PldmInfo.PldmFWDLInfo.PldmFWDLTotalImageSize);
        fprintf(&(PtrSessionInfo->OutFileHandle), "PldmFWDLImgVerifyStatus = 0x%x\r\n", ptrOOBInfoCoreDump->PldmInfo.PldmFWDLInfo.PldmFWDLImgVerifyStatus);
        fprintf(&(PtrSessionInfo->OutFileHandle), "PldmFWDLNumCmds = 0x%x\r\n\n", ptrOOBInfoCoreDump->PldmInfo.PldmFWDLInfo.PldmFWDLNumCmds);


        /* Print the header */
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "%s\r\n"
                "CmdType   CmdOpcode   CmdStatus   BuffAddr    Offset      Size        RWBuffStat\r\n"
                "%s\r\n",
                gPtrCliPrintHeader, gPtrCliPrintHeader);

        /* Command ctx dump */
        for( index = 0; index < ptrOOBInfoCoreDump->PldmInfo.PldmFWDLInfo.PldmFWDLNumCmds; index++ )
        {
            /* Print pending command context */
            if( ptrOOBInfoCoreDump->PldmInfo.PldmFWDLInfo.PldmFWDLCmdInfo[index].PldmAppCmdType != 0xFF )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "0x%02X      0x%04X      0x%04X      0x%08X  0x%08X  0x%08X  0x%02X\r\n",
                        ptrOOBInfoCoreDump->PldmInfo.PldmFWDLInfo.PldmFWDLCmdInfo[index].PldmAppCmdType,
                        ptrOOBInfoCoreDump->PldmInfo.PldmFWDLInfo.PldmFWDLCmdInfo[index].PldmAppCmdOpcode,
                        ptrOOBInfoCoreDump->PldmInfo.PldmFWDLInfo.PldmFWDLCmdInfo[index].PldmAppCmdStatus,
                        (U32)(ptrOOBInfoCoreDump->PldmInfo.PldmFWDLInfo.PldmFWDLCmdInfo[index].PtrPldmCmdFWDLBuffAddr),
                        ptrOOBInfoCoreDump->PldmInfo.PldmFWDLInfo.PldmFWDLCmdInfo[index].PldmCmdFWDLSize,
                        ptrOOBInfoCoreDump->PldmInfo.PldmFWDLInfo.PldmFWDLCmdInfo[index].PldmCmdFWDLOffset,
                        ptrOOBInfoCoreDump->PldmInfo.PldmFWDLInfo.PldmFWDLCmdInfo[index].PldmAppCmdRwBufferStatus);

                isAnyPendingCmdCtx = TRUE;
            }
        }

        /* No pending command context found */
        if( !isAnyPendingCmdCtx )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "  !!!  None Active PLDM FWDL command is found  !!!\r\n");
        }


        /* Print the terminator */
        fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n\n", gPtrCliPrintHeader);

        fprintf( &(PtrSessionInfo->OutFileHandle), "-----SPDM and Certificate INFO-----\r\n" );

        fprintf( &(PtrSessionInfo->OutFileHandle), "\nCertificate Information:\r\n" );
        fprintf( &(PtrSessionInfo->OutFileHandle), "------------------------\r\n" );

        /* Fill the SPDM security settings */
        fprintf( &(PtrSessionInfo->OutFileHandle), "NumSlotGroups = 0x%x\r\n",
            ptrOOBInfoCoreDump->SpdmInfo.NumSlotGroups );
        fprintf( &(PtrSessionInfo->OutFileHandle), "NumSlots = 0x%x\r\n",
            ptrOOBInfoCoreDump->SpdmInfo.NumSlots );
        fprintf( &(PtrSessionInfo->OutFileHandle), "MaxCertChainLength = 0x%x\r\n",
            ptrOOBInfoCoreDump->SpdmInfo.MaxCertChainLength );
        fprintf( &(PtrSessionInfo->OutFileHandle), "SealedSlots = 0x%x\r\n",
            ptrOOBInfoCoreDump->SpdmInfo.SealedSlots );
        fprintf( &(PtrSessionInfo->OutFileHandle), "MgmtPTUpdatableSlots = 0x%x\r\n\n",
            ptrOOBInfoCoreDump->SpdmInfo.MgmtPTUpdatableSlots );

        fprintf( &(PtrSessionInfo->OutFileHandle), "\r\n\nSPDM Information:\r\n" );
        fprintf( &(PtrSessionInfo->OutFileHandle), "-----------------\r\n" );
        fprintf( &(PtrSessionInfo->OutFileHandle), "NumVersionRecords = 0x%x\r\n",
            ptrOOBInfoCoreDump->SpdmInfo.NumVersionRecords );
        /* Print supported SPDM version info, only if NumVersionRecords is a valid value */
        if( ptrOOBInfoCoreDump->SpdmInfo.NumVersionRecords != 0xFF )
        {
            for( index = 0; index < ptrOOBInfoCoreDump->SpdmInfo.NumVersionRecords; index++ )
            {
                fprintf( &(PtrSessionInfo->OutFileHandle), "SPDMVersion[%d] = 0x%x\r\n",
                    index, ptrOOBInfoCoreDump->SpdmInfo.SPDMVersion[index] );
            }
        }

        /* Fill Certificate slots configuration */
        fprintf( &(PtrSessionInfo->OutFileHandle), "\nNumCertAlgos = 0x%x\r\n",
            ptrOOBInfoCoreDump->SpdmInfo.NumCertAlgos );
        /* Print supported certificate algorithm info, only if NumCertAlgos is a valid value */
        if( (ptrOOBInfoCoreDump->SpdmInfo.NumCertAlgos != 0xFF) &&
            (ptrOOBInfoCoreDump->SpdmInfo.NumCertAlgos != 0) )
        {
            /* Print the header */
            fprintf( &(PtrSessionInfo->OutFileHandle),
                    "%s\r\n"
                    "Index   SlotGroup   BaseAsymAlgo   BaseHashAlgo\r\n"
                    "%s\r\n",
                    gPtrCliPrintHeader, gPtrCliPrintHeader );
            for( index = 0; index < ptrOOBInfoCoreDump->SpdmInfo.NumCertAlgos; index++ )
            {
                 fprintf( &(PtrSessionInfo->OutFileHandle),
                     "  0x%02X          0x%02X       0x%08X     0x%08X\r\n",
                     index,
                     ptrOOBInfoCoreDump->SpdmInfo.CertificateAlgorithm[index].SlotGroup,
                     ptrOOBInfoCoreDump->SpdmInfo.CertificateAlgorithm[index].BaseAsymAlgo,
                     ptrOOBInfoCoreDump->SpdmInfo.CertificateAlgorithm[index].BaseHashAlgo );
            }
            /* Print the terminator */
            fprintf( &(PtrSessionInfo->OutFileHandle), "%s\r\n\n", gPtrCliPrintHeader );
        }

        /* Fill Measurement algorithms configuration */
        fprintf( &(PtrSessionInfo->OutFileHandle), "MeasSpecification = 0x%x\r\n",
            ptrOOBInfoCoreDump->SpdmInfo.MeasSpecification );
        fprintf( &(PtrSessionInfo->OutFileHandle), "MeasurementHashAlgo = 0x%x\r\n\n",
            ptrOOBInfoCoreDump->SpdmInfo.MeasurementHashAlgo );

        /* Fill Capabilities */
        fprintf( &(PtrSessionInfo->OutFileHandle), "SpdmCapFLags = 0x%x\r\n",
            ptrOOBInfoCoreDump->SpdmInfo.SpdmCapFLags );
        fprintf( &(PtrSessionInfo->OutFileHandle), "SpdmCapCTExponent = 0x%x\r\n\n",
            ptrOOBInfoCoreDump->SpdmInfo.SpdmCapCTExponent );

        fprintf(&(PtrSessionInfo->OutFileHandle), "NumSlotGroups = 0x%x\r\n",
            ptrOOBInfoCoreDump->SpdmInfo.NumSlotGroups);
        fprintf(&(PtrSessionInfo->OutFileHandle), "NumSlots = 0x%x\r\n",
            ptrOOBInfoCoreDump->SpdmInfo.NumSlots);

        /* Print supported certificate algorithm info, only if NumSlotGroups and NumSlots are valid values */
        if( (ptrOOBInfoCoreDump->SpdmInfo.NumSlotGroups != 0xFF) &&
            (ptrOOBInfoCoreDump->SpdmInfo.NumSlotGroups != 0) &&
            (ptrOOBInfoCoreDump->SpdmInfo.NumSlots != 0xFF) &&
            (ptrOOBInfoCoreDump->SpdmInfo.NumSlots != 0) )
        {
            /* Print the header */
            fprintf( &(PtrSessionInfo->OutFileHandle),
                    "%s%s\r\n"
                    "Group(slot)   Number(slot)   SlotNumGroup   SlotNum   CertChainLength   CertChainFlags   BaseAsymAlgo   BaseHashAlgo\r\n"
                    "%s%s\r\n",
                    gPtrCliPrintHeader, gPtrCliPrintHeader, gPtrCliPrintHeader, gPtrCliPrintHeader );
            for( index = 0; index < ptrOOBInfoCoreDump->SpdmInfo.NumSlotGroups; index++ )
            {
                for( index1 = 0; index1 < ptrOOBInfoCoreDump->SpdmInfo.NumSlots; index1++ )
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                        "  0x%02X           0x%02X          0x%02X          0x%02X       0x%04X            0x%02X           0x%08X     0x%08X\r\n",
                        index, index1,
                        ptrOOBInfoCoreDump->SpdmInfo.CertificateChainConfigs[index][index1].SlotNumGroup,
                        ptrOOBInfoCoreDump->SpdmInfo.CertificateChainConfigs[index][index1].SlotNum,
                        ptrOOBInfoCoreDump->SpdmInfo.CertificateChainConfigs[index][index1].CertChainLength,
                        ptrOOBInfoCoreDump->SpdmInfo.CertificateChainConfigs[index][index1].CertChainFlags,
                        ptrOOBInfoCoreDump->SpdmInfo.CertificateChainConfigs[index][index1].BaseAsymAlgo,
                        ptrOOBInfoCoreDump->SpdmInfo.CertificateChainConfigs[index][index1].BaseHashAlgo );
                }
            }
            /* Print the terminator. SPDM Certifcate chain prints need one extra terminator line */
            fprintf( &(PtrSessionInfo->OutFileHandle), "%s", gPtrCliPrintHeader );
        }

        /* Release heap mem */
        haliFree( ptrOOBInfoCoreDump );
    } while (0);

    /* Print the terminator */
    fprintf( &(PtrSessionInfo->OutFileHandle), "%s\r\n\n", gPtrCliPrintHeader );

    if( ptrErrStr )
    {
        fprintf( &(PtrSessionInfo->OutFileHandle), ptrErrStr );
    }
}


/**
 *
 * @Name:   cliCoreDumpPrintOemSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of an OEM log section of a coredump image.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param PtrSectionHeader - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image
 *                            to the start of the OEM section.
 *
 *****************************************************************************/
void cliCoreDumpPrintOemSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                 PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                 U32 SectionDataOffset )
{
    HALI_COREDUMP_STATUS readStatus;
    U8 buffer[COREDUMP_BUF_LEN];
    PU8 ptrMem;
    U32 dataLen;
    U32 dataOffset;
    U32 numBuffers;
    U32 partialBufSize;
    U32 bytesToCopy;
    U32 bufCount;
    U32 bufLen;
    U32 count;

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\r\n-------------------------\r\n"
             "OEM DETAILS\r\n"
             "-------------------------\r\n\n" );

    /* We read the OEM data in chunks to save memory on the local stack.  Calculate
     * the number of chunks we need
     */
    bufLen = sizeof(buffer);
    dataLen = DWORDS_TO_BYTES(PtrSectionHeader->SectionLength) - sizeof(HALI_COREDUMP_SECTION_HEADER);
    numBuffers = dataLen / bufLen;
    partialBufSize = dataLen % bufLen;
    if( partialBufSize != 0 )
    {
        numBuffers++;
    }

    fprintf(&(PtrSessionInfo->OutFileHandle),
            "\r\n Address  %9s%d%9s%d%9s%d%8s%d\r\n"
            "==================================================",
            " ", 0, " ", 4, " ", 8, " ", 12);

    for( bufCount = 0; bufCount < numBuffers; bufCount++ )
    {
        dataOffset = SectionDataOffset;
        memset(buffer, 0, bufLen);

        if( (bufCount == numBuffers - 1) && (partialBufSize != 0) )
        {
            bytesToCopy = partialBufSize;
        }
        else
        {
            bytesToCopy = bufLen;
        }
        readStatus = oemCoreDumpReadHandler(dataOffset, bytesToCopy, buffer);

        if( readStatus == HALI_COREDUMP_STATUS_SUCCESS )
        {
            ptrMem = buffer;
            for( count = 0; count < BYTES_TO_DWORDS( bytesToCopy ); count++ )
            {
                /* Print Address using the dataOffset value */
                if( count % 4 == 0 )
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle), "\r\n%08X  ", dataOffset );
                }

                /* Display memory contents */
                fprintf( &(PtrSessionInfo->OutFileHandle), "  %08X", *((PU32)ptrMem) );

                /* Move to Next memory location */
                ptrMem     += sizeof(U32);
                dataOffset += sizeof(U32);
            }
        }
        else
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "Problem reading OEM section information\r\n");
        }

        SectionDataOffset += bytesToCopy;
    }
}


/**
 *
 * @Name:   cliCoreDumpPrintBackplaneInfoSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of backplane info section of a coredump image.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param PtrSectionHeader - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 *
 *****************************************************************************/
void cliCoreDumpPrintBackplaneInfoSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                           PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                           U32 SectionDataOffset )
{
    PTR_HALI_COREDUMP_SECTION_BACKPLANE_INFO ptrBackplaneInfoCoreDump;
    CHAR *ptrErrStr = NULL;
    U8 connectorCount;
    U8 index;
    U32 dataSectionLength;
    U8 bpType;
    U8 commType;
    U8 state;
    U8 intrMode;

    /*
     * Retrieve the backplane info from the coredump section
     */
    do
    {
        dataSectionLength = DWORDS_TO_BYTES(PtrSectionHeader->SectionLength) -
                                              sizeof(HALI_COREDUMP_SECTION_HEADER);

        /* Allocate heap mem to store no_backplane info for retrieving backplane state  */
        ptrBackplaneInfoCoreDump = haliMalloc( HALI_MEMORY_ID_IMEM, dataSectionLength );
        if( ptrBackplaneInfoCoreDump == NULL )
        {
            ptrErrStr = "\r\nERROR: There was a problem allocating heap memory to store backplane info core dump\r\n";
            break;
        }

        /* Get the no_backplane info first to check its probe state  */
        if( oemCoreDumpReadHandler( SectionDataOffset, dataSectionLength,
                                    (PU8)ptrBackplaneInfoCoreDump ) != HALI_COREDUMP_STATUS_SUCCESS )
        {
            ptrErrStr = "\r\nERROR: There was a problem reading the backplane info section of core dump\r\n";
            break;
        }

        /* Get BP module overall state */
        state = ptrBackplaneInfoCoreDump->BpStatus.OverallStatus;

        if( state == BPLANE_STATE_CONFIG_READ_FAILED )
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "\r\n"
                     "-------------------------\r\n"
                     "BACKPLANE CONFIG READ FAILED\r\n"
                     "-------------------------\r\n\n" );
        }
        else if( state == BPLANE_STATE_NO_CONFIG )
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "\r\n"
                     "-------------------------\r\n"
                     "NO BACKPLANE CONFIG PRESENT\r\n"
                     "-------------------------\r\n\n" );
        }
        else
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "\r\n"
                     "-------------------------\r\n"
                     "BACKPLANE INFO\r\n"
                     "-------------------------\r\n\n" );

            /* Print backplane overall information */
            fprintf( &(PtrSessionInfo->OutFileHandle), "Backplane Module status : %s\r\n\n",
                     (state == BPLANE_STATE_PROBE_DONE) ? "Probe completed" :
                       (state == BPLANE_STATE_PROBE_IN_PROGRESS) ? "Probe in progress" :
                       (state == BPLANE_STATE_NOT_PROBED) ? "Not probed" :
                       "Probe failed" );

            connectorCount = ptrBackplaneInfoCoreDump->BpStatus.ConnectorCount;

            if( connectorCount == 0 )
            {
                fprintf( &(PtrSessionInfo->OutFileHandle), "No valid connectors were provided in configuration\r\n" );
                break;
            }

            /* Print the header */
            fprintf( &(PtrSessionInfo->OutFileHandle),
                     "%s\r\n"
                     " DS   Connector   BP      Comm      Interrupt      Probe             Connect   PERST\r\n"
                     "Port    Name     Type     Mode         Mode        State     Flags    Width   GPIO Pin\r\n"
                     "%s\r\n",
                     gPtrCliPrintHeader, gPtrCliPrintHeader );

            /* Display properties of each connector */
            for( index = 0; index < connectorCount; index++ )
            {
                bpType   = ptrBackplaneInfoCoreDump->BpConnector[index].BplaneType;
                commType = ptrBackplaneInfoCoreDump->BpConnector[index].CommunicationMode;
                state    = ptrBackplaneInfoCoreDump->BpConnector[index].State;
                intrMode = ptrBackplaneInfoCoreDump->BpConnector[index].InterruptMode;

                if ( (bpType == BPLANE_TYPE_UBM) ||
                     (bpType == BPLANE_TYPE_VPP) ||
                     (bpType == BPLANE_TYPE_DIRECT) ||
                     (bpType == BPLANE_TYPE_SEP) )
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             " %3d    %-5s     %3s     %5s     %10s   %11s  %02Xh      x%-2d     %2d\r\n",
                             ptrBackplaneInfoCoreDump->BpConnector[index].StartLane,
                             ptrBackplaneInfoCoreDump->BpConnector[index].Name,
                             (bpType == BPLANE_TYPE_UBM) ? "UBM" :
                               (bpType == BPLANE_TYPE_VPP) ? "VPP":
                               (bpType == BPLANE_TYPE_DIRECT) ? "DIR":
                               (bpType == BPLANE_TYPE_SEP) ? "SEP": "---",
                             (commType == BPLANE_COMM_MODE_ISTWI) ? "ISTWI" :
                               (commType == BPLANE_COMM_MODE_SGPIO) ? "SGPIO" : "-----",
                             (intrMode == BPLANE_INTERRUPT_MODE_POLL) ? "   POLL   " :
                               (intrMode == BPLANE_INTERRUPT_MODE_CPRSNT) ? "  CPRSNT  ":
                               (intrMode == BPLANE_INTERRUPT_MODE_CHANGE_DETECT) ? "CHG DETECT": "---",
                             (state == BPLANE_STATE_PROBE_DONE) ? " Complete  " :
                               (state == BPLANE_STATE_PROBE_IN_PROGRESS) ? "In-Progress" :
                               (state == BPLANE_STATE_PROBE_FAILED) ? "  Failed   ": "Not Probed ",
                             ptrBackplaneInfoCoreDump->BpConnector[index].Flags,
                             ptrBackplaneInfoCoreDump->BpConnector[index].ConnectorWidth,
                             ptrBackplaneInfoCoreDump->BpConnector[index].PerstGpioPin );
                }
                else
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             " %3d    %-5s     %21s\r\n",
                             ptrBackplaneInfoCoreDump->BpConnector[index].StartLane,
                             ptrBackplaneInfoCoreDump->BpConnector[index].Name,
                             "--< Not Connected >--" );
                }
            }

            /* Print the terminator */
            fprintf( &(PtrSessionInfo->OutFileHandle), "%s\r\n\n", gPtrCliPrintHeader );
        }
    } while (0);

    if( ptrBackplaneInfoCoreDump )
    {
        /* Release heap mem if allocated earlier */
        haliFree( ptrBackplaneInfoCoreDump );
    }

    if( ptrErrStr )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), ptrErrStr);
    }
}


/**
 *
 * @Name:   cliCoreDumpPrintTaskSchedulerSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of task scheduler section of a coredump image.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param PtrSectionHeader - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 *
 *****************************************************************************/
void cliCoreDumpPrintTaskSchedulerSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                           PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                           U32 SectionDataOffset )
{
    U32                                                entryCount;
    U32                                                currSectionOffset;
    U32                                                count;
    HALI_COREDUMP_STATUS                               readStatus;
    HALI_COREDUMP_SECTION_TASK_SCHEDULER_ENTRY         task;
    HALI_COREDUMP_SECTION_TASK_SCHEDULER_ENTRY_COUNT   sectionTaskCount;

    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\r\n-------------------------\r\n"
             "TASK SCHEDULER DETAILS\r\n"
             "-------------------------\r\n\n" );

    currSectionOffset = SectionDataOffset;
    memset((void *)&sectionTaskCount, 0, sizeof(sectionTaskCount));
    readStatus = oemCoreDumpReadHandler(currSectionOffset,
                                        sizeof(sectionTaskCount), (PU8)&sectionTaskCount);
    if( readStatus != HALI_COREDUMP_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Problem reading taskcounts\r\n");
        return;
    }
    currSectionOffset += sizeof(sectionTaskCount);

    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
    fprintf(&(PtrSessionInfo->OutFileHandle), "Registered Event Information\r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
    entryCount = sectionTaskCount.EventCount;
    if( entryCount == 0 )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "There are no event callbacks in the task scheduler.\n\r");
    }
    else
    {
        fprintf( &(PtrSessionInfo->OutFileHandle), "%-10s %-25s\r\n",
                 "Sl. No.", "Function Pointer");
        fprintf( &(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader );

        for( count = 0; count < entryCount; count++ )
        {
            memset((void *)&task, 0, sizeof(HALI_COREDUMP_SECTION_TASK_SCHEDULER_ENTRY));
            readStatus = oemCoreDumpReadHandler(currSectionOffset,
                                                sizeof(HALI_COREDUMP_SECTION_TASK_SCHEDULER_ENTRY),
                                                (PU8)&task);

            if( readStatus == HALI_COREDUMP_STATUS_SUCCESS )
            {
                fprintf( &(PtrSessionInfo->OutFileHandle), "%-10d %-25p\r\n",
                         count, (PU8)task.PtrTaskFunction);
            }
            else
            {
                fprintf( &(PtrSessionInfo->OutFileHandle), "%-10d %-25s\r\n",
                         count, "Failed to read the entry\r\n");
            }
            currSectionOffset += sizeof(HALI_COREDUMP_SECTION_TASK_SCHEDULER_ENTRY);
        }
    }

    fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n%s\r\n", gPtrCliPrintHeader);
    fprintf(&(PtrSessionInfo->OutFileHandle), "Scheduled Task Information\r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
    entryCount = sectionTaskCount.TaskCount;
    if( entryCount == 0 )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "There are no scheduled tasks in the task scheduler.\n\r");
    }
    else
    {
        fprintf( &(PtrSessionInfo->OutFileHandle), "%-10s %-25s\r\n",
                 "Sl. No.", "Function Pointer");
        fprintf( &(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader );

        for( count = 0; count < entryCount; count++ )
        {
            memset((void *)&task, 0, sizeof(HALI_COREDUMP_SECTION_TASK_SCHEDULER_ENTRY));
            readStatus = oemCoreDumpReadHandler(currSectionOffset,
                                                sizeof(HALI_COREDUMP_SECTION_TASK_SCHEDULER_ENTRY),
                                                (PU8)&task);

            if( readStatus == HALI_COREDUMP_STATUS_SUCCESS )
            {
                fprintf( &(PtrSessionInfo->OutFileHandle), "%-10d %-25p\r\n",
                         count, (PU8)task.PtrTaskFunction);
            }
            else
            {
                fprintf( &(PtrSessionInfo->OutFileHandle), "%-10d %-25s\r\n",
                         count, "Failed to read the entry\r\n");
            }
            currSectionOffset += sizeof(HALI_COREDUMP_SECTION_TASK_SCHEDULER_ENTRY);
        }
    }
}


/**
 *
 * @Name:   cliCoreDumpPrintSysDmaSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of sysDMA section of a coredump image.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param PtrSectionHeader - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 *
 *****************************************************************************/
void cliCoreDumpPrintSysDmaSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                    PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                    U32 SectionDataOffset )
{
    U32                                     errorsPerChannel[HALI_PCIE_CORE_SYSDMA_CHAN_MAX] = {0};
    HALI_PCIE_SYSDMA_REG_DUMP               lastSysDmaErrorRegdump[HALI_PCIE_CORE_SYSDMA_CHAN_MAX] = {0};
    HALI_COREDUMP_STATUS                    readStatus;
    HALI_PCIE_SYSDMA_ERROR_SNAPSHOT_ENTRY   sysDMAErrorEntry;
    U32                                     currSectionOffset = SectionDataOffset;
    U32                                     errorsPerChnlIdx = 0;
    U32                                     chnlIdx = 0;


    char dateStr[80];

    fprintf( &(PtrSessionInfo->OutFileHandle),
        "\r\n"
        "-------------------------\r\n"
        "SYSDMA DETAILS\r\n"
        "-------------------------\r\n"
        "[LAST FAILURE]\r\n"
        "%s================================\r\n"
        "CHNL                 Timestamp CalID FWStatus      LocalAddress        PCIAddress   Length Attribute HWRegStatus\r\n"
        "%s================================\r\n",
        gPtrCliPrintHeader, gPtrCliPrintHeader );

    /*
     * Retrieve the SysDMA debug data from the coredump section
     * HALI_COREDUMP_SECTIONTYPE_SYSDMA
     */
    readStatus = oemCoreDumpReadHandler( currSectionOffset,
                                         sizeof(U32)*HALI_PCIE_CORE_SYSDMA_CHAN_MAX,
                                         (PU8)&errorsPerChannel);
    if ( readStatus ==  HALI_COREDUMP_STATUS_SUCCESS )
    {
        currSectionOffset += sizeof(U32)*HALI_PCIE_CORE_SYSDMA_CHAN_MAX;

        for ( chnlIdx = 0 ; chnlIdx < HALI_PCIE_CORE_SYSDMA_CHAN_MAX ; chnlIdx++ )
        {
            for ( errorsPerChnlIdx = 0 ; errorsPerChnlIdx < errorsPerChannel[chnlIdx] ; errorsPerChnlIdx++ )
            {
                memset((void *)&sysDMAErrorEntry, 0, sizeof(HALI_PCIE_SYSDMA_ERROR_SNAPSHOT_ENTRY));

                readStatus = oemCoreDumpReadHandler( currSectionOffset,
                                                     sizeof(HALI_PCIE_SYSDMA_ERROR_SNAPSHOT_ENTRY),
                                                     (PU8)&sysDMAErrorEntry);
                if ( readStatus ==  HALI_COREDUMP_STATUS_SUCCESS )
                {
                    haliHealthCreateTimeStampString( sysDMAErrorEntry.Timestamp, dateStr );

                    fprintf( &(PtrSessionInfo->OutFileHandle),
                            "  %2X %25s    %2X %8X %8X_%08X %8X_%08X %8X  %8X    %8X\r\n", /* Taken 25 characters for timestamp as entries like Apr 10 2023 10:58:48.530 take 25 characters */
                            chnlIdx,
                            dateStr,
                            sysDMAErrorEntry.CallerID,
                            sysDMAErrorEntry.Status,
                            sysDMAErrorEntry.RegDump.SysDmaLocalAddr.Field.High,
                            sysDMAErrorEntry.RegDump.SysDmaLocalAddr.Field.Low,
                            sysDMAErrorEntry.RegDump.SysDmaPCIAddr.Field.High,
                            sysDMAErrorEntry.RegDump.SysDmaPCIAddr.Field.Low,
                            sysDMAErrorEntry.RegDump.SysDmaLength,
                            sysDMAErrorEntry.RegDump.SysDmaAttributes,
                            sysDMAErrorEntry.RegDump.SysDmaStatus );
                }
                else
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                        "ERROR: Unable to read sysDMA errors entry section information (Offset %d, error =0x%x)\r\n", currSectionOffset, readStatus );
                    /*
                     * Even if, we could not read one entry, we should still try
                     * to read other entries, so we continue even on error
                     */
                }
                currSectionOffset += sizeof(HALI_PCIE_SYSDMA_ERROR_SNAPSHOT_ENTRY);
            }
            /* If we printed a errors for a channel - mark it with a separator line */
            if ( errorsPerChannel[chnlIdx] != 0 )
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),"----------------------------------------------------------------------------------------------------------------\r\n");
            }
        }
    }
    else
    {
        fprintf( &(PtrSessionInfo->OutFileHandle),
            "ERROR: Unable to read sysDMA errors per channel section information (Offset %d, error =0x%x)\r\n", currSectionOffset, readStatus );
        /* Increment the current offset as we already printed the offset
         * and we have to proceed to next section - even if there was failure
         * reading the earlier section */
        currSectionOffset += sizeof(U32)*HALI_PCIE_CORE_SYSDMA_CHAN_MAX;
    }

    /* Now let's print the latest hardware register dumps */
    fprintf( &(PtrSessionInfo->OutFileHandle),"\r\n[LATEST REGDUMP]\r\n");
    readStatus = oemCoreDumpReadHandler( currSectionOffset,
                                         sizeof(HALI_PCIE_SYSDMA_REG_DUMP)*HALI_PCIE_CORE_SYSDMA_CHAN_MAX,
                                         (PU8)&lastSysDmaErrorRegdump);

    if ( readStatus ==  HALI_COREDUMP_STATUS_SUCCESS )
    {
        for ( chnlIdx = 0 ; chnlIdx < HALI_PCIE_CORE_SYSDMA_CHAN_MAX; chnlIdx++ )
        {
             fprintf( &(PtrSessionInfo->OutFileHandle),"CHNL%d:  %8X_%08X %8X_%08X %8X %8X %8X\r\n",
                      chnlIdx,
                      lastSysDmaErrorRegdump[chnlIdx].SysDmaLocalAddr.Field.High,
                      lastSysDmaErrorRegdump[chnlIdx].SysDmaLocalAddr.Field.Low,
                      lastSysDmaErrorRegdump[chnlIdx].SysDmaPCIAddr.Field.High,
                      lastSysDmaErrorRegdump[chnlIdx].SysDmaPCIAddr.Field.Low,
                      lastSysDmaErrorRegdump[chnlIdx].SysDmaLength,
                      lastSysDmaErrorRegdump[chnlIdx].SysDmaAttributes,
                      lastSysDmaErrorRegdump[chnlIdx].SysDmaStatus );
        }
    }
    else
    {
        fprintf( &(PtrSessionInfo->OutFileHandle),
            "ERROR: Unable to read sysDMA Regdump section information (Offset %d, error =0x%x)\r\n", currSectionOffset, readStatus );
    }
}


/**
 *
 * @Name:   cliCoreDumpPrintMptSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of MPT section of a coredump image.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param PtrSectionHeader - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 *
 *****************************************************************************/
void cliCoreDumpPrintMptSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                 PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                 U32 SectionDataOffset )
{
    U8                                          iocNum;
    FMU_MID                                     lmidIdx;
    U32                                         regIdx;
    HALI_COREDUMP_STATUS                        readStatus;
    MPT_CMD_TRACK_ENTRY                         mptCmdEntry;
    U32                                         mptDebugReg;
    U32                                         numU32RegsCoredump = 0;
    U32                                         activeIocBitMask = 0;
    U32                                         totalActiveMptCmdEntries = 0;
    U32                                         currSectionOffset = SectionDataOffset;

    fprintf( &(PtrSessionInfo->OutFileHandle),
        "\r\n"
        "-------------------------\r\n"
        "MPT DETAILS\r\n"
        "-------------------------\r\n"
        "[OUTSTANDING MPI COMMANDS]\r\n"
        "=====================================\r\n"
        "IOC Lmid Smid Function State      Cdb\r\n"
        "=====================================\r\n");

    /*
     * Retrieve the MPT debug data from the coredump section
     * HALI_COREDUMP_SECTIONTYPE_MPT
     */
    readStatus = oemCoreDumpReadHandler( currSectionOffset,
                                         sizeof(U32),
                                         (PU8)&activeIocBitMask);
    if( readStatus ==  HALI_COREDUMP_STATUS_SUCCESS )
    {
        currSectionOffset += sizeof(U32);

        readStatus = oemCoreDumpReadHandler( currSectionOffset,
                                             sizeof(U32),
                                             (PU8)&totalActiveMptCmdEntries);
        if( readStatus ==  HALI_COREDUMP_STATUS_SUCCESS )
        {
            currSectionOffset += sizeof(U32);

            for( lmidIdx = 0; lmidIdx < totalActiveMptCmdEntries; lmidIdx++ )
            {
                readStatus = oemCoreDumpReadHandler( currSectionOffset,
                                                    sizeof(MPT_CMD_TRACK_ENTRY),
                                                    (PU8)&mptCmdEntry);
                if( readStatus ==  HALI_COREDUMP_STATUS_SUCCESS )
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                            " %02X %04X %04X       %02X    %02X %08X\r\n",
                            mptCmdEntry.IocNum,
                            mptCmdEntry.Lmid,
                            mptCmdEntry.Smid,
                            mptCmdEntry.Function,
                            mptCmdEntry.State,
                            mptCmdEntry.Cdb );
                }
                else
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                        "ERROR: Unable to read MPT command entry section information (Offset %d, error =0x%x)\r\n", currSectionOffset, readStatus );
                    /*
                    * Even if, we could not read one entry, we should still try
                    * to read other entries, so we continue even on error
                    */
                }
                currSectionOffset += sizeof(MPT_CMD_TRACK_ENTRY);
            }

            readStatus = oemCoreDumpReadHandler( currSectionOffset,
                                                 sizeof(U32),
                                                 (PU8)&numU32RegsCoredump);
            if( readStatus ==  HALI_COREDUMP_STATUS_SUCCESS )
            {
                currSectionOffset += sizeof(U32);

                fprintf( &(PtrSessionInfo->OutFileHandle),
                    "\r\n"
                    "[MPI FMU Registers]\r\n"
                    "======================================================================================================\r\n"
                    "IOC    SysDB HostDiag  HostInt  HostInt  Reply    Reply    Post      DBStat  DBTaken    Cons     Prod\r\n"
                    "                       Stat     Mask     FreeIdx  PostIdx  FifoIdx                      Index    Index");

                /* Let's print the "Unknown" column if we we have more data in coredump
                * than we have the number of columns.
                */
                if( numU32RegsCoredump > ( sizeof(HALI_COREDUMP_MPT_DEBUG_REG_DETAILS) /sizeof(U32) ) )
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle)," <Unknown Regs...>");
                }
                fprintf( &(PtrSessionInfo->OutFileHandle),
                    "\r\n======================================================================================================\r\n");

                for( iocNum = 0; iocNum < HALI_MAX_IOC; iocNum++ )
                {
                    /* Check if IOC is active*/
                    if( activeIocBitMask & (1 << iocNum) )
                    {
                        fprintf( &(PtrSessionInfo->OutFileHandle), " %02X ", iocNum );

                        for( regIdx = 0; regIdx < numU32RegsCoredump; regIdx++ )
                        {
                            readStatus = oemCoreDumpReadHandler( currSectionOffset,
                                                                 sizeof( U32 ),
                                                                 (PU8)&mptDebugReg);
                            if( readStatus ==  HALI_COREDUMP_STATUS_SUCCESS )
                            {
                                fprintf( &(PtrSessionInfo->OutFileHandle),"%08X ", mptDebugReg);
                            }
                            else
                            {
                                fprintf( &(PtrSessionInfo->OutFileHandle),
                                    "ERROR: Unable to read MPT registers section information (Offset %d, error =0x%x)\r\n", currSectionOffset, readStatus );
                                /*
                                * Even if, we could not read one entry, we should still try
                                * to read other entries, so we continue even on error
                                */
                            }
                            currSectionOffset += sizeof( U32 );
                        }
                        fprintf( &(PtrSessionInfo->OutFileHandle),"\r\n");
                    }
                }
            }
            else
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                    "ERROR: Unable to read total number of MPT debug registers (Offset %d, error =0x%x)\r\n", currSectionOffset, readStatus );
            }
        }
        else
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                "ERROR: Unable to read total active mid information (Offset %d, error =0x%x)\r\n", currSectionOffset, readStatus );
        }
    }
    else
    {
        fprintf( &(PtrSessionInfo->OutFileHandle),
            "ERROR: Unable to read active IOC information (Offset %d, error =0x%x)\r\n", currSectionOffset, readStatus );
    }
}


/**
 *
 * @Name:   cliCoreDumpPrintTlpFifoSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of TLP FIFO section of coredump image
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param PtrSectionHeader - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 *
 *****************************************************************************/
void cliCoreDumpPrintTlpFifoSection( PTR_CLI_SESSION_INFO PtrSessionInfo,
                                     PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                     U32 SectionDataOffset )
{
    HALI_COREDUMP_TLP_FIFO_DETAILS  tlpFifoDetails;
    HALI_COREDUMP_STATUS            readStatus;
    U32                             currSectionOffset = SectionDataOffset;
    U32                             numBuffers;
    U32                             partialBufSize;
    U32                             bufCount;
    PU8                             ptrBuffer;
    U32                             bytesToCopy;
    U32                             count;
    PU8                             ptrMem;
    U32                             fifoEntryCount = 0;

    fprintf( &(PtrSessionInfo->OutFileHandle),
        "\r\n"
        "-------------------------\r\n"
        "TLP FIFO DETAILS\r\n"
        "-------------------------\r\n");

    /*
     * Retrieve the TLP FIFO metadata from the coredump section
     * HALI_COREDUMP_SECTIONTYPE_TLP_FIFO
     */
    readStatus = oemCoreDumpReadHandler( currSectionOffset,
                                         sizeof(HALI_COREDUMP_TLP_FIFO_DETAILS),
                                         (PU8)&tlpFifoDetails);
    if ( readStatus ==  HALI_COREDUMP_STATUS_SUCCESS )
    {
        currSectionOffset += sizeof(HALI_COREDUMP_TLP_FIFO_DETAILS);

        fprintf( &(PtrSessionInfo->OutFileHandle),
                "Tlp FIFO head: 0x%x\r\n", tlpFifoDetails.TlpEntryHead);
        fprintf( &(PtrSessionInfo->OutFileHandle),
                "Tlp FIFO tail: 0x%x\r\n", tlpFifoDetails.TlpEntryTail);
        fprintf( &(PtrSessionInfo->OutFileHandle),
                "Max TLP entries in TLP FIFO: 0x%x\r\n", tlpFifoDetails.MaxTlpFifoEntryCount);
        fprintf( &(PtrSessionInfo->OutFileHandle),
                "Total Processed Tlp Count: 0x%llu\r\n", tlpFifoDetails.TlpCount);
        fprintf( &(PtrSessionInfo->OutFileHandle),
                "\r\nDisplay Format\r\n"
                "First entry: Already processed entry\r\n"
                "Last entry: Empty entry\r\n"
                "Other entries: Yet to be processed entries\r\n");

        ptrBuffer = haliMalloc(HALI_MEMORY_ID_IMEM, COREDUMP_BUF_LEN);
        if( ptrBuffer == NULL )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "Buffer allocation to read coredump failed: TLP FIFO dump aborted\r\n");
            return;
        }

        fprintf( &(PtrSessionInfo->OutFileHandle),
                "\r\n"
                "Count        0        4        8       C        10       14       18       1C\r\n"
                "%s\r\n",
                gPtrCliPrintHeader );

        numBuffers = tlpFifoDetails.TlpBuffSize / COREDUMP_BUF_LEN;
        partialBufSize = tlpFifoDetails.TlpBuffSize % COREDUMP_BUF_LEN;
        if( partialBufSize != 0 )
        {
            numBuffers++;
        }

        for( bufCount = 0; bufCount < numBuffers; bufCount++ )
        {
            memset(ptrBuffer, 0, COREDUMP_BUF_LEN);
            if(( bufCount == numBuffers - 1 ) && ( partialBufSize != 0 ))
            {
                bytesToCopy = partialBufSize;
            }
            else
            {
                bytesToCopy = COREDUMP_BUF_LEN;
            }

            readStatus = oemCoreDumpReadHandler(
                            currSectionOffset,
                            bytesToCopy,
                            ptrBuffer );
            if( readStatus == HALI_COREDUMP_STATUS_SUCCESS )
            {
                ptrMem = ptrBuffer;
                for( count = 0; count < BYTES_TO_DWORDS( bytesToCopy ); count++ )
                {
                    /* Display TLP FIFO entry index */
                    if( (count % HALI_COREDUMP_TLP_FIFO_ENTRY_SIZE_IN_DWORDS) == 0 )
                    {
                        fprintf( &(PtrSessionInfo->OutFileHandle), "%s%05X",
                                 (count == 0) ? "" : "\r\n", fifoEntryCount );
                        fifoEntryCount++;
                    }

                    /* Display memory contents */
                    fprintf( &(PtrSessionInfo->OutFileHandle), " %08X", *((PU32)ptrMem) );

                    /* Move to next memory location */
                    ptrMem += sizeof(U32);
                }
                fprintf( &(PtrSessionInfo->OutFileHandle), "\r\n" );
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "Error reading contents of TLP FIFO entries. Offset = 0x%x, error = 0x%x\r\n", currSectionOffset, readStatus);
                /* Continue reading another chunk in case of error
                 * Adjust fifoEntryCount so that it points to data in next chunk of buffer
                 */
                fifoEntryCount += bytesToCopy / HALI_COREDUMP_TLP_FIFO_ENTRY_SIZE_IN_BYTES;
            }
            currSectionOffset += bytesToCopy;
        }
    }
    else
    {
        fprintf( &(PtrSessionInfo->OutFileHandle),
            "Error:Unable to retrieve the TLP FIFO metadata(Offset 0x%x, error =0x%x)\r\n", currSectionOffset, readStatus );
    }
}


/*****************************************************************************
 *
 * @Name:   cliCoreDumpPrintFailureEntrySection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of failure entries section of a coredump image.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param PtrSectionHeader - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 * @param SwitchOpMode      - Switch operating mode when coredump was generated
 *
 *****************************************************************************/
void cliCoreDumpPrintFailureEntrySection(PTR_CLI_SESSION_INFO PtrSessionInfo,
                                         PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                         U32 SectionDataOffset)
{
    CHAR *ptrErrStr = NULL;
    char  dateStr[80];
    U16   totalEntryCount = 0;
    U32   offset = SectionDataOffset;
    U64   dumpTime;
    HALI_COREDUMP_SECTION_HOT_PLUG_FAILURE_ENTRY failureEntry;

    fprintf(&(PtrSessionInfo->OutFileHandle),
            "Debug Register Usage\r\n"
            "%s\r\n"
            "Location  Value0(U32)          Value1(U32)               Value2(U32)\r\n"
            "%s\r\n"
            "0,1,2,3,7 MsiSendStatus[7:0]   ----------------------    ---------------\r\n"
            "          2,5,7                Synth DSP Slot Control    X              \r\n"
            "          3                    Synth DSP Slot Control    Synth DSP Flags\r\n"
            "          4                    Synth DSP PCIe Cap        X              \r\n"
            "          8                    Synth DSP MSI ADDRS       Synth DSP MSI LOW ADDR\r\n"
            "          B                    Synth DSP DPC Cap         X              \r\n"
            "          C                    Synth DSP Slot Control    X              \r\n"
            "4         Peer BDF[24:0]       X                         X              \r\n"
            "5         X                    X                         X              \r\n"
            "6         Child BDF[24:0]      X                         X              \r\n",
            gPtrCliPrintHeader, gPtrCliPrintHeader);

    fprintf(&(PtrSessionInfo->OutFileHandle),
            "%s\r\n"
            "                 Timestamp Category Location LengthInDw  DevBDF  ParBDF    Value0    Value1    Value2\r\n"
            "%s\r\n",
            gPtrCliPrintHeader, gPtrCliPrintHeader);

    do
    {
        /* Get the total failure entry count */
        if( oemCoreDumpReadHandler(
                offset,
                sizeof(U16),
                (PU8)&totalEntryCount ) != HALI_COREDUMP_STATUS_SUCCESS )
        {
            ptrErrStr = "\r\nERROR: Unable to read total failure entry count\r\n";
            break;
        }

        if (totalEntryCount == 0)
        {
            ptrErrStr = "\r\nERROR: Total failure entry count is 0\r\n";
            break;
        }

        offset += sizeof(U32);

        while (totalEntryCount)
        {
            memset(&failureEntry, 0x0, sizeof(HALI_COREDUMP_SECTION_HOT_PLUG_FAILURE_ENTRY));

            // Read failure entry header
            if ( oemCoreDumpReadHandler(
                     offset,
                     sizeof(HALI_COREDUMP_SECTION_FAILURE_ENTRY_HEADER),
                     (PU8)&failureEntry.Hdr ) != HALI_COREDUMP_STATUS_SUCCESS )
            {
                ptrErrStr = "\r\nERROR: There was a problem reading the failure entry header\r\n";
                break;
            }

            if ( failureEntry.Hdr.FailureCategory == HALI_COREDUMP_FAILURE_CATEGORY_HP_SM )
            {
                if ( oemCoreDumpReadHandler(
                         offset + sizeof(HALI_COREDUMP_SECTION_FAILURE_ENTRY_HEADER),
                         failureEntry.Hdr.EntryLengthInDw * sizeof(U32), // Read length based on header EntryLengthInDw
                         (PU8)&failureEntry.DevBus ) != HALI_COREDUMP_STATUS_SUCCESS )
                {
                    ptrErrStr = "\r\nERROR: There was a problem reading the failure entry payload\r\n";
                    break;
                }

                dumpTime.Field.High = failureEntry.Hdr.TimestampHigh;
                dumpTime.Field.Low = failureEntry.Hdr.TimestampLow;
                haliHealthCreateTimeStampString( dumpTime, dateStr );

                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "%25s        %02X       %02X         %02X  %06X  %06X  %08X  %08X  %08X\r\n",
                        dateStr,
                        failureEntry.Hdr.FailureCategory,
                        failureEntry.Hdr.Location,
                        failureEntry.Hdr.EntryLengthInDw,
                        ((failureEntry.DevBus << 16) | (failureEntry.DevSlot << 8) | failureEntry.DevFunc),
                        ((failureEntry.DevParentBus << 16) | (failureEntry.DevParentSlot << 8) | failureEntry.DevParentFunc),
                        failureEntry.Value0,
                        failureEntry.Value1,
                        failureEntry.Value2 );

                // Calculate offset of the next entry
                offset += (sizeof(HALI_COREDUMP_SECTION_FAILURE_ENTRY_HEADER) + (sizeof(U32) * failureEntry.Hdr.EntryLengthInDw));
            }

            totalEntryCount -= 1;
        }
    } while (0);

    if (ptrErrStr)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), ptrErrStr);
    }
}


/*****************************************************************************
 *
 * @Name:   cliCoreDumpPrintHistoryBufferSection()
 *
 * @Description: A helper function for cliCoreDump which outputs the contents
 *               of history buffer section of a coredump image.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 * @param PtrSectionHeader - Pointer to the section header
 * @param SectionDataOffset - The offset in the coredump image to the data portion
 *                            of the current section (i.e. the current image offset).
 * @param SwitchOpMode      - Switch operating mode when coredump was generated
 *
 *****************************************************************************/
void cliCoreDumpPrintHistoryBufferSection(PTR_CLI_SESSION_INFO PtrSessionInfo,
                                         PTR_HALI_COREDUMP_SECTION_HEADER PtrSectionHeader,
                                         U32 SectionDataOffset)
{
    CHAR *ptrErrStr = NULL;
    U16  totalEntryCount = 0, count = 0;
    U64  timestamp;
    U32  offset = SectionDataOffset;
    U8   *memoryPtr = NULL;
    U8   *memoryPtrOrig = NULL;
    U8   *payloadPtr = NULL;
    U8   newline = 0;
    CHAR dateStr[80];
    HALI_HISTORY_BUFFER_INFO eventBufferInfo;

    do
    {
        /* Get the total event entry count */
        if( oemCoreDumpReadHandler(
                offset,
                sizeof(HALI_HISTORY_BUFFER_INFO),
                (PU8)&eventBufferInfo ) != HALI_COREDUMP_STATUS_SUCCESS )
        {
            ptrErrStr = "\r\nERROR: Unable to read event buffer info\r\n";
            break;
        }

        offset += sizeof(HALI_HISTORY_BUFFER_INFO);

        /* Get the total failure entry count */
        if( oemCoreDumpReadHandler(
                offset,
                sizeof(U16),
                (PU8)&totalEntryCount ) != HALI_COREDUMP_STATUS_SUCCESS )
        {
            ptrErrStr = "\r\nERROR: Unable to read event buffer total entry count\r\n";
            break;
        }

        // Forwared the U16 for totalEntryCount entry and another U16 for reserved entry
        offset += sizeof(U32);

        /* Print event buffer overall information */
        fprintf( &(PtrSessionInfo->OutFileHandle),
                 "\r\n"
                 "-------------------------\r\n"
                 "EVENT BUFFER INFO\r\n"
                 "-------------------------\r\n\n" );

        fprintf( &(PtrSessionInfo->OutFileHandle), "Total Buffer size    : %d Bytes\r\n", eventBufferInfo.TotalBufferSize);
        fprintf( &(PtrSessionInfo->OutFileHandle), "Total Entries        : %d\r\n", eventBufferInfo.Count);
        fprintf( &(PtrSessionInfo->OutFileHandle), "Entries in coredump  : %d\r\n", totalEntryCount);
        fprintf( &(PtrSessionInfo->OutFileHandle), "Rollover count       : %d\r\n", eventBufferInfo.BufferOverwriteCount);
        fprintf( &(PtrSessionInfo->OutFileHandle), "Flags                : RollOver%s\r\n\n",
                  (eventBufferInfo.Flags & HAL_HISTORY_BUFFER_OVERWRITE_EN) ? "+" :"-");

        if(totalEntryCount)
        {
            memoryPtrOrig = memoryPtr =  haliMalloc( HALI_MEMORY_ID_IMEM, HAL_HISTORY_BUFFER_COREDUMP_SIZE );

            if (memoryPtrOrig)
            {
                if (oemCoreDumpReadHandler(
                        offset,
                        HAL_HISTORY_BUFFER_COREDUMP_SIZE,
                        (PU8)memoryPtr ) != HALI_COREDUMP_STATUS_SUCCESS )
                {
                    ptrErrStr = "\r\nERROR: Unable to read the events\r\n";
                    haliFree(memoryPtr);
                    break;
                }

                fprintf( &(PtrSessionInfo->OutFileHandle),
                    "\r\n"
                    "==============================================================================================================\r\n"
                    "      Date and Time           Category     Sub      Port    Payload                   Payload\r\n"
                    "                                         Category          Length(DW)\r\n"
                    "==============================================================================================================\r\n");

                 while(totalEntryCount)
                 {
                    count = 0;
                    timestamp.Field.High = ((HALI_HISTORY_BUFFER_ENTRY_HEADER *)memoryPtr)->TimestampHigh;
                    timestamp.Field.Low = ((HALI_HISTORY_BUFFER_ENTRY_HEADER *)memoryPtr)->TimestampLow;

                    haliHealthCreateTimeStampString( timestamp, dateStr );

                    fprintf(&(PtrSessionInfo->OutFileHandle),
                     "%25s      %04Xh      %04Xh      %03d      %03d      ",
                         dateStr,
                         ((HALI_HISTORY_BUFFER_ENTRY_HEADER *)memoryPtr)->Category,
                         ((HALI_HISTORY_BUFFER_ENTRY_HEADER *)memoryPtr)->SubCategory,
                         ((HALI_HISTORY_BUFFER_ENTRY_HEADER *)memoryPtr)->Port,
                         ((HALI_HISTORY_BUFFER_ENTRY_HEADER *)memoryPtr)->PayloadLengthInDw);

                    payloadPtr = memoryPtr + sizeof(HALI_HISTORY_BUFFER_ENTRY_HEADER);

                    // Reset the newline value, for the entries with no payload
                    newline = 0;

                    while (count < ((HALI_HISTORY_BUFFER_ENTRY_HEADER *)memoryPtr)->PayloadLengthInDw)
                    {
                        newline = 0;
                        if ((count != 0) &&  (count % HAL_HISTORY_BUFFER_PAYLOAD_DW_PER_LINE == 0))
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                "                                                                       ");
                        }

                        fprintf(&(PtrSessionInfo->OutFileHandle),"  %08X",(U32)(*((PU32*)payloadPtr)));
                        payloadPtr += sizeof(U32);

                        if  (count % HAL_HISTORY_BUFFER_PAYLOAD_DW_PER_LINE == (HAL_HISTORY_BUFFER_PAYLOAD_DW_PER_LINE - 1))
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),"\r\n");
                            newline = 1;
                        }
                        count++;
                    }

                    if (newline == 0)
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),"\r\n");
                    }

                    memoryPtr += HAL_GET_HISTORY_BUFFER_ENTRY_SIZE(memoryPtr);
                    totalEntryCount--;
                }

                haliFree(memoryPtrOrig);
            }
            else
            {
                ptrErrStr = "\r\n Error: Unable to allocate memory\r\n";
                break;
            }
       }
       else
       {
            ptrErrStr = "\r\n Event buffer is empty\r\n";
            break;
       }

    } while (0);

    if (ptrErrStr)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), ptrErrStr);
    }
}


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
CLI_STATUS cliCoreDump( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    HALI_COREDUMP_IMAGE_HEADER imageHeader;
    HALI_COREDUMP_SECTION_HEADER sectionHeader;
    HALI_COREDUMP_STATUS cdStatus;
    BOOL generateDump = FALSE;
    U64 dumpTime;
    char dateStr[80];
    U32 imageOffset;
    const char *sourceStr;
    U8 checksum;
    U8 switchMode;
    HALI_OS_STATUS mutexStatus;

    /* Parse command arguments */
    if( PtrSessionInfo->TokenInCmdRcd > 2 )
    {
        cliStatus = CLI_STATUS_INVALID_SYNTAX;
    }
    /* Check for optional argument to generate a coredump */
    else if( PtrSessionInfo->TokenInCmdRcd > 1 )
    {
        if( !strncmp( (const char *)PtrSessionInfo->PtrCmdParams[1],
                      sPtrCoreDumpCmdGenerate, CLI_MAX_TOKEN_LENGTH ) )
        {
            generateDump = TRUE;
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_SYNTAX;
        }
    }

    if( cliStatus == CLI_STATUS_SUCCESS )
    {
        imageOffset = 0;
        /* Use mutex only if the coredump generation is triggered through CLI.
         * In other failure/critical scenarios, the coredump is generated without
         * waiting on any mutex
         */
        mutexStatus = haliGetCoreDumpMutex();
        if ( mutexStatus == HALI_OS_SUCCESS )
        {
            if( generateDump )
            {
                UL64 startTime;
                HALI_COREDUMP_STATUS dumpStatus;

                /* Store start time */
                startTime = haliOsGetTimeStamp().Value;

                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "Generate new coredump.... ");
                dumpStatus = haliCoreDumpGenerate( HALI_COREDUMP_SOURCE_CLI, NULL );
                if( dumpStatus == HALI_COREDUMP_STATUS_SUCCESS )
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                            "OK (Total time: %dms)\r\n",
                            (U32)TIME_TICKS_TO_MS( haliOsGetTimeStamp().Value - startTime ) );
                }
                else if( dumpStatus == HALI_COREDUMP_STATUS_STORAGE_NOT_FOUND )
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "ERROR: No storage available to store the image\r\n"
                            "\n"
                            "\tThe coredump mechanism uses the COREDUMP region of flash.  If the\r\n"
                            "\t'flashtblinfo' command does not show a COREDUMP region then the\r\n"
                            "\tbootloader image may need to be updated to support coredump\r\n\n");
                }
                else
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "ERROR: Unable to create (status=%d)\r\n", dumpStatus);
                }
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\nGeneration of coredumps during fatal firmware events is currently %s\r\n\n",
                        haliCoreDumpIsEnabled() ? "ENABLED" : "DISABLED");

                /* Check for any existing dumps */
                cdStatus = oemCoreDumpReadHandler(imageOffset, sizeof(HALI_COREDUMP_IMAGE_HEADER),
                                                (PU8)&imageHeader);
                fprintf(&(PtrSessionInfo->OutFileHandle), "Check for valid coredump image...");

                if( (cdStatus == HALI_COREDUMP_STATUS_SUCCESS) &&
                    (imageHeader.Signature == HALI_COREDUMP_IMAGE_SIGNATURE) )
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle), "SUCCESS\r\n\n");

                    switch( imageHeader.Source )
                    {
                        case HALI_COREDUMP_SOURCE_WATCHDOG:
                            sourceStr = "Watchdog";
                            break;

                        case HALI_COREDUMP_SOURCE_EXCEPTION_HDLR:
                            sourceStr = "ARM Exception Handler";
                            break;

                        case HALI_COREDUMP_SOURCE_FWFAULT:
                            sourceStr = "Firmware Fault";
                            break;

                        case HALI_COREDUMP_SOURCE_CLI:
                            sourceStr = "CLI Command";
                            break;

                        default:
                            sourceStr = "Unknown Source";
                            break;
                    }
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "CoreDump Source   : %s\r\n", sourceStr);

                    dumpTime.Field.High = imageHeader.SystemClockHigh;
                    dumpTime.Field.Low = imageHeader.SystemClockLow;

                    haliHealthCreateTimeStampString( dumpTime, dateStr );
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "CoreDump TimeStamp: <%s>\r\n", dateStr);

                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "Coredump Version  : %02Xh\r\n", imageHeader.HeaderVersion);

                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "Coredump Length   : %02d DW (%d bytes)\r\n",
                            imageHeader.ImageLength, DWORDS_TO_BYTES(imageHeader.ImageLength));

                    /* Indicate whether the write complete flag is set.  For this flag
                    * 0==TRUE and 1==FALSE
                    */
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "Write Complete    : %s\r\n",
                            imageHeader.Flags.Bits.WriteFinished == 0 ? "TRUE" : "FALSE");

                    if( imageHeader.Flags.Bits.WriteFinished == 1 )
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                                "\nWARNING!!! - It appears that coredump creation was interrupted\r\n"
                                "Not all data may be available\r\n");
                    }

                    /* switchMode is stored in the 'Firmware revision data' section and passed on to
                    * other sections. To make sure it contains a valid value, even if FW was not able
                    * to populate it from 'Firmware revision data' section, initialize it with BSW */
                    switchMode = PMG_SW_MODE_BASE;

                    imageOffset += DWORDS_TO_BYTES(imageHeader.HeaderSize);

                    /* Walk the image reading section headers and calling helper
                    * functions to decode the section data and display it
                    */
                    while( imageOffset < DWORDS_TO_BYTES(imageHeader.ImageLength) )
                    {
                        cdStatus = oemCoreDumpReadHandler(imageOffset, sizeof(HALI_COREDUMP_SECTION_HEADER),
                                    (PU8)&sectionHeader);
                        if ( cdStatus != HALI_COREDUMP_STATUS_SUCCESS )
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "\r\nERROR: Coredump read failure (status = 0x%x, offset=0x%x)\r\n",
                                    cdStatus, imageOffset);
                            cliStatus = CLI_STATUS_FAILED;
                            break;
                        }

                        /* Perform a checksum check on the section */
                        checksum = haliCoreDumpCalculateSectionChecksum( imageOffset );
                        if( checksum == 0 )
                        {
                            imageOffset += sizeof(HALI_COREDUMP_SECTION_HEADER);

                            switch ( sectionHeader.SectionType )
                            {
                                case HALI_COREDUMP_SECTIONTYPE_REVISION:
                                {
                                    cliCoreDumpPrintFwRevSection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset,
                                                    &switchMode );
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_HW_REGS:
                                {
                                    cliCoreDumpPrintHwRegSection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset );
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_EXECUTION_CONTEXT:
                                {
                                    cliCoreDumpPrintExecContextSection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset );
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_THREADS:
                                {
                                    cliCoreDumpPrintThreadSection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset );
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_MEMORY:
                                {
                                    cliCoreDumpPrintMemorySection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset );
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_ISR_PROFILING:
                                {
                                    cliCoreDumpPrintIsrProfilingSection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset );
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_TRACELOG:
                                {
                                    cliCoreDumpPrintTraceLogSection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset );
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_PCIE_PORT_PROP:
                                {
                                    cliCoreDumpPrintPciePortPropSection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset,
                                                    switchMode );
                                    break;

                                }

                                case HALI_COREDUMP_SECTIONTYPE_ERR_COUNTERS:
                                {
                                    cliCoreDumpPrintErrCntrSection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset,
                                                    switchMode );
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_SERDES_INFO:
                                {
                                    cliCoreDumpPrintSerdesInfoSection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset,
                                                    switchMode );
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_PCIE_DEBUG_REG:
                                {
                                    cliCoreDumpPrintPcieDebugRegSection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset,
                                                    switchMode );
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_TRAPS_REG:
                                {
                                    cliCoreDumpPrintTrapsSection(PtrSessionInfo,
                                                                (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                                imageOffset,
                                                                switchMode );
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_DLUT_REG:
                                {
                                    cliCoreDumpPrintDlutRegSection(PtrSessionInfo,
                                                                (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                                imageOffset,
                                                                switchMode);
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_EP_PORT_PROP:
                                {
                                    cliCoreDumpPrintEndPointPropSection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset,
                                                    switchMode );
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_BACKPLANE_INFO:
                                {
                                    cliCoreDumpPrintBackplaneInfoSection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset );
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_THREAD_STACK:
                                {
                                    cliCoreDumpPrintThreadStackSection(PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset);
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_OOB_INFO:
                                {
                                    cliCoreDumpPrintOOBInfoSection(PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset);
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_TASKSCHEDULER_INFO:
                                {
                                    cliCoreDumpPrintTaskSchedulerSection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset );
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_OEM:
                                {
                                    cliCoreDumpPrintOemSection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset );
                                    break;
                                }
                                case HALI_COREDUMP_SECTIONTYPE_SYSDMA:
                                {
                                    cliCoreDumpPrintSysDmaSection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset );
                                    break;
                                }
                                case HALI_COREDUMP_SECTIONTYPE_MPT:
                                {
                                    cliCoreDumpPrintMptSection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset );
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_TLP_FIFO:
                                {
                                    cliCoreDumpPrintTlpFifoSection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset);
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_FAILURE_ENTRIES:
                                {
                                    cliCoreDumpPrintFailureEntrySection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset);
                                    break;
                                }

                                case HALI_COREDUMP_SECTIONTYPE_HISTORY_BUFFER:
                                {
                                    cliCoreDumpPrintHistoryBufferSection( PtrSessionInfo,
                                                    (PTR_HALI_COREDUMP_SECTION_HEADER)&sectionHeader,
                                                    imageOffset);
                                    break;
                                }

                                default:
                                {
                                    fprintf(&(PtrSessionInfo->OutFileHandle),
                                            "\nError: Found an unknown section type\r\n");
                                    fprintf(&(PtrSessionInfo->OutFileHandle),
                                            "Section Type: 0x%x\r\n", sectionHeader.SectionType);
                                    fprintf(&(PtrSessionInfo->OutFileHandle),
                                            "Section Version: 0x%x\r\n", sectionHeader.Version);
                                    fprintf(&(PtrSessionInfo->OutFileHandle),
                                            "Checksum: 0x%x\r\n", sectionHeader.Checksum);
                                    fprintf(&(PtrSessionInfo->OutFileHandle),
                                            "SectionLength: 0x%x\r\n", sectionHeader.SectionLength);
                                }
                            }
                            imageOffset += DWORDS_TO_BYTES(sectionHeader.SectionLength) -
                                            sizeof(HALI_COREDUMP_SECTION_HEADER);

                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "\r\n****************************************"
                                    "****************************************\r\n");
                        }
                        else
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "\r\nERROR: Found a section but the checksum was bad (0x%02x)\r\n",
                                    checksum);
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "Section Type: 0x%x\r\n", sectionHeader.SectionType);
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "Section Version: 0x%x\r\n", sectionHeader.Version);
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "Checksum Byte in header: 0x%x\r\n", sectionHeader.Checksum);
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "SectionLength: 0x%x\r\n", sectionHeader.SectionLength);
                            cliStatus = CLI_STATUS_FAILED;
                            break;
                        }
                    }
                }
                else if( (cdStatus == HALI_COREDUMP_STATUS_SUCCESS) &&
                        (imageHeader.Signature != HALI_COREDUMP_IMAGE_SIGNATURE) )
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle), "NOT FOUND\r\n\n");
                }
                else if( cdStatus == HALI_COREDUMP_STATUS_STORAGE_NOT_FOUND )
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "\r\nNo storage was available for reading the coredump image.\r\n"
                            "The coredump mechanism uses the COREDUMP region of flash.  If the\r\n"
                            "'flashtblinfo' command does not show a COREDUMP region then\r\n"
                            "the bootloader image may need to be updated to a coredump aware\r\n"
                            "version.");
                    cliStatus = CLI_STATUS_FAILED;
                }
                else
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle), "ERROR: problem reading image\r\n");
                    cliStatus = CLI_STATUS_FAILED;
                }
            }
            mutexStatus = haliPutCoreDumpMutex();
            if ( mutexStatus != HALI_OS_SUCCESS )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "ERROR: Failed to release coredump mutex\r\n");
                cliStatus = CLI_STATUS_FAILED;
            }
        }
        else
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "ERROR: Failed to acquire coredump mutex\r\n");
            cliStatus = CLI_STATUS_FAILED;
        }
    }

    return cliStatus;
}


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
CLI_STATUS cliGetGpioPin( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    U8 numGpios = 0;
    U8 gpio = 0;
    U8 retVal = 0;
    U8 invalidChar = 0;

    /* Parse command arguments */

    /* Ok, dump all of the configuration */
    if( PtrSessionInfo->TokenInCmdRcd == 1 )
    {
        numGpios = HALI_GPIO_MAX;
        gpio = 0;
    }
    /* Dump one specific gpio pin's configuration. */
    else if( PtrSessionInfo->TokenInCmdRcd == 2)
    {
        retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%hhu%c",
                        &gpio, &invalidChar);
        numGpios = 1;
        if ( gpio >= HALI_GPIO_MAX || retVal != 1)
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }
    }
    else
    {
        cliStatus = CLI_STATUS_INVALID_SYNTAX;
    }

    if ( cliStatus == CLI_STATUS_SUCCESS )
    {
        /* The syntax has been completely verified. */
        U32 gpioIdx;
        HALI_GPIO_PIN_CONFIG pinCfg;
        for ( gpioIdx = gpio; (gpioIdx < HALI_GPIO_MAX) && (numGpios != 0); gpioIdx++, numGpios-- )
        {
            /* No need to check the status.  Guaranteed to be in range. */
            (void)haliGpioPinGetConfiguration(&pinCfg, (HALI_GPIO_PIN)gpioIdx);
            fprintf(&(PtrSessionInfo->OutFileHandle), "GPIO#(D) | AltDSel(D) | DriveCtl(D) | Port(D) | T | P |\r\n");
            fprintf(&(PtrSessionInfo->OutFileHandle), "      %02d |", gpioIdx);
            fprintf(&(PtrSessionInfo->OutFileHandle), "         %02d |", pinCfg.AltDataSelect);
            fprintf(&(PtrSessionInfo->OutFileHandle), "          %02d |", pinCfg.DriveCtl);
            fprintf(&(PtrSessionInfo->OutFileHandle), "     %03d |", pinCfg.PciePort);
            fprintf(&(PtrSessionInfo->OutFileHandle), " %01d |", pinCfg.Flags.u.Bits.TerminationCtrl);
            fprintf(&(PtrSessionInfo->OutFileHandle), " %01d |\r\n", pinCfg.Flags.u.Bits.PullUpPullDown);
        }
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
    }
    return ( cliStatus );
}


/**
 *
 * @Name:   cliSetGpioPin()
 *
 * @Description: This command is used to change the configuration of a GPIO pin
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliSetGpioPin( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    U8 gpio = 0;
    U8 retVal = 0;
    U8 invalidChar = 0;

    /* Parse command arguments */

    /* Ok, dump all of the configuration */
    if( PtrSessionInfo->TokenInCmdRcd != 4 )
    {
        cliStatus = CLI_STATUS_INVALID_SYNTAX;
    }

    if ( cliStatus == CLI_STATUS_SUCCESS )
    {
        U8 paramValue;
        HALI_GPIO_STATUS status;
        HALI_GPIO_PIN_CONFIG pinConfig;

        retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[3], "%hhu%c",
                            &paramValue, &invalidChar);
        if (retVal != 1)
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }

        retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%hhu%c",
                            &gpio, &invalidChar);
        if (retVal != 1)
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }

        status = haliGpioPinGetConfiguration(&pinConfig, (HALI_GPIO_PIN)gpio);
        if ( status!=HALI_GPIO_SUCCESS )
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }
        else if ( strncmp( (const char *)(PtrSessionInfo->PtrCmdParams[1]),
                            GPIOPIN_SET_PINDRIVE_STRING,
                            sizeof(GPIOPIN_SET_PINDRIVE_STRING) ) == 0 )
        {
            if (paramValue < HALI_GPIO_PIN_DRIVECTL_LIMIT)
            {
                pinConfig.DriveCtl = paramValue;
            }
            else
            {
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
            }
        }
        else if ( strncmp( (const char *)(PtrSessionInfo->PtrCmdParams[1]),
                            GPIOPIN_SET_PINPORT_STRING,
                            sizeof(GPIOPIN_SET_PINPORT_STRING) ) == 0 )
        {
            if (paramValue == 0xFF || paramValue < HALI_PCIE_MAX_PORT_COUNT)
            {
                pinConfig.PciePort = paramValue;
            }
            else
            {
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
            }
        }
        else if ( strncmp( (const char *)(PtrSessionInfo->PtrCmdParams[1]),
                            GPIOPIN_SET_PINMUX_STRING,
                            sizeof(GPIOPIN_SET_PINMUX_STRING) ) == 0 )
        {
            pinConfig.AltDataSelect = paramValue;
        }
        else if ( strncmp( (const char *)(PtrSessionInfo->PtrCmdParams[1]),
                            GPIOPIN_SET_PINTERM_STRING,
                            sizeof(GPIOPIN_SET_PINTERM_STRING) ) == 0 )
        {
            if( paramValue <= 1 )
            {
                pinConfig.Flags.u.Bits.TerminationCtrl = paramValue;
            }
            else
            {
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
            }
        }
        else if ( strncmp( (const char *)(PtrSessionInfo->PtrCmdParams[1]),
                            GPIOPIN_SET_PINPULL_STRING,
                            sizeof(GPIOPIN_SET_PINPULL_STRING) ) == 0 )
        {
            if( paramValue <= 1 )
            {
                pinConfig.Flags.u.Bits.PullUpPullDown = paramValue;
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

        if ( cliStatus==CLI_STATUS_SUCCESS )
        {
            status = haliGpioPinConfigure(&pinConfig, (HALI_GPIO_PIN)gpio);
            cliStatus = status == HALI_GPIO_SUCCESS ? cliStatus : CLI_STATUS_INVALID_PARAMETER;
        }
    }
    return ( cliStatus );
}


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
CLI_STATUS cliGpioSetting( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    U8 setCmd = TRUE;
    U8 numGpios = 0;
    U8 gpio = 0;

    /* Parse command arguments */

    /* Ok, dump all of the setting */
    if( PtrSessionInfo->TokenInCmdRcd == 1 )
    {
        setCmd = FALSE;
        numGpios = HALI_GPIO_MAX;
        gpio = 0;
    }
    /* All other commands must have 3 or 4 tokens. */
    else if(    PtrSessionInfo->TokenInCmdRcd != 3
            &&  PtrSessionInfo->TokenInCmdRcd != 4 )
    {
        cliStatus = CLI_STATUS_INVALID_SYNTAX;
    }
    else
    {
        /* If it is not a set cmd */
        if( strncmp((const char *)(PtrSessionInfo->PtrCmdParams[1]),
                    GPIOPIN_SET_STRING, sizeof(GPIOPIN_SET_STRING)) != 0 )
        {
            /* Ok, not a "set" command.  Check if it is a "get" command.
             * If "get" does not match, then it is invalid at this point.
             */
            if( strncmp((const char *)(PtrSessionInfo->PtrCmdParams[1]),
                        GPIOPIN_GET_STRING, sizeof(GPIOPIN_GET_STRING)) != 0 )
            {
                /* Something other than set and get was passed in.  That is invalid syntax. */
                cliStatus = CLI_STATUS_INVALID_SYNTAX;
            }
            /* Is a get command, now check token number. */
            else if ( PtrSessionInfo->TokenInCmdRcd !=3 )
            {
                cliStatus = CLI_STATUS_INVALID_SYNTAX;
            }
            else
            {
                /* Is a get so then setCmd is FALSE */
                setCmd = FALSE;
                /* Using strtol() since that is not tied to a specific base. */
                gpio = strtol((const char *)(PtrSessionInfo->PtrCmdParams[2]), NULL, 0);
                numGpios = 1;
                if ( gpio >= HALI_GPIO_MAX )
                {
                    cliStatus = CLI_STATUS_INVALID_PARAMETER;
                }
            }
        }
        /* Is a set command, now check token numbers. */
        else if ( PtrSessionInfo->TokenInCmdRcd != 4 )
        {
            cliStatus = CLI_STATUS_INVALID_SYNTAX;
        }
    }

    if ( cliStatus == CLI_STATUS_SUCCESS )
    {
        /* Setting a parameter value, not getting. */
        if ( setCmd == TRUE )
        {
            U8 paramValue = strtol((const char *)(PtrSessionInfo->PtrCmdParams[3]), NULL, 0);

            gpio = strtol((const char *)(PtrSessionInfo->PtrCmdParams[2]), NULL, 0);

            haliGpioSetDataOut((HALI_GPIO_PIN)gpio, (HALI_GPIO_SETTING)paramValue);
        }
        /* Getting a parameter, not setting. */
        else
        {
            U32 gpioIdx;
            U8 gpioSetting;

            for ( gpioIdx = gpio;
                  (gpioIdx < HALI_GPIO_MAX) && (numGpios != 0);
                  gpioIdx++, numGpios-- )
            {
                gpioSetting = (U8)haliGpioGetDataOut((HALI_GPIO_PIN)gpioIdx);
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "GPIO#(D) | Setting(D) : %02d | %01d\r\n",
                        gpioIdx, gpioSetting);
            }
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
        }
    }
    return ( cliStatus );
}


/**
 *
 * @Name:   cliGpioRunDiag()
 *
 * @Description: This command is used to run the GPIO diagnostic input output
 *             test.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliGpioRunDiag( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    U32 gpioTestMode = 0;
    U8 retVal = 0;
    U8 invalidChar = 0;

    /* Parse command arguments*/
    /* Get the gpio mode. */
    retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%d%c",
                                     &gpioTestMode, &invalidChar);
    if ( retVal != 1 )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help gpiorundiag.\r\n");
        cliStatus = CLI_STATUS_INVALID_SYNTAX;
    }
    else if( (gpioTestMode != 0) && (gpioTestMode != 1) )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help gpiorundiag.\r\n");
        cliStatus = CLI_STATUS_INVALID_PARAMETER;
    }
    else
    {
        haliGpioRunDiagnostics(gpioTestMode);
    }

    return cliStatus;
}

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
CLI_STATUS cliSerdesInfo( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    U32 serdesIdx, idx, retval;
    U8 portAssignments[PMG_MAX_PORT], port;
    BOOL displaySerdes[PMG_MAX_PORT] = {0};
    U8 invalidChar;
    U8 maxLinkWidth = 0;
    HALI_PSW_TX_EQ txVals;
                          /* DLEVO, DLEVE, H2, H3, H4, H5, H6, H7, H8, H9, VGA, AEQ, H1P, H1N */
    const U32 spcIndex[] = {     0,     1,  2,  3,  4,  5,  6,  7,  8,  9,  16,  17,  18,  19 };


    /* Display a message rather that attempting to read unavailable registers,
     * which may otherwise lead to an FPGA error */
    if (FPGA)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Error: PSW status unavailable on FPGA\r\n");
        return CLI_STATUS_SUCCESS;
    }

    /* Initialize portAssignments[] to unassigned (FFh) */
    memset( (void *)portAssignments, 0xFF, sizeof(portAssignments) );

    /* Populate the portAssignment array */
    for( port = 0; port < (PMG_MAX_STN * PMG_MAX_STNPORT); port++ )
    {
        /* Update port lane assignment for valid ports */
        if (pmgiGetMaxLinkWidthForPort(port, &maxLinkWidth) == PMG_STATUS_SUCCESS)
        {
            /* Assign port number to the full width of lanes */
            memset(&portAssignments[port], port, maxLinkWidth);
        }
    }

    /* If parameters were provided, use them to determine which
     * individual serdes to display */
    if( PtrSessionInfo->TokenInCmdRcd > 1 )
    {
        /* Iterate through each parameter, skipping the command itself */
        for (idx = 1; idx < PtrSessionInfo->TokenInCmdRcd; idx++)
        {
            /* Get & verify param */
            retval = sscanf((const char *)PtrSessionInfo->PtrCmdParams[idx],
                            "%d%c", &serdesIdx, &invalidChar);
            if (retval != 1)
            {
                return CLI_STATUS_INVALID_SYNTAX;
            }

            if ( (serdesIdx >= PMG_MAX_PORT) || (haliPswIsLaneNumValid(serdesIdx) == FALSE) )
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                         "Error: Invalid parameter.\r\n");
                return CLI_STATUS_SUCCESS;
            }

            /* Enable display for the selected serdes */
            displaySerdes[serdesIdx] = TRUE;

            /* If selected serdes is part of an enabled port, enable the
             * display of other serdes for that same port also */
            port = portAssignments[serdesIdx];
            if( port != 0xFF )
            {
                for (serdesIdx = 0; serdesIdx < PMG_MAX_PORT; serdesIdx++)
                {
                    if( portAssignments[serdesIdx] == port )
                    {
                        displaySerdes[serdesIdx] = TRUE;
                    }
                }
            }
        }
    }

    /* Print header, listing Phy ID, Tx params, and Rx params */
    fprintf( &(PtrSessionInfo->OutFileHandle),
             "\n"
             "PSW version: %02X\r\n"
             "\n"
             "  Phy     =-- TX ------=  =-------------------------- RX ---------------------------------------------=\r\n"
             " ID Port  c0 cp1 cm1 amp  DLEVO DLEVE   H2   H3   H4   H5   H6   H7   H8   H9  VGA  AEQ  H1P  H1N Qskew\r\n"
             "=======================================================================================================\r\n",
             haliPswGetVersion(0) );

    /* Display all selected serdes */
    for (serdesIdx = 0; serdesIdx < PMG_MAX_PORT; serdesIdx++)
    {
        /* If this serdes is flagged for display or no specific serdes were specified */
        if ( (displaySerdes[serdesIdx] == TRUE) || (PtrSessionInfo->TokenInCmdRcd == 1) )
        {
            if( portAssignments[serdesIdx] != 0xFF )
            {
                /* Display phy index and port number */
                fprintf( &(PtrSessionInfo->OutFileHandle), "%3d  %3d",
                         serdesIdx, portAssignments[serdesIdx] );

                /* Display Tx Equalization information*/
                txVals = haliPswGetTxEq(serdesIdx);
                fprintf( &(PtrSessionInfo->OutFileHandle), "%4d%4d%4d%4d ",
                         txVals.C0, txVals.Cp1, txVals.Cm1, txVals.Amp );

                /* Display Rx Equalization values */
                for (idx = 0; idx < sizeof(spcIndex)/sizeof(spcIndex[0]); idx++)
                {
                    if( idx < 2 ) /* The first two parameters have different spacing */
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "%6d",
                                haliPswGetRxEq(serdesIdx, spcIndex[idx]) );
                    }
                    else
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "%5d",
                                haliPswGetRxEq(serdesIdx, spcIndex[idx]) );
                    }
                }
                /* Get QSKEW value */
                fprintf(&(PtrSessionInfo->OutFileHandle), "%6d",
                        haliPswGetRxQskewEq(serdesIdx) );
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
            }
        }
    }
    fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");

    return cliStatus;
}


/**
 *
 * @Name:   cliDisplayPortCntrs()
 *
 * @Description: This function displays the port error counters
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @param StartPortNum - Port counters are displayed starting with StartPortNum
 *
 * @param EndPortNum - Port counters are displayed ending with (EndPortNum - 1)
 *
 *****************************************************************************/
void cliDisplayPortCntrs( PTR_CLI_SESSION_INFO PtrSessionInfo, U8 StartPortNum,
                          U8 EndPortNum )
{
    U8         port;
    U32        errorVal;
    PMG_STATUS status;
    PMG_PORT_MASK_T( portMask );

    /* Get the enabled ports */
    pmgiGetPortMask( PMG_PORT_MASK_FILTER_ENABLED, portMask );

    /* Iterate for each port starting with StartPortNum to (EndPortNum - 1) */
    for( port = StartPortNum; port < EndPortNum; port++ )
    {
        /* Check and proceed if port is enabled */
        if ( PMG_PORT_MASK_TEST( portMask, port ) )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "%3d", port);
            /*
             * Retrieve all the port error counters and display them.
             * The error counters are displayed only when the return status
             * from pmgiGetPortErrorCount function passes. Skipped or disabled
             * ports are not displayed to prevent cluttering of the cli.
             */
            status = pmgiGetPortErrorCount( port, PORT_RECEIVER_ERROR_COUNTER, &errorVal );
            if( status == PMG_STATUS_SUCCESS )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),"%13d", errorVal);
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),"          N/A");
            }

            status = pmgiGetPortErrorCount( port, BAD_TLP_ERROR_COUNTER, &errorVal );
            if( status == PMG_STATUS_SUCCESS )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "%13d",errorVal);
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),"          N/A");
            }

            status = pmgiGetPortErrorCount( port, BAD_DLLP_ERROR_COUNTER, &errorVal );
            if( status == PMG_STATUS_SUCCESS )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "%10d", errorVal);
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),"       N/A");
            }

            status = pmgiGetPortErrorCount( port, RECOVERY_DIAG_ERROR_COUNTER, &errorVal );
            if( status == PMG_STATUS_SUCCESS )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "%13d", errorVal);
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),"          N/A");
            }
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
        }
    }
}


/**
 *
 * @Name:   cliDisplaySerdesCntrs()
 *
 * @Description: This function displays all the serdes error counters
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 *****************************************************************************/
void cliDisplaySerdesCntrs( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U32 errorVal;
    U8  stn;
    U8  serdes;
    U8  port;
    U8  portAssignments[PMG_MAX_PORT];

    /* Initialise the portAssignemnt array */
    memset( portAssignments, 0xFF, sizeof(portAssignments) );

    /* Populate the portAssignment array */
    for( port = 0; port < (PMG_MAX_STN * PMG_MAX_STNPORT); port++ )
    {
        U8 maxLinkWidth;

        /* Update port lane assignment for valid ports */
        if( pmgiGetMaxLinkWidthForPort(port, &maxLinkWidth) == PMG_STATUS_SUCCESS )
        {
            /* Assign port number to the full width of lanes */
            memset( &portAssignments[port], port, maxLinkWidth );
        }
    }

    /* Display the error counter value for each serdes in the each station */
    for( stn = 0; stn < PMG_MAX_STN; stn++ )
    {
        for( serdes = 0; serdes < PMG_MAX_STNPORT; serdes++ )
        {
            /*
             * Retrieve the serdes error counters and display them.
             * The error counters are displayed only when the return status
             * from pmgiGetSerdesErrorCount function passes. Skipped or disabled
             * stations are not displayed to prevent cluttering of the cli.
             */
            if( pmgiGetSerdesErrorCount( stn, serdes, &errorVal )
                                             == PMG_STATUS_SUCCESS )
            {
                port = portAssignments[((stn * PMG_MAX_STNPORT) + serdes)];
                if( port != 0xFF )
                {
                    /* Display Phy ID, port number, & counter */
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             "%4d      %4d %15d\r\n",
                             ((stn * PMG_MAX_STNPORT) + serdes), port, errorVal );
                }
            }
        }
    }
}


/**
 *
 * @Name:   cliDisplayGdmaRamCntrs()
 *
 * @Description: This function displays GDMA RAM error counters
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 *****************************************************************************/
static void cliDisplayGdmaRamCntrs( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    PMG_STATUS  status;
    U32         errorVal;
    U8          stn;

    if( pmgiGetOperatingMode() == PMG_SW_MODE_SMART_SWITCH )
    {
        /* GDMA error counters are valid only for PSB station */
        stn = PMG_PSB_STN_ID;

        status = pmgiGetRamErrorCount( stn, GDMA_ACTIVE_WREQ_SB_ERROR_COUNTER, &errorVal );
        if( status == PMG_STATUS_SUCCESS )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "GDMA Active Work Req Scoreboard Error Counter %2d\r\n", errorVal
                    );
        }

        status = pmgiGetRamErrorCount( stn, GDMA_LOCAL_READ_SB_ERROR_COUNTER, &errorVal );
        if( status == PMG_STATUS_SUCCESS )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "GDMA Local Read Scoreboard Error Counter %7d\r\n", errorVal);
        }

        status = pmgiGetRamErrorCount( stn, GDMA_REMOTE_READ_SB_ERROR_COUNTER, &errorVal );
        if( status == PMG_STATUS_SUCCESS )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "GDMA Remote Read Scoreboard Error Counter %6d\r\n", errorVal);
        }

        status = pmgiGetRamErrorCount( stn, GDMA_TXCQ_INTR_MOD_ERROR_COUNTER, &errorVal );
        if( status == PMG_STATUS_SUCCESS )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "GDMA TxCQ Interrupt Moderation Error Counter %3d\r\n", errorVal);
        }

        status = pmgiGetRamErrorCount( stn, GDMA_TXCQ_BAR_ERROR_COUNTER, &errorVal );
        if( status == PMG_STATUS_SUCCESS )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "GDMA TxCQ BAR Ram error counter %16d\r\n", errorVal);
        }

        status = pmgiGetRamErrorCount( stn, GDMA_TXQ_BAR_ERROR_COUNTER, &errorVal );
        if( status == PMG_STATUS_SUCCESS )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "GDMA TxQ BAR Ram error counter %17d\r\n", errorVal);
        }

        status = pmgiGetRamErrorCount( stn, GDMA_TXQ_HEAD_PTR_ERROR_COUNTER, &errorVal );
        if( status == PMG_STATUS_SUCCESS )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "GDMA TxQ Head Pointer Ram error counter %8d\r\n", errorVal);
        }

        status = pmgiGetRamErrorCount( stn, GDMA_TXQ_TAIL_PTR_ERROR_COUNTER, &errorVal );
        if( status == PMG_STATUS_SUCCESS )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "GDMA TxQ Tail Pointer Ram error counter %8d\r\n", errorVal);
        }

        status = pmgiGetRamErrorCount( stn, GDMA_TXQ_WORK_OUT_ERROR_COUNTER, &errorVal );
        if( status == PMG_STATUS_SUCCESS )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "GDMA TxQ Work Outstanding Ram error counter %4d\r\n", errorVal);
        }
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "GDMA is not supported in BSW mode\r\n");
    }
}


/**
 *
 * @Name:   cliDisplayRamCntrsStn()
 *
 * @Description: This function displays RAM error counters for given station
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @param Stn - Station number for which the error counter need to be displayed
 *
 *****************************************************************************/
static void cliDisplayRamCntrsStn( PTR_CLI_SESSION_INFO PtrSessionInfo, U8 Stn )
{
    PMG_STATUS status;
    U32 errorVal;

    status = pmgiGetRamErrorCount( Stn, TEC_PLD_RAM0_INST0_ERROR_COUNTER, &errorVal );
    if( status == PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "TEC Payload RAM0 Instance0 Error Counter %7d\r\n", errorVal
                );
    }
    status = pmgiGetRamErrorCount( Stn, TEC_PLD_RAM0_INST1_ERROR_COUNTER, &errorVal );
    if( status == PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "TEC Payload RAM0 Instance1 Error Counter %7d\r\n", errorVal);
    }
    status = pmgiGetRamErrorCount( Stn, TEC_PLD_RAM1_INST0_ERROR_COUNTER, &errorVal );
    if( status == PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "TEC Payload RAM1 Instance0 Error Counter %7d\r\n", errorVal );
    }
    status = pmgiGetRamErrorCount( Stn, TEC_PLD_RAM1_INST1_ERROR_COUNTER, &errorVal );
    if( status == PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "TEC Payload RAM1 Instance1 Error Counter %7d\r\n", errorVal);
    }
    status = pmgiGetRamErrorCount( Stn, TEC_HDR_RAM0_INST0_ERROR_COUNTER, &errorVal );
    if( status == PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "TEC Header RAM0 Instance0 Error Counter %8d\r\n", errorVal);
    }
    status = pmgiGetRamErrorCount( Stn, TEC_HDR_RAM0_INST1_ERROR_COUNTER, &errorVal );
    if( status == PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "TEC Header RAM0 Instance1 Error Counter %8d\r\n", errorVal);
    }
    status = pmgiGetRamErrorCount( Stn, TEC_HDR_RAM1_INST0_ERROR_COUNTER, &errorVal );
    if( status == PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "TEC Header RAM1 Instance0 Error Counter %8d\r\n", errorVal);
    }
    status = pmgiGetRamErrorCount( Stn, TEC_HDR_RAM1_INST1_ERROR_COUNTER, &errorVal );
    if( status == PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "TEC Header RAM1 Instance1 Error Counter %8d\r\n", errorVal);
    }
    status = pmgiGetRamErrorCount( Stn, TEC_PLL_RAM_ERROR_COUNTER, &errorVal );
    if( status == PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "TEC PLL RAM Error Counter %22d\r\n", errorVal);
    }
    status = pmgiGetRamErrorCount( Stn, MISC_DQD_RAM_ERROR_COUNTER, &errorVal );
    if( status == PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "MISC DQD RAM Error Counter %21d\r\n", errorVal);
    }
    status = pmgiGetRamErrorCount( Stn, MISC_DQLL_RAM_ERROR_COUNTER, &errorVal );
    if( status == PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "MISC DQLL RAM Error Counter %20d\r\n", errorVal);
    }
    status = pmgiGetRamErrorCount( Stn, MISC_SQLL_RAM_ERROR_COUNTER, &errorVal );
    if( status == PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "MISC SQLL RAM Error Counter %20d\r\n", errorVal);
    }
    status = pmgiGetRamErrorCount( Stn, MISC_RETRY_BUF_RAM_ERROR_COUNTER, &errorVal );
    if( status == PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "MISC Retry buffer RAM Error Counter %12d\r\n", errorVal);
    }
    status = pmgiGetRamErrorCount( Stn, RDR_MISC_DMA_RAM0_ERROR_COUNTER, &errorVal );
    if( status == PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "RDR MISC DMA RAM0 Error Counter %16d\r\n", errorVal);
    }
    status = pmgiGetRamErrorCount( Stn, RDR_MISC_DMA_RAM1_ERROR_COUNTER, &errorVal );
    if( status == PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "RDR MISC DMA RAM1 Error Counter %16d\r\n", errorVal);
    }
    status = pmgiGetRamErrorCount( Stn, RDR_MISC_ALUT_RAM_ERROR_COUNTER, &errorVal );
    if( status == PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "RDR MISC ALUT RAM Error Counter %16d\r\n", errorVal);
    }
    status = pmgiGetRamErrorCount( Stn, RDR_MISC_TEC_GBL2LCL_RAM_ERROR_COUNTER, &errorVal );
    if( status == PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "RDR MISC TEC global to local RAM Error Counter %d\r\n", errorVal);
    }
}


/**
 *
 * @Name:   cliDisplayRamCntrs()
 *
 * @Description: This function displays all the RAM error counters
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 *****************************************************************************/
void cliDisplayRamCntrs( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U8 stn;
    PMG_STATUS status;
    HALI_ERROR_COUNTER_STATUS haliErrStatus;
    U32 errorVal;
    PMG_SWITCH_PROP swProp;

    status = pmgiQuerySwitchProp( &swProp );
    if( status != PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "ERROR: Failed to get switch properties, status=%02d\r\n", status);
        return;
    }

    /* Iterate for each station */
    for( stn = 0; stn < PMG_MAX_STN; stn++ )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "Station %d RAM Counters\r\n", stn);
        fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);

        /*
         * Retrieve all the ram error counters and display them.
         * The error counters are displayed only when the return status
         * from pmgiGetRamErrorCount function passes. Skipped or disabled
         * stations are not displayed to prevent cluttering of the cli.
         */
        if( swProp.Stn[stn].Config == PMG_ATLAS_STN_CFG_DISABLED )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "Station  - %d -  (DISABLED)\r\n", stn);
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
            continue;
        }

        cliDisplayRamCntrsStn(PtrSessionInfo, stn);
        fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);

    }

    /* Display Ram error counters for the internal PSB station */
    fprintf(&(PtrSessionInfo->OutFileHandle), "PSB Station RAM Counters\r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
    cliDisplayRamCntrsStn(PtrSessionInfo, PMG_PSB_STN_ID);
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);

    fprintf(&(PtrSessionInfo->OutFileHandle), "Non-Station RAM Counters\r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);

    haliErrStatus = haliRegsAccessGetErrorCounters( REGFILE_RAM_ERROR_COUNTER, &errorVal );
    if( haliErrStatus == HALI_ERROR_COUNTER_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "RegFile RAM Error Counter %22d\r\n", errorVal);
    }
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);

    /* Display GDMA Ram error counters */
    fprintf(&(PtrSessionInfo->OutFileHandle), "GDMA RAM Counters\r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
    cliDisplayGdmaRamCntrs(PtrSessionInfo);
    fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
}


/**
 *
 * @Name:   cliResetPortCntrs()
 *
 * @Description: This function is used to reset the port error counters
 *
 * @param StartPortNum - Port error counters are cleared starting with
 *                     StartPortNum
 *
 * @param EndPortNum - Port error counters are cleared ending with
 *                   (EndPortNum-1)
 *
 *****************************************************************************/
void cliResetPortCntrs( U8 StartPortNum, U8 EndPortNum )
{
    U8 port;
    PMG_PORT_MASK_T( portMask );

    /* Retrieve enabled ports */
    pmgiGetPortMask( PMG_PORT_MASK_FILTER_ENABLED, portMask );

    /* Iterate for each port starting with StartPortNum to (EndPortNum - 1) */
    for( port = StartPortNum; port < EndPortNum; port++ )
    {
        /* Check and proceed if the port is enabled */
        if ( PMG_PORT_MASK_TEST( portMask, port ) )
        {
            /* Reset all the port related error counters */
            pmgiResetPortErrorCount( port, PORT_RECEIVER_ERROR_COUNTER );
            pmgiResetPortErrorCount( port, BAD_TLP_ERROR_COUNTER );
            pmgiResetPortErrorCount( port, BAD_DLLP_ERROR_COUNTER );
            pmgiResetPortErrorCount( port, RECOVERY_DIAG_ERROR_COUNTER );
        }
    }
}


/**
 *
 * @Name:   cliResetSerdesCntrs()
 *
 * @Description: This function is used to reset all serdes error counters
 *
 *****************************************************************************/
void cliResetSerdesCntrs( void )
{
    U8 stn;
    U8 serdes;

    /* Iterate for all stations */
    for( stn = 0; stn < PMG_MAX_STN; stn++ )
    {
        /* Iterate for all serdes within each station */
        for( serdes = 0; serdes < PMG_MAX_STNPORT; serdes++ )
        {
            /* Reset the serdes error counters */
            pmgiResetSerdesErrorCount( stn, serdes );
        }
    }
}


/**
 *
 * @Name:   cliResetRamCntrs()
 *
 * @Description: This funtion resets all RAM counters
 *
 *****************************************************************************/
void cliResetRamCntrs( void )
{
    /* Reset all the ram error counters */
    pmgiResetRamErrorCount();
    haliRegsAccessClearErrorCounters();
}


/**
 *
 * @Name:   cliErrorCounters()
 *
 * @Description: This command is used to display/reset the error counters
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return CLI_STATUS The result of the command execution.
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliErrorCounters( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    BOOL       allCntrs = FALSE;
    BOOL       specPort = FALSE;
    U8         params;
    U8         invalidChar;
    U8         displayCmd = FALSE;
    U8         resetCmd = FALSE;
    U8         portCmd = FALSE;
    U8         serdesCmd = FALSE;
    U8         ramCmd= FALSE ;
    U32        portNum;
    U8         retVal;
    U8         port;
    U8         initPortNum;
    U8         endPortNum;
    PMG_PORT_MASK_T( portMask );

    params = PtrSessionInfo->TokenInCmdRcd - 1;

    /* Parse user input*/
    if( params == 0 )
    {
        /* If no parameter is specified then set the flag to display all
           error counters except RAM soft error counters */
        allCntrs = TRUE;
    }
    else if ( (params == 2) || (params == 3)) /* If command has 2 or 3 parameters */
    {
        /* Check if display is the first string */
        displayCmd = strncmp((const char *)(PtrSessionInfo->PtrCmdParams[1]),
                             CLI_ERROR_CNTRS_DISPLAY_STRING,
                             sizeof(CLI_ERROR_CNTRS_DISPLAY_STRING)) == 0 ? TRUE : FALSE;

        /* Check if reset is the first string */
        resetCmd = strncmp((const char *)(PtrSessionInfo->PtrCmdParams[1]),
                           CLI_ERROR_CNTRS_RESET_STRING,
                           sizeof(CLI_ERROR_CNTRS_RESET_STRING)) == 0 ? TRUE : FALSE;

        /* If the first parameter is either display string or reset string */
        if( (displayCmd == TRUE) || (resetCmd == TRUE) )
        {
            /* Check if port is the second string */
            portCmd =  strncmp((const char *)(PtrSessionInfo->PtrCmdParams[2]),
                               CLI_ERROR_CNTRS_PORT_STRING,
                               sizeof(CLI_ERROR_CNTRS_PORT_STRING)) == 0 ? TRUE : FALSE;

            /* Check if serdes is the second string */
            serdesCmd =  strncmp((const char *)(PtrSessionInfo->PtrCmdParams[2]),
                                 CLI_ERROR_CNTRS_SERDES_STRING,
                                 sizeof(CLI_ERROR_CNTRS_SERDES_STRING)) == 0 ? TRUE : FALSE;

            /* Check if ram is the second string */
            ramCmd =  strncmp((const char *)(PtrSessionInfo->PtrCmdParams[2]),
                              CLI_ERROR_CNTRS_RAM_STRING,
                              sizeof(CLI_ERROR_CNTRS_RAM_STRING)) == 0 ? TRUE : FALSE;

            /* Error out if none of the strings match */
            if( ( portCmd != TRUE ) && ( serdesCmd != TRUE ) && ( ramCmd != TRUE ) )
            {
                 cliStatus = CLI_STATUS_INVALID_PARAMETER;
            }
            else
            {
                if ( params == 3 )
                {
                    /* If 3 parameters are given, then set flag to display error
                     * counters for the specific port given as 3rd parameter
                     */
                    if ( portCmd == TRUE )
                    {
                        /* Assume that the specified port is invalid */
                        cliStatus = CLI_STATUS_INVALID_PORT;

                        /* Get enabled port mask */
                        pmgiGetPortMask( PMG_PORT_MASK_FILTER_ENABLED, portMask );

                        retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[3], "%d%c",
                                        (U32*)&portNum, &invalidChar);
                        if( ( retVal == 1 ) && ( portNum < PMG_MAX_PORT ) )
                        {
                            /* When one specific port is specified, set the flag */
                            specPort = TRUE;

                            /* Check and proceed if port is enabled */
                            if( PMG_PORT_MASK_TEST( portMask, portNum ) )
                            {
                                cliStatus = CLI_STATUS_SUCCESS;
                            }
                        }

                        if (cliStatus == CLI_STATUS_INVALID_PORT)
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "ERROR: Specified port is invalid or disabled. Valid Ports are:\r\n");

                            for( portNum = 0; portNum < PMG_MAX_PORT; portNum++ )
                            {
                                if( PMG_PORT_MASK_TEST( portMask, portNum ) )
                                {
                                    fprintf(&(PtrSessionInfo->OutFileHandle), "%d ", portNum);
                                }
                            }
                            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");

                            return CLI_STATUS_SUCCESS;
                        }
                    }
                    else
                    {
                        /* 3 argument is allowed only for Port command */
                        cliStatus = CLI_STATUS_INVALID_SYNTAX;
                    }
                }
            }
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }
    }
    else
    {
        /* Just one argument or more than 3 arguments are not supported */
        cliStatus = CLI_STATUS_INVALID_SYNTAX;
    }

    if (cliStatus != CLI_STATUS_SUCCESS)
    {
        return cliStatus;
    }

    /* Display port counters add serdes counters when no arguments.Ram counters
     * are not displayed here to prevent cluttering of the cli
     */
    if ( allCntrs == TRUE )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
        fprintf(&(PtrSessionInfo->OutFileHandle), "PORT Counters\r\n");
        fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
        fprintf(&(PtrSessionInfo->OutFileHandle), "Port     Port Receiver   Bad TLP   Bad DLLP   Recovery Diag\r\n");
        fprintf(&(PtrSessionInfo->OutFileHandle), "Num         Errors        Errors    Errors        Errors\r\n");
        fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);

        // Display Port Counters
        cliDisplayPortCntrs( PtrSessionInfo, 0, PMG_MAX_PORT );

        fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
        fprintf(&(PtrSessionInfo->OutFileHandle), "SERDES Counters\r\n");
        fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
        fprintf(&(PtrSessionInfo->OutFileHandle), "Phy ID     Port     Error Cntr Value\r\n");
        fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);

        // Display serdes counters
        cliDisplaySerdesCntrs( PtrSessionInfo );
    }
    else if ( displayCmd == TRUE )
    {
        if ( portCmd == TRUE )
        {
            /* Headers for displaying port counters */
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
            fprintf(&(PtrSessionInfo->OutFileHandle), "PORT Counters\r\n");
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
            fprintf(&(PtrSessionInfo->OutFileHandle), "Port     Port Receiver   Bad TLP   Bad DLLP   Recovery Diag\r\n");
            fprintf(&(PtrSessionInfo->OutFileHandle), "Num         Errors        Errors    Errors        Errors\r\n");
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);

            /* Set start and end port number according to the command arguments */
            if ( specPort == TRUE )
            {
                initPortNum = (U8)portNum;
                endPortNum = (U8)portNum + 1;
            }
            else
            {
                initPortNum = 0;
                endPortNum = PMG_MAX_PORT;
            }
            /* Display port error counters */
            cliDisplayPortCntrs( PtrSessionInfo, initPortNum, endPortNum );
        }
        else if ( serdesCmd == TRUE )
        {
            /* Headers for displaying serdes counters */
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
            fprintf(&(PtrSessionInfo->OutFileHandle), "SERDES Counters\r\n");
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
            fprintf(&(PtrSessionInfo->OutFileHandle), "Phy ID     Port     Error Cntr Value\r\n");
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
            // Display serdes counters
            cliDisplaySerdesCntrs( PtrSessionInfo );
        }
        else if ( ramCmd == TRUE )
        {
            /* Headers for displaying ram counters */
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
            fprintf(&(PtrSessionInfo->OutFileHandle), "RAM Counters\r\n");
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
            // Display RAM counters
            cliDisplayRamCntrs( PtrSessionInfo );
        }
    }
    else if ( resetCmd == TRUE )
    {
        if ( portCmd == TRUE )
        {
            /* Set start and end port number according to the command arguments */
            if ( specPort == TRUE )
            {
                initPortNum = (U8)portNum;
                endPortNum = (U8)portNum + 1;
            }
            else
            {
                initPortNum = 0;
                endPortNum = PMG_MAX_PORT;
            }

            /* Get enabled port mask */
            pmgiGetPortMask( PMG_PORT_MASK_FILTER_ENABLED, portMask );
            for( port = initPortNum; port < endPortNum; port++ )
            {
                /* Check and proceed if port is enabled */
                if( PMG_PORT_MASK_TEST( portMask, port ) )
                {
                    /* Reset port counters */
                    cliResetPortCntrs( initPortNum, endPortNum );
                }
            }
            /* String to display when reset is complete */
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
            fprintf(&(PtrSessionInfo->OutFileHandle), "Port Error Counters Reset done\r\n");
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
        }
        else if ( serdesCmd == TRUE )
        {
            // Reset serdes counters
            cliResetSerdesCntrs();
            /* String to display when reset is complete */
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
            fprintf(&(PtrSessionInfo->OutFileHandle), "Serdes Error Counters Reset done\r\n");
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
        }
        else if ( ramCmd == TRUE )
        {
            // Reset RAM counters
            cliResetRamCntrs();
            /* String to display when reset is complete */
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
            fprintf(&(PtrSessionInfo->OutFileHandle), "RAM Error Counters Reset done\r\n");
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
        }
    }

    return cliStatus;
}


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
CLI_STATUS cliVpdShow( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    U8  *ptrBuf;
    S32 numBytesToRead;
    S32 retRiicVal;
    U8  invalidChar;
    U32 offset;
    U32 startOffset;
    HALI_VPD_STATUS vpdStatus;

    /* Get Address of Memory location to Read and validate it.*/
    retRiicVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%d%c",
                        &numBytesToRead, &invalidChar);
    if( (retRiicVal == 1) && (numBytesToRead > 0) )
    {
        retRiicVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%x%c",
                             &startOffset, &invalidChar);
        if( retRiicVal == 1 )
        {
          ptrBuf = haliMalloc( HALI_MEMORY_ID_IMEM, numBytesToRead);
          if( NULL == ptrBuf )
          {
              cliStatus = CLI_STATUS_INSUFF_MEM;
          }
          else
          {
            if( (vpdStatus = haliVpdRead( (U16)startOffset,
                                          (U16)numBytesToRead,
                                          ptrBuf)) != HALI_VPD_SUCCESS )
            {
                if( vpdStatus == HALI_VPD_NOT_SUPPORTED )
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle), "VPD is Not Supported\r\n");
                    cliStatus = CLI_STATUS_ERROR_PRINTED;
                }
                else if( vpdStatus == HALI_VPD_INVALID_SIZE )
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle), "Read VPD, Status %d, Invalid Size\r\n",
                             vpdStatus);
                    cliStatus = CLI_STATUS_FAILED;
                }
                else
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle), "Failed to Read VPD, Status %d\r\n",
                             vpdStatus );
                    cliStatus = CLI_STATUS_FAILED;
                }
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "Read VPD Successfully\r\n\n"
                        "VPD Data: Offset:0x%x Size %d\r\n",
                        startOffset, numBytesToRead);
                for( offset = 0; offset < numBytesToRead; offset++ )
                {
                    if( (offset % 16) == 0)
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n %04X : ",
                                startOffset + offset);
                    }
                    fprintf(&(PtrSessionInfo->OutFileHandle), "%02x ",
                            *((U8*)ptrBuf + offset));
                }
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
            }
            /* Free the Buffer */
            haliFree (ptrBuf);
          }
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_ADDRESS;
        }
    }
    else
    {
        cliStatus = CLI_STATUS_BYTE_ERR;
    }

    return cliStatus;
}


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
CLI_STATUS cliVpdWrite( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    U8  *ptrBuf;
    S32 numBytesToWrite;
    U32 pattern;
    S32 retRiicVal;
    U8  invalidChar;
    U32 offset;
    U32 startOffset;
    HALI_VPD_STATUS vpdStatus;

    if( PtrSessionInfo->TokenInCmdRcd < 3 )
    {
        cliStatus = CLI_STATUS_INVALID_SYNTAX;
    }
    else
    {
        /* Get Number of Bytes to Write */
        retRiicVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%d%c",
                            &numBytesToWrite, &invalidChar);
        if( (retRiicVal == 1) && (numBytesToWrite > 0) )
        {
            ptrBuf = haliMalloc( HALI_MEMORY_ID_IMEM, numBytesToWrite);
            if( NULL == ptrBuf )
            {
                cliStatus = CLI_STATUS_INSUFF_MEM;
            }
            else
            {
                /* Get Start Offset where data needs to be written */
                retRiicVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%x%c",
                                    &startOffset, &invalidChar);
                if( retRiicVal == 1 )
                {
                    /* use sequential pattern as default */
                    for( offset = 0; offset < numBytesToWrite; offset++ )
                    {
                        *(ptrBuf + offset) = offset;
                    }

                    /* Check if there are 2 or 3 parameters, pattern is an optional parameter */
                    if (PtrSessionInfo->TokenInCmdRcd > 3)
                    {
                        /* Get Pattern to be used to fill the VPD */
                        retRiicVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[3], "%x%c",
                                            &pattern, &invalidChar);
                        if( retRiicVal == 1 )
                        {
                            memset(ptrBuf, (U8)pattern, numBytesToWrite);
                        }
                        else
                        {
                            /* Failed to read the pattern, use default */
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "Invalid Hex byte, using sequential numbers as pattern\r\n");
                        }
                    }

                    if(( vpdStatus = haliVpdWrite( (U16)startOffset,
                                           (U16)numBytesToWrite,
                                           ptrBuf )) != HALI_VPD_SUCCESS )
                    {
                        if( vpdStatus == HALI_VPD_NOT_SUPPORTED )
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle), "VPD is Not Supported\r\n");
                            cliStatus = CLI_STATUS_ERROR_PRINTED;
                        }
                        else
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle),
                                    "Failed to Write VPD, Status %d\r\n", vpdStatus);
                            cliStatus = CLI_STATUS_FAILED;
                        }
                    }
                    else
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                                "Wrote VPD Successfully\r\n\n"
                                "VPD Data: Offset:0x%x Size %d\r\n",
                                startOffset, numBytesToWrite);
                        for( offset = 0; offset < numBytesToWrite; offset++ )
                        {
                            if( (offset % 16) == 0)
                            {
                                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n %04X : ",
                                        startOffset + offset);
                            }
                            fprintf(&(PtrSessionInfo->OutFileHandle), "%02x ",
                                    *((U8*)ptrBuf + offset));
                        }
                        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
                    }
                }
                else
                {
                    cliStatus = CLI_STATUS_INVALID_ADDRESS;
                }

                /* Free the Buffer */
                haliFree (ptrBuf);
            }
        }
        else
        {
            cliStatus = CLI_STATUS_BYTE_ERR;
        }
    }

    return cliStatus;
}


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
CLI_STATUS cliSpiDeviceWrite( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    void  *ptrBuf;
    U32  numBytesToWrite;
    U64  data;
    S32  retVal;
    U8  invalidChar;
    U16  offset;
    U32  chipselect, spiCoreNum, maxCS;
    U32  startOffset;
    HALI_FLASH_STATUS  status;

    /* Get spiCoreNum to select the SPI Core. */
    retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%d%c",
                    &spiCoreNum, &invalidChar);
    if((retVal == 1) && (spiCoreNum < SPI_CORE_MAX ) )
    {
        maxCS = haliSpiFindMaxCS(spiCoreNum);
        /* Get chipselect to select the SPI device. */
        retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                            &chipselect, &invalidChar);
        if((retVal == 1) && (chipselect < maxCS) )
        {
            if (spiCoreNum == 0 && chipselect == 0)
            {
                fprintf( &(PtrSessionInfo->OutFileHandle), "Enter ChipSelect 1-%d for SPI0\r\n", maxCS-1);
                return CLI_STATUS_ERROR_PRINTED;
            }
            /* Get Start Offset where data needs to be written. */
            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[3], "%x%c",
                            &startOffset, &invalidChar);
            if (retVal == 1)
            {
                /* Write 4 bytes at once. */
                numBytesToWrite = 4;
                ptrBuf = haliMalloc( HALI_MEMORY_ID_IMEM, numBytesToWrite );
                if(ptrBuf == NULL)
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle), "Failed to allocate buffer\r\n");
                    return CLI_STATUS_INVALID_PARAMETER;
                }
                /* Get data to be used to write SPI device */
                retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[4], "%llx%c",
                                &data.Value, &invalidChar);
                if( retVal == 1 )
                {
                    if( data.Value <= 0xFFFFFFFF )
                    {
                        /* To Write 32-bit data */
                        (*(PU32)ptrBuf) = data.Field.Low;
                    }
                    else
                    {
                        cliStatus = CLI_STATUS_DATA_OVERFLOW_32;
                        return cliStatus;
                    }
                }
                else
                {
                    /* Failed to get the data */
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             "Failed to get data to write\r\n" );
                    cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    return cliStatus;
                }

                if(( status = haliSpiDeviceWrite( spiCoreNum,
                                                  (U16)chipselect,
                                                  startOffset,
                                                  numBytesToWrite,
                                                  ptrBuf )) != HALI_FLASH_SUCCESS )
                {
                    if(status == HALI_FLASH_INVALID_OFFSET)
                    {
                        fprintf( &(PtrSessionInfo->OutFileHandle),
                                 "Invalid Offset = 0x%x\r\n", startOffset );
                        cliStatus = CLI_STATUS_ERROR_PRINTED;
                    }
                    else if(status == HALI_FLASH_INVALID_LENGTH)
                    {
                        fprintf( &(PtrSessionInfo->OutFileHandle),
                                 "Invalid Number of Bytes = 0x%x\r\n", numBytesToWrite );
                        cliStatus = CLI_STATUS_ERROR_PRINTED;
                    }
                    else if(status == HALI_FLASH_NOT_PRESENT)
                    {
                        fprintf( &(PtrSessionInfo->OutFileHandle),
                                 "SPI device at SPI%d CS %d not initialized or not present\r\n", spiCoreNum, chipselect );
                        cliStatus = CLI_STATUS_ERROR_PRINTED;
                    }
                    else
                    {
                        fprintf( &(PtrSessionInfo->OutFileHandle),
                                 "Failed to write SPI device, Status %d\r\n", status );
                        cliStatus = CLI_STATUS_FAILED;
                    }
                }
                else
                {
                    fprintf( &(PtrSessionInfo->OutFileHandle),
                             "Wrote SPI device Successfully\r\n\n"
                             " Offset:0x%x Size 0x%x\r\n",
                             startOffset, numBytesToWrite );
                    for( offset = 0; offset < numBytesToWrite; offset++ )
                    {
                        if( (offset % 16) == 0)
                        {
                            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n %04X : ",
                                    startOffset + offset);
                        }
                        fprintf(&(PtrSessionInfo->OutFileHandle), "%02x ",
                                *((U8*)ptrBuf + offset));
                    }
                    fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
                }
                /* Free the Buffer */
                haliFree (ptrBuf);
            }
            else
            {
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
            }
        }
        else
        {
            fprintf( &(PtrSessionInfo->OutFileHandle), "Enter valid ChipSelect\r\n");
            cliStatus = CLI_STATUS_ERROR_PRINTED;
        }
    }
    else
    {
        fprintf( &(PtrSessionInfo->OutFileHandle), "Enter SPI Core Num 0 - %d\r\n",
                (SPI_CORE_MAX -1));
        cliStatus = CLI_STATUS_ERROR_PRINTED;
    }
    return cliStatus;
}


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
CLI_STATUS cliSpiDeviceRead( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    U8  *ptrBuf;
    U32  numBytesToRead;
    S32  retVal;
    U8  invalidChar;
    U32  offset;
    U32  chipselect, spiCoreNum, maxCS;
    U32 startOffset;
    HALI_FLASH_STATUS status;

    /* Get spiCoreNum to select the SPI Core. */
    retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%d%c",
                    &spiCoreNum, &invalidChar);
    if((retVal == 1) && (spiCoreNum < SPI_CORE_MAX ) )
    {
        maxCS = haliSpiFindMaxCS(spiCoreNum);
        /* Get chipselect to select the SPI device. */
        retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                        &chipselect, &invalidChar);
        if((retVal == 1) && (chipselect < maxCS) )
        {
            if (spiCoreNum == 0 && chipselect == 0)
            {
                fprintf( &(PtrSessionInfo->OutFileHandle), "Enter ChipSelect 1-%d for SPI0\r\n", maxCS-1);
                return CLI_STATUS_ERROR_PRINTED;
            }
            /* Get Start Offset where data needs to be written. */
            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[3], "%x%c",
                            &startOffset, &invalidChar);
            if (retVal == 1)
            {
                /* Get Number of Bytes to Write. */
                retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[4], "%x%c",
                                &numBytesToRead, &invalidChar);
                if(( retVal == 1) && (numBytesToRead > 0))
                {
                    ptrBuf = haliMalloc( HALI_MEMORY_ID_IMEM, numBytesToRead);
                    if(ptrBuf == NULL)
                    {
                        fprintf( &(PtrSessionInfo->OutFileHandle), "Failed to allocate buffer\r\n");
                        return CLI_STATUS_INVALID_PARAMETER;
                    }

                    if(( status = haliSpiDeviceRead(spiCoreNum,
                                                    (U16)chipselect,
                                                     startOffset,
                                                     numBytesToRead,
                                                     ptrBuf)) != HALI_FLASH_SUCCESS )
                    {
                        if(status == HALI_FLASH_INVALID_OFFSET)
                        {
                            fprintf( &(PtrSessionInfo->OutFileHandle),
                                     "Invalid Offset = 0x%x\r\n", startOffset );
                            cliStatus = CLI_STATUS_ERROR_PRINTED;
                        }
                        else if(status == HALI_FLASH_INVALID_LENGTH)
                        {
                            fprintf( &(PtrSessionInfo->OutFileHandle),
                                     "Invalid Number of Bytes = 0x%x\r\n", numBytesToRead );
                            cliStatus = CLI_STATUS_ERROR_PRINTED;
                        }
                        else if(status == HALI_FLASH_NOT_PRESENT)
                        {
                            fprintf( &(PtrSessionInfo->OutFileHandle),
                                     "SPI device at SPI%d CS %d not initialized or not present\r\n",spiCoreNum, chipselect );
                            cliStatus = CLI_STATUS_ERROR_PRINTED;
                        }
                        else
                        {
                            fprintf( &(PtrSessionInfo->OutFileHandle),
                                     "Failed to read SPI device, Status %d\r\n", status );
                            cliStatus = CLI_STATUS_FAILED;
                        }
                    }
                    else
                    {
                        fprintf( &(PtrSessionInfo->OutFileHandle),
                                 "Read SPI device Successfully\r\n\n"
                                 " Offset:0x%x Size 0x%x\r\n",
                                 startOffset, numBytesToRead );
                        for( offset = 0; offset < numBytesToRead; offset++ )
                        {
                            if( (offset % 16) == 0)
                            {
                                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n %04X : ",
                                        startOffset + offset);
                            }
                            fprintf(&(PtrSessionInfo->OutFileHandle), "%02x ",
                                    *((U8*)ptrBuf + offset));
                        }
                        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
                    }
                    /* Free the Buffer */
                    haliFree (ptrBuf);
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
            fprintf( &(PtrSessionInfo->OutFileHandle), "Enter Valid ChipSelect\r\n");
            cliStatus = CLI_STATUS_ERROR_PRINTED;
        }
    }
    else
    {
        fprintf( &(PtrSessionInfo->OutFileHandle), "Enter SPI Core Num 0 - %d\r\n",
                (SPI_CORE_MAX -1));
        cliStatus = CLI_STATUS_ERROR_PRINTED;
    }
    return cliStatus;
}


/**
 *
 * @Name:   cliSpiDeviceErase()
 *
 * @Description:    This CLI API erase data from SPI device
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliSpiDeviceErase( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    U32  numBytesToRead;
    S32  retVal;
    U8  invalidChar;
    U32  chipselect, spiCoreNum, maxCS;
    U32  startOffset;
    HALI_FLASH_STATUS status;

    /* Get spiCoreNum to select the SPI Core. */
    retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%d%c",
                    &spiCoreNum, &invalidChar);
    if((retVal == 1) && (spiCoreNum < SPI_CORE_MAX ) )
    {
        maxCS = haliSpiFindMaxCS(spiCoreNum);
        /* Get chipselect to select the SPI device. */
        retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                        &chipselect, &invalidChar);
        if((retVal == 1) && (chipselect < maxCS) )
        {
            if (spiCoreNum == 0 && chipselect == 0)
            {
                fprintf( &(PtrSessionInfo->OutFileHandle), "Enter ChipSelect 1-%d for SPI0\r\n", maxCS-1);
                return CLI_STATUS_ERROR_PRINTED;
            }
            /* Get Start Offset */
            retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[3], "%x%c",
                            &startOffset, &invalidChar);
            if (retVal == 1)
            {
                /* Get Number of Bytes to Write. */
                retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[4], "%x%c",
                                &numBytesToRead, &invalidChar);
                if( (retVal == 1) && (numBytesToRead > 0))
                {
                    if(( status = haliSpiDeviceErase( spiCoreNum,
                                                      (U16)chipselect,
                                                      startOffset,
                                                      numBytesToRead)) != HALI_FLASH_SUCCESS )
                    {
                        if(status == HALI_FLASH_INVALID_OFFSET)
                        {
                            fprintf( &(PtrSessionInfo->OutFileHandle),
                                     "Invalid Offset = 0x%x\r\n", startOffset );
                            cliStatus = CLI_STATUS_ERROR_PRINTED;
                        }
                        else if(status == HALI_FLASH_INVALID_LENGTH)
                        {
                            fprintf( &(PtrSessionInfo->OutFileHandle),
                                     "Invalid Number of Bytes = 0x%x\r\n", numBytesToRead );
                            cliStatus = CLI_STATUS_ERROR_PRINTED;
                        }
                        else if(status == HALI_FLASH_NOT_PRESENT)
                        {
                            fprintf( &(PtrSessionInfo->OutFileHandle),
                                     "SPI device at SPI%d CS %d not initialized or not present\r\n",spiCoreNum, chipselect );
                            cliStatus = CLI_STATUS_ERROR_PRINTED;
                        }
                        else
                        {
                            fprintf( &(PtrSessionInfo->OutFileHandle),
                                     "Failed to clear SPI device, Status %d\r\n", status );
                            cliStatus = CLI_STATUS_FAILED;
                        }
                    }
                    else
                    {
                        fprintf( &(PtrSessionInfo->OutFileHandle),
                                 "Cleared SPI device Successfully\r\n\n"
                                 " Offset:0x%x Size 0x%x\r\n\n",
                                 startOffset, numBytesToRead );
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
            fprintf( &(PtrSessionInfo->OutFileHandle), "Enter Valid ChipSelect\r\n");
            cliStatus = CLI_STATUS_ERROR_PRINTED;
        }
    }
    else
    {
        fprintf( &(PtrSessionInfo->OutFileHandle), "Enter SPI Core Num 0 - %d\r\n",
                (SPI_CORE_MAX -1));
        cliStatus = CLI_STATUS_ERROR_PRINTED;
    }
    return cliStatus;
}


/**
 *
 * @Name:   cliDisplayTraps()
 *
 * @Description: This function displays valid address trap and ID trap registers for each station
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliDisplayTraps(PTR_CLI_SESSION_INFO PtrSessionInfo)
{
    U8  stn;
    U16 startAddrTrapIdx, secTblRefCount;
    PMG_ADDR_TRAP_INFO addrTrapInfoEntry = {0};
    PMG_ID_TRAP_INFO idTrapInfoEntry = {0};

    if( pmgiGetOperatingMode() == PMG_SW_MODE_SMART_SWITCH )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "%s\r\n"
                "Stn  Port  Index OutBound_H  OutBound_L  OutBound_C  InBound_H  InBound_L  InBound_REQ  InBoundMask_H  InBoundMask_L  InBound_REQMask  Traps_By\r\n"
                "%s\r\n",
                gPtrCliPrintHeader, gPtrCliPrintHeader);

        // Loop and display address trap registers
        for (stn = 0; stn < PMG_MAX_STN; stn++)
        {
            startAddrTrapIdx = 0;

            // While valid address trap HW index is found, read address trap registers and display those registers
            while (pmgiQueryNextAddrTrapIndex( stn, startAddrTrapIdx, &addrTrapInfoEntry) == PMG_STATUS_SUCCESS)
            {
                // addrTrapInfoEntry's station and AddrTrapIdx continas the next active index
                pmgiReadAddressTrapInfo(addrTrapInfoEntry.Station, addrTrapInfoEntry.AddrTrapIndex, &addrTrapInfoEntry);

                /*
                 * DCSG01288023 HW erratum CAM vld bit from 0xE000 or 0xE010 may not be correct.
                 * Higher entries from 512 to 1023 might reflects valid bit from lower CAM entries instead
                 * Firmware has no logic based on valid bit, but mask on those bits for Coredump since
                 * this CAM entry is active per Firmware tracking
                 */
                addrTrapInfoEntry.InBoundLow |= (1 << 4);
                addrTrapInfoEntry.InBoundMaskLow |= (1 << 4);

                fprintf(&(PtrSessionInfo->OutFileHandle),
                        " %02X   %02X   %04X  %08X    %08X    %08X    %08X   %08X   %08X     %08X       %08X       %08X",
                        addrTrapInfoEntry.Station,
                        (addrTrapInfoEntry.Station * PMG_MAX_STNPORT) + (addrTrapInfoEntry.InBoundLow & (0xF)), // Inbound U64 - Station port in [3:0]
                        addrTrapInfoEntry.AddrTrapIndex,
                        addrTrapInfoEntry.OutBoundHigh,
                        addrTrapInfoEntry.OutBoundLow,
                        addrTrapInfoEntry.OutBoundAddrCtrl,
                        addrTrapInfoEntry.InBoundHigh,
                        addrTrapInfoEntry.InBoundLow,
                        addrTrapInfoEntry.InBoundRequesterId,
                        addrTrapInfoEntry.InBoundMaskHigh,
                        addrTrapInfoEntry.InBoundMaskLow,
                        addrTrapInfoEntry.InBoundRequesterIdMask);
                fprintf(&(PtrSessionInfo->OutFileHandle), "         %s\r\n",
                        (addrTrapInfoEntry.TrapSource == PMG_ADDRESS_TRAP_SOURCE_SRIOV) ? "[SRIOV]" :
                        (addrTrapInfoEntry.TrapSource == PMG_ADDRESS_TRAP_SOURCE_P2P) ? "[P2P]" :
                        ((addrTrapInfoEntry.TrapSource == PMG_ADDRESS_TRAP_SOURCE_USER) && (addrTrapInfoEntry.AutoDelete)) ? "[USER_A]" :
                        (addrTrapInfoEntry.TrapSource == PMG_ADDRESS_TRAP_SOURCE_USER) ? "[USER]":"[EP]");

                // Move to the next addrTrapIndex to query
                startAddrTrapIdx = addrTrapInfoEntry.AddrTrapIndex + 1;
            }
        }

        fprintf(&(PtrSessionInfo->OutFileHandle),
                "%s\r\n"
                "Stn  Bus Domain  BusGrp  SecTableIndex  SecTableRegVal  SecTableRefCount\r\n"
                "%s\r\n",
                gPtrCliPrintHeader, gPtrCliPrintHeader);

        // Loop and display ID trap registers
        for (stn = 0; stn < PMG_MAX_STN; stn++)
        {
            // Set starting station and secondary table index to query
            idTrapInfoEntry.Station = stn;
            idTrapInfoEntry.SecTableIndex = 0;
            secTblRefCount = 0;

            // While SecTableIndex is found to be valid continue to display ID trap registers
            while (pmgiQueryNextIdTrapInfo(&idTrapInfoEntry, &secTblRefCount) == PMG_STATUS_SUCCESS)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        " %02X  %02X  %02X      %02X      %08X       %08X        %04X\r\n",
                        idTrapInfoEntry.Station,
                        idTrapInfoEntry.DevBus,
                        idTrapInfoEntry.FabDomain,
                        idTrapInfoEntry.DevBusGrp,
                        idTrapInfoEntry.SecTableIndex,
                        idTrapInfoEntry.SecTableRegVal,
                        secTblRefCount);

                // Move to the next secondary table index to query
                idTrapInfoEntry.SecTableIndex += 1;
            }
        }
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nAddress & ID Traps are not supported in BSW mode\r\n\n");
    }

    return CLI_STATUS_SUCCESS;
}


/**
 *
 * @Name:   cliShowDlutTbl()
 *
 * @Description:    This CLI API displays DLUT table from HW regs
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @return result of command execution.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
CLI_STATUS cliShowDlutTbl(PTR_CLI_SESSION_INFO PtrSessionInfo)
{
    PMG_STATUS status;
    U32 length;
    U32 offset;
    U32 stn;
    U8  invalidChar;
    U32 idx;
    U32 remainder;
    U32 regIdx;
    U16 maxRegPerBuffer;
    U32 buffer[CLI_DLUT_BUFFER_SIZE];
    PMG_BITMASK_T(stnBitMask, PMG_MAX_STN);
    PMG_PORT_MASK_T(portMask);
    PMG_SWITCH_PROP swProp;

    // check switch mode
    if( pmgiGetOperatingMode() != PMG_SW_MODE_SMART_SWITCH )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nDLUT is not supported in BSW mode\r\n\n");
        return CLI_STATUS_SUCCESS;
    }

    // get fabric port mask
    status = pmgiGetPortMask(PMG_PORT_MASK_FILTER_FABRIC, portMask);
    if (status == PMG_STATUS_SUCCESS)
    {
        if (PMG_PORT_MASK_TEST_ANY(portMask) == FALSE)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "\r\n - No fabric port enabled -\r\n");
            return CLI_STATUS_INFO_NOT_AVAILABLE;
        }
    }
    else
    {
        /* unable to acquire port mask for Fabric port, abort */
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nERROR: There was a problem locating Fabric port\r\n");
        return CLI_STATUS_INFO_NOT_AVAILABLE;
    }

    // retrieve switch properties
    status = pmgiQuerySwitchProp( &swProp );
    if( status != PMG_STATUS_SUCCESS )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "ERROR: Failed to get switch properties, status=%02d\r\n", status);
        return CLI_STATUS_FAILED;
    }

    /* Parse command arguments */
    if (PtrSessionInfo->TokenInCmdRcd > 2)
    {
        return CLI_STATUS_INVALID_SYNTAX;
    }
    else if (PtrSessionInfo->TokenInCmdRcd == 2)
    {
        PMG_BITMASK_CLEAR_ALL(stnBitMask);

        if (sscanf((const char *)PtrSessionInfo->PtrCmdParams[1],
                   "%d%c", &stn, &invalidChar) == 1)
        {
            /* look for station parameter */
            if (stn < PMG_MAX_STN)
            {
                PMG_BITMASK_SET(stnBitMask, stn);
            }
            else
            {
                /* station already specified or invalid */
                return CLI_STATUS_INVALID_PARAMETER;
            }
        }
        else
        {
            return CLI_STATUS_INVALID_SYNTAX;
        }
    }
    else
    {
        /* no station specified, select all */
        PMG_BITMASK_SET_ALL(stnBitMask);
    }

    fprintf(
        &(PtrSessionInfo->OutFileHandle),
        "\r\n"
        "-------------------------\r\n"
        "DLUT REGISTER DETAILS\r\n"
        "-------------------------\r\n" );

    maxRegPerBuffer = BYTES_TO_DWORDS(sizeof(buffer));

    for (stn = 0; stn < PMG_MAX_STN; ++stn)
    {
        if (!PMG_BITMASK_TEST(stnBitMask, stn))
        {
            continue;
        }

        // skip if station is disabled
        if( swProp.Stn[stn].Config == PMG_ATLAS_STN_CFG_DISABLED )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "Station %02d -  (DISABLED)\r\n", stn);
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n", gPtrCliPrintHeader);
            continue;
        }

        /*
         * Retrieve the DLUT choice tbl from the HW
         * but first figure out its offset
         */
        status = pmgiQueryDLUTregOffset(stn, DLUT_REG_TYPE_CHOICE, &offset);
        if (status != PMG_STATUS_SUCCESS)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "\r\nERROR: There was a problem determining the DLUT choice register offset\r\n");
            return CLI_STATUS_FAILED;
        }

        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nStation %02d\r\n"
                "-----------------\r\n"
                "Choice Registers\r\n"
                "-----------------\r\n",
                stn);

        regIdx = 0;
        length = PMG_DLUT_CHOICE_REG_DW_COUNT;
        haliAssert((length <= CLI_DLUT_BUFFER_SIZE), FAULT_CODE_BUG);

        status = pmgiQueryDLUTreg(offset, length, buffer);
        if (status != PMG_STATUS_SUCCESS)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "\r\nERROR: There was a problem reading the DLUT choice register\r\n");
            return CLI_STATUS_FAILED;
        }

        for (idx = 0; idx < length; ++idx, ++regIdx)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    " %02d    %08Xh\r\n",
                    regIdx,
                    buffer[idx]);
        }

        /* ... now handle the domain tbl */
        regIdx = 0;
        remainder = PMG_DLUT_DOMAIN_REG_DW_COUNT;

        status = pmgiQueryDLUTregOffset(stn, DLUT_REG_TYPE_DOMAIN, &offset);
        if (status != PMG_STATUS_SUCCESS)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "\r\nERROR: There was a problem reading the DLUT domain register offset\r\n");
            return CLI_STATUS_FAILED;
        }

        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nDomain Registers\r\n"
                "%s",
                gPtrCliPrintHeader);
        do
        {
            length = MIN(remainder, maxRegPerBuffer);
            status = pmgiQueryDLUTreg(offset, length, buffer);
            if (status != HALI_COREDUMP_STATUS_SUCCESS)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\nERROR: There was a problem reading the DLUT domain registers\r\n");
                return CLI_STATUS_FAILED;
            }

            offset += DWORDS_TO_BYTES( length );
            remainder -= length;

            for (idx = 0; idx < length; ++idx, ++regIdx)
            {
                /* display up to 8 entries per line
                 * so insert newline and label every 8 datum */
                if ((regIdx % 8) == 0)
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "\r\n %02X: ", regIdx);
                }
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "%08X ", buffer[idx]);
            }

            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
        } while (remainder != 0);

        fprintf(&(PtrSessionInfo->OutFileHandle),
                "%s\r\n", gPtrCliPrintHeader);
    }

    return CLI_STATUS_SUCCESS;
}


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
CLI_STATUS cliAddrTrap( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    int                      retVal = 0;
    char                     invalidChar;
    U32                      station, addrTrapIdx;
    CLI_STATUS               cliStatus = CLI_STATUS_SUCCESS;
    SM_API_INTF_CMD_REQ      smApiIntfCmdReq = {0};
    UL64                     temp;

    if( pmgiGetOperatingMode() != PMG_SW_MODE_SMART_SWITCH )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\naddrtrap is not supported in BSW mode\r\n\r\n");
        return CLI_STATUS_SUCCESS;
    }

    smApiIntfCmdReq.CliDebug = TRUE;

    // No transport header needed for CLI
    smApiIntfCmdReq.TransRspHdrLenBytes = smApiIntfCmdReq.TransMaxPayloadBytes = 0;
    smApiIntfCmdReq.smApiSendRspCbFunc = NULL;
    smApiIntfCmdReq.Context = 0;

    /* Check for minimum number of parameters */
    if ( PtrSessionInfo->TokenInCmdRcd > 1 )
    {
        if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "query") == 0)
        {
            PTR_SMAPI_QUERY_ADDRTRAP_REQ  ptrAddrTrapQueryReq  = NULL;

            if (PtrSessionInfo->TokenInCmdRcd != 4)
            {
                return CLI_STATUS_INVALID_PARAM_NUM;
            }

            ptrAddrTrapQueryReq =
                (SMAPI_QUERY_ADDRTRAP_REQ*)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_QUERY_ADDRTRAP_REQ));

            if ( ptrAddrTrapQueryReq == NULL )
            {
                return CLI_STATUS_INSUFF_MEM;
            }

            memset(ptrAddrTrapQueryReq, 0, sizeof(SMAPI_QUERY_ADDRTRAP_REQ));


            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                     "%d%c", &station, &invalidChar);
            if ( (retVal != 1) || (station >= PMG_MAX_STN))
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
                     "%x%c", &addrTrapIdx, &invalidChar);
            if ( retVal != 1)
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            ptrAddrTrapQueryReq->Station = (U8)station;
            ptrAddrTrapQueryReq->AddrTrapIdx = (U16)addrTrapIdx;

            fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\n addrtrap query Parameters Station %d AddrTrapIdx 0x%x\r\n",
                        ptrAddrTrapQueryReq->Station, ptrAddrTrapQueryReq->AddrTrapIdx);

            // Set SM_API command specific field
            smApiIntfCmdReq.CmdId = SMAPI_CMD_QUERY_ADDRTRAP;
            smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_QUERY_ADDRTRAP_REQ);
            smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrAddrTrapQueryReq);

            haliFree(ptrAddrTrapQueryReq);
        }
        else if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "add") == 0)
        {
            U32 destGblBus, destDomain;
            U32 powOfTwoSize, targetPort;
            PTR_SMAPI_ADD_ADDRTRAP_REQ  ptrAddrTrapAddReq = NULL;

            if (PtrSessionInfo->TokenInCmdRcd != 9)
            {
                return CLI_STATUS_INVALID_PARAM_NUM;
            }

            ptrAddrTrapAddReq = (PTR_SMAPI_ADD_ADDRTRAP_REQ)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_ADD_ADDRTRAP_REQ));

            if ( ptrAddrTrapAddReq == NULL )
            {
                return CLI_STATUS_INSUFF_MEM;
            }

            memset(ptrAddrTrapAddReq, 0, sizeof(SMAPI_ADD_ADDRTRAP_REQ));

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                     "%llx%c", &temp, &invalidChar);
            if ( retVal != 1 )
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }
            ptrAddrTrapAddReq->HostAddr.high32 = PMG_64_HIGH_32(temp);
            ptrAddrTrapAddReq->HostAddr.low32 = PMG_64_LOW_32(temp);

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
                     "%llx%c", &temp, &invalidChar);
            if ( retVal != 1 )
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }
            ptrAddrTrapAddReq->GblAddr.high32 = PMG_64_HIGH_32(temp);
            ptrAddrTrapAddReq->GblAddr.low32 = PMG_64_LOW_32(temp);

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[4],
                     "%x%c", &powOfTwoSize, &invalidChar);
            if ( retVal != 1 )
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }
            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[5],
                     "%x%c", &destGblBus, &invalidChar);
            if ( (retVal != 1) || (destGblBus >= PCI_MAX_BUS_COUNT))
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }
            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[6],
                     "%x%c", &destDomain, &invalidChar);
            if ( (retVal != 1) || (destDomain > PMG_MAX_DOMAIN))
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }
            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[7],
                     "%x%c", (U32*)&ptrAddrTrapAddReq->Flags, &invalidChar);
            if ( retVal != 1 )
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }
            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[8],
                     "%x%c", &targetPort, &invalidChar);
            if ( (retVal != 1) || (targetPort >= PMG_MAX_PORT) )
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            ptrAddrTrapAddReq->PowOfTwoTrapSize = (U8)powOfTwoSize;
            ptrAddrTrapAddReq->DestGblBus = (U8)destGblBus;
            ptrAddrTrapAddReq->DestDomain = (U8)destDomain;
            ptrAddrTrapAddReq->AddrTrapPort = (U16)targetPort;

            fprintf(&(PtrSessionInfo->OutFileHandle),
                    " addrtrap add Parameters\r\n"
                    "-------------------------------\r\n");
            fprintf(&(PtrSessionInfo->OutFileHandle),
                      "HostAddr 0x%08x'%08x GblAddr 0x%08x'%08x PowOfTwoSize 0x%x\r\n",
                      ptrAddrTrapAddReq->HostAddr.high32,
                      ptrAddrTrapAddReq->HostAddr.low32,
                      ptrAddrTrapAddReq->GblAddr.high32,
                      ptrAddrTrapAddReq->GblAddr.low32,
                      ptrAddrTrapAddReq->PowOfTwoTrapSize);
            fprintf(&(PtrSessionInfo->OutFileHandle),
                      "DestGblBus 0x%02X DestDomain 0x%02X Flags 0x%x TargetPort 0x%02X\r\n",
                      ptrAddrTrapAddReq->DestGblBus,
                      ptrAddrTrapAddReq->DestDomain,
                      ptrAddrTrapAddReq->Flags,
                      ptrAddrTrapAddReq->AddrTrapPort);

            // Set SM_API command specific field
            smApiIntfCmdReq.CmdId = SMAPI_CMD_ADD_ADDRTRAP;
            smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_ADD_ADDRTRAP_REQ);
            smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrAddrTrapAddReq);

            haliFree(ptrAddrTrapAddReq);

        }
        else if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "delete") == 0)
        {
            PTR_SMAPI_DELETE_ADDRTRAP_REQ ptrAddrTrapDelReq = NULL;

            if (PtrSessionInfo->TokenInCmdRcd != 4)
            {
                return CLI_STATUS_INVALID_PARAM_NUM;
            }

            ptrAddrTrapDelReq = (PTR_SMAPI_DELETE_ADDRTRAP_REQ)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_DELETE_ADDRTRAP_REQ));

            if ( ptrAddrTrapDelReq == NULL )
            {
                return CLI_STATUS_INSUFF_MEM;
            }

            memset(ptrAddrTrapDelReq, 0, sizeof(SMAPI_DELETE_ADDRTRAP_REQ));
            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                     "%d%c", &station, &invalidChar);
            if ( (retVal != 1) || (station >= PMG_MAX_STN))
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }
            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
                     "%x%c", &addrTrapIdx, &invalidChar);
            if ( retVal != 1 )
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            ptrAddrTrapDelReq->Station = (U8)station;
            ptrAddrTrapDelReq->AddrTrapIdx = (U16)addrTrapIdx;

            fprintf(&(PtrSessionInfo->OutFileHandle),
                    " addrtrap delete Parameters\r\n"
                    "-------------------------------\r\n");
            fprintf(&(PtrSessionInfo->OutFileHandle),
                      "station %d addrTrapIndex 0x%x\r\n",
                      ptrAddrTrapDelReq->Station,
                      ptrAddrTrapDelReq->AddrTrapIdx);

            // Set SM_API command specific field
            smApiIntfCmdReq.CmdId = SMAPI_CMD_DELETE_ADDRTRAP;
            smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_DELETE_ADDRTRAP_REQ);
            smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrAddrTrapDelReq);

            haliFree(ptrAddrTrapDelReq);
        }
        else
        {
             fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help addrtrap\r\n");
             return CLI_STATUS_INVALID_SYNTAX;
        }
    }
    else
    {
         fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help addrtrap\r\n");
         return CLI_STATUS_INVALID_PARAM_NUM;
    }

    return cliStatus;
}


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
CLI_STATUS cliAddrTrapEx( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    int                      retVal = 0;
    char                     invalidChar;
    U32                      station, addrTrapIdx, flag;
    CLI_STATUS               cliStatus = CLI_STATUS_SUCCESS;
    SM_API_INTF_CMD_REQ      smApiIntfCmdReq = {0};
    UL64                     temp;

    if( pmgiGetOperatingMode() != PMG_SW_MODE_SMART_SWITCH )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\naddrtrap is not supported in BSW mode\r\n\r\n");
        return CLI_STATUS_SUCCESS;
    }

    smApiIntfCmdReq.CliDebug = TRUE;

    // No transport header needed for CLI
    smApiIntfCmdReq.TransRspHdrLenBytes = smApiIntfCmdReq.TransMaxPayloadBytes = 0;
    smApiIntfCmdReq.smApiSendRspCbFunc = NULL;
    smApiIntfCmdReq.Context = 0;

    /* Check for minimum number of parameters */
    if ( PtrSessionInfo->TokenInCmdRcd > 1 )
    {
        if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "query") == 0)
        {
            SMAPI_QUERY_ADDRTRAP_REQ_EX *ptrAddrTrapQueryReq  = NULL;

            if (PtrSessionInfo->TokenInCmdRcd != 5)
            {
                return CLI_STATUS_INVALID_PARAM_NUM;
            }

            ptrAddrTrapQueryReq =
                (SMAPI_QUERY_ADDRTRAP_REQ_EX*)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_QUERY_ADDRTRAP_REQ_EX));

            if ( ptrAddrTrapQueryReq == NULL )
            {
                return CLI_STATUS_INSUFF_MEM;
            }

            memset(ptrAddrTrapQueryReq, 0, sizeof(SMAPI_QUERY_ADDRTRAP_REQ_EX));


            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                     "%d%c", &station, &invalidChar);
            if ( (retVal != 1) || (station >= PMG_MAX_STN))
            {
                haliFree(ptrAddrTrapQueryReq);
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
                     "%x%c", &flag, &invalidChar);
            if ( retVal != 1)
            {
                haliFree(ptrAddrTrapQueryReq);
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[4],
                     "%x%c", &addrTrapIdx, &invalidChar);
            if ( retVal != 1)
            {
                haliFree(ptrAddrTrapQueryReq);
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            ptrAddrTrapQueryReq->Station = (U8)station;
            ptrAddrTrapQueryReq->Flag = (U8)flag;
            ptrAddrTrapQueryReq->AddrTrapIdx = (U16)addrTrapIdx;

            fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\n addrtrap query Parameters Station %d Flag 0x%x AddrTrapIdx 0x%x\r\n",
                        ptrAddrTrapQueryReq->Station, ptrAddrTrapQueryReq->Flag, ptrAddrTrapQueryReq->AddrTrapIdx);

            // Set SM_API command specific field
            smApiIntfCmdReq.CmdId = SMAPI_CMD_QUERY_ADDRTRAP_EX;
            smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_QUERY_ADDRTRAP_REQ_EX);
            smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrAddrTrapQueryReq);

            haliFree(ptrAddrTrapQueryReq);
        }
        else if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "add") == 0)
        {
            U32 destGblBus, destDomain;
            U32 powOfTwoSize, targetPort;
            U32 reqId, reqIdMask;
            PTR_SMAPI_ADD_ADDRTRAP_REQ_EX ptrAddrTrapAddReq = NULL;

            if (PtrSessionInfo->TokenInCmdRcd != 11)
            {
                return CLI_STATUS_INVALID_PARAM_NUM;
            }

            ptrAddrTrapAddReq = (PTR_SMAPI_ADD_ADDRTRAP_REQ_EX)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_ADD_ADDRTRAP_REQ_EX));

            if ( ptrAddrTrapAddReq == NULL )
            {
                return CLI_STATUS_INSUFF_MEM;
            }

            memset(ptrAddrTrapAddReq, 0, sizeof(SMAPI_ADD_ADDRTRAP_REQ_EX));

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                     "%llx%c", &temp, &invalidChar);
            if ( retVal != 1 )
            {
                haliFree(ptrAddrTrapAddReq);
                return( CLI_STATUS_INVALID_PARAMETER );
            }
            ptrAddrTrapAddReq->HostAddr.high32 = PMG_64_HIGH_32(temp);
            ptrAddrTrapAddReq->HostAddr.low32 = PMG_64_LOW_32(temp);

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
                     "%llx%c", &temp, &invalidChar);
            if ( retVal != 1 )
            {
                haliFree(ptrAddrTrapAddReq);
                return( CLI_STATUS_INVALID_PARAMETER );
            }
            ptrAddrTrapAddReq->GblAddr.high32 = PMG_64_HIGH_32(temp);
            ptrAddrTrapAddReq->GblAddr.low32 = PMG_64_LOW_32(temp);

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[4],
                     "%x%c", &powOfTwoSize, &invalidChar);
            if ( retVal != 1 )
            {
                haliFree(ptrAddrTrapAddReq);
                return( CLI_STATUS_INVALID_PARAMETER );
            }
            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[5],
                     "%x%c", &destGblBus, &invalidChar);
            if ( (retVal != 1) || (destGblBus >= PCI_MAX_BUS_COUNT))
            {
                haliFree(ptrAddrTrapAddReq);
                return( CLI_STATUS_INVALID_PARAMETER );
            }
            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[6],
                     "%x%c", &destDomain, &invalidChar);
            if ( (retVal != 1) || (destDomain > PMG_MAX_DOMAIN))
            {
                haliFree(ptrAddrTrapAddReq);
                return( CLI_STATUS_INVALID_PARAMETER );
            }
            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[7],
                     "%x%c", (U32*)&ptrAddrTrapAddReq->Flags, &invalidChar);
            if ( retVal != 1 )
            {
                haliFree(ptrAddrTrapAddReq);
                return( CLI_STATUS_INVALID_PARAMETER );
            }
            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[8],
                     "%x%c", &targetPort, &invalidChar);
            if ( (retVal != 1) || (targetPort >= PMG_MAX_PORT) )
            {
                haliFree(ptrAddrTrapAddReq);
                return( CLI_STATUS_INVALID_PARAMETER );
            }
            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[9],
                     "%x%c", &reqId, &invalidChar);
            if ( retVal != 1 )
            {
                haliFree(ptrAddrTrapAddReq);
                return( CLI_STATUS_INVALID_PARAMETER );
            }
            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[10],
                     "%x%c", &reqIdMask, &invalidChar);
            if ( retVal != 1 )
            {
                haliFree(ptrAddrTrapAddReq);
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            ptrAddrTrapAddReq->PowOfTwoTrapSize = (U8)powOfTwoSize;
            ptrAddrTrapAddReq->DestGblBus = (U8)destGblBus;
            ptrAddrTrapAddReq->DestDomain = (U8)destDomain;
            ptrAddrTrapAddReq->AddrTrapPort = (U16)targetPort;
            ptrAddrTrapAddReq->ReqId = reqId;
            ptrAddrTrapAddReq->ReqIdMask = reqIdMask;

            fprintf(&(PtrSessionInfo->OutFileHandle),
                    " addrtrap add Parameters\r\n"
                    "-------------------------------\r\n");
            fprintf(&(PtrSessionInfo->OutFileHandle),
                      "HostAddr 0x%08x'%08x GblAddr 0x%08x'%08x PowOfTwoSize 0x%x DestGblBus 0x%02X DestDomain 0x%02X\r\n",
                      ptrAddrTrapAddReq->HostAddr.high32,
                      ptrAddrTrapAddReq->HostAddr.low32,
                      ptrAddrTrapAddReq->GblAddr.high32,
                      ptrAddrTrapAddReq->GblAddr.low32,
                      ptrAddrTrapAddReq->PowOfTwoTrapSize,
                      ptrAddrTrapAddReq->DestGblBus,
                      ptrAddrTrapAddReq->DestDomain);
            fprintf(&(PtrSessionInfo->OutFileHandle),
                      "Flags 0x%x TargetPort 0x%02X ReqId 0x%08X ReqIdMask 0x%08X\r\n",
                      ptrAddrTrapAddReq->Flags,
                      ptrAddrTrapAddReq->AddrTrapPort,
                      ptrAddrTrapAddReq->ReqId,
                      ptrAddrTrapAddReq->ReqIdMask);

            // Set SM_API command specific field
            smApiIntfCmdReq.CmdId = SMAPI_CMD_ADD_ADDRTRAP_EX;
            smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_ADD_ADDRTRAP_REQ_EX);
            smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrAddrTrapAddReq);

            haliFree(ptrAddrTrapAddReq);

        }
        else
        {
             fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help addrtrapex\r\n");
             return CLI_STATUS_INVALID_SYNTAX;
        }
    }
    else
    {
         fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help addrtrapex\r\n");
         return CLI_STATUS_INVALID_PARAM_NUM;
    }

    return cliStatus;
}


/**
 *
 * @Name:   cliGetPortPcieCapAccess()
 *
 * @Description:    This command supports reading and writing of PCIe
 *                  capabilities of ports
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS               The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM     Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid parameter passed
 * @retval CLI_STATUS_INSUFF_MEM            Insufficient memory for
 *                                          allocation
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliGetPortPcieCapAccess( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    int                             retVal = 0;
    char                            invalidChar;
    U8                              portNum;
    U32                             isWrite;
    U32                             isExtendedCap;
    U8                              byteEnable;
    U16                             offset;
    U16                             pcieCapId;
    U32                             writeData;
    CLI_STATUS                      cliStatus = CLI_STATUS_SUCCESS;
    SM_API_INTF_CMD_REQ             smApiIntfCmdReq = {0};
    PTR_SMAPI_PCIE_CAP_ACCESS_REQ  ptrPcieCapAccessReq;

    /* Check for minimum number of parameters */
    if(PtrSessionInfo->TokenInCmdRcd != 8)
    {
        return CLI_STATUS_INVALID_PARAM_NUM;
    }

    /* Read DS port number */
    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[1],
                "%hhu%c", &portNum, &invalidChar);
    if(retVal != 1)
    {
        return( CLI_STATUS_INVALID_PARAMETER );
    }

    /* Check the access type requested. Read = 0, Write = 1 */
    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                "%d%c", &isWrite, &invalidChar);
    if( retVal != 1)
    {
        return( CLI_STATUS_INVALID_PARAMETER );
    }

    /* Check the capability type
     * 0 = PCIe Capability Structure ID
     * 1 = Extended PCIe Capability Structure ID
     */
    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
                "%d%c", &isExtendedCap, &invalidChar);
    if( retVal != 1)
    {
        return( CLI_STATUS_INVALID_PARAMETER );
    }

    /* Get the PCIe capability Id or PCIe extended capability Id*/
    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[4],
                "%hx%c", &pcieCapId, &invalidChar);
    if( retVal != 1)
    {
        return( CLI_STATUS_INVALID_PARAMETER );
    }

    /* Get the bitmap indicating the enabled bytes in a Dword*/
    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[5],
                "%hhx%c", &byteEnable, &invalidChar);
    if( retVal != 1)
    {
        return( CLI_STATUS_INVALID_PARAMETER );
    }

    /* Get the offset for read/write*/
    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[6],
                "%hx%c", &offset, &invalidChar);
    if( retVal != 1)
    {
        return( CLI_STATUS_INVALID_PARAMETER );
    }

    /* Get data to write to a given offset. Only applicable when isWrite=1 */
    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[7],
                "%x%c", &writeData, &invalidChar);
    if( retVal != 1)
    {
        return( CLI_STATUS_INVALID_PARAMETER );
    }

    ptrPcieCapAccessReq =
        (SMAPI_PCIE_CAP_ACCESS_REQ*)haliCalloc( HALI_MEMORY_ID_IMEM,
                                                 1,
                                                 sizeof(SMAPI_PCIE_CAP_ACCESS_REQ) );
    if( ptrPcieCapAccessReq == NULL )
    {
        return CLI_STATUS_INSUFF_MEM;
    }

    ptrPcieCapAccessReq->PortNum        = portNum;
    ptrPcieCapAccessReq->IsWrite        = ( isWrite == 1 ) ? 1 : 0;
    ptrPcieCapAccessReq->IsExtendedCap  = ( isExtendedCap == 1 ) ? 1 : 0;
    ptrPcieCapAccessReq->PcieCapId      = pcieCapId;
    ptrPcieCapAccessReq->ByteEnable     = byteEnable & 0xF;
    ptrPcieCapAccessReq->Offset         = offset;
    ptrPcieCapAccessReq->WriteData      = writeData;


    fprintf( &(PtrSessionInfo->OutFileHandle),
                "\r\nMocking DS port PCIe Capability Access SM_API Request via CLI\r\n"
                "PortNum=%d, IsWrite=0x%x, IsExtendedCap=0x%x,\r\n"
                "PcieCapId=0x%x ByteEnable=0x%x, Offset=0x%x, WriteData=0x%x\r\n",
                ptrPcieCapAccessReq->PortNum, ptrPcieCapAccessReq->IsWrite,
                ptrPcieCapAccessReq->IsExtendedCap, ptrPcieCapAccessReq->PcieCapId,
                ptrPcieCapAccessReq->ByteEnable, ptrPcieCapAccessReq->Offset,
                ptrPcieCapAccessReq->WriteData );

    // Set SM_API command specific field
    smApiIntfCmdReq.CmdId = SMAPI_CMD_PCIE_CAP_ACCESS;
    smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_PCIE_CAP_ACCESS_REQ);
    smApiIntfCmdReq.CliDebug = TRUE;

    // No transport header needed for CLI
    smApiIntfCmdReq.TransRspHdrLenBytes = smApiIntfCmdReq.TransMaxPayloadBytes = 0;
    smApiIntfCmdReq.smApiSendRspCbFunc = NULL;
    smApiIntfCmdReq.Context = NULL;

    smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrPcieCapAccessReq);
    haliFree(ptrPcieCapAccessReq);

    return cliStatus;
}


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
CLI_STATUS cliIdTrap( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    int                      retVal = 0;
    char                     invalidChar;
    U32                      station, idTrapIdx;
    CLI_STATUS               cliStatus = CLI_STATUS_SUCCESS;
    SM_API_INTF_CMD_REQ      smApiIntfCmdReq = {0};

    if( pmgiGetOperatingMode() != PMG_SW_MODE_SMART_SWITCH )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nidtrap is not supported in BSW mode\r\n\r\n");
        return CLI_STATUS_SUCCESS;
    }

    smApiIntfCmdReq.CliDebug = TRUE;

    // No transport header needed for CLI
    smApiIntfCmdReq.TransRspHdrLenBytes = smApiIntfCmdReq.TransMaxPayloadBytes = 0;
    smApiIntfCmdReq.smApiSendRspCbFunc = NULL;
    smApiIntfCmdReq.Context = 0;

    /* Check for number of parameters */
    if ( PtrSessionInfo->TokenInCmdRcd == 4 )
    {
        if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "query") == 0)
        {
            PTR_SMAPI_QUERY_IDTRAP_REQ  ptrIdTrapQueryReq  = NULL;

            ptrIdTrapQueryReq =
                (SMAPI_QUERY_IDTRAP_REQ*)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_QUERY_IDTRAP_REQ));

            if ( ptrIdTrapQueryReq == NULL )
            {
                return CLI_STATUS_INSUFF_MEM;
            }

            memset(ptrIdTrapQueryReq, 0, sizeof(SMAPI_QUERY_IDTRAP_REQ));

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                     "%d%c", &station, &invalidChar);
            if ( (retVal != 1) || (station >= PMG_MAX_STN))
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nEntered %d station value.\r\n ", station);
                haliFree(ptrIdTrapQueryReq);
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
                     "%x%c", &idTrapIdx, &invalidChar);
            if (retVal != 1)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nEntered %d idx value.\r\n ", idTrapIdx);
                haliFree(ptrIdTrapQueryReq);
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            ptrIdTrapQueryReq->Station = (U8)station;
            ptrIdTrapQueryReq->IdTrapIdx = (U16)idTrapIdx;
            fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\n idtrap query Parameters Station %d IdTrapIdx %x\r\n",
                        ptrIdTrapQueryReq->Station, ptrIdTrapQueryReq->IdTrapIdx);

            // Set SM_API command specific field
            smApiIntfCmdReq.CmdId = SMAPI_CMD_QUERY_IDTRAP;
            smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_QUERY_IDTRAP_REQ);
            smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrIdTrapQueryReq);

            haliFree(ptrIdTrapQueryReq);
        }
        else
        {
             fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n Command not recognized. Try help idtrap.\r\n");
             return CLI_STATUS_INVALID_SYNTAX;
        }
    }
    else
    {
         fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nEntered %d params. Try help idtrap.\r\n ", PtrSessionInfo->TokenInCmdRcd);
         return CLI_STATUS_INVALID_PARAM_NUM;
    }

    return cliStatus;
}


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
CLI_STATUS cliChoiceDlut( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    int                           retVal = 0;
    char                          invalidChar;
    U32                           station;
    CLI_STATUS                    cliStatus = CLI_STATUS_SUCCESS;
    SM_API_INTF_CMD_REQ           smApiIntfCmdReq = {0};

    if( pmgiGetOperatingMode() != PMG_SW_MODE_SMART_SWITCH )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nchoicedlut is not supported in BSW mode\r\n\r\n");
        return CLI_STATUS_SUCCESS;
    }

    smApiIntfCmdReq.CliDebug = TRUE;

    // No transport header needed for CLI
    smApiIntfCmdReq.TransRspHdrLenBytes = smApiIntfCmdReq.TransMaxPayloadBytes = 0;
    smApiIntfCmdReq.smApiSendRspCbFunc = NULL;
    smApiIntfCmdReq.Context = NULL;

    /* Check for minimum number of parameters */
    if ( PtrSessionInfo->TokenInCmdRcd > 1 )
    {
        if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "query") == 0)
        {
            PTR_SMAPI_QUERY_CHOICE_DLUT_REQ ptrDlutQueryReq = NULL;

            if (PtrSessionInfo->TokenInCmdRcd != 3)
            {
                return CLI_STATUS_INVALID_PARAM_NUM;
            }

            ptrDlutQueryReq = (SMAPI_QUERY_CHOICE_DLUT_REQ*)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_QUERY_CHOICE_DLUT_REQ));

            if ( ptrDlutQueryReq == NULL )
            {
                return CLI_STATUS_INSUFF_MEM;
            }

            memset(ptrDlutQueryReq, 0, sizeof(SMAPI_QUERY_CHOICE_DLUT_REQ));

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                     "%d%c", (U32 *) &station, &invalidChar);
            if ( (retVal != 1) || (station >= PMG_MAX_STN))
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            ptrDlutQueryReq->Station = (U8)station;
            fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\n choicedlut query Parameters Station %02d Resp size %x\r\n", ptrDlutQueryReq->Station, sizeof(SMAPI_QUERY_CHOICE_DLUT_RESP));

            // Set SM_API command specific field
            smApiIntfCmdReq.CmdId = SMAPI_CMD_QUERY_CHOICE_DLUT;
            smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_QUERY_CHOICE_DLUT_REQ);
            smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrDlutQueryReq);

            haliFree(ptrDlutQueryReq);
        }
        else if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "choice") == 0)
        {
            U32 userChoiceIndex, fabPortNum;
            PTR_SMAPI_MODIFY_CHOICE_REQ ptrModifyChoiceReq = NULL;

            if (PtrSessionInfo->TokenInCmdRcd != 5)
            {
                return CLI_STATUS_INVALID_PARAM_NUM;
            }

            ptrModifyChoiceReq = (SMAPI_MODIFY_CHOICE_REQ*)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_MODIFY_CHOICE_REQ));

            if ( ptrModifyChoiceReq == NULL )
            {
                return CLI_STATUS_INSUFF_MEM;
            }

            memset(ptrModifyChoiceReq, 0, sizeof(SMAPI_MODIFY_CHOICE_REQ));

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                     "%d%c", &station, &invalidChar);
            if ( (retVal != 1) || (station >= PMG_MAX_STN))
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
                     "%d%c", &userChoiceIndex, &invalidChar);
            if ( retVal != 1 )
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[4],
                     "%d%c", &fabPortNum, &invalidChar);
            if ( (retVal != 1) || (fabPortNum >= PMG_MAX_PORT ))
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            ptrModifyChoiceReq->Station = (U8)station;
            ptrModifyChoiceReq->ChoiceIndex = (U8)userChoiceIndex;
            ptrModifyChoiceReq->FabPortNum = (U8)fabPortNum;

            fprintf(&(PtrSessionInfo->OutFileHandle),
                      "\r\n choicedlut modify choice Parameters station %02d userChoiceIndex %02d fabPortNum %03d\r\n",
                      ptrModifyChoiceReq->Station, ptrModifyChoiceReq->ChoiceIndex, ptrModifyChoiceReq->FabPortNum);


            // Set SM_API command specific field
            smApiIntfCmdReq.CmdId = SMAPI_CMD_MODIFY_CHOICE;
            smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_MODIFY_CHOICE_REQ);
            smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrModifyChoiceReq);

            haliFree(ptrModifyChoiceReq);
        }
        else if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "dlut") == 0)
        {
            U32 domainId, regVal;
            PTR_SMAPI_MODIFY_DLUT_REQ ptrModifyDlutReq = NULL;

            if (PtrSessionInfo->TokenInCmdRcd != 5)
            {
                return CLI_STATUS_INVALID_PARAM_NUM;
            }

            ptrModifyDlutReq = (PTR_SMAPI_MODIFY_DLUT_REQ)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_MODIFY_DLUT_REQ));

            if ( ptrModifyDlutReq == NULL )
            {
                return CLI_STATUS_INSUFF_MEM;
            }

            memset(ptrModifyDlutReq, 0, sizeof(SMAPI_MODIFY_DLUT_REQ));

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                     "%d%c", &station, &invalidChar);
            if ( (retVal != 1) || (station >= PMG_MAX_STN))
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
                     "%x%c", &domainId, &invalidChar);
            if ( (retVal != 1) || (domainId >= HALI_COREDUMP_DLUT_DOMAIN_TBL_SIZE) )
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[4],
                     "%x%c", &regVal, &invalidChar);
            if ( retVal != 1 )
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }

            ptrModifyDlutReq->Station = (U8)station;
            ptrModifyDlutReq->DomainId = (U8)domainId;

            // Copy lower 16 bits to dlutRegVal
            memcpy((PU8)&ptrModifyDlutReq->DlutChoice, (PU8)&regVal, sizeof(U16));

            fprintf(&(PtrSessionInfo->OutFileHandle),
                      "\r\n choicedlut modify dlut Parameters station %02d DomainId %x regVal %x sizeof %x\r\n",
                      ptrModifyDlutReq->Station, ptrModifyDlutReq->DomainId, regVal, sizeof(SMAPI_MODIFY_DLUT_REQ));

            // Set SM_API command specific field
            smApiIntfCmdReq.CmdId = SMAPI_CMD_MODIFY_DLUT;
            smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_MODIFY_DLUT_REQ);
            smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrModifyDlutReq);

            haliFree(ptrModifyDlutReq);
        }
        else
        {
             fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help choicedlut\r\n");
             return CLI_STATUS_INVALID_SYNTAX;
        }
    }
    else
    {
         fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help choicedlut\r\n");
         return CLI_STATUS_INVALID_PARAM_NUM;
    }

    return cliStatus;
}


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
CLI_STATUS cliShowSecBootInfo( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS              cliStatus = CLI_STATUS_SUCCESS;
    PTR_SECI_BOOT_INFO       ptrSecBootInfo = NULL;
    char                    *ptrSecBootMode;
    U32                     keyIndex;
    U32                     dwIndex;

    do
    {
        /* Allocate the memory */
        ptrSecBootInfo = calloc(1, sizeof(SECI_BOOT_INFO));
        if( ptrSecBootInfo == NULL )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: There was a problem in allocating memory\r\n");

            cliStatus = CLI_STATUS_INSUFF_MEM;
            break;
        }

        /* Get the secure boot information */
        if( seciBootGetInfo(ptrSecBootInfo) == 0 )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: There was a problem in getting secure boot info\r\n");

            cliStatus = CLI_STATUS_INFO_NOT_AVAILABLE;
            break;
        }

        /* Display the secure boot information */
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "Secure Boot Enabled        : %s\r\n",
                ptrSecBootInfo->SBState? "Yes" : "No");

        switch( ptrSecBootInfo->SBMode )
        {
            case SECURE_BOOT_CONFIG:
                ptrSecBootMode = "Config Secure";
                break;

            case SECURE_BOOT_HARD:
                ptrSecBootMode = "Hard Secure";
                break;

            case SECURE_BOOT_DEBUG:
                ptrSecBootMode = "Secure Debug";
                break;

            case SECURE_BOOT_INVALID:
                ptrSecBootMode = "Invalid";
                break;

            case SECURE_BOOT_TAMPERED:
                ptrSecBootMode = "Tampered";
                break;

            default:
                ptrSecBootMode = "Unknown";
                break;
        }
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "Secure Boot Mode           : %s\r\n",
                ptrSecBootMode);

        /* Secure boot is enabled */
        if( ptrSecBootInfo->SBState == TRUE )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "Security Version Number    : %u\r\n",
                    ptrSecBootInfo->SVN);

            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "Key Slots in Use           : %u\r\n",
                    ptrSecBootInfo->NumSlots);

            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "Key Slots for future Use   : %u\r\n",
                    ptrSecBootInfo->SlotsAvailable);

            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "Key Digest Hash Algorithm  : %s\r\n",
                    SECURE_BOOT_HASH_STR_GET(ptrSecBootInfo->KeyDigestHashAlgo));

            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "Image Digest Hash Algorithm: %s\r\n",
                    SECURE_BOOT_HASH_STR_GET(ptrSecBootInfo->CurrentFwDigestHashAlgo));

            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "Image Signing Algorithm    : %s\r\n",
                    SECURE_BOOT_ENCRYPT_STR_GET(ptrSecBootInfo->CurrentFwEncryptionAlgo));

            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "\nProgrammed Key Digest(s):\r\n");

            for( keyIndex = 0; keyIndex < ptrSecBootInfo->NumSlots; keyIndex++ )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "#%u\r\n", keyIndex);
                fprintf(&(PtrSessionInfo->OutFileHandle), "--");
                for( dwIndex = 0; dwIndex < SHALI_EFUSE_KEY_SIZE_DWORDS; dwIndex++ )
                {
                    /* Add a new line after every 8 dwords */
                    if( dwIndex % 8 == 0 )
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
                    }
                    fprintf(&(PtrSessionInfo->OutFileHandle), "0x%08x ",
                            ptrSecBootInfo->KeyDigest[keyIndex][dwIndex]);
                }
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
            }

            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "\nMatched Public Key:");
            for( dwIndex = 0;
                 dwIndex < seciBootGetKeySize(ptrSecBootInfo->CurrentFwEncryptionAlgo) / sizeof(U32);
                 dwIndex++ )
            {
                /* Add a new line after every 8 dwords */
                if( dwIndex % 8 == 0 )
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
                }
                fprintf(&(PtrSessionInfo->OutFileHandle), "0x%08x ",
                        ptrSecBootInfo->CurrentKey[dwIndex]);
            }
        }
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
    } while( FALSE );

    /* Free the memory if allocated */
    if( ptrSecBootInfo != NULL )
    {
        free(ptrSecBootInfo);
    }

    return cliStatus;
}


/**
 *
 * @Name:   cliShowDbgPortInfo()
 *
 * @Description:    This CLI API shows the current debug port configuration
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliShowDbgPortInfo( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS                  cliStatus = CLI_STATUS_SUCCESS;
    PTR_SHALI_SEC_CCR_DBG_CFG    ptrCcrCfg = NULL;

    do
    {
        /* Allocate the memory */
        ptrCcrCfg = calloc(1, sizeof(SHALI_SEC_CCR_DBG_CFG));
        if( ptrCcrCfg == NULL )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: There was a problem in allocating memory\r\n");

            cliStatus = CLI_STATUS_INSUFF_MEM;
            break;
        }

        /* Display the debug/diagnostic port information */
        shaliSecBootDebugPortCfgGet(ptrCcrCfg);
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "CCR:Hardware Debug Port Disable=0x%08X\r\n", ptrCcrCfg->HwDbgPortDsbl);
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "CCR:MCPU Authorization Enable=0x%08X\r\n", ptrCcrCfg->McpuAuthEnbl);
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "CCR:CoreSight Authorization Enable=0x%08X\r\n", ptrCcrCfg->CoreSightAuthEnbl);
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "CCR:Diagnostic Hardware Enable=0x%08X\r\n", ptrCcrCfg->DiagHwEnbl);

    } while( FALSE );

    /* Free the memory if allocated */
    if( ptrCcrCfg != NULL )
    {
        free(ptrCcrCfg);
    }

    return cliStatus;
}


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
CLI_STATUS cliDiagBufSize( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U32 diagBufferSize;

    diagBufferSize = fwTraceGetDiagBufferSize();
    fprintf(&(PtrSessionInfo->OutFileHandle),
            "\r\nMinimum size of the host diag buffer required: 0x%x bytes\r\n",
            diagBufferSize);

    return CLI_STATUS_SUCCESS;
}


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
CLI_STATUS cliShowSpdmSecInfo( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS              cliStatus = CLI_STATUS_SUCCESS;
    SEC_STATUS              secStatus;
    SEC_MFG_PAGE            secMfgPage;
    PTR_SEC_CONFIG          ptrSpdmSecInfo = NULL;
    PTR_SEC_VERSION         ptrSecVer;
    char *                  strAlgo;
    U8                      slot = 0;

    do
    {
        /* Allocate the memory */
        ptrSpdmSecInfo = calloc( 1, sizeof(SEC_CONFIG) );
        if( ptrSpdmSecInfo == NULL )
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                    "ERROR: There was a problem in allocating memory.\r\n" );

            cliStatus = CLI_STATUS_INSUFF_MEM;
            break;
        }

        /* Get the SPDM security protocol information */
        secStatus = seciCertInfoGet( (PU8)ptrSpdmSecInfo, sizeof(SEC_CONFIG) );
        if( secStatus  != SEC_STATUS_GOOD )
        {
            if ( secStatus == SEC_MFG_PROVISIONING_NOT_SUPPORTED )
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                        "!!! Certificate provisioning is disabled !!!\r\n" );
            }
            else
            {
                fprintf( &(PtrSessionInfo->OutFileHandle),
                    "ERROR: There was a problem in getting SPDM security protocol info.: 0x%x\r\n", secStatus );
            }
            cliStatus = CLI_STATUS_INFO_NOT_AVAILABLE;
            break;
        }

        /* Display Certificate information */
        fprintf( &(PtrSessionInfo->OutFileHandle),
                "\r\n"
                "Security Certificate Details:\r\n"
                "-------------------------\r\n" );
        fprintf( &(PtrSessionInfo->OutFileHandle),
                "Slot Group Count   : %d\r\n",
                ptrSpdmSecInfo->NumSlotGroups );
        fprintf( &(PtrSessionInfo->OutFileHandle),
                "Slot Count         : %d\r\n",
                ptrSpdmSecInfo->NumSlots );
        /* Display the slot status details information */
        fprintf( &(PtrSessionInfo->OutFileHandle),
                "\r\n"
                "Slot Status Details:\r\n"
                "-------------------------\r\n" );

        for( slot = 0; slot < ptrSpdmSecInfo->NumSlots; slot++ )
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                    "Slot Group No  : %d\r\n",
                    ptrSpdmSecInfo->SlotStatus[slot].SlotGroupNumber );
            fprintf( &(PtrSessionInfo->OutFileHandle),
                    "Slot No        : %d\r\n",
                    ptrSpdmSecInfo->SlotStatus[slot].SlotNumber );
            fprintf( &(PtrSessionInfo->OutFileHandle),
                    "Is Empty       : %s\r\n",
                    (ptrSpdmSecInfo->SlotStatus[slot].Status.IsSlotInUse ? "No" : "Yes") );
            fprintf( &(PtrSessionInfo->OutFileHandle),
                    "Sealed         : %s\r\n",
                    (ptrSpdmSecInfo->SlotStatus[slot].Status.IsSlotSealed ? "Yes" : "No") );
            fprintf( &(PtrSessionInfo->OutFileHandle), "\r\n" );
        }

        /* Check if SPDM is enabled in MFG page */
        secMfgPage = seciMfgDetailsGet();
        if( secMfgPage.EnableSPDMFlag == FALSE )
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
            "!!! SPDM is disabled !!!\r\n" );
        }
        /* SPDM is enabled but verify if SPDM start param populated */
        else if( oobShimiIsSpdmLibParamInitialized() == FALSE )
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
            "!!! SPDM is not initialized !!!\r\n" );
        }
        else
        {
            /* Display Certificate information */
            fprintf( &(PtrSessionInfo->OutFileHandle),
                    "\r\n"
                    "SPDM Details:\r\n"
                    "-------------------------\r\n" );

            /* Get Security Revision info */
            ptrSecVer = (PTR_SEC_VERSION) &ptrSpdmSecInfo->SecurityRevision;
            fprintf( &(PtrSessionInfo->OutFileHandle),
                    "Security Protocol  : SPDM %X.%02X.%02X\r\n",
                    ptrSecVer->version.major, ptrSecVer->version.minor, ptrSecVer->version.update );

            switch( ptrSpdmSecInfo->BaseAsymAlgo )
            {
                case SEC_ALGO_RSASSA_2048:
                    strAlgo = "TPM_ALG_RSASSA_2048";
                    break;
                case SEC_ALGO_RSAPSS_2048:
                    strAlgo = "TPM_ALG_RSAPSS_2048";
                    break;
                case SEC_ALGO_RSASSA_3072:
                    strAlgo = "TPM_ALG_RSASSA_3072";
                    break;
                case SEC_ALGO_RSAPSS_3072:
                    strAlgo = "TPM_ALG_RSAPSS_3072";
                    break;
                case SEC_ALGO_ECDSA_ECC_NIST_P256:
                    strAlgo = "TPM_ALG_ECDSA_ECC_NIST_P256";
                    break;
                case SEC_ALGO_RSASSA_4096:
                    strAlgo = "TPM_ALG_RSASSA_4096";
                    break;
                case SEC_ALGO_RSAPSS_4096:
                    strAlgo = "TPM_ALG_RSAPSS_4096";
                    break;
                case SEC_ALGO_ECDSA_ECC_NIST_P384:
                    strAlgo = "TPM_ALG_ECDSA_ECC_NIST_P384";
                    break;
                case SEC_ALGO_ECDSA_ECC_NIST_P521:
                    strAlgo = "TPM_ALG_ECDSA_ECC_NIST_P521";
                    break;
                default:
                    strAlgo = "Unknown";
                    break;
            }

            fprintf( &(PtrSessionInfo->OutFileHandle),
                    "Base Algorithm     : %s\r\n",
                    strAlgo );

            switch( ptrSpdmSecInfo->BaseHashAlgo )
            {
                case SEC_HASH_ALGO_SHA256:
                    strAlgo = "TPM_ALG_SHA256";
                    break;
                case SEC_HASH_ALGO_SHA384:
                    strAlgo = "TPM_ALG_SHA384";
                    break;
                case SEC_HASH_ALGO_SHA512:
                    strAlgo = "TPM_ALG_SHA512";
                    break;
                case SEC_HASH_ALGO_SHA3_256:
                    strAlgo = "TPM_ALG_SHA3_256";
                    break;
                case SEC_HASH_ALGO_SHA3_384:
                    strAlgo = "TPM_ALG_SHA3_384";
                    break;
                case SEC_HASH_ALGO_SHA3_512:
                    strAlgo = "TPM_ALG_SHA3_512";
                    break;
                default:
                    strAlgo = "Unknown";
                    break;
            }
            fprintf( &(PtrSessionInfo->OutFileHandle),
                    "Hash Algorithm     : %s\r\n",
                    strAlgo );
        }
        fprintf( &(PtrSessionInfo->OutFileHandle), "\r\n" );
    } while( FALSE );

    /* Free the memory if allocated */
    if( ptrSpdmSecInfo != NULL )
    {
        free( ptrSpdmSecInfo );
    }

    return cliStatus;
}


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
CLI_STATUS cliShowSlotStatus( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS              cliStatus = CLI_STATUS_SUCCESS;
    PTR_SEC_CONFIG          ptrSpdmSecInfo = NULL;
    U32                     slot, slotGroup;
    U8                      retVal;
    U8                      invalidChar = 0;

    do
    {
        /* Get slot group no */
        retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%d%c",
                        &slotGroup, &invalidChar);
        if( retVal != 1 )
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
            break;
        }

        /* Get slot no */
        retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                        &slot, &invalidChar);
        if( retVal != 1 )
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
            break;
        }

        /* Allocate the memory */
        ptrSpdmSecInfo = calloc(1, sizeof(SEC_CONFIG));
        if( ptrSpdmSecInfo == NULL )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: There was a problem in allocating memory.\r\n");

            cliStatus = CLI_STATUS_INSUFF_MEM;
            break;
        }

        /* Get the secure boot information */
        if( seciCertInfoGet((PU8)ptrSpdmSecInfo, sizeof(SEC_CONFIG)) != SEC_STATUS_GOOD )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: There was a problem in getting secure boot info.\r\n");

            cliStatus = CLI_STATUS_INFO_NOT_AVAILABLE;
            break;
        }

        if( slotGroup >= ptrSpdmSecInfo->NumSlotGroups )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: Invalid value specified for Slot Group\r\n");
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
            break;
        }

        if( slot >= ptrSpdmSecInfo->NumSlots )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: Invalid value specified for Slot\r\n");
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
            break;
        }

        /* Display the slot status details information */
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\n"
                "Slot Status Details:\r\n"
                "-------------------------\r\n");

        fprintf(&(PtrSessionInfo->OutFileHandle),
                "Slot Group No  : %d\r\n",
                ptrSpdmSecInfo->SlotStatus[slot].SlotGroupNumber);
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "Slot No        : %d\r\n",
                ptrSpdmSecInfo->SlotStatus[slot].SlotNumber);
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "Is Empty       : %s\r\n",
                (ptrSpdmSecInfo->SlotStatus[slot].Status.IsSlotInUse ? "No" : "Yes"));
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "Sealed         : %s\r\n",
                (ptrSpdmSecInfo->SlotStatus[slot].Status.IsSlotSealed ? "Yes" : "No"));

        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");

    } while( FALSE );

    /* Free the memory if allocated */
    if( ptrSpdmSecInfo != NULL )
    {
        free(ptrSpdmSecInfo);
    }

    return cliStatus;
}


/**
*
* @Name:   cliDecodeFaultStatusRegister()
*
* @Description: This function decodes the bits in a data or instruction fault status
*               register and prints an information string in the coredump output.
*
* @param  PtrSessionInfo - Pointer to the CLI session information structure.
* @param  Registers - REGFILE struct containing various status register values
* @param  dataFault - TRUE if this is a data fault, FALSE otherwise
*
*****************************************************************************/
void cliDecodeFaultStatusRegister(
    PTR_CLI_SESSION_INFO PtrSessionInfo,
    REGFILE Registers,
    BOOL    DataFault)
{
    U32     regStatus;
    U32     status;
    U32     addr;
    U32     instr;
    char    outStr[160] = {0};
    char    addrStr[40] = {0};
    char    rnwStr[20] = {0};
    char    extStr[20] = {0};
    BOOL    level = FALSE;
    BOOL    external = FALSE;
    BOOL    addrUnknown = FALSE;

    regStatus = DataFault ? Registers.dfsr : Registers.ifsr;
    addr      = DataFault ? Registers.dfar : Registers.ifar;
    instr     = DataFault ? Registers.r14-8 : Registers.r14-4;
    status    = regStatus & ARM_FAULT_STATUS_BITS_STATUS;

    // status with LL (lookup level)
    switch (status & 0x3C)
    {
        case ARM_FAULT_STATUS_TRANSLATION:
        case ARM_FAULT_STATUS_ACCESS_FLAG:
        case ARM_FAULT_STATUS_PERMISSION:
        case ARM_FAULT_STATUS_SYNC_PARITY_TTW:
            level = TRUE;
            break;
        case ARM_FAULT_STATUS_SYNC_EXT_TTW:
            level = TRUE;
            external = TRUE; // also external
            break;
        default:
            break;
    }

    // more check for external abort
    switch (status)
    {
        case ARM_FAULT_STATUS_SYNC_EXT:
            external = TRUE;
            break;
        case ARM_FAULT_STATUS_ASYNC_EXT: // applied to data fault
            external = DataFault;
            break;
        default:
            break;
    }

    // check unknown address
    if (DataFault)
    {
        switch (status)
        {
            case ARM_FAULT_STATUS_ASYNC_EXT:
            case ARM_FAULT_STATUS_ASYNC_PARITY:
            case ARM_FAULT_STATUS_DEBUG_EVT:
                addrUnknown = TRUE; // address unknown
                break;
            default:
                break;
        }
    }

    // Construct the output string of the following format, for example:
    // Exception: Access Flag fault (addr:0x44203A65 instr:0x00064B9A level:2 access:write)

    // form addr+instr string
    if (addrUnknown)
    {
        sprintf(addrStr, "addr:unknown instr:0x%08X", instr);
    }
    else
    {
        sprintf(addrStr, "addr:0x%08X instr:0x%08X", addr, instr);
    }

    // get rnw string if it's data fault
    if (DataFault)
    {
        sprintf(rnwStr, " access:%s",
                ARM_FAULT_STATUS_STR_WnR (regStatus & ARM_FAULT_STATUS_BITS_WNR));
    }

    // construct output string; add LL if any
    if (level)
    {
        sprintf(outStr, "Exception: %s (%s level:%x%s",
                ARM_FAULT_STATUS_STR((status & 0x3C), DataFault),
                addrStr,
                (regStatus & ARM_FAULT_STATUS_BITS_LL),
                rnwStr);
    }
    else
    {
        sprintf(outStr, "Exception: %s (%s%s",
                ARM_FAULT_STATUS_STR((status), DataFault),
                addrStr,
                rnwStr);
    }

    // add external abort type, if applies
    if (external)
    {
        sprintf(extStr, " type:%s",
                ARM_FAULT_STATUS_STR_EXT(regStatus & ARM_FAULT_STATUS_BITS_EXT));
        strcat(outStr, extStr);
    }

    fprintf(&(PtrSessionInfo->OutFileHandle), "%s)\r\n\n", outStr);
}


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
CLI_STATUS cliCmdHistory( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U32 index = 0;
    U32 indexDisplay = 0;

    /* Display the commands in history, chronologically, in the following format:
       1  cmd1
       2  cmd2
       3  cmd3
       ...
       upto 32 of the latest commands */

    for (index = cliHistoryGetCurrentIndex(); index < CLI_HISTORY_LENGTH; index++)
    {
        if (cliHistoryGetByIndex(index) != NULL)
        {
            indexDisplay++;
            fprintf(&(PtrSessionInfo->OutFileHandle), "%02d  %s\r\n", indexDisplay, cliHistoryGetByIndex(index));
        }
    }

    for (index = 0; index < cliHistoryGetCurrentIndex(); index++)
    {
        indexDisplay++;
        if (cliHistoryGetByIndex(index) != NULL)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "%02d  %s\r\n", indexDisplay, cliHistoryGetByIndex(index));
        }
    }

    return CLI_STATUS_SUCCESS;
}


/**
 *
 * @Name:   cliSetEventNotification()
 *
 * @Description: This function provides a debug interface to set/update/retrieve
 *               the enabled event sources in the firmware. It can also be used
 *               to override the host that should be notified for enabled events
 *               for debug purpose.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS               The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM     Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid input parameter
 * @retval CLI_STATUS_INVALID_SYNTAX        Invalid command syntax
 * @retval CLI_STATUS_INSUFF_MEM            Insufficient memory for
 *                                          allocation
 *
 * @note This function has multiple returns
 *****************************************************************************/
CLI_STATUS cliSetEventNotification( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    int                      retVal = 0;
    char                     invalidChar;
    U32                      eventBitFieldLow, eventBitFieldHigh;
    U32                      hostPort = 0;
    SM_API_INTF_CMD_REQ      smApiIntfCmdReq = {0};
    smApiIntfCmdReq.CliDebug = TRUE;

    // No transport header needed for CLI
    smApiIntfCmdReq.TransRspHdrLenBytes = smApiIntfCmdReq.TransMaxPayloadBytes = 0;
    smApiIntfCmdReq.smApiSendRspCbFunc = NULL;
    smApiIntfCmdReq.Context = 0;

    /* Check for number of parameters */
    if ( PtrSessionInfo->TokenInCmdRcd == 1 )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nsetevent bitfield values: Low 0x%08X High 0x%08X\r\n",
                gEventNotificationBitfield.u.eventBitfield[0],
                gEventNotificationBitfield.u.eventBitfield[1] );
    }
    else if (PtrSessionInfo->TokenInCmdRcd == 3)
    {
        if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "sethost") == 0)
        {
            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                     "%d%c", &hostPort, &invalidChar);
           if ( ( retVal != 1 ) ||
                ((hostPort >= PMG_MAX_PORT) && (hostPort != DEFAULT_EVENT_NOTIFICATION_HOST_PORT)) )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nERROR: The input is invalid for the host port.\r\n");
                return CLI_STATUS_INVALID_PARAMETER;
            }

            gEventNotificationHostPort = hostPort;

            if (hostPort == DEFAULT_EVENT_NOTIFICATION_HOST_PORT)
            {
                memset(&gEventNotificationBitfield, 0, sizeof(gEventNotificationBitfield));
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nWARNING: This command is only for dev test.\r\n");
                fprintf(&(PtrSessionInfo->OutFileHandle), "\rWARNING: If the host is off and the hostport and event is set " \
                        "it might cause multiple trace messages and fill fifo when the host boots.\r\n");
            }
        }
        else
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nERROR: Command not recognized. Try help setevent.\r\n");
            return CLI_STATUS_INVALID_SYNTAX;
        }
    }
    else if (PtrSessionInfo->TokenInCmdRcd == 4)
    {
        if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "set") == 0)
        {
            PTR_SMAPI_SET_EVENT_MASK_BITS_REQ  ptrEventMaskReq  = NULL;
            ptrEventMaskReq =
                (SMAPI_SET_EVENT_MASK_BITS_REQ*)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_SET_EVENT_MASK_BITS_REQ));
            if ( ptrEventMaskReq == NULL )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nERROR: There was a problem in allocating memory.\r\n");
                return CLI_STATUS_INSUFF_MEM;
            }

            memset(ptrEventMaskReq, 0, sizeof(SMAPI_SET_EVENT_MASK_BITS_REQ));

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                     "%x%c", &eventBitFieldLow, &invalidChar);
            if ( retVal != 1 )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nERROR: bad input for eventBitFieldLow.\r\n");
                haliFree(ptrEventMaskReq);
                return CLI_STATUS_INVALID_PARAMETER;
            }

            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
                     "%x%c", &eventBitFieldHigh, &invalidChar);
            if ( retVal != 1 )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nERROR: bad input for eventBitFieldHigh.\r\n");
                haliFree(ptrEventMaskReq);
                return CLI_STATUS_INVALID_PARAMETER;
            }

            ptrEventMaskReq->EventBitFieldLow = (U32)eventBitFieldLow;
            ptrEventMaskReq->EventBitFieldHigh = (U32)eventBitFieldHigh;

            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nsetevent setting event bitfield to Low 0x%08X High 0x%08X . . .\r\n",
                    eventBitFieldLow, eventBitFieldHigh);
            fprintf(&(PtrSessionInfo->OutFileHandle), "\rWARNING: only existing events will be enabled.\r\n");

            smApiIntfCmdReq.CmdId = SMAPI_CMD_SET_EVENT;
            smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_SET_EVENT_MASK_BITS_REQ);
            smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrEventMaskReq);
            haliFree(ptrEventMaskReq);
        }
        else
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nERROR: Command not recognized. Try help setevent.\r\n");
            return CLI_STATUS_INVALID_SYNTAX;
        }
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nERROR: Entered %d params. Try help setevent.\r\n ",
                                                    PtrSessionInfo->TokenInCmdRcd);
        return CLI_STATUS_INVALID_PARAM_NUM;
    }

    return CLI_STATUS_SUCCESS;
}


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
CLI_STATUS cliHpFailureEntry( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U8                         oldestIdx, hpNextIdx, hpActiveCount = 0;
    U64                        dumpTime;
    char                       dataStr[80];
    PMG_STATUS                 status;
    PMG_HOT_PLUG_FAILURE_ENTRY hpFailureEntry;

    if( pmgiGetOperatingMode() != PMG_SW_MODE_SMART_SWITCH )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nhpfail is not supported in BSW mode\r\n\r\n");
        return CLI_STATUS_SUCCESS;
    }

    /* Check for minimum number of parameters */
    if ( PtrSessionInfo->TokenInCmdRcd > 1 )
    {
        if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "clear") == 0)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "Hot Plug Clear Entry..... ");
            status = pmgiClearHpFailureEntry();
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n\n", (status == PMG_STATUS_SUCCESS) ? "Done" : "Error");
            return CLI_STATUS_SUCCESS;
        }
        else
        {
             fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help hpfail\r\n");
             return CLI_STATUS_INVALID_SYNTAX;
        }
    }
    else
    {
        pmgiGetHpFailureCount( &hpActiveCount, &hpNextIdx );
        fprintf(&(PtrSessionInfo->OutFileHandle), "Hp Failure Active Count %02d NextIdx 0x%02X\r\n", hpActiveCount, hpNextIdx);

        if ( hpActiveCount )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "Debug Register Usage\r\n"
                    "%s\r\n"
                    "Location  Value0(U32)          Value1(U32)               Value2(U32)\r\n"
                    "%s\r\n"
                    "0,1,2,3,7 MsiSendStatus[7:0]   ----------------------    ---------------\r\n"
                    "          2,5,7                Synth DSP Slot Control    X              \r\n"
                    "          3                    Synth DSP Slot Control    Synth DSP Flags\r\n"
                    "          4                    Synth DSP PCIe Cap        X              \r\n"
                    "          8                    Synth DSP MSI ADDRS       Synth DSP MSI LOW ADDR\r\n"
                    "          B                    Synth DSP DPC Cap         X              \r\n"
                    "          C                    Synth DSP Slot Control    X              \r\n"
                    "4         Peer BDF[24:0]       X                         X              \r\n"
                    "5         X                    X                         X              \r\n"
                    "6         Child BDF[24:0]      X                         X              \r\n",
                    gPtrCliPrintHeader, gPtrCliPrintHeader);

            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "%s\r\n"
                    "Idx                 Timestamp Location LengthInDw  DevBDF  ParBDF    Value0    Value1    Value2\r\n"
                    "%s\r\n",
                    gPtrCliPrintHeader, gPtrCliPrintHeader);

            if ( hpActiveCount < PMG_MAX_HP_FAILURE_ENTRY_COUNT)
            {
                // detect circular buffer have not wrapped, so oldest entry is Index 0
                oldestIdx = 0;
            }
            else
            {
                // if hpNextIdx = 2 and ActiveCount = 10, then start with oldest Index 2 to most recent entry Index 1
                oldestIdx = hpNextIdx;
            }

            while (hpActiveCount)
            {
                status = pmgiGetHpFailureEntry(oldestIdx, &hpFailureEntry);
                if (status == PMG_STATUS_SUCCESS)
                {
                    dumpTime.Field.High = hpFailureEntry.Hdr.TimestampHigh;
                    dumpTime.Field.Low = hpFailureEntry.Hdr.TimestampLow;
                    haliHealthCreateTimeStampString( dumpTime, dataStr );

                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            " %02X %25s       %02X         %02X  %06X  %06X  %08X  %08X  %08X\r\n",
                            oldestIdx,
                            dataStr,
                            hpFailureEntry.Hdr.Location,
                            hpFailureEntry.Hdr.EntryLengthInDw,
                            ((hpFailureEntry.DevBus << 16) | (hpFailureEntry.DevSlot << 8) | hpFailureEntry.DevFunc),
                            ((hpFailureEntry.DevParentBus << 16) | (hpFailureEntry.DevParentSlot << 8) | hpFailureEntry.DevParentFunc),
                            hpFailureEntry.Value0,
                            hpFailureEntry.Value1,
                            hpFailureEntry.Value2 );
                }
                else
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            " %02X Read failed status 0x%x\r\n", oldestIdx, status);
                }

                hpActiveCount -= 1;
                oldestIdx += 1;

                if ( oldestIdx == PMG_MAX_HP_FAILURE_ENTRY_COUNT)
                {
                    // Reset index if wrapped
                    oldestIdx = 0;
                }
            }
        }
    }

    return CLI_STATUS_SUCCESS;
}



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
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid input parameter
 * @retval CLI_STATUS_INVALID_SYNTAX        Invalid command syntax
 * @retval CLI_STATUS_INSUFF_MEM            Insufficient memory for
 *                                          allocation
 *
 * @note This function has multiple returns
 *****************************************************************************/
CLI_STATUS cliDisplayGlobalBusTables( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS         status = CLI_STATUS_SUCCESS;
    PMG_G2H_LUT_INFO   G2HLUTEntry = {0};
    PMG_G2H_CAM_INFO   G2HCAMEntry = {0};
    PMG_H2G_INFO       H2GEntry = {0};
    PMG_SW_PORT_PROP   portProp;
    PMG_SWITCH_PROP    swProp;
    U32 hostCapBus = 0;
    U32 gdmaCapBus = 0;
    U32 twcCapBus = 0;
    U16 startIndex = 0;
    U8  stnCount = 0;
    U8  portCount = 0;
    U8  stnNum = 0;
    U8  port = 0;
    PMG_PORT_MASK_T( portMask );
    PMG_PORT_MASK_CLEAR_ALL( portMask );
    pmgiGetPortMask( PMG_PORT_MASK_FILTER_HOST, portMask );

    // Determine the Station count from Switch properties
    pmgiQuerySwitchProp( &swProp );
    stnCount = swProp.StnCount;
    portCount = swProp.StnCount * swProp.PortsPerStn;

    if( pmgiGetOperatingMode() != PMG_SW_MODE_SMART_SWITCH )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nERROR: Command is only allowed in smart mode.\r\n");
        return CLI_STATUS_INVALID_OP_MODE;
    }

    // Output for G2H HW tables
    // G2H LUT
    fprintf(&(PtrSessionInfo->OutFileHandle),
            "%s\r\nG2H LUT table:\r\nStn Index HostBus\r\n%s\r\n",
            gPtrCliPrintHeader, gPtrCliPrintHeader);
    for ( stnNum = 0; stnNum < stnCount; stnNum++ )
    {
        startIndex = 0;
        while ( pmgiQueryNextG2hIndexLUT(stnNum, startIndex, &(G2HLUTEntry)) == PMG_STATUS_SUCCESS )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    " %2d  %4d  %03X\r\n",
                    stnNum, G2HLUTEntry.Idx, G2HLUTEntry.HostBus);
            startIndex = G2HLUTEntry.Idx/2 + 1;
        }
    }

    // G2H CAM
    fprintf(&(PtrSessionInfo->OutFileHandle),
            "%s\r\nG2H CAM table:\r\nStn Index Domain GlobalBus\r\n%s\r\n",
            gPtrCliPrintHeader, gPtrCliPrintHeader);
    for ( stnNum = 0; stnNum < stnCount; stnNum++ )
    {
        startIndex = 0;
        while( pmgiQueryNextG2HIndexCAM(stnNum, startIndex, &(G2HCAMEntry)) == PMG_STATUS_SUCCESS)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    " %2d  %4d  %03X    %03X\r\n",
                    stnNum, G2HCAMEntry.Idx, G2HCAMEntry.Domain, G2HCAMEntry.GlobalBus);
            startIndex = G2HCAMEntry.Idx + 1;
        }
    }

    // Output for H2G HW table
    fprintf(&(PtrSessionInfo->OutFileHandle),
            "%s\r\nH2G table:\r\nStn  HostBus Domain GlobalBus\r\n%s\r\n",
            gPtrCliPrintHeader, gPtrCliPrintHeader);
    // Host->Global domain/bus table is per-port
    for ( port = 0; port < portCount; port++ )
    {
        // Check mask for host ports
        if( ( PMG_PORT_MASK_TEST( portMask, port ) == TRUE) &&
            ( pmgiQueryPortProp( port, &portProp ) == PMG_STATUS_SUCCESS) )
        {
            startIndex = 0;
            while ( pmgiQueryNextH2gIndex(portProp.StnPort, portProp.Stn,
                    startIndex, &(H2GEntry)) == PMG_STATUS_SUCCESS )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        " %2d  %04X     %03X    %03X\r\n",
                        portProp.Stn, H2GEntry.HostBus,  H2GEntry.Domain, H2GEntry.GlobalBus);
                startIndex = H2GEntry.HostBus + 1; // host bus is the index in the table
            }
        }
    }

    // Host port captured bus, TWC and GDMA
    fprintf(&(PtrSessionInfo->OutFileHandle),
                "%s\r\nTWC and GDMA: \r\n"
                "HostPort CapBus TWC  GDMA\r\n%s\r\n",
                gPtrCliPrintHeader, gPtrCliPrintHeader);
    for ( port = 0; port < portCount; port++ )
    {
        // Check mask for host ports
        if( ( PMG_PORT_MASK_TEST( portMask, port )  == TRUE) &&
            ( pmgiQueryHostSynthDev(port, &hostCapBus, &gdmaCapBus, &twcCapBus) == PMG_STATUS_SUCCESS) )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "%3d", port );
            // hostcapbus
            if (hostCapBus != 0)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "      %04X", hostCapBus);
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "%10s", "----");
            }

            // twc
            if (twcCapBus != 0)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "   %04X", twcCapBus);
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "%7s", "----");
            }

            // gdma
            if (gdmaCapBus != 0)
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), " %04X\r\n", gdmaCapBus);
            }
            else
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "%5s\r\n", "----");
            }
            // back to default values
            hostCapBus = 0;
            gdmaCapBus = 0;
            twcCapBus = 0;
        }
    }

    return status;
}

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
 * @retval CLI_STATUS_INVALID_SYNTAX        Invalid input for the cli command
 * @retval CLI_STATUS_INVALID_PARAMETER     Invalid values for input parameters
 *
 * @note This function has multiple returns
 *****************************************************************************/
CLI_STATUS cliSwitchInstanceId( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS                   status = CLI_STATUS_SUCCESS;
    SMAPI_STATUS                 smApiStatus = SMAPI_STATUS_SUCCESS;
    SM_API_INTF_CMD_REQ          smApiIntfCmdReq = {0};
    SMAPI_SW_INSTANCEID_REQ      smApiInstanceIdReq  = {0};
    U8 retVal = 0;
    U8 invalidChar = 0;
    U32 reqParam = 0;

    /* Parse command arguments*/
    retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%d%c",
                                     &reqParam, &invalidChar);
    if ( retVal != 1 )
    {
        status = CLI_STATUS_INVALID_SYNTAX;
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help instanceid. Status: 0x%X\r\n", status);

    }
    else if ( (reqParam != SMAPI_MULTISWITCH_INSTANCEID_REQ) &&
              (reqParam != SMAPI_MULTISWITCH_PAGE_INFO_REQ) )
    {
        status = CLI_STATUS_INVALID_PARAMETER;
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help instanceid. Status: 0x%X\r\n", status);
    }
    else
    {
        smApiIntfCmdReq.CliDebug = TRUE;
        smApiIntfCmdReq.CmdId = SMAPI_CMD_GET_SW_INSTANCE_ID;
        smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_SW_INSTANCEID_REQ);

        memset(&(smApiInstanceIdReq), 0, sizeof(SMAPI_SW_INSTANCEID_REQ));
        smApiInstanceIdReq.RequestType = reqParam;

        smApiStatus = smApiCmdHandler(&smApiIntfCmdReq, (PU8)(&smApiInstanceIdReq));
        if (smApiStatus == SMAPI_STATUS_DISABLED)
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                "\r\nThe feature is disabled. See trace for details.\r\n");
        }
        else if ( smApiStatus != SMAPI_STATUS_SUCCESS )
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                "\r\nERROR: failed to retrieve InstanceId from MFG with SMAPI. SM API Status:0x%X\r\n",
                (U32)smApiStatus );
        }
        else
        {
            fprintf( &(PtrSessionInfo->OutFileHandle),
                "\r\ninstanceid SMAPI Success. See trace for details.\r\n" );
        }
    }

    return status;
}

/*******************************************************************************
 *
 * @Name:   cliTlpRoundTrip()
 *
 * @Description:  This function is used in cli to monitor TLP Round Trip time.
 *                       Configures and reads the non-posted TLP round trip min or max time.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS                    The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM  Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER   Invalid parameter passed
 * @retval CLI_STATUS_INVALID_SYNTAX        Invalid command syntax
 * @retval CLI_STATUS_INSUFF_MEM               Insufficient memory for allocation
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS
cliTlpRoundTrip( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS              cliStatus = CLI_STATUS_SUCCESS;
    SMAPI_CMD_TLP_RTT_REQ   *ptrTlpRTTReq = NULL;
    SM_API_INTF_CMD_REQ     smApiIntfCmdReq = {0};
    U32                     port;
    SMAPI_TLP_RTT_CMD_CODE  cmdCode;
    U32                     type = 0;
    U32                     format = 0;
    U32                     maxPortNum;
    int                     retVal = 0;
    char                    invalidChar;

    if (PtrSessionInfo->TokenInCmdRcd < 3)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help tlproundtrip\r\n");
        return CLI_STATUS_INVALID_PARAM_NUM;
    }

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                    "%u%c", &port, &invalidChar);
    if ((retVal != 1) || (port >= PMG_MAX_PORT))
    {
        maxPortNum = PMG_MAX_PORT - 1;
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nERROR: Invalid port number; valid values are 0 ~ %d\r\n", maxPortNum);
        return(CLI_STATUS_INVALID_PARAMETER);
    }

    if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "read") == 0)
    {
        if (PtrSessionInfo->TokenInCmdRcd != 3)
        {
            return CLI_STATUS_INVALID_PARAM_NUM;
        }
        cmdCode = SMAPI_TLP_RTT_CMD_CODE_READ;
    }
    else if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "config") == 0)
    {
        /* Format and Type must be present for config */
        if (PtrSessionInfo->TokenInCmdRcd != 5)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help tlproundtrip\r\n");
            return CLI_STATUS_INVALID_PARAM_NUM;
        }
        cmdCode = SMAPI_TLP_RTT_CMD_CODE_CFG_TLP_FMT_TYPE;

        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
                        "%d%c", &type, &invalidChar);
        /* max possible value for NP TLP type in 5 bits */
        if ((retVal != 1) || (type > 0x1F))
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nERROR: Invalid TLP type\r\n");
            return(CLI_STATUS_INVALID_PARAMETER);
        }

        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[4],
                        "%d%c", &format, &invalidChar);
        /* max possible value for format in 3 bits */
        if ((retVal != 1) || (format > 0x7))
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nERROR: Invalid TLP format\r\n");
            return( CLI_STATUS_INVALID_PARAMETER );
        }
    }
    else
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help tlproundtrip\r\n");
        return CLI_STATUS_INVALID_SYNTAX;
    }

    ptrTlpRTTReq = (SMAPI_CMD_TLP_RTT_REQ*)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_CMD_TLP_RTT_REQ));
    if (ptrTlpRTTReq == NULL)
    {
        return CLI_STATUS_INSUFF_MEM;
    }

    memset(ptrTlpRTTReq, 0, sizeof(SMAPI_CMD_TLP_RTT_REQ));
    ptrTlpRTTReq->PortNum = (U8)port;
    ptrTlpRTTReq->CmdCode = (U8)cmdCode;
    ptrTlpRTTReq->Type = (U8)type;
    ptrTlpRTTReq->Format = (U8)format;

    // Set SM_API command specific field
    smApiIntfCmdReq.TransRspHdrLenBytes = sizeof(SMAPI_RSP_HDR);
    smApiIntfCmdReq.TransMaxPayloadBytes = 0;
    smApiIntfCmdReq.smApiSendRspCbFunc = NULL;
    smApiIntfCmdReq.Context = NULL;
    smApiIntfCmdReq.CliDebug = TRUE;
    smApiIntfCmdReq.CmdId = SMAPI_CMD_NP_TLP_ROUND_TRIP_TIME;
    smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_CMD_TLP_RTT_REQ);
    smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrTlpRTTReq);

    haliFree(ptrTlpRTTReq);
    return cliStatus;
}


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
 * @retval CLI_STATUS_FAILED smAPI command returned unexpected smApi Status
 * @retval CLI_STATUS_INVALID_MODE smApi command not enabled
 *
 * @note This function has multiple returns
 *****************************************************************************************/
CLI_STATUS
cliDiagPortLinkDownCond( PTR_CLI_SESSION_INFO PtrSessionInfo)
{
    SMAPI_STATUS smApiStatus;
    SMAPI_CMD_DIAG_PORT_LINK_DOWN_CONDITION_REQ smApiDiagPortLinkDownCondReq;
    SM_API_INTF_CMD_REQ smApiIntfCmdReq = { 0 };
    U32 operation;
    U32 timeoutPeriod;
    U32 port;
    U8 invalidChar;
    int retVal = 0;

    if( PtrSessionInfo->TokenInCmdRcd < 4 )
    {
        fprintf( &( PtrSessionInfo->OutFileHandle ),
                 "\r\nIncorrect number of parameters. Try help diagportlinkdowncond.\r\n" );
        return CLI_STATUS_INVALID_PARAM_NUM;
    }
    // input checking
    // check port number
    retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c", &port, &invalidChar );
    if( ( retVal != 1 ) ||
        ( port >= PMG_MAX_PORT ) ) // port needs to be U8, make sure value does not exceed max value U8
    {
        fprintf( &( PtrSessionInfo->OutFileHandle ),
                 "\r\nERROR: Invalid port number; valid values are 0 ~ %d\r\n", PMG_MAX_PORT );
        return CLI_STATUS_INVALID_PARAMETER;
    }
    // check timeout
    retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[3], "%d%c", &timeoutPeriod,
                     &invalidChar );
    if( ( retVal != 1 ) ||
        ( timeoutPeriod > SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_EGRESS_CREDIT_TIMEOUT_1024MS ) )
    {
        fprintf( &( PtrSessionInfo->OutFileHandle ),
                 "\r\nERROR: Invalid timeout period ; valid values are 0 through 7.\r\n" );
        return CLI_STATUS_INVALID_PARAMETER;
    }
    // check operation
    retVal =
        sscanf( (const char *)PtrSessionInfo->PtrCmdParams[1], "%x%c", &operation, &invalidChar );
    // left shift user input for operation as it is a bitmapped value
    operation = 1 << operation;
    if( ( retVal != 1 ) ||
        ( operation >
          0xFF ) ) // operation needs to be U8, make sure value does not exceed max value U8
    {
        fprintf( &( PtrSessionInfo->OutFileHandle ),
                 "\r\nERROR: Invalid operation value. try help diagportlinkdowncond.\r\n" );
        return CLI_STATUS_INVALID_PARAMETER;
    }

    if( operation & (SMAPI_DIAG_PORT_LINK_DOWN_CONDITION_OPERATION_GET_STATUS_BIT) )
    {
        fprintf( &( PtrSessionInfo->OutFileHandle ),
            "Check trace log for Event Occurred status.\r\n" );
    }

    smApiDiagPortLinkDownCondReq.Operation     = (U8)operation;
    smApiDiagPortLinkDownCondReq.Port          = (U8)port;
    smApiDiagPortLinkDownCondReq.EgressCreditTimeoutPeriod = (U8)timeoutPeriod;

    smApiIntfCmdReq.CliDebug       = TRUE;
    smApiIntfCmdReq.CmdId          = SMAPI_CMD_DIAG_PORT_LINK_DOWN_CONDITION;
    smApiIntfCmdReq.PacketLenBytes = sizeof( SMAPI_CMD_DIAG_PORT_LINK_DOWN_CONDITION_REQ );
    // no transport header infomation needed for CLI
    smApiIntfCmdReq.TransRspHdrLenBytes  = 0;
    smApiIntfCmdReq.TransMaxPayloadBytes = 0;
    smApiIntfCmdReq.smApiSendRspCbFunc   = NULL;
    smApiIntfCmdReq.Context              = 0;

    smApiStatus = smApiCmdHandler( &smApiIntfCmdReq, (PU8)( &smApiDiagPortLinkDownCondReq ) );

    switch( smApiStatus )
    {
    case SMAPI_STATUS_INVALID_PORT:
        fprintf( &( PtrSessionInfo->OutFileHandle ),
                 "\r\nERROR: Invalid port number; valid values are 0 ~ %d\r\n", PMG_MAX_PORT );
        return CLI_STATUS_INVALID_PARAMETER;
    case SMAPI_STATUS_INVALID_PARAMETER:
        fprintf( &( PtrSessionInfo->OutFileHandle ),
                 "\r\nERROR: Invalid timeout period ; valid values are 0 through 7.\r\n" );
        return CLI_STATUS_INVALID_PARAMETER;
    case SMAPI_STATUS_NOT_FOUND:
        fprintf( &( PtrSessionInfo->OutFileHandle ),
                 "\r\nERROR: Invalid operation value. try help diagportlinkdowncond.\r\n" );
        return CLI_STATUS_INVALID_PARAMETER;
    case SMAPI_STATUS_UNSUPPORTED:
        fprintf(
            &( PtrSessionInfo->OutFileHandle ),
            "\r\nERROR: SMAPI command not supported, make sure to enable bit 61 in mfg xml.\r\n" );
        return CLI_STATUS_INVALID_MODE;
    case SMAPI_STATUS_SUCCESS:
        break;
    default:
        fprintf( &( PtrSessionInfo->OutFileHandle ),
                 "\r\nERROR: SMAPI did not return success. Status: 0x%x.\r\n", smApiStatus );
        return CLI_STATUS_FAILED;
    }
    fprintf( &( PtrSessionInfo->OutFileHandle ),
             "\r\nDiag Port Link Down SMAPI command was sent successfully.\
                \r\n\tCLI args Operation: 0x%x PortNum: %u TimeoutPeriod: %u\r\n",
             operation, port, timeoutPeriod );

    return CLI_STATUS_SUCCESS;
}

/**
 *
 * @Name:   cliCreditsGetCB()
 *
 * @Description: This is the callback function that will be invoked by the SMAPI
 *               command handler once the response payload is ready to be sent back
 *               The function takes a pointer to the response payload that includes
 *               a transport header. The transport header will be initialized by the
 *               function based on the context.
 *
 * @param Context    - Context value passed into interface request.
 * @param PtrPayload - Pointer to the payload data
 * @param PayloadLen - Length of the data pointed by PtrPayload
 * @param Status     - Command status for Credits response.
 * @param Flags      - Flags value for completion mode (Wait or no-wait).
 *
 * @return PMG_STATUS
 *****************************************************************************/
static U16
cliCreditsGetCB(
    U32 Context,
    PU8 PtrPayload,
    U32 PayloadLen,
    U16 Status,
    U32 Flags
    )
{
    PMG_STATUS              retStatus = PMG_STATUS_SUCCESS;
    PTR_CREDITSGET_CONTEXT  ptrContext = (PTR_CREDITSGET_CONTEXT)Context;
    PTR_CLI_SESSION_INFO    ptrSessionInfo;

    if (ptrContext == NULL)
    {
        return retStatus;
    }

    ptrSessionInfo = ptrContext->PtrSessionInfo;

    if ( (PtrPayload == NULL) || (Status != SMAPI_STATUS_SUCCESS) )
    {
        fprintf(&(ptrSessionInfo->OutFileHandle), "CreditsGet Failed (status = 0x%x)\r\n", Status);
        /* Return Success indicating Call back processed successfully */
        return retStatus;
    }

    if( ptrContext->CmdId == SMAPI_CMD_SETUP_CREDIT_CAPTURE )
    {
        PTR_SMAPI_CREDIT_SETUP_RESPONSE PtrSetupResp = (PTR_SMAPI_CREDIT_SETUP_RESPONSE)PtrPayload;
        if (PtrSetupResp->Status == SMAPI_STATUS_SUCCESS)
        {
            fprintf(&(ptrSessionInfo->OutFileHandle), "Credit Setup Success\r\n");
        }
        else
        {
            fprintf(&(ptrSessionInfo->OutFileHandle), "Credit Setup Failed (status = 0x%X)\r\n", PtrSetupResp->Status);
        }
    }

    if( ptrContext->CmdId == SMAPI_CMD_GET_CREDIT_DATA)
    {
        PTR_SMAPI_CREDIT_GET_DATA_RESPONSE PtrGetDataResp = (PTR_SMAPI_CREDIT_GET_DATA_RESPONSE)PtrPayload;
        if (PtrGetDataResp->Status == SMAPI_STATUS_SUCCESS)
        {
            fprintf(&(ptrSessionInfo->OutFileHandle), "Timestamp 0x%08x_%08x PacketType %d HdrCredits %d PayloadCredits %d\r\n",
                    PtrGetDataResp->TimeStamp.high32, PtrGetDataResp->TimeStamp.low32, PtrGetDataResp->PacketType,
                    PtrGetDataResp->HdrCredit, PtrGetDataResp->PayloadCredit);
        }
        else
        {
            fprintf(&(ptrSessionInfo->OutFileHandle), "Credit Setup Failed (status = 0x%X)\r\n", PtrGetDataResp->Status);
        }

    }

    haliFree(PtrPayload);

    return retStatus;
}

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
 * @retval CLI_STATUS_FAILED                Command failed.
 * @retval CLI_STATUS_INSUFF_MEM            Insufficient memory for allocation
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliCreditsGet( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    U32                      idx, port, retVal = 0;
    char                     invalidChar;
    U32                      portNum, packetType, count;
    SMAPI_STATUS             smStatus;
    CLI_STATUS               cliStatus = CLI_STATUS_SUCCESS;
    SM_API_INTF_CMD_REQ      smApiIntfCmdReq = {0};
    PTR_CREDITSGET_CONTEXT   ptrContext;
    PMG_PORT_MASK_T( portMask );

    if( pmgiGetOperatingMode() == PMG_SW_MODE_BASE_NO_FW )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nCreditsGet is not supported in BSW mode\r\n\r\n");
        return CLI_STATUS_SUCCESS;
    }

    smApiIntfCmdReq.CliDebug = TRUE;

    // No transport header needed for CLI
    smApiIntfCmdReq.TransRspHdrLenBytes = smApiIntfCmdReq.TransMaxPayloadBytes = 0;

    /* Check for number of parameters */
    if ( PtrSessionInfo->TokenInCmdRcd == 4 )
    {
        PTR_SMAPI_CREDIT_SETUP_REQUEST ptrCreditSetup = NULL;
        PTR_SMAPI_CREDIT_GET_DATA_REQUEST ptrCreditGetData = NULL;

        ptrContext = (CREDITSGET_CONTEXT *)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(CREDITSGET_CONTEXT));

        if ( ptrContext == NULL )
        {
            return CLI_STATUS_INSUFF_MEM;
        }

        smApiIntfCmdReq.Context = (U32)(U32 *)ptrContext;
        ptrContext->PtrSessionInfo = PtrSessionInfo;

        ptrCreditSetup =
                (SMAPI_CREDIT_SETUP_REQUEST *)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_CREDIT_SETUP_REQUEST));

        if ( ptrCreditSetup == NULL )
        {
            haliFree(ptrContext);
            return CLI_STATUS_INSUFF_MEM;
        }

        memset(ptrCreditSetup, 0, sizeof(SMAPI_CREDIT_SETUP_REQUEST));

        ptrCreditGetData =
                (SMAPI_CREDIT_GET_DATA_REQUEST *)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_CREDIT_GET_DATA_REQUEST));

        if ( ptrCreditGetData == NULL )
        {
            haliFree(ptrContext);
            haliFree(ptrCreditSetup);
            return CLI_STATUS_INSUFF_MEM;
        }

        memset(ptrCreditGetData, 0, sizeof(SMAPI_CREDIT_GET_DATA_REQUEST));

        /* Get valid port mask */
        PMG_PORT_MASK_CLEAR_ALL( portMask );
        pmgiGetPortMask( PMG_PORT_MASK_FILTER_ENABLED, portMask );

        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[1],
                 "%d%c", &portNum, &invalidChar);
        if ( (retVal != 1) || (portNum >= PMG_MAX_PORT) || !PMG_PORT_MASK_TEST( portMask, portNum ) )
        {
            BOOL first = TRUE;
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nValid port num are ");
            for(port = 0; port < PMG_MAX_PORT; port++)
            {
                if( PMG_PORT_MASK_TEST( portMask, port ) )
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle), "%s %d", ((first) ? "" : ","), port);
                    first = FALSE;
                }
            }
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
            haliFree(ptrContext);
            haliFree(ptrCreditSetup);
            haliFree(ptrCreditGetData);
            return( CLI_STATUS_INVALID_PARAMETER );
        }

        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                 "%d%c", &packetType, &invalidChar);
        if ( (retVal != 1) || (packetType >= SMAPI_CREDIT_PACKET_TYPE_MAX ))
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nValid packet types are 0 to %d.\r\n ",
                    SMAPI_CREDIT_PACKET_TYPE_MAX - 1);
            haliFree(ptrContext);
            haliFree(ptrCreditSetup);
            haliFree(ptrCreditGetData);
            return( CLI_STATUS_INVALID_PARAMETER );
        }

        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
                 "%d%c", &count, &invalidChar);
        if ( (retVal != 1) || (count < 1) || (count > 20) )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nValid counts are 1 to 20.\r\n ");
            haliFree(ptrContext);
            haliFree(ptrCreditSetup);
            haliFree(ptrCreditGetData);
            return( CLI_STATUS_INVALID_PARAMETER );
        }

        ptrCreditSetup->PortNum = portNum;
        ptrCreditSetup->Opcode = SMAPI_CREDIT_SETUP_OPCODE_START;
        ptrCreditSetup->PacketType = packetType;
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\n CreditsGet Parameters port %d packet type %d count %d\r\n",
                ptrCreditSetup->PortNum, ptrCreditSetup->PacketType, count);

        ptrCreditGetData->PortNum = portNum;

        // Set SM_API command specific field
        smApiIntfCmdReq.CmdId = SMAPI_CMD_SETUP_CREDIT_CAPTURE;
        smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_CREDIT_SETUP_REQUEST);
        smApiIntfCmdReq.smApiSendRspCbFunc = cliCreditsGetCB;
        ptrContext->CmdId = SMAPI_CMD_SETUP_CREDIT_CAPTURE;
        smStatus = smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrCreditSetup);
        if ((smStatus != PMG_STATUS_SUCCESS) || (!smApiIntfCmdReq.SmApiResponseSent))
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: CreditSetup failed (status=%d, Resp Sent=%d)\r\n",
                    smStatus,smApiIntfCmdReq.SmApiResponseSent);
            return CLI_STATUS_FAILED;
        }

        for (idx = 1; idx <= count; idx++)
        {
            // Set SM_API command specific field
            smApiIntfCmdReq.CmdId = SMAPI_CMD_GET_CREDIT_DATA;
            smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_CREDIT_GET_DATA_REQUEST);
            smApiIntfCmdReq.smApiSendRspCbFunc = cliCreditsGetCB;
            ptrContext->CmdId = SMAPI_CMD_GET_CREDIT_DATA;
            smStatus = smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrCreditGetData);
            if ((smStatus != PMG_STATUS_SUCCESS) || (!smApiIntfCmdReq.SmApiResponseSent))
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "ERROR: CreditGetData failed (status=%d, Resp Sent=%d)\r\n",
                        smStatus,smApiIntfCmdReq.SmApiResponseSent);
            }
        }

        ptrCreditSetup->Opcode = SMAPI_CREDIT_SETUP_OPCODE_STOP;

        // Set SM_API command specific field
        smApiIntfCmdReq.CmdId = SMAPI_CMD_SETUP_CREDIT_CAPTURE;
        smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_CREDIT_SETUP_REQUEST);
        smApiIntfCmdReq.smApiSendRspCbFunc = cliCreditsGetCB;
        ptrContext->CmdId = SMAPI_CMD_SETUP_CREDIT_CAPTURE;
        smStatus = smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrCreditSetup);
        if ((smStatus != PMG_STATUS_SUCCESS) || (!smApiIntfCmdReq.SmApiResponseSent))
        {
            fprintf(&(PtrSessionInfo->OutFileHandle),
                    "ERROR: CreditSetup failed (status=%d, Resp Sent=%d)\r\n",
                    smStatus,smApiIntfCmdReq.SmApiResponseSent);
        }

        haliFree(ptrCreditSetup);
        haliFree(ptrCreditGetData);
        haliFree(ptrContext);
    }
    else
    {
         fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nEntered %d params. Try help CreditsGet.\r\n ", PtrSessionInfo->TokenInCmdRcd);
         return CLI_STATUS_INVALID_PARAM_NUM;
    }

    return cliStatus;
}

/**
 *
 * @Name:   cliHistoryBufferCB()
 *
 * @Description: This is the callback function that will be invoked by the SMAPI
 *               command handler once the response payload is ready to be sent back
 *               The function takes a pointer to the response payload that includes
 *               a transport header. The transport header will be initialized by the
 *               function based on the context.
 *
 * @param Context    - Context value passed into interface request.
 * @param PtrPayload - Pointer to the payload data
 * @param PayloadLen - Length of the data pointed by PtrPayload
 * @param Status     - Command status for Credits response.
 * @param Flags      - Flags value for completion mode (Wait or no-wait).
 *
 * @return CLI_STATUS_SUCCESS
 *****************************************************************************/
static U16
cliHistoryBufferCB(
    U32 Context,
    PU8 PtrPayload,
    U32 PayloadLen,
    U16 Status,
    U32 Flags
    )
{
    PTR_HISTORY_BUFFER_CONTEXT  ptrContext = (PTR_HISTORY_BUFFER_CONTEXT)Context;
    PTR_CLI_SESSION_INFO        ptrSessionInfo;

    if (ptrContext == NULL)
    {
        return CLI_STATUS_SUCCESS;
    }

    ptrSessionInfo = ptrContext->PtrSessionInfo;

    if ( (PtrPayload == NULL) || (Status != SMAPI_STATUS_SUCCESS) )
    {
        fprintf(&(ptrSessionInfo->OutFileHandle), "History buffer command failed (status = 0x%x)\r\n", Status);
        /* Return Success indicating Call back processed successfully */
        return CLI_STATUS_SUCCESS;
    }

    if( ptrContext->CmdId == SMAPI_CMD_GET_SW_HISTORY_BUFFER_ATTRIBUTES )
    {
        PTR_SMAPI_GET_SWITCH_HISTORY_BUFFER_ATTRIBUTES_RESP ptrResp = (PTR_SMAPI_GET_SWITCH_HISTORY_BUFFER_ATTRIBUTES_RESP)PtrPayload;
        if (ptrResp->Status == SMAPI_STATUS_SUCCESS)
        {
            fprintf( &(ptrSessionInfo->OutFileHandle),
                     "\r\n"
                     "-------------------------\r\n"
                     "HISTORY BUFFER INFO : Total Buffers %d\r\n"
                     "-------------------------\r\n\n", ptrResp->NoOfBuffers );
            fprintf( &(ptrSessionInfo->OutFileHandle), "BufferId  : %d \r\n", ptrResp->BufferAttribute[0].BufferId);
            fprintf( &(ptrSessionInfo->OutFileHandle), "Total Buffer size    : %d Bytes\r\n", ptrResp->BufferAttribute[0].TotalSize);
            fprintf( &(ptrSessionInfo->OutFileHandle), "Total Entries        : %d\r\n", ptrResp->BufferAttribute[0].Count);
            fprintf( &(ptrSessionInfo->OutFileHandle), "Free Space           : %d Bytes\r\n", ptrResp->BufferAttribute[0].FreeSpace);
            fprintf( &(ptrSessionInfo->OutFileHandle), "Rollover count       : %d\r\n", ptrResp->BufferAttribute[0].RolloverCount);
            fprintf( &(ptrSessionInfo->OutFileHandle), "Flags                : RollOver%s\r\n\n",
                      (ptrResp->BufferAttribute[0].ConfigOptions & HAL_HISTORY_BUFFER_OVERWRITE_EN) ? "+" :"-");
        }
        else
        {
            fprintf(&(ptrSessionInfo->OutFileHandle), "Get History Buffer Attribute failed (status = 0x%X)\r\n", ptrResp->Status);
        }
    }

    else if( ptrContext->CmdId == SMAPI_CMD_GET_HISTORY_BUFFER_ENTRIES)
    {
        PTR_SMAPI_GET_HISTORY_BUFFER_ENTRIES_RESP ptrResp = (PTR_SMAPI_GET_HISTORY_BUFFER_ENTRIES_RESP)PtrPayload;
        if (ptrResp->Status == SMAPI_STATUS_SUCCESS)
        {

            U16  totalEntryCount = 0, count = 0;
            U64  timestamp;
            U8   *memoryPtr = NULL;
            U8   *payloadPtr = NULL;
            U8   newline = 0;
            CHAR dateStr[80];

            totalEntryCount = ptrResp->Count;
            memoryPtr = (U8 *)ptrResp->Payload;

            fprintf( &(ptrSessionInfo->OutFileHandle), "Number of Entries retrieved     : %d\r\n", ptrResp->Count);
            fprintf( &(ptrSessionInfo->OutFileHandle), "Remaining Entries in buffer     : %d\r\n", ptrResp->RemainingEntriesCount);
            fprintf( &(ptrSessionInfo->OutFileHandle), "Size of Remaining Entries       : %d\r\n", ptrResp->RemainingEntriesSize);
            fprintf( &(ptrSessionInfo->OutFileHandle), "Number of times Buffer overran  : %d\r\n", ptrResp->RolloverCount);

            if (ptrResp->Count)
            {

                fprintf( &(ptrSessionInfo->OutFileHandle),
                    "\r\n"
                    "==============================================================================================================\r\n"
                    "      Date and Time           Category     Sub      Port    Payload                   Payload\r\n"
                    "                                         Category          Length(DW)\r\n"
                    "==============================================================================================================\r\n");

                 while(totalEntryCount)
                 {
                    count = 0;
                    timestamp.Field.High = ((HALI_HISTORY_BUFFER_ENTRY_HEADER *)memoryPtr)->TimestampHigh;
                    timestamp.Field.Low = ((HALI_HISTORY_BUFFER_ENTRY_HEADER *)memoryPtr)->TimestampLow;

                    haliHealthCreateTimeStampString( timestamp, dateStr );

                    fprintf(&(ptrSessionInfo->OutFileHandle),
                     "%25s      %04Xh      %04Xh      %03d      %03d      ",
                         dateStr,
                         ((HALI_HISTORY_BUFFER_ENTRY_HEADER *)memoryPtr)->Category,
                         ((HALI_HISTORY_BUFFER_ENTRY_HEADER *)memoryPtr)->SubCategory,
                         ((HALI_HISTORY_BUFFER_ENTRY_HEADER *)memoryPtr)->Port,
                         ((HALI_HISTORY_BUFFER_ENTRY_HEADER *)memoryPtr)->PayloadLengthInDw);

                    payloadPtr = memoryPtr + sizeof(HALI_HISTORY_BUFFER_ENTRY_HEADER);

                    // Reset the newline value, for the entries with no payload
                    newline = 0;

                    while (count < ((HALI_HISTORY_BUFFER_ENTRY_HEADER *)memoryPtr)->PayloadLengthInDw)
                    {
                        newline = 0;
                        if ((count != 0) &&  (count % HAL_HISTORY_BUFFER_PAYLOAD_DW_PER_LINE == 0))
                        {
                            fprintf(&(ptrSessionInfo->OutFileHandle),
                                "                                                                       ");
                        }

                        fprintf(&(ptrSessionInfo->OutFileHandle),"  %08X",(U32)(*((PU32*)payloadPtr)));
                        payloadPtr += sizeof(U32);

                        if  (count % HAL_HISTORY_BUFFER_PAYLOAD_DW_PER_LINE == (HAL_HISTORY_BUFFER_PAYLOAD_DW_PER_LINE - 1))
                        {
                            fprintf(&(ptrSessionInfo->OutFileHandle),"\r\n");
                            newline = 1;
                        }
                        count++;
                    }

                    if (newline == 0)
                    {
                        fprintf(&(ptrSessionInfo->OutFileHandle),"\r\n");
                    }

                    memoryPtr += HAL_GET_HISTORY_BUFFER_ENTRY_SIZE(memoryPtr);
                    totalEntryCount--;
                }
            }
            else
            {
                fprintf(&(ptrSessionInfo->OutFileHandle), "No Entries retrieved from the History Buffer\r\n");
            }
        }
        else
        {
            fprintf(&(ptrSessionInfo->OutFileHandle), "Get History Buffer Entries failed (status = 0x%X)\r\n", ptrResp->Status);
        }
    }

    haliFree(PtrPayload);

    return CLI_STATUS_SUCCESS;
}


/**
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
CLI_STATUS cliHistoryBuffer( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS                  status     = CLI_STATUS_SUCCESS;
    SMAPI_STATUS                smStatus   = SMAPI_STATUS_SUCCESS;
    HALI_HISTORY_BUFFER_STATUS  haliStatus = HALI_HISTORY_BUFFER_SUCCESS;
    SM_API_INTF_CMD_REQ         smApiIntfCmdReq = {0};
    U8                          retVal = 0;
    U32                         tempVal = 0;
    U8                          invalidChar = 0;
    PTR_HISTORY_BUFFER_CONTEXT  ptrContext = NULL;

    if( pmgiGetOperatingMode() == PMG_SW_MODE_BASE_NO_FW )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nHistory Buffer is not supported in unmanaged BSW mode\r\n\r\n");
        return status;
    }

    smApiIntfCmdReq.CliDebug = TRUE;

    // No transport header needed for CLI
    smApiIntfCmdReq.TransRspHdrLenBytes = smApiIntfCmdReq.TransMaxPayloadBytes = 0;


    /* Check for minimum number of parameters */
    if ( PtrSessionInfo->TokenInCmdRcd > 1 )
    {
        if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "clear") == 0)
        {
            PTR_SMAPI_CLEAR_HISTORY_BUFFER_REQ ptrClearHistoryBufferReq = NULL;

            do
            {
                if ( PtrSessionInfo->TokenInCmdRcd != 3 )
                {
                    status =  CLI_STATUS_INVALID_PARAMETER;
                    break;
                }

                fprintf(&(PtrSessionInfo->OutFileHandle), "\nClear History Buffer Entries ..... ");

                ptrClearHistoryBufferReq =
                        (PTR_SMAPI_CLEAR_HISTORY_BUFFER_REQ)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_CLEAR_HISTORY_BUFFER_REQ));

                if ( ptrClearHistoryBufferReq == NULL )
                {
                    status = CLI_STATUS_INSUFF_MEM;
                    break;
                }

                memset(ptrClearHistoryBufferReq, 0, sizeof(SMAPI_CLEAR_HISTORY_BUFFER_REQ));

                retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                     &tempVal, &invalidChar );
                if (retVal != 1)
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }
                ptrClearHistoryBufferReq->BufferID = tempVal;

                // Set SM_API command specific field
                smApiIntfCmdReq.CmdId = SMAPI_CMD_CLEAR_HISTORY_BUFFER;
                smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_CLEAR_HISTORY_BUFFER_REQ);
                smApiIntfCmdReq.smApiSendRspCbFunc = NULL;
                smStatus = smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrClearHistoryBufferReq);
                if ((smStatus != SMAPI_STATUS_SUCCESS))
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "ERROR: History buffer clear failed (status=%d, Resp Sent=%d)\r\n",
                            smStatus,smApiIntfCmdReq.SmApiResponseSent);
                    status = CLI_STATUS_FAILED;
                    break;
                }
            }while(0);
            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n\n", (status == CLI_STATUS_SUCCESS) ? "Done" : "Error");

            if (ptrClearHistoryBufferReq)
            {
                haliFree(ptrClearHistoryBufferReq);
            }
            return status;
        }
        else if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "configure") == 0)
        {
            PTR_SMAPI_CONFIGURE_HISTORY_BUFFER_REQ ptrConfigureHistoryBufferReq = NULL;

            do
            {
                if ( PtrSessionInfo->TokenInCmdRcd != 4 )
                {
                    status =  CLI_STATUS_INVALID_PARAMETER;
                    break;
                }

                fprintf(&(PtrSessionInfo->OutFileHandle), "\nConfigure History buffer ..... ");

                ptrConfigureHistoryBufferReq =
                        (PTR_SMAPI_CONFIGURE_HISTORY_BUFFER_REQ)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_CONFIGURE_HISTORY_BUFFER_REQ));

                if ( ptrConfigureHistoryBufferReq == NULL )
                {
                    status = CLI_STATUS_INSUFF_MEM;
                    break;
                }

                memset(ptrConfigureHistoryBufferReq, 0, sizeof(SMAPI_CONFIGURE_HISTORY_BUFFER_REQ));

                retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                     &tempVal, &invalidChar );
                if (retVal != 1)
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }
                ptrConfigureHistoryBufferReq->BufferID = tempVal;

                retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[3], "%x%c",
                     &tempVal, &invalidChar );
                if (retVal != 1)
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }
                if((tempVal != 0x2) && (tempVal != 0x0))
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }
                ptrConfigureHistoryBufferReq->ConfigOptions = tempVal;

                // Set SM_API command specific field
                smApiIntfCmdReq.CmdId = SMAPI_CMD_CONFIGURE_HISTORY_BUFFER;
                smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_CONFIGURE_HISTORY_BUFFER_REQ);
                smApiIntfCmdReq.smApiSendRspCbFunc = NULL;
                smStatus = smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrConfigureHistoryBufferReq);
                if ((smStatus != SMAPI_STATUS_SUCCESS))
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "ERROR: History buffer configure failed (status=%d, Resp Sent=%d)\r\n",
                            smStatus,smApiIntfCmdReq.SmApiResponseSent);
                    status = CLI_STATUS_FAILED;
                    break;
                }
            }while(0);

            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n\n", (status == CLI_STATUS_SUCCESS) ? "Done" : "Error");

            if (ptrConfigureHistoryBufferReq)
            {
                haliFree(ptrConfigureHistoryBufferReq);
            }
            return status;
        }
        else if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "addentry") == 0)
        {
            U8* ptrEntry    = NULL;
            U32 pattern     = 0;
            U64 sysClock;
            HALI_HISTORY_BUFFER_ENTRY_HEADER *entryHdr;

            do
            {
                if ( PtrSessionInfo->TokenInCmdRcd != 6 )
                {
                    status =  CLI_STATUS_INVALID_PARAMETER;
                    break;
                }

                fprintf(&(PtrSessionInfo->OutFileHandle), "\nAdding History buffer Entry ..... ");

                retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[5], "%d%c",
                     &tempVal, &invalidChar );
                if (retVal != 1)
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }

                if(tempVal > 255)
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }
                ptrEntry = haliMalloc ( HALI_MEMORY_ID_IMEM, ( sizeof(HALI_HISTORY_BUFFER_ENTRY_HEADER) + (tempVal * sizeof(U32))));
                entryHdr = (HALI_HISTORY_BUFFER_ENTRY_HEADER *)ptrEntry;
                entryHdr->PayloadLengthInDw = (U8)(tempVal & 0xFF);

                retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                     &tempVal, &invalidChar );
                if (retVal != 1)
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }
                // Ignore BufferId for now

                retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[3], "%d%c",
                     &tempVal, &invalidChar );
                if (retVal != 1)
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }
                if(tempVal > 144)
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }
                entryHdr->Port = (U8)(tempVal & 0xFF);

                retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[4], "%x%c",
                     &tempVal, &invalidChar );
                if (retVal != 1)
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }

                sysClock = haliOsGetSystemClock();
                entryHdr->TimestampHigh = sysClock.Field.High;
                entryHdr->TimestampLow =  sysClock.Field.Low;
                entryHdr->Category = tempVal & 0xFFFF;
                entryHdr->SubCategory = (tempVal >> 16) & 0xFFFF;

                pattern = (entryHdr->Port) | (entryHdr->Port << 8)  | (entryHdr->Port << 16)  | (entryHdr->Port << 24);
                memset ((ptrEntry + sizeof(HALI_HISTORY_BUFFER_ENTRY_HEADER)), pattern, (entryHdr->PayloadLengthInDw * sizeof(U32)));

                // Added the entry to the history buffer
                haliStatus = haliHistoryBufferAddEvent((HALI_HISTORY_BUFFER_ENTRY_HEADER *)ptrEntry);
                if ((haliStatus != HALI_HISTORY_BUFFER_SUCCESS))
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "ERROR: History buffer add event failed (status=%d)\r\n",
                            haliStatus);
                    status = CLI_STATUS_FAILED;
                    break;
                }
            }while(0);

            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n\n", (status == CLI_STATUS_SUCCESS) ? "Done" : "Error");

            if (ptrEntry)
            {
                haliFree(ptrEntry);
            }
            return status;
        }
        else if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "getentries") == 0)
        {
            PTR_SMAPI_GET_HISTORY_BUFFER_ENTRIES_REQ ptrGetHistoryBufferEntriesReq = NULL;

            do
            {
                if ( PtrSessionInfo->TokenInCmdRcd != 4 )
                {
                    status =  CLI_STATUS_INVALID_PARAMETER;
                    break;
                }

                ptrGetHistoryBufferEntriesReq =
                        (PTR_SMAPI_GET_HISTORY_BUFFER_ENTRIES_REQ)haliMalloc(HALI_MEMORY_ID_IMEM, \
                         sizeof(SMAPI_GET_HISTORY_BUFFER_ENTRIES_REQ));

                if ( ptrGetHistoryBufferEntriesReq == NULL )
                {
                    status = CLI_STATUS_INSUFF_MEM;
                    break;
                }

                ptrContext = (HISTORY_BUFFER_CONTEXT *)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(HISTORY_BUFFER_CONTEXT));
                if ( ptrContext == NULL )
                {
                    status = CLI_STATUS_INSUFF_MEM;
                    break;
                }
                smApiIntfCmdReq.Context = (U32)(U32 *)ptrContext;
                ptrContext->PtrSessionInfo = PtrSessionInfo;

                memset(ptrGetHistoryBufferEntriesReq, 0, sizeof(SMAPI_GET_HISTORY_BUFFER_ENTRIES_REQ));

                retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                     &tempVal, &invalidChar );
                if (retVal != 1)
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }
                ptrGetHistoryBufferEntriesReq->BufferID = tempVal;

                retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[3], "%d%c",
                     &tempVal, &invalidChar );
                if (retVal != 1)
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }
                if(tempVal > 10)
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }
                ptrGetHistoryBufferEntriesReq->Count = tempVal & 0xFFFF;
                ptrGetHistoryBufferEntriesReq->Attributes = SMAPI_HISTORY_BUFFER_ATTRIBUTE_END;

                // Set the length to get entries of each payload size of 64 DWs
                smApiIntfCmdReq.TransMaxPayloadBytes = sizeof (SMAPI_GET_HISTORY_BUFFER_ENTRIES_RESP) + \
                                (ptrGetHistoryBufferEntriesReq->Count * sizeof(HALI_HISTORY_BUFFER_ENTRY_HEADER)) + \
                                (ptrGetHistoryBufferEntriesReq->Count * (64 * sizeof(U32)));

                // Set SM_API command specific field
                smApiIntfCmdReq.CmdId = SMAPI_CMD_GET_HISTORY_BUFFER_ENTRIES;
                smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_GET_HISTORY_BUFFER_ENTRIES_REQ);
                smApiIntfCmdReq.smApiSendRspCbFunc = cliHistoryBufferCB;
                ptrContext->CmdId = smApiIntfCmdReq.CmdId;
                smStatus = smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrGetHistoryBufferEntriesReq);
                if ((smStatus != SMAPI_STATUS_SUCCESS))
                {
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                            "ERROR: History buffer Get entries failed (status=%d, Resp Sent=%d)\r\n",
                            smStatus,smApiIntfCmdReq.SmApiResponseSent);
                    status = CLI_STATUS_FAILED;
                    break;
                }
            }while(0);

            fprintf(&(PtrSessionInfo->OutFileHandle), "\nGet History Buffer Entries ..... %s\r\n\n", (status == CLI_STATUS_SUCCESS) ? "Done" : "Error");

            if (ptrGetHistoryBufferEntriesReq)
            {
                haliFree(ptrGetHistoryBufferEntriesReq);
            }
            if (ptrContext)
            {
                haliFree(ptrContext);
            }
            return status;
        }
        else if (strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "addentries") == 0)
        {
            U8* ptrEntry    = NULL;
            U32 pattern     = 0;
            U32 delay       = 0;
            U32 count       = 0;
            U32 totalCount  = 0;
            U64 sysClock;
            HALI_HISTORY_BUFFER_ENTRY_HEADER *entryHdr;

            do
            {
                if (( PtrSessionInfo->TokenInCmdRcd != 4 ) && ( PtrSessionInfo->TokenInCmdRcd != 5 ))
                {
                    status =  CLI_STATUS_INVALID_PARAMETER;
                    break;
                }

                retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[2], "%x%c",
                     &tempVal, &invalidChar );
                if (retVal != 1)
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }
                // Ignore bufferId now

                retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[3], "%x%c",
                     &tempVal, &invalidChar );
                if (retVal != 1)
                {
                    status = CLI_STATUS_INVALID_PARAMETER;
                    break;
                }
                totalCount = tempVal;

                if (PtrSessionInfo->TokenInCmdRcd == 5 ) {
                    retVal = sscanf( (const char *)PtrSessionInfo->PtrCmdParams[4], "%x%c",
                         &tempVal, &invalidChar );
                    if (retVal != 1)
                    {
                        status = CLI_STATUS_INVALID_PARAMETER;
                        break;
                    }
                    delay = tempVal;
                }

                if (delay == 0)
                {
                    delay = 1;
                }

                fprintf(&(PtrSessionInfo->OutFileHandle), "\nAdding %d entries with %ds delay ..... ", totalCount, delay);

                ptrEntry = haliMalloc ( HALI_MEMORY_ID_IMEM, ( sizeof(HALI_HISTORY_BUFFER_ENTRY_HEADER) + (0x10 * sizeof(U32))));
                entryHdr = (HALI_HISTORY_BUFFER_ENTRY_HEADER *)ptrEntry;

                do
                {
                    sysClock = haliOsGetSystemClock();
                    entryHdr->PayloadLengthInDw = (sysClock.Field.Low & 0xF);
                    entryHdr->Port = (sysClock.Field.Low & 0xFF);
                    entryHdr->TimestampHigh = sysClock.Field.High;
                    entryHdr->TimestampLow =  sysClock.Field.Low;
                    entryHdr->Category = (sysClock.Field.Low >> 8) & 0xFF;
                    entryHdr->SubCategory = (sysClock.Field.Low >> 16) & 0xFF;

                    pattern = (entryHdr->Port) | (entryHdr->Port << 8)  | (entryHdr->Port << 16)  | (entryHdr->Port << 24);
                    memset ((ptrEntry + sizeof(HALI_HISTORY_BUFFER_ENTRY_HEADER)), pattern, (entryHdr->PayloadLengthInDw * sizeof(U32)));

                    // Added the entry to the history buffer
                    haliStatus = haliHistoryBufferAddEvent((HALI_HISTORY_BUFFER_ENTRY_HEADER *)ptrEntry);
                    if ((haliStatus != HALI_HISTORY_BUFFER_SUCCESS))
                    {
                        fprintf(&(PtrSessionInfo->OutFileHandle),
                                "ERROR: History buffer add event failed (status=%d)\r\n",
                                haliStatus);
                        status = CLI_STATUS_FAILED;
                        break;
                    }
                    haliDelayUSec( delay * 100000 );
                    count++;
                    fprintf(&(PtrSessionInfo->OutFileHandle),
                                "Added entry %d\r\n",
                                count);
                }while(count < totalCount);
            }while(0);

            fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n\n", (status == CLI_STATUS_SUCCESS) ? "Done" : "Error");

            if (ptrEntry)
            {
                haliFree(ptrEntry);
            }
            return status;
        }
        else
        {
             fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help historybuffer\r\n");
             return CLI_STATUS_INVALID_SYNTAX;
        }
    }
    else
    {
        PTR_SMAPI_GET_SWITCH_HISTORY_BUFFER_ATTRIBUTES_REQ ptrGetHistoryBufferAttrReq = NULL;

        do
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\nGet Switch History Buffer Attributes ..... ");

            ptrGetHistoryBufferAttrReq =
                    (PTR_SMAPI_GET_SWITCH_HISTORY_BUFFER_ATTRIBUTES_REQ)haliMalloc(HALI_MEMORY_ID_IMEM, \
                     sizeof(SMAPI_GET_SWITCH_HISTORY_BUFFER_ATTRIBUTES_REQ));

            if ( ptrGetHistoryBufferAttrReq == NULL )
            {
                status = CLI_STATUS_INSUFF_MEM;
                break;
            }

            ptrContext = (HISTORY_BUFFER_CONTEXT *)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(HISTORY_BUFFER_CONTEXT));
            if ( ptrContext == NULL )
            {
                status = CLI_STATUS_INSUFF_MEM;
                break;
            }
            smApiIntfCmdReq.Context = (U32)(U32 *)ptrContext;
            ptrContext->PtrSessionInfo = PtrSessionInfo;

            memset(ptrGetHistoryBufferAttrReq, 0, sizeof(SMAPI_GET_SWITCH_HISTORY_BUFFER_ATTRIBUTES_REQ));

            // Set SM_API command specific field
            smApiIntfCmdReq.CmdId = SMAPI_CMD_GET_SW_HISTORY_BUFFER_ATTRIBUTES;
            smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_GET_SWITCH_HISTORY_BUFFER_ATTRIBUTES_REQ);
            smApiIntfCmdReq.smApiSendRspCbFunc = cliHistoryBufferCB;
            ptrContext->CmdId = smApiIntfCmdReq.CmdId;
            smStatus = smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrGetHistoryBufferAttrReq);
            if ((smStatus != SMAPI_STATUS_SUCCESS))
            {
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "ERROR: Get Switch History buffer attributes (status=%d, Resp Sent=%d)\r\n",
                        smStatus,smApiIntfCmdReq.SmApiResponseSent);
                status = CLI_STATUS_FAILED;
                break;
            }
        } while(0);

        fprintf(&(PtrSessionInfo->OutFileHandle), "%s\r\n\n", (status == CLI_STATUS_SUCCESS) ? "Done" : "Error");

        if (ptrGetHistoryBufferAttrReq)
        {
            haliFree(ptrGetHistoryBufferAttrReq);
        }
        if (ptrContext)
        {
            haliFree(ptrContext);
        }
        return status;
    }
}


/*******************************************************************************
 *
 * @Name:   cliGetTagSBTimeout()
 *
 * @Description:  This function is used in cli to configure TagSBTimeout.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS                  The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM        Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER        Invalid parameter passed
 * @retval CLI_STATUS_INSUFF_MEM               Insufficient memory for allocation
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS
cliGetTagSBTimeout( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS              cliStatus = CLI_STATUS_SUCCESS;
    SMAPI_CMD_GET_TAG_SB_TIMEOUT_REQ   *ptrGetTimeoutReq = NULL;
    SM_API_INTF_CMD_REQ     smApiIntfCmdReq = {0};
    U32                     stationNum;
    char                    invalidChar;
    int                     retVal = 0;

    if (PtrSessionInfo->TokenInCmdRcd < 2)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help getsbtimeout\r\n");
        return CLI_STATUS_INVALID_PARAM_NUM;
    }

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[1],
                    "%u%c", &stationNum, &invalidChar);

    if ((retVal != 1) || (stationNum >= PMG_MAX_STN))
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nERROR: Invalid station number, station number should be less than %d\r\n", PMG_MAX_STN);
        return(CLI_STATUS_INVALID_PARAMETER);
    }

    ptrGetTimeoutReq = (SMAPI_CMD_GET_TAG_SB_TIMEOUT_REQ*)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_CMD_GET_TAG_SB_TIMEOUT_REQ));
    if (ptrGetTimeoutReq == NULL)
    {
        return CLI_STATUS_INSUFF_MEM;
    }

    memset(ptrGetTimeoutReq, 0, sizeof(SMAPI_CMD_GET_TAG_SB_TIMEOUT_REQ));
    ptrGetTimeoutReq->QueryMode = 0; // Fixed to query only runtime data
    ptrGetTimeoutReq->StationNum = (U8)stationNum;

    // Set SM_API command specific field
    smApiIntfCmdReq.TransRspHdrLenBytes = sizeof(SMAPI_RSP_HDR);
    smApiIntfCmdReq.TransMaxPayloadBytes = 0;
    smApiIntfCmdReq.smApiSendRspCbFunc = NULL;
    smApiIntfCmdReq.Context = NULL;
    smApiIntfCmdReq.CliDebug = TRUE;
    smApiIntfCmdReq.CmdId = SMAPI_CMD_GET_TAG_SB_TIMEOUT;
    smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_CMD_GET_TAG_SB_TIMEOUT_REQ);

    smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrGetTimeoutReq);

    haliFree(ptrGetTimeoutReq);

    return cliStatus;
}

/*******************************************************************************
 *
 * @Name:   cliSetTagSBTimeout()
 *
 * @Description:  This function is used in cli to monitor TagSBTimeout.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure.
 *
 * @retval CLI_STATUS_SUCCESS                  The function returned successfully
 * @retval CLI_STATUS_INVALID_PARAM_NUM        Invalid number of parameter passed
 * @retval CLI_STATUS_INVALID_PARAMETER        Invalid parameter passed
 * @retval CLI_STATUS_INSUFF_MEM               Insufficient memory for allocation
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS
cliSetTagSBTimeout( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    CLI_STATUS              cliStatus = CLI_STATUS_SUCCESS;
    SMAPI_CMD_SET_TAG_SB_TIMEOUT_REQ   *ptrSetTimeoutReq = NULL;
    SM_API_INTF_CMD_REQ     smApiIntfCmdReq = {0};
    U32                     updateMode;
    U32                     stationNum;
    U32                     timeoutVal;
    char                    invalidChar;
    int                     retVal = 0;

    if (PtrSessionInfo->TokenInCmdRcd != 4)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help setsbtimeout\r\n");
        return CLI_STATUS_INVALID_PARAM_NUM;
    }


    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[1],
                    "%u%c", &updateMode, &invalidChar);
    if ((retVal != 1) || (updateMode >= SMAPI_TIMEOUT_UPDATE_MODE_MAX))
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nERROR: Invalid update mode, update mode should be less than %d\r\n", SMAPI_TIMEOUT_UPDATE_MODE_MAX);
        return(CLI_STATUS_INVALID_PARAMETER);
    }

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                    "%u%c", &stationNum, &invalidChar);
    if ((retVal != 1) || (stationNum >= PMG_MAX_STN))
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nERROR: Invalid station number, station number should be less than %d\r\n", PMG_MAX_STN);
        return(CLI_STATUS_INVALID_PARAMETER);
    }

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
                    "%u%c", &timeoutVal, &invalidChar);
    if ((retVal != 1) || (timeoutVal > PMG_TAG_SB_TIMEOUT_MAX_MS))
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nERROR: Invalid timeout value, timeout can't be larger than %dms\r\n", PMG_TAG_SB_TIMEOUT_MAX_MS);
        return(CLI_STATUS_INVALID_PARAMETER);
    }

    ptrSetTimeoutReq = (SMAPI_CMD_SET_TAG_SB_TIMEOUT_REQ*)haliMalloc(HALI_MEMORY_ID_IMEM, sizeof(SMAPI_CMD_SET_TAG_SB_TIMEOUT_REQ));
    if (ptrSetTimeoutReq == NULL)
    {
        return CLI_STATUS_INSUFF_MEM;
    }

    memset(ptrSetTimeoutReq, 0, sizeof(SMAPI_CMD_SET_TAG_SB_TIMEOUT_REQ));
    ptrSetTimeoutReq->UpdateMode       = (U8)updateMode;
    ptrSetTimeoutReq->StationNum       = (U8)stationNum;
    ptrSetTimeoutReq->TimeoutVal       = (U16)timeoutVal;

    fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n update mode : %x, stn num : %x, timeout val : %d \r\n",
                                                ptrSetTimeoutReq->UpdateMode,
                                                ptrSetTimeoutReq->StationNum,
                                                ptrSetTimeoutReq->TimeoutVal);

    // Set SM_API command specific field
    smApiIntfCmdReq.TransRspHdrLenBytes = sizeof(SMAPI_RSP_HDR);
    smApiIntfCmdReq.TransMaxPayloadBytes = 0;
    smApiIntfCmdReq.smApiSendRspCbFunc = NULL;
    smApiIntfCmdReq.Context = NULL;
    smApiIntfCmdReq.CliDebug = TRUE;
    smApiIntfCmdReq.CmdId = SMAPI_CMD_SET_TAG_SB_TIMEOUT;
    smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_CMD_SET_TAG_SB_TIMEOUT_REQ);
    smApiCmdHandler(&smApiIntfCmdReq, (PU8)ptrSetTimeoutReq);

    haliFree(ptrSetTimeoutReq);

    return cliStatus;
}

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
CLI_STATUS cliSetupPerfMonitoring( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    SMAPI_STATUS                        smApiStatus         = SMAPI_STATUS_SUCCESS;
    SM_API_INTF_CMD_REQ                 smApiIntfCmdReq     = {0};
    SMAPI_SETUP_PERF_MONITORING_REQ     smApiPerfMonitReq   = {0};
    U8  retVal          = 0;
    U8  invalidChar     = 0;
    U8  idx             = 0;
    U32 reqParam        = 0;
    U32 portMaskDword   = 0;

    smApiIntfCmdReq.CliDebug = TRUE;
    smApiIntfCmdReq.CmdId = SMAPI_CMD_SETUP_PERF_MONITOR;
    smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_SETUP_PERF_MONITORING_REQ);

    memset(&(smApiPerfMonitReq), 0, sizeof(SMAPI_SETUP_PERF_MONITORING_REQ));

    /* Parse command arguments*/
    retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[1], "%d%c",
                                     &reqParam, &invalidChar);
    if ( retVal != 1 )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help perfmonitor. Interval is invalid. "
                    "Status: 0x%X\r\n", CLI_STATUS_INVALID_PARAMETER);
        return CLI_STATUS_INVALID_PARAMETER;
    }
    smApiPerfMonitReq.Interval = reqParam;

    retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[2], "%d%c",
                                             &reqParam, &invalidChar);
    if ( retVal != 1 )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help perfmonitor. Input for iterations is invalid. "
                    "Status: 0x%X\r\n", CLI_STATUS_INVALID_PARAMETER);
        return CLI_STATUS_INVALID_PARAMETER;
    }
    /* Make sure parameter is in valid range */
    if ( reqParam > 2 )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help perfmonitor. Number of iterations is invalid. "
                    "Status: 0x%X\r\n", CLI_STATUS_INVALID_PARAMETER);
        return CLI_STATUS_INVALID_PARAMETER;
    }

    smApiPerfMonitReq.Iterations = reqParam;

    retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[3], "%x%c",
                                             &reqParam, &invalidChar);
    if( retVal != 1 )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help perfmonitor. PerfdataBitmask is invalid. "
                    "Status: 0x%X\r\n", CLI_STATUS_INVALID_PARAMETER);
        return CLI_STATUS_INVALID_PARAMETER;
    }
    smApiPerfMonitReq.PerfDataBitmask = reqParam;

    portMaskDword = ((PMG_MAX_PORT) + 31) / 32;
    for (idx = 0; idx < portMaskDword; idx++)
    {
        retVal = sscanf((const char *)PtrSessionInfo->PtrCmdParams[(idx+4)], "%x%c",
                            &reqParam, &invalidChar);
        if( retVal != 1 )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help perfmonitor. Portmask is invalid. "
                        "Status: 0x%X\r\n", CLI_STATUS_INVALID_PARAMETER);
            return CLI_STATUS_INVALID_PARAMETER;
        }
        smApiPerfMonitReq.PortMask[idx] = reqParam;
    }

    smApiStatus = smApiCmdHandler(&smApiIntfCmdReq, (PU8)(&smApiPerfMonitReq));
    if ( smApiStatus != SMAPI_STATUS_SUCCESS )
    {
        fprintf( &(PtrSessionInfo->OutFileHandle),
            "\r\nERROR: command failed. SM API Status: 0x%X\r\n", (U32)smApiStatus );
            return CLI_STATUS_FAILED;
    }

    return CLI_STATUS_SUCCESS;
}

/*****************************************************************************************
 * @Name cliSetLinkSpeed()
 *
 * @Description: This function is used for setting up the link speed
 *               with SMAPI.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information structure
 *
 * @retval CLI_STATUS_SUCCESS               - For success
 * @retval CLI_STATUS_INVALID_PARAM_NUM     - Invalid number of parameters
 * @retval CLI_STATUS_INVALID_PARAMETER     - Invalid parameter passed
 * @retval CLI_STATUS_FAILED                - SMAPI returned failed SMAPI Status
 *
 * @note This function has multiple returns
 *****************************************************************************************/
CLI_STATUS cliSetLinkSpeed( PTR_CLI_SESSION_INFO PtrSessionInfo)
{
    CLI_STATUS              cliStatus = CLI_STATUS_SUCCESS;
    char                    invalidChar;
    U32                     portNum;
    U32                     linkSpeed;
    int                     retVal = 0;

    if (PtrSessionInfo->TokenInCmdRcd != 3)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help setlinkspeed\r\n");
        return CLI_STATUS_INVALID_PARAM_NUM;
    }

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[1],
                    "%u%c", &portNum, &invalidChar);
    if ((retVal != 1) || (portNum >= PMG_MAX_PORT))
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nERROR: Invalid Port Number. Port should be less than %d\r\n", PMG_MAX_PORT);
        return(CLI_STATUS_INVALID_PARAMETER);
    }

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                    "%u%c", &linkSpeed, &invalidChar);
    if ((retVal != 1) || (linkSpeed > PCI_CFG_PCIE_LNK_CTRL2_TGT_LINK_SPEED_VEC_GEN5) || (linkSpeed < PCI_CFG_PCIE_LNK_CTRL2_TGT_LINK_SPEED_VEC_GEN1))
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nERROR: Invalid Link Speed. Use link speed in range of %d ~ %d\r\n", PCIE_LINK_SPEED_GEN_1, PCIE_LINK_SPEED_GEN_5);
        return(CLI_STATUS_INVALID_PARAMETER);
    }

    if(pmgiModifyLinkSpeed(portNum, linkSpeed) != PMG_STATUS_SUCCESS)
    {
        cliStatus = CLI_STATUS_INVALID_PARAMETER;
    }

    return cliStatus;
}

/*****************************************************************************************
 * @Name cliSetLinkWidth()
 *
 * @Description: This function is used for setting up the link width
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
CLI_STATUS cliSetLinkWidth( PTR_CLI_SESSION_INFO PtrSessionInfo)
{
    CLI_STATUS              cliStatus = CLI_STATUS_SUCCESS;
    char                    invalidChar;
    U32                     stnNum, linkWidth;
    U32                     linkState;
    U32                     index;
    int                     retVal = 0;

    if (PtrSessionInfo->TokenInCmdRcd != 3)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help setlinkwidth\r\n");
        return CLI_STATUS_INVALID_PARAM_NUM;
    }

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[1],
                    "%u%c", &stnNum, &invalidChar);
    if ((retVal != 1) || (stnNum >= PMG_MAX_STN))
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nERROR: Invalid Station Number. Station should be less than %d\r\n", PMG_MAX_STN);
        return(CLI_STATUS_INVALID_PARAMETER);
    }

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                    "%u%c", &linkWidth, &invalidChar);
    if ((retVal != 1) || (linkWidth != 1 && linkWidth != 2 && linkWidth != 4 && linkWidth != 8 && linkWidth != 16))
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\nERROR: Invalid Link Number. Link width should be 1, 2, 4, 8, or 16\r\n");
        return(CLI_STATUS_INVALID_PARAMETER);
    }

    for (index = 0; index < PMG_MAX_STNPORT; index++)
    {
        if (index >= linkWidth)
        {
            linkState = 0;
        }
        else
        {
            linkState = 1;
        }
        haliPswSetLinkState( stnNum, index, linkState);
    }

    haliOsThreadSleep(TIME_MS_TO_TICKS(200));
    pmgiSetLinkMaxTargetWidth( stnNum , linkWidth);
    haliOsThreadSleep(TIME_MS_TO_TICKS(200));
    // If another link retrain is already in process or LTSSM in config or recovery phase, fail the command
    if (pmgiLinkRetrain( stnNum ) != PMG_STATUS_SUCCESS)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "\r\nERROR: Set link state failed as other link training is in process\r\n");
        return CLI_STATUS_IN_USE;
    };

    // Need to retrain twice to guarantee new link width gets applied in correct manner
    haliOsThreadSleep(TIME_MS_TO_TICKS(200));
    pmgiSetLinkMaxTargetWidth( stnNum , linkWidth);
    haliOsThreadSleep(TIME_MS_TO_TICKS(200));
    // If another link retrain is already in process or LTSSM in config or recovery phase, fail the command
    if (pmgiLinkRetrain( stnNum ) != PMG_STATUS_SUCCESS)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
            "\r\nERROR: Set link state failed as other link training is in process\r\n");
        return CLI_STATUS_IN_USE;
    };

    return cliStatus;
}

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
CLI_STATUS cliSetErrorInjection( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    SMAPI_STATUS            status = SMAPI_STATUS_SUCCESS;
    SM_API_INTF_CMD_REQ smApiIntfCmdReq = {0};
    SMAPI_CMD_SET_ERROR_INJECTION_REQ req;
    char                    invalidChar;
    U32                     portNum, laneNum;
    U32                     portType, laneType;
    U32                     injCtrl, enable, frequency;
    int                     retVal = 0;

    if (PtrSessionInfo->TokenInCmdRcd <= 4)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help cliSetErrorInjection\r\n");
        return CLI_STATUS_INVALID_PARAM_NUM;
    }

    if( (strcmp("port", (const char *)PtrSessionInfo->PtrCmdParams[1]) == 0) )
    {
        req.ErrInjClass = SMAPI_ERROR_INJECTION_CLASS_PORT;
        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                    "%u%c", &portNum, &invalidChar);
        if (retVal != 1)
            req.ErrInjParams.PortParams.PortNum = portNum;
        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
                    "%u%c", &portType, &invalidChar);
        if (retVal != 1)
            req.ErrInjType = portType;
        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[4],
                    "%u%c", &injCtrl, &invalidChar);
        if (retVal != 1)
            req.ErrInjParams.PortParams.Flags.ErrorInjCtrl = injCtrl;
    }
    else if( (strcmp("lane", (const char *)PtrSessionInfo->PtrCmdParams[1]) == 0) )
    {
        if (PtrSessionInfo->TokenInCmdRcd <= 5)
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help cliSetErrorInjection\r\n");
            return CLI_STATUS_INVALID_PARAM_NUM;
        }

        req.ErrInjClass = SMAPI_ERROR_INJECTION_CLASS_LANE;
        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                    "%u%c", &laneNum, &invalidChar);
        if (retVal != 1)
            req.ErrInjParams.LaneParams.LaneNum = laneNum;
        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
                    "%u%c", &laneType, &invalidChar);
        if (retVal != 1)
            req.ErrInjType = laneType;
        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[4],
                    "%u%c", &enable, &invalidChar);
        if (retVal != 1)
            req.ErrInjParams.LaneParams.Flags.Enable = enable;
        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[5],
                    "%u%c", &frequency, &invalidChar);
        if (retVal != 1)
            req.ErrInjParams.LaneParams.Flags.Frequency = frequency;
    }

    // call SM API for Set Error Injection
    smApiIntfCmdReq.CliDebug = TRUE;
    // No transport header needed for CLI
    smApiIntfCmdReq.TransRspHdrLenBytes = smApiIntfCmdReq.TransMaxPayloadBytes = 0;
    smApiIntfCmdReq.smApiSendRspCbFunc = NULL;
    smApiIntfCmdReq.Context = NULL;

    smApiIntfCmdReq.CmdId = SMAPI_CMD_SET_ERROR_INJECTION;
    smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_CMD_SET_ERROR_INJECTION_REQ);

    status = smApiCmdHandler(&smApiIntfCmdReq, (PU8)(&req));

    if (status == SMAPI_STATUS_SUCCESS)
    {
       fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nSuccessfully Completed\r\n");
       return CLI_STATUS_SUCCESS;
    }
    else
    {
       fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nFailed, Status = %d\r\n", status);
       return CLI_STATUS_INVALID_PARAMETER;
    }
}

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
CLI_STATUS cliGetErrorInjection( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    SMAPI_STATUS            status = SMAPI_STATUS_SUCCESS;
    SM_API_INTF_CMD_REQ smApiIntfCmdReq = {0};
    SMAPI_CMD_GET_ERROR_INJECTION_REQ req;
    char                    invalidChar;
    U32                     portNum, laneNum;
    U32                     portType, laneType;
    U32                     injStatus;
    int                     retVal = 0;

    if (PtrSessionInfo->TokenInCmdRcd <= 4)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help cliGetErrorInjection\r\n");
        return CLI_STATUS_INVALID_PARAM_NUM;
    }

    if( (strcmp("port", (const char *)PtrSessionInfo->PtrCmdParams[1]) == 0) )
    {
        req.ErrInjClass = SMAPI_ERROR_INJECTION_CLASS_PORT;
        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                    "%u%c", &portNum, &invalidChar);
        if (retVal != 1)
            req.ReqParams.PortParams.Port = portNum;
        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
                    "%u%c", &portType, &invalidChar);
        if (retVal != 1)
            req.ErrInjType = portType;
        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[4],
                    "%u%c", &injStatus, &invalidChar);
        if (retVal != 1)
            req.ReqParams.PortParams.Flags.GetErrInjStatus = injStatus;
    }
    else if( (strcmp("lane", (const char *)PtrSessionInfo->PtrCmdParams[1]) == 0) )
    {
        req.ErrInjClass = SMAPI_ERROR_INJECTION_CLASS_LANE;
        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
                    "%u%c", &laneNum, &invalidChar);
        if (retVal != 1)
            req.ReqParams.LaneParams.Lane = laneNum;
        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
                    "%u%c", &laneType, &invalidChar);
        if (retVal != 1)
            req.ErrInjType = laneType;
        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[4],
                    "%u%c", &injStatus, &invalidChar);
        if (retVal != 1)
            req.ReqParams.LaneParams.Flags.GetErrInjStatus = injStatus;
    }

    // call SM API for Set Error Injection
    smApiIntfCmdReq.CliDebug = TRUE;
    // No transport header needed for CLI
    smApiIntfCmdReq.TransRspHdrLenBytes = smApiIntfCmdReq.TransMaxPayloadBytes = 0;
    smApiIntfCmdReq.smApiSendRspCbFunc = NULL;
    smApiIntfCmdReq.Context = NULL;

    smApiIntfCmdReq.CmdId = SMAPI_CMD_GET_ERROR_INJECTION;
    smApiIntfCmdReq.PacketLenBytes = sizeof(SMAPI_CMD_GET_ERROR_INJECTION_REQ);

    status = smApiCmdHandler(&smApiIntfCmdReq, (PU8)(&req));

    if (status == SMAPI_STATUS_SUCCESS)
    {
       fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nSuccessfully Completed\r\n");
       return CLI_STATUS_SUCCESS;
    }
    else
    {
       fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nFailed, Status = %d\r\n", status);
       return CLI_STATUS_INVALID_PARAMETER;
    }
}
