/***************************************************************************
 *                                                                         *
 *  (c) 2022 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  seciRwAccessTbl.h
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  04/10/22   SR   DCSG01312312: Move the RW access address table as part of
 *                                security library
 *
 *
 * Description
 * ------------
 *  This file contains header definitions and functions to lookup RW access settings
 *  for register addresses.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _SEC_RWACCESS_TBL_H
#define _SEC_RWACCESS_TBL_H

#include "basetype.h"

#define SEC_RW_ADDRESS_ACCESS_TABLE_END          (0xFFFFFFFFU)

/******************************************************************************/
/*                        OEM REG ACCESS BYPASS PAGE                          */
/******************************************************************************/

#define SEC_REG_ACCESS_BYPASS_PAGE_ID   0xF002

typedef struct _SEC_REG_ACCESS_BYPASS
{
    /** BOOL field to enable bypass register read access validation */
    U8 BypassReadAccessValidation;

    /** BOOL field to enable bypass register write access validation */
    U8 BypassWriteAccessValidation;

} SEC_REG_ACCESS_BYPASS, *PTR_SEC_REG_ACCESS_BYPASS;

/**
 * @Name: seciRwAddressTableBypassConfigRead()
 *
 * @Description: This API reads configuration parameters from RWAddressTable
 *               bypass settings.
 *
 * @retval #TRUE  Config page for RWAddressTable bypass settings read successfully.
 * @retval #FALSE Config page for RWAddressTable bypass settings not read successfully.
 *
 ***************************************************************************/
BOOL seciRwAddressTableBypassConfigRead( void );

/*
 * @Name:   seciRwAccessReadValidate()
 *
 * @Description: Lookup the address passed in and verify if read permissions
 *               are set. The function checks RWAccessTable, HalSecAddressAccessTable
 *               and if any validation bypass is configured.
 *
 * @param StartAddress - Start of the access range
 * @param Size - Size of the access
 * @SkipRwAccessCheck - If this parameter is set the routine will skip the check to lookup
 *                      RWAddressTable for RW permission settings.
 *
 * @return TRUE is the address is readable, FALSE is the address is invalid or not
 *         readable
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
BOOL seciRwAccessReadValidate( U32 Offset, U32 Size, BOOL SkipRwAccessCheck );

/*
 * @Name:   seciRwAccessWriteValidate()
 *
 * @Description: Lookup the address passed in and verify if write permissions
 *               are set. The function checks RWAccessTable, HalSecAddressAccessTable
 *               and if any validation bypass is configured.
 *
 * @param StartAddress - Start of the access range
 * @param Size - Size of the access
 * @SkipRwAccessCheck - If this parameter is set the routine will skip the check to lookup
 *                      RWAddressTable for RW permission settings.
 *
 * @return TRUE is the address is writable, FALSE is the address is invalid or not
 *         writable
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
BOOL seciRwAccessWriteValidate( U32 Offset, U32 Size, BOOL SkipRwAccessCheck );

#endif //_SEC_RWACCESS_TBL_H
