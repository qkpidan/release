/**
 * @file pldmiAppApi.h
 *
 * @brief   Interfaces Between PLDM Base and PLDM Applications
 *
 * @details This file defines the API and data structures between PLDM base
 *          module and PLDM Application module (like PLDM Firmware Update, PLDM
 *          Monitor and Control, RDE etc.).
 *
 * @copyright Copyright 2019-2024 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _PLDM_APP_API_H
#define _PLDM_APP_API_H

/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */

/**
 * @defgroup pldmAppApi Interfaces Between PLDM Base Module and PLDM Applications
 * @brief Definitions for API and Data Structures between PLDM base
 *        module and PLDM Applications (like PLDM Firmware Update, PLDM
 *        Monitor & Control, RDE etc.).
 * @{
 **/

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

/** Invalid PLDM message identifier. */
#define PLDM_MSGID_INVALID  (0xFF)

/*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */
#pragma pack(1)

/**
 * @brief The PLDMAPP_RESP_MSG_STATUS enumeration creates a definition
 *        for all possible return status for a request message that
 *        any PLDM applications has sent successfully.
 */
typedef enum _PLDMAPP_RESP_MSG_STATUS
{
    PLDMAPP_RMS_RCVD_RESP                = 0,  /**< Response of the respective PLDM request message is received. */
    PLDMAPP_RMS_RCVD_CORRUPTED_RESP      = 1,  /**< Response of the respective PLDM request message is received but the message is corrupted.*/
    PLDMAPP_RMS_STATUS_TIME_OUT          = 2,  /**< Did not receive response after all retries. */
    PLDMAPP_RMS_COUNT,
} PLDMAPP_RESP_MSG_STATUS;

/**
 * @brief PLDM_MSG_FLAGS union defines different flags for a PLDM message.
 */
typedef union _PLDMAPP_MSG_FLAGS
{
    struct
    {
        PLDM_U8 DatagramBit        :1; /**< This bit is used to indicate whether the Instance ID field is being
                                        **<  used for tracking and matching requests and responses, or just
                                        **<  being used for asynchronous notifications. */
        PLDM_U8 MultipartResp      :1; /**< If the response message is belong to a Multipart response.*/
        PLDM_U8 MultipartRespEnd   :1; /**< If the response message is the last message of a Multipart response.*/
        PLDM_U8 ImmediateSend      :1; /**< If the packet needs to be send immediately inline */
        PLDM_U8 Reserved           :4; /**< Reserved for future use.*/
    } Flags;                           /**< Defines different flags for a PLDM message.*/
    PLDM_U8 PldmMsgFlags;              /**< Access to the flags bytes.*/
} PLDMAPP_MSG_FLAGS;

/**
 * @brief The structure PLDMAPP_MSG defines generic PLDM message
 */
typedef struct PLDMAPP_MSG
{
    PLDM_U8                      PldmMctpMsgHdr;     /**< 1 byte message type. */
    PLDM_U16                     PldmHdr;            /**< PLDM common header of 2 bytes.*/
    PLDM_U8                      PldmAppData[1];     /**< PLDM application data defined as @ref PLDMAPP_COMMON_MSG - variable length */
} PLDMAPP_MSG, * PTR_PLDMAPP_MSG;

/**
 * @brief The structure defines generic PLDM APP Version Data information
 */
typedef struct _PLDM_APP_VERSION_DATA
{
    /** Supported version count*/
    PLDM_U32    PldmAppVersionCount;
    /** Supported versions by each specific PLDM application */
    PLDM_VER32  PldmAppVersion[PLDM_MAX_APP_VERSIONS];
} PLDM_APP_VERSION_DATA, *PTR_PLDM_APP_VERSION_DATA;

/**
 * @brief PLDM_APP_DATA structure contains all essential data that PLDM base
 *        module needs from each PLDM Application. PLDM Application should
 *        provide these information at start of the day (SOD) using
 *        pldmiAppReg() function.
 */
typedef struct _PLDM_APP_DATA
{
    /** PLDM Version Data information */
    PLDM_APP_VERSION_DATA PldmVersionData;
    /** Supported commands list of any specific PLDM application.*/
    PLDM_U8     PldmAppSupportedCommands[PLDM_MAX_APP_VERSIONS][PLDM_SUPPORTED_COMMANDS_BITFIELD_SIZE];
} PLDM_APP_DATA, *PTR_PLDM_APP_DATA;

/**
 * @brief      Function pointer of type FPTR_PLDMAPP_REQMSG_PROCESS_FUNC is used by
 *             the PLDM base module to forward the received PLDM Application
 *             request messages to the PLDM Application module.
 *
 * @details    PLDM Application module will register a function pointer of type
 *             PLDMAPP_REQMSG_PROCESS_FUNC with the PLDM module at the Start Of
 *             the Day (SOD) using pldmiAppReg() function.
 *
 * @note       This API is asynchronous in nature and assembly buffer that is used for the
 *             msg should be  available as soon as the API is returned. Respective PLDM application
 *             needs to copy the msg before it return the function call.
 *
 * @param[in]  PldmMsgId is the message identifier used by the PLDM base module.
 *             PLDM Application needs to send the same message identifier while
 *             sending response message.
 * @param[in]  PtrPldmAppReqMsg is the pointer to the PLDM application request
 *             message. It should have entire PLDM message as defined
 *             by @ref PLDMAPP_MSG. PLDM application should not interpret @ref
 *             PLDMAPP_MSG.PldmHdr and should be able to process the message without
 *             knowing the content of @ref PLDMAPP_MSG.PldmHdr.
 * @param[in]  PldmAppRegMsgSize is size in Bytes of the PLDM application message
 *             pointed by PtrPldmAppReqMsg.
 * @param[in]  PtrPldmTransportInfo points to the Transport Information from where the message
 *             has come.
 * @param[in]  PldmMsgFlags contains various relevant PLDM flags (@ref PLDMAPP_MSG_FLAGS).
 * @param[out] PtrPldmAppMsgId is the message identifier used by the PLDM application.
 *             PLDM base module needs to send the same message identifier while sending
 *             response completion message to PLDM Application.
 *
 * @retval     PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval     PLDM_STATUS_ERROR (@ref PLDM_STATUS)
 *
 */
typedef PLDM_STATUS (* FPTR_PLDMAPP_REQMSG_PROCESS_FUNC) (PLDM_MSGID PldmMsgId,
                      PTR_PLDMAPP_MSG PtrPldmAppReqMsg, PLDM_U32 PldmAppRegMsgSize, PLDM_TRANSPORT_INFO PldmTransportInfo,
                      PLDMAPP_MSG_FLAGS PldmMsgFlags, PTR_PLDMAPP_MSGID PtrPldmAppMsgId);

/**
 * @brief     Function pointer of type FPTR_PLDMAPP_RESPMSG_PROCESS_FUNC is used by the
 *            PLDM base module to forward the response messages to the PLDM
 *            Application module.
 *
 * @details   PLDM Application module will register a function pointer of type
 *            FPTR_PLDMAPP_RESPMSG_PROCESS_FUNC with the PLDM base module at the
 *            Start Of the Day (SOD) using pldmiAppReg() function.
 *
 * @note      The API is asynchronous in nature and respective PLDM Application should not
 *            process the response message inline to the function call. In case PLDM application
 *            wants to initiate a new PLDM request after processing the response message
 *            of a previous PLDM request, it has to first release the PLDM
 *            response processing thread and then start a new thread to send
 *            out new PLDM request. PtrPldmAppRespMsg won't be valid once the call returns.
 *
 * @param[in] PldmAppMsgId is the message identifier used by the PLDM application.
 *            PLDM application sent the message identifier when it initiated the
 *            PLDM request message. PLDM base module needs to send the same
 *            message identifier while sending response message to PLDM Application.
 * @param[in] PtrPldmAppRespMsg is the pointer to the PLDM response message.
 *            It should have entire PLDM message as defined
 *            by @ref PLDMAPP_MSG. PLDM application should not interpret @ref
 *            PLDMAPP_MSG.PldmHdr and should be able to process the message without
 *            knowing the content of @ref PLDMAPP_MSG.PldmHdr.
 * @param[in] PldmAppRespMsgSize is size in Bytes of the PLDM response message
 *            pointed by PtrPldmAppRespMsg.
 * @param[in] PldmAppRespStatus is type @ref PLDMAPP_RESP_MSG_STATUS enumeration.
 *
 * @retval    PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval    PLDM_STATUS_INVALD_MSGID (@ref PLDM_STATUS)
 * @retval    PLDM_STATUS_ERROR (@ref PLDM_STATUS)
 * @retval    PLDM_STATUS_INVALID_PARAMETER (@ref PLDM_STATUS)
 * @retval    PLDM_STATUS_MULTI_PART_RESP_RECEIVED (@ref PLDM_STATUS)
 * @retval    PLDM_STATUS_MULTI_PART_LAST_RESP_RECEIVED (@ref PLDM_STATUS)
 *
 */
typedef PLDM_STATUS (* FPTR_PLDMAPP_RESPMSG_PROCESS_FUNC) (PLDMAPP_MSGID PldmAppMsgId,
                     PTR_PLDMAPP_MSG PtrPldmAppRespMsg, PLDM_U32 PldmAppRespMsgSize,
                     PLDMAPP_RESP_MSG_STATUS PldmAppRespStatus);

/**
 * @brief      Function pointer of type FPTR_PLDMAPP_MSG_SEND_COMPLETION_FUNC is used by the PLDM
 *             module to post the completion status for a PLDM message sent by an PLDM App.
 *
 * @details    PLDM App will register a function of type FPTR_PLDMAPP_MSG_SEND_COMPLETION_FUNC with PLDM
 *             module at the Start Of the Day (SOD) using pldmiAppReg(). PLDM module shall
 *             call this function to post the completion status for a PLDM message sent by
 *             the PLDM App.
 *
 * @note       PLDM Application shall not send a new message inline to this function. PLDM Application
 *             needs to release the execution of the thread before it can send another message.
 *
 * @param[in]  PLDMAppMsgId is the message identifier that was sent in @ref pldmiAppReqSend()/pldmiAppRespSend
 *             by the PLDM APP.
 * @param[in]  PLDMAppMsgSendStatus provides the specific msg send status (@ref PLDM_SEND_STATUS).
 *
 * @retval     PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval     PLDM_STATUS_INVALID_MSG_ID (@ref PLDM_STATUS)
 */
typedef PLDM_STATUS (*FPTR_PLDMAPP_MSG_SEND_COMPLETION_FUNC)(PLDMAPP_MSGID PldmAppMsgId, PLDM_SEND_STATUS PldmAppMsgSendStatus);

/**
 * @brief     Function pointer of type FPTR_PLDMAPP_REQMSG_ABORT_FUNC is used by the
 *            PLDM base module to abort a outstanding PLDM request with  a PLDM
 *            Application.
 *
 * @details   PLDM Application module will register a function pointer of type
 *            PLDMAPP_REQMSG_ABORT_FUNC with the PLDM base module at the
 *            Start Of the Day (SOD) using pldmiAppReg() function.
 *
 * @param[in] PldmAppMsgId is the message identifier used by the PLDM application.
 *            PLDM base module needs to send back the same message identifier
 *            while sending response message to PLDM Application.
 *
 * @retval    PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval    PLDM_STATUS_INVALD_MSGID (@ref PLDM_STATUS)
 * @retval    PLDM_STATUS_REQ_MSG_ABORT_NOT_POSSIBLE (@ref PLDM_STATUS)
 */
typedef PLDM_STATUS (*FPTR_PLDMAPP_REQMSG_ABORT_FUNC) (PLDMAPP_MSGID PldmAppMsgId);

/**
 * @brief     Function pointer of type FPTR_PLDM_APP_DEBUG_FUNC is used by the
 *            PLDM App to dumps all data structures, global
 *            variables etc of the respective MCTP App.
 *
 * @details   PLDM App will register a function pointer of type
 *            PLDM_APP_DEBUG_FUNC with the MCTP module at the
 *            Start Of the Day (SOD) using pldmiAppReg() function.
 *
 * @note      PLDM app shall first dump fault specific debug data
 *            and then dump all data structures, global variables etc.
 *
 * @param[in] FaultId  is the unique identifier (@ref PLDM_FAULT_ID)
 *                     of the fault that triggers the assertion.
 * @param[in] PtrFaultSpecificArg contains a pointer to fault specific data which can be
 *              used to dump fault specific debug data.
 *
 * @note     In special case FaultID upper nibble will be set as 0xF to indicate
 *           applications to use this function for the CLI/Debu Menu interface where FaultSpecificArg
 *           contains CLI/Debug menu opcode
 */
typedef void (*FPTR_PLDMAPP_DEBUG_FUNC) (PLDM_U32 FaultID, void *PtrFaultSpecificArg);

/**
 * @brief   PLDM_APP_INTERFACES structure contains function pointers that is used
 *          by the PLDM base module to communicate with PLDM Application. PLDM
 *          Application needs to register the implementation of these function
 *          pointers with PLDM base module at Start Of the Day (SOD) using
 *          pldmiAppReg() API.
 *
 * @note    This approach helps in keeping the PLDM Application interface common
 *          for all PLDM Applications. The structure is designed to keep all
 *          function pointers that is used by PLDM base module to communicate
 *          with PLDM Application. Additional functions, that need to be added
 *          in future based on requirement, Should be added in this structure.
 */
typedef struct _PLDM_APP_INTERFACES
{
    /** Function pointer of type FPTR_PLDMAPP_REQMSG_PROCESS_FUNC is used by
     *  the PLDM base module to forward the received PLDM Application
     *  request messages to the PLDM Application module. */
    FPTR_PLDMAPP_REQMSG_PROCESS_FUNC  FPtrPldmAppReqMsgProcessFunc;
    /** Function pointer of type FPTR_PLDMAPP_RESPMSG_PROCESS_FUNC is used by the
     *  PLDM base module to forward the response messages to the PLDM
     *  Application module.*/
    FPTR_PLDMAPP_RESPMSG_PROCESS_FUNC FPtrPldmAppRespMsgProcessFunc;
    /** Function pointer of type FPTR_PLDMAPP_MSG_SEND_COMPLETION_FUNC
     *  is used by the PLDM module to post the completion status for
     *  a PLDM message sent by an PLDM Base App.*/
    FPTR_PLDMAPP_MSG_SEND_COMPLETION_FUNC FPtrPldmAppMsgSendCompletion;
    /** Function pointer of type PLDMAPP_DEBUG_FUNC is used to dump all data
     *  structures, global variables etc of respective PLDM application.*/
    FPTR_PLDMAPP_DEBUG_FUNC      FPtrPldmAppDbgDumpFunc;
    /** Function pointer of type PLDMAPP_REQMSG_ABORT_FUNC is used by the
     *  PLDM base module to abort a outstanding PLDM request with a PLDM
     *  Application.*/
    FPTR_PLDMAPP_REQMSG_ABORT_FUNC FPtrPldmAppAbortFunc;
} PLDM_APP_INTERFACES, *PTR_PLDM_APP_INTERFACES;

#pragma pack()

/*******************************************************************************
 * Public function prototypes from associated C files                          *
 *******************************************************************************
 */

/**
 * @brief     pldmiAppReqSend() is an API for the PLDM Applications to send a
 *            PLDM request message.
 * @details   PLDM application can use buffer pre-allocate at SOD time. PLDM
 *            Application will only fill in PLDM command code and payload.
 *            PLDM base module will prepare remaining header. This means
 *            PLDM application should fill in all parameters of @ref PLDMAPP_MSG
 *            except @ref PLDMAPP_MSG.PldmHdr. PLDM base module will prepare @ref
 *            PLDMAPP_MSG.PldmHdr and @ref PLDMAPP_MSG.PldmMctpMsgHdr  before it
 *            forwards the message to MCTP module.
 *
 * @note      PtrPldmAppReqMsg should be valid until PLDM base module responds back to the Application with
 *            any of the status defined by @ref PLDMAPP_RESP_MSG_STATUS.
 *
 * @param[in] PldmTransportInfo points to the Transport Information from where the message
 *            has to be sent.
 * @param[in] PtrPldmAppReqMsg is the pointer to the PLDM Application request
 *            message that PLDM application has prepared. It should have buffer
 *            for entire PLDM message as defined by @ref PLDMAPP_MSG. PLDM
 *            application should fill in all parameters of @ref PLDMAPP_MSG except
 *            @ref PLDMAPP_MSG.PldmHdr. PLDM base module will prepare @ref
 *            PLDMAPP_MSG.PldmHdr before it forwards the message to MCTP module.
 * @param[in] PldmAppReqMsgSize is size in bytes of the message pointed to by
 *            PtrPldmAppReqMsg
 * @param[in] PldmAppMsgId is the message identifier used by the PLDM application.
 *            PLDM base module needs to send back the same message identifier
 *            while sending response message to PLDM Application.
 * @param[in] PldmMsgType is PLDM types (@ref PLDM_MSG_TYPE). This is used by
 *            PLDM base module to identify the PLDM Application that sent the
 *            message.
 * @param[in] PldmMsgFlags contains various relevant PLDM flags (@ref PLDMAPP_MSG_FLAGS).
 *
 * @retval    PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval    PLDM_STATUS_ERROR (@ref PLDM_STATUS)
 * @retval    PLDM_STATUS_INVALID_PARAMETER (@ref PLDM_STATUS)
 * @retval    PLDM_STATUS_BUSY (@ref PLDM_STATUS)
 * @retval    PLDM_STATUS_PLDM_TERMINUS_BUSY (@ref PLDM_STATUS)
 * @retval    PLDM_STATUS_REQ_MSG_ALLOWED_QUOTA_OVER (@ref PLDM_STATUS)
 */
PLDM_STATUS pldmiAppReqSend(PLDM_TRANSPORT_INFO PldmTransportInfo, PTR_PLDMAPP_MSG PtrPldmAppReqMsg,
                                   PLDM_U32 PldmAppReqMsgSize, PLDMAPP_MSGID PldmAppMsgId,
                                   PLDM_MSG_TYPE PldmMsgType, PLDMAPP_MSG_FLAGS PldmMsgFlags);

/**
 * @brief     pldmiAppRespSend() is a API for PLDM applications to send response
 *            of any PLDM request message.
 *
 * @details   After receiving the PLDM request message PLDM application will prepare
 *            the response based on the PLDM command code. PLDM application can use
 *            buffer pre-allocate at SOD time and maintained by PLDM base. PLDM
 *            Application will only fill in PLDM command code and payload. PLDM
 *            base module will prepare remaining header.
 *
 * @note      This function returns PLDM_STATUS_OK doesn't mean the message has been sent
 *            out over the physical medium and explicit send-completion call back is required
 *            for confirmation.
 *
 * @param[in] PldmMsgId is the message identifier used by the PLDM base module.
 *            PLDM base module sent the message identifier when it initiated the
 *            PLDM request message. PLDM Application module needs to send the same
 *            message identifier while sending response message to PLDM base module.
 * @param[in] PtrPldmAppRespMsg is the pointer to the PLDM response message that
 *            PLDM application has prepared. It should have buffer
 *            for entire PLDM message as defined by @ref PLDMAPP_MSG. PLDM
 *            application should fill in all parameters of @ref PLDMAPP_MSG except
 *            @ref PLDMAPP_MSG.PldmHdr. PLDM base module will prepare @ref
 *            PLDMAPP_MSG.PldmHdr before it forwards the message to MCTP module.
 * @param[in] PldmAppRespMsgSize is size in bytes of the message pointed to by
 *            PtrPldmAppRespMsg
 * @param[in] PldmMsgFlags contains various relevant PLDM flags (@ref PLDMAPP_MSG_FLAGS).
 *
 * @retval    PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval    PLDM_STATUS_INVALD_MSGID (@ref PLDM_STATUS)
 * @retval    PLDM_STATUS_ERROR (@ref PLDM_STATUS)
 * @retval    PLDM_STATUS_INVALID_PARAMETER (@ref PLDM_STATUS)
 *
 */
PLDM_STATUS pldmiAppRespSend(PLDM_MSGID PldmMsgId, PTR_PLDMAPP_MSG PtrPldmAppRespMsg,
                                 PLDM_U32 PldmAppRespMsgSize, PLDMAPP_MSG_FLAGS PldmMsgFlags);

/**
 * @brief     pldmiDbgDump() is an API for the PLDM Applications and Firmware to dumps
 *            all data structures, global variables etc of all PLDM modules.
 * @details   This is a global API that calls debug function of Pldm base module,
 *            all PLDM applications.
 */
void pldmiDbgDump(void);

/**
 * @brief      pldmiAppReg() is an API for the PLDM Applications
 *             to register itself with PLDM base module.
 * @details    PLDM Applications will register itself with PLDM base module
 *             at the start of the day (at SOD) using this function. PLDM
 *             Application should be in operational state before it makes a
 *             call to pldmiAppReg().
 * @param[in]  PldmMsgType (@ref PLDM_MSG_TYPE) identifies the PLDM application
 *             that is registering itself with PLDM base module.
 * @param[in]  PtrPldmAppInterface is pointer to  @ref PLDM_APP_INTERFACES
 *             structure that contains all function pointers that
 *             PLDM base module will use to communicate with PLDM Application.
 * @param[in]  PtrPldmAppData is a pointer to @ref PLDM_APP_DATA structure that
 *             contains all essential data that PLDM base module needs
 *             from each PLDM Application.
 * @retval     PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval     PLDM_STATUS_INVALID_MSG_TYPE (@ref PLDM_STATUS)
 * @retval     PLDM_STATUS_APP_ALREADY_REGISTERED (@ref PLDM_STATUS)
 * @retval     PLDM_STATUS_INVALID_APP_VERSION_COUNT (@ref PLDM_STATUS)
 */
PLDM_STATUS pldmiAppReg(PLDM_MSG_TYPE PldmMsgType, PTR_PLDM_APP_INTERFACES PtrPldmAppInterface,
                        PTR_PLDM_APP_DATA PtrPldmAppData);

/**
 * @brief      pldmiAppDataGet() is an API for the PLDM Discovery and control
 *             module to retrieve essential data of other PLDM Applications.
 * @details    PLDM Discovery and control module needs to provide some essential
 *             data (like supported version, supported command types etc) of other
 *             PLDM Applications to BMC during PLDM discovery phase. PLDM Applications
 *             submit these data to PLDM base module at the time of PLDM Application
 *             registration. PLDM Discovery and control module will retrieve same
 *             data using this API.
 *
 * @param[in]  PldmMsgType (@ref PLDM_MSG_TYPE) identifies the PLDM application
 *             whose essential data needs to be returned.
 * @param[out] PtrPldmAppData is a pointer to @ref PLDM_APP_DATA structure that
 *             contains all essential data of PLDM Application that implements
 *             PLDM message type PldmMsgType. This is valid only for PLDM_STATUS_OK.
 * @retval     PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval     PLDM_STATUS_INVALID_MSG_TYPE (@ref PLDM_STATUS)
 * @retval     PLDM_STATUS_APPDATA_NOT_AVAILABLE (@ref PLDM_STATUS)
 */
PLDM_STATUS pldmiAppDataGet(PLDM_MSG_TYPE PldmMsgType, PTR_PLDM_APP_DATA *PtrPldmAppData);

/**
  * @brief      pldmiMctpMsgLimitsGet() is used to get
  *             the maximum limits of the send and receive message sizes and counts
  *             by the MCTP layer. This information is used by the PLDM layer to
  *             regulate the message flow size and count.
  *
  * @param[out] PtrMaxRecieveMsgSize    - Pointer to maximum PLDM message size in Bytes that MCTP can receive
  * @param[out] PtrMaxRecieveMsgCount   - Pointer to maximum PLDM message count that MCTP can receive
  * @param[out] PtrMaxSendMsgSize       - Pointer to maximum PLDM message size in Bytes that MCTP can send
  * @param[out] PtrMaxSendMsgCount      - Pointer to maximum PLDM message count that MCTP can receive
  *
  * @note       Value of ZERO returned for any of the above parameters will be treated as no limit.
  */
void pldmiMctpMsgLimitsGet(PLDM_U32 *PtrMaxRecieveMsgSize, PLDM_U32 *PtrMaxRecieveMsgCount,
                                               PLDM_U32 *PtrMaxSendMsgSize, PLDM_U32 *PtrMaxSendMsgCount);
/**
 * @brief pldmiRegPldmAppBitmapGet is used to get the bitmap of registered PLDM Application
 *        with base module.
 */
PLDM_U8 pldmiRegPldmAppBitmapGet (void);

/**
 * @brief      pldmiTIDGet() is an API for PLDM Application modules to get the Terminus ID.
 *             This information is used by different Applications of PLDM layer.
 *
 * @param[out] PtrTerminusID is a pointer which will hold the Terminus ID
 *
 * @retval     PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval     PLDM_STATUS_TERMINUS_ID_UNASSIGNED (@ref PLDM_STATUS)
 */
PLDM_STATUS pldmiTIDGet(PPLDM_U8 PtrTerminusID);

/** @} pldmAppApi*/
#endif //_PLDM_APP_API_H


