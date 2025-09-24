/**
 * @file mctpiTransportBinding.h
 *
 * @brief Interface between MCTP Layer and Transport Binding Layer
 *
 * @details This file defines API and Data structures between MCTP and Transport
 *          Binding Layer (i.e. I2C/SMBus/PCIe/I3C Physical Medium)
 *
 * @copyright Copyright 2019-2024 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _MCTP_TRANSPORT_BINDING_H
#define _MCTP_TRANSPORT_BINDING_H

/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */

/**
 * @defgroup mctpTranportBinding Interface between MCTP Layer and Transport Binding Layer.
 * @brief Definitions for Interfaces between MCTP Layer and Transport Binding Layer
 *        (i.e. I2C/SMBus/PCIe/I3C Physical Medium)
 * @{
 */

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

 /*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */
#define MCTP_PHY_TRANSPORT_MEDIUM_ID_INVALID               0xFF /**< Definition of invalid MCTP physical transport medium.*/

#pragma pack(1)

/**
 * @brief  MCTP_I2C_MASTER_PARAMS structure contains the Master Configuration Parameters
 */
typedef struct _MCTP_I2C_MASTER_PARAMS
{
    union
    {
        struct
        {
            MCTP_U8 I2cPecType            :2;       /**< Bit0-1 PEC Calculation Type for I2C MCTP Packet */
            MCTP_U8 ClkStretchEnable      :1;       /**< Bit2 Clock Stretch Enable/Disable Flag */
            MCTP_U8 FairnessArbEnable     :1;       /**< Bit3 TRUE - Fairness Arbitration Support needs to be enabled  */
            MCTP_U8 MuxOutDetect          :1;       /**< Bit4 MuxOut Detect Support in Firmware. DATA NACK followed by an ADDR NACK */
                                                    /**< FALSE - Disable the MuxOutDetect support */
                                                    /**< TRUE  - Enable the MuxOutDetect support */
            MCTP_U8 Reserved              :3;       /**< Bit5-7 Reserved for future */
        } Bits;
        MCTP_U8     Byte;                           /**< Configuration Parameter Value */
    } CfgParams;                                    /**< Configuration Parameters Structure */

    MCTP_U8         DevAddr;                        /**< Master Device Address of the MCTP EndPoint */
    MCTP_U16        ClkStretchTMOInUs;              /**< Clock Stretch TimeOut in Us */

    /* Retry parameters for Addr NACK failure */
    MCTP_U8         AddrNackRetryCnt;               /**< ADDR NACK Retry Count */
    MCTP_U16        AddrNackDelayInUs;              /**< ADDR NACK Retry Delay in Us between each retry */
                                                    /**< Value 0 means, immediate retry */

    /* Retry parameters for DATA NACK failure */
    MCTP_U8         DataNackRetryCnt;               /**< DATA NACK Retry Count */
    MCTP_U16        DataNackDelayInUs;              /**< DATA NACK Retry Delay in Us between each retry */
                                                    /**< Value 0 means, immediate retry */

    /* Retry parameters for arbitration specific failure */
    MCTP_U8         ArbRetryCnt;                    /**< Arbitration Retry Count */
    MCTP_U16        ArbRetryDelayInUs;              /**< Arbitration Retry Delay in Us between each retry */
                                                    /**< Value 0 means, immediate retry */

    MCTP_U16        AvgByteBusTmoInUs;              /**< Average Byte transfer timeout in Us */
    MCTP_U8         IdleWindowTimeInUs;             /**< Fairness Idle Window Monitor Time in Us */
    MCTP_U8         IdleDelayTimeInUs;              /**< this is valid only if IdleWindowTimeInUs is non-zero value */
    MCTP_U16        IdleDetectionMaxTMOInMs;        /**< Bus Idle Detection Timeout in Milli Sec */
    MCTP_U8         BusStuck0RecTriggerTMOInSec;    /**< BusStuck Recovery time in Sec Value 0 means, no BusStuck0 Recovery */
} MCTP_I2C_MASTER_PARAMS, *PTR_MCTP_I2C_MASTER_PARAMS;

/**
 * @brief  MCTP_I2C_SLAVE_PARAMS structure contains the Slave Configuration Parameters
 */
typedef struct _MCTP_I2C_SLAVE_PARAMS
{
    union
    {
        struct
        {
            MCTP_U8 I2cPecType            :2;   /**< PEC Calculation Type for I2C MCTP Packet */
            MCTP_U8 ClkStretchEnable      :1;   /**< Clock Stretch Enable/Disable Flag */
            MCTP_U8 Reserved              :5;   /**< Reserved for future */
        } Bits;
        MCTP_U8     Byte;                      /**< Configuration Parameter Value */
    } CfgParams;                                /**< Configuration Parameters Structure */

    MCTP_U8    DevAddr;                         /**< Slave Device Address of the Controller */
    MCTP_U16   ClkStretchTMOInUs;               /**< Clock Stretch TimeOut in Us */
    MCTP_U16   AvgByteBusTmoInUs;               /**< Average Byte transfer timeout in Us */
} MCTP_I2C_SLAVE_PARAMS, *PTR_MCTP_I2C_SLAVE_PARAMS;

/**
 *  @brief MCTP I2C Initialization Parameters Structure
 *
 * @details This Structure contains the initialization parameters required for
 *          I2C Physical Medium also the configuration features which needs to be
 *          Supported by I2C Binding Layer.
 */
typedef struct _MCTP_I2C_INIT_PARAMS
{
    MCTP_U8                BusSpeedCode;       /**< Bus Speed Code */
    MCTP_I2C_MASTER_PARAMS MasterInitParams;   /**< Master Init Parameters @ref MCTP_I2C_MASTER_PARAMS */
    MCTP_I2C_SLAVE_PARAMS  SlaveInitParams;    /**< Slave Init Parameters @ref MCTP_I2C_SLAVE_PARAMS */
} MCTP_I2C_INIT_PARAMS, *PTR_MCTP_I2C_INIT_PARAMS;

/**
 *  @brief MCTP PCIE Initialization Parameters Structure
 *
 * @details This Structure contains the initialization parameters required for
 *          PCIE Physical Medium also the configuration features which needs to be
 *          Supported by PCIE Binding Layer.
 */
typedef struct _MCTP_PCIE_INIT_PARAMS
{
    MCTP_U16 PcieTargetId;              /**< PCIE Target ID of the MCTP End-Point */
} MCTP_PCIE_INIT_PARAMS, *PTR_MCTP_PCIE_INIT_PARAMS;

/**
 * @brief MCTP_SEND_FLAGS structure contains the flags used by MCTP for any additional information
 *         required on sending the MCTP message
 */
typedef union _MCTP_SEND_FLAGS
{
    struct
    {
        MCTP_U32 ImmediateSend :1;  /**< Bit0 Flag to send the MCTP packet immediately on the physical medium. */
                                    /**< If Platform Firmware unable to send this MCTP Packet immediately over the physical Medium it shall return MCTP_STATUS_DEV_BUSY. */
        MCTP_U32 IsRetry       :1;  /**< Bit1 Flag to indicate the binding layer that this packet is a retry packet from MCTP. */
                                    /**< Currently in burst mode for I3C/I2C it's used for skipping the PEC Calculation. */
        MCTP_U32 Reserved      :30; /**< Bit2-31 Reserved */
    } u;                            /**< Union access of @ref MCTP_SEND_FLAGS */
    MCTP_U32 Flags;                 /**< Byte access of @ref MCTP_SEND_FLAGS */
} MCTP_SEND_FLAGS;

#if F_OOB_LIB_I3C_SUPPORT
/**
 *  @brief MCTP I3C slave initialization parameters structure
 */
typedef struct _MCTP_I3C_FW_SLAVE_INIT_PARAMS
{
    union
    {
        struct
        {
            MCTP_U8 I3cPecType            :2;   /**<Bit0-1 PEC Calculation Type for I3C MCTP Packet */
            MCTP_U8 Reserved              :6;   /**<Bit2-7 Reserved for future */
        } Bits;                                 /**< Bits access to CfgParams */
        MCTP_U8     Byte;                       /**< Configuration parameter byte value */
    } CfgParams;                                /**< Configuration parameters structure */

    MCTP_U8  XferMode;                          /**< DataTransfer mode SDR/DDR */
    MCTP_U8  HJNackRetryCount;                  /**< Retry HJ after NACK */
    MCTP_U8  HJRetryCount;                      /**< interval between NACK receive and retry start  */
    MCTP_U8  IbiRetryCount;                     /**< Retry due to timeout*/
    MCTP_U8  IbiNackRetryCount;                 /**< Retry IBI after NACK */
    MCTP_U8  TxPktRetryCount;                   /**< Tx packet retry count in the driver */
    MCTP_U8  TxPktBindingRetryCount;            /**< Tx packet rety count in the binding layer */
    MCTP_U8  DynamicAddr;                       /**< Dynamic slave address */
    MCTP_U8  Reserved;                          /**< Reserved */
    /**
     * The library expects the maximum read length value which is used to calculate the maximum buffer required for disassembling a MCTP message
     * from MCTP applications, in bytes.
     * When the library is initializing the platform shim, the MaxReadLen will configure the current supported TX/Send MTU size for the corresponding binding type.
     */
    MCTP_U16 MaxReadLen;
    /**
     * The library expects the maximum write length value which is used to calculate the maximum buffer required for assembling a MCTP message
     * from transport binding, in bytes.
     * When the library is initializing the platform shim, the MaxWriteLen will configure the current supported RX/Receive MTU size for the corresponding binding type.
     */
    MCTP_U16 MaxWriteLen;
    MCTP_U16 HjWaitTimeBeforeRetry;             /**< Interval between two consecutive HJ retries */
    MCTP_U16 IbiNackRetryInterval;              /**< Interval between NACK receive and retry start  */
    MCTP_U16 IbiWaitTimeBeforeRetry;            /**< Interval between two consecutive IBI retries */
    MCTP_U16 WaitTimeBeforeTxPktRetry;          /**< Wait time before retrying the private read/tx packet after ibi ack */
    MCTP_U16 TxPktBindingRetryIntervalInMs;     /**< Tx packet binding layer retry inteval, in milliseconds */
    MCTP_U16 InterPktDelay;                     /**< Delay between the private read completion and the next packet IBI request sent from controller to primary, in milliseconds. */
    MCTP_U16 Reserved1;                         /**< Reserved1 */
} MCTP_I3C_FW_SLAVE_INIT_PARAMS, *PTR_MCTP_I3C_FW_SLAVE_INIT_PARAMS;

/**
 * @brief MCTP I3C firmware initialization parameters structure
 *
 * @details This Structure contains the initialization parameters required for
 *          I3C Physical Medium also the configuration features which needs to be
 *          Supported by I3C Binding Layer.
 */
typedef struct _MCTP_I3C_FW_INIT_PARAMS
{
    MCTP_U8    I3cDataRate;                       /**< I3C data rate @ref MCTP_I3C_MAX_DATA_RATE */
    MCTP_U8    Reserved[3];                       /**< Reserved */
    MCTP_I3C_FW_SLAVE_INIT_PARAMS  SlaveParams;   /**< Slave Init Parameters @ref MCTP_I3C_FW_SLAVE_INIT_PARAMS */
} MCTP_I3C_FW_INIT_PARAMS, *PTR_MCTP_I3C_FW_INIT_PARAMS;

/**
 * @brief MCTP I3C firmware initialization parameters structure
 *
 * @details This Structure contains the initialization parameters required for
 *          I3C Physical Medium also the configuration features which needs to be
 *          Supported by I3C Binding Layer.
 */
typedef struct _MCTP_I3C_INIT_PARAMS
{
    MCTP_U16 SlvRcvBuffSize;     /**< Slave receive buffer size */
    MCTP_U16 Reserved;           /**< Reserved */
    PMCTP_U8 PtrSlaveRcvBuffer;  /**< Pointer to slave receive buffer used to receive the MCTP message from platform firmware */
    PMCTP_U8 PtrMemI3cBinding;   /**< Pointer to memory allocated for the I3C binding data structures */
} MCTP_I3C_INIT_PARAMS, *PTR_MCTP_I3C_INIT_PARAMS;
#endif

/**
 * @brief MCTP message send packet information
 *
 * @details This structure used by the MCTP core to send messages over the particular transport binding layer.
 *          It contains all the essential information that is required by transport binding and platform firmware
 *          for transporting the MCTP packet.
 */
typedef struct _MCTP_SEND_PKT_INFO
{
    MCTP_U8         TotalNumPkts;      /**< Total number of packets to be transmitted as part of this message */
    MCTP_U8         Reserved[3];       /**< Reserved */
    MCTP_U16        TotalMctpPktSize;  /**< Total message length to be transmitted including the MCTP message header for each packets but excluding the aligned bytes */
    MCTP_U16        PktXferSize;       /**< Length of the first or middle pkt length */
    MCTP_U16        PktAlignBufSize;   /**< Length of the packet after the tx buffer alignment */
    MCTP_U16        DestTargetId;      /**< Destination address of the respective Transport Binding medium(i.e I2C/I3C/PCIe). */
                                       /**< For ex, it will be destination slave address for I2C */
    PMCTP_U8        PtrMctpPkt;        /**< Pointer to the Tx buffer which is based on byte alignment requested by platform */
    MCTP_SEND_FLAGS SendFlags;         /**< Send flags used by MCTP @ref MCTP_SEND_FLAGS */
} MCTP_SEND_PKT_INFO, *PTR_MCTP_SEND_PKT_INFO;

#pragma pack()

/*******************************************************************************
 * Global macros associated with this module                                   *
 *******************************************************************************
 */

/*******************************************************************************
 * Global inline functions associated with this module                         *
 *******************************************************************************
 */

/**
 * @brief      mctpiI2cPhyMediumHdrSizeGet() is an API for MCTP Transport Layer to get the I2C
 *             Transport Binding Physical Medium Header Size
 *
 * @return     Size of I2C Physical Medium Header Size
 */
MCTP_INLINE MCTP_U8 mctpiI2cPhyMediumHdrSizeGet (void)
{
#ifdef  F_OOB_LIB_I2C_SUPPORT
    return (MCTP_U8)(sizeof(MCTP_I2C_PHY_MEDIUM_HDR_PAYLOAD));
#else
    return (MCTP_U8)0;
#endif
}

/**
 * @brief      mctpiI2cPhyMediumFooterSizeGet() is an API for MCTP Transport Layer to get the I2C
 *             Transport Binding Physical Medium footer size
 *
 * @return     Size of I2C Physical Medium footer size
 */
MCTP_INLINE MCTP_U8 mctpiI2cPhyMediumFooterSizeGet (void)
{
#ifdef  F_OOB_LIB_I2C_SUPPORT
    return (MCTP_U8)MCTP_I2C_SIZE_OF_PEC_BYTE;
#else
    return (MCTP_U8)0;
#endif
}

/**
 * @brief      mctpiPciePhyMediumHdrSizeGet() is an API for MCTP Transport Layer to get the PCIe
 *             Transport Binding Physical Medium Header Size
 *
 * @retval     Size of PCIE Physical Medium Header Size
 */
MCTP_INLINE MCTP_U8 mctpiPciePhyMediumHdrSizeGet (void)
{
    return (MCTP_U8)(sizeof(MCTP_PCIE_PHY_MEDIUM_HDR));
}

#if F_OOB_LIB_I3C_SUPPORT
/**
 * @brief      mctpiI3cPhyMediumHdrSizeGet() is an API for MCTP Transport Layer to get the I3C
 *             Transport Binding Physical Medium Header Size
 *
 * @return     Size of I3C Physical Medium Header Size
 */
MCTP_INLINE MCTP_U8 mctpiI3cPhyMediumHdrSizeGet (void)
{
    return (MCTP_U8)0;
}

/**
 * @brief      mctpiI3cPhyMediumFooterSizeGet() is an API for MCTP Transport Layer to get the I3C
 *             Transport Binding Physical Medium footer size
 *
 * @return     Size of I3C Physical Medium footer size
 */
MCTP_INLINE MCTP_U8 mctpiI3cPhyMediumFooterSizeGet (void)
{
    return (MCTP_U8)MCTP_I3C_SIZE_OF_PEC_BYTE;
}
#endif

/*******************************************************************************
 * Public function prototypes from associated C files                          *
 *******************************************************************************
 */

/**
 * @brief      mctpiI2cInit() is an API for MCTP Transport Layer to Initialize the I2C Binding
 *             layer and brings it to operational state.
 *
 * @details    This function setups all required infrastructure for I2C Binding Layer.
 *
 * @note       Transport Layer should calls this function to initialize Binding Layer
 *             before it starts Sending any MCTP packets over I2C Physical Medium.
 *
 * @param[in]  PtrMctpI2cInitParams is a pointer to @ref MCTP_I2C_INIT_PARAMS
 *             structure that contains all initialization parameters of I2c Binding Layer
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_INIT_MODULE_FAILED (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpiI2cInit (PTR_MCTP_I2C_INIT_PARAMS PtrMctpI2cInitParams);

/**
 * @brief      mctpiPcieInit() is an API for MCTP Transport Layer to Initialize the PCIe Binding
 *             layer and brings it to operational state.
 *
 * @details    This function setups all required infrastructure for PCIe Binding Layer.
 *
 * @note       Transport Layer should calls this function to initialize Binding Layer
 *             before it starts Sending any MCTP packets over PCIe Physical Medium.
 *
 * @param[in]  PtrMctpPcieInitParams is a pointer to @ref MCTP_PCIE_INIT_PARAMS
 *             structure that contains all initialization parameters of PCIE Binding Layer
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_INIT_MODULE_FAILED (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpiPcieInit (PTR_MCTP_PCIE_INIT_PARAMS PtrMctpPcieInitParams);

/**
 * @brief      mctpiI2cPktSend() is an API for the MCTP Layer to send
 *             MCTP Packet to Transport Layer via I2C Physical Medium
 *
 * @param[in]  PtrMctpPktInfo  Pointer to the message information to be transmitted(@ref MCTP_SEND_PKT_INFO)
 * @param[in]  MctpCompArg is the packet identifier used by the MCTP.
 *             Response packet needs to be sent with this completion argument.
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_TX_FAILURE (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_HW_ERROR (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_DEV_BUSY (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_I2C_SDA_STUCK_REC_IN_PRG (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_I2C_FAIRNESS_ARB_FAILED (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_INVALID_PARAM (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpiI2cPktSend(PTR_MCTP_SEND_PKT_INFO PtrMctpPktInfo, MCTP_U32 MctpCompArg);

/**
 * @brief      mctpiPciePktSend() is an API for the MCTP Layer to send
 *             MCTP Packet to Transport Layer via PCIe Physical Medium
 *
 * @param[in]  DestTargetId is the PCIe Target address where the packet
 *             has to be sent.
 * @param[in]  PtrMctpPkt is the pointer to the MCTP packet that MCTP has prepared.
 *             It should have buffer for entire MCTP packet along with the Physical Medium Header.
 *             MCTP Base Layer should fill MctpPayLoad except Physical Medium Header. PCIe Binding will prepare
 *             MctpPciePhyMedHdr before it forwards the packet to Platform firmware.
 * @param[in]  MctpPktsize is size in bytes of the packet pointed to by
 *             PtrMctpPkt
 * @param[in]  CompletionArg is the packet identifier used by the MCTP.
 *             Response packet needs to be sent with this completion argument.
 * @param[in]  ImmediateSend to send the MCTP Packet immediately on the physical medium. If Platform Firmware unable to send
 *             this MCTP Packet immediately over the physical Medium it shall return MCTP_STATUS_DEV_BUSY. MCTP Base Layer shall retry
 *             the packet at deferred time.
 * @param[in]  PhysTransportSpecific is physical transport layer related flags. It may be required by the
 *             specific physical transport layer while sending a packet (response packet).
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_DEV_BUSY (@ref MCTP_STATUS)
 *
 */
MCTP_STATUS mctpiPciePktSend(MCTP_U16 DestTargetId, PMCTP_U8 PtrMctpPkt, MCTP_U32 MctpPktsize,
                                    MCTP_U32 CompletionArg, MCTP_BOOL8 ImmediateSend, MCTP_U8 PhysTransportSpecific);

/**
 * @brief      mctpiPktSendCompletion() is an API for the Transport Binding Layer to forward the
 *             completion of the Tx MCTP Packet.
 *
 * @note       MCTP Transport should not initiate any new request on the
 *             response processing context. In case MCTP Transport application wants to
 *             initiate a new request after processing the response packet
 *             of a previous request, it has to first release the
 *             response processing thread and then start a new thread to send
 *             out new request.
 *
 * @param[in]  MctpBindingType is the physical transport medium used to transmit the
 *             MCTP Packet (@ref MCTP_PHYS_TRANSPORT_BINDING_TYPE)
 * @param[in]  CompletionArg is the packet identifier used by the MCTP when sending the packet.
 *             Binding layer will send back the same packet identifier
 *             while sending response packet to MCTP.
 * @param[in]  PktSendStatus value is populated by Binding Layer for this MCTP Packet
 *             completion. It shall be returning various error code based on error on the Bus.
 *             Following are the error code populated by Platform firmware
 *             MCTP_SEND_STATUS_OK (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_ERROR (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_DEV_BUSY (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_TX_FAILURE (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_HW_ERROR (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_I2C_ADDR_NACK_FAIL (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_I2C_DATA_NACK_RETRY_EXHAUSTED - Data NACK Retry Count Exhausted (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_I2C_ARB_FAIL (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_I2C_FAIRNESS_ARB_FAILED (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_I2C_SDA_STUCK_REC_IN_PRG (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_MTU_LEN_MISMATCH (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_I3C_PKT_RETRY_EXHAUSTED (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_I3C_TMO (@ref MCTP_SEND_STATUS)
 *             MCTP_SEND_STATUS_BUSY (@ref MCTP_SEND_STATUS)
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpiPktSendCompletion(MCTP_PHYS_TRANSPORT_BINDING_TYPE MctpBindingType, MCTP_U32 CompletionArg,
                                        MCTP_SEND_STATUS PktSendStatus);

/**
 * @brief      mctpiPktRcv() is an API for the Transport Binding Layer to forward the
 *             Rx MCTP Packet.
 *
 * @note       MCTP Transport should not initiate any new request on the
 *             response processing context. In case MCTP Transport application wants to
 *             initiate a new request after processing the response packet
 *             of a previous request, it has to first release the
 *             response processing context and then start a new context to send
 *             out new request.
 *
 * @param[in]  MctpBindingType is the physical transport medium used to transmit the
 *             MCTP Packet (@ref MCTP_PHYS_TRANSPORT_BINDING_TYPE)
 * @param[in]  SrcTargetId is the Transport Binding Source(i.e I2C/PCIe) address from where the packet
 *             is received.
 * @param[in]  PtrPayload is the pointer to the MCTP packet received from the Physical Transport
 *             Binding Layer. It should have entire MCTP packet Buffer. MCTP Base Layer should not interpret
 *             MctpAppPayLoad and should be able to process the packet without
 *             knowing the content of MctpAppPayLoad. MCTP Base layer should copy the received packet to its
 *             own buffer before returning this context.
 * @param[in]  PayloadSize is size in bytes of the packet pointed to by
 *             PtrPayload
 * @param[in]  PhysTransportSpecific is physical transport layer related flags. It may be required by the
 *             specific physical transport layer while sending a packet (response packet).
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_EOM_PKT_RECEIVED (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_NO_MORE_PKT (@ref MCTP_STATUS)
 *
 */
MCTP_STATUS mctpiPktRcv(MCTP_PHYS_TRANSPORT_BINDING_TYPE MctpBindingType, MCTP_U16 SrcTargetId,
                                PMCTP_U8 PtrPayload, MCTP_U32 PayloadSize, MCTP_U8 PhysTransportSpecific);


/**
 * @brief      mctpPcieiInfoDump() function dumps PCIe transport information for MCTP Module
 *
 * @details   Display strucutre information which is used to keep all contexts
 *            of MCTP Pcie transport Binding Layer.
 *
 * @return    None
 */
void mctpPcieiInfoDump(void);

/**
 * @brief      mctpI2ciFwDbgDump() is an API for the MCTP Layer to dump
 *             all data structures, global variables etc of all I2C Binding Layer.
 */
void mctpI2ciFwDbgDump(void);

/**
 * @brief       mctpiIsPhysTransBindPktRetryEnabled() function is used to check Packet Retry is enabled or not
 *              for given MCTP Physical Transport Binding Type.
 *
 * @note        By default it will return 0 if given binding type is not found in the list.
 *
 * @param[in]   MctpPhyTransportBindingType is the Physical transport Medium type.
 *
 * @retval      TRUE  if Packet Retry is enabled
 *              FALSE if Packet Retry is disabled
 */
MCTP_BOOL8 mctpiIsPhysTransBindPktRetryEnabled(MCTP_PHYS_TRANSPORT_BINDING_TYPE MctpPhyTransportBindingType);

/**
 * @brief       mctpiBindingFlagIsRetryFrmFailPktGet() function is used to get IsRetryFrmFailPkt binding flag.
 *
 * @note        By default it will return 0 if given binding type is not found in the list.
 *
 * @param[in]   MctpPhyTransportBindingType is the Physical transport Medium type.
 *
 * @retval      TRUE/FALSE - MCTP binding flag IsRetryFrmFailPkt
 */
MCTP_BOOL8 mctpiBindingFlagIsRetryFrmFailPktGet(MCTP_PHYS_TRANSPORT_BINDING_TYPE MctpPhyTransportBindingType);

#if F_OOB_LIB_I3C_SUPPORT
/**
 * @brief      mctpiI3cPktSend() is an API for the MCTP Layer to send
 *             MCTP Packet to Transport Layer via I3C Physical Medium
 *
 * @param[in]  PtrMctpPktInfo  Pointer to the message information to be transmitted(@ref MCTP_SEND_PKT_INFO)
 * @param[in]  CompArg is the packet identifier used by the MCTP.
 *             Response packet needs to be sent with this completion argument.
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_INVALID_PARAM (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_HW_ERROR (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_DEV_BUSY (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_MTU_LEN_MISMATCH (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_PHY_MED_NOT_READY (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_BUSY (@ref MCTP_STATUS)
 *
 */
MCTP_STATUS mctpiI3cPktSend(PTR_MCTP_SEND_PKT_INFO PtrMctpPktInfo, MCTP_U32 CompArg);

/**
 * @brief mctpiI3cInfoDump() is an API for the MCTP Layer to dump
 *        all data structures, global variables etc of I3C Binding Layer.
 */
void mctpiI3cInfoDump(void);

/**
 * @brief      mctpiI3cInit() is an API for MCTP Transport Layer to Initialize the I3C Binding
 *             layer and brings it to operational state.
 *
 * @details    This function setups all required infrastructure for I3C Binding Layer.
 *
 * @note       Transport Layer should calls this function to initialize Binding Layer
 *             before it starts Sending any MCTP messages.
 *
 * @param[in]  PtrFwInitParams is a pointer to @ref MCTP_I3C_FW_INIT_PARAMS
 *             structure that contains all initialization parameters from platform to I3c Binding Layer
 * @param[in]  PtrMctpI3cInitParams is a pointer to @ref MCTP_I3C_INIT_PARAMS
 *             structure that contains initialization parameters of I3c Binding Layer from MCTP core
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_INIT_MODULE_FAILED (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpiI3cInit (PTR_MCTP_I3C_FW_INIT_PARAMS PtrFwInitParams, PTR_MCTP_I3C_INIT_PARAMS PtrMctpI3cInitParams);

/**
 * @brief  mctpiI3cMemReqGet() is an API for MCTP Transport Layer and it calculates
 *         the memory required to support the I3C binding layer.
 *
 * @return Returns the total memory required
 */
MCTP_U32 mctpiI3cMemReqGet(void);
#endif

/** @} mctpTranportBinding */
#endif // __MCTP_TRANSPORT_BINDING_H
