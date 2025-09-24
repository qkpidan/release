/**
 * \file sha512_alt.h
 * \brief This file contains needed definitions and defines for alternate SHA-384 and SHA-512.
 *
 * The Secure Hash Algorithms 384 and 512 (SHA-384 and SHA-512) cryptographic
 * hash functions are defined in <em>FIPS 180-4: Secure Hash Standard (SHS)</em>.
 *
 * @copyright (c) 2024 Broadcom. All Rights Reserved.
 *            Broadcom Confidential. The term "Broadcom" refers
 *            to Broadcom Inc. and/or its subsidiaries.
 */

#ifndef MBEDTLS_SHA512_ALT_H
#define MBEDTLS_SHA512_ALT_H

#if !defined(MBEDTLS_CONFIG_FILE)
#include "config.h"
#else
#include MBEDTLS_CONFIG_FILE
#endif

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(MBEDTLS_SHA512_ALT)

/**
 * \brief          The SHA-512 context structure.
 *
 *                 The structure is used both for SHA-384 and for SHA-512
 *                 checksum calculations. The choice between these two is
 *                 made in the call to mbedtls_sha512_starts_ret().
 */
typedef struct mbedtls_sha512_context {
    uint64_t total[2];          /*!< The number of Bytes processed. */
    uint64_t state[8];          /*!< The intermediate digest state. */
    unsigned char buffer[128];  /*!< The data block being processed. */
#if !defined(MBEDTLS_SHA512_NO_SHA384)
    int is384;                  /*!< Determines which function to use:
                                     0: Use SHA-512, or 1: Use SHA-384. */
#endif
    int res1;                   /*!< Explicit alignment to make this structure 8-byte aligned. */
}
mbedtls_sha512_context;


#ifdef __cplusplus
}
#endif

#endif /* MBEDTLS_SHA512_ALT */
#endif /* MBEDTLS_SHA512_ALT_H */
