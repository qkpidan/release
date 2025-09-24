/***************************************************************************
 *                                                                         *
 *  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  fwInit.c
 *          Title:  Firmware Initialization
 *     Programmer:  Shankar More
 *  Creation Date:  10th Sept 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date       Who   Description
 *  --------   ---   -----------------------------------------------------
 *  09/03/24   RS    DCSG01773202: Added initialization of history buffer
 *  07/30/24   RS    DCSG01765005: added eventHistoryBufferConfigRead() for reading the event history config paremeters
 *  05/06/24   KS    DCSG01695537: Reintroduce timer tests to POST
 *  03/29/24   KB    DCSG01652496: After successful boot synchronize both
 *                                 fw copies if they are different and add
 *                                 flash table validation checks in image
 *                                 validation APIs
 *  02/29/24   KS    DCSG01644852: Update ecc test values that are wiped during warm reset
 *  02/20/24   KS    DCSG01661715: Clean up POST dependency setting for FPGA and
 *                                 COSIM environments and warm resets
 *  09/13/23   PT    DCSG01561204: Fix the compilation of COSIM platform
 *  08/18/23   PT    DCSG01379926: Changes for ramdebug boot with single core
 *  08/14/23   JA    DCSG01545671: CSET DCSG01538665: Update SBR size validation failure log string
 *  08/14/23   JA    DCSG01545671: CSET DCSG01519002: Validate SBR size in recovery path
 *  05/15/23   JA    DCSG01491360: CSET DCSG01485445: Send SBR and signature image to SMM at SOD init
 *  04/03/23   ASV   DCSG01453610: CSET DCSG01439191: Fixed Authentication issue in recovery path
 *  03/20/23   JA    DCSG01453831: CSET DCSG01438388: Add code to configure debug ports from SBR
 *  02/15/23   GH    DCSG01373140: Remove code for Ethernet support
 *  02/08/23   MS    DCSG01411084: CSET DCSG01391001: Updated boot recovery failure condition
 *  12/05/22   PT    DCSG01314154: Updates for SMM integration
 *  11/31/22   JA    DCSG01335158: Remove secure erase data operation and recovery
 *                                 related MFG image authentication from main FW
 *  11/17/22   KB    DCSG01363617: API updates for security code refactoring
 *  11/11/22   LT    DCSG01320558: Set newly added AcpEnable field in PCIe config
 *  10/14/22   JA    DCSG01335161: Update haliVerifySignedImage to haliSecBootAuthSignedImage
 *  08/26/22   SS    DCSG01302701: Move Certificate provisioning to security library
 *  08/26/22   KB    DCSG01302701: Use securityApi header file to access
 *                                 key-update API
 *  09/01/22   AD    DCSG01310735: Cleared IOP reset and initialized FW-Tools
 *                                 synchronization framework
 *  08/19/22   GH    DCSG01288861: Call new API in trace macro for unique ID
 *  07/26/22   RS    DCSG01271614: Fix coverity issues on unchecked return value
 *  07/22/22   KB    DCSG01267526: Initialize microseconds delay function
 *  07/19/22   SR    DCSG01209522: Add SMAPI init function in fwInitThread
 *  07/14/22   GH    DCSG01265634: Add display of current HW SBR image selection
 *                                 if differs from recommended value
 *  07/12/22   SS    DCSG01263653: Enable Mfg Certificate Provisioning Support
 *  07/04/22   AD    DCSG01257662: Improve the image sync up timing due to SVN
 *                                 migration
 *  06/27/22   AD    DCSG01249968: Incorporate the signed image verification
 *                                 API change
 *  06/08/22   AD    DCSG01234907: Syncup the image after starting all other
 *                                 threads as image copy takes >10 seconds
 *  06/10/22   AH    DCSG01238773: Disable Mfg Certificate Provisioning Support
 *  06/09/22   AD    DCSG01236853: Display the SVN info at the end of FW init
 *                                 to get the latest SVN if in case migrated
 *  06/08/22   ASV   DCSG01235986: Initialize memory pool before secure validation.
 *  06/07/22   AD    DCSG01235174: Add a trace and log to show the current and
 *                                 migrated SVN
 *  06/06/22   AD    DCSG01233214: Disable all the debug ports if provisioning
 *                                 is enabled and device is not provisioned
 *  06/02/22   AH    DCSG01147886: Add certificate provisioning initialization.
 *  05/27/22   ASV   DCSG01153882: Secure Boot: Authentication during recovery.
 *  05/23/22   AD    DCSG01215911: Configure the secure OCM to fit the
 *                                 Secure RAM region
 *  05/26/22   AD    DCSG01224515: Trigger HW recovery mode if SVN R/W fails
 *  05/10/22   ASV   DCSG01214199: Secure Authentication error handling
 *  05/10/22   AD    DCSG01210806: Clear the protection information before
 *                                 enabling the debug ports
 *  05/04/22   SS    DCSG01191891: Add details on minimum host diag buffer size
 *                                 required in the trace
 *  05/05/22   PN    DCSG01195225: Check and print trace message to indicate ARM
 *                                 WD reset feature is deprecated/unsupported.
 *  05/05/22   AD    DCSG01136178: Configure the debug ports settings from SBR
 *  04/27/22   KB    DCSG01102254: Move KeyUpdate block from loader to main fw
 *  04/22/22   GH    DCSG01172013: Remove redundant log entry in fwSecVerUpdate()
 *  03/30/22   LT    DCSG01020820: Add two new APIs fwSecVerUpdate() and fwImageSync() to
 *                   support Security Version Number(SVN) feature
 *  03/29/22   RS    DCSG01127833: Add Silicon ID, Mfg, SES and SBR versions to trace
 *  02/21/22   AD    DCSG01136176: Trigger HW recovery if the secured mode is
 *                                 invalid/tampered
 *  02/15/22   KD    DCSG01101850: Initialize OOB info coredump callback function
 *  01/04/22   SS    DCSG01101851: Initialize Backplane info coredump callback function
 *  12/01/21   SR    DCSG01086095: Remove BP module specific conditional compilation
 *  12/08/21   PS    DCSG01084857: Enable Watchdog Timer Init for Atlas2
 *  10/13/21   KB    DCSG01040994: Call oobshim APIs to initialize oobshim and ooblib
 *  10/27/21   VP    DCSG01010639: Remove ATLAS2_CHECK_LATER for SGPIO and ConfigPage E012h
 *  10/20/21   MS    DCSG00945623: Added OOB features support based on common OOB library
 *  09/22/21   SR    DCSG00952830: Remove ATLAS2_CHECK_LATER to call bplaneiPrepareBackplane.
 *  08/27/21   VP    DCSG01010640: Log chip secure mode in FW boot-up log
 *  08/18/21   SAN   DCSG01019925: CSET DCSG00944692: Add HAL task scheduler init call
 *  08/05/21   KB    DCSG00946465: Enable mctpInit() only for Atlas1.
 *                   For Atlas2, it would be replaced by oobInit
 *  05/10/21   LT    DCSG00951063: Atlas2 VTMON Support
 *  04/19/21   VP    DCSG00949214: Add a trace to capture compiler info
 *  04/09/21   VP    DCSG00937183: Avoid copy when recovery fw runs from region 2
 *  02/25/21   PS    DCSG00673834: Enable multiple SPI device support for Atlas2
 *  12/28/20   KB    DCSG00382637: Enable I2C and MCTP interface for Atlas 2
 *  12/22/20   VP    DCSG00552707: Enable logging of FW boot duration
 *  12/20/20   VP    DCSG00332788: Reenable Persistent Logging
 *  12/18/20   PS    DCSG00420140: Update and enable fwInitPostStart
 *  12/17/20   VP    DCSG00332784: Reenable SPI library version trace at SOD
 *  12/09/20   MS    DCSG00382633: Re-enabled MCTP support
 *  11/12/20   VP    DCSG00324014: Enable FW image validation during recovery
 *  08/20/20   SR    DCSG00315994: ATLAS2_CHECK_LATER is introduced to skip
 *                   some part of the code for initial bringup
 *  07/21/20   SAN   DCSG00299473: Trace messages to log FW & SPI versions
 *  05/13/20   VP    DCSG00216922: Disable USC persistence as the new design
 *                   does not move pages at initial boot (under development)
 *  04/25/20   JA    DCSG00118336: Remove 'sticky' pages implementation
 *  03/25/20   SR    DCSG00086595: The Atlas SDK backplane library is always
 *                   enabled even when the platform disables it
 *  12/19/19   PS    PEXSW-1551: Added trace for SPI device
 *  12/06/19   KF    PEXSW-1540: add more 'sticky' Cfg pages
 *  12/02/19   KF    PEXSW-1535: Copy 'sticky' Cfg pages to Cfg region
 *  11/18/19   PS    PEXSW-1370: Added haliSpiDeviceInitialize() to
 *                   initialize SPI Device
 *  06/24/19   MS    PEXSW-323: Renamed PLDM header file
 *  06/16/19   VP    PEXSW-610:  Probe Backplane before MFG config init to
 *                   effect backplane reported Chassis Slot/Link Cap in PMG
 *  06/12/19   LC    PEXSW-1004: Comment out WOL APIs on Atlas SDK.
 *  04/23/19   HS    PEXSW-1026: Allow TCP/IP CLI commands if Ethernet is
 *                   enabled in SBR.
 *  04/03/19   PU    PEXSW-1037: Coverity Fix for 22371, 22309
 *                   C22371: Modified parameter type to a pointer in
 *                           oemEccReportErrorCallback() call.
 *                   C22309: Fix Out of bounds access of a array.
 *  03/06/19   MS    PEXSW-958: Added PLDM initialization
 *  01/31/19   PU    PEXSW-906: Fixed uninitialized variable compiler warnings
 *  12/21/18   SRD   PEXSW-50: Added calls to backplane modules
 *  10/03/18   SAN   PEXSW-578: Move GPIO init higher so can be used earlier
 *  10/01/18   HR    PEXSW-558: Removed bplaneInit() call
 *  09/06/18   KF    PEXSW-241: Uncommented fwInitPostStart
 *  06/18/18   HR    PEXSW-203: Added bplaneInit() call
 *  04/24/18   KAM   SCGCQ01732870: Enable ADC initialization
 *  04/17/18   KAM   SCGCQ01719904: Add boot time profiling
 *  03/09/18   KAM   SCGCQ01624794: TCP/IP init fix from unit test
 *  02/16/18   JM    SCGCQ01576886: Support ECC/Parity for OCM.
 *  02/07/18   SAN   SCGCQ01580399: Update UART BAUD rates for emulation
 *  02/06/18   BP    SCGCQ00997156: Updated initialization comments.
 *  01/11/18   BP    SCGCQ01488564: Updated boot recovery size checks and description.
 *  11/21/17   JM    SCGCQ01499052: Remove support for I2C DMA feature.
 *  08/30/17   BP    SCGCQ01431611: Enabled heartbeat init.
 *  07/17/17   DJG   SCGCQ01310363: Add support for BCM54216E.
 *  07/03/17   VHM   SCGCQ01233847: Add mctpInit() call.
 *  06/28/17   SAN   SCGCQ01356742: Re-enable call to oemInitEnd()
 *  06/26/17   BH    SCGCQ01378824: In BootRecoveryCheck, changed reset type,
 *                   fixed issue trying to write log to flash while locked,
 *                   and cases where status image was not found.
 *  06/20/17   KAM   SCGCQ01374584: Update PCIe init parameters to support
 *                   four MPT endpoints.
 *  05/10/17   DJG   SCGCQ01332193: Restored NetX and Telnet server support.
 *  03/31/17   BP    SCGCQ01289320: Updated oemTraceinitialize() calls.
 *  03/24/17   DJG   SCGCQ01049639: Add watchdog timer support.
 *  03/21/17   JM    SCGCQ01204599: Support for LED block on Atlas.
 *  02/01/17   BH    SCGCQ01255690: Added locateChainedStatusImage and
 *                   modifications due to new status image.
 *  01/24/17   JM    SCGCQ01214234: Updated fwInitIstwi() to only get the Istwi
 *                   config page once and use that to configure all Istwi
 *                   channels
 *  12/16/16   BH    SCGCQ01218680: Added calls to haliShaInit and
 *                   haliTrngInitialize, needed for secure boot support.
 *  10/20/16   SAN   SCGCQ01172197: Minor updates to better support Cosim/Veloce
 *  10/12/16   JM    SCGCQ01176750: Add call to oemGetGpioPinCfgPage() to
 *                   get new GPIO Pin page.
 *  09/28/16   BP    SCGCQ01041005: Updated and enabled checkImages().
 *  08/30/16   KAM   SCGCQ01171343: Removed fwInitConfigureDeviceSlotData()
 *                   and fwInitEnablePhys() as well as references to
 *                   oemGetEnablePhyAndRoutingAttributePage() and haliPostPhyEWrapTest()
 *  08/29/16   BP    SCGCQ01170352: Updated Doxygen for Atlas.
 *  06/29/16   BP    SCGCQ01043991: Removed XMEM/SasAddress calls from fwInit().
 *  06/28/16   BP    SCGCQ01040178: Added bootRecoveryCheck().
 *  06/16/16   KAM   SCGCQ01040946: Enabled rwBufferInit() call
 *  06/16/16   BP    SCGCQ01002880: Clarified MPI frame size naming.
 *  06/15/16   BP    SCGCQ01041000: Enabled OEM arbitrary register settings.
 *  06/09/16   KAM   SCGCQ01113420: Enable SES init.
 *  06/07/16   KAM   SCGCQ01110325: Remove connector info page reference.
 *  06/07/16   KAM   SCGCQ01040605: Remove port layer code
 *  06/03/16   BP    SCGCQ01040147: Updated page ID defined names.
 *  05/18/16   SS    SCGCQ01040991: Enabled manufacturing config page read/init.
 *  05/11/16   KAM   SCGCQ00896527: Enable SCSI code.
 *  05/11/16   SAN   SCGCQ01085047: Move oemLogInitialize() below pmgiSetSwitchConfig()
 *  05/11/16   BP    SCGCQ01040143: Cleaned up config page retrieval.
 *  05/09/16   JM    SCGCQ01040596: Enable ISTWI code.
 *  04/28/16   BP    SCGCQ01040999: Enabled UART config page.
 *  04/26/16   SAN   SCGCQ01065834: Re-order some init functions in fwInit()
 *  04/18/16   JM    SCGCQ00926758: Support InFrame Mux configuration. Init
 *                                  of InFrame Mux must come after pmgiInit().
 *  04/15/16   BP    SCGCQ01040175: Enabled flash logging.
 *  03/31/16   BP    SCGCQ01046333: Renamed SSPT elements to SCSI.
 *  03/28/16   BP    SCGCQ01046330: Removed port handle from SSPT call.
 *  02/20/16   SAN   SCGCQ00868570: Add support for PCIe Manager config pages
 *  02/16/16   KAM   SCGCQ01031004: Remove ENABLE_UNIT_SPECIFIC_BACKUP_RESTORE
 *                   related code as part of removing the mfg region.
 *  01/06/15   JTC   SCGCQ00897913: Enable HAL Manufacturing Page initialization.
 *  01/05/16   JTC   SCGCQ00896528: Assert when MPI thread count < requested
 *  12/21/15   JM    SCGCQ00998563: Add call to sgxinit() to initialize
 *                   SGX firmware.
 *  11/20/15   BP    SCGCQ00954322: Removed SES_ELEMENTS_MANUFACTURING_PAGE_ID.
 *  11/06/15   KAM   SCGCQ00947150: Enable the coredump feature initialization.
 *  10/06/15   SS    Updated for the Dragon apAdc hardware (SCGCQ00920009).
 *  10/07/15   SAN   SCGCQ00928550: Add API for dynamic chip configuration change
 *  09/30/15   BP    SCGCQ00926666: Added call to fwInitFlash()
 *  09/30/15   JM    SCGCQ00922916: Call to initialize LED/SGPIO/InFrameMux
 *                   is now executed.
 *  09/13/15   SAN   SCGCQ00910430: Added call to initialize PCIe Manager
 *  08/17/15   BP    SCGCQ00903158: Updated GPIO constant HALI_GPIO_MAX. Added
 *                   configuration page load to GPIO initialization.
 *  07/24/15   JTC   SCGCQ00894240: Added code for default GPIO pin initialization
 *  07/23/15   KAM   SCGCQ00891831: Update UART divisor for FPGA use
 *  06/30/15   JTC   SCGCQ00881340: Added missing PCIe configuration parameters
 *  06/22/15   MJK   SCGCQ00877440: Add MaxReqsPerInt to HALI_PCIE_CONFIG
 *  06/15/15   MJK   SCGCQ00873310: Add MPI messaging thread initialization
 *  05/12/15   MJK   SCGCQ00858158: Update to using top level PCIe
 *                   initialization function
 *  04/23/15   MJK   SCGCQ00852662: Rename FMU files and calls to HAL
 *  04/09/15   MJK   SCGCQ00845787: Added FMU initialization
 *  04/16/15   KAM   Set the UART rate to 57600 for COSIM builds which in the
 *                   Veloce co-sim environment translates to 1200 BAUD
 *                   (SCGCQ00834208)
 *  02/24/15   KAM   Initial version for Tiger based on Cub
 *
 * Description
 * ------------
 *  This file contains firmware initialization code.
 *
 *-------------------------------------------------------------------------
 */

#include "seciApi.h"
#include "haliApi.h"
#include "fwInit.h"
#include "fwTraceDebug.h"
#include "fileStructure.h"
#include "cliCore.h"
#include "cliUart.h"
#include "scsiCmdHandler.h"
#include "backplaneApi.h"
#include "mpiMessaging.h"
#include "readWriteBuffer.h"
#include "haliSgx.h"
#include "pmgApi.h"
#include "oemPlatform.h"
#include "platformVer.h"
#include "oemTraceDebug.h"
#include "smApiDefs.h"
#include "shaliSmmFwShimApi.h"
#include "smApiExt.h"

/* Optional features */
#if ( ENABLE_SES )
    #include "sesApi.h"
#endif
#if ( ENABLE_MCTP )
    #include "oobShimApi.h"
#endif
#if ( ENABLE_PTRACE )
    #include "ptraceMain.h"
#endif


/* Boot Information. */
extern HALI_INIT_BOOT_INFO gFwBootInfo;

/* Fault CLI console session */
extern PTR_CLI_SESSION_INFO gPtrFaultSessionInfo;

extern int Load$$FLASH_BASE$$Base;

/* Global structures containing
 * ECC error information and ECC test status information
 */
HALI_ECC_ERROR_TEST_INFO  gEccErrorTestInfo;
HALI_ECC_ERROR_TEST_STATUS gEccErrorTestStatus;

/* Variable for intialization thread.
 * 1. OSAL hdl for initialization thread
 * 2. Pointer to initialization thread stack
 */
static HALI_OS_HANDLE sInitializnThreadHdl = NULL;
static PU8 sPtrInitialznThreadStack = NULL;


/* Flash Initialization Table: These variables will be internally used by flash
 * module for its working. They should be either global or static.
 */
HALI_FLASH_INIT_INFO    gFlashInitInfo;
HALI_FLASH_REGION_TABLE gFlashRegionTable[FW_MAX_NUM_OF_FLASH_REGIONS];


#define TELNET_PACKETPOOL_SIZE (3072) /**< TELNET Packet memory pool size */

U32 gBootTime = 0;   /* Use to snapshot the elasped boot time */

/* Global structure for Event history buffers configuration parameters. */
HALI_EVENT_HISTORY_CFG_PAGE      gEventHistoryBufferCfgPage = {0};

/**
 * @Name:   fwInitFlash()
 *
 * @Description: This function will initialize flash device and regions.
 *
 * @param PtrBootInitInfo - Information related to bootup.
 *
 *****************************************************************************/
void fwInitFlash(PTR_HALI_INIT_BOOT_INFO PtrBootInitInfo)
{
    PTR_FLASH_TABLE ptrFlashTable;
    HALI_FLASH_STATUS flashStatus;
    U32 i;

    /* Getting the flash region table base address (located in flash) */
    ptrFlashTable = PtrBootInitInfo->PtrFlashTable;

    /* Flash Init info can be initialised either as hard coded value OR from FW
     * Header OR information passed from boot loader image. Hardcoded values are
     * used here. Region ID or maximum number of regions or offset - size can be
     * modified  here.
     */

    /* Flash base address */
    gFlashInitInfo.FlashBaseAddr = PtrBootInitInfo->FlashBaseAdd;

    /* Assigning pointer for flash table base address*/
    gFlashInitInfo.FlashRegionTablePtr = (PTR_HALI_FLASH_REGION_TABLE)(gFlashRegionTable);

    /*
     * Fill in the local RAM table with information from the flash table.
     * Keep in mind that there may be more or less entries in the table we're
     * looking at in flash than the one in local RAM.
     */
    for (i = 0; i < FW_MAX_NUM_OF_FLASH_REGIONS; i++)
    {
        gFlashInitInfo.FlashRegionTablePtr[i].RegionType = HALI_FLASH_INVALID;
    }
    gFlashInitInfo.FlashMaxRegions = MIN( ptrFlashTable->NumFlashTableEntries,
                                          FW_MAX_NUM_OF_FLASH_REGIONS );
    for (i = 0; i < gFlashInitInfo.FlashMaxRegions; i++)
    {
        gFlashInitInfo.FlashRegionTablePtr[i].RegionType   = ptrFlashTable->FlashRegionEntries[i].RegionType;
        gFlashInitInfo.FlashRegionTablePtr[i].Offset       = ptrFlashTable->FlashRegionEntries[i].RegionOffset;
        gFlashInitInfo.FlashRegionTablePtr[i].RegionLength = ptrFlashTable->FlashRegionEntries[i].RegionSize;
    }

    flashStatus = haliFlashInit(&gFlashInitInfo);

    haliAssert(flashStatus == HALI_FLASH_SUCCESS, FAULT_CODE_BUG);


    /* To remove compiler warning */
    flashStatus = flashStatus;
}


/**
 * @Name: fwInitIstwi()
 *
 * @Description: Initializes ISTWI.
 *
 * @return U32 A  value  indicating  ISTWI init status. For channels which could
 *             not  be  initialized successfully, the corresponding bit shall be
 *             set to 1. The bit patterns are defined in haliIstwi.h. The caller
 *             can  simply  check if this API returned zero, which will mean all
 *             channels were successfully initialized.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
U32 fwInitIstwi( void )
{
    U32 initStatus = 0;
    U32 setCount;
    U32 buffSize;
    HALI_ISTWI_CHANNEL channel;
    PTR_HALI_MFG_CONFIG_ISTWI ptrIstwiConfig;
    HALI_CFG_STATUS cfgStatus;
    BOOL useDefault = FALSE;
    static HALI_MFG_CONFIG_ISTWI defaultIstwiConfig = { HALI_CFG_PAGE_DEF_CHANNELS,
                                                        HALI_CFG_PAGE_DEF_SPIKE_FILTER,
                                                        HALI_CFG_PAGE_DEF_CLK_DIVIDER,
                                                        HALI_CFG_PAGE_DEF_WAIT_TIMER,
                                                        HALI_CFG_PAGE_DEF_SDA_SETUP,
                                                        HALI_CFG_PAGE_DEF_SDA_HOLD,
                                                        HALI_CFG_PAGE_DEF_SCL_HIGH,
                                                        HALI_CFG_PAGE_DEF_SCL_LOW
                                                      };

    // Get the Istwi config page
    buffSize = oemGetCfgPageSize( HALI_MFG_CONFIG_ISTWI_ID );
    /* If something went wrong with getting the Istwi config page size */
    if( buffSize < sizeof(HALI_MFG_CONFIG_ISTWI) )
    {
        /* Set size to accommodate default which is contents of one of the
         * HALI_MFG_CONFIG_ISTWI structs.
         */
        buffSize = sizeof(HALI_MFG_CONFIG_ISTWI) ;
        useDefault = TRUE;
    }
    if( useDefault )
    {
        /* Set config page to defaults */
        ptrIstwiConfig = &defaultIstwiConfig;
    }
    else
    {
        ptrIstwiConfig = haliMalloc( HALI_MEMORY_ID_IMEM, buffSize );
        /* If couldn't get the memory */
        if( ptrIstwiConfig == NULL )
        {
            /* Return all channels not initialized */
            return( HALI_CFG_PAGE_DEF_CHANNELS );
        }
        /* Go get config page contents of size equal to buffSize */
        cfgStatus = oemGetIstwiChannelConfigPage( ptrIstwiConfig, buffSize );
        /* If error occurred just set Config page to defaults */
        if( cfgStatus != HALI_CFG_SUCCESS )
        {
            /* Don't need malloc'd buffer since we are just pointing to static var*/
            haliFree( ptrIstwiConfig );
            ptrIstwiConfig = &defaultIstwiConfig;
            /* buffSize is later used to identify the index into ptrIstwiConfig
               Adjusting buffSize to avoid out-of-bounds access of ptrIstwiConfig */
            buffSize = sizeof(HALI_MFG_CONFIG_ISTWI);
        }
    }

    /*
     *  INIT All channels
     */
    for( channel = HALI_ISTWI_CHANNEL_0; channel < HALI_ISTWI_MAX_NUMBER_OF_CHANNELS; channel++ )
    {
#if FPGA
        /* Skip unsupported channels for FPGA. Channels 3,5,6,7 are unsupported.
         * The for loop only gets up to channel 4 for FPGA.
         */
        if(( channel == 3 ) || ( channel > 4 ))
        {
            continue;
        }
#endif
        haliResetIstwiHw( channel );

       /* Successful thus far, override status to show that the
        * initialized channel data was not found until that data
        * is located in the loop below. */
       cfgStatus = HALI_CFG_INIT_NOT_DONE;

        /*
         * Find the manufacturing data for this channel. There can be multiple sets
         * of ISTWI settings in the page. Default to the first group of settings if
         * this channel is not found anywhere in the page.
         */
        for( setCount = 0;
             setCount < (buffSize / sizeof(HALI_MFG_CONFIG_ISTWI));
             setCount++ )
        {
            if( ptrIstwiConfig[setCount].ChannelMask & ( 1 << channel ) )
            {
                cfgStatus = HALI_CFG_SUCCESS;
                break;
            }
        }

        /* start-of-day general ISTWI init */
        if( cfgStatus == HALI_CFG_SUCCESS  &&
            haliIstwiInit( channel, &ptrIstwiConfig[setCount].IstwiChannelPage ) == HALI_ISTWI_STATUS_SUCCESS )
        {
            /* Perform ISTWI channel initialization */
            if( haliIstwiInitChannel( channel ) != HALI_ISTWI_STATUS_SUCCESS )
            {
                initStatus |= (1 << channel);   /* set channel error bit */
            }
        }
        else
        {
            initStatus |= (1 << channel);   /* set channel error bit */
        }
    }

    /* Freeing buffer */
    if( ptrIstwiConfig != &defaultIstwiConfig )
    {
        haliFree(ptrIstwiConfig);
    }

    /* ISTWI initialized */
    haliDepSetModuleInitialized( haliDepGetHalDependencyContext(),
                                    HALI_DEP_ISWTI_ID );

    return( initStatus );
}


/**
 * @Name:   fwInitUart()
 *
 * @Description: Initializes UART.
 *
 *****************************************************************************/
void fwInitUart(void)
{
    HALI_CFG_STATUS cfgStatus;
    HALI_UART_STATUS uartStatus;
    HALI_UART_INIT_PARAM uartCnfgParam;

    /* Buffer for Tx and Rx will be allocated by OEM */
    uartCnfgParam.BufferParam.TxBufferSize = FW_INIT_UART_TX_BUF_SZ;
    uartCnfgParam.BufferParam.RxBufferSize = FW_INIT_UART_RX_BUF_SZ;

    /* Set high water mark level to 70% of RX buffer size */
    uartCnfgParam.FlowCtrlParam.RxHighWaterMarkLevel = (FW_INIT_UART_RX_BUF_SZ*70)/100;
    /* Set low water mark level to 50% of RX buffer size */
    uartCnfgParam.FlowCtrlParam.RxLowWaterMarkLevel = FW_INIT_UART_RX_BUF_SZ >> 1;
    /* TX disabled recovery timeout in seconds */
    uartCnfgParam.FlowCtrlParam.TXDisabledTimeoutSec = FW_INIT_UART_TX_RECOVERY_TIMEOUT;

    /* Allocation of UART Tx and Rx buffers */
    uartCnfgParam.BufferParam.PtrTxBuffer = haliMalloc(HALI_MEMORY_ID_IMEM,
                                                       uartCnfgParam.BufferParam.TxBufferSize);
    uartCnfgParam.BufferParam.PtrRxBuffer = haliMalloc(HALI_MEMORY_ID_IMEM,
                                                       uartCnfgParam.BufferParam.RxBufferSize);
    haliAssert(((uartCnfgParam.BufferParam.PtrTxBuffer != NULL) &&
                (uartCnfgParam.BufferParam.PtrRxBuffer != NULL)),
                FAULT_CODE_BUG);

    /* Read the UART communication parameters from the CLI MFG config page */
    cfgStatus = oemGetCliCfgPage( &(uartCnfgParam.ConfigParam),
                                  sizeof(uartCnfgParam.ConfigParam) );

    /*  If Manufacturing Configuration Parameters do not exist or
     *  if the Manufacturing Configuration Parameters are invalid,
     *  use built-in firmware defaults.
     */
    if ( ((cfgStatus != HALI_CFG_SUCCESS) && (cfgStatus != HALI_CFG_OVERFLOW)) ||
         (uartCnfgParam.ConfigParam.BaudRate <= HALI_UART_BAUD_MIN)            ||
         (uartCnfgParam.ConfigParam.BaudRate >= HALI_UART_BAUD_MAX)            ||
         (uartCnfgParam.ConfigParam.DataBits <= HALI_UART_DATA_BITS_MIN)       ||
         (uartCnfgParam.ConfigParam.DataBits >= HALI_UART_DATA_BITS_MAX)       ||
         (uartCnfgParam.ConfigParam.Parity <= HALI_UART_PARITY_MIN)            ||
         (uartCnfgParam.ConfigParam.Parity >= HALI_UART_PARITY_MAX)            ||
         (uartCnfgParam.ConfigParam.StopBits <= HALI_UART_STOP_BITS_MIN)       ||
         (uartCnfgParam.ConfigParam.StopBits >= HALI_UART_STOP_BITS_MAX)       ||
         (uartCnfgParam.ConfigParam.FlowControl >= HALI_UART_FLOW_CONTROL_MAX) )
    {
        uartCnfgParam.ConfigParam.BaudRate    = HALI_UART_BAUD_38400;
        uartCnfgParam.ConfigParam.DataBits    = HALI_UART_DATA_BITS_8;
        uartCnfgParam.ConfigParam.Parity      = HALI_UART_PARITY_NONE;
        uartCnfgParam.ConfigParam.StopBits    = HALI_UART_STOP_BITS_1;
        uartCnfgParam.ConfigParam.FlowControl = HALI_UART_FLOW_CONTROL_DISABLED;
    }

    /* Baud rate overrides for testing purposes (co-sim and FPGA) */
#if COSIM
    uartCnfgParam.ConfigParam.BaudRate = HALI_UART_BAUD_1200;
#elif FPGA
    uartCnfgParam.ConfigParam.BaudRate = HALI_UART_BAUD_38400;
#endif

    /* For starting Tx and Rx operations
     * Assume this by default. If user wants special control, there are
     * specific functions to control the behavior.
     */
    uartCnfgParam.XferParam = ((HALI_UART_XFER)(HALI_UART_TX | HALI_UART_RX));

    /* Start SIO services */
    uartStatus = haliUartInit(&uartCnfgParam);
    haliAssert(HALI_UART_API_SUCCESS(uartStatus), FAULT_CODE_BUG);

    /* To remove compiler warnings */
    uartStatus = uartStatus;
}


/**
 * @Name:   fwInitLeds()
 *
 * @Description: Initializes LED hardware block.
 *
 *****************************************************************************/
void fwInitLeds(void)
/* Get info from config pages or oem and init LED/LED-GPIO/SPGIO hardware. */
{
    HALI_CFG_STATUS             cfgStatus;
    HALI_LED_STATUS             status = HALI_LED_SUCCESS;
    U32                         buffSize;
    PTR_HALI_LED_CFG_PAGE       ptrLedCfg;

    buffSize = oemGetCfgPageSize(HALI_LED_PAGE_ID );
    ptrLedCfg = haliMalloc( HALI_MEMORY_ID_IMEM, buffSize );
    cfgStatus = oemGetLedCfgPage( ptrLedCfg, buffSize );

    /* If LED config page was read successfully then initialize LED hardware */
    if( cfgStatus == HALI_CFG_SUCCESS  ||  cfgStatus == HALI_CFG_OVERFLOW )
    {
        // Set switch LED configuration
        status = haliLedInit(ptrLedCfg, buffSize);
    }

    // Verify success
    haliAssert( (status == HALI_LED_SUCCESS), FAULT_CODE_BUG );

    // Release the buffer allocated earlier
    if (ptrLedCfg != NULL)
    {
        haliFree( ptrLedCfg );
    }
}


/**
 * @Name:   fwInitArbitraryRegSettings()
 *
 * @Description: This is an independent function which can be called from
 *               anywhere in the fwInitThread() function.
 *               The Config Page stores the memory-mapped address
 *               of the register, the value to be stored, the width of value
 *               and the operation to be performed while storing the value.
 *               If the config page is present, the given value of given width
 *               is stored in the given address. While storing the value,
 *               specific bitwise operation is performed as mentioned
 *               in the Config Page
 *
 *****************************************************************************/
void fwInitArbitraryRegSettings( void )
{
    U32                                numOfArbitraryRegSets;
    HALI_CFG_STATUS                    status;
    PTR_HALI_CFG_USER_PAGE             ptrReadBuf =  NULL;
    PTR_HALI_MFG_CONFIG_ARBITRARY_REGS ptrArbitraryRegs;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG   offsetRdFlag = {0};
    HALI_CFG_PAGE_VISIBLE_HEADER       visibleHdr = {0};

    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR;

    status = haliCfgReadBuffered(HALI_CFG_ANY_REGION,
                                 HALI_MFG_CONFIG_ARBITRARY_REG_SETTINGS_ID,
                                 offsetRdFlag,
                                 (PU8)&visibleHdr,
                                 sizeof(HALI_CFG_PAGE_VISIBLE_HEADER),
                                 NULL);

    if( (status == HALI_CFG_SUCCESS) || (status == HALI_CFG_OVERFLOW) )
    {
        ptrReadBuf = haliMalloc( HALI_MEMORY_ID_IMEM, visibleHdr.PageLength );

        if( ptrReadBuf != NULL )
        {
            status = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                          HALI_MFG_CONFIG_ARBITRARY_REG_SETTINGS_ID,
                                          offsetRdFlag,
                                          (PU8)ptrReadBuf,
                                          visibleHdr.PageLength,
                                          NULL);
        }
    }

    if( (status == HALI_CFG_SUCCESS) && (ptrReadBuf != NULL) )
    {
        /* Get the pointer to the structure for Arbitrary register settings */
        ptrArbitraryRegs = (PTR_HALI_MFG_CONFIG_ARBITRARY_REGS)&(ptrReadBuf->PageData[0]);

        /* Calculate number of sets of Arbitrary Register Settings
         * present in the config page
         */
        numOfArbitraryRegSets = ( ptrReadBuf->VisibleHdr.PageLength -
                                 sizeof(ptrReadBuf->VisibleHdr) ) /
                                     sizeof(HALI_MFG_CONFIG_ARBITRARY_REGS);

        /* Perform the operations mentioned in the data structure */
        oemArbitraryRegSettings( ptrArbitraryRegs, numOfArbitraryRegSets );
    }
    else
    {
        /* Give the OEM a chance to override the register settings when
         * a config page doesn't exist. The function has checks in place
         * to use alternate OEM code when a null pointer or zero settings
         * are passed in. */
        oemArbitraryRegSettings(NULL, 0);
    }

    /* Freeing config page buffer */
    if( ptrReadBuf != NULL )
    {
        free(ptrReadBuf);
    }

}


/**
 * @Name: checkImages()
 *
 * @Description: Checks firmware images in all regions, validating the header,
 *               size, checksums, and related parameters such as signatures. All
 *               findings are logged.
 *               Because these are low-priority activites, intermediate sleeps
 *               are introduced to avoid hogging the CPU.
 *               Originally added as part of SCGCQ00076741.
 *
 ******************************************************************************/
static void checkImages( void )
{
/* This code works on Veloce/Cosim, but takes too long. Decision is to comment out */
#if !COSIM
    HALI_LOG_ENTRY_STRING logString;
    S8 logClass;
    char logMsg[ HALI_LOG_ENTRY_STRING_ARG_LEN ]; /* max 40 bytes can be logged */
    HALI_FLASH_REGION_TYPE region;
    PTR_FW_HEADER ptrFirmwareHeader;
    HALI_FLASH_STATUS validateStatus;

    /* Check each region's firmware image validity */
    for( region = HALI_FLASH_SBR_BOOTLOADER_1;
         region <= HALI_FLASH_FIRMWARE_COPY_2;
         region++ )
    {
        logClass = HALI_LOG_CLASS_DEBUG; /* Initialize to lowest possible class */

        switch( region )
        {
            case HALI_FLASH_SBR_BOOTLOADER_1:
                strcpy( logMsg, "BOOT 1: " );
                break;
            case HALI_FLASH_SBR_BOOTLOADER_2:
                strcpy( logMsg, "BOOT 2: " );
                break;
            case HALI_FLASH_FIRMWARE_COPY_1:
                strcpy( logMsg, "FW COPY 1: " );
                break;
            case HALI_FLASH_FIRMWARE_COPY_2:
                strcpy( logMsg, "FW COPY 2: " );
                break;
            default:
                /* This case should never occur. If it does, it likely indicates
                 * the region #defines have changed. */
                strcpy( logMsg, "BAD REGION: " );
                logClass = MAX(HALI_LOG_CLASS_CRITICAL, logClass);
                break;
        }

        if( region == HALI_FLASH_SBR_BOOTLOADER_1  ||
            region == HALI_FLASH_SBR_BOOTLOADER_2 )
        {
            validateStatus = haliValidateFirmwareSbr( region );
        }
        else if( region == HALI_FLASH_FIRMWARE_COPY_1  ||
                 region == HALI_FLASH_FIRMWARE_COPY_2 )
        {
            /* Get base address of firmware image */
            ptrFirmwareHeader = (PTR_FW_HEADER)haliFlashGetRegionAddress( region );
            if( HALI_FLASH_INVALID_REGION_ADDRESS == (U32)ptrFirmwareHeader )
            {
                /* This falls in the same category as an invalid firmware header,
                 * which is also reported as an invalid base address */
                validateStatus = HALI_FLASH_INVALID_FW_HEADER;
            }
            else
            {
                U32 regionSize;

                haliOsThreadSleep( 2 );  /* Sleep to avoid CPU hogging */

                /* Validate image header, length, and checksum */
                regionSize = haliFlashGetRegionSize(region);
                validateStatus = haliValidateFirmwareRegion((PU32)ptrFirmwareHeader, regionSize, (PU32)ptrFirmwareHeader);
            }
        }
        else
        {
            /* The region value wasn't one of the expected types */
            validateStatus = HALI_FLASH_INVALID_REGION_TYPE;
        }

        haliOsThreadSleep( 2 );  /* Sleep to avoid CPU hogging */

        /* The failure cases appear roughly in the same order in which they
         * are checked. (E.g., the header check takes precedence over the
         * checksum validation.) */
        switch( validateStatus )
        {
            case HALI_FLASH_SUCCESS:
                strcat( logMsg, "Image OK" );
                logClass = MAX(HALI_LOG_CLASS_PROGRESS, logClass);
                break;
            case HALI_FLASH_INVALID_REGION_TYPE:
                /* Variable 'region' didn't match a known type. This
                 * indicates a code error. */
                strcat( logMsg, "Unexpected region type" );
                logClass = MAX(HALI_LOG_CLASS_CRITICAL, logClass);
                break;
            case HALI_FLASH_INVALID_FW_HEADER:
                /* Firmware image not present in region */
                strcat( logMsg, "Invalid header/address" );
                logClass = MAX(HALI_LOG_CLASS_INFO, logClass);
                break;
            case HALI_FLASH_INVALID_LENGTH:
                /* Firmware image length exceeds region size. This is treated
                 * the same as a corrupted image */
                strcat( logMsg, "Image length exceeds limit" );
                logClass = MAX(HALI_LOG_CLASS_CRITICAL, logClass);
                break;
            case HALI_FLASH_INVALID_REGION_LENGTH:
                /* Flash table entries overlap. */
                strcat( logMsg, "Flash table entries overlap" );
                logClass = MAX(HALI_LOG_CLASS_CRITICAL, logClass);
                break;
            case HALI_FLASH_INVALID_IMG_CHECKSUM:
                /* An invalid checksum indicates a corrupted image */
                strcat( logMsg, "Checksum incorrect" );
                logClass = MAX(HALI_LOG_CLASS_CRITICAL, logClass);
                break;
            case HALI_FLASH_INVALID_FW_MFG:
                strcat( logMsg, "Missing Mfg Cfg subimage" );
                logClass = MAX(HALI_LOG_CLASS_CRITICAL, logClass);
                break;
            case HALI_FLASH_INVALID_FW_SBR:
                strcat( logMsg, "Missing SBR subimage" );
                logClass = MAX(HALI_LOG_CLASS_CRITICAL, logClass);
                break;
            case HALI_FLASH_INVALID_FT_VERSION:
                strcat( logMsg, "Flash table version is invalid" );
                logClass = MAX(HALI_LOG_CLASS_CRITICAL, logClass);
                break;
            case HALI_FLASH_INVALID_FT_CHECKSUM:
                strcat( logMsg, "Flash table checksum validation failed" );
                logClass = MAX(HALI_LOG_CLASS_CRITICAL, logClass);
                break;
            case HALI_FLASH_INVALID_FT_REG_LENGTH:
                strcat( logMsg, "Flash table regions overlap" );
                logClass = MAX(HALI_LOG_CLASS_CRITICAL, logClass);
                break;
            default:
                /* No other errors should occur because the switch statement
                 * covers all cases. If one does, we call it an unexpected error. */
                strcat( logMsg, "Unexpected error" );
                logClass = MAX(HALI_LOG_CLASS_WARNING, logClass);
                break;
        }

        /* Sleep to avoid CPU hogging */
        haliOsThreadSleep( 2 );

        if( haliLogCreateStringLogEntry(
                &logString,
                HALI_LOG_LOCALE_GENERAL,
                logClass,
                logMsg ) == TRUE )
        {
            haliLogAddEntry( &logString );
        }

        /* Sleep to avoid CPU hogging */
        haliOsThreadSleep( 2 );
    } /* End for(region) */
#endif // #if !COSIM
}

#if (!RAMDEBUG)  /* For RAM debug, there is no SMM present */
/**
 * @Name:   populateSmmInitParamSbr()
 *
 * @Description: This function locates a valid SBR and signature image in the
 *               flash and populates it to a buffer which is later sent to SMM.
 *
 * @param[out] PtrPtrSbrInitParam - A valid pointer to pointer to Structure
 *                                  @ref SMMI_INIT_PARAM_SBR
 *
 *****************************************************************************/
static void populateSmmInitParamSbr(
                PTR_SMMI_INIT_PARAM_SBR *PtrPtrSbrInitParam
                )
{
    PTR_SMMI_INIT_PARAM_SBR ptrSbrInitParam = NULL;
    PTR_SBR_HEADER          ptrSbrHeader;
    PTR_CHAINED_HEADER      ptrSigHeader;
    HALI_LOG_ENTRY_STRING   logStr;
    char                    logMsg[HALI_LOG_ENTRY_STRING_ARG_LEN] = {0};
    BOOL                    logEntry = FALSE;

    do
    {
        /* Get flash address of active SBR */
        ptrSbrHeader = seciBootGetActiveSbrHeader();
        if( ptrSbrHeader == NULL )
        {
            break;
        }

        /* Allocate memory, only if a valid SBR was loaded by HW */
        ptrSbrInitParam = (PTR_SMMI_INIT_PARAM_SBR)calloc(1, sizeof(SMMI_INIT_PARAM_SBR));
        if( ptrSbrInitParam == NULL )
        {
            strcpy( logMsg, "Malloc failed for SBRSmmInitParam SBR" );
            logEntry = TRUE;
            break;
        }

        /* Get the SBR size */
        seciBootGetSbrEndLocation(ptrSbrHeader, NULL, &ptrSbrInitParam->SbrImgSize);
        if( ptrSbrInitParam->SbrImgSize == 0 )
        {
            strcpy( logMsg, "SBR Img size is invalid" );
            logEntry = TRUE;
            break;
        }

        /* To avoid multiple access to flash, allocate buffer to read SBR
         * in OCM and the same copy is sent to SMM.
         */
        ptrSbrInitParam->PtrSbrImg = (PU32)malloc(ptrSbrInitParam->SbrImgSize);
        if( ptrSbrInitParam->PtrSbrImg == NULL )
        {
            strcpy( logMsg, "Malloc failed for SmmInitParam SBR Img" );
            logEntry = TRUE;
            break;
        }

        /* Copy the SBR data to allocated buffer */
        memcpy(ptrSbrInitParam->PtrSbrImg, ptrSbrHeader, ptrSbrInitParam->SbrImgSize);

        /* Authenticate the SBR */
        if( haliRegsAccessSecBootIsEnabled() == TRUE )
        {
            /* Point to the signature location and check if sign block exists */
            ptrSigHeader = (PTR_CHAINED_HEADER) ((U32) ptrSbrHeader + ptrSbrInitParam->SbrImgSize);
            if( (ptrSigHeader->ChainedHeaderId.HeaderType == HEADER_TYPE_LSI) &&
                (ptrSigHeader->ImageIdentifier.ImageType == CONCAT_IMAGE_TYPE_SIGNATURE) )
            {
                ptrSbrInitParam->SigImgSize = ptrSigHeader->ImageSize;

                /* To avoid multiple access to flash, allocate buffer to read signature
                 * image in OCM and the same copy is sent to SMM.
                 */
                ptrSbrInitParam->PtrSigImg = (PU32)malloc(ptrSbrInitParam->SigImgSize);
                if( ptrSbrInitParam->PtrSigImg == NULL )
                {
                    strcpy( logMsg, "Malloc failed for SmmInitParam Sig Img" );
                    logEntry = TRUE;
                    break;
                }

                /* Copy the signature image to allocated buffer */
                memcpy(ptrSbrInitParam->PtrSigImg, ptrSigHeader, ptrSbrInitParam->SigImgSize);
            }
        }
    } while( FALSE );

    /* Log entries for failure cases */
    if( logEntry == TRUE )
    {
        if( haliLogCreateStringLogEntry(
                    &logStr,
                    HALI_LOG_LOCALE_CONFIG,
                    HALI_LOG_CLASS_CRITICAL,
                    logMsg ) == TRUE )
        {
            haliLogAddEntry(&logStr);
        }
    }

    if( ptrSbrInitParam )
    {
        *PtrPtrSbrInitParam = ptrSbrInitParam;
    }
}


/**
 * @Name:   populateSmmInitParam()
 *
 * @Description: This function populates Ptr to @ref SMMI_INIT_PARAM
 *
 * @param PtrSmmInitParam - Ptr to @ref SMMI_INIT_PARAM
 *
 *****************************************************************************/
static void populateSmmInitParam(PTR_SMMI_INIT_PARAM PtrSmmInitParam)
{
    populateSmmInitParamSbr(&PtrSmmInitParam->PtrSbrInitParam);
}


/**
 * @Name:   releaseSmmInitParam()
 *
 * @Description: This function release the memory allocated to hold data for
 *               SMM Initialization parameters.
 *
 * @param[in] SmmInitParams - Structure to hold the SBR and signature image
 *
 *****************************************************************************/
static void releaseSmmInitParam(SMMI_INIT_PARAM SmmInitParams)
{
    /* Free memory, if allocated */
    if( SmmInitParams.PtrSbrInitParam != NULL )
    {
        if( SmmInitParams.PtrSbrInitParam->PtrSbrImg )
        {
            free(SmmInitParams.PtrSbrInitParam->PtrSbrImg);
        }

        if( SmmInitParams.PtrSbrInitParam->PtrSigImg )
        {
            free(SmmInitParams.PtrSbrInitParam->PtrSigImg);
        }

        free(SmmInitParams.PtrSbrInitParam);
    }
}


/**
 * @Name:   smmFWInitialize()
 *
 * @Description: This function performs the start of day initialization required
 *               to process the SMM requests and responses in the main firmware
 *
 *****************************************************************************/
void smmFWInitialize(void)
{
    SHALI_SMMFW_STATUS      status;
    SMMI_INIT_PARAM         smmInitParams = {0};
    HALI_LOG_ENTRY_STRING   logStr;
    char                    logMsg[HALI_LOG_ENTRY_STRING_ARG_LEN];

    /* Populate SMM Init params */
    populateSmmInitParam(&smmInitParams);

    /* Allocate/Initialize FW side resources to complete SMM initialization */
    status = shaliSmmFwSmmInitialize(&smmInitParams);

    /* Log entry for failure cases */
    if( status != SHALI_SMMFW_STATUS_SUCCESS )
    {
        sprintf(logMsg, "SMM FW Init failed sts=0x%x", status);
        if( haliLogCreateStringLogEntry(
                    &logStr,
                    HALI_LOG_LOCALE_CONFIG,
                    HALI_LOG_CLASS_CRITICAL,
                    logMsg ) == TRUE )
        {
            haliLogAddEntry(&logStr);
        }
    }

    /* Release memory for SMM Init params */
    releaseSmmInitParam(smmInitParams);
}
#endif /* RAMDEBUG */


/**
 * @Name:   fwInitThread()
 *
 * @Description:  Entry function for the firmware intiailization thread. This
 *                thread will perform fw initialization & will exit. After exi-
 *                ting it will reach state of HALI_OS_THREAD_STATE_COMPLETED and
 *                in this state resource occupied by the thread like stack etc
 *                can be freed.
 *
 * @param ThreadParam - Ptr to Structure(HALI_INIT_BOOT_INFO) containing Boot
 *                      info.
 *
 *****************************************************************************/
void fwInitThread(U32 ThreadParam)
{
    HALI_MFG_CONFIG_HEALTH      healthConfig;
    FW_VERSION                  activeFwVer = { 0 };
    U16                         verTraceString;
    FW_VERSION                  verInfo = {0};
    HALI_CCR_SBR_IMG_SEL        imgSel;
    HALI_UNIQUE_SILICON_ID      siliconID;

    U32                         oldPriority;
    HALI_LOG_ENTRY_BOOT_CAUSE   logBootCause;
    HALI_CFG_STATUS             cfgStatus;
    PTR_SCSI_EXTND_CMD_HLR_CB   ptrSESCallBack = NULL;
    HALI_MFG_CONFIG_MFG_INFO    mfgConfigInfo;
#if 0 //KAM
    PTR_HALI_INIT_BOOT_INFO                      ptrBootInitInfo;
    HALI_MFG_CONFIG_ELI                          cfgEnclLogicalId;
    U64 systemClock;
    HALI_SYSCLOCK_STATUS systemClockStatus = HALI_SYSCLOCK_NOT_IMPLEMENTED;
#endif //KAM
#if !(RAMDEBUG || COSIM)
    HALI_LOG_ENTRY_STRING             logString;
    char                              logMsg[ HALI_LOG_ENTRY_STRING_ARG_LEN ] = {0};
    DBG_PORT_CFG_STATUS               dbgPortCfgSts;
    SEC_STATUS                        secProvisionSts;
    BOOL                              isSvnUpdated;
    HALI_FLASH_STATUS                 flashStatus;
    HALI_FLASH_REGION_TYPE            srcRegId, destRegId;
    PTR_FWSTATUS_IMAGE                ptrFwImageStatus1, ptrFwImageStatus2;
#endif
    U32                               diagBufferSize;

    /* Set execution context value to main firmware. This indicates that we are
     * out of the initialization phase and ThreadX has started running
     * NOTE: This should be the first line to execute after entering fwInit thread
     * Do not place any code above this.
     */
    gFwBootInfo.ExecutionContext = HALI_EXECUTION_CONTEXT_MAIN_FIRMWARE;

    /* Initialize and configure SPI devices */
    haliSpiDeviceInitialize();

    cfgStatus = oemGetHealthCfgPage( &healthConfig, sizeof(healthConfig) );
    if ( cfgStatus != HALI_CFG_SUCCESS )
    {
        /* Cannot proceed without health cfg page */
        fwFault( FAULT_HAL_CFG_INCONSISTENCY );
    }

    /*
     * Configure UART subsystem.
     *
     * The platform specific choice of UART communication parameters and
     * buffer allocations are made in this function.
     *
     * After this function, UART API is usable. Also, stdio function like
     * printf() and scanf() can be used after this API.
     */
    fwInitUart();

#if (!RAMDEBUG && DEBUG && COSIM)
    /* Visual check-point for FW image bootstrap completion from flash */
    printf("Main firmware initializing ...\n\r");
#endif

    /* Initialize CLI core */
    cliCoreInit();

    /* Create CLI fault console session */
    gPtrFaultSessionInfo = cliFwFaultConsoleInit();

    /*
     * Initialize the trace buffer.
     *
     * After this point, the trace buffer can be used by OEM or HAL code.
     */
    oemTraceInitialize( &healthConfig,
                         DIAG_BUFF_THREAD_PRIORITY,
                         DIAG_BUFF_THREAD_PREEMPT_THRESH );

    /* Populate FW version */
    oemGetPlatformActiveFwVersion( &activeFwVer );

    /* Display Compiler version */
    verTraceString = FW_TRACE_STR_DISPLAY_TOOL_VER_UNKNOWN;
    if (COMPILER_VENDOR == COMPILER_VENDOR_ARM)
    {
        verTraceString = FW_TRACE_STR_DISPLAY_TOOL_VER_ARM;
    }
    else if (COMPILER_VENDOR == COMPILER_VENDOR_GNU)
    {
        verTraceString = FW_TRACE_STR_DISPLAY_TOOL_VER_GNU;
    }

    FW_TRACE3_MACRO( HALI_TRACE_SEVERITY_INFO,
                     verTraceString,
                     FW_TRACE_MASK_GENERAL,
                     COMPILER_VERSION_MAJOR,
                     COMPILER_VERSION_MINOR,
                     COMPILER_VERSION_BUILD
                   );

    /* Display chip secure mode */
    FW_TRACE1_MACRO( HALI_TRACE_SEVERITY_INFO,
                     FW_TRACE_STR_DISPLAY_CHIP_SECURE_MODE,
                     FW_TRACE_MASK_GENERAL,
                     (haliRegsAccessSecBootIsEnabled() == TRUE) ? 'Y' : 'N' );

    /* Display current image selection if differs from recommended value:
       Default FW recommended value of MODE_SEL[4:1] = 1000b (8) for SBR 0->1 */
    imgSel = haliRegsAccessGetImgSel();

    if (imgSel != HAL_CCR_SBR_IMG_SEL_0_1)
    {
        FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_INFO,
                        FW_TRACE_STR_IMG_SEL_NOT_RECOMMEND,
                        FW_TRACE_MASK_GENERAL,
                        ((U32)(imgSel >> 3) & 0x1),
                        ((U32)(imgSel >> 2) & 0x1),
                        ((U32)(imgSel >> 1) & 0x1),
                        ((U32)(imgSel >> 0) & 0x1)
                        );
    }

    /* Display FW revision */
    FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_INFO,
                     FW_TRACE_STR_DISPLAY_FW_REVISION,
                     FW_TRACE_MASK_GENERAL,
                     activeFwVer.Struct.Major, activeFwVer.Struct.Minor,
                     activeFwVer.Struct.Unit, activeFwVer.Struct.Dev );

    /* Display SPI revision */
    haliGetSpiLibRevision( &verInfo );
    FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_INFO,
                     FW_TRACE_STR_DISPLAY_SPI_REVISION,
                     FW_TRACE_MASK_GENERAL,
                     verInfo.Struct.Major, verInfo.Struct.Minor,
                     verInfo.Struct.Unit, verInfo.Struct.Dev );

    /* Display SES library Revision information */
    oemGetPlatformSesVersion( &verInfo );
    if (verInfo.Word != 0)
    {
        FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_INFO,
                         FW_TRACE_STR_DISPLAY_SES_REVISION,
                         FW_TRACE_MASK_GENERAL,
                         verInfo.Struct.Major, verInfo.Struct.Minor,
                         verInfo.Struct.Unit, verInfo.Struct.Dev );
    }
    else
    {
        FW_TRACE0_MACRO( HALI_TRACE_SEVERITY_INFO,
                         FW_TRACE_STR_DISPLAY_SES_REVISION_NA,
                         FW_TRACE_MASK_GENERAL );
    }

    /* Read and display Manufacturing Revision */
    {
        HALI_CFG_PAGE_RD_OFFSET_AND_FLAG    offsetRdFlag = {0};
        HALI_MFG_CONFIG_VERSION_INFORMATION mfgConfigVersionInfo;

        /* Read data from mfg region */
        offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
        if (haliCfgReadBuffered( HALI_CFG_MFG_REGION,
                                 HALI_MFG_CONFIG_MFG_IMG_VER_ID,
                                 offsetRdFlag,
                                 (PU8)&mfgConfigVersionInfo,
                                 sizeof(HALI_MFG_CONFIG_VERSION_INFORMATION),
                                 NULL ) == HALI_CFG_SUCCESS )
        {
            FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_INFO,
                             FW_TRACE_STR_DISPLAY_MFG_REVISION,
                             FW_TRACE_MASK_GENERAL,
                             mfgConfigVersionInfo.MfgPageVersionId.u.Bytes.MpMajor,
                             mfgConfigVersionInfo.MfgPageVersionId.u.Bytes.MpMinor,
                             mfgConfigVersionInfo.MfgPageVersionId.u.Bytes.Pmajor,
                             mfgConfigVersionInfo.MfgPageVersionId.u.Bytes.Pminor );
        }
    }

    /* Initalize the history buffer */
    cfgStatus = eventHistoryBufferConfigRead();
    haliHistoryBufferInit(cfgStatus);

    /* Display SBR Revision information */
    FW_TRACE1_MACRO( HALI_TRACE_SEVERITY_INFO,
                     FW_TRACE_STR_DISPLAY_SBR_REVISION,
                     FW_TRACE_MASK_GENERAL,
                     haliRegsAccessGetSbrVersionId() );

    /* Trace Unique 72-bit Silicon Identification */
    haliRegsAccessGetSiliconID(&siliconID);
    FW_TRACE3_MACRO( HALI_TRACE_SEVERITY_INFO,
                     FW_TRACE_STR_DISPLAY_CHIP_UNIQUE_ID,
                     FW_TRACE_MASK_GENERAL,
                     siliconID.SiliconIdComponent_Byte8,
                     siliconID.SiliconIdComponent_DW1,
                     siliconID.SiliconIdComponent_DW0);

    /* To add trace for SPI devices since trace system not initialized earlier */
    spiDeviceTracePrint();

    /* Initialize workarounds before the PCIe block initialization */
    haliWorkaroundsInit();

    /*
     * Initialize the GPIO pin configurations at the top level CCR registers.
     * NOTE: The GPIO configuration is placed early in the initialization in
     * case the GPIOs are needed early, for such things as chip config decisions.
     */
    {
        U32                        buffSize;
        HALI_GPIO_STATUS           status = HALI_GPIO_SUCCESS;
        HALI_CFG_STATUS            cfgStatus;
        PTR_HALI_GPIO_PIN_CFG_PAGE ptrGpioPinConfig;

        buffSize = oemGetCfgPageSize( HALI_MFG_CONFIG_GPIO_PIN_ID );
        ptrGpioPinConfig = haliMalloc( HALI_MEMORY_ID_IMEM, buffSize );
        cfgStatus = oemGetGpioPinCfgPage( ptrGpioPinConfig, buffSize );
        if ( cfgStatus == HALI_CFG_SUCCESS )
        {
            // Set switch configuration
            status = haliGpioPinInit(ptrGpioPinConfig);
        }

        // Verify success
        haliAssert( (status == HALI_GPIO_SUCCESS), FAULT_CODE_BUG );

        // Release the buffer allocated earlier
        if (ptrGpioPinConfig != NULL)
        {
            haliFree( ptrGpioPinConfig );
        }
    }

    /* Initialize GPIO module */
    {
        HALI_MFG_CONFIG_GPIO gpioCfgPage = {0};
        oemGetGpioCfgPage( &gpioCfgPage, sizeof(gpioCfgPage) );
        haliGpioInit( &gpioCfgPage );
    }

    /* Initialize the logs.
     * After this point, logs can be added by OEM or HAL code.
     */
    oemLogInitialize(&healthConfig);

#if (!RAMDEBUG) /* For ramdebug, there is no SMM to initialize */
    /* Initialize SMM communication early */
    /* NOTE: Firmware should not be performing any secure tasks before this. */
    smmFWInitialize();
#endif /* RAMDEBUG */

    /* Initialize and setup Task Scheduler framework */
    haliTaskSchedulerInitialize();

    /* Initialize callback function for backplane info core dump */
    haliCoreDumpBuildBplaneInfoCallback(NULL);

    /* Initialize callback function for OOB info core dump */
    haliCoreDumpBuildOOBInfoCallback(NULL);

    /* Skip initializing backplane module if we are in recovery mode
     * to speed-up the recovery procedure
     */
    if( gFwBootInfo.FwRecoveryMode == FALSE )
    {
        /*
         *  Initialization of ISTWI
         *
         *  NOTE:   The  following  API  returns  a status using which the caller
         *  can determine which all ISTWI channels were initialized successfully.
         *  As of now, we are ignoring the status here.
         */
        fwInitIstwi();

        /*
         * BP Probe (bplaneiPrepareBackplane API) must occur before
         * PMG performs switch initialization (pmgiSetSwitchConfig API).
         * This will allow BP to override the port configuration
         * (Lane width, PCIe chassis slot number etc) from Manufacturing(XML)
         * before PMG can effect the new configuration by resetting PEX stations.
         */

        /* BP probe depends on Log and ISTWI modules be initialized */
        bplaneiPrepareBackplane();
    }

    /*
     *  Set the PCIe switch mode & other configuration options.
     *  NOTE: This call _MUST_ be placed before any other chip-specific
     *  initialization. The mode change will result in a reset of various
     *  internal chip modules, reverting the values back to default. Any
     *  chip initialization prior to this call could then be lost.
     *  The function makes use of trace logging feature, which, therefore,
     *  should be initialized first.
     */
    {
        U32                         buffSize;
        PMG_STATUS                  pmgStatus;
        PTR_PMG_CFG_PAGE_GLOBAL_OPT ptrPmgGblOpt;
        HALI_CFG_STATUS             cfgStatus;

        // Get the PCIe Manager switch config & global options
        buffSize = oemGetCfgPageSize( HALI_MFG_CONFIG_PMG_GLOBAL_OPT_ID );
        ptrPmgGblOpt = haliMalloc( HALI_MEMORY_ID_IMEM, buffSize );
        cfgStatus = oemGetPcieMgrGlobalOptCfgPage( ptrPmgGblOpt, buffSize );
        if ( cfgStatus == HALI_CFG_SUCCESS )
        {
            // Set switch configuration
            pmgStatus = pmgiSetSwitchConfig( ptrPmgGblOpt, buffSize );
        }
        else
        {
            /* No page data was loaded to set in switch configuration,
             * so we pass a NULL, which it will handle and trace
             * appropriately, while configuring the rest. */
            pmgStatus = pmgiSetSwitchConfig( NULL, 0 );
        }

        // Verify success
        haliAssert( (pmgStatus == PMG_STATUS_SUCCESS), FAULT_CODE_BUG );

        // Release the buffer allocated earlier
        if (ptrPmgGblOpt != NULL)
        {
            haliFree( ptrPmgGblOpt );
        }
    }

#if !(RAMDEBUG || COSIM)
    /*
     * Check for boot recovery mode, which occurs if the firmware has been
     * loaded without the bootloader in an effort to recover/reprogram
     * the device externally. Successful recovery mode results in a CPU
     * reset rather than returning from the function.
     */
    bootRecoveryCheck();

    /*
     * Check the secure version number to decide whether OTP update for security version number
     * is needed here when secure boot is enabled.
     */
    isSvnUpdated = fwSecVerUpdate();

#if 0 //KAM

    /* Get pointers to necessary pages present in flash */
    cfgStatus = oemGetEnclosureLogicalIdConfigPage( &cfgEnclLogicalId,
                                                   sizeof(cfgEnclLogicalId) );
    /* TODO: Check cfgStatus for success */

    /* To be used for OEM specific higher level POST */
    /* Boot information is passed to thread as initialization parameter */
    ptrBootInitInfo = (PTR_HALI_INIT_BOOT_INFO)ThreadParam;

    /*
     * Initialize any RTC clock and seed the firmware system clock with it
     */
    systemClockStatus = oemGetSystemClock( &systemClock );
    if( systemClockStatus == HALI_SYSCLOCK_SUCCESS )
    {
        haliOsSetSystemClock(systemClock, TRUE);
    }

#endif //KAM

#endif // #if !(RAMDEBUG || COSIM)
    cfgStatus = oemGetManufacturingInfoPage( &mfgConfigInfo, sizeof(mfgConfigInfo) );

    if ( cfgStatus == HALI_CFG_SUCCESS )
    {
        /*
         * This function will cache the Manufacturing information like vendor ID,
         * product ID, product revision, etc.
         *
         * It is necessary that this function is called before enabling the phys.
         */
        haliInitCfgManufacturingInfo( &mfgConfigInfo );
    }

    if ( CCR_SBR_POST_MEM_TEST_IS_ENABLED )
    {
        /*
         * Power On Self test.
         *
         * OEM can choose to perform higher level POST at this level.
         *
         * NOTE: This function call is positioned as to occur before
         *       PCIe initialization and after ISTWI initialization.
         */
        fwInitPostStart(&gFwBootInfo);

        /**************************************************************************
        *  At this point in time, all the communication interfaces have
        *  been initialized and are ready for use,
        *
        *  Platform FW specific tasks can be spawned at this point in
        *  time. However, it's also possible to spawn tasks as early as
        *  at the beginning of this function.
        **************************************************************************/

        /* OEM callback for post-initialization work */
        oemPostInit();
    }

    /* Initialize the PCIe hardware including allocating memory for receive
     * and transmit queues as well as populating the appropriate hardware queues
     * with those elements.  It will create OS queues and the associated hardware
     * mutexes for SysDMA as well as generate the OS queue for the requests,
     * and will start threads for handling requests for the appropriate subsystems.
     * It will also configure interrupt service routines for interrupts, and various
     * errors.  Finally it will initialize all sub blocks within the top level PCIe block.
     */
    {
        HALI_PCIE_CONFIG pcieConfig;
        U8 iocNum;

        /* See the definition of HALI_PCIE_CONFIG in haliPcie.h for a description
         * of all the configuration parameter fields.
         */
        memset(&pcieConfig, 0, sizeof(pcieConfig));

        pcieConfig.ResourceFrames = HALI_PCIE_CONFIG_MPI_RESOURCE_FRAMES;

        for( iocNum = 0; iocNum < HALI_MAX_IOC; iocNum++ )
        {
            pcieConfig.HostFrames[iocNum] = HALI_PCIE_CONFIG_MPI_HOST_FRAMES;
            pcieConfig.HpFrames[iocNum] = HALI_PCIE_CONFIG_MPI_HIGH_PRIORITY_FRAMES;
        }

        /* All frame sizes must be a minimum of 128 bytes and a multiple of 16 bytes */
        pcieConfig.ReqFrameSize = HALI_PCIE_CONFIG_MPI_REQUEST_FRAME_SIZE;
        /* Reply frame size must be <= ReqFrameSize */
        pcieConfig.ReplyFrameSize = HALI_PCIE_CONFIG_MPI_REPLY_FRAME_SIZE;
        pcieConfig.ChainFrameSize = HALI_PCIE_CONFIG_MPI_CHAIN_FRAME_SIZE;

        pcieConfig.NumberOfIocs = HALI_MAX_IOC;
        pcieConfig.CoalescingTimeout = HALI_PCIE_CONFIG_MPI_COALESCING_TIMEOUT;
        pcieConfig.CoalescingCount = HALI_PCIE_CONFIG_MPI_COALESCING_COUNT;
        pcieConfig.RxPCIeMsgPayloadSize = HALI_PCIE_CONFIG_MPI_RX_PCIE_MSG_PAYLOAD_SIZE;
        pcieConfig.NumTxPCIeMsgs = HALI_PCIE_CONFIG_MPI_NUM_TX_PCIE_MSGS;
        pcieConfig.MaxReqsPerInt = HALI_PCIE_CONFIG_MPI_MAX_REQS_PER_INT;
        /* The priority for the PCIe message Rx and Tx threads (send/recv VDM TLPs) */
        pcieConfig.PCIeMsgThreadPriority = PCIE_MSG_VDM_THREAD_PRIORITY;

        /* Set AcpEnable field based on device ID and chip Revision, this field is used by PMG lib
         * to decide whether to enable ACP related setting or not
        */
        if ((((haliRegsAccessGetChipDevId() == PCI_DEVICE_ID_PEX89000_HLC) &&
             (haliRegsAccessGetChipRevLevel() != HAL_SWITCH_REVISION_A0)) ||
             (haliRegsAccessGetChipDevId() == PCI_DEVICE_ID_PEX89000_LLC)))
        {
             /**
              * ACP feature is supported on HLC B0 and later version and also supported on
              * LLC A0 version.
              **/
             pcieConfig.AcpEnable = 0x1;
        }
        /* Initialize the PCIe block. */
        haliPCIeInit( &pcieConfig );
    }

    /* Initialize the Management to ARM doorbell framework */
    haliMgmtArmDoorbellInit(HALI_MGMT_ARM_DB_FW_TOOLS_SYNC);

    if( seciBootGetMode() == SECURE_BOOT_HARD )
    {
        /* In the previous reboot, App would have set the IOPReset bit to keep
         * ARM under reset. For the hard-secure mode, the ARM will reset
         * immediately. So the FW should explicitly clear the IOPReset bit.
         *
         * NOTE: As per HW team recommendation, we are clearing the IOP reset bit
         * before enabling the debug ports. As the IOP reset can be done only
         * after PCIe initialization, the functions are moved around.
         */
        haliPCIeFmuIopResetClear(FMUI_IOC_NUM_ALL);
    }

#if !(RAMDEBUG || COSIM)
    /* Initialize Certificate Provisioning */
    secProvisionSts = seciCertInit();

    /* Configure the debug ports depends on the certificate provisioning status */
    if( secProvisionSts == SEC_DEVICE_NOT_PROVISIONED )
    {
        /* Disable all the debug ports */
        shaliSecBootDebugPortsOff();
    }
    else
    {
        SHALI_SEC_CCR_DBG_CFG ccrCfg;

        /* Configure the debug ports as specified in the SBR */
        dbgPortCfgSts = configureDebugPortFromSbr((PU32)&ccrCfg);
        if( dbgPortCfgSts != DBG_PORT_CFG_STS_SUCCESS )
        {
            FW_TRACE1_MACRO( HALI_TRACE_SEVERITY_ERROR,
                             FW_TRACE_STR_DBG_PORT_CFG_ERR,
                             FW_TRACE_MASK_GENERAL,
                             dbgPortCfgSts );
        }
        else
        {
            FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_INFO,
                             FW_TRACE_STR_DBG_PORT_CFG_FRM_SBR,
                             FW_TRACE_MASK_GENERAL,
                             ccrCfg.HwDbgPortDsbl,
                             ccrCfg.McpuAuthEnbl,
                             ccrCfg.CoreSightAuthEnbl,
                             ccrCfg.DiagHwEnbl );

            FW_TRACE1_MACRO( HALI_TRACE_SEVERITY_INFO,
                             FW_TRACE_STR_DBG_PORT_CFG_FRM_SBR_1,
                             FW_TRACE_MASK_GENERAL,
                             ccrCfg.McpuWrAccessDsbl );

            /* Log this information to FLASH */
            sprintf(logMsg, "CCR:HW DebugPort Disable=0x%08X", ccrCfg.HwDbgPortDsbl);
            if( haliLogCreateStringLogEntry(
                    &logString,
                    HALI_LOG_LOCALE_GENERAL,
                    HALI_LOG_CLASS_INFO,
                    logMsg ) == TRUE )
            {
                haliLogAddEntry( &logString );
            }
            sprintf(logMsg, "CCR:MCPU Auth Enable=0x%08X", ccrCfg.McpuAuthEnbl);
            if( haliLogCreateStringLogEntry(
                    &logString,
                    HALI_LOG_LOCALE_GENERAL,
                    HALI_LOG_CLASS_INFO,
                    logMsg ) == TRUE )
            {
                haliLogAddEntry( &logString );
            }
            sprintf(logMsg, "CCR:CoreSight Auth Enable=0x%08X", ccrCfg.CoreSightAuthEnbl);
            if( haliLogCreateStringLogEntry(
                    &logString,
                    HALI_LOG_LOCALE_GENERAL,
                    HALI_LOG_CLASS_INFO,
                    logMsg ) == TRUE )
            {
                haliLogAddEntry( &logString );
            }
            sprintf(logMsg, "CCR:Diagnostic HW Enable=0x%08X", ccrCfg.DiagHwEnbl);
            if( haliLogCreateStringLogEntry(
                    &logString,
                    HALI_LOG_LOCALE_GENERAL,
                    HALI_LOG_CLASS_INFO,
                    logMsg ) == TRUE )
            {
                haliLogAddEntry( &logString );
            }
        }
    }
#endif /* RAMDEBUG || COSIM */

    /* Bring up devices on backplane and initialize backplane module */
    bplaneiInitializeModule();

    // Start the PCIe Manager
    {
        U32                             buffSize;
        PMG_STATUS                      pmgStatus;
        PTR_PMG_CFG_PAGE_HOST_SYNTH_OPT ptrPmgHostOpt;
        HALI_CFG_STATUS                 cfgStatus;

        // Get PCIe Manager host port options
        buffSize = oemGetCfgPageSize( HALI_MFG_CONFIG_PMG_HOST_SYNTH_OPT_ID );
        ptrPmgHostOpt = haliMalloc( HALI_MEMORY_ID_IMEM, buffSize );
        cfgStatus = oemGetPcieMgrHostOptCfgPage( ptrPmgHostOpt, buffSize );

        if ( cfgStatus == HALI_CFG_SUCCESS )
        {
            // Initialize PCIe Manager
            pmgStatus = pmgiInit( ptrPmgHostOpt, buffSize );
        }
        else
        {
            /* No page data was loaded to use in PCIe Manager init,
             * so we pass a NULL, which it will handle and trace
             * appropriately, while configuring the rest. */
            pmgStatus = pmgiInit( NULL, 0 );
        }

        haliAssert( (pmgStatus == PMG_STATUS_SUCCESS), FAULT_CODE_BUG );

        // Release the buffer allocated earlier
        if (ptrPmgHostOpt != NULL)
        {
            haliFree( ptrPmgHostOpt );
        }
    }

    /* Now that pmg is initialized and CRS is cleared, we are ready for the
     * key-update operation. If we perform key-update before releasing the
     * CRS, we would add delay - that may not be acceptable. We update the
     * key only for secure chip, as we don't need the valid key for booting
     * non-secure chip
     */
#if (!RAMDEBUG)
    /* No key updates in ramdebug images */
    if ( haliRegsAccessSecBootIsEnabled() == TRUE )
    {
        seciKeyUpdtCheckNewKey();
    }
#endif /* RAMDEBUG */

    /*
     * All business logic which requires SOTP write access are completed. Now
     * close the SOTP write window so that no one accidentally write the SOTP.
     */
    shaliSecBootSOTPWrProtect();

    /* Dispaly the minimum host diagnostic buffer size requirement */
    diagBufferSize = fwTraceGetDiagBufferSize();
    FW_TRACE1_MACRO( HALI_TRACE_SEVERITY_INFO,
                    FW_TRACE_STR_TRACE_DIAG_BUFFER_INFO,
                    FW_TRACE_ALL, diagBufferSize );

#ifdef ENABLE_TIME_BOOT
    /* Determine the elapsed boot time.  Do it right after the PCIe manager is done initializing
     * as we know that hosts will no longer be held off on PCIe.
     */
    gBootTime = haliTimerGetCount( HALI_TIMER_2 );
    if( gBootTime != 0 )
    {
        /* For us -> ms conversion, perform rounding up to next ms */
        FW_TRACE4_MACRO( HALI_TRACE_SEVERITY_INFO,
                         FW_TRACE_STR_BOOT_TIME,
                         FW_TRACE_MASK_GENERAL,
                         gBootTime,
                         TIME_US_TO_MS( gBootTime + 500 ),
                         gFwBootInfo.TimeAtLoaderStartMicroSec,
                         TIME_US_TO_MS( gFwBootInfo.TimeAtLoaderStartMicroSec + 500 ) );
        /* No reason to keep the timer running */
        haliTimerStop( HALI_TIMER_2 );
    }
#endif

        /* Non-existent hardware does not get initialized or tested on emulation */
#if !(COSIM)
        /* Initialize VTMON module */
        haliVtmonInit();
#endif

    /* Get info from config pages or oem and init LED/LED-GPIO/SPGIO hardware. */
    fwInitLeds();

    /************************* INITIALIZING SFF-8485 EMULATION ***********************
     *
     * SFF-8485 emulation is optional. If SFF8485 emulation is going to be used
     * then it needs to be initialized here. Initialization is comprised of
     * inserting a call to halSgpioSetSffBlinkRates( BlinkRateA , BlinkRateB )
     * below this comment header. This will set up the patterns for BlinkRateA
     * and BlinkRateB into 2 of the 8 configurable LED pattern generators.
     * HALI_SFF_BLINK_RATE_A_PATTERN_GEN indicates which
     * generator to use for BlinkRateA and HALI_SFF_BLINK_RATE_B_PATTERN_GEN
     * indicates which generator to use for BlinkeRateB. These defines can be
     * changed to the generator desired in haliLedGpio.h file. For more
     * information about SFF-8485 emulation see Programmers Guide and SFF-8485
     * specification.
     *
     * NOTE: Use a value from enum HALI_SGPIO_CONFIG_1_BLINK_GENERATOR_RATE
     * for BlinkRateA and BlinkRateB parameters. This is a value which
     * defines the blink rate of a LED pattern and is in haliSgpio.h file.
     *
     * WARNING: This routine will overwrite 2 of the patterns configured from
     * SGPIO Config Page 0xFF1A in XML Configuration file. Verify the 2 pattern
     * generators used for SFF8485 emulation do not conflict with pattern
     * generators utilized by other features of the expander firmware.
     **************************************************************************/

    /* Initialize the attached sgx devices based on configuration data */
    sgxInit();

    /* Check the heartbeat section of the Health config page to see if the
     * heartbeat is enabled.  A dword of 0 in the heartbeat section disables the
     * heartbeat entirely.
     */
    if( healthConfig.HeartbeatSettings.u.Dword !=
        HALI_MFG_CONFIG_HEALTH_HB_DISABLE_MS_TOGGLE )
    {
        /* Register a GPIO pin for heartbeat and fault handler */
        haliHeartbeatRegister( (HALI_GPIO_PIN)healthConfig.HeartbeatSettings.u.Bytes.GpioPin );

        /* Register Heartbeat Service Routine to use oemHeartbeatHandler() */
        haliHeartbeatRegisterCallback(
            (PTR_HALI_HEARTBEAT_CALLBACK_FN)oemHeartbeatHandler);

        /* Start the Heartbeat running */
        haliHeartbeatInit(healthConfig.HeartbeatSettings.u.Bytes.ToggleMs);
    }

    /*
     * Initialize SMAPI module
     */
    smApiInit();

    /*
     * Initialize the R/W Buffer API(s)
     */
    rwBufferInit();

#if (ENABLE_SES)
    /*
     *  SES initialize.
     */

    /* Initialize drive-detection functionality */
    sesDriveDetectInit();

    ptrSESCallBack = sesInit( SES_UPDATE_THREAD_PRIORITY,
                              SES_UPDATE_THREAD_PREEMPT_THRESH );

#endif /* ENABLE_SES */

    /*
     *  Initialize the SCSI Command Handler
     */
    scsiCmdHlrInit( ptrSESCallBack );

    /* Create CLI session for UART */
    cliUartInitSession();

    {
        const U8 reqThreadNum = 2;
        U8 threadNum;

        /* Start the MPI message handler threads.  We may want to make the number of
         * threads configurable in the future. */
        threadNum = mpiMessagingInit( reqThreadNum,
                                      MPI_MSG_HLR_THREAD_PRIORITY,
                                      MPI_MSG_HLR_THREAD_PREMPT_THRESH,
                                      MPI_MSG_HLR_THREAD_STACK_SIZE );

        haliAssert(threadNum == reqThreadNum, FAULT_CODE_BUG);
    }

    if( haliLogCreateBootLogEntry(
                &logBootCause,
                HALI_LOG_LOCALE_PLATFORM,
                HALI_LOG_CLASS_INFO,
                (U8)gFwBootInfo.HwBootCause,
                activeFwVer.Struct.Major,
                activeFwVer.Struct.Minor,
                activeFwVer.Struct.Unit,
                activeFwVer.Struct.Dev) == TRUE )
    {
        haliLogAddEntry(&logBootCause);
    }

    /* Initialize the coredump feature.  This should be done prior to the
     * watchdog thread initialization.
     */
    haliCoreDumpInit( healthConfig.WatchdogSettings.u.Bits.CoreDumpConfig );

    /*
     * Register thread stack overflow callback.
     * Trace buffer & coredump should be initialized before this call.
     *
     * If threadx library is built using TX_ENABLE_STACK_CHECKING macro switch,
     * then this call will be successful & callback will be executed during
     * FW stack overflow.
     * Otherwise this call will return HALI_OS_FEATURE_NOT_ENABLED, without
     * registering any callback. FW stack overflow checking won't be
     * performed.
     *
     * Regular operation of firmware will remain unaffected in both cases,
     * so we don't need to check return value for this call.
     *
     */
    haliOsThreadStackErrorNotify(oemThreadStackOverflow);

    /* Check to see if the watchdog is enabled. */
    if( healthConfig.WatchdogSettings.u.Bits.WatchdogEnable == 1 )
    {
        /* Register the watchdog callback. */
        haliWatchdogRegisterCallback(
            (PTR_HALI_WATCHDOG_CALLBACK_FN) oemWatchdogHandler, NULL);

        /*
         * ARM CPU watchdog reset feature is deprecated/unsupported. If users enable it in
         * health config page (E006h), override setting and issues a warning trace message.
         */
        if ( healthConfig.WatchdogSettings.u.Bits.ArmResetEnable )
        {
            healthConfig.WatchdogSettings.u.Bits.ArmResetEnable = 0;
            OEM_TRACE0_MACRO( HALI_TRACE_SEVERITY_WARNING,
                              OEM_TRACE_STR_HEALTH_ARM_CPU_WD_DEPRECATED,
                              OEM_TRACE_MASK_GENERAL );
        }

        /* The last thing in the initialization process should be to initialize
         * the watchdog thread.
         */
        haliWatchdogThreadInit(
            healthConfig.WatchdogSettings.u.Bits.ArmResetEnable,
            healthConfig.WatchdogSettings.u.Bits.ChipResetEnable,
            healthConfig.WatchdogSettings.u.Bits.SwTimerExpirationSec,
            healthConfig.WatchdogSettings.u.Bits.ArmResetTimerExpirationSec,
            healthConfig.WatchdogSettings.u.Bits.ChipResetTimerExpirationSec,
            WD_THREAD_LOW_PRIORITY,
            WD_THREAD_LOW_PREEMPT_THRESH );
    }

#if 0 //KAM
    #if ENABLE_FORWARD_LOOPBACK_POST
    /* Forward Loopback POST, must not be called before phys are enabled */
    haliPostForwardLoopback();
    #endif
#endif //KAM

#if ( ENABLE_MCTP )
    /* Initialize OOB (MCTP, PLDM etc) features based on common OOB library */
    oobShimiInit();
#endif

#if ( ENABLE_PTRACE )
    /* Initialize PTrace */
    pTraceInit();
#endif

    /* OEM callback for end of initialization work */
    oemInitEnd();

    /* Arbitrary Register Settings */
    fwInitArbitraryRegSettings();

    /* Wakeup threads waiting for FW initialization to complete. */
    haliDepSyncWakeup( HALI_DEP_SYNC_FW_INIT_COMPLETE_EVT );

    /*
     * Perform the low priority jobs such as FW image sync-up, image validation.
     * Before that lower the thread priority and intermediate sleeps are
     * introduced to avoid hogging the CPU.
     */
    haliOsThreadPriorityChange( sInitializnThreadHdl, 31, &oldPriority );

#if !(RAMDEBUG || COSIM)
    ptrFwImageStatus1 = locateChainedStatusImage(
        (PTR_FW_HEADER)haliFlashGetRegionAddress(HALI_FLASH_FIRMWARE_COPY_1) );
    ptrFwImageStatus2 = locateChainedStatusImage(
        (PTR_FW_HEADER)haliFlashGetRegionAddress(HALI_FLASH_FIRMWARE_COPY_2) );

    /* Sync the image in following conditions
     * 1. SVN got updated
     * 2. One of the FW region is empty or invalid
     * 3. The state of 2 valid composite firmware image is different. Since we
     *    sync both copies of composite image - this can only happen when the
     *    firmware was updated successfully.
     */
    if( isSvnUpdated ||
        (ptrFwImageStatus1 == NULL) ||
        (ptrFwImageStatus2 == NULL) ||
        (ptrFwImageStatus1->CurrentState != ptrFwImageStatus2->CurrentState) )
    {
        flashStatus = fwImageSync();
        if( flashStatus != HALI_FLASH_SUCCESS )
        {
            /* Below log entry should be within 40 Bytes */
            sprintf(logMsg, "fwImageSync failed with error:0x%08X", flashStatus);
            /* Log the error if FW detects unexpected status when synchronizing copy1 and copy2 region */
            if( haliLogCreateStringLogEntry(
                    &logString,
                    HALI_LOG_LOCALE_CONFIG,
                    HALI_LOG_CLASS_CRITICAL,
                    logMsg ) == TRUE )
            {
                haliLogAddEntry(&logString);
            }

            FW_TRACE1_MACRO(HALI_TRACE_SEVERITY_ERROR,
                            FW_TRACE_STR_IMAGE_SYNC_FAILURE,
                            FW_TRACE_MASK_GENERAL,
                            flashStatus );
        }
        else
        {
            /* Add an informational trace */
            if (gFwBootInfo.ActiveFwImage == HALI_INIT_FIRMWARE_IMAGE_1)
            {
                destRegId = HALI_FLASH_FIRMWARE_COPY_2;
                srcRegId  = HALI_FLASH_FIRMWARE_COPY_1;
            }
            else
            {
                destRegId = HALI_FLASH_FIRMWARE_COPY_1;
                srcRegId  = HALI_FLASH_FIRMWARE_COPY_2;
            }
            FW_TRACE2_MACRO(HALI_TRACE_SEVERITY_INFO,
                            FW_TRACE_STR_IMAGE_SYNC_DONE,
                            FW_TRACE_MASK_GENERAL,
                            srcRegId,
                            destRegId);
        }
    }
#endif

    /* Check the validity of the image(s) */
    checkImages();

#if (!RAMDEBUG)
    /*
     * Display the SVN info at the end of FW initialization to avoid showing the
     * previous version if in case the SVN got migrated
     */
    if( haliRegsAccessSecBootIsEnabled() )
    {
        U32     svn;
        UL64    svnRegVal;

        /* Get security version number */
        if( shaliEfuseReadSecVerNum( &svn, &svnRegVal ) == SHALI_EFUSE_STATUS_SUCCESS )
        {
            FW_TRACE3_MACRO( HALI_TRACE_SEVERITY_INFO,
                             FW_TRACE_STR_DISPLAY_SECURITY_VERSION,
                             FW_TRACE_MASK_GENERAL,
                             svn,
                             (U32)(svnRegVal >> 32),
                             (U32)svnRegVal );
        }
    }
#endif /* RAMDEBUG */
}


/**
 * @Name:   fwInitStart()
 *
 * @Description: This function will carry out initialization of flash, config
 *               page management and memory(creating variuous block pools). It
 *               will also create initialization thread which will further carry
 *               out initialization activity.
 *
 * @param PtrBootInitInfo - Information related to bootup.
 *
 * @Note: The stack/rsrc allocated for the thead should be freed by calling API
 *        fwInitFreeRsrc()
 *****************************************************************************/
void fwInitStart(PTR_HALI_INIT_BOOT_INFO PtrBootInitInfo)
{
    HALI_OS_STATUS osalStatus;

    /* If waitForDebugger is set to 1 then the firmware execution will pause here.
     * The ARM debugger can be used to change the variable back to 0 and then
     * continue execution.  This provides a means to set a breakpoint for
     * SOD code, etc.
     */
    volatile int    waitForDebugger = 0;

    while (waitForDebugger);

    /* Initialize the micoseconds delay function*/
    haliDelayUSecInit();

    /* Initialize flash API.
     * It is necessary to initialize flash API very early during
     * the initialization because the configuration parameters
     * are stored in flash.
     *
     * In platforms that do not use configuration parameters in
     * flash may choose to defer flash initialization. */
    fwInitFlash(PtrBootInitInfo);

    /* Intialize memory pools as we will need them for Secure Authentication.
     * It is mandatory for the operation of HAL that dynamic memory
     * system is initialized before the initialization of any HAL API.
     */
    haliMemInit(oemMemoryConfigure(PtrBootInitInfo->PtrFirstUnusedMemory));

    /* Initialize config pages.
     *
     * This function will find the known config pages present in
     * flash and save pointers to those.
     */
    haliCfgInitialize();

    /* Initialize the internal memory ECC. Configure the internal memory
     * to cause an ARM exception on double bit error. An OCM interrupt will
     * occur on single bit error.
     */
#ifdef ATLAS2_CHECK_LATER
    haliEccInit( oemEccErrorCallback );
    haliEccConfigArmExceptions( HALI_ECC_AXI_READ_WRITE_ERROR_RESPONSE, HALI_ECC_ENABLE );
#endif

    /*
     * Register module initialization dependency failure callback and create
     * event group to synchronize threads with FW initialization completion.
     * This API is to be called after dynamic memory has been initialized.
     */
    haliDepInit( oemDependencyCheckFailure, NULL );

    /*
     * Dynamically allocate memory for thraed stack and thread
     * control block.
     *
     * If the purpose for the creation of the FW initialization
     * thread is to allow effective use of the APIs following their
     * initialization. Most of the APIs are synchronous and blocking
     * in nature. Its is only possible to use non-zero timeout for
     * blocking APIs in a thread context. This is the underlying
     * RTOS API limitation.
     *
     * If the platform does not require the usage of SDK APIs until
     * all modules are initialized, it is possible to avoid the
     * creation of FW initialization thread.
     */
    sPtrInitialznThreadStack = (PU8)haliMalloc(HALI_MEMORY_ID_IMEM,
                                               FW_INITIALZN_THRD_STACK_SZ);
    haliAssert((sPtrInitialznThreadStack != NULL), FAULT_CODE_BUG);

    /* Firmware higher level initialization thread object
     * allocation */
    sInitializnThreadHdl = haliOSAllocateObject(HALI_MEMORY_ID_IMEM,
                                                HALI_OS_THREAD);
    haliAssert(HALI_OS_OBJ_ALLOC_SUCCESS(sInitializnThreadHdl),
               FAULT_CODE_BUG);

    /* Firmware higher level initialization thread */
    osalStatus = haliOsThreadCreate(sInitializnThreadHdl,
                                    FW_INITIALZN_THRD_NAME,
                                    fwInitThread,
                                    (U32)PtrBootInitInfo,        //Input Param
                                    sPtrInitialznThreadStack,
                                    FW_INITIALZN_THRD_STACK_SZ,
                                    FW_INITIALZN_THRD_PRIORITY,
                                    FW_INITIALZN_THRD_PREMPT_THRSHLD,
                                    0,                           //No Time Slice
                                    HALI_OS_AUTO_START_ENABLE);
    haliAssert(HALI_OS_API_SUCCESS(osalStatus), FAULT_CODE_BUG);

    /* To remove compiler warnings */
    osalStatus = osalStatus;
}


/**
 * @Name:   fwInitFreeRsrc()
 *
 * @Description: This function will free the resource allocated by the
 *               initialization thread. The resource include thread handle and
 *               stack allocated. The resources will be freed only if the state
 *               of thread is HALI_OS_THREAD_STATE_COMPLETED.
 *
 * @retval FW_INIT_RSRC_FREED - Resource successfully freed.
 * @retval FW_INIT_RSRC_BUSY  - Thread is still busy doing its work and
 *                                    has not reached a COMPLETED state.
 *                                    User can choose to retry in such case
 *                                    after small sleep.
 * @retval FW_INIT_RSRC_ERROR - Resource already freed/Invalid state.
 *
 * @Note: This API should be called from thread other than Boot Init thread.
 *
 *****************************************************************************/
FW_INIT_RSRC_INFO fwInitFreeRsrc(void)
{
    PU8 ptrThrdName;
    FW_INIT_RSRC_INFO thrdRsrcInfo;
    HALI_OS_STATUS osalStatus;
    HALI_OS_THREAD_STATE thrdState;
    HALI_OS_HANDLE nxtThrdHndl, nxtSuspendedThrdHndl;
    U32 numTimesThreadRan, threadPriority, preemptionThreshold, timeSliceInterval;

    /* Check if stack pointer is valid */
    if(sPtrInitialznThreadStack)
    {
        osalStatus = haliOsThreadInfoGet(sInitializnThreadHdl,
                                         &ptrThrdName,
                                         &thrdState,
                                         &numTimesThreadRan,
                                         &threadPriority,
                                         &preemptionThreshold,
                                         &timeSliceInterval,
                                         &nxtThrdHndl,
                                         &nxtSuspendedThrdHndl);
        haliAssert(HALI_OS_API_SUCCESS(osalStatus), FAULT_CODE_BUG);

        if((thrdState == HALI_OS_THREAD_STATE_TERMINATED) ||
           (thrdState == HALI_OS_THREAD_STATE_COMPLETED))
        {
            /* Thread come to state COMPLETED after exiting */
            osalStatus = haliOsThreadDelete(sInitializnThreadHdl);
            haliAssert(HALI_OS_API_SUCCESS(osalStatus), FAULT_CODE_BUG);

            /* Free stack and TCB object */
            haliFree(sPtrInitialznThreadStack);
            haliOsReleaseObject(sInitializnThreadHdl);

            thrdRsrcInfo = FW_INIT_RSRC_FREED;
        }
        else
        {
            thrdRsrcInfo = FW_INIT_RSRC_BUSY;
        }
    }
    else
    {
        /* Invalid state */
        thrdRsrcInfo = FW_INIT_RSRC_ERROR;
    }

    /* To remove compiler warnings */
    osalStatus = osalStatus;

    return thrdRsrcInfo;
}



/**
 *
 * @Name:   fwInitPostStart()
 *
 * @Description: Performs POST on various parts in the hardware
 *
 * @param PtrBootInfoParams Structure containing boot information passed by the
 *                          boot loader.
 *
 ******************************************************************************/
void fwInitPostStart(PTR_HALI_INIT_BOOT_INFO PtrBootInfoParams)
{
    PTR_HALI_ECC_ERROR_TEST_INFO ptrEccErrorTestInfo = (PTR_HALI_ECC_ERROR_TEST_INFO)&gEccErrorTestInfo;

    /* First check if it is power on, POST should be done only in case of
     * Power on
     *
     * NOTE: Now POST is performed in Three boot cause cases,
     *       POWER ON / COLD RESET (existing)
     *       CHIP RESET (new addition)
     *       HARD RESET (Resets all hardware except ICE Debug and Trace Blocks)
     */

    if(( PtrBootInfoParams->HwBootCause == HALI_INIT_BOOT_CAUSE_UNKNOWN ) ||
       ( PtrBootInfoParams->HwBootCause == HALI_INIT_BOOT_CAUSE_PWR_ON_RESET ))
    {
    #ifdef ATLAS2_CHECK_LATER
        /* Test the Smart Serial first. This test flushes the UART buffers which
         * can affect the serial output of the other tests. */
        haliPostSmartSerial();
    #endif

        /* Internal Memory ECC counter logging */
        gEccErrorTestStatus = haliPostEcc(PtrBootInfoParams, ptrEccErrorTestInfo);
        if( gEccErrorTestStatus.u.Dword != HALI_ECC_ERROR_TEST_SUCCESS)
        {
            /* Call Oem function with error information */
            oemEccReportErrorCallback(ptrEccErrorTestInfo, gEccErrorTestStatus);
        }

        /* Watchdog and Timer */
        haliPostWatchdogTimer();
        /* Interrupt POST is done at a very early stage. As module dependency
         * feature won't be available at that time, the Interrupt POST module
         * is marked as intialized here.
         */
        haliDepSetModuleInitialized( haliDepGetHalDependencyContext(),
                                     HALI_DEP_POST_INTR_ID );

    #ifdef ATLAS2_CHECK_LATER
        /* ISTWI channels */
        haliPostIstwiTest();

        /* TRNG BIST */
        SHALI_TRNG_STATUS trngStatus;
        trngStatus = shaliTrngBIST();
        if( trngStatus == SHALI_TRNG_BIST_FAILED )
        {
            haliPostStatusSet( HALI_POST_STATUS_FAILED_TRNG );
            printf("\r\n\nTRNG BIST failed\r\n");
        }
        else if( trngStatus == SHALI_TRNG_TIMEOUT )
        {
            haliPostStatusSet( HALI_POST_STATUS_FAILED_TRNG );
            printf("\r\n\nTRNG BIST timed out\r\n");
        }
    #endif
    }
    else
    {
        /*
         * Since this is a warm reset, POST is skipped.
         * Set the POST initialization flags for such modules.
         */
        haliDepSetModuleInitialized( haliDepGetHalDependencyContext(),
                                     HALI_DEP_OEM_POST_DEPENDENCY_LIST);

        //copy the Ecc Test results from the last cold reset
        gEccErrorTestStatus = haliPostEcc(PtrBootInfoParams, ptrEccErrorTestInfo);
    }

    switch( PtrBootInfoParams->HwBootCause )
    {
        case HALI_INIT_BOOT_CAUSE_UNKNOWN:
            printf( "\r\n\r\nBoot Cause: Unknown reset condition\r\n" );
            break;
        case HALI_INIT_BOOT_CAUSE_PWR_ON_RESET:
            printf( "\r\n\r\nBoot Cause: Power-on (cold boot) reset\r\n" );
            break;
        case HALI_INIT_BOOT_CAUSE_WATCHDOG_RESET:
            printf( "\r\n\r\nBoot Cause: Watchdog timer reset\r\n" );
            break;
        case HALI_INIT_BOOT_CAUSE_ADAPTER_REQ_RESET:
            printf( "\r\n\r\nBoot Cause: PSB ResetAdapterReq reset\r\n" );
            break;
        case HALI_INIT_BOOT_CAUSE_IOP_RESET:
            printf( "\r\n\r\nBoot Cause: PSB IOP reset\r\n" );
            break;
        case HALI_INIT_BOOT_CAUSE_CCR_RESET:
            printf( "\r\n\r\nBoot Cause: CCR register reset\r\n" );
            break;
        case HALI_INIT_BOOT_CAUSE_CORESIGHT_RESET:
            printf( "\r\n\r\nBoot Cause: Core Sight debug reset\r\n" );
            break;
        case HALI_INIT_BOOT_CAUSE_DEBUG_RESET:
            printf( "\r\n\r\nBoot Cause: Debug reset\r\n" );
            break;
        case HALI_INIT_BOOT_CAUSE_MULTIPLE:
            printf( "\r\n\r\nBoot Cause: Multiple simultaneous reset conditions\r\n" );
            break;
        default:
            printf( "\r\n\r\nInvalid reset code\r\n" );
            break;
    }
#if FPGA || COSIM
        /* Setting the POST initialization flags to avoid fault on FPGA due to POST */
        haliDepSetModuleInitialized( haliDepGetHalDependencyContext(),
                                     HALI_DEP_OEM_POST_DEPENDENCY_LIST );

#endif
}

/**
 * @Name: fwImageSync()
 *
 * @Description: Synchronize the copy1 and copy2 region to make them have the same image
 *
 * @retval #HALI_FLASH_SUCCESS - Image is synchronized successfully.
 * @retval #HALI_FLASH_INIT_ERROR          Flash initialization failed/incomplete
 * @retval #HALI_FLASH_ERASE_FAILED        Failure occurred during erase process
 * @retval #HALI_FLASH_INVALID_REGION_TYPE Invalid region type specified
 *
 *****************************************************************************/
HALI_FLASH_STATUS fwImageSync(void)
{
    HALI_FLASH_REGION_TYPE sourceRegion, destRegion;
    HALI_FLASH_STATUS flashStatus = HALI_FLASH_SUCCESS;
    PTR_FW_HEADER ptrSourceRegion, ptrDestRegion;
    PTR_CHAINED_HEADER ptrChainedHeader;
    U32 totalSz;

    do
    {
        /* Get the active region first and assign the opposite region type to prepare image copy */
        if( gFwBootInfo.ActiveFwImage == HALI_INIT_FIRMWARE_IMAGE_1 )
        {
            destRegion = HALI_FLASH_FIRMWARE_COPY_2;
            sourceRegion   = HALI_FLASH_FIRMWARE_COPY_1;
        }
        else
        {
            destRegion = HALI_FLASH_FIRMWARE_COPY_1;
            sourceRegion   = HALI_FLASH_FIRMWARE_COPY_2;
        }

        ptrSourceRegion = (PTR_FW_HEADER)haliFlashGetRegionAddress(sourceRegion);
        ptrDestRegion = (PTR_FW_HEADER)haliFlashGetRegionAddress(destRegion);

        /*
         * Compute the total size of the image that needs to be copied from the
         * source region
         */

        /* Set the initial size to FW component size */
        totalSz = ptrSourceRegion->FwImageSize;

        /* Point the chained header next to the FW component */
        if( (ptrSourceRegion->NextImageOffset != 0) &&
            (ptrSourceRegion->NextImageOffset != CONCAT_LAST_IMAGE_SIGNATURE) )
        {
            ptrChainedHeader = (PTR_CHAINED_HEADER)((PU8)ptrSourceRegion + ptrSourceRegion->NextImageOffset);
        }
        else
        {
            ptrChainedHeader = NULL;
        }

        /* Add up the size of other components */
        while( ptrChainedHeader != NULL )
        {
            totalSz += ptrChainedHeader->ImageSize;

            /* move to the next component */
            if( (ptrChainedHeader->NextImageOffset != 0) &&
                (ptrChainedHeader->NextImageOffset != CONCAT_LAST_IMAGE_SIGNATURE) )
            {
                ptrChainedHeader =
                    (PTR_CHAINED_HEADER) (ptrChainedHeader->NextImageOffset + ((U32)ptrChainedHeader));
            }
            else
            {
                ptrChainedHeader = NULL;
            }
        }

        /* Start by erasing the destination region first */
        flashStatus = haliFlashErase( (U32)ptrDestRegion -
                                       haliFlashGetFlashBaseAddress(), totalSz );
        if( flashStatus != HALI_FLASH_SUCCESS )
        {
            break;
        }

        /*
         * Program the image from the source region to the destination region directly.
         * The copy1 and copy2 region hold the composite image, which includes fw image, fw status table,
         * flash table, bootloader, SBR, MFG image and concatenated signature block when secure boot is enabled.
         * During inband image programming, FW download state machine already copied the newly programmed
         * flash table/Bootloader/SBR to the SBR/BOOTLOADER 1&2 region. So here fwImageSync function needs to
         * copy the FW components from the active region to the inactive region
         */
        flashStatus = haliFlashRegionWrite((PU8)ptrSourceRegion, destRegion, 0, totalSz );

    }while(0);

    return flashStatus;
}

/**
 * @Name: fwSecVerUpdate()
 *
 * @Description: Checks the security version number of FW header and updates the
 *               the security version number of SRK OTP if active image SVN is
 *               greater than SOTP SVN.
 *
 * @return TRUE if SVN is updated and FALSE if SVN update is not required or failed
 *
 * @note bootRecoveryCheck() should be called before this function to better support
 *       recovery mode case.
 *****************************************************************************/
BOOL fwSecVerUpdate(void)
{
    PTR_FW_HEADER ptrFwHeader;
    U32 otpSecVer = 0;
    HALI_LOG_ENTRY_STRING logStr;
    SHALI_EFUSE_STATUS retStatus = SHALI_EFUSE_STATUS_SUCCESS;
    /* Create 40 Bytes array to hold character for log entry */
    char logMsg[ HALI_LOG_ENTRY_STRING_ARG_LEN ] = {0};
    SECI_AUTH_STS authSts = {0};
    BOOL svnUpdated = FALSE;

    if( haliRegsAccessSecBootIsEnabled() == TRUE )
    {
        /* Get the FW header corresponding to the active FW image */
        ptrFwHeader = gFwBootInfo.PtrActiveFwHeader;

        retStatus = shaliEfuseReadSecVerNum(&otpSecVer, NULL);
        if( retStatus == SHALI_EFUSE_STATUS_SUCCESS )
        {
            if( (ptrFwHeader->SecurityVersionNumber > SHALI_EFUSE_SEC_VER_TOTAL_NUM) ||
                (ptrFwHeader->SecurityVersionNumber < otpSecVer) )
            {
                /*
                 * When the security version number within firmware header is bigger than SHALI_EFUSE_SEC_VER_TOTAL_NUM,
                 * firmware should trigger the fault handler.
                 *
                 * For the case in which SVN within firmware header is smaller than SVN OTP(otpSecVer), it's unexpected as well.
                 * FW should trigger fault handler to avoid potential security impact. The reason is explained with the below
                 * two scenarios:
                 * 1). For normal image update with composite image through inband or out-of-band, after reset,
                 *    bootloader should check the security version number of FW header to make sure it's valid before
                 *    loading the FW image. For this case, it's impossible that when SDK FW tries to check its
                 *    security version number again, it's smaller than the one from OTP.
                 * 2). For the recovery image programming through SDB, IBR could load any valid FW image to boot, and
                 *    later SDK FW could call bootRecoveryCheck() to copy the FW image to copy1 and copy2 region
                 *    and update Bootloader/SBR as well, when all these procedure are done successfully, FW will trigger
                 *    hard reset and at next boot, bootloader will authenticate the security version number of FW header
                 *    like above 1) described.
                 */
                fwFault( FAULT_SEC_VER_NUM_INVALID );
            }
            /* Check whether the security version number within FW header is larger than the one from OTP or not */
            else if( ptrFwHeader->SecurityVersionNumber > otpSecVer )
            {
                /* FW needs to update the security version number at OTP */
                retStatus = shaliEfuseWriteSecVerNum(ptrFwHeader->SecurityVersionNumber);
                if( retStatus == SHALI_EFUSE_STATUS_SUCCESS )
                {
                    svnUpdated = TRUE;
                    /* Log an info about SVN update */
                    sprintf(logMsg, "SVN updated to %02d from %02d",
                            ptrFwHeader->SecurityVersionNumber,
                            otpSecVer
                            );
                    if (haliLogCreateStringLogEntry(
                            &logStr,
                            HALI_LOG_LOCALE_CONFIG,
                            HALI_LOG_CLASS_INFO,
                            logMsg ) == TRUE )
                    {
                        haliLogAddEntry(&logStr);
                    }
                }
            }
            /*
             * For the case when security version number of FW header equals to the one from OTP,  it's the normal case,
             * FW will continue executing the other routine
             */
        }

        if( retStatus != SHALI_EFUSE_STATUS_SUCCESS )
        {
            /* Log the error if SVN read/write failed */
            sprintf(logMsg, "SVN R/W failed with error:0x%08X", retStatus);
            if (haliLogCreateStringLogEntry(
                    &logStr,
                    HALI_LOG_LOCALE_CONFIG,
                    HALI_LOG_CLASS_CRITICAL,
                    logMsg ) == TRUE )
            {
                haliLogAddEntry(&logStr);
            }

            /*
             * As this code is in the boot up path, don't trigger the FW fault
             * which may end up in continuous FW reset. Instead put the HW
             * in recovery mode so that new working image can be flashed.
             *
             * NOTE: We are explicitly adding a print to notify the failure.
             * Used HALI_IMAGE_TYPE_MAX to notify the componenent is SVN
             * and not a regular FW component image.
             */
            printf("SVN R/W failed with error:0x%08X\r\n", retStatus);
            seciUpdateAuthStsSrcMacro(authSts, SEC_STS_SRC_FIRMWARE);
            seciUpdateAuthErrStsMacro(authSts, SEC_AUTH_ERR_STS_AUTH_FAILURE);
            seciUpdateAuthImgCompTypeMacro(authSts, HALI_IMAGE_TYPE_MAX);
            seciUpdateExtndAddAuthErrsMacro(authSts,
                                               SEC_STS_ADDTL_EFUSE_ERRORS,
                                               retStatus);
            seciBootUpdateStatus(FALSE, authSts);
        }
    }

    return svnUpdated;
}


/**
 * @Name: bootRecoveryCheck()
 *
 * @Description: Checks for boot recovery mode (FwRecoveryMode), which occurs
 *               when firmware has been loaded without the SBR/bootloader or
 *               when the bootloader didn't locate firmware in one of the
 *               expected regions. This may happen when attempting to recover
 *               or reprogram the device through external means.
 *               In recovery mode, the integrity of the running firmware image
 *               is verified, then copied to a valid image location if needed.
 *               The SBR and bootloader are reprogrammed and the device is
 *               restarted.
 *
 * @note fwInitFlash() must be called prior to this function.
 *       If firmware reprogramming completes successfully, this function will
 *       reset the CPU and will not return.
 *
 *****************************************************************************/
void bootRecoveryCheck( void )
{
    PTR_FW_HEADER ptrFwBase = gFwBootInfo.PtrActiveFwHeader;
    BOOL isFlashReadLocked = FALSE;
    BOOL needToAddLogEntry = FALSE;
    HALI_FLASH_REGION_TYPE targetRegion, oppositeRegion;
    U32 savedActiveFwImage;
    U32 regionSize;
    PTR_FW_HEADER ptrTargetRegion;
    HALI_FLASH_STATUS validateStatus;
    HALI_LOG_ENTRY_STRING logStr;
    PTR_FWSTATUS_IMAGE ptrFwImageStatus;
    SECI_AUTH_STS authSts = {0};
    HALI_IMAGE_TYPE imagetype;
    char logMsg[ HALI_LOG_ENTRY_STRING_ARG_LEN ] = {0};

    /* Setup default authorization status */
    seciUpdateExtndAddAuthErrsMacro(authSts, SEC_STS_ADDTL_GENERIC_ERRORS,
                                    SEC_STS_UNCLASSIFIED_ERROR);

    /* Do {} while (0) allows code to break without multiple returns */
    do
    {
        /* Determine whether we are in recovery mode */
        if( gFwBootInfo.FwRecoveryMode == FALSE )
        {
            /* Not in recovery mode */
            seciUpdateAuthStatusSuccessMacro(authSts);
            break;
        }

        /* This won't work if we're in RAMDEBUG mode because we have no pointer
         * from which to copy the firmware. Fortunately, FwRecoveryMode should
         * never be set in RAMDEBUG mode anyway. */
        if( ptrFwBase == NULL )
        {
            seciUpdateAuthStatusSuccessMacro(authSts);
            break;
        }

        if( haliLogCreateStringLogEntry(
                &logStr,
                HALI_LOG_LOCALE_CONFIG,
                HALI_LOG_CLASS_INFO,
                "Boot recovery initiated" ) == TRUE )
        {
            haliLogAddEntry(&logStr);
        }

        /* Lock flash before it is accessed directly */
        haliFlashLock( HALI_FLASH_ACCESS_READ );
        isFlashReadLocked = TRUE;

        /* Default to the first firmware location unless it contains a valid image
         * for some reason and it is marked as newer than the second location */
        targetRegion = HALI_FLASH_FIRMWARE_COPY_1;
        oppositeRegion = HALI_FLASH_FIRMWARE_COPY_2;
        ptrTargetRegion = (PTR_FW_HEADER)haliFlashGetRegionAddress(targetRegion);
        if( (U32)ptrTargetRegion == HALI_FLASH_INVALID_REGION_ADDRESS )
        {
            /* Flash initialization failed */
            FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_ERROR,
                            FW_TRACE_STR_FLASH_INIT_FAIL,
                            FW_TRACE_MASK_GENERAL);
            break;
        }

        if( ptrFwBase != ptrTargetRegion )
        {
            /* If the recovery firmware is not running from the default target region,
             * then determine the status of the image in the default target region.
             * If it looks like this region contains the most recent FW image, we'll
             * want to overwrite the opposite region, which would contain an older
             * firmware image. We do this to ensure the two firmware regions contain
             * the two most recent images that have been programmed.
             * This call returns NULL if the target region has an invalid signature. */
            ptrFwImageStatus = locateChainedStatusImage(ptrTargetRegion);

            /* Check if the default target region is newer than the opposite
             * region (indicated by no cleared flash bits in the CurrentState) */
            if( ptrFwImageStatus != NULL && ptrFwImageStatus->CurrentState == 0xFFFFFFFF )
            {
                targetRegion = HALI_FLASH_FIRMWARE_COPY_2;
                oppositeRegion = HALI_FLASH_FIRMWARE_COPY_1;
                ptrTargetRegion = (PTR_FW_HEADER)haliFlashGetRegionAddress(targetRegion);
            }
        }

        /* Check if we are running from the beginning of the opposite region. If
         * so, we'll disregard all the previous region targeting and just use the
         * opposite region because our code is already copied into it. */
        regionSize = haliFlashGetRegionSize(targetRegion);
        if( ptrFwBase == (PTR_FW_HEADER)haliFlashGetRegionAddress(oppositeRegion) )
        {
            /* The running firmware image is actually located in the opposite
             * region, so we set that region as our target. Later, we'll skip
             * the copy-code-to-region step because it's already there. */
            HALI_FLASH_REGION_TYPE tmpRegion = targetRegion;
            targetRegion = oppositeRegion;
            oppositeRegion = tmpRegion;
            ptrTargetRegion = (PTR_FW_HEADER)haliFlashGetRegionAddress(targetRegion);
            regionSize = haliFlashGetRegionSize(targetRegion);
        }
        /* Determine whether the image is situated just before the target region
         * such that it may overlap the beginning of the region. If the image starts
         * before the beginning of the region, but ends after the beginning of the
         * region, then this region isn't a suitable target for copying.
         * (This can happen when the IBR searches for a valid image in
         * arbitrary flash locations at 512K offsets.) */
        else if( ((PU8)ptrFwBase < (PU8)ptrTargetRegion) &&
                 ((PU8)ptrFwBase + regionSize > (PU8)ptrTargetRegion) )
        {
            /* Select the other region to make the erase/copy much simpler */
            HALI_FLASH_REGION_TYPE tmpRegion = targetRegion;
            targetRegion = oppositeRegion;
            oppositeRegion = tmpRegion;
            ptrTargetRegion = (PTR_FW_HEADER)haliFlashGetRegionAddress(targetRegion);
            regionSize = haliFlashGetRegionSize(targetRegion);
        }
        /* Lastly, check whether the firmware is running from the middle of
         * the target region (i.e. not from the beginning of the region).
         * This can happen when the IBR searches for a valid image
         * in arbitrary flash locations at 512k offsets. */
        if( ((PU8)ptrFwBase > (PU8)ptrTargetRegion) &&
            ((PU8)ptrFwBase < (PU8)ptrTargetRegion + regionSize) )
        {
            /* The firmware image starts in the middle of this region. This is
             * allowed only if there is at least one flash page between the start
             * of the region and the start of the image. Any less than that won't
             * allow erase-copy to take place in the flash. */
            HALI_FLASH_ERASE_BLOCK_TABLE flashEraseBlockTable;
            HALI_FLASH_STATUS flashStatus;
            U32 idx, flashSectorSize = 0;

            /* Query the erase block table to determine flash sector size */
            flashStatus = haliFlashGetEraseBlockTable(&flashEraseBlockTable);
            if( flashStatus != HALI_FLASH_SUCCESS )
            {
                if( haliLogCreateStringLogEntry(
                        &logStr,
                        HALI_LOG_LOCALE_CONFIG,
                        HALI_LOG_CLASS_CRITICAL,
                        "Error accessing flash" ) == TRUE )
                {
                    needToAddLogEntry = TRUE;
                }
                break;
            }

            /* Determine the flash sector size by finding the largest erase block.
             * Typically, there is only one erase block and the remainder are zero. */
            for (idx=0; idx < HALI_FLASH_ERASE_BLOCK_REGIONS; idx++)
            {
                flashSectorSize = MAX(flashSectorSize,
                                      flashEraseBlockTable.EraseBlock[idx].EraseBlockSize);
            }

            /* Now check of there is less than a sector's gap between the two
             * pointers. In practice, this should *never* be the case because
             * the Secure Boot's and bootloader's image detection only searches
             * on page boundaries anyway, but we still do this check just to be
             * certain. */
            if( (PU8)ptrFwBase - (PU8)ptrTargetRegion < flashSectorSize )
            {
                /* The firmware image is too close to the start of the region for
                 * copying the code to work successfully. If we're currently
                 * targeting the 2nd region, we can still fix this by retargeting
                 * to the 1st region, regardless of what it contains.
                 *
                 * However, if we're already targeting the 1st region, we cannot
                 * switch to the 2nd region because the firmware image potentially
                 * overlaps the beginning of the 2nd region. In this case, boot
                 * recovery is aborted and the user must resituate the image on
                 * a page boundary. */
                if( ptrTargetRegion > (PTR_FW_HEADER)haliFlashGetRegionAddress(oppositeRegion) )
                {
                    HALI_FLASH_REGION_TYPE tmpRegion = targetRegion;
                    targetRegion = oppositeRegion;
                    oppositeRegion = tmpRegion;
                    ptrTargetRegion = (PTR_FW_HEADER)haliFlashGetRegionAddress(targetRegion);
                    regionSize = haliFlashGetRegionSize(targetRegion);
                }
                else
                {
                    if( haliLogCreateStringLogEntry(
                            &logStr,
                            HALI_LOG_LOCALE_CONFIG,
                            HALI_LOG_CLASS_CRITICAL,
                            "Recovery image not on sector boundary" ) == TRUE )
                    {
                        needToAddLogEntry = TRUE;
                    }

                    break;
                }
            }
        }

        /* Verify the firmware header is valid */
        validateStatus = haliValidateFirmwareRegion( (PU32)ptrFwBase, regionSize, (PU32)ptrFwBase );
        if( validateStatus != HALI_FLASH_SUCCESS )
        {
            if( validateStatus == HALI_FLASH_INVALID_LENGTH )
            {
                /* Image length exceeds target write location */
                strcpy( logMsg, "Image size exceeds flash region" );
            }
            else if( validateStatus == HALI_FLASH_INVALID_IMG_CHECKSUM )
            {
                seciUpdateExtndAddAuthErrsMacro(authSts,
                                                SEC_STS_ADDTL_GENERIC_ERRORS,
                                                SEC_STS_CHKSUM_FAILED);
                strcpy( logMsg, "Recovery image checksum failed" );
            }
            else if( validateStatus == HALI_FLASH_INVALID_FW_SBR )
            {
                seciUpdateAuthImgCompTypeMacro(authSts, HALI_IMAGE_TYPE_SBR);
                seciUpdateExtndAddAuthErrsMacro(authSts,
                                                SEC_STS_ADDTL_SANITY_CHECK_ERRORS,
                                                SEC_STS_COMP_HEADER_NOTFOUND);
                strcpy( logMsg, "Image missing SBR subimage" );
            }
            else if( validateStatus == HALI_FLASH_INVALID_FW_MFG )
            {
                seciUpdateAuthImgCompTypeMacro(authSts, HALI_IMAGE_TYPE_MFG);
                seciUpdateExtndAddAuthErrsMacro(authSts,
                                                SEC_STS_ADDTL_SANITY_CHECK_ERRORS,
                                                SEC_STS_COMP_HEADER_NOTFOUND);
                strcpy( logMsg, "Image missing MFG subimage" );
            }
            else
            {
                strcpy( logMsg, "Running FW image is invalid" );
            }

            if( haliLogCreateStringLogEntry(
                    &logStr,
                    HALI_LOG_LOCALE_CONFIG,
                    HALI_LOG_CLASS_CRITICAL,
                    logMsg ) == TRUE )
            {
                needToAddLogEntry = TRUE;
            }
            break;
        }
        /* Validate flash table and SBR */
        validateStatus = haliValidateFtSbrInChainedImage( (PU32)ptrFwBase,
                                                          (PU32)ptrFwBase);
        if( validateStatus != HALI_FLASH_SUCCESS )
        {
            imagetype = HALI_IMAGE_TYPE_SBR;

            if( validateStatus == HALI_FLASH_INVALID_SBR_SIGNATURE )
            {
                strcpy( logMsg, "Invalid HW signature in SBR" );
            }
            else if( validateStatus == HALI_FLASH_INVALID_HW_SBR_TABLE )
            {
                strcpy( logMsg, "HW SBR size is invalid" );
            }
            else if( validateStatus == HALI_FLASH_INVALID_FW_SBR_TABLE )
            {
                strcpy( logMsg, "FW SBR size is invalid" );
            }
            else if( validateStatus == HALI_FLASH_INVALID_SBR_BOOT_ADDR )
            {
                strcpy( logMsg, "Invalid Boot Address in SBR" );
            }
            else if( validateStatus == HALI_FLASH_INVALID_IMG_CHECKSUM )
            {
                strcpy( logMsg, "SBR image checksum failed" );
            }
            else if( validateStatus == HALI_FLASH_INVALID_LENGTH)
            {
                strcpy( logMsg, "SBR and BL exceeds supported size" );
            }
            else if( validateStatus == HALI_FLASH_FAILURE )
            {
                strcpy( logMsg, "Flash lock not granted" );
            }
            else if( validateStatus == HALI_FLASH_INVALID_FT_VERSION )
            {
                imagetype = HALI_IMAGE_TYPE_FT_BL;
                strcpy( logMsg, "Flash table version is invalid" );
            }
            else if( validateStatus == HALI_FLASH_INVALID_FT_CHECKSUM )
            {
                imagetype = HALI_IMAGE_TYPE_FT_BL;
                strcpy( logMsg, "Flash table checksum validation failed" );
            }
            else if( validateStatus == HALI_FLASH_INVALID_FT_REG_LENGTH )
            {
                imagetype = HALI_IMAGE_TYPE_FT_BL;
                strcpy( logMsg, "Flash table regions overlap" );
            }
            else
            {
                strcpy( logMsg, "SBR validation failed" );
            }

            seciUpdateAuthImgCompTypeMacro(authSts, imagetype);
            seciUpdateExtndAddAuthErrsMacro(authSts,
                                            SEC_STS_ADDTL_SANITY_CHECK_ERRORS,
                                            SEC_STS_INVALID_COMP_SIZE);

            if( haliLogCreateStringLogEntry(
                    &logStr,
                    HALI_LOG_LOCALE_CONFIG,
                    HALI_LOG_CLASS_CRITICAL,
                    logMsg ) == TRUE )
            {
                needToAddLogEntry = TRUE;
            }
            break;
        }

        /* Image validation is complete; release flash lock so erase/write can
         * occur next */
        haliFlashUnlock( HALI_FLASH_ACCESS_READ );
        isFlashReadLocked = FALSE;


        /* Proceed to erase and copy the image into the target region, but only
         * if it's not already located in the target region */
        if( ptrFwBase != ptrTargetRegion )
        {
            /* Rather than erasing the entire region and copying the data,
             * the data is copied in small increments, only erasing a flash
             * page when we're about to write it. This ensures that a source
             * image already located within the target region will copy
             * correctly. */
            HALI_FLASH_STATUS status = HALI_FLASH_FAILURE;
            PU8 ptrSource = (PU8)ptrFwBase;
            HALI_FLASH_OFFSET dest = (U32)((PU8)ptrTargetRegion - (PU8)haliFlashGetFlashBaseAddress());
            const U32 INCREMENT = 1024; /* Advance in increments no greater than a page size. */

            while( ptrSource < (PU8)ptrFwBase + regionSize )
            {
                status = haliFlashEraseAndWrite( ptrSource, dest, INCREMENT );
                ptrSource += INCREMENT;
                dest += INCREMENT;

                if( status != HALI_FLASH_SUCCESS )
                {
                    break;
                }
            }

            if( status == HALI_FLASH_ERASE_FAILED )
            {
                if( haliLogCreateStringLogEntry(
                        &logStr,
                        HALI_LOG_LOCALE_CONFIG,
                        HALI_LOG_CLASS_CRITICAL,
                        "Flash erase failure" ) == TRUE )
                {
                    haliLogAddEntry(&logStr);
                }

                break;
            }
            else if( status == HALI_FLASH_WRITE_FAILED )
            {
                if( haliLogCreateStringLogEntry(
                        &logStr,
                        HALI_LOG_LOCALE_CONFIG,
                        HALI_LOG_CLASS_CRITICAL,
                        "Flash write failure" ) == TRUE )
                {
                    haliLogAddEntry(&logStr);
                }

                break;
            }
            else if( status != HALI_FLASH_SUCCESS )
            {
                /* This probably indicates an offset/length error.
                 * Unlikely to occur--may indicate algorithm problem. */
                if( haliLogCreateStringLogEntry(
                        &logStr,
                        HALI_LOG_LOCALE_CONFIG,
                        HALI_LOG_CLASS_CRITICAL,
                        "Flash copy failure" ) == TRUE )
                {
                    haliLogAddEntry(&logStr);
                }
                break;
            }
        }

        /* Fake the active FW image temporarily for rwBufferUpdateSbrAndBootloader */
        savedActiveFwImage = gFwBootInfo.ActiveFwImage;
        if( targetRegion == HALI_FLASH_FIRMWARE_COPY_1 )
        {
            gFwBootInfo.ActiveFwImage = HALI_INIT_FIRMWARE_IMAGE_1;
        }
        else
        {
            gFwBootInfo.ActiveFwImage = HALI_INIT_FIRMWARE_IMAGE_2;
        }
        /* We store identical copies of the image in both of the SBR regions,
         * which is consistent with how the normal update process works in
         * rwBufferWriteEnd(). */
        if( rwBufferUpdateSbrAndBootloader( RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE,
                                            HALI_FLASH_SBR_BOOTLOADER_1 )
                != HALI_FLASH_SUCCESS  ||
            rwBufferUpdateSbrAndBootloader( RW_BUFFER_ID_LOGICAL_FIRMWARE_ACTIVE,
                                            HALI_FLASH_SBR_BOOTLOADER_2 )
                != HALI_FLASH_SUCCESS )
        {
            if( haliLogCreateStringLogEntry(
                    &logStr,
                    HALI_LOG_LOCALE_CONFIG,
                    HALI_LOG_CLASS_CRITICAL,
                    "Failed to update SBR/bootloader" ) == TRUE )
            {
                haliLogAddEntry(&logStr);
            }
            gFwBootInfo.ActiveFwImage = savedActiveFwImage; /* Restore value before breaking */
            break;
        }
        gFwBootInfo.ActiveFwImage = savedActiveFwImage;

        /* As both the SBR regions consists of same image.
         * So, just verify contents of SBR region 1 only
         */
        validateStatus = haliValidateFirmwareSbr(HALI_FLASH_SBR_BOOTLOADER_1);
        if( validateStatus != HALI_FLASH_SUCCESS )
        {
            if( (validateStatus == HALI_FLASH_INVALID_FT_VERSION) ||
                (validateStatus == HALI_FLASH_INVALID_FT_CHECKSUM) ||
                (validateStatus == HALI_FLASH_INVALID_FT_REG_LENGTH) )
            {
                imagetype = HALI_IMAGE_TYPE_FT_BL;
            }
            else
            {
                imagetype = HALI_IMAGE_TYPE_SBR;
            }
            /* Log to FLASH */
            sprintf(logMsg, "FT/SBR/FMC check failed Sts:0x%x", validateStatus);
            if( haliLogCreateStringLogEntry(
                    &logStr,
                    HALI_LOG_LOCALE_CONFIG,
                    HALI_LOG_CLASS_CRITICAL,
                    logMsg ) == TRUE )
            {
                haliLogAddEntry(&logStr);
            }
            seciUpdateAuthImgCompTypeMacro(authSts, imagetype);
            seciUpdateExtndAddAuthErrsMacro(authSts,
                                            SEC_STS_ADDTL_SANITY_CHECK_ERRORS,
                                            SEC_STS_INVALID_COMP_SIZE);
            break;
        }

        if( haliRegsAccessSecBootIsEnabled() == TRUE )
        {
            /* Authenticate SBR component signature */
            authSts = seciBootAuthSignedImage( ptrTargetRegion, ptrTargetRegion, NULL, HALI_AUTH_SBR_IMAGE_COMP );
            /* Break if authentication failed */
            if( secIsAuthStatusSuccessMacro(authSts) == FALSE )
            {
                if( haliLogCreateStringLogEntry(
                        &logStr,
                        HALI_LOG_LOCALE_CONFIG,
                        HALI_LOG_CLASS_CRITICAL,
                        "Failed authenticating SBR signature" ) == TRUE )
                {
                    haliLogAddEntry(&logStr);
                }
                break;
            }
        }
        /* Reprogramming is successful -- add a log then reset the device */
        if( haliLogCreateStringLogEntry(
                &logStr,
                HALI_LOG_LOCALE_CONFIG,
                HALI_LOG_CLASS_INFO,
                "Boot recovery completed successfully" ) == TRUE )
        {
            haliLogAddEntry(&logStr);
        }

        /* Reaching this point means all recovery steps passed successfully */
        seciUpdateAuthStatusSuccessMacro(authSts);

        /* We need to do a reset that will cause HW to look for SBR.
         * We got into this function because no SBR was loaded, so if
         * we don't force hardware to look for it again,
         * we will do this over and over.
         */
        oemProcessResetType( OEM_RESET_TYPE_CHIP_RESET );

    } while (0);

    if( isFlashReadLocked == TRUE )
    {
        haliFlashUnlock( HALI_FLASH_ACCESS_READ );
    }

    if (needToAddLogEntry)
    {
        /* Any errors that exited the do while (0) loop before flash was unlocked
         * needs to have their log written now.
         * The logStr was filled out previously.
         */
        haliLogAddEntry(&logStr);
    }

    /* Inform hardware if firmware boot recovery has failed,
     * hence go into hardware recovery mode (so that new firmware can be flashed).
     */
    if( secIsAuthStatusSuccessMacro(authSts) == FALSE )
    {
        seciUpdateAuthStsSrcMacro(authSts, SEC_STS_SRC_FIRMWARE);
        seciUpdateAuthErrStsMacro(authSts, SEC_AUTH_ERR_STS_RECOVERY_AUTH_FAILED);
        /* Fail the Secure Boot and Reset Chip. Below function will not return */
        seciBootUpdateStatus(FALSE, authSts);
    }
}


/**
* @Name: locateChainedStatusImage()
*
* @Description: Searches the chained image for a FWSTATUS type
*             image
*
* @param PtrFwHeader - Ptr to Firmware header
*                      Structure(PTR_FW_HEADER).
*
* @return PTR_FWSTATUS_IMAGE - Ptr to the start of the
*                         Status image, unless it failed, then
*                         returns NULL.
*
******************************************************************************/
PTR_FWSTATUS_IMAGE locateChainedStatusImage(PTR_FW_HEADER PtrFwHeader)
{
    PTR_CHAINED_HEADER ptrChainedHeader;
    U32 maxFwSize = haliFlashGetRegionSize(HALI_FLASH_FIRMWARE_COPY_1);
    PTR_FWSTATUS_IMAGE ptrRetValue = NULL;

    /* Check for valid signature before looking at NextImageOffset */
    if( ( PtrFwHeader->Signature0 == MPI_FW_HEADER_SIGNATURE_0 ) &&
        ( PtrFwHeader->Signature1 == MPI_FW_HEADER_SIGNATURE_1 ) &&
        ( PtrFwHeader->Signature2 == MPI_FW_HEADER_SIGNATURE_2 ) )
    {
        ptrChainedHeader = (PTR_CHAINED_HEADER)PtrFwHeader;

        /* locate the chained image containing the status fields */
        while( !((ptrChainedHeader->NextImageOffset == 0x00000000) ||
                 (ptrChainedHeader->NextImageOffset == 0xFFFFFFFF)) )
        {
            /* Increment image pointer to point to next concatenated subimage */
            ptrChainedHeader = (PTR_CHAINED_HEADER)((U32)ptrChainedHeader +
                                                    (U32)(ptrChainedHeader->NextImageOffset));

            /* Sanity check the new image pointer. If the new image starts
             * outside the total possible firmware size, assume we have a
             * bad pointer to prevent a read exception */
            if( (U32)ptrChainedHeader - (U32)PtrFwHeader > maxFwSize )
            {
                break;
            }

            if( ptrChainedHeader->ImageIdentifier.ImageType == CONCAT_IMAGE_TYPE_FWSTATUS)
            {
                /* found the status image */
                ptrRetValue = ((PTR_FWSTATUS_IMAGE)((U32)ptrChainedHeader +
                                                    ptrChainedHeader->OffsetToContent));
                break;
            }
        }
    }

    return ptrRetValue;
}


/**
 * @Name: configureDebugPortFromSbr()
 *
 * @Description: This function programs the secure hardware CCR registers
 *               from the SBR offset 0xB4 to 0xB6 so that appropriate debug
 *               ports will be enabled or disabled
 *
 * @param[out] PtrCcrCfg - Updates with the latest CCR values that have been
 *                         programmed by FW from SBR. Passing NULL will skip
 *                         the parameter update.
 *
 * @return DBG_PORT_CFG_STS_SUCCESS on success or a
 *         DBG_PORT_CFG_STATUS error code otherwise
 *
 * @note If there is no active SBR, then debug port settings will not be changed
 *
 *****************************************************************************/
DBG_PORT_CFG_STATUS configureDebugPortFromSbr(
                        PU32 PtrCcrCfg
                        )
{
#if ( !RAMDEBUG )
    DBG_PORT_CFG_STATUS retStatus = DBG_PORT_CFG_STS_SUCCESS;

    if( seciBootGetActiveSbrHeader() == NULL )
    {
        /* Indicate no active SBR */
        retStatus = DBG_PORT_CFG_STS_NO_VALID_SBR;
    }
    else if( shaliSecBootDebugPortCfgFromSbr(
                    (PTR_SHALI_SEC_CCR_DBG_CFG)PtrCcrCfg
                   ) == FALSE )
    {
        /* Indicates a generic failure */
        retStatus = DBG_PORT_CFG_STS_FAIL;
    }

    return retStatus;
#else /* RAMDEBUG */

    /* For RAMDEBUG, there is no SMM to separately enable the debug ports */
    return DBG_PORT_CFG_STS_SUCCESS;
#endif /* RAMDEBUG */

}

/**
 * @Name: eventHistoryBufferConfigRead()
 *
 * @Description: This function reads event history buffer config page parameters
 *
 * @return HALI_CFG_SUCCESS : Success
 *         HALI_CFG_INVALID_PAGE_LENGTH : Invalid page
 *
 *****************************************************************************/
HALI_CFG_STATUS
eventHistoryBufferConfigRead(void)
{
    HALI_CFG_STATUS                     status;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG    offsetRdFlag = {0};
    U32                                 buffSize;
    PTR_HALI_EVENT_HISTORY_CFG          ptrEventHistoryBufferCfg = NULL;
    U8                                  numEventTypes;
    U8                                  numValidEvents = 0;
    U8                                  index;
    U8                                  i = 0;
    U32                                 eventsBitmap = 0;
    U32                                 invalidEventIndexBitmap = 0;

    /* Get the config page size */
    buffSize = oemGetCfgPageSize( HALI_MFG_CONFIG_EVENT_HISTORY_BUFFER );

    if (buffSize < sizeof(HALI_EVENT_HISTORY_CFG))
    {
        return HALI_CFG_INVALID_PAGE_LENGTH;
    }

    /* Read the config page parameters in local config page pointer */
    ptrEventHistoryBufferCfg = haliMalloc(HALI_MEMORY_ID_IMEM, buffSize);

    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;
    offsetRdFlag.Offset = 0;

    status = haliCfgReadBuffered( HALI_CFG_MFG_REGION,
                        HALI_MFG_CONFIG_EVENT_HISTORY_BUFFER,
                        offsetRdFlag,
                        (PU8)ptrEventHistoryBufferCfg,
                        buffSize,
                        NULL );

    if (status == HALI_CFG_SUCCESS)
    {
        /* Derive the number of event types supported */
        numEventTypes = buffSize/sizeof(HALI_EVENT_HISTORY_CFG);

        /* Check for invalid event buffer Ids
         * repeated buffer Ids will be discarded
         * logic good until 32 event types due to U32 type for eventsBitmap */
        for( index = 0; index < numEventTypes; index++)
        {
            if((1 << ptrEventHistoryBufferCfg[index].BuffId) & eventsBitmap)
            {
                /* Buffer Id repeating in the config page
                 * index corresponding to the repeating buffer id captured in invalidEventIndexBitmap */
                invalidEventIndexBitmap |= 1 << index;
                FW_TRACE2_MACRO(HALI_TRACE_SEVERITY_INFO,
                                FW_TRACE_STR_INVALID_EVENT_BUFFER_ID,
                                FW_TRACE_MASK_GENERAL,
                                ptrEventHistoryBufferCfg[index].BuffId, index);
            }
            else
            {
                /* increment the valid event types count */
                numValidEvents++;
                /* update the valid event types bitmap */
                eventsBitmap |= 1 << ptrEventHistoryBufferCfg[index].BuffId;
            }
        }
        /* Memory allocation for the global pointer */
        gEventHistoryBufferCfgPage.PtrEventHistoryConfig = haliMalloc(HALI_MEMORY_ID_IMEM,
                                                                      numValidEvents * sizeof(HALI_EVENT_HISTORY_CFG));

        if(gEventHistoryBufferCfgPage.PtrEventHistoryConfig)
        {
            /* capture the number of valid event types read from the config page E024 */
            gEventHistoryBufferCfgPage.NumEventTypes = numValidEvents;

            /* Copy only the valid event config parameters from local to global pointer
             * ignore the events corresponding to indexes that were marked invalid */
            for(index = 0; index < numEventTypes; index++)
            {
                if(!((1 << index) & invalidEventIndexBitmap))
                {
                    gEventHistoryBufferCfgPage.PtrEventHistoryConfig[i].BuffSize = ptrEventHistoryBufferCfg[index].BuffSize;
                    gEventHistoryBufferCfgPage.PtrEventHistoryConfig[i].BuffFlag = ptrEventHistoryBufferCfg[index].BuffFlag;
                    gEventHistoryBufferCfgPage.PtrEventHistoryConfig[i].BuffId = ptrEventHistoryBufferCfg[index].BuffId;
                    i++;
                }
            }
        }
    }

    /* free the memory allocated for the local config page pointer */
    if(ptrEventHistoryBufferCfg != NULL)
    {
        haliFree(ptrEventHistoryBufferCfg);
    }

    return status;
}
