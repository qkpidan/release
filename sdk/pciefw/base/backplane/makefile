#***************************************************************************
#*                                                                         *
#*  (c) 2019-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
#*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
#*                                                                         *
#***************************************************************************
#*
#*               Name:  makefile
#*              Title:  Backplane Makefile
#*         Programmer:  Venkatesh Paulsamy
#*      Creation Date:  May 22, 2019
#*
#* Version History
#* ---------------
#*
#* Date      Who   Description
#* --------  ---   ----------------------------------------------------------
#* 02/17/22  VP    DCSG01129416: Remove PMG API path inclusion in module make
#*                               and update the top-level make to pass it
#* 07/26/21  KB    DCSG00946465: Explicitly disable max index print on
#*                 debugTrace.c files
#* 08/03/20  VP	   DCSG00310666: Enhanced to compile with a specific PMG lib
#* 03/25/20  SR    DCSG00086595: The Atlas SDK backplane library is always
#*                 enabled even when the platform disables it
#* 05/22/19  VP    PEXSW-1170: Intitial version based on PMG makefile.
#*
#*
#* Description
#* ------------
#* Backplane library Makefile.
#*----------------------------------------------------------------------------
#*

#       NOTES:
#
#       The following executable programs must also be in the operating system
#       executable path or must have environment variables pointing to them:
#
#               armcc                   ; ARM C Compiler, RV 3.1
#               armasm                  ; ARM Macro Assembler, RV 3.1
#               armlink                 ; ARM Linker, RV 3.1
#               fromelf                 ; ARM fromelf tool
#               make                    ; GNU Make
#               perl                    ; Perl interpreter
#

# Get the current directory, split path into space separated words
# and get the last word from the path which is the library name.
#
CURDIR_SPLIT = $(subst /, ,$(CURDIR))
LIBRARY_NAME = $(word $(words $(CURDIR_SPLIT)),$(CURDIR_SPLIT))

#
# Default Target
#
default :
	$(ECHO) "*"
	$(ECHO) "* PCI4ARM $(LIBRARY_NAME) Makefile: Specify target..."
	$(ECHO) "*"
	$(ECHO) "*      clean - Remove all (.o,.map,.axf, and .lst)"
	$(ECHO) "*   cleanlib - Remove all library files"
	$(ECHO) "*      debug - Build Debug lib"
	$(ECHO) "*        lib - Build Debug and Release libs"
	$(ECHO) "*        rel - Build Release lib"
	$(ECHO) "*"


#****************************************************************************
# PATH DECLARATIONS:
#       Set before including makedefs.mak
#****************************************************************************

BASEPATH      = ..

OUTPATHBASE   = out
OUTPATH       = $(OUTPATHBASE)
OUTDBGPATH    = $(OUTPATHBASE)/outDbg
OUTRELPATH    = $(OUTPATHBASE)/outRel
OUTRAMPATH    = $(OUTPATHBASE)/outRam
OUTPATHDIRS   = $(OUTPATHBASE) $(OUTDBGPATH) $(OUTRELPATH) $(OUTRAMPATH)

INCPATH       = inc
APIPATH       = api
SRCPATH       = src
BINPATH       = lib

ALLSRCPATHS   = $(INCPATH) $(APIPATH) $(SRCPATH)




# Set the source files
C_SRC_LIB = backplaneTraceDebug.c $(notdir $(wildcard $(SRCPATH)/*.c ))
C_SRC_PIC   =
ASM_SRC     = $(notdir $(wildcard $(SRCPATH)/*.s))
ASM_SRC_PIC =

# Set debug tools
GEN_DEBUG = $(BASEPATH)/build/genDebug.pl

# Set include folders
INCLUDEPATH_POSTFIX =

#****************************************************************************
# Include the standard makefile defaults
#****************************************************************************
include $(BASEPATH)/build/makedefs.inc

# Create a list of expected library files
LIBFILES := $(LIBRARY_NAME) $(LIBRARY_NAME)db $(LIBRARY_NAME)ram
LIBFILES := $(addsuffix .$(LIB_EXT),$(LIBFILES))
LIBFILES := $(addprefix $(BINPATH)/,$(LIBFILES))



########################### Default compiler & linker defines  ############################
#
# These defines can be overridden from the make command line
#

# Extension search path(s)
#
# Set the VPATH
#
VPATH += $(ALLSRCPATHS)

# Setup the master include path
#
INCLUDEPATH := $(INCLUDEPATH)$(INCPATHDELIMIT)$(INCPATH)$(INCPATHDELIMIT)$(APIPATH)

#
# Add any library-specific 'C' compiler definitions
# Note: Use 'CDEFS +=' instead of 'CDEFS =' to avoid clobber of global defs
# CDEFS +=
# CDEFS += -DENABLE_BACKPLANE_SUPPORT=1


# Custom option to specify library-specific debug level
#
# Set BPL_DEBUG_LEVEL to one of the following valid values:
#     0: <DEFAULT> Debug logging disabled
#     1: Minimal information & error logging
#     2: Full debug logging
#
# Note: If full logging is enabled, then the Backplane Manager
#       will output all command/data sequences to slower ISTWI devices,
#       This will affect timing critical PCIe module initialization.
#
ifdef BPL_DEBUG_LEVEL
    # Get current defined level
    PDL = $(BPL_DEBUG_LEVEL)

    # Verify valid value & disable otherwise
    ifneq ($(PDL), 2)
        ifneq ($(PDL), 1)
            ifneq ($(PDL), 0)
                # Default to no debug
                PDL = 0
            endif
        endif
    endif

    # Add debug level definition
    CDEFS += -DBPL_DEBUG_LEVEL=$(PDL)
endif

#
# These targets don't represent output files
#
.PHONY: default cleanlib clean _clean rel debug ramdebug lib _lib _done
.PHONY: _makelib1 _makelib2 _makelib3


#
# Remove all object files and directories
#
clean :
	@$(ECHO) "*"
	@$(ECHO) "* BP: Deleting all o,axf,map, def, lst and bin files"
	@$(ECHO) "*"
	$(RMDIR_SCRIPT) $(OUTPATHBASE)

#
# Remove all library + intermediate object files
#
cleanlib : clean
	@$(ECHO) "*"
	@$(ECHO) "* BP: Deleting all $(LIBRARY_NAME) library files"
	@$(ECHO) "*"
	$(RMDIR_SCRIPT) $(wildcard $(BINPATH)/*)


#
# This target is used by the top level make in the build directory to build
# all the needed libraries for this module.  The dependency line is a shell
# script that checks all the file dates in the source directories against
# the libraries to see if the libraries really need to be built and in
# absence of the intermediate objects.  This enables the OEMs to easily
# use the Avago-built and -tested libraries without recompiling when they
# don't make any source changes to the library.  In absence of this
# script MAKE will always rebuild the library when the intermediate objects
# are not present.
#
lib : $(shell $(MAKE_LIB_CHECK_SCRIPT) $(ALLSRCPATHS) -t $(LIBFILES) -y _lib -n _done)

#
# MAKE_LIB_CHECK_SCRIPT determined that there are no source files
# that are newer than the existing library files, so don't remake the
# library
#
_done:
	@$(ECHO) "*"
	@$(ECHO) "* BP ($(LIBRARY_NAME)) library is up-to-date"
	@$(ECHO) "*"

#
# Make target to build the release and debug libraries used when the
# MAKE_LIB_CHECK_SCRIPT determines that there are newer source files
#
_lib : rel debug ramdebug


#
# Build release lib
#
rel : DEBUG         := 0
rel : C_OPTIONS_OPT := $(RELEASE_OPTIMIZATION_OPTION) -DBPL_TRACE_MASK=0xFFFFFFFF
rel : C_SRC         := $(C_SRC_LIB)
rel : LIB           := $(LIBRARY_NAME).$(LIB_EXT)
rel : OUTPATH       := $(OUTRELPATH)
rel : _makelib1

#
# Build debug lib image enabling DEBUG code
#
debug : DEBUG         := 1
debug : C_OPTIONS_OPT := $(DEBUG_OPTIMIZATION_OPTION) -DBPL_TRACE_MASK=0xFFFFFFFF
debug : C_SRC         := $(C_SRC_LIB)
debug : LIB           := $(LIBRARY_NAME)db.$(LIB_EXT)
debug : OUTPATH       := $(OUTDBGPATH)
debug : _makelib2

#
# Build ram debug lib image enabling ram DEBUG code
#
ramdebug : DEBUG         := 1
ramdebug : C_OPTIONS_OPT := $(DEBUG_OPTIMIZATION_OPTION) -DRAMDEBUG=1 -DBPL_TRACE_MASK=0xFFFFFFFF
ramdebug : C_SRC         := $(C_SRC_LIB)
ramdebug : LIB           := $(LIBRARY_NAME)ram.$(LIB_EXT)
ramdebug : OUTPATH       := $(OUTRAMPATH)
ramdebug : _makelib3

#
# Generate debug strings prior to building the library
#
$(OUTPATH)/backplaneTraceDebug.c : backplaneTraceDebugStrings.h backplaneTraceDebugTmpl.cst backplaneTraceDebug.h
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN $<'
	$(OPT_DISP)$(PERL) $(GEN_DEBUG) bpl $(APIPATH)/backplaneTraceDebugStrings.h \
	    $(SRCPATH)/backplaneTraceDebugTmpl.cst 0 > $(OUTPATH)/backplaneTraceDebug.c

$(OUTPATH)/backplaneTraceDebug.h : backplaneTraceDebugStrings.h backplaneTraceDebugTmpl.hst
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN $<'
	$(OPT_DISP)$(PERL) $(GEN_DEBUG) bpl $(APIPATH)/backplaneTraceDebugStrings.h \
	    $(APIPATH)/backplaneTraceDebugTmpl.hst 1 > $(OUTPATH)/backplaneTraceDebug.h


#
# Target to make the library
#
_makelib1 _makelib2 _makelib3 :
	$(OPT_EXTRA_LF)
	$(ECHO) 'MAK $(BINPATH)/$(LIB)'
	$(OPT_DISP)$(MKDIR_SCRIPT) $(OUTPATHDIRS)
	$(OPT_DISP)$(MAKE) $(MAKEOPTS) $(BINPATH)/$(LIB) DEBUG=$(DEBUG) C_OPTIONS_OPT="$(C_OPTIONS_OPT)" OUTPATH="$(OUTPATH)" LIB="$(LIB)" C_SRC="$(C_SRC)"


# The LIB value is only set from the command line so conditionally create the
# target that depends on the value of LIB
#
ifeq "$(origin LIB)" "command line"

#
# Target to create the library.
#   Make sure target is writable and remove old version before creating
#   new archive.
#
$(BINPATH)/$(LIB) : $(OBJECT_FILES)
	$(OPT_EXTRA_LF)
	-@$(CHMODRW) $(LIB_TARGETS)
	-@$(RM) $(LIB_TARGETS)
	$(ECHO) 'AR  $(OUTPATH)/$@'
	$(AR) $(ARFLAGS) $@ $(foreach file,$(OBJECT_FILES),$(OUTPATH)/$(file))
endif

