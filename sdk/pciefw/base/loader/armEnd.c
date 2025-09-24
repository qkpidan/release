/***************************************************************************
 *                                                                         *
 *  (c) 2020 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  armEnd.c
 *          Title:  End of the image
 *     Programmer:
 *  Creation Date:  Aug 20, 2020
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  08/20/20  SR    DCSG00315994: Initial version
 *
 *
 * Description
 * -----------------------------------------------------------------------
 *  This file contains data structures statically linked to the end of the
 *  image
 *
 *-------------------------------------------------------------------------
 */
#include "armMmu.h"

UL64 gAtlas2MmuTables[ATLAS2_MMU_TTB_SIZE] __attribute__((section("mmu_table"), zero_init));
