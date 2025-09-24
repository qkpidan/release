/***************************************************************************
 *                                                                         *
 *  (c) 2008-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesDataTypes.h
 *          Title:  SES specific data types.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 12, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/29/19  VP    PEXSW-1204: Add Doxygen module description
 *  08/29/16  BP    SCGCQ01170352: Corrected SES group name.
 *  08/06/14  SVN   SCGCQ00738752: Copyright header updated.
 *  07/19/13  AKS   ER SCGCQ00418657: Updated doxygen documentation.
 *  11/28/11  BJH   Removed __packed attributes to support GHS ARM compilation.
 *  11/12/08  SM    Initial version.
 *
 *
 * Description
 * ------------
 *  This file contains the data types declared by SES.
 *-------------------------------------------------------------------------
 */
#ifndef _SES_DATATYPES
#define _SES_DATATYPES

#include "basetype.h"

/** @addtogroup sesDataTypes SCSI Enclosure Services (SES) Data Types
 *
 * Contains the data type definitions needed to interface with
 * SCSI Enclosure Services
 *
 *  @{ */

/**
* Structure declared for 4 byte fields of SES.
*/
/* Removed the __packed attribute from this structure. */
typedef struct
{
    /** Array of four bytes. */
    unsigned char byte[4];
}BYTE4;

/**
* Structure declared for 8 byte fields of SES.
*/
/* Removed the __packed attribute from this structure. */
typedef struct
{
    /** Array of eight bytes. */
    unsigned char byte[8];
}BYTE8;

/**
* Structure declared for 16 byte fields of SES.
*/
/* Removed the __packed attribute from this structure. */
typedef struct
{
    /** Array of sixteen bytes. */
    unsigned char byte[16];
}BYTE16;


/** @} */

#endif
