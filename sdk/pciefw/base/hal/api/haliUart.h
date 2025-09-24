/***************************************************************************
 *                                                                         *
 *  (c) 2008-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliUart.h
 *          Title:  UART access API
 *     Programmer:  Abhijeet Aphale
 *  Creation Date:  Jan 02, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  03/14/23  KB    DCSG01444125: Add API to ensure all UART data is transmitted
 *  05/29/19  VP    PEXSW-1204: Add Doxygen module description
 *  05/22/19  PS    PEXSW-1167: Port changes from CQ ID SCGCQ01731293
 *                  Documented the use of HALI_EOF and EOF
 *  05/01/19  PS    PEXSW-999: Move Unused code under macro
 *                  PCI4_ARM_FW_API_UNSUPPORTED
 *  03/23/18  SAN   SCGCQ01670240: Add high speed UART baud rates above 115k
 *  02/07/18  SAN   SCGCQ01580399: Make HALI_UART_BAUD as generic enum instead
 *                  of UART divisor since FW now calculates divisor
 *  08/13/14  SVN   SCGCQ00738755: Copyright header updated.
 *  07/30/14  GF    SCGCQ00531153: Added haliUartEnableHardwareFlowControl()
 *                  and updated HALI_UART_FLOW_CONTROL structure.
 *  07/08/13  AKS   ER SCGCQ00418657: Updated doxygen documentation.
 *  05/04/12  BJH   SCGCQ00281654 Change HALI_UART_CONFIG to use U8 instead of
 *                  enumerated types.
 *  04/26/11  DJG   Moved LowLevel functions to haliUartLoLev.h
 *  11/03/09  RK    Added HALI_EOF macro to represent end of session
 *  11/03/09  TJ    SCGCQ00075534 - Added haliUartLowLevelConfigure() to
 *                  perform low-level UART initialization for the fault
 *                  handler.
 *  08/20/09  SP    Added support for software flow control
 *                   - Added APIs to enable/disable software flow control
 *  04/08/09  TJ    Added low-level UART functions that can be called from
 *                  the fault handler.
 *  02/09/09  ASA   Added Number of data bits as a parameter in HALI_UART_CONFIG.
 *  07/01/08  PHB   Assigned correct clock divider values for various baud rates.
 *  05/06/08  ASA   Changes for fixing doxygen errors. File renamed.
 *  01/02/08  ASA   Initial version.
 *
 *
 * Description
 * ------------
 *  This file contains API for accessing UART.
 *
 *-------------------------------------------------------------------------
 */

#ifndef HALI_UART_H
#define HALI_UART_H


/** @addtogroup haliUart UART (SIO) API
 *
 * Defines the structures and functions necessary to make use of UART services
 *
 *  @{ */

/**
 * Enumeration listing supported baud rates
 */
typedef enum _HALI_UART_BAUD
{
    HALI_UART_BAUD_MIN,
    HALI_UART_BAUD_1200   = 1,  /**< 1,200 baud */
    HALI_UART_BAUD_2400   = 2,  /**< 2,400 baud */
    HALI_UART_BAUD_4800   = 3,  /**< 4,800 baud */
    HALI_UART_BAUD_9600   = 4,  /**< 9,600 baud */
    HALI_UART_BAUD_19200  = 5,  /**< 19,200 baud */
    HALI_UART_BAUD_38400  = 6,  /**< 38,400 baud */
    HALI_UART_BAUD_57600  = 7,  /**< 57,600 baud */
    HALI_UART_BAUD_115200 = 8,  /**< 115,200 baud */
    HALI_UART_BAUD_128000 = 9,  /**< 128,000 baud */
    HALI_UART_BAUD_230400 = 10, /**< 230,400 baud */
    HALI_UART_BAUD_256000 = 11, /**< 256,000 baud */
    HALI_UART_BAUD_460800 = 12, /**< 460,800 baud */
    HALI_UART_BAUD_921600 = 13, /**< 921,600 baud */
    /* Rates below are based on exact integer divisor for 50MHz UART clock */
    HALI_UART_BAUD_284000 = 14,  /**< 284,000 baud (divisor=11) */
    HALI_UART_BAUD_312500 = 15,  /**< 312,500 baud (divisor=10) */
    HALI_UART_BAUD_347200 = 16,  /**< 340,200 baud (divisor=9) */
    HALI_UART_BAUD_390600 = 17,  /**< 390,600 baud (divisor=8) */
    HALI_UART_BAUD_446400 = 18,  /**< 446,400 baud (divisor=7) */
    HALI_UART_BAUD_520800 = 19,  /**< 520,800 baud (divisor=6) */
    HALI_UART_BAUD_625000 = 20,  /**< 625,000 baud (divisor=5) */
    HALI_UART_BAUD_781250 = 21,  /**< 781,250 baud (divisor=4) */
    HALI_UART_BAUD_MAX
} HALI_UART_BAUD;

/**
 * Enumeration listing supported stop bits
 */
typedef enum _HALI_UART_STOP_BITS
{
    HALI_UART_STOP_BITS_MIN,
    HALI_UART_STOP_BITS_1,      /**< 1 stop bit */
    HALI_UART_STOP_BITS_2,      /**< 2 stop bits */
    HALI_UART_STOP_BITS_MAX
} HALI_UART_STOP_BITS;

/**
 * Enumeration listing parity options
 */
typedef enum _HALI_UART_PARITY
{
    HALI_UART_PARITY_MIN,
    HALI_UART_PARITY_NONE,      /**< No parity */
    HALI_UART_PARITY_ODD,       /**< Odd parity */
    HALI_UART_PARITY_EVEN,      /**< Even parity */
    HALI_UART_PARITY_MAX
} HALI_UART_PARITY;

/**
 * Enumeration listing number of data bits options
 */
typedef enum _HALI_UART_DATA_BITS
{
    HALI_UART_DATA_BITS_MIN,
    HALI_UART_DATA_BITS_7 = 0x02, /**< 7 data bits */
    HALI_UART_DATA_BITS_8 = 0x03, /**< 8 data bits */
    HALI_UART_DATA_BITS_MAX
} HALI_UART_DATA_BITS;

/**
 * Enumeration listing flow control configure option
 */
typedef enum _HALI_UART_FLOW_CONTROL
{
    HALI_UART_FLOW_CONTROL_DISABLED = 2, /**< Flow control is disabled. */
    HALI_UART_SOFTWARE_FLOW_CONTROL = 3, /**< Software flow control enabled. */
    HALI_UART_HARDWARE_FLOW_CONTROL = 4, /**< Hardware flow control enabled. */
    HALI_UART_FLOW_CONTROL_MAX
} HALI_UART_FLOW_CONTROL;


/**
 * Structure containing UART communication parameters
 */
typedef struct _HALI_UART_CONFIG
{
    HALI_UART_BAUD BaudRate:8;              /**< Baud rate */
    HALI_UART_STOP_BITS StopBits:8;         /**< Number of STOP bits. 1 or 2. */
    HALI_UART_PARITY Parity:8;              /**< Parity - None/Odd/Even */
    HALI_UART_DATA_BITS DataBits:8;         /**< Number of data bits - 7 or 8 */
    HALI_UART_FLOW_CONTROL FlowControl:8;   /**< Type of flow control being used */
    U8 Reserved[3];                         /**< 32-bit align the structure */
}HALI_UART_CONFIG, *PTR_HALI_UART_CONFIG;

/**
 * Structure holds UART flow control config parameters
 */
typedef struct _HALI_UART_FLOW_CTRL_CONFIG
{
    U32 RxHighWaterMarkLevel; /**< Rx buffer high water mark level */
    U32 RxLowWaterMarkLevel;  /**< Rx buffer Low water mark level */
    U32 TXDisabledTimeoutSec; /**< TX disabled state timeout in seconds */
}HALI_UART_FLOW_CTRL_CONFIG, *PTR_HALI_UART_FLOW_CTRL_CONFIG;

/**
 * Enumeration listing UART events that the caller can wait on
 */
typedef enum _HALI_UART_EVENT
{
    HALI_UART_EVENT_NULL     = 0,
    HALI_UART_EVENT_RX_CHAR  = 0x01, /**< Event flag indicating we received a character*/
    HALI_UART_EVENT_TX_EMPTY = 0x02, /**< Event flag indicating Transmit buffer is empty*/
    HALI_UART_EVENT_RX_BREAK = 0x04, /**< Event flag indicating we received a break character*/
}HALI_UART_EVENT;

/**
 * Enumeration listing buffer types
 */
typedef enum _HALI_UART_BUFFER
{
    HALI_UART_TX_BUFFER = 0x01, /**< TX buffer identifier*/
    HALI_UART_RX_BUFFER = 0x02, /**< RX buffer identifier*/
}HALI_UART_BUFFER;

/**
 * Enumeration listing types of data transfers
 */
typedef enum _HALI_UART_XFER
{
    HALI_UART_TX = 0x01, /**< TX transfer type*/
    HALI_UART_RX = 0x02, /**< RX transfer type*/
}HALI_UART_XFER;

/**
 * Enumeration listing wait options
 */
typedef enum _HALI_UART_EVENT_COMBINATION
{
    HALI_UART_EVENT_COMBINATION_MIN,    /**< Min id for UART event combinations. */
    HALI_UART_EVENTS_ALL, /**< Wait for all the requested events to occur*/
    HALI_UART_EVENTS_ATLEAST_ONE, /**< Wait for atleast one of the requested events to occur*/
    HALI_UART_EVENT_COMBINATION_MAX,    /**< Max id for UART event combinations. */
}HALI_UART_EVENT_COMBINATION, *PTR_HALI_UART_EVENT_COMBINATION;

/**
 * Structure for holding the UART buffer sizes.
 */
typedef struct _HALI_UART_BUFFERS
{
    U32 TxBufferSize; /**< Size of TX buffer */
    U8  *PtrTxBuffer; /**< Pointer to Tx buffer */
    U32 RxBufferSize; /**< Size of RX buffer */
    U8  *PtrRxBuffer; /**< Pointer to Rx buffer */
} HALI_UART_BUFFERS, *PTR_HALI_UART_BUFFERS;

/**
 * Structure for holding the UART statistics.
 */
typedef struct _HALI_UART_STATISTIC
{
    U32 NumBytesReceived;       /**< Total number of bytes received */
    U32 NumBytesTransmitted;    /**< Total number of bytes transmitted */
    U32 NumParityErrors;        /**< Total number of parity errors encountered */
    U32 NumFramingErrors;       /**< Total number of framing errors encountered */
    U32 NumOverrunErrors;       /**< Total number of overrun errors encountered */
    U32 TxBufferHighWatermark;  /**< Maximum utilization of TX buffer */
    U32 RxBufferHighWatermark;  /**< Maximum utilization of RX buffer */
}HALI_UART_STATISTIC, *PTR_HALI_UART_STATISTIC;


/** UART configuration related parameter.
 *  This structure will be populated by the HAL layer and passed to OEM for
 *  configuring the UART. OEM can choose to change the configuration parameter.
 */
typedef struct _HALI_UART_INIT_PARAM_
{
    HALI_UART_BUFFERS BufferParam;  /**< Buffer parameters. */
    HALI_UART_CONFIG ConfigParam;   /**< Configuration parameters. */
    HALI_UART_XFER XferParam;       /**< Transfer parameters. */
    HALI_UART_FLOW_CTRL_CONFIG FlowCtrlParam; /**< Flow control parameters. */
}HALI_UART_INIT_PARAM, *PTR_HALI_UART_INIT_PARAM;


/**
 * Enumeration listing possible return values of the UART API
 */
typedef enum _HALI_UART_STATUS
{
    HALI_UART_STATUS_SUCCESS = 0,       /**< API completed successfully */
    HALI_UART_STATUS_NOT_INIT,          /**< API not initialized. Call haliUartBufferInit() */
    HALI_UART_STATUS_NOT_CONFIGURED,    /**< Uart not configured. Call haliUartConfigure() */
    HALI_UART_STATUS_BAD_PARAM,         /**< Input parameter has invalid value */
    HALI_UART_STATUS_PTR_ERROR,         /**< Invalid pointer */
    HALI_UART_STATUS_NOT_STARTED,       /**< haliUartEnableXfer() not called */
    HALI_UART_STATUS_TIMEOUT,           /**< Operation did not complete in specified time */
    HALI_UART_STATUS_NO_MEM,            /**< Not enough memory available for the operation */
    HALI_UART_STATUS_INTERNAL_ERROR,    /**< Internal error */
    HALI_UART_STATUS_TEMP_OUT_OF_SPACE, /**< Temporarily out of buffer space */
}HALI_UART_STATUS;

#define HALI_UART_API_SUCCESS(uartStatus) (uartStatus == HALI_UART_STATUS_SUCCESS)
#define HALI_UART_API_FAILURE(uartStatus) (uartStatus != HALI_UART_STATUS_SUCCESS)

/**
 * HALI_EOF is used as the end-of-file indicator for HALI functions that are not
 * part of the 'C' stdlib.  The 'C' stdlib defines the low level functions as
 * int (signed) and uses EOF (-1) as the end-of-file indicator.  Care MUST be
 * taken to insure that HALI_EOF is used where appropriate and EOF is used
 * where it is appropriate an needed.
 */

#define HALI_EOF 0x01


/**
 *
 * @Name:   haliUartInit()
 *
 * @Description: This function initializes Uart module for operation according
 *               to the specified configuration parameters like baud rate, stop
 *               stop bits, parity and Tx/Rx Buffers.
 *
 * @param PtrUartCfgParm - Structure containing UART configuration parameters.
 *
 * @retval #HALI_UART_STATUS_SUCCESS - Successful configuration.
 *
 * @retval #HALI_UART_STATUS_BAD_PARAM - Invalid configuration
 *         parameters specified.
 *
 * @note This API initializes UART fully.
 *
 *****************************************************************************/
HALI_UART_STATUS haliUartInit(PTR_HALI_UART_INIT_PARAM PtrUartCfgParm);


/**
 *
 * @Name:   haliUartBufferInit()
 *
 * @Description: This function initializes haliUart API by
 *             allocating and initializing necessary data
 *             structures.
 *
 * @param PtrBuffers - Pointer to structure containing sizes
 *                  of Tx and Rx buffers and the user allocated
 *                  buffer pointers. The usable size of these
 *                  buffers will be 1 less than the size
 *                  specified in this structure. This size
 *                  restriction is due to the specific circular
 *                  buffer implementation.
 *
 * @retval #HALI_UART_STATUS_SUCCESS - Successful initialization.
 *
 * @retval #HALI_UART_STATUS_BAD_PARAM - Invalid buffer sizes
 *         specified. 0 is an invalid buffer size for either Tx
 *         and Rx buffer.
 *
 * @retval #HALI_UART_STATUS_NO_MEM - API was not able to allocate
 *         space for Tx and Rx buffers.
 *
 * @note This API gets called from within haliUartInit().
 *
 *****************************************************************************/
HALI_UART_STATUS haliUartBufferInit( PTR_HALI_UART_BUFFERS PtrBuffers );


/**
 *
 * @Name:   haliUartConfigure()
 *
 * @Description: This function initializes Uart module for
 *             operation accoring to the specified configuration
 *             parameters like baud rate, stop bits and parity.
 *
 * @param PtrConfigParam - Structure containing UART
 *                      communication configuration parameters.
 *
 * @retval #HALI_UART_STATUS_SUCCESS - Successful configuration.
 *
 * @retval #HALI_UART_STATUS_BAD_PARAM - Invalid communication
 *         settings specified.
 *
 * @note This API gets called from within haliUartInit().
 *
 *****************************************************************************/
HALI_UART_STATUS haliUartConfigure( PTR_HALI_UART_CONFIG PtrConfigParam );


/**
 *
 * @Name:   haliUartGetStatistic()
 *
 * @Description: This function returns the UART port statistics.
 *
 * @param PtrStatistics - Pointer to the caller allocated
 *                     UART_STATISTIC structure. The API will
 *                     copy the current snapshot of UART
 *                     statistics into the caller supplied
 *                     buffer.
 *
 * @retval #HALI_UART_STATUS_SUCCESS - Successful retrieval of
 *         statistics.
 *
 * @retval #HALI_UART_STATUS_NOT_INIT - haliUart API has not been
 *         initialized by calling haliUartBufferInit().
 *
 * @retval #HALI_UART_STATUS_PTR_ERROR - Invalid pointer passed by the
 *         caller.
 *
 * @note This API can be called after calling haliUartBufferInit()
 *
 *****************************************************************************/
HALI_UART_STATUS haliUartGetStatistic( PTR_HALI_UART_STATISTIC PtrStatistics );


/**
 *
 * @Name:   haliUartClearStatistic()
 *
 * @Description: This function clears the UART port statistics.
 *
 * @retval #HALI_UART_STATUS_SUCCESS - Successful retrieval of
 *         statistics.
 *
 * @retval #HALI_UART_STATUS_NOT_INIT - haliUart API has not been
 *         initialized by calling haliUartBufferInit().
 *
 * @note This API can be called after calling haliUartBufferInit()
 *
 *****************************************************************************/
HALI_UART_STATUS haliUartClearStatistic( void );


/**
 *
 * @Name:   haliUartEnableXfer()
 *
 * @Description - This function enables Tx and Rx interrupts and
 *             starts UART operation. Callers may queue up data
 *             for transmission using haliUartTx() API before
 *             calling haliUartEnableXfer(HALI_UART_TX). However,
 *             data received before
 *             haliUartEnableXfer(HALI_UART_RX) will not be
 *             buffered and will be lost.
 *
 *             Calling haliUartEnableXfer() again (i.e. without
 *             calling haliUartDisableXfer()) with same
 *             parameter will have no effect.
 *
 * @param XferType - Type of transfer operations to be enabled
 *                (started). #HALI_UART_TX and #HALI_UART_RX can be
 *                individually specified. Also, #HALI_UART_TX |
 *                #HALI_UART_RX can be specified to enable both TX
 *                and RX operations.
 *
 * @retval #HALI_UART_STATUS_SUCCESS - Successful retrieval of
 *         statistics.
 *
 * @retval #HALI_UART_STATUS_NOT_INIT - haliUart API has not been
 *         initialized by calling haliUartBufferInit().
 *
 * @retval #HALI_UART_STATUS_NOT_CONFIGURED - haliUart API has not
 *         been configured by calling haliUartConfigure().
 *
 * @note This API can be called after calling haliUartBufferInit()
 *
 *****************************************************************************/
HALI_UART_STATUS haliUartEnableXfer( HALI_UART_XFER XferType );


/**
 *
 * @Name:   haliUartDisableXfer()
 *
 * @Description: This function disables Tx and/or Rx interrupts
 *             and stops respective UART operation. Data
 *             transmission that is already in progress is
 *             halted after transmission of current data byte
 *             being transmitted (in case of
 *             haliUartDisableXfer(HALI_UART_TX)) . Data
 *             reception will be halted after the reception of
 *             current data byte being received (in case of
 *             haliUartDisableXfer(HALI_UART_RX)). Tx and Rx
 *             buffers are not flushed and are available for
 *             operation using haliUartTx() and haliUartRx()
 *             API.
 *
 *             Calling haliUartDisableXfer() again (i.e. without
 *             calling haliUart enableXfer()) with same
 *             parameter will have no effect.
 *
 * @param XferType - Type of transfer operations to be disabled
 *                (stopped). #HALI_UART_TX and #HALI_UART_RX can be
 *                individually specified. Also, #HALI_UART_TX |
 *                #HALI_UART_RX can be specified to disable both
 *                TX and RX operations.
 *
 * @retval #HALI_UART_STATUS_SUCCESS - Successful completion of API.
 *
 * @retval #HALI_UART_STATUS_NOT_INIT - haliUart API has not been
 *         initialized by calling haliUartBufferInit().
 *
 * @retval #HALI_UART_STATUS_NOT_CONFIGURED - haliUart API has not
 *         been configured by calling haliUartConfigure().
 *
 * @note This API can be called after calling haliUartBufferInit()
 *
 *****************************************************************************/
HALI_UART_STATUS haliUartDisableXfer( HALI_UART_XFER XferType );


/**
 *
 * @Name:   haliUartFlushBuffer()
 *
 * @Description: This function flushes the Tx and/or Rx buffers.
 *             Caller can flush individual Tx/Rx buffer or can
 *             flush both the buffers together by calling
 *             haliUartFlushBuffer(HALI_UART_TX_BUFFER|
 *             HALI_UART_RX_BUFFER)
 *
 * @param BufferType - Buffer type to be flushed.
 *                  #HALI_UART_TX_BUFFER, #HALI_UART_RX_BUFFER and
 *                  #HALI_UART_TX_BUFFER | #HALI_UART_RX_BUFFER
 *                  are the valid arguments.
 *
 * @retval #HALI_UART_STATUS_SUCCESS - Buffers flushed successfully.
 *
 * @retval #HALI_UART_STATUS_NOT_INIT -  haliUart API has not been
 *         initialized by calling haliUartBufferInit().
 *
 * @retval #HALI_UART_STATUS_NOT_CONFIGURED - haliUart API has not
 *         been configured by calling haliUartConfigure().
 *
 * @note This API can be called after calling haliUartBufferInit().
 *
 * @note It is recommended that that the respective Xfer type is
 *       disabled before flushing the buffers for predictable
 *       results.
 *
 *****************************************************************************/
HALI_UART_STATUS haliUartFlushBuffer( HALI_UART_BUFFER BufferType );


/**
 *
 * @Name:   haliUartTx()
 *
 * @Description: This function copies the data supplied in the
 *             caller's buffer space into the Tx buffer internal
 *             to this module.
 *
 *             This is a blocking call that returns after
 *             copying data into the internal buffer. The copied
 *             data is then transmitted under interrupt control.
 *
 *             If there is not enough space in the TX buffer to
 *             hold the data, this API chunks out data into TX
 *             buffer as and when the space becomes available.
 *
 * @param PtrBuffer - Caller supplied buffer pointer containing
 *                 data to be transmitted.
 *
 * @param BytesToTransmit - Number of bytes to be transmitted. 0
 *                        is an invalid value.
 *
 * @param PtrBytesTransmitted - Address in memory for holding
 *                            the number of bytes actually
 *                            transmitted.
 *
 * @param Timeout - Timeout in the units of OS ticks. The
 *                timeout specifies the maximum amount of time
 *                the API will be waiting for space to become
 *                available in Tx Buffer.
 *
 *                Note that the timeout is not computed for
 *                entire API. The API can possibly take longer
 *                to complete than the timeout specified.
 *
 *                The return status of the API in case of
 *                timeout will be #HALI_UART_STATUS_SUCCESS. The
 *                caller can check the value in the
 *                (PtrBytesTransmitted) to find out the actual
 *                number of bytes transmitted. A value less than
 *                BytesToTransmit would imply occurance of
 *                timeout.
 *
 * @retval #HALI_UART_STATUS_SUCCESS - Data copied into transmit
 *         buffer successfully.
 *
 * @retval #HALI_UART_STATUS_NOT_INIT - haliUart API has not been
 *         initialized by calling haliUartBufferInit().
 *
 * @retval #HALI_UART_STATUS_NOT_CONFIGURED - haliUart API has not
 *         been configured by calling haliUartConfigure().
 *
 * @note This API can be called after calling
 *       haliUartConfigure().
 *
 * @note The caller supplied buffer pointer need not remain
 *       valid after this API returns.
 *
 *****************************************************************************/
HALI_UART_STATUS haliUartTx( U8 *PtrBuffer, U32 BytesToTransmit,
                             U32 *PtrBytesTransmitted, U32 Timeout );


/**
 *
 * @Name:   haliUartRx()
 *
 * @Description: This function copies the received data from the
 *             internal Rx buffer into the  caller's buffer
 *             space.
 *
 *             This API may copy maximum BytesToReceive bytes
 *             into the caller's buffer.
 *
 *             This is a blocking call that returns after
 *             copying the requested amount of data into the
 *             caller's buffer. If there is not enough data in
 *             the Rx buffer, the API waits until the data
 *             becomes available or the timeout expires.
 *
 * @param PtrBuffer - Caller supplied buffer pointer to hold the
 *                 received data.
 *
 * @param BytesToReceive - Maximum number of bytes that the
 *                      caller wishes to receive. This number
 *                      need not be equal to the size of buffer
 *                      pointed to by PtrBuffer. However, this
 *                      value shall never be greater than the
 *                      size of buffer pointed to by PtrBuffer.
 *
 * @param PtrActualBytesReceived - Number of bytes actually
 *                              copied into the caller supplied
 *                              buffer are written into the
 *                              address specified by this
 *                              pointer.
 *
 * @param Timeout - Timeout in the units of OS ticks. This is
 *                inter-character arrival timeout. If there is
 *                no character received within "Timeout" OS
 *                ticks from the last reception of a character,
 *                the API would return. The return status of the
 *                API in case of timeout will be
 *                #HALI_UART_STATUS_SUCCESS. The caller can check
 *                the value in the (PtrActualBytesReceived) to
 *                find out the actual number of bytes received.
 *                A value less than BytesToReceive would imply
 *                occurance of inter-character arrival timeout.
 *
 * @note Timeout parameter is not relavant when called
 *       from within the context of ISR or Timer
 *       service thread.
 *
 *
 * @retval #HALI_UART_STATUS_SUCCESS - API was successful. 0 or more
 *         bytes are copied into the caller supplied buffer.
 *
 * @retval #HALI_UART_STATUS_NOT_INIT - haliUart API has not been
 *         initialized by calling haliUartBufferInit().
 *
 * @retval #HALI_UART_STATUS_NOT_CONFIGURED - haliUart API has not
 *         been configured by calling haliUartConfigure().
 *
 * @note This API can be called after calling
 *       haliUartConfigure().
 *
 *****************************************************************************/
HALI_UART_STATUS haliUartRx( U8 *PtrBuffer,
                             U32 BytesToReceive,
                             U32 *PtrActualBytesReceived,
                             U32 Timeout);

#ifdef PCI4_ARM_FW_API_UNSUPPORTED
/**
 *
 * @Name:   haliUartGetFreeTxBuffer()
 *
 * @Description: This API returns the number of bytes free in
 *             the TX buffer.
 *
 * @param - None.
 *
 * @return #U32 - Number of bytes free in the Tx Buffer. 0 if
 *         buffer is full or module not initialized.
 *
 * @note This API can be called after calling
 *       haliUartBufferInit().
 *
 *****************************************************************************/
U32 haliUartGetFreeTxBuffer( void );
#endif

/**
 *
 * @Name:   haliUartGetAvailableRxData()
 *
 * @Description: This API returns the number of bytes available
 *             in the RX buffer.
 *
 * @return #U32 - Number of bytes available in the Rx Buffer. 0
 *         if buffer is empty or module not initialized.
 *
 * @note This API can be called after calling
 *       haliUartBufferInit().
 *
 *****************************************************************************/
U32 haliUartGetAvailableRxData( void );


/**
 *
 * @Name:   haliUartDisableFlowControl()
 *
 * @Description: This function disables UART flow control
 *             feature if enabled.
 *
 * @param PtrFlowCtrlConfig - Pointer to flow control config structure
 *                        If not NULL, flow control config data is copied to this parameter
 *
 * @retval #TRUE on successfully disabling flow control feature.
 *
 * @retval #FALSE if the flow control feature is already disabled.
 *
 * @note If flow control feature needs to be disabled for some usecases, this function can be
 *         used to disable flow control and save the flow control config params for re- enabling
          it later
 *****************************************************************************/
BOOL haliUartDisableFlowControl(
        PTR_HALI_UART_FLOW_CTRL_CONFIG PtrFlowCtrlConfig );


/**
 *
 * @Name:   haliUartEnableSoftwareFlowControl()
 *
 * @Description: This function enables UART software flow
 *             control feature if its not enabled. If hardware
 *             flow control is enabled then it is disabled first
 *             before enabling software flow control.
 *
 * @param PtrFlowCtrlConfig - Pointer to flow control config
 *                          structure.
 *
 * @retval #TRUE: flow control was successfully enabled.
 * @retval #FALSE: if software flow control is already enabled
 *         or there was an error while trying to enable it.
 *
 *****************************************************************************/
BOOL haliUartEnableSoftwareFlowControl(
        PTR_HALI_UART_FLOW_CTRL_CONFIG PtrFlowCtrlConfig );


/**
 *
 * @Name:   haliUartEnableHardwareFlowControl()
 *
 * @Description: This function enables UART hardware flow
 *             control feature. If software flow control is
 *             currently enabled then it is disabled and
 *             hardware flow control is enabled.
 * @param PtrFlowCtrlConfig - Pointer to flow control config
 *                          structure.
 *
 * @retval TRUE - hardware flow control was enabled
 *       successfully.
 * @retval FALSE - error enabling hardware flow control.
 *
 *****************************************************************************/
BOOL haliUartEnableHardwareFlowControl(
        PTR_HALI_UART_FLOW_CTRL_CONFIG PtrFlowCtrlConfig );


/**
 *
 * @Name:   haliUartIsFlowControlEnabled()
 *
 * @Description: This API returns the current state of the flow
 *             control feature.
 *
 * @retval #HALI_UART_FLOW_CONTROL_DISABLED: Flow control is
 *         disabled.
 * @retval #HALI_UART_SOFTWARE_FLOW_CONTROL: Software flow
 *         control is enabled.
 * @retval #HALI_UART_HARDWARE_FLOW_CONTROL: Hardware flow
 *         control is enabled.
 *
 *****************************************************************************/
HALI_UART_FLOW_CONTROL haliUartIsFlowControlEnabled( void );


/**
 *
 * @Name:   haliUartTxWaitTillCompletion()
 *
 * @Description: This function waits till the data from the UART is
 *               transmitted completely or until the timeout occurs
 *
 * @param Timeout - Timeout in the units of microseconds. The
 *                timeout specifies the maximum amount of time
 *                the API will be waiting for completion
 *
 * @note The function is a blocking call which will hold the CPU for
 *       Timeout time in worst case. This function should only be
 *       called in scenarios when CPU hold up for Timeout is not a problem
 *****************************************************************************/
void haliUartTxWaitTillCompletion( U32 Timeout );


/** @} */

#endif
