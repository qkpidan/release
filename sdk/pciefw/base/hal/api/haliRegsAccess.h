/***************************************************************************
 *                                                                         *
 *  (c) 2008-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliRegsAccess.h
 *          Title:  HAL Register access API
 *     Programmer:  Anand Pande
 *  Creation Date:  Nov 06, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  08/30/24  GH    DCSG01757193: #define Add BIT_ALADIN_CAP_CTL_REG_RESET
 *  08/21/24  KB    DCSG01778550: CSET DCSG01765942: Add API to get lane count
 *  08/21/24  KB    DCSG01778546: CSET DCSG01765942: Add API to get lane count
 *  08/12/24  PK    DCSG01749545: Added TMUX Enabled check api
 *  07/29/24  KB    DCSG01765942: Add API to get lane count
 *  04/08/24  KB    DCSG01652496: Add APIs CCR 'File' register
 *  05/29/23  ASV   DCSG01488194: Added PRBS register bit definitions and offsets
 *  05/05/23  ASV   DCSG01448955: API support for LTSSM, HW Eye, PRBS
 *  04/28/23  SR    DCSG01453905: API definition to read Spare and PEX active lane count
 *  04/04/23  SS    DCSG01467183: Add API to set PTrace capture control registers
 *  03/15/23  GH    DCSG01451013: Add comments on Ethernet related error counters
 *  12/09/22  PT    DCSG01314154: Added changes for using watchdog 1
 *  11/24/22  JA    DCSG01335158: Add API to set checkpoints (TESTMUX scratch register)
 *  11/17/22  KB    DCSG01363617: API updates for security code refactoring
 *  08/19/22  GH    DCSG01288861: Add struct HALI_UNIQUE_SILICON_ID and func
 *                                haliRegsAccessGetSiliconID
 *  08/18/22  AH    DCSG01295472: Add APIs to get DSN and CompanyId
 *  07/14/22  GH    DCSG01265634: Add HALI_CCR_SBR_IMG_SEL and enum
 *                                haliRegsAccessGetImgSel()
 *  05/12/22  SAN   DCSG01183196: Add haliRegsAccessGetChipDevId() to get device ID
 *  03/29/22  RS    DCSG01127833: Added new API to retrieve SBR version number
 *  02/09/21  SR    DCSG00637990: Add bond count option for 3 stn COSIM setup
 *  03/09/21  MC    DCSG00831326: Added haliGetPexRegBaseAddr() & haliGetPSBRegBaseAddr()
 *  09/01/20  AKH   DCSG00318897: Update HALI_BOND_OPTION as per Atlas2 spec
 *  05/24/19  PU    PEXSW-1203: Add doxygen module description.
 *  04/23/19  HS    PEXSW-1026: Allow TCP/IP CLI commands if Ethernet is
 *                              enabled in SBR.
 *  04/15/19  PU    PEXSW-998: Add enums for B0 Switch Revision Support
 *  02/26/19  PU    PEXSW-938: Add Definition for B0 Chip Revision
 *  02/06/18  BP    SCGCQ00997156: Removed HALI_REGS_ACCESS_REGION
 *  01/22/18  BP    SCGCQ01040965: Updated HAL_SWITCH_REVISION_A0
 *  11/02/17  SS    SCGCQ01049487: Added support for error counters
 *  03/29/17  SS    SCGCQ01232362: Updated bond options for Atlas
 *  09/13/16  BP    SCGCQ00897915: Added haliGetFwVersion().
 *  08/29/16  BP    SCGCQ01170352: Updated Doxygen for Atlas.
 *  06/30/16  JM    SCGCQ01044005: Remove haliRegsAccessGetPhyErrorCounters()
 *  05/18/16  SS    SCGCQ01040991: Revamped reg access function headers.
 *  05/18/16  SS    Initial version for Dragon seeded from Cub.
 *
 *  Description
 *  ------------
 *  Contains the declarations for register access function earlier present in
 *  haliPlatformInterface.c
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_REGS_ACCESS_H
#define _HALI_REGS_ACCESS_H


/** @addtogroup RegsAccess Platform Register Access API
 *
 *  Platform Register Access API provides Register Access functions.
 *
 *  @{ */

/** Power-On-Sense bit-mask for enabling extensive memory test at startup */
#define HALI_REGS_POWER_ON_SENSE_ENABLE_EXTENSIVE_MEMTEST (1)

/* Chip revisions */
#define HAL_SWITCH_REVISION_A0          0xA0    /* A0 revision ID */
#define HAL_SWITCH_REVISION_B0          0xB0    /* B0 revision ID */

/* Base addr where the unique 72-bit chip ID is reported, starting with low 32-bits */
#define HAL_API_HW_UNIQUE_ID_ADDR             (0x609F0620)

/** Chip part bond options */
typedef enum _HALI_BOND_OPTION
{
    /** Low lane count bond options */
    HALI_BOND_OPTION_16,        /**< LLC 16-lane part */
    HALI_BOND_OPTION_24,        /**< LLC 24-lane part */
    HALI_BOND_OPTION_32,        /**< LLC 32-lane part */
    HALI_BOND_OPTION_48,        /**< LLC 48-lane part */

    /** High lane count bond options */
    HALI_BOND_OPTION_72,        /**< HLC 72-lane part */
    HALI_BOND_OPTION_88,        /**< HLC 88-lane part */
    HALI_BOND_OPTION_104,       /**< HLC 104-lane part */
    HALI_BOND_OPTION_136,       /**< HLC 136-lane part */
    HALI_BOND_OPTION_144,       /**< HLC 144-lane part */

    HALI_BOND_OPTION_UNKNOWN    /**< Unknown part */
} HALI_BOND_OPTION, *PTR_HALI_BOND_OPTION;


/** Error counters */
typedef enum _HALI_ERROR_COUNTER
{
    // the only error counter supported
    REGFILE_RAM_ERROR_COUNTER,     /**< Regfile RAM error counter */
    // Ethernet counters are no longer used
    ETHERNET_RX_RAM_ERROR_COUNTER, /**< Ethernet Rx RAM error counter */
    ETHERNET_TX_RAM_ERROR_COUNTER  /**< Ethernet Tx RAM error counter */
} HALI_ERROR_COUNTER;

/** Error counters status */
typedef enum _HALI_ERROR_COUNTER_STATUS
{
    HALI_ERROR_COUNTER_STATUS_SUCCESS = 0,      /**< Success */
    HALI_ERROR_COUNTER_STATUS_NULL_PARAM,       /**< Function parameter was NULL */
    HALI_ERROR_COUNTER_STATUS_UNSUPPORTED,      /**< Unsupported */
    HALI_ERROR_COUNTER_STATUS_FAILURE           /**< Failure */
} HALI_ERROR_COUNTER_STATUS;

/** CCR SBR Image Selection: MODE_SEL[4:1] */
typedef enum _HALI_CCR_SBR_IMG_SEL
{
    HAL_CCR_SBR_IMG_SEL_0           = 0,        /*< Only load SBR 0 */
    HAL_CCR_SBR_IMG_SEL_1           = 1,        /*< Only load SBR 1 */
    HAL_CCR_SBR_IMG_SEL_2           = 2,        /*< Only load SBR 2 */
    HAL_CCR_SBR_IMG_SEL_3           = 3,        /*< Only load SBR 3 */
    HAL_CCR_SBR_IMG_SEL_4           = 4,        /*< Only load SBR 4 */
    HAL_CCR_SBR_IMG_SEL_5           = 5,        /*< Only load SBR 5 */
    HAL_CCR_SBR_IMG_SEL_DIS_SBL_6   = 6,        /*< Disable SBR load */
    HAL_CCR_SBR_IMG_SEL_DIS_SBL_7   = 7,        /*< Disable SBR load */
    HAL_CCR_SBR_IMG_SEL_0_1         = 8,        /*< Load SBR 0, failover to SBR 1 */
    HAL_CCR_SBR_IMG_SEL_2_3         = 9,        /*< Load SBR 2, failover to SBR 3 */
    HAL_CCR_SBR_IMG_SEL_4_5         = 10,       /*< Load SBR 4, failover to SBR 5 */
    HAL_CCR_SBR_IMG_SEL_DIS_SBL_11  = 11,       /*< Disable SBR load */
    HAL_CCR_SBR_IMG_SEL_DIS_SBL_12  = 12,       /*< Disable SBR load */
    HAL_CCR_SBR_IMG_SEL_DIS_SBL_13  = 13,       /*< Disable SBR load */
    HAL_CCR_SBR_IMG_SEL_DIS_SBL_14  = 14,       /*< Disable SBR load */
    HAL_CCR_SBR_IMG_SEL_DIS_SBL_15  = 15     /*< Disable SBR load */
} HALI_CCR_SBR_IMG_SEL;

/** 72-bit unique silicon ID */
typedef struct _HALI_UNIQUE_SILICON_ID
{
    U32 SiliconIdComponent_DW0;         /* value at offset 0x609F0620 */
    U32 SiliconIdComponent_DW1;         /* value at offset 0x609F0620+0x4 */
    U8  SiliconIdComponent_Byte8;       /* value at offset 0x609F0620+0x8 */
} HALI_UNIQUE_SILICON_ID, *PTR_HALI_UNIQUE_SILICON_ID;

// TODO: All these Aladin registers need to be moved to INC folder

#define SWITCH_ALADIN_REG_OFFSET_PER_STATION(station,offset) (ATLAS_REGISTER_BASE_ADDRESS_PSB_STATION_BASE + ((station)<<16) + ALADIN_BASE + (offset))

#define ATLAS_REGISTER_BASE_ADDRESS_PSB_STATION_BASE    0x60900000
#define ALADIN_BASE                                     0x2000
#define ALADIN_LTSSM_TRIGGER                            (0x103)      // Polling.Active

/*  ATLAS-ALADIN REGISTER DEFINITIONS */
#define SWITCH_ALADIN_STN_SQM_SEL_REG           0x200
#define SWITCH_ALADIN_STN_SEL0_REG              0x204
#define SWITCH_ALADIN_STN_SEL1_REG              0x208
#define SWITCH_ALADIN_PROBE_PORT_SEL0_REG       0x20C
#define SWITCH_ALADIN_PROBE_PORT_SEL1_REG       0x210
#define SWITCH_ALADIN_STN_TEC_SELECT_REG        0x214
#define SWITCH_ALADIN_STN_TEC_PORT_SELECT_REG   0x218
#define SWITCH_ALADIN_STN_VCORE_PROBE_SEL_REG   0x21C

#define SWITCH_ALADIN_TMUX_TIC_SEL_REG          0x220
#define SWITCH_ALADIN_TMUX_STN_PHYDLL_SEL_REG   0x22C
#define SWITCH_ALADIN_TMUX_STN_TEC_SEL_REG      0x238
#define SWTICH_ALADIN_PEX_FINAL_SEL_REG         0x244

/* Aladin core registers */
#define ALADIN_CAP_CTL_REG                      0x0
#define ALADIN_CAP_STS_REG                      0x4
#define ALADIN_DCR_DRAM_ACCESS_CTL_REG          0x8
#define ALADIN_DCR_RAM_ADDR_REG                 0xC
#define ALADIN_POST_CAP_CFG_REG                 0x10
#define ALADIN_MANUAL_TRIG_REG                  0x14
#define ALADIN_CUR_CAP_RAM_WR_ADDR_REG          0x18
#define ALADIN_CAP_WRAP_COUNT_REG               0x1C
#define ALADIN_COMP_MASK_LOW_REG                0x20
#define ALADIN_COMP_MASK_HIGH_REG               0x24
#define ALADIN_LIVE_DATAIN_LOW_REG              0x28
#define ALADIN_LIVE_DATAIN_HIGH_REG             0x2C
#define ALADIN_TRIG_CFG_REG                     0x40
#define ALADIN_COND0_AUTOCLEAR_REG              0x44
#define ALADIN_TRIG_DATA_PAT0_LOW_REG           0x50
#define ALADIN_TRIG_DATA_PAT0_HIGH_REG          0x54
#define ALADIN_TRIG_DATA_RPT_COUNT0_REG         0x60
#define ALADIN_TRIG_DATA_PAT1_LOW_REG           0x68
#define ALADIN_TRIG_DATA_PAT1_HIGH_REG          0x6C
#define ALADIN_TRIG_DATA_RPT_COUNT1_REG         0x78
#define ALADIN_DATA_MASK0_LOW_REG               0x80
#define ALADIN_DATA_MASK0_HIGH_REG              0x84
#define ALADIN_DATA_MASK1_LOW_REG               0x90
#define ALADIN_DATA_MASK1_HIGH_REG              0x94
#define ALADIN_EVENT_COUNT0_REG                 0xA0
#define ALADIN_EVENT_COUNT1_REG                 0xA4
#define ALADIN_RAM_READ_DATA_LOW_REG            0xC0
#define ALADIN_RAM_READ_DATA_HIGH_REG           0xC4
#define ALADIN_RAM_READ_FMT_REG                 0xD0
#define ALADIN_RAM_WRITE_DATA_LOW_REG           0xE0
#define ALADIN_RAM_WRITE_DATA_HIGH_REG          0xE4
#define ALADIN_RAM_WRITE_FMT_REG                0xF0
#define ALADIN_EVENT0_COUNT_THRESH_REG          0xF4
#define ALADIN_EVENT1_COUNT_THRESH_REG          0xF8
#define ALADIN_RAM_POWER_MODES_REG              0xFC
#define ALADIN_INTERRUPT_STATUS_REG             0x100
#define ALADIN_CLK_CFG_REG                      0x104


/* Aladin core registers bit definitions*/
#define BIT_ALADIN_CAP_CTL_REG_ALADIN_ENABLE    (0x1)
#define BIT_ALADIN_CAP_CTL_REG_CAPTURE_START    (1 << 8)
#define BIT_ALADIN_CAP_CTL_REG_CAPTURE_STOP     (1 << 9)
#define BIT_ALADIN_CAP_CTL_REG_COMPRESSION      (1 << 16)
#define BIT_ALADIN_CAP_CTL_REG_RESET            (1 << 24)
#define BIT_ALADIN_CAP_CTL_REG_CLEAR_TRIGGER    (1 << 30)
#define BIT_ALADIN_CAP_STS_REG_CAP_IN_PROGRESS  (0x1)
#define BIT_ALADIN_CAP_STS_REG_TRIGGERED        (0x1 << 8)

struct SerdesRx
{
    U16     VGA;
    U16     AEQ;
    S32     H1P;
    S32     H1N;
    S32     H2;
    S32     H3;
    S32     H4;
    S32     H5;
    S32     H6;
    S32     H7;
    S32     H8;
    S32     H9;
};

#define A2_RXTX_MISC_REG0           0x201C
#define A2_DP_DATA_RW_0             0x2400
#define A2_DP_TX_REVLPBKREG         0x2404
#define A2_RXTX_OF_REG0             0x2500
#define A2_RXTX_OF_REG4             0x2508
#define A2_RXTX_OF_REG10            0x2514
#define A2_RXTX_OV_REG0             0x2580
#define A2_RXTX_OV_REG4             0x2588
#define A2_RXTX_PIN_STATUS_REG0     0x25A4
#define A2_DP_PGC_RW_0              0x2680
#define A2_DP_PGC_RW_10             0x2694
#define A2_DP_PGC_RW_12             0x2698
#define A2_DP_PGC_RW_14             0x269C
#define A2_DP_PGC_RW_16             0x26A0
#define A2_DP_PGC_RO_0              0x26BC
#define A2_DP_PGC_RO_2              0x26C0
#define A2_DP_PGC_RO_4              0x26C4
#define A2_DFE_Manual_Mode_0        0x292C
#define A2_DFE_Manual_Mode_1        0x2930

/* Reg bits */
#define A2_pinfo_rx_ratechange_enao     3
#define A2_pinfo_rx_cdrrelocko          17
#define A2_pinfo_rx_ratechange_ena      7
#define A2_pinfo_rx_cdrrelock           17

/**
 *
 * @Name:        haliRegsAccessGetVendorId()
 *
 * @Description: Get the Vendor ID string.
 *
 * @param PtrVendorId -  Pointer to user allocated buffer in which vendor ID
 *                       will be copied.
 * @param NumBytesToCopy - Number of Bytes to Copy
 *
 * @return HALI_CFG_STATUS -  The return status for the read request.
 *
 *****************************************************************************/
HALI_CFG_STATUS haliRegsAccessGetVendorId( PU8 PtrVendorId, U32 NumBytesToCopy );


/**
 *
 * @Name:        haliRegsAccessGetProductId()
 *
 * @Description: Get the Product ID string.
 *
 * @param PtrProductId - Pointer to user allocated buffer in which product ID
 *                       will be copied.
 * @param NumBytesToCopy - Number of Bytes to Copy
 *
 * @return HALI_CFG_STATUS - The return status for the read request.
 *
 *****************************************************************************/
HALI_CFG_STATUS haliRegsAccessGetProductId(PU8 PtrProductId, U32 NumBytesToCopy);


/**
 *
 * @Name:        haliRegsAccessGetProductRevLevel()
 *
 * @Description: Get the Product revision level.
 *
 * @param PtrProductRevLevel - Pointer to user allocated buffer in which product
 *                             revision level will be copied.
 * @param NumBytesToCopy - Number of Bytes to Copy
 *
 * @return HALI_CFG_STATUS -  The return status for the read request.
 *
 *****************************************************************************/
HALI_CFG_STATUS haliRegsAccessGetProductRevLevel( PU8 PtrProductRevLevel,
                                                  U32 NumBytesToCopy );


/**
 *
 * @Name:        haliRegsAccessGetBondOption()
 *
 * @Description: Get the bond option.
 *
 * @return #HALI_BOND_OPTION - The chip-reported bond option.
 *
 *****************************************************************************/
HALI_BOND_OPTION haliRegsAccessGetBondOption( void );


/**
 *
 * @Name:        haliRegsAccessGetSbrVersionId()
 *
 * @Description: Get the SBR Version ID.
 *
 * @return 32-bit Value of SBR Version ID.
 *
 *****************************************************************************/
U32 haliRegsAccessGetSbrVersionId( void );


/**
 *
 * @Name:        haliRegsAccessGetChipDevId()
 *
 * @Description: Get the chip device ID.
 *
 * @retval #PCI_DEVICE_ID_PEX89000_HLC - Chip is high lane count part
 * @retval #PCI_DEVICE_ID_PEX89000_LLC - Chip is low lane count part
 *
 *****************************************************************************/
U16 haliRegsAccessGetChipDevId( void );


/**
 *
 * @Name:        haliRegsAccessGetChipRevLevel()
 *
 * @Description: Get the Chip Revision level.
 *
 * @return 8-bit Value of Chip Revision level.
 *
 *****************************************************************************/
U8 haliRegsAccessGetChipRevLevel( void );


/**
 * @Name: haliRegsAccessGetPowerOnSenseData()
 *
 * @Description: Returns contents of Power-On-Sense register.
 *
 * @return 32-bit Contents of Power-On-Sense register.
 *
 ******************************************************************************/
U32 haliRegsAccessGetPowerOnSenseData( void );


/**
 * @Name: haliRegsAccessGetErrorCounters()
 *
 * @Description: Returns the error counter values for specified error counnters.
 *
 * @param ErrCounter - Type specifying the error counter needed
 *
 * @param PtrErrorVal - Pointer to hold the error counter value
 *
 * @return HALI_ERROR_COUNTER_STATUS -  The return status for the error
 *                                      counter request
 *****************************************************************************/
HALI_ERROR_COUNTER_STATUS haliRegsAccessGetErrorCounters(
    HALI_ERROR_COUNTER ErrCounter,
    PU32 PtrErrorVal
    );


/**
 * @Name: haliRegsAccessClearErrorCounters()
 *
 * @Description: Clears all ccr related error counters
 *
 *****************************************************************************/
void haliRegsAccessClearErrorCounters( void );


/**
 * @Name: haliProbeEthernetStatus()
 *
 * @Description: Gets the contents Module Specific Resets 0 (0xFFF00410)
 *               register and update the variable sIsEthernetEnabled
 *
 * @note Values populated in sIsEthernetDisabled
 *          TRUE -> Ethernet is enabled. FALSE -> Ethernet is disabled
 *
 * @note Ethernet cannot be enabled run time by writing this register, as the
 *       intilization that happens in fwInit.c will not happen when the
 *       register is written. Need to rebuild the FW by changing the SBR to
 *       enable ethernet.
 *****************************************************************************/
void haliProbeEthernetStatus( void );


/**
 * @Name: haliIsEthernetEnabled()
 *
 * @Description: Indicates the ethernet status as read from SBR for the current
 *               platform.
 *
 * @return TRUE if ethernet is enabled or FALSE if disabled (8-bit)
 *
 *****************************************************************************/
U8 haliIsEthernetEnabled( void );


/**
 * @Name: haliGetPexRegBaseAddr()
 *
 * @Description: Get the PEX Register Base Address.
 *
 * @return PEX register base address (32-bit)
 *
 *****************************************************************************/
U32 haliGetPexRegBaseAddr(void);


/**
 * @Name: haliGetPSBRegBaseAddr()
 *
 * @Description: Get the PSB Register Base Address.
 *
 * @return PSB register base address (32-bit)
 *
 *****************************************************************************/
U32 haliGetPSBRegBaseAddr(void);


/**
 *
 * @Name:        haliRegsAccessGetImgSel()
 *
 * @Description: Get current image selection.
 *
 * @return HALI_CCR_SBR_IMG_SEL, value of current image selection.
 *
 *****************************************************************************/
HALI_CCR_SBR_IMG_SEL haliRegsAccessGetImgSel( void );


/**
 *
 * @Name:        haliRegsAccessGetDeviceSerialNum()
 *
 * @Description: Get the Device Serial Number.
 *
 * @return 32-bit Value of Device Serial Number.
 *
 *****************************************************************************/
U32 haliRegsAccessGetDeviceSerialNum( void );


/**
 *
 * @Name:        haliRegsAccessGetIeeCompanyId()
 *
 * @Description: Get the IEEE Company Id
 *
 * @return 32-bit Value of IEEE Company Id
 *
 *****************************************************************************/
U32 haliRegsAccessGetIeeCompanyId( void );


/**
 *
 * @Name:        haliRegsAccessGetSiliconID()
 *
 * @Description: Retrieve the 72-bit unique silicon ID.
 *
 * @param PtrSiliconID - Pointer to HALI_UNIQUE_SILICON_ID, a user allocated buffer
 *                       the silicon ID to be copied to.
.*
 *****************************************************************************/
void haliRegsAccessGetSiliconID(PTR_HALI_UNIQUE_SILICON_ID PtrSiliconID);

/**
 *
 * @Name:        haliRegsAccessSecBootIsEnabled()
 *
 * @Description: Determine if secure boot is enabled.
 *
 * @retval #TRUE    Firmware is in secure mode.
 *
 * @retval #FALSE   Firmware is not in secure mode.
.*
 *****************************************************************************/
BOOL haliRegsAccessSecBootIsEnabled( void );

/**
 *
 * @Name:        haliRegsAccessTmuxIsEnabled()
 *
 * @Description: Determine if Tmux is enabled.
 *
 * @retval #TRUE    Tmux is enabled.
 *
 * @retval #FALSE   Tmux is not enabled.
.*
 *****************************************************************************/
BOOL haliRegsAccessTmuxIsEnabled( void );


/**
 *
 * @Name:        haliRegsAccessGetHardSecStatus()
 *
 * @Description: Get the hard secure status
 *
 * @retval #TRUE    Firmware is in hard secure mode.
 *
 * @retval #FALSE   Firmware is not in hard secure mode.
.*
 *****************************************************************************/
BOOL haliRegsAccessGetHardSecStatus( void );


/**
 *
 * @Name:        haliRegsAccessGetCfgSecStatus()
 *
 * @Description: Get the config secure status
 *
 * @retval #TRUE    Firmware is in config secure mode.
 *
 * @retval #FALSE   Firmware is not in config secure mode.
.*
 *****************************************************************************/
BOOL haliRegsAccessGetCfgSecStatus( void );


/**
 *
 * @Name:        haliRegsAccessGetDbgSecStatus()
 *
 * @Description: Get the debug secure status
 *
 * @retval #TRUE    Firmware is in debug secure mode.
 *
 * @retval #FALSE   Firmware is not in debug secure mode.
.*
 *****************************************************************************/
BOOL haliRegsAccessGetDbgSecStatus( void );


/**
 *
 * @Name:        haliRegsAccessDisableWatchDogTimer0()
 *
 * @Description: Disables the watchdog timer 0
 *
 *****************************************************************************/
void haliRegsAccessDisableWatchDogTimer0( void );

/**
 *
 * @Name:        haliRegsAccessDisableWatchDogTimer1()
 *
 * @Description: Disables the watchdog timer 1
 *
 *****************************************************************************/
void haliRegsAccessDisableWatchDogTimer1( void );


/**
 *
 * @Name:        haliRegsAccessGetSblhwStatus()
 *
 * @Description: Get the SPI Bootstrap Loader Status
 *
 * @return  SPI Bootstrap Loader Status
 *
 *****************************************************************************/
U32 haliRegsAccessGetSblhwStatus( void );


/**
 *
 * @Name:        haliRegsAccessGetSblHwBootLocation()
 *
 * @Description: Get the SPI Boot location
 *
 * @return  SPI Boot location
 *
 *****************************************************************************/
U32 haliRegsAccessGetSblHwBootLocation( void );


/**
 *
 * @Name:        haliRegsAccessSetCheckpoint()
 *
 * @Description: This function updates a TESTMUX scratch register with the
 *               provided checkpoint value.
 *               For Core0 - CCR TMUX Scratch Low register
 *               For Core1 - CCR TMUX Scratch High register
 *
 * @param CheckPoint - Checkpoint value that needs to be set
 * @param CoreNum    - CPU core for which checkpoint needs to be updated
 *
 * @note Bit 31 needs to be toggled between 0 and 1 for each write.
 *
 *****************************************************************************/
void haliRegsAccessSetCheckpoint( U32 CheckPoint, U32 CoreNum );

/**
 * @Name: haliRegsAccessSetPcieTraceCaptureControl()
 *
 * @Description: This function sets the CCR register for PTrace
 *               capture control register.
 *
 * @param RegVal    - Register value that needs to be set
 * @param IsStart   - Set to TRUE if the value needs to be set in the
 *                    Start register, else in the Stop register.
 *
 *****************************************************************************/
void haliRegsAccessSetPcieTraceCaptureControl( U32 RegVal, BOOL IsStart );

/**
 *
 * @Name:        haliRegsAccessGetSpareState()
 *
 * @Description: Get SPARE pins 0-7 from Power on sense register
 *
 * @return 8 bit mask indicating state for each SPARE pin.
 *
 *****************************************************************************/
U8 haliRegsAccessGetSpareState( void );

/**
 * @Name: haliGetPexActiveLanes()
 *
 * @Description: Get the Active lane mask for a given port
 *
 * @return Active lanes mask (16 - bit)
 *
 *****************************************************************************/
U16 haliGetPexActiveLanes( U16 port );


/**
 *
 * @Name:  haliCcrRegFileInit()
 *
 * @Description: Initializes the CCR 'Register File' by writing all zeros.
 *
 * @note: This should only be called after a power-on reset since the hardware
 *        does not initialize the CCR register file contents (it will have
 *        random values).
 *
 *****************************************************************************/
void haliCcrRegFileInit( void );


/**
 *
 * @Name:  haliCcrRegFileWrite()
 *
 * @Description: Writes the provided data to CCR 'Register File'
 *
 * @param[in] PtrData   - Buffer containing the data. This pointer should be
 *                        4 bytes aligned
 * @param[in] NumDwords - Number of Dwords to be written
 *
 *****************************************************************************/
void haliCcrRegFileWrite( PU32 PtrData, U32 NumDwords );

/** @} */

#endif
