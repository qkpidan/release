;***************************************************************************
;*                                                                         *
;*  (c) 2018-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
;*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
;*                                                                         *
;***************************************************************************
;*           Name:  commonInit.s
;*          Title:  PCI4ARM Firmware common initialization 
;*     Programmer:  Kevin Mocklin
;*  Creation Date:  February 7, 2018
;*
;*  Version History
;*  ---------------
;*
;*  Date      Who   Description
;*  --------  ---   -------------------------------------------------------
;*  10/12/22  JA    DCSG01335161: Move lmArmMemCpy function to armCommon.s to
*                                 make it usable for both PIC and NON_PIC usage
;*  05/27/21  PS    DCSG00947122: Update OCM ECC test to clear Interrupt status
;*                  and scrub data  
;*  04/14/21  CA    DCSG00904892 : Add sbr signing and fw sbr index table to existing SBR
;*  12/18/20  PS    DCSG00420140: Updated OCM ECC for Atlas2
;*  11/12/20  VP    DCSG00324014: Updated for Atlas2
;*  02/21/19  PU    PEXSW-938: Clear ECC Error in CCR System Status and
;*                  do not disable ECC reporting for Atlas B0
;*  02/07/18  KAM   SCGCQ01593715: Initial version.
;*
;*
;* Description
;* ------------
;*  This file contains common functions for use by the loader and the main
;*  firmware in recovery mode.  These include ECC and OCM init and testing.
;*
;*-------------------------------------------------------------------------
;*

IMEMStart                   EQU     0x00000000
DWORDS_TO_MEMORY_TEST       EQU     0x100000 ; 4M RAM

PATTERN_00                  EQU     0x00000000

OCMSlice0ControlReg         EQU     0x64920080     ; OCM Slice 0 Control Register
OCMSlice1ControlReg         EQU     0x64940080     ; OCM Slice 1 Control Register

OCMSlice0Status             EQU     0x649200BC     ; OCM Slice 0 ECC Counters
OCMSlice1Status             EQU     0x649400BC     ; OCM Slice 1 ECC Counters

CCRSysErrStatusReg          EQU     0xFFF000A8      ; System Error Status Register

OCMSlice0IRQStatus		    EQU     0x6492000C      ; OCM Slice 0 IRQ Status Register
OCMSlice1IRQStatus		    EQU     0x6494000C      ; OCM Slice 1 IRQ Status Register
OCMIRQClear                 EQU     0xFFFFF321      ; Value wriiten to clear IRQ Status

; enable ECC, disable ECC reporting and clear any existing errors
OCMCntrlRegDisEccReporting       EQU  0x00000000

; enable ECC, enable ECC reporting and clear any existing errors
OCMCntrlRegEnEccReporting        EQU  0x00007000

; Clear System Error Status ECC Error - Bit 11
CCRSysErrStatusEccClear          EQU  0x00000800

ATLAS2_HW_CRAM_REGS_BASE_EA_ADDR       EQU (0x64900000)

OCM_SLICE_REGS_BASE_ADDRESS            EQU (ATLAS2_HW_CRAM_REGS_BASE_EA_ADDR + 0x00020000)
OCM_SLICE_REGS_SIZE                    EQU (0x00020000)            ; 128-KB

OCM_REGS_MEM_INIT_CTL0                 EQU (OCM_SLICE_REGS_BASE_ADDRESS + 0x00)
OCM_REGS_MEM_INIT_CTL1                 EQU (OCM_SLICE_REGS_BASE_ADDRESS + 0x00 + (OCM_SLICE_REGS_SIZE * 1))
OCM_REGS_MEM_INIT_REQ                  EQU (0x00000001)

    AREA        startup, CODE, READONLY
    CODE32

    EXPORT      disableECCReporting
    EXPORT      enableECCReporting
    EXPORT      initOCM
    EXPORT      initOCMHwAssist

; Disable ECC reporting and interrupts but leave ECC enabled.
; R0-R2 - Temporary registers used by function
disableECCReporting FUNCTION

; Enable ECC but disable reporting and interrupts.  clear any existing errors.
; We need ECC enabled but not reporting to be able to write to OCM and have the
; hardware generate the ECC syndromes needed for correct ECC operation.
    LDR     R0, =OCMSlice0ControlReg
    LDR     R1, =OCMCntrlRegDisEccReporting
    STR     R1, [R0]   ; OCM Slice 0 Control register		
    LDR     R0, =OCMSlice1ControlReg
    STR     R1, [R0]   ; OCM Slice 1 Control register

    LDR     R0, =OCMSlice0Status
    LDR     R1, [R0]   ; OCM Slice 0 Status/Counter clears on read

    LDR     R0, =OCMSlice1Status
    LDR     R1, [R0]   ; OCM Slice 1 Status/Counter clears on read
	
; Clear the IRQ status
    LDR     R0, =OCMSlice0IRQStatus
    LDR     R1, =OCMIRQClear
    STR     R1, [R0]
	
    LDR     R0, =OCMSlice1IRQStatus 
    STR     R1, [R0]

    BX      LR   ; return
    ENDFUNC


; Enable ECC reporting and interrupts
; R0-R1 - Temporary registers used by function
enableECCReporting FUNCTION
; Clear ECC Error in CCR System Error Status
    LDR     R0, =CCRSysErrStatusReg
    LDR     R1, =CCRSysErrStatusEccClear
    STR     R1, [R0]

; Enable ECC plus reporting.  clear any existing errors
    LDR     R0, =OCMSlice0ControlReg
    LDR     R1, =OCMCntrlRegEnEccReporting
    STR     R1, [R0]   ; OCM Slice 0 Control register
    LDR     R0, =OCMSlice1ControlReg
    STR     R1, [R0]   ; OCM Slice 1 Control register

    LDR     R0, =OCMSlice0Status
    LDR     R1, [R0]   ; OCM Slice 0 Status/Counter clears on read

    LDR     R0, =OCMSlice1Status
    LDR     R1, [R0]   ; OCM Slice 1 Status/Counter clears on read

    BX      LR   ; return
    ENDFUNC


; Function to initialize RAM by writing 0s.  ECC should be enabled
; but have reporting and interrupts disabled before calling this
; so that ECC symdomes can be generated by the hardware when we
; write zeros.
;
; R0 - Starting Address
; R1 - Dword Count
; R2 - Temporary register used by function
;
initOCM FUNCTION
    ; zero memory a dword at a time
    MOV     r2, #PATTERN_00
ZeroWord
    STR     R2, [R0], #4
    SUBS    R1, R1, #1
    BNE     ZeroWord

    BX      LR          ; Return

    ENDFUNC

; Start OCM ECC initialization using HW assist. 
; We will poll for completion later in this function.
; By doing a few things that don't require OCM rather than polling for completion
; immediately hopefully means less polling when later when we do wait for it to complete.
;
initOCMHwAssist FUNCTION
    LDR     r0,=OCM_REGS_MEM_INIT_CTL0
    LDR     r1,[r0,#0]
    ORR     r1,#OCM_REGS_MEM_INIT_REQ
    STR     r1,[r0,#0]

    LDR     r0,=OCM_REGS_MEM_INIT_CTL1
    LDR     r1,[r0,#0]
    ORR     r1,#OCM_REGS_MEM_INIT_REQ
    STR     r1,[r0,#0]

    BX      LR          ; Return
    ENDFUNC

    END

