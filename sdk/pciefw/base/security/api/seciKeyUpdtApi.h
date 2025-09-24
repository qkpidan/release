/***************************************************************************
 *                                                                         *
 *  (c) 2022 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  seciKeyUpdtApi.h
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  09/06/22  KB   DCSG01302701: Initial version.
 *
 *
 * Description
 * ------------
 * This is API file for key-update functionality
 *
 *-------------------------------------------------------------------------
 */

#ifndef _SEC_KEYUPDT_API_H
#define _SEC_KEYUPDT_API_H

#include "basetype.h"

/**
 * @Name:   seciKeyUpdtCheckNewKey()
 *
 * @Description: This function examines the given flash region for
 *               a key update concatenated image. If the image is found, the
 *               update key is verified and added to the eFuse if not already
 *               present.
 *
 * The entries in the key update image are indexed to the corresponding keys
 * in the signature image block.
 *
 * Firmware signature block can contain either A0 format or B0 format
 * Mixing of 3k and 4k keys is not allowed for A0 chip but is allowed
 * for B0 chip
 *
 *
 *
 * Firmware signature block A0 format
 *
 * +---------------------------------------------+
 * | Public key 0 used to sign the firmware      |
 * +---------------------------------------------+
 * | Firmware signature using public key 0       |
 * +---------------------------------------------+
 * | Public key 1 used to sign the firmware      |
 * +---------------------------------------------+
 * | Firmware signature using public key 1       |
 * +---------------------------------------------+
 * | ...                                         |
 * +---------------------------------------------+
 * | Public key n used to sign the firmware      |
 * |              (new key, not in the efuse)    |
 * +---------------------------------------------+
 * | Firmware signature using public key n       |
 * +---------------------------------------------+
 *
 *
 *
 * Firmware signature block B0 format
 *
 * +-------------------------+
 * | ENCRYPTED_HASH_ENTRY(0) |
 * +---------------------------------------------+
 * | Public key 0 used to sign the firmware      |
 * +---------------------------------------------+
 * | Firmware signature using public key 0       |
 * +---------------------------------------------+
 * | ENCRYPTED_HASH_ENTRY(1) |
 * +---------------------------------------------+
 * | Public key 1 used to sign the firmware      |
 * +---------------------------------------------+
 * | Firmware signature using public key 1       |
 * +---------------------------------------------+
 * | ...                                         |
 * +---------------------------------------------+
 * | ENCRYPTED_HASH_ENTRY(n) |
 * +---------------------------------------------+
 * | Public key n used to sign the firmware      |
 * +---------------------------------------------+
 * | Firmware signature using public key n       |
 * +---------------------------------------------+
 *
 *
 *
 * Key update block( Uses B0 format):
 *
 * +-------------------------+
 * | ENCRYPTED_HASH_ENTRY    |
 * +---------------------------------------------+
 * | New Public key, signed using key 0          |
 * +---------------------------------------------+
 * |  ENCRYPTED_HASH_ENTRY   |
 * +---------------------------------------------+
 * | New Public key, signed using key 1          |
 * +---------------------------------------------+
 *
 *
 *****************************************************************************/
void seciKeyUpdtCheckNewKey( void );

#endif //_SEC_KEYUPDT_API_H
