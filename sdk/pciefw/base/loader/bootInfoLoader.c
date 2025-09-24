/***************************************************************************
 *                                                                         *
 *  (c) 2008-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  bootInfoLoader.c
 *          Title:  Manages information about the "boot" sequence.
 *     Programmer:  Dravida Srikiran
 *  Creation Date:  December 12, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  06/17/24  KS    DCSG01685394: Add helper function for ecc test skipped
 *  03/29/24  KB    DCSG01652496: Save only active fw header from this file and
 *                                save other boot info from fwLdrMain.c
 *  03/20/24  SS    DCSG01634770: Update OEMFamilyId in HALI_INIT_BOOT_INFO
 *  10/10/23  JA    DCSG01578007: CSET DCSG01574342: Update bootInfoInit to not use memtSetVal
 *  09/19/23  JA    DCSG01566531: CSET DCSG01557328: Update bootInfoInit to initialize
 *                                whole structure to 0
 *  11/14/22  JA    DCSG01335158: Added code to update bootinfo structure by FW loader
 *  05/18/22  AD    DCSG01218550: Initialize the secure data field of Boot Info
 *                                structure
 *  02/10/22  AD    DCSG01136173: Fix parameter in the function header
 *  09/20/21  PS    DCSG01043220: Fix parameter in bootInfoSaveForcedEccCounters() and
 *                  bootInfoSaveEccCounters()
 *  04/14/21  CA    DCSG00904892: Add sbr signing and fw sbr index table to existing SBR
 *  12/18/20  PS    DCSG00420140: Updated bootInfoSaveEccCounters()
 *                  and bootInfoSaveEccCounters() for Atlas2
 *  04/17/18  KAM   SCGCQ01719904: Add boot time profiling
 *  01/11/18  BP    SCGCQ01488564: Changed FwUpdateMode to FwRecoveryMode.
 *  06/28/16  BP    SCGCQ01040178: Initializing FwUpdateMode in bootInfoInit().
 *  08/06/14  SVN   SCGCQ00738752: Copyright header updated.
 *  04/20/12  AVT   Added boot_info section for GHS.
 *  05/10/11  NSG   Updated function bootInfoSaveEccCounters()
 *                  and bootInfoSaveForcedEccCounters() for Cobra
 *                  internal memory changes (SCGCQ00192091)
 *  04/12/11  DC    Modified bootInfoSaveForcedEccCounters() to clear the
 *                  ECC Counters if they were bumbed only due to the forced
 *                  ECC test and renamed the function to
 *                  bootInfoSaveClearForcedEccCounters(). (SCGCQ00188935)
 *  01/19/10  SB    Added bootInfoInit() to set size of Boot Info struct.
 *  12/12/08  DSK   Initial version.
 *
 *
 * Description
 * ------------
 *  This file contains information about the "boot" sequence. This
 *  code lives in the position-independent area so that it can be called
 *  before the normal startup code even gets loaded into RAM. Because of
 *  this; calls to external functions should be avoided. This code is called
 *  during internal memory self test and forced ECC error test only.
 *
 *-------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "bootMisc.h"

/*
 * This structure contains information about the "boot" process. This
 * structure is placed in its own section of RAM so its contents can be
 * maintained through initialization. If it were placed in normal bss,
 * it would get cleared when RAM is zeroed. Also specify zero_init which
 * indicates that this is an uninitialized variable.
 */
extern int Image$$FLASH_BASE$$Base;
HALI_INIT_BOOT_INFO gFwBootInfo __attribute__((section("boot_info"), zero_init));


/**
 *
 * @Name:   bootInfoSaveEccCounters()
 *
 * @Description: This function will save the ECC counters into the global
 *               FwBootInfo structure after internal memory self test.
 *
 * @param SliceId - Slice ID of memory Slice
 *                  (HALI_ECC_IMEM_SLICE_ID_0 or HALI_ECC_IMEM_SLICE_ID_1)
 * @param SliceEccDBitAddrAndSyndr - Double bit error address and syndrome for
 *                                   given Slice (SRAMStatus1 register contents)
 * @param SliceEccErrorDataLow - DataLow that caused the double bit error
 *                               (SRAMStatus2 register contents)
 * @param SliceEccErrorDataHigh - DataHigh that caused the double bit error
 *                                (SRAMStatus3 register contents)
 * @param SliceEccCounters - ECC counters for given Slice
 *                           (SRAMStatus0 register contents)
 *
*****************************************************************************/
void bootInfoSaveEccCounters( U32 SliceId, U32 SliceEccDBitAddrAndSyndr, U32 SliceEccErrorDataLow,
                              U32 SliceEccErrorDataHigh, U32 SliceEccCounters )
{
    if( HALI_ECC_IMEM_SLICE_ID_0 == SliceId )
    {
        gFwBootInfo.Slice0EccCounters = SliceEccCounters;
        gFwBootInfo.Slice0EccDBitAddrAndSyndr = SliceEccDBitAddrAndSyndr;
        gFwBootInfo.Slice0DblBitErrData.Field.Low = SliceEccErrorDataLow;
        gFwBootInfo.Slice0DblBitErrData.Field.High = SliceEccErrorDataHigh;
    }
    else if( HALI_ECC_IMEM_SLICE_ID_1 == SliceId )
    {
        gFwBootInfo.Slice1EccCounters = SliceEccCounters;
        gFwBootInfo.Slice1EccDBitAddrAndSyndr = SliceEccDBitAddrAndSyndr;
        gFwBootInfo.Slice1DblBitErrData.Field.Low = SliceEccErrorDataLow;
        gFwBootInfo.Slice1DblBitErrData.Field.High = SliceEccErrorDataHigh;
    }
}


/**
 *
 * @Name:   bootInfoSaveForcedEccCounters()
 *
 * @Description: This function will save the ECC counters into the global
 *               FwBootInfo structure after Forced ECC test.
 *
 * @param SliceId - Slice ID of memory Slice
 *                  (HALI_ECC_IMEM_SLICE_ID_0 or HALI_ECC_IMEM_SLICE_ID_1)
 * @param SliceForcedEccDBitAddrAndSyndr - Double bit error address and syndrome for
 *                                         given Slice (SRAMStatus1 register contents)
 * @param SliceForcedEccErrorDataLow  - DataLow that caused the double bit error
 *                                      (SRAMStatus2 register contents)
 * @param SliceForcedEccErrorDataHigh - DataHigh that caused the double bit error
 *                                      (SRAMStatus3 register contents)
 * @param SliceForcedEccCounters - ECC counters for given Slice
 *                                 (SRAMStatus0 register contents)
 *
 *****************************************************************************/
void bootInfoSaveForcedEccCounters( U32 SliceId, U32 SliceForcedEccDBitAddrAndSyndr, U32 SliceForcedEccErrorDataLow,
                                    U32 SliceForcedEccErrorDataHigh, U32 SliceForcedEccCounters )
{
    if( HALI_ECC_IMEM_SLICE_ID_0 == SliceId )
    {
        gFwBootInfo.ForcedSlice0EccCounters = SliceForcedEccCounters;
        gFwBootInfo.ForcedSlice0EccDBitAddrAndSyndr = SliceForcedEccDBitAddrAndSyndr;
        gFwBootInfo.ForcedSlice0DblBitErrData.Field.Low = SliceForcedEccErrorDataLow;
        gFwBootInfo.ForcedSlice0DblBitErrData.Field.High = SliceForcedEccErrorDataHigh;
    }
    else if( HALI_ECC_IMEM_SLICE_ID_1 == SliceId )
    {
        gFwBootInfo.ForcedSlice1EccCounters = SliceForcedEccCounters;
        gFwBootInfo.ForcedSlice1EccDBitAddrAndSyndr = SliceForcedEccDBitAddrAndSyndr;
        gFwBootInfo.ForcedSlice1DblBitErrData.Field.Low = SliceForcedEccErrorDataLow;
        gFwBootInfo.ForcedSlice1DblBitErrData.Field.High = SliceForcedEccErrorDataHigh;
    }
}

/**
 * @Name: bootInfoSetForcedEccTestSkipped()
 * 
 * @Description: This function will mark the forced ecc test as skipped
 * 
 *****************************************************************************/
void bootInfoSetForcedEccTestSkipped ()
{
    gFwBootInfo.ForcedEccTestSkipped = TRUE;
}


/**
 *
 * @Name:   bootInfoSaveOCMMemoryTest()
 *
 * @Description: This function will save the OCM memory Test Result
 *
 * @param - TestResult - Faultcode when miscompare
 *
 *****************************************************************************/
void bootInfoSaveOCMMemoyTest( U32 TestResult )
{
    gFwBootInfo.OCMTestResult = TestResult;
}


#ifdef ENABLE_TIME_BOOT
/**
 *
 * @Name:   bootInfoSaveElapsedBootTime()
 *
 * @Description: This function will save the boot time in microseconds that have
 *               elapsed when the bootloader starts (assumes timer started in
 *               SBR and is timing secure boot)
 *
 * @param - ElapsedTime
 *
 *****************************************************************************/
void bootInfoSaveElapsedBootTime( U32 ElapsedTime )
{
    gFwBootInfo.TimeAtLoaderStartMicroSec = ElapsedTime;
}
#endif


/**
 *
 * @Name:   bootInfoSaveSecurityData()
 *
 * @Description: This function will save the security data pointer passed from IBR.
 *
 * @param PtrSecDataIbr - Security Data passed from the IBR.
 *
 *****************************************************************************/
void bootInfoSaveSecurityData( U32 *PtrSecDataIbr )
{
    gFwBootInfo.PtrSecData = PtrSecDataIbr;
}


/**
 *
 * @Name:   bootInfoInit()
 *
 * @Description: This function will initialize the global FwBootInfo structure
 *               to 0 and then sets the size of struct.
 *
 *****************************************************************************/
void bootInfoInit( void )
{
    volatile PU8 ptrMem = (PU8)&gFwBootInfo;
    U32          size = sizeof(HALI_INIT_BOOT_INFO);

    /* Memset to 0 */
    while( ptrMem && (size > 0) )
    {
        *ptrMem++ = 0;
        size--;
    }

    gFwBootInfo.BootInfoStructSize = sizeof(HALI_INIT_BOOT_INFO);
}


/**
 *
 * @Name:   bootInfoSetRecoveryMode()
 *
 * @Description: Sets the firmware recovery mode flag in the global
 *               FwBootInfo structure. This provides easy access to
 *               set the value from assembly startup code.
 *
 *****************************************************************************/
void bootInfoSetRecoveryMode( void )
{
    gFwBootInfo.FwRecoveryMode = TRUE;
}


/**
 *
 * @Name:   bootInfoSaveActiveFwHeader()
 *
 * @Description: This function will save the address of the firmware image
 *               being executed into the global FwBootInfo structure.
 *
 * @param ImageAddress - Address of the firmware image being executed.
 *
 * @return - ImageAddress is returned back to the caller.
 *
 *****************************************************************************/
U32 bootInfoSaveActiveFwHeader( U32 ImageAddress )
{
    /* Save image address */
    gFwBootInfo.PtrActiveFwHeader = (PTR_FW_HEADER)ImageAddress;
    return (ImageAddress);
}

