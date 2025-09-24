#!/bin/perl -w
###########################################################################
#                                                                         #
#  (c) 2012-2014 Broadcom. All Rights Reserved. Broadcom Confidential.    #
#  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   #
#                                                                         #
###########################################################################
#
#           Name:  ghsfileChecks.pm
#          Title:  Perl module file with generic functions
#     Programmer:  Pravin Kumthekar
#  Creation Date:  May 08, 2012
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
#   1.  This file is Perl module file which is used by other Perl files to
#       perform following generic tasks
#   2.  To check if directory is present and if directory is not present
#       create the directory.
#   3.  Comparing of timestamp of two files.
#
############################################################################
# Defining new package for generic functions called ghsFileChecks
package ghsFileChecks;

use strict;
# Time::Piece has a built-in strptime() function which allows flexible date
# conversion in required format.
use Time::Piece;

# Generic variables
my $true = 1;
my $false = 0;
my $dbgFlag = 0;

# Function Declarations
sub to_comparable(@);
sub compareFileTimestamp(@);

#  Function Definitions
#######################################################
#  Function checks if directory is present or not
#  If directory not present then create it, else prints
#  error message
#######################################################

sub dirCheck(@)
{
    my ($dirPath) = @_;

    unless(-e $dirPath or (mkdir $dirPath))
    {die "ERROR: Unable to create $dirPath\n";}

}

#######################################################
#  Function checks if file is present or not
#  If file not present prints error message
#######################################################

sub fileCheck(@)
{
    my ($filePath) = @_;
    unless(-e $filePath)
    {die "ERROR: Unable to find $filePath\n";}
}

#######################################################
#  Convert the timestamp in required format of Year
#  Input to this function is date in
#      HH:MM:SS, DD/MM/YYYY
#        to
#    YYYYMMDDHHMMSS
#  Value in this format is used to compare timestamps
#
#  returns the converted string in Year, Month, day,
#  hours, minutes, seconds format
#
#  Example:
#       11:37:21, 03/05/2012
#        is converted to
#       20120503113721
#
#######################################################

sub toComparable(@)
{

    my ($date) = @_;

    my ($H,$M,$S,$d,$m,$Y) = $date =~ m{^([0-9]{2}):([0-9]{2}):([0-9]{2}), ([0-9]{2})/([0-9]{2})/([0-9]{4})\z}
    or die;
    return "$Y$m$d$H$M$S";

}

#######################################################
#  Compare timestamp of one file with other
#
#  $inputFilePath - Path for input file
#  $outputFilePath - Path for output file
#
#  Returns 1 if output file is not present or
#  input file is newer than output file
#  Returns 0 if input file is older than output file
#
#######################################################

sub compareFileTimestamp(@)
{

    my ($inputFilePath, $outputFilePath) = @_;

    # If output file are absent generate it using Perl command.
    unless(-e $outputFilePath)
    {
        return $true;
    }

    # Calling stat($file)returns an array with the information about file
    # handle passed. The 9th element of array gives last modified time of file.
    # Get timestamp of Input file
    my $dateTimeString = (stat($inputFilePath))[9];
    my $TimeStamp = localtime($dateTimeString);

    if ($dbgFlag)
    {
        print "File $inputFilePath was updated at $TimeStamp\n";
    }

    my $time = Time::Piece->strptime($TimeStamp, '%a %b %d %H:%M:%S %Y');
    my $inputFileTime = $time->strftime('%H:%M:%S, %d/%m/%Y');

    # Calling stat($file)returns an array with the information about file
    # handle passed. The 9th element of array gives last modified time of file.
    # Get timestamp of Output file
    $dateTimeString = (stat($outputFilePath))[9];
    $TimeStamp = localtime($dateTimeString);

    if ($dbgFlag)
    {
        print "File $outputFilePath was updated at $TimeStamp\n";
    }

    $time = Time::Piece->strptime($TimeStamp, '%a %b %d %H:%M:%S %Y');
    my $outputFileTime = $time->strftime('%H:%M:%S, %d/%m/%Y');

    # Compare input and output file timestamps
    if (toComparable($inputFileTime) > toComparable($outputFileTime))
    {
        if ($dbgFlag)
        {
            print "$inputFilePath is newer and $outputFilePath is older \n";
            print " Regenerating the output files \n  ";
        }
        return $true;
    }

    # Input file has not changed
    return $false;
}

# It is conventional to end .pm file to return "true" value.
1;
