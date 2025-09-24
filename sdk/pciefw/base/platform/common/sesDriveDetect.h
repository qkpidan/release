/***************************************************************************
 *                                                                         *
 *  (c) 2009-2018 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesDriveDetect.h
 *          Title:  SES Low Level driver routines for Drive Detection
 *     Programmer:  Vidyadhar Pinglikar
 *  Creation Date:  May 06, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  12/10/18  VP    PEXSW-602: Added PCIe link-based drive detection mode
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the structures and function prototypes for LSI expander
 *  eval board implementation of low level driver routines to perform
 *  Drive Detection
 *
 *-------------------------------------------------------------------------
 */
#ifndef _SES_LLD_DRIVE_DETECT_H
#define _SES_LLD_DRIVE_DETECT_H


#define SES_CONFIG_DRIVE_DETECT_CONFIG 0xEE0C

#define SES_SGPIO_BIT_ORDER_PHYNUMBER_MASK 0x3F
typedef enum _SES_DRIVE_DETECT_MODE
{
    SES_PHY_STATUS_DETECT       = 1,
    SES_SGPIO_DETECT            = 2,
    SES_GPIO_DETECT             = 3,
    SES_PCIE_INBAND_LINK_DETECT = 4
} SES_DRIVE_DETECT_MODE, *PTR_SES_DRIVE_DETECT_MODE;

/**
 *  ------------------- Structure definition block -------------------------
 */

typedef struct _SES_DRIVE_DETECT_CONFIG
{
    U8 DriveDetectMode;
    U8 Reserved1;
    U8 DriveDetectActiveValue;
    U8 Reserved2;

} SES_DRIVE_DETECT_CONFIG, *PTR_SES_DRIVE_DETECT_CONFIG;


typedef struct _SES_CONFIG_PAGE_DRIVE_DETECT_CONFIG
{
    SES_DRIVE_DETECT_CONFIG DriveDetectConfig;

} SES_CONFIG_PAGE_DRIVE_DETECT_CONFIG,
  *PTR_SES_CONFIG_PAGE_DRIVE_DETECT_CONFIG;

/**
 * @Name: sesDetectDrive()
 * @Description: For a given phy number This function is used to
 *               detect if the drive is present on this phy using one
 *               of the three detection techniques. SGPIO,GPIO and Phy
 *               Status are three methods used for detection.
 *
 * @param PhyNumber - Phynumber for which drive detection is to be done.
 * @param DriveIndex - Element Index for the drive for the element object.
 *
 * @retval TRUE  - Drive detected.
 * @retval FALSE - Drive not detected.
 *
 ***************************************************************************/
BOOL sesDetectDrive( U32 PhyNumber, U8 DriveIndex );


/**
 * @Name: sesDetectGetConfigParam()
 *
 * @Description: This  API  reads  configuration parameters from Drive-Detection
 *               Config Page and initializes the Drive-Detection functionality.
 *
 *
 * @retval #TRUE  Config page for Drive-Detection read successfully.
 * @retval #FALSE Config page for Drive-Detection not read successfully.
 *
 *
 ***************************************************************************/
BOOL sesDetectGetConfigParam( void );


/**
 * @Name: sesSgpioDetectDrive()
 *
 * @Description: This  API  is  used to detect if a drive is present on this phy
 *               using  SGPIO mechanism. It reads the SGPIO receive registers to
 *               detect presence of drive.
 *
 * @param DriveIndex Slot number for the drive.
 *
 * @retval #TRUE  Drive detected.
 * @retval #FALSE Drive not detected.
 *
 ***************************************************************************/
BOOL sesSgpioDetectDrive( U8 DriveIndex );


/**
 * @Name: sesGpioDetectDrive()
 *
 * @Description: This  API  is  used to detect if a drive is present on this phy
 *               using  GPIO mechanism. For a given phy number we read the input
 *               status of the GPIO line to detect presence of drive.
 *
 * @param PhyNumber Phy on which drive detection is to be done.
 *
 * @retval #TRUE  Drive detected.
 * @retval #FALSE Drive not detected.
 *
 *
 ***************************************************************************/
BOOL sesGpioDetectDrive( U32 PhyNumber );


/**
 * @Name: sesPhyStatusDetectDrive()
 * @Description: For a given phy number This function is used to
 *               detect if the drive is present on this phy using phy
 *               status check
 *
 * @param PhyNumber - Phynumber for which drive detection is to be done.
 *
 * @retval TRUE  - Drive detected.
 * @retval FALSE - Drive not detected.
 *
 ***************************************************************************/
BOOL sesPhyStatusDetectDrive( U32 PhyNumber );

/**
 * @Name:    sesPcieInBandDetectDrive()
 * @Description: This function is used for drive presence detection on
 *               a given phy using PCIe link status check.
 *
 * @param dsPortNum - PCIe switch port number to probe for drive presence detect
 *
 * @retval TRUE  - Drive detected.
 * @retval FALSE - Drive not detected.
 *
 ***************************************************************************/
BOOL sesPcieInBandDetectDrive( U32 DsPortNumber );

/**
 * @Name: sesSgpioDetectCheckSlotPhyMapping()
 *
 * @Description: This function is used to check the consistency between
 *  bit order register entries and array device index numbers.
 *  Element index number and its respective phy number both should be consistent for
 *  bit order select register and array device objcet info.
 *
 * @param DriveIndex - Element Index for the element object.
 * @param PhyNumber - Phy Number for the element object.
 *
 * @retval TRUE - Consistency exists, Success
 * @retval FALSE - Consistency Doesnot exists, Fail
 *
 */
BOOL sesSgpioDetectCheckSlotPhyMapping( U8 DriveIndex, U8 PhyNumber );

#endif
