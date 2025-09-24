/***************************************************************************
 *                                                                         *
 *  (c) 2018-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  vppBackplaneTypes.h
 *          Title:  Include file for backplane support
 *     Programmer:  Srinivas Desai
 *  Creation Date:  December 26, 2018
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  10/09/19  VP    PEXSW-1455: Increase slot number field so max can be set
 *  06/16/19  VP    PEXSW-610:  Structure updates for PwrDIS feature enablement
 *                  in common backplane module. Reduce boot-time delay to 2 sec
 *  05/21/19  VP    PEXSW-1170: Use mutex to synchronize cache LED state changes
 *  04/01/19  VP    PEXSW-1019: Remove VPP_INCREMENT_PCA_9555_PORT usage
 *  01/30/19  SRD   PEXSW-801: Initial version
 *
 * Description
 * ------------
 *  This file contains structure declarations and utilities for VPP backplane module
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _VPPBACKPLANETYPES_H
#define _VPPBACKPLANETYPES_H

#include "backplane.h"

/* 7 Bit I2C slave address */
#define VPP_BPLANE_I2C_SLAVE_ADDRESS         ( 0x20 )

/* configure I/O direction for Fault/Locate (IN) and Present (OUT)  */
#define VPP_DEFAULT_CONFIGURATION_VALUE      ( 0x78 )

/* Base configuration  register port number on PCA 9555 */
#define VPP_CONFIG_REG_BASE                  ( 0x06 )

/* Base input register port number on PCA 9555 */
#define VPP_INPUT_PORT_REG_BASE              ( 0x00 )

/* Base output register port number on PCA 9555 */
#define VPP_OUTPUT_PORT_REG_BASE             ( 0x02 )

/* Default LED value */
#define VPP_DEFAULT_LED_INFO                 ( 0x00 )

/* Default wait time for VPP backplane to be up on cold boot */
#define VPP_DEFAULT_COLD_BOOT_WAIT_TIME_MS   ( 2000 )

/* Default LED value */
#define VPP_DEFAULT_LED_INFO                 ( 0x00 )

/* Masked value for fault on */
#define VPP_FAULT_ON_VALUE                   ( 0x01 )

/* Masked value for fault OFF */
#define VPP_FAULT_OFF_VALUE                  ( 0xFE )

/* Masked value for Locate ON */
#define VPP_LOCATE_ON_VALUE                  ( 0x02 )

/* Masked value for Locate OFF */
#define VPP_LOCATE_OFF_VALUE                 ( 0xFD )

/* Masked value for Rebuild ON */
#define VPP_REBUILD_ON_VALUE                 ( 0x03 )

/* Masked value for Rebuild OFF */
#define VPP_REBUILD_OFF_VALUE                ( 0xFC )

/* Masked value for Locate OFF */
#define VPP_LED_OFF_VALUE                    ( 0xFC )

/* Verification of Rebuild LED state */
#define VPP_IS_REBUILD_ON(LedInfo)           ( ((LedInfo) & 0x03) == 0x03 )

/* Power Control capability for VPP backplane slots */
#define VPP_IS_POWER_CONTROL_CAPABLE         FALSE

typedef struct _VPP_MANAGED_HFC
{
    U8                 InputPortRegNum;
    U8                 OutputPortRegNum;
    U8                 ConfigurationRegNum;
    U8                 LedInfo;
    HALI_OS_HANDLE     LedMutex;
    BPLANE_DRIVES_TYPE DriveTypeInstalled;
    U16                DerivedSlotLocation;
}VPP_MANAGED_HFC, *PTR_VPP_MANAGED_HFC;

#endif /* #ifndef _VPPBACKPLANETYPES_H */
