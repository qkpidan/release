/***************************************************************************
 *                                                                         *
 *  (c) 2009-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  armExceptions.c
 *          Title:  ARM exception handler
 *     Programmer:  Harold Johnson
 *  Creation Date:  March 2, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  04/05/24  KB    DCSG01652496: Move PEX registers access to
 *                                oemExceptionHandler specific to main firmware
 *                                as PEX registers are not mapped in MMU of FMC
 *                                loader and FW loader
 *  10/26/22  GH    DCSG01319783: Set ARM Exception type in armExceptionHandlers()
 *  05/18/22  RS    DCSG01196275: Identify abort exception in PEX registers
 *  03/18/22  RS    DCSG01160957: Capture CPU Extended registers
 *  07/15/19  PS    PEXSW-1222: Updated the ARM expected data abort handler
 *                  to support 32 bit thumb-2 instructions
 *  01/13/16  BH    SCGCQ01218680: set DataAbortOccurred in armExceptionHandlers
 *  04/19/16  BP    SCGCQ01051249: Cleaned up Doxygen tags.
 *  04/19/16  BP    Initial version for Dragon adapted from Cub.
 *
 *
 * Description
 * ------------
 *  This file is the exception handler for the ARM processor exceptions
 *
 *-------------------------------------------------------------------------
 */

#include "haliApi.h"

/* Compile in ARM mode */
#if __ARMCC_VERSION
#pragma ARM
#endif

#define CPSR_THUMB_MODE     0x20        /* thumb mode is indicated by bit 5 */
#define THUMB_INSTR_SIZE    2           /* thumb instructions are 16 bits, 2 bytes */
#define THUMB2_INSTR_SIZE   4           /* thumb-2 instructions are 32 bit, 4 bytes */
#define ARM_INSTR_SIZE      4           /* arm instructions are 32 bits, 4 bytes */

/*
 * Per the ARM architecture manual, you decode a thumb-2 instruction using the top 5 bits.
 * If it matches one of these patterns, then it is a 32 bit instruction, else it is 16 bits.
 * 0b11101
 * 0b11110
 * 0b11111
 */
#define THUMB2_ENC1         0xE800
#define THUMB2_ENC2         0xF000
#define THUMB2_ENC3         0xF800
#define THUMB2_ENC_MASK     0xF800  /* top 5 bits 15:11 */


/* Data shared between loader and firmware */
extern HALI_INIT_BOOT_INFO gFwBootInfo;

/**
 *
 * @Name:   armExceptionHandlers()
 *
 * @Description: This is the 'C' entry for any exception handler.
 *      This is called from assembly.
 *
 * @param Exception - Describes the exception that occurred
 * @param Regfile - The state of processor registers
 *
 *****************************************************************************/
void armExceptionHandlers(ARM_EXCEPTION_T Exception, REGFILE *Regfile)
{
    PU16 ptrInstr;
    U16 failingInstr;

    Regfile->pexdataabort = FALSE;

    /* Adjust the R14 register value so we have an accurate return address */
    if( Exception == ARM_ABORT_EXCEPTION )
    {
        /* Set flag for anyone that is interested if an abort occurred.
         * This is useful in conjuction with the DataAbortExpected flag.
         * It is the responsibility of whomever was interested to
         * acknowledge and clear it.
         */
        gFwBootInfo.DataAbortOccurred = 1;

        /* Adjust the PC to skip the failing instruction.
         * The processor will already be pointing 8 bytes past the
         * failing instruction, so depending on the processor mode
         * we need to move back either 6 bytes or 4 bytes to skip
         * one instruction.
         */
        if( Regfile->cpsr_prev & CPSR_THUMB_MODE )  /* check the thumb (T) bit 5 */
        {
            ptrInstr = (PU16) (Regfile->r14 - 8);   /* get a pointer to the failing instruction */
            failingInstr = *ptrInstr;
            if( ((failingInstr & THUMB2_ENC_MASK) == THUMB2_ENC1) ||
                ((failingInstr & THUMB2_ENC_MASK) == THUMB2_ENC2) ||
                ((failingInstr & THUMB2_ENC_MASK) == THUMB2_ENC3) )
            {
                Regfile->r14 -= (8 - THUMB2_INSTR_SIZE);
            }
            else
            {
                Regfile->r14 -= (8 - THUMB_INSTR_SIZE);
            }
        }
        else
        {
            Regfile->r14 -= (8 - ARM_INSTR_SIZE);
        }
    }

    /* Set exception type */
    Regfile->Exception = Exception;

    /*
     * Invoke the oemExceptionHander as long as this is not an
     * expected data abort exception.
     */
    if( !( gFwBootInfo.DataAbortExpected && (Exception == ARM_ABORT_EXCEPTION) ))
    {
        /* Call OEM specific exception handler.
         *
         * Note: The exception stacks are very small so it is important to pay
         *       attention to the amount of stack used by the handler.
         */
        oemExceptionHandler( Exception, Regfile );
    }

    return;
}

/**
 *
 * @Name:   armSetDataAbortIgnore()
 *
 * @Description: This function allows the flag to be set or cleared to
 *               ignore data abort exceptions.
 *
 * @param IgnoreFlag - The value to which the flag will be set.
 *
 *****************************************************************************/
void armSetDataAbortIgnore( U32 IgnoreFlag )
{
    gFwBootInfo.DataAbortExpected = IgnoreFlag;
}
