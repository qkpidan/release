#!/bin/perl
###########################################################################
#                                                                         #
#  (c) 2005-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    #
#  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   #
#                                                                         #
###########################################################################
#
#           Name:  romimage.pl
#          Title:  Generate ROM images and checksum
#     Programmer:  Kevin Mocklin
#
# SEE ALSO:
#
# *** NOTE ****
#   This code is very simplistic in its operation.  It doesn't handle
#   many error situations, or not very gracefully.  It makes many
#   assumptions about the binary files.
#
#   The assumption are:
#
#   1)  The binary files always have a size divisible by 4.
#
#   2)  The first binary input file (when using -f) must contain the FW header.
#
#
#   Version History
#   ---------------
#
#   Date      Who   Description
#   --------  ---   -------------------------------------------------------
#   03/29/24  KB    DCSG01652496: Add checksum for flash table
#   03/15/24  SS    DCSG01677391: CSET of DCSG01677072: Do not use pwd as temp
#                   directory for secureSignBin
#   06/29/22  ASV   DCSG01251438: Initialized FwFamily & OemFamily to zero when
#                   when version.txt file not present.
#   06/14/22  KB    DCSG01221190: Add function to get the default Fwfamily and
#                   OEM family
#   01/07/22  PS    DCSG01111173 : Remove calculate CRC option
#   10/21/21  PS    DCSG00548440 : Added support to calculate CRC
#   07/20/21  CA    DCSG00999809 : Added support for Atals2 A0 chip.
#   05/28/21  VP    DCSG00966203: Update due to PMG_SW_MODE_BASE_WITH_FW ->
#                   PMG_SW_MODE_BASE rename
#   04/14/21  CA    DCSG00904892 : Add sbr signing and fw sbr index table to existing SBR
#   03/23/21  KB    DCSG00930006: Atlas2- add new operating mode(BSW + FW)
#   03/10/21  CA    DCSG00925246: Add new header signatures required for Atlas2 A0 and B0
#   12/07/20  VP    DCSG00500874: Pad SBR to force BL alignment of 64-byte
#   11/12/20  VP    DCSG00324014: Updated for Atlas2 SBR changes
#   05/13/20  VP    DCSG00216922: Do SBR chksum validation regardless of -d value
#   02/28/20  VP    PEXSW-1617: Fix 2's complement calculation in checksum
#   11/08/19  PS    PEXSW-1499: Add -x option to attach EROM image
#   10/30/19  PS    PEXSW-1438: Package Expansion ROM into FW image
#   08/26/19  SAN   PEXSW-1050: Handle switch mode now only 2 bits in XML
#   07/28/19  KF    PEXSW-1340: Correct Key Update file signing
#   03/14/19  KF    PEXSW-1012: Allow signing each Update Key with All Keys
#   03/04/19  KF    PEXSW-950: disAllow SBR setting Secure Boot
#   02/24/19  KF    PEXSW-868: Add signing code to append KeyUpdate Block
#   01/24/19  KF    PEXSW-857: Add signing by HSM, decrease warning messages
#   01/14/19  SAN   PEXSW-826: Fix the MFG page offset for switch mode
#   01/10/19  KF    PEXSW-823: Suppress 'WARNING: Mode settings...', enable w/ -n
#   12/18/18  KF    PEXSW-802: Correct -g option for Firmware signing
#   12/11/18  KF    PEXSW-542: Added -g option to sign image
#   03/05/18  VP    SCGCQ01319529: Fixed the checksum offset calculation
#                   in SBR update.
#   09/13/17  BP    SCGCQ01449235: Changed image ID values
#   08/21/17  BP    SCGCQ01415057: Added -n option
#   08/01/17  BP    SCGCQ01374712: Added option for substituting one image
#                   for another in an image chain. Added more validation.
#   07/18/17  BH    SCGCQ01374695: added option to create a SBR image type,
#                   modified buildBootLoaderImage and updateSBRforBootLoader
#                   now that SBR moved from the boot loader to its own image.
#                   Also change location of temp status image file.
#   04/10/17  BH    SCGCQ01255706: Updated to match Atlas CCR EDS (again)
#   02/01/17  BH    SCGCQ01255690: Updated for changes in FW_HEADER
#                   and CHAINED_HEADER, and added new -w option to create
#                   a status image
#   12/05/16  BH    SCGCQ01230147: Updated IC Arch Class for Atlas
#   09/19/16  BH    SCGCQ01185362: Updated to match Atlas CCR EDS
#   01/16/16  KAM   SCGCQ01024257: Heavily modified this script to support the
#                   new firmware payload model for Dragon
#   02/01/15  KAM   Initial version for Dragon seeded from the expander
#                   romImage.pl script
#
# Description
# ------------
#   Perl script for generating ROM images and checksums
#
############################################################################

use strict;
use Cwd 'abs_path';

# Byte count for data type
use constant
{
    DWORD   => 4,
    WORD    => 2,
    BYTE    => 1
};

# Filetype constants
use constant
{
    FILE_NONE          => 0,
    FILE_WITH_HEADER   => 1,
    FILE_MFG_NO_HEADER => 2,
    FILE_EROM_NO_HEADER => 3
};

use constant
{
    FALSE => 0,
    TRUE  => 1
};

use constant CHECKSUM_WRAP => 4294967296; # Value at which checksum wraps to zero (0x1_0000_0000)

# Main Firmware header related constants
use constant HEADER_OFFSET_TO_IMG_ID   => 0x04;
use constant HEADER_OFFSET_TO_CHECKSUM => 0x18;
use constant HEADER_OFFSET_TO_IMG_SIZE => 0x30;
use constant HEADER_OFFSET_TO_NEXT_IMG => 0x38;
use constant HEADER_SIZE               => 0x3C;
use constant SIG_DESC_SIZE             => 0x8; #sizeof c struct ENCRYPTED_HASH_ENTRY
use constant HEADER_IMAGE_ID_MFG       => 0xFFFF01FF;
use constant HEADER_IMAGE_ID_SIG       => 0xFFFF03FF;
use constant HEADER_IMAGE_ID_SBR       => 0xFFFF05FF;
use constant HEADER_IMAGE_ID_KEYUPDATE => 0xFFFF06FF;
use constant HEADER_IMAGE_ID_EROM      => 0xFFFF07FF;

# Mode identifier related constants
use constant MODE_OFFSET_SBR           => 0x90;
use constant MODE_OFFSET_MFG_PAGE      => 0x00;
use constant MFG_SWITCH_PAGE_ID        => 0xE00E;
use constant
{
    MODE_BASE_RECOVERY_SW => 0,  # The first four values come from the XML
    MODE_SMART_SW         => 1,
    MODE_BASE_SW          => 2,
    MODE_DEFAULT          => 3,
    MODE_NOT_APPLICABLE   => 13, # These values are arbitrary
    MODE_INVALID          => 14  # All modes except 1, 2 and 3 including pure base mode (mode = 0) are invalid for FW
};


# Chained header image related variables
my $CustomFwFamilyDword;
my $CustomOemFamilyDword;
my $CustomHeaderIdDword      = 0xFFFFFFFF;
my $CustomImageIdDword       = 0xFFFFFFFF;
my $CustomImageSpecificDword = 0xFFFFFFFF;

#
# getFamilyDword - Returns the FwFamily and Oemfamily passed from makefile. If the FwFamily or
#                  Oemfamily parameter is not passed from the makefile, it returns the default
#                  Fwfamily or oOemfamily read from version.txt file
#
# output: @fwFamilyDword    -  #FwFamily passed from makefile or read from version.txt
# output: @OemFamilyDword    - #OemFamily passed from makefile or read from version.txt
#
sub getFamilyDword
{
    my $file_path = "version.txt";
    # If FwFamily/OemFamily is not passed from makefile, CustomFwFamilyDword/CustomOemFamilyDword
    # won't be defined. So, we read the default value from version.txt file. If FwFamily//OemFamily
    # is passed from makefile, global variable CustomFwFamilyDword/CustomOemFamilyDword would already
    # have that value,so we just return that value. If it is not passed as an argument or if version.txt
    # not present then initializing the output variable values to zero.
    if( !defined($CustomFwFamilyDword) || !defined($CustomOemFamilyDword) )
    {
        if( open(FILE, $file_path) )
        {
            foreach my $line (<FILE>)
            {
                if ( !defined($CustomFwFamilyDword) && ($line =~ /(^FwFamily.*?)(0x\d+)/) )
                {
                    $CustomFwFamilyDword = hex($2);
                }
                elsif ( !defined($CustomOemFamilyDword) && ($line =~ /(^OemFamily.*?)(0x\d+)/) )
                {
                    $CustomOemFamilyDword = hex($2);
                }
            }
            close(FILE) || die sprintf ("FATAL: Could not close '%s' (%s)", $file_path, $!)
        }
        else
        {
            print "Using the default values (0) for FwFamily and OemFamily.\n";
            $CustomFwFamilyDword = 0;
            $CustomOemFamilyDword = 0;
        }
    }
    return ( $CustomFwFamilyDword, $CustomOemFamilyDword );
}

#
# set up program name for error output
#

my $appStr = "romimage.pl";
my $openSSL = "openssl";
my $hsmSign = "secureSignBin.exe";
my $hsmDir = "securesign";
my $tmpDir = "securesigntmp";   # do not use pwd as tmpDir as secureSignBin would clean it up
my $multiSignFlag = 0;          # use every Key to sign a single Update Key
my $chainHeaderSize = 60;       # chain header size in bytes.

my @Help = (
  "",
  "Usage:",
  "romimage.pl [-d] -o outputFileName <file w/ FW header>, <filenm>[(offset), ..",
  "  - OR -    [-d] -c <filename to check>",
  "  - OR -    [-d] -C Chip RevA0, 1 - A0, 0 - B0",
  "  - OR -    [-d] -e <filename to align size to 64byte boundary>",
  "  - OR -    [-d] -z -f <filenameWithHeader> -m <mfgFileName> -o <outputFileName>",
  "  - OR -    [-d] -z -f <filenameWithHeader> -f <filenameWithHeader> -o <outputFileName>",
  "  - OR -    [-d] -a <inputFileName> -o <outputFileName> [header arguments]",
  "  - OR -    [-d] -w <tmpFileName> -o <outputFileName> [header arguments]",
  "  - OR -    [-d] -i <tmpFileName> -o <outputFileName> [header arguments]",
  "  - OR -    [-d] -I <tmpFileName> <numberOfKeys> <privateKeyFile.pem>[, ..]",
  "  - OR -    [-d] -g <inputFileName> -k <numberOfKeys> <privateKeyFile.pem>[, ..] -o <outputFileName> [header arguments]",
  "  - OR -    [-d] -G <inputFileName> -k <numberOfKeys> <privateKeyFile.pem>[, ..] -o <outputFileName> [header arguments]",
  "  - OR -    [-d] -b -o <outputFileName> <flashTableFileName> <sbrFileName> <bootLoaderFileName>",
  "  - OR -    [-d] -p -f <chainedFile> -m <mfgFileName> -o <outputFileName>",
  "  - OR -    [-d] -p -f <chainedFile> -f <filenameWithHeader> -o <outputFileName>",
  "  - OR -    [-d] -z -f <filenameWithHeader> -x <EROMFileName> -o <outputFileName>",
  "",
  "The list of input files when specified using the first usage line above",
  "will cause the program to simply concatenate the files. When using the",
  "<filename>(<offset>) form, the supplied file will be concatenated starting at",
  "the supplied byte offset, otherwise the next file is concatenated immediately",
  "following the prior file and without the addition of any headers.  When supplied",
  "the offset value must be >= the natural offset of all files concatenated prior",
  "and the output file will be padded by the number of zero bytes needed to reach",
  "the supplied offset value (offset byte 0 is the first byte of the resulting",
  "output file).  Little to no error checking is performed to ensure that the",
  "supplied offset is >= the current output file offset.",
  "",
  "-d[1|2] Turn on debug verbose option.  -d or -d1 for normal and -d2 for max verbosity",
  "-c  Check the checksum of the supplied file",
  "-C  Is the command coming for Rev A0 or B0",
  "-o  Specify the output filename, required to generate an output file",
  "    The output file will be overwritten and thus cannot also be an input file",
  "-z  Chaining option, -f , -m and -x are sub-options",
  "    -f  Indicates a file with header. For example: Firmware/OEM file with header",
  "    -m  Indicates a MFG file without header. Chained MFG Header will be added",
  "    -x  Indicates a EROM file without header. Chained EROM Header will be added",
  "-a  Option to add a chained image header to a file, -r, -s, -t, -u, and -v are sub-options",
  "    -r  Set Firmware Family Dword",
  "    -s  Set Oem Family Dword",
  "    -t  Set Header Id Dword",
  "    -u  Set Image Id Dword",
  "    -v  Set Image Specific Data Dword",
  "-w  Does the same thing as -a, but some unique steps for a FWSTATUS image type",
  "    including creating the provided <tmpFileName>",
  "-i  Used for A0, dto Update the bootaddr and address mode",
  "    including modifying the provided <tmpFileName>",
  "-I  Used for B0, to Update the bootaddr and address mode requires the key files to know signanture image size",
  "    B0 needs sbr to be signed, the chained header needs to be added after the signing.",
  "    The bootaddr in SBR needs to point to booloader address after the final sign block, so needs the keys info",
  "    This will modify the provided <tmpFileName>",
  "-g  Generate a signed firmware image. The options are the same as for the -a option,",
  "    except the private key filename(s) follows the input filename.",
  "-G  Used for B0, to enerate a signed firmware image without adding fw header. ",
  "    except the private key filename(s) follows the input filename.",
  "-b  Create a combined flashtable/bootloader image. The files should be provided",
  "    in the order <flashTableFileName> <bootLoaderFileName>",
  "    The output file will not have a chained image header.  One can be added by",
  "    calling this script afterwards with the -a argument",
  "-p  Proxy one image in a chain for another, replacing an image in a chained image",
  "    file with the matching image type from the second file",
  "-n  No conflicting mode settings warning (suppresses mid-build warning)",
  "-e  Align the file to 64 byte boundary with FFFFFFFF's as padding to the supplied file, used for SBR",
  "",
  "Example:",
  "",
  "romimage.pl -o outFile.bin flashFile.bin ramFile.bin",
  "romimage.pl -c inFile.bin",
    "",
  "Steps to sign a  B0 SBR",
  "1. Update the bootaddr and relative addr mode in sbr.bin",
  "    perl ../../base/build/romimage.pl -d2  -C 0 -I sbr.bin  1 DCSG00774806.pem",
  "2. Sign SBR ",
  "    perl ../../base/build/romimage.pl -d2  -G sbr.bin  -k 1  DCSG00774806.pem -o sbr_sign.bin",
  "3. Pad  SBR ",
  "    perl ../../base/build/romimage.pl -d2 -e sbr_sign.bin",
  "4. Add header ",
  "    perl ../../base/build/romimage.pl -d2 -a sbr_sign.bin  -o sbrhdr.bin -t 0xFF000001 -u 0xFFFF05FF -v 0x152A354A",
  "",
  "The chain option (-z) can only chain two files at a time.  Chaining of files",
  "differs from simply concatenating them by the use of chained file headers",
  "which links each image header to the next image header in addition to combining",
  "the files into a single chained image file.",
  " In order to chain more than two files, the script should be run multiple",
  " times. For example, to chain two files A, B and C, first chain A and B,",
  " then chain C with chained output file of A + B and so on.",
  " The images could be of types (-f, -m and -x), in any order.",
  "", "" );


# Debug levels
use constant
{
   DBGLVL1    => 1,
   DBGLVL2    => 2
};

# Globals for command line options
my $firstFileName;
my $secondFileName;
my @inputFilenames;
my $outFileName    = "";        # -o
my $badArgs        = 0;
my $checkOnly      = 0;         # -c
my $align64        = 0;         # -e
my $firstFileType  = FILE_NONE; # -f or -m
my $secondFileType = FILE_NONE; # -f or -m
my $debugFlag      = 0;         # -d
my $concatFlag     = 0;         # -z
my $addHeaderFlag  = 0;         # -a, -w, -i or -g
my $sbrNoFwHdr= 0;              # -G
my $addStatusImage = 0;         # -w
my $addSbrImage    = 0;         # -i, -I
my $isRevA0        = 0;         # -C  1=A0 0=B0
my $buildBootLdrImageFlag = 0;  # -b
my $proxyImageFlag = 0;         # -p
my $noModeWarning  = 0;         # -n
my $signImage      = 0;         # -g
my $numKeys        = 0;         # -k -i
my @privateKeyFile = ();        # -k, -i
my $debugKeyFlag   = 0;         # for -g, -k debug
my $debugKeyHsmFlag       = 0;
my $debugKeyAppendFlag    = 0;
my $debugKeyMatchFlag     = 0;
my $lastImageSize  = 0;
my $addKeyUpdate   = 0;         # -K
my $debugKeyUpdateFlag    = 0;
my $addXROM               = 0;  # -x
my $sbrPadBytes    = 0;         # for tracking padding bytes added to sbr
# End of globals for command line options

{
    # start the program (emulate "c")
    main(@ARGV);

    #Normal exit
    exit 0;
}


sub main (\@)
{
    my $argc = $#_;
    my @argv = @_;
    my @table;

    # Print help if no arguments supplied
    if ($argc == -1)
    {
       printHelp();
       exit 1;
    }
    # Parse command line options and set globals
    elsif( parseCommandLineOptions(@_) != 0 )
    {
        # An error was already displayed for the bad arguments
        exit 1;
    }
    else
    {
        processOptions();
    }
}


# parseCommandLineOptions
#
# Input Parameters:
#   @_, the list of parms passed on the command line
#
# Parse the command line options and set the appropriate globals based
# on the parameters and options.
#
sub parseCommandLineOptions
{
    my $i;
    my $firstL;
    my $secondL;
    my $thirdL;

    my $argc = $#_;
    my @argv = @_;

    #
    # update defaults using command line arguments
    #
    if ($argc > 0)
    {
        #
        #   NOTE: skip first (app name) argument
        #
        for ($i = 0; $i <= $argc; $i++)
        {
            # get first letter of next argument
            $argv[$i] =~ /^(.)(.)(.*)/ ;
            $firstL  = $1;  # 1st letter, typically a dash       "-d2" -> '-'
            $secondL = $2;  # 2nd letter, typically the option   "-d2" -> 'd'
            $thirdL  = $3;  # 3rd letter, modifies option        "-d2" -> '2'

#            printf ("%s:DEBUG - option:%s=%s/%s/%s\n",$appStr,$argv[$i],$firstL,$secondL,$thirdL);

            SWITCH1:    # Block label, used with last keyword
            {
                if ($firstL eq '-')
                {
                    # found an option, parse second letter
                    SWITCH2:    # Block label, used with last keyword
                    {
                        if ($secondL eq 'o')
                        {
                            if ( ($i + 1) <= $argc )
                            {
                                $i++;
                                $outFileName = $argv[$i];
                                # eliminate any leading ./ or .\ for later filename comparison
                                $outFileName =~ s/^\.\///;
                                $outFileName =~ s/^\.\\//;
                            }
                            else
                            {
                                printf(STDERR "%s: Too Few Args\n",$appStr);
                                $badArgs = 1;
                                last SWITCH2;
                            }
                            # change output FILE
                            last SWITCH2;
                        }
                        elsif ($secondL eq 'b')
                        {
                            $buildBootLdrImageFlag = 1;
                            last SWITCH2;
                        }
                        elsif ($secondL eq 'c')
                        {
                            $checkOnly = 1;
                            last SWITCH2;
                        }
                        elsif ($secondL eq 'e')
                        {
                            $align64 = 1;
                            last SWITCH2;
                        }
                        elsif ($secondL eq 'd') #debug messages
                        {
                           if ($thirdL eq '' || $thirdL eq '1')
                           {
                              $debugFlag = DBGLVL1;
                           }
                           elsif ($thirdL eq '2')
                           {
                               $debugFlag = DBGLVL2;
                           }
                           else
                           {
                              printf(STDERR "%s: Invalid -d argument (%s)\n",$appStr, $thirdL);
                              $badArgs = 1;
                           }
                            last SWITCH2;
                        }
                        elsif ($secondL eq 'z')
                        {
                            # enable for Key Append debug $debugFlag = DBGLVL2;
                            # $debugKeyAppendFlag = DBGLVL2;
                            printf(" Chain Images\n") if $debugFlag >= DBGLVL2;
                            $concatFlag = 1;
                            last SWITCH2;
                        }
                        elsif ($secondL eq 'f') # File with header e.g. Firmware file
                        {
                            if ( ($i + 1) <= $argc )
                            {
                                $i++;

                                if ($firstFileType == FILE_NONE)
                                {
                                    $firstFileType = FILE_WITH_HEADER;
                                    $firstFileName = $argv[$i];
                                    # eliminate any leading ./ or .\ for later filename comparison
                                    $firstFileName =~ s/^\.\///;
                                    $firstFileName =~ s/^\.\\//;
                                }
                                else
                                {
                                    $secondFileType = FILE_WITH_HEADER;
                                    $secondFileName = $argv[$i];
                                    # eliminate any leading ./ or .\ for later filename comparison
                                    $secondFileType =~ s/^\.\///;
                                    $secondFileType =~ s/^\.\\//;
                                }
                            }
                            else
                            {
                                printf(STDERR "%s: Too Few Args\n",$appStr);
                                $badArgs = 1;
                                last SWITCH2;
                            }
                            last SWITCH2;
                        }
                        elsif ($secondL eq 'm') # MFG binary file without header
                        {
                            if ( ($i + 1) <= $argc )
                            {
                                $i++;

                                if ($firstFileType == FILE_NONE)
                                {
                                    $firstFileType = FILE_MFG_NO_HEADER;
                                    $firstFileName = $argv[$i];
                                }
                                else
                                {
                                    $secondFileType = FILE_MFG_NO_HEADER;
                                    $secondFileName = $argv[$i];
                                }
                            }
                            else
                            {
                                printf(STDERR "%s: Too Few Args\n",$appStr);
                                $badArgs = 1;
                                last SWITCH2;
                            }
                            last SWITCH2;
                        }
                        elsif ($secondL eq 'x') # EROM binary file without header
                        {
                            if ( ($i + 1) <= $argc )
                            {
                                $i++;

                                if ($firstFileType == FILE_NONE)
                                {
                                    $firstFileType = FILE_EROM_NO_HEADER;
                                    $firstFileName = $argv[$i];
                                }
                                else
                                {
                                    $secondFileType = FILE_EROM_NO_HEADER;
                                    $secondFileName = $argv[$i];
                                }
                            }
                            else
                            {
                                printf(STDERR "%s: Too Few Args\n",$appStr);
                                $badArgs = 1;
                                last SWITCH2;
                            }
                            last SWITCH2;
                        }
                        elsif ($secondL eq 'a' ) # Generic binary file without header.
                        {
                            if ( ($i + 1) <= $argc )
                            {
                                $i++;

                                printf(" Add header to an image\n") if $debugFlag >= DBGLVL2;
                                $addHeaderFlag = 1;
                                $firstFileName = $argv[$i];
                            }
                            else
                            {
                                printf(STDERR "%s: Too Few Args\n",$appStr);
                                $badArgs = 1;
                                last SWITCH2;
                            }
                            last SWITCH2;
                        }
                        elsif ( $secondL eq 'w' )
                        {
                            printf(" Create Status image with header\n") if $debugFlag >= DBGLVL2;
                            $addHeaderFlag = 1;
                            $addStatusImage = 1;

                            $i++;
                            $firstFileName = $argv[$i];
                            last SWITCH2;
                        }
                        elsif ( $secondL eq 'g' || $secondL eq 'G'  )	# get inputFile to Sign
                        {
                            $addHeaderFlag = 1;
                            if( $secondL eq 'G')  #used only for signing SBR image, which will NOT have a header
                            {
                                $sbrNoFwHdr = 1;
                            }
                            $i++;
                            $firstFileName = $argv[$i];
                            $firstFileName =~ s/^\.\///;
                            $firstFileName =~ s/^\.\\//;
                            printf(" Sign the Image '%s'\n", $firstFileName) if $debugKeyFlag >= DBGLVL1;
                            last SWITCH2;
                        }
                        elsif ( $secondL eq 'k' )	# get privateKey files to use for signing
                        {
                            # $debugKeyFlag = DBGLVL1;	# For Key signing debug
                            # $debugKeyAppendFlag = DBGLVL2;	# For Key Append debug
                            # $debugKeyMatchFlag = DBGLVL2;	# display Key data to match w/Loader output
                            # $debugKeyHsmFlag = DBGLVL2;	# debug HSM server Key data

                            if ( ($i + 1) <= $argc )
                            {
                                $signImage = 1;
                                $i++;
                                $numKeys       = $argv[$i];
                                printf("Number of Keys: %d\n", $numKeys) if $debugKeyFlag >= DBGLVL1;

                                for (my $k = 0; $k < $numKeys; $k++)
                                {
                                    $i++;
                                    $privateKeyFile[$k]     = $argv[$i];
                                    $privateKeyFile[$k]     =~ s/^\.\///;
                                    $privateKeyFile[$k]     =~ s/^\.\\//;
                                    printf("\tkeyFile '%s'\n", $privateKeyFile[$k]) if $debugKeyFlag >= DBGLVL1;
                                }
                            }
                            else
                            {
                                printf(STDERR "%s: Too Few Args for 'k' (%d > %d)\n",$appStr, ($i + 1), $argc);
                                $badArgs = 1;
                                last SWITCH2;
                            }
                            last SWITCH2;
                        }
                        elsif ( $secondL eq 'K' )
                        {
                            # $debugKeyUpdateFlag = DBGLVL1;	# For Key Update debug
                            # $debugKeyHsmFlag = DBGLVL2;	# debug HSM server Key data

                            if (0 != $numKeys)
                            {
                                # we have already received the Key Files
                                # Add the Key Update Block
                                $addKeyUpdate = 1;
                            }
                            else
                            {
                                printf(STDERR "%s: '-K' needs to be preceeded by '-k <args>')\n",$appStr);
                                $badArgs = 1;
                            }
                            last SWITCH2;
                        }
                        elsif ( $secondL eq 'i' )
                        {
                            printf(" Create SBR image with header\n") if $debugFlag >= DBGLVL2;
                            $addHeaderFlag = 1;
                            $addSbrImage = 1;

                            $i++;
                            $firstFileName = $argv[$i];
                            last SWITCH2;
                        }
                        elsif ( $secondL eq 'I' ) #B0 needs sbr to be signed, the chained header needs to be added after the signing.
                        {                         #The bootaddr in SBR needs to point to booloader address after the final sign block, so needs the keys info
                            printf(" Create SBR image without header\n") if $debugFlag >= DBGLVL2;

                            if ( ($i + 1) <= $argc )
                            {
                                $addSbrImage = 1;
                                $i++;
                                $firstFileName = $argv[$i];
                                $i++;
                                $numKeys = $argv[$i];
                                if( ($argc - $i) == $numKeys )
                                {
                                    for (my $k = 0; $k < $numKeys; $k++) #get all the keyfiles in $privateKeyFile[]
                                    {
                                        $i++;
                                        $privateKeyFile[$k]     = $argv[$i];
                                        $privateKeyFile[$k]     =~ s/^\.\///;
                                        $privateKeyFile[$k]     =~ s/^\.\\//;
                                        printf("\tkeyFile '%s'\n", $privateKeyFile[$k]) if $debugKeyFlag >= DBGLVL1;
                                    }
                                }
                                else
                                {
                                    printf(STDERR "%s: Number of key files and actual number of filenames passed not equal\n",$appStr);
                                    $badArgs = 1;
                                    last SWITCH2;
                                }
                            }
                            else
                            {
                                printf(STDERR "%s: Too Few Args for 'I' (%d > %d)\n",$appStr, ($i + 1), $argc);
                                $badArgs = 1;
                                last SWITCH2;
                            }
                            last SWITCH2;
                        }
                        elsif ( $secondL eq 'p' )
                        {
                            print " Proxy (replace) image in a chain\n" if $debugFlag >= DBGLVL2;
                            $proxyImageFlag = 1;

                            last SWITCH2;
                        }
                        elsif ( $secondL eq 'n' )
                        {
                            print " Suppress conflicting mode settings warning\n" if $debugFlag >= DBGLVL2;
                            $noModeWarning = 1;

                            last SWITCH2;
                        }
                        elsif ($secondL eq 'r') # Get Fw family
                        {
                            if ( ($i + 1) <= $argc )
                            {
                                $i++;

                                $CustomFwFamilyDword = hex($argv[$i]);
                            }
                            else
                            {
                                printf(STDERR "%s: Too Few Args\n",$appStr);
                                $badArgs = 1;
                                last SWITCH2;
                            }
                            last SWITCH2;
                        }
                        elsif ($secondL eq 's') # Get Oem family
                        {
                            if ( ($i + 1) <= $argc )
                            {
                                $i++;

                                $CustomOemFamilyDword = hex($argv[$i]);
                            }
                            else
                            {
                                printf(STDERR "%s: Too Few Args\n",$appStr);
                                $badArgs = 1;
                                last SWITCH2;
                            }
                            last SWITCH2;
                        }
                        elsif ($secondL eq 't') # Get header ID DWORD
                        {
                            if ( ($i + 1) <= $argc )
                            {
                                $i++;

                                $CustomHeaderIdDword = hex($argv[$i]);
                            }
                            else
                            {
                                printf(STDERR "%s: Too Few Args\n",$appStr);
                                $badArgs = 1;
                                last SWITCH2;
                            }
                            last SWITCH2;
                        }
                        elsif ($secondL eq 'C') # Get chip revision
                        {
                            if ( ($i + 1) <= $argc )
                            {
                                $i++;

                                $isRevA0 = hex($argv[$i]);
                            }
                            else
                            {
                                printf(STDERR "%s: Too Few Args\n",$appStr);
                                $badArgs = 1;
                                last SWITCH2;
                            }
                            last SWITCH2;
                        }
                        elsif ($secondL eq 'u') # Get image ID DWORD
                        {
                            if ( ($i + 1) <= $argc )
                            {
                                $i++;

                                $CustomImageIdDword = hex($argv[$i]);
                            }
                            else
                            {
                                printf(STDERR "%s: Too Few Args\n",$appStr);
                                $badArgs = 1;
                                last SWITCH2;
                            }
                            last SWITCH2;
                        }
                        elsif ($secondL eq 'v') # Get image specific DWORD
                        {
                            if ( ($i + 1) <= $argc )
                            {
                                $i++;

                                $CustomImageSpecificDword = hex($argv[$i]);
                            }
                            else
                            {
                                printf(STDERR "%s: Too Few Args\n",$appStr);
                                $badArgs = 1;
                                last SWITCH2;
                            }
                            last SWITCH2;
                        }
                        else
                        {
                            printf(STDERR "%s: Unsupported option \"%s\"\n",
                                $appStr,$argv[$i]);
                            $badArgs = 1;
                            last SWITCH2;
                        }
                    } # end of SWITCH2
                    last SWITCH1;
                }
                else
                {
                    # This is a filename
                    push @inputFilenames, $argv[$i];
                }
                if ($badArgs)
                {
                    last SWITCH1;
                }
            } # end of SWITCH1
        }
    }

    # Output detailed debug when the debugFlag is set.
    if ($debugFlag >= DBGLVL2)
    {
        print "\nVerbose Debug is ON\n";

        print "Process ID $$\n";
        print "Checking the input file's checksum\n" if $checkOnly;
        print "Aligning the input file to 64 byte boundary\n" if $align64;
        foreach(@inputFilenames)
        {
            print "Input Filename: $_\n";
        }
        print "Output FileName: ",$outFileName,"\n";

        # Check if multiple files are being concatenated
        if ($concatFlag != 0)
        {
            print "\n\n First File Type: ";
            if($firstFileType == FILE_WITH_HEADER)
            {
                print "Binary File with header.\n";
            }
            elsif($firstFileType == FILE_MFG_NO_HEADER)
            {
                print "Manufacturing Binary File.\n";
            }
            elsif($firstFileType == FILE_EROM_NO_HEADER)
            {
                print "EROM Binary File.\n";
            }

            print " File name: ",$firstFileName;

            print "\n\n Second File Type: ";
            if ($secondFileType == FILE_WITH_HEADER)
            {
                print "Binary File with header.\n";
            }
            elsif ($secondFileType == FILE_MFG_NO_HEADER)
            {
                print "Manufacturing Binary File.\n";
            }
            elsif ($secondFileType == FILE_EROM_NO_HEADER)
            {
                print "EROM Binary File.\n";
            }
            print " File name : ",$secondFileName;
        }
        print "\n";
    }

    my $badArgCombo = TRUE;  # Default badArgCombo to TRUE until the checks are passed
    # Check parameters to insure that the combinations are valid
    if( $outFileName eq "" && ($checkOnly == 0 && $align64 == 0  && $addSbrImage == 0) )
    {
        print "ERROR: No output filename specified\n";
    }
    elsif( $checkOnly != 0 )
    {
        if( $concatFlag != 0 || $buildBootLdrImageFlag != 0 )
        {
            printf("ERROR: CheckOnly option -c cannot be used along with chaining options -z or\n");
            printf("with the bootloader image option -b\n");
        }
        elsif( $#inputFilenames > 0 )   # Only 1 file may be specified with check option, first file is index 0.
        {
            print( "ERROR: Multiple files may not be specified when using the check option\n");
        }
        else
        {
            $badArgCombo = FALSE;
        }
    }
    elsif( $align64 != 0 )
    {
        if( $concatFlag != 0 || $buildBootLdrImageFlag != 0 )
        {
            printf("ERROR: align option -e cannot be used along with chaining options -z or\n");
            printf("with the bootloader image option -b\n");
        }
        elsif( $#inputFilenames > 0 )   # Only 1 file may be specified with align option, first file is index 0.
        {
            print( "ERROR: Multiple files may not be specified when using the align option\n");
        }
        else
        {
            $badArgCombo = FALSE;
        }
    }
    elsif( $addSbrImage != 0 )
    {
        if( $concatFlag != 0 || $buildBootLdrImageFlag != 0 )
        {
            printf("ERROR: add sbr image  no Hdr option -I cannot be used along with chaining options -z or\n");
            printf("with the bootloader image option -b\n");
        }
        else
        {
            $badArgCombo = FALSE;
        }
    }
    elsif ($concatFlag == 1 && $addHeaderFlag == 1)
    {
        printf("ERROR: AddHeader option -a cannot be used along with chaining option -z\n");
    }
    elsif ( ($firstFileType == FILE_NONE  ||  $secondFileType == FILE_NONE ) &&
            ($concatFlag == 1  ||  $proxyImageFlag == 1) )
    {
        printf("ERROR: Two files must be provided using -f or -m\n");
    }
    elsif ( $proxyImageFlag == 1  &&  $firstFileType != FILE_WITH_HEADER )
    {
        printf("ERROR: The first file must be a chained image\n");
    }
    elsif ($addHeaderFlag == 1 && (($firstFileType == FILE_WITH_HEADER) || ($secondFileType == FILE_WITH_HEADER)))
    {
        printf("ERROR: AddHeader option -a cannot be used with -f firmware file option\n");
        printf("Firmware files always have a firmware header.\n");
    }
    elsif ($addHeaderFlag == 1 && (($firstFileType == FILE_MFG_NO_HEADER) || ($secondFileType == FILE_MFG_NO_HEADER)))
    {
        printf("ERROR: AddHeader option -a cannot be used with -m MFG file option\n");
        printf("MFG files can be concatenated directly using below options\n");
        printf("[-d] -z -f <filenameWithHeader> -m <mfgFileName> -o <outputFileName>");
    }
    elsif ($addHeaderFlag == 1 && (($firstFileType == FILE_EROM_NO_HEADER) || ($secondFileType == FILE_EROM_NO_HEADER)))
    {
        printf("ERROR: AddHeader option -a cannot be used with -x EROM file option\n");
        printf("EROM files can be concatenated directly using below options\n");
        printf("[-d] -z -f <filenameWithHeader> -x <EROMFileName> -o <outputFileName>");
    }
    elsif ($buildBootLdrImageFlag == 1 && (scalar @inputFilenames != 2))
    {
        printf("ERROR: Build boot loader image flag (-b) requires 2 input files.\n");
        printf("The expected order is flashtable, bootloader\n");
    }
    elsif (($firstFileName eq $outFileName) || ($secondFileName eq $outFileName))
    {
        printf("ERROR: The output file will be overwritten and thus cannot also be an input file\n");
    }
    elsif ( ($align64 + $checkOnly + $concatFlag + $addStatusImage + $addSbrImage +
             $buildBootLdrImageFlag + $proxyImageFlag ) > 1)
    {
        # This is a catch-all for several exclusive directives
        printf("ERROR: Multiple, conflicting options provided concurrently\n");
    }
    else
    {
        $badArgCombo = FALSE;
    }

    # Output error and help if a parameter combination is invalid
    if ($badArgs != FALSE  ||  $badArgCombo != FALSE)
    {
        printf (STDERR "\n%s: Invalid command line argument(s)\n",$appStr);
        printf (STDERR "Use %s without any options to show help\n\n",$appStr);
        return 1;
    }
}


# chainImages
#
# Input Parameters: none
#
# Use the globals $firstFileType/$firstFileName and $secondFileType/$secondFileName
# to concatenate the files to the global $outFileName.  If a file type is for a
# MFG image then a chained image header will also be added for it.
#
sub chainImages
{
    #
    # Read input files, chain to the output file, and generate checksum
    #
    my $lastImageOffset;
    print "\n\n Processing...\n" if $debugFlag >= DBGLVL2;
    print " Creating output file for writing..." if $debugFlag >= DBGLVL2;
    open (outFilePtr, "+>".$outFileName) or die "$appStr: Couldn't open \"$_\" for output\n";
    close(outFilePtr);
    print "Create OK.\n" if $debugFlag >= DBGLVL2;

    printf("\n\nProcessing First File '%s', Type:%d\n", $firstFileName, $firstFileType) if $debugFlag >= DBGLVL2;
    # Process first file and output it to output file.
    addChainToOutfile($firstFileName, $firstFileType, 0, FALSE);

    printf("\nProcessing Second File '%s', Type:%d\n", $secondFileName, $secondFileType) if $debugFlag >= DBGLVL2;
    # Process second file and output it to output file.
    addChainToOutfile($secondFileName, $secondFileType, 0, TRUE);

    # Perform final checks on output file
    print("\n");
    fileValidation($outFileName, 11);

    printf("\nImages successfully chained.\n\n") if $debugFlag >= DBGLVL1;
}


#
# addChainToOutfile - Takes input filename from caller adds it to $outFileName, updating
#                     the last image offset and checksum as required.
# inputs: $fileName      - Filename of the images to be appended to $outFileName
#         $fileType      - Either FILE_WITH_HEADER or FILE_MFG_NO_HEADER or FILE_EROM_NO_HEADER
#         $fileOffset    - Offset within file to begin copying (typically 0)
#         $isLastInChain - TRUE or FALSE, indicating whether this is the final part of the chain
#
sub addChainToOutfile
{
    my $fileName = @_[0];
    my $fileType = @_[1];
    my $fileOffset = $_[2];
    my $isLastInChain = @_[3];
    my $checksumUpdateRequired = FALSE;

    print "    Adding file $fileName to $outFileName chain (isLastInChain=$isLastInChain)\n" if $debugFlag >= DBGLVL2;
    if($fileType == FILE_WITH_HEADER)
    {
        print "    Binary File with header detected\n" if $debugFlag >= DBGLVL2;
    }
    elsif($fileType == FILE_MFG_NO_HEADER)
    {
        print "    MFG File without header detected -- adding header\n" if $debugFlag >= DBGLVL2;
        addMfgHeader($outFileName,((-s $fileName) - $fileOffset + HEADER_SIZE ));
        $checksumUpdateRequired = TRUE;
    }
    elsif($fileType == FILE_EROM_NO_HEADER)
    {
        print "    EROM File without header detected -- adding header\n" if $debugFlag >= DBGLVL2;
        addEROMHeader($outFileName,((-s $fileName) - $fileOffset + HEADER_SIZE ));
        $checksumUpdateRequired = TRUE;
    }
    else
    {
        die "$appStr: ERROR: Invalid fileType ($fileType)\n";
    }

    print "    Appending file to output\n" if $debugFlag >= DBGLVL2;
    # Append file to output file
    appendFile($outFileName,$fileName,$fileOffset,(-s $fileName) - $fileOffset);

    # This could be a single image with header or could be a concatenated image.
    print "    Finding last image" if $debugFlag >= DBGLVL2;
    my $lastImageOffset = findLastImageOffset($outFileName);
    printf(" (at offset 0x%X)\n", $lastImageOffset) if $debugFlag >= DBGLVL2;

    if ($isLastInChain == 0)
    {
        # Update last image's next image offset from all Fs or all 0s to valid next image offset
        print "    Updating next image offset\n" if $debugFlag >= DBGLVL2;
        printf("\t\t(Size of Last Image 0x%X)\n", $lastImageSize) if $debugKeyAppendFlag >= DBGLVL1;

        reUpdateNextImgOffset($outFileName,$lastImageOffset);
        $checksumUpdateRequired = TRUE;
    }
    else
    {
        print "    (Next image update not required)\n" if $debugFlag >= DBGLVL2;
    }

    if ($checksumUpdateRequired == TRUE)
    {
        # Since last image's header got changed/created, update last image's checksum
        print "    Updating checksum\n" if $debugFlag >= DBGLVL2;
        reUpdateChkSum($outFileName,$lastImageOffset);
    }
    else
    {
        print "    (Checksum update not required)\n" if $debugFlag >= DBGLVL2;
    }
    fileValidation($outFileName, 44) if $debugKeyAppendFlag >= DBGLVL1;
}


# buildBootLoaderImage
#
# Input Parameters: none
#
# Build the extended image that contains the flash table and boot loader.
# This involves populating a header specific to this image with offsets and lengths
# as well as concatenating the sub-images together.
#
# NOTE: This routine does not add a chained image header, that is done via the -a argument.
#
# typedef struct _FLASHTBL_BOOTLDR_HEADER
#{
#   /** A CRC-32 value covering the contents of the image
#    * (does not include the header) */
#   U32     CRC;                       /* 00h */
#   /** A value used to indicate the format of this header and image contents. */
#   U32     ImageFormatVersion;        /* 04h */
#   /** The offset in bytes from the beginning of this header
#    *  to the start of the flash table */
#   U32     FlashTableOffset;          /* 08h */
#   /** The length in bytes of the flash table */
#   U32     FlashTableLength;          /* 0Ch */
#   /** The offset in bytes from the beginning of this header
#    *  to the start of the boot loader */
#   U32     BootLoaderOffset;          /* 10h */
#   /** The length in bytes of the boot loader */
#   U32     BootLoaderLength;          /* 14h */
#   U32     Reserved;                  /* 18h */
#} FLASHTBL_BOOTLDR_HEADER, *PTR_FLASHTBL_BOOTLDR_HEADER;
#
# Uses the global $outFileName for the output and the global
# @inputFilenames for the input files.
#
sub buildBootLoaderImage
{
   my $imageDataStartOffset = 0x1C;  #length of header

   my $fileSize = 0;
   my $currOffset = 0;

   my $size = 0;

   # Update checksum for flashtable
   flashTableChecksumUpdate($inputFilenames[0]);

   print("Creating a combined flash table, bootloader image...\n") if $debugFlag >= DBGLVL1;
   #
   # Open output file
   #
   open (outFilePtr, "+>".$outFileName) || die "$appStr: Couldn't open \"$_\" for output\n";
   binmode(outFilePtr);

   # argument checking will have ensured that we have 2 input files.  We assume
   # they are in the order "flashtable, bootloader".
   #
   my $flashTableFilename = $inputFilenames[0];
   my $bootLoaderFilename = $inputFilenames[1];

   #
   # Populate the header fields.
   #
   printf("Populating header fields...\n")  if $debugFlag >= DBGLVL2;

   # TODO - calculate /write CRC (offset 00h)

   # For now it is unused so just write 0XDEADBEEF
   print(outFilePtr pack("V1", 0xdeadbeef) );

   # ImageFormatVersion (offset 04h)
   # Currently supporting version 1.
   print(outFilePtr pack("V1", 1) );

   # Flashtable offset (offset 08h)
   $currOffset = $imageDataStartOffset;
   print(outFilePtr pack("V1", $currOffset) );

   # Flashtable length (offset 0Ch)
   $fileSize = -s $flashTableFilename;
   if ($fileSize % 4 != 0)
   {
      die "$appStr: ERROR: File $flashTableFilename is not divisible by 4\n";
   }
   print(outFilePtr pack("V1", $fileSize) );

   # bootloader offset (offset 10h)
   $currOffset += $fileSize;
   print(outFilePtr pack("V1", $currOffset ) );

   # bootloader length (offset 14h)
   $fileSize = -s $bootLoaderFilename;
   if ($fileSize % 4 != 0)
   {
      die "$appStr: ERROR: File $bootLoaderFilename is not divisible by 4\n";
   }
   print(outFilePtr pack("V1", $fileSize) );

   # Reserved (offset 18h)
   # reserved field, write Fs
   print(outFilePtr pack("V1", 0xFFFFFFFF) );

   #
   # END of header creation, close outfile
   #
   close(outFilePtr);

   $size = -s $flashTableFilename;
   printf("Appending flash table binary file %-15s size %08x\n", $flashTableFilename, $size) if $debugFlag >= DBGLVL1;
   appendFile($outFileName, $flashTableFilename, 0, -s $flashTableFilename);

   $size = -s $bootLoaderFilename;
   printf("Appending boot loader binary file %-15s size %08x\n", $bootLoaderFilename, $size) if $debugFlag >= DBGLVL1;
   appendFile($outFileName, $bootLoaderFilename, 0, -s $bootLoaderFilename);

   $size = -s $outFileName;
   printf("\nCombined flashTable/bootloader image %s successfully created. size = %08x\n\n", $outFileName, $size) if $debugFlag >= DBGLVL1;
}


# flashTableChecksumUpdate
#
# Input Parameters:  @_, flash table bin file
#
# Update the checksum of flash table
#
sub flashTableChecksumUpdate
{
   my $flashTableChecksumOffset = 3;
   my $flashTableChecksumValue  = 0;
   my $flashTableSize           = 0;
   my $flashTableByte           = 0;

   printf("flashTableChecksumUpdate: Input file %s\n", $_[0]) if $debugFlag >= DBGLVL2;

   # Open flash table bin file
   open(fltbFilePtr,  "+<", $_[0]);
   binmode(fltbFilePtr);

   # Get the size
   $flashTableSize = (stat $_[0])[7];

    # Jump to flash table checksum offset
   seek(fltbFilePtr, $flashTableChecksumOffset, 0);

   # Just in case, clear the checksum
   print(fltbFilePtr pack("C1", 0));

   # Go back to start of the file.
   seek(fltbFilePtr, 0, 0);

   for(my $i = 0; $i < $flashTableSize; $i++)
   {
      read(fltbFilePtr, $flashTableByte, 1);
      $flashTableChecksumValue += unpack("C1", $flashTableByte);
      $flashTableChecksumValue %= 256;   #throw away overflow
   }


   printf("\nFlash table byte checksum is 0x%x, Checksum is 0x%x\n",
          $flashTableChecksumValue,
          unpack("C1", pack("C1", ($flashTableChecksumValue ^ 0xFF) + 1))) if $debugFlag >= DBGLVL2;

   # Write the 2's complement of the byte sum as our checksum
   seek(fltbFilePtr, $flashTableChecksumOffset, 0);
   print(fltbFilePtr pack("C1", ($flashTableChecksumValue ^ 0xFF) + 1));

   # Double check final flashtable image is good
   seek(fltbFilePtr, 0, 0);

   $flashTableChecksumValue = 0;
   for(my $i = 0; $i <  $flashTableSize; $i++)
   {
      read(fltbFilePtr, $flashTableByte, 1);
      $flashTableChecksumValue += unpack("C1", $flashTableByte);
      $flashTableChecksumValue %= 256;   #throw away overflow
   }
   printf("Final flashtable image byte sum is 0x%x\n", $flashTableChecksumValue) if $debugFlag >= DBGLVL2;

   if($flashTableChecksumValue == 0)
   {
       printf("flashtable Checksum GOOD.\n\n") if $debugFlag >= DBGLVL2;
   }
   else
   {
       printf("flashtable Checksum BAD.\n\n");
       die "$appStr: Couldn't update $inputFilenames[0] checksum\n";
   }

   close(fltbFilePtr);
}

# alignSize64
#
# Input Parameters: Image with without chain header.
#
# Pad supplied image to the nearest 64 byte boundary with FFFFFFFF's
sub alignSbrSize64
{
    my $buffer;
    my $bytecnt;
    my $checksum = 0;
    my $fileReadSize = 0;
    my $imageSize;

    open(filePtr,"+<", $_[0]);
    binmode(filePtr);
    my $filesize = (stat $_[0])[7];
    my $pad = 64 - ($filesize % 64);
    if ($pad)
    {
        seek(filePtr, $filesize, 0);
        for (my $i = 0; $i < $pad; $i += 4)
        {
            print(filePtr pack("V1", 0xFFFFFFFF));
        }
    }
    close(filePtr);
}

# proxyImageInChain
#
# Input Parameters: none
#
# Copy a chained image ($firstFileName) to the output ($outFileName), replacing
# the one of the images in the chain with the single image provided ($secondFileName).
# The single image's type is used to determine which chained image is replaced.
#
sub proxyImageInChain
{
    my $imageIdToMatch;
    my $imageId;
    my $imageOffset;
    my $isLastImage;

    print "\n Replacing a chained image with another image\n\n" if $debugFlag >= DBGLVL1;
    # Make sure $secondFileName contains only one image
    if ( ($secondFileType != FILE_MFG_NO_HEADER) && (findNextImageOffset($secondFileName, 0) != 0) )
    {
        die "$appStr: ERROR: File $secondFileName is not a single image\n";
    }

    # Determine image ID to find in chained file
    print " Determining image ID... " if $debugFlag >= DBGLVL2;
    if ( $secondFileType == FILE_MFG_NO_HEADER )
    {
        # The header will simply be created for MFG files, so no point in
        # looking for the value in the MFG file
        $imageIdToMatch = HEADER_IMAGE_ID_MFG;
    }
    else
    {
        open (filePtr, "<".$secondFileName) or die "$appStr: Couldn't open file for input\n";
        binmode(filePtr);
        seek(filePtr, HEADER_OFFSET_TO_IMG_ID, 0);
        read(filePtr, $imageIdToMatch, 4);
        $imageIdToMatch = unpack("V1",$imageIdToMatch);
        close(filePtr);
    }
    printf("Found 0x%08X\n",$imageIdToMatch) if $debugFlag >= DBGLVL2;

    # Find image ID in chained file
    print " Locating matching image ID in chained images\n" if $debugFlag >= DBGLVL2;
    $imageOffset = 0;
    do
    {
        open (filePtr, "<".$firstFileName) or die "$appStr: Couldn't open file for input\n";
        binmode(filePtr);
        seek(filePtr, $imageOffset + HEADER_OFFSET_TO_IMG_ID, 0);
        read(filePtr, $imageId, 4);
        $imageId = unpack("V1",$imageId);
        close(filePtr);

        if ($imageId != $imageIdToMatch)
        {
            $imageOffset = findNextImageOffset( $firstFileName, $imageOffset );
            if ($imageOffset == 0)
            {
                print "    Not found\n" if $debugFlag >= DBGLVL2;
                # That was the last image, but no match was found
                die "$appStr: ERROR: File $firstFileName does not contain image type from $secondFileName\n";
            }
        }
    } while ($imageId != $imageIdToMatch);
    $isLastImage = ( $imageOffset == findLastImageOffset($firstFileName) ) ? TRUE : FALSE;
    printf("    Found 0x%08X at offset 0x%X (lastImage=%d)\n",$imageId,$imageOffset,$isLastImage) if $debugFlag >= DBGLVL2;

    # Copy chained images up to the offset
    print " Copying previous chained images\n" if $debugFlag >= DBGLVL2;
    open (outFilePtr, "+>".$outFileName) || die "$appStr: Couldn't open \"$_\" for output\n";
    appendFile($outFileName,$firstFileName,0,$imageOffset);

    # Add new image
    print " Copying new image\n" if $debugFlag >= DBGLVL2;
    addChainToOutfile($secondFileName,$secondFileType,0,$isLastImage);

    if ($isLastImage == FALSE)
    {
        # Copy chained images after the replaced image
        print " Copying remaining chained images\n" if $debugFlag >= DBGLVL2;
        # Find offset of the image following the one that was just replaced
        $imageOffset = findNextImageOffset( $firstFileName, $imageOffset );
        addChainToOutfile($firstFileName,FILE_WITH_HEADER,$imageOffset,TRUE);
    }

    # Perform final checks on output file
    fileValidation($outFileName, 22);

    printf("\nImage successfully proxied\n\n") if $debugFlag >= DBGLVL1;
}


# updateSBRForBootLoader
#
# Input Parameters: none
#
# Modify the SBR image ($firstFileName) to have the boot address point to the
# boot loader image and update its checksum
#
# Uses the global $firstFileName to access the images.
sub updateSBRForBootLoader
{
   #There has not been a header added to the SBR yet, so the contents start at address 0
   my $sbrOffset = 0x0;

   #offset within SBR index to offsets for the section sizes
   my $sbrIndexPsbHwSettingsSizeOffset = 0x8;
   my $sbrIndexPsw0HwSettingsSizeOffset = 0x10;
   my $sbrIndexPsw1HwSettingsSizeOffset = 0x18;
   my $sbrIndexPsw2HwSettingsSizeOffset = 0x20;
   my $sbrIndexPsw3HwSettingsSizeOffset = 0x28;
   my $sbrIndexPsw4HwSettingsSizeOffset = 0x30;
   my $sbrIndexPsw5HwSettingsSizeOffset = 0x38;
   my $sbrIndexPsw6HwSettingsSizeOffset = 0x40;
   my $sbrIndexPsw7HwSettingsSizeOffset = 0x48;
   my $sbrIndexPsw8HwSettingsSizeOffset = 0x50;
   my $sbrIndexSerdesHwSettingsSizeOffset = 0x70;
   my $sbrIndexM0ProcessorImageSizeOffset = 0x78;


   #offset within the SBR to the byte containing the Secure Boot Enable bit
   my $sbrSecureBootOffset = 0x70;

   #offset within the SBR to the byte containing the CPU AdrMode field
   my $sbrCPUAdrModeOffset = 0x93;

   #offset within the SBR to the CPU boot address value field
   my $sbrCPUBootAddressOffset = 0xBC;

   #offset within the SBR to the checksum field.  Location is just after
   #all the HW settings
   my $sbrChecksumOffset;

   my $sbrChecksumValue;

   my $sbrSectionSocHwSettingsStartOffset = 0x7C;
   my $sbrSectionSocHwSettingsSize = 384;  #fixed at 384 bytes
   my $sbrSectionPsbHwSettingsSize;
   my $sbrSectionPsw0HwSettingsSize;
   my $sbrSectionPsw1HwSettingsSize;
   my $sbrSectionPsw2HwSettingsSize;
   my $sbrSectionPsw3HwSettingsSize;
   my $sbrSectionPsw4HwSettingsSize;
   my $sbrSectionPsw5HwSettingsSize;
   my $sbrSectionPsw6HwSettingsSize;
   my $sbrSectionPsw7HwSettingsSize;
   my $sbrSectionPsw8HwSettingsSize;
   my $sbrSectionSerdesHwSettingsSize;
   my $sbrSectionM0ProcessorImageSize;

   my $bytecnt;
   my $buffer;
   my $sbrSectionOffset;
   my $sbrPadBytes = 0;

   # Open output file
   open (filePtr, "+<".$firstFileName) || die "$appStr: Couldn't open \"$_\" for output\n";
   binmode(filePtr);

   # get the size of the SBR
   my $sbrLength = -s filePtr;
   my $sbrLengthWithSig = $sbrLength;
   my @num3k4kfiles = getKeySizes(); #[0] => number of 3k files, [1] => number of 4k files

   if( $isRevA0 == 1 ) # A0 Chip no signature and descriptor
   {
       $sbrLengthWithSig = $sbrLength;
   }
   else #B0
   {
       if ( $numKeys > 0 )
       {
           $sbrLengthWithSig = $sbrLength + ( HEADER_SIZE +  #sign image header size
                                              $num3k4kfiles[0] * (SIG_DESC_SIZE + (2 * 384)) +
                                              $num3k4kfiles[1] * (SIG_DESC_SIZE + (2 * 512)) );
       }
   }

   if ($sbrLengthWithSig % 64)
   {
       # When Flash Signature Check is enabled, Atlas2 HW expects to find
       # the signature at the base of the very first flash address being
       # fetched by the CPU. Atlas2 HW generates 64-byte AXI read request
       # in burst mode to read the signature. Hence the boot loader must be
       # placed on 64-byte boundary on the load region.
       $sbrPadBytes = 64 - ($sbrLengthWithSig % 64);
   }

   # Get Secure Boot Enable bit
   seek(filePtr, $sbrOffset + $sbrSecureBootOffset, 0);
   $bytecnt = read(filePtr, $buffer, 1);
   my $bootSecure = unpack("C1",$buffer);

   if (($bootSecure & 1) == 1)
   {
       # If SBR is used to enable Secure Boot, CPUAdrMode & AdrVal must also be set
       # thru SBR to cause CPU to start execution at Secure ROM,
       # (thus AdrMode should be set to 'Absolute' [ie direct Not 'relative']
       #  & AdrVal should be 0x29C00000, the addr of Secure ROM).
       # But in Absolute Mode,
       # the Secure Boot ROM uses the AdrVal as the location to look for the Bootloader,
       # thus the ROM will be scanning itself for Code & Keys- not good.
       # SO - don't allow SBR to enable Secure Boot
       print("\t! Cancelling SBR setting Secure Boot (due to bug in ROM code) !\n");
       $bootSecure &= ~1;

       seek(filePtr, $sbrOffset + $sbrSecureBootOffset, 0);
       print(filePtr pack("C1", $bootSecure));
   }

   seek(filePtr, $sbrOffset + $sbrCPUAdrModeOffset, 0);
   $bytecnt = read(filePtr, $buffer, 1);
   my $bootAddrModeVal = unpack("C1",$buffer);

   # Verify the SBR's CPU Address mode is set to offset and not direct(absolute)
   if (($bootAddrModeVal & 4) == 0)
   {
      print("Updating SBR Boot Address mode to 'offset'\n") if $debugFlag >= DBGLVL2;
      $bootAddrModeVal |= 4;    # set bit 2 to enable boot offset mode
      seek(filePtr, $sbrOffset + $sbrCPUAdrModeOffset, 0);
      print(filePtr pack("C1", $bootAddrModeVal));
   }

   # Update the SBR's CPU Boot Address Field to point to the bootloader
   # Per the Boot Vector Register (0xFFFF_0008) description the calculation
   # for the boot vector when in offset mode is:
   #     0x1000_0000 + BootAdrVal + "Valid SBR offset rounded down to 256K"
   # The Valid SBR offset rounding is shown as:
   #     0x00_0400h -> 0x00_0000h
   #     0x04_0400h -> 0x04_0000h
   #     0x08_0400h -> 0x08_0000h
   #     0x0C_0400h -> 0x0C_0000h
   #     0x10_0400h -> 0x10_0000h
   #     0x14_0400h -> 0x14_0000h
   #
   # So effectively we need to account for the 0x400 in the BootAdrVal
   #
   my $bootAddrVal = 0x400 + $sbrLengthWithSig + $sbrPadBytes;
   printf("Setting the SBR boot address value to 0x%x , sbr file size = %x  0x400 + SigLen = 0x%x  + pad = %x\n", $bootAddrVal, $sbrLength, $sbrLengthWithSig, $sbrPadBytes) if $debugFlag >= DBGLVL2;

   seek(filePtr, $sbrOffset + $sbrCPUBootAddressOffset, 0);
   print(filePtr pack("V1", $bootAddrVal));

   # Now update the SBR's checksum
   # First we have to calculate where the checksum is

   # Get section offset and size information
   seek(filePtr, $sbrIndexPsbHwSettingsSizeOffset-4, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionOffset = unpack("V1",$buffer);
   seek(filePtr, $sbrIndexPsbHwSettingsSizeOffset, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionPsbHwSettingsSize = unpack("V1",$buffer);
   # if offset = 0 and size != 0 then the corresponding SBR segment is disabled.
   # CCR does not load that section. Treat the size as 0 as this is used to calculate
   # the checksum location in the image.
   if( $sbrSectionOffset == 0 && $sbrSectionPsbHwSettingsSize != 0 )
   {
       $sbrSectionPsbHwSettingsSize = 0;
   }
   printf("PsbHwSettingSize = %x\n", $sbrSectionPsbHwSettingsSize) if $debugFlag >= DBGLVL2;

   seek(filePtr, $sbrIndexPsw0HwSettingsSizeOffset-4, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionOffset = unpack("V1",$buffer);
   seek(filePtr, $sbrIndexPsw0HwSettingsSizeOffset, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionPsw0HwSettingsSize = unpack("V1",$buffer);
   if( $sbrSectionOffset == 0 && $sbrSectionPsw0HwSettingsSize != 0)
   {
       $sbrSectionPsw0HwSettingsSize = 0;
   }
   printf("Psw0HwSettingsSize = %x\n", $sbrSectionPsw0HwSettingsSize) if $debugFlag >= DBGLVL2;


   seek(filePtr, $sbrIndexPsw1HwSettingsSizeOffset-4, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionOffset = unpack("V1",$buffer);
   seek(filePtr, $sbrIndexPsw1HwSettingsSizeOffset, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionPsw1HwSettingsSize = unpack("V1",$buffer);
   if( $sbrSectionOffset == 0 && $sbrSectionPsw1HwSettingsSize != 0)
   {
       $sbrSectionPsw1HwSettingsSize = 0;
   }
   printf("Psw1HwSettingsSize = %x\n", $sbrSectionPsw1HwSettingsSize) if $debugFlag >= DBGLVL2;

   seek(filePtr, $sbrIndexPsw2HwSettingsSizeOffset-4, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionOffset = unpack("V1",$buffer);
   seek(filePtr, $sbrIndexPsw2HwSettingsSizeOffset, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionPsw2HwSettingsSize = unpack("V1",$buffer);
   if( $sbrSectionOffset == 0 && $sbrSectionPsw2HwSettingsSize != 0)
   {
       $sbrSectionPsw2HwSettingsSize = 0;
   }
   printf("Psw2HwSettingsSize = %x\n", $sbrSectionPsw2HwSettingsSize) if $debugFlag >= DBGLVL2;

   seek(filePtr, $sbrIndexPsw3HwSettingsSizeOffset-4, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionOffset = unpack("V1",$buffer);
   seek(filePtr, $sbrIndexPsw3HwSettingsSizeOffset, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionPsw3HwSettingsSize = unpack("V1",$buffer);
   if( $sbrSectionOffset == 0 && $sbrSectionPsw3HwSettingsSize != 0)
   {
       $sbrSectionPsw3HwSettingsSize = 0;
   }
   printf("Psw3HwSettingsSize = %x\n", $sbrSectionPsw3HwSettingsSize) if $debugFlag >= DBGLVL2;

   seek(filePtr, $sbrIndexPsw4HwSettingsSizeOffset-4, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionOffset = unpack("V1",$buffer);
   seek(filePtr, $sbrIndexPsw4HwSettingsSizeOffset, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionPsw4HwSettingsSize = unpack("V1",$buffer);
   if( $sbrSectionOffset == 0 && $sbrSectionPsw4HwSettingsSize != 0)
   {
       $sbrSectionPsw4HwSettingsSize = 0;
   }
   printf("Psw4HwSettingsSize = %x\n", $sbrSectionPsw4HwSettingsSize) if $debugFlag >= DBGLVL2;

   seek(filePtr, $sbrIndexPsw5HwSettingsSizeOffset-4, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionOffset = unpack("V1",$buffer);
   seek(filePtr, $sbrIndexPsw5HwSettingsSizeOffset, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionPsw5HwSettingsSize = unpack("V1",$buffer);
   if( $sbrSectionOffset == 0 && $sbrSectionPsw5HwSettingsSize != 0)
   {
       $sbrSectionPsw5HwSettingsSize = 0;
   }
   printf("Psw5HwSettingsSize = %x\n", $sbrSectionPsw5HwSettingsSize) if $debugFlag >= DBGLVL2;


   seek(filePtr, $sbrIndexPsw6HwSettingsSizeOffset-4, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionOffset = unpack("V1",$buffer);
   seek(filePtr, $sbrIndexPsw6HwSettingsSizeOffset, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionPsw6HwSettingsSize = unpack("V1",$buffer);
   if( $sbrSectionOffset == 0 && $sbrSectionPsw6HwSettingsSize != 0)
   {
       $sbrSectionPsw6HwSettingsSize = 0;
   }
   printf("Psw6HwSettingsSize = %x\n", $sbrSectionPsw6HwSettingsSize) if $debugFlag >= DBGLVL2;

   seek(filePtr, $sbrIndexPsw7HwSettingsSizeOffset-4, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionOffset = unpack("V1",$buffer);
   seek(filePtr, $sbrIndexPsw7HwSettingsSizeOffset, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionPsw7HwSettingsSize = unpack("V1",$buffer);
   if( $sbrSectionOffset == 0 && $sbrSectionPsw7HwSettingsSize != 0)
   {
       $sbrSectionPsw7HwSettingsSize = 0;
   }
   printf("Psw7HwSettingsSize = %x\n", $sbrSectionPsw7HwSettingsSize) if $debugFlag >= DBGLVL2;

   seek(filePtr, $sbrIndexPsw8HwSettingsSizeOffset-4, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionOffset = unpack("V1",$buffer);
   seek(filePtr, $sbrIndexPsw8HwSettingsSizeOffset, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionPsw8HwSettingsSize = unpack("V1",$buffer);
   if( $sbrSectionOffset == 0 && $sbrSectionPsw8HwSettingsSize != 0)
   {
       $sbrSectionPsw8HwSettingsSize = 0;
   }
   printf("Psw8HwSettingsSize = %x\n", $sbrSectionPsw8HwSettingsSize) if $debugFlag >= DBGLVL2;

   seek(filePtr, $sbrIndexSerdesHwSettingsSizeOffset-4, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionOffset = unpack("V1",$buffer);
   seek(filePtr, $sbrIndexSerdesHwSettingsSizeOffset, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionSerdesHwSettingsSize = unpack("V1",$buffer);
   if( $sbrSectionOffset == 0 && $sbrSectionSerdesHwSettingsSize != 0)
   {
       $sbrSectionSerdesHwSettingsSize = 0;
   }
   printf("SerdesHwSettingsSize = %x\n", $sbrSectionSerdesHwSettingsSize) if $debugFlag >= DBGLVL2;

   seek(filePtr, $sbrIndexM0ProcessorImageSizeOffset-4, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionOffset = unpack("V1",$buffer);
   seek(filePtr, $sbrIndexM0ProcessorImageSizeOffset, 0);
   $bytecnt = read(filePtr, $buffer, 4);
   $sbrSectionM0ProcessorImageSize = unpack("V1",$buffer);
   if( $sbrSectionOffset == 0 && $sbrSectionM0ProcessorImageSize != 0)
   {
       $sbrSectionM0ProcessorImageSize = 0;
   }
   printf("M0ProcessorImageSize = %x\n", $sbrSectionM0ProcessorImageSize) if $debugFlag >= DBGLVL2;


   $sbrChecksumOffset = $sbrSectionSocHwSettingsStartOffset +
                        $sbrSectionSocHwSettingsSize +
                        $sbrSectionPsbHwSettingsSize +
                        $sbrSectionPsw0HwSettingsSize +
                        $sbrSectionPsw1HwSettingsSize +
                        $sbrSectionPsw2HwSettingsSize +
                        $sbrSectionPsw3HwSettingsSize +
                        $sbrSectionPsw4HwSettingsSize +
                        $sbrSectionPsw5HwSettingsSize +
                        $sbrSectionPsw6HwSettingsSize +
                        $sbrSectionPsw7HwSettingsSize +
                        $sbrSectionPsw8HwSettingsSize +
                        $sbrSectionSerdesHwSettingsSize +
                        $sbrSectionM0ProcessorImageSize;

   # if PCIE STN HW settings are used, then use reserved value of 0
   # for 4 bytes starting at 0x1FC. SBR Index for PCIE STN will
   # be set to 200h
   if ($sbrSectionPsbHwSettingsSize)
   {
       $sbrChecksumOffset += 4;
   }

   printf("Updating SBR checksum at SBR offset 0x%x\n", $sbrChecksumOffset) if $debugFlag >= DBGLVL2;

   #Now clear any existing checksum before we calculate a new one
   seek(filePtr, $sbrOffset + $sbrChecksumOffset, 0);
   print (filePtr pack("V1", 0));

   # Calculate a byte sum
   # We seed the checksum with 0xA5 because the EDS indicates that
   # the SBR byte sum + 0xA5 should equal 0.
   $sbrChecksumValue = 0xA5;

   #go back to the beginning of the image
   seek(filePtr, $sbrOffset, 0);
   for ( my $i = 0; $i <= $sbrOffset+$sbrChecksumOffset; $i++)
   {
      $bytecnt = read(filePtr, $buffer, 1);
      $sbrChecksumValue += unpack("C1", $buffer);
      $sbrChecksumValue %= 256;   #throw away overflow
   }
   printf("SBR image byte sum is 0x%x, Checksum is 0x%x\n",
          $sbrChecksumValue, unpack("C1", pack("C1", ($sbrChecksumValue ^ 0xFF) + 1))) if $debugFlag >= DBGLVL2;

   # Write the 2's complement of the byte sum as our checksum
   seek(filePtr, $sbrOffset + $sbrChecksumOffset, 0);
   print (filePtr pack("C1", ($sbrChecksumValue ^ 0xFF) + 1) );

   #double check final SBR image is good
   $sbrChecksumValue = 0xA5;
   seek(filePtr, $sbrOffset, 0);
   for ( my $i = 0; $i <=  $sbrOffset+$sbrChecksumOffset+1; $i++)
   {
       $bytecnt = read(filePtr, $buffer, 1);
       $sbrChecksumValue += unpack("C1", $buffer);
       $sbrChecksumValue %= 256;   #throw away overflow
   }
   printf("Final SBR image byte sum is 0x%x\n", $sbrChecksumValue) if $debugFlag >= DBGLVL2;

   if ($sbrChecksumValue == 0)
   {
       printf("Checksum GOOD.\n\n") if $debugFlag >= DBGLVL2;
   }
   else
   {
       printf("Checksum BAD.\n\n");
       die "$appStr: Couldn't update $firstFileName checksum\n";
   }

   close(filePtr);
}

# processOptions
#
# Input Parameters: none
#
# Utilizes the global flags and variables to perform the user requested actions
#
sub processOptions
{
    my $filesize = 0;
    my $lastFileStartingOffset;
    my $lastFileSize;
    my $idSpecificData=0x0;

    #
    # Read input files, concatenate to the output file, and generate checksum
    #
    if ($concatFlag != 0)
    {
        chainImages();
    }
    elsif ($buildBootLdrImageFlag != 0)
    {
        buildBootLoaderImage();
    }
    elsif ($proxyImageFlag != 0)
    {
        proxyImageInChain();
    }
    elsif($align64 != 0 )
    {
        alignSbrSize64($inputFilenames[0]);
    }
    elsif ($addSbrImage != 0)
    {
        # Adjust the SBR so the boot address field points to the bootloader image
        # It runs on the input file "firstFileName"
        updateSBRForBootLoader();
    }
    elsif ($addHeaderFlag != 0)
    {
        print "\n Adding a chained image header...\n" if $debugFlag >= DBGLVL2;
        print " Creating output file for writing..." if $debugFlag >= DBGLVL2;
        open (outFilePtr, "+>".$outFileName) or die "$appStr: Couldn't open \"$_\" for output\n";
        close(outFilePtr);
        print "Create OK.\n" if $debugFlag >= DBGLVL2;

        if ($addStatusImage != 0)
        {
            #
            # We are building a header for the status image, which contains only 2 dwords
            # create the image first, then add the header
            #
            print " Creating Status Image..." if $debugFlag >= DBGLVL2;
            open (outFilePtr, "+>".$firstFileName) || die "$appStr: Couldn't open \"$_\" for output\n";
            binmode(outFilePtr);

            # Write CurrentState
            print(outFilePtr pack("V1", 0xffffffff) );
            # Write ChecksumAdjustment
            print(outFilePtr pack("V1", 0xffffffff) );
            close(outFilePtr);
        }
        if ($signImage != 0)
        {
            my $lastImageOffset = 0;
            my $prevFileSize = (-s $outFileName);
            printf("\t1. Signing '%s'\n", $outFileName) if $debugKeyFlag >= DBGLVL1;
            printf("\t2. Appending 1st file '%s' to '%s'\n", $firstFileName, $outFileName) if $debugKeyFlag >= DBGLVL1;
            appendFile($outFileName,$firstFileName,0,((-s $firstFileName) - 0));

            if($sbrNoFwHdr == 0 )
            {
                # This could be single image with header or could be a concatenated image.
                # We need to find last image, update its next image offset.
                print("\t3. Finding last image\n") if $debugKeyFlag >= DBGLVL1;

                $lastImageOffset = findLastImageOffset($outFileName);
                print("\t4. Last image offset = ", $lastImageOffset) if $debugKeyFlag >= DBGLVL1;
                if ($lastImageOffset == 0x00000000)
                {
                    # Single image. (Firmware image for example.)
                    print("  (Single Image)\n") if $debugKeyFlag >= DBGLVL1;
                }
                else
                {
                    # This is already a concatenated image.
                    print("  (Concatenated Image)\n") if $debugKeyFlag >= DBGLVL1;
                }

                # Update last image's next image offset from all Fs or all 0s to valid next image offset
                printf("\t5. Updating next image offset (lastImageOffset = %7d (0x%05X))\n", $lastImageOffset, $lastImageOffset) if $debugKeyFlag >= DBGLVL1;
                reUpdateNextImgOffset($outFileName,$lastImageOffset);
                ## KF Debug reUpdateNextImgOffset($outFileName,$lastImageOffset, (-s $outFileName) - $prevFileSize);
                $prevFileSize = (-s $outFileName);

                # Since last image's header got changed, reupdate last image's checksum
                print("\t6. Updating checksum\n") if $debugKeyFlag >= DBGLVL1;
                reUpdateChkSum($outFileName,$lastImageOffset);
            }
            my $digestFileName = "${outFileName}_dig.bin";
            my $digHexFileName = "${outFileName}_dig.hex";
            my @digestFileSplit = split('/', $digestFileName);
            my $digestFileBase = $digestFileSplit[ $#digestFileSplit ];
            my @outFileSplit = split('/', $outFileName);
            my $outFileBase = $outFileSplit[ $#outFileSplit ];  # Get name of file (no path)
            my $sigOutFileName;
            my @keyFileSplit;
            my $keyFile;
            my @keyIdSplit;
            my $keyId;
            my $publicKeyFile;
            my $useHsm;
            my $numKeySets;
            if ($multiSignFlag)
            {
                $numKeySets = $numKeys;
            }
            else
            {
                $numKeySets = 1;
            }

            # Directory path for HSM sign tool to use
            my @outPathFile = split('/', $firstFileName);
            pop(@outPathFile);				# Remove last element of Path (FileName)
            my @outPath = join("/", @outPathFile);			# Form output Dir
            printf(" signImage outPath '%s'\n", @outPath) if $debugKeyHsmFlag >= DBGLVL1;

            `$openSSL dgst -sha3-512 -out $digHexFileName $outFileName`;	# for debug
            `$openSSL dgst -sha3-512 -binary -out $digestFileName $outFileName`;

            my @num3k4kfiles = getKeySizes(); #[0] => number of 3k files, [1] => number of 4k files
            if( $isRevA0 == 0 )
            {
                addSigHeader($outFileName, (HEADER_SIZE + $num3k4kfiles[0] * (SIG_DESC_SIZE + (2 * 384)) +
                                            $num3k4kfiles[1] * (SIG_DESC_SIZE + (2 * 512)) ), HEADER_IMAGE_ID_SIG);
            }
            else #no signature descriptor for A0
            {
                #only one 3k or 4k allowed, both can't be mixed in A0.
                if( $num3k4kfiles[1] != 0 )
                {
                    $idSpecificData = 0x00000001
                }
                addSigHeader($outFileName, (HEADER_SIZE + $num3k4kfiles[0] * (2 * 384) +
                                                $num3k4kfiles[1] * (2 * 512) ), HEADER_IMAGE_ID_SIG, $idSpecificData);
            }

            for (my $kk = 0; $kk < $numKeySets; $kk++)
            {
                for (my $k = 0; $k < $numKeys; $k++)
                {
                    printf("\t\t- processing #%d '%s'\n", $k, $privateKeyFile[$k]);

                    @keyFileSplit = split('/', $privateKeyFile[$k]);
                    $keyFile = $keyFileSplit[ $#keyFileSplit ];	# FileName (wo/ path)
                    @keyIdSplit = split('\.', $keyFile);
                    $keyId = $keyIdSplit[0];			# FileName (wo/ extension)

                    $useHsm = 1;			# Default to use HSM signing
                    $_ = substr($keyId, 0, 5);
                    $useHsm = 0 if /vp_pr/;		# use local test Private keys

                    if( $isRevA0 == 0 )
                    {
                        # add signature descriptor before every signature entry for non-A0 chip.
                        addSigDesc($outFileName, getKeySizeFromPublicFile($privateKeyFile[$k])/8);
                    }

                    if (1 == $useHsm)
                    {
                        #$sigOutFileName = "@{outPath}/${hsmDir}/pubkey.hash.bin";	# image for test team
                        $sigOutFileName = "@{outPath}/${hsmDir}/${outFileBase}_dig.signed.bin";
                        $publicKeyFile = "@{outPath}/${hsmDir}/${keyId}.pem";

                        if ($debugKeyHsmFlag >= DBGLVL1)
                        {
                            print  "cd @outPath ; pwd ; $hsmSign -pubKeyId $keyId -fname $digestFileBase -debug\n";
                            system("cd @outPath ; pwd ; $hsmSign -pubKeyId $keyId -fname $digestFileBase -debug");
                            print "addPublicKey($outFileName, $publicKeyFile)\n";
                        }
                        else
                        {
                            system("cd @outPath ; $hsmSign -pubKeyId $keyId -fname $digestFileBase &> ${keyId}.log");
                        }

                        printf("\tAdding public key from '%s'\n", $publicKeyFile) if $debugKeyHsmFlag >= DBGLVL1;
                        addPublicKey($outFileName, $publicKeyFile);
                    }
                    else
                    {
                        $sigOutFileName = "${outFileName}_sig.bin";
                        `$openSSL pkeyutl -sign -in $digestFileName -inkey $privateKeyFile[$k] -out $sigOutFileName -pkeyopt rsa_padding_mode:pkcs1`;
                        printf("\tAdding public key using '%s'\n", $privateKeyFile[$k]) if $debugKeyFlag >= DBGLVL1;
                        addKey($outFileName, $privateKeyFile[$k]);
                    }

                    printf("\t7. Adding signature (%s), Size:0x%x (%d)\n", $sigOutFileName, (-s $sigOutFileName), (-s $sigOutFileName)) if $debugKeyFlag >= DBGLVL1;
                    appendFile($outFileName, $sigOutFileName, 0, ((-s $sigOutFileName) - 0));
                }
            }
            if($sbrNoFwHdr == 0)
            {
                $lastImageOffset = findLastImageOffset($outFileName);
                # do Not Update Offset to Next Image , this is The Last Image
                printf("\t8. next image offset (lastImageOffset = %7d (0x%05X))\n", $lastImageOffset, $lastImageOffset) if $debugKeyFlag >= DBGLVL1;
                # Update checksum after appending public key and signature
                print("\t9. Updating checksum\n") if $debugKeyFlag >= DBGLVL1;
                reUpdateChkSum($outFileName,$lastImageOffset);
                ## KF Debug fileValidation($outFileName, 33);
                printf("\t10.Done signing '%s'\n", $outFileName) if $debugKeyFlag >= DBGLVL1;

                if ($addKeyUpdate != 0)
                {
                    addKeyUpdateBlock();
                }
            }
            else
            {
                print("\t9. Updating checksum\n") if $debugKeyFlag >= DBGLVL1;
                reUpdateChkSum($outFileName,(-s $firstFileName));
            }
        }
        else
        {
            print " Adding header.\n" if $debugFlag >= DBGLVL2;
            addHeader($outFileName, ((-s $firstFileName) + HEADER_SIZE ));

            print " Appending file.\n" if $debugFlag >= DBGLVL2;
            appendFile($outFileName,$firstFileName,0,-s $firstFileName);

            print " Updating checksum.\n" if $debugFlag >= DBGLVL2;
            # Update the checksum
            # The image offset is 0 because it's the only image in the file
            reUpdateChkSum($outFileName,0);
            print "\n Done.\n" if $debugFlag >= DBGLVL2;
            printf("\nChained image header successfully added to %s\n\n", $outFileName) if $debugFlag >= DBGLVL1;
        }

    }
    else
    {
        if ($checkOnly == 0)
        {
            #
            # Open output file
            #
            open (outFilePtr, "+>".$outFileName) || die "$appStr: Couldn't open \"$_\" for output\n";
            binmode(outFilePtr);
        }

        my $checksum = 0;

        my $filesize = 0;
        my $lastFileStartingOffset;
        my $lastFileSize;

        #
        # Read input files, concatenate to the output file, and generate checksum
        #

        foreach (@inputFilenames)
        {
            my $buffer;
            my $bytecnt;
            my $filename;
            my $offset;
            my $fileExists;

            $filename = $_;

            # Check for optional offset value in the form filename(offset)
            if ( $filename =~ /^(.*)\((.*)\)/ )
            {
                $filename = $1;
                $offset = $2;
            }

            # Convert to a numeric value
            $offset = oct($offset) if $offset =~ /^0/;

            printf( "Offset=%x ", $offset ) if $debugFlag >= DBGLVL2;

            printf( "Processing %-15s", $filename ) if $debugFlag >= DBGLVL2;

            # Pad file if padding was requested
            while ( $filesize < $offset )
            {
                # Zero fill up to the offset size
                print( outFilePtr pack("C1", 0) );

                $filesize++;
            }

            # $fileExists is set to 0 if the open fails
            $fileExists = 1;
            open (inFilePtr, "<".$filename) || !($fileExists = 0);

            # Remember the starting offset
            $lastFileStartingOffset = $filesize;
            $lastFileSize = 0;

            # Make sure the file exists before we start reading it.
            if ( $fileExists == 1 )
            {
                binmode(inFilePtr);

                # read a word at a time
                while ( ($bytecnt = read(inFilePtr, $buffer, 4)) == 4 )
                {
                    # keep a running file size
                    $filesize += $bytecnt;
                    $lastFileSize += $bytecnt;

                    print(outFilePtr $buffer);

                    # convert to little endian (32 bit) word
                    my @conv = makeLong($bytecnt, $buffer, $_);

                    my $thisWord = $conv[4];

                    $checksum += $thisWord;
                    if ($checksum >= CHECKSUM_WRAP)
                    {
                        $checksum = $checksum - CHECKSUM_WRAP;
                    }
                }
            }
            else
            {
                printf( "Open failed " );
            }

            printf( " size = %6d (0x%05X) bytes\n", $lastFileSize, $lastFileSize ) if $debugFlag >= DBGLVL2;

            # For debugging
            printf( "FileName = %s Lastfilesize = %x\n", $filename, $lastFileSize ) if $debugFlag >= DBGLVL2;

            if ($bytecnt != 0)
            {
                printf("ERROR: Odd byte count %d bytes left in file %s.\n", $bytecnt, $filename );
                printf("       $appStr assumes that the filesize is a multiple of 4\n");
            }

            close inFilePtr;
        }

        if ($checkOnly == 0)
        {
            my $signature;
            my $buffer;

            # $signatureGood is the following firmware header sequence converted to a ascii string
            # byte ordering is reversed to account for the little endianess of the signature.
            #
            #   This is the signature for Atlas
            #
            #       DCD     0x5AEAA503              ; Signature Dword 1 - offset 0x04
            #       DCD     0xA55AEAA5              ; Signature Dword 2 - offset 0x08
            #       DCD     0x41A55A32              ; Signature Dword 3 - offset 0x0C
            my $signatureGood = pack("CCCCCCCCCCCC", 0x03, 0xa5, 0xea, 0x5a,
                                                     0xa5, 0xea, 0x5a, 0xa5,
                                                     0x32, 0x5a, 0xa5, 0x41);

#           print $signatureGood . "\n" if $debugFlag != 0;

            # Make sure the first file has a valid signature before we try to update it.
            seek(outFilePtr, 4, 0 );

            # Read 12 bytes and see if they match the expected firmware signature
            if( read(outFilePtr, $signature, 12) == 12 )
            {
#               print $signature . "\n" if $debugFlag != 0;

                # If a valid signature was found, update the firmware header
                if( $signature eq $signatureGood )
                {
                    printf( "\nFirmware header found - Updating checksum\n" ) if $debugFlag >= DBGLVL2;

                    # update the offset to the Firmware Image Size (should be the FwImageSize) in the header
                    seek(outFilePtr, HEADER_OFFSET_TO_IMG_SIZE, 0);
                    print(outFilePtr pack("V1", $filesize) );

                    #
                    # Once all the fields in the header have been adjusted,
                    # recalculate an updated checksum and save it in the header.
                    seek(outFilePtr, 0, 0);
                    $checksum = 0;
                    for (my $i = 0; $i < $filesize; $i+=4)
                    {
                        read(outFilePtr, $buffer, 4);
                        my $thisWord = unpack("V1",$buffer);
                        $checksum += $thisWord;
                        if ($checksum >= CHECKSUM_WRAP)
                        {
                            $checksum = $checksum - CHECKSUM_WRAP;
                        }
                    }
                    # Go back to the checksum area
                    seek(outFilePtr, HEADER_OFFSET_TO_CHECKSUM, 0);

                    # Write the 2's complement of the checksum
                    print(outFilePtr pack("V1", ($checksum ^ 0xFFFFFFFF) + 1) );
                }
                # else - don't update anything
            }

            close outFilePtr;

            printf("\n$outFileName size = %7d (0x%05X)\n\n", $filesize, $filesize) if $debugFlag >= DBGLVL1;
            printf(  "Last Image offset = %7d (0x%05X)\n", $lastFileStartingOffset, $lastFileStartingOffset) if $debugFlag >= DBGLVL1;
            printf(  "Last Image size   = %7d (0x%05X)\n\n", $lastFileSize, $lastFileSize) if $debugFlag >= DBGLVL1;

            print $appStr,": Rom Image Generated Successfully\n" if $debugFlag >= DBGLVL1;

        }
        else
        {
            if ($checksum == 0)
            {
                printf("$inputFilenames[0] size = %d (0x%04X) checksum is valid\n", $filesize, $filesize);
            }
            else
            {
                printf("$inputFilenames[0] size = %d (0x%04X) checksum is not valid (0x%04X)\n", $filesize, $filesize, $checksum);
            }
        }
    }

    printHelp() if $badArgs != 0;
}

# printHelp
#
# Input Parameters: none
#
# Print the help text
sub printHelp
{
    for (my $i = 0; $i < $#Help; $i++)
    {
        print $Help[$i],"\n";
    }
}


#
# makeLong - takes input from read and unpacks it.  If < 4 bytes it adds 0xFF's
#            then returns the data as four bytes and a little endian "long"
# inputs: $bytecnt - # bytes input by read
#         $buffer  - data input by a read
#         $fileName- name of file read by read
# global: msgFilePtr - opened file for message output
# output: @conv    - array of 4 bytes
#         $thisWord- little endian version of above array
#
sub makeLong
{
    my $bytecnt;
    my $buffer;
    my $fileName;
    my @conv;
    my $thisWord;

    $bytecnt = @_[0];
    $buffer = @_[1];
    $fileName = @_[2];

    if ($bytecnt == 4)
    {
        # most common case, put it first
        @conv  = unpack("C4",$buffer); # convert from binary to PERL unsigned char
    }
    elsif ($bytecnt == 3)
    {
        @conv  = unpack("C3",$buffer); # convert from binary to PERL unsigned char
        $conv[3] = 0xFF;
        printf (msgFilePtr "%s: NOTE: Appended 1 byte to odd word file(%s).\n",$appStr,$fileName);
    }
    elsif ($bytecnt == 2)
    {
        @conv  = unpack("C2",$buffer); # convert from binary to PERL unsigned char
        $conv[3] = 0xFF;
        $conv[2] = 0xFF;
        printf (msgFilePtr "%s: NOTE: Appended 2 bytes to odd word file(%s).\n",$appStr,$fileName);
    }
    elsif ($bytecnt == 1)
    {
        @conv  = unpack("C1",$buffer); # convert from binary to PERL unsigned char
        $conv[3] = 0xFF;
        $conv[2] = 0xFF;
        $conv[1] = 0xFF;
        printf (msgFilePtr "%s: NOTE: Appended 3 bytes to odd word file(%s).\n",$appStr,$fileName);
    }
    # convert to little endian (32 bit) word
    $thisWord = $conv[0] + ($conv[1] << 8) +
                ($conv[2] << 16) + ($conv[3] << 24);

    return (@conv,$thisWord);
}

#
# findLastImageOffset - Takes input filename from caller and parses the image.
#                       Finds offset to last image.
# inputs: $fileName - # Single/Concatenated image for which last image offset has to be found.
#
# output: @offset   - # Offset to last image in a file containing multiple images.
#                     Return zero for single image.
#
sub findLastImageOffset
{
    my $fileName = @_[0];
    my $curOffset = 0;
    my $nextOffset;

    $lastImageSize = 0;
    # Continually request the next image offset until the last image is found
    while ( ($nextOffset = findNextImageOffset($fileName, $curOffset)) != 0)
    {
        $curOffset = $nextOffset;
    }

    return $curOffset;
}

#
# findNextImageOffset - Takes input filename from caller and parses the image.
#                       Finds offset to next chained image header following the offset.
# inputs: $fileName - # Single/Concatenated image for which next image offset has to be found.
#         $offset   - position within file of an existing image header
#
# output: @nextOffset - # Offset to next image in a file containing multiple images.
#                       Returns zero if offset points to the last image.
#
sub findNextImageOffset
{
    my $fileName = @_[0];
    my $offset = @_[1];
    my $nextImageOffset = 0;
    my $buffer;

    open (filePtr, "<".$fileName) or die "$appStr: Couldn't open file for input\n";
    binmode(filePtr);

    seek(filePtr, $offset, 0); # traverse to the starting image
    seek(filePtr, HEADER_OFFSET_TO_NEXT_IMG, 1); # skip to the nextOffset field

    if ( read(filePtr, $buffer, 4) == 4) # read the nextOffset field
    {
        $nextImageOffset = unpack("V1",$buffer);
        if ($nextImageOffset == 0x00000000 || $nextImageOffset == 0xFFFFFFFF)
        {
            $nextImageOffset = 0;
        }
        else
        {
            $lastImageSize = $nextImageOffset;
            # Add the offset from this image to the next
            $nextImageOffset += $offset;
        }
    }

    # We are done with this file so can be closed now.
    close (filePtr);

    return $nextImageOffset;
}


#
# reUpdateNextImgOffset - Takes input filename from caller and image offset.
#                         Finds image size and updates it in header as next image offset.
# inputs: $fileName     - # Single/Concatenated image for which next image offset needs update.
#         $imageOffset  - # Offset to image for which next image offset needs to be calculated.
#
sub reUpdateNextImgOffset
{
    my $fileName = @_[0];
    my $imageOffset = @_[1];
    my $fileReadSize;

    open (filePtr, "+<".$fileName) or die "$appStr: Couldn't open \"$_\" for reading\n";
    binmode(filePtr);

    # Get the size of last image in the file.
    $fileReadSize = (-s $fileName) - $imageOffset;

    printf("\t\tSize of Image 0x%x\n", $fileReadSize) if $debugKeyAppendFlag >= DBGLVL1;
    # Update next image offset
    seek(filePtr, ($imageOffset + HEADER_OFFSET_TO_NEXT_IMG), 0);
    print(filePtr pack("V1", $fileReadSize) );

    close(filePtr);
}

#
# reUpdateChkSum - Takes input filename from caller and image offset.
#                  Recalculates checksum and updates it in the image header.
# inputs: $fileName - # Single/Concatenated image for which checksum needs to be recalculated.
#         $imageOffset - # Offset to image for which checksum needs to be recalculated.
#
sub reUpdateChkSum
{
    my $fileName = @_[0];
    my $imageOffset = @_[1];
    my $buffer;
    my $bytecnt;
    my $checksum = 0;
    my $fileReadSize = 0;
    my $imageSize;

    open (filePtr, "+<".$fileName) or die "$appStr: Couldn't open \"$_\" for reading\n";
    binmode(filePtr);

    # retrieve the image size
    seek(filePtr,$imageOffset + HEADER_OFFSET_TO_IMG_SIZE,0);
    read(filePtr, $buffer, 4);
    $imageSize = unpack("V1",$buffer);

    seek(filePtr,$imageOffset,0);

    # read a word at a time
    while ( (($bytecnt = read(filePtr, $buffer, 4)) == 4)  &&  ($fileReadSize < $imageSize) )
    {
        #
        # Skip checksum field while calculating checksum
        #
        if( $fileReadSize == HEADER_OFFSET_TO_CHECKSUM )
        {
            $buffer = pack("CCCC", 0x00, 0x00, 0x00, 0x00);
        }
        my $thisWord = unpack("V1",$buffer);

        # calculate running checksum
        $checksum += $thisWord;
        if ($checksum >= CHECKSUM_WRAP)
        {
            $checksum = $checksum - CHECKSUM_WRAP;
        }
        $fileReadSize += $bytecnt;
    }

    # Update checksum
    seek(filePtr, ($imageOffset + HEADER_OFFSET_TO_CHECKSUM), 0);
    print(filePtr pack("V1", ($checksum ^ 0xFFFFFFFF) + 1) );
    close(filePtr);
}

#
# appendFile - Appends certain length of second file starting at a given
#              offset to the end of first file.
#
# inputs: $outFileName  - # Output file.
#         $inFileName   - # Input file to append.
#         $inFileOffset - # Offset at which to begin copying (typically 0)
#         $appendLength - # Length of file to append in bytes.
#
sub appendFile
{
    my $outFileName    = @_[0];
    my $inFileName     = @_[1];
    my $inFileOffset   = @_[2];
    my $appendLength   = @_[3]/4;  # convert length param to DWords

    my $buffer;
    my $i;

    open (outFilePtr, ">>".$outFileName) or die "$appStr: Couldn't open file $outFileName for output\n";
    binmode(outFilePtr);

    open (inFilePtr, "<".$inFileName) or die "$appStr: Couldn't open file $inFileName for input\n";
    binmode(inFilePtr);

    seek(outFilePtr, 0, 2);
    seek(inFilePtr, $inFileOffset, 0);

    # read a word at a time and append to outfile
    for ($i = 0; $i < $appendLength; $i++)
    {
        read(inFilePtr, $buffer, 4);
        print(outFilePtr $buffer);
    }

    # We are done with the files so can be closed now.
    close (inFilePtr);
    close (outFilePtr);
}


#
# fileValidation - Performs checksum and operating mode validation on a chained image
#
# inputs: $fileName - File to validate
#
sub fileValidation
{
    my $fileName = @_[0];
    my $callerNum = @_[1];
    my $sbrMode;
    my $mfgMode;

    print "$callerNum: Revalidating whole checksum...\n" if $debugFlag >= DBGLVL2;
    if(calculateChecksum($fileName,0,-s $fileName) == 0)
    {
        print "    Checksum OK.\n" if $debugFlag >= DBGLVL2;
    }
    else
    {
        print "    Checksum Not Zero. Not OK.\n" if $debugFlag >= DBGLVL2;
        die "$appStr: ERROR: $callerNum: Invalid checksum in output file ($fileName)\n";
    }

    print " Validating mode settings...\n" if $debugFlag >= DBGLVL2;
    $sbrMode = fileGetMode($fileName, HEADER_IMAGE_ID_SBR);
    $mfgMode = fileGetMode($fileName, HEADER_IMAGE_ID_MFG);

    if (($sbrMode == MODE_NOT_APPLICABLE)  &&  ($mfgMode == MODE_NOT_APPLICABLE))
    {
        # We give a soft warning because this condition can occur during the
        # chain build process, but shouldn't occur at the final step of the process
        print "    No mode indicators found\n" if $debugFlag >= DBGLVL2;
        if ($noModeWarning == 0)
        {
            printf(STDERR "%s: WARNING: Mode settings in output file are currently incomplete (No Mode)\n",$appStr);
        }
    }
    elsif (($sbrMode == MODE_NOT_APPLICABLE)  ||  ($mfgMode == MODE_NOT_APPLICABLE))
    {
        # We give a soft warning because this condition can occur during the
        # chain build process, but shouldn't occur at the final step of the process
        print "    One mode indicator found\n" if $debugFlag >= DBGLVL2;
        if ($noModeWarning == 0)
        {
            printf(STDERR "%s: WARNING: Mode settings in output file are currently incomplete (One Mode)\n",$appStr);
        }
    }
    elsif (($sbrMode == MODE_INVALID)  ||  ($mfgMode == MODE_INVALID))
    {
        # This should never occur. It likely indicates image corruption, like
        # a non-mfg file chained using the -m mfg option
        print "    Invalid mode(s) in output\n" if $debugFlag >= DBGLVL2;
        if ($noModeWarning == 0)
        {
            printf(STDERR "%s: ERROR: Mode settings are invalid!\n",$appStr);
        }
    }
    elsif (($mfgMode != MODE_DEFAULT)  &&  ($mfgMode != $sbrMode))
    {
        # We give a soft warning because this condition can occur during the
        # proxy process, but shouldn't occur at the final step of the process
        print "    Conflicting modes in output (SBR=$sbrMode MFG=$mfgMode)\n" if $debugFlag >= DBGLVL2;
        if ($noModeWarning == 0)
        {
            printf(STDERR "%s: WARNING: Conflicting mode settings. Image is not yet valid.\n",$appStr);
        }
    }
    else
    {
        print "    Mode OK.\n" if $debugFlag >= DBGLVL2;
    }
}


#
# calculateChecksum - Calculates checksum for certain portion of a file
#
# inputs: $inFileName  -  # Input file for which checksum needs to be calculated.
#         $startOffset -  # Checksum calculation starts here.
#         $length      -  # File length in bytes over which checksum needs to be calculated.
# output: @checksum    -  # Calculated checksum value.
#
sub calculateChecksum
{
    my $inFileName     = @_[0];
    my $startOffset    = @_[1];
    my $length         = @_[2]/4;

    my $buffer;
    my $i;
    my $checksum = 0;

    printf("\t\tcalculateChecksum Input length 0x%x\n", @_[2]) if $debugKeyAppendFlag >= DBGLVL1;
    open (inFilePtr, "<".$inFileName) or die "$appStr: Couldn't open file for input\n";
    binmode(inFilePtr);

    seek(inFilePtr, $startOffset, 0);

    # read a word at a time and calculate checksum
    for ($i = 0; $i < $length; $i++)
    {
        read(inFilePtr, $buffer, 4);

        # convert to little endian (32 bit) word
        my @conv = makeLong(4, $buffer, $_);

        my $thisWord = $conv[4];

        $checksum += $thisWord;
        if ($checksum >= CHECKSUM_WRAP)
        {
            $checksum = $checksum - CHECKSUM_WRAP;
        }
    }

    # We are done with the files so can be closed now.
    close (inFilePtr);

    return ($checksum);
}

#
# addHeader - Takes output filename from caller and adds a custom header to the file.
#             $CustomFwFamilyDword, $CustomOemFamilyDword, $CustomHeaderIdDword
#             $CustomImageIdDword, $CustomImageSpecificDword are taken from command line.
#
# inputs: $fileName       - # Single/Concatenated image for which header needs to be appended.
#         $imageSizeParam - # image size.
#
sub addHeader
{
    my $fileName     = @_[0];
    my $imageSizeParam  = @_[1];
    my $buffer;

    $CustomFwFamilyDword, $CustomOemFamilyDword = getFamilyDword();

    open (outFilePtr, ">>".$fileName) or die "$appStr: Couldn't open file for output\n";
    binmode(outFilePtr);

    # Seek to end of file
    seek(outFilePtr, 0, 2);

    # Write Header Identifier dword (hdr offset 00h)
    my $chainedHeaderDword = pack("V1",$CustomHeaderIdDword);
    print(outFilePtr $chainedHeaderDword);

    printf("\n Header ID = %x", $CustomHeaderIdDword) if $debugFlag >= DBGLVL2;

    # Write Image Identifier dword (hdr offset 04h)
    $chainedHeaderDword = pack("V1",$CustomImageIdDword);
    print(outFilePtr $chainedHeaderDword);

    printf("\n Image ID = %x", $CustomImageIdDword) if $debugFlag >= DBGLVL2;

    # Write IdSpecificData dword (hdr offset 08h)
    $chainedHeaderDword = pack("V1",$CustomImageSpecificDword);
    print(outFilePtr $chainedHeaderDword);

    printf("\n Image Specific Data = %x", $CustomImageSpecificDword) if $debugFlag >= DBGLVL2;

    # Write 8 bytes as LSI reserved. (hdr offsets 0Ch & 10h)
    $chainedHeaderDword = pack("CCCC", 0xFF, 0xFF, 0xFF, 0xFF);
    print(outFilePtr $chainedHeaderDword);
    print(outFilePtr $chainedHeaderDword);

    # Write additional header length as zero. (hdr offset 14h)
    $chainedHeaderDword = pack("CCCC", 0x00, 0xFF, 0xFF, 0xFF);
    print(outFilePtr $chainedHeaderDword);

    # Write checksum as zero. This gets updated later. (hdr offset 18h)
    $chainedHeaderDword = pack("CCCC", 0x00, 0x00, 0x00, 0x00);
    print(outFilePtr $chainedHeaderDword);

    # Contents revision. Set to zero. (hdr offset 1Ch)
    $chainedHeaderDword = pack("CCCC", 0x00, 0x00, 0x00, 0x00);
    print(outFilePtr $chainedHeaderDword);

    # Write Firmware family dword.  (hdr offsets 20h & 22h)
    $chainedHeaderDword = pack("V1",$CustomFwFamilyDword);
    print(outFilePtr $chainedHeaderDword);

    printf("\n Firmware Family Dword = %x", $CustomFwFamilyDword) if $debugFlag >= DBGLVL2;

    # Write OEM family dword. (hdr offsets 24h & 26h)
    $chainedHeaderDword = pack("V1",$CustomOemFamilyDword);
    print(outFilePtr $chainedHeaderDword);

    printf("\n Oem Family Dword = %x", $CustomOemFamilyDword) if $debugFlag >= DBGLVL2;

    # Header flags. Set to zero. (hdr offset 28h)
    $chainedHeaderDword = pack("CCCC", 0x00, 0x00, 0x00, 0x00);
    print(outFilePtr $chainedHeaderDword);

    # Write 4 bytes as LSI reserved. (hdr offset 2Ch)
    $chainedHeaderDword = pack("CCCC", 0xFF, 0xFF, 0xFF, 0xFF);
    print(outFilePtr $chainedHeaderDword);

    # Image size. (hdr offset 30h)
    $chainedHeaderDword = pack("V1", $imageSizeParam);
    print(outFilePtr $chainedHeaderDword);

    # Offset to Content (hdr offset 34h)
    # From base of this header. This is same as header size.
    $chainedHeaderDword = pack("CCCC", HEADER_SIZE, 0x00, 0x00, 0x00);
    print(outFilePtr $chainedHeaderDword);

    # Next image offset. Set to FFs. (hdr offset 38h)
    $chainedHeaderDword = pack("CCCC", 0xFF, 0xFF, 0xFF, 0xFF);
    print(outFilePtr $chainedHeaderDword);

    close (outFilePtr);
}


#
# addSigHeader - Takes output filename from caller and adds a custom header to the end of the file.
#
# inputs: $fileName       - # Single/Concatenated image for which header needs to be appended.
#         $imageSizeParam - # image size.
#         $imageSigId     - # image Signature Id.
#         $IdSpecificData - # image IdSpecificData, valid only for A0.
#
sub addSigHeader
{
    my $outFileName     = @_[0];
    my $imageSizeParam  = @_[1];
    my $imageSigId      = @_[2];
    my $IdSpecificData  = @_[3];

    open (outFilePtr, ">>".$outFileName) or die "$appStr: ERROR: addSigHeader- Couldn't open \"$outFileName\" for append\n";
    binmode(outFilePtr);

    $CustomFwFamilyDword , $CustomOemFamilyDword = getFamilyDword();

    # Seek to end of file
    seek(outFilePtr, 0, 2);

    # Write Header Identifier dword (hdr offset 00h)
    # FF-Reserved-Reserved-01
    # Header type             = FF identifies LSI image.
    # Chained header revision = 0x01.
    my $chainedHeaderDword = pack("CCCC", 0x01, 0x00, 0x00, 0xFF);
    print(outFilePtr $chainedHeaderDword);

    # Write Image Identifier dword (hdr offset 04h)
    # Reserved-Reserved-03-Reserved.
    # Image type = 03 identifies SIG image
    print(outFilePtr pack("V",$imageSigId));

    # IdSpecificData dword (hdr offest 08h)
    $chainedHeaderDword = pack("CCCC", 0xFF, 0xFF, 0xFF, 0xFF);
    if ( $isRevA0 == 0 )
    {
        # 0xFFFFFFFF for non-A0 SIG image
        print(outFilePtr $chainedHeaderDword);
    }
    else
    {
        #for A0, use the passed IdSpecificData depends on 3k or 4k
        print(outFilePtr pack("V",$IdSpecificData));
    }
    # Write 8 bytes as LSI reserved. (hdr offsets 0Ch & 10h)
    print(outFilePtr $chainedHeaderDword);
    print(outFilePtr $chainedHeaderDword);

    # Write additional header length as 0. (hdr offset 14h)
    $chainedHeaderDword = pack("CCCC", 0x00, 0xFF, 0xFF, 0xFF);
    print(outFilePtr $chainedHeaderDword);

    # Write checksum as zero. This gets updated later. (hdr offset 18h)
    $chainedHeaderDword = pack("CCCC", 0x00, 0x00, 0x00, 0x00);
    print(outFilePtr $chainedHeaderDword);

    # Contents revision. Set to zero. (hdr offset 1Ch)
    $chainedHeaderDword = pack("CCCC", 0x00, 0x00, 0x00, 0x00);
    print(outFilePtr $chainedHeaderDword);

    # Firmware family. Set to zero. (hdr offsets 20h & 22h)
    $chainedHeaderDword = pack("V1",$CustomFwFamilyDword);
    print(outFilePtr $chainedHeaderDword);

    # OEM family. Set to zero. (hdr offsets 24h & 26h)
    print(outFilePtr $chainedHeaderDword);

    # Header flags. Set to zero. (hdr offset 28h)
    $chainedHeaderDword = pack("V1",$CustomOemFamilyDword);
    print(outFilePtr $chainedHeaderDword);

    # Write 4 bytes as LSI reserved. (hdr offset 2Ch)
    $chainedHeaderDword = pack("CCCC", 0xFF, 0xFF, 0xFF, 0xFF);
    print(outFilePtr $chainedHeaderDword);

    # Image size. (hdr offset 30h)
    $chainedHeaderDword = pack("V1", $imageSizeParam);
    print(outFilePtr $chainedHeaderDword);

    # Offset to Content (hdr offset 34h)
    # From base of this header. This is same as header size.
    $chainedHeaderDword = pack("CCCC", HEADER_SIZE, 0x00, 0x00, 0x00);
    print(outFilePtr $chainedHeaderDword);

    # Next image offset. Set to FFs. (hdr offset 38h)
    $chainedHeaderDword = pack("CCCC", 0xFF, 0xFF, 0xFF, 0xFF);
    print(outFilePtr $chainedHeaderDword);

    close (outFilePtr);
}


#
# addMfgHeader - Takes output filename from caller and adds a MFG specific header to the file.
#
# inputs: $fileName       - # Single/Concatenated image for which header needs to be appended.
#         $imageSizeParam - # image size.
#
sub addMfgHeader
{
    my $fileName     = @_[0];
    my $imageSizeParam  = @_[1];
    my $buffer;

    $CustomFwFamilyDword , $CustomOemFamilyDword = getFamilyDword();

    open (outFilePtr, ">>".$fileName) or die "$appStr: Couldn't open file for output\n";
    binmode(outFilePtr);

    # Seek to end of file
    seek(outFilePtr, 0, 2);

    # Write Header Identifier dword (hdr offset 00h)
    # FF-Reserved-Reserved-01
    # Header type             = FF identifies LSI image.
    # Chained header revision = 0x01.
    my $chainedHeaderDword = pack("CCCC", 0x01, 0x00, 0x00, 0xFF);
    print(outFilePtr $chainedHeaderDword);

    # Write Image Identifier dword (hdr offset 04h)
    # Reserved-Reserved-00-01.
    # Image type = 01 identifies MFG image
    # Preferred buffer ID for download = 00. Required for in-place use of mfg.
    print(outFilePtr pack("V",HEADER_IMAGE_ID_MFG));

    # IdSpecificData dword (hdr offest 08h)
    # 0x03FCDA7A for Atlas MFG image
    $chainedHeaderDword = pack("CCCC", 0x7A, 0xDA, 0xFC, 0x03);
    print(outFilePtr $chainedHeaderDword);

    # Write 8 bytes as LSI reserved. (hdr offsets 0Ch & 10h)
    $chainedHeaderDword = pack("CCCC", 0xFF, 0xFF, 0xFF, 0xFF);
    print(outFilePtr $chainedHeaderDword);
    print(outFilePtr $chainedHeaderDword);

    # Write additional header length as zero. (hdr offset 14h)
    $chainedHeaderDword = pack("CCCC", 0x00, 0xFF, 0xFF, 0xFF);
    print(outFilePtr $chainedHeaderDword);

    # Write checksum as zero. This gets updated later. (hdr offset 18h)
    $chainedHeaderDword = pack("CCCC", 0x00, 0x00, 0x00, 0x00);
    print(outFilePtr $chainedHeaderDword);

    # Contents revision. Set to zero. (hdr offset 1Ch)
    $chainedHeaderDword = pack("CCCC", 0x00, 0x00, 0x00, 0x00);
    print(outFilePtr $chainedHeaderDword);

    # Firmware family. Set to zero. (hdr offsets 20h & 22h)
    $chainedHeaderDword = pack("V1",$CustomFwFamilyDword);
    print(outFilePtr $chainedHeaderDword);

    # OEM family. Set to zero. (hdr offsets 24h & 26h)
    $chainedHeaderDword = pack("V1",$CustomOemFamilyDword);
    print(outFilePtr $chainedHeaderDword);

    # Header flags. Set to zero. (hdr offset 28h)
    $chainedHeaderDword = pack("CCCC", 0x00, 0x00, 0x00, 0x00);
    print(outFilePtr $chainedHeaderDword);

    # Write 4 bytes as LSI reserved. (hdr offset 2Ch)
    $chainedHeaderDword = pack("CCCC", 0xFF, 0xFF, 0xFF, 0xFF);
    print(outFilePtr $chainedHeaderDword);

    # Image size. (hdr offset 30h)
    $chainedHeaderDword = pack("V1", $imageSizeParam);
    print(outFilePtr $chainedHeaderDword);

    # Offset to Content (hdr offset 34h)
    # From base of this header. This is same as header size.
    $chainedHeaderDword = pack("CCCC", HEADER_SIZE, 0x00, 0x00, 0x00);
    print(outFilePtr $chainedHeaderDword);

    # Next image offset. Set to FFs. (hdr offset 38h)
    $chainedHeaderDword = pack("CCCC", 0xFF, 0xFF, 0xFF, 0xFF);
    print(outFilePtr $chainedHeaderDword);

    close (outFilePtr);
}

#
# addEROMHeader - Takes output filename from caller and adds a EROM specific header to the file.
#
# inputs: $fileName       - # Single/Concatenated image for which header needs to be appended.
#         $imageSizeParam - # image size.
#
sub addEROMHeader
{
    my $fileName     = @_[0];
    my $imageSizeParam  = @_[1];
    my $buffer;

    $CustomFwFamilyDword , $CustomOemFamilyDword = getFamilyDword();

    open (outFilePtr, ">>".$fileName) or die "$appStr: ERROR: addXROMHeader- Couldn't open \"$fileName\" for output\n";
    binmode(outFilePtr);

    # Seek to end of file
    seek(outFilePtr, 0, 2);

    # Write Header Identifier dword (hdr offset 00h)
    # FF-Reserved-Reserved-01
    # Header type             = FF identifies LSI image.
    # Chained header revision = 0x01.
    my $chainedHeaderDword = pack("CCCC", 0x01, 0x00, 0x00, 0xFF);
    print(outFilePtr $chainedHeaderDword);

    # Write Image Identifier dword (hdr offset 04h)
    # Reserved-Reserved-00-01.
    # Image type = 07 identifies EROM image
    # Preferred buffer ID for download = 00. Required for in-place use of mfg.
    print(outFilePtr pack("V",HEADER_IMAGE_ID_EROM));

    # IdSpecificData dword (hdr offest 08h)//0xAB42CF35
    # 0xAA550000 for Atlas EROM image
    $chainedHeaderDword = pack("CCCC", 0x35, 0xCF, 0x42, 0xAB);
    print(outFilePtr $chainedHeaderDword);

    # Write 8 bytes as LSI reserved. (hdr offsets 0Ch & 10h)
    $chainedHeaderDword = pack("CCCC", 0xFF, 0xFF, 0xFF, 0xFF);
    print(outFilePtr $chainedHeaderDword);
    print(outFilePtr $chainedHeaderDword);

    # Write additional header length as zero. (hdr offset 14h)
    $chainedHeaderDword = pack("CCCC", 0x00, 0xFF, 0xFF, 0xFF);
    print(outFilePtr $chainedHeaderDword);

    # Write checksum as zero. This gets updated later. (hdr offset 18h)
    $chainedHeaderDword = pack("CCCC", 0x00, 0x00, 0x00, 0x00);
    print(outFilePtr $chainedHeaderDword);

    # Contents revision. Set to zero. (hdr offset 1Ch)
    $chainedHeaderDword = pack("CCCC", 0x00, 0x00, 0x00, 0x00);
    print(outFilePtr $chainedHeaderDword);

    # Firmware family (hdr offsets 20h & 22h)
    $chainedHeaderDword = pack("V1",$CustomFwFamilyDword);
    print(outFilePtr $chainedHeaderDword);

    # OEM family (hdr offsets 24h & 26h)
    $chainedHeaderDword = pack("V1",$CustomOemFamilyDword);
    print(outFilePtr $chainedHeaderDword);

    # Header flags. Set to zero. (hdr offset 28h)
    $chainedHeaderDword = pack("CCCC", 0x00, 0x00, 0x00, 0x00);
    print(outFilePtr $chainedHeaderDword);

    # Write 4 bytes as LSI reserved. (hdr offset 2Ch)
    $chainedHeaderDword = pack("CCCC", 0xFF, 0xFF, 0xFF, 0xFF);
    print(outFilePtr $chainedHeaderDword);

    # Image size. (hdr offset 30h)
    $chainedHeaderDword = pack("V1", $imageSizeParam);
    print(outFilePtr $chainedHeaderDword);

    # Offset to Content (hdr offset 34h)
    # From base of this header. This is same as header size.
    $chainedHeaderDword = pack("CCCC", HEADER_SIZE, 0x00, 0x00, 0x00);
    print(outFilePtr $chainedHeaderDword);

    # Next image offset. Set to FFs. (hdr offset 38h)
    $chainedHeaderDword = pack("CCCC", 0xFF, 0xFF, 0xFF, 0xFF);
    print(outFilePtr $chainedHeaderDword);

    close (outFilePtr);
}

#
# fileGetMode - Retrieves mode type setting for SBR or MFG images with headers.
#
# inputs: $fileName        - # Single/Concatenated image
#         $imageHeaderType - Must be either HEADER_IMAGE_ID_SBR or HEADER_IMAGE_ID_MFG
#
# Returns:  MODE_BASE_RECOVERY_SW, MODE_BASE_SW, MODE_SMART_SW, MODE_DEFAULT, MODE_NOT_APPLICABLE, MODE_INVALID
#
sub fileGetMode
{
    my $fileName        = @_[0];
    my $imageHeaderType = @_[1];
    my $fileOffset = 0;
    my $done = FALSE;
    my $buffer;
    my $imageId;
    my $retVal;
    my $bytecnt;
    my $pageId;
    my $pageLen;
    my $mode;

    if ( ($imageHeaderType != HEADER_IMAGE_ID_SBR)  &&  ($imageHeaderType != HEADER_IMAGE_ID_MFG) )
    {
        printf(STDERR "%s: ERROR: Invalid imageHeaderType in fileGetMode\n",$appStr);
        $retVal = MODE_INVALID;
        $done = TRUE; # skip the loop below
    }

    open (filePtr, "<".$fileName) or die "$appStr: Couldn't open file for input\n";
    binmode(filePtr);

    while ($done == FALSE)
    {
        $done = TRUE;  # Assume last loop until we learn otherwise
        seek(filePtr, $fileOffset + HEADER_OFFSET_TO_IMG_ID, 0);
        $bytecnt = read(filePtr, $buffer, 4);
        $imageId = unpack("V1",$buffer);

        if ($bytecnt == 0)
        {
            # Image type not found
            $retVal = MODE_NOT_APPLICABLE;
        }
        elsif (($imageId == HEADER_IMAGE_ID_SBR)  &&  ($imageHeaderType == HEADER_IMAGE_ID_SBR))
        {
            seek(filePtr, $fileOffset + HEADER_SIZE + MODE_OFFSET_SBR, 0);
            read(filePtr, $buffer, 1);
            $mode = unpack("C1",$buffer);

            # Operating mode is only bits [1:0] in SBR
            $mode = $mode & 0x3;
            if ($mode == MODE_BASE_RECOVERY_SW)
            {
                print "    SBR img mode value is 0 (base recovery)\n" if $debugFlag >= DBGLVL2;
                $retVal = MODE_BASE_RECOVERY_SW;
            }
            elsif ($mode == MODE_SMART_SW)
            {
                print "    SBR img mode value is 1 (synthetic)\n" if $debugFlag >= DBGLVL2;
                $retVal = MODE_SMART_SW;
            }
            elsif ($mode == MODE_BASE_SW)
            {
                print "    SBR img mode value is 2 (base with FW)\n" if $debugFlag >= DBGLVL2;
                $retVal = MODE_BASE_SW;
            }
            else
            {
                print "    SBR img mode value is invalid\n" if $debugFlag >= DBGLVL2;
                $retVal = MODE_INVALID;
            }
        }
        elsif (($imageId == HEADER_IMAGE_ID_MFG) && ($imageHeaderType == HEADER_IMAGE_ID_MFG))
        {
            # The MFG image starts with a region header
            # The offset to the first page is three bytes in
            $fileOffset += HEADER_SIZE;
            seek(filePtr, $fileOffset + 3, 0);
            read(filePtr, $buffer, 1);
            $pageLen = unpack("C1",$buffer);

            # Find the page with mode info
            do
            {
                $fileOffset += $pageLen;  # Advance to the next page
                $fileOffset += 4;         # Skip the flags (2 bytes) & CRC (2 bytes)
                seek(filePtr, $fileOffset, 0);
                $bytecnt = read(filePtr, $buffer, 2);
                $pageLen = unpack("v1",$buffer);
                $bytecnt = read(filePtr, $buffer, 2);
                $pageId  = unpack("v1",$buffer);
                # printf("    Found mfg page 0x%04X with length 0x%X\n",$pageId,$pageLen) if $debugFlag >= DBGLVL2;
            } while (($bytecnt > 0)  &&  ($pageId != MFG_SWITCH_PAGE_ID)  &&  ($pageLen > 0));

            if ($pageId == MFG_SWITCH_PAGE_ID)
            {
                seek(filePtr, MODE_OFFSET_MFG_PAGE, 1);
                read(filePtr, $buffer, 1);
                $mode = unpack("C1",$buffer);

                # Operating mode is only bits [1:0] in XML
                $mode = $mode & 0x3;

                if ($mode == MODE_BASE_RECOVERY_SW || $mode == MODE_BASE_SW ||  $mode==MODE_SMART_SW  ||  $mode==MODE_DEFAULT)
                {
                    $retVal = $mode;
                    print "    Mfg img mode value is $mode " if $debugFlag >= DBGLVL2;
                    if ($mode == MODE_BASE_RECOVERY_SW)
                    {
                        print "(base recovery)\n" if $debugFlag >= DBGLVL2;
                    }
                    elsif ($mode == MODE_BASE_SW)
                    {
                        print "(base with FW)\n" if $debugFlag >= DBGLVL2;
                    }
                    elsif ($mode == MODE_SMART_SW)
                    {
                        print "(synthetic)\n" if $debugFlag >= DBGLVL2;
                    }
                    else
                    {
                        print "(default 'don't care')\n" if $debugFlag >= DBGLVL2;
                    }
                }
                else
                {
                    printf(STDERR "%s: WARNING: Invalid mode ID found in Mfg image\n",$appStr);
                    $retVal = MODE_INVALID;
                }
            }
            else
            {
                printf(STDERR "%s: WARNING: No <pagePcieSwitch> found in Mfg image\n",$appStr);
                $retVal = MODE_INVALID;
            }
        }
        else
        {
            $done = FALSE;
            # Perl doesn't like having the same file open twice, so close it
            # now before finding the next image offset then reopen it later
            close(filePtr);

            # Find the offset of the next image to check
            $fileOffset = findNextImageOffset( $fileName, $fileOffset );
            if ($fileOffset == 0)
            {
                # that was the last image
                $retVal = MODE_NOT_APPLICABLE;
                $done = TRUE;
            }
            open (filePtr, "<".$fileName) or die "$appStr: Couldn't open file for input\n";
            binmode(filePtr);
        }
    }

    close(filePtr);
    return $retVal;
}


#
# addKey - Takes output filename from caller and appends the given public key
#
# inputs: $fileName     - # Output filename
#         $keyFile      - # filename containing private key (generated by openssl)
#
sub addKey
{
    my $outFileName     = @_[0];
    my $keyFileName     = @_[1];

    my @keyTxt;		# Multi-Line
    my $line;
    my @keyBytes;	# Multi-Line
    my $msb;
    my $binVal;

    # get the public key in hex ( format will be: )
    # Public-Key: (2048 bit)
    # Modulus:
    #     00:b5:7b:9c:eb:29:1d:95:16:c5:ae:d1:25:7a:39:
    #     f4:2c:55:bc:7d:b8:26:7a:d2:f0:54:ce:af:3d:4a:
    #     ...
    #     c6:18:df:0e:15:d6:ff:17:94:70:0f:e0:f7:9c:bd:
    #     89:2b:39:c0:85:96:42:d5:25:6b:fb:59:14:d0:d8:
    #     e4:23
    # Exponent: 65537 (0x10001)
    #
    @keyTxt = `$openSSL  rsa -pubin -text -noout  -in $keyFileName`;
    # scan to the "Modulus:" line
    while ( $keyTxt[0] !~ /^Modulus/ ) {
        shift @keyTxt;
    }
    shift @keyTxt;  # remove Modulus line
    printf("keyTxt: %s\n", @keyTxt) if $debugKeyFlag  >= DBGLVL2;

    # grab all the bytes up until the "Exponent:" line
    while ( $keyTxt[0] !~ /^Exponent/ ) {
        $line = shift @keyTxt;
        chomp $line;
        $line =~ s/^\s+//;
        printf("keyLine: %s\n", $line) if $debugKeyFlag >= DBGLVL2;
        # remove ":" from between hex values
        push( @keyBytes, split(':', $line) );
    }

    # throw away the leading 00's.
    if ( $keyBytes[0] == "00" ) {
       shift @keyBytes;
    }
    printf("keyBytes: %s\n", @keyBytes) if $debugKeyFlag >= DBGLVL2;

    open (outFilePtr, ">>".$outFileName) or die "$appStr: ERROR: addKey-Couldn't open \"$outFileName\" for append\n";
    binmode(outFilePtr);

    # concatenate the binary value to outputFile
    while ( @keyBytes ) {
          $msb = shift @keyBytes;
          printf("%s ", $msb) if $debugKeyMatchFlag >= DBGLVL2;
          $binVal = hex($msb);
          print(outFilePtr pack('C', $binVal) );
    }

    close(outFilePtr);
}


#
# addPublicKey - Takes output filename from caller and appends the given public key
#
# inputs: $fileName     - # Output filename
#         $keyFile      - # filename containing the public key
#
sub addPublicKey
{
    my $outFileName     = @_[0];
    my $keyFileName     = @_[1];

    my @keyTxt;		# Multi-Line
    my $line;
    my @keyBytes;	# Multi-Line
    my $msb;
    my $binVal;
    my @fileContents;

    open( FILE, $keyFileName );

    while (<FILE>)
    {
        $_ =~ s/<pre>//;	# strip out 'pre' amble
        $_ =~ s#</pre>##;
        push @fileContents, $_;
    }

    close FILE;

    print @fileContents if $debugKeyFlag >= DBGLVL2;

    my $child = open( FILE, "|-" );

    if ($child)
    {
        # The parent thread sends the contents to the child
        print FILE @fileContents;
        close FILE;
        exit;           # Parent exit and let child continue to run
    }
    else
    {
        # child thread executes openssl and output capture
        @keyTxt = readpipe "$openSSL rsa -pubin -text -noout";

        close FILE;	# Child closes FILE
    }

    print @keyTxt if $debugKeyFlag >= DBGLVL2;
    # get the public key in hex ( format will be: )
    # Public-Key: (2048 bit)
    # Modulus:
    #     00:b5:7b:9c:eb:29:1d:95:16:c5:ae:d1:25:7a:39:
    #     f4:2c:55:bc:7d:b8:26:7a:d2:f0:54:ce:af:3d:4a:
    #     ...
    #     c6:18:df:0e:15:d6:ff:17:94:70:0f:e0:f7:9c:bd:
    #     89:2b:39:c0:85:96:42:d5:25:6b:fb:59:14:d0:d8:
    #     e4:23
    # Exponent: 65537 (0x10001)
    #
    # scan to the "Modulus:" line
    while ( $keyTxt[0] !~ /^Modulus/ ) {
        shift @keyTxt;
    }
    shift @keyTxt;  # remove Modulus line
    printf("keyTxt: %s\n", @keyTxt) if $debugKeyFlag >= DBGLVL2;

    # grab all the bytes up until the "Exponent:" line
    while ( $keyTxt[0] !~ /^Exponent/ ) {
        $line = shift @keyTxt;
        chomp $line;
        $line =~ s/^\s+//;
        printf("keyLine: %s\n", $line) if $debugKeyFlag >= DBGLVL2;
        # remove ":" from between hex values
        push( @keyBytes, split(':', $line) );
    }

    # throw away the leading 00's.
    if ( $keyBytes[0] == "00" ) {
       shift @keyBytes;
    }
    printf("keyBytes: %s\n", @keyBytes) if $debugKeyFlag >= DBGLVL2;

    open (outFilePtr, ">>".$outFileName) or die "$appStr: ERROR: addPublicKey-Couldn't open \"$outFileName\" for append\n";
    binmode(outFilePtr);

    # concatenate the binary value to outputFile
    while ( @keyBytes ) {
          $msb = shift @keyBytes;
          printf("%s ", $msb) if $debugKeyMatchFlag >= DBGLVL2;
          $binVal = hex($msb);
          print(outFilePtr pack('C', $binVal) );
    }

    close(outFilePtr);
}

sub getKeySizeFromPublicFile
{
    my @keyTxt;		# Multi-Line
    # get the public key in hex ( format will be: )
    # Public-Key: (3K/4K)
    # Modulus:
    #     00:b5:7b:9c:eb:29:1d:95:16:c5:ae:d1:25:7a:39:
    #     f4:2c:55:bc:7d:b8:26:7a:d2:f0:54:ce:af:3d:4a:
    #     ...
    #     c6:18:df:0e:15:d6:ff:17:94:70:0f:e0:f7:9c:bd:
    #     89:2b:39:c0:85:96:42:d5:25:6b:fb:59:14:d0:d8:
    #     e4:23
    # Exponent: 65537 (0x10001)

    @keyTxt = `openssl  rsa -pubin -text -noout  -in $_[0]`;
    # scan to the "Public-Key:" line
    while ( $keyTxt[0] !~ /Public-Key:/ ) {
        shift @keyTxt;
    }
    $keyTxt[0] =~ /\((\d+)(.*)/;
    return $1;
}
#
# getKeySIze - Gets a public key file array   and returns number of 3k and 4k key size files
#[0] - nubmer of files containing 3k key
#[1] - nubmer of files containing 4k key
#
# inputs: $keyFileArray      - # Array containing public key file names.
#
sub getKeySizes
{
    my @keyFileNames     = @_[0];
    my $keySize;
    my @keySizes;	# Multi-Line

    for (my $k = 0; $k < $numKeys; $k++)
    {
        $keySize = getKeySizeFromPublicFile($privateKeyFile[$k]);
        if ($keySize == 3072)
        {
            $keySizes[0]++;
        }
        elsif ( $keySize == 4096)
        {
            $keySizes[1]++;
        }
        else
        {
            printf("Invalid key size 0x%x\n", $1);
        }
    }
    return @keySizes;
}

#
# addKeyUpdateBlock - Take output filename from caller and add a KeyUpdate header to end of file.
#
# inputs: $outFileName    - # Single/Concatenated image for which header needs to be appended.
#         $imageSizeParam - # size of image to be appended.
#
sub addKeyUpdateBlock
{
    my $lastImageOffset;
    my $prevFileSize = (-s $outFileName);
    printf("\t11. Adding Key Update Block to '%s'\n", $outFileName);

    # This could be single image with header or could be a concatenated image.
    # We need to find last image, update its next image offset.
    print("\t12. Finding last image\n");

    $lastImageOffset = findLastImageOffset($outFileName);
    print("\t13. Last image offset = ", $lastImageOffset);
    if ($lastImageOffset == 0x00000000)
    {
        # Single image. (Firmware image for example.)
        print("  (Single Image)\n");
    }
    else
    {
        # This is already a concatenated image.
        print("  (Concatenated Image)\n");
    }

    # Update last image's next image offset from all Fs or all 0s to valid next image offset
    printf("\t14. Updating next image offset (lastImageOffset = %7d (0x%05X))\n", $lastImageOffset, $lastImageOffset);
    reUpdateNextImgOffset($outFileName,$lastImageOffset);
    $prevFileSize = (-s $outFileName);

    # Since last image's header got changed, reupdate last image's checksum
    print("\t15. Updating checksum\n");
    reUpdateChkSum($outFileName,$lastImageOffset);

    my $digestFileName;
    my $digestFileBase;
    my @outFileSplit = split('/', $outFileName);
    my $outFileBase = $outFileSplit[ $#outFileSplit ];  # Get name of file (no path)
    my $sigOutFileName;
    my @keyFileSplit;
    my $keyFile;
    my @keyIdSplit;
    my $keyId;
    my $publicKeyFile;
    my $binKeyFile;
    my $useHsm;

    # Directory path for HSM sign tool to use
    my @outPathFile = split('/', $outFileName);
    pop(@outPathFile);				# Remove last element of Path (FileName)
    my @outPath = join("/", @outPathFile);	# Form output Dir
    printf("\t addKeyUpdateBlock outPath '%s'\n", @outPath);

    my $keySpace;
    if ($multiSignFlag)
    {
        $keySpace = $numKeys * 256 * $numKeys;
    }
    else
    {
        $keySpace = $numKeys * 256;
    }
    addSigHeader($outFileName, HEADER_SIZE + $keySpace, HEADER_IMAGE_ID_KEYUPDATE);

    for (my $k = 0; $k < $numKeys; $k++)
    {
        printf("\t\t- processing UpdateBlock #%d '%s'\n", $k, $privateKeyFile[$k]);

        @keyFileSplit = split('/', $privateKeyFile[$k]);
        $keyFile = $keyFileSplit[ $#keyFileSplit ];	# FileName (wo/ path)
        @keyIdSplit = split('\.', $keyFile);
        $keyId = $keyIdSplit[0];			# FileName (wo/ extension)

        $useHsm = 1;			# Default to use HSM signing
        $_ = substr($keyId, 0, 5);
        $useHsm = 0 if /vp_pr/;		# use local test Private keys

        if (1 == $useHsm)
        {
            $publicKeyFile = "@{outPath}/${hsmDir}/${keyId}.pem";	# generated by 'signing' FW
            printf("\t\t    Using Public key from '%s'\n", $publicKeyFile);
            $binKeyFile = "@{outPath}/${hsmDir}/${keyId}.bin";		# binary of Public Key
            $digestFileBase = "${keyId}_dig.bin";			# Must NOT contain path!
            $digestFileName = "@{outPath}/${hsmDir}/${digestFileBase}";
            $sigOutFileName = "@{outPath}/${hsmDir}/${keyId}_dig.signed.bin";
            unlink $sigOutFileName;        # delete previous signature

            # store Public Key in file for signing
            unlink $binKeyFile;
            addPublicKey($binKeyFile, $publicKeyFile);
            # Hash the Public Key
            `$openSSL dgst -sha256 -binary -out $digestFileName $binKeyFile`;

            if ($multiSignFlag)
            {
                signUpdateKey($digestFileName, $sigOutFileName)
            }
            else
            {

                print  "cd @{outPath}/${hsmDir} ; pwd ; $hsmSign -pubKeyId $keyId -fname $digestFileBase -tmpDir $tmpDir\n";
                # Sign the Hashed Public Key
                if ($debugKeyHsmFlag >= DBGLVL1)
                {
                    system("cd @{outPath}/${hsmDir} ; pwd ; $hsmSign -pubKeyId $keyId -fname $digestFileBase -tmpDir $tmpDir -debug");
                }
                else
                {
                    system("cd @{outPath}/${hsmDir} ; $hsmSign -pubKeyId $keyId -fname $digestFileBase -tmpDir $tmpDir &> ${keyId}.log");
                }

                #Copy files back to current directory for further access
                system("cp $tmpDir/* .");
            }
        }
        else
        {
            printf("\t\t    Generating Public key from '%s'\n", $privateKeyFile[$k]);
            $publicKeyFile = "${privateKeyFile[$k]}_pub.bin";
            $digestFileName = "${publicKeyFile}_dig.bin";
            $sigOutFileName = "${publicKeyFile}_dig_signed.bin";
            unlink $sigOutFileName;        # delete previous signature

            # Convert Private Key to Public and store in file
            unlink $publicKeyFile;
            addKey($publicKeyFile, $privateKeyFile[$k]);
            # Hash the Public Key
            `$openSSL dgst -sha256 -binary -out $digestFileName $publicKeyFile`;

            if ($multiSignFlag)
            {
                signUpdateKey($digestFileName, $sigOutFileName)
            }
            else
            {
                # Sign the Hashed Public Key
                `$openSSL pkeyutl -sign -in $digestFileName -inkey $privateKeyFile[$k] -out $sigOutFileName -pkeyopt rsa_padding_mode:pkcs1`;
            }
        }

        if (0 == $multiSignFlag)
        {
            printf("\t16-%d. Adding NewKey Hash (%s), Size:0x%x (%d)\n", $k, $sigOutFileName, (-s $sigOutFileName), (-s $sigOutFileName));
            appendFile($outFileName, $sigOutFileName, 0, ((-s $sigOutFileName) - 0));
        }
    }

    $lastImageOffset = findLastImageOffset($outFileName);
    # do Not Update Offset to Next Image , this is The Last Image
    printf("\t17. next image offset (lastImageOffset = %7d (0x%05X))\n", $lastImageOffset, $lastImageOffset);

    # Update checksum after appending public key signature
    print("\t18. Updating checksum\n");
    reUpdateChkSum($outFileName,$lastImageOffset);
    ## KF Debug fileValidation($outFileName, 66);
    printf("\t19. Done adding Key Update Block to '%s'\n", $outFileName);
}


#
# signUpdateKey - Take digest file from caller, sign with All Keys, (each result will be in sigOut File)
#                       append each Signature to outFileName.
#
# inputs: $digestFile    - digest File to be signed.
#         $sigOutFile    - sig File to contain signature.
# global: $outFileName    - output File to append to
#         $privateKeyFile - Keys used for signing
#         $hsmDir         - Dir to use for HSM signing
#
sub signUpdateKey
{
    my $digestFile = @_[0];
    my $sigOutFile = @_[1];

    my @keyFileSplit;
    my $keyFile;
    my @keyIdSplit;
    my $keyId;
    my $useHsm;

    # Directory path for HSM sign tool to use
    my @outPathFile = split('/', $outFileName);
    pop(@outPathFile);                          # Remove last element of Path (FileName)
    my @outPath = join("/", @outPathFile);      # Form output Dir
    printf("\t signUpdateKey outPath '%s'\n", @outPath);

    printf("\t\t signing '%s'\n", $digestFile);

    # determine if file to sign is HSM or private, create dir access as needed
    my @digestFileSplit = split('/', $digestFile);
    my $digestFileBase = $digestFileSplit[ $#digestFileSplit ];     # FileName (wo/ path)
    my @digestIdSplit = split('\.', $digestFileBase);
    my $digestId = $digestIdSplit[0];                        # FileName (wo/ extension)
    my $hsmDigestFile;
    my $hsmSigFile;
    my $sslSigFile = $sigOutFile;

    my $digestIsHsm = 1;                    # Default HSM to sign
    $_ = substr($digestId, 0, 5);
    $digestIsHsm = 0 if /vp_pr/;         # sign local test Private keys

    {
        # For HSM- Form file names of File to Sign & its signed result
        # HSM takes only '\' for path seperator ! & outputs to a 'fixed' subdirectory & filename !
        @keyFileSplit = split('/', $privateKeyFile[0]);
        $keyFile = $keyFileSplit[ $#keyFileSplit ];     # FileName (wo/ path)
        @keyIdSplit = split('\.', $keyFile);
        $keyId = $keyIdSplit[0];                        # FileName (wo/ extension)
        $hsmDigestFile = "${digestId}.bin";            # file to sign
        $hsmSigFile = "@{outPath}/${hsmDir}/${digestId}.signed.bin";       # signed file produced by HSM
    }

    for (my $k = 0; $k < $numKeys; $k++)
    {
        printf("\t\t\t with #%d '%s'\n", $k, $privateKeyFile[$k]);

        @keyFileSplit = split('/', $privateKeyFile[$k]);
        $keyFile = $keyFileSplit[ $#keyFileSplit ];     # FileName (wo/ path)
        @keyIdSplit = split('\.', $keyFile);
        $keyId = $keyIdSplit[0];                        # FileName (wo/ extension)

        $useHsm = 1;                    # Default to use HSM signing
        $_ = substr($keyId, 0, 5);
        $useHsm = 0 if /vp_pr/;         # use local test Private keys

        if (1 == $useHsm)
        {
            if ($digestIsHsm)
            {
                # file is already in dir where Hsm can find it
            }
            else
            {
                # copy digest of privatekey file to hsmDir for hsmSign to find
                print( "\t\t\t cp $digestFile @{outPath}/${hsmDir}/${hsmDigestFile}\n" );
                system("cp $digestFile @{outPath}/${hsmDir}/${hsmDigestFile}");
            }

            unlink $hsmSigFile;        # delete previous signature

            # Hash of Public Key already in digestFile for signing

            print  "\t\t\t cd @{outPath}/${hsmDir} ; pwd ; $hsmSign -pubKeyId $keyId -fname $hsmDigestFile -tmpDir $tmpDir\n";
            # Sign the Hashed Public Key
            if ($debugKeyHsmFlag >= DBGLVL1)
            {
               system("cd @{outPath}/${hsmDir} ; pwd ; $hsmSign -pubKeyId $keyId -fname $hsmDigestFile -tmpDir $tmpDir -debug");
            }
            else
            {
               system("cd @{outPath}/${hsmDir} ; $hsmSign -pubKeyId $keyId -fname $hsmDigestFile -tmpDir $tmpDir &> ${keyId}.log");
            }

            #Copy files back to current directory for further access
            system("cp $tmpDir/* .");

            $sigOutFile = $hsmSigFile;
        }
        else
        {
            unlink $sslSigFile;        # delete previous signature
            print ( "\t\t\t $openSSL  sign $digestFile with $privateKeyFile[$k] -> $sslSigFile\n" );
            # Sign the Hashed Public Key
            `$openSSL pkeyutl -sign -in $digestFile -inkey $privateKeyFile[$k] -out $sslSigFile -pkeyopt rsa_padding_mode:pkcs1`;
            $sigOutFile = $sslSigFile;
        }

        printf("\t\t\t\t Adding Hash%d of NewKey (%s), Size:0x%x (%d)\n", $k, $sigOutFile, (-s $sigOutFile), (-s $sigOutFile));
        appendFile($outFileName, $sigOutFile, 0, (-s $sigOutFile));
    }
}


#
# addSigDesc - Takes output filename from caller and adds the signature descriptor
#
# inputs: $fileName 	  - # Output filename
#         $KeySize        - # Key size in bytes
#
#
sub addSigDesc
{
    my $outFileName     = @_[0];
    my $KeySize      = @_[1];
    my $chainedHeaderDword;
    my $hashImageType = 3;
    my $hashAlgorithm = 0x62;
    my $encryptionAlgorithm;

    if ($KeySize == 384) {
        $encryptionAlgorithm = 6;
    }
    if ($KeySize == 512) {
        $encryptionAlgorithm = 5;
    }

    # The descriptor is 8 bytes
    # Byte 0 is the Hash Image Type (03)
    # Byte 1 is the Hash Algorithm (SHA3-512, 0x62)
    # Byte 2 is the EncryptionAlgorithm (RSA-3072 or RSA-4096, 6, or 5)
    # Bytes 3 - 7 are reserved.
    # the pack operation begins with the low byte
    $chainedHeaderDword = pack("CCCC", $hashImageType, $hashAlgorithm, $encryptionAlgorithm, 0);

    open (outFilePtr, ">>".$outFileName) or die "Couldn't open file for output\n";
    binmode(outFilePtr);

    print(outFilePtr $chainedHeaderDword);
    $chainedHeaderDword = pack("CCCC", 0, 0, 0, 0);;
    print(outFilePtr $chainedHeaderDword);
    close(outFilePtr);

}
