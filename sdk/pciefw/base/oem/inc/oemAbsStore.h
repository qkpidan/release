/***************************************************************************
 *                                                                         *
 *  (c) 2012-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name: oemAbsStore.h
 *          Title: OEM Specific Abstract Storage Handling
 *     Programmer: Lita Page
 *  Creation Date: Jan 18, 2012
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  05/24/19  PU        PEXSW-1203: Add doxygen module description.
 *  08/13/14  SVN       SCGCQ00738755: Copyright header updated.
 *  07/19/13  AKS       ER SCGCQ00418657: Updated doxygen documentation.
 *  02/22/12  APP       SCGCQ00243012: Fixed doxygen warnings
 *  01/18/12  LMP       Initial version
 *
 *
 * Description
 * ------------
 * This source file and corresponding header file provide a means to redirect
 * access to the manufacturing image to either a different address space in
 * flash or an alternate storage device.
 *
 * The APIs in this file cannot be changed.  The HAL is dependent on these
 * interface definitions.
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _OEMABSSTORE_H
#define _OEMABSSTORE_H



/** @addtogroup oemAbstractStorageIntf OEM Abstract Storage Interface
 *
 *  Provides API that redirect access to manufacturing image to a different
 *  address space in flash or an alternate storage device.
 *
 *   @{ */

/**
 * @Name:  oemAbsStoreInitialize()
 *
 * @Description:   Initialize the persistent and manufacturing
 *                 configuration regions
 *
 * @return #HALI_CFG_STATUS: The return status of the request
 *
 *****************************************************************************/
HALI_CFG_STATUS oemAbsStoreInitialize( void );


/**
 * @Name:                oemAbsStoreCfgReadBuffered()
 *
 * @Description:         Read data from a specific configuration region
 *
 * @param CfgRegion :     The #HALI_CFG_REGION_TYPE region to read from
 * @param PageId :        The PageId to read
 * @param OffsetRdFlag :  Passed down from the buffered read API
 *                       ( Visible Header + Page Data ) - If RdFlag is set as
 *                       #HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR
 *                       ( Page Data ) - If RdFlag is set as
 *                       #HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR
 * @param PtrCfgPage : A pointer to the buffer to store the page read.
 * @param BufferSize : The size of the read buffer
 * @param PtrActualPageLength :  This is an OUT argument. Length of the actual
 *                       user data in the page. The length does NOT include the
 *                       length of visible header.
 * @return #HALI_CFG_STATUS :   The return status for the read request
 *
 *****************************************************************************/
HALI_CFG_STATUS oemAbsStoreCfgReadBuffered( HALI_CFG_REGION_TYPE CfgRegion,
                                            HALI_CFG_PAGE_ID PageId,
                                            HALI_CFG_PAGE_RD_OFFSET_AND_FLAG OffsetRdFlag,
                                            PU8 PtrCfgPage,
                                            U32 BufferSize,
                                            PU32 PtrActualPageLength);

/** @} */
#endif

