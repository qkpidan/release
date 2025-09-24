/***************************************************************************
 *                                                                         *
 *  (c) 2020-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  pmgRegDefs.h
 *          Title:  PCIe Manager public register offsets #define's
 *     Programmer:  Sam Abu-Nassar
 *  Creation Date:  May 06, 2020
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  10/02/24  SH   DCSG01801701: Added offset of PLX speicific registers
 *  07/26/24  KS   DCSG01760111: Added register definition for TEC Control and status
 *  06/10/24  SR   DCSG01695152: Define offset value for L1 PM extended capability
 *  06/03/24  LT   DCSG01705518: Add TIC tag scoreboard control bit mask
 *  05/20/24  LT   DCSG01709554: Add TIC tag scoreboard timeout status bit  
 *  05/03/24  VPK  DCSG01654167: Added register definition for phy error injection
 *                               control and lane error injection control
 *  04/30/24  MG   DCSG01636589: Add macros for port receiver detect
 *  03/07/24  LT   DCSG01649883: Add HW workaround to mask TIC parity error 
 *  03/05/24  SYI  DCSG01669993: Remove unused defines for AT bits
 *  02/12/24  KB   DCSG01599723: Add SFI capability offset
 *  11/02/22  SYI  DCSG01352580: Change choice and DLUT defines names
 *  10/24/22  VP   DCSG01335431: Add GDMA vector mask for LLC chip
 *  08/01/22  SAN  DCSG01200166: Add CHIME control register fields
 *  07/07/22  SYI  DCSG01260723: Add Inbound Address Traps AT field, AT mask shift
 *  02/10/22  SYI  DCSG01113340: CSET DCSG00969149: Add DLUT register dump to
 *                               coredump and CLI
 *  11/11/21  SR   DCSG01051830: Modify CHIME_CONTROL offset
 *  09/06/21  SS   DCSG01001707: Add GDMA RAM soft error counter status offset
 *  08/19/21  PT   DCSG00435636: Add port control register offset
 *  07/11/21  SAN  DCSG00933025: Add response FIFO & P2M messaging defs
 *  06/11/21  MC   DCSG00983362: Add macro's related to GDMA -> Host Port Assignment
 *  06/10/21  SAN  DCSG00933020: Add RLUT full interrupt related regs/fields
 *  05/26/21  SAN  DCSG00969156: Add RLUT mode related definitions
 *  04/26/21  SAN  DCSG00954351: Update offsets for link state change registers
 *  04/21/21  ASV  DCSG00382644: Added offset & shift for MPT CRS bit
 *  04/16/20  DC   DCSG00815508: Add DLUT register defines
 *  04/06/21  SAN  DCSG00935507: Add offsets for HW PCIe serial num from eFuse
 *  11/04/20  SR   DCSG00318600: Add definitions for MPT -> host mappings
 *  09/01/20  AKH  DCSG00318897: Update register offsets & definitions for Atlas2
 *  06/26/20  SAN  DCSG00119594: Add gDMA DMA Destination Control register
 *  05/20/20  SAN  DCSG00230313: Add more PCIe capability HW offsets
 *  05/16/20  SAN  DCSG00212667: Initial version
 *
 *
 * Description
 * ------------
 *  Contain public definitions for registers & bit positions used by the PCIe Manager
 *
 *-------------------------------------------------------------------------
 */

/** @addtogroup pmgRegDefs PCIe Manager Register Offsets and Definitions
 *  @{ */

#if !defined PMG_REG_DEFS_H
#define PMG_REG_DEFS_H



/*****************************************
 * DEFINITIONS
 ****************************************/

/** Base address for PCIe switch registers */
#define PMG_BASE_REGS_PEX                        ((U32)0x60800000)
#define PMG_PEX_REGS_SIZE                        ((U32)0x400000)

/** Base address for the CCR registers */
/** NOTE: PMG_REG_R/W macros will base off PEX registers, so account for CCR in different region */
#define PMG_BASE_REGS_CCR                        ((U32)0xFFF00000)
#define _REG_CCR(offset)                         ((PMG_BASE_REGS_CCR - PMG_BASE_REGS_PEX) + (offset))

/** Base address for FMU registers */
#define PMG_BASE_REGS_FMU_AXI                    ((U32)0x60000000)

/** Per-MPT MSI-X vector-specific definitions (16 vectors per MPT VF, 4DW per vector) */
#define PMG_MPT_MSIX_VECTOR_COUNT                16
#define PMG_MPT_MSIX_VEC_BASE                    (PMG_BASE_REGS_FMU_AXI + 0x2000)
#define PMG_MPT_MSIX_GET_BASE_VEC(VfNum)         (PMG_MPT_MSIX_VEC_BASE + \
                                                 ((U32)(VfNum) * PMG_MPT_MSIX_VECTOR_COUNT * 4 * sizeof(U32)))

/** Chip station base offset & size */
#define PMG_STN_REG_SIZE                         0x10000
#define PMG_STN_OFFSET(Stn)                      (0x100000 + ((U32)(Stn) * PMG_STN_REG_SIZE))

/** Register space size for each switch port */
#define PMG_PORT_REGS_SIZE                       (4 * 1024)

/** Macro to get the register base address of specific port */
#define PMG_GET_PORT_REG_BASE(port)              ((U32)(port) * PMG_PORT_REGS_SIZE)

/** Specific port numbers as specified by the chip documentation */
#define PMG_PORT_NUM_MGMT                        253     /**< Management/Upstream/root port */
#define PMG_PORT_NUM_CHIME                       252     /**< CHIME (For TLPs thru internal switch to FIFO) */
#define PMG_PORT_NUM_GEP                         251     /**< GEP */
#define PMG_PORT_NUM_GEP_DS                      255     /**< GEP parent downstream port */
#define PMG_PORT_NUM_LEVEL0_DS0                  224     /**< First level internal DS port 0 (for ports 0-30)    */
#define PMG_PORT_NUM_LEVEL0_DS1                  225     /**< First level internal DS port 1 (for ports 32-62)   */
#define PMG_PORT_NUM_LEVEL0_DS2                  226     /**< First level internal DS port 2 (for ports 64-94)   */
#define PMG_PORT_NUM_LEVEL0_DS3                  227     /**< First level internal DS port 3 (for ports 96-126)  */
#define PMG_PORT_NUM_LEVEL0_DS4                  228     /**< First level internal DS port 4 (for ports 128-142) */
#define PMG_PORT_NUM_LEVEL1_UP0                  232     /**< Second level internal UP 0 (for ports 0-30)    */
#define PMG_PORT_NUM_LEVEL1_UP1                  233     /**< Second level internal UP 1 (for ports 32-62)   */
#define PMG_PORT_NUM_LEVEL1_UP2                  234     /**< Second level internal UP 2 (for ports 64-94)   */
#define PMG_PORT_NUM_LEVEL1_UP3                  235     /**< Second level internal UP 3 (for ports 96-126)  */
#define PMG_PORT_NUM_LEVEL1_UP4                  236     /**< Second level internal UP 4 (for ports 128-142) */
#define PMG_PORT_NUM_MPT0                        240     /**< Virtual MPT 0 registers */
#define PMG_PORT_NUM_MPT1                        241     /**< Virtual MPT 1 registers */
#define PMG_PORT_NUM_MPT2                        242     /**< Virtual MPT 2 registers */
#define PMG_PORT_NUM_MPT3                        243     /**< Virtual MPT 3 registers */
#define PMG_PORT_NUM_MPT4                        244     /**< Virtual MPT 4 registers */
#define PMG_PORT_NUM_MPT5                        245     /**< Virtual MPT 5 registers */
#define PMG_PORT_NUM_MPT6                        246     /**< Virtual MPT 6 registers */
#define PMG_PORT_NUM_MPT7                        247     /**< Virtual MPT 7 registers */

/** TWC related definitions */
#define PMG_TWC_EP_REGS_SIZE                     (4 * 1024)         /**< Size of regs for a TWC EP */
#define PMG_TWC_GET_REG_BASE_OFFSET(port)        (0x200000 + ((port) * PMG_TWC_EP_REGS_SIZE))

/** gDMA related definitions */
#define PMG_GDMA_SET_VECTOR_MASK                 (U8)((1 << PMG_GDMA_EP_MAX_COUNT) - 1)
#define PMG_GDMA_SET_VECTOR_MASK_LLC             (U8)((1 << PMG_GDMA_EP_MAX_COUNT_LLC) - 1)
#define PMG_GDMA_MAX_VFS_PER_STN                 (8)                /**< Max gDMA VFs in a station */
#define PMG_GDMA_EP_REGS_SIZE                    (16 * 1024)        /**< Size of regs for a gDMA EP */
#define PMG_GDMA_GET_REG_BASE_OFFSET(VfNum)      (0x300000 + ((VfNum) * PMG_GDMA_EP_REGS_SIZE))

/** GDMA -> Host Port Assignment */
#define PMG_REG_GDMA_VF_TO_PORT_ASSIGN_REG       0x1E0104           /**< DMA Stn Reg - DMA VF to Port Assignment */
#define PMG_REG_GDMA_VF_ASSIGN_STN_NUM_OFF       4                  /**< Bit 7:4 - Stn number */
#define PMG_REG_GDMA_VF_ASSIGN_VF_NUM_OFF        8                  /**< Bit 10:8 - VF number */
#define PMG_REG_GDMA_VF_ASSIGN_VF_EN_OFF         31                 /**< Bit 31 - VF Assignment Update Enable */
#define PMG_REG_GDMA_VF_ASSIGN_VF_STATUS_OFF     11                 /**< Bit 11 - VF Assignment Update Status */

/*****************************************
 * GENERIC OFFSETS
 ****************************************/
/** Location of UP/DS PCI/PCIe capabilities in HW */
#define PMG_OFF_CAP_PCI_POWER_MGMT               0x40     /**< PCI Power Management capability offset */
#define PMG_OFF_CAP_PCI_PCIE                     0x68     /**< PCI PCIe capability offset */
#define PMG_OFF_CAP_PCI_MSI                      0x48     /**< PCI MSI capability offset */
#define PMG_OFF_CAP_PCI_BRIDGE_SUBSYS_ID         0xA4     /**< PCI Bridge Subsystem ID capability offset */
#define PMG_OFF_CAP_PCIE_SN                      0x100    /**< PCIe Serial Number capability offset */
#define PMG_OFF_CAP_L1_PM_SUBSTATES              0x110    /**< PCIe L1 PM Substates capability offset */
#define PMG_OFF_CAP_PLX_SPECIFIC                 0x200    /**< PCIe PLX specific registers offset */
#define PMG_OFF_CAP_VSEC_CHIP_ID                 0xB70    /**< PCIe VSEC for hard-coded ID start offset */
#define PMG_OFF_CAP_PCIE_SEC_PCIE                0xDB4    /**< PCIe Secondary PCIe capability offset */
#define PMG_OFF_CAP_PCIE_AER                     0xFB4    /**< PCIe AER capability offset */
#define PMG_OFF_CAP_PCIE_DPC                     0xB60    /**< PCIe DPC capability offset */
#define PMG_OFF_CAP_PCIE_ACS                     0xF24    /**< PCIe Access Control Services capability offset */
#define PMG_OFF_CAP_PCIE_VIRT_CHANNEL            0x148    /**< PCIe Virtual Channel capability offset */
#define PMG_OFF_CAP_PCIE_MULTICAST               0xE00    /**< PCIe Multicast capability offset */
#define PMG_OFF_CAP_PCIE_LTR                     0xB00    /**< PCIe Latency Tolerance Reporting capability offset */
#define PMG_OFF_CAP_PCIE_POWER_BUDGET            0x138    /**< PCIe Power Budgeting capability offset */
#define PMG_OFF_CAP_PCIE_DATA_LINK_FEAT          0xAF4    /**< PCIe Data Link Feature capability offset */
#define PMG_OFF_CAP_PCIE_PHYS_LAYER_16GT         0xD00    /**< PCIe Physical Layer 16 GT/s capability offset */
#define PMG_OFF_CAP_PCIE_LANE_MARGIN             0xD40    /**< PCIe Lane Margining capability offset */
#define PMG_OFF_CAP_PCIE_PHYS_LAYER_32GT         0xE40    /**< PCIe Physical Layer 32 GT/s capability offset */
#define PMG_OFF_CAP_PCIE_SFI                     0xB20    /**< PCIe SFI capability offset */

/** Location of MPT PCI/PCIe capabilities in HW */
#define PMG_MPT_OFF_CAP_PCI_PM                   0x40     /**< PCI Power Management capability offset */
#define PMG_MPT_OFF_CAP_PCI_PCIE                 0x68     /**< PCI PCIe capability offset */
#define PMG_MPT_OFF_CAP_PCI_MSI                  0x48     /**< PCI MSI capability offset */
#define PMG_MPT_OFF_CAP_PCI_MSI_X                0xA4     /**< PCI MSI-X capability offset */
#define PMG_MPT_OFF_CAP_PCIE_SN                  0x100    /**< PCIe Serial Number capability offset */
#define PMG_MPT_OFF_CAP_PCIE_AER                 0xFB4    /**< PCIe AER capability offset */

/** Link state change registers */
#define PMG_OFF_PORT_EVENT_LINK_UP_0             0x1F0840 /**< Per port link up interrupt status 0 */
#define PMG_OFF_PORT_EVENT_LINK_UP_1             0x1F0844 /**< Per port link up interrupt status 1 */
#define PMG_OFF_PORT_EVENT_LINK_UP_2             0x1F0848 /**< Per port link up interrupt status 2 */
#define PMG_OFF_PORT_EVENT_LINK_UP_3             0x1F084C /**< Per port link up interrupt status 3 */
#define PMG_OFF_PORT_EVENT_LINK_UP_4             0x1F08C0 /**< Per port link up interrupt status 4 */
#define PMG_OFF_PORT_EVENT_LINK_DOWN_0           0x1F0850 /**< Per port link down interrupt status 0 */
#define PMG_OFF_PORT_EVENT_LINK_DOWN_1           0x1F0854 /**< Per port link down interrupt status 1 */
#define PMG_OFF_PORT_EVENT_LINK_DOWN_2           0x1F0858 /**< Per port link down interrupt status 2 */
#define PMG_OFF_PORT_EVENT_LINK_DOWN_3           0x1F085C /**< Per port link down interrupt status 3 */
#define PMG_OFF_PORT_EVENT_LINK_DOWN_4           0x1F08C4 /**< Per port link down interrupt status 4 */
#define PMG_OFF_PORT_EVENT_LINK_MASK_0           0x1F0860 /**< Per port link state change interrupt mask 0 */
#define PMG_OFF_PORT_EVENT_LINK_MASK_1           0x1F0864 /**< Per port link state change interrupt mask 1 */
#define PMG_OFF_PORT_EVENT_LINK_MASK_2           0x1F0868 /**< Per port link state change interrupt mask 2 */
#define PMG_OFF_PORT_EVENT_LINK_MASK_3           0x1F086C /**< Per port link state change interrupt mask 3 */
#define PMG_OFF_PORT_EVENT_LINK_MASK_4           0x1F08C8 /**< Per port link state change interrupt mask 4 */
#define PMG_OFF_PORT_EVENT_LINK_STATUS_0         0x1F0870 /**< Per port link state status 0 */
#define PMG_OFF_PORT_EVENT_LINK_STATUS_1         0x1F0874 /**< Per port link state status 1 */
#define PMG_OFF_PORT_EVENT_LINK_STATUS_2         0x1F0878 /**< Per port link state status 2 */
#define PMG_OFF_PORT_EVENT_LINK_STATUS_3         0x1F087C /**< Per port link state status 3 */
#define PMG_OFF_PORT_EVENT_LINK_STATUS_4         0x1F08CC /**< Per port link state status 4 */

#define PMG_OFF_PORT_CTRL                        0x208    /**< Port control */
#define PMG_OFF_CHIME_CTRL                       0x1F08B4 /**< Chime Control */
#define PMG_OFF_PORT_CAP_BUS                     0x97C    /**< Port captured bus */
#define PMG_OFF_PORT_TAG_SB_CTRL                 0x790    /**< Tag scoreboard timeout control */
#define PMG_OFF_PORT_TAG_SB_PORT_EN              0x3B0    /**< Tag scoreboard enable (1 bit per port) */
#define PMG_OFF_PORT_FRAMING_ERR_STAT            0x724    /**< Gen3 Framing Error Status Register */
#define PMG_OFF_PORT_TIC_PARITY_ERR_MASK         0x758    /**< TIC parity error mask */
#define PMG_OFF_PORT_TIC_STN_CTRL                0x760    /**< TIC station control */
#define PMG_OFF_PORT_DP_BIST_CTRL                0x768    /**< Datapath BIST global control */
#define PMG_OFF_PORT_EGRESS_CTRL_STAT            0xF30    /**< Port egress control/status */
#define PMG_OFF_PORT_TEC_CTRL_STAT               0xF34    /**< Port TEC control/status EGR credit timeout*/

#define PMG_OFF_PORT_PHYS_RECV_DETECT            0x200      /**< Port's register base offset for receiver detection status [31:16] */
#define PMG_OFF_PORT_PHYS_RECV_DETECT_MASK       0xFFFF0000 /**< Only upper half of the register is needed */
#define PMG_OFF_PORT_PHYS_RECV_DETECT_SHIFT      16         /**< For shifting the masked register value to get the status */

#define PMG_OFF_ERR_PORT_RECEIVER                0xBF4    /**< Port receiver */
#define PMG_OFF_ERR_BAD_TLP_CNTR                 0xFAC    /**< Bad TLP error counter */
#define PMG_OFF_ERR_BAD_DLLP_CNTR                0xFB0    /**< Bad DLLP error counter */
#define PMG_OFF_ERR_RECOVERY_DIAG                0xBC4    /**< Recovery diagnostic */
#define PMG_OFF_ERR_UTP_DIAG(quad)               (0x238 + (quad * 4)) /**< UTP quad x diagnostic */
#define PMG_OFF_ERR_TEC_STN0_3_PLD_RAM_ERR_CNTR  0x800    /**< TEC station 0-3 payload RAM error counter */
#define PMG_OFF_ERR_TEC_STN4_7_PLD_RAM_ERR_CNTR  0x804    /**< TEC station 4-7 payload RAM error counter */
#define PMG_OFF_ERR_TEC_STN8_PLD_RAM_ERR_CNTR    0x808    /**< TEC station 8 and PSB payload RAM error counter */
#define PMG_OFF_ERR_TEC_STN0_3_HDR_RAM_ERR_CNTR  0x810    /**< TEC station 0-3 Header RAM error counter 0 */
#define PMG_OFF_ERR_TEC_STN4_7_HDR_RAM_ERR_CNTR  0x814    /**< TEC station 4-7 Header RAM error counter 1 */
#define PMG_OFF_ERR_TEC_STN8_HDR_RAM_ERR_CNTR    0x818    /**< TEC station 8 and PSB Header RAM error counter 2 */
#define PMG_OFF_ERR_TEC_STN0_3_PLL_RAM_ERR_CNTR  0x81C    /**< TEC PLL RAM error counter 0 */
#define PMG_OFF_ERR_TEC_STN4_7_PLL_RAM_ERR_CNTR  0x820    /**< TEC PLL RAM error counter 2 */
#define PMG_OFF_ERR_TEC_STN8_PLL_RAM_ERR_CNTR    0x824    /**< TEC PLL RAM error counter 3 */
#define PMG_OFF_ERR_TEC_MISC_RAM_ERR_CNTR        0x828    /**< TEC MISC RAM error counter */
#define PMG_OFF_ERR_TEC_STN0_3_SQLL_RAM_ERR_CNTR 0x838    /**< TEC SQLL RAM error counter 1 */
#define PMG_OFF_ERR_TEC_STN4_7_SQLL_RAM_ERR_CNTR 0x83C    /**< TEC SQLL RAM error counter 2 */
#define PMG_OFF_ERR_TEC_STN8_SQLL_RAM_ERR_CNTR   0x840    /**< TEC SQLL RAM error counter 3 */
#define PMG_OFF_ERR_TEC_DQLL_RAM_ERR_CNTR1       0x844    /**< TEC DQLL RAM error counter 1 */
#define PMG_OFF_ERR_TEC_DQLL_RAM_ERR_CNTR2       0x848    /**< TEC DQLL RAM error counter 2 */
#define PMG_OFF_ERR_RDR_MISC_RAM_ERR_CNTR        0x850    /**< RDR MISC RAM error counter */
#define PMG_OFF_ERR_SOFT_ERR_INJ                 0x82C    /**< Soft error injection */
#define PMG_OFF_ERR_SOFT_ERR_INJ2                0x84C    /**< Soft error injection 2 */
#define PMG_OFF_PHY_ERR_INJ_CTRL                 0x25C    /**< Phy error injection control */
#define PMG_OFF_LANE_ERR_INJ_CTRL                0xBA8    /**< Lane Error Injection Control */

/** Station-specific offsets */
#define PMG_OFF_STN_CFG_RETRY                    0x10     /**< Per host in each station CFG_RETRY enable */
#define PMG_OFF_STN_WR_CREDIT_THRESHOLD          0x20     /**< Per station port WR credit threshold */
#define PMG_OFF_STN_WR_PIGGYBACK_INFO            0x60     /**< Per station port exchanged fabric information */
#define PMG_OFF_STN_RID_BUS_H2G_INDEX            0xA4     /**< Per station ReqID bus Host -> Global entry index */
#define PMG_OFF_STN_RID_BUS_H2G_LUT              0xA000   /**< Per station ReqID bus Host -> Global LUT */
#define PMG_OFF_STN_RID_BUS_G2H_INDEX            0xA8     /**< Per station ReqID bus Global -> Host CAM entry index */
#define PMG_OFF_STN_RID_BUS_G2H_LUT              0x9000   /**< Per station ReqID bus Global -> Host LUT */
#define PMG_OFF_STN_RID_BUS_G2H_ENTRY            0x9800   /**< Per station ReqID bus Global -> Host CAM entry values */
#define PMG_OFF_STN_GDMA_SAFETY_0                0x120    /**< Per station gDMA safety options 0 */
#define PMG_OFF_STN_GDMA_SAFETY_1                0x124    /**< Per station gDMA safety options 1 */
#define PMG_OFF_STN_GDMA_TXQ_RD_TC               0x100    /**< Per station gDMA TxQ read Traffic Class */
#define PMG_OFF_STN_GDMA_RXQ_RD_TC               0x12C    /**< Per station gDMA RxQ read Traffic Class */
#define PMG_OFF_STN_GDMA_RAM_SOFT_ERR_CNT        0x15C    /**< gDMA RAM soft error count status - specific to PSB station */
#define PMG_OFF_STN_GDMA_REM_CPL__MWR_TC         0x168    /**< Per station gDMA remote read cpl mem write TC */
#define PMG_OFF_STN_GDMA_TC_OVERRIDE_EN          0x16C    /**< Per station gDMA Traffic Class override enable */
#define PMG_OFF_STN_TWC_HOST_CAP_BUS             0xBF00   /**< Per station port TWC host-side captured bus */
#define PMG_OFF_STN_GDMA_HOST_CAP_BUS            0xBF40   /**< Per station port gDMA host-side captured bus */
#define PMG_OFF_STN_ID_TRAP_PRIM_TBL             0xBC00   /**< Per station ID trap primary table base */
#define PMG_OFF_STN_ID_TRAP_SEC_TBL              0xC000   /**< Per station ID trap secondary table base */
#define PMG_OFF_STN_FN0_OVERRIDE                 0xBE00   /**< Per station, Fn0 override */
#define PMG_OFF_STN_ADDR_TRAP_INDEX              0xA0     /**< Per station address trap CAM entry selection index */
#define PMG_OFF_STN_ADDR_TRAP_INBOUND            0xE000   /**< Per station inbound address trap base */
#define PMG_OFF_STN_ADDR_TRAP_OUTBOUND           0xF000   /**< Per station outbound address trap base */

/** CHIME control register fields */
#define PMG_CHIME_CTRL_EEP_PRIVILEGE_MASK        (1 << 0)   /**< [0] EEPROM privilege for DBI requests */
#define PMG_CHIME_CTRL_ADDTNL_WAIT_TIME_MASK     (0xF << 4) /**< [7:4] Additional CHIME bus cycle wait time */
#define PMG_CHIME_CTRL_CPL_CREDIT_AVAIL_MASK     (1 << 16)  /**< [16] CHIME completion credit available */
#define PMG_CHIME_CTRL_POSTED_CREDIT_AVAIL_MASK  (1 << 17)  /**< [17] CHIME posted credit available */

/** TIC tag scoreboard timer control */
#define PMG_TAG_SB_CTRL_TIMEOUT_CLK_DIVIDER_SHIFT (0)               /**< TIC tag scoreboard control: timeout clk divider offset */
#define PMG_TAG_SB_CTRL_TIMEOUT_CLK_DIVIDER_MASK  (0x1FFF)          /**< TIC tag scoreboard control: timeout clk divider mask*/

#define PMG_TAG_SB_CTRL_TIMEOUT_CLK_SELECT_SHIFT  (15)              /**< TIC tag scoreboard control: timeout clk select offset */
#define PMG_TAG_SB_CTRL_TIMEOUT_CLK_SELECT_MASK   (1 << 15)         /**< TIC tag scoreboard control: timeout clk select mask*/

#define PMG_TAG_SB_CTRL_TIMEOUT_VAL_SHIFT         (16)              /**< TIC tag scoreboard control: timeout value offset */
#define PMG_TAG_SB_CTRL_TIMEOUT_VAL_MASK          (0xF << 16)       /**< TIC tag scoreboard control: timeout value mask*/

#define PMG_TAG_SB_CTRL_TIMEOUT_4US_DIVIDER       (15)              /**< TIC tag scoreboard control: timer divider based on 4us grandularity */

/** TIC tag scoreboard timeout error status */
#define PMG_TIC_TAG_SB_TIMEOUT_ERR_STATUS        ((U32)1 << 31)   /**< TIC tag scoreboard timeout error status */

/** TIC Parity Error register fields */
#define PMG_TIC_NPTAG_FIELD_PARITY_ERR_MASK      ((U32)1 << 3)   /**< [3] nptag field parity error(0:No error is detected, 1:Error is detected) */

/** Power management user Hotplug config register */
#define PMG_OFF_PORT_PM_HP_CONFIG                0xF70
#define PMG_OFF_PORT_PM_HP_SHPC                  (1 << 15) /**< Port is serial hot plug port using I/O expanders. */

/** Port TC select register */
#define PMG_OFF_PORT_TC_SEL                      0xF44    /**< Per-port TC Select */
#define PMG_PORT_TC_SEL_TAGSB_CTRL_MASK          (3 << 2) /**< [3:2] TagSB control (0=8b/10b 2=2b 3=10b) */
#define PMG_PORT_TC_SEL_TAGSB_CTRL_SHIFT         (2)      /**< [3:2] TagSB control bit shift */
#define PMG_PORT_TC_SEL_CRS_EN_MASK              (1 << 8) /**< [8] Config Retry Status (CRS) enable */

/** Port TC select tagSB control values */
#define PMG_PORT_TC_SEL_TAGSB_CTRL_8B_10B        (0)      /** TagSB control: 8-bit/10-bit based on requester */
#define PMG_PORT_TC_SEL_TAGSB_CTRL_8B            (2)      /** TagSB control: 8-bit limit */
#define PMG_PORT_TC_SEL_TAGSB_CTRL_10B           (3)      /** TagSB control: 10-bit limit */

/** TWC-specific offsets */
#define PMG_OFFSET_TWC_BAR2_SETUP                0xE8     /**< Per TWC BAR 2 setup/mask register */
#define PMG_OFFSET_TWC_BAR3_SETUP                0xEC     /**< Per TWC BAR 2 setup/mask register */
#define PMG_OFFSET_TWC_ALUT_CTRL_INGRESS         0xCB0    /**< Per TWC ingress ALUT control */
#define PMG_OFFSET_TWC_ALUT_CTRL_EGRESS          0xCB4    /**< Per TWC egress ALUT control */
#define PMG_OFFSET_TWC_ALUT_INGRESS_INDEX        0xCE4    /**< Per TWC ingress ALUT index */
#define PMG_OFFSET_TWC_ALUT_INGRESS_ENTRY        0xCE8    /**< Per TWC ingress ALUT entry */
#define PMG_OFFSET_TWC_RLUT_ENTRY_DATA           0xCC0    /**< Per TWC RLUT entry data */
#define PMG_OFFSET_TWC_RLUT_ENTRY_INDEX          0xCC4    /**< Per TWC RLUT entry index */
#define PMG_OFFSET_TWC_RLUT_ACCESS               0xCC8    /**< Per TWC RLUT backdoor access */

/** TWC RLUT backdoor access bit fields */
#define PMG_TWC_RLUT_ACCESS_WRITE_PTR_SHIFT      0           /**< Port's RLUT write pointer */
#define PMG_TWC_RLUT_ACCESS_ENTRY_COUNT_SHIFT    10          /**< Port's RLUT entry count */
#define PMG_TWC_RLUT_ACCESS_WRITE_ENABLE_SHIFT   23          /**< Write enable access (RZW1) */
#define PMG_TWC_RLUT_ACCESS_INT_FULL_STAT_SHIFT  24          /**< RLUT full interrupt status */
#define PMG_TWC_RLUT_ACCESS_INT_FULL_MASK_SHIFT  25          /**< RLUT full interrupt mask */

#define PMG_TWC_RLUT_ACCESS_WRITE_PTR_MASK       0x000003FF  /**< [9:0] */
#define PMG_TWC_RLUT_ACCESS_ENTRY_COUNT_MASK     0x0007FC00  /**< [18:10] */
#define PMG_TWC_RLUT_ACCESS_WRITE_ENABLE_MASK    0x00800000  /**< [23] */
#define PMG_TWC_RLUT_ACCESS_INT_FULL_STAT_MASK   0x01000000  /**< [24] */
#define PMG_TWC_RLUT_ACCESS_INT_FULL_MASK_MASK   0x02000000  /**< [25] */

/** gDMA specific offsets */
#define PMG_OFFSET_GDMA_CTRL_STAT                0x868    /**< Per gDMA control/status */
#define PMG_OFFSET_GDMA_DEST_CTRL                0x90C    /**< Per gDMA destination control */

/** gDMA control/status register bits */
#define PMG_GDMA_CTRL_FN_STAT_SHIFT              0        /**< DMA function enabled status */
#define PMG_GDMA_CTRL_IDLE_STAT_SHIFT            2        /**< DMA idle status */
#define PMG_GDMA_CTRL_RESET_PEND_SHIFT           3        /**< DMA reset is pending */
#define PMG_GDMA_CTRL_RESET_COMPL_SHIFT          4        /**< DMA reset is complete */
#define PMG_GDMA_CTRL_WORK_REQ_ERR_SHIFT         8        /**< DMA disabled due to Work Req read error */
#define PMG_GDMA_CTRL_RXQ_READ_ERR_SHIFT         9        /**< DMA disabled due to RxQ read error */
#define PMG_GDMA_CTRL_ZEROB_RD_ERR_SHIFT         10       /**< DMA disabled due to Zero byte read error */
#define PMG_GDMA_CTRL_LINK_DOWN_SHIFT            11       /**< DMA disabled due to link down */
#define PMG_GDMA_CTRL_LINK_STAT_SHIFT            15       /**< DMA link status */
#define PMG_GDMA_CTRL_FN_ENABLE_SHIFT            16       /**< DMA function enable */
#define PMG_GDMA_CTRL_INITIATE_FLR_SHIFT         18       /**< Initiate FLR of DMA function */
#define PMG_GDMA_CTRL_LINK_STAT_INT_SHIFT        31       /**< Trigger link status interrupt */

/** gDMA control/status register all RW1C bits */
#define PMG_GDMA_CTRL_STAT_RW1C_BITS_MASK        (((U32)1 << PMG_GDMA_CTRL_RESET_COMPL_SHIFT) | \
                                                   ((U32)1 << PMG_GDMA_CTRL_WORK_REQ_ERR_SHIFT) | \
                                                   ((U32)1 << PMG_GDMA_CTRL_RXQ_READ_ERR_SHIFT) | \
                                                   ((U32)1 << PMG_GDMA_CTRL_ZEROB_RD_ERR_SHIFT) | \
                                                   ((U32)1 << PMG_GDMA_CTRL_LINK_DOWN_SHIFT))

/** gDMA destination control register bits */
#define PMG_GDMA_DEST_CTRL_OVRID_NO_SNOOP_MASK   (1 << 4)
#define PMG_GDMA_DEST_CTRL_OVRID_REL_ORD_MASK    (1 << 5)
#define PMG_GDMA_DEST_CTRL_OVRID_ENABLE_MASK     (1 << 6)

/** TEC Station RAM Error Counters */
#define PMG_TEC_STN_RAM_ERR_CNT_SHIFT            8
#define PMG_TEC_STN_RAM_ERR_CNT_MASK             0xFF
#define PMG_TEC_STN_RAM_ERR_STN_PER_REG          4

/** TIC Station Control */
#define PMG_TIC_STN_CTRL_RLUT_DISABLE_SHIFT      21
#define PMG_TIC_STN_CTRL_RLUT_DISABLE_MASK       ((U32)1 << PMG_TIC_STN_CTRL_RLUT_DISABLE_SHIFT)


/*****************************************
 * SPECIFIC PORT/DEVICE BASE OFFSETS
 ****************************************/

#define PMG_BASE_PORT_REG                        PMG_GET_PORT_REG_BASE( 0x0 )                /**< Base for all P2P ports */
#define PMG_BASE_MGMT_REG                        PMG_GET_PORT_REG_BASE( PMG_PORT_NUM_MGMT )  /**< Base of management port */
#define PMG_BASE_GEP_REG                         PMG_GET_PORT_REG_BASE( PMG_PORT_NUM_GEP )   /**< Base of GEP EP */
#define PMG_BASE_GEP_DS_REG                      PMG_GET_PORT_REG_BASE( PMG_PORT_NUM_GEP_DS )/**< Base of DS above GEP */
#define PMG_BASE_MPT0_REG                        PMG_GET_PORT_REG_BASE( PMG_PORT_NUM_MPT0 )  /**< Base of MPT 0 EP */
#define PMG_BASE_MPT1_REG                        PMG_GET_PORT_REG_BASE( PMG_PORT_NUM_MPT1 )  /**< Base of MPT 1 EP */
#define PMG_BASE_MPT2_REG                        PMG_GET_PORT_REG_BASE( PMG_PORT_NUM_MPT2 )  /**< Base of MPT 2 EP */
#define PMG_BASE_MPT3_REG                        PMG_GET_PORT_REG_BASE( PMG_PORT_NUM_MPT3 )  /**< Base of MPT 3 EP */
#define PMG_BASE_MPT4_REG                        PMG_GET_PORT_REG_BASE( PMG_PORT_NUM_MPT4 )  /**< Base of MPT 4 EP */
#define PMG_BASE_MPT5_REG                        PMG_GET_PORT_REG_BASE( PMG_PORT_NUM_MPT5 )  /**< Base of MPT 5 EP */
#define PMG_BASE_MPT6_REG                        PMG_GET_PORT_REG_BASE( PMG_PORT_NUM_MPT6 )  /**< Base of MPT 6 EP */
#define PMG_BASE_MPT7_REG                        PMG_GET_PORT_REG_BASE( PMG_PORT_NUM_MPT7 )  /**< Base of MPT 7 EP */




/*****************************************
 * CHIP REGISTERS
 ****************************************/

/*************************************************************************
 * NOTE: PCIe Manager (PMG) only accesses PEX switch and some CCR registers.
 *       Unless explicitly a CCR register (indicated via macro), a register
 *       is considered to be a PCIe switch register and it' defined as the
 *       offset from the PEX base (ie 6080_0000h).
 ************************************************************************/

#define PMG_REG_CHIP_DEV_VEN_ID                  _REG_CCR( 0x0 )      /**< Hard-coded chip device/vendor ID */
#define PMG_REG_CHIP_REV                         _REG_CCR( 0x04 )     /**< Hard-coded chip revision */
#define PMG_REG_PCIE_SW_MODE                     _REG_CCR( 0xB0 )     /**< PCIe switch mode */
#define PMG_REG_PCIE_STRAP_STN_CFG_0             _REG_CCR( 0x100 )    /**< Station 0/1 strap configuration */
#define PMG_REG_PCIE_STRAP_STN_CFG_1             _REG_CCR( 0x104 )    /**< Station 2/3 strap configuration */
#define PMG_REG_PCIE_STRAP_STN_CFG_2             _REG_CCR( 0x108 )    /**< Station 4/5 strap configuration */
#define PMG_REG_PCIE_STRAP_STN_CFG_3             _REG_CCR( 0x10C )    /**< Station 6/7 strap configuration */
#define PMG_REG_PCIE_STRAP_STN_CFG_4             _REG_CCR( 0x110 )    /**< Station 8 strap configuration */
#define PMG_REG_PCIE_UPSTREAM_PORT               _REG_CCR( 0x1A4 )    /**< PCIe upstream port */
#define PMG_REG_PCIE_STRAP_CONFIG                _REG_CCR( 0x1A8 )    /**< PCIe miscellaneous strap configuration */
#define PMG_REG_PCIE_CONFIG                      _REG_CCR( 0x1AC )    /**< PCIe miscellaneous configuration */
#define PMG_REG_PCIE_CONFIG_RELEASE              _REG_CCR( 0x1B0 )    /**< PCIe configuration release */
#define PMG_REG_PORT_TYPE0                       _REG_CCR( 0x120 )    /**< Port types for ports 0-15 */
#define PMG_REG_PORT_TYPE1                       _REG_CCR( 0x124 )    /**< Port types for ports 16-31 */
#define PMG_REG_PORT_TYPE2                       _REG_CCR( 0x128 )    /**< Port types for ports 32-47 */
#define PMG_REG_PORT_TYPE3                       _REG_CCR( 0x12C )    /**< Port types for ports 48-63 */
#define PMG_REG_PORT_TYPE4                       _REG_CCR( 0x130 )    /**< Port types for ports 64-79 */
#define PMG_REG_PORT_TYPE5                       _REG_CCR( 0x134 )    /**< Port types for ports 80-95 */
#define PMG_REG_PORT_TYPE7                       _REG_CCR( 0x138 )    /**< Port types for ports 96-111 */
#define PMG_REG_PORT_TYPE8                       _REG_CCR( 0x13C )    /**< Port types for ports 112-127 */
#define PMG_REG_PORT_TYPE9                       _REG_CCR( 0x140 )    /**< Port types for ports 128-143 */
#define PMG_REG_PORT_CLOCK_MODE_0                _REG_CCR( 0x160 )    /**< Clock mode for ports 0-15 */
#define PMG_REG_PORT_CLOCK_MODE_1                _REG_CCR( 0x164 )    /**< Clock mode for ports 16-31 */
#define PMG_REG_PORT_CLOCK_MODE_2                _REG_CCR( 0x168 )    /**< Clock mode for ports 32-47 */
#define PMG_REG_PORT_CLOCK_MODE_3                _REG_CCR( 0x16C )    /**< Clock mode for ports 48-63 */
#define PMG_REG_PORT_CLOCK_MODE_4                _REG_CCR( 0x170 )    /**< Clock mode for ports 64-79 */
#define PMG_REG_PORT_CLOCK_MODE_5                _REG_CCR( 0x174 )    /**< Clock mode for ports 80-95 */
#define PMG_REG_PORT_CLOCK_MODE_7                _REG_CCR( 0x178 )    /**< Clock mode for ports 96-111 */
#define PMG_REG_PORT_CLOCK_MODE_8                _REG_CCR( 0x17C )    /**< Clock mode for ports 112-127 */
#define PMG_REG_PORT_CLOCK_MODE_9                _REG_CCR( 0x180 )    /**< Clock mode for ports 128-143 */
#define PMG_REG_PORT_STN_DPR_ENABLE              _REG_CCR( 0x1B4 )    /**< Per station DPR enable */
#define PMG_REG_MOD_SPECIFIC_RESET_0             _REG_CCR( 0x410 )    /**< Module specific resets 0 */
#define PMG_REG_MOD_SPECIFIC_RESET_1             _REG_CCR( 0x414 )    /**< Module specific resets 1 */
#define PMG_REG_MOD_SPECIFIC_RESET_2             _REG_CCR( 0x418 )    /**< Module specific resets 2 */
#define PMG_REG_MOD_SPECIFIC_RESET_3             _REG_CCR( 0x41C )    /**< Module specific resets 3 */
#define PMG_REG_MOD_SPECIFIC_RESET_4             _REG_CCR( 0x420 )    /**< Module specific resets 4 */
#define PMG_REG_MOD_SPECIFIC_RESET_5             _REG_CCR( 0x424 )    /**< Module specific resets 5 */
#define PMG_REG_MOD_SPECIFIC_RESET_6             _REG_CCR( 0x428 )    /**< Module specific resets 6 */
#define PMG_REG_MOD_SPECIFIC_RESET_7             _REG_CCR( 0x42C )    /**< Module specific resets 7 */
#define PMG_REG_MOD_SPECIFIC_RESET_8             _REG_CCR( 0x430 )    /**< Module specific resets 8 */
#define PMG_REG_MOD_SPECIFIC_RESET_9             _REG_CCR( 0x434 )    /**< Module specific resets 9 */
#define PMG_REG_OEM_PCIE_SER_NUM_LOW             _REG_CCR( 0x508 )    /**< RO PCIe serial number from eFuse (low 32b) */
#define PMG_REG_OEM_PCIE_SER_NUM_HIGH            _REG_CCR( 0x50C )    /**< RO PCIe serial number from eFuse (high 32b) */

#define PMG_REG_PORT_CFG_0                       0x300                /**< Port configuration for station 0 and 1 */
#define PMG_REG_PORT_CFG_1                       0x304                /**< Port configuration for station 2 and 3 */
#define PMG_REG_PORT_CFG_2                       0x308                /**< Port configuration for station 4 and 5 */
#define PMG_REG_PORT_CFG_3                       0x31C                /**< Port configuration for station 6 and 7 */
#define PMG_REG_PORT_CFG_4                       0x320                /**< Port configuration for station 8 */
#define PMG_REG_PORT_CLOCK_EN_0                  0x30C                /**< Port clock enable for 0-31 */
#define PMG_REG_PORT_CLOCK_EN_1                  0x310                /**< Port clock enable for 32-63 */
#define PMG_REG_PORT_CLOCK_EN_2                  0x314                /**< Port clock enable for 64-95 */
#define PMG_REG_PORT_CLOCK_EN_3                  0x318                /**< Port clock enable for 96-127 */
#define PMG_REG_PORT_CLOCK_EN_4                  0x324                /**< Port clock enable for 128-143 */
#define PMG_REG_VS0_UPSTREAM                     0x360                /**< Port upstream setting */

#define PMG_REG_SWITCH_ID                        0x1F0000             /**< The switch ID in a fabric topology */
#define PMG_REG_INT_MASK_SET                     0x1F0004             /**< Set GEP interrupts mask */
#define PMG_REG_INT_MASK_CLEAR                   0x1F0008             /**< Clear GEP interrupts mask */
#define PMG_REG_INT_STATUS                       0x1F000C             /**< GEP interrupts status */
#define PMG_REG_INT_STN_ERROR_SRC                0x1F0010             /**< Station error source station(s) */
#define PMG_REG_TLP_BUFF_ADDR_LOW                0x1F0020             /**< TLP FIFO address low 32-bits */
#define PMG_REG_TLP_BUFF_ADDR_HIGH               0x1F0024             /**< TLP FIFO address upper 32-bits */
#define PMG_REG_TLP_FIFO_HEAD                    0x1F0028             /**< TLP FIFO head pointer */
#define PMG_REG_TLP_FIFO_TAIL                    0x1F002C             /**< TLP FIFO tail pointer */

#define PMG_REG_MPT_TO_HOST_MAP_0                0x1F0080             /**< MPT -> Host mapping & enable for MPT 0-3 */
#define PMG_REG_MPT_TO_HOST_MAP_1                0x1F0110             /**< MPT -> Host mapping & enable for MPT 4-7 */
#define PMG_REG_MPT_TO_HOST_PF_VF_ENABLE         0x1F0114             /**< MPT 0-7 enable */
#define PMG_REG_PCI_TO_MAV_BAR0_LOW              0x1F0090             /**< P2M BAR 0 decode low 32-bit PCI address */
#define PMG_REG_PCI_TO_MAV_BAR0_HIGH             0x1F0094             /**< P2M BAR 0 decode upper 32-bit PCI address */
#define PMG_REG_PCI_TO_MAV_BAR0_SIZE             0x1F0098             /**< P2M BAR 0 size */
#define PMG_REG_PCI_TO_MAV_BAR2_LOW              0x1F00C0             /**< P2M BAR 2 decode low 32-bit PCI address */
#define PMG_REG_PCI_TO_MAV_BAR2_HIGH             0x1F00C4             /**< P2M BAR 2 decode upper 32-bit PCI address */
#define PMG_REG_PCI_TO_MAV_BAR2_SIZE             0x1F00C8             /**< P2M BAR 2 size */
#define PMG_REG_PCI_TO_MAV_MISC_CTRL             0x1F00A0             /**< P2M control */
#define PMG_REG_PCI_HOST_MPT0_VF_GID             0x1F00D0             /**< Routing of MPT0 traffic through fabric */
#define PMG_REG_PCI_HOST_MPT1_VF_GID             0x1F00D4             /**< Routing of MPT1 traffic through fabric */
#define PMG_REG_PCI_HOST_MPT2_VF_GID             0x1F00D8             /**< Routing of MPT2 traffic through fabric */
#define PMG_REG_PCI_HOST_MPT3_VF_GID             0x1F00DC             /**< Routing of MPT3 traffic through fabric */
#define PMG_REG_PCI_HOST_MPT4_VF_GID             0x1F0120             /**< Routing of MPT4 traffic through fabric */
#define PMG_REG_PCI_HOST_MPT5_VF_GID             0x1F0124             /**< Routing of MPT5 traffic through fabric */
#define PMG_REG_PCI_HOST_MPT6_VF_GID             0x1F0128             /**< Routing of MPT6 traffic through fabric */
#define PMG_REG_PCI_HOST_MPT7_VF_GID             0x1F012C             /**< Routing of MPT7 traffic through fabric */

#define PMG_REG_RESP_FIFO_DW_BASE                0x1F0600             /**< PEX response FIFO DW base */
#define PMG_REG_RESP_FIFO_CTRL                   0x1F0700             /**< PEX response FIFO control */
#define PMG_REG_P2M_MSG_STD_PREFIX_DW0           0x1F08F0             /**< Messaging buffer standard TLP prefix DW0 */
#define PMG_REG_P2M_MSG_STD_PREFIX_DW1           0x1F08F4             /**< Messaging buffer standard TLP prefix DW1 */
#define PMG_REG_P2M_MSG_STD_PREFIX_DW2           0x1F08F8             /**< Messaging buffer standard TLP prefix DW2 */
#define PMG_REG_P2M_MSG_STD_PREFIX_DW3           0x1F08FC             /**< Messaging buffer standard TLP prefix DW3 */
#define PMG_REG_P2M_MSG_BUFFER                   0x1F0900             /**< Messaging buffer for ARM to ARM messages */
#define PMG_REG_P2M_MSG_COMMIT                   0x1F09A0             /**< Messaging buffer commit register */
#define PMG_REG_P2M_MSG_STATUS                   0x1F09A4             /**< Messaging buffer status register */
#define PMG_REG_P2M_MSG_DEST_PORT                0x1F099C             /**< Messaging buffer destination port */

/** TWC global segment size */
#define PMG_REG_TWC_GBL_SEGMENT_SIZE             (PMG_BASE_GEP_REG + 0xCE0)



/*****************************************
 * REGISTER-SPECIFIC BITS & FIELDS
 ****************************************/

/** PCIe switch mode (FFF000B0h) */
#define PMG_PCIE_SW_MODE_MASK                    0x3     /**< [1:0] Operating mode */

/** Interrupt register bits (1F0004h/1F0008h/1F000Ch) */
#define PMG_REG_INT_TLP_REDIRECT_SHIFT           0       /**< [0] TLP FIFO redirect */
#define PMG_REG_INT_LINK_STATE_CHNG_SHIFT        1       /**< [1] Link state change */
#define PMG_REG_INT_TLP_FIFO_FULL_SHIFT          2       /**< [2] TLP FIFO full */
#define PMG_REG_INT_MGR_DOORBELL_SHIFT           3       /**< [3] ARM -> MGR doorbell */
#define PMG_REG_INT_PERIPHERAL_LOW_SHIFT         4       /**< [4] Peripheral low */
#define PMG_REG_INT_PERIPHERAL_HIGH_SHIFT        5       /**< [5] Peripheral high */
#define PMG_REG_INT_GPIO_SHIFT                   6       /**< [6] GPIO */
#define PMG_REG_INT_STN_ERROR_SHIFT              7       /**< [7] Station RAM or RLUT full error */
#define PMG_REG_INT_TWC_DOORBELL_SHIFT           8       /**< [23:8] TWC Host->Mgr doorbells */

/** PEX Response FIFO control bits/fields (1F0700h) */
#define PMG_REG_DW_RESP_FIFO_CTRL_HDR_3DW       ((U32)0 << 8) /**< Resp FIFO ctrl - 3DW header */
#define PMG_REG_DW_RESP_FIFO_CTRL_HDR_4DW       ((U32)1 << 8) /**< Resp FIFO ctrl - 4DW header */
#define PMG_REG_DW_RESP_FIFO_CTRL_HDR_5DW       ((U32)2 << 8) /**< Resp FIFO ctrl - 5DW header */

/** MCPU Message (P2M message buffer) register bits (1F09A0h/1F09A4h) */
#define PMG_REG_P2M_MSG_COMMIT_HDR_3DW           ((U32)0 << 9) /**< P2M Msg - 3DW header */
#define PMG_REG_P2M_MSG_COMMIT_HDR_4DW           ((U32)1 << 9) /**< P2M Msg - 4DW header */
#define PMG_REG_P2M_MSG_STATUS_FIFO_FULL_MASK    (1 << 0) /**< [0] FIFO full */

/** Port captured bus (97Ch) */
#define PMG_PORT_CAP_BUS_WRITE_EN_SHIFT          31          /**< [31] Write enable */
#define PMG_PORT_CAP_BUS_BUS_NUM_MASK            0x000000FF  /**< Bus Number mask */
#define PMG_PORT_CAP_BUS_BUS_NUM_SHIFT           0           /**< [7:0] Bus number */
#define PMG_PORT_CAP_BUS_DEV_NUM_MASK            0x00001F00  /**< Device number mask */
#define PMG_PORT_CAP_BUS_DEV_NUM_SHIFT           8           /**< [12:8] Device number */

/** Inbound address trap AT field (Stn E008h/E018[18:17]) shift, used by AT field or AT mask field */
#define PMG_ADDR_TRAP_INB_AT_FIELD_SHIFT                17
#define PMG_ADDR_TRAP_INB_AT_FIELD_TRANSLATED_MEM       (0x2 << PMG_ADDR_TRAP_INB_AT_FIELD_SHIFT)
#define PMG_ADDR_TRAP_INB_AT_FIELD_DEFAULT_MEM          (0x0 << PMG_ADDR_TRAP_INB_AT_FIELD_SHIFT)

/** Outbound address trap routing field (Stn F008h[18:16]) */
#define PMG_ADDR_TRAP_OUTB_ROUTE_NORMAL          0       /**< Normal routing */
#define PMG_ADDR_TRAP_OUTB_ROUTE_TO_PEER         1       /**< Peer-to-peer */
#define PMG_ADDR_TRAP_OUTB_ROUTE_CSR_FIFO        2       /**< Encapsulate TLP to CSR FIFO */
#define PMG_ADDR_TRAP_OUTB_ROUTE_INTERNAL        3       /**< Internal registers (eg TWC) */
#define PMG_ADDR_TRAP_OUTB_ROUTE_VF_INC          4       /**< Phys VFs in increasing fn order */
#define PMG_ADDR_TRAP_OUTB_ROUTE_VF_DEC          5       /**< Phys VFs in decreasing fn order */
#define PMG_ADDR_TRAP_OUTB_ROUTE_GDMA_INC        6       /**< gDMA VFs in increasing fn order */
#define PMG_ADDR_TRAP_OUTB_ROUTE_GDMA_DEC        7       /**< gMDA VFs in decreasing fn order */

/** MPT -> Host mapping (1F0080h/1F0100) (4 MPTs in 32-bit) */
#define PMG_MPT_TO_HOST_MAP_BITS_PER_MPT         8       /**< Number of bits for each MPT */
#define PMG_MPT_TO_HOST_MAP_PER_MPT_MASK         0xFF    /**< Per-MPT field mask */
#define PMG_MPT_TO_HOST_MAP_HOST_NUM_SHIFT       0       /**< [4:0] Host port number */
#define PMG_MPT_TO_HOST_MAP_HOST_NUM_MASK        0xFF    /**< Host port only mask */
#define PMG_MPT_TO_HOST_MAP_MPT_EN_SHIFT         7       /**< [7] MPT enable */
#define PMG_MPT_TO_HOST_MAP_MPTS_PER_REG         4       /**< 4 MPTs per Register */

/** VS0 Enable Register (360h) */
#define PMG_VS0_UPSTREAM_UPSTREAM_PT_MASK        0xFF    /**< VS0 Upstream Port */
#define PMG_VS0_UPSTREAM_UPSTREAM_PT_SHIFT       0       /**< [7:0] VS0 Upstream Port */

/** Perf Monitor Control (3E0h) */
#define PMG_MONITOR_START                        0x08000000
#define PMG_MONITOR_INFINITE_SAMPLE_ENABLE       0x10000000
#define PMG_MONITOR_RESET                        0x40000000
#define PMG_MONITOR_ENABLE                       0x80000000

/** Perf Monitor InOut Probe RAM Control (3F0h) */
#define PMG_PROBE_RAM_CTL_RAM_BUF_ENABLE         0x00000001
#define PMG_PROBE_RAM_CTL_RAM_RESET              0x00000002
#define PMG_PROBE_RAM_CTL_READ_PTR_RESET         0x00000004
#define PMG_PROBE_RAM_CTL_CAP_EACH_TRIGGER       0x00000020
#define PMG_PROBE_RAM_CTL_NO_COUNT_INCR          0x00000300

/** Perf Monitor Datapath BIST Control (768h) */
#define PMG_DP_BIST_CTL_TIC_ENABLE               0x20000000

/** Perf Monitor Egress Control Status (F30h) */
#define PMG_EGRESS_CTL_STAT_EGRESS_ENABLE        0x00000040

/** Write Credit Threshold (Stn 20h) */
#define PMG_WR_CREDIT_THRESHOLD_EN_SHIFT         8    /**< [8] Write credit enable */

/** WR Piggyback Info (Stn 60h) */
#define PMG_WR_PB_INFO_PORT_ID_SHIFT             0    /**< [7:0]Port ID of link partner */
#define PMG_WR_PB_INFO_PORT_ID_MASK              0xFF /**< Port ID mask */
#define PMG_WR_PB_INFO_SWITCH_ID_LOWER_SHIFT     8    /**< [11:8]Lower 4 bits of switch ID of link partner */
#define PMG_WR_PB_INFO_SWITCH_ID_MASK            0xF  /**< Switch ID nibble mask */
#define PMG_WR_PB_INFO_DOMAIN_ID_MASK            0xFF /**< Domain ID mask */
#define PMG_WR_PB_INFO_1ST_DUPLET_RECVD_SHIFT    12   /**< [12]Indicates 1st duplet received */
#define PMG_WR_PB_INFO_SWITCH_ID_UPPER_SHIFT     16   /**< [19:16]Upper 4 bits of switch ID of link partner */
#define PMG_WR_PB_INFO_DOMAIN_ID_SHIFT           20   /**< [27:20]Domain ID of link partner */
#define PMG_WR_PB_INFO_DOMAIN_ID_MASK            0xFF /**< Domain ID mask */
#define PMG_WR_PB_INFO_2ND_DUPLET_RECVD_SHIFT    28   /**< [28]Indicates 2nd duplet received */


/****************************************************************************************
 * Performance Monitor macros to get base address of specific register for specific port
 ***************************************************************************************/
/** Performance Monitor Control register */
#define PMG_REG_MON_CTRL(port)              ( PMG_GET_PORT_REG_BASE(port) + 0x3E0 )
/** Monitor Read Counters FIFO register */
#define PMG_REG_MON_READ_FIFO(port)         ( PMG_GET_PORT_REG_BASE(port) + 0x3E4 )
/** InOut Probe Ram Control register */
#define PMG_REG_PROBE_RAM_CTRL(port)        ( PMG_GET_PORT_REG_BASE(port) + 0x3F0 )
/** Datapath BIST Control register */
#define PMG_REG_DP_BIST_CTRL(port)          ( PMG_GET_PORT_REG_BASE(port) + PMG_OFF_PORT_DP_BIST_CTRL )
/** Egress Control Status register */
#define PMG_REG_EGRESS_CTRL_STATUS(port)    ( PMG_GET_PORT_REG_BASE(port) + PMG_OFF_PORT_EGRESS_CTRL_STAT )

/** Misc Performance Monitor Counter Defines */
#define PMG_COUNTERS_PER_PORT                          14
#define PMG_FRONT_GROUP_NUM_INGRESS_COUNTERS_PER_PORT  6  /**< Num of Ingress counters per port */
#define PMG_MIDDLE_GROUP_NUM_EGRESS_COUNTERS_PER_PORT  6  /**< Num of Egress counters per port */
#define PMG_NUM_COUNTERS_PER_PORT_PRIOR_DLLP           ( PMG_FRONT_GROUP_NUM_INGRESS_COUNTERS_PER_PORT + \
                                                         PMG_MIDDLE_GROUP_NUM_EGRESS_COUNTERS_PER_PORT )


/*************************************************************************
 * IEEE 24-bit Organizationally Unique Identifier (OUI) IDs
 *  Official list: http://standards-oui.ieee.org/oui/oui.txt
 *
 * The OUI ID identifies a company & is typically part of larger device
 * identifiers, such as 48-bit MAC address for NIC controllers or a PCIe
 * device serial number reported in its PCIe SN capabilty.
 ************************************************************************/
#define PMG_IEEE_OUI_ID_BROADCOM        (U32)0xE03E44   /**< Broadcom: E0-3E-44 */
#define PMG_IEEE_OUI_ID_PLX             (U32)0x000EDF   /**< PLX Tech: 00-0E-DF */
#define PMG_IEEE_OUI_ID_AVAGO_TECH      (U32)0x00176A   /**< Avago Tech: 00-17-6A */
#define PMG_IEEE_OUI_ID_LSI_LOGIC       (U32)0x00805E   /**< LSI Logic: 00-80-5E */



/*************************************************************************
 *
 *  Destination Look up table has been described in detail in section 6.8.5
 *  of the design document. The main thing to note here is the following:
 *  The destination lookup table (DLUT) mechanism is used for routing the
 *  traffic in the scenario when the packet is not yet in the Destination Domain.
 *  Hence they need to be programmed at every station which is in the path that a
 *  TLP can take. This includes the host ports, the DS ports (both local to the
 *  switch and remote DS ports) and the Fabric port(s).

 *  Please note that We have no plans to use the bus lookup table. This is really
 *  for external MCPU usage when all Atlas's connected to one mCPU are all part of
 *  one PCIe domain and therefore routing via fabric ports occurs based on the bus
 *  numbers rather than the domain number. For fabric operation, we will only be
 *  using this as domain look up.
 *
 *  Table 17: DLUT Table for 256 Domains
 *  800h: DLUT_DOMAIN_REG_OFFSET
 *    [3:0]=Choice_0 (ordered choice for source ports 0-3 in this station)
 *    [7:4]=Choice_1 (ordered choice for source ports 4-7 in this station)
 *   [11:8]=Choice_2 (ordered choice for source ports 11-8 in this station)
 *  [15:12]=Choice_3 (ordered choice for source ports 15-12 in this station)
 *  [27:16]=Reserved Fault Vector (1 bit per choice; 0 - no fault ;
 *  1- fault cannout be used for routing)
 *  [31:28]=Reserved
 ************************************************************************/
#define PMG_OFF_STN_DLUT_DOMAIN_REG  (0x0800) // GEP offset 0x800h
#define PMG_OFF_STN_DLUT_BUS_REG     (0x0C00)
#define PMG_OFF_STN_DLUT_CHOICE_REG  (0x1000)

#define PMG_DLUT_CHOICE_REG_DW_COUNT (3)
#define PMG_DLUT_DOMAIN_REG_DW_COUNT (256)    // 256 destination domain available
#define PMG_CHOICE_INDEX_MAX         (12)     // Choice Index can only be 0~11


/** @} */

#endif /** !defined PMG_REG_DEFS_H */
