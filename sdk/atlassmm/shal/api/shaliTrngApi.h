/***************************************************************************
 *                                                                         *
 *  (c) 2011-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  shaliTrngApi.h
 *          Title:  TRNG API
 *     Programmer:  Travis Veldkamp
 *  Creation Date:  Feb 18, 2011
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  01/24/23  KB        DCSG01399347: Move APIs only applicable for shalsmm
 *                                    to shalsmm library
 *  11/22/22  PT        DCSG01314154: Modified APIs for SMM integration
 *  11/07/22  KB        DCSG01363617: Moved TRNG functionality to Secure HAL
 *  07/27/22  SS        DCSG01276584: Correct the number of words in entropy input
 *  06/02/22  AH        DCSG01147886: Add function to provide the random numbers based
 *                      on the size provided.
 *  05/17/22  SS        DCSG01193002: Update TRNG code to support Atlas2
 *  05/25/19  KF        PEXSW-1202: Add Doxygen descriptions
 *  08/29/16  BP        SCGCQ01170352: Updated Doxygen for Atlas.
 *  04/19/16  BP        SCGCQ01051249: Cleaned up Doxygen tags.
 *  01/06/15  GF        SCGCQ00811154: Updates related to new TRNG part for
 *                      Cub.
 *  08/13/14  SVN       SCGCQ00738755: Copyright header updated.
 *  12/06/13  JM        SCGCQ0056304: Added HALI_TRNG_INVALID_PARM to
 *                      HALI_TRNG_STATUS enumeration.
 *  07/19/13  AKS       ER SCGCQ00418657: Updated doxygen documentation.
 *  09/26/11  SBK       SCGCQ00177663.Renamed haliTRNGReset() to haliTrngReset()
 *                      for naming consistency as per review comments.
 *  02/18/11  TLV       Initial version.
 *
 *
 * Description
 * ------------
 *  This file contains the Secure HAL APIs for TRNG.
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _SHALI_TRNG_API_H
#define _SHALI_TRNG_API_H

/** @addtogroup shaliTrng True Random Number Generator API
 *
 *  APIs and data structures for True Random Number Generator implementation
 *
 *  @{ */

/** Maximum number of seeds that can be provided to TRNG. */
#define SHALI_TRNG_MAX_USER_SEEDS            (8)

/* Maximum number of personalization strings that can be provided to TRNG */
#define SHALI_TRNG_MAX_PERSON_STRINGS        (12)


/** Enum for the return status for TRNG functions */
typedef enum _SHALI_TRNG_STATUS
{
    SHALI_TRNG_SUCCESS                = 0x0, /**< Operation was successful */
    SHALI_TRNG_RESEED_NEEDED          = 0x1, /**< Operation failed due to reseed needed */
    SHALI_TRNG_BIST_FAILED            = 0x2, /**< Returned from shaliTrngInit() to indicate self-test failed */
    SHALI_TRNG_CONTINUOUS_TEST_FAILED = 0x3, /**< Continuous test failed */
    SHALI_TRNG_STARTUP_TEST_FAILED    = 0x4, /**< Startup test failed */
    SHALI_TRNG_ERROR                  = 0x5, /**< Hardware is in error state */
    SHALI_TRNG_TIMEOUT                = 0x6, /**< Timed out waiting for hardware */
    SHALI_TRNG_INIT_NEEDED            = 0x7, /**< Initialization needed */
    SHALI_TRNG_MUTEX_ERROR            = 0x8, /**< Failed to obtain the TRNG mutex */
    SHALI_TRNG_INVALID_PARM           = 0x9, /**< Invalid parameter provided */
    SHALI_TRNG_STANDBY                = 0xA, /**< TRNG is in standby mode */
} SHALI_TRNG_STATUS;


/** Enum for the commands accepted by the command register (0x10) */
typedef enum _SHALI_TRNG_COMMAND
{
   SHALI_TRNG_CMD_IDLE               = 0x0, /**< NOP */
   SHALI_TRNG_CMD_INSTANTIATE        = 0x1, /**< Create the initial seed */
   SHALI_TRNG_CMD_RESEED             = 0x2, /**< Re-create seed */
   SHALI_TRNG_CMD_GENERATE           = 0x3, /**< Generate random number */
   SHALI_TRNG_CMD_TEST               = 0x4, /**< Start self tests */
   SHALI_TRNG_CMD_UNINSTANTIATE      = 0x5, /**< Erase the internal state */
   SHALI_TRNG_CMD_STANDBY            = 0x6, /**< Switch to/from standby */
   SHALI_TRNG_CMD_RESET              = 0x7  /**< Reset */
} SHALI_TRNG_COMMAND;


/** Struct for the passing seeds to the TRNG reseed function */
typedef struct _SHALI_TRNG_SEEDS
{
    /** Union for structured & DWORD accesss */
    union
    {
        /** Structured access to seeds */
        struct
        {
            U32 Seed0; /**< Seed bytes  0 -  3 */
            U32 Seed1; /**< Seed bytes  4 -  7 */
            U32 Seed2; /**< Seed bytes  8 - 11 */
            U32 Seed3; /**< Seed bytes 12 - 15 */
            U32 Seed4; /**< Seed bytes 16 - 19 */
            U32 Seed5; /**< Seed bytes 20 - 23 */
            U32 Seed6; /**< Seed bytes 24 - 27 */
            U32 Seed7; /**< Seed bytes 28 - 31 */
        } SeedDwords;
        U32 Seeds[8]; /**< Seed dwords 0 -  7 */
    } u;
} SHALI_TRNG_SEEDS, *PTR_SHALI_TRNG_SEEDS;



/* Function Prototypes */

/**
 *
 * @Name:   shaliTrngReset()
 *
 * @Description: This function will initialize the TRNG HW block.
 *
 * @return SHALI_TRNG_STATUS - Initialization status
 *
 * @note This function may sleep.
 * @note This is intended to be called once after "Start of Day".
 * @note If BIST is to be performed, it should be done before initialization
 *       occurs otherwise configuration will be lost.
 *
 * @note This API is not defined for usage with main firmware
 *****************************************************************************/
SHALI_TRNG_STATUS shaliTrngReset(void);


/**
 *
 * @Name:   shaliTrngRandom()
 *
 * @Description: This function will return a random number via the "Random"
 *               parameter (pointer).  Random number is only valid if return
 *               value is SHALI_TRNG_SUCCESS
 *
 * @param[out] PtrRandom - Pointer to the random number generated by hardware
 *
 * @return SHALI_TRNG_STATUS - Status of the random number fetch
 *
 * @note This function has multiple returns.
 * @note This function may sleep.
 *
 *****************************************************************************/
SHALI_TRNG_STATUS shaliTrngRandom(PU32 PtrRandom);

/**
 *
 * @Name:   shaliTrngPowerSave()
 *
 * @Description: Configure the TRNG block low-power mode.
 *
 * @return  #SHALI_TRNG_STATUS - Status of the TRNG block
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
SHALI_TRNG_STATUS shaliTrngPowerSave(void);

/**
 *
 * @Name:   shaliTrngBIST()
 *
 * @Description: Performs built-in self test.
 *
 * @retval SHALI_TRNG_SUCCESS     - BIST was successful
 * @retval SHALI_TRNG_BIST_FAILED - BIST failed
 * @retval SHALI_TRNG_TIMEOUT     - BIST timed out
 *
 * @note BIST must be performed before TRNG initialization otherwise
 *       configuration done by shaliTrngInitialize() will be lost.
 *
 * @note This API is not defined for usage with main firmware
 *****************************************************************************/
SHALI_TRNG_STATUS shaliTrngBIST( void );

/**
 *
 * @Name:   shaliTrngGetRandom()
 *
 * @Description: This function provides the random numbers based on the
 *               size provided.
 *
 * @param[out] PtrTrngSeed - Pointer to copy the randon number data
 * @param[in]  SeedSize    - Number of bytes of randon number data required
 *                           and it should be in multiple of sizeof(U32)
 *
 * @retval TRUE if seeds are available else False.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
BOOL shaliTrngGetRandom(PU8 PtrTrngSeed, U32 SeedSize);

/** @} */

#endif  // #ifndef _SHALI_TRNG_API_H
