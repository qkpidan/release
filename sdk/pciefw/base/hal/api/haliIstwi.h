/***************************************************************************
 *                                                                         *
 *  (c) 2008-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliIstwi.h
 *          Title:  ISTWI common data types for master and slave
 *     Programmer:  Keven Mocklin
 *  Creation Date:  February 23, 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  02/10/22  KB    DCSG01130840: Handle unsupported I2C speed
 *  12/23/21  KB    DCSG01091398: Port DCSG00242592
 *                  Added new status codes in HALI_ISTWI_STATUS.
 *  12/14/21  KB    DCSG01096604: Added comments about PCLK frequency
 *  12/07/21  KB    DCSG01091407: Port DCSG01020241- Defined new return
 *                  status HALI_ISTWI_SLAVE_SEND_TERMINATED.
 *  11/29/21  KB    DCSG01083012: Port DCSG00112595- Added new status codes
 *                  in HALI_ISTWI_STATUS.
 *  09/06/21  KB    DCSG00948052: Add SMBus support
 *  09/12/19  VP    PEXSW-1410: Modify I2C clock register for 100Khz speed
 *  05/30/19  VP    PEXSW-1204: Add Doxygen module description
 *  03/27/19  VP    PEXSW-972: Define a maximum enumeration constant so
 *                  to avoid hard-coding the last ISTWI channel.
 *  11/16/17  JM    SCGCQ01499052: Remove support for I2C DMA feature.
 *  01/24/17  JM    SCGCQ01214234: Updated HALI_CFG_PAGE_DEF_CHANNELS to
 *                  reflect a max of 8 Istwi channels. Added
 *                  HALI_CFG_PAGE_DEF_DMAMODE and defined to off.
 *  05/09/16  JM    SCGCQ01040596: Enable ISTWI code
 *  06/29/15  JTC   SCGCQ00879345: Add unsupported request ISTWI status
 *  06/25/15  JTC   SCGCQ00874066: Add new fatal ISTWI error statuses and
 *                  number of channels
 *  02/23/15  KAM   Initial version.
 *
 * Description
 * ------------
 *  This file contains the data types common to ISTWI master and slave.
 *
 *-------------------------------------------------------------------------
 */

#if !defined _HALI_ISTWI_H_
#define _HALI_ISTWI_H_

/* We have 200MHz PCLK, so clock period is 5ns */
#define PCLK_FREQUENCY                             200000000
#define PCLK_PERIOD_IN_NANOSECOND            5

/* SMBus spec defines max tLOW:SEXT to be 25ms. 25ms = 25,000 us */
#define SMBUS_MAX_TSEXT_TIMEOUT_MICROSECOND        25000

/* SMBus spec defines max tLOW:MEXT to be 10ms. 10ms = 10,000 us */
#define SMBUS_MAX_TMEXT_TIMEOUT_MICROSECOND        10000

/* For SMBus with 1Mhz, clock period = 1 us. So SCL high = 0.5us , SCL low = 0.5us
 * We should provide at least SCL low time to transmit 1 byte ( 8 bits)
 * 0.5*8 = 4
 */
#define SMBUS_MIN_TTIMEOUT_MICROSECOND             4

/* SMBus spec defines max tTIMEOUT to be 25ms. 25ms = 25,000 us */
#define SMBUS_MAX_TTIMEOUT_MICROSECOND            25000

/** @addtogroup haliIstwiCommon ISTWI Common data types
 *
 * Data type definitions common to both ISWTI master and slave
 *
 *  @{ */

#define HALI_ISTWI_MAX_NUMBER_OF_CHANNELS    (8)


/** Enumeration listing the ISTWI Channels.
 */
typedef enum _HALI_ISTWI_CHANNEL
{
    HALI_ISTWI_CHANNEL_0    = 0, /**< Channel 0 */
    HALI_ISTWI_CHANNEL_1,        /**< Channel 1 */
    HALI_ISTWI_CHANNEL_2,        /**< Channel 2 */
    HALI_ISTWI_CHANNEL_3,        /**< Channel 3 */
    HALI_ISTWI_CHANNEL_4,        /**< Channel 4 */
    HALI_ISTWI_CHANNEL_5,        /**< Channel 5 */
    HALI_ISTWI_CHANNEL_6,        /**< Channel 6 */
    HALI_ISTWI_CHANNEL_7,        /**< Channel 7 */
    HALI_ISTWI_CHANNEL_MAX,
} HALI_ISTWI_CHANNEL, *PTR_HALI_ISTWI_CHANNEL;


/** Data transfer rate modes.
 */
typedef enum _HALI_ISTWI_DATA_RATE_MODE
{
    HALI_ISTWI_STANDARD_MODE = 0, /**< Standard mode (100kbps) */
    HALI_ISTWI_FAST_MODE,         /**< Fast mode (400kbps)     */
    HALI_ISTWI_UNDEFINED_MODE,    /**< Any frequency except standard and fast mode */
} HALI_ISTWI_DATA_RATE_MODE, *PTR_HALI_ISTWI_DATA_RATE_MODE;

/** This structure is used to pass the ISTWI device address
 *  to the ISTWI functions.
 *
 *  In ISTWI master module, Addr1 is written to the hardware
 *  Master Address Register 1 and Addr2 is written to the
 *  hardware Master Address Register 2.
 *
 *  Addr1 contains the 7-bit address and direction bit for 7-bit
 *  addresses.
 *
 *  For 10-bit addresses, Addr1 bits 7-3 must contain the
 *  "magic" value 11110'b, bits 2-1 hold the upper 2 bits of a
 *  10-bit address, and bit 0 holds the direction bit.  Addr2
 *  hold the lower 8-bits of the 10-bit address.
 */
typedef struct _HALI_ISTWI_ADDRESS
{
    /**Union for bytewise or struct access.*/
    union _HALI_ISTWI_ADDRESS_ADDR1
    {
        /** Address Byte for 7 bit addresses, or MSB for 10 bit addresses. */
        struct _HALI_ISTWI_ADDRESS_ADDR1_BITS
        {
            U8 Direction               : 1;  /**< Direction bit. */
            U8 Address                 : 7;  /**< Address bits.
                                                  For 10 bit addressing,
                                                  bits 7-3 must contain 11110'b.
                                                  bits 2-1 hold the upper 2 bits
                                                  of a 10-bit address.
                                                  */
        } Bits;

        U8  Byte;       /**< Bytewise access. */

    } Addr1;

    /**Union for bytewise or struct access.*/
    union _HALI_ISTWI_ADDRESS_ADDR2
    {
        /** LSB for 10 bit address. */
        struct _HALI_ISTWI_ADDRESS_ADDR2_BITS
        {
            U8 Address                 : 8;  /**< Holds the lower 8-bits of the
                                                  10-bit address.
                                                  Should be 0 for 7-bit address*/
        } Bits;

        U8  Byte;               /**< Bytewise access. */

    } Addr2;

} HALI_ISTWI_ADDRESS, *PTR_HALI_ISTWI_ADDRESS;

/** ISTWI return status values
 */
typedef enum _HALI_ISTWI_STATUS
{
    HALI_ISTWI_STATUS_SUCCESS                       = 0x00,       /**< Successful status*/
    HALI_ISTWI_STATUS_PENDING                       = 0x01,       /**< ISTWI controller is executing command */
    HALI_ISTWI_ERROR_LOST_ARB                       = 0x02,       /**< ISTWI Bus Arbitration lost during transaction*/
    HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE          = 0x03,       /**< Channel is being
                                                                       used for another transaction */
    HALI_ISTWI_ERROR_HRDWR_COMM_FAILED              = 0x04,       /**< ISTWI controller did not complete transaction
                                                                       and the task waiting for completion timeout*/
    HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE       = 0x05,       /**< No slave device on the bus ACKed the address*/
    HALI_ISTWI_ERROR_NAK_RX_DURING_TX_PHASE         = 0x06,       /**< The slave device NAKed the data */
    HALI_ISTWI_ERROR_HW_TIMEOUT_OCCURED             = 0x07,       /**< SCL was low for long time with no data
                                                                       received from slave or Master did not write
                                                                       data into TX FIFO*/
    HALI_ISTWI_ERROR_ZERO_MASTER_TX_LEN             = 0x08,       /**< ISTWI write transaction with 0 data size*/
    HALI_ISTWI_ERROR_ILLEGAL_BUFFER_PTR             = 0x09,       /**< Input pointer to the API is illegal*/
    HALI_ISTWI_ERROR_ILLEGAL_BYTE_COUNT             = 0x0A,       /**< Illegal size specified from transaction*/
    HALI_ISTWI_ERROR_MEM_ALLOC_FAILURE              = 0x0B,       /**< Memory allocation failure. */
    HALI_ISTWI_ERROR_CHANNEL_NOT_RELEASED           = 0x0C,       /**< Channel protecting mutex could not be released*/
    HALI_ISTWI_ERROR_ILLEGAL_CHANNEL                = 0x0D,       /**< Invalid channel number passed as argument*/
    HALI_ISTWI_INCORRECT_OPERATING_MODE_SET         = 0x0E,       /**< The operating mode is set to MANUAL mode*/
    HALI_ISTWI_ERROR_ADDR_ALREADY_REGISTERED        = 0x0F,       /**< ISTWI slave address is already registered*/
    HALI_ISTWI_ERROR_ILLEGAL_SLAVE_ADDRESS          = 0x10,       /**< ISTWI slave address is invalid*/
    HALI_ISTWI_ERROR_READ_ACCESS_TIMEOUT_OCCURED    = 0x11,       /**< Master Read Access timeout occured*/
    HALI_ISTWI_ERROR_ADDR_NOT_REGISTERED            = 0x12,       /**< ISTWI slave address not registered*/
    HALI_ISTWI_ERROR_ILLEGAL_TIMEOUT_VALUE          = 0x13,       /**< User supplied timeout value or clock
                                                                       divider value exceeds limits*/
    HALI_ISTWI_ERROR_INTERNAL                       = 0x14,       /**< Internal problem*/
    HALI_ISTWI_ERROR_ZERO_SIZE_OF_SEND_DATA         = 0x15,       /**< Size of data to be sent passed as zero*/
    HALI_ISTWI_ERROR_CHANNEL_NOT_INITIALIZED        = 0x16,       /**< ISTWI channel not initialized*/
    HALI_ISTWI_ERROR_ILLEGAL_MODE                   = 0x17,       /**< Invalid mode passed as argument*/
    HALI_ISTWI_ERROR_ILLEGAL_SDA_VALUE              = 0x18,       /**< Invalid SDA value passed as argument*/
    HALI_ISTWI_ERROR_ILLEGAL_SCL_VALUE              = 0x19,       /**< Invalid SCL value passed as argument*/
    HALI_ISTWI_ERROR_ILLEGAL_WAIT_TIMER             = 0x1A,       /**< Invalid wait timer value passed as argument*/
    HALI_ISTWI_ERROR_ILLEGAL_CLK_DIVIDER            = 0x1B,       /**< Invalid clock divider value passed as argument*/
    HALI_ISTWI_ERROR_ILLEGAL_NUM_FILTER_STAGES      = 0x1C,       /**< Invalid number of filter stages value passed as argument*/
    HALI_ISTWI_ERROR_RX_UNDERRUN                    = 0x1D,       /**< Received less bytes than requested*/
    HALI_ISTWI_ERROR_RX_OVERRRUN                    = 0x1E,       /**< Received more bytes than requested*/
    HALI_ISTWI_ERROR_INVALID_PARAMETER              = 0x1F,       /**< Invalid parameter passed as function argument*/
    HALI_ISTWI_RX_BUFFER_FULL                       = 0x20,       /**< ISTWI Receive buffer is full*/
    HALI_ISTWI_RX_BUFFER_NOT_FULL                   = 0x21,       /**< ISTWI Receive buffer is not full*/
    HALI_ISTWI_RX_FIFO_THRESHOLD_REACHED            = 0x22,       /**< Rx FIFO has reached the high threshold*/
    HALI_ISTWI_TX_FIFO_THRESHOLD_REACHED            = 0x23,       /**< Tx FIFO has reached the low threshold*/
    HALI_ISTWI_RXTX_FIFO_THRESHOLD_REACHED          = 0x24,       /**< Both Rx and Tx FIFOs have their thresholds reached*/
    HALI_ISTWI_ERROR_INVALID_SLAVE_NUMBER           = 0x25,       /**< ISTWI slave number is invalid*/
    HALI_ISTWI_ERROR_CHANNEL_NOT_OWNED              = 0x26,       /**< ISTWI channel not owned by calling thread*/
    HALI_ISTWI_ERROR_ISR_TIMER_THREAD               = 0x27,       /**< Call was made from ISR or timer thread*/
    HALI_ISTWI_ERROR_CONFIG_NOT_AVAILABLE           = 0x28,       /**< ISTWI mfg config data is not available */
    HALI_ISTWI_OPENACCEPT_TIMEOUT                   = 0x29,       /**< User supplied timeout expired with no data received */
    HALI_ISTWI_FATAL_PARITY                         = 0x2A,       /**< A fatal internal bus parity error occurred.
                                                                       A reset of the ISTWI channel is required. */
    HALI_ISTWI_FATAL_COMPLETION_STATUS              = 0x2B,       /**< A fatal internal bus error with a bad
                                                                       completion status occurred.  A reset of the ISTWI
                                                                       channel is required. */
    HALI_ISTWI_SDA_STUCK_RECOVERY_IN_PROGRESS       = 0x2C,       /**< I2C modules is recovering the SDA low stuck bus*/
    HALI_ISTWI_IBML_TLOW_MEXT_TIMEOUT               = 0x2D,       /**< Timeout due to master extending clock low*/
    HALI_ISTWI_IBML_TLOW_SEXT_TIMEOUT               = 0x2E,       /**< Timeout due to slave extending clock low*/
    HALI_ISTWI_IBML_TIMEOUT                         = 0x2F,       /**< Timeout due to either master or slave causing
                                                                       SCL signal to be low for more than programmed time*/
    HALI_ISTWI_PEC_READ_ERROR                       = 0x30,       /**< I2C HW detected PEC error while reading the data*/
    HALI_ISTWI_SMBUS_PEC_MISMATCH_IN_SLAVES         = 0x31,       /**< SMBUs PEC feature do not match for slave 1 and slave 2*/
    HALI_ISTWI_SMBUS_TSEXT_MISMATCH_IN_SLAVES       = 0x32,       /**< SMBUs TSEXT feature do not match for slave 1 and slave 2*/
    HALI_ISTWI_SMBUS_TTMO_MISMATCH_IN_SLAVES        = 0x33,       /**< SMBUs TTimeout feature do not match for slave 1 and slave 2*/
    HALI_ISTWI_UNEXPECTED_HANDLE_RELEASE            = 0x34,       /**< Unexpected handle release */
    HALI_ISTWI_UNEXPECTED_SLAVE_XFER_DIR            = 0x35,       /**< Unexpected transfer direction */
    HALI_ISTWI_MORE_DATA_EXPECTED                   = 0x36,        /**< More data is expected. */
    HALI_ISTWI_SLAVE_SEND_TERMINATED                = 0x37,       /**< Slave send is terminated as a result of ISTWI HW reset
                                                                        when ISTWI master module experinces HW timeout. */
    HALI_ISTWI_UNEXPECTED_READ_DATA_REQ             = 0x38        /**< Read Next Data requested after slave application
                                                                       completed read transaction processing. */

} HALI_ISTWI_STATUS, *PTR_HALI_ISTWI_STATUS;

/*
 * Configuration page parameter defaults.
 */
#define HALI_CFG_PAGE_DEF_CHANNELS      0x00ff  /**<  Default value to select channels 0-7 for ISTWI
                                                 * Config page HALI_MFG_CONFIG_ISTWI_ID.
                                                 */
#define HALI_CFG_PAGE_DEF_SPIKE_FILTER  0x5     /**< Default wrapper spike filter for ISTWI
                                                 * Config page HALI_MFG_CONFIG_ISTWI_ID.
                                                 */
#define HALI_CFG_PAGE_DEF_CLK_DIVIDER   0xd     /**< Default clock divider for ISTWI Config
                                                 * page HALI_MFG_CONFIG_ISTWI_ID.
                                                 */
#define HALI_CFG_PAGE_DEF_WAIT_TIMER    0xCE4D  /**< Default wait timer for ISTWI Config
                                                 * page HALI_MFG_CONFIG_ISTWI_ID.
                                                 */
#define HALI_CFG_PAGE_DEF_SDA_SETUP     0x2d    /**< Default SDA setup time for ISTWI Config
                                                 * page HALI_MFG_CONFIG_ISTWI_ID.
                                                 */
#define HALI_CFG_PAGE_DEF_SDA_HOLD      0x26    /**< Default SDA hold time for ISTWI Config
                                                 * page HALI_MFG_CONFIG_ISTWI_ID.
                                                 */
#define HALI_CFG_PAGE_DEF_SCL_HIGH      0x3E7    /**< Default clock high time for ISTWI Config
                                                 * page HALI_MFG_CONFIG_ISTWI_ID (100KHz).
                                                 */
#define HALI_CFG_PAGE_DEF_SCL_LOW       0x3E7    /**< Default clock low time for ISTWI Config
                                                 * page HALI_MFG_CONFIG_ISTWI_ID (100KHz).
                                                 */
#define HALI_FAST_MODE_DEF_SCL_HIGH     0xF9    /**< Default clock high time for 400KHz. */

#define HALI_FAST_MODE_DEF_SCL_LOW      0xF9    /**< Default clock low time for 400KHz. */

#define HALI_STD_MODE_TIME_PERIOD      HALI_CFG_PAGE_DEF_SCL_HIGH  + HALI_CFG_PAGE_DEF_SCL_LOW   /**<Time period for 100khz*/
#define HALI_FAST_MODE_TIME_PERIOD     HALI_FAST_MODE_DEF_SCL_HIGH + HALI_FAST_MODE_DEF_SCL_LOW  /**<Time period for 400khz*/

/*
 * Structure to pass the SMBus specific information to I2C Hardware (API2C)
 */
typedef struct _HAL_ISTWI_SMBUS_PARAMS
{
    union _SMBUS_FLAGS_U
    {
        struct _SMBUS_FLAGS
        {
            /* Flag to enable PEC */
            U32 PecEnable : 1;

            /* Master or Slave - clock extension ( tLOW:MEXT or tLOW:SEXT)
            *
            * tLOW:MEXT is the cumulative time a master device is allowed to
            * extend its clock cycles within each byte of a message as defined
            * from START-to-ACK, ACK-to-ACK, or ACK-to-STOP. It is possible
            * that a slave device or another master will also extend the
            * clock causing the combined clock low time to be greater than
            * tLOW:MEXT on a given byte. This parameter is measured with a full
            * speed slave device as the sole target of the master.
            *
            * When this timeout occurs, an interrupt is posted in master ISR and
            * master controller sends a stop command to slave.
            *
            * The master controller uses the time-out for cases where it
            * needs to wait the I2C bus because its Receive FIFO is full or the
            * Transmit FIFO is empty.
            *
            * tLOW:SEXT is the cumulative time a given slave device is allowed to
            * extend the clock cycles in one message from the initial START to
            * the STOP. It is possible that another slave device or the master
            * will also extend theclock causing the combined clock low extend time
            * to be greater than tLOW:SEXT. Therefore, this parameter is measured
            * with the slave device as the sole target of a full-speed master.
            *
            * When tLOW:SEXT timeout occurs Slave Controller releases SCL and SDA
            * and goes back to idle. An interrupt is posted in the Slave Interrupt
            * Status Register.
            *
            * The Slave Controller uses the time-out for cases where it
            * needs to wait the I2C bus because its Receive FIFO is full or the
            * Slave Transmit Data register is empty.
            */
            U32 TLowClockExtEnable : 1;

            /* Devices participating in a transfer can abort the transfer in
            * progress and release the bus when any single clock low interval
            * exceeds the value of tTIMEOUT,MIN. After the master in a transaction
            * detects this condition, it must generate a stop condition within or
            * after the current data byte in the transfer process.
            *
            * This timeout occurs when master or slave controller detects that the
            * clock is extended beyond given predefined timeout, due to the reasons
            * except their own SCL hold signal.
            *
            * When this timeout occurs, master controller sends a stop at the end
            * of the current data byte and posts an interrupt in the master status
            * register.
            *
            * When this timeout occurs, slave Controller (if active) immediately
            * releases the SCL and SDA signals and posts an interrupt in the slave
            * status register.
            */
            U32 TTimeoutEnable : 1;

            U32 Reserved : 29;
        } Bits;
        U32 DWord;
    } Flags;

   /* Desired tLOW:MEXT or tLOW:SEXT timeout value in microseconds */
   U16 TLowClockExtValueUs;

   /* Desired Ttimeout value in microseconds*/
   U16 TTimeoutTimerValueUs;
} HAL_ISTWI_SMBUS_PARAMS, *PTR_HAL_ISTWI_SMBUS_PARAMS;

/** @} */
#endif // !defined _HALI_ISTWI_H_
