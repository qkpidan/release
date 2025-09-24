/***************************************************************************
 *                                                                         *
 *  (c) 2021-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliVTMON.h
 *          Title:  Voltage and temperature Sensor Monitoring
 *     Programmer:  Long Tian
 *  Creation Date:  May 10, 2021
 *
 *  Version History
 *  ---------------
 *
 *  Date        Who       Description
 *  ----------  -------   ------------------------------------------------------
 *  12/07/22    VP        DCSG01363983: Update VTMON SBUS target address for LLC
 *  09/27/21    KB        DCSG01046738: Update doxygen documentation
 *  06/25/21    ASV       DCSG00976460: Added new API haliIsVtmonInitialized()
 *  05/10/21    LT        Initial version for VTMON support(DCSG00951063)
 *
 *
 * Description
 * ------------
 *  This is API include file for VTMON APIs/enumerations and data structures.
 *
 *------------------------------------------------------------------------------
 */
#ifndef _HALI_VTMON_H
#define _HALI_VTMON_H

/** @addtogroup haliVTMON for Temperature / Voltage Sensor
 *
 * Provides data structures and APIs for VTMON support
 *
 *  @{
 */

/*
 * generic defines
 */

/* Last Sbus receiver address at CCR block */
#define SBUS_LAST_RECEIVER_ADDR     0xB5

/* VTMON target address at CCR block */
#define SBUS_VTMON_TARGET_ADDR      ((haliRegsAccessGetChipDevId() == PCI_DEVICE_ID_PEX89000_LLC) ? 0x2F : 0x4C)

/* APB Action register within VTMON Address map */
#define APB_ACTION_ADDR_REG         11

/* APB Write data register within VTMON Address map */
#define APB_WRITE_DATA_REG          12

/* APB Read data register within VTMON Address map */
#define APB_READ_DATA32_REG         20

/* APB Run Read action set APB action address register */
#define APB_RUN_READ                (0x1 << 16)

/* APB Run Write action set APB action address register */
#define APB_RUN_WRITE               (0x1 << 17)

/* VTMON voltage sensor mask for "IRQ and Alarm Selection Register " */
#define APB_VTMON_VOLTAGE_MASK      0xFF

/* VTMON temperature sensor mask for "IRQ and Alarm Selection Register " */
#define APB_VTMON_TEMP_MASK         0x3FF00

/* VTMON 11 bits trip point mask, it could be applied to VTMON sensor value register */
#define APB_VTMON_TRIP_POINT_MASK   0x7FF

/* VTMON high trip point offset */
#define APB_VTMON_HIGH_TRIP_POINT_OFFSET   11

/* VTMON low trip point offset */
#define APB_VTMON_LOW_TRIP_POINT_OFFSET    0

/* VTMON Spice A Parameter of temperature sensor, multiply it with 100000 to change it to Integer  */
#define VTMON_TEMP_SPICE_A          24540

/* VTMON Spice B Parameter of temperature sensor, multiply it with 100000 to align the result with Spice A parameter */
#define VTMON_TEMP_SPICE_B          36681200

/* VTMON G value for Voltage sensor, multiply it with 1000 to change it to integer */
#define VTMON_VOLTAGE_SENSOR_G      1020


/*
 * Enumerations
 */

/**
 * HALI_VTMON_STATUS enumerates values returned by various VTMON APIs.
 */
typedef enum _HALI_VTMON_STATUS
{
    /** API operation successful. */
    HALI_VTMON_STATUS_SUCCESS = 0x0,

    /** VTMON initialization failed */
    HALI_VTMON_STATUS_INIT_FAILED,

    /** Out of range SBus Receiver Address */
    HALI_VTMON_STATUS_INVALID_SBUS_RECEIVER_ADDR,

    /** Out of range Sensor Address */
    HALI_VTMON_STATUS_INVALID_SENSOR_ADDR,

    /** Out of range Voltage Sensor Address */
    HALI_VTMON_STATUS_INVALID_VOLTAGE_ADDR,

    /** Invalid VTMON register Address */
    HALI_VTMON_STATUS_INVALID_VTMON_REG_ADDR,

    /** Invalid operation to select VTMON IRQ and Alarm */
    HALI_VTMON_STATUS_INVALID_VTMON_IRQ_ALARM_SEL,

    /** Invalid register address to configure IRQ or Alarm */
    HALI_VTMON_STATUS_INVALID_VTMON_IRQ_ALARM_CONFIG_ADDR,

    /** Mutex error */
    HALI_VTMON_STATUS_MUTEX_ERROR

}HALI_VTMON_STATUS, *PTR_HALI_VTMON_STATUS;

/**
 *   APB address enum of VTMON
 */
typedef enum _HALI_VTMON_APB_ADDR
{
    /** VTMON IRQ Configuration Register */
    HALI_VTMON_IRQ_CONFIGURATION_REG = 0x2,

    /** VTMON ALARM Configuration Register */
    HALI_VTMON_ALARM_CONFIGURATION_REG = 0x3,

    /** VTMON IRQ/ALARM Selection Register */
    HALI_VTMON_IRQ_ALARM_SEL_REG = 0x4,

    /** VTMON IRQ Status Register */
    HALI_VTMON_IRQ_STATUS_REG = 0x5,

    /** VTMON ALARM Status Register */
    HALI_VTMON_ALARM_STATUS_REG = 0x6,

    /** VTMON main temperature sensor */
    HALI_VTMON_MAIN_TEMP_SENSOR = 0x7,

    /** VTMON Local Diode sensor */
    HALI_VTMON_LOCAL_DIODE_SENSOR = 0x8,

    /** VTMON remote temperature sensor 0 */
    HALI_VTMON_REMOTE_TEMP_SENSOR_0 = 0x9,

    /** VTMON remote temperature sensor 1 */
    HALI_VTMON_REMOTE_TEMP_SENSOR_1 = 0xA,

    /** VTMON remote temperature sensor 2 */
    HALI_VTMON_REMOTE_TEMP_SENSOR_2 = 0xB,

    /** VTMON remote temperature sensor 3 */
    HALI_VTMON_REMOTE_TEMP_SENSOR_3 = 0xC,

    /** VTMON remote temperature sensor 4 */
    HALI_VTMON_REMOTE_TEMP_SENSOR_4 = 0xD,

    /** VTMON remote temperature sensor 5 */
    HALI_VTMON_REMOTE_TEMP_SENSOR_5 = 0xE,

    /** VTMON remote temperature sensor 6 */
    HALI_VTMON_REMOTE_TEMP_SENSOR_6 = 0xF,

    /** VTMON remote temperature sensor 7 */
    HALI_VTMON_REMOTE_TEMP_SENSOR_7 = 0x10,

    /** VTMON voltage 1v sensor 0 */
    HALI_VTMON_VOLTAGE_1V_SENSOR_0 = 0x11,

    /** VTMON voltage 1v sensor 1 */
    HALI_VTMON_VOLTAGE_1V_SENSOR_1 = 0x12,

    /** VTMON voltage 1v sensor 2 */
    HALI_VTMON_VOLTAGE_1V_SENSOR_2 = 0x13,

    /** VTMON voltage 1v sensor 3 */
    HALI_VTMON_VOLTAGE_1V_SENSOR_3 = 0x14,

    /** VTMON voltage 1v sensor 4 */
    HALI_VTMON_VOLTAGE_1V_SENSOR_4 = 0x15,

    /** VTMON voltage 1v sensor 5 */
    HALI_VTMON_VOLTAGE_1V_SENSOR_5 = 0x16,

    /** VTMON voltage 1.8v sensor */
    HALI_VTMON_VOLTAGE_1P8V_SENSOR = 0x17,

    /** VTMON voltage 3.3v sensor */
    HALI_VTMON_VOLTAGE_3P3V_SENSOR = 0x18
}HALI_VTMON_APB_ADDR;


/**
 *  Type of IRQ/ALARM trip point
 */
typedef enum _HALI_VTMON_TRIP_POINT_TYPE
{
    /** High trip point */
    HALI_VTMON_HIGH_TRIP = 0x0,
    /** Low trip point */
    HALI_VTMON_LOW_TRIP
} HALI_VTMON_TRIP_POINT_TYPE;



/*
 * APIs
 */

/**
 *
 * @Name:   haliVtmonInit()
 *
 * @Description: VTMON initialization API.
 *               Creates VTMON event flag and VTMON mutex.
 *               Registers VTMON IRQ/ALARM interrupt
 *
 *
 * @retval #HALI_VTMON_STATUS_SUCCESS       VTMON module initialized successfully
 * @retval #HALI_VTMON_STATUS_INIT_FAILED   VTMON module initialization failed
 *
 *****************************************************************************/
HALI_VTMON_STATUS haliVtmonInit(void);


/**
 *
 * @Name:   haliIsVtmonInitialized()
 *
 * @Description: API to check whether VTMON is initialized or not.
 *               Returns VTMON is initialized or not.
 * @retval #TRUE       VTMON module has been initialized.
 * @retval #FALSE      VTMON module hasn't been initialized.
 *
 *****************************************************************************/
BOOL haliIsVtmonInitialized(void);

/**
 *
 * @Name:                haliVtmonLock()
 *
 * @Description:         This API locks VTMON access for a thread till it
 *                       calls haliVtmonUnlock(). This API is used to provide
 *                       protection from concurrent access to the VTMON module.
 *
 *                       All other threads waiting for VTMON access will wait till
 *                       the thread owning the lock calls haliVtmonUnlock() API
 *
 *
 * @retval #HALI_VTMON_STATUS_SUCCESS       Lock VTMON mutex successfully
 * @retval #HALI_VTMON_STATUS_INIT_FAILED   VTMON hasn't been initialized
 * @retval #HALI_VTMON_STATUS_MUTEX_ERROR   Hit mutex error when acquiring MUTEX
 *
 *
 * @note If a thread has locked the VTMON, then only that thread can unlock it.
 *        Internally VTMON lock is implemented using a Mutex. The API waits on Mutex
 *        with 'wait forever' option. VTMON Mutex could only protect concurrent VTMON
 *        API access from different thread, but it cannot protect SBUS concurrent access
 *        from different thread, ideally the protecting grandularity should be at SBUS
 *        level to make sure when all the processes try to send command to SBUS target,
 *        it should acquire Mutex first. Meanwhile since Mutex cannot be used at
 *        interrupt context, so ideally FW should disable global interrupt to enter into
 *        critical section before sending command and receiving data from SBUS.
 *
 * @note This API cannot be called from interrupt context
 *
 *****************************************************************************/
HALI_VTMON_STATUS haliVtmonLock(void);



/**
 *
 * @Name:                haliVtmonUnlock()
 *
 * @Description:         This API unlocks VTMON access for a thread.
 *
 *
 * @retval #HALI_VTMON_STATUS_SUCCESS       Unlock VTMON mutex successfully
 * @retval #HALI_VTMON_STATUS_INIT_FAILED   VTMON hasn't been initialized
 * @retval #HALI_VTMON_STATUS_MUTEX_ERROR   Hit mutex error when releasing MUTEX
 *
 * @note  If a thread has locked the VTMON, then only that thread can unlock it.
 *        Internally VTMON lock is maintained as a Mutex
 *
 * @note  This API cannot be called from interrupt context
 *
 *****************************************************************************/
HALI_VTMON_STATUS haliVtmonUnlock(void);


/**
 *
 * @Name:                haliVtmonConvertToVoltage()
 *
 * @Description:         This API converts 11-bit reading from VTMON tempeature sensor to its
 *                       corresponding voltage value
 *
 * @param Reading        Value to be converted to voltage.
 * @param EleNum         Voltage sensor index
 * @param PtrVoltage     Voltage Sensor data pointer, output voltage will be in millivolts.
 *
 * @retval #HALI_VTMON_STATUS_SUCCESS                Converting to Voltage successfully
 * @retval #HALI_VTMON_STATUS_INVALID_VOLTAGE_ADDR   Invalid voltage sensor address
 *
 *
 *****************************************************************************/
HALI_VTMON_STATUS  haliVtmonConvertToVoltage( U16 Reading, HALI_VTMON_APB_ADDR EleNum, U32 *PtrVoltage);


/**
 *
 * @Name:                haliVtmonConvertToTemperature()
 *
 * @Description:         This API converts 11-bit reading from VTMON temperature Sensor to its
 *                       corresponding temperature value
 *
 * @param Reading        Value to be converted to temperature.
 *
 * @return Temperature   Converted temperature reading will be
 *                       returned. The value will be multiplied by decimal 10.
 *                       For example, if temperature is 13.4*C then value returned
 *                       will be 134 decimal.
 *
 *****************************************************************************/
S32 haliVtmonConvertToTemperature( U16 Reading);



/**
 *
 * @Name:                           haliVtmonRead()
 *
 * @Description:                    Read the APB register value of VTMON
 *
 * @param ApbAddr                   APB address of VTMON
 * @param PtrReading                Register data pointer
 *
 * @retval #HALI_VTMON_STATUS_SUCCESS                Reading VTMON sensor successfully
 * @retval #HALI_VTMON_STATUS_INVALID_SENSOR_ADDR    Invalid VTMON APB address
 * @retval #HALI_VTMON_STATUS_INIT_FAILED            VTMON hasn't been initialized
 *
 *
 *****************************************************************************/
HALI_VTMON_STATUS  haliVtmonRead(HALI_VTMON_APB_ADDR ApbAddr, U32 * PtrReading);


/**
 *
 * @Name:                           haliVtmonGetIrqAlarmStatus()
 *
 * @Description:                    Read the IRQ or ALARM status from the VTMON
 *
 * @param ApbAddr                   APB address of VTMON
 * @param PtrReading                IRQ or ALARM status value
 *
 * @retval #HALI_VTMON_STATUS_SUCCESS                   Get IRQ/ALARM status successfully
 * @retval #HALI_VTMON_STATUS_INVALID_VTMON_REG_ADDR    Invalid VTMON APB address
 * @retval #HALI_VTMON_STATUS_INIT_FAILED               VTMON hasn't been initialized
 *
 *****************************************************************************/
HALI_VTMON_STATUS  haliVtmonGetIrqAlarmStatus(HALI_VTMON_APB_ADDR ApbAddr, U32 * PtrReading);


/**
 *
 * @Name:                           haliVtmonIrqAlarmSel()
 *
 * @Description:                    Select the proper Sensor for ALARM and IRQ monitoring
 *
 * @param val                       Selected sensor
 *
 * @retval #HALI_VTMON_STATUS_SUCCESS                        Select IRQ/ALARM sensor successfully
 * @retval #HALI_VTMON_STATUS_INVALID_VTMON_IRQ_ALARM_SEL    Invalid sensor combination to select VTMON and IRQ
 * @retval #HALI_VTMON_STATUS_INIT_FAILED                    VTMON hasn't been initialized
 *
 *****************************************************************************/
HALI_VTMON_STATUS  haliVtmonIrqAlarmSel(U32 val);

/**
 *
 * @Name:                           haliVtmonIrqAlarmConfig()
 *
 * @Description:                    Set the low/high trip point for the IRQ/ALARM sensor
 *
 * @param ApbAddr                    APB register address of VTMON
 * @param TripType                  The type of trip point for IRQ/ALARM configuration
 * @param TripPoint                 11 bits Trip point value to be put into VTMON register
 *
 * @retval #HALI_VTMON_STATUS_SUCCESS                                Configure IRQ/ALARM threshold value successfully
 * @retval #HALI_VTMON_STATUS_INVALID_VTMON_IRQ_ALARM_CONFIG_ADDR    Invalid VTMON address to configure IRQ/ALARM
 * @retval #HALI_VTMON_STATUS_INIT_FAILED                            VTMON hasn't been initialized
 *
 *
 *****************************************************************************/
HALI_VTMON_STATUS  haliVtmonIrqAlarmConfig(HALI_VTMON_APB_ADDR ApbAddr, HALI_VTMON_TRIP_POINT_TYPE TripType, U16 TripPoint);


/** @} */

#endif
