/***************************************************************************
 *                                                                         *
 *  (c) 2019 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  backplaneSuppFn.c
 *          Title:  Backplane support functions
 *     Programmer:  Venkatesh Paulsamy
 *  Creation Date:  May 09, 2019
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who      Description
 *  --------  -------  -------------------------------------------------------
 *  05/09/19  VP       PEXSW-1170: Initial version
 *
 *
 * Description
 * ------------
 *  Backplane needed support functions
 *
 *-----------------------------------------------------------------------------
 */


#include "backplane.h"
#include "backplaneTraceDebug.h"  // For tracing


/******************************************************************************
 *
 * @Name:   bplaneiGetTraceString()
 *
 * @Description:  This function allows caller to get a BP trace
 *                string for given string index.
 *
 * @param  StringIndex - trace string index
 *
 * @return char * - Pointer to trace string for given string index.
 *
 *****************************************************************************/
char * bplaneiGetTraceString( U16 StringIndex )
{
    char * fmtString = NULL;


    if ( StringIndex <= BPL_DBG_STR_MAX_INDEX )
    {
        fmtString = (char *)gBplTraceStrings[StringIndex];
    }

    return fmtString;
}




/******************************************************************************
 *
 * @Name:   bplaneiGetMaxTraceStrings()
 *
 * @Description:  This function returns the max number of BP trace strings.
 *
 * @return  U32 - Max number of BP trace strings.
 *
 *****************************************************************************/
U32 bplaneiGetMaxTraceStrings( void )
{
    return BPL_DBG_STR_MAX_INDEX;
}
