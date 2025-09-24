#***************************************************************************
#*                                                                         *
#*  (c) 2018-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
#*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
#*                                                                         *
#***************************************************************************
#*
#*               Name:  makefile
#*              Title:  PCIFW Makefile for RDK Platform
#*         Programmer:  Pavan Uppu
#*      Creation Date:  February 28, 2018
#*
#*  Version History
#*  ---------------
#*
#*  Date      Who   Description
#*  --------  ---   -----------------------------------------------------
#*  06/19/24  KB    DCSG01733882: CSET DCSG01710445: Use SBR file during PLDM
#*                                firmware package generation
#*  04/01/24  KB    DCSG01652496: Rearrange loader files needed as part flash
#*                                table validation by loader and need to jump
#*                                from loader to FMC/IBR during loader failure
#*  08/18/23  PT    DCSG01379926: Changes to fix ramdebug compilation with smm
#*  02/15/23  GH    DCSG01373140: Remove flags and files for Ethernet support
#*  01/03/23  SYI   DCSG01392321: Remove PMGVS and getmode function
#*  11/14/22  JA    DCSG01335158: Removed PIC code macros for FW and added FMCNAME
#*  08/26/22  KB    DCSG01302701: Move key-update and certificate provisioning
#*                                to security library
#*  07/12/22  SS    DCSG01263653: Enable Mfg Certificate Provisioning Support
#*  07/05/22  VP    DCSG01212396: Make build infrastructure change under Git
#*  06/14/22  KB    DCSG01221190: Add flags to forward FwFamily and Oemfamily to
#*                                romimage.pl from platform makefiles
#*  06/10/22  AH    DCSG01238773: Disable Mfg Certificate Provisioning Support
#*  04/27/22  KB    DCSG01102254: Integrate key update file as part of main fw
#*  04/27/22  AH    DCSG01147882: Add security key and certificate mgmt files
#*  04/25/22  KB    DCSG01194220: Add USD XML as part of platform package
#*  02/17/22  VP    DCSG01129416: Remove ATLAS_TGT references for dir. layout changes
#*  02/18/22  SR    DCSG01135002: Removed compile option for GPIO slotnum override
#*  02/03/22  KB    DCSG01078506: Remove oob_common and ooblib conditional checks.
#*                  Atlas2 uses only ooblib
#*  01/21/22  PS    DCSG01083434: Update file names starting with pci4 to pci
#*  01/11/22  VP    DCSG01112352: Move enablement of ISR profile to HAL library
#*  01/06/22  MS    DCSG01107753: Updated input parameters of PLDM Gen Tool
#*  01/06/22  KB    DCSG01111296: Add PLDM compliant FW in RDK package
#*  12/09/21  MS    DCSG00945634: Updated to generate PLDM compliant base fw image
#*  11/26/21  KB    DCSG01070402: Enable MCTP CLI when mctpcli=1
#*  11/04/21  KB    DCSG01040994: Use ooblib and remove oob_common in Atlas2
#*  10/25/21  MS    DCSG00945623: Added MCTP PCIe Shim layer support based on
#*                  new OOB Library and removed old MCTP files, for Atlas2 only.
#*  10/22/21  LT    DCSG01003709: Add armMmuDump.c function to MMU source code
#*                  and add armCommon.s to both pic and non-pic build
#*  09/30/21  SR    DCSG01051880: Modify BASEPATH and set absolute paths for
#                   Atlas common code directory change
#*  09/22/21  SR    DCSG00952830: Enable backplane module in RDK build
#*  08/12/21  MS    DCSG00945617: Add OOBLib based MCTP base Shim layer
#*  07/26/21  KB    DCSG00946465: Enable Atlas1 and Atlas2 specific macros
#                   for differntiating Atlas1 vs Atlas2 code
#*  06/08/21  VP    DCSG00952542: Updates for switching to use XML SBRs
#*  04/09/21  VP    DCSG00937183: Add support to create Atlas2 A0 recovery images
#*  03/12/21  MC    DCSG00831326: Add support for PTrace
#*  11/20/20  VP    DCSG00426464: Updated platform paths for "tar" target
#*  11/12/20  VP    DCSG00324014: Updates to support Altas2 flash boot
#*  08/03/20  VP	DCSG00310666: Set default to link with PMG VS-mode library
#*  07/21/20  SAN   DCSG00299473: Dynamically create platformVer.h for version info
#*  06/24/20  MS    DCSG00241421: Added support to generate PLDM fw file
#*  06/02/20  KD    DCSG00132169 : Enable PLDM Type-2 support (Monitor and control).
#*  12/05/19  MS    PEXSW-316: Added PLDM Type 5 support(Firmware update)
#*  10/30/19  PS    PEXSW-1438: Add option to Package Expansion ROM
#*                  into FW image
#*  10/24/19  HS    PEXSW-1478: Add option to offset slot num using GPIO(s)
#*  06/27/19  MS    PEXSW-323: Added support for PLDM Type 2
#*  06/26/19  PU    PEXSW-538: Added oemVpd.c for VPD Support
#*  06/20/19  PU    PEXSW-1268: Fix Debug Package build
#*  06/16/19  VP    PEXSW-610:  Add platformFunction.c to compiled sources
#*  05/21/19  VP    PEXSW-1170: Changes to build backplane as a library
#*  05/08/19  HS    PEXSW-1151: Remove change to compile tcp and telnet for
#*                  only debug build
#*  03/08/19  PU    PEXSW-635: Remove Creating Recovery SBR Image in Package
#*  03/05/19  MS    PEXSW-958: Add support for PLDM
#*  03/04/19  PU    PEXSW-537: Fix Adding cliDebug for Debug Builds
#*  02/11/19  PU    PEXSW-831: Add support to build Debug Package
#*  01/18/19  PRV   PEXSW-827: Added change to compile tcp and telnet only
#*                  for debug build
#*  12/21/18  SRD   PEXSW-50: Added compile option for backplane support
#*  07/16/18  PU    PEXSW-310: Enable creating source archive for release
#*  06/18/18  HR    PEXSW-203: Added compile option for backplane support
#*  04/17/18  KAM   SCGCQ01719904: Add compile option for boot time profiling
#*  04/06/18  PU    SCGCQ01687047: Added rule to copy Base SBR Binary to
#*                                 Release Directory
#*  02/28/18  PU    SCGCQ01607988: Initial version seeded from evalfw
#*
#*
#* Description
#* ------------
#*      This is the PCIFW Makefile for RDK Platform.
#*-------------------------------------------------------------------------
#*

#       NOTES:
#
#       The following executable programs must also be in the operating system
#       executable path or must have environment variables pointing to them:
#
#               armcc                   ; ARM C Compiler, DS-5 V5.x
#               armasm                  ; ARM Macro Assembler, DS-5 V5.x
#               armlink                 ; ARM Linker, DS-5 V 5.x
#               fromelf                 ; ARM fromelf tool
#               make                    ; GNU Make
#               perl                    ; A perl interpreter
#
#
#       Make command line define examples:
#               ses=1           Compile in the SES code
#               tcp=1           Compile in the TCP/IP code
#               dev=number      Compile in developer firmware revision number decimal range 0-255
#               oemId=number    Compile in an Oem Family Id number into the build
#               fwId=number     Compile in a FW Family Id number into the build
#

#
# *** THESE VARIABLES NEED TO BE UPDATED FOR EACH PLATFORM TYPE
#

# This variable is generated automatically from the current directory path
PLATFORM = $(notdir $(shell $(PWD)))

# The DONT_USE_LIBS variable may be used to prevent a 'standard' SDK library
# from being included.  Values include any combination of:  ses hal
#
DONT_USE_LIBS =

# The VPATH_PREFIX variable is used to set paths to be searched before any
# of the 'standard' SDK directories are searched.  This directories must
# be separate by a colon ':'.
#
VPATH_PREFIX = $(ROOTPATH)/base/init/src

# The INCLUDEPATH_PREFIX variable is used to set paths to be searched by the
# compiler for all 'include' files.
#
INCLUDEPATH_PREFIX = .$(INCPATHDELIMIT)$(ROOTPATH)/base/init/inc

PREDEFINE = --predefine$(SPACE)

#
# Default Target
#
default :
	$(ECHO) "*"
	$(ECHO) "* $(PLATFORM) Makefile: Specify target..."
	$(ECHO) "*"
	$(ECHO) "*        clean - Remove all (.o,.map,.axf, and .lst)"
	$(ECHO) "*        debug - Build Debug axf file for platform"
	$(ECHO) "*     ramdebug - Build Debug axf file for platform RAM"
	$(ECHO) "*      release - Build Release axf and rom file for platform"
	$(ECHO) "*         test - Build Debug test axf and rom file"
	$(ECHO) "*"


#****************************************************************************
# PATH DECLARATIONS:
#****************************************************************************

# This variable must be defined and must point to the top of the base component
ROOTPATH = ../../..
BASEPATH = $(ROOTPATH)/base

# Object output path
OUTPATHBASE      = out
OUTPATH          = $(OUTPATHBASE)
OUTDBGPATH    = $(OUTPATHBASE)/outDbg
OUTRELPATH    = $(OUTPATHBASE)/outRel
OUTRAMPATH    = $(OUTPATHBASE)/outRam
OUTPATHDIRS   = $(OUTPATHBASE) $(OUTDBGPATH) $(OUTRELPATH) $(OUTRAMPATH)

# Specify the Vendor - Platform name for this build (only used for release builds).
# Limit this string to 31 characters.
# NOTE:  The default is to use the VENDOR_NAME field in the version.txt file.  To
# override the version.txt file value either uncomment the platformName line below
# or specify on the make command line such as:
#     make rdk.release platformName='"Company - Platform"'


# For Debug Builds, Platform Name is used in the Vendor String
ifeq ($(DEBUG),1)
    platformName = "RDK"
endif


# Specify the Major Version field for this build, zero indicates a test build.
# NOTE:  The default is to use the FwVersionMajor field in the version.txt file to
# obtain the major version.  To override the version.txt file value either uncomment
# the majorVersion line below or specify on the make command line such as:
#      make rdk.debug majorVersion=99

#majorVersion = 0

# Set the default IMG_PATH.  This can be overridden to change the location
IMG_PATH = .

# Default build name
BLDNAME = pcifw_rdk

# Default Scatter File Name for Main FW and RAM Image
BLD_SCATTER_FILE = pcifw

# LDRNAME can be overridden to null to prevent the loader from compiling
LDRNAME = loader

# Default file name for FMC Loader
FMCNAME = fmcLoader

# tcp is defined for conditionally compiling the TCPIP feature.
# Note: By default tcp is enabled.  Disable by setting tcp=0
#
ifndef tcp
    tcp = 1
endif

# mctp is defined for conditionally compiling the MCTP feature.
# Note: By default mctp is enabled.  Disable by setting mctp=0
#
ifndef mctp
    mctp = 1
endif

# pldm is defined for conditionally compiling the PLDM feature.
# Note: By default pldm is enabled. Disable by setting pldm=0
#
ifndef pldm
    pldm = 1
endif

# telnet is defined for conditionally compiling the Telnet feature.
# Note: By default telnet is enabled.  Disable by setting telnet=0
# If tcp=0 then telnet will not be enabled.
#
ifndef telnet
    telnet = 1
endif

# SBR source file basename (no extension)
SBRNAME = pciSBR_rdk

# Mfg NVDATA source file basename (no extension)
NVDATANAME = pciMfg_rdk

# USD config file basename (no extension)
NVDATANAMEUS = pciUnitSpecific_rdk

# ses is defined for conditionally compiling the SES feature.
# Note: By default ses is enabled.  Disable by setting ses=0
#
ifndef ses
ses = 1
endif

# Set EROM = 1 to enable packaging Expansion ROM into FW image
#
ifndef EROM
EROM = 0
endif

# timeboot is defined for conditionally compiling a feature which utilizes
# the 2nd timer (HALI_TIMER_2) to time how long it takes to boot
# (start time occurs either via SBR writes or at the beginning of the
# bootloader).  The end time is just after PCIe initialization is complete.
# Note: By default timeboot is enabled.  Disable by setting timeboot=0
# If timeboot=0 then timeboot will not be enabled and HALI_TIMER_2 will
# not be used.
#
ifndef timeboot
timeboot = 1
endif

# memtest is defined for conditionally compiling a feature which
# performs Memory Tests.
# Enabling this feature Significately increases the Boot Time!
# Note: By default memtest is disabled.  Enable by setting memtest=1
#
ifndef memtest
memtest = 0
endif

# dev is defined for adding developer build numbers to the firmware image
ifndef dev
dev = 0
endif

# mctpcli is defined for conditionally compiling the MCTP CLI debugging feature.
# Note: By default mctpcli is disabled.
#
ifndef mctpcli
    mctpcli = 0
endif

# backplane is defined for conditionally compiling with the
# ENABLE_BACKPLANE_SUPPORT feature.
ifndef backplane
    backplane = 1
endif

# ptrace is defined for conditionally compiling the PTrace feature
# Note: By default ptrace is enabled.
ifndef ptrace
    ptrace = 1
endif

# oemId is defined for adding the Oem Family Id to the FwHeader image checks
# By default this value is obtained from the version.txt file.
# If OemFamily is to be statically set in the makefile, define $(oemId) to a
# value of your choosing before the ifdef segment of code below.
# Decimal or Hex are correct inputs to this variable.

ifdef oemId
    OemFamily = $(oemId)
    OEM_FLAG  = /o
    OEM_FAMILY_FLAG_ROMIMAGE = -s
endif

# fwId is define for adding the Fw Family Id to the FwHeader image checks
# By default this value is obtained from the version.txt file.
# If FwFamily is to be statically set in makefile, define $(fwId) to a value.
# before the ifdef segment of code below. Decimal or Hex are correct inputs to
# this variable.
# Broadcom currently reserves this field for switch silicon platform generations.

ifdef fwId
    FwFamily      = $(fwId)
    FWFAMILY_FLAG = /f
    FWFAMILY_FLAG_ROMIMAGE = -r
endif

# platformName is defined for adding a platform specific string to the FwHeader.
# By default this value is obtained from the version.txt file.
# If platformName is to be statically set in makefile, define $(platformName)
# to a value before the ifdef segment of code below.

ifdef platformName
OemPlatformName = $(platformName)
OEM_NAME_FLAG  = /n
endif

# majorVersion is defined for adding the Major Version Field to the version number.
# By default this value is obtained from the version.txt file.
# If majorVersion is to be statically set in makefile, define $(majorVersion)
# to a value before the ifdef segment of code below.

ifdef majorVersion
OemMajorVersion = $(majorVersion)
OEM_MAJOR_FLAG  = /m
endif

# If rodata_region=1 is defined then place RO-DATA in IRAM.
#
# flag is not considered by the scatter file
ifdef rodata_region
ifeq ($(rodata_region),1)
LINK_PREDEFINES += --pd="-DRODATA_REGION=RODATA_IN_IRAM"
endif
endif

#****************************************************************************
# SOURCE FILES DECLARATIONS:
#****************************************************************************

MMU_C_SRC       = armMmu.c bootmain.c armMmuDump.c

# Loader source files
LDR_C_SRC       = armExceptions.c ldrRetarget.c imageCommon.c imageValidate.c  \
                  mem.c fwLdrMain.c elfImage.c bootMisc.c
LDR_C_SRC_PIC   = bootInfoLoader.c
LDR_ASM_SRC     = vector.s memtest.s armCommon.s
LDR_ASM_SRC_PIC = ldrStart.s armInit.s commonInit.s armCommon.s

# Run-time source files
C_SRC := threadxCustom.c fwTraceDebug.c oemTraceDebug.c main.c scsiCmdHandler.c  \
         cliCore.c cliCommon.c cliUart.c cliPlatform.c cliUplDl.c xmodem.c       \
         fwInit.c oemPlatformCallback.c cliMisc.c cliPcie.c cliFwFaultConsole.c  \
         cliRelease.c inBandUart.c oemCli.c arbitraryRegSettings.c               \
         armFiqHandler.c armExceptions.c readWriteBuffer.c oemReadWriteBuffer.c  \
         mpiMessaging.c  mpiConfig.c oemPcieVdmEcho.c   \
         mpiConfigCurr.c fwHealth.c oemHealth.c fwLog.c fileStructure.c          \
         oemAbsStore.c retarget.c scsiTransport.c scsiPlatform.c                 \
         scsiUnitAttention.c platformFunction.c oemVpd.c armEnd.c bootInfo.c     \
         $(MMU_C_SRC)

# File for mbedtls shim
C_SRC += mbedtlsShim.c

ifneq ($(ptrace),0)
    C_SRC += cliPtrace.c ptraceMain.c
endif

ifneq ($(mctpcli),0)
    C_SRC += cliMctp.c
endif

# Only include the SES source files when SES is defined
ifneq ($(ses),0)
C_SRC += sesElementTopLevelDriver.c sesDeviceElementDriver.c sesDriveDetect.c                    \
         sesTemperatureSensorDriver.c sesCoolingElementDriver.c adt7476A.c sesConnectorDriver.c  \
         sesArrayDeviceDriver.c sesPowerSupplyDriver.c sesLldLedSgpio.c sesVoltageSensorDriver.c \
         sesSubEnclosureLowLevelDriver.c sesSubEnclosureTopLevelDriver.c sesEnclosureDriver.c    \
         sesCurrentSensorDriver.c sesUpsDriver.c sesElementTopLevelDriverInterface.c
endif

# Include cliDebug.c in Debug build ONLY
ifneq ($(findstring debug,$(MAKECMDGOALS)),)
    C_SRC += cliDebug.c
endif

C_SRC_PIC_COMMON = armEnd.c bootInfo.c bootMisc.c

RAM_C_SRC = fwFlashTable.c

ASM_SRC     = vector.s startup.s armInit.s commonInit.s fwFiqEntry.s register.s memtest.s armCommon.s
RAM_ASM_SRC = $(ASM_SRC) ramNvdata.s

# Set debug tools
GEN_DEBUG = $(BASEPATH)/build/genDebug.pl

# Set include folders
INCLUDEPATH_POSTFIX =

# Include the standard switch definitions, build rules, and targets
#
# Much of the core of the makefile system for the switch is set via
# makedefs.inc.  The placement and location of the variable definitions
# can impact the behavior of makedefs.inc
#
include $(BASEPATH)/build/makedefs.inc

########################### Default Code Defines  ############################
#
# These defines can be overridden from the make command line
#
# Add any platform-specific 'C' compiler definitions
# Note: Use 'CDEFS +=' instead of 'CDEFS =' to avoid clobber of global defs
#

ifneq ($(ses),0)
    # ses is true (enabled)
    CDEFS += -DENABLE_SES=1
endif

ifneq ($(timeboot),0)
    # timeboot is true (enabled)
    CDEFS += -DENABLE_TIME_BOOT=1
    ASM_EXTRA_DEFINES += $(PREDEFINE)\"ENABLE_TIME_BOOT SETL {TRUE}\"
endif

ifneq ($(memtest),0)
    CDEFS += -DENABLE_MEMORY_TEST=1
    ASM_EXTRA_DEFINES += $(PREDEFINE)\"ENABLE_MEMORY_TEST SETL {TRUE}\"
endif

ifneq ($(mctp),0)
    # mctp is true (enabled)
    CDEFS += -DENABLE_MCTP=1
endif

ifneq ($(pldm),0)
    # pldm is true (enabled)
    CDEFS += -DENABLE_PLDM=1
endif

ifneq ($(mctpcli),0)
    # MCTP CLI is true (enabled)
    CDEFS += -DENABLE_MCTP_TEST_HARNESS=1
endif

ifneq ($(backplane),0)
    # Backplane support is true (enabled)
    CDEFS += -DENABLE_BACKPLANE_SUPPORT=1
endif

ifneq ($(ptrace),0)
    # ptrace is true (enabled)
    CDEFS += -DENABLE_PTRACE=1
endif

#
# Additional dirs to search for .c and .h files
#
# Usually these dirs will belong to the platform from which
# this  current platform is derived. This facilitates using
# the common files directly from the parent platform.
#
# NOTE:    Add  separate  vars (like EVAL_PLATFORM_DIR) for
# every  dir to include in source file searches. Do not use
# a single var for multiple dirs.
#
COMMONPATH = ../common

#
# Target file search path(s)
#
# Use VPATH for .o, .c, .h and .s files.
#
VPATH += $(LDR_SRC_PATH) $(COMMONPATH)

#
# Add platform search dirs to standard include path
#
INCLUDEPATH := $(INCLUDEPATH)$(INCPATHDELIMIT)../$(PLATFORM)$(INCPATHDELIMIT)$(COMMONPATH)

#
# General build targets
#


#
# These targets don't represent output files
#
.PHONY: default clean _clean test release debug ramdebug tar package

#
# Remove all object files
#
clean :
	@$(ECHO) "*"
	@$(ECHO) "* $(PLATFORM): Deleting all o,axf,map, def, lst and bin files"
	@$(ECHO) "*"
	@$(RM) -v $(PLATFORM_VER_HDR)
	$(OPT_DISP)$(RMDIR_SCRIPT) $(OUTPATHBASE)
ifneq ($(pldm),0)
	$(ECHO) "Delete PLDM FW image utility"
	@$(RM) -v $(GENPLDMFW)
endif

#
# Build Debug AXF and ROM image enabling TEST and DEBUG code
#
test : TEST := 1
test : debug


#
# Build Debug AXF and ROM image enabling DEBUG code
#
# This target recursively calls make to update the list of targets that
# need to be made as the VPATH changes based on if this was a debug or
# release target
#
debug : DEBUG              := 1
debug : C_OPTIONS_OPT      := $(DEBUG_OPTIMIZATION_OPTION) -DFW_TRACE_MASK=0xFFFFFFFF -DOEM_TRACE_MASK=0xFFFFFFFF
debug : SHAL_LIB_FW_FILTER := $(SHAL_LIB_FW_FILTER_DBG)
debug : OUTPATH            := $(OUTDBGPATH)
debug : LIBS               := $(LINK_LIBS_DBG)
debug : $(PLATFORM_VER_HDR)
	$(OPT_EXTRA_LF)
	$(OPT_DISP)$(MKDIR_SCRIPT) $(OUTPATHDIRS)
	$(ECHO) 'MAK Flash FW image ($(BINFILE).fw)'
	$(OPT_DISP)$(MAKE) $(MAKEOPTS) $(BINFILE).fw $(SUBMAKE_VARIABLE_OVERRIDE) ASM_DEFINES="$(PREDEFINE)\"flashBuild SETL {TRUE}\" $(ASM_EXTRA_DEFINES)" C_SRC="$(C_SRC)"
ifneq ($(pldm),0)
	$(ECHO) 'GEN PLDM FW images'
	$(OPT_DISP)gcc -o $(GENPLDMFW) $(COMMONPATH)/$(GENPLDMFW_NAME).c -Wall
	$(OPT_DISP)$(GENPLDMFW) $(OUTDBGPATH)/$(BINFILE).fw -m=$(OUTDBGPATH)/$(NVDATANAME).xml -s=$(OUTDBGPATH)/$(SBRNAME).xml -f=$(OUTDBGPATH)/$(BINFILE)_pldm.fw
	$(OPT_DISP)$(GENPLDMFW) $(OUTDBGPATH)/$(BINFILE)_base.fw -m=$(OUTDBGPATH)/$(NVDATANAME)_base.xml -s=$(OUTDBGPATH)/$(SBRNAME)_base.xml -f=$(OUTDBGPATH)/$(BINFILE)_base_pldm.fw
endif
ifneq ($(REVA0),0)
	$(ECHO) ''
	$(ECHO) 'Apply A0 Workaround: BSW FW image ($(OUTPATH)/$(BINFILE)_base.fw)'
	$(OPT_DISP)$(APPLYA0WKND) 0 $(OUTPATH)/$(BINFILE)_base.fw $(SCRIPTVERBOSE)
	$(ECHO) 'Apply A0 Workaround: SSW FW image ($(OUTPATH)/$(BINFILE).fw)'
	$(OPT_DISP)$(APPLYA0WKND) 1 $(OUTPATH)/$(BINFILE).fw $(SCRIPTVERBOSE)
	$(ECHO) ''
endif

#
# Build a Debug AXF image to enable debugging from RAM
#
# This target is built and linked to be loaded directly into RAM by
# the ARM Realview ICE debugger.  Flash is not used to load or execute
# any code.
#
ramdebug : DEBUG              := 1
ramdebug : C_OPTIONS_OPT      := $(DEBUG_OPTIMIZATION_OPTION) -DRAMDEBUG=1 -DFW_TRACE_MASK=0xFFFFFFFF -DOEM_TRACE_MASK=0xFFFFFFFF
ramdebug : OUTPATH            := $(OUTRAMPATH)
ramdebug : SHAL_LIB_FW_FILTER := $(SHAL_LIB_FW_FILTER_RAM)
ramdebug : LIBS               := $(LINK_LIBS_RAM)
ramdebug : OBJECT_FILES       := $(RAM_ASM_SRC:.s=.o) $(C_SRC:.c=.o) $(RAM_C_SRC:.c=.o)
ramdebug : SCATTER_FILE       := pcifwRam.ld
ramdebug : FW_ENTRY_FUNC      := _fwMainEntry
ramdebug : $(PLATFORM_VER_HDR)
	$(OPT_EXTRA_LF)
	$(OPT_DISP)$(MKDIR_SCRIPT) $(OUTPATHDIRS)
	$(ECHO) 'MAK SSW RAM image ($(AXFFILE))'
	$(OPT_DISP)$(MAKE) $(MAKEOPTS) $(AXFFILE) $(SUBMAKE_VARIABLE_OVERRIDE) OBJECT_FILES="$(OBJECT_FILES)" \
	   SCATTER_FILE="$(SCATTER_FILE)" FW_ENTRY_FUNC="$(FW_ENTRY_FUNC)" \
	   ASM_DEFINES="$(PREDEFINE)\"ramBuild SETL {TRUE}\" $(PREDEFINE)'__NVDATABIN__ SETS \"$(NVDATANAME).bin\"'" \
	   C_SRC="$(C_SRC)"
	$(ECHO) ''
	$(ECHO) ' *** SSW RAM image ($(if $(findstring pciemgrvs,$(PMGLIB)),VS,TS)) created successfully ($(OUTPATH)/$(AXFFILE)) ***'

#
# Build RELEASE AXF and ROM image
#
# This target recursively calls make to update the list of targets that
# need to be made as the VPATH changes based on if this was a debug or
# release target.
#
release : R_FLAG             := /r
release : C_OPTIONS_OPT      := $(RELEASE_OPTIMIZATION_OPTION) -DFW_TRACE_MASK=0xFFFFFFFF -DOEM_TRACE_MASK=0xFFFFFFFF
release : OUTPATH            := $(OUTRELPATH)
release : SHAL_LIB_FW_FILTER := $(SHAL_LIB_FW_FILTER_REL)
release : LIBS               := $(LINK_LIBS_REL)
release : $(PLATFORM_VER_HDR)
	$(OPT_EXTRA_LF)
	$(OPT_DISP)$(MKDIR_SCRIPT) $(OUTPATHDIRS)
	$(ECHO) 'MAK Flash FW image ($(BINFILE).fw)'
	$(OPT_DISP)$(MAKE) $(MAKEOPTS) $(BINFILE).fw $(SUBMAKE_VARIABLE_OVERRIDE) ASM_DEFINES="$(PREDEFINE)\"flashBuild SETL {TRUE}\" $(ASM_EXTRA_DEFINES)" C_SRC="$(C_SRC)"
ifneq ($(pldm),0)
	$(ECHO) 'GEN PLDM FW images'
	$(OPT_DISP)gcc -o $(GENPLDMFW) $(COMMONPATH)/$(GENPLDMFW_NAME).c -Wall
	$(OPT_DISP)$(GENPLDMFW) $(OUTRELPATH)/$(BINFILE).fw -m=$(OUTRELPATH)/$(NVDATANAME).xml -s=$(OUTRELPATH)/$(SBRNAME).xml -f=$(OUTRELPATH)/$(BINFILE)_pldm.fw
	$(OPT_DISP)$(GENPLDMFW) $(OUTRELPATH)/$(BINFILE)_base.fw -m=$(OUTRELPATH)/$(NVDATANAME)_base.xml -s=$(OUTRELPATH)/$(SBRNAME)_base.xml -f=$(OUTRELPATH)/$(BINFILE)_base_pldm.fw
endif
ifneq ($(REVA0),0)
	$(ECHO) ''
	$(ECHO) 'Apply A0 Workaround: BSW FW image ($(OUTPATH)/$(BINFILE)_base.fw)'
	$(OPT_DISP)$(APPLYA0WKND) 0 $(OUTPATH)/$(BINFILE)_base.fw $(SCRIPTVERBOSE)
	$(ECHO) 'Apply A0 Workaround: SSW FW image ($(OUTPATH)/$(BINFILE).fw)'
	$(OPT_DISP)$(APPLYA0WKND) 1 $(OUTPATH)/$(BINFILE).fw $(SCRIPTVERBOSE)
	$(ECHO) ''
endif


#
# Generate debug strings prior to building the library
#
$(OUTPATH)/fwTraceDebug.c : $(COREINCPATH)/fwTraceDebugStrings.h $(CORESRCPATH)/fwTraceDebugTmpl.cst fwTraceDebug.h
	$(OPT_DISP)$(PERL) $(GEN_DEBUG) fw $(COREINCPATH)/fwTraceDebugStrings.h \
	$(CORESRCPATH)/fwTraceDebugTmpl.cst 0 > $(OUTPATH)/fwTraceDebug.c

$(OUTPATH)/fwTraceDebug.h : $(COREINCPATH)/fwTraceDebugStrings.h $(COREINCPATH)/fwTraceDebugTmpl.hst
	$(OPT_DISP)$(PERL) $(GEN_DEBUG) fw $(COREINCPATH)/fwTraceDebugStrings.h \
	$(COREINCPATH)/fwTraceDebugTmpl.hst 1 > $(OUTPATH)/fwTraceDebug.h

$(OUTPATH)/oemTraceDebug.c : $(OEMINCPATH)/oemTraceDebugStrings.h $(OEMSRCPATH)/oemTraceDebugTmpl.cst oemTraceDebug.h
	$(OPT_DISP)$(PERL) $(GEN_DEBUG) oem $(OEMINCPATH)/oemTraceDebugStrings.h \
        $(OEMSRCPATH)/oemTraceDebugTmpl.cst 0 > $(OUTPATH)/oemTraceDebug.c

$(OUTPATH)/oemTraceDebug.h : $(OEMINCPATH)/oemTraceDebugStrings.h $(OEMINCPATH)/oemTraceDebugTmpl.hst
	$(OPT_DISP)$(PERL) $(GEN_DEBUG) oem $(OEMINCPATH)/oemTraceDebugStrings.h \
        $(OEMINCPATH)/oemTraceDebugTmpl.hst 1 > $(OUTPATH)/oemTraceDebug.h


#
# Generate a tar file of the source code
#
# Note: This is intended for use by Broadcom for our release process
#
tar : PLATFORMDIR = pciefw/base/platform/$(PLATFORM)
tar : PLATFORM_DIRS_G3MISC =
tar : PLATFORMCOMMONDIR = pciefw/base/platform/common
tar : OUTDIR = $(BASEPATH)/../../$(TAROUTDIR)/pci_arm_fw/platform
tar : OUTFILE_RESTRICTEDSRC = $(join $(PLATFORM),restrictedsrc).tar
tar : OUTFILE = $(PLATFORM).tar
tar :
	$(OPT_DISP)$(MKDIR_SCRIPT) $(OUTDIR) $(OUTDIR)/$(PLATFORM)
	-@$(CHMODRW) $(OUTDIR)/$(PLATFORM)/$(OUTFILE).gz
	$(TAR) $(TAR_CREATE_OPT) $(OUTDIR)/$(PLATFORM)/$(OUTFILE) $(TAR_CORE_LIST) $(PLATFORMDIR) $(PLATFORMCOMMONDIR) \
	       $(PLATFORM_DIRS_G3MISC)
	$(GZIP) $(OUTDIR)/$(PLATFORM)/$(OUTFILE)
	-@$(CHMODRW) $(OUTDIR)/$(PLATFORM)/$(OUTFILE_RESTRICTEDSRC).gz
	-$(TAR) $(TAR_CREATE_OPT) $(OUTDIR)/$(PLATFORM)/$(OUTFILE_RESTRICTEDSRC) $(TAR_CORE_LIST_RESTRICTED_SRC)
	-$(GZIP) $(OUTDIR)/$(PLATFORM)/$(OUTFILE_RESTRICTEDSRC)

#
# Generate a release build, create a tar of the source
# and copy to the 'release' area.
#
# Note: This is intended for use by Broadcom for our release process
#
package : PLATFORMDIR = $(BASEPATH)/platform/$(PLATFORM)
package : PACKAGEDIRROOT = $(BASEPATH)/../../bld_rel
package : PACKAGEDIRBASE = $(PACKAGEDIRROOT)/pci_arm_fw
package : PACKAGEDIRPLATFORM = $(PACKAGEDIRBASE)/platform
package : BASENAME = $(BLDNAME)
package :
	$(OPT_DISP)$(MKDIR_SCRIPT) $(PACKAGEDIRROOT) $(PACKAGEDIRBASE) $(PACKAGEDIRPLATFORM) $(PACKAGEDIRPLATFORM)/$(PLATFORM)
	$(MAKE) release
	-@$(CHMODRW) $(PACKAGEDIRPLATFORM)/$(PLATFORM)/$(BASENAME).fw
	-@$(CHMODRW) $(PACKAGEDIRPLATFORM)/$(PLATFORM)/$(BASENAME)_base.fw
	-@$(CHMODRW) $(PACKAGEDIRPLATFORM)/$(PLATFORM)/$(BASENAME).axf
	-@$(CHMODRW) $(PACKAGEDIRPLATFORM)/$(PLATFORM)/$(BASENAME).htm
	-@$(CHMODRW) $(PACKAGEDIRPLATFORM)/$(PLATFORM)/$(BASENAME).map
	-@$(CHMODRW) $(PACKAGEDIRPLATFORM)/$(PLATFORM)/$(NVDATANAME).xml
	-@$(CHMODRW) $(PACKAGEDIRPLATFORM)/$(PLATFORM)/$(NVDATANAME)_base.xml
	-@$(CHMODRW) $(PACKAGEDIRPLATFORM)/$(PLATFORM)/$(SBRNAME).xml
	-@$(CHMODRW) $(PACKAGEDIRPLATFORM)/$(PLATFORM)/$(SBRNAME)_base.xml
	$(CP) $(OUTRELPATH)/$(BASENAME).fw         $(PACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTRELPATH)/$(BASENAME)_base.fw    $(PACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTRELPATH)/$(BASENAME).axf        $(PACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTRELPATH)/$(BASENAME).htm        $(PACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTRELPATH)/$(BASENAME).map        $(PACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTRELPATH)/$(NVDATANAME).xml      $(PACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTRELPATH)/$(NVDATANAME)_base.xml $(PACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTRELPATH)/$(SBRNAME).xml         $(PACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTRELPATH)/$(SBRNAME)_base.xml    $(PACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(PLATFORMDIR)/$(NVDATANAMEUS).xml   $(PACKAGEDIRPLATFORM)/$(PLATFORM)
ifneq ($(REVA0),0)
	$(CP) $(OUTRELPATH)/$(BASENAME)_recovery.fw    		$(PACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTRELPATH)/$(BASENAME)_base_recovery.fw    $(PACKAGEDIRPLATFORM)/$(PLATFORM)
endif
ifneq ($(pldm),0)
	$(CP) $(OUTRELPATH)/$(BASENAME)_pldm.fw         $(PACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTRELPATH)/$(BASENAME)_base_pldm.fw    $(PACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(GENPLDMFW)                              $(PACKAGEDIRPLATFORM)/$(PLATFORM)
endif
	$(MAKE) ramdebug
	-@$(CHMODRW) $(PACKAGEDIRPLATFORM)/$(PLATFORM)/$(BASENAME)_ramdebug.axf
	$(CP) $(OUTRAMPATH)/$(BASENAME).axf $(PACKAGEDIRPLATFORM)/$(PLATFORM)/$(BASENAME)_ramdebug.axf
	$(MAKE) tar TAROUTDIR=bld_rel

dbgpackage : PLATFORMDIR = $(BASEPATH)/platform/$(PLATFORM)
dbgpackage : BASENAME = $(BLDNAME)
dbgpackage : DBGPACKAGEDIRROOT = $(BASEPATH)/../../bld_dbg
dbgpackage : DBGPACKAGEDIRBASE = $(DBGPACKAGEDIRROOT)/pci_arm_fw
dbgpackage : DBGPACKAGEDIRPLATFORM = $(DBGPACKAGEDIRBASE)/platform
dbgpackage :
	$(OPT_DISP)$(MKDIR_SCRIPT) $(DBGPACKAGEDIRROOT) $(DBGPACKAGEDIRBASE) $(DBGPACKAGEDIRPLATFORM) $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)
	$(MAKE) debug
	-@$(CHMODRW) $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)/$(BASENAME).fw
	-@$(CHMODRW) $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)/$(BASENAME)_base.fw
	-@$(CHMODRW) $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)/$(BASENAME).axf
	-@$(CHMODRW) $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)/$(BASENAME).htm
	-@$(CHMODRW) $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)/$(BASENAME).map
	-@$(CHMODRW) $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)/$(NVDATANAME).xml
	-@$(CHMODRW) $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)/$(NVDATANAME)_base.xml
	-@$(CHMODRW) $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)/$(SBRNAME).xml
	-@$(CHMODRW) $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)/$(SBRNAME)_base.xml
	$(CP) $(OUTDBGPATH)/$(BASENAME).fw         $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTDBGPATH)/$(BASENAME)_base.fw    $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTDBGPATH)/$(BASENAME).axf        $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTDBGPATH)/$(BASENAME).htm        $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTDBGPATH)/$(BASENAME).map        $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTDBGPATH)/$(NVDATANAME).xml      $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTDBGPATH)/$(NVDATANAME)_base.xml $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTDBGPATH)/$(SBRNAME).xml         $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTDBGPATH)/$(SBRNAME)_base.xml    $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(PLATFORMDIR)/$(NVDATANAMEUS).xml   $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)
ifneq ($(REVA0),0)
	$(CP) $(OUTDBGPATH)/$(BASENAME)_recovery.fw    		$(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTDBGPATH)/$(BASENAME)_base_recovery.fw    $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)
endif
ifneq ($(pldm),0)
	$(CP) $(OUTDBGPATH)/$(BASENAME)_pldm.fw         $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(OUTDBGPATH)/$(BASENAME)_base_pldm.fw    $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)
	$(CP) $(GENPLDMFW)                              $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)
endif
	$(MAKE) ramdebug
	-@$(CHMODRW) $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)/$(BASENAME)_ramdebug.axf
	$(CP) $(OUTRAMPATH)/$(BASENAME).axf $(DBGPACKAGEDIRPLATFORM)/$(PLATFORM)/$(BASENAME)_ramdebug.axf
	$(MAKE) tar TAROUTDIR=bld_dbg
