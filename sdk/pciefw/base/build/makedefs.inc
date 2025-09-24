#***************************************************************************
#*                                                                         *
#*  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
#*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
#*                                                                         *
#***************************************************************************
#*
#*               Name:  makedefs.inc
#*              Title:  PCIFW Standard Definitions Makefile
#*         Programmer:  Harold L. Johnson
#*      Creation Date:  December 07, 2007
#*
#*  Version History
#*  ---------------
#*
#*  Date      Who   Description
#*  --------  ---   ------------------------------------------------------
#*  07/15/24  MS    DCSG01751753: Add PLDM Type2 support
#*  05/13/24  SS    DCSG01705416: Add smapi module to the include path
#*  08/18/23  PT    DCSG01379926: Changes to fix ramdebug compilation with smm
#*  03/22/23  PT    DCSG01452742: Fixed SMM compilation
#*  02/06/23  KB    DCSG01415119: CSET DCSG01379929-Fix SDK compilation
#*  01/03/23  SYI   DCSG01392321: Removed PMG TS library
#*  12/07/22  MS    DCSG01293530: Added SPDM lib support.
#*  12/05/22  PT    DCSG01314154: Added changes to integrate and build SMM
#*  12/01/22  KB    DCSG01363617: Add shal library support
#*  11/28/22  SS    DCSG01370418: Update CPU_TYPE to Cortex-A15.no_neon.no_vfp
#*  10/14/22  JA    DCSG01335158: Update makefile to generate a composite FW image with
#*                                SMM, FMC, FW Loader and Main FW image
#*  09/09/22  KB    DCSG01302701: Add security library support
#*  09/07/22  KD    DCSG01302595: Update for OOB library component name change
#*  07/26/22  LT    DCSG01275171: Remove the A0 XML file from B0 release package
#*  07/12/22  SS    DCSG01263653: Add support to use mbedTLS in SDK package
#*  07/05/22  VP    DCSG01212396: Update for path changes to library components in GIT repo
#*  06/14/22  KB    DCSG01221190: Forward FwFamily and Oemfamily to romimage.pl
#*                                from platform makefiles to populate the chained
#*                                header correctly
#*  04/25/22  SS    DCSG01146644: Add Mbed TLS Library support for Atlas2
#*  04/12/22  KD    DCSG01174413: Platform MFG XML base mode filename content update
#*  02/17/22  VP    DCSG01129416: Clean-up to remove atlas1 references
#*  01/21/22  PS    DCSG01083434: Update file names starting with pci4 to pci
#*  01/12/22  VP    DCSG01116400: Link ThreadX, NetX from external RO-components
#*  01/07/22  PS    DCSG01111173: Reemove support to calculate CRC for the FT/BL and SBR
#*  12/21/21  KB    DCSG01101836: Remove exposure of INC dir of oob and oobshim lib
#*  12/02/21  ASV   DCSG01088330: Include Platform ptrace SRC and INC Dir in SDK Package
#*  11/30/21  ASV   DCSG01088330: Include Platform version file in SDK Package
#*  11/25/21  ASV   DCSG01087306: Remove redundant platform directories
#*  11/04/21  KB    DCSG01040994: Add OOB shim library support
#*  10/25/21  MS    DCSG00945623: Replaced oobtype check with Atlas2 target macros
#*  10/22/21  LT    DCSG01003709: Add PIC_CODE macro to the default ASM_DEFINES
#*                                when building PIC object
#*  10/21/21  PS    DCSG00548440: Add support to calculate CRC for the FT/BL and SBR
#*  10/07/21  KB    DCSG01070402: Replaced oobtype check with Atlas2 target macros
#*  10/05/21  KB    DCSG01054295: Exclude PLDM library files, PLDM shim files
#*                                and build.sh file from SDK
#*  10/01/21  VP    DCSG01048777: Decide PTRACE lib inclusion in SDK conditionally
#*  07/26/21  KB    DCSG00946465: Add OOB library support
#*  06/08/21  VP    DCSG00952542: Updates to process SBR in XML format
#*  04/20/21  VP    DCSG00949214: CSET DCSG00327738: CL override to skip lib builds
#*  04/14/21  CA    DCSG00904892: Add SBR signing and FW SBR index table to existing SBR
#*  04/09/21  VP    DCSG00937183: Add A0 image workaround script
#*  03/23/21  KB    DCSG00930006: Atlas2- add new operating mode(BSW + FW)
#*  03/09/21  MC    DCSG00831326: Add PTrace support
#*  12/14/20  VP    DCSG00426471: Exclude COSIM image reloc script in SDK releases
#*  11/18/20  VP    DCSG00426464: Generate RAM, Flash images for COSIM
#*  11/18/20  PS    DCSG00427570: Add SPI Lib as component
#*  08/20/20  SR    DCSG00315994: Atlas2 A15 build changes added
#*  08/14/20  SR    DCSG00320610: Changed crypto and spi library API path
#*  08/04/20  SR    DCSG00311089: Atlas2-Make file changes for new source code tree
#*  08/03/20  VP	DCSG00310666: Build TS, VS (or both) PMG based on targets
#*  07/21/20  SAN   DCSG00299473: Add rule to dynamically create platformVer.h
#*  06/23/20  KD    DCSG00240200: Common PLDM library integration with Atlas FW
#*  02/12/20  SAN   PEXSW-1610: Additional cleanup of build output
#*  01/21/20  MS    PEXSW-1581: Add PLDM 'FW update' lib module include path
#*  12/30/19  MS    PEXSW-316: Added PLDM Type 5 support(Common Framework)
#*  12/16/19  MS    PEXSW-1555: Fixed bug in PLDM Firmware generating file
#*  12/03/19  MS    PEXSW-319: Add support to create PLDM Firmware image
#*  11/08/19  PS    PEXSW-1499: Incremental build fails checksum validation
#*  10/30/19  PS    PEXSW-1438: Package Expansion ROM into FW image
#*  08/05/19  MS    PEXSW-323: Added PLDM Type 2 support(Common Framework)
#*  07/30/19  VP    PEXSW-1341: Remove BP from VPATH for compact bld banner msg
#*  05/24/19  VP    PEXSW-1170: Build Backplane as a library
#*  05/23/19  PU    PEXSW-1196: Add flags to work around license server problems
#*  04/29/19  PU    PEXSW-1129: Remove Old Release Notes from source archive
#*  03/05/19  MS    PEXSW-877: Added PLDM Common Framework to Atlas package
#*  02/24/19  KF    PEXSW-868: Allow signing with 'Update' keys
#*  02/05/19  VP    PEXSW-912: Added backplane module to source package
#*  01/24/19  KF    PEXSW-857: Allow signing with HSM keys & Private test Keys
#*  01/01/19  SRD   PEXSW-50: Added backplane compilation support
#*  12/23/18  KF    PEXSW-802: Add signing to Firmware
#*  12/11/18  KF    PEXSW-542: Add signing to Bootloader
#*  10/01/18  HR    PEXSW-558: Removed backplane compilation support
#*  09/18/18  PU    PEXSW-367: Define MACHTYPE to use 'uname -m' rather than env
#*  08/28/18  SAN   PEXSW-202: Remove PCIe Mgr mistakenly added to explicit build
#*  07/16/18  PU    PEXSW-310: Modify SDK Source and Restricted Source contents
#*  07/03/18  SAN   PEXSW-366: For 64-bit Windows, use native g4Xmfg_x64.exe
#*  06/22/18  PU    PEXSW-250: Replace g3Xmfg to use g4Xmfg
#*  03/21/18  KAM   SCGCQ01641443: Update the logic to automatically calculate
#*                  the value for FLASH_BASE_CODE_ADDRESS_OFFSET_OPTION to aid
#*                  in boot loader debugging.
#*  03/06/18  PU    SCGCQ01607988: Add AXF_LDRNAME to support rdk and other
#*                  future platforms.
#*  03/05/18  VP    SCGCQ01319529: Updated Flash Code Base Address for the SBR size
#*  12/14/17  JM    SCGCQ01533595: Remove make requirement for FPGA=1 or
#*                  COSIM=1 to be present when making the firmware.
#*  11/20/17  PU    SCGCQ01509459: Enhance Build Rules for building on
#*                  Linux platforms
#*  09/13/17  BP    SCGCQ01449235: Change image ID value
#*  08/21/17  BP    SCGCQ01415057: Added CUSTOMIMAGE constant.
#*  08/01/17  BP    SCGCQ01374712: Added SBR source files to output.
#*  07/18/17  BH    SCGCQ01374695: Removed SBR from the flash table/SBR/boot
#*                  loader image, created two new SBR images w/Header (one
#*                  for base mode and one for synthetic mode), then have the
#*                  final builds for base/synthetic concatenate the appropriate
#*                  SBR image.
#*  06/01/17  JM    SCGCQ01357895: Allow Verbose option to display XMFG version
#*                  while make is doing a build.
#*  05/16/17  BH    SCGCQ01345729: Removed Secure Boot ROM build target
#*  05/10/17  DJG   SCGCQ01332193: Restored NetX build support.
#*  02/01/17  BH    SCGCQ01255690: Added status image to the FW build
#*                  and modified bootloader build, which now includes a
#*                  specially compiled version of fwHeader.
#*  12/16/16  BH    SCGCQ01218680: Atlas support for Secure Boot ROM
#*  10/28/16  BP    SCGCQ01205038: Dual image and configuration file outputs
#*                  for Base Mode and Smart Switch Mode.
#*  08/31/16  SAN   SCGCQ01172197: Updates to better support Cosim/Veloce
#*  08/09/16  KAM   SCGCQ01156567: Updated for Atlas with new .xsd file
#*                  name reference.
#*  04/19/16  BP    SCGCQ01051249: Add support for dox (Doxygen) build.
#*  02/22/16  KAM   SCGCQ01034305: add support for default nvdata in a RAM image.
#*  01/31/16  SAN   SCGCQ01021972: Add synchronization for multi-threaded build
#*  01/25/16  KAM   SCGCQ01024257: Updates for new firmware payload model
#*  12/22/15  SAN   SCGCQ00999719: Fix some global defs not added to CDEFs
#*  12/10/15  JM    SCGCQ00992969: Fix compiler/linker error which
#*                  complained that FLASH address was not aligned on a
#*                  8 byte boundary.
#*  09/30/15  BP    SCGCQ00926666: Added compile support for spilib
#*  08/11/15  SAN   SCGCQ00898136 - Defect: change '$$(ECHO)' --> '$(ECHO)'
#*                  in failure instances.
#*  07/07/15  SAN   SCGCQ00883581 - Remove display of command-lines, etc
#*                  for clearer build outputs. Use 'V=1' for verbose output.
#*  04/23/15  KAM   SCGCQ00834208 - Added a variable for COSIM and added
#*                  a check to ensure either FPGA=1 or COSIM=1.
#*  04/14/15  MJK   SCGCQ00845787 - Updates for including MPI and FMU code.
#*  03/04/15  KAM   SCGCQ00831541 - Update from using a directory listing
#*                  to search for libraries and instead use a static list.
#*  03/02/15  KAM   Initial version for Tiger based on Cub.
#*
#*
#* Description
#* ------------
#*      This is part of the PCIFW Makefile.
#*-------------------------------------------------------------------------
#*
#
#       NOTES:
#
#       This makefile is intended to be included as part of another makefile
#       and has the standard definitions used by all the other makefiles
#
#       By default, the output will not display command-lines. For verbose
#       output to see full command-lines, define the variable V, either when
#       make is invoked or in the environment. For example:
#            "make evalfw.ramdebug V=1"
#
#       The following executable programs must also be in the operating system
#       executable path or must have environment variables pointing to them:
#
#               armcc                   ; ARM C Compiler, v5.x
#               armasm                  ; ARM Macro Assembler, v5.x
#               armlink                 ; ARM Linker, v5.x
#               fromelf                 ; ARM fromelf tool
#               make                    ; GNU Make
#               perl                    ; Perl interpreter
#               doxygen                 ; Doxygen source code documentator
#               ccarm                   ; GHS compiler driver
#               ax                      ; GHS librarian
#               gmemfile                ; GHS elf to bin tool
#

#****************************************************************************
# Set key path's based on what might have been supplied
#****************************************************************************

#
# MAKEFLAGS is a special variable name for GNU make and when set the values
# set take effect just as if the parameter was entered on the command line.
# --no-builtin-rules turns off all GNU 'default' implicit build rules.  This
# is done to make sure that only the rules defined in the set of makefiles
# for this project are used.
#
ifndef MAKEFLAGS
    MAKEFLAGS = --no-builtin-rules
else
    MAKEFLAGS += --no-builtin-rules
endif

# If cleaning, group output per target, otherwise, per line
ifneq ($(findstring clean, $(MAKECMDGOALS)),)
    MAKEFLAGS += --output-sync=recurse
else
    MAKEFLAGS += --output-sync=line
endif

#****************************************************************************
# Conditionals based on verbose mode
#
#  V=1: Verbose build
#       Commands will be displayed
#	    Enable verbose mode in PERL scripts
#
#  V=0 (or V is not defined): Quiet build (Default)
#****************************************************************************

# Keep make as quiet as possible by default
VERBOSE := 0

# Set VERBOSE if 'V' is defined in ENV or make command line
ifneq ($(origin V),undefined)
	VERBOSE := $(V)
endif

ifneq ($(VERBOSE),0)
    # Treat any non-zero value to mean verbose
	VERBOSE := 1

    # Add extra verbose prints from the perl scripts
    SCRIPTVERBOSE=-d1

    # Add empty line between commands for distinction
    OPT_EXTRA_LF = $(ECHO) ''
else
    # Conditional used to hide command-lines in non-verbose mode
    OPT_DISP=@

    # Keep the perl scripts as quiet as possible
    SCRIPTVERBOSE=
endif


#
# One or both the BASEPATH or ROOTPATH variable needs to be set by the makefile
# that uses and includes makedefs.inc
#
ifdef BASEPATH

    # If ROOTPATH wasn't defined and BASEPATH is defined then define ROOTPATH
    # as being one level above BASEPATH
    ifndef ROOTPATH
        ROOTPATH = $(BASEPATH)/..
    endif

else

    # if the BASEPATH isn't defined but ROOTPATH is defined then define BASEPATH
    # as being one level up from root.
    ifdef ROOTPATH
        BASEPATH = $(ROOTPATH)/base
    else
        # If neither BASEPATH or ROOTPATH is defined then halt and report an error
        $(error BASEPATH or ROOTPATH must be defined in the makefile)
    endif

endif

#
# Variable used to pass overrides to a sub-make.
# Typically used by platform specific debug and release targets
#
SUBMAKE_VARIABLE_OVERRIDE = DEBUG="$(DEBUG)" TEST="$(TEST)" C_OPTIONS_OPT="$(C_OPTIONS_OPT)" \
        CDEFS="$(CDEFS)" OUTPATH="$(OUTPATH)" LIBS="$(LIBS)" R_FLAG="$(R_FLAG)" \
        OEM_FLAG="$(OEM_FLAG)" FWFAMILY_FLAG="$(FWFAMILY_FLAG)" C_SRC="$(C_SRC)" \
        SHAL_LIB_FW_FILTER="$(SHAL_LIB_FW_FILTER)"


# flag for genfwver.pl perl script to pass the developer number from the commandline
FW_DEV_FLAG=/d


#****************************************************************************
# Set General Vars
#****************************************************************************

EMPTY=
SPACE=$(EMPTY) $(EMPTY)
COMMA=,

# Global debug option
ifndef debug
    ifndef DEBUG
        DEBUG=0
    endif
else
    DEBUG=$(debug)
endif

# Add to global C compiler parameters
CDEFS += -DDEBUG=$(DEBUG) -DFPGA=0

# Default COSIM option to 0
ifeq ($(origin COSIM),undefined)
    COSIM=0
endif

# Add definition to default C compiler parameters
CDEFS += -DCOSIM=$(COSIM)

# Add definition to default assembler parameters
ASM_OPTIONS += $(PREDEFINE) "COSIM SETA $(COSIM)"
# Custom option to specify SPI library-specific debug level
#
# Set SPI_DEBUG_LEVEL to one of the following valid values:
#     0: <DEFAULT> Debug logging disabled
#     1: Minimal information & error logging
#     2: Full debug logging
#

ifdef SPI_DEBUG_LEVEL
    # Get current defined level
    SDL = $(SPI_DEBUG_LEVEL)

    # Verify valid value & disable otherwise
    ifneq ($(SDL),2)
        ifneq ($(SDL),1)
            ifneq ($(SDL),0)
                # Default to no debug
                SDL = 0
            endif
        endif
    endif

    # Add debug level definition
    CDEFS += -DSPI_DEBUG_LEVEL=$(SDL)
endif


#****************************************************************************
# Environment variable checks
#****************************************************************************

# The DOXYGENPATH value is used to locate DOXYGEN
DOXYGENPATH  := $(if $(DOXYGENPATH), $(subst \,/, $(DOXYGENPATH))/)

# The LATEXPATH value is used to locate pdflatex which is used to generate the
# PDF version of the API documentation
PDFLATEXPATH := $(if $(PDFLATEXPATH), $(subst \,/, $(PDFLATEXPATH))/)

# The PERLPATH value is used to locate PERL
PERLPATH     := $(if $(PERLPATH), $(subst \,/, $(PERLPATH))/)

# The PYPATH value is used to locate PYTHON
PYPATH       := $(if $(PYPATH), $(subst \,/, $(PYPATH))/)

# The MAKESHELLBINPATH value is used to locate shell utilities (i.e. RM, MKDIR, RMDIR)
MAKESHELLBINPATH := $(if $(MAKESHELLBINPATH),$(subst \,/,$(MAKESHELLBINPATH))/)


#****************************************************************************
# MACRO DEFINITIONS:
#****************************************************************************

# Tools
DOXYGEN := $(DOXYGENPATH)doxygen
LATEX   := $(OPT_DISP)$(PDFLATEXPATH)pdflatex
PERL    := $(PERLPATH)perl
PYTHON  := $(PYPATH)python

# OS Commands
ECHO    := @echo
CD      := cd
PWD     := pwd
CP      := $(MAKESHELLBINPATH)cp -f
MV      := $(MAKESHELLBINPATH)mv
RM      := $(MAKESHELLBINPATH)rm -f
CHMOD   := $(MAKESHELLBINPATH)chmod
CHMODRW := $(PERL) -e "chmod 0666, @ARGV;"
MKDIR   := $(MAKESHELLBINPATH)mkdir -p
RMDIR   := $(MAKESHELLBINPATH)rmdir
CAT     := $(MAKESHELLBINPATH)cat
TAR     := $(MAKESHELLBINPATH)tar
GZIP    := $(MAKESHELLBINPATH)gzip -f
ZIP     := $(MAKESHELLBINPATH)7z a -mx9
GENPLDMFW_NAME = genFwImageWithPldm
OSTYPE := $(shell uname -s)
ifeq ($(OSTYPE),Linux)
    GENPLDMFW    := ./$(GENPLDMFW_NAME)
else
    GENPLDMFW    := ./$(GENPLDMFW_NAME).exe
endif

# SDK bundle root path to include common PLDM library
SDK_ROOTPATH := $(ROOTPATH)/..


# Date is used to print the current date/time, stderr is redirected into date in case
# the Windows version of date is executed since the Windows version of date requires
# an input or it pauses.
DATE    := $(MAKESHELLBINPATH)date <&2

# GNU Make command line options passed to all sub-makes
#
MAKEOPTS = --no-print-directory

#****************************************************************************
# ARM COMPILER v5.x SPECIFIC DEFINITIONS:
#****************************************************************************

INCPATHDELIMIT   = $(COMMA)
LIBPATHTOKENFROM = $(SPACE)
LIBPATHTOKENTO   = $(EMPTY)

# The library file extention.  ARM RVDS uses .lib
LIB_EXT = lib
LIB_TARGETS = $@

# The TOOL_PATH value is used to locate the ARM tools
TOOL_PATH := $(if $(TOOL_PATH), $(subst \,/, $(TOOL_PATH))/)

# ARM Compiler v5 Toolchain
CC      := $(OPT_DISP)$(TOOL_PATH)armcc --arm
TCC     := $(OPT_DISP)$(TOOL_PATH)armcc --thumb
AS      := $(OPT_DISP)$(TOOL_PATH)armasm
LD      := $(OPT_DISP)$(TOOL_PATH)armlink
AR      := $(OPT_DISP)$(TOOL_PATH)armar
BIN     := $(OPT_DISP)$(TOOL_PATH)fromelf

# ARM, GNU or GHS (Current build environment supports only ARM toolchain)
TOOL_VND_STR = ARM
TOOL_VER     = $(shell $(TOOL_PATH)armcc --version_number)

# Grep compiler version string by looking for "Component: xxx"
TOOL_VER_STR = $(shell $(TOOL_PATH)armcc --vsn | grep Component| cut -d' ' -f2-)

# If not able to get compiler string, try grep for "build", present in older version
ifeq ($(TOOL_VER_STR),)
    TOOL_VER_STR = $(shell $(TOOL_PATH)armcc --vsn | grep -i build)
endif


# This perl command is used to create the auto-depend file that is used
# by this makefile.
#
# First replace all backslash with forward slash for consistency.
# Second break the object from the source file
# Next strip the path from the object file
# Finally print the pathless object filename with the full path of the source
#       file but only if the full source path does NOT have a drive letter.
#       Drive letter are typically only seen in the source path for the ARM
#       runtime library include files and it is unlikely that these files
#       will be modified so it is not important to include the library include
#       files in the dependency list.  Use make clean followed by a normal
#       make if a runtime library include file is indeed modified to insure
#       all dependencies are remade.
PERL_MAKE_DEPEND_FILE = -n -e "s!\x5c!/!g; s!^(.*: )(.*\$$)!\$$2!; \$$1 =~ m!.*/(.*: )!; print \$$1 . \$$_ if not m!.:.*/.*!"

# Common ARM RV Options

#
# Note: PIC denotes Position Independent Code
#
#
# C Compiler OPTIONS Note
# --licretry : Retries to invoke the license up to 10 times when it sees an error/warning.
# 9931 Diag warning is being suppressed when a license is close to expiration date (within 30 days)
# 9933 Diag warning is being suppressed when all licenses are being used and the request is queued.
#
ARM_CPU_TYPE   = Cortex-A15.no_neon.no_vfp

C_OPTIONS     = -c --split_sections --apcs /interwork --asm --interleave -g \
                -I $(INCLUDEPATH) --fpu none --cpu $(ARM_CPU_TYPE) $(C_OPTIONS_WARN) \
                $(C_OPTIONS_OPT) --licretry --diag_suppress=9931,9933
C_OPTIONS_PIC = --apcs /ropi

# Arguments for COMPILER options
# $1 - Compiler options (general)
# $2 - Compiler definitions
# $3 - Output file
# $4 - Dependency file
# $5 - Diagnostics file (ignored - since it is automatically generated in ARM RV)
# $6 - Input files
# $7 - Cleanup file (ignored - automatic cleanup done by ARM RV)
BUILD_C_ARGS=$1 $2 -o $3 --depend $4 $6

# No need to rename dependency file in ARM RV
RENAME_DEPEND_FILE=

#
# ASM OPTIONS Note
# --licretry : Retries to invoke the license up to 10 times when it sees an error/warning.
# 9931 Diag warning is being suppressed when a license is close to expiration date (within 30 days)
# 9933 Diag warning is being suppressed when all licenses are being used and the request is queued.
#
# Optionally enable below assembler warnings to enforce more stricter guidelines and sanity checks
# 1206 to warn when stack push/pop do not list the registers in increasing register number order
# 1645 to warn anytime assembler chooses to substitute a new instruction over what is in the file
# 1546 to warn about stack pointer updates that violates 8-byte stack alignment

ASM_OPTIONS     += --apcs /interwork --fpu None --cpu $(ARM_CPU_TYPE) -g -i $(INCLUDEPATH) --pd "__arm__ SETA 1" \
                   --licretry --diag_suppress=9931,9933 --diag_warning=1206
ASM_OPTIONS_PIC += --apcs /ropi



#
# The L6314W warning is being suppressed because our scatter load file contains empty
# sections.
# The L6220E error is being suppressed because of an arm linker bug that causes it to
# exceed the limit but not exceed the real segment space. That problem will be
# caught by error L6221E.
# --licretry : Retries to invoke the license up to 10 times when it sees an error/warning.
# 9931 Diag warning is being suppressed when a license is close to expiration date (within 30 days)
# 9933 Diag warning is being suppressed when all licenses are being used and the request is queued.
#
LINK_OPTIONS  = --info sizes,totals,unused,veneers --remove --map --symbols \
                --callgraph --debug --no_legacyalign --diag_suppress L6314W,L6220E,L6329W,9931,9933 --licretry

# Arguments for LINK options for loader image
# $1 - Link options
# $2 - Assembler predefine
# $3 - Linker predefines
# $4 - Entry point for the image
# $5 - Diagnostics file
# $6 - Scatter-loading description file
# $7 - Output file
# $8 - Dependency libraries
# $9 - Input files
BUILD_LOADER_LINK_ARGS =$1 --pd=$2 $3 --entry $4 --list $5 --scatter $6 --output $7 $8 $9

# Arguments for LINK options for firmware file
# $1 - Link options
# $2 - Linker predefines
# $3 - Entry point for the image
# $4 - Diagnostics file
# $5 - Scatter-loading description file
# $6 - Output file
# $7 - Dependency libraries
# $8 - Input files
BUILD_FW_LINK_ARGS =$1 $2 --entry $3 --list $4 --scatter $5 --output $6 $7 $8


ARFLAGS         = -cr

# Arguments for BIN options
# $1 - Input file
# $2 - Output file
BUILD_BIN_ARGS =--bin $1 --output $2

DEBUG_OPTIMIZATION_OPTION = -O1 -Ospace
RELEASE_OPTIMIZATION_OPTION = -O3 -Ospace

#
# scatter load file(.ld) file has #include to include one of the C header file from core/inc folder
# This armlink predefine option is used to pass the INCLUDEPATH to armCC so that armCC
# preprocess #include with right INCLUDEPATH
#
LINK_PREDEFINES += --predefine="-I$(COREINCPATH)"



#
# PERL_MAKE_LIB_CHECK is a complex script that takes a list of "source"
# files/directories plus a list of "target" files/directories and finds
# the date of the last written file from the "source" list and the oldest
# written file from the "target" list and compares to see if there is a
# "source" file that is newer than the oldest "target" file. This script
# also takes parameters for what to output if "yes" there is a newer source
# and "no" if there isn't a newer source. If there are no targets found then
# the -y output is used.

#
# This script is used in the library make files to decide if there is any
# source files (src, api, inc directories) that is newer than the libraries
# in the lib directory.  If so then it will build the libraries.
#
# It is important to note that any directory supplied will be checked as
# well as all subdirectories below the supplied directory.
#
# This script is used to keep from building the SDK libraries if no source
# changes have been made.  This differs from the normal MAKE process in that
# the intermediate objects files don't exist and MAKE will always make the
# intermediate files when they don't exist regardless of if the final target
# library is newer than all the source objects.
#
# This make is easier for OEMs to use the Avago built and tested libraries rather
# than always rebuilding them.
#
# The command line arguments are in the form:
# <source files/dirs list> -t <target files/dirs list> -y <yes output> -n <no output>
#
# The list of source and target are space separated file names or directory names
# The output for yes is one or more keywords
# The output for no is one or more keywords
#
PERL_MAKE_LIB_CHECK = \
-e "sub doObj {  \#Parms: obj, lastDate, compareType" \
-e "  my @dirObj, \$$date, \$$lastDate = @_[1], \$$compareType = @_[2];" \
-e "  if (-d @_[0]) { @dirObj = <@_[0]/*> } \#Files in Dir" \
-e "  else { @dirObj[0] = @_[0] } \#not Directory" \
-e "  foreach (@dirObj) { \#doObj() recursively called" \
-e "    if (-d) { \$$lastDate = doObj(\$$_, \$$lastDate, \$$compareType) }" \
-e "    else {" \
-e "      \$$date = (stat(\$$_))[9];" \
-e "      if (\$$compareType == 0) { \#Find newest file" \
-e "        \$$lastDate = (\$$lastDate > \$$date) ? \$$lastDate : \$$date;" \
-e "      }else { \#Find oldest file" \
-e "        \$$lastDate = (\$$lastDate < \$$date) ? \$$lastDate : \$$date;" \
-e "  } } } return \$$lastDate; }" \
-e "my \$$srcDate = 0, \$$opt = 0, \$$targDate = (~0), @srcList, @targList," \
-e "  @yesList, @noList;" \
-e "foreach (@ARGV) { \#Parse command line" \
-e "  if    (/-t/) { \$$opt = 1 }" \
-e "  elsif (/-y/) { \$$opt = 2 }" \
-e "  elsif (/-n/) { \$$opt = 3 }" \
-e "  elsif (\$$opt == 0) { push(@srcList, \$$_) }" \
-e "  elsif (\$$opt == 1) { push(@targList, \$$_); }" \
-e "  elsif (\$$opt == 2) { push(@yesList,  \$$_); }" \
-e "  elsif (\$$opt == 3) { push @noList, \$$_ } }" \
-e "foreach (@srcList) { \$$srcDate  = doObj(\$$_, \$$srcDate,  0) }" \
-e "foreach (@targList) { \$$targDate = doObj(\$$_, \$$targDate, 1) }" \
-e "if(\$$targDate == (~0) || \$$srcDate > \$$targDate) { print @yesList }" \
-e "else { print @noList }"

# Script using PERL_MAKE_LIB_CHECK
#
# Example: $(MAKE_LIB_CHECK_SCRIPT) file1 file2 dir1 dir2 -t target1 target2 -y yes ouput -n no output
#
MAKE_LIB_CHECK_SCRIPT = $(PERL) $(PERL_MAKE_LIB_CHECK)


#
# PERL_RM_LIST_VERBOSE is a somewhat complex perl script that recursively deletes files and sub-directories
# given a list of files/directories on the command line.
#
PERL_RM_LIST_VERBOSE  = \
-e "sub rm{ print qq(Removing \$$_\n);" \
-e "  if(-d){rmdir \$$_}" \
-e "  else{unlink \$$_} }" \
-e "sub doDir{ foreach (@_){" \
-e "  my @files=<\$$_/*> if -d;" \
-e "  foreach(@files){" \
-e "    if(-d){doDir(\$$_)}" \
-e "    else{rm(\$$_)}" \
-e "  } rm(\$$_); } }" \
-e "foreach(@ARGV){" \
-e "  if(-d){doDir(\$$_)}" \
-e "  else{rm(\$$_)} }"

#
# Script using PERL_RM_LIST_VERSION
#
# Example: $(RMDIR_SCRIPT) dir1 dir2 ...
#
RMDIR_SCRIPT = @$(PERL) $(PERL_RM_LIST_VERBOSE)

#
# PERL_MKDIR_LIST is a perl script that makes a list of directories.  It is important to list any
# directory hierarchy in the order to be made.  For instance "out out\debug" since out\debug requires
# out to exist.  If neither directory exist then "out\debug out" will fail to create out\debug.
#
PERL_MKDIR_LIST       = -e "foreach(@ARGV) {mkdir \$$_ unless -d}"
MKDIR_SCRIPT          = $(PERL) $(PERL_MKDIR_LIST)

# The PERL_FW_FILE_SIZE_CMD command determines the filesize of the supplied
# filename on the command line.
#
PERL_FW_FILE_SIZE_CMD = -e "print ((stat(@ARGV[0]))[7] + @ARGV[1]);"

# These perl commands are used to create a copy of the configuration file
# with the base mode option set. It changes the OperatingMode field within
# the pagePcieSwitch page to Base mode with FW (mode = 2).
#
# Use it with the following form:
#    $(PERL) $(PERL_BASE_MODE_XML) < input.xml > base_mode_output.xml
PERL_BASE_MODE_XML = -e \
    'while(<STDIN>) { $$txt = $$txt . $$_ } \
     $$txt =~ s/(<pagePcieSwitch>.*<OperatingMode>\s*)\w+(\s*<\/OperatingMode>.*<\/pagePcieSwitch>)/$${1}02$$2/s; \
     print $$txt;'

#****************************************************************************
# Set list of libraries
#****************************************************************************

# LIBROOTDIRS is a list of relative paths to the starting points for a library search
#
# Libraries are determined by looking for a 'lib' directory where in the
# same directory as the 'lib' entry there is also a makefile file entry.
# Furthermore a check is made to see if the lib directory contains files and
# if so, are all the files read-write
#
ifndef LIBROOTDIRS
    LIBROOTDIRS = $(BASEPATH)/hal \
                  $(BASEPATH)/ses \
                  $(BASEPATH)/pciemgrvs \
                  $(BASEPATH)/backplane \
                  $(BASEPATH)/security \
                  $(BASEPATH)/oobshim \
                  $(BASEPATH)/externallibs/ooblib \
                  $(BASEPATH)/externallibs/spdmlib \
                  $(BASEPATH)/externallibs/ptracelib \
                  $(SDK_ROOTPATH)/atlassmm/shal
endif


# This perl command is used to find all directories with a lib directories
# by scanning the supplied list of starting directories.  This perl program
# has one subroutine and is passed entirely on the command line.
#
PERL_FIND_LIBS = $(PERL) -e "sub findLib" \
-e "{" \
-e "   my @files;" \
-e "   my \$$path=shift(@_);" \
-e "   \# Get all filesystem entries" \
-e "   \$$path = \$$path.'/' if \$$path ne '';" \
-e "   @files = <\$$path*>;" \
-e "   \# Examine each directory" \
-e "   foreach (grep(-d,@files))" \
-e "   {" \
-e "      if (\$$_ =~ m!.*/lib\$$!i)" \
-e "      {" \
-e "         \$$path =~ s!(.*)/\$$!\$$1!;" \
-e "         push @libs,\$$path;" \
-e "      }" \
-e "      else" \
-e "      {" \
-e "         findLib(\$$_);" \
-e "      }" \
-e "   }" \
-e "}" \
-e "findLib(\$$_) foreach @ARGV;" \
-e "print qq(\$$_ ) foreach @libs;"

# PERL_CHECKFOR_LIB_RW is a perl script used to check the directories passed
# on the command line for either an empty lib directory or
# a lib directory where all files are read-write.
#
PERL_CHECKFOR_LIB_RW = -e "use filetest 'access';foreach \$$dir (@ARGV) {" \
-e "@fileLst=grep(-f,<\$$dir/lib/*>); if(@fileLst) {" \
-e "foreach \$$file (@fileLst) {" \
-e "print qq(\$$dir ) if -w (\$$file); last;}}" \
-e "else {print qq(\$$dir );}}"


# PERL_CHECKFOR_MAKE is a perl script used to check the directories passed
# on the command line for a makefile.
#
PERL_CHECKFOR_MAKE = -e "foreach \$$dir (@ARGV) {" \
-e "@fileLst=grep(-f,<\$$dir/\\/*>); if(@fileLst) {" \
-e "foreach \$$file (@fileLst) {" \
-e "if (\$$file =~ m!makefile\$$!i) {print qq(\$$dir ); Last;}}}}"


#
# The getLastWord variable is used by the below $(call ) function
#
getLastWord = $(word $(words $(1)),$(1))

# For performance the below variables are set using the := to minimize
# the number of times make will shell to build the macro value.
#
# ALL_LIB_DIRS is a list of all directories that contain a 'lib' directory
#
# ALL_LIB_DIRS is further processed to generate specific library groupings
#
ALL_LIB_DIRS := $(shell $(PERL_FIND_LIBS) $(LIBROOTDIRS))
#
# LIBRWDIRS lists all the directories where the files in
# the 'lib' directory are read-write.
#
# The partial path from the starting search directory is included.
#
LIBRWDIRS := $(shell $(PERL) $(PERL_CHECKFOR_LIB_RW) $(ALL_LIB_DIRS))
#
# LIBMAKEDIRS lists all the directories that have makefiles.
#
# The partial path from the starting search directory is included.
#
LIBMAKEDIRS := $(shell $(PERL) $(PERL_CHECKFOR_MAKE) $(LIBRWDIRS))
#
# LIBNAMES is a list of all the library directory names without any path.
#
# This list of names is used to determine what library may be built.
#
LIBMAKENAMES := $(filter-out $(LIB_TO_EXCLUDE_BUILD), $(foreach path,$(LIBMAKEDIRS),$(call getLastWord,$(subst /,$(SPACE),$(path)))))

#
# LIB_PATHS contains all the 'lib' directories that either have zero files
# or contains at least 1 file that fits the expected  library naming scheme
# for SDK libraries.  This should exclude 3rd party libraries used and
# supplied with the SDK.
#
LIB_PATHS_ALL := $(foreach dir, $(ALL_LIB_DIRS),$(if $(words $(wildcard $(dir)/lib/*)) = 0 || \
$(words $(wildcard $(dir)/lib/$(call getLastWord,$(subst /,$(SPACE),$(dir)))*)) > 0, $(dir), ))

# Exclude PMG from the LIB_PATHS. Each library and platform will add the API folder
# for the configured PMG library when their respective makefiles are invoked
DONT_USE_LIBS = pciemgrvs shal shalsmm $(LIB_TO_EXCLUDE_BUILD)

#
# Filter out any libraries that we've been asked not to include
#
LIB_PATHS = $(foreach path, $(LIB_PATHS_ALL), \
$(if $(filter-out $(DONT_USE_LIBS), $(call getLastWord,$(subst /,$(SPACE),$(path)))),$(path),) )

# To identify the specific PMG library that platforms need to link with
PMG_LIB_PATH = $(filter %$(PMGLIB),$(LIB_PATHS_ALL))

# To include the correct SHAL (shal or shalsmm based on whether main fw or loader
# is being built), get the paths and exclude them from the include paths.
# SHALSMM_LIB is meant for secure components like SMM, FMC and loader
# SHALFW_LIB is meant for non-secure component like main FW
SHALSMM_LIB_PATH = $(filter %shalsmm,$(LIB_PATHS_ALL))
SHALFW_LIB_PATH = $(filter %shal,$(LIB_PATHS_ALL))
SHAL_LIB_PATHS = $(SHALSMM_LIB_PATH) $(SHALFW_LIB_PATH)

# LIB_NAMES is a list of all the library names without any path and with
# or without source and a makefile.
#
# This list of names is used to build the linkable library list dynamically
#
#LIB_NAMES = $(foreach path,$(LIB_PATHS),$(call getLastWord,$(subst /,$(SPACE),$(path))))
#LIB_NAMES     = $(filter-out build, $(foreach path,$(LIBDIRS),$(call getLastWord,$(subst /,$(SPACE),$(path)))))
#LIB_NAMES       = hal ses pciemgrvs pldmlib backplane spdmlib
#LIB_NAMES_BASE  = halbase ses pciemgrvs pldmlib backplane spdmlib
#
# LIB_NAMES is no longer used, but has been left here in case it is needed
# at a later date


# Common Options

#
# Create -c, gzip -z, verbose -v, change directory -C, tar filename -f
#
# Change to the component parent directory when creating a tar
#

# ARM RVDS tar
TAR_CREATE_OPT = -C $(SDK_ROOTPATH) --exclude=*.bak --exclude=*.keep --exclude=*.contrib --exclude=.copyarea.db --exclude=out \
                 --exclude=*stub.* --exclude=stub --exclude=zoningStub --exclude=halbase*.* \
                 --exclude=scebase*.* --exclude=cliSsh.* --exclude=ssh --exclude=*.pub \
                 --exclude=*.dba --exclude=*.gpj --exclude=ghs_*.ld --exclude=id_rsa --exclude=.git \
                 --exclude=*.py --exclude=mkCosimFlash.sh --exclude=mkMemFiles.pl --exclude=rlCosimFlash.sh \
                 --exclude=.gitignore --exclude=build.sh --exclude=atlasenv.bash \
                 --exclude=*.err

TAR_CREATE_OPT_BASE = -C $(SDK_ROOTPATH) --exclude=*.bak --exclude=*.keep --exclude=*.contrib --exclude=.copyarea.db \
                   --exclude=sasIoFwd*.* --exclude=cliSsh.* --exclude=ssh --exclude=zoning --exclude=out \
                   --exclude=hal.lib --exclude=haldb.lib --exclude=halram.lib \
                   --exclude=sce.lib --exclude=scedb.lib --exclude=sceram.lib --exclude=*.a --exclude=*.dba \
                   --exclude=*.pub --exclude=id_rsa --ignore-case -cvf

ifeq ($(REVA0),0) # B0 rev
	TAR_CREATE_OPT += --exclude=*_A0.xml
	TAR_CREATE_OPT_BASE += --exclude=*_A0.xml
endif

# Set the remaining options for creating archive
TAR_CREATE_OPT += --ignore-case -cvf

#
# This macro definition is used for the release packaging only
#
TAR_LIBS_WITH_SRC = ses hal pldmlib backplane
TAR_LIBS_WITH_SRC_BASE = ses hal pldmlib backplane


PMGDIR=base/pciemgrvs

#
# Core set of directories for TAR.
#   For each library, tar the API and LIB directories unless we are
#   releasing the entire source of the library.
#
#   Add all the other required source directories
#

# ARM RVDS TAR_CORE_LIST
TAR_CORE_LIST = pciefw/base/hal/api \
                pciefw/base/hal/lib \
                pciefw/base/ses \
                pciefw/base/platform/version.txt \
                pciefw/base/core \
                pciefw/base/build \
                pciefw/base/loader \
                pciefw/base/cli \
                pciefw/base/init \
                pciefw/$(PMGDIR)/api \
                pciefw/$(PMGDIR)/lib \
                pciefw/base/oem \
                pciefw/base/backplane \
                spilib/api2 \
                pciefw/base/externallibs/cryptolib/lib \
                crypto/api

TAR_CORE_LIST += spilib_rel/$(SPILIB) \
                 mbedtls_rel/$(MBEDTLSLIB) \
                 mbedtls/libmbedtls/mbedtls \
                 mpi2 \
                 fwapi \
                 pciefw/base/externallibs/ptracelib/lib \
                 ptrace/api \
                 pciefw/base/externallibs/spdmlib/lib \
                 netxthreadx/threadx/api\
                 netxthreadx/netx/api \
                 ooblib/mctp/api \
                 ooblib/mctp/transport/api \
                 ooblib/oobutils/api \
                 ooblib/pldm/api \
                 ooblib/pldm/pldmapp/api \
                 ooblib/pldm/pldmapp/pldmfwupdt/api \
                 ooblib/pldm/pldmutils/api \
                 pciefw/base/externallibs/ooblib/lib \
                 pciefw/base/oobshim/api \
                 pciefw/base/oobshim/lib \
                 pciefw/base/security/api \
                 pciefw/base/security/lib \
                 atlassmm/shal/api \
                 atlassmm/shal/lib \
                 atlassmm/shal/shalsmm/lib \
                 netxthreadx/threadx/lib \
                 netxthreadx/netx/lib \
                 atlassmm/api \
                 atlassmm/bin/smm.bin \
                 fmcloader_rel/fmcLoader.bin

TAR_CORE_LIST_RESTRICTED_SRC = pciefw/base/hal/inc \
                               pciefw/base/hal/src \
                               pciefw/base/hal/makefile \
                               pciefw/$(PMGDIR)/inc \
                               pciefw/$(PMGDIR)/src \
                               pciefw/$(PMGDIR)/makefile \
                               spilib/inc   \
                               spilib/inc2  \
                               spilib/src2  \
                               spilib/bld

TAR_CORE_LIST_RESTRICTED_SRC += ooblib/mctp/inc \
                                ooblib/mctp/src \
                                ooblib/mctp/transport/inc \
                                ooblib/mctp/transport/src \
                                ooblib/oobtmpl \
                                ooblib/oobutils/inc \
                                ooblib/oobutils/src \
                                ooblib/pldm/inc \
                                ooblib/pldm/src \
                                ooblib/pldm/pldmapp/src \
                                ooblib/pldm/pldmapp/pldmfwupdt/inc \
                                ooblib/pldm/pldmapp/pldmfwupdt/src \
                                ooblib/pldm/pldmapp/pldmmonitorctrl/inc \
                                ooblib/pldm/pldmapp/pldmmonitorctrl/src \
                                ooblib/pldm/pldmutils/inc \
                                ooblib/pldm/pldmutils/src \
                                ooblib/pldm/transport/inc \
                                ooblib/pldm/transport/src \
                                pciefw/base/externallibs/ptracelib/makefile \
                                ptrace/bld/makbin/ptraceGenDebug.pl \
                                ptrace/inc \
                                ptrace/src \
                                pciefw/base/externallibs/ooblib/makefile \
                                pciefw/base/oobshim/inc \
                                pciefw/base/oobshim/src \
                                pciefw/base/oobshim/makefile \
                                pciefw/base/security/inc \
                                pciefw/base/security/src \
                                pciefw/base/security/makefile \
                                atlassmm/shal/inc \
                                atlassmm/shal/src \
                                atlassmm/shal/makefile \
                                atlassmm/shal/shalsmm/inc \
                                atlassmm/shal/shalsmm/src \
                                atlassmm/shal/shalsmm/makefile

.PHONY: print-%

#****************************************************************************
# Library implicit template definition
#****************************************************************************

# IMPLICIT_TEMPLATE is used to build all the platform and library implicit
# targets via the $call and $eval functions
# Parameter $(1) is the library name (the target base)
# Parameter $(2) is any dependencies
# Parameter $(3) is the full path to the library
#
define IMPLICIT_TEMPLATE
$(1).% : $(2)
	$$(ECHO) "Target: $$@"
	$(OPT_DISP)$$(MAKE) $$(MAKEOPTS) -C $(3) $$(subst .,$$(SPACE),$$(suffix $$@))
	$$(ECHO)
endef

.SUFFIXES:
.SUFFIXES: .o .c .h .s .pio .lib

# Implicit Rules
#
# Compile all .c file using the thumb compiler option.  For functions/modules
# must be compiled to arm - use the #pragma arm option in the source file.
#

%.o : %.c
	$(OPT_EXTRA_LF)
	$(ECHO) 'CC  $(<F)'
	$(TCC) $(call BUILD_C_ARGS,$(C_OPTIONS),$(CDEFS),$(OUTPATH)/$(@F),$(OUTPATH)/$(*F).p,$(OUTPATH)/$(*F).txt,$<,$(OUTPATH)/$(*F).d)
	$(OPT_DISP)$(call RENAME_DEPEND_FILE,$(OUTPATH)/$(*F).d,$(OUTPATH)/$(*F).p)
	$(OPT_DISP)$(PERL) $(PERL_MAKE_DEPEND_FILE) < $(OUTPATH)/$(*F).p > $(OUTPATH)/$(*F).d

%.o : %.s
	$(OPT_EXTRA_LF)
	$(ECHO) 'AS  $(<F)'
	$(AS) $(ASM_OPTIONS) $(ASM_DEFINES) -o $(OUTPATH)/$@ $<

%.pio : %.c
	$(OPT_EXTRA_LF)
	$(ECHO) 'CC  $(<F)'
	$(TCC) $(call BUILD_C_ARGS,$(C_OPTIONS) $(C_OPTIONS_PIC),$(CDEFS),$(OUTPATH)/$(@F),$(OUTPATH)/$(*F).p,$(OUTPATH)/$(*F).txt,$<,$(OUTPATH)/$(*F).d)
	$(OPT_DISP)$(call RENAME_DEPEND_FILE,$(OUTPATH)/$(*F).d,$(OUTPATH)/$(*F).p)
	$(OPT_DISP)$(PERL) $(PERL_MAKE_DEPEND_FILE) < $(OUTPATH)/$(*F).p > $(OUTPATH)/$(*F).d

%.pio : %.s
	$(OPT_EXTRA_LF)
	$(ECHO) 'AS  $(<F)'
	$(AS) $(ASM_OPTIONS) $(ASM_DEFINES) $(PREDEFINE)"PIC_CODE SETL {TRUE}" $(ASM_OPTIONS_PIC) -o $(OUTPATH)/$@ $<

# Library implicit rule - Deprecated as GNU make 4 doesn't handle properly.  Retained
# for compatibility with older library makefiles.
#
(%) : %
	$(OPT_EXTRA_LF)
	$(ECHO) 'AR  $(OUTPATH)/$@'
	$(AR) $(ARFLAGS) $(OUTPATH)/$@ $(OUTPATH)/$(^F)


#
# Default run-time object file list. Sort list to insure library/binary consistency
#
OBJECT_FILES = $(sort $(ASM_SRC:.s=.o) $(C_SRC:.c=.o))

# Default loader object file list. Sort list to insure library/binary consistency
LOADER_OBJECT_FILES = $(sort $(LDR_ASM_SRC:.s=.o) $(LDR_ASM_SRC_PIC:.s=.pio) $(LDR_C_SRC:.c=.o) $(LDR_C_SRC_PIC:.c=.pio))
LOADER_OBJECT_FILES += ldrHeader.pio

#
# If OUTPATHDIRS is not defined then use the value of OUTPATH
#
ifndef OUTPATHDIRS
    OUTPATHDIRS = $(OUTPATH)
endif


# LIBRARIES is a list of all library directories.  These directories must be off of the
# root of the base component and contain a makefile in the library directory.
#
LIBRARIES   = hal

# VARIANT_LIBRARIES is a list of library directories that are compiled into dual
# variants, one intended to be used in Base SDK and the other intended for
# the Premium SDK
#
VARIANT_LIBRARIES = hal

# NON_VARIANT_LIBRARIES is a list of library directories that are compiled into a
# single flavor that can be used with Base as well as Premium SDK
#
NON_VARIANT_LIBRARIES = ses

#
# Default library names
#
LIBREL   = $(foreach name,$(LIB_PATHS) $(PMG_LIB_PATH) $(SHAL_LIB_PATHS),      \
                $(name)/lib/$(call getLastWord,$(subst /,$(SPACE),$(name))).$(LIB_EXT))
LIBDBG   = $(foreach name,$(LIB_PATHS) $(PMG_LIB_PATH) $(SHAL_LIB_PATHS),      \
                $(name)/lib/$(call getLastWord,$(subst /,$(SPACE),$(name)))db.$(LIB_EXT))
LIBRAM   = $(foreach name,$(LIB_PATHS) $(PMG_LIB_PATH) $(SHAL_LIB_PATHS),      \
                $(name)/lib/$(call getLastWord,$(subst /,$(SPACE),$(name)))ram.$(LIB_EXT))


# Define the SHAL library filters (secure/non-secure for various build types)
SHAL_LIB_FW_FILTER_RAM = $(SHALFW_LIB_PATH)/lib
SHAL_LIB_FW_FILTER_DBG = $(SHALSMM_LIB_PATH)/lib
SHAL_LIB_FW_FILTER_REL = $(SHALSMM_LIB_PATH)/lib

#
# RTOSLIB is a special case since this is a completely separate component and
# tx.lib can not be built from this make system
#

RTOSLIB = tx.$(LIB_EXT)
NETXLIB = nx.$(LIB_EXT)

#
# Default path variables that point to needed components and libraries
#
# These values rely on BASEPATH
#

ifdef BASEPATH

LDR_SRC_PATH      = $(BASEPATH)/loader
COREPATH          = $(BASEPATH)/core
CLIPATH           = $(BASEPATH)/cli
MPIPATH           = $(BASEPATH)/../../mpi2
OEMPATH           = $(BASEPATH)/oem
SMAPIPATH         = $(BASEPATH)/../../fwapi/fwpcieapi

OOBLIBPATH        = $(BASEPATH)/../../ooblib
OOBPLDMPATH       = $(BASEPATH)/../../ooblib/pldm
OOBPLDMPAPATH     = $(BASEPATH)/../../ooblib/pldm/pldmapp
OOBPLDMPUPATH     = $(BASEPATH)/../../ooblib/pldm/pldmutils
OOBPLDMFUPATH     = $(BASEPATH)/../../ooblib/pldm/pldmapp/pldmfwupdt
OOBPLDMMCPATH     = $(BASEPATH)/../../ooblib/pldm/pldmapp/pldmmonitorctrl
OOBPLDMTPPATH     = $(BASEPATH)/../../ooblib/pldm/transport
OOBMCTPPATH       = $(BASEPATH)/../../ooblib/mctp
OOBMCTPTPPATH     = $(BASEPATH)/../../ooblib/mctp/transport
OOBUTILSBASEPATH  = $(BASEPATH)/../../ooblib/oobutils
OOBSHIMLIBPATH    = $(BASEPATH)/oobshim

BUILDPATH         = $(BASEPATH)/build
ROMIMAGE          = $(BASEPATH)/build/romimage.pl
SBRIMAGE          = $(BASEPATH)/build/sbrimage.pl
CUSTOMIMAGE       = $(BASEPATH)/build/custom_image.pl
PTRACEPATH        = $(BASEPATH)/../../ptrace
SECURITYPATH      = $(BASEPATH)/security
HEXIMAGE          = $(BASEPATH)/build/heximage.py
MKCOSIMRAM        = $(BASEPATH)/build/mkMemFiles.pl
MKCOSIMFLASH      = $(BASEPATH)/build/mkCosimFlash.sh
RLCOSIMFLASH      = $(BASEPATH)/build/rlCosimFlash.sh
APPLYA0WKND       = $(BASEPATH)/build/applyA0ImageWorkaround.sh
GENFWVER          = $(BUILDPATH)/genfwver.pl
KEY_FILES         = $(wildcard $(BASEPATH)/build/*.pem)
KEYUPDATE_FILES   = $(wildcard $(BASEPATH)/build/*.pUm)


FMCPATH           = $(BASEPATH)/../../fmcloader_rel
FMCRONAME         = atlas2_fmcLoader_rel
FMCBINFILE        = $(FMCPATH)/$(FMCNAME).bin

# NVDATA schema file name
NVDATASCHEMAFILE = $(BUILDPATH)/pciMfg.xsd

# SBR schema
SBRSCHEMAFILE = $(BUILDPATH)/pciSbr.xsd

endif


ifndef XMFGDEFAULT
    ifeq ($(OSTYPE),Linux)
        ifndef XTOOLSBASE
            XTOOLSBASE = /opt/XTOOLS
        endif
        MACHTYPE=$(shell uname -m)
        XTOOLSPATH  = $(XTOOLSBASE)/Linux
        XMFGDEFAULT = $(XTOOLSPATH)/g4Xmfg.$(MACHTYPE)
        XMFG        = $(XMFGDEFAULT)
    else
        # Use the native 32/64 bit version of the tool based on OS version
        ifeq ($(ProgramFiles(x86)),)
            XMFGDEFAULT = $(BASEPATH)/build/g4Xmfg32.exe
        else
            XMFGDEFAULT = $(BASEPATH)/build/g4Xmfg_x64.exe
        endif

        # If xtools xmfg program is not found in the default location
        # then strip off the explicit path and hope it is in the user's PATH
        ifeq ("$(wildcard $(XMFGDEFAULT))","")
            XMFG = $(notdir $(XMFGDEFAULT))
        else
            XMFG = $(XMFGDEFAULT)
        endif

    endif
else
    # Can be overriden by an external environment variable
    XMFG = $(XMFGDEFAULT)
endif


# Create a separated list of paths to each of library module's api directory
#
# Get list of libraries then remove starting comma
ALL_LIB_API_DIR_INCLUDE_PATH = $(subst $(LIBPATHTOKENFROM),$(INCPATHDELIMIT),$(foreach name,$(LIB_PATHS),$(name)/api))
PMG_LIB_API_INCLUDE_PATH = $(subst $(LIBPATHTOKENFROM),$(INCPATHDELIMIT),$(foreach name,$(PMG_LIB_PATH),$(name)/api))
SHAL_LIB_API_INCLUDE_PATH = $(subst $(LIBPATHTOKENFROM),$(INCPATHDELIMIT),$(foreach name,$(SHAL_LIB_PATHS),$(name)/api))

# By default if the platform path isn't otherwise specified, it is one level
# up from the current directory.
#
ifndef PLATFORMPATH
    PLATFORMPATH = $(BASEPATH)
endif

FWLIBSPATH      = $(BASEPATH)/../..
EXTLIBSPATH     = $(BASEPATH)/externallibs

# If ROOTPATH is defined then define the API and LIB paths to the RTOS
ifdef ROOTPATH
    # ThreadX and NetXDuo libraries are built outside the SDK and linked from read-only components
    RTOSAPIPATH = $(FWLIBSPATH)/netxthreadx/threadx/api
    NETXAPIPATH = $(FWLIBSPATH)/netxthreadx/netx/api

    RTOSLIBPATH = $(FWLIBSPATH)/netxthreadx/threadx/lib
    NETXLIBPATH = $(FWLIBSPATH)/netxthreadx/netx/lib
endif

SPILIBPATH          = $(FWLIBSPATH)/spilib_rel
SPILIBAPIPATH       = $(FWLIBSPATH)/spilib/api2

MBEDTLSLIBPATH      = $(FWLIBSPATH)/mbedtls_rel
MBEDTLSLIBAPIPATH   = $(FWLIBSPATH)/mbedtls/libmbedtls
SPDMLIBAPIPATH      = $(FWLIBSPATH)/spdm/libspdm/api

# Pre-built SPI2 library for Atlas2
SPILIB              = aerospilib_c99_2_.a

# Pre-built mbedTLS library for Atlas2
MBEDTLSLIB          = libmbedtls_at2.a

CRYPTOAPIPATH       = $(FWLIBSPATH)/crypto/api
CRYPTOLIBPATH       = $(EXTLIBSPATH)/cryptolib/lib

# Change SMM paths to reflect the release paths
SMMPATH             = $(ROOTPATH)/../atlassmm
SMMBUILDPATH        = $(SMMPATH)/build
SMMBINPATH          = $(SMMPATH)/bin
SMMINCPATH          = $(SMMPATH)/api
SMMINCPATHDBG       = $(SMMINCPATH)/smmiDbgTmpl

# SMM binary file for integration with the main firmware
SMMBINFILE          = smm.bin

COREINCPATH         = $(COREPATH)/inc
CORESRCPATH         = $(COREPATH)/src

CLIINCPATH          = $(CLIPATH)/inc
CLISRCPATH          = $(CLIPATH)/src

OEMINCPATH          = $(OEMPATH)/inc
OEMSRCPATH          = $(OEMPATH)/src

OOBLIBAPIPATH       = $(OOBLIBPATH)/api
OOBPLDMAPIPATH      = $(OOBPLDMPATH)/api
OOBPLDMPAAPIPATH    = $(OOBPLDMPAPATH)/api
OOBPLDMFUAPIPATH    = $(OOBPLDMFUPATH)/api
OOBPLDMMCAPIPATH    = $(OOBPLDMMCPATH)/api
OOBPLDMPUAPIPATH    = $(OOBPLDMPUPATH)/api
OOBPLDMTPAPIPATH    = $(OOBPLDMTPPATH)/api
OOBMCTPAPIPATH      = $(OOBMCTPPATH)/api
OOBMCTPTPAPIPATH    = $(OOBMCTPTPPATH)/api
OOBUTILAPIPATH      = $(OOBUTILSBASEPATH)/api
OOBSHIMAPIPATH      = $(OOBSHIMLIBPATH)/api

PTRACEAPIPATH       = $(PTRACEPATH)/api
SECURITYAPIPATH     = $(SECURITYPATH)/api

LINK_LIBS_DBG      += $(RTOSLIBPATH)/$(RTOSLIB)
LINK_LIBS_REL      += $(RTOSLIBPATH)/$(RTOSLIB)
LINK_LIBS_RAM      += $(RTOSLIBPATH)/$(RTOSLIB)
LINK_LIBS_DBG      += $(NETXLIBPATH)/$(NETXLIB)
LINK_LIBS_REL      += $(NETXLIBPATH)/$(NETXLIB)
LINK_LIBS_RAM      += $(NETXLIBPATH)/$(NETXLIB)

LINK_LIBS_DBG      += $(SPILIBPATH)/$(SPILIB)
LINK_LIBS_REL      += $(SPILIBPATH)/$(SPILIB)
LINK_LIBS_RAM      += $(SPILIBPATH)/$(SPILIB)

LINK_LIBS_DBG      += $(MBEDTLSLIBPATH)/$(MBEDTLSLIB)
LINK_LIBS_REL      += $(MBEDTLSLIBPATH)/$(MBEDTLSLIB)
LINK_LIBS_RAM      += $(MBEDTLSLIBPATH)/$(MBEDTLSLIB)

LINK_LIBS_DBG      += $(CRYPTOLIBPATH)/cryptolibdb.lib
LINK_LIBS_REL      += $(CRYPTOLIBPATH)/cryptolib.lib
LINK_LIBS_RAM      += $(CRYPTOLIBPATH)/cryptolibram.lib

ifndef VPATH
    # Define the 'core' default VPATH value
    VPATH =  $(VPATH_PREFIX) $(BASEAPIPATH) $(RTOSAPIPATH) $(NETXAPIPATH) $(CORESRCPATH)
    VPATH += $(CLISRCPATH) $(OEMSRCPATH) $(OUTPATH) $(PLATFORMPATH) $(VPATH_POSTFIX)
endif

ifndef OOBPATH
    OOBPATH = $(OOBPLDMAPIPATH)$(INCPATHDELIMIT)$(OOBPLDMPAAPIPATH)$(INCPATHDELIMIT)$(OOBPLDMFUAPIPATH)$(INCPATHDELIMIT)$(OOBPLDMMCAPIPATH)$(INCPATHDELIMIT)$(OOBPLDMPUAPIPATH)$(INCPATHDELIMIT)$(OOBPLDMTPAPIPATH)$(INCPATHDELIMIT)$(OOBMCTPAPIPATH)$(INCPATHDELIMIT)$(OOBMCTPTPAPIPATH)$(INCPATHDELIMIT)$(OOBUTILAPIPATH)$(INCPATHDELIMIT)$(OOBLIBAPIPATH)
    OOBSHIMPATH = $(OOBSHIMAPIPATH)
endif

ifndef INCLUDEPATH
    ifneq ($(INCLUDEPATH_PREFIX),)
        INCLUDEPATH_PREFIX := $(INCLUDEPATH_PREFIX)$(INCPATHDELIMIT)
    endif

    ifneq ($(INCLUDEPATH_POSTFIX),)
        INCLUDEPATH_POSTFIX := $(INCPATHDELIMIT)$(INCLUDEPATH_POSTFIX)
    endif

    # Define the 'core' default INCLUDEPATH value
    INCLUDEPATH = $(INCLUDEPATH_PREFIX)$(RTOSAPIPATH)$(INCPATHDELIMIT)$(NETXAPIPATH)$(INCPATHDELIMIT)$(MBEDTLSLIBAPIPATH)$(INCPATHDELIMIT)$(SPDMLIBAPIPATH)$(INCPATHDELIMIT)$(SPILIBAPIPATH)$(INCPATHDELIMIT)$(CRYPTOAPIPATH)$(INCPATHDELIMIT)$(COREINCPATH)$(INCPATHDELIMIT)$(CLIINCPATH)$(INCPATHDELIMIT)$(OOBPATH)$(INCPATHDELIMIT)$(OOBSHIMPATH)$(INCPATHDELIMIT)$(OEMINCPATH)$(INCPATHDELIMIT)$(PTRACEAPIPATH)$(INCPATHDELIMIT)$(MPIPATH)$(INCPATHDELIMIT)$(OUTPATH)$(INCPATHDELIMIT)$(ALL_LIB_API_DIR_INCLUDE_PATH)$(INCPATHDELIMIT)$(PMG_LIB_API_INCLUDE_PATH)$(INCPATHDELIMIT)$(SECURITYAPIPATH)$(INCPATHDELIMIT)$(SMMINCPATH)$(INCPATHDELIMIT)$(SHAL_LIB_API_INCLUDE_PATH)$(INCPATHDELIMIT)$(SMAPIPATH)$(INCLUDEPATH_POSTFIX)
endif

# Define the 'core' default linkable libraries
ifdef BASEPATH
    ifdef LIBDBG
        LINK_LIBS_DBG += $(LIBDBG)
    endif

    ifdef LIBREL
        LINK_LIBS_REL += $(LIBREL)
    endif

    ifdef LIBRAM
        LINK_LIBS_RAM += $(LIBRAM)
    endif
endif


# For SMM, compile or recompile the binary when the makefile is available. The
# same is done for clean as well.
#
SMM_BIN_TARGET =
ifneq ($(wildcard $(SMMBUILDPATH)/makefile),)
SMM_BIN_TARGET = $(SMMBINFILE)
endif

# For RVDS, the libraries are presented to the linker as a list
# of library names with a search path.  The LIBS variable contains
# a list in the RVDS format.  This section will load the
# proper list (filenames or paths + filenames) into LIB_VAR.
#
LIB_VAR = $(LIBS)
LIB_PATH_LIST =

# FLASH_BASE_CODE_ADDRESS_OFFSET_OPTION passes the offset into
# the loader's scatter load file to set the correct base address
# for the loader.axf file to assist with debugging the loader.
# The loader is placed immediately after an SBR image so the offset
# is the offset to the start of the SBR image in flash plus the
# size of SBR image itself.

# SBR_FLASH_OFFSET is the offset from the begining of flash to the beginning of the SBR image.
# The first SBR location is at 0x400 into flash, the rest are 256K from the last one.
# So if trying to debug the loader after the first SBR the value should be 1024 (0x400).
# If debugging the loader after the 2nd SBR the offset value should be 263168 (0x40400), etc.

SBR_FLASH_OFFSET = 1024

# Note this is for debugging the loader in an iSSW build.  To debug the loader in a base mode
# plus firmware build comment out the following line and uncomment the next one.

FLASH_BASE_CODE_ADDRESS_OFFSET_OPTION   = -DFLASH_BASE_CODE_OFFSET=$(shell $(PERL) $(PERL_FW_FILE_SIZE_CMD) $(OUTPATH)/sbrImage_noHdr.bin $(SBR_FLASH_OFFSET))

# FLASH_BASE_CODE_ADDRESS_OFFSET_OPTION   = -DFLASH_BASE_CODE_OFFSET=$(shell $(PERL) $(PERL_FW_FILE_SIZE_CMD) $(OUTPATH)/sbrImage_base_noHdr.bin $(SBR_FLASH_OFFSET))

# Setup for Expansion ROM file & verify it exists
ifeq ($(EROM),1)
    EROMFILE = mptPCISwitch.rom
    EROMPATH = $(BASEPATH)/expromimage

    # If file doesn't exist, override setting & flag to display warning
    ifeq ($(wildcard $(EROMPATH)/$(EROMFILE)),)
        EROM = 0
        EROM_WARN_NOT_EXIST = 1
    endif
endif

#
# Standard targets for all makefiles
#

#
# If OUTPATHDIRS is defined then create a target to create the directories
#
# Deprecated, the order of direction creation is important and when using
# parallel make the order is indeterminate.  This target is left here to
# retain compatibility with older makefiles
#
ifdef OUTPATHDIRS

#
# Target to create the out directory
#
$(OUTPATHDIRS) :
	@$(MKDIR_SCRIPT) $@
endif

#
# If LDRNAME is defined create a target for building the loader
#
ifdef LDRNAME

# If LDR_SCATTER_FILE isn't defined use the default name
ifndef LDR_SCATTER_FILE
    LDR_SCATTER_FILE = $(LDRNAME).ld
endif

ifndef LDR_ENTRY_FUNC
    LDR_ENTRY_FUNC = _fwLoaderEntry
endif

#
# IF BLDNAME and LDRNAME are defined then create the default targets for both
#
ifdef BLDNAME

# create the default SCATTER_FILE name
ifndef SCATTER_FILE

    # IF BLD_SCATTER_FILE is defined, it will be used to define SCATTER_FILE
    # If BLD_SCATTER_FILE is not defined, BLDNAME will be used to define SCATTER_FILE
    # SCATTER_FILE locates the .ld file used for FW and RAM Builds and is located
    #              in the platform/<$PLATFORM> directory.
    # NOTE: If the .ld file in the platform directory does not match the BLDNAME.ld
    #       then it is mandatory to define BLD_SCATTER_FILE

    ifdef BLD_SCATTER_FILE
        SCATTER_FILE = $(BLD_SCATTER_FILE).ld
    else
        SCATTER_FILE = $(BLDNAME).ld
    endif

endif

# create the default AXFFILE name
ifndef AXFFILE
    AXFFILE = $(BLDNAME).axf
endif

# create the default BINFILE name
ifndef BINFILE
    BINFILE = $(BLDNAME)
endif

# define the default entry point for the FW
ifndef FW_ENTRY_FUNC
    FW_ENTRY_FUNC = _fwMainEntry
endif

#
# Defines for passing to the image building perl script when
# creating the combined flash table / bootloader chained image
#
# Chained Header ID.  U32 at offset 0x0 of the chained header.
# Least significant byte is the chained header format version
# The middle two bytes are reserved
# The most significant byte is the HeaderType.  0xFF means Avago chained header
FWHDR_HEADER_ID=0xFF000001

# Image Identifier.  U32 at offset 0x4 of the chained header.
# The least significant byte is the preferred buffer ID, which
# is set to 0xFF unless the firmware explicitly expects and
# implements a different value.
# The 2nd byte is the Image type:
#   01=mfg image
#   02=flash table / FMC loader image type
#   03=signature
#   04=status
#   05=SBR
#   06=key update
#   07=EROM
#   08=Generic signature
#   09=SMM
#   10=Main fw image
# The two most significant bytes are reserved and set to 0xFF
FWHDR_IMAGE_ID = 0xFFFF02FF
FWSTATUS_IMAGE_ID = 0xFFFF04FF
SBR_IMAGE_ID = 0xFFFF05FF
SMM_IMAGE_ID = 0xFFFF09FF
MAIN_FW_IMAGE_ID = 0xFFFF0AFF

# ID specific data.  U32 at offset 8 of the chained header.

# Signatures for various images
# e.g. CONCAT_IMAGE_***_SIGNATURE defines in fwHeader.h
FWHDR_ID_SPEC_DATA = 0xBFAE289B
FWSTATUS_ID_SPEC_DATA = 0xFEEDFACE
SBR_ID_SPEC_DATA = 0x152A354A

# flash table image basename
FTNAME = fwFlashTable

# image name for combined flash table/bootloader
FTBL_IMAGENAME = ftbl.bin

# image name that contains the status fields
FWSTATUS_IMAGE_NAME = fwstatusimage.bin

# image name that contains the status fields
FWSTATUS_FW_IMAGE_NAME = fwstatusfwimage.bin
#To enable max verbose debug level prints in the perl scripts set SCRIPTVERBOSE to -d2
#SCRIPTVERBOSE=-d2
#

#
# Build the Loader AXF image, then call romimage to update size and checksum.
#
$(LDRNAME).axf : LIB_VAR_LDR := $(filter-out $(SHALFW_LIB_PATH)/lib%, $(LIB_VAR))
$(LDRNAME).axf : $(LOADER_OBJECT_FILES) $(LDR_SCATTER_FILE) $(AXFFILE) $(SBRNAME).bin $(SBRNAME)_base.bin $(KEY_FILES)
	$(OPT_EXTRA_LF)
	$(ECHO) 'LNK $(OUTPATH)/$(basename $(@F)).axf'
	$(LD) $(call BUILD_LOADER_LINK_ARGS,$(LINK_OPTIONS),$(FLASH_BASE_CODE_ADDRESS_OFFSET_OPTION),$(LINK_PREDEFINES),$(LDR_ENTRY_FUNC),$(OUTPATH)/$(basename $(@F)).map,$(LDR_SCATTER_FILE),$(OUTPATH)/$@,$(LIB_VAR_LDR),$(addprefix $(OUTPATH)/,$(LOADER_OBJECT_FILES)),$(LIB_PATH_LIST))
	$(OPT_EXTRA_LF)
	$(ECHO) 'BIN $(OUTPATH)/$(basename $(@F)).bin'
	$(BIN) $(call BUILD_BIN_ARGS,$(OUTPATH)/$@,$(OUTPATH)/$(basename $(@F))_noCrc_tmp.bin)
ifneq ($(findstring ram, $(MAKECMDGOALS)),)
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) $(OUTPATH)/$(basename $(@F))_noCrc_tmp.bin -o $(OUTPATH)/$(basename $(@F)).bin

else
ifeq ($(words $(KEY_FILES)),0)
# No Keys to use for signing, bypass signing
	$(ECHO) 'GEN $(OUTPATH)/$(@F) (No Keys for bootloader)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) $(OUTPATH)/$(basename $(@F))_noCrc_tmp.bin -o $(OUTPATH)/$(basename $(@F)).bin
else
ifeq ($(OSTYPE),Linux)
	$(ECHO) 'GEN $(OUTPATH)/$(@F) (Bootloader signing only under Windows)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) $(OUTPATH)/$(basename $(@F))_noCrc_tmp.bin -o $(OUTPATH)/$(basename $(@F)).bin
else
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) $(OUTPATH)/$(basename $(@F))_noCrc_tmp.bin -o $(OUTPATH)/$(basename $(@F))_preSignature.bin
# add signature
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN $(OUTPATH)/$(@F) (signing bootloader)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -g $(OUTPATH)/$(basename $(@F))_preSignature.bin -k $(words $(KEY_FILES)) $(KEY_FILES) -o $(OUTPATH)/$(basename $(@F)).bin
endif
endif
endif

#
# Build the NVDATA image from the XML/XSD sources
# Later it will have a chained header added and be concatenated
# to the main image.
#
$(NVDATANAME).bin : $(NVDATANAME).xml
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN SSW NV data binary image from XML ($(NVDATANAME).xml -> $(OUTPATH)/$(@F))'
	$(OPT_DISP)$(CAT) $(NVDATANAME).xml > $(OUTPATH)/$(basename $(@F)).xml
	$(OPT_DISP)$(XMFG) xmltobin -x $(OUTPATH)/$(basename $(@F)).xml -s $(NVDATASCHEMAFILE) \
                       -o $(OUTPATH)/$(@F) > $(OUTPATH)/XMfg.txt || ($(CAT) $(OUTPATH)/XMfg.txt; exit 1)
	@if [ "$(VERBOSE)" -eq 1 ]; then cat $(OUTPATH)/XMfg.txt; fi
	@$(RM) $(OUTPATH)/XMfg.txt

$(NVDATANAME)_base.bin : $(NVDATANAME).xml
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN BSW NV data binary image from XML ($(basename $(@F)).xml -> $(OUTPATH)/$(@F))'
	$(OPT_DISP)$(PERL) $(PERL_BASE_MODE_XML) < $(NVDATANAME).xml > $(OUTPATH)/$(basename $(@F)).xml
	$(OPT_DISP)$(PERL) -pi -e 's/$(NVDATANAME).xml/$(basename $(@F)).xml/g' $(OUTPATH)/$(basename $(@F)).xml
	$(OPT_DISP)$(XMFG) xmltobin -x $(OUTPATH)/$(basename $(@F)).xml -s $(NVDATASCHEMAFILE) \
                       -o $(OUTPATH)/$(@F) > $(OUTPATH)/XMfgBase.txt || ($(CAT) $(OUTPATH)/XMfgBase.txt; exit 1)
	@if [ "$(VERBOSE)" -eq 1 ]; then cat $(OUTPATH)/XMfgBase.txt; fi
	@$(RM) $(OUTPATH)/XMfgBase.txt

#
# Build the SBR images from the SBR source files, then call romimage with the -i option.  This will
# fix the SBR by modifying fields such as the boot address and checksum.  It will also add
# a chained header.
#
$(SBRNAME).bin : $(SBRNAME).xml
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN $(OUTPATH)/$(@F) (SBR Binary image)'
	$(OPT_DISP)$(CAT) $(SBRNAME).xml > $(OUTPATH)/$(SBRNAME).xml
	$(OPT_DISP)$(XMFG) xmltobin -x $(OUTPATH)/$(SBRNAME).xml -s $(SBRSCHEMAFILE) \
                       -o $(OUTPATH)/$(basename $(@F))_Intermediate.bin > $(OUTPATH)/XSbr.txt || ($(CAT) $(OUTPATH)/XSbr.txt; exit 1)
	@if [ "$(VERBOSE)" -eq 1 ]; then cat $(OUTPATH)/XSbr.txt; fi
	@$(RM) $(OUTPATH)/XSbr.txt
ifeq ($(REVA0),0) # B0 rev
	$(OPT_DISP)dd bs=1 count=8 if=/dev/zero >>  $(OUTPATH)/$(basename $(@F))_Intermediate.bin 2> /dev/null
endif
	$(OPT_EXTRA_LF)
	@if [ "$(VERBOSE)" -eq 1 ]; then echo 'Update the bootaddr and relative addr mode in $(OUTPATH)/$(basename $(@F))_Intermediate.bin'; fi
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE)  -C $(REVA0) $(if $(filter 1, $(REVA0)),-i,-I) \
                       $(OUTPATH)/$(basename $(@F))_Intermediate.bin  $(words $(KEY_FILES)) $(KEY_FILES)
ifneq ($(findstring ram, $(MAKECMDGOALS)),)
	$(OPT_DISP)$(CP) $(OUTPATH)/$(basename $(@F))_Intermediate.bin $(OUTPATH)/sbrImage_noHdr.bin
else
ifneq ($(words $(KEY_FILES)),0)
ifeq ($(OSTYPE),Linux)
	$(ECHO) 'GEN $(OUTPATH)/$(@F) (SBR signing only under Windows)'
else
ifeq ($(REVA0),0) # B0 chip
# add signature
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN $(OUTPATH)/$(@F) (signing SBR)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -G $(OUTPATH)/$(basename $(@F))_Intermediate.bin \
                       -k  $(words $(KEY_FILES)) $(KEY_FILES)  -o $(OUTPATH)/sbrImage_noHdr.bin
else
	$(OPT_DISP)$(CP) $(OUTPATH)/$(basename $(@F))_Intermediate.bin $(OUTPATH)/sbrImage_noHdr.bin
endif #$(REVA0)
endif #linux
else
	$(OPT_DISP)$(CP) $(OUTPATH)/$(basename $(@F))_Intermediate.bin $(OUTPATH)/sbrImage_noHdr.bin
endif #key_files
endif #ram
	@if [ "$(VERBOSE)" -eq 1 ]; then echo 'Pad $(OUTPATH)/sbrImage_noHdr.bin with FFFF to correct 64 byte boundary'; fi
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -e $(OUTPATH)/sbrImage_noHdr.bin
	$(ECHO) 'Add header sbrImage_noHdr.bin => $(OUTPATH)/$(@F)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -a $(OUTPATH)/sbrImage_noHdr.bin   -o $(OUTPATH)/$@ \
                                   -t $(FWHDR_HEADER_ID) -u $(SBR_IMAGE_ID) -v $(SBR_ID_SPEC_DATA) \
                                   $(FWFAMILY_FLAG_ROMIMAGE) $(FwFamily) $(OEM_FAMILY_FLAG_ROMIMAGE) $(OemFamily)

$(SBRNAME)_base.bin : $(SBRNAME)_base.xml
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN $(OUTPATH)/$(@F) (base SBR Binary image)'
	$(OPT_DISP)$(CAT) $(SBRNAME)_base.xml > $(OUTPATH)/$(SBRNAME)_base.xml
	$(OPT_DISP)$(XMFG) xmltobin -x $(OUTPATH)/$(SBRNAME)_base.xml -s $(SBRSCHEMAFILE) \
                       -o $(OUTPATH)/$(basename $(@F))_Intermediate.bin > $(OUTPATH)/XSbrBase.txt || ($(CAT) $(OUTPATH)/XSbrBase.txt; exit 1)
	@if [ "$(VERBOSE)" -eq 1 ]; then cat $(OUTPATH)/XSbrBase.txt; fi
	@$(RM) $(OUTPATH)/XSbrBase.txt
ifeq ($(REVA0),0) # B0 rev
	$(OPT_DISP)dd bs=1 count=8 if=/dev/zero >>  $(OUTPATH)/$(basename $(@F))_Intermediate.bin 2> /dev/null
endif
	$(OPT_EXTRA_LF)
	@if [ "$(VERBOSE)" -eq 1 ]; then echo 'Update the bootaddr and relative addr mode in $(OUTPATH)/$(basename $(@F))_Intermediate.bin'; fi
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -C $(REVA0) $(if $(filter 1, $(REVA0)),-i,-I) \
                       $(OUTPATH)/$(basename $(@F))_Intermediate.bin $(words $(KEY_FILES)) $(KEY_FILES)
ifneq ($(findstring ram, $(MAKECMDGOALS)),)
	$(OPT_DISP)$(CP) $(OUTPATH)/$(basename $(@F))_Intermediate.bin $(OUTPATH)/sbrImage_base_noHdr.bin
else
ifneq ($(words $(KEY_FILES)),0)
ifeq ($(OSTYPE),Linux)
	$(ECHO) 'GEN $(OUTPATH)/$(@F) (SBR signing only under Windows)'
else
ifeq ($(REVA0),0) # B0 chip
# add signature
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN $(OUTPATH)/$(@F) (signing SBR Base)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -G $(OUTPATH)/$(basename $(@F))_Intermediate.bin  \
                       -k $(words $(KEY_FILES)) $(KEY_FILES) -o $(OUTPATH)/sbrImage_base_noHdr.bin
else
	$(OPT_DISP)$(CP) $(OUTPATH)/$(basename $(@F))_Intermediate.bin $(OUTPATH)/sbrImage_base_noHdr.bin
endif #$(REVA0)
endif #linux
else
	$(OPT_DISP)$(CP) $(OUTPATH)/$(basename $(@F))_Intermediate.bin $(OUTPATH)/sbrImage_base_noHdr.bin
endif #key_files
endif #ram
	@if [ "$(VERBOSE)" -eq 1 ]; then echo 'Pad $(OUTPATH)/sbrImage_base_noHdr.bin with FFFF to correct 64 byte boundary'; fi
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -e  $(OUTPATH)/sbrImage_base_noHdr.bin
	$(ECHO) 'Add header sbrImage_base_noHdr.bin => $(OUTPATH)/$(@F)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -a $(OUTPATH)/sbrImage_base_noHdr.bin  -o $(OUTPATH)/$@ \
                                   -t $(FWHDR_HEADER_ID) -u $(SBR_IMAGE_ID) -v $(SBR_ID_SPEC_DATA) \
                                   $(FWFAMILY_FLAG_ROMIMAGE) $(FwFamily) $(OEM_FAMILY_FLAG_ROMIMAGE) $(OemFamily)

#
# Build the flash table binary file
#
# We need to use the linker to generate an "executable" suitable for passing to fromelf.
# Since it is really not an executable we suppress the linker warning indicating that
# no entry point is found (L6305W)
#
$(FTNAME).axf : $(FTNAME).o
	$(OPT_EXTRA_LF)
	$(ECHO) 'LNK $(OUTPATH)/$(basename $(@F)).axf'
	$(LD) --diag_suppress L6305W $(addprefix $(OUTPATH)/, $(FTNAME).o) -o $(OUTPATH)/$@
	$(OPT_EXTRA_LF)
	$(ECHO) 'BIN $(OUTPATH)/$(basename $(@F)).bin'
	$(BIN) $(call BUILD_BIN_ARGS,$(OUTPATH)/$@,$(OUTPATH)/$(basename $(@F)).bin)

#
# Untar the file from release folder
#
$(FMCBINFILE) :
	$(OPT_EXTRA_LF)
	$(ECHO) 'Unzip FMC loader tar file $(FMCPATH)/$(FMCRONAME).tgz'
	$(TAR) zxvf $(FMCPATH)/$(FMCRONAME).tgz --directory $(FMCPATH)


#
# Build the flash table/ FMC loader chained image binary file
#
# We do this in two stages.  First we concatenate the flash table and FMC loader
# images together.  The -b argument will do that.
# The second stage is to add a chained header to the concatenated image.
#
$(FTBL_IMAGENAME) : $(FMCBINFILE) $(FTNAME).axf
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN FT/FMC binary image ($(OUTPATH)/$(@F))'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -b -o $(OUTPATH)/$(basename $(@F))_noHdr.bin $(OUTPATH)/$(FTNAME).bin $(FMCBINFILE)
	$(OPT_EXTRA_LF)
	$(ECHO) 'BIN FT/FMC binary image w/HDR ($(OUTPATH)/$(@F))'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -a $(OUTPATH)/$(basename $(@F))_noHdr.bin -o $(OUTPATH)/$(@F) \
                                   -t $(FWHDR_HEADER_ID) -u $(FWHDR_IMAGE_ID) -v $(FWHDR_ID_SPEC_DATA) \
                                   $(FWFAMILY_FLAG_ROMIMAGE) $(FwFamily) $(OEM_FAMILY_FLAG_ROMIMAGE) $(OemFamily)

#
# Build the firmware AXF file.
# After creating an initial BIN file, send it to ROMIMAGE so the
# FwImageSize field in the image header will be populated and an
# image checksum generated.
#
$(AXFFILE) : LIB_VAR_FW := $(filter-out $(SHAL_LIB_FW_FILTER)%, $(LIB_VAR))
$(AXFFILE) : $(OBJECT_FILES) $(LIBS) $(KEY_FILES) $(KEYUPDATE_FILES)
	$(OPT_EXTRA_LF)
	$(ECHO) 'LNK $(OUTPATH)/$@'
	$(LD) $(call BUILD_FW_LINK_ARGS,$(LINK_OPTIONS),$(LINK_PREDEFINES),$(FW_ENTRY_FUNC),$(OUTPATH)/$(basename $@).map,$(SCATTER_FILE),$(OUTPATH)/$@,$(LIB_VAR_FW),$(addprefix $(OUTPATH)/, $(OBJECT_FILES)), $(LIB_PATH_LIST))
	$(OPT_EXTRA_LF)
	$(ECHO) 'Generating binary file- BIN $(OUTPATH)/$(basename $(@F))_fw.bin'
	$(BIN) --elf --strip=debug,comment,symbols,notes  --output $(OUTPATH)/$(basename $(@F))_noCrc_tmp.bin $(OUTPATH)/$@
ifneq ($(findstring ram, $(MAKECMDGOALS)),)
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) $(OUTPATH)/$(basename $(@F))_noCrc_tmp.bin -o $(OUTPATH)/$(basename $(@F))_fw.bin
else
ifeq ($(words $(KEY_FILES)),0)
# No Keys to use for signing, bypass signing
	$(ECHO) 'GEN $(OUTPATH)/$(@F) (No Keys for firmware)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) $(OUTPATH)/$(basename $(@F))_noCrc_tmp.bin -o $(OUTPATH)/$(basename $(@F))_fw.bin
else
ifeq ($(OSTYPE),Linux)
	$(ECHO) 'GEN $(OUTPATH)/$(@F) (Firmware signing only under Windows)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) $(OUTPATH)/$(basename $(@F))_noCrc_tmp.bin -o $(OUTPATH)/$(basename $(@F))_fw.bin
else
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) $(OUTPATH)/$(basename $(@F))_noCrc_tmp.bin -o $(OUTPATH)/$(basename $(@F))_fw_preSignature.bin
ifeq ($(words $(KEYUPDATE_FILES)),0)
# add signature
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN $(OUTPATH)/$(@F) (signing firmware)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -g $(OUTPATH)/$(basename $(@F))_fw_preSignature.bin -k $(words $(KEY_FILES)) $(KEY_FILES) -o $(OUTPATH)/$(basename $(@F))_fw.bin
else
# Sign & add KeyUpdate
	$(ECHO) 'GEN $(OUTPATH)/$(@F) (signing firmware, adding KeyUpdate Block)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -g $(OUTPATH)/$(basename $(@F))_fw_preSignature.bin -k $(words $(KEYUPDATE_FILES)) $(KEYUPDATE_FILES) -K -o $(OUTPATH)/$(basename $(@F))_fw.bin
endif        # end KEYUPDATE_FILES
endif        # end Linux
endif        # end KEY_FILES
endif        # end ram

#
# Create the FW loader status image, with a header, then chain it to the FW loader image from above step
#
$(FWSTATUS_IMAGE_NAME) : $(LDRNAME).axf
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN FW Loader status image w/HDR'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -w $(OUTPATH)/statusImage_tmp.bin -o $(OUTPATH)/$@ \
                                   -t $(FWHDR_HEADER_ID) -u $(FWSTATUS_IMAGE_ID) -v $(FWSTATUS_ID_SPEC_DATA)
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN FW Loader status image ($(OUTPATH)/$(LDRNAME)_fw_status.bin)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -z -f $(OUTPATH)/$(LDRNAME).bin -f $(OUTPATH)/$@ -o $(OUTPATH)/$(LDRNAME)_fw_status.bin


#
# Create the FW Loader status + FW image, with a header, then chain it to the FW image from above step
#
$(FWSTATUS_FW_IMAGE_NAME) : $(FWSTATUS_IMAGE_NAME) $(AXFFILE)
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN FW Loader status Fw image w/HDR'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -a $(OUTPATH)/$(BLDNAME)_fw.bin       \
	                                -r 0 -s 0 -t 0xff000001 -u 0xffff0aff -v 0x12345678  \
	                                -o $(OUTPATH)/$(BLDNAME)_fw_header.bin
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN FW Loader status FW image ($(OUTPATH)/$(LDRNAME)_fw_status_fw.bin)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -z -f $(OUTPATH)/$(LDRNAME)_fw_status.bin \
	                               -f $(OUTPATH)/$(BLDNAME)_fw_header.bin -o $(OUTPATH)/$(LDRNAME)_fw_status_fw.bin

#
# Build the final ROM binary files
#
# (Two complete images plus one with no mfg data attached)
# First we build an image with no mfg data attached by concatenating
# the main firmware image and the chained image for the flash table/
# bootloader.
# Then we use that no mfg image to produce two more images that have
# the chained image for the mfg data (NVDATA) and the chained image
# for SBR. These images are the final default and base mode images.
# (Using -m for the mfg data input image will add the chained header
# as it does the concatenation in the ROMIMAGE script.)
#
$(LDRNAME)_fw_status_fw_ftbl.bin : $(FWSTATUS_FW_IMAGE_NAME) $(FTBL_IMAGENAME)
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN FTable/ FW loader status image ($(OUTPATH)/$@)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -z -f $(OUTPATH)/$(LDRNAME)_fw_status_fw.bin -f $(OUTPATH)/$(FTBL_IMAGENAME) -o $(OUTPATH)/$@
	$(ECHO) 'DEL Temporary files'
	@$(RM) $(OUTPATH)/*_tmp.*

$(BINFILE).fw : $(LDRNAME)_fw_status_fw_ftbl.bin $(NVDATANAME).bin $(BINFILE)_base.fw $(SBRNAME).bin $(SMMBINPATH)/$(SMMBINFILE)
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN SSW FW final image ($(OUTPATH)/$(@F))'
	$(ECHO) 'PKG FTable/FW loader/SBR ($(OUTPATH)/$(LDRNAME)_fw_status_ftbl_sbr.bin)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -z -f $(OUTPATH)/$(LDRNAME)_fw_status_fw_ftbl.bin \
	                               -f $(OUTPATH)/$(SBRNAME).bin -o $(OUTPATH)/$(LDRNAME)_fw_status_ftbl_sbr.bin
	$(OPT_EXTRA_LF)
	$(ECHO) 'PKG SSW NV Data ($(OUTPATH)/$(LDRNAME)_fw_status_ftbl_sbr_nvdata.bin)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -z -f $(OUTPATH)/$(LDRNAME)_fw_status_ftbl_sbr.bin -m $(OUTPATH)/$(NVDATANAME).bin \
	                               $(FWFAMILY_FLAG_ROMIMAGE) $(FwFamily) $(OEM_FAMILY_FLAG_ROMIMAGE) $(OemFamily) \
	                               -o $(OUTPATH)/$(LDRNAME)_fw_status_ftbl_sbr_nvdata.bin
	$(OPT_EXTRA_LF)
	$(ECHO) 'PKG SSW SMM file ($(OUTPATH)/$(LDRNAME)_fw_status_ftbl_sbr_nvdata_smm.bin)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -a $(SMMBINPATH)/$(SMMBINFILE) \
	                                -r 0 -s 0 -t 0xff000001 -u 0xffff09ff -v 0x12345678  \
	                                -o $(OUTPATH)/$(LDRNAME)_$(SMMBINFILE)
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -z -f $(OUTPATH)/$(LDRNAME)_fw_status_ftbl_sbr_nvdata.bin \
	                               -f $(OUTPATH)/$(LDRNAME)_$(SMMBINFILE) -o $(OUTPATH)/$(LDRNAME)_fw_status_ftbl_sbr_nvdata_smm.bin

	$(OPT_EXTRA_LF)
ifeq ($(EROM_WARN_NOT_EXIST),1)
	$(ECHO) 'WARNING: ExpROM support enabled but ROM binary not found ($(EROMPATH)/$(EROMFILE))'
endif
ifeq ($(EROM),1)
	$(ECHO) 'PKG Include ExpROM image ($(OUTPATH)/$(EROMFILE)_Hdr.bin)'
	$(OPT_DISP)$(CP) $(EROMPATH)/$(EROMFILE)  $(OUTPATH)/$(EROMFILE).bin
# The copied EROM file may be set as read-only which causes problems in subsequent builds, so make read-write
	$(OPT_DISP)$(CHMOD) 644 $(OUTPATH)/$(EROMFILE).bin
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -z -f $(OUTPATH)/$(LDRNAME)_fw_status_ftbl_sbr_nvdata_smm.bin -x $(OUTPATH)/$(EROMFILE).bin -o $(OUTPATH)/$(@F)
else
	$(ECHO) 'PKG -- Skip package of ExpROM into SSW image --'
	$(OPT_DISP)$(CP) $(OUTPATH)/$(LDRNAME)_fw_status_ftbl_sbr_nvdata_smm.bin $(OUTPATH)/$(@F)
endif
	$(ECHO) ''
	$(ECHO) ' *** SSW FW image ($(if $(findstring pciemgrvs,$(PMGLIB)),VS,TS)) created successfully ($@) ***'


$(BINFILE)_base.fw : $(LDRNAME)_fw_status_fw_ftbl.bin $(NVDATANAME)_base.bin $(SBRNAME)_base.bin $(SMMBINPATH)/$(SMMBINFILE)
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN BSW FW final image ($(OUTPATH)/$(@F))'
	$(ECHO) 'PKG FTable/Bootloader/SBR ($(OUTPATH)/$(LDRNAME)_fw_status_fw_ftbl_baseSbr.bin)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -z -f $(OUTPATH)/$(LDRNAME)_fw_status_fw_ftbl.bin  \
	                                -f $(OUTPATH)/$(SBRNAME)_base.bin -o $(OUTPATH)/$(LDRNAME)_fw_status_fw_ftbl_baseSbr.bin
	$(OPT_EXTRA_LF)
	$(ECHO) 'PKG SSW SMM file ($(OUTPATH)/$(LDRNAME)_fw_status_fw_ftbl_baseSbr_smm.bin)'
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -a $(SMMBINPATH)/$(SMMBINFILE)       \
	                                -r 0 -s 0 -t 0xff000001 -u 0xffff09ff -v 0x12345678  \
	                                -o $(OUTPATH)/$(LDRNAME)_$(SMMBINFILE)
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -z -f $(OUTPATH)/$(LDRNAME)_fw_status_fw_ftbl_baseSbr.bin \
	                               -f $(OUTPATH)/$(LDRNAME)_$(SMMBINFILE) -o $(OUTPATH)/$(LDRNAME)_fw_status_fw_ftbl_baseSbr_smm.bin
	$(OPT_EXTRA_LF)
	$(OPT_DISP)$(PERL) $(ROMIMAGE) $(SCRIPTVERBOSE) -z -f $(OUTPATH)/$(LDRNAME)_fw_status_fw_ftbl_baseSbr_smm.bin \
	                               $(FWFAMILY_FLAG_ROMIMAGE) $(FwFamily) $(OEM_FAMILY_FLAG_ROMIMAGE) $(OemFamily) \
	                               -m $(OUTPATH)/$(NVDATANAME)_base.bin -o $(OUTPATH)/$(@F)
	$(ECHO) ''
	$(ECHO) ' *** BSW FW image ($(if $(findstring pciemgrvs,$(PMGLIB)),VS,TS)) created successfully ($@) ***'
	$(ECHO) ''
endif # ifdef BLDNAME

endif # ifdef LDRNAME


#
# Target to print any environment variable value.  Use in the form
# make print-<environment variable name>
#
# Letter case is important as print-path and print-PATH are different.
#
print-%:
	@echo "$* = $($*)"


#
# Make sure that all source files exists as some source files are generated
# by a script and any include files that are generated are needed before
# compiling any of the source files.
#
# The | (pipe) used in the dependency list tells make to only look at
# the ordering or sequence and not the date/time.  We want to insure
# that all dynamic objects are build first, but we don't want to force
# all objects to be remade when the date/time of a source file changes.
#
# Note any changes to how $(OBJECT_FILES) or $(LOADER_OBJECT_FILES) is
# generated may require a change here too.
#
$(OBJECT_FILES) : | $(ASM_SRC) $(C_SRC)

$(LOADER_OBJECT_FILES) : | $(LDR_ASM_SRC) $(LDR_ASM_SRC_PIC) $(LDR_C_SRC) $(LDR_C_SRC_PIC)

#
# Build the Atlas SMM image
#
$(SMMBINPATH)/$(SMMBINFILE) : $(SMM_BIN_TARGET)
$(SMMBINFILE) : LIB_VAR_SMM := $(filter-out $(SHALFW_LIB_PATH)/lib%, $(LIB_VAR))
$(SMMBINFILE) : $(LIB_VAR_SMM)
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN $@'
	$(OPT_DISP)$(MAKE) $(MAKEOPTS) MAKEFLAGS= -C $(SMMBUILDPATH) release

#
# Atlas SMM clean target
#
$(SMMBINFILE).clean :
	$(OPT_EXTRA_LF)
	$(OPT_DISP)$(MAKE) $(MAKEOPTS) MAKEFLAGS= -C $(SMMBUILDPATH) clean

#****************************************************************************
# Perl script generated file rules
#****************************************************************************

version.s : version.txt $(GENFWVER)
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN $(OUTPATH)/version.s (Version file)'
	$(OPT_DISP)$(PERL) $(GENFWVER) $< dbversion.txt $(OUTPATH)/version.s $(FW_DEV_FLAG) $(dev) $(R_FLAG) $(OEM_FLAG) $(OemFamily) $(FWFAMILY_FLAG) $(FwFamily) $(OEM_NAME_FLAG) $(OemPlatformName) $(OEM_MAJOR_FLAG) $(OemMajorVersion)

#
# Generate Platform version header
#
PLATFORM_VER_HDR = platformVer.h
$(PLATFORM_VER_HDR) : version.txt $(GENFWVER)
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN $(PLATFORM)/$(PLATFORM_VER_HDR) (Platform version header)'
	@# Version.txt passed as both input files so that C dev versions are FF.minor.unit.dev
	$(OPT_DISP)$(PERL) $(GENFWVER) version.txt version.txt $(PLATFORM_VER_HDR) /h PLAT $(FW_DEV_FLAG) $(dev) $(R_FLAG) $(OEM_MAJOR_FLAG) $(OemMajorVersion)

	$(ECHO) "#define BUILD_DATE_STR                  \"$(shell date +%m/%d/%Y)\""    >> $@
	$(ECHO) "#define BUILD_TIME_STR                  \"$(shell date +%T)\""          >> $@

	$(ECHO) "#define COMPILER_VENDOR_UNKNOWN         0"                     >> $@
	$(ECHO) "#define COMPILER_VENDOR_ARM             1"                     >> $@
	$(ECHO) "#define COMPILER_VENDOR_GNU             2"                     >> $@
	$(ECHO) "#define COMPILER_VENDOR_GHS             3"                     >> $@
	$(ECHO) "#define COMPILER_VENDOR_STR             \"$(TOOL_VND_STR)\""   >> $@

ifneq ($(findstring ARM,$(TOOL_VND_STR)),)
	$(ECHO) "#define COMPILER_VENDOR                 COMPILER_VENDOR_ARM"       >> $@
	$(ECHO) "#define COMPILER_INFO                   \"$(TOOL_VER_STR)\""       >> $@
	$(ECHO) "#define COMPILER_VERSION                0x$(TOOL_VER)"             >> $@

	$(ECHO) "#define COMPILER_VERSION_MAJOR          (COMPILER_VERSION >> 24 ) & 0xF"    >> $@
	$(ECHO) "#define COMPILER_VERSION_MINOR          (COMPILER_VERSION >> 16)  & 0xFF"   >> $@
	$(ECHO) "#define COMPILER_VERSION_BUILD          (COMPILER_VERSION >> 0)   & 0xFFFF" >> $@
else ifneq ($(findstring GNU,$(TOOL_VND_STR)),)
	$(ECHO) "#define COMPILER_VENDOR                 COMPILER_VENDOR_GNU"       >> $@

	#TODO: Generate other COMPILER_VERSION_xx macros when enabling the
	#      GNU compiler in the future
else ifneq ($(findstring GHS,$(TOOL_VND_STR)),)
	$(ECHO) "#define COMPILER_VENDOR                 COMPILER_VENDOR_GHS"       >> $@
else
	$(ECHO) "#define COMPILER_VENDOR                 COMPILER_VENDOR_UNKNOWN"   >> $@
	$(ECHO) "#define COMPILER_INFO                   \"UNKNOWN Compiler\""      >> $@
	$(ECHO) "#define COMPILER_VERSION                0"                         >> $@

	$(ECHO) "#define COMPILER_VERSION_MAJOR          0"                         >> $@
	$(ECHO) "#define COMPILER_VERSION_MINOR          0"                         >> $@
	$(ECHO) "#define COMPILER_VERSION_BUILD          0"                         >> $@
endif


#****************************************************************************
# Assembler Object File Rules - use implicit rules
#****************************************************************************
ramNvdata.o: ramNvdata.s $(NVDATANAME).bin

#****************************************************************************
# ldrHeader is built from fwHeader
#****************************************************************************
ldrHeader.pio: fwHeader.s version.s
	$(OPT_EXTRA_LF)
	$(ECHO) 'AS  $(<F)'
	$(OPT_DISP)$(AS) $(ASM_OPTIONS) $(ASM_DEFINES) $(ASM_OPTIONS_PIC) -o $(OUTPATH)/$@ $<

#****************************************************************************
# Include Auto-Dependency information
#****************************************************************************
ifdef OUTPATH
    C_DEPLIST := $(addprefix $(OUTPATH)/, $(C_SRC:.c=.d)) $(addprefix $(OUTPATH)/, $(LDR_C_SRC:.c=.d))

    ifdef C_DEPLIST
        -include $(C_DEPLIST)
    endif
endif
