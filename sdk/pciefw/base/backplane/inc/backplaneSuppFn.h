/***************************************************************************
 *                                                                         *
 *  (c) 2019 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  backplaneSuppFn.h
 *          Title:  Additional support functions
 *     Programmer:  Venkatesh Paulsamy
 *  Creation Date:  May 09, 2019
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who       Description
 *  --------  -------   -------------------------------------------------------
 *  05/09/19   VP       PEXSW-1170: Initial version.
 *
 *
 * Description
 * ------------
 *  Additional support functions needed by the Backplane module
 *
 *-------------------------------------------------------------------------
 */


#if !defined BPLANE_SUPP_FN_H
#define BPLANE_SUPP_FN_H


// Include files
#include "backplane.h"


/*****************************************
 * FUNCTIONS
 ****************************************/

char *bplaneGetTraceString( U16 StringIndex );

U32 bplaneGetMaxTraceStrings( void );

#endif // !defined BPLANE_SUPP_FN_H
