/***************************************************************************
 *                                                                         *
 *  (c) 2009-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesTraceDebugStrings.h
 *          Title:  SAS Expander Firmware SES Debug and Print routines
 *     Programmer:  Brett Henning
 *  Creation Date:  May 20, 2009
 *
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  01/16/24  GS    DCSG01639717: Added trace for SES element page processing
 *  11/23/23  GS    DCSG01607181: Modified traces for SES element count verification
 *  10/24/23  GS    DCSG01549165: Added traces for SES element count verification
 *  05/17/21  ASV   DCSG00954233: CSET of  DCSG00245649: Trace Buffer Module
 *                  Integration (MPT/ SES GENERIC).
 *  04/26/16  BP    SCGCQ01049484: Added SES_TRACE_STR_DEVICE_ENABLE
 *  04/26/16  BP    Initial version for Dragon adapted from Cub
 *
 * Description
 * ------------
 * This file contains SES debug and print strings
 *
 *-------------------------------------------------------------------------
 */

#ifndef SES_TRACEDEBUGSTRINGS_H_INCL
#define SES_TRACEDEBUGSTRINGS_H_INCL

 /* Note: the content of this file should not be used directly.  The build process
  * uses this to create sesTraceDebug.c and sesTraceDebug.h, which should be used.
  *
  * These should be used like this: SES_TRACE4_MACRO(SES_TRACE_STR_STARTIO, SES_TRACE_IOPATH_MED,
  * ((DevHandle << 16) | Mid), ptrDevice->Flags.Word, cdb, lba );
  *
  * NOTE: ALL constants MUST start with SES_TRACE_STR_ in order to be used for
  * sesTraceDebug.c/sesTraceDebug.h
 */
#define SES_TRACE_STR_TIMESTAMP            "[%d:%d]: "
#define SES_TRACE_STR_SEND_DIAG_CMD        "Send Diagnostic command for Page 0x%02x\r\n"
#define SES_TRACE_STR_RECV_DIAG_CMD        "Recv Diagnostic command for Page 0x%02x\r\n"
#define SES_TRACE_STR_CNTRL_DIAG_REQ       "Control Element 0x%08x requested for Element Type 0x%02x, Index 0x%02x\r\n"
#define SES_TRACE_STR_DEVICE_ENABLE        "SESInit error: Cannot enable both DEVICE SLOT and ARRAY DEVICE concurrently.\r\n"
#define SES_TRACE_STR_SES_THREAD_ERR       "SESInit: Thread Create Error RC = %x\r\n"
#define SES_TRACE_STR_SCSI_SES_STATUS_POS  "SCSI_SES_GENERIC Status = %x Position = %x Target Id = %x\r\n"
#define SES_TRACE_STR_SES_SCSI_RETURN_POS  "SCSI_SES_GENERIC returning at Position = %x Target Id = %x\r\n"
#define SES_TRACE_STR_SES_PARSE_ELEM_PAGE  "Error(0x%x) in parsing SES page(0x%x)\r\n"
#define SES_TRACE_STR_SES_PARSE_MFG_PAGE   "Error(0x%x) in SES elements count calculation for page(0x%x)\r\n"
#define SES_TRACE_STR_SES_MFG_PAGE_ELEMENT "Error: Inconsistent Data found in PageID = 0x%x, Verification of the contents is needed in this page\r\n"
#define SES_TRACE_STR_PAGE_LENGTH_ERR_ELEM "Error: Page Elem data length mismatch: Page ID = 0x%x Page Length = 0x%x Calculated Page Length = 0x%x\r\n"
#define SES_TRACE_STR_PAGE_LENGTH_ERR_HDR  "Error: Page Elem HDR length mismatch: Page ID = 0x%x Page Length = 0x%x Calculated Header Length = 0x%x\r\n"
#endif /* SES_TRACEDEBUGSTRINGS_H_INCL*/
