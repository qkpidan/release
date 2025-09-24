/***************************************************************************
 *                                                                         *
 *  (c) 2009-2016 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliUart.c
 *          Title:  Command Line Interface over UART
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
 *  This file defines interface functions for CLI over UART
 *
 *-----------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "fileStructure.h"
#include "cliCore.h"
#include "cliUart.h"


/* This structure holds CLI session information for UART based CLI. */
static CLI_SESSION_INFO sCliOverUartSessionInfo;
/* UART based CLI session name */
static const U8 sCliUartSessionName[] = "CLI UART Session";


/**
 * @Name: cliUartInitSession()
 *
 * @Description: This function creates and initializes CLI sesssion over UART.
 *
 * @return - TRUE if CLI session created successfully.
 *
 *****************************************************************************/
BOOL cliUartInitSession(void)
{
    BOOL retVal = FALSE;

    /* Perform dependency check */
    haliDepCheckModuleDependency( haliDepGetHalDependencyContext(),
                                  HALI_DEP_CLI_UART_ID,
                                  HALI_DEP_CLI_UART_DEPENDENCY_LIST );

    memset(&sCliOverUartSessionInfo,0,sizeof(CLI_SESSION_INFO));

    if( fileAddRecord(&(sCliOverUartSessionInfo.OutFileHandle),
                      STDIO_UART_IO_HANDLE) == FILE_STATUS_SUCCESS )
    {
        /* Create CLI Session */
        if( cliCreateSession(&sCliOverUartSessionInfo,
                                    sCliUartSessionName,
                                    NULL /* Use default function to read input string */
                                ) == TRUE)
        {
            /* Configuration page management initialized */
            haliDepSetModuleInitialized( haliDepGetHalDependencyContext(),
                                         HALI_DEP_CLI_UART_ID );

            retVal = TRUE;
        }
    }

    return retVal;
}


/**
 * @Name: cliUartCloseSession()
 *
 * @Description: This function terminates CLI session over UART. Invokes cliCloseSession()
 *               to close the CLI session and terminates the CLI session thread
 *
 *****************************************************************************/
void cliUartCloseSession(void)
{
    /* Make sure that thread is terminated before closing the session */
    haliOsThreadTerminate(sCliOverUartSessionInfo.CliThreadHandle);

    cliCloseSession(&sCliOverUartSessionInfo);
}


/**
 *
 * @Name:   cliUartXmodemCallback()
 *
 * @Description: This function is a callback function used for XMODEM
 *               file transfer initiated from UART/FAULT console CLI.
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
                          PTR_CLI_SESSION_INFO PtrCliSession )
{
    HALI_UART_STATUS status = HALI_UART_STATUS_SUCCESS;
    U32 temp;
    static HALI_UART_FLOW_CTRL_CONFIG sFlowCtrlConfig;
    static HALI_UART_FLOW_CONTROL sFlowCtrlEnabled;
    PTR_FILE_RECORD ptrFileRecord;

    ptrFileRecord = fileGetRecord(&(PtrCliSession->OutFileHandle));

    switch( Action )
    {

        case XMODEM_TRANS_SEND_BYTES:
        {
            if( ptrFileRecord != NULL )
            {
                if( ptrFileRecord->Header.InterfaceHandle == STDIO_UART_IO_HANDLE )
                {
                    status = haliUartTx(PtrBuffer, BufLen, &temp, UART_XMODEM_TIMEOUT);
                }
                else if( ptrFileRecord->Header.InterfaceHandle == STDIO_FW_FAULT_IO_HANDLE )
                {
                    cliFaultConsoleTxBytes(PtrBuffer,BufLen);
                }
            }
            else
            {
                status = HALI_UART_STATUS_INTERNAL_ERROR;
            }
            break;
        }

        case XMODEM_TRANS_RECV_BYTES:
        {
            if( ptrFileRecord != NULL )
            {
                if( ptrFileRecord->Header.InterfaceHandle == STDIO_UART_IO_HANDLE )
                {
                    status = haliUartRx(PtrBuffer, BufLen, &temp, UART_XMODEM_TIMEOUT);
                    if( BufLen != temp )
                    {
                        status = HALI_UART_STATUS_TIMEOUT;
                    }
                }
                else if( ptrFileRecord->Header.InterfaceHandle == STDIO_FW_FAULT_IO_HANDLE )
                {
                    cliFaultConsoleRxBytes(PtrBuffer, BufLen, &temp, UART_XMODEM_TIMEOUT);
                    if( BufLen != temp )
                    {
                        status = HALI_UART_STATUS_TIMEOUT;
                    }
                }
            }
            else
            {
                status = HALI_UART_STATUS_INTERNAL_ERROR;
            }
            break;
        }

        case XMODEM_TRANS_UPLD_INIT:
        case XMODEM_TRANS_DNLD_INIT:
        {
            sFlowCtrlEnabled = haliUartIsFlowControlEnabled();
            if( sFlowCtrlEnabled != HALI_UART_FLOW_CONTROL_DISABLED )
            {
                haliUartDisableFlowControl( &sFlowCtrlConfig );
            }
            break;
        }

        case XMODEM_TRANS_UPLD_EXIT:
        case XMODEM_TRANS_DNLD_EXIT:
        {
            /* Restore flow control according to previously saved
             * sFlowCtrlEnabled variable.
             */
            if( sFlowCtrlEnabled == HALI_UART_SOFTWARE_FLOW_CONTROL )
            {
                haliUartEnableSoftwareFlowControl( &sFlowCtrlConfig );
            }
            else if( sFlowCtrlEnabled == HALI_UART_HARDWARE_FLOW_CONTROL )
            {
                haliUartEnableHardwareFlowControl( &sFlowCtrlConfig );
            }
            break;
        }

        case XMODEM_TRANS_RECV_IGNORE:
        {
            if( ptrFileRecord != NULL )
            {
                if( ptrFileRecord->Header.InterfaceHandle == STDIO_FW_FAULT_IO_HANDLE )
                {
                    cliFaultConsoleRxBytes(PtrBuffer, BufLen, &temp, UART_XMODEM_RX_IGNORE_TIMEOUT);
                }
                status = HALI_UART_STATUS_SUCCESS;
            }
            else
            {
                status = HALI_UART_STATUS_INTERNAL_ERROR;
            }
            break;
        }

        default:
            status = HALI_UART_STATUS_BAD_PARAM;
            break;
    }

    return (status == HALI_UART_STATUS_SUCCESS);
}

