/***************************************************************************
 *                                                                         *
 *  (c) 2011-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  ldrRetarget.c
 *          Title:  ARM Retarget implementations using polled UART mode.
 *     Programmer:  D. Golden
 *  Creation Date:  January 31, 2011
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------  -------------------------------------------------------
 *  11/14/22    JA      DCSG01335158: Added retargets for malloc, calloc, free,
 *                                    memset, memcpy, memcmp
 *  08/06/14    SVN     SCGCQ00738752: Copyright header updated.
 *  08/16/12    AVT     SCGCQ00313855: Enabled printf support in GHS.
 *  02/09/12    AVT     Fixing compilation issue on GHS for ferror.
 *  04/26/11    DJG     Moved LowLevel functions to halUartLoLev.c
 *  01/31/11    DJG     Initial Version.
 *
 * Description
 * ------------
 *  This file contains re-implementations of functions whose
 *  C library implementations rely on semihosting.
 *  This includes I/O and clocking functionality.
 *
 *  Defining USE_SERIAL_PORT targets the I/O
 *  to the Integrator AP serial port A.  Otherwise, I/O is targeted
 *  to the debugger console.
 *
 *  Defining USE_TARGET_CLOCK targets the clocking mechanism to the
 *  Integrator core module reference clock.  Otherwise, clocking is
 *  timed off the host system clock.
 *
 *  In an image built to run on a standalone target USE_SERIAL_PORT
 *  USE_HOST_CLOCK must be defined.
 *
 *-------------------------------------------------------------------------
 */

#include "ldrIncludes.h"

#define USE_SERIAL_PORT
#define USE_TARGET_CLOCK
#pragma import(__use_no_semihosting)


/*
 * Retargeted I/O
 * ==============
 * The following C library functions make use of semihosting
 * to read or write characters to the debugger console: fputc(),
 * fgetc(), and _ttywrch(). They must be retargeted to write to
 * the Integrator AP UART.  __backspace() must also be retargeted
 * with this layer to enable scanf().  See the Compiler and
 * Libraries Guide.
 */

/*
 * These must be defined to avoid linking in stdio.o from the
 * C Library
 */
struct __FILE
{
    int Handle;   /* Add whatever you need here */
};

FILE __stdout;
FILE __stdin;


/*
 * __backspace must return the last char read to the stream
 * fgetc() needs to keep a record of whether __backspace was
 * called directly before it
 */
static int sLastCharRead;
static int sBackspaceCalled;


/**
 *
 * @Name:  fputc()
 *
 * @Description: This function transmits the data byte. This
 *               function is the lowest level function called by
 *               the C library stdio functions. By implementing
 *               this function, the control is passed onto this
 *               function, which in tern decides how to physically
 *               implement STDIO functionality.
 *
 * @param Ch        - Address of the character to be transmitted.
 * @param PtrStream - Pointer to the file descriptor.
 *
 * @note: This function, due to its polling nature, consumes 100% CPU.
 *
 ******************************************************************************/
int fputc( int Ch, FILE *PtrStream )
{

    haliUartLowLevelPutChar( Ch );

    if( Ch == '\n' )    /* Send <CR> with <LF> */
    {
        haliUartLowLevelPutChar( '\r' );
    }

    return Ch;
}


/**
 *
 * @Name:  fgetc()
 *
 * @Description: This function receives a single data byte. This function is the
 *               lowest level function called by the C library stdio functions.
 *
 * @param PtrStream - Pointer to the file handle
 *
 * @return Character that was just received
 *
 * @note This function has multiple returns
 *
 ******************************************************************************/
int fgetc( FILE *PtrStream )
{
    unsigned char tempCh;

    /* If we just backspaced, then return the backspaced character
     * otherwise output the next character in the stream
     */
    if (sBackspaceCalled == TRUE)
    {
      sBackspaceCalled = FALSE;
      return sLastCharRead;
    }

    /* Read data byte */
    tempCh = haliUartLowLevelGetChar();

    /* Backspace must return this value */
    sLastCharRead = (int)tempCh;

    return tempCh;
}


/**
 *
 * @Name:  _ttywrch()
 *
 * @Description: Minimal retarget implementation of _ttywrch function.
 *
 * @param Ch - Input character.
 *
 *****************************************************************************/
void _ttywrch( int Ch )
{
    haliUartLowLevelPutChar( Ch );
}


/**
 *
 * @Name:  __backspace()
 *
 * @Description: Minimal retarget implementation of __backspace function
 *
 * @param PtrStream - File Handle pointer
 *
 * @retval Returns 0
 *
 * @note The effect of __backspace() should be to return the last character
 *       read from the stream, such that a subsequent fgetc() will
 *       return the same character again.
 *
 *****************************************************************************/
int __backspace( FILE *PtrStream )
{
    sBackspaceCalled = TRUE;

    return 0;
}

/*
** Exception Signaling and Handling
** ================================
** The C library implementations of ferror() uses semihosting directly
** and must therefore be retargeted.  This is a minimal reimplementation.
** _sys_exit() is called after the user's main() function has exited.  The C library
** implementation uses semihosting to report to the debugger that the application has
** finished executing.
*/


/**
 *
 * @Name:  ferror()
 *
 * @Description: Minimal retarget implementation of ferror
 *
 * @param PtrStream - File Handle pointer.
 *
 * @retval Returns EOF
 *
 * @note The C library implementations of ferror() uses semihosting directly
 *       and must therefore be retargeted.
 *
 *****************************************************************************/
int ferror( FILE *PtrStream )
{
    return EOF;
}


/**
 *
 * @Name:  _sys_exit()
 *
 * @Description: Minimal retarget implementation of _sys_exit
 *
 * @param ReturnCode - Return code
 *
 * @note This function is called after the user's main() function has
 *       exited. The C library implementation uses semihosting to report
 *       to the debugger that the application has finished executing,
 *       thus this also needs to be retargated.
 *
 *****************************************************************************/
void _sys_exit( int ReturnCode )
{
    while(1);
}


/**
 *
 * @Name:   malloc()
 *
 * @Description: Allocates space for an object whose size is specified by
 *               'Size' and whose value is indeterminate.
 *
 * @param Size - Size of Memory Block to be allocated
 *
 * @return - Returns void pointer if memory allocation is successful, else
 *           returns Null if insufficient memory.
 *
 *****************************************************************************/
void *malloc( size_t Size )
{
    return memAlloc( "LDR", Size );
}


/**
 *
 * @Name:   calloc()
 *
 * @Description: Allocates space for an array of NbrMemBlock objects,
 *               each of whose size is 'Size'. The space is initialised
 *               to all bits zero.
 *
 * @param NbrMemBlock - Number of Memory Blocks to be allocated
 * @param Size        - Size of Each Memory Block
 *
 * @return - Returns void pointer if memory allocation is successful, else
 *           returns Null if insufficient memory.
 *
 *****************************************************************************/
void *calloc( size_t NbrMemBlock, size_t Size )
{
    return memCalloc( "LDR", NbrMemBlock, Size );
}


/**
 *
 * @Name:   free()
 *
 * @Description: Causes the space pointed to by Ptr to be deallocated (i.e.,
 *               made available for further allocation). If Ptr is a null
 *               pointer, no action occurs. Otherwise, if Ptr does not match
 *               a pointer earlier returned by calloc, malloc or realloc or
 *               if the space has been deallocated by a call to free or
 *               realloc, the behaviour is undefined.
 *
 * @param PtrMem - Pointer to the memory space to be deallocated
 *
 *****************************************************************************/
void free( void *PtrMem )
{
    memFree( "LDR", PtrMem );
}


/**
 *
 * @Name:   memSet()
 *
 * @Description: Writes a pattern of 'Value' upto the 'Size' number of bytes
 *               in the memory location pointed by 'PtrBuf'.
 *
 * @param PtrBuf - Pointer to a buffer
 * @param Value  - Value to be set
 * @param Size   - Number of bytes to be set to the value
 *
 * @return Pointer to the memory area PtrBuf
 *
 *****************************************************************************/
void *memset( void *PtrBuf, int Value, size_t Size )
{
    return memSetVal( PtrBuf, Value, Size );
}


/**
 *
 * @Name: memcpy()
 *
 * @Description: Memory  copy from source address to destination address. If the
 *               destination and source address are 4 byte aligned, and the size
 *               of  the  buffer is a multiple of 4, then a faster DWord copy is
 *               used. Otherwise a byte copy is done.
 *
 *
 * @param PtrDest - Destination address of memory copy
 * @param PtrSrc  - Source address of memory to copy
 * @param Size    - Size in bytes to copy
 *
 * @return Pointer to the buffer
 *
 ******************************************************************************/
void *memcpy( void *PtrDest, const void *PtrSrc, size_t Size )
{
    return memCopy( PtrDest, PtrSrc, Size);
}


/**
 *
 * @Name: memcmp()
 *
 * @Description: Compares first 'NumBytes' bytes of memory area 'PtrStr1'
 *               and 'PtrStr2'.  If the PtrStr1 and PtrStr2 are 4 byte
 *               aligned and the NumBytes is a multiple of 4, then
 *               comparison happens DWord by Dword else byte by byte.
 *
 * @param PtrStr1  - Pointer to a block of memory
 * @param PtrStr2  - Pointer to a block of memory
 * @param NumBytes - Number of bytes to be compared
 *
 * @return int - 0 if PtrStr1 is equal to PtrStr2 else 1.
 *
 ******************************************************************************/
int memcmp( const void *PtrStr1, const void *PtrStr2, size_t NumBytes )
{
    return memCompare( PtrStr1, PtrStr2, NumBytes );
}

