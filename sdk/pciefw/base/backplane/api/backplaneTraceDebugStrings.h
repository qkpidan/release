/***************************************************************************
 *                                                                         *
 *  (c) 2019-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  backplaneTraceDebugStrings.h
 *          Title:  Backplane Debug and Print routines
 *     Programmer:  Venkatesh Paulsamy
 *  Creation Date:  May 22, 2019
 *
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  08/21/24  SH   DCSG10775932: CSET DCSG01770431: Replaced non breaking space
 *                               character to regular space character
 *  08/02/24  SH   DCSG01770431: Replaced non breaking space character to regular space character
 *  08/09/23  SS   DCSG01533939: CSET of DCSG01515860: Add trace for invalid
 *                               lanes in Connector Confiurartion page
 *  06/22/23  SS   DCSG01510072: Add trace for skipping the probe due to the
 *                               backplane type set in Connector Config Page
 *  05/17/23  SS   DCSG01489001: Remove reference to HBA platform
 *  05/08/23  SS   DCSG01486525: CSET of DCSG01482013: Add trace to log
 *                               spurious GPIO interrupt
 *  02/23/23  SS   DCSG01412914: Make PERST assert/deassert trace generic
 *  02/08/23  SR   DCSG01410191: Modify LED state cache info trace to be more generic
 *  11/17/22  VP   DCSG01364764: Add trace to log the number of FRU retries
 *  05/31/22  PN   DCSG01215729: CSET DCSG01185080: Add a message to make
 *                               user aware I2C HP slot number not available
 *  03/22/22  SR   DCSG01168370: Add trace for GPIO exp access failures
 *  03/17/22  DC   DCSG01141528: CSET DCSG01093823: Add trace msg to mirror ErrorPrintf()
 *  01/24/22  ASV  DCSG01110820: Trace to include 144 lane active events.
 *  06/07/21  SR   DCSG00920492: Add trace for GPIO toggle task schedule status
 *  03/11/21  SYI  DCSG00923897: Modify trace to print previous and current #PRSNT
 *  02/23/21  SYI  DCSG00916308: Add trace for unexpected #PRSNT signal cases
 *  11/06/20  DC   DCSG00370443: Enhance I2C arb lost recovery for platform
 *                               with I2C mux to backplane
 *  05/25/20  SR   DCSG00230084: Debug strings are modified to print some
 *                               more values in trace prints
 *  01/09/20  VP   PEXSW-1575: Add more trace to UBM discovery path
 *  12/15/19  VP   PEXSW-1312: Add trace for deferred task schedule error
 *  12/04/19  VP   PEXSW-1537: Update hot-plug entry & exit trace messages
 *  11/13/19  VP   PEXSW-1510: Add trace for VPP hot-plug events
 *  11/04/19  VP   PEXSW-1386: Add trace for Clock Buffer usage
 *  10/23/19  VP   PEXSW-1415: Add trace when BP_TYPE is read via GPIO pin
 *  10/18/19  VP   PEXSW-1471: Add trace when I2C ch is reset as last resort
 *  09/15/19  VP   PEXSW-1420: Enhance VMD LED trace information
 *  09/04/19  VP   PEXSW-1397: Add trace to inform VPP backplane probe status
 *  09/03/19  VP   PEXSW-1396: Add trace to display UBM Spec & PSoC version
 *  08/27/19  VP   PEXSW-1297: Add trace when SGPIO backplane is detected
 *  08/21/19  VP   PEXSW-1342: Add trace to warn user about missing interrupt
 *  08/05/19  PU   PEXSW-1349: Added new trace for Backplane not detected
 *  07/30/19  VP   PEXSW-1341: Add traces for GPIO register dump in BP ISR
 *  07/23/19  VP   PEXSW-1329: Add and enhance traces for UBM Hot-Plug
 *  07/17/19  VP   PEXSW-1319: Added trace when VPP config fails
 *  07/09/19  SH   PEXSW-814:  Added trace related to Reference clock
 *  06/13/19  SH   PEXSW-1103: Added trace related to I2CHP BP
 *  05/22/19  VP   PEXSW-1170: Initial Version
 *
 * Description
 * ------------
 * This file contains Backplane module debug and print strings
 *
 *-------------------------------------------------------------------------
 */

#ifndef BPL_TRACEDEBUGSTRINGS_H_INCL
#define BPL_TRACEDEBUGSTRINGS_H_INCL


/** Note: the content of this file should not be used directly.
 *  The build process uses this to create backplaneTraceDebug.c and
 *  backplaneTraceDebug.h, which should be used.
 *
 *  NOTE: ALL constants MUST start with BPL_TRACE_STR_ in order
 *  to be used for backplaneTraceDebug.c/backplaneTraceDebug.h
 */
#define BPL_TRACE_STR_TIMESTAMP                                  "[%d:%d]: "
#define BPL_TRACE_STR_PROBE_START                                "Probing started\r\n"
#define BPL_TRACE_STR_PROBE_END                                  "Probing completed\r\n"
#define BPL_TRACE_STR_INIT_START                                 "Initialization started\r\n"
#define BPL_TRACE_STR_INIT_END                                   "Initialization completed\r\n"
#define BPL_TRACE_STR_BPLANE_CFG_NOT_DETECTED                    "Backplane Configuration Not detected\r\n"
#define BPL_TRACE_STR_OVERLAPPING_CONN_CONFIG                    "ERROR: PSL-%02d: Connector configuration is overlapping with another connector configuration\r\n"
#define BPL_TRACE_STR_CLKBUFVAL                                  "RefClk Buffer Before = 0x%x After = 0x%x. ClkBuf @ %xh on ch %d\r\n"
#define BPL_TRACE_STR_HFC_DRIVE_PRESENCE_MASK                    "PSL-%02d: DrivePresenseMask %02Xh\r\n"
#define BPL_TRACE_STR_BPTYPE_FROM_GPIO                           "PSL-%02d: Infer BP_TYPE = %d based on GPIO# %d\r\n"
#define BPL_TRACE_STR_EDGE_TRIGGER_MODE                          "WARN: PSL-%02d: GPIO %02d in edge-triggered mode. May miss an interrupt occasionally\r\n"
#define BPL_TRACE_STR_BPTYPE_LOW_SGPIO                           "WARN: PSL-%02d: BP_TYPE '0'(Low) => SGPIO. Platform supports only I2C-managed backplanes. Skip probe\r\n"
#define BPL_TRACE_STR_SKIP_PROBE                                 "PSL-%02d    : Backplane Type is set to %02Xh. Skip probe\r\n"
#define BPL_TRACE_STR_UBM_HFC_CC_MISMATCH                        "WARN: PSL-%02d: CC(Prev) %02Xh != CC(New) %02Xh. New ChangeSource %02Xh\r\n"
#define BPL_TRACE_STR_UBM_CNTLR_SI_IDFY_FAILURE                  "WARN: PSL-%02d: Unable to read UBM Silicon Identity. Status %d\r\n"
#define BPL_TRACE_STR_RESET_ISTWI_CHANNEL                        "WARN: PSL-%02d: Unable to access device at %02Xh. Recovery attempt %d by resetting I2c channel %d\r\n"
#define BPL_TRACE_STR_ISTWI_CFG_PAGE_FAILURE                     "ERROR: ISTWI config page retrieval failed\r\n"
#define BPL_TRACE_STR_CONN_CFG_PAGE_FAILURE                      "ERROR: Connector config page retrieval failed\r\n"
#define BPL_TRACE_STR_DEFERTASK_INIT_FAILURE                     "ERROR: Deferred Task initialization failed. Status %d\r\n"
#define BPL_TRACE_STR_BPMODE_READ_FAILURE                        "PSL-%02d: Unable to read BP mode. Skip probe\r\n"
#define BPL_TRACE_STR_PROBE_FAILED                               "ERROR: No supported backplane detected on any DS ports\r\n"
#define BPL_TRACE_STR_NO_MATCHING_CONN_FOUND                     "ERROR: No matching connector found for PCIe Lane %d\r\n"
#define BPL_TRACE_STR_INVALID_LED_STATE                          "ERROR: Invalid LED state transition request (%Xh)\r\n"
#define BPL_TRACE_STR_LED_VMD_STATE_CHANGE_FAILED                "ERROR: PSL-%02d: Unable to effect VMD LED state (%Xh) transition. Status %d\r\n"
#define BPL_TRACE_STR_LED_NPEM_STATE_CHANGE_FAILED               "ERROR: PSL-%02d: Unable to effect NPEM LED state (%X_%08Xh) transition. Status %d\r\n"
#define BPL_TRACE_STR_HP_INTR_ACTIVE_EVENTS_95_0                 "HPLG: GPIO ActiveEvents_95_0 0x%08x_%08x_%08x\r\n"
#define BPL_TRACE_STR_HP_INTR_ACTIVE_EVENTS_144_96               "HPLG: GPIO ActiveEvents_144_96 %08x_%08x\r\n"
#define BPL_TRACE_STR_UBM_BACKPLANE_TYPE                         "PSL-%02d    : UBM Backplane\r\n"
#define BPL_TRACE_STR_UBM_BACKPLANE_INFO                         "|--       : ID|Spec|PSoc: %08Xh Mux|Fea|MaxPortDesc|BpDfcCount %08Xh\r\n",
#define BPL_TRACE_STR_UBM_LED_OPERATION                          "LED: BP|DFC(xxyy) %04Xh State %X_%08Xh Source %Xh\r\n"
#define BPL_TRACE_STR_UBM_CON_PROBE_FAILED                       "PSL-%02d: No UBM backplane detected after %d attempts. FRU read status: %02d\r\n"
#define BPL_TRACE_STR_UBM_CON_PROBE_SUCCEEDED                    "PSL-%02d    : UBM backplane detected after %d attempts\n"
#define BPL_TRACE_STR_UBM_DFC_IDENTITY_INFO                      "|-- DFC-%02d: PRID|HFCID|Slot %08Xh StartLane|LinkWidth|Bifurcate %06Xh\r\n"
#define BPL_TRACE_STR_UBM_SET_FEATURE                            "PSL-%02d: Set UBM Feature to %Xh\r\n"
#define BPL_TRACE_STR_THREAD_CREATION_FAILED                     "ERROR: Backplane Thread creation failed. status %d\r\n"
#define BPL_TRACE_STR_THREAD_EVENT_RETRIEVAL_FAILURE             "ERROR: Backplane Thread is unable to retrieve any event\r\n"
#define BPL_TRACE_STR_MUX_INIT_FAILED                            "ERROR: PSL-%02d: Platform MUX initialization failed. status %d\r\n"
#define BPL_TRACE_STR_ISR_REGISTRATION_FAILURE                   "ERROR: GPIO ISR Registration failed. status %d\r\n"
#define BPL_TRACE_STR_BP_SCHEDULE_TASK_ERROR                     "ERROR: Unable to schedule connector status check task\r\n"
#define BPL_TRACE_STR_BP_LED_TASK_ERROR                          "ERROR: PSL-%02d: Unable to schedule LED task\r\n"
#define BPL_TRACE_STR_BP_GPIO_TOGGLE_TASK_ERROR                  "ERROR: PSL-%02d: Unable to schedule GPIO toggle task. status %d\r\n"
#define BPL_TRACE_STR_BP_INIT_TASK_ERROR                         "ERROR: PSL-%02d: Unable to schedule connector init task\r\n"
#define BPL_TRACE_STR_BP_RELEASE_RESET_ERROR                     "ERROR: PSL-%02d: Unable to schedule Drive Reset Release task\r\n"
#define BPL_TRACE_STR_BP_DEBOUNCE_CHECK_ERROR                    "ERROR: PSL-%02d: Unable to schedule Debounce Check task\r\n"
#define BPL_TRACE_STR_UBM_INTR_DFC_RST_FAILURE                   "ERROR: P%02d DFC-%02d: Drive Reset Failed (PCIe Reset: %d) status %d\r\n"
#define BPL_TRACE_STR_UBM_FRU_VALIDATION_FAILURE                 "ERROR: PSL-%02d: UBM FRU validation failed. FRU read status:%02d BP status:%02d\r\n"
#define BPL_TRACE_STR_UBM_CNTLR_OPSTATE_FAILURE                  "ERROR: PSL-%02d: Unable to read Operational State of UBM Controller\r\n"
#define BPL_TRACE_STR_UBM_CNTLR_CONFIG_FAILURE                   "ERROR: PSL-%02d: UBM Controller Configuration failed\r\n"
#define BPL_TRACE_STR_UBM_CNTLR_HFC_IDFY_FAILURE                 "ERROR: PSL-%02d: Unable to read UBM HFC Identity\r\n"
#define BPL_TRACE_STR_UBM_CNTLR_HFC_CC_FAILURE                   "ERROR: PSL-%02d: Unable to read UBM HFC Change Count\r\n"
#define BPL_TRACE_STR_UBM_CNTLR_CAP_FAILURE                      "ERROR: PSL-%02d: Unable to read UBM Controller capabilities\r\n"
#define BPL_TRACE_STR_UBM_CNTLR_SET_FEA_FAILURE                  "ERROR: PSL-%02d: Unable to set UBM Controller features\r\n"
#define BPL_TRACE_STR_UBM_CNTLR_READ_FEA_FAILURE                 "ERROR: PSL-%02d: Unable to read UBM Controller features\r\n"
#define BPL_TRACE_STR_UBM_BPINFO_FAILURE                         "ERROR: PSL-%02d: Unable to read UBM Backplane info. Status %d\r\n"
#define BPL_TRACE_STR_UBM_STARTING_SLOT_FAILURE                  "ERROR: PSL-%02d: Unable to read UBM Starting Slot. Status %d\r\n"
#define BPL_TRACE_STR_UBM_SCS_FAILURE                            "ERROR: PSL-%02d DFC-%02d: Unable to read DFC Status & Control Descriptor\r\n"
#define BPL_TRACE_STR_UBM_SLOT_MAP_FAILURE                       "ERROR: PSL-%02d: UBM Slot Mapping failed\r\n"
#define BPL_TRACE_STR_UBM_HFC_CHANGECNT_UPDATE_FAILURE           "ERROR: PSL-%02d: Change Count update failed. CHANGE_DETECT# %d status %d\r\n"
#define BPL_TRACE_STR_VPP_CONFIG_FAILURE                         "ERROR: PSL-%02d: VPP Controller (@ %02Xh) Configuration failed. Status %d\r\n"
#define BPL_TRACE_STR_CLKBUF_CFG_FAIL                            "ERROR: PSL-%02d: Unable to fetch Clock Buffer config. Check XML pages E01Ah/E01Bh\r\n"
#define BPL_TRACE_STR_CLKBUF_CFG_INVALID_ISTWI_ID                "ERROR: PSL-%02d: Invalid ISTWI ID in Clock buffer Configuration. Check XML pages E01Ah/E01Bh\r\n"
#define BPL_TRACE_STR_CLKBUF_CTRL_FAIL                           "ERROR: PSL-%02d: Clock Buffer control operation failed. status %d\r\n"
#define BPL_TRACE_STR_HFC_INTR_HNDLNG_FAILURE                    "ERROR: PSL-%02d: Interrupt handling failed. Status %d\r\n"
#define BPL_TRACE_STR_UBM_INTR_CONNECTOR                         "HPLG: PSL-%02d ChangeSource %02Xh CC %02Xh->%02Xh:\r\n"
#define BPL_TRACE_STR_UBM_INTR_DFC                               "HPLG: \tP%02d DFC-%02d LinkWidth %02d\r\n"
#define BPL_TRACE_STR_UBM_INTR_DFC_DRIVETYPE_CHG                 "HPLG: \tDFC-%02d DriveTypeInstalled %2Xh -> %2Xh\r\n"
#define BPL_TRACE_STR_UBM_INTR_DFC_CHANGECNT_CHG                 "HPLG: \tDFC-%02d ChangeCount        %2Xh -> %2Xh\r\n"
#define BPL_TRACE_STR_UBM_INTR_DFC_HOT_ADD                       "HPLG: Add\tP%02d DFC-%02d. CC %02Xh->%02Xh\r\n"
#define BPL_TRACE_STR_UBM_INTR_DFC_HOT_REMOVE                    "HPLG: Rem\tP%02d DFC-%02d. CC %02Xh->%02Xh\r\n"
#define BPL_TRACE_STR_UBM_INTR_DFC_NO_CHANGE                     "HPLG: ***\tP%02d DFC-%02d. CC %02Xh DriveTypeInstalled %2Xh\r\n"
#define BPL_TRACE_STR_UBM_CHANGE_SOURCE                          "HPLG: \tChange Source %02Xh\r\n"
#define BPL_TRACE_STR_UBM_DFC_SC_DESC                            "HPLG: \tDFC-%02d PCIeRST %02Xh DriveTypeInstalled %02Xh DfcChangeCount %02Xh\r\n"
#define BPL_TRACE_STR_DBG_ISR_BEGIN                              "HPLG: => PSL-%02d Recvd=%Xh DataIn=%02Xh IntrEnable=%02Xh\r\n"
#define BPL_TRACE_STR_DBG_ISR_END                                "HPLG: <= PSL-%02d Procd=%Xh DataIn=%02Xh IntrEnable=%02Xh\r\n\n"
#define BPL_TRACE_STR_VPP_BACKPLANE_TYPE                         "PSL-%02d    : VPP Backplane  (DrivePresenseMask %Xh)\r\n"
#define BPL_TRACE_STR_VPP_CON_PROBE_FAILED                       "PSL-%02d: No VPP backplane detected\r\n"
#define BPL_TRACE_STR_VPP_INTR_DFC_HOT_ADD                       "HPLG: Add\tP%02d #PRSNT prev:cur %x:%x schedule debounce delay %dms\r\n"
#define BPL_TRACE_STR_VPP_INTR_DFC_HOT_ADD_AFTER_DEB_DELAY       "HPLG: Add\tP%02d after debounce delay %dms, #PRSNT unexpected HIGH skip toggle GPIO polarity\r\n"
#define BPL_TRACE_STR_VPP_INTR_DFC_HOT_ADD_AFTER_RST_DELAY       "HPLG: Add\tP%02d after RstDelay delay %dms, #PRSNT unexpected HIGH do nothing\r\n"
#define BPL_TRACE_STR_VPP_INTR_DFC_HOT_REMOVE                    "HPLG: Rem\tP%02d\r\n"

#define BPL_TRACE_STR_BPL_LED_OPERATION                          "LED: PSL-%02d State %X_%08Xh Source %Xh\r\n"
#define BPL_TRACE_STR_DBG_I2C_READ                               "I2C_RD(%08X)=%08X\r\n"
#define BPL_TRACE_STR_DBG_I2C_WRITE                              "I2C_WR(%08X, %08X)\r\n"
#define BPL_TRACE_STR_DRIVE_REMOVED                              "I2CHP: Drive not present on lane %d regval 0x%x\r\n"
#define BPL_TRACE_STR_DRIVE_REMOVED_ASSERT                       "I2CHP: Assert PERST\r\n"
#define BPL_TRACE_STR_DRIVE_ADDED_DEASSERT                       "I2CHP: Deassert PERST for slot %d\r\n"
#define BPL_TRACE_STR_SEPBP_INIT                                 "I2CHP: Assert PERST for lane %d  slot number fetched %d\r\n"
#define BPL_TRACE_STR_SEPBP_INI2                                 "I2CHP: Deassert PERST for lane %d\r\n"
#define BPL_TRACE_STR_SEPBP_PDC_TASK_FAILURE                     "I2CHP: PSL-%02d: Unable to schedule drive presence detect polling task\r\n"
#define BPL_TRACE_STR_SEPB_OOR                                   "I2CHP: Out of resource\r\n"
#define BPL_TRACE_STR_SEPB_BP_NOTRESP                            "I2CHP: BP connected to the lane %d not responding line %d status %d\r\n"
#define BPL_TRACE_STR_SEPBP_FAILED_PERST                         "I2CHP: Failed asserting PERST for lane %d status %d\r\n"
#define BPL_TRACE_STR_SEPBP_FAILED_DAPERST                       "I2CHP: Failed de-asserting PERST for lane %d status %d\r\n"
#define BPL_TRACE_STR_SEPBP_SKIP_BP_NOCNT                        "I2CHP: Skip LED request lane %d, BP not connected\r\n"
#define BPL_TRACE_STR_SEPBP_SKIP_SLOT_BP_NOCNT                   "I2CHP: PSL-%02d: Slot number not avail, no backplane detected\r\n"
#define BPL_TRACE_STR_DBG_REG_READ                               "REG_RD(0x%X) = 0x%X\r\n"
#define BPL_TRACE_STR_DBG_REG_WRITE                              "REG_WR(0x%X) = 0x%X\r\n"

#define BPL_TRACE_STR_ERR_INVALID_GPIO_RD_BP_TYPE                "ERROR: PSL-%02d: Invalid GPIO# %d (Dir: %X) to read BP_TYPE sideband signal\r\n"
#define BPL_TRACE_STR_ERR_EXP_GPIO_REG_ACCESS_FAILED             "ERROR: GPIO Expander register access failed at %02Xh on channel %d\r\n"
#define BPL_TRACE_STR_SPURIOUS_GPIO_INTR                         "ERROR: Disabling the spurious interrupt on GPIO pin %Xh. Please check backplane config.\r\n"
#define BPL_TRACE_STR_ERR_MISSING_BP_TYPE_DEF                    "ERROR: PSL-%02d: Missing BP_TYPE sideband signal defintion in XML\r\n"
#define BPL_TRACE_STR_ERR_SLOT_INFO_UNAVAIL                      "ERROR: PSL-%02d: Slot Info not available. Probing did not complete within %d seconds\r\n"
#define BPL_TRACE_STR_ERR_ISTWI_CFG_PG_RD_FAILED                 "ERROR: ISTWI config page retrieval failed. status %d\r\n"
#define BPL_TRACE_STR_ERR_CONN_CFG_PG_RD_FAILED                  "ERROR: Connector config page retrieval failed. status %d\r\n"
#define BPL_TRACE_STR_ERR_UBM_CTLR_SET_DFC_DESC_IDX_FAILED       "ERROR: PSL-%02d DFC-%02d: Unable to set DFC S&C Descriptor Index. status %d\r\n"
#define BPL_TRACE_STR_ERR_UBM_CTLR_RD_DFC_DESC_IDX_FAILED        "ERROR: PSL-%02d DFC-%02d: Unable to read DFC S&C Descriptor. status %d\r\n"
#define BPL_TRACE_STR_ERR_UBM_CTLR_WR_DFC_DESC_IDX_FAILED        "ERROR: PSL-%02d DFC-%02d: Unable to write DFC S&C Descriptor. status %d\r\n"
#define BPL_TRACE_STR_ERR_UBM_CTLR_LCS_DURING_WR_DFC_DESC_FAILED "ERROR: PSL-%02d DFC-%02d: LCS failed when writing DFC S&C Descriptor. status %d\r\n"
#define BPL_TRACE_STR_ERR_UBM_CTLR_NOT_RESPONSIVE                "ERROR: PSL-%02d DFC-%02d: UBM Controller (%02Xh) Not Responsive\r\n"
#define BPL_TRACE_STR_ERR_UBM_CTLR_WR_RD_FAILED                  "ERROR: PSL-%02d: UBM Controller Write-Read failed. status %d\r\n"
#define BPL_TRACE_STR_ERR_UBM_HFC_INF_RD_FAILED                  "ERROR: PSL-%02d: Unable to read UBM HFC Info\r\n"
#define BPL_TRACE_STR_ERR_UBM_CAP_RD_FAILED                      "ERROR: PSL-%02d: Unable to read UBM Controller capabilities\r\n"
#define BPL_TRACE_STR_ERR_UBM_SILICON_ID_RD_FAILED               "ERROR: PSL-%02d: Unable to read UBM Silicon Identity. status %d\r\n"
#define BPL_TRACE_STR_ERR_UBM_BP_INFO_RD_FAILED                  "ERROR: PSL-%02d: Unable to read UBM Backplane Info. status %d\r\n"
#define BPL_TRACE_STR_ERR_UBM_START_SLOT_RD_FAILED               "ERROR: CON-%s: Unable to read UBM Starting Slot. status %d\r\n"
#define BPL_TRACE_STR_ERR_UBM_HFC_CHNG_COUNT_RD_FAILED           "HPLG: <ERROR> PSL-%02d: Unable to read HFC Change Count. status %d\r\n"
#define BPL_TRACE_STR_ERR_UBM_CHNG_COUNT_RD_FAILED               "ERROR: PSL-%02d: Read Change Count cmd failed\r\n"
#define BPL_TRACE_STR_ERR_UBM_CHNG_COUNT_WR_FAILED               "ERROR: PSL-%02d: Write Change Count cmd failed\r\n"
#define BPL_TRACE_STR_ERR_UBM_CTLR_RD_FAILED_NO_RSPND            "ERROR: PSL-%02d: UBM Controller Read failed. Not Responding\r\n"
#define BPL_TRACE_STR_ERR_UBM_CTLR_WR_FAILED_NO_RSPND            "ERROR: PSL-%02d: UBM Controller Write failed. Not Responding\r\n"
#define BPL_TRACE_STR_ERR_UBM_CTLR_HFC_WR_FAILED                 "ERROR: PSL-%02d: Write HFC Change Count failed. status %d\r\n"
#define BPL_TRACE_STR_VPP_CON_2W_RST_CFG_FAILED                  "ERROR: PSL-%02d: 2WIRE_RESET# Sideband configuration failed. status %d\r\n"
#define BPL_TRACE_STR_VPP_CON_WR_FAILED_NO_RSPND                 "ERROR: PSL-%02d: VPP Controller Write failed. Not Responding\r\n"
#define BPL_TRACE_STR_DBG_REFCLK                                 "RefClk Buffer Before = 0x%X After = 0x%X. ClkBuf @ %Xh on ch %d\r\n"

#define BPL_TRACE_STR_SLOT_PERST_ASSERT                          "PERST: Assert PERST for slot %d\r\n"
#define BPL_TRACE_STR_SLOT_PERST_DEASSERT                        "PERST: Deassert PERST for slot %d\r\n"
#define BPL_TRACE_STR_PERST_ALREADY_ASSERTED                     "PERST: GPIO Pin %d is already Asserted\r\n"
#define BPL_TRACE_STR_PERST_ALREADY_DEASSERTED                   "PERST: GPIO Pin %d is already Deasserted\r\n"

#endif /* BPL_DEBUGSTRINGS_H_INCL */
