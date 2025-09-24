/***************************************************************************
 *                                                                         *
 *  (c) 2016-2017 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  bootMisc
 *          Title:  Miscellaneous routines for boot time use
 *     Programmer:  Kevin Mocklin
 *  Creation Date:  January 20, 2016
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  01/13/17  BH    SCGCQ01218680: Modified bootGetActiveSBRRegionOffset
 *                  to support more than two regions.
 *  01/20/16  KAM   SCGCQ01024657: Initial Version
 *
 *
 * Description
 * ------------
 *  This file is contains miscellaneous routines to assist with the "boot"
 *  sequence. This code lives in the bootloader as well as in a
 *  position-independent area of the main firmware boot code so that it can
 *  be called before the normal startup code even gets loaded into RAM. Because
 *  of this calls to external functions should be avoided.
 *
 *-------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "bootMisc.h"

/**
 *
 * @Name:   bootGetActiveSBRRegionOffset()
 *
 * @Description: This function will determine which SBR location was
 *               loaded by the hardware and return the offset to the
 *               beginning of that SBR region.
 *
 * @return - U32 The offset from the base of flash to the SBR location
 *           loaded by the hardware minus 0x400.  If no SBR was loaded
 *           SBR_NONE (0xFFFFFFFF) is returned.
 *
 * @note The value returned is 0x400 less than the hardware defined start
 *       of the SBR because that is what is considered the beginning of
 *       the corresponding SBR region in flash.  The 0x400 bytes before the
 *       SBR is where we store the flash table.
 *
 *****************************************************************************/
U32 bootGetActiveSBRRegionOffset( void )
{
    volatile PU32   ptrCcrStatusReg = (PU32)CCR_STATUS_REG_ADDR;
    CCR_STATUS_REG  ccrStatusReg;
    U32             activeSbrRegionOffset = SBR_NONE;

    ccrStatusReg = *(PTR_CCR_STATUS_REG)ptrCcrStatusReg;

    if( ccrStatusReg.u.Bits.SblhwStat == SBLHWSTAT_CHECKSUM_PASS )
    {
        activeSbrRegionOffset =
            ( ccrStatusReg.u.Bits.SblHwBootLoc * SBR1_OFFSET );
    }

    return (activeSbrRegionOffset);
}
