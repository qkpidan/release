/***************************************************************************
 *                                                                         *
 *  (c) 2018-2021 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  i2cHpBackplaneTypes.h
 *          Title:  Include file for backplane support
 *     Programmer:  Shrikanta Hegde
 *  Creation Date:  May 17, 2019
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  03/04/21  PN    DCSG00646850 Support Lenovo I2C hot plug Backplane ( VS Only )
 *  12/15/19  VP    PEXSW-1312: Add FSM events for Init and Poll states
 *  05/17/19  SH    PEXSW-1103: Initial version
 *
 * Description
 * ------------
 *  This file contains structure declarations and utilities for I2C-Hotplug backplane module
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _I2CHPBACKPLANETYPES_H
#define _I2CHPBACKPLANETYPES_H

#include "backplane.h"

/* 7 Bit I2C slave address */
#define I2CHP_BPLANE_I2C_SLAVE_ADDRESS         ( 0x38 )

/* Default wait time for I2C backplane to be up on cold boot */
#define I2CHP_DEFAULT_COLD_BOOT_WAIT_TIME_MS   ( 1000 )

/* Default wait time between PERST assert & de-assert */
#define I2CHP_PERST_WAIT_TIME_MSEC             ( 250 )

#define I2CHP_SLOT_ID_OFFSET                   (0x5)
#define I2CHP_CONTROL_STATUS_REG1_OFFSET       (0x7)
#define I2CHP_CONTROL_STATUS_REG0_OFFSET       (0x8)


#define  I2CHP_PERSET_ASSERT_LED_OFF           (0xe1)
#define  I2CHP_PERSET_DEASSERT_LED_OFF         (0x69)

#define IS_DRIVE_ABSENT(r)                     ( ( ( (r) & 0x20 ) >> 5 ) & ( ( (r) & 0x08 ) >> 3 ) & ( ( (r) & 0x04) >> 2 ) )

#define I2CHP_LED_OFF_REG_VALUE                (0x01)
#define I2CHP_LED_ON_REG_VALUE                 (0x40)
#define I2CHP_LED_LOCATE_REG_VALUE             (0x46)
#define I2CHP_LED_REBUILD_REG_VALUE            (0x42)
#define I2CHP_LED_MASK                         (0x47)

#define I2CHP_DATA_PARITY_OFFSET               (0x7)

#define I2CHP_PERST_NOT_ASSERTED               (0x8)

#define I2CHP_BP_POLL_INTERVAL_MS              (500)      //500ms
#define I2CHP_BP_POLL_SKIP_INTERVAL_MS         (500)      //to delay first polling


typedef struct _I2CHP_MANAGED_HFC
{
    U8                 BpConnected;          /**< BP connected status to particular connector */
    U8                 DrivePresent;        /**< Drive presence status */
    U16                SlotNumber;           /**< Slot number fetched from BP */
    U8                 LedRegValue;          /**< LED register value to configure BP */
    U8                 NewDeviceFound;       /**< flag to indicate new device detected on slot */
    U8                 Reserved[2];
}I2CHP_MANAGED_HFC, *PTR_I2CHP_MANAGED_HFC;

#define IS_I2CHP_BP_CONNECTED(ptrhfc)          (( (PTR_I2CHP_MANAGED_HFC)(ptrhfc))->BpConnected)

typedef enum _I2CHP_SM_EVENT
{
    I2CHP_SM_E_FIRST_STAGE_INIT_COMPLETE,   /**< 1st stage init complete */
    I2CHP_SM_E_SECOND_STAGE_INIT_COMPLETE,  /**< 2nd stage init complete */
    I2CHP_SM_E_PERST_DEASSERTED,            /**< drive PERST# deasserted */
    I2CHP_SM_E_EXIT
}I2CHP_SM_EVENT;

#endif /* #ifndef _I2CHPBACKPLANETYPES_H */
