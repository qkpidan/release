/***************************************************************************
 *                                                                         *
 *  (c) 2022-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  shaliOcmApi.h
 *          Title:  Secure HAL OCM API
 *     Programmer:  Kishor Bhandari
 *  Creation Date:  November 07, 2022
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  01/12/23  KB        DCSG01399347: API segregation and name changes
 *  11/07/22  KB        DCSG01363617: Initial version
 *
 *
 * Description
 * ------------
 *  This file contains the OCM API.
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _SHALI_OCM_API_H
#define _SHALI_OCM_API_H


/**
 *
 * @Name:   shaliGetSecureOcmSize()
 *
 * @Description: This function returns the size of OCM configured as Secure.
 *
 * @return U32 Size of Secure OCM
 *
 *****************************************************************************/
U32 shaliGetSecureOcmSize(void);

#endif  // #ifndef _SHALI_OCM_API_H
