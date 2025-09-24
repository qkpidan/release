/***************************************************************************
 *                                                                         *
 *  (c) 2008-2014 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  ADT7476A.h
 *          Title:  Header definitions for ADT7476A
 *     Programmer:  Vilvakumar S
 *  Creation Date:  July 08, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  08/13/14  AVT   SCGCQ00738751: Copyright header updated.
 *  02/15/11  SBK   SCGCQ00176900. SES porting from BOBCAT to COBRA.
 *  05/05/09  AVT   Added support for voltage sensor.
 *  04/17/09  JPS   Fixed Header Defines as they were out of order
 *                  Added new defines for new register operations.
 *  03/24/08  Vilva Addressed review comments provided on Mar09.
 *  03/23/09  SM    Addressed coding standard issues.
 *  07/08/08  Vilva Initial version.
 *
 *
 * Description
 * ------------
 *  This file contains the function prototypes and data types to be used
 * for the ADT7476A interface.
 *
 *-------------------------------------------------------------------------
 */
#ifndef _ADT7476A
#define _ADT7476A
#include "haliApi.h"


/*
* ADT peripheral register offsets
*/
#define ADT_2POINT5V_READING_REGISTER_OFFSET 		( 0x20 )
#define ADT_VCCP_READING_REGISTER_OFFSET 			( 0x21 )
#define ADT_VCC_READING_REGISTER_OFFSET 			( 0x22 )
#define ADT_5V_READING_REGISTER_OFFSET 				( 0x23 )
#define ADT_12V_READING_REGISTER_OFFSET 			( 0x24 )
#define ADT_TEMP0_READING_REGISTER_OFFSET           ( 0x25 )
#define ADT_TEMP1_READING_REGISTER_OFFSET           ( 0x26 )
#define ADT_TEMP2_READING_REGISTER_OFFSET           ( 0x27 )
#define ADT_FAN0_TACH_LOW_REGISTER_OFFSET           ( 0x28 )
#define ADT_FAN0_TACH_HIGH_REGISTER_OFFSET          ( 0x29 )
#define ADT_FAN1_TACH_LOW_REGISTER_OFFSET           ( 0x2a )
#define ADT_FAN1_TACH_HIGH_REGISTER_OFFSET          ( 0x2b )
#define ADT_FAN2_TACH_LOW_REGISTER_OFFSET           ( 0x2c )
#define ADT_FAN2_TACH_HIGH_REGISTER_OFFSET          ( 0x2d )
#define ADT_PWM0_CURRENT_DUTY_CYCLE                 ( 0x30 )
#define ADT_PWM1_CURRENT_DUTY_CYCLE                 ( 0x31 )
#define ADT_PWM2_CURRENT_DUTY_CYCLE                 ( 0x32 )
#define ADT_PWM1_MAX_DUTY_CYCLE_REGISTER_OFFSET     ( 0x38 )
#define ADT_PWM3_MAX_DUTY_CYCLE_REGISTER_OFFSET     ( 0x3A )
#define ADT_MONITOR_ENABLE_nPWM_REGISTER_OFFSET     ( 0x40 )
#define ADT_PWM1_CONTROL_MODE_REGISTER_OFFSET       ( 0x5c )
#define ADT_PWM3_CONTROL_MODE_REGISTER_OFFSET       ( 0x5e )
#define ADT_PWM1_FREQUENCY_CONTROL_REGISTER_OFFSET  ( 0x5F )
#define ADT_PWM3_FREQUENCY_CONTROL_REGISTER_OFFSET  ( 0x61 )
#define ADT_PWM1_MIN_DUTY_CYCLE_REGISTER_OFFSET     ( 0x64 )
#define ADT_PWM3_MIN_DUTY_CYCLE_REGISTER_OFFSET     ( 0x66 )
#define ADT_INTERRUPT_MASK_REGISTER_OFFSET          ( 0x74 )
#define ADT_INTERRUPT_MASK_REGISTER_2_OFFSET        ( 0x75 )
#define ADT_SMBALERT_nTHERM_REGISTER_OFFSET         ( 0x78 )
#define ADT_TEMPERATURE_FORMAT_REGISTER_OFFSET      ( 0x7c )
#define ADT_CONFIG_4_REGISTER_OFFSET                ( 0x7d )




/*
* ADT peripheral reg settings
*/
#define ADT_TEMPERATURE_FORMAT_2sC ( 0x01 )
#define ADT_INTERRUPT_MASK_ALL ( 0xFF )
#define ADT_MANUAL_MODE ( 0xE0 )
#define ADT_SET_PWM_FREQUENCY_TO_22_5KHZ (0x08)
#define ADT_PWM_MIN_DUTY_CYCLE ( 0x00 )
#define ADT_PWM_MAX_DUTY_CYCLE ( 0xFF )
#define ADT_ENABLE_SMBALERT_DISABLE_nTHERM ( 0x01 )
#define ADT_ENABLE_MONITORING_AND_USE_MAXSPEED ( 0x09 )
#define ADT_ENABLE_MONITORING (0x1)
#define ADT_THERMn_DISABLE (0x4)
/*
 * Fan speed Ranges
 */
#define FAN_SPEED_ZERO_HI 0
#define FAN_SPEED_LOWEST_HI 100
#define FAN_SPEED_SECOND_LOWEST_HI 1000
#define FAN_SPEED_THIRD_LOWEST_HI 4500
#define FAN_SPEED_INTERIM_HI 5500
#define FAN_SPEED_THIRD_HIGHEST_HI 7500
#define FAN_SPEED_SECOND_HIGHEST_HI 9500
#define FAN_SPEED_HIGHEST 10000
/*
 * The customer should set this frequency and the MAX-Speed
 * based on the fan that is being used with the ADT
 */
#define ADT_FAN_FREQ 90000      /*Fan Frequency for ADT7476A, 2 pulses per revolution.*/
#define ADT_MAX_SPEED 10000     /*10000rpm is an assumption as per data sheet*/
                            /* Calibration needed for the MaxSpeed.*/
#define ADT_TIMEOUT_VALUE 5000

/*
 * The following constants are picked up from the ADT7476 Datasheet
 */
#define ADT_12V_CALIBRATION_FACTOR 1560
#define ADT_5V_CALIBRATION_FACTOR 650
#define ADT_2POINT5V_CALIBRATION_FACTOR 320
#define ADT_VCCP_CALIBRATION_FACTOR 293
#define ADT_VCC_CALIBRATION_FACTOR 420
/*
 * The division factor is decided such that the result is in terms of 10mV.
 */
#define TEN_MV_DIVISIBLE_FACTOR 1000
/*
 * To get the actual 10 bit result the received 8 bit value must be left shifted
 * by 2.
 */
#define ADT_TEN_BIT_CONVERSION (0x02)


/* ISTWI APIs accept a hardware timeout value which is the maximum amount of
 * time  the hardware will wait for given ISTWI transaction to complete. For
 * ADT-ISTWI transactions this timeout is configured/set to 2 seconds.
 */
#define ADT_ISTWI_HW_TIMEOUT_TICKS (2000000 / haliOsGetMicrosecPerTick())


/*
* ADT APIs return values
*/
typedef enum _ADT_STATUS
{
    ADT_SUCCESS = 0,
    ADT_FAILURE,
    ADT_INVALID_SENSOR
}ADT_STATUS;

/*
 * ADT Temperature sensors enumeration
 */
typedef enum _ADT_TEMP_SENSOR_ID
{
    ADT_EXPANDER_DIE_TEMP_SENSOR,
    ADT_PERIPHERAL_TEMP_SENSOR,
    ADT_AMBIENT_TEMP_SENSOR
} ADT_TEMP_SENSOR_ID, *PTR_ADT_TEMP_SENSOR_ID;

/*
 * ADT Voltage sensors enumeration
 */
typedef enum _ADT_VOLTAGE_SENSOR_ID
{
    ADT_2POINT5V_SENSOR,
    ADT_VCCP_SENSOR,
    ADT_VCC_SENSOR,
    ADT_5V_SENSOR,
    ADT_12V_SENSOR
} ADT_VOLTAGE_SENSOR_ID, *PTR_ADT_VOLTAGE_SENSOR_ID;

/**
 * @Name:   adt7476AInit()
 *
 * @Description: This API initializes the ADT.
 *
 * @param Channel - The ISTWI channel on which the ADT7476A is based.
 * @param IstwiAddress - The ISTWI address of the ADT7476A peripheral.
 * @retval #ADT_FAILURE - Initialization failed.
 * @retval #ADT_SUCCESS - Initialization successfull.
 *****************************************************************************/
ADT_STATUS adt7476AInit( HALI_ISTWI_CHANNEL Channel,
                         HALI_ISTWI_ADDRESS IstwiAddress );

/**
 * @Name:   adt7476AGetTemperature()
 *
 * @Description: This API reports the temperature sensed by the sensor.
 *
 * @param Channel - The ISTWI channel on which the ADT7476A is based.
 * @param IstwiAddress - The ISTWI address of the ADT7476A peripheral.
 * @param SensorId - The sensor whose temperature is to be sensed.
 * @param PtrTemp - Pointer to S8 variable in which current
 *         temperature sensed by sensor in range -63 to 127
 *         degrees in two's complement format is returned.
 * @retval #ADT_FAILURE - Temperature acquisition failed.
 * @retval #ADT_SUCCESS - Temperature acquisition successfull.
 * @note
 *
 *****************************************************************************/
ADT_STATUS adt7476AGetTemperature( HALI_ISTWI_CHANNEL Channel,
                                   HALI_ISTWI_ADDRESS IstwiAddress,
                                   ADT_TEMP_SENSOR_ID SensorId,
                                   PS8 PtrTemp);

/**
 * @Name:   adt7476AGetVoltage()
 *
 * @Description: This API reports the voltage sensed by the sensor.
 *
 * @param Channel - The ISTWI channel on which the ADT7476A is based.
 * @param IstwiAddress - The ISTWI address of the ADT7476A peripheral.
 * @param SensorId - The sensor whose voltage is to be sensed.
 * @param PtrVoltage - Pointer to U32 variable in which current voltage sensed
 *                      by sensor is returned.
 * @retval #ADT_FAILURE - Voltage acquisition failed.
 * @retval #ADT_SUCCESS - Voltage acquisition successful.
 * @note
 *
 *****************************************************************************/
ADT_STATUS adt7476AGetVoltage( HALI_ISTWI_CHANNEL Channel,
                                   HALI_ISTWI_ADDRESS IstwiAddress,
                                   ADT_VOLTAGE_SENSOR_ID SensorId,
                                   PU32 PtrVoltage );



/*
 * ADT Fan controller enumeration
 * Note: The Fan2 and Fan3 are connected to the PWM3 of the ADT
 * So we can not have individual control on them.
 */
typedef enum _ADT_FAN_CONTROLLER_ID
{
    ADT_FAN_0,
    ADT_FAN_1,
    ADT_FAN_2n3
} ADT_FAN_CONTROLLER_ID, *PTR_ADT_FAN_CONTROLLER_ID;

/*
 * Fan speed levels enumeration
 */
typedef enum _ADT_FAN_SPEED_LEVEL
{
    ADT_FAN_SPEED_ZERO = 1,
    ADT_FAN_SPEED_LOWEST,
    ADT_FAN_SPEED_SECOND_LOWEST,
    ADT_FAN_SPEED_THIRD_LOWEST,
    ADT_FAN_SPEED_INTERIM,
    ADT_FAN_SPEED_THIRD_HIGHEST,
    ADT_FAN_SPEED_SECOND_HIGHEST,
    ADT_FAN_SPEED_HIGHEST
} ADT_FAN_SPEED_LEVEL, *PTR_ADT_FAN_SPEED_LEVEL;



/**
 * @Name:   adt7476AGetFanSpeedRpm()
 *
 * @Description: This API is used to get the fan speed in RPM.
 *
 * @param Channel - The ISTWI channel on which the ADT7476A is based.
 * @param IstwiAddress - The ISTWI address of the ADT7476A peripheral.
 * @param FanId - The fan whose speed level to get.
 * @param PtrSpeedRpm - Pointer to variable in which the fan
 *                    speed is returned.
 * @retval #ADT_FAILURE - RPM speed acquisition failed.
 * @retval #ADT_SUCCESS - RPM speed acquisition successfull.
 * @note:
 *     only  Tach1  and Tach3 are used for the evaluation platform.
 *     The following formula is used to calculate the speed in RPM.
 *     speedRpm = (FAN_FREQ * 60) / SpeedValue;
 *
 *****************************************************************************/
ADT_STATUS adt7476AGetFanSpeedRpm( HALI_ISTWI_CHANNEL Channel,
                                   HALI_ISTWI_ADDRESS IstwiAddress,
                                   ADT_FAN_CONTROLLER_ID FanId,
                                   U32 *PtrSpeedRpm );

/**
 * @Name:   adt7476AGetFanSpeed()
 *
 * @Description: This API is used to get the speed level of the fan.
 *
 * @param Channel - The ISTWI channel on which the ADT7476A is based.
 * @param IstwiAddress - The ISTWI address of the ADT7476A peripheral.
 * @param FanId - The fan whose speed level to get.
 * @retval #ADT_FAN_SPEED_LEVEL - Fan Speed in terms of Levels
 * @note
 *****************************************************************************/
ADT_FAN_SPEED_LEVEL adt7476AGetFanSpeed (HALI_ISTWI_CHANNEL Channel,
                                     HALI_ISTWI_ADDRESS IstwiAddress,
                                     ADT_FAN_CONTROLLER_ID FanId
                                     );


/**
 * @Name:   adt7476ASetFanSpeed()
 *
 * @Description: This API is used to set the speed level of the fan.
 *
 * @param Channel - The ISTWI channel on which the ADT7476A is based.
 * @param IstwiAddress - The ISTWI address of the ADT7476A peripheral.
 * @param FanId - The fan whose speed is to be set.
 * @param Speed - The speed level to be set.
 * @retval #ADT_FAILURE - setting speed failed.
 * @retval #ADT_SUCCESS - setting speed successfull.
 * @note
 *****************************************************************************/
ADT_STATUS adt7476ASetFanSpeed (HALI_ISTWI_CHANNEL Channel,
                          HALI_ISTWI_ADDRESS IstwiAddress,
                          ADT_FAN_CONTROLLER_ID FanId,
                          ADT_FAN_SPEED_LEVEL Speed
                         );



#endif


