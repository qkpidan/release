/***************************************************************************
 *                                                                         *
 *  (c) 2022-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  fwLdrMain.c
 *          Title:  Main function
 *     Programmer:  Jaideep Aswal
 *  Creation Date:  November 2, 2022
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/28/24  SS    DCSG01727573: CSET of DCSG01713762: Update OEM family ID in
 *                                HALI_INIT_BOOT_INFO which was removed in code cleanup
 *  04/05/24  KB    DCSG01652496: Add function to save boot info and call it
 *                                before giving control to SMM and initialize
 *                                CCR 'Register File' at start of main function
 *  08/04/23  JA    DCSG01540790: CSET DCSG01536819: Define a variable to store
 *                                stack information of caller in CALLER_SP section
 *  11/02/22  JA    DCSG01335158: Initial version
 *
 *
 * Description
 * ------------
 *  This file has the main() function which is the start of the FW Loader.
 *
 *-------------------------------------------------------------------------
 */

#include "ldrIncludes.h"


/* Create a variable for holding the entry point of SMM and Main FW image in a
 * special region of the image.  The Core 0 will populate these entry points
 * and other cores will use these values directly.
 */
IMAGES_ENTRY_POINT gImagesEntryPoint __attribute__((section("core_common")));

/* Create a variable to hold the stack information of the caller */
CALLER_SP_INFO gCallerSpRestore __attribute__((section("caller_sp")));


/* Boot Information */
extern HALI_INIT_BOOT_INFO gFwBootInfo;
extern int Image$$HEAP$$ZI$$Base;
extern int Image$$HEAP_END$$Base;
extern int Image$$FLASH_BASE$$Base;

extern void armRestoreSpAndJumptoLr(U32 Reg0);


#ifdef ENABLE_TIME_BOOT
extern void ldrSetBootTime( void );
#endif

void imageValidateAndStart( PTR_FW_HEADER PtrActiveFwHeader );
extern void bootImage( U32 SmmEntryPoint, U32 MainFWImageEntryPoint, U32 ImageBase );

/**
 *
 * @Name:   getAndValidateFtinRecovery()
 *
 * @Description: In recovery mode, this function gets the flash table from
 *               composite image, validates it and updates the flash table
 *               pointer in gFwBootInfo
 *
 *
 * @param ImageAddress - Address of the firmware image present in flash
 *                       that is being currently executed.
 *
 * @note: This function should only be called in recovery mode
 *
 * @note: This function validates flash table during recovery boot and jumps
 *        to FMC/IBR when flash table validation fails
 *
 *****************************************************************************/
void getAndValidateFtinRecovery( U32 ImageAddress )
{
    PTR_CHAINED_HEADER ptrChainedHeader;
    PTR_FLASHTBL_BOOTLDR_HEADER ptrFlashTableImageHeader;

    /* Walk the chained images to find the flash table.
     * we will utilize the flash table that is part of this image.
     */
    ptrChainedHeader = (PTR_CHAINED_HEADER)ImageAddress;
    while( ptrChainedHeader->NextImageOffset != 0 &&
           ptrChainedHeader->NextImageOffset != 0xFFFFFFFF )
    {
        /* Look for the signature of a flash table/bootloader image */
        if( ptrChainedHeader->IdSpecificData == CONCAT_IMAGE_FT_BL_SIGNATURE )
        {
            /* The first thing in the image data is an image specific header which includes the
             * offset to the flashtable.
             */
            ptrFlashTableImageHeader =
                (PTR_FLASHTBL_BOOTLDR_HEADER)((U32)ptrChainedHeader + ptrChainedHeader->OffsetToContent);

            gFwBootInfo.PtrFlashTable =
                (PTR_FLASH_TABLE)((U32)ptrFlashTableImageHeader + ptrFlashTableImageHeader->FlashTableOffset);

            if( haliFtValidate((PU8)gFwBootInfo.PtrFlashTable) != HALI_FLASH_SUCCESS )
            {
                armRestoreSpAndJumptoLr( gCallerSpRestore.RecPointCallerSp );
            }
            break;
        }

        /* Go to next image */
        ptrChainedHeader = (PTR_CHAINED_HEADER)((U32)ptrChainedHeader + ptrChainedHeader->NextImageOffset);
    }
}

/**
 *
 * @Name:   saveBootInfo()
 *
 * @Description: This function updates various members of gFwBootInfo variable
 *
 * @param ImageAddress - Address of the firmware image present in flash
 *                       that is being currently executed.
 *
 *****************************************************************************/
void saveBootInfo( U32 ImageAddress )
{
    U32 imageOffset;
    U32 idx;
    U8  regionType;

    /* Set OEM Family ID in the BootInfo */
    gFwBootInfo.OEMFamilyId = gFwBootInfo.PtrActiveFwHeader->OEMFamily;

    gFwBootInfo.FlashBaseAdd = (U32)&Image$$FLASH_BASE$$Base;

    imageOffset = ImageAddress - gFwBootInfo.FlashBaseAdd;

    /* Initialize to unknown, this will be updated below logic by looking at the flash table */
    gFwBootInfo.ActiveFwImage = HALI_INIT_FIRMWARE_UNKNOWN;

    if( gFwBootInfo.PtrFlashTable != NULL )
    {
      /* Using the offset of the image that's running, look in the flash table
       * to determine which one it is.
       */
        for( idx = 0; idx < gFwBootInfo.PtrFlashTable->NumFlashTableEntries; idx++ )
        {
            if( gFwBootInfo.PtrFlashTable->FlashRegionEntries[idx].RegionOffset == imageOffset )
            {
                regionType = gFwBootInfo.PtrFlashTable->FlashRegionEntries[idx].RegionType;

                if( regionType == HALI_FLASH_FIRMWARE_COPY_1 )
                {
                    gFwBootInfo.ActiveFwImage = HALI_INIT_FIRMWARE_IMAGE_1;
                }
                else if( regionType == HALI_FLASH_FIRMWARE_COPY_2 )
                {
                    gFwBootInfo.ActiveFwImage = HALI_INIT_FIRMWARE_IMAGE_2;
                }

                break;
            }
        }
    }
}



/**
 *
 * @Name:   main()
 *
 * @Description: This is the main C entry routine for FMC. When we
 *               get here the imageSelect function is called which
 *               determines the firmware image to execute.
 *
 *****************************************************************************/
main()
{
    HALI_UART_CONFIG        uartConfig;
    SECI_BOOT_MODE          secBootMode;
    U32                     heapStart = (U32)&Image$$HEAP$$ZI$$Base;
    U32                     heapEnd   = (U32)&Image$$HEAP_END$$Base;
    U32                     cpuNum;
    U32                     sbrOffset;

    /* Initialize CCR 'Register File' by writing all zeros */
    haliCcrRegFileInit();

    /* Set currently running core */
    cpuNum = armCpuCoreNumGet();

#ifdef ENABLE_TIME_BOOT
    ldrSetBootTime();
#endif

    haliRegsAccessSetCheckpoint( LDR_CHECK_POINT_MAIN_ENTER, cpuNum );

    /* Save boot info and init UART only for Core 0 */
    if( cpuNum == ARM_CPU_CORE_NUM_0 )
    {
        /* Get SBR offset to determine if we are in recovery mode */
        sbrOffset = bootGetActiveSBRRegionOffset();
        if( sbrOffset == SBR_NONE )
        {
            /* If no SBR image was loaded then we are in recovery firmware update mode */
            gFwBootInfo.FwRecoveryMode = TRUE;
        }

        /* WARNING:
         * Please do not try to optimize code below by placing
         * getAndValidateFtinRecovery function inside if block of previous code
         * as gFwBootInfo.FwRecoveryMode can also be set to TRUE from
         * bootInfoSetRecoveryMode function which is called from fwHeader.s file
         */
        if( gFwBootInfo.FwRecoveryMode == TRUE )
        {
            /* In Normal mode, FMC is the first component that validates and
             * uses the flash table. In recovery mode, firmware loader is the
             * first component that uses the flash table. So, for recovery mode
             * flash table is found from the composite image and validated by
             * the below function.
             *
             * NOTE:
             * When the flash table validation is failed in below function
             * the control jumps to the caller( i.e IBR or FMC) of FW loader
             * that initiated the recovery
             */
            getAndValidateFtinRecovery( (U32)gFwBootInfo.PtrActiveFwHeader );
        }

        saveBootInfo( (U32)gFwBootInfo.PtrActiveFwHeader );

        /* Configure UART with default values */
        memset( &uartConfig, 0, sizeof(HALI_UART_CONFIG) );
        uartConfig.BaudRate    = HALI_UART_BAUD_115200;
        uartConfig.DataBits    = HALI_UART_DATA_BITS_8;
        uartConfig.Parity      = HALI_UART_PARITY_NONE;
        uartConfig.StopBits    = HALI_UART_STOP_BITS_1;
        uartConfig.FlowControl = HALI_UART_FLOW_CONTROL_DISABLED;

        /* Init the UART so our debug prints work */
        haliUartLowLevelConfigure( &uartConfig );
    }

    INFO_PRINTF("\r\nFW Loader on Core%d \r\n", cpuNum);

    /* If running on a Core other than 0 then use utilize the copy of
     * the valid SMM image Core 0 used to boot and just jump to it.
     * It has already passed all checks, authentication, etc.
     */
    if( cpuNum != ARM_CPU_CORE_NUM_0 )
    {
        INFO_PRINTF("C%d: Booting SMM.. \r\n", cpuNum);

        /* Set the exit checkpoint here */
        haliRegsAccessSetCheckpoint( LDR_CHECK_POINT_EXIT_SUCCESS, cpuNum );

        /* Will not return */
        bootImage( gImagesEntryPoint.SmmImageEntryPoint, gImagesEntryPoint.MainFWImageEntryPoint, (U32)gFwBootInfo.PtrActiveFwHeader );
    }

    /* Below piece of code needs to be executed only for Core 0 */
    if( cpuNum == ARM_CPU_CORE_NUM_0 )
    {
        /* Get the current secure boot mode */
        secBootMode = seciBootGetMode();

        if( secBootMode != SECURE_BOOT_CONFIG &&
            secBootMode != SECURE_BOOT_HARD &&
            secBootMode != SECURE_BOOT_DEBUG )
        {
            SECI_AUTH_STS authSts = {0};
            U32 secMode = 0;

            /* Log a warning print */
            ERROR_PRINTF("\r\nUnsupported Secure Boot Mode: %d\r\n", secBootMode);

            seciUpdateAuthStsSrcMacro( authSts, SEC_STS_SRC_FW_LOADER );

            secMode = (secBootMode == SECURE_BOOT_INVALID)
                      ? SEC_AUTH_ERR_STS_INVALID_SEC_MODE
                      : SEC_AUTH_ERR_STS_TAMPERED_SEC_MODE;

            seciUpdateAuthErrStsMacro( authSts, secMode );

            /* Fail the Secure Boot and Reset Chip. Below function will not return */
            seciBootUpdateStatus( FALSE, authSts );
        }

        /* In case of recovery mode, FW Loader will init CCR secure register file */
        if( gFwBootInfo.FwRecoveryMode == TRUE )
        {
            shaliCcrRegFileInit();
        }

        /* Heap setup */
        memInit( heapStart, heapEnd );

        /* Validate image and pass control */
        imageValidateAndStart( gFwBootInfo.PtrActiveFwHeader );
    }
}

