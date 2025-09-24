/***************************************************************************
 *                                                                         *
 *  (c) 2009-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  fwHealth.h
 *          Title:  OEM Firmware Fault Codes
 *     Programmer:  Brett Henning
 *  Creation Date:  February 24, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  07/23/24  VPK   DCSG01763267: CSET DCSG01753232: Added a new field named
 *                                DecodedTraceBufferSize to the structure
 *                                FW_HEALTH_TRACE_DECODE_COPY_CONTEXT and also
 *                                updated the arguments of the function
 *                                oemTraceDecodeBufferRead
 *  07/10/24  KS    DCSG01743932: Add glocal struct for time change checking
 *  01/05/24  SYI   DCSG01621168: Modify oemTraceModifyTimeStamp return status
 *  12/04/23  VPK   DCSG01609760: Added field IsEndOfBufferReached in
 *                                _FW_HEALTH_TRACE_DECODE_COPY_CONTEXT and Changed
 *                                CurrentTraceChunkSize to U32 type from U16.
 *  11/20/23  HN    DCSG01486735: Add prototype to update the system timestamp when clock skew is detected
 *  10/23/23  VPK   DCSG01549181: Added OEM callback functions for decoded trace
 *                                log support. Also added declaration for related
 *                                structure _FW_HEALTH_TRACE_DECODE_COPY_CONTEXT.
 *  05/04/22  SS    DCSG01191891: Add helper function to get the minimum host
 *                                diag buffer size required
 *  01/12/22  AD    DCSG01075653: Add helper function to trigger the copy of
 *                                previously stored traces to host diag buffer
 *  10/25/21  AD    DCSG00920238: Added helper functions to enable host
 *                                diagnostic buffer support in Atlas 2
 *  04/19/21  SAN   DCSG00951127: CSET DCSG00305997: Remove now unused function
 *                                fwCoreDumpGetLibRevs()
 *  06/12/20  VP    DCSG00242320: Add a state to track run-time disable
 *  02/14/19  PU    PEXSW-929: Added Prototype for fwLogIsEnabled()
 *  08/09/17  BP    SCGCQ01040984: Removed deprecated haliFault macro.
 *  06/27/17  BP    SCGCQ01316723: Added TraceSliceSize.
 *  04/10/17  BP    SCGCQ01318556: Updated function name prefixes.
 *  03/31/17  BP    SCGCQ01289320: Added thread for diag buffers.
 *  09/13/16  BP    SCGCQ00897915: Added functions to support diag buffers.
 *  08/24/16  BP    SCGCQ00929832: Added oemLogAddEntryMpiEvent().
 *  04/19/16  BP    SCGCQ01051249: Cleaned up Doxygen tags.
 *  04/15/16  BP    SCGCQ01040175: Declared logFlashInitializeRegion static
 *                  to ensure appropriate use of access functions.
 *  12/03/14  AKS   SCGCQ00772508: Added function prototype for stack
 *                  overflow callback.
 *  11/10/14  JM    SCGCQ00776824: Added example OEM section definition and
 *                  oemCoreDumpBuildCustomSection() prototype.
 *  10/07/14  GF    SCGCQ00767180: Added logIsEntryValid() and
 *                  logIsEntryEmpty() prototypes.
 *  09/12/14  KAM   SCGCQ00720764: Added coredump OEM handler prototypes.
 *  08/11/14  SVN   SCGCQ00738753: Copyright header updated.
 *  07/25/14  JAS   SCGCQ00703571: Removed unused code for non flash based
 *                  logging.
 *  07/09/14  JAS   SCGCQ00721421: oemTraceStoreTrace() comment updated to
 *                  indicate that it can store multiple traces at once.
 *  05/20/14  JAS   SCGCQ00629127: Modified trace APIs to support tracking
 *                  the number of non timestamp trace entries in the buffer
 *                  and added APIs to return that number.
 *  03/12/14  JM    SCGCQ00613755: Changed prototype for traceAdvanceOneEntry()
 *                  to now return BOOL. Support for stop trace when buffer full.
 *  03/17/11  MPB   SCGCQ00184422(CCReview) Updated header comment in
 *                  function fwHealthGetTraceSubsystemString().
 *  08/06/10  VCP   Add macro to Update sprintf with snprintf, SCGCQ00144397.
 *  06/10/10  VCP   Update context info structue of decode log buffer,
 *                  SCGCQ00143005.
 *  05/15/10  VCP   Add APIs for CLI -TRace separation, SCGCQ00131488
 *  05/14/10  VCP   Add support for log decode 0xEA buffer Id.
 *  12/07/09  VCP   Remove support for snapshot
 *  11/15/09  VCP   SCGCQ00106352 - offset support for trace buffer
 *  10/30/09  VCP   Add support for snapshot enhancement.
 *  09/23/09  VP    SCGCQ00099243 - Fixed to handle regerase scenario; added API
 *                  oemLogCheckFlashRegionStatus()
 *  08/18/09  JPS   SCGCQ00084736 - Add functions to support clearing of
 *                                 trace buffers.
 *  07/06/09  JPS   Fix for CQ 84200: showlogs command not displaying
 *                  entries correctly.
 *  06/29/09  BJH   Added support for trace CopyBuffer with header and
 *                  strings
 *  06/01/09  BJH   Add flag to indicate trace not initialized.
 *  04/01/09  BJH   Add support for flash based logs
 *  02/24/09  BJH   Initial version
 *
 * Description
 * ------------
 *  This file contains firmware fault code and health definitions and
 *  initialization.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _FW_HEALTH_H
#define _FW_HEALTH_H

/** @addtogroup fwHealth
 *  @{ */

/**
 * OEM firmware fault codes. The fault code is limited to 16 bits.
 *
 *  The following structure allows fault codes to be assigned for OEMs.  These
 *  fault codes are used when calling fwFault().  There are several important
 *  rules with fault codes:
 *  1.  All fault codes must be unique.  Each fault code should only be used
 *      once - this allows faults to be traced to a single line of code.
 *  2.  Avoid the ranges of 0x0000 - 0xBFFF and 0xFFF0-0xFFFF.  These are
 *      reserved for the core firmware (LSI).  OEMs should use the range of
 *      0xC000 - 0xFFEF.
 *  3.  Make fault names descriptive (helps in debug).
 *  4.  Set the function oemFaultHandler() to be appropriate to your needs.
 */
#define OEM_FAULT_MINIMUM                   (0xC000)

/* All OEM fault codes should be in this range. */

#define OEM_FAULT_MAXIMUM                   (0xFFEF)

/** Log display Level */
#define FW_DECODE_HEX 0
#define FW_DECODE_NORMAL 1
#define FW_DECODE_DETAIL 2

#define MAX_LOG_ENTRY_DECODE_SIZE       1024
/* End OEM Fault codes */

/* Firmware fault record structures */
/**
 * Stores information on the state of the firmware at the time of the fault.
 */
typedef struct _FW_STATE_INFO
{
    U16         FaultCode;
    U16         Reserved;
    U32         ReturnPointer;
    char        CallingModule[24];
    U32         CallingLine;
} FW_STATE_INFO, *PTR_FW_STATE_INFO;

/**
 * Stores a small stack trace at the time of fault.
 */
typedef struct _FW_STACK_TRACE
{
    U8          StackTrace[36];
} FW_STACK_TRACE, *PTR_FW_STACK_TRACE;

/**
 * Record that is generated in the function issueFwFault().
 */
typedef struct _FW_FAULT_RECORD
{
    FW_STATE_INFO       FwState;
    FW_STACK_TRACE      StackTrace;
} FW_FAULT_RECORD, *PTR_FW_FAULT_RECORD;

#define FW_FAULT_QUEUE_MGMT_FLAG_LOG_EMPTY              (1)

#define FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_1            (0)
#define FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_2            (1)

#define FW_FAULT_QUEUE_MGMT_FLAG_LOGS_INITIALIZED       (1)

#define EMPTY_CURRENT_LOG_SEQUENCE                      (0xFFFF)
/**
 * Health global variables.  Used to hold settings.
 */
typedef struct _FW_FAULT_LG_QUEUE_MGMT_FLAGS
{
    union
    {
        struct _FW_FAULT_LG_QUEUE_MGMT_FLAGS_BITS
        {
            U16 LogEmpty:1;
            U16 CurrentMemRegion:1;
            U16 Reserved2:1;
            U16 Enabled:1;
            U16 LogsInitialized:1;
            U16 Reserved5:11;
            S8  LogThreshold;
            /* The type of memory used for the log: 2=flash, other=disabled. */
            U8  LogMemoryType;
        } Bits;
        U32 Dword;
    } u;
} FW_FAULT_LG_QUEUE_MGMT_FLAGS, *PTR_FW_FAULT_LG_QUEUE_MGMT_FLAGS;

typedef struct _FW_FAULT_LG_REGION_POINTERS
{
    PTR_HALI_LOG_ENTRY_NONE PtrRegionBase;
    PTR_HALI_LOG_ENTRY_NONE PtrRegionEnd;
} FW_FAULT_LG_REGION_POINTERS, *PTR_FW_FAULT_LG_REGION_POINTERS;

typedef struct _FW_FAULT_LOCAL_GLOBALS
{
    /* The queue pointers are all of type HALI_LOG_ENTRY_NONE, which is the
     * "generic" log structure.
     */
    PTR_HALI_LOG_ENTRY_NONE PtrLogHead;
    PTR_HALI_LOG_ENTRY_NONE PtrLogTail;

    /* Memory region pointers */
    FW_FAULT_LG_REGION_POINTERS PtrRegionPointers[2];

    /* Stores flags used to manage the queue(s). */
    FW_FAULT_LG_QUEUE_MGMT_FLAGS QueueMgmtFlags;
    /* The current value (highest recorded) of the log sequence. */
    U16     CurrentLogSequence;
    /* The max number of entries that the log is configured to hold */
    U16     MaxLogEntries;

    BOOL    TraceInitialized;

    /* Pointers and values for Trace Queue Management. */
    PU32    PtrTraceHead;            /**< Points to the oldest trace entry */
    PU32    PtrTraceTail;            /**< Points just after the last added trace entry */
    PU32    PtrLastDiagBufferUpdate; /**< Points just after the last copied entry */
    U32     TraceSliceSize;          /**< When trace buffer slice is filled, diagBuffs update */

    /* Pointers to the memory region. */
    PU32    PtrTraceRegionBase;      /**< Points to beginning of trace region */
    PU32    PtrTraceRegionEnd;       /**< Points just after end of trace region */

    /* The current number of non timestamp trace entries in the buffer */
    U32     TraceEntryCount;

    /* Wait event flags for coordinating with diagnostic buffer update thread */
    HALI_OS_HANDLE DiagBuffWaitEvent;
} FW_FAULT_LOCAL_GLOBALS, *PTR_FW_FAULT_LOCAL_GLOBALS;

/* Stack size for the diag buff update thread */
#define TRACE_DIAGBUFF_THREAD_STACK_SZ              (2048)

/* Event flags for the diagnostic buffer update thread */
/* DiagBuff event: A trace has been added */
#define TRACE_DIAGBUFF_EVENT_UPDATE                 (1<<0)
/* DiagBuff event: PtrTraceTail wrapped PtrLastDiagBufferUpdate */
#define TRACE_DIAGBUFF_EVENT_WRAPPED                (1<<1)
/* DiagBuff event: The trace buffer has been cleared */
#define TRACE_DIAGBUFF_EVENT_CLEAR                  (1<<2)

/* Signature that is stored at the top of each log region */
#define FW_HEALTH_LOG_FRH_SIGNATURE                 (0xBBC0FFEE)
/* Version marker for the flash region header */
#define FW_HEALTH_LOG_FRH_VERSION_0001              (0xFFFE)
/* Header size in bytes */
#define FW_HEALTH_LOG_FRH_HEADER_SIZE_0001          (0x0040)
/* Record size information */
#define FW_HEALTH_LOG_FRH_ENTRY_SIZE_0001           (0x0040)

#define FW_HEALTH_LOG_FRH_FLAG_CURRENT_REGION       (1)

/* struct for time sync details*/
typedef struct _FW_LAST_VALID_TIME_SYNC
{
    U64 TimeSyncExpiration; /** The time (ms since Unix Epoch) at which the last valid time sync expires*/
    U32 BlockingIssuerID;  /** The issuer of the last valid time sync command */
} FW_LAST_VALID_TIME_SYNC;

/* Global to track time sync information, checked before halOsSetSystemClock*/
extern FW_LAST_VALID_TIME_SYNC gLastValidTimeSync;

typedef struct _FW_HEALTH_LOG_FRH_FLAGS
{
    union
    {
        struct _FW_HEALTH_LOG_FRH_FLAGS_BITS
        {
            U32 CurrentRegion:1;
        } Bits;

        U32 Dword;
    } u;
} FW_HEALTH_LOG_FRH_FLAGS, *PTR_FW_HEALTH_LOG_FRH_FLAGS;

/** The definition of a oem defined section of a coredump
 *  image. This is an example. OEM should customize this
 *  structure for their own purposes.
 */
typedef struct _FW_COREDUMP_SECTION_OEM
{
    U8         OemField1;
    U8         OemField2;
    U8         OemField3;
    U8         OemField4;
} FW_COREDUMP_SECTION_OEM, *PTR_FW_COREDUMP_SECTION_OEM;

/**
 * This header is stored at the top of each log flash region.
 */
typedef struct _FW_HEALTH_LOG_FLASH_REGION_HEADER
{
    U32 Signature;
    /* Use a reserved field to round the header out to 64 bytes - an even
     * increment of the log entry size.
     */
    FW_HEALTH_LOG_FRH_FLAGS Flags;
    U16 HeaderVersion;
    U16 HeaderSize;
    U16 EntrySize;
    U16 ReservedWord;
    U32 Reserved[12];
} FW_HEALTH_LOG_FLASH_REGION_HEADER, *PTR_FW_HEALTH_LOG_FLASH_REGION_HEADER;

/** This structure stores the context of log decode buffer's
 *  read operation */
typedef struct _FW_HEALTH_LOG_DECODE_COPY_CONTEXT
{
    char *PtrCurrentDecodedEntry;
    HALI_LOG_ENTRY_NONE CurrentLogEntry;
    U32 IsDataAvailable;
    U16 CurrentEntryDecodeSize;
    U16 CurrentEntryOffsetToSend;
    BOOL IsLastEntryReached;


}FW_HEALTH_LOG_DECODE_COPY_CONTEXT, *PTR_FW_HEALTH_LOG_DECODE_COPY_CONTEXT;

/** This structure stores the context of trace decode buffer read operation */
typedef struct _FW_HEALTH_TRACE_DECODE_COPY_CONTEXT
{
    BOOL IsDataAvailable;                 /**< Flag to indicate whether the data is available
                                               to read in the context. */
    BOOL IsEndOfBufferReached;            /**< Indicates whether end of trace buffer is reached. */
    BOOL UpdateDecodeTraceReadContext;    /**< This flag indicate the Trace infrastructure to
                                               update this context when a new trace is added. */
    U8 CurrentDecodedTrace[HALI_COREDUMP_TRACLOG_DECODED_MAX_ENTRY_SIZE]; /**< Buffer to store
                                               one decoded trace message. */
    S32 OffsetOfNextChunk;                /**< This is the offset into the trace data buffer from
                                               which next chunk needs to be read. */
    U32 CurrentTraceChunkSize;            /**< This is the number of bytes of trace that is copied
                                               into temporary trace buffer pointed by
                                               PtrTempTraceBuffer. */
    U32 OffsetIntoTempBuffer;             /**< This is the offset into the temporary trace buffer
                                               where the decoding is progressing. */
    U16 CurrentEntryDecodeSize;           /**< This is the length of the decoded trace message in
                                               the buffer CurrentDecodedTrace in bytes. */
    U16 CurrentTraceDecodeOffsetToSend;   /**< The offset from which copying of decoded trace
                                               message will happen from CurrentDecodedTrace when
                                               the context is accessed next time. */
    U32 DecodedTraceBufferSize;           /**< The total number of bytes that need to be transferred
                                               to the requester */
    PU8 PtrTempTraceBuffer;               /**< The pointer that will hold the starting address
                                               of the temporary trace buffer. */
}FW_HEALTH_TRACE_DECODE_COPY_CONTEXT, *PTR_FW_HEALTH_TRACE_DECODE_COPY_CONTEXT;

/**
 *
 * @Name:   issueFwFault()
 *
 * @Description: This is the fault handler.  It should not be called directly,
 *               but via the fwFault() macro.  OEMs will change this function
 *               to fit their needs.
 *
 * @param FaultCode - HAL Fault code
 * @param ModuleName - The filename that called fault.
 * @param LineNumber - The line number in ModuleName that called fault.
 *
 * @note  The default version of this function contains the code used for the
 *        LSI eval card.  The code in here will output the fault code to the
 *        UART, flash the fault code twice on the heartbeat LED, and then reset
 *        the switch.
 *        This function does not return.
 *
 *****************************************************************************/
void issueFwFault(U32 FaultCode, char *ModuleName, int LineNumber);

/**
 *  @Name:  fwFault()
 *
 *  @Description:   Macro for redirecting fault calls.  Code should always call
 *                  fwFault() rather than issueFwFault().
 *
 *  @param  f - Fault code
 */
#define fwFault(f)      issueFwFault(f, __MODULE__, __LINE__)

/** Following Macro is used to perform validation on available
 *  buffer size for a given log entry.
 *  1. Check decode log size through snprintf and Assert if the
 *  available buffer size is less than or equal to decoded size.
 *  2. Update the decodeSize for given log entry.
 *  3. Update the remaining decode size for given log entry.
 *
 *  DecodeSize - Current Size of decode data for give log entry.
 *  PtrBuf  - Pointer to buffer where o/p of format string will
 *            be stored.
 *  SizeRemaining - maximum number of characters to prodcue
 *  through snprintf for given format string
 *  Format - Format string for snprintf.
 *
 */
#define LOGSNPRINTF(DecodeSize, PtrBuf, SizeRemaining, Format, ... )                    \
         {                                                                              \
             int logSize;                                                               \
             if( ( ( logSize = snprintf( PtrBuf, SizeRemaining, Format,                 \
                  __VA_ARGS__ ) ) > 1 ) && ( SizeRemaining > logSize ) )                \
              {                                                                         \
                  DecodeSize = MIN(logSize + DecodeSize, MAX_LOG_ENTRY_DECODE_SIZE);    \
                  SizeRemaining -= MIN(logSize, SizeRemaining);                         \
              }                                                                         \
              else                                                                      \
              {                                                                         \
                  haliAssert(FALSE, FAULT_CODE_BUG);                                    \
              }                                                                         \
         }


/**
 *
 * @Name:   oemLogInitialize()
 *
 * @Description: This function is the OEM entry point for initializing the log
 *               interface.  It initializes the memory region and registers the
 *               callbacks.
 *
 * @param   PtrHealthConfig - A pointer to the health mfg config page
 *
 *****************************************************************************/
void oemLogInitialize( PTR_HALI_MFG_CONFIG_HEALTH PtrHealthConfig );

/**
 *
 * @Name:   oemLogAddEntryHandler()
 *
 * @Description: This function is the OEM entry point for adding a log entry.
 *
 * @param   PtrLogEntry - A pointer to a log entry structure to be logged.
 *
 * @return  Status of the log write
 *
 * @note    This function should not be called directly.  Instead, call
 *          haliLogAddEntry().
 *          This function has multiple returns.
 *
 *****************************************************************************/
LOG_STATUS oemLogAddEntryHandler( void *PtrLogEntry );

/**
 *
 * @Name:   oemLogAddEntryMpiEvent()
 *
 * @Description: Sends log events to MPI IOCs.
 *
 * @param   PtrLogEntry - A pointer to a log entry structure to be logged.
 *
 * @note    This function should not be called directly.  Instead, call
 *          haliLogAddEntry().
 *
 *****************************************************************************/
void oemLogAddEntryMpiEvent( void *PtrLogEntry );

/**
 *
 * @Name:   oemLogReadEntryHandler()
 *
 * @Description: This function is the OEM entry point for reading log entries.
 *               The log entry can be specified or relative.
 *
 * @param   PtrLogEntry - A pointer to a log entry structure to be filled in
 * @param   LogEntrySpec - Specifies how to look up the log entry.  The first
 *              specifier means the oldest entry, while last means the most
 *              recently added log.
 * @param   LogSequenceNumber - Specifies the log entry to get.  Used with the
 *              log entry specs of specified and next.
 *
 * @return  Status of the log write
 *
 * @note    This function should not be called directly.  Instead, call
 *          haliLogReadEntry(). Function has multiple returns.
 *
 *****************************************************************************/
LOG_STATUS oemLogReadEntryHandler( void *PtrLogEntry,
                                   LOG_RECORD_SPECIFIER LogEntrySpec,
                                   U32 LogSequenceNumber );

/**
 *
 * @Name:   oemLogClearHandler()
 *
 * @Description: This function is the OEM entry point for clearing logs.
 *
 * @return  Status of the log write
 *
 * @note    This function should not be called directly.  Instead, call
 *          haliClearLogs().
 *
 *****************************************************************************/
LOG_STATUS oemLogClearHandler( void );

/**
 *
 * @Name:   oemLogGetBufferParamHandler()
 *
 * @Description: This function is the OEM entry point for getting the parameters
 *               of the FW buffer.  It returns the total size of the current
 *               buffer.
 *
 * @param   PtrBufferSize - Returns the size of the buffer which will be
 *                          returned in the READ BUFFER command.
 * @return  TRUE = Success
 *
 * @note    This function should not be called directly.  Instead, call
 *          haliLogGetBufferParameters().
 *
 *****************************************************************************/
BOOL oemLogGetBufferParamHandler( PU32 PtrBufferSize );

/**
 *
 * @Name:   oemLogCopyBufferHandler()
 *
 * @Description: This function is the OEM entry point for getting the parameters
 *               of the FW buffer.  It returns the total size of the current
 *               buffer.
 *
 * @param   PtrDestinationBuffer - The buffer into which to place the log data
 * @param   Offset - The offset in the buffer to start from
 * @param   Size - The size of the buffer, which may be less than the seize of
 *                 the log region
 *
 * @return  TRUE = Success
 *
 * @note    This function should not be called directly.  Instead, call
 *          haliLogCopyBuffer().
 *
 *****************************************************************************/
BOOL oemLogCopyBufferHandler( void *PtrDestinationBuffer,
                              U32 Offset, U32 Size );

/**
 *
 * @Name:   fwLogInitializeLogPointers()
 *
 * @Description: This function is a worker function for initializing the log
 *               pointers.
 *
 * @param   PtrHealthConfig - The health mfg config page
 *
 * @return  Status of the initialization
 *
 * @note    This function should only be used from within fwLog.c
 *
 *****************************************************************************/
LOG_STATUS fwLogInitializeLogPointers(PTR_HALI_MFG_CONFIG_HEALTH PtrHealthConfig);

/**
 *
 * @Name:   fwLogIsEnabled()
 *
 * @Description: This function Checks if FW Flash Logging is enabled.
 *
 * @return  TRUE/FALSE based on if Enabled/Disabled
 *
 *****************************************************************************/
BOOL fwLogIsEnabled(void);


/**
 *
 * @Name:   fwLogGetStatus()
 *
 * @Description: Returns the initialization status of the Logging module
 *
 * @retval  #LOG_STATUS_UNINITIALIZED - Log module is not initialized
 * @retval  #LOG_STATUS_WRITE_PROTECTED - Logging media is write protected
 * @retval  #LOG_STATUS_INITIALIZED - Log module is initialized and ready
 *
 *****************************************************************************/
LOG_STATUS fwLogGetStatus(void);


/**
 *
 * @Name:   fwLogIsEntryEmpty()
 *
 * @Description: Checks whether a log entry is empty, i.e. if
 *             all bits are set to 1.
 *
 * @param   PtrLogPointer - Pointer to the log entry being
 *       checked.
 *
 * @retval TRUE: Log entry is empty.
 * @retval FALSE: Log entry is not empty
 *
 *****************************************************************************/
BOOL fwLogIsEntryEmpty( PTR_HALI_LOG_ENTRY_NONE PtrLogPointer );


/**
 *
 * @Name:   fwLogIsEntryValid()
 *
 * @Description: Checks whether the provided log entry is valid
 *             or not. Unused entries are also considered
 *             invalid.
 *
 * @param   PtrLogPointer - Pointer to the log entry being
 *       checked.
 *
 * @retval TRUE: Log entry is valid.
 * @retval FALSE: Log entry is invalid
 *
 *****************************************************************************/
BOOL fwLogIsEntryValid( PTR_HALI_LOG_ENTRY_NONE PtrLogPointer );


/**
 *
 * @Name:   fwLogFlashInitializeRegion()
 *
 * @Description: This function is a worker function for initializing the Flash
 *               based log pointers.
 *
 * @param   PtrHealthConfig - The health mfg config page
 *
 * @return  Status of the initialization
 *
 * @note    This function is static because it should only be
 *          called from within fwLog.c. It has multiple returns.
 *
 *****************************************************************************/
static LOG_STATUS fwLogFlashInitializeRegion(PTR_HALI_MFG_CONFIG_HEALTH PtrHealthConfig);

/**
 *
 * @Name:   fwLogFlashCheckSingleRegionHeader()
 *
 * @Description: This function is a worker function for checking a log region to
 *               see if it is in use.
 *
 * @param   MemRegion - The region to check
 *
 * @retval  LOG_STATUS_SUCCESS - The region is valid
 * @retval  LOG_STATUS_INVALID_SIGNATURE - This is not a valid log region
 *
 * @note    This function should only be used from within fwLog.c
 *
 *****************************************************************************/
LOG_STATUS fwLogFlashCheckSingleRegionHeader(HALI_FLASH_REGION_TYPE MemRegion);

/**
 *
 * @Name:   fwLogFlashInitializeSingleRegion()
 *
 * @Description: This function is a worker function for initializing a log
 *               region.  It clears the region and writes a valid header.
 *
 * @param   RegionToInit - The log region to initialize.
 * @param   CurrentRegion - TRUE if this regions current flag should be set
 *
 * @retval  LOG_STATUS_SUCCESS - The region is valid
 * @retval  LOG_STATUS_MEMORY_WRITE_ERROR - The region could not be initialized
 *
 * @note    This function should only be used from within fwLog.c
 *
 *****************************************************************************/
LOG_STATUS fwLogFlashInitializeSingleRegion(HALI_FLASH_REGION_TYPE RegionToInit,
                                            BOOL CurrentRegion);

/**
 *
 * @Name:   fwLogFindNextLogSlot()
 *
 * @Description: This function is a worker function for finding the next
 *               log slot after the tail.
 *
 * @param   PtrLogEntry - Returns a pointer to a free log entry structure
 *
 * @return  Status of the initialization
 *
 * @note    This function should only be used from within fwLog.c
 *
 *****************************************************************************/
LOG_STATUS fwLogFindNextLogSlot(PTR_HALI_LOG_ENTRY_NONE *PtrLogEntry);

/**
 *
 * @Name:   fwLogFlashPrepareNextRegion()
 *
 * @Description: This function is a worker function that moves the current
 *               flash region to the next one.  It erases the next region,
 *               writes a region header, clears the current region "current"
 *               flag, and adjusts the global pointers.
 *
 * @retval  LOG_STATUS_SUCCESS - The region is valid and ready to use
 * @retval  LOG_STATUS_MEMORY_WRITE_ERROR - The region could not be initialized
 *
 * @note    This function should only be used from within fwLog.c
 *
 *****************************************************************************/
LOG_STATUS fwLogFlashPrepareNextRegion( void );

/**
 *
 * @Name:   fwLogFlashReadRegionHeader()
 *
 * @Description: This function is a worker function that reads the specified
 *               log region's header.
 *
 * @param  PtrRegionHeader - Receives the region header
 * @param  MemoryRegion - The internally defined designator for the memory
 *                        region
 *
 * @retval  LOG_STATUS_SUCCESS - The header is valid and ready to use
 * @retval  LOG_STATUS_FAILED - The region could not be read
 *
 * @note    This function should only be used from within fwLog.c
 *
 *****************************************************************************/
LOG_STATUS fwLogFlashReadRegionHeader(
    PTR_FW_HEALTH_LOG_FLASH_REGION_HEADER PtrRegionHeader,
    U32 MemoryRegion );

/**
 *
 * @Name:   fwLogFlashClearHeaderCurrentRegion()
 *
 * @Description: This function is a worker function clears the CurrentRegion
 *               flag in a specified flash log region.
 *
 * @param   MemoryRegion - The fwHealth memory region indicator
 *
 * @retval  LOG_STATUS_SUCCESS - The region flag was cleared
 * @retval  LOG_STATUS_MEMORY_WRITE_ERROR - The region could not be written
 *
 * @note    This function should only be used from within fwLog.c
 *
 *****************************************************************************/
LOG_STATUS fwLogFlashClearHeaderCurrentRegion( U32 MemoryRegion );

/**
 *
 * @Name:   fwLogIncrementQueuePointer()
 *
 * @Description: This function is a worker function that increments a given
 *               log pointer.  The point of this function is to handle the
 *               issues with wrapping the flash regions, so the returned
 *               pointer may be in a different flash region than the
 *               submitted pointer.  The return status will indicate this
 *               condition.  It may be used for list maintenance and walking
 *               the list.
 *
 * @param  PtrLogPointer - Pointer to the pointer be incremented
 * @param  ListWalk - Indicates that the caller is walking the list.  A FALSE
 *                    will suppress the return value of
 *                    LOG_STATUS_NO_MORE_ITEMS.
 *
 * @retval  LOG_STATUS_SUCCESS - The pointer was incremented
 * @retval  LOG_STATUS_FAILED - An error prevented the pointer from being
 *                              changed
 * @retval  LOG_STATUS_REGION_CHANGED - The pointer was incremented and the
 *                                      flash region was toggled
 * @retval  LOG_STATUS_NO_MORE_ITEMS - The pointer was equal to the tail of
 *                                     the list
 * @retval  LOG_STATUS_ENTRY_NOT_FOUND - The log pointer was incremented off
 *                                       the end of the list during a list
 *                                       walk operation.
 *
 * @note    This function should only be used from within fwLog.c.  This
 *          function does not update the global CurrentRegion variable.
 *
 *****************************************************************************/
LOG_STATUS fwLogIncrementQueuePointer( PTR_HALI_LOG_ENTRY_NONE *PtrLogPointer,
                                       BOOL ListWalk );

/**
 *
 * @Name:   oemLogGetNextLogSequence()
 *
 * @Description: This function is a worker function that returns the next
 *               LogSequence number.
 *
 * @param  LogSequence - The number to increment
 *
 * @return  The next log sequence number.
 *
 * @note    This function should only be used from within fwLog.c.  This
 *          function does not update the global CurrentLogSequence variable.
 *
 *****************************************************************************/
INLINE U16 oemLogGetNextLogSequence( U16 LogSequence );

/**
 *
 * @Name:   fwLogFlashFindMemoryRegion()
 *
 * @Description: This function is a worker function for figuring out which
 *               memory region the given log pointer is located in.
 *
 * @param   PtrToLookup - The pointer to locate in memory
 *
 * @return  The memory region flag that contains the given pointer
 *
 * @note    This function should only be used from within fwLog.c.
 *
 *****************************************************************************/
U8 fwLogFlashFindMemoryRegion( PTR_HALI_LOG_ENTRY_NONE PtrToLookup );

/**
 *
 * @Name:   fwLogFlashConvertRegionType()
 *
 * @Description: This function is a worker function for converting a fwHealth
 *               flash region indicator to a haliFlash region type.
 *
 * @param   LogRegion - The fwHealth internal region flag
 *
 * @return  The equivalent haliFlash region
 *
 * @note    This function should only be used from within fwLog.c.
 *          It has multiple returns.
 *
 *****************************************************************************/
HALI_FLASH_REGION_TYPE fwLogFlashConvertRegionType( U32 LogRegion );

/**
 *
 * @Name:   fwLogFlashCalculatePointerOffset()
 *
 * @Description: This function is a worker function that converts a given
 *               pointer to an integer offset from the base of the specified
 *               region.
 *
 * @param   PtrOffset - The pointer for which to calculate the offset
 * @param   LogRegion - The fwHealth internal region flag
 *
 * @return  The integer offset
 *
 * @note    This function should only be used from within fwLog.c.
 *
 *****************************************************************************/
U32 fwLogFlashCalculatePointerOffset( void *PtrOffset, U32 LogRegion );

/**
 *
 * @Name:   fwLogFlashIsRegionFull()
 *
 * @Description: This function is a worker function that checks a given
 *               region to see if the end of the region has data or all FFs.
 *
 * @param   FlashRegion - The flash region to check
 *
 * @return  TRUE indicates that the end of the region has log data
 *
 * @note    This function should only be used from within fwLog.c.
 *          It has multiple returns.
 *
 *****************************************************************************/
BOOL fwLogFlashIsRegionFull( HALI_FLASH_REGION_TYPE FlashRegion );


/**
 *
 * @Name:   fwLogFlashClearLog()
 *
 * @Description: This function is a worker function for clearing a flash
 *               based log.
 *
 * @return  Status of the clear
 *
 * @note    This function should only be used from within fwLog.c/oemHealth.c.
 *          The assumption is that the calling function has checked that the
 *          region type is flash.
 *
 *****************************************************************************/
LOG_STATUS fwLogFlashClearLog( void );


/**
 *
 * @Name: oemLogCheckFlashRegionStatus()
 *
 * @Description: This function verifies the current log flash
 *             region headers and clears the flash log
 *             region if it is not in consistent state.
 *
 * @retval LOG_STATUS_SUCCESS - Log region is in consistent
 *         state and log pointers can be used for log
 *         operations.
 *
 * @retval otherwise - Log region is not in consistent state and
 *         log pointers cannot be used for log operations
 *****************************************************************************/

LOG_STATUS oemLogCheckFlashRegionStatus( void );

/**
 *
 * @Name:   oemTraceInitialize()
 *
 * @Description: This function initializes the tracing callbacks and
 *               calls the HALI tracing inialization function.
 *
 * @param PtrHealthConfig - The health configuration
 * @param ThreadPriority - Thread priority for the SES update thread.
 * @param PreemptionThreshold - Thread preemption threshold for the SES update
 *                              thread.
 *
 * @note   The calling function must verify that the region type is flash.
 *
 *****************************************************************************/
void oemTraceInitialize( PTR_HALI_MFG_CONFIG_HEALTH PtrHealthConfig,
                         U32 ThreadPriority,
                         U32 PreemptionThreshold );

/**
 *
 * @Name:   oemTraceClearTrace()
 *
 * @Description: This function handles the clearing of the trace
 *             buffer contents and resets the head and tail
 *             pointers.
 *
 * @retval  TRUE - successful clearing
 * @retval  FALSE - error occurred during clearing operation.
 *
 * @note    This function should only be used from within fwHealth.c.
 *
 *****************************************************************************/
BOOL oemTraceClearTrace( void );

/**
 *
 * @Name:   oemTraceStoreTrace()
 *
 * @Description: This function is the OEM callback for the storage of one
 *               or more trace entries.
 *
 * @param PtrTraceArray - The DWORD data to store for the trace(s)
 * @param NumDwords - The number of DWORDs in PtrTraceArray (i.e. 8 bytes of
 *                    data would have NumDwords set at 2)
 *
 * @retval  TRUE - Sucessfully added the trace(s)
 * @retval  FALSE - Failed to add the trace(s)
 *
 * @note  This function should not be called directly, but only from the
 *        TracePrint functions.
 *
 *****************************************************************************/
BOOL oemTraceStoreTrace( PU32 PtrTraceArray, U32 NumDwords );


/**
 *
 * @Name:   oemTraceGetBufferParameters()
 *
 * @Description: This function is the OEM callback for reading trace buffer
 *               parameters.
 *
 * @param PtrBufferSize - Returns the number of bytes in the trace buffer,
 *                        rounded up to a 32-bit boundary if necessary.
 * @param DataOnly - TRUE = Give params only for the trace data, FALSE = also
 *                 include the header and strings
 *
 * @return  TRUE - Sucessfully calculated the size of the trace
 *          FALSE - Failed to calculate the size
 *
 * @note  This function should not be called directly, but only from
 *        haliTraceGetBufferParameters(). It has multiple returns.
 *
 *****************************************************************************/
BOOL oemTraceGetBufferParameters( PU32 PtrBufferSize, BOOL DataOnly );


/**
 *
 * @Name:   oemTraceGetEntryCount()
 *
 * @Description: This function is the OEM callback for getting the number of
 *               non timestamp trace entries in the buffer.
 *
 * @return U32 - The number of non timestamp trace entries in the buffer.
 *
 * @note This function should not be called directly, but only from
 *       haliTraceGetEntryCount().
 *
 *****************************************************************************/
U32 oemTraceGetEntryCount( void );


/**
 *
 * @Name:   oemTraceCopyBuffer()
 *
 * @Description: This function is the OEM callback for reading the trace
 *               buffer.
 *
 * @param PtrBuffer - Holds the return data
 * @param Offset - The offset within the trace buffer from which to start
 * @param Size - The size of PtrBuffer
 * @param DataOnly - TRUE = Copy only the trace data, FALSE = also copy the
 *                 header and strings
 *
 * @retval  TRUE - Sucessfully copied the trace
 * @retval  FALSE - Failed to copy the trace
 *
 * @note  This function should not be called directly, but only from
 *        haliTraceCopyBuffer().  This function only supports reading the
 *        entire data buffer if DataOnly is set to false.  This is done to
 *        avoid the need to deal with offsets in a number of images and
 *        because DataOnly == TRUE is used by SCSI READ BUFFER, so this
 *        avoids the need to create a buffer locking mechanism.
 *        This function has multiple returns.
 *
 *****************************************************************************/
BOOL oemTraceCopyBuffer( void *PtrBuffer, U32 Offset, U32 Size, BOOL DataOnly );

/**
 *
 * @Name:   fwTraceBufferDistanceCalc()
 *
 * @Description: This function is a worker that finds the distance between
 *               the two trace buffer pointers, typically the head and tail
 *               pointers. The distance is measured in DWORDs. Both PtrFrom
 *               and PtrTo must fall between sFwFaultVars.PtrTraceRegionBase
 *               and sFwFaultVars.PtrTraceRegionEnd, inclusive.
 *
 * @param PtrFrom - The pointer to measure from (e.g., tail pointer)
 * @param PtrTo - To pointer to measure to (e.g., head pointer)
 *
 * @return  The number of DWORDs between PtrFrom and PtrTo.
 *
 * @note Interrupts must be disabled prior to calling this function.
 *
 *****************************************************************************/
U32 fwTraceBufferDistanceCalc( PU32 PtrFrom, PU32 PtrTo );

/**
 *
 * @Name:   fwTraceAdvanceOneEntry()
 *
 * @Description: This function is a worker that advances a pointer by one
 *               entry in the trace queue. If called as part of the trace
 *               buffer management, the entry advanced over may be optionally
 *               cleared using the corresponding parameter.
 *
 * @param PPtrToAdvance - A pointer to a trace entry that is to be
 *                        advanced by one trace entry. See note for details
 *                        on behavior when &sFwFaultVars.PtrTraceHead is provided.
 *
 * @return U32 Number of DWords advanced.
 *
 * @note  This routine is destructive when &sFwFaultVars.PtrTraceHead is provided
 *        as the parameter: TraceEntryCount will be decremented for each
 *        non-blank, non-timestamp entry advanced over and the area over which the
 *        pointer is advanced will be cleared. This occurs in case there are
 *        leftover DWords after the new entry is added so they won't appear to be
 *        false data.
 *        When any other pointer is provided (even if it otherwise points at the
 *        same memory location), the buffer's contents, flags, and entry
 *        count remain unchanged.
 *        The trace mutex must be acquired prior to calling this function.
 *
 *****************************************************************************/
U32 fwTraceAdvanceOneEntry( PU32 *PPtrToAdvance );

/**
 *
 * @Name:   fwTraceStringArrayCopy()
 *
 * @Description: This function is a worker that copies the contents of a
 *               debug string array to a memory location.  It copies each
 *               string separated by a NULL character.
 *
 * @param Subsystem - Subsystem ID.
 * @param MaxIndex - The max index of the first dimension of PtrStringArray
 * @param PtrDest - A pointer to the destination memory
 * @param DestSize - The maximum available memory in PtrDest
 * @param PtrOffsetRemaining - Pointer to offset after which
 *        actual copy data starts.
 *
 * @return Number of bytes actually copied for given offset
 *
 *****************************************************************************/
U32 fwTraceStringArrayCopy( U8 Subsystem, U16 MaxIndex,
                            PU8 PtrDest, U32 DestSize, PU32 PtrOffsetRemaining );

/**
 *
 * @Name:   fwTraceStringCopyAll()
 *
 * @Description: Copies all debug strings to a memory location in a manner
 *               compliant with the MPI diagnostic buffer layout. Each
 *               subsystem's block of strings are identified with a 4-char
 *               code preceding it.
 *
 * @param PtrDest - A pointer to the destination memory
 * @param DestSize - The maximum available memory in PtrDest
 *
 * @return U32 Number of bytes actually copied
 *
 *****************************************************************************/
U32 fwTraceStringCopyAll( PU8 PtrDest, U32 DestSize );

/**
 *
 * @Name:   fwTraceDmaStringTable()
 *
 * @Description: Copies all debug strings to given host memory location in a
 *               manner compliant with the MPI diagnostic buffer layout. Each
 *               subsystem's block of strings are identified with a 4-char
 *               code preceding it.
 *
 * @param IocNum - MPT Host number (0 - HALI_MAX_IOC)
 * @param HostBuffAddr - Host diagnostic buffer address to copy string table
 * @param HostBuffSz - Host diagnostic buffer size in bytes to copy string table
 *
 * @return U32 Length of the Debug String table
 *
 *****************************************************************************/
U32 fwTraceDmaStringTable( U8 IocNum,
                           U64 HostBuffAddr,
                           U32 HostBuffSz );

/**
 *
 * @Name:   fwTraceBufferSizeGet()
 *
 * @Description: Gets the TRACE buffer size
 *
 * @return U32 Length of the Trace Buffer Size in bytes
 *
 *****************************************************************************/
U32 fwTraceBufferSizeGet( VOID );

/**
 *
 * @Name:   fwTraceCopyRemainingDiagBuffer()
 *
 * @Description: A wrapper function for fwTraceCopyToDiagBuffer() that inserts
 *               the start and end pointers needed to copy the remaining
 *               trace entries to a diagnostic buffer prior to releasing
 *               the buffer.
 *
 * @param[in] TotalSegments - Total number of buffer segments
 * @param[in] BufferAddr - Host diagnostic buffer address
 * @param[in] IocNum - MPT Host number (0 - HALI_MAX_IOC)
 * @param[in,out] PtrActiveSegment - Pointer to current segment number being populated
 * @param[in,out] PtrPositionInSegment - Pointer to current dword index within the
 *                                       segment
 * @param[in,out] PtrNumEntries - Number of entries in current segment
 *
 * @return U32 Number of bytes actually copied
 *
 *****************************************************************************/
U32 fwTraceCopyRemainingDiagBuffer( U32  TotalSegments,
                                    U64  BufferAddr,
                                    U32  IocNum,
                                    PU32 PtrActiveSegment,
                                    PU32 PtrPositionInSegment,
                                    PU32 PtrNumEntries );

/**
 *
 * @Name:   fwTraceCopyToDiagBuffer()
 *
 * @Description: Copies all trace entries between PtrStart and PtrEnd to
 *               the diagnostic buffer provided. The start and end pointers
 *               must fall between sFwFaultVars.PtrTraceRegionBase and
 *               sFwFaultVars.PtrTraceRegionEnd, inclusive.
 *               Data is copied one entry at a time until the segment of
 *               the target diagnostic buffer cannot fit more entries,
 *               then the next segment is cleared and used.
 *
 * @param[in] PtrStart - Pointer to the starting position (i.e. the position of the
 *                       last diag buffer update)
 * @param[in] PtrEnd - Pointer to the ending position (i.e. the trace tail)
 * @param[in] TotalSegments - Total number of buffer segments
 * @param[in] BufferAddr - Host diagnostic buffer address
 * @param[in,out] PtrActiveSegment - Pointer to current segment number being populated
 * @param[in,out] PtrPositionInSegment - Pointer to current dword index within the
 *                                       segment
 * @param[in,out] PtrNumEntries - Number of entries in current segment
 *
 * @return U32 Number of bytes actually copied
 *
 *****************************************************************************/
U32 fwTraceCopyToDiagBuffer( PU32 PtrStart,
                             PU32 PtrEnd,
                             U32  TotalSegments,
                             U64  BufferAddr,
                             U32  IocNum,
                             PU32 PtrActiveSegment,
                             PU32 PtrPositionInSegment,
                             PU32 PtrNumEntries );

/**
 *
 * @Name:   fwTraceCopyToDiagBufferTrigger()
 *
 * @Description: Triggers the TRACE_DIAGBUFF_EVENT_UPDATE event so that host
 *               diagnostic buffer thread performs the required operation.
 *               It's useful in the scenario where a new host diagnotic buffer
 *               is registered and the existing traces need to be copied.
 *
 *****************************************************************************/
VOID fwTraceCopyToDiagBufferTrigger( VOID );

/**
 *
 * @Name:   fwTraceFillHeadersAndData()
 *
 * @Description: This function is a worker that copies a string header and a
 *               string array into the destination buffer.  There are 5
 *               string arrays, and this copies one of them.
 *
 * @param MaxIndex - The max index of the first dimension of PtrStringArray
 * @param PtrBuffer - A pointer to the destination memory
 * @param Subsystem - The subsystem of the array being copied
 * @param PtrBytesRemaining - The maximum available memory in PtrBuffer,
 *                   which is updated as data is added to PtrBuffer
 * @param PtrOffsetRemaining - Pointer to offset after which
 *        actual copy data starts.
 *
 *****************************************************************************/
void fwTraceFillHeadersAndData( U16 MaxIndex,
                                PU8 *PtrBuffer, U8 Subsystem, PS32 PtrBytesRemaining,
                                PU32 PtrOffsetRemaining );

/**
 *
 * @Name:   fwTraceCopyHeader()
 *
 * @Description: This function is a worker that copies the header data into
 *               the target buffer.  The data is the header and all of the
 *               string arrays, along with their headers.
 *
 * @param PtrBuffer - The buffer into which to copy the data
 * @param PtrOffsetRemaining - Pointer to offset after which
 *        actual copy data starts.
 * @param Size - The size of PtrBuffer
 *
 * @return The return is the number of bytes added to
 *        PtrBuffer.
 *
 *****************************************************************************/
U32 fwTraceCopyHeader( PU8 PtrBuffer, PU32 PtrOffsetRemaining, U32 Size );

/**
 *
 * @Name:   fwTraceArraySize()
 *
 * @Description: This function is a worker that calculates the size of a two
 *               dimensional string array.  It counts the NULL characters as
 *               they must also be copied.
 *
 * @param Subsystem - Subsystem Id.
 * @param MaxIndex - The max index of the first dimension of PtrStringArray
 *
 * @return  The return is the number of bytes in PtrStringArray.
 *
 *****************************************************************************/
U32 fwTraceArraySize( U8 Subsystem, U16 MaxIndex );

/**
 *
 * @Name:   fwLogDecodeEntryData()
 *
 * @Description:    This API decodes the data part of given log
 *             entry and copies it into decode buffer which is
 *             passed as input parameter.
 *
 * @param PtrDecodeLog - Pointer to buffer where decode data
 *                     will be stored for given log entry.
 * @param PtrBufSizeRemaining - Pointer to size of decode buffer
 *                            available.
 * @param  PtrLogEntry - Pointer to a Log Entry.
 *
 * @return  U32 - Size of decode data copied into PtrDecodeLog
 *
 * @note Return of zero is seen as error. There are multiple returns.
 *
 *****************************************************************************/
U32 fwLogDecodeEntryData( char * PtrDecodeLog, PU16 PtrBufSizeRemaining, PU8 PtrLogEntry );

/**
 *
 * @Name:   fwLogDecodeSesLogs()
 *
 * @Description:    This API decodes the SES Log of given log
 *             entry and copies it into decode buffer which is
 *             passed as input parameter.
 *
 * @param PtrDecodeLog - Pointer to buffer where decode data
 *                     will be stored for given log entry.
 * @param PtrBufSizeRemaining - Pointer to size of decode buffer
 *                            available.
 * @param  PtrLogEntry - Pointer to SES Log Entry.
 *
 * @return  U32 - Size of decode data copied into PtrDecodeLog
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
U32 fwLogDecodeSesLogs( char * PtrDecodeLog, PU16 PtrBufSizeRemaining, PU8 PtrLogEntry );
/**
 * @Name:   fwLogDecodeHexDwords()
 *
 * @Description: This is a worker function that positions an
 *             array of DWORDs as hex DWORDs in decode buffer.
 *
 * @param PtrDecodeLogBuf - Pointer decode buffer.
 * @param PtrBufSizeRemaining - Pointer to size of decode buffer
 *                            available.
 * @param PtrDWordArray - Array of DWORDs to position in decode
 *                        buffer.
 * @param Length - The length of DWord array in bytes
 *
 * @return  U32 - Size of decode data copied into PtrDecodeLog
 *
 *****************************************************************************/
U32 fwLogDecodeHexDwords( char * PtrDecodeLogBuf, PU16 PtrBufSizeRemaining,
                          PU32 PtrDWordArray, U32 Length );

/**
 *
 * @Name:   fwLogDecodeEntry()
 *
 * @Description:    This API decodes given log
 *             entry and copies it into decode buffer which is
 *             passed as input parameter.
 *
 * @param PtrDecodeLog - Pointer to buffer where decode data
 *                     will be stored for given log entry.
 * @param  PtrLogEntry - Pointer to Log Entry.
 * @param  DecodeMode -  Decode mode for given log entry.
 *
 * @return  U32 - Size of decode data copied into PtrDecodeLog
 *
 *****************************************************************************/
U32 fwLogDecodeEntry( char * PtrDecodeLog, PU8 PtrLogEntry,
                      U8 DecodeMode );
/**
 *
 * @Name:   fwTracePrepareDatabase()
 *
 * @Description:    This API is used during trace initialization to gather
 *              the trace details of each subsystem. Currently
 *              it gathers individual max string count of all
 *              the trace subsystems.
 *
 * @retval  TRUE - successfully able to gather all the trace
 *          data details.
 * @retval  FALSE - Not able to gather all the trace data
 *          details.
 *
 *****************************************************************************/
BOOL fwTracePrepareDatabase( void );

/**
 *
 * @Name:   fwTraceGetMaxStrings()
 *
 * @Description:  This function allows caller to know count of
 *             max FW trace strings.
 *
 * @return  U32 - Max number of FW trace strings.
 *
 *****************************************************************************/
U32 fwTraceGetMaxStrings( void );

/**
 *
 * @Name:   fwTraceGetSubsystemString()
 *
 * @Description:  This function allows caller to get the FW
 *             trace string for given string index.
 *
 * @param  StringIndex - trace string index.
 *
 * @return  char * - Pointer to trace string for given
 *          string index.
 *
 *****************************************************************************/
char * fwTraceGetSubsystemString( U16 StringIndex );

/**
 *
 * @Name:   fwTraceGetString()
 *
 * @Description:  This function allows caller to get access to
 *                trace string for given subsystem and string
 *                index.
 *
 * @param  Subsystem - Trace subsystem Id
 * @param  StringIndex - String index for given trace subsystem.
 *
 * @return  char * - pointer to trace string for given subsystem
 *          and string index.
 *
 *****************************************************************************/
char * fwTraceGetString( U8 Subsystem, U16 StringIndex );

/**
 *
 * @Name:   oemLogDecodeBufferReadEnd()
 *
 * @Description: This function is the OEM callback for
 *               performing cleanup in context of
 *               rwBuffer readEnd.
 *
 * @retval TRUE - Sucessfully performed cleanup after
 *         buffer read
 * @retval FALSE - Failed to perform cleanup after buffer read
 *
 * @note  This function should not be called directly, but only from
 *        haliLogDecodeBufferReadEnd().
 *
 *****************************************************************************/
BOOL oemLogDecodeBufferReadEnd(void);

/**
 *
 * @Name:   oemLogDecodeBufferRead()
 *
 * @Description: This function is the OEM callback for
 *               copying data in destination buffer. It will
 *             perform the read operation for given offset and
 *             size.
 *
 * @param PtrBuffer - Holds the return data
 * @param Offset - The offset within the log decode buffer from
 *               which to start
 * @param Size - The size of PtrBuffer
 *
 * @retval TRUE - Sucessfully completed process of buffer read
 * @retval FALSE - Failed to complete process of buffer read
 *
 * @note  This API should be called only after performing
 *        validation through pemLogDecodeBufferReadValidate().
 *        It has multiple returns.
 *
 ****************************************************************************/
BOOL oemLogDecodeBufferRead( void * PtrBuffer, U32 Offset, U32 Size );

/**
 *
 * @Name:   oemLogDecodeBufferReadValidate()
 *
 * @Description: This function is the OEM callback for
 *               performing validation in context of rwBuffer
 *               readValidate.
 *
 * @param Offset - The offset within the log decode buffer from
 *               which to start
 * @param Size - [unused parameter]
 *
 * @retval TRUE - Sucessfully performed validation before
 *         starting actual buffer read
 * @retval FALSE - Failed to perform validation before starting
 *         actual buffer read
 *
 * @note This function has multiple returns.
 *
 ****************************************************************************/
BOOL oemLogDecodeBufferReadValidate( U32 Offset, U32 Size );

/**
 *
 * @Name:   oemLogDecodeGetBufferParameters()
 *
 * @Description: This function is the OEM callback for reading
 *               log decode buffer parameters.
 *
 * @param PtrBufferSize - Returns the number of bytes in the log
 *                      decode buffer
 *
 * @retval TRUE - Sucessfully calculated the size of the log
 *         decode buffer
 * @retval FALSE - Failed to calculate the size
 *
 * @note  This function should not be called directly, but only from
 *        haliLogDecodeGetBufferParameters(). It has multiple returns.
 *
 *****************************************************************************/
BOOL oemLogDecodeGetBufferParameters( PU32 PtrBuffer );


/**
 *
 * @Name:   oemCoreDumpInit()
 *
 * @Description: This function is the OEM callback for the start-of-day
 *               initialization the coredump generation feature.
 *
 * @param  CoreDumpConfig - The coredump configuration options including whether
 *                          to enable coredump generation for fatal firmware
 *                          events or not.
 *
 * @return HALI_COREDUMP_STATUS - Success or an error value.
 *
 *****************************************************************************/
HALI_COREDUMP_STATUS oemCoreDumpInit( HALI_MFG_CONFIG_HEALTH_COREDUMP_CONFIG CoreDumpConfig );


/**
 *
 * @Name:   oemCoreDumpWriteInit()
 *
 * @Description: This function is the OEM callback for the initialization of
 *               storage for writing a coredump image.
 *
 * @param Source - A value describing the source entity requesting the coredump.
 *
 * @return HALI_COREDUMP_STATUS - Success or an error value.
 *
 *****************************************************************************/
HALI_COREDUMP_STATUS oemCoreDumpWriteInit( HALI_COREDUMP_SOURCE Source );


/**
 *
 * @Name:   oemCoreDumpSectionWriteHandler()
 *
 * @Description: This function is the OEM callback for writing a section of
 *               a coredump image.
 *
 * @param SectionType - A value describing the type of the section being written.  This
 *                      parameter is not actively being used but could be utilized by
 *                      an OEM if they need knowledge of the section being written.
 * @param Offset - The offset, in bytes, of the coredump image to start writing at.
 * @param PtrBuffer - A pointer to the buffer containing the section data.
 * @param BufferLength - The number of bytes to write (i.e. the size of PtrBuffer).
 *
 * @return HALI_COREDUMP_STATUS - Success or an error value.
 *
 *****************************************************************************/
HALI_COREDUMP_STATUS oemCoreDumpSectionWriteHandler( HALI_COREDUMP_SECTIONTYPE SectionType,
                                                     U32 Offset, PU8 PtrBuffer, U32 BufferLength );


/**
 *
 * @Name:   oemCoreDumpWriteHandler()
 *
 * @Description: This function is the OEM callback for writing to a coredump image.
 *
 * @param Offset - The offset, in bytes, of the coredump image to start writing at.
 * @param PtrBuffer - A pointer to the buffer containing the data to write.
 * @param BufferLength - The number of bytes to write (i.e. the size of PtrBuffer).
 *
 * @return HALI_COREDUMP_STATUS - Success or an error value.
 *
 *****************************************************************************/
HALI_COREDUMP_STATUS oemCoreDumpWriteHandler( U32 Offset, PU8 PtrBuffer, U32 BufferLength );


/**
 *
 * @Name:   oemCoreDumpReadHandler()
 *
 * @Description: This function is the OEM callback for reading a coredump image.
 *
 * @param Offset - The offset, in bytes, of the coredump image to start reading from.
 * @param Length - The number of bytes to read (PtrBuffer should contain at least
 *                 this much space).
 * @param PtrBuffer - A pointer to the buffer to place the data read from the coredump.
 *
 * @return HALI_COREDUMP_STATUS - Success or an error value.
 *
 *****************************************************************************/
HALI_COREDUMP_STATUS oemCoreDumpReadHandler( U32 Offset, U32 Length, PU8 PtrBuffer );


/**
 *
 * @Name:   oemCoreDumpBuildCustomSection()
 *
 * @Description: This function will allow the OEM to build their
 *             own custom defined section within a coredump.
 *
 * @param ImageOffset - The offset in the coredump image to the
 *                    start of the OEM section.
 * @param PtrRegfile - A pointer to the processor registers
 *                 structure.
 *
 * @return UpdatedOffset - An updated coredump image offset
 *         which indicates the end of the new section.
 *
 *****************************************************************************/
U32 oemCoreDumpBuildCustomSection( U32 ImageOffset, REGFILE *PtrRegfile );

/**
 *
 * @Name:   oemThreadStackOverflow()
 *
 * @Description: This function is registered as callback function for thread
 *               stack overflow indication using
 *               haliOsRegisterThreadStackOverflowCallback() API. and is invoked
 *               if any thread's stack overflows.
 *
 * @param ThreadHandle - Handle of thread whose stack has overflown.
 *
 *****************************************************************************/
void oemThreadStackOverflow( HALI_OS_HANDLE ThreadHandle );

/**
 * @Name: fwTraceDiagBufferThread()
 *
 * @Description: Monitors the trace entry buffer and periodically transfers
 *               the buffer contents to any active IOC diagnostic buffers,
 *               ensuring they stay updated.
 *
 * @param Context - The context provided when thread was created (unused)
 *
 *****************************************************************************/
void fwTraceDiagBufferThread( U32 Context );

/**
 * @Name:   fwTraceGetDiagBufferSize()
 *
 * @Description: Calculates the size of the Diag buffer required in bytes.
 *
 * @param None
 *
 * @return U32 Size of the Diag Buffer required in bytes
 *
 *****************************************************************************/
U32 fwTraceGetDiagBufferSize( void );

/**
 *
 * @Name:   oemTraceDecodeGetBufferSize()
 *
 * @Description: This function is the entry point for reading parameters about
 *               the decoded trace. This function returns the size of the
 *               decoded trace buffer. The size returned is approximate size
 *               which may be bigger than the actual size.
 *
 * @param   PtrBufferSize - Pointer to a variable that receives the size of the
 *                          decoded trace buffer. The size is rounded up to a
 *                          32-bit boundary if necessary.
 *
 * @retval TRUE - Succeeded to give the size of buffer
 * @retval FALSE - Failed to give the size of buffer.
 *
 * @Note  Has multiple return values.
 *
 *****************************************************************************/
BOOL oemTraceDecodeGetBufferSize( PU32 PtrBufferSize );

/**
 *
 * @Name:   oemTraceDecodeBufferReadValidate()
 *
 * @Description: This function is the OEM callback for performing validation
 *               in context of rwBuffer readValidate.
 *
 * @param Offset - The offset within the trace decode buffer
 * @param Size - [unused parameter]
 *
 * @retval TRUE - Successfully performed validation before
 *         starting actual buffer read
 * @retval FALSE - Failed to perform validation before starting
 *         actual buffer read
 *
 * @note This function has multiple returns.
 *
 ****************************************************************************/
BOOL oemTraceDecodeBufferReadValidate( U32 Offset, U32 Size );

/**
 *
 * @Name:   oemTraceDecodeBufferRead()
 *
 * @Description: This function is the OEM callback for copying data to
 *               destination buffer. It will perform the read operation
 *               for given size. The data read will start from the existing
 *               decoded trace buffer read context.
 *
 * @param PtrBuffer - Holds the return data
 * @param Size - The size of PtrBuffer
 *
 * @retval TRUE - Sucessfully completed process of buffer read
 * @retval FALSE - Failed to complete process of buffer read
 *
 * @note  This API should be called only after performing
 *        validation through oemTraceDecodeBufferReadValidate().
 *        It has multiple returns.
 *
 ****************************************************************************/
BOOL oemTraceDecodeBufferRead( void * PtrBuffer, U32 Offset, U32 Size );

/**
 *
 * @Name:   oemTraceDecodeBufferReadEnd()
 *
 * @Description: This function is the OEM callback for performing cleanup
 *               in context of rwBuffer readEnd.
 *
 * @retval TRUE - Sucessfully performed cleanup after
 *         buffer read
 * @retval FALSE - Failed to perform cleanup after buffer read
 *
 * @note  This function should not be called directly, but only from
 *        haliTraceDecodeBufferReadEnd().
 *
 *****************************************************************************/
BOOL oemTraceDecodeBufferReadEnd(void);

/**
 *
 * @Name:   oemTraceModifyTimeStamp()
 *
 * @Description: This function is the OEM callback for modifying the TimeStamp
 * so that the traces from the switch are modified to reflect the Host Time.
 *
 *
 * @param TimeSkew - The time skew between the Switch and the Host time. This
 * will be added to all the timestamps in the traces to make them relative to
 * the Host time.
 * @param  Operation Add/subtract. This tells whether ther skew is +ve or -ve.
 *
 * @retval  LOG_STATUS_INVALID_REGION - TimeSkew is 0, no update is needed
 * @retval  LOG_STATUS_UNINITIALIZED - Trace is not initialized, no update is needed
 * @retval  LOG_STATUS_FAILED - Acquire trace lock fail, no update
 * @retval  LOG_STATUS_SUCCESS - Update is successful

 *
 * @note  This function should not be called directly, but is called only from
 *        haliMpiMsgHandlerIocInit.
 *        Interrupts must be disabled prior to calling this function.
 *
 *****************************************************************************/
LOG_STATUS oemTraceModifyTimeStamp(U64 TimeSkew, S8 Operation);
#endif // _FW_HEALTH_H

/** @} */
