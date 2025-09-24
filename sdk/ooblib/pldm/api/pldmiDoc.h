/**
 * @file pldmiDoc.h
 *
 * @brief Additional text for PLDM modularization API documentation
 *
 * @copyright Copyright 2019-2020 Broadcom.  Broadcom Confidential, all rights
 *            reserved.
 *
 */

/**
 * @mainpage Overview
 * This document defines PLDM modularization APIs for a management device within
 * a platform management subsystem. PLDM base protocol and PLDM applications
 * written based on PLDM modularization APIs will be reusable across
 * platforms (IT/MR/PCIe switch etc).
 * APIs includes:
 * - Interfaces for PLDM Module initialization at the start of the day.
 * - Interfaces for Firmware Services.
 * - Interfaces between PLDM base module and MCTP module.
 * - Interfaces between PLDM base module and PLDM Applications.
 * - Interfaces between PLDM Applications and Firmware,
 * @note Avenger Design Philosophy (Firmware Design Philosophy.docx - Revision D) has been followed
 *       for naming conventions.
 *
 * @image html pldm_modularization_overview.png "PLDM Modularization Overview"
 * @image rtf pldm_modularization_overview.png "PLDM Modularization Overview"
 * @image latex pldm_modularization_overview.png "PLDM Modularization Overview"
 *
 * PLDM modularization APIs have been designed based on following principles:
 * - Entire MCTP message with PLDM payload received over PCIe will be processed
 *   in three modules (three layers)- MCTP Module, PLDM base Module and PLDM
 *   Application module. Each Module will process specific part of the message
 *   and forward the remaining part to next Module.
 * - Inter-module communication will take place using clearly defined interfaces.
 *   No module will access the private data structures of other modules. There
 *   won’t be any common command context that can be used across the modules.
 *   Each module will have to maintain its own command context if required.
 *
 * @page page1 Limitation
 * - Current PLDM modularization framework doesn’t provides any direct APIs between two PLDM
 *   Applications. Current framework doesn’t put any restriction for such APIs as well. Based
 *   on the requirement APIs between two PLDM Applications can be designed.
 *
 * @page page2 PLDM Modules Initialization
 *          PLDM modules (PLDM Base modules and Applications) shall be initialized
 *          during the OOB (out of band management) module initialization of the
 *          specific Platforms (MR/IT/PCIE Switch). All PLDM modules should be
 *          initialized by firmware before it starts accepting any MCTP messages.
 *
 * @section section1 Generic Steps for Module Initialization
 *          PLDM Base Module and PLDM application will provide interfaces for
 *          initialization. Generic steps to initialize any PLDM module should be as follows:
 *          - Each module implements an API that takes initialization parameters as inputs
 *            and provides its memory requirement as outputs. Firmware will pass in
 *            initialization parameters to the API and get the memory requirement of
 *            the module. It is the responsibility of the firmware to collect all
 *            initialization parameters for all PLDM modules.
 *          - Firmware allocates memory as per the requirements specified by the module.
 *          - Each module implements an API that takes initialization parameters and allocated
 *            required memory as inputs and initializes the module. Firmware will call this
 *            API with all required parameters.
 *
 * @section section2 Module Initialization Order
 *          First PLDM Base module will be initialized (it includes PLDM control and Discovery also)
 *          followed by all other required PLDM applications. In case a PLDM Application has
 *          dependency on another PLDM Application, then independent PLDM Application shall
 *          be initialized before dependent PLDM Application. For example, say a firmware wants to initialize
 *          following PLDM Applications - Firmware update, Monitor and Control, RDE. Considering
 *          the fact that RDE has dependency on Monitor and Control followings are valid Initialization
 *          orders.
 *
 *          ORDER-1:
 *                  1. PLDM base module
 *                  2. PLDM Firmware Update
 *
 *          ORDER-2:
 *                  1. PLDM base module
 *                  2. PLDM Firmware Update
 *
 * @section section3  PLDM Base Module Initialization
 *           Initialization steps for PLDM base module will be as follows -
 *           - Firmware will gather all Initialization parameters of the module
 *             and fill in @ref PLDM_INIT_PARAMS.
 *           - It will call @ref pldmiMemReqGet() function to get the memory
 *             requirement of the module.
 *           - Firmware will allocate memory requirement specified by the module
 *             and fill in @ref PLDM_INIT_PARAMS.MemBaseAddr[].
 *           - Firmware will Call @ref pldmiInit() function to to initialize the module.
 *           - PLDM Base module regiter APIs to base MCTP layer using mctpiAppReg to establish
 *             communication between MCTP and PLDM Layer
 *           - After execution of above steps PLDM base module should be
 *             in operational state and should be able to accept any PLDM message.
 *
 */
