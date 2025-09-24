/***************************************************************************
 *                                                                         *
 *  (c) 2022-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  shaliSecBoot.h
 *          Title:  shal secure Boot specific functionalities
 *     Programmer:  Kishor Bhandari
 *  Creation Date:  Nov 18, 2022
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  ------------------------------------------------------------
 *  05/15/23  JA   DCSG01491361: CSET DCSG01476668: Remove API to enable debug
 *                               port for recovery
 *  03/20/23  JA   DCSG01453829: CSET DCSG01446469: Add API to program HW debug
 *                               registers from SBR
 *  01/12/23  KB   DCSG01399347: API segregation and name changes
 *  11/22/22  PT   DCSG01314154: Updated APIs for SMM integration
 *  11/17/22  KB   DCSG01363617: Initial version
 *
 *
 * Description
 * ------------
 *  This file contains APIs related to secure boot that accesses
 *  the secure hardware registers
 *-----------------------------------------------------------------------------
 */

#ifndef _SHALI_SECURE_BOOT_H
#define _SHALI_SECURE_BOOT_H

/** @addtogroup shaliSecBoot API
 *
 *  Provides Data structures and APIs for Secure Boot
 *
 *  @{ */

/** CCR debug/diagnostic registers that are configured through SBR */
typedef struct _SHALI_SEC_CCR_DBG_CFG
{
    /* Value of HW debug port disable register */
    U32 HwDbgPortDsbl;

    /* Value of MCPU authorization register */
    U32 McpuAuthEnbl;

    /* Value of Coresight authorization register */
    U32 CoreSightAuthEnbl;

    /* Value of Diagnostic hardware enable register */
    U32 DiagHwEnbl;

    /* Value of MCPU Write accessible register */
    U32 McpuWrAccessDsbl;
} SHALI_SEC_CCR_DBG_CFG, *PTR_SHALI_SEC_CCR_DBG_CFG;

/**
 *
 * @Name:   shaliSecBootStatusRegWrite()
 *
 * @param Value - Value which needs to be written to the secure boot status
 *
 * @Description: This function sets the given value in the secure boot status
 *               register.
 *
 * @note Once SMM is in place, this function needs to call the SMM API
 *
 *****************************************************************************/
void shaliSecBootStatusRegWrite(U32 Value);

/**
 *
 * @Name:   shaliSecBootDebugPortsOff()
 *
 * @Description: This function disables the debug ports and returns the existing
 *               debug port mask value
 *
 * @return Current debug port mask value
 *****************************************************************************/
U32 shaliSecBootDebugPortsOff(void);


/*
 * @Name:   shaliSecBootIsSecureAddress()
 *
 * @Description: Look-up if the address range falls within the secure access table
 *
 * @param StartAddress - Start of the access range
 * @param Size - Size of the access
 *
 * @return TRUE if range is within the table, otherwise FALSE
 *
 *****************************************************************************/
BOOL shaliSecBootIsSecureAddress(U32 StartAddress, U32 Size);


/**
 *
 * @Name:   shaliSecBootSOTPWrProtect()
 *
 * @Description: This function disables the write access to the SOTP
 *
 *****************************************************************************/
void shaliSecBootSOTPWrProtect(void);

/**
 * @Name: shaliSecBootDebugPortCfgGet()
 *
 * @Description: This function gets current values of CCR debug or diagnostic
 *               registers.
 *
 * @param[out] PtrCcrCfg - Updates with the current CCR values that have been
 *                         programmed. Passing NULL will skip the parameter
 *                         update.
 *
 * @note This function returns the values of the CCR diagnostic registers.
 *
 *****************************************************************************/
void shaliSecBootDebugPortCfgGet(
        PTR_SHALI_SEC_CCR_DBG_CFG PtrCcrCfg
        );

/**
 * @Name: shaliSecBootDebugPortCfgFromSbr()
 *
 * @Description: This function configures the debug ports as per the values
 *               set in SBR.
 *
 * @param[out] PtrCcrCfg - Updates with the latest CCR values that have been
 *                         programmed by FW from SBR. Passing NULL will skip
 *                         the parameter update.
 *
 * @return TRUE if operation was successful, otherwise FALSE
 *
 *****************************************************************************/
BOOL shaliSecBootDebugPortCfgFromSbr(
        PTR_SHALI_SEC_CCR_DBG_CFG PtrCcrCfg
        );

/** @} */

#endif

