/**
 * @file mctpiDoc.h
 *
 * @brief Additional text for OOBLIB MCTP modularization API documentation
 *
 * @copyright Copyright 2019-2023 Broadcom.  Broadcom Confidential, all rights
 *            reserved.
 *
 */

#if F_OOB_LIB_I3C_SUPPORT
/**
 * @mainpage Overview
 * This document defines OOBLIB MCTP modularization APIs for a management device within
 * a platform management subsystem. All MCTP applications have to communicate with MCTP
 * layer using these MCTP modularization APIs
 *
 * APIs includes:
 * - Interfaces for MCTP Module initialization at the start of the day.
 * - Interfaces between MCTP Core and Transport Binding module (i.e I2C/I3C/PCIe)
 * - Interfaces between Transport Binding and Firmware (i.e I2C/I3C/PCIe)
 * - Interfaces between MCTP base and MCTP Applications.
 * - Interfaces between MCTP base and Firmware.
 * - Interfaces between MCTP base and OOB General services.
 * @note Avenger Design Philosophy (Firmware Design Philosophy.docx - Revision D) has been followed
 *       for naming conventions.
 *
 * @image html  ooblib2_modularization_overview.png "ooblib Modularization Overview"
 * @image rtf   ooblib2_modularization_overview.png "ooblib Modularization Overview"
 * @image latex ooblib2_modularization_overview.png "ooblib Modularization Overview"
 *
 * MCTP modularization APIs have been designed based on following principles:
 * - MCTP Module shall be designed and developed as per the modular approach/guidelines of OUT-OF-BAND Management
 *   Library (ooblib). Communication shall take place using cleanly defined interfaces between any two modules/sub-modules.
 * - Entire MCTP message with MCTP payload received over I2C/I3C/PCIe will be processed
 *   in three modules (three layers)- MCTP Transport Binding Module, MCTP Core Module and MCTP
 *   Application module. Each Module will process specific part of the message
 *   and forward the remaining part to next Module.
 * - Inter-module communication will take place using clearly defined interfaces.
 *   No module will access the private data structures of other modules. There
 *   won’t be any common command context that can be used across the modules.
 *   Each module will have to maintain its own command context if required.
 *
 * @page page1 Limitation
 * - Current ooblib modularization framework has been designed as a single threaded model.
 * - As per ooblib modularization framework, all message routing APIs are asynchronous. The module doesn’t implement any task scheduler, it import the service either from
 *   “oobutils” (module within ooblib) or from firmware. Either way “task scheduler” service is a must have requirement and without this, the module won’t function at all.
 * - MCTP Applications can queue multiple messages with MCTP Module to send it over a specific physical transport medium (I2C or I3C or PCIe VDM). MCTP module uses Disassembly
 *   Mechanism to send a message down the stack and it can dissemble only One Message per Physical Transport Medium at any point of time. This essentially serializes the
 *   message sending over a physical transport medium.
 * - MCTP Module supports for a mechanism to send the packet immediately on the physical medium inline to the function call to send time-critical packet faster. Though the
 *   mechanism is to send the packet immediately on the physical medium inline to the function call, it still expects explicit asynchronous communication for send completion of the message.
 * - Current ooblib modularization has been designed to support ONE interface per physical transport medium. Multiple Interfaces per physical transport medium may need more
 *   changes in design and implementation.
 * - I2C Transport layer sub-module doesn’t implement ARP and Fairness Arbitration. It can leverage the same if underlying I2C driver implement by a platform firmware.
 *
 * @page page2 MCTP Modules Initialization
 *          MCTP modules (MCTP Base modules and Applications) shall be initialized
 *          during the OOB (out of band management) module initialization of the
 *          specific Platforms (MR/IT/PCIE Switch). All MCTP modules should be
 *          initialized by firmware before it starts accepting any MCTP messages.
 *
 * @section section1 Generic Steps for Module Initialization
 *          MCTP Base Module and MCTP application will provide interfaces for
 *          initialization. Generic steps to initialize any MCTP module should be as follows:
 *          - Each module implements an API that takes initialization parameters as inputs
 *            and provides its memory requirement as outputs. Firmware will pass in
 *            initialization parameters to the API and get the memory requirement of
 *            the module. It is the responsibility of the firmware to collect all
 *            initialization parameters for all MCTP modules.
 *          - Firmware allocates memory as per the requirements specified by the module.
 *          - Each module implements an API that takes initialization parameters and allocated
 *            required memory as inputs and initializes the module. Firmware will call this
 *            API with all required parameters.
 *
 * @section section2  MCTP Module Initialization
 *           Initialization steps for MCTP module will be as follows -
 *           - Firmware will gather all Initialization parameters of the module
 *             and fill in @todo MCTP_INIT_PARAMS.
 *           - It will call @todo mctpiMemReqGet() function to get the memory
 *             requirement of the module.
 *           - Firmware will allocate memory requirement specified by the module
 *             and fill in @todo MCTP_INIT_PARAMS.MemBaseAddr[].
 *           - Firmware will Call @todo mctpiInit() function to to initialize the module.
 *           - Firmware will register all required functions that are used by
 *             MCTP base module for communication with Firmware Shim layer using
 *             @todo mctpiFwInterfaceReg() function.
 *           - After execution of above steps MCTP base module should be
 *             in operational state and should be able to accept any MCTP message.
 *
 * @section section3 MCTP Module Initialization Order
 *          MCTP Module executes following steps to initialize itself and for each step it implements a function.
 *
 *          ORDER:
 *           - Initialization of MCTP Core and Physical Transport Binding
 *           - Initialization of SMBus/I2C Transport Layer
 *           - Initialization of PCIe VDM Transport Layer
 *           - Initialization of I3C Transport Layer
 *           - Initialization of MCTP Control Message Handler
 */
#else
/**
 * @mainpage Overview
 * This document defines OOBLIB MCTP modularization APIs for a management device within
 * a platform management subsystem. All MCTP applications have to communicate with MCTP
 * layer using these MCTP modularization APIs
 *
 * APIs includes:
 * - Interfaces for MCTP Module initialization at the start of the day.
 * - Interfaces between MCTP Core and Transport Binding module (i.e I2C/PCIe)
 * - Interfaces between Transport Binding and Firmware (i.e I2C/PCIe)
 * - Interfaces between MCTP base and MCTP Applications.
 * - Interfaces between MCTP base and Firmware.
 * - Interfaces between MCTP base and OOB General services.
 * @note Avenger Design Philosophy (Firmware Design Philosophy.docx - Revision D) has been followed
 *       for naming conventions.
 *
 * @image html ooblib_modularization_overview.png "ooblib Modularization Overview"
 * @image rtf ooblib_modularization_overview.png "ooblib Modularization Overview"
 * @image latex ooblib_modularization_overview.png "ooblib Modularization Overview"
 *
 * MCTP modularization APIs have been designed based on following principles:
 * - MCTP Module shall be designed and developed as per the modular approach/guidelines of OUT-OF-BAND Management
 *   Library (ooblib). Communication shall take place using cleanly defined interfaces between any two modules/sub-modules.
 * - Entire MCTP message with MCTP payload received over I2C/PCIe will be processed
 *   in three modules (three layers)- MCTP Transport Binding Module, MCTP Core Module and MCTP
 *   Application module. Each Module will process specific part of the message
 *   and forward the remaining part to next Module.
 * - Inter-module communication will take place using clearly defined interfaces.
 *   No module will access the private data structures of other modules. There
 *   won’t be any common command context that can be used across the modules.
 *   Each module will have to maintain its own command context if required.
 *
 * @page page1 Limitation
 * - Current ooblib modularization framework has been designed as a single threaded model.
 * - As per ooblib modularization framework, all message routing APIs are asynchronous. The module doesn’t implement any task scheduler, it import the service either from
 *   “oobutils” (module within ooblib) or from firmware. Either way “task scheduler” service is a must have requirement and without this, the module won’t function at all.
 * - MCTP Applications can queue multiple messages with MCTP Module to send it over a specific physical transport medium (I2C or PCIe VDM). MCTP module uses Disassembly
 *   Mechanism to send a message down the stack and it can dissemble only One Message per Physical Transport Medium at any point of time. This essentially serializes the
 *   message sending over a physical transport medium.
 * - MCTP Module supports for a mechanism to send the packet immediately on the physical medium inline to the function call to send time-critical packet faster. Though the
 *   mechanism is to send the packet immediately on the physical medium inline to the function call, it still expects explicit asynchronous communication for send completion *   of the message.
 * - Current ooblib modularization has been designed to support ONE interface per physical transport medium. Multiple Interfaces per physical transport medium may need more
 *   changes in design and implementation.
 * - I2C Transport layer sub-module doesn’t implement ARP and Fairness Arbitration. It can leverage the same if underlying I2C driver implement by a platform firmware.
 *
 * @page page2 MCTP Modules Initialization
 *          MCTP modules (MCTP Base modules and Applications) shall be initialized
 *          during the OOB (out of band management) module initialization of the
 *          specific Platforms (MR/IT/PCIE Switch). All MCTP modules should be
 *          initialized by firmware before it starts accepting any MCTP messages.
 *
 * @section section1 Generic Steps for Module Initialization
 *          MCTP Base Module and MCTP application will provide interfaces for
 *          initialization. Generic steps to initialize any MCTP module should be as follows:
 *          - Each module implements an API that takes initialization parameters as inputs
 *            and provides its memory requirement as outputs. Firmware will pass in
 *            initialization parameters to the API and get the memory requirement of
 *            the module. It is the responsibility of the firmware to collect all
 *            initialization parameters for all MCTP modules.
 *          - Firmware allocates memory as per the requirements specified by the module.
 *          - Each module implements an API that takes initialization parameters and allocated
 *            required memory as inputs and initializes the module. Firmware will call this
 *            API with all required parameters.
 *
 * @section section2  MCTP Module Initialization
 *           Initialization steps for MCTP module will be as follows -
 *           - Firmware will gather all Initialization parameters of the module
 *             and fill in @todo MCTP_INIT_PARAMS.
 *           - It will call @todo mctpiMemReqGet() function to get the memory
 *             requirement of the module.
 *           - Firmware will allocate memory requirement specified by the module
 *             and fill in @todo MCTP_INIT_PARAMS.MemBaseAddr[].
 *           - Firmware will Call @todo mctpiInit() function to to initialize the module.
 *           - Firmware will register all required functions that are used by
 *             MCTP base module for communication with Firmware Shim layer using
 *             @todo mctpiFwInterfaceReg() function.
 *           - After execution of above steps MCTP base module should be
 *             in operational state and should be able to accept any MCTP message.
 *
 * @section section3 MCTP Module Initialization Order
 *          MCTP Module executes following steps to initialize itself and for each step it implements a function.
 *
 *          ORDER:
 *           - Initialization of MCTP Core and Physical Transport Binding
 *           - Initialization of SMBus/I2C Transport Layer
 *           - Initialization of PCIe VDM Transport Layer
 *           - Initialization of MCTP Control Message Handler
 *
 */
#endif