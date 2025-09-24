#ifndef MBEDTLS_MR_ENTROPY_RANDOM_HW_H																						/*
 ******************************************************************************
 *
 *  (c) 2017-2021 Broadcom.  All Rights Reserved.  Broadcom Confidential.
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.
 *
 *  This file is confidential and a trade secret of Broadcom. The
 *  receipt of or possession of this file does not convey any rights to
 *  reproduce or disclose its contents or to manufacture, use, or sell
 *  anything it may describe, in whole, or in part, without the specific
 *  written consent of Broadcom.
 *
 * ****************************************************************************
 *
 *          Name:          custom_entropy_random.h
 *          Title:         Hardware based entropy and CDI for SPDM
 *          Programmer:    Phillip Nguyen
 *          Creation Date: January 20, 2020
 *
 * Description
 * ----------------------------------------------------------------------------
 * This module provides the necessary functions and definitions that deals with 
 * handling of and management of hardware based entropy and CDI 
 * (Compound Device Identifier) for key pair generation.
 *
 ******************************************************************************
 */

#define MBEDTLS_MR_ENTROPY_RANDOM_HW_H

#if !defined(MBEDTLS_CONFIG_FILE)
#include "config.h"
#else
#include MBEDTLS_CONFIG_FILE
#endif

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif


#if defined(MBEDTLS_ENTROPY_HARDWARE_ALT)
#if AVENGER > 1
#define MBEDTLS_MAX_ENTROPY_SIZE         64  /**< Max entropy size */
#else
#define MBEDTLS_MAX_ENTROPY_SIZE         32  /**< Max entropy size */
#endif
#endif

/** Max size of CDI value. */
#define MBEDTLS_MAX_CDI_SIZE             32  /**< Max size of custom CDI value  */


#if !defined(AVENGER) && !defined(ATLAS2) //CDI is passed from IBR in Avenger
/**
 * \brief           Function gets custom CDI value for use in 
 *                  generating key pair.
 *
 * \warning         This is not provided by Mbed TLS!
 *                  This is provided by the custom code
 *                  uses Mbed TLS!
 *
 * \note            This must accept NULL as its first argument.
 */
int mbedtls_cdi_value_get( void *data, unsigned char *output, size_t len, size_t *olen );
#endif
#ifdef __cplusplus
}
#endif

#endif /* entropy_poll.h */
