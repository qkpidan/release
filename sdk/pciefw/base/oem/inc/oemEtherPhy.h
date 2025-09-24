/***************************************************************************
 *                                                                         *
 *  (c) 2008-2018 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  oemEtherPhy.h
 *          Title:  Hardware Ethernet PHY access functions.
 *     Programmer:  Mahesh Burse
 *  Creation Date:  Oct 03, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  07/17/17  DJG   SCGCQ01310363: Add support for BCM54216E.
 *  06/07/17  DJG   Initial version for Atlas, seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the hardware Ethernet PHY access functions,
 *  for PHY control and status monitoring.
 *
 *-------------------------------------------------------------------------
 */

#if !defined _OEM_ETHER_PHY_H
#define _OEM_ETHER_PHY_H

/* MII register address 2 is the phy vendor ID, used to select the API set */
#define OEM_ETHER_PHY_ID1                       (2)

/* Broadcom Phy Identifier 1 value (register 1) */
#define OEM_BCM_ETHER_PHY_IDENT1_VALUE          (0x600d)

/* Marvell Phy Identifier 1 value (register 1) */
#define OEM_MRV_ETHER_PHY_IDENT1_VALUE          (0x0141)

/**
 *
 * @Name: oemEtherPhyReset()
 *
 * @Description: Reset the Ethernet PHY device.
 *
 * @retval #HALI_TCPIP_STATUS_ERROR   - Ethernet PHY reset failed.
 *         #HALI_TCPIP_STATUS_SUCCESS - Ethernet PHY reset successful.
 *
 * @note
 *     This API must be called from thread context.
 *****************************************************************************/
HALI_TCPIP_STATUS oemEtherPhyReset( void );


/**
 *
 * @Name: oemEtherPhySleepEnable()
 *
 * @Description: Enable PHY device sleep mode.
 *               For 88E1118R Phy, phy is configured to enter in to
 *               ENERGY DETECT MODE1.In this mode, after link loss, the phy
 *               monitors receiving energy and attempts autonegotiation for
 *               5 sec if it detects energy.
 *               If auto negotiation fails, it again goes energy monitoring
 *               the link.
 *
 * @retval #HALI_TCPIP_STATUS_ERROR   - Sleep mode enable failed.
 *         #HALI_TCPIP_STATUS_SUCCESS - Sleep mode enabled.
 *
 * @note
 *     This API must be called from thread context.
 *****************************************************************************/
HALI_TCPIP_STATUS oemEtherPhySleepEnable( void );


/**
 *
 * @Name: oemEtherPhySetMode()
 *
 * @Description: This function configures the duplex and speed setting for
 *      Ethernet either to specified setting or enables Auto-negotiation and
 *      configures duplex and speed setting as per Auto-negotiation result.
 *
 * @param Mode: Ethernet duplex type and speed selection.
 *
 * @retval #HALI_TCPIP_STATUS_ERROR   - Ethernet PHY mode set failed.
 * @retval #HALI_TCPIP_STATUS_SUCCESS - Ethernet PHY mode set successful.
 *
 * @note
 *     1. This API must be called from thread context.
 *     2. New speed and duplex settings  (including
 *        autonegotiation if enabled ) will take effect
 *        only after the phy reset following to the
 *        speed setting performed by this API.
 *     3. Auto negotiation is mandatory as per IEEE
 *        for proper operation in 1000BASE-T mode.
 *        Thus in 1000BASE-T, auto negotiation shall
 *        happen.In this case, duplex capability will be advertised
 *        based on input mode to the function.
 *****************************************************************************/
HALI_TCPIP_STATUS oemEtherPhySetMode( HALI_ETHER_PHY_MODE Mode );


/**
 *
 * @Name: oemEtherPhyGetLinkStatus()
 *
 * @Description: Returns the current speed, duplex and link state of the
 *               Ethernet PHY device.
 *
 * @param PtrLinkStatus: Pointer to a structure to return link status.
 *
 * @retval #HALI_TCPIP_STATUS_ERROR   - Ethernet PHY get status failed.
 *         #HALI_TCPIP_STATUS_SUCCESS - Ethernet PHY get status successful.
 *
 * @note
 *     This API must be called from thread context.
 *****************************************************************************/
HALI_TCPIP_STATUS oemEtherPhyGetLinkStatus( PTR_HALI_ETHER_PHY_LINK_INFO
                                            PtrLinkStatus );

#endif  // !defined _OEM_ETHER_PHY_H

