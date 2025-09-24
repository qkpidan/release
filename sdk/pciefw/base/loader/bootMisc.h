/***************************************************************************
 *                                                                         *
 *  (c) 2016-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  bootMisc.h
 *          Title:  Miscellaneous routines for boot time use
 *     Programmer:  Kevin Mocklin
 *  Creation Date:  January 20, 2016
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  08/04/23  JA    DCSG01540790: CSET DCSG01536819: Define a structure to
 *                                store stack information of the caller
 *  11/14/22  JA    DCSG01335158: Add INFO_PRINTF and ERROR_PRINTF
 *  05/10/22  SS    DCSG01206989: Removed unused data structures and macros
 *  04/12/17  SS    SCGCQ01040597: loaderFault() routine update for Atlas
 *  01/13/17  BH    SCGCQ01218680: Added #defs for all SBR offsets
 *  01/20/16  KAM   SCGCQ01024657: Initial Version
 *
 *
 * Description
 * ------------
 *  This file is contains miscellaneous defines to assist with the "boot"
 *  sequence. This code lives in the bootloader as well as in a
 *  position-independent area of the main firmware boot code so that it can
 *  be called before the normal startup code even gets loaded into RAM. Because
 *  of this calls to external functions should be avoided.
 *
 *-------------------------------------------------------------------------
 */

#ifndef BOOTMISC_H_
#define BOOTMISC_H_

/* The SBR locations are defined by the hardware.  We are only
 * utilizing the first two locations.  The actual start of the
 * SBRs are 0x400 greater than the values listed here.  That is
 * because we are storing the flash table in the 0x400 prior to
 * the SBR itself and that is the location we are interested in
 * here.
 */
#define SBR0_OFFSET             (0)
#define SBR1_OFFSET             (0x00040000)
#define SBR2_OFFSET             (0x00080000)
#define SBR3_OFFSET             (0x000C0000)
#define SBR4_OFFSET             (0x00100000)
#define SBR5_OFFSET             (0x00140000)
#define SBR_NONE                (0xFFFFFFFF)

/** Maximum address space for boot flash is 128M */
#define FLASH_SIZE              (0x8000000)

/* Max FW region size */
#define MAX_FW_REGION_SIZE      (FLASH_SIZE / 2)

/* Clock Configuration Reset Status Register */
#define CCR_STATUS_REG_ADDR     (0xFFF000A0)

/* Clock Configuration Reset Status (offset 0x00A0) */
typedef struct _CCR_STATUS_REG
{
    union _CCR_STATUS_REG_U
    {
        struct _CCR_STATUS_REG_BITS
        {
            U32 Pceperstn          :  1;    /* bit   0 */
            U32 Reserved1to18      : 18;    /* bits  1 : 18 */
            U32 SblHwBootLoc       :  3;    /* bits 19 : 21 */
            U32 SblSpicoStat       :  3;    /* bits 22 : 24 */
            U32 Reserved25to27     :  3;    /* bits 25 : 27 */
            U32 SblhwStat          :  3;    /* bits 28 : 30 */
            U32 Pcdvalid           :  1;    /* bit  31 */
        } Bits;
        U32 Word;
    } u;
} CCR_STATUS_REG, *PTR_CCR_STATUS_REG;

typedef enum _CCR_STATUS_REG_SBLHWSTAT
{
    SBLHWSTAT_CHECKSUM_PASS     = 0,
    SBLHWSTAT_CHECKSUM_FAIL     = 1,
    SBLHWSTAT_SIG_FAIL          = 2,
    SBLHWSTAT_BOOT_LOADING      = 3,
    SBLHWSTAT_BOOT_DISABLED     = 4
} CCR_STATUS_REG_SBLHWSTAT;


#define INFO_PRINTF         printf
#define ERROR_PRINTF        printf


/* This structure will be populated by FW loader */
typedef struct _IMAGES_ENTRY_POINT
{
    U32 SmmImageEntryPoint;
    U32 MainFWImageEntryPoint;
} IMAGES_ENTRY_POINT;


/* This structure is used to store the stack information
 * of the caller of FW Loader and used to unwind the stack
 * and return back to the caller when required. 
 */
typedef struct _CALLER_SP_INFO_
{
    U32 RecPointCallerSp;		/* To be used, if call was invoked using recovery entry point */
    U32 ExecPointCallerSp;		/* To be used, if call was invoked using execution entry point*/
} CALLER_SP_INFO;


/* Function Prototype */

/**
 *
 * @Name:   bootGetActiveSBRRegionOffset()
 *
 * @Description: This function will determine which SBR location was
 *               loaded by the hardware and return the offset to the
 *               beginning of that SBR region.
 *
 * @return - U32 The offset from the base of flash to the SBR location
 *           loaded by the hardware minus 0x400.  If no SBR was loaded
 *           SBR_NONE (0xFFFFFFFF) is returned.
 *
 * @note The value returned is 0x400 less than the hardware defined start
 *       of the SBR because that is what is considered the beginning of
 *       the corresponding SBR region in flash.  The 0x400 bytes before the
 *       SBR is where we store the flash table.
 *
 *****************************************************************************/
U32 bootGetActiveSBRRegionOffset( void );


#endif /* BOOTMISC_H_ */
