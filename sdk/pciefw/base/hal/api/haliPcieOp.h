/***************************************************************************
 *                                                                         *
 *  (c) 2015-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  halPcieOp.h
 *          Title:  Header for PCIe operations API (ie Config & I/O read/write)
 *  Creation Date:  15 May 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -----------------------------------------------------
 *  03/28/19  SAN  PEXSW-674: Rename file & add I/O port read/write API
 *  04/19/16  BP   SCGCQ01051249: Cleaned up Doxygen tags.
 *  08/06/15  JTC  SCGCQ00894686: Added DstPort field to direct the transaction port
 *  07/24/15  JTC  SCGCQ00892731: Add field for different PCIe Config Types
 *  05/15/15  JTC  SCGCQ00860725: Initial version for Tiger
 *
 * Description
 * ------------
 *  This file contains the API for PCIe operations on external devices.
 *
 *-------------------------------------------------------------------------
 */

#ifndef PCIE_OP_API_H_INC
#define PCIE_OP_API_H_INC

/** @addtogroup haliPcieOp PCIe Operations API
 *  @{ */

/** An enumeration for the PCIe Configuration Types */
typedef enum
{
    HALI_PCIE_CONFIG_TYPE_0 = 0,    /**< Configuration Type 0 */
    HALI_PCIE_CONFIG_TYPE_1,        /**< Configuration Type 1 */
    HALI_PCIE_CONFIG_TYPE_MAX       /**< Maximum number of Configuration Types */
} HALI_PCIE_CONFIG_TYPE;


/**
 * @Name haliPCIeConfigWrite8
 *
 * @Description This function is used to write a 8-bit value to an offset from
 *              the PCIe Configuration Space for a downstream PCIe device
 *              connected to the SED.
 *
 * @param DstPort The destination port to send the transaction out on
 * @param Type The Configuration Type transaction to use.
 * @param BDF The Bus/Device/Function (ID routing format) identifying the device
 *            to write the configuration space to.
 * @param Offset The register offset to access in bytes, and its alignment must
 *               match the access size.
 * @param Value The value to write into the selected offset
 *
 * @return #HALI_PCIE_STATUS_SUCCESS on success or a #HALI_PCIE_STATUS error code otherwise
 *
 */
HALI_PCIE_STATUS haliPCIeConfigWrite8(const U8 DstPort, const HALI_PCIE_CONFIG_TYPE Type,
                                      const U16 BDF, const U32 Offset, const U8 Value);


/**
 * @Name haliPCIeConfigWrite16
 *
 * @Description This function is used to write a 16-bit value to an offset from
 *              the PCIe Configuration Space for a downstream PCIe device
 *              connected to the SED.
 *
 * @param DstPort The destination port to send the transaction out on
 * @param Type The Configuration Type transaction to use.
 * @param BDF The Bus/Device/Function (ID routing format) identifying the device
 *            to write the configuration space to.
 * @param Offset The register offset to access in bytes, and its alignment must
 *               match the access size.
 * @param Value The value to write into the selected offset
 *
 * @return #HALI_PCIE_STATUS_SUCCESS on success or a #HALI_PCIE_STATUS error code otherwise
 *
 */
HALI_PCIE_STATUS haliPCIeConfigWrite16(const U8 DstPort, const HALI_PCIE_CONFIG_TYPE Type,
                                       const U16 BDF, const U32 Offset, const U16 Value);


/**
 * @Name haliPCIeConfigWrite32
 *
 * @Description This function is used to write a 32-bit value to an offset from
 *              the PCIe Configuration Space for a downstream PCIe device
 *              connected to the SED.
 *
 * @param DstPort The destination port to send the transaction out on
 * @param Type The Configuration Type transaction to use.
 * @param BDF The Bus/Device/Function (ID routing format) identifying the device
 *            to write the configuration space to.
 * @param Offset The register offset to access in bytes, and its alignment must
 *               match the access size.
 * @param Value The value to write into the selected offset
 *
 * @return #HALI_PCIE_STATUS_SUCCESS on success or a #HALI_PCIE_STATUS error code otherwise
 *
 */
HALI_PCIE_STATUS haliPCIeConfigWrite32(const U8 DstPort, const HALI_PCIE_CONFIG_TYPE Type,
                                       const U16 BDF, const U32 Offset, const U32 Value);


/**
 * @Name haliPCIeConfigRead8
 *
 * @Description This function is used to read a 8-bit value from an offset from
 *              the PCIe Configuration Space for a downstream PCIe device
 *              connected to the SED.
 *
 * @param DstPort The destination port to send the transaction out on
 * @param Type The Configuration Type transaction to use.
 * @param BDF The Bus/Device/Function (ID routing format) identifying the device
 *            to read the configuration space from.
 * @param Offset The register offset to access in bytes, and its alignment must
 *               match the access size.
 * @param PtrValue Pointer to store the read value.  This must not be NULL.
 *
 * @return #HALI_PCIE_STATUS_SUCCESS on success or a #HALI_PCIE_STATUS error code otherwise
 *
 */
HALI_PCIE_STATUS haliPCIeConfigRead8(const U8 DstPort, const HALI_PCIE_CONFIG_TYPE Type,
                                     const U16 BDF, const U32 Offset, PU8 PtrValue);


/**
 * @Name haliPCIeConfigRead16
 *
 * @Description This function is used to read a 16-bit value from an offset from
 *              the PCIe Configuration Space for a downstream PCIe device
 *              connected to the SED.
 *
 * @param DstPort The destination port to send the transaction out on
 * @param Type The Configuration Type transaction to use.
 * @param BDF The Bus/Device/Function (ID routing format) identifying the device
 *            to read the configuration space from.
 * @param Offset The register offset to access in bytes, and its alignment must
 *               match the access size.
 * @param PtrValue Pointer to store the read value.  This must not be NULL.
 *
 * @return #HALI_PCIE_STATUS_SUCCESS on success or a #HALI_PCIE_STATUS error code otherwise
 *
 */
HALI_PCIE_STATUS haliPCIeConfigRead16(const U8 DstPort, const HALI_PCIE_CONFIG_TYPE Type,
                                      const U16 BDF, const U32 Offset, PU16 PtrValue);


/**
 * @Name haliPCIeConfigRead32
 *
 * @Description This function is used to read a 32-bit value from an offset from
 *              the PCIe Configuration Space for a downstream PCIe device
 *              connected to the SED.
 *
 * @param DstPort The destination port to send the transaction out on
 * @param Type The Configuration Type transaction to use.
 * @param BDF The Bus/Device/Function (ID routing format) identifying the device
 *            to read the configuration space from.
 * @param Offset The register offset to access in bytes, and its alignment must
 *               match the access size.
 * @param PtrValue Pointer to store the read value.  This must not be NULL.
 *
 * @return #HALI_PCIE_STATUS_SUCCESS on success or a #HALI_PCIE_STATUS error code otherwise
 *
 */
HALI_PCIE_STATUS haliPCIeConfigRead32(const U8 DstPort, const HALI_PCIE_CONFIG_TYPE Type,
                                      const U16 BDF, const U32 Offset, PU32 PtrValue);


/**
 * @Name haliPCIeIoPortRead
 *
 * @Description Performs an I/O port read from the specified address & under
 *              the specified port.
 *
 * @param DstPort    - The destination port to send the transaction out on
 * @param IoAddress  - 32-bit I/O port address. Must be aligned to access size
 * @param AccessSize - The transaction size (must be 1B, 2B, or 4B)
 * @param PtrValue   - Pointer to store the read value. Must not be NULL.
 *                     The storage accessed will be limited by the access size.
 *
 * @return #HALI_PCIE_STATUS_SUCCESS on success or a #HALI_PCIE_STATUS error code otherwise
 *
 */
HALI_PCIE_STATUS haliPCIeIoPortRead(const U8 DstPort, const U32 IoAddress,
                                    const U8 AccessSize, void *PtrValue);


/**
 * @Name haliPCIeIoPortWrite
 *
 * @Description Performs an I/O port write to the specified address & under
 *              the specified port.
 *
 * @param DstPort    - The destination port to send the transaction out on
 * @param IoAddress  - 32-bit I/O port address. Must be aligned to access size
 * @param AccessSize - The transaction size (must be 1B, 2B, or 4B)
 * @param Value      - Value to write. The storage accessed will be limited by
 *                     the access size.
 *
 * @return #HALI_PCIE_STATUS_SUCCESS on success or a #HALI_PCIE_STATUS error code otherwise
 *
 */
HALI_PCIE_STATUS haliPCIeIoPortWrite(const U8 DstPort, const U32 IoAddress,
                                     const U8 AccessSize, U32 Value);



/** @} */


#endif /* PCIE_OP_API_H_INC */
