/**
 * @file pldmFwUpdtiDoc.h
 *
 * @brief Additional text for PLDM modularization API documentation
 *
 * @copyright Copyright 2019-2020 Broadcom.  Broadcom Confidential, all rights
 *            reserved.
 *
 */

/**
 * @mainpage Overview
 * This document defines APIs for communication of PLDM Firmware Update application with its corresponding shim layer.
 * PLDM FW Update application written based on PLDM modularization APIs.
 * APIs includes:
 * - Interfaces for PLDM Firmware Update application initialization at the start of the day.
 * - Interfaces between PLDM Firmware Update application and its corresponding Shim layer.
 * @note Avenger Design Philosophy (Firmware Design Philosophy.docx - Revision D) has been followed
 *       for naming conventions.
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
 * @section section2 PLDM Firmware Update Module Intiatization
 *           Initialization steps for PLDM Firmware Update module will be as follows -
 *           - Firmware will gather all Initialization parameters of the
 *             module and fill in @ref PLDM_FW_UPDT_INIT_PARAMS.
 *           - It will call @ref pldmFwUpdtiMemReqGet() function to
 *             get the memory requirement of the module.
 *           - Firmware will allocates memory requirement specified by
 *             the module and fill in @ref PLDM_FW_UPDT_INIT_PARAMS.MemBaseAddr[].
 *           - Firmware will call @ref pldmFwUpdtiInit() function to initialize the module.
 *           - As a part of module initialization PLDM Firmware Update module shall
 *             call pldmiAppReg() to register itself with PLDM base module.
 *           - Finally Firmware will call @ref pldmFwUpdtiFwInterfaceReg() function
 *             to register the Firmware interfaces with the module. These interfaces
 *             will be used by PLDM Firmware Update module to send out specific
 *             instruction to Firmware or get specific data from it.
 *           - After execution of above steps PLDM Fw Update module should be in
 *             operational state and should be able to accept any PLDM Fw Update message
 *             if @ref PLDM_FW_UPDT_INIT_PARAMS.NumFwDwnld is greater than zero
 *             (see below note section).
 *
 *            @note Initialization parameter @ref PLDM_FW_UPDT_INIT_PARAMS.NumFwDwnld
 *                  tells number of simultaneous Firmware download that the module
 *                  shall support.If NumFwDwnld = 0, the module will ask for minimum
 *                  memory at SOD to initialize itself in listening mode. In listening mode
 *                  it will register it-self with PLDM base module and store
 *                  PLDMAPP_FIRMWARE_INTERFACE but won't have necessary infrastructure
 *                  to support a Firmware download process. It will allocate memory from
 *                  heap and initialize necessary infrastructure upon receiving the first
 *                  PLDM request message that instructs to start a download process. It
 *                  will free all memory allocated from heap and go back to listening
 *                  mode upon successful completion of the download process or aborting
 *                  the download process, and wait for next cycle to start. This approach
 *                  will help to optimize memory usage but complete functional aspect depends
 *                  on availability of run-time memory.
 */
