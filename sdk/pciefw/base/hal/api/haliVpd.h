/****************************************************************************
 *                                                                          *
 *  (c) 2019 Broadcom. All Rights Reserved. Broadcom Confidential.          *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.    *
 *                                                                          *
 ****************************************************************************
 *
 *           Name:  haliVpd.h
 *          Title:  HAL VPD APIs.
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
 *  This is the SDK header file for HAL VPD APIs.
 *
 *---------------------------------------------------------------------------
 */

#if !defined HALIVPD_H
#define HALIVPD_H


/** @addtogroup haliVpd SDK VPD APIs
 *  @{
 *  Provides APIs to access VPD data from NV Devices
 */


/*
 * =============================================================================
 * ENUMERATIONS
 * =============================================================================
 */

/** The return status defintions for most haliVpd() functions */
typedef enum _HALI_VPD_STATUS
{
    HALI_VPD_SUCCESS     = (0x00),  /**< Operation successful.*/
    HALI_VPD_MEDIA_ERROR,           /**< Media error.*/
    HALI_VPD_INIT_NOT_DONE,         /**< Not initialized.*/
    HALI_VPD_BAD_PTR,               /**< Bad pointer.*/
    HALI_VPD_OVERFLOW,              /**< Overflow occurred.*/
    HALI_VPD_INVALID_SIZE,          /**< Invalid VPD Size.*/
    HALI_VPD_NOT_SUPPORTED          /**< VPD Not Supported.*/
} HALI_VPD_STATUS;


/*
 * =============================================================================
 * API PROTOTYPES
 * =============================================================================
 */


/**
 * @Name: haliVpdRead()
 *
 * @Description: Read the VPD data from a Non-Volatile Device.
 *
 * @param Offset      Offset of VPD to start the read
 * @param Size        Size in bytes of the VPD Data to read.
 * @param PtrDest     Destination address where the VPD data is read into.
 *
 * @return #HALI_VPD_STATUS:   The return status for the read request.
 *
 *
 ******************************************************************************/
HALI_VPD_STATUS haliVpdRead( U16 Offset,
                             U16 Size,
                             void *PtrDest);

/**
 * @Name: haliVpdWrite()
 *
 * @Description: Write the VPD data to a Non-Volatile Device.
 *
 * @param Offset         Offset of VPD to start the write
 * @param Size           Size in bytes of the VPD Data to be written.
 * @param PtrSrc         Source address where the VPD data is copied from.
 *
 * @return #HALI_VPD_STATUS:   The return status for the read request.
 *
 *
 ******************************************************************************/
HALI_VPD_STATUS haliVpdWrite( U16 Offset,
                              U16 Size,
                              void *PtrSrc);

/** @} */


#endif /* !defined HALIVPD_H */


