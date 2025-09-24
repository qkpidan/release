;************************************************************************
;*                                                                      *
;*  (c) 2021-2024 Broadcom. All Rights Reserved. Broadcom Confidential. *
;*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.*
;*                                                                      *
;************************************************************************
;*           Name:  armCommon.s
;*          Title:  Arm Common code for PIC and NON_PIC code
;*     Programmer:  Long Tian
;*  Creation Date:  October 15, 2021
;*
;*  Version History
;*  ---------------
;*
;*  Date      Who   Description
;*  --------  ---   ----------------------------------------------------
;*  03/29/24  KB    DCSG01652496: Add functions to restore SP and jump to saved
;*                                LR
;*  10/12/22  JA    DCSG01335161: Added 2 new functions
;*  10/15/21  LT    DCSG01003709: Initial file to list the common function
;*                  for both PIC and NON_PIC code
;*
;*
;* Description
;* ------------
;* This file contains common functions for both PIC and NON_PIC code.
;*
;* Since these functions needs to be called by both PIC and NON_PIC
;* object and NON_PIC object cannot call PIC function directly, one need
;* to create two different object armCommon.o and armCommon.pio for both
;* PIC and NON_PIC object. Using it this way, FW could maintain one code at
;  armCommon.s to support both PIC and NON_PIC usage.
;*
;*----------------------------------------------------------------------

    IF :DEF: PIC_CODE
    EXPORT  armPicCleanInvalidateCache
    EXPORT  armPicMemCopy
    EXPORT  armPicFlushAndInvalidateCaches
    EXPORT  armPicRestoreSpAndJumptoLr
    EXPORT  armPicRestoreCpsrSpJumptoLr
    AREA |.pic|, CODE, READONLY         ; Name this block of code
    ELSE
    EXPORT  armCleanInvalidateCache
    EXPORT  armMemCopy
    EXPORT  armFlushAndInvalidateCaches
    EXPORT  armRestoreSpAndJumptoLr
    EXPORT  armRestoreCpsrSpJumptoLr
    AREA |.text|, CODE, READONLY        ; Name this block of code
    ENDIF

CPU_CACHE_LINE_SIZE         EQU 0x40


;==============================================================================
;  Summary   : Clean and Invalidate Data and Instruction Caches for all levels.
;              This must not be called after cold reset because indeterminate
;              state of valid bits on the cache-lines can cause unpleasant
;              results when cache is written back to memory due to CLEAN.
;
;  NOTES     : Uses R0-R5, R7, R9-R11
;
;              When this function is built as pic object, the function symbol
;              name will be armPicCleanInvalidateCache, for non-pic object,
;              the symbol name is armCleanInvalidateCache.
;              Since cache clean&invalidate function needs to be called by PIC
;              and NON_PIC object both and NON_PIC object cannot call PIC
;              function directly, meanwhile during SDK FW boot, PIC boot code
;              (From Flash) has to call PIC cache clean&invalidate function
;              even before image relocation is done. So we need to create two
;              different object armCommon.o and armCommon.pio for both PIC and
;              NON_PIC object. In other words, at PIC boot code, FW will call
;              armPicCleanInvalidateCache and later at SDK NON_PIC code, it
;              could call armCleanInvalidateCache if it needs to clean&invalidate
;              the whole cache line.
;==============================================================================
    IF :DEF: PIC_CODE
armPicCleanInvalidateCache   FUNCTION
    ELSE
armCleanInvalidateCache   FUNCTION
    ENDIF

        ; Invalidate L1 Instruction Cache

        MRC     p15, 1, r0, c0, c0, 1      ; Read Cache Level ID Register (CLIDR)
        TST     r0, #0x3                   ; Harvard Cache?
        MOV     r0, #0                     ; SBZ
        MCRNE   p15, 0, r0, c7, c5, 0      ; ICIALLU - Invalidate instruction cache and flush branch target cache

        ; Invalidate Data/Unified Caches

        MRC     p15, 1, r0, c0, c0, 1      ; Read CLIDR
        ANDS    r3, r0, #0x07000000        ; Extract coherency level
        MOV     r3, r3, LSR #23            ; Total cache levels << 1
        BEQ     Finished                   ; If 0, no need to clean

        MOV     r10, #0                    ; Start clean at cache level 0 (current cache level << 1)
Loop1                                      ; Loop1 iterates over Cache Levels
        ADD     r2, r10, r10, LSR #1       ; R2 holds cache "Set" position
        MOV     r1, r0, LSR r2             ; Bottom 3 bits are the Cache-type for this level
        AND     r1, r1, #7                 ; Isolate those lower 3 bits
        CMP     r1, #2
        BLT     Skip                       ; No cache or only instruction cache at this level

        MCR     p15, 2, r10, c0, c0, 0     ; Write the Cache Size selection register (CSSELR)
        ISB                                ; ISB to sync the change to the CacheSizeID reg
        MRC     p15, 1, r1, c0, c0, 0      ; Reads current Cache Size ID register (CCSIDR)
        AND     r2, r1, #7                 ; Extract the line length field
        ADD     r2, r2, #4                 ; Add 4 for the line length offset (log2 16 bytes)
        MOV     r4, #0x3FF
        ANDS    r4, r4, r1, LSR #3         ; R4 is the max number on the way size (right aligned)
        CLZ     r5, r4                     ; R5 is the bit position of the way size increment
        MOV     r7, #0x7FFF
        ANDS    r7, r7, r1, LSR #13        ; R7 is the max number of the index size (right aligned)

Loop2   MOV     r9, r4                     ; R9 working copy of the max way size (right aligned)

Loop3   ORR     r11, r10, r9, LSL r5       ; Factor in the Way number and cache number into R11
        ORR     r11, r11, r7, LSL r2       ; Factor in the Set number
        MCR     p15, 0, r11, c7, c14, 2    ; Data cache Clean and Invalidate by Set/Way
        SUBS    r9, r9, #1                 ; Decrement the Way number
        BGE     Loop3
        SUBS    r7, r7, #1                 ; Decrement the Set number
        BGE     Loop2
Skip    ADD     r10, r10, #2               ; Increment the cache number
        CMP     r3, r10
        BGT     Loop1

        DSB                                ; Synchronize data access with the changes to CP15 Cache Maintenance
        ISB                                ; Instruction Cache Barrier

Finished
        BX      lr                         ; Function return

        ENDFUNC


;==============================================================================
;  Summary   : Copy routine optimized for copying from flash.
;              Works best if caching is *not* enabled in the flash memory space.
;              Best for large copies since it destroys all the registers except R12.
;              This is ARM code to copy word-aligned data from one location to
;              another, patterned after memcpy.
;              void *__cdecl memcpy(void *_Dst,const void *_Src,size_t _Size)*
;              This one attempts to optimize flash copies by using as many
;              registers as possible with LDM/STM.
;
;  Inputs    : R0 - Destination Address
;              R1 - Source Address
;              R2 - Size in bytes
;
;  Outputs   : A pointer (not well defined by the standard)
;
;  NOTES     : When this function is built as pic object, the function symbol
;              name will be armPicMemCopy, for non-pic object, the symbol
;              name is armMemCopy.
;
;  Follows ARM AACPS, with following constraints:
;  r0-r3 - C parameters or scratch (may be trashed)
;  r4-r8 - Variable registers 1-5 (preserve)
;  r9    - Platform register (preserve)
;  r10-11- Variable registers 7-8 (preserve)
;  r12   - Intra-procedural call scratch register
;  r13   - Stack pointer
;  r14   - Link register
;  r15   - PC counter
;
;  Destroys all registers except R12
;==============================================================================
    IF :DEF: PIC_CODE
armPicMemCopy   FUNCTION
    ELSE
armMemCopy   FUNCTION
    ENDIF

        ; Push non-volatile registers used in this routine
        PUSH    {R4-R12, LR}
        MOVS    R9, R2
        MOVS    R11, R2
        BXEQ    LR

armMemCopyLoop
        SUBS    R9, R9, #0x20 ; 32 bytes at a time
        LDMIACS R1!, {R2,R3,R4,R5,R6,R7,R8,R10}
        STMIACS R0!, {R2,R3,R4,R5,R6,R7,R8,R10}
        BCS     armMemCopyLoop

        ; At this point there might be more to transfer, figure out how much
        ; R9 is something like 0xFFFFFFXX where X is 111vwxyz.  Shift vw into
        ; C and N, if "v" was set then copy 16 bytes more.
        LSLS    R2, R11, #28
        LDMIACS R1!, {R2,R3,R4,R5}
        STMIACS R0!, {R2,R3,R4,R5}

        ; If "n" was set then copy 8 bytes more
        LDMIAMI R1!, {R2,R3}
        STMIAMI R0!, {R2,R3}

        ; Shift xy into C and N, if "x" was set copy 4 bytes more
        LSLS    R2, R11, #30
        LDMIACS R1!, {R2}
        STMIACS R0!, {R2}
        ; Don't support anything smaller

armMemCopyDone
        POP    {R4-R12, LR}
        BX     LR

        ENDFUNC


;==============================================================================
;  Summary   : Flush the code into physical memory.
;              Flush the harvard instruction cache into unified cache
;
;  Inputs    : R0 - Start of the firmware header
;              R1 - Number of bytes to flush
;
;  NOTES:    : When this function is built as pic object, the function symbol
;              name will be armPicFlushAndInvalidateCaches, for non-pic object,
;              the symbol name is armFlushAndInvalidateCaches.
;==============================================================================
    IF :DEF: PIC_CODE
armPicFlushAndInvalidateCaches   FUNCTION
    ELSE
armFlushAndInvalidateCaches   FUNCTION
    ENDIF

        ; DCCIMVAC - Data Cache Clean and Invalidate by MVA (flush and invalidate to Point of Coherence)
        MCR     p15, 0, r0, c7, c14, 1
        ADD     r0, r0, #CPU_CACHE_LINE_SIZE
        SUBS    r1, r1, #CPU_CACHE_LINE_SIZE

    IF :DEF: PIC_CODE
        BPL     armPicFlushAndInvalidateCaches
    ELSE
        BPL     armFlushAndInvalidateCaches
    ENDIF

        MOV     r0, #0
        MCR     p15, 0, r0, c7, c5, 6      ; BPIALL - Invalidate entire branch predictor array
        MCR     p15, 0, r0, c7, c5, 0      ; ICIALLU - Invalidate instruction cache and flush branch target cache
        DSB                                ; Data synchronization barrier
        DMB                                ; Data memory barrier
        ISB                                ; Instruction synchronization barrier

        BX      LR                         ; Function return

        ENDFUNC

;==============================================================================
;  Summary   : This function takes input as stack pointer, restores
;              the stack and branches to the link register
;  Note      : This function assumes that the stack pointer contains the saved
;              registers. Firmware loader stores the stack of the caller in
;              both recovery boot and normal boot. This function is written
;              so that we can jump from firmware loader to it's caller(IBR/FMC)
;              when any fault occurs in firmware loader.
;  Inputs    : R0 - Stack Pointer
;==============================================================================
    IF :DEF: PIC_CODE
armPicRestoreSpAndJumptoLr   FUNCTION
    ELSE
armRestoreSpAndJumptoLr   FUNCTION
    ENDIF

        MOV     SP, R0
        LDMFD   SP!, {R0-R12, R14}
        BX      LR

        ENDFUNC

;==============================================================================
;  Summary   : This function takes input as stack pointer, restores
;              the CPSR from SPSR, restores stack from stack pointer argument
;              and branches to the link register
;  Note      : This function assumes that the stack pointer contains the saved
;              registers. Firmware loader stores the stack of the caller in
;              both recovery boot and normal boot. This function is written
;              so that we can jump from firmware loader to it's caller(IBR/FMC)
;              when any ARM exception occurs in firmware loader. This function
;              assumes that there is saved SPSR and should be only called in
;              the exception context
;  Inputs    : R0 - Stack Pointer
;==============================================================================
    IF :DEF: PIC_CODE
armPicRestoreCpsrSpJumptoLr   FUNCTION
    ELSE
armRestoreCpsrSpJumptoLr   FUNCTION
    ENDIF

        MRS    R1, SPSR               ; R1 is SPSR
        MSR    CPSR_cxsf, R1          ; Restore CPSR from SPSR

        MOV    SP, R0
        LDMFD  SP!, {R0-R12, R14}
        BX     LR

        ENDFUNC

        END
