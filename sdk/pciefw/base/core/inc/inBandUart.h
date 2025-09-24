/***************************************************************************
 *                                                                         *
 *  (c) 2013-2016 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name: inBandUart.h
 *          Title: Header for InBand Uart
 *     Programmer: Charles Henry
 *  Creation Date: Feb 27, 2013
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  12/09/16  BP    SCGCQ01213755: Replaced SAS_ADDRESS struct with U64.
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT include to SCSI.
 *  03/28/16  BP    SCGCQ01046330: inBandUartValidateAddress() now accepts
 *                  32-bit identifier rather than SAS address.
 *  03/28/16  BP    Initial version seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the prototypes and definitions for the InBand Uart.
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _INBANDUART_H
#define _INBANDUART_H

/** @addtogroup Inband Uart
 *  @{ */

#include "scsiCmdHandler.h"
#include "readWriteBuffer.h"
#include "cliCore.h"

/* Default size of in-band CLI response buffer */
#define INBAND_UART_RX_DATA_SIZE 1024

/* Amount of time (in seconds) to wait on a full response
 * buffer before terminating the active command.  This is used
 * to prevent internal resources (such as a trace buffer lock)
 * from being held indefinitely
 */
#define INBAND_UART_BUFFER_FULL_TIMEOUT   (5)

/* Number of chars to drop between relinquishes when a command is terminated */
#define INBAND_UART_DROP_CHAR_THRESHOLD 1024

/** Response buffer events */
#define INBAND_UART_RESP_EVENT_BUF_FULL 0x00000001
#define INBAND_UART_RESP_EVENT_BUF_AVAIL 0x00000002

/** Command buffer events */
#define INBAND_UART_CMD_EVENT_NEW_CMD 0x00000004
#define INBAND_UART_CMD_EVENT_CMD_TERM 0x00000008

#define INBAND_UART_SEND_BUFFER_WAIT_EVENTS (INBAND_UART_RESP_EVENT_BUF_AVAIL |\
                                           INBAND_UART_CMD_EVENT_CMD_TERM )

#define INBAND_UART_READ_BUFFER_WAIT_EVENTS (INBAND_UART_RESP_EVENT_BYTE_AVAIL |\
                                           INBAND_UART_CMD_EVENT_CMD_TERM )

/**
 * Structure to represent the circular response buffer.
 */
typedef struct _INBAND_CLIENT_RESPONSE_BUFFER
{
    /** Index within response buffer of the next byte to read */
    U32     read;
    /** Index within response buffer of the next byte to write */
    U32     write;
    /** Parity for the number of times that read and write have wrapped.
        0 if they have wrapped the same number of times, 1 if not. */
    U8      wrap_parity;
    /** The array used for the buffer */
    U8      buffer[INBAND_UART_RX_DATA_SIZE];
} INBAND_CLIENT_RESPONSE_BUFFER, *PTR_INBAND_CLIENT_RESPONSE_BUFFER;

/** This macro checks if the response buffer is full and evaluates true if it is */
#define circularBufferFullMacro( buffer ) \
    ( ( buffer.read == buffer.write ) && buffer.wrap_parity )

/** This macro checks if the response buffer is empty and evaluates true if it is */
#define circularBufferEmptyMacro( buffer ) \
    ( ( buffer.read == buffer.write ) && !buffer.wrap_parity )

/** This macro assumes a 0 minimum index and wraps back if index goes past the end of the buffer */
#define enforceCircularBufferMacro( index, bufferSize, parity ) \
    if( index >= bufferSize ) \
    { \
        index -= bufferSize; \
        parity ^= 0x1; \
    }

/**
 * Structure for maintaining connection status and information.
 * Also holds the cli response buffer.
 */
typedef struct _INBAND_CLIENT_CONN_INFO
{
    /** Cli Response Buffer */
    INBAND_CLIENT_RESPONSE_BUFFER CliRespBuffer;

    /**
     * Size of read transfer to host.
     */
    U32 TransferSize;

    /**
     * SAS Address of initiator that is
     * executing a command within this CLI
     * session.  An address set to zero
     * means there is no active initiator.
     */
    U64 ActiveInitiator;

    /**
     * Determines if Active command should be
     * terminated.
     */
    BOOL TerminateCmd;

    /**
     * Success in sending data to host
     * during a read buffer request.  This
     * will be set after we successfully
     * send cli response data to the host.
     */
    BOOL DataSendSuccess;

    /**
     * Event Object Handle for waiting on
     * full response buffer and new
     * commands from the SCSI handler.
     */
    HALI_OS_HANDLE BufWaitEvent;

    /**
     * Mutex to control access to CLI
     * command buffer.
     */
    HALI_OS_HANDLE  CmdBufMutex;

    /**
     * Set when cli has transferred all
     * its data into the buffer.  Cleared
     * when a new cli command starts to
     * execute.
     */
    BOOL TransferComp;

    /**
     * Data offset of transmitted data to
     * the host.  Offset updated when
     * transmitting data to host. Compared
     * to requested offset from host on
     * next read buffer request.
     */
    U32 CmdRespOffset;

    /**
     * Stored sequence ID of executing command.  This
     * is registered by the host in the last accepted
     * write buffer request.
     */
    U16 SequenceId;

    /**
     * The amount of time to wait (in ticks) while the internal
     * response buffer is full before terminating the active
     * command (so as to not hold resources such as the trace
     * buffer lock indefinitely).
     */
    U32 BufferFullTimeout;

    /**
     * Counts the number of characters dropped after CLI command
     * termination.
     */
    U16 NumDroppedChars;
}INBAND_CLIENT_CONN_INFO, *PTR_INBAND_CLIENT_CONN_INFO;

/** Max in-band cli sessions */
#define INBAND_UART_MAX_SESSIONS 0x1

/**
 *
 * @Name:           inBandUartInitSession()
 *
 * @Description:    This function creates a new inband cli thread if the max
 *                  number of inband cli sessions has not been reached.  It
 *                  also initializes the INBAND_CLIENT_CONN_INFO structure
 *                  associated with the new thread.
 *
 *  @return         HALI_OS_STATUS - Result of creating the cli thread.
 *                  Returns HALI_OS_SUCCESS if successful.
 *
 *  @note           This API must be called from thread context only.
 *
 *****************************************************************************/
HALI_OS_STATUS inBandUartInitSession( void );


/**
 * @Name:           inBandUartValidateAddress()
 *
 * @Description:    This function validates the incoming SAS address.
 *
 * @param           CliAddress - Identifier of the requesting host.
 *
 * @return          BOOL - TRUE if the specified SAS Address matches the stored
 *                  in-band SAS Address.
 *
 *****************************************************************************/
BOOL inBandUartValidateAddress( U32 CliAddress );


/**
 * @Name:           inBandUartSetSendSuccess()
 *
 * @Description:    This function sets the data send success variable in the
 *                  client connection information to TRUE.
 *
 * @param           SendResult - Whether or not the attempt was successful.
 *                  TRUE means that it was successful.
 *
 * @return          void
 *
 *****************************************************************************/
void inBandUartSetSendSuccess( BOOL SendResult );


/**
 * @Name:           inBandUartSetTransferComplete()
 *
 * @Description:    This function sets the transfer complete variable in the
 *                  client connection information to the specified value.
 *
 * @param           TransStatus - Whether or not the transfer is complete.
 *                  TRUE means that the transfer is complete.
 *
 * @return          void
 *
 *****************************************************************************/
void inBandUartSetTransferComplete( BOOL TransStatus );


/**
 * @Name:           inBandUartDataAvail()
 *
 * @Description:    This function retrieves the number of bytes of data
 *                  available to be read in the response buffer.
 *
 * @param           PtrDataAvail - Points to the value that represents the
 *                  number of bytes available to be read.  This value will be
 *                  updated if the in-band session is open.
 *
 * @return          BOOL -
 *                    TRUE if the in-band session is open.
 *                    FALSE if the in-band session is not running.
 *
 *****************************************************************************/
BOOL inBandUartDataAvail( PU32 PtrDataAvail );


/**
 * @Name:           inBandUartReadResponseBuffer()
 *
 * @Description:    This function copies in-band header data and data from the
 *                  response buffer into the specified buffer.  This function
 *                  is responsible for setting the DataTransComplete bit in the
 *                  header when the command has finished processing and the
 *                  response buffer has been emptied.
 *
 * @param           Size - Number of bytes to read.  This includes the size of
 *                  the header.
 *
 * @param           PtrDstData - Pointer to the buffer that header and response
 *                  buffer will be copied into.
 *
 * @return          void
 *
 *****************************************************************************/
void inBandUartReadResponseBuffer( U32 Size, PU8 PtrDstData );


/**
 * @Name:           inBandUartReadResponseBufferEnd()
 *
 * @Description:    This function updates the CmdRespOffset within the inband
 *                  uart structure.  It also wakes the inband cli thread if it
 *                  is waiting because the command response buffer is full.
 *
 * @return          void
 *
 *****************************************************************************/
void inBandUartReadResponseBufferEnd( void );


/**
 * @Name:           inBandUartReadValidate()
 *
 * @Description:    This function validates the read buffer request.  It checks
 *                  that the offset matches the expected offset for the current
 *                  command and that the size is large enough for the in-band
 *                  header.
 *
 * @param           Offset - The requested buffer offset.
 *
 * @param           Size - The requested read size.
 *
 * @return          RW_BUFFER_STATUS -
 *                    RW_BUFFER_STS_SUCCESS if field validation is successful.
 *                    RW_BUFFER_STS_READ_FAILURE if field validation fails.
 *
 *****************************************************************************/
RW_BUFFER_STATUS inBandUartReadValidate( U32 Offset, U32 Size );


/**
 * @Name:           inBandUartWriteCommandBuffer()
 *
 * @Description:    This function handles copying write buffer data into the
 *                  cli command buffer, notifying the thread of a new command,
 *                  and registering the host's address as the active initiator.
 *
 * @param           Size - The number of bytes being copied.
 *
 * @param           PtrSrcData - Pointer to the buffer to be copied.
 *
 * @return          RW_BUFFER_STATUS -
 *                    RW_BUFFER_STS_SUCCESS if write is successful.
 *                    RW_BUFFER_STS_READ_FAILURE if write fails.
 *****************************************************************************/
RW_BUFFER_STATUS inBandUartWriteCommandBuffer( U32 Size, PU8 PtrSrcData );


/**
 * @Name:           inBandUartReadCommandBuffer()
 *
 * @Description:    This function waits for a new command to be received for
 *                  the in-band client.  It copies the command data into the
 *                  specified buffer and returns the status of the read.
 *
 * @param           PtrDstData - Pointer to the buffer to be copied into.
 *
 * @return          HALI_OS_STATUS - HALI_OS_SUCCESS if read is successful.
 *****************************************************************************/
HALI_OS_STATUS inBandUartReadCommandBuffer( PU8 PtrDstData );


/**
 *
 * @Name:   inBandUartSendDataToBuffer()
 *
 * @Description: This function copies data into the cli response
 *             buffer.  It will wait on an event object if the
 *             response buffer is full.
 *
 * @param  PtrBuffer Pointer to data that will be copied into
 *                   response buffer.
 *
 * @return BOOL - Returns success if data was written to buffer.
 *
 *****************************************************************************/
BOOL inBandUartSendDataToBuffer( PU8 PtrBuffer );


/**
 *
 * @Name:           inBandUartResponseBufferClear()
 *
 * @Description:    This function clears the Uart response buffer and sets the
 *                  variables associated with accessing its elements to their
 *                  initial values.
 *
 * @return          void
 *
 *****************************************************************************/
void inBandUartResponseBufferClear( void );


/**
 * @Name:           inBandUartResponseBufferWriteByte()
 *
 * @Description:    Writes one byte into the circular response buffer.
 *
 * @param           PtrByteToWrite - Points to the value that will be written
 *                  into the response buffer.
 *
 * @return          BOOL - Returns TRUE if the byte was written, or FALSE if
 *                  it was not written.
 *
 * @note            This function waits on INBAND_UART_SEND_BUFFER_WAIT_EVENTS
 *                  if it is called while the buffer is full.
 *
 *****************************************************************************/
BOOL inBandUartResponseBufferWriteByte( PU8 PtrByteToWrite );


/**
 * @Name:           inBandUartResponseBufferReadByte()
 *
 * @Description:    Reads one byte from the response buffer.
 *
 * @return          U8 - The value of the byte stored at the read index of the
 *                  response buffer.
 *
 * @note            This function returns a null character if it is called
 *                  while the response buffer is empty.
 *
 *****************************************************************************/
U8 inBandUartResponseBufferReadByte( void );

/** @} */

#endif /* _INBANDUART_H */
