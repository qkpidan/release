/***************************************************************************
 *                                                                         *
 *  (c) 2017 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  oemPcieVdmEcho.h
 *          Title:  Include file for the PCIe VDM Echo sample handler
 *     Programmer:  Sam Abu-Nassar
 *  Creation Date:  June 02, 2017
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  06/02/17  SAN   SCGCQ01356742: Initial version
 *
 *
 * Description
 * ------------
 *  The PCIe VDM Echo sample handler include file.
 *
 *-------------------------------------------------------------------------
 */

#if !defined _OEM_PCIE_VDM_ECHO_H
#define _OEM_PCIE_VDM_ECHO_H


#include "haliApi.h"


/**
 *
 * @Name: oemPcieVdmEchoRegister()
 *
 * @Description: Sample function to demonstrate registration of a callback
 *               function for reception of PCIe Vendor-Defined Message (VDM).
 *               The callback function is expected to implement an ECHO reply
 *               by returning a copy of the received payload back to the sender.
 *
 * @return HALI_PCIE_STATUS_SUCCESS on success or a HALI_PCIE_STATUS error code otherwise
 *
 * @note The HiNT corporation (owned by Broadcom/PLX Technology) vendor ID (3388h)
 *       is used for this specific echo message. This guarantees no conflict with
 *       other IDs.
 *
 *****************************************************************************/
HALI_PCIE_STATUS oemPcieVdmEchoRegister( void );


/**
 *
 * @Name: oemPcieVdmEchoCallback()
 *
 * @Description: Sample callback function to handle receipt of PCIe Vendor-Defined
 *               Message (VDM) using HiNT PCI vendor ID (3388h). The function will
 *               implement an ECHO reply by returning a corresponding VDM to the
 *               sender, containin a copy of the payload in the received VDM.
 *
 * @param PtrMsg Pointer to the received PCIe TLP message.
 * @param PayloadBytes The payload size in bytes
 *
 *****************************************************************************/
void oemPcieVdmEchoCallback( PTR_HALI_PCIE_MSG_RX_TLP PtrMsg, U32 PayloadBytes );


#endif  // !defined OEM_PCIE_VDM_ECHO_H
