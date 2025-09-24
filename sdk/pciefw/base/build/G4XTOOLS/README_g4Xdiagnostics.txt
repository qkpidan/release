
g4Xdiagnostics:
------------------

Diagnostics works using the Inband SCSI communication. User must have a valid/required drivers installed.

Note on Windows Sliff driver signing:

Windows Sliff driver is a WHQL signed driver from Microsoft. As it is a WHQL signed driver, It does not expire. Even though the certificate validity is till 12/16/2023, It is not an expired certificate and can be used and loaded fine.


Limitations:
-------------------------------------------------

(*) After performing "erase" operations on any of the active regions, user must perform the system power cycle. Otherwise, the erased regions will be continued to use as an Active region which may cause unknown behavior

(*) When the user is changing the SAS address of the Expander Device (By downloading Mfg image or SAS address command or by any other modes), upon change Reset will be issued internally. After this reset, the device might take time to rediscover depending on the topology. If the device is not found immediately after the reset, user is expected to wait until the device appears online. This is expected behavior. 
	
(*) Using Diagnostic CLI command, user should not perform any type of reset. This will cause the SCSI device to get reset without the knowledge of Inband and may cause tool to unknown behavior.

(*)Diagnostic CLI commands also does not support any Buffer specific Commands which uses interactive buffer transmissions such as Xmodem.

(*)During the execution of "cli" command, there are control characters which are coming from the Firmware are for teraterm. These can't be handled. Control characters may get printed as a "ASCII" for unknown characters. These are expected.

(*)Diagnostic CLI commands cannot be executed in parallel. This is a limitation in the FW itself.

(*)For Atlas, manufacturing information shown in "show" command such as Serial numbers are extracted from Config Pages

(*) Sometimes CS1/CS0 is accessing same regions of flash for Atlas.

(*) There are additional parameters checking and new library integrated for SPI. This causes some delays and is known comparing the previous versions.

(*)The OEM can override the slot number from default and we will not be able to get the overridden values as they will not be reflected in the config page. Tools will still be displaying the default ones.

(*)If new config pages are newly added by FW without tools's knowledge, cfg dumpall will display them with the relevant page IDs but the name of all the pages may not be available.

(*)Port properties when obtained through inband will be limited when compared to pcie/sdb. Whatever data we are able to fetch, will be displayed otherwise will indicate "-". For this reason, a one to one mapping with fwcli command or with pcie mode is not recommended.

(*)In case of base mode, more than one hostport will not be supported. 

(*) Floating point operations within the UEFI environment is not recommended always. As per the limitation with respect to using floating point for the variables, we have done Celsius/fahrenheit calculation using only integers.

(*) If sbr is not present/not configured, and if there is requirement to recover, it is recommended to use SDB. pcie may not be in a optimal state. g4Xdiagnostics works well only if sbr is intact. Appropriate SBR image should be used which matches the clock settings of the board.

(*)In Windows, Otc command will not append data if file is already existing, instead an error will be thrown. This is because mkdir command itself does not have this option in Windows.

(*) Performing any operations on SPI flash will stop & start the ARM processor, thus it will disrupt the host link and can cause system halt or configuration change or reboot, if not taken care properly.

(*) If pcieDiagDisable bit is set in SBR, 
    -Base mode hard secure PCIe interface using BAR0 can not be used. 
    -Base+FW mode hard secure PCIe interface using BAR0 can not be used but PCIe interface using MPT EP can be used ( this requires loading MPT driver). 
 
(*) When switch is in Synthetic mode, BAR access is blocked and hence tool will not discover switch via PCIe interface.

(*) In SDB/PCIe mode, Accessing memory or any register when firmware is running is valid only in certain scenarios such as download / upload / erase operations and is invalid in rest of the operations.

(*) For PEX88000, Ports 116 and 117 are special ports and are not the same as other ports. As these ports are not part of E00E page, Differences w.r.t display/consistency is expected with these ports.

(*) Via In-band, The watchdog based reset is supported only for testing purposes.

(*) Execution of lane margining operation on multiple lanes at once on a host port should not be issued repeatedly. 

(*) One to one comparison of properties / values between the JSON formatted output and non JSON output cannot be done. 

(*) For PEA commands supporting the UART interface, DeviceId will be listed as 'PEXAB000' as the IPAL interface does not support reading the revision and lane information, in which "AB" is the switch generation such as 89,90, etc. 

(*) For Atlas2 switch, the comparison between the configuration space read via in-band (MPI/PCI/SDB) vs the configuration space read via OOB(I2C) mode is valid given the switch is in either "BSW" or "BSW + Firmware" mode of operation.
    - In synthetic mode of operation the switch FW synthesizes the DS ports, the physical PCIe configuration space and the virtual PCIe Configuration space may not match(generally is expected to differ). 

Note: As mentioned previously, some commands which were in g4Xrecovery temporarily have now been moved to diagnostics (like port, ltssm etc). Diagnostics now supports sdb and pcie mode. For pcie interface, ensure that drivers present in sdrv folder are installed. 
Note: Windows Sliff driver is a WHQL signed driver from Microsoft. As it is a WHQL signed driver, It does not expire. Even though the certificate validity is till 12/16/2023, It is not an expired certificate and can be used and loaded fine.
