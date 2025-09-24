/***************************************************************************
 *                                                                         *
 *  (c) 2013-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  inBandUart.c
 *          Title:  InBand Uart
 *     Programmer:  Charles Henry
 *  Creation Date:  February 27, 2013
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  03/04/19  PRV   PEXSW-955: Correct code to validate IOC num.
 *  12/09/16  BP    SCGCQ01213755: Replaced SAS_ADDRESS struct with U64.
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT elements to SCSI.
 *  03/28/16  BP    SCGCQ01046330: inBandUartValidateAddress() now accepts
 *                  32-bit identifier rather than SAS address.
 *  03/28/16  BP    Initial version seeded from Cub.
 *
 * Description
 * ------------
 *  This file defines functions for the InBand Uart
 *
 *-----------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "fileStructure.h"
#include "cliCore.h"
#include "cliCommon.h"
#include "cliPlatform.h"
#include "cliUplDl.h"
#include "cliMisc.h"
#include "scsiCmdHandler.h"
#include "readWriteBuffer.h"
#include "inBandUart.h"

/*  This structure holds CLI session information . */
static CLI_SESSION_INFO sInBandSessionInfo = {0};

static U8 sInBandOpenSessions = 0;

static INBAND_CLIENT_CONN_INFO sInBandClientInfo = {0};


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
BOOL inBandUartDataAvail( PU32 PtrDataAvail )
{
    BOOL status = TRUE;

    /* Only allow read requests when cli thread is running. */
    if( sInBandOpenSessions != 0 )
    {
        /* If full, then there are INBAND_UART_RX_DATA_SIZE bytes available */
        if( circularBufferFullMacro( sInBandClientInfo.CliRespBuffer ) )
        {
            *PtrDataAvail = INBAND_UART_RX_DATA_SIZE;
        }
        else
        {
            /* Calculate the bytes between the write and read indices and wrap */
            *PtrDataAvail = ( INBAND_UART_RX_DATA_SIZE +
                              sInBandClientInfo.CliRespBuffer.write -
                              sInBandClientInfo.CliRespBuffer.read ) % INBAND_UART_RX_DATA_SIZE;
        }
    }
    else
    {
        status = FALSE;
    }
    return( status );
}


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
RW_BUFFER_STATUS inBandUartWriteCommandBuffer( U32 Size, PU8 PtrSrcData )
{
    RW_BUFFER_STATUS                        status;
    U32                                     flags;
    PU8                                     ptrData;
    PTR_RW_BUFFER_INBAND_WRITE_DATA_HEADER  ptrHeader;
    U16                                     dataSize;

    /* Set pointers to the header and the data, and calculate data size */
    ptrData = PtrSrcData + sizeof(RW_BUFFER_INBAND_WRITE_DATA_HEADER);
    dataSize = Size - sizeof(RW_BUFFER_INBAND_WRITE_DATA_HEADER);
    ptrHeader = (PTR_RW_BUFFER_INBAND_WRITE_DATA_HEADER)PtrSrcData;

    /* Create thread if cli session doesn't exist yet. */
    if( sInBandOpenSessions == 0 )
    {
        inBandUartInitSession();
    }

    /*
     * Only allow request if the sas address has been set and
     * the header is properly formatted in the received data.
     */
    if( ( ptrHeader->RequestType == RW_BUFFER_INBAND_CLI_RQST_TYPE ) &&
        ( scsiGetCmdHlrGlobalVarPtrMacro()->InBandCliInitiatorId < HALI_MAX_IOC  ) )
    {
        /* Accepted new command so terminate executing command. */
        sInBandClientInfo.TerminateCmd = TRUE;

        /*
         * If cli thread is waiting on buffer available event
         * then we need to wake it.
         */
        if( haliOsEventFlagsGet( sInBandClientInfo.BufWaitEvent,
                                 INBAND_UART_RESP_EVENT_BUF_FULL,
                                 HALI_OS_ANY_CLEAR,
                                 &flags,
                                 HALI_OS_NO_WAIT ) == HALI_OS_SUCCESS )
        {
            haliOsEventFlagsSet( sInBandClientInfo.BufWaitEvent,
                                 INBAND_UART_CMD_EVENT_CMD_TERM,
                                 HALI_OS_ANY );
        }

        /*
         * Getting mutex in order to copy data
         * into command buffer.
         */
        if( haliOsMutexGet( sInBandClientInfo.CmdBufMutex,
                            HALI_OS_WAIT_FOREVER ) == HALI_OS_SUCCESS )
        {
            /* Storing active initiator. */
            sInBandClientInfo.ActiveInitiator.Field.High = 0;
            sInBandClientInfo.ActiveInitiator.Field.Low =
                scsiGetCmdHlrGlobalVarPtrMacro()->InBandCliInitiatorId;

            /* Clear old input string. */
            memset( &(sInBandSessionInfo.inputString), 0, sizeof(U8)*CLI_MAX_CMD_LINE_LENGTH );

            /* Copy data into input string. */
            memcpy( &(sInBandSessionInfo.inputString), ptrData, dataSize );

            /*
             * Saving sequence id to return during
             * read buffer transaction.
             */
            sInBandClientInfo.SequenceId = ptrHeader->SequenceID;

            haliOsMutexPut(sInBandClientInfo.CmdBufMutex);

            /* Informing cli thread of new command to be processed. */
            if( haliOsEventFlagsSet( sInBandClientInfo.BufWaitEvent,
                                     INBAND_UART_CMD_EVENT_NEW_CMD,
                                     HALI_OS_ANY ) == HALI_OS_SUCCESS )
            {
                status = RW_BUFFER_STS_SUCCESS;
            }
            else
            {
                status = RW_BUFFER_STS_WRITE_FAILURE;
            }
        }
        else
        {
            status = RW_BUFFER_STS_WRITE_FAILURE;
        }
    }
    else
    {
        status = RW_BUFFER_STS_WRITE_FAILURE;
    }

    return(status);
}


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
HALI_OS_STATUS inBandUartReadCommandBuffer( PU8 PtrDstData )
{
    HALI_OS_STATUS  osStatus;
    U32             flags;

    /* Wait for user input to be copied into command buffer. */
    osStatus = haliOsEventFlagsGet( sInBandClientInfo.BufWaitEvent,
                                    INBAND_UART_CMD_EVENT_NEW_CMD,
                                    HALI_OS_ANY_CLEAR,
                                    &flags,
                                    HALI_OS_WAIT_FOREVER );

    if( osStatus == HALI_OS_SUCCESS )
    {
        /* Initializing client information for new command. */
        inBandUartResponseBufferClear();
        sInBandClientInfo.TransferSize = 0;
        sInBandClientInfo.TerminateCmd = FALSE;
        sInBandClientInfo.DataSendSuccess = FALSE;
        sInBandClientInfo.TransferComp = FALSE;
        sInBandClientInfo.CmdRespOffset = 0;
        sInBandClientInfo.NumDroppedChars = 0;

        /* Clear buffer wait event flags */
        haliOsEventFlagsSet( sInBandClientInfo.BufWaitEvent,
                             0,
                             HALI_OS_ALL );

        /* Acquire mutex to command buffer. */
        if( haliOsMutexGet( sInBandClientInfo.CmdBufMutex, HALI_OS_WAIT_FOREVER ) !=
            HALI_OS_SUCCESS )
        {
            /* Os error occured.  Fault on debug build. */
            haliAssert( HALI_OS_API_SUCCESS(osStatus), FAULT_INBAND_UART_EVENT_GET_ERROR );
        }

        /* Copy data into input string.  The command buffer was initialized to
           NUL characters in inBandUartWriteCommandBuffer() before data was
           written into it, so just copy the whole buffer. */
        memcpy( PtrDstData, &(sInBandSessionInfo.inputString),
                sizeof(U8)*CLI_MAX_CMD_LINE_LENGTH );

        /* Release mutex. */
        haliOsMutexPut( sInBandClientInfo.CmdBufMutex );

    }
    else
    {
        /* Os error occured.  Fault on debug build. */
        haliAssert( HALI_OS_API_SUCCESS(osStatus), FAULT_INBAND_UART_EVENT_GET_ERROR );
    }
    return osStatus;
}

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
RW_BUFFER_STATUS inBandUartReadValidate( U32 Offset, U32 Size )
{
    RW_BUFFER_STATUS status;

    /*
     * Validate the read buffer request fields.
     */
    if( (Offset == sInBandClientInfo.CmdRespOffset) &&
        (Size >= RW_BUFFER_INBAND_MIN_READ_LEN) )
    {
        status = RW_BUFFER_STS_SUCCESS;
    }
    else
    {
        status = RW_BUFFER_STS_READ_FAILURE;
    }
    return( status );
}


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
BOOL inBandUartValidateAddress( U32 CliAddress )
{
    BOOL status = FALSE;

    if( sInBandClientInfo.ActiveInitiator.Field.Low == CliAddress )
    {
        status = TRUE;
    }

    return(status);
}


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
void inBandUartReadResponseBuffer( U32 Size, PU8 PtrDstData )
{
    U32 index;
    U16 dataSize;
    PU8 ptrData;
    PTR_RW_BUFFER_INBAND_READ_DATA_HEADER  ptrHeader;

    /* Set pointers to the header and the data, and calculate data size */
    ptrData = PtrDstData + sizeof(RW_BUFFER_INBAND_READ_DATA_HEADER);
    dataSize = (U16)Size - sizeof(RW_BUFFER_INBAND_READ_DATA_HEADER);
    ptrHeader = (PTR_RW_BUFFER_INBAND_READ_DATA_HEADER)PtrDstData;

    /* Initialize header. */
    memset( ptrHeader, 0, sizeof(RW_BUFFER_INBAND_READ_DATA_HEADER));

    /* Set values in read buffer header. */
    ptrHeader->ResponseType = RW_BUFFER_INBAND_CLI_RESP_TYPE;
    ptrHeader->SequenceID = sInBandClientInfo.SequenceId;
    ptrHeader->DataSize = dataSize;

    for( index = 0; index < dataSize; index++ )
    {
        ptrData[index] = inBandUartResponseBufferReadByte();
    }

    /* If the command has finished transfering into the buffer and the buffer
       is empty, set transfer complete in the header. */
    if( sInBandClientInfo.TransferComp == TRUE )
    {
        if( circularBufferEmptyMacro( sInBandClientInfo.CliRespBuffer ) )
        {
            ptrHeader->DataTransComplete = TRUE;
        }
    }

    /* If a command was terminated inform the host so they know that they
     * did not likely get all the data that was available
     */
    if( sInBandClientInfo.TerminateCmd == TRUE )
    {
        ptrHeader->DataTransTimeout = TRUE;
    }

    /* Setting transfer size for cliInBandReadEnd() to use. */
    sInBandClientInfo.TransferSize = Size;
}


/**
 * @Name:           inBandUartSetSendSuccess()
 *
 * @Description:    This function sets the data send success variable in the
 *                  client connection information to the specified value.
 *
 * @param           SendResult - Whether or not the attempt was successful.
 *                  TRUE means that it was successful.
 *
 * @return          void
 *
 *****************************************************************************/
void inBandUartSetSendSuccess( BOOL SendResult )
{
    /* Set data send success. */
    sInBandClientInfo.DataSendSuccess = SendResult;
}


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
void inBandUartSetTransferComplete( BOOL TransStatus )
{
    /* Set data transfer complete. */
    sInBandClientInfo.TransferComp = TransStatus;
}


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
void inBandUartReadResponseBufferEnd( void )
{
    U32 flags;

    /* Only update index if the data was sent successfully. */
    if( sInBandClientInfo.DataSendSuccess == TRUE )
    {
        /* Update offset. */
        sInBandClientInfo.CmdRespOffset += sInBandClientInfo.TransferSize;

        /*
         * If data bytes were read and the cli thread is waiting on buffer
         * space, clear buffer full message and notify the cli thread that
         * buffer space is available.
         */
        if( ( sInBandClientInfo.TransferSize > sizeof(RW_BUFFER_INBAND_READ_DATA_HEADER) ) &&
            ( haliOsEventFlagsGet( sInBandClientInfo.BufWaitEvent,
                                   INBAND_UART_RESP_EVENT_BUF_FULL,
                                   HALI_OS_ANY_CLEAR,
                                   &flags,
                                   HALI_OS_NO_WAIT ) == HALI_OS_SUCCESS ) )
        {
            /* Set buffer available event. */
            haliOsEventFlagsSet( sInBandClientInfo.BufWaitEvent,
                                 INBAND_UART_RESP_EVENT_BUF_AVAIL,
                                 HALI_OS_ANY );
        }
    }

    /* Clear data send success for next transfer. */
    sInBandClientInfo.DataSendSuccess = FALSE;
}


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
HALI_OS_STATUS inBandUartInitSession( void )
{
    BOOL initStatus = FALSE;
    PTR_FILE_RECORD ptrFileRecord = NULL;
    HALI_OS_STATUS osStatus = HALI_OS_NO_MEMORY;

    do
    {
        /*
         * Check to make ensure there is only one open
         * in-band cli session.
         */
        if( sInBandOpenSessions >= INBAND_UART_MAX_SESSIONS )
        {
            /*
             * osStatus already set to HALI_OS_NO_MEMORY.
             * break and return error.
             */
            break;
        }

        /* Initialize client info. */
        memset(&sInBandClientInfo,
               0,
               sizeof(INBAND_CLIENT_CONN_INFO));

        /* Allocate mutex object. */
        sInBandClientInfo.CmdBufMutex = haliOSAllocateObject( HALI_MEMORY_ID_IMEM,
                                                           HALI_OS_MUTEX );

        /* Checking for allocation failure. */
        if( HALI_OS_OBJ_ALLOC_FAILURE(sInBandClientInfo.CmdBufMutex) )
        {
            osStatus = HALI_OS_MUTEX_ERROR;
            break;
        }

        /* Create mutex inside client information. */
        osStatus = haliOsMutexCreate( sInBandClientInfo.CmdBufMutex,
                                      "In-band CLI Command Buf Mutex",
                                      HALI_OS_PRIORITY_INHERITANCE_ENABLED );

        /* If there is a failure return the os status. */
        if( osStatus != HALI_OS_SUCCESS )
        {
            /* Release mutex object */
            haliOsReleaseObject(sInBandClientInfo.CmdBufMutex);

            break;
        }

        sInBandClientInfo.BufWaitEvent = haliOSAllocateObject(HALI_MEMORY_ID_IMEM,
                                                           HALI_OS_EVENT_GROUP);

        /* Checking for allocation failure. */
        if( HALI_OS_OBJ_ALLOC_FAILURE(sInBandClientInfo.BufWaitEvent) )
        {
            /* Clean up before breaking. */

            /* Delete mutex */
            haliOsMutexDelete(sInBandClientInfo.CmdBufMutex);

            /* Release mutex object */
            haliOsReleaseObject(sInBandClientInfo.CmdBufMutex);

            osStatus = HALI_OS_GROUP_ERROR;
            break;
        }

        osStatus = haliOsCreateEventGroup( sInBandClientInfo.BufWaitEvent,
                                           "In-band CLI Event" );

        /* If there is a failure return the os status. */
        if( osStatus != HALI_OS_SUCCESS )
        {
            /* Clean up before breaking. */

            /* free the event group handle. */
            haliOsReleaseObject(sInBandClientInfo.BufWaitEvent);

            /* Delete mutex */
            haliOsMutexDelete(sInBandClientInfo.CmdBufMutex);

            /* Release mutex object */
            haliOsReleaseObject(sInBandClientInfo.CmdBufMutex);

            break;
        }

        if( fileAddRecord(&sInBandSessionInfo.OutFileHandle,
                          STDIO_SAS_CLI_IO_HANDLE) == FILE_STATUS_SUCCESS )
        {
            ptrFileRecord =
                fileGetRecord(&(sInBandSessionInfo.OutFileHandle));
        }

        if( ptrFileRecord != NULL )
        {
            /*
             * Set the socket id in session info file handle as required by
             * client thread function.
             */
            ptrFileRecord->ConnectionIndex = 0;

            /* Create a in-band CLI session. */
            initStatus = cliCreateSessionEx(&sInBandSessionInfo,
                                            "InBand CLI",
                                            cliInBandCommandPrompt,
                                            NULL,
                                            NULL);

            if( initStatus == TRUE )
            {
                /* If session created successfully return success. */
                sInBandOpenSessions++;
                osStatus = HALI_OS_SUCCESS;
            }
            else
            {
                /* Clear file record */
                fileClearRecord(&(sInBandSessionInfo.OutFileHandle));

                /* Delete event flag */
                haliOsDeleteEventGroup(sInBandClientInfo.BufWaitEvent);

                /* free the event group handle. */
                haliOsReleaseObject(sInBandClientInfo.BufWaitEvent);

                /* Delete mutex */
                haliOsMutexDelete(sInBandClientInfo.CmdBufMutex);

                /* Release mutex object */
                haliOsReleaseObject(sInBandClientInfo.CmdBufMutex);

                osStatus = HALI_OS_NO_MEMORY;
            }
        }
        else
        {
            /* Failure to add file record. */

            /* Delete event flag */
            haliOsDeleteEventGroup(sInBandClientInfo.BufWaitEvent);

            /* free the event group handle. */
            haliOsReleaseObject(sInBandClientInfo.BufWaitEvent);

            /* Delete mutex */
            haliOsMutexDelete(sInBandClientInfo.CmdBufMutex);

            /* Release mutex object */
            haliOsReleaseObject(sInBandClientInfo.CmdBufMutex);
        }

        /* calculate timeout value in ticks */
        sInBandClientInfo.BufferFullTimeout =
            (INBAND_UART_BUFFER_FULL_TIMEOUT * 1000 * 1000) / haliOsGetMicrosecPerTick();
    }while(0);

    return ( osStatus );
}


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
void inBandUartResponseBufferClear( )
{
    sInBandClientInfo.CliRespBuffer.read = 0;
    sInBandClientInfo.CliRespBuffer.write = 0;
    sInBandClientInfo.CliRespBuffer.wrap_parity = 0;
    memset( sInBandClientInfo.CliRespBuffer.buffer, 0, sizeof(U8)*INBAND_UART_RX_DATA_SIZE );
}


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
BOOL inBandUartResponseBufferWriteByte( PU8 PtrByteToWrite )
{
    BOOL status = TRUE;
    HALI_OS_STATUS osStatus;
    U32 flags = 0;

    /* Check whether the command has been terminated and we are just
     * consuming the output and dropping it on the floor
     */
    if( sInBandClientInfo.TerminateCmd == TRUE )
    {
        status = FALSE;
    }
    else if( circularBufferFullMacro( sInBandClientInfo.CliRespBuffer ) )
    {
        /* Set buffer full event */
        osStatus = haliOsEventFlagsSet( sInBandClientInfo.BufWaitEvent,
                                INBAND_UART_RESP_EVENT_BUF_FULL,
                                HALI_OS_ANY );
        if( osStatus == HALI_OS_SUCCESS )
        {
            /* Wait on buffer available or command terminated event */
            osStatus = haliOsEventFlagsGet( sInBandClientInfo.BufWaitEvent,
                                            INBAND_UART_SEND_BUFFER_WAIT_EVENTS,
                                            HALI_OS_ANY_CLEAR,
                                            &flags,
                                            sInBandClientInfo.BufferFullTimeout );

            if( (osStatus == HALI_OS_SUCCESS) &&
                (flags & INBAND_UART_RESP_EVENT_BUF_AVAIL ) )
            {
                status = TRUE;
            }
            else if( (osStatus == HALI_OS_SUCCESS) &&
                     (flags & INBAND_UART_CMD_EVENT_CMD_TERM) )
            {
                /* Command terminated during buffer full. */
                status = FALSE;
            }
            else if( osStatus == HALI_OS_NO_EVENTS )
            {
                /** Timeout while buffer was full.  Terminate
                 *  the command so we don't hold any resources
                 *  potentially forever (such as a trace buffer lock)
                 */
                sInBandClientInfo.TerminateCmd = TRUE;
                status = FALSE;
            }
            else
            {
                /*
                 * haliOsEventFlagsGet returned a bad status or set
                 * an unexpected flag.  Fault on debug build.
                 */
                haliAssert(HALI_OS_API_SUCCESS(osStatus),
                           FAULT_INBAND_UART_EVENT_GET_ERROR);
                status = FALSE;
            }
        }
    }
    if( status )
    {
        sInBandClientInfo.CliRespBuffer.buffer[sInBandClientInfo.CliRespBuffer.write] = *PtrByteToWrite;
        sInBandClientInfo.CliRespBuffer.write++;
        enforceCircularBufferMacro( sInBandClientInfo.CliRespBuffer.write,
                                    INBAND_UART_RX_DATA_SIZE,
                                    sInBandClientInfo.CliRespBuffer.wrap_parity )
    }
    /* If we are not going to write a byte this time,
     * e.g. Dumping output from timed out command,
     * Relinquish CPU for other threads.
     */
    else
    {
        sInBandClientInfo.NumDroppedChars++;
        if( sInBandClientInfo.NumDroppedChars > INBAND_UART_DROP_CHAR_THRESHOLD )
        {
            sInBandClientInfo.NumDroppedChars = 0;
            haliOsThreadRelinquish();
        }
    }
    return status;
}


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
U8 inBandUartResponseBufferReadByte( void )
{
    U8 byteRead = 0x0;
    if( !circularBufferEmptyMacro( sInBandClientInfo.CliRespBuffer ) )
    {
        byteRead = sInBandClientInfo.CliRespBuffer.buffer[sInBandClientInfo.CliRespBuffer.read++];
        enforceCircularBufferMacro( sInBandClientInfo.CliRespBuffer.read,
                                    INBAND_UART_RX_DATA_SIZE,
                                    sInBandClientInfo.CliRespBuffer.wrap_parity )
    }
    return byteRead;
}
