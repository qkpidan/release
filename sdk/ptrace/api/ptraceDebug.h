/**
 * @file ptraceDebugTmpl.h
 *
 * @brief This contains the shell neede by the build script to generate the
 *          PTrace debug strings
 *
 * @copyright Copyright 2023 Broadcom. All Rights Reserved. 
 *            Broadcom Confidential, The term “Broadcom” refers
 *            to Broadcom Inc. and/or its subsidiaries.
 *
 */

#ifndef PTRACE_DEBUG_H_INCL
#define PTRACE_DEBUG_H_INCL

/*
 * PTRACE_PRINT Constants
 * WARNING: this section is auto-generated.  Changes here will be overwritten
 * Make changes in ptraceDebugTmpl.h or ptraceDebugStrings.h
 */

#define PTRACE_DBG_STR_MAX_INDEX        10

/* AUTOGEN_INDICES_START - NOTE: this token is needed for the build process */
#define PTRACE_DBG_STR_ADD_CAPTURE_LINE            1
#define PTRACE_DBG_STR_UNKNOWN_PDI_COMMAND            2
#define PTRACE_DBG_STR_MEM_ALLOC_FAILED            3
#define PTRACE_DBG_STR_CRC_CHECK_FAILED            4
#define PTRACE_DBG_STR_INVALID_TX_REQ            5
#define PTRACE_DBG_STR_INVALID_RX_SIZE            6
#define PTRACE_DBG_STR_INVALID_MEM_ACCESS            7
#define PTRACE_DBG_STR_INVALID_BUFFER_SIZE            8
#define PTRACE_DBG_STR_REPLY_LEN_EXCEEDED            9
#define PTRACE_DBG_STR_APP_INDEX_MISMATCH            10
/* AUTOGEN_INDICES_END   - NOTE: this token is needed for the build process */
/* WARNING: the above defines are auto-generated from iopDebugStrings.h */

extern const char * const gPtraceDbgStrings[];
extern const U32 gPtraceNumDbgStrings;

#endif /* end of file */

