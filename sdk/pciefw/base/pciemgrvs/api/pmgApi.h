/***************************************************************************
 *                                                                         *
 *  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  pmgApi.h
 *          Title:  PCIe Manager API master include file
 *     Programmer:  Sam Abu-Nassar
 *  Creation Date:  March 28, 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  09/30/24  SH   DCSG01801701: Added pmg API for modifying link speed, and initaiting link retrain
 *  09/10/24  RH   DCSG01787804: Moved smDetermineSwInstanceID to pmgMgApi
 *                               and renamed it pmgiGetSwInstanceId
 *  09/10/24  MG   DCSG01765244: Added pmgiReportPerfDataTask to add entries to event buffer
 *  08/12/24  MG   DCSG01758733: Moved pmgiGetSwitchInstanceId to pmgMgrFn
 *  08/08/24  MG   DCSG01743826: Add funtions for getting number of entries in H2G and G2H
 *  08/01/24  SYI  DCSG01770020: Revert DCSG01704664 coredump on error feature
 *  09/03/24  VPK  DCSG01744004: Added declaration for pmgiGetMptAssignedHostPort
 *  08/08/24  SR   DCSG01722819: Add API definitions for applying LTR values for a host
 *  08/12/24  MG   DCSG01758733: Moved pmgiGetSwitchInstanceId to pmgMgrFn
 *  08/08/24  MG   DCSG01743826: Add funtions for getting number of entries in H2G and G2H 
 *  07/24/24  KD   DCSG01760408: Update the pmgInsertMcpuMsgRcvdList call with message source
 *                               address type parameter.
 *  07/10/24  MG   DCSG01756521: Added function for querying switch InstanceId
 *  07/16/24  SR   DCSG01753836: Update the pmgInsertMcpuMsgRcvdList call with message length
 *                               parameter.
 *  06/24/24  HN   DCSG01704664: Added the functions to get and set the coredumponerror values
 *  06/13/24  GH   DCSG01728505: Add debug CLI cmd pmgiSeedCounters
 *  06/13/24  MG   DCSG01635973: Added query entry functions for G2H and H2G
 *  06/03/24  LT   DCSG01705518: Add API to retrieve PEX tag SB timer value
 *  05/20/24  LT   DCSG01709554: Add API to clear tag SB timeout status
 *  05/03/24  VPK  DCSG01654167: Added functions for error injection
 *  05/13/24  SS   DCSG01705416: Add API to get the switch ID
 *  05/16/24  SYI  DCSG01609958: Add debug CLI command for hot plug failure entry
 *  03/11/24  SS   DCSG01634770: Add API to get OEM family Id check control flag
 *  02/23/24  SYI  DCSG01661695: CSET DCSG01638978: Add param to pmgiQueryNextIdTrapInfo
 *  02/02/24  KB   DCSG01599727: Add prototype for API to enable or disable a
 *                               port
 *  12/28/23  SS   DCSG01611373: Update pmgiQueryDsIoDeviceList to have a parameter to
 *                               get all the devices or only EndPoints in the list
 *  11/15/23  MG   DCSG01572600: added pmgiGetNumAdditionalBusesIdTrap prototype
 *  11/08/23  SYI  DCSG01597638: CSET DCSG01581885: Add pmgiIsPortLinkUp prototype
 *  10/09/23  SS   DCSG01545729: Add API to get port properties in base mode
 *  09/27/23  KB   DCSG01580475: Add API to get TLP FIFO details
 *  08/07/23  SYI  DCSG01541472: CSET DCSG01532070: Modify pmgiGetInBound prototype
 *  04/24/23  SYI  DCSG01465652: Remove Atlas1 query domain list and remote EP routine
 *  02/10/23  LT   DCSG01314161: Add API to support vDSP binding/unbinding
 *  02/02/23  SYI  DCSG01417187: CSET DCSG01411379: Add NotAllPorts support
 *                 for query DS port
 *  01/23/23  ASV  DCSG01385634: Infrastructure for SMAPI unified message
                   headers and payload.
 *  11/02/22  ASV  DCSG01329196: Add an API to query station-wide perf counters
 *  11/02/22  SYI  DCSG01352580: Add prototype for new addrtrap utility routine
 *  03/31/22  MS   DCSG01132838: CSET DCSG01113388: Add extended APIs for
 *                 DS port assign/release
 *  03/24/22  MS   DCSG01131506: CSET DCSG01113394: Added API to check if a
 *                 port is a DS port
 *  03/15/22  SR   DCSG01161533: Modify function header note section in pmgiBswQueryDsPort.
 *  02/10/22  SYI  DCSG01113340: CSET DCSG00969149: Add DLUT register access function
 *  02/02/22  GH   DCSG01113346: (CSET) Add CLI command to display trap registers
 *  01/06/22  AKH  DCSG01111304: Add APIs to read and write PCIe register,
 *                 and pmgiQueryEpDevProp() API
 *  01/04/22  JA   DCSG01101852: Add new API to get max linkWidth for a port
 *  10/25/21  MC   DCSG01067621: Add pmgiBswQueryPortLinkCap() API
 *  09/27/21  KB   DCSG01046738: Update doxygen documentation
 *  08/20/21  PT   DCSG00435636: Add supporting APIs for station reconfiguration
 *  08/09/21  SYI  DCSG01012195: Add function prototype for pmgiSendMcpuMsgResponse
 *  08/03/21  KB   DCSG00946465: Add API to register MCTP notification
 *                 function on MPT bus change
 *  05/28/21  VP   DCSG00966203: Update due to PMG_SW_MODE_BASE_WITH_FW ->
 *                 PMG_SW_MODE_BASE rename
 *  04/23/21  DC   DCSG00815504: Port Fabric support from 4.4
 *  04/16/21  DC   DCSG00815508: Add fabric support functions
 *  01/02/20  KF   PEXSW-1564: Add Station parameter to ResetRamErrCnt
 *  12/12/19  PS   PEXSW-1468: Add parameter to pmgiShutdown()
 *  05/20/19  SAN  PEXSW-100: Update due to rename of PMG_PCIE_MPT_PROP
 *  04/30/19  PU   PEXSW-682: Add pmgiQuerySwitchProp API
 *  01/21/19  SAN  PEXSW-135: Add new APIs to assign/release DS to/from hosts
 *  01/17/19  PU   PEXSW-713: Add include file pmgMcpuMsgTypes.h for MCPU Messages
 *  01/30/18  KAM  SCGCQ01576122: Added pmgiMcpuMsgFree(), pmgiMcpuMsgRegister(),
 *                 and pmgiMcpuMsgUnregister().
 *  12/18/17  KAM  SCGCQ01232381: Added support for MCPU messaging
 *  11/02/17  SS   SCGCQ01049487: Added support for error counters
 *  06/21/17  BP   SCGCQ01289013: Added pmgiGetMptProp()
 *  03/06/17  BP   SCGCQ01212526: Added support for base mode operation
 *  11/07/16  BP   SCGCQ01205045: Added pmgiGetOperatingMode()
 *  09/08/16  SAN  SCGCQ01152325: Updates due to Dragon->Atlas changes
 *  04/19/16  BP   SCGCQ01051249: Cleaned up Doxygen tags.
 *  03/10/16  SAN  SCGCQ01045806: Add APIs for port & device properties
 *  02/20/16  SAN  SCGCQ00868570: Incoporate options from PCIe Manager config pages
 *  02/16/16  JM   SCGCQ01025147: Add support for PCIe Performance counters
 *  10/23/15  KAM  SCGCQ00938813: Add tracing support
 *  10/07/15  SAN  SCGCQ00928550: Add API for dynamic chip configuration change
 *  09/29/15  AC   SCGCQ00867355: Added Doxygen support
 *  03/28/15  SAN  SCGCQ00843279: Initial version
 *
 * Description
 * ------------
 *  The PCIe Manager public API include file
 *
 *-------------------------------------------------------------------------
 */


#if !defined PMG_API_H
#define PMG_API_H


/** @addtogroup pmgapi PCIe Manager API routines
 *  @{ */


/* Include files */
#include "pmgTypes.h"
#include "pmgRegDefs.h"
#include "pmgMcpuMsgTypes.h"


/*****************************************
 * FUNCTIONS
 ****************************************/

/**
 *
 * @Name:   pmgiSetSwitchConfig()
 *
 * @Description: Puts the chip into the desired switch mode of operation & sets
 *               it up based on configuration options.
 *
 * @param PtrGblOpt - Pointer to a variable length structure that contains switch
 *                    configuration, global options, & per-port properties.
 * @param BuffSize - A 32-bit value specifying the size of the structure.
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 * @note This function must be called before any other PCIe Manager API calls as
 *       well as prior to initialization of any other chip modules. The implementation
 *       requires a reset of the PEX stations, which will reset other parts of the
 *       chip as well. Any prior initialization will be lost.
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
PMG_STATUS
pmgiSetSwitchConfig(
    PMG_CFG_PAGE_GLOBAL_OPT *PtrGblOpt,
    U32                      BuffSize
    );


/**
 *
 * @Name:   pmgiInit()
 *
 * @Description: Intializes the PCIe Manager module & sets the configuration for
 *               hosts, which determines their synthetic tree & device assignments.
 *
 * @param PtrHostOpt - Pointer to a variable length structure that contains
 *                     synthetic configuration options for one or more host ports.
 * @param BuffSize - A 32-bit value specifying the size of the structure.
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 * @note This function calls numerous other initialization functions. If any fail,
 *       their returned PMG_STATUS error code will be returned for this function.
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
PMG_STATUS
pmgiInit(
    PMG_CFG_PAGE_HOST_SYNTH_OPT *PtrHostOpt,
    U32                          BuffSize
    );


/**
 *
 * @Name:   pmgiShutdown()
 *
 * @Description: Shuts down the PCIe Manager module & releases resources
 *
 * @param PtrContext - Context parameter registered with callback
 *
 * @note This function may be called to perform cleanup at SOD, if PCIe
 *       manager initialization fails for any reason.
 *
 *****************************************************************************/
void
pmgiShutdown(
    void *PtrContext
    );


/**
 *
 * @Name:   pmgiGetOperatingMode()
 *
 * @Description: Indicates the current operating mode of the device, either
 *               Smart Switch Mode or Base Mode.
 *
 * @retval #PMG_SW_MODE_BASE
 * @retval #PMG_SW_MODE_SMART_SWITCH
 *
 *****************************************************************************/
PMG_SW_MODE
pmgiGetOperatingMode(
    void
    );


/**
 *
 * @Name: pmgiGetSwitchId()
 *
 * @Description: Return the PMG_SWITCH_ID for the local switch which include the
 *               fabric identifiers (domain ID and switch number).
 *
 * @return PMG_SWITCH_ID - Structure describing the domain ID and switch number
 *                         of the switch
 *
 *****************************************************************************/
PMG_SWITCH_ID
pmgiGetSwitchId(
    void
    );


/******************************************************************************
 *
 * @Name: pmgiGetSwitchIdAddress()
 *
 * @Description: Return the PMG_SWITCH_ID for the local switch which include the
 *               fabric identifiers (domain ID and switch number).
 *
 * @return PMG_SWITCH_ID - Structure describing the domain ID and switch number
 *                         of the switch
 *
 *****************************************************************************/
PTR_PMG_SWITCH_ID
pmgiGetSwitchIdAddr(
    void
    );


/**
 *
 * @Name: pmgiGetSwitchNumber()
 *
 * @Description: Return the switch number  for the local switch.
 *
 * @return U8 - switch number of the switch
 *
 *****************************************************************************/
static INLINE U8 pmgiGetSwitchNumber( void ) {
    PMG_SWITCH_ID switchId = pmgiGetSwitchId();
    return( switchId.u.DN.Number );
}


/**
 *
 * @Name: pmgiGetSwitchDomain()
 *
 * @Description: Return the switch domain ID for the local switch.
 *
 * @return U8 - Domain ID of the switch
 *
 *****************************************************************************/
static INLINE U8 pmgiGetSwitchDomain( void ) {
    PMG_SWITCH_ID switchId = pmgiGetSwitchId();
    return( switchId.u.DN.Domain );
}

/*******************************************************************************
 *
 * @Name: pmgiGetSwInstanceId()
 *
 * @Description: Reads the multiswitch firmware update page and populates InstanceId
 *
 * @param PtrMultiSwitchConfigPage - contents of the MFG page
 * @param PtrInstanceId - the input to be populated based on the method option chosen in MFG
 *
 * @return PMG_STATUS
 * @retval PMG_STATUS_SUCCESS
 * @retval PMG_STATUS_NULL_PARAM      - Input parameters are null
 * @retval PMG_STATUS_DISABLED        - The feature is disabled
 * @retval PMG_STATUS_FAILED          - Failed to read the MFG page
 *******************************************************************************/
PMG_STATUS
pmgiGetSwInstanceId(
    void **PtrMultiSwitchConfigPage,
    U16 *PtrInstanceId
    );

/**
 *
 * @Name: pmgiQuerySwitchProp()
 *
 * @Description: Return the properties of the switch.
 *
 * @param PtrSwProp - Pointer to a PMG_SWITCH_PROP structure to copy the
 *                    Switch properties.
 *
 * @retval PMG_STATUS_SUCCESS - Port properties were returned successfully
 * @retval PMG_STATUS_NULL_PARAM - One or more required parameters is NULL
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
PMG_STATUS
pmgiQuerySwitchProp(
    PMG_SWITCH_PROP *PtrSwProp
    );


/**
 *
 * @Name:   pmgiGetPortMask()
 *
 * @Description: Returns the port mask based on requested filter, one bit for each port.
 *
 * @param Filter - One of the following values from PMG_PORT_MASK_FILTER:
 *                      - PMG_PORT_MASK_FILTER_HOST
 *                      - PMG_PORT_MASK_FILTER_DOWNSTREAM
 *                      - PMG_PORT_MASK_FILTER_ENABLED
 * @param PtrPortMask - Pointer to a PMG_PORT_MASK structure that will contain the
 *                      resulting port mask. A value of 0 in the port's bit position
 *                      denotes an error or port does not match the provided filer. A
 *                      value of 1 indicates the port is enabled and matches the filter.
 *
 * @retval PMG_STATUS_SUCCESS - The port mask was returned successfully
 *
 * @note Use PMG_PORT_MASK_xxx macros to access the port mask structure
 *
 *****************************************************************************/
PMG_STATUS
pmgiGetPortMask(
    PMG_PORT_MASK_FILTER  Filter,
    PMG_PORT_MASK        *PtrPortMask
    );


/**
 *
 * @Name:   pmgiQueryPortProp()
 *
 * @Description: Returns the properties of the specified port
 *
 * @param PortNum     - Port number of an enabled port to get properties for
 * @param PtrPortProp - Pointer to a PMG_SW_PORT_PROP structure to hold the properties
 *
 * @retval PMG_STATUS_SUCCESS - Port properties were returned successfully
 * @retval PMG_STATUS_DISABLED - The specified port is disabled
 * @retval PMG_STATUS_NULL_PARAM - One or more required parameters is NULL
 * @retval PMG_STATUS_INVALID_PORT - The port number is outside range of valid ports
 * @retval PMG_STATUS_INVALID_STATE - The operating mode is not PMG_SW_MODE_SMART_SWITCH
 *
 * @note This function only operates in smart switch mode.
 *       It has multiple returns.
 *
 *****************************************************************************/
PMG_STATUS
pmgiQueryPortProp(
    U8                PortNum,
    PMG_SW_PORT_PROP *PtrPortProp
    );


/**
 *
 * @Name:   pmgiQueryDsFirstDevType()
 *
 * @Description: Fetch first PCIe P2P or EP device under internal DSP and return back PcieDevType
 *
 * @param DsPortNum      - Port number of an internal downstream port
 * @param PtrPcieDevType - Pointer to pass back PcieDevType used by caller
 *                         field only valid with PMG_STATUS_SUCCESS
 *
 * @retval PMG_STATUS_SUCCESS       - First PCIe device is found and PtrPcieDevType is valid
 * @retval PMG_STATUS_INVALID_PORT  - The port number is outside range of valid ports or
 *                                    is not an internal downstream port
 * @retval PMG_STATUS_INVALID_STATE - The operating mode is not PMG_SW_MODE_SMART_SWITCH
 *
 * @note This function only operates in smart switch mode.
 *       It has multiple returns.
 *
 *****************************************************************************/
PMG_STATUS
pmgiQueryDsFirstDevType(
    U8  DsPortNum,
    U8 *PtrPcieDevType
    );


/**
 *
 * @Name:   pmgiQueryDsIoDeviceList()
 *
 * @Description: Returns the list of devices underneath the specified downstream port
 *
 * @param DsPortNum         - Port number of an internal downstream port
 * @param PtrDeviceList     - Pointer to a PMG_DS_IO_DEVICE_LIST structure to contain
 *                            the device list properties and device GIDs
 * @param StructSize        - Total size of the structure pointed to by PtrDeviceList
 * @param AllowAllPcieDevs  - When this is set, all the devices underneath the specified
 *                            downstream port are included in the list. Otherwise it
 *                            returns only the EndPoint devices; any intermediate switch
 *                            devices are not included.
 *
 * @retval PMG_STATUS_SUCCESS - Downstream device list was returned successfully
 * @retval PMG_STATUS_NULL_PARAM - One or more required parameters is NULL
 * @retval PMG_STATUS_INVALID_DATA - The PMG_DS_IO_DEVICE_LIST structure buffer is not
 *                                   large enough to contain at least the required values.
 * @retval PMG_STATUS_INVALID_PORT - The port number is outside range of valid ports or
 *                                   is not an internal downstream port
 * @retval PMG_STATUS_BUFFER_TOO_SMALL - The supplied buffer is not large enough to
 *                                       contain the full list of devices
 * @retval PMG_STATUS_INVALID_STATE - The operating mode is not PMG_SW_MODE_SMART_SWITCH
 *
 * @note The passed in list structure is variable length in size, depending upon the
 *       additional memory allocated to store the list of devices. If the structure is
 *       not large enough to contain all the devices present under the downstream port,
 *       the function will populate the device list up to its allocated size and return
 *       an error code accordingly.
 * @note This function only operates in smart switch mode.
 *       It has multiple returns.
 *
 *****************************************************************************/
PMG_STATUS
pmgiQueryDsIoDeviceList(
    U8                     DsPortNum,
    PMG_DS_IO_DEVICE_LIST *PtrDeviceList,
    U32                    StructSize,
    BOOL                   AllowAllPcieDevs
    );


/**
 *
 * @Name:   pmgiQueryDsIoDeviceListRange()
 *
 * @Description: Returns the list of devices underneath the specified downstream port
 *               starting from device start index to device end index
 *
 * @param DsPortNum     - Port number of an internal downstream port
 * @param PtrDeviceList - Pointer to a PMG_DS_IO_DEVICE_LIST structure to contain
 * @param DevStartIndex - Device Start Index
 * @param DevEndIndex   - Device End Index
 *
 * @retval PMG_STATUS_SUCCESS - Downstream device list was returned successfully
 * @retval PMG_STATUS_NULL_PARAM - One or more required parameters is NULL
 * @retval PMG_STATUS_INVALID_DATA - The PMG_DS_IO_DEVICE_LIST structure buffer is not
 *                                   large enough to contain at least the required values.
 * @retval PMG_STATUS_INVALID_PORT - The port number is outside range of valid ports or
 *                                   is not an internal downstream port
 * @retval PMG_STATUS_INVALID_STATE - The operating mode is not PMG_SW_MODE_SMART_SWITCH
 *
 * @note This function only returns endpoint devices underneath the specified
 *       downstream port. Any intermediate switch devices are transparent and,
 *       therefore, not included in the list.
 * @note The passed in list structure is variable length in size, depending upon the
 *       additional memory allocated to store the list of devices.
 * @note This function only operates in smart switch mode.
 *       It has multiple returns.
 *
 *****************************************************************************/
PMG_STATUS
pmgiQueryDsIoDeviceListRange(
    U8                     DsPortNum,
    PMG_DS_IO_DEVICE_LIST *PtrDeviceList,
    U32                    DevStartIndex,
    U32                    DevEndIndex
    );


/**
 *
 * @Name:   pmgiQueryIoDeviceProp()
 *
 * @Description: Returns the properties of the specified I/O device
 *
 * @param DevGID        - Global ID of the I/O device to retrieve properties for
 * @param PtrDeviceProp - Pointer to a PMG_IO_DEVICE_PROP structure that will contain
 *                        the device properties
 *
 * @retval PMG_STATUS_SUCCESS - Downstream device list was returned successfully
 * @retval PMG_STATUS_NULL_PARAM - One or more required parameters is NULL
 * @retval PMG_STATUS_NOT_FOUND - No device found that matches the device GID
 * @retval PMG_STATUS_INVALID_STATE - The operating mode is not PMG_SW_MODE_SMART_SWITCH
 *
 * @note This function only operates in smart switch mode.
 *       It has multiple returns.
 *
 *****************************************************************************/
PMG_STATUS
pmgiQueryIoDeviceProp(
    U32                 DevGID,
    PMG_IO_DEVICE_PROP *PtrDeviceProp
    );


/**
 *
 * @Name:   pmgiGetPortType()
 *
 * @Description: Returns the type of the specified port
 *
 * @param PortNum - Port number of an enabled port to get properties for
 *
 * @retval PMG_SW_PORT_TYPE_DS - Downstream port
 * @retval PMG_SW_PORT_TYPE_HOST - Upstream port
 * @retval PMG_SW_PORT_TYPE_DISABLED - Port is disabled or port number is invalid
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
PMG_SW_PORT_TYPE pmgiGetPortType( U8 PortNum );


/**
 *
 * @Name:   pmgiIsPortDownstream()
 *
 * @Description: Checks if the specified port is downstream port or not
 *
 * @param PortNum - Port number of an enabled port to get properties for
 *
 * @retval TRUE - If the port is Downstream port
 * @retval FALSE - If the port is not a Downstream port
 *
 *****************************************************************************/
BOOL pmgiIsPortDownstream( U8 PortNum );


/******************************************************************************
 *
 * @Name:   pmgiIsPortLinkUp()
 *
 * @Description: Checks if the specified port is link up or down,
 *               user should only use this function with synthetic mode
 *
 * @param PortNum - Port number to query the link width
 *
 * @retval TRUE - If the port is link up
 * @retval FALSE - If the port is link down
 *
 *****************************************************************************/
BOOL pmgiIsPortLinkUp( U8 PortNum );


/******************************************************************************
 *
 * @Name:   pmgiClearPexSbTo()
 *
 * @Description: Check whether tag SB timeout status is set or not, if it's set
 *               clear the status
 *
 * @param PortNum - Port number related to PEX tag SB status
 *
 * @return none
 *
 *****************************************************************************/
void pmgiClearPexSbTo( U8 PortNum );


/******************************************************************************
 *
 * @Name:   pmgiGetPexTagSbTimerVal()
 *
 * @Description: retrieve the PEX tag SB timer value for the specified port
 *
 * @param PortNum - Port number related to PEX tag SB control register
 *
 * @return timer value(ms) from PEX tag SB control register
 *
 *****************************************************************************/
U32 pmgiGetPexTagSbTimerVal( U8 PortNum );


/******************************************************************************
 *
 * @Name:   pmgiDisableLink()
 *
 * @Description: Disable the link of the specified physical port
 *
 * @param PortNum - physical port number
 *
 * @return None
 *
 *****************************************************************************/
void pmgiDisableLink( U8 PortNum );


/******************************************************************************
 *
 * @Name:   pmgiEnableLink()
 *
 * @Description: Enable the link of the specified physical port
 *
 * @param PortNum - physical port number
 *
 * @return PMG_STATUS_SUCCESS           - Link speed updated successfully
 *         PMG_STATUS_INVALID_PARAMETER - Invalid link speed input given
 *
 *****************************************************************************/
PMG_STATUS pmgiModifyLinkSpeed( U8 PortNum, U8 LinkSpeed );

/******************************************************************************
 *
 * @Name:   pmgiSetLinkMaxTargetWidth()
 *
 * @Description: Set the target link width to x16 for given station
 *
 * @param stnNum - physical station number
 *
 * @return PMG_STATUS_SUCCESS           - Target width updated to x16 successfully
 *         PMG_STATUS_INVALID_PARAMETER - Invalid station number given
 *
 *****************************************************************************/
PMG_STATUS pmgiSetLinkMaxTargetWidth( U8 stnNum, U8 laneWidth);

/******************************************************************************
 *
 * @Name:   pmgiLinkRetrain()
 *
 * @Description: Initiate the link retraining to apply changed link config
 *
 * @param stnNum - physical station number
 *
 * @return PMG_STATUS_SUCCESS           - Link retraining initiated successfully
 *         PMG_STATUS_INVALID_PARAMETER - Invalid station number given
 *         PMG_STATUS_FAILED            - link retraining failed
 *
 *****************************************************************************/
PMG_STATUS pmgiLinkRetrain( U8 stnNum );

/**
 *
 * @Name:   pmgiBswQueryDsPort()
 *
 * @Description: Probes the devices underneath the specified downstream port
 *               to determine the bus/dev/func, slot number, and notAllPorts for use with
 *               SES while operating in base mode.
 *               NotAllPorts should be set when below internal DSP:
 *               1. Firmware find Fn0 to be Nvme and find out there may be more than one
 *                  Nvme function as FW only support reporting one Nvme port descriptor
 *                  for SES page 0xA
 *               2. Firmware find out external switch is connected
 *               This function works exclusively in base mode.
 *
 * @param DsPortNum           - Port number of an internal downstream port
 * @param[out] PtrNotAllPorts - Pointer to pass back to caller with NotAllPorts info
 * @param[out] PtrPciBDF   - Pointer to be populated with Bus/Dev/Func of the
 *                           first SES-compatible device found
 * @param[out] PtrSlotNum  - Pointer to be populated with the slot number
 *                           associated with DsPortNum
 * @param[out] PtrVendorId - Pointer to be populated with the vendor ID
 *
 * @retval PMG_STATUS_SUCCESS - Found a reportable SES element.
 * @retval PMG_STATUS_INVALID_STATE - Firmware is not running in base mode
 * @retval PMG_STATUS_NULL_PARAM - A null parameter was provided
 * @retval PMG_STATUS_INVALID_PORT - The port number is outside range of valid ports
 * @retval PMG_STATUS_NOT_FOUND - The port is not an active internal downstream port
 * @retval PMG_STATUS_INVALID_OBJECT - The detected device was not a reportable
 *                                     SES array device or device slot element
 * @retval PMG_STATUS_RETRY - The HOST enumeration is not yet done
 *
 * @note This function only operates in base mode.
 *       It has multiple returns.
 * @note Slot number will be always populated except when PMG_STATUS_INVALID_STATE,
 *       PMG_STATUS_NULL_PARAM and PMG_STATUS_INVALID_PORT errors are returned.
 *       For other error and successful cases, valid slot number will be populated.
 *
 *****************************************************************************/
PMG_STATUS
pmgiBswQueryDsPort(
    U8   DsPortNum,
    PU8  PtrNotAllPorts,
    PU16 PtrPciBDF,
    PU16 PtrSlotNum,
    PU16 PtrVendorId
    );


/**
 *
 * @Name:   pmgiQueryDsPort()
 *
 * @Description: Probes the devices underneath the specified downstream port
 *               to determine the bus/dev/func and slot number for use with
 *               SES. The information for the first SES-compatible device
 *               discovered is returned.
 *               NotAllPorts should be set when below internal DSP:
 *               1. Firmware find any functions to be Nvme and find out there may be more than
 *                  one Nvme function as FW only support reporting one Nvme port descriptor
 *                  for SES page 0xA or
 *               2. Firmware find out external switch is connected
 *               This function operates in both smart switch mode and base mode.
 *
 * @param DsPortNum        - Port number of an internal downstream port
 * @param[out] PtrNotAllPorts - Pointer to pass back to caller with NotAllPorts info
 * @param[out] PtrPciBDF   - Pointer to be populated with Bus/Dev/Func of the
 *                           first SES-compatible device found
 * @param[out] PtrSlotNum  - Pointer to be populated with the slot number
 *                           associated with DsPortNum
 * @param[out] PtrVendorId - Pointer to be populated with the vendor ID
 *
 * @retval PMG_STATUS_SUCCESS - Found a reportable SES element.
 * @retval PMG_STATUS_NULL_PARAM - A null parameter was provided
 * @retval PMG_STATUS_NO_RESOURCE - Memory allocation failed for endpoint list
 * @retval PMG_STATUS_NOT_FOUND - No endpoint exists under the downstream port
 * @retval PMG_STATUS_INVALID_OBJECT - The detected device was not a reportable
 *                                     SES array device or device slot element.
 *
 * @note Function has multiple returns
 *
 *****************************************************************************/
PMG_STATUS
pmgiQueryDsPort(
    U8   DsPortNum,
    PU8  PtrNotAllPorts,
    PU16 PtrPciBDF,
    PU16 PtrSlotNum,
    PU16 PtrVendorId
    );


/******************************************************************************
 *
 * @Name:   pmgiBindToVdsp()
 *
 * @Description: Bind the physical downstream port to the vDSP, which will
 *               share all endpoints under that downstream to the host.
 *               If the downstream port is already bound to another
 *               host, it must first be unbound.
 *
 *               This function waits until the DS and devices underneath are
 *               bound to host or given timeout expired, whichever occurs
 *               earlier.
 *
 *               The binding operation happens in deferred task and API returns
 *               PMG_STATUS_PENDING as long as binding operation is in progress.
 *               Once binding operation is completed, PMG_STATUS_SUCCESS will be
 *               returned. So, the caller can choose to poll this API until
 *               PMG_STATUS_SUCCESS is returned.
 *
 * @param PtrBindingReq   - Pointer to the binding command data structure
 *
 * @retval PMG_STATUS_SUCCESS - The downstream port was successfully bound
 * @retval PMG_STATUS_UNSUPPORTED - Chip is not in smart switch mode
 * @retval PMG_STATUS_INVALID_PORT - The host or downstream  port is invalid
 * @retval PMG_STATUS_IN_USE - The downstream port is currently bound to a host
 * @retval PMG_STATUS_FAILED - The binding operation failed due to mutex issue
 * @retval PMG_STATUS_PENDING - Devices under DS binding is still in progress
 *
 *****************************************************************************/
PMG_STATUS
pmgiBindToVdsp(
    PTR_BIND_UNBIND_CMD_INFO PtrBindingReq
    );


/******************************************************************************
 *
 * @Name:   pmgiUnBindVdsp()
 *
 * @Description: Unbind a downstream port from the vDSP it is currently
 *               bound to. Any endpoints under the downstream port that are
 *               shared to the host synthetic tree will be removed.
 *
 *               This function waits until the DS and devices underneath are
 *               unbound from host or given timeout expired, whichever occurs
 *               earlier.
 *
 *               The unbinding operation happens in deferred task and API returns
 *               PMG_STATUS_PENDING as long as unbinding operation is in progress.
 *               Once unbinding operation is completed, PMG_STATUS_SUCCESS will be
 *               returned. So, the caller can choose to poll this API until
 *               PMG_STATUS_SUCCESS is returned.
 *
 * @param PtrUnBindingReq - Pointer to the Unbinding command data structure
 *
 * @retval PMG_STATUS_SUCCESS      - The downstream port was successfully unbound
 * @retval PMG_STATUS_UNSUPPORTED  - Chip is not in smart switch mode
 * @retval PMG_STATUS_INVALID_PORT - The downstream  port is invalid
 * @retval PMG_STATUS_PENDING      - The downstream port unbinding operation is still
 *                                   in progress.
 * @retval PMG_STATUS_INVALID_VDSP - The Unbinding operation failed due to invalid vDSP
 * @retval PMG_STATUS_FAILED       - Unbinding operation failed majorly due to mutex
 *                                   failure and downstream port still associated
 *                                   with the host
 *
 * @note Function has multiple returns
 *
 *****************************************************************************/
PMG_STATUS
pmgiUnBindVdsp(
    PTR_BIND_UNBIND_CMD_INFO PtrUnBindingReq
    );


/******************************************************************************
 *
 * @Name:   pmgiDsPortAssignToHost()
 *
 * @Description: Assigns a downstream port to a host port, which will
 *               share all endpoints under that downstream to the host.
 *               If the downstream port is already assigned to another
 *               host, it must first be released.
 *
 * @param DsPortNum   - Downstream port number to assign
 * @param HostPortNum - Host port number to assign downstream port to
 *
 * @retval PMG_STATUS_SUCCESS - The downstream port was successfully assigned
 * @retval PMG_STATUS_UNSUPPORTED - Chip is not in smart switch mode
 * @retval PMG_STATUS_INVALID_PORT - The host or downstream  port is invalid
 * @retval PMG_STATUS_IN_USE - The downstream port is currently assigned to a host
 * @retval PMG_STATUS_FAILED - The assignment operation failed
 *
 *****************************************************************************/
PMG_STATUS
pmgiDsPortAssignToHost(
    U8 DsPortNum,
    U8 HostPortNum
    );


/**
 *
 * @Name:   pmgiDsPortAssignToHostEx()
 *
 * @Description: Assigns a downstream port to a host port, which will
 *               share all endpoints under that downstream to the host.
 *               If the downstream port is already assigned to another
 *               host, it must first be released.
 *
 *               This function waits until the DS and devices underneath are
 *               assigned to host or given timeout expired, whichever occurs
 *               earlier.
 *
 *               The assign operation happens in deferred task and API returns
 *               PMG_STATUS_PENDING as long as assignment operation is in progress.
 *               Once assign operation is completed, PMG_STATUS_SUCCESS will be
 *               returned. So, the caller can choose to poll this API until
 *               PMG_STATUS_SUCCESS is returned.
 *
 * @param DsPortNum   - Downstream port number to assign
 * @param HostPortNum - Host port number to assign downstream port to
 * @param WaitTmoMsec - Maximum timeout value to wait for assignment operation
 *                      (in milli seconds) to complete
 *
 * @retval PMG_STATUS_SUCCESS - The downstream port was successfully assigned
 * @retval PMG_STATUS_UNSUPPORTED - Chip is not in smart switch mode
 * @retval PMG_STATUS_INVALID_PORT - The host or downstream  port is invalid
 * @retval PMG_STATUS_IN_USE - The downstream port is currently assigned to a host
 * @retval PMG_STATUS_FAILED - The assignment operation failed due to mutex issue
 * @retval PMG_STATUS_PENDING - Devices under DS assignment is still in progress
 *
 *****************************************************************************/
PMG_STATUS
pmgiDsPortAssignToHostEx(
    U8 DsPortNum,
    U8 HostPortNum,
    U32 WaitTmoMsec
    );



/******************************************************************************
 *
 * @Name:   pmgiDsPortRelease()
 *
 * @Description: Releases a downstream port from the host port it is currently
 *               assigned to. Any endpoints under the downstream port that are
 *               shared to the host synthetic tree will be removed.
 *
 * @param DsPortNum - Downstream port number to release
 *
 * @retval PMG_STATUS_SUCCESS - The downstream port was successfully released
 * @retval PMG_STATUS_UNSUPPORTED - Chip is not in smart switch mode
 * @retval PMG_STATUS_INVALID_PORT - The downstream  port is invalid
 * @retval PMG_STATUS_FAILED - Release operation failed majorly due to mutex
 *                             failure and downstream port still associated
 *                             with the host
 *
 *****************************************************************************/
PMG_STATUS
pmgiDsPortRelease(
    U8 DsPortNum
    );


/**
 *
 * @Name:   pmgiDsPortReleaseEx()
 *
 * @Description: Releases a downstream port from the host port it is currently
 *               assigned to. Any endpoints under the downstream port that are
 *               shared to the host synthetic tree will be removed.
 *
 *               This function waits until the DS and devices underneath are
 *               released from host or given timeout expired, whichever occurs
 *               earlier.
 *
 *               The release operation happens in deferred task and API returns
 *               PMG_STATUS_PENDING as long as release operation is in progress.
 *               Once release operation is completed, PMG_STATUS_SUCCESS will be
 *               returned. So, the caller can choose to poll this API until
 *               PMG_STATUS_SUCCESS is returned.
 *
 * @param DsPortNum - Downstream port number to release
 * @param WaitTmoMsec - Maximum timeout value to wait for release operation
 *                      (in milli seconds) to complete
 *
 * @retval PMG_STATUS_SUCCESS - The downstream port was successfully released
 * @retval PMG_STATUS_UNSUPPORTED - Chip is not in smart switch mode
 * @retval PMG_STATUS_INVALID_PORT - The downstream  port is invalid
 * @retval PMG_STATUS_PENDING - The downstream port release operation is still
 *                              in progress.
 * @retval PMG_STATUS_FAILED - Release operation failed majorly due to mutex
 *                             failure and downstream port still associated
 *                             with the host
 *
 * @note Function has multiple returns
 *
 *****************************************************************************/
PMG_STATUS
pmgiDsPortReleaseEx(
    U8 DsPortNum,
    U32 WaitTmoMsec
    );

/**
 *
 * @Name:   pmgiGetTraceString()
 *
 * @Description:  This function allows caller to get a PMG trace
 *                string for given string index.
 *
 * @param  StringIndex - trace string index.
 *
 * @return  char * - Pointer to trace string for given string index.
 *
 *****************************************************************************/
char * pmgiGetTraceString( U16 StringIndex );


/**
 *
 * @Name:   pmgiGetMaxTraceStrings()
 *
 * @Description:  This function returns the max number of PMG trace strings.
 *
 * @return  U32 - Max number of PMG trace strings.
 *
 *****************************************************************************/
U32 pmgiGetMaxTraceStrings( void );


/**
 *
 * @Name:  pmgiPerfPropInit()
 *
 * @Description:  Initialize the performance properties for a device
 *
 * @param PortNum:   PortNum for device to initialize
 * @param PtrPerfProp: Pointer to Performance Properties to be initialized
 *
 * @retval PMG_STATUS_SUCCESS         The function returned succcessfully
 * @retval PMG_STATUS_NULL_PARAM      One or more parameters are NULL
 * @retval PMG_STATUS_INVALID_OBJECT  Properties object is already in use
 * @retval PMG_STATUS_INVALID_PORT    Port specified is not in valid range
 * @retval PMG_STATUS_DISABLED        Port is disabled
 *
 *****************************************************************************/
PMG_STATUS
pmgiPerfPropInit(
    U8                PortNum,
    PTR_PMG_PERF_PROP PtrPerfProp
    );


/**
  *
  * @Name:  pmgiPerfGetStationCounters
  *
  * @Description:  Fills in the performance counters for the specified ports
  *                matching the station in performance property object(s).
  *
  * @param PtrPerfProp: Pointer to a buffer with PMG_PERF_PROP structures to
  *                     populate. Must have been initialized prior to calling
  *                     this function.
  *
  * @param Station: The performance counters are retrieved only for ports that
  *                 are part of this station
  *
  *
  * @param NumOfObjects: Number of PMG_PERF_PROP structures to populate.
  *
  * @retval PMG_STATUS_SUCCESS        The function returned succcessfully
  * @retval PMG_STATUS_NULL_PARAM     One or more parameters are NULL
  * @retval PMG_STATUS_INVALID_OBJECT The device object is not a valid PCIe
  *                                   device or has not been opened or or
  *                                   objects are invalid or uninitialized.
  *
  * @note    This function has multiple returns
  * @note    This function can retrieve the counters for one or more ports
  *          in the given station. The caller should use a single API call
  *          to retrieve the counters for all the ports within a station when possible.
  *****************************************************************************/

PMG_STATUS
pmgiPerfGetStationCounters(
    PTR_PMG_PERF_PROP PtrPerfProp,
    U8                Station,
    U8                NumOfObjects
    );


/**
 *
 * @Name:  pmgiPerfGetCounters()
 *
 * @Description:  Fills in all the performance counters in the provided
 *                performance property objects.
 *
 * @param PtrPerfProp: Pointer to a buffer with PMG_PERF_PROP structures to
 *                     populate. Must have been initialized prior to calling
 *                     this function.
 * @param NumOfObjects: Number of PMG_PERF_PROP structures to populate.
 *
 * @retval PMG_STATUS_SUCCESS        The function returned succcessfully
 * @retval PMG_STATUS_NULL_PARAM     One or more parameters are NULL
 * @retval PMG_STATUS_INVALID_OBJECT The device object is not a valid PCIe
 *                                   device or has not been opened or or
 *                                   objects are invalid or uninitialized.
 *
 * @note    This function has multiple returns
 * @note    This in turn calls pmgiPerfGetStationCounters() to retireve
 *          the counters for ports in a given station
 *
 *****************************************************************************/
PMG_STATUS
pmgiPerfGetCounters(
    PTR_PMG_PERF_PROP PtrPerfProp,
    U8                NumOfObjects
    );

/******************************************************************************
 *
 * @Name:  pmgiReportPerfDataTask()
 *
 * @Description:  Deferred task to report performance statistics
 *                per port to the Event Buffer
 *
 * @param BoolTerminate  - Termination
 * @param PtrParams      - Parameters passed to the task scheduler
 *
 * @return HALI_TASK_SCHEDULE_TERMINATE to denote task does not 
 *         need to execute again
 *
 * @note This function can iterate depending on the PtrParams 
 *       Iterations field value
 *****************************************************************************/
U32
pmgiReportPerfDataTask(
    BOOL                     BoolTerminate,
    PMG_PARAMS_PERF_MONITOR *PtrParams
    );

/**
 *
 * @Name:  pmgiPerfCalcStatistics()
 *
 * @Description:  Calculate performance statistics for a device
 *
 * @param PtrPerfProp: Pointer to a buffer with PMG_PERF_PROP structure to
 *                     populate. Must have been initialized and gotten counters
 *                     prior to calling this function.
 * @param PtrPerfStats: Structure to populate with calculated statistics.
 * @param ElapsedTime_ms: Time elapsed during which counters were measured.
 *
 * @retval PMG_STATUS_SUCCESS        The function returned succcessfully
 * @retval PMG_STATUS_INVALID_DATA   Value of parameter is invalid
 * @retval PMG_STATUS_INVALID_OBJECT Performance Property object is not valid
 *
 * @note    This function has multiple returns
 *
 *****************************************************************************/
PMG_STATUS
pmgiPerfCalcStatistics(
    PTR_PMG_PERF_PROP  PtrPerfProp,
    PTR_PMG_PERF_STATS PtrPerfStats,
    U32                ElapsedTime_ms
    );


/**
 *
 * @Name:   pmgiGetMptBusRidAndVerifyDsACS()
 *
 * @Description: This routine is used for two purpose
 *               1. If Base Mode, check destination DS port Number's ACS completion redirect setting.
 *                  If completion redirect is enabled, return UNSUPPORTED.
 *                  Note: Destination port Number is port number which the CfgRd/Wr is sent to
 *               2. If completion redirect is disabled, reads MPT's Port Captured bus register
 *                  to get bus number and device number for an MPT endpoint
 *
 * @param[in] DsPortNum - Destination downstream port number
 * @param[in] MptNum - MPT/IOC number to retrieve host-assigned PCI bus number for
 * @param[out] PtrBusNum - Pointer to be populated with the bus number
 *
 * @retval PMG_STATUS_SUCCESS       - Operation completed successfully.
 * @retval PMG_STATUS_UNSUPPORTED   - Base mode Destination port ACS completion redirect is enabled
 * @retval PMG_STATUS_INVALID_STATE - Specified MPT has not yet been enumerated by the host
 * @retval PMG_STATUS_INVALID_DATA  - MptNum is not valid
 *
 * @note Function has multiple returns
 *
 *****************************************************************************/
PMG_STATUS
pmgiGetMptBusRidAndVerifyDsACS(
    U8  DsPortNum,
    U8 MptNum,
    PU8 PtrBusNum
    );


/**
 *
 * @Name:   pmgiGetMptProp()
 *
 * @Description: Returns ID and revision information related to the MPT
 *               synthetic endpoint. The parameter struct is populated with
 *               relevant info.
 *
 * @param[in]  MptNum         - MPT number used in determining PtrPcieSN in
 *                              smart switch mode. This is ignored in base mode.
 * @param[out] PtrPcieMptProp - Properties related the to MPT synthetic endpoint.
 *                              For Vendor/Device ID, see PCI_CFG_VENDOR_ID_MASK
 *                              and PCI_CFG_DEVICE_ID_MASK.
 *                              For class code, see PCI_CFG_CLASSCODE_MASK.
 *
 * @retval PMG_STATUS_SUCCESS - Operation completed successfully.
 * @retval PMG_STATUS_NULL_PARAM - A null pointer was provided.
 * @retval PMG_STATUS_NOT_FOUND - Unable to retrieve status based on MPT number.
 *
 *****************************************************************************/
PMG_STATUS
pmgiGetMptProp(
    U32                MptNum,
    PMG_PCIE_MPT_PROP *PtrPcieMptProp
    );


/**
 *
 * @Name:   pmgiGetPortErrorCount()
 *
 * @Description: Returns the error counter value for the port specified
 *
 * @param PortNum - Port number for which error counter value is required
 * @param ErrCounter - Error counter enum
 * @param PtrErrorVal - Error counter value
 *
 * @retval PMG_STATUS_SUCCESS - Operation completed successfully.
 * @retval PMG_STATUS_UNSUPPORTED - Operation was unsupported.
 * @retval PMG_STATUS_INVALID_PORT - Invalid port number specified
 * @retval PMG_STATUS_NOT_FOUND - The port number is outside range of valid
 *         ports
 * @retval PMG_STATUS_NULL_PARAM - One or more required parameters is NULL
 *
 * @note This function has multiple returns
 *****************************************************************************/
PMG_STATUS pmgiGetPortErrorCount(
    U8 PortNum,
    PMG_ERR_COUNTER ErrCounter,
    PU32 PtrErrorVal
    );


/**
 *
 * @Name:   pmgiGetSerdesErrorCount()
 *
 * @Description: Returns the error counter value for the station and serdes
 *               specified
 *
 * @param Stn - Station for which error counter value is required
 * @param Serdes - Serdes for which error counter value is required. Valid
 *                 values (0-15)
 * @param PtrErrorVal - Error counter value
 *
 * @retval PMG_STATUS_SUCCESS - Operation completed successfully.
 * @retval PMG_STATUS_UNSUPPORTED - Operation was unsupported.
 * @retval PMG_STATUS_INVALID_PORT - Invalid port number specified
 * @retval PMG_STATUS_NOT_FOUND - The station number is outside range of valid
 *         stations
 *
 * @retval PMG_STATUS_NULL_PARAM - One or more required parameters is NULL
 *
 * @note This function has multiple returns
 * ***************************************************************************/
PMG_STATUS pmgiGetSerdesErrorCount(
    U8 Stn,
    U8 Serdes,
    PU32 PtrErrorVal
    );


/**
 *
 * @Name:   pmgiGetRamErrorCount()
 *
 * @Description: Returns the error counter value for the station specified
 *
 * @param Stn - Station for which error counter value is required
 * @param ErrCounter - Error counter enum
 * @param PtrErrorVal - Error counter value
 *
 * @retval PMG_STATUS_SUCCESS - Operation completed successfully.
 * @retval PMG_STATUS_UNSUPPORTED - Operation was unsupported.
 * @retval PMG_STATUS_INVALID_PORT - Invalid port number specified
 * @retval PMG_STATUS_NOT_FOUND - The station number is outside range of valid
 *         stations
 * @retval PMG_STATUS_NULL_PARAM - One or more required parameters is NULL
 *
 * @note This function has multiple returns
 *****************************************************************************/
PMG_STATUS pmgiGetRamErrorCount(
    U8 Stn,
    PMG_ERR_COUNTER ErrCounter,
    PU32 PtrErrorVal
    );


/**
 *
 * @Name:   pmgiResetPortErrorCount()
 *
 * @Description: Resets the error counter value for the port number specified
 *
 * @param PortNum - Port for which error counter should be reset
 * @param ErrCounter - Error counter enum
 *
 * @retval PMG_STATUS_SUCCESS - Operation completed successfully.
 * @retval PMG_STATUS_NOT_FOUND - The port number is outside range of valid
 *         ports
 *
 * @note This function has multiple returns
 *****************************************************************************/
PMG_STATUS pmgiResetPortErrorCount(
    U8 PortNum,
    PMG_ERR_COUNTER ErrCounter
    );


/**
 *
 * @Name:   pmgiResetSerdesErrorCount()
 *
 * @Description: Resets the error counter value for the stn and serdes specified
 *
 * @param Stn - Station for which error counter should be reset
 * @param Serdes - Serdes for which error counter should be reset. Valid values
 *                 (0 to 15)
 *
 * @retval PMG_STATUS_SUCCESS - Operation completed successfully.
 * @retval PMG_STATUS_NOT_FOUND - The station number is outside range of valid
 *         stations
 *
 * @note This function has multiple returns
 *****************************************************************************/
PMG_STATUS pmgiResetSerdesErrorCount(
    U8 Stn,
    U8 Serdes
    );


/**
 *
 * @Name:   pmgiResetRamErrorCountStn()
 *
 * @Description: Resets RAM error counters for given Station
 *
 * @param Stn - Station for which error counter should be reset
 *
 * @retval PMG_STATUS_SUCCESS - Operation completed successfully
 * @retval PMG_ATLAS_STN_CFG_DISABLED - The station is disabled
 * @retval PMG_STATUS_NOT_FOUND - The station number is outside range of valid
 *         stations
 *
 * @note This function has multiple returns
 *****************************************************************************/
PMG_STATUS pmgiResetRamErrorCountStn( U8 Stn );


/**
 *
 * @Name:   pmgiResetRamErrorCount()
 *
 * @Description: Resets all the RAM error counters
 *
 *****************************************************************************/
void pmgiResetRamErrorCount( void );


/**
 *
 * @Name pmgiSendMcpuMsg()
 *
 * @Description: Send an MCPU message to another switch or MCPU management entity
 *
 * @param PtrMsg - Pointer to message to be sent.  The memory for the message
 *                 should have been allocated by the pmgiMcpuMsgAllocate()
 *                 routine prior to passing it to this function.  In
 *                 addition PtrMsg->McpuMsgHdl must contain a valid
 *                 registration handle provided by pmgiMcpuMsgRegister()
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 * @note This API will block waiting for a response message if
 *       PtrMsg->Flags.ResponseExpected is set to TRUE.
 *****************************************************************************/
PMG_STATUS
pmgiSendMcpuMsg(
    PTR_PMG_MCPU_MSG PtrMsg
    );


/**
 *
 * @Name pmgiSendMcpuMsgResponse()
 *
 * @Description: Send an MCPU reply message to another switch or MCPU management entity
 *
 * @param PtrMsg - Pointer to message to be sent.  The memory for the message
 *                 should have been allocated by the pmgiMcpuMsgAllocate()
 *                 routine prior to passing it to this function.  In
 *                 addition PtrMsg->McpuMsgHdl must contain a valid
 *                 registration handle provided by pmgiMcpuMsgRegister()
 * @param RequestTag - Tag retreived from MCPU request received. This is later used by
 *                     the destination domain to match the reply MCPU message
 *                     with the original MCPU request message.
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 * @note This API will block waiting for a response message if
 *       PtrMsg->Flags.ResponseExpected is set to TRUE.
 *****************************************************************************/
PMG_STATUS
pmgiSendMcpuMsgResponse(
    PTR_PMG_MCPU_MSG PtrMsg,
    U8               RequestTag
    );


/**
 *
 * @Name pmgiMcpuMsgAllocate()
 *
 * @Description: Allocate an MCPU message for use
 *
 * @param[out] PtrPtrMsg - A pointer to a pointer to message to be sent
 *                         which will be populated with a valid message pointer
 *                         or NULL if no memory is available.  The allocated
 *                         memory size includes the message header and requested
 *                         amount of payload specified by PayloadLenDw.  The
 *                         memory is zero initialized.
 * @param PayloadLenDw - The number of dwords of message payload to allocate
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 *****************************************************************************/
PMG_STATUS
pmgiMcpuMsgAllocate(
    PTR_PMG_MCPU_MSG *PtrPtrMsg,
    U32               PayloadLenDw
    );


/**
 *
 * @Name pmgiMcpuMsgFree()
 *
 * @Description: Free an MCPU message's memory for re-use
 *
 * @param PtrMsg  - A pointer to message to be freed.
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 *****************************************************************************/
PMG_STATUS
pmgiMcpuMsgFree(
    PTR_PMG_MCPU_MSG PtrMsg
    );


/**
 *
 * @Name pmgiMcpuMsgRegister()
 *
 * @Description: Register for use of the MCPU messaging functionality.
 *               Registration only needs to be done once at start-of-day
 *               per thread (or other separate calling context) in order
 *               to obtain an MCPU messaging handle to be used
 *               when sending messages.
 *
 * @return A valid handle for use with MCPU messaging or NULL if a
 *         handle could not be created.
 *
 *****************************************************************************/
PMG_MCPU_MSG_HANDLE
pmgiMcpuMsgRegister( void );


/**
 *
 * @Name pmgiMcpuMsgUnRegister()
 *
 * @Description: Unregister an MCPU messaging handle.  Note that once a handle
 *               is unregistered it can not be used again for sending messages.
 *
 * @param Handle - The handle to unregister which was provided
 *                 by the pmgiMcpuMsgRegister() API
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 *****************************************************************************/
PMG_STATUS
pmgiMcpuMsgUnRegister(
    PMG_MCPU_MSG_HANDLE Handle
    );


/**
 *
 * @Name pmgiFabricPortDomainIdMaskSet()
 *
 * @Description: Set reachable domain mask for fabric port.
 *
 * @param PortNum - Port number of fabric port
 * @param DomainId - Domain ID to be marked as reachable via this fabric port
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 *****************************************************************************/
PMG_STATUS
pmgiFabricPortDomainIdMaskSet(
    U8  PortNum,
    U8  DomainId
    );


/**
 *
 * @Name pmgiFabricPortDomainIdMaskClear()
 *
 * @Description: Clear reachable domain mask for fabric port.
 *
 * @param PortNum - Port number of fabric port
 * @param DomainId - Domain ID to be marked as unreachable via this fabric port
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 *****************************************************************************/
PMG_STATUS
pmgiFabricPortDomainIdMaskClear(
    U8  PortNum,
    U8  DomainId
    );


/**
 *
 * @Name pmgiDsRemoteHostSet()
 *
 * @Description: Associate Remote Host to a local DS port.
 *
 * @param DsPortNum - Port number of DS port
 * @param HostPortNum - PortNum remote Host
 * @param HostDomainId - Domain Id remote Host
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 *****************************************************************************/
PMG_STATUS
pmgiDsRemoteHostSet(
    U8  DsPortNum,
    U8  HostPortNum,
    U8  HostDomainId
    );


/**
 *
 * @Name         :   pmgiGetPeerToPeerMode()
 *
 * @Description  :   Returns the Peer-Peer mode that the firmware currently
 *                   supports.
 *
 * @param        :   None
 *
 * @retval       :   #PMG_PEER_TO_PEER_UNSUPPORTED
 * @retval       :   #PMG_PEER_TO_PEER_INTRA_HOST
 * @retval       :   #PMG_PEER_TO_PEER_INTER_HOST
 *
 *******************************************************************************/
PMG_PEER_TO_PEER_MODE
pmgiGetPeerToPeerMode( void );


/**
 *
 * @Name pmgiRegisterMptBusChangeNotification()
 *
 * @Description: This function registers the callback for PMG to call when MPT bus changes
 *
 * @param FptrMPTBusChangeNotification - Pointer to callback for PMG to call when MPT bus changes
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
PMG_STATUS
pmgiRegisterMptBusChangeNotification(
    FPTR_MPT_BUS_CHANGE_NOTIFICATION FptrMPTBusChangeNotification
    );


/**
 *
 * @Name            :  pmgiStnReconfigure
 *
 * @Description     : This function initiates reconfiguration of host ports on
 *                    the given station number specified by StnNum to the
 *                    configuration specified by StnQuadConfig
 *
 * @param StnNum        :   The station number on which reconfiguration is planned
 * @param StnQuadConfig :   New quad configuration for the station. Every 4 bits
 *                          represents one quad on the station. The permitted
 *                          values for 4 bit quad config are:
 *                          - 0: x16 (all 4 quads in station must be 0)
 *                          - 1: x4
 *                          - 2: x2x2
 *                          - 4: x1x1x1x1 (not available on Atlas2 HLC)
 *                          - 7: x8 (2 quads in station, 0&1 or 2&3, must be 7)
 *                          All other values are reserved.
 * @param PtrHostCfg    :   Synthetic host port configuration for host ports
 *                          created
 * @param BuffSize      :   Size of the synthetic host port configuration passed
 *
 * @retval PMG_STATUS_SUCCESS       : Host port reconfiguration started
 * @retval PMG_STATUS_FAILED        : Host port reconfiguration failed
 * @retval PMG_STATUS_INVALID_DATA  : Invalid parameters received
 * @retval PMG_STATUS_INVALID_STATE : PCIe driver not initialized. Reconfiguration
 *                                    is not possible
 * @retval PMG_STATUS_NO_RESOURCE   : Not enough memory resources available to
 *                                    perform the reconfiguration
 * @retval PMG_STATUS_UNSUPPORTED   : Firmware not in iSSW mode.
  *
 * @note This function has multiple returns
 *
 ******************************************************************************/
PMG_STATUS
pmgiStnReconfigure(
    U8 StnNum,
    U16 StnQuadConfig,
    PTR_PMG_CFG_PAGE_HOST_SYNTH_OPT PtrHostCfg,
    U32 BuffSize
    );


/******************************************************************************
 *
 * @Name:   pmgiBswQueryPortLinkCap()
 *
 * @Description: Returns the PCIe Link Capabilities such as max link width/speed
 *               and negotiated link width/speed for the specified port.
 *               This function works exclusively in base mode.
 *
 * @param[in]  PortNum           - Port number
 * @param[out] PtrMaxLinkWidth   - Pointer to be populated with max link width
 * @param[out] PtrMaxLinkSpeed   - Pointer to be populated with max link speed
 * @param[out] PtrNegLinkWidth   - Pointer to be populated with negotiated link width
 * @param[out] PtrNegLinkSpeed   - Pointer to be populated with negotiated link speed
 *
 * @retval PMG_STATUS_SUCCESS - Successfully populated all the required parameters
 * @retval PMG_STATUS_INVALID_STATE - Firmware is not running in base mode
 * @retval PMG_STATUS_NULL_PARAM - All the provided parameters are NULL
 * @retval PMG_STATUS_INVALID_PORT - The port number is outside range of valid ports
 *
 * @note This function only operates in base mode.
 *       This function will skip updating a parameter that is passed as NULL.
 *       It has multiple returns.
 *
 *****************************************************************************/
PMG_STATUS
pmgiBswQueryPortLinkCap(
    U8   PortNum,
    PU8  PtrMaxLinkWidth,
    PU8  PtrMaxLinkSpeed,
    PU8  PtrNegLinkWidth,
    PU8  PtrNegLinkSpeed
    );


/**
 *
 * @Name:   pmgiGetMaxLinkWidthForPort()
 *
 * @Description: Returns the max link width for the specified port.
 *
 * @param[in]  PortNum         - Port number
 * @param[out] PtrMaxLinkWidth - Pointer to be populated with max link width
 *
 * @retval PMG_STATUS_SUCCESS - Successfully populated the required parameters
 * @retval PMG_STATUS_NULL_PARAM - A null parameter was provided
 * @retval PMG_STATUS_DISABLED - The specified port is disabled
 * @retval PMG_STATUS_INVALID_PORT - The port number is outside range of valid ports
 *
 * @note It has multiple returns.
 *
 *****************************************************************************/
PMG_STATUS
pmgiGetMaxLinkWidthForPort(
    U8   PortNum,
    PU8  PtrMaxLinkWidth
    );
/**
 *
 * @Name pmgiPexRegRead()
 *
 * @Description: Read PCIe port register (DW) interface
 *
 * @param [In] PortNum - Port number value
 * @param [In] Offset- Offset to access. Must be aligned to DW size
 * @param [Out] PtrRegVal - Read register value result
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
PMG_STATUS
pmgiPexRegRead(
    U8  PortNum,
    U16 Offset,
    U32 * PtrRegVal
    );


/**
 *
 * @Name pmgiPexRegWrite()
 *
 * @Description: Write PCIe port register (DW) interface.
 *
 * @param [In] PortNum - Port number value
 * @param [In] Offset- Offset to access. Must be aligned to DW size
 * @param [In] RegVal -Value to write to a register.
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
PMG_STATUS
pmgiPexRegWrite(
    U8  PortNum,
    U16 Offset,
    U32 RegVal
    );


/**
 *
 * @Name:   pmgiQueryEpDevProp()
 *
 * @Description: Returns the properties of the specified end point device
 *
 * @param DevGID       - Global ID of the end point to retrieve properties for
 * @param PtrEpProp    - Pointer to a PMG_EP_DEV_PROP structure that will contain
 *                        the end point properties
 *
 * @retval PMG_STATUS_SUCCESS - Downstream device list was returned successfully
 * @retval PMG_STATUS_NULL_PARAM - One or more required parameters is NULL
 * @retval PMG_STATUS_NOT_FOUND - No device found that matches the device GID
 * @retval PMG_STATUS_INVALID_STATE - The operating mode is not PMG_SW_MODE_SMART_SWITCH
 *
 * @note This function only operates in smart switch mode.
 *       It has multiple returns.
 *
 *****************************************************************************/
PMG_STATUS
pmgiQueryEpDevProp(
    U32                 DevGID,
    PMG_EP_DEV_PROP     * PtrEpProp
    );


/**
*
* @Name pmgiGetModeType()
*
* @Description: Indicates the current PMG type of the switch, either TS or VS mode
*
* @retval #PMG_SW_TYPE_TS
* @retval #PMG_SW_TYPE_VS
*
*****************************************************************************/
PMG_MODE_TYPE
pmgiGetModeType(void);


/******************************************************************************
 *
 * @Name:   pmgiQueryNumOfAddressTraps()
 *
 * @Description: Returns the number of Address Traps in specified station
 *
 * @param Station - Input station to query for number of address traps
 *
 * @return U16 - Number of Address Traps in specified station
 *
 *****************************************************************************/
U16
pmgiQueryNumOfAddressTraps(
    U8 Station
    );


/******************************************************************************
 *
 * @Name:   pmgiQueryNextAddrTrapIndex()
 *
 * @Description: Returns the next valid address trap index based from starting address trap index
 *
 * @param Station                - Station to query next active address trap index
 * @param StartAddrTrapIndex     - Starting AddrTrapIdx to query next active address trap index
 * @param PtrAddrTrapInfoToQuery - Pointer to a PMG_ADDR_TRAP_INFO, output next valid Addr Trap Info if SUCCESS
 *
 * @retval PMG_STATUS_SUCCESS    - Next valid address trap index is found, PtrAddrTrapInfoToQuery->AddrTrapIndex
 *                                 contains the next valid address trap index
 * @retval PMG_STATUS_NOT_FOUND  - No valid address trap index is found
 * @retval PMG_STATUS_NULL_PARAM - One or more required parameters is NULL
 *
 * @note This function only operates in smart switch mode.
 *       It has multiple returns.
 *
 *****************************************************************************/
PMG_STATUS
pmgiQueryNextAddrTrapIndex(
    U8                  Station,
    U16                 StartAddrTrapIndex,
    PMG_ADDR_TRAP_INFO *PtrAddrTrapInfoToQuery
    );


/******************************************************************************
 *
 * @Name:   pmgiReadAddressTrapInfo()
 *
 * @Description: Read address trap registers for specified station and address trap index
 *
 * @param Station - Station to read address trap registers
 * @param AddrTrapIndex - Address trap index to read address trap registers
 * @param PtrAddrTrapInfoToQuery - Output Pointer to a PMG_ADDR_TRAP_INFO
 *
 * @retval PMG_STATUS_SUCCESS - Address trap registers are read successfully
 * @retval PMG_STATUS_NULL_PARAM - One or more required parameters is NULL
 *
 * @note This function only operates in smart switch mode.
 *       It has multiple returns.
 *
 *****************************************************************************/
PMG_STATUS
pmgiReadAddressTrapInfo(
    U8                  Station,
    U16                 AddrTrapIndex,
    PMG_ADDR_TRAP_INFO *PtrAddrTrapInfo
    );


/******************************************************************************
 *
 * @Name:   pmgiQueryNumOfIdTraps()
 *
 * @Description: Returns the number of Id Traps in specified station
 *
 * @param Station - Input station to query for number of Id traps
 *
 * @return U16 - Number of Address Traps in specified station
 *
 *****************************************************************************/
U16
pmgiQueryNumOfIdTraps(
    U8 Station
    );


/******************************************************************************
 *
 * @Name:   pmgiQueryNextIdTrapInfo()
 *
 * @Description: Based from input station and starting SecTableIndex, find the next valid SecTableIndex
 *               and return corresponding FabDomain, devBusGrp, and devBus for the entry in
 *               secondary table.
 *
 * @param PtrIdTrapInfo - Pointer to a PMG_ID_TRAP_INFO structure, station is used as input, SecTableIndex is
 *                        used as input/output for starting SecTableIndex and next valid SecTableIndex
 * @param PtrSecTblRefCount - Output pointer to return Secondary Table Referece count
 *
 * @retval PMG_STATUS_SUCCESS - Valid secondary table index is found, PtrIdTrapInfo contains
 *                              ID trap register information
 * @retval PMG_STATUS_NULL_PARAM - One or more required parameters is NULL
 *
 * @note This function only operates in smart switch mode.
 *       It has multiple returns.
 *
 *****************************************************************************/
PMG_STATUS
pmgiQueryNextIdTrapInfo(
    PMG_ID_TRAP_INFO *PtrIdTrapInfo,
    U16              *PtrSecTblRefCount
    );


/******************************************************************************
 *
 * @Name:   pmgiGetNumAdditionalBusesIdTrap()
 *
 * @Description: will traverse through primary ID trap table to see how many buses
 *               are occupying the same bus group
 *
 * @param PtrIdTrapInfo - Pointer to a PMG_ID_TRAP_INFO structure, station is used as input
 *
 *
 * @return U8 - NumAdditionalBuses used by the provided bus group
 *
 *****************************************************************************/
U8
pmgiGetNumAdditionalBusesIdTrap(
    PMG_ID_TRAP_INFO IdTrapInfo
    );


/******************************************************************************
 *
 * @Name:   pmgiQueryNumOfG2hLutEntries()
 *
 * @Description: Returns the number of G2H LUT entries in specified station
 *
 * @param Station - Input station to query for number of G2H LUT entries
 *
 * @return U16 - Number of G2H LUT entries in specified station
 *
 *****************************************************************************/
U16
pmgiQueryNumOfG2hLutEntries(
    U8 Station
    );

/******************************************************************************
 *
 * @Name:   pmgiQueryNumOfG2hCamEntries()
 *
 * @Description: Returns the number of G2H CAM entries in specified station
 *
 * @param Station - Input station to query for number of G2H CAM entries
 *
 * @return U16 - Number of G2H CAM entries in specified station
 *
 *****************************************************************************/
U16
pmgiQueryNumOfG2hCamEntries(
    U8 Station
    );


/******************************************************************************
 *
 * @Name:   pmgiQueryNumOfH2gEntries()
 *
 * @Description: Returns the number of H2G entries in specified port
 *
 * @param Port - Input port to query for number of H2G entries
 *
 * @return U16 - Number of H2G entries in specified port
 *
 *****************************************************************************/
U16
pmgiQueryNumOfH2gEntries(
    U8 Port
    );

/******************************************************************************
 *
 * @Name:   pmgiQueryDLUTregOffset()
 *
 * @Description: Retrieve DLUT register offset of a station
 *
 * @param Station - Station number
 * @param Type - DLUT_REG_TYPE_DOMAIN, DLUT_REG_TYPE_CHOICE, DLUT_REG_TYPE_BUS
 * @param PtrOffset - Offset relative to start of DLUT reg region
 *
 * @return PMG_STATUS
 *
 *****************************************************************************/
PMG_STATUS
pmgiQueryDLUTregOffset(
    U32             Station,
    DLUT_REG_TYPE   Type,
    PU32            PtrOffset
    );


/******************************************************************************
 *
 * @Name:   pmgiQueryDLUTreg()
 *
 * @Description: Retrieve DLUT registers of a station
 *               Offset is ASSUMED to be in correct range.
 *
 * @param Offset - Offset relative to start of DLUT reg region
 * @param Length - Number of registers to retrieve, IN BYTES
 * @param PtrBuffer - pointer to buffer
 *
 * @return PMG_STATUS
 *
 *****************************************************************************/
PMG_STATUS
pmgiQueryDLUTreg(
    U32  Offset,
    U32  Length,
    PU32 PtrBuffer
    );


/******************************************************************************
 *
 * @Name:   pmgiGetInBoundAddrAndSize()
 *
 * @Description: Read address trap index in specific station and return
 *               station port, InBound address and Address traps size from Hardware
 *
 * @param Stn            - Station to read address trap
 * @param AddrTrapIndex  - Address Trap Index to read address trap
 * @param PtrStnPort     - Output parameter which store station port used by address trap
 * @param PtrInBoundAddr - Output parameter which store in bound address used by address trap
 * @param PtrTrapSize    - Output parameter which store address trap size used by address trap
 * @param PtrReqId       - Output parameter which store reqId used by address trap
 *
 *****************************************************************************/
void
pmgiGetInBoundAddrAndSize(
    U8    Stn,
    U16   AddrTrapIndex,
    U8   *PtrStnPort,
    UL64 *PtrInBoundAddr,
    UL64 *PtrTrapSize,
    U16  *PtrReqId
    );


/******************************************************************************
 *
 * @Name:   pmgInsertMcpuMsgRcvdList()
 *
 * @Description: This function inserts Mcpu packet into  message handler list.
 *
 * @param TransHdl       - Transport specific information to receive and send Mcpu packets.
 * @param PtrMsgPacket   - Pointer to Mcpu Packet
 * @param PktMsgLen      - Total bytes length in the Mcpu Packet buffer
 * @param PktMsgSrc      - Source address type of this MCPU message (PMG_MCPU_MSG_ADDRESS_TYPE)
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 * @note Function has multiple returns
 *
 *****************************************************************************/
PMG_STATUS
pmgInsertMcpuMsgRcvdList(
    void    *TransHdl,
    PU8     PtrMsgPacket,
    U32     PktMsgLen,
    U8      PktMsgSrc
    );


/******************************************************************************
 * @Name:   pmgMcpuCheckM2MHdr
 *
 * @Description This function validates the M2M Header.
 *
 * @param [in] PtrMsgPacket - Pointer to the M2M Packet Header.
 * @param [in] PktMsgSrc - ource address type of this MCPU message (PMG_MCPU_MSG_ADDRESS_TYPE)
 *
 * @retval PMG_M2M_STATUS: Returns Succes if all the checks passes
                otherwise appropriate PMG_M2M_STATUS error status.
 *
 *****************************************************************************/
PMG_M2M_STATUS
pmgMcpuCheckM2MHdr(
    PTR_PMG_MCPU_MSG_PCKT PtrMsgPacket,
    U8                    PktMsgSrc);


/******************************************************************************
 *
 * @Name:   pmgiBswQueryPortProp()
 *
 * @Description: Returns the properties of the specified port
 *
 * @param PortNum     - Port number of an enabled port to get properties for
 * @param PtrPortProp - Pointer to a PMG_SW_PORT_PROP structure to hold the properties
 *
 * @retval PMG_STATUS_SUCCESS - Port properties were returned successfully
 * @retval PMG_STATUS_DISABLED - The specified port is disabled
 * @retval PMG_STATUS_NULL_PARAM - One or more required parameters is NULL
 * @retval PMG_STATUS_INVALID_PORT - The port number is outside range of valid ports
 * @retval PMG_STATUS_INVALID_STATE - The operating mode is not PMG_SW_MODE_BASE
 *
 * @note This function only operates in base switch mode.
 *       It has multiple returns.
 *
 *****************************************************************************/
PMG_STATUS
pmgiBswQueryPortProp(
    U8                   PortNum,
    PTR_PMG_SW_PORT_PROP PtrPortProp
    );


/******************************************************************************
 *
 * @Name:   pmgiGetTlpFifoDetails()
 *
 * @Description: This function provides TLP FIFO details.This includes
 *               TLP buffer pointer, Total TLP FIFO entries, head pointer,
 *               tail pointer, Total redirected TLPs through switch, etc
 *
 * @param PtrTlpFifoDetails - Output parameter that is used to fill the TLP
 *                            FIFO details.
 *****************************************************************************/
void
pmgiGetTlpFifoDetails(
    PTR_PMG_TLP_FIFO_DETAILS PtrTlpFifoDetails );


/******************************************************************************
 *
 * @Name:   pmgiControlPort()
 *
 * @Description: Enable or disable the given port
 *
 * @param PortNum - Port number to enable or disable
 * @param Enable - Port is enabled when Enable=TRUE and disabled when Enable=FALSE
 *
 * @retval PMG_STATUS_SUCCESS - Port was successfully enabled or disabled
 * @retval PMG_STATUS_INVALID_PORT - The port number is outside range of valid ports
 *
 * @note This function enables or disables the port using non-standard PCIe method
 *
 *****************************************************************************/
PMG_STATUS
pmgiControlPort( U8 PortNum, BOOL Enable );


/******************************************************************************
 *
 * @Name: pmgiOEMFamilyIdCheckFlag()
 *
 * @Description   : Return status of OEM family Id check enabled flag
 *
 * @retval TRUE   : If the OEM Family Id check is enabled
 * @retval FALSE  : If the OEM Family Id check is disabled
 *
 *****************************************************************************/
BOOL pmgiOEMFamilyIdCheckFlag( void );


/******************************************************************************
 *
 * @Name:   pmgiSetPortOneBitErrInj()
 *
 * @Description: Enable or disable port error injection
 *
 * @param PortNum    - Port number to enable or disable error injection
 * @param type       - Port error injection type
 * @param ErrInjCtrl - Error injection control
 *
 * @retval PMG_STATUS_SUCCESS - Error injection was enabled successfully
 * @retval PMG_STATUS_INVALID_PARAMETER - Any of the arguments are invalid
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
PMG_STATUS
pmgiSetPortOneBitErrInj(
    U8 PortNum,
    U16 type,
    U8 ErrInjCtrl );

/******************************************************************************
 *
 * @Name:   pmgiEnDisLaneOneBitErrInj()
 *
 * @Description: Enable or disable TLP 1-bit error injection
 *
 * @param LaneNum    - Lane number to enable or disable error injection
 * @param Frequency  - Error injection frequency
 * @param Enable     - Error injection is enabled when Enable=TRUE and disabled when Enable=FALSE
 *
 * @retval PMG_STATUS_SUCCESS - Error injection was enabled successfully
 * @retval PMG_STATUS_INVALID_PARAMETER - Any of the arguments are invalid
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
PMG_STATUS
pmgiEnDisLaneOneBitErrInj(
    U8 LaneNum,
    U8 Frequency,
    BOOL Enable );


/******************************************************************************
 *
 * @Name:   pmgiGetPortOneBitErrInjStatus()
 *
 * @Description: Get port error injection status
 *
 * @param PortNum         - Port number to enable or disable error injection
 * @param type            - Port error injection type
 * @param PtrErrInjCtrl   - Pointer to variable where error injection control
 *                          need to be filled
 *
 * @retval PMG_STATUS_SUCCESS - Error injection was enabled successfully
 * @retval PMG_STATUS_INVALID_PARAMETER - Any of the arguments are invalid
 * @retval PMG_STATUS_NULL_PARAM - One or more required parameters is NULL
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
PMG_STATUS
pmgiGetPortOneBitErrInjStatus(
    U8 PortNum,
    U16 type,
    U8 *PtrErrInjCtrl );



/******************************************************************************
 *
 * @Name:   pmgiGetHpFailureCount()
 *
 * @Description: Read hot plug failure entry active count and next free index
 *
 * @param PtrHpFailActiveCount - Output Pointer to store hot plug active count
 * @param PtrHpFailNextIndex - Output Pointer to store hot plug next free index
 *
 * @note This function only operates in smart switch mode.
 *
 *****************************************************************************/
void
pmgiGetHpFailureCount(
    U8 *PtrHpFailActiveCount,
    U8 *PtrHpFailNextIndex
    );


/******************************************************************************
 *
 * @Name:   pmgiGetHpFailureEntry()
 *
 * @Description: Read hot plug failure entry for specified index
 *
 * @param Index - Hot plug failure index
 * @param PtrAddrTrapInfoToQuery - Output pointer to a PMG_HOT_PLUG_FAILURE_ENTRY
 *
 * @retval PMG_STATUS_SUCCESS - Read to index is successful, PtrHpFailureEntry contains valid data
 * @retval PMG_STATUS_NULL_PARAM - One or more required parameters is NULL
 * @retval PMG_STATUS_NOT_FOUND - Index is not valid
 *
 * @note This function only operates in smart switch mode.
 *       It has multiple returns.
 *
 *****************************************************************************/
PMG_STATUS
pmgiGetHpFailureEntry(
    U8                          Index,
    PMG_HOT_PLUG_FAILURE_ENTRY *PtrHpFailureEntry
    );


/******************************************************************************
 *
 * @Name:   pmgiClearHpFailureEntry()
 *
 * @Description: Clear all hot plug failure entry
 *
 * @retval PMG_STATUS_SUCCESS - All hot plug failure entries are cleared
 * @retval PMG_STATUS_NULL_PARAM - Hot plug failure buffer is not allocated
 *
 * @note This function only operates in smart switch mode.
 *       It has multiple returns.
 *
 *****************************************************************************/
PMG_STATUS
pmgiClearHpFailureEntry(
    void
    );


/********************************************************************************
 * @Name: pmgiQueryNextG2hIndexLUT()
 *
 * @Description: Populates next PMG_G2H_LUT_INFO
 *               entry with HW table entry values
 *
 * @param Station       - Station to read the table from
 * @param StartIndex    - Index of the table to start the search
 * @param PtrG2HLUTInfo - Input for the entry to be populated
 *
 * @return PMG_STATUS
 *
 * @retval PMG_STATUS_NOT_FOUND  - An G2H LUT entry is not found
 * @retval PMG_STATUS_NULL_PARAM - Provided ptr was null
 * @retval PMG_STATUS_SUCCESS    - The function returned successfully
 *******************************************************************************/
PMG_STATUS
pmgiQueryNextG2hIndexLUT(
    U8 Station,
    U16 StartIndex,
    PMG_G2H_LUT_INFO *PtrG2HLUTInfo
    );


/********************************************************************************
 * @Name: pmgiQueryNextG2HIndexCAM()
 *
 * @Description: Populates PMG_G2H_CAM_INFO with HW table entry values
 *
 * @param Station       - Station to read the table from
 * @param StartIndex    - Index of the table to start the search
 * @param PtrG2HCAMInfo - Input for the entry to be populated
 *
 * @return PMG_STATUS
 *
 * @retval PMG_STATUS_NOT_FOUND  - An G2H CAM entry is not found
 * @retval PMG_STATUS_NULL_PARAM - Provided ptr was null
 * @retval PMG_STATUS_SUCCESS    - The function returned successfully
 *******************************************************************************/
PMG_STATUS
pmgiQueryNextG2HIndexCAM(
    U8 Station,
    U16 StartIndex,
    PMG_G2H_CAM_INFO *PtrG2HCAMInfo
    );


/********************************************************************************
 * @Name: pmgiQueryNextH2gIndex()
 *
 * @Description: Populates PMG_H2G_INFO with HW table entry values
 *
 * @param StnPort       - Port number in the station
 * @param Station       - Station to read the table from
 * @param StartIndex    - Index of the table to start the search
 * @param PtrH2GInfo    - Input for the entry to be populated
 *
 *
 * @return PMG_STATUS
 *
 *
 * @retval PMG_STATUS_NOT_FOUND  - An H2G CAM entry is not found
 * @retval PMG_STATUS_NULL_PARAM - Provided ptr was null
 * @retval PMG_STATUS_SUCCESS    - The function returned successfully
 *******************************************************************************/
PMG_STATUS
pmgiQueryNextH2gIndex(
    U8 StnPort,
    U32 Station,
    U16 StartIndex,
    PMG_H2G_INFO *PtrH2GInfo
    );


/********************************************************************************
 * @Name pmgiQueryHostSynthDev()
 *
 * @Description: Populates host captured bus and remote buses for TWC and GDMA
 *
 * @param Port           - port number on the switch
 * @param HostCapBus     - host captured bus
 * @param PtrGdmaCapBus  - remote bus for GDMA
 * @param PtrTwcCapBus   - remote bus number for TWC EP
 *
 * @return PMG_STATUS
 *
 * @retval PMG_STATUS_SUCCESS   - The function returned successfully
 * @retval PMG_STATUS_NOT_FOUND - Failed to get the portProp for info
 *******************************************************************************/
PMG_STATUS
pmgiQueryHostSynthDev(
    U8 Port,
    U32 *PtrHostCapBus,
    U32 *PtrGdmaCapBus,
    U32 *PtrTwcCapBus
    );


/******************************************************************************
 *
 * @Name:   pmgiSeedCounters()
 *
 * @Description: Seeds counters of a specified type with the provided value
 *
 * @param CounterType  - Type of counters to seed
 * @param SeedingValue - Value to seed the counters with
 *
 * @note This function only operates in smart switch mode.
 *
 *****************************************************************************/
void
pmgiSeedCounters(
    PMG_COUNTER_TYPE    CounterType,
    UL64                SeedingValue
    );

/******************************************************************************
 *
 * @Name:   pmgiApplyLTRVal()
 *
 * @Description: Calls the TLP routine to handle LTR updates.
 *
 * @param Port       - Downstream port number
 * @param Value      - LTR value to be applied to SrcPort device
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 * @note Function return status from other function it calls
 *
 *****************************************************************************/
PMG_STATUS
pmgiApplyLTRVal(
    U32          Port,
    U32          Value
    );

/******************************************************************************
 *
 * @Name:   pmgiSendLTRmsg()
 *
 * @Description: Send LTR message to the host port passed in.
 *
 * @param HostPort   - Host port number
 * @param Value      - LTR value to be applied to SrcPort device
 *
 * @return #PMG_STATUS_SUCCESS on success or a PMG_STATUS error code otherwise
 *
 * @note Function return status from other function it calls
 *
 *****************************************************************************/
PMG_STATUS
pmgiSendLTRmsg(
    U32          HostPort,
    U32          Value
    );

/**
 *
 * @Name:   pmgiGetMptAssignedHostPort()
 *
 * @Description: Get the host port to which the specified MPT is assigned
 *
 * @param MptNum - MPT/IOC number
 *
 * @retval Host port number if the MPT number is assigned to a host port
 *         PMG_MAX_PORT otherwise.
 *
 *****************************************************************************/
U8 pmgiGetMptAssignedHostPort( U32 MptNum );

#endif /* !defined PMG_API_H */
