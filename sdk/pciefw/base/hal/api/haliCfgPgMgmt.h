/***************************************************************************
 *                                                                         *
 *  (c) 2008-2020 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliCfgPgMgmt.h
 *          Title:  Config Page Management Interface
 *     Programmer:  Anand Pande
 *  Creation Date:  May 14, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -----     ----------------------------------------------------
 *  04/25/20  JA        DCSG00118336: Added code for UDR
 *  01/05/20  KF        PEXSW-1453: Add define for Unit Data region
 *  05/29/19  VP        PEXSW-1204: Add Doxygen module description
 *  11/10/16  BP        SCGCQ01092266: Added HALI_CFG_DEFAULT_VAL
 *  08/29/16  BP        SCGCQ01170352: Updated Doxygen for Atlas
 *  02/16/16  KAM       SCGCQ01031004: Remove haliCfgWriteMfgRegion() as
 *                      part of removing the mfg region.
 *  02/24/15  KAM       Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains API declarations for accessing Config Page Management
 *  Module
 *
 **************************************************************************/


#ifndef _HALI_CFG_PG_MGMT_H
#define _HALI_CFG_PG_MGMT_H

/** @addtogroup haliCfgPgMgmt Config Page Management API
 *
 * Config Page Management API provides the structures and functions
 * necessary to access Config Page Management Module
 *
 *  @{ */

/** This define is used in config page buffered read API. This flag helps
 *  user to specify he does not want visible header as part of data.
 *  Note:
 *  If user does not want visible header then offset will be referenced from
 *  page data.
 */
#define HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR     (0x0)


/** This define is used in config page buffered read API. This flag helps
 *  user to specify he wants visible header as part of data.
 *  Note:
 *  If user wants visible header as part of data then offset will also be
 *  referenced from visible header.
 */
#define HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR     (0x1)

/** The region types for the various flash regions that have been defined.
 *  Broadly, there're 3 types: MANUFACTURING, PERSISTENT and UNIT SPECIFIC.
 *  MANUFACTURING is a Read Only region while PERSISTENT is Read/Write-able.
 *  UNIT SPECIFIC is written at manufacturing time and is Read Only to FW.
 *  PERSISTENT region is divided in 2 regions (1 and 2). At any time, only one
 *  of the two PERSISTENT regions is valid. The division of PERSISTENT region
 *  into 2 regions is transparent to user. Also, which of the two Persistent
 *  regions (1 or 2) is valid, is unknown to user.
 *  ANY_REGION is used to read MFG first, then USD and PERSISTENT region at last.
 *  ANY_DFAULT_REGION is used to read MFG first and then USD.
 *  Any other region is considered INVALID.
 */
typedef enum _HALI_CFG_REGION_TYPE
{
    HALI_CFG_ANY_REGION          = (0x00), /**< Any flash region.*/
    HALI_CFG_MFG_REGION          = (0x10), /**< Manufacturing region.*/
    HALI_CFG_PERSISTENT_REGION   = (0x20), /**< Persistent region.*/
    HALI_CFG_USD_REGION          = (0x30), /**< Unit Specific Data region */
    HALI_CFG_ANY_DEFAULT_REGION  = (0x40), /**< Any Default region */
    HALI_CFG_INVALID_REGION      = (0xff)  /**< Invalid region.*/
} HALI_CFG_REGION_TYPE;

/** The return status defintions for most haliCfg() functions */
typedef enum _HALI_CFG_STATUS
{
    HALI_CFG_SUCCESS                  = (0x00), /**< Operation successful.*/
    HALI_CFG_MEDIA_ERROR              = (0x01), /**< Media error.*/
    HALI_CFG_INIT_NOT_DONE            = (0x02), /**< Not initialized.*/
    HALI_CFG_OUT_OF_SPACE             = (0x03), /**< Out of space.*/
    HALI_CFG_BAD_CHECKSUM             = (0x04), /**< Bad checksum.*/
    HALI_CFG_PAGE_NOT_FOUND           = (0x05), /**< Page not found.*/
    HALI_CFG_NOT_DWORD_MULTIPLE       = (0x06), /**< Size not multiple of dword size.*/
    HALI_CFG_READ_ONLY_REGION         = (0x07), /**< Region is read only.*/
    HALI_CFG_INVALID_PAGE_LENGTH      = (0x08), /**< Invalid page length.*/
    HALI_CFG_BAD_PTR                  = (0x09), /**< Bad pointer.*/
    HALI_CFG_PACK_REQUIRED            = (0x10), /**< Packing required.*/
    HALI_CFG_INVALID_REGION_TYPE      = (0x11), /**< Invalid region type.*/
    HALI_CFG_NONEXISTANT_PAGE         = (0x12), /**< Page does not exist.*/
    HALI_CFG_INVALID_REGION_LENGTH    = (0x13), /**< Region length is invalid.*/
    HALI_CFG_OVERFLOW                 = (0x14), /**< Overflow occurred.*/
    HALI_CFG_INVALID_OFFSET           = (0x15), /**< Invalid offset.*/
    HALI_CFG_PAGE_ALREADY_EXISTS      = (0x16), /**< Page already exists.*/
    HALI_CFG_REGION_HEADER_INVALID    = (0x17), /**< The region header is bad */
    HALI_CFG_DEFAULT_VAL              = (0x18)  /**< True value unavailable; default used */
} HALI_CFG_STATUS;

/** Page Id of the configuration page. */
typedef U16     HALI_CFG_PAGE_ID;

/** Part of the Config page header which is set by the user */
typedef struct _HALI_CFG_PAGE_VISIBLE_HEADER
{
    U16               PageLength; /**< 16bit length (multiple of 4) of page */
    HALI_CFG_PAGE_ID  PageId;     /**< Unique ID to identify the page */
} HALI_CFG_PAGE_VISIBLE_HEADER, *PTR_HALI_CFG_PAGE_VISIBLE_HEADER;

/** User cares (& knows) only about the Visible Header & the Data */
typedef struct _HALI_CFG_USER_PAGE
{
    HALI_CFG_PAGE_VISIBLE_HEADER  VisibleHdr;  /**< Visible header. */
    U8                            PageData[4]; /**< Page Data (DWord aligned) */
} HALI_CFG_USER_PAGE, *PTR_HALI_CFG_USER_PAGE;


/** The types of finding a page */
typedef enum _HALI_CFG_FIND_TYPE
{
    HALI_CFG_FIND_FIRST, /**< Find the first matching page */
    HALI_CFG_FIND_LAST   /**< Find the last matching page */
} HALI_CFG_FIND_TYPE;


/** Structure for config page read offset and page read flag. */
typedef struct _HALI_CFG_PAGE_RD_OFFSET_AND_FLAG
{
    /** Offset from where data in config page should be read. */
    U32 Offset :30;

    /** Flag helps user to specify whether they want visible header as part of
     *  data or not. This flag can take following values:
     *   - HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR
     *   - HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR
     *  Note:
     *  If user wants visible header as part of data then offset will also be
     *  referenced from visible header.
     *  If user does not want visible header then offset will be referenced from
     *  page data.
     */
    U32 RdFlag   :2;
}HALI_CFG_PAGE_RD_OFFSET_AND_FLAG, *PTR_HALI_CFG_PAGE_RD_OFFSET_AND_FLAG;


/**
 *
 * @Name:                haliCfgPageLock()
 *
 * @Description:         This API locks config page access for a thread till it
 *                       calls haliCfgPageUnlock(). This API if used provides
 *                       additional protection from concurrent access for config
 *                       page read API, which returns flash page data pointer
 *                       (haliCfgRead).
 *                       All other threads waiting for config page read/write/
 *                       delete operation will wait till lock owner thread calls
 *                       haliCfgPageUnlock().
 *
 * @note Before calling API haliCfgRead() user should
 *        additionally call haliCfgPageLock() to make sure that
 *        the page data pointer is valid (while using it to read
 *        the page data). Once user copies all the page data in
 *        its buffers, haliCfgPageUnlock() should be called.
 *        Calling unlock API will allow other threads to use
 *        config page data read/write/delete APIs (as these APIs
 *        acquires lock). This API should not be called from ISR
 *        context. Not calling haliCfgPageUnlock() after
 *        acquiring lock, can lead to blockage of config page
 *        services for applications.
 *
 *****************************************************************************/
void haliCfgPageLock( void );


/**
 *
 * @Name:                haliCfgPageUnlock()
 *
 * @Description:         This API unlocks config page access for a thread.
 *                       All other threads waiting for config page read/write/
 *                       delete operation can now get scheduled.
 *
 * @note Before calling API haliCfgRead() user should
 *        additionally call haliCfgPageLock() to make sure that
 *        the page data pointer is valid (while using it to read
 *        the page data). Once user copies all the page data in
 *        its buffers, haliCfgPageUnlock() should be called.
 *        Calling unlock API will allow other threads to use
 *        config page data read/write/delete APIs (as these APIs
 *        acquires lock). This API should not be called from ISR
 *        context. Not calling haliCfgPageUnlock() after
 *        acquiring lock, can lead to blockage of config page
 *        services for applications.
 *
 *****************************************************************************/
void haliCfgPageUnlock( void );


/**
 *
 * @Name:                haliCfgReadBuffered()
 *
 * @Description:         Reads the data from the config page and
 *                       copies the contents of the config page into user
 *                       supplied buffer.
 *
 *                       This function calls the oem abstract storage
 *                       buffered read routine, which allows the oem to
 *                       determine which storage and/or location in flash
 *                       to read the page.
 *
 * @param Region         The #HALI_CFG_REGION_TYPE region to read from.
 * @param PageId         The PageId to read.
 * @param OffsetRdFlag   OffsetRdFlag.RdFlag - If user wants visible
 *                       header as part of data. This field also affects
 *                       offset calculation, described below.
 *                       - OffsetRdFlag.Offset: Offset for
 *                       ( Visible Header + Page Data ) - If RdFlag is set as
 *                       #HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR
 *                       - ( Page Data ) - If RdFlag is set as
 *                       #HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR
 *                       - If visible header is requested offset will be
 *                       referenced from visible header start otherwise it will
 *                       be referenced from page data start.
 *                       - Note: For common scenario, set both fields in
 *                               OffsetRdFlag to 0. It will read from
 *                               offset 0 and data returned will not include page
 *                               visible header.
 * @param PtrConfigDataBuffer  Pointer to the user supplied buffer where the
 *                       data from the config page will be copied.
 * @param BufferLength   Length of the user supplied buffer.
 * @param PtrActualPageLength   This is an OUT argument. Length of the actual
 *                       user data in the page. The length does NOT include the
 *                       length of visible header. The argument is optional and
 *                       can be set to NULL. It is also possible to pass the
 *                       address of BufferLength as an argument thereby
 *                       reducing the need to create separate local variable
 *                       for this purpose. If the actual page length is greater
 *                       than BufferLength, only "BufferLength" number of bytes
 *                       will be copied in the PtrConfigDataBuffer.
 *                       In case the specified page is not found in the specified
 *                       region(s), the value of this argument will be set to 0.
 *
 * @return #HALI_CFG_STATUS:   The return status for the read request.
 *
 * @note This API should not be called from ISR context.
 *
 *****************************************************************************/
HALI_CFG_STATUS haliCfgReadBuffered( HALI_CFG_REGION_TYPE Region,
                                     HALI_CFG_PAGE_ID PageId,
                                     HALI_CFG_PAGE_RD_OFFSET_AND_FLAG OffsetRdFlag,
                                     PU8 PtrConfigDataBuffer,
                                     U32 BufferLength,
                                     U32 *PtrActualPageLength );



/**
 *
 * @Name:                haliCfgFlashReadBuffered()
 *
 * @Description:         This routine reads the config page, where the config page
 *                       is stored in flash.
 *                       This routine is intended to support haliCfgReadBuffered()
 *                       when using FLASH to store config page information.
 *
 * @param Region         The #HALI_CFG_REGION_TYPE region to read from.
 * @param PageId         The PageId to read.
 * @param OffsetRdFlag   OffsetRdFlag.RdFlag - If user wants visible
 *                       header as part of data. This field also affects
 *                       offset calculation, described below.
 *                       - OffsetRdFlag.Offset: Offset for
 *                       ( Visible Header + Page Data ) - If RdFlag is set as
 *                       #HALI_CFG_PAGE_RD_FLAG_INCLUDE_HDR
 *                       - ( Page Data ) - If RdFlag is set as
 *                       #HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR
 *                       - If visible header is requested offset will be
 *                       referenced from visible header start otherwise it will
 *                       be referenced from page data start.
 *                       - Note: For common scenario, set both fields in
 *                               OffsetRdFlag to 0. It will read from
 *                               offset 0 and data returned will not include page
 *                               visible header.
 * @param PtrConfigDataBuffer  Pointer to the user supplied buffer where the
 *                       data from the config page will be copied.
 * @param BufferLength   Length of the user supplied buffer.
 * @param PtrActualPageLength   This is an OUT argument. Length of the actual
 *                       user data in the page. The length does NOT include the
 *                       length of visible header. The argument is optional and
 *                       can be set to NULL. It is also possible to pass the
 *                       address of BufferLength as an argument thereby
 *                       reducing the need to create separate local variable
 *                       for this purpose. If the actual page length is greater
 *                       than BufferLength, only "BufferLength" number of bytes
 *                       will be copied in the PtrConfigDataBuffer.
 *                       In case the specified page is not found in the specified
 *                       region(s), the value of this argument will be set to 0.
 * @param StartingFlashAddr  This parameter, if valid, indicates the
 *                       location in flash to start the search for the config page.
 *                       If the address is invalid, the search starts from the
 *                       beginning of the region.
 *                       #HALI_FLASH_INVALID_REGION_ADDRESS indicates an invalid
 *                       address.
 * @param FlashLength    If the StartingFlashAddr is valid, this parameter is
 *                       used to determine the range to search in flash. If the
 *                       StartingFlashAddr is invalid, this parameter is unused.
 *
 * @return #HALI_CFG_STATUS:   The return status for the read request.
 *
 * @note This routine should only be called by oemAbsStoreCfgReadBuffered().
 *       All other reads should handled by haliCfgReadBuffered().
 *
 *
 *****************************************************************************/
HALI_CFG_STATUS haliCfgFlashReadBuffered( HALI_CFG_REGION_TYPE Region,
                                          HALI_CFG_PAGE_ID PageId,
                                          HALI_CFG_PAGE_RD_OFFSET_AND_FLAG OffsetRdFlag,
                                          PU8 PtrConfigDataBuffer,
                                          U32 BufferLength,
                                          U32 *PtrActualPageLength,
                                          U32 StartingFlashAddr,
                                          U32 FlashLength );

/**
 * @Name:                  haliCfgWrite()
 *
 * @Description:           Write data to persistent storage
 *
 * @param PtrWriteBuffer   A pointer to the buffer containing the page to be
 *                         written. The first dword will be the page header
 *
 * @return #HALI_CFG_STATUS    The return status for the write request
 *
 * @note  The length of the page must be a multiple of 4 or an
 *         error will be returned. The config page data write
 *         operation is now under mutex protection. This ensures
 *         that simultaneous read, write and delete accesses to
 *         config page (region) are protected. This API should
 *         not be called from ISR context.
 *
 *****************************************************************************/
HALI_CFG_STATUS haliCfgWrite( PTR_HALI_CFG_USER_PAGE PtrWriteBuffer );


/**
 * @Name:                haliCfgDelete()
 *
 * @Description:         Delete a page from persistent storage
 *
 * @param PageId         The ID of the page to be deleted
 *
 * @return #HALI_CFG_STATUS:   The return status for the delete request
 *
 * @note  The config page delete operation is now under mutex
 *         protection. This ensures that simultaneous read,
 *         write and delete accesses to config page (regions)
 *         are protected. This API should not be called from ISR
 *         context.
 *
 *****************************************************************************/
HALI_CFG_STATUS haliCfgDelete( HALI_CFG_PAGE_ID PageId );


/**
 * @Name: haliSetUnitSpecificDataRegionValid()
 *
 * @Description: API to set Unit Specific data region valid.
 *
 *****************************************************************************/
void haliSetUnitSpecificDataRegionValid( void );


/**
 * @Name: haliIsUnitSpecificImageHeaderValid()
 *
 * @Description: Indicates whether the Unit Specific image header is valid or not.
 *
 * @retval TRUE  If regionType in binary header is HALI_CFG_USD_REGION
 * @retval FALSE If regionType in binary header is not HALI_CFG_USD_REGION
 *
 *****************************************************************************/
BOOL haliIsUnitSpecificImageHeaderValid( void *PtrSrcData );

/**
 * @Name: haliIsMfgRegionValid()
 *
 * @Description: Indicates whether the manufacturing region is valid or not.
 *
 * @retval #TRUE if mfg region is valid
 * @retval #FALSE if mfg region is not valid
 *
 *****************************************************************************/
BOOL haliIsMfgRegionValid( void );


/**
 * @Name: haliIsPersistentRegionValid()
 *
 * @Description: Indicates whether the Persistent region is valid or not.
 *
 * @param ConfigRegion       The #HALI_FLASH_REGION_TYPE will have a value
 *                           corresponding to either Persistent region 1
 *                           or Persistent region 2
 *
 * @retval #TRUE if persistent region is valid
 * @retval #FALSE if persistent region is not valid
 *
 *****************************************************************************/
BOOL haliIsPersistentRegionValid( HALI_FLASH_REGION_TYPE ConfigRegion );


/**
 * @Name: haliIsUnitSpecificDataRegionValid()
 *
 * @Description: Indicates whether the Unit Specific data region is valid or not.
 *
 * @retval #TRUE  If Unit specific data region is valid
 * @retval #FALSE If Unit specific data region is not valid
 *
 *****************************************************************************/
BOOL haliIsUnitSpecificDataRegionValid( void );


/**
 * @Name:                 haliCfgFindPageInRange()
 *
 * @Description:          Finds a page falling within given range of Page Ids in
 *                        a region.
 *
 * @param Region          Region in which page is located
 * @param PageIdLow       The beginning PageId of page Id range
 * @param PageIdHigh      The ending PageId of page Id range
 * @param PtrCurrentPage  In and Out parameter. Indicates current offset to start
 *                        search from. Offset should be provided in case user is
 *                        at one page and wants to find pages after the current page.
 *                        In case NULL is passed here, search starts from beginning
 *                        of the region.
 *                        The API will update this parameter with pointer to newly
 *                        found page.
 *
 * @return #HALI_CFG_STATUS:   The return status for the read request
 *
 *****************************************************************************/
HALI_CFG_STATUS haliCfgFindPageInRange( HALI_CFG_REGION_TYPE Region,
                                        HALI_CFG_PAGE_ID PageIdLow,
                                        HALI_CFG_PAGE_ID PageIdHigh,
                                        PTR_HALI_CFG_USER_PAGE *PtrCurrentPage );


/**
 * @Name:         haliCfgFlashInitialize()
 *
 * @Description:  Initialize and validate the persistent and maufacturing
 *                regions in flash, as defined by the flash table. If the
 *                manufacturing region is not included in the flash table,
 *                the flash manufacturing region will be ignored.
 *
 *                This function is intended to be called by
 *                oemAbsStoreInitialize() and should not be called directly.
 *
 * @return #HALI_CFG_STATUS:   The return status for the initialization request
 *****************************************************************************/
HALI_CFG_STATUS haliCfgFlashInitialize( void );

/**  @} */
#endif
