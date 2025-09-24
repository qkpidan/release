/***************************************************************************
 *                                                                         *
 *  (c) 2009-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  fwTraceDebugStrings.h
 *          Title:  SAS Expander Firmware Debug and Print routines
 *     Programmer:  Brett Henning
 *  Creation Date:  May 18, 2009
 *
 *
 *  Date      Who   Description
 *  --------  ---   --------------------------------------------------------
 *  09/16/24  SL    DCSG01787068: Debug trace enhanced for TM 
 *  09/03/24  VPK   DCSG01744004: Added trace prints for MPI Management access control
 *                                configuration page support
 *  05/02/24  HN    DCSG01684715: Added trace strings to print FW Faults to trace buffer.
 *  03/29/24  KB    DCSG01652496: Update trace strings for firmware synchronization
 *  03/11/24  SS    DCSG01634770: Add trace for OEM family Id mismatch
 *  02/27/24  VP    DCSG01665417: CSET DCSG01616052: Add trace in MPI Task Management processing path
 *  11/30/23  SS    DCSG01609764: Update trace message for insufficient host diag buffer
 *  02/08/23  JA    DCSG01419552: CSET DCSG01407685: Add trace for SBR validation failure
 *  11/17/22  AD    DCSG01360670: Add a trace to display debug port CCR regdump
 *                                that have been programmed from SBR
 *  09/14/22  GH    DCSG01295346: Replace thread name with thread id in
 *                                FW_TRACE_STR_STACK_OVERFLOW
 *  08/26/22  KB    DCSG01302701: Moved key-update and certificate provisioning
 *                                strings to security library
 *  07/19/22  SS    DCSG01265919: Add new traces for host diag buffer
 *  07/14/22  GH    DCSG01265634: Add FW_TRACE_STR_IMG_SEL_NOT_RECOMMEND
 *  07/08/22  AH    DCSG01260237: Add a newline to trace to display Leaf Cert Validation
 *  06/29/22  AH    DCSG01229212: Add trace to display Salt Read/Write errors
 *  06/27/22  AD    DCSG01249968: Add a trace to indicate key migration failure
 *  06/08/22  AD    DCSG01234907: Add a trace to display FW image syncup op
 *  06/07/22  AD    DCSG01235174: Add a trace string to display the SVN
 *  06/03/22  KB    DCSG01222137: Add new trace for PKCS header extraction
 *  06/02/22  AH    DCSG01147886: Add new trace strings to support Certificate
 *                                Provisioning.
 *  05/04/22  SS    DCSG01191891: Add trace to log minimum host diag buffer
 *                                size required
 *  05/05/22  AD    DCSG01136178: Add new trace to show debug port enablement
 *  04/28/22  KB    DCSG01102254: Add traces for Key Update
 *  03/30/22  LT    DCSG01020820: Add new traces to support security check
 *  03/25/22  RS    DCSG01127833: Add traces for Silicon ID,SES, Mfg and SBR versions
 *  02/03/22  KB    DCSG01078506: Remove unused traces & update mctpcli traces
 *  02/04/22  JA    DCSG01132830: Added trace for MPI task management failure
 *  01/18/22  KD    DCSG01119762: Update trace strings of xmodem flash
 *                                write error
 *  12/23/21  KB    DCSG01101836: Update trace strings for MCTP CLI
 *  11/12/21  KB    DCSG01040994: Move OOB shim strings to a newly created
 *                                oobshim library
 *  10/25/21  MS    DCSG00945623: Added traces for MCTP PCIe (OOB) support
 *  10/07/21  KB    DCSG01070402: Add traces for OOB based MCTP I2C shim
 *  09/06/21  KB    DCSG00948052: Print error numbers in hex for I2C CLI
 *  08/27/21  VP    DCSG01010640: Added trace to capture secure-mode status
 *  08/11/21  MS    DCSG00945617: Added traces for MCTP based on OOBLib
 *  04/19/21  VP    DCSG00949214: Added traces to log compiler version
 *  02/17/21  KB    DCSG00903495: Added traces for failed FW authentication
 *  01/18/21  KB    DCSG00382639: Added I2C CLI traces
 *  12/18/20  MS    DCSG00382633: Added debug prints for MCTP CLI commands
 *  07/21/20  SAN   DCSG00299473: Traces for FW & SPI versions
 *  04/06/20  MS    DCSG00114254: Added extra debug prints for firmware update
 *  04/01/20  MS    DCSG00108553: Added debug prints for mem fail
 *  04/01/20  MS    DCSG00105722: Fixed Timer corruption
 *  01/14/20  MS    PEXSW-1581: Add error string for PLDM Type 5 (verify cmd)
 *  12/19/19  SAN   PEXSW-1553: Add trace for "unsupported" MPI messages
 *  12/05/19  MS    PEXSW-316: Added error strings for PLDM Type 5
 *  10/14/19  VP    PEXSW-1458: Added traces to track outstanding MPI IOs
 *  09/23/19  VP    PEXSW-1428: Added new trace when dropping SCSI requests
 *  05/22/19  MS    PEXSW-323: Added PLDM Type 2 error strings
 *  03/08/19  MS    PEXSW-725: Added PLDM and related (MCTP) error strings
 *  03/07/19  MS    PEXSW-958: Added MCTP error string if PLDM is disabled.
 *  04/17/18  KAM   SCGCQ01719904: Add boot time trace
 *  04/06/18  DJG   SCGCQ01687625: Updated the xmodem protocol to support
 *                  Xmodem/CRC.
 *  11/22/17  VHM   SCGCQ01513633: Added traces related to MCTP discovery
 *                                 over PCIe VDM.
 *  10/11/17  VHM   SCGCQ01473057: Added strings related to  MCTP CLI Init.
 *  09/13/17  BP    SCGCQ01449235: Added trace for unknown image type.
 *  09/07/17  VHM   SCGCQ01233853: Added error and debug traces for MCTP.
 *  08/09/17  VHM   SCGCQ01233850: Added firmware traces for MCTP over PCIe VDM.
 *  07/03/17  VHM   SCGCQ01233847: Add firmware traces for MCTP.
 *  06/26/17  BH    SCGCQ01378824: Added FW_TRACE_STR_FLASH_INIT_FAIL
 *  05/10/17  DJG   SCGCQ01332193: Restored NetX and Telnet server support.
 *  03/31/17  BP    SCGCQ01289320: Add FW_TRACE_STR_TRACE_DATA_SKIPPED.
 *  06/23/16  JM    SCGCQ01040942: Support to remove extra trace messages
 *                  during firmware update.
 *  06/07/16  KAM   SCGCQ01110325: Add an MPI config request trace message.
 *  05/17/16  KAM   SCGCQ01088830: Add SCSI IO response trace message
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT defines to SCSI.
 *  03/28/16  BP    SCGCQ01046330: Added SCSI/SSPT debug strings.
 *  01/04/16  JTC   SCGCQ00896528: Add Mid field to unhandled MPI Request print.
 *  06/15/15  MJK   SCGCQ00873310: Add MPI messaging thread
 *  04/23/15  MJK   SCGCQ00852662: Move FMU strings to HAL
 *  04/09/15  MJK   SCGCQ00845787: Added new FMU strings.
 *  02/01/15  KAM   Initial Tiger version from Cub
 *  08/11/14  SVN   SCGCQ00738753: Copyright header updated.
 *  05/18/09  BJH   Initial Expander version
 *
 * Description
 * ------------
 * This file contains FW debug and print strings
 *
 *-------------------------------------------------------------------------
 */

#ifndef FW_TRACEDEBUGSTRINGS_H_INCL
#define FW_TRACEDEBUGSTRINGS_H_INCL

 /* Note: the content of this file should not be used directly.  The build process
  * uses this to create fwTraceDebug.c and fwTraceDebug.h, which should be used.
  *
  * These should be used like this: FW_PRINT4(FW_TRACE_STR_STARTIO, FW_TRACE_IOPATH_MED, ((DevHandle << 16) |
  * Mid), ptrDevice->Flags.Word, cdb, lba );
  *
  * NOTE: ALL constants MUST start with FW_TRACE_STR_ in order to be used for fwTraceDebug.c/fwTraceDebug.h
 */

#define FW_TRACE_STR_DBG_BLANK_LINE                 "\r\n"
#define FW_TRACE_STR_CLI                            "CLI added trace: 0x%08x\r\n"
#define FW_TRACE_STR_TIMESTAMP                      "[%d:%d]: "
#define FW_TRACE_STR_BOOT_TIME                      "Boot time: %dus (%dms) [Loader started @ %dus (~%dms)]\r\n"
#define FW_TRACE_STR_DISPLAY_CHIP_SECURE_MODE       "Secure-Boot: %C\r\n"
#define FW_TRACE_STR_DISPLAY_FW_REVISION            "FW ver %d.%d.%d.%d\r\n"
#define FW_TRACE_STR_DISPLAY_SPI_REVISION           "SPI library ver %d.%d.%d.%d\r\n"
#define FW_TRACE_STR_DISPLAY_SES_REVISION           "SES ver %d.%d.%d.%d\r\n"
#define FW_TRACE_STR_DISPLAY_SES_REVISION_NA        "SES ver N/A\r\n"
#define FW_TRACE_STR_DISPLAY_MFG_REVISION           "MFG ver %d.%d.%d.%d\r\n"
#define FW_TRACE_STR_DISPLAY_SBR_REVISION           "SBR ver %08X\r\n"
#define FW_TRACE_STR_DISPLAY_CHIP_UNIQUE_ID         "Unique Silicon 72-bit ID: %02X-%08X-%08X\r\n"
#define FW_TRACE_STR_DISPLAY_TOOL_VER_UNKNOWN       "Built with Unknown Compiler %X.%02X (build %X)\r\n"
#define FW_TRACE_STR_DISPLAY_TOOL_VER_ARM           "Built with ARM Compiler %X.%02X (build %X)\r\n"
#define FW_TRACE_STR_DISPLAY_TOOL_VER_GNU           "Built with GNU Compiler %X.%02X (build %X)\r\n"
#define FW_TRACE_STR_SEV_LEVEL                      "Trace severity changed to %d\r\n"
#define FW_TRACE_STR_TLNT_PKT_POOL_CREATION_FAIL    "Failed to create NetX packet pool for Telnet\r\n"
#define FW_TRACE_STR_TELNET_SRV_FAIL                "Failed to create Telnet server thread\r\n"
#define FW_TRACE_STR_XMODEM_QUIT                    "xmodem: Quit\r\n"
#define FW_TRACE_STR_XMODEM_SOH                     "xmodem: SOH 0x%x 0x%x\r\n"
#define FW_TRACE_STR_XMODEM_ACK                     "xmodem: ACK Next Pkt 0x%x\r\n"
#define FW_TRACE_STR_XMODEM_EOT_CAN                 "xmodem: EOT / CAN\r\n"
#define FW_TRACE_STR_XMODEM_BADCRC                  "xmodem: NAK bad CRC\r\n"
#define FW_TRACE_STR_XMODEM_BAD_PKTNUM              "xmodem: NAK bad packet number RX\r\n"
#define FW_TRACE_STR_XMODEM_FLASH_WRITE_ERR         "xmodem: Flash Write Error %d\r\n"
#define FW_TRACE_STR_XMODEM_RETRY                   "xmodem: Retry\r\n"
#define FW_TRACE_STR_XMODEM_BADNUM                  "xmodem: Wrong PktNum, want 0x%x\r\n"
#define FW_TRACE_STR_XMODEM_RWBUFF_READ_START_FAIL  "xmodem: rwBufferReadStart failed %d\r\n"
#define FW_TRACE_STR_XMODEM_RWBUFF_READ_VALID_FAIL  "xmodem: rwBufferReadValidation failed %d\r\n"
#define FW_TRACE_STR_XMODEM_MALLOC_FAIL             "xmodem: xFileTransByte malloc failed\r\n"
#define FW_TRACE_STR_XMODEM_TX_CAN_ACK_FAIL         "xmodem: TX CAN-ACK failed\r\n"
#define FW_TRACE_STR_XMODEM_RWBUFF_READ_FAIL        "xmodem: rwBufferRead failed %d\r\n"
#define FW_TRACE_STR_XMODEM_TX_CAN_FAIL             "xmodem: TX CAN failed\r\n"
#define FW_TRACE_STR_XMODEM_RX_CAN_ACK_FAIL         "xmodem: RX CAN-ACK failed\r\n"
#define FW_TRACE_STR_XMODEM_LOST_ACK_CAN            "xmodem: Lost ACK of CAN\r\n"
#define FW_TRACE_STR_XMODEM_TX_DATA_FAIL            "xmodem: xFileTransByte TX DATA failed\r\n"
#define FW_TRACE_STR_XMODEM_RX_DATA_ACK_FAIL        "xmodem: xFileTransByte RX DATA-ACK failed\r\n"
#define FW_TRACE_STR_XMODEM_TX_REP_DATA_FAIL        "xmodem: xFileTransByte TX REP-DATA failed\r\n"
#define FW_TRACE_STR_XMODEM_TX_EOT_FAIL             "xmodem: xFileTransByte TX EOT failed\r\n"
#define FW_TRACE_STR_XMODEM_RX_EOT_ACK_FAIL         "xmodem: xFileTransByte RX EOT-ACK failed\r\n"
#define FW_TRACE_STR_XMODEM_RWBUFF_WRITE_START_FAIL "xmodem: rwBufferWriteStart failed %d\r\n"
#define FW_TRACE_STR_XMODEM_RWBUFF_WRITE_VALID_FAIL "xmodem: rwBufferWriteValidation failed Sts=0x%x ID=0x%x\r\n"
#define FW_TRACE_STR_XMODEM_TX_HANDSHAKE_FAIL       "xmodem: TX handshake failed\r\n"
#define FW_TRACE_STR_XMODEM_TX_ACK_FAIL             "xmodem: xFileRcveByte TX ACK failed\r\n"
#define FW_TRACE_STR_XMODEM_TX_NAK_FAIL             "xmodem: xFileRcveByte TX NAK failed\r\n"
#define FW_TRACE_STR_XMODEM_TX_REP_ACK_FAIL         "xmodem: xFileRcveByte TX REP-ACK failed\r\n"

#define FW_TRACE_STR_FAULT_CONSOLE_NOT_INIT         "Fault console not initialized\r\n"
#define FW_TRACE_STR_RW_BUFFER_NEW_DOWN             "RWBuffer: Download,buf=0x%x,thread %x\r\n"
#define FW_TRACE_STR_RW_BUFFER_NEW_DOWN_PREEMPT     "RWBuffer: Preempted download,buf=0x%x,thread %x,preempted %x\r\n"
#define FW_TRACE_STR_RW_BUFFER_END_DOWN             "RWBuffer: End of download on thread %x\r\n"
#define FW_TRACE_STR_RW_BUFFER_THREAD_DENIED        "RWBuffer: Download on thread %x with offset %x cannot preempt download on thread %x\r\n"
#define FW_TRACE_STR_RW_BUFFER_BAD_IMAGETYPE        "RWBuffer: Unrecognized image type: %x\r\n"
#define FW_TRACE_STR_RW_BUFFER_FW_AUTH_FAIL         "RWBuffer: FW Image authentication Failed, Sts %x\r\n"
#define FW_TRACE_STR_RW_BUFFER_FW_VALIDATION_FAIL   "RWBuffer: FW Image checksum validation Failed, Sts %x\r\n"
#define FW_TRACE_STR_RW_BUFFER_SBR_VALIDATION_FAIL  "RWBuffer: SBR Image validation Failed, Sts %x\r\n"
#define FW_TRACE_STR_RW_BUFFER_FT_VALIDATION_FAIL   "RWBuffer: Flash table validation Failed, Sts %x\r\n"
#define FW_TRACE_STR_RW_BUFFER_OEM_ID_MISMATCH      "RWBuffer: OEM ID mismatch for Image type %d, OEM IDs 0x%x vs 0x%x\r\n"
#define FW_TRACE_STR_FLASH_INIT_FAIL                "BootRecoveryCheck: Flash initialization failed\r\n"
#define FW_TRACE_STR_SECURITY_VER_NUM_CHECK_FAIL    "Security: Security Version Number check failed\r\n"
#define FW_TRACE_STR_IMAGE_SYNC_FAILURE             "Failed to sync copy1 and copy2 (status=%d)\r\n"
#define FW_TRACE_STR_IMAGE_SYNC_DONE                "FW image synced from reg(%d) to reg(%d)\r\n"
#define FW_TRACE_STR_SCSI_MODESENSE_ALLOC_FAILURE   "SCSI: Malloc for mode parameter list failed.\r\n"
#define FW_TRACE_STR_SCSI_SCSI_CMD_STARTED          "SCSI: Initiator = 0x%08x\r\n"
#define FW_TRACE_STR_SCSI_CDB                       "SCSI: CDB = 0x%08x 0x%08x 0x%08x 0x%08x\r\n"
#define FW_TRACE_STR_SCSI_CMD_RESPONSE              "SCSI: Resp Status=0x%x, ScsiStat=0x%x, SenseDataPres=%d, SenseKey/AscAscq=0x%08x\r\n"
#define FW_TRACE_STR_SCSI_TM_1                      "SCSI: TM(0x00-0x0F)  = 0x%08x 0x%08x 0x%08x 0x%08x\r\n"
#define FW_TRACE_STR_SCSI_TM_2                      "SCSI: TM(0x10, 0x30) = 0x%08x 0x%08x\r\n"

#define FW_TRACE_STR_MPI_MSG_THREAD_START           "MPI Msg Req|Started %04x Threads\r\n"
#define FW_TRACE_STR_MPI_MSG_RCVD                   "Rx %8x: MPI Ioc %08x PtrMsg %08x Func|Mid %08x\r\n"
#define FW_TRACE_STR_SCSIIO_REPLY                   "Tx %8x: MPI Ioc %08x PtrMsg %08x Func|Mid %08x (ScsiIO)\r\n"
#define FW_TRACE_STR_MPIIO_REPLY                    "Tx %8x: MPI Ioc %08x PtrMsg %08x Func|Mid %08x (MpiReply)\r\n"
#define FW_TRACE_STR_MPI_MSG_UNSUPPORTED            "MPI: Message function %02Xh not supported (IOC=%02d MsgID=%04Xh)\r\n"
#define FW_TRACE_STR_MPI_MSG_UNHANDLED              "MPI: Unknown message fn %02Xh not handled (IOC=%02d MsgID=%04Xh)\r\n"
#define FW_TRACE_STR_MPI_MSG_DROP_SCSI_REQ          "MPI: IOC Not Enabled. Ignore SCSI Request. Ioc|Func %08x Mid %08x\r\n"
#define FW_TRACE_STR_MPI_CFGPG_RCVD                 "MPI: CFG Msg - PtrMsg %08x, PageType/Num=%02x/%02x, Action=%02x\r\n"
#define FW_TRACE_STR_DBG_ABORT_DATA_XFER            "MPI TM: PtrTransport %08x PtrMsg %08X. MPT is RESET. Abort SysDMA xfer %d bytes  (mid = %x)\r\n"
#define FW_TRACE_STR_MPI_TASK_MGMT_SUCCESS          "MPI TM: Success. EventFlag %x PtrMsg %08x AbortReqCnt %x (mid = %x)\r\n"
#define FW_TRACE_STR_MPI_TASK_MGMT_FAIL             "MPI TM: Failure Status %x EventFlag %x TmThread %x AbortReqCnt %x\r\n"
#define FW_TRACE_STR_MPI_TASK_MGMT_FINDTAG          "MPI TM: TaskType %d Func | Mid2Abort %x SMID %x PtrTm->DevHandle | PtrMsg->ScsiIo.DevHandle %08x\r\n"
#define FW_TRACE_STR_MPI_TASK_MGMT_ABRT_REQ         "MPI TM: Abort Requested. Thread-IO:TM %x TMMid %x AbortingReqCount %d (IO mid=%x)\r\n"
#define FW_TRACE_STR_SCSIIO_ABORT_RECVD             "MPI TM: IoThread %x ABORT request received. AbortingReqCount %d PtrMsg %x (mid = %x)\r\n"
#define FW_TRACE_STR_SCSIIO_ABORTED                 "MPI TM: IoThread %x ABORT request completed. Wakeup TMThread(%d)  PtrMsg %x (mid = %x)\r\n"
#define FW_TRACE_STR_MPI_ACCESS_CONFIG_PAGE_READ    "MPI access configuration page read successfully. Host port configuration count=%u\r\n"
#define FW_TRACE_STR_MPI_ACCESS_CONFIG_NOT_FOUND    "MPI Management Access Control Configruation Page not found\r\n"
#define FW_TRACE_STR_MPI_ACCESS_CONFIG_INVALID      "MPI Management Access Control Configuration Page is Invalid\r\n"
#define FW_TRACE_STR_MPI_ACCESS_NO_FUNCTIONALITY    "MPI Management Access Control configuration - All Functionality Disabled. IocNum %u. ID%u\r\n"
#define FW_TRACE_STR_MPI_ACCESS_BUF_ID_ACCESS_DIS   "MPI Management Access Control Configuration - Buffer ID access disabled. IocNum = %u, Buffer ID = 0x%X, Operation = 0x%X\r\n"

#define FW_TRACE_STR_MPI_TASK_MGMT_TIMEDOUT         "MPI TM: timed out. Status %x TmThread %x AbortReqCnt %x\r\n"
#define FW_TRACE_STR_MPI_TASK_MGMT_REPLY            "MPI TM: TaskMgmtReply IOCStatus %x ResponseCode %x IOCLogInfo %x TerminationCount %x\r\n"

#define FW_TRACE_STR_CLI_THREAD_ERROR               "cliCreateSession: Thread create error (status=%d)\r\n"
#define FW_TRACE_STR_COREDUMP_NO_STORAGE            "CoreDump: Generation of coredumps for fatal firmware events disabled due to no available coredump storage\r\n"
#define FW_TRACE_STR_STACK_OVERFLOW                 "Thread 0x%x stack overflowed: Stack Start=%08Xh Size=%08Xh Highest Address=%08Xh\r\n"

#define FW_TRACE_STR_TRACE_DATA_SKIPPED             "Trace: Number of concurrent traces resulted in dropped traces to diagnostic buffers\r\n"
#define FW_TRACE_STR_TRACE_DIAG_BUFFER_INFO         "Trace: Minimum host diag buffer size: %d bytes\r\n"
#define FW_TRACE_STR_DIAG_BUF_INSUFFICIENT          "ERROR: Trace: Size of the host diag buffer is insufficient to proceed. Remaining: 0x%x bytes, Required: 0x%x bytes\r\n"
#define FW_TRACE_STR_DIAG_BUF_IS_ACTIVE             "Trace: Host diag buffer isActive=%d\r\n"
#define FW_TRACE_STR_DIAG_POST_PARAM                "Trace: Host diag Buffer Post params: ExtType %d, ChainOffset 0x%x, AddrLow 0x%x, Buffer Length 0x%x\r\n"

#define FW_TRACE_STR_MCTPCLI_CFG_PAGE_ALLOC_FAIL    "MCTP CLI: MCTP Cfg page memory allocation fail\r\n"
#define FW_TRACE_STR_MCTPCLI_CFG_PAGE_RD_ERR        "MCTP CLI: MCTP config page read error\r\n"
#define FW_TRACE_STR_MCTPCLI_ISTWI_CFG_PAGE_RD_ERR  "MCTP CLI: ISWTI config page read error\r\n"
#define FW_TRACE_STR_MCTPCLI_REG_BUF_ALLOC_FAIL     "MCTP CLI: Memory allocation for slave register buffer fail\r\n"
#define FW_TRACE_STR_MCTPCLI_RX_BUF_ALLOC_FAIL      "MCTP CLI: Memory allocation for RX buffer fail\r\n"
#define FW_TRACE_STR_MCTPCLI_SLAVE_REG_FAIL         "MCTP CLI: Fail Registering the Slave for Rx\r\n"
#define FW_TRACE_STR_MCTPCLI_MEM_ALLOC_FAIL         "MCTP CLI: Failed to allocate memory for MCTP ISTWI config page\r\n"
#define FW_TRACE_STR_MCTPCLI_RXBUFF_NOT_AVAIL       "MCTP CLI: No Rx Buffer available\r\n"
#define FW_TRACE_STR_MCTPCLI_INIT_FAIL              "MCTP CLI: Test Harness Init Fail\r\n"
#define FW_TRACE_STR_MCTPCLI_MSGQ_BUFF_ALLOC_FAIL   "MCTP CLI: Allocating Msg queue buffer failed\r\n"
#define FW_TRACE_STR_MCTPCLI_MSGQ_ALLOC_FAIL        "MCTP CLI: Msg queue allocation failed\r\n"
#define FW_TRACE_STR_MCTPCLI_MSGQ_CREATE_FAIL       "MCTP CLI: Msg queue creating failed\r\n"
#define FW_TRACE_STR_MCTPCLI_MUTEX_ALLOC_FAIL       "MCTP CLI: Mutex allocation failed\r\n"
#define FW_TRACE_STR_MCTPCLI_MUTEX_CREATE_FAIL      "MCTP CLI: Mutex creating failed\r\n"

#define FW_TRACE_STR_I2C_CLI_THREAD_CREATE_ERROR    "I2C CLI: Slave test thread create failed Error = %#x\r\n"
#define FW_TRACE_STR_I2C_CLI_OPENACCEPT_FAIL        "I2C CLI: Slave open accept failed Error = %#x\r\n"
#define FW_TRACE_STR_I2C_CLI_SLAVE_WRITE_FAIL       "I2C CLI: Slave write failed Error = %#x\r\n"
#define FW_TRACE_STR_I2C_CLI_SLAVE_RECEIVE_FAIL     "I2C CLI: Slave receive failed Error = %#x\r\n"
#define FW_TRACE_STR_I2C_CLI_SLAVE_REG_FAIL         "I2C CLI: Fail Registering the Slave for Rx\r\n"
#define FW_TRACE_STR_I2C_CLI_REG_BUF_ALLOC_FAIL     "I2C CLI: Memory allocation for slave register buffer fail\r\n"
#define FW_TRACE_STR_I2C_CLI_RX_BUF_ALLOC_FAIL      "I2C CLI: Memory allocation for RX buffer fail\r\n"

#define FW_TRACE_STR_DBG_PORT_CFG_ERR               "Debug Port Configuration Error (status=%d)\r\n"
#define FW_TRACE_STR_DBG_PORT_CFG_FRM_SBR           "SBR to CCR: HwDbgPortDsbl: 0x%08X, McpuAuthEnbl: 0x%08X, CoreSightAuthEnbl: 0x%08X, DiagHwEnbl: 0x%08X\r\n"
#define FW_TRACE_STR_DBG_PORT_CFG_FRM_SBR_1         "SBR to CCR: McpuWrAccessDsbl: 0x%08X\r\n"

#define FW_TRACE_STR_DISPLAY_SECURITY_VERSION        "Security ver %d (in SOTP: 0x%08x_%08x)\r\n"

#define FW_TRACE_STR_IMG_SEL_NOT_RECOMMEND           "NOTE: Detected MODE_SEL[4:1] STRAP is %u%u%u%ub. Recommend set to 1000b for SBR 0/1.\r\n"

#define FW_TRACE_STR_FW_FAULT_FILE_NAME              "Firmware Fault Code=0x%04X Filename: %s  Line: %d\r\n"
#define FW_TRACE_STR_INVALID_EVENT_BUFFER_ID	     "Repeated Buffer ID %d at index %d this event will be discarded\r\n"

#endif /* FW_TRACEDEBUGSTRINGS_H_INCL*/
