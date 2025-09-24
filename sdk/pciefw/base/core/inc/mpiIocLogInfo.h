/***************************************************************************
 *                                                                         *
 *  (c) 2015-2016 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  mpiIocLogInfo.h
 *          Title:  MPI IOCLogInfo Header
 *     Programmer:  Joshua Cahill
 *  Creation Date:  30 December 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------
 *  01/11/16  JTC   SCGCQ00897913: Added Config Page related IOCLogInfo codes.
 *  12/30/15  JTC   SCGCQ00896528: Initial version
 *
 * Description
 * ------------
 *  This file contains the defines necessary for the IOCLogInfo field in MPI
 *  Replies.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _MPI_IOCLOGINFO_H
#define _MPI_IOCLOGINFO_H

/** The below defines were copied over to match the IOCLogInfos from IT FW in
 *  this FW.  There are a lot of codes and defines that are not needed here.
 *  So only what is needed is being copied over because:
 *  - It is easier to indicate to never change a define name or value here.
 *  - It is easy to add a comment in every small location to indicate to never
 *    add any new #defines.
 *  - Devs tend to skip over file headers, so warnings are likely to go
 *    unnoticed.
 *  - The tech writiers would have a hard time figure out which defines are
 *    used.
 *  - Simply #if-ing out the unnused #defines would make the document less
 *    useful.
 *  */
/**
 * IOC_LOGINFO_ORIGINATOR defines.  MUST MATCH THE CONTROLLER!
 */
#define IOC_LOGINFO_ORIGINATOR_IOP                      (0x00000000)
#define IOC_LOGINFO_ORIGINATOR_PL                       (0x01000000)
#define IOC_LOGINFO_ORIGINATOR_IR                       (0x02000000)
#define IOC_LOGINFO_ORIGINATOR_MASK                     (0x0F000000)
/**
 * LOGINFO_CODE defines.  MUST MATCH THE CONTROLLER!
 */
#define IOC_LOGINFO_CODE_MASK                           (0x00FF0000)
#define IOC_LOGINFO_CODE_SHIFT                          (16)
/**
 * Defines for convenience.  MUST MATCH THE CONTROLLER!
 */
#define IOC_LOGINFO_PREFIX_IOP      ((MPI2_IOCLOGINFO_TYPE_SAS << MPI2_IOCLOGINFO_TYPE_SHIFT) | IOC_LOGINFO_ORIGINATOR_IOP)
#define IOC_LOGINFO_PREFIX_PL       ((MPI2_IOCLOGINFO_TYPE_SAS << MPI2_IOCLOGINFO_TYPE_SHIFT) | IOC_LOGINFO_ORIGINATOR_PL)
#define IOC_LOGINFO_PREFIX_IR       ((MPI2_IOCLOGINFO_TYPE_SAS << MPI2_IOCLOGINFO_TYPE_SHIFT) | IOC_LOGINFO_ORIGINATOR_IR)

/**
 * IocLogInfo codes.  MUST MATCH THE CONTROLLER!
 */
#define IOP_LOGINFO_CODE_CONFIG_INVALID_PAGE_RT         (0x00030100) /**< Route table entry was not found. The lowest eight bits represent the page type. */
#define IOP_LOGINFO_CODE_CONFIG_INVALID_PAGE_DEFAULT    (0x00030700) /**< Default page was not found. */
#define PL_LOGINFO_CODE_CONFIG_INVALID_PAGE_NO_DEV      (0x000F0400) /**< No device found. */
#define PL_LOGINFO_CODE_CONFIG_INVALID_PAGE_FORM        (0x000F0500) /**< Invalid form. */
#define PL_LOGINFO_CODE_CONFIG_INVALID_PAGE_PHY         (0x000F0600) /**< Invalid phy. */
#define PL_LOGINFO_CODE_IO_EXECUTED                     (0x00140000) /**< Aborted I/O is submitted to the hardware. */
#define PL_LOGINFO_CODE_IO_NOT_YET_EXECUTED             (0x00130000) /**< Aborted I/O from a pending queue and is not yet submitted to the hardware. */

#endif /* _MPI_IOCLOGINFO_H */


