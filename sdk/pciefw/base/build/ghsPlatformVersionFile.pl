#!/bin/perl -w

###########################################################################
#                                                                         #
#  (c) 2012-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    #
#  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   #
#                                                                         #
###########################################################################
#
#           Name:  ghsPlatformVersionFile.pl
#          Title:  Creator of version files for different platforms.
#     Programmer:  Pravin Kumthekar
#  Creation Date:  May 17, 2012
#
#
#  Version History
#  ---------------
#
#  Date      Who   Description
#  --------  ---   -------------------------------------------------------
#  11/25/19  KF    PEXSW-1525: Correct Product name.
#  08/06/14  SVN   SCGCQ00738752: Copyright header updated.
#  08/08/12  PK    Updated to add arguments oemFamilyId and fwFamilyId
#  05/17/12  PK    Initial version.
#
#
# Description
# ------------
#
#   1.  The ghsPlatformVersionFile.pl file is used for creating version.s file
#       for flash debug and flash release builds.
#
#   2.  File type of this file will be displayed as "PerlToVersionFile" in
#       GHS Multi IDE.
#
#   3.  GHS do not have Perl file as in built in file type.
#       genDebugCustomFile.bod placed in base/build is responsible for defining
#       this file type. This file defines Perl command as well as arguments to
#       this perl command.
#
#   NOTE: This Perl file acts as wrapper which uses genDebugCustomFile.bod from
#      /base/build directory. This function has dependencies on following
#      files.
#      - base/build/genfwver.pl
#      - base/platform/version.txt
#
############################################################################

# Load the ghsFileChecks.pm module. This module contains all generic functions
# are invoked from this file.
require ghsFileChecks;

use strict;
use Switch;

my $success = 0;
my $ret = 0;
my $count = 0;
my $outPath;
# Minimum number of argument are 10
# For release build it will be 11
# When oemFamilyId and fwFamilyID is passed as input
# number of arguments will be 13
my $NumOfArg = 10;
my $cmd = "perl";
my $varPl = "genfwver.pl";
my $verFile;
my $dbVerFile;
my $outVerFile;
my $devNumKey;
my $devNumVal;
my $release = "";
my $platformKey;
my $platformVal;
my $majorVerKey;
my $majorVerVal;
my $oemFamilyId = "";
my $fwFamilyId = "";
my $oemFlag;
my $fwFlag;

# Receiving total argument number.
my $argc = @ARGV;

############################################################################
#
#
#    Start of main
#
############################################################################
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
            case "outputVersionFile"    { $outVerFile = $values{$k}; }
            case "verFileName"          { $verFile = $values{$k}; }
            case "dbverFileName"        { $dbVerFile = $values{$k}; }
            case "devNumberKey"         { $devNumKey = $values{$k}; }
            case "devNumberVal"         { $devNumVal = $values{$k}; }
            case "release"              { $release = $values{$k}; $NumOfArg +=1; }
            case "platformNameKey"      { $platformKey = $values{$k}; }
            # Name of the platform is string such as "Broadcom - B0 Atlas Evaluation" which
            # contains spaces and special characters. values1 is used to get this as input.
            case "platformNameVal"      { my @values1 =  split('=', $ARGV[$count]); $platformVal = $values1[1]; }
            case "majorVersionKey"      { $majorVerKey = $values{$k}; }
            case "majorVersionVal"      { $majorVerVal = $values{$k}; }
            case "outPath"              { $outPath = $values{$k}; }
            case "oemFamilyId"          { $oemFamilyId = $values{$k}; $NumOfArg +=1; }
            case "fwFamilyId"           { $fwFamilyId = $values{$k}; $NumOfArg +=1; }

        }
    }
}

# Parameter validation for received command line arguments.
if ($argc != $NumOfArg)
{
    printf("Invalid %d arguments\n", $argc);
    exit(1);
}

# Check if dependency files are present or not.
ghsFileChecks::fileCheck($verFile);
ghsFileChecks::fileCheck($varPl);

# Check if outpath is present, if not create it.
ghsFileChecks::dirCheck("$outPath");
if ($release eq "/r")
{
    ghsFileChecks::dirCheck("$outPath/outRel");
}
else
{
    ghsFileChecks::dirCheck("$outPath/outDbg");
}

# If oemFamilyId is passed as input set the oemFlag.
if ($oemFamilyId ne "")
{
    $oemFlag = "/o";
}

# If fwFamilyId is passed as input set the fwFlag.
if ($fwFamilyId ne "")
{
    $fwFlag = "/f";
}

# Following conditions compare the timestamp of input files and output files
# and generates output files if required. If output file is newer than input
# we need to recreate output file.
if (ghsFileChecks::compareFileTimestamp("$verFile","$outVerFile"))
{
    # For creating version.s for flash debug and flash release build.
    # Example:
    #perl .\ghsPlatformVersionFile.pl verFileName=../platform/version.txt \
    # dbverFileName=dbversion.txt \
    # outputVersionFile=../../platform/g3eval/out/outRel/version.s \
    # devNumberKey=/d devNumberVal=0 platformNameKey=/n \
    # "platformNameVal=Broadcom - B0 Atlas Evaluation" majorVersionKey=/m \
    # majorVersionVal=0 outPath=../../platform/g3eval/out release=/r \
    # oemFamilyId=12 fwFamilyId=13
    $ret = system("$cmd $varPl $verFile $dbVerFile $outVerFile $devNumKey $devNumVal $release $oemFlag $oemFamilyId $fwFlag $fwFamilyId $platformKey \"$platformVal\" $majorVerKey $majorVerVal");

    # Check if command is sent successfully.
    if ($success != $ret)
    {
        print "ERROR: $cmd $varPl command failed while creating $outVerFile\n";
        exit(1);
    }
}
exit(0);
