/***************************************************************************
 *                                                                         *
 *  (c) 2015-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  mpiConfig.h
 *          Title:  MPI Configuration Page header
 *  Creation Date:  8 October 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date        Who       Description
 *  --------    ---   -----------------------------------------------------
 *  01/21/19    VP    PEXSW-813: Added mpiDeriveSasAddr() prototype.
 *  12/11/17    BP    SCGCQ01521381: Changed mpiConfig() prototype.
 *  03/06/17    BP    SCGCQ01290826: Added ptr prefix to PtrHelperFunction.
 *  12/09/16    BP    SCGCQ01213755: Replaced SAS_ADDRESS struct with U64.
 *  11/07/16    BP    SCGCQ01092266: Moved hardcoded default SAS address to
 *                    oemPlatformCallback.c
 *  06/07/16    KAM   SCGCQ01110325: Add a hardcoded default SAS address
 *  11/06/15    JTC   SCGCQ00897913: Initial version for Dragon
 *
 * Description
 * ------------
 *  This file contains the definitions and structures for managing the MPI
 *  Config Pages.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _MPI_CONFIG_H
#define _MPI_CONFIG_H


/* This file is defined by hardware so we cannot allow the compiler to pack
 * the structures, specifically U64, to an 8 byte boundary. */
#pragma pack(4)
#include "mpi2_cnfg.h"
#pragma pack()

/**
 * Took the below definitions from pliDefs.h, which are heavily used in PL
 * controlled dynamic Config Pages (e.g. SASDevicePage0).  These are the only
 * ones needed from that file, and they are simple enough to not warrant sucking
 * the entire file into this project.
 */
#ifndef PLI_DEFS_H_INCLUDED /* The define guard used in pliDefs.h */
/** Definitions for PL Devhandles */
typedef U16 PLI_DEV_HANDLE;
#define PLI_DEV_INVALID_HANDLE  (0)
#endif /* PLI_DEFS_H_INCLUDED */

typedef enum
{
    MPI_CFG_STATUS_SUCCESS = 0,             /** The request succeeded and was processed. */
    MPI_CFG_STATUS_FAILURE,                 /** Generically failed to process the request. */
    MPI_CFG_STATUS_NOT_INITIALIZED,         /** The Config page subsystem is not initialized. */
    MPI_CFG_STATUS_INVALID_SGL,             /** The request's SGL was incorrectly formatted. */
    MPI_CFG_STATUS_INVALID_DATA,            /** Request's data length and the page length do not match. */
    MPI_CFG_STATUS_INVALID_ACTION,          /** The action could not be performed against the page. */
    MPI_CFG_STATUS_INVALID_PAGE,            /** An access to an invalid page was attempted. */
    MPI_CFG_STATUS_INVALID_TYPE,            /** An access to an invalid page type was attempted. */
    MPI_CFG_STATUS_INVALID_FIELD,           /** The request possessed an invalid field.  */
    MPI_CFG_STATUS_INTERNAL_ERROR,          /** An internal error occured processing the request.  */
    MPI_CFG_STATUS_CANT_COMMIT,             /** The page write could not be committed. */
    MPI_CFG_STATUS_RESOURCE_UNAVAILABLE,    /** Could not allocate resources for the request. */
} MPI_CFG_STATUS;

/**
 * Following are the Config Page Routing Table structs and definitions
 */

/**
 * Following are PageOwnerHelperFlags definitions
 */
/** Page Owner defines.  Most of these are inherited from the controller.
 *  Use IOP
 */
#define MPI_CFG_CONFIG_PAGE_OWNER_IOP           (0x0001)
#define MPI_CFG_CONFIG_PAGE_OWNER_IR            (0x0002)
#define MPI_CFG_CONFIG_PAGE_OWNER_VENDOR        (0x0003)
#define MPI_CFG_CONFIG_PAGE_OWNER_PL            (0x0004)
#define MPI_CFG_CONFIG_PAGE_OWNER_MASK          (0x0007)

/** Bit fields that indicate at which point to call the page's helper. */
#define MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ     (0x0010)
#define MPI_CFG_CONFIG_PAGE_HELPER_POST_READ    (0x0020)
#define MPI_CFG_CONFIG_PAGE_HELPER_PRE_WRITE    (0x0040)
#define MPI_CFG_CONFIG_PAGE_HELPER_POST_WRITE   (0x0080)
#define MPI_CFG_CONFIG_PAGE_HELPER_PRE_RD_DMA   (0x0100)
#define MPI_CFG_CONFIG_PAGE_HELPER_POST_WR_DMA  (0x0200)
#define MPI_CFG_CONFIG_PAGE_HELPER_MASK         (0x03F0)

/** Virtual Function permissions.  Generally, let all VFs access everything. */
#define MPI_CFG_CONFIG_PAGE_VF_READ_PERM        (0x0400)
#define MPI_CFG_CONFIG_PAGE_VF_WRITE_PERM       (0x0800)
#define MPI_CFG_CONFIG_PAGE_VF_PERM_MASK        (0x0C00)


/*
 *** Also part of the PageOwnerHelperFlags ****
 * The following flags define how many instances of each page should
 * be created.    If the respective bit-field is zero then it shall
 * be assumed that only 1 instance per that parameter shall be supported.
 * Example:
 * 0x2000 would indicate that this is a IOUNIT based page with the
 * number of instances in NumInstances per Port.
 */
#define MPI_CFG_CONFIG_PAGE_INSTANCE_MASK       (0x7000)
#define MPI_CFG_CONFIG_PAGE_INSTANCE_PER_IOC    (0x1000)
#define MPI_CFG_CONFIG_PAGE_INSTANCE_PER_NUMI   (0x2000)

/* This is just a structure declaration to make the below typedef compile. */
struct _MPI_CFG_PAGE_ROUTER_ENTRY;

/** Define the helper function's typedef. */
typedef U16 (*MPI_CFG_HELPER_FUNC)(PTR_MSG_IOC PtrMsg, U32 IocNum, struct _MPI_CFG_PAGE_ROUTER_ENTRY * PtrPageRouterEntry, U32 HelperAction );

/** Below is the structure used for each individual page's entry in the
 *  routing table. */
typedef struct _MPI_CFG_PAGE_ROUTER_ENTRY
{
    U8   PageType;              /** 0x00 Page type */
    U8   PageNum;               /** 0x01 Page number within the page type */
    U8   PageVersion;           /** 0x02 Version of the page */
    U8   PageAttribs;           /** 0x03 Attributes of the page (MPI_ATTRIBUTES 7:4, reserved 3:0) */

    U16  PageOwnerHelperFlags;  /** 0x04 Who controls the page: IOP, IR, PL... */
    U16  PageSize;              /** 0x06 Size of the page in 32-bit words */

    U32  NumInstances;          /** 0x08 Instances of this page per Ioc.  Generally use 1. */

    PTR_PAGE_IOC PtrCurrPageAddr;/** 0x0C Address of the Config Page Current Buffer */
    MPI_CFG_HELPER_FUNC PtrHelperFunction;/** 0x10 call this function when additional Config Page info is needed */
} MPI_CFG_PAGE_ROUTER_ENTRY, *PTR_MPI_CFG_PAGE_ROUTER_ENTRY;

/** This is the page routing table structure. */
typedef struct _MPI_CFG_PAGE_ROUTER_TABLE
{
    U32 NumRouterEntries;                       /** Number of routing entries in the table. */
    PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrTable;     /** Pointer to the table. */
} MPI_CFG_PAGE_ROUTER_TABLE, *PTR_MPI_CFG_PAGE_ROUTER_TABLE;


/** This is the top level MPI Configuration Information Flags */
typedef union _MPI_CFG_INFO_FLAGS
{
    struct
    {
        U32 FlashInUse          : 1;    /** Indicates whether the flash is available */
        U32 Initialized         : 1;    /** The Config Page subsystem is initialized */
        U32 Reserved            :14;    /** Reserved */
    } Bits;
    U32 Dword;
} MPI_CFG_INFO_FLAGS, *PTR_MPI_CFG_INFO_FLAGS;

/** This is the top level MPI Configuration Information structure */
typedef struct _MPI_CFG_INFO
{
    MPI_CFG_INFO_FLAGS                  Flags;                  /** Miscellaneous flags */
    U8                                  NumIocs;                /** The max number of IOCs */
    U8                                  Reserved1;              /** Reserved */
    U32                                 MaxROPageSzBytes;       /** Maximum size of the Read Only pages. */
    U32                                 MaxPersistPageSzBytes;  /** Maximum size of the persistent pages. */
    PTR_MPI_CFG_PAGE_ROUTER_TABLE       PtrRouterTable;         /** Pointer to the page routing table */
    PU32                                PtrWorkAndCurrentMem;   /** Base address of the allocated heap memory. */
    PU32                                PtrTempROPageBuffer;    /** Temporary buffer for read only pages to write the data into */
    PU32                                PtrTempRWPageBuffer;    /** Temporary buffer for R/W pages */
} MPI_CFG_INFO, *PTR_MPI_CFG_INFO;


void mpiDeriveSasAddr(U32 IocNum, PU64 PtrSasAddr);

void mpiGetSasAddr(PLI_DEV_HANDLE DevH, U32 IocNum, PU64 PtrSasAddr);

U32 mpiMsgHandlerConfig( const U32 IocNum, PTR_MSG_IOC PtrMsg );

MPI_CFG_STATUS mpiConfig(U32 IocNum, U32 Action, U32 PageType, U32 PageNum, U32 PageAddress, PU32 Length, PTR_PAGE_IOC PtrIocConfig);

MPI_CFG_STATUS mpiConfigInit(void);

void * mpiConfigFindCurrentPage(U32 PageType, U32 PageNum);


#endif /* _MPI_CONFIG_H */

