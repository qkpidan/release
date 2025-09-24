/***************************************************************************
 *                                                                         *
 *  (c) 2012-2014 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  fileStructure.h
 *          Title:  Header for the FILE structure
 *     Programmer:  Brett Henning
 *  Creation Date:  January 24, 2012
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  10/28/14  DJG       Removed USB for Cub (SCGCQ00787409).
 *  08/11/14  SVN       SCGCQ00738753: Copyright header updated.
 *  04/01/13  CDH       SCGCQ00391836: Added sas inband support to execute and
 *                      display results of SDK CLI commands.
 *  09/12/12  AVT       SCGCQ00332121: Updated MAX_FILE_POINTERS to incorporate
 *                      USB.
 *  04/24/12  MPB       SCGCQ00277249 -Removed extra include files.
 *  04/18/12  KA        SCGCQ00271073: Added conditional macro for USB, Telnet
 *                      and SSH header files
 *  01/24/12  BJH       Initial version
 *
 * Description
 * ------------
 *  This file contains the prototypes for the FILE structure.  For
 *  clarification, this does not in any way provide file system capabilities.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _FILE_STRUCTURE_H
#define _FILE_STRUCTURE_H

/** The FILE structure is only used for ARM RVDS builds and is defined to match
 *  the version found in the GHS stdio.h. The 14-byte _io_channel is used to
 *  look up a record of type _FILE_RECORD. There is also a set of three flags
 *  that are used by the GHS runtime. Any field that needs to be stored for FILE
 *  buffer manipulation should be added to _FILE_RECORD. The __FILE structure
 *  must be defined before including stdio.h, which uses it in a typedef.
 */
#if __ARMCC_VERSION
struct __FILE
{
    U16 _io_channel:14;
    U16 Reserved1:2;

    U8  _io_readable:1;     /* file may be read at this time */
    U8  _io_writable:1;     /* file may be written at this time */
    U8  _io_readwrite:1;    /* file opened for both reading and writing */
    U8  Reserved2:5;
    U8  Reserved3;
};
#endif

#include "stdio.h"

/* These handles are used in conjunction with the FILE structure to determine
 * which low level input/output driver should be used.
 */
#define STDIO_UART_IO_HANDLE        (0)
#define STDIO_FW_FAULT_IO_HANDLE    (1)
#define STDIO_TELNET_IO_HANDLE      (2)
#define STDIO_SSH_IO_HANDLE         (3)
#define STDIO_USB_IO_HANDLE         (4)
#define STDIO_SAS_CLI_IO_HANDLE     (5)


/** The maximum number of FILE pointers to allow.  The number is based on
 *  UART (1) + Debug (1) + telnet (4+1) + USB(1) + SAS CLI(1).
 *  The FILE handler code does not care which interface has run
 *  out of FILE handles, only that the max number not be
 *  violated.
 */
#define MAX_FILE_POINTERS           (9)
/** The UART uses offset 0 as stdout and stdin are set to this interface. */
#define UART_IO_CHANNEL             (0)

/** Flags for the FILE Record. */
typedef union _FILE_RECORD_FLAGS
{
    struct {
        U8 InUse:1;
        U8 Reserved:7;
    } Bits;
    U8 Byte;
} FILE_RECORD_FLAGS, *PTR_FILE_RECORD_FLAGS;

/** Header for the FILE record. */
typedef struct _FILE_RECORD_HEADER
{
    /** Bookkeeping flags for the record */
    FILE_RECORD_FLAGS Flags;
    /** The interface for this FILE. */
    U8  InterfaceHandle;
} FILE_RECORD_HEADER, *PTR_FILE_RECORD_HEADER;

/** The structure used for CLI IO buffering.  The FILE management and
 *  retargeting functions use the header.  The rest of the members of this
 *  structure are for use by the interface code.
 */
typedef struct _FILE_RECORD
{
    /** Header, reserved for the FILE structure handling code. */
    FILE_RECORD_HEADER Header;
    /** Index storage for use by the interface specific code. */
    U16 ConnectionIndex;
    /** Size of the buffer */
    U16 Size;
    /** Current append index within the buffer */
    U16 AppendIdx;
    /** Pointer to the character array buffer. Populated if there is a valid IO
     *  buffer or NULL if there is no buffer associated. */
    PU8 PtrBuffer;
} FILE_RECORD, *PTR_FILE_RECORD;


/** FILE operation return codes. */
typedef enum _FILE_STATUS
{
    FILE_STATUS_SUCCESS = 0,
    FILE_STATUS_FAILED,
    FILE_STATUS_UNAVAILABLE,
    FILE_STATUS_NO_MEMORY,
} FILE_STATUS;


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
PTR_FILE_RECORD fileGetRecord(FILE * PtrFile);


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
 *****************************************************************************/
FILE_STATUS fileAddRecord(FILE * PtrFile, U8 InterfaceHandle );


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
void fileClearRecord(FILE * PtrFile);


#endif /* _FILE_STRUCTURE_H */
