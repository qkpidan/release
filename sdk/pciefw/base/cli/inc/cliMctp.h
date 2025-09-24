/***************************************************************************
 *                                                                         *
 *  (c) 2017-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliMctp.h
 *          Title:  Command Line Interface - Mctp CLI header file.
 *     Programmer:  Vishwanath Hosur Mayi Gowda
 *  Creation Date:  Oct 11, 2017
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who     Description
 *  --------  ------- -------------------------------------------------------
 *  11/03/22  PRV     DCSG01352552: MCTP Page Id moved to haliMfgConfig.h
 *  02/03/22  KB      DCSG01078506: Removed unused MCTP CLI cmd to print queue
 *                    elements
 *  12/29/21  MS      DCSG01108067: Added MCTP config page numbers
 *  12/21/21  KB      DCSG01101836: Use binding type definition from OOB library
 *  10/29/21  KB      DCSG01070402: Enable MCTP CLI for OOB based MCTP-I2C
 *  02/25/21  KB      DCSG00916663: Added macros for max num of parameters
 *  02/07/21  KB      DCSG00832103: Added MCTP over I2C command support
 *  01/06/21  MS      DCSG00382631: Added MCTP command support
 *  12/09/20  MS      DCSG00382633: Added function for printing MCTP response over PCIe VDM
 *  07/26/17  VHM     SCGCQ01473057: Initial version for Mctp for Atlas.
 *
 *
 * Description
 * ------------
 *  This header file contains MCTP related CLI commands and function declaration.
 *
 *-----------------------------------------------------------------------------
 */

#if !defined _CLI_MCTP_H
#define _CLI_MCTP_H

/* Include Files */
#include "haliApi.h"
#include "oobUtilsiApi.h"
#include "mctpiApi.h"
#include "cliCore.h"
#include "cliCommon.h"

/* MCTP Cli string definitions */
#define MCTP_RXQ_STRING "rxq"
#define MCTP_TXQ_STRING "txq"
#define MCTP_REQ_STRING "req"
#define MCTP_CMD_STRING "cmd"

/* MCTP Dummy IDs for MCTP CLI Test/Verification */
#define MCTPCLI_TEST_EID                 0x0A      /* Endpoint Id for testing purpose */
#define MCTPCLI_TEST_DST_ID              0x05      /* Destination Endpoint ID*/
#define MCTPCLI_TEST_SRC_ID              0x06      /* Source Endpoint ID */

/* Macros for max number of parameters
 * We need only 6 parameters for raw data and I2C commands
 * For PCIe VDM in command select mode, we need to add 2 more
 * parameters - Requester ID and Target ID - making the total
 * number to 8.
 */
#define MCTPCLI_MAX_NUM_PARAM_RAW_DATA_AND_I2C      (0x6)
#define MCTPCLI_MAX_NUM_PARAM_CMD_SELECT_PCIE_VDM   (0x8)

/* Macros for test loop count */
#define MCTPCLI_TEST_MIN_LOOPCOUNT       1
#define MCTPCLI_TEST_MAX_LOOPCOUNT       100

/* I2C address needed to register I2C channel as slave*/
#define MCTPCLI_TEST_I2C_ADDRESS                       ( 0xAA )

/* Out of the 5 MCTP control commands supported by MCTP CLI
 * we need max data payload of 2 bytes for set EID command
 */
#define MCTPCLI_MAX_I2C_DATA_PAYLOAD_SIZE               ( 0x02 )

/* PEC Byte Size */
#define MCTPCLI_SIZE_OF_PEC_BYTE                        ( 0x01 )

/**
 * @Name:   cliMctpInit()
 *
 * @Description: This function initializes MCTP test harness. It allocates
 *               memory buffers and registers slave ISTWI channels for
 *               receiving MCTP test commands.
 * @param[in]    PtrCliCmdList - Pointer to the CLI Command List
 *               structure.
 *****************************************************************************/
void cliMctpInit( PTR_CLI_CMD_LIST PtrCliCmdList );


/**
 *
 * Function:   cliMctpPrintQueueElem()
 *
 * Purpose:    Print out the queue elements of the TX or RX queue
 *
 * @param[in]  PtrSessionInfo - Pointer to the CLI session information
 *                              structure.
 *
 * @return     Result of command execution.
 *
******************************************************************************/
CLI_STATUS cliMctpPrintQueueElem( PTR_CLI_SESSION_INFO PtrSessionInfo );


/**
 * @Name:   cliMctpPcieTestPrintRsp()
 *
 * @Description: Print response packet payload if request was sent and response is expected.
 *
 * @param[in]   PtrPkt  Pointer to a response packet.
 * @param[in]   PktLen  Packet length
 * @param[in]   PtrSessionInfo  Pointer to the CLI session information structure.
 *
 *
 *******************************************************************************************/
VOID cliMctpPcieTestPrintRsp(void * PtrPkt, U32 PktLen, PTR_CLI_SESSION_INFO PtrSessionInfo);


/**
 * @Name:   cliMctpVerifyRsp()
 *
 * @Description: Verifies Response packet/payload as per command number
 *
 * @param[in]   BindingType     MCTP binding type (I2C or PCI)
 * @param[in]   PtrSessionInfo  Pointer to the CLI session information structure.
 * @param[in]   PtrPkt          Pointer to a response packet.
 * @param[in]   PktLen          Packet length
 *
 * @return      Result of command execution.
 *
 *******************************************************************************************/
CLI_STATUS cliMctpVerifyRsp(MCTP_PHYS_TRANSPORT_BINDING_TYPE BindingType,
             PTR_CLI_SESSION_INFO PtrSessionInfo, void * PtrPkt, U32 PktLen);


/**
 * @Name:   cliMctpCreateReqCmd()
 *
 * @Description: Creates Request packet/payload as per command number (input parameter)
 *
 * @param[in]   BindingType     MCTP binding type (I2C or PCI)
 * @param[in]   CmdNum          Request command number
 * @param[in]   PtrSessionInfo  Pointer to the CLI session information structure.
 * @param[in]   PtrData         Pointer to a request packet.
 * @param[in]   PtrDataLen      Packet length
 *
 *******************************************************************************************/
VOID cliMctpCreateReqCmd(MCTP_PHYS_TRANSPORT_BINDING_TYPE BindingType, U32 CmdNum,
              PTR_CLI_SESSION_INFO PtrSessionInfo,  PU8 *PtrData, PU32 PtrDataLen );

/**
 *
 * @Name:   cliMctpCmdProcess()
 *
 * @Description:    This CLI function sends the MCTP packet through ISWTI channel,
  *                 process the MCTP packet, and receives the packet through ISWTI channel.
 *                  It accepts the MCTP packet for both the binding type.
 *                  This function uses the actual physical interface.
 *
 * @param[in]       PtrSessionInfo  Pointer to the CLI session information
 *                  structure.
 *
 * @return          Result of command execution.
 *
 * @note This function is just to test the MCTP request response in firmware.
 *
 *****************************************************************************/
CLI_STATUS cliMctpCmdProcess( PTR_CLI_SESSION_INFO PtrSessionInfo );


#endif /*_CLI_MCTP_H*/

