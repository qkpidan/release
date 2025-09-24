/***************************************************************************
 *                                                                         *
 *  (c) 2008-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliSgpio.h
 *          Title:  SGPIO Structure Definitions and Routines
 *     Programmer:  Jeff Mattson
 *  Creation Date:  August 17, 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/29/19  VP    PEXSW-1204: Add Doxygen module description
 *  02/06/18  BP    SCGCQ00997156: Updated SGPIO max register definition.
 *  03/31/17  JM    SCGCQ01204599: Support change in SGPIO config page for
 *                  only requiring specification of BitOrderSelect elements
 *                  that are actually used. Also SGPIO updates for Atlas.
 *  08/29/16  BP    SCGCQ01170352: Updated Doxygen for Atlas.
 *  03/28/16  JM    SCGCQ01040107: Modify SGPIO config page to contain an
 *                  SGPIO block number and utilize single config page ID.
 *  08/17/15  JM    SCG903035: Add support for 4 SGPIO masters
 *  08/17/15  JM    Initial version for Dragon.
 *
 *
 * Description
 * ------------
 *  This file contains data structures for the SGPIO.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_SGPIO_H
#define _HALI_SGPIO_H


/** @addtogroup haliSgpio SGPIO Structure Definitions and Routines
 *
 * Contains the data structure definitions and function prototypes
 * necessary to interface with SGPIO master
 *
 *  @{ */

/** SGPIO initiator number */
typedef enum _HALI_SGPIO_INITIATOR_NUM
{
    HALI_SGPIO_INITIATOR_NUM_0 = 0,  /**< Initiator 0. */
    HALI_SGPIO_INITIATOR_NUM_1,      /**< Initiator 1. */
    HALI_SGPIO_INITIATOR_NUM_2,      /**< Initiator 2  */
    HALI_SGPIO_INITIATOR_NUM_3,      /**< Initiator 3  */
    HALI_SGPIO_INITIATOR_NUM_MAX,    /**< Max Initiators */
    HALI_SGPIO_INITIATOR_NUM_INVALID = 0xFF /**< Initiator not configured */
} HALI_SGPIO_INITIATOR_NUM;

/** SGPIO Instance Header */
typedef struct _HALI_SGPIO_INST_HDR
{
    /** SGPIO Initiator Number */
    U32      SgpioInitiatorNum:8;
    U32      SgpioSignature:24;
} HALI_SGPIO_INST_HDR, *PTR_HALI_SGPIO_INST_HDR;

/*
 * hali SGPIO Data Structures and Definitions
 */


/**
 * Sgpio Status
 */
typedef enum _HALI_SGPIO_STATUS
{
    HALI_SGPIO_SUCCESS                 = 0, /**< SGPIO operation succeeded. */
    HALI_SGPIO_ERROR_INVALID_PARAMETER = 1  /**< Invalid parameter passed. */

} HALI_SGPIO_STATUS;


/**
 * The SGPIO register group to read or write to.
 */
typedef enum _HALI_SGPIO_SELECT
{
    HALI_SGPIO_SELECT_CONFIG_SGPIO     = 0, /**< config register group.*/
    HALI_SGPIO_SELECT_RECEIVE          = 1, /**< receive register group.*/
    HALI_SGPIO_SELECT_GP_RECEIVE       = 2, /**< general purpose receive register group.*/
    HALI_SGPIO_SELECT_TRANSMIT         = 3, /**< transmit register group.*/
    HALI_SGPIO_SELECT_GP_TRANSMIT      = 4  /**< general purpose transmit register group.*/

} HALI_SGPIO_SELECT;


/** SGPIO Config enable values */
typedef enum _HALI_SGPIO_CONFIG_ENABLE
{
    HALI_SGPIO_DISABLE   = 0,   /**< disable SGPIO config.*/
    HALI_SGPIO_ENABLE    = 1    /**< enable SGPIO config.*/

} HALI_SGPIO_CONFIG_ENABLE;


/**
 *  SGPIO Config 0
 */
typedef union _HALI_SGPIO_CONFIG_0
{
    /** Struct for SGPIO config 0. */
    struct _HALI_SGPIO_CONFIG_0_BITS
    {
        U32     DriveCount  : 8;    /**< Drive count. */
        U32     GPRegCount  : 5;    /**< general purpose register count. */
        U32     CfgRegCount : 3;    /**< Config register count. */
        U32     Enable      : 1;    /**< Enable. */
        U32     Version     : 4;    /**< Version. */
        U32     Reserved20  : 11;   /**< Reserved. */
    } Bits;

    /** Reserved. */
    U32     Dword;

} HALI_SGPIO_CONFIG_0, *PTR_HALI_SGPIO_CONFIG_0;

/**
 *  SGPIO Vendor Specific 0
 */
typedef union _HALI_SGPIO_VENDOR_SPECIFIC_0
{
    /** Struct for SGPIO Vendor Specific 0. */
    struct _HALI_SGPIO_VENDOR_SPECIFIC_0_BITS
    {
        U32 FirstSio          :  1;    /**< First Originator. */
        U32 SioMode           :  1;    /**< SGPIO mode. */
        U32 Reserved1         :  1;    /**< Reserved. */
        U32 ClkEnable         :  1;    /**< Direction of SioClk. */
        U32 SioCtrlDoutOdEn   :  1;    /**< SioDout state. */
        U32 SioClkFilterEn    :  1;    /**< Clock filter enable. */
        U32 SioCtrlOdEn       :  1;    /**< SioClk and SioLoadOut state. */
        U32 ClkDivide         : 20;    /**< Clock Divide. */
        U32 Reserved0         :  3;    /**< Reserved. */
        U32 StatusSioClkOutOn :  1;    /**< SioClkOut clock ON/OFF status. */
        U32 ResetSm           :  1;    /**< Reset State Machine. */
    } Bits;

    U32 Dword;
} HALI_SGPIO_VENDOR_SPECIFIC_0, *PTR_HALI_SGPIO_VENDOR_SPECIFIC_0;


/**
 *  SGPIO Vendor Specific 1
 */
typedef union _HALI_SGPIO_VENDOR_SPECIFIC_1
{
    /** Struct for SGPIO Vendor Specific 1. */
    struct _HALI_SGPIO_VENDOR_SPECIFIC_1_BITS
    {
        U32 DeviceCount  :  8;    /**< SGPIO Device Count. */
        U32 Reserved1    :  1;    /**< Reserved. */
        U32 SloadMode    :  1;    /**< SLoad Mode Control Select. */
        U32 GpModeCtrl   :  1;    /**< General Purpose Mode Control Select. */
        U32 DinLatchMode :  1;    /**< DataIn Latch Mode Control Select. */
        U32 Reserved0    : 20;    /**< Reserved. */
    } Bits;
    U32 Dword;
} HALI_SGPIO_VENDOR_SPECIFIC_1, *PTR_HALI_SGPIO_VENDOR_SPECIFIC_1;

#define HALI_SGPIO_HW_DRIVE_COUNT_SHIFT                      ( 0x00 )
#define HALI_SGPIO_HW_GENERAL_PURPOSE_DATA_REG_COUNT_SHIFT   ( 0x08 )
#define HALI_SGPIO_HW_CONFIGURATION_REG_COUNT_SHIFT          ( 0x0D )
#define HALI_SGPIO_HW_VERSION_SHIFT                          ( 0x10 )

#define HALI_SGPIO_HW_DRIVE_COUNT_MASK                       ( 0xFF )
#define HALI_SGPIO_HW_GENERAL_PURPOSE_DATA_REG_COUNT_MASK    ( 0x1F )
#define HALI_SGPIO_HW_CONFIGURATION_REG_COUNT_MASK           ( 0x07 )
#define HALI_SGPIO_HW_VERSION_MASK                           ( 0x0F )


/**
 *  SGPIO Config 1 Stretch On - Specifies the minimum amount of time
 *  the SGPIO initiator shall assert its activity indicator.
 */
typedef enum _HALI_SGPIO_CONFIG_1_STRETCH_ON
{
    STRETCH_ON_01_64THS_S = ( 0x0 ),    /**< 0h = 1/64 sec (default) */
    STRETCH_ON_02_64THS_S = ( 0x1 ),    /**< 1h = 2/64 sec */
    STRETCH_ON_03_64THS_S = ( 0x2 ),    /**< 2h = 3/64 sec */
    STRETCH_ON_04_64THS_S = ( 0x3 ),    /**< 3h = 4/64 sec */
    STRETCH_ON_05_64THS_S = ( 0x4 ),    /**< 4h = 5/64 sec */
    STRETCH_ON_06_64THS_S = ( 0x5 ),    /**< 5h = 6/64 sec */
    STRETCH_ON_07_64THS_S = ( 0x6 ),    /**< 6h = 7/64 sec */
    STRETCH_ON_08_64THS_S = ( 0x7 ),    /**< 7h = 8/64 sec */
    STRETCH_ON_09_64THS_S = ( 0x8 ),    /**< 8h = 9/64 sec */
    STRETCH_ON_10_64THS_S = ( 0x9 ),    /**< 9h = 10/64 sec */
    STRETCH_ON_11_64THS_S = ( 0xA ),    /**< Ah = 11/64 sec */
    STRETCH_ON_12_64THS_S = ( 0xB ),    /**< Bh = 12/64 sec */
    STRETCH_ON_13_64THS_S = ( 0xC ),    /**< Ch = 13/64 sec */
    STRETCH_ON_14_64THS_S = ( 0xD ),    /**< Dh = 14/64 sec */
    STRETCH_ON_15_64THS_S = ( 0xE ),    /**< Eh = 15/64 sec */
    STRETCH_ON_16_64THS_S = ( 0xF )     /**< Fh = 16/64 sec */

} HALI_SGPIO_CONFIG_1_STRETCH_ON;


/**
 *  SGPIO Config 1 Stretch Off - Specifies the minimum amount of time
 *  the SGPIO initiator shall deassert its activity indicator.
 */
typedef enum _HALI_SGPIO_CONFIG_1_STRETCH_OFF
{
    STRETCH_OFF_00_64THS_S = ( 0x0 ),    /**< 0h = 0/64 sec (default) */
    STRETCH_OFF_01_64THS_S = ( 0x1 ),    /**< 1h = 1/64 sec */
    STRETCH_OFF_02_64THS_S = ( 0x2 ),    /**< 2h = 2/64 sec */
    STRETCH_OFF_03_64THS_S = ( 0x3 ),    /**< 3h = 3/64 sec */
    STRETCH_OFF_04_64THS_S = ( 0x4 ),    /**< 4h = 4/64 sec */
    STRETCH_OFF_05_64THS_S = ( 0x5 ),    /**< 5h = 5/64 sec */
    STRETCH_OFF_06_64THS_S = ( 0x6 ),    /**< 6h = 6/64 sec */
    STRETCH_OFF_07_64THS_S = ( 0x7 ),    /**< 7h = 7/64 sec */
    STRETCH_OFF_08_64THS_S = ( 0x8 ),    /**< 8h = 8/64 sec */
    STRETCH_OFF_09_64THS_S = ( 0x9 ),    /**< 9h = 9/64 sec */
    STRETCH_OFF_10_64THS_S = ( 0xA ),    /**< Ah = 10/64 sec */
    STRETCH_OFF_11_64THS_S = ( 0xB ),    /**< Bh = 11/64 sec */
    STRETCH_OFF_12_64THS_S = ( 0xC ),    /**< Ch = 12/64 sec */
    STRETCH_OFF_13_64THS_S = ( 0xD ),    /**< Dh = 13/64 sec */
    STRETCH_OFF_14_64THS_S = ( 0xE ),    /**< Eh = 14/64 sec */
    STRETCH_OFF_15_64THS_S = ( 0xF )     /**< Fh = 15/64 sec */

} HALI_SGPIO_CONFIG_1_STRETCH_OFF;


/**
 *  SGPIO Config 1 Maximum Activity On - Specifies the maximum amount of time
 *  the SGPIO initiator is allowed to assert the activity indicator. A value
 *  of 0h specifies there is no maximum.
 */
typedef enum _HALI_SGPIO_CONFIG_1_MAXIMUM_ACTIVITY_ON
{
    MAXIMUM_ACTIVITY_ON_00_4THS_S = ( 0x0 ),    /**< 0h = 0/4 sec */
    MAXIMUM_ACTIVITY_ON_01_4THS_S = ( 0x1 ),    /**< 1h = 1/4 sec */
    MAXIMUM_ACTIVITY_ON_02_4THS_S = ( 0x2 ),    /**< 2h = 2/4 sec (default) */
    MAXIMUM_ACTIVITY_ON_03_4THS_S = ( 0x3 ),    /**< 3h = 3/4 sec */
    MAXIMUM_ACTIVITY_ON_04_4THS_S = ( 0x4 ),    /**< 4h = 4/4 sec */
    MAXIMUM_ACTIVITY_ON_05_4THS_S = ( 0x5 ),    /**< 5h = 5/4 sec */
    MAXIMUM_ACTIVITY_ON_06_4THS_S = ( 0x6 ),    /**< 6h = 6/4 sec */
    MAXIMUM_ACTIVITY_ON_07_4THS_S = ( 0x7 ),    /**< 7h = 7/4 sec */
    MAXIMUM_ACTIVITY_ON_08_4THS_S = ( 0x8 ),    /**< 8h = 8/4 sec */
    MAXIMUM_ACTIVITY_ON_09_4THS_S = ( 0x9 ),    /**< 9h = 9/4 sec */
    MAXIMUM_ACTIVITY_ON_10_4THS_S = ( 0xA ),    /**< Ah = 10/4 sec */
    MAXIMUM_ACTIVITY_ON_11_4THS_S = ( 0xB ),    /**< Bh = 11/4 sec */
    MAXIMUM_ACTIVITY_ON_12_4THS_S = ( 0xC ),    /**< Ch = 12/4 sec */
    MAXIMUM_ACTIVITY_ON_13_4THS_S = ( 0xD ),    /**< Dh = 13/4 sec */
    MAXIMUM_ACTIVITY_ON_14_4THS_S = ( 0xE ),    /**< Eh = 14/4 sec */
    MAXIMUM_ACTIVITY_ON_15_4THS_S = ( 0xF )     /**< Fh = 15/4 sec */

} HALI_SGPIO_CONFIG_1_MAXIMUM_ACTIVITY_ON;


/**
 *  SGPIO Config 1 Force Activity Off - Specifies the minimum amount of time
 *  the SGPIO initiator shall deassert the activity indicator if it has been
 *  continually asserted for the interval specified in the
 *  MAXIMUM ACTIVITY ON field.
 */
typedef enum _HALI_SGPIO_CONFIG_1_FORCE_ACTIVITY_OFF
{
    FORCE_ACTIVITY_OFF_00_8THS_S = ( 0x0 ),    /**< 0h = 0/8 sec */
    FORCE_ACTIVITY_OFF_01_8THS_S = ( 0x1 ),    /**< 1h = 1/8 sec */
    FORCE_ACTIVITY_OFF_02_8THS_S = ( 0x2 ),    /**< 2h = 2/8 sec */
    FORCE_ACTIVITY_OFF_03_8THS_S = ( 0x3 ),    /**< 3h = 3/8 sec */
    FORCE_ACTIVITY_OFF_04_8THS_S = ( 0x4 ),    /**< 4h = 4/8 sec */
    FORCE_ACTIVITY_OFF_05_8THS_S = ( 0x5 ),    /**< 5h = 5/8 sec */
    FORCE_ACTIVITY_OFF_06_8THS_S = ( 0x6 ),    /**< 6h = 6/8 sec */
    FORCE_ACTIVITY_OFF_07_8THS_S = ( 0x7 ),    /**< 7h = 7/8 sec */
    FORCE_ACTIVITY_OFF_08_8THS_S = ( 0x8 ),    /**< 8h = 8/8 sec */
    FORCE_ACTIVITY_OFF_09_8THS_S = ( 0x9 ),    /**< 9h = 9/8 sec */
    FORCE_ACTIVITY_OFF_10_8THS_S = ( 0xA ),    /**< Ah = 10/8 sec */
    FORCE_ACTIVITY_OFF_11_8THS_S = ( 0xB ),    /**< Bh = 11/8 sec */
    FORCE_ACTIVITY_OFF_12_8THS_S = ( 0xC ),    /**< Ch = 12/8 sec */
    FORCE_ACTIVITY_OFF_13_8THS_S = ( 0xD ),    /**< Dh = 13/8 sec */
    FORCE_ACTIVITY_OFF_14_8THS_S = ( 0xE ),    /**< Eh = 14/8 sec */
    FORCE_ACTIVITY_OFF_15_8THS_S = ( 0xF )     /**< Fh = 15/8 sec */

} HALI_SGPIO_CONFIG_1_FORCE_ACTIVITY_OFF;


/**
 *  SGPIO Config 1 Blink Generator Rate - This field specifies the rate for
 *  the blink generator.
 */
typedef enum _HALI_SGPIO_CONFIG_1_BLINK_GENERATOR_RATE
{
    BLINK_GENERATOR_RATE_01_8THS_S = ( 0x0 ),    /**< 0h = 1/8 sec */
    BLINK_GENERATOR_RATE_02_8THS_S = ( 0x1 ),    /**< 1h = 2/8 sec */
    BLINK_GENERATOR_RATE_03_8THS_S = ( 0x2 ),    /**< 2h = 3/8 sec */
    BLINK_GENERATOR_RATE_04_8THS_S = ( 0x3 ),    /**< 3h = 4/8 sec */
    BLINK_GENERATOR_RATE_05_8THS_S = ( 0x4 ),    /**< 4h = 5/8 sec */
    BLINK_GENERATOR_RATE_06_8THS_S = ( 0x5 ),    /**< 5h = 6/8 sec */
    BLINK_GENERATOR_RATE_07_8THS_S = ( 0x6 ),    /**< 6h = 7/8 sec */
    BLINK_GENERATOR_RATE_08_8THS_S = ( 0x7 ),    /**< 7h = 8/8 sec */
    BLINK_GENERATOR_RATE_09_8THS_S = ( 0x8 ),    /**< 8h = 9/8 sec */
    BLINK_GENERATOR_RATE_10_8THS_S = ( 0x9 ),    /**< 9h = 10/8 sec */
    BLINK_GENERATOR_RATE_11_8THS_S = ( 0xA ),    /**< Ah = 11/8 sec */
    BLINK_GENERATOR_RATE_12_8THS_S = ( 0xB ),    /**< Bh = 12/8 sec */
    BLINK_GENERATOR_RATE_13_8THS_S = ( 0xC ),    /**< Ch = 13/8 sec */
    BLINK_GENERATOR_RATE_14_8THS_S = ( 0xD ),    /**< Dh = 14/8 sec */
    BLINK_GENERATOR_RATE_15_8THS_S = ( 0xE ),    /**< Eh = 15/8 sec */
    BLINK_GENERATOR_RATE_16_8THS_S = ( 0xF )     /**< Fh = 16/8 sec */

} HALI_SGPIO_CONFIG_1_BLINK_GENERATOR_RATE;


/**
 *  SFF8485 SGPIO Config 1
 */
typedef union _HALI_SGPIO_CONFIG_1
{
    /** Bitwise access to SGPIO configuration register 1. */
    struct _HALI_SGPIO_CONFIG_1_BITS
    {
        /** Specifies the minimum amount of time the SGPIO initiator shall
         *  assert its activity indicator.
         */
        HALI_SGPIO_CONFIG_1_STRETCH_ON StretchOn        : 4;
        /** Specifies the minimum amount of time the SGPIO initiator shall
         *  deassert its activity indicator.
         */
        HALI_SGPIO_CONFIG_1_STRETCH_OFF StretchOff      : 4;
        /** Specifies the maximum amount of time the SGPIO initiator is allowed
         *  to assert the activity indicator. A value of 0h specifies there is
         *  no maximum.
         */
        HALI_SGPIO_CONFIG_1_MAXIMUM_ACTIVITY_ON MaxOn   : 4;
        /** Specifies the minimum amount of time the SGPIO initiator shall
         *  deassert the activity indicator if it has been continually asserted
         *  for the interval specified in the MAXIMUM ACTIVITY ON field.
         */
        HALI_SGPIO_CONFIG_1_FORCE_ACTIVITY_OFF ForceOff : 4;
        /** This field specifies the rate for the first blink generator */
        HALI_SGPIO_CONFIG_1_BLINK_GENERATOR_RATE RateA  : 4;
        /** This field specifies the rate for the second blink generator */
        HALI_SGPIO_CONFIG_1_BLINK_GENERATOR_RATE RateB  : 4;
        U32 Reserved0 : 8;
    } Bits;

    /** Dword access. */
    U32 Dword;

} HALI_SGPIO_CONFIG_1, *PTR_HALI_SGPIO_CONFIG_1;


/*
 *  The SFF8485 defines for SGPIO CONFIG 1 Register
 */
#define HALI_SGPIO_CONFIG_STRETCH_ON_SHIFT  ( 0x00 )
#define HALI_SGPIO_CONFIG_STRETCH_OFF_SHIFT ( 0x04 )
#define HALI_SGPIO_CONFIG_MAX_ON_SHIFT      ( 0x08 )
#define HALI_SGPIO_CONFIG_FORCE_OFF_SHIFT   ( 0x0C )
#define HALI_SGPIO_CONFIG_RATE_A_SHIFT      ( 0x10 )
#define HALI_SGPIO_CONFIG_RATE_B_SHIFT      ( 0x14 )

#define HALI_SGPIO_CONFIG_STRETCH_ON_MASK   ( 0xF )
#define HALI_SGPIO_CONFIG_STRETCH_OFF_MASK  ( 0xF )
#define HALI_SGPIO_CONFIG_MAX_ON_MASK       ( 0xF )
#define HALI_SGPIO_CONFIG_FORCE_OFF_MASK    ( 0xF )
#define HALI_SGPIO_CONFIG_RATE_A_MASK       ( 0xF )
#define HALI_SGPIO_CONFIG_RATE_B_MASK       ( 0xF )


/**
 *  SGPIO Config Number
 */
typedef enum _HALI_SGPIO_CONFIG_NUMBER
{
    HALI_SGPIO_CONFIG_NUMBER_0 = 0, /**< Config 0. */
    HALI_SGPIO_CONFIG_NUMBER_1 = 1  /**< Config 1. */

} HALI_SGPIO_CONFIG_NUMBER;


/**
 *  SGPIO Config Register.
 */
typedef union _HALI_SGPIO_CONFIG_REGISTER
{
    HALI_SGPIO_CONFIG_0 Config_0;    /**< Config 0. */
    HALI_SGPIO_CONFIG_1 Config_1;    /**< Config 1. */
    U32 Dword;                       /**< Dword access to SGPIO config register. */

} HALI_SGPIO_CONFIG_REGISTER;


/**
 *  Drive "N" Receive Control Bits
 */
typedef struct _DRIVE_N_RECEIVE_CONTROL_BITS
{
    U8 DriveReceive : 3;     /**< Drive receive. */
    U8 Reserved     : 5;     /**< Reserved. */

} DRIVE_N_RECEIVE_CONTROL_BITS;


/**
 *  SGPIO Receive Register controls the behavior of the Activity, Error,
 *  and Locate LEDs for the corresponding ports.
 */
typedef union _HALI_SGPIO_RX_REGISTER
{
    /** Struct for bytewise access to each led config register. */
    struct _HALI_SGPIO_CONFIG_1_RECU8
    {
        U8 Drive_x0;    /**< port for drive x0. */
        U8 Drive_x1;    /**< port for drive x1. */
        U8 Drive_x2;    /**< port for drive x2. */
        U8 Drive_x3;    /**< port for drive x3. */
    } ReceiveU8;

    /** Struct for bitwise access to each led config register. */
    struct _HALI_SGPIO_CONFIG_1_RECBITFIELD
    {
        DRIVE_N_RECEIVE_CONTROL_BITS Drive_x0;    /**< port for drive x0. */
        DRIVE_N_RECEIVE_CONTROL_BITS Drive_x1;    /**< port for drive x1. */
        DRIVE_N_RECEIVE_CONTROL_BITS Drive_x2;    /**< port for drive x2. */
        DRIVE_N_RECEIVE_CONTROL_BITS Drive_x3;    /**< port for drive x3. */
    } ReceiveBitField;

    /** Dword access to led config registers. */
    U32 Dword;

} HALI_SGPIO_RX_REGISTER;

#define HALI_MAX_NUMBER_OF_BIT_ORDER_SELECT_REGS 48
#define HALI_MAX_NUMBER_OF_RX_REGS               48
#define HALI_MAX_NUMBER_OF_TX_REGS               48

/**
 *  SGPIO Receive Registers
 */
typedef union _HALI_SGPIO_RX_REGISTERS
{
    /** Struct for port (or quad)-wise access to SGPIO receive register. */
    struct _HALI_SGPIO_RX_REGISTERS_BYPORT
    {
        /** SGPIO Receive Registers. */
        HALI_SGPIO_RX_REGISTER Receive[HALI_MAX_NUMBER_OF_RX_REGS];
    } ByPort;

    /** Dword access to SGPIO receive register. */
    U32 Dwords[HALI_MAX_NUMBER_OF_RX_REGS];

} HALI_SGPIO_RX_REGISTERS, *PTR_HALI_SGPIO_RX_REGISTERS;


/**
 *  SGPIO Receive Register Number
 */
typedef enum _HALI_SGPIO_RECEIVE_NUMBER
{
    RECEIVE_0 = 0,  /**< Receive register number 0. */
    RECEIVE_1,      /**< Receive register number 1. */
    RECEIVE_2,      /**< Receive register number 2. */
    RECEIVE_3,      /**< Receive register number 3. */
    RECEIVE_4,      /**< Receive register number 4. */
    RECEIVE_5,      /**< Receive register number 5. */
    RECEIVE_6,      /**< Receive register number 6. */
    RECEIVE_7,      /**< Receive register number 7. */
    RECEIVE_8,      /**< Receive register number 8. */
    RECEIVE_9,      /**< Receive register number 9. */
    RECEIVE_10,     /**< Receive register number 10. */
    RECEIVE_11,     /**< Receive register number 11. */
    RECEIVE_12,     /**< Receive register number 12. */
    RECEIVE_13,     /**< Receive register number 13. */
    RECEIVE_14,     /**< Receive register number 14. */
    RECEIVE_15,     /**< Receive register number 15. */
    RECEIVE_16,     /**< Receive register number 16. */
    RECEIVE_17,     /**< Receive register number 17. */
    RECEIVE_18,     /**< Receive register number 18. */
    RECEIVE_19,     /**< Receive register number 19. */
    RECEIVE_20,     /**< Receive register number 20. */
    RECEIVE_21,     /**< Receive register number 21. */
    RECEIVE_22,     /**< Receive register number 22. */
    RECEIVE_23,     /**< Receive register number 23. */
    RECEIVE_24,     /**< Receive register number 24. */
    RECEIVE_25,     /**< Receive register number 25. */
    RECEIVE_26,     /**< Receive register number 26. */
    RECEIVE_27,     /**< Receive register number 27. */
    RECEIVE_28,     /**< Receive register number 28. */
    RECEIVE_29,     /**< Receive register number 29. */
    RECEIVE_30,     /**< Receive register number 30. */
    RECEIVE_31,     /**< Receive register number 31. */
    RECEIVE_32,     /**< Receive register number 32. */
    RECEIVE_33,     /**< Receive register number 33. */
    RECEIVE_34,     /**< Receive register number 34. */
    RECEIVE_35,     /**< Receive register number 35. */
    RECEIVE_36,     /**< Receive register number 36. */
    RECEIVE_37,     /**< Receive register number 37. */
    RECEIVE_38,     /**< Receive register number 38. */
    RECEIVE_39,     /**< Receive register number 39. */
    RECEIVE_40,     /**< Receive register number 40. */
    RECEIVE_41,     /**< Receive register number 41. */
    RECEIVE_42,     /**< Receive register number 42. */
    RECEIVE_43,     /**< Receive register number 43. */
    RECEIVE_44,     /**< Receive register number 44. */
    RECEIVE_45,     /**< Receive register number 45. */
    RECEIVE_46,     /**< Receive register number 46. */
    RECEIVE_47      /**< Receive register number 47. */
} HALI_SGPIO_RECEIVE_NUMBER;

/**
 *  The SFF8485 starting indexes for General Purpose Transmit
 *  Registers.
 *
 *  NOTE: Currently there are 18 indexes which cover devices
 *  with 192 ports. One additional index used for Config
 *  Register.
 */
typedef enum _HALI_SFF_INDEX_GP_TRANSMIT
{
    GPIO_TX_GP_CFG,     /**< General purpose config. */
    GPIO_TX_GP1,        /**< GP transmit first 32 bits. */
    GPIO_TX_GP2,        /**< GP transmit second 32 bits. */
    GPIO_TX_GP3,        /**< GP transmit third 32 bits. */
    GPIO_TX_GP4,        /**< GP transmit fourth 32 bits. */
    GPIO_TX_GP5,        /**< GP transmit fifth 32 bits. */
    GPIO_TX_GP6,        /**< GP transmit sixth 32 bits. */
    GPIO_TX_GP7,        /**< GP transmit seventh 32 bits. */
    GPIO_TX_GP8,        /**< GP transmit eigth 32 bits. */
    GPIO_TX_GP9,        /**< GP transmit ninth 32 bits. */
    GPIO_TX_GP10,       /**< GP transmit tenth 32 bits. */
    GPIO_TX_GP11,       /**< GP transmit eleventh 32 bits. */
    GPIO_TX_GP12,       /**< GP transmit twelfth 32 bits. */
    GPIO_TX_GP13,       /**< GP transmit thirteenth 32 bits. */
    GPIO_TX_GP14,       /**< GP transmit fourteenth 32 bits. */
    GPIO_TX_GP15,       /**< GP transmit fifteenth 32 bits. */
    GPIO_TX_GP16,       /**< GP transmit sixteenth 32 bits. */
    GPIO_TX_GP17,       /**< GP transmit seventeenth 32 bits. */
    GPIO_TX_GP18,       /**< GP transmit eighteenth 32 bits. */
} HALI_SFF_INDEX_GP_TRANSMIT;

/**
 *  1 Dword can have data for 4 ports so 48 Dwords required for
 *  192 ports. Only 96 are physical ports.
 */
#define HALI_SFF_DWORDS_IN_DATA_BUFFER  48
/**
 *  The buffer where data is assembled as a result of SFF-8485
 *  SMP GPIO Interface functions.
 */
typedef struct _HALI_SFF_REGS
{
    U32 Data[HALI_SFF_DWORDS_IN_DATA_BUFFER];   /**< Each dword stores data for 4 ports. */
} HALI_SFF_REGS, *PTR_HALI_SFF_REGS;


/**
 * SGPIO Direction of data from perspective of the switch.
 */
typedef enum _HALI_SGPIO_DIRECTION
{
    HALI_SGPIO_DIRECTION_TRANSMIT,  /**< Transmit data from switch. */
    HALI_SGPIO_DIRECTION_RECEIVE    /**< Receive data to switch. */
}HALI_SGPIO_DIRECTION, *PTR_HALI_SGPIO_DIRECTION;


/**
 * SFF-8485 TX Encoding structure
 */
typedef union _HALI_SFF_TX_REG_DRIVE_INFO
{
    /** Transmit register drive information. */
    struct _HAL_SFF_TX_REG__DRIVE_INFO_BITS
    {
        U8  Error   :   3;  /**< Error indication. */
        U8  Locate  :   2;  /**< Locate indication. */
        U8  Activity:   3;  /**< Activity indication. */
    } Bits;

    /** Bytewise access to drive information. */
    U8      Byte;
} HALI_SFF_TX_REG_DRIVE_INFO, *PTR_HALI_SFF_TX_REG_DRIVE_INFO;

#define HALI_SFF_TX_ERROR_ENCODING_MASK     0x07
#define HALI_SFF_TX_LOCATE_ENCODING_MASK    0x18
#define HALI_SFF_TX_ACTIVITY_ENCODING_MASK  0xE0
#define HALI_SFF_TX_ERROR_ENCODING_SHIFT    0
#define HALI_SFF_TX_LOCATE_ENCODING_SHIFT   3
#define HALI_SFF_TX_ACTIVITY_ENCODING_SHIFT 5

/**
 * SFF-8485 TX Encoding types
 */
typedef enum _HALI_SFF_TX_REG_FIELDS
{
    HALI_SFF_TX_ACTIVITY,   /**< Activity indication. */
    HALI_SFF_TX_LOCATE,     /**< Locate indication. */
    HALI_SFF_TX_ERROR       /**< Error indication. */
} HALI_SFF_TX_REG_FIELDS;

/**
 *  Activity and Error Control Bit Encoding, SFF-8485 Mode.
 */
typedef enum _ACTIVITY_AND_ERROR_CONTROL_BIT_ENCODING_SFF_8485_MODE
{
    /** Force indicator off (default for error fields) */
    FORCE_INDICATOR_OFF__ACTIVITY_AND_ERROR_SFF_8485                       = 0,
    /** Force indicator on */
    FORCE_INDICATOR_ON__ACTIVITY_AND_ERROR_SFF_8485                        = 1,
    /** Select blink generator A, 50% duty cycle, on for the first half-cycle */
    SELECT_BLINK_GEN_A_DUTY_CYCLE_FIRST_HALF__ACTIVITY_AND_ERROR_SFF_8485  = 2,
    /** Select blink generator A, 50% duty cycle, on for the second half-cycle */
    SELECT_BLINK_GEN_A_DUTY_CYCLE_SECOND_HALF__ACTIVITY_AND_ERROR_SFF_8485 = 3,
    /** Activity deassertion triggers one-shot (i.e., inactivity blips on) */
    ACTIVITY_DEASSERTION_TRIGGERS_ONE_SHOT__ACTIVITY_AND_ERROR_SFF_8485    = 4,
    /** Activity assertion triggers one-shot (i.e., activity blips on)
     *  (default for activity fields)
     */
    ACTIVITY_ASSERTION_TRIGGERS_ONE_SHOT__ACTIVITY_AND_ERROR_SFF_8485      = 5,
    /** Select blink generator B, 50% duty cycle, on for the second half-cycle */
    SELECT_BLINK_GEN_B_DUTY_CYCLE_FIRST_HALF__ACTIVITY_AND_ERROR_SFF_8485  = 6,
    /** Select blink generator B, 50% duty cycle, on for the second half-cycle */
    SELECT_BLINK_GEN_B_DUTY_CYCLE_SECOND_HALF__ACTIVITY_AND_ERROR_SFF_8485 = 7

} ACTIVITY_AND_ERROR_CONTROL_BIT_ENCODING_SFF_8485_MODE;


/**
 *  Locate Control Bit Encoding, SFF-8485 Mode.
 */
typedef enum _LOCATE_CONTROL_BIT_ENCODING_SFF_8485_MODE
{
    /** Force indicator off (default) */
    FORCE_INDICATOR_OFF__LOCATE_SFF_8485                       = 0,
    /** Force indicator on */
    FORCE_INDICATOR_ON__LOCATE_SFF_8485                        = 1,
    /** Select blink generator A, 50% duty cycle, on for the first half-cycle */
    SELECT_BLINK_GEN_A_DUTY_CYCLE_FIRST_HALF__LOCATE_SFF_8485  = 2,
    /** Select blink generator A, 50% duty cycle, on for the second half-cycle */
    SELECT_BLINK_GEN_A_DUTY_CYCLE_SECOND_HALF__LOCATE_SFF_8485 = 3

} LOCATE_CONTROL_BIT_ENCODING_SFF_8485_MODE;


/**
 *  Port "N" Control Bits, SFF-8485 Mode.
 */
typedef struct _PORT_N_CONTROL_BITS_SFF_8485_MODE
{
    ACTIVITY_AND_ERROR_CONTROL_BIT_ENCODING_SFF_8485_MODE   Error    : 3;    /**< Error indication. */
    LOCATE_CONTROL_BIT_ENCODING_SFF_8485_MODE               Locate   : 2;    /**< Locate indication. */
    ACTIVITY_AND_ERROR_CONTROL_BIT_ENCODING_SFF_8485_MODE   Activity : 3;    /**< Activity indication. */

} PORT_N_CONTROL_BITS_SFF_8485_MODE, *PTR_PORT_N_CONTROL_BITS_SFF_8485_MODE;


/**
 *  SGPIO Transmit Register controls the behavior of the Activity, Error, and
 *  Locate LEDs for the corresponding ports.
 */
typedef union _HALI_SGPIO_TX_REGISTER
{
    /** Struct for bytewise access to each transmit config register. */
    struct _HALI_SGPIO_TX_REGISTER_PORTREFERENCE
    {
        U8 Port_x0;    /**< port for drive x0. */
        U8 Port_x1;    /**< port for drive x1. */
        U8 Port_x2;    /**< port for drive x2. */
        U8 Port_x3;    /**< port for drive x3. */
    } PortReference;

    /** Struct for bitwise access to each transmit config register. */
    struct _HALI_SGPIO_TX_REGISTER_PORTREFSFF8485
    {
        PORT_N_CONTROL_BITS_SFF_8485_MODE Port_x0;    /**< port for drive x0. */
        PORT_N_CONTROL_BITS_SFF_8485_MODE Port_x1;    /**< port for drive x1. */
        PORT_N_CONTROL_BITS_SFF_8485_MODE Port_x2;    /**< port for drive x2. */
        PORT_N_CONTROL_BITS_SFF_8485_MODE Port_x3;    /**< port for drive x3. */
    } PortReferenceSFF8485;

    /** Dword access to transmit config register. */
    U32 Dword;

} HALI_SGPIO_TX_REGISTER;


/**
 *  SGPIO Transmit Registers
 */
typedef union _HALI_SGPIO_TX_REGISTERS
{
    /** Struct to access transmit registers by port */
    struct _HALI_SGPIO_TX_REGISTERS_BYPORT
    {
        /** SGPIO Transmit Register */
        HALI_SGPIO_TX_REGISTER Transmit[HALI_MAX_NUMBER_OF_TX_REGS];
    } ByPort;

    /** Dword access to Transmit Register */
    U32 Dwords[HALI_MAX_NUMBER_OF_TX_REGS];
    /** Byte access to Transmit Register */
    U8  Byte[HALI_MAX_NUMBER_OF_TX_REGS * 4];

} HALI_SGPIO_TX_REGISTERS;


/**
 *  SGPIO Transmit Register Number
 */
typedef enum _HALI_SGPIO_TRANSMIT_NUMBER
{
    TRANSMIT_0 = 0, /**< Transmit 0. */
    TRANSMIT_1,     /**< Transmit 1. */
    TRANSMIT_2,     /**< Transmit 2. */
    TRANSMIT_3,     /**< Transmit 3. */
    TRANSMIT_4,     /**< Transmit 4. */
    TRANSMIT_5,     /**< Transmit 5. */
    TRANSMIT_6,     /**< Transmit 6. */
    TRANSMIT_7,     /**< Transmit 7. */
    TRANSMIT_8,     /**< Transmit 8. */
    TRANSMIT_9,     /**< Transmit 9. */
    TRANSMIT_10,    /**< Transmit 10. */
    TRANSMIT_11,    /**< Transmit 11. */
    TRANSMIT_12,    /**< Transmit 12. */
    TRANSMIT_13,    /**< Transmit 13. */
    TRANSMIT_14,    /**< Transmit 14. */
    TRANSMIT_15,    /**< Transmit 15. */
    TRANSMIT_16,    /**< Transmit 16. */
    TRANSMIT_17,    /**< Transmit 17. */
    TRANSMIT_18,    /**< Transmit 18. */
    TRANSMIT_19,    /**< Transmit 19. */
    TRANSMIT_20,    /**< Transmit 20. */
    TRANSMIT_21,    /**< Transmit 21. */
    TRANSMIT_22,    /**< Transmit 22. */
    TRANSMIT_23,    /**< Transmit 23. */
    TRANSMIT_24,    /**< Transmit 24. */
    TRANSMIT_25,    /**< Transmit 25. */
    TRANSMIT_26,    /**< Transmit 26. */
    TRANSMIT_27,    /**< Transmit 27. */
    TRANSMIT_28,    /**< Transmit 28. */
    TRANSMIT_29,    /**< Transmit 29. */
    TRANSMIT_30,    /**< Transmit 30. */
    TRANSMIT_31,    /**< Transmit 31. */
    TRANSMIT_32,    /**< Transmit 32. */
    TRANSMIT_33,    /**< Transmit 33. */
    TRANSMIT_34,    /**< Transmit 34. */
    TRANSMIT_35,    /**< Transmit 35. */
    TRANSMIT_36,    /**< Transmit 36. */
    TRANSMIT_37,    /**< Transmit 37. */
    TRANSMIT_38,    /**< Transmit 38. */
    TRANSMIT_39,    /**< Transmit 39. */
    TRANSMIT_40,    /**< Transmit 40. */
    TRANSMIT_41,    /**< Transmit 41. */
    TRANSMIT_42,    /**< Transmit 42. */
    TRANSMIT_43,    /**< Transmit 43. */
    TRANSMIT_44,    /**< Transmit 44. */
    TRANSMIT_45,    /**< Transmit 45. */
    TRANSMIT_46,    /**< Transmit 46. */
    TRANSMIT_47     /**< Transmit 47. */

} HALI_SGPIO_TRANSMIT_NUMBER;


/**
 *  The SFF8485 starting indexes for General Purpose Receive
 *  Registers.
 *
 *  NOTE: Currently there are 5 indexes which cover devices
 *  with 48 phys. One additional index for the Config Register.
 */
typedef enum _HALI_SFF_INDEX_GP_RECEIVE
{
    GPIO_RX_GP_CFG,     /**< General purpose config register. */
    GPIO_RX_GP1,        /**< GP Receive first 32 bits */
    GPIO_RX_GP2,        /**< GP Receive second 32 bits */
    GPIO_RX_GP3,        /**< GP Receive third 32 bits */
    GPIO_RX_GP4,        /**< GP Receive fourth 32 bits */
    GPIO_RX_GP5         /**< GP Receive fifth 32 bits */
} HALI_SFF_INDEX_GP_RECEIVE;


/**
 *  SGPIO General Purpose Receive Config
 */
typedef union _HALI_SGPIO_GP_RX_CONFIG
{
    /** Struct for bit access to GP receive configuration. */
    struct _HALI_SGPIO_GP_RX_CONFIG_BITS
    {
        /** Reserved. */
        U32 Reserved0  : 8;
        /** Indicates the number f repetitions remaining.  A COUNT field set to
         *  0xFF indicates that infinite repetitions are remaining.
         */
        U32 Count      : 8;
        /** Reserved. */
        U32 Reserved16 : 16;
    } Bits;

    /** Struct for dword access to GP receive configuration.*/
    U32 Dword;

} HALI_SGPIO_GP_RX_CONFIG;


/** DWORDS required to handle triplet of information from
 *  maximum devices for SGPIO General Purpose Transmit and
 *  Receives.
 */
#define HALI_NUM_SGPIO_XMIT_RCV_DWORDS_USED    18

/**
 *  SGPIO General Purpose Receive. Bit identification
 *  notation in comments below are described in section 7 of the
 *  SFF-8485 rev 0.7 document. IDn.x refers to particular bit in
 *  sequence of bits transfered via SGPIO. "ID" means Input
 *  Data. "n" refers to device number and "x" refers to bit 0,
 *  1, or 2 of the device.

 */
typedef union _HALI_SGPIO_GP_RX
{
    /** Register access */
    struct _HALI_SGPIO_GP_RX_BITS
    {
        /**
         *  SDATAIN Bit Pattern 0
         *  This field contains the bits received on the SDataIn signal since
         *  the last SLoad. Bit 0 contains the first bit (i.e., ID0.0) and
         *  bit 31 contains the 32nd bit (i.e., ID10.1).
         */
        U32 Receive0;
        /**
         *  SDATAIN Bit Pattern 1
         *  This field contains the bits received on the SDataIn signal since
         *  the last SLoad. Bit 0 contains the 33rd bit (i.e., ID10.2) and
         *  bit 31 contains the 64th bit (i.e., ID21.0).
         */
        U32 Receive1;
        /**
         *  SDATAIN Bit Pattern 2
         *  This field contains the bits received on the SDataIn signal since
         *  the last SLoad. Bit 0 contains the 65th bit (i.e., ID21.1) and
         *  bit 31 contains the 96th bit (i.e., ID31.2).
         */
        U32 Receive2;
        /**
         *  SDATAIN Bit Pattern 3
         *  This field contains the bits received on the SDataIn signal since
         *  the last SLoad. Bit 0 contains the 97th bit (i.e., ID32.0) and
         *  bit 31 contains the 128th bit (i.e., ID42.1).
         */
        U32 Receive3;
        /**
         *  SDATAIN Bit Pattern 4
         *  This field contains the bits received on the SDataIn signal since
         *  the last SLoad. Bit 0 contains the 129th bit (i.e., ID42.2)
         *  and bit 31 contains the 160th bit (i.e., ID53.0).
         */
        U32 Receive4;
        /**
         *  SDATAIN Bit Pattern 5
         *  This field contains the bits received on the SDataIn signal since
         *  the last SLoad. Bit 0 contains the 161st bit (i.e., ID53.1)
         *  and bit 31 contains the 192nd bit (i.e., ID63.2).
         */
        U32 Receive5;
        /**
         *  SDATAIN Bit Pattern 6
         *  This field contains the bits received on the SDataIn signal since
         *  the last SLoad. Bit 0 contains the 193rd bit (i.e., ID64.0)
         *  and bit 31 contains the 224th bit (i.e., ID74.1).
         */
        U32 Receive6;
        /**
         *  SDATAIN Bit Pattern 7
         *  This field contains the bits received on the SDataIn signal since
         *  the last SLoad. Bit 0 contains the 225th bit (i.e., ID74.2)
         *  and bit 31 contains the 256th bit (i.e., ID85.0).
         */
        U32 Receive7;
        /**
         *  SDATAIN Bit Pattern 8
         *  This field contains the bits received on the SDataIn signal since
         *  the last SLoad. Bit 0 contains the 257th bit (i.e., ID85.1)
         *  and bit 31 contains the 288th bit (i.e., ID95.2).
         */
        U32 Receive8;
        /**
         *  SDATAIN Bit Pattern 9
         *  This field contains the bits received on the SDataIn signal since
         *  the last SLoad. Bit 0 contains the 289th bit (i.e., ID96.0)
         *  and bit 31 contains the 320th bit (i.e., ID106.1).
         */
        U32 Receive9;
        /**
         *  SDATAIN Bit Pattern 10
         *  This field contains the bits received on the SDataIn signal since
         *  the last SLoad. Bit 0 contains the 321st bit (i.e., ID106.2)
         *  and bit 31 contains the 352nd bit (i.e., ID117.0).
         */
        U32 Receive10;
        /**
         *  SDATAIN Bit Pattern 11
         *  This field contains the bits received on the SDataIn signal since
         *  the last SLoad. Bit 0 contains the 353rd bit (i.e., ID117.1)
         *  and bit 31 contains the 384th bit (i.e., ID127.2).
         */
        U32 Receive11;
        /**
         *  SDATAIN Bit Pattern 12
         *  This field contains the bits received on the SDataIn signal since
         *  the last SLoad. Bit 0 contains the 385th bit (i.e., ID128.0)
         *  and bit 31 contains the 416th bit (i.e., ID138.1).
         */
        U32 Receive12;
        /**
         *  SDATAIN Bit Pattern 13
         *  This field contains the bits received on the SDataIn signal since
         *  the last SLoad. Bit 0 contains the 417th bit (i.e., ID138.2)
         *  and bit 31 contains the 448th bit (i.e., ID149.0).
         */
         U32 Receive13;
        /**
         *  SDATAIN Bit Pattern 14
         *  This field contains the bits received on the SDataIn signal since
         *  the last SLoad. Bit 0 contains the 449th bit (i.e., ID149.1)
         *  and bit 31 contains the 480th bit (i.e., ID159.2).
         */
         U32 Receive14;
        /**
         *  SDATAIN Bit Pattern 15
         *  This field contains the bits received on the SDataIn signal since
         *  the last SLoad. Bit 0 contains the 481st bit (i.e., ID160.0)
         *  and bit 31 contains the 512th bit (i.e., ID170.1).
         */
         U32 Receive15;
        /**
         *  SDATAIN Bit Pattern 16
         *  This field contains the bits received on the SDataIn signal since
         *  the last SLoad. Bit 0 contains the 513th bit (i.e., ID170.2)
         *  and bit 31 contains the 544th bit (i.e., ID181.0).
         */
         U32 Receive16;
        /**
         *  SDATAIN Bit Pattern 17
         *  This field contains the bits received on the SDataIn signal since
         *  the last SLoad. Bit 0 contains the 545th bit (i.e., ID181.1)
         *  and bit 31 contains the 576th bit (i.e., ID191.2).
         */
         U32 Receive17;


    } Bits;

    /** Dword access to GP receive. */
    U32 Dwords[HALI_NUM_SGPIO_XMIT_RCV_DWORDS_USED];

} HALI_SGPIO_GP_RX;



/**
 *  SGPIO General Purpose Transmit Config
 */
typedef union _HALI_SGPIO_GP_TX_CONFIG
{
    /** Struct access to GP transmit configuration. */
    struct _HALI_SGPIO_GP_TX_CONFIG_BITS
    {
        U32 SLoad      : 4;     /**< It is the four bit pattern to transmit
                                 *   on SioLoadOut at the start of each bit
                                 *   stream.
                                 */
        U32 Reserved4  : 4;     /**< Reserved. */
        U32 Count      : 8;     /**< It is the number of times to transmit
                                 * the GPIO_TX register contents and receive
                                 * into GPIO_RX before resuming normal
                                 * operation.
                                 */
        U32 Reserved16 : 16;     /**< Reserved. */
    } Bits;

    /** Dword access to GP transmit configuration. */
    U32 Dword;

} HALI_SGPIO_GP_TX_CONFIG;


/**
 *  SGPIO General Purpose Transmit. Bit identification
 *  notation in comments below are described in section 7 of the
 *  SFF-8485 rev 0.7 document. ODn.x refers to particular bit in
 *  sequence of bits transfered via SGPIO. "OD" means Output
 *  Data. "n" refers to device number and "x" refers to bit 0,
 *  1, or 2 of the device.
 */
typedef union _HALI_SGPIO_GP_TX
{
    /** Bitwise access to GP transmit. */
    struct _HALI_SGPIO_GP_TX_BITS
    {
        /**
         *  SDATAOUT Bit Pattern 0
         *  This field contains the bits to be transmitted on the SDataOut
         *  signal after SLoad. Bit 0 contains the first bit (i.e., OD0.0)
         *  and bit 31 contains the 32nd bit (i.e., OD10.1).
         */
        U32 Transmit0;
        /**
         *  SDATAOUT Bit Pattern 1
         *  This field contains the bits to be transmitted on the SDataOut
         *  signal after SLoad. Bit 0 contains the 33rd bit (i.e., OD10.2)
         *  and bit 31 contains the 64th bit (i.e., OD21.0).
         */
        U32 Transmit1;
        /**
         *  SDATAOUT Bit Pattern 2
         *  This field contains the bits to be transmitted on the SDataOut
         *  signal after SLoad. Bit 0 contains the 65th bit (i.e., OD21.1)
         *  and bit 31 contains the 96th bit (i.e., OD31.2).
         */
        U32 Transmit2;
        /**
         *  SDATAOUT Bit Pattern 3
         *  This field contains the bits to be transmitted on the SDataOut
         *  signal after SLoad. Bit 0 contains the 97th bit (i.e., OD32.0)
         *  and bit 31 contains the 128th bit (i.e., OD42.1).
         */
        U32 Transmit3;
        /**
         *  SDATAOUT Bit Pattern 4
         *  This field contains the bits to be transmitted on the SDataOut
         *  signal after SLoad. Bit 0 contains the 129th bit(OD42.2) and
         *  bit 31 contains the 160h bit(OD53.0).
         */
        U32 Transmit4;
        /**
         *  SDATAOUT Bit Pattern 5
         *  This field contains the bits to be transmitted on the SDataOut
         *  signal after SLoad. Bit 0 contains the 161st bit(OD53.1) and
         *  bit 31 contains the 192nd bit(OD63.2).
         */
        U32 Transmit5;
        /**
         *  SDATAOUT Bit Pattern 6
         *  This field contains the bits to be transmitted on the SDataOut
         *  signal after SLoad. Bit 0 contains the 193rd bit(OD64.0) and
         *  bit 31 contains the 224th bit(OD74.1).
         */
        U32 Transmit6;
        /**
         *  SDATAOUT Bit Pattern 7
         *  This field contains the bits to be transmitted on the SDataOut
         *  signal after SLoad. Bit 0 contains the 225th bit(OD74.2) and
         *  bit 31 contains the 256th bit(OD85.0).
         */
        U32 Transmit7;
        /**
         *  SDATAOUT Bit Pattern 8
         *  This field contains the bits to be transmitted on the SDataOut
         *  signal after SLoad. Bit 0 contains the 257th bit(OD85.1) and
         *  bit 31 contains the 288th bit(OD95.2).
         */
        U32 Transmit8;
        /**
         *  SDATAOUT Bit Pattern 9
         *  This field contains the bits to be transmitted on the SDataOut
         *  signal after SLoad. Bit 0 contains the 289th bit(OD96.0) and
         *  bit 31 contains the 320th bit(OD106.1).
         */
        U32 Transmit9;
        /**
         *  SDATAOUT Bit Pattern 10
         *  This field contains the bits to be transmitted on the SDataOut
         *  signal after SLoad. Bit 0 contains the 321st bit(OD106.2)
         *  and bit 31 contains the 352nd bit(OD117.0).
         */
        U32 Transmit10;
        /**
         *  SDATAOUT Bit Pattern 11
         *  This field contains the bits to be transmitted on the SDataOut
         *  signal after SLoad. Bit 0 contains the 353rd bit(OD117.1)
         *  and bit 31 contains the 384th bit(OD127.2).
         */
        U32 Transmit11;
        /**
         *  SDATAOUT Bit Pattern 12
         *  This field contains the bits to be transmitted on the SDataOut
         *  signal after SLoad. Bit 0 contains the 385th bit(OD128.0)
         *  and bit 31 contains the 416th bit(OD138.1).
         */
        U32 Transmit12;
        /**
         *  SDATAOUT Bit Pattern 13
         *  This field contains the bits to be transmitted on the SDataOut
         *  signal after SLoad. Bit 0 contains the 417th bit(OD138.2)
         *  and bit 31 contains the 448th bit(OD149.0).
         */
        U32 Transmit13;
        /**
         *  SDATAOUT Bit Pattern 14
         *  This field contains the bits to be transmitted on the SDataOut
         *  signal after SLoad. Bit 0 contains the 449th bit(OD149.1)
         *  and bit 31 contains the 480th bit(OD159.2).
         */
        U32 Transmit14;
        /**
         *  SDATAOUT Bit Pattern 15
         *  This field contains the bits to be transmitted on the SDataOut
         *  signal after SLoad. Bit 0 contains the 481st bit(OD160.0)
         *  and bit 31 contains the 512th bit(OD170.1).
         */
        U32 Transmit15;
        /**
         *  SDATAOUT Bit Pattern 16
         *  This field contains the bits to be transmitted on the SDataOut
         *  signal after SLoad. Bit 0 contains the 513th bit(OD170.2)
         *  and bit 31 contains the 544th bit(OD181.0).
         */
        U32 Transmit16;
        /**
         *  SDATAOUT Bit Pattern 17
         *  This field contains the bits to be transmitted on the SDataOut
         *  signal after SLoad. Bit 0 contains the 545th bit(OD181.1)
         *  and bit 31 contains the 576th bit(OD191.2).
         */
        U32 Transmit17;
    } Bits;

    /** Dword access to GP transmit. */
    U32 Dwords[HALI_NUM_SGPIO_XMIT_RCV_DWORDS_USED];

} HALI_SGPIO_GP_TX;


/**
 *  SGPIO Bit Order Select Registers indicate how the position of each ports
 *  information is organized into the Serial Bit Stream. This allows the phy
 *  number to be decoupled from the Drive number. Each port can be repositioned
 *  to be output in any bit position of the Serial Data Output stream. The
 *  output of these registers is used to select the device data mux in the
 *  GenericSio module. Note that only the 6 low order bits in each 8 bit field
 *  are used for each port. So the valid values in each 8 bit field range from
 *  0x00 to 0x3F (i.e. decimal 0 to 63).
 */
typedef union _HALI_SGPIO_BIT_ORDER_SELECT_REGISTER
{
    /** Struct for bytewise access to each port reference. */
    struct _HALI_SGPIO_BIT_ORDER_SELECT_PORTREFERENCE
    {
        U8 Port_x0; /**< Port 0. */
        U8 Port_x1; /**< Port 1. */
        U8 Port_x2; /**< Port 2. */
        U8 Port_x3; /**< Port 3. */
    } PortReference;

    /** Dword access to each port reference. */
    U32 Dword;

} HALI_SGPIO_BIT_ORDER_SELECT_REGISTER, *PTR_HALI_SGPIO_BIT_ORDER_SELECT_REGISTER;


/**
 *  SGPIO Bit-Order-Select Register numbers. One register caters to 4 phys.
 */
typedef enum _HALI_SGPIO_BIT_ORDER_SELECT_NUMBER
{
    BIT_ORDER_SELECT_0,         /**< Bit order select 0. */
    BIT_ORDER_SELECT_1,         /**< Bit order select 1. */
    BIT_ORDER_SELECT_,          /**< Bit order select 2. */
    BIT_ORDER_SELECT_3,         /**< Bit order select 3. */
    BIT_ORDER_SELECT_4,         /**< Bit order select 4. */
    BIT_ORDER_SELECT_5,         /**< Bit order select 5. */
    BIT_ORDER_SELECT_6,         /**< Bit order select 6. */
    BIT_ORDER_SELECT_7,         /**< Bit order select 7. */
    BIT_ORDER_SELECT_8,         /**< Bit order select 8. */
    BIT_ORDER_SELECT_9,         /**< Bit order select 9. */
    BIT_ORDER_SELECT_10,        /**< Bit order select 10. */
    BIT_ORDER_SELECT_11,        /**< Bit order select 11. */
    BIT_ORDER_SELECT_12,        /**< Bit order select 12. */
    BIT_ORDER_SELECT_13,        /**< Bit order select 13. */
    BIT_ORDER_SELECT_14,        /**< Bit order select 14. */
    BIT_ORDER_SELECT_15,        /**< Bit order select 15. */
    BIT_ORDER_SELECT_16,        /**< Bit order select 16. */
    BIT_ORDER_SELECT_17,        /**< Bit order select 17. */
    BIT_ORDER_SELECT_18,        /**< Bit order select 18. */
    BIT_ORDER_SELECT_19,        /**< Bit order select 19. */
    BIT_ORDER_SELECT_20,        /**< Bit order select 20. */
    BIT_ORDER_SELECT_21,        /**< Bit order select 21. */
    BIT_ORDER_SELECT_22,        /**< Bit order select 22. */
    BIT_ORDER_SELECT_23,        /**< Bit order select 23. */
    BIT_ORDER_SELECT_24,        /**< Bit order select 24. */
    BIT_ORDER_SELECT_25,        /**< Bit order select 25. */
    BIT_ORDER_SELECT_26,        /**< Bit order select 26. */
    BIT_ORDER_SELECT_27,        /**< Bit order select 27. */
    BIT_ORDER_SELECT_28,        /**< Bit order select 28. */
    BIT_ORDER_SELECT_29,        /**< Bit order select 29. */
    BIT_ORDER_SELECT_30,        /**< Bit order select 30. */
    BIT_ORDER_SELECT_31,        /**< Bit order select 31. */
    BIT_ORDER_SELECT_32,        /**< Bit order select 32. */
    BIT_ORDER_SELECT_33,        /**< Bit order select 33. */
    BIT_ORDER_SELECT_34,        /**< Bit order select 34. */
    BIT_ORDER_SELECT_35,        /**< Bit order select 35. */
    BIT_ORDER_SELECT_36,        /**< Bit order select 36. */
    BIT_ORDER_SELECT_37,        /**< Bit order select 37. */
    BIT_ORDER_SELECT_38,        /**< Bit order select 38. */
    BIT_ORDER_SELECT_39,        /**< Bit order select 39. */
    BIT_ORDER_SELECT_40,        /**< Bit order select 40. */
    BIT_ORDER_SELECT_41,        /**< Bit order select 41. */
    BIT_ORDER_SELECT_42,        /**< Bit order select 42. */
    BIT_ORDER_SELECT_43,        /**< Bit order select 43. */
    BIT_ORDER_SELECT_44,        /**< Bit order select 44. */
    BIT_ORDER_SELECT_45,        /**< Bit order select 45. */
    BIT_ORDER_SELECT_46,        /**< Bit order select 46. */
    BIT_ORDER_SELECT_47,        /**< Bit order select 47. */
} HALI_SGPIO_BIT_ORDER_SELECT_NUMBER;


/**
 *  Number of Bit Order Select registers.
 *
 *  There are 4 PHYS defined in each Bit Order Select registers.
 *  Therefore, the total number of Bit Order Select registers is = (Max number
 *  of PHYs)/4 = (192/4) = 48.
 *
 */
#define HALI_SGPIO_MAX_BIT_ORDER_SELECT_REGISTERS   (48)


/**
 * This is for a single SGPIO instance. There can be up to
 * HALI_SGPIO_INITIATOR_NUM_MAX instances.
 */
typedef struct _HALI_SGPIO_CFG_PG_INST
{
    /** SGPIO Instance Header */
    HALI_SGPIO_INST_HDR               SgpioHdr;

    /** SGPIO Config 0 */
    HALI_SGPIO_CONFIG_0               SgpioCfg;

    /** SGPIO Vendor Specific 0 */
    HALI_SGPIO_VENDOR_SPECIFIC_0      VendorSpecific0;

    /** SGPIO Vendor Specific 1 */
    HALI_SGPIO_VENDOR_SPECIFIC_1      VendorSpecific1;

    /** Reserved for future */
    U32      Reserved2;

    /** Reserved for future */
    U32      Reserved3;

    /** Reserved for future */
    U32      Reserved4;

    /** Bit Order or device order used to transmit */
    HALI_SGPIO_BIT_ORDER_SELECT_REGISTER BitOrderSelect[1];

} HALI_SGPIO_CFG_PG_INST, *PTR_HALI_SGPIO_CFG_PG_INST;



/*
 * hali SGPIO Function Prototypes
 */


/**
 *
 * @Name:   haliSgpioEnable()
 *
 * @Description: Enable or Disable SGPIO operation
 *
 * @param Command HALI_SGPIO_ENABLE to enable, HALI_SGPIO_DISABLE to disable
 *
 * @param SgpioInitiatorNum HALI_SGPIO_INITIATOR_NUM_0 for interface 0, HALI_SGPIO_INITIATOR_NUM_1
 *          for interface 1, up to HALI_SGPIO_INITIATOR_NUM_3.
 *
 * @note
 *
 *****************************************************************************/
void haliSgpioEnable( HALI_SGPIO_CONFIG_ENABLE Command, HALI_SGPIO_INITIATOR_NUM SgpioInitiatorNum );

 /**
  *
  * @Name:   haliSgpioReset()
  *
  * @Description: Allows SGPIO State machine to be reset.
  *
  *  @param SgpioInitiatorNum HALI_SGPIO_INITIATOR_NUM_0 for
  *          interface 0, HALI_SGPIO_INITIATOR_NUM_1 for
  *          interface 1, up to HALI_SGPIO_INITIATOR_NUM_3.
  *
  * @note
  *
  *****************************************************************************/
void haliSgpioReset( HALI_SGPIO_INITIATOR_NUM SgpioInitiatorNum );

/**
 *
 * @Name:   haliSgpioGetRcvdDeviceData()
 *
 * @Description: This function gets the received device data
 *             from all SGPIO targets. Each device will have 3
 *             bits of data but requires a byte of buffer. The
 *             format of this data is dependent on the SGPIO
 *             target which is sending it.
 *
 * @param PtrDeviceData     Buffer which routine will populate
 *                          with device data. Drive 0 will be
 *                          byte 0. Drive 1 will be byte 1, and
 *                          so forth. Caller required to supply
 *                          a buffer with device number of
 *                          bytes. Total bytes must be a
 *                          multiple of 4.
 *
 * @param BufSize           Number of bytes in Device Data
 *                          buffer. Must be a multiple of 4.
 *                          Caller can get number of Devices by
 *                          calling haliSgpioGetDriveCount() and
 *                          rounding up to to a multiple of 4.
 *
 * @param SgpioInitiatorNum HALI_SGPIO_INITIATOR_NUM_0 for
 *          interface 0, HALI_SGPIO_INITIATOR_NUM_1 for
 *          interface 1, up to HALI_SGPIO_INITIATOR_NUM_3.
 *
 * @retval #HALI_SGPIO_SUCCESS  Received Device
 *         Data read successfully
 *
 * @retval #HALI_SGPIO_ERROR_INVALID_PARAMETER
 *         One or more parameters are invalid
 *
 * @note The 3 bits of data for a device are populated in Bit 0,
 *       1, and 2 of each byte.
 *
 *****************************************************************************/
HALI_SGPIO_STATUS haliSgpioGetRcvdDeviceData( PU32 PtrDeviceData,
                                              U32 BufSize,
                                              HALI_SGPIO_INITIATOR_NUM SgpioInitiatorNum );

/**
 *
 * @Name:   haliSgpioGetRcvdGeneralPurposeData()
 *
 * @Description: Read General Purpose Receive register.  All GP
 *               Receive registers must be read together. Gets
 *               the received data from SGPIO target during a
 *               general purpose/vendor specific transfer cycle.
 *               Each device will have 3 bits of data. Each
 *               devices data will be concatenated together in
 *               same order that the devices are in.
 *
 * @param PtrGPData Pointer to the buffer to read the General
 *                  Purpose Rx Registers to. Bit 0= ID0.0, Bit
 *                  1= ID0.1, Bit 2 = ID0.2, Bit 3 = ID1.0, Bit
 *                  4 = ID1.1, Bit 5 = ID1.2, etc. until ID47.2.
 *                  See SFF_8485 for ID0 definition.
 *
 * @param BufSize   Number of bytes of buffer. Total bytes must
 *                  be a multiple of 4 and must be as big or
 *                  bigger than (devices * 3 bits)/8 .
 *
 * @param SgpioInitiatorNum HALI_SGPIO_INITIATOR_NUM_0 for
 *          interface 0, HALI_SGPIO_INITIATOR_NUM_1 for
 *          interface 1, up to HALI_SGPIO_INITIATOR_NUM_3.
 *
 * @retval #HALI_SGPIO_SUCCESS Received General Purpose Device
 *         data read successfully
 *
 * @retval #HALI_SGPIO_ERROR_INVALID_PARAMETER One or more
 *         parameters are invalid
 *
 * @note   Call haliSgpioGetGpRequiredBufSize() to get number of
 *         bytes required for Buffer pointed to by PtrGpData.
 *
 *****************************************************************************/
HALI_SGPIO_STATUS haliSgpioGetRcvdGeneralPurposeData( PU32 PtrGPData,
                                                      U32 BufSize,
                                                      HALI_SGPIO_INITIATOR_NUM SgpioInitiatorNum );

/**
 *
 * @Name:   haliSgpioGetGpRemainingTransfers()
 *
 * @Description: A general purpose transfer can be instructed to
 *             repeat. This routine returns how many transfers
 *             are left.
 *
 * @param   Direction   - Specifiy Transmit or Receive transfers
 *                      remaining
 *
 * @param SgpioInitiatorNum HALI_SGPIO_INITIATOR_NUM_0 for
 *          interface 0, HALI_SGPIO_INITIATOR_NUM_1 for
 *          interface 1, up to HALI_SGPIO_INITIATOR_NUM_3.
 *
 * @return  #U32  RemainingTransfers  How many general purpose
 *          transfers are left.  A value of 0xFF indicates that it will
 *             repeat until another General Purpose IO is
 *             configured.
 *
 * @note
 *
 *****************************************************************************/
U32 haliSgpioGetGpRemainingTransfers( HALI_SGPIO_DIRECTION Direction,
                                      HALI_SGPIO_INITIATOR_NUM SgpioInitiatorNum );


/**
 *
 * @Name:   haliSgpioSetGeneralPurposeOutputData()
 *
 * @Description: This function sets the data going out on the
 *             SDATAOUT wire during a general purpose transfer.
 *             The format of this data is vendor specific but 3
 *             bits will be sent out for each device per cycle
 *             for number of devices specified. The cycle can be
 *             repeated by specifying number of transfers in
 *             supplied parameter. The bits are concatenated
 *             together in same order as devices are in. Each
 *             transfer can be differentiated by the
 *             TransferType value(e.g. SLOAD) supplied.
 *
 * @param PtrOutputData  Buffer supplied by caller which
 *                       contains output bit pattern to be
 *                       output via SGPIO. Should contain 3 bits
 *                       per device in device order.
 *
 * @param NumDevices    Number of devices which are represented
 *                      in OutputData bit string. Can not exceed
 *                      maximum possible devices(e.g. external
 *                      phys) and match the number configured
 *                      via SGPIO manufacturing config page.
 *
 * @param NumTransfers  Number of times to send the bit string
 *                      contained in OutputData buffer.  Setting
 *                      this field to 0xFF specifies that
 *                      General purpose operation will repeat
 *                      until NumTransfers is changed via
 *                      another call of this routine.
 *
 * @param TransferType  This is a 4 bit data type which is same
 *                      field as SLOAD in SFF-8485 standard. Bit
 *                      0 must be 1 and bits 1,2, and 3 are user
 *                      defined.
 *
 * @param SgpioInitiatorNum HALI_SGPIO_INITIATOR_NUM_0 for
 *          interface 0, HALI_SGPIO_INITIATOR_NUM_1 for
 *          interface 1, up to HALI_SGPIO_INITIATOR_NUM_3.
 *
 * @retval #HALI_SGPIO_SUCCESS  Configured General Purpose Output
 *         data successfully
 *
 * @retval #HALI_SGPIO_ERROR_INVALID_PARAMETER One or more
 *         parameters are invalid
 *
 * @note    Can figure out NumDevices by calling API routine
 *          haliSgpioGetDriveCount().
 *
 *****************************************************************************/
HALI_SGPIO_STATUS haliSgpioSetGeneralPurposeOutputData( PU32              PtrOutputData,
                                                        U32               NumDevices,
                                                        U32               NumTransfers,
                                                        U8                TransferType,
                                                        HALI_SGPIO_INITIATOR_NUM SgpioInitiatorNum );

/**
 *
 * @Name:   haliSgpioGetDriveCount()
 *
 * @Description: This function gets the number of supported
 *             drives for SGPIO.
 *
 * @param SgpioInitiatorNum HALI_SGPIO_INITIATOR_NUM_0 for
 *          interface 0, HALI_SGPIO_INITIATOR_NUM_1 for
 *          interface 1, up to HALI_SGPIO_INITIATOR_NUM_3.
 *
 * @return  #U32 DriveCount  Number of SGPIO devices configured via
 *          config page.
 *
 * @note    This is used to get buffer size required for input
 *          parameter passed into API function
 *          haliSgpioSetGeneralPurposeOutputData().
 *
 *****************************************************************************/
U32 haliSgpioGetDriveCount( HALI_SGPIO_INITIATOR_NUM SgpioInitiatorNum );





/**
 *
 * @Name:   haliSgpioGetGpRequiredBufSize()
 *
 * @Description: This function gets the size in bytes required
 *             to hold General Purpose Data for maximum number
 *             of devices.
 *
 * @param SgpioInitiatorNum HALI_SGPIO_INITIATOR_NUM_0 for
 *          interface 0, HALI_SGPIO_INITIATOR_NUM_1 for
 *          interface 1, up to HALI_SGPIO_INITIATOR_NUM_3.
 *
 * @return  #U32 BufferSize  Bytes to hold GP data for maximum
 *                      devices.
 *
 * @note     This is used to get buffer size required for input
 *           parameter passed into API function
 *           haliSgpioGetRcvdGeneralPurposeData().
 *
 *****************************************************************************/
U32 haliSgpioGetGpRequiredBufSize( HALI_SGPIO_INITIATOR_NUM SgpioInitiatorNum );



/**
 *
 * @Name:   haliSgpioGetVersion()
 *
 * @Description: This function gets the version number of SGPIO
 *             hardware.
 *
 * @param SgpioInitiatorNum HALI_SGPIO_INITIATOR_NUM_0 for
 *          interface 0, HALI_SGPIO_INITIATOR_NUM_1 for
 *          interface 1, up to HALI_SGPIO_INITIATOR_3.
 *
 * @return  #U32 Version  SGPIO Hardware version.
 *
 *****************************************************************************/
U32 haliSgpioGetVersion( HALI_SGPIO_INITIATOR_NUM SgpioInitiatorNum );


/**
 *
 * @Name:   haliSgpioGetSFF8485RegsCount()
 *
 * @Description: Get the available registers count for a selected SGPIO
 *               register bank.
 *
 * @param Reg   SGPIO Register bank.
 *
 * @return  Number of SGPIO registers available in selected SGPIO register bank.
 *
 *****************************************************************************/
U32 haliSgpioGetSFF8485RegsCount( HALI_SGPIO_SELECT Reg );


/**
 *
 * @Name:   haliSgpioGetSFF8485Regs()
 *
 * @Description: Read the selected SGPIO register type.  Refer
 *               to SFF8485 spec rev 0.7 regarding the SFF
 *               registers.
 *
 * @param RegType   The selected register type, either
 *                  GPIO_CONFIG, TRANSMIT, GP_TRANSMIT, RECEIVE,
 *                  or GP_RECEIVE
 *
 * @param RegisterIndex The starting register offset or index into the
 *                      registers to start reading.
 *
 * @param RegisterCount The number of registers to read.
 *
 * @param PtrSffData    A pointer to the buffer that this
 *                      function will fill out with data
 *                      requested.
 *
 * @param SgpioInitiatorNum HALI_SGPIO_INITIATOR_NUM_0 for
 *          interface 0, HALI_SGPIO_INITIATOR_NUM_1 for
 *          interface 1, up to HALI_SGPIO_INITIATOR_NUM_3.
 *
 * @retval #HALI_SGPIO_SUCCESS    Registers successfully read
 *
 * @retval #HALI_SGPIO_ERROR_INVALID_PARAMETER  One or more of the parameters
 *                        are invalid
 *
 * @note   Use haliSgpioGetSFF8485RegsCount() to know the max value of register
 *         count for a specific register bank.
 *
 *****************************************************************************/
HALI_SGPIO_STATUS haliSgpioGetSFF8485Regs( HALI_SGPIO_SELECT RegType,
                                           U32 RegisterIndex,
                                           U32 RegisterCount,
                                           PTR_HALI_SFF_REGS PtrSffData,
                                           HALI_SGPIO_INITIATOR_NUM SgpioInitiatorNum );


 /**
 *
 * @Name:   haliSgpioSetSFF8485Regs()
 *
 * @Description: Read the inputted SFF8485 data, convert it
 *               to values which can be written to the hardware
 *               registers which control SGPIO behavior. Write
 *               converted values to hardware registers. See
 *               SFF-8485 spec revision 0.7 for more details.
 *
 * @param Reg   The selected register bank, either TRANSMIT, GP_TRANSMIT,
 *              RECEIVE, GP_RECEIVE, or SGPIO_CONFIG
 *
 * @param RegisterIndex The starting register offset or index into the
 *                      registers of register bank selected by
 *                      variable Reg to write.
 *
 * @param RegisterCount The number of registers to write.
 *
 * @param PtrSffData    A pointer to the buffer populated by
 *                        the caller that this function uses to
 *                        set up the desired registers pointed to
 *                        by RegisterType, RegisterIndex, and
 *                        RegisterCount.
 *
 * @param SgpioInitiatorNum HALI_SGPIO_INITIATOR_NUM_0 for
 *          interface 0, HALI_SGPIO_INITIATOR_NUM_1 for interface
 *          1, up to HALI_SGPIO_INITIATOR_NUM_3.
 *
 * @retval #HALI_SGPIO_SUCCESS    Registers successfully written
 *
 * @retval #HALI_SGPIO_ERROR_INVALID_PARAMETER  One or more of the parameters
 *                        are invalid
 *
 * @note   Use haliSgpioGetSFF8485RegsCount() to know the max value of register
 *         count for a specific register bank.
 *
 *****************************************************************************/
HALI_SGPIO_STATUS haliSgpioSetSFF8485Regs( HALI_SGPIO_SELECT Reg,
                                           U32 RegisterIndex,
                                           U32 RegisterCount,
                                           PTR_HALI_SFF_REGS PtrSffData,
                                           HALI_SGPIO_INITIATOR_NUM SgpioInitiatorNum );


/**
 * @Name: haliSgpioReadBitOrderSelect()
 *
 * @Description: Read  SGPIO  Bit  Order Select register. SGPIO Bit Order Select
 *               Registers  indicate  how the position of each ports information
 *               is  organized  into  the Serial Bit Stream. This allows the phy
 *               number  to be decoupled from the Drive number. Each port can be
 *               repositioned  to  be  output  in any triplet
 *               position of the Serial Data  Output stream. The
 *               output of these registers is used to select the
 *               device data mux in the GenericSio module. The
 *               valid values in each 8 bit field range from
 *               0x00 to 0xBF (i.e. decimal 0 to 191).
 *
 * @param BitOrderSelectNumber SGPIO Bit Order Select Register number.
 *
 * @param SgpioInitiatorNum #HALI_SGPIO_INITIATOR_NUM_0 for
 *          interface 0, #HALI_SGPIO_INITIATOR_NUM_1 for
 *          interface 1, up to HALI_SGPIO_INITIATOR_NUM_3.
 *
 * @return #HALI_SGPIO_BIT_ORDER_SELECT_REGISTER Value read from the selected Bit
 *                                              Order Select register.
 *
 ******************************************************************************/
HALI_SGPIO_BIT_ORDER_SELECT_REGISTER haliSgpioReadBitOrderSelect(
                                        HALI_SGPIO_BIT_ORDER_SELECT_NUMBER BitOrderSelectNumber,
                                        HALI_SGPIO_INITIATOR_NUM SgpioInitiatorNum );


/**
 * @Name: haliSgpioWriteBitOrderSelect()
 *
 * @Description: Write  SGPIO  Bit Order Select register. SGPIO Bit Order Select
 *               Registers  indicate  how the position of each ports information
 *               is  organized  into  the Serial Bit Stream. This allows the phy
 *               number  to be decoupled from the Drive number. Each port can be
 *               repositioned  to  be  output  in any triplet
 *               position of the Serial Data  Output  stream.
 *               The output of these registers is used to select
 *               the device data mux in the GenericSio module.
 *               So the valid values in each 8 bit field range
 *               from 0x00 to 0xBF (i.e. decimal 0 to 191).
 *
 * @param BitOrderSelectNumber SGPIO Bit Order Select Register number.
 *
 * @param BitOrderSelect       SGPIO Bit Order Select Register value to write to
 *                             the selected register.
 *
 * @param SgpioInitiatorNum #HALI_SGPIO_INITIATOR_NUM_0 for
 *          interface 0, #HALI_SGPIO_INITIATOR_NUM_1 for
 *          interface 1, up to #HALI_SGPIO_INITIATOR_NUM_3.
 *
 *****************************************************************************/
void haliSgpioWriteBitOrderSelect( HALI_SGPIO_BIT_ORDER_SELECT_NUMBER   BitOrderSelectNumber,
                                   HALI_SGPIO_BIT_ORDER_SELECT_REGISTER BitOrderSelect,
                                   HALI_SGPIO_INITIATOR_NUM SgpioInitiatorNum );

/**
 * @Name: haliSgpioGetVendorSpecific()
 *
 * @Description: - Copy vendor specific 0 and vendor specific 1 information for
 *                 the selected SGPIO Initiator number to
 *                 PtrVendorSpec0 and PtrVendorSpec1.
 *
 * @param SgpioInitiatorNum HALI_SGPIO_INITIATOR_NUM_0 for
 *          interface 0, HALI_SGPIO_INITIATOR_NUM_1 for
 *          interface 1, up to HALI_SGPIO_INITIATOR_3.
 *
 * @param PtrVendorSpec0 Pointer to the data to collect vendor specific 0
 *          information
 *
 * @param PtrVendorSpec1 Pointer to the data to collect vendor specific 1
 *          information
 *
 * @retval #HALI_SGPIO_SUCCESS Vendor specific 0 & 1 information read successfully.
 *
 * @retval #HALI_SGPIO_ERROR_INVALID_PARAMETER One or more of the parameters
 *                        are invalid
 *
 *****************************************************************************/
HALI_SGPIO_STATUS haliSgpioGetVendorSpecific ( HALI_SGPIO_INITIATOR_NUM SgpioInitiatorNum,
        PTR_HALI_SGPIO_VENDOR_SPECIFIC_0 PtrVendorSpec0,
        PTR_HALI_SGPIO_VENDOR_SPECIFIC_1 PtrVendorSpec1);

/** @} */

#endif

