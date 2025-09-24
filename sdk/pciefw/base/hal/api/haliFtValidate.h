 /***************************************************************************
 *                                                                          *
 *  (c) 2024 Broadcom. All Rights Reserved. Broadcom Confidential.          *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.    *
 *                                                                          *
 ****************************************************************************
 *
 *           Name:  haliFtValidate.h
 *          Title:  APIs for Flash Table validation
 *     Programmer:  Kishor Bhandari
 *  Creation Date:  March 29 2024
 *
 *  Version History
 *  ---------------
 *
 *  Date        Who   Description
 *-----------------------------------------------------------------------------
 *  03/29/24    KB    DCSG01652496: Initial version
 *
 *  Description
 *  ------------
 *  This file contains APIs related to Flash Table validation
 *-----------------------------------------------------------------------------
 */

#if !defined _HALI_FLASHTABLE_VALIDATION_H
#define _HALI_FLASHTABLE_VALIDATION_H

/** @addtogroup Flash Table validation API
 *
 *
 *  @{ */

/**
 *
 * @Name:   haliFtValidate()
 *
 * @Description: This function validates the given flash table.
 *
 * @param PtrFlashTable - Pointer to flash table
 *
 * @retval HALI_FLASH_SUCCESS               - Validation completed successfully
 * @retval HALI_FLASH_INVALID_PARAM         - PtrFlashTable is NULL
 * @retval HALI_FLASH_INVALID_FT_VERSION    - Flash table version is invalid
 * @retval HALI_FLASH_INVALID_FT_CHECKSUM   - Flash table checksum validation failed
 * @retval HALI_FLASH_INVALID_FT_REG_LENGTH - Flash table regions overlap
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliFtValidate( PU8 PtrFlashTable );
/** @} */

#endif // !defined _HALI_FLASHTABLE_VALIDATION_H

