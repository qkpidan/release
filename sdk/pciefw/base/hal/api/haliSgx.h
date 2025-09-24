/***************************************************************************
 *                                                                         *
 *  (c) 2011-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  halisgx.h
 *          Title:  SGX Access Functions
 *     Programmer:  Charles Henry
 *  Creation Date:  July 20, 2011
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/29/19  VP    PEXSW-1204: Add Doxygen module description
 *  03/07/18  BP    SCGCQ01581493: Cleaned up formatting.
 *  04/10/17  JM    SCGCQ01204599: Change SGPIO Port to SGPIO Initiator.
 *  08/29/16  BP    SCGCQ01170352: Updated Doxygen for Atlas.
 *  12/02/15  JM    SCGCQ00952994: Correct description of count parameter in
 *                  sgxIstwiRead() function header.
 *  12/02/15  JM    SCGCQ00954692: Add support to SGX to use 4 SGPIO ports.
 *  12/02/15  JM    SCGCQ00954692: Initial version based from Cub source.
 *
 *
 * Description
 * ------------
 *  This file contains the SGX access functions for SilverFalls.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_SGX_H
#define _HALI_SGX_H

/** @addtogroup halisgx SGX Access Functions
 *
 * Defines the data structures and functions necessary to configure and access
 * the SilverFalls Initiator(s)
 *
 *  @{ */

/** Structure defined for 48 bit unsigned data type.*/
typedef struct _U48
{
    U32 DwordLow;   /**< Lower dword. */
    U16 WordHigh;   /**< Higher dword. */
    U16 Reserved;   /**< Reserved. */
}U48, *PU48;

/** Max Number of GPIO lines for each sgx device */
#define SGX_MAX_GPIO_CNT 64

/** Max device count for configuring istwi devices */
#define SGX_MAX_DEV_CNT 16

/** Timeout interval for ADC read in ticks */
#define SGX_TIMEOUT_INTERVAL 10

/** Flags used for each Istwi device.  Flag info will be
 *  displayed in CLI command.
 */
typedef struct _SGX_ISTWI_FLAGS
{
    /** If set, device is valid. */
    U32 DeviceValid : 1;

    /** Set if device was accessible */
    U32 IstwiAddrValid : 1;

    /** Set if device was completely configured */
    U32 DeviceConf : 1;

    /** Set if pin ownership was set properly */
    U32 PinOwnValid : 1;

    /** Set if channel was initalized */
    U32 ChannelInit : 1;

    /** Reserved. */
    U32 Reserved :27;

    /** Last istwi status for configuring device */
    HALI_ISTWI_STATUS Status :8;

    /** Device Istwi address */
    HALI_ISTWI_ADDRESS Addr;

    /** Device Istwi Channel */
    HALI_ISTWI_CHANNEL Channel :8;
}SGX_ISTWI_FLAGS, *PTR_SGX_ISTWI_FLAGS;


/** Structure used for reporting status of Istwi/Sgpio
 *  configuration for SGX devices.
 */
typedef struct _SGX_FLAG_ARRAY
{
    /** Flag for determining if SGX Istwi interface is valid. */
    U32 IstwiIntValid :1;

    /** Flag for determining if SGX SGPIO interfaces are valid.
     *  First bit is for SGPIO interface 0, and second bit is for
     *  SGPIO interface 1, third bit for SGPIO interface 2, and
     *  fourth bit for SGPIO interface 3.
                                                                 */
    U32 SgpioIntValid :4;

    /** Reserved. */
    U32 Reserved :27;
    /** Array of istwi devices. */
    SGX_ISTWI_FLAGS IstwiDevice[SGX_MAX_DEV_CNT];
}SGX_FLAG_ARRAY, *PTR_SGX_FLAG_ARRAY;

/** Number of pattern generators per SGX device. */
#define SGX_NUM_PATTERN_GENERATOR_REG  (0x08)

/* Defines for SIO configuration register selects */
#define SGX_SIO_MUX_DATA               (0x0)
#define SGX_SIO_MUX_DIREQOUT           (0x1)
#define SGX_SIO_MUX_INVERT             (0x2)
#define SGX_SIO_MUX_PUSHPULL           (0x3)
#define SGX_SIO_MUX_GPIOMODE           (0x4)
#define SGX_SIO_MUX_GPIODATA           (0x5)
#define SGX_SIO_MUX_SENSE_CONTROL1     (0x6)
#define SGX_SIO_MUX_SENSE_CLEAR        (0x7)
#define SGX_SIO_MUX_MASKED_SENSE       (0x8)
#define SGX_SIO_MUX_SENSE_CONTROL2     (0x9)
#define SGX_SIO_MUX_ISTWI_MESSAGE      (0xA)
#define SGX_SIO_MUX_ID_REVISION        (0xB)
#define SGX_SIO_MUX_CONTROL            (0xC)

/** Number of SGX SIO registers */
#define SGX_NUM_SIO_REG                (0xD)

/** Cycle counts for write SGPIO operations to an SGX device. */
#define SGX_SIO_WRITE_CNT              (0x03)
/** Cycle counts for read SGPIO operations to an SGX device. */
#define SGX_SIO_READ_CNT               (0x02)


/* Definitions for each SIO configuration register structure.
 * Each of these structures corresponds to a specific hardware
 * register in an SGX device.  The register index for each
 * structure is defined under SIO configuration register
 * selects.  All of these structures are for SGX hardware
 * registers.
 */

/** Structure for SIO LED triplet data. */
typedef struct _SGX_SIO_DATA
{
    U48 SioData;    /**< Pin map for SIO data. */
}SGX_SIO_DATA, *PTR_SGX_SIO_DATA;


/** Structure for SIO output.  Each bit represents the output
 *  mode of a GPIO pin( 1'b0 LED GPIO tri-stated, 1'b1 LED GPIO
 *  set to output mode).
 */
typedef struct _SGX_SIO_DIREQOUT
{
    U48 SioDirEqOut;    /**< Pin map for SIO output pins.*/
}SGX_SIO_DIREQOUT, *PTR_SGX_SIO_DIREQOUT;


/** Structure for SIO polarity inversion.  Setting any bit to
 *  "1" inverts the polarity of data driven on the associated
 *  GPIO pin when in the output mode.
 */
typedef struct _SGX_SIO_INVERT
{
    U48 SioInvert;  /**< Pin map for SIO pins to be inverted. */
}SGX_SIO_INVERT, *PTR_SGX_SIO_INVERT;

/** Structure for PushPull mode on associated GPIO pins. Setting
 *  any bit to "1" sets the GPIO pin to PushPull mode.
 */
typedef struct _SGX_SIO_PUSHPULL
{
    U48 SioPushPull;    /**< Pin map for push-pull mode on GPIO pins. */
}SGX_SIO_PUSHPULL, *PTR_SGX_SIO_PUSHPULL;

/** Structure for GPIO mode.  These bits select the data source
 *  of the associated GPIO pin on an SGX device.  A bit set to
 *  "0" will set its data source to SIO_LED_DATA register.  A
 *  bit set to "1" will set its data source to SIO_GPIO_DATA.
 */
typedef struct _SGX_SIO_GPIO_MODE
{
    U48 SioGpioMode;    /**< Pin map to select data source for GPIO pins. */
}SGX_SIO_GPIOMODE, *PTR_SGX_SIO_GPIO_MODE;

/** Structure for GPIO data.  Data in this register will be
 *  placed on the associated GPIO pin when the corresponding bit
 *  in the SIO_GpioMode register is set and the associated
 *  Istwi_Owned bit is cleared on an SGX device.
 */
typedef struct _SGX_SIO_GPIO_DATA
{
    U48 SioGpioData;    /**< Pin map for GPIO pins. */
}SGX_SIO_GPIO_DATA, *PTR_SGX_SIO_GPIO_DATA;

/** Union for Sense Control 1 data.  This structure contains
 *  an interleave of three 16-bit sense control fields. They
 *  configure the mode of operation for the SIO Sense pins on
 *  GPIO[63:48].
 */
typedef union _SGX_SIO_SENSE_CNTRL_1
{
    /** Struct for bitwise access. */
    struct
    {
        U32 Edge0 :1;       /**< Bit set for edge triggered interrupt on pin 0. */
        U32 Polarity0 :1;   /**< Bit set for rising edge interrupt on pin 0. */
        U32 Mask0 : 1;      /**< Bit set for masking interrupt on pin 0. */
        U32 Edge1 :1;       /**< Bit set for edge triggered interrupt on pin 1. */
        U32 Polarity1 :1;   /**< Bit set for rising edge interrupt on pin 1. */
        U32 Mask1 : 1;      /**< Bit set for masking interrupt on pin 1. */
        U32 Edge2 :1;       /**< Bit set for edge triggered interrupt on pin 2. */
        U32 Polarity2 :1;   /**< Bit set for rising edge interrupt on pin 2. */
        U32 Mask2 : 1;      /**< Bit set for masking interrupt on pin 2. */
        U32 Edge3 :1;       /**< Bit set for edge triggered interrupt on pin 3. */
        U32 Polarity3 :1;   /**< Bit set for rising edge interrupt on pin 3. */
        U32 Mask3 : 1;      /**< Bit set for masking interrupt on pin 3. */
        U32 Edge4 :1;       /**< Bit set for edge triggered interrupt on pin 4. */
        U32 Polarity4 :1;   /**< Bit set for rising edge interrupt on pin 4. */
        U32 Mask4 : 1;      /**< Bit set for masking interrupt on pin 4. */
        U32 Edge5 :1;       /**< Bit set for edge triggered interrupt on pin 5. */
        U32 Polarity5 :1;   /**< Bit set for rising edge interrupt on pin 5. */
        U32 Mask5 : 1;      /**< Bit set for masking interrupt on pin 5. */
        U32 Edge6 :1;       /**< Bit set for edge triggered interrupt on pin 6. */
        U32 Polarity6 :1;   /**< Bit set for rising edge interrupt on pin 6. */
        U32 Mask6 : 1;      /**< Bit set for masking interrupt on pin 6. */
        U32 Edge7 :1;       /**< Bit set for edge triggered interrupt on pin 7. */
        U32 Polarity7 :1;   /**< Bit set for rising edge interrupt on pin 7. */
        U32 Mask7 : 1;      /**< Bit set for masking interrupt on pin 7. */
        U32 Edge8 :1;       /**< Bit set for edge triggered interrupt on pin 8. */
        U32 Polarity8 :1;   /**< Bit set for rising edge interrupt on pin 8. */
        U32 Mask8 : 1;      /**< Bit set for masking interrupt on pin 8. */
        U32 Edge9 :1;       /**< Bit set for edge triggered interrupt on pin 9. */
        U32 Polarity9 :1;   /**< Bit set for rising edge interrupt on pin 9. */
        U32 Mask9 : 1;      /**< Bit set for masking interrupt on pin 9. */
        U32 Edge10 :1;      /**< Bit set for edge triggered interrupt on pin 10. */
        U32 Polarity10 :1;  /**< Bit set for rising edge interrupt on pin 10. */
        U32 Mask10 :1;      /**< Bit set for masking interrupt on pin 10. */
        U32 Edge11 :1;      /**< Bit set for edge triggered interrupt on pin 11. */
        U32 Polarity11 :1;  /**< Bit set for rising edge interrupt on pin 11. */
        U32 Mask11 : 1;     /**< Bit set for masking interrupt on pin 11. */
        U32 Edge12 :1;      /**< Bit set for edge triggered interrupt on pin 12. */
        U32 Polarity12 :1;  /**< Bit set for rising edge interrupt on pin 12. */
        U32 Mask12 : 1;     /**< Bit set for masking interrupt on pin 12. */
        U32 Edge13 :1;      /**< Bit set for edge triggered interrupt on pin 13. */
        U32 Polarity13 :1;  /**< Bit set for rising edge interrupt on pin 13. */
        U32 Mask13 : 1;     /**< Bit set for masking interrupt on pin 13. */
        U32 Edge14 :1;      /**< Bit set for edge triggered interrupt on pin 14. */
        U32 Polarity14 :1;  /**< Bit set for rising edge interrupt on pin 14. */
        U32 Mask14 : 1;     /**< Bit set for masking interrupt on pin 14. */
        U32 Edge15 :1;      /**< Bit set for edge triggered interrupt on pin 15. */
        U32 Polarity15 :1;  /**< Bit set for rising edge interrupt on pin 15. */
        U32 Mask15 :1;      /**< Bit set for masking interrupt on pin 15. */
        U32 Reserved : 16;
    } Bits;
    /** Qword access. */
    U64 QWord;
}SGX_SIO_SENSE_CNTRL_1, *PTR_SGX_SIO_SENSE_CNTRL_1;

/** Union of sense flag reset bits.  Writing a "1" clears
 *  the associated status bit.
 */
typedef union _SGX_SIO_SENSE_CLEAR
{
    /** Struct for bitwise access. */
    struct
    {
        U32 SioSenseClear :16;  /**< SIO sense clear. */
        U32 Reserved1 :16;      /**< Reserved. */
        U32 Reserved2;          /**< Reserved. */
    } Bits;
    /** Qword access. */
    U64 QWord;
}SGX_SIO_SENSE_CLEAR, *PTR_SGX_SIO_SENSE_CLEAR;

/** Union of an interleave of three 16-bit sense status
 *  fields.  This data is read only on an SGX device.
 */
typedef union _SGX_SIO_MASKED_SENSE
{
    /** Struct for bitwise access. */
    struct
    {
        U32 MaskedSense0 :1;    /**< Masked sense 0. */
        U32 MaskedChange0 :1;   /**< Masked change 0. */
        U32 LiveSense0 : 1;     /**< Live sense 0. */
        U32 MaskedSense1 :1;    /**< Masked sense 1. */
        U32 MaskedChange1 :1;   /**< Masked change 1. */
        U32 LiveSense1 : 1;     /**< Live sense 1. */
        U32 MaskedSense2 :1;    /**< Masked sense 2. */
        U32 MaskedChange2 :1;   /**< Masked change 2. */
        U32 LiveSense2 : 1;     /**< Live sense 2. */
        U32 MaskedSense3 :1;    /**< Masked sense 3. */
        U32 MaskedChange3 :1;   /**< Masked change 3. */
        U32 LiveSense3 : 1;     /**< Live sense 3. */
        U32 MaskedSense4 :1;    /**< Masked sense 4. */
        U32 MaskedChange4 :1;   /**< Masked change 4. */
        U32 LiveSense4 : 1;     /**< Live sense 4. */
        U32 MaskedSense5 :1;    /**< Masked sense 5. */
        U32 MaskedChange5 :1;   /**< Masked change 5. */
        U32 LiveSense5 : 1;     /**< Live sense 5. */
        U32 MaskedSense6 :1;    /**< Masked sense 6. */
        U32 MaskedChange6 :1;   /**< Masked change 6. */
        U32 LiveSense6 : 1;     /**< Live sense 6. */
        U32 MaskedSense7 :1;    /**< Masked sense 7. */
        U32 MaskedChange7 :1;   /**< Masked change 7. */
        U32 LiveSense7 : 1;     /**< Live sense 7. */
        U32 MaskedSense8 :1;    /**< Masked sense 8. */
        U32 MaskedChange8 :1;   /**< Masked change 8. */
        U32 LiveSense8 : 1;     /**< Live sense 8. */
        U32 MaskedSense9 :1;    /**< Masked sense 9. */
        U32 MaskedChange9 :1;   /**< Masked change 9. */
        U32 LiveSense9 : 1;     /**< Live sense 9. */
        U32 MaskedSense10 :1;   /**< Masked sense 10. */
        U32 MaskedChange10 :1;  /**< Masked change 10. */
        U32 LiveSense10 :1;     /**< Live sense 10. */
        U32 MaskedSense11 :1;   /**< Masked sense 11. */
        U32 MaskedChange11 :1;  /**< Masked change 11. */
        U32 LiveSense11 : 1;    /**< Live sense 11. */
        U32 MaskedSense12 :1;   /**< Masked sense 12. */
        U32 MaskedChange12 :1;  /**< Masked change 12. */
        U32 LiveSense12 : 1;    /**< Live sense 12. */
        U32 MaskedSense13 :1;   /**< Masked sense 13. */
        U32 MaskedChange13 :1;  /**< Masked change 13. */
        U32 LiveSense13 : 1;    /**< Live sense 13. */
        U32 MaskedSense14 :1;   /**< Masked sense 14. */
        U32 MaskedChange14 :1;  /**< Masked change 14. */
        U32 LiveSense14 :1;     /**< Live sense 14. */
        U32 MaskedSense15 :1;   /**< Masked sense 15. */
        U32 MaskedChange15 :1;  /**< Masked change 15. */
        U32 LiveSense15 : 1;    /**< Live sense 15. */
        U32 Reserved : 16;      /**< Reserved. */
    } Bits;
    /** Qword access. */
    U64 QWord;
}SGX_SIO_MASKED_SENSE, *PTR_SGX_SIO_MASKED_SENSE;

/** Structure of two interleaved 16-bit control fields.  They
 *  configure the masking of operation for SIO Sense pins on an
 *  SGX device.
 */
typedef union _SGX_CNTRL_2_TRIPLET
{
    /** Struct for bitwise access. */
    struct
    {
        U32 ChangeMask0 :1;              /**< Change Mask 0. */
        U32 SenseFilterEnable0 :1;       /**< Sense filter enabled 0. */
        U32 Reserved0 : 1;               /**< Reserved. */
        U32 ChangeMask1 :1;              /**< Change Mask 1. */
        U32 SenseFilterEnable1 :1;       /**< Sense filter enabled 1. */
        U32 Reserved1 : 1;               /**< Reserved. */
        U32 ChangeMask2 :1;              /**< Change Mask 2. */
        U32 SenseFilterEnable2 :1;       /**< Sense filter enabled 2. */
        U32 Reserved2 : 1;               /**< Reserved. */
        U32 ChangeMask3 :1;              /**< Change Mask 3. */
        U32 SenseFilterEnable3 :1;       /**< Sense filter enabled 3. */
        U32 Reserved3 : 1;               /**< Reserved. */
        U32 ChangeMask4 :1;              /**< Change Mask 4. */
        U32 SenseFilterEnable4 :1;       /**< Sense filter enabled 4. */
        U32 Reserved4 : 1;               /**< Reserved. */
        U32 ChangeMask5 :1;              /**< Change Mask 5. */
        U32 SenseFilterEnable5 :1;       /**< Sense filter enabled 5. */
        U32 Reserved5 : 1;               /**< Reserved. */
        U32 ChangeMask6 :1;              /**< Change Mask 6. */
        U32 SenseFilterEnable6 :1;       /**< Sense filter enabled 6. */
        U32 Reserved6 : 1;               /**< Reserved. */
        U32 ChangeMask7 :1;              /**< Change Mask 7. */
        U32 SenseFilterEnable7 :1;       /**< Sense filter enabled 7. */
        U32 Reserved7 : 1;               /**< Reserved. */
        U32 ChangeMask8 :1;              /**< Change Mask 8. */
        U32 SenseFilterEnable8 :1;       /**< Sense filter enabled 8. */
        U32 Reserved8 : 1;               /**< Reserved. */
        U32 ChangeMask9 :1;              /**< Change Mask 9. */
        U32 SenseFilterEnable9 :1;       /**< Sense filter enabled 9. */
        U32 Reserved9 : 1;               /**< Reserved. */
        U32 ChangeMask10 :1;             /**< Change Mask 10. */
        U32 SenseFilterEnable10 :1;      /**< Sense filter enabled 10. */
        U32 Reserved10 :1;               /**< Reserved. */
        U32 ChangeMask11 :1;             /**< Change Mask 11. */
        U32 SenseFilterEnable11 :1;      /**< Sense filter enabled 11. */
        U32 Reserved11 : 1;              /**< Reserved. */
        U32 ChangeMask12 :1;             /**< Change Mask 12. */
        U32 SenseFilterEnable12 :1;      /**< Sense filter enabled 12. */
        U32 Reserved12 : 1;              /**< Reserved. */
        U32 ChangeMask13 :1;             /**< Change Mask 13. */
        U32 SenseFilterEnable13 :1;      /**< Sense filter enabled 13. */
        U32 Reserved13 : 1;              /**< Reserved. */
        U32 ChangeMask14 :1;             /**< Change Mask 14. */
        U32 SenseFilterEnable14 :1;      /**< Sense filter enabled 14. */
        U32 Reserved14 :1;               /**< Reserved. */
        U32 ChangeMask15 :1;             /**< Change Mask 15. */
        U32 SenseFilterEnable15 :1;      /**< Sense filter enabled 15. */
        U32 Reserved15 : 1;              /**< Reserved. */
        U32 Reserved : 16;               /**< Reserved. */
    } Bits;
    /** Qword access. */
    U64 QWord;
}SGX_SIO_SENSE_CNTRL_2, *PTR_SGX_SIO_SENSE_CNTRL_2;

/** Structure for Messages between SIO and Istwi on the same*
 *  SGX device.
 */
typedef struct _SGX_SIO_MESSAGE
{
    U48 SioMessage;   /**< SIO message. */
}SGX_SIO_MESSAGE, *PTR_SGX_SIO_MESSAGE;

/** Structure for read only information for a single SGX
 *  device.
 */
typedef union _SGX_SIO_ID_REV
{
    /** Struct for bitwise access. */
    struct
    {
        /** Sub revision Number or Bits 3:0 of Istwi address if
         *  selected by Return Select[1:0]
         */
        U32 SubRev : 4;


        /** Base revision number or Bits 7:4 of Istwi address if
         *  selected by return select[1:0]
         */
        U32 BaseRev : 4;
        U32 DeviceId : 4;     /**< Device Id. */
        U32 Reserved1 : 20;   /**< Reserved. */
        U32 Reserved2;        /**< Reserved. */
    } Bits;
    /** Qword access. */
    U64 QWord;
}SGX_SIO_ID_REV, *PTR_SGX_SIO_ID_REV;

/** Union for POR maximum phy count, return data stream
 *  control, and sense data debounce filter.
 */
typedef union _SGX_SIO_CONTROL
{
    /** Struct for bitwise access. */
    struct
    {
        /** Specifies the continuous time filter value in ms.  A value*
         *  of zero indicates no filtering.
         */
        U32 SioSenseFilter :8;

        /** Indicates the number of supported Phys.
         *  2'h0 = All phys
         *  2'h1 = 4 phys
         *  2'h2 = 8 phys
         *  2'h3 = 12 phys
         */
        U32 PhyCount : 2;

        /** This field selects the desired SIO return data stream for
         *  Mux Code = 0.
         *  2'h0 = Live input data from each of the 48 LED drivers
         *  2'h1 = Sense data.
         *  2'h2 = Istwi to SIO message data.
         *  2'h3 = Return Istwi Address in bits 7:0 of SIO_ID_Revision.
         */
        U32 RetSelect : 2;
        U32 Reserved1 : 20;     /**< Reserved. */
        U32 Reserved2;          /**< Reserved. */
    } Bits;
    /** Qword access. */
    U64 QWord;
}SGX_SIO_CONTROL, *PTR_SGX_SIO_CONTROL;

/* Definitions for ISTWI configuration*/

/* ISTWI configuration register offsets*/
#define SGX_ISTWI_OWNED_OFFSET         (0x0000)
#define SGX_ISTWI_DIREQOUT_OFFSET      (0x0010)
#define SGX_ISTWI_INVERT_OFFSET        (0x0020)
#define SGX_ISTWI_PUSHPULL_OFFSET      (0x0030)
#define SGX_ISTWI_SENSEMASK_OFFSET     (0x0040)
#define SGX_ISTWI_SENSEPOL_OFFSET      (0x0050)
#define SGX_ISTWI_SENSEEDGE_OFFSET     (0x0060)
#define SGX_ISTWI_CHANGEMASK_OFFSET    (0x0070)
#define SGX_ISTWI_SENSEFILTER_OFFSET   (0x0080)
#define SGX_ISTWI_FILTERVAL_OFFSET     (0x0090)
#define SGX_ADC_CONTROL_OFFSET         (0x0091)
#define SGX_SIO_OWNED_OFFSET           (0x00A0)
#define SGX_ISTWI_GPIO_DATAOUT_OFFSET  (0x0100)
#define SGX_ISTWI_GPIO_DATAIN_OFFSET   (0x0110)
#define SGX_ISTWI_MASKED_SENSE_OFFSET  (0x0120)
#define SGX_ISTWI_MASKED_CHANGE_OFFSET (0x0130)
#define SGX_ISTWI_SENSE_CLEAR_OFFSET   (0x0140)
#define SGX_ISTWI_EVENT_OFFSET         (0x0150)
#define SGX_ISTWI_ISR_OFFSET           (0x0160)
#define SGX_ISTWI_SIO_MSG_OFFSET       (0x0170)
#define SGX_SIO_ISTWI_MSG_OFFSET       (0x0180)
#define SGX_ISTWI_ADC_DATA_OFFSET      (0x0190)
#define SGX_PAT_GEN_CFG_OFFSET         (0x0200)
#define SGX_ONE_SHOT_OFFSET            (0x0220)
#define SGX_PAT_SEL_OFFSET             (0x0300)
#define SGX_ISTWI_REV_OFFSET           (0x0400)
#define SGX_ISTWI_PHY_CNT_OFFSET       (0x0404)
#define SGX_ISTWI_SPLIT_CNT_OFFSET     (0x0405)


/* Definitions for ISTWI configuration registers.  All of these
 *  structures are for SGX hardware registers.
 */

/** Structure for Sense filter time.  Number of milliseconds the
 *  input must remain in the same state in order to pass the new
 *  state through to the detection logic.
 */
typedef struct _SGX_ISTWI_FILTERVAL
{
    U8 FilterValue; /**< Filter value. */
}SGX_ISTWI_FILTERVAL, *PTR_SGX_ISTWI_FILTERVAL;

/** Structure to Enable ADC, Start ADC, Enable ADC interrupt,
 *  and select ADC channel.
 */
typedef union _SGX_ADC_CONTROL
{
    /** Struct for bitwise access. */
    struct
    {
        U32 ChannelSel : 2; /**< Channel select. */
        U32 En : 1;         /**< Enable. */
        U32 Start : 1;      /**< Start. */
        U32 IntEn : 1;      /**< Interrupt enable. */
        U32 ConvDone : 1;   /**< Conversion done. */
        U32 Reserved : 26;  /**< Reserved. */
    } Bits;
    /**< Dword access. */
    U32 DWord;
}SGX_ADC_CONTROL, *PTR_SGX_ADC_CONTROL;

/** Sgx interrupt status register structure */
typedef union _SGX_ISTWI_ISR
{
    /** Struct for bitwise access. */
    struct
    {
        U8 SenseInt : 1 ;   /**< Sense interrupt. */
        U8 ChangeInt : 1 ;  /**< Change interrupt. */
        U8 ADC_Int : 1 ;    /**< ADC interrupt. */
        U8 Reserved : 5 ;   /**< Reserved. */
    } Bits;
    /** Bytewise access. */
    U8 Byte;
}SGX_ISTWI_ISR, *PTR_SGX_ISTWI_ISR;

/** Sgx Istwi to SIO message register structure */
typedef struct _SGX_ISTWI_SIO_MSG
{
    U48 ISTWISioMsg;    /**< Message to be sent from ISTWI to SIO. */
}SGX_ISTWI_SIO_MSG, *PTR_SGX_ISTWI_SIO_MSG;

/** Sgx SIO to Istwi message register structure */
typedef struct _SGX_SIO_ISTWI_MSG
{
    U48 SioISTWIMsg;    /**< Message to be sent from SIO to ISTWI. */
}SGX_SIO_ISTWI_MSG, *PTR_SGX_SIO_ISTWI_MSG;

/** Structure for ADC data.  This structure is used when reading
 *  adc data from an sgx device.
 */
typedef struct _SGX_ISTWI_ADC_DATA
{
    U8 ISTWIAdcData;    /**< ISTWI ADC data. */
}SGX_ISTWI_ADC_DATA, *PTR_SGX_ISTWI_ADC_DATA;

/** Structure for pattern generator configuration.  This
 *  structure is used to configure one pattern generator on an
 *  sgx device.
 */
typedef union _SGX_PAT_GEN_CONFIG
{
    /** Struct for bitwise access. */
    struct
    {
        U32 Pattern : 24 ;  /**< Pattern. */
        U32 Length : 5 ;    /**< Length. */
        U32 Rate : 3 ;      /**< Rate. */
    } Bits;
    /** Dword access. */
    U32 DWord;
}SGX_PAT_GEN_CONFIG, *PTR_SGX_PAT_GEN_CONFIG;

/** This structure is used when configuring one shot control on
 *  an sgx device
 */
typedef union _SGX_ONE_SHOT_CNTRL
{
    /** Struct for bitwise access. */
    struct
    {
        U32 WidthOn : 12 ;      /**< Width ON. */
        U32 Reserved1 : 4 ;     /**< Reserved. */
        U32 WidthOff : 12 ;     /**< Width OFF. */
        U32 Reserved2 :2 ;      /**< Reserved. */
        U32 OffTimeEn : 1 ;     /**< OFF time enable. */
        U32 RetriggerEn : 1 ;   /**< Retrigger enable. */
    } Bits;
    /** Dword access. */
    U32 DWord;
}SGX_ONE_SHOT_CNTRL, *PTR_SGX_ONE_SHOT_CNTRL;

/** This structure is used when configuring one pattern select
 *  register on an sgx device.
 */
typedef union SGX_PAT_SEL
{
    /** Struct for bitwise access. */
    struct
    {
        U8 PatSel : 4;      /**< Pattern select. */
        U8 Invert : 1;      /**< Invert. */
        U8 Reserved : 3;    /**< Reserved. */
    } Bits;
    /** Bytewise access. */
    U8 Byte;
}SGX_PAT_SEL, *PTR_SGX_PAT_SEL;

/** Structure used when reading revision information from an sgx
 *  device
 */
typedef union _SGX_ISTWI_REVISION
{
    /** Struct for bitwise access. */
    struct
    {
        U32 MinorRev : 4;       /**< Minor revision. */
        U32 MajorRev : 4;       /**< Major revision. */
        U32 DeviceId : 4;       /**< Device identifier. */
        U32 Reserved1 : 1;      /**< Reserved. */
        U32 TargetEn : 1;       /**< Target enable. */
        U32 TargetMode : 1;     /**< target mode. */
        U32 GrpEn : 1;          /**< group enable. */
        U32 PhyCount : 2;       /**< Phy count. */
        U32 Reserved2 : 14;     /**< Reserved. */
    } Bits;
    /** Dword access. */
    U32 DWord;
}SGX_ISTWI_REVISION, *PTR_SGX_ISTWI_REVISION;

/** Structure used when reading/writing sgx number of phys to
 *  process on an sgx device.
 */
typedef union _SGX_TARGET_PHY_CNT
{
    /** Struct for bitwise access. */
    struct
    {
        U8 NumPhys : 4;     /**< Number of phys. */
        U8 Reserved : 4;    /**< Reserved. */
    } Bits;
    /** Byte access. */
    U8 Byte;
}SGX_TARGET_PHY_CNT, *PTR_SGX_TARGET_PHY_CNT;

/** Structure used when reading/writing split count.
 *  This determines the number of devices to route to each SIO
 *  Master on SGX.
 */
typedef union _SGX_SPLIT_CNT
{
    /** Struct for bitwise access. */
    struct
    {
        U8 SplitCnt : 4;    /**< Split count. */
        U8 Reserved : 4;    /**< Reserved. */
    } Bits;
    /** Byte access. */
    U8 Byte;
}SGX_SPLIT_CNT, *PTR_SGX_SPLIT_CNT;

/** Structure for all 64 bit Sgx istwi registers */
typedef struct _SGX_ISTWI
{
    /** Union for bitwise or Qword wise access. */
    union _SGX_ISTWI_U
    {
        /** Struct for bitwise access. */
        struct _SGX_ISTWI_BITS
        {
            U32 Pin0 : 1;       /**< Pin 0. */
            U32 Pin1 : 1;       /**< Pin 1. */
            U32 Pin2 : 1;       /**< Pin 2. */
            U32 Pin3 : 1;       /**< Pin 3. */
            U32 Pin4 : 1;       /**< Pin 4. */
            U32 Pin5 : 1;       /**< Pin 5. */
            U32 Pin6 : 1;       /**< Pin 6. */
            U32 Pin7 : 1;       /**< Pin 7. */
            U32 Pin8 : 1;       /**< Pin 8. */
            U32 Pin9 : 1;       /**< Pin 9. */
            U32 Pin10 : 1;      /**< Pin 10. */
            U32 Pin11 : 1;      /**< Pin 11. */
            U32 Pin12 : 1;      /**< Pin 12. */
            U32 Pin13 : 1;      /**< Pin 13. */
            U32 Pin14 : 1;      /**< Pin 14. */
            U32 Pin15 : 1;      /**< Pin 15. */
            U32 Pin16 : 1;      /**< Pin 16. */
            U32 Pin17 : 1;      /**< Pin 17. */
            U32 Pin18 : 1;      /**< Pin 18. */
            U32 Pin19 : 1;      /**< Pin 19. */
            U32 Pin20 : 1;      /**< Pin 20. */
            U32 Pin21 : 1;      /**< Pin 21. */
            U32 Pin22 : 1;      /**< Pin 22. */
            U32 Pin23 : 1;      /**< Pin 23. */
            U32 Pin24 : 1;      /**< Pin 24. */
            U32 Pin25 : 1;      /**< Pin 25. */
            U32 Pin26 : 1;      /**< Pin 26. */
            U32 Pin27 : 1;      /**< Pin 27. */
            U32 Pin28 : 1;      /**< Pin 28. */
            U32 Pin29 : 1;      /**< Pin 29. */
            U32 Pin30 : 1;      /**< Pin 30. */
            U32 Pin31 : 1;      /**< Pin 31. */

            U32 Pin32 : 1;      /**< Pin 32. */
            U32 Pin33 : 1;      /**< Pin 33. */
            U32 Pin34 : 1;      /**< Pin 34. */
            U32 Pin35 : 1;      /**< Pin 35. */
            U32 Pin36 : 1;      /**< Pin 36. */
            U32 Pin37 : 1;      /**< Pin 37. */
            U32 Pin38 : 1;      /**< Pin 38. */
            U32 Pin39 : 1;      /**< Pin 39. */
            U32 Pin40 : 1;      /**< Pin 40. */
            U32 Pin41 : 1;      /**< Pin 41. */
            U32 Pin42 : 1;      /**< Pin 42. */
            U32 Pin43 : 1;      /**< Pin 43. */
            U32 Pin44 : 1;      /**< Pin 44. */
            U32 Pin45 : 1;      /**< Pin 45. */
            U32 Pin46 : 1;      /**< Pin 46. */
            U32 Pin47 : 1;      /**< Pin 47. */
            U32 Pin48 : 1;      /**< Pin 48. */
            U32 Pin49 : 1;      /**< Pin 49. */
            U32 Pin50 : 1;      /**< Pin 50. */
            U32 Pin51 : 1;      /**< Pin 51. */
            U32 Pin52 : 1;      /**< Pin 52. */
            U32 Pin53 : 1;      /**< Pin 53. */
            U32 Pin54 : 1;      /**< Pin 54. */
            U32 Pin55 : 1;      /**< Pin 55. */
            U32 Pin56 : 1;      /**< Pin 56. */
            U32 Pin57 : 1;      /**< Pin 57. */
            U32 Pin58 : 1;      /**< Pin 58. */
            U32 Pin59 : 1;      /**< Pin 59. */
            U32 Pin60 : 1;      /**< Pin 60. */
            U32 Pin61 : 1;      /**< Pin 61. */
            U32 Pin62 : 1;      /**< Pin 62. */
            U32 Pin63 : 1;      /**< Pin 63. */
        } Bits;

        /** Qword access. */
        U64 Register;
    }u;
}SGX_ISTWI, *PTR_SGX_ISTWI;

/** Structure for max sgpio write data */
typedef struct _SGX_SGPIO_DATA
{
    U32 SData[HALI_NUM_SGPIO_XMIT_RCV_DWORDS_USED];   /**< SGPIO write data. */
}SGX_SGPIO_DATA, *PTR_SGX_SGPIO_DATA;

/** Macro defines for SGX SGPIO Phy registers */
typedef U64 SGX_SGPIO_PHYREG;
typedef PU64 PTR_SGX_SGPIO_PHYREG;


/** Device specific sgpio register data */
typedef struct _SGX_SGPIO_DEVREG
{
    /** Number of phys */
    U32 NumPhys : 8;

    /** SGPIO interface */
    U32 InitiatorNum : 8;

    /** Reserved */
    U32 Reserved0 : 16;
    /** Reserved */
    U32 Reserved1;
    /** Out Direction */
    SGX_SGPIO_PHYREG DirEqOut;
    /** Invert */
    SGX_SGPIO_PHYREG Invert;
    /** Push pull */
    SGX_SGPIO_PHYREG PushPull;
    /** GPIO mode */
    SGX_SGPIO_PHYREG GpioMode;
    /** Sense control 1 */
    SGX_SGPIO_PHYREG SenseControl1;
    /** Sense control 2 */
    SGX_SGPIO_PHYREG SenseControl2;
    /** Control */
    SGX_SGPIO_PHYREG Control;
}SGX_SGPIO_DEVREG, *PTR_SGX_SGPIO_DEVREG;

/** Configuration page structure for SGX sgpio data */
typedef struct _SGX_SGPIO_CONFIG_PAGE
{
    /** Number of SGX devices to configure.  This should be the same
     *  as the number of SGPIO_DEVREG structures that exist in this
     *  configuration page.  This includes DEVREG structures for
     *  both SGPIO interfaces.
     */
    U32 NumDevices;

    /** Determines if firmware should initialize devices over
     *  SGPIO
     */
    BOOL SgxSgpioInit;

    /** List of SGX devices and its corresponding SGPIO cfg */
    SGX_SGPIO_DEVREG SgpioCfg[];
}SGX_SGPIO_CONFIG_PAGE, *PTR_SGX_SGPIO_CONFIG_PAGE;

/** Istwi target information for a sgx device */
typedef struct _SGX_ISTWI_TGT
{
    /** Address of Istwi target */
    HALI_ISTWI_ADDRESS Addr;
    /** channel of Istwi target */
    HALI_ISTWI_CHANNEL Channel :8;
    /** Reserved */
    U8 Reserved0;
    /** Reserved */
    U32 Reserved1;
}SGX_ISTWI_TGT, *PTR_SGX_ISTWI_TGT;


/* SGX Istwi configuration page structures */

/** Istwi configuration data for a single istwi target */
typedef struct _SGX_ISTWI_REG
{
    /** ISTWI target. */
    SGX_ISTWI_TGT IstwiTgt;

    /** Determines Istwi control over GPIO lines. */
    SGX_ISTWI IstwiOwned;
    /** ISTWI out direction. */
    SGX_ISTWI IstwiDirEqOut;
    /** ISTWI invert. */
    SGX_ISTWI IstwiInvert;
    /** ISTWI push pul. */
    SGX_ISTWI IstwiPushPull;
    /** ISTWI sense mask. */
    SGX_ISTWI IstwiSenseMask;
    /** ISTWI sense polarity. */
    SGX_ISTWI IstwiSensePolarity;
    /** ISTWI sense edge. */
    SGX_ISTWI IstwiSenseEdge;
    /** ISTWI change mask. */
    SGX_ISTWI IstwiChangeMask;
    /** ISTWI sense filter enable. */
    SGX_ISTWI IstwiSenseFilterEn;

    /** Determines SIO control over GPIO lines */
    SGX_ISTWI SioOwned;

    /** Configs for all pattern generators. */
    SGX_PAT_GEN_CONFIG PatGen[SGX_NUM_PATTERN_GENERATOR_REG];
    /** One shot control. */
    SGX_ONE_SHOT_CNTRL OneShotCtrl;

    /** ADC control. */
    SGX_ADC_CONTROL AdcControl;
    /** Pattern selection for each GPIO pin */
    SGX_PAT_SEL PatSel[SGX_MAX_GPIO_CNT];

    /** Target phy count. */
    SGX_TARGET_PHY_CNT TgtPhyCnt;
    /** Split count. */
    SGX_SPLIT_CNT SplitCnt;

    /** ISTWI filter value. */
    U8 IstwiFilterValue;
    /** Reserved. */
    U8 Reserved0;
    /** Reserved. */
    U32 Reserved1;
}SGX_ISTWI_REG, *PTR_SGX_ISTWI_REG;

/** SGX Istwi Configuration page structure  */
typedef struct _SGX_ISTWI_CONFIG_PAGE
{
    /** Number of configurable devices in this page */
    U8 NumDevices;

    /** Determines if firmware should initalize any devices over
     *  ISTWI
     */
    BOOL SgxIstwiInit;

    /** Array of Device configurations */
    SGX_ISTWI_REG IstwiCfg[];
}SGX_ISTWI_CONFIG_PAGE, *PTR_SGX_ISTWI_CONFIG_PAGE;

/** SGX api status enum */
typedef enum _SGX_RETURN_STATUS
{
    /** Returned if operation is successful. */
    SGX_OPERATION_SUCCESS = 0x00,

    /** Returned if a bad scan length was passed to the SGPIO
     *  master.
     */
    SGX_SGPIO_MASTER_ERROR_INSUFFICIENT_SCAN_LENGTH = 0x01,

    /** Returned if invalid number of istwi devices are detected. */
    SGX_ERROR_INVALID_NUM_OF_DEVICE = 0x02,

    /** Returned if invalid Register index in sgpio */
    SGX_ERROR_INVALID_REGISTER_INDEX = 0x03,

    /** Returned if a NULL input parameter into an sgx function
     *  was detected.
     */
    SGX_ERROR_NULL_INPUT_PARAMETER = 0x04,

    /** Returned if an invalid number of phys was detected.
     *  Number of phys for a device must be a multiple of 4.
     */
    SGX_ERROR_INVALID_PHY_NUM = 0x05,

    /** Returned if memory allocation failed. */
    SGX_ERROR_MEM_ALLOC = 0x06,

    /** Returned if an invalid paramater was detected. */
    SGX_ERROR_INVALID_PARAM = 0x07
}SGX_RETURN_STATUS;

/** SGX ADC return status */
typedef enum _SGX_ADC_RETURN_STATUS
{
    /** Returned if the ADC operation was successful */
    SGX_ADC_OPERATION_SUCCESS = 0x00,

    /** Returned if the ADC operation timed out */
    SGX_ADC_OPERATION_TIMEOUT = 0x01,

    /** Returned if ADC has not been enabled */
    SGX_ADC_NOT_ENABLED = 0x02,

    /** Returned if an Istwi error was detected during an ADC
     *  transaction
     */
    SGX_ADC_ISTWI_ERROR = 0x03
}SGX_ADC_RETURN_STATUS;

/** SGX shift rate selection */
typedef enum _SGX_SHIFT_RATE
{
    /** 0Hz Disabled */
    SGX_RATE_DISABLED = 0x0,

    /** 500mS per bit */
    SGX_RATE_2_HERTZ = 0x1,

    /** 250mS per bit */
    SGX_RATE_4_HERTZ = 0x2,

    /** 125 mS per bit */
    SGX_RATE_8_HERTZ = 0x3,

    /** 100mS per bit */
    SGX_RATE_10_HERTZ = 0x4,

    /** 50mS per bit */
    SGX_RATE_20_HERTZ = 0x5,

    /** 25mS per bit */
    SGX_RATE_40_HERTZ = 0x6,

    /** 40 nS per bit(25 MHZ) */
    SGX_RATE_TEST = 0x7
}SGX_SHIFT_RATE;

/** SGX pattern select enum.  This values are used to
 *  determine the pattern select value in each istwi pattern
 *  select register. */
typedef enum _SGX_PAT_SEL_ENUM
{
    /** Blink pattern from Istwi data register bit[n] */
    SGX_ISTWI_DATA = 0x00,
    /** Constant zero pattern. */
    SGX_CONST_ZERO = 0x01,
    /** Constant one pattern. */
    SGX_CONST_ONE = 0x02,
    /** One shot pulse. */
    SGX_ONESHOT_PULSE = 0x03,
    /** General pattern 0. */
    SGX_PAT_GEN_0 = 0x8,
    /** General pattern 1. */
    SGX_PAT_GEN_1 = 0x9,
    /** General pattern 2. */
    SGX_PAT_GEN_2 = 0xA,
    /** General pattern 3. */
    SGX_PAT_GEN_3 = 0xB,
    /** General pattern 4. */
    SGX_PAT_GEN_4 = 0xC,
    /** General pattern 5. */
    SGX_PAT_GEN_5 = 0xD,
    /** General pattern 6. */
    SGX_PAT_GEN_6 = 0xE,
    /** General pattern 7. */
    SGX_PAT_GEN_7 = 0xF,
}SGX_PAT_SEL_ENUM;

/** SGX device split count pattern select enum */
typedef enum _SGX_CNT_PAT_SEL
{
    /** All bits to SIO master 0 (pass through) */
    SGX_ALL_BITS = 0x0,

    /** 4 Phys per SIO master */
    SGX_4_PHYS = 0x1,

    /** 8 Phys per SIO master */
    SGX_8_PHYS = 0x2,

    /** 12 Phys per SIO master */
    SGX_12_PHYS = 0x3,

    /** 16 Phys per SIO master */
    SGX_16_PHYS = 0x4,

    /** 20 Phys per SIO master */
    SGX_20_PHYS = 0x5,

    /** 24 Phys per SIO master */
    SGX_24_PHYS = 0x6,

    /** 28 Phys per SIO master */
    SGX_28_PHYS = 0x7,

    /** 32 Phys per SIO master */
    SGX_32_PHYS = 0x8,

    /** 36 Phys per SIO master */
    SGX_36_PHYS = 0x9,

    /** 40 Phys per SIO master */
    SGX_40_PHYS = 0xA,

    /** 44 Phys per SIO master */
    SGX_44_PHYS = 0xB,

    /** 48 Phys per SIO master */
    SGX_48_PHYS = 0xC,

    /** 52 Phys per SIO master */
    SGX_52_PHYS = 0xD,

    /** 56 Phys per SIO master */
    SGX_56_PHYS = 0xE,

    /** 60 Phys per SIO master */
    SGX_60_PHYS = 0xF,
}SGX_CNT_PAT_SEL;

/** SGX target phy count enum determines number of sgpio phy
 *  data to be consumed by each device before forwarding the
 *  sgpio stream */
typedef enum _SGX_NUM_PHYS
{
    SGX_TGT_ALL_PHYS = 0x0,     /**< All phys. */
    SGX_TGT_4_PHYS = 0x4,       /**< 4 phys. */
    SGX_TGT_8_PHYS = 0x8,       /**< 8 phys. */
    SGX_TGT_12_PHYS = 0xC,      /**< 12 phys. */
}SGX_NUM_PHYS;

/** SGX phy count */
typedef enum _SGX_PHY_COUNT
{
    SGX_8_PHY_CNT = 0x0,    /**< 8 phy count. */
    SGX_16_PHY_CNT = 0x1,   /**< 16 phy count. */
    SGX_32_PHY_CNT = 0x2,   /**< 32 phy count. */
    SGX_64_PHY_CNT = 0x3,   /**< 64 phy count. */
}SGX_PHY_COUNT;

/**
 * @Name: sgxInit()
 *
 * @Description: This function initializes attached SGX devices.
 *             The function will read in the SGX config pages,
 *             validate the config data, and configure each SGX
 *             device in the config data.
 *
 *****************************************************************************/
void sgxInit( void );

/**
 * @Name: sgxGetCfgData()
 *
 * @Description: This function will populate the provided
 *             parameters with a valid pointer to the Sgx flag
 *             data.
 *
 * @return PTR_SGX_FLAG_ARRAY - Pointer to the global sgx flag
 *         data.
 *****************************************************************************/
PTR_SGX_FLAG_ARRAY sgxGetCfgData( void );

/**
 * @Name: sgxInitSgpio()
 *
 * @Description: This function initializes LSI SGPIO target
 *             devices attached to the switch using the SGPIO
 *             interface. This function will send SGPIO data for
 *             each SGX register defined in the SGX SGPIO
 *             configuration page.
 *
 * @param PtrSgpioData - Pointer to the SGPIO reg data from the
 *                     config page.
 *
 * @param NumDevices - Number of devices in configuration page.
 *
 * @param InitiatorNum - SGPIO Initiator to send SGX request.
 *                See enum HALI_SGPIO_INITIATOR_NUM for valid
 *                values.
 *
 * @return #SGX_RETURN_STATUS
 *****************************************************************************/
SGX_RETURN_STATUS sgxInitSgpio( PTR_SGX_SGPIO_DEVREG PtrSgpioData,
                                U8 NumDevices, HALI_SGPIO_INITIATOR_NUM InitiatorNum );

/**
 * @Name: sgxSgpioWrite()
 *
 * @Description: This function shall write the SGPIO stream and
 *             configuration to the general purpose transmit
 *             registers.
 *
 * @param Register - Sload value that will be transmitted.
 *
 * @param NumPhys - Number of phys to transmit
 *
 * @param InitiatorNum - SGPIO Initiator to send SGX request.
 *                See enum HALI_SGPIO_INITIATOR_NUM for valid
 *                values.
 *
 * @param PtrStreamData - Pointer to the SGX data that will be
 *                      written to the general purpose transmit
 *                      registers.
 *
 * @return #HALI_SGPIO_STATUS
 *
 * @note - Can only be called in thread context.
 *****************************************************************************/
HALI_SGPIO_STATUS sgxSgpioWrite( U8 Register, U32 NumPhys, HALI_SGPIO_INITIATOR_NUM InitiatorNum,
                                 PTR_SGX_SGPIO_DATA PtrStreamData );

/**
 * @Name: sgxBuildSgpioStream()
 *
 * @Description: Builds sgpio stream from the SGPIO config page
 *
 * @param NumDevices - Number of SGX devices in the
 *                   configuration page.
 *
 * @param PtrRegData - Pointer to the first register data in the
 *                   first device of the SGX SGPIO config page.
 *
 * @param PtrDevData - Pointer to the first Device data in the
 *                   SGX SGPIO config page.
 *
 * @param InitiatorNum - SGPIO Initiator that determines which
 *                SGX device data to extract from configuration
 *                data when creating the SGPIO stream. See enum
 *                HALI_SGPIO_INITIATOR_NUM for valid values.
 *
 * @param PtrSgpioData - Pointer to the Sgpio stream.
 *
 * @return #U8 TotalPhys - Total number of phys found in
 *         configuration page.
 *
 * @note - TotalPhys shall be 0 in case of input parameter errors.
 *****************************************************************************/
U8 sgxBuildSgpioStream( U8 NumDevices, PTR_SGX_SGPIO_PHYREG PtrRegData,
                        PTR_SGX_SGPIO_DEVREG PtrDevData,
                        HALI_SGPIO_INITIATOR_NUM InitiatorNum,
                        PTR_SGX_SGPIO_DATA PtrSgpioData );

/**
 * @Name: sgxSgpioRead()
 *
 * @Description: This function shall read the general purpose
 *             receive registers in order to read data from SGX
 *             devices.
 *
 * @param Register - Sload value that will be transmitted.
 *
 * @param NumPhys - Number of phys to read data for in the sgpio
 *                stream.  The number of bits read equals
 *                NumPhys * 3.
 *
 * @param InitiatorNum - SGPIO Initiator to send SGX request.
 *                See enum #HALI_SGPIO_INITIATOR_NUM for valid
 *                values.
 *
 * @param PtrStreamData - Pointer to the read buffer that this
 *                      function will populate from the general
 *                      purpose receive registers.
 *
 * @return #HALI_SGPIO_STATUS
 *
 * @note - Can only be called in thread context.
 *****************************************************************************/
HALI_SGPIO_STATUS sgxSgpioRead( U8 Register, U32 NumPhys, HALI_SGPIO_INITIATOR_NUM InitiatorNum,
                                PTR_SGX_SGPIO_DATA PtrStreamData );

/**
 * @Name: sgxInitIstwi()
 *
 * @Description: This function initializes SGXs devices attached
 *             over the ISTWI interface. This
 *             function will send ISTWI data for each ISTWI
 *             register defined in the silverfalls ISTWI
 *             configuration page.
 *
 * @param PtrIstwiData - Pointer to the Istwi register data from
 *                     the config page.
 *
 * @param NumDevices - Number of devices to be configured
 *                       over ISTWI.
 *
 * @return #SGX_RETURN_STATUS
 *
 * @note - The caller of this function is responsible for
 *         verifying NumDevices is less than SGX_MAX_DEV_CNT.
 *****************************************************************************/
SGX_RETURN_STATUS sgxInitIstwi( PTR_SGX_ISTWI_REG PtrIstwiData, U8 NumDevices );

/**
 * @Name: sgxIstwiRegConfig()
 *
 * @Description: This function shall configure all registers for
 *             a single SGX device over Istwi.  It will also
 *             verify correct control between SGPIO and Istwi
 *             register configuration.
 *
 * @param PtrIstwiRegData - Pointer to the register data for one
 *                      SGX device.
 *
 * @param DeviceIndex - Index of istwi device being configured.
 *
 * @return #HALI_ISTWI_STATUS - Last istwi return status during
 *         Istwi target register configuration.
 *****************************************************************************/
HALI_ISTWI_STATUS sgxIstwiRegConfig( PTR_SGX_ISTWI_REG PtrIstwiRegData,
                                     U8 DeviceIndex );

/**
 * @Name: sgxADCConfigure();
 *
 * @Description: This function shall Write to the ADC control
 *             register in order to select an ADC channel,
 *             enable ADC, or start an ADC conversion cycle.
 *
 * @param ADCCntrl - ADC control register to be written directly
 *                 to a SGX device.
 *
 * @param Channel - Istwi Channel of SGX target.
 *
 * @param Address - Istwi Address of SGX target.
 *
 * @return #HALI_ISTWI_STATUS - Istwi return status used to
 *         determine success of Istwi write.
 *****************************************************************************/
HALI_ISTWI_STATUS sgxADCConfigure( SGX_ADC_CONTROL ADCCntrl,
                                   HALI_ISTWI_CHANNEL Channel, HALI_ISTWI_ADDRESS Address );

/**
 * @Name: sgxADCRead();
 *
 * @Description: This function shall return the converted ADC
 *             data, and wait for a user defined period for the
 *             ADC conversion cycle to complete.
 *
 * @param Channel - Istwi Channel of SGX target.
 *
 * @param Address - Istwi address of SGX target.
 *
 * @param TimeOut - Length of time in ticks to wait for the
 *                ADC_Conv Done bit to be set in the ADC Control
 *                Register.
 *
 * @param PtrADCData - Pointer to the ADC register that will be
 *                   populated by this function.
 *
 * @return #SGX_ADC_RETURN_STATUS - Status for ADC read.
 *
 * @note - Can only be called in thread context.
 *****************************************************************************/
SGX_ADC_RETURN_STATUS sgxADCRead( HALI_ISTWI_CHANNEL Channel, HALI_ISTWI_ADDRESS Address,
                                  U8 TimeOut, PTR_SGX_ISTWI_ADC_DATA PtrADCData );

/**
 * @Name: sgxIstwiWrite();
 *
 * @Description: This function shall write data to a SGX Istwi
 *             target to a specific SGX device offset.
 *
 * @param Address - Istwi Address for a SGX target.
 *
 * @param Channel - Istwi Channel of the SGX target.
 *
 * @param PtrWriteData - Pointer to buffer that will be written
 *                     to the target.  This data will be copied
 *                     into the third byte of a local buffer.
 *                     The first two bytes in the local buffer
 *                     are used for the register offset.
 *
 * @param Count - Number of bytes to be written to the target.
 *              This does not include the 2 bytes for the
 *              Register Offset at the start of the istwi data
 *              that will be written.  Because of this the Count
 *              max will be SGX_ISTWI_MAX_BUF_SIZE - 2.
 *
 * @param Offset - Register offset to start writing data to.
 *
 * @return #HALI_ISTWI_STATUS Istwi return status used to
 *         determine success of device configuration.
 *****************************************************************************/
HALI_ISTWI_STATUS sgxIstwiWrite( HALI_ISTWI_ADDRESS Address, HALI_ISTWI_CHANNEL Channel,
                                 PU8 PtrWriteData, U32 Count, U16 Offset );

/**
 * @Name: sgxIstwiRead();
 *
 * @Description: This function shall read data from a SGX Istwi
 *             target.
 *
 * @param Address - Istwi Address for a SGX target.
 *
 * @param Channel - Istwi Channel of the SGX target.
 *
 * @param Count - Number of bytes to be read from the target.
 *
 * @param Offset - Register offset to start read data from.
 *
 * @param PtrReadData - Pointer that will be used to read data
 *                    into a buffer.
 *
 * @return #HALI_ISTWI_STATUS
 *****************************************************************************/
HALI_ISTWI_STATUS sgxIstwiRead( HALI_ISTWI_ADDRESS Address, HALI_ISTWI_CHANNEL Channel,
                                U32 Count, U16 Offset, PU8 PtrReadData );

/** @} */

#endif
