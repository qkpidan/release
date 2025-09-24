/***************************************************************************
 *                                                                         *
 *  (c) 2008-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliUartLoLev.h
 *          Title:  Low Level UART access API
 *     Programmer:  Abhijeet Aphale
 *  Creation Date:  Jan 02, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/29/19  VP    PEXSW-1204: Add Doxygen module description
 *  02/14/18  SAN   SCGCQ01580399: Support UART config parameter in init function
 *  08/13/14  SVN   SCGCQ00738755: Copyright header updated.
 *  08/23/13  AKS   SCGCQ00418657: Updated doxygen documentation.
 *  04/26/11  DJG   Moved LowLevel functions to haliUartLoLev.h
 *  11/03/09  RK    Added HALI_EOF macro to represent end of session
 *  11/03/09  TJ    SCGCQ00075534 - Added haliUartLowLevelConfigure() to
 *                  perform low-level UART initialization for the fault
 *                  handler.
 *  08/20/09  SP    Added support for software flow control
 *                   - Added APIs to enable/disable software flow control
 *  04/08/09  TJ    Added low-level UART functions that can be called from
 *                  the fault handler.
 *  02/09/09  ASA   Added Number of data bits as a parameter in HALI_UART_CONFIG.
 *  07/01/08  PHB   Assigned correct clock divider values for various baud rates.
 *  05/06/08  ASA   Changes for fixing doxygen errors. File renamed.
 *  01/02/08  ASA   Initial version.
 *
 *
 * Description
 * ------------
 *  This file contains API for accessing UART.
 *
 *-------------------------------------------------------------------------
 */


#ifndef HALI_UART_LOLEV_H
#define HALI_UART_LOLEV_H

#include "haliUart.h"


/** @addtogroup haliUart UART (SIO) API
 *
 * Defines the structures and functions necessary for low-level UART
 * initialization
 *
 *  @{ */


/**
 *
 * @Name:   haliUartLowLevelConfigure()
 *
 * @Description: This function will perform a basic and fixed UART configuration
 *             for the low level putchar and getchar function. It's meant to be
 *             used during fault or error scenarios that may occur before the
 *             UART has been initialized in the "normal" fashion.
 *
 * @param PtrConfig - Pointer to a HALI_UART_CONFIG structure which contains the
 *                    UART configuration options, such as baud, data, stop, etc.
 *
 *****************************************************************************/
void haliUartLowLevelConfigure( PTR_HALI_UART_CONFIG PtrConfig );

/**
 *
 * @Name:   haliUartLowLevelPutChar()
 *
 * @Description: This function implements a very low level putchar function.
 *             It's meant as a simple output function to use during fault or
 *             error scenarios.
 *
 * @param ByteToSend - Character to transmit out the UART.
 *
 * @note This function is very primitive and is meant to be called after a
 *      fault condition or when OS resources are unavailable. This function
 *      bypasses the normal UART processing.
 *
 *****************************************************************************/
void haliUartLowLevelPutChar(U8 ByteToSend);

/**
 *
 * @Name:   haliUartLowLevelGetChar()
 *
 * @Description: This function implements a very low level getchar function.
 *             It's meant as a simple input function to use during fault or
 *             error scenarios.
 *
 * @return #S32 - The character in the UART receive FIFO if available, else EOF.
 *
 * @note This function is very primitive and is meant to be called after a
 *      fault condition or when OS resources are unavailable. This function
 *      bypasses the normal UART processing.
 *
 *****************************************************************************/
S32 haliUartLowLevelGetChar(void);


/** @} */

#endif

