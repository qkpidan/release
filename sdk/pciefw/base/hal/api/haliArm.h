/***************************************************************************
 *                                                                         *
 *  (c) 2014-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliArm.h
 *          Title:  ARM specific structures
 *     Programmer:  Harsha Chandwani
 *  Creation Date:  November 11,2014
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  11/11/22  LT    DCSG01314154: Replaced scr bit with SMM watchdog counter
 *  11/11/22  LT    DCSG01320558: Add ACP related API
 *  10/26/22  GH    DCSG01319783: Add ARM exception related defines
 *  05/23/22  RS    DCSG01196275: Flag to indicate dataabort in PEX
 *  04/07/21  JY    DCSG00937732: Fixed mismatch between exception register and REGFILE
 *  11/11/14  HJC   SCGCQ00768123: Defined the structure REGFILE
 *
 * Description
 * ------------
 *  This file includes the definition for the ARM specific structures
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_ARM_H
#define _HALI_ARM_H

/**
 * The OemExceptionHandler() will take the enum as a parameter.
 * Do not change the enum values, as this is being used in vector.s
 * assembly file.
 */
typedef enum _ARM_EXCEPTION_T{
    ARM_UNDEFINED_EXCEPTION = 0x01,     /**< Undefined exception. */
    ARM_SWI_INTERRUPT       = 0x02,     /**< SWI interrupt. */
    ARM_PREFETCH_EXCEPTION  = 0x03,     /**< Prefetch exception. */
    ARM_ABORT_EXCEPTION     = 0x04,     /**< Abort exception. */
    ARM_RESERVED_EXCEPTION  = 0x05      /**< Reserved exception. */
} ARM_EXCEPTION_T;

/**
 *  A structure to hold a set of processor registers for exception handling,
 *  coredump generation, etc.
 *  NOTE: The definition should be in sync with the order in which the
 *  registers are pushed to stack in vectors.s.
 */
typedef struct _REGFILE{
/** Extra reserved dword added so the size of REGFILE struct is
 *  divisible by 8 to maintain stack alignment
 */
/* ARM instruction STMFD places lowest-numbered register at lowest mem address */
/* From armExceptionHandlerCommon, */
/* STMFD sp!, {r0, r2, r3, r14} ; PUSH previous mode cpsr, SP, LR and dummy (for 8 byte alignment) */
   U32  cpsr_prev;    /**< CPSR Previous. */
   U32  r13_prev;     /**< R13 Previous. */
   U32  r14_prev;     /**< Previous link register (LR, R14) */
   U32  reserved;

   U32  dfsr;         /**< Data Fault Status Register. */
   U32  dfar;         /**< Data Fault Address Register. */
   U32  ifsr;         /**< Instruction Fault Status Register. */
   U32  ifar;         /**< Instruction Fault Address Register. */
   U32  isr;          /**< Interrupt Status Registers. */
   U32  sctlr;        /**< System Control Register. */
   U32  smmWd;        /**< SMM watchdog counter value. */
   U32  axi2ai_reg0;  /**< AXI2AI Registers Offset 0. */
   U32  axi2ai_reg1;  /**< AXI2AI Registers Offset 4. */
   U32  axi2ai_reg2;  /**< AXI2AI Registers Offset 8. */
   U32  axi2ai_reg3;  /**< AXI2AI Registers Offset 12. */
   U32  pexdataabort; /**< DataAbort in PEX. */

   U32  r0;           /**< R0. */
   U32  r1;           /**< R1. */
   U32  r2;           /**< R2. */
   U32  r3;           /**< R3. */
   U32  r4;           /**< R4. */
   U32  r5;           /**< R5. */
   U32  r6;           /**< R6. */
   U32  r7;           /**< R7. */
   U32  r8;           /**< R8. */
   U32  r9;           /**< R9. */
   U32  r10;          /**< R10. */
   U32  r11;          /**< R11. */
   U32  r12;          /**< R12. */
   U32  r14;          /**< R14. */

   ARM_EXCEPTION_T  Exception;
} REGFILE;


//ARM data / instruction fault status regs (DFSR, IFSR)

/* Fault status */
#define     ARM_FAULT_STATUS_TRANSLATION         (0x4)  //b0001LL
#define     ARM_FAULT_STATUS_ACCESS_FLAG         (0x8)  //b0010LL
#define     ARM_FAULT_STATUS_PERMISSION          (0xC)  //b0011LL
#define     ARM_FAULT_STATUS_SYNC_EXT            (0x10) //b010000
#define     ARM_FAULT_STATUS_ASYNC_EXT           (0x11) //b010001
#define     ARM_FAULT_STATUS_SYNC_EXT_TTW        (0x14) //b0101LL
#define     ARM_FAULT_STATUS_SYNC_PARITY         (0x18) //b011000
#define     ARM_FAULT_STATUS_ASYNC_PARITY        (0x19) //b110001
#define     ARM_FAULT_STATUS_SYNC_PARITY_TTW     (0x1C) //b0111LL
#define     ARM_FAULT_STATUS_ALIGNMENT           (0x21) //b100001
#define     ARM_FAULT_STATUS_DEBUG_EVT           (0x22) //b100010

/* Fault status strings */
#define ARM_FAULT_STATUS_STR(status, data)     \
    (((status) == ARM_FAULT_STATUS_TRANSLATION)             ? "Translation fault" :   \
    ((status) == ARM_FAULT_STATUS_ACCESS_FLAG)              ? "Access Flag fault" :   \
    ((status) == ARM_FAULT_STATUS_PERMISSION)               ? "Permission  fault" :    \
    ((status) == ARM_FAULT_STATUS_SYNC_EXT)                 ? "Synchronous external abort" :  \
    ((status) == ARM_FAULT_STATUS_SYNC_PARITY)              ? "Synchronous parity error on memory access" : \
    (((status) == ARM_FAULT_STATUS_ASYNC_EXT) && (data))    ? "Asynchronous external abort" :  \
    (((status) == ARM_FAULT_STATUS_ASYNC_PARITY) && (data)) ? "Asynchronous parity abort memory access" :    \
    ((status) == ARM_FAULT_STATUS_SYNC_EXT_TTW)             ? "Synchronous external abort on translation table walk" :   \
    ((status) == ARM_FAULT_STATUS_SYNC_PARITY_TTW)          ? "Synchronous parity error on memory access on translation table walk" :   \
    (((status) == ARM_FAULT_STATUS_ALIGNMENT) && (data))    ? "Alignment fault" : \
    ((status) == ARM_FAULT_STATUS_DEBUG_EVT)                ? "Debug event fault" : \
                                                               "Unknown")

/* Fault status register bits */
#define ARM_FAULT_STATUS_BITS_STATUS        (0x3F)  //[5:0]
#define ARM_FAULT_STATUS_BITS_LL            (0x3)   //[1:0]
#define ARM_FAULT_STATUS_BITS_WNR           (0x800) //[11]
#define ARM_FAULT_STATUS_BITS_EXT           (0x1000) //[12]

/* Fault read/write access strings */
#define ARM_FAULT_STATUS_STR_WnR(wnr_bit)   (((wnr_bit) == 0) ? "read" : "write")

/* Fault external type strings */
#define ARM_FAULT_STATUS_STR_EXT(ext_bit)   (((ext_bit) == 0) ? "DECERR" : "SLVERR")

/* ARM exception type strings */
#define ARM_EXCEPTION_TYPE_STR(type)     \
    (((type) == ARM_UNDEFINED_EXCEPTION)    ? "Exception Type: Undefined\r\n" :   \
    ((type) == ARM_SWI_INTERRUPT)           ? "Exception Type: SWI Interrupt\r\n" :   \
    ((type) == ARM_PREFETCH_EXCEPTION)      ? "Exception Type: Prefetch\r\n" :    \
    ((type) == ARM_ABORT_EXCEPTION)         ? "Exception Type: Data Abort\r\n" :  \
    ((type) == ARM_RESERVED_EXCEPTION)      ? "Exception Type: Reserved\r\n" : \
    "Exception Type: Unknown\r\n")

/**
 *
 * @Name:   haliAcpEnableGet()
 *
 * @Description: This function retrieves AcpEnable field set up at FW initialization
 *
 * @return Returns value to indicate whether ACP is enabled at firmware initialization
 *
 *****************************************************************************/
U8 haliAcpEnableGet( void );


/**
 *
 * @Name:   haliAcpToggle()
 *
 * @Description: This function decides to enable the ACP feature
 *               based on AcpEnable flag
 *
 * @param: PtrAcpRegion points to the memory region for ACP usage
 * @param: AcpEnable - enable/disable ACP per caller parameter
 *
 *****************************************************************************/
void haliAcpToggle(PU8 PtrAcpRegion, U8 AcpEnable);

#endif

