/**
 * @file mctpiTypes.h
 *
 * @brief Mctp data types definitions that are used by all MCTP Modules.
 *
 * @details This file contains various definitions for data types that are used in
 *          Mctp module.
 *
 * @copyright Copyright 2019-2020 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _MCTP_TYPES_H
#define _MCTP_TYPES_H

/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */
/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

/* Definition of NULL*/
#ifndef MCTP_NULL
#define MCTP_NULL OOB_NULL /**< Definition of NULL*/
#endif
/* Definition of MCTP_INLINE */
#ifndef MCTP_INLINE
#define MCTP_INLINE OOB_INLINE /**< Definition of MCTP_INLINE */
#endif

/** Boolean value for TRUE  */
#define MCTP_TRUE   1
/** Boolean value for FALSE */
#define MCTP_FALSE  0


/*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */

/** Unsigned 8-bit binary integer */
typedef OOB_U8 MCTP_U8;

/** Unsigned 16-bit binary integer */
typedef OOB_U16 MCTP_U16;

/** Unsigned 32-bit binary integer*/
typedef OOB_U32 MCTP_U32;

/** Unsigned 64-bit binary integer*/
typedef OOB_U64 MCTP_U64;

/** Signed 8-bit binary integer */
typedef OOB_S8 MCTP_S8;

/** Signed 16-bit binary integer*/
typedef OOB_S16 MCTP_S16;

/** Signed 32-bit binary integer*/
typedef OOB_S32 MCTP_S32;

/** Signed 64-bit binary integer*/
typedef OOB_S64 MCTP_S64;

/** pointer to unsigned 8-bit binary integer */
typedef POOB_U8 PMCTP_U8;

/** pointer to unsigned 16-bit binary integer */
typedef POOB_U16 PMCTP_U16;

/** pointer to unsigned 32-bit binary integer */
typedef POOB_U32 PMCTP_U32;

/** A Boolean value represented using an unsigned 8-bit binary integer
 * where 0x00 means False, and any non-zero value means True*/
typedef OOB_BOOL8 MCTP_BOOL8;


#endif //_MCTP_TYPES_H
