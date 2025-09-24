/**
 * @file mctpiDebugStrings.h
 *
 * @brief Trace print strings for MCTP and associated submodules.
 *
 * @details This file contains the trace print strings used by the MCTP Modules.
 *          The file is used while generating oobTraceDebug.c and oobTraceDebug.h
            that contain array and macro indices for these ASCII strings.
 * @copyright Copyright 2020-2024 Broadcom.  Broadcom Confidential, all rights
 *            reserved.
 *
 * @note The content of this file should not be used directly.  The build
 *       process uses this to create oobTraceDebug.c and oobTraceDebug.h, which should
 *       be used.
 * @note ALL constants MUST start with OOB_DBG_STR_ in order to be used for
 *       oobTraceDebug.c/oobTraceDebug.h
 */

#ifndef _MCTP_DEBUGSTRINGS_H_INCL
#define _MCTP_DEBUGSTRINGS_H_INCL

/* MCTP Module Encoded Debug Strings */

#define OOB_DBG_STR_MCTP_INIT0           "MCTP: Mem Entry idx 0x%x size 0x%x\r\n"
#define OOB_DBG_STR_MCTP_INIT1           "MCTP: MaxNumSupportedMctpNetworks 0x%x MaxNumMctpTerminus 0x%x NumPhyTransportBinding 0x%x NumSupportedApp 0x%x\r\n"
#define OOB_DBG_STR_MCTP_INIT2           "MCTP: Allocated Memory idx 0x%x Addr 0x%x\r\n"
#define OOB_DBG_STR_MCTP_INIT3           "MCTP: MCTP physical binding initialization failed.PhyTransportBinding 0x%x status 0x%x\r\n"
#define OOB_DBG_STR_MCTP_INIT4           "MCTP: MCTP module do not support the only encrypted messages mode yet and supports mixed mode\r\n"


#define OOB_DBG_STR_MCTP_INFO0           "MCTP: Allocated msgTag 0x%x NumMctpMsgIsInUse 0x%x MctpMsgTagUsedBitMap 0x%x NWInfoInx 0x%x\r\n"
#define OOB_DBG_STR_MCTP_INFO1           "MCTP: Freeing mctpMsgTag 0x%x NumMctpMsgIsInUse 0x%x  MctpMsgTagUsedBitMap 0x%x NWInfoInx 0x%x\r\n"
#define OOB_DBG_STR_MCTP_INFO2           "MCTP: Received ptrAssemblyBuf 0x%x, payLoadSize 0x%x for mctpMsgType 0x%x assemblyBufLen 0x%x\r\n"
#define OOB_DBG_STR_MCTP_INFO3           "MCTP: Received Packet No. 0x%x ptrAssemblyBuf 0x%x curPktpayloadSize 0x%x  RcvdMsgLen 0x%x\r\n"
#define OOB_DBG_STR_MCTP_INFO4           "MCTP: Msg needs to send from MsgType 0x%x, MctpAppMsgId 0x%x, PtrMctpAppMsg 0x%x, MctpAppMsgSize 0x%x\r\n"
#define OOB_DBG_STR_MCTP_INFO5           "MCTP: SM SPDM Msg Routing from SourceMsgType 0x%x to DestMsgType 0x%x Flag 0x%x Sts 0x%x\r\n"
#define OOB_DBG_STR_MCTP_INFO9           "MCTP: MctpBaseHdr 0x%x\r\n"
#if F_OOB_LIB_MCTP_RATE_LIMIT_SUPPORT
#define OOB_DBG_STR_MCTP_INFO6           "MCTP: Exceeding Tx Rate Limit. TxTimeWindow: 0x%xusec MaxTxPacketAllowedPerTxTimeWindow: 0x%x TotalTxPacketSentPerTxTimeWindow: 0x%x NxtMctpPktSeqNo: 0x%x\r\n"
#define OOB_DBG_STR_MCTP_INFO7           "MCTP: Tx Rate Limit Timer Expired: TxTimeWindow: 0x%xusec MaxTxPacketAllowedPerTxTimeWindow: 0x%x TotalTxPacketSentPerTxTimeWindow: 0x%x NxtMctpPktSeqNo: 0x%x\r\n"
#define OOB_DBG_STR_MCTP_INFO8           "MCTP: Tx Rate Limit Timer Started: TxTimeWindow: 0x%xusec MaxTxPacketAllowedPerTxTimeWindow: 0x%x TotalTxPacketSentPerTxTimeWindow: 0x%x TxRateLimitTimerId: 0x%x\r\n"
#endif



#define OOB_DBG_STR_MCTP_DEBUG0          "MCTP: App (MsgType 0x%x) Sts 0x%x registration is successful\r\n"
#define OOB_DBG_STR_MCTP_DEBUG1          "MCTP: Invalid MsgId 0x%x to Abort, MctpMsgType 0x%x Sts 0x%x\r\n"
#define OOB_DBG_STR_MCTP_DEBUG2          "MCTP: App is not registered, dropping pkt MsgType 0x%x assemblyCtxId 0x%x\r\n"
#define OOB_DBG_STR_MCTP_DEBUG3          "MCTP: Invalid Assembly Context, dropping pkt MsgType 0x%x\r\n"
#define OOB_DBG_STR_MCTP_DEBUG4          "MCTP: Assembly buffer alloc failed, MsgType 0x%x Sts 0x%x\r\n"
#define OOB_DBG_STR_MCTP_DEBUG5          "MCTP: Incorrect SeqNo, dropping pkt MsgType 0x%x PktSeqNo 0x%x HdrSeqNo 0x%x\r\n"
#define OOB_DBG_STR_MCTP_DEBUG6          "MCTP: Invalid NetInfoId 0x%x:0x%x:0x%x:0x%x\r\n"

#define OOB_DBG_STR_MCTP_WARN0           "MCTP: App (MsgType 0x%x) registration is failed with status 0x%x\r\n"
#define OOB_DBG_STR_MCTP_WARN1           "MCTP: Msg can not be sent! MsgType 0x%x status 0x%x.\r\n"
#define OOB_DBG_STR_MCTP_WARN2           "MCTP: Network Info Not found!!MsgType 0x%x  status 0x%x\r\n"
#define OOB_DBG_STR_MCTP_WARN3           "MCTP: App (MsgType 0x%x) registration is failed with status 0x%x VersionCnt 0x%x\r\n"

#define OOB_DBG_STR_MCTP_ERROR0          "MCTP: Something went Wrong!!!Invalid Physical transport Binding 0x%x\r\n"
#define OOB_DBG_STR_MCTP_ERROR1          "MCTP: Completion received with PktSendStatus 0x%x mctpMsgSendQIndex 0x%x MctpBindingType 0x%x RetryCnt 0x%x\r\n"
#define OOB_DBG_STR_MCTP_ERROR2          "MCTP: packet send error Status 0x%x mctpMsgSendQIndex 0x%x MctpBindingType 0x%x.\r\n"
#define OOB_DBG_STR_MCTP_ERROR3          "MCTP: Drop the msg as Middle pkt payload size 0x%0x is not equal to the start packet size 0x%0x\r\n"
#define OOB_DBG_STR_MCTP_ERROR4          "MCTP: Drop the msg as Last packet size 0x%0x is greater than start pkt size 0x%0x\r\n"

#define OOB_DBG_STR_MCTP_PCIE_INIT0      "MCTP: Fw shim functions pointer registration with MCTP PCIe Binding layer is successful.\r\n"
#define OOB_DBG_STR_MCTP_PCIE_INIT1      "MCTP: Pcie Binding Layer initialization is done- PcieTargetId 0x%x\r\n"

#define OOB_DBG_STR_MCTP_I2C_INIT0      "MCTP: Fw shim functions pointer registration with MCTP I2C Binding layer is successful.\r\n"
#define OOB_DBG_STR_MCTP_I2C_INIT1      "MCTP: I2C Binding Layer initialization is done-BusSpeedCode 0x%x, MasterAddr 0x%x SlaveAddr 0x%x \r\n"
#if F_OOB_LIB_I3C_SUPPORT
#define OOB_DBG_STR_MCTP_I3C_INIT0      "MCTP: I3C enable success.\r\n"
#define OOB_DBG_STR_MCTP_I3C_INIT1      "MCTP: I3C binding init success.Datarate:0x%x\r\n"
#endif
#define OOB_DBG_STR_MCTP_PCIE_INFO0      "MCTP: Pcie Pkt received PtrMctpPciePkt 0x%x MctpPktsize 0x%x\r\n"
#define OOB_DBG_STR_MCTP_PCIE_INFO1      "MCTP: DestTargetId 0x%x PtrMctpPkt 0x%x MctpPktsize 0x%x CompletionArg 0x%x\r\n"

#define OOB_DBG_STR_MCTP_I2C_INFO0       "MCTP: I2cRcv PtrMctpI2cPkt 0x%08x, byteCount 0x%x\r\n"
#define OOB_DBG_STR_MCTP_I2C_INFO1       "MCTP: I2cSC CA 0x%x, Status 0x%x\r\n"
#define OOB_DBG_STR_MCTP_I2C_INFO2       "MCTP: I2cSC Length 0x%x, FailedPktIdx 0x%x\r\n"

#define OOB_DBG_STR_MCTP_I2C_WARN0       "MCTP: SW PEC Failed Size 0x%x, byteCount 0x%x.\r\n"
#define OOB_DBG_STR_MCTP_I2C_WARN1       "MCTP: I2cRcv Failed Size 0x%x, byteCount 0x%x.\r\n"
#define OOB_DBG_STR_MCTP_I2C_WARN2       "MCTP: I2cRcv Failed Hdr0[0x%x] Hdr2[0x%x] byteCount 0x%x.\r\n"
#if F_OOB_LIB_I3C_SUPPORT
#define OOB_DBG_STR_MCTP_I3C_INFO0       "MCTP: I3cRcv PtrMctpI3cPkt 0x%08x, RcvLen 0x%x\r\n"
#define OOB_DBG_STR_MCTP_I3C_INFO1       "MCTP: I3cSC CA 0x%x, FailPktIdx 0x%x, Status 0x%x.\r\n"

#define OOB_DBG_STR_MCTP_I3C_WARN0       "MCTP: SW PEC Failed Size 0x%x, PECByte 0x%x.\r\n"

#define OOB_DBG_STR_MCTP_I3C_ERROR0      "MCTP: I3C binding init failed.Datarate:0x%x\r\n"
#endif
#define OOB_DBG_STR_MCTP_CTRL_INFO0      "MCTP: CtrlCmdCode 0x%x BindIdx:ReqType 0x%x MsgSize 0x%08x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_INFO1      "MCTP: SET_ENDPOINT_ID Operation 0x%x Eid 0x%x CompletionCode 0x%x EidAssignStatus 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_INFO2      "MCTP: Ctrl Message Handler registration successful\r\n"
#define OOB_DBG_STR_MCTP_CTRL_INFO3      "MCTP: Ctrl Message discovery notify sent bindingIndex=0x%x.\r\n"
#define OOB_DBG_STR_MCTP_CTRL_INFO4      "MCTP: Msg send Completion Received for MctpAppMsgId 0x%x, Binding Type 0x%x MctpAppMsgSendStatus 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_INFO5      "MCTP: Vendor Id 0x%x, Device Id 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_INFO6      "MCTP: SSVendor Id 0x%x, SSDevice Id 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_INFO7      "MCTP: mctpCtrlMsgStart Received with same InstanceId %x and different cmdCode %x \r\n"
#define OOB_DBG_STR_MCTP_CTRL_INFO8      "MCTP: mctpCtrlMsgStart Received with same InstanceId and different cmdCode, msgState=%x \r\n"
#define OOB_DBG_STR_MCTP_CTRL_INFO9      "MCTP: Sending response timedout, MctpAppMsgId=%x \r\n"
#define OOB_DBG_STR_MCTP_CTRL_INFO10     "MCTP: VendorId=0x%x, Device Id=0x%x, SSVendorId=0x%x, SSDeviceId=0x%x \r\n"
#define OOB_DBG_STR_MCTP_CTRL_INFO11     "mctp Ctrl: Dump MCTP UUID\r\n"
#define OOB_DBG_STR_MCTP_CTRL_INFO12     "MCTP: MTU update Bindingtype=0x%x, Dir=0x%x MTUSize=0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_INFO13     "MCTP: BindingIdx=0x%x BindingType=0x%x DynamicallyAssign=0x%x EID=0x%x\r\n"


#define OOB_DBG_STR_MCTP_CTRL_WARN0      "MCTP: CtrlCmdCode 0x%x is not a supported command\r\n"
#define OOB_DBG_STR_MCTP_CTRL_WARN1      "MCTP: Response of mctpCtrlCmdCode 0x%x completionCode 0x%x bindingIndex 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_WARN2      "MCTP: Cannot process the cmdCode %x. Response Code 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_WARN3      "MCTP: MTU update underrun Bindingtype=0x%x Dir=0x%x MTUSize=0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_WARN4      "MCTP: MTU update overrun Bindingtype=0x%x Dir=0x%x MTUSize=0x%x MaxMtuSize=0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_WARN5      "MCTP: Invalid Req len for CtrlCmdCode 0x%x RcvdReqLen 0x%x ActualReqLen 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_WARN6      "MCTP: Buffer overrun for the cmdCode 0x%x. CompletionCode 0x%x\r\n"
#if F_OOB_LIB_MCTP_RATE_LIMIT_SUPPORT
#define OOB_DBG_STR_MCTP_CTRL_WARN7      "MCTP: ReqMaxTxBurstSize 0x%x and fw supports MinTxSupBurstSize 0x%x, hence fallback to MinTxSupBurstSize\r\n"
#endif

#define OOB_DBG_STR_MCTP_CTRL_ERROR1     "MCTP: CtrlPhysTransportInfo not found- status 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ERROR2     "MCTP: Resource not available same IID 0x%x, cmdCode 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ERROR3     "MCTP: Msg send wasn't successful for MctpAppMsgId 0x%x, MctpAppMsgSendStatus 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ERROR4     "MCTP: Set Eid operation is invalid, operation 0x%x mctpBindingIndex 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ERROR5     "MCTP: Response of mctpCtrlCmdCode 0x%x could not be sent, status 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ERROR6     "MCTP: Ctrl Message Handler registration failed with status 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ERROR7     "MCTP: Could not provide AppData MsgType 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ERROR8     "MCTP: Message Assembly error!! MctpAppMsgId 0x%x, MctpAppMsgAssemblyError 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ERROR9     "MCTP: Response Sent but timer expired. Waiting for completion. MctpAppMsgId 0x%x \r\n"
#define OOB_DBG_STR_MCTP_CTRL_ERROR10    "MCTP: Internal Req Resource not available, cmdState 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ERROR11    "MCTP: Resource not available diff IID 0x%x, cmdCode 0x%x, cmdState 0x%x\r\n"

#define OOB_DBG_STR_MCTP_CTRL_ASSERT0    "MCTP: All msgtags are free NumMctpMsgIsInUse 0x%x MctpMsgTag 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT1    "MCTP: MsgTag 0x%x is already freed.\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT2    "MCTP: MsgTag alloc failed status 0x%x.\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT3    "MCTP: EID to Transport Medium update failed. status 0x%x.\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT4    "MCTP: Network Info allocation failed.\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT5    "MCTP: Message assembly is in progress for a non-registered MCTP APP. assemblyCtxId 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT6    "MCTP: Message assembly Termination failed status 0x%x ErrorStatus 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT7    "MCTP: App could not received an assembled message status 0x%x \r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT8    "MCTP: App encountered an error. status 0x%x PktSendSts 0x%x MsgId 0x%x Flag 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT9    "MCTP: Message sent failed due to non-aligned buffer. ErrorStatus 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT10   "MCTP: Message sent failed due to non-aligned buffer. status 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT11   "MCTP: Network Info allocation failed.\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT12   "MCTP: Sts (or) SendSts 0x%x.\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT13   "MCTP: I2C Timer Not started.\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT14   "MCTP: Instance Id Timer Not started.\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT15   "MCTP: AssemblyMsgCtx Is In Use.\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT16   "MCTP: Ctrl Message is in Wrong state 0x%x AppMsgId 0x%x \r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT17   "MCTP: Ctrl Message requestType is incorrect 0x%x \r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT18   "MCTP: TransMedium Not Found.\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT19   "MCTP: Only Type6 message can come with send routing flag MsgType 0x%0x MsgSendQIdx 0x%x Flag 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT20   "MCTP: Send context should be valid for sending a Type6 message: sendCtxIdx  0x%x MsgType 0x%0x MsgSendQIdx 0x%x Flag 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT21   "MCTP: Invalid destination app index for DestMsgType:0x%x MsgType 0x%x MsgSendQIdx 0x%x Flag 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT22   "MCTP: SM SPDM App encountered an error.during send completion status 0x%x PktSendSts 0x%x MsgId 0x%x Flag 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT23   "MCTP: Unsupported binding type 0x%x, loc 0x%x\r\n"
#if F_OOB_LIB_I3C_SUPPORT
#define OOB_DBG_STR_MCTP_CTRL_ASSERT24   "MCTP: I3C Timer Not started.\r\n"
#endif

#define OOB_DBG_STR_MCTP_CTRL_ASSERT25   "MCTP: Invalid failedPktIndex 0x%x, SendSts 0x%x\r\n"
#define OOB_DBG_STR_MCTP_CTRL_ASSERT26   "MCTP: SM SPDM Message routing failed status 0x%x ErrorStatus 0x%x\r\n"
#if F_OOB_LIB_MCTP_RATE_LIMIT_SUPPORT
#define OOB_DBG_STR_MCTP_CTRL_ASSERT27   "MCTP: Tx Rate Limit Timer Not started. Status: 0x%x\r\n"
#endif

#define OOB_DBG_STR_MCTP_TEMP            "Debug Puporpose: Param1 0x%x Param2 0x%x Param3 0x%x Param4 0x%x\r\n"

#define OOB_DBG_STR_MCTP_SNAP0           "MCTP: faultID 0x%x \r\n"
#define OOB_DBG_STR_MCTP_SNAP1           "MCTP: MsgTagAllocInfoDump numPhyTransportBinding=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP1_1         "MCTP: MctpBindingType=0x%x, MctpMsgTagUsedBitMap=0x%x, NumMctpMsgIsInUse=0x%x, MaxNumberOfMctpMsgTag=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP2           "MCTP: NumMctpNetwork=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP2_1         "MCTP: NetworkID=0x%x, inUse=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP2_2         "MCTP: idx=0x%x DestTargetId=0x%x, BindingType=0x%x, PhysicalAddressing=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP3           "MCTP: NumMctpApp=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP3_1         "MCTP: AppInterfaceFunction Address 1.Start: %p,2.Receive: %p,3.Error: %p,4.Send Completion: %p\r\n"
#define OOB_DBG_STR_MCTP_SNAP3_2         "MCTP: Idx:0x%x AppMsgType=0x%x, inUse=0x%x, VerCnt=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP3_3         "MCTP: Idx:0x%x  Version=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP4           "MCTP: NumAssemblyCtx=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP4_1         "MCTP: inUse=0x%x, appIdx=0x%x, MsgID=0x%x, msgbufoff=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP4_2         "MCTP: SeqNo=0x%x MctpMsgTag=0x%x MctpTagOwner=0x%x MsgRcvTimeInS=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP4_3         "MCTP: SessionId=0x%x SendCtxId=0x%x RoutingFlag=0x%x SrcEid=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP4_4         "MCTP: DstEid=0x%x PhysTransportSpecific=0x%x StartPktPayloadSize=0x%0x AssemblyBufLen=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP4_5         "MCTP: IsAssemblyBufOverrun=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP5           "MCTP: NumSendCtx=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP5_1         "MCTP: inUse=0x%x, AppIx=0x%x,MsgID=0x%x, ntwrkIx=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP5_2         "MCTP: SmSpdmMsgId=0x%x SmSpdmAppIdx=0x%x MctpMsgSize=0x%x ImmSend=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP5_3         "MCTP: NxtSendCtxIndex=0x%x MctpMsgTag=0x%x MctpTagOwner=0x%x DestEid=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP5_4         "MCTP: SessionId=0x%x SendCtxId=0x%x SrcEid=0x%x PhysTransportSpecific=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP6           "MCTP: SendQueueInfoDump numPhyTransportBinding=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP6_1         "MCTP: idx=0x%x HeadQ=0x%x TailQ=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP7           "MCTP: DisAssemblyCtxInfoDump numPhyTransportBinding=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP7_1         "MCTP: DestTargetId=0x%x DisassemblyInProgress=0x%x MctpBindingType=0x%x MctpMsgBufOffset=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP7_2         "MCTP: MctpPktBufSize=0x%x NxtMctpPktSeqNo=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP7_3         "MCTP: IsPhysAddressing=0x%x IsRetry=0x%x RetryCount=0x%x SrcMctpEid=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP7_4         "MCTP: RetryCountMax=0x%x PtrMctpMsgSendCtx=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP7_5         "MCTP: TotalNumPkts=0x%x FirstOrMiddlePktLen=0x%x PktAlignBufLen=0x%x SendBufMemAddrAlign=0x%x\r\n"

#define OOB_DBG_STR_MCTP_SNAP8           "MCTP: Initialized=0x%x PhyIntfEnabled=0x%x MctpPcieTarget=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP9           "MCTP: I2C Dump\r\n"
#define OOB_DBG_STR_MCTP_SNAP10          "MCTP: MCTP Module not Initialized appIdx=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP11          "MCTP: APP not in use appIdx=0x%x SubModBitmap=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP12          "MCTP: mctpDataDumpHandler:\r\n"
#define OOB_DBG_STR_MCTP_SNAP13          "MCTP: Mon Dbg Source TargetIds Dump:\r\n"
#define OOB_DBG_STR_MCTP_SNAP14          "MCTP: idx=0x%x\r\n"
#if F_OOB_LIB_I3C_SUPPORT
#define OOB_DBG_STR_MCTP_SNAP15          "MCTP: I3C Binding Information\r\n"
#define OOB_DBG_STR_MCTP_SNAP15_1        "MCTP: Initialized=0x%x Enabled=0x%x, SlaveDA=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP15_2        "MCTP: SlvRcvBuffSize=0x%x PtrSlaveRcvBuffer=0x%x PtrI3cMem=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP15_3        "MCTP: MctpCompArg=0x%x StartPktIdx=0x%x TotalNumPkts=0x%x PtrMctpPkt=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP15_4        "MCTP: TotalMctpPktsize=0x%x PktXferSize=0x%x PktAlignBufSize=0x%x TxFlags=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP15_5        "MCTP: PktTmoInMs=0x%x MctpFlags=0x%x TxPktCurRetryCnt=0x%x TimerId=0x%x\r\n"
#endif
#define OOB_DBG_STR_MCTP_SNAP16           "MCTP: Idx=0x%x, BindingType=0x%x, MaxTxBufSize=0x%x, MaxRxBufSize=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP17           "MCTP: MaxOutbAppMsgSize=0x%x, MaxInbAppMsgSize=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP18           "MCTP: Initialized=0x%x FairnessArbFailCount=0x%x BusSpeedCode=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP19           "MCTP: MasterParams CfgParams=0x%x ArbRetryCnt=0x%x ArbRetryDelayInUs=0x%x AvgByteBusTmoInUs=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP20           "MCTP: MasterParams DevAddr=0x%x ClkStretchTMOInUs=0x%x AddrNackRetryCnt=0x%x AddrNackDelayInUs=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP21           "MCTP: MasterParams IdleWindowTimeInUs=0x%x IdleDelayTimeInUs=0x%x IdleDetectionMaxTMOInMs=0x%x BusStuck0RecTriggerTMOInSec=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP22           "MCTP: MasterParams DataNackRetryCnt=0x%x DataNackDelayInUs=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP23           "MCTP: SlvParams CfgParams=0x%x DevAddr=0x%x ClkStretchTMOInUs=0x%x AvgByteBusTmoInUs=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP24_1         "MCTP: SendPktInfo DevAddr=0x%x StartPktIdx=0x%x TotalNumPks=0x%x TotalMctpPktSize=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP24_2         "MCTP: SendPktInfo PktXferSize=0x%x PktAlignBufSize=0x%x PktTimeOutInMs=0x%x PtrMctpPkt=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP24_3         "MCTP: SendPktInfo TxFlags=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP25           "MCTP: RetryInfo CbArg=0x%x TimerId=0x%x Callback=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP26           "MCTP: CtxInfo CompletionArg=0x%x MctpSendFlags=0x%x TimeoutRetryCount=0x%x SdaRecEndTimeInSec=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP27           "MCTP: BindingFlag=0x%x TransmitMode=0x%x\r\n"
#if F_OOB_LIB_MCTP_RATE_LIMIT_SUPPORT
#define OOB_DBG_STR_MCTP_SNAP28           "MCTP: TxPktCnt=0x%x TxPktCntReqForCurMctpMsg=0x%x TxPktCntSentFromCurMctpMsg=0x%x TxRateLimitTimerId=0x%x\r\n"
#define OOB_DBG_STR_MCTP_SNAP29           "MCTP: TxScheduledReq=0x%x\r\n"
#endif

#define OOB_DBG_STR_MCTP_DBG_MENU_INFO0   "MCTP Info: \r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO1   "  VendorId    = 0x%04x\r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO2   "  DeviceId    = 0x%04x\r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO3   "  SSVendorId  = 0x%04x\r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO4   "  SSDeviceId  = 0x%04x\r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO5   "  UUID        = %08x%08x%08x%08x\r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO6   "  NumTransportBinding = 0x%x\r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO7   "   MctpTransportBindingType: PCIe \r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO8   "   MctpTransportBindingType: I2C \r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO9   "   MctpTransportBindingType: 0x%02x \r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO10  "       DiscoveredFlag   = 0x%02x PrevSetEidInProg = 0x%02x\r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO11  "       MctpTxMTUSize    = 0x%04x MctpRxMTUSize = 0x%04x \r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO12  "       PhyTransportId   = 0x%x DiscoveryNotifyRetryCount=0x%x MctpCtrlMsgDiscNotifyTimerId=0x%x\r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO13  "       MctpMode         = Physical Address Based Routing \r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO14  "       MctpMode         = EID Based Routing \r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO15  "       MctpMode         = 0x%02x \r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO16  "       EID              = 0x%02x StaticEidSupported=0x%x DynamicallyAssign=0x%x StaticEid=0x%x\r\n"

#define OOB_DBG_STR_MCTP_DBG_MENU_INFO17  "   NumAppsSupported = 0x%02x\r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO18  "     MsgType = 0x%02x  TransportBindingBitmap = 0x%02x\r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO19  "   NumAppsActive    = 0x%02x\r\n"
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO20  "     MsgType = 0x%02x\r\n"
#if F_OOB_LIB_I3C_SUPPORT
#define OOB_DBG_STR_MCTP_DBG_MENU_INFO21  "   MctpTransportBindingType: I3C \r\n"
#endif






#define OOB_DBG_STR_MCTP_MON_PRINT0      "MCTP Source TargetId Values:\r\n"
#define OOB_DBG_STR_MCTP_MON_PRINT1      " Physical Binding         Source TargetID   \r\n"
#define OOB_DBG_STR_MCTP_MON_PRINT2      "     PCIe                   0x%08x          \r\n"
#define OOB_DBG_STR_MCTP_MON_PRINT3      "     I2C                    0x%08x          \r\n"
#if F_OOB_LIB_I3C_SUPPORT
#define OOB_DBG_STR_MCTP_MON_PRINT4      "     I3C                    0x%08x          \r\n"
#endif



#define OOB_DBG_STR_MCTP_TYPE0_SNAP0     "MCTP: Module is not Initialized \r\n"
#define OOB_DBG_STR_MCTP_TYPE0_SNAP1     "MCTP: isInitialized=0x%x\r\n"
#define OOB_DBG_STR_MCTP_TYPE0_SNAP1_1   "MCTP: NumPhyTransportBinding=0x%x\r\n"
#define OOB_DBG_STR_MCTP_TYPE0_SNAP2     "MCTP: MctpPhysTransBindingType=0x%x, PrevSetEidInProg:DiscoveredFlag=0x%x, MctpTxMTUSize=0x%x, PhyTransportId=0x%x \r\n"
#define OOB_DBG_STR_MCTP_TYPE0_SNAP3     "MCTP: MctpMode=0x%x, StaticEidSupported=0x%x, DynamicallyAssign=0x%x, StaticEid=0x%x\r\n"
#define OOB_DBG_STR_MCTP_TYPE0_SNAP4     "MCTP: EID=0x%x, PhyTransportId=0x%x DiscNotifyRetryCnt=0x%x, MctpRxMTUSize=0x%x, mctpAddr=\r\n"
#define OOB_DBG_STR_MCTP_TYPE0_SNAP5     "MCTP: IsInUse=0x%x, IsErrNotReady=0x%x, CtrlMsgState=0x%x, MctpInstIdExpTimerId=0x%x\r\n"
#define OOB_DBG_STR_MCTP_TYPE0_SNAP6     "MCTP: MctpMsgTag=0x%x, MctpTagOwner=0x%x MctpAddr=\r\n"
#define OOB_DBG_STR_MCTP_TYPE0_SNAP9     "MCTP: MsgBuf=0x%x, MsgBufSize=0x%x MsgRespBuf=0x%x, MsgRespBufSize=0x%x\r\n"
#define OOB_DBG_STR_MCTP_TYPE0_SNAP10    "MCTP: UUID = %08x%08x%08x%08x\r\n"
#define OOB_DBG_STR_MCTP_TYPE0_SNAP11    "MCTP: MsgType = 0x%02x TransportBindingBitmap = 0x%02x\r\n"
#define OOB_DBG_STR_MCTP_TYPE0_SNAP12    "MCTP: NumAppsActive = 0x%02x\r\n"
#define OOB_DBG_STR_MCTP_TYPE0_SNAP13    "MCTP: MsgType = 0x%02x\r\n"
#define OOB_DBG_STR_MCTP_TYPE0_SNAP14    "MCTP: MctpCtrlMsgDiscNotifyTimerId=0x%x\r\n"

#if F_OOB_LIB_MCTP_RATE_LIMIT_SUPPORT
#define OOB_DBG_STR_MCTP_TYPE0_SNAP15    "MCTP: RateLimitFlags=0x%x, TxTimeWindow=0x%x, RxBufSize=0x%x, MaxRxRateLimit=0x%x\r\n"
#define OOB_DBG_STR_MCTP_TYPE0_SNAP16    "MCTP: MaxTxSupRateLimit=0x%x, MinTxSupRateLimit=0x%x, MaxTxSupBurstSize=0x%x, MinTxSupBurstSize=0x%x\r\n"
#define OOB_DBG_STR_MCTP_TYPE0_SNAP17    "MCTP: MaxTxPresentBurstSize=0x%x, MaxTxPresentRateLimit=0x%x\r\n"
#endif

#define OOB_DBG_STR_MCTP_CTRL_DISC_RETRY                "MCTP: Retry discNotify bindingIndex=0x%x, CtrlMsgState=0x%x, RetryCount=0x%x, DiscFlag=0x%x.\r\n"
#define OOB_DBG_STR_MCTP_CTRL_DISC_TIMER_STARTED        "MCTP: Timer started bindingIdx=0x%x, RetryCount=0x%x.\r\n"

#endif /* _MCTP_DEBUGSTRINGS_H_INCL */
