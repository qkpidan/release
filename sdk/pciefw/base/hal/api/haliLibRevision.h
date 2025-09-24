 /***************************************************************************
 *                                                                         *
 *  (c) 2010-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliLibVersion.h
 *          Title:  SDK's HAL library revision info
 *     Programmer:  Malegiri Das
 *  Creation Date:  May 14 2010
 *
 *  Version History
 *  ---------------
 *
 *  Date        Who   Description
 *-----------------------------------------------------------------------------
 *  05/29/19    PS    PEXSW-1207 : Add Doxygen module description
 *  08/13/14    SVN   SCGCQ00738755: Copyright header updated.
 *  07/19/13    AKS   ER SCGCQ00418657: Updated doxygen documentation.
 *  05/14/10    MDAS  Initial version.
 *
 *  Description
 *  ------------
 *  This file contains SDK's HAL library revision prototype
 *-----------------------------------------------------------------------------
 */

#if !defined _HALI_LIBREVISION_H
#define _HALI_LIBREVISION_H

/** @addtogroup haliLibRevision Library Revision API
 *
 *  Library Revision API contains function to get the HAL Library revision info
 *
 *  @{ */

/**
 * @Name:   haliGetLibRevision()
 *
 * @Description: This API gets the SDK's HAL library revision info
 *
 * @return  PTR_FW_VERSION gets populated with the revision info
 *
 * @note    the haliversion.h header file is auto generated
 *****************************************************************************/
PTR_FW_VERSION haliGetLibRevision( void );

/** @} */

#endif // !defined _HALI_LIBREVISION_H

