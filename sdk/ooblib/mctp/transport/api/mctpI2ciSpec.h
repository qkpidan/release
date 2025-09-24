/**
 * @file mctpI2ciSpec.h
 *
 * @brief Interface definitions that are in SMBus/I2C Transport Binding Specification
 *
 * @details This file contains various definitions used in all SMBus/I2C Transport Binding Layer.
 *          These definitions are used to described data structures,
 *          enumerations that are defined in SMBus/I2C Transport Binding Specification.
 *
 * @copyright Copyright 2019-2023 Broadcom. Broadcom Confidential, all rights
 *            reserved.
 */

#ifndef _MCTP_I2C_SPEC_H
#define _MCTP_I2C_SPEC_H

#pragma pack(1)

/*******************************************************************************
 * Header files                                                                *
 *******************************************************************************
 */

/*******************************************************************************
 * Global defines referenced by other files                                    *
 *******************************************************************************
 */
#define MCTP_I2C_PHY_MEDIUM_HDR_CMDCODE          (0x0F)  /**< Command Code: SMBus Command Code */
                                                         /**< All MCTP over SMBus messages use a command code of 0x0F */
#define MCTP_I2C_PHY_MEDIUM_HDR_DSTADDRRW        (0x00)  /**< SMBus R/W# bit: Shall be set to 0b as all MCTP messages use */
                                                         /**< SMBus write transactions. */
#define MCTP_I2C_PHY_MEDIUM_HDR_SRCADDRRW        (0x01)  /**< Distinguish between MCTP and IPMI.*/
                                                         /**< The value enables MCTP to be differentiated from */
                                                         /**< IPMI over SMBus and IPMB (IPMI over I2C) protocols */
#define MCTP_I2C_MAX_XFER_LEN_IN_BYTES           (260)   /**< MCTP I2C Packet transaction limits the size up to */
                                                         /**< 260 Bytes */
#define MCTP_I2C_MAX_NACK_RETRY_COUNT            (0x08)  /**< Number of times a non-bridge endpoint shall */
                                                         /**< retry sending an MCTP packet upon receiving a NACK*/
#define MCTP_I2C_MAX_ARB_RETRY_COUNT             (0x08)  /**< Number of times a non-bridge endpoint shall */
                                                         /**< retry sending an MCTP packet upon receiving a ARB Failed */
#define MCTP_I2C_MAX_TIMEOUT_RETRY_COUNT         (0x08)  /**< Number of times a non-bridge endpoint shall*/
                                                         /**< retry sending an MCTP packet upon receiving a Timeout */
#define MCTP_I2C_MAX_CLK_STRETCH_TMO_US          (250)   /**< MCTP devices that are receiving MCTP packets */
                                                         /**< shall not clock stretch the overall packet more */
                                                         /**< than the specified amount. */
#define MCTP_I2C_MAX_XFER_BYTE_TMO_US            (250)   /**< Packet transaction originator duration */
#define MCTP_I2C_MAX_BUS_STUCK_REC_TMO_IN_SEC    (2)     /**< Max Time for Bus stuck recovery */

/* Window of time within which a device that is waiting to detect a FAIR_IDLE condition shall not detect a bus busy condition. */
#define MCTP_I2C_IDLE_WINDOW_IN_US_SPEED_100KHZ  (30)    /**< FAIR_IDLE condition detection time In Us */
#define MCTP_I2C_IDLE_WINDOW_IN_US_SPEED_400KHZ  (5)     /**< FAIR_IDLE condition detection time In Us */
#define MCTP_I2C_IDLE_WINDOW_IN_US_SPEED_1000KHZ (3)     /**< FAIR_IDLE condition detection time In Us */

/* Device that detects FAIR_IDLE condition shall wait this delay before attempting to generate START. */
#define MCTP_I2C_IDLE_DELAY_IN_US_SPEED_100KHZ   (31)    /**< Delay time after the FAIR_IDLE time in Us */
#define MCTP_I2C_IDLE_DELAY_IN_US_SPEED_400KHZ   (16)    /**< Delay time after the FAIR_IDLE time in Us */
#define MCTP_I2C_IDLE_DELAY_IN_US_SPEED_1000KHZ  (3)     /**< Delay time after the FAIR_IDLE time in Us */

#define MCTP_I2C_SIZE_OF_PEC_BYTE                (1)    /**< PEC Byte Size */

 /*******************************************************************************
 * Global typedefs referenced by other files                                   *
 *******************************************************************************
 */

/**
 * @brief MCTP I2C Specific HDR Payload
 *
 * Note: DestSlaveAddress is not part of payload in the MCTP Pakcet.
 * This and following structures are only Byte aligned and not Word aligned.
 *
 */
typedef struct _MCTP_I2C_PHY_MEDIUM_HDR_PAYLOAD
{
    union
    {
        struct
        {
#ifndef IS_BIG_ENDIAN
            MCTP_U8  CmdCode    : 8;    /**< Always 0x0F for MCTP over SMBus */
            MCTP_U8  ByteCount  : 8;    /**< Bytes in this packet following ByteCount, but not including the PEC */
            MCTP_U8  SrcAddrRW  : 1;    /**< Set 1 to separate from IPMI/IPMB */
            MCTP_U8  SrcAddr    : 7;    /**< I2C slave address of BMC */
#else
            MCTP_U8  SrcAddr    : 7;    /**< I2C slave address of BMC */
            MCTP_U8  SrcAddrRW  : 1;    /**< Set to 1 to separate from IPMI/IPMB */
            MCTP_U8  ByteCount  : 8;    /**< Bytes in this packet following ByteCount, but not including the PEC */
            MCTP_U8  CmdCode    : 8;    /**< Always 0x0F for MCTP over SMBus */
#endif
        } Bits;
        MCTP_U8 Byte[3];
    } u;                    /**< I2C Physical Medium Header */
} MCTP_I2C_PHY_MEDIUM_HDR_PAYLOAD, *PTR_MCTP_I2C_PHY_MEDIUM_HDR_PAYLOAD;

/**
 * @brief MCTP I2C Specific Header
 *
 * Note: This and following structures are only Byte aligned and not Word aligned.
 *
 */
typedef struct _MCTP_I2C_PHY_MEDIUM_HDR
{
    union
    {
        struct
        {
#ifndef IS_BIG_ENDIAN
            MCTP_U8                    DstAddrRW  : 1;    /**< Always set to 0, MCTP always issues writes */
                                                          /**< Depending on the I2C hardware, the first byte may be */
                                                          /**< generated by the hardware. */
            MCTP_U8                    DstAddr    : 7;    /**< I2C slave address (controller address) writes in both direction */
            MCTP_I2C_PHY_MEDIUM_HDR_PAYLOAD I2cPhyMedHdrPayLoad; /**< I2C Physical Medium PayLoad */
#else
            MCTP_I2C_PHY_MEDIUM_HDR_PAYLOAD I2cPhyMedHdrPayLoad; /**< I2C Physical Medium Payload */
            MCTP_U8                    DstAddr    : 7;    /**< I2C slave address (controller address) writes in both direction */
            MCTP_U8                    DstAddrRW  : 1;    /**< Always set to 0, MCTP always issues write */
                                                          /**< Depending on the I2C hardware, the first byte may be */
                                                          /**< generated by the hardware. */
#endif
        } Bits;
        MCTP_U8 Byte[4];
    } u;                    /**< I2C Physical Medium Header */
} MCTP_I2C_PHY_MEDIUM_HDR, *PTR_MCTP_I2C_PHY_MEDIUM_HDR;

#pragma pack()

#endif // __MCTP_I2C_SPEC_H
