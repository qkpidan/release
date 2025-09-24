/***************************************************************************
 *                                                                         *
 *  (c) 2008-2014 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  adt7476A.c
 *          Title:  Low level driver for adt7476A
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
 *  08/06/09  SBK   Fixed SCGCQ00089704. Corrected fan speed-level mapping in
 *                  adt7476AGetFanSpeed().
 *  07/13/09  SBK   Corrected fan RPM mapping in adt7476ASetFanSpeed()
 *  05/07/09  AVT   Added support for voltage sensor.
 *  04/17/09  JPS   Eval board Heat sink operates off Fan0 PWM1 in ADT Part
 *                  Modified code to control heat sink and fan.
 *  03/24/08  Vilva Addressed code review comments.
 *  03/23/09  SM    Addressed coding standard issues.
 *  12/20/08  Vilva Addressed code review comments.
 *  07/08/08  Vilva Initial version.
 *
 *
 * Description
 * ------------
 *    This file contains the function definitions that are needed
 * for the ADT7476A interface to get Temperature, Voltage, get/set Fan speed.
 *
 *-------------------------------------------------------------------------
 */

#include "adt7476A.h"


/* Hardware timeout value for ISTWI APIs used by this driver. This value is
 * configured during driver init and then never changed.
 */
static U32 sAdtIstwiHwTimeout;


/**
 * @Name:   adt7476AInit()
 *
 * @Description: This API initializes the ADT.
 *
 * @param Channel - The ISTWI channel on which the ADT7476A is based.
 * @param IstwiAddress - The ISTWI address of the ADT7476A peripheral.
 * @retval #ADT_FAILURE - Initialization failed.
 * @retval #ADT_SUCCESS - Initialization successful.
 *
 * @note
 *
 *****************************************************************************/
ADT_STATUS adt7476AInit( HALI_ISTWI_CHANNEL Channel,
                         HALI_ISTWI_ADDRESS IstwiAddress )
{
    U8 arrBlockWr[2] = {0, 0};
    U8 arrBlockRd[2] = {0, 0};
    HALI_ISTWI_STATUS istwiStatus;

    /* Set/fix the hardware timeout for ISTWI APIs used by this driver */
    sAdtIstwiHwTimeout = ADT_ISTWI_HW_TIMEOUT_TICKS;

    /*
     * Set temperature format to 2s complement
     * bit 0 = "1" for ADT_TEMPERATURE_FORMAT_REGISTER
     */
    arrBlockWr[0] = ADT_TEMPERATURE_FORMAT_REGISTER_OFFSET;
    istwiStatus = haliIstwiWriteReadSequence( Channel,
                                              IstwiAddress,
                                              arrBlockWr,
                                              sizeof(U8),
                                              arrBlockRd,
                                              sizeof(U8),
                                              HALI_OS_NO_WAIT,
                                              sAdtIstwiHwTimeout );
    if( istwiStatus != HALI_ISTWI_STATUS_SUCCESS )
    {
        return ADT_FAILURE;
    }
    arrBlockWr[1] = arrBlockRd[0] | ADT_TEMPERATURE_FORMAT_2sC;
    istwiStatus = haliIstwiWrite( Channel,
                                  IstwiAddress,
                                  arrBlockWr,
                                  sizeof(arrBlockWr),
                                  HALI_OS_NO_WAIT,
                                  sAdtIstwiHwTimeout );
    if( istwiStatus != HALI_ISTWI_STATUS_SUCCESS )
    {
        return ADT_FAILURE;
    }

    /* Mask voltage control interrupts(0x74) since 2.5V pin is connected to 1.8V
     * Else it will make the SMBALERT LED on, which we dont want
     */
    arrBlockWr[0] = ADT_INTERRUPT_MASK_REGISTER_OFFSET;
    arrBlockWr[1] = ADT_INTERRUPT_MASK_ALL;
    istwiStatus = haliIstwiWrite( Channel,
                                  IstwiAddress,
                                  arrBlockWr,
                                  sizeof(arrBlockWr),
                                  HALI_OS_NO_WAIT,
                                  sAdtIstwiHwTimeout );
    if( istwiStatus != HALI_ISTWI_STATUS_SUCCESS )
    {
        return ADT_FAILURE;
    }

    arrBlockWr[0] = ADT_INTERRUPT_MASK_REGISTER_2_OFFSET;
    arrBlockWr[1] = ADT_INTERRUPT_MASK_ALL;
    istwiStatus = haliIstwiWrite( Channel,
                                  IstwiAddress,
                                  arrBlockWr,
                                  sizeof(arrBlockWr),
                                  HALI_OS_NO_WAIT,
                                  sAdtIstwiHwTimeout );
    if( istwiStatus != HALI_ISTWI_STATUS_SUCCESS )
    {
        return ADT_FAILURE;
    }


    /* Set Fan1 to manual mode - by PWM config reg(0x5C). so we can
     * modify the speed irrespective of temperature.
     * If the customer does not want to change the speed, put the ADT in
     * AUTO mode.
     */
    arrBlockWr[0] = ADT_PWM1_CONTROL_MODE_REGISTER_OFFSET;
    arrBlockWr[1] = ADT_MANUAL_MODE;
    istwiStatus = haliIstwiWrite( Channel,
                                  IstwiAddress,
                                  arrBlockWr,
                                  sizeof(arrBlockWr),
                                  HALI_OS_NO_WAIT,
                                  sAdtIstwiHwTimeout );
    if( istwiStatus != HALI_ISTWI_STATUS_SUCCESS )
    {
        return ADT_FAILURE;
    }

    /*Need to configure the ADT part to communicate at the PWM frequency of
    the fan (20-25 kHz)*/
    arrBlockWr[0] = ADT_PWM1_FREQUENCY_CONTROL_REGISTER_OFFSET;
    /*Default in register is 0xC4, setting frequency to HighFreq causes
    22.5khz operations*/
    arrBlockWr[1] = 0xC4 | ADT_SET_PWM_FREQUENCY_TO_22_5KHZ;
    istwiStatus = haliIstwiWrite( Channel,
                                  IstwiAddress,
                                  arrBlockWr,
                                  sizeof(arrBlockWr),
                                  HALI_OS_NO_WAIT,
                                  sAdtIstwiHwTimeout );
    if( istwiStatus != HALI_ISTWI_STATUS_SUCCESS )
    {
        return ADT_FAILURE;
    }


    /* Set PWM1 min Duty cycle to 0x00, to make sure we can vary the duty-cycle
     * from 0x00 to maximum.
     */
    arrBlockWr[0] = ADT_PWM1_MIN_DUTY_CYCLE_REGISTER_OFFSET;
    arrBlockWr[1] = ADT_PWM_MIN_DUTY_CYCLE;
    istwiStatus = haliIstwiWrite( Channel,
                                  IstwiAddress,
                                  arrBlockWr,
                                  sizeof(arrBlockWr),
                                  HALI_OS_NO_WAIT,
                                  sAdtIstwiHwTimeout );
    if( istwiStatus != HALI_ISTWI_STATUS_SUCCESS )
    {
        return ADT_FAILURE;
    }



    /* Set PWM1 max Duty cycle to 0xFF, to make sure we can vary the duty-cycle
     * from 0x00 to maximum.
     */
    arrBlockWr[0] = ADT_PWM1_MAX_DUTY_CYCLE_REGISTER_OFFSET;
    arrBlockWr[1] = ADT_PWM_MAX_DUTY_CYCLE;
    istwiStatus = haliIstwiWrite( Channel,
                                  IstwiAddress,
                                  arrBlockWr,
                                  sizeof(arrBlockWr),
                                  HALI_OS_NO_WAIT,
                                  sAdtIstwiHwTimeout );
    if( istwiStatus != HALI_ISTWI_STATUS_SUCCESS )
    {
        return ADT_FAILURE;
    }


    /*Enable SMBALERT and Disable THERM - write 0x78 with 0x01*/
    arrBlockWr[0] = ADT_SMBALERT_nTHERM_REGISTER_OFFSET;
    arrBlockWr[1] = ADT_ENABLE_SMBALERT_DISABLE_nTHERM;
    istwiStatus = haliIstwiWrite( Channel,
                                  IstwiAddress,
                                  arrBlockWr,
                                  sizeof(arrBlockWr),
                                  HALI_OS_NO_WAIT,
                                  sAdtIstwiHwTimeout );
    if( istwiStatus != HALI_ISTWI_STATUS_SUCCESS )
    {
        return ADT_FAILURE;
    }


    /*
     * Turn on monitoring - bit 0 of 0x40
     * Control Fan SPeed using PWM registers- bit 3 of 0x40
     */
    arrBlockWr[0] = ADT_MONITOR_ENABLE_nPWM_REGISTER_OFFSET;
    istwiStatus = haliIstwiWriteReadSequence( Channel,
                                              IstwiAddress,
                                              arrBlockWr,
                                              sizeof(U8),
                                              arrBlockRd,
                                              sizeof(U8),
                                              HALI_OS_NO_WAIT,
                                              sAdtIstwiHwTimeout );
    if( istwiStatus != HALI_ISTWI_STATUS_SUCCESS )
    {
        return ADT_FAILURE;
    }

    arrBlockWr[1] = arrBlockRd[0] | ADT_ENABLE_MONITORING;

    istwiStatus = haliIstwiWrite( Channel,
                                  IstwiAddress,
                                  arrBlockWr,
                                  sizeof(arrBlockWr),
                                  HALI_OS_NO_WAIT,
                                  sAdtIstwiHwTimeout );
    if( istwiStatus != HALI_ISTWI_STATUS_SUCCESS )
    {
        return ADT_FAILURE;
    }

    return ADT_SUCCESS;
}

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
 * @retval #ADT_SUCCESS - Temperature acquisition successful.
 * @note
 *
 *****************************************************************************/
ADT_STATUS adt7476AGetTemperature( HALI_ISTWI_CHANNEL Channel,
                                   HALI_ISTWI_ADDRESS IstwiAddress,
                                   ADT_TEMP_SENSOR_ID SensorId,
                                   PS8 PtrTemp
                   )
{
    ADT_STATUS adtStatus = ADT_SUCCESS;
    HALI_ISTWI_STATUS istwiStatus;
    /*Allocate memory for the data to be read/written*/
    U8 arrBlockRd[1];
    U8 arrBlockWr[1];

    /*manipulate the correct ISTWI address pointer register*/
    switch( SensorId )
    {
        case ADT_EXPANDER_DIE_TEMP_SENSOR:
        {
            arrBlockWr[0] =  ADT_TEMP0_READING_REGISTER_OFFSET;
            break;
        }
        case ADT_PERIPHERAL_TEMP_SENSOR:
        {
            arrBlockWr[0] =  ADT_TEMP1_READING_REGISTER_OFFSET;
            break;
        }
        case ADT_AMBIENT_TEMP_SENSOR:
        {
            arrBlockWr[0] = ADT_TEMP2_READING_REGISTER_OFFSET;
            break;
        }
        default:
        {
            return ADT_FAILURE;
        }
    }

    /*read the data of temperature sensor*/
    istwiStatus = haliIstwiWriteReadSequence( Channel,
                                              IstwiAddress,
                                              arrBlockWr,
                                              sizeof(U8),
                                              arrBlockRd,
                                              sizeof(U8),
                                              ADT_TIMEOUT_VALUE,
                                              sAdtIstwiHwTimeout );

    if( istwiStatus != HALI_ISTWI_STATUS_SUCCESS )
    {
        adtStatus = ADT_FAILURE;
    }

    *PtrTemp = (S8)arrBlockRd[0];

    return adtStatus;
}

/**
 * @Name:   adt7476AGetVoltage()
 *
 * @Description: This API reports the voltage sensed by the sensor.
 *
 * @param Channel - The ISTWI channel on which the ADT7476A is based.
 * @param IstwiAddress - The ISTWI address of the ADT7476A peripheral.
 * @param SensorId - The sensor whose voltage is to be sensed.
 * @param PtrVoltage - Pointer to U32 variable in which current
 *         voltage sensed by sensor is returned.
 *
 * @retval #ADT_FAILURE - Voltage acquisition failed.
 * @retval #ADT_SUCCESS - Voltage acquisition successful.
 *
 *****************************************************************************/
ADT_STATUS adt7476AGetVoltage( HALI_ISTWI_CHANNEL Channel,
                                   HALI_ISTWI_ADDRESS IstwiAddress,
                                   ADT_VOLTAGE_SENSOR_ID SensorId,
                                   PU32 PtrVoltage )
{
    ADT_STATUS adtStatus = ADT_SUCCESS;
    HALI_ISTWI_STATUS istwiStatus;
    U8 i2cReadByte;
    U8 i2cWriteByte;
    U32 result = 0;

    /*manipulate the correct ISTWI address pointer register*/
    switch( SensorId )
    {
        case ADT_12V_SENSOR:
        {
            i2cWriteByte =  ADT_12V_READING_REGISTER_OFFSET;
            break;
        }
        case ADT_2POINT5V_SENSOR:
        {
            i2cWriteByte =  ADT_2POINT5V_READING_REGISTER_OFFSET;
            break;
        }
        case ADT_VCCP_SENSOR:
        {
            i2cWriteByte = ADT_VCCP_READING_REGISTER_OFFSET;
            break;
        }
        case ADT_VCC_SENSOR:
        {
            i2cWriteByte = ADT_VCC_READING_REGISTER_OFFSET;
            break;
        }
        case ADT_5V_SENSOR:
        {
            i2cWriteByte = ADT_5V_READING_REGISTER_OFFSET;
            break;
        }

        default:
        {
            return ADT_INVALID_SENSOR;
        }
    }

    /*read the data of voltage sensor*/
    istwiStatus = haliIstwiWriteReadSequence( Channel,
                                              IstwiAddress,
                                              &i2cWriteByte,
                                              sizeof(U8),
                                              &i2cReadByte,
                                              sizeof(U8),
                                              ADT_TIMEOUT_VALUE,
                                              sAdtIstwiHwTimeout );

    if( istwiStatus != HALI_ISTWI_STATUS_SUCCESS )
    {
        adtStatus = ADT_FAILURE;
    }
    else
    {
        /*
         * ADT7476 has 10 bit resolution. The result register has upper 8 bits
         * Converting the result into 10 bit value.
         */
        result = (U32)(i2cReadByte << ADT_TEN_BIT_CONVERSION);
        switch( SensorId )
        {
            /*
             * The multiplication factor is retrieved from ADT7476 datasheet.
             * The actual multiplication factors contain floating point values.
             * As this ARM processor does not support floating point arithmetic,
             * we are multiplying the result with a constant so that a most
             * accurate result is obtained. This result should be converted into
             * appropriate units in upper layer.
             */
            case ADT_12V_SENSOR:
            {
                result *= ADT_12V_CALIBRATION_FACTOR;
                break;
            }
            case ADT_2POINT5V_SENSOR:
            {
                result *= ADT_2POINT5V_CALIBRATION_FACTOR;
                break;
            }
            case ADT_VCCP_SENSOR:
            {
                result *= ADT_VCCP_CALIBRATION_FACTOR;
                break;
            }
            case ADT_VCC_SENSOR:
            {
                result *= ADT_VCC_CALIBRATION_FACTOR;
                break;
            }
            case ADT_5V_SENSOR:
            {
                result *= ADT_5V_CALIBRATION_FACTOR;
                break;
            }

            default:
            {
                result = 0;
                adtStatus = ADT_INVALID_SENSOR;
                break;
            }
        }
        *PtrVoltage = result;
    }
    return adtStatus;
}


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
 * @retval #ADT_SUCCESS - RPM speed acquisition successful.
 * @note:
 *     only Tach1 and Tach3 are used in expander evaluation platform.
 *     The following formula is used to calculate the speed in RPM.
 *     speedRpm = (FAN_FREQ * 60) / SpeedValue;
 *
 *****************************************************************************/
ADT_STATUS adt7476AGetFanSpeedRpm ( HALI_ISTWI_CHANNEL Channel,
                                    HALI_ISTWI_ADDRESS IstwiAddress,
                                    ADT_FAN_CONTROLLER_ID FanId,
                                    U32 *PtrSpeedRpm )
{

    U16 speedValue;     /*FanSpeed - 16 bit raw value*/
    ADT_STATUS adtStatus = ADT_SUCCESS;

    /*Allocate memory for the data to be read/written*/
    U8 arrBlockRd[2] = {0,0};
    U8 arrBlockWr[2];
    HALI_ISTWI_STATUS istwiStatus;

    /*manipulate the correct ISTWI address pointer register*/
    switch(FanId)
    {
        case ADT_FAN_0:
        {
            arrBlockWr[0]  = ADT_FAN0_TACH_LOW_REGISTER_OFFSET;
            arrBlockWr[1]  = ADT_FAN0_TACH_HIGH_REGISTER_OFFSET;
            break;
        }
        case ADT_FAN_1:
        {
            arrBlockWr[0]  = ADT_FAN1_TACH_LOW_REGISTER_OFFSET;
            arrBlockWr[1]  = ADT_FAN1_TACH_HIGH_REGISTER_OFFSET;
            break;
        }
        case ADT_FAN_2n3:
        {
            arrBlockWr[0]  = ADT_FAN2_TACH_LOW_REGISTER_OFFSET;
            arrBlockWr[1]  = ADT_FAN2_TACH_HIGH_REGISTER_OFFSET;
            break;
        }
        default:
        {
            return ADT_FAILURE;
        }

    }

    /*read the tach measurements*/
    istwiStatus = haliIstwiWriteReadSequence( Channel,
                                              IstwiAddress,
                                              arrBlockWr,
                                              sizeof(U8),
                                              arrBlockRd,
                                              sizeof(U8),
                                              ADT_TIMEOUT_VALUE,
                                              sAdtIstwiHwTimeout );

    if( istwiStatus != HALI_ISTWI_STATUS_SUCCESS )
    {
        adtStatus = ADT_FAILURE;
    }
    istwiStatus = haliIstwiWriteReadSequence( Channel,
                                              IstwiAddress,
                                              arrBlockWr+1,
                                              sizeof(U8),
                                              arrBlockRd+1,
                                              sizeof(U8),
                                              ADT_TIMEOUT_VALUE,
                                              sAdtIstwiHwTimeout );

    if( istwiStatus != HALI_ISTWI_STATUS_SUCCESS )
    {
        adtStatus = ADT_FAILURE;
    }

    /*Concatenate the FanSpeed high n Low bytes and Convert to U32*/
    speedValue = (((0x0000) | (arrBlockRd[1] << 8)) | ((0x0000) | (arrBlockRd[0])));

    /* Convert the Fanspeed (speedValue) to RPM*/
    if(speedValue == 0xFFFF)
    {
        /*Handle case where HW registers returns all F's to indicate stalled
         fan*/
        *PtrSpeedRpm = 0;
    }
    else
    {
        if(speedValue != 0)
        {
            *PtrSpeedRpm = (U32) (ADT_FAN_FREQ * 60) / speedValue;
        }
        else
        {
            /*Handle Zero case*/
            *PtrSpeedRpm = 0;
        }
    }

    return adtStatus;
}

/**
 * @Name:   adt7476AGetFanSpeed()
 *
 * @Description: This API is used to get the speed level of the fan.
 *
 * @param Channel - The ISTWI channel on which the ADT7476A is based.
 * @param IstwiAddress - The ISTWI address of the ADT7476A peripheral.
 * @param FanId - The fan whose speed level to get.
 * @return ::ADT_FAN_SPEED_LEVEL - Fan Speed in terms of Levels.
 * @note:
 *    This function uses the function adt7476AGetFanSpeedRpm
 *    defined above.
 *
 *    FAN_SPEED_ZERO            - 0 or
 *                              - not able to communicate with ADT peripheral
 *    ADT_FAN_SPEED_LOWEST          - 0 to 100
 *    ADT_FAN_SPEED_SECOND_LOWEST   - 100 to 1000
 *    ADT_FAN_SPEED_THIRD_LOWEST    - 1000 to 4500
 *    ADT_FAN_SPEED_INTERIM         - 4500 to 5500
 *    ADT_FAN_SPEED_THIRD_HIGHEST   - 5500 to 7500
 *    ADT_FAN_SPEED_SECOND_HIGHEST  - 7500 to 9500
 *    ADT_FAN_SPEED_HIGHEST          - > 9500
 *****************************************************************************/
 ADT_FAN_SPEED_LEVEL adt7476AGetFanSpeed ( HALI_ISTWI_CHANNEL Channel,
                                       HALI_ISTWI_ADDRESS IstwiAddress,
                                       ADT_FAN_CONTROLLER_ID FanId )
{
    /*FanSpeed in RPM*/
    U32 speedRpm;
    /*Fan speed level*/
    ADT_FAN_SPEED_LEVEL speedLevel;

    ADT_STATUS adtStatus;

    /*Get fan speed in RPM*/
    adtStatus = adt7476AGetFanSpeedRpm(Channel, IstwiAddress, FanId,&speedRpm);

    /*Convert the speedRpm into levels*/
    if(speedRpm == FAN_SPEED_ZERO_HI || adtStatus != ADT_SUCCESS)
    {
        speedLevel = ADT_FAN_SPEED_ZERO;
    }
    else
    if((speedRpm > FAN_SPEED_ZERO_HI ) && (speedRpm <= FAN_SPEED_LOWEST_HI))
    {
        speedLevel = ADT_FAN_SPEED_LOWEST;
    }
    else
    if((speedRpm > FAN_SPEED_LOWEST_HI) && (speedRpm <= FAN_SPEED_SECOND_LOWEST_HI))
    {
        speedLevel = ADT_FAN_SPEED_SECOND_LOWEST;
    }
    else
    if((speedRpm > FAN_SPEED_SECOND_LOWEST_HI) && (speedRpm <= FAN_SPEED_THIRD_LOWEST_HI))
    {
        speedLevel = ADT_FAN_SPEED_THIRD_LOWEST;
    }
    else
    if((speedRpm > FAN_SPEED_THIRD_LOWEST_HI) && (speedRpm <= FAN_SPEED_INTERIM_HI))
    {
        speedLevel = ADT_FAN_SPEED_INTERIM;
    }
    else
    if((speedRpm > FAN_SPEED_INTERIM_HI) && (speedRpm <= FAN_SPEED_THIRD_HIGHEST_HI))
    {
        speedLevel = ADT_FAN_SPEED_THIRD_HIGHEST;
    }
    else
    if((speedRpm > FAN_SPEED_THIRD_HIGHEST_HI) && (speedRpm <= FAN_SPEED_SECOND_HIGHEST_HI))
    {
        speedLevel = ADT_FAN_SPEED_SECOND_HIGHEST;
    }
    else
    {
        speedLevel = ADT_FAN_SPEED_HIGHEST;
    }

    return speedLevel;
}

/**
 * @Name:   adt7476ASetFanSpeed()
 *
 * @Description: This API is used to set the speed level of the fan.
 *
 * @param Channel - The ISTWI channel on which the ADT7476A is based.
 * @param IstwiAddress - The ISTWI address of the ADT7476A peripheral.
 * @param FanId - The fan whose speed is to be set.
 * @param Speed - The speed level to be set.
 * @retval #ADT_FAILURE - The setting of speed failed.
 * @retval #ADT_SUCCESS - The setting of speed was successful.
 * @note:
 *       -- FanSpeed is set using PWM1 and PWM3 registers
 *       -- Since, only Tach1 and Tach3 are used
 *       -- Assuming speedRpm (max) = 10000 rpm - set by
 *          ADT7476A.h header file
 *       -- Address: PWM1(0x64), PWM2(0x65), PWM3(0x66)
 *
 *****************************************************************************/
ADT_STATUS adt7476ASetFanSpeed( HALI_ISTWI_CHANNEL Channel,
                                HALI_ISTWI_ADDRESS IstwiAddress,
                                ADT_FAN_CONTROLLER_ID FanId,
                                ADT_FAN_SPEED_LEVEL Speed )
{
    HALI_ISTWI_STATUS istwiStatus = HALI_ISTWI_STATUS_SUCCESS;
    U32 speedRpm;
    U32 pwmDutyCycle;
    U8 arrBlockWr[2];
    ADT_STATUS adtStatus = ADT_FAILURE;

    /*manipulate the correct address pointer register*/
    switch( FanId )
    {
        case ADT_FAN_0:
        {
            arrBlockWr[0] =  ADT_PWM0_CURRENT_DUTY_CYCLE;
            break;
        }
        case ADT_FAN_1:
        {
            arrBlockWr[0] =  ADT_PWM1_CURRENT_DUTY_CYCLE;
            break;
        }
        case ADT_FAN_2n3:
        {
            arrBlockWr[0] =  ADT_PWM2_CURRENT_DUTY_CYCLE;
            break;
        }
        default:
        {
            return adtStatus;
        }
    }

    /**
     *  Convert fan speed level to RPM
     */
    switch( Speed )
    {
        case ADT_FAN_SPEED_ZERO:
        {
            speedRpm = FAN_SPEED_ZERO_HI;

            /** JPS TODO:
             *  If zero speed is requested, lets just disable the PWM
             */
            break;
        }
        case ADT_FAN_SPEED_LOWEST:
        {
            speedRpm = FAN_SPEED_LOWEST_HI;
            break;
        }
        case ADT_FAN_SPEED_SECOND_LOWEST:
        {
            speedRpm = FAN_SPEED_SECOND_LOWEST_HI;
            break;
        }
        case ADT_FAN_SPEED_THIRD_LOWEST:
        {
            speedRpm = FAN_SPEED_THIRD_LOWEST_HI;
            break;
        }
        case ADT_FAN_SPEED_INTERIM:
        {
            speedRpm = FAN_SPEED_INTERIM_HI;
            break;
        }
        case ADT_FAN_SPEED_THIRD_HIGHEST:
        {
            speedRpm = FAN_SPEED_THIRD_HIGHEST_HI;
            break;
        }
        case ADT_FAN_SPEED_SECOND_HIGHEST:
        {
            speedRpm = FAN_SPEED_SECOND_HIGHEST_HI;
            break;
        }
        default:
        {
            speedRpm = FAN_SPEED_HIGHEST;
            break;
        }
    }

    /*Convert speedRpm into correct PWM value */
    pwmDutyCycle = ( speedRpm * 255 ) / ADT_MAX_SPEED;

    /*Assign the PWM Data to the Write register buffer*/
    arrBlockWr[1] = (U8) pwmDutyCycle;

    /*Write the PWM register with the pwmDutyCycle*/
    istwiStatus = haliIstwiWrite( Channel,
                                  IstwiAddress,
                                  arrBlockWr,
                                  sizeof(arrBlockWr),
                                  ADT_TIMEOUT_VALUE,
                                  sAdtIstwiHwTimeout );
    if(istwiStatus == HALI_ISTWI_STATUS_SUCCESS)
    {
        adtStatus = ADT_SUCCESS;
    }

    return adtStatus;
}



