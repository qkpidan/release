/***************************************************************************
 *                                                                         *
 *  (c) 2009-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesDriveDetect.c
 *          Title:  SES low level driver for Drive Detection.
 *     Programmer:  Vidyadhar Pinglikar
 *  Creation Date:  May 06, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  12/28/23  SS    DCSG01611373: Update pmgiQueryDsIoDeviceList parameters
 *  02/02/23  SYI   DCSG01417187: CSET DCSG01411379: Modify sesPcieInBandDetectDrive
 *                                to handle connection to external switch and query all GID
 *  12/01/21  SR    DCSG01086095: Remove BP module specific conditional compilation
 *  09/22/21  SR    DCSG00952830: Call pmgiBswQueryDsPort to detect a drive presence
 *                                in BSW mode
 *  03/25/20  SR    DCSG00086595: The Atlas SDK backplane library is always
 *                  enabled even when the platform disables it
 *  02/16/19  VP    PEXSW-931: Filter presence status reporting for SES ADE
 *                  to storage-device class endpoints only.
 *  01/24/19  SRD   PEXSW-508: Added functionality for array element presence
 *                  detection based on PRSNT pin signal.
 *  12/10/18  VP    PEXSW-602: Added drive detection logic based on PCIe link
 *                  up status
 *  04/11/17  JM    SCGCQ01204599: Changed SGPIO Port naming for SGPIO I/F to
 *                  SGPIO Initiator.
 *  05/06/16  BP    SCGCQ01081915: Updated GPIO function calls.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the functions to perform drive detection
 *  for a given Phy Number. It uses the configuration page data to decide the
 *  detection techniques and the essential user input for the selected
 *  detection echnique.
 *
 *-------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "pmgApi.h"
#include "sesDriveDetect.h"
/*
 * SES Log Handling
 */
#include "sesLogging.h"
#include "backplaneApi.h"

/* Global Data structure to store the Drive detec config.
 * This structure info will be used by Gpio Detection method
 */
SES_DRIVE_DETECT_CONFIG gDriveDetectConfig;


/**
 * @Name: sesDriveDetectInit()
 *
 * @Description: This  API  reads  configuration parameters from Drive-Detection
 *               Config Page and initializes the Drive-Detection functionality.
 *
 *
 * @retval #TRUE  Config page for Drive-Detection read successfully.
 * @retval #FALSE Config page for Drive-Detection not read successfully.
 *
 ***************************************************************************/
BOOL sesDriveDetectInit( void )
{
    HALI_CFG_STATUS status;
    BOOL retStatus = FALSE;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag = {0};

    /* Reading in SES drive detect config page into a global
     *  structure
     */
    offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;

    status = haliCfgReadBuffered(HALI_CFG_ANY_REGION,
                                 SES_CONFIG_DRIVE_DETECT_CONFIG,
                                 offsetRdFlag,
                                 (PU8)&gDriveDetectConfig,
                                 sizeof(SES_DRIVE_DETECT_CONFIG),
                                 NULL);

    /* Read the config page */
    if ( status == HALI_CFG_SUCCESS )
    {
        retStatus = TRUE;
    }

    return retStatus;
}


/**
 * @Name: sesSgpioDetectCheckSlotPhyMapping()
 *
 * @Description: This function is used to check the consistency between
 *  bit order register entries and array device index numbers.
 *  Element index number and its respective phy number both should be consistent for
 *  bit order select register and array device object info.
 *
 * @param DriveIndex - Element Index for the element object.
 * @param PhyNumber - Phy Number for the element object.
 *
 * @retval TRUE - Consistency exists, Success
 * @retval FALSE - Consistency Doesnot exists, Fail
 *
 * @note: This function will only use SGPIO Interface 0
 *      (HALI_SGPIO_INITIATOR_NUM_0).
 *
 ***************************************************************************/
BOOL sesSgpioDetectCheckSlotPhyMapping( U8 DriveIndex, U8 PhyNumber )
{
    HALI_SGPIO_BIT_ORDER_SELECT_NUMBER bitOrderNum;
    HALI_SGPIO_BIT_ORDER_SELECT_REGISTER bitOrderReg;
    BOOL mappingFound = FALSE;
    U8 offset;
    /* Find the phy number corresponding to the DriveIndex.
     * If searched phy number and input phy number matches,
     * proceed furthur for drive detection else return with failure
     */
    bitOrderNum = (HALI_SGPIO_BIT_ORDER_SELECT_NUMBER)(DriveIndex / 4);
    if ( bitOrderNum < HALI_SGPIO_MAX_BIT_ORDER_SELECT_REGISTERS )
    {
        /* Read the bit order register for given Drive Index */
        bitOrderReg = haliSgpioReadBitOrderSelect( bitOrderNum, HALI_SGPIO_INITIATOR_NUM_0 );

        offset = ( DriveIndex & 0x3 ) * 8;
        /* Read the offset in the bit order register for phy number
         * corresponding to given drive index
         */
        if ( (( bitOrderReg.Dword >> offset ) &
                    SES_SGPIO_BIT_ORDER_PHYNUMBER_MASK ) == PhyNumber )
        {
            mappingFound = TRUE;
        }
    }
    return mappingFound;
}

/**
 * @Name:    sesDetectDrive()
 * @Description: For a given phy number This function is used to
 *       detect if the drive is present on this phy using
 *       one of the three detection techniques. SGPIO, GPIO,
 *       Phy and PCIe link status are the four techniques available
 *       for detection.
 *
 * @param PhyNumber  - Phynumber for which drive detection is to be done.
 * @param DriveIndex - Element Index for the drive for the element object.
 *
 * @retval TRUE  - Drive detected.
 * @retval FALSE - Drive not detected.
 *
 ***************************************************************************/
BOOL sesDetectDrive( U32 PhyNumber, U8 DriveIndex )
{
    BOOL driveFound = FALSE;

    if( gDriveDetectConfig.DriveDetectMode == SES_GPIO_DETECT )
    {
        driveFound = sesGpioDetectDrive( PhyNumber );
    }
    else if ( gDriveDetectConfig.DriveDetectMode == SES_SGPIO_DETECT )
    {
        driveFound = sesSgpioDetectDrive( DriveIndex );
    }
    else if ( gDriveDetectConfig.DriveDetectMode == SES_PHY_STATUS_DETECT )
    {
        driveFound = sesPhyStatusDetectDrive( PhyNumber );
    }
    else if ( gDriveDetectConfig.DriveDetectMode == SES_PCIE_INBAND_LINK_DETECT )
    {
        driveFound = sesPcieInBandDetectDrive( PhyNumber );
    }
    else
    {
        /* Currently We keep Phy Status as default detection */
        driveFound = sesPhyStatusDetectDrive( PhyNumber );
    }
    return driveFound;
}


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
BOOL sesSgpioDetectDrive( U8 DriveIndex )
{
    U8            offset;
    U32           sgpioReceiveRegisterNum;
    BOOL          driveFound = FALSE;
    HALI_SFF_REGS rxRegister;

    offset = ( DriveIndex & 0x3 ) * 8;
    sgpioReceiveRegisterNum = DriveIndex / 4; /* 4 drivers per register */

    /* The  low  bit of each byte contains the presence, so get the byte number
     * by taking the instance modulo 3 and multiplying by the number of bits in
     * a  byte to get the number of the least significant bit in the byte. That
     * bit will be checked below to determine disk drive presence.
     */

    if( haliSgpioGetSFF8485Regs( HALI_SGPIO_SELECT_RECEIVE,
            sgpioReceiveRegisterNum, 1, &rxRegister, HALI_SGPIO_INITIATOR_NUM_0 ) == HALI_SGPIO_SUCCESS )
    {
        /* Now  we've  got the rx register, check the proper bit
         * (calculated above). If the bit is a 1, then the drive
         * is present.
         */
        if( ( ( rxRegister.Data[0] >> offset ) & 0x1 ) ==
                gDriveDetectConfig.DriveDetectActiveValue )
        {
            driveFound = TRUE;
        }
    }
    return driveFound;
}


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
 ***************************************************************************/
BOOL sesGpioDetectDrive( U32 PhyNumber )
{
    BOOL                 retStatus = FALSE;
    HALI_GPIO_SETTING    gpioStatus;

    /* Check GPIO pin status and comapre it with 'DriveDetectActiveValue'
     * (present in Drive Detect config page and which can be either 0 or
     * 1) for Drive presence detection.
     */
    gpioStatus = haliGpioGetDataIn( (HALI_GPIO_PIN)PhyNumber );
    if( gpioStatus != HALI_GPIO_SETTING_ERROR )
    {
        if(( gpioStatus == HALI_GPIO_CLEAR && !gDriveDetectConfig.DriveDetectActiveValue ) ||
           ( gpioStatus == HALI_GPIO_SET   &&  gDriveDetectConfig.DriveDetectActiveValue ))
        {
            retStatus = TRUE;
        }
    }

    return retStatus;
}


/**
 * @Name:    sesPhyStatusDetectDrive()
 * @Description: For a given phy number This function is used to
 *       detect if the drive is present on this phy using phy
 *       status check
 *
 * @param PhyNumber - Phy number for which drive detection is to be done.
 *
 * @retval TRUE  - Drive detected.
 * @retval FALSE - Drive not detected.
 *
 ***************************************************************************/
BOOL sesPhyStatusDetectDrive( U32 PhyNumber )
{
    BOOL driveFound = FALSE;
    driveFound = bplaneiDriveTypeInstalled( PhyNumber );
    return driveFound;
}


/**
 * @Name:    sesPcieInBandDetectDrive()
 * @Description: This function is used for drive presence detection on
 *               a given phy using PCIe link status check.
 *
 * @param DsPortNum - PCIe switch port number to probe for drive presence detect
 *
 * @retval TRUE  - Drive detected.
 * @retval FALSE - Drive not detected.
 *
 ***************************************************************************/
BOOL sesPcieInBandDetectDrive( U32 DsPortNum )
{
    BOOL                   driveFound = FALSE;
    U8                     baseClass, pcieDevType;
    U16                    devIdx;
    U16                    pciBDF;
    U16                    slotNum;
    U16                    vendorId;
    U32                    structSize;
    PMG_STATUS             pmgStatus;
    PMG_SW_PORT_PROP       portProp = {0};
    PMG_IO_DEVICE_PROP     devProp = {0};
    PMG_DS_IO_DEVICE_LIST *ptrDevList = NULL;

    if( pmgiGetOperatingMode() == PMG_SW_MODE_BASE )
    {
        pmgStatus = pmgiBswQueryDsPort( (U8)DsPortNum, NULL, &pciBDF, &slotNum, &vendorId );
        if( pmgStatus == PMG_STATUS_SUCCESS )
        {
            driveFound = TRUE;
        }
    }
    else
    {
        pmgStatus = pmgiQueryPortProp( DsPortNum, &portProp );

        if ( (pmgStatus == PMG_STATUS_SUCCESS) &&
             (portProp.u.Ds.DevCount) )
        {
            if ( (pmgiQueryDsFirstDevType( DsPortNum, &pcieDevType) == PMG_STATUS_SUCCESS) &&
                 (pcieDevType == PCIE_DEVICE_PORT_TYPE_PCIE_ENDPOINT) )
            {
                /*
                 * Check first child under intDSP is EP device
                 * Firmware report driveFound=False if internal DSP connected to external switch
                 * Allocate enough space to hold all the EP device below DSP
                 */
                structSize = sizeof( PMG_DS_IO_DEVICE_LIST ) + ( (portProp.u.Ds.DevCount - 1) * sizeof(U32));
                ptrDevList = haliMalloc( HALI_MEMORY_ID_IMEM, structSize );

                if ( ptrDevList != NULL )
                {
                    memset( ptrDevList, 0, structSize );

                    if ( pmgiQueryDsIoDeviceList( DsPortNum, ptrDevList, structSize, FALSE ) == PMG_STATUS_SUCCESS )
                    {
                        for ( devIdx = 0; devIdx < ptrDevList->DevCount; devIdx++ )
                        {
                            if ( pmgiQueryIoDeviceProp( ptrDevList->GID[devIdx], &devProp ) == PMG_STATUS_SUCCESS )
                            {
                                /* SES array device element status is reported only for PCIe-based
                                                          * storage devices */
                                baseClass =
                                   (((devProp.PciClass << PCI_CFG_CLASSCODE_SHIFT) & PCI_CFG_CLASSCODE_BASE_MASK)
                                    >> PCI_CFG_CLASSCODE_BASE_SHIFT);
                                if ( baseClass == PCI_BASE_CLASS_MASS_STORAGE_CONTROLLER )
                                {
                                    driveFound = TRUE;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }

        if ( ptrDevList )
        {
            haliFree(ptrDevList);
        }
    }

    return driveFound;
}

