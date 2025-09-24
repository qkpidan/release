#!/bin/perl
###########################################################################
#                                                                         #
#  (c) 2022 Broadcom. All Rights Reserved. Broadcom Confidential.         #
#  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   #
#                                                                         #
###########################################################################
#
#           Name:  smmGenDebug.pl
#
#   Version History
#   ---------------
#
#   Date      Who   Description
#   --------  ---   -------------------------------------------------------
#   11/22/22  PT    DCSG01366362: Initial version. Seeded from genDbg.pl
#                                 from atlas 2 fw sdk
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
my $smmi_patn    =    "^#define[ \t]+(SMM_TRACE_STR[^ \t]+)[ \t]+([\"].*[\"])";
my $prefix       =    "";
my $smmi_prefix    =    "SMM_TRACE_PREFIX";
my $num_string_files = 0; # We always have at least one debug string


my $argc = @ARGV;
# Since this script can take mutiple debug strings from 1 till 3
# the number of paramters passed to this script can be variable
# with minimum 4 (1 DebugStrings.h) to max 6 (3 DebugStrings.h)
if (($argc < 4) || ($argc > 6))
{
   printf("Usage: \n\tperl GenDbgStr.pl type DebugStrings1 [DebugStrings2 DebugStrings3] DebugTemplate EnableMaxIdxPrint> OutputDebugFile\n");
   printf("\t\twhere type is smmi \n");
   printf("if the last argument specified is 1, a #define for the number of elements in the debug string array will be generated\n");
   printf("Example 1: \n\tperl GenDbgStr.pl type smmiDebugStrings.h smmiDebugTmpl.cst 0 > smmiDebug.c\n");
   printf("Example 2: \n\tperl GenDbgStr.pl type smmiDebugStrings.h smmiDebugTmpl.hst 1 > smmiDebug.h\n");
   printf("Example 3: \n\tperl GenDbgStr.pl type smmiDebugStrings1.h smmiDebugStrings2.h smmiDebugTmpl.hst 1 > smmiDebug.h\n");
   printf("Example 4: \n\tperl GenDbgStr.pl type smmiDebugStrings1.h smmiDebugStrings2.h smmiDebugStrings3.h smmiDebugTmpl.hst 1 > haliDebug.h\n");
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

if ($file_type eq "smm")
{
   $patn = $smmi_patn;
   $prefix = $smmi_prefix;
}
else
{
    printf("Error - invalid type ($file_type).  Must be one of: smm\n");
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
             print "#define ", uc($file_type), "_DBG_STR_MAX_INDEX\t\t\t($count)\n\n";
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
            print "#define $name[$idx]\t\t\t($idx)\n";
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
