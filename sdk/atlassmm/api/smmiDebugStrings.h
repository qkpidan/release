/***************************************************************************
 *                                                                         *
 *  (c) 2022-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  smmiDebugStrings.h
 *          Title:  SMM Debug String definitions
 *     Programmer:  Pulkit Tanwar
 *  Creation Date:  November 22, 2022
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  03/18/24  KD   DCSG01675806: CSET of DCSG01667376: Add trace message for
 *                 invalid hash buffer size
 *  12/28/23  KB   DCSG01630343: Add traces for SPDM attestation
 *  07/28/23  KB   DCSG01521506: Add traces for hash algorithm validation
 *  07/10/23  AH   DCSG01524079: Update the debug string
 *  03/22/23  PT   DCSG01452741: Added additional traces for message validation
 *  03/20/23  JA   DCSG01453829: CSET DCSG01444395: Add traces for key update/migration
 *  03/20/23  JA   DCSG01453829: CSET DCSG01437524: Updated debug strings
 *  11/22/22  PT   DCSG01366362: Initial version.
 *
 *
 * Description
 * ------------
 *
 * This file contains the Secure Monitor Module debug trace strings
 *
 *-------------------------------------------------------------------------
 */

#ifndef _SMMI_DEBUG_STRINGS_H
#define _SMMI_DEBUG_STRINGS_H

/**
 * Note: the content of this file should not be used directly.
 * The build process uses this to create respective debug.c and debug.h files
 * ALL constants MUST start with SMM_TRACE_STR_.
 * New line character should be '\r\n'
 */
#define SMM_TRACE_STR_QUEUE_PTR_INVALID                "Queue Tracker corrupted for IPC Q:%02x\r\n"
#define SMM_TRACE_STR_EGRESS_PUT_FAILED                "Egress Queue put failed!\r\n"
#define SMM_TRACE_STR_WATCHDOG_COUNT                   "Watchdog count:%x\r\n"
#define SMM_TRACE_STR_REQUEST                          "Request: Op:0x%02x Req:0x%08x SvcOp:0x%02x\r\n"
#define SMM_TRACE_STR_RESPONSE                         "Response: Op:0x%02x Req:0x%08x SvcOp:0x%02x SvcSts:0x%02x\r\n"
#define SMM_TRACE_STR_QFULL                            "IPC Queue: %02x full!\r\n"
#define SMM_TRACE_STR_UNSUPPORTED_OP                   "Unsupported op:%02x request:0x%08x\r\n"
#define SMM_TRACE_STR_UNSUPPORTED_SVC_OP               "Unsupported SVC op:%02x request:0x%08x\r\n"
#define SMM_TRACE_STR_SVC_RESPONSE_SEND_FAIL           "SVC response send failed. op:0x%x resp:0x%08x status:%x \r\n"
#define SMM_TRACE_STR_INPUT_MSG_INVALID                "Request message invalid. request:0x%08x\r\n"
#define SMM_TRACE_STR_INPUT_SVC_MSG_INVALID            "SVC Request message invalid. request:0x%08x\r\n"
#define SMM_TRACE_STR_SVC_NO_MEM                       "No memory to handle SVC request:0x%08x\r\n"
#define SMM_TRACE_STR_INIT_COMPLETE                    "Init Complete\r\n"
#define SMM_TRACE_STR_CERT_CERT_PARSE_ERROR            "CERT: Cert Validation Error: Parsing failed ret %d\r\n"
#define SMM_TRACE_STR_CERT_CHILD_CERT_ERROR            "CERT: Cert Validation Error: CA/parent cert or child cert missing ret %d\r\n"
#define SMM_TRACE_STR_CERT_LEAF_CERT_LENGTH_ERROR      "CERT: Leaf Cert Validation Error: Check length failed, expected:%d got %d ret %d\r\n"
#define SMM_TRACE_STR_CERT_CERT_INVALID_SIG_ERROR      "CERT: Cert Validation Error: Signature verify failed ret %d\r\n"
#define SMM_TRACE_STR_CERT_LEAF_CERT_PUBKEY_ERROR      "CERT: Leaf Cert Validation Error: Unable to validate leaf cert public key ret %d \r\n"
#define SMM_TRACE_STR_CERT_EXTRACT_PUBKEY_ERROR        "CERT: Unable to extract the public key from the certificate ret %d \r\n"
#define SMM_TRACE_STR_CERT_ECDSA_KEY_GEN_ERROR         "CERT: Unable to generate ECDSA key: Status %d\r\n"
#define SMM_TRACE_STR_CERT_SEALING_CDI_GEN_ERROR       "CERT: Unable to generate Sealing_CDI: Status %d\r\n"
#define SMM_TRACE_STR_CERT_EFUSE_READ_ERROR            "CERT: KEK/HMAC Salt Read Error: SaltType %d Status %d KekStatus %d \r\n"
#define SMM_TRACE_STR_CERT_INVALID_SEALING_CDI_ERROR   "CERT: Invalid Sealing CDI \r\n"
#define SMM_TRACE_STR_CERT_MEM_ALLOC_FAIL              "CERT: Memory allocation failed\r\n"
#define SMM_TRACE_STR_CERT_HASH_GEN_FAIL               "CERT: Hash generation failed. ImageType:0x%x, Status:0x%x\r\n"
#define SMM_TRACE_STR_CERT_HASH_TYPE_NOT_SUPPORTED     "CERT: Unsupported Hash Type:0x%x requested for Image Type 0x%x\r\n"
#define SMM_TRACE_STR_CERT_HASH_INVALID_BUFFER_SIZE    "CERT: Invalid Hash buffer size (0x%x)\r\n"
#define SMM_TRACE_STR_CERT_MEASUREMENT_NOT_SUPPORTED   "CERT: Measurement requested for unsupported Image Type 0x%x\r\n"
#define SMM_TRACE_STR_CERT_MEM_DIGEST_FW_COMP_NULL     "CERT: Memory to store the digest of FW component %x is NULL\r\n"
#define SMM_TRACE_STR_CERT_INVALID_IMG_UPDATE_REQUEST  "CERT: Invalid image update request:0x%08x, size:0x%x, location:%d\r\n"
#define SMM_TRACE_STR_KU_MEM_ALLOC_FAIL                "KU: Memory allocation failed. location=%d\r\n"
#define SMM_TRACE_STR_KU_KU_IMG_NO_KU_BLOCK            "KU: Key update chained image must contain at least one key-update block\r\n"
#define SMM_TRACE_STR_KU_KU_IMG_SIG_BLOCK_SHORT        "KU: Sign chained image must contain at least 2 signature blocks. Present sign block=%d\r\n"
#define SMM_TRACE_STR_KU_NO_SIG_DESC                   "KU: Signature block descriptor not found.location=%d\r\n"
#define SMM_TRACE_STR_KU_NO_KEY_UPDATE_DESC            "KU: Unable to find keyupdate descriptor for index %d\r\n"
#define SMM_TRACE_STR_KU_GET_OLD_KEY_FAILED            "KU: Getting old public key failed\r\n"
#define SMM_TRACE_STR_KU_HW_HASH_ERROR                 "KU: Hardware hash engine error=0x%08X. location=%d\r\n"
#define SMM_TRACE_STR_KU_KEY_ALREADY_IN_SOTP           "KU: New Key already in SOTP\r\n"
#define SMM_TRACE_STR_KU_NEW_KEY_UPDATE_FAIL           "KU: New trusted key write failed. status=0x%x\r\n"
#define SMM_TRACE_STR_KU_NEW_KEY_UPDATED               "KU: New Key updated in slot %d\r\n"
#define SMM_TRACE_STR_KU_KEYS_INVALIDATE               "KU: Invalidate slot %d: status=0x%X\r\n"
#define SMM_TRACE_STR_KU_PUB_KEY_SIZE_INVALID          "KU: Public key size=0x%08X is invalid\r\n"
#define SMM_TRACE_STR_KU_SLOT_ID                       "KU: Public key (used to encrypt hash of New public key) @ Slot: %d\r\n"
#define SMM_TRACE_STR_KU_RSA_DECRYPT_FAIL              "KU: RSA decrypt failed\r\n"
#define SMM_TRACE_STR_KU_PKCS_EXTRACT_FAIL             "KU: PKCS header extraction failed\r\n"
#define SMM_TRACE_STR_KU_HASH_ALGO_ERROR               "KU: Unknown hash algorithm type: 0x%x\r\n"

#endif /*_SMMI_DEBUG_STRINGS_H*/
