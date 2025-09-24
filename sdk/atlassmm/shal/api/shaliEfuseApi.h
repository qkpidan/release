/***************************************************************************
 *                                                                         *
 *  (c) 2016-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  shaliEfuseApi.h
 *          Title:  Atlas eFuse Hardware API
 *     Programmer:  David Golden
 *  Creation Date:  July 18, 2016
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  07/04/23  KB        DCSG01521506: Update shaliEfuseUpdateKey function header
 *  03/20/23  JA        DCSG01453829: CSET DCSG01444395: Add single API to update
 *                                    and invalidate key in SOTP
 *  01/09/23  KB        DCSG01399347: Moved APIs only needed for SMM to
 *                                    shalsmmiEfuseApi.h file
 *  11/21/22  AD        DCSG01360670: Add error code about SOTP WR protection
 *  11/07/22  KB        DCSG01363617: Move SOTP APIs to Secure HAL
 *  06/27/22  AD        DCSG01249968: Allow to invalidate the key if the key state
 *                                    is valid or in progress
 *  06/02/22  AH        DCSG01147886: Add SecureId read support
 *  05/10/22  SS        DCSG01198896: Add APIs to read and write the Kek salt
 *                                    and Kek HMAC key salt
 *  05/10/22  ASV       DCSG01214199: Adding HALI_EFUSE_STATUS_MAX
 *  05/06/22  KB        DCSG01102254: Add specific numeric values in status for
 *                                    easier debugging
 *  04/05/22  AD        DCSG01161604: Support SOTP B0 format
 *  03/30/22  LT        DCSG01020820: Declare seciEfuseReadSecVerNum and
 *                                    seciEfuseWriteSecVerNum API at header file
 *  12/10/21  CA        DCSG01045491: Added efuse status ecc error.
 *  09/03/21  CA        DCSG01012691: Reading values relative to UserDataNoEcc.
 *  07/20/21  CA        DCSG00999809: Adding efuse 384, RSA 3K support
 *  12/16/18  KF        PEXSW-800: Add functions to support FW validation
 *  12/12/18  KF        PEXSW-132: Correct PCD access width
 *  03/29/17  SS        SCGCQ01232362: Efuse pcd read function added
 *  12/15/16  BH        SCGCQ01218680: Imported from Margay project
 *  07/18/16  DJG       Initial version.
 *
 *
 * Description
 * ------------
 *  This file contains the Secure HAL APIs for SOTP.
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _SHALI_EFUSE_API_H
#define _SHALI_EFUSE_API_H

/** @addtogroup shaliEfuse eFuse Hardware API
 *
 *  The eFuse hardware provides a small amount of write-once data storage. The secure boot
 *  function utilizes this storage for the trusted public keys.
 *
 *  The first 8 bytes contain the status bytes of the 8 keys.
 *  The subseqent 32 * 8 bytes contain the SHA256 hashed public keys.
 *
 *  @{ */


/** Enum for the return status from eFuse API */
typedef enum _SHALI_EFUSE_STATUS
{
    SHALI_EFUSE_STATUS_SUCCESS             = 0x00,   /**< Operation completed successfully */
    SHALI_EFUSE_STATUS_NOTREADY            = 0x01,   /**< The eFuse hardware is not ready for read/write */
    SHALI_EFUSE_STATUS_NOTEMPTY            = 0x02,   /**< The specified location contains data */
    SHALI_EFUSE_STATUS_KEYINVALID          = 0x03,   /**< The eFuse location already contains an invalid key */
    SHALI_EFUSE_STATUS_FULL                = 0x04,   /**< No available empty eFuse locations */
    SHALI_EFUSE_STATUS_EMPTY               = 0x05,   /**< The key index location is unprogrammed */
    SHALI_EFUSE_STATUS_NOKEYS              = 0x06,   /**< No keys found with valid status in the eFuse hardware */
    SHALI_EFUSE_STATUS_TIMEOUT             = 0x07,   /**< An eFuse hardware command has timed out */
    SHALI_EFUSE_STATUS_NOTFOUND            = 0x08,   /**< The specified key was not found in the eFuse */
    SHALI_EFUSE_STATUS_INVALID_REQ         = 0x09,   /**< An illegal API request was made */
    SHALI_EFUSE_STATUS_ECC_ERROR           = 0x0A,   /**< Found ECC error on the efuse memory*/
    SHALI_EFUSE_STATUS_UNEXPECTED_BIT_SET  = 0x0B,   /**< Unexpected efuse bit is set during efuse programming */
    SHALI_EFUSE_STATUS_WR_PROTECTED        = 0x0C,   /**< SOTP can't be programmed as it's WR protected */
    SHALI_EFUSE_STATUS_HW_ERROR            = 0x0D,   /**< Generic HW error */
    SHALI_EFUSE_STATUS_FAILED              = 0x0E,   /**< Generic failure status */
    SHALI_EFUSE_STATUS_INVALID_PARAM       = 0x0F,   /**< Generic invalid parameter status */
    SHALI_EFUSE_STATUS_MAX
} SHALI_EFUSE_STATUS;

/** Enum for the Secure Boot Key status */
typedef enum _SHALI_OTP_SBK_STATUS
{
    SHALI_OTP_SB_KEY_AVAIL                 = 0x00,   /**< Slot to hold new key is available */
    SHALI_OTP_SB_KEY_UPD_IN_PROG           = 0x01,   /**< The key is being updated */
    SHALI_OTP_SB_KEY_VALID                 = 0x03,   /**< The key is valid */
    SHALI_OTP_SB_KEY_INVALID               = 0x07,   /**< The key is invalid (obsolete) */
} SHALI_OTP_SBK_STATUS;


#define SHALI_EFUSE_MAX_KEYS             (8)         /**< The maximum number of stored keys */
#define SHALI_EFUSE_KEY_SIZE             (SHALI_SHA_384_DIGEST_SIZE) /**< The number of bytes required for one key */
#define SHALI_EFUSE_KEY_SIZE_DWORDS      (SHALI_EFUSE_KEY_SIZE / 4)  /**< The number of Dwords required for one key */
#define SHALI_EFUSE_SEC_VER_TOTAL_NUM    (64)        /**< The total number of secure version bit supported from OTP */
#define SHALI_EFUSE_SEC_VER_DWORD_WIDTH  (32)        /**< The width of secure version number for each OTP dword */



/* Function Prototypes */

/**
 *
 * @Name:   shaliEfuseReadKey()
 *
 * @Description: This function reads a key entry from the eFuse hardware.
 *
 * @param[in]  Index        - eFuse Key Index
 * @param[out] PtrKeyStatus - Pointer to the location to receive the key status
 * @param[out] PtrKeyData   - Pointer to the location to receive the key data
 *
 * @return #SHALI_EFUSE_STATUS - Status of the operation.
 *
 *****************************************************************************/
SHALI_EFUSE_STATUS shaliEfuseReadKey( U32 Index, PU8 PtrKeyStatus, PU32 PtrKeyData );


/**
 *
 * @Name:   shaliEfuseFindFirstAvailableKey()
 *
 * @Description: This function locates the first available key entry in the
 *               eFuse hardware.
 *
 * @param[out] PtrIndex - Pointer to the location to receive the eFuse Key Index
 *
 * @return #SHALI_EFUSE_STATUS - Status of the operation.
 *
 *****************************************************************************/
SHALI_EFUSE_STATUS shaliEfuseFindFirstAvailableKey( PU32 PtrIndex );


/**
 *
 * @Name:   shaliEfuseFindKey()
 *
 * @Description: This function searches the eFuse area for a specific key
 *             value and returns its index.
 *
 * @param[in]  PtrKeyData - Pointer to the location containing the key data
 * @param[out] PtrIndex   - Pointer to the location to receive the eFuse Key Index
 *
 * @return #SHALI_EFUSE_STATUS - Status of the operation
 *
 *****************************************************************************/
SHALI_EFUSE_STATUS shaliEfuseFindKey( PU32 PtrKeyData, PU32 PtrIndex );


/**
 *
 * @Name:   shaliEfuseWriteSerVerNum()
 *
 * @Description: This function writes OTP bit corresponding to the security
 *               version number
 *
 * @param   SecVerNum - security version number needs to be updated at OTP
 *
 * @return #SHALI_EFUSE_STATUS - Status of the operation
 *
 *****************************************************************************/
SHALI_EFUSE_STATUS shaliEfuseWriteSecVerNum( U32 SecVerNum );

/**
 *
 * @Name:   shaliEfuseReadSecVerNum()
 *
 * @Description: This function reads security version number from the OTP
 *               user data register.
 *
 * @param[out] PtrSvn    - Pointer to the first available SVN OTP slot near to the
 *                         highest programmed bit
 * @param[out] PtrSvnVal - Pointer to the OTP value of SVN
 *
 * @retval SHALI_EFUSE_STATUS_INVALID_REQ - Invalid input data array
 * @retval SHALI_EFUSE_STATUS_NOTREADY    - Efuse SRK block is not ready to read/write data
 * @retval SHALI_EFUSE_STATUS_SUCCESS     - Security version number is retrieved successfully
 *
 *****************************************************************************/
SHALI_EFUSE_STATUS shaliEfuseReadSecVerNum( U32* PtrSvn, UL64* PtrSvnVal );

/**
 *
 * @Name:  shaliEfuseUpdateKey()
 *
 * @Description: Decrypts the keyupdate signature to get Keyhash, based on the given
 *               index and finds the next available slot to program the new public key
 *               in efuse.
 *
 * @param[in] KeyUpdateIdx  - The index common to both key update and signature
 * @param[in] PtrSigImgHdr  - Pointer to signature image Header
 * @param[in] SigImgSize    - Size of the signature image
 * @param[in] PtrKeyUpdtHdr - Pointer to Key Update image Header
 * @param[in] KeyUpdtSize   - Size of the Key Update image
 * @param[in] NewKeySigIdx  - Index of the signature with new key
 *                            Note: This parameter is only populated correctly
 *                            when the key digest is SHA3-512 to obtain the raw
 *                            public key for generating the SHA3-384 digest. For 
 *                            SHA3-384 and other key digests, this parameter does 
 *                            not contain valid value and hence should not be used
 *
 * @return #SHALI_EFUSE_STATUS - Status of the operation
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
SHALI_EFUSE_STATUS shaliEfuseUpdateKey(
                    U8   KeyUpdateIndex,
                    PU32 PtrSigImgHdr,
                    U32  SigImgSize,
                    PU32 PtrKeyUpdtHdr,
                    U32  KeyUpdtSize,
                    U8   NewKeySigIdx
                    );

/** @} */

#endif  // #ifndef _SHALI_EFUSE_API_H
