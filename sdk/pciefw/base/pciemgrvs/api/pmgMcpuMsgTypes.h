/***************************************************************************
 *                                                                         *
 *  (c) 2019-2024 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  pmgMcpuMsgTypes.h
 *          Title:  MCPU Messageing Structures and Defines
 *     Programmer:  Pavan Uppu
 *  Creation Date:  January 17, 2019
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  ---------------------------------------------------------
 *  07/24/24  KD   DCSG01760408: Add message source address type field to
 *                               PMG_MCPU_MSG_PCKT_LIST_NODE.
 *  07/16/24  SR   DCSG01753836: Add message packet length field to
 *                               PMG_MCPU_MSG_PCKT_LIST_NODE.
 *  05/13/24  SS   DCSG01705416: Add smapi module creation related changes
 *  03/20/24  KS   DCSG01585484: Update PMG_MCPU_MSG_EVENT_NOTIF_MAX_PAYLOAD_DW
 *  01/17/24  MG   DCSG01640717: Added event type enum for EventTypes 
 *                               and max payload size for event messages
 *  03/01/23  GS   DCSG01436330: Add new enum member for mapping traces of error messages
 *  01/23/23  ASV  DCSG01385634: Infrastructure for SMAPI unified message
                   headers and payload.
 *  06/10/22  SR   DCSG01209522: Define SM API request and response structures.
 *  02/08/22  SYI  DCSG01136312: CSET DCSG00834909: Add enum for Fabric physical
 *                               register read and write
 *  09/02/21  SYI  DCSG01030874: Add FABRIC_API_SPEC_TWC_ACCESS message
 *  08/06/21  SYI  DCSG01012195: Add FABRIC_API_SYNC_READY message
 *  06/28/19  PU   PEXSW-1325: Add Reserved field to align structure to DWORD
 *  06/28/19  PU   PEXSW-1324: Add new status and change status type.
 *  05/24/19  PU   PEXSW-1203: Add doxygen module description.
 *  01/07/19  PU   PEXSW-713: Moved MCPU Structures and Definitions from
 *                 pmgTypes.h
 *
 *
 * Description
 * ------------
 *  This file is the Structures and Definitions used for MCPU Messaging
 *
 *-----------------------------------------------------------------------------
 */

#if !defined PMG_MCPU_MSG_TYPES_H
#define PMG_MCPU_MSG_TYPES_H

/** @addtogroup pmgMcpuMsg MCPU Messaging data types and definitions
 *
 *  Provides MCPU Messaging Data structures and definitions.
 *
 *  @{ */


/*
 * Include files
 */
#include "basetype.h"

/*****************************************/
/* MCPU Messaging Structures and Defines */
/*****************************************/

/** Maximum size in dwords of an MCPU message packet (hardware dictated) */
#define PMG_MCPU_MSG_MAX_PACKET_DW              (16)

/** Number of times to retry if the MCPU message hardware indicates FIFO full
 *  before giving up on sending an MCPU message packet.  The time between
 *  each retry will be 100 microseconds.
 **/
#define PMG_MCPU_MSG_NUM_RETRIES_SEND_PACKET    (4)

/** The version of the message packet format */
#define PMG_MCPU_MSG_HEADER_VERSION             (1)

/** Variable size array */
#define VAR_SIZE_ARRAY                          (1)

/** Defined MCPU message types (categories) for MCPU messages */
typedef enum _PMG_MCPU_MSG_TYPE
{
    PMG_MCPU_MSG_TYPE_API          = 0,  /**< MCPU messaging specific API command set */
    PMG_MCPU_MSG_TYPE_FABRIC_API   = 1,  /**< MCPU messaging specific to Fabric (link change, etc) */
} PMG_MCPU_MSG_TYPE;

/** Defined MCPU message API command status codes */
typedef enum _PMG_MCPU_MSG_API_CMD_STATUS
{
    PMG_MCPU_MSG_API_CMD_STATUS_SUCCESS       = 0,  /**< Command completed successfully */
    PMG_MCPU_MSG_API_CMD_STATUS_NOT_SUPP      = 1,  /**< Command not supported */
    PMG_MCPU_MSG_API_CMD_STATUS_NO_RESOURCES  = 2,  /**< No resources to complete command */
    PMG_MCPU_MSG_API_CMD_STATUS_INVALID_REQ   = 3,  /**< The command request was invalid */
    PMG_MCPU_MSG_API_CMD_STATUS_OP_FAILED     = 4   /**< Internal Operation Failed */
} PMG_MCPU_MSG_API_CMD_STATUS;

/** MCPU message type 'API' command request header */
typedef struct _PMG_MCPU_MSG_API_CMD_REQ_HDR
{
    U32 MsgLen;  /**< The length of the message in dwords */
} PMG_MCPU_MSG_API_CMD_REQ_HDR, *PTR_PMG_MCPU_MSG_API_CMD_REQ_HDR;

/** MCPU message type 'API' command request */
typedef struct _PMG_MCPU_MSG_API_CMD_REQ
{
    PMG_MCPU_MSG_API_CMD_REQ_HDR CmdHdr;
    U32 Payload[VAR_SIZE_ARRAY];
} PMG_MCPU_MSG_API_CMD_REQ, *PTR_PMG_MCPU_MSG_API_CMD_REQ;

/** MCPU message type 'API' command response header */
typedef struct _PMG_MCPU_MSG_API_CMD_RSP_HDR
{
    U32 MsgLen;                            /**< The length of the message in dwords */
    U16 Status;                            /**< The status of the response in PMG_MCPU_MSG_API_CMD_STATUS */
    U16 Reserved;                          /**< Reserved Field to make structure DWORD aligned */
} PMG_MCPU_MSG_API_CMD_RSP_HDR, *PTR_PMG_MCPU_MSG_API_CMD_RSP_HDR;

/** MCPU message type 'API' command response */
typedef struct _PMG_MCPU_MSG_API_CMD_RSP
{
    PMG_MCPU_MSG_API_CMD_RSP_HDR CmdHdr;
    U32 Payload[VAR_SIZE_ARRAY];
} PMG_MCPU_MSG_API_CMD_RSP, *PTR_PMG_MCPU_MSG_API_CMD_RSP;

/** The address type of an MCPU message.  Used for the AddrType
 *  field of an MCPU Message Address Descriptor.
 **/
typedef enum _PMG_MCPU_MSG_ADDRESS_TYPE
{
    PMG_MCPU_MSG_ADDRESS_TYPE_PCIE = 0,    /**< Address type is PCIe. ID is PCIe bus number */
    PMG_MCPU_MSG_ADDRESS_TYPE_NT   = 1,    /**< Address type is synthetic NT (host). ID is NT number */
    PMG_MCPU_MSG_ADDRESS_TYPE_MCTP = 2     /**< Address type is MCTP. ID is MCTP EID */
} PMG_MCPU_MSG_ADDRESS_TYPE;

/** MCPU Message Address Descriptor */
typedef struct _PMG_MCPU_MSG_ADDR_DESC
{
    U32 Reserved      :8;    /**< Reserved field.  Should be set to 0 */
    U32 Domain        :8;    /**< Domain ID */
    U32 Id            :8;    /**< Id which is determined by AddrType */
    U32 AddrType      :3;    /**< Address type (PCIe, NT, MCTP, etc) */
    U32 TypeSpecific  :5;    /**< Address type specific information */
} PMG_MCPU_MSG_ADDR_DESC, *PTR_PMG_MCPU_MSG_ADDR_DESC;

/** Definition of MsgTypeSpecific field for API type messages (PMG_MCPU_MSG_TYPE_API)   */
typedef struct _PMG_MCPU_MSG_TYPE_API_SPEC
{
    U16 MsgCmd;   /**< The message command code for this API message */
} PMG_MCPU_MSG_TYPE_API_SPEC, *PTR_PMG_MCPU_MSG_TYPE_API_SPEC;

/** Definition of MsgTypeSpecific field for Fabric Api type messages (PMG_MCPU_MSG_TYPE_FABRIC_API)
 *  Ref: AtlasFabricModeFirmwareDesignDocument section 11.3.5.2
 **/
typedef enum _PMG_MCPU_MSG_TYPE_FABRIC_API_SPEC
{
    PMG_MCPU_MSG_TYPE_FABRIC_API_SPEC_SYNC_READY,       /**< To send Syncronization message to remote switch */
    PMG_MCPU_MSG_TYPE_FABRIC_API_SPEC_LINK_STATE_CHANGE,/**< To send DS Link status to remote Domain */
    PMG_MCPU_MSG_TYPE_FABRIC_API_SPEC_HOST_PORT_INFO,   /**< To send HostInfo to remote Domain */
    PMG_MCPU_MSG_TYPE_FABRIC_API_SPEC_ID_TRAP_DONE,     /**< To inform ID trap programming done for a DS port to remote host */
    PMG_MCPU_MSG_TYPE_FABRIC_API_SPEC_DLUT_UPDATE,      /**< Used when a DLUT update needs to be sent across Fabric */
    PMG_MCPU_MSG_TYPE_FABRIC_API_SPEC_CS_REQUEST,       /**< To send proxying CSREQ TLPs through fabric */
    PMG_MCPU_MSG_TYPE_FABRIC_API_SPEC_CS_RESPONSE,      /**< To send proxying CSRESP TLPs through fabric */
    PMG_MCPU_MSG_TYPE_FABRIC_API_SPEC_PCI_READ,         /**< To send physical register read from host domain */
    PMG_MCPU_MSG_TYPE_FABRIC_API_SPEC_PCI_WRITE,        /**< To send physical register write from host domain */
    PMG_MCPU_MSG_TYPE_FABRIC_API_SPEC_TWC_ACCESS        /**< To send NT register related request and response */
} PMG_MCPU_MSG_TYPE_FABRIC_API_SPEC;

/** Union of message type specific definitions */
typedef union _PMG_MCPU_MSG_TYPE_SPEC_UNION
{
    U16                        Word;   /**< Raw Word access */
    PMG_MCPU_MSG_TYPE_API_SPEC Api;    /**< 'API' message type specific info */
    PMG_MCPU_MSG_TYPE_FABRIC_API_SPEC FabricApi;        /**< Fabric API Type specific messages */
} PMG_MCPU_MSG_TYPE_SPEC_UNION, *PTR_PMG_MCPU_MSG_TYPE_SPEC_UNION;

/** MCPU Messaging registration handle */
typedef void * PMG_MCPU_MSG_HANDLE;

/** MCPU Message flags structure */
typedef struct _PMG_MCPU_MSG_FLAGS
{
    U8  ResponseExpected  :1;   /**< Indicates whether a response message is expected or not (affects API blocking). */
    U8  Reserved          :7;   /**< Reserved field should be set to 0 */
} PMG_MCPU_MSG_FLAGS, *PTR_PMG_MCPU_MSG_FLAGS;

/** MCPU MSG custom context */
typedef struct _PMG_MCPU_MSG_CUSTOM_CTX
{
    void   *PtrPmgProp;
    void   *PtrMsgCntxt;
}PMG_MCPU_MSG_CUSTOM_CTX, *PTR_PMG_MCPU_MSG_CUSTOM_CTX;

/** MCPU Message structure */
typedef struct _PMG_MCPU_MSG
{
    PMG_MCPU_MSG_HANDLE            McpuMsgHdl;        /**< A valid handle returned from pmgiMcpuMsgRegister() */
    PMG_MCPU_MSG_TYPE              MsgType;           /**< The message type (category) of the message */
    PMG_MCPU_MSG_ADDR_DESC         SrcAddr;           /**< The descriptor containing source address information */
    PMG_MCPU_MSG_ADDR_DESC         DestAddr;          /**< The descriptor containing destination address information */
    U32                            MsgPayloadLenDw;   /**< The length of the message payload in dwords */
    PMG_MCPU_MSG_TYPE_SPEC_UNION   MsgTypeSpec;       /**< Message type specific information */
    PMG_MCPU_MSG_FLAGS             Flags;             /**< Flags related to the message */
    U8                             Reserved;          /**< Reserved field should be set to 0 */
    struct _PMG_MCPU_MSG          *PtrRspMsg;         /**< A pointer to a response message.  Memory is allocated when response arrives */
    void                          *PtrTransHdl;       /**< Opaque Transport Layer Handle - Optional */
    U32                            TimeoutMs;         /**< The amount of time in milliseconds to wait for a response message */
    U32                            MsgPayload[VAR_SIZE_ARRAY];      /**< Message payload.  Must be last in struct for variable size array */
} PMG_MCPU_MSG, *PTR_PMG_MCPU_MSG;

/** MCPU message packet MsgFlags values */

/** MsgFlag value indicating last packet for a message */
#define PMG_MCPU_MSG_PCKT_MSGFLAGS_LASTPCKT (0x01)

/** MsgFlag value indicating whether the message is a request or response */
#define PMG_MCPU_MSG_PCKT_MSGFLAGS_REPLY    (0x02)

/** MCPU Message Packet Header */
typedef struct _PMG_MCPU_MSG_PCKT_HDR
{
    U32 MsgLen              :5;   /**< Length of the message packet in dwords */
    U32 HeaderVersion       :3;   /**< Version of the packet header format */
    U32 SrcDomain           :8;   /**< Source PCIe domain of the packet */
    U32 SrcId               :8;   /**< Source ID of the packet.  Value defined by SrcAddrType */
    U32 SrcAddrType         :3;   /**< Source address type of the packet */
    U32 SrcTypeSpecific     :5;   /**< Source address type specific information */

    U32 MsgType             :4;   /**< Message type (category) of the message packet */
    U32 MsgFlags            :4;   /**< Message packet related flags */
    U32 DestDomain          :8;   /**< Destination PCIe domain of the packet */
    U32 DestId              :8;   /**< Destination ID of the packet.  Value defined by DestAddrType */
    U32 DestAddrType        :3;   /**< Destination address type of the packet */
    U32 DestTypeSpecific    :5;   /**< Destination address type specific information */

    U32 PacketNum           :8;   /**< Packet number for differentiating packets comprising an MCPU message */
    U32 RequestTag          :8;   /**< Request tag for all packets comprising an MCPU message */
    U32 MsgTypeSpecific     :16;  /**< Message type specific information.  Value defined by MsgType. */
} PMG_MCPU_MSG_PCKT_HDR, *PTR_PMG_MCPU_MSG_PCKT_HDR;

/** Maximum size in dwords of an MCPU message payload (based on max packet size) */
#define PMG_MCPU_MSG_PCKT_MAX_PAYLOAD_DW  ( PMG_MCPU_MSG_MAX_PACKET_DW - \
                                            (BYTES_TO_DWORDS(sizeof(PMG_MCPU_MSG_PCKT_HDR))))


/** Maximum size in dwords of an event notification payload */
#define PMG_MCPU_MSG_EVENT_NOTIF_MAX_PAYLOAD_DW (PMG_MCPU_MSG_PCKT_MAX_PAYLOAD_DW -  \
                                                (BYTES_TO_DWORDS(sizeof(SMAPI_REQ_HDR)) -  \
                                                (BYTES_TO_DWORDS(sizeof(SMAPI_EVENT_NOTIFICATION_RSP_HDR)))))

/** Event type enum for defining new types of events. 
 * This value is located in SMAPI_EVENT_NOTIFICATION_RSP_HDR EventType field */
/* since we want to define at least 64 possible events to be added in the future, the  (1 << event)
creates a limitation for any enum value bigger than 31  */
typedef enum _PMG_MCPU_EVENT_TYPE
{
    PMG_MCPU_EVENT_TYPE_TRAP_TABLE_CHANGE   =   0,  /**< Changes to Address and/or ID trap table */

    PMG_MCPU_EVENT_TYPE_MAX                 = 255   /**< Max value for the event type */
} PMG_MCPU_EVENT_TYPE;


/** MCPU Message Packet structure */
typedef struct _PMG_MCPU_MSG_PCKT
{
    PMG_MCPU_MSG_PCKT_HDR  Header;      /**< MCPU message packet header */
    U32                    Payload[1];  /**< MCPU message packet payload (variable length array) */
} PMG_MCPU_MSG_PCKT, *PTR_PMG_MCPU_MSG_PCKT;

/** MCPU Message Packet List structure */
typedef struct _PMG_MCPU_MSG_PCKT_LIST_NODE
{
    GEN_LIST_NODE     RxtListNode;       /**< Node in list of received messages */
    void             *PtrTransHdl;       /**< Opaque Transport Layer Handle - Optional */
    void             *MsgPacket;         /**< M2M packet buffer */
    U32               MsgPktLen;         /**< Packet length in bytes */
    U8                MsgPktSrc;         /**< Packet message source address type (PMG_MCPU_MSG_ADDRESS_TYPE) */
    U8                Reserved[3];       /**< Reserved bytes */
} PMG_MCPU_MSG_PCKT_LIST_NODE, *PTR_PMG_MCPU_MSG_PCKT_LIST_NODE;

/** Index used for mapping traces of error messages in pmgMcpuMsgInit */
enum _PMG_MCPU_MSG_DBG_ERR_TRACES
{
    PMG_MCPU_MSG_DBG_MCPUMSGMUTEX_CREAT             = 1,
    PMG_MCPU_MSG_DBG_MCPUMSGRECVDMUTEX_CREAT        = 2,
    PMG_MCPU_MSG_DBG_LISTSMAPIPCKTMUTEX_CREAT       = 3,
    PMG_MCPU_MSG_DBG_MCPUMSGMUTEX_ALLOC             = 4,
    PMG_MCPU_MSG_DBG_MCPUMSGRECVDMUTEX_ALLOC        = 5,
    PMG_MCPU_MSG_DBG_LISTSMAPIPCKTMUTEX_ALLOC       = 6,
    PMG_MCPU_MSG_DBG_SMAPIRECVDEVENT_ALLOC          = 7,
    PMG_MCPU_MSG_DBG_HDLMCPUMSGEVENT_ALLOC          = 8,
    PMG_MCPU_MSG_DBG_SMAPIRECVDEVENT_CREAT          = 9,
    PMG_MCPU_MSG_DBG_HDLMCPUMSGEVENT_CREAT          = 10
};

/** @} */

#endif /* !defined PMG_MCPU_MSG_TYPES_H */

