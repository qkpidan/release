
g4Xflash:
------------------

Utility works using the Inband SCSI communication. User must have a valid/required drivers installed.


Limitations:
-------------------------------------------------

1) After performing "erase" operations on any of the active regions, user must perform the system power cycle. Otherwise, the erased regions will be continued to use as an Active region which may cause unknown behavior

2) If pcieDiagDisable bit is set in SBR, 
    -Base mode hard secure PCIe interface using BAR0 can not be used. 
    -Base+FW mode hard secure PCIe interface using BAR0 can not be used but PCIe interface using MPT EP can be used ( this requires loading MPT driver). 

3) When switch is in Synthetic mode, BAR access is blocked and hence tool will not discover switch via PCIe interface.

4) After downloading firmware image in a recovery mode, Power cycle is required for changes to take effect.

5) One to one comparison of properties / values between the JSON formatted output and non JSON output cannot be done.
