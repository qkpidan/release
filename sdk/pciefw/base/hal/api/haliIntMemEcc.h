/***************************************************************************
 *                                                                         *
 *  (c) 2008-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliIntMemEcc.h
 *          Title:  ECC Interface
 *     Programmer:  Kaushalender Aggarwal
 *  Creation Date:  Sept. 29, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  06/19/23  SS        DCSG01486514: CSET of DCSG01464487: Update ISR to
 *                      take extra parameter
 *  05/25/19  KF        PEXSW-1202: Add Doxygen descriptions
 *  09/06/18  KF        PEXSW-241: Added MemTest error details Struct
 *  02/16/18  JM        SCGCQ01576886: Support ECC for OCM.
 *  08/29/16  BP        SCGCQ01170352: Updated doxygen comments.
 *  12/02/14  MPB       SCGCQ00800226: Corrected comments in
 *                      HALI_ECC_ENABLE_DISABLE.
 *  08/13/14  SVN       SCGCQ00738755: Copyright header updated.
 *  08/07/13  AKS       ER SCGCQ00418657: Updated doxygen documentation.
 *  10/12/11  KP        SCGCQ00181766: Updated haliEccInit documentation.
 *  06/02/11  NSG       Fixed doxygen warning (SCGCQ00200333)
 *                      in the function header of haliEccConfigArmExceptions()
 *                      and enumeration HALI_ECC_ENABLE_DISABLE,
 *                      HALI_ECC_IMEM_BANK_ID, HALI_ECC_AXI_ERROR_RESPONSE_DIR
 *  05/10/11  NSG       Several updates for Cobra (SCGCQ00192091)
 *                        -Cobra specific modifications to
 *                         haliEccIsr()
 *                         haliEccInit()
 *                         haliEccGetAllSingle/DoubleBitErr()
 *                         haliEccClearSingle/DoubleBitErr()
 *                         haliEccGetSingle/DoubleBitErr()
 *                       -Added APIs
 *                         haliEccGetFirstDoubleBitErrDetails()
 *                         haliEccSetEcc()
 *                         haliEccConfigArmExceptions()
 *                         haliEccSetSyndrome()
 *                       -Removed APIs
 *                         haliEccSetRefreshMode()
 *                         haliEccReadAhead()
 *                         haliEccWriteCombine()
 *                         haliEccSkipECC()
 *                         haliEccGetFirstDoubleBitErrAddr()
 *                       -Modified oem callback signature and added enumeration
 *                        for memory banks and container structures for error
 *                        details.
 *  03/04/09  HLJ       Move and rename halEccIsr() to haliEccIsr() to reflect
 *                      the change in scope from an internal HAL function to
 *                      an exported HAL function.
 *  11/21/08  KA        OEM callback for ECC is passed as input parameter
 *                      in haliEccInit() function.
 *  09/29/08  KA        Initial version.
 *
 *
 * Description
 * ------------
 *  This file contain Macro and prototype declaration for Internal Memory ECC.
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _HALI_INTMEMECC_H
#define _HALI_INTMEMECC_H


/** @addtogroup haliEcc  Internal Memory Ecc Interface
 *
 *  Provides data structures and APIs for Internal Memory ECC Interface
 *
 *  @{ */

/** Mask for EccErrType field in HALI_ECC_BANK_ERR_DETAILS */
#define     HALI_OCM_STATUS_ALL_UNCORRECTABLE_ERRORS   (0x3D3D)

/** SBR offset 0xB8 (bit 24) to enable OCM Memory Test and POST */
#define     CCR_SBR_POST_MEM_TEST_IS_ENABLED   (*(volatile U32*)0xFFF006B8 & ((U32)1 << 24))


/** Enable or Disable ECC and AXI error response Mode. */
typedef enum _HALI_ECC_ENABLE_DISABLE
{
    /** Enable */
    HALI_ECC_ENABLE,
    /** Disable */
    HALI_ECC_DISABLE,
} HALI_ECC_ENABLE_DISABLE;


/** Bank ID - Slice 0 or Slice 1 */
typedef enum _HALI_ECC_IMEM_SLICE_ID
{
    /** IMEM Slice ID 0 */
    HALI_ECC_IMEM_SLICE_ID_0,
    /** IMEM Slice ID 1 */
    HALI_ECC_IMEM_SLICE_ID_1,
    /** Number of IMEM Slice */
    HALI_ECC_NUM_SLICES
} HALI_ECC_IMEM_SLICE_ID;

/** Enumeration containing AXI error response directions */
typedef enum _HALI_ECC_AXI_ERROR_RESPONSE_DIR
{
    /** AXI read error response */
    HALI_ECC_AXI_READ_ERROR_RESPONSE,
    /** AXI write error response */
    HALI_ECC_AXI_WRITE_ERROR_RESPONSE,
    /** AXI read and write error response */
    HALI_ECC_AXI_READ_WRITE_ERROR_RESPONSE
} HALI_ECC_AXI_ERROR_RESPONSE_DIR;

/** Enumeration containing the ECC Error Info types */
typedef enum _HALI_ECC_ERROR_INFO_TYPES
{
    /** Uncorrectable ECC Error */
    HALI_ECC_ERR_UNCORRECTABLE    =  0x0001,
    /** Correctable ECC Error */
    HALI_ECC_ERR_CORRECTABLE      =  0x0002,
    /** Write Parity Error(FLW) */
    HALI_ECC_ERR_WRITE_PARITY     =  0x0004,
    /** RMW Write Parity Error */
    HALI_ECC_ERR_RMW_WRITE_PARITY =  0x0008,
    /** RMW Read Parity Error */
    HALI_ECC_ERR_RMW_READ_PARITY  =  0x0010,
    /** Unsupported Command Error */
    HALI_ECC_ERR_UNSUPPORTED_CMD  =  0x0020,
    /** Current Ecc Errors */
    HALI_ECC_ERR_CURRENT          =  0x8000
} HALI_ECC_ERROR_INFO_TYPES;

/** First half of information captured for Unsupported Command ECC error on OCM. */
typedef struct _HALI_OCM_UNSUPPORTED_CMD_CAPTURE_0_BITS
{
    /** Captured address for an unsupported command. */
    U32 UnsupportedCmdAddr                                 : 22; // bit   0 : 21
    /** The captured length for and unsupported command. */
    U32 UnsupportedCmdLen                                  :  8; // bit  22 : 29
    /** The captured burst type for an unsupported command. */
    U32 UnsupportedCmdBurst                                :  2; // bit  30 : 31
} HALI_OCM_UNSUPPORTED_CMD_CAPTURE_0_BITS;

/** Second half of information captured for Unsupported Command ECC error on OCM. */
typedef struct _HALI_OCM_UNSUPPORTED_CMD_CAPTURE_1_BITS
{
    /** The captured ID field for an unsupported command */
    U32 UnsupportedCmdId                                   : 15; // bit   0 : 14
    /** The captured size for an unsupported command */
    U32 UnsupportedCmdSize                                 :  3; // bit  15 : 17
    /** The captured read/write transaction type for an unsupported command.
     *  0=Write command ,   1=Read command
     */
    U32 UnsupportedCmdReadOrWrite                          :  1; // bit  18
    U32 Reserved0                                          : 13; // bit  19 : 31
} HALI_OCM_UNSUPPORTED_CMD_CAPTURE_1_BITS;

/** Structure containing all captured information for unsupported command. */
typedef struct _HALI_OCM_UNSUPPORTED_CMD_CAPTURE
{
    /** First half of information captured for Unsupported Command ECC error on OCM. */
    HALI_OCM_UNSUPPORTED_CMD_CAPTURE_0_BITS  UnsupportedCmdCap0Bits;
    /** Second half of information captured for Unsupported Command ECC error on OCM. */
    HALI_OCM_UNSUPPORTED_CMD_CAPTURE_1_BITS  UnsupportedCmdCap1Bits;
} HALI_OCM_UNSUPPORTED_CMD_CAPTURE;

/** First half of information captured for a ReadModifyWrite(RMW) Parity Error. */
typedef struct _HALI_OCM_RMW_PARITY_ERR_CMD_CAPTURE_0_BITS
{
    /** The captured address for a RMW parity error. */
    U32 RmwParityErrAddr                                   : 22; // bits  0 : 21
    /** The captured RMW Flag for a RMW parity error. */
    U32 RmwParityErrRmwFlag                                :  1; // bits 22
    /** The captured RMW read/write transaction type for a
     *  parity error. 0=Write, 1=Read .
     */
    U32 RmwParityErrReadWriteFlag                          :  1; // bits 23
    /** The captured 64b/128b flag for a RMW parity error.
     *  0=64 bit write, 1=128 bit write.
     */
    U32 RmwParityErrLenFlag                                :  1; // bits 24
    /** The captured ECC Scrub flag for a RMW parity error. */
    U32 RmwParityErrEccScrubFlag                           :  1; // bits 25
    /** The captured Unsupported command flag for a RMW
     *  parity error.
     */
    U32 RmwParityErrUnsupportedCmdFlag                     :  1; // bits 26
    /** The captured Write Error flag for a RMW parity error. */
    U32 RmwParityErrWriteErrFlag                           :  1; // bits 27
    U32 Reserved0                                          :  4; // bits 28 : 31
} HALI_OCM_RMW_PARITY_ERR_CMD_CAPTURE_0_BITS;

/** Second half of information captured for a RMW Parity Error. */
typedef struct _HALI_OCM_RMW_PARITY_ERR_CMD_CAPTURE_1_BITS
{
    /** The captured number of b eats per command for a RMW parity error. */
    U32 RmwParityErrBeatsPerCmd                            : 12; // bits  0 : 11
    /** The captured ID field for a RMW parity error. */
    U32 RmwParityErrId                                     : 15; // bits 12 : 26
    U32 Reserved0                                          :  5; // bits 27 : 31
} HALI_OCM_RMW_PARITY_ERR_CMD_CAPTURE_1_BITS;

/** Structure containing all captured information for RMW parity error. */
typedef struct _HALI_OCM_RMW_CMD_CAPTURE
{
/** First half of information captured for a ReadModifyWrite(RMW) Parity Error. */
    HALI_OCM_RMW_PARITY_ERR_CMD_CAPTURE_0_BITS RmwParityErrCap0Bits;
/** Second half of information captured for a RMW Parity Error. */
    HALI_OCM_RMW_PARITY_ERR_CMD_CAPTURE_1_BITS RmwParityErrCap1Bits;
} HALI_OCM_RMW_CMD_CAPTURE;

/** First half of information captured for a Full Line Write(FLW) Error. */
typedef struct _HALI_OCM_FLW_PARITY_ERR_CMD_CAPTURE_0_BITS
{
    /** The captured address for a FLW parity error. */
    U32 FlwParityErrAddr                                   : 22; // bits  0 : 21
    /** The captured RMW Flag for a FLW parity error. */
    U32 FlwParityErrRmwFlag                                :  1; // bits 22
    /** The captured read/write transaction type for a FLW parity error.
     *  0=Write, 1=Read.
     */
    U32 FlwParityErrReadWriteFlag                          :  1; // bits 23
    /** The captured 64b/128b flag for a FLW parity error.
     *  0=64 bit write, 1=128 bit write.
     */
    U32 FlwParityErrLenFlag                                :  1; // bits 24
    /** The captured ECC Scrub flag for a FLW parity error. */
    U32 FlwParityErrEccScrubFlag                           :  1; // bits 25
    /** The captured Unsupported Cmd flag for a FLW parity error. */
    U32 FlwParityErrUnsupportedCmdFlag                     :  1; // bits 26
    /** The captured write error flag for a FLW parity error. */
    U32 FlwParityErrWriteErrFlag                           :  1; // bits 27
    U32 Reserved0                                          :  4; // bits 28 : 31
} HALI_OCM_FLW_PARITY_ERR_CMD_CAPTURE_0_BITS;

/* The second half of captured information on a Full Line Write(FLW) error. */
typedef struct _HALI_OCM_FLW_PARITY_ERR_CMD_CAPTURE_1_BITS
{
    /** The captured number of beats per command for a FLW parity error. */
    U32 FlwParityErrBeatsPerCmd                            : 12; // bits  0 : 11
    /** The captured ID field for a FLW parity error. */
    U32 FlwParityErrId                                     : 15; // bits 12 : 26
    U32 Reserved0                                          :  5; // bits 27 : 31
} HALI_OCM_FLW_PARITY_ERR_CMD_CAPTURE_1_BITS;

/** Structure containing all captured information for FLW parity error. */
typedef struct _HALI_OCM_FLW_PARITY_ERR_CMD_CAPTURE
{
/** First half of information captured for a FLW Parity Error. */
    HALI_OCM_FLW_PARITY_ERR_CMD_CAPTURE_0_BITS FlwParityErrCap0Bits;
/** Second half of information captured for a FLW Parity Error. */
    HALI_OCM_FLW_PARITY_ERR_CMD_CAPTURE_1_BITS FlwParityErrCap1Bits;
} HALI_OCM_FLW_PARITY_ERR_CMD_CAPTURE;

/** First half of information captured for an ECC error. */
typedef struct _HALI_OCM_ECC_ERR_CMD_CAPTURE_0_BITS
{
    /** The captured address for an ECC error. */
    U32 EccErrAddr                                         : 22; // bits  0 : 21
    /** The captured RMW Flag for an ECC error. */
    U32 EccErrRmwFlag                                      :  1; // bits 22
    /** The captured read/write transaction type for an ECC error.
     *  0=Write, 1=Read.
     */
    U32 EccErrReadWriteFlag                                :  1; // bits 23
    /** The captured 64b/128b flag for an ECC error.
     *  0=Write, 1=Read.
     */
    U32 EccErrLenFlag                                      :  1; // bits 24
    /** The captured ECC Scrub flag for an ECC error. */
    U32 EccErrEccScrubFlag                                 :  1; // bits 25
    /** The captured Uunsupported Cmd flag for an ECC error. */
    U32 EccErrUnsupportedCmdFlag                           :  1; // bits 26
    /** The captured Write Error flag for an ECC error. */
    U32 EccErrWriteErrFlag                                 :  1; // bits 27
    U32 Reserved0                                          :  4; // bits 28 : 31
} HALI_OCM_ECC_ERR_CMD_CAPTURE_0_BITS;

/** Second half of information captured for an ECC error. */
typedef struct _HALI_OCM_ECC_ERR_CMD_CAPTURE_1_BITS
{
    /** The captured number of beats per command for an ECC error. */
    U32 EccErrBeatsPerCmd                                  : 12; // bits  0 : 11
    /** The captured ID field for an ECC error. */
    U32 EccErrId                                           : 15; // bits 12 : 26
    U32 Reserved0                                          :  5; // bits 27 : 31
} HALI_OCM_ECC_ERR_CMD_CAPTURE_1_BITS;

/** Structure containing all captured information for an ECC error. */
typedef struct _HALI_OCM_ECC_ERR_CMD_CAPTURE
{
/** First half of information captured for an ECC error. */
    HALI_OCM_ECC_ERR_CMD_CAPTURE_0_BITS  EccErrCap0Bits;
/** Second half of information captured for an ECC error. */
    HALI_OCM_ECC_ERR_CMD_CAPTURE_1_BITS  EccErrCap1Bits;
} HALI_OCM_ECC_ERR_CMD_CAPTURE;


/* Structure to summarize first double bit error details for a bank (bank0 or bank1) */
typedef struct _HALI_ECC_BANK_FIRST_DBIT_ERR_DETAILS
{
    U8   DblBitErrDir;      /**<  Double bit error direction. 0 = Read, 1 = Write */
    U8   DblBitErrAxiID;    /**<  AXI ID when the double bit error occurred */
    U8   DblBitErrSyndrome; /**<  ECC syndrome for the first double bit error */
    U8   Reserved0;
    U32  DblBitErrAddress;  /**<  SRAM address for the first double bit error */
    U64  DblBitErrData;     /**<  SRAM data that caused the double bit error */
} HALI_ECC_BANK_FIRST_DBIT_ERR_DETAILS, *PTR_HALI_ECC_BANK_FIRST_DBIT_ERR_DETAILS;

/** Structure to show captured info for a particular ECC error for a bank (bank0 or bank1) */
typedef struct _HALI_ECC_BANK_ERR_DETAILS
{
    U32  SingleBitErrorCount;
    U32  DoubleBitErrorCount;

    HALI_ECC_BANK_FIRST_DBIT_ERR_DETAILS	FirstDblbitErrorDetails;

    union _HALI_ECC_BANK_ERR_DETAILS_U
    {
        /* Captured info for an unsupported cmd. */
        HALI_OCM_UNSUPPORTED_CMD_CAPTURE    UnsupportedCmdCapture;
        /* Captured info for a RMW command error. */
        HALI_OCM_RMW_CMD_CAPTURE            RmwParityCmdCapture;
        /* Captured info for a FLW parity error. */
        HALI_OCM_FLW_PARITY_ERR_CMD_CAPTURE FlwParityCmdCapture;
        /* Captured info for a ECC error. */
        HALI_OCM_ECC_ERR_CMD_CAPTURE        EccErrCmdCapture;
        /** Errors asserted. See first 6 bits of HALI_ECC_ERROR_INFO_TYPES.*/
        U32                                 EccErrType;
        U32 Dword[2];
        U32 Word[4];
        U32 Byte[8];
    } u;
} HALI_ECC_BANK_ERR_DETAILS, *PTR_HALI_ECC_BANK_ERR_DETAILS;

/**
 *
 * @Name:   PTR_HALI_ECC_ERROR_CALLBACK()
 *
 * @Description:    This "registered callback" function is called when
 *                  an internal ECC error interrupt occurs.
 *
 * @param   PtrEccErrDetails   Pointer to array of structures containing single
 *          bit and double bit error details on Bank0 and Bank1
 *
 *
 *****************************************************************************/
typedef void (*PTR_HALI_ECC_ERROR_CALLBACK)( PTR_HALI_ECC_BANK_ERR_DETAILS PtrEccErrDetails );





/**
 *
 * @Name:   haliEccInit()
 *
 * @Description:    Initialize the internal On Chip memory(OCM) ECC behavior.
 *                  Configure the internal on chip memory to interrupt on
 *                  ECC/Parity error. The On chip memory is handled via two
 *                  identical OCM block controllers.
 *
 * @param PtrEccErrorCallback   OEM callback to be called on ECC
 *                              error interrupt.
 *
 * @note This function assumes OCM has already been initialized at Start of Day
 *       and ECC is enabled.
 *
 *****************************************************************************/
void haliEccInit( PTR_HALI_ECC_ERROR_CALLBACK PtrEccErrorCallback );


/**
 *
 * @Name:   haliEccGetAllSingleBitErr()
 *
 * @Description:    This function returns the cumulative Single Bit Error Count
 *                  in the Internal Memory since the last reset for all banks
 *                  (Bank0 + Bank1).
 *
 * @return   Single Bit Error Counter Value for both banks (Bank0 + Bank1).
 *
 *
 *****************************************************************************/
U32 haliEccGetAllSingleBitErr( void );


/**
 *
 * @Name:   haliEccGetSingleBitErr()
 *
 * @Description:    This function returns the cumulative Single Bit Error Count
 *                  since the last reset for the selected bank in On Chip
 *                  Memory.
 *
 * @param BankId    Bank identifier for which this operation is requested.
 *
 * @return   Single Bit Error Counter Value.
 *
 * @note     For wrong Bank ID, Zero will be returned.
 *
 *****************************************************************************/
U32 haliEccGetSingleBitErr( HALI_ECC_IMEM_SLICE_ID BankId );



/**
 *
 * @Name:   haliEccClearSingleBitErr()
 *
 * @Description:    This API clears single bit errors on both On Chip Memory
 *                  banks.
 *
 *
 *****************************************************************************/
void haliEccClearSingleBitErr( void );


/**
 *
 * @Name:   haliEccClearAllErrors()
 *
 * @Description:    This API clears all OCM errors on both On Chip Memory banks.
 *
 *
 *****************************************************************************/
void haliEccClearAllErrors( void );


/**
 *
 * @Name:   haliEccGetErrDetails()
 *
 * @Description:    This API returns details of the
 *                  error type requested on the given OCM bank.
 * @param BankId            Bank identifier for which this operation is requested.
 * @param ErrorType         Determines which error information to return.
 * @param PtrErrorDetails   Pointer to structure where the first
 *                          ECC error details are to be populated.
 *
 *
 *****************************************************************************/
void haliEccGetErrDetails(HALI_ECC_IMEM_SLICE_ID BankId,
                          HALI_ECC_ERROR_INFO_TYPES ErrorType,
                          PTR_HALI_ECC_BANK_ERR_DETAILS PtrErrorDetails);


/**
 *
 * @Name:   haliEccIsr()
 *
 * @Description:    Handler for Internal Memory ECC interrupts. The registered
 *                  OEM callback is always called for any processing that an OEM
 *                  may wish to implement. If the OEM callback returns
 *                  then the interrupt is cleared.
 *
 * @param InterruptSource  - Interrupt source number
 * @param PtrIsrCtxUnused  - Pointer to interrupt data, which is currently unused
 *
 * @return HALI_INTR_SOURCE Interrupt source number
 *
 * @note  Uncorrectable errors should be handled by the ARM exception handler.
 *        Only if the exeception handler doesn't fault() is it possible for
 *        uncorrectable errors to be seen by this routine.
 *
 ******************************************************************************/
HALI_INTR_SOURCE haliEccIsr( HALI_INTR_SOURCE InterruptSource, VOID *PtrIsrCtxUnused );


/**
 *
 * @Name:   haliEccSetEcc()
 *
 * @Description:    This API sets ECC check bit for OCM on both memory banks.
 * @param   EnableDisable               Operation - whether to enable or disable
 *                                      ECC error checking.
 * @return  HALI_ECC_ENABLE_DISABLE     Previous value of ECC error check bit
 *                                      for IMEM.
 *
 *
 *****************************************************************************/
HALI_ECC_ENABLE_DISABLE haliEccSetEcc ( HALI_ECC_ENABLE_DISABLE EnableDisable );


/**
 *
 * @Name:   haliEccConfigArmExceptions()
 *
 * @Description:    This API provides interface to enable / disable the
 *                  AXI error response for OCM.
 *                  When an ECC error
 *                  occurs and AXI error response(s) are enabled, an
 *                  ARM exception will occur synchronously to the read/write access
 *                  based on access direction configuration and
 *                  ARM exception handling code will route that through to the
 *                  oemExceptionHandler and it is left to oems to handle this
 *                  exception.
 *
 * @param   Dir             Direction to enable/disable AXI error response.
 *                          #HALI_ECC_AXI_READ_ERROR_RESPONSE - Configure AXI read
 *                                                     error response.
 *                          #HALI_ECC_AXI_WRITE_ERROR_RESPONSE - Configure AXI write
 *                                                     error response.
 *                          #HALI_ECC_AXI_READ_WRITE_ERROR_RESPONSE - Configure AXI both
 *                                                     read and write error response.
 *
 * @param   EnableDisable   Whether to enable or disable AXI error response.
 *
 *****************************************************************************/
void haliEccConfigArmExceptions (HALI_ECC_AXI_ERROR_RESPONSE_DIR Dir,  HALI_ECC_ENABLE_DISABLE EnableDisable );


/**
 *
 * @Name:   haliEccSetSyndrome()
 *
 * @Description:    This API provides interface to Set the syndrome. This
 *                  syndrome is committed to memory when ECC is disabled.
 *
 *
 * @param   UpperSyndrome               Upper Syndrome that will be committed
 *                                      to memory when ECC is disabled.
 *
 * @param   LowerSyndrome               Lower Syndrome that will be committed
 *                                      to memory when ECC is disabled.
 *
 *
 *****************************************************************************/
void haliEccSetSyndrome(U8 UpperSyndrome, U8 LowerSyndrome);


/** @} */

#endif


