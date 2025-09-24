;***************************************************************************
;*                                                                         *
;*  (c) 2009-2020 Broadcom. All Rights Reserved. Broadcom Confidential.    *
;*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
;*                                                                         *
;***************************************************************************
;*           Name:  fwFiqEntrys
;*          Title:  SAS2xFW FIQ Entry point for handler
;*     Programmer:  Harold Johnson
;*  Creation Date:  February 17, 2009
;*
;*  Version History
;*  ---------------
;*
;*  Date      Who   Description
;*  --------  ---   -------------------------------------------------------
;*  11/12/20  VP    DCSG00324014: Make stack operations 8-byte aligned
;*  08/11/14  SVN   SCGCQ00738753: Copyright header updated.
;*  02/08/12  AVT   PRESERVE8 and REQUIRE8 are ignored by GHS and gives warning
;*                  Doing change to remove unnecessary warning from GHS.
;*  10/11/11  NW    Defining the .fiqSack and .fiqSpecial sections with
;*                  single bars to support GHS.
;*  02/17/09  HLJ   Initial version.
;*
;*
;* Description
;* ------------
;*  This file contains FIQ entry point that is called by the FIQ vector
;*
;*-------------------------------------------------------------------------
;*

    IMPORT  armFiqSpecialHandler
    IMPORT  rtosFiqHandler

    EXPORT  _fiq_handler
    EXPORT  gFiqStackSize
    EXPORT  gFiqStack

; The stack is defined here instead of using a section in the scatter
; load files like is done for the other stacks to make it a little
; easier to move the FIQ stack from internal to external memory.
;
gFiqStackSize   EQU     512     ; The size of the FIQ stack is set here.

    ; Allocate the FIQ stack
    AREA |.fiqStack|, DATA, ALIGN=4, NOINIT

gFiqStack   SPACE   gFiqStackSize


    ; Define the code section
    AREA |.fiqSpecial|, CODE, READONLY

    ;GHS will ignore PRESERVE8 and REQUIRE8 and gives warning so removing it for GHS
    if :DEF: {ARMASM_VERSION}
    PRESERVE8
    REQUIRE8
    endif

_fiq_handler
    ; On entry we are running in the FIQ mode with the FIQ stack

    PUSH    {r0-r3, r9, lr}     ; Save registers. r8-r12, sp and lr are banked registers for FIQ mode
                                ; r4-8,r10,r11,sp are preserved by C functions.

    BL      armFiqSpecialHandler; Call the special handler.  This may reside in external memory

    POP     {r0-r3, r9, lr}     ; restore all saved registers before calling rtosFiqHandler or returning

    B       rtosFiqHandler      ; Branch to the RTOS fiq handler (not BL) - this doesn't return

    SUBS    pc, lr,#4           ; Return from FIQ to resume execution

    END
