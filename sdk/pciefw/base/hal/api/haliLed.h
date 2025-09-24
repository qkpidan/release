/***************************************************************************
 *                                                                         *
 *  (c) 2008-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliLed.h
 *          Title:  Led Structure Definitions and Routines
 *     Programmer:  Jeff Mattson
 *  Creation Date:  August 10, 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  03/23/22  GH    DCSG01160943: doubled size of LedGpioMap (CID 229907)
 *  05/29/19  VP    PEXSW-1204: Add Doxygen module description
 *  01/15/19  VP    PEXSW-603: Fix typo.
 *  02/06/18  BP    SCGCQ00997156: Updated HALI_LED_PATTERN_IDS comment.
 *  03/21/17  JM    SCGCQ01204599: Updated LED definitions and
 *                  haliLedInit() to handle new LED config page format.
 *  02/09/17  JM    SCGCQ01274377: Remove InFrame Mux defines.
 *  04/28/16  JM    SCGCQ01070023: Support for LED Config page update.
 *  04/19/16  BP    SCGCQ01051249: Cleaned up Doxygen tags.
 *  04/15/16  JM    SCGCQ02926758: Added define HALI_INFRAME_MUX_UNASSIGNED
 *                  to support Inframe Mux register configuration.
 *  03/28/16  JM    SCGCQ01040107: Modify SGPIO config page to contain an
 *                  SGPIO block number and utilize single config page ID.
 *  09/10/15  BP    SCGCQ00903158: Moved HALI_GPIO_DIRECTION to haliGpio.h.
 *  08/11/15  JM    CGCQ00899994: Support for LED pattern generation on Dragon.
 *  08/10/15  JM    Initial version for Dragon based on Cub.
 *
 *
 * Description
 * ------------
 *  This file contains data structures for the Led module.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_LED_H
#define _HALI_LED_H


/** @addtogroup haliLed LED API
 *
 * This contains function prototypes and data types to interface with
 * LED module
 *
 *  @{ */

/*
 * HALI LED Data Structures and Definitions
 */

/* Global containing LED GPIO Callback List used by Generic Callback Handler */
extern HALI_LIST_CALLBACK_HEAD gLedGpioCallbacks;

/** LED API Status */
typedef enum _HALI_LED_STATUS
{
    HALI_LED_SUCCESS                 = 0,     /**< Operation successful. */
    HALI_LED_ERROR_FAILED            = 1,     /**< Operation failed. */
    HALI_LED_ERROR_BAD_ARG           = 2,     /**< Bad argument provided. */
    HALI_LED_ERROR_INVALID_PARAMETER = 3      /**< Invalid parameter passed */

} HALI_LED_STATUS;



/** There are 8 user customizable LED Blink Patterns which can be defined.
  * Configurable attributes are on/off pattern, pattern bit length, and
  * blink rate.
  */
typedef enum _HALI_LED_BLINK_PATTERN_NUM
{
    HALI_LED_BLINK_PATTERN_0 = 0,     /**< LED blink pattern 0. */
    HALI_LED_BLINK_PATTERN_1,         /**< LED blink pattern 1. */
    HALI_LED_BLINK_PATTERN_2,         /**< LED blink pattern 2. */
    HALI_LED_BLINK_PATTERN_3,         /**< LED blink pattern 3. */
    HALI_LED_BLINK_PATTERN_4,         /**< LED blink pattern 4. */
    HALI_LED_BLINK_PATTERN_5,         /**< LED blink pattern 5. */
    HALI_LED_BLINK_PATTERN_6,         /**< LED blink pattern 6. */
    HALI_LED_BLINK_PATTERN_7,         /**< LED blink pattern 7. */
    HALI_LED_BLINK_PATTERN_MAX        /* Not Used- All new entries go before this one */
} HALI_LED_BLINK_PATTERN_NUM;

/** Below are the blink speed options for user defined LED Blink
 *  Pattern.
 *
 *  NOTE: Rate(bit period) x Length must be divisible into 12
 *  seconds for proper blink synchronization with other Avago
 *  expanders or switches.
 */
typedef enum _HALI_LED_BLINK_RATE
{
    HALI_LED_RATE_2_BITS_PER_SEC = 0,    /**< 2 bits per second LED blink rate. */
    HALI_LED_RATE_4_BITS_PER_SEC,        /**< 4 bits per second LED blink rate. */
    HALI_LED_RATE_8_BITS_PER_SEC,        /**< 8 bits per second LED blink rate. */
    HALI_LED_RATE_16_BITS_PER_SEC,       /**< 16 bits per second LED blink rate. */
    HALI_LED_RATE_10_BITS_PER_SEC,       /**< 10 bits per second LED blink rate. */
    HALI_LED_RATE_20_BITS_PER_SEC,       /**< 20 bits per second LED blink rate. */
    HALI_LED_RATE_40_BITS_PER_SEC,       /**< 40 bits per second LED blink rate. */
    HALI_LED_RATE_TEST_MODE              /**< Runs at AiClk rate                 */
} HALI_LED_BLINK_RATE;

/** Pattern Bit Length options for user defined LED Blink
 *  Pattern. If Length = 20d then bits 0-19 will be sent before
 *  restarting with bit 0.
 *
 *  NOTE: Rate(bit period) x Length must be divisible into 12
 *  seconds for proper blink synchronization with other Avago
 *  expanders or switches.
 */
typedef enum _HALI_LED_BLINK_PATTERN_BIT_LENGTH
{
    HALI_LED_PATTERN_LEN_2_BITS  = 2,     /**< 2 bit pattern. */
    HALI_LED_PATTERN_LEN_3_BITS  = 3,     /**< 3 bit pattern. */
    HALI_LED_PATTERN_LEN_4_BITS  = 4,     /**< 4 bit pattern. */
    HALI_LED_PATTERN_LEN_6_BITS  = 6,     /**< 6 bit pattern. */
    HALI_LED_PATTERN_LEN_8_BITS  = 8,     /**< 8 bit pattern. */
    HALI_LED_PATTERN_LEN_12_BITS = 12,    /**< 12 bit pattern. */
    HALI_LED_PATTERN_LEN_24_BITS = 24     /**< 24 bit pattern. */
} HALI_LED_BLINK_PATTERN_BIT_LENGTH;

/** This structure defines one unique pattern. It has 3 fields.
 */
typedef union _HALI_LED_BLINK_PATTERN
{
    /** struct for bitwise access*/
    struct _HALI_LED_BLINK_PATTERN_BITS
    {
        /** Pattern to be transferred. Up to 24 bits representing on(1) and
          * off(0) blink sequence making up a pattern.
          */
        U32 BitPattern  :24;
        U32 Length      :5;     /**< Number of bits in pattern */
        U32 Rate        :3;     /**< Speed at which to transfer pattern in Bits/Second */
    }Bits;

    /** dword access*/
    U32     Dword;
} HALI_LED_BLINK_PATTERN, *PTR_HALI_LED_BLINK_PATTERN;

/** IDs of selectable Patterns used for any LED. */
typedef enum _HALI_LED_EXTERNAL_PATTERN_IDS
{
    /** LED is off  */
    HALI_LED_PATTERN_OFF,

    /** LED is on */
    HALI_LED_PATTERN_ON,

    /** LED displays pattern 0 configured by user via
     *  haliLedSetPatternId()
     */
    HALI_LED_USER_DEFINED_PATTERN_0,

    /** LED displays pattern 1 configured by user via
     *  haliLedSetPatternId()
     */
    HALI_LED_USER_DEFINED_PATTERN_1,

    /** LED displays pattern 2 configured by user via
     *  haliLedSetPatternId()
     */
    HALI_LED_USER_DEFINED_PATTERN_2,

    /** LED displays pattern 3 configured by user via
     *  haliLedSetPatternId()
     */
    HALI_LED_USER_DEFINED_PATTERN_3,

    /** LED displays pattern 4 configured by user via
     *  haliLedSetPatternId()
     */
    HALI_LED_USER_DEFINED_PATTERN_4,

    /** LED displays pattern 5 configured by user via
     *  haliLedSetPatternId()
     */
    HALI_LED_USER_DEFINED_PATTERN_5,

    /** LED displays pattern 6 configured by user via
     *  haliLedSetPatternId()
     */
    HALI_LED_USER_DEFINED_PATTERN_6,

    /** LED displays pattern 7 configured by user via
     *  haliLedSetPatternId()
     */
    HALI_LED_USER_DEFINED_PATTERN_7,


    /** LED is off when drive is powered off or not present. When
     *  processing a command it toggles to opposite state of what
     *  is being displayed when in idle state.
     */
    HALI_LED_ACTIVITY,

    /** Same as Activity except the activity is triggered on the
     *  trailing edge of InFrame.
     */
    HALI_LED_ACTIVITY_TRAILING_EDGE,

    /** LED will display pattern configured for same index in LED
     *  Group 1 instead of LED Group 0. This selection only valid
     *  when configuring Bank 0.
     */
    HALI_LED_EXT_DATA_BANK_1 = 0x11,

    /** LED will display pattern configured for same index in LED
     *  Group 2 instead of LED Group 0. This selection only valid
     *  when configuring Bank 0.
     */
    HALI_LED_EXT_DATA_BANK_2,

    /** LED will display unmodulated activity signal */
    HALI_LED_UNMODULATED_ACTIVITY


}HALI_LED_EXTERNAL_PATTERN_IDS, PTR_HALI_LED_EXTERNAL_PATTERN_IDS;

/* SFF Blink Rate Patterns are defined via preselected user
 *  configurable blink generators. There are 8 user
 *  configurable blink generators which are accessed via a
 *  zero relative index. Defaults for the indexes of blink
 *  generators used for SFF Blink Rate Patterns are defined
 *  below
 */

/* These 2 defines are a pair. If one changes then both need to change */
#define HALI_SFF_BLINK_RATE_A_PATTERN_GEN  HALI_LED_BLINK_PATTERN_6    /* zero relative */
#define HALI_SFF_BLINK_RATE_A_PATTERN_ID   HALI_LED_USER_DEFINED_PATTERN_6

/* These 2 defines are a pair. If one changes then both need to change */
#define HALI_SFF_BLINK_RATE_B_PATTERN_GEN  HALI_LED_BLINK_PATTERN_7    /* zero relative */
#define HALI_SFF_BLINK_RATE_B_PATTERN_ID   HALI_LED_USER_DEFINED_PATTERN_7

/**  LED blinking pattern Id. */
typedef struct _HALI_LED_PATTERN_IDS
{
    HALI_LED_EXTERNAL_PATTERN_IDS   ExtPattern;    /**< LED Blinking pattern ID. */
} HALI_LED_PATTERN_IDS, *PTR_HALI_LED_PATTERN_IDS;

/** Identifies which bank of LED's is being operated on when
 *  configuring LED patterns. There are three external banks
 *  which are used in conjunction with SGPIO SFF-8485 standard
 *  for activity, locate and error.
 */
typedef enum _HALI_LED_BANK
{
    HALI_LED_BANK_1_EXTERNAL,           /**< group one external ports. */
    HALI_LED_BANK_2_EXTERNAL,           /**< group two external ports. */
    HALI_LED_BANK_3_EXTERNAL,           /**< group three external ports. */
} HALI_LED_BANK;

/** Maximum LED indexes in one of the three LED banks in LED
 *  Control Block.
 */
#define HALI_LED_BANK_MAX_INDEXES       192


/******************************************************************************
 *
 *  LED Configuration Page definitions
 *
 ******************************************************************************/

/*
 * Please refer to Programmers manual for more details on config pages
 */

/** This structure configures a pattern and defines a range of
 *  ports within a LED bank. Individual ports within this range
 *  will be defined with the PortMasks in HALI_LED_PORT_GRP_CFG.
 */
typedef union _HALI_LED_PATTERN_AND_PORT_LOC
{
    /** struct for bitwise access*/
    struct _HALI_LED_PATTERN_AND_PORT_LOC_BITS
    {
        /** When enabled configures Pattern IDs for group */
        U32 PatternSelect         :5;

        /** Reserved  */
        U32 Reserved0             :1;

        /** When enabled and set inverts PatternSelect for group */
        U32 Invert                :1;

        /** Reserved. */
        U32 Reserved1             :9;

        /** Selects whether low numbered or high numbered 96 ports */
        U32 PortsHighLow          :1;

        /** Selects whether mask pertains to Bank 0,1, or 2. Value of
         *  3 is reserved.
         */
        U32 LedBank               :2;

        /* Reserved */
        U32 Reserved2             :13;
    }Bits;

    /** word access*/
    struct _HALI_LED_BANK_CFG_WORDS
    {
        U16 Low;        /**< Lower 16 bits. */
        U16 High;        /**< Higher 16 bits. */
    }Word;

    /** Bytewise access. */
    U8      Byte[4];

    /** Dword access. */
    U32     Dword;
} HALI_LED_PATTERN_AND_PORT_LOC, *PTR_HALI_LED_PATTERN_AND_PORT_LOC;


/** Describes a group of ports within a 96 port range in a LED
 *  bank which use the same LED pattern.
 */
typedef struct _HALI_LED_PORT_GRP_CFG
{
    U32       PortMaskLow;
    U32       PortMaskMid;
    U32       PortMaskHigh;
    HALI_LED_PATTERN_AND_PORT_LOC  PatternAndPort;
}HALI_LED_PORT_GRP_CFG, *PTR_HALI_LED_PORT_GRP_CFG;

/**
 * LED config page
 */
typedef struct _HALI_LED_CFG_PAGE
{
    /**
     *  Generic Blink Pattern Generators 0-7.
     *
     *  NOTE: Generator 7 is dedicated to SGPIO if SGPIO is enabled.
     */
    U32      GenericBlinkPattern[8];

    /** Force Off, Max On, Stretch Off, Stretch On settings */
    U32      ActivityModulation;

    /** Port and Bank which will map to one of the 64 GPIOs. Two
     *  definitions per dword.
     */
    U32      LedGpioMap[32];

    /** LED blink pattern for a group of ports on a particular
     *  LED bank. This can be repeated for different patterns
     *  required for a particular environment.
     *   */
    HALI_LED_PORT_GRP_CFG    LedPortGrpCfg[1];

} HALI_LED_CFG_PAGE, *PTR_HALI_LED_CFG_PAGE;



/*
 * hali LED Function Prototypes
 */


/**
 *
 * @Name:   haliLedGetPatternId()
 *
 * @Description: This function is used to get the LED Pattern
 *      ID currently in effect for an LED at an LED index within
 *      the LED Bank of registers.
 *
 * @param LedBank : External Port LED Bank 1 - 3.
 *
 * @param LedIndex : The index associated with the LED.
 *
 * @param PtrPatternId : Function returns current LED Pattern ID
 *                    for the LED associated with desired LED index
 *                    and external port LED bank.
 *
 * @param PtrInvertPattern : Function returns flag which tells
 *                        whether pattern is being inverted.
 *                        #TRUE indicates pattern is being
 *                        inverted. Inverting means that for
 *                        each bit a zero becomes a one and vice
 *                        versa.
 *
 * @retval #HALI_LED_SUCCESS : PatternId and Invert Pattern
 *         flag are valid.
 *
 * @retval #HALI_LED_ERROR_INVALID_PARAMETER : PatternId or
 *         Invert Pattern flag are invalid.
 *
 *****************************************************************************/
HALI_LED_STATUS haliLedGetPatternId( HALI_LED_BANK             LedBank,
                                     U32                       LedIndex,
                                     PTR_HALI_LED_PATTERN_IDS  PtrPatternId,
                                     BOOL                     *PtrInvertPattern );


/**
 *
 * @Name:   haliLedSetPatternId()
 *
 * @Description: This function is used to set the Led Pattern
 *      ID supplied by caller to be in effect for all indexes
 *      selected in LedMap.
 *
 * @param LedBank : External Port LED Bank 1 - 3.
 *
 * @param PtrLedMap : Each bit represents an LED index as
 *                  follows: 0 = No action, 1 = Configure
 *                  Pattern for all indexes in bitmap.
 *
 * @param PatternId : LED Pattern ID to configure for the LEDs
 *                 for the desired LED indexes and External Port
 *                 LED Bank.
 *
 * @param InvertPattern : Flag which tells whether pattern is
 *                        being inverted. #TRUE indicates pattern
 *                        is being inverted. Inverting means
 *                        that for each bit a zero becomes a one
 *                        and vice versa.
 *
 * @retval #HALI_LED_SUCCESS : PatternId and Invert Pattern flag
 *         were configured successfully.
 *
 * @retval #HALI_LED_ERROR_INVALID_PARAMETER : PatternId and
 *         Invert Pattern flag were not configured.
 *
 *****************************************************************************/
HALI_LED_STATUS haliLedSetPatternId( HALI_LED_BANK           LedBank,
                                     PTR_HALI_BITMAP         PtrLedMap,
                                     HALI_LED_PATTERN_IDS    PatternId,
                                     BOOL                    InvertPattern );


/**
 *
 * @Name:   haliLedGetUserDefinedBlinkPattern()
 *
 * @Description:    This function gets the LED Blink Pattern
 *                  Information from a choice of the eight
 *                  configurable Blink Patterns and returns it
 *                  in PatternInfo.
 *
 * @param PatternNum : Indicates which of the eight customizable
 *                  patterns for which it will get the information.
 *
 * @param PtrPatternInfo : Pointer to structure which gets
 *                  populated with Rate, Length, and Bit Pattern
 *                  fields for blink pattern chosen by
 *                  PatternNum.
 *
 *
 * @retval #HALI_LED_SUCCESS : PatternId and Invert Pattern flag
 *         were read successfully.
 *
 * @retval #HALI_LED_ERROR_INVALID_PARAMETER :
 *             PtrPatternInfo is invalid.
 *
 *****************************************************************************/
HALI_LED_STATUS haliLedGetUserDefinedBlinkPattern(
                                        HALI_LED_BLINK_PATTERN_NUM  PatternNum,
                                        PTR_HALI_LED_BLINK_PATTERN  PtrPatternInfo
                                        );


 /**
 *
 * @Name:   haliLedSetUserDefinedBlinkPattern()
 *
 * @Description:    This function sets up the LED Blink Pattern
 *                  defined in PatternInfo for the Blink Pattern
 *                  indicated by PatternNumber.
 *
 * @param PatternNum : Indicates which of the eight customizable
 *                  patterns for which it will set the information.
 *
 * @param PtrPatternInfo : Structure which contains Rate,
 *                  Length, and Bit Pattern fields populated by
 *                  caller. The values for the fields in this
 *                  structure are set from associated defined
 *                  enum types.
 *
 *
 * @retval #HALI_LED_SUCCESS : Hardware was set up with supplied
 *         Pattern.
 *
 * @retval #HALI_LED_ERROR_INVALID_PARAMETER :
 *             PtrPatternInfo is invalid.
 *
 *****************************************************************************/
HALI_LED_STATUS haliLedSetUserDefinedBlinkPattern(
                                        HALI_LED_BLINK_PATTERN_NUM  PatternNum,
                                        PTR_HALI_LED_BLINK_PATTERN  PtrPatternInfo
                                        );


/**
 *
 * @Name:   haliLedInit()
 *
 * @Description:    This function reads in Configuration Pages
 *             related to LED and SGPIO hardware blocks and from
 *             that information initializes the LED/SGPIO
 *             hardware registers.
 *
 * @param PtrLedCfg : Pointer to LED Config page.
 *
 * @param BufSize   : Buffer size of LED Config page.
 *
 * @retval #HALI_LED_SUCCESS : Hardware initialization
 *         successful.
 * @retval #HALI_LED_ERROR_INVALID_PARAMETER : Invalid parameter
 *         passed in.
 *
 *****************************************************************************/
HALI_LED_STATUS haliLedInit( PTR_HALI_LED_CFG_PAGE  PtrLedCfg, U32 BufSize );


/** @} */

#endif
