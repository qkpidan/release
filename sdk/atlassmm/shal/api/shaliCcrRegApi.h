/***************************************************************************
 *                                                                         *
 *  (c) 2022-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  shaliCcrRegApi.h
 *          Title:  Secure CCR Register access API
 *     Programmer:  Kishor Bhandari
 *  Creation Date:  November 07, 2022
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  01/09/23  KB    DCSG01399347: Moved APIs only needed for SMM to
 *                                shalsmmiCcrRegApi.h file
 *  11/07/22  KB    DCSG01363617: Initial version
 *
 *  Description
 *  ------------
 *  Contains the declarations for CCR Secure Register access functions.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _SHALI_CCR_REG_API_H
#define _SHALI_CCR_REG_API_H


/* Function Prototypes */
/**
 *
 * @Name:  shaliCcrRegFileInit()
 *
 * @Description: Initializes the CCR 'Secure Register File' by writing all zeros.
 *
 * @note: This should only be called after a power-on reset since the hardware
 *        does not initialize the CCR register file contents (it will have
 *        random values).
 *
 * @note This API is not defined for main firmware
 *****************************************************************************/
void shaliCcrRegFileInit( void );

#endif  // #ifndef _SHALI_CCR_REG_API_H
