/**
 * @file ptraceApi.h
 *
 * @brief PTrace Analyzer Interface Definitions
 *
 * @details This file contains various definitions used in the PTrace PCIe
 *            Analyzer Library. This module allows for control of the
 *            embedded analyzer harware block. Performing functions that
 *            allow configuration of trigger points and transfer of
 *            captured data
 *
 * @copyright (c) 2017-2024 Broadcom. All Rights Reserved.
 *            Broadcom Confidential. The term "Broadcom" refers
 *            to Broadcom Inc. and/or its subsidiaries.
 */

#ifndef __PTRACE_API_H__
#define __PTRACE_API_H__

#include "pdiCommands.h"

#ifndef PTRACE_DEBUG
 #define PTRACE_DEBUG                            (0)
#endif
#define PTRACE_SUPPORT_AUTHENTICATION            (0)

/*****************************************************************************
 *              Common version structure/union used in                       *
 *              messages and configuration pages                             *
 ****************************************************************************/

typedef struct _PTRACE_VERSION_STRUCT
{
    U8      Dev;                                                        /* 0x00 */
    U8      Unit;                                                       /* 0x01 */
    U8      Minor;                                                      /* 0x02 */
    U8      Major;                                                      /* 0x03 */
} PTRACE_VERSION_STRUCT;

typedef union _PTRACE_VERSION_UNION
{
    PTRACE_VERSION_STRUCT     Struct;
    U32                       DWord;
} PTRACE_VERSION_UNION;

/****** Version constants for this revision ****/
#define PTRACE_VERSION_MAJOR                                              (4)
#define PTRACE_VERSION_MINOR                                              (0)
#define PTRACE_VERSION_UNIT                                               (13)
#define PTRACE_VERSION_DEV                                                (0)

typedef enum
{
    PDI_STATUS_SUCCESS,
    PDI_STATUS_ACCESS_FAILURE,
    PDI_STATUS_INVALID_PACKET_ID,
    PDI_STATUS_RX_ERROR,
    PDI_STATUS_REPLY_LEN_EXCEEDED,
    PDI_STATUS_RESERVATION_ERROR
} PDI_STATUS;

typedef enum _PDI_PACKET_ID
{
    PDI_PACKET_ACK,
    PDI_PACKET_COMPLETE,
    PDI_PACKET_INCOMPLETE,
    PDI_PACKET_NAK,
    PDI_PACKET_PING,
    PDI_PACKET_RETRANSMIT,
    PDI_PACKET_ABORT
} PDI_PACKET_ID;

/**
 *  Denotes what portion of a complete PDI packet a buffer contains.
 *
 **/
typedef enum _PDI_BUFFER_CONTENTS
{
    PDI_BUFFER_EMPTY,              /* no PDI data */
    PDI_BUFFER_COMPLETE_MSG,       /* entire PDI msg in single buffer */
    PDI_BUFFER_MSG_START,          /* beginning portion of PDI msg */
    PDI_BUFFER_MSG_SEGMENT,        /* one of possibly many middle msg segments */
    PDI_BUFFER_MSG_END             /* end segment of a PDI msg */
} PDI_BUFFER_CONTENTS;

typedef struct _PDI_PORT_INFO
{
    U8            LaneReversal;
    U8            NegotiatedWidth;
    U8            NegotiatedSpeed;
    U8            CapturedWidth;
} PDI_PORT_INFO;

/**
 * Function code interface for the Authentication API
 */
typedef enum _PDI_AUTH_FUNC_CODE
{
    PDI_AUTH_INIT,
    PDI_AUTH_USER
} PDI_AUTH_FUNC_CODE;

/**
 * Holds the set of data needed to initialize the Aunthetication
 * system.
 */
typedef struct _PDI_AUTH_INIT_DATA
{
    PDI_RESPONSE  *PtrRspPdi;
    U32           RspLen;
    U32           KeyLen;        /* host public key length */
    U32           *Key;          /* host public key */
} PDI_AUTH_INIT_DATA;

/**
 * Holds the set of data to perform user authentication
 */
typedef struct _PDI_AUTH_USER_DATA
{
    PDI_RESPONSE         *PtrRspPdi;
    U32                  RspLen;
    PDI_USER_PASSPHRASE  *UserPassphrase;    /* salt, username, and passphrase*/
} PDI_AUTH_USER_DATA;

/**
 *  Union of all possible data sets passed to the Authentication
 *  API
 */
typedef union _PDI_AUTH_INFO
{
    PDI_AUTH_INIT_DATA    Init;
    PDI_AUTH_USER_DATA    User;
} PDI_AUTH_INFO;

/**
 * Bitfield contianing field definitions of the SMAPI header. This header
 * appears on all buffers passing through the SMAPI transport.
 */
typedef struct _PDI_SMAPI_PACKET_CONTROL
{
    union
    {
        struct
        {
            U32 AdditionalPackets     : 24;   /* total # of packets remaining to complete PDI msg */
            U32 SendNext              : 1;    /* indication to send further setgments - No Rx error was detected */
            U32 Error                 : 1;    /* Rx error was detected */
            U32 Reserved              : 5;
            U32 FirstPacket           : 1;    /* this buffer contains the start of a PDI msg */
        } Bits;
        U32 DWord;
    } u;
} PDI_SMAPI_PACKET_CONTROL;

/**
 * Layout of SMAPI buffer.
 * Header is packet control flags, followed by variable length PDI msg buffer.
 */
typedef struct _PDI_SMAPI_BUFFER
{
    PDI_SMAPI_PACKET_CONTROL      PacketControl;
    U32                           PdiBuffer[];
} PDI_SMAPI_BUFFER;

void pdiInit( void );

PDI_STATUS pdiCheckPacketId( char Id, PDI_PACKET_ID *PktId );

void       pdiUartRx( PDI_PACKET_ID Command, const char *PtrCommand);
PDI_STATUS pdiDcmdHandler( PDI_COMMAND *PtrCmd, U32 CmdLen, PDI_RESPONSE *PtrRsp, U32 *PtrRspLen);
PDI_STATUS pdiSmApiHandler( U8 *PtrBuffer, U32 CmdLen, U8 *PtrRsp, U32 *PtrRspLen);
PDI_STATUS pdiGetPtraceVersion(U32 *Version);

extern const char * const gPtraceDbgStrings[];
extern const U32 gPtraceNumDbgStrings;

/*************************************************************************************************
 *
 *  These function are required to be implemented by the user.
 *  THese are calls made by the PTrace module.
 *
 *************************************************************************************************/

extern void pdiUartLock(BOOL LockUart);
extern void pdiPrintf(const char *PtrFormat, ...);

extern void *iopiMemMalloc(U32 ReqSize, U32 MemFlag);
extern void iopiMemFree(void *Ptr);
extern void *iopiMemCpy(void *PtrDest, const void *PtrSrc, U32 Len);
extern void *iopiMemSet(void *Ptr, U32 Val, U32 Len);

extern PDI_STATUS pdiRegisterAccess(void *PtrBuffer, void *PtrRegisters, U32 Length, BOOL IsWrite);
extern PDI_STATUS pdiRegisterRMW(void *PtrRegister, U32 BitMask, U32 BitValues);

extern PDI_STATUS pdiTracePrint0(U32 PdiIndex);
extern PDI_STATUS pdiTracePrint1(U32 PdiIndex, U32 Arg0);
extern PDI_STATUS pdiTracePrint2(U32 PdiIndex, U32 Arg0, U32 Arg1);
extern PDI_STATUS pdiTracePrint3(U32 PdiIndex, U32 Arg0, U32 Arg1, U32 Arg2);
extern PDI_STATUS pdiTracePrint4(U32 PdiIndex, U32 Arg0, U32 Arg1, U32 Arg2, U32 Arg3);

extern PDI_STATUS pdiConfigPageInit(PDI_PAGE_0 **PtrPtrPage0);
extern PDI_STATUS pdiConfigPageRead(U32 PageNum, PDI_PAGE_DATA **PtrPtrPage);
extern PDI_STATUS pdiConfigPageWrite(U32 PageNum, PDI_PAGE_DATA *PtrPage);
extern PDI_STATUS pdiGetPtracePortInfo(U32 PtraceIndex, U32 CapCfg, PDI_PORT_INFO *PtrPortInfo);

extern U32        pdiGetPtraceBaseAddress(U32 PtraceIndex);
extern U32        pdiCrc32Seed(void *buff, U32 len, U32 crc);
extern void       pdiSetExternalCaptureControl(U32 Action, U32 ActionBitmap);
extern U32        pdiGetPtraceStationIndex(U32 PtraceIndex);
extern U32        pdiGetPtraceType(U32 PtraceIndex);
extern U32        pdiGetPtraceTrigOutIndex(U32 PtraceIndex);

extern PDI_STATUS pdiAuthOp(PDI_AUTH_FUNC_CODE code, PDI_AUTH_INFO *info);

#endif /* __PTRACE_API_H__ */
