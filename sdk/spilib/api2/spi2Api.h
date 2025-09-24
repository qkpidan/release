/**
 * @file spi2Api.h
 *
 * @brief The user should include this file in order to use the
 *        library.  This file includes all files necessary to
 *        provide the appropriate definitions and prototypes to
 *        use either the C++ or C99 versions of the library.
 *
 * @copyright Copyright 2020 Broadcom. All Rights Reserved.
 *            Broadcom Confidential, The term “Broadcom” refers
 *            to Broadcom Inc. and/or its subsidiaries.
 *
 */
#ifndef _SPI2_API_H
#define _SPI2_API_H


/**
 * @brief define BASETYPE_NO_HW_SWAB_SUPPORT as 1 in the build
 *        to provide custom byte swap function support
 */
#ifndef BASETYPE_NO_HW_SWAB_SUPPORT
#define BASETYPE_NO_HW_SWAB_SUPPORT (0)
#endif

#ifndef EXTERNAL_MPI_TYPES_DEFINED
#define EXTERNAL_MPI_TYPES_DEFINED      (1)
#endif
#ifndef USE_BASETYPE_EXTERNAL_TYPES
#define USE_BASETYPE_EXTERNAL_TYPES     (1)
#endif
#define SPI_FLASH_QUAD_MODE_SUPPORT     (1)

#ifndef SPI_LIB_TYPE1
#define SPI_LIB_TYPE1                   (1)
#endif
#ifndef SPI_LIB_TYPE2
#define SPI_LIB_TYPE2                   (2)
#endif
/* NOTE: Purposely using a number here to avoid compiler errors when SPI_LIB_TYPE is passed in
         DO NOT eliminate SPI_LIB_TYPE.  Either include spiiApi.h or spi2Api.h to define it
   NOTE2: Using the number here to avoid incompatible redefinitions when used externally */
#define SPI_LIB_TYPE 2
#if SPI_LIB_TYPE != SPI_LIB_TYPE2
#error wrong SPI_LIB_TYPE
#endif

#ifdef USE_SPI_BASETYPE_H
#include "spiBaseType.h"    /* Basic data types (e.g., U32) */
#endif

typedef U32 SPI_CRIT_SEC_CONTEXT;

#include "spi2Defs.h"    /* SPII structure definition */
#include "spi2Protos.h"

#endif /* _SPI2_API_H */






