;***************************************************************************
;*                                                                         *
;*  (c) 2020-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
;*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
;*                                                                         *
;***************************************************************************
;*           Name:  startup.s
;*          Title:  Atlas2 Firmware Main startup
;*     Programmer:  Harold Johnson
;*  Creation Date:  December 19, 2007
;*
;*  Version History
;*  ---------------
;*
;*  Date      Who   Description
;*  --------  ---   -------------------------------------------------------
;*  08/18/23  PT    DCSG01379926: Changes for supporting ramdebug with SMM.
;*  11/28/22  SS    DCSG01370418: Update A15 CPU_TYPE check, to check for
;*                  Cortex-A15.no_neon.no_vfp
;*  11/24/22  JA    Update the code to support SMM format
;*  08/13/21  LT    DCSG01003709: Keep MMU and Cache enable during SDK boot for
;*                  Flash mode and create armCleanInvalidateCacheMacro to wrap
;*                  cache clean&invalidate operation for pic and non-pic object
;*  03/17/21  VP    DCSG00927388: Clean & Invalidate cache from previous run
;*  11/12/20  VP    DCSG00324014: Updated to support unified start-up seq.
;*  08/20/20  SR    DCSG00315994: Atlas2-A15 startup code (Initial version)
;*
;* Description
;* ------------
;*  This file contains ARM A15 startup routine for RAM FW image and
;*  the content of this file is leveraged from Avenger and Atlas1.
;*  Calls __rt_entry ARM C run-time library entry.
;*  Refer to ldrStart.s for the execution entry for the FW loader image.
;*-------------------------------------------------------------------------
;*

    GET commonDefs.s

; Checkpoint range from 0x600 to 0x6FF is reserved for Main FW
MAIN_FW_CHECK_POINT_START    EQU     0x600

            GBLS    CPU_TYPE
CPU_TYPE    SETS    {CPU}


    PRESERVE8 {TRUE}
    AREA   startup, CODE, READONLY         ; Name this block of code
    CODE32

    ENTRY

    EXPORT _fwMainEntry

    IMPORT __rt_entry
  IF :DEF:ramBuild
    IMPORT  __main
  ENDIF
    EXTERN  initOCMHwAssist
    EXTERN  armDisAlignmentCheck
    EXTERN  armDisableCacheAndMMU
    EXTERN  armRelocateVectorTable
    EXTERN  armInvalidateTLB
    EXTERN  armInvalidateCache
    EXTERN  armPrepareForEnableCacheAndMMU
    EXTERN  armDisableLoopBuffer

;----------------------------------------------------------------
; Main Entry for RAM image
;----------------------------------------------------------------
;  Before we do ANYTHING more determine which processor this is!!
;  First, check to see if it is the right CPU model (A15, A72, R4)
    ASSERT "$CPU_TYPE" = "Cortex-A15.no_neon.no_vfp"

_fwMainEntry    FUNCTION

        ;B   {PC}  ; Uncomment to hang here until the debugger stops the ARM

        ; R0 contains the base address of the image being executed which is not used today.
        ; Stashing it in R6 for future, if required.
        MOV     R6, R0

        ; Check for a valid CPU configuration and update checkpoint with Main FW entry checkpoint
        CHECK_CPU_AND_SET_CHECKPOINT MAIN_FW_CHECK_POINT_START

        START_TIMER 2

        ; L1/L2 Cache arrays do not need explicit invalidaiton on Cortex-A15

        ; Clean + Invalidate instruction/data cache to make sure all the latest instruction and data will
        ; be consistent at POU
        ; Below Macro will refer to the different function name defined at armCommmon.s based on pic and
        ; non-pic compilation option
        armCleanInvalidateCacheMacro

     IF :DEF:ramBuild || COSIM==1
        ; Disable cache, MMU and branch prediction for COSIM and RAM debug mode.
        ; As COSIM will not rely on IBR to load FW, so when the SDK FW is deposited to the RAM through
        ; backdoor script, SDK FW code needs to enable MMU. For RAM debug mode, disabling MMU and
        ; enabling MMU later could give the user better debug experience without resetting board everytime
        ; before loading the new FW repeately.
        BL      armDisableCacheAndMMU

        ; Invalidate Data and Instruction TLBs and branch predictor in case they were left enabled from an earlier run
        BL      armInvalidateTLB

        ; Set ACTLR.SMP and Enable ECC prior to Cache and MMU enablement
        BL      armPrepareForEnableCacheAndMMU
     ELSE
        ; Keep the cache and MMU enable for Flash mode to make sure MMU is functional properly for production code
        ; MPI/SES interface access requires unaligend access. Do not enable strict alignment fault check at SDK FW
        BL      armDisAlignmentCheck
     ENDIF

        ; Relocate the vector table to our copy in low memory.
        BL      armRelocateVectorTable

     IF :DEF:ramBuild
        ; For RAM image, jump to the library routine to perform scatterload
        ; and then move to main()
        B       __main
     ENDIF

;----------------------------------------------------------------
; Branch to __rt_entry C library entry point
;----------------------------------------------------------------

        B       __rt_entry
        ENDFUNC

        END
