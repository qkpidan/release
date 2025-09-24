/***************************************************************************
 *                                                                         *
 *  (c) 2011-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliADC.h
 *          Title:  Analog to Digital Converter
 *     Programmer:  Prasad Kadam
 *  Creation Date:  June 01, 2011
 *
 *  Version History
 *  ---------------
 *
 *  Date        Who       Description
 *  ----------  -------   ------------------------------------------------------
 *  05/23/19    KF        PEXSW-1202: Add Doxygen descriptions
 *  11/23/18    SP        PEXSW-601: Changes for single-ended ADC measurement
 *  07/19/17    JM        SCGCQ01204606: Support new ADC
 *  08/29/16    BP        SCGCQ01170352: Updated Doxygen for Atlas
 *  09/02/15    SS        Updated for Dragon apAdc hardware (SCGCQ00920009).
 *  08/13/14    SVN       SCGCQ00738755: Copyright header updated.
 *  07/19/13    AKS       ER SCGCQ00418657: Updated doxygen documentation.
 *  05/02/13    DJG       Updated the description for haliAdcInit() to include
 *                        a reference to the chip pin ADCTEMP_VDD15
 *                        (SCGCQ00432654).
 *  06/01/11    KP        Initial version.
 *
 *
 * Description
 * ------------
 *  This is API include file for ADC APIs/enumerations and data structures.
 *
 *------------------------------------------------------------------------------
 */
#ifndef _HALI_ADC_H
#define _HALI_ADC_H

/** @addtogroup haliADC  A to D Converter Temperature / Voltage Sensor
 *
 * Provides data structures and APIs for ADC support
 *
 *  @{
 */

/**
 *  Map EXTERNAL ADC pins to ADC channels
 */
#define HALI_ADC_EXT_INPUT_CH_2 2
#define HALI_ADC_EXT_INPUT_CH_3 3

/*
 * Enumerations
 */

/**
 *  ADC block numbers
 */
typedef enum _HALI_ADC_BLOCK_NUM
{
    /** ADC Block 0 */
    HALI_ADC_BLOCK_NUM_0 = 0,
    /** ADC Block 1 */
    HALI_ADC_BLOCK_NUM_1 = 1,
    /** ADC Block 2 */
    HALI_ADC_BLOCK_NUM_2 = 2
} HALI_ADC_BLOCK_NUM;

/**
 * HALI_ADC_STATUS enumerates values returned by various ADC APIs.
 */
typedef enum _HALI_ADC_STATUS
{
    /** API operation successful. */
    HALI_ADC_STATUS_SUCCESS,

    /** ADC initialization failed */
    HALI_ADC_STATUS_INIT_FAILED,

    /** Configuration parameters validation failed */
    HALI_ADC_STATUS_INVALID_CONFIG,

    /** No valid ADC reading available */
    HALI_ADC_STATUS_DATA_NOT_READY,

    /** Null pointer specified */
    HALI_ADC_STATUS_NULL_POINTER,

    /** Out of range channel input */
    HALI_ADC_STATUS_INVALID_CHL,

    /** Out of range block number */
    HALI_ADC_STATUS_INVALID_BLK_NUM,

    /** Mutex error */
    HALI_ADC_STATUS_MUTEX_ERROR

}HALI_ADC_STATUS, *PTR_HALI_ADC_STATUS;


/**
 *  ADC Input Channels
 */
typedef enum _HALI_ADC_INPUT_CHANNEL
{
    /** ADC embedded chip sensor */
    HALI_ADC_INPUT_CHANNEL_0,

    /** ADC remote sensor1 */
    HALI_ADC_INPUT_CHANNEL_1,

    /** ADC remote sensor2 */
    HALI_ADC_INPUT_CHANNEL_2,

    /** ADC remote sensor3 */
    HALI_ADC_INPUT_CHANNEL_3,

    /** ADC remote sensor4 */
    HALI_ADC_INPUT_CHANNEL_4,

    /** ADC remote sensor5 */
    HALI_ADC_INPUT_CHANNEL_5,

    /** ADC remote sensor6 */
    HALI_ADC_INPUT_CHANNEL_6,

    /** ADC remote sensor7 */
    HALI_ADC_INPUT_CHANNEL_7,

    /** Maximum input channels */
    HALI_ADC_MAX_INPUT_CHANNELS,

    /** Invalid input specified */
    HALI_ADC_INPUT_INVALID
}HALI_ADC_INPUT_CHANNEL, *PTR_HALI_ADC_INPUT_CHANNEL;


/**
 *  Modes for each ADC Channel
 */
typedef enum _HALI_ADC_MODE
{
    /** Temperature Mode */
    HALI_ADC_MODE_TEMP,
    /** Voltage Mode */
    HALI_ADC_MODE_VOLTAGE,
    /** Channel not used */
    HALI_ADC_MODE_NOT_USED
} HALI_ADC_MODE, *PTR_HALI_ADC_MODE;

/*
 * APIs
 */

 /**
 *
 * @Name:   haliAdcPowerDown()
 *
 * @Description: The API is used for powering down the ADC hardware module
 *
 * @param BlockNum       Block Number to be used
 *
 * @return  HALI_ADC_STATUS  Status of ADC operation
 *
 ****************************************************************************/
 HALI_ADC_STATUS haliAdcPowerDown( HALI_ADC_BLOCK_NUM BlockNum );


/**
 *
 * @Name:   haliAdcPowerUp()
 *
 * @Description: The API is used for powering up the ADC hardware module.
 *
 * @param BlockNum       Block Number to be used
 *
 * @return  HALI_ADC_STATUS  Status of ADC operation
 *
 * @note  It takes 100uS for the internal circuitry to become functional.
 *         The API internally sleeps for 1ms for power up to complete.
 *
 *****************************************************************************/
HALI_ADC_STATUS haliAdcPowerUp( HALI_ADC_BLOCK_NUM BlockNum );


/**
 *
 * @Name:   haliAdcInit()
 *
 * @Description: ADC initialization API.
 *               Creates ADC event flag and ADC mutex.
 *               Registers ADC interrupt
 *
 * @param BlockNum       Block Number to be used
 *
 * @retval #HALI_ADC_STATUS_SUCCESS       ADC module initialized successfully
 * @retval #HALI_ADC_STATUS_INIT_FAILED   ADC module initialization failed
 *
 *****************************************************************************/
HALI_ADC_STATUS haliAdcInit( HALI_ADC_BLOCK_NUM BlockNum );


/**
 *
 * @Name:                haliAdcLock()
 *
 * @Description:         This API locks ADC access for a thread till it
 *                       calls haliAdcUnlock(). This API if used provides
 *                       protection from concurrent access to the ADC module.
 *
 *                       All other threads waiting for ADC access will wait till
 *                       the thread owning the lock calls haliAdcUnlock() API
 *
 * @param BlockNum       Block Number to be used
 *
 * @return #HALI_ADC_STATUS Possible values of ADC status
 *
 * @note The ADC hardware can have only one active configuration at any time and
 *        ADC locking mechanism should be used to guard the active configuration.
 *        For example, consider that Thread1 has configured the ADC for
 *        temperature sensing and is expecting conversion to happen. If at this
 *        time, Thread2 changes the configuration to VIN1, then Thread1 might get
 *        an incorrect reading. ADC locking will make sure that active configuration
 *        does not change during conversion.
 *
 * @note If a thread has locked the ADC, then only that thread can unlock it.
 *        Internally ADC lock is implemented using a Mutex. The API waits on Mutex
 *        with 'wait forever' option.
 *
 * @note This API cannot be called from interrupt context
 *
 *****************************************************************************/
HALI_ADC_STATUS haliAdcLock( HALI_ADC_BLOCK_NUM BlockNum );


/**
 *
 * @Name:                haliAdcUnlock()
 *
 * @Description:         This API unlocks ADC access for a thread.
 *
 * @param BlockNum       Block Number to be used
 *
 * @return #HALI_ADC_STATUS Possible values of ADC status
 *
 * @note If a thread has locked the ADC, then only that thread can unlock it.
 *        Internally ADC lock is maintained as a Mutex
 *
 * @note This API cannot be called from interrupt context
 *
 *****************************************************************************/
HALI_ADC_STATUS haliAdcUnlock( HALI_ADC_BLOCK_NUM BlockNum );


/**
 *
 * @Name:                haliAdcConvertToVoltage()
 *
 * @Description:         This API converts 16-bit reading from ADC to its
 *                       corresponding voltage value
 *
 * @param Reading        Value to be converted to voltage.
 *
 * @param IsDifferential Indicates if the value needs to be processed as a
 *                       differential mode or single-ended mode reading.
 *
 * @return Voltage       Converted voltage reading will be
 *                       returned in millivolts.
 *
 *****************************************************************************/
U32  haliAdcConvertToVoltage( U16 Reading, BOOL IsDifferential );


/**
 *
 * @Name:                haliAdcConvertToTemperature()
 *
 * @Description:         This API converts 16-bit reading from ADC to its
 *                       corresponding temperature value
 *                       The exact equation for conversion is,
 *                       Read value from ADC corresponds directly to the
 *                       measured temperature in degrees Celsius and appears
 *                       as a binary signed integer and positive fraction in
 *                       SQ9.7 format(the 9 MSB's are the signed integer part
 *                       and the 7 LSB's are the positive fractional part). By
 *                       specification, the range is -55C to +150-C .
 *                       We return Celcius * 10 value to user so 13.4 would be
 *                       returned as 134 etc. If user wants to perform a higher
 *                       precision calculation, that can be done using the read
 *                       API and doing the calculation inside the application
 *                       code.
 *
 * @param Reading        Value to be converted to temperature.
 *
 * @return Temperature   Converted temperature reading will be
 *                       returned. The value will be multiplied by decimal 10.
 *                       For example, if temperature is 13.4*C then value returned
 *                       will be 134 decimal.
 *
 *****************************************************************************/
S32 haliAdcConvertToTemperature( U16 Reading );


/**
 *
 * @Name:                haliAdcConfigure()
 *
 * @Description:         Configures ADC. Hardware polling will be enabled on
 *                       channels measuring voltage or temperature.
 *
 * @param BlockNum       Block Number to be used
 *
 * @param Channel        Input channel to configure.
 *
 * @param ChannelCfg     Specify whether this channel is measuring temperature,
 *                       voltage, or not used.
 *
 * @retval HALI_ADC_STATUS_SUCCESS ADC configured successfully with settings provided.
 *
 * @retval HALI_ADC_STATUS_INVALID_CONFIG ADC configuration invalid.
 *
 * @note This function has multiple return values
 *
 *****************************************************************************/
HALI_ADC_STATUS haliAdcConfigure( HALI_ADC_BLOCK_NUM BlockNum,
                                  HALI_ADC_INPUT_CHANNEL Channel,
                                  HALI_ADC_MODE ChannelCfg );


/**
 *
 * @Name:                haliAdcRead()
 *
 * @Description:         Read the current voltage or temperature reading on ADC.
 *
 * @param BlockNum       Block Number to be used
 *
 * @param Channel        Input channel to read.
 *
 * @param PtrReading     Pointer to where raw 16-bit ADC reading will be stored
 *
 * @param PtrAdcMode     Pointer to where ADC mode will be stored
 *
 * @return HALI_ADC_STATUS  Status of ADC read operation
 *
 *****************************************************************************/
HALI_ADC_STATUS haliAdcRead( HALI_ADC_BLOCK_NUM BlockNum,
                             HALI_ADC_INPUT_CHANNEL Channel,
                             PU16 PtrReading,
                             PTR_HALI_ADC_MODE PtrAdcMode );

/** @} */

#endif
