/***************************************************************************
 *                                                                         *
 *  (c) 2022 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name: ldrCheckpoints.h
 *          Title: Checkpoints definition for FW Loaders
 *     Programmer: Jaideep Aswal
 *  Creation Date: November 24, 2022
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ----  -------------------------------------------------------
 *  11/24/22  JA    DCSG01335158: Initial version
 *
 *
 * Description
 * ------------
 * This file defines the different checkpoints used by FW Loader
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _LDR_CHECK_POINTS_H
#define _LDR_CHECK_POINTS_H


/* This ENUM defines all possible values for FW Loader usage.
 * Values from 768 (0x300) to 1023 (0x3FF) are reserved for FW Loader.
 */
typedef enum _LDR_CHECKPOINT
{
    LDR_CHECK_POINT_START               = 0x300,    /* Start of FW Loader (hardcoded in ldrStart.s, do not change without referring to that code) */
    LDR_CHECK_POINT_MAIN_ENTER          = 0x301,    /* Starting execution of fwLdrMain() */
    LDR_CHECK_POINT_EXIT_SUCCESS        = 0x302,    /* Exiting FW Loader successfully, transfer execution control to SMM image */
    LDR_CHECK_POINT_MAX                 = 0x3FF     /* Max value of checkpoints reserved for FW Loader */
} LDR_CHECKPOINT;


#endif  //#ifndef _LDR_CHECK_POINTS_H

