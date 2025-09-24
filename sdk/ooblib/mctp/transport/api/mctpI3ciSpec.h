/**
 * @file mctpI3ciSpec.h
 *
 * @brief Specification definitions from MCTP over I3C physical transport binding (DMTF0233)
 *
 * @details This file contains various definitions used in all I3C Transport Binding Layer.
 *          These definitions are used to described data structures,
 *          enumerations that are defined in I3C Transport Binding Specification.
 *
 * @copyright Copyright 2022-2023 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _MCTP_I3C_SPEC_H
#define _MCTP_I3C_SPEC_H

#pragma pack(1)

/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

#define MCTP_I3C_MAX_NACK_RETRY_COUNT  (0x08)            /**< Number of times a non-bridge endpoint shall */
                                                         /**< retry sending an MCTP packet upon receiving a NACK/TMO */
#define MCTP_I3C_SIZE_OF_PEC_BYTE      (1)               /**< PEC Byte Size */

/**
 * Checksum/CRC polynomials
 * The equation x^8 + x^2 + x^1 + 1. In this implementation the top bit is dropped.
 */
#define MCTP_I3C_X8_X2_X1_1_POLY       (0x07)

/*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */

#pragma pack()

#endif // __MCTP_I3C_SPEC_H
