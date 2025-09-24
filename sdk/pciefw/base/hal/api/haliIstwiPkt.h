/***************************************************************************
 *                                                                         *
 *  (c) 2012-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliIstwiPkt.h
 *          Title:  ISTWI Packetization API
 *     Programmer:  Jeff Mattson
 *  Creation Date:  March 27, 2012
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/29/19  VP    PEXSW-1204: Add Doxygen module description
 *  08/29/16  BP    SCGCQ01170352: Updated naming for Atlas.
 *  04/19/16  BP    SCGCQ01051249: Cleaned up Doxygen tags.
 *  04/19/16  BP    Initial version for Dragon seeded from Cub.
 *
 * Description
 * ------------
 *  This file contains the function prototypes and data types to use
 *  ISTWI Packetization API.
 *
 *-------------------------------------------------------------------------
 */

#if !defined _HALI_ISTWI_PKT_H_
#define _HALI_ISTWI_PKT_H_

/** @addtogroup haliIstwiPkt ISTWI Packet API
 *
 * ISTWI Packet API defines the data structures and prototypes to access
 * ISTWI Packetization services
 *
 *  @{ */

/** Minimum length of a Data Packet including header and CRC */
#define HALI_PKT_MIN_LENGTH     16
/** Maximum length of a Data Packet including header and CRC */
#define HALI_PKT_MAX_LENGTH     255
/** Maximum Application Id */
#define HALI_PKT_MAX_APPLICATION_ID         15
/** Maximum Thread Priority */
#define HALI_PKT_MAX_THREAD_PRIORITY        31
/** Maximum Preemption threshold */
#define HALI_PKT_MAX_PREEMPTION_THRESHOLD   31

/** A structure containing initialization parameters for
 *  Istwi packet layer.
 */
typedef struct _HALI_ISTWI_PKT_INIT_PARAMS
{
    U32         ThreadPriority;      /**< Priority to assign to istwi packet slave thread */
    U32         PreemptionThreshold; /**< Preemption threshold for istwi packet slave thread*/
    U8          MemoryId;            /**< Memory region to allocate resources */
    U8          MaxIstwiRetries;     /**< Maximum retries for Istwi errors */
    U16         Reserved01;           /**< Reserved */
} HALI_ISTWI_PKT_INIT_PARAMS, *PTR_HALI_ISTWI_PKT_INIT_PARAMS;

/** Istwi Packet Layer Status */
typedef enum _HALI_ISTWI_PKT_STATUS
{
    HALI_PKT_STATUS_SUCCESS = 0, /**< Successful status*/
    HALI_PKT_STATUS_PENDING,     /**< ISTWI controller is executing command */
    HALI_PKT_STATUS_SLAVE_BUSY,             /**< Packetization slave callback busy */
    HALI_PKT_ERROR_MEM_ALLOC_FAILURE,       /**< Failure occurred while allocating the memory*/
    HALI_PKT_ERROR_ISTWI_REGISTRATION,      /**< Failure occurred with registration with Istwi layer */
    HALI_PKT_ERROR_THREAD_INIT,             /**< Failure during init of Slave Packet layer thread */
    HALI_PKT_ERROR_ILLEGAL_BUFFER_LEN,      /**< Buffer length outside of valid range*/
    HALI_PKT_ERROR_ALREADY_INITIALIZED,     /**< Packetization layer already initialized */
    HALI_PKT_ERROR_ILLEGAL_SLAVE_TIMEOUT,   /**< Slave timeout must not be zero */
    HALI_PKT_ERROR_BAD_PACKET_TYPE,         /**< Unrecognized packet type */
    HALI_PKT_ERROR_CRC,                     /**< CRC error*/
    HALI_PKT_ERROR_BAD_TRANSACTION_ID,      /**< Pkt Slave determined receive Transaction ID is bad */
    HALI_PKT_ERROR_BAD_APPL_ID,             /**< Unrecognized application ID */
    HALI_PKT_ERROR_BAD_REVISION,            /**< Pkt Slave does not support this packet revision */
    HALI_PKT_ERROR_TOO_MANY_BYTES_SENT,     /**< Master sent too many bytes */
    HALI_PKT_ERROR_SEQ_NUM,                 /**< Unexpected sequence number detected */
    HALI_PKT_ERROR_ILLEGAL_BUFFER_PTR,      /**< Input pointer to the function is illegal*/
    HALI_PKT_ERROR_BUFFER_LEN_MISMATCH,     /**< Packet buffer length of master and slave don't match */
    HALI_PKT_ERROR_INVALID_PROTOCOL,        /**< Packet received when slave state machine in wrong state */
    HALI_PKT_ERROR_ILLEGAL_CHANNEL,         /**< Invalid channel number passed as argument*/
    HALI_PKT_ERROR_CHANNEL_NOT_RELEASED,    /**< Channel protecting mutex could not be released*/
    HALI_PKT_ERROR_CHANNEL_NOT_AVAILABLE,   /**< Channel is being used for another transaction */
    HALI_PKT_ERROR_CHANNEL_NOT_INITIALIZED, /**< ISTWI channel not initialized*/
    HALI_PKT_ERROR_ISTWI_RETRYABLE,         /**< Any Istwi layer error that is retryable */
    HALI_PKT_ERROR_ISTWI_UNRECOVERABLE,     /**< Any Istwi layer error that is unrecoverable */
    HALI_PKT_ERROR_UNEXPECTED_MASTER_READ,  /**< Not expecting master to do a read at this time */
    HALI_PKT_ERROR_OEM_ABORT,               /**< OEM directed packet layer to abort from slave side */
    HALI_PKT_ERROR_INVALID_THREAD_PRIORITY, /**< Thread Priority must be 0-31 */
    HALI_PKT_ERROR_INVALID_PREEMPTION_THRESHOLD, /**< Preemption threshold must be 0-31 */
    HALI_PKT_ERROR_INVALID_CALLBACK,        /**< Callback required */
    HALI_PKT_ERROR_TIMEOUT = 0xDD           /**< Slave timed out and sent dummy data byte */
} HALI_ISTWI_PKT_STATUS;

/** Callback status from slave to oem */
typedef enum _HALI_ISTWI_PKT_CALLBACK_STATUS
{
    HALI_ISTWI_PKT_CALLBACK_SUCCESS,        /**< Slave filled buffer with valid data */
    HALI_ISTWI_PKT_CALLBACK_ABORTED,        /**< Packet layer is aborting transfer of this Tranaction ID*/
    HALI_ISTWI_PKT_SINGLE_PACKET,           /**< Single packet for this Transaction ID */
    HALI_ISTWI_PKT_CALLBACK_START_OF_DATA,  /**< First buffer of data for this Transaction ID */
    HALI_ISTWI_PKT_CALLBACK_END_OF_DATA     /**< Transfer successful. Last buffer of data for Transaction ID*/
} HALI_ISTWI_PKT_CALLBACK_STATUS;

/** Status OEM callback returns to Istwi Packet layer slave */
typedef enum _HALI_ISTWI_PKT_OEM_STATUS
{
    HALI_ISTWI_PKT_OEM_SUCCESS,             /**< Data processed successfully */
    HALI_ISTWI_PKT_OEM_ABORT                /**< Oem telling slave to tell master to abort request associated
                                                 with this Transaction ID */
} HALI_ISTWI_PKT_OEM_STATUS;


/** Structure used as input parameter to Packetization Slave Callback */
typedef struct _HALI_PKT_CALLBACK_INFO
{
    U32                 ApplicationId;   /**<  Application ID assigned identifies user of packet layer */
    U32                 TransactionId;   /**< Identifier for a group of related packets */
    U32                 TotalLenForTID;  /**< Length of data in all packets for this Transaction Id*/
    U32                 BytesRcvdForTID; /**< Total bytes received by slave for this Transaction Id */
    U32                 BytesInBuf;      /**< Bytes in Reassembly Buffer */
    PU8                 PtrDataBuf;      /**< Reassembly buffer from packetization layer*/
    U32                 BufLen;          /**< Length of valid data in Reassembly buffer(see PtrDataBuf)*/
    HALI_ISTWI_PKT_CALLBACK_STATUS  Status; /**<  Slave status destined for Oem */
}HALI_PKT_CALLBACK_INFO, * PTR_HALI_PKT_CALLBACK_INFO;


/** Callback function prototype. */
typedef HALI_ISTWI_PKT_OEM_STATUS (* PTR_ISTWI_PKT_RECEIVE_CB)( PTR_HALI_PKT_CALLBACK_INFO  PtrCbInfo );

/** Channel Statistics */
typedef struct _HALI_ISTWI_PKT_STATISTICS
{
    U32                 ChannelTimeouts; /**< Lack of access to Packet or Istwi layer resources*/
    U32                 SlaveTimeouts;   /**< Timeout while waiting for Istwi slave */
    U32                 CrcErrors;       /**< CRC Errors on packets transmitted */
    U32                 PktSlaveBusy;    /**< Packetization slave callback busy status returned */
    U32                 PacketRetries;   /**< Packets retried due to istwi errors */
    U32                 Aborts;          /**< Packetization requests aborted */
} HALI_ISTWI_PKT_STATISTICS, * PTR_HALI_ISTWI_PKT_STATISTICS;


/**
 * @Name:   haliIstwiPktReadInit()
 *
 * @Description: This function initializes incoming packet layer
 *             and Istwi Slave below it to enable incoming
 *             packets coming into the Istwi Slave over
 *             requested channel and slave address. Packet layer
 *             initialization includes creating its own thread.
 *
 * @param   Channel     Istwi channel that will be used for the
 *                      Istwi Slave to communicate with the
 *                      Istwi Master in oreder to receive the
 *                      packetized data. There are up to a
 *                      maximum of 12 channels on the switch.
 *
 * @param   SlaveAddr   Istwi Slave Address to monitor for
 *                      incoming packets.
 *
 * @param   PktBufLen   Length in bytes of the packet. Packet is
 *                      the length which is ideal to send over
 *                      the istwi bus during a single write for
 *                      the istwi implementation being designed.
 *                      Valid length is anywhere from 16 to 255
 *                      bytes. Should match packet length of
 *                      Istwi Master.
 *
 * @param   ReassemblyBufLen    Buffer to reassemble packets
 *                              received from Istwi Master. This
 *                              does not necessarily hold all
 *                              data of the Send Transaction
 *                              from packetization layer
 *                              request but should hold multiple
 *                              packets resulting in a
 *                              manageable size. Possibly 1K for
 *                              instance for a large transfer
 *                              like a 512k byte firmware image.
 *
 * @param   PtrPktReceiveCb     This function is called by
 *                              Packetization thread handling
 *                              incoming data so oem can process
 *                              reassembled data packets that
 *                              have been received by the Istwi
 *                              Slave. This allows oem to handle
 *                              data in a vendor unique fashion.
 *                              This routine needs to copy the
 *                              data to its own buffer or
 *                              process the data prior to
 *                              returning.
 *
 * @param   PtrPktInitParms     Structure containing additional
 *                              oem modifiable initialization
 *                              parameters.
 *
 * @retval #HALI_PKT_STATUS_SUCCESS - The function call was
 *         successfull.
 * @retval #HALI_PKT_ERROR_MEM_ALLOC_FAILURE - Failure
 *         attempting to allocate memory.
 * @retval #HALI_PKT_ERROR_THREAD_INIT - Error initializing
 *         thread.
 * @retval #HALI_PKT_ERROR_ISTWI_REGISTRATION - Error registering
 *         istwi address for packet layer.
 * @retval #HALI_PKT_ERROR_ALREADY_INITIALIZED - This function
 *         has already been called with this channel/istwi
 *         address.
 *
 * @retval #HALI_PKT_ERROR_ILLEGAL_CHANNEL - Channel exceeded
 *          maximum valid value.
 * @retval #HALI_PKT_ERROR_INVALID_THREAD_PRIORITY - Priority must be
 *         in range of 0-31.
 * @retval #HALI_PKT_ERROR_INVALID_PREEMPTION_THRESHOLD - Must
 *         be in range of 0-31.
 * @retval #HALI_PKT_ERROR_ILLEGAL_BUFFER_LEN - Buffer Length
 *         must be in range of 16-255 bytes.
 * @retval #HALI_PKT_ERROR_INVALID_CALLBACK - Callback required.
 *
 * @note    This routine calls haliIstwiInitChannel(),
 *          haliIstwiSetDummyByte() and haliIstwiSlaveRegApp().
 *          Warning: Calling haliIstwiSlaveUnRegApp() for same
 *          Channel/Slave as the one just initialized will cause
 *          packetization layer to be non-functional.
 *
 *****************************************************************************/
HALI_ISTWI_PKT_STATUS haliIstwiPktReadInit( HALI_ISTWI_CHANNEL Channel,
                                            HALI_ISTWI_ADDRESS SlaveAddr,
                                            U32                PktBufLen,
                                            U32                ReassemblyBufLen,
                                            PTR_ISTWI_PKT_RECEIVE_CB PtrPktReceiveCb,
                                            PTR_HALI_ISTWI_PKT_INIT_PARAMS PtrPktInitParms );


/**
 * @Name:   haliIstwiPktWriteInit()
 *
 * @Description: This function initializes the Packet layer and
 *             the Istwi Master layer to enable outgoing
 *             packetized transfers over the requested Istwi bus
 *             channel. In a separate API call, the Istwi Slave
 *             must also be initialized on the switch which is
 *             receiving the data before data can actually be
 *             transferred( See haliIstwiPktReadInit function ).
 *
 * @param Channel - Istwi channel that will be used for the Istwi
 *                Master to communicate to the Istwi Slave in
 *                order to transfer the packetized data. There is
 *                a maximum of 12 channels on the switch.
 * @param PktBufLen - Length in bytes of the packet. Packet is
 *                  the length which is ideal to send over the
 *                  istwi bus during a single write for the istwi
 *                  implementation being implemented. Valid
 *                  length is anywhere from 16 bytes to 255
 *                  bytes. Included in this length are the bytes
 *                  used to encapsulate the data with control
 *                  information.
 * @param PtrPktInitParams - Structure containing additional
 *                         oem modifiable initialization
 *                         parameters.
 *
 * @retval #HALI_PKT_STATUS_SUCCESS - The I2C channel is
 *         initialized.
 * @retval #HALI_PKT_ERROR_MEM_ALLOC_FAILURE - A memory
 *         allocation call fails.
 * @retval #HALI_PKT_ERROR_ILLEGAL_BUFFER_LEN - Buffer length is
 *         not within legal range from 16 to 255.
 * @retval #HALI_PKT_ERROR_ILLEGAL_CHANNEL - The I2C channel is
 *         not implemented or initialized for another purpose.
 * @retval #HALI_PKT_ERROR_ALREADY_INITIALIZED - This channel has
 *         already been initialized.
 *
 * @note This routine calls the haliIstwiInitChannel() routine.
 *
 ****************************************************************************/
HALI_ISTWI_PKT_STATUS haliIstwiPktWriteInit( HALI_ISTWI_CHANNEL Channel,
                                             U32 PktBufLen,
                                             PTR_HALI_ISTWI_PKT_INIT_PARAMS PtrPktInitParams );


/**
 * @Name:   haliIstwiPktWriteBuf()
 *
 * @Description: This function initiates the transfer of data
 *             passed via the input buffer. If data transfer is
 *             larger than can be handled in a single Istwi
 *             transaction then the buffer is packetized and
 *             sent in multiple smaller packets.
 * @param Channel - Istwi channel that will be used for the Istwi
 *                Master to communicate to the Istwi Slave in
 *                order to transfer the packetized data. There is
 *                a maximum of 12 channels on the switch.
 * @param SlaveAddr - Istwi Slave address to send the packets.
 * @param PtrBuffer - Pointer to Buffer containing data to
 *                  transfer via Istwi. In multiple packtets if
 *                  necessary.
 * @param BufferLen - Length in bytes of the buffer.
 * @param ChannelTimeout - HALI_OS_NO_WAIT or Number of seconds
 *                       to wait for channel to become free.
 * @param SlaveTimeout - Number of seconds to wait for slave to
 *                     process a packet.
 * @param ApplicationId - Caller defined ID to identify entity
 *                      packetization layer. Valid Range is
 *                      0-15.
 *
 * @retval #HALI_PKT_STATUS_SUCCESS - All data from buffer
 *         passed in was transferred to the requested I2C
 *         channel/Slave Address
 * @retval #HALI_PKT_ERROR_ILLEGAL_BUFFER_PTR - Null pointer
 * @retval #HALI_PKT_ERROR_TIMEOUT - Timeout occurred
 *         when communicating with Istwi Slave device.
 * @retval #HALI_PKT_ERROR_CHANNEL_NOT_INITIALIZED - Channel
 *         selected has not been initialized for packetization.
 * @retval #HALI_PKT_ERROR_CHANNEL_NOT_AVAILABLE - Channel is
 *         being used for some other activity. This could be due
 *         to wrong slave address or slave address is not
 *         dedicated for packetization.
 * @retval #HALI_PKT_ERROR_ILLEGAL_CHANNEL - The I2C channel is
 *         not implemented.
 * @retval #HALI_PKT_ERROR_ALREADY_INITIALIZED - This
 *         channel/Slave Address has already been initialized
 *         for packetization layer.
 * @retval #HALI_PKT_ERROR_BAD_APPL_ID - Id not in valid range.
 *
 * @note This function is threadsafe.
 * @note This routine calls the haliIstwiWriteReadSequence().
 *
 ****************************************************************************/
HALI_ISTWI_PKT_STATUS haliIstwiPktWriteBuf( HALI_ISTWI_CHANNEL    Channel,
                                            HALI_ISTWI_ADDRESS    SlaveAddr,
                                            PU8                   PtrBuffer,
                                            U32                   BufferLen,
                                            U32                   ChannelTimeout,
                                            U32                   SlaveTimeout,
                                            U8                    ApplicationId);

/**
 * @Name:   haliIstwiPktGetStatistics()
 *
 * @Description: This function retrieves structure containing
 *             different counters reflecting error
 *             characteristics of the packetized transfers over
 *             the Istwi Bus with a particular Istwi Slave.
 * @param Channel - Istwi channel which caller wants statistics.
 * @param PtrStatistics - Pointer to structure instance intno
 *                  which packetization layer statistics for
 *                  selected channel will be copied.
 *
 * @retval #HALI_PKT_STATUS_SUCCESS - Statistics returned
 *         successfully.
 * @retval #HALI_PKT_ERROR_ILLEGAL_BUFFER_PTR - Null pointer
 * @retval #HALI_PKT_ERROR_CHANNEL_NOT_INITIALIZED - Channel
 *         selected has not been initialized for packetization.
 * @retval #HALI_PKT_ERROR_CHANNEL_NOT_AVAILABLE - Channel is
 *         being used for some other activity. This could be due
 *         to wrong slave address or slave address is not
 *         dedicated for packetization.
 * @retval #HALI_PKT_ERROR_ILLEGAL_CHANNEL - The I2C channel is
 *         not implemented.
 *
 *
 ****************************************************************************/
HALI_ISTWI_PKT_STATUS haliIstwiPktGetStatistics(HALI_ISTWI_CHANNEL Channel,
                                                PTR_HALI_ISTWI_PKT_STATISTICS  PtrStatistics );



/**
 * @Name:   haliIstwiPktClearStatistics()
 *
 * @Description: This function clears counters used to save
 *             error characteristics of packetized transfers
 *             over the Istwi Bus with a particular Istwi
 *             Channel.
 * @param Channel - Istwi channel which caller wants to clear
 *                statistics.
 * @param Timeout - Maximum time in ticks for which the function
 *                will block before returning.
 *
 * @retval #HALI_PKT_STATUS_SUCCESS - Statistics returned
 *         successfully.
 * @retval #HALI_PKT_ERROR_ILLEGAL_BUFFER_PTR - Null pointer
 * @retval #HALI_PKT_ERROR_CHANNEL_NOT_INITIALIZED - Channel
 *         selected has not been initialized for packetization.
 * @retval #HALI_PKT_ERROR_CHANNEL_NOT_AVAILABLE - Channel is
 *         being used for some other activity. This could be due
 *         to wrong slave address or slave address is not
 *         dedicated for packetization.
 * @retval #HALI_PKT_ERROR_ILLEGAL_CHANNEL - The I2C channel is
 *         not implemented.
 *
 *
 ****************************************************************************/
HALI_ISTWI_PKT_STATUS haliIstwiPktClearStatistics(HALI_ISTWI_CHANNEL Channel,
                                                  U32                Timeout);


/**
 * @Name:   halPktResetIstwiChannel()
 *
 * @Description: This function is used to reset the istwi
 *             channel if an error occurs.
 *
 *****************************************************************************/
void halPktResetIstwiChannel( void );

/** @} */
#endif // !defined _HALI_ISTWI_PKT_H_
