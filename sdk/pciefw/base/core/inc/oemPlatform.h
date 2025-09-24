/***************************************************************************
 *                                                                         *
 *  (c) 2010-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  oemPlatform.h
 *          Title:  Header File for platform specific configuration,
 *     Programmer:  Tim Johnson
 *  Creation Date:  April 08, 2010
 *
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  06/02/22  AH    DCSG01147886: Increase stack size of MPI message handler
 *                  thread to support Certificate Provisioning
 *  06/20/17  KAM   SCGCQ01374584: Added PCIE_MSG_VDM_THREAD_PRIORITY
 *  05/10/17  DJG   SCGCQ01332193: Restored NetX and Telnet server support.
 *  03/31/17  BP    SCGCQ01289320: Added diag buff thread defines.
 *  09/13/16  BP    SCGCQ00897915: Increased size of MPI thread stack.
 *  03/31/16  BP    SCGCQ01046333: Removed SSPT thread defines.
 *  06/15/15  MJK   SCGCQ00873310: Add MPI messaging thread parameters
 *  08/19/14  JAS   SCGCQ00747404: Move SCE_DISCOVERY_THREAD_STACK_SIZE
 *                  definition to oemPlatform.h
 *  08/11/14  SVN   SCGCQ00738753: Copyright header updated.
 *  01/29/14  DJG   Added conditional for reporting the Enclosure Logical
 *                  ID in VPD page 83 (SCGCQ00606331).
 *  05/21/13  KAM   Added conditional for STP Initiator support (SCGCQ00380923)
 *  04/29/12  JM    Added Istwi Packet Thread Priority and Preemption Threshold.
 *  04/02/12  GF    SCGCQ00171081: Added cable management thread macros.
 *  03/16/12  KAM   Added power management thread parameters
 *  12/22/11  MPB   SCGCQ00223892: Added defines for USB thread priority and
 *                  preemption threshold.
 *  05/23/11  VCP   SCGCQ00180346: Moved broadcast processing to thread and
 *                  added support for logical phys in broadcast processing.
 *  02/22/11  DC    Added Threadx Timer Stack Size (SCGCQ00172401)
 *  10/18/10  NG    Ported SCGCQ00128287 to Cobra.(Imported to cobra from
 *                  bobcat.)
 *  04/08/10  TJ    Initial version. Moved thread priority definitions to an OEM
 *                  accessible header file. (SCGCQ00128287)
 *
 * Description
 * ------------
 *  This include file contains platform specific configuration information.
 *
 *-------------------------------------------------------------------------
 */
#ifndef _OEM_PLATFORM_H
#define _OEM_PLATFORM_H


/******************************************************************************/
/*                        Thread Priorities                                   */
/******************************************************************************/

#define DIAG_BUFF_THREAD_PRIORITY           (31)
#define SES_UPDATE_THREAD_PRIORITY          (31)
#define CLI_THREAD_PRIORITY                 (31)
#define WD_THREAD_LOW_PRIORITY              (31)
#define TELNET_THREAD_PRIORITY              (30)
#define NETX_IP_THREAD_PRIORITY             (31)
#define POWERMGMT_THREAD_PRIORITY           (31)
#define CABLE_MGMT_THREAD_PRIORITY          (31)
#define ISTWI_PKT_THREAD_PRIORITY           (31)
#define MPI_MSG_HLR_THREAD_PRIORITY         (31)
#define PCIE_MSG_VDM_THREAD_PRIORITY        (31)

/******************************************************************************/
/*                        Thread Preemption Thresholds                        */
/******************************************************************************/

#define DIAG_BUFF_THREAD_PREEMPT_THRESH     (31)
#define SES_UPDATE_THREAD_PREEMPT_THRESH    (31)
#define CLI_THREAD_PREEMPT_THRESH           (31)
#define WD_THREAD_LOW_PREEMPT_THRESH        (31)
#define TELNET_THREAD_PREEMPT_THRESH        (30)
#define NETX_IP_PREEMPT_THRESH              (31)
#define POWERMGMT_PREEMPT_THRESH            (31)
#define CABLE_MGMT_THREAD_PREEMPT_THRESH    (31)
#define ISTWI_PKT_PREEMPT_THRESH            (31)
#define MPI_MSG_HLR_THREAD_PREMPT_THRESH    (31)

/******************************************************************************/
/*                        Threadx RTOS Customization                          */
/******************************************************************************/

/** Threadx RTOS Timer Stack Size */
#define OEM_THREADX_TIMER_STACK_SIZE            (1*1024)


/* To Export CSR, FW calls mbedtls_x509write_csr_der() to
 * write a CSR to a DER structure.
 * MbedTLS library call mbedtls_x509write_csr_der() is
 * consuming additional stack of ~3K.
 * For smaller stack size, call to mbedtls_x509write_csr_der()
 * causes stack overflow.
 */

/** Stack size of MPI message handler thread */
#define MPI_MSG_HLR_THREAD_STACK_SIZE           (5*1024)

#endif

