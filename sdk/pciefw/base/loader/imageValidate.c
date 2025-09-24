/***************************************************************************
 *                                                                         *
 *  (c) 2022-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  imageValidate.c
 *          Title:  FW Loader functionality for image validation
 *     Programmer:  Jaideep Aswal
 *  Creation Date:  November 02, 2022
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  03/29/24  KB    DCSG01652496: Add gImgValInFlashCompleted to indicate
 *                                completion of validation of image components
 *                                in flash
 *  03/11/24  SS    DCSG01634770: Add support for OEM family Id validation
 *  03/29/23  JA    DCSG01462853: Fix the image hash calculation logic
 *  02/01/23  MS    DCSG01429403: CSET DCSG01414684: Fixed coverity defect
 *  11/02/22  JA    DCSG01335158: Initial version
 *
 *
 * Description
 * ------------
 *  This file contains the Firmware loader functionality to locate and
 *  authenticate required image components in FLASH, to relocate the
 *  image to OCM and authenticate it post relocation.
 *
 *-------------------------------------------------------------------------
 */

#include "ldrIncludes.h"


#define HAL_FLASH_BASE                     ((U32)&Load$$FLASH_BASE$$Base)

#define INFO_TB_PRINTF(str)                if( ENABLE_TIME_BOOT )   \
                                                printf("LDR: %d %s %d usec\r\n", gBootTime, str, ldrTimerGetCount())


/** Maximum number of sections supported in an image */
#define MAX_IMAGE_SECTIONS_SUPPORTED       (32)

/** Global memory for creating the relocation table */
ELF_RELOCATED_IMAGE_MAP     gElfImageRelocMap;
ELF_RELOC_MAP_ENTRY         gElfRelocMapTable[ MAX_IMAGE_SECTIONS_SUPPORTED ];

/* Global variable to decide the firmware loader fault behaviour */
BOOL gImgValInFlashCompleted = FALSE;

/** Variables to hold SMM and Main FW Image's hash in Flash */
U8 sSmmImageHash[SHALI_SHA_512_DIGEST_SIZE];
U8 sMainFWImageHash[SHALI_SHA_512_DIGEST_SIZE];

/** Images entry point information */
extern IMAGES_ENTRY_POINT   gImagesEntryPoint;


/**
 *
 * @brief Function pointer type used to call SMM image
 *
 * @param ImageEntryPoint - Entry point of the image
 * @param ImageBase       - Address of the FW Loader image
 *
 *****************************************************************************/
typedef void (* PTR_IMAGE_START)( U32 ImageEntryPoint, U32 ImageBase );


/* Local Helper function */
static SECI_AUTH_STS imageAuthenticateInFlash( PTR_FW_HEADER PtrFwHeader, U32 Flags );
static SHALI_SHA_STATUS imageCalculateHash( PTR_CHAINED_HEADER PtrImage, ELF_RELOCATED_IMAGE_MAP ImageRelocMap, PU8 PtrImageHashInOCM );
static void imageRelocateAndAuthenticateInOcm( PTR_CHAINED_HEADER PtrChainedHeader, PU32 PtrImageEntryPoint, PU8 PtrImageHashInFlash );
static BOOL imageLocateAndValidateChecksum( PTR_FW_HEADER PtrActiveFwHeader, U32 ImageType, PTR_CHAINED_HEADER *PtrPtrImageHeader );

void imageValidateAndStart( PTR_FW_HEADER PtrActiveFwHeader );
U32 imageChecksum( U8 * PtrAddr, U32 Len );
void bootImage( U32 SmmEntryPoint, U32 MainFWImageEntryPoint, U32 ImageBase );

extern int Load$$FLASH_BASE$$Base;


#ifdef ENABLE_TIME_BOOT
U32 gBootTime = 0;   /* Used to snapshot the elasped time */

#define HAL_APB_TIMER1_BASE                     (0x2A0A0000)    // APB Timers 1 Base Address
#define HAL_APB_TIMER2_BASE                     (0x2A0B0000)    // APB Timers 2 Base Address
#define HAL_TIMER_CONTROL_STRUCT_MAX_ELEMENTS   (3)
#define HAL_TIMER_STRUCT_BASE_ELEMENT           (0)

/*
 * HAL_TIMER_CONTROL_STRUCTURE register map
 */
static const U32 sTimerControl[MAX_TIMERS][HAL_TIMER_CONTROL_STRUCT_MAX_ELEMENTS] =
{
    {   /* Timer 1 */
        HAL_APB_TIMER1_BASE + 0x00,           /* Timer 1 */
        HAL_APB_TIMER1_BASE + 0x04,           /* Timer prescalar 1 */
        HAL_APB_TIMER1_BASE + 0x08            /* Timer control 1 */
    },
    {   /* Timer 2 */
        HAL_APB_TIMER1_BASE + 0x0C,           /* Timer 2 */
        HAL_APB_TIMER1_BASE + 0x10,           /* Timer prescalar 2 */
        HAL_APB_TIMER1_BASE + 0x14            /* Timer control 2 */
    },
    {   /* Timer 3 */
        HAL_APB_TIMER2_BASE + 0x00,           /* Timer 1 */
        HAL_APB_TIMER2_BASE + 0x04,           /* Timer prescalar 1 */
        HAL_APB_TIMER2_BASE + 0x08            /* Timer control 1 */
    },
    {   /* Timer 4 */
        HAL_APB_TIMER2_BASE + 0x0C,           /* Timer 2 */
        HAL_APB_TIMER2_BASE + 0x10,           /* Timer prescalar 2 */
        HAL_APB_TIMER2_BASE + 0x14            /* Timer control 2 */
    }
};

/*
 * Timer register set
 */
typedef struct _HAL_TIMER_CONTROL
{
    union _HAL_TIMER_CONTROL_U
    {
        struct _HAL_TIMER_CONTROL_BITS
        {
            U32 TriggerSelect :  3;     /*  2:0 */
            U32 Up            :  1;     /*    3 */
            U32 Freeze        :  1;     /*    4 */
            U32 Reserved31_5  : 27;     /* 31:5 */
        } Bits;
        U32     Dword;
        U16     Word[2];
        U8      Byte[4];
    } u;
} HAL_TIMER_CONTROL, *PTR_HAL_TIMER_CONTROL;

/** Timer Control Structure */
typedef struct _HAL_TIMER_CONTROL_STRUCTURE
{
    U32 Timer;
    U32 Prescaler1;
    HAL_TIMER_CONTROL Control;

} HAL_TIMER_CONTROL_STRUCTURE, *PTR_HAL_TIMER_CONTROL_STRUCTURE;


/**
 *
 * @Name: ldrTimerGetCount()
 *
 * @Description: This function returns the current count value for HALI_TIMER_2
 *
 * @return The current timer count
 *
 *****************************************************************************/
U32 ldrTimerGetCount( void )
{
    PTR_HAL_TIMER_CONTROL_STRUCTURE ptrTimerControl;
    U32 count;

    ptrTimerControl =
         (PTR_HAL_TIMER_CONTROL_STRUCTURE)sTimerControl[ HALI_TIMER_2 ][HAL_TIMER_STRUCT_BASE_ELEMENT];

    count = ptrTimerControl->Timer;

    return count;
}


/**
 *
 * @Name: ldrSetBootTime()
 *
 * @Description: This function sets gBootTime
 *
 *****************************************************************************/
void ldrSetBootTime( void )
{
    /* Store FMC loader entry time */
    gBootTime = ldrTimerGetCount();
}

#endif


/**
 *
 * @Name:   imageChecksum()
 *
 * @Description: This function computes the checksum of the firmware image.
 *               The checksum is the additional of all DWORD values and the
 *               resulting checksum should be zero for a valid image.
 *
 * @param PtrAddr - The starting memory address to checksum and must be
 *                  DWORD aligned.
 * @param Len     - The number of bytes to checksum and must be an even
 *                  multiple of 4.
 *
 * @return U32: The 32-bit checksum.
 *
 * @note This function doesn't validate input parameter.
 *
 *****************************************************************************/
U32 imageChecksum( U8 *PtrAddr, U32 Len )
{
    U32  checksum = 0;
    U32 *ptrDwordAddr;

    /* Convert to Dword address & length */
    Len >>= 2;
    ptrDwordAddr = (U32 *)PtrAddr;

    /* Checksum image */
    while( Len-- )
    {
        checksum += *ptrDwordAddr++;
    }

    return checksum;
}


/**
 *
 * @Name:   imageCalculateHash()
 *
 * @Description: This function calculates the hash for an image post relocation.
 *               Computing the hash after relocation to OCM requires hashing the
 *               extended image header and the ELF tables from flash and hashing
 *               the binary section from OCM.
 *
 * @param[in]  PtrImage          - Valid Pointer to the chained image
 * @param[in]  ImageRelocMap     - Structure to hold the final image layout post relocation
 * @param[out] PtrImageHashInOCM - Pointer to be populated with the image hash
 *
 * @return #SHALI_SHA_STATUS - Status of the SHA operation.
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
SHALI_SHA_STATUS imageCalculateHash( PTR_CHAINED_HEADER PtrImage,
                                     ELF_RELOCATED_IMAGE_MAP ImageRelocMap,
                                     PU8 PtrImageHashInOCM )
{
    SHALI_SHA_STATUS    shaStatus;
    U32                 entry;
    U32                 address;
    U32                 byteCount;
    U32                 lastEntry;
    PU8                 ptrHashBuf = NULL;

    if( (PtrImageHashInOCM == NULL) ||
        (ImageRelocMap.TotalEntries == 0) )
    {
        return SHALI_SHA_STATUS_INVALID_PARAMETER;
    }

    /* Get the last entry from the table */
    lastEntry = (ImageRelocMap.TotalEntries - 1);

    /*
     * To perform a hash operation with two different source region-
     * The first step is configuring ByteCount that Hash engine expects to receive during the whole
     * digest generation cycle, ByteCount here equals to the total data each burst cycle will load
     * to the data port of the hash engine, which will output the digest when the total data written
     * to the data port equals to the ByteCount
     */
    shaliShaByteCntConfig( PtrImage->ImageSize );

    /* Check if there is only 1 entry, because FW needs to send
     * a valid destination buffer in that case.
     */
    if( lastEntry == 0 )
    {
        ptrHashBuf = PtrImageHashInOCM;
    }

    /* Populate address and bytecount for 1st entry */
    address   = ImageRelocMap.PtrEntryTable[0].ImgSectionAddr;
    byteCount = ImageRelocMap.PtrEntryTable[0].ImageSectionSize;

    /* Load the 1st entry data to the hash engine, it will kick off the hash calculation
     * immediately when the data is written to the data port register.
     */
    shaStatus = shaliShaGenHashValue(
                    SHALI_SHA3_HASH_SHA512,
                    (PU8)address,
                    byteCount,
                    (PTR_SHALI_SHA_RESULT)ptrHashBuf);

    /* If destination buffer is valid then this is last entry, so return from here */
    if( ptrHashBuf != NULL )
    {
        return shaStatus;
    }

    /* Since the first entry is already fed to SHA engine, below loop starts from the second entry */
    for( entry = 1; entry < ImageRelocMap.TotalEntries; entry++ )
    {
        address   = ImageRelocMap.PtrEntryTable[entry].ImgSectionAddr;
        byteCount = ImageRelocMap.PtrEntryTable[entry].ImageSectionSize;

        /* FW needs to send a valid destination buffer in case of last entry */
        if( entry == lastEntry )
        {
            ptrHashBuf = PtrImageHashInOCM;
        }
        else
        {
            ptrHashBuf = NULL;
        }

        /* Load the data to the hash engine, it will kick off the hash calculation
         * immediately when the data is written to the data port register
         */
        shaStatus = shaliShaGenHashValue(
                        SHALI_SHA_HASH_CONTINUED,
                        (PU8)address,
                        byteCount,
                        (PTR_SHALI_SHA_RESULT)ptrHashBuf );

        /* Break the loop in case of failure */
        if( ((ptrHashBuf != NULL) && (shaStatus != SHALI_SHA_STATUS_SUCCESS)) ||
            (shaStatus != SHALI_SHA_STATUS_CONTINUED) )
        {
            break;
        }
    }

    return shaStatus;
}


/**
 *
 * @Name:   imageLocateAndValidateChecksum()
 *
 * @Description: This function locates an image in Flash and validate image checksum.
 *
 * @param[in]  PtrActiveFwHeader - Valid pointer to the Firmware header of active
 *                                 FW Loader image at SPI Flash
 * @param[in]  ImageType         - Image type that needs to be locate and validated
 * @param[out] PtrPtrImageHeader - Updated with address of the specified ImageType
 *                                 if found otherwise NULL.
 *
 * @return TRUE if the locate and validate operation is successful else FALSE.
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
BOOL imageLocateAndValidateChecksum( PTR_FW_HEADER PtrActiveFwHeader, U32 ImageType, PTR_CHAINED_HEADER *PtrPtrImageHeader )
{
    /* Locate SMM image in the flash and validate checksum */
    if( seciBootFindExtImageType( PtrActiveFwHeader,
                                  ImageType,
                                  MAX_FW_REGION_SIZE,
                                  (void**)PtrPtrImageHeader) )
    {
        INFO_PRINTF("Found imageType %x at %x size %d\r\n", ImageType, (U32)(*PtrPtrImageHeader), (*PtrPtrImageHeader)->ImageSize );

        /* Compute the checksum */
        if( imageChecksum( (U8 *)(*PtrPtrImageHeader), (*PtrPtrImageHeader)->ImageSize ) != 0 )
        {
            ERROR_PRINTF("Checksum failed, no go\r\n");
            return FALSE;
        }
    }
    else
    {
        ERROR_PRINTF("Not able to locate image \r\n");
        return FALSE;
    }

    return TRUE;
}


/**
 *
 * @Name:   imageValidateOEMFamily()
 *
 * @Description: This function will validate OEM family id of each components.
 *
 * @param[in] PtrFwHeader - Points to the start address of firmware loader at SPI Flash
 *
 * @return  #SEC_AUTH_STS - Status of the signature authentication.
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
static SECI_AUTH_STS imageValidateOEMFamily( PTR_FW_HEADER PtrFwHeader)
{
    PTR_CHAINED_HEADER      ptrChainedHeader = NULL;
    SECI_AUTH_STS           authSts = {0};

    if( PtrFwHeader == NULL)
    {
        seciUpdateExtndAddAuthErrsMacro( authSts, SEC_STS_ADDTL_SANITY_CHECK_ERRORS,
                                                  SEC_STS_INVALID_FW_HEADER );
        return authSts;
    }

    /* Move to the next component image */
    if( (PtrFwHeader->NextImageOffset != 0) && (PtrFwHeader->NextImageOffset != CONCAT_LAST_IMAGE_SIGNATURE) )
    {
        ptrChainedHeader = (PTR_CHAINED_HEADER)((PU8)PtrFwHeader + PtrFwHeader->NextImageOffset);
    }
    else
    {
        ptrChainedHeader = NULL;
    }

    /* Traverse all the component images and veify the OEM family ids for valid header types */
    while( ptrChainedHeader != NULL )
    {
        if( ((ptrChainedHeader->ChainedHeaderId.HeaderType == HEADER_TYPE_LSI) ||
             (ptrChainedHeader->ChainedHeaderId.HeaderType == HEADER_TYPE_OEM) ||
             (ptrChainedHeader->ChainedHeaderId.HeaderType == HEADER_TYPE_FIRMWARE)) &&
             (PtrFwHeader->OEMFamily != ptrChainedHeader->OEMFamily) )
        {
            ERROR_PRINTF("LDR: OEM family id mismatch for image %d\r\n", ptrChainedHeader->ImageIdentifier.ImageType);
            seciUpdateExtndAddAuthErrsMacro(authSts, SEC_STS_ADDTL_SANITY_CHECK_ERRORS,
                                                     SEC_STS_INVALID_FW_HEADER );
            return authSts;
        }

        /* Move to the next header */
        if( (ptrChainedHeader->NextImageOffset != 0) &&
            (ptrChainedHeader->NextImageOffset != CONCAT_LAST_IMAGE_SIGNATURE) )
        {
            ptrChainedHeader =
                (PTR_CHAINED_HEADER) (ptrChainedHeader->NextImageOffset + ((U32)ptrChainedHeader));
        }
        else
        {
            ptrChainedHeader = NULL;
        }
    } /* End of while */

    return authSts;
}


/**
 *
 * @Name:   imageAuthenticateInFlash()
 *
 * @Description: This function will authenticate the signatures of the components
 *               specified in the flags parameter.
 *
 * @param[in] PtrFwHeader - Points to the start address of firmware loader at SPI Flash
 * @param[in] Flags       - Flags indicates components which needs to be authenticated.
 *
 * @return  #SEC_AUTH_STS - Status of the signature authentication.
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
static SECI_AUTH_STS imageAuthenticateInFlash( PTR_FW_HEADER PtrFwHeader, U32 Flags )
{
    PTR_CHAINED_HEADER      ptrChainedHeader = NULL;
    SECI_BOOT_IMAGE_DATA    imagesData[HALI_IMAGE_TYPE_MAX];
    SECI_AUTH_STS           authSts = {0};

    if( PtrFwHeader == NULL)
    {
        seciUpdateExtndAddAuthErrsMacro( authSts, SEC_STS_ADDTL_SANITY_CHECK_ERRORS,
                                                  SEC_STS_INVALID_FW_HEADER );
        return authSts;
    }

    memset( imagesData, 0 , sizeof(SECI_BOOT_IMAGE_DATA)*HALI_IMAGE_TYPE_MAX );

    /* Move to the next component image */
    if( (PtrFwHeader->NextImageOffset != 0) && (PtrFwHeader->NextImageOffset != CONCAT_LAST_IMAGE_SIGNATURE) )
    {
        ptrChainedHeader = (PTR_CHAINED_HEADER)((PU8)PtrFwHeader + PtrFwHeader->NextImageOffset);
    }
    else
    {
        ptrChainedHeader = NULL;
    }

    /**
     * Traverse all the component images and the save the base address, image size of
     * the components and corresponding signature header that needs authentication.
     * Note: Image components can come in any order and component images and corresponding
     * signature blocks are scattered in the composite FW image. It becomes efficient to scan
     * entire chain header and authenticate after saving information.
     * This will reduce the mutiple flash reads.
     *
     *     Image Type       : HALI_IMAGE_TYPE_FW_LOADER
     *     Signature Type   : CONCAT_IMAGE_TYPE_SIGNATURE
     *
     *     Image Type       : CONCAT_IMAGE_TYPE_SMM
     *     Signature Type   : CONCAT_IMAGE_TYPE_GENERIC_SIG
     *
     *     Image Type       : CONCAT_IMAGE_TYPE_MAIN_FW
     *     Signature Type   : CONCAT_IMAGE_TYPE_GENERIC_SIG
     *
     *     Image Type       : CONCAT_IMAGE_TYPE_MFG
     *     Signature Type   : CONCAT_IMAGE_TYPE_GENERIC_SIG
     *
     *     Image Type       : HALI_IMAGE_TYPE_FT_BL
     *     Signature Type   : CONCAT_IMAGE_TYPE_SIGNATURE
     *
     *     Image Type       : HALI_IMAGE_TYPE_SBR
     *     Signature Type   : CONCAT_IMAGE_TYPE_SIGNATURE
     *
     */
    while( ptrChainedHeader != NULL )
    {
        if( ptrChainedHeader->ChainedHeaderId.HeaderType == HEADER_TYPE_LSI )
        {
            switch( ptrChainedHeader->ImageIdentifier.ImageType)
            {
                /* Save the Base address and size of the manufacturing image
                 * Manufacturing Image SHA value is computed including Header.
                 * Hence base addr includes Header and imagesize includes
                 * Header size too.
                 */
                case CONCAT_IMAGE_TYPE_MFG:
                {
                    imagesData[HALI_IMAGE_TYPE_MFG].PtrImageBaseAddr = (PU8)ptrChainedHeader;
                    imagesData[HALI_IMAGE_TYPE_MFG].ImageLen = ptrChainedHeader->ImageSize;
                    imagesData[HALI_IMAGE_TYPE_MFG].ImageType = HALI_IMAGE_TYPE_MFG;
                    break;
                }

                /* Save the Base address and size of the SMM image.
                 * SMM Image SHA value is computed including Header.
                 * Hence base addr includes Header and imagesize includes
                 * Header size too.
                 */
                case CONCAT_IMAGE_TYPE_SMM:
                {
                    /* Fill in ImagebaseAddress and ImageLen properly */
                    imagesData[HALI_IMAGE_TYPE_SMM].PtrImageBaseAddr = (PU8)ptrChainedHeader;
                    imagesData[HALI_IMAGE_TYPE_SMM].ImageLen = ptrChainedHeader->ImageSize;
                    imagesData[HALI_IMAGE_TYPE_SMM].ImageType = HALI_IMAGE_TYPE_SMM;
                    break;
                }

                /* Save the Base address and size of the Main Firmware image.
                 * Main Firmware Image SHA value is computed including Header.
                 * Hence base addr includes Header and imagesize includes
                 * Header size too.
                 */
                case CONCAT_IMAGE_TYPE_MAIN_FW:
                {
                    /* Fill in ImagebaseAddress and ImageLen properly */
                    imagesData[HALI_IMAGE_TYPE_MAIN_FW].PtrImageBaseAddr = (PU8)ptrChainedHeader;
                    imagesData[HALI_IMAGE_TYPE_MAIN_FW].ImageLen = ptrChainedHeader->ImageSize;
                    imagesData[HALI_IMAGE_TYPE_MAIN_FW].ImageType = HALI_IMAGE_TYPE_MAIN_FW;
                    break;
                }

                /* Save the FMC Loader Image details and corresponding signature Info */
                case CONCAT_IMAGE_TYPE_FT_BL:
                {
                    PTR_FLASHTBL_BOOTLDR_HEADER ptrFlashTableImageHeader;
                    PTR_CHAINED_HEADER          ptrBootLoader;

                    /*
                     * Get the FMC loader details from the flash table
                     */
                    ptrFlashTableImageHeader =
                        (PTR_FLASHTBL_BOOTLDR_HEADER) ((PU8) ptrChainedHeader +
                                                       ptrChainedHeader->OffsetToContent);
                    ptrBootLoader =
                        (PTR_CHAINED_HEADER) ((PU8) ptrFlashTableImageHeader +
                                                    ptrFlashTableImageHeader->BootLoaderOffset);

                    /* Update the imagesData structure for FMC loader */
                    imagesData[HALI_IMAGE_TYPE_FT_BL].PtrImageBaseAddr = (PU8)ptrBootLoader;
                    imagesData[HALI_IMAGE_TYPE_FT_BL].ImageLen = ptrBootLoader->ImageSize;
                    imagesData[HALI_IMAGE_TYPE_FT_BL].ImageType = HALI_IMAGE_TYPE_FT_BL;

                    /* Traverse the FMC loader image and check for signature block */
                    if( (ptrBootLoader->NextImageOffset != 0) &&
                        (ptrBootLoader->NextImageOffset != CONCAT_LAST_IMAGE_SIGNATURE) )
                    {
                        /* Point to the signature location and check if sign block exists */
                        ptrBootLoader =
                            (PTR_CHAINED_HEADER) (ptrBootLoader->NextImageOffset + ((U32)ptrBootLoader));

                        if( (ptrBootLoader->ChainedHeaderId.HeaderType == HEADER_TYPE_LSI) &&
                            (ptrBootLoader->ImageIdentifier.ImageType == CONCAT_IMAGE_TYPE_SIGNATURE) )
                        {
                            imagesData[HALI_IMAGE_TYPE_FT_BL].PtrSigHeader = ptrBootLoader;
                        }
                    }
                    break;
                }

                /* Save the SBR image details and corresponding signature Info */
                case CONCAT_IMAGE_TYPE_SBR:
                {
                    PTR_SBR_HEADER      ptrSbrHeader;
                    PTR_CHAINED_HEADER  ptrSigHeader;
                    U32                 hwSbrEnd = 0;
                    U32                 fwSbrEnd = 0;

                    /* Point to the SBR and get the SBR size */
                    ptrSbrHeader =
                        (PTR_SBR_HEADER) (ptrChainedHeader->OffsetToContent + ((U32)ptrChainedHeader));
                    seciBootGetSbrEndLocation(ptrSbrHeader, &hwSbrEnd, &fwSbrEnd);

                    /* Update the ImagesData structure for bootloader */
                    imagesData[HALI_IMAGE_TYPE_SBR].PtrImageBaseAddr = (PU8)ptrSbrHeader;
                    imagesData[HALI_IMAGE_TYPE_SBR].ImageLen = fwSbrEnd;
                    imagesData[HALI_IMAGE_TYPE_SBR].ImageType = HALI_IMAGE_TYPE_SBR;

                    /* Point to the signature location and check if sign block exists */
                    ptrSigHeader = (PTR_CHAINED_HEADER) ((U32) ptrSbrHeader + fwSbrEnd);
                    if( (ptrSigHeader->ChainedHeaderId.HeaderType == HEADER_TYPE_LSI) &&
                        (ptrSigHeader->ImageIdentifier.ImageType == CONCAT_IMAGE_TYPE_SIGNATURE) )
                    {
                        imagesData[HALI_IMAGE_TYPE_SBR].PtrSigHeader = ptrSigHeader;
                    }

                    break;
                }

                /* Save the Firmware loader image component signature Info */
                case CONCAT_IMAGE_TYPE_SIGNATURE:
                {
                    imagesData[HALI_IMAGE_TYPE_FW_LOADER].PtrSigHeader = ptrChainedHeader;
                    break;
                }

                /* Save the Manufacturing, SMM and Main FW Image component signature Info */
                case CONCAT_IMAGE_TYPE_GENERIC_SIG:
                {
                    switch( ptrChainedHeader->IdSpecificData & 0xFF )
                    {
                        /* In future if new components use "CONCAT_IMAGE_TYPE_GENERIC_SIG"
                         * header type, then new "CASE" statements can be included here.
                         */
                        case HALI_GENERIC_SIG_MFG_IMAGE_TYPE:
                        {
                            imagesData[HALI_IMAGE_TYPE_MFG].PtrSigHeader = ptrChainedHeader;
                            break;
                        }
                        case HALI_GENERIC_SIG_SMM_IMAGE_TYPE:
                        {
                            imagesData[HALI_IMAGE_TYPE_SMM].PtrSigHeader = ptrChainedHeader;
                            break;
                        }
                        case HALI_GENERIC_SIG_MAIN_FW_IMAGE_TYPE:
                        {
                            imagesData[HALI_IMAGE_TYPE_MAIN_FW].PtrSigHeader = ptrChainedHeader;
                            break;
                        }
                        default:
                        {
                            break;
                        }
                    }
                    break;
                }

                default:
                {
                    /* No action required for other images types for Authentication */
                    break;
                }
            }
        }

        /* Move to the next header */
        if( (ptrChainedHeader->NextImageOffset != 0) &&
            (ptrChainedHeader->NextImageOffset != CONCAT_LAST_IMAGE_SIGNATURE) )
        {
            ptrChainedHeader =
                (PTR_CHAINED_HEADER) (ptrChainedHeader->NextImageOffset + ((U32)ptrChainedHeader));
        }
        else
        {
            ptrChainedHeader = NULL;
        }
    } /* End of while */

    /* Authenticate the Manufacturing component Image if caller requested */
    if( Flags & HALI_AUTH_MFG_IMAGE_COMP )
    {
        authSts = seciBootAuthComponent( (PTR_SECI_BOOT_IMAGE_DATA)&imagesData[HALI_IMAGE_TYPE_MFG], NULL, NULL );
        if( secIsAuthStatusSuccessMacro(authSts) == FALSE )
        {
            seciUpdateAuthImgCompTypeMacro( authSts, HALI_IMAGE_TYPE_MFG );
            return authSts;
        }
    }

    /* Authenticate the SMM Image component if caller requested */
    if( Flags & HALI_AUTH_SMM_IMAGE_COMP )
    {
        authSts = seciBootAuthComponent( (PTR_SECI_BOOT_IMAGE_DATA)&imagesData[HALI_IMAGE_TYPE_SMM], NULL, &sSmmImageHash[0] );
        if( secIsAuthStatusSuccessMacro(authSts) == FALSE )
        {
            seciUpdateAuthImgCompTypeMacro( authSts, HALI_IMAGE_TYPE_SMM );
            return authSts;
        }
    }

    /* Authenticate the Main Firmware Image component if caller requested */
    if( Flags & HALI_AUTH_MAIN_FW_IMAGE_COMP )
    {
        authSts = seciBootAuthComponent( (PTR_SECI_BOOT_IMAGE_DATA)&imagesData[HALI_IMAGE_TYPE_MAIN_FW], NULL, &sMainFWImageHash[0] );
        if( secIsAuthStatusSuccessMacro(authSts) == FALSE )
        {
            seciUpdateAuthImgCompTypeMacro( authSts, HALI_IMAGE_TYPE_MAIN_FW );
            return authSts;
        }
    }

    return authSts;
}


/**
 *
 * @Name:  imageRelocateAndAuthenticateInOcm()
 *
 * @Description: This function relocates the image to OCM and authenticate the
 *               signature of the image post relocation (if secure boot enabled).
 *
 * @param[in]  PtrChainedHeader    - Valid pointer to the chained image
 * @param[out] PtrImageEntryPoint  - Valid pointer to be populated with Image entry point
 * @param[in]  PtrImageHashInFlash - Valid pointer to the image hash that needs to be compared with.
 *                                   This is unused parameter in case of non-secure boot.
 *
 * @note This function is expected to be called only for SMM and Main FW image.
 *       For any other image type, this function will fail Secure boot.
 *
 * @note This function is expected to be called once image authentication in the
 *       Flash is completed succesfully, so any failure in this function will
 *       result to Secure boot failure.
 *
 *******************************************************************************/
static void imageRelocateAndAuthenticateInOcm( PTR_CHAINED_HEADER PtrChainedHeader,
                                           PU32 PtrImageEntryPoint,
                                           PU8  PtrImageHashInFlash )
{
    SECI_AUTH_STS       authSts = {0};
    SHALI_SHA_STATUS    shaStatus;
    PU8                 ptrImageHashInOcm = NULL;
    BOOL                status;

    /* Initialize Image relocation map structure */
    gElfImageRelocMap.TotalEntries  = 0;
    gElfImageRelocMap.MaxEntries    = MAX_IMAGE_SECTIONS_SUPPORTED;
    gElfImageRelocMap.PtrEntryTable = gElfRelocMapTable;

    /*
     * Algorithm:
     * 1. Relocate the image to OCM.
     * 2. Calculate image hash (ELF tables from flash and relocated section from OCM).
     * 3. Compare calculated hash with the image hash that was calculated in Flash.
     *
     * NOTE: Step #2 and #3 are applicable, only if secure boot is enabled.
     */

    do
    {
        /* Only SMM and Main FW image is supported */
        if( (PtrChainedHeader->ImageIdentifier.ImageType != CONCAT_IMAGE_TYPE_SMM) &&
            (PtrChainedHeader->ImageIdentifier.ImageType != CONCAT_IMAGE_TYPE_MAIN_FW) )
        {
            seciUpdateExtndAddAuthErrsMacro( authSts, SEC_STS_ADDTL_SANITY_CHECK_ERRORS,
                                                      SEC_STS_INVALID_PARAMETER );
            break;
        }

        /* Relocate the image to OCM and populate gElfImageRelocMap */
        status = elfParseAndLoadSections(
                        (void *)PtrChainedHeader,
                        PtrChainedHeader->OffsetToContent,
                        PtrImageEntryPoint,
                        &gElfImageRelocMap,
                        PtrChainedHeader->ImageSize);

        if( status == FALSE )
        {
            seciUpdateExtndAddAuthErrsMacro( authSts, SEC_STS_ADDTL_GENERIC_ERRORS,
                                                      SEC_STS_UNCLASSIFIED_ERROR );
            break;
        }

        /* If Secure boot is enabled, perform image authentication in OCM */
        if( haliRegsAccessSecBootIsEnabled() == TRUE )
        {
            /* Allocate memory for the hash */
            ptrImageHashInOcm = malloc( SHALI_SHA_512_DIGEST_SIZE );
            if( ptrImageHashInOcm == NULL )
            {
                seciUpdateExtndAddAuthErrsMacro( authSts, SEC_STS_ADDTL_SANITY_CHECK_ERRORS,
                                                          SEC_STS_MEM_ALLOC_FAILURE );
                break;
            }

            /* Calculate image hash post relocation to OCM */
            shaStatus = imageCalculateHash( PtrChainedHeader, gElfImageRelocMap, ptrImageHashInOcm );
            if( shaStatus != SHALI_SHA_STATUS_SUCCESS )
            {
                seciUpdateExtndAddAuthErrsMacro( authSts, SEC_STS_ADDTL_COMP_HASH_GEN_ERRORS,
                                                          shaStatus );
                break;
            }

            /* Compare the computed Image hash in OCM to the image hash in Flash */
            if( memcmp( ptrImageHashInOcm, PtrImageHashInFlash, SHALI_SHA_512_DIGEST_SIZE ) != 0 )
            {
                seciUpdateExtndAddAuthErrsMacro( authSts, SEC_STS_ADDTL_GENERIC_ERRORS,
                                                          SEC_STS_HASH_COMPARE_FAILED );
                break;
            }
        }
    } while( FALSE );

    /* Free the memory */
    if( ptrImageHashInOcm != NULL )
    {
        free( ptrImageHashInOcm ) ;
    }

    /* Fail Secure boot for any failure */
    if( secIsAuthStatusSuccessMacro( authSts ) == FALSE )
    {
        /* Update source as FW Loader */
        seciUpdateAuthStsSrcMacro( authSts, SEC_STS_SRC_FW_LOADER );

        /* Fail the Secure Boot and Reset Chip. Below function will not return */
        seciBootUpdateStatus( FALSE, authSts );
    }
}


/**
 *
 * @Name:   imageValidateAndStart()
 *
 * @Description: This function validates SMM and Main Firmware image and
 *               call SMM entry point on success.
 *
 *               Algorithm:
 *               1. Locate images in flash and validate checksum.
 *               2. If secure boot is enabled, authenticate image's signature
 *                  in flash and save hash of the images.
 *               3. Relocate the images to OCM.
 *               4. If secure boot is enabled, calculate hash of the image
 *                  and compare with the hash from step #2.
 *               5. If all above validation is successful, call SMM entry point.
 *
 * @param[in] PtrActiveFwHeader - Valid pointer to the Firmware header of
 *                                active FW Loader image at SPI Flash
 *
 * @note This function is expected to be called by Core 0 only. Core 1 will
 *       directly jump to SMM image using the entry points stored by Core 0 here
 *
 *****************************************************************************/
void imageValidateAndStart( PTR_FW_HEADER PtrActiveFwHeader )
{
    PTR_CHAINED_HEADER      ptrChainHeaderMainFW = NULL;
    PTR_CHAINED_HEADER      ptrChainHeaderSmm = NULL;
    SECI_AUTH_STS           authSts = {0};

    do
    {
        INFO_PRINTF("LDR: Locate SMM image\r\n");

        /* Locate SMM image in flash and validate image checksum */
        if( imageLocateAndValidateChecksum( PtrActiveFwHeader, CONCAT_IMAGE_TYPE_SMM, &ptrChainHeaderSmm ) == FALSE )
        {
            break;
        }

        INFO_PRINTF("LDR: SMM image checksum passed\r\n");


        INFO_PRINTF("LDR: Locate Main FW image\r\n");

        /* Locate Main FW image in flash and validate image checksum */
        if( imageLocateAndValidateChecksum( PtrActiveFwHeader, CONCAT_IMAGE_TYPE_MAIN_FW, &ptrChainHeaderMainFW ) == FALSE )
        {
            break;
        }

        INFO_PRINTF("LDR: Main FW image checksum passed\r\n");

        /* If Secure boot is enabled, perform image authentication in Flash */
        if( haliRegsAccessSecBootIsEnabled() == TRUE )
        {
            INFO_PRINTF("Secure Boot: Authenticating SMM, Main FW Image and MFG image in flash\r\n");

            authSts = imageAuthenticateInFlash( PtrActiveFwHeader,
                                                (HALI_AUTH_SMM_IMAGE_COMP |
                                                 HALI_AUTH_MAIN_FW_IMAGE_COMP |
                                                 HALI_AUTH_MFG_IMAGE_COMP) );

            if( secIsAuthStatusSuccessMacro( authSts ) == FALSE )
            {
                ERROR_PRINTF("LDR: Signed Image Authentication Failed sts = %x\r\n", authSts.u.Dword);
                break;
            }

            INFO_TB_PRINTF("LDR: Signed Image Authentication Passed\r\n");
        }

        authSts = imageValidateOEMFamily( PtrActiveFwHeader);
        if( secIsAuthStatusSuccessMacro( authSts ) == FALSE )
        {
            ERROR_PRINTF("LDR: OEM Family id validation Failed sts = %x\r\n", authSts.u.Dword);
            break;
        }

        INFO_TB_PRINTF("LDR: OEM Family id validation Passed\r\n");

        /* Indicate that the image validation in flash is completed
         * This is used to decide the firmware loader fault behaviour
         * Any firmware loader fault before this point will return to
         * caller of firmware loader(IBR or FMC) . Any firmware loader
         * fault after this point will result into secure boot failure
         */
        gImgValInFlashCompleted = TRUE;

        /* NOTE: Any failure from this point will result into Secure boot failure
         *       and control will not go back to the caller.
         *
         * Relocate SMM and Main FW image to OCM and populate their entry points
         */

        /* Main FW image */
        imageRelocateAndAuthenticateInOcm( ptrChainHeaderMainFW, &gImagesEntryPoint.MainFWImageEntryPoint, &sMainFWImageHash[0] );

        INFO_PRINTF("LDR: Main FW image relocation and authentication Done\r\n");

        /* SMM image */
        imageRelocateAndAuthenticateInOcm( ptrChainHeaderSmm, &gImagesEntryPoint.SmmImageEntryPoint, &sSmmImageHash[0] );

        INFO_PRINTF("LDR: SMM relocation and authentication Done\r\n");

        INFO_TB_PRINTF("Booting SMM.. \r\n");

        /* Set the exit checkpoint here */
        haliRegsAccessSetCheckpoint( LDR_CHECK_POINT_EXIT_SUCCESS, ARM_CPU_CORE_NUM_0 );

        /* Will not return */
        bootImage( gImagesEntryPoint.SmmImageEntryPoint, NULL, (U32)PtrActiveFwHeader );

    } while( FALSE );


    /* If we are here, it means a valid SMM and Main FW image is not present.
     * This function will return and control will go back to caller (FMC or IBR)
     */
}


/**
 *
 * @Name:   bootImage()
 *
 * @Description: This function is used to boot SMM image.
 *
 * @param[in] SmmEntryPoint         - Entry point of SMM image
 * @param[in] MainFWImageEntryPoint - Entry point of main FW image
 * @param[in] ImageBase             - The base address of the FW loader image
 *
 *****************************************************************************/
void bootImage( U32 SmmEntryPoint, U32 MainFWImageEntryPoint, U32 ImageBase )
{
    PTR_IMAGE_START ptrImageStart;

    ptrImageStart = (PTR_IMAGE_START) SmmEntryPoint;
    ptrImageStart(MainFWImageEntryPoint, ImageBase);
}

