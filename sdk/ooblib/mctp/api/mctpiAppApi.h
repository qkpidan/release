/**
 * @file mctpiAppApi.h
 *
 * @brief   Interfaces Between MCTP core and Mctp message handler (i.e, Mctp Apps)
 *
 * @details This file defines the API and data structures between Mctp Core
 *          module and Mctp App modules (like PLDM based applications, BRCM
 *          VDM, SPDM etc.).
 *
 * @copyright Copyright 2019-2024 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _MCTP_APP_API_H
#define _MCTP_APP_API_H


/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */
 /**
 * @defgroup mctpAppApi Interfaces Between MCTP core and Mctp Message Handler
 * @brief    Definitions for APIs and Data Structures between Mctp Core
 *           module and Mctp App modules (like PLDM based applications, BRCM
 *           VDM, SPDM etc.)
 * @{
 **/
/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */
 /** Invalid Mctp App Msg Identifier. */
#define MCTP_APP_MSGID_INVALID  0xFFFFFFFF

/** Invalid MCTP SM SPDM session ID */
#define MCTP_SM_SPDM_SESSION_ID_INVALID   (0xFFFFFFFF)

/** Assembly Buffer len overflow identifier */
#define MCTP_INVALID_ASSEMBLY_BUF_LEN                      (0xFFFFFFFF)


/*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */

/** Definition of a MCTP Message Identifier type used by MCTP APPs.*/
typedef MCTP_U32 MCTP_APP_MSG_ID;

/** Definition of a MCTP Message Identifier pointer type used by MCTP APPs.*/
typedef PMCTP_U32 PTR_MCTP_APP_MSG_ID;

/** Definition of a pointer type of MCTP Message .*/
typedef PMCTP_U8 PTR_MCTP_APP_MSG;

/** Definition of MCTP Network Identifier.*/
typedef MCTP_UUID MCTP_NETWORK_ID;

/** Definition of a pointer type of MCTP Network Identifier.*/
typedef PTR_MCTP_UUID PTR_MCTP_NETWORK_ID;


/**
 * @brief The MCTP_APP_MSG_ASSEMBLY_ERROR enumeration creates a definition
 *        for all possible error codes that can occur during the assembly
 *        of a Mctp message.
 *
 * @todo  MCTP_APP_MSG_ASSEMBLY_ERROR enumeration is the place holder for
 *        all possible error codes that can occur during the assembly
 *        of an Mctp message. We shall keep on adding  status codes as we move
 *        to advance design phase and implementation.
 */
typedef enum _MCTP_APP_MSG_ASSEMBLY_ERROR
{
    MCTP_APP_MSG_ASSEMBLY_ERROR_ABORT_PKT_SIZE_INCORRECT        = 0x0, /**< Message assembly is aborted due to incorrect size of incoming packet.*/
    MCTP_APP_MSG_ASSEMBLY_ERROR_ABORT_MIDDLE_PKT_SIZE_INCORRECT = 0x1, /**< Message assembly is aborted due to incorrect size of incoming middle packet.*/
    MCTP_APP_MSG_ASSEMBLY_ERROR_ABORT_END_PKT_SIZE_INCORRECT    = 0x2, /**< Message assembly is aborted due to incorrect size of incoming end packet.*/
    MCTP_APP_MSG_ASSEMBLY_ERROR_ABORT_SEQ_NUM_INCORRECT         = 0x3, /**< Message assembly is aborted due to incorrect sequence of incoming packet.*/
    MCTP_APP_MSG_ASSEMBLY_ERROR_ABORT_NEW_PKT_RCVD              = 0x4, /**< Message assembly is aborted as a packet with SOM is received for the message terminus.*/
    MCTP_APP_MSG_ASSEMBLY_ERROR_TIMEOUT                         = 0x5, /**< Message assembly timeout Error */
    MCTP_APP_MSG_ASSEMBLY_ERROR_BUF_OVERRUN                     = 0x6, /**< Message assembly is aborted due to assembly buffer length overflow */
    MCTP_APP_MSG_ASSEMBLY_ERROR_COUNT,

} MCTP_APP_MSG_ASSEMBLY_ERROR;

/**
 * @brief The MCTP_ROUTING_FLAG enumeration creates a definition
 *        for routing a message through MCTP layer to and from  different message
 *        layers.
 */
enum _MCTP_ROUTING_FLAG
{
    MCTP_ROUTING_FLAG_RESERVED       = 0x0,   /**< Defines the default flag where there is no encrypted messages are being routed through MCTP */
    MCTP_ROUTING_FLAG_SEND           = 0x1,   /**< Defines the flag where the messages should be routed to the interface for sending over the bus */
    MCTP_ROUTING_FLAG_DECRYPT        = 0x2,   /**< Defines the flag where the messages should be routed to SM SPDM message layer for decrypting the message */
    MCTP_ROUTING_FLAG_ENCRYPT        = 0x3,   /**< Defines the flag where the messages should be routed to SM SPDM message layer for encrypting the message */
    MCTP_ROUTING_FLAG_ENCRYPT_ERROR  = 0x4,   /**< Defines the flag where the encryption/decryption error happened in SM SPDM layer */
    MCTP_ROUTING_FLAG_COUNT,                  /**< Max number of routing flag entries */
};

/** Definition of MCTP_ROUTING_FLAG */
typedef MCTP_U8 MCTP_ROUTING_FLAG;

#pragma pack(1)
/**
 * @brief The MCTP_ADDR structure defines an unique Mctp address of an MCTP endpoint
 *        across multiple MCTP networks. The structure contains Mctp endpoint identifier
 *        and index of Mctp network identifiers table maintained by MCTP Module.
 */
typedef struct _MCTP_ADDR
{
    union
    {
        struct
        {
            MCTP_U8 Eid;                      /**< Mctp endpoint identifier.*/
            MCTP_U8 Reserved[3];              /**< Reserved */
            MCTP_NETWORK_ID MctpNetworkId;    /**< Mctp network identifier*/
        } MctpAddrDetails;
        MCTP_U8 MctpAddrBytes[1];             /**< 1 bytes of MctpAddrDetails.*/
    } u;                                  /**< Base union */
} MCTP_ADDR, *PTR_MCTP_ADDR;

/**
 * @brief The MCTP_MSG_SMSPDM_INFO structure contains information that will
 *        be used by an MCTP/MCTP App  layers for routing SM SPDM messages.
 */
typedef struct _MCTP_MSG_SMSPDM_INFO
{
    MCTP_ADDR                 MctpMsgRcvIntfAddr;    /**< Defines the Unique identifier of the destionation Mctp endpoint as defined in @ref MCTP_ADDR.*/
                                                     /**< This will be used mainly to drop the messages which came on different interface in the current session */
    MCTP_U32                  SmSessionId;           /**< Defines the associated session Id if any, Otherwise it will have a invalid session ID (0xFFFFFFFF).*/
    MCTP_U32                  SmSendCtxId;           /**< Defines the associated send context Ids if any, Otherwise it will have a invalid ctx Ids(0xFFFFFFFF).*/
} MCTP_MSG_SMSPDM_INFO, *PTR_MCTP_MSG_SMSPDM_INFO;

/**
 * @brief The MCTP_MSG_TERMINUS_INFO structure contains information that are
 *        needed by an MCTP App for Mctp request/response model.
 */
typedef struct _MCTP_MSG_TERMINUS_INFO
{
    MCTP_U8                   MctpMsgTag;             /**< Mctp msg tag of the received message.*/
    MCTP_BOOL8                MctpTagOwner;           /**< Mctp TO bit of the received message.*/
    MCTP_U8                   Reserved[2];            /**< Reserved */
    MCTP_ADDR                 MctpAddr;               /**< Unique identifier of an Mctp endpoint as defined in @ref MCTP_ADDR.*/
    MCTP_MSG_SMSPDM_INFO      MctpSmSpdmInfo;         /**< Relevant information associated with a secured message being routed through MCTP */
    MCTP_U8                   PhysTransportSpecific;  /**< Any specific parameter/Flags that physical transport layer may need while sending */
                                                      /**< the response. For example Pcie tranport layer will pass routing type. Meaning of this */
                                                      /**< field is internal to the specific transport Binding layer.*/
    MCTP_ROUTING_FLAG         RoutingFlag;            /**< Defines the flag, which will help MCTP layer to route messages to/from MCTP App layers */
    MCTP_U8                   Reserved0[2];           /**< Reserved for 4 byte alignement */
} MCTP_MSG_TERMINUS_INFO, *PTR_MCTP_MSG_TERMINUS_INFO;

/** Definition of MCTP_MSG_DEST_INFO type.*/
typedef MCTP_MSG_TERMINUS_INFO MCTP_MSG_DEST_INFO;

/** Definition of MCTP_MSG_SRC_INFO type.*/
typedef MCTP_MSG_TERMINUS_INFO MCTP_MSG_SRC_INFO;

/** Definition of MCTP_MSG_DEST_INFO pointer type.*/
typedef PTR_MCTP_MSG_TERMINUS_INFO PTR_MCTP_MSG_DEST_INFO;

/** Definition of MCTP_MSG_SRC_INFO pointer type.*/
typedef PTR_MCTP_MSG_TERMINUS_INFO PTR_MCTP_MSG_SRC_INFO;

/**
 * @brief EID_MAP_FLAG is used to describe the nature of an @ref EID_TRANSPORT_MEDIUM_MAP entry.
 */
typedef struct _EID_MAP_FLAG
{
    MCTP_U8       PhysicalAddressing:1; /**< Indicates if the  @ref EID_TRANSPORT_MEDIUM_MAP entry */
                                        /**< is created for physical addressing.*/
    MCTP_U8       Reserved:7;           /**<  Reserved field.*/
}EID_MAP_FLAG;

/**
 * @brief EID_TRANSPORT_MEDIUM_MAP is used to map a source EID of an incoming
 *        MCTP message to corresponding physical transport medium.
 */
typedef struct _EID_TRANSPORT_MEDIUM_MAP
{
    MCTP_PHYS_TRANSPORT_BINDING_TYPE MctpBindingType;    /**< MCTP Physical transport medium identifier.*/
    MCTP_U16                         DestTargetId;       /**< Destination address of the respective Transport Binding medium(i.e I2C/PCIe).*/
    EID_MAP_FLAG                     EidMapFlag;         /**< Eid map flag.*/
} EID_TRANSPORT_MEDIUM_MAP, *PTR_EID_TRANSPORT_MEDIUM_MAP;

/**
 * @brief MCTP_APP_DATA structure contains all essential data that MCTP
 *        module needs from each MCTP Application. MCTP Application should
 *        provide these information at start of the day (SOD) using
 *        mctpiAppReg() function.
 */
typedef struct _MCTP_APP_DATA
{
    MCTP_U8     MctpAppVersionCount;                    /**< Supported version count*/
    MCTP_VER32  MctpAppVersion[MCTP_MAX_APP_VERSIONS];  /**< Supported versions by each specific MCTP application.*/
} MCTP_APP_DATA, *PTR_MCTP_APP_DATA;

/**
 * @brief Structure holding the message type list details.
 */
typedef struct _MCTP_MSGTYPE_LIST
{
    MCTP_U8       NumMsgType;                   /**< Number of Message Types registered */
    MCTP_U8       MsgTypeCodes[MCTP_MAX_APP];   /**< Details of MsgType supported*/
} MCTP_MSGTYPE_LIST, *PTR_MCTP_MSGTYPE_LIST;


/**
 * @brief       Function pointer of type FPTR_MCTP_APP_MSG_START_FUNC is used by the MCTP
 *              module to get resources for a new message to assemble its packets.
 *
 * @details     MCTP App will register a function of type FPTR_MCTP_APP_MSG_START_FUNC with Mctp
 *              module at the Start Of the Day (SOD) using MctpiAppReg(). MCTP module shall
 *              call this function to get resources for a new message to assemble its packets.
 *              MCTP assembles the message from SOM to EOM as long as if MCTP header is valid
 *              in the packets.In case if the received message length exceeds the length of the buffer
 *              provided by the applicaion, MCTP module fails the assembly using the function
 *              FPTR_MCTP_APP_MSG_ERROR_FUNC with error MCTP_APP_MSG_ASSEMBLY_ERROR_BUF_OVERRUN
 *              @ref MCTP_APP_MSG_ASSEMBLY_ERROR.
 *
 * @note        MCTP moodule can not validate the PtrMctpMsgBufLen provided by the application.
 *              It is application responsibility to provide the proper length of the buffer it
 *              provides.
 *
 * @param[in]   PtrMctpAppMsg points to msg payload of first Mctp pacekt of a Mctp message.
 * @param[in]   MctpAppMsgSize is size in Bytes of the msg payload pointed by PtrMctpAppMsg.
 * @param[in]   PtrMctpMsgSrcInfo provides information (@ref MCTP_MSG_SRC_INFO) that are needed
 *              by the MCTP App for Mctp request/response model.
 * @param[out]  PtrMctpMsgBuf is buffer pointer provided by the MCTP App to assemble the new message.
 * @param[out]  PtrMctpMsgBufLen is buffer length provided by the MCPT app to assemble the new message.
 * @param[out]  PtrMctpAppMsgId is the identifier of the new message for MCTP App. MCTP Module needs
 *              to pass this identifier in @ref FPTR_MCTP_APP_MSG_RCV_FUNC.
 *
 * @retval      MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval      MCTP_STATUS_ERROR (@ref MCTP_STATUS)
 * @retval      MCTP_STATUS_RESOURCE_UNAVAILABLE (@ref MCTP_STATUS)
 */
typedef MCTP_STATUS (*FPTR_MCTP_APP_MSG_START_FUNC)(PTR_MCTP_APP_MSG PtrMctpAppMsg, MCTP_U32 MctpAppMsgSize, PTR_MCTP_MSG_SRC_INFO PtrMctpMsgSrcInfo,
                                       PMCTP_U8 *PtrMctpMsgBuf, PMCTP_U32 PtrMctpMsgBufLen, PTR_MCTP_APP_MSG_ID PtrMctpAppMsgId);

/**
 * @brief      Function pointer of type FPTR_MCTP_APP_MSG_RCV_FUNC is used by the MCTP
 *             module to forward a received MCTP message after successfully
 *             assembling the entire Mctp message.
 *
 * @details    MCTP App will register a function of type FPTR_MCTP_APP_MSG_RCV_FUNC with Mctp
 *             module at the Start Of the Day (SOD) using MctpiAppReg(). MCTP module shall
 *             call this function after successfully assembling the entire Mctp message.
 *
 * @param[in]  MctpAppMsgId is the message identifier at Mctp app level. Mctp Module needs
 *             to send the same identifier that is returned by the MCTP App
 *             in @ref FPTR_MCTP_APP_MSG_START_FUNC.
 * @param[in]  MctpAppMsgSize is size in Bytes of the MCTP message.
 *             If MctpAppMsgSize = MCTP_INVALID_ASSEMBLY_BUF_LEN means assembly buffer overrun happened
 * @param[in]  PtrMctpMsgSrcInfo provides information (@ref MCTP_MSG_SRC_INFO) that are needed
 *             by an MCTP App for Mctp request/response model.
 *
 * @note       This is an asynchronous interface and it is recommended that MCTP App shall not
 *             process the incoming message inline to the function call. MCTP App also shall
 *             not initiate any send operation inline to the function call. In case the received
 *             message is a request and Mctp app wants to send a response, it has to first release
 *             message-received-thread and then send the response.
 *
 * @note       If the received message is a request message, then MCTP App may need to use
 *             information pointed by PtrMctpMsgSrcInfo while sending the response. In that case MCTP App
 *             needs to copy information as PtrMctpMsgSrcInfo won't be valid after the call returns.
 *
 * @note       If the MctpAppMsgSize is equal to MCTP_INVALID_ASSEMBLY_BUF_LEN , then the MCTP module failed
 *             the assembly with assembly buffer overrun.Respective application can make a decision to reply or
 *             drop the message.
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_ERROR (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_INVALID_PARAM (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_INVALID_MSG_ID (@ref MCTP_STATUS)
 */
typedef MCTP_STATUS (*FPTR_MCTP_APP_MSG_RCV_FUNC)(MCTP_APP_MSG_ID MctpAppMsgId, MCTP_U32 MctpAppMsgSize, PTR_MCTP_MSG_SRC_INFO PtrMctpMsgSrcInfo);

/**
 * @brief       Function pointer of type FPTR_MCTP_APP_MSG_ERROR_FUNC is used by the MCTP
 *              module to inform MCTP App when an error occurs during message assembly.
 *
 * @details     MCTP App will register a function of type FPTR_MCTP_APP_MSG_ERROR_FUNC with Mctp
 *              module at the Start Of the Day (SOD) using MctpiAppReg(). MCTP module shall
 *              call this function to inform MCTP App when an error occurs during message
 *              assembly.
 * @note        MCTP Message buffer provided by the MCTP Application in start function for MctpAppMsgId
 *              will no longer be used by MCTP module after the call returns with status @ref MCTP_STATUS_OK.
 *              MCTP APP can recliam the buffer.
 *
 * @note        If the assembly error is MCTP_APP_MSG_ASSEMBLY_ERROR_BUF_OVERRUN,
 *              application can decide whether to send an error reply message or drop the message.
 *              If application decides to send error message, then FPTR_MCTP_APP_MSG_ERROR_FUNC function should call the
 *              FPTR_MCTP_APP_MSG_RCV_FUNC with the MctpAppMsgSize = MCTP_INVALID_ASSEMBLY_BUF_LEN so that
 *              application understands about the assembly buffer overrun.
 *
 * @param[in]   PtrMctpAppMsgId is the identifier of the message that encountered an error
 *              during message assembly.
 * @param[in]   PtrMctpMsgSrcInfo provides information (@ref MCTP_MSG_SRC_INFO) that are needed
 *              by an MCTP App for Mctp request/response model.
 * @param[in]   MctpAppMsgAssemblyError provides the specific error that is encountered (@ref MCTP_APP_MSG_ASSEMBLY_ERROR).
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_INVALID_MSG_ID (@ref MCTP_STATUS)
 */
typedef MCTP_STATUS (*FPTR_MCTP_APP_MSG_ERROR_FUNC)(MCTP_APP_MSG_ID MctpAppMsgId, PTR_MCTP_MSG_SRC_INFO PtrMctpMsgSrcInfo, MCTP_APP_MSG_ASSEMBLY_ERROR MctpAppMsgAssemblyError);

/**
 * @brief      Function pointer of type FPTR_MCTP_APP_MSG_SEND_COMPLETION_FUNC is used by the MCTP
 *             module to post the completion status for a MCTP message sent by an MCTP App.
 *
 * @note       MCTP Application shall not send a new message inline to this function as this function may
 *             get called in interrupt context. MCTP Application needs to release the execution of the thread
 *             before it can send another message.
 *
 * @details    MCTP App will register a function of type FPTR_MCTP_APP_MSG_SEND_COMPLETION_FUNC with Mctp
 *             module at the Start Of the Day (SOD) using MctpiAppReg(). MCTP module shall
 *             call this function to post the completion status for a MCTP message sent by
 *             the MCTP App.
 *
 * @param[in]  MctpAppMsgId is the message identifier that was sent in @ref mctpiAppMsgSend()
 *             by the MCTP APP.
 * @param[in]  MctpAppMsgSendStatus provides the specific msg send status (@ref MCTP_SEND_STATUS).
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_INVALID_MSG_ID (@ref MCTP_STATUS)
 */
typedef MCTP_STATUS (*FPTR_MCTP_APP_MSG_SEND_COMPLETION_FUNC)(MCTP_APP_MSG_ID MctpAppMsgId, MCTP_SEND_STATUS MctpAppMsgSendStatus);

/**
 * @brief     Function pointer of type FPTR_MCTP_APP_DEBUG_FUNC is used by the
 *            MCTP Module to dump all data structures, global
 *            variables etc of the respective MCTP App.
 *
 * @details   MCTP App will register a function pointer of type
 *            MCTP_APP_DEBUG_FUNC with the MCTP module at the
 *            Start Of the Day (SOD) using @ref mctpiAppReg() function.
 *
 * @note      MCTP app shall first dump fault specific debug data
 *            and then dump all data structures, global variables etc.
 *
 * @param[in] FaultId  is the unique identifier (@ref MCTP_FAULT_ID)
 *                     of the fault that triggers the assertion.
 * @param[in] PtrFaultSpecificArg contains a pointer to fault specific data which can be
 *              used to dump fault specific debug data.
 *
 * @note      In special case FaultID upper nibble will be set as 0xF to indicate
 *           applications to use this function for the CLI/Debu Menu interface where FaultSpecificArg
 *           contains CLI/Debug menu opcode
 */
typedef void (*FPTR_MCTP_APP_DEBUG_FUNC) (MCTP_U32 FaultID, void *PtrFaultSpecificArg);


/**
 * @brief   MCTP_APP_INTERFACES structure contains function pointers that are used
 *          by the MCTP module to communicate with MCTP Apps. MCTP App needs to
 *          register the implementation of these function pointers with MCTP module
 *          at Start Of the Day (SOD) using @ref mctpiAppReg() API.
 * @note    This approach helps in keeping the MCTP App interface common
 *          for all MCTP Apps. The structure is designed to keep all
 *          function pointers that is used by MCTP Module to communicate
 *          with MCTP Apps. Additional functions, that needs to be added
 *          in future based on requirement, Should be added in this structure.
 */
typedef struct _MCTP_APP_INTERFACES
{
    /** Function pointer of type FPTR_MCTP_APP_MSG_START_FUNC
     *  is used by the MCTP module to get resources for a new message
     *  to assemble its packets.*/
    FPTR_MCTP_APP_MSG_START_FUNC FPtrMctpAppMsgStartFunc;

    /** Function pointer of type FPTR_MCTP_APP_MSG_RCV_FUNC
     *  is used by the MCTP module to forward a receieved MCTP message
     *  after successfully assembling the entire Mctp message.*/
    FPTR_MCTP_APP_MSG_RCV_FUNC  FPtrMctpAppMsgRcvFunc;

    /** Function pointer of type FPTR_MCTP_APP_MSG_ERROR_FUNC
     *  is used by the MCTP module to inform MCTP App when an error
     *  occurs during message assembly*/
    FPTR_MCTP_APP_MSG_ERROR_FUNC FPtrMctpAppMsgErrorFunc;

    /** Function pointer of type FPTR_MCTP_APP_MSG_SEND_COMPLETION_FUNC
     *  is used by the MCTP module to post the completion status for
     *  a MCTP message sent by an MCTP App.*/
    FPTR_MCTP_APP_MSG_SEND_COMPLETION_FUNC FPtrMctpAppMsgSendCompletionFunc;

    /** Function pointer of type FPTR_MCTP_APP_DEBUG_FUNC
     *  is used by the MCTP module to dumps all data structures, global
     *  variables etc of the respective MCTP App.*/
    FPTR_MCTP_APP_DEBUG_FUNC FPtrMctpAppDbgDumpFunc;
} MCTP_APP_INTERFACES, *PTR_MCTP_APP_INTERFACES;

/**
 * @brief     mctpiPhysTransportMediumIdGet() function is an API for MCTP App
 *            to get the Physical transport related information of a MCTP message.
 *
 * @details   Mctp Ctrl Msg Handler will use this API to retrieve Physical
 *             transport related information of a MCTP message that is forwarded to
 *             the MCTP App.
 *
 * @param[in] PtrMctpMsgSrcInfo points to the source info of the message.
 * @param[out] PtrMctpPhyTransportBindingType is an out parameter and needs to be populated
 *             with the corresponding Transport Binding Type.
 * @param[out] PtrMctpPhysTranportMediumId is an out parameter and needs to be populated
 *             with the physical Transport interface address.
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_PHYS_TRANSPORT_MEDIUM_NOT_SUPPORTED (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpiPhysTransportMediumIdGet(PTR_MCTP_MSG_SRC_INFO PtrMctpMsgSrcInfo,
                                  MCTP_PHYS_TRANSPORT_BINDING_TYPE *PtrMctpPhyTransportBindingType, PMCTP_U16 PtrMctpPhysTranportMediumId);


/**
  * @brief     mctpiAppMsgSend() function is an API for MCTP App
  *            to send a message over MCTP.
  *
  * @details   Mctp app module will use this function to send a Mctp message over
  *            Mctp.
  *
  * @note      This is an asynchronous interface and Mctp App shall not assume that
  *            the packet is sent until Mctp Module calls
  *            @ref MCTP_APP_INTERFACES.FPtrMctpAppMsgSendCompletionFunc with send status
  *            MCTP_APP_MSG_SEND_STATUS_OK (@ref MCTP_SEND_STATUS). Mctp Module
  *            shall not call @ref MCTP_APP_INTERFACES.FPtrMctpAppMsgSendCompletionFunc
  *            inline to the function call.
  *
  * @param[in] MctpMsgType (@ref MCTP_MSG_TYPE) identifies the MCTP App
  *            that is sending the Mctp message.
  * @param[in] MctpAppMsgId is the identifier of the message context for MCTP App. Mctp Module
  *            shall use the same MctpAppMsgId while posting the completion status using
  *            @ref MCTP_APP_INTERFACES.FPtrMctpAppMsgSendCompletionFunc.
  * @param[in] PtrMctpAppMsg points to a MCTP App message. The message should consist
  *            of one byte message type, MCTP App header and Mctp App message payload.
  *            MCTP module will prepare the appropriate MCTP header before sending the
  *            message out.
  * @param[in] MctpAppMsgSize is size in Bytes of the MCTP message pointed by
  *            PtrMctpAppMsg.
  * @param[in] PtrMctpAppMsgDestInfo provides information (@ref MCTP_MSG_DEST_INFO) such as
  *            Mctp addr details of destination endpoint, MctpMsgtag and TO bit etc.
  * @param[in] ImmediateSend tells if the packet needs to be sent immediately on the
  *            physical medium inline to the function call.
  *
  * @note      Since mctpiAppMsgSend is an asynchronous interface, Mctp Module may choose
  *            to defer sending the packet or may not send it inline to the function call.
  *            Sender Module can use ImmediateSend to instruct the MCTP Module to send the
  *            packet on the physical medium inline to the function call. If ImmediateSend
  *            is set to 1 and Mctp Module can not send the packet immediately as it is
  *            busy sending another packet, then Mctp Module needs to return
  *            MCTP_STATUS_BUSY ((@ref MCTP_STATUS)). It is recommended that sender module
  *            shall set ImmediateSend to 1 only for time-critical packets. For example,
  *            sender module shall set ImmediateSend to 1 for all responses of Mctp
  *            control messages. However, it shall not set ImmediateSend set to 1 for
  *            messages of types PLDM, BRCM VDM etc.
  * @todo      Make a sendflag of bits and use 1 bit for ImmediateSend.

 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_ERROR (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_INVALID_PARAM (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_BUSY (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_APP_NOT_REGISTERED (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_RESOURCE_NOT_AVAILABLE (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_MSG_DEST_INFO_INAVLID (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpiAppMsgSend(MCTP_MSG_TYPE MctpMsgType, MCTP_APP_MSG_ID MctpAppMsgId, PTR_MCTP_APP_MSG PtrMctpAppMsg,
                           MCTP_U32 MctpAppMsgSize, PTR_MCTP_MSG_DEST_INFO PtrMctpAppMsgDestInfo, MCTP_BOOL8 ImmediateSend);

/**
  * @brief     mctpiAppMsgAbort() function is an API for MCTP App
  *            to abort a message that is being currently assembled.
  * @note      The API shall not be used to abort a message that is sent using
  *            @ref mctpiAppMsgSend()
  * @param[in] MctpMsgType (@ref MCTP_MSG_TYPE) identifies the MCTP App
  *            that is aborting the Mctp message.
  * @param[in] MctpAppMsgId is the identifier of the message that is being assembled
  *            and need to be aborted.
  * @retval    MCTP_STATUS_OK (@ref MCTP_STATUS)
  * @retval    MCTP_STATUS_INVALID_MSG_ID (@ref MCTP_STATUS)
  */
MCTP_STATUS mctpiAppMsgAbort(MCTP_MSG_TYPE MctpMsgType, MCTP_APP_MSG_ID MctpAppMsgId);

/**
 * @brief      MctpiAppReg() is an API for the MCTP Apps
 *             to register itself with MCTP Module.
 *
 * @details    MCTP Apps will register itself with MCTP module
 *             at the start of the day (at SOD) using this function. MCTP
 *             App should be in operational state before it makes a
 *             call to mctpiAppReg().
 *
 * @param[in]  MctpMsgType (@ref MCTP_MSG_TYPE) identifies the MCTP App
 *             that is registering itself with MCTP Module.
 * @param[in]  PtrMctpAppInterface is pointer to PTR_MCTP_APP_INTERFACES
 *             structure that contains all function pointers that
 *             MCTP module will use to communicate with MCTP Apps.
 * @param[in]  PtrMctpAppData Points to Mctp application specific data
 *             (@ref MCTP_APP_DATA)that is required during MCTP discovery.
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_INVALID_MSG_TYPE (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_APP_ALREADY_REGISTERED (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_RESOURCE_NOT_AVAILABLE (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpiAppReg(MCTP_MSG_TYPE MctpMsgType, PTR_MCTP_APP_INTERFACES PtrMctpAppInterface, PTR_MCTP_APP_DATA PtrMctpAppData);

/**
 * @brief      mctpiMctpMsgTagAlloc() function is used to allocate a
 *             MCTP message tag.
 *
 * @details    MCTP App module will use this function to allocate a MCTP message tag.
 * @param[out] PtrMctpMsgTag is the pointer of the allocated MCTP Message tag. PtrMctpMsgTag
 *             will point to a valid unused message tag if and only if the return status of the
 *             function is MCTP_STATUS_OK.
 * @param[in]  PtrMctpMsgDestInfo is pointing to the endpoint deatils of the destination.
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_MSG_TAG_NOT_AVAILABLE (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_MSG_DEST_INFO_INAVLID (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpiMctpMsgTagAlloc(PMCTP_U8 PtrMctpMsgTag, PTR_MCTP_MSG_DEST_INFO PtrMctpMsgDestInfo);

/**
 * @brief      mctpiMctpMsgTagFree() function is used to free an
 *             allocated MCTP message tag.
 *
 * @details    MCTP App module will use this function to release a MCTP message tag.
 * @param[in]  MctpMsgTag is MCTP Message tag that is being freed.
 * @param[in]  PtrMctpMsgDestInfo is pointing to the endpoint deatils of the destination.
 *
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_MSG_TAG_NOT_IN_USE (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_MSG_DEST_INFO_INAVLID (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpiMctpMsgTagFree(MCTP_U8 MctpMsgTag, PTR_MCTP_MSG_DEST_INFO PtrMctpMsgDestInfo);

/**
 * @brief     mctpiMctpMsgTypeListGet() function is used to get the list of MCTP
 *            Message types that are registered with MCTP Module.
 * @param[out] PtrMctpMsgTypeList needs to be filled in with registered MCTP Message types.
 *
 * @retval MCTP_STATUS_OK (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpiMctpMsgTypeListGet(PTR_MCTP_MSGTYPE_LIST PtrMctpMsgTypeList);

/**
 * @brief     mctpiEidTransportMediumMapUpdate() function is used by any MCTP APP to update Eid to
 *            Transport Medium mapping.
 * @details   MCTP APP must use this function to update Eid to Transport Medium mapping.in case
 *            it wants to send a message to a MCTP terminus that is unknown to MCTP Module. One of the
 *            use case is Discovery notify Message sent by MCTP Ctrl Messsage handler
 * @param[in] MctpNetworkId is the identifier of the MCTP Network.
 * @param[in] EidTransportMediumMap contains mapping information that needs to be updated.
 * @param[in] Eid is the MCTP Endpoint identifier.
 *
 * @retval    MCTP_STATUS_OK (@ref MCTP_STATUS)
 */

MCTP_STATUS mctpiEidTransportMediumMapUpdate(MCTP_NETWORK_ID                 MctpNetworkId,
                                        EID_TRANSPORT_MEDIUM_MAP EidTransportMediumMap,  MCTP_U8 Eid);

/**
 * @brief     mctpiInternalEidForPhysicalAddressingGet() function is to get the
 *            internal Eid for physical addressing based on the binding type
 *            which will be used to index into the tansport medium table
 *
 * @param[in] MctpBindingType is the identifier of physical transport medium.
 * @retval    MCTP_U8 internal eid to index into transport medium table
 */
MCTP_U8  mctpiInternalEidForPhysicalAddressingGet(MCTP_PHYS_TRANSPORT_BINDING_TYPE MctpBindingType);

/**
 * @brief      mctpiAppDataGet() is an API for the MCTP control Message Handler
 *             module to retrieve essential data of MCTP Applications.
 * @details    MCTP control Message Handler needs to provide some essential
 *             data (like supported version etc) of other MCTP Applications
 *             to BMC during MCTP discovery phase. MCTP Applications
 *             submit these data to MCTP module at the time of MCTP Application
 *             registration. MCTP Control Message Handler will retrieve same
 *             data using this API.
 *
 * @param[in]  MctpMsgType (@ref MCTP_MSG_TYPE) identifies the MCTP application
 *             whose essential data needs to be returned.
 * @param[out] PtrMctpAppData is a pointer to @ref MCTP_APP_DATA structure that
 *             contains all essential data of MCTP Application that implements
 *             MCTP message type MctpMsgType. This is valid only for MCTP_STATUS_OK.
 * @retval     MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval     MCTP_STATUS_INVALID_MSG_TYPE (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpiAppDataGet(MCTP_MSG_TYPE MctpMsgType, PTR_MCTP_APP_DATA *PtrMctpAppData);

/**
 * @brief      mctpiNumMctpAppsGet() is an API to get number of supported MCTP apps.
 *
 * @retval     Number of supported MCTP Apps
 */
MCTP_U8 mctpiNumMctpAppsGet(void);

/**
 * @brief       mctpiMaxSupMtuSizeGet() function is used to get the maximum supported MTU size in bytes
 *              for a specific MCTP Physical transport medium.
 *
 * @note        Currently this API routine is only supported for I3C binding.
 *
 * @param[in]   MctpPhyTransportBindingType is the Physical transport Medium type.
 * @param[in]   IsTxDirection - Flag to denote transmit/receive direction
 * @param[out]  PtrMaxMtuSize - Pointer to maximum transmision unit size for the physical transport binding.
 *
 * @retval      MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval      MCTP_STATUS_INVALID_PARAM (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpiMaxSupMtuSizeGet(MCTP_PHYS_TRANSPORT_BINDING_TYPE MctpPhyTransportBindingType, MCTP_BOOL8 IsTxDirection, PMCTP_U16 PtrMaxMtuSize);

#pragma pack()

/** @} mctpAppApi*/

#endif //_MCTP_APP_API_H
