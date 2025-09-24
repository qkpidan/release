#!/bin/perl -w
###########################################################################
#                                                                         #
#  (c) 2012-2014 Broadcom. All Rights Reserved. Broadcom Confidential.    #
#  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   #
#                                                                         #
###########################################################################
#
#           Name:  ghsFwFile.pl
#          Title:  Creator of sas3xfw.fw image for different platforms.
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
#  08/10/12  PK    Corrected the Title and indentation.
#  05/17/12  PK    Initial version.
#
#
# Description
# ------------
#
#   1.  The ghsFwFile.pl file is used generating sas3xfw.fw file using
#       Perl file romimage.pl. First input file is sas3xfw.bin and second input
#       is loader.bin
#
#   2.  File type of this file will be displayed as "PerlToFwImageFile" in
#       GHS Multi IDE.
#
#   3.  GHS do not have Perl file as in built in file type.
#       genDebugCustomFile.bod placed in base/build is responsible for defining
#       this file type.
#
#   NOTE: This Perl file acts as wrapper which uses genDebugCustomFile.bod
#      from /base/build directory. This function has dependencies on following
#      file.
#      1)\sas2xfw\platform\g3eval\out\outDbg\sas3xfw.bin
#      2)\sas2xfw\platform\g3eval\out\outDbg\loader.bin
#      where g3eval is name of specific platform and Dbg is type of Debug
#      flash build.
#
############################################################################

use strict;
use Switch;
# Load the ghsFileChecks.pm module.
# This module contains all generic functions are invoked from this file.
require ghsFileChecks;

my $success = 0;
my $ret = 0;
my $count = 0;
my $NumOfArg = 3;
my $cmd = "perl";
my $fwPl = "romimage.pl";
my $inputBinFile1 = "";
my $inputBinFile2 = "";
my $outputFwFile = "";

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
            case "inputFile1"    { $inputBinFile1 = $values{$k}; }
            case "inputFile2"    { $inputBinFile2 = $values{$k}; }
            case "outputFile"    { $outputFwFile = $values{$k}; }
            else                 { printf("Invalid argument: %s \n", $k); die; }
        }
    }
}

# Check if dependency files are present or not.
ghsFileChecks::fileCheck($inputBinFile1);
ghsFileChecks::fileCheck($inputBinFile2);
ghsFileChecks::fileCheck($fwPl);

###########################################################################
# Execute following code when PerlToFwImageFile file type is invoked.
# For generating sas3xfw.fw file.
# Also comparing timestamp of input file and output file.
# If output file is newer than input we need to recreate output file.

if ((ghsFileChecks::compareFileTimestamp("$inputBinFile1","$outputFwFile"))
|| (ghsFileChecks::compareFileTimestamp("$inputBinFile2","$outputFwFile")))
{
    # Example:
    # perl .\ghsFwFile.pl
    # inputFile1=../../platform/g3eval/out/outDbg/sas3xfw.bin
    # inputFile2=../../platform/g3eval/out/outDbg/loader.bin
    # outputFile=../../platform/g3eval/out/outDbg/sas3xfw.fw
    $ret = system("$cmd $fwPl -q -o $outputFwFile $inputBinFile1 $inputBinFile2");
    # Check if command is sent successfully.
    if ($success != $ret)
    {
        print "ERROR: $cmd command failed while executing $fwPl \n";
        exit(1);
    }
}

exit(0);
