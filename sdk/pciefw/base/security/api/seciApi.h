/***************************************************************************
 *                                                                         *
 *  (c) 2022 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  seciApi.h
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  11/17/22  KB   DCSG01363617: API updates for security code refactoring
 *  08/25/22  KB   DCSG01302701: Initial version.
 *
 *
 * Description
 * ------------
 * This is API file for security library
 *
 *-------------------------------------------------------------------------
 */

#ifndef _SECURITY_API_H
#define _SECURITY_API_H

#include "seciKeyUpdtApi.h"
#include "seciCertApi.h"
#include "seciRwAccessTbl.h"
#include "seciBoot.h"


/******************************************************************************
 *
 * @Name:   seciGetTraceString()
 *
 * @Description:  This function allows caller to get a security trace
 *                string for given string index.
 *
 * @param  StringIndex - trace string index
 *
 * @return char * - Pointer to trace string for given string index.
 *
 *****************************************************************************/
char * seciGetTraceString( U16 StringIndex );

/******************************************************************************
 *
 * @Name:   seciGetMaxTraceStrings()
 *
 * @Description:  This function returns the max number of security trace strings.
 *
 * @return  U32 - Max number of security trace strings.
 *
 *****************************************************************************/
U32 seciGetMaxTraceStrings( void );

#endif
