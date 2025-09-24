/***************************************************************************
 *                                                                         *
 *  (c) 2022 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  elfImage.h
 *          Title:  ELF Image protoypes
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
 * This file contains the declarations and prototypes for ELF file handling.
 *-------------------------------------------------------------------------
 */
#ifndef _ELF_IMAGE_H
#define _ELF_IMAGE_H

#include "basetype.h"

/* Enable below for debugging ELF loads */
// #define ELF_DEBUG

/** ELF structure definitions */

/** ELF type definitions */
typedef enum _ELF_TYPE
{
    ET_NONE     = 0,      /**< No file type */
    ET_REL      = 1,      /**< Re-locatable file */
    ET_EXEC     = 2,      /**< Executable file */
    ET_DYN      = 3,      /**< Shared object file */
    ET_CORE     = 4,      /**< Core file */
    ET_LOPROC   = 0xff00, /**< Processor-specific */
    ET_HIPROC   = 0xffff  /**< Processor-specific */
} ELF_TYPE;

/** ELF machine type definitions */
typedef enum _ELF_MACHINE_TYPE
{
    EM_NONE        = 0,  /**< No machine */
    EM_M32         = 1,  /**< AT&T WE 32100 */
    EM_SPARC       = 2,  /**< SPARC */
    EM_386         = 3,  /**< Intel Architecture */
    EM_68K         = 4,  /**< Motorola 68000 */
    EM_88K         = 5,  /**< Motorola 88000 */
    EM_860         = 7,  /**< Intel 80860 */
    EM_MIPS        = 8,  /**< MIPS RS3000 Big-Endian */
    EM_MIPS_RS4_BE = 10, /**< MIPS RS4000 Big-Endian */
    EM_ARM         = 40  /**< ARM/Thumb Architecture */
} ELF_MACHINE_TYPE;

/** ELF version definitions */
#define ELF_HDR_VERSION_INVALID     (0) /** Invalid version */
#define ELF_HDR_VERSION_CURRENT     (1) /** Current version */

/** Size of the ELF identifier */
#define ELF_IDENT_SIZE_BYTES        (16)

/** ELF flag - ELF header has entry point defined */
#define ELF_FLAG_HAS_ENTRY          0x02

/** 32 Bit ELF Header definition */
typedef struct _ELF32_HEADER
{
    U8  ElfIdent[ELF_IDENT_SIZE_BYTES]; /**< ELF identifier */
    U16 ElfType;                        /**< ELF type @ref ELF_TYPE */
    U16 ElfMachine;                     /**< ELF machine Type @ref ELF_MACHINE_TYPE */
    U32 ElfVersion;                     /**< ELF header version */
    U32 ElfEntry;                       /**< ELF entry point */
    U32 ElfProgHdrOff;                  /**< ELF program header offset */
    U32 ElfSecHdrOff;                   /**< ELF section header offset */
    U32 ElfFlags;                       /**< ELF Flags */
    U16 ElfHdrSize;                     /**< ELF header size */
    U16 ElfProgHdrSize;                 /**< ELF program header size */
    U16 ElfProgHdrCnt;                  /**< ELF program header count */
    U16 ElfSecHdrSize;                  /**< ELF section header size */
    U16 ElfSecHdrCnt;                   /**< ELF section header count */
    U16 ElfSecHdrStrIdx;                /**< ELF section index for section header strings */
} ELF32_HEADER, *PTR_ELF32_HEADER;

/** ELF Section types */
/* Defined as macros, as the higher values give compiler warning for enums */
#define SHT_NULL     (0)          /**< Invalid section */
#define SHT_PROGBITS (1)          /**< Program defined section */
#define SHT_SYMTAB   (2)          /**< Symbol table section */
#define SHT_STRTAB   (3)          /**< String table */
#define SHT_RELA     (4)          /**< Relocation entries with explicit addends */
#define SHT_HASH     (5)          /**< Symbol table hash */
#define SHT_DYNAMIC  (6)          /**< Dynamic linking information */
#define SHT_NOTE     (7)          /**< Additional information */
#define SHT_NOBITS   (8)          /**< Program defined section with no data */
#define SHT_REL      (9)          /**< Relocation entries without explicit addends */
#define SHT_SHLIB    (10)         /**< This section type is reserved but has unspecified semantics */
#define SHT_DYNSYM   (11)         /**< The section holds a symbol table */
#define SHT_LOPROC   (0x70000000) /**< Reserved for processor-specific semantics */
#define SHT_HIPROC   (0x7fffffff) /**< Reserved for processor-specific semantics */
#define SHT_LOUSER   (0x80000000) /**< Reserved for processor-specific semantics */
#define SHT_HIUSER   (0xffffffff) /**< Reserved for processor-specific semantics */

/** ELF section attributes */
/* Defined as macros, as the higher values give compiler warning for enums */
#define SHF_WRITE           (0x1)        /**< Section with writable data */
#define SHF_ALLOC           (0x2)        /**< Alloc only section, no space occupied in image */
#define SHF_EXECINSTR       (0x4)        /**< Section with executable machine instructions */
#define SHF_MASKPROC        (0xf0000000) /**< Reserved for processor-specific semantics */

/** Symbol type and attribute masks */
#define ELF32_ST_BIND(i)    ((i) >> 4)
#define ELF32_ST_TYPE(i)    ((i) & 0xF)
#define ELF32_ST_INFO(b, t) (((b) << 4) + ((t) & 0xF))

/** Symbol binding */
typedef enum _ELF_SYMBOL_BINDING
{
    STB_LOCAL  = 0,     /**< Local symbol */
    STB_GLOBAL = 1,     /**< Global symbol */
    STB_WEAK   = 2,     /**< Weak symbol */
    STB_LOPROC = 13,    /**< Reserved for processor specific semantics */
    STB_HIPROC = 15     /**< Reserved for processor specific semantics */
} ELF_SYMBOL_BINDING;

/** Symbol types */
typedef enum _ELF_SYMBOL_TYPE
{
    STT_NOTYPE  = 0,    /**< The symbol's type is not specified */
    STT_OBJECT  = 1,    /**< The symbol is associated with a data object,
                             such as a variable, an array, and so on */
    STT_FUNC    = 2,    /**< The symbol is associated with a function
                             or other executable code */
    STT_SECTION = 3,    /**< The symbol is associated with a section */
    STT_FILE    = 4,    /**< A file symbol has STB_LOCAL binding, its
                             section index is SHN_ABS, and it precedes
                             the other STB_LOCAL symbols for the file,
                             if it is present */
    STT_LOPROC  = 13,   /**< Reserved for processor-specific semantics */
    STT_HIPROC  = 15    /**< Reserved for processor-specific semantics */
} ELF_SYMBOL_TYPE;

/** Symbol table entry definition */
typedef struct _ELF_SYMTBL_ENTRY
{
    U32 SymName;        /**< Index for symbol name in string table */
    U32 SymValue;       /**< Symbol value */
    U32 SymSize;        /**< Symbol size in bytes */
    U8  SymInfo;        /**< Symbol type and attributes */
    U8  SymOther;       /**< Undefined */
    U32 SymShndx;       /**< Section header index relevant to symbol */
} ELF_SYMTBL_ENTRY, *PTR_ELF_SYMTBL_ENTRY;

/** ELF section header definition */
typedef struct _ELF_SECTION_HEADER
{
    U32 ElfSecName;      /**< Index for ELF section name */
    U32 ElfSecType;      /**< ELF section type */
    U32 ElfSecFlags;     /**< ELF section attributes */
    U32 ElfSecAddr;      /**< ELF section execution address */
    U32 ElfSecOffset;    /**< ELF section offset in image */
    U32 ElfSecSize;      /**< ELF section size in bytes */
    U32 ElfSecLink;      /**< ELF section header table index link */
    U32 ElfSecInfo;      /**< ELF section info */
    U32 ElfSecAddrAlign; /**< ELF section alignment requirements */
    U32 ElfSecEntSize;   /**< ELF section fixed size entry size */
} ELF_SECTION_HEADER, *PTR_ELF_SECTION_HEADER;

/** ELF program segment types */
/* Defined as macros, as the higher values give compiler warning for enums */
#define PT_NULL     (0)          /**< Unused. Used for empty segments */
#define PT_LOAD     (1)          /**< Loadable segment */
#define PT_DYNAMIC  (2)          /**< Dynamic linking information */
#define PT_INTERP   (3)          /**< Segment defining the interpreter */
#define PT_NOTE     (4)          /**< Auxillary information */
#define PT_SHLIB    (5)          /**< Reserved. Undefined semantics */
#define PT_PHDR     (6)          /**< Program header table details */
#define PT_LOPROC   (0x70000000) /**< Reserved for processor-specific semantics */
#define PT_HIPROC   (0x7fffffff) /**< Reserved for processor-specific semantics */

/** ELF program segment attributes */
/* Defined as macros, as the higher values give compiler warning for enums */
#define PF_X        (1)          /**< The segment may be executed */
#define PF_W        (2)          /**< The segment may be written to */
#define PF_R        (4)          /**< The segment may be read */
#define PF_MASKPROC (0xf0000000) /**< Reserved for processor-specific purposes */

/** ELF program header definition */
typedef struct _ELF_PROGRAM_HEADER
{
    U32 ElfPSegType;        /**< ELF program segment type */
    U32 ElfPSegOffset;      /**< ELF program segment offset in image */
    U32 ElfPSegVaddr;       /**< ELF program segment virtual load address */
    U32 ElfPSegPaddr;       /**< ELF program segment physical load address */
    U32 ElfPSegFilesz;      /**< ELF program segment size in image */
    U32 ElfPSegMemsz;       /**< ELF program segment size in memory */
    U32 ElfPSegFlags;       /**< ELF program segment attributes */
    U32 ElfPSegAlign;       /**< ELF program segment alignment requirements */
} ELF_PROGRAM_HEADER, *PTR_ELF_PROGRAM_HEADER;

/** Relocated Image map entry */
typedef struct _ELF_RELOC_MAP_ENTRY
{
    U32 ImgSectionAddr;     /**< Relocated address of the image section */
    U32 ImageSectionSize;   /**< Size of the image section */
} ELF_RELOC_MAP_ENTRY, *PTR_ELF_RELOC_MAP_ENTRY;

/** Final Image layout map */
typedef struct _ELF_RELOCATED_IMAGE_MAP
{
    U32 MaxEntries;                         /**< Maximum number of entries that can be added */
    U32 TotalEntries;                       /**< Total entries populated */
    PTR_ELF_RELOC_MAP_ENTRY PtrEntryTable;  /**< Pointer to the table of entries */
} ELF_RELOCATED_IMAGE_MAP, *PTR_ELF_RELOCATED_IMAGE_MAP;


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
        U32                         ImageSize);

#endif /* _ELF_IMAGE_H */
