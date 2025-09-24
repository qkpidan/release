/**
 * @file oobUtilsiTypes.h
 *
 * @brief   OOB data types definitions that are used by all OOB Modules.
 *
 * @details This file contains various definitions for data types that are used in
 *          OOB  Library (including OOB message fields and data structure definitions).
 *
 * @copyright Copyright 2019-2020 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _OOB_UTILS_TYPES_H
#define _OOB_UTILS_TYPES_H

/* Definition of NULL*/
#ifndef NULL
#ifdef __cplusplus
#define OOB_NULL 0 /**< Definition of NULL*/
#else
#define OOB_NULL ((void *)0) /**< Definition of NULL*/
#endif // cplusplus
#endif // NULL

/* Definition of OOB_INLINE */
#if defined( __GNUC__ )
#define OOB_INLINE static __inline__ /**< Definition of OOB_INLINE */
#elif defined( __cplusplus )
#define OOB_INLINE static inline /**< Definition of OOB_INLINE */
#else
#define OOB_INLINE __inline      /**< Definition of OOB_INLINE */
#endif

/** Boolean value for TRUE  */
#define OOB_TRUE   1
/** Boolean value for FALSE */
#define OOB_FALSE  0

/** Unsigned 8-bit binary integer */
typedef unsigned char OOB_U8;
/** Signed 8-bit binary integer */
typedef signed char OOB_S8;
/** pointer to unsigned 8-bit binary integer */
typedef unsigned char* POOB_U8;


/** Unsigned 16-bit binary integer */
typedef unsigned short OOB_U16;
/** Signed 16-bit binary integer*/
typedef signed short OOB_S16;
/** pointer to unsigned 16-bit binary integer */
typedef unsigned short* POOB_U16;

/** Unsigned 32-bit binary integer*/
typedef unsigned int OOB_U32;
/** Signed 32-bit binary integer*/
typedef signed int OOB_S32;
/** pointer to unsigned 32-bit binary integer */
typedef unsigned int* POOB_U32;

/** Unsigned 40-bit binary integer*/
/* @todo Define as and when it is required*/

/** Unsigned 64-bit binary integer*/
typedef unsigned long long OOB_U64;

/** Signed 64-bit binary integer*/
typedef signed long long OOB_S64;
/** pointer to unsigned 64-bit binary integer*/
typedef unsigned long long* POOB_U64;

/** A Boolean value represented using an unsigned 8-bit binary integer
 * where 0x00 means False, and any non-zero value means True*/
typedef unsigned char OOB_BOOL8;

/** A sequential enumeration, starting from 0 as the default,
 * with optional numeric declarator. The number 8 indicates that
 * the enum is encoded using an 8-bit binary number.*/
typedef unsigned char OOB_ENUM8;

#endif //_OOB_UTILS_TYPES_H
