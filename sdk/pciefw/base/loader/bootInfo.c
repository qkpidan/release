/***************************************************************************
 *                                                                         *
 *  (c) 2008-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  bootInfo.c
 *          Title:  Manages information about the "boot" sequence.
 *     Programmer:  Tim Johnson
 *  Creation Date:  Sept 23, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  08/18/23  PT    DCSG01379926: Additional code for booting ramdebug image
 *  11/14/22  JA    DCSG01335158: Modified the code to update bootInfo structure
 *                                for RAM build
 *  10/17/22  AD    DCSG01341269: CSET of DCSG01340420: Set secure data pointer
 *                  to NULL for RAM image
 *  03/10/19  KF    PEXSW-981: fix CID 22351 - null pointer DeRef
 *  01/11/18  BP    SCGCQ01488564: Added bootInfoSetRecoveryMode().
 *  07/18/17  BH    SCGCQ01374695: Updated names now that SBR is not in the
 *                  same image as the flash table and bootloader.
 *  02/04/16  KAM   SCGCQ01024657: Updated to support the new firmware
 *                  payload model.
 *  02/24/15  KAM   Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file is contains information about the "boot" sequence. This
 *  code lives in the position-independent area so that it can be called
 *  before the normal startup code even gets loaded into RAM. Because of
 *  this; calls to external functions should be avoided.
 *
 *-------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "bootMisc.h"


/*
 * This structure contains information about the "boot" process. This
 * structure is placed in its own section of RAM so its contents can be
 * maintained through initialization. If it were placed in normal bss,
 * it would get cleared when RAM is zeroed. No need to specify zero_init
 * (to indicate this is an uninitialized variable) since it is specified
 * in the .ld file.
 */
HALI_INIT_BOOT_INFO gFwBootInfo __attribute__((section("boot_info"), zero_init));

extern int Image$$FLASH_BASE$$Base;
extern const FLASH_TABLE gFlashTable;

/**
 *
 * @Name:   bootInfoUpdateForRamImage()
 *
 * @Description: This function will update few required fields in FwBootInfo
 *               structure for RAM image.
 *
 *****************************************************************************/
void bootInfoUpdateForRamImage( void )
{
#ifdef RAMDEBUG
    /* For RAM build, use the flash table that's compiled into the executing code image */
    gFwBootInfo.PtrActiveFwHeader = NULL;
    gFwBootInfo.FlashBaseAdd = (U32)&Image$$FLASH_BASE$$Base;
    gFwBootInfo.PtrFlashTable = &gFlashTable;
    gFwBootInfo.ActiveFwImage = HALI_INIT_FIRMWARE_IMAGE_RAM;

    /* For RAM build, BL won't pass secure data. So set it to NULL. Otherwise,
     * as gFwBootInfo is uninitialized region, PtrSecData may point to some
     * random memory region and that region would be corrupted while FW erases
     * the secure data
     */
    gFwBootInfo.PtrSecData = NULL;
#endif /* RAMDEBUG */
}

