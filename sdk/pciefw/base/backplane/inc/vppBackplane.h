/***************************************************************************
 *                                                                         *
 *  (c) 2018-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  vppBackplane.h
 *          Title:  Include file for VPP backplane support
 *     Programmer:  Srinivas Desai
 *  Creation Date:  December 26, 2018
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  01/14/20  VP    PEXSW-1584: Add routine to set 2-wire reset GPIO posture
 *  12/15/19  VP    PEXSW-1312: Updates for new deferred task and LED refactor
 *  11/04/19  VP    PEXSW-1386: Prototype for Drive PERST deassertion function
 *  09/15/19  VP    PEXSW-1420: Add prototype for VPP HFC resource free function
 *  01/30/19  SRD   PEXSW-801:  Initial version
 *
 * Description
 * ------------
 *  This file contains prototypes for core VPP backplane functions
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _VPPBACKPLANE_H
#define _VPPBACKPLANE_H

#include "vppBackplaneTypes.h"

void
vppReleaseManagedHfc(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

BPLANE_STATUS
vppConfigureSideBand2WireReset(
    PTR_BPLANE_CONNECTOR PtrConnector);

BPLANE_STATUS
vppInitializeSlot(
    PTR_BPLANE_CONNECTOR ptrConnector,
    U64 InitTimeStamp
    );

U32
vppTaskConnectorInitComplete(
    BOOL                    BoolTerminate,
    PTR_BPLANE_TASK_INIT    PtrParams
    );

BPLANE_STATUS
vppSetConfigurationRegister(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

BPLANE_DRIVES_TYPE
vppCheckDrivePresence(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

U32
vppTaskDeassertPcieReset(
    BOOL                    BoolTerminate,
    PTR_BPLANE_CONNECTOR    PtrConnector
    );

BPLANE_STATUS
vppDeassertPcieReset(
    PTR_BPLANE_CONNECTOR    PtrConnector,
    U32                     WaitTimeMs
    );

BPLANE_STATUS
vppSetLed(
    PTR_BPLANE_CONNECTOR PtrConnector,
    UL64                 VppLedStatus
    );

BPLANE_STATUS
vppUpdateCacheLedState(
    void                        *PtrConnector,
    U32                         StartLane,
    UL64                        LedStateToUpdate,
    BPLANE_LED_CONTROL_SOURCE   Source
    );

BPLANE_STATUS
vppWriteCacheLedState(
    void                        *PtrConnector,
    U32                         StartLane,
    BPLANE_LED_CONTROL_SOURCE   Source
    );

void
vppRegisterForMonitoring(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

BPLANE_DRIVES_TYPE
vppBplaneGetDriveTypeInstalled(
    void *PtrConnector,
    U32   StartLane
    );

#endif /* #ifndef _VPPBACKPLANE_H */
