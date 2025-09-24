/***************************************************************************
 *                                                                         *
 *  (c) 2018-2020 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  i2cHpBackplane.h
 *          Title:  Include file for I2C Hotplug backplane support
 *     Programmer:  Shrikanta Hegde
 *  Creation Date:  May 17, 2019
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  12/15/19  VP    PEXSW-1312: Updates for new deferred scheduler and FSM usage
 *  05/17/19  SH    PEXSW-1103: Initial version
 *
 * Description
 * ------------
 *  This file contains prototypes for core I2C Hotplug backplane functions
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _I2CHPBACKPLANE_H
#define _I2CHPBACKPLANE_H

#include "i2cHpBackplaneTypes.h"


/******************************************************************************
 *
 * @Name:           i2cHpBpInitialize
 *
  * @Description: Create a deferred task to complete I2C backplane initalization
 *
 * @param PtrConnector Connector of the backplane
 *
 * @param InitTimeStamp Time when Backplane Initialization Started
 *
 * @retval #BPLANE_STATUS_SUCCESS: Successfully initialized I2C BP slot
 * @retval #BPLANE_STATUS_NO_RESOURCE Initialization failed due to less resource
 * @retval #BPLANE_STATUS_SLAVE_NOT_RESPONDING Backplane not responding
 *
 * @note
 *        Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS
i2cHpBpInitialize(
    PTR_BPLANE_CONNECTOR ptrConnector,
    U64 InitTimeStamp
    );

/*******************************************************************************
 *
 * @Name:         i2cHpBpRegisterForMonitoring
 *
 * @Description:  Register BP specific function handler to BP framework
 *
 * @param PtrConnector Pointer to physical connector
 *
 *
 ******************************************************************************/
static void i2cHpBpRegisterForMonitoring( PTR_BPLANE_CONNECTOR PtrConnector );

/*******************************************************************************
 *
 * @Name:         i2cHpBpHandleLedRequest
 *
 * @Description:  This routine update LED state cache of the backplane
 *
 * @param PtrConnector - Pointer to physical connector
 * @param StartLane - Start lane of the connector
 * @param LedStateToUpdate - LED state to update the cache
 * @param Source - Host I/F that triggered the LED update
 *
 * @retval #BPLANE_STATUS_SUCCESS Successuflly updated cache for ledstate
 * @retval #BPLANE_STATUS_NULL_PARAM NULL pointer passed
 * @retval #BPLANE_STATUS_INVALID_LANE BP not conneted to this lane
 * @retval #BPLANE_STATUS_UNSUPPORTED unsupported LED pattern
 *
 * @note Function has multiple returns
 *
 ******************************************************************************/
BPLANE_STATUS
i2cHpBpHandleLedRequest(
    void                        *PtrConnector,
    U32                         StartLane,
    UL64                        LedStateToUpdate,
    BPLANE_LED_CONTROL_SOURCE   Source
    );

/*******************************************************************************
 *
 * @Name:         i2cHpBpWriteCachedLedRequest
 *
 * @Description:  This routine sends LED state request to backplane
 *
 * @param PtrConnector - Pointer to physical connector
 * @param StartLane - Start lane of the connector
 * @param Source - Host I/F that triggered the LED update
 *
 * @retval #BPLANE_STATUS_SUCCESS LED request sent to BP
 * @retval #BPLANE_STATUS_NULL_PARAM Unsupported backplane for updating
 *                                           ledstate
 *
 * @note
 *        Function has multiple returns
 *
 ******************************************************************************/
BPLANE_STATUS
i2cHpBpWriteCachedLedRequest(
    void                        *PtrConnector,
    U32                         StartLane,
    BPLANE_LED_CONTROL_SOURCE   Source
    );

/******************************************************************************
 *
 * @Name:           i2cBpTaskConnectorCompleteInit
 *
 * @Description:    Handles both stages of initialization of I2C hot-plug BP
 *
 * @param BoolTerminate - Flag to indicate final time task will be allowed to
 *                        execute & should cleanup if TRUE
 * @param PtrParams     - Parameters for initialization task
 *
 * @return The number of milliseconds before task should execute again or
 *         #BPLANE_DEFER_TASK_TERMINATE if no longer needs to be called again
 *
 * @note This function is expected to be called as a deferred task
 * @note The passed in parameter structure memory will be freed when task terminates
 * @note Function has multiple returns
 *
 *****************************************************************************/
U32
i2cBpTaskConnectorCompleteInit(
    BOOL                        BoolTerminate,
    PTR_BPLANE_TASK_INIT        PtrParams
    );

/******************************************************************************
 *
 * @Name:         i2cHpBpTaskPoll
 *
 * @Description:  Check and handle connector for drive hot-plug events
 *
 * @param BoolTerminate - Flag to indicate final time task will be allowed to
 *                        execute & should cleanup if TRUE
 * @param PtrParams     - Parameters for polling task

 *
 * @return The number of milliseconds before task should execute again or
 *         #BPLANE_DEFER_TASK_TERMINATE if no longer needs to be called again
 *
 * @note This function is expected to be called as a deferred task
 * @note The passed in parameter structure memory will be freed when task terminates
 * @note Function has multiple returns
 *
 *****************************************************************************/
U32
i2cHpBpTaskPoll(
    BOOL                    BoolTerminate,
    PTR_BPLANE_TASK_POLL    PtrParams
    );

/******************************************************************************
 *
 * @Name:           i2cHpBpSmInitializing
 *
 * @Description:    FSM state - I2C HP Backplane is being initialized
 *
 * @param PtrConnector - BP Connector that is getting initialized
 * @param event        - state machine transition event
 *
 *****************************************************************************/
void
i2cHpBpSmInitializing(
    PTR_BPLANE_CONNECTOR ptrConnector,
    I2CHP_SM_EVENT event
    );

/******************************************************************************
 *
 * @Name:           i2cHpBpSmPolling
 *
 * @Description:    FSM state - Change in Drive Presence is being polled
 *
 * @param PtrConnector - BP Connector that is polled
 * @param event        - state machine transition event
 *
 *****************************************************************************/
void
i2cHpBpSmPolling(
    PTR_BPLANE_CONNECTOR ptrConnector,
    I2CHP_SM_EVENT event
    );

#endif /* #ifndef _I2CHPBACKPLANE_H */
