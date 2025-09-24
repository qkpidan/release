/**
 * @file pldmiTypes.h
 *
 * @brief PLDM data types definitions that are used by all PLDM Modules.
 *
 * @details This file contains various definitions for data types that are used in
 *          PLDM  Library (including PLDM message fields and data structure definitions).
 *
 * @copyright Copyright 2019-2024 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _PLDM_TYPES_H
#define _PLDM_TYPES_H

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

/* Definition of NULL*/
#ifndef PLDM_NULL
#define PLDM_NULL OOB_NULL /**< Definition of NULL*/
#endif // NULL

/* Definition of PLDM_INLINE */
#ifndef PLDM_INLINE
#define PLDM_INLINE OOB_INLINE /**< Definition of PLDM_INLINE */
#endif

/** Boolean value for TRUE  */
#define PLDM_TRUE   1
/** Boolean value for FALSE */
#define PLDM_FALSE  0

/*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */

/** Unsigned 8-bit binary integer */
typedef OOB_U8 PLDM_U8;

/** Unsigned 16-bit binary integer */
typedef OOB_U16 PLDM_U16;

/** Unsigned 32-bit binary integer*/
typedef OOB_U32 PLDM_U32;

/** Unsigned 64-bit binary integer*/
typedef OOB_U64 PLDM_U64;

/** Signed 8-bit binary integer */
typedef OOB_S8 PLDM_S8;

/** Signed 16-bit binary integer*/
typedef OOB_S16 PLDM_S16;

/** Signed 32-bit binary integer*/
typedef OOB_S32 PLDM_S32;

/** Signed 64-bit binary integer*/
typedef OOB_S64 PLDM_S64;

/** pointer to unsigned 8-bit binary integer */
typedef OOB_U8* PPLDM_U8;

/** pointer to unsigned 16-bit binary integer */
typedef OOB_U16* PPLDM_U16;

/** pointer to unsigned 32-bit binary integer */
typedef OOB_U32* PPLDM_U32;

/** A Boolean value represented using an unsigned 8-bit binary integer
 * where 0x00 means False, and any non-zero value means True*/
typedef OOB_U8 PLDM_BOOL8;

/** A sequential enumeration, starting from 0 as the default,
 * with optional numeric declarator. The number 8 indicates that
 * the enum is encoded using an 8-bit binary number.*/
typedef OOB_U8 PLDM_ENUM8;

/**
 * @brief   The PLDM_UTC_RESOLUTION enumeration defines UTC resolution
 *          defined in DSP0240 1.0.0
 */
enum _PLDM_UTC_RESOLUTION
{
    PLDM_UTC_UNSPECIFIED = 0x0, /**< PLDM UTC resolution unspecified*/
    PLDM_UTC_MINUTE      = 0x1, /**< PLDM UTC resolution in minutes*/
    PLDM_UTC_10_MINUTE   = 0x2, /**< PLDM UTC resolution in 10 minutes*/
    PLDM_UTC_HOUR        = 0x3  /**< PLDM UTC resolution in hour*/
};
/** Definition of PLDM_UTC_RESOLUTION */
typedef PLDM_U8 PLDM_UTC_RESOLUTION;

/**
 * @brief   The PLDM_TIME_RESOLUTION enumeration defines time resolution
 *          defined in DSP0240 1.0.0
 */
enum _PLDM_TIME_RESOLUTION
{
    PLDM_TR_MICROSECOND      = 0x0, /**< PLDM Time resolution in microseconds*/
    PLDM_TR_10_MICROSECOND   = 0x1, /**< PLDM Time resolution in 10 microseconds*/
    PLDM_TR_100_MICROSECOND  = 0x2, /**< PLDM Time resolution in 100 microseconds*/
    PLDM_TR_MILLISECOND      = 0x3, /**< PLDM Time resolution in Milliseconds*/
    PLDM_TR_10_MILLISECOND   = 0x4, /**< PLDM Time resolution in 10 Milliseconds*/
    PLDM_TR_100_MILLISECOND  = 0x5, /**< PLDM Time resolution in 100 Milliseconds*/
    PLDM_TR_SECOND           = 0x6, /**< PLDM Time resolution in seconds*/
    PLDM_TR_10_SECOND        = 0x7, /**< PLDM Time resolution in 10 seconds*/
    PLDM_TR_MINUTE           = 0x8, /**< PLDM Time resolution in Minutes*/
    PLDM_TR_10_MINUTE        = 0x9, /**< PLDM Time resolution in 10 Minutes*/
    PLDM_TR_HOUR             = 0xA, /**< PLDM Time resolution in Hour*/
    PLDM_TR_DAY              = 0xB, /**< PLDM Time resolution in day*/
    PLDM_TR_MONTH            = 0xC, /**< PLDM Time resolution in Month*/
    PLDM_TR_YEAR             = 0xD  /**< PLDM Time resolution in Year*/
};

/** Definition of PLDM_TIME_RESOLUTION */
typedef PLDM_U8 PLDM_TIME_RESOLUTION;

#pragma pack(1)
/**
 * @brief   UUID for PLDM Firmware Update Header
 * @details UUID structure for PLDM firmware update Header.
 */
typedef struct _PLDM_UUID
{
    /** Union of field TimeFormat and 16 byte value. */
    union
    {
        PLDM_U8 UUIDValue[16];               /**< PLDM UUID value as complete 16 byte value */
        struct
        {
            PLDM_U8 TimeLow[4];              /**< PLDM Time Low in Time Format */
            PLDM_U8 TimeMid[2];              /**< PLDM Time Mid in Time Format */
            PLDM_U8 TimeHighAndVersion[2];   /**< PLDM Time High and version in Time Format */
            PLDM_U8 ClockSeqHighAndReserved; /**< PLDM clock seq high and reserved in Time Format */
            PLDM_U8 ClockSeqLow;             /**< PLDM clock seq low in Time Format */
            PLDM_U8 Node[6];                 /**< PLDM node in Time Format */
        } UUIDTimeFormat;
    } u;
} PLDM_UUID, *PTR_PLDM_UUID;

/**
* @brief   PLDM UTC Time
* @details @ref PLDM_UTC_TIME structure for PLDM UTC time
*/
typedef struct _PLDM_UTC_TIME
{
    PLDM_S16                UTCOffset;        /**< PLDM UTC offset in minutes*/
    PLDM_U8                 MicroSecond[3];   /**< PLDM Micro seconds*/
    PLDM_U8                 Seconds;          /**< PLDM Seconds*/
    PLDM_U8                 Minute;           /**< PLDM Minute*/
    PLDM_U8                 Hour;             /**< PLDM Hour*/
    PLDM_U8                 Day;              /**< PLDM Day */
    PLDM_U8                 Month;            /**< PLDM Month*/
    PLDM_U16                Year;             /**< PLDM Year*/
    PLDM_TIME_RESOLUTION    TimeResolution:4; /**< PLDM Time resolution*/
    PLDM_UTC_RESOLUTION     UTCResolution:4;  /**< PLDM UTC resolution*/
} PLDM_UTC_TIME, *PTR_PLDM_UTC_TIME;

#pragma pack()


#endif //_PLDM_TYPES_H
