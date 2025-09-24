#!/usr/bin/perl
###########################################################################
#                                                                         #
#  (c) 2017-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    #
#  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   #
#                                                                         #
###########################################################################
#
#           Name:  custom_image.pl
#          Title:  Customizes SBR and Mfg images in a firmware file
#     Programmer:  Bradley Perry
#  Creation Date:  August 21, 2017
#
#   *** NOTE ****
#   custom_image.pl is no longer officially supported to cusomize and sign
#   Atlas2 firmware images. Any existing use of this script will be deprecated.
#   Use Xtools (g4XFwUtil and g4XMfg) for firmware image customization and
#   signing requirements.
#
#   Version History
#   ---------------
#
#   Date      Who   Description
#   --------  ---   -------------------------------------------------------
#   08/14/24  VP    DCSG01768751: Enhance error handling from perl subprocess invocations
#   03/15/24  SS    DCSG01677391: CSET of DCSG01677072: Do not use pwd as temp
#                                 directory for secureSignBin
#   11/29/22  JA    DCSG01335158: Add signing support for SMM supported FW composite image
#   11/23/22  KD    DCSG01365014: Updated help text for signing with multiple keys
#   09/29/22  GS    DCSG01330319: CSET of DCSG01328366: Update the number of keys to 5 for SBR expansion
#   07/28/22  KB    DCSG01277445: Update help text for key update operation
#   07/12/22  SS    DCSG01263653: Update pem file name as per secureSignBin utility
#   06/06/22  GH    DCSG01233605: Correct DSCGxxx in help texts
#   06/06/22  GH    DCSG01231252: Fix error handling of incorrect input e.g. "-d"
#   06/02/22  SR    DCSG01221569: Remove the limitation of input keys count
#   05/26/22  GH    DCSG01221636: query and update tool/util filepath, etc.
#   05/16/22  KD    DCSG01214166: Fix script launch failure problem
#   05/08/22  SR    DCSG01207158: Auto download public key file(PEM)and validate.
#   04/21/22  SR    DCSG01190371: Search public key files only in current folder.
#   04/27/22  VP    DCSG01191792: Create intermediate dir(s) in output path
#   04/20/22  AD    DCSG01185995: Fix the keycount display
#   04/19/22  KB    DCSG01189068: Add argument validation for chip revision
#   04/11/22  SR    DCSG01164496: check for valid public key update file
#   04/01/22  ASV   DCSG01177096: Enable config page signing
#   03/25/22  KD    DCSG01164496: Updated help text for signing with multiple keys
#   03/22/22  CA    DCSG01164533: Corrected signed key array empty checking.
#   03/09/22  CA    DCSG01149840: Added support for signing with multiple keys and
#                                 fixed keyupdate logic
#   03/02/22  CA    DCSG01149870: g4xfwutil needs fw sbr table for both A0 and B0
#   01/21/22  PS    DCSG01083434: Update file names starting with pci4 to pci
#   12/07/21  CA    DCSG01088790: Take care of adjusting bootaddr when no signing is needed.
#   11/05/21  CA    DCSG00981197: Add support for signing using new g4xfwutil
#   08/12/21  VP    DCSG01008998: Remove quoting strings to work with older Perl
#   07/22/21  VP    DCSG01000645: Expand PATH search to all execution shells
#   06/21/21  VP    DCSG00985067: Enhance command line usage description
#   06/10/21  VP    DCSG00952542: Replace sbriamge.pl with g4Xmfg for XML SBRs
#   05/20/21  CA    DCSG00966354: Added sbr signing support for Atlas2 B0.
#   12/17/20  VP    DCSG00332784: Save the updated SBR for direct programming
#   02/28/20  HS    PEXSW-1621: Updated findFile to support cygwin env
#   10/23/19  KF    PEXSW-1477: remove extra chomp
#   08/26/19  PU    PEXSW-1385: Corrected Xtool usage based on architecture
#   08/18/19  KF    PEXSW-1363 Update usage of xFwUtil for signing image
#   03/28/19  KF    PEXSW-784: allow Signing & adding KeyUpdate block w/-U
#   03/18/19  KF    PEXSW-989: Don't prepend path to .exe if not found
#   03/14/19  KF    PEXSW-984: Allow Windows exe's in local dir (and path)
#   03/12/19  KF    PEXSW-787: Make cygwin aware & display error msgs
#   06/22/18  PU    PEXSW-250: Replace g3Xmfg to use g4Xmfg
#   09/13/17  BP    SCGCQ01449235: Change image ID value
#   08/21/17  BP    SCGCQ01415057: Initial version
#
# Description
# ------------
#   Perl script for customizing an existing firmware (.fw) file with
#   different Mfg and/or SBR images. This script invokes romimage.pl
#   and sbrimage.pl for the bulk of its functionality, offering a
#   simplified, streamlined approach for end users to customize their
#   firmware.
#
#   The tool depends on the below external utilities and make sure they
#   can be found in your system PATH.
#   - g4Xmfg and g4Xfwutil
#   - cp, dd and xxd (Linux utilities. Can be obtained via Cygwin in Windows)
#
############################################################################

use strict;
use Cwd 'abs_path';
use File::Basename;

# Constants
use constant  # Debug levels
{
   DBGLVL1    => 1,
   DBGLVL2    => 2
};
use constant
{
    FALSE => 0,
    TRUE  => 1
};
use constant ERROR_STR  => "ErrorStr";
use constant ROM_SCRIPT => "romimage.pl";

my $suffix=".exe";
my $arch="";
my $nulldev="NUL";
my $sep="\\\\";
print "OS: ", $^O, "\n";
if ( ($^O eq "msys") || ($^O eq "MSWin32") || ($^O eq "cygwin") )
{
    my $altarch="";
    $arch =  $ENV{'PROCESSOR_ARCHITECTURE'};
    $altarch = $ENV{'PROCESSOR_ARCHITEW6432'};
    if ( ($arch eq "AMD64") || ($altarch eq "AMD64") )
    {
        $suffix="_x64.exe";
    }

    if ($^O eq "cygwin")
    {
        $sep="/";
        $nulldev="/dev/null";
    }
}
elsif ( $^O eq "linux" )
{
    $nulldev="/dev/null";
    $sep="/";
    $arch=`uname -m`;
    chomp $arch;
    $suffix=".$arch";
}

my $appStr = "custom_image.pl";  # This script name, used for error output

# Globals for command line options
my $inFilename  = "";  # Input chained image (e.g., pcifw.fw)
my $outFilename = "";  # Output chained image
my $sbrFilename = "";  # SBR input file, if -s specified (e.g., pciSBREval.txt)
my $gRevA0      = 0;   # Is chip Rev A0?
my $mfgFilename = "";  # Mfg input file, if -m specified (e.g., pciMfgEval.xml)
my $xsdFilename = "";  # XSD input file, if -x specified (e.g., pciMfg.xsd)
my $xsdSbrFilename = "pciSbr.xsd";  # Schema definition for SBR
my $debugStr    = "";  # Exact -d option specified (e.g., "-d2")
my $debugFlag   = 0;
my @signKeys    = ();  # Keys to use for signing
my $pubKeyFile  = "";  # Public Key File for KeyUpdate Block
# End of globals for command line options

print ("Running in '$^O' environment\n") ;#if $debugFlag >= DBGLVL2;

my $openSSL     = "openssl";
my $HSM_SIGN    = "secureSignBin.exe";

# XFW Utility Tool
my $XFW_TOOL    =  "g4Xfwutil";       # tool to append Signed & KeyUpdate blocks
$XFW_TOOL      .= "$suffix";          # Adjust tool name per architecture
printf("FW Util Tool : $XFW_TOOL\n") ;#if $debugFlag >= DBGLVL2;

# XMFG Tool
my $XMFG_TOOL      =  "g4Xmfg";
$XMFG_TOOL        .= "$suffix";          # Adjust tool name per architecture
printf("XMFG Tool : $XMFG_TOOL\n");# if $debugFlag >= DBGLVL2;

# DD Tool
my $DD_TOOL     = "dd";
printf("DD Tool : $DD_TOOL\n");

# Copy Tool
my $COPY_TOOL   = "cp";
printf("Copy Tool : $COPY_TOOL\n");

# Temporary directory for secureSignBin
# Do not use pwd as tmpDir as secureSignBin would clean it up
my $tmpDir = "securesigntmp";
printf("Temp directory for signing : $tmpDir\n");

# Init util/tool used in cmd; filepath to be updated in checkSupportFiles()
my $xmfgTool  = $XMFG_TOOL;
my $romScript = ROM_SCRIPT;
my $hsmSign	  = $HSM_SIGN;
my $xfwUtil	  = $XFW_TOOL;

my @Help = (
  "",
  "********************************** NOTE ********************************",
  "   custom_image.pl is in DEPRECATED mode.",
  "   It is no longer officially supported to cusomize and sign",
  "   Atlas2 firmware images.",
  "   Use Xtools (g4XFwUtil and g4XMfg) for firmware image customization and",
  "   signing requirements.",
  "************************************************************************",
  "Usage:",
  "perl $appStr [-d[1|2]] [-rev <1|0>] <firmwareSourceFile> [-s <sbrFile>]",
  "                     [-m <mfgFile> -x <mfgXsdFile>] -o <outputFile>",
  "                     [-k <num keys> <keyId1 <keyId2 ...>] [-U <publicKeyId>]",
  "",
  "  -d[1|2]  Turn on debug messages",
  "      -d or -d1 will print a few extra messages",
  "      -d2 will turn on maximum verbose debug messages",
  "  -rev  <1|0> Chip Rev 1=A0, 0=B0 (default)",
  "  <firmwareSourceFile>  specifies the input firmware (.fw) file",
  "  -s  <sbrFile> specifies the input SBR source (.xml) file",
  "  -m  <mfgFile> specifies the input mfg image source (.xml) file",
  "  -x  <mfgXsdFile> specifies the XML Schema (.xsd) file",
  "  -o  <outputFile> specifies the output firmware (.fw) file",
  "  -k  <num keys> <keyId0> <keyId1> specifies number of Keys and the key id filename",
  "      to use in signing",
  "  -U  <publicKeyId> Public Key Id for Key Update block",
  "   Note:",
  "   1. When -U option is passed, the concatenated firmware is signed with",
  "      new publicKeyId along with the keys passed in -k option",
  "   2. All the keys used in custom_image.pl should be Broadcom internal keys",
  "Example:",
  "For B0",
  "  perl $appStr pcifw.fw -rev 0 -s pciSBREval.xml -m pciMfgEval.xml
                       -x pciMfg.xsd -o customFw.fw -k 1 DCSGxxx",
  "  perl $appStr -rev 0 pcifw.fw -k 1 DCSGxxx -o signedFw.fw",
    "  perl $appStr -rev 0 pcifw.fw -k 1 DCSGxxx -U DCSGxxx -o bridgeFw.fw",
  "For A0",
  "  perl $appStr pcifw.fw -rev 1 -s pciSBREval.xml -m pciMfgEval.xml
                       -x pciMfg.xsd -o customFw.fw -k 1 DCSGxxx",
  "  perl $appStr -rev 1 pcifw.fw -k 1 DCSGxxx -o signedFw.fw",
    "  perl $appStr -rev 1 pcifw.fw -k 1 DCSGxxx -U DCSGxxx -o bridgeFw.fw",
  "" );

{
    # start the program (emulate "c" structure)
    main(@ARGV);

    # Normal exit
    exit 0;
}

sub main (\@)
{
    my $argc = $#_;
    my @argv = @_;

    # Print help if no arguments supplied
    if ($argc == -1)
    {
       printHelp(); # This sub does not return
    }
    # Parse command line options and set globals
    else
    {
        my $success = TRUE; # Proceed until a failure occurs
        my $imgName;
        my $result;

        parseCommandLineOptions(@_); # This only returns if successful
        $imgName = $inFilename;

        if (checkSupportFiles() == TRUE)
        {
            if ($sbrFilename ne ""  &&  $success == TRUE) # if -s option specified
            {
                $result = processSbrImage( $imgName );
                if ($result eq ERROR_STR)
                {
                    $success = FALSE;
                }
                else
                {
                    $imgName = $result;
                }
            }
            if ($mfgFilename ne ""  &&  $success == TRUE) # if -m option specified
            {
                $result = processMfgImage( $imgName );
                if ($result eq ERROR_STR)
                {
                    $success = FALSE;
                }
                else
                {
                    # Delete temporary intermediate file
                    if ($imgName ne $inFilename)
                    {
                        unlink($imgName);
                    }
                    $imgName = $result;
                }
            }

            if ($success == TRUE)
            {
                my $newImgFile = $imgName;
                # if specified, sign & append KeyUpdate Block
                if ( @signKeys != 0 )
                {
                    if ("" ne $pubKeyFile)
                    {
                        print "Adding KeyUpdate Block to '$newImgFile' using $pubKeyFile\n" if $debugFlag >= DBGLVL2;
                        $newImgFile = genKeyUpdate($newImgFile, \@signKeys, $pubKeyFile);
                    }
                    else
                    {
                        print "Signing '$newImgFile' using Key @signKeys\n" if $debugFlag >= DBGLVL2;
                        $newImgFile = signAndDrive($newImgFile, \@signKeys);
                    }
                }

                my $curdir = dirname($outFilename);
                my(@dirnames) = split m%$sep%, $curdir;

                if (-e $outFilename)
                {
                    # If outfile already exists, erase it before renaming final file
                    print "Deleting $outFilename\n" if $debugFlag >= DBGLVL1;
                    unlink($outFilename);
                } else {
                    # Create any missing directories in the output file path
                    my $dirpath = "";
                    foreach my $dir (@dirnames)
                    {
                        if (($dir eq ".") || ($dir eq $sep))
                        {
                            next;
                        }

                        $dirpath = $dirpath . $dir;
                        print "Creating intermediate directory ($dir):\n" if $debugFlag >= DBGLVL1;
                        print "\t$dirpath\n" if $debugFlag >= DBGLVL1;
                        mkdir ($dirpath);
                        $dirpath = $dirpath . $sep;
                    }
                }
                print "Renaming $newImgFile to $outFilename\n";
                rename($newImgFile, $outFilename);

				print "New firmware image $outFilename successfully created\n";
            }
            elsif ($imgName ne $inFilename)
            {
                # Clean up temporary file if not successful
                unlink($imgName);
            }
        }
		else
		{
			print "Not all files are found\n";
		}
    }
    return 0;
}


# parseCommandLineOptions - Parses the command line options and sets
#                           the appropriate globals based on the
#                           parameters and options.
#
# inputs: @_, the list of parms passed on the command line
#
sub parseCommandLineOptions
{
    my $argc = $#_;
    my @argv = @_;

    my $badArgs = 0;
    my $i;
    my $firstL;
    my $secondL;
    my $thirdL;
    my $numKeys     = 0; # Num of Keys give on the command line

    # update defaults using command line arguments
    if ($argc > 0)
    {
        # NOTE: skip first (app name) argument
        for ($i = 0; $i <= $argc; $i++)
        {
			# get first letter of next argument
            $argv[$i] =~ /^(.)(.)(.*)/ ;
            $firstL  = $1;  # 1st letter, typically a dash       "-d2" -> '-'
            $secondL = $2;  # 2nd letter, typically the option   "-d2" -> 'd'
            $thirdL  = $3;  # 3rd letter, modifies option        "-d2" -> '2'

            if ($badArgs)
            {
				# Do nothing here. Avoid evaluating further arguments.
				last;
            }
            elsif ($firstL eq '-')
            {
                # found an option, parse second letter
                if ($secondL eq 'd') # debug messages
                {
                    $debugStr = $argv[$i];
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
                        printf(STDERR "%s: Invalid -d argument\n",$appStr);
                        $badArgs = TRUE;
                    }
                }
                elsif ($secondL eq 's') # SBR file
                {
                    if ( ($i + 1) <= $argc )
                    {
                        $i++;
                        $sbrFilename = $argv[$i];
                    }
                    else
                    {
                        printf(STDERR "%s: Too Few Args\n",$appStr);
                        $badArgs = TRUE;
                    }
                }
                elsif ($argv[$i] eq "-rev" ) # chip rev
                {
                    if ( ($i + 1) <= $argc )
                    {
                        $i++;
                        $gRevA0 = $argv[$i];
                    }
                    else
                    {
                        printf(STDERR "%s: Too Few Args\n",$appStr);
                        $badArgs = TRUE;
                    }
                }
                elsif ($secondL eq 'm') # Mfg file
                {
                    if ( ($i + 1) <= $argc )
                    {
                        $i++;
                        $mfgFilename = $argv[$i];
                    }
                    else
                    {
                        printf(STDERR "%s: Too Few Args\n",$appStr);
                        $badArgs = TRUE;
                    }
                }
                elsif ($secondL eq 'x') # XSD file
                {
                    if ( ($i + 1) <= $argc )
                    {
                        $i++;
                        $xsdFilename = $argv[$i];
                    }
                    else
                    {
                        printf(STDERR "%s: Too Few Args\n",$appStr);
                        $badArgs = TRUE;
                    }
                }
                elsif ($secondL eq 'o') # output file
                {
                    if ( ($i + 1) <= $argc )
                    {
                        $i++;
                        $outFilename = $argv[$i];
                    }
                    else
                    {
                        printf(STDERR "%s: Too Few Args\n",$appStr);
                        $badArgs = TRUE;
                    }
                    # change output FILE
                }
                elsif ($secondL eq 'k')
                {

                    if ( ($i + 1) <= $argc )
                    {
                        $i++;
                        $numKeys       = $argv[$i];
                        printf("Number of Keys: %d\n", $numKeys);
                        for (my $k = 0; $k < $numKeys; $k++)
                        {
                            $i++;
                            $signKeys[$k]     = $argv[$i];
                            $signKeys[$k]     =~ s/^\.\///;
                            $signKeys[$k]     =~ s/^\.\\//;
                            printf("\tkeyFile '%d' '%s'\n", ($k + 1), $signKeys[$k]);
                            if ( $signKeys[$k] eq "" )
                            {
                                printf(STDERR "%s: KeyId%d is missing for '-k' option \n",$appStr, ($k + 1));
                                $badArgs = TRUE;
                            }
                        }
                    }
                    else
                    {
                        printf(STDERR "%s: Too Few Args for 'k' (%d > %d)\n",$appStr, ($i + 1), $argc);
                        $badArgs = TRUE;
                    }
                }
                elsif ($secondL eq 'U') # UpdateBlock Key
                {
                    if ( ($i + 1) <= $argc )
                    {
                        $i++;
                        $pubKeyFile = $argv[$i];
                    }
                    else
                    {
                        printf(STDERR "%s: Too Few Args for -U\n",$appStr);
                        $badArgs = TRUE;
                    }
                }
                else
                {
                    printf(STDERR "%s: Unsupported option \"%s\"\n",$appStr,$argv[$i]);
                    $badArgs = TRUE;
                }
            }
            else
            {
				# This is the input filename
                if ($inFilename eq "")
                {
                    $inFilename = $argv[$i];
                }
                else
                {
                    printf(STDERR "%s: more than one input filenames: \"%s\"\"%s\"\n", $appStr, $inFilename, $argv[$i]);
					$badArgs = TRUE;
                }
            }
        } # End for($i)
    } # End if(argc)

    # Output detailed debug when the debugFlag is set.
    if ($debugFlag >= DBGLVL2)
    {
        print "\nVerbose Debug is ON\n";

        print "Process ID $$\n";

        print "Input FileName: $inFilename\n";
        print "Output FileName: $outFilename\n";
        print "Number of keys: $numKeys\n";
        print "Signing Key: @signKeys\n";
        print "Public Key: $pubKeyFile\n";
    }

	# Skip this check if input errors have been identified; same below
	if ($badArgs ne TRUE)
    {
		# Check parameters to ensure that the combinations are valid
		if( $inFilename eq "" )
		{
			print "ERROR: No input filename (chained image file) specified\n";
			$badArgs = TRUE;
		}
		if( $outFilename eq "" )
		{
			print "ERROR: No output filename specified\n";
			$badArgs = TRUE;
		}
		if( $sbrFilename eq ""  &&  $mfgFilename eq "" && (@signKeys == 0 ) )
		{
			print "ERROR: No parameter actions specified, please specify -k, -s, -m \n";
			$badArgs = TRUE;
		}
		if( ($mfgFilename eq ""  &&  $xsdFilename ne "")  ||
			($mfgFilename ne ""  &&  $xsdFilename eq "") )
		{
			print "ERROR: -m and -x options must be declared together\n";
			$badArgs = TRUE;
		}
		unless( $gRevA0 eq "0" || $gRevA0 eq "1" )
		{
		   printf(STDERR "%s: Incorrect Chip Revision \"%s\"\n", $appStr, $gRevA0);
		   $badArgs = TRUE;
		}
	}

    if ($badArgs ne TRUE)
	{
        # Verify input files exist
        foreach my $file ($inFilename, $sbrFilename, $mfgFilename, $xsdFilename)
        {
            if( $file ne ""  &&  !(-e $file) )
            {
                print "ERROR: $file not found\n";
                $badArgs = TRUE;
            }
        }
	}

    # Output error and help if a parameter combination is invalid
    if ($badArgs)
    {
        printf (STDERR "%s: Invalid command line argument(s)\n",$appStr);
        printHelp(); # This sub does not return
    }
    return 0;
}

# printHelp - Prints the help text. This sub does not return.
#
# inputs: none
#
sub printHelp
{
    for (my $i = 0; $i < $#Help; $i++)
    {
        print $Help[$i],"\n";
    }
    exit 1;
}

# checkSupportFiles - Checks whether required support files are present.
#
# inputs: none (uses global command line options)
# output: TRUE if all required files are present, else FALSE.
#
sub checkSupportFiles
{
    my $allFilesFound = TRUE;
    my $keySizeA0;
    my $numKeys = @signKeys;
    my $cmd;
    my $result;
    my $fileSize;
    my $filePath;

    print "\nChecking for required support files\n" if $debugFlag >= DBGLVL1;
    # Check that required external scripts/tools exist
    if( findFile(ROM_SCRIPT) eq ERROR_STR ) # Both SBR & Mfg need ROM_SCRIPT
    {
        $allFilesFound = FALSE;
    }
    if(( $sbrFilename eq "" ) || ( $mfgFilename ne "" ))
    {
        if( findFile($XMFG_TOOL) eq ERROR_STR )
        {
            $allFilesFound = FALSE;
        }
    }
    if( $gRevA0 eq "0" ) # B0 chip revision requires "dd" to add FW info table
    {
        if( findFile($DD_TOOL) eq ERROR_STR )
        {
            $allFilesFound = FALSE;
        }
    }
    if( @signKeys != 0 )
    {
		if( findFile($XFW_TOOL) eq ERROR_STR )
		{
			$allFilesFound = FALSE;
		}
		if( findFile($HSM_SIGN) eq ERROR_STR )
        {
            $allFilesFound = FALSE;
        }

        for(my $k = 0; $k < $numKeys ; $k++ )
        {
            # Download PEM file using curl command and validate
            $cmd = "curl -s http://cmapp-dcsg-1.gwd.broadcom.net/securesign/getPublicKey.php?id=${signKeys[$k]} -o ${signKeys[$k]}_temp.pem";
            $result = execCommand($cmd, FALSE);

            $filePath = findFile("${signKeys[$k]}_temp.pem");
            if( $filePath eq ERROR_STR )
            {
                # Try to exit since NO pem files found in the current folder.
			    printf (STDERR "%s: had failed to download \"%s\" \n", $appStr, "${signKeys[$k]}_temp.pem");
                return FALSE;
            }
            $fileSize = -s $filePath;
            if( $fileSize eq 0 )
            {
                # if file size is zero , it may be invalid RSA data PEM file.
                printf("Error: The size of file %s is ZERO  \n", $filePath);
                unlink("${signKeys[$k]}_temp.pem");
                return FALSE;
            }
            if( $gRevA0 eq "1" )
            {
                if ( $k ==0 )
                {
                    $keySizeA0 = getKeySizeFromPublicFile($filePath);
                }
                else
                {
                    if ( $keySizeA0 != getKeySizeFromPublicFile($filePath) )
                    {
                        printf("Error: All Public keys for A0 should be of same length.\n");
                        $allFilesFound = FALSE;
                        last;
                    }
                }
            }
            #delete temp PEM file.
            unlink("${signKeys[$k]}_temp.pem");
        }
    }
    if ( $pubKeyFile ne "" )
    {
        if ( @signKeys == 0 )
        {
            printf("For key update signing -k is required\n");
        }
        else
        {
            # Download PEM file using curl command and validate
            $cmd = "curl -s http://cmapp-dcsg-1.gwd.broadcom.net/securesign/getPublicKey.php?id=$pubKeyFile -o ${pubKeyFile}_temp.pem";
            $result = execCommand($cmd, 0);

            $filePath = findFile("${pubKeyFile}_temp.pem");
            if( $filePath eq ERROR_STR )
            {
                # Try to exit since NO pem files found in the current folder.
			    printf (STDERR "%s: had failed to download \"%s\" \n", $appStr, "${pubKeyFile}_temp.pem");
                return FALSE;
            }
            $fileSize = -s $filePath;
            if( $fileSize eq 0 )
            {
                # if file size is zero , it may be invalid RSA data PEM file.
                printf("Error: The size of file %s is ZERO  \n", $filePath);
                unlink("${pubKeyFile}_temp.pem");
                return FALSE;
            }
            if( $gRevA0 eq "1" )
            {
                if ( $keySizeA0 != getKeySizeFromPublicFile($filePath) )
                {
                    printf("Error, public key size (%d) should be same as the key update size (%d) \n",
                           $keySizeA0, getKeySizeFromPublicFile($filePath) );
                    $allFilesFound = FALSE;
                }
            }
            #delete temp PEM file.
            unlink("${pubKeyFile}_temp.pem");
        }
    }
    #validate the key upate public key
    if( findFile($COPY_TOOL) eq ERROR_STR )
    {
        $allFilesFound = FALSE;
    }

	#update file paths
	if ( $allFilesFound eq TRUE )
	{
		updateFilePaths();
	}

    return $allFilesFound;
}

# updateFilePaths - Update file paths;
#					called from checkSupportFiles() after all needed files are found
# inputs: none
# output: none
#
sub updateFilePaths
{
	$romScript = findFile(ROM_SCRIPT);
	$xmfgTool  = findFile($XMFG_TOOL);

	# files needed for signing only
	if( @signKeys != 0 )
	{
		$xfwUtil = findFile($XFW_TOOL);
		$hsmSign = findFile($HSM_SIGN);
	}
}

# genTempFilename - Generates a random, unique filename.
#
# inputs: none
# output: generated filename
#
sub genTempFilename
{
    my $tmpFilename;

    do
    {
        # Generate a random filename with the format: image_12345.tmp
        $tmpFilename = "image_" . int(rand() * 10000) . ".tmp";
    } while -e $tmpFilename;
    return $tmpFilename;
}

# execCommand - Executes a shell command
#
# input: $cmdStr - The entire command string to execute
#        $displayResults - TRUE will display the textual output of the command
# output: The OS return value of the command (0 indicates success).
#
sub execCommand
{
    my $cmdStr = @_[0];
    my $displayResults = @_[1];
    my @resultTxt;
    my $retValue;
    my $retInfo;
    my $retValueNum;
    my $retValueStr;

    print "cmd:    $cmdStr\n" if ( ($debugFlag >= DBGLVL2) || ($displayResults > 1) );
    @resultTxt = `$cmdStr`;
    $retValue = $?;
    # Also check 'errno' set-by perl process and/or C library
    # since $? content (16-bit) could be truncated to 8-bit value by some subshells.
    $retInfo = $!;

    # Extract numeric and string info from the dualvar, $!
    $retValueNum = $retInfo + 0;
    $retValueStr = $retInfo . '';

    # if command un-successful, always display output
    if ( ($displayResults) || (0 != $retValue) || (0 != $retValueNum) )
    {
        if ( (0 != $retValue) || (0 != $retValueNum) )
        {   # display command that failed
            printf("Error 0x%x from '$cmdStr'\n", $retValueNum);
            printf("System Error Text:'$retValueStr'\n");
        }

        foreach my $line (@resultTxt)
        {
            print "    $line" if ($line ne "\n");
        }
    }

    if ( (0 != $retValue) || (0 != $retValueNum) )
    {
        printf("Exiting with code %d\n", $retValueNum);
        exit $retValueNum;
    }
    return 0;
}

# findFile - Finds a filename in this or parent directory.
#
# input: $filename - filename to find
# output: relative path to file, or ERROR_STR if not found
#
sub findFile
{
    my $filename = @_[0];
    my $file     = $filename;
    my $cmd;
    my $result;
	my $pemFileSplit;

    printf ("Locating $file\n") if $debugFlag >= DBGLVL1;

    # Check if it's in the current directory
    $filename = "./" . $filename if ( ($^O eq "linux") || ($^O eq "cygwin") );
    if (-e $filename)
    {
        printf ("    $filename\n") if $debugFlag >= DBGLVL1;
        return $filename;
    }

	# Parse the file type extensions to check for pem type files.
	$pemFileSplit = (split /\./, $file)[-1];

	if ($pemFileSplit eq "pem")
	{
		# The public key file (PEM) is a data file. if the script starts locating the PEM file
		# in OS ENV path also,it may lead to support issues where the end user's system has
		# multiple path entries for the PEM file and it is possible that script may pick up a
		# wrong PEM file from a different ENV path than intended by the user. Hence the script
		# limits the search for PEM files only with in the current folder.
		printf (STDERR "%s: Unable to locate \"$file\" in current folder \n", $appStr, $file);
		return ERROR_STR;
	}

    # Check up one directory
    $filename = "../" . $filename;
    if (-e $filename)
    {
        printf ("    $filename\n") if $debugFlag >= DBGLVL1;
        return $filename;
    }

    # don't check a specific location for Executable
    # it will be found thru the 'path'

    $cmd = "which $file";
    $result = execCommand($cmd, $debugFlag >= DBGLVL1 ? TRUE : FALSE);
    if ($result == 0)
    {
        printf ("    $file\n") if $debugFlag >= DBGLVL1;
		return $file;
    }

    # We could recurse subdirectories here, but we expect the required files
    # to be in the current or parent directory or system PATH.
    printf (STDERR "%s: Unable to locate \"$file\" in system PATH\n", $appStr, $file);

    return ERROR_STR;
}


sub getKeySizeFromPublicFile
{
    my @keyTxt;		# Multi-Line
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

    @keyTxt = `openssl  rsa -pubin -text -noout  -in $_[0]`;
    # scan to the "Public-Key:" line
    while ( $keyTxt[0] !~ /Public-Key:/ ) {
        shift @keyTxt;
    }
    $keyTxt[0] =~ /\((\d+)(.*)/;
    return $1;
}

# processSbrImage - Processes SBR file and generates a chained image with it included.
#
# inputs: $imgFile - Filename of chained image
#
# output: Filename of new chained image or ERROR_STR if an error occurred
#
sub processSbrImage
{
    my $imgFile = @_[0];
    my $chipType;
    my $warningOpt;
    my $cmd;
    my $cmdInt;
    my $cmdSign;
    my $sbrIntermediate;
    my $noHdrFilename;
    my $sbrWithHdrFilename;
    my $newImgFilename;
    my $result;

    print "\nProcessing SBR file: $sbrFilename\n" if $debugFlag >= DBGLVL1;

    # Generate SBR binary
    print "  Generating SBR binary" if $debugFlag >= DBGLVL1;
    $noHdrFilename = genTempFilename();
    print " -> $noHdrFilename" if $debugFlag >= DBGLVL2;
    print "\n" if $debugFlag >= DBGLVL1;

    $cmd = "$xmfgTool xmltobin -x $sbrFilename -s $xsdSbrFilename -o $noHdrFilename";
    $result = execCommand($cmd, TRUE);
    if ($result != 0)
    {
        printf (STDERR "%s: Unable to create SBR binary\n",$appStr);
        return ERROR_STR;
    }
    #add the fw sbr table for both A0 and B0
    $cmd = "$DD_TOOL bs=1 count=8 if=/dev/zero >> $noHdrFilename 2> $nulldev";
    $result = execCommand($cmd, TRUE);
    if ($result != 0)
    {
        printf (STDERR "%s: Unable to append IBR/BL info table to SBR binary\n", $appStr);
        return ERROR_STR;
    }
    #Update the bootaddr and relative addr mode
    #if there is a signing then g4xfwutil will update the bootaddr
    if(@signKeys == 0 ) #no signing, upddate the bootaddr and padding.
    {
        print "  Updating bootaddr and relative addr mode" if $debugFlag >= DBGLVL1;
        $cmdInt = "perl $romScript $debugStr -C $gRevA0 -I $noHdrFilename";

        $cmd = $cmdInt . ' 0';
        $result = execCommand($cmd, TRUE);
        if ($result != 0)
        {
            printf (STDERR "%s: Unable to update relative addr mode\n",$appStr);
            return ERROR_STR;
        }
        #pad to with FF to correct 64 byte boundary.
        print "  Padding with FF to correct 64 byte boundary" if $debugFlag >= DBGLVL1;
        $cmd = "perl $romScript $debugStr -e $noHdrFilename";
        $result = execCommand($cmd, TRUE);
        if ($result != 0)
        {
            printf (STDERR "%s: Unable to Pad with FF to correct 64 byte boundary.\n",$appStr);
            return ERROR_STR;
        }
    }

    # Add header to SBR binary file
    print "  Adding header to SBR binary" if $debugFlag >= DBGLVL1;
    $sbrWithHdrFilename = genTempFilename();
    print " -> $sbrWithHdrFilename" if $debugFlag >= DBGLVL2;
    print "\n" if $debugFlag >= DBGLVL1;

    # The header fields could be declared elsewhere as constants, but they're only
    # used at this one point and will be easiest to find and modify together here
    # if they ever need to change.
    $cmd = "perl $romScript $debugStr -a $noHdrFilename -o $sbrWithHdrFilename -t 0xFF000001 -u 0xFFFF05FF -v 0x152A354A";
    $result = execCommand($cmd, TRUE);

    # Save a binary copy of the modified SBR in case the user needs this later to program
    # directly to one of the SBR regions
    if ($result == 0)
    {
        $cmd = "$COPY_TOOL $noHdrFilename sbrImage_Modified.bin";
        $result = execCommand($cmd, TRUE);
    }
    unlink($noHdrFilename); # Remove the temporary intermediate file

    if ($result != 0)
    {
        printf (STDERR "%s: Unable to add SBR binary header\n",$appStr);
        return ERROR_STR;
    }

    # Add the new binary file in the chained image file, substituting it for the
    # SBR image already in the chained image file.
    print "  Replacing new SBR binary in chained image file" if $debugFlag >= DBGLVL1;
    $newImgFilename = genTempFilename();
    print " -> $newImgFilename" if $debugFlag >= DBGLVL2;
    print "\n" if $debugFlag >= DBGLVL1;
    if ($mfgFilename ne "")
    {
        # If there's a mfg image to be replaced after the SBR image is replaced, the
        # conflicting mode settings warning needs to be suppressed here. If the modes
        # are still conflicting after the Mfg image is replaced, a warning will be
        # created at that point.
        # The warning is not suppressed if the SBR image is the only one to be replaced
        # because the user needs to be notified that the resulting image is not yet
        # valid.
        $warningOpt = "-n";
    }
    $cmd = "perl $romScript $debugStr $warningOpt -p -f $imgFile -f $sbrWithHdrFilename -o $newImgFilename";
    $result = execCommand($cmd, TRUE);
    unlink($sbrWithHdrFilename); # Remove the temporary intermediate file
    if ($result != 0)
    {
        printf (STDERR "%s: Unable to replace SBR image in chained image file\n",$appStr);
        return ERROR_STR;
    }
    return $newImgFilename;
}


# processMfgImage - Processes Mfg file and generates a chained image with it included.
#
# inputs: $imgFile - Filename of chained image
# output: Filename of new chained image or ERROR_STR if an error occurred
#
sub processMfgImage
{
    my $imgFile = @_[0];
    my $cmd;
    my $binFilename;
    my $newImgFilename;
    my $result;

    print "Processing Mfg file: $mfgFilename\n" if $debugFlag >= DBGLVL1;

    # Generate Mfg binary
    print "  Generating Mfg binary" if $debugFlag >= DBGLVL1;
    $binFilename = genTempFilename();
    print " -> $binFilename" if $debugFlag >= DBGLVL2;
    print "\n" if $debugFlag >= DBGLVL1;
    $cmd = "$xmfgTool xmltobin -x $mfgFilename -s $xsdFilename -o $binFilename";
    $result = execCommand($cmd, FALSE);
    if ($result != 0)
    {
        printf (STDERR "%s: Unable to create Mfg binary, Result %d\n",$appStr, $result);
        return ERROR_STR;
    }

    # Add the new binary file in the chained image file, substituting it for the
    # Mfg image already in the chained image file. The ROM_SCRIPT takes care of
    # the Mfg header for us.
    print "  Replacing Mfg data in chained image file" if $debugFlag >= DBGLVL1;
    $newImgFilename = genTempFilename();
    print " -> $newImgFilename" if $debugFlag >= DBGLVL2;
    print "\n" if $debugFlag >= DBGLVL1;
    $cmd = "perl $romScript $debugStr -p -f $imgFile -m $binFilename -o $newImgFilename";
    $result = execCommand($cmd, TRUE);
    unlink($binFilename); # Remove the temporary intermediate file
    if ($result != 0)
    {
        printf (STDERR "%s: Unable to replace Mfg image in chained image file\n",$appStr);
        return ERROR_STR;
    }
    return $newImgFilename;
}


# genKeyUpdate - Process output file to Sign & append KeyUpdate Block
#
# inputs: $imgFile - Filename of chained image
#         $publicKeyIds - Ids of Key to use for Key Update
#         $keyUpdateId - Key update id to use
# output: Filename of new chained image or ERROR_STR if an error occurred
#
sub genKeyUpdate
{
    my $imgOrgFile = @_[0];
    my @publicKeyIds =  @{$_[1]};
    my $keyUpdateId =  @_[2];

    my $imgFile = $imgOrgFile;
    $imgFile    =~ s/\\/\//g;
    my $updateImgFile = "${imgFile}_KeyUp.bin";

    my $publicPemFile = "${keyUpdateId}.pem";
    $publicPemFile    =~ s/\\/\//g;            # Windows to Linux path
    my $publicPemBinFile = "${publicPemFile}.bin";

    my @pemFileSplit = split('/', $publicPemFile);
    my $pemFileBase = $pemFileSplit[ $#pemFileSplit ];  # Get name of file (no path)

    my $publicKeyId   = $pemFileBase;
    $publicKeyId =~ s{\.[^.]+$}{};
    my $hashFile = "${pemFileBase}_hash";
    my $hashedPemFile = "${hashFile}.bin";
    my $signedHashedPemFile = "${hashFile}.signed.bin";
    my $revA0 = "";

    my $cmd;
    my $result;
    my $displayCmd = 0;    # Display command & any errors that result

    # remove old, stale intermediate files
    unlink($publicPemBinFile); unlink($hashedPemFile); unlink($signedHashedPemFile); unlink($updateImgFile);

    if( $gRevA0 eq "1")
    {
        $revA0 = "a0";
    }
    #add the keyupdate publicKeyId to the passed publicKeyIds array for signing.
    push( @publicKeyIds, $publicKeyId);
    print "keys : @publicKeyIds\n";

    # Steps 0, 1, 2, 3 - sign image with Key that will be used to Sign PublicKey
    my $imgSignedFile = signAndDrive($imgOrgFile, \@publicKeyIds);

    #step 3 - sign the image again with the new public key.
    #my $imgSignedFile = signAndDrive($imgSignedFirstFile, $publicKeyId);

    # Step 4: Generate binary of Public Key file
    $cmd = "$xfwUtil convert -p $publicPemFile -o $publicPemBinFile";
    $result = execCommand($cmd, $displayCmd);

    # Step 5: Hash the public key bin file (Atlas/SHA2)
    $cmd = "$xfwUtil hash -b $publicPemBinFile -o $hashedPemFile -sha3 384";
    # XFW_TOOL currently generates incorrect hash, use openSSl
    #$cmd = "$openSSL dgst -sha256 -binary -out $hashedPemFile $publicPemBinFile";
    $result = execCommand($cmd, $displayCmd);

    # Step 6: Sign the binary hashed public key
    if ( $displayCmd > 1 )
    {
        $cmd = "$hsmSign -pubKeyId $publicKeyIds[-2] -fname $hashedPemFile -tmpDir $tmpDir -debug";
    }
    else
    {
        ## $cmd = "$hsmSign -pubKeyId $publicKeyIds[-2] -fname $hashedPemFile -tmpDir $tmpDir";
        $cmd = "$hsmSign -pubKeyId $publicKeyIds[-2] -fname $hashedPemFile -tmpDir $tmpDir > ${publicKeyIds[-2]}_UpKey.log 2>&1";
    }
    $result = execCommand($cmd, $displayCmd);
    # HSM generated the $signedHashedPemFile

    #Copy files back to current directory for further access
    $cmd = "cp $tmpDir/* .";
    $result = execCommand($cmd, $displayCmd);

    # Step 7: Insert the encrypted Hash of the Public key into the firmware for Key update
    $cmd = "$xfwUtil insert -f $imgSignedFile -o $updateImgFile -ku $signedHashedPemFile";
    $result = execCommand($cmd, $displayCmd);

    # Step 8: Verify the signed blocks
    $cmd = "$xfwUtil verify -f $updateImgFile";
    $result = execCommand($cmd, $displayCmd);

    return $updateImgFile;
}

# signFW - Process image file to Sign
#
# inputs: $imgFile - Filename of chained image to be signed
#         @keyIds - Ids of Keys to use for signing
# output: Filename of new chained image or ERROR_STR if an error occurred
#
sub signAndDrive
{
    my $imgOrgFile = @_[0];
    my @keyIds = @{$_[1]};
    my $imgFile = $imgOrgFile;
    $imgFile    =~ s/\\/\//g;      # Windows to Linux path
    $imgFile =~ s{\.[^.]+$}{};   #remove extenstion
    my $imgFileSbrExtd = "${imgFile}_sbr.bin";
    my $signedImgFileTemp;
    my $keyPemFile;
    my $keyPemFileNewFormat;
    my $signedImgFile = "${imgFile}_signed.bin";
    my @imgFileSplit = split('/', $imgFile);
    my $imgFileBase = $imgFileSplit[ $#imgFileSplit ];  # Get name of file (no path)
    my $hashFile = "${imgFileBase}_hash";
    my $hashedFwImgFile = "Fw_${hashFile}.bin";
    my $hashedBlImgFile = "Bl_${hashFile}.bin";
    my $hashedSbrImgFile = "SBR_${hashFile}.bin";
    my $hashedCfgImgFile = "Cfg_${hashFile}.bin";
    my $hashedMfwImgFile = "Mfw_${hashFile}.bin";
    my $hashedSmmImgFile = "Smm_${hashFile}.bin";
    my $signedHashedFwImgFile = "Fw_${hashFile}.signed.bin";
    my $signedHashedBlImgFile = "Bl_${hashFile}.signed.bin";
    my $signedHashedSbrImgFile = "Sbr_${hashFile}.signed.bin";
    my $signedHashedCfgImgFile = "Cfg_${hashFile}.signed.bin";
    my $signedHashedMfwImgFile = "Mfw_${hashFile}.signed.bin";
    my $signedHashedSmmImgFile = "Smm_${hashFile}.signed.bin";
    my $revA0 = "";
    my $cmd;
    my $result;
    my $displayCmd = 0;    # Display command & any errors that result
    my $keysCount = @keyIds;
    my $sbrExtend = 5;

    # remove old, stale intermediate files
    unlink($hashedFwImgFile); unlink($hashedBlImgFile);
    unlink($hashedSbrImgFile); unlink($hashedCfgImgFile);
    unlink($signedHashedFwImgFile);unlink($signedHashedBlImgFile);
    unlink($signedHashedSbrImgFile); unlink($signedHashedCfgImgFile);
    unlink($signedHashedMfwImgFile); unlink($signedHashedSmmImgFile);

    if( $gRevA0 eq "1")
    {
        $revA0 = "-a0";
    }

    if( $keysCount > $sbrExtend )
    {
        print "The number of keys supported in SBR is $sbrExtend \n";
        print "Exiting the code \n";
        exit 1;
    }

    #create two sbr signed slots if case we need to update the key.
    $cmd = "$xfwUtil composite -update -f $imgOrgFile -cpuboot -sbrkey $sbrExtend -o $imgFileSbrExtd";
    $result = execCommand($cmd, $displayCmd);

    $cmd = "$xfwUtil hash -f $imgFileSbrExtd -o $hashedFwImgFile";
    print "Generate Hash of Main firmware image\n \t $cmd \n";
    ## $cmd = "$openSSL dgst -sha512 -binary -out $hashedFwImgFile $imgFileSbrExtd";
    $result = execCommand($cmd, $displayCmd);

    $cmd = "$xfwUtil hash -f $imgFileSbrExtd -bl -o $hashedBlImgFile";
    print "Generate Hash of BootLoader image\n \t $cmd \n";
    ## $cmd = "$openSSL dgst -sha512 -binary -out $hashedBlImgFile $imgFileSbrExtd";
    $result = execCommand($cmd, $displayCmd);

    $cmd = "$xfwUtil hash -f $imgFileSbrExtd -sbr -o $hashedSbrImgFile";
    print "Generate Hash of sbr image for both A0(no harm if present) and B0(required)\n \t $cmd \n";
    ## $cmd = "$openSSL dgst -sha512 -binary -out $hashedSbrImgFile $imgFileSbrExtd";
    $result = execCommand($cmd, $displayCmd);

    $cmd = "$xfwUtil hash -f $imgFileSbrExtd -cfg -o $hashedCfgImgFile";
    print "Generate Hash of cfg image for both A0 and B0 \n \t $cmd \n";
    ## $cmd = "$openSSL dgst -sha512 -binary -out $hashedCfgImgFile $imgFileSbrExtd";
    $result = execCommand($cmd, $displayCmd);

    $cmd = "$xfwUtil hash -f $imgFileSbrExtd -mfw  -o $hashedMfwImgFile";
    print "Generate Hash of mfw image for both A0 and B0 \n \t $cmd \n";
    ## $cmd = "$openSSL dgst -sha512 -binary -out $hashedMfwImgFile $imgFileSbrExtd";
    $result = execCommand($cmd, $displayCmd);
    
    $cmd = "$xfwUtil hash -f $imgFileSbrExtd -smm  -o $hashedSmmImgFile";
    print "Generate Hash of smm image for both A0 and B0 \n \t $cmd \n";
    ## $cmd = "$openSSL dgst -sha512 -binary -out $hashedSmmImgFile $imgFileSbrExtd";
    $result = execCommand($cmd, $displayCmd);
    
    #sign for all the keys given
    for (my $k = 0; $k < $keysCount; $k++)
    {
        $signedImgFileTemp = "${imgFile}_@keyIds[$k]_signed.bin";

        $keyPemFile = "${keyIds[$k]}.pem";
        $keyPemFileNewFormat = "${keyIds[$k]}.pub.pem";

        if ($displayCmd > 1)
        {
            $cmd = "$hsmSign -pubKeyId @keyIds[$k] -fname $hashedFwImgFile -tmpDir $tmpDir -debug";
        }
        else
        {
            $cmd = "$hsmSign -pubKeyId @keyIds[$k] -fname $hashedFwImgFile -tmpDir $tmpDir > Fw_@{keyIds[$k]}_sign.log 2>&1";
        }
        print "Sign the hashed Main firmware Image using Secure Key Server\n \t $cmd \n";
        $result = execCommand($cmd, $displayCmd);

        #Copy files back to current directory for further access
        $cmd = "cp $tmpDir/* .";
        $result = execCommand($cmd, $displayCmd);

        if ($displayCmd > 1)
        {
            $cmd = "$hsmSign -pubKeyId @keyIds[$k] -fname $hashedBlImgFile -tmpDir $tmpDir -debug";
        }
        else
        {
            $cmd = "$hsmSign -pubKeyId @keyIds[$k] -fname $hashedBlImgFile -tmpDir $tmpDir > Bl_@{keyIds[$k]}_sign.log 2>&1";
        }
        print "Sign the hashed BootLoader Image using Secure Key Server\n \t $cmd \n";
        $result = execCommand($cmd, $displayCmd);

        #Copy files back to current directory for further access
        $cmd = "cp $tmpDir/* .";
        $result = execCommand($cmd, $displayCmd);

        if ($displayCmd > 1)
        {
            $cmd = "$hsmSign -pubKeyId @keyIds[$k] -fname $hashedSbrImgFile -tmpDir $tmpDir -debug";
        }
        else
        {
            $cmd = "$hsmSign -pubKeyId @keyIds[$k] -fname $hashedSbrImgFile -tmpDir $tmpDir > SBR_@{keyIds[$k]}_sign.log 2>&1";
        }
        print "Sign the hashed SBR Image using Secure Key Server\n \t $cmd \n";
        $result = execCommand($cmd, $displayCmd);

        #Copy files back to current directory for further access
        $cmd = "cp $tmpDir/* .";
        $result = execCommand($cmd, $displayCmd);

        if ($displayCmd > 1)
        {
            $cmd = "$hsmSign -pubKeyId @keyIds[$k] -fname $hashedCfgImgFile -tmpDir $tmpDir -debug";
        }
        else
        {
            $cmd = "$hsmSign -pubKeyId @keyIds[$k] -fname $hashedCfgImgFile -tmpDir $tmpDir > CFG_@{keyIds[$k]}_sign.log 2>&1";
        }
        print "Sign the hashed CFG Image using Secure Key Sever\n \t $cmd \n";
        $result = execCommand($cmd, $displayCmd);

        #Copy files back to current directory for further access
        $cmd = "cp $tmpDir/* .";
        $result = execCommand($cmd, $displayCmd);

        if ($displayCmd > 1)
        {
            $cmd = "$hsmSign -pubKeyId @keyIds[$k] -fname $hashedMfwImgFile -tmpDir $tmpDir -debug";
        }
        else
        {
            $cmd = "$hsmSign -pubKeyId @keyIds[$k] -fname $hashedMfwImgFile -tmpDir $tmpDir > CFG_@{keyIds[$k]}_sign.log 2>&1";
        }
        print "Sign the hashed Main FW Image using Secure Key Sever\n \t $cmd \n";
        $result = execCommand($cmd, $displayCmd);

        #Copy files back to current directory for further access
        $cmd = "cp $tmpDir/* .";
        $result = execCommand($cmd, $displayCmd);

        if ($displayCmd > 1)
        {
            $cmd = "$hsmSign -pubKeyId @keyIds[$k] -fname $hashedSmmImgFile -tmpDir $tmpDir -debug";
        }
        else
        {
            $cmd = "$hsmSign -pubKeyId @keyIds[$k] -fname $hashedSmmImgFile -tmpDir $tmpDir > CFG_@{keyIds[$k]}_sign.log 2>&1";
        }
        print "Sign the hashed SMM Image using Secure Key Sever\n \t $cmd \n";
        $result = execCommand($cmd, $displayCmd);

        #Copy files back to current directory for further access
        $cmd = "cp $tmpDir/* .";
        $result = execCommand($cmd, $displayCmd);

        # HSM generates the Public Key file $publicPemFile & $signedHashedImgFile

        # Latest version of  secureSignBin.exe generates PEM file as 'key.pub.pem'
        # To keep code common, rename new format file to 'key.pem'
        if( findFile($keyPemFileNewFormat) ne ERROR_STR )
        {
            print "Renaming $keyPemFileNewFormat to $keyPemFile\n";
            rename($keyPemFileNewFormat, $keyPemFile);
        }


        $cmd = "$xfwUtil insert -f $imgFileSbrExtd -o $signedImgFileTemp -p $keyPemFile -s $signedHashedFwImgFile -sbl $signedHashedBlImgFile -ssbr $signedHashedSbrImgFile -scfg $signedHashedCfgImgFile -smfw $signedHashedMfwImgFile -ssmm $signedHashedSmmImgFile $revA0";
        print "Insert Signed Main firmware block into the Final Image\n \t $cmd \n";
        $result = execCommand($cmd, $displayCmd);

        $imgFileSbrExtd  = $signedImgFileTemp;
    }

    # copy to the final image name.
    $cmd = "$COPY_TOOL $signedImgFileTemp $signedImgFile";
    print "Copy to the final image name\n \t $cmd \n";
    $result = execCommand($cmd, TRUE);

    $cmd = "$xfwUtil verify -f $signedImgFile";
    print "Verify the signed blocks\n \t $cmd \n";
    $result = execCommand($cmd, $displayCmd);

    return $signedImgFile;
}


# genBridgeFw - Process image file to Sign & append KeyUpdate Block
#
# inputs: $imgFile - Filename of chained image
#         $keyId - Id of Key to use for Signing
#         $publicKeyFile - Public Key in PEM format for KeyUpdate Block
# output: Filename of new chained image or ERROR_STR if an error occurred
#
sub genBridgeFw
{
    my $imgOrgFile = @_[0];
    my $privateKeyId = @_[1];
    my $publicKeyOrgFile = @_[2];

    my $imgFile = $imgOrgFile;
    $imgFile    =~ s/\\/\//g;
    my $updateImgFile = "${imgFile}_KeyUp.bin";

    my $publicPemFile = $publicKeyOrgFile;
    $publicPemFile    =~ s/\\/\//g;            # Windows to Linux path
    my $publicPemBinFile = "${publicPemFile}.bin";

    my @pemFileSplit = split('/', $publicPemFile);
    my $pemFileBase = $pemFileSplit[ $#pemFileSplit ];  # Get name of file (no path)

    my $hashFile = "${pemFileBase}_hash";
    my $hashedPemFile = "${hashFile}.bin";
    my $signedHashedPemFile = "${hashFile}.signed.bin";
    my $revA0 = "";

    my $cmd;
    my $result;
    my $displayCmd = 0;    # Display command & any errors that result

    # remove old, stale intermediate files
    unlink($publicPemBinFile); unlink($hashedPemFile); unlink($signedHashedPemFile); unlink($updateImgFile);

    if( $gRevA0 eq "1")
    {
        $revA0 = "a0";
    }

    # Steps 0, 1, 2, 3 - sign image with Key that will be used to Sign PublicKey
    my $imgSignedFile = signAndDrive($imgOrgFile, $privateKeyId);

    # Step 4: Generate binary of Public Key file
    $cmd = "$xfwUtil convert -p $publicPemFile -o $publicPemBinFile";
    $result = execCommand($cmd, $displayCmd);

    # Step 5: Hash the public key bin file (Atlas/SHA2)
    $cmd = "$xfwUtil hash -b $publicPemBinFile -o $hashedPemFile -sha3 384";
    # XFW_TOOL currently generates incorrect hash, use openSSl
    #$cmd = "$openSSL dgst -sha256 -binary -out $hashedPemFile $publicPemBinFile";
    $result = execCommand($cmd, $displayCmd);

    # Step 6: Sign the binary hashed public key
    if ( $displayCmd > 1 )
    {
        $cmd = "$hsmSign -pubKeyId $privateKeyId -fname $hashedPemFile -tmpDir $tmpDir -debug";
    }
    else
    {
        ## $cmd = "$hsmSign -pubKeyId $privateKeyId -fname $hashedPemFile -tmpDir $tmpDir";
        $cmd = "$hsmSign -pubKeyId $privateKeyId -fname $hashedPemFile -tmpDir $tmpDir > ${privateKeyId}_UpKey.log 2>&1";
    }
    $result = execCommand($cmd, $displayCmd);
    # HSM generated the $signedHashedPemFile

    #Copy files back to current directory for further access
    $cmd = "cp $tmpDir/* .";
    $result = execCommand($cmd, $displayCmd);

    # Step 7: Insert the encrypted Hash of the Public key into the firmware for Key update
    $cmd = "$xfwUtil insert -f $imgSignedFile -o $updateImgFile -ku $signedHashedPemFile";
    $result = execCommand($cmd, $displayCmd);

    # Step 8: Verify the signed blocks
    $cmd = "$xfwUtil verify -f $updateImgFile";
    $result = execCommand($cmd, $displayCmd);

    return $updateImgFile;
}
