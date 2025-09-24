/***************************************************************************
 *                                                                         *
 *  (c) 2012-2014 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  fileStructure.c
 *          Title:  Handler for the FILE structure
 *     Programmer:  Brett Henning
 *  Creation Date:  January 24, 2012
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  08/11/14  SVN       SCGCQ00738753: Copyright header updated.
 *  01/24/12  BJH       Initial version
 *
 * Description
 * ------------
 *  This file contains the handler for the FILE structure.  For clarification,
 *  this does not in any way provide file system capabilities.
 *
 *-------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "stdio.h"
#include "fileStructure.h"

/* Buffer record storage array. */
static FILE_RECORD sFileRecords[MAX_FILE_POINTERS];


/**
 * @Name: fileGetRecord()
 *
 * @Description: This function takes a FILE pointer and returns the buffer
 *             record associated with that pointer.  This function does not deal
 *             with any of the memory management associated with the PtrBuffer
 *             field in _FILE_RECORD.
 *
 * @param PtrFile - Pointer to a FILE structure to look up
 *
 * @return A pointer to the buffer record associated with the FILE pointer.
 *         Otherwise, a NULL value if the look up failed.
 *
 *****************************************************************************/
PTR_FILE_RECORD fileGetRecord(FILE * PtrFile)
{
    PTR_FILE_RECORD ptrReturn = NULL;

    if( PtrFile->_io_channel < MAX_FILE_POINTERS )
    {
        ptrReturn = &(sFileRecords[PtrFile->_io_channel]);
    }

    return ptrReturn;
}


/**
 * @Name: fileAddRecord()
 *
 * @Description: This function takes a FILE pointer and an interface handle and
 *             associates the FILE pointer with a buffer record.  It fills in
 *             the FILE pointer with the needed information so that look ups
 *             will succeed.
 *
 * @param PtrFile - Pointer to a FILE structure to fill in
 * @param InterfaceHandle - The interface handle for the FILE pointer being
 *                        created (i.e. telnet)
 *
 * @retval FILE_STATUS_SUCCESS - Success
 * @retval FILE_STATUS_FAILED - General failure
 * @retval FILE_STATUS_UNAVAILABLE - All of the available instances for the give
 *                              interface are in use.
 * @retval FILE_STATUS_NO_MEMORY - The malloc of a buffer in the buffer record
 *                             failed.
 *
 * @note: Offset 0 is reserved for the UART.
 *****************************************************************************/
FILE_STATUS fileAddRecord(FILE * PtrFile, U8 InterfaceHandle )
{
    PTR_FILE_RECORD ptrRecord = NULL;
    U32 index;
    FILE_STATUS status = FILE_STATUS_FAILED;
    HALI_OS_INTERRUPT_POSTURE oldPosture;

    /* The UART is treadted as a special case. */
    if( InterfaceHandle == STDIO_UART_IO_HANDLE )
    {
        sFileRecords[UART_IO_CHANNEL].Header.Flags.Bits.InUse = TRUE;
        sFileRecords[UART_IO_CHANNEL].Header.InterfaceHandle = InterfaceHandle;
        memset(PtrFile, 0, sizeof(FILE));
        PtrFile->_io_channel = UART_IO_CHANNEL;
        PtrFile->_io_readable = 1;
        PtrFile->_io_writable = 1;
        PtrFile->_io_readwrite = 1;
        status = FILE_STATUS_SUCCESS;
    }
    else
    {
        /* Disable interrupts so that only one caller is touching the buffer
         * table at one time.
         */
        oldPosture = haliOsInterruptControl(HALI_OS_INTERRUPT_DISABLE);

        /* Search the table, starting after the UART reserved entry, to find an
         * available FILE buffer record.
         */
        for( index = UART_IO_CHANNEL + 1; index < MAX_FILE_POINTERS; index++ )
        {
            ptrRecord = &sFileRecords[index];
            if( ptrRecord->Header.Flags.Bits.InUse == FALSE )
            {
                ptrRecord->Header.Flags.Bits.InUse = TRUE;
                ptrRecord->Header.InterfaceHandle = InterfaceHandle;
                memset(PtrFile, 0, sizeof(FILE));
                PtrFile->_io_channel = index;
                /* The file pointer must be set to readable/writable to allow
                 * GHS C runtime to work.
                 */
                PtrFile->_io_readable = 1;
                PtrFile->_io_writable = 1;
                PtrFile->_io_readwrite = 1;
                status = FILE_STATUS_SUCCESS;
                break;
            }
            status = FILE_STATUS_UNAVAILABLE;
        }
        haliOsInterruptControl(oldPosture);
    }

    return status;
}


/**
 * @Name: fileClearRecord()
 *
 * @Description: This function takes a FILE pointer and clears the buffer record
 *             associated with that pointer.
 *
 * @param PtrFile - Pointer to a FILE structure to clear
 *
 * @return None
 *
 * @note: This function does not free any allocated memory in the _FILE_RECORD.
 *      All memory should be freed before calling this function.
 *
 *****************************************************************************/
void fileClearRecord(FILE * PtrFile)
{
    PTR_FILE_RECORD ptrRecord;

    ptrRecord = fileGetRecord(PtrFile);
    /* Clear the entire entry. */
    if( ptrRecord != NULL )
    {
        memset(ptrRecord, 0, sizeof(FILE_RECORD));
    }

    /* Clear the FILE structure that was passed in so that it can't be reused.
     */
    memset(PtrFile, 0, sizeof(FILE));
}



