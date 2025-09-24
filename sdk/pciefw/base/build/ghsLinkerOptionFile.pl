#!/bin/perl -w

###########################################################################
#                                                                         #
#  (c) 2012-2014 Broadcom. All Rights Reserved. Broadcom Confidential.    #
#  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   #
#                                                                         #
###########################################################################
#
#           Name:  ghsLinkerOptionFile.pl
#          Title:  Creator linker command option file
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
#  05/17/12  PK    Initial version.
#
#
# Description
# ------------
#
#   1.  The ghsLinkerOptionFile.pl file is used for creating linker command
#       option file. We need to pass size of sas3xfw.bin file as argument
#       while linking image laoder.bin. Here we create .txt file which
#       contains linker option as "-CFLASH_BASE_CODE_OFFSET= filesize".We use
#       Perl for creating .txt file contains above argument.
#
#   2.  File type of this file will be displayed as "PerlToLinkerOptionFile" in
#       GHS Multi IDE.
#
#   3.  GHS do not have Perl file as in built in file type.
#       genDebugCustomFile.bod placed in base/build is responsible for defining
#       this file type.
#
#   NOTE: This Perl file acts as wrapper which uses genDebugCustomFile.bod
#      from /base/build directory. This function has dependencies on following
#      file.
#      - \sas2xfw\platform\g3eval\out\outDbg\sas3xfw.bin
#      where g3eval is name of specific platform and Dbg is type of Debug
#      flash build.
#
############################################################################

# Load the ghsFileChecks.pm module. This module contains all generic functions
# are invoked from this file.
require ghsFileChecks;

use strict;
use Switch;

my $ret = 0;
my $count = 0;
my $NumOfArg = 2;
my $inputBinFile = "";
my $outputTextFile = "";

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
            case "inputFile"     { $inputBinFile = $values{$k}; }
            case "outputFile"    { $outputTextFile = $values{$k}; }
            else                 { printf("Invalid argument: %s \n", $k); die; }
        }
    }
}

# Check if dependency files are present or not.
ghsFileChecks::fileCheck($inputBinFile);

# Execute following code when PerlToFwFileSize file type is invoked.
# For storing Binary FW size into a file.
my $fileSize = -s "$inputBinFile";
open FILE, ">$outputTextFile" or die "$outputTextFile $!";
print FILE "-CFLASH_BASE_CODE_OFFSET=$fileSize";
close FILE;

exit(0);
