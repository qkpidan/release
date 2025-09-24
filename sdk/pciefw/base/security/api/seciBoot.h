/***************************************************************************
 *                                                                         *
 *  (c) 2022-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  seciBoot.h
 *          Title:  Secure Boot API
 *     Programmer:  Alfred Premnath Durairaj
 *  Creation Date:  Feb 21, 2022
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---- ------------------------------------------------------------
 *  04/16/24  KB   DCSG01652496: Add macro for both fw state valid condition
 *  04/16/24  SS   DCSG01661688: CSET DCSG01600981: Update seciBootExtractPkcsHash
 *                               function to take hash algorithm type as param
 *                               instead of expected hash length
 *  03/20/23  JA   DCSG01453831: CSET DCSG01438388: Move debug port enablement
 *                               code to main FW
 *  02/08/23  JA   DCSG01420099: CSET DCSG01392131: Cleanup unused secure boot
 *                               status error codes
 *  02/08/23  JA   DCSG01420074: CSET DCSG01417512: Include only required header
 *                               files instead of shal API to remove dependency
 *                               of IPC interface header file
 *  12/06/22  PT   DCSG01314154: Added SMM as a secure boot status source.
 *  12/07/22  AH   DCSG01368377: Add API to populate image data
 *  12/06/22  JA   DCSG01335158: Modify authentication API to populate image hash
 *  11/17/22  KB   DCSG01363617: Refactor secure boot into shal and security
 *  06/27/22  AD   DCSG01249968: Add/Modify authentication API to authenticate
 *                               the image with migration key
 *  06/21/22  AD   DCSG01246141: Add API to enable/disable the SRK WR protection
 *  06/08/22  KB   DCSG01222137: Update function signature to extract PKCS header
 *  06/06/22  AD   DCSG01233214: Converged two enable/disable debug port APIs
 *  05/24/22  AD   DCSG01216889: Add API to check the secure address range
 *  06/03/22  AD   DCSG01232169: Add API to enable/disable the debug port
 *  06/02/22  AH   DCSG01147886: Add API to enable/disable debug ports from the
 *                               the specified value
 *  05/27/22  ASV  DCSG01153882: Define new recovery error status
 *  05/16/22  LT   DCSG01054702: Define one new error status to support MMU failure
 *  05/10/22  ASV  DCSG01214199: Secure Authentication Error handling
 *  05/09/22  AD   DCSG01020828: Add API to get the secure boot info
 *  04/27/22  ASV  DCSG01136182: ASN header format support
 *  05/10/22  SS   DCSG01206989: Add API to set the secureboot status
 *  05/10/22  AD   DCSG01210806: Add API to erase the secure information
 *  05/10/22  AD   DCSG01136180: Modified haliseciBootDecryptSignBlock API
 *  05/05/22  AD   DCSG01136178: Add API to enable/disable debug ports from SBR
 *  04/20/22  AD   DCSG01185995: Modified haliSecureBootGetSigBlockByIndex API
 *  03/21/22  AD   DCSG01136177: Add APIs to retrieve public key, signature
 *                               digest and SBR size
 *  02/21/22  AD   DCSG01136176: Initial Version
 *
 *
 * Description
 * ------------
 *  This file contains the Secure Boot API.
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _SECURE_BOOT_H
#define _SECURE_BOOT_H

/** @addtogroup secBoot API
 *
 *  Provides Data structures and APIs for Secure Boot
 *
 *  @{ */

#include "seciApi.h"
#include "haliApi.h"
#include "shaliEfuseApi.h"
#include "shaliShaApi.h"
#include "shaliSecBoot.h"
#include "shaliCcrRegApi.h"


/**
 * The descriptor used to preface the Public key / Encrypted Hash pairs
 * in the Signature chained Image.
 */
typedef struct _SECI_ENCRYPTED_HASH_ENTRY
{
    U8                  HashImageType;          /* 0x00 */
    U8                  HashAlgorithm;          /* 0x01 */
    U8                  EncryptionAlgorithm;    /* 0x02 */
    U8                  Reserved1;              /* 0x03 */
    U32                 Reserved2;              /* 0x04 */
} SECI_ENCRYPTED_HASH_ENTRY, *PTR_SECI_ENCRYPTED_HASH_ENTRY;

/* Atlas2 Hash Algoritm types allowed to be in the ASN header (PKCS#1 1.5)
 * For reference, see https://oidref.com/2.16.840.1.101.3.4.2 and
 * https://datatracker.ietf.org/doc/html/rfc8017
 */
#define SECI_PKCS_HDR_SHA_512_HASH_ALGORITHM               0x3
#define SECI_PKCS_HDR_SHA3_384_HASH_ALGORITHM              0x9
#define SECI_PKCS_HDR_SHA3_512_HASH_ALGORITHM              0xA

/* Offset of the Hash Algorithm type (sha3-384, sha-512, sha3-512, etc) in the ASN header */
#define SECI_PKCS1_DIGEST_INFO_HASH_ALG_OFFSET              14

/* Offset of the first sequence length */
#define SECI_PKCS1_DIGEST_INFO_SEQ1_LEN_OFFSET              1

/* Calculate first sequence length based on hash size */
#define SECI_PKCS1_DIGEST_INFO_SEQ1_LEN(HashDataSize)       (HashDataSize + sizeof(sPkcs1HashDigestInfo) - 2)

/* Offset of the OCTET_STRING length */
#define SECI_PKCS1_DIGEST_INFO_STRING_LEN_OFFSET            18

/* Defines for the CPU AdrMode bit in the SOC HW Settings of the SBR */
#define SECI_CPU_ADR_MODE_OFFSET                            (0x93)
#define SECI_CPU_ADR_MODE_MASK                              (0x04)
#define SECI_CPU_ADR_MODE_DIRECT                            (0x00)
#define SECI_CPU_ADR_MODE_RELATIVE                          (0x04)

/* Define for the CPU boot address in the SOC HW Settings of the SBR */
#define SEC_CPU_BOOT_ADDRESS_OFFSET                        (0xBC)

/** Secure Boot mode */
typedef enum _SECI_BOOT_MODE
{
    SECURE_BOOT_CONFIG     = 1,
    SECURE_BOOT_HARD       = 2,
    SECURE_BOOT_DEBUG      = 3,
    SECURE_BOOT_INVALID    = 4,
    SECURE_BOOT_TAMPERED   = 5,
    SECI_BOOT_MODE_MAX
} SECI_BOOT_MODE;

/** Secure Boot Status */
typedef enum _SECI_BOOT_UPDATE_STATUS
{
    SECURE_BOOT_STATUS_DISABLED    = 0,
    SECURE_BOOT_STATUS_IN_PROGRESS = 1,
    SECURE_BOOT_STATUS_FAIL        = 2,
    SECURE_BOOT_STATUS_PASS        = 3,
} SECI_BOOT_UPDATE_STATUS;

/*
 * Secure Boot Status Register (0xFFE80000) is a 32 bit CCR register. in which first two bits
 * are reserved for the HW to know authentication passed or failed.
 * Remaining 29 bits are reserved for other components ( IBR, Bootloader, firmware).
 * Firmware is planning to use the remaining 29 bits as shown below.
 *
 * ---------------------------------------------------------------------------------
 * | 31 |30 | 29 | 28 | 27 | 26| 25 |24 | 23|22 |21 |20 |19 | 18 |17 | 16  | 15 | 14 |
 * ------------------------------------- -------------------------------------------|
 * |STS SRC      |   Auth Err STS   |Image Comp | Addtional      |Extended Addtl----|
 * |             |                  |  Type     | Auth Err STS   |Auth Err STS  ----|
 * ---------------------------------------------------------------------------------|
 * |          13 | 12 | 11 | 10| 9 |8   | 7| 6 | 5 | 4  |3 | 2 |  1  | 0            |
 * |------------------------------------- ------------------------------------------|
 * |                    Reserved                               | HW Status----------|
 */

/* This structure represents the 32 bits of status register and further
 * bits classified as per the firmware requirements.
 */

typedef struct
{
    union _SECI_AUTH_STS_U
    {
        struct _SECI_AUTH_STS_BITS
        {
        #if defined( __BIG_ENDIAN__ ) || defined( __BIG_ENDIAN )
            U32 SecureAuthStsSrc            : 3; /**< bits 29:31 : Source of the status update */
            U32 SecureAuthErrSts            : 4; /**< bits 25:28 : Authentication Error Status */
            U32 SecureImgComponentType      : 3; /**< bits 22:24 : Image Component type */
            U32 SecureAddiAuthErrSts        : 4; /**< bits 18:21 : Additional Authentication Error Status */
            U32 SecureExtndAuthErrSts       : 4; /**< bits 14:17 : Extended Authentication Error Status */
            U32 Reserved                    :12; /**< bits 2:13  : Reserved Bits */
            U32 SecureAuthHwStatus          : 2; /**< bits 0:1   : Secure Hardware Status */
        #else // if defined( __LITTLE_ENDIAN__ )
            U32 SecureAuthHwStatus          : 2; /**< bits 0:1   : Secure Hardware Status */
            U32 Reserved                    :12; /**< bits 2:13  : Reserved Bits */
            U32 SecureExtndAuthErrSts       : 4; /**< bits 14:17 : Extended Authentication Error Status */
            U32 SecureAddiAuthErrSts        : 4; /**< bits 18:21 : Additional Authentication Error Status */
            U32 SecureImgComponentType      : 3; /**< bits 22:24 : Image Component type */
            U32 SecureAuthErrSts            : 4; /**< bits 25:28 : Authentication Error Status */
            U32 SecureAuthStsSrc            : 3; /**< bits 29:31 : Source of the status update */
        #endif // if defined( __BIG_ENDIAN__ ) || defined( __BIG_ENDIAN )
        } Bits;
        U32 Dword;
        U16 Word[2];
        U8 Byte[4];
    } u;
} SECI_AUTH_STS, *PTR_SECI_AUTH_STS;

/* Macros to assign values to the "SECI_AUTH_STS" structure members. */
#define seciUpdateAuthStsSrcMacro(AuthSts, StsSrc)                (AuthSts.u.Bits.SecureAuthStsSrc = StsSrc)
#define seciUpdateAuthErrStsMacro(AuthSts, AuthErrSts)            (AuthSts.u.Bits.SecureAuthErrSts = AuthErrSts)
#define seciUpdateAuthImgCompTypeMacro(AuthSts, ImgCompType)      (AuthSts.u.Bits.SecureImgComponentType = ImgCompType)
#define seciUpdateAddiAuthErrStsMacro(AuthSts, AddiAuthErrSts)    (AuthSts.u.Bits.SecureAddiAuthErrSts = AddiAuthErrSts)
#define seciUpdateExtndAuthErrStsMacro(AuthSts, ExtndAuthErrSts)  (AuthSts.u.Bits.SecureExtndAuthErrSts = ExtndAuthErrSts)
#define seciUpdateAuthHwStatusMacro(AuthSts, HwStatus)            (AuthSts.u.Bits.SecureAuthHwStatus = HwStatus)

/* Initializes the Auth status to success */
#define seciUpdateAuthStatusSuccessMacro(AuthSts)                 (AuthSts.u.Dword = 0)

/* Returns TRUE if the Auth status is successful otherwise FALSE */
#define secIsAuthStatusSuccessMacro(AuthSts)                     ((AuthSts.u.Dword == 0) ? TRUE : FALSE)

/* Update AddAuthErrSts and ExtndAuthErrSts authentication errors together */
#define seciUpdateExtndAddAuthErrsMacro(AuthSts, AddAuthErrSts, ExtndAuthErrSts)   seciUpdateAddiAuthErrStsMacro(AuthSts, AddAuthErrSts); \
                                                                                      seciUpdateExtndAuthErrStsMacro(AuthSts, ExtndAuthErrSts);

/* Check if the both firmware states are invalid */
#define seciIsBothFwStatesInvalidMacro(fwStates0, fwStates1)      (seciIsFwStateInvalidMacro(fwStates0)) && \
                                                                     (seciIsFwStateInvalidMacro(fwStates1))

/* Check if both firmware states are valid */
#define seciIsBothFwStatesValidMacro(fwStates0, fwStates1)        (seciIsFwStateValidMacro(fwStates0)) && \
                                                                     (seciIsFwStateValidMacro(fwStates1))

/* Check if the firmware state is invalid */
#define seciIsFwStateInvalidMacro(fwState)                        (fwState != FIRMWARE_IMAGE_IS_LATEST && fwState != FIRMWARE_IMAGE_IS_OLDER)

/* Check if the firmware state is valid */
#define seciIsFwStateValidMacro(fwState)                          ((fwState) == FIRMWARE_IMAGE_IS_LATEST || (fwState) == FIRMWARE_IMAGE_IS_OLDER)


/* Secure Status Source Error codes
 * This is 3 bits length, hence can have max 0-7 values
 */
typedef enum _SECI_AUTH_STATUS_SRC
{
    SEC_STS_SRC_IBR             = 0, /**< Source of the Status is IBR */
    SEC_STS_SRC_FMC             = 1, /**< Source of the Status is FMC */
    SEC_STS_SRC_FW_LOADER       = 2, /**< Source of the Status is FW Loader */
    SEC_STS_SRC_FIRMWARE        = 3, /**< Source of the Status is Firmware */
    SEC_STS_SRC_SMM             = 4, /**< Source of the status is SMM */
    SEC_STS_SRC_MAX
} SECI_AUTH_STATUS_SRC;
#define SECI_AUTH_STATUS_SRC_MAX  8

/* Secure Authentication Error Status
 * This is 4 bits length, hence can have 0-15 values
 */
typedef enum _SECI_AUTH_ERR_STATUS
{
    SEC_AUTH_ERR_STS_GOOD                 = 0,
    SEC_AUTH_ERR_STS_COPY1_FAILED         = 1,
    SEC_AUTH_ERR_STS_COPY2_FAILED         = 2,
    SEC_AUTH_ERR_STS_INVALID_SEC_MODE     = 3,
    SEC_AUTH_ERR_STS_TAMPERED_SEC_MODE    = 4,
    SEC_AUTH_ERR_STS_AUTH_FAILURE         = 5,
    SEC_AUTH_ERR_STS_BOTH_IMAGES_INVALID  = 6,
    SEC_AUTH_ERR_STS_LDR_FAULT            = 7,
    SEC_AUTH_ERR_STS_RECOVERY_AUTH_FAILED = 8,
    SEC_AUTH_ERR_STS_MAX
} SECI_AUTH_ERR_STATUS;
#define SECI_AUTH_ERR_STATUS_MAX            16

/* Secure Status Image Types
 * This is 3 bits length, hence can have 0-7 values
 */
/* This would be same as "HALI_IMAGE_TYPE" */
#define SECI_IMAGE_COMPONENTS_MAX           8
/* Secure Status Additional Authentication Errors
 * This is four bits in length, hence can have 0-15 values
 */
typedef enum _SECI_AUTH_STATUS_ADDTL_ERR
{
    SEC_STS_ADDTL_AUTH_SUCESS            = 0,  /**< Successful state */
    SEC_STS_ADDTL_SANITY_CHECK_ERRORS    = 1,  /**< Sanity Check Errors */
    SEC_STS_ADDTL_COMP_HASH_GEN_ERRORS   = 2,  /**< Errors Generated during Component Hash Generation */
    SEC_STS_ADDTL_KEY_HASH_GEN_ERRORS    = 3,  /**< Errors Generated during Key Hash Generation */
    SEC_STS_ADDTL_EFUSE_ERRORS           = 4,  /**< Errors Generated from EFUSE API's */
    SEC_STS_ADDTL_RSA_ERRORS             = 5,  /**< Errors Generated during RSA Operations */
    SEC_STS_ADDTL_GENERIC_ERRORS         = 6,  /**< Unclassified or General Errors are grouped here */
    SEC_STS_ADDTL_AUTH_ERR_MAX
} SECI_AUTH_STATUS_ADDTL_ERR;
#define SECI_AUTH_STATUS_ADDTL_ERR_MAX 16

/* Secure Status Extended Authentication Errors  depends upon
 * the Additional Authentication Errors.
 * This is also four bits length, hence can have 0-15 values
 */
#define SECI_AUTH_STATUS_EXTND_ERR_MAX 16

/* Authentication Extended errors when "SEC_STS_ADDTL_SANITY_CHECK_ERRORS" is set */

typedef enum _SECI_AUTH_STATUS_EXTND_SANITY_ERR
{
    SEC_STS_EXTND_SANITY_SUCESS    = 0,  /**< Successful state */
    SEC_STS_INVALID_FW_HEADER      = 1,  /**< Invalid firmware header */
    SEC_STS_COMP_HEADER_NOTFOUND   = 2,  /**< Component Header not found in composite Image */
    SEC_STS_SIG_HEADER_NOTFOUND    = 3,  /**< Signature Header not found in composite Image */
    SEC_STS_INVALID_COMP_SIZE      = 4,  /**< Invalid or Incomplete image component found in composite Image */
    SEC_STS_INVALID_SIG_SIZE       = 5,  /**< Invalid Signature size found in composite Image */
    SEC_STS_INVALID_SIG_FOUND      = 6,  /**< Invalid Signature found in composite Image */
    SEC_STS_MEM_ALLOC_FAILURE      = 7,  /**< Memory Allocation failures during authentication */
    SEC_STS_INVALID_PARAMETER      = 8,  /**< Invalid parameter found during parameter sanity check */
    SEC_STS_EXTND_SANITY_ERR_MAX
} SECI_AUTH_STATUS_EXTND_SANITY_ERR;

/* Authentication Extended errors when "SEC_STS_ADDTL_COMP_HASH_GEN_ERRORS" is set */
/* This would be same as SHALI_SHA_STATUS */

/* Authentication Extended errors when "SEC_STS_ADDTL_KEY_HASH_GEN_ERRORS" is set */
/* This would be same as SHALI_SHA_STATUS */

/* Authentication Extended errors when "SEC_STS_ADDTL_EFUSE_ERRORS" is set */
/* This would be same as SHALI_EFUSE_STATUS */

/* Authentication Extended errors when "SEC_STS_ADDTL_RSA_ERRORS" is set */
typedef enum _SECI_AUTH_STATUS_EXTND_RSA_ERRORS
{
    SEC_STS_EXTND_RSA_SUCESS       = 0,  /**< Successful state */
    SEC_STS_RSA_PUBKEY_INIT_FAILED = 1,  /**< RSA Public Key initialization failed */
    SEC_STS_RSA_DECRYPT_FAILED     = 2,  /**< RSA Decryption Failed */
    SEC_STS_EXTND_RSA_ERR_MAX
} SECI_AUTH_STATUS_EXTND_RSA_ERRORS;

/* Authentication Extended errors when "SEC_STS_ADDTL_GENERIC_ERRORS" is set */
typedef enum _SECI_AUTH_STATUS_EXTND_GENERIC_ERRORS
{
    SEC_STS_EXTND_GENERIC_SUCESS    = 0,  /**< Successful state */
    SEC_STS_HASH_COMPARE_FAILED     = 1,  /**< Component hash does not match with signature Hash */
    SEC_STS_UNCLASSIFIED_ERROR      = 2,  /**< Unclassified Error */
    SEC_STS_CHKSUM_FAILED           = 3,  /**< Firmware component CheckSum Failed */
    SEC_STS_PKCS_HEADER_MISMATCH    = 4,  /**< PKCS header mismatch */
    SEC_STS_MMU_INIT_FAILURE        = 5,  /**< MMU initialization failure */
    SEC_STS_EXTND_GENERIC_ERR_MAX
} SECI_AUTH_STATUS_EXTND_GENERIC_ERRORS;


/** Secure Boot Information */
typedef struct _SECI_BOOT_INFO
{
    /* Indicate the switch's Secure Boot mode, like Secure debug/Hard Secure/Configurable Secure mode */
    U8  SBMode;     /* @SECI_BOOT_MODE */

    /* Indicate the current switch's Secure Boot state, like secure boot enabled or disabled */
    U8  SBState;    /* 0 - Secure Boot Disabled, 1 - Secure Boot Enabled */

    /*
     * ------------------------------------------------------------------------
     * !!!     Below fields are valid only if secure boot is enabled        !!!
     * ------------------------------------------------------------------------
     */

    /* Security Version Number */
    U8  SVN;

    /* Indicate the total number of public key digest array, like how many digest entries are populated */
    U8  NumSlots;

    /* Indicate the number of unused public key digest array, all the unused digest entries are set to zero  */
    U8  SlotsAvailable;

    /* Indicate the hash algorithm used for public key digest */
    U8  KeyDigestHashAlgo;

    /* Indicate the hash algorithm used for FW component digest */
    U8  CurrentFwDigestHashAlgo;

    /* Indicates encryption algorithm used for signing FW components */
    U8  CurrentFwEncryptionAlgo;

    /* The current public key in use to sign the image */
    U32 CurrentKey[128];

    /* Maximum secure key slots (8) for PEX89000 and the digest length is 48B */
    U32 KeyDigest[8][12];
} SECI_BOOT_INFO, *PTR_SECI_BOOT_INFO;


/**
 * A structure to hold the security data such as device keys generated for
 * the FMC
 */
typedef struct _SECI_DATA
{
    SHALI_SHA_RESULT CdiData;    /**< The compound device identifer key data (
                                     computed as HMAC(UDS, SecurityPCD | SecurityFlags | FMCHash)) */
    SHALI_SHA_RESULT DiData;     /**< The device identifier key data (computed
                                     as HMAC(UDS, SecurityPCD | SecurityFlags)) */
} SECI_DATA, *PTR_SECI_DATA;


/**
 * Structure used for passing data to seciBootAuthComponent
 */
typedef struct _SECI_BOOT_IMAGE_DATA
{
    PU8                 PtrImageBaseAddr;
    U32                 ImageLen;
    PTR_CHAINED_HEADER  PtrSigHeader;
    U32                 ImageType;
    PU8                 PtrFwHeader;
} SECI_BOOT_IMAGE_DATA, *PTR_SECI_BOOT_IMAGE_DATA;

/**
 * @Name: seciBootGetMode()
 *
 * @Description: Gets the current secure boot mode
 *
 * @return SECI_BOOT_MODE
 *
 ******************************************************************************/
SECI_BOOT_MODE seciBootGetMode(void);

/**
 *
 * @Name:   seciBootUpdateStatus()
 *
 * @Description: This function is used to inform the hardware whether the secure
 *               boot process passed or failed. For failure, FW triggers secure
 *               boot recovery.
 *
 * @param SecBootStatus - Secure Boot Status (TRUE - Pass/FALSE - Fail)
 * @param FwAuthStatus - Firmware Authentication Status (@SECI_AUTH_STS)
 *
 * @note Before triggering secure boot recovery, confidential information should
 *       be erased and required diagnostic settings should be set.
 * @note On Secure Boot Fail status this function will never return
 *
 *****************************************************************************/
void seciBootUpdateStatus(
            BOOL SecBootStatus,
            SECI_AUTH_STS FwAuthStatus
            );

/**
 * @Name: seciBootGetKeySize()
 *
 * @Description: Return key size in bytes for a specific Encryption Algorithm specified
 *               in SECI_ENCRYPTED_HASH_ENTRY.
 *
 * @param[in] EncryptionAlgorithm - The value from the ENCRYPTED_HASH_ENTRY
 *                                  structure that describes the public key /
 *                                  signature pair.
 *
 * @return U32 Key size in bytes corresponding to the EncryptionAlgorithm
 *
 ******************************************************************************/
U32 seciBootGetKeySize(U32 EncryptionAlgorithm);

/**
 * @Name: seciBootGetSigCount()
 *
 * @Description: This function returns the count of signature blocks in the
 *               chained image
 *
 * @param[in] PtrExtImage - Valid Pointer to the chained image containing the
 *                          list of signature blocks.
 *
 * @return  U32 The count of signature blocks in the chained image.
 *
 *****************************************************************************/
U32 seciBootGetSigCount(PTR_CHAINED_HEADER PtrExtImage);

/**
 * @Name: seciBootGetSigBlockByIndex()
 *
 * @Description: Return a pointer to the Nth specific signature block in the
 *               chained image.
 *
 * @param[in] PtrExtImage    - Valid Pointer to the chained image containing the
 *                             list of signature blocks.
 * @param[in]  SigBlockIndex - The Nth signature block to return
 * @param[out] PtrPubKey     - Updates the buffer with the public key.
 *                             Passing NULL will skip the parameter update.
 * @param[out] PtrPubKeySz   - Updates with the public key size.
 *                             Passing NULL will skip the parameter update.
 * @param[out] PtrImgDigest  - Updates the buffer with the signed image digest.
 *                             Passing NULL will skip the parameter update.
 * @param[out] PtrImgDigestSz- Updates with the signed image digest size.
 *                             Passing NULL will skip the parameter update.
 * @param[out] PtrSigBlkDesc - Buffer to hold the encrypted hash entry header.
 *                             Passing NULL will skip the parameter update.
 *
 * @return TRUE if the Nth signature block if found, FALSE otherwise.
 *
 * @note If NULL is passed in the output parameter(s), then those parameters will
 *       not be updated by this function
 *
 *****************************************************************************/
BOOL seciBootGetSigBlockByIndex(
        PTR_CHAINED_HEADER PtrExtImage,
        U32 SigBlockIndex,
        PU8 PtrPubKey,
        PU32 PtrPubKeySz,
        PU8 PtrImgDigest,
        PU32 PtrImgDigestSz,
        PU32 PtrSigBlkDesc
        );

/**
 * @Name: seciBootGetSbrEndLocation()
 *
 * @Description: Returns the end address of hardware and firmware SBR from the
 *               given SBR header
 *
 * @param[in]  PtrSbrHeader     - Pointer to the SBR header
 * @param[out] PtrHwSbrEndAddr  - Updates with the hardware SBR end address.
 *                                Passing NULL will skip the parameter update.
 * @param[out] PtrFwSbrEndAddr  - Updates with the firmware SBR end address.
 *                                Passing NULL will skip the parameter update.
 *
 * @note If NULL is passed in the output parameter(s), then those parameters
 *       will not be updated by this function
 *
 ******************************************************************************/
void seciBootGetSbrEndLocation(
        PTR_SBR_HEADER PtrSbrHeader,
        PU32 PtrHwSbrEndAddr,
        PU32 PtrFwSbrEndAddr
        );

/**
 * @Name: seciBootGetActiveSbrHeader()
 *
 * @Description: Determines the active SBR region which is loaded by the hardware
 *               and returns the starting location(SBR header)
 *
 * @return Valid PTR_SBR_HEADER on success otherwise NULL will be returned
 *
 *****************************************************************************/
PTR_SBR_HEADER seciBootGetActiveSbrHeader(void);

/**
 * @Name: seciBootDecryptSignBlock()
 *
 * @Description: This function decrypts the given chained signature block whose
 *               public key is matching with the available key in OTP or input
 *               public key hash and updates the output buffer with the
 *               decrypted hash and matching block index
 *
 * @param[in]  PtrSignHeader    - Valid Pointer to the chained image containing
 *                                the list of signature blocks.
 * @param[in]  PtrPubKeyHash    - Pointer to the public key hash which should be
 *                                used to decrypt the signature block. If NULL is
 *                                passed, public key hash from SOTP will be used
 *                                to decrypt.
 * @param[out] PtrDecryptedHash - Buffer which will be updated with the
 *                                decrypted hash.
 *                                Passing NULL will skip the parameter update.
 * @param[out] PtrDecryptByteCnt- Output parameter which will be updated with
 *                                the number of bytes that got decrypted.
 *                                Passing NULL will skip the parameter update.
 * @param[out] PtrSigBlkIdx     - Updated with the signature block index, whose
 *                                signature is decrypted.
 *                                Passing NULL will skip the parameter update.
 * @return SECI_AUTH_STS      Updated secure authentication status on failure
                                  OR returns zero on successful
 *
 * @note If NULL is passed in the output parameter(s), then those parameters
 *       will not be updated by this function
 * @note The PtrDecryptedHash buffer size should be able to hold
 *       SHALI_SHA_512_DIGEST_SIZE bytes
 * @note The PtrDecryptedHash buffer size should be able to hold
 *       RSA_4096_PUB_KEY_SIZE bytes
 * @note This function returns the information of the first matched signature
 *       block index
 *
 *****************************************************************************/
SECI_AUTH_STS seciBootDecryptSignBlock(
                                PTR_CHAINED_HEADER PtrSignHeader,
                                const PU32 PtrPubKeyHash,
                                PU8 PtrDecryptedHash,
                                PU32 PtrDecryptByteCnt,
                                PU8 PtrSigBlkIdx
                                );

/**
 *
 * @Name:  seciBootIsInternalErr()
 *
 * @Description: This function will return True if the error is caused
 *               due to internal firmware / hardware functionality otherwise FALSE.
 *
 * @param[in] AuthSts Secure Authentication firmware status
 *
 * @retval #TRUE    The error is caused by Internal Firmware/Hardware functionality
 *
 * @retval #FALSE   Error caused because of composite  image is not adhering  to
 *                  Firmware/Hardware security requirements.
 *****************************************************************************/
BOOL seciBootIsInternalErr(SECI_AUTH_STS AuthSts);

/**
 *
 * @Name:   seciBootAuthSignedImage()
 *
 * @Description: This function will authenticate the signatures of the components
 *               specified in the flags parameter.
 *
 * @param   PtrFwHeader - Pointer to the firmware header of the image to
 *                        check. The location of the FW header could be at OCM or Flash
 * @param   PtrFirmware - Points to the start address of firmware at SPI Flash
 *
 * @param   Flags -  Flags indicates components which needs to be authenticated.
 *
 * @return  #SECI_AUTH_STS - Status of the signature authetication.
 *
 *****************************************************************************/
SECI_AUTH_STS seciBootAuthSignedImage(
                    PTR_FW_HEADER PtrFwHeader,
                    PTR_FW_HEADER PtrFirmware,
                    PU32 PtrPubKeyHash,
                    U32 Flags
                    );

/**
 * @Name:      seciBootExtractPkcsHash
 *
 * @Description:  Determine the start of the hash from the PKCS#1 1.5 digest.
 *
 * @param[in]  PtrDigest          The decrypted digest
 * @param[in]  Length             The size of the decrypted digest in bytes
 * @param[in]  HashMode           Secure Hash algorithm to be used
 * @param[out] PPtrHash           Pointer to the start of the hash in decrypted digest
 * @param[out] PtrHashAlgorithm   Pointer to a location to store the hash algorithm
 *
 * @return BOOL #TRUE if digest header found, #FALSE if not found
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
BOOL seciBootExtractPkcsHash(
        PU8 PtrDigest,
        U32 Length,
        U32 HashMode,
        PU8 *PPtrHash,
        PU8 PtrHashAlgorithm
        );

/**
 * @Name: seciBootGetInfo()
 *
 * @Description: This function gets the secure boot information structure
 *               (SECI_BOOT_INFO)
 *
 * @param[out] PtrSecBootInfo   - Updated with the secure boot information.
 *                                Passing NULL will skip the parameter update.
 *
 * @return Length of the data copied to the given buffer
 *
 * @note If NULL is passed in the output parameter(s), then the output parameter
 *       will not be updated by this function
 * @note If secure boot is not enabled, then this function just updates the
 *       SBMode and SBState fields of PtrSecBootInfo. Remaining fields are
 *       invalid and they are populated with value 0.
 * @note This function has got multiple returns
 *
 *****************************************************************************/
U32 seciBootGetInfo(PTR_SECI_BOOT_INFO PtrSecBootInfo);

/**
 *
 * @Name:   seciBootAuthComponent()
 *
 * @Description: This function will verify the signature of a component.
 *
 * @param[in] PtrImgData    - Pointer to the SECI_BOOT_IMAGE_DATA of the
 *                            image to authenticate.
 * @param[in] PtrPubKeyHash - Pointer to the public key hash which should be
 *                            used to authenticate the given image. If NULL
 *                            is passed, public key from SOTP will be used for
 *                            the authentication.
 * @param[out] PtrImageHash - Pointer to populate the hash of the image. This is
 *                            populated only if the image authentication is successful.
 *
 * @return  #SECI_AUTH_STS - Status of the Authentication operation.
 *
 *****************************************************************************/
SECI_AUTH_STS seciBootAuthComponent(
                    PTR_SECI_BOOT_IMAGE_DATA PtrImgData,
                    const PU32 PtrPubKeyHash,
                    PU8 PtrImageHash
                    );

/**
 * @Name: seciBootFindExtImageType()
 *
 * @Description: Search the specified type of the image by walking the chained
 *               header images.
 *
 * @param[in]  PtrFwHeader - Valid FW image header
 * @param[in]  ImageType   - Image type that needs to be found
 * @param[in]  RegionSize  - Max size of the region
 * @param[out] PtrExtImage - Updated with address (w.r.to PtrFwHeader) of the
 *                           specified ImageType if found. Otherwise NULL.
 *                           Passing NULL will skip the parameter update.
 *
 * @return TRUE if the specified image type is found. Otherwise FALSE.
 *
 * @note If NULL is passed in the output parameter(s), then those parameters
 *       will not be updated by this function
 * @note This function returns the information of the first matched image type
 *
 *****************************************************************************/
BOOL seciBootFindExtImageType(
        const PTR_FW_HEADER PtrFwHeader,
        const U32 ImageType,
        const U32 RegionSize,
        void **PtrExtImage
        );

/**
 *
 * @Name:  seciBootConvertSecModeToMessage
 *
 * @Description: Converts secure boot mode to a human readable message string
 *
 * @param SecBootMode - Secure Boot Mode
 *
 * @return Human readable message string
 *
 *****************************************************************************/
char *seciBootConvertSecModeToMessage(
            SECI_BOOT_MODE SecBootMode
            );


/**
 *
 * @Name:   seciBootAuthenticateSbrBLRegion()
 *
 * @Description: This function authenticates the SBR and BootLoader components
 *               present in the given SBR/Boot Loader region
 *
 * @param   SbrRegAddress - Specifies SBR/BootLoader region address
 * @param   PtrPubKeyHash - Pointer to the public key hash which should be used
 *                          to authenticate the boot loader region components.
 *
 * @return  #SECI_AUTH_STS - Status of the signature verify operation.
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
SECI_AUTH_STS seciBootAuthenticateSbrBLRegion(
                    U32     SbrBLRegAddress,
                    PU32    PtrPubKeyHash
                    );

/**
 *
 * @Name:   secBootPopulateImageData()
 *
 * @Description: This function will populate the image data
 *               specified in the parameter.
 *
 * @param   PtrFwHeader - Pointer to the firmware header of the image to
 *                        check. The location of the FW header could be at OCM or Flash
 * @param   PtrFirmware - Points to the start address of firmware at SPI Flash
 * @param   PtrImagesData - Points to image data structure to be filled with image data
 *
 * @return  #SEC_AUTH_STS - Status of the populate operation.
 *
 *****************************************************************************/
SECI_AUTH_STS seciBootPopulateImageData(
                    PTR_FW_HEADER   PtrFwHeader,
                    PTR_FW_HEADER   PtrFirmware,
                    PTR_SECI_BOOT_IMAGE_DATA PtrImageData
                    );


/** @} */

#endif

