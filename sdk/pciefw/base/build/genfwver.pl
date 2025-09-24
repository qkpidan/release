#!/bin/perl
###########################################################################
#                                                                         #
#  (c) 2010-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    #
#  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   #
#                                                                         #
###########################################################################
#
#           Name:  genfwver.pl
#          Title:  Generate firmware version.
#     Programmer:  M Das
#  Creation Date:  May 14, 2010
#
#
#  Version History
#  ---------------
#
#  Date      Who   Description
#  --------  ---   -------------------------------------------------------
#  11/25/22  KB    DCSG01350174: CSET DCSG01339663: Use current date as version
#                                for debug build
#  03/30/22  LT    DCSG01020820: Add support to generate FwSecurityVersion
#  04/19/21  SAN   DCSG00951127: CSET DCSG00305997: Some cleanup & report dev
#                                build in C headers
#  02/11/19  PU    PEXSW-831: Add Build User Id for Dev/Debug Builds
#  08/06/14  SVN   SCGCQ00738752: Copyright header updated.
#  05/14/10  PK    Added support to generate library specific header information
#                  (haliVersion.h,sceVersion.h and sesVersion.h) to generate SDK version
#
#
# Description
# ------------
#   The script builds an assembly include file with defines for various
#   versioning strings and values.The script also builds header files
#   with defines for various versioning strings and values.
#
# The form of the input file is:
#
#VERSION_NAME    "LSISASx36-1.00.00 (2005.09.13)"
#VENDOR_NAME     "LSI Logic Corporation "
#
#ChipVersion     0x00000000
#FwVersionDev    00
#FwVersionUnit   00
#FwVersionMinor  01
#FwVersionMajor  01
#
# The form of the output file is:
#
#FwVersionMajor  EQU 01
#FwVersionMinor  EQU 01
#FwVersionUnit   EQU 00
#FwVersionDev    EQU 00
#
#ChipVersion     EQU 0x00000000
#
#VERSION_NAME_0  EQU 0x4649534C  ;LSIS
#VERSION_NAME_1  EQU 0x39323943  ;ASx3
#VERSION_NAME_2  EQU 0x2E312D58  ;6-1.
#VERSION_NAME_3  EQU 0x302E3130  ;00.0
#VERSION_NAME_4  EQU 0x32282030  ;0 (2
#VERSION_NAME_5  EQU 0x2E333030  ;005.
#VERSION_NAME_6  EQU 0x322E3930  ;09.1
#VERSION_NAME_7  EQU 0x00002932  ;3)
#
#VENDOR_NAME_0   EQU 0x2049534C  ;LSI
#VENDOR_NAME_1   EQU 0x69676F4C  ;Logi
#VENDOR_NAME_2   EQU 0x6F432063  ;c Co
#VENDOR_NAME_3   EQU 0x726F7072  ;rpor
#VENDOR_NAME_4   EQU 0x6F697461  ;atio
#VENDOR_NAME_5   EQU 0x0000006E  ;n
#VENDOR_NAME_6   EQU 0x00000000  ;
#VENDOR_NAME_7   EQU 0x00000000  ;
#

use strict;

my $RevString;
my $ProductId;
my $ChipVersion;
my $VendorString;
my $verDeveloper;
my $FwSecurityVersion;
my $verUnit;
my $verMinor;
my $verMajor;
my $FwFamily;
my $OemFamily;
my $keys;
my $devKeys;
my $release = 0;
my $custProductId;
my $oemFamilyId;
my $fwFamilyId;
my $output;
my $devNumber;
my $platformName;
my $majorVersion;
my $gen_h = 0;
my $library_prefix;


# Check to see how many parameters where passed.
if (@ARGV < 3 or @ARGV > 14)
{
    usage();    # usage() exits
}

# Parse the command line
for (my $i = 0; $i < @ARGV; $i++)
{
    if ($ARGV[$i] =~ /^[\/-]/)
    {
        # Is an option
        if ($ARGV[$i] =~ /^[\/-]r/)
        {
            $release = 1;
        }
        elsif ( ($ARGV[$i] =~ /^[\/-]h/) && (($i + 1) < @ARGV) )
        {
            $gen_h = 1;
			$library_prefix = $ARGV[$i+1];
		 	$i++;
		}
        elsif ( ($ARGV[$i] =~ /^[\/-]p/) && (($i + 1) < @ARGV) )
        {
            $custProductId = $ARGV[$i + 1];
            $i++;
        }
        elsif ( ($ARGV[$i] =~ /^[\/-]o/) && (($i + 1) < @ARGV) )
        {
            $oemFamilyId = $ARGV[$i + 1];
            $i++;
            print "oemFamilyId = $oemFamilyId\n";
        }
        elsif ( ($ARGV[$i] =~ /^[\/-]f/) && (($i + 1) < @ARGV) )
        {
            $fwFamilyId = $ARGV[$i + 1];
            $i++;
            print "fwFamilyId = $fwFamilyId\n";
        }
        elsif ( ($ARGV[$i] =~ /^[\/-]d/) && (($i + 1) < @ARGV) )
        {
            $devNumber = $ARGV[$i + 1];
            $i++;
        }
        elsif ( ($ARGV[$i] =~ /^[\/-]n/) && (($i + 1) < @ARGV) )
        {
            $platformName = $ARGV[$i + 1];
            $i++;
        }

        elsif ( ($ARGV[$i] =~ /^[\/-]m/) && (($i + 1) < @ARGV) )
        {
            $majorVersion = $ARGV[$i + 1];
            $i++;
        }
        else
        {
            print "\nError - Unknown Option: $ARGV[$i]\n\n";
            usage();    # usage() exits
        }
    }
    else
    {
        # Not an option
        if ($keys eq "")
        {
            # First parameter: Input version file
            $keys = @ARGV[$i];
            #print "KEYS $keys ARGV @ARGV[$i]\n";
        }
        else
        {
            if ($devKeys eq "")
            {
                # Next parameter - Dev version file
                $devKeys = @ARGV[$i];
                #print "DevKEYS $devKeys ARGV @ARGV[$i]\n";
            }
            else
            {
                # Last parameter - Ouput file
                $output = @ARGV[$i];
                #print "output $output ARGV @ARGV[$i]\n";
            }
        }
    }
}

# Read the "release" keys to initialize for the defaults
readKeys( $keys , $release );

# Initialize with the defaults, in case there is a missing symbol.
# The defaults use the "release" values as a basis for several fields.
buildDefault();

if ($release == 0)
{
    # We are making a developer build

    # Check to see if the developer created a key file

    if ( open( KEYS, $devKeys ) )
    {
        close KEYS;

        # Read developer supplied keys to override the defaults
        readKeys( $devKeys, $release );
    }
}
else
{
    # We are making a "release build"

    # Read the "release" keys file again to override the defaults
    # I do this a second time instead of re-ordering the sequence
    # to have defaults just in case the supplied "release" file
    # is missing one or more keys
    readKeys( $keys, $release );
}

if ($custProductId ne "")
{
    $ProductId = $custProductId;
    $ProductId = oct($ProductId) if $ProductId =~ /^0/;
}

open( OUTPUT, ">$output" ) or die "Unable to open $output\n";

# Now generate the output file
if( $gen_h )
{
    # Override Major number if FW dev build
    # We don't override the version for libraries ( eg hal, ses) as
    # libaries don't have separate versioning for debug and release
    # builds. The libraries always have the same version as in version.txt file
    if ( ($release == 0) && ($library_prefix eq "PLAT") )
    {
        $verMajor = 0xFF;
    }

    # C header file
    printf OUTPUT "#define %s_FW_VERSION_MAJOR  0x%02X\n", $library_prefix, $verMajor;
    printf OUTPUT "#define %s_FW_VERSIOM_MINOR  0x%02X\n", $library_prefix, $verMinor;
    printf OUTPUT "#define %s_FW_VERSION_UNIT   0x%02X\n", $library_prefix, $verUnit;
}
else
{
    # ASM file
    printf OUTPUT "FwVersionMajor  EQU 0x%02X\n", $verMajor;
    printf OUTPUT "FwVersionMinor  EQU 0x%02X\n", $verMinor;
    printf OUTPUT "FwVersionUnit   EQU 0x%02X\n", $verUnit;
}

# if the dev number is 0 than no number was passed in, so use the number from version.txt
if ($devNumber == 0)
{
    if( $gen_h )
    {
        printf OUTPUT "#define %s_FW_VERSION_DEV    0x%02X\n\n", $library_prefix, $verDeveloper;
    }
    else
    {
        printf OUTPUT "FwVersionDev    EQU 0x%02X\n\n", $verDeveloper;
    }
}
else
{
   # this is the /d dev number passed in to the perl script
    if( $gen_h )
    {
        printf OUTPUT "#define %s_FW_VERSION_DEV    0x%02X\n\n", $library_prefix, $devNumber;
    }
    else
    {
        printf OUTPUT "FwVersionDev    EQU 0x%02X\n\n", $devNumber;
    }
    $verDeveloper = sprintf( "%02d", $devNumber );
}

if( $gen_h )
{
    printf OUTPUT "#define %s_FW_SECURITY_VERSION   0x%02X\n\n", $library_prefix, $FwSecurityVersion;
}
else
{
    printf OUTPUT "FwSecurityVersion EQU 0x%02X\n\n", $FwSecurityVersion;
}

#printf OUTPUT "FW_VERSION      EQU 0x%02X%02X%02X%02X\n\n", $verMajor, $verMinor, $verUnit, $verDeveloper;

#printf OUTPUT "PRODUCT_ID      EQU 0x%04X\n\n", $ProductId;

if( $gen_h == 0 )
{
	printf OUTPUT "ChipVersion     EQU 0x%08X\n\n", $ChipVersion;
    printf OUTPUT "FwFamily        EQU 0x%08X\n\n", $FwFamily;
	printf OUTPUT "OemFamily       EQU 0x%08X\n\n", $OemFamily;
}

# Add leading spaces if needed and force to 2 characters
$verMajor = sprintf("%02d", $verMajor);
$verMinor = sprintf("%02d", $verMinor);
$verUnit = sprintf("%02d", $verUnit);
$verDeveloper = sprintf("%02d", $verDeveloper);

$RevString =~ s/\%\%/$verMajor/;
$RevString =~ s/\^\^/$verMinor/;
$RevString =~ s/&&/$verUnit/;
$RevString =~ s/\*\*/$verDeveloper/;

if( $gen_h == 0 )
{
    # Build version name string as DW
    printf OUTPUT ";VERSION_NAME   EQU \"%-32s\"\n\n", $RevString;
    BuildString("VERSION_NAME", "", $RevString);

    # Build vendor name string as DW
	print OUTPUT "\n";
    printf OUTPUT ";VENDOR_NAME    EQU \"%-32s\"\n\n", $VendorString;
    BuildString("VENDOR_NAME", " ", $VendorString);

    print OUTPUT "\n                END\n";
}

close OUTPUT;

exit;



# Takes 3 parameters, the equ symbol name, a string pad value, and the string
# to encode.
#
sub BuildString
{
    my $String = @_[2];

    for (my $count = 0; $count < 8; $count = $count + 1)
    {
        my $WordVal = 0;
        my $AsciiString = "";
        my $RestOfString;
        my $AsciiVal;

        for (my $i = 0; $i < 4; $i = $i + 1)
        {
            # get next character
            $AsciiVal = chr(0);
            if (length($String) != 0)
            {
                $String =~ /^(.)(.*)$/;
                $AsciiVal = $1;
                $RestOfString = $2;
                $String = $RestOfString;
            }
            $WordVal = $WordVal + (ord($AsciiVal) << 8*$i);

            # Make sure we don't have any NULL or control characters in the ascii string
            if (ord($AsciiVal) < 32 )
            {
                $AsciiVal = ' ';
            }

            $AsciiString = $AsciiString.$AsciiVal;
        }

        printf(OUTPUT "@_[0]_%1d@_[1]  EQU 0x%08X        ;$AsciiString\n", $count, $WordVal);
    }
}

sub usage
{
    print "Usage: genfwver.pl <Input Version file> <Input Dev ver file> <Output file> [Option1 Option2..]\n";
    print "Options:\n";
    print "          [/r]              - Specify for a release build\n";
    print "          [/o oemFamilyId]  - Specify a custom Oem product ID, ie LSI Eval=0\n";
    print "          [/f fwFamilyId]   - Specify a custom fw family ID, ie LSI=0, CustomerA=1, etc \n";
    print "          [/d developerId]  - Specify a Fw Developer ID for the image\n";
    print "          [/n platformName] - Specify a custom Oem Platform Name for the image\n";
    print "          [/m majorVersion] - Specify the Major Version field for the image\n";
    print "          [/h Prefix]       - Build C header file & specify prefix for definitions\n";
    exit;
}

# Takes 2 parameters, first parameter is file name to open and read the key/value pairs.
# Second parameter indicates the release or debug build
sub readKeys
{
    # Read the keyword/value file

    open( KEYS, @_[0] ) or die "Unable to open $keys\n";

    while(<KEYS>)
    {
        # Remove any extra control-D or control-a characters - Had problems with extra control-D's
        $_ =~ s/[\x0d\x0a]//;

        my $num;
        my $key;
        my $val;
        my $release;

        # Check to see if this is a comment line or a blank line
        if ($_ !~ /^#/ && $_ !~ /^\s*$/)
        {
            $_ =~ /^(\w*)\s*(.*)$/; # Extract keyword and string separated by a space

            $key = $1;
            $val = $2;

            $num = $2;
            $release = @_[1];

            # Convert to a numeric value
            $num = oct($num) if $num =~ /^0/;

            #print "\$key $key, \$val $val, \$num $num\n";      # debug statement

            if( $key )
            {
                # For debug version of firmware , we don't need to read the firmware
                # version from the version.txt file. Instead, we will just use
                # the default values which contains the current date. This value is
                # already populated by buildDefault, before this function is called
                unless ( ($release == 0) && ($library_prefix eq "PLAT") )
                {
                    if ($key eq "FwVersionDev")
                    {
                        $verDeveloper = $num;
                    }
                    if ($key eq "FwVersionUnit")
                    {
                        $verUnit = $num;
                    }
                    if ($key eq "FwVersionMinor")
                    {
                        $verMinor = $num;
                    }
                    if ($key eq "FwVersionMajor")
                    {
                        #if MajorVersion is overridden at the cmd prompt, use that value, otherwise use value from version.txt
                        if(!defined($majorVersion))
                        {
                            $verMajor = $num;;
                        }
                        else
                        {
                            $verMajor = $majorVersion;
                        }
                    }
                }
                if ($key eq "VERSION_NAME")
                {
                    $val =~ /^"(.{0,31})(.*)"/;

                    $RevString = $1;
                }
                if ($key eq "VENDOR_NAME")
                {
                   #if FwFamily is overriden on the cmdline, use that value, otherwise use value from version.txt
                    if(!defined($platformName))
                    {
                       $val =~ /^"(.{0,31})(.*)"/;

                       # Fill this in from the key only if no dev number was provided on the cmdline
                       if ($devNumber == 0)
                       {
                          $VendorString = $1;
                       }
                    }
                    else
                    {
                        $VendorString = $platformName;
                    }
                }
                if ($key eq "PRODUCT_ID")
                {
                    $ProductId = $num;
                }
                if ($key eq "CHIP_VERSION")
                {
                    $ChipVersion = $num;
                }
                if ($key eq "FwFamily")
                {
                   #if FwFamily is overriden at the cmd prompt, use that value, otherwise use value from version.txt
                    if(!defined($fwFamilyId))
                    {
                      $FwFamily = $num;
                    }
                    else
                    {
                      # test to see if variable is a hex number, if so, convert it to decimal equivalent,
                      # which will later be turned back to hex in the version.s
                      $fwFamilyId = oct($fwFamilyId) if $fwFamilyId =~ /^0/;
                      $FwFamily = $fwFamilyId;
                    }
                    #print "FwFamily= $FwFamily\n";

                }
                if ($key eq "OemFamily")
                {
                   #if OemFamily is overridden at the cmd prompt, use that value, otherwise use value from version.txt
                    if(!defined($oemFamilyId))
                    {
                      $OemFamily = $num;

                    }
                    else
                    {
                      # test to see if variable is a hex number, if so, convert it to decimal equivalent,
                      # which will later be turned back to hex in the version.s
                      $oemFamilyId = oct($oemFamilyId) if $oemFamilyId =~ /^0/;
                      $OemFamily = $oemFamilyId;
                    }
                    #print "OemFamily= $OemFamily\n";
                }
                if ($key eq "FwSecurityVersion")
                {
                    $FwSecurityVersion = $num;
                }
            }
        }
    }

    close KEYS;
}

sub buildDefault
{
    my $username = getpwuid($<);
    $RevString = sprintf( "Based on %d.%02d.%02d.%02d By %s", $verMajor, $verMinor, $verUnit, $verDeveloper, $username);

    # Get the current date and time
    (my $sec,my $min,my $hour,my $mday,my $mon,my $year,my $wday,my $yday,my $isdst) = localtime(time);

    # The $mon is a value from 0 to 11, so add 1 to make it from 1 to 12.
    $mon = $mon + 1;

    $verMajor = 0xFF;
    $verMinor = $mon;
    $verUnit =  $mday;
    $verDeveloper = $year % 100;

    # Convert year
    $year += 1900;

    # Add a leading zero to the minute
    $min = '0' . $min;
    $min =~ /(.{2})$/;
    $min = $1;

    $VendorString = sprintf( "NO_REL %02d/%02d/%02d %02d:%02d %s",
                             $mon, $mday, $year, $hour, $min, $platformName );

#    print "$hour:$min:$sec :: $mon/$mday/$year\n";
}
