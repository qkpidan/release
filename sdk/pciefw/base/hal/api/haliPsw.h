/***************************************************************************
 *                                                                         *
 *  (c) 2019 - 2024 Broadcom. All Rights Reserved. Broadcom Confidential.  *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliPsw.h
 *          Title:  PCIe Serdes Wrapper (PSW) access
 *     Programmer:  Bradley Perry
 *  Creation Date:  September 11, 2017
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  09/30/24  SH    DCSG01801701 : Add haliPswSetLinkState API that enable/disable lane
 *  08/18/24  KD    DCSG01721782: Added an API to retrieve the QSKEW value
 *  05/29/19  PS    PEXSW-1207 : Add Doxygen module description
 *  11/15/17  BP    SCGCQ01233830: Initial version
 *
 * Description
 * ------------
 *  This file contains PSW access functions.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_PSW_H
#define _HALI_PSW_H
/** @addtogroup HALI PSW Serdes API
 *
 *  PSW Serdes API provides PSW structures and access definitions
 *
 *  @{ */

/** Structure defining Tx equalization values */
typedef struct _HALI_PSW_TX_EQ
{
    U8 Cm1;  /**< Override value for the tx_cm1_sel_ch<N> pin */
    U8 C0;   /**< Override value for the tx_c0_ch<N> pin */
    U8 Cp1;  /**< Override value for the tx_cp1_ch<N> pin */
    U8 Amp;  /**< Override value for the tx_amp_ch<N> pin */
} HALI_PSW_TX_EQ, *PTR_HALI_PSW_TX_EQ;

/** Return Code Values */
typedef enum _PSW_STATUS_CODE
{
    PSW_STATUS_SUCCESS            = 0x00,       /**< Success */
    PSW_STATUS_FAILED             = 0x01,       /**< Failed */
    PSW_STATUS_UNSUPPORTED        = 0x02,       /**< Unsupported */
    PSW_STATUS_INVALID_PARAM      = 0x03,       /**< invalid param */
} PSW_STATUS_CODE;

#define HALI_MEM_READ_32(addr)              (*(volatile U32*)(addr))
#define HALI_MEM_WRITE_32(addr, data)       (*(volatile U32*)(addr) = (data))

/**
 * @Name: haliPswGetVersion()
 *
 * @Description: Retrieves the revision number for a specific serdes
 *
 * @param SerdesNum - The serdes number for which info is to be retrieved
 *
 * @return Version number, or zero if invalid SerdesNum specified
 *****************************************************************************/
U8 haliPswGetVersion( U32 SerdesNum );

/**
 * @Name: haliPswIsLaneNumValid()
 *
 * @Description: Checks if the lane number is valid or not
 *
 * @param LaneNum    - The lane number for which info is to be retrieved
 *
 * @return TRUE: if lane number is valid, FALSE otherwise
 * @note Function has multiple returns
 *****************************************************************************/
BOOL haliPswIsLaneNumValid( U8 LaneNum );

/**
 * @Name: haliPswGetTxEq()
 *
 * @Description: Retrieves PSW Tx Equalization values for a specific Serdes
 *
 * @param SerdesNum - The serdes number for which info is to be retrieved
 *
 * @return Tx equlization values for selected serdes
 *****************************************************************************/
HALI_PSW_TX_EQ haliPswGetTxEq( U32 SerdesNum );

/**
 * @Name: haliPswGetRxEq()
 *
 * @Description: Retrieves PSW Rx Equalization values for a specific Serdes
 *
 * @param SerdesNum - The serdes number for which info is to be retrieved
 * @param Parsel - The parsel coefficient to use in DFE adaptation loops to
 *                 select the desired value. See PSW spec for details.
 *
 * @return Signed value corresponding with selection parameters
 *****************************************************************************/
S8 haliPswGetRxEq( U32 SerdesNum, U32 Parsel );

/**
 * @Name: haliPswGetRxQskewEq()
 *
 * @Description: Retrieves the QSKEW number for a specific serdes
 *
 * @param SerdesNum - The serdes number for which info is to be retrieved
 *
 * @return QSKEW number, or zero if invalid SerdesNum specified
 *****************************************************************************/
S8 haliPswGetRxQskewEq( U32 SerdesNum );

/**
 * @Name: haliPswSetLinkState()
 *
 * @Description: Modify PSW lane register to enable/disable lane
 *
 * @param StationNum - The station in which lane you wish to change its link state is located
 * @param LaneNum - The index of the lane in which user wishes to change its link state
 * @param linkState - 0 to disable link. 1 to enable link

 * @return 0 if link state registers have been set successfully
           1 if invalid parameters were detected
 *****************************************************************************/
PSW_STATUS_CODE haliPswSetLinkState( U32 StationNum, U32 LaneNum, U8 linkState);

/** @} */
#endif

