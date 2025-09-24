;************************************************************************
;*                                                                      *
;*  (c) 2008-2021 Broadcom. All Rights Reserved. Broadcom Confidential. *
;*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.*
;*                                                                      *
;************************************************************************
;*           Name:  armInit.s
;*          Title:  Arm Initialization
;*     Programmer:  Harold Johnson
;*  Creation Date:  October 28, 2020
;*
;*  Version History
;*  ---------------
;*
;*  Date      Who   Description
;*  --------  ---   ----------------------------------------------------
;*  08/13/21  LT    DCSG01003709: Add armDisAlignmentCheck function to disable
;*                  alignment check at SDK FW
;*  03/23/21  VP    Add routine for D-Cache Clean & Invalidate by set/way
;*  10/28/20  VP    Common A15 init routines for loader + FW
;*
;*
;* Description
;* ------------
;* Initialize the cache and MMU functions.
;*
;*----------------------------------------------------------------------
;*


Region_1M         EQU 2_10011
Region_2M         EQU 2_10100
Region_16M        EQU 2_10111
Region_128M       EQU 2_11010
Region_256M       EQU 2_11011
Region_512M       EQU 2_11100
Region_Enable     EQU 2_1
Full_Access       EQU 2_011
No_Access         EQU 2_000
                              ; /* TEX S C B bits */
Normal_Shared     EQU 0x06    ; /* 000 1 1 0      */
Normal_nShared    EQU 0x02    ; /* 000 0 1 0      */
Normal_NC_Shared  EQU 0x0c    ; /* 001 1 0 0      */
Device_nShared    EQU 0x10    ; /* 010 0 0 0      */
StronglyOrdered   EQU 0x00    ; /* 000 0 0 0      */

; CP15 Auxiliary Control Register
ARM_CTRL_ACTLR_EN_INV_BTB                 EQU (0x00000001)    ; 1: ICIALLU cleans Branch Target Buffer 0: (reset) disables BTB cleaning
ARM_CTRL_ACTLR_SMP                        EQU (0x00000040)    ; Must be 1
ARM_CTRL_ACTLR_NON_CACHE_STREAM_ENHANCE   EQU (0x01000000)    ; 1: Enables higher performance non-cacheable load forwarding 0: doesn't reset
ARM_CTRL_ACTLR_SNOOP_DLY_EXCLUSIVE_HAND   EQU (0x80000000)    ; 1: Modifies exclusive handling of snoop requests 0: Normal (reset) */

ARM_CP15_L2ACTLR_DIS_DVM_CMO_MSG          EQU (0x00000100)
ARM_CP15_L2ACTLR_EN_CPU_WFI_RETEN         EQU (0x00008000)
ARM_CP15_L2ACTLR_DIS_MULT_EVICTS          EQU (0x00001000)

ARM_CP15_L2CTLR_L2_ECCPAR_EN              EQU (0x00200000)    ; ECC parity enable for L1 and L2.


; Initial value for DFAR and IFAR (bad address)
BOOTLOAD_DEFAULT_FAR_VALUE                EQU (0xDEADBEEF)
; Initial value for DFSR and IFSR (no error)
BOOTLOAD_DEFAULT_FSR_VALUE                EQU (0x00000000)


; CP15 System Control Register (SCLTR) at c1
ARM_MCR_SCTLR_I                           EQU (1 << 12)
ARM_MCR_SCTLR_Z                           EQU (1 << 11)
ARM_MCR_SCTLR_V                           EQU (1 << 13)
ARM_MCR_SCTLR_C                           EQU (1 << 2)
ARM_MCR_SCTLR_A                           EQU (1 << 1)

ARM_SCTLR_VIZCA_MASK                      EQU (0x00003806)

    IMPORT  __vectors

    EXPORT  armDisAlignmentCheck
    EXPORT  armDisableCacheAndMMU
    EXPORT  armInvalidateTLB
    EXPORT  armInvalidateCache
    EXPORT  armRelocateVectorTable
    EXPORT  armPrepareForEnableCacheAndMMU
    EXPORT  armDisableLoopBuffer

    AREA |.pic|, CODE, READONLY


;==================================================================
; Invalidate Data and Instruction Caches for all levels
;==================================================================
;
; Uses R0-R5, R7, R9-R11
;
armInvalidateCache FUNCTION
        ; Invalidate L1 Instruction Cache

        MRC     p15, 1, r0, c0, c0, 1      ; Read Cache Level ID Register (CLIDR)
        TST     r0, #0x3                   ; Harvard Cache?
        MOV     r0, #0                     ; SBZ
        MCRNE   p15, 0, r0, c7, c5, 0      ; ICIALLU - Invalidate instruction cache and flush branch target cache

        ; Invalidate Data/Unified Caches

        MRC     p15, 1, r0, c0, c0, 1      ; Read CLIDR
        ANDS    r3, r0, #0x07000000        ; Extract coherency level
        MOV     r3, r3, LSR #23            ; Total cache levels << 1
        BEQ     DcacheInvalidateFinished   ; If 0, no need to clean

        MOV     r10, #0                    ; Start clean at cache level 0 (current cache level << 1)
DcacheInvalidateLevels                     ; Iterates over Cache Levels
        ADD     r2, r10, r10, LSR #1       ; R2 holds cache "Set" position
        MOV     r1, r0, LSR r2             ; Bottom 3 bits are the Cache-type for this level
        AND     r1, r1, #7                 ; Isolate those lower 3 bits
        CMP     r1, #2
        BLT     DcacheInvalidateSkip       ; No cache or only instruction cache at this level

        MCR     p15, 2, r10, c0, c0, 0     ; Write the Cache Size selection register  (CSSELR)
        ISB                                ; ISB to sync the change to the CacheSizeID reg
        MRC     p15, 1, r1, c0, c0, 0      ; Reads current Cache Size ID register (CCSIDR)
        AND     r2, r1, #7                 ; Extract the line length field
        ADD     r2, r2, #4                 ; Add 4 for the line length offset (log2 16 bytes)
        MOV     r4, #0x3FF
        ANDS    r4, r4, r1, LSR #3         ; R4 is the max number on the way size (right aligned)
        CLZ     r5, r4                     ; R5 is the bit position of the way size increment
        MOV     r7, #0x7FFF
        ANDS    r7, r7, r1, LSR #13        ; R7 is the max number of the index size (right aligned)

DcacheInvalidateSets
        MOV     r9, r4                     ; R9 working copy of the max way size (right aligned)

DcacheInvalidateWays
        ORR     r11, r10, r9, LSL r5       ; Factor in the Way number and cache number into R11
        ORR     r11, r11, r7, LSL r2       ; Factor in the Set number
        MCR     p15, 0, r11, c7, c6, 2     ; Data cache Invalidate by Set/Way
        SUBS    r9, r9, #1                 ; Decrement the Way number
        BGE     DcacheInvalidateWays
        SUBS    r7, r7, #1                 ; Decrement the Set number
        BGE     DcacheInvalidateSets
DcacheInvalidateSkip
        ADD     r10, r10, #2               ; Increment the cache number
        CMP     r3, r10
        BGT     DcacheInvalidateLevels

        DSB                                 ; Synchronize data access with the changes to CP15 Cache Maintenance
        ISB                                 ; Instruction Cache Barrier

DcacheInvalidateFinished
        BX      lr                          ; Function return

        ENDFUNC

;==================================================================
; Disable Data Alignment check to allow unaligned data access for
; the Cortex Family, as MPI/SES interface access requires unaligned data 
; access
;==================================================================
;
; Uses R0
;
armDisAlignmentCheck   FUNCTION
        MRC     p15, 0, r0, c1, c0, 0       ; Read System Control Register
        BIC     r0, r0, #ARM_MCR_SCTLR_A    ; Clear A bit to disable strict alignment fault checking
        MCR     p15, 0, r0, c1, c0, 0       ; Write CP15 System Control register (SCTLR)
        BX      lr                          ; Function return

        ENDFUNC

;==================================================================
; Invalidate Data and Instruction TLBs and branch predictor
; This does not need to be done from a cold reset
;==================================================================
;
; Uses R0
;
armInvalidateTLB   FUNCTION
        MOV     r0,#0
        MCR     p15, 0, r0, c8, c7, 0      ; I-TLB and D-TLB invalidation TLBIALL, invalidate unified TLB

; clean the instruction cache and enable it before the MMU is initialized in order to speed up boot
        MOV     r0, #0
        MCR     p15, 0, r0, c7, c5, 6      ; BPIALL - Invalidate entire branch predictor array
        MCR     p15, 0, r0, c7, c5, 0      ; ICIALLU - Invalidate instruction cache and flush branch target cache
        DSB
        MRC     p15, 0, r0, c1, c0, 0      ; Read CP15 System Control register (SCTLR)
        ORR     r0, r0, #ARM_MCR_SCTLR_I   ; Set I bit to enable I Cache
        ORR     r0, r0, #ARM_MCR_SCTLR_Z   ; Set Z bit to enable branch prediction
        BIC     r0, r0, #ARM_MCR_SCTLR_V   ; Clear V bit  (use VBAR, reset to zero)
        BIC     r0, r0, #ARM_MCR_SCTLR_C   ; Clear C bit to disable D Cache
        BIC     r0, r0, #ARM_MCR_SCTLR_A   ; Clear A bit to disable strict alignment fault checking
        ;LDR     r1, =#ARM_SCTLR_VIZCA_MASK
        ;BIC     r0, r0, r1                 ; Clear V, I, Z, C and A bits
        MCR     p15, 0, r0, c1, c0, 0      ; Write CP15 System Control register (SCTLR)

        ISB                                ; We may have en/disabled the caches, so issue this instruction per ARM TRM.
        BX      lr                          ; Function return

        ENDFUNC

;==================================================================
; Disable caches, MMU and branch prediction
; This does not need to be done from a cold reset
;==================================================================
;
; Uses R0
;
armDisableCacheAndMMU   FUNCTION
    MRC     p15, 0, r0, c1, c0, 0       ; Read System Control Register
    BIC     r0, r0, #(0x1 << 12)        ; Clear I bit 12 to disable I Cache
    BIC     r0, r0, #(0x1 <<  2)        ; Clear C bit  2 to disable D Cache
    BIC     r0, r0, #(0x1 << 13)        ; NEW - Clear V bit (use VBAR, reset to zero) Vectors Bit - 0: Vectors at 0x00000000 1: Vectors at 0xFFFF0000 - defined in armMmu.h
    BIC     r0, r0, #0x1                ; Clear M bit  0 to disable MMU
    BIC     r0, r0, #(0x1 << 11)        ; Clear Z bit 11 to disable branch prediction
;   MPI/SES interface access requires unaligend access. Do not enable strict alignment fault check, i.e  A bit to 1
    MCR     p15, 0, r0, c1, c0, 0       ; Write System Control Register
    ISB                                 ; Ensure subsequent insts execute wrt new MMU settings

    BX      lr                          ; Function return

    ENDFUNC


;===================================================================
; ACTLR.SMP bit always needs to be set before enabling the caches and MMU,
; or performing any cache and TLB maintenance operations
; In the Cortex-A15 processor, the L1 data cache and L2 cache are always coherent,
; for shared or non-shared data, regardless of the value of the SMP bit.
; If ACTLR.SMP is not set the behavior is UNPREDICTABLE.
;===================================================================
;
; Uses R0
;
armPrepareForEnableCacheAndMMU FUNCTION
        MRC     p15, 0, r0, c1, c0, 1                     ; Read CP15 ACTLR
        ORR     r0, r0, #ARM_CTRL_ACTLR_EN_INV_BTB        ; enable ICIALLU clear of BTB (zero at reset)
        ORR     r0, r0, #ARM_CTRL_ACTLR_SMP               ; Set ACTLR.SMP bit (zero at reset)

        ; Additional settings recommended by architecture team
        ORR     r0, r0, #ARM_CTRL_ACTLR_NON_CACHE_STREAM_ENHANCE  ; zero at reset
        BIC     r0, r0, #ARM_CTRL_ACTLR_SNOOP_DLY_EXCLUSIVE_HAND  ; zero at reset
        MCR     p15, 0, r0, c1, c0, 1                             ; Write CP15 ACTLR

        ; Additional settings recommended by architecture team
        ; Read L2 Auxiliary Control Register
        MRC     p15, 1, r0, c15, c0, 0
        ORR     r0, r0, #ARM_CP15_L2ACTLR_DIS_DVM_CMO_MSG
        ORR     r0, r0, #ARM_CP15_L2ACTLR_EN_CPU_WFI_RETEN
        ORR     r0, r0, #ARM_CP15_L2ACTLR_DIS_MULT_EVICTS
        MCR     p15, 1, r0, c15, c0, 0

        ; Enable ECC on L1 & L2 caches
        MRC     p15, 1, r0, c9, c0, 2      ; Read L2 Control Register
        ORR     r0, r0, #(ARM_CP15_L2CTLR_L2_ECCPAR_EN)
        MCR     p15, 1, r0, c9, c0, 2      ; Write L2 Control Register

        BX      lr

        ENDFUNC

;==================================================================
; Relocate the vector table to low memory in OCM
; Note: Must be aligned to 32-byte boundary
;==================================================================
;
; Uses R0
;
armRelocateVectorTable   FUNCTION

        ; turn the v bit off (Relocate to vector table to low memory now that code is loaded)
        MRC     p15, 0, r0, c1, c0, 0       ; Read System Control Register
        BIC     r0, r0, #ARM_MCR_SCTLR_V    ;  Clear V bit for lo vectors at 0x00000000
        MCR     p15, 0, r0, c1, c0, 0       ; Write System Control Register

        LDR     R0,=__vectors                 ; Load the current location of Vectors table
        MCR     p15, 0, r0, c12, c0, 0      ; Write Non-secure Vector Base Address

        ; Write DFAR and IFAR to a known values to make it obvious there was a problem
        LDR     R0,=BOOTLOAD_DEFAULT_FAR_VALUE
        MCR     p15, 0, R0, c6, c0, 0
        MCR     p15, 0, R0, c6, c0, 2

        ; Clear error bits in IFSR and DFSR (retained during soft reset)
        MOV     R0, #BOOTLOAD_DEFAULT_FSR_VALUE
        MCR     p15, 0, R0, c5, c0, 1         ; IFSR
        MCR     p15, 0, R0, c5, c0, 0         ; DFSR

        BX      lr

        ENDFUNC


;==================================================================
;Disable loop-buffer on Cortex-A15 r0p0
;==================================================================
;
; Uses R0-R2, R5-R6
;
armDisableLoopBuffer FUNCTION
        MRC     p15, 0, r0, c0, c0, 0      ; Read main ID register MIDR
        MOV     r1, r0, lsr #4             ; Extract Primary Part Number
        MOV     r2, #0xFFF
        AND     r1, r1, r2
        MOV     r2, #0xC0F
        CMP     r1, r2                     ; Is this an A15?
        BNE     notA15r0p0                 ; Jump if not A15
        AND     r5, r0, #0x00f00000        ; Variant
        AND     r6, r0, #0x0000000f        ; Revision
        ORRS    r6, r6, r5                 ; Combine variant and revision
        BNE     notA15r0p0                 ; Jump if not r0p0
        MRC     p15, 0, r0, c1, c0, 1      ; Read Aux Ctrl Reg
        ORR     r0, r0, #(1 << 1)          ; Set bit 1 to Disable Loop Buffer
        MCR     p15, 0, r0, c1, c0, 1      ; Write Aux Ctrl Reg
        ISB
notA15r0p0
    BX      lr

    ENDFUNC

    END
