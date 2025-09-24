/***************************************************************************
 *                                                                         *
 *  (c) 2008-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliPost.h
 *          Title:  Power on self test.
 *     Programmer:  AM
 *  Creation Date:  April 27, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  06/17/24  KS        DCSG01685395: Add forced ecc test skip field to ecc test status
 *  11/17/22  KB        DCSG01363617: API updates for security code refactoring
 *  05/25/19  KF        PEXSW-1202: Add Doxygen descriptions
 *  06/07/16  KAM       SCGCQ01040605: Remove port layer code
 *  06/07/16  KAM       Initial version seeded from Cub
 *
 *
 * Description
 * ------------
 *  This file contains header for Power on self test.
 *
 *-----------------------------------------------------------------------------
 */

#if !defined _HALI_POST_H
#define _HALI_POST_H

/** @addtogroup haliPost POST API
 *
 *  Provides Data structures and APIs for Power On Self Test
 *
 *  @{
 * \par <b>INTRODUCTION TO POST </b>
 *
 * Firmware conducts Power On Self Test (POST) at start of day.
 * It tests internal & external memory, port buffers and peripherals.
 *
 * \par
 *
 * POST result is saved as a 32 bit mask.
 * Each bit in the mask represents a specific test result. If all
 * bits are clear (#HALI_POST_STATUS_SUCCESS) then POST passed.
 * The post status is obtained using haliPostStatusGet().
 */

/** Provides ECC error information to OEM callback */
typedef struct _HALI_ECC_ERROR_TEST_INFO
{
    /** ECC test results */
    HALI_ECC_BANK_ERR_DETAILS EccTestResults[ HALI_ECC_NUM_SLICES ];

    /** Forced ECC test results */
    HALI_ECC_BANK_ERR_DETAILS ForcedEccTestResults[ HALI_ECC_NUM_SLICES ];

} HALI_ECC_ERROR_TEST_INFO, *PTR_HALI_ECC_ERROR_TEST_INFO;


/** Informs failure of the internal memory self test and forced ECC error test */
typedef struct _HALI_ECC_ERROR_TEST_STATUS
{
    /**Union for dword or bitwise access.*/
    union
    {
        /**Struct for ECC error test status.*/
        struct
        {
            /** Status of single-bit error for Bank 0 */
            U32 SingleBitErrorBank0Status       : 1;

            /** Status of double-bit error for Bank 0 */
            U32 DoubleBitErrorBank0Status       : 1;

            /** Status of single-bit error for Bank 1 */
            U32 SingleBitErrorBank1Status       : 1;

            /** Status of double-bit error for Bank 1 */
            U32 DoubleBitErrorBank1Status       : 1;

            /** Status of forced single-bit error for Bank 0 */
            U32 ForcedSingleBitErrorBank0Status : 1;

            /** Status of forced double-bit error for Bank 0 */
            U32 ForcedDoubleBitErrorBank0Status : 1;

            /** Status of forced single-bit error for Bank 1 */
            U32 ForcedSingleBitErrorBank1Status : 1;

            /** Status of forced double-bit error for Bank 1 */
            U32 ForcedDoubleBitErrorBank1Status : 1;

            /** Reserved. */
            U32 Reserved                        : 23;

            /** Field to mark when ECC test is skipped **/
            U32 ForcedEccTestSkipped            : 1;
        } Bits;

        /** dword access to ECC error test status. */
        U32 Dword;
    } u;
} HALI_ECC_ERROR_TEST_STATUS, *PTR_HALI_ECC_ERROR_TEST_STATUS;

/** Indicates whether to run the forward loopback POST */
#define ENABLE_FORWARD_LOOPBACK_POST                    (0)
/** Mask for the phys to include in the forward loopback POST */
#define FORWARD_LOOPBACK_POST_PHYMASK                   (0x0000ffffffffffffULL)
/** Duration in milliseconds to run the forward loopback POST */
#define FORWARD_LOOPBACK_POST_DURATION                  (1000)
/** Pattern to use for the foward loopback POST */
#define FORWARD_LOOPBACK_POST_PATTERN                   HALI_PHYTEST_PATTERN_CJTPAT


/** Indicates internal memory self test success */
#define HALI_ECC_ERROR_TEST_SUCCESS                     (0x00000000)

/** Mask off status information from ECC test results*/
#define HALI_ECC_STATUS_MASK                            (0X7FFFFFFF)


/** POST success */
#define    HALI_POST_STATUS_SUCCESS                        (0)

/** Internal memory POST failed */
#define    HALI_POST_STATUS_FAILED_INTERNAL_MEMORY            (1)

/** External memory POST failed */
#define    HALI_POST_STATUS_FAILED_EXTERNAL_MEMORY            (1<<1)

/** SMART Serial POST failed */
#define    HALI_POST_STATUS_FAILED_SMART_SERIAL            (1<<2)

/** Watchdog Timer POST failed */
#define    HALI_POST_STATUS_FAILED_WATCHDOG                (1<<3)

/** Timer1 POST failed */
#define    HALI_POST_STATUS_FAILED_TIMER1                    (1<<4)

/** Timer2 POST failed */
#define    HALI_POST_STATUS_FAILED_TIMER2                    (1<<5)

/** Interrupt POST failed */
#define    HALI_POST_STATUS_FAILED_INTERRUPT                (1<<6)

/** PHY Loopback POST failed */
#define    HALI_POST_STATUS_FAILED_PHY_LOOPBACK            (1<<7)

/** ISTWI Channel 0 POST failed */
#define    HALI_POST_STATUS_FAILED_ISTWI_CHANNEL_0            (1<<8)

/** ISTWI Channel 1 POST failed */
#define    HALI_POST_STATUS_FAILED_ISTWI_CHANNEL_1            (1<<9)

/** ISTWI Channel 2 POST failed */
#define    HALI_POST_STATUS_FAILED_ISTWI_CHANNEL_2            (1<<10)

/** ISTWI Channel 3 POST failed */
#define    HALI_POST_STATUS_FAILED_ISTWI_CHANNEL_3         (1<<11)

/** ISTWI Channel 4 POST failed */
#define    HALI_POST_STATUS_FAILED_ISTWI_CHANNEL_4         (1<<12)

/** ISTWI Channel 5 POST failed */
#define    HALI_POST_STATUS_FAILED_ISTWI_CHANNEL_5         (1<<13)

/** ISTWI Channel 6 POST failed */
#define    HALI_POST_STATUS_FAILED_ISTWI_CHANNEL_6         (1<<14)

/** ISTWI Channel 7 POST failed */
#define    HALI_POST_STATUS_FAILED_ISTWI_CHANNEL_7         (1<<15)

/** ISTWI Channel 8 POST failed */
#define    HALI_POST_STATUS_FAILED_ISTWI_CHANNEL_8         (1<<16)

/** ISTWI Channel 9 POST failed */
#define    HALI_POST_STATUS_FAILED_ISTWI_CHANNEL_9         (1<<17)

/** ISTWI Channel 10 POST failed */
#define    HALI_POST_STATUS_FAILED_ISTWI_CHANNEL_10        (1<<18)

/** ISTWI Channel 11 POST failed */
#define    HALI_POST_STATUS_FAILED_ISTWI_CHANNEL_11        (1<<19)

/** True Random Number Generator POST failed */
#define    HALI_POST_STATUS_FAILED_TRNG                    (1<<20)

/** Timer3 POST failed */
#define    HALI_POST_STATUS_FAILED_TIMER3                  (1<<21)

/** Timer4 POST failed */
#define    HALI_POST_STATUS_FAILED_TIMER4                  (1<<22)

/** SXP buffers POST failed */
#define    HALI_POST_STATUS_FAILED_SXP                     (1<<23)

/** Forward loopback POST failed */
#define HALI_POST_STATUS_FAILED_FORWARD_LOOPBACK        (1<<24)

/** Bits [0:24] are defined by SDK. Bits [25:31] are used by OEM defined POST */
#define HALI_POST_STATUS_OEM_DEFINED_BEGIN              (0x02000000)


/**
 * @Name: haliPostWatchdogTimer()
 *
 * @Description: Performs watchdog & timer test.
 *
 *
 ******************************************************************************/
void haliPostWatchdogTimer( void );


/**
 * @Name: haliPostInterrupt()
 *
 * @Description: This function is the Power On Self Test for the Interrupt registers.
 *
 *
 ******************************************************************************/
void haliPostInterrupt( void );


/**
 * @Name: haliPostSmartSerial()
 *
 * @Description: This function is the Power On Self Test for the Smart Serial.
 *
 * @note It  is  important that this function is only called when UART is quiet
 *       and printing has completed. This function flushes the UART buffers and
 *       could cause any pending data to be lost.
 *
 *
 ******************************************************************************/
void haliPostSmartSerial( void );


/**
 * @Name: haliPostPhyEWrapTest()
 *
 * @Description: Performs Phy ewrap test on all Phys available.
 *
 *
 ******************************************************************************/
void haliPostPhyEWrapTest( void );


/**
 * @Name: haliPostIstwiTest()
 *
 * @Description: Funtion for I2C post test.
 *
 *
 ******************************************************************************/
void haliPostIstwiTest( void );


/**
 * @Name: haliPostEcc()
 *
 * @Description: Internal memory test is performed by loader and the results are
 *               available  in  boot info which is passed by loader to firmware.
 *               The  tests  include   memory  read-write tests and forced error
 *               injection  tests.  The  test results available in boot info are
 *               analyzed in this API.
 *
 * @param PtrBootInfoParams   Pointer to boot information structure.
 * @param PtrEccErrorTestInfo Pointer  to  internal memory test error structure
 *                            which is populated using information available in
 *                            'PtrBootInfoParams'.
 *
 *
 ******************************************************************************/
HALI_ECC_ERROR_TEST_STATUS haliPostEcc( PTR_HALI_INIT_BOOT_INFO PtrBootInfoParams,
                                        PTR_HALI_ECC_ERROR_TEST_INFO PtrEccErrorTestInfo );


/**
 * @Name: haliPostStatusSet()
 *
 * @Description: Set POST status.
 *
 * @param PostStatus POST status.
 *
 *
 ******************************************************************************/
void haliPostStatusSet( U32 PostStatus );


/**
 * @Name: haliPostStatusGet()
 *
 * @Description: Get POST Status.
 *
 * @return #U32 POST status
 *
 *
 ******************************************************************************/
U32 haliPostStatusGet( void );

/**
 * @Name: haliPostForwardLoopback()
 *
 * @Description: Performs forward loopback POST.
 *
 * @note Any errors detected during the forward loopback test will be
 *       considered a failure.
 *
 ******************************************************************************/
void haliPostForwardLoopback( void );

/** @} */

#endif

