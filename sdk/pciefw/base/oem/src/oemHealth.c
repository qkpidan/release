/***************************************************************************
 *                                                                         *
 *  (c) 2017-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  oemHealth.c
 *          Title:  Firmware OEM Health Handler
 *     Programmer:  Bradley Perry
 *  Creation Date:  April 10, 2017
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  08/23/24  PK    DCSG01774678: Added trace Compression feature.
 *  07/23/24  VPK   DCSG01763267: CSET DCSG01753232: Modified the functions
 *                                oemTraceDecodeGetBufferSize to calculate the original
 *                                size of the decoded trace buffer. Also modified
 *                                oemTraceDecodeBufferRead to handle destroying of the
 *                                context once the last packet is copied based on the
 *                                offset passed by the requester.
 *  08/23/24  PK    DCSG01774678: Added trace Compression feature.
 *  04/01/24  GH    DCSG01686684: CSET of DCSG01666508: Rework logic in
 *                                oemTraceModifyTimeStamp() to correctly advance
 *                                the pointer and handle the case when an entry
 *                                wraps at the end of the trace region
 *  01/05/24  SYI   DCSG01621168: Fix and improve oemTraceModifyTimeStamp
 *  12/04/23  VPK   DCSG01609760: Modified oemTraceDecodeBufferRead
 *  11/20/23  HN    DCSG01486735: Added the function oemTraceModifyTimeStamp with
 *                                parameter TimeSkew to change the time stamp.
 *  10/23/23  VPK   DCSG01549181: Added OEM callback function definitions
 *                                to support decoded trace log. Modified
 *                                oemTraceInitialize for callback function
 *                                registration.
 *  06/19/23  AH    DCSG01499468: CSET of DCSG01486154: Add clear log message
 *                                in Initialize Log Interface
 *  09/14/22  GH    DCSG01295346: Replace thread name with thread id in
 *                                FW_TRACE_STR_STACK_OVERFLOW
 *  09/09/22  KB    DCSG01302701: Initialize security library tracemask
 *  03/03/22  DC    DCSG91137457: Added support for SPI trace in trace mask
 *  02/25/22  KD    DCSG01101850: OOB tracemask initialize
 *  01/24/22  SS    DCSG01122802: CSET of DCSG00312332: Fix log mutex being
 *                                acquired back to back
 *  01/04/22  JA    DCSG01101852: Modified code to use coredump buffer to write
 *                                OEM custom section to coredump
 *  06/12/20  VP    DCSG00242320: Add fwLogGetStatus() to query log init status
 *  05/21/19  VP    PEXSW-1170: Add Backplane tracing support
 *  04/08/19  PU    PEXSW-1037: Fix Coverity 13900 - Re-factored to fix Dead Code.
 *  02/14/18  KAM   SCGCQ01593588: Fix population of EventDataLength field in event
 *                  replies to be in dwords (per MPI spec) rather than bytes.
 *  06/27/17  BP    SCGCQ01316723: Added adjustable threshold to diag buffers.
 *  04/10/17  BP    SCGCQ01318556: Separated OEM functions into oemHealth.c.
 *
 * Description
 * ------------
 *  This file contains the OWM firmware fault and health handler functions.
 *
 *-------------------------------------------------------------------------
 */


#include "haliApi.h"
#include "fwTraceDebug.h"


/* Global struct to store all of the values for the FW health functions */
extern FW_FAULT_LOCAL_GLOBALS gFwFaultVars;
/* Global array to store max num of trace string details for all existing
 * subsystems */
extern U32 gFwTraceSubsystemMaxIndexArray[HALI_PRINT_SUBSYS_MAX];
/* Store the context of Log decode buffer's read operation */
extern FW_HEALTH_LOG_DECODE_COPY_CONTEXT gLogDecodeReadContext;

/* Store the context of trace decode buffer read operation */
extern FW_HEALTH_TRACE_DECODE_COPY_CONTEXT gTraceDecodeReadContext;

/* Variable to hold next log sequence number */
extern U32 gCachedLogSequence;
/* Pointer to hold next log entry */
extern PTR_HALI_LOG_ENTRY_NONE gPtrCachedSourceBuffer;

/* extern variable to use Flash Initialization Table */
extern HALI_FLASH_INIT_INFO gFlashInitInfo;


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
 * @note    This function should only be used from within fwHealth.c.  This
 *          function does not update the global CurrentLogSequence variable.
 *
 *****************************************************************************/
INLINE U16 oemLogGetNextLogSequence( U16 LogSequence )
{
    /* The log sequence wraps at 0xFFFF back to 0, but is only a U16. */
    return (LogSequence + 1);
}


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
 *
 *****************************************************************************/
LOG_STATUS oemLogCheckFlashRegionStatus( void )
{
    LOG_STATUS status = LOG_STATUS_FAILED;
    U32 headRegion;
    HALI_FLASH_REGION_TYPE regionType;

    if( fwLogGetStatus() == LOG_STATUS_INITIALIZED )
    {
       /* Logs are initialized, now check if the headers of the
        * regions containing head and tail are consistent */
        headRegion = fwLogFlashFindMemoryRegion(gFwFaultVars.PtrLogHead);
        regionType = fwLogFlashConvertRegionType(headRegion);
        status = fwLogFlashCheckSingleRegionHeader(regionType);
        if( status == LOG_STATUS_SUCCESS )
        {
            U32 tailRegion = fwLogFlashFindMemoryRegion(gFwFaultVars.PtrLogTail);
            /* Region containing head is consistent now check for region
             * containing tail */
            if( headRegion != tailRegion )
            {
                /* Tail is in different region, check its current status */
                regionType = fwLogFlashConvertRegionType(tailRegion);
                status = fwLogFlashCheckSingleRegionHeader(regionType);
            }
        }

        if( status != LOG_STATUS_SUCCESS )
        {
            /* Log regions are not in consistent state and need
             * reinitialization. Here we just clear the flash log so it
             * can be used afresh */
            status = fwLogFlashClearLog();
            if (status == LOG_STATUS_SUCCESS )
            {
                char logClearMsg[HALI_LOG_ENTRY_STRING_ARG_LEN] = {'\0'};
                HALI_LOG_ENTRY_STRING logString;
                strcat(logClearMsg, "Cleared inconsistent Flash Log Region");
                if( haliLogCreateStringLogEntry(
                        &logString,
                        HALI_LOG_LOCALE_GENERAL,
                        HALI_LOG_CLASS_INFO,
                        logClearMsg ) == TRUE )
                {
                     /* As Mutex is already Taken Apply the timestamp manually
                      * and call the oem function directly to add the Entry */
                    U64 timestamp = haliOsGetTimeStamp();
                    logString.LogEntryHeader.Timestamp.Value =
                          timestamp.Value / haliOsGetMicrosecPerTick() * 1000;
                    oemLogAddEntryHandler( &logString );
                }
            }
        }
    }
    return status;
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
void oemLogInitialize( PTR_HALI_MFG_CONFIG_HEALTH PtrHealthConfig )
{
    LOG_STATUS status = LOG_STATUS_FAILED;
    BOOL isLogRegionValid = TRUE;
    PTR_HALI_MFG_CONFIG_HEALTH_LOGGING ptrLoggingConfig;

    /* Perform dependency check */
    haliDepCheckModuleDependency( haliDepGetHalDependencyContext(),
                                  HALI_DEP_LOGGING_ID,
                                  HALI_DEP_LOGGING_DEPENDENCY_LIST );

    if( PtrHealthConfig == NULL )
    {
        return;
    }

    ptrLoggingConfig = &(PtrHealthConfig->LoggingSettings);

    /* LogMemoryType 2 = flash based logging, other values = disabled. */
    if( ptrLoggingConfig->u.Bytes.LogMemoryType ==
        HALI_MFG_CONFIG_HEALTH_LOGGING_MEMORY_TYPE_FLASH )
    {
        /* Check flash log region non-emptiness */
        if( haliFlashIsRegionEmpty(HALI_FLASH_LOG_1) == FALSE )
        {
            /* Check for valid log region */
            if( fwLogFlashCheckSingleRegionHeader(HALI_FLASH_LOG_1) == LOG_STATUS_INVALID_SIGNATURE )
            {
                isLogRegionValid = FALSE;
            }
        }

        /* Initialize the pointers to the log storage area(s). */
        status = fwLogInitializeLogPointers(PtrHealthConfig);

        if( status == LOG_STATUS_SUCCESS )
        {
            /* Register the logging callbacks, which "turns on" the logs. */
            haliLogRegisterCallbacks( oemLogAddEntryHandler,
                                      oemLogReadEntryHandler,
                                      oemLogClearHandler,
                                      oemLogGetBufferParamHandler,
                                      oemLogCopyBufferHandler );

            gFwFaultVars.QueueMgmtFlags.u.Bits.LogsInitialized =
                FW_FAULT_QUEUE_MGMT_FLAG_LOGS_INITIALIZED;

            /* Initilaize Log Decode buffer Callbacks */
            haliLogDecodeBufferRegisterCallbacks(oemLogDecodeBufferReadValidate,
                                                 oemLogDecodeBufferRead,
                                                 oemLogDecodeBufferReadEnd,
                                                 oemLogDecodeGetBufferParameters );
        }
    }

    /* Configuration page management initialization complete (might not have passed) */
    haliDepSetModuleInitialized( haliDepGetHalDependencyContext(),
                                 HALI_DEP_LOGGING_ID );

    /* Log message on clearing Log Region */
    if( (status == LOG_STATUS_SUCCESS) && (isLogRegionValid == FALSE) )
    {
        char logClearMsg[HALI_LOG_ENTRY_STRING_ARG_LEN] = {'\0'};
        HALI_LOG_ENTRY_STRING logString;
        strcat(logClearMsg, "Cleared inconsistent Flash Log Region");
        if( haliLogCreateStringLogEntry(
                &logString,
                HALI_LOG_LOCALE_GENERAL,
                HALI_LOG_CLASS_INFO,
                logClearMsg ) == TRUE )
        {
             /* As Mutex is already Taken Apply the timestamp manually
              * and call the oem function directly to add the Entry
              */
            U64 timestamp = haliOsGetTimeStamp();
            logString.LogEntryHeader.Timestamp.Value =
                  timestamp.Value / haliOsGetMicrosecPerTick() * 1000;
            oemLogAddEntryHandler( &logString );
        }
    }

    /* Debug build only checks to ensure that all of the structures are the
     * right size.
     */

}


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
LOG_STATUS oemLogAddEntryHandler( void *PtrLogEntry )
{
    /* OEM add log code and/or modify existing code */
    LOG_STATUS status = LOG_STATUS_SUCCESS;
    PTR_HALI_LOG_ENTRY_NONE ptrNewLogLocation;

    /* Check for a NULL input. */
    if( PtrLogEntry == NULL )
    {
        return LOG_STATUS_FAILED;
    }

    /* Check the log threshold.  If this message is under the log threshold,
     * return.  The return is success since not meeting the logging
     * threshold is not a failure.
     */
    if( ((PTR_HALI_LOG_ENTRY_NONE)PtrLogEntry)->LogDataHeader.LogClass <
        gFwFaultVars.QueueMgmtFlags.u.Bits.LogThreshold )
    {
        return status;
    }

    /* See if the logs were initialized.  If they were not, then we can't add
     * the log.
     */
    if( fwLogGetStatus() != LOG_STATUS_INITIALIZED )
    {
        status = LOG_STATUS_FAILED;
    }
    else
    {
        /* Check the Flash Region Status */
        status = oemLogCheckFlashRegionStatus();
        if( status == LOG_STATUS_SUCCESS )
        {
            /* Bump the log sequence number and save the new log sequence number.
             */
            gFwFaultVars.CurrentLogSequence =
                oemLogGetNextLogSequence(gFwFaultVars.CurrentLogSequence);
            ((PTR_HALI_LOG_ENTRY_NONE)PtrLogEntry)->LogEntryHeader.LogSequence =
                gFwFaultVars.CurrentLogSequence;

            /* Get the slot that this log will go into. */
            status = fwLogFindNextLogSlot(&ptrNewLogLocation);

            if( status == LOG_STATUS_SUCCESS )
            {
                HALI_FLASH_STATUS fStatus;
                U32 pointerOffset;
                HALI_FLASH_REGION_TYPE regionType;

                /* Convert the new pointer to an offset. */
                pointerOffset =
                    fwLogFlashCalculatePointerOffset(
                        ptrNewLogLocation,
                        gFwFaultVars.QueueMgmtFlags.u.Bits.CurrentMemRegion);
                regionType = fwLogFlashConvertRegionType(
                    gFwFaultVars.QueueMgmtFlags.u.Bits.CurrentMemRegion);

                /* Write the entry to flash. */
                fStatus = haliFlashRegionWrite((PU8)PtrLogEntry, regionType,
                                               pointerOffset,
                                               sizeof(HALI_LOG_ENTRY_NONE));
                if( fStatus != HALI_FLASH_SUCCESS )
                {
                    status = LOG_STATUS_MEMORY_WRITE_ERROR;
                }
            }
        }

        /* Send a copy of the log via MPI after attempting to write the log
         * to flash. */
        oemLogAddEntryMpiEvent( PtrLogEntry );
    }

    return status;
}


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
void oemLogAddEntryMpiEvent( void *PtrLogEntry )
{
    /* OEM add log code and/or modify existing code */
    PTR_HALI_LOG_ENTRY_NONE ptrEntry = (PTR_HALI_LOG_ENTRY_NONE)PtrLogEntry;
    U32 maxIocNum = haliMpiGetNumIocs();
    MPI2_EVENT_DATA_LOG_ENTRY_ADDED entryData = {0};

    /* Check for a NULL input. */
    if( PtrLogEntry != NULL )
    {
        U32 iocNum;

        /* Populate entryData with data from the event, as given in ptrEntry */
        entryData.TimeStamp         = ptrEntry->LogEntryHeader.Timestamp;
        entryData.LogSequence       = ptrEntry->LogEntryHeader.LogSequence;
        entryData.LogEntryQualifier = ptrEntry->LogEntryHeader.LogEntryQualifier;
        /* VF_ID is set to an invalid value to indicate that this event doesn't
         * correspond to a partulcar IOC. In the future, it may be set for events
         * that correspond with a given IOC. */
        entryData.VF_ID = 0xFF;
        /* Copy the data header to the beginning of the MPI entry's LogData
         * section. The data header is needed to provide context for the data
         * that follows. */
        memcpy( &entryData.LogData[0],
                &ptrEntry->LogDataHeader,
                sizeof(ptrEntry->LogDataHeader) );
        /* Copy the actual log data. Currently, data is truncated to fit the
         * MPI log entry's limitation. An ER has been submitted to increase
         * the entry's size (SCGCQ01135133). When the ER is completed (or
         * rejected), this code should be adjusted to increase (or condense)
         * the amount of data sent. */
        memcpy( &entryData.LogData[sizeof(ptrEntry->LogDataHeader)],
                &ptrEntry->Reserved,
                MIN( sizeof(ptrEntry->Reserved),
                     sizeof(entryData.LogData)-sizeof(ptrEntry->LogDataHeader)) );

        for (iocNum=0; iocNum<maxIocNum; iocNum++)
        {
            PTR_MSG_IOC ptrMsg;
            FMU_MID mid;
            HALI_PCIE_STATUS pcieStatus;

            /* Allocate a frame that will be automatically deallocated when it
             * is sent. */
            pcieStatus = haliFrameAlloc(FMUI_SUBSYSTEM_IOP, &ptrMsg, &mid, TRUE);
            if ( pcieStatus == HALI_PCIE_STATUS_SUCCESS )
            {
                const U32 msgLength = sizeof(MPI2_EVENT_NOTIFICATION_REPLY)
                                      + sizeof(entryData)
                                      - sizeof(ptrMsg->EventNotifyReply.EventData);
                /* Populate the MPI header data. Except for the IOC number, this
                 * is the same for each IOC to which it's sent. */
                ptrMsg->EventNotifyReply.EventDataLength = BYTES_TO_DWORDS(sizeof(entryData));
                ptrMsg->EventNotifyReply.Function = MPI2_FUNCTION_EVENT_NOTIFICATION;
                ptrMsg->EventNotifyReply.AckRequired = MPI2_EVENT_NOTIFICATION_ACK_NOT_REQUIRED;
                ptrMsg->EventNotifyReply.VF_ID = iocNum;
                ptrMsg->EventNotifyReply.IOCStatus = MPI2_IOCSTATUS_SUCCESS;
                ptrMsg->EventNotifyReply.Event = MPI2_EVENT_LOG_ENTRY_ADDED;

                /* Populate the event data with entryData, as populated earlier. */
                memcpy( ptrMsg->EventNotifyReply.EventData, &entryData, sizeof(entryData) );

                /* Send the frame. The send function also deallocates the frame. */
                haliMpiEventSend(iocNum, mid, ptrMsg, msgLength);
            }
        }
    }
}


/**
 *
 * @Name:   oemLogReadEntryHandler()
 *
 * @Description: This function is the OEM entry point for reading log entries.
 *               The log entry can be specified or relative.
 *
 * @param   PtrLogEntry - A pointer to a log entry structure to be filled in
 * @param   LogEntrySpec - Specifies how to look up the log entry.  The first
 *                         specifier means the oldest entry, while last means
 *                         the most recently added log.
 * @param   LogSequenceNumber - Specifies the log entry to get.  Used with the
 *                              log entry specs of specified and next.
 *
 * @return  Status of the log read
 *
 * @note    This function should not be called directly. Instead, call
 *          haliLogReadEntry(). Function has multiple returns.
 *
 *****************************************************************************/
LOG_STATUS oemLogReadEntryHandler( void *PtrLogEntry,
                                   LOG_RECORD_SPECIFIER LogEntrySpec,
                                   U32 LogSequenceNumber )
{
    PTR_HALI_LOG_ENTRY_NONE ptrSourceBuffer = NULL;
    U32 searchSequence = 0;
    U32 hdrSequence;
    LOG_STATUS status = LOG_STATUS_SUCCESS;
    LOG_STATUS nextStatus = LOG_STATUS_SUCCESS;

    /* OEM read log code here */

    /* Make sure the log is initialized. */
    if( (fwLogGetStatus() != LOG_STATUS_INITIALIZED) ||
        (PtrLogEntry == NULL) )
    {
        return LOG_STATUS_FAILED;
    }

    /* Check the Flash Region Status */
    status = oemLogCheckFlashRegionStatus();
    if( status != LOG_STATUS_SUCCESS )
    {
        return status;
    }

    /* Set up the command that is requested. */
    switch( LogEntrySpec )
    {
        case LOG_RECORD_FIRST:
            ptrSourceBuffer = gFwFaultVars.PtrLogHead;
            /* When the tail equals the head is a special case.  Tell the
             * caller that there are no more items on the list.
             */
            if( ptrSourceBuffer == gFwFaultVars.PtrLogTail )
            {
                if( gFwFaultVars.QueueMgmtFlags.u.Bits.LogEmpty ==
                    FW_FAULT_QUEUE_MGMT_FLAG_LOG_EMPTY )
                {
                    status = LOG_STATUS_REGION_EMPTY;
                }
                else
                {
                    status = LOG_STATUS_NO_MORE_ITEMS;
                }
            }
            break;
        case LOG_RECORD_LAST:
            ptrSourceBuffer = gFwFaultVars.PtrLogTail;
            status = LOG_STATUS_NO_MORE_ITEMS;
            break;
        case LOG_RECORD_SPECIFIED:
            searchSequence = LogSequenceNumber;
            break;
        case LOG_RECORD_NEXT:
            searchSequence = oemLogGetNextLogSequence(LogSequenceNumber);
            break;
    }

    /* If the source buffer is NULL, this must be a specified or next search,
     * in which case, do the search here to save a little code space.
     */
    if ( ptrSourceBuffer == NULL )
    {
        /*
         * Check if next entry needs to be read and valid cache entry is present.
         */
        if( (NULL != gPtrCachedSourceBuffer) &&
            (gCachedLogSequence == searchSequence) )
        {
            ptrSourceBuffer = gPtrCachedSourceBuffer;
            if( ptrSourceBuffer == gFwFaultVars.PtrLogTail )
            {
                status = LOG_STATUS_NO_MORE_ITEMS;
            }
        }
        else if( LOG_STATUS_SUCCESS == status )
        {
            ptrSourceBuffer = gFwFaultVars.PtrLogHead;

            /* The while loop now checks for all LOG_STATUS that can be returned
             * from fwLogIncrementQueuePointer().
             */
            while( LOG_STATUS_SUCCESS == status )
            {
                /* Lock while accessing flash */
                haliFlashLock( HALI_FLASH_ACCESS_READ );
                hdrSequence =   ptrSourceBuffer->LogEntryHeader.LogSequence;
                haliFlashUnlock( HALI_FLASH_ACCESS_READ );
                if ( hdrSequence == searchSequence )
                {
                    break;
                }
                status = fwLogIncrementQueuePointer(&ptrSourceBuffer, TRUE);
                /* Convert region changed to success because this code does not
                 * care when the region changes.
                 */
                if( status == LOG_STATUS_REGION_CHANGED )
                {
                    status = LOG_STATUS_SUCCESS;
                }
                else if( status == LOG_STATUS_NO_MORE_ITEMS )
                {
                    /*
                     * If status is LOG_STATUS_NO_MORE_ITEMS and the sequence
                     * not matched then send LOG_STATUS_ENTRY_NOT_FOUND.
                     */
                    /* Lock while accessing flash */
                    haliFlashLock( HALI_FLASH_ACCESS_READ );
                    hdrSequence =   ptrSourceBuffer->LogEntryHeader.LogSequence;
                    haliFlashUnlock( HALI_FLASH_ACCESS_READ );
                    if ( hdrSequence != searchSequence )
                    {
                        status = LOG_STATUS_ENTRY_NOT_FOUND;
                    }
                }
            }
        }
    }

    if ( (status == LOG_STATUS_SUCCESS) ||
         (status == LOG_STATUS_NO_MORE_ITEMS) )
    {
        U32 bufferOffset;
        HALI_FLASH_REGION_TYPE regionType;
        U32 sourceRegion;
        HALI_FLASH_STATUS fStatus;

        /* Find where the source buffer really is in flash. */
        sourceRegion = fwLogFlashFindMemoryRegion(ptrSourceBuffer);
        regionType = fwLogFlashConvertRegionType(sourceRegion);
        /* Calculate the offset of the buffer from the base of the flash. */
        bufferOffset =
            ((U32)ptrSourceBuffer -
             (U32)gFwFaultVars.PtrRegionPointers[sourceRegion].PtrRegionBase);

        /* Copy the block of memory that contains the buffer. */
        fStatus = haliFlashRegionRead((PU8)PtrLogEntry,
                                      regionType, bufferOffset,
                                      sizeof(HALI_LOG_ENTRY_NONE));
        if( fStatus != HALI_FLASH_SUCCESS )
        {
            status = LOG_STATUS_MEMORY_READ_ERROR;
        }

        if( LOG_STATUS_SUCCESS == status )
        {
            /*
             * Cache the next log sequence and next log entry. This helps in
             * improving performance when log needs to be read sequentially.
             */
            nextStatus = fwLogIncrementQueuePointer(&ptrSourceBuffer, TRUE);
            if( (LOG_STATUS_SUCCESS == nextStatus) ||
                (LOG_STATUS_REGION_CHANGED == nextStatus) ||
                (LOG_STATUS_NO_MORE_ITEMS == nextStatus) )
            {
                gPtrCachedSourceBuffer = ptrSourceBuffer;
                gCachedLogSequence = gPtrCachedSourceBuffer->LogEntryHeader.LogSequence;
            }
            else
            {
                gPtrCachedSourceBuffer = NULL;
                gCachedLogSequence = 0;
            }
        }
    }

    /* Relinquish after each log is read so that other threads have a chance at
     * resources and the watchdog timer doesn't expire.
     */
    haliOsThreadRelinquish();

    return status;
}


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
LOG_STATUS oemLogClearHandler( void )
{
    LOG_STATUS status = LOG_STATUS_MEMORY_WRITE_ERROR;
    /* OEM add log code here */

    /* Make sure the log is initialized. */
    if( fwLogGetStatus() != LOG_STATUS_INITIALIZED )
    {
        status = LOG_STATUS_FAILED;
    }
    else
    {
        status = fwLogFlashClearLog();
    }

    return status;
}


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
BOOL oemLogGetBufferParamHandler( PU32 PtrBufferSize )
{
    BOOL status = TRUE;

    if( PtrBufferSize == NULL )
    {
        status = FALSE;
    }
    else
    {
        *PtrBufferSize =
            gFwFaultVars.MaxLogEntries * sizeof(HALI_LOG_ENTRY_NONE);
    }

    return status;
}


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
 * @param   Size - The size of the buffer, which may be less than the size of
 *                 the log region
 *
 * @return  TRUE = Success
 *
 * @note    This function should not be called directly.  Instead, call
 *          haliLogCopyBuffer().
 *
 *****************************************************************************/
BOOL oemLogCopyBufferHandler( void *PtrDestinationBuffer,
                              U32 Offset, U32 Size )
{
    U32 bytesToCopy;
    U32 logSize;
    U32 bytesRemaining;
    S32 offsetRemaining;
    FW_HEALTH_LOG_FLASH_REGION_HEADER regionHeader;
    LOG_STATUS status = LOG_STATUS_FAILED;
    HALI_LOG_ENTRY_NONE logWalker;
    U16 currentSequence;
    U32 bufferIndex;

    haliLogGetBufferParameters(&logSize);

    if( ( ( Offset + Size ) > logSize) ||
        (PtrDestinationBuffer == NULL) )
    {
        return FALSE;
    }
    else
    {
        /* Make sure that the Destination buffer is reset */
        memset( PtrDestinationBuffer, 0, Size );
    }

    /* If the size of the read is 0, this is not an error, but also there is
     * no need to copy anything, so just return.
     */
    if( Size == 0 )
    {
        return TRUE;
    }

    status =
        fwLogFlashReadRegionHeader(
            &regionHeader,
            gFwFaultVars.QueueMgmtFlags.u.Bits.CurrentMemRegion);
    if( status == LOG_STATUS_SUCCESS )
    {
        /* Makes the assumption that reads will fall on record boundaries
         * and only request in record increments.
         */
        bytesRemaining = Size;
        offsetRemaining = Offset;
        bufferIndex = 0;

        /* Read the first record to start the process.
         * oemLogReadEntryHandler is being called directly instead of
         * the public API haliLogReadEntry because the log mutex is already
         * held when this function is called from haliLogCopyBuffer
         */
        status = oemLogReadEntryHandler( &logWalker, LOG_RECORD_FIRST, 0 );

        /* For zero offset copy the first log to data buffer
         */
        if( ( offsetRemaining == 0 ) &&
            ( status == LOG_STATUS_SUCCESS ||
               status == LOG_STATUS_NO_MORE_ITEMS ) )
        {
            bytesToCopy = MIN(sizeof(HALI_LOG_ENTRY_NONE),
                          bytesRemaining);
            memcpy(&(((PU8)PtrDestinationBuffer)[bufferIndex]),
                           &logWalker, bytesToCopy);
            bytesRemaining -= bytesToCopy;
            bufferIndex += bytesToCopy;
        }

        /* Keep walking the list while items remain. */
        while( bytesRemaining && (status == LOG_STATUS_SUCCESS) )
        {
            if( bytesRemaining )
            {
                /* This walks through the offset to find the starting
                 * point.
                 */
                offsetRemaining -= sizeof(HALI_LOG_ENTRY_NONE);
                currentSequence = logWalker.LogEntryHeader.LogSequence;
                /* oemLogReadEntryHandler is being called directly instead of
                 * the API function haliLogReadEntry because the log mutex is already
                 * held when this function is called from haliLogCopyBuffer
                 */
                status = oemLogReadEntryHandler(&logWalker,
                                          LOG_RECORD_NEXT,
                                          currentSequence);
            }

            /* Only when the offset has been walked do we start the copy,
             * otherwise, just walk.
             */
            if ( offsetRemaining <= 0 )
            {
                /* This copies the data to the buffer, one entry at a
                 * time.
                 */
                bytesToCopy = MIN(sizeof(HALI_LOG_ENTRY_NONE),
                                  bytesRemaining);
                memcpy(&(((PU8)PtrDestinationBuffer)[bufferIndex]),
                       &logWalker, bytesToCopy);
                bytesRemaining -= bytesToCopy;
                bufferIndex += bytesToCopy;
            }
        }
    }

    /* The no more items return status is possible if the entire list was
     * read.
     */
    if ( status == LOG_STATUS_SUCCESS || status == LOG_STATUS_NO_MORE_ITEMS  ||
         status == LOG_STATUS_REGION_EMPTY )
    {
        return TRUE;
    }
    return FALSE;
}


/**
 *
 * @Name:   oemTraceInitialize()
 *
 * @Description: This function initializes the tracing callbacks and
 *               calls the HALI tracing initialization function.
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
                         U32 PreemptionThreshold )
{
    HALI_OS_HANDLE threadHdl;
    HALI_OS_STATUS status;
    PU8 ptrThreadStk;
    PTR_HALI_MFG_CONFIG_HEALTH_TRACING ptrSettings;

    /* Perform dependency check */
    haliDepCheckModuleDependency( haliDepGetHalDependencyContext(),
                                  HALI_DEP_TRACING_ID,
                                  HALI_DEP_TRACING_DEPENDENCY_LIST );

    /*  Written as a do-while as an easy way of coming out of the initialization
     *  sequence by doing a break;
     */
    do
    {
        /* If the incoming page isn't valid, return. */
        if( PtrHealthConfig == NULL )
        {
            haliAssert( FALSE, FAULT_CODE_BUG );
            break;
        }
        /* Provide easier access to TraceSettings */
        ptrSettings = &(PtrHealthConfig->TracingSettings);

        /* If the trace buffer size is less than 2 entries, fail.  The trace
         * buffer is turned off by setting the size to 0.
         */
        if( ptrSettings->TraceBufferSize <
            2*((HALI_TRACE_MAX_PARAMETERS_PER_ENTRY + 1) * sizeof(U32)) )
        {
            haliAssert( FALSE, FAULT_CODE_BUG );
            break;
        }

        /* At a minimum, two trace slices must be available for ping-ponging
         * diagnostic buffer updates. Invalid values are corrected here rather
         * than aborting trace initialization. */
        if( ptrSettings->TraceNumSlices < 2 )
        {
            ptrSettings->TraceNumSlices = 2;
        }
        gFwFaultVars.TraceSliceSize = ptrSettings->TraceBufferSize / ptrSettings->TraceNumSlices;

        /* Each trace buffer slice must be large enough to hold a single entry.
         * Invalid values are corrected rather than aborting trace initialization. */
        if( gFwFaultVars.TraceSliceSize < (HALI_TRACE_MAX_PARAMETERS_PER_ENTRY + 1) * sizeof(U32) )
        {
            /* Bring up slice size to fit a full entry */
            gFwFaultVars.TraceSliceSize = (HALI_TRACE_MAX_PARAMETERS_PER_ENTRY + 1);
        }

        /* If the trace initialization fails, tracing is not enabled. */
        if( haliTraceInitializeTracing( ptrSettings->TraceOptions.SeverityThreshold,
                                       ptrSettings->TraceOptions.CompressThreshold ) != FALSE )
        {
            /* Allocate space for the trace buffer. The config page regions map
             * directly to the memory IDs, such as HALI_MEMORY_ID_IMEM.
             */
            gFwFaultVars.PtrTraceRegionBase =
                haliMalloc( ptrSettings->TraceOptions.MemRegion, ptrSettings->TraceBufferSize);

            if( gFwFaultVars.PtrTraceRegionBase == NULL )
            {
                haliAssert( FALSE, FAULT_HAL_MEMORY_ALLOC_FAILED );
                break;
            }

            /* Load the current configuration of the masks using the existing
             * worker functions.
             */
            haliTraceUpdateTraceMask( HALI_PRINT_SUBSYS_HALI, ptrSettings->HaliTraceMask);
            haliTraceUpdateTraceMask( HALI_PRINT_SUBSYS_FW_CORE, ptrSettings->FwCoreTraceMask);
            haliTraceUpdateTraceMask( HALI_PRINT_SUBSYS_SES, ptrSettings->SesTraceMask);
            haliTraceUpdateTraceMask( HALI_PRINT_SUBSYS_PMG, ptrSettings->PmgTraceMask);
            haliTraceUpdateTraceMask( HALI_PRINT_SUBSYS_BPL, ptrSettings->BplTraceMask);
            haliTraceUpdateTraceMask( HALI_PRINT_SUBSYS_OEM, ptrSettings->OemTraceMask);
            haliTraceUpdateTraceMask( HALI_PRINT_SUBSYS_OOBSHIM, ptrSettings->OobTraceMask);
            haliTraceUpdateTraceMask( HALI_PRINT_SUBSYS_SPI, ptrSettings->SpiTraceMask);
            haliTraceUpdateTraceMask( HALI_PRINT_SUBSYS_SECURITY, ptrSettings->SecTraceMask);
            haliTraceUpdateTraceMask( HALI_PRINT_SUBSYS_SMM, ptrSettings->SmmTraceMask);

            /* Register the callbacks. */
            haliTraceRegisterCallbacks(oemTraceStoreTrace,
                                       oemTraceGetBufferParameters,
                                       oemTraceCopyBuffer,
                                       oemTraceClearTrace,
                                       oemTraceGetEntryCount );

            /* Register the callbacks for trace decode buffer access. */
            haliTraceDecodeBufferRegisterCallbacks( oemTraceDecodeGetBufferSize,
                                                    oemTraceDecodeBufferReadValidate,
                                                    oemTraceDecodeBufferRead,
                                                    oemTraceDecodeBufferReadEnd );

            gFwFaultVars.PtrTraceRegionEnd =
                (PU32)((U32)gFwFaultVars.PtrTraceRegionBase + ptrSettings->TraceBufferSize);
            gFwFaultVars.PtrTraceTail = gFwFaultVars.PtrTraceRegionBase;
            /* Initialize the trace buffer to zero, which enables
             * fwTraceAdvanceOneEntry() to advance over the empty
             * space without interpreting the default logical
             * garbage as entry data */
            memset( gFwFaultVars.PtrTraceRegionBase, 0, ptrSettings->TraceBufferSize );

            /* PtrLastDiagBufferUpdate is used to determine the last position
             * from which the diag buffers were updated. At init, this is
             * set to the tail, indicating nothing has yet been copied. */
            gFwFaultVars.PtrLastDiagBufferUpdate = gFwFaultVars.PtrTraceTail;

            /* Advance the head pointer by a dword beyond the tail.  The trace buffer
             * is always treated as "full".  In the beginning, it is full of invalid
             * entries, but the pointer management is the same for the entire life of
             * the buffer.
             */
            gFwFaultVars.PtrTraceHead = gFwFaultVars.PtrTraceTail + 1;
            gFwFaultVars.TraceEntryCount = 0;

            /* Prepare the trace strings from each subsystem */
            if( fwTracePrepareDatabase() == FALSE )
            {
                haliFree( gFwFaultVars.PtrTraceRegionBase );
                gFwFaultVars.PtrTraceRegionBase = NULL;
                haliAssert( FALSE, FAULT_CODE_BUG );
                break;
            }
            /* From this point, the traces are initialized and can be used.
             * Further initialization will be performed on the diagnostic
             * buffer update thread, but if that initialization fails, local
             * traces will still be enabled. */
            gFwFaultVars.TraceInitialized = TRUE;

            /* Initialize the diagnostic buffer wait flags, which are used
             * to let the diagBuff know entries have been added, the trace
             * has been cleared, or the trace pointers have wrapped the
             * diagnostic buffer pointer. */
            gFwFaultVars.DiagBuffWaitEvent = haliOSAllocateObject( HALI_MEMORY_ID_IMEM,
                                                                   HALI_OS_EVENT_GROUP );
            if( HALI_OS_OBJ_ALLOC_SUCCESS(gFwFaultVars.DiagBuffWaitEvent) )
            {
                if( haliOsCreateEventGroup(gFwFaultVars.DiagBuffWaitEvent, "DiagBuff Event Flags")
                        != HALI_OS_SUCCESS )
                {
                    haliOsReleaseObject(gFwFaultVars.DiagBuffWaitEvent);
                    haliAssert( FALSE, FAULT_CODE_BUG );
                    break;
                }
            }

            /* The trace clear event flag is set to trigger the thread to
             * initialize its starting pointers to the buffer clear state. */
            haliOsEventFlagsSet( gFwFaultVars.DiagBuffWaitEvent,
                                 TRACE_DIAGBUFF_EVENT_CLEAR,
                                 HALI_OS_ANY );

            threadHdl = haliOSAllocateObject(HALI_MEMORY_ID_IMEM, HALI_OS_THREAD);
            ptrThreadStk = (PU8)malloc(TRACE_DIAGBUFF_THREAD_STACK_SZ);
            if( threadHdl == HALI_OS_INVALID_HANDLE  ||  ptrThreadStk == NULL )
            {
                free(ptrThreadStk);
                haliOsDeleteEventGroup( gFwFaultVars.DiagBuffWaitEvent );
                if( threadHdl != HALI_OS_INVALID_HANDLE )
                {
                    haliOsReleaseObject( threadHdl );
                }
                haliAssert( FALSE, FAULT_CODE_BUG );
                break;
            }
            status = haliOsThreadCreate( threadHdl,
                                         "Diag Buff Update",
                                         fwTraceDiagBufferThread,
                                         0, // Input param
                                         ptrThreadStk,
                                         TRACE_DIAGBUFF_THREAD_STACK_SZ,
                                         ThreadPriority,
                                         PreemptionThreshold,
                                         0, // Time slice
                                         HALI_OS_AUTO_START_ENABLE);
            if( status != HALI_OS_SUCCESS )
            {
                haliOsDeleteEventGroup( gFwFaultVars.DiagBuffWaitEvent );
                haliOsReleaseObject( threadHdl );
                free(ptrThreadStk);
                haliAssert( FALSE, FAULT_CODE_BUG );
                break;
            }
        }

        /* Tracing initialized */
        haliDepSetModuleInitialized( haliDepGetHalDependencyContext(),
                                     HALI_DEP_TRACING_ID );
    } while(0);

}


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
 * @note This function should only be used from within fwHealth.c.
 *       Interrupts must be disabled prior to calling this function.
 *
 *****************************************************************************/
BOOL oemTraceClearTrace( void )
{
    BOOL success = TRUE;

    if( gFwFaultVars.PtrTraceRegionBase == NULL )
    {
        success = FALSE;
    }
    else
    {
        /* Clear the memory. */
        memset(gFwFaultVars.PtrTraceRegionBase, 0,
               ((PU8)gFwFaultVars.PtrTraceRegionEnd - (PU8)gFwFaultVars.PtrTraceRegionBase)
                );

        gFwFaultVars.PtrTraceTail = gFwFaultVars.PtrTraceRegionBase;
        /* Signal the trace clear to the diag buffer update thread */
        haliOsEventFlagsSet( gFwFaultVars.DiagBuffWaitEvent,
                             TRACE_DIAGBUFF_EVENT_CLEAR,
                             HALI_OS_ANY );

        /* Advance the head pointer by a dword beyond the tail.  The trace buffer
         * is always treated as "full".  In the beginning, it is full of invalid
         * entries, but the pointer management is the same for the entire life of
         * the buffer.
         */
        gFwFaultVars.PtrTraceHead = gFwFaultVars.PtrTraceTail + 1;
        gFwFaultVars.TraceEntryCount = 0;
    }

    return(success);
}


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
 *        Interrupts must be disabled prior to calling this function.
 *
 *****************************************************************************/
BOOL oemTraceStoreTrace( PU32 PtrTraceArray, U32 NumDwords )
{
    U32 remainingDwords;
    BOOL status = TRUE;
    PTR_HALI_TRACE_ENTRY_0 ptrEntryHeader;
    U32 oldDiagDist, newDiagDist;

    /* Guard against a bad input or against an uninitialized trace. */
    if( (PtrTraceArray == NULL) || (NumDwords == 0) ||
        (gFwFaultVars.TraceInitialized == FALSE) )
    {
        status = FALSE;
    }

    /* If buffer full then no more trace entries can be added. Buffer full
     * condition only happens in nowrap mode.
     */
    if( haliTraceGetBufferFull() == TRUE )
    {
        status = FALSE;
    }

    /* Record distance from last diag buffer update to tail */
    oldDiagDist = fwTraceBufferDistanceCalc( gFwFaultVars.PtrLastDiagBufferUpdate,
                                             gFwFaultVars.PtrTraceTail );

    /* Find the distance from the tail to the head, in dwords. Advance the
     * head until there is enough space for the entry.
     */
    while( (fwTraceBufferDistanceCalc(gFwFaultVars.PtrTraceTail,
                                      gFwFaultVars.PtrTraceHead) < NumDwords)
           && (status == TRUE) )
    {
        U32 dwordsAdvanced;
        dwordsAdvanced = fwTraceAdvanceOneEntry( &gFwFaultVars.PtrTraceHead );
        if( dwordsAdvanced == 0 )
        {
            /* Couldn't advance; buffer must be full */
            status = FALSE;
        }
        else if( (gTraceDecodeReadContext.UpdateDecodeTraceReadContext) &&
                 (gTraceDecodeReadContext.OffsetOfNextChunk >= 0) )
        {
            /* The decoded trace buffer access is under progress. Adjust the OffsetOfNextChunk
             * by number of bytes the head is advanced. */
            gTraceDecodeReadContext.OffsetOfNextChunk -= ( dwordsAdvanced * sizeof(U32) );
        }
    }

    if( status == TRUE )
    {
        /* Add the entry, see if the buffer needs to wrap. */
        remainingDwords = NumDwords;
        while( remainingDwords )
        {
            *gFwFaultVars.PtrTraceTail = PtrTraceArray[NumDwords - remainingDwords];
            gFwFaultVars.PtrTraceTail++;
            remainingDwords--;
            if( gFwFaultVars.PtrTraceTail >= gFwFaultVars.PtrTraceRegionEnd )
            {
                /* The tail pointer has wrapped around the end of the region */
                gFwFaultVars.PtrTraceTail = gFwFaultVars.PtrTraceRegionBase;
            }
        }

        /* Increment trace entry count for each non timestamp entry in
         * PtrTraceArray.
         */
        remainingDwords = NumDwords;
        ptrEntryHeader = (PTR_HALI_TRACE_ENTRY_0)PtrTraceArray;
        while( remainingDwords )
        {
            if( ( ptrEntryHeader->Header.u.Dword != 0 ) &&
                ( ptrEntryHeader->Header.u.Bytes.Subsystem != HALI_PRINT_SUBSYS_TSTAMP ) )
            {
                gFwFaultVars.TraceEntryCount++;
            }
            /* If a zeroed header is encountered, stop incrementing TraceEntryCount */
            else if( ptrEntryHeader->Header.u.Dword == 0 )
            {
                /* This should never happen, and means that there is invalid
                 * data in PtrTraceArray or that NumDwords is wrong.
                 */
                haliAssert(FALSE, FAULT_CODE_BUG);
                break;
            }

            remainingDwords -= ( ptrEntryHeader->Header.u.Bytes.NumArguments +
                                 TRACE_HEADER_DWORDS );
            ptrEntryHeader += ( ptrEntryHeader->Header.u.Bytes.NumArguments +
                                TRACE_HEADER_DWORDS );

            /* Protect against wrapping U32 in case of a problem in buffer data */
            if( remainingDwords > NumDwords )
            {
                break;
            }
        }

        /* Determine whether PtrTraceTail has wrapped the diag buffer update
         * thread pointer, PtrLastDiagBufferUpdate. */
        newDiagDist = fwTraceBufferDistanceCalc( gFwFaultVars.PtrLastDiagBufferUpdate,
                                                 gFwFaultVars.PtrTraceTail );
        if( oldDiagDist > newDiagDist )
        {
            /* If the new distance is smaller, we've wrapped the diag buffer thread */
            haliOsEventFlagsSet( gFwFaultVars.DiagBuffWaitEvent,
                                 TRACE_DIAGBUFF_EVENT_WRAPPED,
                                 HALI_OS_ANY );
        }

        /* Let the diagnostic buffer update thread know the trace buffer changed */
        haliOsEventFlagsSet( gFwFaultVars.DiagBuffWaitEvent,
                             TRACE_DIAGBUFF_EVENT_UPDATE,
                             HALI_OS_ANY );
    }

    return status;
}


/**
 *
 * @Name:   updateTimestampEntries()
 *
 * @Description: Helper function for oemTraceModifyTimeStamp(). It goes over
 *               a range of the trace buffer and updates each timestamp entries
 *
 * @param PtrEntryStart - Pointer to the starting entry to update in the trace buffer
 * @param PtrEntryEnd - Pointer to the ending entry to update in the trace buffer
 * @param TimeSkew - The time skew between the Switch and the Host time. This
 *                   will be added to all the timestamps in the traces to make them
 *                   relative to the Host time. (milliseconds)
 * @param  Operation - Add/subtract. This tells whether the skew is +ve or -ve. We cannot
 *                     pass a Negative number via U64. So we need this.
 * @param PtrOffset - Pointer, if non-NULL, to an U32 to store the starting offset
 *                   (in DWs) from the region's base in case an entry wraps at region's end
 *
 * @retval  LOG_STATUS_INVALID_REGION - One or both pointers provided is invalid
 * @retval  LOG_STATUS_SUCCESS - Update is successful
 *
 * @note  This function should not be called directly, but only from
 *        oemTraceModifyTimeStamp().
 *
*****************************************************************************/
LOG_STATUS updateTimestampEntries(
    PU32    PtrEntryStart,
    PU32    PtrEntryEnd,
    U64     TimeSkew,
    S8      Operation,
    PU32    PtrOffset)
{
    PTR_HALI_TRACE_ENTRY_0 ptrEntryHeader = NULL;
    PTR_HALI_TRACE_ENTRY_2 ptrEntry2 = NULL;
    U32     entrySize = 0, distance = 0;
    PU32    ptrParam = NULL;
    U64     newTime;

    if ( !PtrEntryStart || !PtrEntryEnd )
    {
        return LOG_STATUS_INVALID_REGION;
    }

    // offset defaults to 0
    if (PtrOffset != NULL)
    {
        *PtrOffset = 0;
    }

    while ( PtrEntryStart < PtrEntryEnd )
    {
        ptrEntryHeader = (PTR_HALI_TRACE_ENTRY_0)PtrEntryStart;

        // distance in dwords from the region's end
        distance = gFwFaultVars.PtrTraceRegionEnd - PtrEntryStart;

        // size of this trace entry
        entrySize = ptrEntryHeader->Header.u.Bytes.NumArguments + TRACE_HEADER_DWORDS;

        // determine offset from region's base for the next entry if an entry wraps
        if ( (PtrOffset != NULL) && (distance < entrySize) )
        {
            *PtrOffset = entrySize - distance;
        }

        // update timestamp entries

        if ( (ptrEntryHeader->Header.u.Bytes.Subsystem == HALI_PRINT_SUBSYS_TSTAMP) &&
            (ptrEntryHeader->Header.u.Bytes.NumArguments == 2) )
        {
            ptrEntry2 = (PTR_HALI_TRACE_ENTRY_2)PtrEntryStart;

            if (distance >= 3)  // entrySize 3 for a timestamp entry
            {
                // we have a full timestamp entry
                newTime.Field.High = ptrEntry2->Parameter0;
                newTime.Field.Low = ptrEntry2->Parameter1;
                if (Operation > 0)
                {
                    newTime.Value += TimeSkew.Value;
                }
                else
                {
                    newTime.Value -= TimeSkew.Value;
                }
                ptrEntry2->Parameter0 = newTime.Field.High;
                ptrEntry2->Parameter1 = newTime.Field.Low;
            }
            else
            {
                // not enough dwords to fit a full timestamp entry; it wraps
                // at region's end and continues from the region's base
                ptrParam = gFwFaultVars.PtrTraceRegionBase;

                if (distance == 2) // two dwords until region's end
                {
                    // the entry's header and Parameter0 take up the last two dwords;
                    // Parameter1 starts at the region's base
                    newTime.Field.High = ptrEntry2->Parameter0;
                    newTime.Field.Low = *ptrParam;
                    if (Operation > 0)
                    {
                        newTime.Value += TimeSkew.Value;
                    }
                    else
                    {
                        newTime.Value -= TimeSkew.Value;
                    }
                    ptrEntry2->Parameter0 = newTime.Field.High;
                    *ptrParam = newTime.Field.Low;
                }
                else if (distance == 1) // one dword until region's end
                {
                    // the entry's header takes up the last dword of the region;
                    // Parameter0 start at the region's base

                    // Parameter0 of the entry
                    newTime.Field.High = *ptrParam;
                    // Parameter1 of the entry
                    newTime.Field.Low = *(ptrParam + 1);
                    if (Operation > 0)
                    {
                        newTime.Value += TimeSkew.Value;
                    }
                    else
                    {
                        newTime.Value -= TimeSkew.Value;
                    }
                    *ptrParam = newTime.Field.High;
                    ptrParam++;
                    *ptrParam = newTime.Field.Low;
                }
            }
        }
        PtrEntryStart += entrySize;
    }

    return LOG_STATUS_SUCCESS;
}


/**
 *
 * @Name:   oemTraceModifyTimeStamp()
 *
 * @Description: This function is the OEM callback for modifying the TimeStamp
 * so that the traces from the switch are modified to reflect the Host Time.
 *
 * @param TimeSkew - The time skew between the Switch and the Host time. This
 * will be added to all the timestamps in the traces to make them relative to
 * the Host time. (milliseconds)
 * @param  Operation Add/subtract. This tells whether the skew is +ve or -ve. We cannot
 * pass a Negative number via U64. So we need this.
 *
 * @retval  LOG_STATUS_INVALID_REGION - TimeSkew is 0, no update is needed
 * @retval  LOG_STATUS_UNINITIALIZED - Trace is not initialized, no update is needed
 * @retval  LOG_STATUS_FAILED - Acquire trace lock fail, no update
 * @retval  LOG_STATUS_SUCCESS - Update is successful
 *
 * @note  This function should not be called directly, but only from the
 *        TracePrint functions.
 *        Interrupts must be disabled prior to calling this function.
 *
 *****************************************************************************/
LOG_STATUS oemTraceModifyTimeStamp( U64 TimeSkew , S8 Operation)
{
    LOG_STATUS status = LOG_STATUS_SUCCESS;
    PU32    ptrEntryStart, ptrEntryEnd;
    BOOL    trace_wrapped = FALSE;
    U32     offset = 0;

    /* Guard against a bad input or against an uninitialized trace. */
    if ( TimeSkew.Value == 0 )
    {
        return LOG_STATUS_INVALID_REGION;
    }

    if ( gFwFaultVars.TraceInitialized == FALSE )
    {
        return LOG_STATUS_UNINITIALIZED;
    }

    /* Grab the trace mutex to ensure exclusive access. */

    if ( haliTraceGetTraceBufferLock() == TRUE )
    {
        ptrEntryStart = gFwFaultVars.PtrTraceHead;
        ptrEntryEnd = gFwFaultVars.PtrTraceTail;

        /* Modify the TimeStamps in the Trace entries   */
        if ( gFwFaultVars.PtrTraceTail <= gFwFaultVars.PtrTraceHead ) /*  Wrapping has happened so proceed with straight first */
        {
            ptrEntryEnd = gFwFaultVars.PtrTraceRegionEnd;
            trace_wrapped = TRUE;
        }

        status = updateTimestampEntries(ptrEntryStart, ptrEntryEnd, TimeSkew, Operation, &offset);

        if (status == LOG_STATUS_SUCCESS)
        {
            if ( trace_wrapped)   /* Head and Tail have wrapped. Let us process the 2nd part */
            {
                ptrEntryStart = gFwFaultVars.PtrTraceRegionBase + offset;
                ptrEntryEnd = gFwFaultVars.PtrTraceTail;

                status = updateTimestampEntries(ptrEntryStart, ptrEntryEnd, TimeSkew, Operation, NULL);
            }
        }

        /* Release the trace mutex lock */
        haliTraceReleaseTraceBufferLock();

        return status;
    }

    // acquire trace buffer lock fail
    return LOG_STATUS_FAILED;

}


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
BOOL oemTraceGetBufferParameters( PU32 PtrBufferSize, BOOL DataOnly )
{
    U8 num;

    if( PtrBufferSize != NULL )
    {
        /* Interrupts are not disabled for this assignment because the
         * region base and end do not change outside of initialization */
        *PtrBufferSize = (U32)((PU8)gFwFaultVars.PtrTraceRegionEnd -
                            (PU8)gFwFaultVars.PtrTraceRegionBase);
        if( DataOnly == FALSE )
        {
            /* Add the size of the header */
            *PtrBufferSize += sizeof(HALI_TRACE_BUFFER_HEADER);

            /* Add the size of all of the string array headers */
            *PtrBufferSize +=
                (HALI_PRINT_SUBSYS_MAX *
                 (sizeof(HALI_TRACE_BUFFER_STRINGS_IMAGE) - sizeof(PU8)));

            /* Add the size of the string arrays */
            for( num = 0; num < HALI_PRINT_SUBSYS_MAX; num++ )
            {
                *PtrBufferSize += fwTraceArraySize( num,
                                             gFwTraceSubsystemMaxIndexArray[num] );
            }

            /* Align the size */
            if( MOD_BY_4(*PtrBufferSize) )
            {
                *PtrBufferSize += ( 4 - MOD_BY_4(*PtrBufferSize) ) ;
            }

        }
        return TRUE;
    }

    return FALSE;
}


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
U32 oemTraceGetEntryCount( void )
{
    U32 traceCount = 0;

    /* Interrupts are not disabled because a U32 read occurs in a single
     * instruction and is considered atomic on single-processor systems
     * for aliged reads. */
    traceCount = gFwFaultVars.TraceEntryCount;

    return traceCount;
}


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
 *        As mentioned in the calling function's notes, the trace buffer
 *        lock must be enabled during the call, disabling buffer access.
 *        This function has multiple returns.
 *
 *****************************************************************************/
BOOL oemTraceCopyBuffer( void *PtrBuffer, U32 Offset, U32 Size, BOOL DataOnly )
{
    U32 traceLength;
    U32 remainder;
    PU32 ptrRegion1 = NULL;
    PU32 ptrRegion2 = NULL;
    U32  region1Len;
    U32  region2Len = 0;
    BOOL successStatus;

    successStatus = haliTraceGetBufferParameters(&traceLength, DataOnly);

    if( gFwFaultVars.TraceInitialized == FALSE  ||  successStatus == FALSE )
    {
        return FALSE;
    }

    /* Set the size of the requested buffer to the max available based on the
     * trace length.
     */
    if( traceLength < (Offset + Size ))
    {
        Size = traceLength - Offset;
    }

    /* If this is not DataOnly, then fill in the header. */
    if( DataOnly == FALSE )
    {
        U32 offsetRemaining = Offset;
        remainder = fwTraceCopyHeader(PtrBuffer, &offsetRemaining, Size);
        /* Add the amount of the buffer used to the buffer pointer, so that it
         * will be ready to take the data.  The buffer pointer can be changed
         * because it was passed by value.  Also, add the remainder to Size to
         * determine how much buffer is left.
         */
        if( remainder > Size )
        {
            Size = 0;
        }
        else
        {
            Size -= remainder;
        }
        PtrBuffer = (void *)((PU8)PtrBuffer + remainder);
        Offset = offsetRemaining;
    }
    if( Size )
    {
        /* If the starting offset forces a wrap around. */
        if( ((PU8)gFwFaultVars.PtrTraceHead + Offset) >=
            (PU8)gFwFaultVars.PtrTraceRegionEnd )
        {
            /* Figure out how much of the size is at the top of the memory region.*/
            remainder = (PU8)gFwFaultVars.PtrTraceRegionEnd -
                (PU8)gFwFaultVars.PtrTraceHead;
            /* Figure out base offset for the copy. */
            ptrRegion1 =
                (PU32)(((PU8)gFwFaultVars.PtrTraceRegionBase) + (Offset - remainder));
            region1Len = Size;
        }
        /* Else, the read at least starts before the buffer wraps. */
        else
        {
            /* The start of region 1 is at the head + offset for sure. */
            ptrRegion1 = (PU32)(((PU8)gFwFaultVars.PtrTraceHead) + Offset);

            /* See if the read of this region is going to run off the end of the
             * buffer.
             */
            if( ((PU8)ptrRegion1 + Size) > ((PU8)gFwFaultVars.PtrTraceRegionEnd) )
            {
                /* Get the length of this first region. */
                region1Len =
                    ((PU8)gFwFaultVars.PtrTraceRegionEnd) - ((PU8)ptrRegion1);
                /* In this case, a second copy is needed, so set up the parameters
                 * for that copy.
                 */
                ptrRegion2 = gFwFaultVars.PtrTraceRegionBase;
                region2Len = Size - region1Len;
            }
            /* Else, the buffer does not run off the end of the region */
            else
            {
                region1Len = Size;
            }
        }

        /* Copy the buffer */
        if( ptrRegion1 )
        {
            memcpy(PtrBuffer, ptrRegion1, region1Len);
        }
        if( ptrRegion2 )
        {
            memcpy(((PU8)PtrBuffer) + region1Len, ptrRegion2, region2Len);
        }
    }

    return TRUE;
}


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
BOOL oemLogDecodeBufferReadValidate( U32 Offset, U32 Size )
{
    BOOL status = FALSE;
    HALI_LOG_ENTRY_NONE logEntry;
    U32 decodeSize = 0, offsetRemaining = Offset;
    LOG_STATUS logStatus;

    /* Read Validates prepares the context info for given read
     * request.
     * 1. for given offset request, traverse the log entries,
     * decode them and reach the end of offset.
     * 2. Save the last decoded entry info into context once you
     * traverse the offset.
     *
     * Context Info:
     * a. CurrentEntryDecodeSize - the actual decoded size of
     * current log entry.
     * b. CurrentEntryOffsetToSend - Offset in the current decode
     * log entry from which read data is to be given
     * c. IsLastEnryReached - Last log entry has reached,
     * d. PtrDecodeLogEntry - Ptr to malloced buffered which at any
     * given time stores decoded data for single log entry.
     */

    if( ( gLogDecodeReadContext.PtrCurrentDecodedEntry =
        (char *)calloc( 1, MAX_LOG_ENTRY_DECODE_SIZE )) == NULL )
    {
        return status;
    }
    logStatus = oemLogReadEntryHandler( &logEntry, LOG_RECORD_FIRST, 0 );
    do
    {
        if( !( ( logStatus == LOG_STATUS_SUCCESS ) ||
               ( logStatus == LOG_STATUS_NO_MORE_ITEMS ) ) ||
             ( ( decodeSize = fwLogDecodeEntry(gLogDecodeReadContext
                 .PtrCurrentDecodedEntry, (PU8)&logEntry, FW_DECODE_DETAIL) ) == 0 ) )
        {
            /**
             *  Valid log entry not found.
             */
            if( logStatus == LOG_STATUS_REGION_EMPTY )
            {
                /* log region is empty this should not be seen as error. */
                status = TRUE;
                gLogDecodeReadContext.IsDataAvailable = FALSE;
            }
            break;
        }

        if( ( offsetRemaining > decodeSize ) )
        {
            /* offset has traversed existing decoded data, read next
             * available entry */
            offsetRemaining -= decodeSize;
            if( logStatus == LOG_STATUS_SUCCESS )
            {
                /* Read the next available log entry */
                logStatus = oemLogReadEntryHandler( &logEntry,
                LOG_RECORD_NEXT, logEntry.LogEntryHeader.LogSequence );
            }
            else
            {
                /* Offset requesting the log decode data has reached beyond the
                 * last valid log entry. */
                break;
            }
        }
        else
        {
            /* Offset has been traversed. update the context  */
            gLogDecodeReadContext.CurrentEntryDecodeSize = decodeSize;
            gLogDecodeReadContext.CurrentEntryOffsetToSend = offsetRemaining;

            if( logStatus == LOG_STATUS_NO_MORE_ITEMS )
            {
                if( offsetRemaining == decodeSize )
                {
                    break;
                }
                /* Destination buffer can be filled with decode data only from
                 * current decode entry */
                gLogDecodeReadContext.IsLastEntryReached = TRUE;
            }

            /* Offset has been traversed and valid read data is
             * available for given request. */
            offsetRemaining = 0;
            status = TRUE;
            /* Destination buffer will start reading data from this
             * entry onwards. */
            memcpy( &gLogDecodeReadContext.CurrentLogEntry, &logEntry,
                    sizeof(HALI_LOG_ENTRY_NONE) );
            gLogDecodeReadContext.IsDataAvailable = TRUE;
        }
    }while(offsetRemaining);

    if( ( status == FALSE ) )
    {
        /* Clean up the context, Validation failed */
        free( gLogDecodeReadContext.PtrCurrentDecodedEntry );
        memset( &gLogDecodeReadContext, 0,
               sizeof(FW_HEALTH_LOG_DECODE_COPY_CONTEXT) );

    }
    return status;
}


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
BOOL oemLogDecodeBufferRead( void * PtrBuffer, U32 Offset, U32 Size )
{
    BOOL status = TRUE;

    U32 sizeRemaining = Size, decodeSize;
    PU8 ptrSrcBuffer;
    LOG_STATUS logStatus;
    HALI_LOG_ENTRY_NONE logEntry;
    U32 dataSzInCurrentEntry;

    /* Perform parameter validation */
    if( PtrBuffer == NULL )
    {
        return FALSE;
    }
    /* Read request will use the context info prepared by
     * ReadValidate. Using this info it will fill up the actual
     * decode data. read buffer will use the buffer allocated from
     * ReadValidate for decoding the log entry and filling up
     * the destination buffer.
     * The context info will be reset in Readend and the internally
     * allocated buffer will also be freed in ReadEnd.
     */

    memset(PtrBuffer, 0, Size );
    if( gLogDecodeReadContext.IsDataAvailable == FALSE )
    {
        /* Data is not available, simply return with success status
         * "No Data" is not reported as error. */
        return status;
    }
    while( sizeRemaining )
    {
        dataSzInCurrentEntry = gLogDecodeReadContext.CurrentEntryDecodeSize -
                            gLogDecodeReadContext.CurrentEntryOffsetToSend;

        ptrSrcBuffer = (PU8)gLogDecodeReadContext.PtrCurrentDecodedEntry +
                           gLogDecodeReadContext.CurrentEntryOffsetToSend;
        if( sizeRemaining > dataSzInCurrentEntry )
        {
            memcpy( PtrBuffer, ptrSrcBuffer, dataSzInCurrentEntry );
            sizeRemaining -= dataSzInCurrentEntry;
            PtrBuffer = (PU8)PtrBuffer + dataSzInCurrentEntry;
            if( gLogDecodeReadContext.IsLastEntryReached == TRUE )
            {
                /* Last entry for decode data is already given, we should break
                 * from the loop, */
                gLogDecodeReadContext.CurrentEntryDecodeSize = 0;
                gLogDecodeReadContext.CurrentEntryOffsetToSend = 0;
                gLogDecodeReadContext.IsDataAvailable = FALSE;
                break;
            }
            /* Read Next log Entry */
            logEntry = gLogDecodeReadContext.CurrentLogEntry;
            logStatus = oemLogReadEntryHandler( &logEntry,
              LOG_RECORD_NEXT, logEntry.LogEntryHeader.LogSequence );
             if( ( ( logStatus == LOG_STATUS_SUCCESS ) ||
                    ( logStatus == LOG_STATUS_NO_MORE_ITEMS ) ) &&
                 ( ( decodeSize = fwLogDecodeEntry(gLogDecodeReadContext
                  .PtrCurrentDecodedEntry, (PU8)&logEntry, FW_DECODE_DETAIL) ) != 0 ) )
             {
                 /* Update context  */
                 gLogDecodeReadContext.CurrentEntryOffsetToSend = 0;
                 gLogDecodeReadContext.CurrentEntryDecodeSize = decodeSize;
                 memcpy( &gLogDecodeReadContext.CurrentLogEntry, &logEntry,
                         sizeof(HALI_LOG_ENTRY_NONE));
                 if( logStatus == LOG_STATUS_NO_MORE_ITEMS )
                 {
                     gLogDecodeReadContext.IsLastEntryReached = TRUE;
                 }
             }
             else
             {
                 status = FALSE;
                 break;
             }
        }
        else
        {
            /* requested valid decode data is finishing in current entry */
            memcpy( PtrBuffer, ptrSrcBuffer, sizeRemaining );
            gLogDecodeReadContext.CurrentEntryOffsetToSend += sizeRemaining;
            sizeRemaining = 0;
        }
    }

    return status;
}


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
 *        haliLogDecodeBufferReadEnd(). This function will clear
 *        context prepared by oemLogDecodeBufferReadValidate().
 *        It will also free the buffer allocated by that
 *        routine.
 *
 *****************************************************************************/
BOOL oemLogDecodeBufferReadEnd()
{
    if( gLogDecodeReadContext.PtrCurrentDecodedEntry )
    {
        haliFree( gLogDecodeReadContext.PtrCurrentDecodedEntry );
    }

    memset( &gLogDecodeReadContext, 0, sizeof(FW_HEALTH_LOG_DECODE_COPY_CONTEXT) );
    return TRUE;
}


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
BOOL oemLogDecodeGetBufferParameters( PU32 PtrBufferSize )
{
    BOOL status = FALSE;
    HALI_LOG_ENTRY_NONE logEntry;
    U32 decodeEntrySize, totalSize = 0;
    LOG_STATUS logStatus = LOG_STATUS_SUCCESS;

    /* Perform input parameter validation */
    if( PtrBufferSize == NULL )
    {
        return status;
    }
    /* Allocate internal buffer for storing single decoded log
     * entry */
    if( ( gLogDecodeReadContext.PtrCurrentDecodedEntry =
        (char *)calloc( 1,
                        MAX_LOG_ENTRY_DECODE_SIZE )) == NULL )
    {
        return status;
    }
    logStatus = oemLogReadEntryHandler( &logEntry, LOG_RECORD_FIRST, 0 );
    if( logStatus == LOG_STATUS_REGION_EMPTY )
    {
        /* For empty logs zero size will be returned */
        status = TRUE;
    }
    else
    {   /* Logs are not empty, check the decoded size */
        while (logStatus != LOG_STATUS_NO_MORE_ITEMS)
        {
            if ( ( decodeEntrySize = fwLogDecodeEntry(
                        gLogDecodeReadContext.PtrCurrentDecodedEntry,
                        (PU8)&logEntry, FW_DECODE_DETAIL) ) != 0 )
            {
                totalSize += decodeEntrySize;
                logStatus = oemLogReadEntryHandler( &logEntry, LOG_RECORD_NEXT,
                                                    logEntry.LogEntryHeader.LogSequence );
            }
            else
            {
                /* error condition with log entry not being read properly
                 * or not being decoded properly  */
                break;
            }
        }
        if (logStatus == LOG_STATUS_NO_MORE_ITEMS)
        {
            /* This is the last entry decode it, */
            if(( decodeEntrySize = fwLogDecodeEntry(
                    gLogDecodeReadContext.PtrCurrentDecodedEntry,
                    (PU8)&logEntry, FW_DECODE_DETAIL) ) != 0 )
            {
                totalSize += decodeEntrySize;
                status = TRUE;
            }
        }
    }

    *PtrBufferSize = totalSize;
    free( gLogDecodeReadContext.PtrCurrentDecodedEntry );
    return status;
}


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
HALI_COREDUMP_STATUS oemCoreDumpInit( HALI_MFG_CONFIG_HEALTH_COREDUMP_CONFIG CoreDumpConfig )
{
    U32 regionIndex;
    BOOL enableFatalCoreDumps = FALSE;
    HALI_COREDUMP_STATUS status = HALI_COREDUMP_STATUS_SUCCESS;

    /* First see if mfg data indicates we should enable coredump generation when
     * fatal firmware events occur
     */
    if( CoreDumpConfig.u.Bits.CoreDumpEnable )
    {
        /* Now make sure the flash device is present */
        if( haliFlashDevicePresent() == TRUE )
        {
            /* Finally check whether the COREDUMP region exists in flash.  If the
             * firmware was updated to a coredump aware version but the bootloader
             * was not then the flash will still not have a COREDUMP region defined
             * and we can not use the feature.
             */
            for( regionIndex = 0;
                 regionIndex < gFlashInitInfo.FlashMaxRegions;
                 regionIndex++ )
            {
                if( gFlashInitInfo.FlashRegionTablePtr[regionIndex].RegionType ==
                    HALI_FLASH_COREDUMP )
                {
                    enableFatalCoreDumps = TRUE;
                    break;
                }
            }

            if( enableFatalCoreDumps == FALSE )
            {
                status = HALI_COREDUMP_STATUS_STORAGE_NOT_FOUND;
            }
        }
        else
        {
            status = HALI_COREDUMP_STATUS_STORAGE_NOT_FOUND;
        }

        if( status == HALI_COREDUMP_STATUS_STORAGE_NOT_FOUND )
        {
            /* Add trace containing warning message. */
            FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_WARNING,
                            FW_TRACE_STR_COREDUMP_NO_STORAGE,
                            FW_TRACE_MASK_GENERAL);
        }
    }

    /* Inform HAL whether to enable/disable the feature */
    haliCoreDumpSetEnable( enableFatalCoreDumps );

    return status;
}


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
HALI_COREDUMP_STATUS oemCoreDumpWriteInit( HALI_COREDUMP_SOURCE Source )
{
    HALI_FLASH_STATUS retFlashStat;
    HALI_COREDUMP_STATUS status;

    /* Ensure flash locking is disabled if the source is in interrupt context */
    if( (Source == HALI_COREDUMP_SOURCE_WATCHDOG) ||
        (Source == HALI_COREDUMP_SOURCE_EXCEPTION_HDLR) )
    {
         haliFlashLockControl( FALSE );
    }

    retFlashStat = haliFlashRegionErase( HALI_FLASH_COREDUMP );

    if( retFlashStat == HALI_FLASH_SUCCESS )
    {
        status = HALI_COREDUMP_STATUS_SUCCESS;
    }
    else if( retFlashStat == HALI_FLASH_INVALID_REGION_TYPE )
    {
        status = HALI_COREDUMP_STATUS_STORAGE_NOT_FOUND;
    }
    else
    {
        status = HALI_COREDUMP_STATUS_FAILURE;
    }

    return status;
}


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
                                                     U32 Offset, PU8 PtrBuffer, U32 BufferLength )
{
    HALI_FLASH_STATUS retFlashStat;
    HALI_COREDUMP_STATUS status;

    retFlashStat = haliFlashRegionWrite( PtrBuffer, HALI_FLASH_COREDUMP,
                                         Offset, BufferLength );

    if( retFlashStat == HALI_FLASH_SUCCESS )
    {
        status = HALI_COREDUMP_STATUS_SUCCESS;
    }
    else if( retFlashStat == HALI_FLASH_INVALID_REGION_TYPE )
    {
        status = HALI_COREDUMP_STATUS_STORAGE_NOT_FOUND;
    }
    else
    {
        status = HALI_COREDUMP_STATUS_FAILURE;
    }

    return status;
}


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
HALI_COREDUMP_STATUS oemCoreDumpWriteHandler( U32 Offset, PU8 PtrBuffer, U32 BufferLength )
{
    HALI_FLASH_STATUS retFlashStat;
    HALI_COREDUMP_STATUS status;

    retFlashStat = haliFlashRegionWrite( PtrBuffer, HALI_FLASH_COREDUMP,
                                         Offset, BufferLength );

    if( retFlashStat == HALI_FLASH_SUCCESS )
    {
        status = HALI_COREDUMP_STATUS_SUCCESS;
    }
    else if( retFlashStat == HALI_FLASH_INVALID_REGION_TYPE )
    {
        status = HALI_COREDUMP_STATUS_STORAGE_NOT_FOUND;
    }
    else
    {
        status = HALI_COREDUMP_STATUS_FAILURE;
    }

    return status;
}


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
HALI_COREDUMP_STATUS oemCoreDumpReadHandler( U32 Offset, U32 Length, PU8 PtrBuffer )
{
    HALI_FLASH_STATUS retFlashStat;
    HALI_COREDUMP_STATUS status;

    retFlashStat = haliFlashRegionRead( PtrBuffer, HALI_FLASH_COREDUMP,
                                        Offset, Length);

    if( retFlashStat == HALI_FLASH_SUCCESS )
    {
        status = HALI_COREDUMP_STATUS_SUCCESS;
    }
    else if( retFlashStat == HALI_FLASH_INVALID_REGION_TYPE )
    {
        status = HALI_COREDUMP_STATUS_STORAGE_NOT_FOUND;
    }
    else
    {
        status = HALI_COREDUMP_STATUS_FAILURE;
    }

    return status;
}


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
void oemThreadStackOverflow( HALI_OS_HANDLE ThreadHandle )
{
    HALI_OS_THREAD_STACK_PARAMS threadParams;

    /* Get thread stack parameters. */
    if ( haliOsGetThreadStackParams(ThreadHandle, &threadParams) == SUCCESS )
    {
        FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_ERROR,
            FW_TRACE_STR_STACK_OVERFLOW,
            FW_TRACE_ALL,
            ThreadHandle,
            threadParams.ThreadStackStart,
            threadParams.ThreadStackSize,
            threadParams.ThreadStackHighestPtr );
    }

#if DEBUG
    /* Generate a coredump image and save it.  We have no valid
     * register data so just send a NULL.
     */
    if( haliCoreDumpIsEnabled() )
    {
        haliCoreDumpGenerate(HALI_COREDUMP_SOURCE_FWFAULT, NULL);
    }
#endif
}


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
BOOL oemTraceDecodeGetBufferSize( PU32 PtrBufferSize )
{
    U32 decodedTraceLength = 0;
    BOOL status;

    /* Perform input parameter validation. */
    if( PtrBufferSize == NULL )
    {
        return FALSE;
    }

    /* Clear the context variable except the pointer. This will cleanup the old context and
     * start a new context. The old context can have non-zero values only if the last
     * trasaction was interrupted due to some reason. */
    memset( &gTraceDecodeReadContext, 0, OFFSETOF(FW_HEALTH_TRACE_DECODE_COPY_CONTEXT, PtrTempTraceBuffer) );

    status = haliTraceDecodeGetBufferSize( &decodedTraceLength );

    /* If the decoded trace buffer size is calculated successfully, do the necessary. */
    if( status == TRUE )
    {
        /* Add the length of the end of trace string also. */
        decodedTraceLength += strlen((char *)END_OF_DECODED_TRACE_STRING);

        /* Align the size to 32-bit boundary. */
        if( MOD_BY_4(decodedTraceLength) )
        {
            decodedTraceLength += ( 4 - MOD_BY_4(decodedTraceLength) ) ;
        }

        /* Copy the decoded trace buffer size. */
        *PtrBufferSize = decodedTraceLength;

        /* Copy the decoded trace buffer size into the context. This value will not be cleared
         * untill the subsequent read requests comes from the requester and the whole buffer gets
         * transferred to requester. Note that, as the trace buffer lock is released, new traces
         * can get added into trace buffer. As the total number of bytes to be transferred is
         * already fixed now, the new traces added into the buffer from this point will not be
         * transferred to the requester. */
        gTraceDecodeReadContext.DecodedTraceBufferSize = decodedTraceLength;
    }

    return status;
}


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
BOOL oemTraceDecodeBufferReadValidate( U32 Offset, U32 Size )
{
    BOOL status;

    /* Do not allow starting decoded trace buffer reading from non-zero offset. */
    if( Offset != 0 )
    {
        return FALSE;
    }

    /* Get the first decoded trace message into the context. */
    status = haliTraceBufferDecodeEntryGet( TRUE );

    return status;
}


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
 * @param Offset - Offset within the decoded trace buffer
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
BOOL oemTraceDecodeBufferRead( void * PtrBuffer, U32 Offset, U32 Size )
{
    BOOL status = TRUE;
    void *ptrSrcBuf;
    U32 sizeRemaining;
    U16 validBytesInCurrentTrace;
    U16 bytesToCopy;

    /* Perform parameter validation */
    if( PtrBuffer == NULL )
    {
        return FALSE;
    }

    memset( PtrBuffer, 0, Size );

    if( gTraceDecodeReadContext.IsDataAvailable == FALSE )
    {
        /* Data is not available, simply return with success status
         * "No Data" is not reported as error. */
        return TRUE;
    }

    sizeRemaining = Size;

    while( (sizeRemaining) && (status == TRUE) )
    {
        /* Find the source buffer pointer from where trace message copy should start. */
        ptrSrcBuf = (void *)( &gTraceDecodeReadContext.CurrentDecodedTrace[
            gTraceDecodeReadContext.CurrentTraceDecodeOffsetToSend] );

        /* Find how many bytes are valid in the current trace message. */
        validBytesInCurrentTrace = gTraceDecodeReadContext.CurrentEntryDecodeSize -
            gTraceDecodeReadContext.CurrentTraceDecodeOffsetToSend;

        /* Find how many bytes needs to be copied from the current decoded message. */
        if( sizeRemaining >= validBytesInCurrentTrace )
        {
            /* The requested size is more than the valid bytes in the current decoded
             * trace message. So we should copy all the valid bytes in the current
             * decoded trace message. */
            bytesToCopy = validBytesInCurrentTrace;

            /* Set the next offset to copy to the starting of the next decoded trace. */
            gTraceDecodeReadContext.CurrentTraceDecodeOffsetToSend = 0;
        }
        else
        {
            /* The requested size is smaller than the buffer size available. We should
             * copy only the required number of bytes. */
            bytesToCopy = sizeRemaining;

            /* We have still valid bytes left in the current decoded trace message.
             * Change the offset to the next valid offset in the current decoded
             * trace message. */
            gTraceDecodeReadContext.CurrentTraceDecodeOffsetToSend += bytesToCopy;
        }

        /* Copy the required number of bytes to host and reduce the sizeRemaining. */
        memcpy( PtrBuffer, ptrSrcBuf, bytesToCopy );

        /* If current decoded trace message has still valid bytes to be copied, then
         * we have copied partial message as the caller's buffer is exhausted.
         * Break the loop and return from the function. The next call to this function
         * will start copy from this updated offset. */
        if( gTraceDecodeReadContext.CurrentTraceDecodeOffsetToSend )
        {
            break;
        }

        sizeRemaining -= bytesToCopy;
        PtrBuffer = (PU8)PtrBuffer + bytesToCopy;

        if( gTraceDecodeReadContext.IsEndOfBufferReached )
        {
            /* There is nothing left to decode in the trace buffer. Break the loop.
             * The context cleanup will be done at the end of the function. */
            break;
        }

        /* Get the next decoded trace entry into the context. */
        status = haliTraceBufferDecodeEntryGet( FALSE );
    }

    /* If the trace buffer is exhausted or the required amount of traces are transferred to
     * the requester, then clean the context. */
    if( (gTraceDecodeReadContext.IsEndOfBufferReached) ||
        (gTraceDecodeReadContext.DecodedTraceBufferSize <= (Offset + Size)) )
    {
        if( gTraceDecodeReadContext.PtrTempTraceBuffer )
        {
            free( gTraceDecodeReadContext.PtrTempTraceBuffer );
        }
        memset( &gTraceDecodeReadContext, 0, sizeof(FW_HEALTH_TRACE_DECODE_COPY_CONTEXT) );
    }

    return status;
}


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
BOOL oemTraceDecodeBufferReadEnd(void)
{
    if( gTraceDecodeReadContext.PtrTempTraceBuffer )
    {
        free( gTraceDecodeReadContext.PtrTempTraceBuffer );
    }

    /* Clear the context. */
    memset( &gTraceDecodeReadContext, 0, sizeof(FW_HEALTH_TRACE_DECODE_COPY_CONTEXT) );

    return TRUE;
}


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
U32 oemCoreDumpBuildCustomSection( U32 ImageOffset, REGFILE *PtrRegfile )
{
/* The compiled out code below is example code for building an OEM section in a coredump */
#if 0

    HALI_COREDUMP_SECTION_HEADER sectionHeader;
    PTR_FW_COREDUMP_SECTION_OEM  ptrOemData = NULL;
    U32 updatedImageOffset;

    ptrOemData = (PTR_FW_COREDUMP_SECTION_OEM)haliCoreDumpBufferGet();

    /* This routine does not currently do anything. If an OEM section is desired
     * in coredump then OEM must customize this routine.
     */
    updatedImageOffset = ImageOffset;

    /* First build and write the section header */
    memset((void *)&sectionHeader, 0, sizeof(HALI_COREDUMP_SECTION_HEADER));

    sectionHeader.SectionType = HALI_COREDUMP_SECTIONTYPE_OEM;
    sectionHeader.Version = HALI_COREDUMP_SECTION_VERSION;
    sectionHeader.SectionLength = BYTES_TO_DWORDS( sizeof(HALI_COREDUMP_SECTION_HEADER) +
                                                   sizeof(FW_COREDUMP_SECTION_OEM) );

    /* We will fill in the checksum later but it is important that we do not clear any
     * bits in this field now so that if it is being stored in flash we can write the field
     * again after calculating the checksum without needing to erase flash.
     */
    sectionHeader.Checksum = 0xFF;

    /* Write the section header to the coredump image */
    oemCoreDumpSectionWriteHandler( HALI_COREDUMP_SECTIONTYPE_OEM, updatedImageOffset,
                                    (PU8)&sectionHeader, sizeof(HALI_COREDUMP_SECTION_HEADER));

    updatedImageOffset += sizeof(HALI_COREDUMP_SECTION_HEADER);

    /* Now build and write the rest of the section */
    memset( (void *)ptrOemData, 0, sizeof(FW_COREDUMP_SECTION_OEM) );

    ptrOemData->OemField1 = 0x4F;     /* 'O' */
    ptrOemData->OemField2 = 0x45;     /* 'E' */
    ptrOemData->OemField3 = 0x4D;     /* 'M' */
    ptrOemData->OemField4 = 0x20;     /* space */

    /* Write the section to the coredump image */
    oemCoreDumpSectionWriteHandler( HALI_COREDUMP_SECTIONTYPE_OEM, updatedImageOffset,
                                    (PU8)ptrOemData, sizeof(FW_COREDUMP_SECTION_OEM));

    updatedImageOffset += sizeof(FW_COREDUMP_SECTION_OEM);

    return updatedImageOffset;
#else
    return ImageOffset;
#endif
}
