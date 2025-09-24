/***************************************************************************
 *
 * Copyright (C) ARM Limited, 2002. All rights reserved.
 *
 ***************************************************************************
 *                                                                         *
 *  (c) 2010-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  Retarget.c
 *          Title:  ARM Retarget implementations.
 *     Programmer:  Nilesh Govande
 *  Creation Date:  Sep 29, 2010
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------  -------------------------------------------------------
 *  02/15/23  GH       DCSG01373140: Remove code for Ethernet support
 *  05/22/19  PS       PEXSW-1167:Port Changes from CQ ID SCGCQ01731293760
 *                     - Telnet sessions when closed by the client may
 *                     not always release all resources
 *  04/23/19  HS       PEXSW-1026: Allow TCP/IP CLI commands if Ethernet is
 *                     enabled in SBR.
 *  03/09/18  KAM      SCGCQ01624794: Re-add TCP/IP related code from Cub
 *  12/16/16  BH       SCGCQ01218680: Moved functions from halMemory.c here so
 *                     they can be redefined, as needed for secure boot support
 *  04/19/16  BP       SCGCQ01051249: Cleaned up Doxygen tags.
 *  02/24/15  KAM      Initial version for Tiger based on Cub
 *
 * Description
 * ------------
 * This file contains re-implementations of functions whose
 * C library implementations rely on semihosting.
 * This includes I/O and clocking functionality.
 *
 *
 * Retargeted I/O
 * ==============
 * The C library functions fgetc(), fputc(),__backspace() and _ttywrch() make
 * use of semihosting to read or write characters to the debugger console and thus
 * they must be retargeted to write to the UART.
 *
 * Retarget implementation of fflush() is done to implement
 * CLI IO buffering flush functionality.
 *
 * We also need to retarget do_fflush() along with fflush()
 * to refrain the linker from linking fflush.o module library.
 *
 * Exception Signaling and Handling
 * ================================
 * The C library implementations of ferror() uses semihosting directly
 * and must therefore be retargeted.
 *
 * _sys_exit() is called after the user's main() function has exited.
 * The C library implementation uses semihosting to report to the
 * debugger that the application has finished executing,
 * thus this also needs to be retargated.
 *--------------------------------------------------------------------------
 */

/* The define _POSIX_SOURCE, when used with the stdio.h from GHS, will prevent
 * putc_unlocked from being defined in stdio.h.  This allows the function to
 * be redefined in retarget.c.
 */
#if __ghs__
#define _POSIX_SOURCE
#endif
#include "haliApi.h"
#if __ghs__
#undef _POSIX_SOURCE
#endif
#include "fileStructure.h"
#include "cliCore.h"
#include "inBandUart.h"

/*
 * Defining USE_SERIAL_PORT targets the I/O
 * to the Integrator AP serial port A.  Otherwise, I/O is targeted
 * to the debugger console.
 *
 * Defining USE_TARGET_CLOCK targets the clocking mechanism to the
 * Integrator core module reference clock.  Otherwise, clocking is
 * timed off the host system clock.
 *
 * In an image built to run on a standalone target USE_SERIAL_PORT
 * USE_HOST_CLOCK must be defined
 */

#define USE_SERIAL_PORT
#define USE_TARGET_CLOCK

#if __ARMCC_VERSION
#pragma import(__use_no_semihosting)
#endif
#define MAX_NUM_UNSUCCESSFUL_SENDS 1024

/* Static variables since used only in this same file. */
static S32 sLastCharRead;
static U8 sBackspaceCalled;

/* Initialize stdout and stdin to the UART interface. */
#if __ARMCC_VERSION
FILE __stdout = {
                    STDIO_UART_IO_HANDLE, /* I/O channel number*/
                    0, /* Reserved */
                    1, /* Readable */
                    1, /* Writable*/
                    1  /* Read/writable */
                };
FILE __stdin = {
                    STDIO_UART_IO_HANDLE, /* I/O channel number*/
                    0, /* Reserved */
                    1, /* Readable */
                    1, /* Writable*/
                    1  /* Read/writable */
               };
#elif __ghs__
FILE __stdout = {
                    0,/* next character to be read from buffer or
                      next position to put a character in buffer */
                    0,/* start of buffer */
                    0,/* number of characters left in buffer */
                    STDIO_UART_IO_HANDLE,/* OS I/O channel number */
                    0,/* any I/O done on this file since fopen? */
                    0,/* should do seeks to eof before writing */
                    0,/* used by ungetc on unbuffered files */
                    0,/* _IONBF,_IOFBF,_IOLBF,_IOPBF */
                    0,/* have read end of file */
                    0,/* have detected io error in file */
                    0,/* buffer for this file created by stdio */
                    0,/* file may be read at this time */
                    0,/* file may be written at this time */
                    0,/* file opened for both reading and writing */
#if __CHAR_BIT > 8
                    0,/* file opened in binary mode */
                    0 /* file opened in text mode */
#endif
                };
FILE __stdin = {
                    0,/* next character to be read from buffer or
                      next position to put a character in buffer */
                    0,/* start of buffer */
                    0,/* number of characters left in buffer */
                    STDIO_UART_IO_HANDLE,/* OS I/O channel number */
                    0,/* any I/O done on this file since fopen? */
                    0,/* should do seeks to eof before writing */
                    0,/* used by ungetc on unbuffered files */
                    0,/* _IONBF,_IOFBF,_IOLBF,_IOPBF */
                    0,/* have read end of file */
                    0,/* have detected io error in file */
                    0,/* buffer for this file created by stdio */
                    0,/* file may be read at this time */
                    0,/* file may be written at this time */
                    0,/* file opened for both reading and writing */
#if __CHAR_BIT > 8
                    0,/* file opened in binary mode */
                    0/* file opened in text mode */
#endif
                };
#endif


#if __ghs__
/**
 *
 * @Name:   fputs()
 *
 * @Description: This function transmits a string. This function is called by
 *             the GHS C library stdio functions. Specifically, it is called by
 *             printf() for strings that do not contain formatting.
 *
 * @param String - Character string to be transmitted.
 * @param PtrStream - pointer to the file handle.
 *
 * @retval The number of characters that were transmitted.
 *
 * @note This function uses fputc().
 *
 ******************************************************************************/
int fputs(const char *String, FILE * PtrStream)
{
    int numBytesTransmitted = 0;

    while( String[numBytesTransmitted] != '\0' )
    {
        fputc(String[numBytesTransmitted], PtrStream);
        numBytesTransmitted++;
    }

    return numBytesTransmitted;
}


/**
 *
 * @Name:   putc_unlocked()
 *
 * @Description: This function transmits a single character. This function is
 *             called by the GHS C library stdio functions. Specifically, it is
 *             called by fprintf().
 *
 * @param Ch - Character to be transmitted.
 * @param PtrStream - pointer to the file handle.
 *
 * @retval Character that was just transmitted.
 *
 * @note This function uses fputc().
 *
 ******************************************************************************/
int putc_unlocked( int Ch, FILE * PtrStream )
{
    return fputc(Ch, PtrStream);
}
#endif


/**
 *
 * @Name:   fputc()
 *
 * @Description: This function transmits a single data byte. This function is
 *             the lowest level function called by the C library stdio
 *             functions. By implementing this function, the control is passed
 *             onto this function, which in turn decides how to physically
 *             implement STDIO functionality. This function transmits data
 *             to the UART
 *             The API performs IO buffering if the IO buffer associated
 *             with a given file pointer is allocated.
 *
 * @param Ch - Character to be transmitted.
 * @param PtrStream - pointer to the file handle.
 *
 * @retval character that was just transmitted or EOF on error
 *
 * @note Function has multiple return statements.
 *
 ******************************************************************************/
S32 fputc( S32 Ch, FILE * PtrStream )
{
    U8 tempch = Ch;
    U32 numBytesTransmitted;
    PTR_FILE_RECORD ptrFileRecord;
    ptrFileRecord = fileGetRecord(PtrStream);

    if( ptrFileRecord != NULL )
    {
        /* If the buffer is available, append the input to buffer.*/
        if( NULL != ptrFileRecord->PtrBuffer )
        {
            ptrFileRecord->PtrBuffer[ptrFileRecord->AppendIdx] = Ch;
            (ptrFileRecord->AppendIdx)++;

            /* Flush off if the buffer is full.*/
            if(ptrFileRecord->AppendIdx >= ptrFileRecord->Size)
            {
                fflush( PtrStream );
            }
        }
        /* This request was from the CLI's UART interface. */
        else if( ptrFileRecord->Header.InterfaceHandle == STDIO_UART_IO_HANDLE )
        {
            haliUartTx(&tempch, 1, &numBytesTransmitted, 0xFFFFFFFF);
        }
        /* This request was from the fault monitor's CLI interface. */
        else if( ptrFileRecord->Header.InterfaceHandle == STDIO_FW_FAULT_IO_HANDLE)
        {
              haliUartLowLevelPutChar( Ch );
        }
        else if( STDIO_SAS_CLI_IO_HANDLE == ptrFileRecord->Header.InterfaceHandle )
        {
            /* If function fails to write to buffer return failure. */
            if( inBandUartResponseBufferWriteByte( &tempch ) == FALSE )
            {
                return EOF;
            }
        }
        else
        {
            return EOF;
        }
    }
    else
    {
        return EOF;
    }
        return Ch;
}

/**
 *
 * @Name:   fgetc()
 *
 * @Description: This function blocks until it receives a single data byte.
 *             This function is the lowest level function called by the C
 *             library stdio functions. By implementing this function, the
 *             control is passed onto this function, which in turn decides
 *             how to physically implement STDIO functionality. This
 *             function receives data from either the UART, telnet, or SSH
 *             socket.  Before actually receiving the data, the API flushes
 *             the IO buffer associated with the file pointer passed.
 *
 * @param PtrStream    Pointer to the file handle
 *
 * @return S32     Character that was just received, or EOF on error.
 *
 * @note   This function has multiple return statements.

 *
 ******************************************************************************/
S32 fgetc( FILE * PtrStream )
{
    U8 tempch;
    U32 bytesReceived;
    S32 ch = EOF;
    PTR_FILE_RECORD ptrFileRecord;

    ptrFileRecord = fileGetRecord(PtrStream);

    /* Flush off the IO buffer associated with the file pointer.*/
    fflush( PtrStream );

    /* if we just backspaced, then return the backspaced character
     * otherwise output the next character in the stream
     */
    if( sBackspaceCalled == TRUE )
    {
        sBackspaceCalled = FALSE;
        return sLastCharRead;
    }
    if( ptrFileRecord != NULL )
    {
        /* This request was from the CLI's UART interface. */
        if( STDIO_UART_IO_HANDLE == ptrFileRecord->Header.InterfaceHandle )
        {
            /* No EOF handling is needed since EOF doesn't apply to the
             * Physical UART.
             */
            haliUartRx( &tempch, 1, &bytesReceived, TX_WAIT_FOREVER );
            ch = tempch;
        }
        /* This request was from the fault monitor's CLI interface. */
        else if( STDIO_FW_FAULT_IO_HANDLE == ptrFileRecord->Header.InterfaceHandle )
        {
            /* haliUartLowLevelGetChar() doesn't block, so implement blocking by polling
             * for a character to be received.
             *
             * EOF handling is different since we are polling the serial UART.
             * EOF is used to indicate that no character is available.  For the
             * real serial port, a "real" end-of-file condition isn't possible.
             */
             while (1)
             {
                /* Check hardware Rx FIFO for byte received*/
                ch = haliUartLowLevelGetChar();

                /*Byte received , exit loop */
                if (ch != EOF)
                {
                    break;
                }
                /* Delay 1 microsecond before the next check.  We are in the fault
                 * context and interrupts are likely disabled, so don't use thread
                 * sleep.
                 */
                haliDelayUSec(1);
            }
        }
        else if( STDIO_SAS_CLI_IO_HANDLE == ptrFileRecord->Header.InterfaceHandle )
        {
            /* fgetc is not supported for the in-band cli.  Return error. */
            ch = EOF;
        }
        else
        {
            /* Repeat the last character */
            ch = sLastCharRead;
        }
    }

    /* backspace must return this value */
    sLastCharRead = ch;
    return ch;
}


/**
 * @Name:   fflush()
 *
 * @Description: This function flushes the CLI IO buffer.
 *               Currently, IO buffering is implemented
 *               for telnet only and thus simply returns for UART.
 *
 * @param PtrStream - File Handle pointer.
 *
 * @retval 0 for success.
 * @retval EOF for error.
 *
 *****************************************************************************/
S32 fflush( FILE * PtrStream )
{
    S32 retVal = 0;
    PTR_FILE_RECORD ptrFileRecord;

    ptrFileRecord = fileGetRecord(PtrStream);
    /*
     * No need to flush the buffer if buffer does not exist or no charactor
     * is written to the buffer after last flush.
     */
    if( ptrFileRecord != NULL )
    {
        if( ( ptrFileRecord->PtrBuffer != NULL) &&
            ( ptrFileRecord->AppendIdx > 0 ) )
        {
            ptrFileRecord->AppendIdx = 0;
        }
    }
    else
    {
        /* Indicate an error. */
        retVal = EOF;
    }

    return retVal;
}

/**
 * @Name:   _do_fflush()
 *
 * @Description: Minimal retarget implementation of _do_fflush
 *
 * @param PtrStream File Handle pointer.
 *
 * @retval 0 for success.
 * @retval EOF for error.
 *
 * @note We need to retarget do_fflush() along with fflush()
 * to refrain the linker from linking fflush.o module library.
 * The function internally invokes fflush.
 *
 *****************************************************************************/
S32 _do_fflush( FILE * PtrStream )
{
    return( fflush( PtrStream ) );
}


/**
 * @Name:   _ttywrch()
 *
 * @Description: Minimal retarget implementation of _ttywrch function.
 *
 * @param Ch Input character.
 *
 *****************************************************************************/
void _ttywrch( int Ch )
{
    U8 tempch = Ch;
    U32 numBytesTransmitted;

    haliUartTx( &tempch, 1, &numBytesTransmitted, TX_WAIT_FOREVER );
}


/**
 * @Name:   __backspace()
 *
 * @Description: Minimal retarget implementation of __backspace function
 *
 * @param PtrStream File Handle pointer.
 *
 * @retval Returns 0.
 *
 * @note The effect of __backspace() should be to return the last character
 * read from the stream, such that a subsequent fgetc() will
 * return the same character again.
 *
 *****************************************************************************/
S32 __backspace( FILE * PtrStream )
{
    sBackspaceCalled = TRUE;
    return 0;
}

/* Excluded for GHS because it is already defined in stdio.h. */
#if __ARMCC_VERSION
/**
 * @Name:   ferror()
 *
 * @Description: Minimal retarget implementation of ferror
 *
 * @param PtrStream File Handle pointer.
 *
 * @retval Returns EOF.
 *
 * @note The C library implementations of ferror() uses semihosting directly
 * and must therefore be retargeted.
 *
 *****************************************************************************/
S32 ferror( FILE * PtrStream )
{
    return EOF;
}
#endif

/**
 * @Name:   _sys_exit()
 *
 * @Description: Minimal retarget implementation of _sys_exit
 *
 * @param ReturnCode Return code.
 *
 * @note This function is called after the user's main() function has
 * exited. The C library implementation uses semihosting to report to the
 * debugger that the application has finished executing,
 * thus this also needs to be retargated.
 *
 *****************************************************************************/
void _sys_exit( S32 ReturnCode )
{
    while(1);
}

/**
 * @Name:   malloc()
 *
 * @Description: Allocates space for an object whose size is specified by
 *               'Size' and whose value is indeterminate.
 *
 * @param - Size      Size of Memory Block to be allocated
 *
 * @return - Returns void pointer if memory allocation is succesful, else
 *           returns Null if insufficient memory.
 *
 *****************************************************************************/
void* malloc(size_t Size)
{
    return haliMallocRetarget( Size );
}


/**
 * @Name:   calloc()
 *
 * @Description:    Allocates space for an array of NbrMemBlock objects,
 *                  each of whose size is 'Size'. The space is initialised
 *                  to all bits zero.
 *
 * @param NbrMemBlock   Number of Memory Blocks to be allocated
 *
 * @param Size          Size of Each Memory Block
 *
 * @return void*        Either a null pointer or a pointer to the allocated space.
 *
 * @note    - this will allocate memory from the user allocated memory pools.
 *            and priority/preference will be taken into consideration as set
 *            by user.
 *****************************************************************************/
void *calloc(size_t NbrMemBlock, size_t Size)
{
    return haliCallocRetarget( NbrMemBlock, Size );
}


/**
 * @Name:   free()
 *
 * @Description:    Causes the space pointed to by Ptr to be deallocated (i.e.,
 *                  made available for further allocation). If Ptr is a null
 *                  pointer, no action occurs. Otherwise, if Ptr does not match
 *                  a pointer earlier returned by calloc, malloc or realloc or
 *                  if the space has been deallocated by a call to free or
 *                  realloc, the behaviour is undefined.
 *
 * @param Ptr       Ptr to the memory space to be deallocated
 *
 *****************************************************************************/
void free(void * Ptr)
{
    haliFree( Ptr );
}

