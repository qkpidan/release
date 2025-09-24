/**
 * @file mctpI2ciFwApi.h
 *
 * @brief Interface between MCTP Library and FW via I2C Physical Medium
 *
 * @details This file defines API and Data structures between MCTP Library and Platform
 *          Firmware (like Configuration, Read and Write MCTP Packets via I2C Physical
 *          Medium)
 *
 * @copyright Copyright 2019-2024 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _MCTP_I2C_FW_API_H
#define _MCTP_I2C_FW_API_H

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

/**
 * @brief MCTP I2C PEC calculation Type
 */
typedef enum _MCTP_I2C_PEC_TYPE
{
    MCTP_I2C_PEC_TYPE_NONE = 0,  /**< PEC Calculation is not required for Tx/Rx Packets */
    MCTP_I2C_PEC_TYPE_HW   = 1,  /**< HW PEC Calculation is enabled for Tx/Rx Packets */
    MCTP_I2C_PEC_TYPE_SW   = 2,  /**< SW PEC Calculation is enabled for Tx/Rx Packets */
    MCTP_I2C_PEC_TYPE_MAX_COUNT  /**< Maximum number of PEC Type count */
} MCTP_I2C_PEC_TYPE;

/**
 * @brief These enums represent MCTP channel mode (Master or Slave)
 */
typedef enum _MCTP_I2C_DEV_MODE
{
    MCTP_I2C_DEV_MODE_MASTER = 0x00,  /**< I2C Device Mode Master */
    MCTP_I2C_DEV_MODE_SLAVE  = 0x01,  /**< I2C Device Mode Slave */
} MCTP_I2C_DEV_MODE;

/**
 * @brief These enums represent HW Bus Speed codes
 */
enum _MCTP_I2C_BUS_SPEED
{
    MCTP_I2C_BUS_SPEED_100KHZ  = 0x00, /**< Bus Speed Code 100Khz */
    MCTP_I2C_BUS_SPEED_400KHZ  = 0x01, /**< Bus Speed Code 400Khz */
    MCTP_I2C_BUS_SPEED_1MHZ    = 0x02, /**< Bus Speed Code 1Mhz */
    MCTP_I2C_BUS_SPEED_MAX_SUPPORTED   /**< Max Bus Speed Code */
};
typedef MCTP_U8 MCTP_I2C_BUS_SPEED;  /**< Definition of MCTP_I2C_BUS_SPEED */

/**
 * @brief MCTP_I2C_DEV_CONFIG_PARAMS contains the Master/Slave Configuration Parameters 
 */
typedef union _MCTP_I2C_DEV_CONFIG_PARAMS
{
    MCTP_I2C_MASTER_PARAMS  MasterParams;   /**< Master Configuration Parameters */
    MCTP_I2C_SLAVE_PARAMS   SlaveParams;    /**< Slave Configuration Parameters */
} MCTP_I2C_DEV_CONFIG_PARAMS, *PTR_MCTP_I2C_DEV_CONFIG_PARAMS;

/**
 * @brief MCTP_I2C_CONFIG_PARAMS contains the Master/Slave Configuration Parameters 
 */
typedef struct _MCTP_I2C_CONFIG_PARAMS
{
    MCTP_U8                    BusSpeedCode;   /**< Bus Speed Code */
    MCTP_I2C_DEV_CONFIG_PARAMS DevCfgParams;   /**< Master Configuration Parameters */
} MCTP_I2C_CONFIG_PARAMS, *PTR_MCTP_I2C_CONFIG_PARAMS;

/**
 * @brief This structure represents I2C xfer flags used on transmit and receive operation
 *        by MCTP core and it will be used by the physical transport medium.
 */
typedef struct _MCTP_I2C_XFER_FLAGS
{
    union
    {
        struct
        {
            MCTP_U32    HoQ     :1;       /**< Bit0 Specifies if the given request is need to pushed to head of Q (TRUE) or NOT (FALSE) */
            MCTP_U32    Reserved:31;      /**< Bits 31-1 Reserved */
        } TxBits;                         /**< Transmit bits */
        MCTP_U32 Flags;                   /**< Dword access to the flags */
    } u;                                  /**< Union to access the @ref MCTP_I3C_XFER_FLAGS */
} MCTP_I2C_XFER_FLAGS;

/**
 * @brief This structure represents the send packet information between the I2C binding layer and platform firmware.
 */
typedef struct _MCTP_I2C_SEND_PKT_INFO
{
    MCTP_U8             StartPktIdx;      /**< Start packet index from where transmit should happen and its range is from 0 to TotalNumPkts-1 */
    MCTP_U8             TotalNumPkts;     /**< Total number of packets to be transmitted as part of this message */
    MCTP_U16            TotalMctpPktSize; /**< Total message length to be transmitted including the MCTP message header for each packets but excluding the aligned bytes */
    MCTP_U16            PktXferSize;      /**< Length of the first or middle pkt length */
    MCTP_U16            PktAlignBufSize;  /**< Length of the packet after the tx buffer alignment */
    MCTP_U32            PktTimeOutInMs;   /**< Timeout value for each packet in milliseconds, value 0 means i2c driver will take care of timeout */
    PMCTP_U8            PtrMctpPkt;       /**< Pointer to the Tx buffer which is based on byte alignment requested by platform */
                                          /**< The message contains one/more Mctp packet with I2C header. */
                                          /**< It should have buffer for entire MCTP message and for the MCTP I2C Binding header @ref MCTP_I2C_PHY_MEDIUM_HDR_PAYLOAD. */
                                          /**< MCTP should fill in all parameters of except @ref MCTP_I2C_PHY_MEDIUM_HDR_PAYLOAD. */
                                          /**< I2C Binding will prepare @ref MCTP_I2C_PHY_MEDIUM_HDR_PAYLOAD before it forwards the message to Platform firmware. */
    MCTP_I2C_XFER_FLAGS TxFlags;          /**< Send flags used by MCTP I2C binding @ref MCTP_I2C_XFER_FLAGS */
    MCTP_U8             DevAddr;          /**< I2C Destination Slave Address where the message has to be sent */
    MCTP_U8             Reserved[3];      /**< Reserved */
} MCTP_I2C_SEND_PKT_INFO, *PTR_MCTP_I2C_SEND_PKT_INFO;

/**
 * @brief      Function pointer of type FPTR_MCTP_I2C_PKT_SEND is used by
 *             the I2CBinding module to forward the received MCTP Packet
 *             messages to the Platform firmware.
 *
 * @details    Platform firmware will register a function pointer of type
 *             FPTR_MCTP_I2C_PKT_SEND with the I2CBinding at the Start Of
 *             the Day (SOD) using mctpI2ciFwInterfaceReg() function.
 *
 * @param[in]  PtrMctpTxPktInfo  Pointer to the message information to be transmitted(@ref MCTP_I2C_SEND_PKT_INFO)
 * @param[in]  CompletionArg is the message identifier used by the MCTP.
 *             Binding layer needs to send back the same message identifier
 *             while sending response message to MCTP.
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_DEV_BUSY (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_TX_FAILURE (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_I2C_FAIRNESS_ARB_FAILED (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_I2C_SDA_STUCK_REC_IN_PRG (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_INVALID_PARAM (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_HW_ERROR (@ref MCTP_STATUS)
 *
 */
typedef MCTP_STATUS (*FPTR_MCTP_I2C_PKT_SEND) (PTR_MCTP_I2C_SEND_PKT_INFO PtrMctpTxPktInfo, MCTP_U32 CompletionArg);

/**
 * @brief      Function pointer of type FPTR_MCTP_I2C_DEV_CFG_SET is used by
 *             the I2CBinding module to configure the Master/Slave Device
 *             with the specified configurations 
 *
 * @details    Platform firmware will register a function pointer of type
 *             FPTR_MCTP_I2C_DEV_CFG_SET with the I2CBinding at the Start Of
 *             the Day (SOD) using mctpI2ciFwInterfaceReg() function.
 *
 * @param[in]  I2cDevMode      Master/Slave Mode (@ref MCTP_I2C_DEV_MODE) 
 * @param[in]  PtrConfigParams Pointer to Master/Slave Config Params (@ref MCTP_I2C_CONFIG_PARAMS)
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_DEV_BUSY (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_ERROR (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_TX_FAILURE (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_I2C_FAIRNESS_ARB_FAILED (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_I2C_SDA_STUCK_LOW (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_I2C_SDA_STUCK_REC_IN_PRG (@ref MCTP_STATUS)
 *
 */
typedef MCTP_STATUS (*FPTR_MCTP_I2C_DEV_CFG_SET)(MCTP_I2C_DEV_MODE I2cDevMode, PTR_MCTP_I2C_CONFIG_PARAMS PtrConfigParams);

/**
 * @brief   MCTP_I2C_FW_INTERFACE structure contains function pointers that is used
 *          by the MCTP I2C Binding Layer to communicate with Platform Firmware.
 *
 * @details Platform Firmware needs to register the implementation of these function
 *          pointers with I2C Binding Layer at Start Of the Day (SOD) using
 *          mctpI2ciFwInterfaceReg() API.
 *
 * @note    This approach helps in keeping the I2C Binding Layer interface common
 *          for all Platform Firmware. Additional functions, that need to be added
 *          in future based on requirement, Should be added in this structure.
 */
typedef struct _MCTP_I2C_FW_INTERFACE
{
    FPTR_MCTP_I2C_PKT_SEND FPtrMctpI2cFwPktSend;    /**< Function Ptr for sending message from the MCTP I2C Binding layer */
                                                    /**< to firmware I2C Driver */
    FPTR_MCTP_I2C_DEV_CFG_SET FPtrMctpI2cEnable;    /**< Function Ptr for Configuring the Master/Slave device with the */
                                                    /**< Initialization Parameters at SOD */
} MCTP_I2C_FW_INTERFACE, *PTR_MCTP_I2C_FW_INTERFACE;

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
 * @brief      mctpI2ciFwInterfaceReg() is an API for the Platform Firmware
 *             to register itself with MCTP I2C Binding Layer
 *
 * @details    Platform Firmware will register itself with MCTP I2C Binding Layer
 *             at the start of the day (at SOD) using this function. MCTP I2C Binding
 *             should be in operational state before it makes a
 *             call to mctpI2ciFwInterfaceReg().
 *
 * @param[in]  PtrMctpI2cFwInterface is pointer to @ref MCTP_I2C_FW_INTERFACE
 *             structure that contains all function pointers that
 *             I2C Binding Layer will use to communicate with Platform Firmware.
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_MODULE_NOT_INITIALIZED (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpI2ciFwInterfaceReg (PTR_MCTP_I2C_FW_INTERFACE PtrMctpI2cFwInterface);

/**
 * @brief      mctpI2ciFwPktSendCompletion() is an API for the Platform Firmware to forward the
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
 * @param[in]  CompletionArg is the message identifier used by the Binding layer when sending the packet
 *             to Platform Firmware. platform firmware will send back the same message identifier
 *             while sending response message to Binding Layer.
 * @param[in]  TransmittedLength is the length of the message successfully transmitted over the
 *             physical medium. MCTP Transport layer shall use this value on error cases
 *             to identify for re-transmitting the message from this failed Byte transfer.
 * @param[in]  MctpI2cStatus value is populated by Platform firmware for this MCTP Packet
 *             completion. It shall be returning various error code based on error on the Bus.
 *             Following are the error code populated by Platform firmware
 *             MCTP_SEND_STATUS_OK (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_DEV_BUSY (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_HW_ERROR (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_I2C_ADDR_NACK_FAIL (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_I2C_DATA_NACK_FAIL (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_I2C_ARB_FAIL (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_I2C_FAIRNESS_ARB_FAILED (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_I2C_SDA_STUCK_REC_IN_PRG (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_I2C_TMO (@ref MCTP_SEND_STATUS)
 * @param[in]  FailedPktIdx Index of the failed packet which starts from 0.
 *             This is applicable only when PktTxSts is not equal to ISTWI_STS_GOOD(@ref ISTWI_STS).
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpI2ciFwPktSendCompletion (MCTP_U32 CompletionArg, MCTP_U32 TransmittedLength, MCTP_SEND_STATUS MctpI2cStatus, MCTP_U8 FailedPktIdx);

/**
 * @brief      mctpI2ciFwPktRcv() is an API for the Platform Firmware to forward the
 *             MCTP Packet received from the I2C Physical Medium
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
 * @param[in]  PtrMctpI2cPkt is the pointer to the MCTP message received over
 *             I2C physical transport layer. The messgae  shall have entire
 *             MCTP message including I2C Binding and Base MCTP header. MCTP I2C 
 *             binding Layer shall do its job by only looking  into I2C 
 *             header and forward rest of the message to MCTP Core layer.
 * @param[in]  MctpI2cPktSize is size in bytes of the message pointed to by
 *             PtrMctpI2cPkt
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_EOM_PKT_RECEIVED (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_NO_MORE_PKT (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpI2ciFwPktRcv (PMCTP_U8 PtrMctpI2cPkt, MCTP_U16 MctpI2cPktSize);

/**
 * @brief Gets the device parameters associated with the given device Mode.
 *
 * @param[in]  MctpI2cDevMode           Device/Channel mode (@ref MCTP_I2C_DEV_MODE)
 * @param[in]  PtrMctpI2cConfigParams   Pointer to the Configuration Parameters (@ref MCTP_I2C_CONFIG_PARAMS)
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpI2ciFwDevCfgGet(MCTP_I2C_DEV_MODE MctpI2cDevMode, PTR_MCTP_I2C_CONFIG_PARAMS PtrMctpI2cConfigParams);

/**
 * @brief      mctpI2ciFwEnable() is the API function for Firmware to
 *             enable the MCTP I2C Binding layer. This API should be called
 *             after Firmware registers all MCTP I2C functions with MCTP I2C 
 *             Binding using @ref mctpI2ciFwInterfaceReg() API.
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_INIT_MODULE_FAILED (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpI2ciFwEnable(void);

#endif // __MCTP_I2C_FW_API_H
