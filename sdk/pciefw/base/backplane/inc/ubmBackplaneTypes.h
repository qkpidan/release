/***************************************************************************
 *                                                                         *
 *  (c) 2018-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  ubmBackplaneTypes.h
 *          Title:  Include file for backplane support
 *     Programmer:  Srinivas Desai
 *  Creation Date:  December 26, 2018
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  11/17/22  VP    DCSG01364764: Define FRU retry count, delay values
 *  05/10/21  SR    DCSG00920492: Add macro for LCS retry count (Last command status)
 *  11/06/20  DC    DCSG00370443: Enhance I2C arb lost recovery for platform
 *                  with I2C mux to backplane
 *  10/29/20  VP    DCSG00410598: Coverity CID 50175
 *  05/25/20  SR    DCSG00230084: Macro for Multi record offset in UBM FRU's
 *                  common header added
 *  02/24/20  VP    PEXSW-1614: Fix out-of-bound array access (CID 50172)
 *  01/09/20  VP    PEXSW-1575: Simplify the defines for UBM feature
 *  10/09/19  VP    PEXSW-1455: Increase slot number field so max can be set
 *  09/03/19  VP    PEXSW-1396: Data structure updates for Silicon Identity cmd
 *  07/23/19  VP    PEXSW-1329: New structures for Change Count and Statistics
 *  06/16/19  VP    PEXSW-610:  Add new structure to map UBM DFC S&C Descriptor
 *                  and new field to store the max supported link speed for DFC
 *  05/21/19  VP    PEXSW-1170: Update HFC and DFC structures to track Change
 *                  Count for each drive connector (UBM v1.2)
 *  01/24/19  SRD   PEXSW-508:  Cache SES LED control information in UBM DFC
 *  12/26/18  SRD   PEXSW-416:  Initial version
 *
 * Description
 * ------------
 *  This file contains structure declarations and utilities for UBM backplane module
 *
 *-----------------------------------------------------------------------------
 */

#ifndef _UBMBACKPLANETYPES_H
#define _UBMBACKPLANETYPES_H

#include "backplane.h"


/*****************************************
 * DEFINITIONS
 ****************************************/

#define UBM_MAX_RETRY_CHANGE_COUNT_UPDATE   4

#define UBM_LCS_ATTEMPT_CNT                 3

#define UBM_LED_ACCESS_MUTEX_NAME(dfc)      ( (dfc) == 0 ? "DFC-00 Led Access Mutex" : \
                                              (dfc) == 1 ? "DFC-01 Led Access Mutex" : \
                                              (dfc) == 2 ? "DFC-02 Led Access Mutex" : \
                                              (dfc) == 3 ? "DFC-03 Led Access Mutex" : \
                                              (dfc) == 4 ? "DFC-04 Led Access Mutex" : \
                                              (dfc) == 5 ? "DFC-05 Led Access Mutex" : \
                                              (dfc) == 6 ? "DFC-06 Led Access Mutex" : \
                                              (dfc) == 7 ? "DFC-07 Led Access Mutex" : \
                                              "DFC-XX Led Access Mutex" )

/* FRU common header information */
#define UBM_FRU_COMMON_HEADER_OFFSET          (0x00)
#define UBM_FRU_COMMON_HEADER_SIZE            (0x08)
#define UBM_MULTI_AREA_RECORD_OFFSET          (0x05)


/* FRU overview information */
#define UBM_FRU_OVERVIEW_AREA_OFFSET          (0x08)
#define UBM_FRU_OVERVIEW_HEADER_SIZE          (0x05)
#define UBM_FRU_OVERVIEW_RECORD_SIZE          (0x0B)
#define UBM_FRU_OVERVIEW_SIZE                 (0x10)
#define UBM_FRU_OVERVIEW_RECORD_TYPE          (0xA0)
#define UBM_FRU_OVERVIEW_RECORD_FORMAT        (0x02)
#define UBM_FRU_OVERVIEW_RECORD_LENGTH        (0x0B)

/* FRU port route information */
#define UBM_FRU_PORT_ROUTE_INFO_HEADER_OFFSET (0x18)
#define UBM_FRU_PORT_ROUTE_INFO_HEADER_SIZE   (0x05)
#define UBM_FRU_PORT_ROUTE_DESC_OFFSET        (0x1D)
#define UBM_FRU_PORT_ROUTE_DESC_SIZE          (0x07)
#define UBM_FRU_PORT_ROUTE_INFO_RECORD_TYPE   (0xA1)
#define UBM_FRU_PORT_ROUTE_INFO_RECORD_FORMAT (0x02)

/* FRU general information*/
#define UBM_FRU_ISTWI_ADDRESS                 (0x57)
#define UBM_FRU_SIZE                          (0x0100)

/* Checksum information */
#define UBM_CHECKSUM_SEED_CTLR                (0xA5)
#define UBM_CHECKSUM_SEED_FRU                 (0x00)
#define UBM_CHECKSUM_VALID                    (0x00)
#define UBM_CHECKSUM_INVALID                  (0xFF)

/* UBM Controller commands */
#define UBM_CMD_OPERATIONAL_STATE             (0x00)
#define UBM_CMD_LAST_CMD_STATUS               (0x01)
#define UBM_CMD_SILICON_IDENTITY              (0x02)
#define UBM_CMD_PROGRAMMING_CAP               (0x03)
#define UBM_CMD_PROGRAM_UPDATE_MODE           (0x20)
#define UBM_CMD_PROGRAM_DATA_TRANSFER_MODE    (0x21)
#define UBM_CMD_EXIT_PROGRAM_UPDATE_MODE      (0x22)
#define UBM_CMD_HFC_IDENTITY_INFO             (0x30)
#define UBM_CMD_BACKPLANE_INFO                (0x31)
#define UBM_CMD_STARTING_SLOT_INFO            (0x32)
#define UBM_CMD_CAPABILITY_INFO               (0x33)
#define UBM_CMD_FEATURES_INFO                 (0x34)
#define UBM_CMD_CHANGE_COUNT_INFO             (0x35)
#define UBM_CMD_DFC_STATUS_CTRL_INDEX         (0x36)
#define UBM_CMD_DFC_STATUS_CTRL_DESC          (0x40)

/* UBM Controller feature
 * Each feature is 1-bit wide and defined as shift
 * width using their corresponding bit positions */
#define UBM_FEATURE_READ_CHECKSUM_SHIFT         (0)
#define UBM_FEATURE_WRITE_CHECKSUM_SHIFT        (1)
#define UBM_FEATURE_CPRSNT_LEGACY_OP_SHIFT      (2)
#define UBM_FEATURE_PCIERST_CHANGE_SHIFT        (3)
#define UBM_FEATURE_DRIVETYPE_CHANGE_SHIFT      (4)
#define UBM_FEATURE_OPSTATE_CHANGE_SHIFT        (5)

#define UBM_FEATURE_DEFAULT             ( (1 << UBM_FEATURE_READ_CHECKSUM_SHIFT) | \
                                          (1 << UBM_FEATURE_WRITE_CHECKSUM_SHIFT) | \
                                          (1 << UBM_FEATURE_DRIVETYPE_CHANGE_SHIFT) )

/* UBM Controller commands size
 *
 * Write Size : Command (1 Byte) + Command Data (X Bytes) + Checksum (1 Byte)
 * Read Size  :                    Command Data (X Bytes) + Checksum (1 Byte)
 *
 * */
#define UBM_CMD_WRITE_OPERATIONAL_STATE_SIZE       (0x03)
#define UBM_CMD_READ_OPERATIONAL_STATE_SIZE        (0x02)
#define UBM_CMD_WRITE_HFC_IDENTITY_SIZE            (0x03)
#define UBM_CMD_READ_HFC_IDENTITY_SIZE             (0x02)
#define UBM_CMD_WRITE_CAPABILITY_SIZE              (0x04)
#define UBM_CMD_READ_CAPABILITY_SIZE               (0x03)
#define UBM_CMD_WRITE_FEATURE_SIZE                 (0x04)
#define UBM_CMD_READ_FEATURE_SIZE                  (0x03)
#define UBM_CMD_WRITE_LAST_CMD_STATUS_SIZE         (0x02)
#define UBM_CMD_READ_LAST_CMD_STATUS_SIZE          (0x02)
#define UBM_CMD_WRITE_SILICON_IDENTITY_SIZE        (0x02)
#define UBM_CMD_READ_SILICON_IDENTITY_SIZE         (0x0F)
#define UBM_CMD_WRITE_BACKPLANE_INFO_SIZE          (0x02)
#define UBM_CMD_READ_BACKPLANE_INFO_SIZE           (0x02)
#define UBM_CMD_WRITE_STARTING_SLOT_INFO_SIZE      (0x02)
#define UBM_CMD_READ_STARTING_SLOT_INFO_SIZE       (0x02)
#define UBM_CMD_WRITE_DFC_DESCRIPTOR_IDX_SIZE      (0x03)
#define UBM_CMD_WRITE_DFC_STAT_CTRL_DESC_CODE_SIZE (0x0A)
#define UBM_CMD_READ_DFC_STAT_CTRL_DESC_CODE_SIZE  (0x09)
#define UBM_CMD_READ_CHANGE_COUNT_SIZE             (0x03)
#define UBM_CMD_WRITE_CHANGE_COUNT_SIZE            (0x04)

/* UBM Capabilities related defines */
#define UBM_CAP_2WIRE_RESET_NOT_SUPPORTED          (0x0)
#define UBM_CAP_2WIRE_RESET_SLAVE_MUX_SUPPORTED    (0x1)
#define UBM_CAP_2WIRE_RESET_CNTLR_FRU_SUPPORTED    (0x2)
#define UBM_CAP_2WIRE_RESET_ALL_SUPPORTED          (0x3)

#define UBM_2WIRE_REST_TIMER_MS                     (3)     /* spec requires min 1ms to max 5ms, use 3ms */

/* Utility macros */
#define UBM_GET_TWOS_COMPLEMENT(Data)         ((~(Data)) + 1)

#define IS_VALID_GPIO_PIN(GpioPin)            ((GpioPin) < HALI_GPIO_MAX)

#define UBM_PCIE_RESET_SHIFT                  6

/* SES-3 Device Off bit in byte[3] of the array device slot elements */
#define UBM_SES_DEVICE_OFF_MASK                    (0x10)

/* UBM Controller information extraction */
#define UBM_EXTRACT_HFC_IDENTITY_NUM(dataBuf) ((dataBuf)[0] & 0xF)
#define UBM_EXTRACT_PORT_TYPE(dataBuf)        (((dataBuf)[0] >> 7) & 0x1)
#define UBM_DRIVE_TYPE_INSTALLED(dataBuf)      ((dataBuf) & 0x07)

#define UBM_EXTRACT_DFC_CHANGE_COUNT(dataBuf) ((dataBuf)[5])
#define UBM_EXTRACT_DFC_PCIE_RST(dataBuf)     ((dataBuf)[0] >> UBM_PCIE_RESET_SHIFT)

#define UBM_FRU_MAX_RETRY_COUNT               (2)

/* Delay between successive probe requests to FRU,
 * when it does not respond to the first request from UBM host */
#define UBM_FRU_DELAY_BETWEEN_RETRIES_MS      (10)

typedef enum _UBM_PCIE_RESET
{
    PCIE_RESET_NO_OPERATION          = 0x00,
    PCIE_RESET_INITIATE              = 0x40,
    PCIE_RESET_PERST_SIGNAL_ASSERTED = 0x80,
    PCIE_RESET_RESERVED              = 0xC0
}UBM_PCIE_RESET;

typedef enum _UBM_CONTROLLER_OPERATIONAL_STATE
{
    UBM_CONTROLLER_STATE_INVALID,
    UBM_CONTROLLER_STATE_INITIALIZING,
    UBM_CONTROLLER_STATE_BUSY,
    UBM_CONTROLLER_STATE_READY,
    UBM_CONTROLLER_STATE_REDUCED_FUNCTIONALITY,
    UBM_CONTROLLER_STATE_COMMN_FAILED   /* Keep this state as a last state */
}UBM_CONTROLLER_OPERATIONAL_STATE;


typedef enum _UBM_LAST_CMD_STATUS
{
    UBM_LAST_CMD_FAILED,
    UBM_LAST_CMD_SUCCESS,
    UBM_LAST_CMD_INVALID_CHECKSUM,
    UBM_LAST_CMD_MORE_BYTES,
    UBM_LAST_CMD_NO_ACCESS,
    UBM_LAST_CMD_CHANGE_COUNT_MISMATCH,
    UBM_LAST_CMD_BUSY,
    UBM_LAST_CMD_INVALID_CMD,
    UBM_LAST_CMD_INVALID_DESC_IDX,
    UBM_LAST_CMD_INVALID                 /* Keep this status as a last status */
}UBM_LAST_CMD_STATUS;

typedef enum _UBM_FRU_STATUS_CODES
{
    UBM_FRU_READ_SUCCESS,
    UBM_FRU_COMMON_HEADER_READ_FAILED,
    UBM_FRU_COMMON_HEADER_READ_ZERO_OFFSET,
    UBM_FRU_COMMON_HEADER_READ_CHECKSUM_ERROR,
    UBM_FRU_A0_RECORD_READ_FAILED,
    UBM_FRU_A0_RECORD_TYPE_UNKNOWN,
    UBM_FRU_A0_RECORD_FORMAT_UNKNOWN,
    UBM_FRU_A0_RECORD_WRONG_LENGTH,
    UBM_FRU_A0_RECORD_HEADER_CHECKSUM_ERROR,
    UBM_FRU_A0_RECORD_CHECKSUM_ERROR,
    UBM_FRU_A0_RECORD_FRU_INVALID_ERROR,
    UBM_FRU_A1_RECORD_TYPE_UNKNOWN,
    UBM_FRU_A1_RECORD_FORMAT_UNKNOWN,
    UBM_FRU_A1_RECORD_WRONG_LENGTH,
    UBM_FRU_A1_RECORD_HEADER_CHECKSUM_ERROR,
    UBM_FRU_A1_RECORD_READ_FAILED,
    UBM_FRU_A1_RECORD_CHECKSUM_ERROR
}UBM_FRU_STATUS_CODES;

/* All UBM specification data structures to be packed to
 * 1 byte boundary to avoid compiler padding. These data
 * structures are used directly to map the data returned
 * by UBM enclosures
 */
#pragma pack(1)

/** Structure to represent Byte 0 and 1 of Features command */
typedef struct _UBM_FEATURES
{
  #if defined( __BIG_ENDIAN__ ) || defined( __BIG_ENDIAN )
    U8 Reserved1                            : 2; /* [ 7:6] */
    U8 OperationalStateChangeCountMask      : 1; /* [   5] */
    U8 DriveTypeInstalledChangeCountMask    : 1; /* [   4] */
    U8 PcieRstChangeCountMask               : 1; /* [   3] */
    U8 CprsntLegacyMode                     : 1; /* [   2] */
    U8 WriteChecksumChecking                : 1; /* [   1] */
    U8 ReadChecksumCreation                 : 1; /* [   0] */

    U8 Reserved2;                                /* [15:8] */
  #else
    U8 ReadChecksumCreation                 : 1; /* [   0] */
    U8 WriteChecksumChecking                : 1; /* [   1] */
    U8 CprsntLegacyMode                     : 1; /* [   2] */
    U8 PcieRstChangeCountMask               : 1; /* [   3] */
    U8 DriveTypeInstalledChangeCountMask    : 1; /* [   4] */
    U8 OperationalStateChangeCountMask      : 1; /* [   5] */
    U8 Reserved1                            : 2; /* [ 7:6] */

    U8 Reserved2;                                /* [15:8] */
  #endif
} UBM_FEATURES, *PTR_UBM_FEATURES;

typedef struct _UBM_FRU_OVERVIEW_AREA
{
    U8                           RecordType                     ;
  #if defined( __BIG_ENDIAN__ ) || defined( __BIG_ENDIAN )
    U8                           EndOfList                   : 1;
    U8                           Reserved                    : 3;
    U8                           RecordFormat                : 4;
  #else
    U8                           RecordFormat                : 4;
    U8                           Reserved                    : 3;
    U8                           EndOfList                   : 1;
  #endif
    U8                           RecordLength                   ;
    U8                           RecordChecksum                 ;
    U8                           HeaderChecksum                 ;
    U8                           SpecificationVersion           ;
  #if defined( __BIG_ENDIAN__ ) || defined( __BIG_ENDIAN )
    U8                           ControllerIstwiMaxByteCount : 3;
    U8                           IstwiMuxAddress             : 3;
    U8                           IstwiDeviceArrangement      : 2;

    U8                           ControllerMaxTimeLimit      : 7;
    U8                           FruInvalid                  : 1;
  #else
    U8                           IstwiDeviceArrangement      : 2;
    U8                           IstwiMuxAddress             : 3;
    U8                           ControllerIstwiMaxByteCount : 3;

    U8                           FruInvalid                  : 1;
    U8                           ControllerMaxTimeLimit      : 7;
  #endif
    UBM_FEATURES                 DefaultControllerFeatures      ;
    U8                           DfcStatusAndCtrlDescCount      ;
    U8                           PortRouteInformationDescCount  ;
    U8                           DfcCount                       ;
    U8                           MaxPowerPerDfc                 ;
    U8                           Reserved2                      ;
    U8                           Reserved3                      ;
}UBM_FRU_OVERVIEW_AREA, *PTR_UBM_FRU_OVERVIEW_AREA;

typedef struct _UBM_PORT_ROUTE_INFO_DESC
{
  #if defined( __BIG_ENDIAN__ ) || defined( __BIG_ENDIAN )
    U8                           ControllerSlaveAddress : 7;
    U8                           ControllerType         : 1;

    U8                           DfcStatusCntrlDescIndex   ;

    U8                           DfcEmpty               : 1;
    U8                           Reserved3              : 1;
    U8                           QuadPcieSupport        : 1;
    U8                           SasSataSupport         : 1;
    U8                           GenZSupport            : 1;
    U8                           Reserved2              : 1;
    U8                           SffTa1001PcieSupport   : 1;
    U8                           Reserved1              : 1;

    U8                           Domain                 : 1;
    U8                           PortType               : 1;
    U8                           Reserved4              : 2;
    U8                           LinkWidth              : 4;

    U8                           MaxSasLinkRate         : 3;
    U8                           MaxPcieLinkRate        : 3;
    U8                           MaxSataLinkRate        : 2;

    U8                           HfcIdentity            : 4;
    U8                           HfcStartingLane        : 4;

    U8                           SlotOffset                ;
  #else
    U8                           ControllerType         : 1;
    U8                           ControllerSlaveAddress : 7;

    U8                           DfcStatusCntrlDescIndex   ;

    U8                           Reserved1              : 1;
    U8                           SffTa1001PcieSupport   : 1;
    U8                           Reserved2              : 1;
    U8                           GenZSupport            : 1;
    U8                           SasSataSupport         : 1;
    U8                           QuadPcieSupport        : 1;
    U8                           Reserved3              : 1;
    U8                           DfcEmpty               : 1;

    U8                           LinkWidth              : 4;
    U8                           Reserved4              : 2;
    U8                           PortType               : 1;
    U8                           Domain                 : 1;

    U8                           MaxSataLinkRate        : 2;
    U8                           MaxPcieLinkRate        : 3;
    U8                           MaxSasLinkRate         : 3;

    U8                           HfcStartingLane        : 4;
    U8                           HfcIdentity            : 4;

    U8                           SlotOffset                ;
  #endif
}UBM_PORT_ROUTE_INFO_DESC, *PTR_UBM_PORT_ROUTE_INFO_DESC;

typedef struct _UBM_PORT_ROUTE_INFO_AREA
{
    U8                           RecordType       ;
  #if defined( __BIG_ENDIAN__ ) || defined( __BIG_ENDIAN )
    U8                           EndOfList     : 1;
    U8                           Reserved      : 3;
    U8                           RecordFormat  : 4;
  #else
    U8                           RecordFormat  : 4;
    U8                           Reserved      : 3;
    U8                           EndOfList     : 1;
  #endif
    U8                           RecordLength     ;
    U8                           RecordChecksum   ;
    U8                           HeaderChecksum   ;
    PTR_UBM_PORT_ROUTE_INFO_DESC PtrPortRouteDesc ;
}UBM_PORT_ROUTE_INFO_AREA, *PTR_UBM_PORT_ROUTE_INFO_AREA;

typedef struct _UBM_FRU_INFO
{
    UBM_FRU_OVERVIEW_AREA        OverviewArea;
    UBM_PORT_ROUTE_INFO_AREA     PortRouteArea;
}UBM_FRU_INFO, *PTR_UBM_FRU_INFO;

typedef struct _UBM_CAPABILITY
{
  #if defined( __BIG_ENDIAN__ ) || defined( __BIG_ENDIAN )
    U8                           DfcChangeCount        : 1; /* [  7] */
    U8                           ChangeDetectOperation : 1; /* [  6] */
    U8                           IstwiResetOperation   : 2; /* [5:4] */
    U8                           DualPort              : 1; /* [  3] */
    U8                           PcieResetControl      : 1; /* [  2] */
    U8                           SlotPowerControl      : 1; /* [  1] */
    U8                           ClockRouting          : 1; /* [  0] */

    U8                           Reserved              : 5; /* [7:3] */
    U8                           IfDet2Reported        : 1; /* [  2] */
    U8                           IfDetReported         : 1; /* [  1] */
    U8                           PrsntReported         : 1; /* [  0] */

  #else
    U8                           ClockRouting          : 1; /* [  0] */
    U8                           SlotPowerControl      : 1; /* [  1] */
    U8                           PcieResetControl      : 1; /* [  2] */
    U8                           DualPort              : 1; /* [  3] */
    U8                           IstwiResetOperation   : 2; /* [5:4] */
    U8                           ChangeDetectOperation : 1; /* [  6] */
    U8                           DfcChangeCount        : 1; /* [  7] */

    U8                           PrsntReported         : 1; /* [  0] */
    U8                           IfDetReported         : 1; /* [  1] */
    U8                           IfDet2Reported        : 1; /* [  2] */
    U8                           Reserved              : 5; /* [7:3] */
  #endif
}UBM_CAPABILITY, *PTR_UBM_CAPABILITY;

typedef struct _SES_LED_ELEMENT_CONTROL
{
  #if defined( __BIG_ENDIAN__ ) || defined( __BIG_ENDIAN )
    U8                           Select                : 1;
    U8                           PrdFail               : 1;
    U8                           Disable               : 1;
    U8                           RstSwap               : 1;
    U8                           Reserved              : 4;

    U8                           RqstOk                : 1;
    U8                           RqstRsvdDevice        : 1;
    U8                           RqstHotSpare          : 1;
    U8                           RqstConsCheck         : 1;
    U8                           RqstInCritArray       : 1;
    U8                           RqstInFailedArray     : 1;
    U8                           RqstRebuildRemap      : 1;
    U8                           RqstRrAbort           : 1;

    U8                           RqstActive            : 1;
    U8                           DoNotRemove           : 1;
    U8                           Reserved2             : 1;
    U8                           RqstMissing           : 1;
    U8                           RqstInsert            : 1;
    U8                           RqstRemove            : 1;
    U8                           RqstIdent             : 1;
    U8                           Reserved1             : 1;

    U8                           Reserved4             : 2;
    U8                           RqstFault             : 1;
    U8                           DeviceOff             : 1;
    U8                           EnableBypA            : 1;
    U8                           EnableBypB            : 1;
    U8                           Reserved3             : 2;
  #else
    U8                           Reserved              : 4;
    U8                           RstSwap               : 1;
    U8                           Disable               : 1;
    U8                           PrdFail               : 1;
    U8                           Select                : 1;

    U8                           RqstRrAbort           : 1;
    U8                           RqstRebuildRemap      : 1;
    U8                           RqstInFailedArray     : 1;
    U8                           RqstInCritArray       : 1;
    U8                           RqstConsCheck         : 1;
    U8                           RqstHotSpare          : 1;
    U8                           RqstRsvdDevice        : 1;
    U8                           RqstOk                : 1;

    U8                           Reserved1             : 1;
    U8                           RqstIdent             : 1;
    U8                           RqstRemove            : 1;
    U8                           RqstInsert            : 1;
    U8                           RqstMissing           : 1;
    U8                           Reserved2             : 1;
    U8                           DoNotRemove           : 1;
    U8                           RqstActive            : 1;

    U8                           Reserved3             : 2;
    U8                           EnableBypB            : 1;
    U8                           EnableBypA            : 1;
    U8                           DeviceOff             : 1;
    U8                           RqstFault             : 1;
    U8                           Reserved4             : 2;
  #endif
}SES_LED_ELEMENT_CONTROL;

/** Structure representing byte 0 of 'Get DFC Status and Control descriptor' command return data. */
typedef struct _UBM_DFC_SCD_BYTE0
{
  #if defined( __BIG_ENDIAN__ ) || defined( __BIG_ENDIAN )
    /** The port specific DFC PERST# signal behavior */
    U8 PCIeReset                : 2;  /* [7:6] */

    /** Indicates if the DFC port link width shall be bifurcated */
    U8 BifurcatePort            : 1;  /* [5:5] */

    U8 Reserved                 : 2;  /* [4:3] */

    /** Type of drive attached to the DFC, IFDET2#, IFDET#, PRSNT# */
    U8 DriveTypeInstalled       : 3;  /* [2:0] */
  #else
    /** Type of drive attached to the DFC, IFDET2#, IFDET#, PRSNT# */
    U8 DriveTypeInstalled       : 3;  /* [2:0] */

    U8 Reserved                 : 2;  /* [4:3] */

    /** Indicates if the DFC port link width shall be bifurcated */
    U8 BifurcatePort            : 1;  /* [5:5] */

    /** The port specific DFC PERST# signal behavior */
    U8 PCIeReset                : 2;  /* [7:6] */
  #endif
} UBM_DFC_SCD_BYTE0, *PTR_UBM_DFC_SCD_BYTE0;

/** Structure representing 'Get DFC Status and Control descriptor' command return data */
typedef struct _UBM_DFC_SCD
{
    union
    {
        struct
        {
            /** DFC Status and Control Descriptor Byte 0 */
            UBM_DFC_SCD_BYTE0 Byte0;

            /** DFC SES Array Device Element Control bits */
            U8 SESArrayDeviceElement[4];

            U8 DfcChangeCount;

            /** Vendor specific data */
            U8 VendorSpecific[2];
        } Fields;
        U8 Bytes[8];
    } u;
} UBM_DFC_SCD, *PTR_UBM_DFC_SCD;

/** Structure representing 'Get/Set Change Count' command return value. */
typedef struct _UBM_HFC_CHANGE_COUNT
{
    /** Change count value */
    U8  Count;
    /** Change source bitmask */
    U8  Source;
} UBM_HFC_CHANGE_COUNT, *PTR_UBM_HFC_CHANGE_COUNT;

typedef struct _UBM_DFC_STATS
{
    /** number of times drive has been hot-removed */
    U32     HotRemoveCounter;
    /** number of times drive has been hot-added */
    U32     HotAddCounter;
}UBM_DFC_STATS, *PTR_UBM_DFC_STATS;

typedef struct _UBM_BP_INFO
{
  #if defined( __BIG_ENDIAN__ ) || defined( __BIG_ENDIAN )
    /** vendor specific BP type */
    U8                          BpType  :3; /* [7:5] */
    U8                          Reserved:1; /* [  4] */
    /** unique backplane number in the chassis */
    U8                          BpNumber:4; /* [3:0] */
  #else
    /** unique backplane number in the chassis */
    U8                          BpNumber:4; /* [3:0] */
    U8                          Reserved:1; /* [  4] */
    /** vendor specific BP type */
    U8                          BpType  :3; /* [7:5] */
  #endif
}UBM_BP_INFO, *PTR_UBM_BP_INFO;

typedef struct _UBM_SILICON_IDENTITY
{
    struct
    {
      #if defined( __BIG_ENDIAN__ ) || defined( __BIG_ENDIAN )
        U8  Major: 4;     /* 00h: [7:4] */
        U8  Minor: 4;     /* 00h: [3:0] */
      #else
        U8  Minor: 4;     /* 00h: [3:0] */
        U8  Major: 4;     /* 00h: [7:4] */
      #endif
    } SpecVersion;
    U8 VendorId[2];       /* 01-02h      */
    U8 Reserved1;         /* 03h         */
    U8 DeviceCode[4];     /* 04-07h      */
    U8 Reserved2[2];      /* 08-09h      */
    U8 ImageVersion[2];   /* 10h: Minor, 11h: Major  */
    U8 VendorSpecific[2]; /* 12-13h      */
}UBM_SILICON_IDENTITY, *PTR_UBM_SILICON_IDENTITY;

#pragma pack()

typedef struct _UBM_MANAGED_DFC
{
    GEN_LIST_NODE                ListNode;
    UBM_DFC_STATS                Statistics;
    U8                           SlotOffset;
    U8                           DfcDescriptorIndex;
    U16                          DerivedSlotLocation;
    U8                           StartLane;
    U8                           LinkWidth;                 /**< Number of lanes through for this DFC */
    U8                           MaxLinkSpeed;              /**< Maximum supported Link Speed */
    U8                           DfcChangeCount;
    HALI_OS_HANDLE               LedMutex;
    BPLANE_DRIVES_TYPE           DriveTypeInstalled;
    SES_LED_ELEMENT_CONTROL      LedInfo;
}UBM_MANAGED_DFC, *PTR_UBM_MANAGED_DFC;

typedef struct _UBM_MANAGED_HFC
{
    U8                           ControllerSlaveAddress;
    U8                           ControllerMaxWaitTime;
    U8                           HfcIdentity;
    U8                           StartingSlot;
    U8                           PortType;
    U8                           DfcCount;
    U8                           SelectedDfcIndex;
    UBM_BP_INFO                  BpInfo;
    UBM_SILICON_IDENTITY         SiIdentity;
    UBM_CAPABILITY               Capability;
    GEN_LIST                     MangedDfcList;
}UBM_MANAGED_HFC, *PTR_UBM_MANAGED_HFC;

#endif /* #ifndef _UBMBACKPLANETYPES_H */
