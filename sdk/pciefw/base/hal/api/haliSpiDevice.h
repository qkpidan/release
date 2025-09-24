/***************************************************************************
 *                                                                         *
 *  (c) 2021 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliSpiDevice.h
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/24/21  AD   DCSG01216889: Add API to get SPI device size
 *  05/26/21  PS   DCSG00970908: Added SPI_MAX_CS_ENTRIES define
 *  02/25/21  PS   DCSG00673834: Update SPI device access declarations for Atlas2
 *  12/09/20  PS   DCSG00332791: Update CS for SPI0/SPI1
 *  12/19/19  PS   PEXSW-1551: Add SPI device trace prints
 *  11/18/19  PS   PEXSW-1370: Added Prototype declarations for SPI device
 *                 access to be used by other modules or clients.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALISPIDEVICE_H
#define _HALISPIDEVICE_H


/** @addtogroup haliSpiDevice   Spi Device Access Interface
 *
 *
 *  @{ */

/** Maximum number of Chip selects */
#define SPI0_MAX_NUMBER_CHIPSELECT               3
#define SPI1_MAX_NUMBER_CHIPSELECT               2

#define SPI_MAX_CS_ENTRIES    (SPI0_MAX_NUMBER_CHIPSELECT + SPI1_MAX_NUMBER_CHIPSELECT)

/** SPI Core number enum */
typedef enum SPI_CORE_NUM
{
    SPI_CORE_0,
    SPI_CORE_1,
    SPI_CORE_MAX
} SPI_CORE_NUM;


/** SPI device configuration structure */
typedef struct _SPI_DEVICE
{
    U8      SpiLoc;
    U8      Flags;
    U16     Reserved00;
    U32     DeviceSize;
}SPI_DEVICE, *PTR_SPI_DEVICE;

/** SPI non-volatile configuration page  structure */
typedef struct _SPI_NON_VOLATILE_PAGE
{
    U8      NumSpiDevice;
    U8      Reserved00;
    U8      Reserved01;
    SPI_DEVICE SpiDevice[1];
}SPI_NON_VOLATILE_PAGE, *PTR_SPI_NON_VOLATILE_PAGE;

/** SPI structure to save SPI properties */
typedef struct _SPI_DEVICE_PRESENT
{
    U8 ChipSelect;
    U8 Flags;
    U8 Initialized;
    U32 DeviceSize;
}SPI_DEVICE_PRESENT, *PTR_SPI_DEVICE_PRSENT;

/**
* @Name: haliSpiDeviceWrite()
*
* @Description: Write the data of given length to SPI device.at the
*               given offset.
*
* @param SpiCoreNum     SPI core number
* @param ChipSelect     chipselect of the Spi device
* @param Offset         Offset of Spi device to start the write
* @param Size           Size in bytes of the Data to be written.
* @param PtrSrc         Pointer to a Buffer containing the data.
*
* @retval #HALI_FLASH_SUCCESS           Write request was successful.
* @retval #HALI_FLASH_NOT_PRESENT       Spi device was not initialized
* @retval #HALI_FLASH_INVALID_PARAM     Null parameter provided
* @retval #HALI_FLASH_INVALID_OFFSET    Invalid offset provided
* @retval #HALI_FLASH_INVALID_LENGTH    Invalid length provided
******************************************************************************/
HALI_FLASH_STATUS haliSpiDeviceWrite(U8 SpiCoreNum,  U16 ChipSelect, U32 Offset, U32 Size, void *PtrSrc);


/**
* @Name: haliSpiDeviceRead()
*
* @Description: Reads the data of given length from SPI device.at the
*               given offset.
*
* @param SpiCoreNum     SPI core number
* @param ChipSelect     chipselect of the Spi device
* @param Offset         Offset of Spi device to start the read
* @param Size           Size in bytes of the Data to be read.
* @param PtrSrc         Pointer to a Buffer containing the data.
*
* @retval #HALI_FLASH_SUCCESS           Read request was successful.
* @retval #HALI_FLASH_NOT_PRESENT       Spi device was not initialized
* @retval #HALI_FLASH_INVALID_PARAM     Null parameter provided
* @retval #HALI_FLASH_INVALID_OFFSET    Invalid offset provided
* @retval #HALI_FLASH_INVALID_LENGTH    Invalid length provided
******************************************************************************/
HALI_FLASH_STATUS haliSpiDeviceRead(U8 SpiCoreNum, U16 ChipSelect, U32 Offset, U32 Size, void *PtrSrc);


/**
* @Name: haliSpiDeviceErase()
*
* @Description: Clears/Erase the data of given length from SPI device.at the
*               given offset.
*
* @param SpiCoreNum     SPI core number
* @param ChipSelect     chipselect of the Spi device
* @param Offset         Offset of Spi device to start the clear
* @param Size           Size in bytes of the Data to be cleared.
*
* @retval #HALI_FLASH_SUCCESS          Erase request was successful.
* @retval #HALI_FLASH_NOT_PRESENT       Spi device was not initialized
* @retval #HALI_FLASH_INVALID_PARAM     Null parameter provided
* @retval #HALI_FLASH_INVALID_OFFSET    Invalid offset provided
* @retval #HALI_FLASH_INVALID_LENGTH    Invalid length provided
*
* @note Erase may actually clear from the base sector address,
*       depending on the SPI device. SPI flash devices don't allow
*       erase of random DW location.
******************************************************************************/
HALI_FLASH_STATUS haliSpiDeviceErase(U8 SpiCoreNum, U16 ChipSelect, U32 Offset, U32 Size);


/**
 * @Name: spiDeviceTracePrint()
 *
 * @Description:  Display any traces for SPI device errors
 *
 *****************************************************************************/
void spiDeviceTracePrint( void );


/**
 * @Name: haliSpiFindMaxCS()
 *
 * @Description:  Returns the max chip select based on the SPI core number
 *
 * @param SpiCoreNum      SPI Core number
 *
 * @retval The maximum number of chip select for the given SPI core
 *
 *****************************************************************************/
U8 haliSpiFindMaxCS(U8 SpiCoreNum);


/**
 * @Name: findSpiRegsBaseAddress()
 *
 * @Description:  Returns the SPI regs base address based on the SPI core number
 *
 * @param SpiCoreNum      SPI coreNumber
 *
 * @retval The SPI register base address for the given SPI core
 *
 *****************************************************************************/
U32 haliSpiFindSpiRegsBaseAddress(U8 SpiCoreNum);


/**
 * @Name: haliSpiDeviceSizeGet()
 *
 * @Description: Returns the size of the device connected to the given SPI core
 *               number and Chip Select. If device is not connected,
 *               HALI_FLASH_NOT_PRESENT will be returned.
 *
 * @param SpiCoreNum     SPI core number
 * @param ChipSelect     Chip select of the SPI device
 * @param PtrSize        Pointer to the size parameter
 *
 * @retval #HALI_FLASH_SUCCESS           Get size request was successful.
 * @retval #HALI_FLASH_NOT_PRESENT       SPI device was not initialized
 * @retval #HALI_FLASH_INVALID_PARAM     Null parameter provided
 *
 ******************************************************************************/
HALI_FLASH_STATUS haliSpiDeviceSizeGet(U8 SpiCoreNum, U16 ChipSelect, void *PtrSize);


/** @} */

#endif

