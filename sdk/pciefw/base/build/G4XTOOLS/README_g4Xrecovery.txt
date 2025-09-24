
Atlas: g4Xrecovery utility:

===================================================================================================

(*) This utility does not support A0 chips for PCI Interface. 
    Either you will have to use SDB mode or use 0.17.0.0 for PCI interface.

On Windows Platform, 
	- FTDI based USB Dongles (Incl. Broadcom/Avago/LSI Dongles) must have changed the latency reduced in Device Manager.
		o Device Manager --> Right click on COM (appropriate USB) --> Properties--> Port Settings --> Advanced
		o Under BM Options reduce Latency Timer (msec) to lowest value for better & optimal performance.
	- Keyspan has different chip than FTDI based chips. 
 		o Modify in Device Manager to have the Faster performance & Bulk data transfer.
		o These options can be located in Device Manager --> Right Click on COM --> Port Settings --> Advanced

===================================================================================================

Usage of the utility:

Using Debug Serial interface,
g4Xrecovery -sdb <com port> [Command Name]

Using PCIe interface,
g4Xrecovery --list
g4Xrecovery -i <index> [command name]

eg:

   g4Xrecovery -sdb com1 reset -wd
   g4Xrecovery -sdb com1 erase -f -s
   g4Xrecovery -sdb com1 dl -f pci4arm.fw

For Atlas, both sdb and pcie are supported. Ensure that sliff drivers are present before using pcie mode. 
Refer sdrv folder for details.

Note on Windows Sliff driver signing:

Windows Sliff driver is a WHQL signed driver from Microsoft. As it is a WHQL signed driver, It does not expire. Even though the certificate validity is till 12/16/2023, It is not an expired certificate and can be used and loaded fine.

===================================================================================================


Known Limitations:

1) Performing any operations on SPI flash will stop & start the ARM processor, thus it will disrupt the host link and can cause system halt or configuration change or reboot, if not taken care properly. Xrecovery is supported as a recovery tool for bricked devices. 
   It should not be used on operational device connected in local Host machine.

2) Sometimes CS1/CS0 is accessing same regions of flash for Atlas.

3) There are additional parameters checking and new library integrated for SPI. This causes some delays and is known comparing the previous versions.

4) The older Sliff driver will no longer work. The new drivers must be used.

5) If the firmware for the active region has been erased, the version for the current image will not be available, which is expected.

6) If pcieDiagDisable bit is set in SBR, 
    -Base mode hard secure PCIe interface using BAR0 can not be used. 
    -Base+FW mode hard secure PCIe interface using BAR0 can not be used but PCIe interface using MPT EP can be used ( this requires loading MPT driver). 

7) When switch is in Synthetic mode, BAR access is blocked and hence tool will not discover switch via PCIe interface.

8) In SDB/PCIe mode, Accessing memory or any register when firmware is running is valid only in certain scenarios such as download / erase operations and is invalid in rest of the operations.

9) In the multi host environment via SDB mode, Tool will not display the host port as we will not be able to read the config pages and hence association for the host ports to the DS ports cannot be made.

10) After downloading firmware image in a recovery mode, Power cycle is required for changes to take effect.

11) For PEX88000, Ports 116 and 117 are special ports and are not the same as other ports. As these ports are not part of E00E page, Differences w.r.t display/consistency is expected with these ports.

12) Via In-band, The watchdog based reset is supported only for testing purposes.

13) Execution of lane margining operation on multiple lanes at once on a host port should not be issued repeatedly. 

14) One to one comparison of properties / values between the JSON formatted output and non JSON output cannot be done.

15) If the logs captured from firmware such as trace, logs etc. has a line feed character then tool will display a new line subsequently as the line feed is a control character to indicate the end of a line of text and the start of a new line.
