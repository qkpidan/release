/***************************************************************************
 *                                                                         *
 *  (c) 2021-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  oobShimApi.h
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  10/10/24  VM   DCSG01808486: Add API to checks if SPDM Lib parameter
 *                               is initialized or not.
 *  09/12/22  KB   DCSG01302701: Removed APIs to get trace details and use
 *                               the APIs directly from ooblib
 *  10/13/21  KB   DCSG01040994: Initial version.
 *
 *
 * Description
 * ------------
 * This file is Api file for OOB and shim combined library
 *
 *-------------------------------------------------------------------------
 */

#ifndef _OOBSHIM_API_H
#define _OOBSHIM_API_H

#include "basetype.h"

/**
 * @Name:	 oobShimiInit()
 *
 * @Description: This function initializes the OOB shim module. This module
 *               internally initializes OOB library module.
 *
 * @retval #TRUE	 OOB shim initialization is done successfully.
 * @retval #FALSE	 Failed to complete OOB shim initialization.
 *
 *****************************************************************************/
BOOL oobShimiInit( void );

/******************************************************************************
 *
 * @Name:   oobShimiGetTraceString()
 *
 * @Description:  This function allows caller to get a OOB shim trace
 *                string for given string index.
 *
 * @param  StringIndex - trace string index
 *
 * @return char * - Pointer to trace string for given string index.
 *
 *****************************************************************************/
char * oobShimiGetTraceString( U16 StringIndex );

/******************************************************************************
 *
 * @Name:   oobShimiGetMaxTraceStrings()
 *
 * @Description:  This function returns the max number of OOB shim trace .
 *                strings
 * @return  U32 - Max number of OOB trace strings.
 *
 *****************************************************************************/
U32 oobShimiGetMaxTraceStrings( void );

/******************************************************************************
 *
 * @Name:    oobShimiIsSpdmLibParamInitialized()
 *
 * @Description: This function checks if SPDM Lib parameter populated or not
 *
 * @retval #TRUE	 SPDM is initialized
 * @retval #FALSE	 SPDM is not initialized
 *
 *****************************************************************************/
BOOL oobShimiIsSpdmLibParamInitialized( void );

#endif
