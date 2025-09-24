/***************************************************************************
 *                                                                         *
 *  (c) 2021-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  ptraceMain.h
 *          Title:  PTrace Header file
 *     Programmer:  Mahantesh Chikkanaragund
 *  Creation Date:  March 9, 2021
 *
 *  Version History
 *  ---------------
 *
 *  Date       Who         Description
 *  --------   -------     -------------------------------------------------------
 *  11/20/24   SS          DCSG01822564: CSET port of DCSG01822275: Increase the max buffer
 *                         size to 2048 to support increased response size in PTrace library
 *  06/26/24   SS          DCSG01734595: Add APIs to retrieve PTrace block details
 *                         required by PTrace library
 *  02/15/24   SS          DCSG01646356: Update function prototypes for iopiMemCpy and
 *                         iopiMemSet as per latest PTrace library
 *  04/04/23   SS          DCSG01467183: Add APIs to support Gang start/stop operation
 *  10/25/21   MC          DCSG01067621: Update the pdiGetPtracePortInfo() API
 *  05/06/21   MC          DCSG00938531: Fixed compilation warning.
 *  03/09/21   MC          DCSG00831326: Initial version of Viking support for Atlas.
 *
 *
 * Description
 * ------------
 *  This file contains helper functions and data types common to PTrace interaction
 *
 *-----------------------------------------------------------------------------
 */


#ifndef __PTRACE_ATLAS2_H__
#define __PTRACE_ATLAS2_H__

#include "ptraceApi.h"


#define PTRACE_MAX_FORMAT_BUFFER_SIZE           2048
#define PTRACE_VALUE_16_BYTE_BOUNDARY           PTRACE_MAX_FORMAT_BUFFER_SIZE / 16
#define PTRACE_DEVICE_MODEL                     "PEX 89000"
#define PTRACE_DEVICE_MODEL_LEN                 9
#define PTRACE_DEVICE_NAME                      "Atlas2"
#define PTRACE_DEVICE_NAME_LEN                  6
#define PTRACE_NAME_IN_LEN                      12
#define PTRACE_NAME_OUT_LEN                     13

/** PDI Trace Defines */
#define PDI_TRACE_MASK_GENERAL                  (0x00000001L)


/**
*
* @Name:   pTraceInit()
*
* @Description:    This function initializes the PTrace lib Init().
*
* @param void
*
* @return result of command execution.
*
*****************************************************************************/
void pTraceInit(void);


/**
*
* @Name:   pdiConfigPageInit()
*
* @Description:    This function initializes the PDI page 0, this page contains
*                   identification information for device.
*
* @param PtrPtrPage0 - Pointer to buffer of type PDI_PAGE_0
*
*
* @return result of command execution.
*
*****************************************************************************/
PDI_STATUS pdiConfigPageInit(
    PDI_PAGE_0  **PtrPtrPage0
    );


/**
*
* @Name:   pdiGetPtraceBaseAddress()
*
* @Description:    Determine the base address for every PTrace hw block instance.
*
* @param PtraceIndex - Index of the Ptrace block
*
* @return result of command execution.
*
*****************************************************************************/
U32  pdiGetPtraceBaseAddress(
    U32     PtraceIndex
    );


/**
*
* @Name:   pdiRegisterAccess()
*
* @Description:    This function is a simple read/write interface, targeting either
*                   Viking registers, Viking Rx Capture registers or Viking Tx Capture
*                   registers.
*
* @param PtrBuffer - Pointer to input or output buffer allocated by user
* @param PtrRegisters - Pointer to virtual address of targeted registers
* @param Length - Size of user buffer (number of bytes to transfer)
* @param IsWrite - TRUE if data is to be transferred from the buffer to the target,
*                   FALSE if data is to be transferred from the target to the buffer
*
* @return result of command execution.
*
*****************************************************************************/
PDI_STATUS pdiRegisterAccess(
    void    *PtrBuffer,
    void    *PtrRegisters,
    U32     Length,
    BOOL    IsWrite
    );


/**
*
* @Name:   pdiConfigPageRead()
*
* @Description:    This function reads PDI page. Currently only page 0 is
*                   supported.
*
* @param PageNum - PDI page number.
* @param PtrPtrPage - On success returns the requested page information.
*
* @return result of command execution.
*
*****************************************************************************/
PDI_STATUS pdiConfigPageRead(
    U32             PageNum,
    PDI_PAGE_DATA   **PtrPtrPage
    );


/**
*
* @Name:   pdiConfigPageWrite()
*
* @Description:    This function is to modify the PDI page.
*                   Note: Currently modifying the page is not supported.
*
* @param PageNum - PDI page number.
* @param PtrPage - Pointer to buffer that holds the page.
*
* @return result of command execution.
*
*****************************************************************************/
PDI_STATUS pdiConfigPageWrite(
    U32             PageNum,
    PDI_PAGE_DATA   *PtrPage
    );


/**
* @Name:    pdiGetPtracePortInfo()
*
* @Description: This function gathers Port info from HW blocks other than Ptrace.
*                   Ptrace needs to provide info about port width, speed and
*                   lane reversal status when sending data to host. This
*                   information is not available in the Ptrace HW block.
*                   This function accesses that information on the current hardware
*                   and returns it in the relevant structure.
*
* @param PtraceIndex - Index of the Ptrace block.
*
* @param CapCfg - Value from the CaptureConfigRegister. Use data in
*                   CapPortSel field to help fidure out which port we need info for.
*
* @param PtrPortInfo Pointer to a PDI_PORT_INFO structure.
*                       This function should fill in the LaneReversal, NegitiatedWidth and
*                       NegotiatedSpeed values.
*
* @return PDI_STATUS PDI_STATUS_SUCCESS data was filled in
*
*****************************************************************************/
PDI_STATUS pdiGetPtracePortInfo(
    U32                 PtraceIndex,
    U32                 CapCfg,
    PDI_PORT_INFO       *PtrPortInfo
    );


/**
*
* @Name:   pdiUartLock()
*
* @Description:    This function is used to get exclusive access to UART
*                   until it is finished making pdiPrintf() calls.
*                  Note: The UART lock is not required in Atlas because
*                  the UART CLI implmentation is such that untill the
*                  current command execution is complete, it won't read
*                  any other key stroke. That means, it is guaranteed to
*                  have exclusive access for the command that is running.
*
* @param LockUart - TRUE if PDI needs to own the UART, FALSE if UART output
*                   may be interrupted.
*
* @return result of command execution.
*
*****************************************************************************/
void pdiUartLock(
    BOOL    LockUart
    );


/**
*
* @Name:   pdiPrintf()
*
* @Description:    This function is used transfers PDI prints to UART function .
*
* @param PtrFormat - C compatible format string .
*
* @return result of command execution.
*
*****************************************************************************/
void pdiPrintf(
    const char  *PtrFormat,
    ...
    );


/**
*
* @Name:   pdiTracePrint0()
*
* @Description:    This function prints the string associated with PdiIndex to
*                   the trace buffer.
*
* @param PdiIndex - Index into gPdiDbgString[].
*
* @return result of command execution.
*
*****************************************************************************/
PDI_STATUS pdiTracePrint0(
    U32     PdiIndex
    );


/**
*
* @Name:   pdiTracePrint1()
*
* @Description:    This function print the formatted print string with associated
*                   argument to the trace buffer.
*
* @param PdiIndex - Index into gPdiDbgString[].
*
* @return result of command execution.
*
*****************************************************************************/
PDI_STATUS pdiTracePrint1(
    U32     PdiIndex,
    U32     Arg0
    );


/**
*
* @Name:   pdiTracePrint2()
*
* @Description:    This function print the formatted print string with associated
*                   arguments to the trace buffer.
*
* @param PtrFormat - C compatible format string .
*
* @return result of command execution.
*
*****************************************************************************/
PDI_STATUS pdiTracePrint2(
    U32     PdiIndex,
    U32     Arg0,
    U32     Arg1
    );


/**
*
* @Name:   pdiTracePrint3()
*
* @Description:    This function print the formatted print string with associated
*                   arguments to the trace buffer.
*
* @param PtrFormat - C compatible format string .
*
* @return result of command execution.
*
*****************************************************************************/
PDI_STATUS pdiTracePrint3(
    U32     PdiIndex,
    U32     Arg0,
    U32     Arg1,
    U32     Arg2
    );


/**
*
* @Name:   pdiTracePrint4()
*
* @Description:    This function print the formatted print string with associated
*                   arguments to the trace buffer.
*
* @param PtrFormat - C compatible format string .
*
* @return result of command execution.
*
*****************************************************************************/
PDI_STATUS pdiTracePrint4(
    U32     PdiIndex,
    U32     Arg0,
    U32     Arg1,
    U32     Arg2,
    U32     Arg3
    );


/**
*
* @Name:   iopiMemMalloc()
*
* @Description:    This function allocates buffer for responses.
*
* @param ReqSize - Variable to hold the size of the buffer.
* @param MemFlag - Flag indicating memory properties.
*
* @return result of command execution.
*
*****************************************************************************/
void * iopiMemMalloc(
    U32     ReqSize,
    U32     MemFlag
    );


/**
*
* @Name:   iopiMemFree()
*
* @Description:    This function free's the buffer.
*
* @param Ptr - Buffer to be freed.
*
* @return result of command execution.
*
*****************************************************************************/
void iopiMemFree(
    void    *Ptr
    );


/**
*
* @Name:   iopiMemCpy()
*
* @Description:    Wrapper around standard memcpy() routine.
*
* @param PtrDest - Pointer to destination memory buffer
* @param PtrSrc - Pointer to source memory buffer
* @param Len - Number of bytes to copy
*
* @return result of command execution.
*
*****************************************************************************/
void *iopiMemCpy(
    void        *PtrDest,
    const void  *PtrSrc,
    U32         Len
    );


/**
*
* @Name:   iopiMemSet()
*
* @Description:    Wrapper around standard memset() routine
*
* @param Ptr1 - Pointer to memory buffer to initialize
* @param Var - Byte value used to initialize the momory
* @param Len - Number of bytes to initialize
*
* @return result of command execution.
*
*****************************************************************************/
void *iopiMemSet(
    void    *Ptr1,
    U32     Var,
    U32     Len
    );


/******************************************************************************
*
* @Name:   pdiGetTraceString()
*
* @Description:  This function allows caller to get a PDI trace
*                string for given string index.
*
* @param  StringIndex - trace string index
*
* @return char * - Pointer to trace string for given string index.
*
*****************************************************************************/
char * pdiGetTraceString(
    U16     StringIndex
    );


/******************************************************************************
*
* @Name:   pdiGetMaxTraceStrings()
*
* @Description:  This function returns the max number of PDI trace strings.
*
* @return  U32 - Max number of PDI trace strings.
*
*****************************************************************************/
U32 pdiGetMaxTraceStrings(
    void
    );


/**
 * @Name:   pdiRegisterRMW()
 *
 * @Description:    Interface function to allow Ptrace component
 *                  to modify select bits in hardware registers
 *
 * @param PtrRegister - Register Address to access
 * @param BitMask - Dword with 1s in bit positions to be modified
 * @param BitValues - Dword containing new setting for bits specified
 *                    in BitMask.
 *
 * @return PDI_STATUS PDI_STATUS_SUCCESS if successful
 *                    PDI_STATUS_ACCESS_FAILURE if memory access failed
 *
 * @note Function has multiple returns
 *
 */
PDI_STATUS pdiRegisterRMW(
    void *PtrRegister,
    U32 BitMask,
    U32 BitValues
    );


/**
 * @Name:   pdiSetExternalCaptureControl()
 *
 * @Description:    Interface function to set the external PTrace capture
 *                  control registers to initiate a trace start/stop.
 *
 * @param Action - Action to be performed (refer enum IPAL_SS_ACTION)
 * @param ActionBitmap - Bit map containing Ptrace indices for which the
 *                       Action needs to be performed.
 *
 */
void pdiSetExternalCaptureControl(
    U32 Action,
    U32 ActionBitmap
    );

/**
 * @Name:           pdiGetPtraceStationIndex()
 *
 * @Description:    Get the PEX station index for a given ptrace index.
 *
 * @param PtraceIndex - Index of the Ptrace block
 *
 * @return U32      Station number of this Ptrace block
 */
U32 pdiGetPtraceStationIndex(
    U32 PtraceIndex
    );

/**
 * @Name:           pdiGetPtraceType()
 *
 * @Description:    Determine the PTrace type for a Ptrace block.
 *
 * @param PtraceIndex - Index of the Ptrace block
 *
 * @return U32      0 = Ingress, 1 = Egress
 */
U32 pdiGetPtraceType(
    U32 PtraceIndex
    );

/**
 * @Name:           pdiGetPtraceTrigOutIndex()
 *
 * @Description:    Determine the TriggerOut index for a Ptrace block.
 *
 * @param PtraceIndex - Index of the Ptrace block
 *
 * @return U32 TriggerOut index of this Ptrace block
 */
U32 pdiGetPtraceTrigOutIndex(
    U32 PtraceIndex
    );

#endif
