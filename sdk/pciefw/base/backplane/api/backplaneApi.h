/***************************************************************************
 *                                                                         *
 *  (c) 2018-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  backplaneApi.h
 *          Title:  Backplane APIs exported to SDK users
 *     Programmer:  Srinivas Desai
 *  Creation Date:  December 15, 2018
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  02/23/23  SS    DCSG01412914: Add backplane API for SBR handling
 *  12/01/21  SR    DCSG01086095: Add BP module specific conditional compilation
 *  09/27/21  KB    DCSG01046738: Update doxygen documentation
 *  12/15/19  VP    PEXSW-1312: Refactored LED APIs
 *  10/14/19  VP    PEXSW-1458: Updated bplaneiProcessVmdCmd API signature
 *  07/01/19  VP    PEXSW-1299: Added API to check for backplane connectivity
 *  06/21/19  SH    PEXSW-1104: Added API to set LED pattern
 *  06/16/19  VP    PEXSW-610:  Add new APIs to set/query drive slot attributes
 *                  and type of backplane connected
 *  05/21/19  VP    PEXSW-1170: Added trace helper functions
 *  01/24/19  SRD   PEXSW-508:  Added backplane functions to support LED update
 *  12/15/18  SRD   PEXSW-50:   Initial version
 *
 * Description
 * ------------
 *  This file contains the APIs exposed by BP module
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _BACKPLANE_API_H
#define _BACKPLANE_API_H


/** @addtogroup backplaneAPI Backplane API
 *
 * Provides the function prototypes to access the services
 *
 *  @{ */

#include "backplaneApiTypes.h"

/* this Api.h file is included in backplane.h for backplane library compilation.
 * when backplane module is being compiled and ENABLE_BACKPLANE_SUPPORT is defined in backplane.h,
 * then all INLINE definitions are excluded
 */
#if (ENABLE_BACKPLANE_SUPPORT)

/**
 *
 * @Name:           bplaneiGetTraceString()
 *
 * @Description:    This function allows caller to get a BP trace
 *                  string for given string index.
 *
 * @param           StringIndex - trace string index
 *
 * @return          char * - Pointer to trace string for given string index.
 *
 *****************************************************************************/
char *
bplaneiGetTraceString(
    U16 StringIndex
    );

/**
 *
 * @Name:           bplaneiGetMaxTraceStrings()
 *
 * @Description:    This function returns the max number of BP trace strings.
 *
 * @return          U32 - Max number of BP trace strings.
 *
 *****************************************************************************/
U32
bplaneiGetMaxTraceStrings(
    void
    );


/**
 *
 * @Name:         bplaneiPrepareBackplane
 *
 * @Description:  This routine detects any backplane connected to
 *                physical connectors based on the configuration page
 *                and collects the information about backplane slots
 *
 * @retval:       BPLANE_STATUS_SUCCESS     : Successfully read the data from the
 *                                            backplane
 *                BPLANE_STATUS_FAILED      : Failed to read data from the backplane
 *                BPLANE_STATUS_UNSUPPORTED : This feature is not supported
 *
 *****************************************************************************/
BPLANE_STATUS
bplaneiPrepareBackplane(
    void
    );

/**
 *
 * @Name:         bplaneiInitializeModule
 *
 * @Description:  This routine prepares the backplane module to create
 *                ISR and thread to handle LED management and surprise
 *                hot plug and hot remove of the drives on the backplane
 *
 *@retval:        BPLANE_STATUS_SUCCESS     : Successfully initialized backplane thread
 *                BPLANE_STATUS_FAILED      : Failed to initialize backplane thread
 *                BPLANE_STATUS_UNSUPPORTED : This feature is not supported
 *
 *****************************************************************************/
BPLANE_STATUS
bplaneiInitializeModule(
    void
    );

/******************************************************************************
 *
 * @Name:         bplaneiIsBackplaneConnected
 *
 * @Description:  This API queries the backplane module to determine if
 *                any I2C-managed backplanes are configured on the connector
 *                for the starting lane number passed
 *
 * @param         StartLaneNum : Starting physical lane number for the connector
 *                to probe for the backplane presence
 * @param         PtrPtrConnector: A opaque pointer to pointer to BP Connector
 *
 * @retval TRUE   A supported backplane is connected.
 *
 * @retval FALSE  No supported backplane is connected or error
 *                communicating with the backplane controller.
 *
 *****************************************************************************/
BOOL
bplaneiIsBackplaneConnected(
    U8 StartLaneNum,
    void **PtrPtrConnector
    );

/******************************************************************************
 *
 * @Name:         bplaneiQueryLaneCapability
 *
 * @Description:  This routine returns lane width and link speed for the
 *                starting lane number passed to this module
 *
 * @param StartLaneNum : Starting physical lane number corresponding to
 *                       the Drive Facing Connector for which lane
 *                       capabilities need to be returned
 * @param PtrLaneWidth : Maximum Supported Lane width for the DFC
 * @param ptrLinkSpeed : Maximum Supported Link speed for the DFC
 *
 * @retval        BPLANE_STATUS_SUCCESS - Returns Maximum Supported Lane Width
 *                                        and Link Speed
 *                BPLANE_STATUS_FAILED - Backplane communication has failed
 *                BPLANE_STATUS_NOT_ENABLED - Backplane support is not enabled
 *****************************************************************************/
BPLANE_STATUS
bplaneiQueryLaneCapability(
    U8 StartLaneNum,
    U8 *PtrLaneWidth,
    U8 *ptrLinkSpeed
    );


/**
 *
 * @Name:         bplaneiQueryDriveStatus
 *
 * @Description:  This routine returns whether physical drive is installed
 *                on this physical lane or not
 *
 * @param StartLaneNum - Starting physical lane number for which device
 *                       information to be returned
 *
 * @retval:       BPLANE_DRIVE_TYPE_SLOT_EMPTY : If no drive installed on the
 *                                               physical lane
 *                BPLANE_DRIVE_TYPE_QUAD_PCIE  : Quad PCIe drive installed on
 *                                               the physical lane
 *                BPLANE_DRIVE_TYPE_UNSUPPORTED : This feature is not supported
 *
 *****************************************************************************/
BPLANE_DRIVES_TYPE
bplaneiQueryDriveStatus(
    U8 StartLaneNum
    );

/******************************************************************************
 *
 * @Name:         bplaneiIsSlotPowerCapable
 *
 * @Description:  This API queries the backplane controller to determine if
 *                the slot power can be controlled for a specific slot.
 *
 *
 * @param:        StartLaneNum : Starting physical lane number for the drive slot
 *                to be queried for power control capability
 *
 * @retval TRUE   Slot power can be controlled for the drive slot.
 *
 * @retval FALSE  The power can not be controlled or an error occurred while
 *                communicating with the backplane controller.
 *
 *****************************************************************************/
BOOL
bplaneiIsSlotPowerCapable(
    U8 StartLaneNum
    );

/**
 * @Name:   bplaneiIsDeviceOff()
 *
 * @Description: This API queries the backplane controller to read the
 *               Device Off status for a specified drive slot.
 *
 * @param LaneNum - Startlane of the drive slot
 *
 * @retval TRUE The device power is turned off for this slot.
 *
 * @retval FALSE The device power is either turned on or an error occurred
 *               communicating with the controller.
 *
 * @note - This API can be used only after bplaneiPrepareBackplane()
 *****************************************************************************/
BOOL
bplaneiIsDeviceOff(
    U8 LaneNum
    );

/**
 *
 * @Name:         bplaneiDeviceTurnOn
 *
 * @Description:  This routine turns on the device installed on the physical
 *                lane
 *
 * @param StartLaneNum : Starting physical lane number for which
 *                       device has to be turned on
 *
 * @retval:       BPLANE_STATUS_SUCCESS      : Drive has successfully turned on
 *                BPLANE_STATUS_FAILED       : Failed to turn on the device
 *                BPLANE_STATUS_INVALID_LANE : Invalid Physical lane has passed
 *                                             to this routine
 *                BPLANE_STATUS_UNSUPPORTED  : Device on functionality is not
 *                                             supported
 *
 *****************************************************************************/
BPLANE_STATUS
bplaneiDeviceTurnOn(
    U8 StartLaneNum
    );

/**
 *
 * @Name:         bplaneiDeviceTurnOff
 *
 * @Description:  This routine turns off the device installed on the physical
 *                lane
 *
 * @param StartLaneNum : Starting physical lane number for which
 *                       device has to be turned off
 *
 * @retval:       BPLANE_STATUS_SUCCESS      : Drive has successfully turned off
 *                BPLANE_STATUS_FAILED       : Failed to turn off the device
 *                BPLANE_STATUS_INVALID_LANE : Invalid Physical lane has passed
 *                                             to this routine
 *                BPLANE_STATUS_UNSUPPORTED  : Device off functionality is not
 *                                             supported
 *
 *****************************************************************************/
BPLANE_STATUS
bplaneiDeviceTurnOff(
    U8 StartLaneNum
    );

/**
 * @Name:   bplaneiGetBackplaneType()
 *
 * @Description: This API returns the type of backplane
 *               connected to the PCIe port
 *
 * @param StartLaneNum  - Startlane of the PCIe port
 *
 * @return #BPLANE_TYPE - Returns the backplane type.
 *
 * @note - Return value is BPLANE_TYPE_NONE, when there is no backplane
 *         connected or there is a problem with the backplane.
 * @note - Return value is BPLANE_TYPE_UNKNOWN, if the probing has not started
 *         or it is in-progress or when called before bplaneiPrepareBackplane()
 *
 *****************************************************************************/
BPLANE_TYPE
bplaneiGetBackplaneType(
    U8 StartLaneNum
    );

/**
 * @Name:   bplaneiGetSlotInfo()
 *
 * @Description: This API returns information about a drive slot
 *               pertaining to the connected backplane.
 *
 * @param LaneNum - Startlane of the drive
 * @param PtrSlotInfo   - Pointer to return drive slot information.
 *
 * @retval BPLANE_STATUS_SUCCESS PCIe Lane information is returned.
 * @retval BPLANE_STATUS_NOT_ENABLED Either not connected to a
 *                        supported backplane or controller
 *                        communication is not established.
 *
 * @note - This API can be used only after bplaneiPrepareBackplane()
 *
 *****************************************************************************/
BPLANE_STATUS
bplaneiGetSlotInfo(
    U8 LaneNum,
    PTR_BPLANE_SLOT_INFO PtrSlotInfo
    );

/**
 * @Name:           bplaneiProcessVmdCmd
 *
 * @Description:    This routine process the VMD command sent by the host
 *                  to manage the backplane slot.
 *
 * @param LaneNum:   Lane number on Atlas
 * @param LedState:  LedState value got from the host
 * @param boolVmdEn: Interpret AI & PI fields in Slot Control as VMD
 *                   LED pattern (True) or PCIe defined LED behavior (False)
 *
 *****************************************************************************/
void
bplaneiProcessVmdCmd(
    U32 LaneNum,
    U32 LedState,
    U8 boolVmdEn
    );

/******************************************************************************
 *
 * @Name:           bplaneiSetDeviceSlotStatus
 *
 * @Description:    This function is a wrapper function for updating the
 *                  backplane device slot status for the specified lane
 *
 * @param           LaneNum    : Downstream port index
 * @param           SlotStatus : SES Array Device Slot Element status to set
 *
 * @return          BPLANE_STATUS_SUCCESS : Successfully added the task to the
 *                                          list
 *                  BPLANE_STATUS_FAILED  : Unable to add the task to the list
 *
 *****************************************************************************/
BPLANE_STATUS
bplaneiSetDeviceSlotStatus(
    U32 LaneNum,
    U32 SlotStatus
    );

/**
 *
 * @Name:         bplaneiProcessNpemCmd
 *
 * @Description:  This routine process the NPEM command sent by the host
 *                to manage the backplane slot.
 *
 * @param LaneNum  : Starting physical lane number of the connector
 *                   to manage the backplane slot.
 * @param RegValue : NPEM command TLP value.
 *
 *****************************************************************************/
void
bplaneiProcessNpemCmd(
    U32 LaneNum,
    U32 RegValue
    );


/******************************************************************************
 * @Name:           bplaneiCacheNewLedState
 *
 * @Description:    Caches the new LED state on the specificed drive slot
 *
 * @param  LaneNum : Starting lane# for the PCIe drive slot
 * @param  LedStateMask: New LED state(s)
 * @param  Source:   Host interface method resposible for this LED update
 *                   (VMD, SES, NPEM, SHPC, CLI etc)
 *
 * @retval #BPLANE_STATUS_SUCCESS: Cached the new LED state for future application
 * @retval #BPLANE_STATUS_FAILED:  Unable to cache the new LED state
 *
 * @note:  The caller must ensure that the LedState is valid
 *
 *****************************************************************************/
BPLANE_STATUS
bplaneiCacheNewLedState(
    U32                         LaneNum,
    UL64                        LedStateMask,
    BPLANE_LED_CONTROL_SOURCE   Source
    );

/******************************************************************************
 * @Name:           bplaneiApplyNewLedState
 *
 * @Description:    Applies the cached LED state on the specificed drive slot
 *
 * @param  LaneNum : Starting lane# for the PCIe drive slot
 * @param  Source: Host interface method resposible for this LED operation
 *                 (VMD, SES, NPEM, SHPC)
 *
 * @retval #BPLANE_STATUS_SUCCESS: Cached LED state is applied to drive slot
 * @retval #BPLANE_STATUS_FAILED:  Unable to effect the cached LED state
 *
 *****************************************************************************/
BPLANE_STATUS
bplaneiApplyNewLedState(
    U32                         LaneNum,
    BPLANE_LED_CONTROL_SOURCE   Source
    );

/**
 * @Name:           bplaneiDriveTypeInstalled
 *
 * @Description:    This routine returns the status of drive installed on the
 *                  corresponding lane number
 *
 * @param           LaneNum : Lane number on the atlas
 *
 * @retval          TRUE: Drive detected
 * @retval          FALSE:  Drive not detected
 *
 *****************************************************************************/
BOOL
bplaneiDriveTypeInstalled(
    U32 LaneNum
    );

/**
 * @Name:   bplaneiDsSBRHandler()
 *
 * @Description:  Backplane API for handling the SBR event. For the direct
 *                attach backplane type, if the TRIGGER_PERST_ON_SBR flag
 *                is set then this will assert/deassert the PERST line
 *                based on the parameter.
 *
 * @param Port - Port number on which SBR event has happened
 * @param Set  - When TRUE SBR bit is being set; when FALSE
 *               SBR bit is being cleared
 *
 ******************************************************************************/
void
bplaneiDsSBRHandler(
    U8 Port,
    BOOL Set
    );

/**
 * @Name:   bplaneiMaxDeassertDelay()
 *
 * @Description: Backplane API to get the max PERST deassert delay in ms
 *               for the ports set in the Mask. This will consider only
 *               the ports which are of Direct attach backplane type and
 *               has TRIGGER_PERST_ON_SBR flag set.
 *
 * @param Mask - BitMask where each bit corresponds to one port. Bit is
 *               set for those ports which needs to be considered for the
 *               max delay computation.
 *
 * @return     - Returns the max PERST deassert delay in ms
 *
 ******************************************************************************/
U32
bplaneiMaxDeassertDelay(
    PU32 Mask
    );

#else

/* When the backplane module is disabled from the platform build, API's INLINEs definitions are included
 * so that none of the backplane module symbols are linked. The INLINE definitions mostly do nothing
 * or return error and they just replaces the functions/APIs that normally makes backplane library
 * to be linked.
 */

/**
 *
 * @Name:           bplaneiGetTraceString()
 *
 * @Description:    This function allows caller to get a BP trace
 *                  string for given string index.
 *
 * @param           StringIndex - trace string index
 *
 * @return          char * - Pointer to trace string for given string index.
 *
 *****************************************************************************/
INLINE char * bplaneiGetTraceString( U16 StringIndex )
{
    return NULL;
}

/**
 *
 * @Name:           bplaneiGetMaxTraceStrings()
 *
 * @Description:    This function returns the max number of BP trace strings.
 *
 * @return          U32 - Max number of BP trace strings.
 *
 *****************************************************************************/
INLINE U32 bplaneiGetMaxTraceStrings(void )
{
    return NULL;
}


/**
 *
 * @Name:         bplaneiPrepareBackplane
 *
 * @Description:  This routine detects any backplane connected to
 *                physical connectors based on the configuration page
 *                and collects the information about backplane slots
 *
 * @retval:       BPLANE_STATUS_SUCCESS     : Successfully read the data from the
 *                                            backplane
 *                BPLANE_STATUS_FAILED      : Failed to read data from the backplane
 *                BPLANE_STATUS_UNSUPPORTED : This feature is not supported
 *                BPLANE_STATUS_NOT_ENABLED : Backplane support is not enabled
 *
 *****************************************************************************/
INLINE BPLANE_STATUS bplaneiPrepareBackplane( void )
{
    return BPLANE_STATUS_NOT_ENABLED;
}

/**
 *
 * @Name:         bplaneiInitializeModule
 *
 * @Description:  This routine prepares the backplane module to create
 *                ISR and thread to handle LED management and surprise
 *                hot plug and hot remove of the drives on the backplane
 *
 *@retval:        BPLANE_STATUS_SUCCESS     : Successfully initialized backplane thread
 *                BPLANE_STATUS_FAILED      : Failed to initialize backplane thread
 *                BPLANE_STATUS_UNSUPPORTED : This feature is not supported
 *                BPLANE_STATUS_NOT_ENABLED : Backplane support is not enabled
 *
 *****************************************************************************/
INLINE BPLANE_STATUS bplaneiInitializeModule( void )
{
    return BPLANE_STATUS_NOT_ENABLED;
}

/******************************************************************************
 *
 * @Name:         bplaneiIsBackplaneConnected
 *
 * @Description:  This API queries the backplane module to determine if
 *                any I2C-managed backplanes are configured on the connector
 *                for the starting lane number passed
 *
 * @param         StartLaneNum : Starting physical lane number for the connector
 *                to probe for the backplane presence
 * @param         PtrPtrConnector: A opaque pointer to pointer to BP Connector
 *
 * @retval TRUE   A supported backplane is connected.
 *
 * @retval FALSE  No supported backplane is connected or error
 *                communicating with the backplane controller.
 *
 *****************************************************************************/
INLINE BOOL bplaneiIsBackplaneConnected( U8 StartLaneNum,void **PtrPtrConnector )
{
    return FALSE;
}


/******************************************************************************
 *
 * @Name:         bplaneiQueryLaneCapability
 *
 * @Description:  This routine returns lane width and link speed for the
 *                starting lane number passed to this module
 *
 * @param StartLaneNum : Starting physical lane number corresponding to
 *                       the Drive Facing Connector for which lane
 *                       capabilities need to be returned
 * @param PtrLaneWidth : Maximum Supported Lane width for the DFC
 * @param ptrLinkSpeed : Maximum Supported Link speed for the DFC
 *
 * @retval        BPLANE_STATUS_SUCCESS - Returns Maximum Supported Lane Width
 *                                        and Link Speed
 *                BPLANE_STATUS_FAILED - Backplane communication has failed
 *                BPLANE_STATUS_NOT_ENABLED - Backplane support is not enabled
 *****************************************************************************/
INLINE BPLANE_STATUS bplaneiQueryLaneCapability( U8 StartLaneNum, U8 *PtrLaneWidth, U8 *ptrLinkSpeed )
{
    return BPLANE_STATUS_NOT_ENABLED;
}


/**
 *
 * @Name:         bplaneiQueryDriveStatus
 *
 * @Description:  This routine returns whether physical drive is installed
 *                on this physical lane or not
 *
 * @param StartLaneNum - Starting physical lane number for which device
 *                       information to be returned
 *
 * @retval:       BPLANE_DRIVE_TYPE_SLOT_EMPTY : If no drive installed on the
 *                                               physical lane
 *                BPLANE_DRIVE_TYPE_QUAD_PCIE  : Quad PCIe drive installed on
 *                                               the physical lane
 *                BPLANE_DRIVE_TYPE_UNSUPPORTED : This feature is not supported
 *
 *****************************************************************************/
INLINE BPLANE_DRIVES_TYPE bplaneiQueryDriveStatus( U8 StartLaneNum )
{
    return BPLANE_DRIVE_TYPE_UNSUPPORTED;
}

/******************************************************************************
 *
 * @Name:         bplaneiIsSlotPowerCapable
 *
 * @Description:  This API queries the backplane controller to determine if
 *                the slot power can be controlled for a specific slot.
 *
 *
 * @param:        StartLaneNum : Starting physical lane number for the drive slot
 *                to be queried for power control capability
 *
 * @retval TRUE   Slot power can be controlled for the drive slot.
 *
 * @retval FALSE  The power can not be controlled or an error occurred while
 *                communicating with the backplane controller.
 *
 *****************************************************************************/
INLINE BOOL bplaneiIsSlotPowerCapable( U8 StartLaneNum )
{
    return FALSE;
}

/**
 * @Name:   bplaneiIsDeviceOff()
 *
 * @Description: This API queries the backplane controller to read the
 *               Device Off status for a specified drive slot.
 *
 * @param LaneNum - Startlane of the drive slot
 *
 * @retval TRUE The device power is turned off for this slot.
 *
 * @retval FALSE The device power is either turned on or an error occurred
 *               communicating with the controller.
 *
 * @note - This API can be used only after bplaneiPrepareBackplane()
 *****************************************************************************/
INLINE BOOL bplaneiIsDeviceOff( U8 LaneNum )
{
    return FALSE;
}

/**
 *
 * @Name:         bplaneiDeviceTurnOn
 *
 * @Description:  This routine turns on the device installed on the physical
 *                lane
 *
 * @param StartLaneNum : Starting physical lane number for which
 *                       device has to be turned on
 *
 * @retval:       BPLANE_STATUS_SUCCESS      : Drive has successfully turned on
 *                BPLANE_STATUS_FAILED       : Failed to turn on the device
 *                BPLANE_STATUS_INVALID_LANE : Invalid Physical lane has passed
 *                                             to this routine
 *                BPLANE_STATUS_UNSUPPORTED  : Device on functionality is not
 *                                             supported
 *                BPLANE_STATUS_NOT_ENABLED : Backplane support is not enabled
 *
 *****************************************************************************/
INLINE BPLANE_STATUS bplaneiDeviceTurnOn( U8 StartLaneNum )
{
    return BPLANE_STATUS_NOT_ENABLED;
}

/**
 *
 * @Name:         bplaneiDeviceTurnOff
 *
 * @Description:  This routine turns off the device installed on the physical
 *                lane
 *
 * @param StartLaneNum : Starting physical lane number for which
 *                       device has to be turned off
 *
 * @retval:       BPLANE_STATUS_SUCCESS      : Drive has successfully turned off
 *                BPLANE_STATUS_FAILED       : Failed to turn off the device
 *                BPLANE_STATUS_INVALID_LANE : Invalid Physical lane has passed
 *                                             to this routine
 *                BPLANE_STATUS_UNSUPPORTED  : Device off functionality is not
 *                                             supported
 *                BPLANE_STATUS_NOT_ENABLED : Backplane support is not enabled
 *
 *****************************************************************************/
INLINE BPLANE_STATUS bplaneiDeviceTurnOff(U8 StartLaneNum )
{
    return BPLANE_STATUS_NOT_ENABLED;
}

/**
 * @Name:   bplaneiGetBackplaneType()
 *
 * @Description: This API returns the type of backplane
 *               connected to the PCIe port
 *
 * @param StartLaneNum  - Startlane of the PCIe port
 *
 * @return #BPLANE_TYPE - Returns the backplane type.
 *
 * @note - Return value is BPLANE_TYPE_NONE, when there is no backplane
 *         connected or there is a problem with the backplane.
 * @note - Return value is BPLANE_TYPE_UNKNOWN, if the probing has not started
 *         or it is in-progress or when called before bplaneiPrepareBackplane()
 *
 *****************************************************************************/
INLINE BPLANE_TYPE bplaneiGetBackplaneType( U8 StartLaneNum )
{
    return BPLANE_TYPE_NONE;
}

/**
 * @Name:   bplaneiGetSlotInfo()
 *
 * @Description: This API returns information about a drive slot
 *               pertaining to the connected backplane.
 *
 * @param LaneNum - Startlane of the drive
 * @param PtrSlotInfo   - Pointer to return drive slot information.
 *
 * @retval BPLANE_STATUS_SUCCESS PCIe Lane information is returned.
 * @retval BPLANE_STATUS_NOT_ENABLED Either not connected to a
 *                        supported backplane or controller
 *                        communication is not established.
 *
 * @note - This API can be used only after bplaneiPrepareBackplane()
 *
 *****************************************************************************/
INLINE BPLANE_STATUS bplaneiGetSlotInfo( U8 LaneNum, PTR_BPLANE_SLOT_INFO PtrSlotInfo )
{
    return BPLANE_STATUS_NOT_ENABLED;
}

/**
 * @Name:           bplaneiProcessVmdCmd
 *
 * @Description:    This routine process the VMD command sent by the host
 *                  to manage the backplane slot.
 *
 * @param LaneNum:   Lane number on Atlas
 * @param LedState:  LedState value got from the host
 * @param boolVmdEn: Interpret AI & PI fields in Slot Control as VMD
 *                   LED pattern (True) or PCIe defined LED behavior (False)
 *
 *****************************************************************************/
INLINE void bplaneiProcessVmdCmd( U32 LaneNum, U32 LedState, U8 boolVmdEn )
{
    return;
}
/******************************************************************************
 *
 * @Name:           bplaneiSetDeviceSlotStatus
 *
 * @Description:    This function is a wrapper function for updating the
 *                  backplane device slot status for the specified lane
 *
 * @param           LaneNum    : Downstream port index
 * @param           SlotStatus : SES Array Device Slot Element status to set
 *
 * @return          BPLANE_STATUS_SUCCESS : Successfully added the task to the
 *                                          list
 *                  BPLANE_STATUS_FAILED  : Unable to add the task to the list
 *                  BPLANE_STATUS_NOT_ENABLED : Backplane support is not enabled
 *
 *****************************************************************************/
INLINE BPLANE_STATUS bplaneiSetDeviceSlotStatus( U32 LaneNum, U32 SlotStatus )
{
    return BPLANE_STATUS_NOT_ENABLED;
}

/**
 *
 * @Name:         bplaneiProcessNpemCmd
 *
 * @Description:  This routine process the NPEM command sent by the host
 *                to manage the backplane slot.
 *
 * @param LaneNum  : Starting physical lane number of the connector
 *                   to manage the backplane slot.
 * @param RegValue : NPEM command TLP value.
 *
 *****************************************************************************/
INLINE void bplaneiProcessNpemCmd( U32 LaneNum, U32 RegValue )
{
    return;
}

/******************************************************************************
 * @Name:           bplaneiCacheNewLedState
 *
 * @Description:    Caches the new LED state on the specificed drive slot
 *
 * @param  LaneNum : Starting lane# for the PCIe drive slot
 * @param  LedStateMask: New LED state(s)
 * @param  Source:   Host interface method resposible for this LED update
 *                   (VMD, SES, NPEM, SHPC, CLI etc)
 *
 * @retval #BPLANE_STATUS_SUCCESS: Cached the new LED state for future application
 * @retval #BPLANE_STATUS_FAILED:  Unable to cache the new LED state
 * @retval #BPLANE_STATUS_NOT_ENABLED : Backplane support is not enabled
 *
 * @note:  The caller must ensure that the LedState is valid
 *
 *****************************************************************************/
INLINE BPLANE_STATUS bplaneiCacheNewLedState(
    U32                         LaneNum,
    UL64                        LedStateMask,
    BPLANE_LED_CONTROL_SOURCE   Source
    )
{
    return BPLANE_STATUS_NOT_ENABLED;
}

/******************************************************************************
 * @Name:           bplaneiApplyNewLedState
 *
 * @Description:    Applies the cached LED state on the specificed drive slot
 *
 * @param  LaneNum : Starting lane# for the PCIe drive slot
 * @param  Source: Host interface method resposible for this LED operation
 *                 (VMD, SES, NPEM, SHPC)
 *
 * @retval #BPLANE_STATUS_SUCCESS: Cached LED state is applied to drive slot
 * @retval #BPLANE_STATUS_FAILED:  Unable to effect the cached LED state
 * @retval #BPLANE_STATUS_NOT_ENABLED : Backplane support is not enabled
 *
 *****************************************************************************/
INLINE BPLANE_STATUS bplaneiApplyNewLedState(
    U32                         LaneNum,
    BPLANE_LED_CONTROL_SOURCE   Source
    )
{
    return BPLANE_STATUS_NOT_ENABLED;
}

/**
 * @Name:           bplaneiDriveTypeInstalled
 *
 * @Description:    This routine returns the status of drive installed on the
 *                  corresponding lane number
 *
 * @param           LaneNum : Lane number on the atlas
 *
 * @retval          TRUE: Drive detected
 * @retval          FALSE:  Drive not detected
 *
 *****************************************************************************/
INLINE BOOL bplaneiDriveTypeInstalled( U32 LaneNum )
{
    return FALSE;
}

/**
 * @Name:   bplaneiDsSBRHandler()
 *
 * @Description:  Backplane API for handling the SBR event. For the direct
 *                attach backplane type, if the TRIGGER_PERST_ON_SBR flag
 *                is set then this will assert/deassert the PERST line
 *                based on the parameter.
 *
 * @param Port - Port number on which SBR event has happened
 * @param Set  - When TRUE SBR bit is being set; when FALSE
 *               SBR bit is being cleared
 *
 ******************************************************************************/
INLINE void bplaneiDsSBRHandler(U8 Port, BOOL Set)
{
    return;
}

/**
 * @Name:   bplaneiMaxDeassertDelay()
 *
 * @Description: Backplane API to get the max PERST deassert delay in ms
 *               for the ports set in the Mask. This will consider only
 *               the ports which are of Direct attach backplane type and
 *               has TRIGGER_PERST_ON_SBR flag set.
 *
 * @param Mask - BitMask where each bit corresponds to one port. Bit is
 *               set for those ports which needs to be considered for the
 *               max delay computation.
 *
 * @return     - Returns the max PERST deassert delay in ms
 *
 ******************************************************************************/
INLINE U32 bplaneiMaxDeassertDelay(PU32 Mask)
{
	return 0;
}

#endif

/** @} */

#endif /* #ifndef _BACKPLANE_API_H */
