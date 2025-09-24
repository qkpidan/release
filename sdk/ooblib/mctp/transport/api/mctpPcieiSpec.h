/**
 * @file mctpPcieiSpec.h
 *
 * @brief Interface definitions that are in Pcie vdm Transport Binding Specification
 *
 * @details This file contains various definitions used in PCIe Transport Binding Layer.
 *          These definitions are used to describe data structures,
 *          enumerations that are defined in PCIe vdm Transport Binding Specification.
 *
 * @copyright Copyright 2019-2020 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _MCTP_PCIE_SPEC_H
#define _MCTP_PCIE_SPEC_H

#pragma pack(1)

/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */

/**
* @defgroup mctpPcieSpec Definitions as per PCIe VDM Transport Binding Specification
* @brief These definitions are used in PCIe VDM Binding Layer.These definitions are
*        used to describe data structures,enumerations that are defined in PCIe VDM
*        Transport Binding Specification (DSP0238_1.1.0).
* @{
**/

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */
#define MCTP_PCIE_FORMAT         (0x03)  /**< 4 32-bit word header (PCIe 2.1 and beyond) */
#define MCTP_PCIE_TRAFFICCLASS   (0x00)  /**< Traffic class of 0 */
#define MCTP_PCIE_ATTRIBUTES_1   (0x01)  /**< Can be 0x00 as well */
#define MCTP_PCIE_ATTRIBUTES_0   (0x00)  /**< Can be 0x01 as well */
#define MCTP_PCIE_ERRORPRESENT   (0x00)  /**< No error present */
#define MCTP_PCIE_TLPDIGEST      (0x00)  /**< No TLP Digest */
#define MCTP_PCIE_MSGCODE        (0x7F)  /**< Using Type 1 VDM */
#define MCTP_PCIE_MCTPVDMCODE    (0x00)  /**< Indicating using MCTP VDM, and not other DMTF VDMs */
#define MCTP_PCIE_VENDORID       (0x1AB4)/**< Vendor ID that indicates it is a DMTF VDM */


#define MCTP_PCIE_TYPE_ROUTE_MASK                        (0x07)  /**< Mctp Pcie routing mask.*/
#define MCTP_PCIE_TYPE_ROUTE_TO_ROOT_COMPLEX             (0x00)  /**< Mctp Pcie routing type root complex.*/
#define MCTP_PCIE_TYPE_ROUTE_BY_ID                       (0x02)  /**< Mctp Pcie routing using Id.*/
#define MCTP_PCIE_TYPE_ROUTE_BCAST_FROM_ROOT_COMPLEX     (0x03)  /**< Mctp Pcie routing type broadcast from root complex */
#define MCTP_PCIE_TYPE_MSG_MASK                          (0x18)  /**< Mctp Pcie Msg mask */
#define MCTP_PCIE_TYPE_MSG_REQUEST                       (0x10)  /**< Mctp pcie msg requst flag */

 /*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */

#pragma pack(1)
/**
 * @brief MCTP_PCIE_PHY_MEDIUM_HDR defines MCTP PCI-VDM Specific Header
 */
typedef struct _MCTP_PCIE_PHY_MEDIUM_HDR
{
    union
    {
        struct
        {
            MCTP_U32 Type            : 5;  /**< PCIe Routing and TLP type */
            MCTP_U32 Format          : 2;  /**< Header size and data indication */
            MCTP_U32 Reserved7in00   : 1;  /**< bit 7 in byte 00 Reserved in MCTP */

            MCTP_U32 Reserved0to3in01: 4;  /**< bit 0 to 3 in byte 01 Reserved in MCTP */
            MCTP_U32 TrafficClass    : 3;  /**< Traffic Class of the TLP */
            MCTP_U32 Reserved7in01   : 1;  /**< bit 7 in byte 01 Reserved in MCTP */

            MCTP_U32 Length8to9      : 2;  /**< bit 8 and 9 of Length field */
            MCTP_U32 Reserved4to5in02: 2;  /**< bit 4 to 5 Reserved in MCTP */
            MCTP_U32 Attributes      : 2;  /**< Ordering and coherency attributes */
            MCTP_U32 ErrorPresent    : 1;  /**< Whether an error is present in the TLP */
            MCTP_U32 TLPDigest       : 1;  /**< Whether to use TLP Digest */

            MCTP_U32 Length0to7      : 8;  /**< bit 0 to 7 of Length field */
            /* 32-bit boundary */
            MCTP_U32 PCIRequestorID  :16;  /**< BDF of the requesting PCIe device */
            MCTP_U32 MCTPVDMCode     : 4;  /**< Code to differentiate between different PCIe VDM formats developed by DMTF */
            MCTP_U32 PadLen          : 2;  /**< Number of padding bytes appended to data segment */
            MCTP_U32 Reserved6to7in06: 2;  /**< bit 6 to 7 in byte 06 Reserved in MCTP */
            MCTP_U32 MsgCode         : 8;  /**< PCIe Message Code indicating message type, such as a Power Management message */
            /* 32-bit boundary */
            MCTP_U32 PciTargetID     :16;  /**< BDF of the PCIe device to deliver request to */
            MCTP_U32 VendorID        :16;  /**< PCIe VendorID indicating the PCIe VDM format */
        } Bits;
        MCTP_U32 Word[3];                       /**< 32 bit reference*/
    } u;                                   /**< Base Union.*/
} MCTP_PCIE_PHY_MEDIUM_HDR, *PTR_MCTP_PCIE_PHY_MEDIUM_HDR;

#pragma pack()

/** @} mctpPcieSpec*/

#endif //_MCTP_PCIE_SPEC_H
