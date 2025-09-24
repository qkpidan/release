/***************************************************************************
 *                                                                         *
 *  (c) 2009-2018 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesElementTopLevelDriverInterface.c
 *          Title:  Data structure which establishes a link between SES
 *                  elements and their respective top-level drivers.
 *     Programmer:  Saurabh B. Khanvilkar
 *  Creation Date:  Jul 20, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  02/06/18  BP    SCGCQ00997156: Removed SAS Expander element support.
 *  11/02/17  BP    SCGCQ01470849: Deactivated SAS Expander element.
 *  12/09/15  BP    SCGCQ00983750: Simplified layout by removing #ifdefs
 *                  and updating comments.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This  file  is  spun-off from the file sesElementTopLevelDriver.c. The
 *  data structure which establishes a link between SES elements and their
 *  respective top-level drivers is present in this file.
 *-------------------------------------------------------------------------
 */

#include "sesElementTopLevelDriver.h"


/* This  data structure holds the initialize, control and status update
 * driver entry points. The data structure is indexed using the element
 * type value (ELEMENT_TYPE_CODE). Elements in this array should not be
 * rearranged nor removed. */

/*  NOTE: For zoning and other access checks sesIsElementAccessible()
 *  function  is  used  for  all  element  types. If for an element a
 *  different  functionality  is desired, please write a new function
 *  having  same signature as sesIsElementAccessible() and link it to
 *  the respective element type in the below database.  */
const SES_TOP_LEVEL_DRIVER_DB gElementDriverDatabase[] =
{
    /* Unspecified element */
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL },

    /* Device slot element */
    {
        sesGenericControlDeviceElement,
        sesGenericStatusUpdateDeviceElement,
        sesGenericInitializeDeviceElement,
        sesGenericInitializeOverallDeviceObjects,
        sesIsElementAccessible, /* SES zoning and other access checks */
        NULL, NULL
    },

    /* Power supply element */
    {
        sesGenericControlPowerSupplyElement,
        sesGenericStatusUpdatePowerSupplyElement,
        sesGenericInitializePowerSupplyElement,
        NULL,
        sesIsElementAccessible, /* SES zoning and other access checks */
        NULL, NULL
    },

    /* Cooling element */
    {
        sesGenericControlCoolingElement,
        sesGenericStatusUpdateCoolingElement,
        sesGenericInitializeCoolingElement,
        NULL,
        sesIsElementAccessible, /* SES zoning and other access checks */
        NULL, NULL
    },

    /* Temperature sensor */
    {
        sesGenericControlTempSensorElement,
        sesGenericStatusUpdateTempSensorElement,
        sesGenericInitializeTempSensorElement,
        NULL,
        sesIsElementAccessible, /* SES zoning and other access checks */
        sesGenericThresholdInTempSensorElement,
        sesGenericThresholdOutTempSensorElement
    },

    { NULL, NULL, NULL, NULL, NULL, NULL, NULL }, /* Door lock element */
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL }, /* Audible alarm element */

    /* Enclosure services controller electronics element */
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL },

    { NULL, NULL, NULL, NULL, NULL, NULL, NULL }, /* SCC controler electronics */
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL }, /* Non volatile cache */
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL }, /* Invalid operation reason */

    /* UPS Element */
    {
        sesGenericControlUpsElement,
        sesGenericStatusUpdateUpsElement,
        sesGenericInitializeUpsElement,
        NULL,
        sesIsElementAccessible, /* SES zoning and other access checks */
        sesGenericThresholdInUpsElement,
        sesGenericThresholdOutUpsElement
    },

    { NULL, NULL, NULL, NULL, NULL, NULL, NULL }, /* Display element */
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL }, /* Key pad entry element */

    /* Enclosure */
    {
        sesGenericControlEnclosureElement,
        sesGenericStatusUpdateEnclosureElement,
        sesGenericInitializeEnclosureElement,
        NULL,
        sesIsElementAccessible, /* SES zoning and other access checks */
        NULL, NULL
    },

    { NULL, NULL, NULL, NULL, NULL, NULL, NULL }, /* SCSI port transceiver element */
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL }, /* Language element */
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL }, /* Communication port element */

    /* Voltage sensor */
    {
        sesGenericControlVoltageSensorElement,
        sesGenericStatusUpdateVoltageSensorElement,
        sesGenericInitializeVoltageSensorElement,
        NULL,
        sesIsElementAccessible, /* SES zoning and other access checks */
        sesGenericThresholdInVoltageSensorElement,
        sesGenericThresholdOutVoltageSensorElement
    },

    /* Current sensor */
    {
        sesGenericControlCurrentSensorElement,
        sesGenericStatusUpdateCurrentSensorElement,
        sesGenericInitializeCurrentSensorElement,
        NULL,
        sesIsElementAccessible, /* SES zoning and other access checks */
        sesGenericThresholdInCurrentSensorElement,
        sesGenericThresholdOutCurrentSensorElement
    },

    { NULL, NULL, NULL, NULL, NULL, NULL, NULL }, /* SCSI Target port element */
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL }, /* SCSI Initiator port element */
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL }, /* Simple subenclsoure element */

    /* Array device element */
    {
        sesGenericControlArrayDeviceElement,
        sesGenericStatusUpdateArrayDeviceElement,
        sesGenericInitializeArrayDeviceElement,
        sesGenericInitializeOverallArrayDeviceObjects,
        sesIsElementAccessible, /* SES zoning and other access checks */
        NULL, NULL
    },

    { NULL, NULL, NULL, NULL, NULL, NULL, NULL }, /* SAS Expander element */

    /* Connector element */
    {
        sesGenericControlConnectorElement,
        sesGenericStatusUpdateConnectorElement,
        sesGenericInitializeConnectorElement,
        NULL,
        sesIsElementAccessible, /* SES zoning and other access checks */
        NULL, NULL
    },

    /* Any vendor-specific SES elements should be added here. */
};

