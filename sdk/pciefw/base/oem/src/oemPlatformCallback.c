/***************************************************************************
 *                                                                         *
 *  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  oemPlatformCallback.c
 *          Title:  Implementation for OEM PLATFORM CUSTOMIZATION API's
 *     Programmer:  Shankar More
 *  Creation Date:  September 01, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  ------------------------------------------------------
 *  08/02/24  SH   DCSG01770431: Replaced non breaking space character to regular space character
 *                               page specific config needed for per station timeout support
 *  09/03/24  VPK  DCSG01744004: Added definition for oemGetMpiMgmtAccessCtrlPage
 *  08/06/24  SYI  DCSG01771968: CSET DCSG01757168: Add new function
 *                               oemGetSupExtEpP2PConfig
 *  07/23/24  SH   DCSG01765552: Added oemGetStationConfigPage that access
 *                               page specific config needed for per station timeout support
 *  04/05/24  KB   DCSG01652496: Move PEX registers access to
 *                               oemExceptionHandler specific to main firmware
 *                               as PEX registers are not mapped in MMU of FMC
 *                               loader and FW loader
 *  03/07/24  LT   DCSG01618364: Add new function oemGetBplaneStatus
 *  02/26/24  HN   DCSG01664852: Change the case for ArmMmu.h
 *  02/12/24  KB   DCSG01599723: Add OEM function to read SMAPI PCIe Capability
 *                               Access Configuration Page (E023)
 *  08/18/23  PT   DCSG01379926: Check for secure RAM size before setting the
 *                 first usable memory address.
 *  04/24/23  SYI  DCSG01465652: Remove Atlas1 fabric read pages routines
 *  02/23/23  SS   DCSG01412914: Add OEM function for SBR handling
 *  02/15/23  GH   DCSG01373140: Remove code for Ethernet support
 *  02/02/23  LT   DCSG01314161: Add new function oemGetPcieMgrVdspMappingPage
 *  11/11/22  LT   DCSG01320558: Force PtrFirstUnusedMemory to be unsecure region
 *                               when using it for heap memory
 *  11/03/22  PRV  DCSG01352552: Update page ID for MCTP page read functions
 *  11/02/22  SYI  DCSG01352580: Add OEM function to get SmApiAccess page
 *  05/05/22  PN   DCSG01195225: Moved ARM WD reset override to fwInit.c.
 *  03/24/22  MS   DCSG01131506: CSET DCSG01113394: Added oemGetDmaMiscCfgPage
 *                               to get DMA Misc settings configuration page
 *  02/28/22  PN   DCSG01126545: Issue trace message to indicate ARM CPU
 *                 watchdog reset feature is deprecated/unsupported.
 *  02/11/22  SYI  DCSG01139519: CSET DCSG01005514 Renamed page 0xEE30 from
 *                               DomainList to FabricOpt
 *  02/01/22  VP   DCSG01123223: Updated OEM PCIe link state function to support SSW mode
 *  01/17/22  SAN  DCSG00987099: Add OEM function for PCIe link state change event
 *  11/11/21  SR   DCSG01051830: Add BP module specific slot number override function
 *  10/26/21  PS   DCSG01064478: Remove updating product revision level
 *                 in oemGetManufacturingInfoPage()
 *  07/28/21  LT   DCSG00996887: CSET DCSG00302398: Use more descriptive name
 *                 for memory pool
 *  06/10/21  SAN  DCSG00933020: Add OEM function for RLUT full notification
 *  04/19/21  SAN  DCSG00951127: CSET DCSG00305997: Add functions to return
 *                               FW & SES versions
 *  04/16/21  DC   DCSG00815508: Add config pages to support fabric
 *  02/25/21  PS   DCSG00673834: Update oemGetNonVolatileCfgPage() for Atlas2
 *  04/25/20  JA   DCSG00118336: Changed MFG region read to ANY REGION
 *  12/10/19  VP   PEXSW-1546: Clear lower 3 bits in default Switch SASaddr
 *  11/18/19  PS   PEXSW-1370: Added oemGetNonVolatileCfgPage() to get
 *                 non-volatile config page.
 *  07/31/19  MS   PEXSW-323: Added PLDM support config pages
 *  07/25/19  VP   PEXSW-1245: Encode rev as <Maj>.<Min>.<Unt> in Std Inq
 *  06/16/19  VP   PEXSW-610:  Call platform override function to customize
 *                 PCIe Switch and Global Configuration to suit platform(s)
 *  06/05/19  VP   PEXSW-1235: Make oemGetManufacturingInfoPage to return
 *                 prod rev in Big Endian byte order
 *  05/20/19  PRV  PEXSW-1132: Port SCGCQ02105479 changes: Add support
 *                 for user defined dhcp packet pool
 *  04/03/19  PU   PEXSW-1037: Coverity Fix for 22371 - Modified formal
 *                 parameter to a pointer due to large size of structure.
 *  03/27/19  KF   PEXSW-1045: Coverity CID 22311- BUFFER_SIZE, need NULL
 *  03/09/18  KAM  SCGCQ01624794: Fix ethernet config page reading/init
 *  02/16/18  JM   SCGCQ01576886: Add support for ECC exception handling.
 *  01/30/18  KAM  SCGCQ01576122: Add support for a byte pool for MCPU messaging.
 *  11/22/17  VHM  SCGCQ01513633: Support MCTP discovery over PCIe VDM.
 *                 Added MCTP PCIe discovery page read API definition.
 *  07/03/17  VHM  SCGCQ01233847: Add MCTP cfg read APIs definition.
 *  06/02/17  SAN  SCGCQ01356742: Register PCIe VDM echo sample handler
 *  05/10/17  DJG  SCGCQ01332193: Restored NetX and Telnet server support.
 *  01/24/17  JM   SCGCQ01214234: Updated oemGetIstwiChannelConfigPage() to
 *                 return whole Istwi config page.
 *  12/09/16  BP   SCGCQ01213755: Replaced SAS_ADDRESS struct with U64.
 *  11/07/16  BP   SCGCQ01092266: Added hardcoded default SAS address.
 *  11/02/16  JM   SCGCQ01213429: Fix defect in oemGetIstwiChannelConfigPage()
 *                 by supplying correct size for buffer when reading visible
 *                 header only of config page.
 *  10/12/16  JM   SCGCQ01176750: Added oemGetGpioPinCfgPage().
 *  08/30/16  KAM  SCGCQ01171343: Removed oemGetEnablePhyAndRoutingAttributePage()
 *  08/29/16  BP   SCGCQ01170352: Updated Doxygen for Atlas.
 *  06/29/16  BP   SCGCQ01043991: Removed oemGetExternalMemoryControllerPage()
 *  06/07/16  KAM  SCGCQ01110325: Remove connector info page.
 *  06/07/16  KAM  SCGCQ01040605: Remove port layer code
 *  06/03/16  BP   SCGCQ01040147: Updated page ID defined names.
 *  05/18/16  SS   SCGCQ01040991: Removed reference to component Rev/ID.
 *  05/11/16  BP   SCGCQ01040143: Cleaned up config page retrieval.
 *  04/28/16  BP   SCGCQ01040999: Added oemGetCliCfgPage().
 *  04/19/16  BP   SCGCQ01051249: Cleaned up Doxygen tags.
 *  03/28/16  JM   SCGCQ01040107: Modify SGPIO config page to contain an
 *                 SGPIO block number and utilize single config page ID.
 *  02/20/16  SAN  SCGCQ00868570: Add retrieval of PCIe Manager config pages
 *  02/04/16  KAM  SCGCQ01024657: In oemGetManufacturingInfoPage() ensure
 *                 ptrFwHeader is not NULL (as it will be when a RAM image
 *                 is active) before trying to fetch a firmware version.
 *  08/17/15  BP   SCGCQ00903158: Added oemGetGpioCfgPage()
 *  08/12/15  JM   SCGCQ008999994: Support LED pattern generation and SGPIO
 *  02/24/15  KAM  Initial version for Tiger based on Cub
 *
 *
 * Description
 * ------------
 *  This file contains implementation for API which will be called from the HAL
 *  layer and in which OEM can add code to customize their Platform behaviour.
 *
 *-----------------------------------------------------------------------------
 */

/** Steps for DEVICE/MODULE INITIALIZATION:
 *
 * 1. Get the initialization data from manufacturing config page.
 * 2. API for getting data from the manufacturing config page is wrapped by an
 *    OEM API e.g. oemGetSasAddressPage. OEM can choose to change the data in
 *    this API.
 * 3. The above data is passed to the hali API for initialization.
 */

/**  DETAILS of MANUFACTURING CONFIG PAGE MANAGEMENT:
 *
 *  1. Page data is loaded from flash.
 *  2. Page data can be changed by modifying and flash a new
 *     Manufacturing Image.
 *  3. Users can also directly choose to change data in this OEM
 *     code by switching for specific page whose data needs to be
 *     changed.
 */

#include "stdio.h"
#include "tx_api.h"
#include "haliApi.h"
#include "arbitraryRegSettings.h"
#include "oemPlatform.h"
#include "oemTraceDebug.h"
#include "oemPcieVdmEcho.h"
#include "platformFunction.h"
#include "platformVer.h"
#include "nxd_dhcp_client.h"
#include "backplaneApi.h"
#include "armMmu.h"

#if ( ENABLE_SES )
    #include "sesGeneric.h"
#endif


extern HALI_INIT_BOOT_INFO gFwBootInfo;

/* Config pages for SAS address and Enclosure Logical ID should always exist but just
 * in case we define a hardcoded default address to use if reading the pages fails.
 */
#define OEM_DEFAULT_SAS_ADDR_HIGH   (0x500605B0)
#define OEM_DEFAULT_SAS_ADDR_LOW    (0x000272B8)

/*****************************************************************************/
/*                       Memory pools Configuration                          */
/*****************************************************************************/

/**
 * Maximum number of pools to be supported. This is independent of HAL
 * and can be varied.
 * NOTE: OEM need to modify this according to the requirement of Byte Pools.
 */
#define OEM_MAX_NUM_OF_MEM_POOL 3

/**
 * Internal memory priority. This is kept at highest priority.
 * Other values for Internal memory (Heap start and Heap End) are dynamic.
 */
#define OEM_IMEM_ALLOCATION_PRIORITY     (1)

/** MCPU Messaging memory pool priority   */
#define OEM_MCPU_MSG_ALLOCATION_PRIORITY     (2)

/** PBSRAM memory pool parameters */
#define OEM_PBSRAM_BYTE_POOL_START  ((U32)&Image$$PBSRAM_FREE_SPACE_BASE$$Base)
#define OEM_PBSRAM_BYTE_POOL_END    ((U32)&Image$$PBSRAM_FREE_SPACE_END$$Base)
#define OEM_PBSRAM_ALLOCATION_PRIORITY   (2)

/** NVSRAM memory pool parameters */
#define OEM_NVSRAM_BYTE_POOL_START  ((U32)&Image$$NVSRAM_FREE_SPACE_BASE$$Base)
#define OEM_NVSRAM_BYTE_POOL_END    ((U32)&Image$$NVSRAM_FREE_SPACE_END$$Base)
#define OEM_NVSRAM_ALLOCATION_PRIORITY   (3)

#define PCIE_AXI2AI_BADDR           (0x60401000)

static  HALI_LOG_ENTRY_STRING          sLogString;
static  char sLogMsg[ HALI_LOG_ENTRY_STRING_ARG_LEN ];

/**
 * This Structure contains data used by ThreadX for maintaining Byte Pools.
 * This must be static or global.
 */
HALI_OS_OBJECT_BYTE_POOL         gTxBytePool[OEM_MAX_NUM_OF_MEM_POOL];


/**
 * This structure contains data specific to a byte pool used by HAL.
 * This must be static or global.
 */
HALI_BYTE_POOL_INFO  gMemoryPoolInfo[OEM_MAX_NUM_OF_MEM_POOL];


/**
 * Memory Pool Table: The values in this pool will be swapped by halMemory
 * module based on the malloc priority. This table must be static or global.
 */
HALI_BYTE_POOL_TABLE gBytePoolTable =
    { OEM_MAX_NUM_OF_MEM_POOL, (PTR_HALI_BYTE_POOL_INFO)&gMemoryPoolInfo};

/**
 * This linker symbol is used to mark the end of Heap during internal
 * memory byte pool creation for malloc/calloc/haliMalloc/haliCalloc
 */

extern U32 Image$$HEAP_END$$Base;
/* PBSRAM free space start */
extern U32 Image$$PBSRAM_FREE_SPACE_BASE$$Base;
/* NVSRAM free space start */
extern U32 Image$$NVSRAM_FREE_SPACE_BASE$$Base;

/* PBSRAM free space end */
extern U32 Image$$PBSRAM_FREE_SPACE_END$$Base;
/* NVSRAM free space end */
extern U32 Image$$NVSRAM_FREE_SPACE_END$$Base;


/**
 *
 * @Name:   oemGetResetType(void)
 *
 * @Description: This function will be called before the OS launch to get the
 *               OEM reset type. OEM reset value is then passed on to the initi-
 *               alization process as part of HALI_INIT_BOOT_INFO structure.
 *               Specific initialization actions can be performed/skipped based
 *               on this value.
 *
 * @return U32: oem Boot Cause
 *
 ******************************************************************************/
U32 oemGetResetType(void)
{
    /* TODO: OEM can return platform specific reset types that may be different
     * from the HW indicated reset types. The reset types that are determined
     * from the Watchdog Reset Status register are POWER_ON, SOFT and WATCHDOG.
     * OEM reset types could be RESET_CAUSE_FWDL, RESET_CAUSE_SW_EXCEPTION,
     * etc.
     */
    return 0;
}


/**
 * @Name:   oemGetPlatformActiveFwVersion()
 *
 * @Description:  Provide the currently active FW version, specified by the platform
 *
 * @param PtrFwVer - Pointer to a FW_VERSION structure to contain FW version
 *
 *****************************************************************************/
void oemGetPlatformActiveFwVersion( FW_VERSION *PtrFwVer )
{
    if (PtrFwVer != NULL)
    {
        PtrFwVer->Struct.Major = PLAT_FW_VERSION_MAJOR;
        PtrFwVer->Struct.Minor = PLAT_FW_VERSIOM_MINOR;
        PtrFwVer->Struct.Unit  = PLAT_FW_VERSION_UNIT;
        PtrFwVer->Struct.Dev   = PLAT_FW_VERSION_DEV;
    }
}


/**
 * @Name:   oemGetPlatformSesVersion()
 *
 * @Description:  Provide the SES library version, specified by the platform
 *
 * @param PtrFwVer - Pointer to a FW_VERSION structure to contain SES libary
 *                   version. Version will be 0 if SES is not supported.
 *
 *****************************************************************************/
void oemGetPlatformSesVersion( FW_VERSION *PtrSesVer )
{
    if (PtrSesVer != NULL)
    {
#if ENABLE_SES
        PtrSesVer->Word = sesGetLibRevision()->Word;
#else
        PtrSesVer->Word = 0;
#endif
    }
}


/**
 * @Name:   oemInitPreLaunchRtos()
 *
 * @Description:  This is the first OEM function which will be called at the
 *                time of boot up, for OEM to perform platform specific
 *                initialization. Immediately after this call, OS is launched by
 *                the main function.
 *
 * @param  PtrBootInitInfo - Structure containing information related to
 *                           boot-up.
 *
 *****************************************************************************/
void oemInitPreLaunchRtos(PTR_HALI_INIT_BOOT_INFO PtrBootInitInfo)
{
    /*
     * NOTE: OEM can do platform specific initialization here which is not
     * done as part of SDK initialization.
     */

}


/**
 * @Name: oemGetCfgPageSize()
 *
 * @Description: Returns the size of the specified configuration page, as
 *               determined by reading the page's header.
 *
 * @param PageId - The ID of the configuration page. (For example,
 *                 HALI_MFG_CONFIG_PMG_GLOBAL_OPT_ID.)
 *
 * @return Size of page, not including header, in bytes. If the header cannot
 *         be retrieved, sizeof(U32) is returned to prevent the inadvertant
 *         allocation of zero bytes, which may cause problems.
 *
 *****************************************************************************/
U32 oemGetCfgPageSize( U32 PageId )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_PAGE_VISIBLE_HEADER visibleHeader;
    HALI_CFG_STATUS status;
    U32 size = sizeof(U32);

    /* Retrieve just the page's header */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  PageId,
                                  offsetRdFlag,
                                  (PU8)&visibleHeader,
                                  sizeof(HALI_CFG_PAGE_VISIBLE_HEADER),
                                  NULL );
    /* An overflow condition is expected because we only accepted the header,
     * not the rest of the page. */
    if( ((status == HALI_CFG_SUCCESS) || (status == HALI_CFG_OVERFLOW))
        &&  (visibleHeader.PageLength > sizeof(HALI_CFG_PAGE_VISIBLE_HEADER)) )
    {
        size = visibleHeader.PageLength - sizeof(HALI_CFG_PAGE_VISIBLE_HEADER);
    }

    /* If an error is encountered, the benign value sizeof(U32) is returned. The
     * exact error will be determined when the associated oemGetXXXPage() is
     * subsequently called. */
    return size;
}


/**
 * @Name:   oemGetEnclosureLogicalIdConfigPage()
 *
 * @Description:  API returns a pointer to the page global data containing
 *                Enclosure logical ID.
 *                OEM can choose to change the global data returned by this API.
 *                Unless it is NULL, the pointer parameter will always be
 *                populated with a valid value. If the config page could not be
 *                retrieved, a default value is used and HALI_CFG_DEFAULT_VAL
 *                status is returned.
 *
 * @param PtrEnclLogicalIdConfig - Pointer to enclosure logical ID configuration data
 *                                 to be populated from the config page or, if no
 *                                 config page is available, with a default value.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetEnclosureLogicalIdConfigPage(
        PTR_HALI_MFG_CONFIG_ELI PtrEnclLogicalIdConfig,
        U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /*
     * Get the Enclosure Logical ID.
     * OEM can override this function call with its own implementation
     * to get the configuration data from the OEM specified location
     * and return the pointer to structure.
     */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_ELI_ID,
                                  offsetRdFlag,
                                  (PU8)PtrEnclLogicalIdConfig,
                                  BuffSize,
                                  NULL );

    if( HALI_OS_API_FAILURE(status)  &&  status != HALI_CFG_BAD_PTR )
    {
        /* Unable to retrieve config page; use the SAS address
         * as the default value */
        PtrEnclLogicalIdConfig->EnclosureLogicalId.Field.High = OEM_DEFAULT_SAS_ADDR_HIGH;
        PtrEnclLogicalIdConfig->EnclosureLogicalId.Field.Low  = OEM_DEFAULT_SAS_ADDR_LOW;
        status = HALI_CFG_DEFAULT_VAL;
    }

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrEnclLogicalIdConfig.
     */
    return status;
}


/**
 * @Name:   oemGetSasAddressPage()
 *
 * @Description:  API returns a pointer to the page global data containing the
 *                SAS address.
 *                OEM can choose to change the global data returned by this API.
 *                Unless it is NULL, the pointer parameter will always be
 *                populated with a valid value. If the config page could not be
 *                retrieved, a default value is used and HALI_CFG_DEFAULT_VAL
 *                status is returned.
 *
 * @param PtrExpSasAdd - Pointer to SAS Address to be poplated from the config
 *                       page or, if no config page is available, with a
 *                       default value.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetSasAddressPage( PU64 PtrExpSasAdd, U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /*
     * Get the SAS address.
     * OEM can override this function call with its own implementation to get
     * the SAS address from the OEM specified location and return the pointer
     * to structure.
     */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_SAS_ADDRESS_ID,
                                  offsetRdFlag,
                                  (PU8)PtrExpSasAdd,
                                  BuffSize,
                                  NULL );

    if( HALI_OS_API_FAILURE(status)  &&  status != HALI_CFG_BAD_PTR )
    {
        /* Unable to retrieve SAS address; use the default value */
        PtrExpSasAdd->Field.High = OEM_DEFAULT_SAS_ADDR_HIGH;
        PtrExpSasAdd->Field.Low  = OEM_DEFAULT_SAS_ADDR_LOW;
        status = HALI_CFG_DEFAULT_VAL;
    }

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrExpSasAdd.
     */
    return status;
}


/**
 * @Name:   oemGetManufacturingInfoPage()
 *
 * @Description:  API returns a pointer to the page global data containing the
 *                manufacturing info data.
 *                OEM can choose to change the global data returned by this API.
 *
 * @param PtrMfgInfo - Pointer to manufacturing info data to be populated from
 *                     the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 * @note This function has multiple returns.
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetManufacturingInfoPage(
        PTR_HALI_MFG_CONFIG_MFG_INFO PtrMfgInfo,
        U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /*
     * Get the Manufacturing Information.
     * OEM can override this function call with its own implementation to get
     * the manufacturing information from the OEM specified location and return
     * the pointer to structure.
     */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_MFG_INFO_ID,
                                  offsetRdFlag,
                                  (PU8)PtrMfgInfo,
                                  BuffSize,
                                  NULL );
    haliAssert(HALI_OS_API_SUCCESS(status), FAULT_CODE_BUG);
    if ( status != HALI_CFG_SUCCESS )
    {
        return status;
    }

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrMfgInfo.
     */

    /* Note: Customers can modify this with their own versioning information if
     * they so choose. Modifying ProductRevLevel such that FW Minor and FW Unit
     * are returned when SCSI Inquiry Cmd is sent allows for easier
     * identification of SDK FW versioning when customers report issues and send
     * their logs and traces to LSI for investigation. */

    return status;
}


/**
 * @Name:   oemGetIstwiChannelConfigPage()
 *
 * @Description:  API returns the ISTWI channel configuration
 *                page data. OEM can choose to change the global
 *                data returned by this API.
 *
 * @param PtrIstwiConfig  - Pointer to buffer to copy Istwi
 *                                config page.
 * @param BuffSize - Size of the buffer in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 *****************************************************************************/
HALI_CFG_STATUS oemGetIstwiChannelConfigPage( PTR_HALI_MFG_CONFIG_ISTWI PtrIstwiConfig,
                                              U32 BuffSize )
{
    HALI_CFG_STATUS status;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};

    /*
     * Get the ISTWI multi-channel configuration data.
     * OEM can override this function call with its own implementation to get
     * the configuration data from the OEM specified location and return the
     * pointer to structure.
     */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_ISTWI_ID,
                                  offsetRdFlag,
                                  (PU8)PtrIstwiConfig,
                                  BuffSize,
                                  NULL );


    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrIstwiConfig.
     */

    return status;
}


/**
 * @Name:   oemMemoryConfigure()
 *
 * @Description: OEM callback function to create byte pools to
 *             perform dynamic memory allocations.
 *
 * @param PtrFirstUnusedMemory - Address of first unused memory.
 *
 * @return Pointer to a structure indicating the number of
 *         byte pools created and the information about
 *         individual pool.
 *
 *****************************************************************************/
PTR_HALI_BYTE_POOL_TABLE oemMemoryConfigure(void * PtrFirstUnusedMemory)
{
    HALI_OS_STATUS  retOsalStatus;
    U8  poolTblIdx;
    U32 poolSize;

    /**
    * NOTE: Memory pool name pointers must point to persistent storage and
    * not a temporary allocated buffer (eg stack). The pool properties store
    * only a pointer to the name string and not a copy of it.
    **/

    gBytePoolTable.NumBytePools = 0;

    /* Internal memory byte pool creation. */
    poolTblIdx = 0;
    poolSize = (U32)&Image$$HEAP_END$$Base;

    /*
     * Force the PtrFirstUnusedMemory to start from unsecure region by default.
     * By default heap starts from a little below 0x100000 at current linker, so we don't
     * need to change the heap layout at the linker, instead just adjusting the start address
     * a little bit here should be ok.
     */
    if( (ATLAS2_SECURE_RAM_SIZE > 0) &&
        ((U32)PtrFirstUnusedMemory < ATLAS2_SECURE_RAM_SIZE) )
    {
        PtrFirstUnusedMemory = (void *)ATLAS2_SECURE_RAM_SIZE;
    }
    /* save room for the MCPU messaging byte pool when determining pool size */
    poolSize = poolSize - (U32)PtrFirstUnusedMemory - HALI_MEMORY_MCPU_MSG_POOL_SIZE_BYTES;

    retOsalStatus = haliOsBytePoolCreate(&gTxBytePool[poolTblIdx],
                                         "Internal memory pool",
                                         PtrFirstUnusedMemory,
                                         poolSize
                                         );
    haliAssert(HALI_OS_API_SUCCESS(retOsalStatus), FAULT_CODE_BUG);

    /*
     * Initialize Pool ID, Priority used during malloc/calloc and
     * byte pool pointer in global Byte Pool Table and update number
     * of byte pools.
     */
    gBytePoolTable.PtrMemPoolInfo[poolTblIdx].MallocCallocPriority =
        OEM_IMEM_ALLOCATION_PRIORITY;

    gBytePoolTable.PtrMemPoolInfo[poolTblIdx].MemId = HALI_MEMORY_ID_IMEM;

    gBytePoolTable.PtrMemPoolInfo[poolTblIdx].MemBytePoolHdl =
        &gTxBytePool[poolTblIdx];

    gBytePoolTable.NumBytePools = gBytePoolTable.NumBytePools + 1;

    poolTblIdx++;

    /*
     * Create a byte pool for MCPU messaging
     */
    retOsalStatus = haliOsBytePoolCreate(&gTxBytePool[poolTblIdx],
                                         "MCPU memory pool",
                                         (void *)((U32)PtrFirstUnusedMemory + poolSize),
                                         HALI_MEMORY_MCPU_MSG_POOL_SIZE_BYTES
                                         );
    haliAssert(HALI_OS_API_SUCCESS(retOsalStatus), FAULT_CODE_BUG);

    /*
     * Initialize Pool ID, Priority used during malloc/calloc and
     * byte pool pointer in global Byte Pool Table and update number
     * of byte pools.
     */
    gBytePoolTable.PtrMemPoolInfo[poolTblIdx].MallocCallocPriority =
        OEM_MCPU_MSG_ALLOCATION_PRIORITY;

    gBytePoolTable.PtrMemPoolInfo[poolTblIdx].MemId = HALI_MEMORY_ID_MCPU_MSG;

    gBytePoolTable.PtrMemPoolInfo[poolTblIdx].MemBytePoolHdl =
        &gTxBytePool[poolTblIdx];

    gBytePoolTable.NumBytePools = gBytePoolTable.NumBytePools + 1;


    /*************************************************************************/
    /*  NOTE: OEM can create multiple memory byte pools based on the available
     *  memory in the platform.
     *
     *  The following code (inside #if 0)demostrates the creation of byte pools
     *  had there been 64MB PBSRAM and 128KB NVSRAM                          */
    /*************************************************************************/
#if 0
    /* If HEAP is placed in PBSRAM, there won't be any free space left in PBSRAM
     * for another byte pool
     */
    poolSize = OEM_PBSRAM_BYTE_POOL_END - OEM_PBSRAM_BYTE_POOL_START;
    if( poolSize > 0 )
    {
        /* PBSRAM memory pool creation */
        poolTblIdx++;
        retOsalStatus = haliOsBytePoolCreate(&gTxBytePool[poolTblIdx],
                                             "PBSRAM memory pool",
                                             (void*)OEM_PBSRAM_BYTE_POOL_START,
                                             poolSize);
        haliAssert(HALI_OS_API_SUCCESS(retOsalStatus), FAULT_CODE_BUG);


        /*
         * Initialize Pool ID, Priority used during malloc/calloc and
         * byte pool pointer in global Byte Pool Table and update number
         * of byte pools.
         */
        gBytePoolTable.PtrMemPoolInfo[poolTblIdx].MallocCallocPriority =
            OEM_PBSRAM_ALLOCATION_PRIORITY;

        gBytePoolTable.PtrMemPoolInfo[poolTblIdx].MemId = HALI_MEMORY_ID_PBSRAM;

        gBytePoolTable.PtrMemPoolInfo[poolTblIdx].MemBytePoolHdl =
            &gTxBytePool[poolTblIdx];

        gBytePoolTable.NumBytePools = gBytePoolTable.NumBytePools + 1;
    }


    /* NVSRAM memory pool parameter creation */
    /* If HEAP is placed in NVSRAM, there won't be any free space left in NVSRAM
     * for another byte pool
     */
    poolSize = OEM_NVSRAM_BYTE_POOL_END - OEM_NVSRAM_BYTE_POOL_START;
    if( poolSize > 0 )
    {
        poolTblIdx++;
        retOsalStatus = haliOsBytePoolCreate(&gTxBytePool[poolTblIdx],
                                             "NVSRAM memory pool",
                                             (void*)OEM_NVSRAM_BYTE_POOL_START,
                                             poolSize);
        haliAssert(HALI_OS_API_SUCCESS(retOsalStatus), FAULT_CODE_BUG);

        /*
         * Initialize Pool ID, Priority used during malloc/calloc and
         * byte pool pointer in global Byte Pool Table and update number
         * of byte pools.
         */
        gBytePoolTable.PtrMemPoolInfo[poolTblIdx].MallocCallocPriority =
            OEM_NVSRAM_ALLOCATION_PRIORITY;

        gBytePoolTable.PtrMemPoolInfo[poolTblIdx].MemId = HALI_MEMORY_ID_NVSRAM;

        gBytePoolTable.PtrMemPoolInfo[poolTblIdx].MemBytePoolHdl =
            &gTxBytePool[poolTblIdx];

        gBytePoolTable.NumBytePools = gBytePoolTable.NumBytePools + 1;
    }

#endif

    /* To remove compiler warnings */
    retOsalStatus = retOsalStatus;

    return (PTR_HALI_BYTE_POOL_TABLE)&gBytePoolTable;
}


/**
 * @Name:        oemArbitraryRegSettings()
 *
 * @Description: For each setting in this Config Page, data is stored in the
 *               address, considering its width and the required operation
 *
 * @param PtrArbitraryRegs -      Pointer to the Arbitrary register settings
 *                                structure in Config Region. Read-only parameter
 * @param NumOfArbitraryRegSets - Number of Arbitrary Reg Settings in this Page
 *
 *****************************************************************************/
void oemArbitraryRegSettings( PTR_HALI_MFG_CONFIG_ARBITRARY_REGS PtrArbitraryRegs,
                              U32 NumOfArbitraryRegSets )
{
    U32 index;

    if( PtrArbitraryRegs && NumOfArbitraryRegSets )
    {
        for( index = 0; index < NumOfArbitraryRegSets; index++ )
        {
            if( PtrArbitraryRegs->Width == 8 )
            {
                mfgConfigOperate8Bit( (PU8)PtrArbitraryRegs->Address,
                                      (U8)PtrArbitraryRegs->Data,
                                      PtrArbitraryRegs->Operation );
            }
            else if( PtrArbitraryRegs->Width == 16 )
            {
                mfgConfigOperate16Bit( (PU16)PtrArbitraryRegs->Address,
                                       (U16)PtrArbitraryRegs->Data,
                                       PtrArbitraryRegs->Operation );
            }
            else if( PtrArbitraryRegs->Width == 32 )
            {
                mfgConfigOperate32Bit( PtrArbitraryRegs->Address,
                                       PtrArbitraryRegs->Data,
                                       PtrArbitraryRegs->Operation );
            }

            PtrArbitraryRegs++;
        }
    }
    else
    {
        /* Arbitrary Reg Settings Config Page not found in Flash. OEM can
         * Read Arbitrary Reg Settings from other sources.
         * OEM code here...
         */
    }
}


/**
 * @Name:   oemGetSgxSgpioCfgPage()
 *
 * @Description:  API fills a buffer with page data containing
 *                SGX SGPIO Configuration Data. OEM can choose to
 *                change the global data returned by this API.
 *
 * @param PtrSgxCfgPage - Pointer to a buffer to be allocated by the
 *                        calling funtion. This buffer will be populated
 *                        from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetSgxSgpioCfgPage( PTR_SGX_SGPIO_CONFIG_PAGE PtrSgxCfgPage,
                                       U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /*
     * Get SGX SGPIO Configuration data.
     * OEM can override this function call with its own implementation to get
     * the SGPIO configuration from the OEM specified location.
     */

    /* Read in SGX SGPIO page identifier config Page */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_SGX_SGPIO_ID,
                                  offsetRdFlag,
                                  (PU8)PtrSgxCfgPage,
                                  BuffSize,
                                  NULL );

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrSgxCfgPage.
     */
    return status;
}


/**
 * @Name:   oemGetSgxIstwiCfgPage()
 *
 * @Description:  API fills a buffer with page data containing
 *                SGX ISTWI Configuration Data. OEM can choose to
 *                change the global data returned by this API.
 *
 * @param PtrSgxCfgPage - Pointer to a buffer to be allocated by the
 *                        calling funtion. This buffer will be populated
 *                        from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetSgxIstwiCfgPage( PTR_SGX_ISTWI_CONFIG_PAGE PtrSgxCfgPage,
                                       U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /*
     * Get SGX ISTWI Configuration data.
     * OEM can override this function call with its own implementation to get
     * the ISTWI configuration from the OEM specified location.
     */

    /* Read in SGX ISTWI page identifier config Page */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_SGX_ISTWI_ID,
                                  offsetRdFlag,
                                  (PU8)PtrSgxCfgPage,
                                  BuffSize,
                                  NULL );

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrSgxCfgPage.
     */
    return status;
}


/**
 * @Name:         oemPostInit()
 *
 * @Description:  OEM callback for post-initialization work
 *
 *****************************************************************************/
void oemPostInit( void )
{
    /* Perform dependency check */
    haliDepCheckModuleDependency( haliDepGetHalDependencyContext(),
                                  HALI_DEP_OEM_POST_ID,
                                  HALI_DEP_OEM_POST_DEPENDENCY_LIST );
    /* OEM code here */

    /* OEM POST completed successfully */
    haliDepSetModuleInitialized( haliDepGetHalDependencyContext(),
                                 HALI_DEP_OEM_POST_ID );
}


/**
 * @Name: oemInitEnd()
 *
 * @Description:  OEM callback for tasks at end of initialization.
 *
 *****************************************************************************/
void oemInitEnd( void )
{
    /* Register PCIe Vendor-Defined Message (VDM) echo sample handler */
    if (oemPcieVdmEchoRegister() != HALI_PCIE_STATUS_SUCCESS)
    {
        /* ERROR - Unable to register PCIe VDM Echo callback */
    }
}


/**
 * @Name:   oemWatchdogHandler()
 *
 * @Description: This OEM callback function is called from the watchdog
 *               expiration handler.  This callback was set up by registration
 *               via haliHeartbeatRegisterCallback().
 *
 * @note   This function is only called if the watchdog thread is running.
 *
 *****************************************************************************/
void oemWatchdogHandler( void )
{
    fwFault(FAULT_HAL_WATCHDOG_EXPIRATION);
}


/**
 * @Name:   oemHeartbeatHandler()
 *
 * @Description: This OEM callback function is called from the heartbeat
 *               handler.  This callback was set up by registration via
 *               haliHeartbeatRegisterCallback().
 *
 * @param EnableHeartbeat - TRUE = Up pulse, FALSE = Down pulse
 *
 * @note  The EnableHeartbeat parameter will toggle between TRUE and FALSE from
 *        one call to the next.
 *
 *****************************************************************************/
void oemHeartbeatHandler(BOOL EnableHeartbeat)
{
    if( EnableHeartbeat == TRUE )
    {
        haliHeartbeatTurnLEDOn();
    }
    else
    {
        haliHeartbeatTurnLEDOff();
    }
}


/**
 * @Name:   oemExceptionHandler()
 *
 * @Description: This is OEM callback function called from the exception
 *               handler.
 *
 * @param Exception    - Exception Type.
 *                       Possible exception types are
 *
 *                       ARM_UNDEFINED_EXCEPTION = 0x01
 *                       ARM_SWI_INTERRUPT       = 0x02
 *                       ARM_PREFETCH_EXCEPTION  = 0x03
 *                       ARM_ABORT_EXCEPTION     = 0x04
 *                       ARM_RESERVED_EXCEPTION  = 0x05
 *
 *
 * @param PtrRegfile - Pointer to structure containing the CPU register dump
 *
 * @note    This routine will be called with an ARM_ABORT_EXCEPTION or
 *          an ARM_PREFETCH_EXCEPTION if internal memory is configured to
 *          abort on ECC errors and one occurs. See oemEccErrorCallback for
 *          additional details.
 *
 *****************************************************************************/
void oemExceptionHandler(ARM_EXCEPTION_T Exception, REGFILE *PtrRegfile)
{
    HALI_ECC_IMEM_SLICE_ID     bank;
    HALI_ECC_ERROR_INFO_TYPES error;
    U8                        eccErrors;
    volatile int              loop = Exception;
    HALI_ECC_BANK_ERR_DETAILS eccErrDetails;
    U32                       addr;

    /* Identify whether abort happened in PEX registers.
     * Skip accessing PEX register again if DataAbort was in PEX
     */
    if( (Exception == ARM_ABORT_EXCEPTION) &&
        (PtrRegfile->dfar >= PMG_BASE_REGS_PEX) &&
        (PtrRegfile->dfar < (PMG_BASE_REGS_PEX + PMG_PEX_REGS_SIZE)) )
    {
        PtrRegfile->pexdataabort = TRUE;
    }
    else
    {
        PtrRegfile->axi2ai_reg0 = *((U32 *)PCIE_AXI2AI_BADDR);
        PtrRegfile->axi2ai_reg1 = *((U32 *)(PCIE_AXI2AI_BADDR + 0x4));
        PtrRegfile->axi2ai_reg2 = *((U32 *)(PCIE_AXI2AI_BADDR + 0x8));
        PtrRegfile->axi2ai_reg3 = *((U32 *)(PCIE_AXI2AI_BADDR + 0xC));
    }

    /* Might need to log some ECC errors for following ARM exceptions */
    if( Exception == ARM_PREFETCH_EXCEPTION || Exception == ARM_ABORT_EXCEPTION )
    {
        /* Check for ECC errors on both OCM banks */
        for( bank = HALI_ECC_IMEM_SLICE_ID_0; bank <= HALI_ECC_IMEM_SLICE_ID_1; bank++ )
        {

            /* Get current ECC errors */
            haliEccGetErrDetails( bank,
                                      HALI_ECC_ERR_CURRENT,
                                      &eccErrDetails );
            eccErrors = (U8)eccErrDetails.u.EccErrType;
            /* Go thru all errors. Any error asserted will log message */
            for( error = HALI_ECC_ERR_UNCORRECTABLE; error < HALI_ECC_ERR_UNSUPPORTED_CMD; )
            {
                /* Is this error asserted */
                if(eccErrors & error )
                {
                    /* Go get capture information about error */
                    haliEccGetErrDetails( bank,
                                          error,
                                          &eccErrDetails );
                    addr = eccErrDetails.u.EccErrCmdCapture.EccErrCap0Bits.EccErrAddr;
                    /* set up log message. Address is always in the first 22 bits of Capture 0 */
                    sprintf(sLogMsg, "ECC Error:%03d, Bank:%1d, Addr:0x%08X",
                            error,
                            bank,
                            addr );
                    /* Log error */
                    if( haliLogCreateStringLogEntry(
                            &sLogString,
                            HALI_LOG_LOCALE_OCM,
                            HALI_LOG_CLASS_FATAL,
                            sLogMsg ) == TRUE )
                    {
                        haliLogAddEntry( &sLogString );
                    }

                    /* Capture 0 is in first dword of eccErrDetails, Capture 1
                     * is in second dword.
                     */
                    sprintf(sLogMsg, "ECCerr: Cap0:0x%08X,Cap1=0x%08X",
                            eccErrDetails.u.Dword[0],
                            eccErrDetails.u.Dword[1] );
                    if( haliLogCreateStringLogEntry(
                            &sLogString,
                            HALI_LOG_LOCALE_OCM,
                            HALI_LOG_CLASS_FATAL,
                            sLogMsg ) == TRUE )
                    {
                        /* Log error */
                        haliLogAddEntry( &sLogString );
                    }
                }
                error = (HALI_ECC_ERROR_INFO_TYPES)((U8)error << 1);
            }
        }
    }

    /* If coredump generation is enabled then do so now */
    if( haliCoreDumpIsEnabled() )
    {
        haliCoreDumpGenerate( HALI_COREDUMP_SOURCE_EXCEPTION_HDLR, PtrRegfile);
    }

    /* The volatile loop variable is here to allow via the debugger to
     * return from an exception.  This is just for testing and debugging
     * in situation where an OEM hasn't defined specific behaviors
     * for handling exceptions.  The volatile keyword prevents the
     * compiler from optimizing out the code to correctly return from the
     * exception handler.  This allows us to return from an error by changing
     * the value of loop from the ARM debugger.
     */
    while( loop );

    return;
}


/**
 *
 * @Name:   oemEccErrorCallback()
 *
 * @Description:    Provides hook to OEM into Internal Memory ECC ISR.
 *
 * @param   PtrEccErrDetails Pointer to array of structures containing ecc error details.
 *          There are two structures. One for each bank. The structure contains
 *          the error type.
 *
 * @note    This callback is called inside ECC ISR. ECC Interrupt is cleared
 *          after this callback. OEM needs to check error type
 *          for each bank to get the type of error that caused the interrupt.
 *          If further information about the error details is desired then
 *          the OEM can call haliEccGetErrDetails() with the bank, error type
 *          and pointer to HALI_ECC_BANK_ERR_DETAILS structure allocated by the
 *          caller.
 *
 *          This routine is only called if the haliEccInit() call was used to
 *          configure this as the ECC error handler. If haliEccConfigArmExceptions()
 *          was used, then this handling will be done in the oemExceptionHandler
 *          if ECC caused an exception.
 *
 ******************************************************************************/
void oemEccErrorCallback( PTR_HALI_ECC_BANK_ERR_DETAILS PtrEccErrDetails )
{
    volatile int    loop = TRUE;

    /* Single bit Errors have already been corrected and the watchdog thread will log. Thus we
     * can return in that case. This checks for uncorrectable errors in both banks .
     */
    if(!( PtrEccErrDetails->u.EccErrType & HALI_OCM_STATUS_ALL_UNCORRECTABLE_ERRORS ))
    {
        /* No uncorrectable errors on either bank so return */
        return;
    }
    /*
     * NOTE: Oem can check Bank 0 and Bank 1 double bit error status
     * or addresses to
     * determine what has caused the interrupt and then gather
     * other related details like the
     * double bit error address and other related details.
     */
    /* The volatile loop variable is here to allow via the debugger to
     * return to caller.  This is just for testing and debugging
     * in situation where an OEM hasn't defined specific behaviors
     * for handling exceptions.  The volatile keyword prevents the
     * compiler from optimizing out the code to correctly return to the
     * caller of this routine.  This allows us to return from an error
     * by changing the value of loop from the ARM debugger.
     */
    while( loop );  /* Don't return from an ECC error */
}


/**
 * @Name:   oemGetHealthCfgPage()
 *
 * @Description:  API returns a pointer to the page global data containing
 *                health configuration information.
 *                OEM can choose to change the global data returned by this API.
 *
 * @param PtrHealthConfig - Structure describing health configuration to be
 *                          populated from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetHealthCfgPage( PTR_HALI_MFG_CONFIG_HEALTH PtrHealthConfig,
                                     U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /*
     * Get Health configuration information.
     * OEM can override this function call with its own implementation to get
     * the connector information from the OEM specified location and return the
     * pointer to structure.
     */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_HEALTH_ID,
                                  offsetRdFlag,
                                  (PU8)PtrHealthConfig,
                                  BuffSize,
                                  NULL );
    haliAssert(HALI_OS_API_SUCCESS(status), FAULT_CODE_BUG);

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrHealthConfig.
     */
    return status;
}


/**
 * @Name:   oemGetCliCfgPage()
 *
 * @Description:  API returns a pointer to the page global data containing
 *                CLI/UART configuration information.
 *                OEM can choose to change the global data returned by this API.
 *
 * @param PtrCliConfig - Structure describing CLI/UART configuration to be
 *                       populated from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetCliCfgPage( PTR_HALI_UART_CONFIG PtrCliConfig,
                                  U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /*
     * Get CLI/UART configuration information.
     * OEM can override this function call with its own implementation to get
     * the connector information from the OEM specified location and return the
     * pointer to structure.
     */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_CLI_ID,
                                  offsetRdFlag,
                                  (PU8)PtrCliConfig,
                                  BuffSize,
                                  NULL );
    haliAssert(HALI_OS_API_SUCCESS(status), FAULT_CODE_BUG);

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrCliConfig.
     */
    return status;
}


/**
 * @Name:   oemEccReportErrorCallback()
 *
 * @Description:    Provides hook to OEM into Internal Memory ECC Error
 *             Counters
 *
 * @param PtrEccErrorTestInfo - Pointer to Structure that provides the ECC
 *        error counters from ECC error test information
 *
 * @param EccErrorTestStatus - Status of the ECC error test
 *
 * @note    This callback is called inside haliPostEcc(). This function
 *          provides the single bit, double bit and double bit address values
 *          for internal memory self test and forced ECC error test.
 *
 ******************************************************************************/
void oemEccReportErrorCallback( PTR_HALI_ECC_ERROR_TEST_INFO PtrEccErrorTestInfo,
                                HALI_ECC_ERROR_TEST_STATUS EccErrorTestStatus)
{

    /*
     * NOTE: OEM can check the slave0 and slave 1 error counters and error register
     * after internal memory self test and forced ECC error test
     */
}


/**
 * @Name: oemGetGpioCfgPage()
 *
 * @Description:  Loads configuration page data for the GPIO module. OEM can
 *                modify the data returned by this API.
 *
 * @param PtrGpioCfgPage - Pointer to a buffer to be filled with configuration
 *                         page data.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetGpioCfgPage( PTR_HALI_MFG_CONFIG_GPIO PtrGpioCfgPage,
                                   U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /*
     * Get GPIO configuration data.
     * If config page does not exist then buffer will not be filled.
     * OEM can override this function call with its own implementation.
     */

    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_GPIO_ID,
                                  offsetRdFlag,
                                  (PU8)PtrGpioCfgPage,
                                  BuffSize,
                                  NULL );
    haliAssert(HALI_OS_API_SUCCESS(status), FAULT_CODE_BUG);

    /*
     * NOTE: OEM can override the configuration data here by changing variables
     * in PtrGpioCfgPage.
     */

    return status;
}


/**
 * @Name: oemGetGpioPinCfgPage()
 *
 * @Description:  Loads configuration page data for the GPIO Pin
 *                Mux module. OEM can modify the data returned
 *                by this API.
 *
 * @param PtrGpioPinCfgPage - Pointer to a buffer to be filled
 *                         with configuration page data.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 * @note  Buffer will remain untouched on errors with exception
 *        of HALI_CFG_OVERFLOW. In that case function will copy
 *        as much of the page as the buffer size will allow.
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetGpioPinCfgPage( PTR_HALI_GPIO_PIN_CFG_PAGE PtrGpioPinCfgPage,
                                      U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /*
     * Get GPIO pin Mux configuration data.
     * If config page does not exist then buffer will not be filled.
     * OEM can override this function call with its own implementation.
     */

    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_GPIO_PIN_ID,
                                  offsetRdFlag,
                                  (PU8)PtrGpioPinCfgPage,
                                  BuffSize,
                                  NULL );
    haliAssert(HALI_OS_API_SUCCESS(status), FAULT_CODE_BUG);

    /*
     * NOTE: OEM can override the configuration data here by changing variables
     * in PtrGpioPinCfgPage.
     */

    return status;
}


/**
 * @Name:   oemGetLedCfgPage()
 *
 * @Description:  API fills a buffer that will contain
 *                Led Configuration Data. OEM can choose to
 *                change the global data returned by this API.
 *
 * @param PtrLedConfig (OUT) - Pointer to a buffer that
 *                          will be populated with LED
 *                          configuration data.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetLedCfgPage( PTR_HALI_LED_CFG_PAGE PtrLedConfig,
                                  U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /*
     * Get LED Configuration Information.
     * If config page does not exist then the buffer will not be filled.
     * If config page successfully read then the default case is Activity pattern for LEDs.
     * If config page could not be read LEDs are off.
     * OEM can override this function call with its own implementation to get
     * the LED Mode configuration from the OEM specified location and return the
     * pointer to structure.
     */

    /*
     * Read the basic LED page identifier config page.
     */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_LED_PAGE_ID,
                                  offsetRdFlag,
                                  (PU8)PtrLedConfig,
                                  BuffSize,
                                  NULL );
    haliAssert(HALI_OS_API_SUCCESS(status), FAULT_CODE_BUG);

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrLedConfig.
     */
    return status;
}


/**
 * @Name:   oemGetSgpioCfgPage()
 *
 * @Description:  API fills a buffer with page data containing
 *                SGPIO Configuration Data. OEM can choose to
 *                change the global data returned by this API.
 *
 * @param PtrSgpioCfgPage - Pointer to a buffer to be allocated by the
 *                          calling funtion. This buffer will be populated
 *                          from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetSgpioCfgPage( PTR_HALI_SGPIO_CFG_PG_INST PtrSgpioCfgPage,
                                    U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /*
     * Get SGPIO Configuration Information data.
     * OEM can override this function call with its own implementation to get
     * the SGPIO configuration from the OEM specified location.
     */

    /* Read in SGPIO configuration page identifier */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_SGPIO_PAGE_ID,
                                  offsetRdFlag,
                                  (PU8)PtrSgpioCfgPage,
                                  BuffSize,
                                  NULL );
    haliAssert(HALI_OS_API_SUCCESS(status), FAULT_CODE_BUG);

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrSgpioCfgPage.
     */
    return status;
}


/**
 * @Name:   oemProcessResetType()
 *
 * @Description: This function can be used by the application to perform various
 *               types of reset. e.g.
 *               1. Chip Reset - IO's going on with other end devices will be
 *                  affected
 *               2. ARM Reset - IO's going on with other end devices will not be
 *                  affected
 *               3. Application specific reset e.g. Micro Code update.
 *
 * @param ResetType: Reset type is defined for application to perform various
 *                   types of reset. If application wishes to use default reset
 *                   type it can choose between Chip Reset or ARM Reset.
 *                   Reset specific to operations like microcode update, fault
 *                   occurred etc can be implemented by the oem as per their
 *                   needs.
 *
 ******************************************************************************/
void oemProcessResetType(OEM_PLATFORM_RESET_TYPE ResetType)
{
    switch(ResetType)
    {
        /* Chip Reset - IO's going on with other end devices will be affected */
        case OEM_RESET_TYPE_CHIP_RESET:
            haliHardReset();
            break;

        /* ARM Reset - IO's going on with other end devices will not be
         * affected
         */
        case OEM_RESET_TYPE_ARM_RESET:
            haliForceWatchdogReset();
            break;

        /* Microcode has been upated and host has requested reset. Type of reset
         * needed for the microcode update can be chosen by the OEM.
         */
        case OEM_RESET_TYPE_MICRO_CODE_UPDATE:
            haliForceWatchdogReset();
            break;

        /* Manufacturing data has been upated and host has requested reset.
         * Type of reset needed for the manufacturing update can be chosen by the OEM.
         * Recommended reset type is hard reset, reason is, certain configurations
         * need hard reset to come into effect, for example, expander SAS address.
         */
        case OEM_RESET_TYPE_MFG_DATA_UPDATE:
            haliHardReset();
            break;

        /* Concatenated download has completed and host has requested reset.
         * As a guideline, for firmware + non-unit specific data download, ARM reset
         * is suffucient.
         * OEM needs to choose type of reset depending on platform specific requirements.
         */
        case OEM_RESET_TYPE_CONCAT_UPDATE:
            haliForceWatchdogReset();
            break;

        default:
            break;
    }
}


/**
 * @Name:   oemGetInquiryVPDPage83Info()
 *
 * @Description:  API returns a pointer to the data containing inquiry VPD
 *                page 83 additional descriptors information.
 *                OEM can choose to change the global data returned by this API.
 *
 * @param PtrInquiryData - Pointer to a buffer to be allocated by the
 *                         calling funtion. This buffer will be populated
 *                         from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetInquiryVPDPage83Info( PU8 PtrInquiryData, U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /* Checking if VPD ADDITIONAL DESCRIPTORS PAGE is present */

    /* Adding descriptors from cfg page  */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_VPD_ADDITIONAL_DESCRIPTORS_ID,
                                  offsetRdFlag,
                                  PtrInquiryData,
                                  BuffSize,
                                  NULL );
    // haliAssert(HALI_OS_API_SUCCESS(status), FAULT_CODE_BUG);

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrInquiryData.
     */
    return status;
}


/**
 * @Name:   oemDependencyCheckFailure()
 *
 * @Description: This function can be used to monitor inter module
 *          dependency check failures due to incorrect order of initialization
 *          of different modules.
 *
 * @param PtrContext : Pointer to the HALI_DEP_CONTEXT structure that holds the
 *                   current bit mask of initialized modules.
 *
 * @param Module : The bitmask identifying the module that failed its
 *               initialization check.
 *
 * @param ExpectedDependencyList : The dependency list of the Module. Each bit
 *                               that is set in this bitmask identifies the
 *                               module that the "Module" is dependent on.
 *
 * @note  This callback function could be called very early during
 *      initialization process, therefore, there could be restrictions
 *      on the work that can be done in this callback.
 *
 ******************************************************************************/
void oemDependencyCheckFailure( PTR_HALI_DEP_CONTEXT PtrContext,
                                HALI_DEP_MODULE_ID Module,
                                HALI_DEP_MODULE_DEPENDENCY_LIST ExpectedDependencyList )
{

}


/**
 * @Name:   oemLogDecodeEntry()
 *
 * @Description:    This API decodes the log entry with OEM
 *             Locale and copies it into decode buffer which is
 *             passed as input parameter.
 *
 * @param PtrDecodeLog - Pointer to buffer where decode data
 *                     will be stored for given log entry.
 * @param PtrBufSizeRemaining - Pointer to size of decode buffer
 *                            available.
 * @param PtrLogEntry - Pointer to OEM Log Entry.
 * @param DecodeMode -  Decode mode for given log entry.
 *                      #FW_DECODE_HEX
 *                      #FW_DECODE_NORMAL
 *                      #FW_DECODE_DETAIL
 *
 * @return  U32 - Size of decode data copied into PtrDecodeLog
 *
 * @note Currently implemented as stub
 *
 *****************************************************************************/
U32 oemLogDecodeEntry( char * PtrDecodeLog, PU16 PtrBufSizeRemaining, PU8 PtrLogEntry,
                       U8 DecodeMode )
{
    U32 decodeSize = 0;
    /* Currently decodes in hex format */
    decodeSize = fwLogDecodeHexDwords(PtrDecodeLog, PtrBufSizeRemaining,
                                      (PU32)PtrLogEntry , sizeof(HALI_LOG_ENTRY_NONE));
    return decodeSize;
}


/**
 * @Name:   oemGetTraceString()
 *
 * @Description:  This function allows caller to get OEM trace
 *                string for given string index.
 *
 * @param  StringIndex - trace string index.
 *
 * @return  char * - Pointer to trace string for given
 *          string index.
 *
 *****************************************************************************/
char * oemGetTraceString( U16 StringIndex )
{
    char * fmtString = NULL;
    if( StringIndex <= OEM_DBG_STR_MAX_INDEX )
    {
        fmtString = (char *)gOemTraceStrings[StringIndex];
    }
    return fmtString;
}


/**
 * @Name:   oemGetMaxTraceStrings()
 *
 * @Description:  This function allows caller to know count of
 *                max OEM trace strings.
 *
 * @return  U32 - Max number of OEM trace strings.
 *
 *****************************************************************************/
U32 oemGetMaxTraceStrings( void )
{
    return OEM_DBG_STR_MAX_INDEX;
}


/**
 * @Name: oemGetSystemClock()
 *
 * @Description: This is the oem routine for obtaining a real-time clock
 *               value if available.
 *
 * @param PtrSystemClock (OUT) - The value of the system clock expressed as the
 *                               number of milliseconds since the Unix epoch
 *
 * @return HALI_SYSCLOCK_STATUS - A success or failure indication.  If success
 *                                then SystemClock contains the current value
 *                                of the real-time clock.
 *
 *****************************************************************************/
HALI_SYSCLOCK_STATUS oemGetSystemClock( PU64 PtrSystemClock )
{
    return HALI_SYSCLOCK_NOT_IMPLEMENTED;
}


/**
 * @Name: oemSetSystemClock()
 *
 * @Description: This is the oem routine for setting a real-time clock if
 *               available.  This is called by haliOsSetSystemClock() if
 *               the UpdateFwSysClockOnly parameter is FALSE.
 *
 * @param SystemClock (IN) - The value of the system clock expressed as the number
 *                           of milliseconds since the Unix epoch
 *
 * @return HALI_SYSCLOCK_STATUS - A success or failure indication.  If success
 *                                then the hardware RTC was set to the value
 *                                of SystemClock.
 *
 *****************************************************************************/
HALI_SYSCLOCK_STATUS oemSetSystemClock( U64 SystemClock )
{
    return HALI_SYSCLOCK_NOT_IMPLEMENTED;
}


/**
 * @Name:   oemBpUbmPhysSlotNumOverride()
 *
 * @Description:      Allow the BP module to override slot numbers in
 *                    PCIe Manager switch and global options page.
 *
 * @param PtrGblOpt - A pointer to the PCIe manager global options
 *                    config page structure. This structure will be
 *                    populated with values read from persistent configuration.
 *
 * @param BuffSize -  Size of the config page structure, which is variable
 *                    depending on the number of port entries included in
 *                    the persistent configuration.
 *
 * @return HALI_CFG_STATUS
 *
 * @note              Slot number override happens only if the port is connected
 *                    with UBM backplane.
 *
 ******************************************************************************/
HALI_CFG_STATUS oemBpUbmPhysSlotNumOverride( PTR_PMG_CFG_PAGE_GLOBAL_OPT PtrGblOpt,
                                             U32 BuffSize )
{
    U8                index;
    U8                portNum;
    U8                cfgPagePortCount;
    U32               buffSizeMin;
    BPLANE_SLOT_INFO  newPortProp;

   /* Sanitize the Config Options to verify that at least one port is specified.
    * Calculate the minimum buffer size (without any port properties) */
    buffSizeMin = (sizeof(PMG_CFG_PAGE_GLOBAL_OPT) - sizeof(PMG_CFG_PAGE_PORT_OPT));

    if( (PtrGblOpt == NULL) || (BuffSize < buffSizeMin) )
    {
        cfgPagePortCount = 0;
    }
    else
    {
        /* Determine how many PCIe ports the config page describes */
        cfgPagePortCount = (BuffSize - buffSizeMin) / sizeof(PMG_CFG_PAGE_PORT_OPT);
    }

    /* For each config page port, override the port properties from backplane */
    for( index = 0; index < cfgPagePortCount; index++ )
    {
        /* Get port number */
        portNum = PtrGblOpt->PortOpt[index].PortNum;

        /* For DS ports, get slot number from backplane & override default if different */
        if( (portNum < PMG_MAX_PORT) &&
            (PtrGblOpt->PortOpt[index].PortType == PMG_SW_PORT_TYPE_DS) )
        {
            /* For UBM backplanes, obtain slot number from BP & allow override */
            if( (bplaneiGetBackplaneType( portNum ) == BPLANE_TYPE_UBM) &&
                (bplaneiGetSlotInfo( portNum, &newPortProp ) == BPLANE_STATUS_SUCCESS) )
            {
                /* Override default if BP provides a valid different slot */
                if( (newPortProp.SlotNumber != BPLANE_PHYS_SLOT_NUM_UNASSIGNED) &&
                    (PtrGblOpt->PortOpt[index].ChassisPhysSlotNum != newPortProp.SlotNumber) )
                {
                    /* "BPL: P%d: Override PCIe phys slot num (%02X-->%02X) in entry %d\r\n" */
                    OEM_TRACE4_MACRO(
                        HALI_TRACE_SEVERITY_INFO,
                        OEM_TRACE_STR_PLAT_BP_SLOT_NUM_OVERRIDE,
                        OEM_TRACE_MASK_GENERAL,
                        portNum, PtrGblOpt->PortOpt[index].ChassisPhysSlotNum,
                        newPortProp.SlotNumber, index
                        );
                    PtrGblOpt->PortOpt[index].ChassisPhysSlotNum = newPortProp.SlotNumber;
                }
            }
        }
    }
    return HALI_CFG_SUCCESS;
}


/**
 * @Name:   oemGetPcieMgrGlobalOptCfgPage()
 *
 * @Description:  Obtains the PCIe Manager switch configuration and global
 *                options config page.
 *
 * @param PtrGblOpt - Pointer to a buffer to be allocated by the
 *                    calling funtion. This buffer will be populated
 *                    from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetPcieMgrGlobalOptCfgPage( PTR_PMG_CFG_PAGE_GLOBAL_OPT PtrGblOpt,
                                               U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS                  status;

    /* Read the PCIe Manager Global Options Config Page */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_PMG_GLOBAL_OPT_ID,
                                  offsetRdFlag,
                                  (PU8)PtrGblOpt,
                                  BuffSize,
                                  NULL );

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrGblOpt. Such changes wil apply to all platforms
     * for the OEM.
     * OEM can further customize for each platform by changing the
     * configuration data in platformGetPcieMgrGlobalOptCfgPage under
     * each platform/<OemPlatformX>platformOverride.c
     */
    if( status == HALI_CFG_SUCCESS )
    {
        /* Call BP module specific slot number override function */
        status = oemBpUbmPhysSlotNumOverride( PtrGblOpt,
                                              BuffSize );

        /* Call OEM module specific slot number override function */
        status = platformGetPcieMgrGlobalOptCfgPage( PtrGblOpt,
                                                     BuffSize );
    }

    return status;
}


/**
 * @Name:   oemGetPcieMgrHostOptCfgPage()
 *
 * @Description:  Obtains the PCIe Manager host synthetic options config
 *                page.
 *
 * @param PtrHostOpt - Pointer to a buffer to be allocated by the
 *                     calling funtion. This buffer will be populated
 *                     with host synthetic options from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetPcieMgrHostOptCfgPage(
        PTR_PMG_CFG_PAGE_HOST_SYNTH_OPT PtrHostOpt,
        U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /* Read the PCIe Manager Host Synthetic Options Config Page */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_PMG_HOST_SYNTH_OPT_ID,
                                  offsetRdFlag,
                                  (PU8)PtrHostOpt,
                                  BuffSize,
                                  NULL );

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrGblOpt.
     */
    return status;
}


/**
 * @Name:   oemGetPcieMgrVdspMappingPage()
 *
 * @Description:  Obtains the PCIe Manager vDSP and pDSP mapping page.
 *
 * @param PtrVdspMapping - Pointer to a buffer to be allocated by the
 *                         calling funtion. This buffer will be populated
 *                         with vDSP and pDSP mapping info from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetPcieMgrVdspMappingPage(
        PTR_PMG_CFG_PAGE_VDSP_PDSP_MAPPING PtrVdspMapping,
        U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /* Read the PCIe Manager vDSP and pDSP mapping Page */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_PMG_VDSP_PDSP_MAPPING_PAGE_ID,
                                  offsetRdFlag,
                                  (PU8)PtrVdspMapping,
                                  BuffSize,
                                  NULL );

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrVdspMapping.
     */
    return status;
}


/**
 * @Name:   oemGetStationConfigPage()
 *
 * @Description:  Obtains the per station config page.
 *
 * @param PtrStationConfig - Pointer to a buffer to be allocated by the
 *                           calling funtion. This buffer will be populated
 *                           with station specific info from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetStationConfigPage(
        PTR_PMG_CFG_PAGE_STATION_CONFIG PtrStationConfig,
        U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /* Read the Station Config mapping Page */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_STATION_CONFIG_PAGE_ID,
                                  offsetRdFlag,
                                  (PU8)PtrStationConfig,
                                  BuffSize,
                                  NULL );

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrStationConfig.
     */
    return status;
}


/**
 * @Name:   oemPcieLinkEventNotify()
 *
 * @Description:  Framework function that will get called when HW reports
 *                a PCIe link change event (down or up). FW will call this
 *                function for a port only if at least one link event occurred.
 *                It is possible for the function to be called with both link
 *                down & up events reported simultaneously, such as a link glitch.
 *                Refer to the link state param for current state.
 *
 * @param PortNum       - Identifies the PCIe port number
 * @param BoolLinkUp    - TRUE if the link had an UP event, FALSE otherwise
 * @param BoolLinkDown  - TRUE if the link had a DOWN event, FALSE otherwise
 * @param BoolLinkState - Reports current link state (TRUE=Up FALSE=Down)
 *
 * @note Called in thread context.
 *
 ******************************************************************************/
void oemPcieLinkEventNotify( U32 PortNum,
                             U8  BoolLinkUp,
                             U8  BoolLinkDown,
                             U8  BoolLinkState )
{

    /*********************************************************************
     * For synthetic-mode, the link state change handler already
     * had added the events to the trace buffer, so returning here to
     * avoid redundant traces. OEM can modify to perform any
     * additional processing.
     ********************************************************************/
    if (pmgiGetOperatingMode() != PMG_SW_MODE_BASE)
    {
        return;
    }

    /*********************************************************************
     * Generally, the expectation is only one link event for a port, however,
     * if FW was busy and a link changed state multiple times quickly, such
     * as a glitch, multiple events may be reported simultaneously. The current
     * link state may be used to check the various order of events.
     ********************************************************************/

    // Check the reported events for various scenarios
    if (BoolLinkState && BoolLinkDown)
    {
        // "Up->Down->Up"
        OEM_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_INFO,
            OEM_TRACE_STR_PCIE_LINK_DOWN,
            OEM_TRACE_MASK_GENERAL,
            PortNum
            );
        OEM_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_INFO,
            OEM_TRACE_STR_PCIE_LINK_UP,
            OEM_TRACE_MASK_GENERAL,
            PortNum
            );
    }
    else if (BoolLinkState && BoolLinkUp)
    {
        // "Down->Up"
        OEM_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_INFO,
            OEM_TRACE_STR_PCIE_LINK_UP,
            OEM_TRACE_MASK_GENERAL,
            PortNum
            );
    }
    else if ((BoolLinkState == FALSE) && BoolLinkUp)
    {
        // "Down->Up->Down"
        OEM_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_INFO,
            OEM_TRACE_STR_PCIE_LINK_UP,
            OEM_TRACE_MASK_GENERAL,
            PortNum
            );
        OEM_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_INFO,
            OEM_TRACE_STR_PCIE_LINK_DOWN,
            OEM_TRACE_MASK_GENERAL,
            PortNum
            );
    }
    else
    {
        // "Up->Down"
        OEM_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_INFO,
            OEM_TRACE_STR_PCIE_LINK_DOWN,
            OEM_TRACE_MASK_GENERAL,
            PortNum
            );
    }
}


/**
 * @Name:   oemPcieHostPortRlutFull()
 *
 * @Description:  Framework function that will get called when HW reports
 *                RLUT is full for a particular host port in iSSW mode.
 *
 * @param PortNum - Host port number that is currently reporting RLUT is full
 *
 * @note If multiple ports are simultaneously reporting RTUT full, this function
 *       will be called for each port with this condition active.
 * @note Once the RLUT is full, FW has no option to resolve the issue. FW is
 *       primarily expected to log an error and possibly halt/falt.
 *
 ******************************************************************************/
void oemPcieHostPortRlutFull( U32 PortNum )
{
    /* Perform any required error handling and/or logging */

    /* Make sure not in interrupt context */
    if (haliOsThreadGetCurrentContext() == HALI_OS_THREAD_CONTEXT)
    {
        /* Trace "ERROR: RLUT full for host port %d" */
        OEM_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            OEM_TRACE_STR_PCIE_HOST_PORT_RLUT_FULL,
            OEM_TRACE_MASK_GENERAL,
            PortNum
            );

        /* Log an error message */
        sprintf( sLogMsg, "ERROR: RLUT full for host port %d", PortNum );
        if (haliLogCreateStringLogEntry(
                &sLogString,
                HALI_LOG_LOCALE_GENERAL,
                HALI_LOG_CLASS_CRITICAL,
                sLogMsg ) == TRUE)
        {
            haliLogAddEntry( &sLogString );
        }
    }
}


/**
 * @Name:   oemGetMctpCfgPage()
 *
 * @Description:  API fills a buffer with page data containing
 *                MCTP Configuration Data. OEM can choose to
 *                change the global data returned by this API.
 *
 * @param PtrMctpCfgPage - Pointer to a buffer to be allocated by the
 *                          calling funtion. This buffer will be populated
 *                          from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetMctpCfgPage( PTR_HALI_MFG_CONFIG_MCTP PtrMctpCfgPage,
                                   U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /*
     * Get MCTP Configuration Information data.
     * OEM can override this function call with its own implementation to get
     * the MCTP configuration from the OEM specified location.
     */

    /* Read in MCTP Config Page */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_OOB_MFG_CONFIG_MCTP_PAGE_ID,
                                  offsetRdFlag,
                                  (PU8)PtrMctpCfgPage,
                                  BuffSize,
                                  NULL );
    haliAssert(HALI_OS_API_SUCCESS(status), FAULT_CODE_BUG);

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrMcptCfgPage.
     */
    return status;
}


/**
 * @Name:   oemGetMctpIstwiCfgPage()
 *
 * @Description:  API fills a buffer with page data containing
 *                MCTP Iswtwi Configuration Data. OEM can choose to
 *                change the global data returned by this API.
 *
 * @param PtrMctpIstwiCfgPage - Pointer to a buffer to be allocated by the
 *                          calling funtion. This buffer will be populated
 *                          from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetMctpIstwiCfgPage( PTR_HALI_MFG_CONFIG_MCTP_ISTWI PtrMctpIstwiCfgPage,
                                        U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /*
     * Get MCTP ISTWI Configuration Information data.
     * OEM can override this function call with its own implementation to get
     * the MCTP ISTWI configuration from the OEM specified location.
     */

    /* Read in MCTP ISTWI Config Page */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_OOB_MFG_CONFIG_MCTP_ISTWI_PAGE_ID,
                                  offsetRdFlag,
                                  (PU8)PtrMctpIstwiCfgPage,
                                  BuffSize,
                                  NULL );
    haliAssert(HALI_OS_API_SUCCESS(status), FAULT_CODE_BUG);

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrMctpIstwiCfgPage.
     */
    return status;
}


/**
 * @Name:   oemGetMctpPcieDiscCfgPage()
 *
 * @Description:  API fills a buffer with page data containing
 *                MCTP PCIe Discovery Configuration Data. OEM can choose to
 *                change the global data returned by this API.
 *
 * @param PtrMctpPcieDiscCfgPage -  Pointer to a buffer to be allocated by the
 *                                  calling funtion. This buffer will be populated
 *                                  from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetMctpPcieDiscCfgPage(
    PTR_HALI_MFG_MCTP_PCIE_DISC_PARAM_SETTINGS PtrMctpPcieDiscCfgPage,
    U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /*
     * Get MCTP PCIe Discovery Configuration.
     * OEM can override this function call with its own implementation to get
     * the MCTP ISTWI configuration from the OEM specified location.
     */

    /* Read in MCTP PCIe Discovery Configuration Page */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_MCTP_PCIE_DISC_PAGE_ID,
                                  offsetRdFlag,
                                  (PU8)PtrMctpPcieDiscCfgPage,
                                  BuffSize,
                                  NULL );
    haliAssert(HALI_OS_API_SUCCESS(status), FAULT_CODE_BUG);

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrMctpIstwiCfgPage.
     */
    return status;
}


/**
 * @Name:   oemGetPldmCfgPage()
 *
 * @Description:  API fills a buffer with page data containing
 *                PLDM Configuration Data. OEM can choose to
 *                change the global data returned by this API.
 *
 * @param PtrPldmCfgPage - Pointer to a buffer to be allocated by the
 *                          calling funtion. This buffer will be populated
 *                          from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetPldmCfgPage( PTR_HALI_MFG_CONFIG_PLDM PtrPldmCfgPage,
                                   U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /*
     * Get PLDM Configuration Information data.
     * OEM can override this function call with its own implementation to get
     * the PLDM configuration from the OEM specified location.
     */

    /* Read in PLDM Config Page */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_PLDM_PAGE_ID,
                                  offsetRdFlag,
                                  (PU8)PtrPldmCfgPage,
                                  BuffSize,
                                  NULL );
    haliAssert(HALI_OS_API_SUCCESS(status), FAULT_CODE_BUG);

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrPldmCfgPage.
     */
    return status;
}


/**
 * @Name:   oemGetPldmTempCfgPage()
 *
 * @Description:  API fills a buffer with page data containing
 *                PLDM Temperature Sensor Configuration Data. OEM can choose to
 *                change the global data returned by this API.
 *
 * @param PtrPldmTempCfgPage - Pointer to a buffer to be allocated by the
 *                          calling funtion. This buffer will be populated
 *                          from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetPldmTempCfgPage(
                                    PTR_HALI_MFG_PLDM_TEMP_THRESHOLDS PtrPldmTempCfgPage,
                                    U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /*
     * Get PLDM Sensor Thresholds Information data.
     * OEM can override this function call with its own implementation to get
     * the PLDM Sensor Thresholds from the OEM specified location.
     */

    /* Read in PLDM Temp Sensor Threshold Config Page */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_PLDM_TEMP_PAGE_ID,
                                  offsetRdFlag,
                                  (PU8)PtrPldmTempCfgPage,
                                  BuffSize,
                                  NULL );
    haliAssert(HALI_OS_API_SUCCESS(status), FAULT_CODE_BUG);

    /*
     * NOTE: OEM can override the configuration data here by changing
     * variables in PtrPldmTempCfgPage.
     */
    return status;
}


/**
 * @Name:   oemGetNonVolatileCfgPage()
 *
 * @Description:  Obtains the Non- Volatile config
 *                page.
 *
 * @param PtrNonVolatilePage - Pointer to a buffer to be allocated by the
 *                     calling funtion. This buffer will be populated
 *                     with SPI devices info from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetNonVolatileCfgPage(
        PTR_SPI_NON_VOLATILE_PAGE PtrNonVolatilePage,
        U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_SPI_DEVICE_PAGE_ID,
                                  offsetRdFlag,
                                  (PU8)PtrNonVolatilePage,
                                  BuffSize,
                                  NULL );
    return status;
}


/**
 * @Name:   oemGetDmaMiscCfgPage()
 *
 * @Description:  API fills a buffer with page data containing DMA
 *                recovery related Configuration data. OEM can choose
 *                to change the global data returned by this API.
 *
 * @param PtrDmaRecParamPage - Pointer to a buffer to be allocated by
 *                             the calling function. This buffer will
 *                             be populated from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetDmaMiscCfgPage(
        PTR_HALI_DMA_REC_PARAMS PtrDmaRecParamPage,
        U32 BuffSize )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /* Get DMA recovery related configuration data.
     * OEM can override this function call with its own implementation to get
     * the DMA recovery related settings from the OEM specified location and
     * return pointer to the structure.
     */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_HAL_DMA_MISC_CONFIG_PAGE_ID,
                                  offsetRdFlag,
                                  (PU8)PtrDmaRecParamPage,
                                  BuffSize,
                                  NULL );

    /* NOTE: OEM can override the configuration data here by changing
     * variables in ptrDmaRecParamPage.
     */

    return status;
}


/**
 *
 * @Name:         oemGetBplaneStatus
 *
 * @Description:  This routine calls to check backplane connected status
 *
 * @param         LaneNum  : Starting physical lane number of the connector
 *                           to manage the backplane slot.
 *
 * @retval        TRUE:   Backplane connected
 * @retval        FALSE:  No backplane connected
 *****************************************************************************/
BOOL oemGetBplaneStatus( U32 LaneNum)
{
    void        *ptrConnector = NULL;

    return bplaneiIsBackplaneConnected(LaneNum, (void **)&ptrConnector);
}


/**
 *
 * @Name:         oemBplaneProcessNpemCmd
 *
 * @Description:  This routine calls the platform backplane NPEM command handler
 *
 * @param         LaneNum  : Starting physical lane number of the connector
 *                           to manage the backplane slot.
 * @param         RegValue : NPEM command TLP value.
 *
 *****************************************************************************/
void oemBplaneProcessNpemCmd( U32 LaneNum,  U32 RegValue )
{
    bplaneiProcessNpemCmd( LaneNum, RegValue );
}


/**
 * @Name:           oemBplaneProcessVmdCmd
 *
 * @Description:    This routine calls the platform backplane Vmd command handler
 *
 * @param           LaneNum:  Lane number on Atlas
 * @param           LedState: LedState value got from the host
 * @param           boolVmdEn: Interpret AI & PI fields in Slot Control as VMD
 *                  LED pattern (True) or PCIe defined LED behavior (False)
 *
 *****************************************************************************/
void oemBplaneProcessVmdCmd( U32 LaneNum,  U32 LedState, U8 boolVmdEn )
{
    bplaneiProcessVmdCmd( LaneNum, LedState, boolVmdEn );
}


/**
 * @Name:   oemGetSmApiAccessPage()
 *
 * @Description:  API fills a buffer with page data containing SM_API
 *                Access Configuration data. OEM can choose
 *                to change the global data returned by this API.
 *
 * @param PtrSmApiAccess - Pointer to a buffer to be allocated by
 *                             the calling function. This buffer will
 *                             be populated from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetSmApiAccessPage(
    PTR_PMG_CFG_PAGE_SM_API_ACCESS PtrSmApiAccess,
    U32                            BuffSize
    )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /* Read the PCIe Manager Host Synthetic Remote DS Config Page */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_SM_API_GLOBAL_ACCESS_PAGE_ID,
                                  offsetRdFlag,
                                  (PU8)PtrSmApiAccess,
                                  BuffSize,
                                  NULL );
    return status;
}


/**
 * @Name:   oemGetSmApiPcieCapPage()
 *
 * @Description:  This function fills given buffer with page data containing
 *                SM_API PCIe capability access configuration data. OEM can
 *                choose to change the global data returned by this API.
 *
 * @param PtrSmApiPcieCapAccess - Pointer to a buffer to be allocated by
 *                                the calling function. This buffer will
 *                                be populated from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetSmApiPcieCapPage(
    PTR_HALI_SMAPI_PCIE_CAP_ACCESS_CFG_PAGE PtrSmApiPcieCapAccess,
    U32                            BuffSize
    )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /* Read the SM_API PCIe Capability configuration page */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_SM_API_PCIE_CAP_ACCESS_PAGE_ID,
                                  offsetRdFlag,
                                  (PU8)PtrSmApiPcieCapAccess,
                                  BuffSize,
                                  NULL );
    return status;
}


/**
 * @Name:   oemGetSupExtEpP2PConfig()
 *
 * @Description:  API to get configuration for customized 64-bit PF address setting and
 *                external DS ACS Control. OEM can choose to change the global
 *                data returned by this API.
 *
 * @param PtrCustomAddrEnabled - A pointer to output custom PF starting address feature is enabled
 * @param PtrGblExtDsACSCtrl - A pointer to output global external DS ACS Control setting
 * @param PtrParam0 - A pointer to output Param0 setting
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetSupExtEpP2PConfig(
    PU8 PtrCustomAddrEnabled,
    PU8 PtrGblExtDsACSCtrl,
    PU8 PtrParam0
    )
{
    HALI_CFG_STATUS status;

    status = platformGetExtEpP2PConfig( PtrCustomAddrEnabled,
                                        PtrGblExtDsACSCtrl,
                                        PtrParam0 );
    return status;
}


/**
 * @Name:   oemDsSBRHandler()
 *
 * @Description:  Oem handler function for the SBR event
 *
 * @param Port - Port number on which SBR event has happened
 * @param Set  - When TRUE SBR bit is being set; when FALSE
 *               SBR bit is being cleared
 *
 ******************************************************************************/
void oemDsSBRHandler(
    U8 Port,
    BOOL Set
    )
{
    bplaneiDsSBRHandler(Port, Set);
}


/**
 * @Name:   oemMaxDeassertDelay()
 *
 * @Description:  Oem API to get the max PERST deassert delay
 *
 * @param Mask - Mask for the ports for which the max delay is needed.
 *
 * @return :     returns the max PERST deassert delay in ms
 *
 ******************************************************************************/
U32 oemMaxDeassertDelay(
    PU32 Mask
    )
{
    return bplaneiMaxDeassertDelay(Mask);
}


/**
 * @Name:   oemGetMpiMgmtAccessCtrlPage()
 *
 * @Description:  This function fills given buffer with page data containing
 *                MPI Management Access Control Page data.
 *
 * @param PtrMpiInterfaceAccessCtrl - Pointer to a buffer to be allocated by
 *                                the calling function. This buffer will
 *                                be populated from the config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetMpiMgmtAccessCtrlPage(
    PU8 PtrMpiInterfaceAccessCtrl,
    U32 BuffSize
    )
{
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};
    HALI_CFG_STATUS status;

    /* Read the MPI Management Access Control Page */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                  HALI_MFG_CONFIG_MPI_MGMT_ACCESS_CONTROL_PAGE_ID,
                                  offsetRdFlag,
                                  (PU8)PtrMpiInterfaceAccessCtrl,
                                  BuffSize,
                                  NULL );
    return status;
}
