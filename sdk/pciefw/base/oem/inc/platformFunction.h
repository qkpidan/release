/***************************************************************************
 *                                                                         *
 *  (c) 2019-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  platformFunction.h
 *          Title:  Header File for platform specific override behavior
 *     Programmer:  Venkatesh Paulsamy
 *  Creation Date:  June 17, 2019
 *
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  08/06/24  SYI   DCSG01771968: CSET DCSG01757168: Prototype to read Enumeration
 *                                mode and external DS ACS Control setting
 *  10/24/19  VP    PEXSW-1478: Prototype to derive slot offset from GPIO
 *  06/17/19  VP    PEXSW-610:  Initial version
 *
 * Description
 * ------------
 *  This include file contains prototypes for platform specific customization
 *
 *-------------------------------------------------------------------------
 */
#ifndef _PLATFORM_FUNCTION_H
#define _PLATFORM_FUNCTION_H

#include "haliApi.h"

/******************************************************************************/
/*                        Function Prototypes                                 */
/******************************************************************************/

HALI_CFG_STATUS
platformGetExtEpP2PConfig(
    PU8 PtrCustomAddrEnabled,
    PU8 PtrGblExtDsACSCtrl,
    PU8 PtrParam0
    );

U16
platformGetStartingSlotOffsetByGpio(
    void
    );

HALI_CFG_STATUS
platformGetPcieMgrGlobalOptCfgPage(
    PTR_PMG_CFG_PAGE_GLOBAL_OPT PtrGblOpt,
    U32 BuffSize
    );


#endif // _PLATFORM_FUNCTION_H
