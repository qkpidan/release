;***************************************************************************
;*                                                                         *
;*  (c) 2007-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
;*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
;*                                                                         *
;***************************************************************************
;*           Name:  fwHeader.s
;*          Title:  PCI4ARM Firmware header
;*     Programmer:  Harold Johnson
;*  Creation Date:  December 20, 2007
;*
;*  Version History
;*  ---------------
;*
;*  Date      Who   Description
;*  --------  ---   -------------------------------------------------------
;*  10/06/23  JA    DCSG01578007: CSET DCSG01574342: Add call to bootInfoInit for Core0
;*  08/04/23  JA    DCSG01540790: CSET DCSG01536819: Cache the registers and stack
;*                                pointer to return back to caller when required
;*  11/14/22  JA    DCSG01335158: Updated code for FW Loader
;*  03/30/22  LT    DCSG01020820: Add security version number field(FwSecurityVersion) 
;*                  at FW header
;*  04/14/21  CA    DCSG00904892 : Add sbr signing and fw sbr index table to existing SBR
;*  03/10/21  CA    DCSG00925246: Add new header signatures required for Atlas2 A0 and B0 
;*  11/12/20  VP    DCSG00324014: Updated loader+FW boot sequence for Atlas2
;*  02/07/18  KAM   SCGCQ01593715: Updates for OCM and OCM ECC Init
;*  01/11/18  BP    SCGCQ01488564: Added support for recovery mode checks.
;*  02/01/17  BH    SCGCQ01255690: Updated to match changes made in
;*                  fwHeader.h and directives to skip portions for
;*                  the bootloader.
;*  09/27/16  BH    SCGCQ01185364: Updated flash signature for Atlas
;*  08/29/16  BP    SCGCQ01170352: Updated naming for Atlas
;*  02/04/16  KAM   SCGCQ01024657: Updated to support the new firmware
;*                  payload model.
;*  02/24/15  KAM   Initial version for Dragon seeded from Cub.
;*
;*
;* Description
;* ------------
;*  This file contains the firmware header for the Atlas Firmware loader.
;*
;*  NOTE:  The only time this code should execute is in the "blank or corrupt flash"
;*         recovery scenario.  In the normal boot case the Serial Bootstrap ROM (SBR)
;*         is programmed to begin executing the FMC loader which is co-located with
;*         the SBR (if secure boot is enabled it begins executing the FMC).
;*         The FMC loader determines which firmware image to execute and then
;*         directly branches to the RunOffset specified in the firmware header,
;*         thus bypassing this code.
;*         When this code executes first, it is expected that the firmware loader
;*         was executed as part of a recovery search, either by the secure boot ROM
;*         code or by the FMC loader (if no firmware was found in one of the
;*         firmware regions).
;*
;*-------------------------------------------------------------------------
;*

IMEMStart                   EQU     0x00000000 ; Address of start of internal RAM
DWORDS_TO_MEMORY_TEST       EQU     0x100000   ; 4M RAM
RecPointCallerSpOffset      EQU     0x0        ; Offset of RecPointCallerSp within CALLER_SP section
;*-------------------------------------------------------------------------
;*  Definition for the base address of the loader.
;*-------------------------------------------------------------------------

        PRESERVE8

        AREA            ldrHeader, CODE, READONLY

        CODE32
        KEEP    ; Used to keep linker from removing this section

;-------- Version string defintions ---------------------------------------
        GET             version.s

;-------- Common Assembler definitions ------------------------------------
        GET             commonDefs.s

;-------- External Definitions --------------------------------------------
        EXTERN          gCallerSpRestore
        EXPORT          gMyImageHeader
        EXPORT          flashEntry

        IMPORT          bootInfoInit
        IMPORT          bootInfoSetRecoveryMode
        IMPORT          _fwLoaderEntry
        IMPORT          |Load$$FLASH_BASE$$Base|

        ENTRY

;-------- Public Routines --------------------------------------------  -----

flashEntry
gMyImageHeader
myHdrStart

; The following is the Image header for this Image.

; The ARM will branch to this location during a recovery search by firmware
; running the secure boot ROM or the FMC loader (if this image was not found
; in a standard firmware region and thus considered "in recovery").
        b       __flashBootVector       ; offset 0x00
        DCD     0x5AEAA503              ; Signature Dword 1 - offset 0x04
        DCD     0xA55AEAA5              ; Signature Dword 2 - offset 0x08
        DCD     0x41A55A32              ; Signature Dword 3 - offset 0x0C

myHdrFwIdentifier
        DCD     0x41744677              ; Firmware ID ("AtFw") - offset 0x10

myHdrAddlHdrLength
        DCD     myHdrEnd - myHdrAddlHdrLength   ; offset 0x14

myHdrChecksum
        DCD     0x00000000          ; Computed by tools - offset 0x18

myHdrFwVersionDev
        DCB     FwVersionDev        ; offset 0x1C

myHdrFwVersionUnit
        DCB     FwVersionUnit       ; offset 0x1D

myHdrFwVersionMinor
        DCB     FwVersionMinor      ; offset 0x1E

myHdrFwVersionMajor
        DCB     FwVersionMajor      ; offset 0x1F

myHdrFwFamily
        DCW     FwFamily            ; offset 0x20

myHdrReserved22
        DCB     0xFF                ; offset 0x22
        
myHdrSecureVersion
        DCB     FwSecurityVersion   ; offset 0x23
        
myHdrOemFamily
        DCW     OemFamily           ; offset 0x24

myHdrReserved26
        DCW     0xFFFF              ; offset 0x26

myHdrFlags
        DCD     0xFFFFFFFE          ; offset 0x28 -  bit 0   : Set as 0 if the image support SMM format
                                    ;                          Set as 1 if the image doesn't support SMM format
                                    ;                bit 1   : Set as 0 if the image needs to follow Alias cert model
                                    ;                          Set as 1 if the image needs to follow Device cert model
                                    ;                bit 2-31: Reserved for Future use (set as 1 by default)

myHdrVersionNameOffset
        DCD     (myAdditionalFWInfoStart - myHdrStart) ; offset 0x2C

myHdrFwImageSize
        DCD     0x00000000          ; offset 0x30 - Firmware Image Size

myHdrRunOffset
        DCD     (_fwLoaderEntry - myHdrStart)   ; offset 0x34 - offset from beginning of flash region
                                                ;               execution is occuring from

myHdrNextImageOffset
        DCD     0xFFFFFFFF                      ; Offset 0x38 - offset to where the next image begins
myHdrEnd

;*--------------------------------------------------------------------------
;* Start of version name and vendor name area.
;*--------------------------------------------------------------------------
myAdditionalFWInfoStart

myAdditionalInfoVersion
        DCD     0x00000000

myVersionNameLength
        DCB     0x20

myVersionNameReserved1
        DCB     0xFF

myVersionNameReserved2
        DCW     0xFFFF

myVersionNameWhat
        DCD     0x29232840

; 32 bytes of ASCII text
myVersionName
        DCD     VERSION_NAME_0
        DCD     VERSION_NAME_1
        DCD     VERSION_NAME_2
        DCD     VERSION_NAME_3
        DCD     VERSION_NAME_4
        DCD     VERSION_NAME_5
        DCD     VERSION_NAME_6
        DCD     VERSION_NAME_7

myVendorNameLength
        DCB     0x20

myVendorNameReserved1
        DCB     0xFF

myVendorNameReserved2
        DCW     0xFFFF

myVendorNameWhat
        DCD     0x29232840

; 32 bytes of ASCII text
myVendorName
        DCD     VENDOR_NAME_0
        DCD     VENDOR_NAME_1
        DCD     VENDOR_NAME_2
        DCD     VENDOR_NAME_3
        DCD     VENDOR_NAME_4
        DCD     VENDOR_NAME_5
        DCD     VENDOR_NAME_6
        DCD     VENDOR_NAME_7

myAdditionalFWInfoEnd

; End of version name and vendor name area
;--------------------------------------------------------------------------

; When the firmware image is executed from the beginning, the first
; instruction bypassed the header information by branching here.
__flashBootVector
        ; In a normal boot scenario, the bootloader begins execution
        ; at the address indicated by myHdrRunOffset, bypassing this
        ; code segment. If this code is executing, there was a problem
        ; in the boot process

        ; Store the execution context to the stack of the caller and cache the stack pointer
        STMFD   SP!, {R0-R12, R14}
        LDR     R9, =gCallerSpRestore
        STR     SP, [R9, #RecPointCallerSpOffset]

        ; Skip BootInfoInit for Core 1
        CHECK_CPU1_AND_BRANCH skipBootInfoInit, r4

        ; Call bootInfoInit
        BLX     bootInfoInit

skipBootInfoInit

        ; Call bootInfoSetRecoveryMode to set the FwRecoveryMode flag.
        BLX     bootInfoSetRecoveryMode

        ; The ADR instruction will compute the address as an offset from the PC
        ; and this means that we can figure out the actual physical base address
        ; of the image that we are now running
        ;
        ADR     R9, flashEntry

        LDR     R8, myHdrRunOffset
        
        ; R1 & R2 have ramsize and Secure Data that are passed from IBR. Don't change ramSize
        ; but clear secure data here as coming here means FW Loader has booted in recovery mode.
        ; R0 and R9 have the actual physical base address of the image we are executing.
        ; R0 is passed to the code we are running.

        MOV     R2, #0                  ; Clear secure data

        MOV     R0, R9                  ; Pass FW Header address in R0

        ; R8 has the execution offset for the code we are running.  The offset is based
        ; from the start of the firmware image (i.e. value of R9)
        ADD     R7, R9, R8              ; Compute full address - not just an offset

        ; R7 now has the physical address to branch to.
        ; R0 has the firmware header base address which is passed to the code we are calling.
        ; This should always use 'Branch with Link' to ensure code can return to this point.
        ;
        BLX     R7                      ; Branch to code. Use BLX to allow branch to thumb code

        ; Being here means FW Loader needs to branch back to the caller.
        ; Restore the stack pointer and required registers to give the
        ; control back to the caller.
        LDR     R9, =gCallerSpRestore
        LDR     SP, [R9, #RecPointCallerSpOffset]
        LDMFD   SP!, {R0-R12, R14} 
        BX      LR                      ; Return to the caller

        END
