/***************************************************************************
 *                                                                         *
 *  (c) 2009-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  oemTraceDebugStrings.h
 *          Title:  Firmware OEM Debug and Print routines
 *     Programmer:  Brett Henning
 *  Creation Date:  May 18, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  02/24/23  GS   DCSG01436129: Modified OEM_TRACE_STR_VPD_INVALID_SIZE
 *  11/18/22  GS   DCSG01364363: Add OEM_TRACE_STR_VPD_INVALID_SIZE
 *  04/18/22  GH   DCSG01154245: Add OEM_TRACE_STR_PLAT_WP_CONFIG_FAILED
 *  02/28/22  PN   DCSG01126545: Add a trace to indicate ARM CPU watchdog
 *                 reset is deprecated/unsupported.
 *  01/17/22  SAN  DCSG00987099: Add PCIe link state change event traces
 *  06/10/20  VP   DCSG00242061: Trace string to display flash register
 *  05/20/20  VP   DCSG00216922: Add new traces for WP flash operations
 *  08/20/19  VP   PEXSW-1342: Align display for slot override trace msgs
 *  08/14/19  SAN  PEXSW-1375: Add trace for BP physical slot number override
 *  06/26/19  PU   PEXSW-538: Add Trace Strings for VPD support.
 *  09/07/17  VHM  SCGCQ01233853: Added MCTP related OEM traces.
 *  07/17/17  DJG  SCGCQ01310363: Add support for BCM54216E.
 *  06/02/17  SAN  SCGCQ01356742: Add VDM echo sample related strings
 *  08/11/14  AVT  SCGCQ00738758: Copyright header updated.
 *  05/18/09  BJH  Initial Expander version
 *
 * Description
 * ------------
 * This file contains OEM debug and print strings
 *
 *-------------------------------------------------------------------------
 */

#ifndef OEM_TRACEDEBUGSTRINGS_H_INCL
#define OEM_TRACEDEBUGSTRINGS_H_INCL

 /* Note: the content of this file should not be used directly.  The build process
  * uses this to create oemTraceDebug.c and oemTraceDebug.h, which should be used.
  *
  * These should be used like this: OEM_TRACE4_MACRO(OEM_TRACE_STR_STARTIO, OEM_TRACE_IOPATH_MED,
  * ((DevHandle << 16) | Mid), ptrDevice->Flags.Word, cdb, lba );
  *
  * NOTE: ALL constants MUST start with OEM_TRACE_STR_ in order to be used for
  * oemTraceDebug.c/oemTraceDebug.h
 */

#define OEM_TRACE_STR_TIMESTAMP                     "[%d:%d]: "

/* PCIe-specific */
#define OEM_TRACE_STR_PCIE_LINK_UP                  "~~ Port %d: Link UP ~~\r\n"
#define OEM_TRACE_STR_PCIE_LINK_DOWN                "~~ Port %d: Link DOWN ~~\r\n"
#define OEM_TRACE_STR_PCIE_HOST_PORT_RLUT_FULL      "ERROR: RLUT full for host port %d\r\n"

/* PCIe VDM Echo sample */
#define OEM_TRACE_STR_VDM_ECHO_REGISTER_ERR         "ERROR: VDM Type %d callback register failed (status=%d)\r\n"
#define OEM_TRACE_STR_VDM_ECHO_RX_TLP               "Rx VDM Type %d echo TLP (VenID=%04X TargetID=%04X)\r\n"
#define OEM_TRACE_STR_VDM_ECHO_RX_ERR               "ERROR: Rx unsupported VDM TLP\r\n"
#define OEM_TRACE_STR_VDM_ECHO_TX_REPLY             "Tx VDM Type %d echo reply TLP\r\n"
#define OEM_TRACE_STR_VDM_ECHO_TX_REPLY_ERR         "ERROR: VDM echo reply Tx failed (status=%d)\r\n"

#define OEM_TRACE_STR_MCTP_CMD_NOT_HANDLED          "MCTP: Command not handled in OEM VendorId= 0x%04x CmdCode = 0x%02x BindAppTag = 0x%08x\r\n"

#define OEM_TRACE_STR_ENET_PHY_MISMATCH             "Error initializing Ethernet Phy ID1 data = 0x%04x\r\n"

/* VPD Related */
#define OEM_TRACE_STR_VPD_NOT_SUPPORTED             "VPD  : Not Supported on this platform\r\n"
#define OEM_TRACE_STR_VPD_INVALID_SIZE              "VPD  : Invalid Size Read Request Offset:0x%x, Size:%d\r\n"
#define OEM_TRACE_STR_VPD_READ                      "VPD  : Read Request Offset:0x%x, Size:%d\r\n"
#define OEM_TRACE_STR_VPD_WRITE                     "VPD  : Write Request Offset:0x%x, Size:%d\r\n"
#define OEM_TRACE_STR_VPD_READ_FAILED               "ERROR: Failed to Read VPD Offset:0x%04x, Size:%d, status:%d\r\n"
#define OEM_TRACE_STR_VPD_WRITE_FAILED              "ERROR: Failed to Write VPD Offset:0x%04x, Size:%d, status:%d\r\n"
#define OEM_TRACE_STR_VPD_ISTWI_WRITE_FAILED        "ERROR: Failed to Write ISTWIAddr: 0x%x, Offset:0x%04x, Size:%d, Status:%d\r\n"
#define OEM_TRACE_STR_VPD_ISTWI_READ_FAILED         "ERROR: Failed to Read ISTWIAddr: 0x%x, Offset:0x%04x, Size:%d, Status:%d\r\n"
#define OEM_TRACE_STR_VPD_ISTWI_STOP_FAILED         "ERROR: Failed to Send STOP ISTWIAddr: 0x%x, Status:%d\r\n"

/* Absolute Storage */
#define OEM_TRACE_STR_ABSSTORE_CFG_HDR_READ_FAILED  "Failed to Read Mfg Config Page 1 Header, Status:%d\r\n"
#define OEM_TRACE_STR_ABSSTORE_CFG_DATA_READ_FAILED "Failed to Read Mfg Page 1 Data, Size:%d\r\n", BufferSize) */
#define OEM_TRACE_STR_ABRSTORE_MFG_CFG_PG1_READ     "Read OEM MFG_CONFIG_PAGE_1 \r\n"

/* Platform-specific */
#define OEM_TRACE_STR_PLAT_BP_SLOT_NUM_OVERRIDE     "BPL: P%02d: Override PCIe phys slot num (%02Xh -> %02Xh) in entry %3d\r\n"
#define OEM_TRACE_STR_PLAT_NO_BP_DISABLE_DS         "BPL: Force DS P%02d as disabled since no backplane connected (entry %3d)\r\n"
#define OEM_TRACE_STR_PLAT_GPIO_SLOT_NUM_OVERRIDE   "GPIO: P%02d: Override PCIe phys slot num (%02Xh -> %02Xh) in entry %3d\r\n"
#define OEM_TRACE_STR_PLAT_PROTECTED_REGION_SIZE    "SPI: Disable WP => Current protected region %Xh->%Xh (%dKB)\r\n"
#define OEM_TRACE_STR_PLAT_ENABLE_SR1_CR1           "SPI: Enable  WP => SR1:%02Xh CR1:%02Xh\r\n"
#define OEM_TRACE_STR_PLAT_ENABLE_WP_SUCCESS        "SPI: Enable  WP => New protected region %Xh->%Xh (%dKB)\r\n"
#define OEM_TRACE_STR_PLAT_DISABLE_WP_FAILED        "SPI: ERROR: Disable WP failed\r\n"
#define OEM_TRACE_STR_PLAT_ENABLE_WP_FAILED         "SPI: ERROR: Enable WP failed for %Xh->%Xh (%dKB)\r\n"
#define OEM_TRACE_STR_PLAT_WP_CONFIG_FAILED         "SPI: ERROR: Unable to set SPI write-protect. Invalid option (%02Xh) provided.\r\n"

/* Health Related Macros */
#define OEM_TRACE_STR_HEALTH_ARM_CPU_WD_DEPRECATED  "ARM CPU watchdog reset feature is deprecated/unsupported, override config value to disable\r\n"

#endif /* FW_TRACEDEBUGSTRINGS_H_INCL*/
