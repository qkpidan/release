#! armcc -E
; Above line causes the pre-processor to run on the scatter load file
;***************************************************************************
;*                                                                         *
;*  (c) 2007-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
;*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
;*                                                                         *
;***************************************************************************
;*
;*           Name:  pcifwRam.ld
;*          Title:  Scatter load file for the PCI project for RDK Platform
;*     Programmer:  Pavan Uppu
;*  Creation Date:  February 28, 2018
;*
;*  Version History
;*  ---------------
;*
;*  Date      Who   Description
;*  --------  ---   -------------------------------------------------------
;*  05/18/22  RS    DCSG01196275: Increase exception handlers stack size
;*	01/21/22  PS    DCSG01083434: Update file starting with pci4arm to pci
;*  08/13/21  LT    DCSG01003709: Add the 4K alignement for the RAM_DATA section
;*                  to make sure it could be filled in the new 4K MMU page
;*  01/25/21  PS    DCSG00816293: Moved BOOT_INFO region to top of memory
;*  01/07/21  PS    DCSG00708178: Update BOOT_INFO_SIZE
;*  11/12/20  VP    DCSG00324014: Updated for Atlas2 memory map
;*  02/28/18  PU    SCGCQ01607988: Initial version seeded from evalfw
;*
;*
;* Description
;* ------------
;*  This file contains scatter load file definition for the PCI project
;*  for the RDK platform.
;*
;*-------------------------------------------------------------------------
;*

#define _ARM_LD_SCAT_H

#include "armMmu.h"

;
; internal RAM = 8MB
;

; These symbols are processed by the C pre-processor
;

#define DATA_IN_IRAM            1
#define DATA_IN_NVSRAM          2
#define DATA_IN_PBSRAM          3


; Set this value to control which region the data and stacks are located
;
#ifndef DATA_REGION
    #define DATA_REGION             DATA_IN_IRAM
#endif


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

; Active Firmware Region Offset
;
; This value is used to know the offset of the start of the running/active
; firmware when using the classic boot loader - this value doesn't matter
; when running the fast boot loader and we use the same value for both
; loader simply for convience.  This value must match the actual start
; of the running/active region to support running code out of flash.
; Generally this value is dependent on the size of the firmware region
; since the 3 firmware regions 'by default' lie in flash one right after
; the other region (Note: this doesn't have to be the case and this
; is controlled by the flash table).
;
; The current value of 0x80000 is used since the firmware regions are
; 512K in size and the running/active region 'by default' immediately
; follows the boot loader region - hence the start of the running/active
; region is at offset 0x80000 (512K).
;
; CHANGED TO 0 FOR EASE OF DEBUGGING
#define ACTIVE_REGION_OFFSET    0x00000


; Compute the FLASH_BASE_CODE_ADDRESS
#define FLASH_BASE_CODE_ADDRESS (FLASH_BASE_ADDRESS + ACTIVE_REGION_OFFSET)


; Internal memory defines.  Internal RAM is 8MB
;
#define INTERNAL_ADDRESS       ATLAS2_HW_CRAM_BASE_EA_ADDR
#define INTERNAL_RAM_SIZE      ATLAS2_HW_MAX_CRAM_SIZE

; Set the base PBSRAM_ADDRESS
; Set PBSRAM_SIZE to the correct size for the platform
;
#define PBSRAM_ADDRESS          0x10000000
#define PBSRAM_SIZE             0x40000

; Set the base NVSRAM_ADDRESS
; Set NVSRAM_SIZE to the correct size for the platform
;
#define NVSRAM_ADDRESS          0x18000000
#define NVSRAM_SIZE             0x80000


#if DATA_REGION == DATA_IN_IRAM

    ; DATA_ADDRESS_START could be external memory or internal memory
    #define DATA_ADDRESS_START      INTERNAL_ADDRESS

    ; DATA_SIZE could be external memory or internal memory
    #define DATA_SIZE               INTERNAL_RAM_SIZE

    ; HIGH_DATA_MEMORY_ADDRESS is the top most address used for stacks
    ; and data.
    ;
    #define HIGH_DATA_MEMORY_ADDRESS        (DATA_SIZE)

#endif


#if DATA_REGION == DATA_IN_NVSRAM

    ; DATA_ADDRESS_START could be external memory or internal memory
    #define DATA_ADDRESS_START      NVSRAM_ADDRESS

    ; DATA_SIZE could be external memory or internal memory
    #define DATA_SIZE               NVSRAM_SIZE

    ; Offset for the normal NVSRAM code/data placement region to account
    ; for moving the data/stacks to NVSRAM
    #define NVSRAM_ADDRESS_OFFSET   NVSRAM_SIZE

    ; HIGH_DATA_MEMORY_ADDRESS is the top most address used for stacks
    ; and data.
    ;
    #define HIGH_DATA_MEMORY_ADDRESS        (DATA_ADDRESS_START + DATA_SIZE)

#endif


#if DATA_REGION == DATA_IN_PBSRAM

    ; DATA_ADDRESS_START could be external memory or internal memory
    #define DATA_ADDRESS_START      PBSRAM_ADDRESS

    ; DATA_SIZE could be external memory or internal memory
    #define DATA_SIZE               PBSRAM_SIZE

    ; Offset for the normal PBSRAM code/data placement region to account
    ; for moving the data/stacks to PBSRAM
    #define PBSRAM_ADDRESS_OFFSET   PBSRAM_SIZE

    ; HIGH_DATA_MEMORY_ADDRESS is the top most address used for stacks
    ; and data.
    ;
    #define HIGH_DATA_MEMORY_ADDRESS        (DATA_ADDRESS_START + DATA_SIZE)

#endif

#ifndef PBSRAM_ADDRESS_OFFSET
    #define PBSRAM_ADDRESS_OFFSET   0
#endif

#ifndef NVSRAM_ADDRESS_OFFSET
    #define NVSRAM_ADDRESS_OFFSET   0
#endif

; Define the start of the stack space.  Generally this stack is at the end of
; memory (highest address) and grows down.
;
#define START_OF_STACK  (HIGH_DATA_MEMORY_ADDRESS - SVC_STACK_SIZE - SYS_STACK_SIZE - ABORT_STACK_SIZE - UNDEF_STACK_SIZE - IRQ_STACK_SIZE - BOOT_INFO_SIZE - TTB_SIZE )

; RAM code base (absolute)
#define RAM_CODE_BASE           0

; Initialized ram data base (relative)
#define RAM_DATA_BASE           +DATA_ADDRESS_START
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
; Define the ram image layout.  This is used for debugging only
;
RAM_IMAGE RAM_CODE_BASE
{

        ;
        ; The code placed in the following RAM regions by the debugger
        ;

        ; Root Region
        VECTORS RAM_CODE_BASE ABSOLUTE nocompress
        {
                vector.o        (Init, +FIRST)
                startup.o       (+RO)
                commonInit.o    (+RO)
                *               (InRoot$$Sections)
        }

        RAM_CODE +0 nocompress
        {
                *.o             (+RO-CODE)
                *.to            (+RO-CODE)
        }

        ; Special uninitialized section to place NetX data and memory
        ; accessed by Ethernet DMA in Internal memory. This is required if
        ; as DMA accessing NVSRAM has problems.
        ;
;       NETX_DATA +0 UNINIT
;        {
;                *.o     (ram_data_netx)
;        }

        ; Please do not insert other region between RAM_CODE and RAM_DATA, as
        ; MMU design has the different memory attribute policy for data and code
        ; section
        RAM_DATA RAM_DATA_BASE nocompress ALIGN 0x1000
        {
                *.o             (+RO, +RW)
                *.to            (+RO, +RW)
                *.pio           (+RO, +RW)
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
        HEAP_END HEAP_END_ADDR EMPTY 0  ; Marker to denote end of the heap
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

        ; Address of SDK mmu needs to be put at different address that IBR used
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
                *.pio (boot_info)
        }

        ; Generate error if we don't have at least 4K of HEAP
        ScatterAssert( (ImageBase(HEAP_END) - ImageBase(HEAP)) > 4096 )
}
