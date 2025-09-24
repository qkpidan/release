/***************************************************************************
 *                                                                         *
 *  (c) 2022 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  shaliApi.h
 *          Title:  'Atlas2' Secure HAL Interface API
 *     Programmer:  Kishor Bhandari
 *  Creation Date:  November 07, 2022
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  11/07/22  KB   DCSG01363617: Initial version
 *
 *
 * Description
 * ------------
 * This file includes the function prototypes required to use Secure HAL Library.
 *-------------------------------------------------------------------------
 */

#ifndef _SHALI_API_H
#define _SHALI_API_H

/* Secure CCR Register API */
#include "shaliCcrRegApi.h"

/* SMM firmware shim */
#include "shaliSmmFwShimApi.h"

/* SOTP API */
#include "shaliEfuseApi.h"

/* SHA API */
#include "shaliShaApi.h"

/* TRNG API */
#include "shaliTrngApi.h"

/* Secure OCM API */
#include "shaliOcmApi.h"

/* Secure boot API */
#include "shaliSecBoot.h"

#endif
