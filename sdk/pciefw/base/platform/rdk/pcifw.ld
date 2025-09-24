#! armcc -E
; Above line causes the pre-processor to run on the scatter load file
;***************************************************************************
;*                                                                         *
;*  (c) 2018-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
;*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
;*                                                                         *
;***************************************************************************
;*
;*           Name:  pcifw.ld
;*          Title:  Scatter load file for the pci firmware project for RDK
;*     Programmer:  Pavan Uppu
;*  Creation Date:  February 28, 2018
;*
;*  Version History
;*  ---------------
;*
;*  Date      Who   Description
;*  --------  ---   -------------------------------------------------------
;*  12/05/22  PT    DCSG01314154: Changes for SMM integration
;*  11/14/22  JA    DCSG01335158: Update code for Main FW Image
;*  11/21/22  KB    DCSG01363617: Code and data section updates for security
;*                                code refactor
;*  06/29/22  AH    DCSG01229212: Move Certificate Provisioning code to secure OCM
;*  06/03/22  KB    DCSG01222137: Add code and data section of key-update file
;*                                in secure OCM
;*  05/18/22  RS    DCSG01196275: Increase exception handlers stack size
;*  05/16/22  AD    DCSG01215911: Create secure RAM section
;*  01/21/22  PS    DCSG01083434: Update file starting with pci4arm to pci
;*  08/13/21  LT    DCSG01003709: Add the 4K alignement for the RAM_DATA section
;*                  to make sure it could be filled in the new 4K MMU page
;*  01/25/21  PS    DCSG00816293: Moved BOOT_INFO region to top of memory
;*  12/18/20  PS    DCSG00420140: Update BOOT_INFO_SIZE
;*  11/12/20  VP    DCSG00324014: Updated for Atlas2 memory map
;*  02/28/18  PU    SCGCQ01607988: Initial version seeded from evalfw
;*
;* Description
;* ------------
;*  This file contains scatter load file definition for the PCI project
;*  for the RDK Platform.
;*
;*-------------------------------------------------------------------------
;*

#define _ARM_LD_SCAT_H

#include "armMmu.h"

; ThreadX doesn't use the SVC stack once it completes initialization
#define SVC_STACK_SIZE          64
#define SYS_STACK_SIZE          256
#define ABORT_STACK_SIZE        256
#define UNDEF_STACK_SIZE        256
#define IRQ_STACK_SIZE          1024
#define BOOT_INFO_SIZE          128

; The FLASH_BASE_ADDRESS may be set on the linker command line
;
#define FLASH_BASE_ADDRESS      ATLAS2_HW_SPI_FLASH_RA_BASE


; Internal memory (OCM) defines.  OCM size is 8MB

; DATA_ADDRESS_START is the base address of OCM
#define DATA_ADDRESS_START          ATLAS2_HW_CRAM_BASE_EA_ADDR

; HIGH_DATA_MEMORY_ADDRESS is the top most address (OCM Base address + OCM Size)
; used for stacks and data.
;
#define HIGH_DATA_MEMORY_ADDRESS    DATA_ADDRESS_START + ATLAS2_HW_MAX_CRAM_SIZE

; Define the start of the stack space.  Generally this stack is at the end of
; memory (highest address) and grows down.
;
#define START_OF_STACK      (HIGH_DATA_MEMORY_ADDRESS - IRQ_STACK_SIZE - ABORT_STACK_SIZE - UNDEF_STACK_SIZE - SYS_STACK_SIZE - SVC_STACK_SIZE - TTB_SIZE - BOOT_INFO_SIZE)

; RAM code base (relative)
#define RAM_CODE_BASE           ATLAS2_UNSECURE_RAM_BASE_EA_ADDR

; Initialized RAM data base (relative)
#define RAM_DATA_BASE           +0
#define RAM_ZI_BASE             +0

; The HEAP_BASE and HEAP_END_ADDR must be in the same memory region
; as the stack since all memory from the HEAP_BASE to the HEAP_END_ADDR
; is considered the HEAP
;
#define HEAP_BASE               +0
#define HEAP_END_ADDR           START_OF_STACK


;
; The following section exists simply to provide a reference for the
; beginning of the flash device.
;
FLASH_DEVICE FLASH_BASE_ADDRESS 0  ; Marker to denote the start of flash
{
        ; Marker to denote the base address of flash
        FLASH_BASE FLASH_BASE_ADDRESS EMPTY 0
        {
        }
}

;
; Define the image layout
;
OCM_LAYOUT RAM_CODE_BASE
{
        ; Non-Secure Code and Data
        RAM_CODE +0 nocompress
        {
                vector.o        (Init, +FIRST)
                startup.o       (+RO-CODE)
                *.o             (+RO-CODE)
                *.to            (+RO-CODE)
                *.mocana.lib    (+RO-CODE)
        }

        ; Please do not insert other region between RAM_CODE and RAM_DATA, as
        ; MMU design has the different memory attribute policy for data and code
        ; section
        RAM_DATA RAM_DATA_BASE nocompress ALIGN 0x1000
        {
                *.o             (+RW +RO-DATA)
                *.to            (+RW +RO-DATA)
        }

        RAM_ZI RAM_ZI_BASE
        {
                *.o             (+ZI)
                *.to            (+ZI)
        }

        ;
        ; NOTE: All of the following regions noted must not be renamed
        ; unless all the code that relies on the below naming is also changed
        ;

        ; Take the remaining space as the HEAP
        ;
        ; *** IMPORTANT *** This region must have the name "HEAP"
        ;
        HEAP HEAP_BASE EMPTY 0
        {
        }

        ; Start of the stack region - also end of the heap region.
        ;
        ; *** IMPORTANT *** This region must have the name "HEAP_END"
        ;
        HEAP_END HEAP_END_ADDR EMPTY 0          ; Marker to denote end of the heap
        {
        }

        ; FIQ mode stack isn't defined in the scatter load file.  It is instead
        ; defined in the file with the FIQ handler

        ; IRQ mode stack
        ;
        ; *** IMPORTANT *** This region must have the name "IRQ_STACK"
        ;
        IRQ_STACK +0 UNINIT EMPTY IRQ_STACK_SIZE
        {
        }

        ; Abort mode stack
        ;
        ; *** IMPORTANT *** This region must have the name "ABORT_STACK"
        ;
        ABORT_STACK +0 UNINIT EMPTY ABORT_STACK_SIZE
        {
        }

        ; Undef mode stack
        ;
        ; *** IMPORTANT *** This region must have the name "UNDEF_STACK"
        ;
        UNDEF_STACK +0 UNINIT EMPTY UNDEF_STACK_SIZE
        {
        }

        ; Default user/sys mode stack
        ;
        ; *** IMPORTANT *** This region must have the name "SYS_STACK"
        ;
        SYS_STACK +0 UNINIT EMPTY SYS_STACK_SIZE
        {
        }

        ; Default supervisor stack space
        ;
        ; *** IMPORTANT *** This region must have the name "SVC_STACK"
        ;
        SVC_STACK +0 UNINIT EMPTY SVC_STACK_SIZE
        {
        }

        ; Address of SDK mmu needs to be put at different address that IBR used.
        TTB AlignExpr((HIGH_DATA_MEMORY_ADDRESS - TTB_SIZE - BOOT_INFO_SIZE), 4096) UNINIT
        {
                 *(mmu_table)
        }

        ; Special uninitialized section to place boot related information
        ;
        ; *** IMPORTANT *** This region must have the name "BOOT_INFO"
        ;
        ; This region is placed at the end of internal RAM, regardless of
        ; where stacks and other data are loaded to match the bootloader

        BOOT_INFO (HIGH_DATA_MEMORY_ADDRESS - BOOT_INFO_SIZE) UNINIT BOOT_INFO_SIZE
        {
                *.o (boot_info)
        }

        ; Generate error if we don't have at least 4K of HEAP
        ScatterAssert( (ImageBase(HEAP_END) - ImageBase(HEAP)) > 4096 )
}
