/**
 * @file mctpiApi.h
 *
 * @brief Mctp APIs
 *
 * @details This file contains lists of Mctp API files that are
 *          exposed to other layers.
 *
 * @copyright (c) 2019-2023 Broadcom. All Rights Reserved. Broadcom
 *            Confidential. The term "Broadcom" refers to Broadcom Inc. and/or
 *            its subsidiaries.
 */

#ifndef MCTP_API_H
#define MCTP_API_H

#define F_OOB_LIB_I2C_SUPPORT 1

/* The list of included header files.*/
#include "mctpiTypes.h"
#include "mctpiDefs.h"
#include "mctpiFault.h"
#include "mctpUtilsiApi.h"
#include "mctpPcieiSpec.h"
#include "mctpiSpec.h"
#include "mctpiAppApi.h"
#ifdef F_OOB_LIB_I2C_SUPPORT
#include "mctpI2ciSpec.h"
#endif
#if F_OOB_LIB_I3C_SUPPORT
#include "mctpI3ciSpec.h"
#endif
#include "mctpiTransportBinding.h"
#ifdef F_OOB_LIB_I2C_SUPPORT
#include "mctpI2ciFwApi.h"
#endif
#if F_OOB_LIB_I3C_SUPPORT
#include "mctpI3ciFwApi.h"
#endif
#include "mctpiFwApi.h"
#include "mctpPcieiFwApi.h"
#endif //MCTP_API_H

