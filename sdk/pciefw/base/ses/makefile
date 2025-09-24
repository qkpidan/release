#***************************************************************************
#*                                                                         *
#*  (c) 2007-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
#*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
#*                                                                         *
#***************************************************************************
#*
#*               Name:  makefile
#*              Title:  PCI4ARM SES Makefile
#*         Programmer:  Harold L. Johnson
#*      Creation Date:  December 07, 2007
#*
#*  Version History
#*  ---------------
#*
#*  Date      Who   Description
#*  --------  ---   ------------------------------------------------------
#*  02/17/22  VP    DCSG01129416: Remove PMG API path inclusion and update
#*                                the top-level make to pass it
#*  09/30/21  SR    DCSG01051880: Modify BASEPATH for Atlas common code
#			        directory change
#*  07/26/21  KB    DCSG00946465: Explicitly disable max index print on
#                   debugTrace.c files
#*  08/03/20  VP    DCSG00310666: Enhanced to compile with a specific PMG lib
#*  10/28/16  BP    SCGCQ01205038: Lib target now creates all output when
#*                  some up-to-date output files were already present.
#*  08/09/16  KAM   SCGCQ01156567: Updated for Atlas project and file naming
#*  01/31/16  SAN   SCGCQ01021972: Minor tweaks for clearer output during clean
#*  12/22/15  SAN   SCGCQ00999719: Fix some global defs not added to CDEFs
#*  09/14/15  KAM   SCGCQ00917220 - ensure inc/sesVersion.h is removed during
#*                  a 'make clean'
#*  07/07/15  SAN   SCGCQ00883581 - Remove display of command-lines, etc
#*                  for clearer build outputs.
#*  08/06/14  SVN   SCGCQ00738752: Copyright header updated.
#*  11/11/13  HLJ   Add support to check the dates of all source files
#*                  before deciding to make a library.  This enables OEMs
#*                  to use LSI built and tested libraries when the source
#*                  is present and no changes to the source have been made.
#*                  Added cleanlib target to force building the libraries.
#*                  (SCGCQ00531280)
#*  11/05/13  HLJ   Changes to allow use of the GNU parallel make feature
#*  10/31/13  HLJ   Add support for GNU Make 4
#*  05/18/12  BJH   Add support for GHS library file extensions.
#*  05/18/12  AVT   Used optimization macros from makedefs.inc.
#*  09/21/11  NW    Using $(INCPATHDELIMIT) for include path delimiter
#*                  to incorporate GHS support.
#*  05/15/10  VCP   move dynamic trace files to out directory,SCGCQ131488
#*  05/14/10  MDAS  Added command to generate sesVersion.h from platform\version.txt
#*  05/20/09  BJH   Added targets for debug strings.
#*  11/04/08  HLJ   Update the conditional target to only be present when
#*                  LIB is defined via the command line (this avoids
#*                  problems with LIB happens to be defined as an
#*                  OS environment variable).
#*  12/07/07  HLJ   Initial version.
#*
#*
#* Description
#* ------------
#* The PCI4ARM SES library Makefile.
#*-------------------------------------------------------------------------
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
#               ccarm                   ; GHS compiler driver
#               ax                      ; GHS librarian
#               gmemfile                ; GHS elf to bin tool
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

# gen_hdr is defined for generating either .h or .s versions
ifndef gen_hdr
gen_hdr = 1
endif

ifeq ($(gen_hdr),1)
GEN_HDR_FLAG = /h
LIBRARY_PREFIX = SES
endif


# Set the source files
C_SRC_SES   = sesTraceDebug.c $(notdir $(wildcard $(SRCPATH)/*.c))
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
	@$(ECHO) "* SES Library: Deleting all o,axf,map, def, lst and bin files"
	@$(ECHO) "*"
	@$(RM) -v $(INCPATH)/sesVersion.h
	$(RMDIR_SCRIPT) $(OUTPATHBASE)

#
# Remove all library + intermediate object files
#
cleanlib : clean
	@$(ECHO) "*"
	@$(ECHO) "* SES Library: Deleting all $(LIBRARY_NAME) library files"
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
	@$(ECHO) "* $(LIBRARY_NAME) library is up-to-date"
	@$(ECHO) "*"

#
# Make target to build the release and debug libraries used when the
# MAKE_LIB_CHECK_SCRIPT determines that there are newer source files
#
_lib : rel debug ramdebug


#
# Build release lib
#
rel : sesVersion.h
rel : DEBUG         := 0
rel : C_OPTIONS_OPT := $(RELEASE_OPTIMIZATION_OPTION) -DSES_TRACE_MASK=0xFFFFFFFF
rel : C_SRC         := $(C_SRC_SES)
rel : LIB           := $(LIBRARY_NAME).$(LIB_EXT)
rel : OUTPATH       := $(OUTRELPATH)
rel : _makelib1

#
# Build debug lib image enabling DEBUG code
#
debug : sesVersion.h
debug : DEBUG         := 1
debug : C_OPTIONS_OPT := $(DEBUG_OPTIMIZATION_OPTION) -DSES_TRACE_MASK=0xFFFFFFFF
debug : C_SRC         := $(C_SRC_SES)
debug : LIB           := $(LIBRARY_NAME)db.$(LIB_EXT)
debug : OUTPATH       := $(OUTDBGPATH)
debug : _makelib2

#
# Build ram debug lib image enabling ram DEBUG code
#
ramdebug : sesVersion.h
ramdebug : DEBUG         := 1
ramdebug : C_OPTIONS_OPT := $(DEBUG_OPTIMIZATION_OPTION) -DRAMDEBUG=1 -DSES_TRACE_MASK=0xFFFFFFFF
ramdebug : C_SRC         := $(C_SRC_SES)
ramdebug : LIB           := $(LIBRARY_NAME)ram.$(LIB_EXT)
ramdebug : OUTPATH       := $(OUTRAMPATH)
ramdebug : _makelib3

#
# Generate SES library version
#
sesVersion.h : $(BASEPATH)/platform/version.txt
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN $(<F)'
	$(OPT_DISP)$(PERL)  $(GENFWVER) $< $(BASEPATH)/platform/version.txt dbversion.txt $(INCPATH)/sesVersion.h  $(GEN_HDR_FLAG) $(LIBRARY_PREFIX)



#
# Generate debug strings prior to building the library
#
$(OUTPATH)/sesTraceDebug.c : sesTraceDebugStrings.h sesTraceDebugTmpl.cst sesTraceDebug.h
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN $<'
	$(OPT_DISP)$(PERL) $(GEN_DEBUG) ses $(APIPATH)/sesTraceDebugStrings.h \
	    $(SRCPATH)/sesTraceDebugTmpl.cst 0 > $(OUTPATH)/sesTraceDebug.c

$(OUTPATH)/sesTraceDebug.h : sesTraceDebugStrings.h sesTraceDebugTmpl.hst
	$(OPT_EXTRA_LF)
	$(ECHO) 'GEN $<'
	$(OPT_DISP)$(PERL) $(GEN_DEBUG) ses $(APIPATH)/sesTraceDebugStrings.h \
	    $(APIPATH)/sesTraceDebugTmpl.hst 1 > $(OUTPATH)/sesTraceDebug.h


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

