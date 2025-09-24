/***************************************************************************
 *                                                                         *
 *  (c) 2011-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  imageCommon.c
 *          Title:  Boot Loader Common APIs
 *     Programmer:  Deepti Chotai
 *  Creation Date:  February 22, 2011
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  03/29/24  KB    DCSG01652496: When FW loader faults, return to the caller
 *                  so that caller can try booting from the alternate copy
 *  12/28/23  KB    DCSG01618208: Stub haliFlashLock and haliFlashUnlock for
 *                                loader
 *  05/15/23  JA    DCSG01491360: CSET DCSG01485445: Remove API usage of
 *                                enabling debug port for recovery
 *  11/17/22  KB    DCSG01363617: API updates for security code refactoring
 *  11/14/22  JA    DCSG01335158: Updated code for FW Loader
 *  05/10/22  SS    DCSG01206989: Use hali API to set the secureboot status
 *                  in loaderFault function.
 *  05/05/22  AD    DCSG01136178: Add API to get the Flash base address
 *  02/21/22  AD    DCSG01136176: Removed the functions of cache flush
 *  02/10/22  AD    DCSG01136173: Ported functions required to perform cache flush
 *  04/12/17  SS    SCGCQ01040597: loaderFault() routine update for Atlas
 *  12/16/16  BH    SCGCQ01218680: Added dummy routines haliOsAllocateObject,
 *                  haliOsMutexCreate, haliOsReleaseObject, for secure
 *                  boot support.
 *  11/11/14  HJC   SCGCQ00768123: Removed the definition of the REGFILE
 *                  structure and defined it in haliArm.h
 *  09/12/14  KAM   SCGCQ00720764: Updated the REGFILE struct and comments.
 *  08/06/14  SVN   SCGCQ00738752: Copyright header updated.
 *  06/03/14  GF    SCGCQ00670954: Added haliOsMutexGet() and haliOsMutexPut().
 *  01/08/13  MPB   SCGCQ00348336: Corrected case for haliOs.h include
 *                  file name.
 *  04/20/12  AVT   Added __interrupt keyword for interrupt routines in
 *                  case of GHS.
 *  04/20/12  AVT   Code changes to access section attributes for GHS.
 *  04/25/11  DJG   LED/GPIO API changed. Remove old style API code from
 *                  loaderFault().
 *  02/23/11  HJ    Addressed the loader linker problem without adding the
 *                  stack variables. Dependency checking functions were
 *                  causing a lot of function to get pulled into the linker
 *                  and then the linker removed a lot of them.  However the
 *                  dependency checking is for firmware init and not for the
 *                  loader and there is potential for problems with it in the
 *                  loader, so the functions that the haliFlash.c routine needs,
 *                  have been stubbed. Besides these, haliTraceAssert(),
 *                  haliOsInterruptControl() and haliOsThreadRelinquish() had to be
 *                  stubbed. Hardcoded the expander reset register location and
 *                  reset value, as the haliHardReset() function was put into
 *                  haliHealth.c and that reference brings references to a bunch
 *                  of unwanted code.   (SCGCQ00172401)
 *  02/22/11  DC    Initial version. Moved code common in imageCopy.c and
 *                  imageSelect.c to this file and added Threadx time stack
 *                  definition to avoid linkage error. (SCGCQ00172401)
 *
 *
 * Description
 * ------------
 *  This file contains definitions common for Fast Boot Loader
 *  and Standard Boot Loader.
 *
 *-------------------------------------------------------------------------
 */
#include <rt_misc.h>
#include "ldrIncludes.h"


#define IRQ __irq

extern int Load$$FLASH_BASE$$Base;

extern CALLER_SP_INFO gCallerSpRestore;

extern BOOL gImgValInFlashCompleted;

extern HALI_INIT_BOOT_INFO gFwBootInfo;

extern void armRestoreSpAndJumptoLr(U32 Reg0);
extern void armRestoreCpsrSpJumptoLr(U32 Reg0);


/**
 *
 * @Name:   loaderFault()
 *
 * @Description: This function is called by the FW loader when it
 *               detects a fault that cannot be recovered.
 *
 * @param FaultCode - Type of fault detected
 *
 *****************************************************************************/
void loaderFault( U32 FaultCode )
{
    SECI_AUTH_STS   authSts = {0};

    INFO_PRINTF("LDR: faultcode %x \r\n", FaultCode);
    /* After validation of image components in flash,
     * SMM and Main firmware are relocated to OCM. Doing this
     * can overwrite the footprint of IBR/FMC and hence IBR/FMC
     * may not be present in OCM, hence we should not jump to
     * the cached LR from IBR or FMC.
     */
    if( gImgValInFlashCompleted == FALSE )
    {
        if( gFwBootInfo.FwRecoveryMode == TRUE )
        {
            armRestoreSpAndJumptoLr( gCallerSpRestore.RecPointCallerSp);
        }
        else
        {
            armRestoreSpAndJumptoLr( gCallerSpRestore.ExecPointCallerSp);
        }
    }
    else
    {
        /* Update source as FW Loader */
        seciUpdateAuthStsSrcMacro( authSts, SEC_STS_SRC_FW_LOADER);

        /* Update error status as Loader fault */
        seciUpdateAuthErrStsMacro( authSts, SEC_AUTH_ERR_STS_LDR_FAULT );

        /* Update HW status as failed */
        seciUpdateAuthHwStatusMacro( authSts, SECURE_BOOT_STATUS_FAIL );

        shaliSecBootStatusRegWrite( authSts.u.Dword );
    }
}


/**
 *
 * @Name:  dumpProcessorReg()
 *
 * @Description: This function dumps the processor registers to UART and CCR
 *               register file
 *
 * @param PtrRegfile - A pointer to the processor registers structure
 *
 *****************************************************************************/
void dumpProcessorReg( REGFILE *PtrRegfile )
{
    INFO_PRINTF("\nProcessor Registers:\r\n");

    INFO_PRINTF("  Previous Stack Pointer (R13 prev): 0x%08x\r\n", PtrRegfile->r13_prev);
    INFO_PRINTF("  Previous Link Register (R14 prev): 0x%08x\r\n", PtrRegfile->r14_prev);
    INFO_PRINTF("  SPSR:                              0x%08x\r\n", PtrRegfile->cpsr_prev);
    INFO_PRINTF("  R14 (return address):              0x%08x\r\n", PtrRegfile->r14);
    INFO_PRINTF("  R0:                                0x%08x\r\n", PtrRegfile->r0);
    INFO_PRINTF("  R1:                                0x%08x\r\n", PtrRegfile->r1);
    INFO_PRINTF("  R2:                                0x%08x\r\n", PtrRegfile->r2);
    INFO_PRINTF("  R3:                                0x%08x\r\n", PtrRegfile->r3);
    INFO_PRINTF("  R4:                                0x%08x\r\n", PtrRegfile->r4);
    INFO_PRINTF("  R5:                                0x%08x\r\n", PtrRegfile->r5);
    INFO_PRINTF("  R6:                                0x%08x\r\n", PtrRegfile->r6);
    INFO_PRINTF("  R7:                                0x%08x\r\n", PtrRegfile->r7);
    INFO_PRINTF("  R8:                                0x%08x\r\n", PtrRegfile->r8);
    INFO_PRINTF("  R9:                                0x%08x\r\n", PtrRegfile->r9);
    INFO_PRINTF("  R10:                               0x%08x\r\n", PtrRegfile->r10);
    INFO_PRINTF("  R11:                               0x%08x\r\n", PtrRegfile->r11);
    INFO_PRINTF("  R12:                               0x%08x\r\n", PtrRegfile->r12);

    INFO_PRINTF("\nExtended Processor Registers:\r\n");
    INFO_PRINTF("  DFSR:                              0x%08x\r\n", PtrRegfile->dfsr);
    INFO_PRINTF("  DFAR:                              0x%08x\r\n", PtrRegfile->dfar);
    INFO_PRINTF("  IFSR:                              0x%08x\r\n", PtrRegfile->ifsr);
    INFO_PRINTF("  IFAR:                              0x%08x\r\n", PtrRegfile->ifar);
    INFO_PRINTF("  ISR:                               0x%08x\r\n", PtrRegfile->isr);
    INFO_PRINTF("  SCTLR:                             0x%08x\r\n", PtrRegfile->sctlr);

    haliCcrRegFileWrite( (PU32)PtrRegfile, sizeof(REGFILE)/sizeof(U32) );
}



/******************************************************************************/
/*                        Common Loader APIs                                  */
/******************************************************************************/

/**
 *
 * @Name:   issueFwFault()
 *
 * @Description: This function resolves any linkage that the HAL may have to the
 *               OEM defined fault handler.
 *
 * @param FaultCode  - HAL Fault code
 * @param ModuleName - The filename that called fault.
 * @param LineNumber - The line number in ModuleName that called fault.
 *
 *****************************************************************************/
void issueFwFault( U32 FaultCode, char *ModuleName, int LineNumber )
{
    loaderFault( FaultCode );
}


/**
 *
 * @Name:   oemExceptionHandler()
 *
 * @Description: This is OEM callback function called from the exception
 *               handler when FW hits a data abort exception.
 *
 * @param Exception - Exception Type.
 *                    Possible exception types are-
 *                    ARM_UNDEFINED_EXCEPTION = 0x01
 *                    ARM_SWI_INTERRUPT       = 0x02
 *                    ARM_PREFETCH_EXCEPTION  = 0x03
 *                    ARM_ABORT_EXCEPTION     = 0x04
 *                    ARM_RESERVED_EXCEPTION  = 0x05
 *
 * @param PtrRegfile - Pointer to structure containing the CPU register dump
 *
 *****************************************************************************/
void oemExceptionHandler( ARM_EXCEPTION_T Exception, REGFILE *PtrRegfile )
{
    SECI_AUTH_STS   authSts = {0};

    /* Dump the processor registers for debugging */
    if( PtrRegfile != NULL )
    {
        dumpProcessorReg( PtrRegfile );
    }

    /* After validation of image components in flash,
     * SMM and Main firmware are relocated to OCM. Doing this
     * can overwrite the footprint of IBR/FMC and hence IBR/FMC
     * may not be present in OCM, hence we should not jump to
     * the cached LR from IBR or FMC.
     */
    if( gImgValInFlashCompleted == FALSE )
    {
        if( gFwBootInfo.FwRecoveryMode == TRUE )
        {
            armRestoreCpsrSpJumptoLr( gCallerSpRestore.RecPointCallerSp );
        }
        else
        {
            armRestoreCpsrSpJumptoLr( gCallerSpRestore.ExecPointCallerSp );
        }
    }
    else
    {
        /* Update source as FW Loader */
        seciUpdateAuthStsSrcMacro( authSts, SEC_STS_SRC_FW_LOADER);

        /* Update error status as Loader fault */
        seciUpdateAuthErrStsMacro( authSts, SEC_AUTH_ERR_STS_LDR_FAULT );

        /* Update HW status as failed */
        seciUpdateAuthHwStatusMacro( authSts, SECURE_BOOT_STATUS_FAIL );

        shaliSecBootStatusRegWrite( authSts.u.Dword );
    }
}


/******************************************************************************/
/*                        Dummy APIs In Loader                                */
/******************************************************************************/

#if __ARMCC_VERSION
/**
 *
 * @Name:   __user_setup_stackheap()
 *
 * @Description: This function resolves any linkage that the HAL may have to the
 *               RT entry.
 *
 *****************************************************************************/
__value_in_regs struct __initial_stackheap __user_setup_stackheap( unsigned R0,
                                                                   unsigned SP,
                                                                   unsigned R2,
                                                                   unsigned SL )
{
    struct __initial_stackheap config = { 0 };

    loaderFault( LDR_FAULT_RT_MISC_CALL );

    // To keep compiler happy
    return config;
}
#endif


/**
 *
 * @Name:   _irq_handler()
 *
 * @Description: The is the 'C' entry for the IRQ interrupt handler.
 *
 * @note    The irqHandler() should reside in RAM.
 *
 * @note This version of the function is SPECIFIC TO THE LOADER.
 *
 *****************************************************************************/
IRQ void _irq_handler( void )
{
    /* Do nothing for the loader */
    return;
}


/**
 *
 * @Name:   _fiq_handler()
 *
 * @Description: This is the 'C' entry for the FIQ interrupt handler.
 *
 * @note    The fiqHandler() should reside in RAM.
 *
 * @note This version of the function is SPECIFIC TO THE LOADER.
 *
 *****************************************************************************/
IRQ void _fiq_handler( void )
{
    /* Do nothing for the loader */
    return;
}


/**
 *
 * @Name:   haliTraceAssert()
 *
 * @Description: This function traces file name, line number, fault code
 *               passed to it on assertion failure.
 *
 * @param FileName   - NULL terminated string having name of file in which
 *                     assertion failed.
 * @param LineNumber - Line number at which assertion failed.
 * @param FaultCode  - Fault code passed for the failed assertion.
 *
 * @note It is called from haliAssert() macro to trace assertion failure in
 *       non DEBUG builds. It was added to provide an abstraction for usage
 *       of hal specific macros which are not available to other modules which
 *       use haliAssert().
 *
 * @note THIS IS AN EMPTY FUNCTION FOR THE LOADER'S USE ONLY to
 *       avoid linking in unneeded code.
 *
 *****************************************************************************/
void haliTraceAssert( char *FileName, U32 LineNumber, U32 FaultCode )
{
    UNUSED_PARAMETER( FileName );
    UNUSED_PARAMETER( LineNumber );
    UNUSED_PARAMETER( FaultCode );
}


/**
 *
 * @Name:  haliOsThreadRelinquish()
 *
 * @Description: This service relinquishes processor control to other
 *               ready-to-run threads at the same or higher priority.
 *
 * @note THIS IS AN EMPTY FUNCTION FOR THE LOADER'S USE ONLY to
 *       avoid linking in unneeded code.
 *
 *****************************************************************************/
void haliOsThreadRelinquish( void )
{
    /* Do nothing for the loader */
    return;
}


/**
 *
 * @Name:  haliOsInterruptControl
 *
 * @Description: Sets the interrupt posture. This API is used
 *               to enable and disable interrupts.
 *
 * @param NewPosture - New interrupt posture.
 *
 * @return HALI_OS_INTERRUPT_POSTURE - Previous interrupt posture.
 *
 * @note THIS IS AN EMPTY FUNCTION FOR THE LOADER'S USE ONLY to
 *       avoid linking in unneeded code.
 *
 *****************************************************************************/
HALI_OS_INTERRUPT_POSTURE haliOsInterruptControl( HALI_OS_INTERRUPT_POSTURE NewPosture )
{
    /* Do nothing for the loader */

    UNUSED_PARAMETER( NewPosture );

    return HALI_OS_INTERRUPT_DISABLE;
}


/**
 *
 * @Name: haliDepCheckModuleDependency()
 *
 * @Description: This function compares the ExpectedDependencyList with the list
 *               of initialized modules in the Context. If the dependency check
 *               fails, the failure callback function registered for the Context
 *               is called.
 *
 * @param Context  - Pointer to the HALI_DEP_CONTEXT structure that signifies the
 *                   subsystem initialization context.
 * @param ModuleId - Module Identifier. A bitmask with a single bit set to
 *                   uniquely identify a module.
 *
 * @param ExpectedDependencyList : The Dependency list is a U64.
 *                      Each bit in this U64 uniquely identifies a module. The
 *                      collection of bits in dependency list identifies the
 *                      collection of modules that a module is dependent on.
 *
 *                      The Dependency list can also be concieved to be a ORed
 *                      bitmask of various module IDs
 *
 * @retval TRUE - Module dependency check successful
 *
 * @retval FALSE - Module dependency check failed
 *
 * @note This API can be called before haliDepInit() is called.
 *
 * @note THIS IS AN EMPTY FUNCTION FOR THE LOADER'S USE ONLY to
 *       avoid linking in unneeded code.
 *
 *****************************************************************************/
BOOL haliDepCheckModuleDependency( PTR_HALI_DEP_CONTEXT Context,
                                   HALI_DEP_MODULE_ID ModuleId,
                                   HALI_DEP_MODULE_DEPENDENCY_LIST ExpectedDependencyList )
{
    /* Do nothing for the loader */

    UNUSED_PARAMETER( Context );
    UNUSED_PARAMETER( ModuleId );
    UNUSED_PARAMETER( ExpectedDependencyList );

    return TRUE;
}


/**
 *
 * @Name: haliDepGetHalDependencyContext()
 *
 * @Description: This function returns the context of HALI_DEP_INFO structure
 *               that is maintained inside HAL to manage the interdependencies
 *               of the SDK modules.
 *
 * @return PTR_HALI_DEP_CONTEXT - Pointer to the dependency context maintained
 *                                within HAL for HAL module dependency check
 *                                during initialization.
 *
 * @note This version of the function is SPECIFIC TO THE LOADER to avoid
 *       linking in unneeded code.
 *
 *****************************************************************************/
PTR_HALI_DEP_CONTEXT haliDepGetHalDependencyContext( void )
{
    /** Global data structure that holds the list of initialized HAL modules.   */
   static HALI_DEP_CONTEXT sHalDependencyContext = { {'H', 'A', 'L', ' '},0, NULL,
                                                     HALI_OS_INVALID_HANDLE };
   return &sHalDependencyContext;
}


/**
 *
 * @Name: haliDepSetModuleInitialized()
 *
 * @Description: This function sets the module unique bit in the Context to mark
 *               the completion of initialization. This function must be called
 *               at the end of every module initialization context.
 *
 * @param Context  - Pointer to the HALI_DEP_CONTEXT structure that signifies
 *                   the subsystem initialization context.
 * @param ModuleId - Module Identifier. A bitmask with a single bit set to
 *                   uniquely identify a module. This function sets the bit
 *                   signifying the module in the Module initialization context
 *
 * @note This API can be called before haliDepInit() is called.
 *
 * @note This version of the function is SPECIFIC TO THE LOADER to avoid
 *       linking in unneeded code.
 *
 *****************************************************************************/
void haliDepSetModuleInitialized( PTR_HALI_DEP_CONTEXT Context,
                                  HALI_DEP_MODULE_ID ModuleId )
{
    if( Context != NULL )
    {
        /** Add the module ID to the list of initialized modules */
        Context->InitializedModuleList |= ModuleId;
    }
}


/**
 *
 * @Name:  haliOsMutexGet()
 *
 * @Description: This service attempts to obtain exclusive ownership of
 *               the specified mutex. If the calling thread already owns
 *               the mutex, an internal counter is incremented and a
 *               successful status is returned. If the mutex is owned by
 *               another thread and this thread is higher priority and
 *               priority inheritance was specified at mutex create, the
 *               lower priority thread priority will be temporarily raised
 *               to that of the calling thread. Note that the priority of
 *               the lower-priority thread owning a mutex with priority
 *               inheritance should never be modified by an external thread
 *               during mutex ownership.
 *
 * @param Mutex   - Pointer to the previously created mutex.
 * @param Timeout - Time in ticks for which the caller blocks. A value of 0
 *                  denotes 'no wait' while 0xffffffff denotes 'wait forever'.
 *
 * @return HALI_OS_STATUS - This function always returns HALI_OS_SUCCESS.
 *
 * @note THIS IS AN EMPTY FUNCTION FOR THE LOADER'S USE ONLY to
 *       avoid linking in unneeded code.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsMutexGet( HALI_OS_HANDLE Mutex, U32 Timeout )
{
    UNUSED_PARAMETER( Mutex );
    UNUSED_PARAMETER( Timeout );

    return HALI_OS_SUCCESS;
}


/**
 *
 * @Name - haliOsMutexPut()
 *
 * @Description - This service decrements the ownership count of the specified
 *                mutex. If the ownership count is zero, the mutex is made
 *                available.If priority inheritance was selected during mutex
 *                creation, the priority of the releasing thread will be restored
 *                to the priority it had when it originally obtained ownership
 *                of the mutex. Any other priority changes made to the releasing
 *                thread during ownership of the mutex may be undone.
 *
 * @param Mutex - Pointer to the previously created mutex.
 *
 * @return HALI_OS_STATUS - This function always returns HALI_OS_SUCCESS.
 *
 * @note THIS IS AN EMPTY FUNCTION FOR THE LOADER'S USE ONLY to
 *       avoid linking in unneeded code.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsMutexPut( HALI_OS_HANDLE Mutex )
{
    UNUSED_PARAMETER( Mutex );

    return HALI_OS_SUCCESS;
}


/**
 *
 * @Name - haliOSAllocateObject
 *
 * @Description - Allocates objects in desired memory
 *
 * @param MemId        - Memory Pool Identifier supplied by user.
 * @param OsObjectType - Type of object declared in enum OBJECT_TYPE.
 *
 * @retval - Returns pointer to object else 0xffffffff is returned if
 *           OsObject can not be allocated.
 *
 * @note - Can be called from initialization and threads.
 *
 *****************************************************************************/
HALI_OS_HANDLE haliOSAllocateObject( U8 MemId,
                                     HALI_OS_OBJECT OsObjectType )
{
    VOID* pMem;

    /* Use a value that isn't mapped, to cause an abort, for debug, since this is a stub */
    pMem = (VOID *)0xf0000000;

    UNUSED_PARAMETER( MemId );
    UNUSED_PARAMETER( OsObjectType );

    return (HALI_OS_HANDLE)pMem;
}


/**
 *
 * @Name:  haliOsMutexCreate()
 *
 * @Description: This service creates a mutex for inter-thread mutual
 *               exclusion for resource protection.
 *
 * @param Mutex - Pointer to Mutex to be created.
 * @param PtrMutexName - String name given to Mutex.
 * @param InheritanceOption - Specifies whether or not this mutex supports
 *                 priority inheritance. If this value is
 *                 HALI_OS_PRIORITY_INHERITANCE_ENABLED, then priority
 *                 inheritance is supported. However, if
 *                 HALI_OS_PRIORITY_INHERITANCE_DISABLED is specified,
 *                 priority inheritance is not supported
 *                 by this mutex.
 *
 * @return HALI_OS_STATUS - This function always returns HALI_OS_SUCCESS.
 *
 *****************************************************************************/
HALI_OS_STATUS haliOsMutexCreate( HALI_OS_HANDLE Mutex,
                                  U8 *PtrMutexName,
                                  HALI_OS_INHERITANCE_OPTION InheritanceOption )
{
    UNUSED_PARAMETER( Mutex );
    UNUSED_PARAMETER( PtrMutexName );
    UNUSED_PARAMETER( InheritanceOption );

    return HALI_OS_SUCCESS;
}


/**
 *
 * @Name:  haliOsReleaseObject
 *
 * @Description: Frees Object allocated by haliOSAllocateObject.
 *
 * @param Object - Pointer to previously allocated memory area.
 *
 * @note Can be called from initialization and threads
 *
 *****************************************************************************/
void haliOsReleaseObject( HALI_OS_HANDLE Object )
{
    /* stub for linking purposes */

    UNUSED_PARAMETER( Object );
}


/**
 *
 * @Name:  haliFlashGetFlashBaseAddress()
 *
 * @Description: This function will return the flash base address.
 *
 * @return U32  The base address of the flash
 *
 *****************************************************************************/
U32 haliFlashGetFlashBaseAddress( void )
{
    return ((U32)&Load$$FLASH_BASE$$Base);
}


/**
 *
 * @Name:  haliTracePrint0()
 *
 * @Description: This function is the entry point for creating a trace with
 *               no parameters.
 *
 * @param SeverityLevel - The severity level of the trace entry
 * @param TraceMask     - The mask for the trace entry
 * @param Subsystem     - The subsystem that generated the print
 * @param StringIndex   - The string index for the trace entry
 *
 * @note Tracing macros should call this function - it should not be
 *       called directly.
 *
 *****************************************************************************/
void haliTracePrint0( U8 SeverityLevel,
                      U32 TraceMask,
                      U8  Subsystem,
                      U16 StringIndex )
{
    /* stub for linking purposes */

    UNUSED_PARAMETER( SeverityLevel );
    UNUSED_PARAMETER( TraceMask );
    UNUSED_PARAMETER( Subsystem );
    UNUSED_PARAMETER( StringIndex );
}


/**
 *
 * @Name:  haliTracePrint0()
 *
 * @Description: This function is the entry point for creating a trace with
 *               one parameters.
 *
 * @param SeverityLevel - The severity level of the trace entry
 * @param TraceMask     - The mask for the trace entry
 * @param Subsystem     - The subsystem that generated the print
 * @param StringIndex   - The string index for the trace entry
 * @param Parameter0    - The first parameter for the trace entry
 *
 * @note Tracing macros should call this function - it should not be
 *       called directly.
 *
 *****************************************************************************/
void haliTracePrint1( U8 SeverityLevel,
                      U32 TraceMask,
                      U8  Subsystem,
                      U16 StringIndex,
                      U32 Parameter0 )
{
    /* stub for linking purposes */

    UNUSED_PARAMETER( SeverityLevel );
    UNUSED_PARAMETER( TraceMask );
    UNUSED_PARAMETER( Subsystem );
    UNUSED_PARAMETER( StringIndex );
    UNUSED_PARAMETER( Parameter0 );
}


/**
 *
 * @Name:  haliTracePrint0()
 *
 * @Description: This function is the entry point for creating a trace with
 *               two parameters.
 *
 * @param SeverityLevel - The severity level of the trace entry
 * @param TraceMask     - The mask for the trace entry
 * @param Subsystem     - The subsystem that generated the print
 * @param StringIndex   - The string index for the trace entry
 * @param Parameter0    - The first parameter for the trace entry
 * @param Parameter1    - The second parameter for the trace entry
 *
 * @note Tracing macros should call this function - it should not be
 *       called directly.
 *
 *****************************************************************************/
void haliTracePrint2( U8 SeverityLevel,
                      U32 TraceMask,
                      U8  Subsystem,
                      U16 StringIndex,
                      U32 Parameter0,
                      U32 Parameter1 )
{
    /* stub for linking purposes */

    UNUSED_PARAMETER( SeverityLevel );
    UNUSED_PARAMETER( TraceMask );
    UNUSED_PARAMETER( Subsystem );
    UNUSED_PARAMETER( StringIndex );
    UNUSED_PARAMETER( Parameter0 );
    UNUSED_PARAMETER( Parameter1 );
}


/**
 *
 * @Name:  haliTracePrint0()
 *
 * @Description: This function is the entry point for creating a trace with
 *               three parameters.
 *
 * @param SeverityLevel - The severity level of the trace entry
 * @param TraceMask     - The mask for the trace entry
 * @param Subsystem     - The subsystem that generated the print
 * @param StringIndex   - The string index for the trace entry
 * @param Parameter0    - The first parameter for the trace entry
 * @param Parameter1    - The second parameter for the trace entry
 * @param Parameter2    - The third parameter for the trace entry
 *
 * @note Tracing macros should call this function - it should not be
 *       called directly.
 *
 *****************************************************************************/
void haliTracePrint3( U8 SeverityLevel,
                      U32 TraceMask,
                      U8  Subsystem,
                      U16 StringIndex,
                      U32 Parameter0,
                      U32 Parameter1,
                      U32 Parameter2 )
{
    /* stub for linking purposes */

    UNUSED_PARAMETER( SeverityLevel );
    UNUSED_PARAMETER( TraceMask );
    UNUSED_PARAMETER( Subsystem );
    UNUSED_PARAMETER( StringIndex );
    UNUSED_PARAMETER( Parameter0 );
    UNUSED_PARAMETER( Parameter1 );
    UNUSED_PARAMETER( Parameter2 );
}


/**
 *
 * @Name:  haliTracePrint0()
 *
 * @Description: This function is the entry point for creating a trace with
 *               four parameters.
 *
 * @param SeverityLevel - The severity level of the trace entry
 * @param TraceMask     - The mask for the trace entry
 * @param Subsystem     - The subsystem that generated the print
 * @param StringIndex   - The string index for the trace entry
 * @param Parameter0    - The first parameter for the trace entry
 * @param Parameter1    - The second parameter for the trace entry
 * @param Parameter2    - The third parameter for the trace entry
 * @param Parameter3    - The fourth parameter for the trace entry
 *
 * @note Tracing macros should call this function - it should not be
 *       called directly.
 *
 *****************************************************************************/
void haliTracePrint4( U8 SeverityLevel,
                      U32 TraceMask,
                      U8  Subsystem,
                      U16 StringIndex,
                      U32 Parameter0,
                      U32 Parameter1,
                      U32 Parameter2,
                      U32 Parameter3 )
{
    /* stub for linking purposes */

    UNUSED_PARAMETER( SeverityLevel );
    UNUSED_PARAMETER( TraceMask );
    UNUSED_PARAMETER( Subsystem );
    UNUSED_PARAMETER( StringIndex );
    UNUSED_PARAMETER( Parameter0 );
    UNUSED_PARAMETER( Parameter1 );
    UNUSED_PARAMETER( Parameter2 );
    UNUSED_PARAMETER( Parameter3 );
}


/**
 *
 * @Name:   haliFlashLock()
 *
 * @Description:  This function will provide protected access
 *                to the flash region. It allows multiple read
 *                requests to happen simultaneously but write or
 *                erase requests lock out all other activity until
 *                lock is released.
 *
 * @param Access    Caller will specify type of access they are
 *                  wanting to protect. See HALI_FLASH_ACCESS_TYPE.
 *
 * @retval #HALI_FLASH_SUCCESS   Requested lock operation
 *                               succeeded or not applicable
 *                               (e.g., already single-threaded)
 * @retval #HALI_FLASH_FAILURE Lock operation not performed.
 *
 * @note haliFlash API calls are already protected. Intended use
 *       for this function is for cases that access Flash directly
 *       instead of calling haliFlash API calls.
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashLock( HALI_FLASH_ACCESS_TYPE Access )
{
    /* Stub for linking purposes */
    UNUSED_PARAMETER( Access );
    return HALI_FLASH_SUCCESS;
}


/**
 *
 * @Name:   haliFlashUnlock()
 *
 * @Description:  This function will attempt to release the
 *                accessing mutex lock on the flash. It allows
 *                multiple read requests to share the lock so only
 *                if all current readers have called this routine
 *                will the lock actually be released. An unlock of
 *                write or erase access will always release the
 *                accessing mutex.
 *
 * @param Access    Caller will specify type of access they are
 *                  wanting to unlock. See HALI_FLASH_ACCESS_TYPE.
 *
 * @retval #HALI_FLASH_SUCCESS   Requested unlock operation
 *                               succeeded or not applicable
 *                               (e.g., already single-threaded)
 * @retval #HALI_FLASH_FAILURE   Unlock operation not performed.
 *
 * @note   This routine is used in conjunction with haliFlashLock().
 *
 *****************************************************************************/
HALI_FLASH_STATUS haliFlashUnlock( HALI_FLASH_ACCESS_TYPE Access )
{
    /* Stub for linking purposes */
    UNUSED_PARAMETER( Access );
    return HALI_FLASH_SUCCESS;
}
