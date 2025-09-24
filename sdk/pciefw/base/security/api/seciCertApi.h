/***************************************************************************
 *                                                                         *
 *  (c) 2022-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  seciCertApi.h
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  10/10/24  VM   DCSG01808486: Add API to get securty setting details
 *  12/20/22  AH   DCSG01386640: Enable MFG Provisioning check for Read Cert,
 *                 Get Cert Info, Import Cert, Export CSR and Get Cert Chain Info APIs
 *  12/07/22  AH   DCSG01368377: Certificate Provisioning Code Refactoring.
 *  11/11/22  MS   DCSG01293529: Moved sec config page structure and defines
 *  10/14/22  AH   DCSG01339431: Add security key management APIs.
 *  08/25/22  SS   DCSG01302701: Initial version.
 *
 *
 * Description
 * ------------
 * This is API file for Certificate provisioning in security library
 *
 *-------------------------------------------------------------------------
 */

#ifndef _SECURITY_CERT_API_H
#define _SECURITY_CERT_API_H

#define SEC_MAX_SLOT_NUM                       8    // Max number of certificate slots supported

#define SEC_MAX_CERTIFICATE_CHAIN_LEN          4096 // 4KB Max size in byte of a certificate chain
#define SEC_MAX_NUM_CERTIFICATE_CHAIN          SEC_MAX_SLOT_NUM // Max number of certificate chain supported

#define SEC_MAX_CERT_SLOT_HEADER               8    // Slot Header
#define SEC_SUPPORTED_NUM_GROUP                1    // Group num supported.

/* Number of slots per slotgroups supported */
#define SEC_MAX_SLOTS_PER_GROUP                8

/* Number of slotgroups supported */
#define SEC_MAX_SLOT_GROUPS                    1

/* Security Certificate Page ID: FW uses the page Id to store SEC_CERTIFICATE internally.
 * FW stores a Certificate Chain per slot. Max slots are 8.
 * FW stores max 8 Certificate Chains. Page rage is from 0xEE40 (slot 0) to 0xEE47 (slot 7).
 */
#define SEC_CERT_PAGE_ID                           (0xEE40)

/* Security Key Page ID: FW uses the page Id to store SEC_KEY internally. */
#define SEC_KEY_PAGE_ID                            (0xEE50)

/* Security Manufacturing Page ID: FW gets the security Mfg settings from XML file */
#define SEC_MFG_PAGE_ID                            (0xEE51)

#define SEC_DMTF_DEVICE_INFO_MAX_SIZE          96              // Maximum bytes required to process DMTF othername device-info
#define SEC_DMTF_DEVICE_INFO_OID_EN_MAX_SIZE   32              // Maximum size required to support OID encoding DMTF Device Info
#define SEC_SUBFILE_DMTF_DEVICE_INF_TAG        "dmtfdevinf:"   // DMTF device id tag to be picked up from subject name file
#define SEC_SAN_OTHNAME_PCI_CMA_MAX_SIZE       128             // Maximum size in bytes for Subject Alternative Name PCI CMA Othername
#define SEC_SAN_OTHNAME_PCI_CMA_OID_MAX_SIZE   32              // Maximum size in bytes required to support OID encoding PCI CMA
#define SEC_X509V3_EXT_EKU_OID_EN_MAX_SIZE     32              // Maximum size in bytes required to support OID encoding for extended key usage

/** Max size of none. */
#define SEC_MAX_NONCE_SIZE                         (64)

/** Max size of HMAC key for Certificate and Key Config page */
#define SEC_MAX_HMAC_KEY_SIZE                      (32)

/** Max size of MAC. */
#define SEC_MAX_MAC_SIZE                           (64)

/* Max size in byte of a CSR (Certificate Sign Request) in DER format.*/
#define SEC_MAX_CSR_DER_LEN                        (1024)

/** AES key length in bit supported. */
#define SEC_KEK_KEY_BIT_LEN                        (256)

/** AES key length in byte supported. */
#define SEC_KEK_KEY_BYTE_LEN                       (SEC_KEK_KEY_BIT_LEN/8)

/** Max key records stored */
#define SEC_KEY_RECORD_MAX                         (2)

 /** Vendor Id length. */
#define SEC_MFG_CONFIG_VENDOR_ID_LEN               (8)

 /** Maximum Platform Serial Number length */
#define SEC_MFG_CONFIG_SERIAL_NUM_LEN              (24)

/*
 * Certificate is encoded in DER format.
 * - Second byte offset is length of certificate
 * - If MSB bit 8 = 0, bits 7-1 is length of certficate in bytes.
 * - If MSB bit 8 = 1, bits 7-1 is number of additional length octets (1 octet value = 1 byte value).
 * Third and following octets give the length of certificate, most significant digit first.  Since
 * max cert chain len we support is 4 KB so, max number of additional length octets is 2 (or 2 bytes).
 */
#define SEC_DER_CERTIFICATE_LEN_MSB_MASK            0x80
#define SEC_DER_CERTIFICATE_ADDITIONAL_LEN_MASK     0x7F

/**
 * Status codes for Security
 */
typedef enum _SEC_STATUS
{
    SEC_STATUS_GOOD = 0,                                     /**< No error */
    SEC_BAD_KEY_PAIR_PARAM = 1,                              /**< CDI/DI get failed */
    SEC_MEM_ALLOC_FAILED = 2,                                /**< Memory allocation failed */
    SEC_GENERIC_ERROR = 3,                                   /**< general error */
    SEC_INVALID_PARAM = 4,                                   /**< invalid parameter */
    SEC_MUTEX_ERROR = 5,                                     /**< Mutex error */
    SEC_GET_NONCE_FAILED  = 6,                               /**< Get Nonce failed */
    SEC_BUFFER_OVERFLOW_OCCURED = 7,                         /**< Passed buffer length is not sufficient */
    SEC_STATUS_WRITE_FAILED = 8,                             /**< Write operation failed */
    SEC_STATUS_READ_FAILED = 9,                              /**< Read operation failed */
    SEC_STATUS_MAC_BAD = 10,                                 /**< Security page has bad MAC */
    SEC_STATUS_NOT_PRESENT = 11,                             /**< Page is not present */
    SEC_STATUS_INVALID_SLOT_NUM = 12,                        /**< Invalid slot num */
    SEC_STATUS_INVALID_SLOT_GROUP_NUM = 13,                  /**< Invalid group num */
    SEC_STATUS_SLOT_SEALED = 14,                             /**< Contents of the specified slot cannot be altered */
    SEC_KEYPAIR_MBEDTLS_SEED_STATUS_FAILED = 15,             /**< Mbed TLS Random Number Generator seed failed */
    SEC_KEYPAIR_MBEDTLS_GENKEY_STATUS_FAILED = 16,           /**< Mbed TLS key pair generation failed */

    SEC_STATUS_AES_DATA_UNALIGNED = 17,                      /**< Data lenght is not 16-byte aligned */
    SEC_STATUS_AES_INVALID_KEY = 18,                         /**< Invalid AES key */
    SEC_STATUS_AES_ENCRYPTION_FAILED = 19,                   /**< Encryption failed */
    SEC_STATUS_AES_SET_ENCRYPTION_KEY_FAILED = 20,           /**< Set encryption key failed */
    SEC_STATUS_AES_DECRYPTION_FAILED = 21,                   /**< Decryption failed */
    SEC_STATUS_AES_SET_DECRYPTION_KEY_FAILED = 22,           /**< Set decryption key failed */
    SEC_STATUS_MD_INFO_GET_FAILED = 23,                      /**< Get message digest (md) info failed */
    SEC_STATUS_HKDF_GET_FAILED = 24,                         /**< HKDF key derivation failed */

    SEC_SHA_HMAC_HASHGEN_STATUS_FAILED = 25,                 /**< HASH operation failed */
    SEC_SHA_HMAC_KEY_GET_FAILED = 26,                        /**< HASH Key Get operation failed */
    SEC_SHA_HMAC_GET_FAILED = 27,                            /**< HASH Get operation failed */

    SEC_STATUS_EFUSE_READ_FAILED = 28,                       /**< Efuse Read operation failed */
    SEC_STATUS_EFUSE_WRITE_FAILED = 29,                      /**< Efuse Write operation failed */

    SEC_CSRGEN_STATUS_SN_NOT_TERMINATED = 30,                /**< Subject name is not null terminated */
    SEC_CSRGEN_STATUS_INVALID_CSR_LEN = 31,                  /**< Invalid CSR buffer length */
    SEC_CSRGEN_STATUS_INVALID_SN = 32,                       /**< Subject name is not valid: invalid lenght, non-printable char, invalid OID */
    SEC_CSRGEN_STATUS_GET_KEYPAIR_FAILED = 33,               /**< Get device key pair from Key Config Page failed */
    SEC_CSRGEN_STATUS_CONSTRUCT_CSR_FAILED = 34,             /**< Construct CSR in DER format failed */
    SEC_CSRGEN_STATUS_INVALID_SHA_ALGO = 35,                 /**< Invalid SHA algorithm */
    SEC_CSRGEN_SUBJECT_NAME_INVALID = 36,                    /**< Invalid subject name */

    SEC_CERT_INVALID_CERT = 37,                              /**< Invalid certificate */
    SEC_CERT_INVALID_SIG = 38,                               /**< Invalid certificate signature */
    SEC_CERT_INVALID_PUBLIC_KEY = 39,                        /**< Invalid public key in the certificate chain for the leaf certificate */
    SEC_CERT_ALREADY_PRESENT = 40,                           /**< Slot is already certificate provisioned */

    SEC_MFG_PROVISIONING_NOT_SUPPORTED = 41,                 /**< Manufacturing Provisioning is not supported */
    SEC_DEVICE_NOT_PROVISIONED = 42,                         /**< Device is not provisioned */
    SEC_STATUS_INVALID_SEALING_CDI = 43,                     /**< Invalid Sealing CDI */
    SEC_STATUS_IMAGES_DATA_GET_FAILED = 44,                  /**< Get Images data operation failed */
    SEC_STATUS_GET_MEASUREMENT_FAILED = 45,                  /**< Get measurement operation failed */
    SEC_STATUS_SMM_COMMAND_FAILED = 46,                      /**< SMM Secure Service Command failed */
    SEC_STATUS_KEY_ALREADY_PRESENT = 47                      /**< Key is already present in Key Page */
} SEC_STATUS;



/**
 * Base Hash Algorithm.
 */
typedef enum _SEC_HASH_ALGO_
{
   SEC_HASH_ALGO_SHA256 = 0x1,                               /**< Byte 0 Bit 0. SHA2-256 */
   SEC_HASH_ALGO_SHA384 = 0x2,                               /**< Byte 0 Bit 0. SHA2-384 */
   SEC_HASH_ALGO_SHA512 = 0x4,                               /**< Byte 0 Bit 0. SHA2-512 */
   SEC_HASH_ALGO_SHA3_256 = 0x8,                             /**< Byte 0 Bit 0. SHA3-256 */
   SEC_HASH_ALGO_SHA3_384 = 0x10,                             /**< Byte 0 Bit 0. SHA3-384 */
   SEC_HASH_ALGO_SHA3_512 = 0x20,                             /**< Byte 0 Bit 0. SHA3-512 */
} SEC_HASH_ALGO;


/**
 * Asymetric encryption algorithms for signature.
 */
typedef enum _SEC_ALGO_ECDSA
{
    SEC_ALGO_RSASSA_2048 = 0x1,                   /**<  TPM_ALG_RSASSA_2048 */
    SEC_ALGO_RSAPSS_2048 = 0x2,                   /**< Byte 0 Bit 1. TPM_ALG_RSAPSS_2048 */
    SEC_ALGO_RSASSA_3072 = 0x4,                   /**< Byte 0 Bit 2. TPM_ALG_RSASSA_3072 */
    SEC_ALGO_RSAPSS_3072 = 0x8,                   /**< Byte 0 Bit 3. TPM_ALG_RSAPSS_3072 */
    SEC_ALGO_ECDSA_ECC_NIST_P256 = 0x10,          /**< Byte 0 Bit 4. TPM_ALG_ECDSA_ECC_NIST_P256 */
    SEC_ALGO_RSASSA_4096 = 0x20,                  /**< Byte 0 Bit 5. TPM_ALG_RSASSA_4096 */
    SEC_ALGO_RSAPSS_4096 = 0x40,                  /**< Byte 0 Bit 6. TPM_ALG_RSAPSS_4096 */
    SEC_ALGO_ECDSA_ECC_NIST_P384 = 0x80,          /**< Byte 0 Bit 7. TPM_ALG_ECDSA_ECC_NIST_P384 */
    SEC_ALGO_ECDSA_ECC_NIST_P521 = 0x100,         /**< Byte 1 Bit 0. TPM_ALG_ECDSA_ECC_NIST_P521 */
} SEC_ALGO_ECDSA;

/*
 * Security management supported version numbers
 */
typedef struct _SEC_VERSION
{
    struct
    {
        U16    major :4;
        U16    minor :4;
        U16    update:4;
        U16    alpha :4;
    } version;                         /**< version number details */
} SEC_VERSION, *PTR_SEC_VERSION;

/*
 * Security management slot status
 */
typedef struct _SEC_SLOT_STATUS
{
    struct
    {
        U32    IsSlotInUse  : 1;          /* 1=Slot is in use - contains certificate */
        U32    IsSlotSealed : 1;          /* 1=Sealed slot can be used only once - valid even if IsSlotInUse is 0 */
        U32    Reserved     :30;          /* Reserved for future use */
    } Status;                             /* Bit-fields describes the status of a slot within a slot group */

    U8     SlotGroupNumber;               /* Slot group number - Only one slot group is supported */
    U8     SlotNumber;                    /* Slot number within the slot group - range from 0 to (SEC_MAX_SLOT_NUM - 1) */
    U16    CertChainLength;               /* Certificate Chain Length */
} SEC_SLOT_STATUS;


/*
 * SECURITY CONFIGURATION STRUCTURE
 * SEC_CONFIG holds the security config information
 * FW returns SEC_CONFIG on getting Security Info cmd
 */
typedef struct _SEC_CONFIG
{
    U8                              NumSlotGroups;                         /* 0x00 - Number of slot groups supported */
    U8                              NumSlots;                              /* 0x01 - Number of slots supported */
    U8                              Reserved02[2];                         /* 0x02 */
    SEC_VERSION                     SecurityRevision;                      /* 0x04 - Security revision */
    U16                             MaxCertChainLength;                    /* 0x06 - Max Certificate chain length (in bytes) */
    U32                             BaseAsymAlgo;                          /* 0x08 - Supported asymmetric algorithm */
    U32                             BaseHashAlgo;                          /* 0x0C - Supported hash algorithm */
    SEC_SLOT_STATUS                 SlotStatus[SEC_MAX_SLOT_NUM];          /* 0x10 - Slot status array */
} SEC_CONFIG, *PTR_SEC_CONFIG;

/*
 * SECURITY MANUFACTURING PAGE
 * FW gets the man. page info via XML
 */
typedef struct _SEC_MFG_PAGE
{
    U8                              EnableMfgProvisioningFlag;             /* 0x00 - Enable MFG Provisioning flag. If true, provisioning commands are accepted */
    U8                              EnableSPDMFlag;                        /* 0x01 - Enable SPDM flag. If true, SPDM (MCTP) Binding layer is Enabled */
    U8                              Reserved01[2];                         /* 0x02 */
    U8                              NumSlotGroups;                         /* 0x04 - Total number of slot groups */
    U8                              NumSlots;                              /* 0x05 - Total number of slots */
    U16                             MaxCertChainLength;                    /* 0x06 - Max Certificate chain length (in bytes) */
    U32                             SealedSlots;                           /* 0x08 - Contents of specified slots can not be altered */
    U32                             MgmtPTUpdatableSlots;                  /* 0x0C - Slots updated via management application */
    U32                             PopulatedSlots;                        /* 0x10 - Contents of populated slots can not be altered */
} SEC_MFG_PAGE, *PTR_SEC_MFG_PAGE;

/*
 * Security key data
 */
typedef union _SEC_KEY_DATA
{
    U32                             Dword[128];
    U16                             Word[256];
    U8                              Byte[512];
} SEC_KEY_DATA, *PTR_SEC_KEY_DATA;

/*
 * Security key record
 */
typedef struct _SEC_KEY_RECORD
{
    U16                             KeyDataSize;                            /* 0x00 - Key length */
    U16                             Reserved0;                              /* 0x02 */
    U32                             AdditionalKeyData;                      /* 0x04 - Additional Key Data */
    U32                             Reserved08[2];                          /* 0x08 */
    SEC_KEY_DATA                   KeyData;                                /* 0x10 - Key data */
} SEC_KEY_RECORD, *PTR_SEC_KEY_RECORD;

/*
 * Security key info
 */
typedef struct _SEC_KEY_INFO
{
    SEC_KEY_RECORD KeyRecordBoot[SEC_KEY_RECORD_MAX];  /* Using key record to store the flat keydata  */
    U8              KeyEncrptKey[SEC_KEK_KEY_BYTE_LEN]; /* Security Key Page unlock key */
} SEC_KEY_INFO, *PTR_SEC_KEY_INFO;

/*
 * Security MAC
 */
typedef union _SEC_MAC
{
    U32                             Dword[16];
    U16                             Word[32];
    U8                              Byte[64];
} SEC_MAC, *PTR_SEC_MAC;

/*
 * Security Nonce
 */
typedef union _SEC_NONCE
{
    U32                             Dword[16];
    U16                             Word[32];
    U8                              Byte[64];
} SEC_NONCE, *PTR_SEC_NONCE;

/*
 * SECURITY KEY STRUCTURE
 * SEC_KEY is used for storing Security Key information
 */
typedef struct _SEC_KEY
{
    SEC_MAC                   MAC;                                        /* 0x00 - MAC */
    SEC_NONCE                 Nonce;                                      /* 0x40 - Nonce */
    U8                        NumKeys;                                    /* 0x80 - Number of keys stored */
    U8                        Reserved81[3];                              /* 0x81 */
    U32                       Reserved84[3];                              /* 0x84 */
    SEC_KEY_RECORD            KeyRecord[SEC_KEY_RECORD_MAX];              /* 0x90 - Key records */
} SEC_KEY, *PTR_SEC_KEY;


/*
 * Security Certificate Chain
 */
typedef union _SEC_CERT_CHAIN
{
    U32                             Dword[1024];
    U16                             Word[2048];
    U8                              Byte[4096];
} SEC_CERT_CHAIN, *PTR_SEC_CERT_CHAIN;

/*
 * SECURITY CERTIFICATE STRUCTURE
 * SEC_CERTIFICATE is used for storing Certificate Chain
 */
typedef struct _SEC_CERTIFICATE
{
    U8                              SlotNumGroup;                           /* 0x00 - Slot number group */
    U8                              SlotNum;                                /* 0x01 - Slot number */
    U16                             CertChainLength;                        /* 0x02 - Certificate chain length */
    U8                              CertChainFlags;                         /* 0x04 - Certificate chain flags */
    U8                              Reserved05[3];                          /* 0x05 */
    U32                             BaseAsymAlgo;                           /* 0x08 - Supported asymmetric algorithm */
    U32                             BaseHashAlgo;                           /* 0x0C - Supported hash algorithm */
    SEC_MAC                         MAC;                                    /* 0x10 - MAC */
    SEC_NONCE                       Nonce;                                  /* 0x50 - Nonce */
    SEC_CERT_CHAIN                  CertificateChain;                       /* 0x90 - Certificate chain */
} SEC_CERTIFICATE, *PTR_SEC_CERTIFICATE;

/**
 * Security slot management actions
 */
typedef enum _SEC_SLOT_MGMT_ACTION
{
    SEC_SLOT_MANAGEMENT_ACTION_FREE_SLOT  = 0x1,           /**< free slot content */
} SEC_SLOT_MGMT_ACTION;

/**
 * Security Cert Chain Flags
 */
typedef enum _SEC_CERT_CHAIN_FLAG
{
    SEC_SLOT_CERT_CHAIN_FLAG_SEALED  = 0x1,           /**< sealed cert chain slot */
} _SEC_CERT_CHAIN_FLAG;


/**
 * @Name:  seciCertInfoGet()
 *
 * @Description: Gets the security information and fills security config structure.
 *
 * @param PtrBuf - Output security information.
 * @param AllocLen - Security data length allocated.

 * @return SEC_STATUS_GOOD if security config struct is successfully filled.
 * @return SEC_MEM_ALLOC_FAILED if memory allocation fails.
 * @return SEC_STATUS_READ_FAILED if security page read fails.
 * @return SEC_MFG_PROVISIONING_NOT_SUPPORTED if Mfg provisioning is not supported.
 *
 * @note This function has multiple returns
 *
 ******************************************************************************/
SEC_STATUS seciCertInfoGet( PU8 PtrBuf, U16 AllocLen );


/**
 * @Name:  seciImportCert()
 *
 * @Description: This function stores the certificate chain for a given slot group and slot number.
 *
 * @param SlotGroup - Slot Group Number
 * @param Slot - Slot Number
 * @param PtrCertData - Certificate data to import.
 * @param CertLen - Lenth of certificate
 *
 * @return SEC_STATUS_GOOD if Import Cert operation is successful.
 * @return SEC_INVALID_PARAM if any paramter is invalid.
 * @return SEC_MEM_ALLOC_FAILED if memory allocation fails.
 * @return SEC_STATUS_WRITE_FAILED if the security certificate page write fails.
 * @return SEC_CERT_ALREADY_PRESENT if Certificate is already present.
 * @return SEC_MFG_PROVISIONING_NOT_SUPPORTED if Mfg provisioning is not supported.
 *
 * @note This function has multiple returns
 *
 ******************************************************************************/
SEC_STATUS seciImportCert( U8 SlotGroup, U8 Slot, U8* PtrCertData, U16 CertLen );


/**
 * @Name:  seciSlotMgmt()
 *
 * @Description: This function performs an action on the given slot group and slot number.
 *
 * @param SlotGroup - Slot Group number.
 * @param Slot - Slot number.
 * @param Action - Slot management action SEC_SLOT_MGMT_ACTION
 *
 * @return SEC_STATUS_GOOD if slot mgmt operation is successful.
 * @return SEC_INVALID_PARAM if any paramter is invalid.
 * @return SEC_MEM_ALLOC_FAILED if memory allocation fails.
 * @return SEC_STATUS_WRITE_FAILED if the security certificate page write fails.
 * @return SEC_CERT_INVALID_CERT if Certificate is invalid.
 *
 ******************************************************************************/
SEC_STATUS seciSlotMgmt( U8 SlotGroup, U8 Slot , SEC_SLOT_MGMT_ACTION Action );


/**
 * @Name:  seciExportCsr()
 *
 * @Description: This function validates the reuqest, calls a generate CSR function
 *               and returns CSR (DER format) in input buffer with actual length of CSR info.
 *
 * @param SlotGroup - slot Group Number
 * @param Slot      - Slot number.
 * @param PtrCsrBuf - Buffer contains CSR info
 * @param CsrLen    - CSR buffer length
 *
 * @return SEC_STATUS_GOOD if export CSR operation is successful.
 * @return SEC_INVALID_PARAM if any paramter is invalid.
 * @return SEC_MEM_ALLOC_FAILED if memory allocation fails.
 * @return SEC_CSRGEN_STATUS_INVALID_CSR_LEN if CSR length is invalid.
 * @return SEC_GENERIC_ERROR Unable to get PCIe ID and revision info.
 * @return SEC_CERT_ALREADY_PRESENT if Certificate is already present.
 * @return SEC_MFG_PROVISIONING_NOT_SUPPORTED if Mfg provisioning is not supported.
 *
 * @note This function has multiple returns
 *
 ******************************************************************************/
SEC_STATUS seciExportCsr( U8 SlotGroup, U8 Slot, U8 *PtrCsrBuf, U16 CsrLen );


/**
 * @Name:  seciReadCert()
 *
 * @Description: This function reads the certificate chain for a given slot group and slot number.
 *
 * @param SlotGrpNum - SlotGroup Slot Group number.
 * @param SlotNum - Slot Number.
 * @param PtrCertBuf - Output certificate data.
 * @param AllocLen - Certificate data length allocated.
 *
 * @return SEC_STATUS_GOOD if read cert operation is successful.
 * @return SEC_INVALID_PARAM if any paramter is invalid.
 * @return SEC_MEM_ALLOC_FAILED if memory allocation fails.
 * @return SEC_STATUS_READ_FAILED if the security certificate page read fails.
 * @return SEC_STATUS_NOT_PRESENT if  the security certificate page is not present.
 * @return SEC_BUFFER_OVERFLOW_OCCURED if buffer overflow occurs.
 * @return SEC_MFG_PROVISIONING_NOT_SUPPORTED if Mfg provisioning is not supported.
 *
 * @note This function has multiple returns
 *
 ******************************************************************************/
SEC_STATUS seciReadCert( U8 SlotGrpNum, U8 SlotNum, PU8 PtrCertBuf, U16 AllocLen );


/**
 * @Name:  seciCertInit()
 *
 * @Description: Initialize the private variables for security key management.
 *               Generates ECDSA Key Pair.
 *
 * @return SEC_STATUS_GOOD if initialization (ECDSA Key Pair generation) is successful.
 * @return SEC_KEYPAIR_MBEDTLS_GENKEY_STATUS_FAILED if ECDSA key pair generation is not successful.
 * @return SEC_BAD_KEY_PAIR_PARAM if ECDSA Key Pair is invalid.
 *
 ******************************************************************************/
SEC_STATUS seciCertInit( void );


/**
 * @Name:  seciZeroize()
 *
 * @Description: This function zeroizes a buffer so that it can no longer be recovered
 *               even if the program memory is later compromised.
 *               When Firmware uses memset(), there is possibility that the compiler
 *               will optimize the code and it may remove memset() operation itself.
 *               Using volatile pointer in seciZeroize(), the compiler will not optimize
 *               the code. Using seciZeroize() will clear the memory location pointed by
 *               PtrBuf without optimizing the code.
 *
 * @param PtrBuf - Pointer to a buffer
 * @param Size - Size of buffer in bytes to zero out.
 *
 * @return pointer to buffer.
 *
 ******************************************************************************/
void *seciZeroize( void *PtrBuf, U32 Size );


/**
 * @Name:  seciKeyRead()
 *
 * @Description:  This function reads ECDSA key pair information from ECDSA key
 *                sSecEcdsaKeyPairContext.
 *
 * @param PtrKeyPair - Pointer to MbedTls keypair structure which this function
 *                          reads ECDSA key pair information from ECDSA key and
 *                          stores it to this MbedTls keypair structure.  This structure
 *                          needs to be initialized via mbedtls_ecdsa_init() before call
 *                          this function.
 *
 * @return SEC_STATUS_GOOD if Key is read successfully.
 * @return SEC_INVALID_PARAM if any paramter is invalid.
 *
 ******************************************************************************/
SEC_STATUS seciKeyRead( void *PtrKeyPair );


/**
 * @Name:  seciHmacGet()
 *
 * @Description: This function uses ApSha with HASH mode using SHA3-256 to compute
 *               accelerated HMAC value.
 *
 * @param PtrHmacKey - Buffer contains HMAC key. Support HMAC key length = 256-bit only,
 * @param PtrData - Buffer contains  input data to compute HMAC key
 * @param DataLen - Data buffer length
 * @param PtrHmacResult - Pointer to the resulting n-bit HMAC value
 *
 * @return SEC_STATUS_GOOD if HMAC value is computed successfully.
 * @return SEC_INVALID_PARAM if any paramter is invalid.
 * @return SEC_SHA_HMAC_HASHGEN_STATUS_FAILED if HMAC value computation fails
 *
 ******************************************************************************/
SEC_STATUS seciHmacGet( PU8 PtrHmacKey, PU8 PtrData, U16 DataLen, PU8 PtrHmacResult );


/**
 * @Name:  seciNonceValueGet()
 *
 * @Description: This function gets random numbers from the TRNG hardware and uses it
 *
 * @param PtrNonce - Buffer to contain nonce value
 * @param Size - Size of nonce buffer
 *
 * @return SEC_STATUS_GOOD if nonce completed successfully.
 * @return SEC_INVALID_PARAM if any paramter is invalid.
 * @return SEC_GET_NONCE_FAILED if any issue with getting the nonce from HW.
 *
 ******************************************************************************/
SEC_STATUS seciNonceValueGet( PU8 PtrNonce, U16 Size );


/**
 * @Name:  seciGetCertChainInfo()
 *
 * @Description: Returns Certificate Chain info from Sec. Cert. Page: CertChainFlags, CertChainLength.
 *
 * @param Slot - The given slot number.
 * @param PtrCertChainFlags - CertChainFlags pointer
 * @param PtrCertChainLength - CertChainLength pointer
 *
 * @return SEC_STATUS_GOOD if Sec. Cert. Page read operation is successful.
 * @return SEC_MEM_ALLOC_FAILED if memory allocation fails.
 * @return SEC_STATUS_READ_FAILED if Page read fails.
 * @return SEC_MFG_PROVISIONING_NOT_SUPPORTED if Mfg provisioning is not supported.
 *
 * @note This function has multiple returns
 *
 ******************************************************************************/
SEC_STATUS seciGetCertChainInfo( U8 Slot, PU8 PtrCertChainFlags, PU16 PtrCertChainLength );

/**
 * @Name:  seciMfgDetailsGet()
 *
 * @Description: Returns security settings from in-memory copy of MFG page.
 *
 * @return SEC_MFG_PAGE security settings from MFG page
 *
 ******************************************************************************/
SEC_MFG_PAGE seciMfgDetailsGet( void );

/**
 * @Name:  seciIsMfgProvisioningEnabled()
 *
 * @Description: Returns the information on MFG Provisioning flag.
 *
 * @return TRUE if MFG Provisioning flag is enabled.
 * @return FALSE if MFG Provisioning flag is not enabled.
 *
 ******************************************************************************/
BOOL seciIsMfgProvisioningEnabled( void );

#endif
