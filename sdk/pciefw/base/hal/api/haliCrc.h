
/***************************************************************************
 *                                                                         *
 *  (c) 2021 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliCrc.h
 *          Title:  CRC generation
 *     Programmer:  Manish Sadhwani
 *  Creation Date:  Sep 03, 2021
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  09/02/21  MS    DCSG00945617: Added function for generating 32bit CRC.
 *
 * Description
 * ------------
 *  This file contains the function prototypes and data types to use
 *  with CRC generation routines.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_CRC_H
#define _HALI_CRC_H

/**
 *                                                                   
 * @Name  haliInitCrc32Table( ) 
 *  
 * @Description:       This function is used  to fill the array/table used 
 *                     for calculation of the 32 bit CRC.
 *                                                                   
 *****************************************************************************/
void haliInitCrc32Table( void ) ;


/**
 * @Name:   haliGenCrc32()
 *
 * @Description:     This function calculates the 32 bit CRC for a 
 *                   particular buffer of data.
 * 
 * @param  PtrBuf    Pointer to buffer to calculate CRC on.
 * 
 * @param  BufLen    Length of valid data in buffer to calculate 
 *                   the CRC on.
 *  
 * @param  Crc       Seed value for calcualting CRC.
 *  
 * @retval           Valid CRC populated.
 * @retval FAILURE - Invalid input parameter detected.
 *     
 ****************************************************************************/
U32 haliGenCrc32(void *PtrBuf, U32 BufLen, U32 Crc);

#endif
