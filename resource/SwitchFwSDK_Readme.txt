-------------------------------------------------------------------------------
                  Broadcom PEX89000 Switch Firmware SDK
                              README
-------------------------------------------------------------------------------

Overview
--------
The Switch FW SDK consists of Firmware that is used for PEX89000 series
PCIe Switches. It consists of object libraries, build scripts and
configuration data. The SDK provides a set of APIs that can be used to program
the switch, customize FW startup and configuration.

Additionally pre-built FW binary image(s) are included in the following format 
for every supported platform in the SDK release.
  1) a release build which can run from flash (a .fw file)


-------------------------------------------------------------------------
Firmware Flash and Configuration Change Instructions for Atlas2 B0 Silicon
-------------------------------------------------------------------------

To flash the firmware over SDB using g4Xrecovery from XTools:

	PEX89000 B0> dl -f <FW image for the platform>

	Upon successful programming of the flash, reset the platform for the FW to 
	take affect. The CLI welcome banner will be displayed once the FW boots up.

	Refer to XTools' user guide for detailed usage syntax and programming via 
	in-band interfaces.

To update custom NVDATA (modified XML) or Custom HW Configuration:

	To incorporate custom NVDATA or SBR settings in an existing firmware
	binary (.fw file), use the custom_image.pl script. This option
	can only be used with flash-based firmware. To view the usage syntax and examples,
	run custom_image.pl script without any arguments (e.g. 'perl custom_image.pl')

	The custom image creation procedure uses an Xtools utility called 'g4Xmfg'
	to convert NVDATA/SBR XML files to a binary format prior to building the FW image.
	This tool is part of the Xtools release package.

Please note: Broadcom does not provide any utility to generate PLDM compliant firmware.
In case PLDM compliant firmware is required, PLDM header has to be added after the image 
has been updated to represent the user platform for SBR, Config pages and signed by customer key.

-------------------------------------------------------------------------------
Switch Firmware SDK Release Version scheme
-------------------------------------------------------------------------------
The release version is in the format of A.B.C.D where

A = Customer/OEM Code
    #0          - Generic SDK
    #1          - Reserved
    #2          - Generic VS binary
    #3-4        - Broadcom Reserved
    #5-252      - Reserved for OEMs
    #253-255    - Broadcom internal use

B = Release Phase/GCA
    #0          - Customer initial GCA
    #1-255      - Phase release number

C = Build Version/Point Releases
    #0          - GCA
    #1-99       - Reserved for point releases
    #100-255    - Pre-Alpha/Alpha/Beta releases

D = Developer Version
    #0          - official releases
    #1-255      - Broadcom internal development builds for debug

Copyright
---------
Switch Firmware SDK
Copyright(c) 2022-2023 Broadcom Inc.
