;***********************************************************************
;*
;*  (c) 2007-2022 Broadcom. All Rights Reserved. Broadcom Confidential.
;*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.
;*
;***********************************************************************
;*           Name:  vector.s
;*          Title:  ARM vector area
;*     Programmer:  Harold Johnson
;*  Creation Date:  December 19, 2007
;*
;*  Version History
;*  ---------------
;*
;*  Date      Who   Description
;*  --------  ---   ----------------------------------------------------
;*  12/05/22  PT    DCSG01314154: Removed scr bit from register file
;*  05/18/22  RS    DCSG01196275: Reserve locations for additional registers
;*  11/12/20  VP    DCSG00324014: Align stack updates to 8B boundaries
;*  11/11/14  GF    SCGCQ00787408: Removed DDR3.
;*  09/12/14  KAM   SCGCQ00720764: Added a register plus one dummy
;*                  register to the REGFILE struct when capturing
;*                  exception data.
;*  08/06/14  SVN   SCGCQ00738752: Copyright header updated.
;*  02/10/12  AVT   Added change to use section attributes for GHS.
;*  12/06/11  NW    GHS does not support PRESERVE8 so removing it
;*                  for GHS.
;*  11/09/11  DJG   Include a new routine armInitDdr3Mpu to enable those
;*                  spaces when we are going to configure DDR3.
;*  08/24/09  SR    Added the core dump facility in case Exception
;*                  (SCGCQ00067245)
;*  03/04/09  HLJ   Updates to ARM exception handlers
;*  12/29/08  ASA   Used BLX instruction instead of B to take care of
;*                  interoperation between thumb and ARM mode.
;*                  Removed EXPORT statements from exception handler
;*                  labels.
;*  11/07/08  ASA   Common _exception_handler added.
;*  01/21/08  RB    Code layout and restructure.
;*  12/19/07  HLJ   Initial version.
;*
;*
;* Description
;* ------------
;*  This file contains the ARM vector table.
;*
;*----------------------------------------------------------------------
;*
    AREA  Init, CODE, READONLY

    PRESERVE8   {TRUE}

  if :DEF:ramBuild
    IMPORT      _fwMainEntry
  else
    IMPORT      |Image$$FLASH_BASE$$Base|
  endif

;
;/* Define the ARM9 vector area.  This should be located or copied to 0.  */
;
    IMPORT      _irq_handler
    IMPORT      _fiq_handler

    IMPORT      armExceptionHandlers

    EXPORT      __vectors

;----------------------------------------------------------------
; Exception Vector Table
;----------------------------------------------------------------
__vectors
  IF :DEF:ramBuild
    LDR     PC, =_fwMainEntry     ; Different reset point for RAM builds
  ELSE
    LDR     PC, =|Image$$FLASH_BASE$$Base|  ; Normal flash reset entry point
  ENDIF
    B       armExceptionHandlerUndefinedAsm    ; Undefined handler
    B       armExceptionHandlerSwiAsm          ; Software interrupt handler
    B       armExceptionHandlerPrefetchAsm     ; Prefetch exception handler
    B       armExceptionHandlerAbortAsm        ; Abort exception handler
    B       armExceptionHandlerReservedAsm     ; Reserved exception handler
    B       _irq_handler                       ; IRQ interrupt handler
    B       _fiq_handler                       ; FIQ interrupt handler
;

armExceptionHandlerUndefinedAsm
	STMFD  sp!, {r0-r12, r14}       ; push r0 - r12, r14 (return addr + 4) onto stack
	MOV    r12, #0x01                ; ARM_UNDEFINED_EXCEPTION
	B      armExceptionHandlerCommon

armExceptionHandlerSwiAsm
	STMFD  sp!, {r0-r12, r14}       ; push r0 - r12, r14 (return addr + 4) onto stack
	MOV    r12, #0x02                ; ARM_SWI_INTERRUPT
	B      armExceptionHandlerCommon

armExceptionHandlerPrefetchAsm
	STMFD  sp!, {r0-r12, r14}       ; push r0 - r12, r14 (return addr + 4) onto stack
	MOV    r12, #0x03                ; ARM_PREFETCH_EXCEPTION
	B      armExceptionHandlerCommon

armExceptionHandlerAbortAsm
	STMFD  sp!, {r0-r12, r14}       ; push r0 - r12, r14 (return addr + 4) onto stack
	MOV    r12, #0x04                ; ARM_ABORT_EXCEPTION
	B      armExceptionHandlerCommon

armExceptionHandlerReservedAsm
	STMFD  sp!, {r0-r12, r14}       ; push r0 - r12, r14 (return addr + 4) onto stack
	MOV    r12, #0x05                ; ARM_RESERVED_EXCEPTION
	; armExceptionHandlerCommon follows, hence no explicit branch

armExceptionHandlerCommon
    MRC p15, 0, r0, c5, c0, 0		; dfsr
    MRC p15, 0, r1, c6, c0, 0		; dfar
    MRC p15, 0, r2, c5, c0, 1		; ifsr
    MRC p15, 0, r3, c6, c0, 2		; ifar
    MRC p15, 0, r4, c12, c1, 0		; isr
    MRC p15, 0, r5, c1, c0, 0		; sctlr
    STMFD  sp!, {r0-r11}  	        ; PUSH above values, 1 reserve for smm and 5 reserves for PEX registers

	MRS    r0, SPSR
    ; Do not modify r0 until it gets pushed to stack further down

	MRS    r1, CPSR                 ; r0 is SPSR and r1 is CPSR

	AND    r2, r0, #0x1F            ; Get ONLY Mode bits of spsr in r2
	BIC    r3, r1, #0x1F            ; Get ALL, but MODE bits, of CPSR
	ORR    r2, r2, r3               ; r2 = current status + prev mode

	MSR    CPSR_c, r2               ; mode changes to prev
	MOV    r2, sp                   ; copy previous mode sp
	MOV    r3, lr                   ; copy previous mode lr
	MSR    CPSR_c, r1               ; mode changes back

	STMFD  sp!, {r0, r2, r3, r14}  ; PUSH previous mode cpsr, SP, LR and dummy (for 8 byte alignment)

	MOV    r0, r12                   ; pass the exception ID
	MOV    r1, sp                   ; pass the regfile

	;;;
	;;;    armExceptionHandlers(ARM_EXCEPTION_T Exception, REGFILE *Regfile);
	;;;
	BL     armExceptionHandlers    ; calling respective C (OEM) function

;;;;;;;;   restore context  ;;;;;;;;;;;;;;
	ADD    sp, sp, #0x10            ; for cpsr_prev, SP_prev, lr_prev, and alignment dword
	ADD    sp, sp, #0x30            ; restore locations reserved for extended cpu registers
	LDMFD  sp!, {r0-r12, r14}       ; restore all the registers

	MOVS   PC, R14                  ; in case OEMs want to handle the
                                    ; exception and continue

    LTORG                           ; Safe to direct the assembler to store literals here

    END

