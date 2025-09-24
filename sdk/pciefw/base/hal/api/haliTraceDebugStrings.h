/***************************************************************************
 *                                                                         *
 *  (c) 2009-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliTraceDebugStrings.h
 *          Title:  Firmware HALI Debug and Print routines
 *     Programmer:  Brett Henning
 *  Creation Date:  May 8, 2009
 *
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  09/26/24  SYI  DCSG01803022: Modify SW watchdog trace to avoid confusion
 *  08/30/24  GH   DCSG01757193: Add trace strings used in Aladin HAL
 *  08/30/24  MS   DCSG01786816: Added SysDMA trace strings
 *  08/23/24  PK   DCSG01774678: Added trace Compression message.
 *  08/09/24  KB   DCSG01761506: Add trace strings to dump memory contents to trace
 *  08/05/24  VM   DCSG01767110: Debug improvements in hali VDM transmit
 *  07/24/24  KB   DCSG01765838: Add traces for memory corruption detection
 *                               framework
 *  09/16/24  SL   DCSG01787068: Debug trace enhanced for MPI
 *  09/12/24  MS   DCSG01790304: Added debug strings for System time update handling
 *  08/23/24  PK   DCSG01774678: Added trace Compression message.
 *  08/09/24  KB   DCSG01761506: Add trace strings to dump memory contents to trace
 *  08/05/24  VM   DCSG01767110: Debug improvements in hali VDM transmit
 *  07/24/24  KB   DCSG01765838: Add traces for memory corruption detection
 *                               framework
 *  07/23/24  VPK  DCSG01763267: CSET DCSG01753232: Added trace strings
 *                               HALI_TRACE_STR_DECODED_ENTRY_GET_FAIL and
 *                               HALI_TRACE_STR_DECODED_SIZE_GET_FAIL
 *  07/18/24  KD   DCSG01759335: CSET of DCSG01746556: Added PCIe VDM TLP payload buffer
 *                               free failure error trace message
 *  06/03/24  LT   DCSG01705518: Add trace to track sysDMA failure due to completion timeout
 *  05/16/24  SYI  DCSG01609958: Add warning trace when coredump failure entry is skipped
 *  04/02/24  SYI  DCSG01688858: Add trace for SysDMA unexpected interrupt error
 *  02/28/24  VP   DCSG01611771: Add traces for SysDMA critical section mutex failures
 *  02/27/24  VP   DCSG01665417: CSET DCSG01616052: Add trace to track MPI frame state and ownership
 *  01/05/24  SYI  DCSG01621168: Add warning trace for case of oemTraceModifyTimeStamp failure
 *  11/20/23  HN   DCSG01486735: Added 3 strings related to modifying the time stamps
 *  11/08/23  SYI  DCSG01597638: CSET DCSG01581885: Add trace for SysDmaMonitorTimeoutMs
 *                               exhausted case
 *  06/16/23  KB   DCSG01489191: CSET DCSG01456029: Add trace for I2C RX
 *                               buffer read and write
 *  06/05/23  LT   DCSG01489201: CSET DCSG01502350: Print string based file name instead
 *                               of character for the assert trace
 *  05/25/23  KB   DCSG01497097: Update sysDMA trace strings
 *  05/12/23  KB   DCSG01488861: Add sysDMA info trace
 *  04/25/23  KB   DCSG01448765: Add sysDMA error trace
 *  12/01/22  SR   DCSG01350171: CSET DCSG01338626: Fix traces to log a failed DMA channel
 *  11/28/22  KB   DCSG01352826: CSET DCSG01340662: Add traces for coredump
 *                               mutex status
 *  10/11/22  LT   DCSG01320558: Add trace for ACP setup
 *  09/01/22  AD   DCSG01310735: Added traces for MGMT-ARM DB framework
 *  08/09/22  KB   DCSG01288627: Update trace for slave send operation
 *  06/27/22  GS   DCSG01251798: Updated I2C traces
 *  04/12/22  PS   DCSG01171534: Added trace print for SPI flash init status
 *  03/29/22  MS   DCSG01131506: Added trace strings for DMA recovery mutexes
 *  03/03/22  SS   DCSG01139997: CSET DCSG01030475: Add trace for sysdma failure
 *  02/10/22  KB   DCSG01130840: Trace unsupported I2C speed
 *  01/24/22  SS   DCSG01122802: CSET of DCSG00312332: Trace to warn improper
 *                               usage of log API
 *  01/17/22  KD   DCSG00946487: Add trace message for MPT tagSB flush wait
 *  12/31/21  KB   DCSG01107230: Port DCSG01082747
 *                 Add trace for I2C slave and packetization module
 *  12/21/21  KB   DCSG01096604: Add trace for invalid timeout
 *  11/29/21  KB   DCSG01091407: Update traces for ISTWI module
 *  12/07/21  KB   DCSG01091402: CSET DCSG00549225: Added new traces for FIFO flush
 *  11/29/21  KB   DCSG01083012: Port DCSG00112595 - Added additional traces
 *                 for ISTWI module.
 *  10/07/21  KB   DCSG01070402: Print I2C slave address in hex
 *  09/06/21  KB   DCSG00948052: Add traces for SMBus
 *  08/17/21  SAN  DCSG01019925: CSET DCSG00944692: Traces for HAL task scheduler
 *  05/10/21  LT   DCSG00951063: Add trace message for VTMON interrupt
 *  02/25/21  PS   DCSG00673834: Update trace for SPI device support
 *  06/22/20  SAN  DCSG00100222: Traces to dump DMA registers for debug
 *  04/25/20  JA   DCSG00118336: Add trace for UDR
 *  01/15/20  SAN  PEXSW-537: Traces for SysDMA & RcTx timeouts & still active
 *  01/13/20  PS   PEXSW-1583: Add device not present trace for SPI device
 *  12/19/19  PS   PEXSW-1551: Add trace for SPI device support
 *  12/02/19  SAN  PEXSW-1533: Trace for SysDMA active before starting new DMA
 *  10/14/19  SAN  PEXSW-1442: Add trace for SysDMA timeout with tagSB flush
 *  09/23/19  VP   PEXSW-1428: Add disabled Reply FIFO debug trace
 *  05/23/19  VP   PEXSW-1188: Port I2C Slave non-responsive fix from
 *                 Expander (SCGCQ01816436) and also all ITSWI trace macros
 *  05/21/19  VP   PEXSW-1170: Add trace message for GPIO interrupt status
 *  02/21/19  PU   PEXSW-938:  Add Trace Messages for CCR RegRam ECC Errors
 *  06/21/18  PU   PEXSW-312:  Added DBTaken Handler Debug message
 *  10/12/17  BP   SCGCQ01435721: Added IOC error message
 *  09/14/17  BP   SCGCQ01449240: Removed TLP allocation message
 *  07/17/17  DJG  SCGCQ01310363: Add support for BCM54216E.
 *  05/19/17  KAM  SCGCQ01349775: Added PCIe reset related messages
 *  05/10/17  DJG  SCGCQ01332193: Restored NetX and Telnet server support.
 *  03/24/17  DJG  SCGCQ01049639: Add watchdog timer support.
 *  03/21/17  JM   SCGCQ01204599: Added message for invalid LED config and
 *                 change SGPIO port naming to SGPIO Initiator.
 *  11/28/16  BP   SCGCQ01205041: Added messages for VDM status
 *  08/29/16  BP   SCGCQ01170352: Updated Doxygen for Atlas.
 *  06/07/16  KAM  SCGCQ01040605: Removed unreferenced trace strings
 *  06/07/16  JM   SCGCQ01108143: Enhance SGX initialization trace messages
 *  03/28/16  BP   SCGCQ01046330: Moved SSPT content to fwTraceDebugStrings.h
 *  06/29/15  MJK  SCGCQ00878852: Modified string with IOC Number.
 *  06/22/15  MJK  SCGCQ00877440: Add FMU interrupt handling
 *  04/23/15  MJK  SCGCQ00852662: Move FMU strings to HAL from FW
 *  02/01/15  KAM  Initial Tiger version seeded from Cub
 *  08/13/14  SVN  SCGCQ00738755: Copyright header updated.
 *  05/08/09  BJH  Initial Expander version
 *
 * Description
 * ------------
 * This file contains HALI debug and print strings
 *
 *-------------------------------------------------------------------------
 */

#ifndef HALI_TRACEDEBUGSTRINGS_H_INCL
#define HALI_TRACEDEBUGSTRINGS_H_INCL

/** Note: the content of this file should not be used directly.
 *  The build process uses this to create haliTraceDebug.c and
 *  haliTraceDebug.h, which should be used.
 *
 *  These should be used like this:
 *  HALI_TRACE4_MACRO(HALI_TRACE_STR_STARTIO,
 *  HALI_TRACE_IOPATH_MED, ((DevHandle << 16) | Mid),
 *  ptrDevice->Flags.Word, cdb, lba );
 *
 *  NOTE: ALL constants MUST start with HALI_TRACE_STR_ in order
 *  to be used for haliTraceDebug.c/haliTraceDebug.h
 */

#define HALI_TRACE_STR_DBG_BLANK_LINE               "\r\n"
#define HALI_TRACE_STR_TIMESTAMP                    "[%d:%d]: "
#define HALI_TRACE_STR_WD_OVERSIGHT_HIT             "WARN: SW Watchdog Counter %d incremented SMMWD:%d CtrlSts 0x%08X CpuWdTimer1Ctrl 0x%08X\r\n"

#define HALI_TRACE_STR_HW_ARM_TIMER_SETTING         "HW Watchdog ARM Reset Timer set to %d sec\r\n"
#define HALI_TRACE_STR_HW_CHIP_TIMER_SETTING        "HW Watchdog Chip Reset Timer set to %d sec\r\n"
#define HALI_TRACE_STR_SW_TIMER_SETTING             "SW Watchdog set to %d sec\r\n"
#define HALI_TRACE_STR_WD_EXPIRED                   "SW Watchdog expired\r\n"
#define HALI_TRACE_STR_HW_TIMER_DISABLED            "HW Watchdog Arm reset disabled\r\n"
#define HALI_TRACE_STR_CHIP_RESET_TIMER_DISABLED    "HW Watchdog Chip reset disabled\r\n"
#define HALI_TRACE_STR_SW_TIMER_TOO_LOW             "SW Watchdog is set below the recommended minimum of %d sec\r\n"
#define HALI_TRACE_STR_SW_TIMER_ADJUSTED            "SW Watchdog timeout adjusted from %d to %d secs for coredump compatibility\r\n"
#define HALI_TRACE_STR_COREDUMP_DISABLED            "Coredump generation disabled due to insufficient watchdog timer separation\r\n"
#define HALI_TRACE_STR_COREDUMP_MUTEX_ALLOC_FAIL    "Failed to allocate coredump mutex\r\n"
#define HALI_TRACE_STR_COREDUMP_MUTEX_CREATE_FAIL   "Failed to create coredump mutex. status = 0x%x\r\n"
#define HALI_TRACE_STR_COREDUMP_FAIL_ENTRY_SKIP     "Skip Failure Entry 0x%x in coredump status = 0x%x\r\n"
#define HALI_TRACE_STR_LOG_MUTEX_NOT_HELD           "LOG: Improper API calling sequence (log mutex not held)\r\n"
#define HALI_TRACE_STR_LOG_FAILED_TO_GET_MUTEX      "Failed to get log mutex\r\n"
#define HALI_TRACE_STR_LOG_ADDED_ENTRY              "Added log entry 0x%04x of type 0x%08x\r\n"
#define HALI_TRACE_STR_ASSERTION_FAILURE            "Assertion Failure: File = %s, Line = %u, FaultCode = 0x%08X\r\n"

#define HALI_TRACE_STR_CFG_REGION_HEADER_POINTER    "CfgPgMgmt: RegionHdrPtr   ptrRegionHdr=0x%08x RegionHdrFlags=0x%02x RegionVersion=0x%02x\r\n"
#define HALI_TRACE_STR_CFG_REGION_HEADER_POINTER2   "CfgPgMgmt: RegionHdrPtr   RegionType=0x%02x RegionSize=0x%04x FirstPageOffset=0x%02x\r\n"
#define HALI_TRACE_STR_CFG_ERR_CHKS_FOR_WRITE       "CfgPgMgmt: ErrorChk4Write status=%d pWriteBuffer=0x%08x PageLen=0x%x PageId=0x%x\r\n"
#define HALI_TRACE_STR_CFG_CHK_SPACE_AVAIL          "CfgPgMgmt: ChkSpaceAvail  status=%d pRegionHdr=0x%08x pOldPageHdr=0x%08x flRegion:PageId=0x%x\r\n"
#define HALI_TRACE_STR_CFG_INVALIDATE_OLD_PG        "CfgPgMgmt: InvalidOldPg   status=%d pOldPageHdr=0x%08x\r\n"
#define HALI_TRACE_STR_CFG_COPY_VALID_PGS           "CfgPgMgmt: CopyValidPgs1  status=%d pOldRegHdr=0x%08x pNewRegHdr=0x%08x oldOffset=0x%x\r\n"
#define HALI_TRACE_STR_CFG_COPY_VALID_PGS2          "CfgPgMgmt: CopyValidPgs2  nextOffset=0x%x checkSum=0x%x\r\n"
#define HALI_TRACE_STR_CFG_TRY_PACK_REGION          "CfgPgMgmt: TryPackRegion  status=%d NewRegion:OldRegion=0x%x pOldRegHdr=0x%08x regionFlgs=0x%x\r\n"
#define HALI_TRACE_STR_CFG_PACK_REGION              "CfgPgMgmt: CfgPackRegion  status=%d packdone:count:Region=0x%x\r\n"
#define HALI_TRACE_STR_CFG_FIND_PG                  "CfgPgMgmt: CfgFindPage    StartOffset=0x%x MaxOffset=0x%x PageIDLow=0x%x PageIDHigh=0x%x\r\n"
#define HALI_TRACE_STR_CFG_FIND_PG2                 "CfgPgMgmt: CfgFindPage    status=%d pPgHdr=0x%08x PgChkSum:PgFlags=0x%x\r\n"
#define HALI_TRACE_STR_CFG_INIT_REGION              "CfgPgMgmt: InitRegion     status=%d flStatus=%d Region=0x%x RegionSize=0x%x\r\n"
#define HALI_TRACE_STR_CHK_PERSIST_REGION           "CfgPgMgmt: ChkPersistRg   regValid=%d pPersRegHdr=0x%08x\r\n"
#define HALI_TRACE_STR_CHK_USD_REGION               "CfgPgMgmt: ChkUSDRg       regValid=%d pUSDRegHdr=0x%08x\r\n"
#define HALI_TRACE_STR_CFG_CLEAR_FLAGS              "CfgPgMgmt: ClearFlags     status=%d flags:Region:flStatus=0x%x offset=0x%x\r\n"
#define HALI_TRACE_STR_CFG_PICK_ACTIVE_REGION       "CfgPgMgmt: CfgPickActive  status=%d doneRg1:doneRg2=0x%x ActivePersistRg=%d\r\n"
#define HALI_TRACE_STR_CFG_MARK_DUPE_PG             "CfgPgMgmt: MarkDupPgs     status=%d ActiveRg:PageId=0x%x pPageHdr=0x%08x pLastPgHdr=0x%08x\r\n"
#define HALI_TRACE_STR_CFG_MARK_INCOMP_PGS          "CfgPgMgmt: MarkIncompPgs  status:flStatus=0x%x pRegionHdr=0x%08x pPageHdr=0x%08x offset=0x%x\r\n"
#define HALI_TRACE_STR_CFG_REMOVE_REDUNDANCY        "CfgPgMgmt: RemoveRedund   status=%d pPageHdr=0x%08x PageFlags=0x%08x\r\n"
#define HALI_TRACE_STR_CFG_SET_WRITE_OFFSET         "CfgPgMgmt: SetWriteOffset status=%d pPageHdr=0x%08x offset=0x%x\r\n"
#define HALI_TRACE_STR_CFG_INIT                     "CfgPgMgmt: CfgInit  status=%d ActiveRg=%d\r\n"
#define HALI_TRACE_STR_CFG_CHECK                    "CfgPgMgmt: CfgCheck status=%d Rg1Valid:Rg2Valid:printNum=0x%08x pRegionHdr=0x%08x pPageHdr=0x%08x\r\n"
#define HALI_TRACE_STR_CFG_READ_FROM_SPECIFIC_RG    "CfgPgMgmt: ReadPg status=%d pReadBuffer=0x%08x\r\n"
#define HALI_TRACE_STR_CFG_READ                     "CfgPgMgmt: Read   status=%d pReadBuffer=0x%08x PageId=0x%x Region=0x%x\r\n "
#define HALI_TRACE_STR_CFG_WRITE                    "CfgPgMgmt: Write  status=%d PageId:PrintNum=0x%x Offset=0x%x PageLenFromIMEM=0x%08x\r\n"
#define HALI_TRACE_STR_CFG_DELETE                   "CfgPgMgmt: Delete status=%d PrintNum=%d ActiveRg=%d pPageHdr=0x%08x\r\n"
#define HALI_TRACE_STR_CFG_GLOBAL                   "CfgGlobal: ActivePersistRg=0x%x Flags=0x%x CurrWrOffset=0x%x PrintNum=%d\r\n"

#define HALI_TRACE_STR_TLP_ALLOC_FAILED             "PcieMsg: Failed while allocating %d of %d total TLP Rx buffers\r\n"
#define HALI_TRACE_STR_PCIE_TLP_OVERRUN             "PcieMsg: TLP Rx buffer overrun\r\n"
#define HALI_TRACE_STR_PAYLOAD_BUFFER_FREE_FAILED   "PcieMsg: PCIe VDM payload buffer free failed, status=0x%x\r\n"

#define HALI_TRACE_STR_SYSDMA_INIT_FAILED           "ERROR: SysDMA initialization failed (SysDma :%x) Status:%x\r\n"
#define HALI_TRACE_STR_SYSDMA_MUTEX_ALLOC_FAILED    "ERROR: SysDMA failed while allocating SysDmaAvailable mutex\r\n"
#define HALI_TRACE_STR_SYSDMA_MUTEX_CREATE_FAILED   "ERROR: SysDMA failed while creating SysDmaAvailable mutex\r\n"
#define HALI_TRACE_STR_SYSDMA_CRITSEC_MUTEX_CREATE_FAILED   "ERROR: SysDMA failed while creating SysDmaCriticalSection mutex\r\n"

#define HALI_TRACE_STR_SYSDMA_OS_MUTEX_ALLOC_FAIL   "ERROR: SysDMA failed while allocating OsSysDmaMutex mutex\r\n"
#define HALI_TRACE_STR_SYSDMA_OS_MUTEX_CREATE_FAIL  "ERROR: SysDMA failed while creating OsSysDmaMutex mutex\r\n"
#define HALI_TRACE_STR_SYSDMA_REC_MUTEX_ALLOC_FAIL  "ERROR: SysDMA failed while allocating SysDmaRecTaskMutex mutex\r\n"
#define HALI_TRACE_STR_SYSDMA_REC_MUTEX_CREATE_FAIL "ERROR: SysDMA failed while creating SysDmaRecTaskMutex mutex\r\n"
#define HALI_TRACE_STR_SYSDMA_SEMA_ALLOC_FAILED     "ERROR: SysDMA failed while allocating SysDmaResourceLock semaphore\r\n"
#define HALI_TRACE_STR_SYSDMA_CRITSEC_MUTEX_ALLOC_FAILED     "ERROR: SysDMA failed while allocating SysDmaCriticalSectionLock mutex\r\n"
#define HALI_TRACE_STR_SYSDMA_SEMA_CREATE_FAILED    "ERROR: SysDMA failed while creating SysDmaResourceLock semaphore\r\n"
#define HALI_TRACE_STR_SYSDMA_SEMA_SILFF_ALLOC_FAILED  "ERROR: SysDMA failed while allocating SysDmaResourceLock semaphore\r\n"
#define HALI_TRACE_STR_SYSDMA_SEMA_SILFF_CREATE_FAILED "ERROR: SysDMA failed while creating SysDmaResourceLock semaphore\r\n"
#define HALI_TRACE_STR_SYSDMA_EVENT_ALLOC_FAILED    "ERROR: SysDMA failed while allocating Event Group\r\n"
#define HALI_TRACE_STR_SYSDMA_EVENT_CREATE_FAILED   "ERROR: SysDMA failed while creating Event Group\r\n"
#define HALI_TRACE_STR_SYSDMA_MEM_XFER_FAILED       "ERROR: SysDMA mem transfer failed (IOC:%d PCI:%02X_%08X Len:%dB)\r\n"
#define HALI_TRACE_STR_SYSDMA_MEM_XFER_FAIL_STS     "ERROR: Status %x CommandType %x\r\n"
#define HALI_TRACE_STR_SYSDMA_STILL_ACTIVE          "ERROR: SysDMA%d reports still active for previous operation\r\n"
#define HALI_TRACE_STR_SYSDMA_DBG_INFO              "INFO: SysDMA%d: FwStatus:0x%x, CallerID:0x%x\r\n"
#define HALI_TRACE_STR_SYSDMA_TIMEOUT               "ERROR: SysDMA%d reports still active for current operation\r\n"
#define HALI_TRACE_STR_SYSDMA_TIMEOUT_EXHAUSTED     "ERROR: SysDMA%d still active after %d ms\r\n"
#define HALI_TRACE_STR_SYSDMA_UNEXPECTED_INT        "ERROR: SysDMA%d unexpected InterruptSource %d\r\n"
#define HALI_TRACE_STR_SYSDMA_REQ_RECOVERED         "SysDMA%d clear active after %d ms\r\n"
#define HALI_TRACE_STR_SYSDMA0_DUMP_REGS_0          "SysDMA0: 1200h:%08X 1204h:%08X 1208h:%08X 120Ch:%08X\r\n"
#define HALI_TRACE_STR_SYSDMA0_DUMP_REGS_1          "SysDMA0: 1210h:%08X 1214h:%08X 121Ch:%08X\r\n"
#define HALI_TRACE_STR_SYSDMA1_DUMP_REGS_0          "SysDMA1: 1230h:%08X 1234h:%08X 1238h:%08X 123Ch:%08X\r\n"
#define HALI_TRACE_STR_SYSDMA1_DUMP_REGS_1          "SysDMA1: 1240h:%08X 1244h:%08X 124Ch:%08X\r\n"
#define HALI_TRACE_STR_SYSDMA2_DUMP_REGS_0          "SysDMA2: 1260h:%08X 1264h:%08X 1268h:%08X 126Ch:%08X\r\n"
#define HALI_TRACE_STR_SYSDMA2_DUMP_REGS_1          "SysDMA2: 1270h:%08X 1274h:%08X 127Ch:%08X\r\n"
#define HALI_TRACE_STR_SYSDMA3_DUMP_REGS_0          "SysDMA3: 1290h:%08X 1294h:%08X 1298h:%08X 129Ch:%08X\r\n"
#define HALI_TRACE_STR_SYSDMA3_DUMP_REGS_1          "SysDMA3: 12A0h:%08X 12A4h:%08X 12ACh:%08X\r\n"
#define HALI_TRACE_STR_SYSDMA_ISR_REG_FAIL          "ERROR: Failed to register the ISR for DmaChan = %#x, Interrupt Source = %#x, Status = %#x\r\n"
#define HALI_TRACE_STR_SYSDMA_INIT_SUCCESS          "SysDMA initialized successfully. Supported channels = %#x, SIL = %#x, SysDmaMonitorTimeoutMs = %#x, SysDmaRecoveryTimeoutMs = %#x\r\n"
#define HALI_TRACE_STR_SYSDMA_DUMP_REGS_INV_CHAN    "SysDMA: Invalid DMA channel (%#x) input for dumping register data\r\n"
#define HALI_TRACE_STR_SYSDMA_SSIL_FLAGS            "Dump SysDMA Special SIL flags. DstPort = %#x, CompleterId = %#x, RequesterId = %#x\r\n"
#define HALI_TRACE_STR_SYSDMA_INV_SYSDMAREQ_STRUCT  "ERROR: Invalid input parameter. PtrSysDmaReq = %#x, PtrSysDmaReq->CallerID = %#x\r\n"
#define HALI_TRACE_STR_SYSDMA_GET_SLIFF_SEM_FAIL    "Function haliPCIeSysDmaReq:failed to get SysDmaSilFFSemaphore. osStatus = %#x, status = %#x\r\n"
#define HALI_TRACE_STR_SYSDMA_GET_RESC_SEM_FAIL     "Function haliPCIeSysDmaReq:failed to get SysDmaRescSemaphore. osStatus = %#x, status = %#x\r\n"
#define HALI_TRACE_STR_SYSDMA_GET_AVAIL_MUT_FAIL    "Function haliPCIeSysDmaReq:failed to get SysDmaAvailableMutex. osStatus = %#x, status = %#x\r\n"
#define HALI_TRACE_STR_SYSDMA_GET_CRIT_MUT_FAIL     "Function haliPCIeSysDmaReq:failed to get SysDmaCriticalSectionLock. osStatus = %#x, status = %#x\r\n"
#define HALI_TRACE_STR_SYSDMA_RUN_FAIL_PARITY_FUNC  "SysDMA Run function call fails in haliPCIeSysDmaParityWorkaround. Dma Channel = %#x, status = %#x\r\n"
#define HALI_TRACE_STR_SYSDMA_DUMP_SETPARAMS        "Dump SysDMA Set Parameters. IsIocRequest = %#x, Attributes = %#x, PCIeTag = %#x, PrefixType = %#x\r\n"
#define HALI_TRACE_STR_SYSDMA_SEND_SCSI_FAIL        "ERROR: SysDMA send SCSI sense data fail. Status = %#x\r\n"
#define HALI_TRACE_STR_SYSDMA_DUMP_MON_TASK_PARAM   "Dump SysDMA Monitor & Recovery parameters. State = %#x, DmaChan = %#x, Port = %#x, elapsedTimeMs = %#x\r\n"
#define HALI_TRACE_STR_SYSDMA_DUMP_MON_TASK_TIMES   "Dump SysDMA Monitor & Recovery timings. State = %#x, DmaChan = %#x, Port = %#x, elapsedTimeMs = %#x\r\n"
#define HALI_TRACE_STR_SYSDMA_INV_MON_TASK_STATE    "ERROR: Invalid SysDMA Monitor Task State (= %#x)\r\n"
#define HALI_TRACE_STR_SYSDMA_MON_TASK_MEM_ALLOC_FAIL    "ERROR: Failed to allocate memory to SysDMA Monitor task parameter structure\r\n"
#define HALI_TRACE_STR_SYSDMA_MON_TASK_SCHED_FAIL   "ERROR: Failed to Schedule SysDMA Monitor task. Status = %#x\r\n"
#define HALI_TRACE_STR_SYSDMA_INV_CHAN_DMA_RUN      "ERROR: Invalid DMA Channel number passed to halPCIeSysDmaRun. DmaChan = %#x\r\n"
#define HALI_TRACE_STR_SYSDMA_TIMEOUT_MON_TASK      "DEBUG: SysDMA%d status returned timed out. Hence Monitoring initiated\r\n"
#define HALI_TRACE_STR_SYSDMA_EXEC_STATUS           "DEBUG: SysDMA%d Status returned = %#x.\r\n"
#define HALI_TRACE_STR_SYSDMA_PCIE_ERR_ISR_STAT     "DEBUG: SysDMA%d PCIe Error (ISR) status reported = %#x.\r\n"
#define HALI_TRACE_STR_SYSDMA_ISR_STAT_DUMP         "DEBUG: SysDMA%d Dump DMA Status (%#x) after ISR for SysDma interrupts was called.\r\n"
#define HALI_TRACE_STR_SYSDMA_PCIE_ERR_STATUS       "DEBUG: SysDMA%d PCIe Error status reported = %#x.\r\n"
#define HALI_TRACE_STR_SYSDMA_STATUS_DUMP           "DEBUG: SysDMA%d Dump DMA Status register(%#x) for debugging.\r\n"

#define HALI_TRACE_STR_MPI_MSG_QUEUED               "MPI FRAME: Frame Type|Source|Owner %08x SMID|LMID %08x (mid=%x)\r\n"
#define HALI_TRACE_STR_FRAME_1                      "MPI FRAME: SMID|LMID %08x mid %x Frame Type|Source|Owner %08X (System-Owned)\r\n"
#define HALI_TRACE_STR_FRAME_2                      "MPI FRAME: SMID|LMID %08x mid %x Frame Type|Source|Owner %08X (Local-Owned)\r\n"
#define HALI_TRACE_STR_FRAME_DUMP                   "MPI FRAME: mid %x => SMID|LMID %08x Frame Type|Source|Owner %08X\r\n"

#define HALI_TRACE_STR_FRAME_INIT                   "MPI FRAME: FrameBase 0x%08x FrameSize 0x%08x TotalFrames %d\r\n"

#define HALI_TRACE_STR_DEP_EVENT_GET_FAILED         "haliDepSyncWait failed with status=%d\r\n"
#define HALI_TRACE_STR_SGX_MEM_ALLOC                "Failed to allocate memory during sgx init\r\n"
#define HALI_TRACE_STR_SGX_SGPIO_STATUS             "SGPIO Init failed. Initiator %02x Intvalid: %02x status: %02x\r\n"
#define HALI_TRACE_STR_SGX_ISTWI_STATUS             "Istwi Init failed.  Intvalid: %02x status: %02x\r\n"
#define HALI_TRACE_STR_SGX_SGPIO_INIT               "SGX Sgpio init did not run.  Initiator %02x SgxSgpioInit: %02x SgpioEnable: %02x\r\n"
#define HALI_TRACE_STR_SGX_ISTWI_INIT               "SGX Istwi init did not run.  SgxIstwiInit: %02x NumDevices: %02x\r\n"
#define HALI_TRACE_STR_SGX_ISTWI_DEP_CHK            "Istwi module has not completed initialization\r\n"
#define HALI_TRACE_STR_SGX_SGPIO_DEP_CHK            "Sgpio module has not completed initialization\r\n"
#define HALI_TRACE_STR_LED_INVALID_CONFIG           "LED config page has invalid field\r\n"

#define HALI_TRACE_STR_GPIOPIN_INVALID_MAPPING      "GPIOPIN: Ignoring invalid PCIe mapping 0x%x for gpio pin %d \r\n"

/* ISTWI Errors and Debug */
#define HALI_TRACE_STR_ISTWI_ERROR                  "Istwi Error: status: 0x%02x, line=%d\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_READ_ERROR         "IstwiPkt slave read: channel %d Error status: 0x%02x, line %d\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_ERROR              "IstwiPkt Error: status: 0x%02x, line= %d\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_INFO               "IstwiPkt Info: TID=%d AppId=%d Len=0x%08x line=%d\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_WRITE_STAT_CONF    "IstwiPkt Master Config pkt Stat: i2cStat 0x%02x slvStat 0x%02x wOnly=%d sladdr 0x%02x\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_WRITE_STAT_DATA    "IstwiPkt Master Data pkt Stat: i2cStat 0x%02x slvStat 0x%02x wOnly=%d sladdr 0x%02x\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_WRITE_BUFF_INP     "IstwiPkt Channel %d Master Write Buffer: SLV=%x ChTout=%d SlvTout=%d\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_SLV_STATE          "IstwiPkt Slave State %d line %d\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_RESP_RETRY         "IstwiPkt Channel %d Retry Response: 0x%02x\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_LAST               "IstwiPkt Last Packet: TID=%d AppId=%d\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_RX_BYTES           "IstwiPkt Channel %d RX Bytes Received: Part=%d Total=%d\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_EXCESS_RX_BYTES    "IstwiPkt Channel %d Excess RX Bytes from master\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_CONF_INFO          "IstwiPkt Channel %d Config Packet Received: TID=%d AppId=%d Len=%d\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_DATA_INFO          "IstwiPkt Channel %d Data Packet Received  : TID=%d AppId=%d Seq Num=%d\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_SEND_ERROR         "IstwiPkt Channel %d Master Packet Send Error: 0x%02x\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_ERROR_RESP_RECV    "IstwiPkt Channel %d Master Received Error from Slave: 0x%02x\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_READ_INIT          "IstwiPkt ReadInit Channel %d Slave Addr 0x%02x Pkt Buf Len %d\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_READ_INIT_1        "IstwiPkt ReadInit Reasem Buf Len %d Rec Cb 0x%08x\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_WRITE_INIT         "IstwiPkt WriteInit Channel %d Pkt Buf Len %d\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_RESET_CHANNEL      "IstwiPkt Reset Channel %d\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_RX_BYTES_COMP      "IstwiPkt Channel %d RX Bytes Complete\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_RX_BYTES_ERROR     "IstwiPkt Channel %d RX Bytes Error: status 0x%02x Part=%d Total=%d\r\n"
#define HALI_TRACE_STR_ISTWI_PKT_INVALID_HANDLE     "IstwiPkt Invalid slave handle\r\n"
#define HALI_TRACE_STR_ISTWI_SLAVE_INT_RECV         "ISTWI: Slave Channel %d Interrupt received 0x%08x\r\n"
#define HALI_TRACE_STR_ISTWI_INT_EN                 "ISTWI: Interrupts Enabled 0x%08x\r\n"
#define HALI_TRACE_STR_ISTWI_INT_EN_ISR_EXIT        "ISTWI: Interrupts Enabled 0x%08x Slave Int En 0x%08x ISR Exit\r\n"
#define HALI_TRACE_STR_ISTWI_INT_FIFOSTAT           "ISTWI: Int FIFOstat 0x%08x function %d\r\n"
#define HALI_TRACE_STR_ISTWI_SL_REC                 "ISTWI: Slave Receive Req len %d Data len %d RDCompl %d Data 0x%08x\r\n"
#define HALI_TRACE_STR_ISTWI_READ_SEM_GET_ERR       "ISTWI: SlaveCopyFromRxBuffer Sem Get Err - Channel : %d, Slave : %d. Status 0x%x,  ThreadID 0x%x\r\n"
#define HALI_TRACE_STR_ISTWI_CREATE_HANDLE_ERROR    "ISTWI: Create Handle error - %x\r\n"
#define HALI_TRACE_STR_ISTWI_CREATE_HANDLE          "ISTWI: Create Handle success - %x\r\n"
#define HALI_TRACE_STR_ISTWI_DATA_WRITE_RXBUF       "ISTWI: RxBuffer write: head = %d, tail = %d, data = 0x%x\r\n"
#define HALI_TRACE_STR_ISTWI_DATA_READ_RXBUF        "ISTWI: RxBuffer read: head = %d, tail = %d, data = 0x%x\r\n"
#define HALI_TRACE_STR_ISTWI_SW_HANDLE              "ISTWI: Create Ch %d Slave %d Write Handle 0x%08x. In use %d\r\n"
#define HALI_TRACE_STR_ISTWI_SR_HANDLE              "ISTWI: Create Ch %d Slave %d Read Handle 0x%08x. In use %d\r\n"
#define HALI_TRACE_STR_ISTWI_SW_RELEASE_HANDLE      "ISTWI: Release Write Handle - 0x%08x In use %d Release Instance %d\r\n"
#define HALI_TRACE_STR_ISTWI_SR_RELEASE_HANDLE      "ISTWI: Release Read Handle - 0x%08x In use %d Release Instance %d\r\n"
#define HALI_TRACE_STR_ISTWI_RELEASE_HANDLE         "ISTWI: Release Handle - 0x%08x\r\n"
#define HALI_TRACE_STR_ISTWI_QUEUE_HANDLE_ERROR     "ISTWI: Handle %x Queue Error 0x%08x Instance %d\r\n"
#define HALI_TRACE_STR_ISTWI_SEND                   "ISTWI: Slave send channel %x slave %d SizeofData %d\r\n"
#define HALI_TRACE_STR_ISTWI_SEND_CMPLTED           "ISTWI: Slave send completed status 0x%08x xmited data len %d Write Complete %d\r\n"
#define HALI_TRACE_STR_ISTWI_SEND_FLAGS             "ISTWI: Send status 0x%08x Flags 0x%08x Data 0x%08x\r\n"
#define HALI_TRACE_STR_ISTWI_READFIFO_FLAGS         "ISTWI: Read Fifo Flags 0x%08x\r\n"
#define HALI_TRACE_STR_ISTWI_SL_EVENT               "ISTWI: Event 0x%08x, slave-idx = %d\r\n"
#define HALI_TRACE_STR_ISTWI_OA_Q_WAIT              "ISTWI: Open Accept waiting on queue - handle %x\r\n"
#define HALI_TRACE_STR_ISTWI_OA_Q_REC               "ISTWI: Open Accept recvd queue - handle %x, status %x\r\n"
#define HALI_TRACE_STR_ISTWI_DISABLE_SLAVE_INTRPT   "ISTWI: Disable slave interrupts for channel %d - %d\r\n"
#define HALI_TRACE_STR_ISTWI_ENABLE_SLAVE_INTRPT    "ISTWI: Enable slave interrupts for channel %d - %d\r\n"
#define HALI_TRACE_STR_ISTWI_NOT_ENABL_SLAVE_INTRPT "ISTWI: Slave ints not enabled for channel %d due to other instance keeping disabled. Pending Instance Bitmap = %x - %x\r\n"
#define HALI_TRACE_STR_ISTWI_REG_APP_0              "ISTWI: Slave Register channel %x Address %d:%#x\r\n"
#define HALI_TRACE_STR_ISTWI_REG_APP_1              "ISTWI: BuffSize %d GenCall %x CallBack %x\r\n"
#define HALI_TRACE_STR_ISTWI_UN_REG_APP             "ISTWI: Slave Un Register channel %x Address %2x:%2x\r\n"
#define HALI_TRACE_STR_ISTWI_EVENT_WAIT             "ISTWI: Waiting for event. Instance %d\r\n"
#define HALI_TRACE_STR_ISTWI_READ_TIMEOUT_INTR      "ISTWI: Read timeout Interrupt - Channel : %d, Slave : %d\r\n"
#define HALI_TRACE_STR_ISTWI_READ_TERMINATED        "ISTWI: Read terminated due to new transaction  - Channel : %d, Slave : %d. - %d\r\n"
#define HALI_TRACE_STR_ISTWI_UNEXP_SEND_CMPL        "ISTWI: Slave Unexpected SlaveReadComplete for Channel %d Slave- %d\r\n"
#define HALI_TRACE_STR_ISTWI_UNEXP_READ_NEXT        "ISTWI: Slave Unexpected SlaveReadNextData\r\n"
#define HALI_TRACE_STR_ISTWI_READ_DATA_REG_ERR      "ISTWI: Read data register error - Channel : %d, Slave : %d\r\n"
#define HALI_TRACE_STR_ISTWI_MASTER_FLUSH_STATUS    "ISTWI: Master flush command fail. Istwi status = %#x Channel = %d\r\n"
#define HALI_TRACE_STR_ISTWI_MASTER_FLUSH_ARB_LOSS  "ISTWI: Master flush command  with Arbitration loss. Istwi status = %#x Channel = %d\r\n"
#define HALI_TRACE_STR_ISTWI_MASTER_FLUSH_NAK       "ISTWI: Master flush command with Tx Phase NAK. Istwi status = %#x Channel = %d\r\n"
#define HALI_TRACE_STR_ISTWI_SET_SLV_ADDR           "ISTWI: Set Slave Address Channel %d Slave %d\r\n"
#define HALI_TRACE_STR_ISTWI_REINIT_CHANNEL         "ISTWI: halResetAndReInitIstwiHw Reset Channel %d\r\n"
#define HALI_TRACE_STR_ISTWI_READ_APP_BUFF_FULL     "ISTWI: Insufficient read buffer- Channel : %d, Slave : %d, BUffer Size: %d\r\n"
#define HALI_TRACE_STR_ISTWI_READ_DONE_COPY         "ISTWI: Done copying data from ISR. Waiting for more data. Channel : %d, Slave : %d. head : %d\r\n"
#define HALI_TRACE_STR_ISTWI_UNDEF_SPEED            "ISTWI: Undefined speed mode\r\n"
#define HALI_TRACE_STR_ISTWI_OA_INFO                "ISTWI: Channel %d Open Accept: Direction=%d RepeatStart=%d GenCall=%d\r\n"
#define HALI_TRACE_STR_SMBUS_READ_TSEXT_TIMEOUT     "SMBUS: slave read tSEXT timeout Channel : %d, Slave : %#x\r\n"
#define HALI_TRACE_STR_SMBUS_WRITE_TSEXT_TIMEOUT    "SMBUS: slave write tSEXT timeout Channel : %d, Slave : %d\r\n"
#define HALI_TRACE_STR_SMBUS_READ_TTIMEOUT          "SMBUS: slave read Ttimeout Channel : %d, Slave : %#x\r\n"
#define HALI_TRACE_STR_SMBUS_WRITE_TTIMEOUT         "SMBUS: slave write Ttimeout Channel : %d, Slave : %d\r\n"
#define HALI_TRACE_STR_SMBUS_MASTER_READ            "SMBUS: Read, Channel = %d, Addr = %#x, PECEnable = %d\r\n"
#define HALI_TRACE_STR_SMBUS_MASTER_PARAMS          "SMBUS: TMEXTEnbl = %d, TMEXT = %d, TTMOEnbl = %d, TTMO = %d\r\n"
#define HALI_TRACE_STR_SMBUS_MASTER_WRITE           "SMBUS: Write, Channel = %d, Addr = %#x, PECEnable = %d\r\n"
#define HALI_TRACE_STR_SMBUS_SLAVE_REG              "SMBUS: Slave Register, PECEnable = %d\r\n"
#define HALI_TRACE_STR_SMBUS_SLAVE_REG_PARAMS       "SMBUS: TSextEnbl = %d, TSextVal = %d, TTMOEnbl = %d, TTMO = %d\r\n"
#define HALI_TRACE_STR_SMBUS_GET_SPEED_FAIL         "SMBUS: Failed to get speed for channel = %d\r\n"
#define HALI_TRACE_STR_SMBUS_INVALID_TIME           "SMBUS: Timeout exceeds the 15bits reg width, TimeUs = %d, ClockDivider = %d\r\n"

#define HALI_TRACE_STR_INVALID_INTERRUPT_SRC        "Invalid Interrupt: %d received, abort processing\r\n"

#define HALI_TRACE_STR_ENET_PHY_FOUND               "Found the ethernet phy at address %d\r\n"
#define HALI_TRACE_STR_TXPKTSEND                    "halEtherTxPacketSend: tail: 0x%08x, new entry: 0x%08x\r\n"
#define HALI_TRACE_STR_TXDQENTER                    "halEtherTxDequeue: tail: 0x%08x, current: 0x%08x\r\n"
#define HALI_TRACE_STR_TXDQPKT                      "halEtherTxDequeue: fill BMD %d with pkt: 0x%08x\r\n"
#define HALI_TRACE_STR_TXPKTRELENTER                "halEtherTxPacketRelease: Enter, check BMD %d\r\n"
#define HALI_TRACE_STR_TXPKTREL                     "halEtherTxPacketRelease: BMD %d pkt: 0x%08x pkt: 0x%08x\r\n"

#define HALI_TRACE_STR_TFTP_CREATE_FAILED           "tftp client create failed, NetX status: 0x%08x HAL err: 0x%08x\r\n"
#define HALI_TRACE_STR_TFTP_OPEN_FAILED             "tftp client open failed, NetX status: 0x%08x HAL err: 0x%08x\r\n"
#define HALI_TRACE_STR_TFTP_PKT_FAILED              "tftp client packet alloc failed, status: 0x%08x\r\n"
#define HALI_TRACE_STR_TFTP_READ_FAILED             "tftp client read failed, status: 0x%08x HAL err: 0x%08x\r\n"
#define HALI_TRACE_STR_TFTP_APPEND_FAILED           "tftp client pkt append failed, status: 0x%08x\r\n"
#define HALI_TRACE_STR_TFTP_WRITE_FAILED            "tftp client write failed, status: 0x%08x HAL err: 0x%08x\r\n"

#define HALI_TRACE_STR_TELNET_CONNECT               "telnet connect: ID: %d\r\n"
#define HALI_TRACE_STR_TELNET_DISCONNECT            "telnet client disconnect: ID: %d\r\n"
#define HALI_TRACE_STR_TELNET_APPEND                "telnet send/append err: ID: %d, status: 0x%08x\r\n"
#define HALI_TRACE_STR_TELNET_SEND                  "telnet send socket err: ID: %d, status: 0x%08x\r\n"
#define HALI_TRACE_STR_TELNET_NEWCONNERR            "telnet connect: ID: %d, status: 0x%08x\r\n"
#define HALI_TRACE_STR_TELNET_ENDCONN               "telnet end connection: ID: %d\r\n"

#define HALI_TRACE_STR_DHCP_STATE                   "dhcp state change: %d\r\n"
#define HALI_TRACE_STR_AUTOIP_CALLBACK_ERROR        "AUTOIP callback error: 0x%x\r\n"

#define HALI_TRACE_STR_SYSCLOCK_SET_RTC_ERROR       "HALIOS: Error %d while attempting to set the real-time clock\r\n"
#define HALI_TRACE_STR_SYSCLOCK_UPDT_CB_FAIL        "HALIOS: Failed to register callback for System Time update. Status = %#x\r\n"
#define HALI_TRACE_STR_SYSCLOCK_UPDT_CB_NULL_HDL    "HALIOS: Cannot unregister System Time update callback NULL handle\r\n"

#define HALI_TRACE_STR_TRACECAP_STATE_PAUSED        "Trace Capture state : Paused\r\n"
#define HALI_TRACE_STR_TRACECAP_STATE_RUNNING       "Trace Capture state : Running\r\n"
#define HALI_TRACE_STR_TRACECAP_MODE_NOWRAP         "Trace Capture mode  : No Wrap\r\n"
#define HALI_TRACE_STR_TRACECAP_MODE_WRAP           "Trace Capture mode  : Wrap\r\n"
#define HALI_TRACE_STR_DECODED_ENTRY_GET_FAIL       "Trace decoded entry get failed. Loc: %u\r\n"
#define HALI_TRACE_STR_DECODED_SIZE_GET_FAIL        "Trace decoded buffer get size failed. Loc: %u\r\n"

#define HALI_TRACE_STR_TRACECAP_INVALID_MSG         "INVALID TRACE MSG ID %08Xh SUBSYS %02Xh\r\n"

#define HALI_TRACE_STR_UART_FC_DISABLED             "UART: Flow control is disabled\r\n"
#define HALI_TRACE_STR_UART_SW_FC_ENABLED           "UART: Software flow control is enabled\r\n"
#define HALI_TRACE_STR_UART_HW_FC_ENABLED           "UART: Hardware flow control is enabled\r\n"
#define HALI_TRACE_STR_UART_CTS_DEASSERTED          "UART: CTS pin was deasserted by the host\r\n"
#define HALI_TRACE_STR_UART_CTS_ASSERTED            "UART: CTS pin was asserted by the host\r\n"
#define HALI_TRACE_STR_UART_RTS_DEASSERTED          "UART: RTS pin deasserted by device. Number of bytes in buffer=%d\r\n"
#define HALI_TRACE_STR_UART_RTS_ASSERTED            "UART: RTS pin asserted by device. Number of bytes in buffer=%d\r\n"
#define HALI_TRACE_STR_UART_CTS_TIMEOUT             "UART: Host failed to assert CTS within %d sec, restore TX\r\n"
#define HALI_TRACE_STR_GPIO_INTR_STATUS             "GPIO: ISR (BankA): RawIntrStatus %08Xh. DataIn %08Xh\r\n"

#define HALI_TRACE_STR_SPIDEVICE_CS_INVALID         "SPI: ERROR: Invalid Chip Select %d for SPI%d provided in XML\r\n"
#define HALI_TRACE_STR_SPIDEVICE_UNSUPPORTED        "SPI: Multiple SPI device support is disabled\r\n"
#define HALI_TRACE_STR_SPIDEVICE_INITIALIZED        "SPI%d: Device at CS%d already initialized\r\n"
#define HALI_TRACE_STR_SPIDEVICE_NOT_PRESENT        "SPI%d: Device at CS%d not present\r\n"
#define HALI_TRACE_STR_SPIDEVICE_STATUS             "SPI%d: CS%d flash init (status=%d)\r\n"

#define HALI_TRACE_STR_VTMON_IRQ_ALARM              "VTMON IRQ/ALARM event is triggered\r\n"

#define HALI_TRACE_STR_FMU_COMPLETE2                "FMU SendReplyData GetBuffer RepFreeIx %d Addr:%x%x (SMID:LMID = %x)\r\n"
#define HALI_TRACE_STR_FMU_COMPLETE3                "FMU SendReplyData DMAData %x%x Len:%x\r\n"
#define HALI_TRACE_STR_FMU_REPLY1                   "FMU ReplyMsg Mid|Ioc:%x IocStatus|VF_ID:%x\r\n"
#define HALI_TRACE_STR_FMU_REPLY2                   "FMU Reply Word:%x Value:%x\r\n"
#define HALI_TRACE_STR_FMU_MSG_IOCFACTS             "FMU IocFacts Ioc:%x\r\n"
#define HALI_TRACE_STR_FMU_MSG_IOCINIT              "FMU IocInit Ioc:%x\r\n"
#define HALI_TRACE_STR_FMU_DB_SYSDB_HANDLER         "FMU SysDBHandler DB:%x Ioc:%x\r\n"
#define HALI_TRACE_STR_FMU_DB_SYSDB_TAKEN_HANDLER   "FMU SysDBTakenHandler Ioc:%x\r\n"
#define HALI_TRACE_STR_FMU_DB_REPLY_MSG             "FMU DBReply DBWrite:%x Ioc:%x Func:%x\r\n"
#define HALI_TRACE_STR_FMU_DB_CLEAR                 "FMU ClearDBInt Ioc:%x\r\n"
#define HALI_TRACE_STR_FMU_DB_WRITE_SYS             "FMU DBWriteSys Ioc:%x Value:%x\r\n"
#define HALI_TRACE_STR_FMU_ERROR                    "FMU Err IocNum %x Status %08x Info %08x\r\n"
#define HALI_TRACE_STR_FMU_Q_OVERFLOW               "FMU QOvfl IOC %d %08x\r\n"
#define HALI_TRACE_STR_FMU_HS_FIFO_ERROR            "FMU GenHSFifo Err %08x\r\n"
#define HALI_TRACE_STR_FMU_UNHANDLED_INT            "FMU Unhandled IRQ %x\r\n"
#define HALI_TRACE_STR_FMU_REPLY_WHEN_DISABLED      "FMU attempt to write to disabled Reply FIFO. Ioc:%x\r\n"
#define HALI_TRACE_STR_PCIE_MSG_PULL_ERROR          "PCIe Msg Pull Err:%08x Descript:[%08x:%08x]\r\n"
#define HALI_TRACE_STR_PCIE_RESET_FMU               "PCIe Reset IOC %d - Host Diag:%x, Bsw IntStat:%x\r\n"
#define HALI_TRACE_STR_PCIE_RESET_CCR               "PCIe Reset - CCR Servicing of AdapterReset\r\n"
#define HALI_TRACE_STR_PCIE_IOC_ERROR               "PCIe Invalid IOC:%x\r\n"
#define HALI_TRACE_STR_PCIE_CCR_RAM_1BIT_OVERFLOW   "PCIe CCR Ram RegFile 1Bit Error Overflow Interrupt\r\n"
#define HALI_TRACE_STR_PCIE_CCR_RAM_2BIT_ERROR      "PCIe CCR Ram RegFile 2Bit Error Interrupt\r\n"
#define HALI_TRACE_STR_PCIE_MPT_TAG_SB_FLUSH_WAIT   "PCIe Waiting for MPT non-posted TagSB flush to complete. IOC %d\r\n"

#define HALI_TRACE_STR_ACP_SETUP                    "ACP Setup - MiscellaneousCpuControl:%xh, ACP Region:%xh, DecodeRegion0Config:%xh\r\n"

#define HALI_TRACE_STR_TS_THREAD_EXIT               "Exit Task Scheduler thread\r\n"
#define HALI_TRACE_STR_CB_EVT_NOT_REGISTERED        "ERROR: Callback event %d is not registered\r\n"
#define HALI_TRACE_STR_CB_OBJECT_INVALID            "ERROR: Callback object is NULL\r\n"
#define HALI_TRACE_STR_CB_REG_INCORRECT_PRIORITY    "ERROR: Callbac priority %d is invalid\r\n"
#define HALI_TRACE_STR_CB_REG_FPTR_NULL             "ERROR: Callback function pointer is NULL\r\n"
#define HALI_TRACE_STR_CB_REG_EVT_TABLE_FULL        "ERROR: Callback event table is full\r\n"

#define HALI_TRACE_STR_MGMT_ARM_DB_NOT_INIT         "MGMT-ARM DB(%d) Not Initialized\r\n"
#define HALI_TRACE_STR_MGMT_ARM_DB_INIT_ALREADY     "MGMT-ARM DB(%d) Already Initialized\r\n"
#define HALI_TRACE_STR_MGMT_ARM_DB_HANDLER          "MGMT-ARM DB(%d) Ringed, AppSP: %08x\r\n"
#define HALI_TRACE_STR_MGMT_ARM_FW_SP_WR            "MGMT-ARM DB(%d) Write FwSP: %08x\r\n"
#define HALI_TRACE_STR_MGMT_ARM_CLR_FW_DB_INT       "MGMT-ARM DB(%d) Clear Interrupt\r\n"
#define HALI_TRACE_STR_MGMT_ARM_MASK_FW_DB_INT      "MGMT-ARM DB(%d) Mask(%x) Interrupt\r\n"
#define HALI_TRACE_STR_MGMT_ARM_UNEXP_REQ           "MGMT-ARM DB(%d) Unexpected Req(%d) while Req(%d) is pending\r\n"
#define HALI_TRACE_STR_MGMT_ARM_APP_NOT_TOGGLE      "MGMT-ARM DB(%d) AppFlag not toggled: CachedVal(%08x) NewVal(%08x)\r\n"
#define HALI_TRACE_STR_MGMT_ARM_REQ_LEN_MISMATCH    "MGMT-ARM DB(%d) ReqLen not matched: App(%08x) FW(%08x)\r\n"
#define HALI_TRACE_STR_MGMT_ARM_REPLY_LEN_MISMATCH  "MGMT-ARM DB(%d) ReplyLen not matched: App(%08x) FW(%08x)\r\n"
#define HALI_TRACE_STR_MGMT_ARM_DB_PROCESS          "MGMT-ARM DB(%d) EngineState(%d), AppCached(%08x), FW(%08x)\r\n"
#define HALI_TRACE_STR_MGMT_ARM_DB_UNSUPPORTED_REQ  "MGMT-ARM DB(%d) Unsupported Request %02d\r\n"
#define HALI_TRACE_STR_MGMT_ARM_DB_UNSUPPORTED_ES   "MGMT-ARM DB(%d) Unsupported EngineState %02d\r\n"
#define HALI_TRACE_STR_MGMT_ARM_DB_UNSUPPORTED      "MGMT-ARM DB(%d) Unsupported\r\n"
#define HALI_TRACE_STR_MGMT_ARM_REQ_REPLY_BUF_NULL  "MGMT-ARM DB(%d) EngineState(%d) ReqReply Buffer is NULL (BufLen: %x)\r\n"
#define HALI_TRACE_STR_HOST_TIME_SKEW               "MPI-Host attempt to update the system time. Clock skew: %04d Days:%02d Hours:%02d Minutes:%02d Seconds\r\n"
#define HALI_TRACE_STR_HOST_TIME_SKEW_SKIP          "WARN: MPI-Host skip update the system time status %x TimeSkew %08X:%08X Op %i\r\n"
#define HALI_TRACE_STR_SYSDMA_COMP_TIMEOUT          "SysDMA%d got failure due to completion timeout with req type: 0x%x, low sysAddr: 0x%08x, high sysAddr: 0x%08x\r\n"
#define HALI_TRACE_STR_SYSDMA_TIMEOUT_POST_ACTION   "P%d is disabled(Link Disable set in Link Control Register) to isolate the potential corruption issue due to large PEX tag SB timer\r\n"

#define HALI_TRACE_STR_HISTORY_BUFFER_ERROR         "ERROR: HistoryBuffer Buffer overrun detected (Available Size %Xh Count %Xh HeadPointer %Xh FreePointer %Xh)\r\n"
#define HALI_TRACE_STR_HISTORY_BUFFER_ENTRY_HDR     "ERROR: While adding the entry (Category: %Xh SubCategory: %Xh PayloadLengthInDW %Xh Port %Xh)\r\n"
#define HALI_TRACE_STR_HISTORY_BUFFER_MUTEX_FAIL    "ERROR: Failed to get History Buffer Mutex for BufferId : %d\r\n"
#define HALI_TRACE_STR_HISTORY_BUFFER_GET_ERROR     "ERROR: When getting entries from history buffer (Remaining Bytes to copy %Xh Requested count %Xh Copied count %Xh)\r\n"
#define HALI_TRACE_STR_HISTORY_BUFFER_INVALID_FLAG  "ERROR: History Buffer Config options value 0x%x have invalid bits set\r\n"

#define HALI_TRACE_STR_DUMP_MEM_HEX32               "Memdump: Addr:0x%08x Size:0x%08x\r\n"
#define HALI_TRACE_STR_DUMP_MEM_SKIP_DW             "Memdump: Skipped 0x%x empty Dwords\r\n"
#define HALI_TRACE_STR_DUMP_MEM_HEX32_ADDR          "Addr: 0x%08x: "
#define HALI_TRACE_STR_DUMP_MEM_HEX32_4DW           "DwordDump: 0x%08x 0x%08x 0x%08x 0x%08x\r\n"
#define HALI_TRACE_STR_DUMP_MEM_HEX32_3DW           "DwordDump: 0x%08x 0x%08x 0x%08x\r\n"
#define HALI_TRACE_STR_DUMP_MEM_HEX32_2DW           "DwordDump: 0x%08x 0x%08x\r\n"
#define HALI_TRACE_STR_DUMP_MEM_HEX32_1DW           "DwordDump: 0x%08x\r\n"
#define HALI_TRACE_STR_DUMP_MEM_HEX32_3B            "ByteDump:  0x%02x 0x%02x 0x%02x\r\n"
#define HALI_TRACE_STR_DUMP_MEM_HEX32_2B            "ByteDump:  0x%02x 0x%02x\r\n"
#define HALI_TRACE_STR_DUMP_MEM_HEX32_1B            "ByteDump:  0x%02x\r\n"
#define HALI_TRACE_STR_DUMP_INVALID_PARAM           "Memdump: Invalid Param Addr:%08x, Size:%08x\r\n"

#define HALI_TRACE_STR_VDM_NULL_PARAM               "NULL VDM send message context\r\n"
#define HALI_TRACE_STR_VDM_INVALID_VENDOR           "Invalid vendor type 0x%x\r\n"
#define HALI_TRACE_STR_VDM_INVALID_ROUTING          "Invalid routing method 0x%x\r\n"
#define HALI_TRACE_STR_VDM_SEND_MSG_CTX_DBG0        "VDM send message context Type=0x%x PayloadSize=0x%x RequesterId=0x%x PCIeTag=0x%x\r\n"
#define HALI_TRACE_STR_VDM_SEND_MSG_CTX_DBG1        "VDM send message context VdmType=0x%x TargetId:VendorId=0x%x DstPort=0x%x VendorDefined=0x%x\r\n"


#define HALI_TRACE_STR_HAL_MEM_ERROR                "ERROR: Data corruption at addr: 0x%x, Expected=0x%x,Actual=0x%x\r\n"
#define HALI_TRACE_STR_HAL_MEM_ERROR_SIZE           "ERROR: Data corruption at addr: 0x%x, corrupted size=0x%x\r\n"
#define HALI_TRACE_STR_HAL_INVALID_PTR_FREE         "ERROR: Address passed to free(0x%x) is invalid\r\n"
#define HALI_TRACE_STR_SUPPRESS_MSG_COUNT           "TRACE: Compression removed a duplicate of the previous trace %d times.\r\n"

#define HALI_TRACE_STR_ALADIN_ENABLED_DISABLED      "ALADIN: Is Aladin enabled (1-yes, 0-no): %d\r\n"
#define HALI_TRACE_STR_ALADIN_INVALID_PARAMETER     "ALADIN: Invalid parameter %d\r\n"


#endif /* HALI_DEBUGSTRINGS_H_INCL*/
