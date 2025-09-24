/****************************************************************************
 *                                                                          *
 *  (c) 2019 Broadcom. All Rights Reserved. Broadcom Confidential.          *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.    *
 *                                                                          *
 ****************************************************************************
 *
 *           Name:  oemVpd.h
 *          Title:  OEM VPD APIs.
 *     Programmer:  Pavan Uppu
 *  Creation Date:  June 13, 2019
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   ---------------------------------------------------------
 *  06/13/19  PU    PEXSW-538: Initial version.
 *
 *
 * Description
 * ------------
 *  This is the SDK header file for OEM VPD APIs.
 *
 *---------------------------------------------------------------------------
 */

#if !defined OEMVPD_H
#define OEMVPD_H

#include "haliApi.h"

/** @addtogroup OEM SDK VPD APIs
 *  @{
 *  Provides OEM specific APIs to access VPD data from NV Devices
 */


/*
 * =============================================================================
 * ENUMERATIONS
 * =============================================================================
 */

/*
 * =============================================================================
 * API PROTOTYPES
 * =============================================================================
 */


/**
 * @Name: oemVpdRead()
 *
 * @Description: OEM Specific read function for VPD data.
 *
 * @param Offset  Offset of VPD to start the read
 * @param Size    Size in bytes of the VPD Data to read.
 * @param PtrDest Pointer to a buffer where the VPD data is copied to.
 *
 * @return #HALI_VPD_STATUS:   The return status for the read request.
 *
 *
 ******************************************************************************/
HALI_VPD_STATUS oemVpdRead( U16 Offset,
                            U16 Size,
                            PU8 PtrDest );

/**
 * @Name: oemVpdWrite()
 *
 * @Description: OEM specific vpd write function. VPD data is assumed to
 *               be starting at offset 0.
 *
 * @param Offset  Offset of VPD to start the write
 * @param Size    Size in bytes of the VPD Data to read. Restricting to 256 Bytes
 * @param PtrSrc  Pointer to a Buffer containing the VPD data to be written.
 *
 * @return #HALI_VPD_STATUS:   The return status for the read request.
 *
 *
 ******************************************************************************/
HALI_VPD_STATUS oemVpdWrite( U16 Offset,
                             U16 Size,
                             PU8 PtrSrc );


/** @} */


#endif /* !defined HALIVPD_H */


