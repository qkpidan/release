/***************************************************************************
 *                                                                         *
 *  (c) 2008-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  XModem.c
 *          Title:  XModem Protocol
 *     Programmer:  Prashant Badgujar
 *  Creation Date:  May 01, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   ------------------------------------------------------
 *  09/07/23  GH    DCSG01558576: CSET of DCSG01550686: Fix Coverity OVERRUN 
 *                  defect in xFileRcveByte()
 *  02/26/22  GH    DCSG01150776: CSET Enhanced SPI rate limit for new oob fw download
 *  02/15/22  KD    DCSG01129249: Add WriteEnd error to trace log in case of firmware
 *                  download
 *  01/18/22  KD    DCSG01119762: Update error print to display cause of flash
 *                  write failure.
 *  09/07/21  SS    DCSG00999439: CSET of DCSG01007077: Fix fdl 0 0 y fail due
 *                  to SPI Flash write rate limit if no payload is selected.
 *  09/07/21  SS    DCSG00999439: CSET of DCSG00970734: Rate limit SPI
 *                  Flash writes for firmware updates.
 *  05/17/21  ASV   DCSG00954233: CSET of DCSG00315593: Print error for the
 *                  FW image with bad signature.
 *  03/19/19  PRV   PEXSW-994: Fix CID 22370 Conversion from int to pointer
 *  04/06/18  DJG   SCGCQ01687625: Updated the xmodem protocol to support
 *                  Xmodem/CRC.
 *  12/11/17  BP    SCGCQ01468044: Removed mfg image download support.
 *  06/23/16  JM    SCGCQ01040942: Support to remove extra trace messages
 *                  during firmware update.
 *  04/19/16  BP    SCGCQ01051249: Cleaned up Doxygen tags.
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT include to SCSI.
 *  03/28/16  BP    SCGCQ01046330: Added include for sspTCmdHandler.h.
 *  02/24/15  KAM   Initial version for Tiger based on Cub
 *
 *
 * Description
 * ------------
 *  This file contains XModem Protocol API Implementation.
 *
 *-----------------------------------------------------------------------------
 */

#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "haliApi.h"
#include "fileStructure.h"
#include "cliCore.h"
#include "xmodem.h"
#include "scsiCmdHandler.h"
#include "readWriteBuffer.h"
#include "fwTraceDebug.h"

/* ACK for XModem Packet.*/
static U8   sAck = ACK;

/* NAK for XModem Packet.*/
static U8   sNak = NAK;

/* CAN to Cancel File Transmission.*/
static U8   sCan = CAN;

/* End of file transfer byte */
static U8   sEnd = EOT;

/**
 *
 * @Name:   xCalcCRC()
 *
 * @Description: Calculate a 16 bit Xmodem CRC.
 *
 * @param Crc - The current 16 bit CRC value.
 * @param Data - the next data byte to add to the CRC.
 * @retval The accumulated CRC based on the current CRC and new Data.
 *
 *****************************************************************************/
static U16 xCalcCRC( U16 Crc, U8 Data )
{
    U32 i;

    Crc = Crc ^ (U16) Data << 8;
    i = 8;
    do
    {
        if (Crc & 0x8000)
            Crc = Crc << 1 ^ 0x1021;
        else
            Crc = Crc << 1;
    } while(--i);

    /* CRC is the full 16 bits */
    return(Crc);
}

/**
 *
 * @Name:   xCalcChecksum()
 *
 * @Description: Calculate an 8 bit Xmodem Checksum.
 *
 * @param Checksum - The current 8 bit Checksum value.
 * @param Data - the next data byte to add to the Checksum.
 * @retval The accumulated Checksum based on the current Checksum and new
 *         Data.
 *
 *****************************************************************************/
static U16 xCalcChecksum( U16 Checksum, U8 Data )
{
    Checksum += Data;

    /* checksum is only 8 bits */
    return(Checksum & 0xff);
}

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
 * @note This function has multiple returns
 *
 *****************************************************************************/
U32 xFileTransByte( U32 BufferId, U32 Offset, U32 FileSz,
                    FPTR_XMODEM_TRANSPORT_CB FptrTrnsCB,
                    PTR_CLI_SESSION_INFO PtrCliSession )
{
    PTR_XMODEM_DATAPKT  ptrDataPacket = NULL;    /* Pointer to Data Packet structure.*/
    RW_BUFFER_STATUS bufferStatus;
    U8      pckNum = 0;                   /* Packet Id counter.*/
    U32     dataIdx = 0;                  /* Index of data in Packet.*/
    U32     loopCnt = 0;                  /* Loop counter variable.*/
    U16     dataCrc = 0;                  /* Packet's data Crc or checksum.*/
    U8      handShake[1] = {'q'};         /* Protocol handshaking buffer.*/
    U8      respByte[1];                  /* Ack/Nak Response byte.*/
    BOOL    endFlag = FALSE;              /* File Transfer end flag. */
    U32     dataSize = 0;                 /* Transmitted Data Size. */
    U32     bufferSize = 0;              /* Buffer Size of Flash Read Data. */
    BOOL    bSuccess;
    BOOL    bCancelledByHost = FALSE;
    BOOL    crcMode = FALSE;             /* default to checksum mode, true if 16 bit CRC mode */

    /* In-band cli method not allowed over xmodem */
    if( BufferId != RW_BUFFER_ID_SPECIAL_INBAND_UART )
    {
        /*
         * Perform some basic validation on the buffer about to be read.
         */
        bufferStatus = rwBufferReadValidate( (RW_BUFFER_ID)BufferId, Offset, FileSz);
    }
    else
    {
        bufferStatus = RW_BUFFER_STS_INVALID_ID;
    }

    if( bufferStatus == RW_BUFFER_STS_SUCCESS )
    {
        /*
         * Perform any initialization required before starting the buffer read.
         */
        bufferStatus = rwBufferReadStart( (RW_BUFFER_ID)BufferId,
            RW_BUFFER_FLAGS_NONE );

        if( bufferStatus != RW_BUFFER_STS_SUCCESS )
        {
            FW_TRACE1_MACRO(HALI_TRACE_SEVERITY_ERROR,
                            FW_TRACE_STR_XMODEM_RWBUFF_READ_START_FAIL,
                            FW_TRACE_MASK_GENERAL,
                            bufferStatus);
            return(0);
        }
    }
    else
    {
        FW_TRACE1_MACRO(HALI_TRACE_SEVERITY_ERROR,
                        FW_TRACE_STR_XMODEM_RWBUFF_READ_VALID_FAIL,
                        FW_TRACE_MASK_GENERAL,
                        bufferStatus);
        return(0);
    }

    /* Perform transport specific file upload init processing. */
    if( TRUE == FptrTrnsCB(XMODEM_TRANS_UPLD_INIT, NULL, 0, PtrCliSession) )
    {
        /* Allocate Memory for Data Packet. */
        ptrDataPacket = (PTR_XMODEM_DATAPKT)malloc(sizeof(XMODEM_DATAPKT));

        if( ptrDataPacket == NULL )
        {
            FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_ERROR,
                            FW_TRACE_STR_XMODEM_MALLOC_FAIL,
                            FW_TRACE_MASK_GENERAL);
        }
    }

    if( ptrDataPacket != NULL )
    {
        /* Wait forever for handshaking byte.*/
        for( ; ; )
        {
            /* Read Handshaking Byte.*/
            bSuccess = FptrTrnsCB(XMODEM_TRANS_RECV_BYTES,
                        (PU8)&handShake[0], 1, PtrCliSession);

            if( bSuccess == TRUE )
            {
                /* Protocol having NAK as handshaking byte.*/
                if( handShake[0] == NAK )
                {
                    /*This is a valid handshaking byte for XModem Checksum Protocol.*/
                    crcMode = FALSE;
                    break;
                }
                else if ( handShake[0] == CAN )
                {
                    /* Send ACK for CAN byte ( Cancellation of File Transfer).*/
                    bSuccess = FptrTrnsCB(XMODEM_TRANS_SEND_BYTES,
                        (PU8)&sAck, 1, PtrCliSession);

                    if( bSuccess != TRUE )
                    {
                        FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                                        FW_TRACE_STR_XMODEM_TX_CAN_ACK_FAIL,
                                        FW_TRACE_MASK_GENERAL);
                    }
                    else
                    {
                        endFlag = TRUE;
                        break;
                    }
                }
                else if ( handShake[0] == 'C' )
                {
                    /* The receiver is indicating support of Xmodem/CRC */
                    crcMode = TRUE;
                    break;
                }
                else if( handShake[0] == 'q' || handShake[0] == 'Q')
                {
                    endFlag = TRUE;
                    break;
                }
            }
        }

        /* Transmite file in 132-byte packets format.*/
        while( endFlag != TRUE )
        {
            /* Check file size smaller than or equal to 128 bytes.*/
            if( FileSz <= DATASIZE )
            {
                /* If file size is less than 128 bytes, mark file end.*/
                bufferSize = FileSz;
                endFlag = TRUE;
                memset(&(ptrDataPacket->PktData), EOF_PAD_BYTE, DATASIZE);
            }
            else
            {
                /* File having size that are not in multiple of 128 bytes.*/
                bufferSize = DATASIZE;
                FileSz = FileSz - bufferSize;
            }

            bufferStatus = rwBufferRead( (RW_BUFFER_ID)BufferId,
                                         ptrDataPacket->PktData,
                                         Offset,
                                         bufferSize );
            if( bufferStatus != RW_BUFFER_STS_SUCCESS )
            {
                FW_TRACE1_MACRO(HALI_TRACE_SEVERITY_ERROR,
                                FW_TRACE_STR_XMODEM_RWBUFF_READ_FAIL,
                                FW_TRACE_MASK_GENERAL,
                                bufferStatus);

                /* Transmit CAN packet using UART TX API.*/
                bSuccess = FptrTrnsCB(XMODEM_TRANS_SEND_BYTES,
                    (PU8)&sCan, 1, PtrCliSession);

                if( bSuccess != TRUE )
                {
                    FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                                    FW_TRACE_STR_XMODEM_TX_CAN_FAIL,
                                    FW_TRACE_MASK_GENERAL);
                }
                else
                {
                    /* Read Acknowledgement of CAN packet.*/
                    bSuccess = FptrTrnsCB(XMODEM_TRANS_RECV_BYTES,
                        (PU8)&respByte[0], 1, PtrCliSession);

                    if( bSuccess != TRUE )
                    {
                        FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                                        FW_TRACE_STR_XMODEM_RX_CAN_ACK_FAIL,
                                        FW_TRACE_MASK_GENERAL);
                    }
                    else
                    {
                        if( respByte[0] != ACK )
                        {
                            FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                                            FW_TRACE_STR_XMODEM_LOST_ACK_CAN,
                                            FW_TRACE_MASK_GENERAL);
                        }
                    }
                }

                /* Terminate transfer as buffer read failed. */
                break;
            }
            else
            {
                /* Increment Packet number. */
                pckNum++;

                /* Reset data Crc.*/
                dataCrc = 0;

                /*  Construct Data packet containing SOH + Packet No.+
                Inverse Packet No. + Data ( 128 byte ) + Crc. */
                ptrDataPacket->Id = SOH;
                ptrDataPacket->BlockNo = pckNum;
                ptrDataPacket->IBlockNo = ~ pckNum;

                /* Calculate 8 bit checksum or 16 bit CRC .*/
                for(dataIdx = 0; dataIdx < DATASIZE; dataIdx++)
                {
                    if( crcMode )
                    {
                        dataCrc = xCalcCRC( dataCrc, ptrDataPacket->PktData[dataIdx] );
                    }
                    else
                    {
                        dataCrc = xCalcChecksum( dataCrc, ptrDataPacket->PktData[dataIdx] );
                    }
                }
                /* Set Crc byte in Data Packet.*/
                if( crcMode )
                {
                    ptrDataPacket->Crc = (dataCrc & 0xff00) >> 8;
                    ptrDataPacket->CrcLsb = (dataCrc & 0xff);
                }
                else
                {
                    ptrDataPacket->Crc = (dataCrc & 0xff);
                }

                /* Transmit Data packet using UART TX API.*/
                bSuccess = FptrTrnsCB(XMODEM_TRANS_SEND_BYTES,
                    (PU8)ptrDataPacket, sizeof(XMODEM_DATAPKT), PtrCliSession);
                if( bSuccess != TRUE )
                {
                    FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                                    FW_TRACE_STR_XMODEM_TX_DATA_FAIL,
                                    FW_TRACE_MASK_GENERAL);
                }
                else
                {
                    /* Transmitter must send packet 10 times
                       before giving up the transfer. */
                    for( loopCnt = 0; loopCnt < MAXRETRIES; loopCnt++ )
                    {
                        /* Read Acknowledgement of data packet.*/
                        bSuccess = FptrTrnsCB(XMODEM_TRANS_RECV_BYTES,
                                    (PU8)&respByte[0], 1, PtrCliSession);
                        if( bSuccess != TRUE )
                        {
                            FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                                            FW_TRACE_STR_XMODEM_RX_DATA_ACK_FAIL,
                                            FW_TRACE_MASK_GENERAL);
                        }
                        else
                        {
                            /* If NAK received then transmit same data packet.*/
                            if( respByte[0] == NAK )
                            {
                                /* Reset Reply Buffer.*/
                                respByte[0] = '\0';

                                /* Re-sending the Data packet as
                                ACK got lost in transmission. */
                                bSuccess = FptrTrnsCB(XMODEM_TRANS_SEND_BYTES,
                                    (PU8)ptrDataPacket, sizeof(XMODEM_DATAPKT),
                                    PtrCliSession);

                                if( bSuccess != TRUE )
                                {
                                    FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                                                    FW_TRACE_STR_XMODEM_TX_REP_DATA_FAIL,
                                                    FW_TRACE_MASK_GENERAL);
                                }
                            }
                            else if( respByte[0] == ACK )
                            {
                                /* Move to next 128 byte Flash memory address.*/
                                Offset = Offset + bufferSize;

                                /* Increment Number of bytes
                                that are successfully Read. */
                                dataSize = dataSize + bufferSize;

                                /* Received Ack. Now send next packet.*/
                                loopCnt = MAXRETRIES;
                            }
                            else
                            {
                                if( respByte[0] == CAN )
                                {
                                    /* Ack cancel request from host */
                                    FptrTrnsCB(XMODEM_TRANS_SEND_BYTES,
                                    (PU8)&sAck, 1,
                                    PtrCliSession);
                                }
                                bCancelledByHost = TRUE;
                                endFlag = TRUE;
                                break;
                            }
                        }
                    }
                }
            }
        }

        if(handShake[0] != 'q' && handShake[0] != 'Q' && !bCancelledByHost )
        {
            /* Clear Response byte of Data Packet.*/
            respByte[0] = '\0';

            /* Wait for ACK of EOT byte.*/
            while( respByte[0] != ACK )
            {
                /* End of file transfer encounter. Send EOT byte to terminate transfer.*/
                bSuccess = FptrTrnsCB(XMODEM_TRANS_SEND_BYTES,
                    (PU8)&sEnd, 1, PtrCliSession);
                if( bSuccess != TRUE )
                {
                    FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                                    FW_TRACE_STR_XMODEM_TX_EOT_FAIL,
                                    FW_TRACE_MASK_GENERAL);
                    break;
                }
                else
                {
                    /* Read Acknowledgement of EOT byte.*/
                    bSuccess = FptrTrnsCB(XMODEM_TRANS_RECV_BYTES,
                        (PU8)&respByte[0], 1, PtrCliSession);
                    if( bSuccess != TRUE )
                    {
                        FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                                        FW_TRACE_STR_XMODEM_RX_EOT_ACK_FAIL,
                                        FW_TRACE_MASK_GENERAL);
                    }
                    else
                    {
                        /* If NAK received then re-transmit EOT byte.*/
                        if( respByte[0] == NAK )
                        {
                            /* Reset Reply Buffer.*/
                            respByte[0] = '\0';
                        }
                    }
                }
            }
        }

        /* Free Data Packet Buffer.*/
        haliFree( (HALI_OS_HANDLE) ptrDataPacket);

    }

    /*
     * Perform any clean up required after completing the buffer write.
     */
    rwBufferReadEnd( (RW_BUFFER_ID)BufferId, RW_BUFFER_FLAGS_NONE );

    /* Perform transport specific file upload exit processing. */
    FptrTrnsCB(XMODEM_TRANS_UPLD_EXIT, NULL, 0, PtrCliSession);

    /* Return Number of Bytes Transmitted.*/
    return dataSize;
}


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
                    PTR_CLI_SESSION_INFO PtrCliSession )
{
    BOOL    bSuccess;           /* UART Tx/RX operation status. */
    RW_BUFFER_STATUS bufferStatus;
    U8      dBuff[132];                       /* Receiver Data Buffer. */
    U32     bufSz   = 0;                      /* Buffer Size of Packet. */
    U32     dataIdx = 0;                      /* Data Index of Packet. */
    U16     dataCrc = 0;                      /* Packet Crc. */
    U8      pckNum  = 1;                      /* Packet Number. */
    U32     reTry = 0;                        /* Try Counter.*/
    U32     startByte = 0;                    /* Start byte variable. */
    BOOL    bPktAvail = FALSE;                /* UART Data Available flag.*/
    BOOL    endFlag = FALSE;                  /* File End flag. */
    U32     dataSize = 0;                     /* Data Size in bytes.*/
    U8      handShake[1] = { 'C' };           /* Initial handshaking character, request CRC mode.*/
    U8      respByte[1];                      /* Ack/Nak Response byte.*/
    U8      eraseError = 0;                   /* Erase Error Flag.*/
    U8      packetRetry=0;
    const U32 handshakeMaxRetry = 60;
    BOOL    firstPacketFlag = TRUE;
    U8      flags = 0;                        /* Flags to rwBufferWriteEnd() below */
    HALI_LOG_ENTRY_STRING logString;
    char logMsg[ HALI_LOG_ENTRY_STRING_ARG_LEN ] = {0};
    U32     rcvBuffSize = rwBufferGetSize((RW_BUFFER_ID)BufferId, RW_BUFFER_OP_WRITE);

    /*
     * Perform some basic validation on the buffer about to be written. The
     * size can't be verified since its unknown at this point, so specify zero.
     */
    bufferStatus = rwBufferWriteValidate( (RW_BUFFER_ID)BufferId, Offset, 0);

    if( bufferStatus == RW_BUFFER_STS_SUCCESS )
    {

        /* If Erase flag enabled then clear flash region.*/
        if( FlashErase == 'Y' || FlashErase == 'y')
        {
            bufferStatus = rwBufferWriteStart( (RW_BUFFER_ID)BufferId,
                                               RW_BUFFER_FLAGS_ERASE | RW_BUFFER_FLAGS_DISPLAY_TRACE );
        }
        else
        {
            bufferStatus = rwBufferWriteStart( (RW_BUFFER_ID)BufferId, RW_BUFFER_FLAGS_DISPLAY_TRACE );
        }
        if( bufferStatus != RW_BUFFER_STS_SUCCESS )
        {
            FW_TRACE1_MACRO(HALI_TRACE_SEVERITY_ERROR,
                            FW_TRACE_STR_XMODEM_RWBUFF_WRITE_START_FAIL,
                            FW_TRACE_MASK_GENERAL,
                            bufferStatus);
            eraseError = 1;
        }
    }
    else
    {
        FW_TRACE2_MACRO(HALI_TRACE_SEVERITY_ERROR,
                        FW_TRACE_STR_XMODEM_RWBUFF_WRITE_VALID_FAIL,
                        FW_TRACE_MASK_GENERAL,
                        bufferStatus, BufferId);
        eraseError = 1;
    }

    /* Check for flash erase before writing data to flash.*/
    /* Perform transport specific file download init processing.  */
    if( (eraseError != 1) &&
        (TRUE == FptrTrnsCB(XMODEM_TRANS_DNLD_INIT, NULL, 0, PtrCliSession)) )
    {
        /* Try to handshake 10 times or still UART has data on RX size. */
        for( reTry = 0; reTry < handshakeMaxRetry ; reTry++ )
        {
            /* Initiate transmission with Handshaking Byte from Receiver. */
            bSuccess = FptrTrnsCB(XMODEM_TRANS_SEND_BYTES,
                (PU8)handShake, 1, PtrCliSession);

            if( bSuccess == FALSE )
            {
                FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                                FW_TRACE_STR_XMODEM_TX_HANDSHAKE_FAIL,
                                FW_TRACE_MASK_GENERAL);
            }
            else
            {
                /* Check if host has send any data */
                bSuccess = FptrTrnsCB(XMODEM_TRANS_RECV_BYTES,
                        (PU8)dBuff, 1, PtrCliSession);
                if( bSuccess == TRUE )
                {
                    bPktAvail = TRUE;
                    break;
                }
            }
         }

        if( bPktAvail == FALSE )
        {
            dataSize = 0;
        }
        else
        {
            /* Start receiving Data Packets.*/
            while ( endFlag != TRUE )
            {

                if( bPktAvail )
                {

                    /* Start Normal XModem Protocol.
                     * The full XModem protocol calls for padded 0x1A bytes
                     * to be placed in the last packet, then removed by the
                     * receiver before saving. This implementation does not
                     * remove the padding, which allows files to end in the
                     * 0x1A byte if needed. Any excess packet padding has
                     * no effect on Atlas images. */
                    bufSz = DATASIZE;                       /* Set buffer size.*/
                    startByte = dBuff[0];                   /* Get start byte of frame.*/
                    dataCrc = 0;                            /* Reset Data Crc.*/

                    switch( startByte )
                    {
                        case QUIT_Q:/* Stop XModem Protocol if start byte is Q. */
                            endFlag = TRUE;
                            FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_INFO,
                                            FW_TRACE_STR_XMODEM_QUIT,
                                            FW_TRACE_MASK_GENERAL);
                            break;

                        case QUIT_q:/* Stop XModem Protocol if start byte is q. */
                            endFlag = TRUE;
                            FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_INFO,
                                            FW_TRACE_STR_XMODEM_QUIT,
                                            FW_TRACE_MASK_GENERAL);
                            break;

                        case SOH :/* If it is Start of Frame. Read Next 132 bytes.*/
                            bSuccess = FptrTrnsCB(XMODEM_TRANS_RECV_BYTES,
                                (PU8)dBuff, 132, PtrCliSession);

                            FW_TRACE2_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                                            FW_TRACE_STR_XMODEM_SOH,
                                            FW_TRACE_MASK_GENERAL,
                                            dBuff[0], dBuff[1]);

                            if( bSuccess == TRUE )
                            {
                                /* Check for valid next packet number.*/
                                if ( dBuff[0] == pckNum )
                                {
                                    /* Calculate the Crc of received packet.
                                       Data in Packet start at index 2.*/
                                    for( dataIdx = 2; dataIdx < 130; dataIdx++ )
                                    {
                                        dataCrc = xCalcCRC( dataCrc, dBuff[dataIdx] );
                                    }

                                    /* Compare the calculated Crc with received Crc;
                                       Check receiving buffer size, taking into account the starting Offset */

                                    if( (((dataCrc & 0xff00) >> 8) == dBuff[130]) &&
                                        ((dataCrc & 0xff) == dBuff[131]) && 
                                        ((rcvBuffSize - Offset) >= bufSz))
                                    {
                                        /* If xmodem last-packet pad removal were used,
                                         * this is where a check would occur to determine:
                                         *   1) If the previous packet ended in 0x1A bytes,
                                         *      which were (erroneously) assumed to be last-
                                         *      packet padding before discovering that it
                                         *      was not actually the last packet
                                         *   2) If the current packet ends in 0x1A bytes,
                                         *      which will be assumed to be last-packet
                                         *      padding, pending the reception of either
                                         *      an EOT or another packet following this
                                         *      packet.
                                         */

                                        bufferStatus = rwBufferWrite( (RW_BUFFER_ID)BufferId,
                                                                       &dBuff[2],
                                                                       Offset,
                                                                       bufSz );
                                        if( bufferStatus != RW_BUFFER_STS_SUCCESS )
                                        {
                                            char canBuf[] = {CAN, CAN, CAN};

                                            /* Transmit CAN packet to cancel Xmodem transfer. */
                                            bSuccess = FptrTrnsCB(XMODEM_TRANS_SEND_BYTES,
                                                            (PU8)canBuf, sizeof(canBuf) , PtrCliSession);
                                            /* Eat ACK for CAN, if any */
                                             FptrTrnsCB(XMODEM_TRANS_RECV_BYTES,
                                                            (PU8)respByte, 1, PtrCliSession);

                                            /* Print appropriate error msg on CLI screen */
                                            if( RW_BUFFER_STS_WRITE_SIZE_ERROR == bufferStatus )
                                            {
                                                fprintf(&(PtrCliSession->OutFileHandle),
                                                    "\r\n\n Can't write beyond buffer size limit.\r\n\n");
                                            }
                                            else
                                            {
                                                if( bufferStatus == RW_BUFFER_STS_ARB_LOST )
                                                {
                                                    fprintf(&(PtrCliSession->OutFileHandle),"\r\n\n Another download preempted this current one.\r\n\n");
                                                }
                                                else
                                                {
                                                    fprintf(&(PtrCliSession->OutFileHandle),"\r\n\n Error writing to flash, status 0x%x\r\n\n", bufferStatus);

                                                    FW_TRACE1_MACRO(HALI_TRACE_SEVERITY_INFO,
                                                                    FW_TRACE_STR_XMODEM_FLASH_WRITE_ERR,
                                                                    FW_TRACE_MASK_GENERAL,
                                                                    bufferStatus);
                                                }
                                            }
                                            fprintf(&(PtrCliSession->OutFileHandle),"\r Transfer cancelled...\r\n\n");

                                            /* Terminate transfer as buffer write failed. */
                                            endFlag = TRUE;

                                            break;
                                        }
                                        if( firstPacketFlag == TRUE )
                                        {
                                            /* Ignore Rx buffer if any data is present. */
                                            bSuccess = FptrTrnsCB(XMODEM_TRANS_RECV_IGNORE,
                                                (PU8)dBuff, sizeof(dBuff), PtrCliSession);

                                            firstPacketFlag = FALSE;
                                        }
                                        bSuccess = FptrTrnsCB(XMODEM_TRANS_SEND_BYTES,
                                            (PU8)&sAck, 1, PtrCliSession);

                                        FW_TRACE1_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                                                        FW_TRACE_STR_XMODEM_ACK,
                                                        FW_TRACE_MASK_GENERAL,
                                                        pckNum);

                                        if( !bSuccess )
                                        {
                                            FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                                                            FW_TRACE_STR_XMODEM_TX_ACK_FAIL,
                                                            FW_TRACE_MASK_GENERAL);
                                        }
                                        else
                                        {
                                            /* Increment Packet Number.*/
                                            pckNum = pckNum + 1;

                                            /* Increment Received Byte Number.*/
                                            dataSize = dataSize + bufSz;

                                            /* Increment Current Flash Writing Offset.*/
                                            Offset = Offset + bufSz;
                                        }
                                    }
                                    else
                                    {
                                        /* Send NAK for Invalid Crc of Packet. */
                                        bSuccess = FptrTrnsCB(XMODEM_TRANS_SEND_BYTES,
                                            (PU8)&sNak, 1, PtrCliSession);

                                        if( !bSuccess )
                                        {
                                            FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                                                            FW_TRACE_STR_XMODEM_TX_NAK_FAIL,
                                                            FW_TRACE_MASK_GENERAL);
                                        }
                                        FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_INFO,
                                                        FW_TRACE_STR_XMODEM_BADCRC,
                                                        FW_TRACE_MASK_GENERAL);
                                    }
                                }
                                else
                                {
                                    FW_TRACE1_MACRO(HALI_TRACE_SEVERITY_INFO,
                                                    FW_TRACE_STR_XMODEM_BADNUM,
                                                    FW_TRACE_MASK_GENERAL,
                                                    pckNum);

                                    /*   Same packet number, means previous
                                         ACK was lost. So send ACK again.   */
                                    if ( dBuff[0] == (pckNum - 1) )
                                    {
                                        bSuccess = FptrTrnsCB(XMODEM_TRANS_SEND_BYTES,
                                            (PU8)&sAck, 1, PtrCliSession);

                                        if( !bSuccess )
                                        {
                                            FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                                                            FW_TRACE_STR_XMODEM_TX_REP_ACK_FAIL,
                                                            FW_TRACE_MASK_GENERAL);
                                        }
                                    }
                                    else
                                    {
                                        /* Send NAK for Invalid Packet Number. */
                                        bSuccess = FptrTrnsCB(XMODEM_TRANS_SEND_BYTES,
                                            (PU8)&sNak, 1, PtrCliSession);

                                        if( !bSuccess )
                                        {
                                            FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                                                            FW_TRACE_STR_XMODEM_TX_NAK_FAIL,
                                                            FW_TRACE_MASK_GENERAL);
                                        }
                                        FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_INFO,
                                                        FW_TRACE_STR_XMODEM_BAD_PKTNUM,
                                                        FW_TRACE_MASK_GENERAL);
                                    }
                                }
                            }

                            break;

                        case EOT :
                        case CAN :
                            FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_INFO,
                                            FW_TRACE_STR_XMODEM_EOT_CAN,
                                            FW_TRACE_MASK_GENERAL);

                            /* Send ACK for CAN or EOT. */
                            bSuccess = FptrTrnsCB(XMODEM_TRANS_SEND_BYTES,
                                (PU8)&sAck, 1, PtrCliSession);

                            if( !bSuccess )
                            {
                                FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_DEBUG,
                                                FW_TRACE_STR_XMODEM_TX_ACK_FAIL,
                                                FW_TRACE_MASK_GENERAL);
                            }

                            endFlag = TRUE;
                            break;

                        default:
                            /* Send NAK for Absence of Data/EOT Packet. */
                            FptrTrnsCB(XMODEM_TRANS_SEND_BYTES,
                                (PU8)&sNak, 1, PtrCliSession);
                            break;
                    }
                }

                if( !endFlag )
                {
                    bPktAvail = FptrTrnsCB(XMODEM_TRANS_RECV_BYTES,
                        (PU8)dBuff, 1, PtrCliSession);

                    if( !bPktAvail )
                    {
                        haliOsThreadSleep(10);

                        /* Send NAK for Absence of Data/EOT Packet. */
                        FptrTrnsCB(XMODEM_TRANS_SEND_BYTES,
                            (PU8)&sNak, 1, PtrCliSession);

                        FW_TRACE0_MACRO(HALI_TRACE_SEVERITY_INFO,
                                        FW_TRACE_STR_XMODEM_RETRY,
                                        FW_TRACE_MASK_GENERAL);

                        if ( ++packetRetry > MAXRETRIES )
                        {
                            endFlag = TRUE;
                        }
                    }
                    else
                    {
                        packetRetry =0;
                    }
                }
            }
        }
    }

    if( eraseError != 1 )
    {
        /*
         * Perform any clean up required after completing the buffer write.
         */
        flags = RW_BUFFER_FLAGS_DISPLAY_TRACE;

        bufferStatus = rwBufferWriteEnd( (RW_BUFFER_ID)BufferId, flags );
        if ( bufferStatus != RW_BUFFER_STS_SUCCESS )
        {
            fprintf(&(PtrCliSession->OutFileHandle),
                    "\r\n\nReadWrite Buffer WriteEnd Error 0x%x on buffer ID 0x%x\r\n",
                    bufferStatus,
                    BufferId);

            /* Add error log message */
            sprintf(logMsg, "WriteEnd Error 0x%x on buffer ID 0x%x", bufferStatus, BufferId);
            if( haliLogCreateStringLogEntry(
                    &logString,
                    HALI_LOG_LOCALE_RWBUFFER,
                    HALI_LOG_CLASS_CRITICAL,
                    logMsg ) == TRUE )
            {
                haliLogAddEntry( &logString );
            }
        }
    }

    /* Perform transport specific file download exit processing. */
    FptrTrnsCB(XMODEM_TRANS_DNLD_EXIT, NULL, 0, PtrCliSession);

    /* Return Number of bytes successfully received.*/
    return dataSize;
}
