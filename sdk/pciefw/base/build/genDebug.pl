#!/bin/perl
###########################################################################
#                                                                         #
#  (c) 2009-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    #
#  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   #
#                                                                         #
###########################################################################
#
#           Name:  genDebug.pl
#          Title:  Generate debug string files
#     Programmer:  Brett Henning
#  Creation Date:  May 08, 2009
#
# *** NOTE ****
#   Used from controller
#
#   Version History
#   ---------------
#
#   Date      Who   Description
#   --------  ---   -------------------------------------------------------
#   08/26/22  KB    DCSG01302701: Add security library support
#   11/04/21  KB    DCSG01040994: Add OOB shim library support
#   07/26/21  KB    DCSG00946465: Support mutiple input trace strings
#   05/24/19  MS    PEXSW-323: Added PLDM Library Debug strings support
#   05/21/19  VP    PEXSW-1170: Added tracing support for Backplane (BPL)
#   10/20/15  KAM   SCGCQ00938813: Added PCIe Manager (PMG) library for tracing
#   08/06/14  SVN   SCGCQ00738752: Copyright header updated.
#   10/27/10  BKR   Added USBCI module for tracing; SCGCQ00157074
#   05/08/09  BJH   Initial expander version
#
#
# Description
# ------------
#   Perl script for generating debug strings
#
############################################################################

use strict;

use constant STATE_ECHO_SEARCH => 0;
use constant STATE_DEFINES     => 1;
use constant STATE_ARRAY       => 2;
use constant STATE_PARAM       => 3;
use constant STATE_ARRAY_ARGS  => 4;

my $count = 0;
my $pos   = 0;
my @name;
my @value;
my @params;
my $file_debugstr = "";
my $file_debug = "";
my $file_type  = "";
my $idx = 0;   #loop variable used here and there
my $patn      = "";
my $hali_patn    =    "^#define[ \t]+(HALI_TRACE_STR[^ \t]+)[ \t]+([\"].*[\"])";
my $fw_patn      =    "^#define[ \t]+(FW_TRACE_STR[^ \t]+)[ \t]+([\"].*[\"])";
my $ses_patn     =    "^#define[ \t]+(SES_TRACE_STR[^ \t]+)[ \t]+([\"].*[\"])";
my $pldm_patn    =    "^#define[ \t]+(PLDM_DBG_STR[^ \t]+)[ \t]+([\"].*[\"])";
my $oob_patn     =    "^#define[ \t]+(OOB_DBG_STR[^ \t]+)[ \t]+([\"].*[\"])";
my $oobshim_patn =    "^#define[ \t]+(OOBSHIM_DBG_STR[^ \t]+)[ \t]+([\"].*[\"])";
my $pmg_patn     =    "^#define[ \t]+(PMG_TRACE_STR[^ \t]+)[ \t]+([\"].*[\"])";
my $bpl_patn     =    "^#define[ \t]+(BPL_TRACE_STR[^ \t]+)[ \t]+([\"].*[\"])";
my $oem_patn     =    "^#define[ \t]+(OEM_TRACE_STR[^ \t]+)[ \t]+([\"].*[\"])";
my $sec_patn     =    "^#define[ \t]+(SECURITY_TRACE_STR[^ \t]+)[ \t]+([\"].*[\"])";
my $prefix       =    "";
my $hali_prefix    =    "HALI_TRACE_PREFIX";
my $fw_prefix      =    "FW_TRACE_PREFIX";
my $ses_prefix     =    "SES_TRACE_PREFIX";
my $pldm_prefix    =    "PLDM_DBG_PREFIX";
my $oob_prefix     =    "OOB_LIB_DBG_PREFIX";
my $oobshim_prefix =    "OOBSHIM_DBG_PREFIX";
my $pmg_prefix     =    "PMG_TRACE_PREFIX";
my $bpl_prefix     =    "BPL_TRACE_PREFIX";
my $oem_prefix     =    "OEM_TRACE_PREFIX";
my $sec_prefix     =    "SEC_TRACE_PREFIX";
my $num_string_files = 0; # We always have at least one debug string


my $argc = @ARGV;
# Since this script can take mutiple debug strings from 1 till 3
# the number of paramters passed to this script can be variable
# with minimum 4 (1 DebugStrings.h) to max 6 (3 DebugStrings.h)
if (($argc < 4) || ($argc > 6))
{
   printf("Usage: \n\tperl GenDbgStr.pl type DebugStrings1 [DebugStrings2 DebugStrings3] DebugTemplate EnableMaxIdxPrint> OutputDebugFile\n");
   printf("\t\twhere type is one of hali, fw, ses, pldm, pmg, bpl, oem , oob_lib and oobshim\n");
   printf("if the last argument specified is 1, a #define for the number of elements in the debug string array will be generated\n");
   printf("Example 1: \n\tperl GenDbgStr.pl type haliDebugStrings.h haliDebugTmpl.cst 0 > haliDebug.c\n");
   printf("Example 2: \n\tperl GenDbgStr.pl type haliDebugStrings.h haliDebugTmpl.hst 1 > haliDebug.h\n");
   printf("Example 3: \n\tperl GenDbgStr.pl type haliDebugStrings1.h haliDebugStrings2.h haliDebugTmpl.hst 1 > haliDebug.h\n");
   printf("Example 4: \n\tperl GenDbgStr.pl type haliDebugStrings1.h haliDebugStrings2.h haliDebugStrings3.h haliDebugTmpl.hst 1 > haliDebug.h\n");
   exit(1);
}

$file_type  = $ARGV[0];
$file_debugstr = $ARGV[1];

# The template string is always the second last argument
$file_debug = $ARGV[$argc - 2];

# NOTE: if last argument is 'true', we insert a #define for the number
# of elements in the debug string array
my $gen_define = $ARGV[$argc - 1];

$num_string_files = $argc - 3;

if ($file_type eq "hali")
{
   $patn = $hali_patn;
   $prefix = $hali_prefix;
}
elsif ($file_type eq "fw")
{
   $patn = $fw_patn;
   $prefix = $fw_prefix;
}
elsif ($file_type eq "ses")
{
   $patn = $ses_patn;
   $prefix = $ses_prefix;
}
elsif ($file_type eq "oob_lib")
{
   $patn = $oob_patn;
   $prefix = $oob_prefix;
}
elsif ($file_type eq "oobshim")
{
   $patn = $oobshim_patn;
   $prefix = $oobshim_prefix;
}
elsif ($file_type eq "pldm")
{
   $patn = $pldm_patn;
   $prefix = $pldm_prefix;
}
elsif ($file_type eq "pmg")
{
   $patn = $pmg_patn;
   $prefix = $pmg_prefix;
}
elsif ($file_type eq "bpl")
{
   $patn = $bpl_patn;
   $prefix = $bpl_prefix;
}
elsif ($file_type eq "oem")
{
   $patn = $oem_patn;
   $prefix = $oem_prefix;
}
elsif ($file_type eq "sec")
{
   $patn = $sec_patn;
   $prefix = $sec_prefix;
}
else
{
    printf("Error - invalid type ($file_type).  Must be one of: hali\n");
    exit(1);
}

# First, try to find all the string definitions (plDebugStrings.h)
# If "-" is specified instead of plDebugString.c, it means we just
# print an empty plDebug.c with no defines
if ($file_debugstr ne "-")
{
   # The input trace string for OOB library can come from different submodules in OOB
   # library( eg MCTP, PLDM, Utils). These strings needs to be processed and single
   # debugTrace.c and debugTrace.h file needs to be created. So, genDebug.pl is updated
   # to handle the multiple trace strings. Updated genDebug.pl can be used with single
   # trace string as well.
   for ($idx = 0; $idx < $num_string_files; $idx++ )
   {
      $file_debugstr = $ARGV[1 + $idx];
      open FILE, "$file_debugstr" or die "$file_debugstr: $!";
      my $line = "";
      my $str = "";
      while ($line = <FILE>)
      {
         if ($line =~ m/$patn/)
         {
            $count += 1;
            $name[$count] = "$1";
            $value[$count] = "$2";
            $str = "$2";

            # Count the number of expected parameters in the format string.  We will later save this count
            # as a #define in the *Debug.h files.  These defines will be used to check debug print arg counts
            # during compile-time.
            $pos = -1;
            while (($pos=index($str, '%', $pos)) > -1)
            {
               $params[$count]++;
               $pos++;
            }
            #
            # Now make sure we did not count any %% seequences.  This is not completely thorough, but should
            # be good enough for the format string test
            #
            $pos = -1;
            while (($pos=index($str, "%%", $pos)) > -1)
            {
               $params[$count] -= 2;
               $pos+=2;
            }
         }
      }
      close FILE;
   }
}

# Now, generate the output file -- this has the index definitions and
# the string definitions
# The output format is based on plDebug.c.  Use it and substitue in the appropriate sections

open FILE, "$file_debug" or die "$file_debug: $!";

my $state = STATE_ECHO_SEARCH;
my $line = "";
while ($line = <FILE>)
{
   if ($state == STATE_ECHO_SEARCH)
   {
      # This is the echo/search state - read from plDebug.c, echo to stdout
      if ($line =~ m/AUTOGEN_INDICES_START/)
      {
         # Go to the definition dump state
         $state = STATE_DEFINES;
         if ($gen_define)
         {
             print "#define ", uc($file_type), "_DBG_STR_MAX_INDEX\t\t$count\n\n";
         }
      }
      elsif ($line =~ m/DIAG_PARSE_START_STRING_SECTION/)
      {
         # Go to the array dump state
         $state = STATE_ARRAY;
      }
      elsif ($line =~ m/DIAG_PARSE_START_STRING_PARAM_SECTION/)
      {
         # Go to the array dump state
         $state = STATE_PARAM;
      }
      elsif ($line =~ m/DIAG_PARSE_START_STRING_ARGS_SECTION/)
      {
         # Go to the array dump state
         $state = STATE_ARRAY_ARGS;
      }
      print $line;
   }
   elsif ($state == STATE_DEFINES)
   {
      if ($line =~ m/AUTOGEN_INDICES_END/)
      {
         # Back to state 0 where we echo/search
         $state = STATE_ECHO_SEARCH;

         # Dump the defines
         for($idx=1; $idx<=$count; $idx++)
         {
            print "#define $name[$idx]\t\t\t$idx\n";
         }

         # Want to keep this tag too...
         print $line;
      }
   }
   elsif ($state == STATE_ARRAY)
   {
      if ($line =~ m/DIAG_PARSE_END_STRING_SECTION/)
      {
         # Back to state 0 where we echo/search
         $state = STATE_ECHO_SEARCH;

         printf("/*P-%0.3d*/ %s\n", 0, "\"\\n\", /* DO NOT USE THIS ENTRY */");
         # Dump the array used by the parser and UART
         for($idx=1; $idx<=$count; $idx++)
         {
            #printf("/*P-%0.3d*/PL_DBG_PREFIX %s,\n", $idx, $value[$idx]);
            printf("/*P-%0.3d*/$prefix %s,\n", $idx, $value[$idx]);
         }

      # Want to keep this tag too...
      print $line;
      }
   }
   elsif ($state == STATE_ARRAY_ARGS)
   {
      if ($line =~ m/DIAG_PARSE_END_STRING_ARGS_SECTION/)
      {
         # Back to state 0 where we echo/search
         $state = STATE_ECHO_SEARCH;

         printf("/*P-%0.4d*/ %0.4d%s\n", 0, 0,", /* DO NOT USE THIS ENTRY */");
         # Dump the num of ARGS used by the parser and UART
         for($idx=1; $idx<=$count; $idx++)
         {
            printf("/*P-%0.4d*/ %0.4d,\n", $idx, $params[$idx]);
         }

      # Want to keep this tag too...
      print $line;
      }
   }
   elsif ($state == STATE_PARAM)
   {
      if ($line =~ m/DIAG_PARSE_END_STRING_PARAM_SECTION/)
      {
         # Back to state 0 where we echo/search
         $state = STATE_ECHO_SEARCH;

         printf("#define %s_FORMAT_STR_PARAMS_%d %d     /*P-%0.3d*/\n", $prefix, 0, 0, 0);
         # Dump the array used by the parser and UART
         for($idx=1; $idx<=$count; $idx++)
         {
            printf("#define %s_FORMAT_STR_PARAMS_%d %d     /*P-%0.3d*/\n", $prefix, $idx, $params[$idx], $idx);
         }

        # Want to keep this tag too...
        print $line;
      }
   }
}

close FILE;

exit(0);

