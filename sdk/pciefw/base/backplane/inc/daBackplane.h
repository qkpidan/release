/***************************************************************************
 *                                                                         *
 *  (c) 2023 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  daBackplane.h
 *          Title:  Include file for Direct Attach backplane support
 *     Programmer:  Shivaraj Shetty
 *  Creation Date:  February 23, 2023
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
 *  This file contains prototypes for core Direct Attach backplane functions
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _DABACKPLANE_H
#define _DABACKPLANE_H

#include "backplane.h"

BPLANE_STATUS
daBPInitializeSlot(
    PTR_BPLANE_CONNECTOR ptrConnector,
    U64 InitTimeStamp
    );

void
daBPRegisterForMonitoring(
    PTR_BPLANE_CONNECTOR PtrConnector
    );

#endif /* #ifndef _DABACKPLANE_H */
