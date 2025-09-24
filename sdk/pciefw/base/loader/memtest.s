;***********************************************************************
;*
;*  (c) 2011-2020 Broadcom. All Rights Reserved. Broadcom Confidential.
;*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.
;*
;***********************************************************************
;*           Name:  memtest.s
;*          Title:  Memory test functions
;*     Programmer:  Saurabh Khanvilkar
;*  Creation Date:  December 27, 2011
;*
;*  Version History
;*  ---------------
;*
;*  Date      Who   Description
;*  --------  ---   ----------------------------------------------------
;*  11/12/20  VP    DCSG00324014: Align stack updates to 8B boundary
;*  08/06/14  SVN   SCGCQ00738752: Copyright header updated.
;*  02/08/12  AVT   PRESERVE8 is ignored by GHS and gives warning.
;*                  Doing change to remove unnecessary warning from GHS.
;*  12/27/11  SBK   SCGCQ00220181. Created.
;*
;*
;* Description
;* ------------
;*  This file contains memory testing functions for use in boot loader.
;*
;*----------------------------------------------------------------------
;*

    PRESERVE8
    AREA            startup, CODE, READONLY
    CODE32

    EXPORT          loaderWritePattern
    EXPORT          loaderComparePattern
    EXPORT          loaderBasicMemTest


;**
;* @Name: loaderWritePattern()
;*
;* @Description: Writes given bit-pattern (dword) to provided memory range.
;*
;* @param Addr       Start address of memory where the pattern should be written.
;* @param DwordCount Number of Dword locations starting from 'Addr' where the
;*                   pattern should be written.
;* @param Pattern    Bit-pattern (dword) to use for writing.
;*
;*
;******************************************************************************
loaderWritePattern    FUNCTION

    PUSH    {r3-r11, lr}        ; Save registers
    MOVS    r3, r1, LSR #3      ; Divide dword count by 8
    BEQ     BLWP_CHK_DWORDS     ; If less than 8, then write one dword at a time

    MOV     r4,  r2             ; Initialize the registers that will be used to
    MOV     r5,  r2             ; Do the further writing
    MOV     r6,  r2
    MOV     r7,  r2
    MOV     r8,  r2
    MOV     r9,  r2
    MOV     r10, r2
    MOV     r11, r2

BLWP_WRITE_8_DWORDS
    STMIA r0!, {r4-r11}         ; Write 8 dwords at once
    SUBS    r3, r3, #1          ; Decrement the 8 dword count
    BNE     BLWP_WRITE_8_DWORDS ; If count is >0, keep going

BLWP_CHK_DWORDS                 ; Write one dword at a time
    ANDS    r1, r1, #7          ; Just do the leftover ones
    BEQ     BLWP_RETURN         ; If count 0, then we're done

BLWP_WRITE_DWORDS
    STR     r2, [r0], #4        ; Store pattern and postincrement addr ptr
    SUBS    r1, r1, #1          ; Decrement the count of dwords
    BNE     BLWP_WRITE_DWORDS   ; If the count is >0, then keep going

BLWP_RETURN
    DSB                         ; Ensure all pending writes are done
    POP     {r3-r11, lr}        ; Restore registers
    BX      lr                  ; Return

    ENDFUNC


;**
;* @Name: loaderComparePattern()
;*
;* @Description: Compares given bit-pattern (dword) with dwords in provided memory range.
;*
;* @param Addr       Start address of memory from where the pattern check should begin.
;* @param DwordCount Number of dword locations starting from 'Addr' on which the
;*                   pattern check should be performed.
;* @param Pattern    Bit-pattern (dword) to use for checking.
;*
;*
;* @retval #TRUE  All dwords in given memory range match the given pattern.
;* @retval #FALSE Some dword in given memory range does not match the given pattern.
;*
;*
;******************************************************************************
loaderComparePattern    FUNCTION

    PUSH    {r3-r11, lr}        ; Save registers
    MOVS    r3, r1, LSR #3      ; Divide dword count by 8
    BEQ     BLCP_CHK_DWORDS     ; If less than 8, then compare one dword at a time

BLCP_CMP_8_DWORDS
    LDMIA   r0!, {r4-r11}       ; Read 8 dwords at once
    CMP     r4, r2
    BNE     BLCP_FAILURE
    CMP     r5, r2
    BNE     BLCP_FAILURE
    CMP     r6, r2
    BNE     BLCP_FAILURE
    CMP     r7, r2
    BNE     BLCP_FAILURE
    CMP     r8, r2
    BNE     BLCP_FAILURE
    CMP     r9, r2
    BNE     BLCP_FAILURE
    CMP     r10, r2
    BNE     BLCP_FAILURE
    CMP     r11, r2
    BNE     BLCP_FAILURE
    SUBS    r3, r3, #1          ; Decrement the 8 dword count
    BNE     BLCP_CMP_8_DWORDS   ; If count is >0, keep going

BLCP_CHK_DWORDS                 ; Compare one dword at a time
    ANDS    r1, r1, #7          ; Just do the leftover ones
    BEQ     BLCP_SUCCESS        ; If count 0, then we're done

BLCP_CMP_DWORDS
    LDR     r3, [r0], #4        ; Load pattern and postincrement addr ptr
    CMP     r3, r2
    BNE     BLCP_FAILURE
    SUBS    r1, r1, #1          ; Decrement the count of dwords
    BNE     BLCP_CMP_DWORDS     ; If the count is >0, then keep going

BLCP_SUCCESS                    ; Pattern compare successful
    MOV     r0, #1              ; Return TRUE
    B       BLCP_RETURN

BLCP_FAILURE                    ; Pattern compare failed
    MOV     r0, #0              ; Return FALSE

BLCP_RETURN
    POP     {r3-r11, lr}        ; Restore registers
    BX      lr                  ; Return

    ENDFUNC


;**
;* @Name: loaderBasicMemTest()
;*
;* @Description: Performs Data and Address lines sanity check for given memory block.
;*
;* @param Addr       Start address of memory to test.
;* @param DwordCount Memory size in dwords.
;*
;*
;* @retval #TRUE  Test pass.
;* @retval #FALSE Test fail.
;*
;*
;******************************************************************************
loaderBasicMemTest    FUNCTION

    PUSH    {r2-r11}            ; Save registers

    MOV     r3, #1
    RSB     r2, r3, r1, LSL #2  ; r2 => addrMask

    MOV     r3, r0              ; r3 => addr iterator
    MOV     r4, #4              ; r4 => addr offset

BLBMT_LOOP1
    MVN     r5, r4              ; r4 => data to write
                                ; r5 => compliment of data to write
                                ; NOTE: same 'offset' value is used as 'data to write'

    STR     r4, [r3, #0]        ; Write data at 'addr' location
    STR     r5, [r3, r4]        ; Write complimentry data at 'addr + offset' location

    LDR     r6, [r3, #0]        ; Read data at 'addr' location
    CMP     r6, r4              ; Check if data read back is same as data written
    BNE     BLBMT_FAIL          ; If data is not same, then return failure

    LDR     r6, [r3, r4]        ; Read data at 'addr + offset' location
    CMP     r6, r5              ; Check if data read back is same as data written
    BNE     BLBMT_FAIL          ; If data is not same, then return failure

    MOV     r4, r4, LSL #1      ; Update offset for next iteration
    AND     r6, r4, r2          ; Loop termination condition
    CMP     r6, #0              ; Check if all offsets covered
    BNE     BLBMT_LOOP1         ; If not, then loop

BLBMT_PASS
    MOV     r0, #1              ; Return success (TRUE)
    B       BLBMT_RETURN

BLBMT_FAIL
    MOV     r0, #0              ; Return failure (FALSE)

BLBMT_RETURN
    POP     {r2-r11}            ; Restore registers
    BX      lr                  ; Return

    ENDFUNC


    END

