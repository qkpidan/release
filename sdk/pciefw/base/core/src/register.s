;***********************************************************************
;*                                                                     *
;*  (c) 2008-2024 Broadcom. All Rights Reserved. Broadcom Confidential.*
;*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.*
;*                                                                     *
;***********************************************************************
;*           Name:  register.s
;*          Title:  ARM Registers.
;*     Programmer:  Jameer Mulani
;*  Creation Date:  Nov 18, 2008
;*
;*  Version History
;*  ---------------
;*
;*  Date      Who   Description
;*  --------  ---   ----------------------------------------------------
;*  06/07/24  AD    DCSG01729641: TCM registers are not applicable for A15 CPU
;*  08/11/14  SVN   SCGCQ00738753: Copyright header updated.
;*  07/30/11  DJG   Updating for Cobra.
;*  11/19/08  PHB   Forcing changes. Fixing wrong merges.
;*  11/18/08  JAM   Initial Version.
;*
;*
;* Description
;* ------------
;*  This file contains the ARM registers and Co processor registers read
;*
;*----------------------------------------------------------------------
;*

    AREA  Init, CODE, READONLY

;/* Define the ARM9 vector area.  This should be located or copied to 0.
;
    EXPORT      getArmReg


;/**
; *
; * @Name:   getArmReg()
; *
; * @Description: This Assembly function Reads Processor as well as Co-Processor
; *               Registers.
; *
; * @param prtArmRegs - ARM Processor Register stucture pointer.
; *
; * @Note - This function in defined in register.s file in /core/src directory.
; **/
getArmReg
    STMIA R0!,{R4-R12}   ; Store register R4 to R15 in structure pointer
    MOV   R1,R13
    STR   R1,[R0]        ; Store SP register in structure
    ADD  R0,R0,#0x4
    MOV   R1,PC
    STR   R1,[R0]        ; Store PC in structure
    ADD  R0,R0,#0x4
    STMIA R0!,{R14}      ; Store LR in structure

    MRS   R1,cpsr
    STR   R1,[R0]        ; Store CPSR register in structure
    ADD  R0,R0,#0x4

    STMFD R13!,{R4-R12,r14}                 ; Store   register R4 to R1

    MRC p15, 0, R1, c0, c0,0                ; Read ID code reg
    MRC p15, 0, R2, c0, c0,1                ; Read cache type reg
    MRC p15, 0, R3, c0, c0,2                ; Read TCM status reg
    MRC p15, 0, R4, c1, c0,0                ; Read control reg
;    MRC p15, 0, R5, c2, c0,0                ; Reserved for future use
;    MRC p15, 0, R6, c3, c0,0                ; Reserved for future use
    MRC p15, 0, R7, c5, c0,0                ; Read data fault reg
    MRC p15, 0, R8, c5, c0,1                ; Read instruction fault reg
    MRC p15, 0, R9, c6, c0,0                ; Read data fault address
    MRC p15, 0, R10,c6, c0,2                ; Read instruction fault address

    STMIA R0!,{R1-R10}                      ; Store above read reg in st

;    MRC p15,0,R1,c9,c0,0                    ; Reserved for future use
;    MRC p15,0,R2,c9,c0,1                    ; Reserved for future use

;    MRC p15,0,R3,c9,c1,0                    ; Read D TCM region register - NA for A15
;    MRC p15,0,R4,c9,c1,1                    ; Read I TCM region register - NA for A15

    MRC p15,0,R5,c9,c13,0                   ; Read Cycle Count register

    MRC p15,0,R6,c13,c0, 0                  ; Read process ID FCSE reg
    MRC p15,0,R7,c13,c0, 1                  ; Read context ID reg

    STMIA R0!,{R1-R7}                       ; Store above read reg in str

    LDMFD R13!,{R4-R12,PC}                  ; Restore the reg from stack and return

    END
