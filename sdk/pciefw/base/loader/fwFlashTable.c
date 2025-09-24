/***************************************************************************
 *                                                                         *
 *  (c) 2008-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  fwFlashTable.c
 *          Title:  Dragon Flash Table
 *     Programmer:  Bradley Perry
 *  Creation Date:  September 30, 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  03/29/24  KB    DCSG01652496: Moved FLASH_TABLE_REVISION macro to
 *                                fwHeader.h file
 *  08/14/23  JA    DCSG01545671: CSET DCSG01538665: Use HAL macro for SBR/BL
 *                                region size
 *  04/25/20  JA    DCSG00118336: Updated copyright year to 2020 and
 *                  modified comment for UDR size
 *  12/04/19  KF    PEXSW-1548: Allocate space for Unit Data
 *  02/04/16  KAM   SCGCQ01024657: Updated to support the new firmware
 *                  payload model.
 *  09/30/15  BP    SCGCQ00926666: Increased flash region sizes to match
 *                  minimum sector size.
 *  09/30/15  BP    Initial version for Dragon adapted from Cub.
 *
 * Description
 * ------------
 *  This file contains the Dragon flash table. This is used to determine
 *  the physical layout of the flash device.
 *
 *-------------------------------------------------------------------------
 */
#include "haliApi.h"

/*
 *-------------------------------------------------------------------------
 *
 *  DO NOT EXPORT ANY OF THE FOLLOWING SYMBOLS.
 *
 * Any of the information can be obtained from the flash table at run-time.
 * The purpose of the flash table is to abstract these location and make
 * things more flexible.
 *
 *-------------------------------------------------------------------------
 */

/*
 *-------------------------------------------------------------------------
 *  Region Size defined here for each Region.
 *-------------------------------------------------------------------------
 */
#define SIZE_OF_SBRBL_REGION         HALI_FLASH_SBRBL_REGION_SIZE   /* The SBR/Bootloader regions are fixed to 256K bytes */
#define SIZE_OF_FW_REGION            0x180000                       /* The firmware regions are 1536K bytes */
#define SIZE_OF_CFG_REGION           0x40000                        /* The CFG regions are 256K bytes */
#define SIZE_OF_LOG_REGION           0x40000                        /* The Log regions are 256K bytes */
#define SIZE_OF_OEM_REGION           0x40000                        /* The OEM regions are 256K bytes */
#define SIZE_OF_COREDUMP_REGION      0x40000                        /* The COREDUMP region is 256K bytes */
#define SIZE_OF_UNITDATA_REGION      0x40000                        /* The Unit Data region is 256K bytes */

/*
 *-------------------------------------------------------------------------
 *  Region Offset Defined here for each Region. The offsets as listed in the
 *  table need not be in increasing order. However regions may not overlap.
 *  Starting offsets must be on flash segment boundaries and (offset +
 *  length) must end at the end of a segment. The SBR/Bootloader regions
 *  must begin at offset 0 and 0x40000 respectively as the location of the
 *  SBRs are defined by hardware.
 *
 *-------------------------------------------------------------------------
 */
#define SBRBL_1_REGION_OFFSET          0x000000
#define SBRBL_2_REGION_OFFSET          ( SBRBL_1_REGION_OFFSET      + SIZE_OF_SBRBL_REGION )
#define FW_COPY_1_REGION_OFFSET        ( SBRBL_2_REGION_OFFSET      + SIZE_OF_SBRBL_REGION )
#define FW_COPY_2_REGION_OFFSET        ( FW_COPY_1_REGION_OFFSET    + SIZE_OF_FW_REGION    )
#define CONFIG_1_REGION_OFFSET         ( FW_COPY_2_REGION_OFFSET    + SIZE_OF_FW_REGION    )
#define CONFIG_2_REGION_OFFSET         ( CONFIG_1_REGION_OFFSET     + SIZE_OF_CFG_REGION   )
#define LOG_1_REGION_OFFSET            ( CONFIG_2_REGION_OFFSET     + SIZE_OF_CFG_REGION   )
#define LOG_2_REGION_OFFSET            ( LOG_1_REGION_OFFSET        + SIZE_OF_LOG_REGION   )
#define OEM_1_REGION_OFFSET            ( LOG_2_REGION_OFFSET        + SIZE_OF_LOG_REGION   )
#define OEM_2_REGION_OFFSET            ( OEM_1_REGION_OFFSET        + SIZE_OF_OEM_REGION   )
#define COREDUMP_REGION_OFFSET         ( OEM_2_REGION_OFFSET        + SIZE_OF_OEM_REGION   )
#define UNIT_DATA_REGION_OFFSET        ( COREDUMP_REGION_OFFSET     + SIZE_OF_COREDUMP_REGION   )

const FLASH_TABLE gFlashTable = {
    CURRENT_FLASH_TABLE_REVISION,
    MAX_FLASH_TABLE_ENTRIES,
    0,
    {
        { HALI_FLASH_SBR_BOOTLOADER_1, { 0,0,0 }, SIZE_OF_SBRBL_REGION,     SBRBL_1_REGION_OFFSET    },
        { HALI_FLASH_SBR_BOOTLOADER_2, { 0,0,0 }, SIZE_OF_SBRBL_REGION,     SBRBL_2_REGION_OFFSET    },
        { HALI_FLASH_FIRMWARE_COPY_1,  { 0,0,0 }, SIZE_OF_FW_REGION,        FW_COPY_1_REGION_OFFSET  },
        { HALI_FLASH_FIRMWARE_COPY_2,  { 0,0,0 }, SIZE_OF_FW_REGION,        FW_COPY_2_REGION_OFFSET  },
        { HALI_FLASH_CONFIG_1,         { 0,0,0 }, SIZE_OF_CFG_REGION,       CONFIG_1_REGION_OFFSET   },
        { HALI_FLASH_CONFIG_2,         { 0,0,0 }, SIZE_OF_CFG_REGION,       CONFIG_2_REGION_OFFSET   },
        { HALI_FLASH_LOG_1,            { 0,0,0 }, SIZE_OF_LOG_REGION,       LOG_1_REGION_OFFSET      },
        { HALI_FLASH_LOG_2,            { 0,0,0 }, SIZE_OF_LOG_REGION,       LOG_2_REGION_OFFSET      },
        { HALI_FLASH_OEM_1,            { 0,0,0 }, SIZE_OF_OEM_REGION,       OEM_1_REGION_OFFSET      },
        { HALI_FLASH_OEM_2,            { 0,0,0 }, SIZE_OF_OEM_REGION,       OEM_2_REGION_OFFSET      },
        { HALI_FLASH_COREDUMP,         { 0,0,0 }, SIZE_OF_COREDUMP_REGION,  COREDUMP_REGION_OFFSET   },
        { HALI_FLASH_UNIT_DATA,        { 0,0,0 }, SIZE_OF_UNITDATA_REGION,  UNIT_DATA_REGION_OFFSET  },
    }
};


