/***************************************************************************
 *                                                                         *
 *  (c) 2021-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  armMmuDump.c
 *          Title:  MMU dump related function
 *     Programmer:  Long Tian
 *  Creation Date:  Aug 13, 2021
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  11/17/22  KB    DCSG01363617: API updates for security code refactoring
 *  05/16/22  LT    DCSG01054702: Add fault handler for MMU initialization failure
 *  03/16/22  LT    DCSG01160935: Coverity fix: Remove the unnecessary casting
 *                  for the string pointer
 *  03/08/22  RS    DCSG01156506: Coverity fixes.
 *  08/13/21  LT    DCSG01003709: Create MMU dump related function used at
 *                  SDK Boot stage for debug purpose
 *
 *
 * Description
 * -----------------------------------------------------------------------
 *  This file contains defines and strutures of MMU register dump handling
 *-------------------------------------------------------------------------
 */
#include "armMmu.h"
#include "haliApi.h"
#include "seciApi.h"
#include <stdarg.h>

/* Special decoding table for MAIR regions (application specific) */
static const char armMmuDumpMairDecode[8]           = { 'C',   'D',   'R',   'B',   'U',   '5','6','7' };
/* ASCII decoding for long descriptor attributes */
static const char * const armMmuApDecode[4]         = { " WP "," WA "," RP "," RA " };
static const char * const armMmuApDecodeTable[4]    = { " NE "," N0 "," RA "," RP " };
static const char * const armMmuShDecode[4]         = { "NS ","ER ","OS ","IS " };


/* Prints long elements with Access Flag disabled as well as enabled */
#ifndef ARM_MMU_DEBUG_PRINT_AF_ZERO
#define ARM_MMU_DEBUG_PRINT_AF_ZERO 1
#endif

#define DEBUG_STRING_LEN 128


/**
*
* @Name:  haliUartPrintString()
*
* @Description: Transmits a zero terminated string through the UART
*
* @param PtrData Pointer to string data
*
*******************************************************************************/
static void haliUartPrintString( const char * PtrData )
{
    char ch;

    while( (*PtrData) != 0 )
    {
        ch = *PtrData;
        haliUartLowLevelPutChar( ch );

        /* It requires the input string to include "\r\n" when calling this API,
           in other words, this API itself won't check '\n' to add '\r' automatically */

        PtrData++;
    }
}

/**
 * @Name:  mmuDebugPrintf()
 *
 * @Description: output the formatted string to the UART
 *
 * @param FormatString - C format string
 *
 * @note  This API function is used to print the MMU table info and output error
 *        message at MMU initialization. At early SDK FW initialization stage,
 *        FW hasn't done the full UART initialization yet, including calling retarget.c
 *        to redirect fputs and fgets function to/from UART, and SDK FW's fputs/fgets
 *        redirect function involves a couple info related to threadx, interrupt, etc.
 *        All these info are not available at MMU init, so FW cannot call retarget.c
 *        directly, instead current solution creates the new low level API mmuDebugPrintf
 *        to output character to the UART directly at early stage
 *
 ******************************************************************************/
void mmuDebugPrintf( const char * FormatString, ... )
{
    va_list theArgs;
    /* Notes: FW allocates 128B tmp string from SVC stack, but curently we only reserve 64B SVC stack at
       the linker file, it means below array will cross over other stack, like IRQ, Abort, or even
       could overwrite heap space, but considering this MMU debug print will only be called at SDK FW
       boot process, later when FW is fully initialized, the heap memory could recover and thread stack will
       be allocated from the heap instead of using SVC stack anymore, another notice is even without this local
       big array definiton here, MMU table walk function is one recursive call, the SVC stack usage is easy to
       cross over the 64B boundary, but we analyze all these cases and decide to keep SVC stack size as is */
    char tmpString[DEBUG_STRING_LEN];

    if (FormatString == NULL)
    {
       return;
    }

    va_start( theArgs, FormatString );
    vsprintf(tmpString, FormatString, theArgs);
    va_end( theArgs );
    haliUartPrintString(tmpString);
}



/**
 *
 * @Name:  armMmuFault()
 *
 * @Description: Handler for the Fault detected during MMU initalization
 *
 * @note  This API function is potentially used only at MMU initialization. It will be called
 *        when FW detects some unexpected return status
 *
 *******************************************************************************/
void armMmuFault(void)
{
    /*
     * Firmware will write to the boot status register to indicate a failure for MMU initialization case
     * it will force hardware into the recovery mode. SEC_STS_MMU_INIT_FAILURE was used to track
     * the Extended errors when "SEC_STS_ADDTL_GENERIC_ERRORS" is set
     */

    /* Firmware uses enum SECI_AUTH_STS to track secure boot and early firmware boot related error */
    SECI_AUTH_STS authSts = {0};

    /* Update the error source */
    seciUpdateAuthStsSrcMacro(authSts, SEC_STS_SRC_FIRMWARE);

    /* Claim it's one generic error and indiate it's the MMU initialization failure at the extended error status field */
    seciUpdateExtndAddAuthErrsMacro(authSts, SEC_STS_ADDTL_GENERIC_ERRORS, SEC_STS_MMU_INIT_FAILURE);

    /* Fail the MMU initialization and reset the chip. Below function call will not return */
    seciBootUpdateStatus( FALSE, authSts);
}


/**
 * @Name:  armMmuPrintLongBlockDescriptor()
 *
 * @Description: Prints a single long descriptor to the current output
 *
 * @param Indent         Indent string
 * @param Level          Table Level
 * @param Ix             Current Index
 * @param TableEntryAddress  entry address
 * @param VirtAddress    Virtual address associated with this
 *                       entry
 * @param PtrLong        pointer to the table entry in memory
 *
 *******************************************************************************/
static void armMmuPrintLongBlockDescriptor(char *Indent, U32 Level, U32 Ix, PTR_SIZED_INT TableEntryAddress, UL64 VirtAddress, ARM_MMU_LONG_BLOCK_DESCRIPTOR *PtrLong)
{
    UL64 tabAddr;
    U32     index;

    tabAddr = PtrLong->u.Qword & ARM_MMU_LONG_BLOCK_DESC_PHYADDR_MASK;
    mmuDebugPrintf("%s%d:% 4d %08x B ",
            Indent,
            Level,
            Ix,
            TableEntryAddress);
    mmuDebugPrintf("%02x_%08x:",
            (PTR_SIZED_INT)(VirtAddress >> 32),
            (PTR_SIZED_INT)VirtAddress);
    mmuDebugPrintf("%02x_%08x ",
            (PTR_SIZED_INT)(tabAddr >> 32),
            (PTR_SIZED_INT)tabAddr);

    index = (PtrLong->u.Dword[0] & ARM_MMU_LONG_BLOCK_DESC_ATTR_INDEX)>>ARM_MMU_LONG_BLOCK_DESC_ATTR_INDEX_SH;
    mmuDebugPrintf("%c ",armMmuDumpMairDecode[index]);

    mmuDebugPrintf("%s", (PtrLong->u.Dword[1] & ARM_MMU_LONG_BLOCK_DESC_CONTIG_HINT)? "C ":"c ");

    mmuDebugPrintf("%s", (PtrLong->u.Dword[1] & ARM_MMU_LONG_BLOCK_DESC_PXN)? "p":"P");

    mmuDebugPrintf("%s", (PtrLong->u.Dword[1] & ARM_MMU_LONG_BLOCK_DESC_XN)? " x":" X");

    mmuDebugPrintf("%s", (PtrLong->u.Dword[0] & ARM_MMU_LONG_BLOCK_DESC_NS)? " s":" S");


    index = (PtrLong->u.Dword[0] & ARM_MMU_LONG_BLOCK_DESC_AP_MASK) >> ARM_MMU_LONG_BLOCK_DESC_AP_SH;
    mmuDebugPrintf("%s",armMmuApDecode[index]);

    index = ((PtrLong->u.Dword[0] & ARM_MMU_LONG_BLOCK_DESC_SH_MASK) >> ARM_MMU_LONG_BLOCK_DESC_SH_SHIFT);
    mmuDebugPrintf("%s",armMmuShDecode[index]);

    mmuDebugPrintf("%s", (PtrLong->u.Dword[0] & ARM_MMU_LONG_BLOCK_DESC_nG)? "g ":"G ");

    mmuDebugPrintf("%s", (PtrLong->u.Dword[0] & ARM_MMU_LONG_BLOCK_DESC_AF)? "A":"a");

    mmuDebugPrintf(" (H:%08x L:%08x)\r\n",PtrLong->u.Dword[1],PtrLong->u.Dword[0]);

}


/**
 *
 * @Name:  armMmuPrintLongTableDescriptor()
 *
 * @Description: Prints the long format table descriptor
 *
 * @param Indent                     Indent string
 * @param Level                      Level of the MMU table entry
 * @param ix                         Index of the table level
 * @param TableEntryAddress          The address of the MMU table entry
 * @param VirtAddress                Base Address Represented by this table
 * @param PtrTable                   Pointer to the long format descriptor
 *
 *******************************************************************************/
static void armMmuPrintLongTableDescriptor(char *Indent, U32 Level, U32 ix, U32 TableEntryAddress, UL64 VirtAddress, ARM_MMU_LONG_TABLE_DESCRIPTOR *PtrTable)
{
    UL64 tabAddr;
    U32     index;

    tabAddr = PtrTable->u.Qword & ARM_MMU_LONG_TABLE_DESC_PHYADDR_MASK;
    mmuDebugPrintf("%d:% 4d %08x T ",
            Level,
            ix,
            TableEntryAddress);
    mmuDebugPrintf("%02x_%08x:",
            (PTR_SIZED_INT)(VirtAddress >> 32),
            (PTR_SIZED_INT)VirtAddress);
    mmuDebugPrintf("%02x_%08x - ",
            (PTR_SIZED_INT)(tabAddr >> 32),
            (PTR_SIZED_INT)tabAddr);

    /* CTG not part of table, skip it */
    mmuDebugPrintf("- ");

    mmuDebugPrintf("%s", (PtrTable->u.Dword[1] & ARM_MMU_LONG_TABLE_DESC_PXN)? "p":"P");

    mmuDebugPrintf("%s", (PtrTable->u.Dword[1] & ARM_MMU_LONG_TABLE_DESC_XN)? " x":" X");

    mmuDebugPrintf("%s", (PtrTable->u.Dword[1] & ARM_MMU_LONG_TABLE_DESC_NS)? " s":" S");

    index = (PtrTable->u.Dword[1] & ARM_MMU_LONG_TABLE_DESC_AP_MASK) >> ARM_MMU_LONG_TABLE_DESC_AP_SH;
    mmuDebugPrintf("%s",armMmuApDecodeTable[index]);

    mmuDebugPrintf("-- - - (H:%08x L:%08x)\r\n",PtrTable->u.Dword[1],PtrTable->u.Dword[0]);
}

/**
 *
 * @Name:  armMmuDumpHeader()
 *
 * @Description Prints a header properly formatted for the MMU dump
 *              function.
 *
 * @param Indent         Indent string
 *
 *******************************************************************************/
void armMmuDumpHeader(char *Indent)
{
    mmuDebugPrintf("%sL:   E          E                                   AP      A \r\n", Indent);
    mmuDebugPrintf("%se:   l          T                         M         CR      F \r\n", Indent);
    mmuDebugPrintf("%sv:   e          y                         A C P     CI      L \r\n", Indent);
    mmuDebugPrintf("%se:   m          p                         I T X X N EV    n A \r\n", Indent);
    mmuDebugPrintf("%sl:   # TabAddr  e VirtAddress: PhyAddress R G N N S S  SH G G \r\n", Indent);
    mmuDebugPrintf("%s------------------------------------------------------------- \r\n", Indent);
}

/**
 *
 * @Name:  armMmuDumpLongDescriptors()
 *
 * @Description: Recursively called to dump the long descriptors in the
 *              given table and sub-table(s)
 *
 * @param PtrData        Pointer to file data (base)
 * @param TableBaseAddr  Base address of table (in real
 *                       hardware)
 * @param DataSize       file size in bytes
 * @param Level          Current level in long format
 * @param VirtAddress    Base Address Represented by this table
 * @param Offset         Offset of this table within image
 *
 * @return zero if successful, non-zero when not
 *******************************************************************************/
static U32 armMmuDumpLongDescriptors(char *PtrData,         /* Pointer to file data (base) */
                               UL64 TableBaseAddr, /* Base address of table (in real hardware) */
                               U32   DataSize,        /* file size in bytes*/
                               U32 Level,             /* Current level in long format */
                               UL64 VirtAddress,   /* Base Address Represented by this table */
                               U32 Offset             /* Offset of this table within image */
                                )
{
    UL64                             address;
    UL64                             tabAddr;
    U32                                 ix;
    const ARM_MMU_TABLE_SIZE_STRUCT    *ptrTableParams;
    ARM_MMU_LONG_TABLE_DESCRIPTOR      *ptrTable;
    U32                                 curOffset;
    ARM_MMU_LONG_BLOCK_DESCRIPTOR      *ptrLong;
    ARM_MMU_LONG_BLOCK_DESCRIPTOR      *ptrNextLong;
    UL64                             prevDesc, actCurrent, expCurrent, actNext, expNext;
    char                                indent[ARM_MMU_LONG_MAX_LEVELS*ARM_MMU_LONG_LEVEL_INDENT+1];
    U32                                 descType;

    /* Create indent string based upon levels */
    for (ix = 0; ix < Level*ARM_MMU_LONG_LEVEL_INDENT; ix++)
    {
        indent[ix] = ' ';
    }
    indent[0] = 0;


    if (Offset >= DataSize)
    {
        mmuDebugPrintf("ERROR - next table offset too large (%08x >= %08x)\r\n", Offset, DataSize);
        return 1;
    }

    /* Get a pointer to the table in the buffer */
    ptrLong = (ARM_MMU_LONG_BLOCK_DESCRIPTOR *)(PtrData  + Offset);
    ptrNextLong = ptrLong + 1;  /* Always at least one more */
    curOffset = Offset;

    ptrTableParams = armMmuTableSize(Level);
    if (ptrTableParams == NULL)
    {
        mmuDebugPrintf("ERROR - Level Not Supported (%d)\r\n", Level);
        return 1;
    }

    /* Initialize starting address */
    address = VirtAddress;
    prevDesc = ARM_MMU_LONG_BLOCK_DESC_TYPE_RESERVE;
    if (Level == 0)
    {
        mmuDebugPrintf("\r\n\n");
        armMmuDumpHeader(indent);
    }
    for (ix = 0; ix < ptrTableParams->MaxElements; ix++)
    {
        if (curOffset >= DataSize )
        {
            mmuDebugPrintf("ERROR - element offset out of range (0x%x>0x%x)\r\n", curOffset, DataSize);
            return 1;
        }

        /* Update Predictions */
        actNext    = ptrNextLong == NULL ? ARM_MMU_LONG_BLOCK_DESC_TYPE_RESERVE : ptrNextLong->u.Qword;
        actCurrent = ptrLong->u.Qword;
        expNext    = actCurrent + ptrTableParams->ElementSize;
        expCurrent = prevDesc + ptrTableParams->ElementSize;

        descType = ptrLong->u.Dword[0] & ARM_MMU_LONG_BLOCK_DESC_TYPE_MASK;
        if (descType == gArmLongDescType[Level].Block)
        {
#if ARM_MMU_DEBUG_PRINT_AF_ZERO == 0
            /* Only print if the access flags is asserted */
            if (ptrLong->u.Dword[0] & ARM_MMU_LONG_BLOCK_DESC_AF)
#endif
            {
                /* if this is the first or last of a similar set, print */
                if (expCurrent != actCurrent || actNext != expNext)
                {
                    armMmuPrintLongBlockDescriptor(indent, Level, ix, curOffset+(U32)TableBaseAddr, address, ptrLong);
                }
                /* If this is the first of a similar set, print ...  */
                if (expCurrent != actCurrent && actNext == expNext )
                {
                    mmuDebugPrintf("%s        ...\r\n", indent);
                }
            }
        }
        else if (descType == gArmLongDescType[Level].Table)
        {
            ptrTable = (ARM_MMU_LONG_TABLE_DESCRIPTOR *)ptrLong;
            armMmuPrintLongTableDescriptor(indent,
                                     Level,
                                     ix,
                                     curOffset+(U32)TableBaseAddr,
                                     address,
                                     ptrTable);
            tabAddr = ptrTable->u.Qword & ARM_MMU_LONG_TABLE_DESC_PHYADDR_MASK;
            /* Dump next level table ... */
            if (armMmuDumpLongDescriptors(
                    PtrData,        /* Pointer to file data (base) */
                    TableBaseAddr,  /* Base address of table (in real hardware) */
                    DataSize,       /* file size in bytes*/
                    Level+1,        /* Next level in long format */
                    address,        /* Base Address Represented by this table */
                    tabAddr-TableBaseAddr  /* Offset of this table within image */))
            {
                return 1;
            }
        }
        else if (descType == gArmLongDescType[Level].Ignore)
        {
            /* if this is the first or last of a similar set, print */
            if (expCurrent != actCurrent || actNext != expNext)
            {
                mmuDebugPrintf("%s%d:% 4d %08x I ",
                    indent,
                    Level,
                    ix,
                    curOffset+(U32)TableBaseAddr);
                mmuDebugPrintf("%02x_%08x %02x_%08x\r\n",
                    (PTR_SIZED_INT)(address >> 32),
                    (PTR_SIZED_INT)address,
                    ptrLong->u.Dword[1],
                    ptrLong->u.Dword[0]);
            }
            /* If this is the first of a similar set, print ...  */
            if (expCurrent != actCurrent && actNext == expNext )
            {
                mmuDebugPrintf("%s        ...\r\n", indent);
            }
        }
        else if (descType == gArmLongDescType[Level].Reserved)
        {
            mmuDebugPrintf("%s%d:% 4d %08x R ",
                indent,
                Level,
                ix,
                curOffset+(PTR_SIZED_INT)TableBaseAddr);
            mmuDebugPrintf("ERROR - unknown block type %08x (%x)\r\n", ptrLong->u.Dword[0],(char *)&ptrLong->u.Dword[0]-(char *)PtrData);
            return 1;
        }
        address   += ptrTableParams->ElementSize;
        curOffset += sizeof(*ptrLong);

        /* Update table pointers */
        prevDesc = ptrLong->u.Qword;
        ptrLong++;              /* go to next one*/
        if ( (ix+2) < ptrTableParams->MaxElements)
        {
            ptrNextLong = ptrLong + 1;
        }
        else
        {
            ptrNextLong = NULL;
        }
    }
    return 0;
}

/**
 * @Name:  armMmuDump()
 *
 * @Description:  Dump MMU tables for the currently running processor
 *
 * @param UseLocalTTBR0 FALSE: Use current ARM TTBR0 value (active table) as the table base,
 *                      TRUE : User FW maintained TTBR0 value as the table base
 *
 * @note  This API function can only be used to dump the MMU table info at MMU FW init when
 *        the user sets 1 to ARM_MMU_DEBUG_PRINTS and recompiles the FW
 *
 *******************************************************************************/
void armMmuDump(BOOL UseLocalTTBR0)
{
    UL64 TTBR0;
    UL64 address;
    U32 TTBCR;
    U32 SCTLR;
    U32 MAIR[2];
    U32 binaryBase;
    U32 maxSize;
    char *ptrData;

    if( UseLocalTTBR0 == TRUE )
    {
        /* Use current FW pointer to table */
        TTBR0 = armGetLocalTTBR0();
    }
    else
    {
        /* Use current ARM HW programmed TTBR0 value */
        TTBR0 = armTTBR0Get();
    }

    TTBCR = armTTBCRGet();
    SCTLR   = armSCTLRGet();
    MAIR[0] = armMAIR0Get();
    MAIR[1] = armMAIR1Get();


    /* calculate offset to table start ... */
    address = TTBR0 & ARM_MCR_TTBR0_64_ADDRESS_MASK;
    binaryBase = (U32)address;
    maxSize    = ATLAS2_HW_MAX_CRAM_SIZE;
    ptrData    = (char *)(U32)binaryBase;

    mmuDebugPrintf("\r\nLEVEL0:0x%08x size:0x%08x\r\n", (PTR_SIZED_INT)ptrData, maxSize);

    /* Decode various CP15 registers */
    mmuDebugPrintf("ARM_MCR_SCTLR_SBZP_31  is %x\r\n", SCTLR & ARM_MCR_SCTLR_SBZP_31 );
    mmuDebugPrintf("ARM_MCR_SCTLR_TE       is %x\r\n", SCTLR & ARM_MCR_SCTLR_TE      );
    mmuDebugPrintf("ARM_MCR_SCTLR_AFE      is %x\r\n", SCTLR & ARM_MCR_SCTLR_AFE     );
    mmuDebugPrintf("ARM_MCR_SCTLR_TRE      is %x\r\n", SCTLR & ARM_MCR_SCTLR_TRE     );
    mmuDebugPrintf("ARM_MCR_SCTLR_NMFI     is %x\r\n", SCTLR & ARM_MCR_SCTLR_NMFI    );
    mmuDebugPrintf("ARM_MCR_SCTLR_SBZP_26  is %x\r\n", SCTLR & ARM_MCR_SCTLR_SBZP_26 );
    mmuDebugPrintf("ARM_MCR_SCTLR_EE       is %x\r\n", SCTLR & ARM_MCR_SCTLR_EE      );
    mmuDebugPrintf("ARM_MCR_SCTLR_VE       is %x\r\n", SCTLR & ARM_MCR_SCTLR_VE      );
    mmuDebugPrintf("ARM_MCR_SCTLR_SBOP_23  is %x\r\n", SCTLR & ARM_MCR_SCTLR_SBOP_23 );
    mmuDebugPrintf("ARM_MCR_SCTLR_U        is %x\r\n", SCTLR & ARM_MCR_SCTLR_U       );
    mmuDebugPrintf("ARM_MCR_SCTLR_FI       is %x\r\n", SCTLR & ARM_MCR_SCTLR_FI      );
    mmuDebugPrintf("ARM_MCR_SCTLR_UWXN     is %x\r\n", SCTLR & ARM_MCR_SCTLR_UWXN    );
    mmuDebugPrintf("ARM_MCR_SCTLR_WXN      is %x\r\n", SCTLR & ARM_MCR_SCTLR_WXN     );
    mmuDebugPrintf("ARM_MCR_SCTLR_SBZP_18  is %x\r\n", SCTLR & ARM_MCR_SCTLR_SBZP_18 );
    mmuDebugPrintf("ARM_MCR_SCTLR_HA       is %x\r\n", SCTLR & ARM_MCR_SCTLR_HA      );
    mmuDebugPrintf("ARM_MCR_SCTLR_SBOP_16  is %x\r\n", SCTLR & ARM_MCR_SCTLR_SBOP_16 );
    mmuDebugPrintf("ARM_MCR_SCTLR_SBZP_15  is %x\r\n", SCTLR & ARM_MCR_SCTLR_SBZP_15 );
    mmuDebugPrintf("ARM_MCR_SCTLR_RR       is %x\r\n", SCTLR & ARM_MCR_SCTLR_RR      );
    mmuDebugPrintf("ARM_MCR_SCTLR_V        is %x\r\n", SCTLR & ARM_MCR_SCTLR_V       );
    mmuDebugPrintf("ARM_MCR_SCTLR_I        is %x\r\n", SCTLR & ARM_MCR_SCTLR_I       );
    mmuDebugPrintf("ARM_MCR_SCTLR_Z        is %x\r\n", SCTLR & ARM_MCR_SCTLR_Z       );
    mmuDebugPrintf("ARM_MCR_SCTLR_SW       is %x\r\n", SCTLR & ARM_MCR_SCTLR_SW      );
    mmuDebugPrintf("ARM_MCR_SCTLR_SBZP_8_9 is %x\r\n", SCTLR & ARM_MCR_SCTLR_SBZP_8_9);
    mmuDebugPrintf("ARM_MCR_SCTLR_B        is %x\r\n", SCTLR & ARM_MCR_SCTLR_B       );
    mmuDebugPrintf("ARM_MCR_SCTLR_SBOP_6   is %x\r\n", SCTLR & ARM_MCR_SCTLR_SBOP_6  );
    mmuDebugPrintf("ARM_MCR_SCTLR_CP15BEN  is %x\r\n", SCTLR & ARM_MCR_SCTLR_CP15BEN );
    mmuDebugPrintf("ARM_MCR_SCTLR_SBOP_4_3 is %x\r\n", SCTLR & ARM_MCR_SCTLR_SBOP_4_3);
    mmuDebugPrintf("ARM_MCR_SCTLR_C        is %x\r\n", SCTLR & ARM_MCR_SCTLR_C       );
    mmuDebugPrintf("ARM_MCR_SCTLR_A        is %x\r\n", SCTLR & ARM_MCR_SCTLR_A       );
    mmuDebugPrintf("ARM_MCR_SCTLR_M        is %x\r\n", SCTLR & ARM_MCR_SCTLR_M       );

    if (SCTLR & ARM_MCR_SCTLR_M)
    {
        mmuDebugPrintf("MMU is enabled, parsing tables ...\r\n");
    }
    else
    {
        mmuDebugPrintf("MMU is NOT enabled\r\n");
        return;
    }

    if (!(SCTLR & ARM_MCR_SCTLR_I))
    {
        mmuDebugPrintf("ICache Disabled\r\n");
    }
    if (!(SCTLR & ARM_MCR_SCTLR_C))
    {
        mmuDebugPrintf("DCache Disabled\r\n");
    }
    if (!(SCTLR & ARM_MCR_SCTLR_Z))
    {
        mmuDebugPrintf("Branch Prediction Disabled\r\n");
    }

    /* If implementation includes the Large Physical Address Extension */
    if (TTBCR & ARM_MCR_TTBCR_EAE)
    {
        mmuDebugPrintf("MAIR0-1: 0x%08x 0x%08x\r\nLegend:\r\n", MAIR[0], MAIR[1]);
        mmuDebugPrintf("TTBCR:0x%08x\r\n", TTBCR);
        mmuDebugPrintf("ARM TTBR0:0x%08x\r\n", (U32)TTBR0);

        mmuDebugPrintf("\n\nDECODING as ----LONG FORMAT----\r\n");

        mmuDebugPrintf("ARM_MCR_TTBCR_T0SZ    is %x\r\n", TTBCR & ARM_MCR_TTBCR_T0SZ    );
        mmuDebugPrintf("ARM_MCR_TTBCR_SBZ2    is %x\r\n", TTBCR & ARM_MCR_TTBCR_SBZ2    );
        mmuDebugPrintf("ARM_MCR_TTBCR_EPD0    is %x\r\n", TTBCR & ARM_MCR_TTBCR_EPD0    );
        mmuDebugPrintf("ARM_MCR_TTBCR_IRGN0   is %x\r\n", TTBCR & ARM_MCR_TTBCR_IRGN0   );
        mmuDebugPrintf("ARM_MCR_TTBCR_ORGN0   is %x\r\n", TTBCR & ARM_MCR_TTBCR_ORGN0   );
        mmuDebugPrintf("ARM_MCR_TTBCR_SH0     is %x\r\n", TTBCR & ARM_MCR_TTBCR_SH0     );
        mmuDebugPrintf("ARM_MCR_TTBCR_SBZ3    is %x\r\n", TTBCR & ARM_MCR_TTBCR_SBZ3    );
        mmuDebugPrintf("ARM_MCR_TTBCR_T1SZ    is %x\r\n", TTBCR & ARM_MCR_TTBCR_T1SZ    );
        mmuDebugPrintf("ARM_MCR_TTBCR_SBZ4    is %x\r\n", TTBCR & ARM_MCR_TTBCR_SBZ4    );
        mmuDebugPrintf("ARM_MCR_TTBCR_A1      is %x\r\n", TTBCR & ARM_MCR_TTBCR_A1      );
        mmuDebugPrintf("ARM_MCR_TTBCR_EPD1    is %x\r\n", TTBCR & ARM_MCR_TTBCR_EPD1    );
        mmuDebugPrintf("ARM_MCR_TTBCR_IRGN1   is %x\r\n", TTBCR & ARM_MCR_TTBCR_IRGN1   );
        mmuDebugPrintf("ARM_MCR_TTBCR_ORGN1   is %x\r\n", TTBCR & ARM_MCR_TTBCR_ORGN1   );
        mmuDebugPrintf("ARM_MCR_TTBCR_SH1     is %x\r\n", TTBCR & ARM_MCR_TTBCR_SH1     );
        mmuDebugPrintf("ARM_MCR_TTBCR_IMP_DEF is %x\r\n", TTBCR & ARM_MCR_TTBCR_IMP_DEF );
        mmuDebugPrintf("ARM_MCR_TTBCR_EAE     is %x\r\n", TTBCR & ARM_MCR_TTBCR_EAE     );
        mmuDebugPrintf("\n");

        /* TODO: Dump long descriptor in the given table */
        if (armMmuDumpLongDescriptors(
                         ptrData,            /* Pointer to file data (base) */
                         binaryBase,         /* Base address of table (in real hardware) */
                         maxSize,              /* file size in bytes*/
                         0,                  /* Current level in long format (start at zero) */
                         0x0000000000000000, /* Base Address Represented by this table */
                         (TTBR0 & ARM_MCR_TTBR0_64_ADDRESS_MASK)-binaryBase /* Offset of this table within image */ ))
        {
            mmuDebugPrintf("Error dumping table\r\n");
        }

    }
    else
    {
        mmuDebugPrintf("Unexpected Short Descriptor was enabled\r\n");
    }

    return;
}

