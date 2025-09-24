/***************************************************************************
 *                                                                         *
 *  (c) 2022 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  armCpu.h
 *          Title:  A15 V7 ARM registers
 *     Programmer:
 *  Creation Date:  Aug 20, 2020
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  12/05/22  PT    DCSG01314154: Added functions to send and wait for CPU events
 *  11/14/22  JA    DCSG01335158: Add functions to get the current running core
 *  07/20/22  KB    DCSG01267526: Add function to get 64-bit counter value from
 *                                ARM's physical count register(CNTPCT)
 *  08/13/21  LT    DCSG01003709: Add a couple of Inline function for MMU operation
 *  08/20/20  SR    DCSG00315994: Initial version
 *
 *
 * Description
 * -----------------------------------------------------------------------
 *  This file contains defines and strutures for basic V7 ARM registers
 *  contains functions to access ARM A15 CPU registers
 *  This file is newly added in Atlas 2 for A15 support and
 *  the content of this file is leveraged from Avenger controller
 *-------------------------------------------------------------------------
 */

#ifndef _ARM_CPU_V7_H
#define _ARM_CPU_V7_H

#include "basetype.h"


#define ARM_CTRL_ACTLR_EN_INV_BTB                  (0x00000001)    /**< 1: ICIALLU cleans Branch Target Buffer 0: (reset) disables BTB cleaning */
#define ARM_CTRL_ACTLR_SMP                         (0x00000040)
#define ARM_CTRL_ACTLR_NON_CACHE_STREAM_ENHANCE    (0x01000000)    /**< 1: Enables higher performance non-cacheable load forwarding 0: doesn't reset */

#define ARM_CPU_CORE_NUM_0                         (0)             /* CPU core 0 ID */
#define ARM_CPU_CORE_NUM_1                         (1)             /* CPU core 1 ID */


/**
 *
 * @Name:   armCpuCoreNumGet()
 *
 * @Description: This function returns the current CPU core number on which
 *               this function is being called.
 *
 * @return: Return the CPU core number: 0-n
 *
 *******************************************************************************/
INLINE U8 armCpuCoreNumGet( void )
{
    U32 coreNum;

    __asm
    {
         MRC     p15, 0, coreNum, c0, c0, 5
    }
    return (coreNum & 0xFF);
}

/**
 * @Name:   armCpuGetISR()
 *
 * @Description: This function returns ARM ISR status register value
 *
 * @return U32 ARM ISR status register
 *
 * @note: CBAR is in the A15 TRM in Atlas2
 *
 *******************************************************************************/
INLINE U32 armCpuGetISR(void)
{
    U32 isr;

    __asm
    {
        MRC p15, 0, isr, c12, c1, 0
    }
    return isr;
}

/**
 *
 * @Name:   armCpuGetCNTPCT()
 *
 * @Description: This function gets the 64 bit counter value from CNTPCT,
 *               SYSTEM Physical Count register (READ ONLY) free running timer
 *
 *****************************************************************************/
INLINE UL64 armCpuGetCNTPCT(void)
{
    U32     upper;
    U32     lower;

    __asm
    {
        MRRC p15,0,lower,upper,c14 /*  Read 64-bit CNTPCT into Rt (low word) and Rt2 (high word) */
    }

    return ((UL64)upper) << 32 | (UL64)lower;
}

/**
 * @Name:   armGicBarGet()
 *
 * @Description: This function returns the physical base address of the
 *              GIC memory mapped registers
 *
 * @return U32 BAR address of GIC memory map
 *
 * @note: CBAR is in the A15 TRM in Atlas2
 *
 *******************************************************************************/
INLINE U32 armGicBarGet(void)
{
    U32 base;

    __asm
    {
        MRC     p15, 4, base, c15, c0, 0
    }

    return base;
}

/**
 *
 * @Name:   armMAIR0Get()
 *
 * @Description: This function reads Memory Attribute Indirection Register 0
 *
 * @return U32 the value read from MAIR0 register
 *****************************************************************************/
INLINE U32 armMAIR0Get(void)
{
    U32 mair0;

    __asm
    {
        MRC   p15, 0, mair0, c10, c2, 0
    }

    return mair0;
}

/**
 *
 * @Name:   armMAIR1Get()
 *
 * @Description: This function reads Memory Attribute Indirection Register 1
 *
 * @return U32 the value read from MAIR1 register
 *****************************************************************************/
INLINE U32 armMAIR1Get(void)
{
    U32 mair1;

    __asm
    {
        MRC   p15, 0, mair1, c10, c2, 1
    }

    return mair1;
}


/**
 *
 * @Name:   armTTBR0Get()
 *
 * @Description: This function reads translation table base register 0
 *
 * @return UL64 the value read from TTBR0 register
 *****************************************************************************/

INLINE UL64 armTTBR0Get(void)
{
    U32 high;
    U32 low;

    __asm
    {
        MRRC    p15, 0, low, high, c2
    }

    return (UL64)low | ((UL64)high << 32);
}

/**
 *
 * @Name:   armTTBR0Set()
 *
 * @Description: This function writes translation table base register 0
 *
 * @param U32 Ttbr0 the input value to configure TTBR0 register
 *****************************************************************************/
INLINE void  armTTBR0Set(U32 Ttbr0)
{
    __asm
    {
        MCR     p15, 0, Ttbr0, c2, c0, 0
    }
}

/**
 *
 * @Name:   armSCTLRGet()
 *
 * @Description: This function reads System control register
 *
 * @return U32 the value read from SCTLR register
 *****************************************************************************/
INLINE U32 armSCTLRGet(void)
{
    U32 SCTLR;

    __asm
    {
        MRC     p15, 0, SCTLR, c1, c0, 0
    }

    return SCTLR;
}

/**
 *
 * @Name:   armSCTLRset()
 *
 * @Description: This function writes System control register
 *
 * @param U32 Ttbcr the input value to configure SCTLR register
 *****************************************************************************/
INLINE void armSCTLRset(U32 Sctlr)
{
    __asm
    {
        MCR     p15, 0, Sctlr, c1, c0, 0
    }
}

/**
 *
 * @Name:   armTTBCRSet()
 *
 * @Description: This function writes translation table base control register
 *
 * @param U32 Ttbcr the input value to configure TTBCR register
 *****************************************************************************/
INLINE void armTTBCRSet(U32 Ttbcr)
{
    __asm
    {
        MCR     p15, 0, Ttbcr, c2, c0, 2
    }
}

/**
 *
 * @Name:   armTTBCRGet()
 *
 * @Description: This function reads Translation Table Base Control Register
 *
 * @return U32 the value read from ttbcr register
 *****************************************************************************/
INLINE U32 armTTBCRGet(void)
{
    U32 ttbcr;

    __asm
    {
        MRC     p15, 0, ttbcr, c2, c0, 2
    }

    return ttbcr;
}


/**
 *
 * @Name:   armMairSet()
 *
 * @Description: This function writes memory attribute indirection register
 *
 * @param Mair0 the input value to configure MAIR0 register
 *
 * @param Mair1 the input value to configure MAIR1 register
 *****************************************************************************/

INLINE void armMairSet(U32 Mair0, U32 Mair1)
{
    __asm
    {
        MCR     p15, 0, Mair0, c10, c2, 0
        MCR     p15, 0, Mair1, c10, c2, 1
    }
}

/**
 *
 * @Name:   armDataSync()
 *
 * @Description: This function does data synchronization barrier (Drain Write Buffer)
 *
 *****************************************************************************/

INLINE void armDataSync(void)
{
    __asm
    {
        DSB
    }
}


/**
 *
 * @Name:   armMemoryBarrier()
 *
 * @Description: This function does data memeory barrier
 *
 *****************************************************************************/
INLINE void armMemoryBarrier(void)
{
    __asm
    {
        DMB
    }
}

/**
 *
 * @Name:   armInstructionBarrier()
 *
 * @Description: This function does instruction synchronization barrier that
 *               waits for pipeline to be fushed (force program order)
 *
 *****************************************************************************/
INLINE void armInstructionBarrier(void)
{
    __asm
    {
        ISB
    }
}

/**
 * @Name:   armCpuWaitForEvent()
 *
 * @Description: This function implements the WAIT FOR EVENT functionality from
 *              ARM using the 'WFE' instruction. The CPU core will got to sleep
 *              till an event or interrupt is received.
 *******************************************************************************/
INLINE void armCpuWaitForEvent(void)
{
    __asm
    {
        WFE
    }
}

/**
 * @Name:   armCpuSendEvent()
 *
 * @Description: This function implements the send event functionilty of ARM
 *               to send a generic event from one CPU core to another to bring
 *               the other core out of WFE.
 *******************************************************************************/
INLINE void armCpuSendEvent(void)
{
    __asm
    {
        SEV
    }
}

#endif /* _ARM_CPU_V7_H */

