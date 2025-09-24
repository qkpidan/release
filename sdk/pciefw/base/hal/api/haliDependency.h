/***************************************************************************
 *                                                                         *
 *  (c) 2010-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliDependency.h
 *          Title:  HAL module dependency APIs
 *     Programmer:  Abhijeet Aphale
 *  Creation Date:  February 15, 2010
 *
 *  Version History
 *  ---------------
 *
 *  Date        Who   Description
 *-----------------------------------------------------------------------------
 *  02/20/24    KS    DCSG01661715: Remove oem POST dependency checks 
 *                                  for disabled tests
 *  05/24/19    PU    PEXSW-1203: Add doxygen module description.
 *  03/01/18    BP    SCGCQ01581467: Removed unused definitions.
 *  05/10/17    DJG   SCGCQ01332193: Restored NetX and Telnet server support.
 *  12/16/16    BH    SCGCQ01218680: Added SHA defines, needed for secure
 *                    boot support.
 *  08/29/16    BP    SCGCQ01170352: Minor doxygen corrections.
 *  06/29/16    BP    SCGCQ01043991: Removed unused dependencies for XMEM/SAS.
 *  06/07/16    KAM   SCGCQ01040605: Remove port layer code
 *  03/31/16    BP    SCGCQ01046333: Removed SSPT defines.
 *  11/18/14    GF    SCGCQ00787410: Removed FCS.
 *  09/12/14    KAM   SCGCQ00720764: Added coredump dependencies.
 *  08/13/14    SVN   SCGCQ00738755: Copyright header updated.
 *  09/24/13    DJG   Added DFE Tuning Thread dependencies.
 *  07/19/13    AKS   ER SCGCQ00418657: Updated doxygen documentation.
 *  03/16/13    KAM   Added STPI id and dep list (SCGCQ00380923)
 *  02/16/12    KAM   Added power management id and dep list
 *  02/06/12    JAM   Updated dependencies for SpinUpControl module. Used word
 *                    HALI_DEP_SPINUP_ID instead of HALI_DEP_SPINUP_CNTL_ID.
 *  12/12/11    MPB   SCGCQ00223892: Added USB HOST and USB OTG dependencies.
 *  09/19/11    KP    Updated dependencies for ADC module.
 *  06/03/11    SBK   SCGCQ00200556: Updated for COBRA.
 *  05/23/11    VCP   SCGCQ00180346: Added HALI_DEP_PHY_REMAP_ID to broadcast
 *                    dependency list.
 *  03/28/11    DC    Removed SES from the dependency list of other modules,
 *                    as SES is an optional component in the FW, hence we cannot
 *                    have any dependency checks on it. (SCGCQ00184072)
 *  03/24/11    DJG   Removed references and definitions of
 *                    HALI_DEP_PHY_TXRX_POLARITY_ID.
 *  03/23/11    DJG   Changed HALI_DEP_MEGAW_ID to HALI_DEP_SERDES_ID.
 *  02/24/11    HJ    Removed the #include of the haliApi.h file, as it was causing
 *                    a circular reference which is not correct. (SCGCQ00172401)
 *  02/18/11    TLV   Added TRNG
 *  12/16/10    SR    Added USB CDC and USB-CLI Support SCGCQ00170171
 *  11/19/10    DC    Added new APIs to synchronise threads with end of
 *                    FW initialization. (SCGCQ00147742)
 *  10/20/10    DC    Made changes to include this file in doxygen documentation
 *                    (SCGCQ00160912)
 *  08/19/10    DC    Added API to check module is initialized. (SCGCQ00147739)
 *  05/27/10    DC    Added HALI_DEP_LOGGING_ID to TCP IP dependency list.
 *                    (SCGCQ00098241, SCGCQ00098240)
 *  02/15/10    ASA   Initial version
 *
 * Description
 * ------------
 *  This file contains API for managing the inter module initialization
 *  dependencies.
 *
 *-----------------------------------------------------------------------------
 */


#ifndef __HALI_DEPENDENCY_H__
#define __HALI_DEPENDENCY_H__

/** @addtogroup haliDependency Module Dependency API
 *
 *  Module Dependency API provides support for managing inter-module initialization dependencies.
 *
 *  @{ */


/* HAL Module IDs */
#define HALI_DEP_DYNA_MEM_ID                ((0x0000000000000001ull) <<  0)
#define HALI_DEP_UART_ID                    ((0x0000000000000001ull) <<  1)
#define HALI_DEP_FLASH_ID                   ((0x0000000000000001ull) <<  2)
#define HALI_DEP_CFG_PAGE_MGMT_ID           ((0x0000000000000001ull) <<  3)
#define HALI_DEP_ISWTI_ID                   ((0x0000000000000001ull) <<  4)
#define HALI_DEP_TRACING_ID                 ((0x0000000000000001ull) <<  5)
#define HALI_DEP_LOGGING_ID                 ((0x0000000000000001ull) <<  6)
#define HALI_DEP_MFG_INFO_ID                ((0x0000000000000001ull) <<  7)
#define HALI_DEP_HEARTBEAT_ID               ((0x0000000000000001ull) <<  8)
#define HALI_DEP_POST_SERIAL_ID             ((0x0000000000000001ull) <<  9)
#define HALI_DEP_POST_WDT_ID                ((0x0000000000000001ull) << 10)
#define HALI_DEP_POST_INTR_ID               ((0x0000000000000001ull) << 11)
#define HALI_DEP_POST_PHY_ID                ((0x0000000000000001ull) << 12)
#define HALI_DEP_POST_ISTWI_ID              ((0x0000000000000001ull) << 13)
#define HALI_DEP_OEM_POST_ID                ((0x0000000000000001ull) << 14)
#define HALI_DEP_SES_ID                     ((0x0000000000000001ull) << 15)
#define HALI_DEP_CLI_ID                     ((0x0000000000000001ull) << 16)
#define HALI_DEP_CLI_UART_ID                ((0x0000000000000001ull) << 17)
#define HALI_DEP_TCPIP_ID                   ((0x0000000000000001ull) << 18)
#define HALI_DEP_CLI_TELNET_ID              ((0x0000000000000001ull) << 19)
#define HALI_DEP_WDT_THREAD_ID              ((0x0000000000000001ull) << 20)
#define HALI_DEP_TRNG_ID                    ((0x0000000000000001ull) << 21)
#define HALI_DEP_SHA_ID                     ((0x0000000000000001ull) << 22)
#define HALI_DEP_LED_ID                     ((0x0000000000000001ull) << 23)
#define HALI_DEP_ADC_ID                     ((0x0000000000000001ull) << 24)
#define HALI_DEP_COREDUMP_ID                ((0x0000000000000001ull) << 25)

/* Hali Module dependency defines */
#define HALI_DEP_NO_DEPENDENCY                              (0ull)
#define HALI_DEP_SYNC_FW_INIT_COMPLETE_EVT                  (1ul)
#define HALI_DEP_DYNA_MEM_DEPENDENCY_LIST                   ( HALI_DEP_NO_DEPENDENCY )
#define HALI_DEP_UART_DEPENDENCY_LIST                       ( HALI_DEP_DYNA_MEM_ID )
#define HALI_DEP_FLASH_DEPENDENCY_LIST                      ( HALI_DEP_NO_DEPENDENCY )
#define HALI_DEP_CFG_PAGE_MGMT_DEPENDENCY_LIST              ( HALI_DEP_FLASH_ID )
#define HALI_DEP_ISWTI_DEPENDENCY_LIST                      ( HALI_DEP_DYNA_MEM_ID )
#define HALI_DEP_TRACING_DEPENDENCY_LIST                    ( HALI_DEP_DYNA_MEM_ID )

#define HALI_DEP_LOGGING_DEPENDENCY_LIST                    ( HALI_DEP_DYNA_MEM_ID              |\
                                                              HALI_DEP_FLASH_ID )

#define HALI_DEP_MFG_INFO_DEPENDENCY_LIST                   ( HALI_DEP_NO_DEPENDENCY )

#define HALI_DEP_HEARTBEAT_DEPENDENCY_LIST                  ( HALI_DEP_DYNA_MEM_ID )

#define HALI_DEP_OEM_POST_DEPENDENCY_LIST                   ( HALI_DEP_POST_INTR_ID )

#ifdef ATLAS2_CHECK_LATER
#define HALI_DEP_SES_DEPENDENCY_LIST                        ( HALI_DEP_DYNA_MEM_ID              |\
                                                              HALI_DEP_CFG_PAGE_MGMT_ID )       |\
                                                              HALI_DEP_LED_ID )
#else
#define HALI_DEP_SES_DEPENDENCY_LIST                        ( HALI_DEP_DYNA_MEM_ID              |\
                                                              HALI_DEP_CFG_PAGE_MGMT_ID )
#endif

#define HALI_DEP_CLI_DEPENDENCY_LIST                        ( HALI_DEP_DYNA_MEM_ID )

#define HALI_DEP_CLI_UART_DEPENDENCY_LIST                   ( HALI_DEP_DYNA_MEM_ID              |\
                                                              HALI_DEP_UART_ID                  |\
                                                              HALI_DEP_CLI_ID )

#define HALI_DEP_TCPIP_DEPENDENCY_LIST                      ( HALI_DEP_DYNA_MEM_ID              |\
                                                              HALI_DEP_CFG_PAGE_MGMT_ID         |\
                                                              HALI_DEP_LOGGING_ID )

/*
 * NOTE: There is no separate module-id for TELNET. There is a module id for the
 *  network  stack  (HALI_DEP_TCPIP_ID).  When this module is available, we
 *  know that we can create a TELNET server as per our need.
 */
#define HALI_DEP_CLI_TELNET_DEPENDENCY_LIST                 ( HALI_DEP_TCPIP_ID                 |\
                                                              HALI_DEP_CLI_ID )

/** Dependency list for watchdog thread. */
#define HALI_DEP_WDT_THREAD_DEPENDENCY_LIST                 ( HALI_DEP_DYNA_MEM_ID              |\
                                                              HALI_DEP_COREDUMP_ID )

/** Dependency list for secure hash algorithm. */
#define HALI_DEP_SHA_DEPENDENCY_LIST                        ( HALI_DEP_DYNA_MEM_ID )
/** Dependency list for true random number generator. */
#define HALI_DEP_TRNG_DEPENDENCY_LIST                       ( HALI_DEP_DYNA_MEM_ID )
/** Dependency list for analog to digital converter. */
#define HALI_DEP_ADC_DEPENDENCY_LIST                        ( HALI_DEP_DYNA_MEM_ID )

/** Dependency list for LED. */
#define HALI_DEP_LED_DEPENDENCY_LIST                        ( HALI_DEP_DYNA_MEM_ID              |\
                                                              HALI_DEP_CFG_PAGE_MGMT_ID )

/** Dependency list for coredump. */
#define HALI_DEP_COREDUMP_DEPENDENCY_LIST                   ( HALI_DEP_DYNA_MEM_ID )


/** Enumeration of return status that this API set can return */
typedef enum _HALI_DEP_STATUS_
{
    HALI_DEP_STATUS_SUCCESS = 0, /**< status successful*/
    HALI_DEP_NULL_PARAM, /**< NULL parameter*/

}HALI_DEP_STATUS;
/**
 *  Module ID is a 64 bit number with a single bit set to 1. The bit position
 *  uniquely identifies a module.
 */
#define HALI_DEP_MODULE_ID unsigned long long

/**
 *  The Dependency list is a 64 bit number. Each bit in this 64 bit number
 *  uniquely identifies a module. The collection of bits in dependency list
 *  identifies the collection of modules that a module is dependent on.
 *
 *  The Dependency list can also be conceived to be a ORed bitmask of various
 *  module IDs.
 */
#define  HALI_DEP_MODULE_DEPENDENCY_LIST unsigned long long

/* Forward declaration of  HALI_DEP_CONTEXT*/
typedef struct HALI_DEP_CONTEXT HALI_DEP_CONTEXT;
typedef HALI_DEP_CONTEXT* PTR_HALI_DEP_CONTEXT;

/**
 * For scalability, defining the type for Event flags bitmaps to be used
 * by the haliDepSync API. This can be defined to be of type U64 in
 * future if needed.
 */
typedef  U32  HALI_DEP_SYNC_EVENT_FLAGS;


/**
 *
 * @Name: HALI_FUNC_PTR_DEP_FAILURE_CALLBACK ()
 *
 * @Description: This is a callback function that OEM must implement and
 *   register with the "HAL dependency check" module. This callback function
 *   is called whenever a module fails its dependency check at the time of
 *   module initialization. Behavior of the platform unpon dependency check
 *   failure is implemented in this function.
 *
 * @param PtrContext : Pointer to the HALI_DEP_CONTEXT structure that holds the
 *   current bit mask of initialized modules.
 *
 * @param Module : The bitmask identifying the module that failed its
 *               initialization check.
 *
 * @param ExpectedDependencyList : The dependency list of the Module. Each bit
 *                               that is set in this bitmask identifies the
 *                               module that the "Module" is dependent on.
 */
typedef void( * HALI_FUNC_PTR_DEP_FAILURE_CALLBACK ) ( PTR_HALI_DEP_CONTEXT PtrContext,
                                                       HALI_DEP_MODULE_ID Module,
                                                       HALI_DEP_MODULE_DEPENDENCY_LIST ExpectedDependencyList );


/**
 * HALI_DEP_CONTEXT is the context. An instance of this structure is necessary to
 * manage the intermodule dependencies for a subsystem.
 */
struct HALI_DEP_CONTEXT
{
    /** Module name string. */
    U8 Identification[4];
    /** List of initialized modules. */
    HALI_DEP_MODULE_DEPENDENCY_LIST InitializedModuleList;
    /**
      * This callback function is called whenever a module fails its dependency
      * check at the time of module initialization.
      */
    HALI_FUNC_PTR_DEP_FAILURE_CALLBACK Callback;
    /**
     * Event group to synchronise threads with completion of modules, it
     * depends upon.
     */
    HALI_OS_HANDLE SyncEventGroup;
};

/**
 *
 * @Name: haliDepGetHalDependencyContext()
 *
 * @Description: This function returns the context of HALI_DEP_INFO structure
 *             that is maintained inside HAL to manage the interdependencies
 *             of the SDK modules.
 *
 * @return PTR_HALI_DEP_CONTEXT - Pointer to the dependency context maintained
 *         within HAL for HAL module dependency check during initialization.
 */
PTR_HALI_DEP_CONTEXT haliDepGetHalDependencyContext( void );

/**
 *
 * @Name: haliDepRegisterDependencyFailureCallback()
 *
 * @Description: This function registers a failure handler callback function for
 *             a Context. As part of initialization sequence, this function must
 *             be called to register a user defined dependency failire callback
 *             function for the SDK context. haliDepGetHalDependencyContext()
 *             function can be used to get the pointer to the HAL initialization
 *             context.
 *
 *             e.g.   haliDepRegisterDependencyFailureCallback(
 *                                          haliDepGetHalDependencyContext(),
 *                                          oemDependencyFailureCallback );
 *
 * @param Context : Pointer to the #HALI_DEP_CONTEXT structure that signifies the
 *                subsystem initialization context.
 *
 * @param Callback :  Pointer to the function that will be called upon detecting
 *                 a failure of module dependency check.
 *
 * @param PtrOldCallback : Address of a pointer that will be filled with the
 *       previous callback handler that is being replaced.
 *
 * @retval   #HALI_DEP_STATUS_SUCCESS  Registration is successful.
 *
 * @note This API can be called before haliDepInit() API gets called. If the
 * Callback parameter passed to this API is NULL the previously registered
 * callback will be wiped off.
 */
HALI_DEP_STATUS haliDepRegisterDependencyFailureCallback( PTR_HALI_DEP_CONTEXT Context,
                                                          HALI_FUNC_PTR_DEP_FAILURE_CALLBACK Callback,
                                                          HALI_FUNC_PTR_DEP_FAILURE_CALLBACK *PtrOldCallback );
/**
 *
 * @Name: haliDepCheckModuleDependency()
 *
 * @Description: This function compares the ExpectedDependencyList with the list
 *             of initialized modules in the Context. If the dependency check
 *             fails, the failure callback function registered for the Context
 *             is called.
 *
 * @param Context : Pointer to the HALI_DEP_CONTEXT structure that signifies the
 *                subsystem initialization context.
 *
 * @param ModuleId : Module Identifier. A bitmask with a single bit set to
 *                 uniquely identify a module.
 *
 * @param ExpectedDependencyList : The Dependency list is a U64.
 *                      Each bit in this U64 uniquely identifies a module. The
 *                      collection of bits in dependency list identifies the
 *                      collection of modules that a module is dependent on.
 *                      The Dependency list can also be conceived to be a ORed
 *                      bitmask of various module IDs
 *
 * @retval #TRUE - Module dependency check successful
 *
 * @retval #FALSE - Module dependency check failed
 *
 * @note This API can be called before haliDepInit() is called.
 *
 */
BOOL haliDepCheckModuleDependency( PTR_HALI_DEP_CONTEXT Context,
                                   HALI_DEP_MODULE_ID ModuleId,
                                   HALI_DEP_MODULE_DEPENDENCY_LIST ExpectedDependencyList );

/**
 *
 * @Name: haliDepSetModuleInitialized()
 *
 * @Description: This function sets the module unique bit in the Context to mark
 *             the completion of initialization. This function must be called at
 *             the end of every module initialization context.
 *
 * @param Context : Pointer to the HALI_DEP_CONTEXT structure that signifies the
 *                subsystem initialization context.
 *
 * @param ModuleId : Module Identifier. A bitmask with a single bit set to
 *                 uniquely identify a module. This function sets the bit
 *                 signifying the module in the Module initialization context
 *
 * @note This API can be called before haliDepInit() is called.
 *
 */
void haliDepSetModuleInitialized( PTR_HALI_DEP_CONTEXT Context,
                                  HALI_DEP_MODULE_ID ModuleId );

/**
 *
 * @Name: haliDepIsModuleInitialized()
 *
 * @Description: This function checks if the bit signifying the module is
 *               set in the Module initialization context.
 *
 * @param Context : Pointer to the HALI_DEP_CONTEXT structure that signifies the
 *                subsystem initialization context.
 *
 * @param ModuleId : Single Module Identifier or multiple Identifiers ORed.
 *                 A bitmask with the bits set that uniquely identify the modules
 *                 which need to be verified.
 *
 * @retval #TRUE - Module has been initialized.
 *
 * @retval #FALSE - Module has not been initialized yet.
 *
 * @note This API can be called before haliDepInit() is called.
 */
BOOL haliDepIsModuleInitialized( PTR_HALI_DEP_CONTEXT Context,
                                   HALI_DEP_MODULE_ID ModuleId );

/**
 *
 * @Name: haliDepInit()
 *
 * @Description: This API creates an event group to synchronise threads with end
 *             of FW initialization and registers a failure handler callback function for
 *             HAL Dependency Context. As part of the initialization sequence, this
 *             function must be called before if any of the modules are initialized.
 *
 * @param Callback :  Pointer to the function that will be called upon detecting
 *                 a failure of module dependency check.
 *
 * @param PtrOldCallback : Address of a pointer that will be filled with the
 *       previous callback handler that is being replaced.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_GROUP_ERROR
 * @retval #HALI_OS_CALLER_ERROR
 * @retval #HALI_OS_OPTION_ERROR
 * @retval #HALI_OS_NO_MEMORY
 *
 * @note This API needs to be called before haliDepSyncWakeup() and haliDepWait()
 * APIs can be called. All other haliDep APIs can be called before this API is called.
 * If the Callback parameter passed to haliDepInit() is NULL then the previously
 * registered callback will prevail.
 */
HALI_OS_STATUS haliDepInit ( HALI_FUNC_PTR_DEP_FAILURE_CALLBACK Callback,
                               HALI_FUNC_PTR_DEP_FAILURE_CALLBACK *PtrOldCallback );


/**
 *
 * @Name: haliDepSyncWakeup()
 *
 * @Description:  This API will set the event flag and wakeup threads
 *             waiting on it.
 *
 * @param FlagsToSet :  32 bit bitmap containing events which are to be set.
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_GROUP_ERROR
 * @retval #HALI_OS_OPTION_ERROR
 * @retval #HALI_OS_NO_INSTANCE
 *
 * @note haliDepInit() should have been called before this API gets called.
 */
HALI_OS_STATUS haliDepSyncWakeup( HALI_DEP_SYNC_EVENT_FLAGS FlagsToSet );


/**
 *
 * @Name: haliDepSyncWait()
 *
 * @Description:  This API will be called by dependent threads to wait on
 *              HALI_DEP_SYNC events.
 *
 *              Example:
 *              The threads that need to block till FW initialization completes,
 *              call this API with flag HALI_DEP_SYNC_FW_INIT_COMPLETE_EVT.
 *
 * @param RequiredFlags :  Bitmap containing event flag bits set. These are all
 *              the events for which the calling thread needs to wait.
 *
 * @param WaitTimeout : Time in ticks for which the caller blocks. A value of 0
 *              denotes 'no wait' while 0xffffffff denotes 'wait forever'
 *
 * @retval #HALI_OS_SUCCESS
 * @retval #HALI_OS_DELETED
 * @retval #HALI_OS_NO_EVENTS
 * @retval #HALI_OS_WAIT_ABORTED
 * @retval #HALI_OS_GROUP_ERROR
 * @retval #HALI_OS_PTR_ERROR
 * @retval #HALI_OS_WAIT_ERROR
 * @retval #HALI_OS_OPTION_ERROR
 * @retval #HALI_OS_NO_INSTANCE
 *
 * @note haliDepInit() should have been called before this API gets called.
 */
HALI_OS_STATUS haliDepSyncWait( HALI_DEP_SYNC_EVENT_FLAGS RequiredFlags,
                                U32 WaitTimeout );



/** @} */

#endif /*__HALI_DEPENDENCY_H__*/
