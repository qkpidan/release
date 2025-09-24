/***************************************************************************
 *                                                                         *
 *  (c) 2009-2016 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliUart.h
 *          Title:  Command Line Interface over UART.
 *     Programmer:  Shameer Puthalan
 *  Creation Date:  June 22, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  04/19/16  BP        SCGCQ01051249: Cleaned up Doxygen tags.
 *  02/24/15  KAM       Initial version for Tiger based on Cub
 *
 *
 * Description
 * ------------
 *  This header file contains interface function for CLI over UART
 *
 *-----------------------------------------------------------------------------
 */


#if !defined _CLI_UART_H
#define _CLI_UART_H

#include "cliCore.h"
#include "xmodem.h"

/* UART XMODEM Time Out in miliseconds.
 * rx program used by Minicom identifies EOT character as an
 * EOT character followed by silent period on UART channel. Length of this
 * period is approx. 1005mSec. UART should wait atleast this much time before
 * retry or timeout.
 */
#define UART_XMODEM_TIMEOUT 2000

/* UART XMODEM Rx flush Time Out in miliseconds.
 * Used for ignoring received characters for the specific period of time.
 */
#define UART_XMODEM_RX_IGNORE_TIMEOUT 1000

/**
 * @Name: cliUartInitSession()
 *
 * @Description: This function creates and initializes CLI sesssion over UART.
 * @return - TRUE if CLI session created successfully.
 *
 *****************************************************************************/

BOOL cliUartInitSession(void);

/**
 * @Name: cliUartCloseSession()
 *
 * @Description: This function terminates CLI session over UART
 *
 *****************************************************************************/
void cliUartCloseSession(void);


/**
 *
 * @Name:   cliUartXmodemCallback()
 *
 * @Description: This function is a callback function used for XMODEM
 *               file transfer initiated from UART CLI.
 *
 * @param Action - Callback action identifier.
 * @param PtrBuffer - Buffer pointer for send or receive data.
 * @param BufLen - Size of data to be sent or received.
 * @param PtrCliSession - Pointer to the CLI session information structure.
 *
 * @retval - Callback action result status. TRUE - Success, FALSE - Failure
 *
 * @note
 *      This API must be called from thread context only.
 *      For actions XMODEM_TRANS_UPLD_INIT, XMODEM_TRANS_DNLD_INIT
 *      XMODEM_TRANS_UPLD_EXIT, XMODEM_TRANS_DNLD_EXIT
 *      parameter values PtrBuffer and BufLen are ignored.
 ******************************************************************************/
BOOL cliUartXmodemCallback( XMODEM_TRANSPORT_ACTION Action,
                          PU8 PtrBuffer, U32 BufLen,
                          PTR_CLI_SESSION_INFO PtrCliSession );

#endif /*_CLI_UART_H*/

