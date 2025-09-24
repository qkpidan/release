/***************************************************************************
 *                                                                         *
 *  (c) 2015-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliGpioPin.h
 *          Title:  HAL GPIO PIN API
 *     Programmer:  Joshua Cahill
 *  Creation Date:  24 July 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------
 *  05/29/19  VP    PEXSW-1204: Add Doxygen module description
 *  08/10/17  JM    SCGCQ01385689: Support new GPIO mux hardware changes.
 *  09/08/16  JM    SCGCQ01176750: Support GPIO Mux for Atlas.
 *  04/19/16  BP    SCGCQ01051249: Cleaned up Doxygen tags.
 *  07/24/15  JTC   SCGCQ00894240: Initial version for Dragon
 *
 * Description
 * ------------
 *  This file contains code to configure and read the configuration of
 *  GPIO pin's drive strength and feature multiplexing.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_GPIO_PIN_H
#define _HALI_GPIO_PIN_H

/** @addtogroup haliGpioPin GPIO Pin Configuration API
 *
 * GPIO Pin Configuration API defines the data structures and functions 
 * necessary to configure the GPIO pin settings such as drive strength,
 * feature multiplexing
 *
 *  @{ */

/** GPIO PCIe Map define */
#define HALI_GPIO_PIN_PCIE_PORT_NOT_MAPPED    0xFF

/** An enumeration of the drive strengths for GPIO pins in Ohms. */
typedef enum
{
    HALI_GPIO_PIN_DRIVECTL_105_OHMS = 0,     /**< 105 Ohm impedance (lowest current) */
    HALI_GPIO_PIN_DRIVECTL_55_OHMS,          /**< 55 Ohm impedance */
    HALI_GPIO_PIN_DRIVECTL_38_OHMS,          /**< 38 Ohm impedance */
    HALI_GPIO_PIN_DRIVECTL_30_OHMS,          /**< 30 Ohm impedance (highest current) */
    HALI_GPIO_PIN_DRIVECTL_LIMIT             /**< Add new impedance on top of this entry */
} HALI_GPIO_PIN_DRIVECTL;


/**
 * @Name: haliGpioPinConfigure
 *
 * @Description: This function is called to configure a specific GPIO pin.  It
 *             is up to the user to ensure that it is not called while a
 *             hardware subystem is utilizing the GPIO pins.  The behavior under
 *             such circumstances is undefined.
 *
 * @param PtrGpioPinConfig Pointer to the configuration page element to use when
 *                         configuring the GPIO pin.
 * @param GpioNum The GPIO number to configure with the specified settings.
 *
 * @retval HALI_GPIO_SUCCESS The configuration was successfully applied
 * @retval HALI_GPIO_ERROR_BAD_PARAMETER The pin configuration was not
 *         successfully applied due to a bad parameter
 *
 */
HALI_GPIO_STATUS haliGpioPinConfigure( PTR_HALI_GPIO_PIN_CONFIG PtrGpioPinConfig, HALI_GPIO_PIN GpioNum);

/**
 * @Name: haliGpioPinInit
 *
 * @Description: This function is called to configure all of the GPIO pins.  It
 *             is up to the user to ensure that it is not called while a
 *             hardware subystem is utilizing the GPIO pins.  The behavior under
 *             such circumstances is undefined.
 *
 * @param PtrGpioPinCfgPage Pointer to a GPIO Pin Configuration Page to apply as
 *                          the pin configurations.
 *
 * @retval HALI_GPIO_SUCCESS The configurations were successfully applied
 * @retval HALI_GPIO_ERROR_BAD_PARAMETER Either none or not all of the pin
 *         configurations were successfully applied due to a bad parameter
 *
 */
HALI_GPIO_STATUS haliGpioPinInit( PTR_HALI_GPIO_PIN_CFG_PAGE PtrGpioPinCfgPage );

/**
 * @Name: haliGpioPinGetConfiguration
 *
 * @Description: This function is called to read back the configuration a
 *             specific GPIO pin from the current settings in hardware.
 *
 * @param PtrGpioPinConfig Pointer to the configuration page element to use when
 *                         storing the current configuration of the GPIO pin.
 * @param GpioNum The GPIO number's configuration to read back.
 *
 * @retval HALI_GPIO_SUCCESS The configuration reading completed successfully
 * @retval HALI_GPIO_ERROR_BAD_PARAMETER A bad parameter was passed in and the
 *         configuration reading failed.
 *
 */
HALI_GPIO_STATUS haliGpioPinGetConfiguration( PTR_HALI_GPIO_PIN_CONFIG PtrGpioPinConfig, HALI_GPIO_PIN GpioNum);

/** @} */

#endif /* _HALI_GPIO_PIN_H */

