/***************************************************************************
 *                                                                         *
 *  (c) 2017-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  fwLog.c
 *          Title:  Firmware Log Handler
 *     Programmer:  Bradley Perry
 *  Creation Date:  April 12, 2017
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  02/02/22  LT    DCSG01113336: CSET DCSG00923893: Coverity Defect Detected 
 *                  Invalid pointer increment
 *  06/12/20  VP    DCSG00242320: Disable log module if init fails
 *  03/18/20  PS    PEXSW-1631: Check all fields of the Log Region Header ID
 *  06/25/19  SAN   PEXSW-1279: Remove extraneous empty lines in log display
 *  04/01/19  PS    PEXSW-1017: Fix Coverity CID 22406 Uninitialized scalar variable
 *                              CID 22414 Unused value
 *  02/14/19  PU    PEXSW-929: Added function fwLogIsEnabled()
 *  03/05/18  BP    SCGCQ01581489: Removed unused log arguments
 *  04/12/17  BP    SCGCQ01318556: Separated fwLog functions from fwHealth.c
 *
 * Description
 * ------------
 *  This file contains the firmware log handling code.
 *
 *-------------------------------------------------------------------------
 */


#include "haliApi.h"
#include "stdio.h"
#if ( ENABLE_SES )
#include "sesGeneric.h"
#endif


/* Global struct to store all of the values for the FW health functions */
extern FW_FAULT_LOCAL_GLOBALS gFwFaultVars;

/* Variable to hold next log sequence number */
U32 gCachedLogSequence;
/* Pointer to hold next log entry */
PTR_HALI_LOG_ENTRY_NONE gPtrCachedSourceBuffer = NULL;

/* Invalid log region length. */
#define INVALID_LOG_REGION_LOCATION 0xFFFFFFFF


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
 * @note    This function should only be used from within fwLog.c/oemHealth.c
 *
 *****************************************************************************/
LOG_STATUS fwLogInitializeLogPointers(PTR_HALI_MFG_CONFIG_HEALTH PtrHealthConfig)
{
    LOG_STATUS status = LOG_STATUS_FAILED;

    /* The log memory type and the log threshold are known at this
     * point, so they can be filled in.  Add any other common initialization
     * code here.
     */
    gFwFaultVars.QueueMgmtFlags.u.Bits.LogThreshold =
        PtrHealthConfig->LoggingSettings.u.Bytes.LogThreshold;
    gFwFaultVars.QueueMgmtFlags.u.Bits.LogMemoryType =
        PtrHealthConfig->LoggingSettings.u.Bytes.LogMemoryType;

    /* Calculate the number of entries that can fit in the two flash
     * log regions and initialize the regions and pointers.
     */
    gFwFaultVars.MaxLogEntries =
        2 * ( ( haliFlashGetRegionSize( HALI_FLASH_LOG_1 )
                - sizeof( FW_HEALTH_LOG_FLASH_REGION_HEADER ) ) /
              sizeof( HALI_LOG_ENTRY_NONE ) );
    status = fwLogFlashInitializeRegion(PtrHealthConfig);

    /* Unsuccessful initialization of flash log regions will disable logging */
    gFwFaultVars.QueueMgmtFlags.u.Bits.Enabled = (status == LOG_STATUS_SUCCESS) ?
                                                 1 : 0;

    return status;
}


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
BOOL fwLogIsEntryEmpty( PTR_HALI_LOG_ENTRY_NONE PtrLogPointer )
{
    PU32 ptrLogIterate;
    PU32 ptrLogEnd;
    BOOL isEmpty;

    /* Calculate the pointer to the end of this entry */
    ptrLogEnd = (PU32)((PU8)PtrLogPointer + sizeof(HALI_LOG_ENTRY_NONE));

    /* Set to valid here. If the for loop encounters any
     * block of memory different than all bits set then
     * declare this entry as invalid.
     */
    isEmpty = TRUE;

    for( ptrLogIterate = (PU32)PtrLogPointer;
         ptrLogIterate < ptrLogEnd;
         ptrLogIterate++ )
    {
        if( ~(*ptrLogIterate) )
        {
            /* Some bit was set to zero */
            isEmpty = FALSE;
            break;
        }
    }

    return isEmpty;
}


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
BOOL fwLogIsEntryValid( PTR_HALI_LOG_ENTRY_NONE PtrLogPointer )
{
    BOOL valid;

    switch( PtrLogPointer->LogEntryHeader.LogEntryQualifier )
    {
        case HALI_LOG_ENTRY_QUAL_POWER_ON_RESET:
        case HALI_LOG_ENTRY_QUAL_TIMESTAMP_UPDATE:
        case HALI_LOG_ENTRY_QUAL_BRCM_LOG_ENTRY:
        case HALI_LOG_ENTRY_QUAL_OEM_LOG_ENTRY:
            /* This entry holds a valid qualifier */
            valid = TRUE;
            break;
        default:
            /* Invalid qualifier */
            valid = FALSE;
            break;
    }

    return valid;
}


/**
 *
 * @Name:   fwLogIsEnabled()
 *
 * @Description: This function Checks if FW Flash Logging is enabled.
 *
 * @return  TRUE/FALSE based on if Enabled/Disabled
 *
 *****************************************************************************/
BOOL fwLogIsEnabled(void)
{
    return gFwFaultVars.QueueMgmtFlags.u.Bits.Enabled;
}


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
LOG_STATUS fwLogGetStatus(void)
{
    LOG_STATUS status = LOG_STATUS_UNINITIALIZED;

    if (gFwFaultVars.QueueMgmtFlags.u.Bits.LogsInitialized ==
        FW_FAULT_QUEUE_MGMT_FLAG_LOGS_INITIALIZED)
    {
        status = LOG_STATUS_INITIALIZED;
    }

    /*
     * If the module is not initialized, return other specific status to
     * indicate the reason (eg: write protected media)
     */

    return status;
}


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
static LOG_STATUS fwLogFlashInitializeRegion(PTR_HALI_MFG_CONFIG_HEALTH PtrHealthConfig)
{
    LOG_STATUS status = LOG_STATUS_SUCCESS;
    HALI_FLASH_STATUS fStatus;

    /* Allows calculation of the locations and sizes of the two log regions. */
    U32 logRegion1Addr;
    U32 logRegion2Addr;
    U32 logRegion1Len = 0;
    U32 logRegion2Len = 0;

    /* Flags to indicate whether or not a region is found to be occupied. */
    BOOL logRegion1Occupied;

    /* Temporary tracking variables for the tail and head regions. */
    HALI_FLASH_REGION_TYPE logRegionTail = HALI_FLASH_INVALID;
    U32 logRegionTailAddr = 0;
    U32 logRegionTailLen = 0;
    U32 logRegionHeadLen = 0;
    U32 logRegionNonCurrentAddr = 0;
    HALI_FLASH_REGION_TYPE logRegionHead = HALI_FLASH_INVALID;

    /* Temporary variables for various calculations. */
    U32 index;
    U32 tailIndex;
    BOOL corruptedRegion;
    U16 nonCurrentMemRegion;

    /* Structures for reading and writing the logs and headers. */
    HALI_LOG_ENTRY_NONE checkEntry;
    FW_HEALTH_LOG_FLASH_REGION_HEADER logRegionHeader;
    U16 firstEntryQualifier = HALI_LOG_ENTRY_QUAL_UNUSED;

    /* Count the number of times we reinitialized invalid regions. */
    U32 invalidRegCount;

    if( PtrHealthConfig == NULL )
    {
        return LOG_STATUS_FAILED;
    }

    /* This only matters if a flash device is present.  If not, there's
     * nothing to do.
     */
    if( haliFlashDevicePresent() )
    {
        /*
         * 1. Find the flash regions.
         */
        logRegion1Addr = haliFlashGetRegionAddress(HALI_FLASH_LOG_1);

        logRegion2Addr = haliFlashGetRegionAddress(HALI_FLASH_LOG_2);

        if( logRegion1Addr == HALI_FLASH_INVALID_REGION_ADDRESS ||
            logRegion2Addr == HALI_FLASH_INVALID_REGION_ADDRESS )
        {
            haliAssert(FALSE, FAULT_CODE_BUG);
            status = LOG_STATUS_INVALID_REGION;
        }

        /*
         * 2. Read the flash region headers to see if they are valid
         *    regions.  A blank region will need to be initialized.
         */
        if( status == LOG_STATUS_SUCCESS )
        {
            /* If a region has a valid header, it is a valid region.  If not,
             * then it needs to be initialized.  The regions should only need
             * to be initialized the first time.  After that, they should stay
             * clean. If a region cannot be reinitialized after a power
             * cycle, then the failsafe is to clear the region and start over.
             */
            logRegion1Occupied = TRUE;
            status = fwLogFlashCheckSingleRegionHeader(HALI_FLASH_LOG_1);
            if( status == LOG_STATUS_INVALID_SIGNATURE )
            {
                status = fwLogFlashInitializeSingleRegion(HALI_FLASH_LOG_1,
                                                          TRUE);
                logRegion1Occupied = FALSE;
            }
            if(status == LOG_STATUS_SUCCESS)
            {
                status = fwLogFlashCheckSingleRegionHeader(HALI_FLASH_LOG_2);
                if( status == LOG_STATUS_INVALID_SIGNATURE )
                {
                    /* If log region 1 inialized and set the current flag to true,
                     * then set this one to false, else set it to true.  A false
                     * true in here will work because the code has a bias towards
                     * region 1, so both regions having the current flag set should
                     * be safe as region 1 will be used.
                     */
                    status = fwLogFlashInitializeSingleRegion(HALI_FLASH_LOG_2,
                                                            logRegion1Occupied);
                }
            }
        }
        haliAssert( status == LOG_STATUS_SUCCESS, FAULT_CODE_BUG );

        /* This loop allows to detect an invalid region, clear it and
         * re-start initialization.
         */
        for( invalidRegCount = 0; invalidRegCount < 2; invalidRegCount++ )
        {
            /* This flag allows us to continue from nested loops. */
            corruptedRegion = FALSE;

            /*
             * 3. Look at the end of the two flash regions.  Look for a structure of
             *    all FFs at the end of a region - that region is the one to which
             *    the firmware is currently writing.
             */
            if( status == LOG_STATUS_SUCCESS )
            {
                /* Store the length of each flash region.  It is not supported to
                   have two different flash region lengths.*/
                logRegion1Len = haliFlashGetRegionSize(HALI_FLASH_LOG_1);
                if( logRegion1Len == HALI_FLASH_INVALID_REGION_SIZE )
                {
                    status = LOG_STATUS_INVALID_REGION;
                }

                logRegion2Len = haliFlashGetRegionSize(HALI_FLASH_LOG_2);
                if( logRegion2Len == HALI_FLASH_INVALID_REGION_SIZE )
                {
                    status = LOG_STATUS_INVALID_REGION;
                }
            }
            haliAssert( status == LOG_STATUS_SUCCESS, FAULT_CODE_BUG );

            if( status == LOG_STATUS_SUCCESS )
            {
                /* Populate the memory region pointers. */
                gFwFaultVars.PtrRegionPointers
                    [FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_1].PtrRegionBase =
                    (PTR_HALI_LOG_ENTRY_NONE)logRegion1Addr;
                gFwFaultVars.PtrRegionPointers
                    [FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_1].PtrRegionEnd =
                    (PTR_HALI_LOG_ENTRY_NONE)(logRegion1Addr + logRegion1Len - 1);

                gFwFaultVars.PtrRegionPointers
                    [FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_2].PtrRegionBase =
                    (PTR_HALI_LOG_ENTRY_NONE)logRegion2Addr;
                gFwFaultVars.PtrRegionPointers
                    [FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_2].PtrRegionEnd =
                    (PTR_HALI_LOG_ENTRY_NONE)(logRegion2Addr + logRegion2Len - 1);

                /*
                 * 4. Store the regions to use.
                 */

                /* Locate the current region (where the tail is located) by
                 * reading the headers.  This code has a bias towards
                 * region 1, so if both regions have a current region
                 * flag, it will use region 1.
                 */
                status = fwLogFlashReadRegionHeader(
                    &logRegionHeader, FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_1);
                if( status == LOG_STATUS_SUCCESS )
                {
                    /* Assign region 1 as the tail here so that there is always a
                     * valid tail, even if there is a flags problem.
                     */
                    logRegionTail = HALI_FLASH_LOG_1;
                    logRegionTailAddr = logRegion1Addr;
                    logRegionNonCurrentAddr = logRegion2Addr;
                    logRegionTailLen = logRegion1Len;
                    gFwFaultVars.QueueMgmtFlags.u.Bits.CurrentMemRegion =
                        FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_1;

                    if( logRegionHeader.Flags.u.Bits.CurrentRegion !=
                        FW_HEALTH_LOG_FRH_FLAG_CURRENT_REGION )
                    {
                        status = fwLogFlashReadRegionHeader(
                            &logRegionHeader, FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_2);
                        if( status == LOG_STATUS_SUCCESS )
                        {
                            if( logRegionHeader.Flags.u.Bits.CurrentRegion ==
                                FW_HEALTH_LOG_FRH_FLAG_CURRENT_REGION )
                            {
                                logRegionTail = HALI_FLASH_LOG_2;
                                logRegionTailAddr = logRegion2Addr;
                                logRegionNonCurrentAddr = logRegion1Addr;
                                logRegionTailLen = logRegion2Len;
                                gFwFaultVars.QueueMgmtFlags.u.Bits.CurrentMemRegion =
                                    FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_2;
                            }
                        }
                    }
                }
            }
            haliAssert( status == LOG_STATUS_SUCCESS, FAULT_CODE_BUG );

            /*
             * 5. Walk the current region and set the tail pointer.  Also set the
             *    current log sequence to the value at the tail.
             */
            if( status == LOG_STATUS_SUCCESS )
            {
                status = fwLogFlashReadRegionHeader(
                    &logRegionHeader,
                    gFwFaultVars.QueueMgmtFlags.u.Bits.CurrentMemRegion);
            }

            if( status == LOG_STATUS_SUCCESS )
            {
                /* Initialize the tailIndex to an invalid value to
                 * indicate that the tail has not been found yet.
                 */
                tailIndex = INVALID_LOG_REGION_LOCATION;

                /* Search for the tail and also check for corruption. */
                for( index = logRegionHeader.HeaderSize;
                     index < logRegionTailLen;
                     index += logRegionHeader.EntrySize )
                {
                    /* Read each entry looking for the last valid entry. */
                    fStatus = haliFlashRegionRead((PU8)(&checkEntry),
                                                  logRegionTail,
                                                  index,
                                                  logRegionHeader.EntrySize);

                    if( fStatus == HALI_FLASH_SUCCESS )
                    {
                        /* Check if tail has been found yet */
                        if( tailIndex == INVALID_LOG_REGION_LOCATION )
                        {
                            /* If this entry claims to be unused then
                             * check if it is really empty. If so
                             * then the previous entry is the tail.
                             */
                            if( (checkEntry.LogEntryHeader.LogEntryQualifier ==
                                 HALI_LOG_ENTRY_QUAL_UNUSED) )
                            {
                                if( fwLogIsEntryEmpty( &checkEntry ) )
                                {
                                    /* This entry is empty so the previous one
                                     * is the tail.
                                     */
                                    tailIndex = index - logRegionHeader.EntrySize;
                                }
                                else
                                {
                                    /* If this entry claims to be unused but it
                                     * is not empty then this is a corrupted
                                     * entry.
                                     */
                                    corruptedRegion = TRUE;
                                    break;
                                }
                            }
                            else
                            {
                                /* This is not an unused entry. Check
                                 * whether it is valid.
                                 */
                                if( !fwLogIsEntryValid( &checkEntry ) )
                                {
                                    /* This entry is not valid. */
                                    corruptedRegion = TRUE;
                                    break;
                                }
                                /* There is no else clause here because if
                                 * the entry is valid and it is not unused
                                 * then we proceed to the next entry.
                                 */
                            }
                        }
                        else
                        {
                            /* The tail has already been found. All the
                             * following entries must be empty otherwise
                             * we consider the region to be corrupted.
                             */
                            if( !fwLogIsEntryEmpty( &checkEntry ) )
                            {
                                /* The region is corrupted */
                                corruptedRegion = TRUE;
                                break;
                            }
                            /* If the entry is empty then we move to the
                             * next one until we have checked the whole
                             * region.
                             */
                        }
                    }
                    else
                    {
                        /* An issue has been found while reading flash */
                        haliAssert( status == LOG_STATUS_SUCCESS, FAULT_HAL_FLASH_READ_ERROR );

                        corruptedRegion = TRUE;
                        break;
                    }
                }

                /* Check if we need to restart initialization for this region */
                if( corruptedRegion ||
                    (tailIndex > logRegionTailLen) )
                {
                    /* Clear this region and restart initialization.
                     * This is now an empty region therefore it is
                     * not the current region.
                     */
                    fwLogFlashInitializeSingleRegion( logRegionTail, FALSE );

                    /* This statement takes us back to the beginning of
                     * region initialization.
                     */
                    continue;
                }
                else
                {
                    /* Handle the special case where index == logRegionTailLen.  This
                     * is the case where the tail is the last entry in the region.
                     */
                    if( tailIndex == logRegionTailLen )
                    {
                        tailIndex -= logRegionHeader.EntrySize;
                    }
                    else if( tailIndex != 0 )
                    {
                        /* Region is not empty */
                        fStatus = haliFlashRegionRead((PU8)(&checkEntry),
                                                      logRegionTail,
                                                      tailIndex,
                                                      logRegionHeader.EntrySize);

                        /* Restart initialization of this region if there
                         * was a flash read error.
                         */
                        if( fStatus != HALI_FLASH_SUCCESS )
                        {
                            /* Clear this region and restart initialization. */
                            fwLogFlashInitializeSingleRegion( logRegionTail, FALSE );

                            /* This statement takes us back to the beginning of
                             * region initialization.
                             */
                            continue;
                        }
                        else
                        {
                            /* Tail was successfully found */
                            gFwFaultVars.CurrentLogSequence =
                                checkEntry.LogEntryHeader.LogSequence;
                            gFwFaultVars.PtrLogTail =
                                (PTR_HALI_LOG_ENTRY_NONE)(logRegionTailAddr + tailIndex);

                            /* Initialization of the current region was
                             * successful. Break out of the for loop.
                             */
                            break;
                        }
                    }
                    else
                    {
                        /* Region is empty. Set the current log sequence
                         * to zero.
                         */
                        gFwFaultVars.CurrentLogSequence = 0;
                        gFwFaultVars.PtrLogTail =
                            (PTR_HALI_LOG_ENTRY_NONE)(logRegionTailAddr +
                                              logRegionHeader.HeaderSize);

                        /* Initialization successful */
                        break;
                    }
                }
            }
            else
            {
                /* Error reading the region header */
                haliAssert( status == LOG_STATUS_SUCCESS, FAULT_HAL_FLASH_READ_ERROR );

                /* Error reading region header. Restart initialization. */
                fwLogFlashInitializeSingleRegion( logRegionTail, FALSE );

                /* This statement takes us back to the beginning of
                 * region initialization.
                 */
                continue;
            }
        }

        haliAssert( status == LOG_STATUS_SUCCESS, FAULT_CODE_BUG );

        /*
         * 6. Check the other region for valid entries.  If there are valid
         * entries, the head pointer will be the beginning of that region.  If
         * not, the head pointer will be the beginning of the current region.
         */
        if( status == LOG_STATUS_SUCCESS )
        {
            /* Find the other region and read its header. */
            nonCurrentMemRegion =
                ( gFwFaultVars.QueueMgmtFlags.u.Bits.CurrentMemRegion ==
                    FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_1 ) ?
                FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_2 :
                FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_1;

            status = fwLogFlashReadRegionHeader( &logRegionHeader, nonCurrentMemRegion );

            if( status == LOG_STATUS_SUCCESS )
            {
                logRegionHead = (logRegionTail == HALI_FLASH_LOG_1) ?
                    HALI_FLASH_LOG_2 : HALI_FLASH_LOG_1;

                logRegionHeadLen = (logRegionHead == HALI_FLASH_LOG_1)?
                                    logRegion1Len : logRegion2Len;

                /* Read the first entry. */
                fStatus = haliFlashRegionRead((PU8)(&checkEntry),
                                              logRegionHead,
                                              logRegionHeader.HeaderSize,
                                              logRegionHeader.EntrySize);

                /* See if the first entry is a valid entry. */
                if( fStatus == HALI_FLASH_SUCCESS )
                {
                    /* The noncurrent log region can have only two
                     * states: either full or empty. It can't be
                     * partially allocated otherwise it should
                     * have the tail pointer and be considered
                     * as the current region.
                     */
                    firstEntryQualifier = checkEntry.LogEntryHeader.LogEntryQualifier;

                    corruptedRegion = FALSE;

                    /* Now check if the first entry and the
                     * remaining ones are empty. If not,
                     * then clear up the region.
                     */
                    for( index = logRegionHeader.HeaderSize;
                         index < logRegionHeadLen;
                         index += logRegionHeader.EntrySize )
                    {
                        fStatus = haliFlashRegionRead((PU8)(&checkEntry),
                                                      logRegionHead,
                                                      index,
                                                      logRegionHeader.EntrySize);

                        if( fStatus == HALI_FLASH_SUCCESS )
                        {
                            /* If the first entry is unused then
                             * all entries in the log region must
                             * be empty.
                             */
                            if( firstEntryQualifier == HALI_LOG_ENTRY_QUAL_UNUSED )
                            {
                                if( !fwLogIsEntryEmpty( &checkEntry ) )
                                {
                                    corruptedRegion = TRUE;
                                    break;
                                }
                            }
                            else
                            {
                                /* If the first entry is not unused
                                 * then all entries must be valid.
                                 */
                                if( !fwLogIsEntryValid( &checkEntry ) )
                                {
                                    corruptedRegion = TRUE;
                                    break;
                                }
                            }
                        }
                        else
                        {
                            /* Failed to read entry. Consider the region
                             * as corrupted.
                             */
                            corruptedRegion = TRUE;
                            break;
                        }
                    }
                }
                else
                {
                    /* Error reading flash. Consider the region as corrupted. */
                    haliAssert( status == LOG_STATUS_SUCCESS, FAULT_HAL_FLASH_READ_ERROR );
                    corruptedRegion = TRUE;
                }

                if( corruptedRegion )
                {
                    /* This region is corrupted and it should be cleared.
                     * Since this is not the current region then there
                     * is no need to restart the initialization process.
                     */
                    fwLogFlashInitializeSingleRegion( logRegionHead, FALSE );
                }

                if( firstEntryQualifier == HALI_LOG_ENTRY_QUAL_UNUSED ||
                    corruptedRegion )
                {
                    /* If the first entry is unused or invalid then
                     * set the head to the first entry in the
                     * current region.
                     */
                    gFwFaultVars.PtrLogHead = (PTR_HALI_LOG_ENTRY_NONE)
                        (logRegionTailAddr + logRegionHeader.HeaderSize);
                }
                else
                {
                    /* The region is valid and not empty set the head
                     * to the first entry.
                     */
                    gFwFaultVars.PtrLogHead = (PTR_HALI_LOG_ENTRY_NONE)
                        ( logRegionNonCurrentAddr + logRegionHeader.HeaderSize );
                }

                if( gFwFaultVars.PtrLogHead == gFwFaultVars.PtrLogTail )
                {
                    /* If the head and tail are equal, then it is
                     * necessary to look at the entry and see if it is
                     * empty.
                     */
                    fStatus = haliFlashRegionRead(
                        (PU8)&checkEntry,
                        logRegionTail,
                        fwLogFlashCalculatePointerOffset(
                            gFwFaultVars.PtrLogTail,
                            gFwFaultVars.QueueMgmtFlags.u.Bits.CurrentMemRegion),
                            sizeof(HALI_LOG_ENTRY_NONE));

                    if( (fStatus == HALI_FLASH_SUCCESS) &&
                         (fwLogIsEntryEmpty( &checkEntry )) )
                    {
                        gFwFaultVars.QueueMgmtFlags.u.Bits.LogEmpty =
                            FW_FAULT_QUEUE_MGMT_FLAG_LOG_EMPTY;
                    }
                }
            }
        }

        haliAssert( status == LOG_STATUS_SUCCESS, FAULT_CODE_BUG );
    }
    else
    {
        /* If a flash is not present, indicate that the memory could not be
         * allocated.  This means that logs will not work.
         */
        status = LOG_STATUS_MEMORY_ALLOC_ERROR;
    }

    return status;
}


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
 * @note    This function should only be used from within fwLog.c/oemHealth.c
 *
 *****************************************************************************/
LOG_STATUS fwLogFlashCheckSingleRegionHeader(HALI_FLASH_REGION_TYPE MemRegion)
{
    LOG_STATUS status = LOG_STATUS_SUCCESS;
    FW_HEALTH_LOG_FLASH_REGION_HEADER regionHeader;
    HALI_FLASH_STATUS fStatus;

    /* Read the flash region header to see if it is a valid region.  The
     * signature is used as the validity check.
     */
    fStatus = haliFlashRegionRead((PU8)&regionHeader,
                                  MemRegion, 0,
                                  sizeof(FW_HEALTH_LOG_FLASH_REGION_HEADER));
    if( fStatus == HALI_FLASH_SUCCESS )
    {
        if( (regionHeader.Signature != FW_HEALTH_LOG_FRH_SIGNATURE) ||
            (regionHeader.HeaderVersion != FW_HEALTH_LOG_FRH_VERSION_0001) ||
            (regionHeader.HeaderSize != FW_HEALTH_LOG_FRH_HEADER_SIZE_0001) ||
            (regionHeader.EntrySize != FW_HEALTH_LOG_FRH_ENTRY_SIZE_0001) )
        {
            status = LOG_STATUS_INVALID_SIGNATURE;
        }
    }

    return status;
}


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
                                            BOOL CurrentRegion)
{
    LOG_STATUS status = LOG_STATUS_SUCCESS;
    HALI_FLASH_STATUS fStatus;
    U32 regionAddress;
    FW_HEALTH_LOG_FLASH_REGION_HEADER regionHeader;

    /* Initializing a region involves erasing it and writing a valid header to
     * it.
     */
    /* Check to ensure that the specified region is valid. */
    regionAddress = haliFlashGetRegionAddress(RegionToInit);
    if( regionAddress == HALI_FLASH_INVALID_REGION_ADDRESS )
    {
        status = LOG_STATUS_INVALID_REGION;
    }
    else
    {
        /* Erase the entire region. */
        fStatus = haliFlashRegionErase(RegionToInit);
        if( fStatus != HALI_FLASH_SUCCESS )
        {
            status = LOG_STATUS_MEMORY_WRITE_ERROR;
        }
        else
        {
            /* Set the region header to all FFs to ensure that it can be
             * overwritten.
             */
            memset(&regionHeader, 0xFFFFFFFF,
                   sizeof(FW_HEALTH_LOG_FLASH_REGION_HEADER));

            /* Fill out the header with default information. */
            regionHeader.Signature = FW_HEALTH_LOG_FRH_SIGNATURE;
            regionHeader.HeaderVersion = FW_HEALTH_LOG_FRH_VERSION_0001;
            /* The header and entries are all 64 bytes. */
            regionHeader.HeaderSize = FW_HEALTH_LOG_FRH_HEADER_SIZE_0001;
            regionHeader.EntrySize = FW_HEALTH_LOG_FRH_ENTRY_SIZE_0001;

            /* There are some situations where the caller will not want this
             * to be marked as the current region.  During normal operation
             * this is desired, but for new flash part init, the second region
             * is not marked as current.
             */
            if( CurrentRegion )
            {
                regionHeader.Flags.u.Bits.CurrentRegion =
                    FW_HEALTH_LOG_FRH_FLAG_CURRENT_REGION;
            }
            else
            {
                regionHeader.Flags.u.Bits.CurrentRegion =
                    (~FW_HEALTH_LOG_FRH_FLAG_CURRENT_REGION & 0x01);
            }

            /* Write the header. */
            fStatus = haliFlashRegionWrite(
                (PU8)(&regionHeader), RegionToInit, 0,
                sizeof(FW_HEALTH_LOG_FLASH_REGION_HEADER));
            if( fStatus != HALI_FLASH_SUCCESS )
            {
                status = LOG_STATUS_MEMORY_WRITE_ERROR;
            }
        }
    }

    return status;
}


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
 * @note    This function should only be used from within fwLog.c/oemHealth.c.
 *
 *****************************************************************************/
LOG_STATUS fwLogFindNextLogSlot(PTR_HALI_LOG_ENTRY_NONE *PtrLogEntry)
{
    LOG_STATUS status = LOG_STATUS_SUCCESS;
    FW_HEALTH_LOG_FLASH_REGION_HEADER regionHeader;
    BOOL tailRegionChanged = FALSE;
    U16 headNewRegion;

    memset(&regionHeader, 0, sizeof(FW_HEALTH_LOG_FLASH_REGION_HEADER));
    /* Move the tail forward by one if it is not at the head */
    if( gFwFaultVars.QueueMgmtFlags.u.Bits.LogEmpty &&
        (gFwFaultVars.PtrLogHead == gFwFaultVars.PtrLogTail) )
    {
        gFwFaultVars.QueueMgmtFlags.u.Bits.LogEmpty =
            (FALSE & FW_FAULT_QUEUE_MGMT_FLAG_LOG_EMPTY);
    }
    else
    {
        status = fwLogIncrementQueuePointer(&gFwFaultVars.PtrLogTail, FALSE);
    }

    /* See if the end of the tail has run off the end of the flash
     * region.  Otherwise, the tail doesn't need to be adjusted.
     */
    if( status == LOG_STATUS_REGION_CHANGED )
    {
        status = fwLogFlashPrepareNextRegion();
        tailRegionChanged = TRUE;
    }

    if( status == LOG_STATUS_SUCCESS )
    {
        status =
            fwLogFlashReadRegionHeader(
                &regionHeader,
                gFwFaultVars.QueueMgmtFlags.u.Bits.CurrentMemRegion);
    }

    /* Figure out what to do with the head.  If the tail pointer advancement
     * crosses the end of a region and the header was already in the new
     * region, move the head to the tail's old region.  Otherwise, leave
     * it in place.
     */
    if( tailRegionChanged == TRUE )
    {
        /* See if the head and tail are in the same region. */
        if( fwLogFlashFindMemoryRegion(gFwFaultVars.PtrLogHead) ==
            fwLogFlashFindMemoryRegion(gFwFaultVars.PtrLogTail) )
        {
            /* Find the region the tail just moved from. */
            headNewRegion =
                ( gFwFaultVars.QueueMgmtFlags.u.Bits.CurrentMemRegion ==
                    FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_1 ) ?
                FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_2 :
                FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_1;

            /* Set the head pointer to the beginning of the tail's old
             * region.
             */
            gFwFaultVars.PtrLogHead =
            (PTR_HALI_LOG_ENTRY_NONE)
            ((PU8)(gFwFaultVars.PtrRegionPointers[ headNewRegion ].
                   PtrRegionBase) +
             regionHeader.HeaderSize);
        }
    }

    *PtrLogEntry = gFwFaultVars.PtrLogTail;
    return LOG_STATUS_SUCCESS;
} // end fwLogFindNextLogSlot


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
LOG_STATUS fwLogFlashPrepareNextRegion( void )
{
    LOG_STATUS status = LOG_STATUS_SUCCESS;
    FW_HEALTH_LOG_FLASH_REGION_HEADER regionHeader;

    /* Advance the current region to the new region. */
    gFwFaultVars.QueueMgmtFlags.u.Bits.CurrentMemRegion =
        (gFwFaultVars.QueueMgmtFlags.u.Bits.CurrentMemRegion ==
         FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_1) ?
        FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_2 :
        FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_1;

    /* Erase the new current region and write a new header to it. Then clear the
     * current region flag of the old region.
     */
    status = fwLogFlashInitializeSingleRegion(
        fwLogFlashConvertRegionType(
            gFwFaultVars.QueueMgmtFlags.u.Bits.CurrentMemRegion), TRUE);
    if ( status == LOG_STATUS_SUCCESS )
    {
        /* Clear the current region flag of the other region. */
        status = fwLogFlashClearHeaderCurrentRegion(
                (~gFwFaultVars.QueueMgmtFlags.u.Bits.CurrentMemRegion &
                 FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_2));
    }

    /* Pull the current region's header and set the tail pointer to base +
     * sizeof(header).
     */
    if( status == LOG_STATUS_SUCCESS )
    {
        status = fwLogFlashReadRegionHeader(
            &regionHeader, gFwFaultVars.QueueMgmtFlags.u.Bits.CurrentMemRegion);
        if( status == LOG_STATUS_SUCCESS )
        {
            gFwFaultVars.PtrLogTail =
                (PTR_HALI_LOG_ENTRY_NONE)
                ((PU8)(gFwFaultVars.PtrRegionPointers[
                       gFwFaultVars.QueueMgmtFlags.u.Bits.CurrentMemRegion].
                       PtrRegionBase) +
                 regionHeader.HeaderSize);
        }
    }

    /*
     * Resetting the log cache.
     */
    gPtrCachedSourceBuffer = NULL;
    gCachedLogSequence = 0;

    return status;
}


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
 * @note   This function should only be used from within fwLog.c/oemHealth.c
 *
 *****************************************************************************/
LOG_STATUS fwLogFlashReadRegionHeader(
    PTR_FW_HEALTH_LOG_FLASH_REGION_HEADER PtrRegionHeader,
    U32 MemoryRegion )
{
    LOG_STATUS status = LOG_STATUS_SUCCESS;
    /* Translate the internal region number to region type and read the region
     * header.
     */
    if( haliFlashRegionRead((PU8)PtrRegionHeader,
                            fwLogFlashConvertRegionType(MemoryRegion), 0,
                            sizeof(FW_HEALTH_LOG_FLASH_REGION_HEADER)) !=
        HALI_FLASH_SUCCESS )
    {
        status = LOG_STATUS_FAILED;
    }

    return status;
}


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
LOG_STATUS fwLogFlashClearHeaderCurrentRegion( U32 MemoryRegion )
{
    LOG_STATUS status;
    HALI_FLASH_STATUS fStatus = HALI_FLASH_SUCCESS;
    FW_HEALTH_LOG_FLASH_REGION_HEADER regionHeader;

    /* Read the region header. */
    status = fwLogFlashReadRegionHeader(&regionHeader, MemoryRegion);

    if( status == LOG_STATUS_SUCCESS )
    {
        /* Clear the current region bit and write the header back.  Only this
         * bit will clear.
         */
        regionHeader.Flags.u.Bits.CurrentRegion =
            (~FW_HEALTH_LOG_FRH_FLAG_CURRENT_REGION &
             FW_HEALTH_LOG_FRH_FLAG_CURRENT_REGION);
        fStatus = haliFlashRegionWrite(
            (PU8)&regionHeader.Flags.u.Dword,
            fwLogFlashConvertRegionType(MemoryRegion),
            OFFSETOF(FW_HEALTH_LOG_FLASH_REGION_HEADER, Flags),
            sizeof(FW_HEALTH_LOG_FRH_FLAGS));
    }

    if( fStatus != HALI_FLASH_SUCCESS )
    {
        status = LOG_STATUS_MEMORY_WRITE_ERROR;
    }

    return status;
}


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
 * @note    This function should only be used from within fwLog.c/oemHealth.c.
 *          This function does not update the global CurrentRegion variable.
 *
 *****************************************************************************/
LOG_STATUS fwLogIncrementQueuePointer( PTR_HALI_LOG_ENTRY_NONE *PtrLogPointer,
                                       BOOL ListWalk )
{
    FW_HEALTH_LOG_FLASH_REGION_HEADER regionHeader;
    U32 pointersRegion;
    LOG_STATUS status = LOG_STATUS_SUCCESS;

    /* Find which region contains the pointer. */
    pointersRegion = fwLogFlashFindMemoryRegion(*PtrLogPointer);

    /* Now that we know where the pointer is, increment it and see where
     * it goes.
     */
    (*PtrLogPointer)++;
    /* See if the pointer ran off the end of this region. */
    if( (PU8)(*PtrLogPointer) + sizeof(HALI_LOG_ENTRY_NONE) - 1 >
        (PU8)gFwFaultVars.PtrRegionPointers[pointersRegion].PtrRegionEnd )
    {
        /* Toggle the memory region.  This is where the pointer will now
         * be.
         */
        pointersRegion =
            pointersRegion ^ FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_2;

        /* Read the header for this region and set the log pointer to the
         * base of the region + header size.
         */
        status = fwLogFlashReadRegionHeader(&regionHeader, pointersRegion);
        if( status == LOG_STATUS_SUCCESS )
        {
            /* Set the pointer to the first entry in the new region. */
            *PtrLogPointer =
                (PTR_HALI_LOG_ENTRY_NONE)
                (((PU8)gFwFaultVars.PtrRegionPointers[pointersRegion].PtrRegionBase) +
                 regionHeader.HeaderSize);
            /* Indicate to the caller that the region changed so that the
             * caller can clean up the old region and change the current
             * region flag.
             */
            status = LOG_STATUS_REGION_CHANGED;
        }
    }
    /* Else there's no need to wrap the region, so there's nothing to
     * do.
     */

    /* Check to see if the pointer is at the end of the list.  If so, the
     * status is no more items.  This is for list walking - it shouldn't
     * happen during list maintenance. Also make sure the log status is not
     * failed.
     */
    if( (ListWalk == TRUE) && (LOG_STATUS_FAILED != status) )
    {
        haliFlashLock( HALI_FLASH_ACCESS_READ );
        /* If the log pointer is at the tail, indicate that there is
         * nothing left on the list.
         */
        if ( *PtrLogPointer == gFwFaultVars.PtrLogTail )
        {
            status = LOG_STATUS_NO_MORE_ITEMS;
        }
        /* If the log entry qualifier is invalid and the caller is walking
         * the list, this is an error.  It should never happen and
         * indicates that the caller walked off the end of the list.
         */
        else if( (*PtrLogPointer)->LogEntryHeader.LogEntryQualifier ==
                    HALI_LOG_ENTRY_QUAL_UNUSED )
        {
            status = LOG_STATUS_ENTRY_NOT_FOUND;
        }
        haliFlashUnlock( HALI_FLASH_ACCESS_READ );
    }

    return status;
}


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
 * @note    This function should only be used from within fwLog.c/oemHealth.c.
 *
 *****************************************************************************/
U8 fwLogFlashFindMemoryRegion( PTR_HALI_LOG_ENTRY_NONE PtrToLookup )
{
    PTR_FW_FAULT_LG_REGION_POINTERS ptrRegion;
    U8 region;

    /* Locate the the given pointer in one of the two flash log regions. */
    ptrRegion =
        &gFwFaultVars.PtrRegionPointers[FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_1];

    haliFlashLock( HALI_FLASH_ACCESS_READ );
    if( (ptrRegion->PtrRegionBase < PtrToLookup) &&
        (PtrToLookup < ptrRegion->PtrRegionEnd) )
    {
        region =  FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_1;
    }
    else
    {
        region =  FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_2;
    }
    haliFlashUnlock( HALI_FLASH_ACCESS_READ );
    return( region );
}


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
 * @note    This function should only be used from within fwLog.c/oemHealth.c.
 *          It has multiple returns.
 *
 *****************************************************************************/
HALI_FLASH_REGION_TYPE fwLogFlashConvertRegionType( U32 LogRegion )
{
    /* Take an internal flash region flag and convert it to a HALI flash type.
     */
    if( (LogRegion & FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_2) ==
        FW_FAULT_QUEUE_MGMT_FLAG_MEMREGION_1 )
    {
        return HALI_FLASH_LOG_1;
    }
    else
    {
        return HALI_FLASH_LOG_2;
    }
}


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
 * @note    This function should only be used from within fwLog.c/oemHealth.c.
 *
 *****************************************************************************/
U32 fwLogFlashCalculatePointerOffset( void *PtrOffset, U32 LogRegion )
{
    /* Turn pointer into an offset from the base of a flash region. */
    return (U32)((PU8)PtrOffset -
                 (PU8)gFwFaultVars.PtrRegionPointers[LogRegion].PtrRegionBase);
}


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
BOOL fwLogFlashIsRegionFull( HALI_FLASH_REGION_TYPE FlashRegion )
{
    U32 regionLength;
    HALI_FLASH_STATUS fStatus;
    HALI_LOG_ENTRY_NONE checkEntry;
    HALI_LOG_ENTRY_NONE lastEntry;

    /* Get the size of the region. */
    regionLength = haliFlashGetRegionSize(FlashRegion);
    if( regionLength != HALI_FLASH_INVALID_REGION_SIZE )
    {
        memset(&checkEntry, 0xFFFFFFFF, sizeof(HALI_LOG_ENTRY_NONE));
        /* Pull the last record from the flash. */
        fStatus = haliFlashRegionRead((PU8)&lastEntry,
                                      FlashRegion,
                                      regionLength - sizeof(HALI_LOG_ENTRY_NONE),
                                      sizeof(HALI_LOG_ENTRY_NONE));
        if( fStatus == HALI_FLASH_SUCCESS )
        {
            /* If the last record has something other than all FFs, it is
             * populated, otherwise, fall through and return FALSE.
             */
            if( memcmp(&checkEntry, &lastEntry, sizeof(HALI_LOG_ENTRY_NONE)) )
            {
                return TRUE;
            }
        }
    }
    /* Everything else falls through to a false return. */
    return FALSE;
}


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
LOG_STATUS fwLogFlashClearLog( void )
{
    LOG_STATUS status;

    /* Clear both regions.  This will set the current region to noncurrent.
     * Also, set the head pointer to the tail.
     */
    status = fwLogFlashPrepareNextRegion();
    if ( status == LOG_STATUS_SUCCESS )
    {
        status = fwLogFlashPrepareNextRegion();
        if ( status == LOG_STATUS_SUCCESS )
        {
            gFwFaultVars.PtrLogHead = gFwFaultVars.PtrLogTail;

            /* Fix CQ 84200: showlogs command was not displaying entries
             * correctly. In order to get the first entry correct in the
             * buffer the empty flag must be set so that on the
             * subsequent add to the flash log the first flash memory
             * region is loaded with a valid entry. */

            gFwFaultVars.QueueMgmtFlags.u.Bits.LogEmpty =
                                    FW_FAULT_QUEUE_MGMT_FLAG_LOG_EMPTY;

            gFwFaultVars.CurrentLogSequence = EMPTY_CURRENT_LOG_SEQUENCE;
        }
    }

    return status;
}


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
 * @return  U32 - Size of decode data copied into PtrDecodeLog.
 *
 * @note Return of zero is seen as error. There are multiple returns.
 *
 *****************************************************************************/
U32 fwLogDecodeEntryData( char * PtrDecodeLog, PU16 PtrBufSizeRemaining, PU8 PtrLogEntry )
{
    U32 decodeSize = 0;
    PTR_HALI_LOG_ENTRY_NONE ptrLogEntry = (PTR_HALI_LOG_ENTRY_NONE)PtrLogEntry;

    if( PtrLogEntry == NULL || PtrDecodeLog == NULL )
    {
        return decodeSize;
    }
    /* display the data*/
    switch ( ptrLogEntry->LogDataHeader.ArgumentType )
    {
        case HALI_LOG_ARGS_STR:
            {
                break;
            }
        case HALI_LOG_ARGS_BOOT:
            {
                PTR_HALI_LOG_ENTRY_BOOT_CAUSE ptrLogBootEntry =
                    (PTR_HALI_LOG_ENTRY_BOOT_CAUSE)PtrLogEntry;
                LOGSNPRINTF( decodeSize, PtrDecodeLog, *PtrBufSizeRemaining,
                        "\r\nBootCause = 0x%x, FwMajor = 0x%x, FwMinor = 0x%x"
                        "\r\nFwUnit = 0x%x, FwDev = 0x%x", ptrLogBootEntry->BootCause,
                        ptrLogBootEntry->FwMajor, ptrLogBootEntry->FwMinor,
                        ptrLogBootEntry->FwUnit, ptrLogBootEntry->FwDev );
                break;
            }
        case HALI_LOG_ARGS_CDB_SENSE:
            {
                U8 index;

                PTR_HALI_LOG_ENTRY_CDB_SENSE ptrLogCdbEntry =
                    (PTR_HALI_LOG_ENTRY_CDB_SENSE)PtrLogEntry;

                LOGSNPRINTF( decodeSize,  PtrDecodeLog, *PtrBufSizeRemaining,
                         "\r\nSenseKey = 0x%x, ASC = 0x%x, ASCQ = 0x%x"
                         "\r\nInitId = %08X"
                         "\r\n16 byte CDB data:\n\r",
                         ptrLogCdbEntry->SenseKey,ptrLogCdbEntry->ASC,
                         ptrLogCdbEntry->ASCQ, ptrLogCdbEntry->InitiatorId );

                for( index = 0;index < 16; index++ )
                {
                    LOGSNPRINTF( decodeSize,  PtrDecodeLog + decodeSize, *PtrBufSizeRemaining,
                                           "0x%02x ",ptrLogCdbEntry->CDB[index]);
                    if( index == 7 )
                    {
                        LOGSNPRINTF( decodeSize, PtrDecodeLog + decodeSize, *PtrBufSizeRemaining,
                                               "%s", "\n\r");
                    }
                }
                break;
            }
        case HALI_LOG_ARGS_FAULT_DIAG_INFO:
            {
                PTR_HALI_LOG_ENTRY_FAULT_DIAG_INFO ptrLogFaultEntry =
                    (PTR_HALI_LOG_ENTRY_FAULT_DIAG_INFO)PtrLogEntry;

                if( ptrLogFaultEntry->LogDataHeader.LogCode == HALI_LOG_CODE_FAULT_DIAGNOSTIC_INFO_1 )
                {
                    LOGSNPRINTF( decodeSize,  PtrDecodeLog, *PtrBufSizeRemaining,
                                            "\r\nFaultCode = 0x%08X, "
                        "CallingLine = 0x%08X, ReturnAddress = 0x%08X"
                         "\r\nCalling Module = %s",
                        ptrLogFaultEntry->FaultDiag.Info1.FaultCode,
                          ptrLogFaultEntry->FaultDiag.Info1.CallingLine,
                        ptrLogFaultEntry->FaultDiag.Info1.ReturnAddress,
                         ptrLogFaultEntry->FaultDiag.Info1.CallingModule );
                }
                else
                {
                   decodeSize += fwLogDecodeHexDwords(PtrDecodeLog, PtrBufSizeRemaining,
                                               (PU32)ptrLogFaultEntry->FaultDiag.Info2.StackTrace,
                                               sizeof(ptrLogFaultEntry->FaultDiag.Info2.StackTrace));
                }
                break;
            }
        default:
            {
                decodeSize += fwLogDecodeHexDwords(PtrDecodeLog, PtrBufSizeRemaining,
                                      (PU32)((PU8)PtrLogEntry + sizeof(LOG_ENTRY_HEADER) +
                                      sizeof(LOG_DATA_HEADER)), ( sizeof(HALI_LOG_ENTRY_NONE)
                                      - sizeof(LOG_ENTRY_HEADER) - sizeof(LOG_DATA_HEADER) ));
            }
    }
    return decodeSize;
}


#if ( ENABLE_SES )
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
 * @return U32 - Size of decode data copied into PtrDecodeLog
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
U32 fwLogDecodeSesLogs( char * PtrDecodeLog, PU16 PtrBufSizeRemaining, PU8 PtrLogEntry )
{
    U32 decodeSize = 0;
    PTR_SES_LOG_ENTRY ptrSesLogEntry = (PTR_SES_LOG_ENTRY)PtrLogEntry;
    char timeStampString[80];

    if( !ptrSesLogEntry )
    {
        return decodeSize;
    }
    /* create a system clock or uptime readable string from the timestamp */
    haliHealthCreateTimeStampString( ptrSesLogEntry->LogEntryHeader.Timestamp,
                                     timeStampString );

    LOGSNPRINTF( decodeSize, PtrDecodeLog, *PtrBufSizeRemaining, "\r\n<%s>:"
                                     "SES Log: ",
                                    timeStampString );
    PtrDecodeLog += decodeSize;
    switch ( ptrSesLogEntry->SesLog.Category )
    {
        case  SES_LOG_CATEGORY_ELEMENT_INFO:
        {
            SES_LOG_ENTRY_ELEMENT_INFO SesLogElementInfo  =
                                ptrSesLogEntry->SesLog.u.ElementInfo;
            LOGSNPRINTF( decodeSize, PtrDecodeLog, *PtrBufSizeRemaining,
             "\r\nElementType = 0x%01x, ElementNo = 0x%01x, StatusData = 0x%01x",
             SesLogElementInfo.ElementType, SesLogElementInfo.ElementNo,
             SesLogElementInfo.StatusData );
            break;
        }
        case  SES_LOG_CATEGORY_ALARM:
        {
            SES_LOG_ENTRY_ALARM SesLogAlarm  =
                                ptrSesLogEntry->SesLog.u.Alarm;
            LOGSNPRINTF( decodeSize, PtrDecodeLog, *PtrBufSizeRemaining,
             "\r\nSetValue = 0x%04x, CapturedValue = 0x%04x, ElementType = 0x%01x"
             "\r\nElementNo = 0x%x, Threshold = 0x%01x ", SesLogAlarm.SetValue,
             SesLogAlarm.CapturedValue, SesLogAlarm.ElementType,
             SesLogAlarm.ElementNo, SesLogAlarm.Threshold );
            break;
        }
        case  SES_LOG_CATEGORY_MSG:
        {
            SES_LOG_ENTRY_MSG SesLogMsg  =
                            ptrSesLogEntry->SesLog.u.Msg;
            char * ptrMsg = SesLogMsg.String;

            LOGSNPRINTF( decodeSize, PtrDecodeLog, *PtrBufSizeRemaining, "\r\n%s", ptrMsg );
            break;
        }
        default:
         {
            LOGSNPRINTF( decodeSize, PtrDecodeLog, *PtrBufSizeRemaining, "%s","\r\nInvalid Message" );
            break;
         }
    }
    return decodeSize;
}
#endif /* ENABLE_SES */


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
 *                      buffer.
 * @param Length - The length of DWord array in bytes
 *
 * @return  U32 - Size of decode data copied into PtrDecodeLog
 *
 *****************************************************************************/
U32 fwLogDecodeHexDwords( char * PtrDecodeLogBuf, PU16 PtrBufSizeRemaining,
                          PU32 PtrDWordArray, U32 Length )
{
    U32 index, decodeSize = 0;

    for( index = 0;
         index < (Length / sizeof(U32));
         index++ )
    {
        if( !(index & 0x3) )
        {
            LOGSNPRINTF( decodeSize, PtrDecodeLogBuf + decodeSize, *PtrBufSizeRemaining, "%s", " \r\n");
        }
        LOGSNPRINTF( decodeSize, PtrDecodeLogBuf + decodeSize, *PtrBufSizeRemaining, " %08x ", PtrDWordArray[index]);
    }
    return decodeSize;
}


/**
 *
 * @Name:   fwLogDecodeEntry()
 *
 * @Description:    This API decodes the given log
 *             entry and copies it into decode buffer which is
 *             passed as input parameter.
 *
 * @param PtrDecodeLog - Pointer to buffer where decode data
 *                     will be stored for given log entry.
 * @param  PtrLogEntry - Pointer to Log Entry.
 * @param  DecodeMode -  Decode mode for given log entry.
 *                      #FW_DECODE_HEX
 *                      #FW_DECODE_NORMAL
 *                      #FW_DECODE_DETAIL
 *
 * @return  U32 - Size of decode data copied into PtrDecodeLog
 *
 *****************************************************************************/
U32 fwLogDecodeEntry( char * PtrDecodeLog, PU8 PtrLogEntry,
                      U8 DecodeMode )
{
    U32 decodeSize = 0;
    BOOL dumpHex = FALSE;
    PTR_HALI_LOG_ENTRY_NONE ptrLogEntry = (PTR_HALI_LOG_ENTRY_NONE)PtrLogEntry;
    char * logCodeStrings[] = HALI_LOG_CODE_STRINGS;
    char * logLocaleStrings[] = HALI_LOG_LOCALE_STRINGS;
    char * ptrStartBuf = PtrDecodeLog;
    U16 bufSizeRemaining = (U16)MAX_LOG_ENTRY_DECODE_SIZE;
    char timeStampString[80];

    if( ptrLogEntry == NULL || PtrDecodeLog == NULL )
    {
        return decodeSize;
    }

    /* Sanity check - make sure that the qualifier is not 0xFFFF. */
    if( ptrLogEntry->LogEntryHeader.LogEntryQualifier !=
        HALI_LOG_ENTRY_QUAL_UNUSED )
    {
        /* If this is an LSI string log, then it can be decoded.  All
         * other logs are printed in hex format.
         */
        if( (ptrLogEntry->LogEntryHeader.LogEntryQualifier ==
             HALI_LOG_ENTRY_QUAL_BRCM_LOG_ENTRY) )
        {
            if( DecodeMode == FW_DECODE_HEX )
            {
                dumpHex = TRUE;
            }
            else
            {
                /* Display the header */
                if( ( ptrLogEntry->LogDataHeader.LogCode < sizeof(logCodeStrings)/sizeof(PU8) ) &&
                    ( ptrLogEntry->LogDataHeader.Locale < sizeof(logLocaleStrings)/sizeof(PU8)) )
                {
                    /* create a system clock or uptime readable string from the timestamp */
                    haliHealthCreateTimeStampString( ptrLogEntry->LogEntryHeader.Timestamp,
                                                     timeStampString );

#if ( ENABLE_SES )
                    if( ptrLogEntry->LogDataHeader.Locale == HALI_LOG_LOCALE_SES )
                    {
                        /* SES Log decodes handled in a seperate way */
                        decodeSize += fwLogDecodeSesLogs( ptrStartBuf, &bufSizeRemaining, PtrLogEntry );
                    }
                    else
                    {
#endif
                        if( ptrLogEntry->LogDataHeader.ArgumentType == HALI_LOG_ARGS_STR )
                        {
                            LOGSNPRINTF( decodeSize, ptrStartBuf,bufSizeRemaining,"<%s>:%s:%s",
                                         timeStampString,
                                         logLocaleStrings[ptrLogEntry->LogDataHeader.Locale],
                                         ((PTR_HALI_LOG_ENTRY_STRING)ptrLogEntry)->ArgString );
                        }
                        else
                        {
                            LOGSNPRINTF( decodeSize, ptrStartBuf,bufSizeRemaining,"<%s>:%s:%s",
                                         timeStampString,
                                         logLocaleStrings[ptrLogEntry->LogDataHeader.Locale],
                                         logCodeStrings[ptrLogEntry->LogDataHeader.LogCode]);
                            if( DecodeMode == FW_DECODE_DETAIL )
                            {
                                PtrDecodeLog = ptrStartBuf + decodeSize;
                                /* display Data Also */
                                decodeSize += fwLogDecodeEntryData( PtrDecodeLog , &bufSizeRemaining,
                                                                    PtrLogEntry );
                            }
                        }/* Decode for supported argument types other than string*/
#if ( ENABLE_SES )
                    }/* Decode for SDK locales except SES*/
#endif
                }/* Decode for SDK Locales */
                else
                {
                    /* Decode for OEM logs */
                    decodeSize += oemLogDecodeEntry(PtrDecodeLog, &bufSizeRemaining,
                                                    PtrLogEntry, DecodeMode );
                }
            }/* Show log display in default/detail mode*/
        }/* Decoding for LSI qualified entries*/
        else
        {
            /* Currently we decode only LSI qualified messages.
             *  dump the Hex log data */
            dumpHex = TRUE;
        }
        if( dumpHex == TRUE )
        {
            decodeSize += fwLogDecodeHexDwords(ptrStartBuf, &bufSizeRemaining,
                                               (PU32)PtrLogEntry , sizeof(HALI_LOG_ENTRY_NONE));
        }
        PtrDecodeLog = ptrStartBuf + decodeSize;
        LOGSNPRINTF( decodeSize, PtrDecodeLog, bufSizeRemaining, "%s", "\r\n");
    }
    return decodeSize;
}
