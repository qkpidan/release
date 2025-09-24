/***************************************************************************
 *                                                                         *
 *  (c) 2009-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliHealth.h
 *          Title:  Atlas Health API
 *     Programmer:  Brett Henning
 *  Creation Date:  January 26, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  09/24/24  KD   DCSG01801866: SerDes info coredump section has been updated to include
 *                               additional amp and qskew parameters
 *  08/26/24  SL   DCSG01744002: OOB Task scheduler fault code added
 *  08/23/24  PK   DCSG01774678: Removed the prototype for haliTraceTimeStamp and
 *                               added CompressThreshold param to haliTraceInitializeTracing
 *  08/08/24  MG   DCSG01743826: Add structs for coredump traps section updates
 *  08/09/24  KB   DCSG01761506: Add function to dump memory contents to trace
 *  08/09/24  SS   DCSG01757308: Add hardware info section to coredump to dump the
 *                               hardware registers
 *  08/05/24  RS   DCSG01760131: Added coredump section type for history buffer
 *  08/01/24  SB   DCSG01768971: Enhanced coredump by increasing the trace log
 *                               entries from 512 to 1024
 *  08/01/24  SYI  DCSG01770020: Revert DCSG01704664 coredump on error feature
 *  07/23/24  VPK  DCSG01763267: CSET DCSG01753232: Updated the arguments of
 *                               haliTraceDecodeBufferRead and the corresponding
 *                               function pointer to pass the offset. Also added
 *                               declaration for haliTraceDecodeGetBufferSize().
 *  06/14/24  HN   DCSG01704664: Added another coredump source (AER error) to the coredump
 *  05/16/24  SYI  DCSG01609958: Add coredump defines for hot plug failure entries
 *  05/08/24  GH   DCSG01703904: Change type of ISR count and total time to
 *                               UL64 in HALI_COREDUMP_SECTION_IRQ_PROFILE_DATA
 *  12/04/23  VPK  DCSG01609760: Added documentation for HALI_TRACE_DECODE_TEMP_BUFFER_SIZE
 *  10/23/23  VPK  DCSG01549181: Function pointer declartion, function declaration
 *                               and macro definitions for decoded trace log support.
 *  09/27/23  KB   DCSG01580475: Add SlotCap, SlotCtrlStat regs and TLP FIFO to
 *                               coredump
 *  09/08/23  SYI  DCSG01557206: Add HALI Coredump PCIE PORT PROP structure
 *  08/14/23  JA   DCSG01545671: CSET DCSG01519002: Move haliGetExecutionContext
 *                               and execution context enum from haliUtilities.h
 *  06/01/23  KB   DCSG01494059: Add MPT section to coredump
 *  04/25/23  KB   DCSG01448765: Add sysDMA section to coredump
 *  04/24/23  KB   DCSG01448762: Increase number of traces stored in coredump
 *                               from 200 to 512
 *  03/22/23  PT   DCSG01452742: Added fault code for IPC failures
 *  02/14/23  MS   DCSG01424736: Added SPDM coredump support
 *  02/10/23  LT   DCSG01314161: Add new PMG fault code(0xBF0D) for synthetic tree check
 *  02/08/23  JA   DCSG01419559: CSET DCSG01416230: Updated watchdog reset API
 *                               to allow only chip reset
 *  12/09/22  JA   DCSG01335158: Define range for Security fault codes for each FW layer
 *  12/05/22  KB   DCSG01314154: Added fault code and trace handling for SMM
 *  11/28/22  KB   DCSG01352826: CSET DCSG01340662: Add APIs to acquire and
 *                               release coredump mutex
 *  08/26/22  KB   DCSG01302701: Add Trace subsystem definition for security lib
 *  08/19/22  GH   DCSG01288861: Add UniqueSiliconID to coredump's FWREV section
 *  07/18/22  KB   DCSG01267526: Add us delay init function and update comments
 *                               for us delay function
 *  05/27/22  SAN  DCSG01227251: Add Chip Device ID field for coredump storage
 *  03/31/22  MS   DCSG01132838: CSET DCSG01113388: Add/Modified PMG fault
 *                               codes related to mutexes
 *  03/30/22  LT   DCSG01020820: Add two new Fault code to support SVN feature
 *  03/24/22  MS   DCSG01131506: CSET DCSG01113394: Add fault codes and support
 *                               for DMA monitor task
 *  03/03/22  DC   DCSG91137457: Add HALI_PRINT_SUBSYS_SPI for SPI lib to FW trace support
 *  03/03/22  SS   DCSG01139997: CSET DCSG01030475: Add support to include
 *                               task scheduler section in coredump
 *  02/28/22  KD   DCSG01150928: Include PLDM cmd RWBuffer status in OOB coredump
 *  02/25/22  KD   DCSG01101850: Enhance coredump to include OOB debug information
 *  02/22/22  DC   DCSG91141529: CSET DCSG01030827: Add code to support
 *                               thread-stack coredump
 *  02/03/22  KB   DCSG01078506: Removed older oob_common based PLDM support
 *  01/24/22  SS   DCSG01122802: CSET of DCSG00312332: Add new fault code for
 *                               improper API usage
 *  02/08/22  AKH  DCSG01122126: Change coredump definition for FW region 1
 *                               and 2 as the flash regionId of FW copy 1 and 2.
 *  01/04/22  JA   DCSG01101852: Add a new structure to hold GDMA RAM err counter
 *                               and modified few structure to accomodate 144 ports
 *  11/29/21  KB   DCSG01070402: Added new fault codes for MCTP
 *  11/04/21  KB   DCSG01040994: Add Trace subsystem definition for OOB shim lib
 *  10/18/21  CA   DCSG01049401: Added SecureMode to _HALI_COREDUMP_SECTION_FWREV.
 *  08/17/21  SAN  DCSG01019925: CSET DCSG00944692: Add fault codes for MCTP notify
 *                               task fail & task scheduler shutdown timeout
 *  08/13/21  KB   DCSG01017050: Define HALI_PRINT_SUBSYS_PLDM at all times
 *  07/26/21  KB   DCSG00946465: Add Trace subsystem definition for OOB
 *  05/17/21  ASV  DCSG00954233: CSET of DCSG00383114: Added a new API to schedule
 *                 deferred reset operation
 *  04/19/21  SAN  DCSG00951127: CSET DCSG00305997: Re-purpose "SCE" ver --> SPI ver
 *  03/09/21  MC   DCSG00831326: Add Trace subsystem definition for PTrace
 *  07/22/20  SAN  DCSG00301523: CSET DCSG0124986: HAL registered shutdown fn
 *  06/29/20  AD   DCSG00245646: Enhance the coredump to include PCIe properties
 *  06/12/20  VP   DCSG00242320: Add new log status INITIALIZED, WRITE PROTECTED
 *  01/11/20  SAN  PEXSW-1580: Rename HALI_LOG_LOCALE_EXP --> XX_GENERAL
 *  08/05/19  PU   PEXSW-597: Add callback support for shutdown event
 *  07/11/19  MS   PEXSW-323: Added PLDM trace debug string support
 *  06/04/19  PU   PEXSW-1197: Added new API haliWatchdogTimerRestart
 *  05/21/19  VP   PEXSW-1170:Add backplane tracing support
 *  03/18/19  MS   PEXSW-725: Added new fault codes for PLDM
 *  02/14/19  PU   PEXSW-929: Add new Log Status LOG_STATUS_DISABLED
 *  09/17/18  KF   PEXSW-398: Add CLI WatchDog Timer Command flags
 *  03/13/18  JM   SCGCQ01629064: Fix merging errors from SCGCQ01576886.
 *  02/16/18  JM   SCGCQ01576886: Add OCM log locale and ECC fault.
 *  03/05/18  BP   SCGCQ01581489: Removed unused definitions.
 *  11/20/17  JM   SCGCQ01499052: Remove support for I2C DMA feature.
 *  08/30/17  BP   SCGCQ01431611: Removed unused heartbeat defines.
 *  08/09/17  VHM  SCGCQ01233850: Added fault codes related to MCTP queue.
 *  08/09/17  BP   SCGCQ01040984: Removed unused function headers.
 *  07/03/17  VHM  SCGCQ01233847: Add fault codes for MCTP.
 *  07/25/17  JM   SCGCQ01204606: Remove obsolete ADC fault code.
 *  07/19/17  SS   SCGCQ01351764: Added HwBondOption field to
 *                 HALI_COREDUMP_SECTION_FWREV structure
 *  07/11/17  BH   SCGCQ01391348: Added delay multiplier values.
 *  05/10/17  DJG  SCGCQ01332193: Restored NetX and Telnet server support.
 *  03/31/17  BP   SCGCQ01289320: Update haliTraceGetBufferParameters() header
 *  03/24/17  DJG  SCGCQ01049639: Add watchdog timer support.
 *  12/16/16  BH   SCGCQ01218680: Added FAULT_CRYPTO_ABORT_FAULT for secure
 *                                boot support
 *  11/07/16  BP   SCGCQ01205045: Added OperatingMode to core dump
 *  09/28/16  BP   SCGCQ01041005: Changed LogClass parameters to signed.
 *  08/29/16  BP   SCGCQ01170352: Updated Doxygen for Atlas.
 *  06/29/16  BP   SCGCQ01043991: Removed HALI_LOG_BOOT_ defines.
 *  05/18/16  SS   SCGCQ01040991: Removed component type/ID variables.
 *  04/19/16  BP   SCGCQ01051249: Cleaned up Doxygen tags.
 *  03/31/16  BP   SCGCQ01046333: Renamed SSPT define to SCSI.
 *  03/28/16  BP   SCGCQ01046330: Changed initiator's SAS addr to 32-bit ID
 *                                in CDB log.
 *  02/05/16  JTC  SCGCQ01024195: Add CPU Parity Error fault
 *  11/06/15  KAM  SCGCQ00947150: Increase coredump saved trace messages value
 *  10/23/15  KAM  SCGCQ00938813: Add PMG tracing support.
 *  08/27/15  JTC  SCGCQ00907726: RcTx and SysDMA faults for timed out interrupts
 *  08/17/15  BP   SCGCQ00903158: Updated haliHeartbeatRegister() param
 *  08/14/15  JTC  SCGCQ00902160: Change RcTx faults to PCIe faults
 *  07/22/15  JTC  SCGCQ00879345: Add ISTWI DMA fault
 *  06/22/15  MJK  SCGCQ00877440: Add FMU interrupt handling
 *  05/21/15  JTC  SCGCQ00860725: Added PCIe RcTx fatal faults
 *  05/21/15  JTC  SCGCQ00860723: Added PCIe message queue element fault
 *  05/19/15  MJK  SCGCQ00857404: Add additional FMU Doorbell fault.
 *  05/13/15  MJK  SCGCQ00859101: Add SysDma and MemoryMove fault codes.
 *  04/09/15  MJK  SCGCQ00845787: Added new FMU related fault codes.
 *  02/23/15  KAM  Initial version for Dragon seeded from Cub.
 *
 * Description
 * ------------
 *  This file contains all the function prototypes of functions that are
 *  associated with the firmware health functions (fault, heartbeat, ...).
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_HEALTH_H
#define _HALI_HEALTH_H


/** @addtogroup haliHealth Health API
 *
 *  This module defines function protoypes and type & macro
 *  definitions that are associated with the firmware health functions.
 *
 * FAULT CODES
 *
 *  Fault codes are represented in this file.  These
 *  are used when calling fwFault().  There are several important
 *  rules with fault codes:
 *  -#  All fault codes must be unique.  Each fault code should only be used
 *      once - this allows faults to be traced to a single line of code.
 *  -#  Avoid the ranges of 0x0000 - 0xBFFF and 0xFFF0-0xFFFF.  These are
 *      reserved for the core firmware (Broadcom).  OEMs should use the range
 *      of 0xC000 - 0xFFEF.
 *  -#  Make fault names descriptive (helps in debug).
 *  -#  The fault code is limited to 16 bits.
 * Fault codes start from #FAULT_RESERVED_0000
 *
 * LOG CODES
 *
 * Log codes may be reused as logs are specific to a
 * given situation.  The logs defined in this section are for the core code.
 * The range of 0x80000000 - 0xFFFFFFFE is reserved for OEM implementations. The
 * OEM reserved range may be defined in fwHealth.h. Log codes start from
 * #HALI_LOG_CODE_NONE
 * @note - For every new entry added for HALI log code, a string must be added
 * at same index in the strings array #HALI_LOG_CODE_STRINGS.
 *
 * LOG LOCALES
 *
 * The range of 0xC000 through 0xFFFE is reserved
 * for OEM log locales.  OEMs may use Broadcom defined log locales where appropriate,
 * so the reserved range is intended for log locales that are needed by an OEM
 * but are not defined in this header.  The OEM reserved range may be defined in
 * fwHealth.h.
 * Log locales start from #HALI_LOG_LOCALE_NONE
 * @note - For every new entry added for HALI log locale, a string must be added
 * at same index in the strings array #HALI_LOG_LOCALE_STRINGS.
 *
 * LOG ARGUMENTS
 *
 * The range of 0xC0 through 0xFE is reserved for
 * OEM log arguments.  OEMs may use Broadcom defined log arguments where appropriate,
 * so the reserved range is intended for log arguments that are needed by an OEM
 * but are not defined in this header.  The OEM reserved range may be defined in
 * fwHealth.h.
 *  @{ */

/*
 * hali Health Data Structures and Definitions
 */

/*
 * General firmware fault codes
 */

/** 0x0000 is a reserved fault code */
#define FAULT_RESERVED_0000                             (0x0000)

/* 0x0001 - 0x000F -> Watchdog fault codes */
/** Watchdog thread creation failed */
#define FAULT_HAL_WD_THREAD_CREATE_FAILED               (0x0001)
/** Watchdog thread stack creation failed */
#define FAULT_HAL_WD_THREAD_STACK_CREATE_FAILED         (0x0002)
/** Watchdog thread object creation failed */
#define FAULT_HAL_WD_THREAD_OBJECT_CREATE_FAILED        (0x0003)
/** Watchdog timer creation failed */
#define FAULT_HAL_WD_TIMER_CREATE_FAILED                (0x0004)
/** Watchdog timer object creation failed */
#define FAULT_HAL_WD_TIMER_OBJECT_CREATE_FAILED         (0x0005)
/** Watchdog expired */
#define FAULT_HAL_WATCHDOG_EXPIRATION                   (0x000F)

/* Initialization Fault Codes */
/** RAM test failed */
#define FAULT_HAL_RAM_TEST_FAILED                       (0x0070)
/** Loader image is invalid */
#define FAULT_HAL_LOADER_IMAGE_INVALID                  (0x0071)
/** No valid firmware image was found */
#define FAULT_HAL_NO_VALID_FIRMWARE_IMAGE               (0x0072)
/** unable to write firmware image */
#define FAULT_HAL_UNABLE_TO_WRITE_FIRMWARE_IMAGE        (0x0073)
/** Invalid SAS address */
#define FAULT_HAL_INVALID_SAS_ADDRESS                   (0x0074)

#define FATAL_VECTOR_HNDLR_UNDEF
#define FATAL_VECTOR_HNDLR_SWI
#define FATAL_VECTOR_HNDLR_PABORT
#define FATAL_VECTOR_HNDLR_DABORT
#define FATAL_VECTOR_HNDLR_RSVD
#define FATAL_VECTOR_HNDLR_IRQ

/* HAL Fault Codes */
/** Self test failed */
#define FAULT_HAL_SELFTEST_FAILED_TIMER                 (0x0100)
/** HAL stack overflow occured */
#define FAULT_HAL_STACK_OVERFLOW                        (0x0101)
/** Test fault */
#define FAULT_HAL_TEST_FAULT                            (0x0102)
/** Unexpected value */
#define FAULT_HAL_UNEXPECTED_VALUE                      (0x0103)
/** Flash initialization error */
#define FAULT_HAL_FLASH_INITIALIZATION_ERROR            (0x0104)
/** Configuration write failure */
#define FAULT_HAL_CFG_WRITE_FAILURE                     (0x0105)
/** Configuration inconsistency */
#define FAULT_HAL_CFG_INCONSISTENCY                     (0x0106)
/** Configuration region packing failure */
#define FAULT_HAL_CFG_PACK_FAILURE                      (0x0107)
/** Code was executed at an illegal place. Should only be called within start of day code */
#define FAULT_HAL_CFG_ILLEGAL_USE_CALLED_OUTSIDE_OF_SOD_CODE    (0x0108)
/** Memory free error */
#define FAULT_HAL_MEM_FREE_NOT_LAST_ALLOCATED           (0x0109)
/** Post interrupts failed */
#define FAULT_HAL_POST_INTERRUPTS_FAILED                (0x010A)
/** Invalid parameter passed to SGPIO module */
#define FAULT_HAL_SGPIO_INVALID_PARAMETER               (0x010B)
/** Invalid parameter passed to LED module */
#define FAULT_HAL_LED_INVALID_PARAMETER                 (0x010C)
/** Timer initialization failed */
#define FAULT_HAL_TIMER_INIT_FAILED                     (0x010D)
/** Timer allocation failed */
#define FAULT_HAL_TIMER_ALLOC_FAILED                    (0x010E)
/** Memory allocation failed */
#define FAULT_HAL_MEMORY_ALLOC_FAILED                   (0x010F)
/** SEEPROM read record failed */
#define FAULT_HAL_SEEPROM_READ_RECORD_FAILURE           (0x0110)
/** Firmware download failed */
#define FAULT_HAL_FIRMWARE_DOWNLOAD_FAILURE             (0x0111)
/** DFE auto tune failed */
#define FAULT_HAL_DFE_AUTO_TUNE_FAILURE                 (0x0112)
/** Dependency check failed */
#define FAULT_HAL_DEPENDENCY_CHECK_FAILURE              (0x0113)
/** Dependency initialization failed */
#define FAULT_HAL_DEP_INIT_FAILURE                      (0x0114)
/** Dependency wake-up failed */
#define FAULT_HAL_DEP_WAKEUP_FAILURE                    (0x0115)
/** Dependency wait failed */
#define FAULT_HAL_DEP_WAIT_FAILURE                      (0x0116)
/** No interrupt request handler defined */
#define FAULT_HAL_NO_IRQ_HANDLER_DEFINED                (0x0117)
/** DMA map error */
#define FAULT_HAL_DMA_MAP_ERROR                         (0x0118)
/** Unexpected interrupt in EDFB */
#define FAULT_HAL_EDFB_UNEXPECTED_INTERRUPT             (0x0119)
/** Mutex creation failed in configuration module */
#define FAULT_HAL_CFG_MUTEX_CREATE_FAILURE              (0x0120)
/** Mutex get operation failed in configuration module */
#define FAULT_HAL_CFG_MUTEX_GET_FAILURE                 (0x0121)
/** Mutex put operation failed in configuration module */
#define FAULT_HAL_CFG_MUTEX_PUT_FAILURE                 (0x0122)
/** Error in FIQ detection */
#define FAULT_HAL_FIQ_DETECTION_ERROR                   (0x0123)
/** Unexpected failure in power management code */
#define FAULT_HAL_POWER_UNEXPECTED_FAILURE              (0x0124)
/** ISTWI packet error registering the slave application */
#define FAULT_HAL_ISTWI_PKT_REG_ERROR                   (0x0125)
/** Mutex creation failed in flash module */
#define FAULT_HAL_FLASH_MUTEX_CREATE_FAILURE            (0x0126)
/** Mutex get operation failed in flash module */
#define FAULT_HAL_FLASH_MUTEX_GET_FAILURE               (0x0127)
/** Mutex put operation failed in flash module */
#define FAULT_HAL_FLASH_MUTEX_PUT_FAILURE               (0x0128)
/** Mutex Counting error in Flash module */
#define FAULT_HAL_FLASH_MUTEX_COUNTER_FAILURE           (0x0129)
/** Event creation failed in external memory module */
#define FAULT_HAL_FLASH_XMEM_EVENT_CREATE_FAILURE       (0x012A)
/** Event set operation failed in external memory module */
#define FAULT_HAL_FLASH_XMEM_EVENT_SET_FAILURE          (0x012B)
/** Event allocation failed in external memory module */
#define FAULT_HAL_FLASH_XMEM_EVENT_ALLOCATE_FAILURE     (0x012C)
/** ISTWI internal error occured */
#define FAULT_HAL_ISTWI_INTERNAL_ERROR                  (0x012D)
/** Phase locked loop not ready */
#define FAULT_HAL_PLL_NOT_READY                         (0x012E)
/** Phase locked loop transmit line not ready */
#define FAULT_HAL_PLL_TX_NOT_READY                      (0x012F)
#define FAULT_HAL_STPI_FAULT_CODE                       (0x0130)
/** Flash read error */
#define FAULT_HAL_FLASH_READ_ERROR                      (0x0131)
/** CPU parity error */
#define FAULT_HAL_CPU_PARITY_ERROR                      (0x0134)
/** OCM ECC error */
#define FAULT_HAL_OCM_ECC_ERROR                         (0x0135)
/** Task scheduler shutdown timeout */
#define FAULT_HAL_TS_SHUTDOWN_TIMEOUT                   (0x0136)

/* HAL Fault Codes for SXP port layer */
/** SXP buffer parity error */
#define FAULT_HAL_SXP_BUFFER_PARITY_ERROR               (0x0140)

/* Fault Codes during SCSI initialization */
/** SCSI initialization failed */
#define FAULT_SCSI_FATAL_INIT_FAILED                    (0x0150)

/* Hardware workaround faults */
#define FAULT_WORKAROUND_BT388_FAILED                   (0x0200)

/* Generic HAL Fault Codes */
/** Invalid NULL parameter passed */
#define FAULT_HAL_INVALID_NULL_PARAMETER                (0x1000)
/** Invalid frame type */
#define FAULT_HAL_INVALID_FRAME_TYPE                    (0x1001)
/** Invalid frame length */
#define FAULT_HAL_INVALID_FRAME_LENGTH                  (0x1002)
/** Invalid parameter passed */
#define FAULT_HAL_INVALID_PARAMETER                     (0x1003)
/** Pointer is not size aligned */
#define FAULT_HAL_POINTER_NOT_ALIGNED                   (0x1004)
/** Unexpected GPIO interrupt */
#define FAULT_HAL_UNEXPECTED_GPIO_INTERRUPT             (0x1005)
/** PHY remap error */
#define FAULT_HAL_PHY_REMAP_ERROR                       (0x1006)
/** Mutex error occured */
#define FAULT_HAL_MUTEX_ERROR                           (0x1007)
/** OS API failed */
#define FAULT_HAL_OS_API_FAILURE                        (0x1008)
/** Invalid PHY pointer */
#define FAULT_HAL_INVALID_PHY_POINTER                   (0x1009)
/** Secure boot key update failure */
#define FAULT_HAL_SECURE_BOOT_KEY_UPDATE_FAILURE        (0x100A)

/* PCIe / FMU Fault Codes */
/** Inentional Host Doorbell Fault */
#define FAULT_FMU_HOST_INTENTIONAL_FAULT                (0x2001)
/** Unable to allocate a resource frame for a doorbell */
#define FAULT_FMU_DOORBELL_RESOURCE_FRAMES              (0x2002)
/** Doorbell failure */
#define FAULT_FMU_DOORBELL_SYS_FAIL                     (0x2003)
/** Doorbell taken interrupt fired when state machine not expecting it */
#define FAULT_FMU_DOORBELL_DBTAKEN_BAD_STATE            (0x2004)
/** A failure occurred queueing a message frame */
#define FAULT_FMU_MESSAGE_ENQUEUE_FAILURE               (0x2005)
/** An unhandled FMU interrupt was signaled */
#define FAULT_FMU_UNHANDLED_INTERRUPT                   (0x2006)
/** Attempted to free an invalid message frame */
#define FAULT_FREE_INVALID_FRAME                        (0x2010)
/** Frame was attempted to be freed but was in the wrong state */
#define FAULT_INVALID_FRAME_STATE_FREE                  (0x2011)
/** An invalid frame was attempted to be freed */
#define FAULT_MID_OUT_OF_RANGE_FREE_FRAME               (0x2012)
/** A frame was passed to the resource queue, but the queue had a failure */
#define FAULT_FMU_RSRC_FREE_FAILURE                     (0x2013)
/** A SysDma operation was attempted on memory which has no physical mapping */
#define FAULT_PCIE_SYSDMA_UNMAPPED_MEMORY_ERR           (0x2014)
/** A MemoryMove operation was attempted on memory which has an invalid
 *  physical mapping */
#define FAULT_PCIE_SYSDMA_ERR_BAD_LOCAL_MAP             (0x2015)
/** A PCIe interrupt handler was called for an unexpected interrupt */
#define FAULT_PCIE_UNEXPECTED_INTERRUPT                 (0x2016)
/** A PCIe interrupt was triggered but was not handled */
#define FAULT_PCIE_UNHANDLED_INTERRUPT                  (0x2017)
/** A Descriptor was submitted to a queue which was disabled */
#define FAULT_PCIE_FMU_DESCQ_WRITE_DISABLED             (0x2018)
/** An error was encountered processing a descriptor */
#define FAULT_PCIE_FMU_DESCQ_ERROR                      (0x2019)
/** A parity error was detected by the FMU */
#define FAULT_PCIE_FMU_PARITY_ERROR                     (0x201A)
/** An error was encountered processing a reply request */
#define FAULT_PCIE_FMU_REPLY_ERROR                      (0x201B)
/** An error was encountered by the FMU */
#define FAULT_PCIE_FMU_ERROR                            (0x201C)
/** A FMU messaging queue overflowed */
#define FAULT_PCIE_FMU_MSG_Q_OVERFLOW                   (0x201D)
/** A Generic Hard/Soft FIFO Error was encountered */
#define FAULT_PCIE_FMU_GEN_HS_FIFO_ERROR                (0x201E)
/** An error occurred pulling the message frame from the host */
#define FAULT_PCIE_FMU_MSG_PULL_ERROR                   (0x201F)
/** There was no queue element to store a received PCIe message */
#define FAULT_PCIE_MSG_NO_ELEM_FOR_RX_MSG               (0x2020)
/** The RcTx or SysDMA  block generated an illegal command */
#define FAULT_PCIE_ILLEGAL_CMD                          (0x2021)
/** The RcTx or SysDMA block generated a parity error */
#define FAULT_PCIE_PARITY_ERROR                         (0x2022)
/** Timed out waiting for the RcTx interrupt  */
#define FAULT_PCIE_RCTX_INT_TIMEOUT                     (0x2023)
/** Timed out waiting for the SysDMA interrupt  */
#define FAULT_PCIE_SYSDMA_INT_TIMEOUT                   (0x2024)
/** An error was encountered when obtaining a reply frame from the
 *  reply free queue */
#define FAULT_PCIE_FMU_REPLY_FREE_QUEUE_ERROR           (0x2025)
/** Mutex Put Error */
#define FAULT_PCIE_SYSDMA_MUTEX_ERROR                   (0x2026)
/** Semaphore Put Error */
#define FAULT_PCIE_SYSDMA_SEMAPHORE_ERROR               (0x2027)
/** An invalid frame was received from OS request queue */
#define FAULT_MID_OUT_OF_RANGE_FROM_OS_QUEUE            (0x2028)


/* ADC Fault Codes */
/** ADC signalling error */
#define FAULT_ADC_SIGNALLING_ERROR                      (0x3000)

/* SES Fault Codes */
/** Invalid manufacturing data error */
#define FAULT_SES_INVALID_MFG_REGION                    (0x4001)
/** Manufacturing page read failed */
#define FAULT_SES_MFG_PAGE_READ_FAILURE                 (0x4002)
/** Persistent page write failed */
#define FAULT_SES_PERSISTENT_PAGE_WRITE_FAILURE         (0x4003)
/** Persistent page read failed */
#define FAULT_SES_PERSISTENT_PAGE_READ_FAILURE          (0x4004)
/** Timer creation failed */
#define FAULT_SES_TIMER_CREATE_FAILED                   (0x4005)

/* TCPIP Fault Codes */
/** TCP/IP driver event group creation failed */
#define FAULT_TCPIP_DRV_EVENT_GRP_CREATE_FAILURE        (0x4101)
/** TCP/IP driver event flag get operation failed */
#define FAULT_TCPIP_DRV_EVENT_FLG_GET_FAILURE           (0x4102)
/** TCP/IP driver event flag set operation failed */
#define FAULT_TCPIP_DRV_EVENT_FLG_SET_FAILURE           (0x4103)
/** TCP/IP driver receive buffer allocation failed */
#define FAULT_TCPIP_DRV_RX_BUFF_ALLOC_FAILURE           (0x4104)
/** TCP/IP invalid packet detected */
#define FAULT_TCPIP_INVALID_PACKET                      (0x4105)
/** Buffer descriptors not aligned on 32 bit boundry */
#define FAULT_TCPIP_INVALID_BMD_ALIGNMENT               (0x4106)
/** Invalid PHY API */
#define FAULT_TCPIP_INVALID_PHY_API                     (0x4107)
/** Invalid Application configuration - pointer */
#define FAULT_TCPIP_INVALID_APP_CFG_PTR                 (0x4108)
/** Invalid Application configuration - memory pool */
#define FAULT_TCPIP_INVALID_APP_CFG_MEMPOOL             (0x4109)
/** Invalid Application configuration - thread stack */
#define FAULT_TCPIP_INVALID_APP_CFG_THR_STACK           (0x410A)
/** Invalid Application configuration - ARP cache */
#define FAULT_TCPIP_INVALID_APP_CFG_ARP_CACHE           (0x410B)
/** Invalid Application configuration - BSD queue memory */
#define FAULT_TCPIP_INVALID_APP_CFG_BSDQMEM             (0x410C)
/** TCP/IP packet pool creation failed */
#define FAULT_TCPIP_PACKET_POOL_CREATE_FAILURE          (0x410D)
/** TCP/IP protocol instance creation failed */
#define FAULT_TCPIP_PROTOCOL_INSTANCE_CREATE_FAILURE    (0x410E)
/** TCP/IP gateway address set failed */
#define FAULT_TCPIP_GATEWAY_ADDR_SET_FAILURE            (0x410F)
/** TCP/IP fragmentation enable failed */
#define FAULT_TCPIP_FRAGMENT_ENABLE_FAILURE             (0x4110)
/** TCP/IP ARP enable failed */
#define FAULT_TCPIP_ARP_ENABLE_FAILURE                  (0x4111)
/** TCP/IP ping enable failed */
#define FAULT_TCPIP_PING_ENABLE_FAILURE                 (0x4112)
/** UDP enable failed */
#define FAULT_TCPIP_UDP_ENABLE_FAILURE                  (0x4113)
/** TCP enable failed */
#define FAULT_TCPIP_TCP_ENABLE_FAILURE                  (0x4114)
/** IGMP enable failed */
#define FAULT_TCPIP_IGMP_ENABLE_FAILURE                 (0x4115)
/** BSD initialization enable failed */
#define FAULT_TCPIP_BSD_INIT_FAILURE                    (0x4116)
/** TCP/IP link timer creation failed */
#define FAULT_TCPIP_LINK_TIMER_CREATE_FAILURE           (0x4117)
/** TCP/IP link timer activation failed */
#define FAULT_TCPIP_LINK_TIMER_ACTIVATE_FAILURE         (0x4118)
/** DHCP instance creation failed */
#define FAULT_TCPIP_DHCP_INSTANCE_CREATE_FAILURE        (0x4119)
/** DHCP enable failed */
#define FAULT_TCPIP_DHCP_ENABLE_FAILURE                 (0x411A)
/** DHCP address not resolved */
#define FAULT_TCPIP_DHCP_ADDR_NOT_RESOLVED              (0x411B)
/** TCP/IP application event group creation failed */
#define FAULT_TCPIP_APP_EVENT_GRP_CREATE_FAILURE        (0x411C)
/** Tcp/IP telnet mutex creation failed */
#define FAULT_TCPIP_TELNET_MUTEX_CREATE_FAILURE         (0x411D)
/** TCP/IP telnet server creation failed */
#define FAULT_TCPIP_TELNET_THREAD_FAILURE               (0x411E)
/** Telnet semaphore creation failed */
#define FAULT_TCPIP_TELNET_SEM_CREATE_FAILURE           (0x411F)
/** Telnet semaphore deletion failed */
#define FAULT_TCPIP_TELNET_SEM_DELETE_FAILURE           (0x4120)
/** TFTP socket failed */
#define FAULT_TCPIP_TFTP_SOCK_FAILURE                   (0x4121)
/** TCP/IP driver transmit buffer allocation failed */
#define FAULT_TCPIP_DRV_TX_BUFF_ALLOC_FAILURE           (0x4122)
/** Invalid manufacturing configuration page pointer */
#define FAULT_TCPIP_INVALID_MFG_CFG_PTR                 (0x4123)
/** Invalid application configuration TFTP pool */
#define FAULT_TCPIP_INVALID_APP_CFG_TFTP_POOL           (0x4124)
/** Partial/chained packet for transmission */
#define FAULT_TCPIP_CHAINED_PACKET                      (0x4125)
/** TFTP termination failed */
#define FAULT_TCPIP_TFTP_TERMINATE_FAILURE              (0x4126)
/** AUTOIP Instance creation failed */
#define FAULT_TCPIP_AUTOIP_CREATE_FAILURE               (0x4127)
/** AUTOIP Protocol Start failed */
#define FAULT_TCPIP_AUTOIP_START_FAILURE                (0x4128)
/** IP Address Change Callback Registration Failed */
#define FAULT_TCPIP_IP_ADDR_CHNG_CB_REG_FAILURE         (0x4129)

/* InBand Uart Fault Codes */
/** Inband UART event get failed */
#define FAULT_INBAND_UART_EVENT_GET_ERROR               (0x4400)

/** CLI user invoked fault */
#define FAULT_CLI_USER_INVOKED                          (0x55AA)

/* TRNG Fault Codes */
/** Invalid interrupt in true random generator module */
#define FAULT_TRNG_INVALID_INT                          (0x6401)
/** Mutex allocation failed in true random generator module */
#define FAULT_TRNG_MUTEX_ALLOCATION_FAILED              (0x6402)
/** Mutex creation failed in true random generator module */
#define FAULT_TRNG_MUTEX_CREATION_FAILED                (0x6403)

/**
 *
 * Security Fault Codes starts from 0x7000 and below is the
 * range defined for each FW layer:
 *
 *    ----------------------------------
 *   | Fault Codes Range |   FW Layer   |
 *   | ---------------------------------|
 *   | 0x7000 - 0x70FF   |   Main FW    |
 *   | 0x7100 - 0x71FF   |   FMC        |
 *   | 0x7200 - 0x72FF   |   FW loader  |
 *   | 0x7300 - 0x73FF   |   SMM        |
 *    ----------------------------------
 *
 * Any new Security fault code in this file must follow the
 * range of Main FW. i.e. 0x7000 - 0x70FF
 *
 */

/** Invalid Security Version Number detected at FW */
#define FAULT_SEC_VER_NUM_INVALID                       (0x7000)
/** Security version number programming failure */
#define FAULT_SEC_VER_PROGRAMMING_FAILED                (0x7001)

/* SMM fault codes */
/** SMM core hit an exception */
#define FAULT_SMM_CORE_EXCEPTION                        (0x7300)
/** SMM IPC handlers hit an exception */
#define FAULT_SMM_IPC_EXCEPTION                         (0x7301)

/* Generic fault codes */
/** A bug was encountered */
#define FAULT_CODE_BUG                                  (0x8000)
/** A bug was encountered in DFE tuning */
#define FAULT_DFE_TUNING_CODE_BUG                       (0x8100)
/** C runtime routine fault */
#define FAULT_C_RUNTIME_ROUTINE_FAULT                   (0x9000)
/** Crytpo Library use of "abort" */
#define FAULT_CRYPTO_ABORT_FAULT                        (0x9800)
/** Improper usage of API */
#define FAULT_IMPROPER_API_CALL_SEQUENCE                (0x9801)

/** MCTP fault codes */
#define FAULT_MCTP_INIT_FAILED                          (0xA000)
#define FAULT_MCTP_ISTWI_REG_ERROR                      (0xA001)
#define FAULT_MCTP_ISTWI_UNREG_ERROR                    (0xA002)
#define FAULT_MCTP_THREAD_CREATE_FAULT_CODE             (0xA003)
#define FAULT_MCTP_ISTWI_OPEN_ACCEPT_FAILURE            (0xA004)
#define FAULT_MCTP_ISTWI_INIT_FAILED                    (0xA005)
#define FAULT_MCTP_UNSUPPORTED_BINDING_TYPE             (0xA006)
#define FAULT_MCTP_MSG_QRCV_FAILURE                     (0xA007)
#define FAULT_MCTP_UNSUPPORTED_THREAD_TYPE              (0xA008)
#define FAULT_MCTP_MUTEX_GET_FAILURE                    (0xA009)
#define FAULT_MCTP_MUTEX_PUT_FAILURE                    (0xA00A)
#define FAULT_MCTP_NOT_THREAD_CONTEXT                   (0xA00B)
#define FAULT_MCTP_NULL_BUFFER_ADDR                     (0xA00C)
#define FAULT_MCTP_MSG_QTX_FAILURE                      (0xA00D)
#define FAULT_MCTP_MSG_BUF_GET_FAIL                     (0xA00E)
#define FAULT_MCTP_TASK_SCH_QFULL                       (0xA00F)
#define FAULT_MCTP_TASK_SCH_ADD_FAIL                    (0xA010)
#define FAULT_MCTP_TASK_SCH_EXEC_FAIL                   (0xA011)

/** PLDM fault codes */
#define FAULT_PLDM_INIT_FAILED                          (0xB000)
#define FAULT_PLDM_THREAD_CREATE_FAULT_CODE             (0xB001)
#define FAULT_PLDM_MUTEX_GET_FAILURE                    (0xB009)
#define FAULT_PLDM_MUTEX_PUT_FAILURE                    (0xB00A)
#define FAULT_PLDM_NOT_THREAD_CONTEXT                   (0xB00B)
#define FAULT_PLDM_MSG_QTX_FAILURE                      (0xB00D)

/** Configuration fault codes */
#define FAULT_CFG_UBM_BKPLANE_INVALID_GPIO_PIN          (0xBE00)
#define FAULT_CFG_UBM_BKPLANE_NO_PRSNT_SIGNAL           (0xBE01)

/** PMG fault codes */
#define FAULT_PMG_STN_TBL_MUTEX_GET_FAILURE             (0xBF00)
#define FAULT_PMG_STN_TBL_MUTEX_PUT_FAILURE             (0xBF01)
#define FAULT_PMG_PHYS_DEV_LIST_MUTEX_GET_FAILURE       (0xBF02)
#define FAULT_PMG_PHYS_DEV_LIST_MUTEX_PUT_FAILURE       (0xBF03)
#define FAULT_PMG_SYNTH_TREE_MUTEX_GET_FAILURE          (0xBF04)
#define FAULT_PMG_SYNTH_TREE_MUTEX_PUT_FAILURE          (0xBF05)
#define FAULT_PMG_MPT_BUS_CHANGE_NOTIFY_TASK_ERR        (0xBF06)
#define FAULT_PMG_LINK_RESET_TASK_MUTEX_GET_FAILURE     (0xBF07)
#define FAULT_PMG_LINK_RESET_TASK_MUTEX_PUT_FAILURE     (0xBF08)
#define FAULT_PMG_DS_LNK_MGMT_CTX_MUTEX_GET_FAILURE     (0xBF09)
#define FAULT_PMG_DS_LNK_MGMT_CTX_MUTEX_PUT_FAILURE     (0xBF0A)
#define FAULT_PMG_TLP_RESP_FIFO_MUTEX_GET_FAILURE       (0xBF0B)
#define FAULT_PMG_TLP_RESP_FIFO_MUTEX_PUT_FAILURE       (0xBF0C)
#define FAULT_PMG_SYNTH_TREE_HIERARCHY_CHECKING_ERR     (0xBF0D)



/* ******* Reserved for OEM Fault codes ******* */
/** Starting OEM fault code. OEM's can add their fault codes beyond this code */
#define FAULT_OEM_FAULT_MINIMUM                         (0xC000)

/* USE THIS RANGE FOR OEM FAULT CODES */
/** Maximum OEM fault code. OEM's can add their fault codes before this code */
#define FAULT_OEM_FAULT_MAXIMUM                         (0xFFEF)

/** Maximum fault code value */
#define FAULT_CODE_MAX_FAULT_CODE_VALUE                 (0xFFFF)

/** Watchdog timer stack size */
#define WD_THREAD_LOW_STACK_SIZE        (1024)

/** This is a 10 ms sleep interval for the WD thread */
#define WD_THREAD_SLEEP_INTERVAL        (10000 / haliOsGetMicrosecPerTick())
/**
 * The watchdog timeout max value is 0xFFFFFF (16777215) since it is a 24-bit
 * value. The max timeout is 16 seconds if the hardware is in microsecond
 * mode or 16000 seconds in millisecond mode. The APIs configure the correct
 * mode based upon the time that is requested.
 */
#define WD_THREAD_DEFAULT_TIMEOUT       (0xffffff)


/** This is a multiplier used by haliDelayUsec(), based on processor speed */
#if FPGA || COSIM
    /** Emulation runs much slower than the real chip, so only one pass is done */
    #define HALI_DELAY_MULT         (1)
#else
    #define HALI_DELAY_MULT         (100)
#endif


/* Coredump defines and structures */

/** The image signature for a coredump */
#define HALI_COREDUMP_IMAGE_SIGNATURE     (0xDECEA5ED)

/** The current version of the format of a coredump image */
#define HALI_COREDUMP_IMAGE_VERSION       (0x0001)

/** Coredump image header definition */
typedef struct _HALI_COREDUMP_IMAGE_HEADER
{
    U32 Signature;        /**< The image signature */
    U16 HeaderVersion;    /**< The format version of the image header */
    U16 HeaderSize;       /**< The size of the image header in dwords */
    /** flag union for bit and byte access */
    union _HALI_COREDUMP_IMAGE_FLAGS_U
    {
        /** Structure for bitwise access */
        struct __HALI_COREDUMP_IMAGE_FLAGS_BITS
        {
            U8 WriteStarted    :1; /**< When ZERO indicates coredump writing started */
            U8 WriteFinished   :1; /**< When ZERO indicates coredump writing finished */
            U8 Reserved        :6; /**< Reserved */
        } Bits; /**< Bit access */
        U8 Byte; /**< Byte access */
    } Flags;
    U8  Reserved1;
    U16 Source;            /**< The Source entity requesting the coredump */
    U32 SystemClockHigh;   /**< The high 32-bits of a system clock value */
    U32 SystemClockLow;    /**< The low 32-bits of a system clock value */
    U32 ImageLength;       /**< The length of the image in dwords including header */
    U32 Reserved2[2];
} HALI_COREDUMP_IMAGE_HEADER, *PTR_HALI_COREDUMP_IMAGE_HEADER;

/** A coredump section header */
typedef struct _HALI_COREDUMP_SECTION_HEADER
{
    U16 SectionType;      /**< The type of the section contents (fw data, exec context, etc)*/
    U16 Version;          /**< The format version of the section */
    U8  Flags;            /**< Flags for the section */
    U8  Checksum;         /**< A byte checksum for the section including the header */
    U16 Reserved1;
    U16 SectionLength;    /**< The length of the section in dwords */
    U16 Reserved2;
    U32 Reserved3;
} HALI_COREDUMP_SECTION_HEADER, *PTR_HALI_COREDUMP_SECTION_HEADER;

/** Coredump definitions for firmware regions */
#define HALI_COREDUMP_ACTIVE_FWREGION_BOOT    (0)
#define HALI_COREDUMP_ACTIVE_FWREGION_COPY1   (2)
#define HALI_COREDUMP_ACTIVE_FWREGION_COPY2   (3)
#define HALI_COREDUMP_ACTIVE_FWREGION_UNKNOWN (0xDD)
#define HALI_COREDUMP_ACTIVE_FWREGION_RAM     (0xFF)

/** Empty checksum value. Set to all 1's to match "empty" flash location. */
#define HALI_COREDUMP_CHECKSUM_EMPTY_VAL      (0xFF)

/** The current section format version.
 * Currently all section types have the same version so
 * that can all share this version value.
 */
#define HALI_COREDUMP_SECTION_VERSION   (0x0001)

/** The definition of a firmware revision section of a coredump image */
typedef struct _HALI_COREDUMP_SECTION_FWREV
{
    U8         ActiveFwRegion;     /**< The region of the currently executing firmware */
    U8         OperatingMode;      /**< Indicates Smart Switch or Base Mode */
    U8         HwBondOption;       /**< Indicates the bond option */
    U8         SecureMode;         /**< Indicates the security mode */
    U16        ChipDevID;          /**< Chip device ID (eg C030h/C034h) */
    U8         ChipRevLevel;       /**< The revision level of the chip */
    U8         Reserved1;          /**< Reserved for future use */
    FW_VERSION FWVersion;          /**< The revision of the firmware */
    FW_VERSION HalLibVersion;      /**< The revision of the HAL library */
    FW_VERSION SesLibVersion;      /**< The revision of the SES library */
    FW_VERSION SpiLibVersion;      /**< The revision of the SPI library */
    HALI_UNIQUE_SILICON_ID UniqueSiliconID; /**< 72-bit unique silicon ID */
    U8         Reserved2[3];       /**< Reserved for future use */
} HALI_COREDUMP_SECTION_FWREV, *PTR_HALI_COREDUMP_SECTION_FWREV;

/** The definition of a hardware register section of a coredump image */
typedef struct _HALI_COREDUMP_SECTION_HW_REGS
{
    PU32    Addr;
    U32     Val;
} HALI_COREDUMP_SECTION_HW_REGS, *PTR_HALI_COREDUMP_SECTION_HW_REGS;

/** The definition of a hardware register section header of a coredump image */
typedef struct _HALI_COREDUMP_SECTION_HW_REGS_HEADER
{
    U16     RegCount;
    U16     Reserved2;
} HALI_COREDUMP_SECTION_HW_REGS_HEADER, *PTR_HALI_COREDUMP_SECTION_HW_REGS_HEADER;

/** The number of characters for storing the thread name.  This value
 *  must be divisible by 4 so dword alignment is maintained.
 */
#define HALI_COREDUMP_THREAD_NAME_LENGTH  (32)

/** The definition of a thread information section of a coredump image */
typedef struct _HALI_COREDUMP_THREAD
{
    U32 ID;                   /**< The ID (handle) of the thread */
    U32 State;                /**< The execution state of the thread */
    U32 NumTimesRan;          /**< The number of times the thread has run */
    U32 Priority;             /**< The thread priority */
    U32 PreemptionThreshold;  /**< The preemption threshold of the thread */
    U32 TimeSlice;            /**< The time slice of the thread */
    U32 NextID;               /**< The next thread handle in the thread list */
    U32 NextSuspendedID;      /**< The handle of the next suspended thread */
    U32 StackSize;            /**< The stack size of the thread */
    U32 MaxStackUsage;        /**< The max amount of stack used */
    char Name[HALI_COREDUMP_THREAD_NAME_LENGTH];
} HALI_COREDUMP_THREAD, *PTR_HALI_COREDUMP_THREAD;

/** The number of characters for storing the memory pool name.  This
 *  value must be divisible by 4 so dword alignment is maintained.
 */
#define HALI_COREDUMP_MEMPOOL_NAME_LENGTH  (32)

/** A definition for the common portion of a memory pool entry in the
 * memory pool section of the coredump image
 */
typedef struct _HALI_COREDUMP_MEMPOOL_COMMON
{
    U8  MemoryType;    /**< The type of memory pool (byte, netx packet, etc) */
    U8  Reserved1;
    U16 Reserved2;
    U32 ID;            /**< The ID (handle) of the memory pool */
} HALI_COREDUMP_MEMPOOL_COMMON, *PTR_HALI_COREDUMP_MEMPOOL_COMMON;

/** Structure for byte memory pools within a coredump image
 *  NOTE:  This structure must be the same size as the NETX pool
 *  structure below
 */
typedef struct _HALI_COREDUMP_BYTEPOOL
{
    HALI_COREDUMP_MEMPOOL_COMMON Common;  /**< The common portion of the memory pool */
    U32 BytesAvailable;                   /**< The number of bytes available in the pool */
    U32 NumFragments;                     /**< The number of fragments in the pool */
    char Name[HALI_COREDUMP_MEMPOOL_NAME_LENGTH];  /**< The name of the pool */
} HALI_COREDUMP_BYTEPOOL, *PTR_HALI_COREDUMP_BYTEPOOL;

/** Structure for netx memory pools within a coredump image
 *  NOTE:  This structure must be the same size as the byte pool
 *  structure above
 */
typedef struct _HALI_COREDUMP_NETXPOOL
{
    HALI_COREDUMP_MEMPOOL_COMMON Common;  /**< The common portion of the memory pool */
    U32 TotalPackets;                     /**< The total number of packets in the pool */
    U32 FreePackets;                      /**< The number of free packets in the pool */
    char Name[HALI_COREDUMP_MEMPOOL_NAME_LENGTH];  /**< The name of the pool */
} HALI_COREDUMP_NETXPOOL, *PTR_HALI_COREDUMP_NETXPOOL;

/** The number of bytes of thread stack to save.  This
 *  must be divisible by 4 to maintain dword alignment.
 */
#define HALI_COREDUMP_EXEC_CONTEXT_STACK_SIZE  (1024)

/** The definition of an execution context section of a coredump image */
typedef struct _HALI_COREDUMP_SECTION_EXEC_CONTEXT
{
    /** Union for bit and byte access */
    union _HALI_COREDUMP_EXEC_CONTEXT_FLAGS_U
    {
        /** Structure for bitwise access */
        struct __HALI_COREDUMP_EXEC_CONTEXT_FLAGS_BITS
        {
            U8 Valid           :1; /**< The execution context data is valid */
            U8 Reserved        :7; /**< Reserved */
        } Bits; /**< Bit access */
        U8 Byte; /**< Byte access */
    } Flags;
    U8  Reserved1;
    U16 Reserved2;
    REGFILE Registers;   /**< Processor registers */
    U8 StackData[HALI_COREDUMP_EXEC_CONTEXT_STACK_SIZE];  /**< Captured stack data */
} HALI_COREDUMP_SECTION_EXEC_CONTEXT, *PTR_HALI_COREDUMP_SECTION_EXEC_CONTEXT;

/** The definition of a thread stack section of a coredump image */
typedef struct __HALI_COREDUMP_SECTION_THREAD_STACK_HDR
{
    U32 Id;                   /**< The ID (handle) of the thread */
    U32 StackStart;           /**< The start address of thread stack */
    U32 StackSize;            /**< The size of the thread stack */
    U32 StackPtr;             /**< The current stack pointer */
    U32 MaxStackUsage;        /**< The most amount of thread stack used */
    char Name[HALI_COREDUMP_THREAD_NAME_LENGTH];
} HALI_COREDUMP_SECTION_THREAD_STACK_HDR, *PTR_HALI_COREDUMP_SECTION_THREAD_STACK_HDR;

/** The definition of active bitmasks in error counters section of a coredump image */
typedef struct _HALI_COREDUMP_SECTION_ERR_COUNTERS_HDR
{
    U8  ActivePortMask[HALI_PORT_MASK_SIZE_BYTES];  /**< Active Port Mask */
    U16 ActiveStnMask;                              /**< Active Station Mask */
} HALI_COREDUMP_SECTION_ERR_COUNTERS_HDR, *PTR_HALI_COREDUMP_SECTION_ERR_COUNTERS_HDR;

/** The definition of port error counters section of a coredump image */
typedef struct _HALI_COREDUMP_SECTION_ERR_COUNTERS_PORT
{
    U32 BadTLP;                     /**< Bad TLP Error Counter */
    U32 BadDLLP;                    /**< Bad DLLP Error Counter */
    U8  RxErr;                      /**< Port Receiver Error Counter */
    U8  RecDiagLow;                 /**< Lower Byte of Recovery Diag Error Counter */
    U8  RecDiagHigh;                /**< Upper Byte of Recovery Diag Error Counter */
    U8  Reserved;                   /**< Pad for alignment */
} HALI_COREDUMP_SECTION_ERR_COUNTERS_PORT, *PTR_HALI_COREDUMP_SECTION_ERR_COUNTERS_PORT;

/** The definition of serdes error counters section of a coredump image */
typedef struct _HALI_COREDUMP_SECTION_ERR_COUNTERS_SERDES
{
    U8  AssignedPort[HALI_PCIE_MAX_PORT_COUNT];          /**< Mapped Port */
    U8  Err[HALI_PCIE_MAX_PORT_COUNT];                   /**< Serdes Error Counter */
} HALI_COREDUMP_SECTION_ERR_COUNTERS_SERDES, *PTR_HALI_COREDUMP_SECTION_ERR_COUNTERS_SERDES;

/** The definition of RAM error counters section of a coredump image */
typedef struct _HALI_COREDUMP_SECTION_ERR_COUNTERS_RAM
{
    U16  TecPldRam0Inst0;            /**< TEC PayLoad RAM0 Instance0 Err Cntr */
    U16  TecPldRam1Inst0;            /**< TEC PayLoad RAM1 Instance0 Err Cntr */
    U16  TecHdrRam0Inst0;            /**< TEC Header RAM0 Instance0 Err Cntr */
    U16  TecHdrRam1Inst0;            /**< TEC Header RAM1 Instance0 Err Cntr */
    U16  TecPll;                     /**< TEC PLL RAM Err Cntr */
    U16  DqdRam;                     /**< MISC DQD RAM Err Cntr */
    U16  DqllRam;                    /**< MISC DQLL RAM Err Cntr */
    U16  SqllRam;                    /**< MISC SQLL RAM Err Cntr */
    U16  RetryBufRam;                /**< MISC Retry buffer RAM Err Cntr */
    U16  RdrDmaRam0;                 /**< RDR MISC DMA RAM0 Err Cntr */
    U16  RdrDmaRam1;                 /**< RDR MISC DMA RAM1 Err Cntr */
    U16  RdrAlut;                    /**< RDR MISC ALUT RAM Err Cntr */
    U16  TecGblL2LCL;                /**< RDR MISC TEC GlobalToLocal RAM Err Cntr */
    U16  Reserved[3];                /**< Pad for DW alignment */
} HALI_COREDUMP_SECTION_ERR_COUNTERS_RAM, *PTR_HALI_COREDUMP_SECTION_ERR_COUNTERS_RAM;

/** The definition of GDMA RAM error counters section of a coredump image */
typedef struct _HALI_COREDUMP_SECTION_ERR_COUNTERS_RAM_GDMA
{
    U16  ActiveWorkReqSB;            /**< GDMA Active Work Req Scoreboard Error Counter */
    U16  LocalReadSB;                /**< GDMA Local Read Scoreboard Error Counter */
    U16  RemoteReadSB;               /**< GDMA Remote Read Scoreboard Error Counter */
    U16  TxCQInterruptMod;           /**< GDMA TxCQ Interrupt Moderation Error Counter */
    U16  TxCQBar;                    /**< GDMA TxCQ BAR Ram error counter */
    U16  TxQBar;                     /**< GDMA TxQ BAR Ram error counter */
    U16  TxQHeadPtr;                 /**< GDMA TxQ Head Pointer Ram error counter */
    U16  TxQTailPtr;                 /**< GDMA TxQ Tail Pointer Ram error counter */
    U16  TxQWorkOustanding;          /**< GDMA TxQ Work Outstanding Ram error counter */
    U16  Reserved[3];                /**< Pad for DW alignment */
} HALI_COREDUMP_SECTION_ERR_COUNTERS_RAM_GDMA, *PTR_HALI_COREDUMP_SECTION_ERR_COUNTERS_RAM_GDMA;

/** The definition of non station RAM error counters section of a coredump image */
typedef struct _HALI_COREDUMP_SECTION_ERR_COUNTERS_RAM_NON_STN
{
    U8  RamErrRegFile;      /**< REG FILE RAM Err Counter */
    U8  RamErrEthRx;        /**< Ethernet Rx RAM Err Counter */
    U8  RamErrEthTx;        /**< Ethernet Tx RAM Err Counter */
    U8  Reserved[1];        /**< Pad for DW alignment */
} HALI_COREDUMP_SECTION_ERR_COUNTERS_RAM_NON_STN,
  *PTR_HALI_COREDUMP_SECTION_ERR_COUNTERS_RAM_NON_STN;

/** The definition of ISR profile data section of a coredump image.
 *
 *  NOTE: This structure is a subset of IRQ_PERFORMANCE_TRACKING_VAR.
 *  For complete information, IrqName is derived from other structure.
 */
typedef struct _HALI_COREDUMP_SECTION_IRQ_PROFILE_DATA
{
    UL64    Count;       /**< The number of times a given ISR has executed */
    UL64    TotalTime;   /**< The total time in usecs a given ISR has executed across all invocations */
    U16     MinTime;     /**< The least amount of time in usecs a given ISR has executed */
    U16     MaxTime;     /**< The most amount of time in usecs a given ISR has executed */
} HALI_COREDUMP_SECTION_IRQ_PROFILE_DATA,
  *PTR_HALI_COREDUMP_SECTION_IRQ_PROFILE_DATA;

/*
 * The definition of an pcie port prop in coredump image
 * NOTE: Some fied with "Reserved CompilerPad" is due to PMG structure is not defined with padding in mind.
 * Test is done to verify that size of PMG_SW_PORT_PROP is same size as HALI_COREDUMP_SECTION_PCIE_SW_PORT_PROP
 * and offset of HALI_COREDUMP_SW_PORT_PROP.u.xxx is same offset as PMG_SW_PORT_PROP.u.xxx.
 * This also include offset of u.Host.DsPortMask. It is essential that these offset is not changed within the structure to
 * make current coredump compatible to older project (4.11 as this is earliest synthetic mode Firmware release).
 * Deverloper can use reserved field to display additional data from PMG strucure if needed by directly assigning PMG structure field
 * to HALI_COREDUMP_SECTION_PCIE_SW_PORT_PROP field (Similar to what is done in halCoreDumpBuildPciePortProp).
 */
typedef struct _HALI_COREDUMP_SECTION_DS_PORT_PROP
{
    U8  GblBusSec;                         /**< Global DS secondary bus */
    U8  GblBusSub;                         /**< Global DS subordinate bus */
    U8  HostPortNum;                       /**< Host port number assigned to, if any */
    U8  HostPortDomain;                    /**< Host port domain number assigned to, if any */
    U8  ResvResourceGroup;                 /**< Group number of reserved resources */
    U8  Reserved0[3];                      /**< Reserved (also for alignment) */
    U16 ChassisPhysSlotNum;                /**< Physical slot number assigned, if any */
    U16 DevCount;                          /**< Number of downstream devices present */
} HALI_COREDUMP_SECTION_DS_PORT_PROP, *PTR_HALI_COREDUMP_SECTION_DS_PORT_PROP;

/* size of 4.11 PMG_HOST_PORT_PROP is 64 (decimal), HALI Coredump Host Port Prop include compiler padding bytes */
typedef struct _HALI_COREDUMP_SECTION_HOST_PORT_PROP
{
    U16  Flags;                            /**< Host-specific flags (eg MPT or TWC assigned), offset 0*/
    U16  SynthSerialNum;                   /**< OEM-supplied portion of synthetic PCIe serial num, offset 2 */
    U8   GblPciBus;                        /**< Assigned reserved global bus, offset 4 */
    U8   VSlotCount;                       /**< Number of Virtual slots assigned, offset 5 */
    U8   DsResGrp;                         /**< Resource reservation group for synthetic DS ports, offset 6 */
    U8   MptEpMask;                        /**< Bitmask of MPT VFs assigned to host, offset 7 */
    U8   GdmaEpMask;                       /**< Bitmask of gDMA VFs assigned to host, offset 8 */
    U8   Reserved0[3];                     /**< Reserved (future use/alignment), offset 9 */
    U32  ReservedCompilerPad;              /**< Reserved as compiler will pad U32 here, offset 12 */
    UL64 TwcBarSize;                       /**< If synthetic TWC enabled, size of its 64-bit BAR 2/3, offset 16 */
    U32  TwcPeerGID;                       /**< TWC Peer GID used to pair, offset 24 */
    U32  DsPortMask[5];                    /**< DSP bit mask, offset 28 */
    GEN_LIST  Rserved;                     /**< Reserved, not used, can be repurposed, keep this to be compatible to 4.11 for size, offset 48*/
    void *PtrReserved;                     /**< Reserved, not used, can be repurposed, keep this to be compatible to 4.11 for size, offset 56 */
    U32  ReservedCompilerPad2;             /**< Reserved as compiler will pad U32 here, offset 60*/
} HALI_COREDUMP_SECTION_HOST_PORT_PROP, *PTR_HALI_COREDUMP_SECTION_HOST_PORT_PROP;

typedef struct _HALI_COREDUMP_SECTION_FAB_PORT_PROP
{
    U8  Valid      :1;                     /**< Flag whether the connection is validated through HW exchange */
    U8  PcieMgrRdy :1;                     /**< Flag whether FW is ready with all the remote DS information, flag is set toward end of pmgInit */
    U8  Reserved   :6;
    U8  PeerPort;                          /**< Peer switch connected port number */
    U8  Number;                            /**< Switch Number */
    U8  Domain;                            /**< Switch Domain */
    U32 DomainMask[8];
} HALI_COREDUMP_SECTION_FAB_PORT_PROP;

/* size of 4.11 PMG_SW_PORT_PROP is 96 (decimal), HALI Coredump PCIE SW PORT PROP include compiler padding bytes */
typedef struct _HALI_COREDUMP_SECTION_PCIE_SW_PORT_PROP
{
    U8  Num;                               /**< Port number in switch */
    U8  Stn;                               /**< Station port is in */
    U8  StnPort;                           /**< Port number in station */
    U8  Type;                              /**< Port type */
    U8  ClockMode;                         /**< Port clock mode (Common/SRIS/SSC) */
    U8  ReservedCompilerPad[3];            /**< Reserved as compiler pad 3 bytes here */
    U32 Flags;                             /**< Flags */
    U32 GID;                               /**< Unique Global ID of port */

    // Maps to PMG_SW_PORT_PROP's Pcie field
    U8  PortType;                          /**< PCIe defined port type (PCIE_PORT_TYPE enum) */
    U8  PortNumber;                        /**< Internal port number */
    U8  LinkWidth;                         /**< Negotiated link width */
    U8  MaxLinkWidth;                      /**< Max link width device is capable of */
    U8  LinkSpeed;                         /**< Negotiated link speed */
    U8  MaxLinkSpeed;                      /**< Max link speed device is capable of */
    U16 MaxReadReqSize;                    /**< Max read request size allowed */
    U16 MaxPayloadSize;                    /**< Max payload size setting */
    U16 MaxPayloadSupported;               /**< Max payload size supported by device */

    union
    {
        HALI_COREDUMP_SECTION_DS_PORT_PROP   Ds;   /**< Downstream port-specific */
        HALI_COREDUMP_SECTION_HOST_PORT_PROP Host; /**< Host-port specific */
        HALI_COREDUMP_SECTION_FAB_PORT_PROP  Fab;  /**< Fabric port-specific */
    } u;
} HALI_COREDUMP_SECTION_PCIE_SW_PORT_PROP, *PTR_HALI_COREDUMP_SECTION_PCIE_SW_PORT_PROP;

/*
 * The definition of an pcie debug register details of a coredump image
 */
typedef struct _HALI_COREDUMP_SECTION_PCIE_PORT_DEBUG_REG_DETAILS
{
    U8             Num;                    /**< Port number in switch */
    U8             Type;                   /**< Port type */
    U8             Res[2];                 /**< Reserved */
    U32            DeviceCap;              /**< Device Capability Register */
    U32            DeviceCtrlStat;         /**< Device Control and Status Register */
    U32            LinkCap;                /**< Link Capability Register */
    U32            LinkCtrlStat;           /**< Link Status and Control Register */
    U32            LinkCap2;               /**< Link Capability 2 Register */
    U32            LinkCtrlStat2;          /**< Link Status and Control 2 Register */
    U16            ExtCapaLaneErrorStat;   /**< Secondary PCIe Extended Capability Lane Error Status */
    U8             FramingErrorStat;       /**< Framing Error Status Register */
    U8             Res1;                   /**< Reserved for future use */
    U32            SlotCap;                /**< Slot Capability Register */
    U32            SlotCtrlStat;           /**< Slot Status and Control Register */
    U32            Pad[5];                 /**< Reserved for future use */
} HALI_COREDUMP_SECTION_PCIE_PORT_DEBUG_REG_DETAILS, *PTR_HALI_COREDUMP_SECTION_PCIE_PORT_DEBUG_REG_DETAILS;


/*
 * MPT debug register details of a coredump image
 */
typedef struct _HALI_COREDUMP_MPT_DEBUG_REG_DETAILS
{
    U32    SysDoorbell;                                       /* 0x0000 */
    U32    HostDiagnostic;                                    /* 0x0008 */
    U32    HostIntStatus;                                     /* 0x0030 */
    U32    HostIntMask;                                       /* 0x0034 */
    U32    ReplyFreeHostIndexMpi;                             /* 0x0048 */
    U32    ReplyPostHostIndexMpi;                             /* 0x004c */
    U32    ReplyPostFifoConsumerIndexRegisterMpi;             /* 0x006c */
    U32    DoorbellStatusRegister;                            /* 0x0110 */
    U32    DoorbellTaken;                                     /* 0x0118 */
    U32    consIndex;                                         /* Consumer Index */
    U32    prodIndex;                                         /* Producer Index */
} HALI_COREDUMP_MPT_DEBUG_REG_DETAILS, *PTR_HALI_COREDUMP_MPT_DEBUG_REG_DETAILS;

/* Size of single entry in TLP redirection FIFO (8DW/32B) */
#define HALI_COREDUMP_TLP_FIFO_ENTRY_SIZE_IN_DWORDS                         (8)
#define HALI_COREDUMP_TLP_FIFO_ENTRY_SIZE_IN_BYTES                          (HALI_COREDUMP_TLP_FIFO_ENTRY_SIZE_IN_DWORDS * sizeof(U32))

/*
 * TLP FIFO details
 */
typedef struct _HALI_COREDUMP_TLP_FIFO_DETAILS
{
    U32            TlpBuffSize;                      /* TLP redirection buffer size */
    U32            TlpEntryHead;                     /* TLP FIFO head */
    U32            TlpEntryTail;                     /* TLP FIFO tail */
    U32            MaxTlpFifoEntryCount;             /* Maximum number of TLP entries possible in TLP FIFO*/
    U32            Reserved[2];                      /* Reserved for future use */
    UL64           TlpCount;                         /* Total redirected TLPs through switch */
} HALI_COREDUMP_TLP_FIFO_DETAILS, *PTR_HALI_COREDUMP_TLP_FIFO_DETAILS;


/** The max number of connectors in a backplane, it is used to store
 *  connector related info.  This value  must be divisible by 4 so dword
 *  alignment is maintained.
 */
#define HALI_COREDUMP_BACKPLANE_NUM_CONNECTORS_MAX  (24)

/** The number of characters for storing the connector name.  This value
 *  must be divisible by 4 so dword alignment is maintained.
 */
#define HALI_COREDUMP_BACKPLANE_CONNECTOR_NAME_LENGTH  (8)

/** Callback function to backplane function to build backplane info for core dump
 */
typedef U32 (*PTR_HALI_BACKPLANE_INFO_BUILD_COREDUMP)(U32 ImageOffset);
void haliCoreDumpBuildBplaneInfoCallback( PTR_HALI_BACKPLANE_INFO_BUILD_COREDUMP PtrBplaneInfoBuildCoreDump );

/*
 * The definition of backplane info of a coredump image.  In future,
 * other information such as DFC (devices within connectors) can be
 * added to coredump.
 */
typedef struct __HALI_COREDUMP_BACKPLANE_STATUS
{
    U8  OverallStatus;           /**< Overall backplane status */
    U8  ConnectorCount;          /**< Connector count */
    U8  Reserved[2];             /**< Alignment byte for dword alignment */
} HALI_COREDUMP_SECTION_BACKPLANE_STATUS, *PTR_HALI_COREDUMP_SECTION_BACKPLANE_STATUS;

typedef struct __HALI_COREDUMP_BACKPLANE_CONNECTORS
{
    U8   BplaneType;             /**< Backplane type */
    U8   CommunicationMode;      /**< Communication mode */
    U8   InterruptMode;          /**< Interrupt mode */
    U8   State;                  /**< State */
    U8   Flags;                  /**< Flags */
    U8   StartLane;              /**< Start lane */
    U8   ConnectorWidth;         /**< Width */
    U8   PerstGpioPin;           /**< PERST GPIO Pin */
    U8   Name[HALI_COREDUMP_BACKPLANE_CONNECTOR_NAME_LENGTH];  /** Connector name */
} HALI_COREDUMP_BACKPLANE_CONNECTORS, *PTR_HALI_COREDUMP_BACKPLANE_CONNECTORS;

typedef struct _HALI_COREDUMP_SECTION_BACKPLANE_INFO
{
    /** Backplane status */
    HALI_COREDUMP_SECTION_BACKPLANE_STATUS BpStatus;

    /** Backplane connectors */
    HALI_COREDUMP_BACKPLANE_CONNECTORS BpConnector[HALI_COREDUMP_BACKPLANE_NUM_CONNECTORS_MAX];
} HALI_COREDUMP_SECTION_BACKPLANE_INFO, *PTR_HALI_COREDUMP_SECTION_BACKPLANE_INFO;

/** Size of choice table for a station;
 *  consists of 12 U8s packed into three U32 regs
 */
#define HALI_COREDUMP_DLUT_CHOICE_TBL_SIZE  (3)
/** Size of domain table for a station; domain ranges from 0..255,
 *  one entry per domain, each entry is 4 bytes wide
 */
#define HALI_COREDUMP_DLUT_DOMAIN_TBL_SIZE  (256)

/*
 * The definition of an DLUT register details of a coredump image
 */
typedef struct _HALI_COREDUMP_SECTION_DLUT_REG_DETAILS
{
    U8             Num;                    /**< Station number in switch */
    U8             Res[3];                 /**< Reserved */

    U32            ChoiceReg[HALI_COREDUMP_DLUT_CHOICE_TBL_SIZE];  /**< Choice Register */
    U32            DomainTbl[HALI_COREDUMP_DLUT_DOMAIN_TBL_SIZE];  /**< Domain Table */
} HALI_COREDUMP_SECTION_DLUT_REG_DETAILS, *PTR_HALI_COREDUMP_SECTION_DLUT_REG_DETAILS;

/*
 * The definition of an G2H LUT table details of a coredump image
 */
typedef struct _HALI_COREDUMP_SECTION_G2HLUT_REG_DETAILS
{
    U16 Idx;                     /**< Index in the table */
    U8  Stn;                     /**< Stn */
    U8  HostBus;                 /**< Host bus */
} HALI_COREDUMP_SECTION_G2HLUT_REG_DETAILS, *PTR_HALI_COREDUMP_SECTION_G2HLUT_REG_DETAILS;

/*
 * The definition of an G2H CAM table details of a coredump image
 */
typedef struct _HALI_COREDUMP_SECTION_G2HCAM_REG_DETAILS
{
    U16 Idx;                   /**< Index in the table */
    U8  Stn;                   /**< Stn */
    U8  Domain;                /**< Domain of the switch (if does not match, the tlp is forwarded via fabric) */
    U8  GlobalBus;             /**< Bus assigned by the switch */
    U8  Reserved0[3];          /**< Reserved */
} HALI_COREDUMP_SECTION_G2HCAM_REG_DETAILS, *PTR_HALI_COREDUMP_SECTION_G2HCAM_REG_DETAILS;

/* The definition of an G2H CAM table details of a coredump image
 */
typedef struct _HALI_COREDUMP_SECTION_H2G_REG_DETAILS
{
    U8 Stn;                     /**< Stn */
    U8 HostBus;                 /**< Bus assigned by the host, also is an index of the entry in the H2G table */
    U8 Domain;                  /**< Domain of the switch (if does not match, then tlp is forwarded via fabric) */
    U8 GlobalBus;               /**< Bus assigned by the switch */
} HALI_COREDUMP_SECTION_H2G_REG_DETAILS, *PTR_HALI_COREDUMP_SECTION_H2G_REG_DETAILS;


/* Synthetic EP details of a coredump image
 */
typedef struct _HALI_COREDUMP_SECTION_SYNTH_EP_REG_DETAILS
{
    U8 Port;                    /**< HostPort */
    U8 HostPortCapBus;          /**< Captured bus for the hostPort */
    U8 TWCCapBus;               /**< Bus assigned to TWC */
    U8 GDMACapBus;              /**< Bus assigned to GDMA */
} HALI_COREDUMP_SECTION_SYNTH_EP_REG_DETAILS, *PTR_HALI_COREDUMP_SECTION_SYNTH_EP_REG_DETAILS;


/** Size of block to read from trace buffer when generating coredumps.
 *  Must be an even number of DWORDs and it allocated on the stack,
 *  so it is size sensitive.
 */
#define HALI_COREDUMP_TRACELOG_BLOCK_SIZE (64)

/** Max size of a single trace entry in a coredump section.
 *  Must be an even number of DWORDs.
 */
#define HALI_COREDUMP_TRACELOG_MAX_ENTRY_SIZE   (20)

/** A value used by the coredump facility to create a byte array for holding
 *  decoded (i.e. ASCII) trace entries.
 */
#define HALI_COREDUMP_TRACLOG_DECODED_MAX_ENTRY_SIZE   (256)

/** The number of trace log entries from the end of the trace log to store
 *  in the coredump.
 */
#define HALI_COREDUMP_TRACELOG_NUM_ENTRIES_TO_SAVE  (1024)

/** The number of Serdes Rx Parameters.
 *  DLEVO, DLEVE, H2, H3, H4, H5, H6, H7, H8, H9, VGA, AEQ, H1P, H1N, Qskew
 */
#define HALI_COREDUMP_SERDES_RX_PARAMS     (15)

/** The max number MCTP bindings type
 *  MCTP binding I2C and MCTP binding PCI VDM
 */
#define HALI_COREDUMP_OOB_MAX_MCTP_BINDINGS  (2)

/** The size of the temporary trace buffer to be allocated for decoded trace buffer read access.
 *  The value 16KiB is chosen based on experiments and assumptions that in normal situations
 *  16KiB of traces may not be filled before FW can decode and transfer 16KiB of trace chunk.
 *  If the rate of filling of trace buffer is faster than rate of decoding, there is chance
 *  of loss of traces in the decoded trace buffer returned to host. Appropriate message will
 *  be added in the host buffer in such cases. This value can be increased upto the maximum
 *  trace buffer size. But it must be noted that when a host sends a decoded trace buffer read
 *  request, a buffer of this size is allocated from byte pool and is released only once the
 *  host reads till the end of the buffer. If the transfer is interrupted in middle, the memory
 *  wil stay allocated until another request comes and completes succesfully.
 */
#define HALI_TRACE_DECODE_TEMP_BUFFER_SIZE   (16 * 1024)

/** Coredump MCTP Binding enumerations.
 */
typedef enum _HALI_COREDUMP_MCTP_BINDING_TYPE
{
    HALI_COREDUMP_MCTP_BINDING_PCI_VDM = 0,
    HALI_COREDUMP_MCTP_BINDING_I2C,
    HALI_COREDUMP_MCTP_BINDING_MAX_BINDINGS
} HALI_COREDUMP_MCTP_BINDING_TYPE;

/** The number of PLDM firmware download command contexts.
 *  At a given instance only one firmware update is allowed and
 *  only one command is active.
 */
#define HALI_COREDUMP_MAX_PLDM_FWDL_CMD  (1)

/** Callback function to OOB function to build OOB info for core dump
 */
typedef U32 (*PTR_HALI_OOB_INFO_BUILD_COREDUMP)(U32 ImageOffset);
void haliCoreDumpBuildOOBInfoCallback( PTR_HALI_OOB_INFO_BUILD_COREDUMP PtrOOBInfoBuildCoreDump );

/** The definition of OOB info of a coredump image.
 */

/** OOB I2C info section
 */
typedef struct _HALI_COREDUMP_SECTION_MCTP_ISTWI_CFG_INFO
{
    U8                  Channel;                          /**< Channels used for MCTP over SMBus */
    U8                  SlaveAddress;                     /**< Slave address of the switch */
    U16                 MasterAvgByteBusTmoInUs;          /**< Average Byte transfer timeout in Us */
    U16                 MasterSmbusParamTlowClkExtValUs;  /**< Master tLOW:SEXT timeout value in Us */
    U16                 MasterSmbusParamTTmoTimerValUs;   /**< Master Ttimeout value in Us */
    U32                 MasterSmbusParamFlags;            /**< Master smbus parameter flags */
} HALI_COREDUMP_SECTION_MCTP_ISTWI_CFG_INFO, *PTR_HALI_COREDUMP_SECTION_MCTP_ISTWI_CFG_INFO;

/** OOB MCTP physical binding info section
 */
typedef struct _HALI_COREDUMP_SECTION_MCTP_BINDING_INFO
{
    U8                  BindingType;    /**< MCTP binding type */
    U8                  EndpointID;     /**< Endpoint ID */
    U8                  Reserved[2];    /**< Reserved */
    U32                 Flags;          /**< Config flags */
    U32                 MaxMTUSize;     /**< Maximum MTU size */
} HALI_COREDUMP_SECTION_MCTP_BINDING_INFO, *PTR_HALI_COREDUMP_SECTION_MCTP_BINDING_INFO;

/** OOB MCTP section
 */
typedef struct _HALI_COREDUMP_SECTION_MCTP_INFO
{
    U8                  MaxNumSupportedMctpNetworks;    /**< Maximum number of supported MCTP Networks */
    U8                  MaxNumMctpEndpoints;            /**< Maximum number of MCTP end-points supported */
    U8                  NumPhyTransportBinding;         /**< Number of supported Physical transport binding layer */
    U8                  Reserved;                       /**< Reserved */
    U16                 AssemblyMsgTMO;                 /**< MCTP Assembly Message Timeout In seconds */
    U16                 Reserved1;                      /**< Reserved */
    HALI_COREDUMP_SECTION_MCTP_BINDING_INFO   MctpBindingInfo[HALI_COREDUMP_OOB_MAX_MCTP_BINDINGS]; /**< MCTP binding info */
    HALI_COREDUMP_SECTION_MCTP_ISTWI_CFG_INFO MctpIstwiCfgInfo;  /**< MCTP ISTWI config info */
} HALI_COREDUMP_SECTION_MCTP_INFO, *PTR_HALI_COREDUMP_SECTION_MCTP_INFO;

/** OOB PLDM FWDL command info section
 */
typedef struct _HALI_COREDUMP_PLDM_FWDL_CMD_INFO
{
    U8                  PldmAppCmdType;            /**< PLDM application command type */
    U8                  PldmAppCmdRwBufferStatus;  /**< PLDM application command RwBuffer status */
    U8                  Reserved[2];               /**< Reserved */
    U32                 PldmAppCmdOpcode;          /**< PLDM application command opcode */
    U32                 PldmAppCmdStatus;          /**< PLDM application command status */
    U32                 *PtrPldmCmdFWDLBuffAddr;   /**< PLDM application command FWDL buffer address */
    U32                 PldmCmdFWDLOffset;         /**< PLDM application command FWDL buffer offset */
    U32                 PldmCmdFWDLSize;           /**< PLDM application command FWDL size */
} HALI_COREDUMP_PLDM_FWDL_CMD_INFO, *PTR_HALI_COREDUMP_PLDM_FWDL_CMD_INFO;

/** OOB PLDM FWUPDT platform info section
 */
typedef struct _HALI_COREDUMP_PLDM_FWUPDT_PLATFORM_INFO
{
    U8                                    PldmFWDLImgVerifyStatus;                            /**< PLDM FwUpdt image verify status */
    U8                                    PldmFWDLNumCmds;                                    /**< PLDM FwUpdt number of cmds */
    U8                                    Reserved[2];                                        /**< Reserved */
    U32                                   PldmFWDLPrevStatus;                                 /**< FWDL previous state */
    U32                                   PldmFWDLStatus;                                     /**< FWDL state */
    U32                                   PldmFWDLTotalImageSize;                             /**< Current component image size */
    HALI_COREDUMP_PLDM_FWDL_CMD_INFO      PldmFWDLCmdInfo[HALI_COREDUMP_MAX_PLDM_FWDL_CMD];   /**< FWDL current cmd context */
} HALI_COREDUMP_PLDM_FWUPDT_PLATFORM_INFO, *PTR_HALI_COREDUMP_PLDM_FWUPDT_PLATFORM_INFO;

/** In future, other PLDM platform information (Type-0 Base, Type-2 monitor and control etc.)
 * can be added to coredump.
 */
typedef struct _HALI_COREDUMP_SECTION_PLDM_INFO
{
    HALI_COREDUMP_PLDM_FWUPDT_PLATFORM_INFO  PldmFWDLInfo;   /**< PLDM Platform Type-5, FWDL platform info */
} HALI_COREDUMP_SECTION_PLDM_INFO;


/** OOB SPDM Coredump defines */
#define HALI_COREDUMP_SPDM_CONFIG_VERSION_RECORD_MAX                (4)     /**< Number of SPDM version supported. */
#define HALI_COREDUMP_SPDM_CONFIG_CERTIFICATE_SLOTS_CERT_ALGO_MAX   (4)     /**< Maximum number of certificate slots configuration supported. */
#define HALI_COREDUMP_SPDM_CONFIG_PARAM_MAX_CERT_SLOT_GROUPS        (1)     /**< Maximum number of slot groups supported. */
#define HALI_COREDUMP_SPDM_CONFIG_PARAM_MAX_CERT_SLOTS              (8)     /**< Maximum number of certificate chain slots supported. */

/**
 * Security certificate slot configuration for the I/O Unit security protocol.
 **/
typedef struct _HALI_COREDUMP_SPDM_CONFIG_CERTIFICATE_SLOTS_ALGORITHM
{
    U8   SlotGroup;               /**< The SlotGroup field indicates the security certificate slot group associated with the CertificateAlgorithm element. */
    U32  BaseAsymAlgo;            /**< Supported asymmetric algorithm bit mask as defined in the BaseAsymAlgo field in the ALGORITHMS response message in the SPDM specification. Only one bit in this field can be set. */
    U32  BaseHashAlgo;            /**< Supported hash algorithm bit mask as defined in the BaseHashAlgo field in the ALGORITHMS response message in the SPDM specification. Only one bit in this field can be set. */
} HALI_COREDUMP_SPDM_CONFIG_CERTIFICATE_SLOTS_ALGORITHM, *PTR_HALI_COREDUMP_SPDM_CONFIG_CERTIFICATE_SLOTS_ALGORITHM;

/**
 * Security Certificate Chain
 **/
typedef struct _HALI_COREDUMP_SPDM_CONFIG_CERTIFICATE_CHAIN
{
    U8   SlotNumGroup;           /**< Security certificate slot group number of the security certificate chain in this page. */
    U8   SlotNum;                /**< Slot number of the security certificate chain in this page. */
    U16  CertChainLength;        /**< Length, in bytes, of the PtrCertificateChain field provided buffer. */
    U8   CertChainFlags;         /**< Details about the certificate chain. */
    U32  BaseAsymAlgo;           /**< SPDM defined base asymmetric algorithm used for the security certificate chain. */
    U32  BaseHashAlgo;           /**< SPDM defined base hash algorithm used for the security certificate chain. */
} HALI_COREDUMP_SPDM_CONFIG_CERTIFICATE_CHAIN, *PTR_HALI_COREDUMP_SPDM_CONFIG_CERTIFICATE_CHAIN;


/** OOB SPDM platform info section
 */
typedef struct _HALI_COREDUMP_SECTION_SPDM_INFO
{
    U8   NumSlotGroups;          /**< Number of supported security certificate slot groups. */
    U8   NumSlots;               /**< Number of supported security certificate slots. */
    U16  MaxCertChainLength;     /**< Maximum length, in bytes, of a security certificate chain. */
    U32  SealedSlots;            /**< Bitmask of security certificate slots that can be written once. */
    U32  PopulatedSlots;         /**< Bitmask of security certificate slots that are populated. */
    U32  MgmtPTUpdatableSlots;   /**< Bitmask of security certificate slots that can be  updated using Management pass through requests. */
    U8   NumVersionRecords;      /**< number of VersionRecord elements in this page. */

    /**< SPDM version number as defined in the VersionNumberEntry field in the SPDM specification. */
    U16  SPDMVersion[HALI_COREDUMP_SPDM_CONFIG_VERSION_RECORD_MAX];

    U8   NumCertAlgos;           /**< Number of certificate algorithms in this page. */

    /**< specifies a security certificate algorithm set associated with a security certificate slot group. */
    HALI_COREDUMP_SPDM_CONFIG_CERTIFICATE_SLOTS_ALGORITHM CertificateAlgorithm[HALI_COREDUMP_SPDM_CONFIG_CERTIFICATE_SLOTS_CERT_ALGO_MAX];

    /**< Measurement Specification as defined in the MeasurementSpecificationSel field in the ALGORITHMS response message in the SPDM specification. */
    U8   MeasSpecification;

    /**< Supported hash algorithm bit mask as defined in the MeasurementHashAlgo field in the ALGORITHMS response message in the SPDM specification. */
    U32  MeasurementHashAlgo;

    U32  SpdmCapFLags;           /**< The bits corresponding to SPDM GET CAPABILITIES reponse for this responder. */
    U8   SpdmCapCTExponent;      /**< SPDM GET CAPABILITIES CTExponent value. */

    /**< Collection of certificate chains. */
    HALI_COREDUMP_SPDM_CONFIG_CERTIFICATE_CHAIN   CertificateChainConfigs[HALI_COREDUMP_SPDM_CONFIG_PARAM_MAX_CERT_SLOT_GROUPS][HALI_COREDUMP_SPDM_CONFIG_PARAM_MAX_CERT_SLOTS];
} HALI_COREDUMP_SECTION_SPDM_INFO, *PTR_HALI_COREDUMP_SECTION_SPDM_INFO;


/** OOB info coredump section
 */
typedef struct _HALI_COREDUMP_SECTION_OOB_INFO
{
    /** MCTP Info */
    HALI_COREDUMP_SECTION_MCTP_INFO   MctpInfo;
    /** PLDM Info */
    HALI_COREDUMP_SECTION_PLDM_INFO   PldmInfo;
    /** SPDM Info */
    HALI_COREDUMP_SECTION_SPDM_INFO   SpdmInfo;
} HALI_COREDUMP_SECTION_OOB_INFO, *PTR_HALI_COREDUMP_SECTION_OOB_INFO;

/*
 * The definition of the port Serdes information
 */
typedef struct _HALI_COREDUMP_SECTION_SERDES_INFO_DETAILS
{
    U16             portNum;
    U16             Res;
    HALI_PSW_TX_EQ  txEqVals;
    U32             RxEqVals[HALI_COREDUMP_SERDES_RX_PARAMS];
} HALI_COREDUMP_SECTION_SERDES_INFO_DETAILS;

/** Counts of tasks and events in the task scheduler */
typedef struct _HALI_COREDUMP_SECTION_TASK_SCHEDULER_ENTRY_COUNT
{
    U32 EventCount;
    U32 TaskCount;
} HALI_COREDUMP_SECTION_TASK_SCHEDULER_ENTRY_COUNT, *PTR_HALI_COREDUMP_SECTION_TASK_SCHEDULER_ENTRY_COUNT;

/** The Function pointers of the scheduled task or a registered event */
typedef struct _HALI_COREDUMP_SECTION_TASK_SCHEDULER_ENTRY
{
    PU8  PtrTaskFunction;              /**< Function pointer */
} HALI_COREDUMP_SECTION_TASK_SCHEDULER_ENTRY, *PTR_HALI_COREDUMP_SECTION_TASK_SCHEDULER_ENTRY;

/** Coredump Failure Entry Enum */
typedef enum _HALI_COREDUMP_SECTION_FAILURE_CATEGORY
{
    HALI_COREDUMP_FAILURE_CATEGORY_HP_SM = 0x00,                /**< Failure category hot plug or hot remove state machine */
    HALI_COREDUMP_FAILURE_CATEGORY_MAX   = 0xFF
} HALI_COREDUMP_SECTION_FAILURE_CATEGORY;

/** Coredump hot plug state machine failure detected location */
typedef enum _HALI_COREDUMP_SECTION_INSERT_REMOVE_SM_LOC
{
    HALI_COREDUMP_INS_REM_SM_LOC_SYNTH_REMOVE_MSI_ENAB  = 0x00, /**< Link up after remove enabler EP is done and send MSI */
    HALI_COREDUMP_INS_REM_SM_LOC_SYNTH_REMOVE_MSI       = 0x01, /**< Link down after last device is removed and send MSI */
    HALI_COREDUMP_INS_REM_SM_LOC_SYNTH_INSERT_MSI_ENAB  = 0x02, /**< Link down after enabler EP is isnerted and send MSI */
    HALI_COREDUMP_INS_REM_SM_LOC_HOST_DEV_INSERT_MSI    = 0x03, /**< Link up first tagged device have waited for all device to be inserted, send MSI */
    HALI_COREDUMP_INS_REM_SM_LOC_SYNTH_REMOVE_TO        = 0x04, /**< Link Down, function timeout waiting for peer to be removed */
    HALI_COREDUMP_INS_REM_SM_LOC_HOST_DEV_NONF0_TO      = 0x05, /**< Link Up, Non Function0 device timeout waiting for enabler EP removal */
    HALI_COREDUMP_INS_REM_SM_LOC_SYNTH_REMOVE_MSI_ENAB2 = 0x06, /**< Link up after remove enabler EP, somehow child is no longer NULL */
    HALI_COREDUMP_INS_REM_SM_LOC_MAX                    = 0xFF
} HALI_COREDUMP_SECTION_INSERT_REMOVE_SM_LOC;

/** Coredump Failure Entry Header */
typedef struct _HALI_COREDUMP_SECTION_FAILURE_ENTRY_HEADER
{
    U32 TimestampHigh;                 /**< Timestamp when failure occurs */
    U32 TimestampLow;                  /**< Timestamp when failure occurs */
    U8  FailureCategory;               /**< Failure Category, HALI_COREDUMP_SECTION_FAILURE_CATEGORY */
    U8  Location;                      /**< Location where failure is detected, HALI_COREDUMP_SECTION_INSERT_REMOVE_SM_LOC */
    U8  EntryLengthInDw;               /**< Payload size in DWORD excluding header */
    U8  Reserved;
} HALI_COREDUMP_SECTION_FAILURE_ENTRY_HEADER, *PTR_HALI_COREDUMP_SECTION_FAILURE_ENTRY_HEADER;

/** Coredump Hot Plug Failure Entry */
typedef struct _HALI_COREDUMP_HOT_PLUG_FAILURE_ENTRY
{
    HALI_COREDUMP_SECTION_FAILURE_ENTRY_HEADER Hdr;           /**< Failure Entry Header, refer to HALI_COREDUMP_SECTION_FAILURE_ENTRY_HEADER */
    U8                                         DevBus;        /**< Device Bus when the failure entry is generated */
    U8                                         DevSlot;       /**< Device Slot when the failure entry is generated */
    U8                                         DevFunc;       /**< Device Func when the failure entry is generated */
    U8                                         DevParentBus;  /**< Device Parent Bus when the failure entry is generated */
    U8                                         DevParentSlot; /**< Device Parent Slot when the failure entry is generated */
    U8                                         DevParentFunc; /**< Device Parent Func when the failure entry is generated */
    U16                                        Reserved;
    U32                                        Value0;        /**< Value0, usage depends on FailureCategory and Location */
    U32                                        Value1;        /**< Value1, usage depends on FailureCategory and Location */
    U32                                        Value2;        /**< Value2, usage depends on FailureCategory and Location */
    U32                                        Value3;        /**< Value3, usage depends on FailureCategory and Location */
    U32                                        Value4;        /**< Value4, usage depends on FailureCategory and Location */
} HALI_COREDUMP_SECTION_HOT_PLUG_FAILURE_ENTRY, *PTR_HALI_COREDUMP_SECTION_HOT_PLUG_FAILURE_ENTRY;

/** The section types contained within a coredump image.  Populated in the
 * SectionType field of the section header within the coredump.
 */
typedef enum _HALI_COREDUMP_SECTIONTYPE
{
    HALI_COREDUMP_SECTIONTYPE_REVISION              = 0x00,     /**< Firmware revision data */
    HALI_COREDUMP_SECTIONTYPE_THREADS               = 0x01,     /**< Thread information */
    HALI_COREDUMP_SECTIONTYPE_MEMORY                = 0x02,     /**< Memory pool information */
    HALI_COREDUMP_SECTIONTYPE_TRACELOG              = 0x03,     /**< Tracelog data */
    HALI_COREDUMP_SECTIONTYPE_EXECUTION_CONTEXT     = 0x04,     /**< Execution context data */
    HALI_COREDUMP_SECTIONTYPE_EDFBCOUNTERS          = 0x05,     /**< EDFB counters */
    HALI_COREDUMP_SECTIONTYPE_ISR_PROFILING         = 0x06,     /**< ISR profiling data */
    HALI_COREDUMP_SECTIONTYPE_PCIE_PORT_PROP        = 0x07,     /**< PCIE Port Prop information */
    HALI_COREDUMP_SECTIONTYPE_ERR_COUNTERS          = 0x08,     /**< Error counters */
    HALI_COREDUMP_SECTIONTYPE_PCIE_DEBUG_REG        = 0x09,     /**< Misc PCIE Debug registers */
    HALI_COREDUMP_SECTIONTYPE_BACKPLANE_INFO        = 0x0A,     /**< Backplane info */
    HALI_COREDUMP_SECTIONTYPE_TRAPS_REG             = 0x0B,     /**< Trap registers data */
    HALI_COREDUMP_SECTIONTYPE_DLUT_REG              = 0x0C,     /**< DLUT registers */
    HALI_COREDUMP_SECTIONTYPE_EP_PORT_PROP          = 0x0D,     /**< End Point Prop information */
    HALI_COREDUMP_SECTIONTYPE_OOB_INFO              = 0x0E,     /**< OOB information */
    HALI_COREDUMP_SECTIONTYPE_SERDES_INFO           = 0x0F,     /**< Serdes information */
    HALI_COREDUMP_SECTIONTYPE_THREAD_STACK          = 0x10,     /**< Thread stack data */
    HALI_COREDUMP_SECTIONTYPE_TASKSCHEDULER_INFO    = 0x11,     /**< Taskscheduler information */
    HALI_COREDUMP_SECTIONTYPE_OEM                   = 0x12,     /**< OEM custom data */
    HALI_COREDUMP_SECTIONTYPE_SYSDMA                = 0x13,     /**< SysDMA data */
    HALI_COREDUMP_SECTIONTYPE_MPT                   = 0x14,     /**< MPT data */
    HALI_COREDUMP_SECTIONTYPE_TLP_FIFO              = 0x15,     /**< TLP redirection FIFO */
    HALI_COREDUMP_SECTIONTYPE_FAILURE_ENTRIES       = 0x16,     /**< Failure entries */
    HALI_COREDUMP_SECTIONTYPE_HISTORY_BUFFER        = 0x17,     /**< History buffer entries */
    HALI_COREDUMP_SECTIONTYPE_HW_REGS               = 0x18      /**< HW Registers */
} HALI_COREDUMP_SECTIONTYPE;

/** The memory type enum identifies the format for a memory pool within the
 *  memory usage section of a coredump image.  It is populated in the MemoryType
 *  field of a memory pool instance within the memory usage section.
 */
typedef enum _HALI_COREDUMP_MEMORYTYPE
{
    HALI_COREDUMP_MEMORYTYPE_BYTE       = 0x00,     /**< Byte pool */
    HALI_COREDUMP_MEMORYTYPE_NETXPACKET = 0x01      /**< Netx packet pool */
} HALI_COREDUMP_MEMORYTYPE;

/** The source is used to identify the invoker of the coredump generation API.
 *  Is is populated in the image header of the coredump image in the Source field.
 */
typedef enum _HALI_COREDUMP_SOURCE
{
    HALI_COREDUMP_SOURCE_WATCHDOG       = 0x00,     /**< Watchdog handler */
    HALI_COREDUMP_SOURCE_EXCEPTION_HDLR = 0x01,     /**< ARM exception handler */
    HALI_COREDUMP_SOURCE_FWFAULT        = 0x02,     /**< Firmare fault handler */
    HALI_COREDUMP_SOURCE_CLI            = 0x03      /**< CLI 'coredump' command */
} HALI_COREDUMP_SOURCE;

/** The status from coredump related APIs */
typedef enum _HALI_COREDUMP_STATUS
{
    HALI_COREDUMP_STATUS_SUCCESS                    = 0x00,  /**< Success */
    HALI_COREDUMP_STATUS_STORAGE_NOT_FOUND          = 0x01,  /**< The persistent storage could not be found */
    HALI_COREDUMP_STATUS_COREDUMP_NOT_FOUND         = 0x02,  /**< The coredump could not be found */
    HALI_COREDUMP_STATUS_FAILURE                    = 0x03   /**< A failure occurred */
} HALI_COREDUMP_STATUS;

/** Enum to specify execution contexts of firmware */
typedef enum _HALI_EXECUTION_CONTEXT
{
    /** Firmware is currently executing in the context of the bootloader */
    HALI_EXECUTION_CONTEXT_LOADER        = 0x00,

    /** Firmware is currently executing in the initialization context.
     *  This could be anywhere between the start of main() function till the
     *  start of ThreadX scheduling loop.
     */
    HALI_EXECUTION_CONTEXT_INIT          = 0x01,

    /** Firmware is currently executing in the context of main firmware.
     *  Here it can be either in thread context or the ISR context.
     *  Note that #HALI_EXECUTION_CONTEXT_MAIN_FIRMWARE value is used for
     *  bookkeeping purpose only.
     *  This value is never returned by the haliGetExecutionContext() API.
     */
    HALI_EXECUTION_CONTEXT_MAIN_FIRMWARE = 0x02,

    /** Firmware is currently executing in the context of a thread */
    HALI_EXECUTION_CONTEXT_THREAD        = 0x03,

    /** Firmware is currently executing in the context of an interrupt */
    HALI_EXECUTION_CONTEXT_ISR           = 0x04
} HALI_EXECUTION_CONTEXT, *PTR_HALI_EXECUTION_CONTEXT;


/* Structures for logging
 */

/**
 * Enum for the return status for logging functions.
 */
typedef enum _LOG_STATUS
{
    LOG_STATUS_SUCCESS  = 0x00,             /**< operation successful*/
    LOG_STATUS_FAILED,                      /**< operation failed*/
    LOG_STATUS_ENTRY_NOT_FOUND,             /**< entry not found*/
    LOG_STATUS_NO_MORE_ITEMS,               /**< no more items */
    LOG_STATUS_REGION_EMPTY,                /**< region empty*/
    LOG_STATUS_MEMORY_WRITE_ERROR,          /**< memory write error */
    LOG_STATUS_MEMORY_READ_ERROR,           /**< memory read error */
    LOG_STATUS_MEMORY_ALLOC_ERROR,          /**< memory allocation error */
    LOG_STATUS_NO_CALLBACK,                 /**< No callback */
    LOG_STATUS_INVALID_SIGNATURE,           /**< invalid signature */
    LOG_STATUS_INVALID_REGION,              /**< invalid region */
    LOG_STATUS_REGION_CHANGED,              /**< region changed */
    LOG_STATUS_DISABLED,                    /**< Logging Disabled */
    LOG_STATUS_UNINITIALIZED,               /**< Loging Enabled, but not initialized */
    LOG_STATUS_INITIALIZED,                 /**< Logging Enabled and Initialized */
    LOG_STATUS_WRITE_PROTECTED,             /**< Media is write protected */
} LOG_STATUS;


/**
 * Enum to specify the log entry to read for haliReadLogEntry().
 */
typedef enum _LOG_RECORD_SPECIFIER
{
    LOG_RECORD_FIRST        = 0x00, /**< first log record */
    LOG_RECORD_LAST         = 0x01, /**< last log record */
    LOG_RECORD_NEXT         = 0x02, /**< next log record */
    LOG_RECORD_SPECIFIED    = 0x03, /**< specified log record */
    LOG_RECORD_SPEC_MAX     /**< Not used - All new entries go before this */
} LOG_RECORD_SPECIFIER;

/**
 * Enum to specify states of trace capture.
 *
 * NOTE: This enum is to be used in conjunction with the defines
 *       below it. The values in the enum are defined in a
 *       particular order so they work correctly with the masks,
 *       defines, and macros below the enum. The state(e.g.
 *       pause/running) is handled by the first bit and the
 *       mode(e.g. wrap/nowrap) is handled by the second bit.
 */
typedef enum _HALI_TRACE_CAPTURE
{
    HALI_TRACE_CAPTURE_WRAP_PAUSE =     0, /**< tracing halted in wrap mode  */
    HALI_TRACE_CAPTURE_WRAP_RUNNING =   1, /**< tracing resumed in wrap mode */
    HALI_TRACE_CAPTURE_NOWRAP_PAUSE =   2, /**< tracing halted in nowrap mode */
    HALI_TRACE_CAPTURE_NOWRAP_RUNNING = 3, /**< tracing resumed in nowrap mode */
    HALI_TRACE_CAPTURE_MAX   /**< Not used - All new entries go before this */
} HALI_TRACE_CAPTURE, *PTR_HALI_TRACE_CAPTURE;

/**  Truth table showing how bits in HALI_TRACE_CAPTURE value
 *   equate to a Trace Capture State.
 *
 *   Mode(Bit 1) | State(Bit 0)  |   Trace Capture State
 *
 *   0=Wrap      |    0=Pause    |   HALI_TRACE_CAPTURE_WRAP_PAUSE
 *   0=Wrap      |    1=Running  |   HALI_TRACE_CAPTURE_WRAP_RUNNING
 *   1=NoWrap    |    0=Pause    |   HALI_TRACE_CAPTURE_NOWRAP_PAUSE
 *   1=NoWrap    |    1=Running  |   HALI_TRACE_CAPTURE_NOWRAP_RUNNING
 */

/**  Trace capture mask to get state(e.g. pause or running) */
#define HALI_TRACE_CAPTURE_STATE_MASK       0x01
/**  Trace capture mask to get mode(e.g. wrap or nowrap) */
#define HALI_TRACE_CAPTURE_MODE_MASK        0x02
/**  When state is masked used to check for pause state */
#define HALI_TRACE_CAPTURE_STATE_PAUSE      0x00
/**  When state is masked used to check for running state */
#define HALI_TRACE_CAPTURE_STATE_RUNNING    0x01
/**  When mode is masked used to check for wrap mode */
#define HALI_TRACE_CAPTURE_MODE_WRAP        0x00
/**  When mode is masked used to check for nowrap mode */
#define HALI_TRACE_CAPTURE_MODE_NOWRAP      0x02

/** Macro to check trace wrap mode. TRUE = wrap. FALSE = nowrap */
#define haliTraceIsWrapMacro( state )                                              \
 (( state & HALI_TRACE_CAPTURE_MODE_MASK ) ==  HALI_TRACE_CAPTURE_MODE_WRAP )
/** Macro to check trace running state. TRUE = running. FALSE = pause */
#define haliTraceIsRunningMacro( state )                                         \
 (( state & HALI_TRACE_CAPTURE_STATE_MASK ) == HALI_TRACE_CAPTURE_STATE_RUNNING )
/** Macro to set trace wrap mode */
#define haliTraceSetWrapMacro( state )                                         \
 (state = ( state & ~HALI_TRACE_CAPTURE_MODE_MASK ) | HALI_TRACE_CAPTURE_MODE_WRAP)
/** Macro to set trace nowrap mode */
#define haliTraceSetNoWrapMacro( state )                                       \
 (state = ( state & ~HALI_TRACE_CAPTURE_MODE_MASK ) | HALI_TRACE_CAPTURE_MODE_NOWRAP)
/** Macro to set trace pause state */
#define haliTraceSetPauseMacro( state )                                        \
 (state = ( state & ~HALI_TRACE_CAPTURE_STATE_MASK ) | HALI_TRACE_CAPTURE_STATE_PAUSE)
/** Macro to set trace running state */
#define haliTraceSetRunningMacro( state )                                      \
 (state = ( state & ~HALI_TRACE_CAPTURE_STATE_MASK ) | HALI_TRACE_CAPTURE_STATE_RUNNING)


/** The max log sequence is 0xFFFF */
#define EXP_MAX_LOG_SEQUENCE                (0xFFFF)

/* Log entry qualifiers */
/** Power on reset log entry qualifier */
#define HALI_LOG_ENTRY_QUAL_POWER_ON_RESET      (0x0001)
/** Timestamp update log entry qualifier */
#define HALI_LOG_ENTRY_QUAL_TIMESTAMP_UPDATE    (0x0002)
/** Broadcom log entry qualifier */
#define HALI_LOG_ENTRY_QUAL_BRCM_LOG_ENTRY      (0x8100)
/** OEM log entry qualifier */
#define HALI_LOG_ENTRY_QUAL_OEM_LOG_ENTRY       (0x8101)
/** Unused log entry qualifier */
#define HALI_LOG_ENTRY_QUAL_UNUSED              (0xFFFF)


/** The header for all log entries */
typedef struct _LOG_ENTRY_HEADER
{
    U64         Timestamp;         /**< timestamp for log entry */ // 0x00
    U32         Reserved08;        /**< Reserved */                // 0x08
    U16         LogSequence;       /**< log sequence */            // 0x0c
    U16         LogEntryQualifier; /**< log entry qualifier */     // 0x0e
} LOG_ENTRY_HEADER, *PTR_LOG_ENTRY_HEADER;


/*
 * Defines for log codes.
 * Log codes may be reused as logs are specific to a
 * given situation.  The logs defined in this section are for the core
 * non-OEM code.  The range of 0x80000000 - 0xFFFFFFFE is reserved for OEM
 * implementations.  The OEM reserved range may be defined in fwHealth.h.
 */
 /** Marker for first log code */
#define HALI_LOG_CODE_NONE                       (0x00000000)
/** Log code for firmware initialization started */
#define HALI_LOG_CODE_BOOT                       (0x00000001)
/** Log code for a string log */
#define HALI_LOG_CODE_STRING                     (0x00000002)
/** Log code for SCSI Command Descriptor Block */
#define HALI_LOG_CODE_CDB                        (0x00000003)
/** Log code for fault code and line number information */
#define HALI_LOG_CODE_FAULT_DIAGNOSTIC_INFO_1    (0x00000004)
/** Log code for callback stack information related to fault event */
#define HALI_LOG_CODE_FAULT_DIAGNOSTIC_INFO_2    (0x00000005)

/* The range of 0x80000000 through 0xFFFFFFFE is reserved for OEM
 * implementations.  All non-OEM log codes should be below 0x80000000.
 */

/** Maximum value of Log code */
#define HALI_LOG_CODE_MAX                   (0xFFFFFFFF)


/** Strings for Log Codes */
#define HALI_LOG_CODE_STRINGS {\
    NULL,                                                /* 00 HALI_LOG_CODE_NONE*/\
    "Firmware initialization started",                   /* 01 HALI_LOG_CODE_BOOT*/\
    "A string log",                                      /* 02 HALI_LOG_CODE_STRING */\
    "A SCSI Command Descriptor Block",                   /* 03 HALI_LOG_CODE_CDB */\
    "Fault code and line number information",            /* 04 HALI_LOG_CODE_FAULT_DIAGNOSTIC_INFO_1*/\
    "Callback Stack information related to fault event", /* 05 HALI_LOG_CODE_FAULT_DIAGNOSTIC_INFO_2*/\
    }

/*
 * Defines for the log locale.
 * The range of 0x8000 through 0xFFFE is reserved for OEM log locales.
 * OEMs may use Broadcom defined log locales where appropriate,
 * so the reserved range is intended for log locales that are needed by an OEM
 * but are not defined in this header.  The OEM reserved range may be defined in
 * fwHealth.h.
 * Note - For every new entry added for HALI log locale, a string must be added
 * at same index in the strings array HALI_LOG_LOCALE_STRINGS.
 */
#define HALI_LOG_LOCALE_NONE                (0x0000)  /**< No log locale */
#define HALI_LOG_LOCALE_GENERAL             (0x0001)  /**< General log locale */
#define HALI_LOG_LOCALE_CONFIG              (0x0002)  /**< Config log locale */
#define HALI_LOG_LOCALE_FAULT               (0x0003)  /**< Fault log locale */
#define HALI_LOG_LOCALE_SES                 (0x0004)  /**< SES log locale */
#define HALI_LOG_LOCALE_PLATFORM            (0x0005)  /**< Platform log locale */
#define HALI_LOG_LOCALE_CLI                 (0x0006)  /**< CLI log locale */
#define HALI_LOG_LOCALE_ETHERNET            (0x0007)  /**< Ethernet log locale */
#define HALI_LOG_LOCALE_RWBUFFER            (0x0008)  /**< Read write buffer log locale */
#define HALI_LOG_LOCALE_OCM                 (0x0009)  /**< OCM log locale */
#define HALI_LOG_LOCALE_BP                  (0x000A)  /**< Backplane log locale */

/* OEM reserved range is 0x8000 throguh 0xFFFE.  All Broadcom log codes should
 * be less than 0x8000.
 */

#define HALI_LOG_LOCALE_MAX                 (0xFFFF)   /**< Max value of log locale */

/** Strings for Log Locales */
#define HALI_LOG_LOCALE_STRINGS {\
    NULL,       /* 00 HALI_LOG_LOCALE_NONE     */\
    "GENERAL",  /* 01 HALI_LOG_LOCALE_GENERAL  */\
    "CONFIG",   /* 02 HALI_LOG_LOCALE_CONFIG   */\
    "FAULT",    /* 03 HALI_LOG_LOCALE_FAULT    */\
    "SES",      /* 04 HALI_LOG_LOCALE_SES      */\
    "PLATFORM", /* 05 HALI_LOG_LOCALE_PLATFORM */\
    "CLI",      /* 06 HALI_LOG_LOCALE_CLI      */\
    "ETHERNET", /* 07 HALI_LOG_LOCALE_ETHERNET */\
    "RWBUFFER", /* 08 HALI_LOG_LOCALE_RWBUFFER */\
    "OCM",      /* 09 HALI_LOG_LOCALE_OCM      */\
    "BACKPLANE" /* 0A HALI_LOG_LOCALE_BP       */\
    }

/*
 * Defines for log arguments.
 * The range of 0xC0 through 0xFE is reserved for
 * OEM log arguments.  OEMs may use Broadcom defined log arguments where appropriate,
 * so the reserved range is intended for log arguments that are needed by an OEM
 * but are not defined in this header.  The OEM reserved range may be defined in
 * fwHealth.h.
 */
/** No log arguments */
#define HALI_LOG_ARGS_NONE                  (0x00)
/** Log arguments for boot operation */
#define HALI_LOG_ARGS_BOOT                  (0x01)
/** Log arguments for CDB sense */
#define HALI_LOG_ARGS_CDB_SENSE             (0x02)
/** Log arguments for string */
#define HALI_LOG_ARGS_STR                   (0x03)
/** Log arguments for fault diagnostic */
#define HALI_LOG_ARGS_FAULT_DIAG_INFO       (0x04)


/* Defines for log class.
 * There is no OEM reserved range for the log class.
 */
#define HALI_LOG_CLASS_DEBUG                (-2)     /**< Debug log */
#define HALI_LOG_CLASS_PROGRESS             (-1)     /**< Progress log */
#define HALI_LOG_CLASS_INFO                 (0)      /**< Information log */
#define HALI_LOG_CLASS_WARNING              (1)      /**< Warning log */
#define HALI_LOG_CLASS_CRITICAL             (2)      /**< Critical log */
#define HALI_LOG_CLASS_FATAL                (3)      /**< Fatal log */
#define HALI_LOG_CLASS_DEAD                 (4)      /**< Dead log */


/* Possible WatchDog Timer Reset Types */
#define    SYS_RESET_TYPE                      U8
#define    SYS_RESET_TYPE_WATCHDOG_SYS_RESET   (1 << 0)
#define    SYS_RESET_TYPE_WATCHDOG_CPU_RESET   (1 << 1) /* CPU reset is deprecated from Atlas2 onwards */
#define    SYS_RESET_TYPE_HARD_RESET           (1 << 2)

#define    SYS_RESET_TYPE_TEST                 (1 << 7)

/** The log data header */
typedef struct _LOG_DATA_HEADER
{
    U32         LogCode;      /**< log code */
    U16         Locale;       /**< log locale */
    U8          ArgumentType; /**< type of argument */
    S8          LogClass;     /**< log class */
} LOG_DATA_HEADER, *PTR_LOG_DATA_HEADER;


/*
 * The following structures define the log specific data structures. OEM
 * specific structure definitions are needed for any OEM defined log arguments,
 * and should be defined in fwHealth.h.
 */
/**
 *  NONE argument.  Used as the generic argument type -
 *  sizeof(HALI_NONE_LOG_ENTRY) must return the same size as other LOG ENTRY
 *  structures.
 */
typedef struct _HALI_LOG_ENTRY_NONE
{
    LOG_ENTRY_HEADER  LogEntryHeader; /**< log entry header */
    LOG_DATA_HEADER   LogDataHeader;  /**< log data header */
    U32               Reserved[10];   /**< Reserved */
} HALI_LOG_ENTRY_NONE, *PTR_HALI_LOG_ENTRY_NONE;


/**
 * BOOT_RECORD argument.  Used to record a FW boot and the boot cause.
 */
typedef struct _HALI_LOG_ENTRY_BOOT_CAUSE
{
    LOG_ENTRY_HEADER    LogEntryHeader;     /**< Log entry header */
    LOG_DATA_HEADER     LogDataHeader;      /**< Log data header  */

    U8          BootCause;    /**< Cause of boot. (See HALI_INIT_BOOT_CAUSE) */ // 0x00
    U8          Reserved1;    /**< Reserved */                                  // 0x01
    U16         Reserved2;    /**< Reserved */                                  // 0x02
    U8          FwMajor;      /**< FW major version number */                   // 0x04
    U8          FwMinor;      /**< FW minor version number */                   // 0x05
    U8          FwUnit;       /**< FW unit version number */                    // 0x06
    U8          FwDev         /**< FW developer version number */;              // 0x07
    U32         Reserved3[8]; /**< Reserved */                                  // 0x08
} HALI_LOG_ENTRY_BOOT_CAUSE, *PTR_HALI_LOG_ENTRY_BOOT_CAUSE;


/**
 * CDB_SENSE argument.  Used to record a sense condition when the firmware
 * returns a sense condition to an initiator.
 */
typedef struct _HALI_LOG_ENTRY_CDB_SENSE
{
    LOG_ENTRY_HEADER    LogEntryHeader;     /**< Log entry header */
    LOG_DATA_HEADER     LogDataHeader;      /**< Log data header */

    U8    Reserved0;       /**< Reserved */                        // 0x00
    U8    SenseKey;        /**< Sense key */                       // 0x01
    U8    ASC;             /**< Additional sense code */           // 0x02
    U8    ASCQ;            /**< Additional sense code qualifier */ // 0x03
    U32   Reserved04;      /**< Reserved */                        // 0x04
    U32   InitiatorId;     /**< Initiator Identifier */            // 0x08
    U8    CDB[16];         /**< Command data block */              // 0x0C
    U32   Reserved20[3];   /**< Reserved */                        // 0x1C

} HALI_LOG_ENTRY_CDB_SENSE, *PTR_HALI_LOG_ENTRY_CDB_SENSE;

/** Length of message  that can be logged using string log entry */
#define HALI_LOG_ENTRY_STRING_ARG_LEN  (40)

/**
 * STRING argument.  Used to record general log strings.  The string is NULL
 * terminated.  These should be used sparingly as most conditions should use a
 * defined log data structure.  This is used from the CLI.
 */
typedef struct _HALI_LOG_ENTRY_STRING
{
    LOG_ENTRY_HEADER    LogEntryHeader;     /**< Log entry header */
    LOG_DATA_HEADER     LogDataHeader;      /**< Log data header */
    /** Log entry string */
    char        ArgString[HALI_LOG_ENTRY_STRING_ARG_LEN];     // 0x00
} HALI_LOG_ENTRY_STRING, *PTR_HALI_LOG_ENTRY_STRING;

/**
 * Zone State Info argument. This is used to log all zone
 * related information. This log should be used in non-ISR
 * related routines or SMP situations as that would log
 * frequently. Instead, use this argument for logging the state
 * transitions that occuring during the configuration and
 * activation of new zone settings.
 *
 */
typedef struct _HALI_LOG_ENTRY_ZONE_STATE_INFO
{
    LOG_ENTRY_HEADER    LogEntryHeader;     /**< Log entry header */
    LOG_DATA_HEADER     LogDataHeader;      /**< Log data header */

    /** Union for bitwise and bytewise access */
    union
    {
        /** Struct for bitwise access */
        struct _ZONE_FLAGS
        {
            U8 WarmBoot         : 1;    /**< 1 = Warm boot, 0 = Cold boot */
            U8 Locked           : 1;    /**< Is zoning status locked? */
            U8 Configuring      : 1;    /**< Status of zone "configuring" bit */
            U8 Saving           : 1;    /**< State of the zone "saving" bit */
            U8 Activated        : 1;    /**< 1= Zone was activated,
                                         *   0= Zone was not activated.
                                         */
            U8 DataToSave       : 1;    /**< Bit indicates whether there is zoning
                                         *   data that needs to be saved.
                                         */
            U8 Rsvd             : 2;    /**< Reserved */
        } Bits;
        U8 Byte;                        /**< Bytewise access */
    } ZoneFlags;                                                            /*0x00*/
    U8  Rsvd1;                      /**< Reserved */                        /*0x01*/
    U16 Rsvd02to03;                 /**< Reserved */                        /*0x02-0x03*/
    U32 Rsvd04to07;                 /**< Reserved */                        /*0x04-0x07*/
    U64 ManagerSasAddress;          /**< Zone manager's SAS address */      /*0x08-0x0F*/
    U64 Rsvd10to17;                 /**< Reserved */                        /*0x10-0x17*/
    U64 PhyResetMask;               /**< PHY reset mask */                  /*0x18-0x1F*/
    U64 InvalidCfgMask;             /**< Invalid config mask */             /*0x20-0x27*/

} HALI_LOG_ENTRY_ZONE_STATE_INFO, *PTR_HALI_LOG_ENTRY_ZONE_STATE_INFO;

/**
 * SCE Info Argument is used in SCE Discovery code to record
 * important event information
 */
typedef struct _HALI_LOG_ENTRY_SCE_INFO
{
    LOG_ENTRY_HEADER    LogEntryHeader;     /**< Log entry header */
    LOG_DATA_HEADER     LogDataHeader;      /**< Log data header */
    U64 CurrentExpanderSasAddress;          /**< Current expander SAS address */    /*0x00-0x07*/
    U8  StatusType;                         /**< Status type */     /*0x08*/
    U8  PhyId;                              /**< PHY number */      /*0x09*/
    U16 SceFlags;                           /**< SCE flags */       /*0x0A-0x0B*/
    U32 Rsvd[7];                            /**< Reserved */        /*0x0C-0x27*/

} HALI_LOG_ENTRY_SCE_INFO, *PTR_HALI_LOG_ENTRY_SCE_INFO;


/**
 * Config Page Argument is used to determine if the config
 * page region is deemed valid.
 */
typedef struct _HALI_LOG_ENTRY_CONFIG_PAGE
{
    LOG_ENTRY_HEADER LogEntryHeader;  /**< Log entry header */
    LOG_DATA_HEADER  LogDataHeader;   /**< Log data header */
    LOG_STATUS       Status;          /**< Log status */      /*0x00*/
    U8               Rsvd[36];        /**< Reserved */        /*0x04*/

} HALI_LOG_ENTRY_CONFIG_PAGE, *PTR_HALI_LOG_ENTRY_CONFIG_PAGE;


/**
 * Fault Diag Info arugment is used to store persistently
 * any fault information.
 */
typedef struct _HALI_LOG_ENTRY_FAULT_DIAG_INFO
{
    LOG_ENTRY_HEADER    LogEntryHeader;     /**< Log entry header */
    LOG_DATA_HEADER     LogDataHeader;      /**< Log data header */
    /** Union for access as diagnostic info 1 or info 2 */
    union
    {
        /** Struct for access as diagnostic info 1 */
        struct _FAULT_DIAG_INFO_1
        {

            U32         FaultCode;          /**< Fault code */      /*0x00*/
            U32         CallingLine;        /**< Calling line */    /*0x04*/
            U32         ReturnAddress;      /**< Return address */
            char        CallingModule[28];  /**< Calling module */  /*0x08*/
        } Info1;

        /** Struct for access as diagnostic info 2 */
        struct _FAULT_DIAG_INFO_2
        {

            U8 StackTrace[40];  /**< Array for stack trace */   /*0x00*/
        } Info2;

    } FaultDiag;

} HALI_LOG_ENTRY_FAULT_DIAG_INFO, *PTR_HALI_LOG_ENTRY_FAULT_DIAG_INFO;

/**
 * This log entry is used to log details of Ethernet connection.
 */
typedef struct _HALI_LOG_ENTRY_ETHERNET_INFO
{
    LOG_ENTRY_HEADER    LogEntryHeader;     /**< Log entry header */
    LOG_DATA_HEADER     LogDataHeader;      /**< Log data header */
    U16                 Reason;             /**< Reason */      /*0x00*/
    U16                 IpPort;             /**< IP port */     /*0x02*/
    U8                  MacAddrByte[6];     /**< MAC address */ /*0x04*/
    U8                  MacRsvd[2];         /**< Reserved */    /*0x0A*/
    U8                  IpAddrByte[4];      /**< IP address */  /*0x0C*/
    U32                 Rsvd[6];            /**< Reserved */    /*0x10*/

} HALI_LOG_ENTRY_ETHERNET_INFO, *PTR_HALI_LOG_ENTRY_ETHERNET_INFO;


/** This log entry is used to log details of firmware download operation.
  */
typedef struct _HALI_LOG_ENTRY_FW_DOWNLOAD_INFO
{
    LOG_ENTRY_HEADER LogEntryHeader;   /**< Log entry header */
    LOG_DATA_HEADER  LogDataHeader;    /**< Log data header */
    U8               BufferId;         /**< Buffer Id */             /*0x00*/
    U8               Rsvd;             /**< Reserved */              /*0x01*/
    U16              Rsvd2;            /**< Reserved */              /*0x02*/
    U32              Offset;           /**< Offset within buffer */  /*0x04*/
    U32              Size;             /**< Size of firmware */      /*0x08*/
    U32              Status;           /**< Status of download */    /*0x0C*/
    U32              Reserved[6];      /**< Reserved */              /*0x10*/

}HALI_LOG_ENTRY_FW_DOWNLOAD_INFO,*PTR_HALI_LOG_ENTRY_FW_DOWNLOAD_INFO;

/* Trace structures */
/** The base trace entry header, which goes at the top of every trace entry */
typedef struct _HALI_TRACE_ENTRY_HEADER
{
    /** Union for dword or byte wise access */
    union
    {
        /** Trace entry header */
        struct _HALI_TRACE_ENTRY_HEADER_BYTES
        {
            U16 StringIndex;          /**< String index */
            U8  Subsystem;            /**< Subsystem */
            U8  NumArguments;         /**< Number of arguments */
        } Bytes;

        U32 Dword;                    /**< Dword access to trace entry header */
    } u;
} HALI_TRACE_ENTRY_HEADER, *PTR_HALI_TRACE_ENTRY_HEADER;

/** The size of a trace entry header in dwords */
#define TRACE_HEADER_DWORDS     (1)

/* Trace structures */
/** A trace entry with zero parameters */
typedef struct _HALI_TRACE_ENTRY_0
{
    HALI_TRACE_ENTRY_HEADER Header;      /**< Trace header */
} HALI_TRACE_ENTRY_0, *PTR_HALI_TRACE_ENTRY_0;

/** A trace entry with one parameter */
typedef struct _HALI_TRACE_ENTRY_1
{
    HALI_TRACE_ENTRY_HEADER Header;      /**< Trace header */
    U32 Parameter0;                      /**< First parameter */
} HALI_TRACE_ENTRY_1, *PTR_HALI_TRACE_ENTRY_1;

/** A trace entry with two parameters */
typedef struct _HALI_TRACE_ENTRY_2
{
    HALI_TRACE_ENTRY_HEADER Header;      /**< Trace header */
    U32 Parameter0;                      /**< First parameter */
    U32 Parameter1;                      /**< Second parameter */
} HALI_TRACE_ENTRY_2, *PTR_HALI_TRACE_ENTRY_2;

/** A trace entry with three parameters */
typedef struct _HALI_TRACE_ENTRY_3
{
    HALI_TRACE_ENTRY_HEADER Header;      /**< Trace header */
    U32 Parameter0;                      /**< First parameter */
    U32 Parameter1;                      /**< Second parameter */
    U32 Parameter2;                      /**< Third parameter */
} HALI_TRACE_ENTRY_3, *PTR_HALI_TRACE_ENTRY_3;

/** A trace entry with four parameters */
typedef struct _HALI_TRACE_ENTRY_4
{
    HALI_TRACE_ENTRY_HEADER Header;      /**< Trace header */
    U32 Parameter0;                      /**< First parameter */
    U32 Parameter1;                      /**< Second parameter */
    U32 Parameter2;                      /**< Third parameter */
    U32 Parameter3;                      /**< Fourth parameter */
} HALI_TRACE_ENTRY_4, *PTR_HALI_TRACE_ENTRY_4;

/*
 * The string that will be appended to the decoded trace log to indicate that
 * there is no new traces were generated while the request was progressing.
 */
#define END_OF_DECODED_TRACE_STRING   "End of trace log.\n\r"
#define TRACE_BUFFER_OVERFLOW_WARNING_STRING   "Trace buffer overflow occured while copying.\n\r"

/*
 * Defines for the trace severity level.
 */
#define HALI_TRACE_SEVERITY_DEBUG           (0)          /**< Debug severity level */
#define HALI_TRACE_SEVERITY_INFO            (1)          /**< Info severity level */
#define HALI_TRACE_SEVERITY_WARNING         (2)          /**< Warning severity level */
#define HALI_TRACE_SEVERITY_ERROR           (3)          /**< Error severity level */

/*
 * Trace subsystem definitions.  Must be contiguous because these are used as an
 * array index.
 */
#define HALI_PRINT_SUBSYS_HALI                  (0x00)    /**< HAL Trace subsystem */
#define HALI_PRINT_SUBSYS_FW_CORE               (0x01)    /**< FW core Trace subsystem */
#define HALI_PRINT_SUBSYS_SES                   (0x02)    /**< SES Trace subsystem */
#define HALI_PRINT_SUBSYS_PMG                   (0x03)    /**< PCIe Manager Trace subsystem */
#define HALI_PRINT_SUBSYS_OEM                   (0x04)    /**< OEM Trace subsystem */
#define HALI_PRINT_SUBSYS_TSTAMP                (0x05)    /**< Timestamp Trace subsystem */
#define HALI_PRINT_SUBSYS_BPL                   (0x06)    /**< Backplane subsystem */
#define HALI_PRINT_SUBSYS_PDI                   (0x07)    /**< PDI subsystem */
#define HALI_PRINT_SUBSYS_OOB                   (0x08)    /**< OOB subsystem */
#define HALI_PRINT_SUBSYS_OOBSHIM               (0x09)    /**< OOB shim subsystem */
#define HALI_PRINT_SUBSYS_SPI                   (0x0A)    /**< SPI Trace subsystem */
#define HALI_PRINT_SUBSYS_SECURITY              (0x0B)    /**< Security Trace subsystem */
#define HALI_PRINT_SUBSYS_SMM                   (0x0C)    /**< SMM Trace subsystem */
#define HALI_PRINT_SUBSYS_MAX                   (0x0D)    /**< Not a subsystem */

/** The max parameters per entry is used in several checks
 *  during pointer manipulation.
 */
#define HALI_TRACE_MAX_PARAMETERS_PER_ENTRY     (4)

/** Flags field for HALI_TRACE_BUFFER_HEADER */
typedef union _HALI_TRACE_BUFFER_HEADER_FLAGS
{
    /** Bitwise access to flags */
    struct _HALI_TRACE_BUFFER_HEADER_FLAGS_BITS
    {
        U32 Reserved:31;             /**< [30:0] Reserved */
        U32 StringsIncluded:1;       /**< Strings included flag */
    } bits;
    U32 Dword;                       /**< Dword access to flags */
} HALI_TRACE_BUFFER_HEADER_FLAGS, *PTR_HALI_TRACE_BUFFER_HEADER_FLAGS;

/** The trace buffer header, which is returned to a host application */
typedef struct _HALI_TRACE_BUFFER_HEADER
{
    U32 TraceVersion;                       /**< Trace version */
    U32 TraceLength;                        /**< Trace length */
    HALI_TRACE_BUFFER_HEADER_FLAGS Flags;   /**< Trace buffer header flags */
    U32 TraceEmbStringsLength;              /**< Trace embedded string length */
} HALI_TRACE_BUFFER_HEADER, *PTR_HALI_TRACE_BUFFER_HEADER;

#define HALI_TBH_TRACE_VERSION_0001             (0x00000001)

/** The header for each embedded strings image */
typedef struct _HALI_TRACE_BUFFER_STRINGS_IMAGE
{
    U8  SubSystem;             /**< Subsystem */
    U8  Reserved00;            /**< Reserved */
    U16 NumStrings;            /**< Number of strings */
    U32 StringLength;          /**< String length */
    U32 TraceMask;             /**< Trace mask */
    U32 Reserved0C;            /**< Reserved */
    U8  StringData[1];         /**< String data */
} HALI_TRACE_BUFFER_STRINGS_IMAGE, *PTR_HALI_TRACE_BUFFER_STRINGS_IMAGE;

/** Shutdown Callback Data */
typedef struct _HALI_SHUTDOWN_CALLBACK_DATA
{
    SYS_RESET_TYPE  ResetType;      /**< Reset Type */
} HALI_SHUTDOWN_CALLBACK_DATA, *PTR_HALI_SHUTDOWN_CALLBACK_DATA;

/** Shutdown Callback Opaque Handle returned to caller */
typedef void* HALI_SHUTDOWN_CB_HNDL;

/** FwActivate Callback Data */
typedef struct _HALI_FW_ACTIVATE_CALLBACK_DATA
{
    U16 FwFeatureType;      /**< FwFeatureType is an out parameter to get the Fw Feature Type populated by the callback */
} HALI_FW_ACTIVATE_CALLBACK_DATA, *PTR_HALI_FW_ACTIVATE_CALLBACK_DATA;

/** FwActivate Callback Opaque Handle returned to caller */
typedef void* HALI_FW_ACTIVATE_CB_HNDL;

/** Link Reset Callback Data */
typedef struct _HALI_LINK_RESET_CALLBACK_DATA
{
    U16     Port;                   /**< Downstream port number */
    U8      LinkResetTaskStatus;    /**< Out parameter for the link reset task status populated by the callback */
} HALI_LINK_RESET_CALLBACK_DATA, *PTR_HALI_LINK_RESET_CALLBACK_DATA;

/** Link Reset Callback Opaque Handle returned to caller */
typedef void* HALI_LINK_RESET_CB_HNDL;

/*
 * HALI Health Global Variables
 */

/* Fault Debug Variables */
extern U32  gDebugFaultCode;        /* Used for debugging to save the fault code */
extern U32  gDebugFaultReturnAddr;  /* Used for debugging to save the link register */
extern BOOL gDebugResetChip;        /* Used to allow a chip reset in the debugger */


/**
 * Signature/ prototype for watchdog handler function.
 */
typedef void (* PTR_HALI_WATCHDOG_CALLBACK_FN)( void );

/**
 * Signature/ prototype for hardware watchdog expiration handler function.
 */
typedef void (* PTR_HALI_HW_WATCHDOG_EXPIRATION_CALLBACK_FN)( void );

/**
 * Signature/ prototype for heartbeat handler function.
 */
typedef void (* PTR_HALI_HEARTBEAT_CALLBACK_FN)( BOOL );

/**
 * Signature/ prototype for add log handler function.
 */
typedef LOG_STATUS (* PTR_HALI_ADD_LOG_CALLBACK_FN)( void * );

/**
 * Signature/ prototype for read log entry function.
 */
typedef LOG_STATUS (* PTR_HALI_READ_LOG_ENTRY_CALLBACK_FN)
    ( void *, LOG_RECORD_SPECIFIER, U32);

/**
 * Signature/ prototype for clear log function.
 */
typedef LOG_STATUS (* PTR_HALI_CLEAR_LOG_CALLBACK_FN)( void );

/**
 * Signature/ prototype for get buffer parameters function.
 */
typedef BOOL (* PTR_HALI_LOG_GET_BUFFER_PARAMS_CALLBACK_FN)( PU32 );

/**
 * Signature/ prototype for copy buffer function.
 */
typedef BOOL (* PTR_HALI_LOG_COPY_BUFFER_CALLBACK_FN)( void *, U32, U32 );

/**
 * Signature/ prototype for store trace function.
 */
typedef BOOL (*PTR_HALI_TRACE_STORE_TRACE_CALLBACK_FN)( PU32, U32 );

/**
 * Signature/ prototype for clear trace function.
 */
typedef BOOL (*PTR_HALI_TRACE_CLEAR_TRACE_CALLBACK_FN)( void );

/**
 * Signature/ prototype for get trace buffer parameters function.
 */
typedef BOOL (*PTR_HALI_TRACE_GET_BUFFER_PARAMS_CALLBACK_FN)( PU32, BOOL );

/**
 * Signature/ prototype for get trace entry count function.
 */
typedef U32 (*PTR_HALI_TRACE_GET_ENTRY_COUNT_CALLBACK_FN)( void );

/**
 * Signature/ prototype for copy buffer parameters function.
 */
typedef BOOL (*PTR_HALI_TRACE_COPY_BUFFER_CALLBACK_FN)( void *, U32, U32, BOOL );

/**
 * Signature/ prototype for get trace decode buffer parameters function.
 */
typedef BOOL (*PTR_HALI_TRACE_DECODE_GET_BUFFER_PARAMS_CALLBACK_FN)( PU32 );

/**
 * Signature/ prototype for trace decode read validate Handler function.
 */
typedef BOOL (* PTR_HALI_TRACE_DECODE_READ_VALIDATE_CALLBACK_FN)( U32, U32 );

/**
 * Signature/ prototype for trace decode copy buffer function.
 */
typedef BOOL (*PTR_HALI_TRACE_DECODE_COPY_BUFFER_CALLBACK_FN)( void *, U32, U32 );

/**
 * Signature/ prototype for  trace decode read end handler function.
 */
typedef BOOL (* PTR_HALI_TRACE_DECODE_READ_END_CALLBACK_FN)( void );

/**
 * Signature/ prototype for log decode read end handler function.
 */
typedef BOOL (* PTR_HALI_LOG_DECODE_READ_END_CALLBACK_FN)( void );

/**
 * Signature/ prototype for log decode read validate Handler function.
 */
typedef BOOL (* PTR_HALI_LOG_DECODE_READ_VALIDATE_CALLBACK_FN)( U32, U32 );

/**
 * Signature/ prototype for get buffer parameters function.
 */
typedef BOOL (* PTR_HALI_LOG_DECODE_GET_BUFFER_PARAMS_CALLBACK_FN)( PU32 );

/**
 * Signature/ prototype for log decode buffer read function.
 */
typedef BOOL (* PTR_HALI_LOG_DECODE_COPY_BUFFER_CALLBACK_FN)( void *, U32, U32 );


/*
 * hali Health Function Prototypes
 */


/* haliAssert() generates a fault in the debug build and trace in the release
 * build.
 */
#if DEBUG

/* Fault if the Assert condition is FALSE */
#define haliAssert( Test, Fault )   if( !(Test) ) fwFault( Fault );

#else

/**
 *
 * @Name:   haliTraceAssert()
 *
 * @Description:  This function traces file name, line number, fault code
 *                       passed to it on assertion failure.
 *
 * @param FileName - NULL terminated string having name of file in which
 *                   assertion failed.
 * @param LineNumber - Line number at which assertion failed.
 * @param FaultCode - Fault code passed for the failed assertion.
 *
 * @note It is called from haliAssert() macro to trace assertion failure in
 *       non DEBUG builds. It was added to provide an abstraction for usage
 *       of hal specific macros which are not available to other modules which
 *       use haliAssert().
 *
 *****************************************************************************/
void haliTraceAssert(char *FileName, U32 LineNumber, U32 FaultCode);



/** Trace if the Assert condition is #FALSE in non DEBUG builds */
#define haliAssert( Test, Fault )                                            \
if( !(Test) )                                                                \
{                                                                            \
    haliTraceAssert(__MODULE__, __LINE__, Fault);                            \
}

#endif


/**
 *
 * @Name:   haliHardReset()
 *
 * @Description: The function will perform a hardware reset of the chip.
 *      The firmware will be started from the start-of-day and all memory will
 *      be re-initialized.
 *
 * @note    This  function does not return.
 *
 *****************************************************************************/
void haliHardReset( void );


/**
 *
 * @Name:   haliWatchdogReset()
 *
 * @Description: The function will perform a requested reset type on the switch.
 *               This is to be utilized for any purpose requiring a Chip reset.
 *
 * @param ResetType - Type of Reset to perform:
 *             SYS_RESET_TYPE_WATCHDOG_CPU_RESET:
 *                 Not to be used as CPU reset is deprecated from Atlas2 onwards
 *             SYS_RESET_TYPE_WATCHDOG_SYS_RESET:
 *                 Set 'Chip Reset TimeOut value' to 1 & spin
 *             if 'SYS_RESET_TYPE_TEST' set-
 *               SYS_RESET_TYPE_WATCHDOG_SYS_RESET:
 *                 Allow 'Chip Reset TimeOut' by setting CPU Reset time to Max
 *
 * @retVal SYS_RESET_TYPE_WATCHDOG_CPU_RESET - If CPU reset is requested which
 *                                             is not supported
 * @retVal SYS_RESET_TYPE_WATCHDOG_SYS_RESET - If 'SYS_RESET_TYPE_TEST' is set
 *                                             but the timer is not enabled
 * @retVal SYS_RESET_TYPE_TEST - If a supported resetType is requested with
 *                               'SYS_RESET_TYPE_TEST' set
 *
 * @note    Function has multiple returns.
 * @note    For a success case, this function will not return.
 *
 *****************************************************************************/
SYS_RESET_TYPE haliWatchdogReset( SYS_RESET_TYPE ResetType );


/**
 *
 * @Name:   haliForceWatchdogReset()
 *
 * @Description: The function will perform a watchdog driven
 *             reset. This is to be utilitized for any purpose requiring an
 *             ARM reset.
 *
 * @note    This  function does not return.
 *
 *****************************************************************************/
void haliForceWatchdogReset( void );


/**
 *
 * @Name:   haliDelayUSecInit()
 *
 * @Description: Initialize the microseconds delay function
 *
 */
void haliDelayUSecInit( void );


/**
 *
 * @Name:   haliDelayUSec()
 *
 * @Description: Spin for the designated number of microseconds
 *
 * @note: Interrupts are not disabled by the delay function and therefore
 *        if it is called with interrupt enabled, then interrupts are
 *        processed and this may result in a longer than expected delay.
 *
 *        Interrupt should be disabled prior to calling for any time
 *        critical short delays. Disabling interrupts for a delay may
 *        result in undesired firmware behavior.
 *
 * @param USec  Required delay in number of microseconds.
 */
void haliDelayUSec( U32 Usec );


/**
 *
 * @Name:   haliWatchdogThreadInit()
 *
 * @Description: This function initializes the watchdog thread.  It will auto
 *               start halWatchdogThread().
 *
 * @param   ArmResetEnable - Enable an Arm reset on watchdog expiration.
 * @param   ChipResetEnable - Enable a chip reset on watchdog expiration.
 * @param   SwTimerExpiration - The number of seconds until the SW timer expires
 * @param   ArmResetTimerExpiration - The number of seconds until the ARM
 *                              reset timer expires. Must be longer than the
 *                              SwTimerExpiration.
 * @param   ChipResetTimerExpiration - The number of seconds until the chip
 *                              reset timer expires.  Must be longer than
 *                              ArmResetTimerExpiration.
 * @param   ThreadPriority - The thread priority for the watchdog thread.
 * @param   PreemptionThreshold -The thread preemption threshold for the
 *                              watchdog thread.
 *
 *****************************************************************************/
void haliWatchdogThreadInit( U8 ArmResetEnable,
                             U8 ChipResetEnable,
                             U8 SwTimerExpiration,
                             U8 ArmResetTimerExpiration,
                             U8 ChipResetTimerExpiration,
                             U32 ThreadPriority,
                             U32 PreemptionThreshold );


/**
 *
 * @Name:   haliWatchdogRegisterCallback()
 *
 * @Description: This function is the registration for the Watchdog callback.
 *
 * @param PtrCallbackFn - The function to call on watchdog expiration.
 * @param PtrHwCallbackFn - The function to call on HW watchdog expiration -
 *                          typically NULL.
 *
 *****************************************************************************/
void haliWatchdogRegisterCallback(
    PTR_HALI_WATCHDOG_CALLBACK_FN PtrCallbackFn,
    PTR_HALI_HW_WATCHDOG_EXPIRATION_CALLBACK_FN PtrHwCallbackFn);


/**
 *
 * @Name:   haliWatchdogDisable()
 *
 * @Description: Disable the FW watchdog.  This will disable the HW watchdog,
 *               the SW timer, and the low priority thread.
 *
 * @note   This function disables the heartbeat since that runs in the low
 *          priority watchdog thread.
 *
 *****************************************************************************/
void haliWatchdogDisable( void );


/**
 * @Name:   haliWatchdogTimerRestart()
 *
 * @Description: Reset the current watchdog tick counter by writing to the
 *               WatchdogStatus register. This indicates that the ARM is
 *               still alive and executing instructions.
 *
 * @note:   This operation is normally performed by the halWatchdogOversight()
 *          timer function. This function is used in special cases (such as by
 *          the issueFwFault() function) when the oversight thread may not be
 *          running yet we do not want a hardware watchdog timeout to occur.
 *****************************************​************************************/
 void haliWatchdogTimerRestart( void );


/**
 *
 * @Name:   haliHeartbeatRegister()
 *
 * @Description: Register heartbeat LED. The heartbeat LED will be used to
 *      blink the health of the chip. In case of a fault the heartbeat LED will
 *      be used to blink the fault error code.
 *
 * @param   GpioNum - The GPIO pin to use for the heartbeat
 *                    or HALI_MFG_CONFIG_HEALTH_HB_GPIO_NONE to disable
 *
 * @note    This function only supports the setting of a single heartbeat LED.
 *          The specified pin will be set to output and turned off.
 *
 *****************************************************************************/
void haliHeartbeatRegister( HALI_GPIO_PIN GpioNum );


/**
 *
 * @Name:   haliHeartbeatInit()
 *
 * @Description: This function initializes the hardware's heartbeat.  The
 *               function sets a recurring timer that causes
 *               halHeartbeatToggle() to be called.
 *
 * @param   HeartbeatToggleMs - The number of milliseconds to use as a toggle
 *                              period
 *
 * @note A value of 0 for HeartbeatToggleMs disables heartbeat toggling.
 *
 *****************************************************************************/
void haliHeartbeatInit( U16 HeartbeatToggleMs );


/**
 *
 * @Name:   haliHeartbeatRegisterCallback()
 *
 * @Description: This function registers a callback for heartbeat.  When a
 *               heartbeat fires, this function will be called with a parameter
 *               that indicates whether to turn the heartbeat on (#TRUE) or off
 *               (#FALSE).
 *
 * @param   PtrCallbackFn - The Heartbeat callback function to register
 *
 *****************************************************************************/
void haliHeartbeatRegisterCallback(PTR_HALI_HEARTBEAT_CALLBACK_FN PtrCallbackFn);


/**
 *
 * @Name:   haliHeartbeatIsEnabled()
 *
 * @Description: This function returns whether or not a heartbeat is enabled.
 *               The goal of the function is to allow a fault handler in the
 *               OEM platform to determine whether or not to flash the LED on
 *               fault.
 *
 * @retval  #TRUE - The heartbeat is enabled
 * @retval  #FALSE - The heartbeat is not enabled
 *
 *****************************************************************************/
BOOL haliHeartbeatIsEnabled( void );


/**
 *
 * @Name:   haliHeartbeatTurnLEDOn()
 *
 * @Description: This function turns the heartbeat LED on.
 *
 * @note   This function is safe to call even if the heartbeat is disabled.
 *
 *****************************************************************************/
void haliHeartbeatTurnLEDOn( void );


/**
 *
 * @Name:   haliHeartbeatTurnLEDOff()
 *
 * @Description: This function turns the heartbeat LED off.
 *
 * @note   This function is safe to call even if the heartbeat is disabled.
 *
 *****************************************************************************/
void haliHeartbeatTurnLEDOff( void );


/**
 *
 * @Name:   haliLogRegisterCallbacks()
 *
 * @Description: This function is the registration function for all five of
 *               the log callbacks.  Each parameter must be used for logging
 *               to be enabled correctly.  The function also creates a mutex
 *               to guard the logs against simultaneous access.
 *
 * @param   PtrAddLogCallback - AddLogEntry callback
 * @param   PtrReadLogEntryCallback - ReadLogEntry callback
 * @param   PtrClearLogCallback - ClearLog callback
 * @param   PtrLogGetBufferParamsCallback - GetBufferParameters callback
 * @param   PtrLogCopyBufferCallback - CopyBuffer callback
 *
 * @note   Any of the parameters may be left NULL to disable that callback.
 *         The function should only be called once, and the caller is
 *         responsible for ensuring that this is the case.
 *         This function has multiple returns.
 *
 *****************************************************************************/
void haliLogRegisterCallbacks(
    PTR_HALI_ADD_LOG_CALLBACK_FN                PtrAddLogCallback,
    PTR_HALI_READ_LOG_ENTRY_CALLBACK_FN         PtrReadLogEntryCallback,
    PTR_HALI_CLEAR_LOG_CALLBACK_FN              PtrClearLogCallback,
    PTR_HALI_LOG_GET_BUFFER_PARAMS_CALLBACK_FN  PtrLogGetBufferParamsCallback,
    PTR_HALI_LOG_COPY_BUFFER_CALLBACK_FN        PtrLogCopyBufferCallback );


/**
 *
 * @Name:   haliLogAddEntry()
 *
 * @Description: This function is the entry point for adding a log entry.  The
 *               function adds the timestamp to the log entry header.
 *
 * @param   PtrLogEntry - A pointer to a log entry structure to be logged.  The
 *                        size must be equal to sizeof(HALI_LOG_ENTRY_NONE).
 *
 * @return #LOG_STATUS - Returned from oemLogAddEntryHandler()
 *
 * @note   This function will call an OEM callback.
 *
 *****************************************************************************/
LOG_STATUS haliLogAddEntry( void *PtrLogEntry );


/**
 *
 * @Name:   haliLogReadEntry()
 *
 * @Description: This function is the entry point for reading log entries.  The
 *               log entry can be specified or relative.
 *
 * @param   PtrLogEntry - A pointer to a log entry structure to be filled in
 * @param   LogEntrySpec - Specifies how to look up the log entry.  The
 *              first specifier means the oldest entry, while last means the
 *              most recently added log.
 * @param   LogSequenceNumber - Specifies the log entry to get.  Used
 *              with the log entry specs of specified and next.
 *
 * @return #LOG_STATUS - Returned from oemLogReadEntryHandler()
 *
 * @note   This function will call an OEM handler called
 *          oemLogReadEntryHandler() in the default implementation.
 *
 *****************************************************************************/
LOG_STATUS haliLogReadEntry( void *PtrLogEntry,
                             LOG_RECORD_SPECIFIER LogEntrySpec,
                             U32 LogSequenceNumber );


/**
 *
 * @Name:   haliLogClearLogs()
 *
 * @Description: This function is the entry point for clearing the logs.
 *
 * @return #LOG_STATUS - Returned from oemLogClearHandler()
 *
 * @note   This function will call an OEM handler called
 *          oemLogClearHandler() in the default implementation.
 *
 *****************************************************************************/
LOG_STATUS haliLogClearLogs( void );


/**
 *
 * @Name:   haliLogGetBufferParameters()
 *
 * @Description: This function is the entry point for reading parameters about
 *               the logs.  This is used to set up the transfer of the log
 *               contents via SCSI READ BUFFER.
 *
 * @retval #TRUE   Success
 *
 * @retval #FALSE  Failure
 *
 * @param   PtrBufferSize - Pointer to a variable that receives the size of the
 *                          log buffer.
 *
 * @note   This function will call an OEM handler called
 *          oemLogGetBufferParamHandler() in the default implementation.
 *
 *****************************************************************************/
BOOL haliLogGetBufferParameters( PU32 PtrBufferSize );


/**
 *
 * @Name:   haliLogCopyBuffer()
 *
 * @Description: This function is the entry point for copying the logs.  This
 *               is used to set up the transfer of the log contents via SCSI
 *               READ BUFFER.
 *
 * @param   PtrDestinationBuffer - The buffer into which the logs are copied
 * @param   Offset - The offset in the logs from which to start the copy
 * @param   Size - The length of the logs to copy
 *
 * @retval #TRUE   Success
 *
 * @retval #FALSE  Failure
 *
 * @note   This function will call an OEM handler called
 *          oemLogCopyBufferHandler() in the default implementation.
 *
 *****************************************************************************/
BOOL haliLogCopyBuffer( void *PtrDestinationBuffer,
                        U32 Offset, U32 Size);


/**
 *
 * @Name:   haliLogCreateEntry()
 *
 * @Description: This function initializes a log entry.  The resulting log
 *               structure will have a log entry header filled out with as
 *               much data as can be added at this point.
 *
 * @param   PtrLogEntry - A pointer to a log entry structure to be initialized.
 * @param   LogEntryQualifier - Log entry qualifier.
 *
 * @retval #TRUE - Sucessfully filled in the structure
 * @retval #FALSE - Failed to fill in the structure
 *
 * @note   Allocate a log structure before calling this function.  This is a
 *         worker function that is typically called from another worker,
 *         such as haliLogCreateStringLogEntry().
 * @note   This function has multiple returns
 *
 *****************************************************************************/
BOOL haliLogCreateEntry( void *PtrLogEntry,
                         U16 LogEntryQualifier );


/**
 *
 * @Name:   haliLogCreateBootLogEntry()
 *
 * @Description: This function initializes a boot log entry.  It will
 *               initialize the log header and the log data header.
 *
 * @param   PtrBootEntry - A pointer to a log entry structure to be
 *                         initialized.
 * @param   Locale - The HALI_LOG_LOCALE_XXX argument for the calling
 *                   location
 * @param   LogClass - The HALI_LOG_CLASS_XXX argument that specifies the
 *                     severity of the log.
 * @param   BootCause - The reason for the restart
 * @param   FwMajor - Fw version Info
 * @param   FwMinor - Fw version Info
 * @param   FwUnit - Fw version Info
 * @param   FwDev - Fw version Info
 *
 * @retval #TRUE - Sucessfully filled in the structure
 *
 * @retval #FALSE - Failed to fill in the structure
 *
 * @note   Allocate a log structure before calling this function.
 * @note   This function has multiple returns
 *
 *****************************************************************************/
BOOL haliLogCreateBootLogEntry( PTR_HALI_LOG_ENTRY_BOOT_CAUSE PtrBootEntry,
                                U16 Locale,
                                S8 LogClass,
                                U8 BootCause,
                                U8 FwMajor,
                                U8 FwMinor,
                                U8 FwUnit,
                                U8 FwDev );


/**
 *
 * @Name:   haliLogCreateStringLogEntry()
 *
 * @Description: This function initializes a string log entry.  It will
 *               initialize the log header and the log data header.
 *
 * @param   PtrStringEntry - A pointer to a log entry structure to be initialized.
 * @param   Locale - The HALI_LOG_LOCALE_XXX argument for the calling
 *                   location
 * @param   LogClass - The HALI_LOG_CLASS_XXX argument that specifies the
 *                     severity of the log.
 * @param   LogString - The string to add to the log
 *
 * @retval #TRUE - Sucessfully filled in the structure
 * @retval #FALSE - Failed to fill in the structure
 *
 * @note   Allocate a log structure before calling this function.
 * @note   This function has multiple returns.
 *
 *****************************************************************************/
BOOL haliLogCreateStringLogEntry( PTR_HALI_LOG_ENTRY_STRING PtrStringEntry,
                                  U16 Locale,
                                  S8 LogClass,
                                  char *LogString );


/**
 *
 * @Name:   haliTraceRegisterCallbacks()
 *
 * @Description: This function is the registration function for all of
 *               the trace callbacks.  Each parameter must be used for
 *               tracing to be enabled correctly.
 *
 * @param   PtrTraceStoreCallback - TraceStore callback, which is responsible
 *                                for storing the trace data in the OEM
 *                                storage area
 * @param   PtrTraceGetBufferParamsCallback - TraceGetBufferParams callback,
 *                                          which will return the buffer size
 *                                          parameter
 * @param   PtrTraceCopyBufferCallback - TraceCopyBuffer callback, which will
 *                                     copy the trace buffer to a buffer for
 *                                     return to the CLI or the host
 * @param   PtrTraceClearCallbackFunc - callback to clear the
 *                                    trace buffer.
 *
 * @param   PtrTraceGetEntryCountCallback - TraceGetEntryCount callback, which
 *                                        will return the number of non
 *                                        timestamp trace entries in the
 *                                        buffer.
 *
 *****************************************************************************/
void haliTraceRegisterCallbacks(
    PTR_HALI_TRACE_STORE_TRACE_CALLBACK_FN PtrTraceStoreCallback,
    PTR_HALI_TRACE_GET_BUFFER_PARAMS_CALLBACK_FN PtrTraceGetBufferParamsCallback,
    PTR_HALI_TRACE_COPY_BUFFER_CALLBACK_FN PtrTraceCopyBufferCallback,
    PTR_HALI_TRACE_CLEAR_TRACE_CALLBACK_FN  PtrTraceClearCallbackFunc,
    PTR_HALI_TRACE_GET_ENTRY_COUNT_CALLBACK_FN PtrTraceGetEntryCountCallback );


/**
 *
 * @Name:   haliTraceDecodeBufferRegisterCallbacks()
 *
 * @Description: This function is the registration function for all of the
 *               trace decode buffer callbacks.
 *
 * @param   PtrTraceDecodeGetBufferParamsCallback - Get params size callback
 * @param   PtrTraceDecodeReadValidateCallback - Read buffer request validate callback
 * @param   PtrTraceDecodeCopyBufferCallback - Decoded trace buffer read callback
 * @param   PtrTraceDecodeReadEndCallback - Read End callback
 *
 *****************************************************************************/
void haliTraceDecodeBufferRegisterCallbacks(
    PTR_HALI_TRACE_DECODE_GET_BUFFER_PARAMS_CALLBACK_FN PtrTraceDecodeGetBufferParamsCallback,
    PTR_HALI_TRACE_DECODE_READ_VALIDATE_CALLBACK_FN PtrTraceDecodeReadValidateCallback,
    PTR_HALI_TRACE_DECODE_COPY_BUFFER_CALLBACK_FN PtrTraceDecodeCopyBufferCallback,
    PTR_HALI_TRACE_DECODE_READ_END_CALLBACK_FN PtrTraceDecodeReadEndCallback );


/**
 *
 * @Name:   haliTraceInitializeTracing()
 *
 * @Description: This function initializes structures for the tracing
 *               functionality.  It creates a trace mutex.
 *
 * @param SeverityThreshold - The configured severity threshold
 * @param CompressThreshold - The configured count to write compressed message
 *
 * @retval #TRUE - Sucessfully created the mutex or it was already created
 * @retval #FALSE - Failed to create the mutex
 *
 *****************************************************************************/
BOOL haliTraceInitializeTracing( U8 SeverityThreshold, U8 CompressThreshold );


/**
 *
 * @Name:   haliTraceGetSeverityThreshold()
 *
 * @Description: This function returns the current severity threshold.
 *
 * @return The current severity threshold
 *
 *****************************************************************************/
U8 haliTraceGetSeverityThreshold( void );


/**
 *
 * @Name:   haliTraceSetSeverityThreshold()
 *
 * @Description: This function sets the severity threshold for the tracing
 *               functionality.
 *
 * @param SeverityThreshold - The configured severity threshold
 *
 *****************************************************************************/
void haliTraceSetSeverityThreshold( U8 SeverityThreshold );


/**
 *
 * @Name:   haliTracePrint0()
 *
 * @Description: This function is the entry point for creating a trace with
 *               no parameters.
 *
 * @param SeverityLevel - The severity level of the trace entry
 * @param TraceMask - The mask for the trace entry
 * @param Subsystem - The subsystem that generated the print
 * @param StringIndex - The string index for the trace entry
 *
 * @note Tracing macros should call this function - it should not be
 *        called directly.
 *
 *****************************************************************************/
void haliTracePrint0( U8 SeverityLevel, U32 TraceMask, U8 Subsystem,
                      U16 StringIndex );


/**
 *
 * @Name:   haliTracePrint1()
 *
 * @Description: This function is the entry point for creating a trace with
 *               one parameter.
 *
 * @param SeverityLevel - The severity level of the trace entry
 * @param TraceMask - The mask for the trace entry
 * @param Subsystem - The subsystem that generated the print
 * @param StringIndex - The string index for the trace entry
 * @param Parameter0 - The first parameter for the trace entry
 *
 * @note Tracing macros should call this function - it should not be
 *        called directly.
 *
 *****************************************************************************/
void haliTracePrint1( U8 SeverityLevel, U32 TraceMask, U8 Subsystem,
                      U16 StringIndex, U32 Parameter0 );


/**
 *
 * @Name:   haliTracePrint2()
 *
 * @Description: This function is the entry point for creating a trace with
 *               two parameters.
 *
 * @param SeverityLevel - The severity level of the trace entry
 * @param TraceMask - The mask for the trace entry
 * @param Subsystem - The subsystem that generated the print
 * @param StringIndex - The string index for the trace entry
 * @param Parameter0 - The first parameter for the trace entry
 * @param Parameter1 - The second parameter for the trace entry
 *
 * @note Tracing macros should call this function - it should not be
 *        called directly.
 *
 *****************************************************************************/
void haliTracePrint2( U8 SeverityLevel, U32 TraceMask, U8 Subsystem,
                      U16 StringIndex, U32 Parameter0, U32 Parameter1 );


/**
 *
 * @Name:   haliTracePrint3()
 *
 * @Description: This function is the entry point for creating a trace with
 *               three parameters.
 *
 * @param SeverityLevel - The severity level of the trace entry
 * @param TraceMask - The mask for the trace entry
 * @param Subsystem - The subsystem that generated the print
 * @param StringIndex - The string index for the trace entry
 * @param Parameter0 - The first parameter for the trace entry
 * @param Parameter1 - The second parameter for the trace entry
 * @param Parameter2 - The third parameter for the trace entry
 *
 * @note Tracing macros should call this function - it should not be
 *        called directly.
 *
 *****************************************************************************/
void haliTracePrint3( U8 SeverityLevel, U32 TraceMask, U8 Subsystem,
                      U16 StringIndex, U32 Parameter0, U32 Parameter1,
                      U32 Parameter2 );


/**
 *
 * @Name:   haliTracePrint4()
 *
 * @Description: This function is the entry point for creating a trace with
 *               four parameters.
 *
 * @param SeverityLevel - The severity level of the trace entry
 * @param TraceMask - The mask for the trace entry
 * @param Subsystem - The subsystem that generated the print
 * @param StringIndex - The string index for the trace entry
 * @param Parameter0 - The first parameter for the trace entry
 * @param Parameter1 - The second parameter for the trace entry
 * @param Parameter2 - The third parameter for the trace entry
 * @param Parameter3 - The fourth parameter for the trace entry
 *
 * @note Tracing macros should call this function - it should not be
 *        called directly.
 *
 *****************************************************************************/
void haliTracePrint4( U8 SeverityLevel, U32 TraceMask, U8 Subsystem,
                      U16 StringIndex, U32 Parameter0, U32 Parameter1,
                      U32 Parameter2, U32 Parameter3 );


/**
 *
 * @Name:   haliTraceGetBufferParameters()
 *
 * @Description: This function calls the registered callback for the get
 *               buffer parameters operation.
 *
 * @param PtrBufferSize - Returns the number of bytes in the trace buffer,
 *                        rounded up to a 32-bit boundary if necessary.
 * @param DataOnly - #TRUE = Give params only for the trace data, #FALSE = also
 *                 include the header and strings
 *
 * @retval #TRUE - Sucessfully calculated the buffer size.
 *
 * @retval #FALSE - Failed to calculate the buffer size.
 *
 *****************************************************************************/
BOOL haliTraceGetBufferParameters( PU32 PtrBufferSize, BOOL DataOnly );


/**
 *
 * @Name:   haliTraceGetEntryCount()
 *
 * @Description: This function calls the registered callback for the get
 *               the number of non timestamp trace entries in the buffer.
 *
 * @return U32 - The number of non timestamp trace entries in the buffer.
 *
 *****************************************************************************/
U32 haliTraceGetEntryCount( void );


/**
 *
 * @Name:   haliTraceCopyBuffer()
 *
 * @Description: This function calls the registered callback for the copy
 *               buffer operation.
 *
 * @param PtrBuffer - Holds the return data
 * @param Offset - The offset within the trace buffer from which to start
 * @param Size - The size of PtrBuffer
 * @param DataOnly - #TRUE = Copy on the trace data, #FALSE = also copy the
 *                 header and strings
 *
 * @retval  #TRUE - Sucessfully copied the trace.
 *
 * @retval  #FALSE - Failed to copy the trace.
 *
 * @note This function needs to be used with haliTraceGetTraceBufferLock() and
 *      haliTraceReleaseTraceBufferLock() in order to protect access to the
 *      buffer.  For a reader, the buffer can become meaningless if it is
 *      written during a read.
 * @note This function has multiple returns.
 *
 *****************************************************************************/
BOOL haliTraceCopyBuffer( void *PtrBuffer, U32 Offset,
                          U32 Size, BOOL DataOnly );


/**
 *
 * @Name:   haliTraceGetTraceBufferLock()
 *
 * @Description: This function locks the trace buffer for copy buffer operation.
 *               No trace is added till the lock is released by
 *               haliTraceReleaseTraceBufferLock().
 *
 * @retval  #TRUE - Successfully claimed the trace buffer.
 *
 * @retval  #FALSE - Failed to claim the trace buffer.
 *
 * @note This function is only for use with haliTraceCopyBuffer(), other
 *        haliTraceXXX functions will claim the buffer on their own.  This is
 *        used because a copy buffer operation will likely be broken up, so
 *        this will prevent the trace from changing during the copy
 *        operation. The caller must call haliTraceReleaseTraceBufferLock() to
 *        release the buffer, otherwise the trace will be non-functional.
 *
 *****************************************************************************/
BOOL haliTraceGetTraceBufferLock( void );


/**
 *
 * @Name:   haliTraceReleaseTraceBufferLock()
 *
 * @Description: This function releases the trace buffer lock.  It is used to
 *               unlock trace access after a copy buffer operation.
 *
 * @note This function is only for use with haliTraceCopyBuffer(), other
 *        haliTraceXXX functions will claim the buffer on their own. The caller
 *        must call this API after haliTraceGetTraceBufferLock() to release the
 *        buffer, otherwise the trace will be non-functional.
 *
 *****************************************************************************/
void haliTraceReleaseTraceBufferLock( void );


/**
 *
 * @Name:   haliTraceGetCaptureState()
 *
 * @Description: This function returns the current state of trace capture.
 *
 * @retval  #HALI_TRACE_CAPTURE_WRAP_PAUSE - If trace capture is
 *          paused and in wrap mode.
 *
 * @retval  #HALI_TRACE_CAPTURE_WRAP_RUNNING - If trace capture
 *          is running in wrap mode.
 *
 * @retval  #HALI_TRACE_CAPTURE_NOWRAP_PAUSE - If trace capture
 *          is paused and in no wrap mode.
 *
 * @retval  #HALI_TRACE_CAPTURE_NOWRAP_RUNNING - If trace
 *          capture is running in no wrap mode.
 *
 * @note If using this function in conjunction with haliTraceSetCaptureState
 *       to change the mode or state then user needs to disable interrupts
 *       prior to calling this routine and enable interrupts after return from
 *       haliTraceSetCaptureState(). Since interrupts are disabled the calls
 *       to both routines should be in close proximity(e.g. disable interrupts/
 *       get state/ modify state/ set state/ enable interrupts).
 *
 *****************************************************************************/
HALI_TRACE_CAPTURE haliTraceGetCaptureState( void );


/**
 *
 * @Name:   haliTraceSetCaptureState()
 *
 * @Description: This function sets the current state of trace capture. This
 *               activity is also added in logs.
 *
 * @param TraceCaptureState - #HALI_TRACE_CAPTURE_WRAP_PAUSE =
 *                            Pause trace capture and set wrap
 *                            mode.
 *                          - #HALI_TRACE_CAPTURE_WRAP_RUNNING =
 *                            Restart trace capture with wrap
 *                            mode.
 *                          - #HALI_TRACE_CAPTURE_NOWRAP_PAUSE =
 *                            Pause trace capture and set no
 *                            wrap mode.
 *                          - #HALI_TRACE_CAPTURE_NOWRAP_RUNNING
 *                            = Restart trace capture and set no
 *                            wrap mode.
 *
 * @retval #TRUE - Successfully updated the state of trace capture.
 *
 * @retval #FALSE - Failed to update the state of trace capture.
 *
 *****************************************************************************/
BOOL haliTraceSetCaptureState( HALI_TRACE_CAPTURE TraceCaptureState );


/**
 *
 * @Name:   haliTraceUpdateTraceMask()
 *
 * @Description: This function sets the trace mask for a subsystem.
 *
 * @param Subsystem - The subsystem for which to change the mask
 * @param TraceMask - The new trace mask
 *
 *****************************************************************************/
void haliTraceUpdateTraceMask( U8 Subsystem, U32 TraceMask );


/**
 *
 * @Name:   haliTraceGetTraceMask()
 *
 * @Description: This function gets the trace mask for a subsystem.
 *
 * @param Subsystem - The subsystem for which to read the mask
 *
 * @return The current trace mask.  0 indicates an error finding the
 *        subsystem.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
U32 haliTraceGetTraceMask( U8 Subsystem );


/**
 *
 * @Name:   haliTraceUpdateTimestamp()
 *
 * @Description: This function sets the trace timestamp flag.
 *
 * @param TimestampEnabled - The new value for the TraceTimestamp flag
 *
 *****************************************************************************/
void haliTraceUpdateTimestamp( BOOL TimestampEnabled );


/**
 *
 * @Name:   haliTraceGetTimestamp()
 *
 * @Description: This function gets the trace timestamp flag.
 *
 * @return The value of the TraceTimestamp flag
 *
 *****************************************************************************/
BOOL haliTraceGetTimestamp( void );


/**

 *
 * @Name:   haliTraceClearTrace()
 *
 * @Description: This function can be used to call the oem
 *             callback to clear the trace buffer.
 *
 * @retval  #TRUE - Sucessfully added the trace.
 *
 * @retval  #FALSE - Failed to add the trace.
 *
 *
 *****************************************************************************/
BOOL haliTraceClearTrace( void );


/**
 *
 * @Name:   haliTraceGetBufferFull()
 *
 * @Description: This function shall get the state of whether
 *             the trace buffer is full while in nowrap mode.
 *
 * @retval  TRUE - Trace buffer is full
 * @retval  FALSE - Trace buffer is not full.
 *
 * @note This function returns FALSE if called in wrap mode.
 *
 *****************************************************************************/
BOOL haliTraceGetBufferFull( void );


/**
 *
 * @Name:   haliTraceSetBufferFull()
 *
 * @Description: This function shall set the state of whether
 *             the trace buffer is full.
 *
 * @param   BufferFull - TRUE = Buffer is full. Illegal if in wrap mode.
 *                              Illegal request will be ignored.
 *                       FALSE = Buffer not full or in Wrap Mode
 *
 * @note    This routine is used in conjunction with wrap/nowrap feature of
 *          trace capture.
 *
 *
 *****************************************************************************/
void haliTraceSetBufferFull( BOOL BufferFull );


/**
 *
 * @Name:   haliTraceDecodeGetBufferParameters()
 *
 * @Description: This function calls the registered callback for the get
 *               buffer parameters operation.
 *
 * @param PtrBufferSize - Returns the number of bytes in the decoded trace buffer.
 *
 * @retval #TRUE - Sucessfully calculated the buffer size.
 * @retval #FALSE - Failed to calculate the buffer size.
 *
 *****************************************************************************/
BOOL haliTraceDecodeGetBufferParameters( PU32 PtrBufferSize );


/**
 *
 * @Name:   haliTraceDecodeBufferReadValidate()
 *
 * @Description: This function is used to perform offset and size validation
 *               for read operation specific to trace decode buffer in context
 *               of rwBuffer ReadValidate. It will prepare the context ready
 *               for read operation.
 *
 * @param Offset - The offset within the trace decode buffer from
 *                 which to start
 * @param Size - The size of requested data.
 *
 * @retval #TRUE - Validation and context preparation for read
 *                 operation successful.
 * @retval #FALSE - validation and context preparation for read opeartion not
 *                  successful
 *
 *****************************************************************************/
BOOL haliTraceDecodeBufferReadValidate( U32 Offset, U32 Size );


/**
 *
 * @Name:   haliTraceDecodeBufferRead()
 *
 * @Description: This function is used to perform read operation specific to
 *               decode buffer in context of rwBuffer Read. It will perform the
 *               read operation for given size from the trace decode buffer
 *               read context.
 *
 * @param PtrBuffer - Holds the return data
 * @param Offset - Offset within the decoded trace buffer
 * @param Size - The size of PtrBuffer
 *

 * @retval #TRUE - Sucessfully copied trace decode data.
 * @retval #FALSE - Failed to copy the trace decode data.
 *
 * @note haliTraceDecodeBufferReadValidate must be called first to prepare the
 *       context ready for the read buffer operation.
 *
 *****************************************************************************/
BOOL haliTraceDecodeBufferRead( void * PtrBuffer, U32 Offset, U32 Size );


/**
 *
 * @Name:   haliTraceDecodeBufferReadEnd()
 *
 * @Description: This function is used to perform read end operation specific
 *               to trace decode buffer in context of rwBuffer ReadEnd.
 *
 * @retval #TRUE - Cleanup for read operation successful.
 * @retval #FALSE - cleanup for read operation not successful.
 *
 *****************************************************************************/
BOOL haliTraceDecodeBufferReadEnd( void );


/**
 *
 * @Name:   haliHealthGetMaxTraceStrings()
 *
 * @Description:  This function allows caller to know count of
 *             max HALI trace strings.
 *
 * @return  Max number of HALI trace strings.
 *
 *
 *****************************************************************************/
U32 haliHealthGetMaxTraceStrings( void );


/**
 *
 * @Name:   haliHealthGetMaxTraceTimeStampStrings()
 *
 * @Description:  This function allows caller to know count of
 *             max HALI trace timestamp strings.
 *
 * @return  #U32 - Max number of HALI trace timestamp strings.
 *
 *
 *****************************************************************************/
U32 haliHealthGetMaxTraceTimeStampStrings( void );


/**
 *
 * @Name:   haliHealthGetTraceString()
 *
 * @Description:  This function allows caller to get HALI trace
 *             string for given string index.
 *
 * @param  StringIndex - trace string index.
 *
 * @return  Pointer to trace string for given
 *          string index.
 *
 *
 *****************************************************************************/
char * haliHealthGetTraceString( U16 StringIndex );


/**
 *
 * @Name:   haliHealthGetTraceTimeStampString()
 *
 * @Description:  This function allows caller to get HALI trace
 *             timestamp string for given string index.
 *
 * @param  StringIndex - trace string index.
 *
 * @return  char * - Pointer to trace string for given
 *          string index.
 *
 *
 *****************************************************************************/
char * haliHealthGetTraceTimeStampString( U16 StringIndex );


/**
 *
 * @Name:   haliHealthCreateTimeStampString()
 *
 * @Description:  This function analyzes a timestamp value and depending on
 *                the value either returns a string representing a system
 *                clock value or an uptime value (DDHHMMSSmsec).
 *                Ex/ System Clock value:  Sun Jan 01 2012 00:00:14:298
 *                Ex/ Uptime value: 44:12:32:16:375
 *
 * @param  TimeStamp (IN) - A value in milliseconds representing the
 *                          uptime of the number of milliseconds since the Unix
 *                          epoch.
 * @param  DateStr (OUT) - A formatted string (caller allocated)
 *
 *****************************************************************************/
void haliHealthCreateTimeStampString( U64 TimeStamp, char *DateStr );


/**
 *
 * @Name:   haliLogDecodeBufferRegisterCallbacks()
 *
 * @Description: This function is the registration function for all five of
 *               the log decode callbacks.
 *
 * @param   PtrReadValidateCallback - Read Validate callback
 * @param   PtrReadCallback - Copybuffer callback
 * @param   PtrReadEndCallback - Read End callback
 * @param   PtrGetBufferParamsCallback - PtrGetBufferParamsCallback callback
 *
 *
 *****************************************************************************/
void haliLogDecodeBufferRegisterCallbacks(
    PTR_HALI_LOG_DECODE_READ_VALIDATE_CALLBACK_FN PtrReadValidateCallback,
    PTR_HALI_LOG_DECODE_COPY_BUFFER_CALLBACK_FN PtrReadCallback,
    PTR_HALI_LOG_DECODE_READ_END_CALLBACK_FN PtrReadEndCallback,
    PTR_HALI_LOG_DECODE_GET_BUFFER_PARAMS_CALLBACK_FN PtrGetBufferParamsCallback
    );


/**
 *
 * @Name:   haliLogDecodeBufferReadEnd()
 *
 * @Description: This function is used to perform read end operation specific to
 *             log decode buffer in context of rwBuffer ReadEnd.
 *
 * @retval #TRUE - Cleanup for read operation successful.
 *
 * @retval #FALSE - cleanup for read operation not successful.
 *
 * @Note    It will release the mutex acquired by ReadValidate.
 *
 *****************************************************************************/
BOOL haliLogDecodeBufferReadEnd( void );


/**
 *
 * @Name:   haliLogDecodeBufferReadValidate()
 *
 * @Description: This function is used to perform offset and
 *             size validation for read operation specific to log decode buffer
 *             in context of rwBuffer ReadValidate. It will prepare the context
 *             ready for read operation.
 *
 * @param Offset - The offset within the log decode buffer from
 *               which to start
 * @param Size - The size of requested data.
 *
 * @retval #TRUE - Validation and context preparation for read
 *           operation successful.
 * @retval #FALSE - validation and context preparation for read opeartion not
 *         successful
 *
 * @Note  Log Mutex will be acquired in this Operation which
 *        will be released in haliLogDecodeBufferReadEnd
 *        if validation is successful.
 *        This function has multiple returns
 *
 *****************************************************************************/
BOOL haliLogDecodeBufferReadValidate( U32 Offset, U32 Size );


/**
 *
 * @Name:   haliLogDecodeBufferRead()
 *
 * @Description: This function is used to perform read operation specific to log
 *             decode buffer in context of rwBuffer Read. It will perform the
 *             read operation for given offset and size.
 *
 * @param PtrBuffer - Holds the return data
 * @param Offset - The offset within the log decode buffer from
 *               which to start
 * @param Size - The size of PtrBuffer
 *

 * @retval #TRUE - Sucessfully copied log decode data.
 *
 * @retval #FALSE - Failed to copy the log decode data.
 *
 * @note haliLogDecodeBufferReadValidate must be called first to prepare the
 *       context ready for SCSI read buffer operation. This will also ensure
 *       that the log mutex is held during the buffer copy operation.
 *       This function has multiple returns
 *
 *****************************************************************************/
BOOL haliLogDecodeBufferRead( void * PtrBuffer, U32 Offset, U32 Size );


/**
 *
 * @Name:   haliLogDecodeGetBufferParameters()
 *
 * @Description: This function is the entry point for reading parameters about
 *               the logs.  This is used to set up the transfer of the log
 *               contents via SCSI READ BUFFER.
 *
 * @param   PtrBufferSize - Pointer to a variable that receives
 *                          the size of the log buffer.
 *
 * @retval #TRUE - Succeeded to give the size of buffer.
 *
 * @retval #FALSE - Failed to give the size of buffer.
 *
 *
 *****************************************************************************/
BOOL haliLogDecodeGetBufferParameters( PU32 PtrBufferSize );


/**
 *
 * @Name:   haliCoreDumpGenerate()
 *
 * @Description:  This function will collect the necessary data for generating
 *                a coredump image and write it to persistent storage.
 *                Storage initialization is performed by a call to oemCoreDumpInit()
 *                and each section of the coredump image is written via a call to
 *                oemCoreDumpSectionWriteHandler().
 *
 * @param  Source - The identify of the invoker of this API.
 * @param  PtrRegfile - A pointer to a REGFILE struct containing
 *                      the execution context to store in the
 *                      coredump image.
 *
 * @return HALI_COREDUMP_STATUS - Success or a failure status.
 *
 *****************************************************************************/
HALI_COREDUMP_STATUS haliCoreDumpGenerate( HALI_COREDUMP_SOURCE Source,
                                           REGFILE *PtrRegfile );


/**
 *
 * @Name:   haliCoreDumpInit()
 *
 * @Description:  This function performs any start of day initialization of the
 *                coredump feature.
 *
 * @param  CoreDumpConfig - The coredump configuration options
 *                          including whether to enable coredump
 *                          generation for fatal firmware events
 *                          or not.
 *
 *****************************************************************************/
void haliCoreDumpInit( HALI_MFG_CONFIG_HEALTH_COREDUMP_CONFIG CoreDumpConfig );


/**
 *
 * @Name:   haliCoreDumpIsEnabled()
 *
 * @Description:  This function indicates whether coredump generation is enabled
 *                for fatal firmare events (it has no effect on direct calls to
 *                haliCoreDumpGenerate).
 *
 * @return TRUE or FALSE.
 *
 *****************************************************************************/
BOOL haliCoreDumpIsEnabled( void );


/**
 *
 * @Name:   haliCoreDumpSetEnable()
 *
 * @Description:  This function changes whether coredump generation is enabled
 *                for fatal firmare events (it has no effect on direct calls to
 *                haliCoreDumpGenerate which is always available for use).
 *
 * @param  Enabled - If set to TRUE then coredumps will be generated for fatal
 *                   firmware events.  If set to FALSE then coredumps will not
 *                   be automatically generated.  Manual generation via the
 *                   CLI command or invoking the haliCoreDumpGenerate() API
 *                   will still be available regardless of this setting.
 *
 *****************************************************************************/
void haliCoreDumpSetEnable( BOOL Enabled );


/**
 *
 * @Name:   haliCoreDumpCalculateSectionChecksum()
 *
 * @Description:  This API will read a coredump image section and calculate
 *                the byte checksum.
 *
 * @param  SectionOffset - The offset in the coredump image to
 *                         the start of the section.
 *
 * @return U8 - The byte checksum for the section.
 *
 *****************************************************************************/
U8 haliCoreDumpCalculateSectionChecksum( U32 SectionOffset );


/**
 *
 * @Name:   haliShutdownRegisterCallback()
 *
 * @Description: This function is the registration function for a module to register
 *               a callback function that should be called prior to executing the reset
 *
 * @param   PtrShutdownCallbackFn - callback function
 * @param   PtrCallbackHandle - Pointer to Handle returned for unregistering in future
 *
 * @retval  FALSE - Failed to register callback
 * @retval  TRUE  - Successful to register callback
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
BOOL haliShutdownRegisterCallback( PTR_HALI_LIST_CALLBACK_FUNC PtrShutdownCallbackFn,
                                   HALI_SHUTDOWN_CB_HNDL *PtrCallbackHandle );


/**
 *
 * @Name:   haliShutdownUnregisterCallback()
 *
 * @Description: This function is the un-register function for a module to remove
 *               a callback function from the shutdown callback list
 *
 * @param   PtrCallbackHandle - Handle returned during registration
 *
 * @retval  FALSE - Failed to unregister callback
 * @retval  TRUE  - Successful to unregister callback
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
BOOL haliShutdownUnregisterCallback( HALI_SHUTDOWN_CB_HNDL PtrCallbackHandle );


/**
 *
 * @Name:   haliFwActivateRegisterCallback()
 *
 * @Description: This function is the registration function for a module to register
 *               a callback function that should be called after receiving FW Activate command
 *
 * @param   PtrFwActivateCallbackFn - callback function
 * @param   PtrCallbackHandle - Pointer to Handle returned for unregistering in future
 *
 * @retval  FALSE - Failed to register callback
 * @retval  TRUE  - Successful to register callback
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
BOOL haliFwActivateRegisterCallback( PTR_HALI_LIST_CALLBACK_FUNC PtrFwActivateCallbackFn,
                                     HALI_FW_ACTIVATE_CB_HNDL *PtrCallbackHandle );


/**
 *
 * @Name:   haliFwActivateUnregisterCallback()
 *
 * @Description: This function is the un-register function for a module to remove
 *               a callback function from the FwActivate callback list
 *
 * @param   PtrCallbackHandle - Handle returned during registration
 *
 * @retval  FALSE - Failed to unregister callback
 * @retval  TRUE  - Successful to unregister callback
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
BOOL haliFwActivateUnregisterCallback( HALI_FW_ACTIVATE_CB_HNDL PtrCallbackHandle );


/**
 *
 * @Name:   haliFwActiveReceivedNotify()
 *
 * @Description: This function notifies HAL on receiving FW Activate command
 *
 * @return  TRUE if it's ok to continue with the ACTIVATE or FALSE if not ok
 *
 *****************************************************************************/
BOOL haliFwActiveReceivedNotify( void );


/**
 *
 * @Name:   haliWatchdogScheduleReset()
 *
 * @Description:  This routine will schedule Watchdog reset after delay
 *
 * @param  DelayBeforeResetMs - The delay before calling Watchdog reset
 *
 * @return HALI_OS_STATUS - Success or a failure status.
 *
 *****************************************************************************/
HALI_OS_STATUS haliWatchdogScheduleReset( U32 DelayBeforeResetMs );


/**
 *
 * @Name:   haliWatchdogScheduleDeferredReset()
 *
 * @Description: This routine will schedule deferred switch reset
 *               after a delay
 *
 * @param  DelayBeforeResetMs - The delay before calling reset
 * @param  ResetType - Reset type that needs to be issued
 *
 * @note: If an Invalid Reset Type is given by user, this function will
 *        schedule a watchdog CPU reset.
 *
 *****************************************************************************/
void haliWatchdogScheduleDeferredReset( U32 DelayBeforeResetMs, U8 ResetType );


/**
 *
 * @Name:   haliLinkResetCallbackRegister()
 *
 * @Description: This function registers a callback for DS port link reset.
 *
 * @param   PtrCallbackFn - Callback function
 * @param   PtrCallbackHandle - Pointer to Handle returned for de-registering
 *                              in future.
 *
 * @retval  FALSE - Failed to register callback
 * @retval  TRUE  - Successful to register callback
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
BOOL haliLinkResetCallbackRegister( PTR_HALI_LIST_CALLBACK_FUNC PtrCallbackFn,
                                    HALI_LINK_RESET_CB_HNDL *PtrCallbackHandle );

/**
 *
 * @Name:   haliLinkResetCallbackDeregister()
 *
 * @Description: This function will de-register the callback by removing
 *               callback function from the link reset callback list
 *
 * @param   LinkResetCbHandle - Handle returned during registration
 *
 * @retval  FALSE - Failed to de-register callback
 * @retval  TRUE  - Successful to de-register callback
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
BOOL haliLinkResetCallbackDeregister( HALI_LINK_RESET_CB_HNDL LinkResetCbHandle );


/**
 *
 * @Name:   haliLinkResetForPort()
 *
 * @Description: This function calls the registered link reset callback
 *               and notifies HAL the status of link reset task.
 *
 * @param   Port - Downstream port
 *
 * @return  Status of link reset task
 *
 *****************************************************************************/
U8 haliLinkResetForPort( U16 Port );


/**
 *
 * @Name:   haliCoreDumpBufferGet()
 *
 * @Description: The function returns the pointer to the coredump buffer
 *
 * @return The pointer to coredump buffer
 *
 *****************************************************************************/
U8 * haliCoreDumpBufferGet( void );

/**
 *
 * @Name:   haliGetCoreDumpMutex()
 *
 * @Description: This function acquires the coredump mutex
 *
 * @return The status of mutex acquire
 *
 *****************************************************************************/
HALI_OS_STATUS haliGetCoreDumpMutex( void );

/**
 *
 * @Name:   haliGetCoreDumpMutex()
 *
 * @Description: This function releases the coredump mutex
 *
 * @return The status of mutex release
 *
 *****************************************************************************/
HALI_OS_STATUS haliPutCoreDumpMutex( void );

/**
 *
 * @Name: haliGetExecutionContext()
 *
 * @Description: Get the current execution context
 *
 * @retval HALI_EXECUTION_CONTEXT_LOADER - Firmware is currently executing in the
 *                                         context of the bootloader
 * @retval HALI_EXECUTION_CONTEXT_INIT   - Firmware is currently executing in the
 *                                         initialization context. This could be
 *                                         anywhere between the start of main()
 *                                         function till the start of ThreadX
 *                                         scheduling loop.
 * @retval HALI_EXECUTION_CONTEXT_THREAD - Firmware is currently executing in the
 *                                         context of a thread
 * @retval HALI_EXECUTION_CONTEXT_ISR    - Firmware is currently executing in the
 *                                         context of an interrupt
 *
 ******************************************************************************/
HALI_EXECUTION_CONTEXT haliGetExecutionContext( void );


/**
 *
 * @Name:   haliTraceBufferDecodeEntryGet()
 *
 * @Description:   This function reads a valid trace from the trace buffer,
 *                 decodes it and stores it into the context.
 *
 * @param ReadFromHead - Indicates whether the caller want to start reading
 *                       from head of tracebuffer or from the context already
 *                       created.
 *
 * @return TRUE - If a valid trace was found and is decoded successfully into
 *                the context.
 *         FALSE - If no valid trace was found or there was a error.
 *
 *****************************************************************************/
BOOL haliTraceBufferDecodeEntryGet( BOOL ReadFromHead );


/**
 *
 * @Name:   haliTraceDecodeGetBufferSize()
 *
 * @Description:   This function calculates the size of the decoded trace
 *
 * @param   PtrBufferSize - Pointer to a variable that receives the size of the
 *                          decoded trace buffer
 *
 * @return TRUE - If the decoded trace buffer size is calculated successfully
 *         FALSE - If there was some error
 *
 *****************************************************************************/
BOOL haliTraceDecodeGetBufferSize( PU32 PtrBufferSize );

/** @} */

#endif /* _HALI_HEALTH_H */

