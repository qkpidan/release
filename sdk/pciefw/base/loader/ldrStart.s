;***************************************************************************
;*                                                                         *
;*  (c) 2007-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
;*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
;*                                                                         *
;***************************************************************************
;*           Name:  ldrStart.s
;*          Title:  PCI4ARM Firmware Loader startup
;*     Programmer:  Harold Johnson
;*  Creation Date:  December 19, 2007
;*
;*  Version History
;*  ---------------
;*
;*  Date      Who   Description
;*  --------  ---   -------------------------------------------------------
;*  06/17/24  KS    DCSG01685384: Update OCM ECC functionality to report when it is skipped
;*  05/02/24  KS    DCSG01663563: Increase Write Read RAM test to maximum coverage
;*  03/29/24  KB    DCSG01652496: Update function name
;*  02/29/24  KS    DCSG01644852: Remove RAM check before force ecc errors test,
;*                                ecc test does not use RAM anymore.
;*  02/20/24  KS    DCSG01661715: Increase IMEMStart so that Write Read RAM tests
;*                                do not overwrite IBR MMU table
;*  10/10/23  JA    DCSG01578007: Revert DCSG01566531 changes
;*  09/19/23  JA    DCSG01566531: CSET DCSG01557328: Add code to initialize BOOT_INFO
;*                                structure, if recovery is not initiated from FMC
;*  08/04/23  JA    DCSG01540790: CSET DCSG01536819: Cache the registers and stack
;*                                pointer to return back to caller when required
;*  11/14/22  JA    DCSG01335158: Update code for FW Loader
;*  07/20/22  PS    DCSG01260702: Update the OCM offset in the ECC test.
;*  06/09/22  ASV   DCSG01003709: Disable unaligned access check for bootloader module.
;*  10/13/21  LT    DCSG01003709: Keep MMU and Cache enable at loader boot process
;*  09/23/21  PS    DCSG01043220: Update ECC test to pass Slide ID as first parameter
;*  05/27/21  PS    DCSG00947122: Update OCM ECC test to clear Interrupt status
;*                                and scrub data
;*  05/26/21  CA    DCSG00975064: Fix WaitForOcmScrub return to caller.
;*  04/14/21  CA    DCSG00904892: Add sbr signing and fw sbr index table to existing SBR
;*  03/23/21  VP    DCSG00927388: Clean & Invalidate cache after relocation
;*  02/05/21  PS    DCSG00840208: Update ECC test to align SP
;*  12/18/20  PS    DCSG00420140: Update OCM memory ECC test for Atlas2
;*  11/12/20  VP    DCSG00324014: Update loader start-up sequence for Atlas2
;*  12/16/18  KF    PEXSW-541: Control MemTest via flag in SBR
;*  10/06/18  KF    PEXSW-498: Enable Testing ECC error generation
;*  09/06/18  KF    PEXSW-241: Memory Pattern tests functional, but IFDEF'd off
;*  04/17/18  KAM   SCGCQ01719904: Add boot time profiling
;*  03/21/18  KAM   SCGCQ01641443: Fix for copying image to RAM
;*  02/07/18  KAM   SCGCQ01593715: Updates for OCM and OCM ECC Init
;*  02/01/17  BH    SCGCQ01255690: Changes to compensate for FW header
;*                                 being added to the bootloader.
;*  09/27/16  BH    SCGCQ01185364: Updated flash signature for Atlas
;*  08/29/16  BP    SCGCQ01170352: Updated naming for Atlas.
;*  02/04/16  KAM   SCGCQ01024657: Updated to support the new firmware
;*                                 payload model.
;*  11/05/15  KAM   Initial version for Dragon seeded from Cub.
;*
;*
;* Description
;* ------------
;*  This file contains startup routine ARM A15 startup routine for FW Loader
;*  image.
;*-------------------------------------------------------------------------
;*

    GET commonDefs.s

LDR_CHECK_POINT_START       EQU     0x300

;------------------------------------------------------------------------------
; WARNING: If either the IBR MMU table location changes or the fmc loader code 
; location changes, this value must be updated to avoid overwriting them.
; The current value of 0x178000 derives from this calculation: 
;       bottom 0x20000 to avoid IBR MMU table
;       top 0x600000 to avoid fmc loader code
;       (top - bottom) = 0x5E0000, divide by 4 to get amount of dwords
;------------------------------------------------------------------------------
DWORDS_TO_MEMORY_TEST       EQU     0x178000 
PATTERN_FF                  EQU     0xffffffff
PATTERN_5A                  EQU     0x5a5a5a5a
PATTERN_55FFAA00            EQU     0x55ffaa00
PATTERN_00                  EQU     0x00000000


MEMTEST_FLG_LOC             EQU     0xFFF006B8     ; CCR from SBR xBB 'DCSG Configuration register'
MEMTEST_FLG_MSK             EQU     (0x01 << 24)
IMEMStart                   EQU     0x00020000     ; Avoid IBR MMU table


SRAMEccEnableMask           EQU     0x00000100     ; Bitmask for ECC enable only

ENABLE_ECC_TEST             EQU     1

  IF :DEF:ENABLE_ECC_TEST
Slice0Status                EQU     0x649200BC     ; OCM Slice 0 ECC status/counters
Slice1Status                EQU     0x649400BC     ; OCM Slice 1 ECC status/counters

OCMSlice0ControlReg         EQU     0x64920080     ; OCM Slice 0 Control Register
OCMSlice1ControlReg         EQU     0x64940080     ; OCM Slice 1 Control Register

Slice0DEDSyndCap            EQU     0x649200B0     ; OCM Slice 0 DED Syndrom capture Register
Slice1DEDSyndCap            EQU     0x649400B0     ; OCM Slice 1 DED Syndrom capture Register


Slice0Start                 EQU     0x00300000     ; Updated the OCM offset for ECC test to use the cached region
Slice0Offset20              EQU     0x00300020     ; IBR has setup mapping for this region

Slice1Start                 EQU     0x00400000     ; Slice1 @ 4MB
Slice1Offset20              EQU     0x00400020

Slice0Id                    EQU     0x0
Slice1Id                    EQU     0x1

OCMCntrlRegEnSEC            EQU     0x00000004
OCMCntrlRegEnDED            EQU     0x00007008

OCMDED_SlvErDis             EQU     0x00000008
DED_SlvErDisClear           EQU     0x00000000

OCMEccCheckDsblSet          EQU     0x00000001
OCMEccCheckDsblClr          EQU     0x00000000
OCMSlice0Mode               EQU     0x64920010
OCMSlice1Mode               EQU     0x64940010
HdrFwImageSizeOffset        EQU     0x30
  ENDIF

ActiveFwHeaderOffset        EQU     0x6C           ; Offset of PtrActiveFwHeader within BOOT_INFO section
FaultCodeMiscompare         EQU     0x70
ExecPointCallerSpOffset     EQU     0x4            ; Offset of ExecPointCallerSp within CALLER_SP section

    PRESERVE8

    AREA        startup, CODE, READONLY
    CODE32

    IMPORT      |Image$$UNDEF_STACK$$ZI$$Limit|
    IMPORT      |Image$$ABORT_STACK$$ZI$$Limit|
    IMPORT      |Image$$SYS_STACK$$ZI$$Limit|
    IMPORT      |Image$$SVC_STACK$$ZI$$Limit|
    IMPORT      |Image$$HEAP$$Base|
    IMPORT      |Image$$HEAP_END$$Base|

    IMPORT      |Load$$FLASH_BASE$$Base|
    IMPORT      |Load$$FLASH_CODE_BASE$$Base|
    IMPORT      |Load$$RAM_CODE$$Base|
    IMPORT      |Load$$RAM_DATA$$Base|
    IMPORT      |Image$$RAM_CODE$$Base|
    IMPORT      |Image$$RAM_DATA$$Base|
    IMPORT      |Image$$RAM_CODE$$Length|
    IMPORT      |Image$$RAM_DATA$$Length|
    IMPORT      |Image$$RAM_ZI$$Base|
    IMPORT      |Image$$RAM_ZI$$ZI$$Length|
    IMPORT      |Image$$BOOT_INFO$$Base|

    IMPORT      main
    IMPORT      bootInfoSaveActiveFwHeader
  if :DEF:ENABLE_TIME_BOOT
    IMPORT      bootInfoSaveElapsedBootTime
  endif
    IMPORT      bootInfoSaveOCMMemoyTest
    IMPORT      bootInfoSaveEccCounters
    IMPORT      bootInfoSaveForcedEccCounters
    IMPORT      bootInfoSetForcedEccTestSkipped
    IMPORT      disableECCReporting
    IMPORT      enableECCReporting
    IMPORT      armDisAlignmentCheck
    EXTERN      armRelocateVectorTable
    EXTERN      armInvalidateCache
    EXTERN      armPrepareForEnableCacheAndMMU
    EXTERN      armDisableLoopBuffer
    EXTERN      gCallerSpRestore

    EXPORT      _fwLoaderEntry

    ENTRY

; On entry R0 has the actual firmware header address
_fwLoaderEntry

    ;B   {PC}  ;Uncomment to hang here until the debugger stops the ARM

    ; Store the execution context to the stack of the caller and cache the stack pointer
    STMFD   SP!, {R0-R12, R14}
    LDR     R9, =gCallerSpRestore
    STR     SP, [R9, #ExecPointCallerSpOffset]

    ; *** Note R12 MUST be protected as it is holds the runtime base address
    ;     of the running firmware
    MOV R12, R0                ; Save FW Loader header address that is passed in R0

    ; Check for a valid CPU configuration and update checkpoint with FW loader entry checkpoint
    CHECK_CPU_AND_SET_CHECKPOINT LDR_CHECK_POINT_START

    ; Skip Starting the timer for Core1
    CHECK_CPU1_AND_BRANCH skipTimer, r4

  IF :DEF:ENABLE_TIME_BOOT
    START_TIMER 2
  ENDIF

skipTimer
    ; Disable the alignment check for A15
    BL      armDisAlignmentCheck
;----------------------------------------------------------------
; L1/L2 Cache arrays are invalidated by HW on power-on-reset
; Hence do not require explicit invalidation
;----------------------------------------------------------------

    ; The RAM tests should be limited to core 0 only
    CHECK_CPU1_AND_BRANCH SKIP_MEMORY_TEST, r4

;---------------------------------------------------------------
; Write Read RAM Tests
;---------------------------------------------------------------
    LDR     r0, =MEMTEST_FLG_LOC        ; Location of 'MemTest Enable' flag
    LDR     r0, [r0]
    ANDS    r0, r0, #MEMTEST_FLG_MSK    ; Perform Memory Test?
    BEQ     SKIP_MEMORY_TEST            ; ByPass Memory Test

; OCM & ECC syndromes have already been initialized by 'BL initOCM' above
; Clear ECC error & Clean and enable ECC counters have been done by 'enableECCReporting' above

; Run test with pattern FF
    LDR     r2, =PATTERN_FF
    LDR     r1, =DWORDS_TO_MEMORY_TEST  ; Memory size to test
    MOV     r0, #IMEMStart              ; start of internal RAM
    BL      WritePattern
    LDR     r1, =DWORDS_TO_MEMORY_TEST  ; Memory size to test
    MOV     r0, #IMEMStart              ; start of internal RAM
    BL      ComparePattern

; Run test with pattern 5A
    LDR     r2, =PATTERN_5A
    LDR     r1, =DWORDS_TO_MEMORY_TEST  ; Memory size to test
    MOV     r0, #IMEMStart              ; start of internal RAM
    BL      WritePattern
    LDR     r1, =DWORDS_TO_MEMORY_TEST  ; Memory size to test
    MOV     r0, #IMEMStart              ; start of internal RAM
    BL      ComparePattern

; Run test with pattern 55FFAA00
    LDR     r2, =PATTERN_55FFAA00
    LDR     r1, =DWORDS_TO_MEMORY_TEST  ; Memory size to test
    MOV     r0, #IMEMStart              ; start of internal RAM
    BL      WritePattern
    LDR     r1, =DWORDS_TO_MEMORY_TEST  ; Memory size to test
    MOV     r0, #IMEMStart              ; start of internal RAM
    BL      ComparePattern

; Run test with pattern 00
    LDR     r2, =PATTERN_00
    LDR     r1, =DWORDS_TO_MEMORY_TEST  ; Memory size to test
    MOV     r0, #IMEMStart              ; start of internal RAM
    BL      WritePattern
    LDR     r1, =DWORDS_TO_MEMORY_TEST  ; Memory size to test
    MOV     r0, #IMEMStart              ; start of internal RAM
    BL      ComparePattern

SKIP_MEMORY_TEST

;
;---------------------------------------------------------------
; Stack Setup
;---------------------------------------------------------------

    ; Setup the stack pointers from the scatter load file definitions

    ; UNDEF Stack
    MSR     CPSR_c, #UNDEF_MODE:OR:IRQ_DISABLE:OR:FIQ_DISABLE
    SETUP_STACK UNDEF_STACK             ; Here we update SP with UNDEF_STACK mentioned in .ld file

    ; ABORT Stack
    MSR     CPSR_c, #ABORT_MODE:OR:IRQ_DISABLE:OR:FIQ_DISABLE
    SETUP_STACK ABORT_STACK             ; Here we update SP with ABORT_STACK mentioned in .ld file

    ; SYS Stack
    MSR     CPSR_c, #SYS_MODE:OR:IRQ_DISABLE:OR:FIQ_DISABLE
    SETUP_STACK SYS_STACK               ; Here we update SP with FIQ_STACK mentioned in .ld file

    ; SVC Stack
    MSR     CPSR_c, #SVC_MODE:OR:IRQ_DISABLE:OR:FIQ_DISABLE
    SETUP_STACK SVC_STACK               ; Here we update SP with SVC_STACK mentioned in .ld file

    ; Skip all the below for core 1
    CHECK_CPU1_AND_BRANCH skipFlashToRamCopy, r4

    ; Call bootInfoSaveActiveFwHeader to store the active firmware header
    ; The value should have been saved in R12
    MOV     r0, r12
    BLX     bootInfoSaveActiveFwHeader

  IF :DEF:ENABLE_TIME_BOOT
    ; Call bootInfoSaveElapsedBootTime to store the boot time elapsed when loader started
    ; The value should have been saved in R11
    MOV     r0, r11
    BLX     bootInfoSaveElapsedBootTime
  ENDIF

  IF :DEF:ENABLE_ECC_TEST
    LDR     r0, =MEMTEST_FLG_LOC            ; Location of 'MemTest Enable' flag
    LDR     r0, [r0]
    ANDS    r0, r0, #MEMTEST_FLG_MSK        ; Perform OCM ECC Test?
    BEQ     END_OF_FORCE_ECC_TEST           ; ByPass ECC Test

; Check Slice0 ECC Counters
    MOV     r0, #Slice0Id                   ; Populate Bank ID
    LDR     r6, =Slice0DEDSyndCap
    LDMIA   r6!, {r1-r3, r5}                ; Populate ECC status registers
    ; Save the 5th parameter r5 to pass, also push r6 to ensure SP is always 8-byte aligned
    STMFD   SP!, {r5, r6}
    BLX     bootInfoSaveEccCounters         ; Save values for later processing
    LDMFD   SP!, {r5, r6}                   ; Restore stack pointer

; Check Slice1 ECC Counters
    MOV     r0, #Slice1Id                   ; Populate Bank ID
    LDR     r6, =Slice1DEDSyndCap
    LDMIA   r6!, {r1-r3, r5}                ; Populate ECC status registers
    ; Save the 5th parameter r5 to pass, also push r6 to ensure SP is always 8-byte aligned
    STMFD   SP!, {r5, r6}
    BLX     bootInfoSaveEccCounters         ; Save values for later processing
    LDMFD   SP!, {r5, r6}                   ; Restore stack pointer

; Force ECC Error Test is to be done if there are no ECC errors already.
    MOV r7, #0

    LDR r1,=Slice0Status
    LDR r0, [r1]
    CMP r0, r7                  ; Slice0Status
    BNE SKIP_FORCE_ECC_TEST

    LDR r1,=Slice1Status
    LDR r0, [r1]
    CMP r0, r7                  ; Slice1Status
    BNE SKIP_FORCE_ECC_TEST

;---------------------------------------------------------------
; Force ECC error RAM test
;---------------------------------------------------------------

; Disable OCM ECC reporting and clear any existing errors, but leave ECC enabled
    BL      disableECCReporting
;
; Force ECC errors in Slice0
;
    ; Force the ECC errors
    LDR     r0,=OCMSlice0ControlReg
    LDR     r1,=Slice0Start
    LDR     r2,=Slice0Offset20
    MCR     p15, 0, r1, c7, c6, 1           ; Invalidate data cache before reading
    MCR     p15, 0, r2, c7, c6, 1
    LDM     r1, {r8-r9}                     ; Save existing data from RAM
    LDM     r2, {r10-r11}
    LDR     r3, =OCMSlice0Mode
    BL      ForceEccErrors                  ; Force errors

    ;Read back the error counters and populate bootinfo.
    MOV     r0, #Slice0Id                   ; Populate Bank ID
    LDR     r6, =Slice0DEDSyndCap
    LDMIA   r6!, {r1-r3, r5}                ; Populate ECC status registers
    ; Save the 5th parameter r5 to pass, also push r6 to ensure SP is always 8-byte aligned
    STMFD   SP!, {r5, r6}
    BLX     bootInfoSaveForcedEccCounters   ; Save values for later processing
    LDMFD   SP!, {r5, r6}                   ; Restore stack pointer

    ; Disable OCM ECC reporting and Interrupts and clear any existing errors, but leave ECC enabled
    BL      disableECCReporting

    ; Restore the memory locations
    ; that were written by the ForceEccErrors function
    LDR     r1, =Slice0Start
    LDR     r2, =Slice0Offset20
    STM     r1, {r8-r9}
    MCR     p15, 0, r1, c7, c14, 1          ; Data cache flush and invalidate to write to OCM
    ; Set EccCheckDsbl high before restoring data
    LDR     r3, =OCMSlice0ControlReg
    LDR     r4, =OCMEccCheckDsblSet
    STR     r4,[r3]
    ; Restore data
    STM     r2, {r10-r11}
    MCR     p15, 0, r2, c7, c14, 1          ; Data cache flush and invalidate to write to OCM
    ; Clear EccCheckDsbl
    LDR     r4, =OCMEccCheckDsblClr
    STR     r4, [r3]

    ; Clear the DED_SlvErDis bit for Slice0
    LDR     r0, =OCMSlice0Mode
    LDR     r1, =DED_SlvErDisClear
    STR     r1, [r0]   ;Clear the DEC-ECC generated SLVERR on the AXI

;
; Force ECC errors in Slice1
;
    ;Force the ECC errors
    LDR     r0,=OCMSlice1ControlReg
    LDR     r1,=Slice1Start
    LDR     r2,=Slice1Offset20
    MCR     p15, 0, r1, c7, c6, 1           ; Invalidate data cache before reading
    MCR     p15, 0, r2, c7, c6, 1
    LDM     r1, {r8-r9}                     ; Save existing data from RAM
    LDM     r2, {r10-r11}
    LDR     r3, =OCMSlice1Mode
    BL      ForceEccErrors                  ; Force errors


    ; Read back the error counters and populate bootinfo.
    MOV     r0, #Slice1Id                   ; Populate Bank ID
    LDR     r6, =Slice1DEDSyndCap
    LDMIA   r6!, {r1-r3, r5}                ; Populate ECC status registers
    ; Save the 5th parameter r5 to pass, also push r6 to ensure SP is always 8-byte aligned
    STMFD   SP!, {r5, r6}
    BLX     bootInfoSaveForcedEccCounters   ; Save values for later processing
    LDMFD   SP!, {r5, r6}                   ; Restore stack pointer

; Disable OCM ECC reporting and Interrupts and clear any existing errors, but leave ECC enabled
; Clean ECC counters and enable ECC before continuing further startup sequence
    BL      disableECCReporting

    ;Restore the memory locations
    ;that were written by the ForceEccErrors function
    LDR     r1, =Slice1Start
    LDR     r2, =Slice1Offset20
    STM     r1, {r8-r9}
    MCR     p15, 0, r1, c7, c14, 1          ; Data cache flush and invalidate to write to OCM
    ; Set EccCheckDsbl high before restoring data
    LDR     r3, =OCMSlice1ControlReg
    LDR     r4, =OCMEccCheckDsblSet
    STR     r4,[r3]
    ; Restore data
    STM     r2, {r10-r11}
    MCR     p15, 0, r2, c7, c14, 1          ; Data cache flush and invalidate to write to OCM
    ; Clear EccCheckDsbl
    LDR     r4, =OCMEccCheckDsblClr
    STR     r4, [r3]

    ; Clear the DED_SlvErDis bit for Slice1
    LDR     r0, =OCMSlice1Mode
    LDR     r1, =DED_SlvErDisClear
    STR     r1, [r0]   ;Clear the DEC-ECC generated SLVERR on the AXI

    B       END_OF_FORCE_ECC_TEST

SKIP_FORCE_ECC_TEST
    BLX     bootInfoSetForcedEccTestSkipped

END_OF_FORCE_ECC_TEST

  ENDIF ; :DEF:ENABLE_ECC_TEST

;---------------------------------------------------------------
; Loading the image to RAM and further startup if needed.
;---------------------------------------------------------------
    ; *** Note: R12 MUST contain the address of the header for the running firmware
    ; Control will come here in two ways:
    ; First, from FMC after FMC has copied the code to RAM at 0x700000.
    ; Second, directly from IBR or FMC in recovery mode where flash is searched and image boots from flash.
    ; In the second case, the code needs to be copied from flash to RAM (0x700000).
    ; The following code is trying to figure out if the copy to OCM needed or not.
    ; Algorithm:
    ;       1. Store PC in R2 and get the FLASH_BASE (R4) linker variable as Flash base address.
    ;       2. Check if PC points to Flash address or RAM address.
    ;       3. If PC is less than Flash address, code is running from RAM then no need to copy.
    ;       4. Otherwise, get the FLASH_CODE_BASE (R4) linker variable as the destination address (always RAM).
    ;       5. Get the current running FW header (from BOOT_INFO linker variable) in R12 as the source address (always FLASH for recovery mode).
    ;       6. Copy from source to destination for a size of Image Size.

    MOV    R2, R15                                  ; Save PC
    FLASH_LOADER_ENTRY FLASH_BASE                   ; Copies FLASH_BASE(0x10000000) to R4 register.
    CMP    R2, R4                                   ; Compare PC and Flash base address
    BLT    skipFlashToRamCopy                       ; The code is running from RAM, skip the ECC test

    FLASH_LOADER_ENTRY FLASH_CODE_BASE              ; Copies FLASH_CODE_BASE(0x700000) to R4 register.
    BOOT_INFO_ADDR BOOT_INFO                        ; Copies BOOT_INFO base address (linker variable) to R11 register.
    LDR     R12, [R11, #ActiveFwHeaderOffset]       ; Load address of current running FW loader to R12.
    CMP     R4, R12                                 ; Compare source and destination addresses.
    BEQ     skipFlashToRamCopy                      ; If same, IBR already copied Skip the copy.

    ; Before copying to OCM, make sure OCM init by the HW is complete.
    BL      WaitForOcmScrub

    MOV     R0, R4                                  ; Copy destination address to R0
    MOV     R1, R12                                 ; Copy source address to R1
    LDR     R2, [R1, #HdrFwImageSizeOffset]         ; Size in bytes
    BL      armPicMemCopy

    ; ZI section should be taken care by the above HW OCM init.
skipFlashToRamCopy

    ; armPicCleanInvalidateCache is pic function created at armCommon.s
    ; bootloader should only use this pic function to clean&invalidate cache during boot
    BL      armPicCleanInvalidateCache    ; Clean & Invalidate D-cache and Invalidate I-cache
                                          ; since we loaded code into RAM

    BL      armRelocateVectorTable        ; Relocate the vector table to our copy in low memory

;----------------------------------------------------------------
; Branch to main C code entry point
; This should always use 'Branch with Link' to ensure code can return
; to this point.
;----------------------------------------------------------------
    BL      main                          ; Startup the 'C' code

;----------------------------------------------------------------
; Being here means FW Loader needs to branch back to the caller.
; Restore the stack pointer and required registers to give the
; control back to the caller.
;----------------------------------------------------------------
    LDR     R9, =gCallerSpRestore
    LDR     SP, [R9, #ExecPointCallerSpOffset]
    LDMFD   SP!, {R0-R12, R14}
    BX      LR                            ; Return to the caller
; end of _fwLoaderEntry


; Copy Image function
; R0 - Number of DWord to copy - modified
; R1 - Destination Address - modified
; R2 - Source Address - modified
; R3 - Temporary register used by function
copyImageDword FUNCTION

    MOVS    r3, r0, LSR #3  ;/* divide dword count by 8 */
    BEQ     copywords       ;/* if less than 8, go to slow copier */

    PUSH    {r4-r11}        ;/* save registers used for copying */
octoloop1
    LDM r2!, {r4-r11}       ;/* load up 8 registers (32 bytes) */
    STM r1!, {r4-r11}       ;/* store 8 registers in one shot */
    SUBS    r3, r3, #1      ;/* decrement the number of copies */
    BNE     octoloop1       ;/* if the count is >0, keep going */

    POP     {r4-r11}        ;/* restore registers used for copy */

copywords                   ;/* copy dwords one at a time */
    ANDS    r0, r0, #7      ;/* calculate the number of dwords left */
    BEQ     copyImageDwordExit  ;/* if zero, then we're done */

wordcopy
    LDR     r3, [r2], #4    ;/* load one dword and postincrement the src addr */
    STR     r3, [r1], #4    ;/* store one dword and postincrement the dst addr */
    SUBS    r0, r0, #1      ;/* decrement the count */
    BNE     wordcopy        ;/* if the count is >0, keep going */

copyImageDwordExit
    BX      LR              ;/* return */

    ENDFUNC

; Comp Image function
; R0 - Number of DWord to copy - modified
; R1 - Destination Address - modified
; R2 - Source Address - modified
; R3, R4 - Temporary register used by function
compImageDword FUNCTION
    CMP     R0, #0
    BEQ     compImageDwordExit
    LDMIA   R2!, {R3}
    LDMIA   R1!, {R4}
    CMP     R3,R4
    BNE     compImageMismatch
    SUBS    R0, R0, #1
    BNE     compImageDword  ; Loop till zero
compImageDwordExit
    BX      LR

compImageMismatch
    b compImageMismatch

    ENDFUNC

; Function to write a given pattern to the memory.
;
; R0 - Starting Address
; R1 - Dword Count
; R2 - Pattern
; R3-R11 - Temporary registers used by function
;
; Note: The function directly uses scratch registers and
; hence caller should push them on stack if the stack is set up.
;
WritePattern FUNCTION
    MOVS    r3, r1, LSR #3 ;divide dword count by 8
    BEQ     CHKWORDS       ;if less than 8, do one at a time

    MOV     r4, r2      ;initialize the registers that will be used to
    MOV     r5, r2      ;do the further writing
    MOV     r6, r2
    MOV     r7, r2
    MOV     r8, r2
    MOV     r9, r2
    MOV     r10, r2
    MOV     r11, r2
OCTLOOP
    STMIA r0!, {r4-r11} ;Write 8 dwords at once
    SUBS    r3, r3, #1  ;decrement the 8 dword count
    BNE     OCTLOOP     ;if count is >0, keep going

CHKWORDS                ;write one dword at a time
    ANDS    r1, r1, #7  ;just do the leftover ones
    BEQ     WRITEPATTERN_RETURN  ;if count 0, then we're done

WRITEWORDS
    STR     r2, [r0], #4  ;store the pattern and postincrement the dest ptr
    SUBS    r1, r1, #1    ;decrement the count of dwords
    BNE     WRITEWORDS    ;if the count is >0, then keep going

WRITEPATTERN_RETURN
    BX      LR          ; Return

    ENDFUNC


; Function to compare a given pattern to the memory.
;
; R0 - Starting Address
; R1 - Dword Count
; R2 - Pattern
; R3 - Temporary registers used by function
;
; Note: If the comparison fails, the function will loop at
;       WHILELOOP label and will not return.
;
ComparePattern FUNCTION

COMPAREWORDS
    LDR     r3, [r0], #4  ;/* load the pattern and postincrement the dest ptr */
    CMP     r3, r2
    BNE     MISCOMPARE
    SUBS    r1, r1, #1    ;/* decrement the count of dwords */
    BNE     COMPAREWORDS  ;/* if the count is >0, then keep going */
    BX      LR            ; Return

MISCOMPARE
    ; We have a pattern miscompare

    MOV     r0 , #FaultCodeMiscompare
    BLX     bootInfoSaveOCMMemoyTest

WHILELOOP
    B       WHILELOOP       ; spin in this loop forever

    ENDFUNC

; Function to wait for ocm scrub that is started by HW.
;
;  args  None
;This function is a passthrough for second core
WaitForOcmScrub FUNCTION
    MRC     p15, 0, r0, c0, c0, 5 ;read MPIDR
    AND     r0,r0,#ARM_CP15_MPIDR_AF0_CPUID
    CMP     r0,#0                   ; is it processor 0?
    BNE     NotCpu0_2 ; OCM already initialized, don't mess with it

    ; Now check/wait for OCM init by the HW to be complete.

    ;Wait for bank 0 to be done
    LDR     r0,=ATLAS2_OCM_REGS_MEM_INIT_STAT0
zero_ocm0
    LDR     r1,[R0,#0]
    AND     r1,#OCM_REGS_MEM_INIT_PROG_MASK
    CMP     r1,#OCM_REGS_MEM_INIT_CMPLT
    BNE     zero_ocm0

    ; Wait for bank 1 to be done
    LDR     r0,=ATLAS2_OCM_REGS_MEM_INIT_STAT1
zero_ocm1
    LDR     r1,[R0,#0]
    AND     r1,#OCM_REGS_MEM_INIT_PROG_MASK
    CMP     r1,#OCM_REGS_MEM_INIT_CMPLT
    BNE     zero_ocm1
NotCpu0_2
    BX      LR
    ENDFUNC



    if :DEF:ENABLE_ECC_TEST
;This function forces single and double bit ECC errors in to the SRAM.
;
;r0 Address of OCMR Control Status register
;r1 Location for data write (SingleBitError)
;r2 Location for data write (DoubleBitError)
;r3 Location of OCM Slice Mode (DED_SlvErDis)
;r4 r5 r6 Scratch.

ForceEccErrors      FUNCTION

    ;Assume currently No errors

    ;-------------------------------------
    ;Single bit error
    ;-------------------------------------
    ; Set SEC bit for data write corruption
    LDR     r4, =OCMCntrlRegEnSEC
    STR     r4, [R0]   ; OCM Slice 0 Control register

    ;Write the data
    STM     r1,{r5-r6}
    MCR     p15, 0, r1, c7, c14, 1          ; Data cache flush and invalidate to write to OCM
    ;Ensure that all pending writes are executed
    DSB

    ;Read SEC injected location to trigger errors
    LDM     r1,{r5-r6}
    ;Make sure the read has completed
    DSB

    ;-------------------------------------
    ;Double bit error
    ;-------------------------------------
    ; Set DED bit for data write corruption

    LDR     r1, =OCMDED_SlvErDis
    STR     r1, [r3]   ;disable the DEC-ECC generated SLVERR on the AXI

    LDR     r1, =OCMCntrlRegEnDED
    STR     r1, [r0]   ; OCM Slice 0 Control register

    ;Write the data
    STM     r2,{r5-r6}
    MCR     p15, 0, r2, c7, c14, 1          ; Data cache flush and invalidate to write to OCM
    ;Ensure that all pending writes are executed
    DSB

    ;Read DED injected location to trigger errors
    LDM     r2,{r5-r6}
    ;Make sure the read has completed
    DSB

    BX      lr
    ENDFUNC
    endif ; :DEF:ENABLE_ECC_TEST

    END

