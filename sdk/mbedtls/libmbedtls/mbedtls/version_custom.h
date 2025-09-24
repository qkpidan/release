/*
 ******************************************************************************
 *
 *  (c) 2017-2024 Broadcom.  All Rights Reserved.  Broadcom Confidential.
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
 *          Name:          version_custom.h
 *          Title:         MBEDTLS LIB version management
 *          Programmer:    Phillip Nguyen
 *          Creation Date: January 16, 2020
 *
 * Description
 * ----------------------------------------------------------------------------
 * This module provides the necessary definitions and functions that deals 
 * with handling of custom version scheme.
 *
  ******************************************************************************
 */
#ifndef _VERSIONCUSTOM_H
#define _VERSIONCUSTOM_H



/**
 * Custom Version Scheme.  This version scheme follows SBLIB and is used by MR Firmware, IT Firmware, 
 * and other platforms.
 * 
 *  Major.Minor.Unit.Dev
 *  ex: 01.01.00.00
 */

/**
 * NOTE:
 *  1. Custom version 1.01.00.00 corresponds to Mbed TLS version 2.16.2 (see MBEDTLS_VERSION_NUMBER).
 *  2. Custom version 1.02.00.00 corresponds to Mbed TLS version 2.16.2 (see MBEDTLS_VERSION_NUMBER).
 *  3. Custom version 2.00.00.00 corresponds to Mbed TLS version 2.26.0 (see MBEDTLS_VERSION_NUMBER).
 *  4. Custom version 2.01.00.00 corresponds to Mbed TLS version 2.26.0 (see MBEDTLS_VERSION_NUMBER) with Atlas2 support.
 *  5. Custom version 3.00.00.00 corresponds to Mbed TLS version 2.28.4 (see MBEDTLS_VERSION_NUMBER).
 *  6. Custom version 4.00.00.00 corresponds to Mbed TLS version 2.28.7 (see MBEDTLS_VERSION_NUMBER).
 */ 
#define MBEDTLS_CUSTOM_VERSION_NUMBER         0x04000000
#define MBEDTLS_CUSTOM_VERSION_STRING         "4.00.00.00"


unsigned int mbedtls_custom_version_get_number(void);
void mbedtls_custom_version_get_string(char *string);


/**
 * Custom Change Number.
 * This value is not related to MBEDTLS versioning.
 * If a developer makes a change to any mbedtls file, this number needs to change.
 * For example, developer can use MBEDTLS Version 2.26.0 and then update config.h to disable MBEDTLS_SHA512_C
 * Now MBEDTLS Version is still 2.26.0, but the code has changed from dveloper perspective.
 * This version number provides the customization number.
 *  Major.Minor.Unit.Dev
 *  ex: 01.01.00.00
 */
#define MBEDTLS_CUSTOM_CHANGE_NUMBER         0x00000001
#define MBEDTLS_CUSTOM_CHANGE_STRING         "00.00.00.01"

unsigned int mbedtls_custom_change_get_number(void);
void mbedtls_custom_change_get_string(char *string);


#endif
