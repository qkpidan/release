/***************************************************************************
 *                                                                         *
 *  (c) 2021-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  ptraceDefs.h
 *          Title:  PTrace header file.
 *     Programmer:  Mahantesh Chikkanaragund
 *  Creation Date:  March 9, 2021
 *
 *  Version History
 *  ---------------
 *
 *  Date       Who       Description
 *  --------   -------   -------------------------------------------------------
 *  05/16/23   SS       DCSG01491398: CSET port of DCSG01478796: Remove redundant
 *                      Viking version registers
 *  02/15/23   SS       DCSG01385692: Add definitions for Viking version register
 *  10/22/21   MC       DCSG01052811: Update the Ptrace reserved register list
 *  03/09/21   MC       DCSG00831326: Initial version of Viking support for Atlas.
 *
 *
 * Description
 * ------------
 *  This header file contains PTrace related CLI commands and function declaration.
 *
 *-----------------------------------------------------------------------------
 */

#if !defined _PTRACE_DEFS_H
#define _PTRACE_DEFS_H

/* Station Register Address */
#define PEX_STATION_START_ADDR                              0x00100000  /* Station registers start offset from CHIME */
#define PEX_STATION_SIZE                                    0x00010000  /* Each Station Size */
#define PEX_STATION_PTRACE_IN_ADDR                          0x00004000  /* Offset of PTrace-In in each station */
#define PEX_STATION_PTRACE_OUT_ADDR                         0x00005000  /* Offset of PTrace-Out in each station */
#define MAX_LANES_PER_STN                                   0x10        /* Max lanes per station */

/* PEX PTrace Registers */
#define PTRACE_CONTROL_REG_ADDR_RANGE_MAX                   0x024C      /* Ptrace MAX Address range */

#define PTRACE_GLOBAL_CAPTURE_CONTROL_REG_EGRESS_SHIFT      0x10        /* Ptrace Egress Global capture */
                                                                        /* control starts at bit 16 of the register */
#define PTRACE_GLOBAL_CAPTURE_CONTROL_REG_MASK              0x1FF       /* PTrace Ingress and Egress index mask (bits 0-8) */

#endif /*_PTRACE_DEFS_H*/

