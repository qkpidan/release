/****************************************************************************
 *                                                                          *
 *  (c) 2019-2023 Broadcom. All Rights Reserved. Broadcom Confidential.     *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.    *
 *                                                                          *
 ****************************************************************************
 *
 *           Name:  oemVpd.c
 *          Title:  OEM VPD APIs
 *     Programmer:  Pavan Uppu
 *  Creation Date:  June 13, 2019
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   ---------------------------------------------------------
 *  02/24/23  GS    DCSG01436129: Modified trace macro in oemVpdRead()
 *  11/18/22  GS    DCSG01364363: Modified oemVpdRead() return value
 *  09/04/19  SAN   PEXSW-1398: Add default VPD data for unsupported cases
 *  06/13/19  PU    PEXSW-538: Initial version.
 *
 *
 * Description
 * ------------
 *  This file contains implementation of the OEM VPD APIs.
 *
 *---------------------------------------------------------------------------
 */

#include "basetype.h"
#include "oemVpd.h"
#include "oemTraceDebug.h"

/**
 * @Name: oemVpdRead()
 *
 * @Description: OEM specific vpd read function.
 *
 * @param Offset      Offset of VPD to start the read
 * @param Size        Size in bytes of the VPD Data to read.
 * @param PtrDest     Pointer to a buffer where the VPD data is copied to.
 *
 * @return #HALI_VPD_STATUS:   The return status for the read request.
 *
 ******************************************************************************/
HALI_VPD_STATUS oemVpdRead( U16 Offset,
                            U16 Size,
                            PU8 PtrDest)
{
    /*********************************************************************
     * In case an OEM has not provided an override for the VPD read function,
     * the default data below is returned. This avoids error messages in
     * LSPCI because it would see only 0's. The default VPD data is minimal
     * to simply return a required identifier string and terminates the VPD.
     ********************************************************************/
    U8 defaultVpd[] = { 0x82, 0x11, 0x00,   // Large resource ID string (80h | 02h = 82h Len=0017B)
                        'B','r','o','a','d','c','o','m',' ','P','E','X','8','9','0','0','0',
                        0x78,    // Small resource END tag (0111 1000b)
                        0x0, 0x0, 0x0, 0x0 // Padding to ensure DW alignment
                      };

    /* OEMs may implement their custom VPD read support here. */

    /* If request falls within the default VPD, return it */
    if ((Offset + Size) <= sizeof(defaultVpd))
    {
        memcpy( PtrDest, &defaultVpd[Offset], Size );
        return HALI_VPD_SUCCESS;
    }

    /* "VPD  : Invalid Size\r\n" */
    OEM_TRACE2_MACRO( HALI_TRACE_SEVERITY_INFO,
                      OEM_TRACE_STR_VPD_INVALID_SIZE,
                      OEM_TRACE_MASK_GENERAL,
                      Offset,
                      Size);
    return HALI_VPD_INVALID_SIZE;
}

/**
 * @Name: oemVpdWrite()
 *
 * @Description: OEM specific VPD write function.
 *
 * @param Offset  Offset of VPD to start the write from
 * @param Size    Size in bytes of the VPD Data to read.
 * @param PtrSrc  Pointer to a buffer containing the VPD Data.
 *
 * @return #HALI_VPD_STATUS:   The return status for the read request.
 *
 ******************************************************************************/
HALI_VPD_STATUS oemVpdWrite( U16 Offset,
                             U16 Size,
                             PU8 PtrSrc)
{
    /* OEMs may implement their custom VPD write support here */

    /* "VPD  : Not Supported on this platform\r\n" */
    OEM_TRACE0_MACRO( HALI_TRACE_SEVERITY_INFO,
                      OEM_TRACE_STR_VPD_NOT_SUPPORTED,
                      OEM_TRACE_MASK_GENERAL);
    return HALI_VPD_NOT_SUPPORTED;
}
