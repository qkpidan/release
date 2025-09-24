/***************************************************************************
 *                                                                         *
 *  (c) 2022 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  elfImage.c
 *          Title:  ELF Image handling
 *     Programmer:  Pulkit Tanwar
 *  Creation Date:  November 22, 2022

 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  11/24/22  JA   DCSG01335158: Initial version.
 *
 *
 * Description
 * ------------
 * This file contains the functions for management of the firmware ELF format
 * images.
 *-------------------------------------------------------------------------
 */
#include "elfImage.h"

/** ELF identifier - predefined for validation*/
static U8 ElfIdentValue[ELF_IDENT_SIZE_BYTES] =
                      {0x7f, 'E', 'L', 'F', 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0};


/* Local Helper Functions */
static void elfMemCopy(void *PtrDest, void *PtrSrc, U32 Size);
static void elfMemClear(void *PtrDest, U32 Size);
static BOOL elfMemCmp(void *PtrDest, void *PtrSrc, U32 Size);

__asm void  elfArmFlushAndInvalidateCaches(void *PtrBuff, U32 Size);


#ifndef ELF_DEBUG
#define elfDumpHeader(fmt...)  \
    {                          \
    }
#define elfDumpSectionHeader(fmt...) \
    {                                \
    }
#define elfDebugPrintf(fmt...) \
    {                          \
    }
#else /* ELF_DEBUG*/
#define elfDebugPrintf(fmt...) \
    {                          \
        printf(fmt);           \
    }

/**
 *
 * @Name:   elfDumpHeader()
 *
 * @Description: This function is a debug routine to dump the details of the ELF
 *               image header.
 *
 * @param PtrElfImage - Pointer to the ELF image to be parsed.
 *
 ******************************************************************************/
static void elfDumpHeader( void *PtrElfImage )
{
    PTR_ELF32_HEADER ptrHeader;
    U32              index;

    if( PtrElfImage != NULL )
    {
        ptrHeader = (PTR_ELF32_HEADER)PtrElfImage;
        elfDebugPrintf("Dumping ELF Header: \n");
        elfDebugPrintf("ELF identifier: ");
        for( index = 0; index < ELF_IDENT_SIZE_BYTES; index++ )
        {
            elfDebugPrintf("%02x ", ptrHeader->ElfIdent[index]);
        }
        elfDebugPrintf("\n");
        elfDebugPrintf("ElfType         : %x\n", ptrHeader->ElfType);
        elfDebugPrintf("ElfMachine      : %x\n", ptrHeader->ElfMachine);
        elfDebugPrintf("ElfVersion      : %x\n", ptrHeader->ElfVersion);
        elfDebugPrintf("ElfEntry        : %x\n", ptrHeader->ElfEntry);
        elfDebugPrintf("ElfProgHdrOff   : %x\n", ptrHeader->ElfProgHdrOff);
        elfDebugPrintf("ElfSecHdrOff    : %x\n", ptrHeader->ElfSecHdrOff);
        elfDebugPrintf("ElfFlags        : %x\n", ptrHeader->ElfFlags);
        elfDebugPrintf("ElfHdrSize      : %x\n", ptrHeader->ElfHdrSize);
        elfDebugPrintf("ElfProgHdrSize  : %x\n", ptrHeader->ElfProgHdrSize);
        elfDebugPrintf("ElfProgHdrCnt   : %x\n", ptrHeader->ElfProgHdrCnt);
        elfDebugPrintf("ElfSecHdrSize   : %x\n", ptrHeader->ElfSecHdrSize);
        elfDebugPrintf("ElfSecHdrCnt    : %x\n", ptrHeader->ElfSecHdrCnt);
        elfDebugPrintf("ElfSecHdrStrIdx : %x\n", ptrHeader->ElfSecHdrStrIdx);
    }
}


/**
 *
 * @Name:   elfDumpSectionHeader()
 *
 * @Description: This function is a debug routine to dump the ELF section header.
 *
 * @param PtrElfImage  - Pointer to the ELF image to be parsed.
 * @param SectionIndex - Index for the section the header for which needs to
 *                       be dumped.
 *
 *******************************************************************************/
static void elfDumpSectionHeader( void *PtrElfImg, U32 SectionIndex )
{
    PTR_ELF_SECTION_HEADER ptrSecHeader;
    PTR_ELF32_HEADER       ptrElfHdr;
    U8                    *sectionStringTable;

    if( PtrElfImg != NULL )
    {
        ptrElfHdr = (PTR_ELF32_HEADER)PtrElfImg;
        if( SectionIndex < ptrElfHdr->ElfSecHdrCnt )
        {
            /* Get the section header string table */
            ptrSecHeader =
                (PTR_ELF_SECTION_HEADER)(ptrElfHdr->ElfSecHdrOff + (U8 *)ptrElfHdr) +
                ptrElfHdr->ElfSecHdrStrIdx;
            if( ptrSecHeader->ElfSecType != SHT_STRTAB )
            {
                /* Invalid section. Something is wrong with the ELF */
                return;
            }
            sectionStringTable = (U8 *)PtrElfImg + ptrSecHeader->ElfSecOffset;
            ptrSecHeader =
                (PTR_ELF_SECTION_HEADER)(ptrElfHdr->ElfSecHdrOff + (U8 *)ptrElfHdr) +
                SectionIndex;
            elfDebugPrintf(
                "Dumping Section header: %s\n",
                (char *)(sectionStringTable + ptrSecHeader->ElfSecName));
            elfDebugPrintf("ElfSecName      : %x\n", ptrSecHeader->ElfSecName);
            elfDebugPrintf("ElfSecType      : %x\n", ptrSecHeader->ElfSecType);
            elfDebugPrintf("ElfSecFlags     : %x\n", ptrSecHeader->ElfSecFlags);
            elfDebugPrintf("ElfSecAddr      : %x\n", ptrSecHeader->ElfSecAddr);
            elfDebugPrintf("ElfSecOffset    : %x\n", ptrSecHeader->ElfSecOffset);
            elfDebugPrintf("ElfSecSize      : %x\n", ptrSecHeader->ElfSecSize);
            elfDebugPrintf("ElfSecLink      : %x\n", ptrSecHeader->ElfSecLink);
            elfDebugPrintf("ElfSecInfo      : %x\n", ptrSecHeader->ElfSecInfo);
            elfDebugPrintf("ElfSecAddrAlign : %x\n", ptrSecHeader->ElfSecAddrAlign);
            elfDebugPrintf("ElfSecEntSize   : %x\n", ptrSecHeader->ElfSecEntSize);
        }
    }
}
#endif /* ELF_DEBUG*/


/**
 *
 * @Name:   elfParseAndLoadSections()
 *
 * @Description: This function parses the ELF image for a firmware component and
 *               relocates the component sections as defined in the ELF format.
 *               In addition to relocating images, this returns the entrypoint to
 *               the image.
 *
 * @param PtrImage      - Pointer to the image to be parsed
 * @param ElfOffset     - Offset in image where ELF is located
 * @param PtrEntryPoint - Pointer to return the entry point for the component image
 * @param PtrRelocTable - Pointer to the final relocated entries table
 * @param ImageSize     - Total image size
 *
 * @retval TRUE The relocation of the component image completed successfully.
 * @retval FALSE The relocation of the component image failed.
 *
 * @note This function has multiple returns.
 *
 *******************************************************************************/
BOOL elfParseAndLoadSections(
        void                       *PtrImage,
        U32                         ElfOffset,
        U32                        *PtrEntryPoint,
        PTR_ELF_RELOCATED_IMAGE_MAP PtrRelocTable,
        U32                         ImageSize)
{
    PTR_ELF32_HEADER        ptrElfHdr;
    U8                     *sectionStringTable;
    char                    sectionToSkip[] = "BOOT_INFO";
    PTR_ELF_SECTION_HEADER  ptrSecHdr;
    U32                     sectionIndex;
    U32                     relocTblIndex = 0;
    PTR_ELF_RELOC_MAP_ENTRY ptrRelocEntry;
    U32                     lastRelocSectionLimit;

    if( PtrImage == NULL )
    {
        /* Valid image not found */
        return FALSE;
    }

    /* Start of the image should have the ELF header */
    ptrElfHdr = (PTR_ELF32_HEADER)((U8 *)PtrImage + ElfOffset);

    elfDumpHeader(ptrElfHdr);

    /* Perform initial ELF validations */
    if( elfMemCmp(
            (void *)ptrElfHdr->ElfIdent,
            (void *)ElfIdentValue,
            sizeof(ElfIdentValue)) == FALSE )
    {
        /* ELF invalid - identifier mismatch */
        return FALSE;
    }

    if( (ptrElfHdr->ElfType != ET_EXEC) ||
        (ptrElfHdr->ElfVersion != ELF_HDR_VERSION_CURRENT) )
    {
        /* ELF type is wrong */
        return FALSE;
    }

    if( (ptrElfHdr->ElfProgHdrCnt == 0) || (ptrElfHdr->ElfSecHdrCnt == 0) )
    {
        /* ELF cannot be loaded as there are no segments and sections */
        return FALSE;
    }

    /* If the image has an entry point, return the same to caller if requested */
    if( (PtrEntryPoint != NULL) && (ptrElfHdr->ElfEntry != 0) )
    {
        *PtrEntryPoint = ptrElfHdr->ElfEntry;
    }

    /* Get the section header string table */
    ptrSecHdr = (PTR_ELF_SECTION_HEADER)(ptrElfHdr->ElfSecHdrOff + (U8 *)ptrElfHdr) +
                ptrElfHdr->ElfSecHdrStrIdx;
    if( ptrSecHdr->ElfSecType != SHT_STRTAB )
    {
        /* Invalid section. Something is wrong with the ELF */
        return FALSE;
    }
    sectionStringTable = (U8 *)ptrElfHdr + ptrSecHdr->ElfSecOffset;

    if( (PtrRelocTable != NULL) && (PtrRelocTable->PtrEntryTable != NULL) )
    {
        lastRelocSectionLimit       = (U32)PtrImage;
        PtrRelocTable->TotalEntries = 0;
    }

    /* Parse the sections and do the relocation */
    for( sectionIndex = 0; sectionIndex < ptrElfHdr->ElfSecHdrCnt; sectionIndex++ )
    {
        elfDumpSectionHeader((U8 *)ptrElfHdr, sectionIndex);

        /* Use the section header offset and the index to offset to the section header */
        ptrSecHdr = (PTR_ELF_SECTION_HEADER)((U8 *)ptrElfHdr + ptrElfHdr->ElfSecHdrOff) +
                    sectionIndex;

        /* Decide what to do based on section type */
        switch( ptrSecHdr->ElfSecType )
        {
            case SHT_PROGBITS:
            {
                /* PROGBITS will contain the firmware defined section data. */
                if( ptrSecHdr->ElfSecSize == 0 )
                {
                    /* Empty section - nothing to move, skip */
                    elfDebugPrintf(
                        "--- Skipping section: %s\n",
                        (char *)(sectionStringTable + ptrSecHdr->ElfSecName));
                    continue;
                }
                if( ((U32)ptrElfHdr + ptrSecHdr->ElfSecOffset) == ptrSecHdr->ElfSecAddr )
                {
                    /* Section already at its location - nothing to move, skip */
                    elfDebugPrintf(
                        "--- Skipping section: %s\n",
                        (char *)(sectionStringTable + ptrSecHdr->ElfSecName));
                    continue;
                }

                /* All seems fine. Move the section */
                elfDebugPrintf(
                    "*** Moving section %s: EA addr: 0x%08x ImgOff:%x ImgSize:%x\n",
                    (char *)(sectionStringTable + ptrSecHdr->ElfSecName),
                    ptrSecHdr->ElfSecAddr,
                    ptrSecHdr->ElfSecOffset,
                    ptrSecHdr->ElfSecSize);

                elfMemCopy(
                    (void *)ptrSecHdr->ElfSecAddr,
                    (void *)((U8 *)ptrElfHdr + ptrSecHdr->ElfSecOffset),
                    ptrSecHdr->ElfSecSize);
                elfArmFlushAndInvalidateCaches(
                    (void *)ptrSecHdr->ElfSecAddr,
                    ptrSecHdr->ElfSecSize);

                /* Populate the relocation table map */
                /* Note: The relocation entry table logic below assumes that the
                 *       section content in the image is laid out in sequential
                 *       blocks. This assumptions relies on the fact that we use
                 *       a custom loader script which lays out execution sections
                 *       serially. If this changes, the code here would need to
                 *       change.
                 */
                if( (PtrRelocTable != NULL) && (PtrRelocTable->PtrEntryTable != NULL) )
                {
                    ptrRelocEntry = &PtrRelocTable->PtrEntryTable[relocTblIndex];

                    if( (lastRelocSectionLimit !=
                         ((U32)ptrElfHdr + ptrSecHdr->ElfSecOffset)) &&
                        (relocTblIndex < PtrRelocTable->MaxEntries) )
                    {
                        /* There is a gap between the last entry and current one */
                        ptrRelocEntry->ImgSectionAddr   = lastRelocSectionLimit;
                        ptrRelocEntry->ImageSectionSize = (U32)PtrImage + ElfOffset +
                                                          ptrSecHdr->ElfSecOffset -
                                                          lastRelocSectionLimit;
                        relocTblIndex++;
                        PtrRelocTable->TotalEntries++;
                        lastRelocSectionLimit += ptrRelocEntry->ImageSectionSize;
                        ptrRelocEntry = &PtrRelocTable->PtrEntryTable[relocTblIndex];
                    }

                    if( relocTblIndex < PtrRelocTable->MaxEntries )
                    {
                        /* Add current entry */
                        ptrRelocEntry->ImgSectionAddr   = ptrSecHdr->ElfSecAddr;
                        ptrRelocEntry->ImageSectionSize = ptrSecHdr->ElfSecSize;
                        relocTblIndex++;
                        PtrRelocTable->TotalEntries++;
                        lastRelocSectionLimit += ptrRelocEntry->ImageSectionSize;
                    }
                }
                break;
            }
            case SHT_NOBITS:
            {
                if( (ptrSecHdr->ElfSecFlags & SHF_WRITE) &&
                    (ptrSecHdr->ElfSecFlags & SHF_ALLOC) )
                {
                    /* "BOOT_INFO" section contain the boot related information and
                     * shared between multiple layers (FMC, FW loader and Firmware)
                     *
                     * The below check is to avoid "BOOT_INFO" section getting
                     * zeroed-out during relocation.
                     */
                    if( memcmp( (void*)(sectionStringTable + ptrSecHdr->ElfSecName), (void *)sectionToSkip, strlen(sectionToSkip) ) != 0 )
                    {
                        /* Zero out the section */
                        if( ptrSecHdr->ElfSecSize )
                        {
                            elfMemClear( (void *)ptrSecHdr->ElfSecAddr, ptrSecHdr->ElfSecSize );
                        }
                    }
                    else
                    {
                        elfDebugPrintf( "--- Skipping section: %s\n", sectionToSkip);
                    }

                }
                break;
            }
            default:
            {
                /* All other section types are ignored. */
                elfDebugPrintf(
                    "--- Skipping section: %s\n",
                    (char *)(sectionStringTable + ptrSecHdr->ElfSecName));
                break;
            }
        }
    }

    if( (PtrRelocTable != NULL) && (PtrRelocTable->PtrEntryTable != NULL) &&
        (lastRelocSectionLimit < ((U32)PtrImage + ImageSize)) &&
        (relocTblIndex < PtrRelocTable->MaxEntries) )
    {
        /* Add the last entry */
        ptrRelocEntry                 = &PtrRelocTable->PtrEntryTable[relocTblIndex];
        ptrRelocEntry->ImgSectionAddr = lastRelocSectionLimit;
        ptrRelocEntry->ImageSectionSize =
            (U32)PtrImage + ImageSize - lastRelocSectionLimit;
        PtrRelocTable->TotalEntries++;
    }

    /* Debug code - dump the relocation entries */
#ifdef ELF_DEBUG
    {
        if( (PtrRelocTable != NULL) && (PtrRelocTable->PtrEntryTable != NULL) )
        {
            elfDebugPrintf("Relocation Map Dump: \n");
            elfDebugPrintf("\tMax Entries: %x\n", PtrRelocTable->MaxEntries);
            elfDebugPrintf("\tTotal Entries: %x\n", PtrRelocTable->TotalEntries);
            for( relocTblIndex = 0; (relocTblIndex < PtrRelocTable->TotalEntries);
                 relocTblIndex++ )
            {
                elfDebugPrintf("\tEntry Index:%x\n", relocTblIndex);
                elfDebugPrintf(
                    "\t\t Address: 0x%08x\n",
                    PtrRelocTable->PtrEntryTable[relocTblIndex].ImgSectionAddr);
                elfDebugPrintf(
                    "\t\t Size: 0x%08x\n",
                    PtrRelocTable->PtrEntryTable[relocTblIndex].ImageSectionSize);
            }
        }
    }
#endif /* ELF_DEBUG */
    return TRUE;
}


/* Locally defined mem-routines when armlib is not available */
/* There are seeded from the exisiting implementation from imageRelocate.c */

/** CPU cache line size */
#define CPU_CACHE_LINE_SIZE 0x40


/**
 *
 * @Name:   elfArmFlushAndInvalidateCaches()
 *
 * @Description: This function implements the cache flush and invalidate for
 *               CPU cachelines.

 * @param PtrBuff - Pointer to location for which cache needs to be cleaned
 * @param Size    - Size of location for which cache needs to be cleaned
 *
 ******************************************************************************/
__asm void elfArmFlushAndInvalidateCaches(void *PtrBuff, U32 Size)
{
        /* DCCIMVAC - Data Cache Clean and Invalidate by MVA (flush and invalidate to Point of Coherence) */
        MCR     p15, 0, R0, c7, c14, 1
        ADD     R0,R0,#CPU_CACHE_LINE_SIZE
        SUBS    R1,R1,#CPU_CACHE_LINE_SIZE
        BPL     elfArmFlushAndInvalidateCaches

        MOV     R0, #0
        MCR     p15, 0, R0, c7, c5, 6      /* BPIALL - INVALIDATE ENTIRE BRANCH PREDICTOR ARRAY */
        MCR     p15, 0, R0, c7, c5, 0      /* ICIALLU - INVALIDATE INSTRUCTION CACHE AND FLUSH BRANCH TARGET CACHE */
        DSB
        DMB
        ISB
        BX      LR
}


/**
 *
 * @Name:   elfMemCopy()
 *
 * @Description: This function re-implements the memcpy functionality.
 *               Optimized for large flash copy operation where PtrDest
 *               PtrSrc and Size are all mutiples of DWORD (4B)
 *
 * @param PtrDest - Address of memory (4B-aligned) to copy the image to
 * @param PtrSrc  - Address of image (4B-aligned) to copy from
 * @param Size    - Size of the image in bytes
 *
 * @note  This re-implements "memcpy" since the RT library functions are
 *        not initialized yet. (modeled after ARM C RT library implementation)
 *        Destroys non-volatile registers R4-R11 (in addition to R0-R3)
 *
 * @note  This function does not provide general-purpose copy functionality
 *        handling all alignment scenarios.
 *        All parameters MUST be 4B-aligned
 *
 * @note  Follows ARM AAPCS convention for arguments parsing
 *          Inputs    : R0 - Destination Address (PtrDest)
 *                      R1 - Source Address (PtrSrc)
 *                      R2 - Size in bytes (Size)
 *
 ******************************************************************************/
static __asm void elfMemCopy( void *PtrDest, void *PtrSrc, U32 Size )
{
    /* Preserve non-volatile registers used in this routine
     * R12 is pushed just to maintain 8-byte SP alignment
     * and this reg is not modified by this routine
     */
    PUSH   {R4-R12, LR}
    MOVS    R9,R2
    MOVS    R11,R2
    BXEQ    LR

    /* Copy 32 bytes at a time as long as R9 >= 32B */
memCpy32bLoop
    SUBS    R9,R9,#0x20
    LDMIACS R1!,{R2-R8, R10}
    STMIACS R0!,{R2-R8, R10}
    BCS     memCpy32bLoop

    /* Now R9 should be < 32B. R9[4:0] should be like 0b'vwxyz.
     * Shift vw into C and N */

    /* If "C" was set then copy 16 bytes more */
    LSLS    R2,R11,#28
    LDMIACS R1!,{R2-R5}
    STMIACS R0!,{R2-R5}

    /* If "N" was set then copy 8 bytes more */
    LDMIAMI R1!,{R2,R3}
    STMIAMI R0!,{R2,R3}

    /* Shift xy into C and N, if "C" is set copy 4 bytes more */
    LSLS    R2,R11,#30
    LDMIACS R1!,{R2}
    STMIACS R0!,{R2}

    /* Anything smaller than 4 bytes is not supported */
memCpy32bDone
    POP     {R4-R12,LR}
    BX      LR
}


/**
 *
 * @Name:   elfMemCmp()
 *
 * @Description: This function re-implements the memcmp functionality.
 *
 * @param PtrDest - Address of memory to compare
 * @param PtrSrc  - Address of memory to compare with
 * @param Size    - Size of the image
 *
 * @return BOOL Image comparison result.
 *              TRUE - Compared memories are same
 *              FALSE - Compared memories are different
 *
 * @note This re-implements "memcmp" since the RT library functions are not
 *       initialized yet.
 *
 * @note This function has multiple returns.
 *
 ******************************************************************************/
static BOOL elfMemCmp( void *PtrDest, void *PtrSrc, U32 Size )
{
    U32 cnt;

    if( ((U32)PtrDest & 0x3) || ((U32)PtrSrc & 0x3) || ((U32)Size & 0x3) )
    {
        U8 *ptrDest = PtrDest, *ptrSrc = PtrSrc;

        /* Do byte compare */
        for( cnt = 0; cnt < Size; cnt++ )
        {
            if( *ptrDest++ != *ptrSrc++ )
            {
                return FALSE;
            }
        }
    }
    else
    {
        U32 *ptrDest = PtrDest, *ptrSrc = PtrSrc;

        /* Do DWord compare */
        for( cnt = 0; cnt < (Size / 4); cnt++ )
        {
            if( *ptrDest++ != *ptrSrc++ )
            {
                return FALSE;
            }
        }
    }

    return TRUE;
}


/**
 *
 * @Name:   elfMemClear()
 *
 * @Description: This function re-implements the memclr functionality.
 *
 * @param PtrDest - Address of memory to clear
 * @param Size    - Size of the memory to clear
 *
 * @note  This re-implements "memclr" since the RT library functions are not
 *        initialized yet.
 *
 ******************************************************************************/
static void elfMemClear( void *PtrDest, U32 Size )
{
    /* No need to explicitly zero-out ZI/.bss sections
     * Atlas2 HW pre-initializes OCM memory before CPU is released from reset
     */
    U32 cnt;
    U8 *ptrDest = PtrDest;

    for( cnt = 0; cnt < Size; cnt++ )
    {
        *ptrDest++ = 0;
    }
}
