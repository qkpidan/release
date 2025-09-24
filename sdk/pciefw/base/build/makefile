#***************************************************************************
#*                                                                         *
#*  (c) 2007-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
#*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
#*                                                                         *
#***************************************************************************
#*
#*                       Name: makefile
#*                      Title: PCIFW Makefile
#*         Programmer:  Harold L. Johnson
#*      Creation Date:  December 07, 2007
#*
#*      Version History
#*      ---------------
#*
#*  Date      Who   Description
#*  --------  ---   ------------------------------------------------------
#*  03/22/23  PT    DCSG01452742: Fixed SMM compilation
#*  02/06/23  KB    DCSG01415119: CSET DCSG01379929: Fixed SDK compilation and
#*                                delete smm.bin only when makefile is present
#*                                to create it
#*  01/03/23  SYI   DCSG01392321: Removed PMG TS library
#*  12/05/22  PT    DCSG01314154: Added changes to integrate and build SMM
#*  11/20/22  MS    DCSG01293530: Added SPDM lib support.
#*  11/18/22  KB    DCSG01363617: Display security and shal library in banner
#*  07/05/22  VP    DCSG01212396: build.sh support for Git
#*  06/23/22  VP    DCSG01215714: Fix broken paths for Doxygen build target
#*  04/25/22  SS    DCSG01146644: Add Mbed TLS Library support for Atlas2
#*  02/17/22  VP    DCSG01129416: Remove ATLASGEN, ATLAS_TGT cmdline options
#*  01/21/22  PS    DCSG01083434: Update file names starting with pci4 to pci
#*  12/09/21  MS    DCSG00945634: Enabled PLDM support for Atlas2
#*  11/04/21  KB    DCSG01040994: Add OOB shim library support
#*  10/05/21  KB    DCSG01054295: Disable PLDM library build as PLDM is not
#*                  yet supported
#*  10/01/21  VP    DCSG01048777: Make PTRACE library to be excluded by default
#*  09/27/21  KB    DCSG01046738: Build doxygen docs for external FW libs
#*  09/30/21  SR    DCSG01051880: Atlas common code directory changes
#*  07/26/21  KB    DCSG00946465: Add OOB library support
#*  06/11/21  SP    DCSG00941934: Added option to copy SBR XSD file
#*  05/12/21  SP    DCSG00966249: Add support for Atlas based P400W-16e HBA
#*  04/27/21  GH    DCSG00957138: RO enhancements
#*  10/23/20  JY    DCSG00408280: Changed "delta" to "vsfw"
#*  04/20/21  VP    DCSG00949214: CSET DCSG00327738: Add SKIP_LIB_xxx options
#*  04/09/21  VP    DCSG00937183: Add CHIP_REV_A0 cmdline param to build A0
#*  03/09/21  MC    DCSG00831326: Add PTrace support
#*  11/20/20  VP    DCSG00426464: Infer COSIM target based on platform
#*  11/20/20  AHK   DCSG00394969: Create and update COSIM platform
#*  08/03/20  VP	DCSG00310666: Build both PMG and link based on platform
#*  05/07/20  PS    DCSG00214411: Add Delta build to Package Build
#*  08/19/19  PU    PEXSW-1380: Added Readme and Release Notes to be copied
#*                  to release directory
#*  05/21/19  VP    PEXSW-1170: Add header message for BPL module build
#*  02/11/19  PU    PEXSW-831:  Add support to build Debug Package
#*  09/04/18  SAN   PEXSW-533:  Fix issues with build info banner
#*  04/16/18  PU    SCGCQ01629375: Add HBA build rules to Package Build
#*  02/28/18  PU    SCGCQ01607988: Add RDK build rules to Package Build
#*  08/21/17  BP    SCGCQ01415057: Added CUSTOMIMAGE to packageFinish.
#*  08/10/17  BP    SCGCQ01416474: Enable doxygen output with "make package".
#*  08/01/17  BP    SCGCQ01374712: Added sbrimage.pl to package deliveries.
#*  10/28/16  BP    SCGCQ01205038: Updated build examples
#*  08/09/16  KAM   SCGCQ01156567: Updated for Atlas project and file naming
#*  04/19/16  BP    SCGCQ01051249: Add support for dox (Doxygen) build.
#*  01/31/16  SAN   SCGCQ01021972: Display initial banner of build parameters
#*  01/25/16  KAM   SCGCQ01024257: Updated packageFinish target
#*  08/21/15  JM    SCGCQ00905619: Update makefiles to do a "make package"
#*                  incorporating the deliverables from ramdebug make
#*                  target for Dragon.
#*  02/24/15  KAM   Initial version for Dragon seeded from Cub.
#*
#*
#* Description
#* ------------
#*      This is the PCIFW Makefile.
#*-------------------------------------------------------------------------
#*
#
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
#               doxygen                 ; Doxygen source code documentator
#               ccarm                   ; GHS compiler driver
#               ax                      ; GHS librarian
#               gmemfile                ; GHS elf to bin tool
#

MAKE_VARIABLES := $(foreach var, $(.VARIABLES), '$(var)=$($(var))'\\n)

MAKEFLAGS += --no-builtin-rules

define dump-make-variables
	$(ECHO)
	$(ECHO) "MAKE variables"
	$(ECHO) "--------------"
	$(ECHO) "PLATFORMNAMES      =$(PLATFORMNAMES)"
	$(ECHO) "ALL_LIB_DIRS       =$(ALL_LIB_DIRS)"
	$(ECHO) "LIB_PATHS          =$(LIB_PATHS)"
	$(ECHO) "LIBMAKEDIRS        =$(LIBMAKEDIRS)"
	$(ECHO) "LIB_NAMES          =$(LIB_NAMES)"
	$(ECHO) "LINK_LIBS_DBG      =$(LINK_LIBS_DBG)"
	$(ECHO) "LINK_LIBS_REL      =$(LINK_LIBS_REL)"
	$(ECHO) "LINK_LIBS_RAM      =$(LINK_LIBS_RAM)"
	$(ECHO) "LIBMAKENAMES       =$(LIBMAKENAMES)"
	$(ECHO) "LIB_BUILD_TARGETS  =$(LIB_BUILD_TARGETS)"
	$(ECHO) "LIBRWDIRS          =$(LIBRWDIRS)"
endef

define dump-make-builtin-variables
	$(ECHO)
	$(ECHO) "MAKE builtin variables"
	$(ECHO) "----------------------"
	$(ECHO) -e $(MAKE_VARIABLES)
endef

#
# Default Target
#
default ::
	$(ECHO) "*"
	$(ECHO) "* PCIFW Makefile: Specify target..."
	$(ECHO) "*"
	$(ECHO) "*      cleanall	- Make the clean target for all platforms"
	$(ECHO) "*      cleanlib	- Make the cleanlib target for all libraries"
	$(ECHO) "*       makelib	- Make all the required libraries"
	$(ECHO) "*"
	$(ECHO) "*		The following platforms are available"
	@$(DEFAULTPLATFORMLIST)
	$(ECHO) "*"
	$(ECHO) "*		The following libraries are available"
	@$(DEFAULTLIBLIST)
	$(ECHO) "*"
	$(ECHO) "*"
	$(ECHO) "*	NOTE: All libraries are automatically made prior to making any platform"
	$(ECHO) "*"
	$(ECHO) "*	Use the above listed platforms/libraries to list the platform targets"
	$(ECHO) "*	Example: make evalfw	Show the eval targets"
	$(ECHO) "*"
	$(ECHO) "*	Use the form platform.platform_target to make a platform/library target"
	$(ECHO) "*	Example: make evalfw.clean - make the eval platform's clean target"
	$(ECHO) "*		 make evalfw.debug - make the eval platform's debug target"
	$(ECHO) "*"
	$(if $(V), $(dump-make-variables),)
	$(if $(findstring 2, $(V)), $(dump-make-builtin-variables))
#	$(ECHO) $(info $(foreach var, $(.VARIABLES), $(var)=$($(var))))
#	$(ECHO) "PERL_FIND_LIBS follows:"
#	$(PERL) $(PERL_FIND_LIBS) ../..
#	$(ECHO) "PERL_CHECKFOR_MAKE follows:"
#	$(PERL) $(PERL_CHECKFOR_MAKE) $(ALL_LIB_DIRS)
#	$(ECHO) "PERL_CHECKFOR_LIB_RW follows:"
#	$(PERL) $(PERL_CHECKFOR_LIB_RW) $(ALL_LIB_DIRS)

#****************************************************************************
# PATH DECLARATIONS:
#   Set before including makedefs.inc
#****************************************************************************

BASEPATH        = ..
PRIPLATFORMPATH = $(BASEPATH)/platform
ALTPLATFORMPATH = $(BASEPATH)/platform

PLATFORMPATH    = $(if $(wildcard $(ALTPLATFORMPATH)/*),$(ALTPLATFORMPATH),$(PRIPLATFORMPATH))

# PLATFORMMAKE finds all the makefiles that reside in directorys 1 level below
# the platform directory.
#
PLATFORMMAKE    = $(wildcard $(addsuffix /makefile,$(wildcard $(PLATFORMPATH)/*)))

# PLATFORMDIRS lists all the directories that had makefiles.  The partial path
# from the build directory is included.
#
PLATFORMDIRS    = $(dir $(PLATFORMMAKE))

# PLATFIRMNAMES is a list of all the platform directory names with no path.
# This list of names is used to determine what platforms may be built.
# A list of targets is created from PLATFORMNAMES
#
PLATFORMNAMES   = $(foreach path,$(PLATFORMDIRS),$(lastword $(subst /, ,$(path))))

# DEFAULTPLATFORMLIST is used by the above default target to list the platform directories
# that were found.
#
DEFAULTPLATFORMLIST = $(foreach dir,$(PLATFORMNAMES),echo "*	$(dir)" ;)

# DEFAULTLIBLIST is used by the above default target to list the library directories
# that were found.
#
DEFAULTLIBLIST  = $(foreach dir,$(LIBMAKENAMES),echo "*	$(dir)" ;)


# EXPLICIT_TEMPLATE is used to build all the platform and library targets
# when only the library or platform name is given without a .<target>
# via the $call and $eval functions
# Parameter $(1) is the library name (the target base)
# Parameter $(2) is any dependencies
# Parameter $(3) is the full path to the library
#
define EXPLICIT_TEMPLATE
$(1) : $(2)
	$$(ECHO) "Processing $$@"
	@$$(MAKE) $$(MAKEOPTS) -C $(3)
endef


#****************************************************************************
# Display a banner to specify what is being built
#****************************************************************************

#
# Prepare some text output for banner
#
TXT_CPU   = ARM Cortex-A15

TXT_TOOLS = $(TOOL_VER_STR)

# Parse platform & target from command-line
CL_PLATFORM = $(word 1, $(subst ., ,$(MAKECMDGOALS)))
CL_TARGET   = $(word 2, $(subst ., ,$(MAKECMDGOALS)))

# Set platform name
TXT_PLATFORM := $(findstring $(CL_PLATFORM),$(PLATFORMNAMES))


# Set to 1, if PLDM support in Atlas2 is to be skipped. Default is 0 (don't skip).
SKIP_LIB_PLDM := 0


# Define cosim based on environment (default being 0)
# for common builds the cosim will always be 0, for Atlas2 we will
# try and overwrite it
cosim := 0

ifneq ($(origin COSIM), undefined)
    cosim := $(COSIM)
endif

# Platform decides ultimately whether COSIM needs to be set or not
ifneq ($(TXT_PLATFORM),)
    cosim := $(if $(findstring cosim, $(TXT_PLATFORM)),1,0)

    # Environment override is honored only for building libraries
    ifneq ($(filter command environment, $(origin COSIM)),)
        ifneq ($(cosim),$(COSIM))
            TXT_TARGET_OVERRIDE := (Platform overrides COSIM from $(origin COSIM))
        endif
    endif
endif

# Use override directive to supercede cmdline provided value
override COSIM := $(cosim)

# Default Chip Revision to B0
REVA0 = 0

# Override chip revision if CHIP_REV_A0 is defined in ENV or make command line
ifdef CHIP_REV_A0
    REVA0=$(CHIP_REV_A0)
endif

ifneq ($(REVA0),0)
    # Treat any non-zero value to mean A0 revision
    REVA0 = 1
endif

ifneq ($(TXT_PLATFORM),)
    # Platform builds

    TXT_BUILD = PEX89000 FW (Atlas 2)

    # Convert known platform names to more friendly ones
    ifeq ($(TXT_PLATFORM),evalfw)
        TXT_PLATFORM = Evaluation board
    else ifeq ($(TXT_PLATFORM),rdk)
        TXT_PLATFORM = RDK board
    else ifeq ($(TXT_PLATFORM),hba)
        TXT_PLATFORM = Host Bus Adapter (HBA)
    else ifeq ($(TXT_PLATFORM),16e_hba)
        TXT_PLATFORM = 16e Host Bus Adapter (HBA)
    else ifeq ($(TXT_PLATFORM),lenovo_hba)
        TXT_PLATFORM = Lenovo Host Bus Adapter (HBA)
    else ifeq ($(TXT_PLATFORM),vsfw)
        TXT_PLATFORM = Virtual Switch generic platform
    else ifeq ($(TXT_PLATFORM),cosim)
        TXT_PLATFORM = COSIM platform
    endif
else
    # No platform specified
    TXT_PLATFORM = <N/A>

    # Convert known library names to more friendly ones
    ifneq ($(findstring shalsmm,$(CL_PLATFORM)),)
        TXT_BUILD = Secure SMM HAL Library
    else ifneq ($(findstring shal,$(CL_PLATFORM)),)
        TXT_BUILD = Secure HAL Library
    else ifneq ($(findstring hal,$(CL_PLATFORM)),)
        TXT_BUILD = HAL Library
    else ifneq ($(findstring ses,$(CL_PLATFORM)),)
        TXT_BUILD = SES Library
    else ifneq ($(findstring pciemgrvs,$(CL_PLATFORM)),)
        TXT_BUILD = PCIe Manager (VS-mode) Library
    else ifneq ($(findstring backplane,$(CL_PLATFORM)),)
        TXT_BUILD = Backplane Library
    else ifneq ($(findstring spilib,$(CL_PLATFORM)),)
        TXT_BUILD = SPI Library
    else ifneq ($(findstring crypto,$(CL_PLATFORM)),)
        TXT_BUILD = Crypto Library
    else ifneq ($(findstring pldmlib,$(CL_PLATFORM)),)
        TXT_BUILD = PLDM Library
    else ifneq ($(findstring ooblib,$(CL_PLATFORM)),)
        TXT_BUILD = OOB Library
    else ifneq ($(findstring oobshim,$(CL_PLATFORM)),)
        TXT_BUILD = OOB Shim Library
    else ifneq ($(findstring ptrace,$(CL_PLATFORM)),)
        TXT_BUILD = Ptrace Library
    else ifneq ($(findstring mbedtlslib,$(CL_PLATFORM)),)
        TXT_BUILD = Mbed TLS Library
    else ifneq ($(findstring security,$(CL_PLATFORM)),)
        TXT_BUILD = Security Library
    else ifneq ($(findstring spdmlib,$(CL_PLATFORM)),)
        TXT_BUILD = SPDM Library
    else ifneq ($(findstring makelib,$(CL_PLATFORM)),)
        TXT_BUILD = ALL libraries
    else ifneq ($(findstring .lib,$(CL_TARGET)),)
        # Other library builds
        TXT_BUILD := $(CL_TARGET) Library
    else
        TXT_BUILD = <UNKNOWN>
    endif
endif

# Target hardware
ifeq ($(COSIM),1)
    TXT_TARGET = Emulation/Veloce/Cosim $(TXT_TARGET_OVERRIDE)
else
    TXT_TARGET = Silicon ($(if $(findstring 0,$(REVA0)),B0,A0))
endif

# PMG mode
TXT_PMG_TYPE=Virtual Switch mode

# Image location (Flash, RAM, etc)
ifneq ($(findstring ram, $(MAKECMDGOALS)),)
    TXT_IMG_LOC = RAM
else ifneq ($(filter Library library libraries,$(TXT_BUILD)),)
    TXT_IMG_LOC = <N/A>
else
    TXT_IMG_LOC = Flash
endif

# Debug/Release (default to release build)
TXT_DEBUG = Release
ifeq ($(DEBUG),1)
    TXT_DEBUG = Debug
else ifneq ($(findstring debug, $(CL_TARGET)),)
    TXT_DEBUG = Debug
else ifneq ($(findstring test, $(CL_TARGET)),)
    TXT_DEBUG = Debug
endif

# Trap clean & other builds to avoid banner display
ifneq ($(findstring clean, $(MAKECMDGOALS)),)
    TXT_PLATFORM=
else ifneq ($(findstring default, $(MAKECMDGOALS)),)
    TXT_PLATFORM=
else ifeq ($(MAKECMDGOALS),)
    # Empty command-line (display help)
    TXT_PLATFORM=
else ifeq ($(CL_TARGET),)
    ifneq ($(CL_PLATFORM),makelib)
        # No target specified (help for platform)
        TXT_PLATFORM=
    endif
endif

# Skip building specific libraries based on environment overrride
TXT_LIB_EXCLUDED :=
ifeq ($(SKIP_LIB_BPL),1)
    LIB_TO_EXCLUDE_BUILD = backplane
    TXT_LIB_EXCLUDED += BPL
endif

ifeq ($(SKIP_LIB_PLDM),1)
    SKIP_PLDM := 1
endif

ifeq ($(pldm),0)
    SKIP_PLDM := 1
endif

ifeq ($(SKIP_PLDM),1)
    LIB_TO_EXCLUDE_BUILD += pldmlib
    TXT_LIB_EXCLUDED += PLDM

    # Override to platform makefiles to skip linking with PLDM library
    pldm := 0
    export pldm
endif

ifeq ($(SKIP_LIB_OOB),1)
    SKIP_OOB := 1
endif

ifeq ($(mctp),0)
    SKIP_OOB := 1
endif

ifeq ($(SKIP_OOB),1)
    LIB_TO_EXCLUDE_BUILD += ooblib oobshim
    TXT_LIB_EXCLUDED += OOB OOBSHIM

    # Override to platform makefiles to skip linking with mctp shim/library files
    mctp := 0
    export mctp

    # Override to platform makefiles to skip linking PLDM shim/library files
    pldm := 0
    export pldm
endif

ifeq ($(SKIP_LIB_SPDM),1)
    SKIP_SPDM := 1
endif

ifeq ($(SKIP_LIB_PTRACE),1)
    SKIP_PTRACE := 1
endif

ifeq ($(ptrace),0)
    SKIP_PTRACE := 1
endif

ifeq ($(SKIP_PTRACE),1)
    LIB_TO_EXCLUDE_BUILD += ptracelib
    TXT_LIB_EXCLUDED += PTRACE

    # Override to platform makefiles to skip linking with PTRACE library
    ptrace := 0
    export ptrace
endif

export LIB_TO_EXCLUDE_BUILD

# Include the API folders for the VS PMG library
PMGLIB := pciemgrvs

# Make the PMGLIB available to child makefiles so they link with the
# API folder from the corresponding PMG
export PMGLIB

# Make COSIM variable available to child makefiles so libraries
# can compile the correct code blocks as marked by C-preprocessor directives
export COSIM

# Make chip revision available to child makefiles
export REVA0

#****************************************************************************
# Include the standard switch makefile defaults
#****************************************************************************
include makedefs.inc

# Display banner
ifneq ($(TXT_PLATFORM),)
    $(info )
    $(info ==================================================)
    $(info *)
    $(info *  Build         :  $(TXT_BUILD) )
    $(info *  Platform      :  $(TXT_PLATFORM) )
    $(info *  Target HW     :  $(TXT_TARGET) )
    $(info *  PCIe Mgr      :  $(TXT_PMG_TYPE) )
    $(info *  Image Loc     :  $(TXT_IMG_LOC) )
    $(info *  Config        :  $(TXT_DEBUG) )
    $(info *  CPU           :  $(TXT_CPU) )
    $(info *  Tools         :  $(TXT_TOOLS) )
ifneq ($(LIB_TO_EXCLUDE_BUILD),)
  ifeq ($(findstring Library, $(TXT_BUILD)),)
    $(info *  Libs skipped  :  $(strip $(TXT_LIB_EXCLUDED)) )
  endif
endif
    $(info *)
    $(info ==================================================)
    $(info )
endif

#
# Generate all the lib targets in the form library.lib
# It is assumed that all libraries will have a library.lib target and
# a library.clean target
#
LIB_BUILD_TARGETS = $(foreach name,$(LIBMAKENAMES),$(name).lib)
LIB_CLEAN_TARGETS = $(foreach name,$(LIBMAKENAMES),$(name).clean)

# Create SMM clean target in such way that- when the source code has
# the makefile to create the smm.bin, remove the atlassmm/bin directory
# but don't delete the atlassmm/bin directory and any files if source
# doesn't have makefile to generate smm.bin. In short - we shouldn't
# be removing the files that we can't create again.
#
SMM_CLEAN_TARGET:
ifneq ($(wildcard $(SMMBUILDPATH)/makefile),)
SMM_CLEAN_TARGET: $(SMMBINFILE).clean
endif

#
# Declare the targets that don't make a physical file
#
.PHONY: makelib dox cleanall cleanlib $(PLATFORMNAMES) $(LIBMAKENAMES)
.PHONY: timemake debugmake armpkg ghspkg package pdf relDoxpkg relPackageFinish
.PHONY: smm smm.clean $(SMMBINFILE).clean


#
# This target handles all the platform targets in the form "make platform"
# Note: This could be switched to use EXPLICIT_TEMPLATE if needed
#
$(PLATFORMNAMES) :
	@$(MAKE) $(MAKEOPTS) -C $(PLATFORMPATH)/$@

#
# This target handles all the library targets in the form "make library"
#
$(foreach name,$(LIBMAKEDIRS),$(eval $(call EXPLICIT_TEMPLATE,$(notdir $(name)),,$(name))))

#
# This handles all of the library.<make target> targets
#
# Note: This construct uses the IMPLICIT_TEMPLATE as a template for each
#       name in LIBMAKENAMES and creates a make implicit target.  The $(eval)
#       function inserts the actual lines into the makefile.  The $(call) function
#       inserts the 3 parameters into the template.
#
$(foreach name,$(LIBMAKEDIRS),$(eval $(call IMPLICIT_TEMPLATE,$(notdir $(name)),,$(name))))


#
# Don't make the libraries for any of the clean targets
#
$(addsuffix .clean,$(PLATFORMNAMES)) :
	$(ECHO) "Processing $@"
	@$(MAKE) $(MAKEOPTS) -C $(PLATFORMPATH)/$(basename $@) $(subst .,$(SPACE),$(suffix $@))

#
# Except for the clean target, all platform targets in the
# form "make platform.platform_target" are processed here
#
# The makelib target is executed first (second parm passed in $(call) function)
#
# Note: This construct uses the IMPLICIT_TEMPLATE as a template for each
#       name in PLATFORMNAMES and creates a make implicit target.  The $(eval)
#       function inserts the actual lines into the makefile.  The $(call) function
#       inserts the 3 parameters into the template.
#
$(foreach name,$(PLATFORMNAMES),$(eval $(call IMPLICIT_TEMPLATE,$(name),makelib,$(PLATFORMPATH)/$(name))))


#****************************************************************************
# General build targets
#****************************************************************************

#
# smm targets for direct builds
#
smm : $(SMMBINFILE)
smm.clean : $(SMMBINFILE).clean

#
# Make all libraries
#
makelib : $(LIB_BUILD_TARGETS)


#
# Run the clean target for all platforms
#
cleanall : $(addsuffix .clean,$(PLATFORMNAMES)) $(LIB_CLEAN_TARGETS) clean SMM_CLEAN_TARGET

#
# Run the clean target for all platforms
#
cleanlib : $(addsuffix .cleanlib,$(LIBMAKENAMES))


#
# Run the clean target
#
clean :
	@$(ECHO) "*"
	@$(ECHO) "* PCIFW: Deleting all o, axf, map, def, lst, and bin files"
	@$(ECHO) "*"
	$(OPT_DISP)$(RMDIR_SCRIPT) out


#
# Generate Doxygen documenation
#
dox : BUILDPATH = build
dox : OUTPATH = out
dox :
	@$(MKDIR_SCRIPT) $(OUTPATH) $(OUTPATH)/api
	(cd $(BASEPATH); $(DOXYGEN) $(BUILDPATH)/Doxyfile 2>$(BUILDPATH)/$(OUTPATH)/dox.err)
	@$(ECHO) "*"
	@$(ECHO) "**** Doxygen Error Output Follows ****"
	@$(ECHO) "*"
	@$(CAT) $(OUTPATH)/dox.err
	@$(ECHO) "* [End of Doxygen output]"


#
# Create PDF output of Dox files
#
# Note: This is experimental
#
pdf : OUTPATH = out
pdf :
	@$(ECHO) "**** Generate PDF file ****"
	( $(CD) $(OUTPATH)/api/latex; \
		$(PDFLATEXPATH)pdflatex refman.tex  ; \
		$(PDFLATEXPATH)makeindex refman.idx ; \
		$(PDFLATEXPATH)pdflatex refman.tex )

	( $(CD) $(OUTPATH)/api/latex; \
    latex_count=5 ; \
    while $(MAKESHELLBINPATH)grep -s "Rerun (LaTeX|to get cross-references right)" refman.log && [ $$latex_count -gt 0 ] ;\
        do \
          $(MAKESHELLBINPATH)pwd ; \
          echo "Rerunning latex...." ;\
          $(PDFLATEXPATH)pdflatex refman.tex ;\
          latex_count=`$(MAKESHELLBINPATH)expr $$latex_count - 1` ;\
        done )


#
# These variables are used by the following "package" targets which are used by Avago
# Technologies when creating distribution packages
#

PACKAGEDIRROOT := ../../../bld_rel
PACKAGEDIRBASE := $(PACKAGEDIRROOT)/pci_arm_fw
PACKAGEDIRPLATFORM := $(PACKAGEDIRBASE)/platform

DBGPACKAGEDIRROOT := ../../../bld_dbg
DBGPACKAGEDIRBASE := $(DBGPACKAGEDIRROOT)/pci_arm_fw
DBGPACKAGEDIRPLATFORM := $(DBGPACKAGEDIRBASE)/platform

# Default Readme filename for package
README_FILENAME = SwitchFw_Readme

ifeq ($(pkg),1)
    README_FILENAME = SwitchFwSDK_Readme
    export pkg := 1
else ifeq ($(pkg),2)
    README_FILENAME = SwitchFwRestrictedSrc_Readme
endif

#
# Tar and Gzip documentation and place in directory for release
#
# Note: This is intended for use by Avago for our release process
#
relDoxpkg : BUILDPATH = build
relDoxpkg : OUTPATH = out
relDoxpkg : dox
	@$(ECHO) "**** Compress Documentation ****"
	@$(ECHO) "*"
	($(CD) $(OUTPATH); $(TAR) -cf pciApiHtml.tar api/html/*)
	$(OPT_DISP)$(ZIP) $(BASEPATH)/$(BUILDPATH)/$(OUTPATH)/pciApiHtml.tar.7z $(BASEPATH)/$(BUILDPATH)/$(OUTPATH)/pciApiHtml.tar
	$(OPT_DISP)$(RM) $(BASEPATH)/$(BUILDPATH)/$(OUTPATH)/pciApiHtml.tar
	-@$(CHMODRW) $(PACKAGEDIRPLATFORM)/pciApiHtml.tar.7z
	@$(CP) -f $(OUTPATH)/pciApiHtml.tar.7z $(PACKAGEDIRPLATFORM)

dbgDoxpkg : BUILDPATH = build
dbgDoxpkg : OUTPATH = out
dbgDoxpkg : dox
	@$(ECHO) "**** Compress Documentation ****"
	@$(ECHO) "*"
	($(CD) $(OUTPATH); $(TAR) -cf pciApiHtml.tar api/html/*)
	$(OPT_DISP)$(ZIP) $(BASEPATH)/$(BUILDPATH)/$(OUTPATH)/pciApiHtml.tar.7z $(BASEPATH)/$(BUILDPATH)/$(OUTPATH)/pciApiHtml.tar
	$(OPT_DISP)$(RM) $(BASEPATH)/$(BUILDPATH)/$(OUTPATH)/pciApiHtml.tar
	-@$(CHMODRW) $(DBGPACKAGEDIRPLATFORM)/pciApiHtml.tar.7z
	@$(CP) -f $(OUTPATH)/pciApiHtml.tar.7z $(DBGPACKAGEDIRPLATFORM)


#
# Create complete release package
#
# Note: This is intended for use by Broadcom for our release process
#       $(DATE) is only used to track compile time
#
package : cleanlib
	$(MAKE) armpkg
	$(MAKE) --no-print-directory relDoxpkg
	$(MAKE) --no-print-directory relPackageFinish

dbgpackage : cleanlib
	$(MAKE) dbgarmpkg
	$(MAKE) --no-print-directory dbgDoxpkg
	$(MAKE) --no-print-directory dbgPackageFinish

#
# The final copies.  This is done as a separate target to simplify manually
# executing the package steps.
#

relPackageFinish :
	-@$(CHMODRW) $(BASEPATH)/docs/pdf/$(README_FILENAME).txt
	-$(CP) $(BASEPATH)/docs/pdf/$(README_FILENAME).txt $(PACKAGEDIRPLATFORM)
	-@$(CHMODRW) $(NVDATASCHEMAFILE)
	-$(CP) $(NVDATASCHEMAFILE) $(PACKAGEDIRPLATFORM)
	-@$(CHMODRW) $(SBRSCHEMAFILE)
	-$(CP) $(SBRSCHEMAFILE) $(PACKAGEDIRPLATFORM)
	-@$(CHMODRW) $(ROMIMAGE)
	-$(CP) $(ROMIMAGE) $(PACKAGEDIRPLATFORM)
	-@$(CHMODRW) $(SBRIMAGE)
	-$(CP) $(SBRIMAGE) $(PACKAGEDIRPLATFORM)
	-@$(CHMODRW) $(CUSTOMIMAGE)
	-$(CP) $(CUSTOMIMAGE) $(PACKAGEDIRPLATFORM)

dbgPackageFinish :
	-@$(CHMODRW) $(BASEPATH)/docs/pdf/$(README_FILENAME).txt
	-$(CP) $(BASEPATH)/docs/pdf/$(README_FILENAME).txt $(DBGPACKAGEDIRPLATFORM)
	-@$(CHMODRW) $(NVDATASCHEMAFILE)
	-$(CP) $(NVDATASCHEMAFILE) $(DBGPACKAGEDIRPLATFORM)
	-@$(CHMODRW) $(SBRSCHEMAFILE)
	-$(CP) $(SBRSCHEMAFILE) $(DBGPACKAGEDIRPLATFORM)
	-@$(CHMODRW) $(ROMIMAGE)
	-$(CP) $(ROMIMAGE) $(DBGPACKAGEDIRPLATFORM)
	-@$(CHMODRW) $(SBRIMAGE)
	-$(CP) $(SBRIMAGE) $(DBGPACKAGEDIRPLATFORM)
	-@$(CHMODRW) $(CUSTOMIMAGE)
	-$(CP) $(CUSTOMIMAGE) $(DBGPACKAGEDIRPLATFORM)

#
# This target builds all the GHS compiled packages.
#
ghspkg : cleanall
	$(MAKE) evalfw.package ghs=1
	$(MAKE) rdk.package ghs=1


#
# This target builds all the ARM RVDS compiled packages.
#
armpkg : cleanall
	$(MAKE) evalfw.package ghs=0
	$(MAKE) rdk.package ghs=0
	$(MAKE) hba.package ghs=0
	$(MAKE) 16e_hba.package ghs=0
	$(MAKE) vsfw.package ghs=0
	$(MAKE) cosim.package ghs=0

dbgarmpkg : cleanall
	$(MAKE) evalfw.dbgpackage ghs=0
	$(MAKE) rdk.dbgpackage ghs=0
	$(MAKE) hba.dbgpackage ghs=0
	$(MAKE) 16e_hba.dbgpackage ghs=0
	$(MAKE) vsfw.dbgpackage ghs=0
	$(MAKE) cosim.dbgpackage ghs=0

#
# This target is intended to be used if information regarding the versions of the
# compile tools are needed and cannot otherwise be easily determined.
#
# From the command line the intended usage is:  make debugmake dtarget=<final make target>
#
# For example: make debugmake dtarget=package, this will output the ARM license details,
# shell path, the perl, make and doxygen versions, and information on the compilers
# and then build the package target.
#
# Errors are ignored and in some cases expected
#
debugmake:
	$(ECHO) "PACKAGEDIRROOT=$(PACKAGEDIRROOT)"
	$(ECHO) "PACKAGEDIRBASE=$(PACKAGEDIRBASE)"
	$(ECHO) "PACKAGEDIRPLATFORM=$(PACKAGEDIRPLATFORM)"
	$(ECHO) "ARMLMD_LICENSE_FILE=$(ARMLMD_LICENSE_FILE)"
	$(ECHO) "GHS_LMHOST=$(GHS_LMHOST)"
	$(ECHO) "GHS_LMPORT=$(GHS_LMPORT)"
	$(ECHO) "PATH=$(PATH)"
	$(ECHO) "PERL=$(PERL)"
	-which $(firstword $(PERL))
	-$(PERL) -v
	$(ECHO) "MAKE=$(MAKE)"
	-which $(MAKE)
	-$(MAKE) -v
	$(ECHO) "DOXYGEN=$(DOXYGEN)"
	-which $(firstword $(DOXYGEN))
	-$(DOXYGEN) --help
	$(ECHO) "AS=$(AS)"
	-which $(firstword $(AS))
	-$(AS) --help
	$(ECHO) "TCC=$(TCC)"
	-which $(firstword $(TCC))
	-$(TCC) --help
	$(ECHO) "OUTPATH=$(OUTPATH)"
	$(ECHO) "CDEP_LIST=$(C_DEPLIST)"
	$(MAKE) $(dtarget)


#
# This target uses the date utility to time how long it takes to make the
# supplied target.  Usage:  make timemake target=<target to build>
#
timemake:
	-$(DATE)
	$(MAKE) $(target)
	-$(DATE)
