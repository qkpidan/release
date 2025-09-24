/***************************************************************************
 *                                                                         *
 *  (c) 2008-2021 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliIstwiM.h
 *          Title:  ISTWI master API
 *     Programmer:  Abhijeet Aphale
 *  Creation Date:  May 06, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  10/07/21  KB    DCSG01070402: Add haliSmbusRead and haliSmbusWrite APIs
 *  07/01/20  MS    DCSG00247981:  Added function for SDA stuck condition
 *  08/29/16  BP    SCGCQ01170352: Updated Doxygen for Atlas.
 *  08/13/14  SVN   SCGCQ00738755: Copyright header updated.
 *  08/07/14  GF    SCGCQ00730694: Added module level doxygen comments.
 *  06/03/14  GF    SCGCQ00670954: Added haliIstwiLoaderInitChannel() and
 *                  haliIstwiLoaderSetRateMode().
 *  04/29/14  KAM   SCGCQ00642835: Resolve various ISTWI init and slave issues.
 *  02/27/14  JAS   SCGCQ00597722: Merged changes from 598957 to add support
 *                  for repeated start functions
 *  10/31/13  AVT   SCGCQ00524852: Added check for invalid channel number in
 *                  haliIstwiReleaseChannel(), haliIstwiCheckBusClear() and
 *                  haliIstwiDefaultHwTimeout() APIs.
 *  07/19/13  AKS   ER SCGCQ00418657: Updated doxygen documentation.
 *  12/19/12  LU    SCGCQ00356486: Added API hooks to obtain exclusive access to
 *                  and ISTWI channel.
 *  02/22/12  APP   SCGCQ00243012: Fixed doxygen warnings
 *  02/09/12  APP   ER SCGCQ00249638 - Added a return value for
 *                  the function header haliIstwiMasterInit()
 *  11/02/11  GF    ER SCGCQ00227637 - Added ChannelResetCounter to statistics.
 *  10/06/11  GF    ER SCGCQ00187376 - Added haliIstwiCheckBusClear.
 *  11/15/10  DJG   Removed the non-EX versions of Read, Write, and WriteRead.
 *                  Added haliIstwiDefaultHwTimeout to export the default hw
 *                  action timeout.
 *  11/12/10  DJG   Added haliISTWIMasterInit as an exported API for fwInit.
 *  06/21/10  DC    Defect SCGCQ00089840 - Updated function headers to include
 *                  return values for invalid channel, uninitialized channel
 *                  and NULL pointer. Updated the function declarations of
 *                  haliResetISTWIHW() and haliIstwiGetStatistics() to return
 *                  status.
 *  03/17/10  NM    Defect SCGCQ00084906 - In haliISTWISetMode() function
 *                  check introduced to disallow mode setting if channel
 *                  is not initialized.
 *  03/04/10  NM    Defect SCGCQ00103158 - corrected the description of
 *                  timeout parameter in APIs.
 *  02/10/10  NM    Defect SCGCQ00084909 - parameter checking done
 *                  in haliIstwiGetSdaValue and haliIstwiGetSclValue
 *                  function.
 *  02/10/10  NM    Defect SCGCQ00084907 - parameter checking done
 *                  in haliIstwiSetSda and haliIstwiSetScl functions.
 *  02/10/10  NM    Defect SCGCQ00084905 - parameter checking done in
 *                  haliISTWISetMode function.
 *  01/08/10  NM    SCGCQ00104365 - Reset and reinit ISTWI hardware on COMM
 *                  TIMEOUT. New API for sending STOP condition.
 *  12/16/09  NM    SCGCQ00104355 - Introducing new APIs to allow user to
 *                  set hardware timeout value for an ISTWI transaction
 *                  completion.
 *  12/18/08  NM    Incorporated changes resulting from review comments.
 *  12/15/08  NM    Moved common data structures to haliIstwi.h.
 *  11/12/08  NM    Added/Expanded data structures for ISTWI slave.
 *  10/24/08  SM    Added code for statistics and manual mode operations.
 *  05/06/08  ASA   Initial version. Contents moved in from haliApi.h.
 *                  Modifications for doxygen documentation.
 *                  Changed prefix of data types and functions to HALI.
 *
 * Description
 * ------------
 *  This file contains the function prototypes and data types to use
 *  ISTWI master API.
 *
 *-------------------------------------------------------------------------
 */

#if !defined _HALI_ISTWI_M_H_
#define _HALI_ISTWI_M_H_

/** @addtogroup haliIstwiMaster ISTWI Master API
 *  This contains the ISTWI master module functions that
 *  may be used by both the loader as well as main runtime
 *  firmware. The only exception is for the intialization APIs,
 *  in which distinct APIs for bootloader and runtime firmware
 *  are provided.
 *
 *  For ISTWI initialization in the runtime firmware please use
 *  the haliIstwiInit() API. For initialization in the
 *  bootloader please use the haliIstwiLoaderInitChannel() API.
 *  ISTWI configuration pages are not used in the bootloader
 *  context. Therefore the following default values are used:
 *
@verbatim
|--------------------------------------------------|
| Spike filter                | 0x5                |
|-----------------------------|--------------------|
| Clock divider               | 0xD                |
|-----------------------------|--------------------|
| Wait timer                  | 0xCE4D             |
|-----------------------------|--------------------|
| SDA Setup time              | 0x2D               |
|-----------------------------|--------------------|
| SDA Hold time               | 0x26               |
|-----------------------------|--------------------|
| Clock High time (100KHz)    | 0x176              |
|-----------------------------|--------------------|
| Clock Low time (100KHz)     | 0x176              |
|-----------------------------|--------------------|
| Clock High time (400KHz)    | 0x5E               |
|-----------------------------|--------------------|
| Clock Low time (400KHz)     | 0x5E               |
|--------------------------------------------------|
@endverbatim
 *
 *  The rate mode can be set in the bootloader context through
 *  the haliIstwiLoaderSetRateMode() API. Please note that the
 *  rate mode must be set before initializing the ISTWI channel
 *  in question. Therefore the haliIstwiLoaderSetRateMode() API
 *  must be called before the haliIstwiLoaderInitChannel() API
 *  is called in order to have the data rate settings taking
 *  effect. The supported data rates are default mode (100KHz)
 *  and fast mode (400KHz).
 *
 @{ */

/** Enumeration listing the SDA signal Values.
 */
typedef enum _HALI_ISTWI_SDA_VALUE
{
    HALI_ISTWI_SDA_LOW      = 0, /**< Low SDA signal  */
    HALI_ISTWI_SDA_HIGH     = 1  /**< High SDA signal */
} HALI_ISTWI_SDA_VALUE, *PTR_HALI_ISTWI_SDA_VALUE;

/** Enumeration listing the SCL signal Values.
 */
typedef enum _HALI_ISTWI_SCL_VALUE
{
    HALI_ISTWI_SCL_LOW      = 0, /**< Low SCL signal  */
    HALI_ISTWI_SCL_HIGH     = 1  /**< High SCL signal */
} HALI_ISTWI_SCL_VALUE, *PTR_HALI_ISTWI_SCL_VALUE;

/** This structure defines the statistics data that can be made
 *  available for each ISTWI interface.
 */
typedef struct _HALI_ISTWI_STATISTICS
{
    /** Counts the number of time Address NAK is received */
    U32 NoResponseCounter;
    /** Counts the number of times Data NAK is received */
    U32 DataOverrunCounter;
    /** Counts the number of times arbitration was lost */
    U32 ArbLostCounter;
    /** Counts number of times timeouts occured */
    U32 TimeoutCounter;
    /** Counts the number of times the channel was reset */
    U32 ChannelResetCounter;
} HALI_ISTWI_STATISTICS, *PTR_HALI_ISTWI_STATISTICS;


/** @Name:   haliIstwiGetSdaValue()
 *
 *  @Description: This function is called to get the current
 *             synchronized and filtered value of the SDA signal
 *             on the ISTWI interface.
 *
 *  @param Channel - The ISTWI channel, the SDA line of which is
 *                being inspected.
 *
 *  @retval #TRUE - Returned if SDA line is high.
 *  @retval #FALSE - Returned if SDA line is low.
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 *****************************************************************************/
BOOL haliIstwiGetSdaValue(HALI_ISTWI_CHANNEL Channel);


/** @Name:   haliIstwiGetSclValue()
 *
 *  @Description: This function is called to get the current
 *             synchronized and filtered value of the SCL signal
 *             on the ISTWI interface.
 *
 *  @param Channel - The ISTWI channel, the SCL line of which is
 *                being inspected.
 *
 *  @retval #TRUE - Returned if SCL line is high.
 *  @retval #FALSE - Returned if SCL line is low.
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 *****************************************************************************/
BOOL haliIstwiGetSclValue(HALI_ISTWI_CHANNEL Channel);


/**
 * @Name:   haliIstwiSetSda()
 *
 * @Description: This function is called to set the SDA signal
 *              on the ISTWI interface low or to release it(i.e,
 *              to make it high).
 * @param Channel - The ISTWI channel, the SDA line of
 *                which is being set low or released(i.e, made
 *                high).
 * @param Sda - Value of SDA signal, a value of 0 sets the SDA
 *            signal low and a value of 1 releases it(i.e, makes
 *            it high).
 * @param Timeout - The time period in ticks for which the
 *                function call may stay blocked. A value of
 *                0xffffffff means 'block forever'.
 *
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_INITIALIZED - Channel is not
 *         initialized.
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_SDA_VALUE - Invalid SDA
 *         value.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE - Channel is being
 *         used for another transaction.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_RELEASED - Release of
 *         channel after transaction failed.
 * @retval #HALI_ISTWI_STATUS_SUCCESS - The function call
 *         was successfull.
 *
 * @note The function is thread safe and may block.
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiSetSda(HALI_ISTWI_CHANNEL Channel,
                                  HALI_ISTWI_SDA_VALUE Sda,
                                  U32 Timeout);


/**
 * @Name:   haliIstwiSetScl()
 *
 * @Description: This function is called to set the SCL signal
 *              on the ISTWI interface low or to release it(i.e,
 *              to make it high).
 * @param Channel - The ISTWI channel, the SCL line of which is
 *                being set low or released(i.e, made high).
 * @param Scl - Value of SCL signal, a value of 0 sets the SCL
 *            signal low and a value of 1 releases it(i.e, makes
 *            it high).
 * @param Timeout - The time period in ticks for which the
 *                function call may stay blocked. A value of
 *                0xffffffff means 'block forever'.
 *
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_INITIALIZED - Channel is not
 *         initialized.
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_SCL_VALUE - Invalid SCL
 *         value.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE - Channel is being
 *         used for another transaction.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_RELEASED - Release of
 *         channel after transaction failed.
 * @retval #HALI_ISTWI_STATUS_SUCCESS - The function call
 *         was successfull.
 *
 * @note The function is thread safe and may block.
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiSetScl(HALI_ISTWI_CHANNEL Channel,
                                  HALI_ISTWI_SCL_VALUE Scl,
                                  U32 Timeout);



/** @Name:   haliIstwiDetectSdaFallingEdge()
 *
 *  @Description: This function is called to detect whether any
 *              high-to-low transition has occurred on the SDA
 *              status line.
 *
 *  @param Channel - The ISTWI channel, the SDA line of
 *                which is being sensed.
 *
 *  @retval #TRUE - Returned if at least one high-to-low
 *         transition has occurred on the SDA status line.
 *  @retval #FALSE - Returned if no high-to-low transition has
 *         occurred on the SDA status line or if the channel
 *         number is not supported.
 *
 *  @note If this function is called and any high-to-low
 *       transition is detected on the SDA line, then it will
 *       not only set its return value as true but will also
 *       internally clear the indicative bit. So if the API is
 *       invoked again before another high-to-low transition,
 *       #FALSE will be returned.
 *
 *****************************************************************************/
BOOL haliIstwiDetectSdaFallingEdge(HALI_ISTWI_CHANNEL Channel);


/** @Name:   haliIstwiDetectSclFallingEdge()
 *
 *  @Description: This function is called to detect whether any
 *              high-to-low transition has occurred on the SCL
 *              status line.
 *
 *  @param Channel - The ISTWI channel, the SCL line of
 *                which is being sensed.
 *
 *  @retval #TRUE - Returned if at least one high-to-low
 *         transition has occurred on the SCL status line.
 *  @retval #FALSE - Returned if no high-to-low transition has
 *         occurred on the SCL status line or if the channel
 *         number is not supported.
 *
 *  @note If this function is called and any high-to-low
 *       transition is detected on the SCL line, then it will
 *       not only set its return value as true but will also
 *       internally clear the indicative bit. So if the API is
 *       invoked again before another high-to-low transition,
 *       #FALSE will be returned.
 *
 *****************************************************************************/
BOOL haliIstwiDetectSclFallingEdge(HALI_ISTWI_CHANNEL Channel);

/**
 * @Name:   haliIstwiCheckBusClear()
 *
 * @Description: This routine checks if a istwi bus is clear
 *                before beginning a transaction. The bus is
 *                clear if both SDA and SCL lines are high and
 *                have not changed within 10usec.
 *
 * @param Channel - The ISTWI channel that is about to be used.
 *
 * @retval  #TRUE  - The bus is clear.
 * @retval  FALSE - The bus is busy or invalid ISTWI channel is passed.
 *
 * @note This function should not be used in ISR context since
 *       it requires at least 10usec to execute.
 *****************************************************************************/
BOOL haliIstwiCheckBusClear(HALI_ISTWI_CHANNEL Channel);

/**
 * @Name:   haliIstwiSendStop()
 *
 * @Description: This function is called to send a STOP
 *              condition on an ISTWI channel.
 * @param Channel - The ISTWI channel on which STOP is to be
 *                sent.
 * @param Timeout - The time period in ticks for which any
 *                toggle operation done by this function may
 *                stay blocked. A value of 0xffffffff means
 *                'block forever'.
 *
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_INITIALIZED - Channel is not
 *         initialized.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE - Channel is being
 *         used for another transaction.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_RELEASED - Release of
 *         channel after transaction failed.
 * @retval #HALI_ISTWI_STATUS_SUCCESS - The function call
 *         was successfull.
 *
 * @note The function may block.
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiSendStop(HALI_ISTWI_CHANNEL Channel,
                                    U32 Timeout);


/**
 * @Name:   haliIstwiSetHwTimeout()
 *
 * @Description: This API is called to set timeout for a
 *               hardware transaction on an ISTWI channel.
 *
 * @param Channel - The I2C channel on which the slave is
 *                connected.
 * @param HwTimeout - Maximum time in ticks for which a
 *          read, write or write-read request will wait for
 *          completion of a transaction on an ISTWI channel.
 *
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_INITIALIZED - ISTWI
 *         Channel not initialized.
 * @retval #HALI_ISTWI_STATUS_SUCCESS - The function call
 *         was successfull.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiSetHwTimeout(HALI_ISTWI_CHANNEL Channel,
                                        U32 HwTimeout);


/**
 * @Name:   haliIstwiRead()
 *
 * @Description: This API is called to read data from ISTWI
 *               slave devices on the bus.
 *
 * @param Channel - The I2C channel on which the slave is
 *                connected.
 * @param IstwiAddress - The ISTWI address of the slave
 *                     peripheral.
 * @param PtrBlock - Pointer to buffer into which data will be
 *                 read.
 * @param Count - The count of data bytes to be read. A maximum
 *              of 255 can be specified for channels 1-11. For
 *              channel 0 the maximum is 65535 bytes.
 * @param Timeout - Maximum time in ticks for which the function
 *                will wait in case the requested ISTWI channel
 *                is in use by another thread on the switch.
 * @param HwTimeout - Maximum time in ticks for which
 *          the function will wait for the hardware to signal
 *          that it has completed the ISTWI transaction.
 *
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_INITIALIZED - Channel is not
 *         initialized.
 * @retval #HALI_ISTWI_ERROR_LOST_ARB - Arbitration failure.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE - Channel is being
 *         used for another transaction.
 * @retval #HALI_ISTWI_ERROR_HRDWR_COMM_FAILED - The ISTWI controller
 *         is not responding.
 * @retval #HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE - Slave
 *         with given address does not exist.
 * @retval #HALI_ISTWI_ERROR_HW_TIMEOUT_OCCURED - The controller
 *         held the SCL line low for long duration.
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_BUFFER_PTR - Pointer passed is
 *         NULL.
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_BYTE_COUNT - A bytecount of 0 or
 *         greater than 65535 (for channel 0) or 255 (for
 *         channels 1-11) was passed.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_RELEASED - Release of
 *         channel after transaction failed.
 * @retval #HALI_ISTWI_STATUS_SUCCESS - The function call
 *         was successfull.
 *
 * @note The function is threadsafe and may block.
 * @note The API first attempts to gain exclusive ownership of
 *       the supplied ISTWI channel and if the channel is busy,
 *       the API will wait at max for "Timeout" ticks.  After
 *       gaining exclusive ownership, the API will start the
 *       requested ISTWI operation and will wait for "HwTimeout"
 *       ticks for the transaction to complete.  If "Timeout"
 *       expires before gaining ownership then error
 *       #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE is returned.
 *       If "HwTimeout" expires before completing the
 *       transaction then error
 *       #HALI_ISTWI_ERROR_HRDWR_COMM_FAILED is returned.In
 *       case the latter timeout occurs, the respective ISTWI
 *       channel is reset and re-initialized and a STOP
 *       condition is also sent on that channel.
 * @note A maximum of 65535 bytes can be read using this API for
 *       channel 0. For other channels the maximum is 255 bytes.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiRead(HALI_ISTWI_CHANNEL Channel,
                                HALI_ISTWI_ADDRESS IstwiAddress,
                                U8 *PtrBlock,
                                U32 Count,
                                U32 Timeout,
                                U32 HwTimeout);


/**
 * @Name:   haliIstwiWrite()
 *
 * @Description: This API is called to write data bytes to ISTWI
 *               slave devices on the bus.
 *
 * @param Channel - The I2C channel on which the slave is
 *                connected.
 * @param IstwiAddress - The ISTWI address of the slave
 *                     peripheral.
 * @param PtrBlock - Pointer to buffer from which data will be
 *                 written to slave.
 * @param Count - The count of data bytes to be written. A
 *              maximum of 255 can be specified for channels
 *              1-11. For channel 0 the maximum is 65535 bytes.
 *
 * @param Timeout - Maximum time in ticks for which the function
 *                will wait in case the requested ISTWI channel
 *                is in use by another thread on the switch.
 * @param HwTimeout - Maximum time in ticks for which
 *          the function will wait for the hardware to signal
 *          that it has completed the ISTWI transaction.
 *
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_INITIALIZED - Channel is not
 *         initialized.
 * @retval #HALI_ISTWI_ERROR_LOST_ARB - Arbitration failure.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE - Channel is being
 *         used for another transaction.
 * @retval #HALI_ISTWI_ERROR_HRDWR_COMM_FAILED - The ISTWI controller
 *         is not responding.
 * @retval #HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE - Slave with given
 *         address does not exist.
 * @retval #HALI_ISTWI_ERROR_HW_TIMEOUT_OCCURED - The controller held the
 *         SCL line low for long duration.
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_BUFFER_PTR - Pointer passed is
 *         NULL.
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_BYTE_COUNT - A bytecount of 0 or
 *         greater than 65535 (for channel 0) or 255 (for
 *         channels 1-11) was passed.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_RELEASED - Release of
 *         channel after transaction failed.
 * @retval #HALI_ISTWI_ERROR_NAK_RX_DURING_TX_PHASE - A NAK was received
 *         during transmission.
 * @retval #HALI_ISTWI_ERROR_ZERO_MASTER_TX_LEN - A Count of 0 was
 *         specified for transmit.
 * @retval #HALI_ISTWI_STATUS_SUCCESS - The function call
 *         was successfull.
 *
 * @note The function is threadsafe.
 * @note The API first attempts to gain exclusive ownership of
 *       the supplied ISTWI channel and if the channel is busy,
 *       the API will wait at max for "Timeout" ticks.  After
 *       gaining exclusive ownership, the API will start the
 *       requested ISTWI operation and will wait for "HwTimeout"
 *       ticks for the transaction to complete.  If "Timeout"
 *       expires before gaining ownership then error
 *       #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE is returned.
 *       If "HwTimeout" expires before
 *       completing the transaction then error
 *       #HALI_ISTWI_ERROR_HRDWR_COMM_FAILED is returned.In
 *       case the latter timeout occurs, the respective ISTWI
 *       channel is reset and re-initialized and a STOP
 *       condition is also sent on that channel.
 * @note A maximum of 65535 bytes can be written using this API
 *       for channel 0. For other channels the maximum is 255
 *       bytes.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiWrite(HALI_ISTWI_CHANNEL Channel,
                                 HALI_ISTWI_ADDRESS IstwiAddress,
                                 U8 *PtrBlock,
                                 U32 Count,
                                 U32 Timeout,
                                 U32 HwTimeout);


/**
 * @Name:   haliIstwiWriteReadSequence()
 *
 * @Description: This API is called to write data byte(s)
 *              to ISTWI slave devices followed by a read data
 *              byte(s).
 *
 * @param Channel - The I2C channel on which the slave is
 *                  connected.
 * @param IstwiAddress - The ISTWI address of the slave
 *                     peripheral.
 * @param PtrWrBlock - Pointer to buffer from which data will be
 *                      written to slave.
 * @param WrCount - The count of data bytes to be written. A maximum
 *              of 255 can be specified for channels 1-11. For
 *              channel 0 the maximum is 65535 bytes.
 * @param PtrRdBlock - Pointer to buffer into which data will be
 *                      read.
 * @param RdCount - The count of data bytes to be read. A maximum
 *              of 255 can be specified for channels 1-11. For
 *              channel 0 the maximum is 65535 bytes.
 * @param Timeout - Maximum time in ticks for which the function
 *                will wait in case the requested ISTWI channel
 *                is in use by another thread on the switch.
 * @param HwTimeout - Maximum time in ticks for which
 *          the function will wait for the hardware to signal
 *          that it has completed the ISTWI transaction.
 *
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_INITIALIZED - Channel is not
 *         initialized.
 * @retval #HALI_ISTWI_ERROR_LOST_ARB - Arbitration failure.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE - Channel is being
 *         used for another transaction.
 * @retval #HALI_ISTWI_ERROR_HRDWR_COMM_FAILED - The ISTWI controller
 *         is not responding.
 * @retval #HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE - Slave with given
 *         address does not exist.
 * @retval #HALI_ISTWI_ERROR_HW_TIMEOUT_OCCURED - The controller held the
 *         SCL line low for long duration.
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_BUFFER_PTR - Pointer passed is
 *         NULL.
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_BYTE_COUNT - A bytecount of 0 or
 *         greater than 65535 (for channel 0) or 255 (for
 *         channels 1-11) was passed.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_RELEASED - Release of
 *         channel after transaction failed.
 * @retval #HALI_ISTWI_ERROR_NAK_RX_DURING_TX_PHASE - A NAK was received
 *         during transmission.
 * @retval #HALI_ISTWI_ERROR_ZERO_MASTER_TX_LEN - A Count of 0 was
 *         specified for transmit.
 * @retval #HALI_ISTWI_STATUS_SUCCESS - The function call
 *         was successfull.
 * @retval #HALI_ISTWI_ERROR_RX_UNDERRUN - Less bytes than
 *         requested were received.
 * @retval #HALI_ISTWI_ERROR_RX_OVERRRUN - More bytes than
 *         requested were received.
 *
 * @note The function is threadsafe.
 * @note The API first attempts to gain exclusive ownership of
 *       the supplied ISTWI channel and if the channel is busy,
 *       the API will wait at max for "Timeout" ticks.  After
 *       gaining exclusive ownership, the API will start the
 *       requested ISTWI operation and will wait for "HwTimeout"
 *       ticks for the transaction to complete.  If "Timeout"
 *       expires before gaining ownership then error
 *       #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE is returned.
 *       If "HwTimeout" expires before completing the
 *       transaction then error
 *       #HALI_ISTWI_ERROR_HRDWR_COMM_FAILED is returned.In
 *       case the latter timeout occurs, the respective ISTWI
 *       channel is reset and re-initialized and a STOP
 *       condition is also sent on that channel.
 * @note A maximum of 65535 bytes can be read or written using
 *       this API for channel 0. For other channels the maximum
 *       is 255 bytes.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiWriteReadSequence(HALI_ISTWI_CHANNEL Channel,
                                             HALI_ISTWI_ADDRESS IstwiAddress,
                                             U8 *PtrWrBlock,
                                             U32 WrCount,
                                             U8 *PtrRdBlock,
                                             U32 RdCount,
                                             U32 Timeout,
                                             U32 HwTimeout);

/** @Name:   haliIstwiGetStatistics()
 *
 *  @Description: This function is called to get the statistics
 *               corresponding to an ISTWI interface.
 *
 *  @param Channel - The ISTWI channel for which statistics have
 *                to be read.
 *  @param PtrStatistics - Pointer to structure instance into
 *                      which statistics will be read.
 *  @param Timeout - Maximum time in ticks for which the function
 *                will block before returning.
 *
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_BUFFER_PTR - Pointer
 *         passed as parameter is NULL.
 *  @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_INITIALIZED - Channel is not
 *         initialized.
 *  @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE - Channel is being
 *         used for another transaction.
 *  @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_RELEASED - Release of
 *         channel after transaction failed.
 *  @retval #HALI_ISTWI_STATUS_SUCCESS - Success.
 *
 *  @note The function is threadsafe and may block.
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiGetStatistics(HALI_ISTWI_CHANNEL Channel,
                                         PTR_HALI_ISTWI_STATISTICS PtrStatistics,
                                         U32 Timeout);


/** @Name:   haliIstwiClearStatistics()
 *
 *  @Description: This function is called to clear the
 *               statistics corresponding to an ISTWI interface.
 *
 *  @param Channel - The ISTWI channel for which statistics have
 *                to be cleared.
 *  @param Timeout - Maximum time in ticks for which the
 *                function will block before returning.
 *
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 *  @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_INITIALIZED - Channel is not
 *         initialized.
 *  @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE - Channel is
 *         being used for another transaction.
 *  @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_RELEASED - Release of
 *         channel after transaction failed.
 *  @retval #HALI_ISTWI_STATUS_SUCCESS - The function call
 *         was successfull.
 *
 *  @note The function is threadsafe.
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiClearStatistics(HALI_ISTWI_CHANNEL Channel,
                                           U32 Timeout);

/** @Name:   haliResetIstwiHw()
 *
 *  @Description: This function resets the ISTWI hardware.
 *
 *  @param Channel - The ISTWI channel, the SCL line of
 *                which is being sensed.
 *
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 *  @retval #HALI_ISTWI_STATUS_SUCCESS - The interface was
 *         successfully reset.
 *
 *  @note Make sure to call haliIstwiInitChannel() if ISTWI
 *       APIs are to be called again after Reset.
 ****************************************************************************/
HALI_ISTWI_STATUS haliResetIstwiHw(HALI_ISTWI_CHANNEL Channel);


/**
 * @Name:   haliIstwiDefaultHwTimeout()
 *
 * @Description: This function is obtain the default hardware timeout
 *
 * @param Channel - The ISTWI channel for which the hardware timeout applies.
 *
 * @returns #U32 Timeout value in ticks. 0 indicates Invalid Channel Input.
 *
 *****************************************************************************/
U32 haliIstwiDefaultHwTimeout(HALI_ISTWI_CHANNEL Channel);

/**
 * @Name: haliIstwiGetRateMode()
 *
 * @Description: Get data rate mode of an ISTWI channel.
 *
 * @param Channel - ISTWI channel being read.
 * @param PtrDataRateMode - Pointer for holding current configured
 *                          I2C speed between standard mode (100kbps)
 *                          or fast mode (400kbps).
 *
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 * @retval #HALI_ISTWI_STATUS_SUCCESS - The function call
 *         was successful.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiGetRateMode( HALI_ISTWI_CHANNEL Channel,
                                        PTR_HALI_ISTWI_DATA_RATE_MODE PtrDataRateMode );

/**
 * @Name:   haliIstwiCheckBusSdaStuck()
 *
 * @Description: This routine checks if SDA bus is stuck.
 *
 * @param Channel - The ISTWI channel that is about to be used.
 *
 * @retval  TRUE  - The bus is stuck.
 * @retval  FALSE - The bus is not stuck.
 *
 *****************************************************************************/
BOOL haliIstwiCheckBusSdaStuck(HALI_ISTWI_CHANNEL Channel);

/**
 * @Name:   haliIstwiSdaStuckRecover()
 *
 * @Description: This function implements recovering from I2C SDA stuck condition.
 *
 * @param Channel - ISTWI channel being configured.
 *
 * @retval TRUE   Recovery is successful
 * @retval FALSE  Recovery failed
 *
 * Note: This function should be called if SDA stuck condition is identified
 *****************************************************************************/
BOOL haliIstwiSdaStuckRecover(HALI_ISTWI_CHANNEL Channel);



/**
 * @Name:   haliIstwiReserveChannel()
 *
 * @Description: This API allows a channel to be reserved for
 * exclusive use across multiple ISTWI function calls.  The reservation is
 * held until specifically released.
 *
 * @param Channel - ISTWI channel to be reserved
 *
 * @param Timeout - Maximum time in ticks for which the
 *                function will block before returning.
 *
 * @return #HALI_ISTWI_STATUS
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiReserveChannel( HALI_ISTWI_CHANNEL Channel,
                                           U32 Timeout );

/**
 * @Name:   haliIstwiReleaseChannel()
 *
 * @Description: This API releases a previously reserved channel
 * allowing other threads to use the channel.
 *
 * @param Channel - ISTWI channel to be released
 *
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_OWNED - Channel is not owned by calling thread.
 *
 * @retval #HALI_ISTWI_ERROR_ISR_TIMER_THREAD - Call was made from ISR or Timer thread.
 *
 * @retval #HALI_ISTWI_STATUS_SUCCESS - Call completed successfully.
 *
 * @retval #HALI_ISTWI_ERROR_INTERNAL - Internal ISTWI error.
 *
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI channel not implemented.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiReleaseChannel( HALI_ISTWI_CHANNEL Channel );


/**
 * @Name:   haliIstwiWriteNoStop()
 *
* @Description: This API is called to write data bytes to ISTWI
 *               slave devices on the bus.  The transaction is
 *               not terminated with a STOP, even if
 *               an error such as
 *               HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE or
 *               HALI_ISTWI_ERROR_NAK_RX_DURING_TX_PHASE occurs.
 *               User code should generate the STOP as
 *               appropriate.
 *
 * @param Channel - The I2C channel on which the slave is
 *                connected.
 * @param IstwiAddress - The ISTWI address of the slave
 *                     peripheral.
 * @param PtrBlock - Pointer to buffer from which data will be
 *                 written to slave.
 * @param Count - The count of data bytes to be written (A
 *              maximum of 255 can be specified).
 * @param Timeout - Maximum time in ticks for which the function
 *                will wait in case the requested ISTWI channel
 *                is in use by another thread on the switch.
 * @param HwTimeout - Maximum time in ticks for which
 *          the function will wait for the hardware to signal
 *          that it has completed the ISTWI transaction.
 *
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_INITIALIZED - Channel is not
 *         initialized.
 * @retval #HALI_ISTWI_ERROR_LOST_ARB - Arbitration failure.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE - Channel is being
 *         used for another transaction.
 * @retval #HALI_ISTWI_ERROR_HRDWR_COMM_FAILED - The ISTWI controller
 *         is not responding.
 * @retval #HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE - Slave with given
 *         address does not exist.
 * @retval #HALI_ISTWI_ERROR_HW_TIMEOUT_OCCURED - The controller held the
 *         SCL line low for long duration.
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_BUFFER_PTR - Pointer passed is
 *         NULL.
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_BYTE_COUNT - A bytecount of
 *         0 or greater than 255 was passed.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_RELEASED - Release of
 *         channel after transaction failed.
 * @retval #HALI_ISTWI_ERROR_NAK_RX_DURING_TX_PHASE - A NAK was received
 *         during transmission.
 * @retval #HALI_ISTWI_ERROR_ZERO_MASTER_TX_LEN - A Count of 0 was
 *         specified for transmit.
 * @retval #HALI_ISTWI_STATUS_SUCCESS - The function call
 *         was successfull.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiWriteNoStop(
    HALI_ISTWI_CHANNEL Channel,
    HALI_ISTWI_ADDRESS IstwiAddress,
    U8 *PtrBlock,
    U32 Count,
    U32 Timeout,
    U32 HwTimeout);


/**
 * @Name:   haliIstwiReadNoStop()
 *
 * @Description: This API is called to read data from ISTWI
 *               slave devices on the bus.  The transaction is
 *               not terminated with a STOP condition, even if
 *               an error such as
 *               HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE or
 *               HALI_ISTWI_ERROR_NAK_RX_DURING_TX_PHASE occurs.
 *               User code should generate the STOP as
 *               appropriate.
 *
 * @param Channel - The I2C channel on which the slave is
 *                connected.
 * @param IstwiAddress - The ISTWI address of the slave
 *                     peripheral.
 * @param PtrBlock - Pointer to buffer into which data will be
 *                 read.
 * @param Count - The count of data bytes to be read (A maximum
 *              of 255 can be specified).
 * @param Timeout - Maximum time in ticks for which the function
 *                will wait in case the requested ISTWI channel
 *                is in use by another thread on the switch.
 * @param HwTimeout - Maximum time in ticks for which
 *          the function will wait for the hardware to signal
 *          that it has completed the ISTWI transaction.
 *
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_INITIALIZED - Channel is not
 *         initialized.
 * @retval #HALI_ISTWI_ERROR_LOST_ARB - Arbitration failure.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE - Channel is being
 *         used for another transaction.
 * @retval #HALI_ISTWI_ERROR_HRDWR_COMM_FAILED - The ISTWI controller
 *         is not responding.
 * @retval #HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE - Slave
 *         with given address does not exist.
 * @retval #HALI_ISTWI_ERROR_HW_TIMEOUT_OCCURED - The controller
 *         held the SCL line low for long duration.
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_BUFFER_PTR - Pointer passed is
 *         NULL.
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_BYTE_COUNT - A bytecount of 0 or
 *         greater than 255 was passed.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_RELEASED - Release of
 *         channel after transaction failed.
 * @retval #HALI_ISTWI_STATUS_SUCCESS - The function call
 *         was successfull.
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiReadNoStop(
    HALI_ISTWI_CHANNEL Channel,
    HALI_ISTWI_ADDRESS IstwiAddress,
    U8 *PtrBlock,
    U32 Count,
    U32 Timeout,
    U32 HwTimeout);


/**
 * @Name:   haliIstwiStop()
 *
 * @Description: This API generates a STOP condition on
 *               specified Channel.
 *
 * @param Channel - The I2C channel to generate the STOP
 *                condition.
 * @param Timeout - Maximum time in ticks for which the function
 *                will wait in case the requested ISTWI channel
 *                is in use by another thread on the switch.
 * @param HwTimeout - Maximum time in ticks for which
 *          the function will wait for the hardware to signal
 *          that it has completed the ISTWI transaction.
 *
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_INITIALIZED - Channel is not
 *         initialized.
 * @retval #HALI_ISTWI_ERROR_LOST_ARB - Arbitration failure.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE - Channel is being
 *         used for another transaction.
 * @retval #HALI_ISTWI_ERROR_HRDWR_COMM_FAILED - The ISTWI controller
 *         is not responding.
 * @retval #HALI_ISTWI_ERROR_HW_TIMEOUT_OCCURED - The controller
 *         held the SCL line low for long duration.
 * @retval #HALI_ISTWI_STATUS_SUCCESS - The function call
 *         was successful.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiStop(
    HALI_ISTWI_CHANNEL Channel,
    U32 Timeout,
    U32 HwTimeout);


/**
 * @Name: haliIstwiLoaderInitChannel()
 *
 * @Description: Initializes an ISTWI channel for use on the
 *             bootloader context.
 *
 * @param Channel - ISTWI channel to be initialized.
 *
 * @return HALI_ISTWI_STATUS
 *
 * @note This function must be called before performing any
 *       operation on an ISTWI channel on the bootloader
 *       context.
 * @note This function initializes the ISTWI channel in standard
 *       data rate mode by default. If fast mode is desired, it
 *       can be set with haliIstwiLoaderSetRateMode(). The speed
 *       change only takes effect if it is set before the
 *       channel is initialized.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiLoaderInitChannel( HALI_ISTWI_CHANNEL Channel );


/**
 * @Name: haliIstwiLoaderSetRateMode()
 *
 * @Description: Sets the data rate mode for an ISTWI channel.
 *
 * @param Channel - ISTWI channel being configured.
 * @param DataRateMode - Select speed between standard mode
 *              (100kbps) or fast mode (400kbps).
 *
 * @return HALI_ISTWI_STATUS
 *
 * @note This function must be called before initializing the
 *       channel with haliIstwiLoaderInitChannel() for the speed
 *       setting to take effect.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiLoaderSetRateMode( HALI_ISTWI_CHANNEL Channel,
                                              HALI_ISTWI_DATA_RATE_MODE DataRateMode );


/**
 * @Name:   haliSmbusRead()
 *
 * @Description: This API is called to read data from SMBus slave devices on
 *               bus
 *
 * @param Channel - The I2C channel on which the slave is connected.
 * @param IstwiAddress - The ISTWI address of the slave peripheral.
 * @param PtrBlock - Pointer to buffer into which data will be read.
 * @param Count - The count of data bytes to be read. A maximum of 255 can be
 *                specified for channels 1-11. For channel 0 the maximum is
 *                65535 bytes.
 * @param Timeout - Maximum time in ticks for which the function will wait in
 *                 case the requested ISTWI channel is in use by another thread
 *                 on the switch.
 * @param HwTimeout - Maximum time in ticks for which the function will wait
 *                   for the hardware to signal that it has completed the ISTWI
 *                   transaction.
 * @param PtrSmbusParams - SMBus specific parameters to program the I2C HW
 *
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel number not
 *         supported.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_INITIALIZED - Channel is not
 *         initialized.
 * @retval #HALI_ISTWI_ERROR_LOST_ARB - Arbitration failure.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE - Channel is being used
 *         for another transaction.
 * @retval #HALI_ISTWI_ERROR_HRDWR_COMM_FAILED - The ISTWI controlleris not
 *         responding.
 * @retval #HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE - Slave with given
 *         address does not exist.
 * @retval #HALI_ISTWI_ERROR_HW_TIMEOUT_OCCURED - The controller held the
 *         SCL line low for long duration.
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_BUFFER_PTR - Pointer passed is NULL.
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_BYTE_COUNT - A bytecount of 0 or greater
 *         255 was passed.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_RELEASED - Release of channel after
 *         transaction failed.
 * @retval #HALI_ISTWI_IBML_TLOW_MEXT_TIMEOUT - Timeout due to master extending
 *         clock low
 * @retval #HALI_ISTWI_IBML_TIMEOUT - Timeout due to other device on I2C bus
 *         extending clock low
 * @retval #HALI_ISTWI_PEC_READ_ERROR - I2C HW detected PEC error while reading
 *         the data
 * @retval #HALI_ISTWI_STATUS_SUCCESS - The function call was successfull.
 *
 * @note This function is threadsafe. It may block, so it should only be
 *       called in thread context.
 * @note The API first attempts to gain exclusive ownership of the supplied
 *       ISTWI channel and if the channel is busy,the API will wait at max for
 *       "Timeout" ticks.  After gaining exclusive ownership, the API will
 *       start the requested ISTWI operation and will wait for "HwTimeout"
 *       ticks for the transaction to complete.  If "Timeout" expires before
 *       gaining ownership then error #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE
 *       is returned. If "HwTimeout" expires before completing the transaction
 *       then error #HALI_ISTWI_ERROR_HRDWR_COMM_FAILED is returned. Incase the
 *       latter timeout occurs, the respective ISTWI channel is reset and
 *       re-initialized and a STOP condition is also sent on that channel.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliSmbusRead( HALI_ISTWI_CHANNEL Channel,
                                 HALI_ISTWI_ADDRESS IstwiAddress,
                                 U8 *PtrBlock,
                                 U32 Count,
                                 U32 Timeout,
                                 U32 HwTimeout,
                                 PTR_HAL_ISTWI_SMBUS_PARAMS PtrSmbusParams );

/**
 * @Name:   haliSmbusWrite()
 *
 * @Description: This API is called to write data bytes to SMBus
 *               slave devices on the bus.
 *
 * @param Channel - The I2C channel on which the slave is connected.
 * @param IstwiAddress - The ISTWI address of the slave peripheral.
 * @param PtrBlock - Pointer to buffer from which data will be written to
 *                   slave.
 * @param Count - The count of data bytes to be read. A maximum of 255 can be
 *                specified for channels 1-11. For channel 0 the maximum is
 *                65535 bytes.
 * @param Timeout - Maximum time in ticks for which the function will wait in
 *                 case the requested ISTWI channel is in use by another thread
 *                 on the switch.
 * @param HwTimeout - Maximum time in ticks for which the function will wait
 *                   for the hardware to signal that it has completed the ISTWI
 *                   transaction.
 * @param PtrSmbusParams - SMBus specific parameters to program the I2C HW
 *
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel number not
 *         supported.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_INITIALIZED - Channel is not
 *         initialized.
 * @retval #HALI_ISTWI_ERROR_LOST_ARB - Arbitration failure.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE - Channel is being used
 *         for another transaction.
 * @retval #HALI_ISTWI_ERROR_HRDWR_COMM_FAILED - The ISTWI controlleris not
 *         responding.
 * @retval #HALI_ISTWI_ERROR_NAK_RX_DURING_ADDR_PHASE - Slave with given
 *         address does not exist.
 * @retval #HALI_ISTWI_ERROR_HW_TIMEOUT_OCCURED - The controller held the
 *         SCL line low for long duration.
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_BUFFER_PTR - Pointer passed is NULL.
 * @retval #HALI_ISTWI_ERROR_ILLEGAL_BYTE_COUNT - A bytecount of 0 or greater
 *         255 was passed.
 * @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_RELEASED - Release of channel after
 *         transaction failed.
 * @retval #HALI_ISTWI_ERROR_NAK_RX_DURING_TX_PHASE - A NAK was received during
 *         transmission.
 * @retval #HALI_ISTWI_ERROR_ZERO_MASTER_TX_LEN - A Count of 0 was specified
 *         for  transmit.
 * @retval #HALI_ISTWI_IBML_TLOW_MEXT_TIMEOUT - Timeout due to master extending
 *         clock low
 * @retval #HALI_ISTWI_IBML_TIMEOUT - Timeout due to other device on I2C bus
 *         extending clock low
 * @retval #HALI_ISTWI_STATUS_SUCCESS - The function call
 *         was successfull.
 *
 * @note This function is threadsafe. It may block, so it should only be
 *       called in thread context.
 * @note The API first attempts to gain exclusive ownership of the supplied
 *       ISTWI channel and if the channel is busy,the API will wait at max for
 *       "Timeout" ticks.  After gaining exclusive ownership, the API will
 *       start the requested ISTWI operation and will wait for "HwTimeout"
 *       ticks for the transaction to complete.  If "Timeout" expires before
 *       gaining ownership then error #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE
 *       is returned. If "HwTimeout" expires before completing the transaction
 *       then error #HALI_ISTWI_ERROR_HRDWR_COMM_FAILED is returned. Incase the
 *       latter timeout occurs, the respective ISTWI channel is reset and
 *       re-initialized and a STOP condition is also sent on that channel.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliSmbusWrite( HALI_ISTWI_CHANNEL Channel,
                                  HALI_ISTWI_ADDRESS IstwiAddress,
                                  U8 *PtrBlock,
                                  U32 Count,
                                  U32 Timeout,
                                  U32 HwTimeout,
                                  PTR_HAL_ISTWI_SMBUS_PARAMS PtrSmbusParams );

/** @} */
#endif // !defined _HALI_ISTWI_M_H_

