/***************************************************************************
 *                                                                         *
 *  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliFlash.h
 *          Title:  Flash Write Management Interface
 *     Programmer:  Bradley Perry
 *  Creation Date:  September 30, 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  04/05/24  KB    DCSG01652496: Add error code and update name of API
 *  08/14/23  JA    DCSG01545671: CSET DCSG01538665: Add a macro for SBR/BL
 *                                region size in flash
 *  08/14/23  JA    DCSG01545671: CSET DCSG01519002: Add invalid HW SBR table
 *                                status code
 *  02/08/23  JA    DCSG01419552: CSET DCSG01407685: Added new status for
 *                                invalid SBR HW signature
 *  11/17/22  KB    DCSG01363617: Move haliFlashGetFwVersion API from
 *                                haliRegsAccess.c to haliFlash.c
 *  05/05/22  AD    DCSG01136178: Add macro to get the SBR offset
 *  04/12/22  KB    DCSG01179979: Associate specific numeric values to flash
 *                  errors for easier debugging
 *  03/30/22  LT    DCSG01020820: Add a couple of new API to wrap the same
 *                  code called by the different function
 *  03/03/22  DC    DCSG91137457: Add support func for SPI lib trace to FW trace
 *  09/27/21  KB    DCSG01046738: Update doxygen documentation
 *  08/19/21  CA    DCSG01018162: Added SBR boot addr fail status code.
 *  05/12/21  CA    DCSG00941021: Added FW SBR table validation error
 *  07/14/20  VP    DCSG00283545: Add HALI_FLASH_OFFSET_TO_SPI_ALIAS
 *  07/10/20  MS    DCSG00247981: Add API support for reading SPI Flash info
 *  06/11/20  VP    DCSG00242061: Add prototype for SPI manual cmd API
 *  05/19/20  VP    DCSG00226160: Add prototypes for Block Protection APIs
 *  04/25/20  JA    DCSG00118336: Defined regionId for UDR
 *  02/20/20  PS    PEXSW-1613: Fix coverity 50177,50176 out of bound read
 *  12/05/19  KF    PEXSW-1548: Define Id for Unit Data flash region
 *  01/04/19  PRV   PEXSW-216: Added haliGetSpiLibRevision
 *  09/28/16  BP    SCGCQ01041005: Added haliValidateFirmwareRegion() and
 *                  haliValidateFirmwareSbr().
 *  02/16/16  KAM   SCGCQ01031004: Assigned HALI_FLASH_MANUFACTURING a new
 *                  region ID to better denote its new use as a virtual
 *                  region rather than a physical flash region.
 *  02/04/16  KAM   SCGCQ01024657: Updates for new default flash layout.
 *                  Added new API haliFlashGetFlashBaseAddress().
 *  09/30/15  BP    SCGCQ00926666: Integrated SPI Library for flash access
 *  09/30/15  BP    Initial version for Dragon adapted from Cub.
 *
 *
 * Description
 * ------------
 *  Macro and prototype declarations for flash access to be used by other
 *  modules or clients.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALIFLASH_H
#define _HALIFLASH_H

#include "spi2Defs.h"

/** @addtogroup haliFlash   Flash Interface
 *
 * Clients of the haliFlashxxx() functions can refer to the Flash by "REGIONS".
 * This is done so that the clients do not need to know specific addresses,
 * offset, or combinations of Segments that comprise an area of the Flash.
 * Region ID need not be contiguous.
 *
 *  @{ */

/** Flash offset from Flash Base Address. */
typedef     U32     HALI_FLASH_OFFSET;

/** Region Type or Region Identification */
typedef     U8      HALI_FLASH_REGION_TYPE;

/* Physical Flash Regions */
#define     HALI_FLASH_SBR_BOOTLOADER_1 (0x00)  /**< Flash Region Id for SBR/Boot Loader Image 1. */
#define     HALI_FLASH_SBR_BOOTLOADER_2 (0x01)  /**< Flash Region Id for SBR/Boot Loader Image 2. */
#define     HALI_FLASH_FIRMWARE_COPY_1  (0x02)  /**< Flash Region Id for Firmware Image 1 */
#define     HALI_FLASH_FIRMWARE_COPY_2  (0x03)  /**< Flash Region Id for Firmware Image 2 */
#define     HALI_FLASH_CONFIG_1         (0x04)  /**< Flash Region Id for Config Pages, At a time One
                                                     Config Region is Active */
#define     HALI_FLASH_CONFIG_2         (0x05)  /**< Flash Region Id for Config Pages */
#define     HALI_FLASH_LOG_1            (0x06)  /**< Flash Region Id for Logs, At a time one Log
                                                     Region is Active */
#define     HALI_FLASH_LOG_2            (0x07)  /**< Flash Region Id for Logs */
#define     HALI_FLASH_OEM_1            (0x08)  /**< Flash Region Id for OEM related Data */
#define     HALI_FLASH_OEM_2            (0x09)  /**< Flash Region Id for OEM related Data */

#define     HALI_FLASH_COREDUMP         (0x0A)  /**< Flash Region Id for coredump data */

#define     HALI_FLASH_UNIT_DATA        (0x40)  /**< Flash Region Id for Unit Specific Config pages */

/* Virtual Flash Regions */
#define     HALI_FLASH_MANUFACTURING    (0xF0)  /**< Virtual Flash Region for default NVDATA */

#define     HALI_FLASH_INVALID          (0xFF)  /**< Invalid Region */


/* Size of SBR/Bootloader regions */
#define HALI_FLASH_SBRBL_REGION_SIZE    (0x40000)

/** Per the EDS the SBR locations start 1K bytes into a 256K area.  Our flash regions containing
 *  SBR images start on those 256K bounaries so this value accounts for the 1K offset
 */
#define HALI_FLASH_SBR_START_OFFSET     (0x400)

/** SBR BOOT Location in SPI, provided SBL Hardware status is 0
 * SBR index, 3b000 = Loaded from SPI offset 0x0000_0400,
 * SBR index, 3b001 = Loaded from SPI offset 0x0004_0400,
 * SBR index, 3b010 = Loaded from SPI offset 0x0008_0400,
 * SBR index, 3b011 = Loaded from SPI offset 0x000C_0400,
 * SBR index, 3b100 = Loaded from SPI offset 0x0010_0400
 *
 * SBR index value should have been retrieved from SBLHwBootLoc of FFF000A0h
 */
#define HALI_FLASH_SBR_OFFSET(SbrIdx)   ((SbrIdx) * 0x40000 + HALI_FLASH_SBR_START_OFFSET)

/** This is the offset within an SBR region to the flash table */
#define HALI_FLASH_FLASHTABLE_OFFSET  (4)

/* The SPI library needs to operate with the alias SPI address space since that is
 * the area programmed in the MPU as device memory.  This define allows for the
 * translation of an address in the normal SPI address space (starts at 0x10000000)
 * and the aliased address space (starts at 0x30000000).
 */
#define HALI_FLASH_OFFSET_TO_SPI_ALIAS   (0x20000000)

/**
 * Number of Erase Block Regions within device. 5 is generally big enough for
 * most parts today.
 *
 * SPI LIB has SPI2_DEVICE_BLOCK_TABLE_INFO_SIZE = 5
 * and EraseBlock[SPI2_DEVICE_BLOCK_TABLE_INFO_SIZE]
 */
#define HALI_FLASH_ERASE_BLOCK_REGIONS        (SPI2_DEVICE_BLOCK_TABLE_INFO_SIZE)


/**
 * Flash Region Table - contains region offset, size and region ID. Some
 * fields are reserved and User need not to modify or provide any input
 * in these fields. These will be filled inside HAL Flash initialisation.
 * These fields maps the Regions to the Segments that comprise the Region.
 */
typedef struct   _HALI_FLASH_REGION_TABLE
{
    U32                     Offset; /**< Region Offset from Flash Base Address */
    U32                     RegionLength;  /**< Region Size */
    HALI_FLASH_REGION_TYPE  RegionType;    /**< Region ID */

    /**
     * @note These fields are reserved and User need not to modify or
     * provide any input in these fields. These will be filled inside
     * HAL Flash initialisation. These fields maps the Regions to the
     * Segments that comprise the Region.
     */
    U8                      StartSegment;  /**< Start segment in SegmentTable */
    U8                      NbrOfSegments; /**< Number of segments in SegmentTable */
    U8                      Rsvd1;         /**< To make U32 aligned */
} HALI_FLASH_REGION_TABLE, *PTR_HALI_FLASH_REGION_TABLE;


/**
 * Flash Initialization information. This need to be passed to
 * haliFlashInit() function to initialize the flash routines.
 */
typedef struct _HALI_FLASH_INIT_INFO
{
    U32     FlashBaseAddr;                           /**< Flash Base Address                 */
    U32     FlashMaxRegions;                         /**< Maximum Number of Regions in Flash */
    PTR_HALI_FLASH_REGION_TABLE FlashRegionTablePtr; /**< Flash Region Table Pointer         */
} HALI_FLASH_INIT_INFO, *PTR_HALI_FLASH_INIT_INFO;


/**
 * Flash SPI Device basic information
 *
 */
typedef struct _HALI_FLASH_DEV_INFO
{
    U16 ManufacturerId;                     /**< mfg ID */
    U32 SpiDeviceId;                        /**< RDID of discovered device */
    U32 DeviceSize;                         /**< total size of device memory */
    U16 PageSize;                           /**< size of individual flash pages */
} HALI_FLASH_DEV_INFO, *PTR_HALI_FLASH_DEV_INFO;


/** hali flash status return values */
typedef enum _HALI_FLASH_STATUS
{
    /** Function executed Successfully */
    HALI_FLASH_SUCCESS                = 0x00,

    /** Function Failure while erasing or writing Flash supporting Intel
     *  Algorithm for writing or erasing Flash. */
    HALI_FLASH_FAILURE                = 0x01,

    /** Flash is not present in system */
    HALI_FLASH_NOT_PRESENT            = 0x02,

    /** Erase Operation Failed */
    HALI_FLASH_ERASE_FAILED           = 0x03,

    /** Write Operation Failed */
    HALI_FLASH_WRITE_FAILED           = 0x04,

    /** Region Length is invalid */
    HALI_FLASH_INVALID_REGION_LENGTH  = 0x05,

    /** Region Type is invalid */
    HALI_FLASH_INVALID_REGION_TYPE    = 0x06,

    /** Offset is invalid */
    HALI_FLASH_INVALID_OFFSET         = 0x07,

    /** Length is invalid */
    HALI_FLASH_INVALID_LENGTH         = 0x08,

    /** Flash Initialisation Error.*/
    HALI_FLASH_INIT_ERROR             = 0x09,

    /** NULL pointer is passed instead of valid flash init info structure
     *  pointer or Region Table exceeds the Flash Size. */
    HALI_FLASH_INVALID_PARAM          = 0x0A,

    /** Firmware header is invalid */
    HALI_FLASH_INVALID_FW_HEADER      = 0x0B,

    /** Firmware package has invalid/missing SBR/bootloader image */
    HALI_FLASH_INVALID_FW_SBR         = 0x0C,

    /** Firmware package has invalid/missing Mfg Config image */
    HALI_FLASH_INVALID_FW_MFG         = 0x0D,

    /** Image checksum is invalid */
    HALI_FLASH_INVALID_IMG_CHECKSUM   = 0x0E,

    /** Manual mode command Failed */
    HALI_FLASH_MANUAL_CMD_FAILED      = 0x0F,

    /** Invalid fw sbr table */
    HALI_FLASH_INVALID_FW_SBR_TABLE   = 0x10,

    /** Invalid boot address in SBR  */
    HALI_FLASH_INVALID_SBR_BOOT_ADDR  = 0x11,

    /** Invalid Image Type to be searched in Flash region  */
    HALI_FLASH_INVALID_IMAGE_TYPE     = 0x12,

    /** Invalid Image offset within chained image header  */
    HALI_FLASH_INVALID_IMAGE_OFFSET   = 0x13,

    /** HW signature in SBR is Invalid */
    HALI_FLASH_INVALID_SBR_SIGNATURE  = 0x14,

    /** Invalid HW SBR table */
    HALI_FLASH_INVALID_HW_SBR_TABLE   = 0x15,

    /** Invalid Flash table version */
    HALI_FLASH_INVALID_FT_VERSION     = 0x16,

    /** Flash table checksum is invalid */
    HALI_FLASH_INVALID_FT_CHECKSUM    = 0x17,

    /** Flash table regions overlap */
    HALI_FLASH_INVALID_FT_REG_LENGTH  = 0x18,

} HALI_FLASH_STATUS;


/** HALI flash access values */
typedef enum _HALI_FLASH_ACCESS_TYPE
{
    HALI_FLASH_ACCESS_READ,  /**< Read Lock  */
    HALI_FLASH_ACCESS_WRITE, /**< Write Lock */
    HALI_FLASH_ACCESS_ERASE  /**< Erase Lock */
} HALI_FLASH_ACCESS_TYPE;


/**
 * An Erase Block Table is a data structure that describes the Geometry of Flash
 * Part. An Erase Block Region is a group of contiguous Blocks of that are the
 * same size.
 *
 * For example:
 *
 *  A 1MB Uniform Block flash part would have 16 64K blocks. This is described
 *  as 1 EraseBlockRegion, having 16 Blocks of 64K.
 *
 *  A 1MB Boot Block flash part would have 1 16k, 2 8K, 1 32K, 15 64K blocks.
 *  This is described as 4 EraseBlockRegions, having 19 blocks.
 *
 *  This table is populated by either the discovery of a known part, or by a CFI
 *  Query.
 *
 *  Note:   The data pointed to by the pointer PTR_HALI_FLASH_ERASE_BLOCK_TABLE
 *  is read only purpose and should not be modified.
 */
typedef struct _HALI_FLASH_ERASE_BLOCK_TABLE
{
    U32 FlashSize;              /**< total size of flash part */
    U16 NbrEraseBlockRegions;   /**< number of Regions of same size contiguous blocks */
    U16 Algorithm;              /**< Programming Algorithm - Intel or AMD */
    struct
    {
        U32 EraseBlockSize;     /**< size of Blocks in this Region */
        U32 NbrOfBlocks;        /**< number of Blocks in this Region */
    } EraseBlock[HALI_FLASH_ERASE_BLOCK_REGIONS];/**< Erase blocks. */

} HALI_FLASH_ERASE_BLOCK_TABLE, *PTR_HALI_FLASH_ERASE_BLOCK_TABLE;

/** Invalid Region Size */
#define HALI_FLASH_INVALID_REGION_SIZE        0xFFFFFFFF

/** Invalid Region Address */
#define HALI_FLASH_INVALID_REGION_ADDRESS     0xFFFFFFFF

/** Invalid FLASH Size */
#define HALI_FLASH_INVALID_FLASH_SIZE         0xFFFFFFFF

/** SPI manual commands */
#define SPI_WRITE_STATUS_CONFIG_REGISTER    (0x1)
#define SPI_WRITE_DISABLE                   (0x4)
#define SPI_READ_STATUS_REGISTER_1          (0x5)
#define SPI_WRITE_ENABLE                    (0x6)
#define SPI_READ_CONFIGURATION_REGISTER     (0x35)

#define SPI_REG_SR1_SRWD_SHIFT              (7)
#define SPI_REG_SR1_SRWD_MASK               (1 << SPI_REG_SR1_SRWD_SHIFT)
#define SPI_REG_SR1_WIP_SHIFT               (0)
#define SPI_REG_SR1_WIP_MASK                (1 << 0)


/**
 *
 * @Name:   haliGetSpi2MaxTraceStrings()
 *
 * @Description: This function returns the max number of SPI trace strings.
 *
 * @return  U32 - Max number of SPI trace strings.
 *
 *****************************************************************************/
U32 haliGetSpi2MaxTraceStrings( void );

/**
 *
 * @Name:   haliGetSpi2TraceString()
 *
 * @Description: This function allows caller to get SPI trace
 *             string for given string index.
 *
 * @param  StringIndex - trace string index.
 *
 * @return  char* Pointer to trace string for given
 *          string index.
 *****************************************************************************/
char * haliGetSpi2TraceString( U16 StringIndex );


/* Flash Access Functions */


/**
 *
 * @Name:   haliFlashLockControl()
 *
 * @Description:    This function enables/disables protected
 *                  access to the flash region.
 *
 * @param Enable    Boolean value indicating whether to enable
 *                  the haliFlashLock / Unlock calls or disable
 *                  them.
 *
 * @note Disabling the flash lock/unlock mutex protection is
 *       intended for special cases such as initialization and
 *       during firmware fault processing.
 *
 *****************************************************************************/
void haliFlashLockControl( BOOL Enable );


/**
 *
 * @Name:   haliFlashLockIsDisabled()
 *
 * @Description: This function indicates whether protected
 *               access to the flash region is disabled or not.
 *
 * @return BOOL - TRUE indicates that locking is disabled.  FALSE
 *                indicates the locking is enabled.
 *
 * @note Disabling the flash lock/unlock mutex protection is
 *       intended for special cases such as initialization and
 *       during firmware fault processing.
 *
 *****************************************************************************/
BOOL haliFlashLockIsDisabled( void );


/**
 *
 * @Name:   haliFlashLock()
 *
 * @Description:    This function will provide protected access
 *             to the flash region. It allows multiple read
 *             requests to happen simultaneously but write or
 *             erase requests lock out all other activity until
 *             lock is released.
 *
 * @param Access    Caller will specify type of access they are
 *                  wanting to protect. See HALI_FLASH_ACCESS_TYPE.
 *
 * @retval #HALI_FLASH_SUCCESS   Requested lock operation
 *                               succeeded or not applicable
 *                               (e.g., already single-threaded)
 * @retval #HALI_FLASH_FAILURE Lock operation not performed.
 *
 * @note haliFlash API calls are already protected. Intended use
 *       for this function is for cases that access Flash directly
 *       instead of calling haliFlash API calls.
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashLock( HALI_FLASH_ACCESS_TYPE Access );


/**
 *
 * @Name:   haliFlashUnlock()
 *
 * @Description:    This function will attempt to release the
 *             accessing mutex lock on the flash. It allows
 *             multiple read requests to share the lock so only
 *             if all current readers have called this routine
 *             will the lock actually be released. An unlock of
 *             write or erase access will always release the
 *             accessing mutex.
 *
 * @param Access    Caller will specify type of access they are
 *                  wanting to unlock. See HALI_FLASH_ACCESS_TYPE.
 *
 * @retval #HALI_FLASH_SUCCESS   Requested unlock operation
 *                               succeeded or not applicable
 *                               (e.g., already single-threaded)
 * @retval #HALI_FLASH_FAILURE   Unlock operation not performed.
 *
 * @note   This routine is used in conjunction with haliFlashLock().
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashUnlock( HALI_FLASH_ACCESS_TYPE Access );


/**
 * @Name:   haliFlashInit()
 *
 * @Description: Initializes the HAL flash routines. Must must be called prior
 *               to calling any other halFlash routine.
 *
 * @param PtrFlashInitInfo   Pointer to flash initialization information. Must
 *                           be fully populated except for the StartSegment and
 *                           NbrOfSegments members of the flash region table,
 *                           as indicated in the table's definition.
 *
 * @retval #HALI_FLASH_SUCCESS        A valid recognized flash part was found
 * @retval #HALI_FLASH_NOT_PRESENT    A valid recognized flash part is not detected
 * @retval #HALI_FLASH_INVALID_PARAM  Null parameter provided or region table
 *                                    exceeds flash size.
 *
 * @note    This function must be called once to initialize Flash routines
 *          before using any haliFlashxxx API. On success, the FlashMap and
 *          SegmentTable will be populated. Minimum size of each flash region
 *          MUST be equal to the segment size in flash part. Each flash region
 *          MUST be aligned on segment boundary. Caller of this API must make
 *          sure that a valid region table is passed to this API. Caller of
 *          this function needs to made instance of HALI_FLASH_INIT_INFO either
 *          static or global. It must not be on stack or deallocated.
 *          This function has multiple returns.
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashInit( PTR_HALI_FLASH_INIT_INFO PtrFlashInitInfo );


/**
 *
 * @Name:   haliFlashDevicePresent()
 *
 * @Description:    This function will tell whether valid flash device is
 *                  present in the system or not present.
 *
 * @retval #TRUE     Valid flash device is present.
 * @retval #FALSE    Valid flash device is not present.
 *
 * @note This function should be called before any flash function to check
 *       whether valid flash device is present in the system or not.
 *
 *****************************************************************************/
BOOL haliFlashDevicePresent( void );


/**
 *
 * @Name:   haliFlashGetFlashSize()
 *
 * @Description:    This function will return the flash size in bytes.
 *
 * @return U32  Size of the flash in bytes or HALI_FLASH_INVALID_FLASH_SIZE if
 *              flash initialisation failed
 *
 *****************************************************************************/
U32 haliFlashGetFlashSize(void);


/**
 *
 * @Name:   haliFlashGetFlashBaseAddress()
 *
 * @Description:    This function will return the flash base address.
 *
 * @return U32  The base address of the flash
 *
 *****************************************************************************/
U32 haliFlashGetFlashBaseAddress(void);


/**
 *
 * @Name:   haliFlashGetRegionAddress()
 *
 * @Description:    This function will return the Base Address of a region.
 *
 * @param RegionType    Region for which base address is requested.
 *
 * @return U32  Base address of the requested region or
 *              HALI_FLASH_INVALID_REGION_ADDRESS if invalid region or flash
 *              initialisation failed.
 *
 *****************************************************************************/
U32 haliFlashGetRegionAddress( HALI_FLASH_REGION_TYPE RegionType );


/**
 *
 * @Name:   haliFlashIsRegionEmpty()
 *
 * @Description:    Indicates whether the flash region is empty or not.
 *                  This API checks all dwords of the flash region for 0xFFFFFFFF.
 *                  Returns empty(i.e. TRUE) only if all dwords are 0xFFFFFFFF,
 *                  else returns FALSE.
 *
 * @param Region    The region to be validated for emptiness.
 *
 * @return TRUE  If the flash region is empty.
 * @return FALSE If the flash region is not empty.
 *
 *****************************************************************************/
BOOL haliFlashIsRegionEmpty( HALI_FLASH_REGION_TYPE Region );


/**
 *
 * @Name:   haliFlashGetRegionSize()
 *
 * @Description:    This function will return the region size in bytes.
 *
 * @param RegionType    Region for which size is requested.
 *
 * @return U32  Size of the requested region or HALI_FLASH_INVALID_REGION_SIZE if
 *              invalid region or flash not initialized.
 *
 *****************************************************************************/
U32 haliFlashGetRegionSize( HALI_FLASH_REGION_TYPE RegionType );


/* Region Based APIs to Read, Write and Erase. */

/**
 *
 * @Name:   haliFlashRegionRead()
 *
 * @Description:    This function will read data from a flash region.
 *
 * @param PtrDst        The address of location where to get the data
 * @param RegionType    Which region to read
 * @param Offset        Offset into the region to start the read
 * @param Length        Number of bytes to read
 *
 * @retval #HALI_FLASH_SUCCESS               Requested read operation succeeded
 * @retval #HALI_FLASH_INVALID_REGION_LENGTH Attempting to read beyond the region
 * @retval #HALI_FLASH_INVALID_REGION_TYPE   Requesting an invalid region
 * @retval #HALI_FLASH_INIT_ERROR            Flash initialisation failed
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashRegionRead( PU8 PtrDst,
                                       HALI_FLASH_REGION_TYPE RegionType,
                                       HALI_FLASH_OFFSET Offset,
                                       U32 Length );


/**
 *
 * @Name:   haliFlashRegionWrite()
 *
 * @Description:  Writes data to flash region.
 *
 * @param PtrSrc       The address of the data to write
 * @param RegionType   Which region to write
 * @param Offset       Offset into the region to start the write
 * @param Length       Number of bytes to write
 *
 * @retval #HALI_FLASH_SUCCESS               Requested write operation succeeded
 * @retval #HALI_FLASH_INVALID_REGION_LENGTH Attempting to write beyond the region
 * @retval #HALI_FLASH_INVALID_REGION_TYPE   Requesting an invalid region
 * @retval #HALI_FLASH_INIT_ERROR            Flash initialisation failed
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashRegionWrite( PU8 PtrSrc,
                                        HALI_FLASH_REGION_TYPE RegionType,
                                        HALI_FLASH_OFFSET Offset,
                                        U32 Length );

/**
 * @Name:   haliGetSpiLibRevision()
 *
 * @Description: Returns SPI Flash lib version
 *
 * @param PtrSpiLibVer to hold the SPI Lib version
 *
 *
 *****************************************************************************/
void haliGetSpiLibRevision( PTR_FW_VERSION PtrSpiLibVer );



/**
 *
 * @Name:   haliFlashRegionErase()
 *
 * @Description:  Erases an entire region of the flash.
 *
 * @param RegionType    Which region to erase
 *
 * @retval #HALI_FLASH_SUCCESS             Region was successfully erased.
 * @retval #HALI_FLASH_INVALID_OFFSET      Offset is invalid
 * @retval #HALI_FLASH_INVALID_LENGTH      Length is invalid
 * @retval #HALI_FLASH_INIT_ERROR          Flash initialisation failed/incomplete
 * @retval #HALI_FLASH_ERASE_FAILED        Failure occurred during erase process
 * @retval #HALI_FLASH_INVALID_REGION_TYPE Invalid region type specified
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashRegionErase( HALI_FLASH_REGION_TYPE RegionType );


/**
 *
 * @Name:   halFlashValidateReadWriteReq()
 *
 * @Description:    Validates a read/write request to a region of flash. The
 *                  region type is checked, and the length of the operation is
 *                  verified to ensure that it does not exceed the region.
 *
 * @param Region    The region to read/write
 * @param Offset    Offset into to the region to start the read/write.
 * @param Length    Number of bytes to read/write
 *
 * @retval #HALI_FLASH_SUCCESS                Read/write will occur within the region
 * @retval #HALI_FLASH_INVALID_REGION_LENGTH  Attempting to read/write beyond the region
 * @retval #HALI_FLASH_INVALID_REGION_TYPE    Requesting an invalid region
 *
 *****************************************************************************/
static HALI_FLASH_STATUS halFlashValidateReadWriteReq( HALI_FLASH_REGION_TYPE Region,
                                                       U32 Offset,
                                                       U32 Length );



/*
 * Flash Access functions - These can be used to read & write any where in
 * the Flash. Any segment can be erased by using haliFlashErase Function.
 */


/**
 *
 * @Name:   haliFlashRead()
 *
 * @Description:  Reads data from flash.
 *
 * @param PtrDst  A pointer to a buffer to read data into
 * @param Offset  Offset into the flash from its base address to start reading
 * @param Length  Number of bytes to read
 *
 * @retval #HALI_FLASH_SUCCESS          Requested read operation succeeded
 * @retval #HALI_FLASH_INVALID_LENGTH   Attempted to read beyond the flash
 * @retval #HALI_FLASH_INIT_ERROR       Flash initialisation failed
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashRead( PU8 PtrDst, HALI_FLASH_OFFSET Offset, U32 Length );


/**
 *
 * @Name:   haliFlashWrite()
 *
 * @Description:    Writes data to the flash
 *
 * @param PtrSrc    The address of the data to write
 * @param Offset    Offset into the flash from base address to start the write
 * @param Length    Number of bytes to write
 *
 * @retval #HALI_FLASH_SUCCESS         Requested write operation succeeded
 * @retval #HALI_FLASH_INVALID_LENGTH  Attempting to write beyond the flash
 * @retval #HALI_FLASH_INIT_ERROR      Flash initialisation failed/incomplete
 * @retval #HALI_FLASH_WRITE_FAILED    Problem occurred during flash write
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashWrite( PU8 PtrSrc, HALI_FLASH_OFFSET Offset, U32 Length );


/**
 *
 * @Name:   haliFlashErase()
 *
 * @Description:    Erases segments of flash from the segment containing the
 *                  offset through the segment containing the offset plus length.
 *
 * @param Offset    Offset into the flash from its base address
 * @param Length    Number of bytes to erase
 *
 * @retval #HALI_FLASH_SUCCESS         Erasure completed successfully
 * @retval #HALI_FLASH_INVALID_OFFSET  Offset is invalid
 * @retval #HALI_FLASH_INVALID_LENGTH  Length is invalid
 * @retval #HALI_FLASH_INIT_ERROR      Flash initialisation failed/incomplete
 * @retval #HALI_FLASH_ERASE_FAILED    Failure occurred during erase process
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashErase( HALI_FLASH_OFFSET Offset, U32 Length );


/**
 *
 * @Name:   haliFlashEraseAndWrite()
 *
 * @Description:    This function can be called to incrementally erase and
 *                  the write the specified data to flash. If the offset
 *                  specified does not begin at the start of a flash segment,
 *                  that initial starting segment will not be erased.
 *
 * @param PtrSrc    The address of the data to write.
 * @param Offset    Offset into the flash from base address to start the write
 * @param Length    Number of bytes to write
 *
 * @retval #HALI_FLASH_SUCCESS         Flash was successfully erased and written
 * @retval #HALI_FLASH_INVALID_OFFSET  The offset was invalid
 * @retval #HALI_FLASH_INVALID_LENGTH  The length was invalid
 * @retval #HALI_FLASH_INIT_ERROR      The flash initialization failed
 * @retval #HALI_FLASH_ERASE_FAILED    Failure occurred during erase process
 * @retval #HALI_FLASH_WRITE_FAILED    Problem occurred during flash write
 *
 * @note    This function will not erase the initial flash segment if the offset
 *          specified is not at the start of a flash segment. Flash segments are
 *          incremently erased as the start of a flash segment boundary is
 *          detected.
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashEraseAndWrite( PU8 PtrSrc,
                                          HALI_FLASH_OFFSET Offset,
                                          U32 Length );


/**
 *
 * @Name:  haliFlashGetEraseBlockTable()
 *
 * @Description:   Populates the user-provided parameter with erase block table
 *                 data, including flash size, algorithm, and erase block map.
 *
 * @param PtrEraseTable  A pointer to an allocated erase block table. This will
 *                       be populated by the function if HALI_FLASH_SUCCESS is
 *                       returned.
 *
 * @retval #HALI_FLASH_SUCCESS        Successfully provided erase table
 * @retval #HALI_FLASH_INIT_ERROR     Flash initialisation failed/incomplete
 * @retval #HALI_FLASH_INVALID_PARAM  Null pointer provided as parameter
 *
 * @note  This function is not yet implemented. It is pending changes to the
 *        spilib that will allow full implementation.
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashGetEraseBlockTable(
                               PTR_HALI_FLASH_ERASE_BLOCK_TABLE PtrEraseTable);

/**
 * @Name:  haliFlashFwStatusTblUpdate()
 *
 * @Description:  Update the signature at the firmware status table
 *
 * @param ptrImageStatus Pointer to the firmware status table in flash
 *
 * @retval HALI_FLASH_SUCCESS - Validation completed successfully
 * @retval #HALI_FLASH_INVALID_LENGTH  Attempting to write beyond the flash
 * @retval #HALI_FLASH_INIT_ERROR      Flash initialization failed/incomplete
 * @retval #HALI_FLASH_WRITE_FAILED    Problem occurred during flash write
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashFwStatusTblUpdate(PTR_FWSTATUS_IMAGE ptrImageStatus);

/**
 * @Name:  haliFlashFindSubImageByType()
 *
 * @Description:  Search the specified type of Image by walking the chained firmware images
 *
 * @param FlashAddr Points to the Flash region address
 *
 * @param HeaderType HEADER_TYPE_FIRMWARE or
 *                   HEADER_TYPE_LSI or
 *                   HEADER_TYPE_OEM
 *
 * @param ImageType  Image type identifier. To find LSI type manufacturing image
 *                   for example, use CONCAT_IMAGE_TYPE_MFG.
 *                   This parameter is ignored for HeaderType of HEADER_TYPE_FIRMWARE.
 *
 * @param PtrImageInFlash Out parameter where pointer to the subimage in flash
 *
 * @retval HALI_FLASH_SUCCESS - Validation completed successfully
 * @retval HALI_FLASH_INVALID_PARAM - The specified ImageType couldn't be located within firmware
 *                                    region or the concatenated image is invalid
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashFindSubImageByType   (U32 FlashAddr,
                                                         U8 HeaderType,
                                                         U8 ImageType,
                                                         void **PtrImageInFlash);

/**
 * @Name:  haliValidateFtSbrInChainedImage()
 *
 * @Description: Traverse the chained firmware image to find Flash table and
 *               SBR image component and validate flash table, SBR HW signature
 *               and other fields. It also traverses the chained firmware image
 *               to find Bootloader size which is used in the size validation
 *               because Flash table, SBR and Bootloader sits together within
 *               a flash segment.
 *
 * @param PtrFwHeader - Pointer to firmware header. It could point to the flash
 *                      region or OCM in which firmware header resides
 * @param PtrFirmware - Points to the start address of firmware at SPI Flash
 *
 * @retval HALI_FLASH_SUCCESS               - Validation completed successfully
 * @retval HALI_FLASH_INVALID_PARAM         - Invalid parameter
 * @retval HALI_FLASH_INVALID_FW_HEADER     - FW Header validation failed
 * @retval HALI_FLASH_INVALID_FW_SBR        - Invalid or missing SBR/FTBL image
 * @retval HALI_FLASH_FAILURE               - Flash lock operation not successful
 * @retval HALI_FLASH_INVALID_LENGTH        - SBR+BL size exceeds max supported size
 * @retval HALI_FLASH_INVALID_IMG_CHECKSUM  - Checksum failure with HW settings
 * @retval HALI_FLASH_INVALID_SBR_SIGNATURE - SBR HW signature is invalid
 * @retval HALI_FLASH_INVALID_HW_SBR_TABLE  - Invalid HW SBR table found
 * @retval HALI_FLASH_INVALID_FW_SBR_TABLE  - Invalid FW SBR table found
 * @retval HALI_FLASH_INVALID_SBR_BOOT_ADDR - Invalid boot address in SBR
 * @retval HALI_FLASH_INVALID_FT_VERSION    - Flash table version is invalid
 * @retval HALI_FLASH_INVALID_FT_CHECKSUM   - Flash table checksum validation failed
 * @retval HALI_FLASH_INVALID_FT_REG_LENGTH - Flash table regions overlap
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliValidateFtSbrInChainedImage( PU32 PtrFwHeader, PU32 PtrFirmware );
/**
 * @Name:  haliValidateFirmwareRegion()
 *
 * @Description:  Walked the chained firmware images, verifying the checksum of
 *                the combined images. It also validates header signatures,
 *                sizes, offsets, and other fields.
 *
 * @param PtrFwHeader - Pointer to firmware to be validated. It could point to the flash
 *                      region or OCM in which firmware header resides
 * @param RegionSize - Size of target region for firmware. Typically, this is
 *                     the region in which the firmware already resides.
 * @param PtrFirmware - Points to the start address of firmware at SPI Flash
 *
 * @retval HALI_FLASH_SUCCESS - Validation completed successfully.
 * @retval HALI_FLASH_INVALID_PARAM - NULL pointer provided for PtrFirmware.
 * @retval HALI_FLASH_INVALID_FW_HEADER - Header validation failed.
 * @retval HALI_FLASH_INVALID_LENGTH - Firmware size exceeds region allotment.
 * @retval HALI_FLASH_INVALID_IMG_CHECKSUM - Firmware contains a bad checksum.
 * @retval HALI_FLASH_INVALID_FW_MFG - Missing manufacturing configuration
 *                                     subimage.
 * @retval HALI_FLASH_INVALID_FW_SBR - Missing SBR/bootloader subimage.
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliValidateFirmwareRegion( PU32 PtrFwHeader, U32 RegionSize, PU32 PtrFirmware);

/**
 * @Name: haliValidateFirmwareSbr()
 *
 * @Description: Validates the Serial Boot Record (SBR) header, checksum, and
 *               flash table boundaries for a firmware region.
 *               Intended for use with HALI_FLASH_SBR_BOOTLOADER_1 and
 *               HALI_FLASH_SBR_BOOTLOADER_2 regions.
 *
 * @param RegionType - Specifies the region type to validate.
 *
 * @retval HALI_FLASH_SUCCESS               - Validation completed successfully
 * @retval HALI_FLASH_INVALID_REGION_TYPE   - Invalid region passed as parameter
 * @retval HALI_FLASH_INVALID_FW_HEADER     - Invalid header data
 * @retval HALI_FLASH_INVALID_REGION_LENGTH - Flash table regions overlap
 * @retval HALI_FLASH_INVALID_IMG_CHECKSUM  - Checksum failure with HW settings
 * @retval HALI_FLASH_INVALID_SBR_SIGNATURE - SBR HW signature is invalid
 * @retval HALI_FLASH_INVALID_HW_SBR_TABLE  - Invalid HW SBR table found
 * @retval HALI_FLASH_INVALID_FW_SBR_TABLE  - Invalid FW SBR table found
 * @retval HALI_FLASH_INVALID_SBR_BOOT_ADDR - Invalid boot address in SBR
 * @retval HALI_FLASH_INVALID_FT_VERSION    - Flash table version is invalid
 * @retval HALI_FLASH_INVALID_FT_CHECKSUM   - Flash table checksum validation failed
 * @retval HALI_FLASH_INVALID_FT_REG_LENGTH - Flash table regions overlap
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliValidateFirmwareSbr( HALI_FLASH_REGION_TYPE RegionType );


/**
 *
 * @Name:   haliFlashGetBlockProtect()
 *
 * @Description:    Reads the size of the flash that is write protected
 *                  using the Block Protection feature
 *
 * @param PtrOffset Pointer to hold the starting offset of
 *                  the protected area
 * @param PtrLength Pointer to hold the size of the protected area
 *
 * @retval #HALI_FLASH_SUCCESS         Requested operation succeeded
 * @retval #HALI_FLASH_INIT_ERROR      Flash initialization failed
 * @retval #HALI_FLASH_FAILURE         Requested operation failed
 *
 * @note   This routine will lock and unlock the flash around the retrieval
 *         of Block Protect status
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashGetBlockProtect( HALI_FLASH_OFFSET *PtrOffset,
                                            U32 *PtrLength );


/**
 *
 * @Name:   haliFlashSetBlockProtect()
 *
 * @Description:    Sets the block protection feature for the desired size
 *
 * @param Offset    Offset from flash base where protection begins
 * @param Length    Size of the region to be protected
 *
 * @retval #HALI_FLASH_SUCCESS         Requested protection operation succeeded
 * @retval #HALI_FLASH_INVALID_LENGTH  Protection region size is beyond the flash
 * @retval #HALI_FLASH_INIT_ERROR      Flash initialization failed/incomplete
 * @retval #HALI_FLASH_WRITE_FAILED    Problem occurred during flash write
 * @retval #HALI_FLASH_INVALID_PARAM   Parameter is either unsupported or invalid
 *
 * @note Supports only write protection of region starting at flash base
 *       (from low address of 0 growing upward)
 * @note  This routine will lock and unlock the flash around BP operation
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashSetBlockProtect( HALI_FLASH_OFFSET Offset,
                                            U32 Length );


/**
 * @Name: haliFlashSpiManualCommand
 *
 * @Description: This function sends an (8-bit) command and
 *               an address then retrieves the response (if any)
 *               or sends data using manual mode based upon
 *               command type.
 *
 * @param ChipSelect        Chip Select for the SPI device
 * @param Command           8-bit command
 * @param Address           Address
 * @param Bytes             Number of bytes to transfer
 * @param PtrData           Pointer to data buffer
 * @param WipWaitTimeoutMs  Wait time delay in millisec for the cmd (0 = No Wait)
 *
 * @retval #HALI_FLASH_SUCCESS - manual command completed successfully
 * @retval #HALI_FLASH_NOT_PRESENT - A valid recognized flash part is not detected
 * @retval #HALI_FLASH_INVALID_PARAM - Null or invalid parameter provided
 * @retval #HALI_FLASH_MANUAL_CMD_FAILED - command execution has failed
 *
 * @note Supports only chip select 0
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashSpiManualCommand( U8  ChipSelect,
                                             U8  Command,
                                             U32 Address,
                                             U32 Bytes,
                                             U8 *PtrData,
                                             U32 WipWaitTimeoutMs );


/**
 * @Name: haliFlashSpiGetDeviceInfo
 *
 * @Description: Get Flash(SPI) device basic information
 *
 * @param PtrHaliFlashDevInfo   Pointer to structure have flash device info
 *
 * @retval #HALI_FLASH_SUCCESS - Flash deice information returned successfully
 * @retval #HALI_FLASH_INVALID_PARAM - Invalid PtrHaliFlashDevInfo pointer
 *
 * @note Supports only chip select 0
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashGetSpiDeviceInfo(PTR_HALI_FLASH_DEV_INFO PtrHaliFlashDevInfo );


/**
 * @Name: haliFlashGetFwVersion()
 *
 * @Description: Returns the concatenated revision ID of the currently
 *               executing firmware.
 *
 * @return 32-bit Combined firmware revision identification. See FW_VERSION
 *             structure for specific dev/unit/minor/major layout information.
 *
 * @note This function should not be called while the calling thread also has
 *       the write or erase flash lock. Doing so results in the thread hanging
 *       indefinitely.
 *****************************************************************************/
U32 haliFlashGetFwVersion( void );

/** @} */

#endif
