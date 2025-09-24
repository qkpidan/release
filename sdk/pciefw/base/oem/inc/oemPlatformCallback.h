/***************************************************************************
 *                                                                         *
 *  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  oemPlatformCallback.h
 *          Title:  OEM API's for PLATFORM CALLBACK
 *     Programmer:  Shankar More
 *  Creation Date:  September 01, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  ------------------------------------------------------
 *  08/02/24  SH   DCSG01770431: Replaced non breaking space character to regular space character
 *  09/03/24  VPK  DCSG01744004: Added declaration for oemGetMpiMgmtAccessCtrlPage
 *  08/06/24  SYI  DCSG01771968: CSET DCSG01757168: Add new function oemGetSupExtEpP2PConfig
 *  08/01/24  SH   DCSG01765552: Added oemGetStationConfigPage that access
 *                               page specific config needed for per station timeout support
 *  07/31/24  SH   DCSG01769494: Reverted DCSG01765552
 *  07/23/24  SH   DCSG01765552: Added oemGetStationConfigPage that access
 *                                page specific config needed for per station timeout support
 *  07/22/24  SYI  DCSG01757168: Add new function oemGetSupExtEpP2PConfig
 *  03/07/24  LT   DCSG01618364: Declare new function oemGetBplaneStatus
 *  02/12/24  KB   DCSG01599723: Add OEM prototype to read SMAPI PCIe Capability
 *                               Access Configuration Page(E023)
 *  04/24/23  SYI  DCSG01465652: Remove Atlas1 fabric read pages routines
 *  02/23/23  SS   DCSG01412914: Add OEM prototype for SBR handling
 *  02/15/23  GH   DCSG01373140: Remove code for Ethernet support
 *  02/02/23  LT   DCSG01314161: Declare oemGetPcieMgrVdspMappingPage
 *  11/02/22  SYI  DCSG01352580: Added oemGetSmApiAccessPage prototype
 *  10/26/22  GH   DCSG01319783: Move ARM_EXCEPTION_T to haliArm.h
 *  03/24/22  MS   DCSG01131506: CSET DCSG01113394: Added oemGetDmaMiscCfgPage
 *                               to get DMA Misc Settings configuration page.
 *  02/11/22  SYI  DCSG01139519: CSET DCSG01005514 Renamed page 0xEE30 from
 *                               DomainList to FabricOpt
 *  01/17/22  SAN  DCSG00987099: Add OEM prototype for PCIe link state change event
 *  06/10/21  SAN  DCSG00933020: Add OEM prototype for RLUT full notification
 *  04/29/21  SAN  DCSG00951127: CSET DCSG00305997: Add functions to return
 *                               FW & SES versions
 *  04/16/21  DC   DCSG00815508: Add config pages to support fabric
 *  02/25/21  PS   DCSG00673834: Update oemGetNonVolatileCfgPage for Atlas2
 *  11/18/19  PS   PEXSW-1370: Added oemGetNonVolatileCfgPage to get
 *                 non-volatile config page
 *  06/10/19  MS   PEXSW-323: Added PLDM support config pages
 *  05/24/19  PU   PEXSW-1203: Add doxygen module description.
 *  04/03/19  PU   PEXSW-1037: Coverity Fix for 22371 - Modified formal
 *                 parameter to pointer due to large size of structure.
 *  01/30/18  KAM  SCGCQ01576122: Add support for a byte pool for MCPU messaging.
 *  11/22/17  VHM  SCGCQ01513633: Support MCTP discovery over PCIe VDM.
 *                 Added MCTP PCIe discovery page API declaration.
 *  07/03/17  VHM  SCGCQ01233847: Add MCTP cfg read APIs declaration.
 *  05/10/17  DJG  SCGCQ01332193: Restored NetX and Telnet server support.
 *  01/24/17  JM   SCGCQ01214234: Updated oemGetIstwiChannelConfigPage() to
 *                 return whole Istwi config page.
 *  12/09/16  BP   SCGCQ01213755: Replaced SAS_ADDRESS struct with U64.
 *  11/07/16  BP   SCGCQ01092266: Updated function header comments.
 *  10/12/16  JM   SCGCQ01176750: Added oemGetGpioPinCfgPage().
 *  08/29/16  BP   SCGCQ01170352: Updated doxygen comments.
 *  08/30/16  KAM  SCGCQ01171343: Removed oemGetEnablePhyAndRoutingAttributePage()
 *  08/29/16  BP   SCGCQ01170352: Minor doxygen updates.
 *  06/29/16  BP   SCGCQ01043991: Removed oemGetExternalMemoryControllerPage().
 *  06/07/16  KAM  SCGCQ01110325: Remove connector info page.
 *  06/07/16  KAM  SCGCQ01040605: Remove port layer code
 *  05/11/16  BP   SCGCQ01040143: Cleaned up config page retrieval.
 *  04/28/16  BP   SCGCQ01040999: Added oemGetCliCfgPage().
 *  04/19/16  BP   SCGCQ01051249: Cleaned up Doxygen tags.
 *  03/28/16  JM   SCGCQ01040107: Modify SGPIO config page to contain an
 *                 SGPIO block number and utilize single config page ID.
 *  02/20/16  SAN  SCGCQ00868570: Add functions for PCIe Manager config pages
 *  08/17/15  BP   SCGCQ00903158: Added oemGetGpioCfgPage() for GPIO.
 *  08/11/15  JM   CGCQ00899994: Remove obsolete routines and naming.
 *                 Support for LED pattern generation on Dragon.
 *  02/24/15  KAM  Initial version for Tiger based on Cub
 *
 *
 * Description
 * ------------
 *  This file contains API which will be called from the HAL layer and which OEM
 *  can implement to Customize the Platform behavior.
 *
 *  Steps for DEVICE/MODULE INITIALIZATION:
 *
 * -# Get the initialization data from manufacturing config page.
 * -# API for getting data from the manufacturing config page is wrapped by an
 *    OEM API e.g. oemGetSasAddressPage. OEM can choose to change the data in
 *    this API.
 * -# The above data is passed to the hali API for initialization.
 *
 * DETAILS of MANUFACTURING CONFIG PAGE MANAGEMENT:
 *
 * -# Page data is loaded from flash.
 * -# Page data can be changed by modifying and flash a new
 *    Manufacturing Image.
 * -# Users can also directly choose to change data in this OEM
 *    code by switching for specific page whose data needs to be
 *    changed.
 *-------------------------------------------------------------------------
 */

#ifndef _OEM_PLATFORM_CALLBACK_H_
#define _OEM_PLATFORM_CALLBACK_H_

#include "haliSgx.h"
#include "pmgTypes.h"   // For PCIe Manager config page support
#include "pmgApi.h"
#include "haliSpiDevice.h"
#include "haliPcie.h"


/** @addtogroup oemCallback OEM Callback API
 *
 *  OEM Callback API contains functions called from HAL layer that an OEM
 *  can implement to Customize the Platform behavior.
 *  @{ */

/* Memory IDs for available memory pools.
 * OEM can choose to change this. */
#define HALI_MEMORY_ID_IMEM      (0x00)    /**< Internal memory - main/default pool */
#define HALI_MEMORY_ID_MCPU_MSG  (0x01)    /**< Internal memory - MCPU Messaging */

/** The size of the byte pool (in bytes) to create for MCPU messaging.
  * Note that the internal memory byte pool (IMEM) and the MCPU messaging
  * byte pool are both allocated from internal RAM.
  *
  * MCPU messages range in size and can have at most 255 outstanding messages at a time
  * (based on RequestTag size) so 100K of memory would support approximately
  * 255 messages which were 375 bytes each (need a PMG_MCPU_MSG_CONTEXT (approx 24
  * bytes) per outstanding message). The maximum size of a message is
  * approximately 13K (an MCPU message can have a max of 256 packets each containing
  * 52 bytes of payload).
  */
#define HALI_MEMORY_MCPU_MSG_POOL_SIZE_BYTES  (1024 * 100)  /**< 100 kilobytes */


/** Default Data for ISTWI multi-channel page. */
#define MFG_CONFIG_DEFAULT_ISTWI_DATA \
{\
    HALI_CFG_PAGE_DEF_CHANNELS,\
    HALI_CFG_PAGE_DEF_SPIKE_FILTER,\
    HALI_CFG_PAGE_DEF_CLK_DIVIDER,\
    HALI_CFG_PAGE_DEF_WAIT_TIMER,\
    HALI_CFG_PAGE_DEF_SDA_SETUP,\
    HALI_CFG_PAGE_DEF_SDA_HOLD,\
    HALI_CFG_PAGE_DEF_SCL_HIGH,\
    HALI_CFG_PAGE_DEF_SCL_LOW \
}

/** Oem reset type is defined for application to perform various types of reset.
 *  If application wishes to use default reset type it can choose between
 *  Chip Reset/Watchdog Reset. Reset specific to operations like microcode
 *  update, fault occurred can be handled differently than the default reset
 *  type.
 *  Note: Oem can add their own reset type here.
 */
typedef enum _OEM_PLATFORM_RESET_TYPE
{
    /** Chip Reset - IO's going on with other end devices will be affected */
    OEM_RESET_TYPE_CHIP_RESET,

    /** ARM Reset - IO's going on with other end devices will not be affected */
    OEM_RESET_TYPE_ARM_RESET,

    /** Microcode has been upated and host has requested reset. Type of reset
     *  needed can be chosen by the OEM.
     */
    OEM_RESET_TYPE_MICRO_CODE_UPDATE,

    /* Manufacturing data has been upated and host has requested reset.
     * Type of reset needed for the manufacturing update can be chosen by the OEM.
     * Recommended reset type is hard reset, reason is, certain configurations
     * need hard reset to come into effect, for example, expander SAS address.
     */
    OEM_RESET_TYPE_MFG_DATA_UPDATE,

    /** Firmware has hit fault. Type of reset needed can be chosen by the OEM */
    OEM_RESET_TYPE_FW_FAULT,

    /** Concatenated download has completed and host has requested reset.
     *  As a guideline, for firmware + non-unit specific data use case, ARM reset
     *  is suffucient.
     *  OEM needs to choose type of reset depending on platform specific requirements.
     */
    OEM_RESET_TYPE_CONCAT_UPDATE

}OEM_PLATFORM_RESET_TYPE, *PTR_OEM_PLATFORM_RESET_TYPE;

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
 * @return #U32: oem Boot Cause
 *
 ******************************************************************************/
U32 oemGetResetType(void);


/**
 * @Name:   oemGetPlatformActiveFwVersion()
 *
 * @Description:  Provide the currently active FW version, specified by the platform
 *
 * @param PtrFwVer - Pointer to a FW_VERSION structure to contain FW version
 *
 *****************************************************************************/
void oemGetPlatformActiveFwVersion( FW_VERSION *PtrFwVer );


/**
 * @Name:   oemGetPlatformSesVersion()
 *
 * @Description:  Provide the SES library version, specified by the platform
 *
 * @param PtrFwVer - Pointer to a FW_VERSION structure to contain SES libary
 *                   version. Version will be 0 if SES is not supported.
 *
 *****************************************************************************/
void oemGetPlatformSesVersion( FW_VERSION *PtrSesVer );


/**
 * @Name:   oemInitPreLaunchRtos()
 *
 * @Description:  This is the first OEM function which will be called at the
 *                time of boot up, for OEM to perform platform specific
 *                initialization. Immediately after this call, OS is launched by
 *                the main function.
 *
 * @param   PtrBootInitInfo - Structure containing information related to
 *                           boot-up.
 *
 *****************************************************************************/
void oemInitPreLaunchRtos(PTR_HALI_INIT_BOOT_INFO PtrBootInitInfo);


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
U32 oemGetCfgPageSize( U32 PageId );


/**
 * @Name:   oemGetEnclosureLogicalIdConfigPage()
 *
 * @Description:  API returns a pointer to the page global data containing
 *                Enclosure logical ID.
 *                OEM can choose to change the global data returned by this API..
 *                Unless it is NULL, the pointer parameter will always be
 *                populated with a valid value. If the config page could not be
 *                retrieved, a default value is used and HALI_CFG_DEFAULT_VAL
 *                status is returned.
 *
 * @param PtrEnclLogicalIdConfig - Pointer to enclosure logical ID configuration data
 *                                 to be populated from the config page or, if no
 *                                 config page is available, with a default value
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetEnclosureLogicalIdConfigPage(
        PTR_HALI_MFG_CONFIG_ELI PtrEnclLogicalIdConfig,
        U32 BuffSize );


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
 *                       defualt value.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetSasAddressPage( PU64 PtrExpSasAdd, U32 BuffSize );


/**
 * @Name:   oemGetManufacturingInfoPage()
 *
 * @Description:  API returns a pointer to the page global data containing the
 *                manufacturning info data.
 *                OEM can choose to change the global data returned by this API.
 *
 * @param PtrMfgInfo - Pointer to manufacturning info data to be populated from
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
    U32 BuffSize );


/**
 * @Name:   oemGetIstwiChannelConfigPage()
 *
 * @Description:  API returns the ISTWI channel configuration
 *                page data. OEM can choose to change the global
 *                data returned by this API.
 *
 * @param PtrIstwiChannel - Pointer to buffer to copy Istwi
 *                        Config page.
 * @param BuffSize - Size of buffer in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 *****************************************************************************/
HALI_CFG_STATUS oemGetIstwiChannelConfigPage(
    PTR_HALI_MFG_CONFIG_ISTWI PtrIstwiChannel,
    U32 BuffSize );


/**
 * @Name:   oemMemoryConfigure()
 *
 * @Description: OEM callback function to create byte pools to
 *             perform dynamic memory allocations.
 *
 * @param PtrFirstUnusedMemory - Address of first unused memory.
 *
 * @return PTR_HALI_BYTE_POOL_TABLE  Pointer to a structure indicating the number of
 *         byte pools created and the information about
 *         individual pool.
 *
 *****************************************************************************/
PTR_HALI_BYTE_POOL_TABLE oemMemoryConfigure( void * PtrFirstUnusedMemory );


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
                              U32 NumOfArbitraryRegSets );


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
                                       U32 BuffSize );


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
                                       U32 BuffSize );


/**
 * @Name:         oemPostInit()
 *
 * @Description:  OEM callback for post-initialization work
 *
 *****************************************************************************/
void oemPostInit( void );


/**
 * @Name: oemInitEnd()
 *
 * @Description: OEM callback for tasks at end of initialization.
 *
 *****************************************************************************/
void oemInitEnd( void );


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
void oemWatchdogHandler( void );


/**
 * @Name:   oemHeartbeatHandler()
 *
 * @Description: This OEM callback function is called from the heartbeat
 *               handler.  This callback was set up by registration via
 *               haliHeartbeatRegisterCallback().
 *
 * @param EnableHeartbeat - #TRUE = Up pulse, #FALSE = Down pulse
 *
 * @note The EnableHeartbeat parameter will toggle between #TRUE and #FALSE from
 *        one call to the next.
 *
 *****************************************************************************/
void oemHeartbeatHandler( BOOL EnableHeartbeat );


/**
 * @Name:   oemExceptionHandler()
 *
 * @Description: This is OEM callback function called from the exception
 *               handler.
 *
 * @param Exception    - Exception Type.
 *                       Possible exception types are
 *
 *                       - #ARM_UNDEFINED_EXCEPTION = 0x01
 *                       - #ARM_SWI_INTERRUPT       = 0x02
 *                       - #ARM_PREFETCH_EXCEPTION  = 0x03
 *                       - #ARM_ABORT_EXCEPTION     = 0x04
 *                       - #ARM_RESERVED_EXCEPTION  = 0x05
 *
 *
 * @param PtrRegfile - Pointer to structure containing the CPU register dump
 *
 * @note    This routine will be called with an #ARM_ABORT_EXCEPTION or
 *          an #ARM_PREFETCH_EXCEPTION if internal memory is configured to
 *          abort on ECC errors and one occurs.
 *
 * @see oemEccErrorCallback() for additional details.
 *
 *****************************************************************************/
void oemExceptionHandler( ARM_EXCEPTION_T Exception, REGFILE *PtrRegfile );


/**
 *
 * @Name:   oemWakeOnLanCallback()
 *
 * @Description:  This is wake On LAN OEM callback API.
 *
 * @param dummy  Unused parameter.
 *
 * @note - This function is called from the Wake On LAN ISR. Avoid using any blocking
 *         function calls or CPU intensive processing.
 ******************************************************************************/
void oemWakeOnLanCallback( void * dummy );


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
void oemEccErrorCallback( PTR_HALI_ECC_BANK_ERR_DETAILS PtrEccErrDetails );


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
                                     U32 BuffSize );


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
                                  U32 BuffSize );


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
                                HALI_ECC_ERROR_TEST_STATUS EccErrorTestStatus );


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
                                   U32 BuffSize );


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
 ******************************************************************************/
HALI_CFG_STATUS oemGetGpioPinCfgPage( PTR_HALI_GPIO_PIN_CFG_PAGE PtrGpioPinCfgPage,
                                      U32 BuffSize );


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
                                  U32 BuffSize );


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
                                    U32 BuffSize );


/**
 * @Name:   oemProcessResetType()
 *
 * @Description: This function can be used by the application to perform various
 *               types of reset. e.g.
 *               -# Chip Reset - IO's going on with other end devices will be
 *                  affected
 *               -# ARM Reset - IO's going on with other end devices will not be
 *                  affected
 *               -# Application specific reset e.g. Micro Code update.
 *
 * @param ResetType : Reset type is defined for application to perform various
 *                   types of reset. If application wishes to use default reset
 *                   type it can choose between Chip Reset or ARM Reset.
 *                   Reset specific to operations like microcode update, fault
 *                   occurred etc can be implemented by the oem as per their
 *                   needs.
 *
 ******************************************************************************/
void oemProcessResetType( OEM_PLATFORM_RESET_TYPE ResetType );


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
HALI_CFG_STATUS oemGetInquiryVPDPage83Info( PU8 PtrInquiryData, U32 BuffSize );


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
 * @note This callback function could be called very early during
 *      initialization process, therefore, there could be restrictions
 *      on the work that can be done in this callback.
 *
 ******************************************************************************/
void oemDependencyCheckFailure( PTR_HALI_DEP_CONTEXT PtrContext,
                                HALI_DEP_MODULE_ID Module,
                                HALI_DEP_MODULE_DEPENDENCY_LIST ExpectedDependencyList );


/**
 * @Name:   oemLogDecodeEntry()
 *
 * @Description:    This API decodes the log entry with OEM
 *             Locale and copies it into decode buffer which is
 *             passed as input parameter.
 *
 * @param PtrDecodeLog  Pointer to buffer where decode data
 *                     will be stored for given log entry.
 * @param PtrBufSizeRemaining   Pointer to size of decode buffer
 *                            available.
 * @param  PtrLogEntry Pointer to OEM Log Entry.
 * @param  DecodeMode  Decode mode for given log entry.
 *
 * @return  U32 - Size of decode data copied into PtrDecodeLog
 *
 * @note Currently implemented as stub
 *
 *****************************************************************************/
U32 oemLogDecodeEntry( char * PtrDecodeLog, PU16 PtrBufSizeRemaining, PU8 PtrLogEntry,
                       U8 DecodeMode );

/**
 * @Name:   oemGetTraceString()
 *
 * @Description:  This function allows caller to get OEM trace
 *             string for given string index.
 *
 * @param  StringIndex - trace string index.
 *
 * @return  char * - Pointer to trace string for given
 *          string index.
 *
 *****************************************************************************/
char * oemGetTraceString( U16 StringIndex );


/**
 * @Name:   oemGetMaxTraceStrings()
 *
 * @Description:  This function allows caller to know count of
 *             max OEM trace strings.
 *
 * @retval  #U32 - Max number of OEM trace strings.
 *
 *****************************************************************************/
U32 oemGetMaxTraceStrings( void );


/**
 * @Name: oemGetSystemClock()
 *
 * @Description: This is the oem routine for obtaining a real-time clock
 *               value if available.
 *
 * @param PtrSystemClock (OUT) - The value of the system clock expressed as the
 *                               number of milliseconds since the Unix epoch
 *
 * @return #HALI_SYSCLOCK_STATUS - A success or failure indication.  If success
 *                                then SystemClock contains the current value
 *                                of the real-time clock.
 *
 *****************************************************************************/
HALI_SYSCLOCK_STATUS oemGetSystemClock( PU64 PtrSystemClock );


/**
 * @Name: oemSetSystemClock()
 *
 * @Description: This is the oem routine for setting a real-time clock if
 *               available.  This is called by haliOsSetSystemClock() if
 *               the UpdateFwSysClockOnly parameter is #FALSE.
 *
 * @param SystemClock (IN) - The value of the system clock expressed as the number
 *                           of milliseconds since the Unix epoch
 *
 * @return #HALI_SYSCLOCK_STATUS - A success or failure indication.  If success
 *                                then the hardware RTC was set to the value
 *                                of SystemClock.
 *
 *****************************************************************************/
HALI_SYSCLOCK_STATUS oemSetSystemClock( U64 SystemClock );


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
                                               U32 BuffSize );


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
    U32 BuffSize );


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
        U32 BuffSize );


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
        U32 BuffSize );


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
                             U8  BoolLinkState );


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
void oemPcieHostPortRlutFull( U32 PortNum );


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
                                   U32 BuffSize );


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
HALI_CFG_STATUS oemGetMctpIstwiCfgPage(
    PTR_HALI_MFG_CONFIG_MCTP_ISTWI PtrMctpIstwiCfgPage,
    U32 BuffSize );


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
    U32 BuffSize );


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
                                   U32 BuffSize );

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
    U32 BuffSize );


/**
 * @Name:   oemGetNonVolatileCfgPage()
 *
 * @Description:  Obtains the Non- Volatile config
 *                page.
 *
 * @param PtrNonVolatilePage - Pointer to a buffer to be allocated by the
 *                     calling funtion. This buffer will be populated
 *                     with SPI devices info from the non volatile config page.
 * @param BuffSize - Size of the allocation of the first parameter in bytes.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS oemGetNonVolatileCfgPage(
    PTR_SPI_NON_VOLATILE_PAGE PtrNonVolatilePage,
    U32 BuffSize );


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
                                U32 BuffSize );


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
BOOL oemGetBplaneStatus( U32 LaneNum);


/**
 *
 * @Name:         oemBplaneProcessNpemCmd
 *
 * @Description:  This routine calls the platform backplane NPEM command handler
 *
 * @param LaneNum  : Starting physical lane number of the connector
 *                   to manage the backplane slot.
 * @param RegValue : NPEM command TLP value.
 *
 *****************************************************************************/
void oemBplaneProcessNpemCmd( U32 LaneNum,  U32 RegValue );


/**
 * @Name:           oemBplaneProcessVmdCmd
 *
 * @Description:    This routine calls the platform backplane Vmd command handler
 *
 * @param LaneNum:  Lane number on Atlas
 * @param LedState: LedState value got from the host
 * @param boolVmdEn: Interpret AI & PI fields in Slot Control as VMD
 *                   LED pattern (True) or PCIe defined LED behavior (False)
 *
 *****************************************************************************/
void oemBplaneProcessVmdCmd( U32 LaneNum,  U32 LedState, U8 boolVmdEn );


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
    );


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
    );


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
    );


/**
 * @Name:   oemDsSBRHandler()
 *
 * @Description:  Oem handler function for the DS SBR event
 *
 * @param Port - Port number on which SBR even has happened
 * @param Set  - When TRUE SBR bit is being set; when FALSE
 *               SBR bit is being cleared
 *
 ******************************************************************************/
void oemDsSBRHandler(
    U8 Port,
    BOOL Set
    );


/**
 * @Name:   oemMaxDeassertDelay()
 *
 * @Description:  Oem API to get the max deassert delay in ms
 *
 * @param Mask - Mask for the ports for which the max delay is needed.
 *
 * @return :     returns the max PERST deassert delay in ms
 *
 ******************************************************************************/
U32 oemMaxDeassertDelay(
    PU32 Mask
    );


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
    );

#endif /** @} */
