/***************************************************************************
 *                                                                         *
 *  (c) 2022 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name: ldrFault.h
 *          Title: Fault codes for FW Loader
 *     Programmer: Jaideep Aswal
 *  Creation Date: November 24, 2022
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ----  -------------------------------------------------------
 *  11/24/22  JA    DCSG01335158: Initial version
 *
 *
 * Description
 * ------------
 * This file defines the different fault codes used by FW Loader.
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _LDR_FAULT_H
#define _LDR_FAULT_H

/**
 * SDK defines a range of Fault codes from 0x0000 - 0xFFFF.
 *
 * Out of which, 0x0000 - 0xBFFF and 0xFFF0 - 0xFFFF is reserved for Broadcom
 * usage and 0xC000 - 0xFFEF for OEMs.
 *
 * The Security Fault Codes starts from 0x7000 and below is the range of the
 * security fault codes defined for each FW layer:
 *
 *    ----------------------------------
 *   | Fault Codes Range |   FW Layer   |
 *   | ---------------------------------|
 *   | 0x7000 - 0x70FF   |   Main FW    |
 *   | 0x7100 - 0x71FF   |   FMC        |
 *   | 0x7200 - 0x72FF   |   FW loader  |
 *   | 0x7300 - 0x73FF   |   SMM        |
 *    ----------------------------------
 *
 */

/** ARM library call for stack and heap setup */
#define LDR_FAULT_RT_MISC_CALL              (0x7200)

/** Unexpected Data Abort */
#define LDR_FAULT_UNEXP_DATA_ABORT          (0x7201)



/* Function Prototype */

/**
 *
 * @Name:   loaderFault()
 *
 * @Description: This function is called by the loader when it
 *               detects a fault that cannot be recovered.
 *
 * @param FaultCode - Type of fault detected
 *
 *****************************************************************************/
void loaderFault( U32 FaultCode );

#endif  //#ifndef _LDR_FAULT_H
