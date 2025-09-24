#!/bin/perl -w

###########################################################################
#                                                                         #
#  (c) 2012-2014 Broadcom. All Rights Reserved. Broadcom Confidential.    #
#  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   #
#                                                                         #
###########################################################################
#
#           Name:  ghsTraceDebug.pl
#          Title:  Creator for trace debug files for different platforms.
#     Programmer:  Pravin Kumthekar
#  Creation Date:  May 17, 2012
#
#
#  Version History
#  ---------------
#
#  Date      Who   Description
#  --------  ---   -------------------------------------------------------
#  08/06/14  SVN   SCGCQ00738752: Copyright header updated.
#  08/08/12  PK    Updated document to remove references of SDK as
#                  SDK build is removed from Multi GUI.
#  05/17/12  PK    Initial version.
#
#
# Description
# ------------
#
#   1.  Use ghsTraceDebug.pl in GHS Multi project to create trace files
#       for platform. This perl file create different trace header files and
#       trace source files. This file creates oemTraceDebug.h, oemTraceDebug.c
#       fwTraceDebug.c, fwTraceDebug.h in three different folders
#       e.g. sas2xfw/platform/g3reval/out/outDbg,
#       sas2xfw/platform/g3reval/out/outRel,
#       sas2xfw/platform/g3reval/out/outRam
#
#   2.  File type of this file will be displayed as "PerlToTraceDebugFile" in
#       GHS Multi IDE.
#
#   3.  GHS does not have Perl as an in built file type.
#       genDebugCustomFile.bod placed in base/build is responsible for defining
#       this file type. This file defines Perl command as well as arguments to
#       this perl command.
#
#   NOTE: This Perl file acts as wrapper which uses genDebugCustomFile.bod from
#      /base/build directory. This function has dependencies on following
#      files.
#      fwTraceDebugStrings.h
#      fwTraceDebugTmpl.hst
#      fwTraceDebugTmpl.cst
#      oemTraceDebugStrings.h
#      oemTraceDebugTmpl.hst
#      oemTraceDebugTmpl.cst
#      base/build/genDebug.pl
#
#      We are using .bod file to execute Perl command to generate .c and .h
#      files. e.g. fwTraceDebug.c and fwTraceDebug.h are output files created
#      using input files fwTraceDebugStrings.h, fwTraceDebugTmpl.hst and
#      fwTraceDebugTmpl.cst
#
#      Output file fwTraceDebug.h is subject to change if there is change
#      in fwTraceDebugStrings.h or fwTraceDebugTmpl.hst. Similarly
#      fwTraceDebug.c will change if there is change in fwTraceDebugTmpl.cst
#      or fwTraceDebugStrings.h.
#
#      If output files are absent this generates it. If output files are newer
#      than input files we do not recreate output files as recreation will
#      change timestamp of output files which result in rebuild of all files.
#      If input files are newer than output files they are recreated.
#      This complete process is executed for Ramdebug, Flash debug and Release
#      folders in platform_name/out directory.
#
#      Example: for platform files this creates following files:
#      a)fwTraceDebug.h
#      b)fwTraceDebug.c
############################################################################

use strict;
use Switch;
# Load the ghsFileChecks.pm module.
# This module contains all generic functions are invoked from this file.
require ghsFileChecks;

my $success = 0;
my $ret = 0;
my $count = 0;
my $outPath;
my $NumOfArg = 7;
my $cmd = "perl";
my $dbgPl= "genDebug.pl";
my $traceName = "";
my $dbgStrHdr;
my $dbgTmpHdr;
my $dbgTmpSrc;
my $trcDbgSrc;
my $trcDbgHdr;

# NOTE: This is the 4th argument while invoking genDebug.pl. This isn't always
# used, but undefined == False, so it's all good if make this 'true'.
my $genDef = "1";

# Receiving total argument number.
my $argc = @ARGV;

############################################################################
#
#
#    Start of main
#
############################################################################
# Parameter validation for received command line arguments.
if ($argc != $NumOfArg)
{
    printf("Invalid %d arguments\n", $argc);
    die;
}

# Parsing of all input variables from command line to
# appropriate variables for further processing.
for ($count = 0; $count < $argc; $count++)
{
    # Segregate key and value for each key from hash.
    my %values =  split(/[= ]/, $ARGV[$count]);

    # Remove newline character from the end of value.
    chomp(%values);

    # Iterate for each key
    foreach my $k (keys %values)
    {
        switch ($k)
        {
            case "traceName"              { $traceName = $values{$k}; }
            case "debugStringHeader"    { $dbgStrHdr = $values{$k}; }
            case "debugTemplHeader"     { $dbgTmpHdr = $values{$k}; }
            case "debugTemplSource"     { $dbgTmpSrc = $values{$k}; }
            case "traceDebugSource"     { $trcDbgSrc = $values{$k}; }
            case "traceDebugHeader"     { $trcDbgHdr = $values{$k}; }
            case "outPath"              { $outPath = $values{$k}; }
            else                        { printf("Invalid argument: %s \n", $k); die; }
        }
    }
}

# Check if outpath is present, if not create it.
ghsFileChecks::dirCheck("$outPath");

# Array of output paths for Ramdebug , release, Debug build.
my @outPathNames = ("$outPath/outRam","$outPath/outRel","$outPath/outDbg");

# Check if directory is present, if not then create it.
foreach (@outPathNames)
{
    ghsFileChecks::dirCheck($_);
}

# Check if dependency files are present or not.
ghsFileChecks::fileCheck($dbgStrHdr);
ghsFileChecks::fileCheck($dbgTmpHdr);
ghsFileChecks::fileCheck($dbgTmpSrc);
ghsFileChecks::fileCheck($dbgPl);

# Following conditions compare the time stamp of input files and output files
# and generates output files if required. Process is repeated for ramdebug,
# release, debug build.
foreach (@outPathNames)
{
    # Compare timestamp of debug string header files and debug template
    # header files with trace debug header files.
    if ((ghsFileChecks::compareFileTimestamp("$dbgStrHdr","$_/$trcDbgHdr"))
    || (ghsFileChecks::compareFileTimestamp("$dbgTmpHdr","$_/$trcDbgHdr")))
    {
        # Generate output header files
        # Example:
        # perl .\ghsTraceDebug.pl traceName=fw \
        # debugStringHeader=../../gen3base/core/inc/fwTraceDebugStrings.h \
        # debugTemplHeader=../../gen3base/core/inc/fwTraceDebugTmpl.hst \
        # debugTemplSource=../../gen3base/core/src/fwTraceDebugTmpl.cst \
        # traceDebugSource=fwTraceDebug.c traceDebugHeader=fwTraceDebug.h \
        # outPath=../../platform/g3eval/out
        $ret = system("$cmd $dbgPl $traceName $dbgStrHdr $dbgTmpHdr $genDef > $_/$trcDbgHdr");
        # Check if command is sent successfully.
        if ($success != $ret)
        {
            print "ERROR: $cmd $dbgPl command failed while creating $_/$trcDbgHdr\n";
            die;
        }
    }

    # Compare timestamp of debug string header files and debug template
    # header files with trace debug header files.
    if ((ghsFileChecks::compareFileTimestamp("$dbgStrHdr","$_/$trcDbgSrc"))
    || (ghsFileChecks::compareFileTimestamp("$dbgTmpSrc","$_/$trcDbgSrc")))
    {

        # Generate output source files
        $ret = system("$cmd $dbgPl $traceName $dbgStrHdr $dbgTmpSrc > $_/$trcDbgSrc");
        # Check if command is sent successfully.
        if ($success != $ret)
        {
            print "ERROR: $cmd $dbgPl command failed while creating $_/$trcDbgSrc\n";
            die;
        }
    }

}
exit(0);
