/***************************************************************************
 *                                                                         *
 *  (c) 2008-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesApi.h
 *          Title:  SES APIs exported to other modules.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 12, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/29/19  VP    PEXSW-1204: Add Doxygen module description
 *  02/06/18  BP    SCGCQ00997156: Removed expander element support.
 *  08/29/16  BKP   SCGCQ01170352: Corrected SES group name.
 *  03/31/16  BKP   SCGCQ01046333: Renamed SSPT elements to SCSI.
 *  03/28/16  BKP   SCGCQ01046330: Updated haliApi.h include to sspTCmdHandler.h
 *  12/17/15  BKP   SCGCQ00995324: Removed deprecated SES_SUPPORT_ #defines.
 *  12/09/15  BKP   SCGCQ00983750: Renamed _DEVICE define to _DEVICE_SLOT.
 *  11/20/15  BKP   SCGCQ00954322: Removed SES_ELEMENTS_MANUFACTURING_PAGE_ID.
 *  11/11/15  BKP   SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BKP   Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the function(s) APIs exported by SES.
 *-------------------------------------------------------------------------
 */
#ifndef _SESAPI
#define _SESAPI
#include "scsiCmdHandler.h"

/** @addtogroup sesApi SCSI Enclosure Services (SES) API
 *
 * SES API provides the structure definitions and function prototypes
 * necessary to access SCSI Enclosure Services
 *
 *  @{ */

/*
 *  Defines for SES Manufacturing Page IDs for various elements
 */
 /** Define for SES Manufacturing Page ID for enclosure. */
#define SES_MFG_PAGE_ID_ENCLOSURE               0xEE04
 /** Define for SES Manufacturing Page ID for array device. */
#define SES_MFG_PAGE_ID_ARRAYDEVICE             0xEE06
 /** Define for SES Manufacturing Page ID for connector. */
#define SES_MFG_PAGE_ID_CONNECTOR               0xEE07
 /** Define for SES Manufacturing Page ID for power supply. */
#define SES_MFG_PAGE_ID_POWER_SUPPLY            0xEE09
 /** Define for SES Manufacturing Page ID for cooling. */
#define SES_MFG_PAGE_ID_COOLING                 0xEE0A
 /** Define for SES Manufacturing Page ID for temperature sensor. */
#define SES_MFG_PAGE_ID_TEMPERATURE_SENSOR      0xEE0B
 /** Define for SES Manufacturing Page ID for enclosure element. */
#define SES_MFG_PAGE_ID_ENCLOSURE_ELMNT         0xEE0E
 /** Define for SES Manufacturing Page ID for voltage sensor. */
#define SES_MFG_PAGE_ID_VOLTAGE_SENSOR          0xEE0F
 /** Define for SES Manufacturing Page ID for current sensor. */
#define SES_MFG_PAGE_ID_CURRENT_SENSOR          0xEE10
 /** Define for SES Manufacturing Page ID for UPS. */
#define SES_MFG_PAGE_ID_UPS                     0xEE11
 /** Define for SES Manufacturing Page ID for ESCE element. */
#define SES_MFG_PAGE_ID_ESCE_ELEMENT            0xEE12
 /** Define for SES Manufacturing Page ID for device slot. */
#define SES_MFG_PAGE_ID_DEVICE_SLOT             0xEE13



/**
 * @Name:   sesInit()
 *
 * @Description: The function is invoked during system startup
 *             to initialize SES module.
 *
 * @param ThreadPriority - Thread priority for the SES update thread.
 * @param PreemptionThreshold - Thread preemption threshold for the SES update
 *                            thread.
 *
 * @return PTR_SCSI_EXTND_CMD_HLR_CB Pointer to SES callback function.
 *****************************************************************************/
PTR_SCSI_EXTND_CMD_HLR_CB sesInit( U32 ThreadPriority,
                                   U32 PreemptionThreshold );


/* Currently, there are no shared files between the platform and
 * the core directory. Therefore, any functions that are defined in the
 * platform directories will have to be declared explicitly here.
 */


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
BOOL sesDriveDetectInit( void );

/**
 *
 * @Name:   sesGetTraceString()
 *
 * @Description:  This function allows caller to get SES trace
 *             string for given string index.
 *
 * @param  StringIndex - trace string index.
 *
 * @return  char* Pointer to trace string for given
 *          string index.
 *
 *****************************************************************************/
char * sesGetTraceString( U16 StringIndex );

/**
 *
 * @Name:   sesGetMaxTraceStrings()
 *
 * @Description:  This function allows caller to know count of
 *             max SES trace strings.
 *
 * @return U32 - Max number of SES trace strings.
 *
 *****************************************************************************/
U32 sesGetMaxTraceStrings( void );


/** @} */

#endif
