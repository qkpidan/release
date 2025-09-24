/***************************************************************************
 *                                                                         *
 *  (c) 2009-2018 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesLogging.c
 *          Title:  SES Logging APIs.
 *     Programmer:  Saurabh Khanvilkar
 *  Creation Date:  Jun 29, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  03/05/18  BP    SCGCQ01581489: Updated log entry qualifier.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains functions which facilitate logging for SES.
 *
 *-------------------------------------------------------------------------
 */

#include "sesGeneric.h"

/**
 * @Name: sesLogCreateEntry()
 *
 * @Description: Creates an SES log entry record which is ready to be logged in
 *               the log region.
 *
 * @param PtrSesLogEntry SES log entry data structure to be initialized
 * @param LogClass One of the HAL log classes
 * @param LogCategory Identification for log data type
 * @param PtrLogData Data compliant to one of the well-defined SES log structs
 *
 * @retval TRUE SES log record could be created successfully
 * @retval FALSE SES log record could not be created
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
BOOL sesLogCreateEntry( PTR_SES_LOG_ENTRY PtrSesLogEntry, U8 LogClass,
                        U8 LogCategory, void *PtrLogData )
{
    if( ( SES_LOG_CATEGORY_ELEMENT_INFO != LogCategory ) &&
        ( SES_LOG_CATEGORY_ALARM        != LogCategory ) &&
        ( SES_LOG_CATEGORY_MSG          != LogCategory ) )
    {
        return( FALSE );
    }

    if( haliLogCreateEntry( PtrSesLogEntry,
                            HALI_LOG_ENTRY_QUAL_BRCM_LOG_ENTRY ) )
    {
        /* fill log header data */

        PtrSesLogEntry->LogDataHeader.LogCode = HALI_LOG_CODE_NONE;
        PtrSesLogEntry->LogDataHeader.Locale = HALI_LOG_LOCALE_SES;
        PtrSesLogEntry->LogDataHeader.ArgumentType = HALI_LOG_ARGS_NONE;
        PtrSesLogEntry->LogDataHeader.LogClass = LogClass;

        /* fill SES specific log data */

        PtrSesLogEntry->SesLog.Category = LogCategory;

        memcpy( (void *)(&(PtrSesLogEntry->SesLog.u)), PtrLogData,
                sizeof( PtrSesLogEntry->SesLog.u ) );

        return( TRUE );
    }
    else
    {
        return( FALSE );
    }
}
