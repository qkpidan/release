/***************************************************************************
 *                                                                         *
 *  (c) 2009-2018 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesElementTopLevelDriver.h
 *          Title:  SES top level drivers for all supported
 *                  elements type implementation.
 *     Programmer:  Saurabh B. Khanvilkar
 *  Creation Date:  Jul 20, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  02/06/18  BP    SCGCQ00997156: Removed expander element support.
 *  05/06/16  BP    SCGCQ01081915: Updated functions to use SES_ELEMENT_LIST.
 *  04/26/16  BP    SCGCQ01049484: Removed SES_ACCESS_CONTROL.
 *  12/17/15  BP    SCGCQ00995324: Removed SES_SUPPORT_ #ifdefs.
 *  12/09/15  BP    SCGCQ00983750: Updated to use SES_ELEMENT_LIST struct.
 *  11/20/15  BP    SCGCQ00954322: Updated SES_PARSER_ERROR to SES_PARSER_STATUS.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the top level driver functions for all the supported
 *  element types.
 *-------------------------------------------------------------------------
 */


#ifndef SES_ELEMENT_TOP_LEVEL_DRIVER_H
#define SES_ELEMENT_TOP_LEVEL_DRIVER_H

#include "sesGeneric.h"


/**
 * @Name:  sesGenericInitializeDeviceElement()
 *
 * @Description: The top level driver for DEVICE type's 'Initialize' function.
 *               The function implements logic to do SES related initializations
 *               and creating the context data for the element object.
 *               The function is called for each of the DEVICE element objects.
 *
 * @param PtrData - The manufacturing configuration data for this element object.
 * @param PtrElem - The element object instance.
 *
 * @retval #SES_PARSER_NO_MEM - Unable to make context info
 * @retval #SES_PARSER_SUCCESS - Successful initialization.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeDeviceElement( PU8 PtrData,
                                             PTR_SES_ELEMENT_LIST PtrElem );


/**
 * @Name:  sesGenericControlDeviceElement()
 *
 * @Description: The top level driver for DEVICE type's 'Control' function. The
 *               function implements logic to do SES control for an element
 *               object. The function is called for each of the DEVICE element
 *               objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object send by
 *                        initiator.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericControlDeviceElement( U32 CntrlStatData,
                                     PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericStatusUpdateDeviceElement()
 *
 * @Description: The top level driver for DEVICE type's 'Status updating'
 *               function. The function implements logic to do status update of
 *               an element object. The function is called by the periodic
 *               status updation thread.
 *
 * @param PtrSESProcess - SES process descriptor.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericStatusUpdateDeviceElement( PTR_SES_PROCESS_DESC PtrSESProcess,
                                          PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericInitializeOverallDeviceObjects()
 *
 * @Description: The top level driver for DEVICE initialization
 *               of peripheral configuration data.
 *
 * @param PtrData - Peripheral configuration data pointer.
 *
 ****************************************************************************/
void sesGenericInitializeOverallDeviceObjects( PU8 PtrData );


/**
 * @Name:  sesGenericInitializeArrayDeviceElement()
 *
 * @Description: The top level driver for ARRAYDEVICE type's
 *             'Initialize' function. The function implements
 *             logic to do SES related initializations and
 *             creating the context data for the element object.
 *             The function is called for each of the ARRAYDEVICE
 *             element objects.
 *
 * @param PtrData - The manufacturing configuration data for
 *                this element object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_NO_MEM - Unable to make context info
 * @retval SES_PARSER_SUCCESS - Successful initialization.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeArrayDeviceElement(PU8 PtrData,
                                                PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericControlArrayDeviceElement()
 *
 * @Description: The top level driver for ARRAYDEVICE type's
 *             'Control' function. The function implements logic
 *             to do SES control for an element object. The
 *             function is called for each of the ARRAYDEVICE element
 *             objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object
 *                      send by initiator.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericControlArrayDeviceElement( U32 CntrlStatData,
                                          PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericStatusUpdateArrayDeviceElement()
 *
 * @Description: The top level driver for ARRAYDEVICE type's 'Status
 *             updating' function. The function implements logic
 *             to do status update of an element object. The
 *             function is called by the periodic status
 *             updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericStatusUpdateArrayDeviceElement( PTR_SES_PROCESS_DESC PtrSESProcess,
                                               PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericInitializeOverallArrayDeviceObjects()
 *
 * @Description: The top level driver for ARRAYDEVICE initialization
 *               of perpheral configuration data.
 *
 * @param PtrData - Peripheral configuration data pointer.
 *
 ****************************************************************************/
void sesGenericInitializeOverallArrayDeviceObjects( PU8 PtrData );


/**
 * @Name:  sesGenericInitializePowerSupplyElement()
 *
 * @Description: The top level driver for PowerSupply type's
 *             'Initialize' function. The function implements
 *             logic to do SES related initializations and
 *             creating the context data for the element object.
 *             The function is called for each of the PowerSupply
 *             element objects.
 *
 * @param PtrData - The manufacturing configuration data for
 *                this element object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_NO_MEM - Unable to make context info
 * @retval SES_PARSER_SUCCESS - Successful initialization.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializePowerSupplyElement( PU8 PtrData,
                                          PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericControlPowerSupplyElement()
 *
 * @Description: The top level driver for PowerSupply type's
 *             'Control' function. The function implements logic
 *             to do SES control for an element object. The
 *             function is called for each of the PowerSupply
 *             element objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object
 *                      send by initiator.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericControlPowerSupplyElement( U32 CntrlStatData,
                                          PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericStatusUpdatePowerSupplyElement()
 *
 * @Description: The top level driver for PowerSupply type's
 *             'Status updating' function. The function
 *             implements logic to do status update of an
 *             element object. The function is called by the
 *             periodic status updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericStatusUpdatePowerSupplyElement(PTR_SES_PROCESS_DESC PtrSESProcess,
                                              PTR_SES_ELEMENT_LIST PtrElem );


/**
 * @Name:  sesGenericInitializeCoolingElement()
 *
 * @Description: The top level driver for COOLING type's
 *             'Initialize' function. The function implements
 *             logic to do SES related initializations and
 *             creating the context data for the element object.
 *             The function is called for each of the COOLING
 *             element objects.
 *
 * @param PtrData - The manufacturing configuration data for
 *                this element object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_NO_MEM - Unable to make context info
 * @retval SES_PARSER_SUCCESS - Successful initialization.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeCoolingElement( PU8 PtrData,
                                          PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericControlCoolingElement()
 *
 * @Description: The top level driver for COOLING type's
 *             'Control' function. The function implements logic
 *             to do SES control for an element object. The
 *             function is called for each of the COOLING
 *             element objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object
 *                      send by initiator.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericControlCoolingElement( U32 CntrlStatData,
                                      PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericStatusUpdateCoolingElement()
 *
 * @Description: The top level driver for DEVICE type's 'Status
 *             updating' function. The function implements logic
 *             to do status update of an element object. The
 *             function is called by the periodic status
 *             updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericStatusUpdateCoolingElement( PTR_SES_PROCESS_DESC PtrSESProcess,
                                          PTR_SES_ELEMENT_LIST PtrElem );


/**
 * @Name:  sesGenericInitializeEnclosureElement()
 *
 * @Description: The top level driver for ENCLOSURE type's
 *             'Initialize' function. The function implements
 *             logic to do SES related initializations and
 *             creating the context data for the element object.
 *             The function is called for each of the ENCLOSURE
 *             element objects.
 *
 * @param PtrData - The manufacturing configuration data for
 *                this element object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_NO_MEM - failed to make context info
 * @retval SES_PARSER_SUCCESS - Successful initialization.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeEnclosureElement( PU8 PtrData,
                                          PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericControlEnclosureElement()
 *
 * @Description: The top level driver for ENCLOSURE type's
 *             'Control' function. The function implements logic
 *             to do SES control for an element object. The
 *             function is called for each of the ENCLOSURE
 *             element objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object
 *                      send by initiator.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericControlEnclosureElement( U32 CntrlStatData,
                                        PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericStatusUpdateEnclosureElement()
 *
 * @Description: The top level driver for Enclosure
 *             type's 'Status updating' function. The function
 *             implements logic to do status update of an
 *             element object. The function is called by the
 *             periodic status updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericStatusUpdateEnclosureElement( PTR_SES_PROCESS_DESC PtrSESProcess,
                                             PTR_SES_ELEMENT_LIST PtrElem );


/**
 * @Name:  sesGenericInitializeTempSensorElement()
 *
 * @Description: The top level driver for TempSensor type's
 *             'Initialize' function. The function implements
 *             logic to do SES related initializations and
 *             creating the context data for the element object.
 *             The function is called for each of the TempSensor
 *             element objects.
 *
 * @param PtrData - The manufacturing configuration data for
 *                this element object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_NO_MEM - Unable to make context info for the element.
 * @retval SES_PARSER_SUCCESS - Successful initialization.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeTempSensorElement(PU8 PtrData,
                                          PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericControlTempSensorElement()
 *
 * @Description: The topl level driver for TempSensor type's
 *             'Control' function. The function implements logic
 *             to do SES control for an element object. The
 *             function is called for each of the TempSensor
 *             element objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object
 *                      send by initiator.
 * @param PtrElem - The element object instance.
 *
 *
 *****************************************************************************/
void sesGenericControlTempSensorElement( U32 CntrlStatData,
                                         PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericStatusUpdateTempSensorElement()
 *
 * @Description: The topl level driver for TEMPERATURE SENSOR
 *             type's 'Status updating' function. The function
 *             implements logic to do status update of an
 *             element object. The function is called by the
 *             periodic status updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericStatusUpdateTempSensorElement( PTR_SES_PROCESS_DESC PtrSESProcess,
                                              PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericThresholdOutTempSensorElement()
 *
 * @Description: The top level driver for TEMP SENSOR type's
 *               Threshold Out function.The function implements
 *               logic to do SES Threshold Out control action
 *               for an element object. The function is called
 *               for each of the temperature Sensor element
 *               objects when Threshold Out diagnostic page is
 *               received.
 *
 * @param PtrThresholdOutBuf - Pointer to Threshold out control
 *                           data for an element object.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericThresholdOutTempSensorElement( PU8 PtrThresholdOutBuf,
                                              PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericThresholdInTempSensorElement()
 *
 * @Description: The top level driver for TEMP SENSOR type's
 *               Threshold In function.The function implements
 *               logic to do SES Threshold In for an element
 *               object. The function is called for each of the
 *               temperature Sensor element objects when
 *               Threshold In diagnostic page is requested.
 *
 * @param PtrThresholdInBuf - Pointer to Threshold status
 *                           element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericThresholdInTempSensorElement( PU8 PtrThresholdInBuf,
                                             PTR_SES_ELEMENT_LIST PtrElem );


/**
 * @Name:  sesGenericInitializeVoltageSensorElement()
 *
 * @Description: The top level driver for VOLTAGE SENSOR type's' Initialize
 *               function. The function implements logic to do SES related
 *               initializations and creating the context data for the
 *               element object.
 *               The function is called for each of the Voltage Sensor element
 *               objects.
 *
 * @param PtrData - The manufacturing configuration data for this element
 *                 object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_SUCCESS
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeVoltageSensorElement(
                                          PU8 PtrData,
                                          PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericControlVoltageSensorElement()
 *
 * @Description: The top level driver for VOLTAGE SENSOR type's 'Control'
 *               function.The function implements logic to do SES control for an
 *               element object. The function is called for each of the Voltage
 *               Sensor element objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object send by
 *                        initiator.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericControlVoltageSensorElement( U32 CntrlStatData,
                                            PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericStatusUpdateVoltageSensorElement()
 *
 * @Description: The top level driver for VOLTAGE SENSOR type's 'Status updating
 *               function. The function implements logic to do status update of
 *               an element object. The function is called by the periodic
 *               status updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericStatusUpdateVoltageSensorElement(
                            PTR_SES_PROCESS_DESC PtrSESProcess,
                            PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericThresholdInVoltageSensorElement()
 *
 * @Description: The top level driver for Voltage SENSOR type's
 *               Threshold In function.The function implements
 *               logic to do SES Threshold In for an element
 *               object. The function is called for each of the
 *               voltage Sensor element objects when Threshold
 *               In diagnostic page is requested.
 *
 * @param PtrThresholdInBuf - Pointer to Threshold status
 *                           element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericThresholdInVoltageSensorElement( PU8 PtrThresholdInBuf,
                                                PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericThresholdOutVoltageSensorElement()
 *
 * @Description: The top level driver for Voltage SENSOR type's
 *               Threshold Out function.The function implements
 *               logic to perform SES Threshold out control
 *               request for an element object. The function is
 *               called for each of the voltage Sensor element
 *               objects when Threshold out diagnostic page is
 *               received.
 *
 * @param PtrThresholdOutBuf - Pointer to Threshold out control
 *                           data for an element object.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericThresholdOutVoltageSensorElement( PU8 PtrThresholdOutBuf,
                                                 PTR_SES_ELEMENT_LIST PtrElem );


/**
 * @Name:  sesGenericInitializeCurrentSensorElement()
 *
 * @Description: The top level driver for CURRENT SENSOR type's' Initialize' .
 *               function The function implements logic to do SES related
 *               initializations and creating the context data for the
 *               element object.
 *               The function is called for each of the Current Sensor element
 *               objects.
 *
 * @param PtrData - The manufacturing configuration data for this element
 *                 object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_SUCCESS
 *
 * @note This is just a test function.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeCurrentSensorElement(PU8 PtrData,
                                          PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericControlCurrentSensorElement()
 *
 * @Description: The top level driver for CURRENT SENSOR type's 'Control'
 *               function.The function implements logic to do SES control for an
 *               element object. The function is called for each of the Current
 *                Sensor element objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object
 *                      send by initiator.
 * @param PtrElem - The element object instance.
 *
 * @note This is just a test function.
 *
 *****************************************************************************/
void sesGenericControlCurrentSensorElement( U32 CntrlStatData,
                                            PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericStatusUpdateCurrentSensorElement()
 *
 * @Description: The top level driver for CURRENT SENSOR type's 'Status updating
 *               function. The function implements logic to do status update of
 *               an element object. The function is called by the periodic
 *               status updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 * @note This function is just for test.
 *
 *****************************************************************************/
void sesGenericStatusUpdateCurrentSensorElement(PTR_SES_PROCESS_DESC PtrSESProcess,
                                                PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericThresholdInCurrentSensorElement()
 *
 * @Description: The top level driver for CURRENT SENSOR type's
 *               Threshold In function.The function implements
 *               logic to do SES Threshold In for an element
 *               object. The function is called for each of the
 *               Current Sensor element objects when Threshold
 *               In diagnostic page is requested.
 *
 * @param PtrThresholdInBuf - Pointer to Threshold status
 *                           element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericThresholdInCurrentSensorElement( PU8 PtrThresholdInBuf,
                                                PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericThresholdOutCurrentSensorElement()
 *
 * @Description: The top level driver for CURRENT SENSOR type's
 *               Threshold Out function.The function implements
 *               logic to perform SES Threshold out control
 *               request for an element object. The function is
 *               called for each of the Current Sensor element
 *               objects when Threshold out diagnostic page is
 *               received.
 *
 * @param PtrThresholdOutBuf - Pointer to Threshold out control
 *                           data for an element object.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericThresholdOutCurrentSensorElement( PU8 PtrThresholdOutBuf,
                                                 PTR_SES_ELEMENT_LIST PtrElem );


/**
 * @Name:  sesGenericInitializeUpsElement()
 *
 * @Description: The top level driver for UPS type's' Initialize' .
 *               function The function implements logic to do SES related
 *               initializations and creating the context data for the
 *               element object.
 *               The function is called for each UPS element object.
 *
 * @param PtrData - The manufacturing configuration data for this element
 *                 object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_SUCCESS
 * @retval SES_PARSER_NO_MEM
 *
 * @note This is just a test function. It has multiple returns.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeUpsElement( PU8 PtrData,
                                                  PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericControlUpsElement()
 *
 * @Description: The top level driver for UPS type's 'Control'
 *               function.The function implements logic to do SES control for an
 *               element object. The function is called for each of the UPS
 *               element objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object
 *                      send by initiator.
 * @param PtrElem - The element object instance.
 *
 * @note This is just a test function.
 *
 *****************************************************************************/
void sesGenericControlUpsElement( U32 CntrlStatData,
                                  PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericStatusUpdateUpsElement()
 *
 * @Description: The top level driver for UPS type's 'Status updating
 *               function. The function implements logic to do status update of
 *               an element object. The function is called by the periodic
 *               status updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 * @note This function is just for test.
 *
 *****************************************************************************/
void sesGenericStatusUpdateUpsElement( PTR_SES_PROCESS_DESC PtrSESProcess,
                                       PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericThresholdInUpsElement()
 *
 * @Description: The top level driver for UPS type's
 *               Threshold In function.The function implements
 *               logic to do SES Threshold In for an element
 *               object. The function is called for each of the
 *               UPS element objects when Threshold
 *               In diagnostic page is requested.
 *
 * @param PtrThresholdInBuf - Pointer to Threshold status
 *                           element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericThresholdInUpsElement( PU8 PtrThresholdInBuf,
                                      PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericThresholdOutUpsElement()
 *
 * @Description: The top level driver for UPS type's
 *               Threshold Out function.The function implements
 *               logic to perform SES Threshold out control
 *               request for an element object. The function is
 *               called for each of the UPS element
 *               objects when Threshold out diagnostic page is
 *               received.
 *
 * @param PtrThresholdOutBuf - Pointer to Threshold out control
 *                           data for an element object.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericThresholdOutUpsElement( PU8 PtrThresholdOutBuf,
                                       PTR_SES_ELEMENT_LIST PtrElem );


/**
 * @Name:  sesGenericInitializeConnectorElement()
 *
 * @Description: The top level driver for CONNECTOR type's
 *             'Initialize' function. The function implements
 *             logic to do SES related initializations and
 *             creating the context data for the element object.
 *             The function is called for each of the CONNECTOR
 *             element objects.
 *
 * @param PtrData - The manufacturing configuration data for
 *                this element object.
 * @param PtrElem - The element object instance.
 *
 * @retval SES_PARSER_NO_MEM - Unable to make context info
 * @retval SES_PARSER_SUCCESS - Successful initialization.
 *
 *****************************************************************************/
SES_PARSER_STATUS sesGenericInitializeConnectorElement( PU8 PtrData,
                                          PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericControlConnectorElement()
 *
 * @Description: The top level driver for CONNECTOR type's
 *             'Control' function. The function implements logic
 *             to do SES control for an element object. The
 *             function is called for each of the CONNECTOR
 *             element objects when the 'select' bit = 1.
 *
 * @param CntrlStatData - The control data of the element object
 *                      send by initiator.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericControlConnectorElement( U32 CntrlStatData,
                                        PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesGenericStatusUpdateConnectorElement()
 *
 * @Description: The top level driver for CONNECTOR
 *             type's 'Status updating' function. The function
 *             implements logic to do status update of an
 *             element object. The function is called by the
 *             periodic status updation thread.
 *
 * @param PtrSESProcess - Pointer to the SES process instance for this element.
 * @param PtrElem - The element object instance.
 *
 *****************************************************************************/
void sesGenericStatusUpdateConnectorElement( PTR_SES_PROCESS_DESC PtrSESProcess,
                                             PTR_SES_ELEMENT_LIST PtrElem );

/**
 * @Name:  sesIsElementAccessible()
 *
 * @Description: This top-level driver function shall be linked to every element.
 *               It shall check if the given element is accessible for the
 *               current request. As of now, only zoning check is done; it is
 *               checked if the phy to which the element is connected is
 *               accessible to the given zone group. For internal elements (which
 *               are not phy connected) this function shall simply return TRUE
 *               for now. In future, if SAS based address spoofing is introduced,
 *               further checks can be done in case of internal elements.
 *
 * @param PtrElement - SES element for which the access is to be checked.
 *
 * @retval TRUE if the SES element is accessible as per zoning config or
 *              if the SES element is an internal (not phy connected) element.
 * @retval FALSE if the SES element is not accessible as per zoning config.
 *
 ******************************************************************************/
BOOL sesIsElementAccessible( PTR_SES_ELEMENT_LIST PtrElement );

#endif /** SES_ELEMENT_TOP_LEVEL_DRIVER_H */
