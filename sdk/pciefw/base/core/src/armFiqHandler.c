/***************************************************************************
 *                                                                         *
 *  (c) 2009-2020 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  armFiqHandler.c
 *          Title:  ARM Fiq 'special' handler
 *     Programmer:  Harold Johnson
 *  Creation Date:  March 4, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  02/16/18  JM        SCGCQ01576886: ECC no longer handled by FIQ so remove
 *                      call to haliEccIsr() in armFiqSpecialHandler().
 *  08/11/14  SVN       SCGCQ00738753: Copyright header updated.
 *  12/06/11  NW        Added #pragma ghs nothumb to define ARM code for GHS.
 *  10/10/11  KP        SCGCQ00181766: Uncommented FIQ handler code for Cobra.
 *  09/29/08  HLJ       Initial version.
 *
 *
 * Description
 * ------------
 *  This file contain the 'C' implementation of the FIQ 'special' handler.
 *
 *  The special handler is called before any RTOS processing is done and as
 *  such it is important that no RTOS functions are called.
 *
 *-----------------------------------------------------------------------------
 */

#include "haliApi.h"

/* Compile this module in ARM mode */
#if __ARMCC_VERSION
#pragma ARM
#endif


/* Set the section for armFiqSpecialHandler to .fiqSpecial */
void armFiqSpecialHandler(void) __attribute__((section(".fiqSpecial")));


/**
 * @Name:   armFiqSpecialHandler()
 *
 * @Description:  The function is called by the _fiq_handler code before any RTOS
 *      processing occur.  This is to allow fast handling as well as ease of placing
 *      the entire function call tree into external memory.  The RTOS FIQ handler
 *      should be placed in internal memory for performance but there is a need
 *      for the FIQ handler call tree to run from external memory to process
 *      an ECC double fault error.
 *
 * @note    No RTOS function may be called from the armFiqSpecialHandler.  FIQ
 *  handlers that need to make RTOS (ISR safe) calls should be placed in the
 *  armFiqStandardHandler().
 *
 * @note    The FIQ interrupt line gets deasserted when the source of the interrupt
 *  is cleared. There is no seperate clearing for FIQ inside the Vectored Interrupt
 *  Controller peripheral.
 *
 *****************************************************************************/
void armFiqSpecialHandler(void)
{
    /* This function is a placeholder for any special FIQ handling */
    /* Be careful as to what code is called since it may reside in external memory */
}


/**
 *
 * @Name:   armFiqStandardHandler()
 *
 * @Description: This is the 'C' entry for the standard FIQ interrupt handler.
 *      This function is called from _fiq_handler (assembly) after the
 *      armFiqSpecialHandler() is called and after the RTOS FIQ handler
 *      has been called which saves the state of the current thread.  A context
 *      switch may occur after the FIQ is handled.  RTOS ISR safe functions may
 *      be called.
 *
 * @note    The armFiqStandardHandler() may reside in RAM.
 *
 * @note    The FIQ interrupt line gets deasserted when the source of the interrupt
 *  is cleared. There is no seperate clearing for FIQ inside the Vectored Interrupt
 *  Controller peripheral.
 *
 *****************************************************************************/
void armFiqStandardHandler( void )
{
    /* Check for any pending interrupts.  It is possible that the pending
     * FIQ interrupts have been cleared prior to this function call inside the
     * armFiqSpecialHandler.
     *
     * Currently ECC interrupt is registered on the FIQ line and is handled inside
     * the armFiqSpecialHandler. So this function is a placeholder in case some
     * other handling gets added to the FIQ interrupt.
     */
}

