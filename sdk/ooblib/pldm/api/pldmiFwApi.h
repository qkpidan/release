/**
 * @file pldmiFwApi.h
 *
 * @brief Interfaces Between PLDM base module and Firmware.
 *
 * @details This file contains interface and data structure definition between PLDM
 *          module and Firmware.
 *
 *
 * @copyright Copyright 2019-2020 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _PLDM_FW_API_H
#define _PLDM_FW_API_H

/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */

/*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */

#pragma pack(1)

/**
 * @addtogroup pldmModuelInit
 * @{
 */
/**
 * @brief The PLDM_MEMORY enumeration creates a definition for each memory
 *        block that needs to be allocated for PLDM base module. These
 *        enumeration values are used as an index into the
 *        PLDM_MEM_REQUIRED.MemRequired and PLDM_INIT_PARAMS.MemBaseAddr
 *        arrays to correlate the entries.
 */
typedef enum _PLDM_MEMORY
{
    PLDM_MEMORY_MSG_CTX,                 /**< Store information for PLDM message context. */
    PLDM_MEMORY_PLDM_TERMINUS_INFO,      /**< Pre-allocate memory to store PLDM terminus.*/
    PLDM_MEMORY_OUTB_REQ_MSG_FRAME,      /**< Pre-allocate memory for PLDM OutBound message frames to be used by PLDM application.*/
    PLDM_MEMORY_OUTB_RESP_MSG_FRAME,     /**< Pre-allocate memory for PLDM OutBound message frames to be used by PLDM application.*/
    PLDM_MEMORY_INB_MSG_FRAME,           /**< Pre-allocate memory for PLDM InBound message frames to be used by PLDM application.*/
    PLDM_MEMORY_ERROR_MSG_FRAME,         /**< Pre-allocate memory for PLDM Error message frames to be used by PLDM application. */
    PLDM_MEMORY_PLDM_APP_INFO,           /**< Pre-allocate memory to store registered PLDM  App Info.*/
    PLDM_MEMORY_FOR_CTRL_DISC_MODULE,    /**< Memory required for Control and Discovery Module.*/
    PLDM_MEMORY_PLDM_TRANSPORT_BINDING,  /**< Memory required for PLDM Transport Binding Layer.*/
    PLDM_MEMORY_OTHERS,                  /**< Miscellaneous purpose.*/
    PLDM_MEMORY_COUNT,
} PLDM_MEMORY;

/**
 * @brief PLDM_INIT_PARAMS structure is used to pass in all initialization
 *        parameters to PLDM base module.
 *
 * @note All initialization parameters for PLDM modules need to pass in the
 *       pldmiInit() function during SOD.
 */
typedef struct _PLDM_INIT_PARAMS
{
    /** Maximum number of PLDM terminus that can communicate with
     *  PLDM base module at any point of time.*/
    PLDM_U8   MaxNumPldmTerminus;
    /** Number of supported PLDM Applications. NumSupportedApp should
     *  not be more than @ref PLDM_MAX_APP.*/
    PLDM_U8   NumSupportedApp;
    PLDM_U8   MaxInbReqPerTerminus;  /**< Max Number of InBound Req Per Terminus */
    PLDM_U8   MaxOutbReqPerTerminus; /**< Max Number of OutBound Per Terminus */
    PLDM_U16  MaxInbMsgSize;         /**< Max Size of InBound Message (Assembly Msg Size) */
    /** Information for all PLDM Applications that PLDM base module will support.
     *  First (PldmSupportedApp -1) entries are valid in the array.*/
    PLDM_APP_INFO PldmSupportedApp[PLDM_MAX_APP];
    /** An array of 32-bit addresses for the memory blocks allocated for the PLDM
     *  base module, based on the requirements provided in the call to
     *  pldmiMemReqGet(). The array is indexed by the PLDM_MEMORY
     *  enumeration, and it has the PLDM_MEMORY_COUNT number of entries.  All
     *  allocated memory blocks must be zero initialized before calling
     *  PldmInit().*/
    PLDM_U32 MemBaseAddr[PLDM_MEMORY_COUNT];
} PLDM_INIT_PARAMS, *PTR_PLDM_INIT_PARAMS;

/**
 * @brief The PLDM_MEM_REQUIRED_ENTRY structure defines the size of a memory
 *        block, in bytes, and the required attributes of the memory block. The
 *        following table defines this structure. */
typedef struct _PLDM_MEM_REQUIRED_ENTRY
{
    /** Union of field attributes and DWord access. */
    union
    {
        struct
        {
            PLDM_U32   Size            :24;  /**< The size of a memory block, in bytes. */
            PLDM_U32   Attributes      : 8;  /**< Specifies the speed and type of memory */
                                             /**< needed using the PLDM_MEM_ATTRIBUTE defines. */
        } bits;
        PLDM_U32 Dword;
    } u;
} PLDM_MEM_REQUIRED_ENTRY, *PTR_PLDM_MEM_REQUIRED_ENTRY;

/**
 * @brief The PLDM_MEM_REQUIRED structure contains an array of elements of
 *        type PLDM_MEM_REQUIRED_ENTRY that specifies the size and attributes
 *        of the memory blocks that the PLDM base module needs to allocate.
 *        The PLDM_MEMORY enumeration indexes this array, with the NumEntries
 *        field indicating the number of entries in the array.
 */
typedef struct _PLDM_MEM_REQUIRED
{
    /** Number of entries in the MemoryRequired array. */
    PLDM_U32                     NumEntries;
    /** An array of descriptions of memory blocks that the PLDM base module must allocate.
     *  Each entry is of type PLDM_MEM_REQUIRED_ENTRY. */
    PLDM_MEM_REQUIRED_ENTRY MemRequired[PLDM_MEMORY_COUNT];
} PLDM_MEM_REQUIRED, *PTR_PLDM_MEM_REQUIRED;

/*******************************************************************************
 * Public function prototypes from associated C files                          *
 *******************************************************************************
 */

/**
 * @brief      pldmiMemReqGet() is an API for Firmware to get the memory
 *             requirements of PLDM base module.
 * @details    This function informs the Firmware about memory requirements of
 *             PLDM base module. It uses the initialization parameters passed
 *             in (PtrPldmInitParams) to calculate the total size of each required
 *             memory block and passes it to the Firmware in PtrPldmMemReq
 *             (@ref PLDM_MEM_REQUIRED). If Firmware can not allocates required
 *             memory, then it will call this function again with different initialization
 *             parameters.
 * @note       Firmware should call this function at start of the day (SOD) and before
 *             it calls pldmiInit().
 * @param[in]  PtrPldmInitParams is pointer to @ref PLDM_INIT_PARAMS
 *             structure that contains all initialization parameters for PLDM
 *             base module.
 * @param[out] PtrPldmMemReq is pointer to @ref PLDM_MEM_REQUIRED structure that
 *             contains an array of elements (of type @ref PLDM_MEM_REQUIRED_ENTRY)
 *             that details the size and attributes of the various memory blocks
 *             that the Firmware needs to allocate. The @ref PLDM_MEMORY enumeration
 *             indexes this array.
 * @retval     PLDM_STATUS_OK (@ref PLDM_STATUS)
 */
PLDM_STATUS pldmiMemReqGet(PTR_PLDM_INIT_PARAMS PtrPldmInitParams, PTR_PLDM_MEM_REQUIRED PtrPldmMemReq);

/**
 * @brief     pldmiInit() is an API for Firmware to Initialize the PLDM base module
 *            and PLDM Control and Discovery Module and brings these modules to
 *            operational state.
 * @details   This function setups all required infrastructure for PLDM base module.
 * @note      Firmware should calls this function to initialize PLDM base module
 *            before it starts accepting any MCTP messages.
 * @param[in] PtrPldmInitParams is a pointer to @ref PLDM_INIT_PARAMS structure that
 *            contains all initialization parameters of PLDM base module, an array of base
 *            addresses. The array of base addresses are for the memory blocks
 *            requested in the @ref PLDM_MEM_REQUIRED structure. It is indexed by
 *            the same PLDM_MEMORY enumeration.
 * @retval    PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval    PLDM_STATUS_INIT_MODULE_FAILED (@ref PLDM_STATUS)
 */
PLDM_STATUS pldmiInit(PTR_PLDM_INIT_PARAMS PtrPldmInitParams);

/**
 * @brief      pldmiAppInfoGet() is an API for Firmware to get PLDM Control and
 *             Discovery module specific information.
 * @details    Firmware will call this function at the start of the day to get
 *             PLDM Control and Discovery module specific information like -
 *              - Pldm message type that the PLDM Application implements
 *              - Number of request messages that the PLDM Application can initiate
 *                at any point of time.
 *              - Number of request messages that the PLDM Application module needs
 *                to process at any point of time.
 *              - Maximum Pldm request message size that the PLDM Application
 *                can initiates.
 *              - Maximum Pldm response message size that the PLDM Application
 *                may need to prepare.
 * @param[out] PtrPldmAppInfo is a pointer to @ref PLDM_APP_INFO that contains
 *             information specific to PLDM Application.
 * @note       Firmware needs to retrieve these information before it initializes
 *             PLDM base module and pass in these information to PLDM base module
 *             at module initialization time. PLDM base module will use these information
 *             to build basic infrastructure.
 * @retval     PLDM_STATUS_OK (@ref PLDM_STATUS)
 * @retval     PLDM_STATUS_ERROR (@ref PLDM_STATUS)
 */
PLDM_STATUS pldmiAppInfoGet(PTR_PLDM_APP_INFO PtrPldmAppInfo);

#pragma pack()


/** @} pldmModuelInit*/
#endif // _PLDM_FW_API_H

