/***************************************************************************
 *                                                                         *
 *  (c) 2022 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  mbedtlsShim.h
 *          Title:  mbedTLS shim H file
 *     Programmer:  Shivaraj Shetty
 *  Creation Date:  April 18, 2022
 *
 *  Version History
 *  ---------------
 *
 *  Date       Who         Description
 *  --------   -------     -------------------------------------------------------
 *  04/18/22   SS          DCSG01146644: Initial version of shim for mbedTLS
 *
 *
 * Description
 * ------------
 *  This file contains helper functions for mbedTLS interaction
 *
 *-----------------------------------------------------------------------------
 */

#include "basetype.h"

/**
 * @Name: mbedtlsLibIntfSnprintf
 *
 * @Description: Interface function for snprintf for mbedtls
 *
 * @param PtrBuf    : Bufer pointer where the data has to be written
 * @param BufSize   : Size of the buffer where data has to be written
 * @param PtrFmtstr : Contains the format string
 *
 * @return : On success, number of characters written to the buffer. On failure error code
 *
 */
int mbedtlsLibIntfSnprintf(char *PtrBuf, unsigned int  BufSize, const char* PtrFmtstr, ...);


/**
 * @Name: mbedtlsLibIntfPrintf
 *
 * @Description: Interface function for printf for mbedtls
 *
 * @param PtrFmtstr : Contains the format string
 *
 * @return : On success, number of characters printed. On failure error code
 *
 */
int mbedtlsLibIntfPrintf(const char* PtrFmtstr, ...);


/**
 * @Name: mbedtlsLibIntfCalloc
 *
 * @Description: Interface function for calloc for mbedtls
 *
 * @param Num   : The number of elements to be allocated
 * @param Size  : Size of the elements
 *
 * @return : None.
 */
void *mbedtlsLibIntfCalloc(int Num, int Size);


/**
 * @Name: mbedtlsLibIntfFree
 *
 * @Description: Interface function for free for mbedtls
 *
 * @param Ptr Pointer to the memory block that needs to be freed
 *
 * @return : None.
 */
void mbedtlsLibIntfFree(void *Ptr);


/**
 * @Name: mbedtlsLibIntfSeedValueGet
 *
 * @Description: Interface function for printf for mbedtls
 *
 * @param PtrSeed : Pointer to the buffer where seed value to be filled.
 * @param Size    : Size in bytes of seed buffer.
 *
 * @return : On success 0. On failure error code
 */
S32 mbedtlsLibIntfSeedValueGet(unsigned char *PtrSeed, int Size);


/**
 * @Name: mbedtlsLibIntfCdiValueGet
 *
 * @Description: Interface function to get CDI value which is used to generate a key pair
 *
 * @param PtrData    : Callback-specific data pointer
 * @param PtrCdi     : Pointer to the buffer where Cdi value to be filled
 * @param Len        : Maximum size of the Cdi value
 * @param PtrLen    : Actual amount of bytes written into the buffer
 *
 * @return : On success 0. On failure error code
 */
S32 mbedtlsLibIntfCdiValueGet(void *PtrData, unsigned char *PtrCdi, size_t Len, size_t *PtrLen);
