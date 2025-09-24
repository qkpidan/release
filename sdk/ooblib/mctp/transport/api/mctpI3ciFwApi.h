/**
 * @file mctpI3ciFwApi.h
 *
 * @brief Interface between MCTP library and firmware via I3C physical medium
 *
 * @details This file defines API and Data structures between MCTP Library and Platform
 *          Firmware (like Configuration, Read and Write MCTP Packets via I3C Physical
 *          Medium)
 *
 * @copyright Copyright 2022-2024 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _MCTP_I3C_FW_API_H
#define _MCTP_I3C_FW_API_H

/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

 /******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */

#pragma pack(1)

/**
 * @brief These MCTP_I3C_MAX_DATA_RATE enums represent I3C Bus max data rates for
 *        non CCC transactions and it is 3 bit value
 */
enum _MCTP_I3C_MAX_DATA_RATE
{
    MCTP_I3C_MAX_DATA_RATE_12_5MHZ    = 0x00,   /**< I3C Max Data Rate 12.5Mhz */
    MCTP_I3C_MAX_DATA_RATE_8MHZ       = 0x01,   /**< I3C Max Data Rate 8Mhz */
    MCTP_I3C_MAX_DATA_RATE_6MHZ       = 0x02,   /**< I3C Max Data Rate 6Mhz */
    MCTP_I3C_MAX_DATA_RATE_4MHZ       = 0x03,   /**< I3C Max Data Rate 4Mhz */
    MCTP_I3C_MAX_DATA_RATE_2MHZ       = 0x04,   /**< I3C Max Data Rate 2Mhz */
    MCTP_I3C_MAX_DATA_RATE_MAX_SUPPORTED        /**< Maximum data rate enum value */
};
/** Definition for enum MCTP_I3C_MAX_DATA_RATE */
typedef MCTP_U8 MCTP_I3C_MAX_DATA_RATE;

/**
 * @brief These enums represent I3C Slave Receive Mode
 */
typedef enum _MCTP_I3C_SLAVE_RCV_MODE
{
    MCTP_I3C_SLAVE_RCV_MODE_SINGLE     = 0x00,       /**< Slave Receive Mode Single. Platform firmware will wait for */
                                                     /**< completion of single packet from the Master  */
    MCTP_I3C_SLAVE_RCV_MODE_CONTINUOUS = 0x01,       /**< Slave Receive Mode Continuous. I3C Application requested */
                                                     /**< to receive the packets continuously from the Master */
} MCTP_I3C_SLAVE_RCV_MODE;

/**
 * @brief MCTP I3C PEC calculation Type
 */
typedef enum _MCTP_I3C_PEC_TYPE
{
    MCTP_I3C_PEC_TYPE_NONE = 0,  /**< PEC Calculation is not required for Tx/Rx Packets */
    MCTP_I3C_PEC_TYPE_HW   = 1,  /**< HW PEC Calculation is enabled for Tx/Rx Packets */
    MCTP_I3C_PEC_TYPE_SW   = 2,  /**< SW PEC Calculation is enabled for Tx/Rx Packets */
    MCTP_I3C_PEC_TYPE_MAX_COUNT  /**< Maximum number of PEC Type count */
} MCTP_I3C_PEC_TYPE;

/**
 * @brief These enums represent MCTP channel mode (Master or Slave)
 */
typedef enum _MCTP_I3C_BUS_OP_MODE
{
    MCTP_I3C_BUS_OP_MODE_SLAVE  = 0x00,  /**< I3C Device Mode Slave */
    MCTP_I3C_BUS_OP_MODE_MASTER = 0x01,  /**< I3C Device Mode Master */
} MCTP_I3C_BUS_OP_MODE;

/**
 * @brief This structure represents I3C xfer flags used on transmit and receive operation
 *        by MCTP core and it will be used by the physical transport medium.
 */
typedef struct _MCTP_I3C_XFER_FLAGS
{
    union
    {
        struct
        {
            MCTP_U32    HoQ:1;            /**< Bit0     Specifies if the given request is need to pushed to head of Q (TRUE) or NOT (FALSE)*/
            MCTP_U32    Reserved0:31;     /**< Bits31-1 Reserved */
        } TxBits;                         /**< Transmit bits */
        struct
        {
            MCTP_U32    HoQ        :1;    /**< Bit0   Specifies if the given request is need to pushed to head of Q (TRUE) or NOT (FALSE)*/
            MCTP_U32    SlvRcvMode :2;    /**< Bit2-1 Specifies the slave receive mode 00b =  single, 01b = continuous ,10b and 11b are reserved */
            MCTP_U32    Reserved0  :29;   /**< Bits31-3  Reserved */
        } RxBits;                         /**< Receive bits */
        MCTP_U32 Flags;                   /**< Dword access to the flags */
    } u;                                  /**< Union to access the @ref MCTP_I3C_XFER_FLAGS */
} MCTP_I3C_XFER_FLAGS;

/**
 * @brief This structure represents the send packet information between the I3C binding layer and platform firmware.
 */
typedef struct _MCTP_I3C_SEND_PKT_INFO
{
    MCTP_U8             StartPktIdx;      /**< Start packet index from where transmit should happen and its range is from 0 to TotalNumPkts-1 */
    MCTP_U8             TotalNumPkts;     /**< Total number of packets to be transmitted as part of this message */
    MCTP_U16            TotalMctpPktSize; /**< Total message length to be transmitted including the MCTP message header for each packets but excluding the aligned bytes */
    MCTP_U16            PktXferSize;      /**< Length of the first or middle pkt length */
    MCTP_U16            PktAlignBufSize;  /**< Length of the packet after the tx buffer alignment */
    MCTP_U32            PktTimeOutInMs;   /**< Timeout value for each packet in milliseconds */
    PMCTP_U8            PtrMctpPkt;       /**< Pointer to the Tx buffer which is based on byte alignment requested by platform */
    MCTP_I3C_XFER_FLAGS TxFlags;          /**< Send flags used by MCTP I3C binding @ref MCTP_I3C_XFER_FLAGS */
} MCTP_I3C_SEND_PKT_INFO, *PTR_MCTP_I3C_SEND_PKT_INFO;

/**
 * @brief MCTP I3C slave receive packet information will be passed by the platform firmware
 */
typedef struct _MCTP_I3C_SLV_RCV_PKT_INFO
{
    MCTP_U32                RxBufferLen;     /**< Receive buffer length */
    MCTP_U32                PktTimeOutInMs;  /**< Packet Timeout in milliseconds. Platform will wait for this period before */
                                             /**< Timeout the transfer */
    MCTP_I3C_XFER_FLAGS     RxFlags;         /**< Receive related flags */
    PMCTP_U8                PtrRxBuff;       /**< Pointer to the buffer where receive packets should be copied */
} MCTP_I3C_SLV_RCV_PKT_INFO, *PTR_MCTP_I3C_SLV_RCV_PKT_INFO;

/**
 * @brief MCTP_I3C_CONFIG_PARAMS contains the device configuration parameters for master and slave
 */
typedef struct _MCTP_I3C_CONFIG_PARAMS
{
    MCTP_I3C_MAX_DATA_RATE I3cDataRate;  /**< I3C Max Data rate @ref MCTP_I3C_MAX_DATA_RATE */
    MCTP_U8                Reserved[3];  /**< Reserved */

    union _MCTP_I3C_FW_DEV_INIT_PARAMS             /**< I3C Master/Slave device initialization parameters */
    {
        MCTP_I3C_FW_SLAVE_INIT_PARAMS SlaveParams; /**< Slave initialization parameters @ref MCTP_I3C_FW_SLAVE_INIT_PARAMS */
    } u;                                           /**< Union to access configuration parameters based on bus operation mode */
} MCTP_I3C_CONFIG_PARAMS, *PTR_MCTP_I3C_CONFIG_PARAMS;

/**
 * @brief      Function pointer of type FPTR_MCTP_I3C_PKT_SEND is used by
 *             the I3CBinding module to forward the received MCTP Packet
 *             messages to the Platform firmware.
 *
 * @details    Platform firmware will register a function pointer of type
 *             FPTR_MCTP_I3C_PKT_SEND with the I3CBinding at the Start Of
 *             the Day (SOD) using mctpI3ciFwInterfaceReg() function.
 *
 * @param[in]  PtrMctpPktInfo  Pointer to the message information to be transmitted(@ref MCTP_I3C_SEND_PKT_INFO)
 * @param[in]  CompletionArg is the message identifier used by the MCTP.
 *             Binding layer needs to send back the same message identifier
 *             while sending response message to MCTP.
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_INVALID_PARAM (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_HW_ERROR (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_DEV_BUSY (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_BUSY (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_MTU_LEN_MISMATCH (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_PHY_MED_NOT_READY (@ref MCTP_STATUS)
 *
 */
typedef MCTP_STATUS (* FPTR_MCTP_I3C_PKT_SEND)(PTR_MCTP_I3C_SEND_PKT_INFO PtrMctpTxPktInfo, MCTP_U32 CompletionArg);

/**
 * @brief     Function pointer of type FPTR_MCTP_I3C_ENABLE is used by Mctp
 *            I3C binding layer to enable MCTP I3C Physical transport Medium..
 *
 * @details   Firmware will register a function pointer of type
 *            FPTR_MCTP_I3C_ENABLE with the Mctp I3C biding layer at the
 *            Start Of the Day (SOD) using mctpI3ciFwInterfaceReg() function.
 *
 * @param[in] I3cBusOpMode      I3C bus operation mode (Master/Slave)
 * @param[in] PtrMctpI3cCfgParams contains initialization parameter that are required by
 *            MCTP I3C Physical transport layer
 *
 * @retval    MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval    MCTP_STATUS_INVALID_PARAM (@ref MCTP_STATUS)
 */
typedef MCTP_STATUS (* FPTR_MCTP_I3C_ENABLE)(MCTP_I3C_BUS_OP_MODE I3cBusOpMode, PTR_MCTP_I3C_CONFIG_PARAMS PtrMctpI3cCfgParams);

/**
 * @brief      Function pointer of type FPTR_MCTP_I3C_SLV_RCV is used by Mctp
 *             I3C binding layer to receive the MCTP packet from I3C Physical transport Medium.
 *
 * @details    At SOD MCTP-I3C bindng registers this interface with platform firmware
 *             for it to receive the I3C MCTP Messages.
 *
 * @note       MCTP Transport should not initiate any new request on the
 *             response processing context. In case MCTP Transport application wants to
 *             initiate a new request after processing the response message
 *             of a previous request, it has to first release the
 *             response processing thread and then start a new thread to send
 *             out new request.
 *
 * @param[in]  PtrSlaveRcvInfo Pointer to Slave Receive information (@ref MCTP_I3C_SLV_RCV_PKT_INFO)
 * @param[in]  CompArg is the message identifier used by the MCTP.
 *             Response message needs to be sent with this completion argument.
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_INVALID_PARAM (@ref MCTP_STATUS) *
 */
typedef MCTP_STATUS (* FPTR_MCTP_I3C_SLV_RCV)(PTR_MCTP_I3C_SLV_RCV_PKT_INFO PtrSlaveRcvInfo, MCTP_U32 CompletionArg);

/**
 * @brief   MCTP_I3C_FW_INTERFACE structure contains function pointers that are used
 *          by the MCTP I3C Binding Layer to communicate with Platform Firmware.
 *
 * @details Platform Firmware needs to register the implementation of these function
 *          pointers with I3C Binding Layer at Start Of the Day (SOD) using
 *          mctpI3ciFwInterfaceReg() API.
 *
 * @note    This approach helps in keeping the I3C Binding Layer interface common
 *          for all Platform Firmware. Additional functions, that need to be added
 *          in future based on requirement, Should be added in this structure.
 */
typedef struct _MCTP_I3C_FW_INTERFACE
{
    FPTR_MCTP_I3C_PKT_SEND FPtrMctpI3cPktSend; /**< Function Ptr for sending message from the MCTP I3C Binding layer */
                                               /**< to platform firmware */
    FPTR_MCTP_I3C_ENABLE   FPtrMctpI3cEnable;  /**< MCTP I3C binding will call this interface to enable Physical Transport Medium.*/
    FPTR_MCTP_I3C_SLV_RCV  FPtrMctpI3cSlvRcv;  /**< Function pointer registered with platform firmware for receiving the MCTP messages */
} MCTP_I3C_FW_INTERFACE, *PTR_MCTP_I3C_FW_INTERFACE;

#pragma pack()

/*******************************************************************************
 * Global macros associated with this module                                   *
 *******************************************************************************
 */

/*******************************************************************************
 * Global inline functions associated with this module                         *
 *******************************************************************************
 */

/*******************************************************************************
 * Public function prototypes from associated C files                          *
 *******************************************************************************
 */

/**
 * @brief      mctpI3ciFwPktRcv() is an API for the Platform Firmware to forward the
 *             MCTP Packet received from the I3C Physical Medium
 *
 * @note       Function should process the messages inline to the MCTP function call
 *             mctpiPktRcv() won't be valid once the call returns.
 *
 * @note       MCTP Transport should not initiate any new request on the
 *             response processing context. In case MCTP Transport application wants to
 *             initiate a new request after processing the response message
 *             of a previous request, it has to first release the
 *             response processing thread and then start a new thread to send
 *             out new request.
 *
 * @param[in]  CompArg is the message identifier used by the Binding layer when requested the packet
 *             to Platform Firmware. platform firmware will send back the same message identifier
 *             while receiving response message to Binding Layer.
 * @param[in]  MctpPktRcvLen is size in bytes of the message received.
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_EOM_PKT_RECEIVED (@ref MCTP_STATUS)
 *
 */
MCTP_STATUS mctpI3ciFwPktRcv(MCTP_U32 CompArg, MCTP_U16 MctpPktRcvLen);

/**
 * @brief      mctpI3ciFwPktSendCompletion() is an API for the Platform Firmware to forward the
 *             completion status for the Tx MCTP Packet.
 *
 * @note       Function should process the messages inline to the MCTP function call
 *             mctpiPktSendCompletion() won't be valid once the call returns.
 *
 * @note       MCTP Transport should not initiate any new request on the
 *             response processing context. In case MCTP Transport application wants to
 *             initiate a new request after processing the response message
 *             of a previous request, it has to first release the
 *             response processing thread and then start a new thread to send
 *             out new request.
 *
 * @param[in]  CompArg is the message identifier used by the Binding layer when sending the packet
 *             to Platform Firmware. platform firmware will send back the same message identifier
 *             while sending response message to Binding Layer.
 * @param[in]  PktSendStatus value is populated by Platform firmware for this MCTP Packet
 *             completion. It shall be returning various error code based on error on the Bus.
 *             Following are the error code populated by Platform firmware
 *             MCTP_SEND_STATUS_OK (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_DEV_BUSY (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_BUSY (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_TX_FAILURE (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_HW_ERROR (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_MTU_LEN_MISMATCH (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_PROTOCOL_ERROR (@ref MCTP_SEND_STATUS)
 *
 * @param[in]  FailedPktIdx Index of the failed packet which starts from 0.
 *             This is applicable only when PktSendStatus is not equal to MCTP_SEND_STATUS_OK (@ref MCTP_SEND_STATUS).
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpI3ciFwPktSendCompletion(MCTP_U32 CompArg, MCTP_SEND_STATUS PktSendStatus, MCTP_U8 FailedPktIdx);

/**
 * @brief      mctpI3ciFwInterfaceReg() is an API for the Platform Firmware
 *             to register itself with MCTP I3C Binding Layer
 *
 * @details    Platform Firmware will register itself with MCTP I3C Binding Layer
 *             at the start of the day (at SOD) using this function. MCTP I3C Binding
 *             should be in operational state before it makes a
 *             call to mctpI3ciFwInterfaceReg().
 *
 * @param[in]  PtrMctpI3cFwInterface is pointer to @ref MCTP_I3C_FW_INTERFACE
 *             structure that contains all function pointers that
 *             I3C Binding Layer will use to communicate with Platform Firmware.
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_MODULE_NOT_INITIALIZED (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpI3ciFwInterfaceReg (PTR_MCTP_I3C_FW_INTERFACE PtrMctpI3cFwInterface);

/**
 * @brief Gets the device parameters associated with the given device Mode.
 *
 * @param[in]  I3cBusOpMode        Device/Channel mode (@ref MCTP_I3C_BUS_OP_MODE)
 * @param[out] PtrMctpI3cCfgParams Pointer to the Configuration Parameters (@ref MCTP_I3C_CONFIG_PARAMS)
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_ERROR (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpI3ciFwDevCfgGet(MCTP_I3C_BUS_OP_MODE I3cBusOpMode, PTR_MCTP_I3C_CONFIG_PARAMS PtrMctpI3cCfgParams);

/**
 * @brief      mctpI3ciFwEnable() is the API function for Firmware to
 *             enable the MCTP I3C Binding layer. This API should be called
 *             after Firmware registers all MCTP I3C functions with MCTP I3C
 *             Binding using @ref mctpI3ciFwInterfaceReg() API.
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_INIT_MODULE_FAILED (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpI3ciFwEnable(void);

/**
 * @brief      mctpI3ciFwDisable() is the API function for Firmware to
 *             disable the MCTP I3C Binding layer.
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_ERROR (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpI3ciFwDisable(void);

/**
 * @brief   mctpI3ciFwDynAddrUpdate() function is called from FW to provide I3C dynamic address of the managed device.
 *
 * @note    Slave dynmaic address value zero is due to slave address is not assigned from controller (or) RSTDAA received.
 *          Non-zero value considered as valid dynamic address.
 *
 * @param[in] SlaveDynAddr is the slave dynamic address of the managed device.
 */
void mctpI3ciFwDynAddrUpdate(MCTP_U8 SlaveDynAddr);

#endif // _MCTP_I3C_FW_API_H
