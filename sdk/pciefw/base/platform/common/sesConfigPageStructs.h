/***************************************************************************
 *                                                                         *
 *  (c) 2008-2015 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesConfigPageStructs.h
 *          Title:  SES Config Page structure definitions
 *     Programmer:  Abhijeet Aphale
 *  Creation Date:  Dec 15, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the structure type declarations for SES Config pages.
 *-------------------------------------------------------------------------
 */
#ifndef _SES_CONFIG_PAGE_STRUCTS_H
#define _SES_CONFIG_PAGE_STRUCTS_H

/* Macro definition for led condition's display priority */
#define SES_LED_DISPLAY_PRIORITY_LOWEST 0xFF
#define SES_MAX_DISPLAY_CONDITIONS      0x3
#define SES_BLINK_PATTERN_DONT_CARE     0xFF


/** SES LED blink pattern structure */
typedef __packed union _SES_LED_PATTERN
{
    __packed struct _SES_LED_PATTERN_S
    {
        /** Pattern ID as defined by HALI_LED_EXTERNAL_PHY_PATTERN_IDS */
        U8 Pattern          : 5;

        /** Reserved field */
        U8 Reserved1        : 1;

        /** Invert given pattern.
         *  NOTE: The position of this bit was selected such that it matches the
         *  "invert" bit in Cobra LED registers.
         */
        U8 InvertPattern    : 1;

        /** Reserved field */
        U8 Reserved2        : 1;
    } Bits;

    /** Byte access */
    U8 Byte;

} SES_LED_PATTERN, *PTR_SES_LED_PATTERN;


/** LED blink pattern mapping structure. This structure describes combination of
 *  the  LED blink patterns that have to be displayed on upto 4 LEDs to indicate
 *  certain condition.
 *
 *  Depending  upon the element type, there could be less than 4 LEDs mapped for
 *  a particular element for visual indication of the status of the element.
 *
 *  For SES implementation on LSI eval board platform, the LED0 through LED2 are
 *  defined. LED3 is not defined.
 *
 *  A  LED  Pattern is as defined by HALI_LED_EXTERNAL_PHY_PATTERN_IDS or it can
 *  be  SES_BLINK_PATTERN_DONT_CARE.  SES_BLINK_PATTERN_DONT_CARE  is  a special
 *  value  to be used to indicate that no specific pattern code is specified and
 *  that the LED to which this pattern code is assigned should not be affected.
 *
 */
typedef __packed struct _SES_LED_BLINK_PATTERN_MAPPING
{
    SES_LED_PATTERN LocateLed;
    SES_LED_PATTERN ErrorLed;
    SES_LED_PATTERN ActivityLed;
    SES_LED_PATTERN Reserved;

} SES_LED_BLINK_PATTERN_MAPPING, *PTR_SES_LED_BLINK_PATTERN_MAPPING;


/** Enumeration listing the conditions set for the array device element type.
 *  The enumeration value ARRAY_DEVICE_CONDITION_NO_CONDITION has been added to
 *  allow a platform to define the default state of the LEDs when none of the
 *  special conditions are in effect.
 *
 *  Note that LED blink pattern definition of
 *  ARRAY_DEVICE_CONDITION_NO_CONDITION will be used at the time of SES
 *  initialization.
 */
typedef enum _SES_ARRAY_DEVICE_CONDITION
{
    ARRAY_DEVICE_CONDITION_RQST_OK = 0,
    ARRAY_DEVICE_CONDITION_RQST_RSVD_DEVICE,
    ARRAY_DEVICE_CONDITION_RQST_HOT_SPARE,
    ARRAY_DEVICE_CONDITION_RQST_CONS_CHECK,
    ARRAY_DEVICE_CONDITION_RQST_IN_CRIT_ARRAY,
    ARRAY_DEVICE_CONDITION_RQST_IN_FAILED_ARRAY,
    ARRAY_DEVICE_CONDITION_RQST_REBUILD_REMAP,
    ARRAY_DEVICE_CONDITION_RQST_RR_ABORT,
    ARRAY_DEVICE_CONDITION_RQST_ACTIVE,
    ARRAY_DEVICE_CONDITION_RQST_DO_NOT_REMOVE,
    ARRAY_DEVICE_CONDITION_RQST_MISSING,
    ARRAY_DEVICE_CONDITION_RQST_INSERT,
    ARRAY_DEVICE_CONDITION_RQST_REMOVE,
    ARRAY_DEVICE_CONDITION_RQST_IDENT,
    ARRAY_DEVICE_CONDITION_RQST_FAULT,
    ARRAY_DEVICE_CONDITION_DEVICE_OFF,
    ARRAY_DEVICE_CONDITION_NO_CONDITION,
    ARRAY_DEVICE_CONDITION_PRD_FAIL,
    SES_ARRAY_DEVICE_MAX_CONDITIONS
} SES_ARRAY_DEVICE_CONDITION,
  *PTR_SES_ARRAY_DEVICE_CONDITION;


/** This  structure  describes the structure of Overall Config section of the
 *  Array Device Config page.
 *
 *  In SES implementation for LSI eval board platform, the structure contains
 *  the  mapping of blink patterns for upto 3 LEDs (per phy) to a certain SES
 *  defined status.
 */
typedef struct _SES_OVERALL_ARRAY_DEVICE_INFO
{
    union _BLINK_PATTERNS_U
    {

        /** Blink pattern mapping in Vendor Specific mode of operation */
        SES_LED_BLINK_PATTERN_MAPPING
            BlinkPatternMapping[SES_ARRAY_DEVICE_MAX_CONDITIONS];

        __packed struct _BLINK_PATTERN_BYTES
        {
            U8 Byte[3];
            /** Variable to read priority for the Patterns */
            U8 Priority;
        }Bytes[SES_ARRAY_DEVICE_MAX_CONDITIONS];
    }BlinkPatterns;

} SES_OVERALL_ARRAY_DEVICE_INFO, *PTR_SES_OVERALL_ARRAY_DEVICE_INFO;


/** Enumeration listing the conditions set for the device element type.
 *  The enumeration value DEVICE_CONDITION_NO_CONDITION has been added to
 *  allow a platform to define the default state of the LEDs when none of the
 *  special conditions are in effect.
 *
 *  Note that LED blink pattern definition of
 *  DEVICE_CONDITION_NO_CONDITION will be used at the time of SES
 *  initialization.
 */
typedef enum _SES_DEVICE_CONDITION
{
    DEVICE_CONDITION_RQST_ACTIVE = 0,
    DEVICE_CONDITION_RQST_DO_NOT_REMOVE,
    DEVICE_CONDITION_RQST_MISSING,
    DEVICE_CONDITION_RQST_INSERT,
    DEVICE_CONDITION_RQST_REMOVE,
    DEVICE_CONDITION_RQST_IDENT,
    DEVICE_CONDITION_RQST_FAULT,
    DEVICE_CONDITION_DEVICE_OFF,
    DEVICE_CONDITION_NO_CONDITION,
    DEVICE_CONDITION_PRD_FAIL,
    SES_DEVICE_MAX_CONDITIONS
} SES_DEVICE_CONDITION, *PTR_SES_DEVICE_CONDITION;


/** This structure describes the structure of Overall Config section of the
 *  Device Config page.
 *
 *  In SES implementation for LSI eval board platform, the structure contains
 *  the mapping of blink patterns for upto 3 LEDs (per phy) to a certain SES
 *  defined status.
 */
typedef struct _SES_OVERALL_DEVICE_INFO
{
    union _DEVICE_BLINK_PATTERNS_U
    {

        /** Blink pattern mapping in Vendor Specific mode of operation */
        SES_LED_BLINK_PATTERN_MAPPING
            BlinkPatternMapping[SES_DEVICE_MAX_CONDITIONS];

        struct _DEVICE_BLINK_PATTERN_BYTES
        {
            U8 Byte[3];
            /* Variable to read priority for the Patterns */
            U8 Priority;
        }Bytes[SES_DEVICE_MAX_CONDITIONS];
    }BlinkPatterns;

} SES_OVERALL_DEVICE_INFO, *PTR_SES_OVERALL_DEVICE_INFO;


/** The structure describes the ISTWI protocol specific information for a SES
 *  element. This structure could be used for describing the communication
 *  protocol field of an element descriptor.
 */
typedef struct _SES_COMMUNICATION_PROTOCOL_ISTWI_INFO
{
    HALI_ISTWI_ADDRESS Address;
    HALI_ISTWI_CHANNEL Channel : 8;
    U8                 FunctionId; /**< Sub block in the external HW */
}SES_COMMUNICATION_PROTOCOL_ISTWI_INFO,
*PTR_SES_COMMUNICATION_PROTOCOL_ISTWI_INFO;


/** This structure describes the LED/GPIO block pin number that is allocated
 *  for certain function (LED/Presence detect).
 *
 *  Pin numbers range from 0-107.
 *
 *  Pin numbers 0-35 correspond to Group1 of the LEDs
 *  Pin numbers 36-71 correspond to Group2 of the LEDs
 *  Pin numbers 72-107 correspond to Group3 of the LEDs
 *
 *  If these LED/pins have to use any automatic indications for the LEDs, their
 *  corresponding phy numbers are described as follows.
 *
 *  Pin number 0, 36 and 72 correspond to phy number 0.
 *  Pin number 1, 37 and 73 correspond to phy number 1.
 *  .
 *  .
 *  .
 *  Pin number 35, 71 and 107 correspond to phy number 35.
 */
typedef __packed struct _SES_PIN
{
    U8    PinNo;
}SES_PIN, *PTR_SES_PIN;

/* Control and Monitoring information of enclosure Element.  The fields in the
 * structure are sized to 8 bits each to enforce the assumed size of the enum.
 */

typedef __packed union _SES_ENCLOSURE_LED_INDICATORS
{
  __packed struct _SES_ENCLOSURE_GPIO_LED_INDICATORS
  {
    HALI_GPIO_PIN FailureIndicator  : 8;
    HALI_GPIO_PIN IdentifyIndicator : 8;
    HALI_GPIO_PIN WarningIndicator  : 8;
  }Indicators;
  U8 Resvd[3];

} SES_ENCLOSURE_LED_INDICATORS;

typedef struct _SES_CONTROL_MONITORING_ENCLOSURE
{
   U8 IsLedIndicatorsUsed;
   SES_ENCLOSURE_LED_INDICATORS LedIndicators;

} SES_CONTROL_MONITORING_ENCLOSURE,
  *PTR_SES_CONTROL_MONITORING_ENCLOSURE;


/** Control and monitoring information of the Temperature sensor element type.
 */
typedef struct _SES_CONTROL_MONITORING_TEMP_SENSOR
{
    U8 ControllingElementId1;
    U8 ControllingElementId2;
    U8 ControllingElementId3;
    U8 ControllingElementId4;
} SES_CONTROL_MONITORING_TEMP_SENSOR,
  *PTR_SES_CONTROL_MONITORING_TEMP_SENSOR;

/** Control and monitoring information of the Voltage sensor element type.
 */
typedef struct _SES_CONTROL_MONITORING_VOLTAGE_SENSOR
{
    U8 ControllingElementId1;
    U8 ControllingElementId2;
    U8 ControllingElementId3;
    U8 ControllingElementId4;
} SES_CONTROL_MONITORING_VOLTAGE_SENSOR,
  *PTR_SES_CONTROL_MONITORING_VOLTAGE_SENSOR;

/**  Control and monitoring information of the Cooling element type.
 */
typedef struct _SES_CONTROL_MONITORING_COOLING
{
    SES_PIN FanLed0;
    SES_PIN FanLed2;

    U8 Reserved;
    U8 StopSpeedCode;

    U8 LowSpeedCode1;
    U8 LowSpeedThreshold1;

    U8 LowSpeedCode2;
    U8 LowSpeedThreshold2;

    U8 LowSpeedCode3;
    U8 LowSpeedThreshold3;

    U8 IntermediateSpeedCode1;
    U8 intermediateSpeedThreshold1;

    U8 HighSpeedCode1;
    U8 HighSpeedThreshold1;

    U8 HighSpeedCode2;
    U8 HighSpeedThreshold2;

    U8 HighSpeedCode3;
    U8 HighSpeedThreshold3;

    U8 MonitoringElementId1;
    U8 MonitoringElementId2;
    U8 MonitoringElementId3;
    U8 MonitoringElementId4;
} SES_CONTROL_MONITORING_COOLING,
  *PTR_SES_CONTROL_MONITORING_COOLING;

/**  Control and Monitoring information of the Power Supply type.
 */
typedef __packed struct _SES_CONTROL_MONITORING_POWER_SUPPLY
{
    SES_PIN PsShundownSignal;
    SES_PIN PsPresenceSignal;

    U8 RedundantPsId;

    U8 ControllingElementId1;
    U8 ControllingElementId2;

    U8 MonitoringElementId1;
    U32 ShutdownTimerValue;
} SES_CONTROL_MONITORING_POWER_SUPPLY,
  *PTR_SES_CONTROL_MONITORING_POWER_SUPPLY;

typedef struct _SES_ARRAY_DEVICE_PRIORITY_DISPLAY_INFO
{
    /** Array used to store prioritized condtion index */
    U8 CondPriorityIndex[SES_ARRAY_DEVICE_MAX_CONDITIONS];
    /** Array used to store status of every condtion for a given control request. */
    U8 CondStatus[SES_ARRAY_DEVICE_MAX_CONDITIONS];

} SES_ARRAY_DEVICE_PRIORITY_DISPLAY_INFO,
  *PTR_SES_ARRAY_DEVICE_PRIORITY_DISPLAY_INFO;

/** This structure describes the structure of device priority display information
 *  for Device Config page.
 */
typedef struct _SES_DEVICE_PRIORITY_DISPLAY_INFO
{
    /** Array used to store prioritized condition index */
    U8 CondPriorityIndex[SES_DEVICE_MAX_CONDITIONS];
    /** Array used to store status of every condition for a given control request. */
    U8 CondStatus[SES_DEVICE_MAX_CONDITIONS];

} SES_DEVICE_PRIORITY_DISPLAY_INFO, *PTR_SES_DEVICE_PRIORITY_DISPLAY_INFO;

#endif
