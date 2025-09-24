/***************************************************************************
 *                                                                         *
 *  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  mpiCurrConfig.c
 *          Title:  MPI Current Configuration Pages
 *  Creation Date:  6 November 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date       Who   Description
 *  --------   ---   -----------------------------------------------------
 *  04/06/22   PN    DCSG01141539: CSET DCSG01030956: Initialize new MPI2 field.
 *  02/08/22   PN    DCSG01133233: CSET DCSG01029132: Fix over-write of GPIO
 *                                 value issue in MPI config IO UNIT page 3.
 *  08/14/20   SR    DCSG00320610: Added a macro ATLAS2_CHECK_LATER to fix compilation
 *  02/24/20   VP    PEXSW-1614: Fix out-of-bound array access (CID 50174)
 *  08/21/19   HS    PEXSW-1383: Added helper function for ManPage0.
 *  05/20/19   SAN   PEXSW-100: Update due to rename of PMG_PCIE_MPT_PROP
 *  04/01/19   PS    PEXSW-1017: Fix CID 22408 Unused value
 *                               CID 22321 Operands do not affect result
 *  01/21/19   VP    PEXSW-813: Made unique SAS addr for every SES dev.
 *  06/21/17   BP    SCGCQ01289013: Implemented addititional config pages.
 *  03/06/17   BP    SCGCQ01290826: Updated helper flags of IoUnit11
 *  12/09/16   BP    SCGCQ01213755: Replaced SAS_ADDRESS struct with U64.
 *  06/07/16   KAM   SCGCQ01110325: Fix for ELI endian issue
 *  05/17/16   KAM   SCGCQ01088830: Remove MPI_SES_ENABLED
 *  04/19/16   BP    SCGCQ01051249: Cleaned up Doxygen tags.
 *  11/06/15   JTC   SCGCQ00897913: Initial version for Dragon
 *
 * Description
 * ------------
 *  This file contains the glue code to handle the routing of the MPI Config
 *  Pages for the current page of each Config Page.
 *
 *-------------------------------------------------------------------------
 */

#include "haliApi.h"
/* This file is defined by hardware so we cannot allow the compiler to pack
 * the structures, specifically U64, to an 8 byte boundary. */
#pragma pack(4)
#include "mpi2.h"
#include "mpi2_ioc.h"
#include "mpi2_cnfg.h"
#include "iopiConfig.h"
#include "mpiIocLogInfo.h"
#pragma pack()
#include "mpiConfig.h"
#include "mpiMessaging.h"
#include "mpiConfig.h"
#include "pmgApi.h"

/* Set the below define to 0 to remove all support for SAS Expander pages.
 * Only do this if the driver/host application can properly handle
 * a read header action to a SAS Expander page that fails. */
#define MPI_CONFIG_SAS_EXP_PAGES                        (1)

extern MPI_CFG_INFO     gMpiCfgInfo;
extern MPI_INFO         gMpiInfo;

/** Below are a list of helper functions for various Config Pages.
 *  This is really the only thing that would go into an mpiCurrConfig.h
 *  equivalent, so dumping it here instead. */
static U16 mpiConfigHelperManPage0( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction );
static U16 mpiConfigHelperIoUnitPage0( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction );
static U16 mpiConfigHelperIoUnitPage3( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction );
static U16 mpiConfigHelperIocPage0( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction );
static U16 mpiConfigHelperIocPage1( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction );
static U16 mpiConfigHelperIocPage7( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction );
static U16 mpiConfigHelperIocPage8( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction );
static U16 mpiConfigHelperLogPage0( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction );
static U16 mpiConfigSasDevice0Read(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction);
#if MPI_CONFIG_SAS_EXP_PAGES
static U16 mpiConfigSasExpander0Read(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction);
static U16 mpiConfigSasExpander1Read(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction);
#endif /* MPI_CONFIG_SAS_EXP_PAGES */
#if MPI_VIRTUAL_PHY_ENABLED
static U16 mpiConfigHelperSasIoUnit0(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction);
static U16 mpiConfigHelperSasIoUnit1(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction);
static U16 mpiConfigSasPhy0Read(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction);
static U16 mpiConfigSasPhy1Read(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction);
static U16 mpiConfigSasPhy2Read(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction);
static U16 mpiConfigSasPort0Read(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction);
#endif /* MPI_VIRTUAL_PHY_ENABLED */
static U16 mpiConfigSasEnclosure0Read(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction);
static U16 mpiConfigReturnInvalidPage( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction );


/**
 * This array is used to indicate which Config Pages to support when fulfilling
 * a request, and various attributes for each page.  Such attributes include:
 *     - Page Type
 *     - Page Number within the Page Type
 *     - What layer owns the page
 *     - Whether the page is persistent or not, and changeable or not
 *     - The maximum size of the page
 *     - Number of instances
 */
MPI_CFG_PAGE_ROUTER_ENTRY gMpiConfigPageRouterArray[] =
{
    /* This is an explanation of the fields. */
#if 0
    {
        PageType:               Use the MPI2_CONFIG_PAGETYPE_* definitions here,
        PageNum:                This is the page number within the page type,
        PageVersion:            This is the page version, and normally this is just 0 for non-MPI pages,
        PageOwnerHelperFlags:   Use the MPI2_CONFIG_PAGEATTR_* values,
        PageSize:               Store the maximum size of the page in 32-bit words here,
        NumInstances:           Most of the time there will only be one instance of a page in flash,
        PtrCurrPageAddr:        Don't use this as the init code will fill this in,
        HelperFunction:         This is the helper function for dynamic pages or pages that need adjustments,
    },
#endif

     /*************************************************************************
     * Traditional IOP controlled pages
     *************************************************************************/

    /* MPI2_CONFIG_PAGE_MAN_0 */
    {
        MPI2_CONFIG_PAGETYPE_MANUFACTURING,                     /* U8   PageType;               0x00 */
        0,                                                      /* U8   PageNum;                0x01 */
        MPI2_MANUFACTURING0_PAGEVERSION,                        /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_PERSISTENT,                        /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_OWNER_IOP         |
        MPI_CFG_CONFIG_PAGE_HELPER_POST_READ  |
        MPI_CFG_CONFIG_PAGE_VF_READ_PERM,                       /* U16 PageOwnerHelperFlags;    0x04 */
        sizeof(MPI2_CONFIG_PAGE_MAN_0) / sizeof(U32),           /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigHelperManPage0,                                /* MPI_CFG_STATUS (*HelperFunction)(); 0x10 */
    },

    /* MPI2_CONFIG_PAGE_MAN_1 */
    {
        MPI2_CONFIG_PAGETYPE_MANUFACTURING,                     /* U8   PageType;               0x00 */
        1,                                                      /* U8   PageNum;                0x01 */
        MPI2_MANUFACTURING1_PAGEVERSION,                        /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_PERSISTENT,                        /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_OWNER_IOP | MPI_CFG_CONFIG_PAGE_VF_READ_PERM,/* U16 PageOwnerHelperFlags; 0x04 */
        sizeof(MPI2_CONFIG_PAGE_MAN_1) / sizeof(U32),           /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        NULL,                                                   /* MPI_CFG_STATUS (*HelperFunction)(); 0x10 */
    },
#if 0
    /* MFG Page 5 reports the number of phys (numphys) and a WWID and DeviceName for each.
     * This doesn't readily apply to Atlas, so leaving this commented out. */
    /* MPI2_CONFIG_PAGE_MAN_5 */
    {
        MPI2_CONFIG_PAGETYPE_MANUFACTURING,                     /* U8   PageType;               0x00 */
        5,                                                      /* U8   PageNum;                0x01 */
        MPI2_MANUFACTURING5_PAGEVERSION,                        /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_PERSISTENT,                        /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_OWNER_IOP | MPI_CFG_CONFIG_PAGE_VF_READ_PERM
        | MPI_CFG_CONFIG_PAGE_INTERMEDIARY_PAGE
        | MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ
        | MPI_CFG_CONFIG_PAGE_HELPER_POST_WRITE
        | MPI_CFG_CONFIG_PAGE_HELPER_PRE_WRITE,                 /* U16 PageOwnerHelperFlags; 0x04 */
        sizeof(MPI2_CONFIG_PAGE_MAN_5) / sizeof(U32),           /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigHelperMfgPage5,                                /* MPI_CFG_STATUS (*HelperFunction)(); 0x10 */
    },
#endif

    /* MPI2_CONFIG_PAGE_MAN_7 */
    {
        MPI2_CONFIG_PAGETYPE_MANUFACTURING,                     /* U8   PageType;               0x00 */
        7,                                                      /* U8   PageNum;                0x01 */
        MPI2_MANUFACTURING7_PAGEVERSION,                        /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_PERSISTENT,                        /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_OWNER_IOP | MPI_CFG_CONFIG_PAGE_VF_READ_PERM,/* U16 PageOwnerHelperFlags; 0x04 */
        sizeof(MPI2_CONFIG_PAGE_MAN_7) / sizeof(U32),           /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        NULL,                                                   /* MPI_CFG_STATUS (*HelperFunction)(); 0x10 */
    },

    /* No need for Manufacturing Page 11.  Drivers and applications should not be touching it. */

    /* MPI2_CONFIG_PAGE_IO_UNIT_0 */
    {
        MPI2_CONFIG_PAGETYPE_IO_UNIT,                           /* U8   PageType;               0x00 */
        0,                                                      /* U8   PageNum;                0x01 */
        MPI2_IOUNITPAGE0_PAGEVERSION,                           /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_READ_ONLY,                         /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_OWNER_IOP       |
        MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ |
        MPI_CFG_CONFIG_PAGE_VF_READ_PERM,                       /* U16  PageOwnerHelperFlags;   0x04 */
        sizeof(MPI2_CONFIG_PAGE_IO_UNIT_0) / sizeof(U32),       /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigHelperIoUnitPage0,                             /* MPI_CFG_STATUS (*HelperFunction)(); 0x10 */
    },

    /* MPI2_CONFIG_PAGE_IO_UNIT_1 */
    /*
     * IO Unit Page 1 is not needed.  Handles FP configuration, ATA Security Freeze,
     * NCQ, Write Cache, Host Based Discovery, and Disabling IR.  None of those are
     * available here.
     *
     * Drivers and applications should not be touching it.
     */

    /* MPI2_CONFIG_PAGE_IO_UNIT_2 */
    /* Io Unit Page 2 is marked obsolete in the MPI spec. It is no longer required. */

    /* MPI2_CONFIG_PAGE_IO_UNIT_3 */
    {
        MPI2_CONFIG_PAGETYPE_IO_UNIT,                           /* U8   PageType;               0x00 */
        3,                                                      /* U8   PageNum;                0x01 */
        MPI2_IOUNITPAGE3_PAGEVERSION,                           /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_CHANGEABLE,                        /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_OWNER_IOP          |
        MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ    |
        MPI_CFG_CONFIG_PAGE_HELPER_POST_WRITE  |
        MPI_CFG_CONFIG_PAGE_VF_READ_PERM,                       /* U16  PageOwnerHelperFlags;   0x04 */
        sizeof(MPI2_CONFIG_PAGE_IO_UNIT_3) / sizeof(U32),       /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigHelperIoUnitPage3,                             /* MPI_CFG_STATUS (*HelperFunction)(); 0x10 */
    },

    /* MPI2_CONFIG_PAGE_IO_UNIT_4 */
    /* Io Unit Page 4 is marked obsolete in the MPI spec. It is no longer required. */

    /* MPI2_CONFIG_PAGE_IO_UNIT_5 */
    /*
     * Configures the RAID Accelerator.  Not available here.
     */

    /* MPI2_CONFIG_PAGE_IO_UNIT_6 */
    /*
     * Configures the RAID Accelerator base address.  Not available here.
     */

    /* MPI2_CONFIG_PAGE_IO_UNIT_7 */
    /*
     * TO-DO: Create a helper function to read temperature and power requirements.
     */

    /* MPI2_CONFIG_PAGE_IO_UNIT_8 */
    /*
     * Configures temperature sensors.
     *
     * TO-DO: Interface with the existing temperature sensors.
     */

    /* MPI2_CONFIG_PAGE_IO_UNIT_9 */
    /*
     * Reads from each temperature sensor.
     *
     * TO-DO: Interface with the existing temperature sensors.
     */

    /* MPI2_CONFIG_PAGE_IO_UNIT_10 */
    /*
     * For SR-IOV.  Not available here.
     */

    /* IO Unit 11 deals with spinup times and does nothing in Atlas */
    /* MPI2_CONFIG_PAGE_IO_UNIT_11 */
    {
        MPI2_CONFIG_PAGETYPE_IO_UNIT,                           /* U8   PageType;               0x00 */
        11,                                                     /* U8   PageNum;                0x01 */
        MPI26_IOUNITPAGE11_PAGEVERSION,                         /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_PERSISTENT,                        /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_OWNER_IOP    |
        MPI_CFG_CONFIG_PAGE_VF_READ_PERM,                       /* U16 PageOwnerHelperFlags;    0x04 */
        sizeof(MPI26_CONFIG_PAGE_IO_UNIT_11) / sizeof(U32),     /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        NULL,                                                   /* MPI_CFG_STATUS (*HelperFunction)(); 0x10 */
    },

    /* MPI2_CONFIG_PAGE_IOC_0 */
    {
        MPI2_CONFIG_PAGETYPE_IOC,                               /* U8   PageType;               0x00 */
        0,                                                      /* U8   PageNum;                0x01 */
        MPI2_IOCPAGE0_PAGEVERSION,                              /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_READ_ONLY,                         /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_OWNER_IOP       |
        MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ |
        MPI_CFG_CONFIG_PAGE_VF_READ_PERM,                       /* U16  PageOwnerHelperFlags;   0x04 */
        sizeof(MPI2_CONFIG_PAGE_IOC_0) / sizeof(U32),           /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigHelperIocPage0,                                /* MPI_CFG_STATUS (*HelperFunction)(); 0x10 */
    },

    /* MPI2_CONFIG_PAGE_IOC_1 */
    {
        MPI2_CONFIG_PAGETYPE_IOC,                               /* U8   PageType;               0x00 */
        1,                                                      /* U8   PageNum;                0x01 */
        MPI2_IOCPAGE1_PAGEVERSION,                              /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_CHANGEABLE,                        /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_OWNER_IOP         |
        MPI_CFG_CONFIG_PAGE_INSTANCE_PER_IOC  |
        MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ   |
        MPI_CFG_CONFIG_PAGE_HELPER_POST_WRITE |
        MPI_CFG_CONFIG_PAGE_VF_READ_PERM,                       /* U16  PageOwnerHelperFlags;   0x04 */
        sizeof(MPI2_CONFIG_PAGE_IOC_1) / sizeof(U32),           /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigHelperIocPage1,                                /* MPI_CFG_STATUS (*HelperFunction)(); 0x10 */
    },

    /* MPI2_CONFIG_PAGE_IOC_7 */
    {
        MPI2_CONFIG_PAGETYPE_IOC,                               /* U8   PageType;               0x00 */
        7,                                                      /* U8   PageNum;                0x01 */
        MPI2_IOCPAGE7_PAGEVERSION,                              /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_READ_ONLY,                         /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_OWNER_IOP       |
        MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ |
        MPI_CFG_CONFIG_PAGE_VF_READ_PERM,                       /* U16  PageOwnerHelperFlags;   0x04 */
        sizeof(MPI2_CONFIG_PAGE_IOC_7) / sizeof(U32),           /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigHelperIocPage7,                                /* MPI_CFG_STATUS (*HelperFunction)(); 0x10 */
    },

    /* MPI2_CONFIG_PAGE_IOC_8 */
    {
        MPI2_CONFIG_PAGETYPE_IOC,                               /* U8   PageType;               0x00 */
        8,                                                      /* U8   PageNum;                0x01 */
        MPI2_IOCPAGE8_PAGEVERSION,                              /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_PERSISTENT,                        /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_OWNER_IOP        |
        MPI_CFG_CONFIG_PAGE_HELPER_PRE_WRITE |
        MPI_CFG_CONFIG_PAGE_VF_READ_PERM,                          /* U16  PageOwnerHelperFlags;   0x04 */
        sizeof(MPI2_CONFIG_PAGE_IOC_8) / sizeof(U32),           /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigHelperIocPage8,                                /* MPI_CFG_STATUS (*HelperFunction)(); 0x10 */
    },

    /*
     * No need for BIOS pages 1 to 4.  Have to have an option ROM or HII
     * to justify their existance.  Drivers and applications should not be accessing these.
     */
    /* MPI2_CONFIG_PAGE_BIOS_1 */

    /* MPI2_CONFIG_PAGE_BIOS_2 */

    /* MPI2_CONFIG_PAGE_BIOS_3 */

    /* MPI2_CONFIG_PAGE_BIOS_4 */

    /*  MPI2_CONFIG_PAGE_LOG_0 */
    {
        MPI2_CONFIG_EXTPAGETYPE_LOG,                            /* U8   PageType;               0x00 */
        0,                                                      /* U8   PageNum;                0x01 */
        MPI2_LOG_0_PAGEVERSION,                                 /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_CHANGEABLE,                        /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_OWNER_IOP         |
        MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ   |
        MPI_CFG_CONFIG_PAGE_HELPER_POST_READ  |
        MPI_CFG_CONFIG_PAGE_HELPER_POST_WRITE |
        MPI_CFG_CONFIG_PAGE_VF_READ_PERM,                       /* U16  PageOwnerHelperFlags;   0x04 */
        sizeof(MPI2_CONFIG_PAGE_LOG_0) / sizeof(U32),           /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigHelperLogPage0,                                /* MPI_CFG_STATUS (*HelperFunction)(); 0x10 */
    },

    /*
     * No Driver Mapping page.
     */
    /* MPI2_CONFIG_PAGE_DRIVER_MAPPING_0 */
     /*************************************************************************
     * Traditional PL controlled pages
     *
     * These pages would normally be defined in PL, and we are taking some notes
     * on how PL handles this.  So if we ever need to drop PL in, this structure
     * will not change, and instead the pliConfigPage() in this file can be
     * removed.
     *************************************************************************/
#if MPI_VIRTUAL_PHY_ENABLED
    /* MPI2_CONFIG_PAGE_SAS_IO_UNIT_0 */
    {
        MPI2_CONFIG_EXTPAGETYPE_SAS_IO_UNIT,                    /* U8   PageType;               0x00 */
        0,                                                      /* U8   PageNum;                0x01 */
        MPI2_SASIOUNITPAGE0_PAGEVERSION,                        /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_READ_ONLY,                         /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_OWNER_IOP | MPI_CFG_CONFIG_PAGE_VF_READ_PERM
        | MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ,                  /* U16 PageOwnerHelperFlags;  0x04 */
        sizeof(MPI2_CONFIG_PAGE_SASIOUNIT_0) / sizeof(U32),     /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigHelperSasIoUnit0,                              /* MPI_CFG_STATUS (*HelperFunction)(); 0x10 */
    },

    /* MPI2_CONFIG_PAGE_SAS_IO_UNIT_1 */
    {
        MPI2_CONFIG_EXTPAGETYPE_SAS_IO_UNIT,                    /* U8   PageType;               0x00 */
        1,                                                      /* U8   PageNum;                0x01 */
        MPI2_SASIOUNITPAGE1_PAGEVERSION,                        /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_PERSISTENT,                        /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_OWNER_IOP | MPI_CFG_CONFIG_PAGE_VF_READ_PERM
        | MPI_CFG_CONFIG_PAGE_HELPER_POST_WRITE,                /* U16 PageOwnerHelperFlags;  0x04 */
        sizeof(MPI2_CONFIG_PAGE_SASIOUNIT_1) / sizeof(U32),     /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigHelperSasIoUnit1,                              /* MPI_CFG_STATUS (*HelperFunction)(); 0x10 */
    },
#endif /* MPI_VIRTUAL_PHY_ENABLED */

    /*
     * No need for SAS IO Unit Pages 5, 6, 7, 8, and 16.  All use features not available.
     * SAS IO Unit Page 5: SAS PHY power management.
     * SAS IO Unit Page 6: SAS port width modulation.
     * SAS IO Unit Page 7: SAS port width modulation.
     * SAS IO Unit Page 8: SAS port power management.
     * SAS IO Unit Page 16: FP and non-FP information.
     */
    /* MPI2_CONFIG_PAGE_SASIOUNIT_5 */

    /* MPI2_CONFIG_PAGE_SASIOUNIT_6 */

    /* MPI2_CONFIG_PAGE_SASIOUNIT_7 */

    /* MPI2_CONFIG_PAGE_SASIOUNIT_8 */

    /* MPI2_CONFIG_PAGE_SASIOUNIT16 */


    /*
     * Need to return the page header information, but not actually return the real page as
     * no SAS Expanders exist, nor do any pages with FIS information.  So use a dummy helper
     */
#if MPI_CONFIG_SAS_EXP_PAGES
    /* MPI2_CONFIG_PAGE_EXPANDER_0 */
    {
        MPI2_CONFIG_EXTPAGETYPE_SAS_EXPANDER,                   /* U8   PageType;               0x00 */
        0,                                                      /* U8   PageNum;                0x01 */
        MPI2_SASEXPANDER1_PAGEVERSION,                          /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_READ_ONLY,                         /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_OWNER_IOP | MPI_CFG_CONFIG_PAGE_VF_READ_PERM
        | MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ,/* U16 PageOwnerHelperFlags;  0x04 */
        sizeof(MPI2_CONFIG_PAGE_EXPANDER_1) / sizeof(U32),      /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigSasExpander0Read,                              /* MPI_CFG_STATUS (*HelperFunction)(); 0x10 */
    },

    /* MPI2_CONFIG_PAGE_EXPANDER_1 */
    {
        MPI2_CONFIG_EXTPAGETYPE_SAS_EXPANDER,                   /* U8   PageType;               0x00 */
        1,                                                      /* U8   PageNum;                0x01 */
        MPI2_SASEXPANDER1_PAGEVERSION,                          /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_READ_ONLY,                         /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ  |
        MPI_CFG_CONFIG_PAGE_OWNER_IOP | MPI_CFG_CONFIG_PAGE_VF_READ_PERM,/* U16 PageOwnerHelperFlags;  0x04 */
        sizeof(MPI2_CONFIG_PAGE_EXPANDER_1) / sizeof(U32),      /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigSasExpander1Read,                              /* MPI_CFG_STATUS (*HelperFunction)(); 0x10 */
    },
#endif /* MPI_CONFIG_SAS_EXP_PAGES */

    /* MPI2_CONFIG_PAGE_SAS_DEVICE_0 */
    {
        MPI2_CONFIG_EXTPAGETYPE_SAS_DEVICE,                     /* U8   PageType;               0x00 */
        0,                                                      /* U8   PageNum;                0x01 */
        MPI2_SASDEVICE0_PAGEVERSION,                            /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_READ_ONLY,                         /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_OWNER_IOP      |
        MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ  |
        MPI_CFG_CONFIG_PAGE_VF_READ_PERM,                          /* U16  PageOwnerHelperFlags;   0x04 */
        sizeof(MPI2_CONFIG_PAGE_SAS_DEV_0) / sizeof(U32),       /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigSasDevice0Read,                                                   /* MPI_CFG_STATUS (*HelperFunction)(); 0x10 */
    },

    /* MPI2_CONFIG_PAGE_SAS_DEVICE_1 */
    {
        MPI2_CONFIG_EXTPAGETYPE_SAS_DEVICE,                     /* U8   PageType;               0x00 */
        1,                                                      /* U8   PageNum;                0x01 */
        MPI2_SASDEVICE1_PAGEVERSION,                            /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_READ_ONLY,                         /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_OWNER_IOP      |
        MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ  |
        MPI_CFG_CONFIG_PAGE_VF_READ_PERM,                          /* U16  PageOwnerHelperFlags;   0x04 */
        sizeof(MPI2_CONFIG_PAGE_SAS_DEV_1) / sizeof(U32),       /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigReturnInvalidPage,                             /* MPI_CFG_STATUS (*HelperFunction)(); 0x10 */
    },

#if MPI_VIRTUAL_PHY_ENABLED
    /* MPI2_CONFIG_PAGE_SAS_PHY_0 */
    {
        MPI2_CONFIG_EXTPAGETYPE_SAS_PHY,                        /* U8   PageType;               0x00 */
        0,                                                      /* U8   PageNum;                0x01 */
        MPI2_SASPHY0_PAGEVERSION,                               /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_READ_ONLY,                         /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ  |
        MPI_CFG_CONFIG_PAGE_OWNER_IOP | MPI_CFG_CONFIG_PAGE_VF_READ_PERM,/* U16 PageOwnerHelperFlags;  0x04 */
        sizeof(MPI2_CONFIG_PAGE_SAS_PHY_0) / sizeof(U32),       /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigSasPhy0Read,                                   /* U16 (*HelperFunction)(); 0x10 */
    },

    /* MPI2_CONFIG_PAGE_SAS_PHY_1 */
    {
        MPI2_CONFIG_EXTPAGETYPE_SAS_PHY,                        /* U8   PageType;               0x00 */
        1,                                                      /* U8   PageNum;                0x01 */
        MPI2_SASPHY1_PAGEVERSION,                               /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_READ_ONLY,                         /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ  |
        MPI_CFG_CONFIG_PAGE_OWNER_IOP | MPI_CFG_CONFIG_PAGE_VF_READ_PERM,/* U16 PageOwnerHelperFlags;  0x04 */
        sizeof(MPI2_CONFIG_PAGE_SAS_PHY_1) / sizeof(U32),       /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigSasPhy1Read,                                   /* U16 (*HelperFunction)(); 0x10 */
    },

    /* MPI2_CONFIG_PAGE_SAS_PHY_2 */
    {
        MPI2_CONFIG_EXTPAGETYPE_SAS_PHY,                        /* U8   PageType;               0x00 */
        2,                                                      /* U8   PageNum;                0x01 */
        MPI2_SASPHY2_PAGEVERSION,                               /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_READ_ONLY,                         /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ  |
        MPI_CFG_CONFIG_PAGE_OWNER_IOP | MPI_CFG_CONFIG_PAGE_VF_READ_PERM,/* U16 PageOwnerHelperFlags;  0x04 */
        sizeof(MPI2_CONFIG_PAGE_SAS_PHY_2) / sizeof(U32),       /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigSasPhy2Read,                                   /* U16 (*HelperFunction)(); 0x10 */
    },

    /*
     * SAS PHY Page 3 and 4 utilize features that aren't available for virtual
     * PHYs.  So not including for now.
     */
    /* MPI2_CONFIG_PAGE_SAS_PHY_3 */
    /* MPI2_CONFIG_PAGE_SAS_PHY_4 */
#endif /* MPI_VIRTUAL_PHY_ENABLED */

    /* MPI2_CONFIG_PAGE_SAS_ENCLOSURE_0 */
    {
        MPI2_CONFIG_EXTPAGETYPE_ENCLOSURE,                      /* U8   PageType;               0x00 */
        0,                                                      /* U8   PageNum;                0x01 */
        MPI2_SASENCLOSURE0_PAGEVERSION,                         /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_READ_ONLY,                         /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ  |
        MPI_CFG_CONFIG_PAGE_OWNER_IOP | MPI_CFG_CONFIG_PAGE_VF_READ_PERM,/* U16 PageOwnerHelperFlags;  0x04 */
        sizeof(MPI2_CONFIG_PAGE_SAS_ENCLOSURE_0) / sizeof(U32), /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigSasEnclosure0Read,                             /* U16 (*HelperFunction)(); 0x10 */
    },

#if MPI_VIRTUAL_PHY_ENABLED
     /* MPI2_CONFIG_PAGE_SAS_PORT_0 */
    {
        MPI2_CONFIG_EXTPAGETYPE_SAS_PORT,                       /* U8   PageType;               0x00 */
        0,                                                      /* U8   PageNum;                0x01 */
        MPI2_SASPORT0_PAGEVERSION,                              /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_READ_ONLY,                         /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ  |
        MPI_CFG_CONFIG_PAGE_OWNER_IOP | MPI_CFG_CONFIG_PAGE_VF_READ_PERM,/* U16 PageOwnerHelperFlags;  0x04 */
        sizeof(MPI2_CONFIG_PAGE_SAS_PORT_0) / sizeof(U32),      /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        mpiConfigSasPort0Read,                                  /* U16 (*HelperFunction)(); 0x10 */
    },
#endif /* MPI_VIRTUAL_PHY_ENABLED */

     /* HALI_MFG_CONFIG_GPIO */
    {
        (HALI_MFG_CONFIG_GPIO_ID >> 8) & 0xFF,                  /* U8   PageType;               0x00 */
        (HALI_MFG_CONFIG_GPIO_ID & 0xFF),                       /* U8   PageNum;                0x01 */
        0,                                                      /* U8   PageVersion;            0x02 */
        MPI2_CONFIG_PAGEATTR_PERSISTENT,                        /* U8   PageAttribs;            0x03 */
        MPI_CFG_CONFIG_PAGE_OWNER_IOP | MPI_CFG_CONFIG_PAGE_VF_READ_PERM,/* U16 PageOwnerHelperFlags;  0x04 */
        sizeof(HALI_MFG_CONFIG_GPIO) / sizeof(U32),             /* U16  PageSize;               0x06 */
        1,                                                      /* U32  NumInstances;           0x08 */
        NULL, /* CfgPage Ptr */                                 /* PTR_PAGE_IOC PtrCurrPageAddr;   0x0C */
        NULL,                                                   /* U16 (*HelperFunction)(); 0x10 */
    },
};

/* This is the top level routing table. */
MPI_CFG_PAGE_ROUTER_TABLE gMpiConfigPageRouterTable = {
    sizeof(gMpiConfigPageRouterArray)/sizeof(gMpiConfigPageRouterArray[0]),
    gMpiConfigPageRouterArray
};

/**
 * @Name: mpiConfigSasDevGetDevHValid()
 *
 * @Description: This function determines whether the targeted Device Handle is
 *             valid.
 *
 * @param DevHandle Device handle to validate.
 * @param IocNum IOC performing the config request
 *
 * @retval TRUE if the Device Handle is valid and FALSE otherwise.
 *
 */
static BOOL mpiConfigSasDevGetDevHValid(PLI_DEV_HANDLE DevHandle, U32 IocNum)
{
    BOOL devValid = FALSE;
    if (    DevHandle != PLI_DEV_INVALID_HANDLE
        &&  DevHandle <= MPI_DEV_HANDLE_MAX_NUMBER )
    {
        if (    DevHandle == MPI_SES_DEV_HANDLE
#if MPI_VIRTUAL_PHY_ENABLED
            &&  gMpiInfo.IocInfo[IocNum].Flags.u.Bits.PhyEnabled == TRUE
#endif
            )
        {
            devValid = TRUE;
        }
#if MPI_VIRTUAL_PHY_ENABLED
        else if ( DevHandle == MPI_PHY_DEV_HANDLE )
        {
            devValid = TRUE;
        }
#endif
    }
    return ( devValid );
}

/**
 * @Name: mpiConfigSasDeviceGetDevHandle()
 *
 * @Description: This function determines the targeted Device Handle from the
 *              PageAddress and the list of allocated devices.
 *
 * @param PageAddr Page address used to determine DevHandle of the requested
 *                 page.
 * @param PtrIocLogInfo Pointer to iocLogInfo data to be returned in reply
 *                      message.
 * @param IocNum IOC performing the config request
 *
 * @retval Device handle or PLI_DEV_INVALID_HANDLE if no further devices.
 *
 * @note This function has multiple return statements.
 */
static PLI_DEV_HANDLE mpiConfigSasDeviceGetDevHandle(U32 PageAddr, PU32 PtrIocLogInfo, U32 IocNum)
{
    PLI_DEV_HANDLE devHandle = PageAddr & MPI2_SAS_EXPAND_PGAD_HANDLE_MASK;
    BOOL devValid;

    if ((   (PageAddr & MPI2_SAS_DEVICE_PGAD_FORM_MASK) != MPI2_SAS_DEVICE_PGAD_FORM_GET_NEXT_HANDLE )
        &&
        (   (PageAddr & MPI2_SAS_DEVICE_PGAD_FORM_MASK) != MPI2_SAS_DEVICE_PGAD_FORM_HANDLE) )
    {
        *PtrIocLogInfo = IOC_LOGINFO_PREFIX_PL | PL_LOGINFO_CODE_CONFIG_INVALID_PAGE_FORM;
        return( PLI_DEV_INVALID_HANDLE );
    }

    /* Right now this code is unnecessarily complicated since only two DevHs are supported,
     * but it was very easy to port this way. */
    if ( (PageAddr & MPI2_SAS_DEVICE_PGAD_FORM_MASK) == MPI2_SAS_DEVICE_PGAD_FORM_GET_NEXT_HANDLE )
    {
        devHandle++;
        devHandle &= MPI2_SAS_EXPAND_PGAD_HANDLE_MASK;

        /* NumDevHandles check is necessary for loop termination */
        while (     devHandle < MPI_DEV_HANDLE_MAX_NUMBER
                &&  mpiConfigSasDevGetDevHValid(devHandle, IocNum) == FALSE )
        {
            devHandle++;
        }
    }

    devValid = mpiConfigSasDevGetDevHValid(devHandle, IocNum);

    if ( devValid == FALSE )
    {
        *PtrIocLogInfo = IOC_LOGINFO_PREFIX_PL | PL_LOGINFO_CODE_CONFIG_INVALID_PAGE_NO_DEV;
        devHandle = PLI_DEV_INVALID_HANDLE;
    }
    return( devHandle );
}

/**
 * @Name: mpiConfigSasDevice0Read()
 *
 * @Description: This function writes Sas Device Page 0 data into the Page
 *             Buffer.
 *
 * @param PtrMsg Pointer to the message containing the request.
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 * @retval MPI2_IOCSTATUS_CONFIG_INVALID_PAGE if an invalid page was requested
 *
 * @note This function has multiple return statements.
 *
 */
static U16 mpiConfigSasDevice0Read(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction)
{
    PLI_DEV_HANDLE devHandle;
    U64 sasAddr;
    PLI_DEV_HANDLE parentDevH = PLI_DEV_INVALID_HANDLE;
    U32 pageAddr = PtrMsg->Config.PageAddress;
    PTR_PAGE_IOC ptrPage;

    MPI2_CONFIG_PAGE_SAS_DEV_0 * ptrSasDevicePage0 = (PTR_MPI2_CONFIG_PAGE_SAS_DEV_0)PtrPageRouterEntry->PtrCurrPageAddr;

    if (    HelperAction != MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ
        ||  PtrMsg->Config.Action != MPI2_CONFIG_ACTION_PAGE_READ_CURRENT )
    {
        return ( MPI2_IOCSTATUS_SUCCESS );
    }
    /* We are looking for AnyDevice */
    devHandle = mpiConfigSasDeviceGetDevHandle(pageAddr, &(PtrMsg->ConfigReply.IOCLogInfo), IocNum);
    if ( devHandle == PLI_DEV_INVALID_HANDLE )
    {
        return( MPI2_IOCSTATUS_FLAG_LOG_INFO_AVAILABLE | MPI2_IOCSTATUS_CONFIG_INVALID_PAGE );
    }


    mpiGetSasAddr(devHandle, IocNum, &sasAddr);
#if MPI_VIRTUAL_PHY_ENABLED
    if ( devHandle == MPI_PHY_DEV_HANDLE )
    {

        ptrSasDevicePage0->DeviceInfo = MPI2_SAS_DEVICE_INFO_END_DEVICE | MPI2_SAS_DEVICE_INFO_SSP_INITIATOR;
        parentDevH = PLI_DEV_INVALID_HANDLE;
    }
    else
#endif
    {
        ptrSasDevicePage0->DeviceInfo =         MPI2_SAS_DEVICE_INFO_END_DEVICE
                                            |   MPI2_SAS_DEVICE_INFO_SSP_TARGET
                                            |   MPI2_SAS_DEVICE_INFO_DIRECT_ATTACH
                                            |   MPI2_SAS_DEVICE_INFO_LSI_DEVICE
                                            |   MPI2_SAS_DEVICE_INFO_SEP;
#if MPI_VIRTUAL_PHY_ENABLED
        parentDevH = MPI_PHY_DEV_HANDLE;
#endif
    }
    /* Slot 0 for now.  Update from MfgPage7 later. */
    ptrSasDevicePage0->Slot = 0;
    ptrSasDevicePage0->EnclosureHandle = MPI_DIRECT_ATTACH_ENCL_HANDLE;

    ptrSasDevicePage0->SASAddress.Field.Low = SWAP_BYTES_IN_U32(sasAddr.Field.Low);
    ptrSasDevicePage0->SASAddress.Field.High = SWAP_BYTES_IN_U32(sasAddr.Field.High);

    ptrSasDevicePage0->ParentDevHandle = parentDevH;
    /* Hard fixed PHY.  Only PHY 0. */
    ptrSasDevicePage0->PhyNum          = 0;
    ptrSasDevicePage0->AccessStatus = 0;

    ptrSasDevicePage0->PhysicalPort = 0;

    ptrSasDevicePage0->MaxPortConnections = 1;

    ptrSasDevicePage0->DevHandle       = devHandle;
    /* Hard fixed PHY.  Only PHY 0.  No support for PHY Identifier renaming right now. */
    ptrSasDevicePage0->AttachedPhyIdentifier = 0;
    ptrSasDevicePage0->ZoneGroup = 0;

    ptrSasDevicePage0->DeviceName.Field.Low     = SWAP_BYTES_IN_U32(sasAddr.Field.Low);
    ptrSasDevicePage0->DeviceName.Field.High    = SWAP_BYTES_IN_U32(sasAddr.Field.High);

    ptrSasDevicePage0->Flags =  MPI2_SAS_DEVICE0_FLAGS_DEVICE_PRESENT
                             |  MPI2_SAS_DEVICE0_FLAGS_ENCL_LEVEL_VALID;


    ptrSasDevicePage0->PortGroups         = 0;
    ptrSasDevicePage0->DmaGroup           = 0;
    ptrSasDevicePage0->ControlGroup       = 0;
    ptrSasDevicePage0->EnclosureLevel     = 0;

    ptrPage = mpiConfigFindCurrentPage(MPI2_CONFIG_PAGETYPE_MANUFACTURING, 7);
    if ( ptrPage == NULL )
    {
        haliAssert(0, FAULT_CODE_BUG);
        return ( MPI2_IOCSTATUS_INTERNAL_ERROR );
    }
    else
    {
        U16 index = 0;
        /* Always use PHY 0 */
        U8 phyNum = 0;

        for (index = 0; index < MIN(ptrPage->MfgPage7.NumPhys,sizeof(U32)); index++ )
        {
            if ( ptrPage->MfgPage7.ConnectorInfo[phyNum].Connector[index] > ' ' )
            {
                ptrSasDevicePage0->ConnectorName[index] = ptrPage->MfgPage7.ConnectorInfo[phyNum].Connector[index];
            }
            else
            {
                /* If the source has a non-printable character, replace it with a space, per MPI. */
                ptrSasDevicePage0->ConnectorName[index] = ' ';
            }
        }
        ptrSasDevicePage0->Slot = ptrPage->MfgPage7.ConnectorInfo[phyNum].Slot;
        ptrSasDevicePage0->EnclosureLevel = ptrPage->MfgPage7.Flags & MPI2_MANPAGE7_FLAG_BASE_ENCLOSURE_LEVEL;
    }

    return( MPI2_IOCSTATUS_SUCCESS );
}


#if MPI_CONFIG_SAS_EXP_PAGES
/**
 * @Name: mpiConfigSasExpanderGetDevHandle()
 *
 * @Description: This function determines the targeted Expander Device Handle
 *              from the Expander PageAddress and the list of allocated devices.
 *
 * @param PageAddr Page address used to determine DevHandle of the requested
 *                 Expander page.
 * @param PtrIocLogInfo Pointer to IocLogInfo data to be returned in reply
 *                      message.
 *
 * @retval Device handle or PLI_DEV_INVALID_HANDLE if no further expanders.
 *
 * @note This function has multiple return statements.
 */
static PLI_DEV_HANDLE mpiConfigSasExpanderGetDevHandle(U32 PageAddr, PU32 PtrIocLogInfo)
{
    PLI_DEV_HANDLE devHandle = PageAddr & MPI2_SAS_EXPAND_PGAD_HANDLE_MASK;

    if (((PageAddr & MPI2_SAS_EXPAND_PGAD_FORM_MASK) != MPI2_SAS_EXPAND_PGAD_FORM_GET_NEXT_HNDL) &&
        ((PageAddr & MPI2_SAS_EXPAND_PGAD_FORM_MASK) != MPI2_SAS_EXPAND_PGAD_FORM_HNDL_PHY_NUM) &&
        ((PageAddr & MPI2_SAS_EXPAND_PGAD_FORM_MASK) != MPI2_SAS_EXPAND_PGAD_FORM_HNDL))
    {
        *PtrIocLogInfo = IOC_LOGINFO_PREFIX_PL | PL_LOGINFO_CODE_CONFIG_INVALID_PAGE_FORM;
        return( PLI_DEV_INVALID_HANDLE );
    }

    /* Never have a valid expander. */
    *PtrIocLogInfo = IOC_LOGINFO_PREFIX_PL | PL_LOGINFO_CODE_CONFIG_INVALID_PAGE_NO_DEV;
    devHandle = PLI_DEV_INVALID_HANDLE;

    return( devHandle );
}

/**
 * @Name: mpiConfigSasExpander0Read()
 *
 * @Description: This function reads Expander Page 0 data into the Page Buffer
 *              (Expander Device information).
 *
 * @param PtrMsg Pointer to the message containing the request.
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 * @retval MPI2_IOCSTATUS_CONFIG_INVALID_PAGE if an invalid page was requested
 *
 * @note This function has multiple return statements.
 */
static U16 mpiConfigSasExpander0Read(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction)
{
    UNUSED_PARAMETER(IocNum);

    if (    HelperAction != MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ
        ||  PtrMsg->Config.Action != MPI2_CONFIG_ACTION_PAGE_READ_CURRENT )
    {
        return ( MPI2_IOCSTATUS_SUCCESS );
    }
    /* No valid expanders.  Always return this error otherwise. */
    return( MPI2_IOCSTATUS_CONFIG_INVALID_PAGE );
}

/**
 * @Name: mpiConfigSasExpander1Read()
 *
 * @Description: This function reads Expander Page 1 data into the Page Buffer
 *              (Expander Phy information).
 *
 * @param PtrMsg Pointer to the message containing the request.
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 * @retval MPI2_IOCSTATUS_CONFIG_INVALID_PAGE if an invalid page was requested
 *
 * @note This function has multiple return statements.
 */
static U16 mpiConfigSasExpander1Read(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction)
{
    U32 pageAddr = PtrMsg->Config.PageAddress;
    PLI_DEV_HANDLE devHandle;
    U32 phyNum;
    PU32 ptrIocLogInfo = &(PtrMsg->ConfigReply.IOCLogInfo);

    UNUSED_PARAMETER(IocNum);
    if (    HelperAction != MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ
        ||  PtrMsg->Config.Action != MPI2_CONFIG_ACTION_PAGE_READ_CURRENT )
    {
        return ( MPI2_IOCSTATUS_SUCCESS );
    }

    if ( (pageAddr & MPI2_SAS_EXPAND_PGAD_FORM_MASK) == MPI2_SAS_EXPAND_PGAD_FORM_HNDL_PHY_NUM)
    {
        devHandle = mpiConfigSasExpanderGetDevHandle(pageAddr, ptrIocLogInfo);
        phyNum = (pageAddr & MPI2_SAS_EXPAND_PGAD_PHYNUM_MASK) >> MPI2_SAS_EXPAND_PGAD_PHYNUM_SHIFT;
    }
    else
    {
        *ptrIocLogInfo = IOC_LOGINFO_PREFIX_PL | PL_LOGINFO_CODE_CONFIG_INVALID_PAGE_FORM;
        return( MPI2_IOCSTATUS_FLAG_LOG_INFO_AVAILABLE | MPI2_IOCSTATUS_CONFIG_INVALID_PAGE );
    }

    if (devHandle == PLI_DEV_INVALID_HANDLE)
    {
        return( MPI2_IOCSTATUS_CONFIG_INVALID_PAGE );
    }

    /* No valid expanders.  Always return this error otherwise. */
    *ptrIocLogInfo = IOC_LOGINFO_PREFIX_PL | PL_LOGINFO_CODE_CONFIG_INVALID_PAGE_PHY | phyNum;
    return( MPI2_IOCSTATUS_FLAG_LOG_INFO_AVAILABLE | MPI2_IOCSTATUS_CONFIG_INVALID_PAGE );

}
#endif /* MPI_CONFIG_SAS_EXP_PAGES */


#if MPI_VIRTUAL_PHY_ENABLED
/**
 * @Name: mpiConfigSasPhyGetPhyNum()
 *
 * @Description: This function determines the targeted Phy from the PageAddress.
 *              The requested phy is validated and appropriate status is
 *              returned.
 *
 * @param PageAddr Page address used to determine PHY of the requested page.
 * @param PtrPhyNum Validated Phy number extracted from PageAddress.
 * @param PtrIocLogInfo LogInfo code to return if phy number is invalid.
 *
 * @retval MPI_CFG_STATUS_SUCCESS for valid phy.
 * @retval MPI_CFG_STATUS_INVALID_PAGE for an invalid phy.
 *
 */
static MPI_CFG_STATUS mpiConfigSasPhyGetPhyNum(U32 PageAddr, PU32 PtrPhyNum, PU32 PtrIocLogInfo)
{
    MPI_CFG_STATUS status = MPI_CFG_STATUS_INVALID_PAGE;
    const U16 hwNumControllerPhys = 1;

    *PtrPhyNum = (PageAddr & MPI2_SAS_PHY_PGAD_PHY_NUMBER_MASK);
    if (*PtrPhyNum < hwNumControllerPhys)
    {
        status = MPI_CFG_STATUS_SUCCESS;
    }
    else
    {
        *PtrIocLogInfo = IOC_LOGINFO_PREFIX_PL | PL_LOGINFO_CODE_CONFIG_INVALID_PAGE_PHY | *PtrPhyNum;
    }
    return( status );
}

/**
 * @Name: mpiConfigSasPhy0Read()
 *
 * @Description: This function writes Sas Phy Page 0 data into the Page Buffer
 *              (IO Unit Phy Info).
 *
 * @param PtrMsg Pointer to the message containing the request.
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 * @retval MPI2_IOCSTATUS_CONFIG_INVALID_PAGE if an invalid page was requested
 *
 * @note This function has multiple return statements.
 *
 */
static U16 mpiConfigSasPhy0Read(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction)
{
    PLI_DEV_HANDLE attDevH;
    U32 pageAddr = PtrMsg->Config.PageAddress;
    U32 phyNum;
    U8 linkRate;
    /* This is a virtual PHY. */
    U32 phyInfo = MPI2_SAS_PHYINFO_VIRTUAL_PHY;
    U32 attPhyInfo;
    PTR_MPI2_CONFIG_PAGE_SAS_PHY_0 ptrSasPhyPage0 = (PTR_MPI2_CONFIG_PAGE_SAS_PHY_0)PtrPageRouterEntry->PtrCurrPageAddr;
    PU32 ptrIocLogInfo = &(PtrMsg->ConfigReply.IOCLogInfo);

    UNUSED_PARAMETER(IocNum);
    if (    HelperAction != MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ
        ||  PtrMsg->Config.Action != MPI2_CONFIG_ACTION_PAGE_READ_CURRENT )
    {
        return ( MPI2_IOCSTATUS_SUCCESS );
    }

    if ( mpiConfigSasPhyGetPhyNum(pageAddr, &phyNum, ptrIocLogInfo) != MPI_CFG_STATUS_SUCCESS )
    {
        return( MPI2_IOCSTATUS_FLAG_LOG_INFO_AVAILABLE | MPI2_IOCSTATUS_CONFIG_INVALID_PAGE );
    }

    /* Fields that are independent of whether a device is attached or not */
    ptrSasPhyPage0->Reserved1 = 0;
    ptrSasPhyPage0->Reserved2 = 0;
    ptrSasPhyPage0->Reserved3 = 0;
    ptrSasPhyPage0->Reserved4 = 0;

    if ( gMpiInfo.IocInfo[IocNum].Flags.u.Bits.PhyEnabled == TRUE )
    {
        /* Get the Attached DevH ahead of time. */
        attDevH = MPI_SES_DEV_HANDLE;
        /* There isn't a real SAS IDENTIFY frame to provide the attached PHY information.
         * There maybe a use in the future for faking this information.  Leave it 0 for now. */
        attPhyInfo = 0;
        /* This PHY was only powered ON. */
        phyInfo = MPI2_SAS_PHYINFO_REASON_POWER_ON;
        linkRate = MPI25_SAS_NEG_LINK_RATE_12_0;
    }
    else
    {
        attDevH = PLI_DEV_INVALID_HANDLE;
        if ( gMpiInfo.IocInfo[IocNum].Flags.u.Bits.PhyEnabled == TRUE )
        {
            /* Normally with a real PHY this would be the Loss of Sync reason, but this is
             * a virtual PHY. */
            phyInfo = MPI2_SAS_PHYINFO_REASON_POWER_ON;
        }
        else
        {
            phyInfo = MPI2_SAS_PHYINFO_REASON_UNKNOWN;
        }
        attPhyInfo = 0;
        linkRate = MPI2_SAS_NEG_LINK_RATE_UNKNOWN_LINK_RATE;
    }
    /* The PHY's DevH owns the PHY. */
    ptrSasPhyPage0->OwnerDevHandle = phyNum;
    ptrSasPhyPage0->AttachedDevHandle = attDevH;
    ptrSasPhyPage0->AttachedPhyIdentifier = 0;
    ptrSasPhyPage0->AttachedPhyInfo = attPhyInfo;

    ptrSasPhyPage0->ProgrammedLinkRate = MPI25_SAS_PRATE_MAX_RATE_12_0 | MPI25_SAS_PRATE_MIN_RATE_12_0;
    ptrSasPhyPage0->HwLinkRate = MPI25_SAS_HWRATE_MAX_RATE_12_0 | MPI25_SAS_HWRATE_MIN_RATE_12_0;
    /*
     * TO-DO: Support increasing change count.  Only necessary if SES can be disabled
     * and enabled without a FW reset.
     */
    ptrSasPhyPage0->ChangeCount = 1;
    /* No SGPIO attached to the virtual PHY. */
    ptrSasPhyPage0->Flags = 0;
    ptrSasPhyPage0->PhyInfo = phyInfo;
    ptrSasPhyPage0->NegotiatedLinkRate = (linkRate << MPI2_SAS_NEG_LINK_RATE_SHIFT_LOGICAL) | linkRate;

    return( MPI2_IOCSTATUS_SUCCESS );
}

/**
 * @Name: mpiConfigSasPhy1Read()
 *
 * @Description: This function writes Sas Phy Page 1 data into the Page Buffer
 *               (IO Unit Phy Error Counters).
 *
 * @param PtrMsg Pointer to the message containing the request.
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 * @retval MPI2_IOCSTATUS_CONFIG_INVALID_PAGE if an invalid page was requested
 *
 * @note This feature is not available for virtual PHYs.
 *
 * @note This function has multiple return statements.
 */
static U16 mpiConfigSasPhy1Read(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction)
{
    U32 pageAddr = PtrMsg->Config.PageAddress;
    U32 phyNum;
    PTR_MPI2_CONFIG_PAGE_SAS_PHY_1 ptrSasPhyPage1 = (PTR_MPI2_CONFIG_PAGE_SAS_PHY_1)PtrPageRouterEntry->PtrCurrPageAddr;
    PU32 ptrIocLogInfo = &(PtrMsg->ConfigReply.IOCLogInfo);

    if (    HelperAction != MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ
        ||  PtrMsg->Config.Action != MPI2_CONFIG_ACTION_PAGE_READ_CURRENT )
    {
        return ( MPI2_IOCSTATUS_SUCCESS );
    }
    if (mpiConfigSasPhyGetPhyNum(pageAddr, &phyNum, ptrIocLogInfo) != MPI_CFG_STATUS_SUCCESS)
    {
        return( MPI2_IOCSTATUS_FLAG_LOG_INFO_AVAILABLE | MPI2_IOCSTATUS_CONFIG_INVALID_PAGE );
    }

    /* Update current counters */
    ptrSasPhyPage1->Reserved1 = 0;
    ptrSasPhyPage1->InvalidDwordCount = 0;
    ptrSasPhyPage1->RunningDisparityErrorCount = 0;
    ptrSasPhyPage1->LossDwordSynchCount = 0;
    ptrSasPhyPage1->PhyResetProblemCount = 0;

    return( MPI2_IOCSTATUS_SUCCESS );
}

/**
 * @Name: mpiConfigSasPhy2Read()
 *
 * @Description: This function writes Sas Phy Page 2 data into the Page Buffer
 *              (IO Unit Phy configurable event counters).
 *
 * @param PtrMsg Pointer to the message containing the request.
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 * @retval MPI2_IOCSTATUS_CONFIG_INVALID_PAGE if an invalid page was requested
 *
 * @note This function doesn't really provide any events as this feature is not
 *       available for virtual PHYs.
 *
 * @note This function has multiple return statements.
 */
static U16 mpiConfigSasPhy2Read(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction)
{
    U32 phyNum;
    U32 pageAddr = PtrMsg->Config.PageAddress;
    PTR_MPI2_CONFIG_PAGE_SAS_PHY_2 ptrSasPhyPage2 = (PTR_MPI2_CONFIG_PAGE_SAS_PHY_2)PtrPageRouterEntry->PtrCurrPageAddr;
    PU32 ptrIocLogInfo = &(PtrMsg->ConfigReply.IOCLogInfo);
    UNUSED_PARAMETER(IocNum);

    if (    HelperAction != MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ
        ||  PtrMsg->Config.Action != MPI2_CONFIG_ACTION_PAGE_READ_CURRENT )
    {
        return ( MPI2_IOCSTATUS_SUCCESS );
    }
    if (mpiConfigSasPhyGetPhyNum(pageAddr, &phyNum, ptrIocLogInfo) != MPI_CFG_STATUS_SUCCESS)
    {
        return( MPI2_IOCSTATUS_FLAG_LOG_INFO_AVAILABLE | MPI2_IOCSTATUS_CONFIG_INVALID_PAGE );
    }

    ptrSasPhyPage2->Reserved1    = 0;
    ptrSasPhyPage2->Reserved2    = 0;
    ptrSasPhyPage2->Reserved3    = 0;
    ptrSasPhyPage2->NumPhyEvents = 0;

    return( MPI2_IOCSTATUS_SUCCESS );
}
#endif /* MPI_VIRTUAL_PHY_ENABLED */

/**
 * @Name: mpiConfigSasEnclosureGetDevHandle()
 *
 * @Description: This function determines the targeted Device Handle from the
 *              PageAddress and the list of allocated devices.
 *
 * @param PageAddr Page address used to determine DevHandle of the requested
 *                 page.
 * @param PtrIocLogInfo Pointer to IocLogInfo data to be returned in reply
 *                      message.
 *
 * @return Device handle or PLI_DEV_INVALID_HANDLE if no further enclosures.
 *
 * @note This function has multiple return statements.
 */
static PLI_DEV_HANDLE mpiConfigSasEnclosureGetDevHandle(U32 PageAddr, PU32 PtrIocLogInfo)
{
    PLI_DEV_HANDLE devHandle = PageAddr & MPI2_SAS_ENCLOS_PGAD_HANDLE_MASK;
    BOOL           devValid;

    if (((PageAddr & MPI2_SAS_ENCLOS_PGAD_FORM_MASK) != MPI2_SAS_ENCLOS_PGAD_FORM_GET_NEXT_HANDLE) &&
        ((PageAddr & MPI2_SAS_ENCLOS_PGAD_FORM_MASK) != MPI2_SAS_ENCLOS_PGAD_FORM_HANDLE))
    {
        *PtrIocLogInfo = IOC_LOGINFO_PREFIX_PL | PL_LOGINFO_CODE_CONFIG_INVALID_PAGE_FORM;
        return( PLI_DEV_INVALID_HANDLE );
    }
    if ( (PageAddr & MPI2_SAS_ENCLOS_PGAD_FORM_MASK) == MPI2_SAS_ENCLOS_PGAD_FORM_GET_NEXT_HANDLE)
    {
        devHandle++;
        devHandle &= MPI2_SAS_ENCLOS_PGAD_HANDLE_MASK;
    }
    devValid = devHandle < (MPI_SES_DEV_HANDLE+1);

    if ( devValid==FALSE )
    {
        *PtrIocLogInfo = IOC_LOGINFO_PREFIX_PL | PL_LOGINFO_CODE_CONFIG_INVALID_PAGE_NO_DEV;
        devHandle = PLI_DEV_INVALID_HANDLE;
    }

    return( devHandle );
}

/**
 * @Name: mpiConfigSasEnclosure0Read()
 *
 * @Description: This function writes SAS Enclosure Page 0 data into the Page
 *              Buffer.
 *
 * @param PtrMsg Pointer to the message containing the request.
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 * @retval MPI2_IOCSTATUS_CONFIG_INVALID_PAGE if an invalid page was requested
 *
 * @note This function has multiple return statements.
 */
static U16 mpiConfigSasEnclosure0Read(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction)
{
    U32 pageAddr = PtrMsg->Config.PageAddress;
    PTR_MPI2_CONFIG_PAGE_SAS_ENCLOSURE_0 ptrSasEnclPage0 = (PTR_MPI2_CONFIG_PAGE_SAS_ENCLOSURE_0)PtrPageRouterEntry->PtrCurrPageAddr;
    PU32 ptrIocLogInfo = &(PtrMsg->ConfigReply.IOCLogInfo);
    PLI_DEV_HANDLE devHandle;
    U64 eli;
    U8 startSlot;
    U8 numSlots;
    PTR_PAGE_IOC ptrPage;

    UNUSED_PARAMETER(IocNum);
    if (    HelperAction != MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ
        ||  PtrMsg->Config.Action != MPI2_CONFIG_ACTION_PAGE_READ_CURRENT )
    {
        return ( MPI2_IOCSTATUS_SUCCESS );
    }

    devHandle = mpiConfigSasEnclosureGetDevHandle(pageAddr, ptrIocLogInfo);
    if (devHandle == PLI_DEV_INVALID_HANDLE)
    {
        return( MPI2_IOCSTATUS_FLAG_LOG_INFO_AVAILABLE | MPI2_IOCSTATUS_CONFIG_INVALID_PAGE );
    }

    ptrSasEnclPage0->Reserved1 = 0;
    ptrSasEnclPage0->Reserved2 = 0;
    ptrSasEnclPage0->Reserved3 = 0;
    ptrSasEnclPage0->ChassisSlot = 0;
    ptrSasEnclPage0->EnclosureHandle = devHandle;

#if MPI_VIRTUAL_PHY_ENABLED
    if( gMpiInfo.IocInfo[IocNum].Flags.u.Bits.PhyEnabled == TRUE )
    {
        ptrSasEnclPage0->Flags  = MPI2_SAS_ENCLS0_FLAGS_MNG_SES_ENCLOSURE;
        ptrSasEnclPage0->SEPDevHandle = MPI_SES_DEV_HANDLE;
    }
    else
    {
        ptrSasEnclPage0->Flags  = MPI2_SAS_ENCLS0_FLAGS_MNG_UNKNOWN;
        ptrSasEnclPage0->SEPDevHandle = PLI_DEV_INVALID_HANDLE;
    }
#else
    ptrSasEnclPage0->Flags  = MPI2_SAS_ENCLS0_FLAGS_MNG_SES_ENCLOSURE;
    ptrSasEnclPage0->SEPDevHandle = MPI_SES_DEV_HANDLE;
#endif

    ptrSasEnclPage0->Flags |= MPI2_SAS_ENCLS0_FLAGS_ENCL_LEVEL_VALID;
    mpiGetDirectAttachEnclInfo(&(startSlot),
                               &numSlots,
                               NULL,
                               &(eli) );
    ptrSasEnclPage0->StartSlot = startSlot;
    ptrSasEnclPage0->NumSlots = numSlots;
    ptrSasEnclPage0->EnclosureLogicalID.Field.High = eli.Field.High;
    ptrSasEnclPage0->EnclosureLogicalID.Field.Low = eli.Field.Low;

    ptrPage = mpiConfigFindCurrentPage(MPI2_CONFIG_PAGETYPE_MANUFACTURING, 7);
    if ( ptrPage == NULL )
    {
        haliAssert(0, FAULT_CODE_BUG);
        return ( MPI2_IOCSTATUS_INTERNAL_ERROR );
    }
    ptrSasEnclPage0->EnclosureLevel = (ptrPage->MfgPage7.Flags & MPI2_MANPAGE7_FLAG_BASE_ENCLOSURE_LEVEL) != 0;

    return( MPI2_IOCSTATUS_SUCCESS );
}

#if MPI_VIRTUAL_PHY_ENABLED
/**
 * @Name: mpiConfigSasPortGetPortNum()
 *
 * @Description: This function determines the targeted Port # from the
 *             PageAddress.
 *
 * @param PageAddr Page address used to determine Port Number of the requested
 *                 SAS Port page.
 * @param PtrIocLogInfo Pointer to IocLogInfo data to be returned in reply
 *                      message.
 * @param PtrPortNum Pointer to save the port number.
 *
 * @retval MPI_CFG_STATUS_SUCCESS if the request is for a valid port
 * @retval MPI_CFG_STATUS_FAILURE if the request is for an invalid port
 *
 * @note This function has multiple return statements.
 */
static MPI_CFG_STATUS mpiConfigSasPortGetPortNum(U32 PageAddr, PU32 PtrIocLogInfo, PU8 PtrPortNum)
{
    U8     portId;
    BOOL    portValid;
    MPI_CFG_STATUS status = MPI_CFG_STATUS_SUCCESS;
    const U16 hwNumControllerPhys = 1;

    if(((PageAddr & MPI2_SASPORT_PGAD_FORM_MASK) != MPI2_SASPORT_PGAD_FORM_GET_NEXT_PORT) &&
        ((PageAddr & MPI2_SASPORT_PGAD_FORM_MASK) != MPI2_SASPORT_PGAD_FORM_PORT_NUM))
    {
        *PtrIocLogInfo = IOC_LOGINFO_PREFIX_PL | PL_LOGINFO_CODE_CONFIG_INVALID_PAGE_FORM;
        return( MPI_CFG_STATUS_FAILURE );
    }

    portId = PageAddr & MPI2_SASPORT_PGAD_PORTNUMBER_MASK;

    if ( (PageAddr & MPI2_SASPORT_PGAD_FORM_MASK) == MPI2_SASPORT_PGAD_FORM_GET_NEXT_PORT)
    {
        portId++;

        portId &= (U8)MPI2_SASPORT_PGAD_PORTNUMBER_MASK;
    }

    portValid = portId < hwNumControllerPhys;

    if ( portValid==FALSE )
    {
        *PtrIocLogInfo = IOC_LOGINFO_PREFIX_PL | PL_LOGINFO_CODE_CONFIG_INVALID_PAGE_NO_DEV;
        status = MPI_CFG_STATUS_FAILURE;
    }
    else
    {
        *PtrPortNum = portId;
    }

    return( status );
}

/**
 * @Name: mpiConfigSasPort0Read()
 *
 * @Description: This function writes SAS Port Page 0 data into the page buffer.
 *
 * @param PtrMsg Pointer to the message containing the request.
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 * @retval MPI2_IOCSTATUS_CONFIG_INVALID_PAGE if an invalid page was requested
 *
 * @note This function has multiple return statements.
 */
static U16 mpiConfigSasPort0Read(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction)
{
    U32 pageAddr = PtrMsg->Config.PageAddress;
    PTR_MPI2_CONFIG_PAGE_SAS_PORT_0 ptrSasPortPage0 = (PTR_MPI2_CONFIG_PAGE_SAS_PORT_0)PtrPageRouterEntry->PtrCurrPageAddr;
    PU32 ptrIocLogInfo = &(PtrMsg->ConfigReply.IOCLogInfo);
    U8 portId;
    U64 sasAddr;

    UNUSED_PARAMETER(IocNum);

    if (    HelperAction != MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ
        ||  PtrMsg->Config.Action != MPI2_CONFIG_ACTION_PAGE_READ_CURRENT )
    {
        return ( MPI2_IOCSTATUS_SUCCESS );
    }
    if ( mpiConfigSasPortGetPortNum(pageAddr, ptrIocLogInfo, &portId) != MPI_CFG_STATUS_SUCCESS )
    {
        return( MPI2_IOCSTATUS_FLAG_LOG_INFO_AVAILABLE | MPI2_IOCSTATUS_CONFIG_INVALID_PAGE );
    }
    else
    {
        mpiGetSasAddr(MPI_PHY_DEV_HANDLE, IocNum, &sasAddr);
    }

    ptrSasPortPage0->PortNumber           = (U8) portId;
    ptrSasPortPage0->PhysicalPort         = (U8) portId;
    ptrSasPortPage0->PortWidth            = 1;
    ptrSasPortPage0->PhysicalPortWidth    = 1;
    ptrSasPortPage0->ZoneGroup            = 0;
    ptrSasPortPage0->Reserved1            = 0;
    ptrSasPortPage0->Reserved2            = 0;
    /* This is the SAS Address and Device Info of the initiator. */
    ptrSasPortPage0->SASAddress.Field.High= SWAP_BYTES_IN_U32(sasAddr.Field.High);
    ptrSasPortPage0->SASAddress.Field.Low = SWAP_BYTES_IN_U32(sasAddr.Field.Low);
    ptrSasPortPage0->DeviceInfo           = MPI2_SAS_DEVICE_INFO_SSP_INITIATOR;
    ptrSasPortPage0->Reserved3            = 0;
    ptrSasPortPage0->Reserved4            = 0;

    return( MPI2_IOCSTATUS_SUCCESS );
}

/**
 * @Name: mpiConfigHelperSasIoUnit0()
 *
 * @Description: This function reads SAS IO Unit Page 0 data into the page
 *             buffer.
 *
 * @param PtrMsg Pointer to the message containing the request.
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 * @retval MPI2_IOCSTATUS_CONFIG_INVALID_PAGE if an invalid page was requested
 */
static U16 mpiConfigHelperSasIoUnit0(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction)
{
    MPI2_CONFIG_PAGE_SASIOUNIT_0 * ptrSasIoUnitPage0 = (PTR_MPI2_CONFIG_PAGE_SASIOUNIT_0)PtrPageRouterEntry->PtrCurrPageAddr;

    /* Should only get read and writes to current page. */
    if ( HelperAction == MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ )
    {
        ptrSasIoUnitPage0->Reserved1 = 0;
        /* Only 1 PHY. */
        ptrSasIoUnitPage0->NumPhys = 1;
        ptrSasIoUnitPage0->Reserved2 = 0;
        ptrSasIoUnitPage0->Reserved3 = 0;
        /* Fill in that PHY's data. */
        ptrSasIoUnitPage0->PhyData[0].Port = 0;
        ptrSasIoUnitPage0->PhyData[0].PortFlags = gMpiInfo.IocInfo[IocNum].Flags.u.Bits.AutoPortConfig & MPI2_SASIOUNIT0_PORTFLAGS_AUTO_PORT_CONFIG;
        ptrSasIoUnitPage0->PhyData[0].PhyFlags = (gMpiInfo.IocInfo[IocNum].Flags.u.Bits.PhyEnabled ) ? 0 : MPI2_SASIOUNIT0_PHYFLAGS_PHY_DISABLED;
        ptrSasIoUnitPage0->PhyData[0].ControllerPhyDeviceInfo =     MPI2_SAS_DEVICE_INFO_END_DEVICE
                                                                |   MPI2_SAS_DEVICE_INFO_SSP_INITIATOR
                                                                |   MPI2_SAS_DEVICE_INFO_DIRECT_ATTACH
                                                                |   MPI2_SAS_DEVICE_INFO_LSI_DEVICE;
        ptrSasIoUnitPage0->PhyData[0].ControllerDevHandle = MPI_PHY_DEV_HANDLE;
        if ( gMpiInfo.IocInfo[IocNum].Flags.u.Bits.PhyEnabled == TRUE )
        {
            ptrSasIoUnitPage0->PhyData[0].NegotiatedLinkRate = (MPI25_SAS_NEG_LINK_RATE_12_0 << MPI2_SAS_NEG_LINK_RATE_SHIFT_LOGICAL) | MPI25_SAS_NEG_LINK_RATE_12_0;
            ptrSasIoUnitPage0->PhyData[0].AttachedDevHandle = MPI_SES_DEV_HANDLE;
        }
        else
        {
            ptrSasIoUnitPage0->PhyData[0].NegotiatedLinkRate = (MPI2_SAS_NEG_LINK_RATE_UNKNOWN_LINK_RATE << MPI2_SAS_NEG_LINK_RATE_SHIFT_LOGICAL) | MPI2_SAS_NEG_LINK_RATE_UNKNOWN_LINK_RATE;
            ptrSasIoUnitPage0->PhyData[0].AttachedDevHandle = PLI_DEV_INVALID_HANDLE;
        }
        ptrSasIoUnitPage0->PhyData[0].DiscoveryStatus = 0;

        ptrSasIoUnitPage0->PhyData[0].Reserved = 0;
    }

    return (MPI2_IOCSTATUS_SUCCESS);

}

/**
 * @Name: mpiConfigHelperSasIoUnit1()
 *
 * @Description: This function takes SAS IO Unit Page 1 data being written into
 *             the current page and applies the new settings.
 *
 * @param PtrMsg Pointer to the message containing the request.
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 * @retval MPI2_IOCSTATUS_CONFIG_INVALID_PAGE if an invalid page was requested
 *
 * @note This function has multiple return statements.
 */
static U16 mpiConfigHelperSasIoUnit1(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction)
{
    MPI2_CONFIG_PAGE_SASIOUNIT_1 * ptrSasIoUnitPage1 = (PTR_MPI2_CONFIG_PAGE_SASIOUNIT_1)PtrPageRouterEntry->PtrCurrPageAddr;
    PTR_PAGE_IOC ptrPage;
    U8 needLR;

    /* Should only get read and writes to current page.  Just return a success if there are no
     * PHYs in the written data (NOP). */
    if (    HelperAction != MPI_CFG_CONFIG_PAGE_HELPER_POST_WRITE
        ||  PtrMsg->Config.Action != MPI2_CONFIG_ACTION_PAGE_WRITE_CURRENT
        ||  ptrSasIoUnitPage1->NumPhys < 1 )
    {
        return ( MPI2_IOCSTATUS_SUCCESS );
    }
    {
        const U8 maxRate = (ptrSasIoUnitPage1->PhyData[0].MaxMinLinkRate & MPI2_SAS_HWRATE_MAX_RATE_MASK);
        const U8 minRate = (ptrSasIoUnitPage1->PhyData[0].MaxMinLinkRate & MPI2_SAS_HWRATE_MIN_RATE_MASK);

        /* Make sure the Min and Max are between 3 and 12 Gbps (inclusive). Also
         * make sure the Min is not greater than the Max. */
        if (    maxRate < MPI2_SAS_HWRATE_MAX_RATE_3_0
            ||  maxRate > MPI25_SAS_HWRATE_MAX_RATE_12_0
            ||  minRate < MPI2_SAS_HWRATE_MIN_RATE_3_0
            ||  minRate > MPI25_SAS_HWRATE_MIN_RATE_12_0
            ||  minRate > (maxRate >> 4) )
        {
            return ( MPI2_IOCSTATUS_CONFIG_INVALID_DATA );
        }
    }
    /* There are several fields that really shouldn't take effect as we are talking to
     * a virtual PHY, and these new settings have to be propagated to the SEP's database.
     *  - Max Link Rate
     *  - Min Link Rate
     *  - Controller PHY Device Info
     *
     *  We do want the following to propagate:
     *  - Reset of the link with a Link Rate change (expected behavior per SAS for the SEP), Port Flags,
     *    PHY Flags, and Controller PHY Device Info.
     *  - Auto Port Config
     *  - PHY Disable
     */

    ptrPage = mpiConfigFindCurrentPage(MPI2_CONFIG_EXTPAGETYPE_SAS_IO_UNIT, 1);
    if ( ptrPage == NULL )
    {
        haliAssert(0, FAULT_CODE_BUG);
        return ( MPI2_IOCSTATUS_INTERNAL_ERROR );
    }

    /* Check for conditions that cause a link reset (changing the below fields). */
    needLR = ((ptrPage->SasIoUnitPage1.PhyData[0].PortFlags      != ptrSasIoUnitPage1->PhyData[0].PortFlags)      ||
              (ptrPage->SasIoUnitPage1.PhyData[0].PhyFlags       != ptrSasIoUnitPage1->PhyData[0].PhyFlags)       ||
              (ptrPage->SasIoUnitPage1.PhyData[0].MaxMinLinkRate != ptrSasIoUnitPage1->PhyData[0].MaxMinLinkRate) ||
              (ptrPage->SasIoUnitPage1.PhyData[0].ControllerPhyDeviceInfo  != ptrSasIoUnitPage1->PhyData[0].ControllerPhyDeviceInfo));

    gMpiInfo.IocInfo[IocNum].Flags.u.Bits.PhyEnabled = (ptrPage->SasIoUnitPage0.PhyData[0].PhyFlags & MPI2_SASIOUNIT0_PHYFLAGS_PHY_DISABLED) == 0;

    gMpiInfo.IocInfo[IocNum].Flags.u.Bits.AutoPortConfig = (ptrPage->SasIoUnitPage0.PhyData[0].PortFlags & MPI2_SASIOUNIT0_PORTFLAGS_AUTO_PORT_CONFIG) != 0;
    if ( needLR == TRUE )
    {
        /*
         * TO-DO:  Need a call to reset this IOC's SEP.
         */
    }
    return ( MPI2_IOCSTATUS_SUCCESS );
}
#endif /* MPI_VIRTUAL_PHY_ENABLED */

#if 0
/**
 * @Name: mpiConfigHelperMfgPage5()
 *
 * @Description: This function reads data for Manufacturing Page 5.
 *
 * @param PtrMsg Pointer to the config page buffer
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to IocLogInfo data to be returned
 *                           in reply message.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 */
static U16 mpiConfigHelperMfgPage5( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction )
{
    PTR_MPI2_CONFIG_PAGE_MAN_5 ptrManPg5 = (PTR_MPI2_CONFIG_PAGE_MAN_5)PtrPageRouterEntry->PtrCurrPageAddr;
    U32 tempBufLen = gMpiCfgInfo.MaxPersistPageSzBytes;
    PU32 tempBuf = gMpiCfgInfo.PtrTempRWPageBuffer;
    U16 iocStatus;

    UNUSED_PARAMETER(HelperAction);
    if ( HelperAction == MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ
        &&  PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_READ_NVRAM )
    {
        iocStatus = mpiConfigReadHALIPage(MPI2_CONFIG_ACTION_PAGE_READ_NVRAM,
                                          PtrPageRouterEntry->PageNum,
                                          PtrPageRouterEntry->PageType,
                                          tempBuf, tempBufLen, 0 );
    }
    if ( HelperAction == MPI_CFG_CONFIG_PAGE_HELPER_PRE_WRITE
        &&  PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_WRITE_NVRAM )
    {
    }
    if ( HelperAction == MPI_CFG_CONFIG_PAGE_HELPER_POST_WRITE
        &&  PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_DEFAULT )
    {
    }

    return( MPI2_IOCSTATUS_SUCCESS );
}
#endif

/**
 * @Name: mpiConfigHelperIoUnitPage0()
 *
 * @Description: This function reads data for IO Unit Page 0.
 *
 * @param PtrMsg Pointer to the config page buffer
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to IocLogInfo data to be returned
 *                           in reply message.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 *
 * @note This function has multiple return statements.
 */
static U16 mpiConfigHelperIoUnitPage0( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction )
{
    PTR_MPI2_CONFIG_PAGE_IO_UNIT_0 ptrIoUnitPage0 = (PTR_MPI2_CONFIG_PAGE_IO_UNIT_0)PtrPageRouterEntry->PtrCurrPageAddr;
    PMG_PCIE_MPT_PROP pcieMptProp;

    if ( (HelperAction == MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ)  &&
         (PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_READ_CURRENT) )
    {
        /* Config page header was already filled in.  Fill in the rest of the data. */
        ptrIoUnitPage0->NvdataVersionDefault.Word = 0;
        ptrIoUnitPage0->NvdataVersionPersistent.Word = 0;

        pmgiGetMptProp(IocNum, &pcieMptProp);
        ptrIoUnitPage0->UniqueValue = pcieMptProp.PcieSN;
    }

    return( MPI2_IOCSTATUS_SUCCESS );
}

/**
 * @Name: mpiConfigHelperIoUnitPage3()
 *
 * @Description: Update GPIO status upon config page request
 *
 * @param PtrMsg Pointer to the config page buffer
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to IocLogInfo data to be returned
 *                           in reply message.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 *
 * @note This function has multiple return statements.
 */
static U16 mpiConfigHelperIoUnitPage3( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction )
{
    PTR_MPI2_CONFIG_PAGE_IO_UNIT_3 ptrIoUnitPage3 = (PTR_MPI2_CONFIG_PAGE_IO_UNIT_3)PtrPageRouterEntry->PtrCurrPageAddr;
    U32 maxGpio, idx;

    /* Calculate the maximum number of GPIOVals in this page by subtracting the other
     * struct members' size from the total page size */
    maxGpio = ( (PtrPageRouterEntry->PageSize * sizeof(U32))
                - OFFSETOF(MPI2_CONFIG_PAGE_IO_UNIT_3, GPIOVal) )
              / sizeof(ptrIoUnitPage3->GPIOVal[0]);
    maxGpio = MIN( maxGpio, HALI_GPIO_MAX );

    if ( HelperAction == MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ  &&
         PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_READ_CURRENT )
    {
        /* Config page header was already filled in.  Fill in the rest of the data. */
        ptrIoUnitPage3->Reserved1 = 0;
        ptrIoUnitPage3->Reserved2 = 0;

        ptrIoUnitPage3->GPIOCount = HALI_GPIO_MAX;
        for (idx=0; idx < maxGpio; idx++)
        {
            HALI_GPIO_PIN gpioNum = (HALI_GPIO_PIN)idx;
            HALI_GPIO_PIN_CONFIG config;
            HALI_GPIO_DIRECTION direction;
            HALI_GPIO_SETTING setting;
            HALI_GPIO_STATUS status;

            ptrIoUnitPage3->GPIOVal[idx] = 0;

            /* Get function value */
            status = haliGpioPinGetConfiguration( &config, gpioNum );
            if( status != HALI_GPIO_SUCCESS )
            {
                ptrIoUnitPage3->GPIOVal[idx] = (config.AltDataSelect
                                                << MPI2_IOUNITPAGE3_GPIO_FUNCTION_SHIFT);
            }

            /* Get GPIO settings */
            direction = haliGpioGetDataDirection( gpioNum );
            if( direction == HALI_GPIO_DIRECTION_INPUT )
            {
                setting = haliGpioGetDataIn( gpioNum );
            }
            else if( direction != HALI_GPIO_DIRECTION_DISABLE )
            {
                setting = haliGpioGetDataOut( gpioNum );
            }
            else
            {
                setting = HALI_GPIO_SETTING_ERROR;
            }
            if( setting != HALI_GPIO_SETTING_ERROR )
            {
                ptrIoUnitPage3->GPIOVal[idx] |= (setting == HALI_GPIO_CLEAR) ?
                                                MPI2_IOUNITPAGE3_GPIO_SETTING_OFF :
                                                MPI2_IOUNITPAGE3_GPIO_SETTING_ON;
            }
        }
    }
    else if ( HelperAction == MPI_CFG_CONFIG_PAGE_HELPER_POST_WRITE  &&
              PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_WRITE_CURRENT )
    {
        maxGpio = MIN( maxGpio, ptrIoUnitPage3->GPIOCount);

        for (idx=0; idx < maxGpio; idx++)
        {
            HALI_GPIO_PIN gpioNum = (HALI_GPIO_PIN)idx;
            HALI_GPIO_PIN_CONFIG config;
            HALI_GPIO_DIRECTION direction;
            HALI_GPIO_SETTING setting;
            HALI_GPIO_STATUS status;

            /* Set function value */
            status = haliGpioPinGetConfiguration( &config, gpioNum );
            config.AltDataSelect = (ptrIoUnitPage3->GPIOVal[idx]
                                    & MPI2_IOUNITPAGE3_GPIO_FUNCTION_MASK)
                                   >> MPI2_IOUNITPAGE3_GPIO_FUNCTION_SHIFT;
            if( status != HALI_GPIO_SUCCESS )
            {
                haliGpioPinConfigure( &config, gpioNum );
            }

            /* Set GPIO ouput if direction is out */
            direction = haliGpioGetDataDirection( gpioNum );
            if( direction != HALI_GPIO_DIRECTION_INPUT  &&
                direction != HALI_GPIO_DIRECTION_DISABLE )
            {
                setting = (ptrIoUnitPage3->GPIOVal[idx] & MPI2_IOUNITPAGE3_GPIO_SETTING_ON) ?
                          HALI_GPIO_SET : HALI_GPIO_CLEAR;
                haliGpioSetDataOut( gpioNum, setting);
            }
        }
    }

    return( MPI2_IOCSTATUS_SUCCESS );
}

#if 0
/*
 * TO-DO: Write a helper for IO Unit Page 7 (various temperatures and power requirements)
 *        Some of these functions depend on non-FPGA builds to fully test.
 */
/**
 * @Name: mpiConfigHelperIoUnitPage7()
 *
 * @Description: Update power and temperature status upon config page request
 *
 * @param PtrMsg Pointer to the config page buffer
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to IocLogInfo data to be returned
 *                           in reply message.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 *
 * @note This function has multiple return statements.
 */
static U16 mpiConfigHelperIoUnitPage7( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction )
{
    PTR_MPI2_CONFIG_PAGE_IO_UNIT_7 ptrIoUnitPage7 = (PTR_MPI2_CONFIG_PAGE_IO_UNIT_7)PtrPageRouterEntry->PtrCurrPageAddr;
    U16     status            = MPI2_IOCSTATUS_INVALID_FUNCTION;
    BOOL    tempSensorPresent = FALSE;
    BOOL    tempDataValid     = FALSE;
    S16     tempInCelsius     = 0;
    BOOL    secCPUPresent     = FALSE;
    BOOL    secCPUEnabled     = FALSE;
    U8      pciWidth          = 0xFF;
    U8      pciSpeed          = 0xFF;
    U32     iocSpeedMode      = IOP_PWR_MGMT_FULL_SPEED_MODE;
    U32 connectorsNotPoweredBits = 0;

    UNUSED_PARAMETER(IocNum);
    UNUSED_PARAMETER(HelperAction);

    if ( PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_HEADER )
    {
        status = MPI2_IOCSTATUS_SUCCESS;
    }
    else if ( HelperAction == MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ  &&
              PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_READ_CURRENT )
    {
        ptrIoUnitPage7->Reserved3 = 0;
        ptrIoUnitPage7->Reserved6 = 0;
        ptrIoUnitPage7->Reserved7 = 0;
        ptrIoUnitPage7->CurrentPowerMode = 0;
        ptrIoUnitPage7->PreviousPowerMode = 0;

        /* Atlas supports:
         *   PCIe link speed & width change + HalfSpeedMode + QuarterSpeedMode + EighthSpeedMode
         */
        ptrIoUnitPage7->PowerManagementCapabilities =
                              MPI2_IOUNITPAGE7_PMCAP_HOST_12_5_PCT_IOCSPEED  |
                              MPI2_IOUNITPAGE7_PMCAP_HOST_25_0_PCT_IOCSPEED  |
                              MPI2_IOUNITPAGE7_PMCAP_HOST_50_0_PCT_IOCSPEED  |
                              MPI25_IOUNITPAGE7_PMCAP_IO_12_5_PCT_IOCSPEED   |
                              MPI25_IOUNITPAGE7_PMCAP_IO_25_0_PCT_IOCSPEED   |
                              MPI25_IOUNITPAGE7_PMCAP_IO_50_0_PCT_IOCSPEED;

        /* Get the CPU temperature */
        // TO DO: Atlas uses haliAdcLock()/Unlock() and haliAdcRead() to access ADC
        //        and haliAdcConvertToTemperature()/Voltage() to convert.
        iopTempSensorGetCPUTemp( &tempSensorPresent, &tempDataValid, &tempInCelsius );
        if (tempSensorPresent == TRUE)
        {
            if (tempDataValid == TRUE)
            {
                ptrIoUnitPage7->IOCTemperature = tempInCelsius;
                ptrIoUnitPage7->IOCTemperatureUnits = MPI2_IOUNITPAGE7_IOC_TEMP_CELSIUS;
            }
            else
            {
                ptrIoUnitPage7->IOCTemperatureUnits = MPI2_IOUNITPAGE7_IOC_TEMP_NOT_PRESENT;
                /* leave ptrIoUnitPage7->IOCTemperature cleared to zero (per-MPI) */
            }
        }

        /* Get the Board Temperature */
        iopTempSensorGetBoardTemp( &tempSensorPresent, &tempDataValid, &tempInCelsius );
        if (tempSensorPresent == TRUE)
        {
            if (tempDataValid == TRUE)
            {
                ptrIoUnitPage7->BoardTemperature = tempInCelsius;
                ptrIoUnitPage7->BoardTemperatureUnits = MPI2_IOUNITPAGE7_IOC_TEMP_CELSIUS;
            }
            else
            {
                ptrIoUnitPage7->BoardTemperatureUnits = MPI2_IOUNITPAGE7_IOC_TEMP_NOT_PRESENT;
                /* leave ptrIoUnitPage7->BoardTemperature cleared to zero (per-MPI) */
            }
        }

        /* Retrieve the Board Power Requirement from Man Page 11
         * (amount of Power required by the IOC in milli-Watts)
         */
        ptrIoUnitPage7->BoardPowerRequirement = gPtrIopMfgPage11->BoardPowerRequirement;

        /* Get PCI Slot Power allocated by the Host from PCIe config space */
        ptrIoUnitPage7->PCISlotPowerAllocation = iopGetPCISlotPowerAllocation();

        /* Call various power management helper functions to retrieve the
         * desired information
         */
        iopPwrMgmtSetPCIeSpeed( &pciSpeed, NULL, NULL );
        iopPwrMgmtSetPCIeWidth( &pciWidth, NULL, NULL );

        /* the pciWidth is returned as MPI compliant so don't convert */
        ptrIoUnitPage7->PCIeWidth = pciWidth;

        /* the pciSpeed is returned as MPI compliant so don't convert */
        if((pciSpeed == MPI2_IOUNITPAGE7_PCIE_SPEED_2_5_GBPS) ||
           (pciSpeed == MPI2_IOUNITPAGE7_PCIE_SPEED_5_0_GBPS) ||
           (pciSpeed == MPI2_IOUNITPAGE7_PCIE_SPEED_8_0_GBPS))
        {
            ptrIoUnitPage7->PCIeSpeed = pciSpeed;
        }
        else
        {
            ptrIoUnitPage7->PCIeSpeed = 0xFF;
        }

        iopPwrMgmtIsSecondaryCPUEnabled( &secCPUPresent, &secCPUEnabled );
        /* Secondary PowerPC Core */
        if (secCPUPresent == TRUE)
        {
            if (secCPUEnabled == TRUE)
            {
                ptrIoUnitPage7->ProcessorState = MPI2_IOUNITPAGE7_PSTATE_ENABLED;
            }
            else
            {
                ptrIoUnitPage7->ProcessorState = MPI2_IOUNITPAGE7_PSTATE_DISABLED;
            }
        }

        iopPwrMgmtSetLowSpeedMode( &iocSpeedMode, NULL );
        /* Current chips support Full, half, quarter or eighth-speed mode clocks */
        switch(iocSpeedMode)
        {
            case IOP_PWR_MGMT_FULL_SPEED_MODE:
                ptrIoUnitPage7->IOCSpeed = MPI2_IOUNITPAGE7_IOC_SPEED_FULL;
                break;
            case IOP_PWR_MGMT_HALF_SPEED_MODE:
                ptrIoUnitPage7->IOCSpeed = MPI2_IOUNITPAGE7_IOC_SPEED_HALF;
                break;
            case IOP_PWR_MGMT_QUARTER_SPEED_MODE:
                ptrIoUnitPage7->IOCSpeed = MPI2_IOUNITPAGE7_IOC_SPEED_QUARTER;
                break;
            case IOP_PWR_MGMT_EIGHTH_SPEED_MODE:
                ptrIoUnitPage7->IOCSpeed = MPI2_IOUNITPAGE7_IOC_SPEED_EIGHTH;
                break;
        }

        /* Get the value of Active Cable connector info from PL for identifying
         * the status of cables where connected but not powered on due to insufficient power.
         */
         (void)pliControlRequest(PLI_CTRL_REQ_OPERATION_GENERAL_GET_ACM_CONNECTOR_INFO,
                              (void *) &connectorsNotPoweredBits,
                              (void *) NULL,
                              (void *) NULL,
                              0);

        /* Set the IOUNITPage7 Flag bit 0 to 1, If one or more active cables connected
         * but not powered on. This Bit will be cleared otherwise.
         */
        if(connectorsNotPoweredBits)
        {
            ptrIoUnitPage7->Flags |= MPI2_IOUNITPAGE7_FLAG_CABLE_POWER_EXC;
        }

        status = MPI2_IOCSTATUS_SUCCESS;
    }

    return status;
}
#endif
/*
 * TO-DO: Write a helper for IO Unit Page 8 (Internal or external temperature sensors)
 *        Page 8 functions depend on non-FPGA builds to fully test.
 */
#if 0
static U16 iopConfigHelperIoUnitPage8( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction );
#endif
/*
 * TO-DO: Write a helper for IO Unit Page 9 (Internal or external temperature sensors)
 *        Page 9 functions depend on non-FPGA builds to fully test.
 */
#if 0
static U16 iopConfigHelperIoUnitPage9( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction );
#endif

/**
 * @Name: mpiConfigHelperIocPage0()
 *
 * @Description: This function reads data for IOC Page 0.
 *
 * @param PtrMsg Pointer to the message containing the request.
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 */
static U16 mpiConfigHelperIocPage0( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction )
{
    PTR_MPI2_CONFIG_PAGE_IOC_0 ptrIocPage0 = (PTR_MPI2_CONFIG_PAGE_IOC_0)PtrPageRouterEntry->PtrCurrPageAddr;

    UNUSED_PARAMETER(PtrMsg);
    UNUSED_PARAMETER(IocNum);
    UNUSED_PARAMETER(HelperAction);

    if ( PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_READ_CURRENT )
    {
        PMG_PCIE_MPT_PROP pcieMptProp;
        /*
         * The config page header was already filled in, fill in the rest of the data.
         */
        pmgiGetMptProp(IocNum, &pcieMptProp);
        ptrIocPage0->Reserved1 = ptrIocPage0->Reserved2 = 0;
        ptrIocPage0->Reserved3 = ptrIocPage0->Reserved4 = 0;
        ptrIocPage0->VendorID = (pcieMptProp.VenDevId & PCI_CFG_VENDOR_ID_MASK) >> PCI_CFG_VENDOR_ID_SHIFT;
        ptrIocPage0->DeviceID = (pcieMptProp.VenDevId & PCI_CFG_DEVICE_ID_MASK) >> PCI_CFG_DEVICE_ID_SHIFT;
        ptrIocPage0->RevisionID = pcieMptProp.Rev;
        ptrIocPage0->ClassCode = pcieMptProp.ClassCode;
        ptrIocPage0->SubsystemVendorID = (pcieMptProp.SubsysVenDevId & PCI_CFG_VENDOR_ID_MASK)
                                         >> PCI_CFG_VENDOR_ID_SHIFT;
        ptrIocPage0->SubsystemID = (pcieMptProp.SubsysVenDevId & PCI_CFG_DEVICE_ID_MASK)
                                   >> PCI_CFG_DEVICE_ID_SHIFT;
    }

    return( MPI2_IOCSTATUS_SUCCESS );
}

/**
 * @Name: mpiConfigHelperIocPage1()
 *
 * @Description: This function generates IOC Page 1.
 *
 * @param PtrMsg Pointer to the message containing the request.
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 *
 */
static U16 mpiConfigHelperIocPage1( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction )
{
    MPI2_CONFIG_PAGE_IOC_1 * ptrIocPage1 = (PTR_MPI2_CONFIG_PAGE_IOC_1)PtrPageRouterEntry->PtrCurrPageAddr;

    if (    PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_WRITE_CURRENT
        &&  HelperAction == MPI_CFG_CONFIG_PAGE_HELPER_POST_WRITE )
    {
        const U8 depth = ptrIocPage1->CoalescingDepth;
        const U16 timeout = (U16)ptrIocPage1->CoalescingTimeout;

        if ( ptrIocPage1->Flags & MPI2_IOCPAGE1_REPLY_COALESCING )
        {
            haliPcieFmuSetIrqCoalescing(IocNum, timeout, depth);
        }
        /* Reply coalescing is disabled. */
        else
        {
            haliPcieFmuSetIrqCoalescing(IocNum, 0, 0);
        }
    }
    else if ( PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_READ_CURRENT )
    {
        U16 timeout, depth;
        haliPcieFmuGetIrqCoalescing( IocNum, &timeout, &depth );
        ptrIocPage1->CoalescingDepth = (U8)depth;
        ptrIocPage1->CoalescingTimeout = timeout;
    }
    return ( MPI2_IOCSTATUS_SUCCESS );
}

/**
 * @Name: mpiConfigHelperIocPage7()
 *
 * @Description: This function generates IOC Page 7.
 *
 * @param PtrMsg Pointer to the message containing the request.
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 *
 */
static U16 mpiConfigHelperIocPage7( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction )
{
    if (    HelperAction == MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ
        &&  PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_READ_CURRENT )
    {
        MPI2_CONFIG_PAGE_IOC_7 * ptrIocPage7 = (PTR_MPI2_CONFIG_PAGE_IOC_7)PtrPageRouterEntry->PtrCurrPageAddr;

        ptrIocPage7->Reserved1 = 0;
        memcpy(ptrIocPage7->EventMasks, gMpiInfo.IocInfo[IocNum].EventMasks, sizeof(ptrIocPage7->EventMasks));
        ptrIocPage7->SASBroadcastPrimitiveMasks = 0;
        ptrIocPage7->SASNotifyPrimitiveMasks = 0;
        ptrIocPage7->Reserved3 = 0;
    }

    return ( MPI2_IOCSTATUS_SUCCESS );
}

/**
 * @Name: mpiConfigHelperIocPage8()
 *
 * @Description: This function protects IOC Page 8 against writes as it should
 *             not actually be changed.
 *
 * @param PtrMsg Pointer to the message containing the request.
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 * @retval MPI2_IOCSTATUS_CONFIG_CANT_COMMIT if the write request could not be
 *         committed.
 *
 * @note This function has multiple return statements.
 *
 */
static U16 mpiConfigHelperIocPage8( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction )
{
    UNUSED_PARAMETER(IocNum);
    UNUSED_PARAMETER(HelperAction);

    if (    (   PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_WRITE_CURRENT
            ||  PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_WRITE_NVRAM )
        &&  HelperAction == MPI_CFG_CONFIG_PAGE_HELPER_PRE_WRITE )
    {
        /* Don't let the host actually overwrite this page for now.  It lets the host think
         * that peristent mapping is available. */
        return ( MPI2_IOCSTATUS_CONFIG_CANT_COMMIT );
    }
    return ( MPI2_IOCSTATUS_SUCCESS );
}


/**
 * @Name: mpiConfigHelperLogPage0()
 *
 * @Description: This function reads data for Log Page 0 and clears the log as
 *              well.
 *
 * @param PtrMsg Pointer to the message containing the request.
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed.
 * @retval MPI2_IOCSTATUS_INVALID_SGL if the request's SGL was invalid.
 * @retval MPI2_IOCSTATUS_INVALID_FIELD if the request had an invalid field.
 *
 */
static U16 mpiConfigHelperLogPage0( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction )
{
    HALI_PCIE_STATUS pcieStatus = HALI_PCIE_STATUS_SUCCESS;
    U16 iocStatus = MPI2_IOCSTATUS_SUCCESS;
    U32 dataTransfered = 0;

    if (    HelperAction == MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ
        &&  (   PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_READ_CURRENT
            ||  PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_HEADER ) )
    {
        PTR_HALI_LOG_ENTRY_NONE ptrLogEntry;
        LOG_STATUS logStatus;
        U32 logEntryCount = 0;
        U32 logOffset = OFFSETOF( struct _MPI2_CONFIG_PAGE_LOG_0, LogEntry[0] );
        U16 nextSequence = 0;
        ptrLogEntry = haliMallocDmaMemory(HALI_MEMORY_ID_IMEM, sizeof(*ptrLogEntry));
        if ( ptrLogEntry != NULL )
        {
            /* Need to always count the number of entries.  Only DMA if reading the
             * current header. */
            logStatus = haliLogReadEntry(ptrLogEntry, LOG_RECORD_FIRST, 0);
            while ( logStatus == LOG_STATUS_SUCCESS )
            {
                nextSequence = ptrLogEntry->LogEntryHeader.LogSequence + 1;
                if ( ptrLogEntry->LogEntryHeader.LogEntryQualifier != HALI_LOG_ENTRY_QUAL_UNUSED )
                {
                    if ( PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_READ_CURRENT )
                    {
                        pcieStatus = haliPCIeMemoryMove(IocNum,
                                                        &(PtrMsg->Config.PageBufferSGE),
                                                        (PU8)ptrLogEntry,
                                                        sizeof(MPI2_LOG_0_ENTRY),
                                                        logOffset + (logEntryCount * sizeof(MPI2_LOG_0_ENTRY)),
                                                        &dataTransfered,
                                                        ((U32)PtrMsg->Config.SGLFlags << HALI_PCIE_MEMMOVE_FLAGS_TYPE_SHIFT) |
                                                        HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST);
                    }
                    if ( pcieStatus==HALI_PCIE_STATUS_SUCCESS )
                    {
                        logEntryCount++;
                    }
                    else
                    {
                        break;
                    }
                }
                logStatus = haliLogReadEntry(ptrLogEntry, LOG_RECORD_NEXT, nextSequence);
                if ( ptrLogEntry->LogEntryHeader.LogSequence != nextSequence )
                {
                    break;
                }
            }

            /* Release the memory */
            haliFreeDmaMemory(ptrLogEntry);
        }
        PtrPageRouterEntry->PtrCurrPageAddr->Log0.Header.ExtPageLength = ((sizeof(MPI2_CONFIG_PAGE_LOG_0) - sizeof(*ptrLogEntry))
                                                                    + sizeof(*ptrLogEntry) * logEntryCount) >> 2;
        PtrPageRouterEntry->PtrCurrPageAddr->Log0.NumLogEntries = logEntryCount;
        if ( PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_READ_CURRENT )
        {
            /*
             * Modify the page length in the original request so that only the portion of
             * the config page (to the 1st Log Entry) is transfered.  The Log Entries
             * have already been DMAed.  In the Post Read Helper, the value is restored.
             */
            PtrMsg->Config.ExtPageLength = OFFSETOF( struct _MPI2_CONFIG_PAGE_LOG_0, LogEntry[0] ) >> 2;
        }
    }
    else if ( HelperAction == MPI_CFG_CONFIG_PAGE_HELPER_POST_READ)
    {
        if ( PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_READ_CURRENT )
        {
            pcieStatus = haliPCIeMemoryMove(IocNum,
                                            &(PtrMsg->Config.PageBufferSGE),
                                            &(PtrPageRouterEntry->PtrCurrPageAddr->Log0.Header.ExtPageLength),
                                            sizeof(U16),
                                            sizeof(MPI2_CONFIG_EXTENDED_PAGE_HEADER)-4,
                                            &dataTransfered,
                                            ((U32)PtrMsg->Config.SGLFlags << HALI_PCIE_MEMMOVE_FLAGS_TYPE_SHIFT) |
                                            HALI_PCIE_MEMMOVE_FLAGS_IOC_TO_HOST);
            if ( pcieStatus != HALI_PCIE_STATUS_SUCCESS )
            {
                iocStatus = MPI2_IOCSTATUS_INVALID_SGL;
            }
        }
        /* Push the ExtPageLength back into the original request. */
        PtrMsg->Config.ExtPageLength = PtrPageRouterEntry->PtrCurrPageAddr->Log0.Header.ExtPageLength;
    }
    else if (HelperAction == MPI_CFG_CONFIG_PAGE_HELPER_PRE_WRITE)
    {
        if ( PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_WRITE_CURRENT )
        {
            PTR_MPI2_CONFIG_PAGE_LOG_0 ptrTempLogPage0 = (PTR_MPI2_CONFIG_PAGE_LOG_0)gMpiCfgInfo.PtrTempRWPageBuffer;
            /* Erase the log if host tries to write this page with 0 num log entries */
            /* DMA data to a buffer and check NumLogEntries, if it is 0, then erase */

            pcieStatus = haliPCIeMemoryMove(PtrMsg->Config.VF_ID,
                                            &PtrMsg->Config.PageBufferSGE,
                                             ptrTempLogPage0,
                                             sizeof(*ptrTempLogPage0),
                                             0,
                                             &dataTransfered,
                                             ((U32)PtrMsg->Config.SGLFlags << HALI_PCIE_MEMMOVE_FLAGS_TYPE_SHIFT) |
                                             HALI_PCIE_MEMMOVE_FLAGS_HOST_TO_IOC );

            if ( pcieStatus != HALI_PCIE_STATUS_SUCCESS )
            {
                iocStatus = MPI2_IOCSTATUS_INVALID_SGL;
            }
            /* if NumLogEntries is 0, then erase log entries, else, error */
            else if ( ptrTempLogPage0->NumLogEntries == 0 )
            {
                haliLogClearLogs();
            }
            else
            {
                iocStatus = MPI2_IOCSTATUS_INVALID_FIELD;
            }
        }/* endif write current */
    }
    return ( iocStatus );
}


/**
 * @Name: mpiConfigHelperManPage0()
 *
 * @Description: This function reads Man Page 0 data into the page
 *             buffer.
 *
 * @param PtrMsg Pointer to the message containing the request.
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_SUCCESS if the request was completed
 * @retval MPI2_IOCSTATUS_CONFIG_INVALID_PAGE if an invalid page was requested
 */
static U16 mpiConfigHelperManPage0(PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction)
{
    MPI2_CONFIG_PAGE_MAN_0 * ptrManPage0 = (PTR_MPI2_CONFIG_PAGE_MAN_0)PtrPageRouterEntry->PtrCurrPageAddr;
    U8      chipRev;
    char    *ptrChipRev;

    /* Should only get read and writes to current page. */
    if ( HelperAction == MPI_CFG_CONFIG_PAGE_HELPER_POST_READ )
    {
        /* Chip revision level */
        chipRev = haliRegsAccessGetChipRevLevel();
        switch( chipRev )
        {
            case HAL_SWITCH_REVISION_A0:
                ptrChipRev = "A0";
                break;
            case HAL_SWITCH_REVISION_B0:
                ptrChipRev = "B0";
                break;
            default:
                ptrChipRev = "??";
                break;
        }
        memset(ptrManPage0->ChipRevision, 0, sizeof(ptrManPage0->ChipRevision));
        memcpy(ptrManPage0->ChipRevision,
               ptrChipRev,
               MIN((sizeof(ptrManPage0->ChipRevision) - 1), strlen(ptrChipRev)));
    }
    return (MPI2_IOCSTATUS_SUCCESS);
}


/**
 * @Name: mpiConfigReturnInvalidPage()
 *
 * @Description: This function allows pages to be defined, but not return any
 *               data.  Such functionality is useful when Actions like Header
 *               should work, but there really aren't any instances of the page
 *               to generate because the concept or data doesn't exist in this
 *               implementation.
 *
 * @param PtrMsg Pointer to the message containing the request.
 * @param IocNum IOC performing the config request
 * @param PtrPageRouterEntry Pointer to router entry of the given page.
 * @param HelperAction The helper action to perform (pre-read, post-read,
 *                     pre-write, and post-write)
 *
 * @retval MPI2_IOCSTATUS_CONFIG_INVALID_PAGE if an invalid page was requested
 *
 */
U16 mpiConfigReturnInvalidPage( PTR_MSG_IOC PtrMsg, U32 IocNum, PTR_MPI_CFG_PAGE_ROUTER_ENTRY PtrPageRouterEntry, U32 HelperAction )
{
    if (    HelperAction == MPI_CFG_CONFIG_PAGE_HELPER_PRE_READ
        &&  PtrMsg->Config.Action == MPI2_CONFIG_ACTION_PAGE_READ_CURRENT )
    {
        return( MPI2_IOCSTATUS_CONFIG_INVALID_PAGE );
    }
    return ( MPI2_IOCSTATUS_SUCCESS );
}
