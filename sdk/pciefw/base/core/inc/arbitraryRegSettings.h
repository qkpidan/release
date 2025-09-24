/***************************************************************************
 *                                                                         *
 *  (c) 2008-2014 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  arbitraryRegSettings.h
 *          Title:  Operations for Arbitrary Register Settings
 *     Programmer:  Anand Pande
 *  Creation Date:  Nov 06, 2008
 *
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  08/11/14  SVN   SCGCQ00738753: Copyright header updated.
 *  11/06/08  ADP   Initial verison
 *
 *  Description
 *  ------------
 *  This file contains declaration of functions performing operations as 
 *  specified in the Config Page for Arbitrary Register Settings
 *
 ***************************************************************************/

#ifndef _ARB_REG_H
#define _ARB_REG_H


/**
 *
 * @Name:            mfgConfigOperate8Bit()
 *
 * @Description:     Writes the data to the given address. While writing,
 *                   specified bitwise operation is performed
 *
 * @param Address:   The address of PU8 type, where the data is stored
 * @param Data:      The U8 data which is to be stored
 * @param Operation: The bitwise operation performed on the data while storing
 *
 *****************************************************************************/
void mfgConfigOperate8Bit( PU8 Address, U8 Data, U16 Operation );


/**
 *
 * @Name:            mfgConfigOperate16Bit()
 *
 * @Description:     Writes the data to the given address. While writing,
 *                   specified bitwise operation is performed
 *
 * @param Address:   The address of PU16 type, where the data is stored
 * @param Data:      The U16 data which is to be stored
 * @param Operation: The bitwise operation performed on the data while storing
 *
 *****************************************************************************/
void mfgConfigOperate16Bit( PU16 Address, U16 Data, U16 Operation );


/**
 *
 * @Name:            mfgConfigOperate32Bit()
 *
 * @Description:     Writes the data to the given address. While writing,
 *                   specified bitwise operation is performed
 *
 * @param Address:   The address of PU32 type, where the data is stored
 * @param Data:      The U32 data which is to be stored
 * @param Operation: The bitwise operation performed on the data while storing
 *
 *****************************************************************************/
void mfgConfigOperate32Bit( PU32 Address, U32 Data, U16 Operation );


/** @} */

#endif

