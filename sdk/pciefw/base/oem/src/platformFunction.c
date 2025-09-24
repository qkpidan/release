/***************************************************************************
 *                                                                         *
 *  (c) 2020 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  platformFunction.c
 *          Title:  Implementation for OEM Platform specific functions
 *
 *     Programmer:  Venkatesh Paulsamy
 *  Creation Date:  May 05, 2020
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   ------------------------------------------------------
 *  08/06/24  SYI   DCSG01771968: CSET DCSG01757168: Add platformGetExtEpP2PConfig
 *  05/05/20  VP    DCSG00166911: Initial version seeded from RDK platform
 *
 *
 *  Description
 *  ------------
 *  This file contains platform-specific behavior override implementation
 *  for OEM customization API which will be called from the OEM Platform
 *  Callback layer. OEM can add code to further customize behaviour for
 *  different platforms.
 *
 *-----------------------------------------------------------------------------
 */

/** How the functions on this file are used by OEM platform customization:
 *
 * 1. API for getting data from the manufacturing config page is wrapped by an
 *    OEM API e.g. oemGetSasAddressPage. This is defined in oemPlatformCallback.c
 * 2. Get the initialization data from manufacturing config page.
 * 3. OEM can choose to change the data to meet OEM unique behavior and/or values.
 * 4. If OEM has multiple platforms, then OEM can choose to further customize
 *    the behavior/data by modifying the data from this file.
 */

#include "haliApi.h"
#include "pmgTypes.h"
#include "oemTraceDebug.h"
#include "platformFunction.h"

/**
 * @Name:   platformGetExtEpP2PConfig()
 *
 * @Description:  Obtains the platform external Ep P2P configuration for
 *                PCIe Manager
 *
 * @param PtrCustomAddrEnabled - A pointer to output custom PF starting address feature is enabled
 * @param PtrGblExtDsACSCtrl - A pointer to output global external DS ACS Control setting
 * @param PtrParam0 - A pointer to oputput Param0 setting
 *
 * @retval HALI_CFG_STATUS - Page is read successfully
 * @retval HALI_CFG_PAGE_NOT_FOUND - Page is not found or page size is invalid
 *
 ******************************************************************************/
HALI_CFG_STATUS
platformGetExtEpP2PConfig(
    PU8 PtrCustomAddrEnabled,
    PU8 PtrGblExtDsACSCtrl,
    PU8 PtrParam0
    )
{
    // this page only use for RDK platform
    return HALI_CFG_PAGE_NOT_FOUND;
}

/**
 * @Name:   platformGetPcieMgrGlobalOptCfgPage()
 *
 * @Description:  Obtains the platform overriden configuration for
 *                PCIe Manager switch and global options
 *
 * @param PtrGblOpt - A pointer to the PCIe manager global options
 *                    config page structure. This structure will be
 *                    populated with values read from persistent configuration.
 *                    Override any values directly in the structure.
 * @param BuffSize -  Size of the config page structure, which is variable
 *                    depending on the number of port entries included in
 *                    the persistent configuration.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS
platformGetPcieMgrGlobalOptCfgPage(
    PTR_PMG_CFG_PAGE_GLOBAL_OPT PtrGblOpt,
    U32 BuffSize
    )
{
    /* Here OEMs can override attributes for various port types (Downstream, Fabric, Host)
     * and/or link attributes (width, speed) by updating the Station Configuration
     */

    return HALI_CFG_SUCCESS;
}
