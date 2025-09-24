#!/bin/perl
###########################################################################
#                                                                         #
#  (c) 2016-2021 Broadcom. All Rights Reserved. Broadcom Confidential.    #
#  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   #
#                                                                         #
###########################################################################
#
#           Name:  sbrimage.pl
#          Title:  Generate SBR image and checksum
#     Programmer:  Kevin Mocklin
#  Creation Date:  Sep 24, 2015
#
#   Version History
#   ---------------
#
#   Date      Who   Description
#   --------  ---   -------------------------------------------------------
#   04/14/21  CA    DCSG00904892: Add SBR signing and FW SBR index table to existing SBR
#   11/12/20  VP    DCSG00324014: Updated for Atlas2 SBR changes
#   06/25/19  PU    PEXSW-1215: Fixed Checksum calculation Overflow
#   02/15/18  VP    SCGCQ01319529: Fixed an issue in the offset calculation
#                   for checksum field when a SBR section is ignored.
#   02/22/17  BH    SCGCQ01255706: Updated for SBR from Atlas EDS
#   09/24/15  KAM   SCGCQ01024257: Initial version
#
# Description
# ------------
#   Perl script for generating a serial boot record (SBR) image
#   The expected input SBR "source" file is in the format of an ASCII
#   byte stream (one byte per line).  Comment lines starting with '//'
#   will be ignored.
#
#   Sample input file snippet:
# -----------------------------
# // HW Signature
# B4
# // HW Signature
# 2C
# // HW Signature
# 07
# // HW Signature
# C0
# // ------ Started Writing to SBR Index ------
# // _psb_hw_settings_offset[7:0]
# 00
# // _psb_hw_settings_offset[15:8]
# 01
# // _psb_hw_settings_offset[23:16]
# 00
# // _psb_hw_settings_offset[31:24]
# 00
# -----------------------------
#
############################################################################

use strict;

# Debug levels
use constant
{
   DBGLVL1    => 1,
   DBGLVL2    => 2
};

# Globals for command line options
my $inputFileName   = "";
my $outFileName     = "";
my $debugFlag       = 0;
my $isRevA0         = 0; # -C Chip Rev
my $badArgs         = 0;
# End of globals for command line options

#
# set up program name for error output
#

my $appStr = "sbrimage.pl";


my @Help = (
  "",
  "Usage:",
   "sbrimage.pl [-d[1|2]] -f <sbrSourceFile> -o <outputFileName> [-C <0|1>]",
   "",
   "   -d[1|2]  Turn on debug messages.",
   "            -d or -d1 will print a few extra messages.",
   "            -d2 will turn on maximum verbose debug messages",
   "   -C <0|1>  Chip Rev 1=A0, 0=B0 (default)",
   "   -f <sbrSourceFile>  Specifies the input SBR source file to use",
   "   -o <outputFileName>  Specifies the output file to write the binary SBR image to",
   "Example:",
   "",
   "sbrimage.pl -C 0 -f sbrSrc.txt -o sbr.bin",
   "", "" );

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
    my $outFilePtr;
    my $inFilePtr;
    my $dataByte = 0;

    # Parse command line options and set globals
    if( parseCommandLineOptions(@_) == 0 )
    {
       printf("Generating SBR image...\n") if $debugFlag >= DBGLVL1;
       open (inFilePtr, "<".$inputFileName) or die "Couldn't open \"$_\" for input\n";

       print "Creating output file for writing..." if $debugFlag >= DBGLVL2;
       open (outFilePtr, ">",$outFileName) or die "Couldn't open \"$_\" for output\n";
       binmode(outFilePtr);
       print "Create OK. \n" if $debugFlag >= DBGLVL2;

       while ( ! eof(inFilePtr) )
       {
          #skip comment lines that begin with //
          defined( $_ = <inFilePtr> ) or die "readline failed: $!";
          if ($_ !~ /^\/\// && $_ !~ /^@/)
          {
             $dataByte = hex $_;
             print (outFilePtr pack("C1", $dataByte));
          }
        }

       close(outFilePtr);
       close(inFilePtr);

       updateSBRChecksum($outFileName);
       if ( $isRevA0 == 0 ) # add fw data region only for B0 chip.
       {
           addFwDataRegionTable($outFileName);
       }
       printf("SBR image %s successfully created.\n", $outFileName) if $debugFlag >= DBGLVL1;
    }
    return 0;
}


# parseCommandLineOptions
#
# Input Parameters:
#   @_, the list of parms passed on the command line
#
# Parse the command line options and setthe appropriate globals based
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
            $firstL = $1;
            $secondL = $2;
            $thirdL = $3;
            ## printf ("%s:DEBUG - option:%s=%s/%s/%s\n",$appStr,$argv[$i],$firstL,$secondL,$thirdL);

            SWITCH1:    # Block label, used with last keyword
            {
                if ($firstL eq '-')
                {
                    # found an option, parse second letter
                    SWITCH2:    # Block label, used with last keyword
                    {
                        if ($secondL eq 'd') #debug messages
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
                              printf(STDERR "%s: Invalid -d argument\n",$appStr);
                              $badArgs = 1;
                           }
                            last SWITCH2;
                        }
                        elsif ($secondL eq 'f') # input File (SBR source)
                        {
                           if ( ($i + 1) <= $argc )
                           {
                               $i++;
                               $inputFileName = $argv[$i];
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
                        elsif ($secondL eq 'o') # output file
                        {
                            if ( ($i + 1) <= $argc )
                            {
                                $i++;
                                $outFileName = $argv[$i];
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
                        if ($secondL eq 'C') #chip rev
                        {

                           if ( ($i + 1) <= $argc )
                           {
                               $i++;
                               $isRevA0 = $argv[$i];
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
                   printf(STDERR "%s: Too Few Args\n",$appStr);
                   $badArgs = 1;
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

        print "Input FileName: ",$inputFileName,"\n";
        print "Output FileName: ",$outFileName,"\n";

        print "\n";
    }

    # Check parameters to insure that the combinations are valid
    if( $inputFileName eq "" )
    {
        print "ERROR: No input filename (SBR source file) specified\n";

        # Setting badArgs flag will print usage help before exiting.
        $badArgs = 1;
    }
    if( $outFileName eq "" )
    {
        print "ERROR: No output filename specified\n";

        # Setting badArgs flag will print usage help before exiting.
        $badArgs = 1;
    }

    # Output error and help if a parameter combination is invalid
    if ($badArgs != 0)
    {
        printf (STDERR "\n%s: Invalid command line argument(s)\n",$appStr);
        printHelp();
        return 1;
    }
}

sub printHelp
{
    for (my $i = 0; $i < $#Help; $i++)
    {
        print $Help[$i],"\n";
    }
}

# updateSBRChecksum
#
# Input Parameters:
#   @_[0] - Filename of SBR binary image to update checksum for
#
# Update the checksum field in an SBR image
sub updateSBRChecksum
{
   my $fileName = @_[0];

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

   #offset within the SBR to the checksum field.
   #Location is just after all the HW settings.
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
   my $sbrSectionOffset;
   my $buffer;
   my $filePtr;
   my $sbrLength;
   my $offset = 0;

   # Open output file
   open (filePtr, "+<".$fileName) || die "$appStr: Couldn't open \"$_\" for output\n";
   binmode(filePtr);

   $sbrLength = -s $fileName;


   if ($sbrLength % 4 != 0)
   {
      printf("\nSBR length (0x%08x) should be a multiple of 4 bytes. Check the size of recently updated sections.\n", $sbrLength);
      die "$appStr: Invalid SBR length\n";
   }

   # Update the SBR's checksum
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

   printf("Updating SBR checksum at SBR offset 0x%x\n", $sbrChecksumOffset) if $debugFlag >= DBGLVL1;

   #Now clear any existing checksum before we calculate a new one
   seek(filePtr, $sbrChecksumOffset, 0);
   print (filePtr pack("V1", 0));

   # Calculate a byte sum
   # We seed the checksum with 0xA5 because the EDS indicates that
   # the SBR byte sum + 0xA5 should equal 0.
   $sbrChecksumValue = 0xA5;

   #go back to the beginning of the image
   seek(filePtr, 0, 0);
   for (my $i = 0; $i < $sbrLength; $i++)
   {
      $bytecnt = read(filePtr, $buffer, 1);
      $sbrChecksumValue += unpack("C1", $buffer);
      $sbrChecksumValue %= 256;   #throw away overflow
   }
   printf("SBR image byte sum is 0x%x, Checksum is 0x%x\n",
          $sbrChecksumValue, unpack("C1", pack("C1", ($sbrChecksumValue ^ 0xFF) + 1))) if $debugFlag >= DBGLVL1;

   # Write the 2's complement of the byte sum as our checksum
   seek(filePtr, $sbrChecksumOffset, 0);
   print (filePtr pack("C1", ($sbrChecksumValue ^ 0xFF) + 1) );

   printf("\nOutput SBR contents:\n") if $debugFlag >= DBGLVL2;

   #double check final SBR image is good
   $sbrChecksumValue = 0xA5;
   seek(filePtr, 0, 0);
   for (my $i = 0; $i < $sbrLength; $i++)
   {
      $bytecnt = read(filePtr, $buffer, 1);
      $sbrChecksumValue += unpack("C1", $buffer);
      $sbrChecksumValue %= 256;   #throw away overflow

      if ($debugFlag >= DBGLVL2)
      {
         if ($offset % 16 == 0)
         {
            printf("\n%04x: ", $offset);
         }
         printf( "%02x ", unpack("C1", $buffer));
         $offset++;
      }
   }
   printf("\nFinal SBR image byte sum is 0x%x...", $sbrChecksumValue) if $debugFlag >= DBGLVL1;
   if ($sbrChecksumValue == 0)
   {
      printf("Checksum GOOD.\n\n") if $debugFlag >= DBGLVL1;
   }
   else
   {
      printf("Checksum BAD.\n\n") if $debugFlag >= DBGLVL1;
      die "$appStr: Couldn't update $fileName checksum\n";
   }

   close(filePtr);
}

# addFwDataRegionTable
#
# Input Parameters:
#   @_[0] - Filename of SBR binary image to addfwdataregiontable
#
sub addFwDataRegionTable
{
    my $fileName = $_[0];
    my $dummySize;
    my $dummyOffset;

    # Open output file
    open (outFilePtr, ">>".$fileName) || die "$appStr: Couldn't open \"$_\" for output\n";
    binmode(outFilePtr);

    $dummySize = pack("CCCC", 0, 0, 0, 0);
    print(outFilePtr $dummySize);

    $dummyOffset = pack("CCCC", 0, 0, 0, 0);
    print(outFilePtr $dummyOffset);

    close(outFilePtr);
}
