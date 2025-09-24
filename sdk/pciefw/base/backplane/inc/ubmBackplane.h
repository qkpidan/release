/***************************************************************************
 *                                                                         *
 *  (c) 2018-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  ubmBackplane.h
 *          Title:  Include file for UBM backplane support
 *     Programmer:  Srinivas Desai
 *  Creation Date:  December 26, 2018
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  05/25/20  SR    DCSG00230084: added one more parameter to get UBM fru read
 *                  status in ubmReadAndValidateFruData
 *  01/14/20  VP    PEXSW-1584: Remove function to configure the 2-wire reset
 *                              posture as it is now configured via XML
 *  01/09/20  VP    PEXSW-1575: Update ubmGetDfcStatus prototype for effciency
 *  12/15/19  VP    PEXSW-1312: Update prototype to capture LED change source
 *  11/13/19  VP    PEXSW-1510: Add prototype to set-up 2WIRE_RESET SB signal
 *  11/05/19  VP    PEXSW-1386: Add wait period before PCIe reset release
 *  09/03/19  VP    PEXSW-1396: Add prototype for Silicon Identity cmd support
 *  07/23/19  VP    PEXSW-1329: Add new prototypes to allow the caller to manage
 *                              Change Count acknowledgement logic
 *  06/16/19  VP    PEXSW-610:  Add new subroutine to get UBM DFC status info
 *  05/21/19  VP    PEXSW-1170: Modified drive hotplug handler to return PCIe
 *                  reset field and ChangeCount information
 *  01/24/19  SRD   PEXSW-508:  Added LED control function prototypes for UBM
 *  01/23/19  SRD   PEXSW-373:  Added support for surprise add/remove of drive on
 *                              UBM backplane
 *  01/23/19  VP    PEXSW-813:  Fix compile warning due to a missing space
 *  12/26/18  SRD   PEXSW-416:  Initial version
 *
 * Description
 * ------------
 *  This file contains prototypes for core UBM backplane functions
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _UBMBACKPLANE_H
#define _UBMBACKPLANE_H

#include "ubmBackplaneTypes.h"

/*****************************************
 * FUNCTIONS
 ****************************************/

BPLANE_STATUS
ubmPrepareBackplane(
    PTR_BPLANE_CONNECTOR PtrConnector,
    U64 InitTimeStamp
    );

BPLANE_STATUS
ubmPrepareController(
    PTR_BPLANE_CONNECTOR PtrConnector,
    PTR_UBM_FRU_INFO     PtrFruInfo,
    U64 InitTimeStamp
    );

BPLANE_STATUS
ubmConfigureControllerWithDefaultFeatures(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

BPLANE_STATUS
ubmGenerateSlotMapping(
    PTR_BPLANE_CONNECTOR PtrConnector,
    PTR_UBM_FRU_INFO     PtrFruInfo
    );

BPLANE_STATUS
ubmReadAndValidateFruData(
    PTR_BPLANE_CONNECTOR PtrConnector,
    PTR_UBM_FRU_INFO     PtrFruInfo,
    U8*                  PtrUbmFruReadSts
    );

UBM_CONTROLLER_OPERATIONAL_STATE
ubmReadControllerState(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

BPLANE_STATUS
ubmReadControllerIdentity(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

BPLANE_STATUS
ubmReadControllerCapability(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

BPLANE_STATUS
ubmReadSiliconIdentity(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

BPLANE_STATUS
ubmReadBackplaneInformation(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

BPLANE_STATUS
ubmReadStartingSlotInformation(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

UBM_LAST_CMD_STATUS
ubmReadLastCommandStatus(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

BPLANE_STATUS
ubmReadFromFru(
    PTR_BPLANE_CONNECTOR PtrConnector,
    U8                  *PtrBuff,
    U32                  BuffSize,
    U8                   Offset
    );

BPLANE_STATUS
ubmReadFromController(
    PTR_BPLANE_CONNECTOR PtrConnector,
    U8                  *PtrBuff,
    U32                  BuffSize
    );

BPLANE_STATUS
ubmWriteToController(
    PTR_BPLANE_CONNECTOR PtrConnector,
    PU8                  PtrBuff,
    U32                  BuffSize
    );

BPLANE_STATUS
ubmWriteReadFromController(
    PTR_BPLANE_CONNECTOR PtrConnector,
    PU8                  PtrWriteBuff,
    U32                  WriteBuffSize,
    PU8                  PtrReadBuff,
    U32                  ReadBuffSize
    );

U8
ubmCalculateChecksum(
    U8 *PtrBuff,
    U32 BuffSize,
    U8  Seed
    );

U8
ubmVerifyControllerChecksum(
    PU8 PtrBuff,
    U32 BuffSize
    );

void
ubmReleaseFru(
    PTR_UBM_FRU_INFO PtrFru
    );

void
ubmReleaseManagedHfc(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

void
ubmDeregisterFromMonitoring(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

void
ubmRegisterForMonitoring(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

BPLANE_STATUS
ubmBplaneInitializeDrives(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

BPLANE_STATUS
ubmSetControllerDFCStatusControlDescIndex(
    PTR_BPLANE_CONNECTOR PtrConnector,
    U32 DfcDescriptorIndex
    );

BPLANE_DRIVES_TYPE
ubmCheckDrivePresence(
    PTR_BPLANE_CONNECTOR PtrConnector,
    PU8 PtrDfcChangeCount,
    PU8 PtrPcieReset
    );

BPLANE_STATUS
ubmDeassertPcieReset(
    PTR_BPLANE_CONNECTOR PtrConnector,
    U32 WaitTimeMs
    );

BPLANE_STATUS
ubmWriteHfcChangeCount(
    PTR_BPLANE_CONNECTOR PtrConnector,
    PTR_UBM_HFC_CHANGE_COUNT PtrChangeCount
    );

BPLANE_STATUS
ubmReadHfcChangeCount(
    PTR_BPLANE_CONNECTOR PtrConnector,
    PTR_UBM_HFC_CHANGE_COUNT PtrChangeCount
    );

BOOL
ubmIsPRSNTSidebandSignalLow(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

BPLANE_STATUS ubmHandleDriveStatusChange(
    void * PtrConnector
    );

PTR_UBM_MANAGED_DFC
ubmBackplaneGetDfcConnector(
    PTR_BPLANE_CONNECTOR PtrConnector,
    U8 StartLane
    );

BPLANE_STATUS
ubmUpdateCacheLedState(
    void                        *PtrConnector,
    U32                         StartLane,
    UL64                        LedStateToUpdate,
    BPLANE_LED_CONTROL_SOURCE   Source
    );

BPLANE_STATUS
ubmWriteCacheLedState(
    void                        *PtrConnector,
    U32                         StartLane,
    BPLANE_LED_CONTROL_SOURCE   Source
    );

BPLANE_STATUS
ubmGetDfcStatus(
    PTR_BPLANE_CONNECTOR PtrConnector,
    PTR_UBM_MANAGED_DFC  PtrManagedDfc,
    PTR_UBM_DFC_SCD      PtrDfcStatus
    );

BPLANE_DRIVES_TYPE
ubmBplaneGetDriveTypeInstalled(
    void *PtrConnector,
    U32   StartLane
    );

BOOL
ubmResetBackplane(
    void *PtrConnector,
    void *PtrContext
    );

#endif /* #ifndef _UBMBACKPLANE_H */
