/***************************************************************************
 *                                                                         *
 *  (c) 2008-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliPlatformInterface.h
 *          Title:  HALI API's for PLATFORM CUSTOMIZATION
 *     Programmer:  Kevin Mocklin
 *  Creation Date:  February 24, 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date        Who  Description
 *  ----------  ---  ------------------------------------------------------
 *  06/17/24    KS   DCSG01685394: Add forced ecc test skipped field to HALI_INIT_BOOT_INFO
 *  03/20/24    SS   DCSG01634770: Update OEMFamilyId in HALI_INIT_BOOT_INFO
 *  10/10/23    JA   DCSG01578007: Revert DCSG01566531 changes
 *  09/19/23    JA   DCSG01566531: CSET DCSG01557328: Add RecoveryFromFmc flag
 *                                 in HALI_INIT_BOOT_INFO
 *  11/17/22    KB   DCSG01363617: API updates for security code refactoring
 *  02/10/22    AD   DCSG01136173: Add security data structure, passed from IBR
 *  04/14/21    CA   DCSG00904892: Add sbr signing and fw sbr index table to existing SBR
 *  01/25/21    PS   DCSG00816293: Update OCMTestResult in HALI_INIT_BOOT_INFO
 *  12/18/20    PS   DCSG00420140: Update Slice0/Slice1 in HALI_INIT_BOOT_INFO
 *  03/25/20    SR   DCSG00092199: The HALI_BITMAP_CLEAR definition is incorrect
 *  05/24/19    PU   PEXSW-1203: Add doxygen module description.
 *  04/03/19    VP   PEXSW-1036: Fix Coverity CID: 22365 by increasing
 *                   the general-purpose bitmap to 192 bits.
 *  04/17/18    KAM  SCGCQ01719904: Add TimeAtLoaderStartMicroSec to
 *                   HALI_INIT_BOOT_INFO
 *  02/06/18    BP   SCGCQ00997156: Corrected HALI_BITMAP_IS_ANY_BIT_SET.
 *  01/11/18    BP   SCGCQ01488564: Changed FwUpdateMode to FwRecoveryMode
 *  01/13/16    BH   SCGCQ01218680: added DataAbortOccurred bit
 *  08/30/16    KAM  SCGCQ01171343: Removed unreferenced and obsolete phy
 *                   related code.
 *  08/29/16    BP   SCGCQ01170352: Updated Doxygen for Atlas and removed
 *                   obsolete phymap defines/macros.
 *  06/29/16    BP   SCGCQ01043991: Revamped HALI_INIT_BOOT_INFO and removed
 *                   haliInitCfgXmem() and haliInitCfgSASAddress().
 *  05/18/16    SS   SCGCQ01040991: Enabled haliInitCfgManufacturingInfo().
 *  02/04/16    KAM  SCGCQ01024657: Add FwUpdateMode field to HALI_INIT_BOOT_INFO
 *  11/18/15    JTC  SCGCQ00897913: Enable reading config pages from persistent memory.
 *  08/25/15    JM   SCGCQ00903035: Fix compiler warning by removing duplicate
 *                   code added with the generic bitmap support.
 *  08/11/15    JM   SCGCQ00899994: Added generic bitmap support for LED
 *                   pattern generation on Dragon.
 *  02/24/15    KAM  Initial version.
 *
 *
 * Description
 * ------------
 *  This file contains HAL API which will be called from the OEM layer and which
 *  OEM can implement to Customize the Platform behavior.
 *
 *------------------------------------------------------------------------------
 */
#ifndef _HALI_PLATFORM_INTERFACE_H_
#define _HALI_PLATFORM_INTERFACE_H_

/** @addtogroup haliPlatformInterface  Platform Customization API
 *
 *  Platform Customization API contains functions called from OEM Layer that an OEM
 *  can implement to customize platform behavior.
 *
 *  @{ */


/** Enum types explaining the cause for boot-up. */
typedef enum _HALI_INIT_BOOT_CAUSE_
{
    /* Because these values are used in logging, they should be explicitly
     * assigned and not exceed 8 bits (i.e. 0x00 - 0xFF). */

    /** Unknown reset condition. Occurs when no reset indication is retrieved
     *  from HW status registers. */
    HALI_INIT_BOOT_CAUSE_UNKNOWN           = 0x00,
    /** Power-on (cold boot) reset */
    HALI_INIT_BOOT_CAUSE_PWR_ON_RESET      = 0x01,
    /** Watchdog timer reset */
    HALI_INIT_BOOT_CAUSE_WATCHDOG_RESET    = 0x02,
    /** PSB ResetAdapterReq Reset */
    HALI_INIT_BOOT_CAUSE_ADAPTER_REQ_RESET = 0x03,
    /** PSB IOP reset */
    HALI_INIT_BOOT_CAUSE_IOP_RESET         = 0x04,
    /** CCR register reset */
    HALI_INIT_BOOT_CAUSE_CCR_RESET         = 0x05,
    /** Core Sight debug reset */
    HALI_INIT_BOOT_CAUSE_CORESIGHT_RESET   = 0x06,
    /** Debug reset */
    HALI_INIT_BOOT_CAUSE_DEBUG_RESET       = 0x07,
    /** Multiple reset conditions. Occurs when multiple indications are retrieved
     *  simultaneously from HW status registers. */
    HALI_INIT_BOOT_CAUSE_MULTIPLE          = 0xFF
}HALI_INIT_BOOT_CAUSE;

/** Enum types for current running image. */
typedef enum _HALI_INIT_FIRMWARE_IMAGE_
{
    HALI_INIT_FIRMWARE_IMAGE_BOOT,  /**< Boot loader image */
    HALI_INIT_FIRMWARE_IMAGE_1,     /**< Firmware image 1 */
    HALI_INIT_FIRMWARE_IMAGE_2,     /**< Firmware image 2 */
    HALI_INIT_FIRMWARE_IMAGE_RAM,   /**< Executing a RAM based image */
    HALI_INIT_FIRMWARE_UNKNOWN,     /**< Unable to determine the image */
}HALI_INIT_FIRMWARE_IMAGE;

/** Boot info structure. This structure will be populated by the boot loader and
 *  will be passed to the entry function of the fw and also to the
 *  oemInitPreLaunchRtos() API.
 */
typedef struct _HALI_INIT_BOOT_INFO_
{
    U32 Reserved6;                /**< Reserved. */
    U32 Reserved5;                /**< Reserved. */
    U16 Reserved4;                /**< Reserved. */
    U16 OEMFamilyId;              /**< OEM Family Id of the active firmware */
    U32 *PtrSecData;              /**< Security Data passed from IBR, includes CDI and DI */
    U32 TimeAtLoaderStartMicroSec; /**< The time in microseconds elapsed when bootloader starts */

    U64 Slice0DblBitErrData;       /**< Double bit error data for Slice0 write-read
                                   * RAM test
                                   */
    U64 Slice1DblBitErrData;       /**< Double bit error data for Slice1 write-read
                                   * RAM test
                                   */
    U64 ForcedSlice0DblBitErrData; /**< Double bit error data for Slice0 forced
                                   *   error RAM test
                                   */
    U64 ForcedSlice1DblBitErrData; /**< Double bit error data for Slice1 forced
                                   *  error RAM test
                                   */
    U8  ForcedEccTestSkipped: 1;   /**< Marker for when Force ECC test is intentionally skipped */
    U8  Reserved2           : 7;  /**< Reserved. */
    U8  OCMTestResult;            /**< Save the OCM test result if miscompare seen */
    U8  DataAbortExpected   : 1;  /**< Flag to indicate that an ARM data abort
                                   *   exception is expected. This is used by
                                   *   the exception handler to return to the
                                   *   calling function.
                                   */
    U8  FwRecoveryMode      : 1;  /**< Flag to indicate that firmware recovery
                                   *   mode is active. Recovery mode is invoked
                                   *   when the bootloader is unable to locate
                                   *   a valid firmware image in the expected
                                   *   locations or when no SBR is loaded by
                                   *   the hardware. If no SBR is loaded, then
                                   *   either the firmware image was executed by
                                   *   the hardware from the beginning of flash
                                   *   or an external utility placed the image
                                   *   somewhere and instructed the hardware
                                   *   to execute it.
                                   */
    U8  DataAbortOccurred   : 1;  /**< Flag to indicate that an ARM data abort
                                   *   occurred.  One usage is when secure boot
                                   *   rom is scanning flash, it will know when
                                   *   the end has been reached.
                                   */
    U8  Reserved1           : 5;  /**< Reserved. */
    U8  ExecutionContext;         /**< Byte to indicate execution context.
                                   * It is of type #HALI_EXECUTION_CONTEXT.
                                   * It indicates the current execution
                                   * context as one of: Loader, Init,
                                   * Main Firmware, Thread, ISR.
                                   * This is returned by #haliGetExecutionContext().
                                   */
    U32 PostStatus;               /**< Status of POST Test */

    U32 Slice0EccCounters;         /**< Contains single bit as well as double
                                   * bit error counters, AXI ID when the double
                                   * bit error occurred and double bit Error
                                   * direction for Slice0.
                                   */
    U32 Slice0EccDBitAddrAndSyndr; /**< Contains double bit error address and double bit
                                   * error syndrome for Slice0
                                   */

    U32 Slice1EccCounters;         /**< Contains single bit as well as
                                   * double bit error counters,
                                   * AXI ID when the double bit error occurred and
                                   * double bit Error direction for Slice1
                                   */
    U32 Slice1EccDBitAddrAndSyndr; /**< Contains double bit error address and double bit
                                   * error syndrome for Slice1
                                   */

    U32 ForcedSlice0EccCounters;   /**< Contains single bit as well as double bit error counters,
                                   * AXI ID when the double bit error occurred and double bit
                                   * error direction for Slice0
                                   */
    U32 ForcedSlice0EccDBitAddrAndSyndr; /**< Contains double bit error address and double
                                          * bit error syndrome for Slice0
                                          */
    U32 ForcedSlice1EccCounters;   /**< Contains single bit as well as double bit error counters,
                                   * AXI ID when the double bit error occurred and double bit
                                   * error direction for Slice1
                                   */

    U32 ForcedSlice1EccDBitAddrAndSyndr; /**< Contains double bit error address and double
                                          * bit error syndrome for Slice1
                                          */

    U32 FlashBaseAdd;             /**< Flash base address */
    U32 BootInfoStructSize;       /**< Size of this BootInfo Structure */
    PTR_FLASH_TABLE PtrFlashTable;      /**< Flash Table Base address */
    PTR_FW_HEADER PtrActiveFwHeader;    /**< Fw header for the running image */
    U32 OemBootCause;             /**< Oem boot cause */
    U32 HwBootCause;              /**< Enum specifying the cause of boot.
                                   * It is of type #HALI_INIT_BOOT_CAUSE.
                                   */
    U32 ActiveFwImage;            /**< Current running image */
    void *PtrFirstUnusedMemory;   /**< First unused memory for heap */
}HALI_INIT_BOOT_INFO, *PTR_HALI_INIT_BOOT_INFO;

/** Number of Dwords for general purpose bitmap. 6 Dwords
 *  represent 192 bits . HALI_BITMAP data structure is used
 *  to represent the LED positions on external banks and
 *  hence it needs to be at least the size of HALI_LED_BANK_MAX_INDEXES. */
#define HALI_BITMAP_DWORDS   6

/** General purpose bitmap data structure */
typedef struct _HALI_BITMAP
{
    /** Dwords for bitmap */
    U32     BitMap[HALI_BITMAP_DWORDS];
} HALI_BITMAP, *PTR_HALI_BITMAP;

/** Check if a bit is set in the HALI_BITMAP */
#define HALI_BITMAP_BIT_CHECK( PtrBitMap, Index)  (( PtrBitMap )->BitMap[( Index ) / 32] & ( 1 << (( Index ) % 32 )))

/** Set a bit in the HALI_BITMAP */
#define HALI_BITMAP_BIT_SET( PtrBitMap, Index )    (( PtrBitMap )->BitMap[( Index ) / 32] |= ( 1 << (( Index ) % 32 )))

/** Clear a bit in the HALI_BITMAP */
#define HALI_BITMAP_BIT_CLEAR( PtrBitMap, Index )  (( PtrBitMap )->BitMap[( Index ) / 32] &= (~( 1 << (( Index ) % 32 ))))

/** define for filling all dwords of bit map with 0 value */
#define HALI_BITMAP_CLEAR( PtrBitMap )  do{ ( PtrBitMap )->BitMap[0] = \
                                            ( PtrBitMap )->BitMap[1] = \
                                            ( PtrBitMap )->BitMap[2] = \
                                            ( PtrBitMap )->BitMap[3] = 0; \
                                        }while(0)

/** define for checking if two bit maps are equal or not */
#define HALI_BITMAP_EQUAL( PtrBitMapSrc , PtrBitMapDest )   (  ( ( PtrBitMapSrc )->BitMap[0] == ( PtrBitMapDest )->BitMap[0] ) \
                                                             && ( ( PtrBitMapSrc )->BitMap[1] == ( PtrBitMapDest )->BitMap[1] ) \
                                                             && ( ( PtrBitMapSrc )->BitMap[2] == ( PtrBitMapDest )->BitMap[2] ) \
                                                             && ( ( PtrBitMapSrc )->BitMap[3] == ( PtrBitMapDest )->BitMap[3] ) )

/** Counts the number of bits that are set in the HALI_BITMAP
  *  NOTE: for 32-bit CPU architectures ONLY!
  */
#define BITCOUNT(x) (((BX_(x)+(BX_(x)>>4)) & 0x0F0F0F0F) % 255)

/** Used by #BITCOUNT define for counting number of bits. */
#define BX_(x) ((x) - (( (x) >> 1 ) & 0x77777777 ) \
                    - (( (x) >> 2 ) & 0x33333333 ) \
                    - (( (x) >> 3 ) & 0x11111111 ))

/** See if any bit is set in the HALI_BITMAP */
#define HALI_BITMAP_IS_ANY_BIT_SET( PtrBitMap )   (( PtrBitMap )->BitMap[0] || \
                                                   ( PtrBitMap )->BitMap[1] || \
                                                   ( PtrBitMap )->BitMap[2] || \
                                                   ( PtrBitMap )->BitMap[3]    )

/** This define detects number of set bits in bitmap. */
#define HALI_BITMAP_NUMBER_OF_SET_BITS(PtrBitMap)  \
         (BITCOUNT((PtrBitMap)->BitMap[0]) +     \
          BITCOUNT((PtrBitMap)->BitMap[1]) +     \
          BITCOUNT((PtrBitMap)->BitMap[2]) +     \
          BITCOUNT((PtrBitMap)->BitMap[3]) )

/**
 * @Name:         haliCfgInitialize()
 *
 * @Description:  Initialize and validate the persistent and manufacturing
 *                page storage regions. This function must be called before
 *                the initialization thread is run.  This routine calls the
 *                OEM abstract storage initialization routine to initialize
 *                the persistent and manufacturing regions as defined by
 *                the OEM.
 *
 *                This function should be called during firmware initialization,
 *                whereas haliCfgFlashInitialize() is specific to supporting
 *                the manunfactring and persistent regions in flash.
 *
 * @return #HALI_CFG_STATUS:   The return status for the initialization request
 *****************************************************************************/
HALI_CFG_STATUS haliCfgInitialize( void );


/**
 *
 * @Name:   haliSpiDeviceInitialize()
 *
 * @Description: Initialize and configure SPI devices.
 *
 ******************************************************************************/
void haliSpiDeviceInitialize( void );


/**
 *
 * @Name:   haliInitGetBootCause()
 *
 * @Description: Return boot cause (present in hardware registers)
 *
 * @return HALI_INIT_BOOT_CAUSE - Boot reason corresponding to HW registers.
 *****************************************************************************/
HALI_INIT_BOOT_CAUSE haliInitGetBootCause( void );


/**
 *
 * @Name:   haliInitCfgManufacturingInfo()
 *
 * @Description: Configure Vendor ID, Product ID, Product Rev.
 *
 * @param PtrManufacturingCfgInfo - Pointer to manufacturing info structure
 *
 ******************************************************************************/
void haliInitCfgManufacturingInfo(PTR_HALI_MFG_CONFIG_MFG_INFO PtrManufacturingCfgInfo);


/**
 * @Name:   haliIstwiInit()
 *
 * @Description: This function is called to perform the start
 *               of day initialization of the ISTWI hardware.
 *               The haliIstwiInitChannel() API should be called
 *               after this API (and then any time an ISTWI
 *               channel is reset) to complete ISTWI initialization
 *               and make a channel fully operational.
 *
 * @param Channel - The I2C channel that is being initialized.
 * @param PtrIstwiChConfig -Pointer to channel configuration.
 *
 * @return HALI_ISTWI_STATUS_SUCCESS if the interface was
 *         successfully initialized, an appropriate HALI_ISTWI_STATUS
 *         error value otherwise.
 *
 * @note The function is not thread safe, please ensure that only
 *       one thread calls it at any given time.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiInit( HALI_ISTWI_CHANNEL Channel,
                                 PTR_HALI_MFG_CONFIG_ISTWI_CHANNEL PtrIstwiChConfig );


/**
 * @Name:   haliIstwiInitChannel()
 *
 * @Description: This function is called to initialize the I2C
 *               channel specified by the Channel parameter. The
 *               function configures the hardware registers of
 *               the I2C interface for master and slave use.
 *
 * @param Channel - The I2C channel that is being initialized.
 *
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 * @retval #HALI_ISTWI_ERROR_CONFIG_NOT_AVAILABLE - ISTWI Channel
 *         mfg config data not available (most likely because the
 *         start-of-day initialization routine haliIstwiInit() was
 *         not called prior to calling this routine).
 * @retval #HALI_ISTWI_STATUS_SUCCESS - The interface was
 *         successfully initialized.
 *
 * @note The function is not thread safe, please ensure that only
 *       one thread calls it at any given time.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiInitChannel(HALI_ISTWI_CHANNEL Channel);

/** @} */

#endif
