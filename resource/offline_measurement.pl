#!/usr/bin/perl
###########################################################################
#                                                                         #
#  (c) 2024 Broadcom. All Rights Reserved. Broadcom Confidential.         #
#  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   #
#                                                                         #
###########################################################################
#
#           Name:  offline_measurement.pl
#          Title:  Generate offline measurement file in JWT format
#     Programmer:  Shivaraj Shetty
#  Creation Date:  February 09, 2024
#
#   Version History
#   ---------------
#
#   Date      Who   Description
#   --------  ---   -------------------------------------------------------
#   06/07/24  SS    DCSG01730667: CSET of DCSG01696074: Add certificate file used
#                                 for jwt signing to the resource.tar in release mode
#   04/19/24  SS    DCSG01696074: Avoid using print command in system calls
#                                 as it may not work on all systems
#   03/05/24  SS    DCSG01661831: Fix JWT signature generation format
#   02/16/24  SS    DCSG01660541: Use local secureSignEC when available
#   02/14/24  SS    DCSG01656980: Update openssl and secureSignEC command
#                                 parameters and update SPDM measurement index
#   02/09/24  SS    DCSG01656980: Initial version
#
# Description
# ------------
#   Perl script for generating reference measurement (.jwt) file with
#   SMM and FMC measurements. Reference measurements are prepared in
#   JSON format and then converted into JWT file (RFC7519). JWT uses
#   ES384 algorithm and so needs ECDSA key as one of the parameters.
#   The tool depends on the below external utilities and make sure they
#   can be found in your system PATH.
#   - g4Xfwutil, secureSignEC
#   - base64, sed, xxd (Linux utilities. Can be obtained via Cygwin in Windows)
#
###########################################################################

use strict;
use warnings;
use JSON;
use POSIX qw(strftime);
use Getopt::Long qw(GetOptions);  
use MIME::Base64;

my $G4XFWUTIL     = "g4Xfwutil_x64";
my $SigningUtil   = "secureSignEC.exe";
my $smm_hash_file = 'smm_hash_b64.txt';
my $bl_hash_file  = 'bl_hash_b64.txt';
my $sign_RS_file  = 'signRS.txt';
my $tmp_folder    = 'offlineMeasureSign';
my $jwt_file      = 'measurement.jwt';
my $app_name      = "offline_measurement.pl";
my $resource_file = '../../../Atlas_FW_PCI_SDK/pciefw_rel/resource.tgz';

my $signing_key= 'DCSG01654860'; #default key
my $signing_usr= "dcsgccadm";
my $auth_type  = "HOST";
my $fw_file   = "";
my $pckg_name = "";
my $pckg_ver  = "";
my $out_file  = "";
my $debug     = "0";

if ( $^O eq "linux" )
{
    $SigningUtil   = "secureSignEc.linux.bin";
    $G4XFWUTIL     = "g4Xfwutil.x86_64";
}

use constant
{
    FALSE => 0,
    TRUE  => 1
};

#JWT header for ES384 
my $header = {
    typ => "JWT",
    alg => "ES384"
};

#Payload for the measurement details 
my $payload = {
    Identifier		=>"DCSG_References",
    FormatVersion 	=> 1,
    PackageName		=>"Release Package Name",
    Version		=>"4.16.0.0",
    ReferenceMeasurementCount	=>2,
    ReferenceMeasurements	=>[{
            SPDMIndex	=>1,
            Algorithm	=>"SHA3-512",
            Description	=>"First Mutable Code"
    },
    {
            SPDMIndex	=>2,
            Algorithm	=>"SHA3-512",
            Description	=>"SMM"
    }]
};


#print help text
sub printHelp {
    print "Usage:\n\tperl $0 -f <firmware file> -n <package name> -v <package version> -k <signing key> -u <user name> -a <auth type> -o <output file> -d <1/0>\n";
    print "\n\t firmware file    - name of the firmware file\n";
    print "\t package name     - name of the ROP package\n";
    print "\t package version  - version number of the ROP release\n";
    print "\t signing key      - key for JWT signature generation\n";
    print "\t user name        - user name for signing\n";
    print "\t signing key      - authentication type for signing (HOST/USER)\n";
    print "\t debug mode       - 0 : running in release mode (default); Copies cerificate file to resource.tar\n";
    print "\t                    1 : running in debug mode; Doesn't copy the cerificate file to resource.tar\n";
}


#parse cmd line params
sub parseParams {
    my $argc = $#ARGV;
    my @argv = @ARGV;

    my $badArgs = 0;
    my $i;
    my $firstL;
    my $secondL;

    # update defaults using command line arguments
    if ($argc > 0)
    {
        # NOTE: skip first (app name) argument
        for ($i = 0; $i <= $argc; $i++)
        {
            # get first letter of next argument
            $argv[$i] =~ /^(.)(.)(.*)/ ;
            $firstL  = $1;  # 1st letter, typically a dash
            $secondL = $2;  # 2nd letter, typically the option

            if ($badArgs)
            {
                # Do nothing here. Avoid evaluating further arguments.
                last;
            }
            elsif ($firstL eq '-')
            {
                # found an option, parse second letter
                if ($secondL eq 'n') # package name
                {
                    if ( ($i + 1) <= $argc )
                    {
                        $i++;
                        $pckg_name = $argv[$i];
                        print "\nPackage Name is $pckg_name\n";
                        $$payload{'PackageName'} = $pckg_name;
                    }
                    else
                    {
                        printf(STDERR "%s: Too Few Args\n",$app_name);
                        $badArgs = TRUE;
                    }
                }
                elsif ($secondL eq 'v') # package version
                {
                    if ( ($i + 1) <= $argc )
                    {
                        $i++;
                        $pckg_ver  = $argv[$i];
                        print "\nPackage Version is $pckg_ver\n";
                        $$payload{'Version'} = $pckg_ver;
                    }
                    else
                    {
                        printf(STDERR "%s: Too Few Args\n",$app_name);
                        $badArgs = TRUE;
                    }
                }
                elsif ($secondL eq 'f') # fw file
                {
                    if ( ($i + 1) <= $argc )
                    {
                        $i++;
                        $fw_file  = $argv[$i];
                        print "\nFirmware file name is $fw_file\n";
                    }
                    else
                    {
                        printf(STDERR "%s: Too Few Args\n",$app_name);
                        $badArgs = TRUE;
                    }
                }
                elsif ($secondL eq 'k') # key
                {
                    if ( ($i + 1) <= $argc )
                    {
                        $i++;
                        $signing_key  = $argv[$i];
                        print "\nSigning key is $signing_key\n";
                    }
                    else
                    {
                        printf(STDERR "%s: Too Few Args\n",$app_name);
                        $badArgs = TRUE;
                    }
                }
                elsif ($secondL eq 'o') # output file
                {
                    if ( ($i + 1) <= $argc )
                    {
                        $i++;
                        $out_file  = $argv[$i];
                        print "\nOutput file name is $out_file\n";
                    }
                    else
                    {
                        printf(STDERR "%s: Too Few Args\n",$app_name);
                        $badArgs = TRUE;
                    }
                    # change output FILE
                }
                elsif ($secondL eq 'u') # user
                {
                    if ( ($i + 1) <= $argc )
                    {
                        $i++;
                        $signing_usr  = $argv[$i];
                        print "\nSigning user is $signing_usr\n";
                    }
                    else
                    {
                        printf(STDERR "%s: Too Few Args\n",$app_name);
                        $badArgs = TRUE;
                    }
                }
                elsif ($secondL eq 'a') # auth type
                {
                    if ( ($i + 1) <= $argc )
                    {
                        $i++;
                        $auth_type  = $argv[$i];
                        print "\nSigning auth type is $auth_type\n";
                    }
                    else
                    {
                        printf(STDERR "%s: Too Few Args\n",$app_name);
                        $badArgs = TRUE;
                    }
                }
                elsif ($secondL eq 'd') # debug mode
                {
                    if ( ($i + 1) <= $argc )
                    {
                        $i++;
                        $debug  = $argv[$i];
                        print "\nDebug mode is $debug\n";
                    }
                    else
                    {
                        printf(STDERR "%s: Too Few Args\n",$app_name);
                        $badArgs = TRUE;
                    }
                }
                else
                {
                    printf(STDERR "%s: Unsupported option \"%s\"\n",$app_name,$argv[$i]);
                    $badArgs = TRUE;
                }
            }
            else
            {
                printf(STDERR "%s: more than one input filenames: \"%s\"\n", $app_name, $argv[$i]);
                $badArgs = TRUE;
            }
        } # End for($i)
    } # End if(argc)

    # Skip this check if input errors have been identified; same below
    if ($badArgs ne TRUE)
    {
        # Check parameters to ensure that the combinations are valid
        if( $pckg_name eq "" )
        {
            print "ERROR: No package name specified\n";
            $badArgs = TRUE;
        }
        if( $pckg_ver eq "" )
        {
            print "ERROR: No package version specified\n";
            $badArgs = TRUE;
        }
        if( $signing_key eq "" )
        {
            print "ERROR: No signing key specified\n";
            $badArgs = TRUE;
        }
        if( $out_file eq "" )
        {
            print "ERROR: No out file specified\n";
            $badArgs = TRUE;
        }
        if( $fw_file eq "" )
        {
            print "ERROR: No firmware file specified\n";
            $badArgs = TRUE;
        }
    }
    # Output error and help if a parameter combination is invalid
    if ($badArgs)
    {
        printf (STDERR "%s: Invalid command line argument(s)\n",$app_name);
        printHelp(); # This sub does not return
	exit 0;
    }
    return 0;
}


#Fills the date in GeneralizedTime format RFC5280
sub fillDate {

    my $now = time();
    my $mytime = strftime('%Y%m%d%H%M%SZ', gmtime($now));
    $$payload{'Date'} = $mytime;
}


#Calculates measurement and fill into data structure
sub calculateMeasurements {

    my $hash_data;
    my $meas_node = $$payload{'ReferenceMeasurements'};

    system("$G4XFWUTIL hash -ready -f $fw_file -bl -o bl.bin");
    system("$G4XFWUTIL hash -b bl.bin -o bl_hash.bin -sha3 512");
    system("base64 -w 0 bl_hash.bin > $bl_hash_file");
    open my $bl_hash_fh,'<',$bl_hash_file or die "File '$bl_hash_file' can't be opened"; 
    $hash_data= readline($bl_hash_fh);
    close $bl_hash_fh;

    chomp($hash_data);
    $$meas_node[0]{'Measurement'} = $hash_data;

    system("$G4XFWUTIL hash -ready -f $fw_file -smm -o smm.bin");
    system("$G4XFWUTIL hash -b smm.bin -o smm_hash.bin -sha3 512");
    system("base64 -w 0 smm_hash.bin > $smm_hash_file");
    open my $smm_hash_fh,'<',$smm_hash_file or die "File '$smm_hash_file' can't be opened"; 
    $hash_data= readline($smm_hash_fh);
    close $smm_hash_fh;

    chomp($hash_data);
    $$meas_node[1]{'Measurement'} = $hash_data;
}


#Convert into jwt foramt RFC7519
sub generateJWT {
    my $json = JSON->new;
    my $jwt_data = $json->encode($payload);
    my $jwt_head = $json->encode($header);

    #generate header and payload part of measurement file
    system("printf '$jwt_head' | base64 -w 0 | sed -e 's/+/-/g' -e 's/\\//_/g' -e 's/=//g' > $out_file");
    system("printf . >> $out_file");
    system("printf '$jwt_data' | base64 -w 0 | sed -e 's/+/-/g' -e 's/\\//_/g' -e 's/=//g' >> $out_file");

    #generate the signature
    #Do not delete temp_folder as it contains certificate file and public key needed for JWT signature verification
    system("openssl dgst -binary -sha384 $out_file > sha.bin");
    system("$SigningUtil -disableHashing -pubKeyId $signing_key -fname sha.bin -tmpDir $tmp_folder -debug -authType $auth_type -user $signing_usr");

    #append the signature to measurement file
    #ECDSA signature used in JWT needs to have only R and S concatenated (Refer RFC7518 Section 3.4)
    system("printf . >> $out_file");
    system("openssl asn1parse -inform DER -in $tmp_folder/sha.bin.sigEC | grep -o \"[0-9|A-F]*\$\" | perl -p -e 's/\\n//' > $sign_RS_file");
    system("cat $sign_RS_file | xxd -p -r | base64 -w 0 | sed -e 's/+/-/g' -e 's/\\//_/g' -e 's/=//g' >> $out_file");
}

sub copyCertificate {

    if( $debug eq "1" )
    {
        print("Debug mode. Do not copy certificate file...\n");
    }
    elsif ( $^O eq "linux" )
    {
        #In the Linux based build/release, this is taken care by the build scripts
        print("Linux build. Do not copy the certificate file...\n");
    }
    else
    {
        #untar the resource file
        system("tar -xzvf $resource_file");

        #copy the certificate to resource folder
        system("cp $tmp_folder/$signing_key.cert.pem resource/Measurement.cert.pem");

        #tar the resource folder and cleanup
        system("tar -czvf $resource_file resource");
        system("rm -rf resource");
    }
}

sub main ()
{
    #Use local Signing utility when available
    if (-e $SigningUtil)
    {
        $SigningUtil = './'.$SigningUtil;
    }

    parseParams();
    fillDate();
    calculateMeasurements();
    generateJWT();
    copyCertificate();
}


{
    # start the program (emulate "c" structure)
    main();

    # Normal exit
    exit 0;
}
