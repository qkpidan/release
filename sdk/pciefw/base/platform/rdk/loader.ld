#! armcc -E
; Above line causes the pre-processor to run on the scatter load file
;***************************************************************************
;*                                                                         *
;*  (c) 2005-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
;*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
;*                                                                         *
;***************************************************************************
;*
;*           Name:  loader.ld
;*          Title:  Scatter load file for the PCI4ARM project (RDK Platform)
;*     Programmer:  Pavan Uppu
;*  Creation Date:  February 28, 2018
;*
;*  Version History
;*  ---------------
;*
;*  Date      Who   Description
;*  --------  ---   -------------------------------------------------------
;*  04/01/24  KB    DCSG01652496: Align vector table on 64 bytes boundary
;*  08/04/23  JA    DCSG01540790: CSET DCSG01536819: Add CALLER_SP section
;*  11/14/22  JA    DCSG01335158: Update code for FW Loader
;*  05/18/22  RS    DCSG01196275: Increase exception handlers stack size
;*  08/13/21  LT    DCSG01003709: Remove mmu_table section from loader link file and
;*                  add armCommon.pio to the PIC loader address
;*  04/14/21  CA    DCSG00904892: Add sbr signing and fw sbr index table to existing SBR
;*  03/22/21  JY    DCSG00927411: Move BOOT_INFO to the end of OCM to align with main FW
;*  11/12/20  VP    DCSG00324014: Updated for Atlas2 memory map
;*  02/28/18  PU    SCGCQ01607988: Initial version seeded from evalfw
;*
;* Description
;* ------------
;*  This file contains scatter load file definition for the PCI4ARM project.
;*
;*-------------------------------------------------------------------------
;*

#define _ARM_LD_SCAT_H

#include "armMmu.h"

; Address where FMC copies the FW Loader
; Below address to run FW loader from RAM satisfies the requirement to
; allow MMU remapping done by SDK FW, any running FW from RAM shouldn't
; conflict with the MMU table address built by IBR
#define LDR_EXECUTION_ADDRESS_IN_RAM 0x700000

#define SVC_STACK_SIZE          2048
#define SYS_STACK_SIZE          256
#define ABORT_STACK_SIZE        256
#define UNDEF_STACK_SIZE        256
#define BOOT_INFO_SIZE          128


; The FLASH_BASE_ADDRESS may be set on the linker command line
;
#define FLASH_BASE_ADDRESS      ATLAS2_HW_SPI_FLASH_RA_BASE


; HIGH_DATA_MEMORY_ADDRESS is the top most address used for stacks
; and data.
;
#define HIGH_DATA_MEMORY_ADDRESS    ATLAS2_HW_MAX_CRAM_SIZE


; 512K of Memory footprint of FW Loader in OCM
#define FW_LDR_TOTAL_MEMORY_SIZE   0x80000


; Define the start of the stack space.  Generally this stack is at the end of
; memory (highest address) and grows down.
;
#define START_OF_STACK          (LDR_EXECUTION_ADDRESS_IN_RAM + FW_LDR_TOTAL_MEMORY_SIZE - SVC_STACK_SIZE - SYS_STACK_SIZE - ABORT_STACK_SIZE - UNDEF_STACK_SIZE)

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
FLASH LDR_EXECUTION_ADDRESS_IN_RAM
{
        FLASH_CODE_BASE LDR_EXECUTION_ADDRESS_IN_RAM EMPTY 0
        {
        }

        ; Position independent start-up code
        FLASH_PI LDR_EXECUTION_ADDRESS_IN_RAM PI
        {
                ldrHeader.pio           (ldrHeader +FIRST)
                ldrStart.pio            (+RO)
                commonInit.pio          (+RO)
                bootInfoLoader.pio      (+RO)
                bootMisc.pio            (+RO)
                armInit.pio             (.pic)
                armCommon.pio           (.pic)
                *                       (.pic)
        }

        ; Flash code that is linked to run from a fixed location in memory
        FLASH_CODE +0 ABSOLUTE
        {
                *               (.empty)        ; This is used to avoid warnings about an empty region
        }


        RAM_CODE +0 ALIGN 0x40 absolute nocompress
        {
                vector.o        (Init +FIRST)
                *.o             (+RO-CODE)
        }

        RAM_DATA RAM_DATA_BASE nocompress
        {
                *.o             (+RO, +RW)
        }

        RAM_ZI RAM_ZI_BASE
        {
                *.o             (+ZI)
        }

        ; Common Section between core 0 and core 1
        CORE_COMMON +0
        {
                *(core_common)
        }

        ; Section to store the stack information of the caller
        CALLER_SP +0
        {
                *(caller_sp)
        }

        ;
        ; NOTE: All of the following regions noted must not be renamed
        ; unless all the code that relies on the below naming is also changed
        ;

        ; Take the remaining space as the HEAP
        ;
        ; *** IMPORTANT *** This region must have the name "HEAP"
        ;
        HEAP HEAP_BASE ALIGN 0x40 EMPTY 0
        {
        }

        ; Start of the stack region - also end of the heap region.
        ;
        ; *** IMPORTANT *** This region must have the name "HEAP_END"
        ;
        HEAP_END HEAP_END_ADDR EMPTY 0          ; Marker to denote end of the heap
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

        ; Special uninitialized section to place boot related information
        ;
        ; *** IMPORTANT *** This region must have the name "BOOT_INFO"
        ;
        ; This region is placed at the end of internal RAM, regardless of
        ; where stacks and other data are loaded to match the bootloader

        BOOT_INFO (HIGH_DATA_MEMORY_ADDRESS - BOOT_INFO_SIZE) UNINIT BOOT_INFO_SIZE
        {
                *.pio (boot_info)
        }

        ; Generate error if we don't have at least 4K of HEAP
        ScatterAssert( (ImageBase(HEAP_END) - ImageBase(HEAP)) > 4096 )
}
