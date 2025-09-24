/***************************************************************************
 *                                                                         *
 *  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliCommon.h
 *          Title:  Command line interface - Common
 *     Programmer:  Shameer Puthalan
 *  Creation Date:  June 15, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who         Description
 *  --------  -------     -------------------------------------------------------
 *  06/12/24  GH          DCSG01733971: Add extern gPtrCliPrintHeader_long
 *  03/08/22  RS          DCSG01156506: Coverity fixes.
 *  01/21/22  VP          DCSG01122035: Update CLI cmd structure for arg validation
 *  05/10/17  DJG         SCGCQ01332193: Restored cliStrToIp().
 *  04/19/16  BP          SCGCQ01051249: Cleaned up Doxygen tags.
 *  02/24/15  KAM         Initial version for Tiger based on Cub
 *
 *
 * Description
 * ------------
 *  This file contains helper functions and data types common to all
 *  CLI modules
 *
 *-----------------------------------------------------------------------------
 */

 #ifndef _CLI_COMMON_H
 #define _CLI_COMMON_H


#include "haliApi.h"

/* This structure  holds CLI command information */
typedef struct _CLI_CMD_INFO
{
    PU8 PtrCmdName;
    PU8 PtrOneLineHelp;
    U8  MinArgCount;
    U8  MaxArgCount;
    CLI_COMMAND_FUNCTION_PTR PtrToFunCall;
}CLI_CMD_INFO,*PTR_CLI_CMD_INFO; 


/* Variables common to all CLI modules */
/* Cli Command info Display Header.*/
extern const PU8 gPtrCliPrintHeader;
extern const PU8 gPtrCliPrintHeader_long;

extern const PU8 gPtrCliPrintError;

/*Header type (8/16/32) to print Header (cliPrintHeader)*/
typedef enum _HEADER_TYPE
{
    HDR_8   = 0x08U,
    HDR_16  = 0x10U,
    HDR_32  = 0x20U

}HEADER_TYPE;


/**
 * @Name:   cliPrintHeader()
 *
 * @Description: This function prints header for 8-bit and
 *             16-bit data display.
 *
 * @param HdrType - Type of header (i.e 8/16/32)
 * @param Length - Header length
 * @param PtrFileHandle - File Handle pointer to the IO file.
 *
 * @return void
 *
 *****************************************************************************/
void cliPrintHeader( HEADER_TYPE HdrType, U32 Length, FILE * PtrFileHandle );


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
 *****************************************************************************/
BOOL cliStrToIp( const char * PtrIpString,
                PTR_HALI_MFG_CONFIG_TCPIP_IPADDR PtrIpAddress );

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
                        PU32 DWordArray, U32 Length );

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
                         U32 Len );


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
void cliDisplayWordData( PTR_CLI_SESSION_INFO PtrSessionInfo, PU8 Ptrbuf, U32 Len );

#endif /*_CLI_COMMON_H*/

