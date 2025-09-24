/***************************************************************************
 *                                                                         *
 *  (c) 2008-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  main.c
 *          Title:  Main function and RTOS initialization
 *     Programmer:  Harold Johnson
 *  Creation Date:  Jan 01, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  08/18/23  PT    DCGS01379926: Changes for ramdebug image without SMM
 *  11/02/22  JA    DCSG01335158: Set checkpoint at the entry of main
 *  08/20/20  SR    DCSG00315994:Enabling MMU before enter to threadx kernel
 *  08/11/14  SVN   SCGCQ00738753: Copyright header updated.
 *  03/05/12  AVT   Removed call to initialize stack and heap in GHS. This
 *                  will be called before calling main from GHS startup.
 *  03/08/12  BJH   Moved interrupt initialization code to txLowLevelInit.c.
 *  03/05/12  AVT   Added code to initialize stack and heap in GHS
 *  02/11/11  KP    Added code to set current execution context value to
 *                  initialization context as a part of SCGCQ00173359.
 *  03/01/10  KAM   Added call to halInitInterruptControllers().
 *  01/19/10  SB    Added support for clearing PostStatus flag.
 *  03/04/09  HLJ   Remove the ldrInitCacheAndMMU() call in main().
 *  11/14/08  TMJ   Removed the NumFlashRegion field from the BootInfo
 *                  structure. This should be obtained from the flash table.
 *  09/10/08  SHM   Initialization reorganized.
 *  06/09/08  KA    haliInitialize() is called by passing structure containing
 *                  platform specific init parameters (Flash Base Address).
 *  06/05/08  AM    Added function call to start POST.
 *  05/23/08  RB    Created structure HALI_INTERRUPT_PINS for the Interrupt
 *                  Control registers and made changes to use this instead
 *                  of the U32 that was used before.
 *  01/01/08  HLJ   Initial version.
 *
 *
 * Description
 * ------------
 *  This file has the main() function and tx_application_define() function
 *  which is the start of the run-time expander firmware.
 *
 *-------------------------------------------------------------------------
 */

#include "tx_api.h"
#include "haliApi.h"
#include "fwInit.h"
#include "armMmu.h"

ATLAS2_MEM_PARAMS   gAtlas2BootParams = {0};
extern HALI_INIT_BOOT_INFO gFwBootInfo;

/* Function to update the boot info structure for ramdebug image use */
extern void bootInfoUpdateForRamImage( void );

/**
 *
 * @Name:   main()
 *
 * @Description: This function is entry point into the C code.
 *               Call tx_kernel_enter() function to initialize
 *               ThreadX RTOS.
 *
 * @return - This function never returns. tx_kernel_enter()
 *         function never returns.
 *
 **/
int main()
{
    /* Update checkpoint- FW_CHECK_POINT_MAIN_ENTER 0x601 */
    haliRegsAccessSetCheckpoint( 0x601, ARM_CPU_CORE_NUM_1 );

    /* For RAM image, update the bootinfo for firmware usage */
    bootInfoUpdateForRamImage();

    armMmuEnable(&gAtlas2BootParams);

    /* Set current execution context to initialization context */
    gFwBootInfo.ExecutionContext = HALI_EXECUTION_CONTEXT_INIT;

    /* Boot cause */
    gFwBootInfo.HwBootCause = haliInitGetBootCause();
    gFwBootInfo.OemBootCause = oemGetResetType();

    /* First unused memory will get assigned in the application define */
    gFwBootInfo.PtrFirstUnusedMemory = (void *)0xFFFFFFFF;

    /* OEM hook for platform specific initialization. */
    oemInitPreLaunchRtos(&gFwBootInfo);

    /* Enter the ThreadX kernel.  */
    tx_kernel_enter();
}


/**
 *
 * @Name:   tx_application_define()
 *
 * @Description: This function is the entry point for
 *               application code. Typically, any tasks that need
 *               to be created in the system are created here.
 *               Once this function exits, ThreadX starts
 *               scheduling the tasks.
 * @param - FirstUnusedMemory - Address of first unused memory.
 *
 **/
void tx_application_define(void * FirstUnusedMemory)
{
    gFwBootInfo.PtrFirstUnusedMemory = FirstUnusedMemory;

    /* Create Initialization thread */
    fwInitStart(&gFwBootInfo);
 }


