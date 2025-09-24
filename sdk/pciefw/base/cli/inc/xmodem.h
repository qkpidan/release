/***************************************************************************
 *                                                                         *
 *  (c) 2008-2018 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  XModem.h
 *          Title:  XModem Protocol Header File.
 *     Programmer:  Prashant Badgujar
 *  Creation Date:  May 01, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ----  -------------------------------------------------------
 *  04/06/18  DJG   SCGCQ01687625: Updated the XMODEM_DATAPKT structure to
 *                  support xmodem/CRC.
 *  12/11/17  BP    SCGCQ01468044: Removed EOF_PAD_DWORD
 *  02/24/15  KAM   Initial version for Tiger based on Cub
 *
 *
 * Description
 * ------------
 *  This file contains API interface for XModem Protocol.
 *
 *-----------------------------------------------------------------------------
 */

#if !defined    _XMODEM_H
#define _XMODEM_H

/* SOH - Start Of Header which is a start byte of each packet.*/
#define SOH     0x01

/* Q to stop XModem Protocol. */
#define QUIT_Q      0x51

/* q to stop XModem Protocol. */
#define QUIT_q      0x71

/* EOT - End of Transfer which is ending byte of file transfer.*/
#define EOT     0x04

/* ACK - Acknowledgement for Data Packet. */
#define ACK     0x06

/* NAK - N0-Acknowledgement for Data Packet.*/
#define NAK     0x15

/* 1KB = 1024 bytes. */
#define ONEKB   1024

/* CAN - Cancellation of File Transfer.*/
#define CAN     0x18

/* EOF End Of File character used for padding last packet in XModem Protocol. */
#define EOF_PAD_BYTE 0x1A

/* Time out parameter to UART TR/RX operations.*/
#define TIMEOUT 0xFF

/* Size of data in Packet.*/
#define DATASIZE    128

/* Maximum number of retries in XModem oprations.*/
#define MAXRETRIES  10

/* Maximum RX Retries for data.*/
#define RXRETRIES   20

/* XModem Data Packet structure.*/
typedef struct _XMODEM_DATAPKT
{
    U8  Id;                   /* 1Byte - Packet Id*/

    U8  BlockNo;              /* 1Byte - Block Number.*/

    U8  IBlockNo;             /* 1Byte - Inverse of Block Number.*/

    U8  PktData[DATASIZE];    /* 128Byte - Data.*/

    U8  Crc;                  /* 1Byte - Checksum or CRC. (MSB for 16 bit CRC) */

    U8  CrcLsb;               /* 1Byte - CRC Least significant byte. */

}XMODEM_DATAPKT, *PTR_XMODEM_DATAPKT;


/* Enumeration listing possible return value of XModem APIs. */
typedef enum _XMODEM_STATUS
{
    XMODEM_STATUS_SUCCESS = 0,
    XMODEM_STATUS_FAIL,
}XMODEM_STATUS;


/* Enumeration listing for possible XModem callback actions. */
typedef enum _XMODEM_TRANSPORT_ACTION
{
    XMODEM_TRANS_UPLD_INIT,  /* XModem file upload pre processing. */
    XMODEM_TRANS_DNLD_INIT,  /* XModem file download pre processing. */
    XMODEM_TRANS_UPLD_EXIT,  /* XModem file upload post processing. */
    XMODEM_TRANS_DNLD_EXIT,  /* XModem file download post processing. */
    XMODEM_TRANS_SEND_BYTES, /* XModem send bytes. */
    XMODEM_TRANS_RECV_BYTES, /* XModem receive bytes. */
    XMODEM_TRANS_RECV_IGNORE /* XModem ignore received bytes. */
}XMODEM_TRANSPORT_ACTION;


/*******************************************************************************
   This is a prototype for the callback function used for XModem
   file transfer APIs xFileTransByte() and xFileRcveByte().
   The parameters for the callback function has following connotations -

        First parameter of type XMODEM_TRANSPORT_ACTION defines actions to be
        implemented by callback functions.

        Second parameter of type PU8 is pointer for send or receive data.

        Third parameter of type U32 is size of data to be sent or received.

        Fourth parameter of type PTR_CLI_SESSION_INFO is pointer to the CLI
        session information structure.

        Return value is the callback action result status.
        TRUE - Success, FALSE - Failure

   Note -
        For action XMODEM_TRANS_UPLD_INIT, XMODEM_TRANS_DNLD_INIT
        XMODEM_TRANS_UPLD_EXIT, XMODEM_TRANS_DNLD_EXIT
        parameter values PtrBuffer and BufLen are ignored.
        For action XMODEM_TRANS_RECV_BYTES implementation, it is expected that
        a minimum wait time equal to UART_XMODEM_TIMEOUT (300) is used. Larger
        wait time if required for specific transport such as SSH where there is
        dependancy on network traffic can be used.
*******************************************************************************/
typedef BOOL (*FPTR_XMODEM_TRANSPORT_CB)(XMODEM_TRANSPORT_ACTION, PU8, U32, PTR_CLI_SESSION_INFO);


/**
 *
 * @Name:   xFileTransByte()
 *
 * @Description: This XModem API transmits file of given size.
 *             It reads the data from given flash address &
 *             using UART transmits the data to destination.
 *
 * @param BufferId - Buffer identifier to use
 * @param Offset   - Beginning offset with the buffer
 * @param FileSz   - File Size.
 * @param FptrTrnsCB - Callback function pointer.
 * @param PtrCliSession - Pointer to the CLI session information structure.
 *
 * @retval - Number of bytes successfully Transmitted.
 *
 *****************************************************************************/
U32 xFileTransByte( U32 BufferId, U32 Offset, U32 FileSz,
                    FPTR_XMODEM_TRANSPORT_CB FptrTrnsCB,
                    PTR_CLI_SESSION_INFO PtrCliSession );

/**
 *
 * @Name:   xFileRcveByte()
 *
 * @Description: This XModem API will receive file of given
 *             size. It read data using UART from source and
 *             write packets to Flash given region address.
 *
 * @param BufferId   - Buffer identifier to use
 * @param Offset     - Beginning offset with the buffer
 * @param FlashErase - Whether to Erase Flash prior to write.
 * @param FptrTrnsCB - Callback function pointer.
 * @param PtrCliSession - Pointer to the CLI session information structure.
 *
 * @retval - Number of bytes successfully Received.
 *
 *****************************************************************************/
U32 xFileRcveByte( U32 BufferId, U32 Offset, U8 FlashErase,
                    FPTR_XMODEM_TRANSPORT_CB FptrTrnsCB,
                    PTR_CLI_SESSION_INFO PtrCliSession );

#endif
