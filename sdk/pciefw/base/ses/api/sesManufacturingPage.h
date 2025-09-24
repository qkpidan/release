/***************************************************************************
 *                                                                         *
 *  (c) 2008-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesManufacturingPage.h
 *          Title:  SES frame formats.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 12, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/29/19  VP    PEXSW-1204: Add Doxygen module description
 *  05/22/17  BP    SCGCQ01350542: Corrected bit lengths in
 *                  SES_MANUF_DEVICE_ARRAY_DEVICE_ELEMENT_OBJECT_DESC_FORMAT.
 *  07/11/16  BP    SCGCQ01049474: Renamed phys to ports.
 *  04/26/16  BP    SCGCQ01049484: Updated terminology: phys to ports and
 *                  bays to slots.
 *  04/26/16  BP    Initial version for Dragon adapted from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the format of parts of the manufacturing page put
 * together for running the Broadcom SES framework on Atlas eval board. The
 * format for a particular platform is always an extention of the base
 * Broadcom SES framework manufacturing page. The page format is extended to
 * accomodate information specific to the peripherals on a specific
 * platform(the Atlas eval board in this case).
 *-------------------------------------------------------------------------
 */
#ifndef _SESMANUPAGEFMT
#define _SESMANUPAGEFMT

#include "sesGeneric.h"

/** @addtogroup sesManufacturing SES Manufacturing Data Structures
 *
 * Contains the definition of data structures used to access SES Manufacturing
 * Pages
 *
 *  @{ */

#define SES_NOT_ALL_PORTS ( 0x1 )

/* Bit width of 'not all Ports' field */
#define SES_NOT_ALL_PORTS_NUM_BITS ( 1 )


/**
* Structure declaring the format of the cooling element descriptor
* fixed header as per the manufacturing pages.
*
*/
typedef __packed struct _SES_MANUF_COOLING_ELEMENT_OBJECT_DESC_FORMAT
{
    /**
    * Sub enclosure ID in which the element object is housed.
    */
    U8 SubEnclosureID;
    /**
    * Next 4 bytes are reserved.
    */
    U8 Rsvd[4];
    /**
    * Element object desc text length.
    */
    U8 TxtLength;

}SES_MANUF_COOLING_ELEMENT_OBJECT_DESC_FORMAT,
*PTR_SES_MANUF_COOLING_ELEMENT_OBJECT_DESC_FORMAT;

/**
* Structure declaring the format of the Enclosure element descriptor
* fixed header as per the manufacturing pages.
*
*/
typedef __packed struct _SES_MANUF_ENCLOSURE_ELEMENT_OBJECT_DESC_FORMAT
{
    /**
    * Sub enclosure ID in which the element object is housed.
    */
     U8 SubEnclosureID;

    /**
    * Reserved.
    */
    U8 Rsvd[4];

    /**
    * Element object desc text length.
    */
    U8 TxtLength;

}SES_MANUF_ENCLOSURE_ELEMENT_OBJECT_DESC_FORMAT,
*PTR_SES_MANUF_ENCLOSURE_ELEMENT_OBJECT_DESC_FORMAT;

/**
* Structure declaring the format of the temperature element descriptor
* fixed header as per the manufacturing pages.
*
*/
typedef __packed struct _SES_MANUF_TEMP_SENSOR_ELEMENT_OBJECT_DESC_FORMAT
{
    /**
    * Sub enclosure ID in which the element object is housed.
    */
    U8 SubEnclosureID;
    /**
    * Low critical threshold.
    */
    U8 LowCritThreshold;
    /**
    * Low warning threshold.
    */
    U8 LowWarnThreshold;
    /**
    * High warning threshold.
    */
    U8 HighWarnThreshold;
    /**
    * High critical threshold.
    */
    U8 HighCritThreshold;
    /**
    * Element object desc text length.
    */
    U8 TxtLength;

}SES_MANUF_TEMP_SENSOR_ELEMENT_OBJECT_DESC_FORMAT,
*PTR_SES_MANUF_TEMP_SENSOR_ELEMENT_OBJECT_DESC_FORMAT;

/**
* Structure declaring the format of the voltage sensor element descriptor
* fixed header as per the manufacturing pages.
*
*/
typedef __packed struct _SES_MANUF_VOLTAGE_SENSOR_ELEMENT_OBJECT_DESC_FORMAT
{
    /**
    * Sub enclosure ID in which the element object is housed.
    */
    U8 SubEnclosureID;
    /**
    * Low critical threshold.
    */
    U8 LowCritThreshold;
    /**
    * Low warning threshold.
    */
    U8 LowWarnThreshold;
    /**
    * High warning threshold.
    */
    U8 HighWarnThreshold;
    /**
    * High critical threshold.
    */
    U8 HighCritThreshold;
    /**
    * Element object desc text length.
    */
    U8 TxtLength;

}SES_MANUF_VOLTAGE_SENSOR_ELEMENT_OBJECT_DESC_FORMAT,
*PTR_SES_MANUF_VOLTAGE_SENSOR_ELEMENT_OBJECT_DESC_FORMAT;

/**
 * Structure declaring the format of the device/array device element descriptor
 * fixed header as per the manufacturing pages.
 */
typedef __packed struct _SES_MANUF_DEVICE_ARRAY_DEVICE_ELEMENT_OBJECT_DESC_FORMAT
{
    /**
     * Sub enclosure ID in which the element object is housed.
     */
    U8 SubEnclosureID;
    /**
     * 'NOT ALL PHYS' field.
     */
    U8 NotAllPHYs: 1;
    /**
     * Reserved
     */
    U8 Rsvd: 7;
    /**
     * Slot number
     */
    U8 SlotNum;
    /**
     * Number of ports.
     */
    U8 NumPorts;

}SES_MANUF_DEVICE_ARRAY_DEVICE_ELEMENT_OBJECT_DESC_FORMAT,
*PTR_SES_MANUF_DEVICE_ARRAY_DEVICE_ELEMENT_OBJECT_DESC_FORMAT;


/** @} */

#endif
