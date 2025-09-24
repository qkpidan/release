/***************************************************************************
 *                                                                         *
 *  (c) 2023 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  daBackplane.c
 *          Title:  Direct attach backplane support
 *     Programmer:  Shivaraj Shetty
 *  Creation Date:  February 08, 2023
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  02/23/23  SS    DCSG01412914: Initial version
 *
 * Description
 * ------------
 *  This file contains code for Direct Attach backplane core functions
 *
 *-----------------------------------------------------------------------------
 */

#include "daBackplane.h"

/******************************************************************************
 *
 * @Name:           daBPInitializeSlot
 *
 * @Description:    This routine does the initialization of Direct Attach backplane slot
 *
 * @param           PtrConnector:  Connector of the backplane
 * @param           InitTimeStamp: Time when Backplane Initialization Started
 *
 * @retval          #BPLANE_STATUS_SUCCESS: Slot initialized successfully
 *
 *****************************************************************************/
BPLANE_STATUS
daBPInitializeSlot(
    PTR_BPLANE_CONNECTOR PtrConnector,
    U64 InitTimeStamp
    )
{
    // Register callback functions to handle hot-plug and LED events
    daBPRegisterForMonitoring( PtrConnector );

    /* CPRSNT# based interrupt operation */
    PtrConnector->InterruptMode = BPLANE_INTERRUPT_MODE_NONE;
    PtrConnector->BplaneType = BPLANE_TYPE_DIRECT;
    PtrConnector->State = BPLANE_STATE_PROBE_DONE;

    return BPLANE_STATUS_SUCCESS;
}


/*******************************************************************************
 *
 * @Name:         daBPRegisterForMonitoring
 *
 * @Description:  This routine initializes function pointers for Direct Attach backplane
 *
 * @param:        PtrConnector : Pointer to physical connector
 *
 ******************************************************************************/
void daBPRegisterForMonitoring( PTR_BPLANE_CONNECTOR PtrConnector )
{
    PtrConnector->BplaneMonitorFunctions.PtrHandleDriveStatusChange = NULL;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneWriteCacheLedState = NULL;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneUpdateCacheLedState = NULL;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneGetDriveTypeInstalled = NULL;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneGetSlotInfo = NULL;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneResetController = NULL;
}
