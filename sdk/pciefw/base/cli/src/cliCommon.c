/***************************************************************************
 *                                                                         *
 *  (c) 2009-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliCommon.c
 *          Title:  Command line interface - Common
 *     Programmer:  Shameer Puthalan
 *  Creation Date:  June 15, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  06/12/24  GH        DCSG01733971: Add gPtrCliPrintHeader_long
 *  03/08/22  RS        DCSG01156506: Coverity fixes.
 *  05/22/17  SAN       SCGCQ01349996: Minor format change to memory display
 *  05/10/17  DJG       SCGCQ01332193: Restored cliStrToIp().
 *  12/05/16  SAN       SCGCQ01051222: Update header display for cleaner output
 *  04/19/16  BP        SCGCQ01051249: Cleaned up Doxygen tags.
 *  02/24/15  KAM       Initial version for Tiger based on Cub
 *
 * Description
 * ------------
 *  This file implements CLI helper functions declared in cliCommon.h
 *
 *-----------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "fileStructure.h"
#include "cliCore.h"
#include "cliCommon.h"

/* Column size of printing ascii data.With byte column size 16,
 * data displayed on a single line is crossing the Screen limit
 * hence BYTE_COLUMN_SIZE is set to 16 */
#define BYTE_COLUMN_SIZE   16

/* Variables common to all CLI modules */

/* Cli Command info Display Header.*/
const PU8 gPtrCliPrintHeader = "========================================"
                               "========================================";

const PU8 gPtrCliPrintHeader_long = "================================================================================="
                                    "=================================================================================";


/**
 * @Name:   cliPrintHeader()
 *
 * @Description: This function prints header for 8-bit ,
 *             16-bit and 32-bit data display.
 *
 * @Param HdrType - Type of header (i.e 8/16/32)
 * @Param Length - Header length
 * @param PtrFileHandle - File Handle pointer to the IO file.
 *
 *****************************************************************************/
void cliPrintHeader( HEADER_TYPE HdrType, U32 Length, FILE * PtrFileHandle )
{
    U8  offset;
    U8  increment;
    PU8 ptrHdr;

    /* Set printf() format string depending upon header type */
    ptrHdr = (PU8)((HdrType == HDR_32) ? "%10d" :
                   (HdrType == HDR_16) ? "%6d" : "%4d" );

    /* Set offset increment based on access type */
    increment = (U8)(HdrType >> 3);

    /* Set max offset to display */
    Length = (Length * increment);
    if( Length > 16U )
    {
        Length = 16U;
    }

    fprintf(PtrFileHandle, "%s\r\n Address ", gPtrCliPrintHeader);

    /* Display header for up to 16 bytes of address */
    for( offset = 0U; offset < Length; offset += increment )
    {
        fprintf(PtrFileHandle, (const char*)ptrHdr, offset);
    }

    fprintf(PtrFileHandle, "\r\n%s\r\n", gPtrCliPrintHeader);
}

/**
 * @Name:   cliStrToIp
 *
 * @Description: This function retrives the IP address from
 *             IP address string.
 *
 * @param String - IP address string.
 *
 * @param PtrIpAddress - Pointer to structure to return IP address.
 *
 * @return - Returns status of IP string parsing i.e.
 *          TRUE - Valid IP address.
 *          FALSE - Invalid IP address.
 *
 * @note This function has multiple returns
 *
 *****************************************************************************/
BOOL cliStrToIp( const char * PtrIpString,
                PTR_HALI_MFG_CONFIG_TCPIP_IPADDR PtrIpAddress )
{
    U32     tkCount, tkLen;
    PU8     ptrToken = NULL;
    U32     ipAddressByte = 0U;
    S32     retFDVal = 0;
    tkCount = 0U;
    tkLen = 0U;

    /* Separate out the tokens in the IP address string.*/
    ptrToken = (PU8)strtok( (char *)PtrIpString, "." );

    for( tkCount = 0U; tkCount < 4U; tkCount++ )
    {
        if(NULL == ptrToken)
        {
            return FALSE;
        }

        tkLen = strlen((const char*)ptrToken);

        if( tkLen > 3U )
        {
            /*
             * if token length is bigger than maximum token buffer
             * then it will return error.
             */
            return FALSE;
        }

        /* Get IP address byte.*/
        retFDVal = sscanf((const char *)ptrToken, "%d%c",
                         &ipAddressByte, ".");
        if( retFDVal == 1 )
        {
            /* Check for IP address range */
            if( ipAddressByte <= 255U )
            {
                PtrIpAddress->u.Byte[3U - tkCount] = (U8)ipAddressByte;
            }
            else
            {
                return FALSE;
            }
        }
        else
        {
            /* Invalid decimal number */
            return FALSE;
        }

        ptrToken = (PU8)strtok( NULL, "." );
    }

    /* Check for too many tokens */
    if( ptrToken != NULL )
    {
        return FALSE;
    }
    return TRUE;
}


/**
 * @Name:   cliOutputHexDwords
 *
 * @Description: This is a worker function that prints an array of DWORDs as
 *             hex DWORDs.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 * @param DWordArray - Array of DWORDs to print
 * @param Length - The length of DWord array in bytes
 *
 *****************************************************************************/
void cliOutputHexDwords( PTR_CLI_SESSION_INFO PtrSessionInfo,
                        PU32 DWordArray, U32 Length )
{
    U32 index;

    for( index = 0U;
         index < (Length / sizeof(U32));
         index++ )
    {
        if( !(index & 0x3U) )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), " \r\n");
        }
        fprintf(&(PtrSessionInfo->OutFileHandle),
                " %08x ", DWordArray[index]);
    }
}


/**
 * @Name:                 cliDisplayByteData
 *
 * @Description:          This function prints data in hex and corresponding
 *                        ASCII chars
 *
 * @param PtrSessionInfo: Pointer to the CLI session information structure.
 * @param Ptrbuf:         Pointer to data to be printed
 * @param Len:            The length of data in bytes
 *
 *****************************************************************************/
void cliDisplayByteData( PTR_CLI_SESSION_INFO PtrSessionInfo, PU8 Ptrbuf,
                         U32 Len )
{
    U32 index;
    S32 count;
    U8 data[BYTE_COLUMN_SIZE];

    /* Display byte data for given Len. Print each row having
     * BYTE_COLUMN_SIZE columns.  After displaying data in hex, display
     * corresponding ASCII chars for that row.
     */
    for( index = 0U, count = 0; index < Len; index++, count++ )
    {
        /* For each row display index */
        if( count == 0 )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "%04x : ", index);
        }
        /* Print SEEPROM data in hex */
        fprintf(&(PtrSessionInfo->OutFileHandle), "%02x ",Ptrbuf[index]);

        /* Check for data content if it is any char between '0-9'/'a-z/'A-Z''
         * or special character''
         */
        if( !((Ptrbuf[index] >= ' ') && (Ptrbuf[index] <= '~')) )
        {
            data[count] = ' ';
        }
        else
        {
            data[count] = Ptrbuf[index];
        }
        if( count == (sizeof (data) - 1) )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "   ");
            /* Print ASCII data for current row */
            for( count = 0; count < sizeof (data); count++ )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "%c", data[count]);
            }
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
            count = -1;
        }
    }
    if( count != 0 )
    {
        /* Pad last line with spaces so as to keep next line blank */
        for( index = count; index < sizeof (data); index++ )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "   ");
        }
        fprintf(&(PtrSessionInfo->OutFileHandle), "   ");
        for( index = 0U; index < count; index++ )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "%c",data[index]);
        }
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
    }
}

/**
 * @Name:                 cliDisplayWordData
 *
 * @Description:          This function prints data in hex and corresponding
 *                        ASCII chars.  Offsets are output in decimal and grouping
 *                        is done with 16-bit words of data.  This format works
 *                        well for data such as ATA IDENTIFY DEVICE data which is
 *                        discussed and referenced in the ATA spec as words.
 *
 * @param PtrSessionInfo: Pointer to the CLI session information structure.
 * @param Ptrbuf:         Pointer to data to be printed
 * @param Len:            The length of data in bytes
 *
 *****************************************************************************/
void cliDisplayWordData( PTR_CLI_SESSION_INFO PtrSessionInfo, PU8 Ptrbuf, U32 Len )
{
    U32 index;
    S32 count;
    U8 data[BYTE_COLUMN_SIZE];

    /* Display word data for given Len. Print each row having
     * BYTE_COLUMN_SIZE columns.  After displaying data in hex, display
     * corresponding ASCII chars for that row.
     */
    for( index = 0U, count = 0; index < Len; index++, count++ )
    {
        /* For each row display word index (in decimal) */
        if( count == 0 )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "%04d : ", index/2);
        }
        /* Print data in hex */
        fprintf(&(PtrSessionInfo->OutFileHandle), "%02x", Ptrbuf[index]);

        if( (index % 2U != 0U) )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), " ");
        }

        /* Check for data content if it is any char between '0-9'/'a-z/'A-Z''
         * or special character''
         */
        if( !((Ptrbuf[index] >= ' ') && (Ptrbuf[index] <= '~')) )
        {
            data[count] = ' ';
        }
        else
        {
            data[count] = Ptrbuf[index];
        }
        if( count == (sizeof (data) - 1) )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "   ");
            /* Print ASCII data for current row */
            for( count = 0; count < sizeof (data); count++ )
            {
                fprintf(&(PtrSessionInfo->OutFileHandle), "%c", data[count]);
            }
            fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
            count = -1;
        }
    }
    if( count != 0 )
    {
        /* Pad last line with spaces so as to keep next line blank */
        for( index = count; index < sizeof (data); index++ )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "   ");
        }
        fprintf(&(PtrSessionInfo->OutFileHandle), "   ");
        for( index = 0U; index < count; index++ )
        {
            fprintf(&(PtrSessionInfo->OutFileHandle), "%c", data[index]);
        }
        fprintf(&(PtrSessionInfo->OutFileHandle), "\r\n");
    }
}

