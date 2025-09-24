/***************************************************************************
 *                                                                         *
 *  (c) 2022 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliMgmtArmDoorbell.h
 *          Title:  Management to ARM Doorbell
 *     Programmer:  Alfred Premnath Durairaj
 *  Creation Date:  01 Sep 2022
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------
 *  09/01/22  AD    DCSG01310735: Initial version
 *
 * Description
 * ------------
 *  This file contains Management to ARM doorbell APIs.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_MGMT_ARM_DOORBELL_H
#define _HALI_MGMT_ARM_DOORBELL_H

/*
 * Management to ARM doorbells. The GEP hardware supports 4 doorbells and
 * 4 scratchpad registers. Though hardware supports 4 doorbells, one doorbell
 * framework requires 2 scratchpad registers (one will be owned by FW and
 * another owned by APP). So, we will claim support of only 2 doorbell engines.
 */
typedef enum _HALI_MGMT_ARM_DB
{
    HALI_MGMT_ARM_DB_FW_TOOLS_SYNC   = 0x0,  /* Used for FW<->Tools Synchronization */
    HALI_MGMT_ARM_DB_RESERVED_1      = 0x1,  /* Reserved for future use */
    HALI_MGMT_ARM_DB_MAX
} HALI_MGMT_ARM_DB, *PTR_HALI_MGMT_ARM_DB;

/* Management to ARM doorbell/FW state */
typedef enum _HALI_MGMT_ARM_DB_STATE
{
    HALI_MGMT_ARM_DB_STATE_NOT_INIT    = 0x0,
    HALI_MGMT_ARM_DB_STATE_READY       = 0x1,
    HALI_MGMT_ARM_DB_STATE_ERROR       = 0x2,
    HALI_MGMT_ARM_DB_STATE_IDLE        = 0x3,
    HALI_MGMT_ARM_DB_STATE_RESERVED_0  = 0x4,
    HALI_MGMT_ARM_DB_STATE_RESERVED_1  = 0x5,
    HALI_MGMT_ARM_DB_STATE_RESERVED_2  = 0x6,
    HALI_MGMT_ARM_DB_STATE_RESERVED_3  = 0x7,
    HALI_MGMT_ARM_DB_STATE_MAX
} HALI_MGMT_ARM_DB_STATE, *PTR_HALI_MGMT_ARM_DB_STATE;


/**
 * @Name: haliMgmtArmDoorbellInit
 *
 * @Description: Initializes the given MGMT to ARM doorbell framework
 *
 * @param Doorbell Valid Management to ARM doorbell number (@HALI_MGMT_ARM_DB)
 */
void haliMgmtArmDoorbellInit(
        HALI_MGMT_ARM_DB Doorbell
        );

/**
 * @Name: haliMgmtArmDoorbellStateSet
 *
 * @Description: This function sets the FW state to the FW scratchpad register.
 *               Also it toggles the flag to notifiy the APP about the change
 *               in FW state.
 *
 * @param Doorbell Valid Management to ARM doorbell number (@HALI_MGMT_ARM_DB)
 * @param DbState  Doorbell state which needs to be set (@HALI_MGMT_ARM_DB_STATE)
 *
 * @note The given doorbell should have been initialized before setting the state
 */
void haliMgmtArmDoorbellStateSet(
        HALI_MGMT_ARM_DB Doorbell,
        HALI_MGMT_ARM_DB_STATE DbState
        );

#endif /* _HALI_MGMT_ARM_DOORBELL_H */
