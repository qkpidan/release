/****************************************************************************
 *                                                                          *
 *  (c) 2010-2023 Broadcom. All Rights Reserved. Broadcom Confidential.     *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.    *
 *                                                                          *
 ****************************************************************************
 *           Name:  haliUtilities.h
 *          Title:  HAL Utility APIs.
 *     Programmer:  Saurabh B. Khanvilkar
 *  Creation Date:  May 05, 2010
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   ---------------------------------------------------------
 *  08/14/23  JA    DCSG01545671: CSET DCSG01519002: Move haliGetExecutionContext to
 *                                haliHealth.h and add API to get HW/FW SBR end address
 *  02/21/22  AD    DCSG01136176: Modified the usage of get secure mode API
 *  12/15/18  KF    PESX-800: Add haliGetSecureMode() to determine if running secure
 *  02/06/17  BP    SCGCQ01268727: Updated header for haliDwordSwapMemcpy().
 *  08/13/14  SVN   SCGCQ00738755: Copyright header updated.
 *  08/23/13  AKS   ER SCGCQ00418657: Updated doxygen documentation.
 *  02/11/11  KP    Added prototype for API and enum for execution context as a
 *                  part of SCGCQ00173359.
 *  05/05/10  SBK   Initial version.
 *
 *
 * Description
 * ------------
 *  This is the SDK header file for HAL utility APIs.
 *
 *  NOTE: Do not add any API or function in this file which internally invokes
 *        Flash or Thread-X OS routines. This is to avoid unintended dependency
 *        while linking HAL library to loader which breaks compilation.
 *---------------------------------------------------------------------------
 */

#if !defined HALIUTILITIES_H
#define HALIUTILITIES_H


/** @addtogroup haliUtilities  SDK Utility APIs
 *  @{
 */

/*
 * =============================================================================
 * API PROTOTYPES
 * =============================================================================
 */


/**
 * @Name: haliMemcpy()
 *
 * @Description: Memory  copy from source address to destination address. If the
 *               destination and source address are 4 byte aligned, and the size
 *               of  the  buffer is a multiple of 4, then a faster DWord copy is
 *               used. Otherwise a byte copy is done.
 *
 *
 * @param PtrDest Destination address of memory copy.
 * @param PtrSrc  Source address of memory to copy.
 * @param Size    Size in bytes to copy.
 *
 *
 ******************************************************************************/
void haliMemcpy( void *PtrDest, const void *PtrSrc, U32 Size );


/**
 * @Name: haliDwordSwapMemcpy()
 *
 * @Description: Copies 'nDwords' number of DWords from source to destination
 *               memory. Byte-order of each DWord is reversed while copying to
 *               destination.
 *
 * @param PtrDest Destination address
 * @param PtrSrc  Source address
 * @param nDwords Number of DWords to copy
 *
 * @note This function may be used when copying from register memory. Because
 *       optimizations in memcpy() from registers into memory that is not 32-bit
 *       aligned may result in register read boundary violations, it is
 *       important that a call to memcpy() is not used as part of this function.
 ******************************************************************************/
void haliDwordSwapMemcpy( PU32 PtrDest, PU32 PtrSrc, U32 nDwords );


/**
 * @Name: haliGetSbrEndLocation()
 *
 * @Description: Returns the end address of hardware and firmware SBR from the
 *               given SBR header
 *
 * @param[in]  PtrSbrHeader    - A valid pointer to the SBR header.
 *                               It could point to flash region or OCM
 *                               in which SBR image resides.
 * @param[out] PtrHwSbrEndAddr - Updates with the hardware SBR end address.
 *                               Passing NULL will skip the parameter update.
 * @param[out] PtrFwSbrEndAddr - Updates with the firmware SBR end address.
 *                               Passing NULL will skip the parameter update.
 *
 * @note If NULL is passed in the output parameter(s), then those parameters
 *       will not be updated by this function
 *
 * @note Caller of this function is required to pass a valid pointer to SBR
 *       header and validate the HW signatures of SBR
 *
 ******************************************************************************/
void haliGetSbrEndLocation(
            PTR_SBR_HEADER PtrSbrHeader,
            PU32 PtrHwSbrEndAddr,
            PU32 PtrFwSbrEndAddr
            );

/** @} */


#endif /* !defined HALIUTILITIES_H */


