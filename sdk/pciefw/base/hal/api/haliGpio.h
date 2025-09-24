/***************************************************************************
 *                                                                         *
 *  (c) 2008-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliGpio.h
 *          Title:  'Atlas' Interruptable GPIO definition
 *     Programmer:  Bradley Perry
 *  Creation Date:  August 17, 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  04/28/23  SR    DCSG01453905: API definition to read GPIO dataIn registers
 *  06/01/21  JY    DCSG00960559: Update HALI_GPIO_PIN def for pins 32-63
 *  12/28/20  KB    DCSG00382637: Increased GPIO to 64 as per Atlas2 CCR EDS
 *  05/29/19  VP    PEXSW-1204: Add Doxygen module description
 *  04/26/17  JM    SCGCQ01333018: GPIO updates for Atlas.
 *  03/21/17  JM    SCGCQ01204599: Led GPIO mapping required HALI_GPIO_MAX
 *                  to be updated. Atlas has 32 GPIOs.
 *  08/29/16  BP    SCGCQ01170352: Updated Doxygen for Atlas.
 *  04/19/16  BP    SCGCQ01051249: Cleaned up Doxygen tags.
 *  08/17/15  BP    SCGCQ00903158: Reworked for Dragon hardware.
 *  08/17/15  BP    Initial version for Dragon adapted from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains data structures for the interruptable GPIO pins.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_GPIO_H
#define _HALI_GPIO_H

/** @addtogroup haliGpio GPIO Data Structures and Definitions
 *
 * Provides structure definitions and function prototypes to configure GPIO
 * pins and access other services exposed by GPIO module
 *
 *  @{ */

#define HALI_GPIO_MAX           64            /**< Total number of GPIO pins available */
#define HALI_GPIO_ERROR         (0x80)        /**< Generic error code for get functions */

/** HALI GPIO API status return codes */
typedef enum _HALI_GPIO_STATUS
{
    HALI_GPIO_SUCCESS = 0,          /**< Success                                */
    HALI_GPIO_ERROR_BAD_PARAMETER,  /**< Bad parameter                          */
    HALI_GPIO_ERROR_NULL_POINTER,   /**< Null pointer provided                  */
    HALI_GPIO_ERROR_INTEN,          /**< Error occurred during interrupt enable */
    HALI_GPIO_ERROR_PAGE_RD         /**< Error occurred during cfg page read    */
} HALI_GPIO_STATUS;


/** Direction definition for GPIO */
typedef enum _HALI_GPIO_DIRECTION
{
    HALI_GPIO_DIRECTION_INPUT           = 0,  /**< Input only               */
    HALI_GPIO_DIRECTION_OUTPUT_DRAIN    = 1,  /**< Drain-type output        */
    HALI_GPIO_DIRECTION_OUTPUT_SOURCE   = 2,  /**< Source-type output       */
    HALI_GPIO_DIRECTION_OUTPUT_PUSHPULL = 3,  /**< Push-pull-type output    */
    HALI_GPIO_DIRECTION_DISABLE,              /**< Disable input and output */
    HALI_GPIO_DIRECTION_ERROR = HALI_GPIO_ERROR
} HALI_GPIO_DIRECTION;


/** Enumeration for selecting specific GPIO pins */
typedef enum _HALI_GPIO_PIN
{
    HALI_GPIO_0 = 0,  /**< GPIO pin 0  */
    HALI_GPIO_1,      /**< GPIO pin 1  */
    HALI_GPIO_2,      /**< GPIO pin 2  */
    HALI_GPIO_3,      /**< GPIO pin 3  */
    HALI_GPIO_4,      /**< GPIO pin 4  */
    HALI_GPIO_5,      /**< GPIO pin 5  */
    HALI_GPIO_6,      /**< GPIO pin 6  */
    HALI_GPIO_7,      /**< GPIO pin 7  */
    HALI_GPIO_8,      /**< GPIO pin 8  */
    HALI_GPIO_9,      /**< GPIO pin 9  */
    HALI_GPIO_10,     /**< GPIO pin 10 */
    HALI_GPIO_11,     /**< GPIO pin 11 */
    HALI_GPIO_12,     /**< GPIO pin 12 */
    HALI_GPIO_13,     /**< GPIO pin 13 */
    HALI_GPIO_14,     /**< GPIO pin 14 */
    HALI_GPIO_15,     /**< GPIO pin 15 */
    HALI_GPIO_16,     /**< GPIO pin 16 */
    HALI_GPIO_17,     /**< GPIO pin 17 */
    HALI_GPIO_18,     /**< GPIO pin 18 */
    HALI_GPIO_19,     /**< GPIO pin 19 */
    HALI_GPIO_20,     /**< GPIO pin 20 */
    HALI_GPIO_21,     /**< GPIO pin 21 */
    HALI_GPIO_22,     /**< GPIO pin 22 */
    HALI_GPIO_23,     /**< GPIO pin 23 */
    HALI_GPIO_24,     /**< GPIO pin 24 */
    HALI_GPIO_25,     /**< GPIO pin 25 */
    HALI_GPIO_26,     /**< GPIO pin 26 */
    HALI_GPIO_27,     /**< GPIO pin 27 */
    HALI_GPIO_28,     /**< GPIO pin 28 */
    HALI_GPIO_29,     /**< GPIO pin 29 */
    HALI_GPIO_30,     /**< GPIO pin 30 */
    HALI_GPIO_31,     /**< GPIO pin 31 */
    HALI_GPIO_32,     /**< GPIO pin 32 */
    HALI_GPIO_33,     /**< GPIO pin 33 */
    HALI_GPIO_34,     /**< GPIO pin 34 */
    HALI_GPIO_35,     /**< GPIO pin 35 */
    HALI_GPIO_36,     /**< GPIO pin 36 */
    HALI_GPIO_37,     /**< GPIO pin 37 */
    HALI_GPIO_38,     /**< GPIO pin 38 */
    HALI_GPIO_39,     /**< GPIO pin 39 */
    HALI_GPIO_40,     /**< GPIO pin 40 */
    HALI_GPIO_41,     /**< GPIO pin 41 */
    HALI_GPIO_42,     /**< GPIO pin 42 */
    HALI_GPIO_43,     /**< GPIO pin 43 */
    HALI_GPIO_44,     /**< GPIO pin 44 */
    HALI_GPIO_45,     /**< GPIO pin 45 */
    HALI_GPIO_46,     /**< GPIO pin 46 */
    HALI_GPIO_47,     /**< GPIO pin 47 */	
    HALI_GPIO_48,     /**< GPIO pin 48 */
    HALI_GPIO_49,     /**< GPIO pin 49 */
    HALI_GPIO_50,     /**< GPIO pin 50 */
    HALI_GPIO_51,     /**< GPIO pin 51 */
    HALI_GPIO_52,     /**< GPIO pin 52 */
    HALI_GPIO_53,     /**< GPIO pin 53 */
    HALI_GPIO_54,     /**< GPIO pin 54 */
    HALI_GPIO_55,     /**< GPIO pin 55 */
    HALI_GPIO_56,     /**< GPIO pin 56 */
    HALI_GPIO_57,     /**< GPIO pin 57 */	
    HALI_GPIO_58,     /**< GPIO pin 58 */
    HALI_GPIO_59,     /**< GPIO pin 59 */
    HALI_GPIO_60,     /**< GPIO pin 60 */
    HALI_GPIO_61,     /**< GPIO pin 61 */
    HALI_GPIO_62,     /**< GPIO pin 62 */
    HALI_GPIO_63,     /**< GPIO pin 63 */	
    HALI_GPIO_SYSLED,  /**< System LED  */
	HALI_GPIO_NONE = 0xFF /* none - invalid */
} HALI_GPIO_PIN;


/** Specifies whether external GPIO pin interrupt is asserted on rising
 *  edge or falling edge.  */
typedef enum _HALI_GPIO_RISING_OR_FALLING
{
    HALI_GPIO_FALLING_EDGE = 0,  /**< Falling edge */
    HALI_GPIO_RISING_EDGE  = 1,  /**< Rising edge  */
    HALI_GPIO_RISEFALL_ERROR = HALI_GPIO_ERROR
} HALI_GPIO_RISING_OR_FALLING;


/** Specifies whether external GPIO pin interrupt is Edge or Level triggered. */
typedef enum _HALI_GPIO_LEVEL_OR_EDGE
{
    HALI_GPIO_LEVEL_TRIGGERED = 0,   /**< GPIO interrupt level-triggered */
    HALI_GPIO_EDGE_TRIGGERED  = 1,   /**< GPIO interrupt edge-triggered  */
    HALI_GPIO_LEVELEDGE_ERROR = HALI_GPIO_ERROR
} HALI_GPIO_LEVEL_OR_EDGE;


/** Specifies whether a feature toggle is enabled or disabled. */
typedef enum _HALI_GPIO_TOGGLE
{
    HALI_GPIO_DISABLED = 0,   /**< GPIO feature is disabled */
    HALI_GPIO_ENABLED  = 1,   /**< GPIO feature is enabled  */
    HALI_GPIO_TOGGLE_ERROR = HALI_GPIO_ERROR
} HALI_GPIO_TOGGLE;


/** Specifies whether a setting, bit, or pin is set or cleared. */
typedef enum _HALI_GPIO_SETTING
{
    HALI_GPIO_CLEAR = 0,    /**< GPIO feature is disabled */
    HALI_GPIO_SET  = 1,     /**< GPIO feature is enabled  */
    HALI_GPIO_SETTING_ERROR = HALI_GPIO_ERROR
} HALI_GPIO_SETTING;


/** GPIO IRQ/FIQ interrupt setting for ARM Processor. Each of the GPIO pins
 *  can be configured for either ARM IRQ or FIQ.
 */
typedef enum _HALI_GPIO_ARM_IRQ_FIQ_SETTING
{
    HALI_GPIO_IRQ_FIQ_DISABLED = 0,    /**< Both IRQ and FIQ disabled        */
    HALI_GPIO_IRQ_ENABLED,             /**< IRQ enabled                      */
    HALI_GPIO_FIQ_ENABLED,             /**< FIQ enabled                      */
    HALI_GPIO_INVALID_IRQ_FIQ_SETTING, /**< Invalid IRQ/FIQ/DISABLED Setting */
    HALI_GPIO_INVALID_PARAMETER        /**< Invalid Parameter                */
} HALI_GPIO_ARM_IRQ_FIQ_SETTING;


/** Register Callback for GPIO Interrupt Service Routine */
typedef void (* PTR_HALI_GPIO_INTERRUPT_CALLBACK_FN)( HALI_GPIO_PIN );


/*******************************************************************************/
/*  HALI GPIO Function Prototypes                                              */
/*******************************************************************************/

/**
 * @Name:   haliGpioGetInterruptRiseOrFall()
 *
 * @Description: This function is used to get interrupt polarity settings
 *      for GPIO pins. The interrupt polarity register stores the condition for
 *      which the corresponding external interrupt pin generates an interrupt.
 *
 * @param GpioNum - Specifies the GPIO pin
 *
 * @return The interrupt polarity setting for the GPIO pin
 *
 * @note The SysLED (HALI_GPIO_SYSLED) is not supported by this function.
 ******************************************************************************/
HALI_GPIO_RISING_OR_FALLING haliGpioGetInterruptRiseOrFall( HALI_GPIO_PIN GpioNum );


/**
 * @Name:   haliGpioSetInterruptRiseOrFall()
 *
 * @Description: This function sets the interrupt polarity for a GPIO pin.
 *               The interrupt polarity bits set the condition for which the
 *               corresponding external interrupt pin generates an interrupt.
 *
 * @param GpioNum - Specifies the GPIO pin
 * @param NewValue - The interrupt polarity settings for a GPIO pin.
 *
 * @retval HALI_GPIO_SUCCESS - Completed successfully
 * @retval HALI_GPIO_ERROR_BAD_PARAMETER - An invalid param value was supplied
 *
 * @note The SysLED (HALI_GPIO_SYSLED) is not supported by this function.
 ******************************************************************************/
HALI_GPIO_STATUS haliGpioSetInterruptRiseOrFall( HALI_GPIO_PIN GpioNum,
                                                 HALI_GPIO_RISING_OR_FALLING NewValue );


/**
 * @Name:   haliGpioGetInterruptLevelOrEdge()
 *
 * @Description: Returns the interrupt edge setting for a GPIO pin.
 *               The interrupt edge bits indicate the condition for which the
 *               corresponding external interrupt pin generates an interrupt.
 *
 * @param GpioNum - Specifies the GPIO pin
 *
 * @return The interrupt edge setting for a GPIO pin.
 *
 * @note The SysLED (HALI_GPIO_SYSLED) is not supported by this function.
 ******************************************************************************/
HALI_GPIO_LEVEL_OR_EDGE haliGpioGetInterruptLevelOrEdge( HALI_GPIO_PIN GpioNum );


/**
 * @Name:   haliGpioSetInterruptLevelOrEdge()
 *
 * @Description: This function sets the interrupt edge setting for a GPIO pin.
 *               The interrupt edge bits set the condition for which the
 *               corresponding external interrupt pin generates an interrupt.
 *
 * @param GpioNum - Specifies the GPIO pin
 * @param NewValue - The interrupt edge setting (LEVEL or EDGE).
 *
 * @retval HALI_GPIO_SUCCESS - Completed successfully
 * @retval HALI_GPIO_ERROR_BAD_PARAMETER - An invalid param value was supplied
 *
 * @note The SysLED (HALI_GPIO_SYSLED) is not supported by this function.
 ******************************************************************************/
HALI_GPIO_STATUS haliGpioSetInterruptLevelOrEdge( HALI_GPIO_PIN GpioNum,
                                                  HALI_GPIO_LEVEL_OR_EDGE NewValue );


/**
 * @Name:   haliGpioGetInterruptResync()
 *
 * @Description: Returns the interrupt resync setting for a GPIO pin.
 *               The interrupt resync bit indicates the condition for which the
 *               corresponding external interrupt pin generates an interrupt.
 *
 * @param GpioNum - Specifies the GPIO pin
 *
 * @return The interrupt resync setting for the GPIO pin.
 *
 * @note The interrupt resync bits set the condition for which the corresponding
 *       external interrupt pin generates an interrupt. The GPIO input data is
 *       synchronized to the internal clock and the incoming data will be delayed
 *       two clock cycles to the GPIO Data In register.
 *       The SysLED (HALI_GPIO_SYSLED) is not supported by this function.
 ******************************************************************************/
HALI_GPIO_TOGGLE haliGpioGetInterruptResync( HALI_GPIO_PIN GpioNum );


/**
 * @Name:   haliGpioSetInterruptResync()
 *
 * @Description: Sets the interrupt resync setting for a GPIO pin.
 *               The interrupt resync bits set the condition for which the
 *               corresponding external interrupt pin generates an interrupt.
 *
 * @param GpioNum - Specifies the GPIO pin
 * @param NewValue - The interrupt resync setting.
 *
 * @retval HALI_GPIO_SUCCESS - Completed successfully
 * @retval HALI_GPIO_ERROR_BAD_PARAMETER - An invalid param value was supplied
 *
 * @note The SysLED (HALI_GPIO_SYSLED) is not supported by this function.
 ******************************************************************************/
HALI_GPIO_STATUS haliGpioSetInterruptResync( HALI_GPIO_PIN GpioNum,
                                             HALI_GPIO_TOGGLE NewValue );


/**
 * @Name:   haliGpioGetEnableIrq()
 *
 * @Description: Returns the interrupt enables for a GPIO pin.
 *
 * @param GpioNum - Specifies the GPIO pin
 *
 * @return The IRQ enable state.
 *
 * @note The SysLED (HALI_GPIO_SYSLED) is not supported by this function.
 ******************************************************************************/
HALI_GPIO_TOGGLE haliGpioGetEnableIrq( HALI_GPIO_PIN GpioNum );


/**
 * @Name:   haliGpioSetEnableIrq()
 *
 * @Description: This function is used to enable interrupts for a GPIO pin.
 *
 * @param GpioNum - Specifies the GPIO pin
 * @param NewValue - The IRQ enables for a GPIO pin.
 *
 * @retval HALI_GPIO_SUCCESS - Completed successfully
 * @retval HALI_GPIO_ERROR_BAD_PARAMETER - An invalid param value was supplied
 *
 * @note The SysLED (HALI_GPIO_SYSLED) is not supported by this function.
 ******************************************************************************/
HALI_GPIO_STATUS haliGpioSetEnableIrq( HALI_GPIO_PIN GpioNum, HALI_GPIO_TOGGLE NewValue );


/**
 * @Name:   haliGpioGetIrqStatus()
 *
 * @Description: Returns interrupt status for a GPIO pin.
 *
 * @param GpioNum - Specifies the GPIO pin
 *
 * @return The interrupt status for the GPIO pin. The IRQ status is only
 *         reported if the corresponding GPIO enable register is set, otherwise
 *         an error is returned.
 *
 * @note The SysLED (HALI_GPIO_SYSLED) is not supported by this function.
 ******************************************************************************/
HALI_GPIO_SETTING haliGpioGetIrqStatus( HALI_GPIO_PIN GpioNum );


/**
 * @Name:   haliGpioClearIrqStatus()
 *
 * @Description: Clears the interrupt status for a GPIO pin.
 *
 * @param GpioNum - Specifies the GPIO pin
 *
 * @retval HALI_GPIO_SUCCESS - Completed successfully
 * @retval HALI_GPIO_ERROR_BAD_PARAMETER - An invalid param value was supplied
 *
 * @note The SysLED (HALI_GPIO_SYSLED) is not supported by this function.
 ******************************************************************************/
HALI_GPIO_STATUS haliGpioClearIrqStatus( HALI_GPIO_PIN GpioNum );


/**
 * @Name:   haliGpioGetRawIrqStatus()
 *
 * @Description: Returns the raw interrupt status for a GPIO pin. This function
 *               differs from #haliGpioGetIrqStatus() in that the status
 *               returned by #haliGpioGetIrqStatus() is filtered by the IRQ
 *               enables while the raw IRQ status is not.
 *
 * @param GpioNum - Specifies the GPIO pin
 *
 * @return The interrupt status for the GPIO pin. #HALI_GPIO_SET indicates
 *         active enabled interrupt.
 *
 * @note The SysLED (HALI_GPIO_SYSLED) is not supported by this function.
 *****************************************************************************/
HALI_GPIO_SETTING haliGpioGetRawIrqStatus( HALI_GPIO_PIN GpioNum );


/**
 * @Name:   haliGpioClearEnable()
 *
 * @Description: Clears the interrupt enables for a GPIO pin.
 *
 * @param GpioNum - Specifies the GPIO pin
 *
 * @retval HALI_GPIO_SUCCESS - Completed successfully
 * @retval HALI_GPIO_ERROR_BAD_PARAMETER - An invalid param value was supplied
 *
 * @see haliGpioSetEnableIrq() for more information on enabling interrupts
 *
 * @note The SysLED (HALI_GPIO_SYSLED) is not supported by this function.
 *****************************************************************************/
HALI_GPIO_STATUS haliGpioClearEnable( HALI_GPIO_PIN GpioNum );


/**
 * @Name:   haliGpioGetDataDirection()
 *
 * @Description: Returns the data direction for a GPIO pin.
 *
 * @param GpioNum - Specifies the GPIO pin
 *
 * @retval HALI_GPIO_DIRECTION_INPUT - pin is input only
 * @retval HALI_GPIO_DIRECTION_OUTPUT_DRAIN - pin is open-drain output
 * @retval HALI_GPIO_DIRECTION_OUTPUT_SOURCE - pin is open-source output
 * @retval HALI_GPIO_DIRECTION_OUTPUT_PUSHPULL - pin is push-pull output
 * @retval HALI_GPIO_DIRECTION_DISABLE - input and output both disabled
 ******************************************************************************/
HALI_GPIO_DIRECTION haliGpioGetDataDirection( HALI_GPIO_PIN GpioNum );


/**
 * @Name: haliGpioSetDataDirection()
 *
 * @Description: Sets the data direction for a GPIO pin.
 *
 * @param GpioNum - Specifies the GPIO pin
 * @param Direction - The GPIO direction setting
 *
 * @retval HALI_GPIO_SUCCESS - Completed successfully
 * @retval HALI_GPIO_ERROR_BAD_PARAMETER - An invalid param value was supplied
 ******************************************************************************/
HALI_GPIO_STATUS haliGpioSetDataDirection( HALI_GPIO_PIN GpioNum,
                                           HALI_GPIO_DIRECTION Direction );


/**
 * @Name:   haliGpioGetDataOut()
 *
 * @Description: Returns the current output status of a GPIO pin. The status
 *               is driven on the pin when the pin is enabled as an output.
 *
 * @param GpioNum - Specifies the GPIO pin
 *
 * @return The data out values for the GPIO pin.
 *
 * @see haliGpioSetDataDirection() for details on how to enable a GPIO as
 *      an output.
 ******************************************************************************/
HALI_GPIO_SETTING haliGpioGetDataOut( HALI_GPIO_PIN GpioNum );


/**
 * @Name:   haliGpioSetDataOut()
 *
 * @Description: Sets the output data value of a GPIO pin. The pin must be
 *               enabled as an output or the setting has no effect. The atomic
 *               register is used to make this function re-entrant.
 *
 * @param GpioNum - Specifies the GPIO pin
 * @param NewValue - Output value of the GPIO pin
 *
 * @retval HALI_GPIO_SUCCESS - Completed successfully
 * @retval HALI_GPIO_ERROR_BAD_PARAMETER - An invalid param value was supplied
 *
 * @see haliGpioSetDataDirection() for details on how to enable a GPIO as
 *      an output.
 ******************************************************************************/
HALI_GPIO_STATUS haliGpioSetDataOut( HALI_GPIO_PIN GpioNum, HALI_GPIO_SETTING NewValue );


/**
 * @Name:   haliGpioGetDataIn()
 *
 * @Description: Retrieves the current GPIO value for a GPIO pin configured as
 *               an input.
 *
 * @param GpioNum - Specifies the GPIO pin
 *
 * @return The data in setting for the GPIO pin.
 *
 * @see haliGpioSetDataDirection() for details on how to enable a GPIO as
 *      an input.
 ******************************************************************************/
HALI_GPIO_SETTING haliGpioGetDataIn( HALI_GPIO_PIN GpioNum );


/**
 * @Name:   haliGpioGetInterruptType()
 *
 * @Description: This API returns the interrupt type setting.
 *
 * @retval #HALI_GPIO_IRQ_ENABLED  ARM IRQ interrupt is enabled
 * @retval #HALI_GPIO_FIQ_ENABLED  ARM FIQ interrupt is enabled
 * @retval #HALI_GPIO_IRQ_FIQ_DISABLED  All GPIO interrupts are disabled
 * @retval #HALI_GPIO_INVALID_PARAMETER
 *
 * @note The SysLED (HALI_GPIO_SYSLED) is not supported by this function.
 ******************************************************************************/
HALI_GPIO_ARM_IRQ_FIQ_SETTING haliGpioGetInterruptType( void );


/**
 * @Name:   haliGpioSetInterruptType()
 *
 * @Description: Sets and enables the GPIO interrupt to ARM IRQ, ARM FIQ, or
 *               disables interrupts. If interrupt type is set
 *               to ARM IRQ, a user callback function ('CallbackFn' parameter)
 *               must  be  provided, otherwise the CallbackFn parameter is
 *               ignored. For ARM FIQ, the user should  use/update  the  OEM  FIQ
 *               handling  mechanism for GPIO interrupts.
 *
 * @param GpioIrqFiqSetting - ARM IRQ, ARM FIQ, or disabled  interrupt setting.
 * @param CallbackFn - Callback to register for ARM IRQ interrupt type.
 *
 * @retval HALI_GPIO_SUCCESS - Completed successfully
 * @retval HALI_GPIO_ERROR_BAD_PARAMETER - An invalid param value was supplied
 * @retval HALI_GPIO_ERROR_INTEN - An error occurred while enabling interrupts
 *
 * @note It  is  a  requirement  that  the function that is registered to handle
 *       the  GPIO  interrupt  MUST  call  haliGpioClearIrqStatus() to clear all
 *       outstanding  interrupts  prior  to returning. If the interrupts are not
 *       cleared  then  the interrupt handler will either be reentered or future
 *       interrupts  will  be  ignored  depending on the interrupt level or edge
 *       setting.
 *       If  both ARM IRQ and FIQ are disabled for GPIO, then ARM will not take
 *       any GPIO interrupt. The GPIO interrupts will have to be polled.
 *       The SysLED (HALI_GPIO_SYSLED) is not supported by this function.
 ******************************************************************************/
HALI_GPIO_STATUS haliGpioSetInterruptType( HALI_GPIO_ARM_IRQ_FIQ_SETTING GpioIrqFiqSetting,
                          PTR_HALI_GPIO_INTERRUPT_CALLBACK_FN CallbackFn );


/**
 * @Name: haliGpioInit()
 *
 * @Description: Initializes the GPIO block.
 *
 * @param PtrGpioCfgPage - Pointer to the populated GPIO configuration data.
 *
 * @note This API deals with the standard GPIO block and not the LED block.
 *       This API does not enable the APB-GPIO interrupts. To enable the
 *       interrupts use haliGpioSetInterruptType() API after calling
 *       haliGpioInit().
 ******************************************************************************/
void haliGpioInit( PTR_HALI_MFG_CONFIG_GPIO PtrGpioCfgPage );


/**
 * @Name: haliGpioRunDiagnostics()
 *
 * @Description: Runs gpio input and output tests
 *
 * @param TestMode - Specifies which test to run, must be 0 or 1
 *
 *****************************************************************************/
void haliGpioRunDiagnostics(U32 TestMode );

/**
 * @Name:   haliGpioGetDataInRegs()
 *
 * @Description: Retrieves the current GPIO DataIn dwords.
 *
 * @param PtrReg - Pointer to a GPIO Dowrds to be returned
 *
 * @retval HALI_GPIO_SUCCESS - Completed successfully
 * @retval HALI_GPIO_ERROR_NULL_POINTER - Provided parameter pointer was null
 ******************************************************************************/
HALI_GPIO_STATUS haliGpioGetDataInRegs( PU32 PtrGpioDataIn );

/** @} */

#endif

