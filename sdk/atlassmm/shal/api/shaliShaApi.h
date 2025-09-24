/***************************************************************************
 *                                                                         *
 *  (c) 2009-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  shaliShaApi.h
 *          Title:  SHA API
 *     Programmer:  Chris McCarty
 *  Creation Date:  Dec 15, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  11/07/22  KB        DCSG01363617: Moved SHA functionality to Secure HAL
 *  10/14/22  JA        DCSG01335161: Moved FW image and component authentication
 *                                    related APIs to haliSecureBoot.c
 *  05/10/22  ASV       DCSG01214199: Secure Authentication error handling
 *  03/30/22  LT        DCSG01020820: Add new HALI_SHA_HASH_CONTINUED to support
 *                      the consecutive hash operation with different source region
 *  03/06/22  ASV       DCSG01111165: Secure Boot: Configuration Image Signing Support
 *  09/27/21  KB        DCSG01046738: Update doxygen documentation
 *  09/03/21  CA        DCSG01012691: Added Encrypted hash entries definitions.
 *  07/20/21  CA        DCSG00999809: Adding efuse 384, RSA 3K support
 *  05/25/19  KF        PEXSW-1202: Add Doxygen descriptions
 *  02/10/19  KF        PEXSW-134: Added haliShaVerifySignedImage() defines
 *                      from MarGay to check signed firmware images in flash.
 *  12/15/16  BH        SCGCQ01218680:  from Margay project
 *                      and modified for Atlas
 *  07/07/16  DJG       Added a status result for hardware timeout
 *                      (SCGCQ01132881).
 *  06/09/16  DJG       Update for Margay hardware changes (SCGCQ01112649).
 *  08/13/14  SVN       SCGCQ00738755: Copyright header updated.
 *  11/01/13  SVN       SCGCQ00529871: Added HALI_SHA_STATUS_INVALID_PARAMETER
 *                      enum value in HALI_SHA_STATUS
 *  07/19/13  AKS       ER SCGCQ00418657: Updated doxygen documentation.
 *  02/21/11  TLV       Updates for Cobra, added SRK support
 *  12/15/09  CJM       Initial version.
 *
 *
 * Description
 * ------------
 *  This file contains the Secure HAL APIs for SHA.
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _SHALI_SHA_API_H
#define _SHALI_SHA_API_H


/** @addtogroup shaliSha SHA API
 *
 *  Provides Data structures and APIs for Secure Hash Algorithm
 *
 *  @{ */

/** Timeouts for SHA hardware operations */
#define SHALI_SHA_HW_TIMEOUT_DATA_REQ_US              (10)

/** SHA Hardware State Machine states */
#define SHALI_SHA_STATE_IDLE                          (0) /**< SHA Idle */
#define SHALI_SHA_STATE_CONFIG_VALID                  (1) /**< Configuration data valid */
#define SHALI_SHA_STATE_FIRST_128_BIT_RESULT_VALID    (2) /**< First 128 bits are valid */
#define SHALI_SHA_STATE_WAIT_FOR_LAST_DATA            (3) /**< Waiting for last data to be written */
#define SHALI_SHA_STATE_LAST_128_BIT_RESULT_VALID     (4) /**< Last 128 bits are valid */

/** Structure used for returning result data from SHA API functions */
typedef struct _SHALI_SHA_RESULT
{
    /** Union for bit, byte or dword wise access. */
    union
    {
        U8  Bytes[64];                               /**< Results bytes 0 - 63 */
        U32 Dword[16];                               /**< Results dwords 0 - 15 */
    } u;
} SHALI_SHA_RESULT, *PTR_SHALI_SHA_RESULT;

/** Structure used for passing key data to SHA API functions */
typedef struct _SHALI_SHA_HMAC_KEY
{
    /** Union for bit, byte or dword wise access. */
    union
    {
        /** Bitwise access. */
        struct
        {
            U32                 KeyValue31To0;        /**< HMAC Key bits   0 -  31 */
            U32                 KeyValue63To32;       /**< HMAC Key bits  32 -  63 */
            U32                 KeyValue95To64;       /**< HMAC Key bits  64 -  95 */
            U32                 KeyValue127To96;      /**< HMAC Key bits  96 - 127 */
            U32                 KeyValue159To128;     /**< HMAC Key bits 128 - 159 */
            U32                 KeyValue191To160;     /**< HMAC Key bits 160 - 191 */
            U32                 KeyValue223To192;     /**< HMAC Key bits 192 - 223 */
            U32                 KeyValue255To224;     /**< HMAC Key bits 224 - 255 */
        } Bits;
        U8  Bytes[32];                                /**< HMAC Key bytes 0 - 31 */
        U32 Dword[8];                                 /**< HMAC Key dwords 0 - 7 */
    } u;
} SHALI_SHA_HMAC_KEY, *PTR_SHALI_SHA_HMAC_KEY;

/** Enum for specifying HMAC key size to SHA API. */
typedef enum _SHALI_SHA_HMAC_KEY_SIZE
{
    SHALI_SHA_HMAC_KEY_NONE               = (0x00),   /**< No Key (UseSrk==True) */
    SHALI_SHA_HMAC_KEY_128                = (0x01),   /**< 128-bit HMAC key */
    SHALI_SHA_HMAC_KEY_192                = (0x02),   /**< 192-bit HMAC key */
    SHALI_SHA_HMAC_KEY_256                = (0x03)    /**< 256-bit HMAC key */
} SHALI_SHA_HMAC_KEY_SIZE;

/** Enum for specifying the hash algorithm */
typedef enum _SHALI_SHA_HASH_MODE
{
    SHALI_SHA2_HASH_SHA224                = (0x00),   /**< SHA2-224 */
    SHALI_SHA2_HASH_SHA256                = (0x01),   /**< SHA2-256 */
    SHALI_SHA2_HASH_SHA384                = (0x02),   /**< SHA2-384 */
    SHALI_SHA2_HASH_SHA512                = (0x03),   /**< SHA2-512 */
    SHALI_SHA3_HASH_SHA224                = (0x04),   /**< SHA3-224 */
    SHALI_SHA3_HASH_SHA256                = (0x05),   /**< SHA3-256 */
    SHALI_SHA3_HASH_SHA384                = (0x06),   /**< SHA3-384 */
    SHALI_SHA3_HASH_SHA512                = (0x07),   /**< SHA3-512 */
    SHALI_SHA_HASH_CONTINUED              = (0x08),   /**< For consecutive hash operation */
    SHALI_SHA_HASH_MAX
} SHALI_SHA_HASH_MODE;

/**
 * Enum for the return status from SHA API
 */
typedef enum _SHALI_SHA_STATUS
{
    SHALI_SHA_STATUS_SUCCESS              = (0x00),   /**< Operation completed successfully */
    SHALI_SHA_STATUS_INVALID_HMAC_KEY     = (0x01),   /**< Operation failed due to a HMAC key of invalid length being provided */
    SHALI_SHA_STATUS_MUTEX_ERROR          = (0x02),   /**< Operation failed due to error obtaining mutex */
    SHALI_SHA_STATUS_HW_BAD_STATE         = (0x03),   /**< Operation failed because SHA hardware was not in the ready state */
    SHALI_SHA_STATUS_NOT_INITIALIZED      = (0x04),   /**< Operation failed because SHA module has not been initialized */
    SHALI_SHA_STATUS_NO_SRK               = (0x05),   /**< Operation failed because no secret root key is available */
    SHALI_SHA_STATUS_INVALID_PARAMETER    = (0x06),   /**< Operation failed because invalid parameter is passed */
    SHALI_SHA_STATUS_TIMEOUT              = (0x07),   /**< Operation failed due to hardware timeout */
    SHALI_SHA_STATUS_CONTINUED            = (0x08),   /**< Operation status when SHALI_SHA_HASH_CONTINUED mode is set */
    SHALI_SHA_STATUS_FAILED               = (0x09),   /**< Generic failure status */
	SHALI_SHA_STATUS_MAX
} SHALI_SHA_STATUS;


#define RSA_3072_PUB_KEY_SIZE        (3072/8)                    /**< 3072 bit key in bytes */
#define RSA_4096_PUB_KEY_SIZE        (4096/8)                    /**< 4096 bit key in bytes */
#define SHALI_SHA_PUB_KEY_SIZE       (RSA_4096_PUB_KEY_SIZE)     /**< Max support key size in bytes */
#define SHALI_SHA_512_DIGEST_SIZE    (512/8)                     /**< 64 byte hash */
#define SHALI_SHA_384_DIGEST_SIZE    (384/8)                     /**< 48 byte hash */

#define SHALI_HASH_ENTRY_IMAGE_TYPE_KEY_WITH_HASH 3       /* HashImageType = KEY WITH HASH */
#define SHALI_HASH_ENTRY_ALGORITM_SHA3_512        0x62    /* HashAlgorithm = SHA3-512 */
#define SHALI_HASH_ENTRY_ALGORITM_SHA3_384        0x61    /* HashAlgorithm = SHA3-384 */
#define SHALI_HASH_ENTRY_ENC_RSA3072              6       /* EncryptionAlgorithm = RSA3072 */
#define SHALI_HASH_ENTRY_ENC_RSA4096              5       /* EncryptionAlgorithm = RSA4096 */



/* Function Prototypes */


/**
 *
 * @Name:   shaliShaByteCntConfig()
 *
 * @Description: This function will configure the byte count register of the
 *               Hash engine.
 *
 * @param[in] ByteCount - The size of data byte that Hash engine needs to calculate
 *
 *****************************************************************************/
void shaliShaByteCntConfig(U32 ByteCount);

/**
 *
 * @Name:   shaliShaGenHashValue()
 *
 * @Description: This function will perform a hardware accelerated calculation
 *               of a hash value using the specified algorithm.
 *
 * @param[in]  HashMode     - Secure Hash algorithm to be used
 * @param[in]  PtrSrcData   - Pointer to the Source data to be used in the calculation
 * @param[in]  ByteCount    - The size of the source data in bytes
 * @param[out] PtrHashValue - Pointer to the resulting n-bit hash value
 *
 * @return #SHALI_SHA_STATUS - Status of the SHA operation.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
SHALI_SHA_STATUS shaliShaGenHashValue(
                    SHALI_SHA_HASH_MODE HashMode,
                    PU8 PtrSrcData,
                    U32 ByteCount,
                    PTR_SHALI_SHA_RESULT PtrHashValue
                    );

/**
 *
 * @Name:   shaliShaGenHmacValue()
 *
 * @Description: This function will perform a hardware accelerated calculation
 *               of an HMAC value using the specified algorithm.
 *
 * @param[in] HashMode   - Secure Hash algorithm to be used
 * @param[in] PtrSrcData - Pointer to the Source data to be used in the calculation
 * @param[in] ByteCount  - The size of the source data in bytes
 * @param[in] PtrHmacKey - Pointer to the HMAC key to be used in the calculation
 * @param[in] KeyLength  - The size of the HMAC key, 128, 196, or 256-bit keys
 *                         are supported.
 * @param[in] UseSrk     - Set to 1 if Secret Root Key should be used instead
 *                         of PtrHmacKey.  When this is 1, PtrHmacKey should
 *                         be NULL and KeyLength should be 0
 * @param[out] PtrHmacValue - Pointer to the resulting n-bit HMAC value
 *
 * @return #SHALI_SHA_STATUS - Status of the SHA HMAC operation.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
 SHALI_SHA_STATUS shaliShaGenHmacValue(
                    SHALI_SHA_HASH_MODE HashMode,
                    PU8 PtrSrcData,
                    U32 ByteCount,
                    PTR_SHALI_SHA_HMAC_KEY  PtrHmacKey,
                    SHALI_SHA_HMAC_KEY_SIZE KeyLength,
                    BOOL UseSrk,
                    PTR_SHALI_SHA_RESULT PtrHmacValue
                    );

/** @} */

#endif  // #ifndef _SHALI_SHA_API_H
