/***************************************************************************
 *                                                                         *
 *  (c) 2003-2016 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  iopiMaxes.h
 *          Title:  Maximum values for various MPI values
 *     Programmer:  Roger Clegg
 *  Creation Date:  Jan 8, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  12/14/15  JTC   SCGCQ00897913: Update IOC_NUM_PHYS and fix up references
 *                  that assumed this was always a multiple of 4.
 *  04/09/15  MJK   SCGCQ00845787: Initial version, ripped from Intruder.
 *
 * Description
 * ------------
 * This include file contains various maximums used to define the size
 * if misc. structures including MPI 2.0 config pages.
 *
 *-------------------------------------------------------------------------
 */

#ifndef IOPIMAXES_H_INCLUDED
#define IOPIMAXES_H_INCLUDED


/******************************************************************************
*
*      I O P I   C O N F I G  M A X   D E F I N I T I O N S
*
******************************************************************************/

#ifndef MPI2_SUPPORTED_DEVICES_IMAGE_NUM_DEVICES
    #if !FPGA
        #define MPI2_SUPPORTED_DEVICES_IMAGE_NUM_DEVICES    (10)
    #else
        #define MPI2_SUPPORTED_DEVICES_IMAGE_NUM_DEVICES    (1)
    #endif
#endif

/* This is a helper macro for when a division needs to round up/be inclusive
 * when there is a remainder. */
#define IOP_ROUND_DIV_UP(Num,Divisor)            (((Num) + (Divisor) - 1) / (Divisor))

/*
 * The following are the values for NVDATA, they will be different for each
 * chip based upon the expected hardware.  Each of the config pages in
 * both firmware and nvdata are sized to the max possible but the
 * elements such as "NumPhys" are set to these values to indicate
 * how many of the elements are "valid"
 */

/*
 * The following are maximums for all chips (defining page sizes)
 */
/* Max GPIO's supported by any chip is 84 (Intruder) */
#define IOPIMAXES_PAGE6_METEOR_GPIO_DEFS              (61)
#define IOPIMAXES_PAGE6_FALCON_GPIO_DEFS              (32)
#define IOPIMAXES_PAGE6_LIBERATOR_GPIO_DEFS           (32)
#define IOPIMAXES_PAGE6_THUNDERBOLT_GPIO_DEFS         (40)
#define IOPIMAXES_PAGE6_INVADER_GPIO_DEFS             (40)
#define IOPIMAXES_PAGE6_INTRUDER_GPIO_DEFS            (84)
#define IOPIMAXES_PAGE6_GPIO_DEFS                     (IOPIMAXES_PAGE6_INTRUDER_GPIO_DEFS)

/* Number of GPIO pins in each group */
#if INTRUDER
#define IOPIMAXES_NUM_GPIO_A                 (48)
#define IOPIMAXES_NUM_GPIO_B                 (36)
#elif VENTURA
#define IOPIMAXES_NUM_GPIO_A                 (40)
#define IOPIMAXES_NUM_GPIO_B                 (40)
#endif

/* Max Number of Phys supported by ANY chip on which the FW build is expected to run.
 * As of July 2014, this is how this is supposed to work:
 *
 *  - IOC_NUM_PHYS shall be defined here and nowhere else but here.
 *  - IOC_NUM_PHYS gives the maximum number of phys supported by any chip on which
 *    the FW build will run.
 *  - IOC_NUM_PHYS and HW_MAX_SUPPORTED_PHYS shall be the same.
 *  - The runtime phy count that is read from HW shall be identical to the phy count
 *    given in NVDATA, in the various config pages that have a NumPhys field, meaning
 *    that the NVDATA shall exactly match the chip on which it's loaded.
 *  - The runtime phy count shall be less than or equal to the compile time phy count
 *    (i.e. IOC_NUM_PHYS).
 */
#define IOC_NUM_PHYS                                  (1)

#define IOC_MFG_PAGE6_GPIO_DEFS                       (IOPIMAXES_PAGE6_GPIO_DEFS)
#define IOC_MAN_PAGE8_ISTWI_INFO_ENTRIES              (24)
#define IOC_MAN_PAGE_12_SGPIO_ENTRIES                 (IOP_ROUND_DIV_UP(IOC_NUM_PHYS,4))
#define IOC_MAN_PAGE_12_SGPIO_INFO_ENTRIES            (IOC_MAN_PAGE_12_SGPIO_ENTRIES)

#define IOC_MAN_PAGE_13_SGPIO_ENTRIES                 (32)
#define IOC_MAN_PAGE_14_SEP_ENTRIES                   (16)

#ifndef IOC_NUM_ISTWI_CONTROLLERS_MAX
#define IOC_NUM_ISTWI_CONTROLLERS_MAX                 (9)
#endif

#define IOC_EXT_MAN_PAGE43_ISTWI_DEV_INFO_ENTRIES     (24)

#if INTRUDER
#define MPI2_MAN_PAGE_2_HW_SETTINGS_WORDS   (0x38)    /* This is the size of SBR data */
#else
#define MPI2_MAN_PAGE_2_HW_SETTINGS_WORDS   (0x20)    /* This is the size of SBR data */
#endif

/* NOTE: Sensor entries for IO UNIT page 8 & 9 should be same */
#define MPI2_IOUNITPAGE8_SENSOR_ENTRIES     (6)
#define MPI2_IOUNITPAGE9_SENSOR_ENTRIES     (MPI2_IOUNITPAGE8_SENSOR_ENTRIES)

/* The following makes IOC_CONFIG_PAGE_MFG_PAGE_3 and MPI2_CONFIG_PAGE_MANUFACTURING_3 the same size */
#define MPI2_MAN_PAGE_3_INFO_WORDS          (IOP_ROUND_DIV_UP((0x16C + 4*IOC_NUM_PHYS - 8),4))
#define MPI2_MAN_PAGE_5_PHY_ENTRIES         (IOC_NUM_PHYS)
#define MPI2_MANPAGE7_CONNECTOR_INFO_MAX    (IOC_NUM_PHYS)
#define MPI2_IO_UNIT_PAGE_3_GPIO_VAL_MAX    (IOPIMAXES_PAGE6_GPIO_DEFS)
#define MPI2_BIOS_PAGE_4_PHY_ENTRIES        (IOC_NUM_PHYS)
#define MPI2_SAS_IOUNIT0_PHY_MAX            (IOC_NUM_PHYS)
#define MPI2_SAS_IOUNIT1_PHY_MAX            (IOC_NUM_PHYS)
#define MPI26_IOUNITPAGE11_PHY_MAX          (IOC_NUM_PHYS)
#define MPI2_SAS_IOUNIT5_PHY_MAX            (IOC_NUM_PHYS)
#define MPI2_SAS_IOUNIT6_GROUP_MAX          (IOP_ROUND_DIV_UP(IOC_NUM_PHYS,4))
#define MPI2_SAS_IOUNIT7_GROUP_MAX          (IOP_ROUND_DIV_UP(IOC_NUM_PHYS,4))

#define MPI26_PCIE_IOUNIT0_PHY_MAX          (IOC_NUM_PHYS)
#define MPI26_PCIE_IOUNIT1_PHY_MAX          (IOC_NUM_PHYS)

/* Default MPI setting is 1, override to 2 */
#define MPI2_IOUNITPAGE5_DMAENGINE_ENTRIES      (2)

#define MPI2_IOUNITPAGE10_FUNCTION_ENTRIES      (17)

#define MPI2_SAS_PHY_PAGE_3_INST_MAX            (IOC_NUM_PHYS)
/* #define MPI2_LOG_0_LOG_DATA_LENGTH          (0x1C)   These are left alone for now
 * #define MPI2_LOG_0_NUM_LOG_ENTRIES          (1) */
#if (RAID)
#define MPI2_RAIDCONFIG0_MAX_ELEMENTS           (34)  /* 16 through phase2, 18 after, double phys disks for dual port */
#define MPI2_RAID_VOL_PAGE_0_PHYSDISK_MAX       (16)  /* 14 through phase 2, 16 after */
#define MPI2_RAID_PHYS_DISK1_PATH_MAX           (2)
#define MPI2_RAID_VOL_CREATION_NUM_PHYSDISKS    (10)
#define MPI2_EVENT_IR_CONFIG_ELEMENT_COUNT      (MPI2_RAIDCONFIG0_MAX_ELEMENTS)
#else
#define MPI2_RAIDCONFIG0_MAX_ELEMENTS           (1)
#define MPI2_RAID_VOL_PAGE_0_PHYSDISK_MAX       (1)
#define MPI2_RAID_PHYS_DISK1_PATH_MAX           (1)
#define MPI2_RAID_VOL_CREATION_NUM_PHYSDISKS    (1)
#endif

#if FW_COMPILE_OPTION_VIRTLY_REAL_FUN
#define IOPI_MAX_VFS                            7
#else
#define IOPI_MAX_VFS                            16
#endif
#define NOVA_MAX_PCI_FUNCTIONS                  (IOPI_MAX_VFS+1)
#define IOPI_MAX_SUPPORTED_IOCS                 (PCIE_MAX_PCI_FUNCTIONS)

#define MPI2_SASPHY2_PHY_EVENT_MAX              4
#define MPI2_SASPHY3_PHY_EVENT_MAX              4

#define MPI26_PCIELINK2_LINK_EVENT_MAX          2
#define MPI26_PCIELINK3_LINK_EVENT_MAX          2

#define MPI26_PCIE_LINK_PAGE_3_INST_MAX         (IOC_NUM_PHYS)

#endif /* end of file */
