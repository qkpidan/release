;***************************************************************************
;*                                                                         *
;*  (c) 2021-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
;*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
;*                                                                         *
;***************************************************************************
;*           Name:  commonDefs.s
;*          Title:  Assembler Definitions
;*     Programmer:  Venkatesh Paulsamy
;*  Creation Date:  November 02, 2020
;*
;*  Version History
;*  ---------------
;*
;*  Date      Who   Description
;*  --------  ---   -------------------------------------------------------
;*  11/14/22  JA    DCSG01335158: Added CHECK_CPU_AND_SET_CHECKPOINT and
;*                                BOOT_INFO_ADDR macro
;*  10/12/22  JA    DCSG01335161: Add 2 new ASM macro as armMemCopyMacro and
;*                                armFlushAndInvalidateCachesMacro to wrap
;*                                different function for PIC and NON_PIC object
;*  10/13/21  LT    DCSG01003709: Add ASM Macro armCleanInvalidateCacheMacro to wrap
;*                                different function for PIC and NON_PIC object
;*  04/18/21  CA    DCSG00966219: Added 128K offset tothe OCM slice register base.
;*  04/14/21  CA    DCSG00904892: Add bootloader checkpoint in the test mux and HW
;*                                OCM init definitions
;*  11/02/20  VP    DCSG00324014: Initial version
;*
;* Description
;* ------------
;*  This file contains common ARM assembler defines used by other modules
;*-------------------------------------------------------------------------
;*

    IF :DEF: PIC_CODE
    EXTERN  armPicCleanInvalidateCache
    EXTERN  armPicMemCopy
    EXTERN  armPicFlushAndInvalidateCaches
    ELSE
    EXTERN  armCleanInvalidateCache
    EXTERN  armMemCopy
    EXTERN  armFlushAndInvalidateCaches
    ENDIF

; Standard definitions of mode bits and interrupt (I & F) flags in PSRs
USR_MODE        EQU     0x10
FIQ_MODE        EQU     0x11
IRQ_MODE        EQU     0x12
SVC_MODE        EQU     0x13
ABORT_MODE      EQU     0x17
UNDEF_MODE      EQU     0x1B
SYS_MODE        EQU     0x1F    ; Disable IRQ/FIQ SYS mode

IRQ_DISABLE     EQU     0x80    ; When I bit is set, IRQ is disabled
FIQ_DISABLE     EQU     0x40    ; When F bit is set, FIQ is disabled

; ARM Main ID Register
ARM_CP15_MIDR_PARTNUM_MASK  EQU     (0x0000FFF0)
ARM_CP15_MIDR_PARTNUM_A15   EQU     (0x0000C0F0)
ARM_CP15_MPIDR_AF1_CID      EQU     (0x0000FF00)
ARM_CP15_MPIDR_AF0_CPUID    EQU     (0x000000FF)

; CCR registers
ATLAS2_CCR_REGS_EA_BASE     EQU     0xFFF00000

; General Purpose Timers (GPT) Registers
GPT1_REG_BASE               EQU     0x2A0A0000
GPT2_REG_BASE               EQU     0x2A0B0000

GPT1_TIMER1                 EQU     0x0
GPT1_TIMER1_PRESCALAR       EQU     0x4
GPT1_TIMER1_CONTROL         EQU     0x8
GPT1_TIMER2                 EQU     0xC
GPT1_TIMER2_PRESCALAR       EQU     0x10
GPT1_TIMER2_CONTROL         EQU     0x14

PreScaler                   EQU     200             ; 200 -- 1 usec count

;
; TestMux Scratch registers used for checkpointing/timing of the Bootloader.  Scratch Low is for Core0
; and Scratch High is for Core1
ATLAS2_CCR_TMUX_SCRATCH_HIGH_ADDR  EQU (ATLAS2_CCR_REGS_EA_BASE + 0x000A14)  ; TestMux Scratch High
ATLAS2_CCR_TMUX_SCRATCH_LOW_ADDR   EQU (ATLAS2_CCR_REGS_EA_BASE + 0x000A18)  ; TestMux Scratch Low

; OCM registers
ATLAS2_OCM_SLICE_REGS_BASE_ADDRESS EQU (0x64900000+0x00020000)
ATLAS2_OCM_SLICE_REGS_SIZE         EQU (0x00020000)            ; 128-KB

ATLAS2_OCM_REGS_MEM_INIT_STAT0     EQU (ATLAS2_OCM_SLICE_REGS_BASE_ADDRESS + 0x04)
ATLAS2_OCM_REGS_MEM_INIT_STAT1     EQU (ATLAS2_OCM_SLICE_REGS_BASE_ADDRESS + 0x04 + (ATLAS2_OCM_SLICE_REGS_SIZE * 1))
OCM_REGS_MEM_INIT_PROG_MASK        EQU (0x7)
OCM_REGS_MEM_INIT_CMPLT            EQU (0x00000004)

    ; -------------------- ARMASM Macros --------------------------
    ; Generic macro to wrap the cache clean and invalidate function
    MACRO
    armCleanInvalidateCacheMacro
    IF :DEF: PIC_CODE
    BL armPicCleanInvalidateCache
    ELSE
    BL armCleanInvalidateCache
    ENDIF
    MEND

    ; Generic macro for mem copy function
    MACRO
    armMemCopyMacro
    IF :DEF: PIC_CODE
    BL armPicMemCopy
    ELSE
    BL ArmMemCopy
    ENDIF
    MEND

    ; Generic macro for Flusing and invalidate cache
    MACRO
    armFlushAndInvalidateCachesMacro
    IF :DEF: PIC_CODE
    BL armPicFlushAndInvalidateCaches
    ELSE
    BL armFlushAndInvalidateCaches
    ENDIF
    MEND


    ; If you require a $ that you don't want to be
    ; substituted then use $$. It is converted to single $.
    ; i.e. $$$$ converted to $$.
    ;
    ; Variable Substitution doesn't occur within vertical bars,
    ; If you want substitution then use double quotes.
    ; i.e. Use "|$A|" instead of |$A|.
    ;--------------------------------------------------------------

    MACRO
    CHECK_CPU_AND_SET_CHECKPOINT $value
        MOV     R3, #$value
        MRC     p15, 0, R0, c0, c0, 0       ; Read main ID register MIDR
        MOV     R1, #ARM_CP15_MIDR_PARTNUM_MASK
        AND     R0, R0, R1
        MOV     R1, #ARM_CP15_MIDR_PARTNUM_A15
        CMP     R0, R1
        BNE     NotMyProcessor              ; DON'T execute on other A-series processors

        ; Now check to see if we are on the correct processor / cluster
        MRC     p15, 0, R0, c0, c0, 5       ; Read MPIDR
        AND     R0, R0, #ARM_CP15_MPIDR_AF1_CID
        CMP     R0, #0                      ; Is it cluster 0?
        BEQ     IsMyProcessor               ; If MULTI_CORE, is it cluster 0?  If !MULTI_CORE, is it the right CPU type?

        ; Incorrect processor core. Place core in sleep
NotMyProcessor

        WFI     ; Put the ARM to sleep. Execution will halt here

        ; Just in case execution did try to continue, branch back to NotMyProcessor
        B       NotMyProcessor

IsMyProcessor
        MRC     p15, 0, R0, c0, c0, 5       ; Read MPIDR
        AND     R0, R0, #ARM_CP15_MPIDR_AF0_CPUID
        CMP     R0, #0                       ; Is it processor 0?
        BEQ     Cpu0

        ; Set Checkpoint for Core1
        LDR     R1, =ATLAS2_CCR_TMUX_SCRATCH_HIGH_ADDR
        LDR     R2, [R1,#0]
        AND     R2, R2, #&80000000             ; Mask off the bits
        EOR     R2, R2, #&80000000             ; Flip bit 31
        ORR     R2, R2, R3
        STR     R2, [R1,#0]
        DSB
        BL      Done                        ; Update done

Cpu0
        ; Set Checkpoint for Core0
        LDR     R1, =ATLAS2_CCR_TMUX_SCRATCH_LOW_ADDR
        LDR     R2, [R1,#0]
        AND     R2, R2, #&80000000             ; Mask off the bits
        EOR     R2, R2, #&80000000             ; Flip bit 31
        ORR     R2, R2, R3
        STR     R2, [R1,#0]
        DSB

Done

    MEND

    MACRO
    START_TIMER $timer
; The following code is to check and setup timer2 to time boot
; The timer may have been started by SBR settings so check and snapshot
; elapsed time so far, otherwise start timer.
    ; *** Note R11 MUST be protected as it is holds the elapsed time to be passed
    ;     to the call to bootInfoSaveElapsedBootTime
        LDR     r0, =GPT1_REG_BASE
        LDR     r11, [r0,#GPT1_TIMER$timer]   ; Read current value
        CMP     r11, #0                       ; Check whether timer is running
        BNE     SKIP_START_TIMER

; Set Prescaler
        MOV     r1, #PreScaler
        STR     r1, [r0,#GPT1_TIMER$timer._PRESCALAR]   ; Timer prescaler
;
; Set initial count
        MOV     r1, #1
        STR     r1,[r0,#GPT1_TIMER$timer]  ; Timer current value
;
; Start Timer
        MOV     r1, #0x8         ; Start / count-up / no trigger
        STR     r1, [r0,#GPT1_TIMER$timer._CONTROL]
;
; End of code code to start timer

SKIP_START_TIMER

    MEND

    ; Generic macro for instruction setup
    MACRO                           ; Start of a macro.
    SETUP_CODE $ARG1, $ARG2, $ARG3  ; Macro name and its parameters.
    $ARG1    $ARG2, $ARG3           ; Code.
    MEND                            ; End of a macro.

    ; Generic macro for instruction setup
    MACRO                           ; Start of a macro.
    SETUP_CODE4 $ARG1, $ARG2, $ARG3, $ARG4  ; Macro name and its parameters.
    $ARG1    $ARG2, $ARG3, $ARG4            ; Code.
    MEND                            ; End of a macro.

    ; Macro for setting up the stack for exception modes.
    ; Mode: IRQ_STACK, FIQ_STACK, UNDEF_STACK, ABORT_STACK, SYS_STACK,
    ;       SVC_STACK.
    MACRO
    SETUP_STACK $Mode
    SETUP_CODE LDR, SP, "=|Image$$$$$Mode$$$$ZI$$$$Limit|"
    MEND

    ; Macro for Flash loader entry.
    MACRO
    FLASH_LOADER_ENTRY $ADDR
    SETUP_CODE LDR, R4, "=|Load$$$$$ADDR$$$$Base|"
    MEND

    ; Macro for RAM loader entry to start of RAM code image in flash.
    ; Uses R4 and R5.  Also references R12 which is required to be
    ; the address of the bootloader header (image start address).
    MACRO
    RAM_LOADER_ENTRY $ADDR
    SETUP_CODE LDR, R4, "=|Load$$$$FLASH_CODE_BASE$$$$Base|" ; Get absolute base
    SETUP_CODE LDR, R5, "=|Load$$$$$ADDR$$$$Base|"  ; Get absolute section base
    SETUP_CODE4 SUB, R5, R5, R4                     ; Compute offset to image in R5
    SETUP_CODE4 ADD, R5, R5, R12                    ; Add runtime base in R12 to offset
    ; R5 now has the starting flash load address
    MEND

    ; Macro for RAM code and RAM data length
    MACRO
    RAM_LENGTH $ADDR
    SETUP_CODE LDR, R5, "=|Image$$$$$ADDR$$$$Length|"
    MEND

    ; Macro for RAM code and RAM data address
    MACRO
    RAM_BASE $ADDR
    SETUP_CODE LDR, R1, "=|Image$$$$$ADDR$$$$Base|"
    MEND

    ; Macro for ZI data
    MACRO
    RAM_ZI_AREA $ADDR
    SETUP_CODE LDR, R0, "=|Image$$$$$ADDR$$$$Base|"
    SETUP_CODE LDR, R1, "=|Image$$$$$ADDR$$$$ZI$$$$Length|"
    MEND

    ; Macro to check for core 1
    MACRO
    CHECK_CPU1_AND_BRANCH  $dest, $cmpreg
    MRC     p15, 0, $cmpreg, c0, c0, 5      ; read MPIDR
    TST     $cmpreg, #0xff
    BNE     $dest
    MEND

    ; Macro for storing BOOT_INFO section base address
    MACRO
    BOOT_INFO_ADDR $ADDR
    SETUP_CODE LDR, R11, "=|Image$$$$$ADDR$$$$Base|"
    MEND

    END
