/***************************************************************************
 *                                                                         *
 *  (c) 2008-2021 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliIstwiS.h
 *          Title:  'Cobra' ISTWI slave API
 *     Programmer:  Narender Mehra
 *  Creation Date:  November 12, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  12/27/21  KB    DCSG01091405: Port DCSG00919376
 *                  Updated haliIstwiSlaveReceive API comments.
 *  12/23/21  KB    DCSG01091398: Port DCSG00242592
 *                  Added new API haliIstwiReleaseSendHandle().
 *  12/07/21  KB    DCSG01091407: Port DCSG01020241
 *                  Updated haliIstwiSlaveSend() header comment.
 *  11/29/21  KB   	DCSG01083012: Port DCSG00112595
 *                  Added enum for SLAVE transfer direction.
 *  09/06/21  KB    DCSG00948052: Add SMBus support
 *  03/04/21  KB    DCSG00917483: Add I2C API to release slave handle
 *  05/30/19  VP    PEXSW-1204: Add Doxygen module description
 *  08/13/14  SVN   SCGCQ00738755: Copyright header updated.
 *  04/29/14  KAM   SCGCQ00642835: Resolve various ISTWI init and slave issues.
 *  07/19/13  AKS   ER SCGCQ00418657: Updated doxygen documentation.
 *  03/26/13  CDH   SCGCQ00412063: Modified istwi channel declaration inside
 *                  struct to always be a byte regardless of compiler.
 *  01/16/13  KA    SCGCQ00378291: Fixed doxygen warning in funtion header of
 *                  PTR_HALI_ISTWI_SLAVE_CALLBACK() by adding comments in
 *                  enum HALI_ISTWI_SLAVE_OEM_STATUS
 *  12/03/12  JM    ER SCGCQ00315392 - Added Istwi Slave Callback notification
 *                  method to the caller application. See haliIstwiSlaveRegApp().
 *  10/10/12  AKS   SCGCQ00316357 - Updated function headers as per code.
 *  07/07/11  VCP   Defect SCGCQ00204155: Added return type
 *                  HALI_ISTWI_ERROR_ILLEGAL_BYTE_COUNT for haliIstwiSlaveReceive.
 *  11/12/10  DJG   Added haliIstwiSlaveInit as an exported API for fwInit.
 *  02/10/10  NM    Defect SCGCQ00084663 - Null pointer check during
 *                  registration of slave address with an ISTWI interface.
 *  03/11/09  NM    Defect SCGCQ00068288 - removing a data structure
 *                  and moving a function prototype to another file.
 *  12/18/08  NM    Added spport for zero buffer during registration
 *                  and incorporated changes resulting from review comments.
 *  11/12/08  NM    Initial version.
 *
 *
 * Description
 * ------------
 *  This file contains the function prototypes and data types to use
 *  ISTWI slave API.
 *
 *-------------------------------------------------------------------------
 */
#if !defined _HALI_ISTWI_S_H_
#define _HALI_ISTWI_S_H_

/** @addtogroup haliIstwiSlave ISTWI Slave API
 *
 * This contains the function prototypes and data type definitions
 * specific to ISTWI Slave
 *
 *  @{ */

/** Structure denoting an ISTWI Slave Handle.
 */
typedef struct _HALI_ISTWI_SLAVE_HANDLE
{
    /** ISTWI Channel */
    HALI_ISTWI_CHANNEL Channel :8;
    /** Reserved */
    U32 Reserved :24;
    /** ISTWI Channel Slave Number */
    U32 SlaveNumber;
    /** ISTWI Master Read Handle */
    U32 ReadCurrentActiveTag;
    /** Pointer to Tx Buffer */
    PU8 PtrTxBuffer;
    /** Size of Tx Buffer */
    U32 SizeOfTxBuffer;
    /** Actual length of data transmitted */
    U32 TxDataLen;
    /** Data transfer direction.#TRUE indicates
     *  master write(i.e. IN) and #FALSE indicates
     *  master read(i.e. OUT).
     */
    BOOL DataXferDirection :1;
    /** Repeated start condition */
    BOOL IsRepeatedStart :1;
    /** General Call */
    BOOL IsGeneralCall :1;
} HALI_ISTWI_SLAVE_HANDLE, *PTR_HALI_ISTWI_SLAVE_HANDLE;

/** Enumeration identifying Slave transfer direction.
 */
typedef enum _HALI_ISTWI_SLAVE_XFER_DIR
{
    HALI_ISTWI_SLAVE_XFER_DIR_WRITE = 0,   /**< Slave write */
    HALI_ISTWI_SLAVE_XFER_DIR_READ  = 1    /**< Slave read  */
} HALI_ISTWI_SLAVE_XFER_DIR;


/** Enumeration identifying OEM status. OEM returns status to
 *  Istwi Slave.
 */
typedef enum _HALI_ISTWI_SLAVE_OEM_STATUS
{
    HALI_ISTWI_SLAVE_OEM_SUCCESS = 0,   /**< Success */
    HALI_ISTWI_SLAVE_OEM_FAILURE        /**< Failure */
} HALI_ISTWI_SLAVE_OEM_STATUS;


/** @Name:  PTR_HALI_ISTWI_SLAVE_CALLBACK
 *
 *  @Description: This function is a Callback function
 *              registered by the caller for a particular
 *              IstwiSlave address and invoked by Istwi Slave
 *              Interrupt Service Routine(ISR) to notify the
 *              application that a TX/RX interrupt needs to be
 *              processed. Callback allows OEM code to be called
 *              so that Istwi Slave RX/TX interrupt can be
 *              processed in a  platform specific manner. The
 *              callback mechanism will allow the OEM more
 *              flexibility to design how many threads are
 *              required to process the Istwi Slave RX/TX
 *              interrupts.
 *              NOTE: OEM is responsible for coding this
 *              routine.
 *              NOTE: Callback will run in ISR context so
 *              function needs to be kept small, execute quickly
 *              and not call any blocking functions or
 *              functions that contain blocking functions.
 *
 *  @param PtrInterruptInfo - Pointer to structure containing
 *              information about the Istwi Slave interrupt that
 *              application needs to process. It includes
 *              information such as direction, if communication
 *              is of type General Call, and if it's a repeated
 *              start.
 *
 *  @retval #HALI_ISTWI_SLAVE_OEM_SUCCESS
 *  @retval #HALI_ISTWI_SLAVE_OEM_FAILURE
 *
 *****************************************************************************/
typedef HALI_ISTWI_SLAVE_OEM_STATUS
    (* PTR_HALI_ISTWI_SLAVE_CALLBACK)( PTR_HALI_ISTWI_SLAVE_HANDLE PtrInterruptInfo );

/** @Name:   haliIstwiSlaveRegApp()
 *
 *  @Description: This API is called by an application for
 *             registering a slave ISTWI address with a given
 *             ISTWI interface and also to associate a receive
 *             buffer with it for holding data sent by an ISTWI
 *             master for the given slave address.
 *
 *  @param Channel - ISTWI slave interface.
 *  @param Address - ISTWI address of the slave device which
 *                the application wants to register.
 *  @param PtrRxBuffer - Pointer to an optional receive buffer
 *                or NULL if no receive buffer is supplied.
 *  @param SizeOfRxBuffer - Size in bytes of PtrRxBuffer or
 *                0 if PtrRxBuffer is NULL.
 *  @param IsGeneralCallSupported  -  #TRUE to indicate if I2C
 *                general call is supported. #FALSE otherwise.
 *  @param PtrNotificationFn - An optional callback function to
 *             notify application that the Istwi Slave RX/TX
 *             interrupt needs to be processed. Null value
 *             indicates the caller will invoke
 *             haliIstwiSlaveOpenAccept() function to notify
 *             caller when Istwi Slave RX/TX interrupts need to
 *             be processed. If not NULL then this function will
 *             be called to handle processing the
 *             Istwi Slave Interrupt.
 *
 *  @retval #HALI_ISTWI_ERROR_ADDR_ALREADY_REGISTERED - The
 *         given ISTWI slave address is already registered.
 *  @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE - Channel is
 *         being used for another transaction.
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_BUFFER_PTR - General call
 *          support is sought but NULL rx-buffer pointer passed.
 *  @retval #HALI_ISTWI_ERROR_INTERNAL - Operation could not be
 *          completed because of internal error.
 *  @retval #HALI_ISTWI_STATUS_SUCCESS - The function call was
 *         successfull.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiSlaveRegApp( HALI_ISTWI_CHANNEL Channel,
                                        HALI_ISTWI_ADDRESS Address,
                                        PU8 PtrRxBuffer,
                                        U32 SizeOfRxBuffer,
                                        U32 IsGeneralCallSupported,
                                        PTR_HALI_ISTWI_SLAVE_CALLBACK PtrNotificationFn );


/** @Name:   haliSmbusSlaveRegApp()
 *
 *  @Description: This API is called by an application for
 *             registering a slave ISTWI address with a given
 *             ISTWI interface and also to associate a receive
 *             buffer with it for holding data sent by an ISTWI
 *             master for the given slave address.
 *
 *  @param Channel - ISTWI slave interface.
 *  @param Address - ISTWI address of the slave device which
 *                the application wants to register.
 *  @param PtrRxBuffer - Pointer to an optional receive buffer
 *                or NULL if no receive buffer is supplied.
 *  @param SizeOfRxBuffer - Size in bytes of PtrRxBuffer or
 *                0 if PtrRxBuffer is NULL.
 *  @param IsGeneralCallSupported  -  #TRUE to indicate if I2C
 *                general call is supported. #FALSE otherwise.
 *  @param PtrNotificationFn - An optional callback function to
 *             notify application that the Istwi Slave RX/TX
 *             interrupt needs to be processed. Null value
 *             indicates the caller will invoke
 *             haliIstwiSlaveOpenAccept() function to notify
 *             caller when Istwi Slave RX/TX interrupts need to
 *             be processed. If not NULL then this function will
 *             be called to handle processing the
 *             Istwi Slave Interrupt.
 *  @param PtrSlaveSmbusParams  -  SMBus paramters to pass to
 *                I2C Hardware
 *  @retval #HALI_ISTWI_ERROR_ADDR_ALREADY_REGISTERED - The
 *         given ISTWI slave address is already registered.
 *  @retval #HALI_ISTWI_ERROR_CHANNEL_NOT_AVAILABLE - Channel is
 *         being used for another transaction.
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_BUFFER_PTR - General call
 *          support is sought but NULL rx-buffer pointer passed.
 *  @retval #HALI_ISTWI_ERROR_INTERNAL - Operation could not be
 *          completed because of internal error.
 *  @retval #HALI_ISTWI_STATUS_SUCCESS - The function call was
 *         successfull.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliSmbusSlaveRegApp( HALI_ISTWI_CHANNEL Channel,
                                        HALI_ISTWI_ADDRESS Address,
                                        PU8 PtrRxBuffer,
                                        U32 SizeOfRxBuffer,
                                        U32 IsGeneralCallSupported,
                                        PTR_HALI_ISTWI_SLAVE_CALLBACK PtrNotificationFn,
                                        PTR_HAL_ISTWI_SMBUS_PARAMS PtrSlaveSmbusParams );


/** @Name:   haliIstwiSlaveUnRegApp()
 *
 *  @Description: This API is called by an application for
 *             unregistering a slave ISTWI address with a given
 *             ISTWI interface.
 *
 *  @param Channel - ISTWI slave interface.
 *  @param Address - The ISTWI address of the slave device which
 *                the application wants to unregister.
 *
 *  @retval #HALI_ISTWI_ERROR_ADDR_NOT_REGISTERED - The given
 *         ISTWI slave address is not registered with the given
 *         channel.
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 *  @retval #HALI_ISTWI_ERROR_INTERNAL - Operation could not be
 *          completed because of internal error.
 *  @retval #HALI_ISTWI_STATUS_SUCCESS - The function call was
 *         successfull.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiSlaveUnRegApp( HALI_ISTWI_CHANNEL Channel,
                                          HALI_ISTWI_ADDRESS Address );

/** @Name:   haliIstwiOpenAccept()
 *
 *  @Description: This API is called to wait until an ISTWI
 *             master device starts a read or write
 *             transaction.
 *             The open accept call might not wait if there is already
 *             a pending ISTWI transaction.
 *             The direction of transaction (read or write) is notified
 *             to the application once this function returns.
 *
 *  @param Channel - ISTWI slave interface.
 *  @param Address - The ISTWI address of the slave ISTWI device.
 *  @param PtrDataXferDirection - Function returns #TRUE via this parameter
 *                   for an ISTWI slave read transaction. It returns #FALSE for
 *                   ISTWI slave write transaction. Pointer
 *                   supplied must not be NULL.
 *  @param PtrIsRepeatedStart - This function returns #TRUE via this parameter,
 *                   if ISTWI master has requested a repeated start
 *                   transaction. Its value is #FALSE otherwise.
 *                   Pointer supplied must not be NULL.
 *  @param PtrIsGeneralCall  - Function returns #TRUE via this parameter,
 *                   if this is a general call. Its value is #FALSE otherwise.
 *                   Pointer supplied must not be NULL.
 *  @param PtrSlaveHandle - Function returns pointer to ISTWI slave handle
 *                   via this parameter. It must not be null.
 *  @param Timeout - Maximum time in ticks for which the
 *                   function will block before returning.
 *
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_SLAVE_ADDRESS - Slave
 *         address passed is not valid i.e, not previously
 *         registered by the application on designated ISTWI
 *         interface.
 *  @retval #HALI_ISTWI_ERROR_INVALID_PARAMETER - Invalid parameter
 *         passed as function argument.
 *  @retval #HALI_ISTWI_ERROR_INTERNAL - Operation could not be
 *          completed because of internal error.
 *  @retval #HALI_ISTWI_OPENACCEPT_TIMEOUT - No data was received before
 *          the user specified Timeout was reached.
 *  @retval #HALI_ISTWI_STATUS_SUCCESS - The function call was successful.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiOpenAccept( HALI_ISTWI_CHANNEL Channel,
                                       HALI_ISTWI_ADDRESS Address,
                                       U32 *PtrDataXferDirection,
                                       U32 *PtrIsRepeatedStart,
                                       U32 *PtrIsGeneralCall,
                                       PTR_HALI_ISTWI_SLAVE_HANDLE *PtrSlaveHandle,
                                       U32 Timeout );

/** @Name:   haliIstwiSlaveReceive()
 *
 *  @Description: This API is called to read data from ISTWI
 *               master devices on the bus. The API does not return
 *               unless SizeOfData bytes are copied to PtrRdBuffer or
 *               ISTWI transaction is completed or terminated.
 *
 *  @param PtrSlaveHandle - Pointer to ISTWI slave handle. It must not be null.
 *  @param PtrRdBuffer - Function returns data received, by storing it
 *                      to receive buffer pointed by this parameter.
 *                      It must not be NULL.
 *  @param SizeOfData - The size of data (in bytes) for which
 *                      the application has allocated the read buffer.
 *  @param PtrRxDataLen - Returns the number of bytes received
 *                      in PtrRdBuffer and the supplied pointer may
 *                      not be NULL.
 *  @param PtrIsReadComplete - Function returns #TRUE via this parameter,
 *                      if read transaction has completed. Its value is #FALSE
 *                      otherwise. Pointer supplied must not be NULL.
 *
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_BUFFER_PTR - Pointer
 *         passed is NULL.
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_BYTE_COUNT - Zero buffer size.
 *  @retval #HALI_ISTWI_ERROR_INVALID_PARAMETER - Invalid parameter
 *         passed as function argument.
 *  @retval #HALI_ISTWI_STATUS_SUCCESS - Operation completed successfully.
 *
 *
 *  @note   If PtrIsReadComplete flag is set, API also releases PtrSlaveHandle.
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiSlaveReceive( PTR_HALI_ISTWI_SLAVE_HANDLE PtrSlaveHandle,
                                         PU8 PtrRdBuffer,
                                         U32 SizeOfData,
                                         U32 *PtrRxDataLen,
                                         U32 *PtrIsReadComplete );

/** @Name:   haliIstwiSlaveSend()
 *
 *  @Description: This API is called to transmit data to ISTWI
 *             master devices on the bus.
 *
 *  @param PtrSlaveHandle - Pointer to ISTWI slave handle. It must not be null.
 *  @param PtrWrBuffer - Function reads data to be transmitted
 *                    from buffer pointed by this parameter.
 *                    It must not be NULL.
 *  @param SizeOfData - The size of data (in bytes) that is to
 *                    be transmitted.
 *  @param PtrActXmitDataLen - Function returns length of data
 *                    that is actually transmitted via this
 *                    parameter. Supplied pointer must not be NULL.
 *  @param PtrIsWriteComplete - Function returns #TRUE via this parameter,
 *                      if write transaction has completed. Its value is #FALSE
 *                      otherwise. Pointer supplied must not be NULL.
 *
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_BUFFER_PTR - Pointer
 *         passed is NULL.
 *  @retval #HALI_ISTWI_ERROR_READ_ACCESS_TIMEOUT_OCCURED -
 *         Master needed data and wait timer expired.
 *  @retval #HALI_ISTWI_ERROR_INVALID_PARAMETER - Invalid parameter
 *         passed as function argument.
 *  @retval #HALI_ISTWI_ERROR_INTERNAL - Operation could not be
 *          completed because of internal error.
 *  @retval #HALI_ISTWI_ERROR_INVALID_SLAVE_NUMBER - Invalid slave number
 *          passed.
 *  @retval #HALI_ISTWI_SLAVE_SEND_TERMINATED - Slave send is terminated
 *          as a result of ISTWI HW reset when ISTWI master module
 *          experiences HW timeout.
 *  @retval #HALI_ISTWI_MORE_DATA_EXPECTED - Master expecting more data.
 *  @retval #HALI_ISTWI_STATUS_SUCCESS - The function call
 *          was successfull.
 *
 *  @note   The slave handle is released by this API except in case of
 *          of a return status of HALI_ISTWI_MORE_DATA_EXPECTED.
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiSlaveSend( PTR_HALI_ISTWI_SLAVE_HANDLE PtrSlaveHandle,
                                      PU8 PtrWrBuffer,
                                      U32 SizeOfData,
                                      U32 *PtrActXmitDataLen,
                                      U32 *PtrIsWriteComplete );

/** @Name:   haliIstwiReleaseSendHandle()
 *
 *  @Description: This API is called to release the send handle when there is
 *             no more data to send.
 *
 *  @param PtrSlaveHandle - Pointer to ISTWI slave handle. It must not be null.
 *
 *  @retval #HALI_ISTWI_ERROR_INVALID_PARAMETER - PtrSlaveHandle is NULL.
 *  @retval #HALI_ISTWI_UNEXPECTED_HANDLE_RELEASE - Unexpected handle release
 *          as no handle was allocated.
 *  @retval #HALI_ISTWI_UNEXPECTED_SLAVE_XFER_DIR - Input handle is not a send
 *          handle.
 *  @retval #HALI_ISTWI_STATUS_SUCCESS - The function call successfull.
 *
 *  @note   The API shall be used to release slave handle in case no more data
 *          is to be sent in response to a return status of
 *          HALI_ISTWI_MORE_DATA_EXPECTED by haliIstwiSlaveSend().
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiReleaseSendHandle( PTR_HALI_ISTWI_SLAVE_HANDLE PtrSlaveHandle );


/** @Name:   haliIstwiSetDummyByte()
 *
 *  @Description: This API is called to set dummy byte for an
 *             ISTWI channel.
 *
 *  @param Channel - ISTWI slave interface.
 *  @param DummyByte - The value of dummy byte to be set.
 *
 *  @retval #HALI_ISTWI_ERROR_ILLEGAL_CHANNEL - ISTWI Channel
 *         number not supported.
 *  @retval #HALI_ISTWI_STATUS_SUCCESS - The function call
 *         was successfull.
 *
 *****************************************************************************/
HALI_ISTWI_STATUS haliIstwiSetDummyByte( HALI_ISTWI_CHANNEL Channel,
                                         U8 DummyByte );

/** @Name:   halIstwiReleaseSlaveHandle()
 *
 *  @Description: This API deallocates memory for an ISTWI slave handle.
 *
 *  @return HALI_ISTWI_STATUS_SUCCESS on success and HALI_ISTWI_STATUS error
 *          code otherwise
 ****************************************************************************/
HALI_ISTWI_STATUS halIstwiReleaseSlaveHandle( PTR_HALI_ISTWI_SLAVE_HANDLE PtrSlaveHandle);

/** @} */
#endif // !defined _HALI_ISTWI_S_H_

