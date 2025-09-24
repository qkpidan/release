/**
 * @file mctpPcieiFwApi.h
 *
 * @brief   Interfaces between MCTP PCIe binding layer and Firmware
 *
 * @details This file defines the API and data structures between MCTP PCIe binding layer and Firmware.
 *
 * @copyright Copyright 2019-2020 Broadcom. Broadcom Confidential, all rights reserved.
 */

#ifndef _MCTP_PCIE_FW_API_H
#define _MCTP_PCIE_FW_API_H


/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */
 /**
 * @defgroup mctpPcieFwApi Interfaces between MCTP PCIe VDM binding layer and Firmware
 * @brief Definitions for API and Data Structures between MCTP PCIe VDM binding
 *        layer and Firmware.
 * @{
 **/
/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

/** PTR_MCTP_PCIE_FW_INIT_PARAMS is the place holder for any initialization parameters
  * required by MCTP PCIe Physical transport layer.*/
typedef PTR_MCTP_PCIE_INIT_PARAMS PTR_MCTP_PCIE_FW_INIT_PARAMS;

/** MCTP_PCIE_FW_INIT_PARAMS is the place holder for any initialization parameters
  * required by MCTP PCIe Physical transport layer.*/
typedef MCTP_PCIE_INIT_PARAMS MCTP_PCIE_FW_INIT_PARAMS;


#pragma pack(1)
/**
 * @brief     Function pointer of type FPTR_MCTP_PCIE_PKT_SEND_FUNC is used by Mctp
 *            PCIe binding layer to send a Mctp packet over PCIe vdm.
 *
 * @details   Firmware will register a function pointer of type
 *            FPTR_MCTP_PCIE_PKT_SEND_FUNC with the Mctp PCIe biding layer at the
 *            Start Of the Day (SOD) using mctpPcieiFwInterfaceReg() function.
 *
 * @note      This is an asynchronous interface and Mctp PCIe Binding layer shall
 *            not assume that the packet is sent until Firmware calls
 *            @ref mctpPcieiFwPktSendCompletion() with send status
 *            MCTP_SEND_STATUS_OK (@ref MCTP_SEND_STATUS). Firmware shall not
 *            call the @ref mctpPcieiFwPktSendCompletion() inline to this function call.
 *
 * @param[in]  PtrMctpPkt points to the message that needs to be sent. The message
 *             contains one Mctp packet with PCIe vdm header.
 * @param[in]  MctpPktsize is size in Bytes of the Mctp message pointed by PtrMctpPkt.
 * @param[in]  CompletionArg is the argument that needs to be sent while posting the
 *             completion status back to Mctp PCIe Binding layer using
 *             @ref mctpPcieiFwPktSendCompletion() function. Mctp PCIe Binding layer
 *             may use this argument to find the context of the packet that is sent.
 * @param[in]  ImmediateSend tells if the packet needs to be sent immediately on the
 *             physical medium inline to the function call.
 *
 * @note       Since FPTR_MCTP_PCIE_PKT_SEND_FUNC is an asynchronous interface, firmware may choose
 *             to defer sending the packet or may not send it inline to the function call.
 *             Sender Module can use ImmediateSend to instruct the firmware to send the packet
 *             on the physical medium inline to the function call. If ImmediateSend is set to 1
 *             and firmware can not send the packet immediately as it is busy sending another
 *             packet, then firmware needs to return MCTP_STATUS_BUSY ((@ref MCTP_STATUS)).
 *             It is recommended that sender module shall set ImmediateSend to 1 only for
 *             time-critical packets. For example, sender module shall set ImmediateSend
 *             to 1 for all responses of Mctp control messages. However, it shall not set
 *             ImmediateSend set to 1 for messages of types PLDM, BRCM VDM etc.
 * @todo       Make a sendflag of bit and use 1 bit for ImmediateSend.
 *
 * @retval    MCTP_STATUS_OK (@ref MCTP_STATUS)
 * @retval    MCTP_STATUS_BUSY (@ref MCTP_STATUS)
 * @retval    MCTP_STATUS_INVALID_PARAMS (@ref MCTP_STATUS)
 */
typedef MCTP_STATUS (* FPTR_MCTP_PCIE_PKT_SEND_FUNC)(PMCTP_U8 PtrMctpPkt, MCTP_U32 MctpPktsize, MCTP_U32 CompletionArg, MCTP_BOOL8 ImmediateSend);


/**
 * @brief     Function pointer of type FPTR_MCTP_PCIE_PHYS_TRANSPORT_ENABLE_FUNC is used by Mctp
 *            PCIe binding layer to enable MCTP PCIe Physical transport Medium..
 *
 * @details   Firmware will register a function pointer of type
 *            FPTR_MCTP_PCIE_PHYS_TRANSPORT_ENABLE_FUNC with the Mctp PCIe biding layer at the
 *            Start Of the Day (SOD) using mctpPcieiFwInterfaceReg() function.
 *
 * @param[in]  PtrMctpPcieFwInitParams contains initialization parameter that are required by
 *             MCTP PCIe Physical transport layer
 *
 * @retval    MCTP_STATUS_OK (@ref MCTP_STATUS)
 */
typedef MCTP_STATUS (* FPTR_MCTP_PCIE_PHYS_TRANSPORT_ENABLE_FUNC)(PTR_MCTP_PCIE_FW_INIT_PARAMS PtrMctpPcieFwInitParams);

/**
 * @brief   MCTP_PCIE_FW_INTERFACE structure contains function pointers that are used
 *          by the Mctp PCIe binding layer to communicate with Firmware PCIe VDM
 *          layer. Firmware needs to register the implementation of these function
 *          pointers with Mctp PCIe binding layer at Start Of the Day (SOD) using
 *          @ref mctpPcieiFwInterfaceReg() API.
 *
 * @note    This approach helps in keeping the Mctp PCIe interfaces common across
 *          different PCIe VDM implementations.
 *
 * @todo  MCTP_PCIE_FW_INTERFACE structure is the place holder for
 *        all interfacees between MCTP PCIe binding layer and
 *        Firmware. We shall keep on adding interfaces as we
 *        move to advance design phase and implementation.
 */
typedef struct _MCTP_PCIE_FW_INTERFACE
{
    FPTR_MCTP_PCIE_PKT_SEND_FUNC              FPtrMctpPciePktSendFunc;             /**< This function pointer is used to send a Mctp packet over PCIe vdm.*/
    FPTR_MCTP_PCIE_PHYS_TRANSPORT_ENABLE_FUNC FPtrMctpPciePhysTRansportEnableFunc; /**< MCTP Pcie Binding will call this interface to enable Physical Transport Medium.*/
} MCTP_PCIE_FW_INTERFACE, *PTR_MCTP_PCIE_FW_INTERFACE;


/**
 * @brief      mctpPcieiFwPktSendCompletion() is an API for the Firmware to post the
 *             completion status for a MCTP Packet sent over PCIe VDM.
 *
 * @param[in]  CompletionArg is the context sent by the MCTP PCIe VDM Transport binding layer
 *             when sending the packet using the function of type @ref FPTR_MCTP_PCIE_PKT_SEND_FUNC.
 *             Mctp PCIe Binding layer may use this argument to find the context
 *             of the packet that is sent.
 * @param[in]  PktSendStatus provides specific packet sent status(@ref MCTP_SEND_STATUS).
 *
 * @retval    MCTP_STATUS_OK (@ref MCTP_STATUS)
 */
MCTP_STATUS mctpPcieiFwPktSendCompletion(MCTP_U32 CompletionArg, MCTP_SEND_STATUS PktSendStatus);

/**
 * @brief      mctpPcieiFwPktRcv() is an API for the Firmware to forward the
 *             MCTP Packet received over the PCIe VDM physical transport layer.
 *
 * @param[in]  PtrMctpPciePkt is the pointer to the MCTP message received over
 *             PCIe VDM physical transport layer. The messgae  shall have entire
 *             MCTP message including PCIe VDM and Base MCTP header. MCTP PCIe
 *             binding Layer shall do its job by only looking  into PCIe VDM
 *             header and forward rest of the message to MCTP Core layer.
 * @param[in]  MctpPktsize is size in bytes of the message pointed to by
 *             PtrMctpPciePkt
 *
 * @note       mctpPcieiFwPktRcv() shall forward the message to MCTP Core layer
 *             inline to the function call after performing its designated job.
 *             mctpPcieiFwPktRcv() is an asynchronous interface for Firmware and
 *             PtrMctpPciePkt buffer won't be valid once the function call returns.
  */
void  mctpPcieiFwPktRcv(PMCTP_U8 PtrMctpPciePkt, MCTP_U16 MctpPktsize);

/**
  * @brief       mctpPcieiFwInterfaceReg() is the API function for Firmware to
  *              register all the MCTP PCIe functions with MCTP PCIe Binding layer.
  *
  * @param[in]   PtrMctpPcieInterface pointer of  PTR_MCTP_PCIE_INTERFACE.
  *
  * @retval      MCTP_STATUS_OK (@ref MCTP_STATUS)
  * @retval      MCTP_STATUS_MODULE_NOT_INITIALIZED (@ref MCTP_STATUS)
  */
MCTP_STATUS mctpPcieiFwInterfaceReg(PTR_MCTP_PCIE_FW_INTERFACE PtrMctpPcieInterface);

/**
  * @brief       mctpPcieiFwEnable() is the API function for Firmware to
  *              enable the MCTP PCIe Binding layer. This API should be called
  *              after Firmware registers all MCTP PCIe functions with MCTP PCIe
  *              Binding using @ref mctpPcieiFwInterfaceReg() API.
  * @retval      MCTP_STATUS_OK (@ref MCTP_STATUS)
  * @retval      MCTP_STATUS_MODULE_NOT_INITIALIZED (@ref MCTP_STATUS)
  */
MCTP_STATUS mctpPcieiFwEnable(void);

#pragma pack()

/** @} mctpPcieFwApi*/

#endif //_MCTP_PCIE_FW_API_H
