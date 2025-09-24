/***************************************************************************
 *                                                                         *
 *  (c) 2015-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliInterrupt.h
 *          Title:  'Atlas' Hardware Interrupt Structures
 *     Programmer:  Kevin Mocklin
 *  Creation Date:  February 26, 2015
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/08/24  GH    DCSG01703904: Change type of ISR count and total time to
 *                                UL64 for in IRQ_PERFORMANCE_TRACKING_VAR
 *  06/19/23  SS    DCSG01486514: CSET of DCSG01464487: Update ISR to take
 *                                extra parameter
 *  12/05/22  PT    DCSG01314154: Updated interrupt priorities to align with
 *                                definitions for non-secure firmware.
 *  01/11/22  VP    DCSG01112352: Enable ISR performance tracking by default
 *  12/28/21  SAN   DCSG00987099: Add BSW mode link state change interrupt
 *  10/27/21  VP    DCSG01010639: Remove unused VIC APIs
 *  08/20/20  SR    DCSG00315994: A15 GIC structures and routines included
 *  05/24/19  PU    PEXSW-1203: Add doxygen module description
 *  09/20/17  JM    SCGCQ01453572: Update the VIC interrupt list for Atlas
 *  07/25/17  JM    SCGCQ01204606: Remove obsolete ADC interrupts
 *  05/10/17  DJG   SCGCQ01332193: Restored Ethernet MAC support
 *  04/27/17  JM    SCGCQ01333018: Update GPIO Interrupt for Atlas
 *  08/29/16  BP    SCGCQ01170352: Updated Doxygen for Atlas
 *  08/17/15  BP    SCGCQ00903158: Updated GPIO interrupt sources
 *  04/23/15  KAM   SCGCQ00834208: Changed two interrupts to reserved per Tiger
 *                                 arch spec 1.0 & removed cub interrupts.
 *  02/26/15  KAM   Initial version for Tiger based on Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the 'Atlas' hardware interrupt structures and access
 *  functions.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_INTERRUPT_H
#define _HALI_INTERRUPT_H


/** By default ISR performance tracking is enabled.
 *  To disable comment out the below define.
 *
 *  The compilation and use of the HAL without IRQ_PERFORMANCE_TRACKING defined
 *  is not supported by Broadcom and if this is removed, the OEM has to insure
 *  that the HAL compiles and operates correctly.
 **/
#define IRQ_PERFORMANCE_TRACKING


#define HALI_INTR_NUM_SOURCES       256

/** Following table is for GIC ID */
typedef enum _HALI_INTR_SOURCE
{
    /* GIC 400 Interrupt ID's */
    HALI_INTR_ARM_GIC400_SGI_0              = 0,    /**< Software Generated Interrupt = SGI */
    HALI_INTR_ARM_GIC400_SGI_1              = 1,    /**< SGI */
    HALI_INTR_ARM_GIC400_SGI_2              = 2,    /**< SGI */
    HALI_INTR_ARM_GIC400_SGI_3              = 3,    /**< SGI */
    HALI_INTR_ARM_GIC400_SGI_4              = 4,    /**< SGI */
    HALI_INTR_ARM_GIC400_SGI_5              = 5,    /**< SGI */
    HALI_INTR_ARM_GIC400_SGI_6              = 6,    /**< SGI */
    HALI_INTR_ARM_GIC400_SGI_7              = 7,    /**< SGI */
    HALI_INTR_ARM_GIC400_SGI_8              = 8,    /**< SGI */
    HALI_INTR_ARM_GIC400_SGI_9              = 9,    /**< SGI */
    HALI_INTR_ARM_GIC400_SGI_10             = 10,   /**< SGI */
    HALI_INTR_ARM_GIC400_SGI_11             = 11,   /**< SGI */
    HALI_INTR_ARM_GIC400_SGI_12             = 12,   /**< SGI */
    HALI_INTR_ARM_GIC400_SGI_13             = 13,   /**< SGI */
    HALI_INTR_ARM_GIC400_SGI_14             = 14,   /**< SGI */
    HALI_INTR_ARM_GIC400_SGI_15             = 15,   /**< SGI */
    HALI_INTR_ARM_GIC400_PPI_0              = 16,   /**< PPI Rsvd */
    HALI_INTR_ARM_GIC400_PPI_1              = 17,   /**< PPI Rsvd */
    HALI_INTR_ARM_GIC400_PPI_2              = 18,   /**< PPI Rsvd */
    HALI_INTR_ARM_GIC400_PPI_3              = 19,   /**< PPI Rsvd */
    HALI_INTR_ARM_GIC400_PPI_4              = 20,   /**< PPI Rsvd */
    HALI_INTR_ARM_GIC400_PPI_5              = 21,   /**< PPI Rsvd */
    HALI_INTR_ARM_GIC400_PPI_6              = 22,   /**< PPI Rsvd */
    HALI_INTR_ARM_GIC400_PPI_7              = 23,   /**< PPI Rsvd */
    HALI_INTR_ARM_GIC400_PPI_8              = 24,   /**< PPI Rsvd */
    HALI_INTR_ARM_GIC400_VIRT_MAINT_IRQ     = 25,
    HALI_INTR_ARM_GIC400_HYP_TIMER          = 26,
    HALI_INTR_ARM_GIC400_VIRT_TIMER         = 27,
    HALI_INTR_ARM_GIC400_LEGACY_FIQ         = 28,
    HALI_INTR_ARM_GIC400_SEC_PHY_TIMER      = 29,
    HALI_INTR_ARM_GIC400_NONSEC_PHY_TIMER   = 30,
    HALI_INTR_ARM_GIC400_LEGACY_IRQ         = 31,
    /** Beginning of Shared Peripheral Interrupt (SPI) */
    HALI_INTR_WATCHDOG                      = 32,   /**< CCR Watchdog0 Interrupt[0], Note: Name matches Atlas1 definition */
    HALI_INTR_WATCHDOG_CPU_RST_REQ0         = 33,   /**< CCR Watchdog0 CpuCoreRstReq[0], Note: Edge, Low-High transition */
    HALI_INTR_WATCHDOG_1                    = 34,   /**< CCR Watchdog1 Interrupt[1] */
    HALI_INTR_WATCHDOG_CPU_RST_REQ1         = 35,   /**< CCR Watchdog1 CpuCoreRstReq[1], Note: Edge, Low-High transition */
    HALI_INTR_RESERVED_36                   = 36,   /**< Reserved GIC ID 36 */
    HALI_INTR_IPS_IPC_INT_0                 = 37,   /**< IPS IPC Int 0 */
    HALI_INTR_IPS_IPC_INT_1                 = 38,   /**< IPS IPC Int 1 */
    HALI_INTR_RESERVED_39                   = 39,   /**< Reserved GIC ID 39 */
    HALI_INTR_PSB_HIGH_PRIORITY             = 40,   /**< PSB HighPriorityInt */
    HALI_INTR_PSB_INT_0                     = 41,   /**< PSB DescrQueue0NotEmpty */
    HALI_INTR_PSB_INT_1                     = 42,   /**< PSB Nvme_AdminQueueNotEmpty */
    HALI_INTR_PSB_INT_2                     = 43,   /**< PSB Nvme_AnyOpQueueNotEmpty */
    HALI_INTR_PSB_INT_30                    = 44,   /**< PSB Nvme_EnableChangeIrq, Note: Edge, Active High */
    HALI_INTR_RESERVED_45                   = 45,   /**< Reserved GIC ID 45 */
    HALI_INTR_RESERVED_46                   = 46,   /**< Reserved GIC ID 46 */
    HALI_INTR_BSW_LINK_STATE_CHG            = 47,   /**< In base mode, PCIe port link state change */
    HALI_INTR_PSB_SYS_DMA_DONE_0            = 48,   /**< PSB SysDmaDone0 */
    HALI_INTR_PSB_SYS_DMA_DONE_1            = 49,   /**< PSB SysDmaDone1 */
    HALI_INTR_PSB_SYS_DMA_DONE_2            = 50,   /**< PSB SysDmaDone2 */
    HALI_INTR_PSB_SYS_DMA_DONE_3            = 51,   /**< PSB SysDmaDone3 */
    HALI_INTR_PSB_SYS_DMA_ERR_0             = 52,   /**< PSB SysDmaError0 */
    HALI_INTR_PSB_SYS_DMA_ERR_1             = 53,   /**< PSB SysDmaError1 */
    HALI_INTR_PSB_SYS_DMA_ERR_2             = 54,   /**< PSB SysDmaError2 */
    HALI_INTR_PSB_SYS_DMA_ERR_3             = 55,   /**< PSB SysDmaError3 */
    HALI_INTR_RESERVED_56                   = 56,   /**< Reserved GIC ID 56 */
    HALI_INTR_RESERVED_57                   = 57,   /**< Reserved GIC ID 57 */
    HALI_INTR_IPS_IPC_OR_SPI_0              = 58,   /**< IPS IPC OR SPI[63:32] */
    HALI_INTR_IPS_IPC_OR_SPI_1              = 59,   /**< IPS IPC OR SPI[95:64] */
    HALI_INTR_IPS_IPC_OR_SPI_2              = 60,   /**< IPS IPC OR SPI[127:96] */
    HALI_INTR_IPS_IPC_OR_SPI_3              = 61,   /**< IPS IPC OR SPI[159:128] */
    HALI_INTR_IPS_IPC_OR_SPI_4              = 62,   /**< IPS IPC OR SPI[191:160] */
    HALI_INTR_IPS_IPC_OR_SPI_5              = 63,   /**< IPS IPC OR SPI[223:192] */
    HALI_INTR_PSW0_HIGH                     = 64,   /**< PSW0 Int High */
    HALI_INTR_PSW1_HIGH                     = 65,   /**< PSW1 Int High */
    HALI_INTR_PSW2_HIGH                     = 66,   /**< PSW2 Int High */
    HALI_INTR_PSW3_HIGH                     = 67,   /**< PSW3 Int High */
    HALI_INTR_PSW4_HIGH                     = 68,   /**< PSW4 Int High */
    HALI_INTR_PSW5_HIGH                     = 69,   /**< PSW5 Int High */
    HALI_INTR_PSW6_HIGH                     = 70,   /**< PSW6 Int High */
    HALI_INTR_PSW7_HIGH                     = 71,   /**< PSW7 Int High */
    HALI_INTR_PSW8_HIGH                     = 72,   /**< PSW8 Int High */
    HALI_INTR_RESERVED_73                   = 73,   /**< Reserved GIC ID 73 */
    HALI_INTR_RESERVED_74                   = 74,   /**< Reserved GIC ID 74 */
    HALI_INTR_RESERVED_75                   = 75,   /**< Reserved GIC ID 75 */
    HALI_INTR_RESERVED_76                   = 76,   /**< Reserved GIC ID 76 */
    HALI_INTR_RESERVED_77                   = 77,   /**< Reserved GIC ID 77 */
    HALI_INTR_RESERVED_78                   = 78,   /**< Reserved GIC ID 78 */
    HALI_INTR_RESERVED_79                   = 79,   /**< Reserved GIC ID 79 */
    HALI_INTR_PSW0_LOW                      = 80,   /**< PSW0 Int Low */
    HALI_INTR_PSW1_LOW                      = 81,   /**< PSW1 Int Low */
    HALI_INTR_PSW2_LOW                      = 82,   /**< PSW2 Int Low */
    HALI_INTR_PSW3_LOW                      = 83,   /**< PSW3 Int Low */
    HALI_INTR_PSW4_LOW                      = 84,   /**< PSW4 Int Low */
    HALI_INTR_PSW5_LOW                      = 85,   /**< PSW5 Int Low */
    HALI_INTR_PSW6_LOW                      = 86,   /**< PSW6 Int Low */
    HALI_INTR_PSW7_LOW                      = 87,   /**< PSW7 Int Low */
    HALI_INTR_PSW8_LOW                      = 88,   /**< PSW8 Int Low */
    HALI_INTR_RESERVED_89                   = 89,   /**< Reserved GIC ID 89 */
    HALI_INTR_RESERVED_90                   = 90,   /**< Reserved GIC ID 90 */
    HALI_INTR_RESERVED_91                   = 91,   /**< Reserved GIC ID 91 */
    HALI_INTR_RESERVED_92                   = 92,   /**< Reserved GIC ID 92 */
    HALI_INTR_RESERVED_93                   = 93,   /**< Reserved GIC ID 93 */
    HALI_INTR_RESERVED_94                   = 94,   /**< Reserved GIC ID 94 */
    HALI_INTR_RESERVED_95                   = 95,   /**< Reserved GIC ID 95 */
    HALI_INTR_ETHERNET                      = 96,   /**< Ethernet, Note: Name matches Atlas1 definition */
    HALI_INTR_WAKE_ON_LAN                   = 97,   /**< Wake on LAN Interrupt, Note: Name matches Atlas1 definition */
    HALI_INTR_RESERVED_98                   = 98,   /**< Reserved GIC ID 98 */
    HALI_INTR_RESERVED_99                   = 99,   /**< Reserved GIC ID 99 */
    HALI_INTR_RESERVED_100                  = 100,  /**< Reserved GIC ID 100 */
    HALI_INTR_RESERVED_101                  = 101,  /**< Reserved GIC ID 101 */
    HALI_INTR_RESERVED_102                  = 102,  /**< Reserved GIC ID 102 */
    HALI_INTR_RESERVED_103                  = 103,  /**< Reserved GIC ID 103 */
    HALI_INTR_RESERVED_104                  = 104,  /**< Reserved GIC ID 104 */
    HALI_INTR_RESERVED_105                  = 105,  /**< Reserved GIC ID 105 */
    HALI_INTR_RESERVED_106                  = 106,  /**< Reserved GIC ID 106 */
    HALI_INTR_RESERVED_107                  = 107,  /**< Reserved GIC ID 107 */
    HALI_INTR_RESERVED_108                  = 108,  /**< Reserved GIC ID 108 */
    HALI_INTR_RESERVED_109                  = 109,  /**< Reserved GIC ID 109 */
    HALI_INTR_RESERVED_110                  = 110,  /**< Reserved GIC ID 110 */
    HALI_INTR_RESERVED_111                  = 111,  /**< Reserved GIC ID 111 */
    HALI_INTR_RESERVED_112                  = 112,  /**< Reserved GIC ID 112 */
    HALI_INTR_RESERVED_113                  = 113,  /**< Reserved GIC ID 113 */
    HALI_INTR_RESERVED_114                  = 114,  /**< Reserved GIC ID 114 */
    HALI_INTR_PBAM_SPI                      = 115,  /**< Peripheral bus subsystem SPI0, Note: Name matches Atlas1 definition */
    HALI_INTR_PBAM_SPI_1                    = 116,  /**< Peripheral bus subsystem SPI1 */
    HALI_INTR_RESERVED_117                  = 117,  /**< Reserved GIC ID 117 */
    HALI_INTR_CCR                           = 118,  /**< Clock, Config, Reset (CCR), Note: Name matches Atlas1 definition */
    HALI_INTR_RESERVED_119                  = 119,  /**< Reserved GIC ID 119 */
    HALI_INTR_RESERVED_120                  = 120,  /**< Reserved GIC ID 120 */
    HALI_INTR_RESERVED_121                  = 121,  /**< Reserved GIC ID 121 */
    HALI_INTR_RESERVED_122                  = 122,  /**< Reserved GIC ID 122 */
    HALI_INTR_PSB_MED_PRIORITY              = 123,  /**< PSB MedPriorityInt, Note: Name matches Atlas1 definition */
    HALI_INTR_PSB_LOW_PRIORITY              = 124,  /**< PSB LowPriorityInt, Note: Name matches Atlas1 definition */
    HALI_INTR_RESERVED_125                  = 125,  /**< Reserved GIC ID 125 */
    HALI_INTR_RESERVED_126                  = 126,  /**< Reserved GIC ID 126 */
    HALI_INTR_RESERVED_127                  = 127,  /**< Reserved GIC ID 127 */
    HALI_INTR_RESERVED_128                  = 128,  /**< Reserved GIC ID 128 */
    HALI_INTR_RESERVED_129                  = 129,  /**< Reserved GIC ID 129 */
    HALI_INTR_RESERVED_130                  = 130,  /**< Reserved GIC ID 130 */
    HALI_INTR_RESERVED_131                  = 131,  /**< Reserved GIC ID 131 */
    HALI_INTR_PBAM                          = 132,  /**< Peripheral bus Subsystem, Note: Name matches Atlas1 definition */
    HALI_INTR_RESERVED_133                  = 133,  /**< Reserved GIC ID 133 */
    HALI_INTR_RESERVED_134                  = 134,  /**< Reserved GIC ID 134 */
    HALI_INTR_PBAM_GPIO                     = 135,  /**< PBAM GPIO ExtInt_A, Note: Name matches Atlas1 definition */
    HALI_INTR_RESERVED_136                  = 136,  /**< Reserved GIC ID 136 */
    HALI_INTR_TIMER_1                       = 137,  /**< PBAM GPTTP 1, Note: Name matches Atlas1 definition */
    HALI_INTR_TIMER_2                       = 138,  /**< PBAM GPTTP 2, Note: Name matches Atlas1 definition */
    HALI_INTR_TIMER_3                       = 139,  /**< PBAM GPTTP 3, Note: Name matches Atlas1 definition */
    HALI_INTR_TIMER_4                       = 140,  /**< PBAM GPTTP 4, Note: Name matches Atlas1 definition */
    HALI_INTR_TIMER_5                       = 141,  /**< PBAM GPTTP 5, Note: Name matches Atlas1 definition */
    HALI_INTR_TIMER_6                       = 142,  /**< PBAM GPTTP 6, Note: Name matches Atlas1 definition */
    HALI_INTR_I2C_0                         = 143,  /**< I2C[0], Note: Name matches Atlas1 definition */
    HALI_INTR_I2C_1                         = 144,  /**< I2C[1], Note: Name matches Atlas1 definition */
    HALI_INTR_I2C_2                         = 145,  /**< I2C[2], Note: Name matches Atlas1 definition */
    HALI_INTR_I2C_3                         = 146,  /**< I2C[3], Note: Name matches Atlas1 definition */
    HALI_INTR_I2C_4                         = 147,  /**< I2C[4], Note: Name matches Atlas1 definition */
    HALI_INTR_I2C_5                         = 148,  /**< I2C[5], Note: Name matches Atlas1 definition */
    HALI_INTR_I2C_6                         = 149,  /**< I2C[6], Note: Name matches Atlas1 definition */
    HALI_INTR_I2C_7                         = 150,  /**< I2C[7], Note: Name matches Atlas1 definition */
    HALI_INTR_RESERVED_151                  = 151,  /**< Reserved GIC ID 151 */
    HALI_INTR_RESERVED_152                  = 152,  /**< Reserved GIC ID 152 */
    HALI_INTR_RESERVED_153                  = 153,  /**< Reserved GIC ID 153 */
    HALI_INTR_RESERVED_154                  = 154,  /**< Reserved GIC ID 154 */
    HALI_INTR_RESERVED_155                  = 155,  /**< Reserved GIC ID 155 */
    HALI_INTR_RESERVED_156                  = 156,  /**< Reserved GIC ID 156 */
    HALI_INTR_PBAM_UART                     = 157,  /**< PBAM UART, Note: Name matches Atlas1 definition */
    HALI_INTR_OCM                           = 158,  /**< OCM0 Int, Note: Name matches Atlas1 definition */
    HALI_INTR_OCM_1                         = 159,  /**< OCM1 Int */
    HALI_INTR_RESERVED_160                  = 160,  /**< Reserved GIC ID 160 */
    HALI_INTR_RESERVED_161                  = 161,  /**< Reserved GIC ID 161 */
    HALI_INTR_RESERVED_162                  = 162,  /**< Reserved GIC ID 162 */
    HALI_INTR_RESERVED_163                  = 163,  /**< Reserved GIC ID 163 */
    HALI_INTR_RESERVED_164                  = 164,  /**< Reserved GIC ID 164 */
    HALI_INTR_RESERVED_165                  = 165,  /**< Reserved GIC ID 165 */
    HALI_INTR_RESERVED_166                  = 166,  /**< Reserved GIC ID 166 */
    HALI_INTR_RESERVED_167                  = 167,  /**< Reserved GIC ID 167 */
    HALI_INTR_RESERVED_168                  = 168,  /**< Reserved GIC ID 168 */
    HALI_INTR_IPS_AXI_ERR                   = 169,  /**< nAXIERR IRQ */
    HALI_INTR_IPS_INT_ERR                   = 170,  /**< nINTERR IRQ */
    HALI_INTR_IPS_COMM_RX_0                 = 171,  /**< COMMRX0 */
    HALI_INTR_IPS_COMM_RX_1                 = 172,  /**< COMMRX1 */
    HALI_INTR_IPS_COMM_TX_0                 = 173,  /**< COMMTX0 */
    HALI_INTR_IPS_COMM_TX_1                 = 174,  /**< COMMTX1 */
    HALI_INTR_IPS_CTI_0                     = 175,  /**< nCTIIRQ0 */
    HALI_INTR_IPS_CTI_1                     = 176,  /**< nCTIIRQ1 */
    HALI_INTR_IPS_PMU_0                     = 177,  /**< nPMUIRQ0 */
    HALI_INTR_IPS_PMU_1                     = 178,  /**< nPMUIRQ1 */
    HALI_INTR_RESERVED_179                  = 179,  /**< Reserved GIC ID 179 */
    HALI_INTR_RESERVED_180                  = 180,  /**< Reserved GIC ID 180 */
    HALI_INTR_IPS_IPC_INT_2                 = 181,  /**< IPC Int2 */
    HALI_INTR_IPS_IPC_INT_3                 = 182,  /**< IPC Int3 */
    HALI_INTR_IPS_IPC_INT_4                 = 183,  /**< IPC Int4 */
    HALI_INTR_IBR_ERR                       = 184,  /**< ErrorInt Secure Boot ROM Int */
    HALI_INTR_RESERVED_185                  = 185,  /**< Reserved GIC ID 185 */
    HALI_INTR_RESERVED_186                  = 186,  /**< Reserved GIC ID 186 */
    HALI_INTR_RESERVED_187                  = 187,  /**< Reserved GIC ID 187 */
    HALI_INTR_RESERVED_188                  = 188,  /**< Reserved GIC ID 188 */
    HALI_INTR_RESERVED_189                  = 189,  /**< Reserved GIC ID 188 */
    HALI_INTR_RESERVED_190                  = 190,  /**< Reserved GIC ID 190 */
    HALI_INTR_RESERVED_191                  = 191,  /**< Reserved GIC ID 191 */
    HALI_INTR_RESERVED_192                  = 192,  /**< Reserved GIC ID 192 */
    HALI_INTR_RESERVED_193                  = 193,  /**< Reserved GIC ID 193 */
    HALI_INTR_RESERVED_194                  = 194,  /**< Reserved GIC ID 194 */
    HALI_INTR_RESERVED_195                  = 195,  /**< Reserved GIC ID 195 */
    HALI_INTR_RESERVED_196                  = 196,  /**< Reserved GIC ID 196 */
    HALI_INTR_RESERVED_197                  = 197,  /**< Reserved GIC ID 197 */
    HALI_INTR_RESERVED_198                  = 198,  /**< Reserved GIC ID 198 */
    HALI_INTR_RESERVED_199                  = 199,  /**< Reserved GIC ID 199 */
    HALI_INTR_IPS_DBGR_REQ_0                = 200,  /**< DBGRSTREQ0, Note: Edge, Low-High transition */
    HALI_INTR_IPS_DBGR_REQ_1                = 201,  /**< DBGRSTREQ1, Note: Edge, Low-High transition */
    HALI_INTR_RESERVED_202                  = 202,  /**< Reserved GIC ID 202 */
    HALI_INTR_RESERVED_203                  = 203,  /**< Reserved GIC ID 203 */
    HALI_INTR_RESERVED_204                  = 204,  /**< Reserved GIC ID 204 */
    HALI_INTR_RESERVED_205                  = 205,  /**< Reserved GIC ID 205 */
    HALI_INTR_RESERVED_206                  = 206,  /**< Reserved GIC ID 206 */
    HALI_INTR_RESERVED_207                  = 207,  /**< Reserved GIC ID 207 */
    HALI_INTR_RESERVED_208                  = 208,  /**< Reserved GIC ID 208 */
    HALI_INTR_RESERVED_209                  = 209,  /**< Reserved GIC ID 209 */
    HALI_INTR_RESERVED_210                  = 210,  /**< Reserved GIC ID 210 */
    HALI_INTR_RESERVED_211                  = 211,  /**< Reserved GIC ID 211 */
    HALI_INTR_RESERVED_212                  = 212,  /**< Reserved GIC ID 212 */
    HALI_INTR_RESERVED_213                  = 213,  /**< Reserved GIC ID 213 */
    HALI_INTR_RESERVED_214                  = 214,  /**< Reserved GIC ID 214 */
    HALI_INTR_RESERVED_215                  = 215,  /**< Reserved GIC ID 215 */
    HALI_INTR_RESERVED_216                  = 216,  /**< Reserved GIC ID 216 */
    HALI_INTR_RESERVED_217                  = 217,  /**< Reserved GIC ID 217 */
    HALI_INTR_RESERVED_218                  = 218,  /**< Reserved GIC ID 218 */
    HALI_INTR_RESERVED_219                  = 219,  /**< Reserved GIC ID 219 */
    HALI_INTR_RESERVED_220                  = 220,  /**< Reserved GIC ID 220 */
    HALI_INTR_RESERVED_221                  = 221,  /**< Reserved GIC ID 221 */
    HALI_INTR_RESERVED_222                  = 222,  /**< Reserved GIC ID 222 */
    HALI_INTR_RESERVED_223                  = 223,  /**< Reserved GIC ID 223 */
    HALI_INTR_CTL_AVECTLDEV2                = 224,  /**< INT_APX2APB */
    HALI_INTR_GICSYNC                       = 225,  /**< INT_APX2APB */
    HALI_INTR_ALL_ALADIN_CAPTURE            = 226,  /**< Aladin Capture Interrupt, Note: Name matches Atlas1 definition */
    HALI_INTR_RESERVED_227                  = 227,  /**< Reserved GIC ID 227 */
    HALI_INTR_RESERVED_228                  = 228,  /**< Reserved GIC ID 228 */
    HALI_INTR_RESERVED_229                  = 229,  /**< Reserved GIC ID 229 */
    HALI_INTR_RESERVED_230                  = 230,  /**< Reserved GIC ID 230 */
    HALI_INTR_RESERVED_231                  = 231,  /**< Reserved GIC ID 231 */
    HALI_INTR_RESERVED_232                  = 232,  /**< Reserved GIC ID 232 */
    HALI_INTR_RESERVED_233                  = 233,  /**< Reserved GIC ID 233 */
    HALI_INTR_RESERVED_234                  = 234,  /**< Reserved GIC ID 234 */
    HALI_INTR_RESERVED_235                  = 235,  /**< Reserved GIC ID 235 */
    HALI_INTR_RESERVED_236                  = 236,  /**< Reserved GIC ID 236 */
    HALI_INTR_RESERVED_237                  = 237,  /**< Reserved GIC ID 237 */
    HALI_INTR_RESERVED_238                  = 238,  /**< Reserved GIC ID 238 */
    HALI_INTR_RESERVED_239                  = 239,  /**< Reserved GIC ID 239 */
    HALI_INTR_RESERVED_240                  = 240,  /**< Reserved GIC ID 240 */
    HALI_INTR_RESERVED_241                  = 241,  /**< Reserved GIC ID 241 */
    HALI_INTR_RESERVED_242                  = 242,  /**< Reserved GIC ID 242 */
    HALI_INTR_RESERVED_243                  = 243,  /**< Reserved GIC ID 243 */
    HALI_INTR_RESERVED_244                  = 244,  /**< Reserved GIC ID 244 */
    HALI_INTR_RESERVED_245                  = 245,  /**< Reserved GIC ID 245 */
    HALI_INTR_RESERVED_246                  = 246,  /**< Reserved GIC ID 246 */
    HALI_INTR_RESERVED_247                  = 247,  /**< Reserved GIC ID 247 */
    HALI_INTR_RESERVED_248                  = 248,  /**< Reserved GIC ID 248 */
    HALI_INTR_RESERVED_249                  = 249,  /**< Reserved GIC ID 249 */
    HALI_INTR_RESERVED_250                  = 250,  /**< Reserved GIC ID 250 */
    HALI_INTR_RESERVED_251                  = 251,  /**< Reserved GIC ID 251 */
    HALI_INTR_RESERVED_252                  = 252,  /**< Reserved GIC ID 252 */
    HALI_INTR_RESERVED_253                  = 253,  /**< Reserved GIC ID 253 */
    HALI_INTR_RESERVED_254                  = 254,  /**< Reserved GIC ID 254 */
    HALI_INTR_RESERVED_255                  = 255,  /**< Reserved GIC ID 255 */
    HALI_INTR_INVALID_SOURCE      = HALI_INTR_NUM_SOURCES    /**< Invalid interrupt source */
} HALI_INTR_SOURCE;


/** Prototype for interrupt service routine */
typedef HALI_INTR_SOURCE (* PTR_HALI_ISR_FN)( HALI_INTR_SOURCE, VOID * );


/** Interrupt priorities */
/** @note: For a non-secure update to GICD_IPRIORITYRn, the value updated
 *  is right shifted by 1 and then orred with 0x80 before updating to
 *  distributor.
 *  value_distributor = (value_user >> 1) | 0x80
 *  Atlas supports bits 7:3 of the GICD_IPRIORITYRn i.e. maximum secure
 *  priority value of 0xF8 for secure and 0xF0 for non-secure.
 *  The priority values are defined for non-secure mode but are applicable
 *  as such to secure mode as well.
 *
 */
typedef enum _HALI_INTR_PRIORITY
{
    HALI_INTR_PRIORITY_0  = 0x00,      /**< Priority 0 - Highest priority */
    HALI_INTR_PRIORITY_1  = 0x10,      /**< Priority 1 */
    HALI_INTR_PRIORITY_2  = 0x20,      /**< Priority 2 */
    HALI_INTR_PRIORITY_3  = 0x30,      /**< Priority 3 */
    HALI_INTR_PRIORITY_4  = 0x40,      /**< Priority 4 */
    HALI_INTR_PRIORITY_5  = 0x50,      /**< Priority 5 */
    HALI_INTR_PRIORITY_6  = 0x60,      /**< Priority 6 */
    HALI_INTR_PRIORITY_7  = 0x70,      /**< Priority 7 */
    HALI_INTR_PRIORITY_8  = 0x80,      /**< Priority 8 */
    HALI_INTR_PRIORITY_9  = 0x90,      /**< Priority 9 */
    HALI_INTR_PRIORITY_10 = 0xA0,      /**< Priority 10 */
    HALI_INTR_PRIORITY_11 = 0xB0,      /**< Priority 11 */
    HALI_INTR_PRIORITY_12 = 0xC0,      /**< Priority 12 */
    HALI_INTR_PRIORITY_13 = 0xD0,      /**< Priority 13 */
    HALI_INTR_PRIORITY_14 = 0xE0,      /**< Priority 14 */
    HALI_INTR_PRIORITY_15 = 0xF0,      /**< Priority 15 - Lowest priority */
    /** Assigned priority levels */
    HALI_INTR_PRIORITY_DEFAULT        = HALI_INTR_PRIORITY_11, /**< Default priority */
    HALI_INTR_PRIORITY_LOWEST         = HALI_INTR_PRIORITY_14, /**< Low priority */
    HALI_INTR_PRIORITY_MEDIUM         = HALI_INTR_PRIORITY_8,  /**< Medium priority */
    HALI_INTR_PRIORITY_HIGHEST        = HALI_INTR_PRIORITY_4,  /**< High priority */
    HALI_INTR_PRIORITY_HIGH_1         = HALI_INTR_PRIORITY_1,  /**< Highest + 1 priority */
    HALI_INTR_PRIORITY_CRITICAL       = HALI_INTR_PRIORITY_0,  /**< Critical priority */
    HALI_INTR_PRIORITY_INVALID_SOURCE = 0xFF /**< Used as return value if bad input */
} HALI_INTR_PRIORITY;


/** Status of an interrupt source (asserted/deasserted) */
typedef enum _HALI_INTR_STATUS
{
    HALI_INTR_STATUS_DEASSERTED     = 0,    /**< Interrupt source is not asserted */
    HALI_INTR_STATUS_ASSERTED       = 1,    /**< Interrupt source is asserted */
    HALI_INTR_STATUS_INVALID_SOURCE = 99    /**< Invalid interrupt source supplied */
} HALI_INTR_STATUS;


/** State of an interrupt source (enabled/disabled) */
typedef enum _HALI_INTR_STATE
{
    HALI_INTR_STATE_DISABLED       = 0,     /**< Interrupt source is disabled */
    HALI_INTR_STATE_ENABLED        = 1,     /**< Interrupt source is enabled */
    HALI_INTR_STATE_INVALID_SOURCE = 99     /**< Invalid interrupt source supplied */
} HALI_INTR_STATE;


/** Return statuses for haliinterrupt related functions */
typedef enum _HALI_INTR_RETURN_STATUS
{
    HALI_INTR_RETURN_STATUS_SUCCESS = 0,    /**< Success */
    HALI_INTR_RETURN_STATUS_FAILURE = 1     /**< Failure */
} HALI_INTR_RETURN_STATUS;


/** Interrupt configuration */
typedef struct _HALI_INTERRUPT_CONFIG
{
    PTR_HALI_ISR_FN     PtrIrqHandler;
    HALI_INTR_SOURCE    Vector;
    U8                  Priority;
    U16                 Flags;
} HALI_INTERRUPT_CONFIG, *PTR_HALI_INTERRUPT_CONFIG;


/** Define the Timing structure for data that we are tracking */
typedef struct _IRQ_PERFORMANCE_TRACKING_VAR
{
    U16     MinTime;     /**< The least amount of time in usecs a given ISR has executed */
    U16     MaxTime;     /**< The most amount of time in usecs a given ISR has executed */
    UL64    TotalTime;   /**< The total time in usecs a given ISR has executed across all invocations */
    UL64    Count;       /**< The number of times a given ISR has executed */
    char    IrqName[32]; /**< A string identifying a given IRQ/ISR */
} IRQ_PERFORMANCE_TRACKING_VAR, *PTR_IRQ_PERFORMANCE_TRACKING_VAR;
   

/** ISR performance tracking statistics table */
#ifdef IRQ_PERFORMANCE_TRACKING
extern IRQ_PERFORMANCE_TRACKING_VAR gIsrPerformanceTiming[HALI_INTR_NUM_SOURCES];

#endif  //IRQ_PERFORMANCE_TRACKING

 
/**
 * @Name:   haliInterruptGetEnable()
 *
 * @Description: Indicate whether the specified interrupt source is
 *               enabled or disabled.
 *
 * @param  InterruptSource - The interrupt source for which the state
 *                           should be retrieved..
 *
 * @return  #HALI_INTR_STATE - enabled, disabled or invalid input.
 *
 *****************************************************************************/
HALI_INTR_STATE haliInterruptGetEnable( HALI_INTR_SOURCE InterruptSource );


/**
 * @Name:   haliInterruptSetEnable()
 *
 * @Description: Enable the specified interrupt source.
 *
 * @param  InterruptSource - The interrupt source to enable.
 *
 * @return  #HALI_INTR_RETURN_STATUS - Success or failure.
 *
 *****************************************************************************/
HALI_INTR_RETURN_STATUS haliInterruptSetEnable( HALI_INTR_SOURCE InterruptSource );


/**
 * @Name:   haliInterruptClearEnable()
 *
 * @Description: Disable the specified interrupt source.
 *
 * @param InterruptSource - The interrupt source to disable (clear).
 *
 * @return  #HALI_INTR_RETURN_STATUS - Success or failure.
 *
 *****************************************************************************/
HALI_INTR_RETURN_STATUS haliInterruptClearEnable( HALI_INTR_SOURCE InterruptSource );


/**
 *  @Name:     haliInterruptRegisterISR()
 *
 *  @Description:  Register an interrupt service routine and interrupt
 *                 priority for a given interrupt source and optionally
 *                 enable the interrupt.
 *
 *  @param  InterruptSource - The interrupt source to register an ISR for.
 *  @param  PtrISR - A pointer to the ISR to execute
 *                 when an interrupt occurs.
 *  @param  InterruptPriority - The priority level to set for this interrupt
 *                 source.  Generally this will be #HALI_INTR_PRIORITY_DEFAULT.
 *  @param  EnableInterrupt - If set to #TRUE then the interrupt will be
 *                 immediately enabled in the VICINTENABLE register of the
 *                 interrupt controller.  Otherwise it will be necessary to
 *                 call the haliInterruptSetEnable() function when it is
 *                 desired that interrupts for this source be enabled.
 *
 *  @return  #HALI_INTR_RETURN_STATUS - Success or failure.
 *
 *****************************************************************************/
HALI_INTR_RETURN_STATUS haliInterruptRegisterISR( HALI_INTR_SOURCE InterruptSource,
                                                  PTR_HALI_ISR_FN PtrISR,
                                                  HALI_INTR_PRIORITY InterruptPriority,
                                                  BOOL EnableInterrupt );


/**
 *  @Name:     haliInterruptUnRegisterISR()
 *
 *  @Description:  Disable the provided interrupt source, restore its
 *                 priority to the default, and remove the association
 *                 between the interrupt source and any interrupt
 *                 service routine.
 *
 *  @param  InterruptSource - The interrupt source to unregister an ISR for.
 *
 *  @return  #HALI_INTR_RETURN_STATUS - Success or failure.
 *
 *****************************************************************************/
HALI_INTR_RETURN_STATUS haliInterruptUnRegisterISR( HALI_INTR_SOURCE InterruptSource );


/**
 *  @Name:     haliInterruptSetPriority()
 *
 *  @Description:  Set the interrupt priority for a given interrupt source.
 *
 *  @param  InterruptSource - The interrupt source whose priority will be set.
 *  @param  InterruptPriority - The priority level to set this interrupt source.
 *
 *  @return  #HALI_INTR_RETURN_STATUS - Success or failure.
 *
 *****************************************************************************/
HALI_INTR_RETURN_STATUS haliInterruptSetPriority( HALI_INTR_SOURCE InterruptSource,
                                                  HALI_INTR_PRIORITY InterruptPriority );


/**
 *  @Name:     haliInterruptGetPriority()
 *
 *  @Description:  Return the interrupt priority for a given interrupt source.
 *
 *  @param  InterruptSource - The interrupt source whose priority to return.
 *
 *  @return  #HALI_INTR_PRIORITY - The current priority of the interrupt source.
 *
 *****************************************************************************/
HALI_INTR_PRIORITY haliInterruptGetPriority( HALI_INTR_SOURCE InterruptSource );


/**
 *  @Name:     haliInterruptSetIrq()
 *
 *  @Description:  Set the specified interrupt source as an IRQ interrupt.
 *
 *  @param  InterruptSource - The interrupt source to make an IRQ interrupt.
 *
 *  @return  #HALI_INTR_RETURN_STATUS - Success or failure.
 *
 *  @note  IRQ sources can be configured as either IRQ or FIQ interrupts.
 *         This function will disable the specified interrupt source and then
 *         change it to be a IRQ interrupt.  When this function returns, the
 *         interrupt source will be disabled.  See haliInterruptSetFiq() to
 *         configure an interrupt source as a FIQ interrupt.
 *
 *****************************************************************************/
HALI_INTR_RETURN_STATUS haliInterruptSetIrq( HALI_INTR_SOURCE InterruptSource );


/**
 *  @Name:     haliInterruptSetFiq()
 *
 *  @Description:  Set the specified interrupt source as a FIQ interrupt.
 *
 *  @param  InterruptSource - The interrupt source to make a FIQ interrupt.
 *
 *  @return  #HALI_INTR_RETURN_STATUS - Success or failure.
 *
 *  @note  IRQ sources can be configured as either IRQ or FIQ interrupts.
 *         This function will disable the specified interrupt source and then
 *         change it to be a FIQ interrupt.  When this function returns, the
 *         interrupt source will be disabled.  See haliInterruptSetIrq() to
 *         configure an interrupt source as an IRQ interrupt.
 *
 *****************************************************************************/
HALI_INTR_RETURN_STATUS haliInterruptSetFiq( HALI_INTR_SOURCE InterruptSource );


#endif  // #ifndef _HALI_INTERRUPT_H
