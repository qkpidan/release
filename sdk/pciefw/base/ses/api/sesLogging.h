/***************************************************************************
 *                                                                         *
 *  (c) 2009-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesLogging.h
 *          Title:  SES Logging data structures and APIs.
 *     Programmer:  Saurabh Khanvilkar
 *  Creation Date:  Jun 29, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/29/19  VP    PEXSW-1204: Add Doxygen module description
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains data structures and functions which facilitate
 *  logging for SES.
 *
 *  NOTE: In case of the following events it is advisible to use HAL
 *  logging structures instead of SES logging structures -
 *   - SES config page related logging (use HALI_LOG_ENTRY_CONFIG_PAGE)
 *   - SES SCSI command related logging (use HALI_LOG_ENTRY_CDB_SENSE)
 *
 *-------------------------------------------------------------------------
 */

#ifndef _SES_LOGGING
#define _SES_LOGGING

#include <string.h>

#include "basetype.h"
#include "haliHealth.h"

/** @addtogroup sesLogging SES Logging API
 *
 * SES Logging API provides the support functions necessary to make use
 * of logging services offered by SES module
 *
 *  @{ */

/**@name SES log message classification*/
/**@{*/
#define SES_LOG_CATEGORY_ELEMENT_INFO 0x00
#define SES_LOG_CATEGORY_ALARM        0x01
#define SES_LOG_CATEGORY_MSG          0x02
/**@}*/

/**
 *  SES element info logging structure.  This structure should be exactly 39
 *  bytes in length as it is part of a union.
 */
typedef struct _SES_LOG_ENTRY_ELEMENT_INFO
{
    /**
     *  SES element type
     */
    U8 ElementType;

    /**
     *  SES element number as it appears in the Configuration Diagnostic Page.
     */
    U8 ElementNo;

    /**
     *  Element status data based on element-type, as defined in SES-spec.
     */
    U8 StatusData[ 4 ];

    /**
     *  Reserved.
     */
    U8 Reserved[ 33 ];
} SES_LOG_ENTRY_ELEMENT_INFO, *PTR_SES_LOG_ENTRY_ELEMENT_INFO;


/**
 *  SES alarm logging structure.  This structure should be exactly 39 bytes in
 *  length as it is part of a union.
 */
typedef __packed struct _SES_LOG_ENTRY_ALARM
{
    /**
     *  This is the set threshold value for the parameter being measured. The pa
     *  rameter  is different depending on the element type. For e.g. it will be
     *  voltage  for  Voltage Sensor element, temperature for Temperature Sensor
     *  element,  etc. and the interpretation and unit of the value here will be
     *  as defined in the SES spec.
     */
    U32 SetValue;

    /**
     *  This is the captured value of the parameter being measured.
     */
    U32 CapturedValue;

    /**
     *  SES element type
     */
    U8  ElementType;

    /**
     *  SES element number as it appears in the Configuration Diagnostic Page.
     */
    U8  ElementNo;

    /**
     *  The threshold being measured which should be one of -
     *    0x00 - Critical High
     *    0x01 - Warning High
     *    0x02 - Warning Low
     *    0x03 - Critical Low
     */
    U8  Threshold;

    /**
     *  Reserved.
     */
    U8  Reserved[ 28 ];
} SES_LOG_ENTRY_ALARM, *PTR_SES_LOG_ENTRY_ALARM;


/**
 *  SES logging structure for text message logging.  This structure should be
 *  exactly 39 bytes in length as it is part of a union.
 */
typedef struct _SES_LOG_ENTRY_MSG
{
    /**
     *  Message string.
     */
    char String[ 39 ];
} SES_LOG_ENTRY_MSG, *PTR_SES_LOG_ENTRY_MSG;


/**
 *  SES logging structure
 */
typedef struct _SES_LOG_ENTRY
{
    /**
     *  Log entry header.
     */
    LOG_ENTRY_HEADER LogEntryHeader;

    /**
     *  Log data header.
     */
    LOG_DATA_HEADER LogDataHeader;

    /** 40-byte fixed size log data */
    struct
    {
        /** Union for element info, alarm or message. */
        union
        {
            /**
             *  To be used for reporting SES element status.
             */
            SES_LOG_ENTRY_ELEMENT_INFO ElementInfo;

            /**
             *  To be used for reporting threshold violation
             *  alarms on an SES element.
             */
            SES_LOG_ENTRY_ALARM        Alarm;

            /**
             *  To be used for general descriptive messaging for SES.
             */
            SES_LOG_ENTRY_MSG          Msg;
        } u;

        /**
         *  Category of log message.
         */
        U8 Category;
    } SesLog;
} SES_LOG_ENTRY, *PTR_SES_LOG_ENTRY;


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
 * @retval #TRUE SES log record could be created successfully
 * @retval #FALSE SES log record could not be created
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
BOOL sesLogCreateEntry( PTR_SES_LOG_ENTRY PtrSesLogEntry, U8 LogClass,
                        U8 LogCategory, void *PtrLogData );


/** @} */

#endif /* #ifndef _SES_LOGGING */
