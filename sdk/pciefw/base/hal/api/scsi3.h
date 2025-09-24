/***************************************************************************
 *                                                                         *
 *  (c) 1996-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  scsi3.h
 *          Title:  SCSI-3 definitions
 *     Programmer:  Steven J. Ralston
 *  Creation Date:  May 17, 1996
 *  Cobra Version History
 *  ---------------------
 *
 *  Date        Who     Description
 *  ----------  ------  ------------------------------------------------------
 *  02/27/23    JA      DCSG01429856: CSET of DCSG01401225: Fix the sense code
 *                                    for authentication errors
 *  05/17/21    ASV     DCSG00954233: CSET of DCSG00315593: Added sense code to
 *                                    indicate FW image with bad signature.
 *  12/09/16    BP      SCGCQ01213755: Removed SAS_ADDRESS struct
 *  08/29/16    BP      SCGCQ01170352: Added SAS_ADDRESS definition from sas.h
 *  06/02/16    BP      SCGCQ01086573: Added macros for SCSI sense data fields.
 *  05/17/16    KAM     SCGCQ01088830: Add SCSI_SINGLE_LEVEL_LUN struct
 *  08/13/14    SVN     SCGCQ00738755: Copyright header updated.
 *  03/19/14    JDW     Added support for SCSI mode pages and implemented
 *                      protocol specific SAS mode pages (SCGCQ00597721)
 *  11/22/13    MPB     Added structure types for Descriptor format sense data.
 *                      Defined FULL_SCSI3_SENSE_DATA_REQUIRED to enable 3 byte
 *                      sense key specific data. (SCGCQ00313433)
 *  06/04/13    DJG     Added CDB group code mask and values for the command
 *                      opcode bits that define the SCSI command lengths.
 *  04/24/13    JM      Added SCSI3_ASC_ASCQ_XXX defines to support
 *                      Unit Attention precedence. Cleanup for SCSI3_ASC_ASCQ_XXX
 *                      defines. (SCGCQ423094)
 *  02/15/13    GF      SCGCQ00380273: Added additional sense code for phy
 *                      test function in progress.
 *  01/07/13    KAM     Added structures and defines for maintenance in/out
 *                      CDBs and set/report timestamp commands.
 *                      (SCGCQ00160402/SCGCQ00341758)
 *
 * Description
 * ------------
 *  (Ultimately) SCSI-3 definitions; for now, inheriting SCSI-2 definitions.
 *
 */

#if !defined(SCSI3_H_INCLUDED)
#define SCSI3_H_INCLUDED
/***************************************************************************/

/****************************************************************************
 *
 *  Includes
 */

/****************************************************************************
 *
 *  Defines
 */

/*
 *    SCSI Commands
 */
#define CMD_TestUnitReady      0x00
#define CMD_RezeroUnit         0x01  /* direct-access devices */
#define CMD_Rewind             0x01  /* sequential-access devices */
#define CMD_RequestSense       0x03
#define CMD_FormatUnit         0x04
#define CMD_ReassignBlock      0x07
#define CMD_Read6              0x08
#define CMD_Write6             0x0A
#define CMD_Seek6              0x0B
#define CMD_WriteFilemark      0x10
#define CMD_Space              0x11
#define CMD_Inquiry            0x12
#define CMD_ModeSelect6        0x15
#define CMD_ModeSense6         0x1A
#define CMD_Reserve6           0x16
#define CMD_Release6           0x17
#define CMD_Erase              0x19
#define CMD_StartStopUnit      0x1B  /* direct-access devices */
#define CMD_LoadUnload         0x1B  /* sequential-access devices */
#define CMD_ReceiveDiagnostic  0x1C
#define CMD_SendDiagnostic     0x1D
#define CMD_ReadCapacity       0x25
#define CMD_Read10             0x28
#define CMD_Write10            0x2A
#define CMD_Seek10             0x2A
#define CMD_WriteVerify        0x2E
#define CMD_Verify             0x2F
#define CMD_SynchronizeCache10 0x35
#define CMD_ReadDefectData     0x37
#define CMD_WriteBuffer        0x3B
#define CMD_ReadBuffer         0x3C
#define CMD_LogSelect          0x4C
#define CMD_LogSense           0x4D
#define CMD_ModeSelect10       0x55
#define CMD_Reserve10          0x56
#define CMD_Release10          0x57
#define CMD_ModeSense10        0x5A
#define CMD_WriteVerify16      0x8E
#define CMD_Verify16           0x8F
#define CMD_SynchronizeCache16 0x91
#define CMD_ReportLuns         0xA0
#define CMD_MaintenanceIn      0xA3
#define CMD_MaintenanceOut     0xA4

/*
 * Command opcode bits that define the command length
 */
#define CDB_GROUP_CODE_MASK (0xE0)
#define CDB_6BYTE_CMD       (0x00)
#define CDB_10BYTE_CMD1     (0x20)
#define CDB_10BYTE_CMD2     (0x40)
#define CDB_12BYTE_CMD      (0xa0)
#define CDB_16BYTE_CMD      (0x80)
#define CDB_VAR_CMD         (0x60)

/*
 *    Control byte field
 */
#define CONTROL_BYTE_NACA_BIT  0x04
#define CONTROL_BYTE_Flag_BIT  0x02
#define CONTROL_BYTE_Link_BIT  0x01

/*
 *    Service Action field for MAINTENANCE IN/OUT OpCode
 */
#define SA_REPORT_TIMESTAMP      0x0F
#define SA_SET_TIMESTAMP         0x0F

/*
 *    SCSI Messages
 */
#define MSG_COMPLETE             0x00
#define MSG_EXTENDED             0x01
#define MSG_SAVE_POINTERS        0x02
#define MSG_RESTORE_POINTERS     0x03
#define MSG_DISCONNECT           0x04
#define MSG_IDERROR              0x05
#define MSG_ABORT                0x06
#define MSG_REJECT               0x07
#define MSG_NOP                  0x08
#define MSG_PARITY_ERROR         0x09
#define MSG_LINKED_CMD_COMPLETE  0x0a
#define MSG_LCMD_COMPLETE_W_FLG  0x0b
#define MSG_BUS_DEVICE_RESET     0x0c
#define MSG_ABORT_TAG            0x0d
#define MSG_CLEAR_QUEUE          0x0e
#define MSG_INITIATE_RECOVERY    0x0f

#define MSG_RELEASE_RECOVRY      0x10
#define MSG_TERMINATE_IO         0x11

#define MSG_SIMPLE_QUEUE         0x20
#define MSG_HEAD_OF_QUEUE        0x21
#define MSG_ORDERED_QUEUE        0x22
#define MSG_IGNORE_WIDE_RESIDUE  0x23

#define MSG_IDENTIFY             0x80
#define MSG_IDENTIFY_W_DISC      0xc0

/*
 *    SCSI Phases
 */
#define PHS_DATA_OUT  0x00
#define PHS_DATA_IN   0x01
#define PHS_COMMAND   0x02
#define PHS_STATUS    0x03
#define PHS_MSG_OUT   0x06
#define PHS_MSG_IN    0x07

/*
 *    SCSI QTag Types
 */
#define QTAG_SIMPLE     0x20
#define QTAG_HEAD_OF_Q  0x21
#define QTAG_ORDERED    0x22


#define SCSI_MAX_INQUIRY_BYTES  96
#define SCSI_STD_INQUIRY_BYTES  36

#undef USE_SCSI_COMPLETE_INQDATA

typedef struct
{
    U8  OpCode;
    U8  LUN_EVPD;
    U8  EVPDPageCode;
    U8  Reserved;
    U8  AllocationLength;
    U8  ControlByte;
} SCSI3_InquiryCDB_t;

#define SCSI3_INQUIRYCDB_BYTE1_EVPD_MASK    0x01
#define SCSI3_EVPD_PAGECODE_UNIT_SERIAL_NUM 0x80
#define SCSI3_EVPD_PAGECODE_SUPPORTED       0x00

typedef struct
{
    U8  Peripheral;
    U8  RmbDevTypeModifier;
    U8  IsoAnsi;
    U8  AencTrmiopRespDataFormat;
    U8  AdditionalLength;
    U8  Sccs;
    U8  MiscControl1;
    U8  MiscControl2;
    U8  VendorID[8];
    U8  ProductID[16];
    U8  ProductRev[4];
} SCSI3_InquiryRsp_t;

#define SCSI3_INQUIRYRSP_0_PERIPHERAL_DACCESS_LUN   0x00
#define SCSI3_INQUIRYRSP_0_PERIPHERAL_NO_DEV_LUN    0x7F /* 0x60=Target Not Capable of LUN | 0x1F=no device type */
#define SCSI3_INQUIRYRSP_0_PERIPHERAL_QUALIFIER     0xE0
#define SCSI3_INQUIRYRSP_0_PERIPHERAL_CONNECTED     0x00
#define SCSI3_INQUIRYRSP_0_PERIPHERAL_NOT_CONN      0x20
#define SCSI3_INQUIRYRSP_0_PERIPHERAL_RESERVED      0x40
#define SCSI3_INQUIRYRSP_0_PERIPHERAL_NO_DEVICE     0x60
#define SCSI3_INQUIRYRSP_0_PERIPHERAL_DEV_TYPE      0x1F
#define SCSI3_INQUIRYRSP_1_RMB                      0x80
#define SCSI3_INQUIRYRSP_1_DEV_MODIFIER_MASK        0x7F
#define SCSI3_INQUIRYRSP_2_ISO_VERSION              0xC0
#define SCSI3_INQUIRYRSP_2_ECMA_VERSION             0x38
#define SCSI3_INQUIRYRSP_2_ANSI_VERSION             0x07
#define SCSI3_INQUIRYRSP_2_NON_COMPLIANT            0x00
#define SCSI3_INQUIRYRSP_2_ANSI_X3_131_1994         0x02 /* (SCSI-2) */
#define SCSI3_INQUIRYRSP_2_ANSI_X3_301_1997         0x03
#define SCSI3_INQUIRYRSP_2_ANSI_SCSI3               0x04
#define SCSI3_INQUIRYRSP_2_ISOIEC_9316_1995_BITMASK 0x80
#define SCSI3_INQUIRYRSP_3_AERC                     0x80
#define SCSI3_INQUIRYRSP_3_OBSOLETE                 0x40
#define SCSI3_INQUIRYRSP_3_NORMACA                  0x20
#define SCSI3_INQUIRYRSP_3_HISUP                    0x10
#define SCSI3_INQUIRYRSP_3_RESPONSE_DATA_FMT_MASK   0x0F
#define SCSI3_INQUIRYRSP_3_RESPONSE_DATA_FMT_SCSI3  0x02
#define SCSI3_INQUIRYRSP_4_ADDL_LEN_SUBTRACT        0x07
#define SCSI3_INQUIRYRSP_5_SCCS                     0x80
#define SCSI3_INQUIRYRSP_5_RESERVED                 0x7F
#define SCSI3_INQUIRYRSP_6_MISC_CTL1_BQUE           0x80
#define SCSI3_INQUIRYRSP_6_MISC_CTL1_ENCSERV        0x40
#define SCSI3_INQUIRYRSP_6_MISC_CTL1_VS             0x20
#define SCSI3_INQUIRYRSP_6_MISC_CTL1_MULTIP         0x10
#define SCSI3_INQUIRYRSP_6_MISC_CTL1_MCHNGR         0x08
#define SCSI3_INQUIRYRSP_6_MISC_CTL1_Obsolete1      0x04
#define SCSI3_INQUIRYRSP_6_MISC_CTL1_Obsolete2      0x02
#define SCSI3_INQUIRYRSP_6_MISC_CTL1_ADDR16         0x01
#define SCSI3_INQUIRTRSP_7_MISC_CTL2_RELADR         0x80
#define SCSI3_INQUIRTRSP_7_MISC_CTL2_WBUS32         0x40
#define SCSI3_INQUIRTRSP_7_MISC_CTL2_WBUS16         0x20
#define SCSI3_INQUIRTRSP_7_MISC_CTL2_SYNC           0x10
#define SCSI3_INQUIRTRSP_7_MISC_CTL2_LINKED         0x08
#define SCSI3_INQUIRTRSP_7_MISC_CTL2_RESERVED       0x04
#define SCSI3_INQUIRTRSP_7_MISC_CTL2_CMD_Q_SUPPORT  0x02
#define SCSI3_INQUIRTRSP_7_MISC_CTL2_SOFT_RESET     0x01

/*
 *      Structure definition for SCSI Inquiry Data
 *
 *  NOTE: The following structure is 96 bytes in size
 *      iff USE_SCSI_COMPLETE_INQDATA IS defined above (i.e. w/ "#define").
 *      If USE_SCSI_COMPLETE_INQDATA is NOT defined above (i.e. w/ "#undef")
 *      then the following structure is only 36 bytes in size.
 *  THE CHOICE IS YOURS!
 */
typedef struct SCSI_Inquiry_Data
{
#ifdef USE_SCSI_COMPLETE_INQDATA
    U8    InqByte[SCSI_MAX_INQUIRY_BYTES];
#else
    U8    InqByte[SCSI_STD_INQUIRY_BYTES];
#endif

/*
 * the following structure works only for little-endian (Intel,
 * LSB first (1234) byte order) systems with 4-byte ints.
 *
        U32   Periph_Device_Type    : 5,
               Periph_Qualifier      : 3,
               Device_Type_Modifier  : 7,
               Removable_Media       : 1,
               ANSI_Version          : 3,
               ECMA_Version          : 3,
               ISO_Version           : 2,
               Response_Data_Format  : 4,
               reserved_0            : 3,
               AERC                  : 1  ;
        U32   Additional_Length     : 8,
               reserved_1            :16,
               SftReset              : 1,
               CmdQue                : 1,
               reserved_2            : 1,
               Linked                : 1,
               Sync                  : 1,
               WBus16                : 1,
               WBus32                : 1,
               RelAdr                : 1  ;
        U8  Vendor_ID[8];
        U8  Product_ID[16];
        U8  Revision_Level [4];
#ifdef USE_SCSI_COMPLETE_INQDATA
        U8  Vendor_Specific[20];
        U8  reserved_3[40];
#endif
 *
 */

} SCSI_Inquiry_Data_t;

#define INQ_PERIPHINFO_BYTE            0
#define   INQ_Periph_Qualifier_MASK      0xe0
#define   INQ_Periph_Device_Type_MASK    0x1f

#define INQ_Peripheral_Qualifier(inqp)  (int)((*(U8*)((U8*)(inqp)+INQ_PERIPHINFO_BYTE) & INQ_Periph_Qualifier_MASK) >> 5)
#define INQ_Peripheral_Device_Type(inqp)  (int)(*(U8*)((U8*)(inqp)+INQ_PERIPHINFO_BYTE) & INQ_Periph_Device_Type_MASK)


#define INQ_DEVTYPEMOD_BYTE            1
#define   INQ_RMB_BIT                    0x80
#define   INQ_Device_Type_Modifier_MASK  0x7f

#define INQ_Removable_Medium(inqp)  (int)(*(U8*)((U8*)(inqp)+INQ_DEVTYPEMOD_BYTE) & INQ_RMB_BIT)
#define INQ_Device_Type_Modifier(inqp)  (int)(*(U8*)((U8*)(inqp)+INQ_DEVTYPEMOD_BYTE) & INQ_Device_Type_Modifier_MASK)


#define INQ_VERSIONINFO_BYTE           2
#define   INQ_ISO_Version_MASK           0xc0
#define   INQ_ECMA_Version_MASK          0x38
#define   INQ_ANSI_Version_MASK          0x07

#define INQ_ISO_Version(inqp)  (int)(*(U8*)((U8*)(inqp)+INQ_VERSIONINFO_BYTE) & INQ_ISO_Version_MASK)
#define INQ_ECMA_Version(inqp)  (int)(*(U8*)((U8*)(inqp)+INQ_VERSIONINFO_BYTE) & INQ_ECMA_Version_MASK)
#define INQ_ANSI_Version(inqp)  (int)(*(U8*)((U8*)(inqp)+INQ_VERSIONINFO_BYTE) & INQ_ANSI_Version_MASK)


#define INQ_BYTE3                      3
#define   INQ_AERC_BIT                   0x80
#define   INQ_TrmTsk_BIT                 0x40
#define   INQ_NormACA_BIT                0x20
#define   INQ_RDF_MASK                   0x0F

#define INQ_AER_Capable(inqp)  (int)(*(U8*)((U8*)(inqp)+INQ_BYTE3) & INQ_AERC_BIT)
#define INQ_TrmTsk(inqp)  (int)(*(U8*)((U8*)(inqp)+INQ_BYTE3) & INQ_TrmTsk_BIT)
#define INQ_NormACA(inqp)  (int)(*(U8*)((U8*)(inqp)+INQ_BYTE3) & INQ_NormACA_BIT)
#define INQ_Response_Data_Format(inqp)  (int)(*(U8*)((U8*)(inqp)+INQ_BYTE3) & INQ_RDF_MASK)

#define SCSI_INQUIRY_ADDITIONAL_LENGTH  4

#define INQ_CAPABILITY_BYTE            7
#define   INQ_RelAdr_BIT                 0x80
#define   INQ_WBus32_BIT                 0x40
#define   INQ_WBus16_BIT                 0x20
#define   INQ_Sync_BIT                   0x10
#define   INQ_Linked_BIT                 0x08
  /*      INQ_Reserved BIT               0x40 */
#define   INQ_CmdQue_BIT                 0x02
#define   INQ_SftRe_BIT                  0x01

#define IS_RelAdr_DEV(inqp)  (int)(*(U8*)((U8*)(inqp)+INQ_CAPABILITY_BYTE) & INQ_RelAdr_BIT)
#define IS_WBus32_DEV(inqp)  (int)(*(U8*)((U8*)(inqp)+INQ_CAPABILITY_BYTE) & INQ_WBus32_BIT)
#define IS_WBus16_DEV(inqp)  (int)(*(U8*)((U8*)(inqp)+INQ_CAPABILITY_BYTE) & INQ_WBus16_BIT)
#define IS_Sync_DEV(inqp)  (int)(*(U8*)((U8*)(inqp)+INQ_CAPABILITY_BYTE) & INQ_Sync_BIT)
#define IS_Linked_DEV(inqp)  (int)(*(U8*)((U8*)(inqp)+INQ_CAPABILITY_BYTE) & INQ_Linked_BIT)
#define IS_CmdQue_DEV(inqp)  (int)(*(U8*)((U8*)(inqp)+INQ_CAPABILITY_BYTE) & INQ_CmdQue_BIT)
#define IS_SftRe_DEV(inqp)  (int)(*(U8*)((U8*)(inqp)+INQ_CAPABILITY_BYTE) & INQ_SftRe_BIT)

#define INQ_Width_BITS  (INQ_WBus32_BIT | INQ_WBus16_BIT)
#define IS_Wide_DEV(inqp)  (int)(*(U8*)((U8*)(inqp)+INQ_CAPABILITY_BYTE) & INQ_Width_BITS)


/*
 *      SCSI peripheral device types
 */
#define SCSI_TYPE_DAD               0x00  /* Direct Access Device */
#define SCSI_TYPE_SAD               0x01  /* Sequential Access Device */
#define SCSI_TYPE_TAPE              SCSI_TYPE_SAD
#define SCSI_TYPE_PRT               0x02  /* Printer */
#define SCSI_TYPE_PROC              0x03  /* Processor */
#define SCSI_TYPE_WORM              0x04
#define SCSI_TYPE_CDROM             0x05
#define SCSI_TYPE_SCAN              0x06  /* Scanner */
#define SCSI_TYPE_OPTICAL           0x07  /* Magneto/Optical */
#define SCSI_TYPE_CHANGER           0x08
#define SCSI_TYPE_COMM              0x09  /* Communications device */
#define SCSI_TYPE_UNKNOWN           0x1f
#define SCSI_TYPE_UNCONFIGURED_LUN  0x7f

#define SCSI_TYPE_MAX_KNOWN         SCSI_TYPE_COMM

/*
 *      Peripheral Qualifiers
 */
#define DEVICE_PRESENT     0x00
#define LUN_NOT_PRESENT    0x01
#define LUN_NOT_SUPPORTED  0x03

/*
 *      ANSI Versions
 */
#define SCSI_1  0x01
#define SCSI_2  0x02


typedef struct
{
    U8  OpCode;
    U8  LunDbd;
    U8  PageControlCode;
    U8  Reserved;
    U8  AllocationLength;
    U8  ControlByte;
} SCSI3_ModeSense6CDB_t;

#define SCSI3_MODESENSE6CDB_DISABLE_BLOCK_DESCRIPTORS   0x08
#define SCSI3_MODESENSE6CDB_PAGE_CONTROL_MASK           0xC0
#define SCSI3_MODESENSE6CDB_PAGE_CONTROL_CURRENT        0x00
#define SCSI3_MODESENSE6CDB_PAGE_CONTROL_CHANGE_MASK    0x40
#define SCSI3_MODESENSE6CDB_PAGE_CONTROL_DEFAULTS       0x80
#define SCSI3_MODESENSE6CDB_PAGE_CONTROL_SAVED          0xC0
#define SCSI3_MODESENSE6CDB_PAGE_CODE_MASK              0x3F
#define SCSI3_MODESENSE6CDB_PAGE_CODE_READWRITEERROR    0x01
#define SCSI3_MODESENSE6CDB_PAGE_CODE_DISC_RECONN       0x02
#define SCSI3_MODESENSE6CDB_PAGE_CODE_FORMAT_DEV        0x03
#define SCSI3_MODESENSE6CDB_PAGE_CODE_RIGID_DISK        0x04
#define SCSI3_MODESENSE6CDB_PAGE_CODE_FLEXIBLE_DISK     0x05
#define SCSI3_MODESENSE6CDB_PAGE_CODE_VERIFY_ERROR_RECV 0x07
#define SCSI3_MODESENSE6CDB_PAGE_CODE_CACHING           0x08
#define SCSI3_MODESENSE6CDB_PAGE_CODE_PERIPH_DEVICE     0x09
#define SCSI3_MODESENSE6CDB_PAGE_CODE_CONTROL_MODE      0x0A
#define SCSI3_MODESENSE6CDB_PAGE_CODE_MEDIUM_TYPES      0x0B
#define SCSI3_MODESENSE6CDB_PAGE_CODE_NOTCH_N_PARTITION 0x0C
#define SCSI3_MODESENSE6CDB_PAGE_CODE_PS_LOGICAL_UNIT   0x18
#define SCSI3_MODESENSE6CDB_PAGE_CODE_PS_PORT           0x19
#define SCSI3_MODESENSE6CDB_PAGE_CODE_INF_EX_CTL        0x1C
#define SCSI3_MODESENSE6CDB_PAGE_CODE_ALL_PAGES         0x3F

#define SCSI3_MODESENSE6CDB_SUBPAGE_CODE_PAGE_0         0x00
#define SCSI3_MODESENSE6CDB_SUBPAGE_CODE_ALL_SUBPAGES   0xFF

#define SAS_MODEPAGE_19_SUBPAGE_PHY_CONTROL_DISCOVER    0x01
#define SAS_MODEPAGE_19_SUBPAGE_SHARED_PORT_CONTROL     0x02
#define SAS_MODEPAGE_19_SUBPAGE_ENHANCED_PHY_CONTROL    0x03


#define SCSI3_MODESENSE_MEDIUM_TYPE_DEFAULT             0x00

#define SCSI3_MODESENSE_DEFAULT_DEV_SPECIFIC_PARAM      0x00
#define SCSI3_MODESENSE_DEFAULT_BLOCK_DESC_LENGTH       0x00
#define SCSI3_MODESENSE_DEFAULT_LONGLBA                 0x0

typedef struct
{
    U8  OpCode;
    U8  PgFmtSavePg;
    U16 Reserved;
    U8  ParamListLength;
    U8  ControlByte;
} SCSI3_ModeSelect6CDB_t;

#define SCSI3_MODESELECT6CDB_PFSP_STD_PG_FORMAT         0x10
#define SCSI3_MODESELECT6CDB_PFSP_SAVE_PAGE             0x01

typedef struct
{
    U8  Length;
    U8  MediumType;
    U8  DeviceSpecific;
    U8  BlockDesriptorLength;
} SCSI3_ModeSenseResponseHeader_t;


#define SCSI3_MODE_READWRITEERROR_PAGELENGTH            0x0C
#define SCSI3_MODE_DISC_RECONN_PAGELENGTH               0x10
#define SCSI3_MODE_FORMAT_DEV_PAGELENGTH                0x18
#define SCSI3_MODE_RIGID_DISK_PAGELENGTH                0x18
#define SCSI3_MODE_CACHING_PAGELENGTH                   0x14

typedef struct
{
    U8  PageCode;
    U8  PageLength;
    U8  Enables;
    U8  RetentionPriority;
    /*
     * NOTE: The following will be BIG endian coming into chip
     */
    U16 DisablePrefetchTransferLength;
    U16 MinPrefetch;
    U16 MaxPrefetch;
    U16 MaxPrefetchCeiling;
    U8  Flags;
    U8  NumCacheSegments;
    U16 CacheSegmentSize;
    U8  Reserved;
    U8  NonCacheSegmentSize[3];
} SCSI3_ModeSense6CachePage_t;

#define SCSI3_MODEPAGE_CACHE_PAGECODE_SAVABLE   0x80
#define SCSI3_MODEPAGE_CACHE_PAGECODE_RESERVED  0x40
#define SCSI3_MODEPAGE_CACHE_PAGECODE_MASK      0x3F

#define SCSI3_MODEPAGE_CACHE_ENABLES_INIT_CTL   0x80
#define SCSI3_MODEPAGE_CACHE_ENABLES_ABPF       0x40
#define SCSI3_MODEPAGE_CACHE_ENABLES_CAP        0x20
#define SCSI3_MODEPAGE_CACHE_ENABLES_DISC       0x10
#define SCSI3_MODEPAGE_CACHE_ENABLES_SIZE       0x08
#define SCSI3_MODEPAGE_CACHE_ENABLES_WRITE_CE   0x04 /* SCSI-2 */
#define SCSI3_MODEPAGE_CACHE_ENABLES_MULT_FACT  0x02 /* SCSI-2 */
#define SCSI3_MODEPAGE_CACHE_ENABLES_READ_C_DIS 0x01 /* SCSI-2 */

#define SCSI3_MODEPAGE_CACHE_RETPRIORITY_READ   0xF0
#define SCSI3_MODEPAGE_CACHE_RETPRIORITY_READ_SH 4
#define SCSI3_MODEPAGE_CACHE_RETPRIORITY_WRITE  0x0F
#define SCSI3_MODEPAGE_CACHE_RETPRIORITY_NONE   0x0
#define SCSI3_MODEPAGE_CACHE_RETPRIORITY_CMD_LO 0x1 /* command data has low priority */
#define SCSI3_MODEPAGE_CACHE_RETPRIORITY_CMD_HI 0xF /* command data has high priority */

#define SCSI3_MODEPAGE_CACHE_FLAGS_FORCE_SEQ_WR 0x80
#define SCSI3_MODEPAGE_CACHE_FLAGS_LOGBBLK_CSS  0x40
#define SCSI3_MODEPAGE_CACHE_FLAGS_DIS_READ_AHD 0x20
#define SCSI3_MODEPAGE_CACHE_FLAGS_VENDOR_SPEC  0x18
#define SCSI3_MODEPAGE_CACHE_FLAGS_RESERVED     0x07


typedef struct
{
    SCSI3_ModeSenseResponseHeader_t Header;
    SCSI3_ModeSense6CachePage_t     Mode6CachePage;
} SCSI3_Mode6CacheResponseWOBlock_t;



#define SCSI_MAX_SENSE_BYTES  255
#define SCSI_STD_SENSE_BYTES   18
#define SCSI_PAD_SENSE_BYTES      (SCSI_MAX_SENSE_BYTES - SCSI_STD_SENSE_BYTES)

typedef struct
{
    U8  PageCode;
    U8  PageLength;
    U8  Enables;
    U8  SmartMode;
    U8  IntervalTimer[2];
    U8  ReportCount[2];
} SCSI3_ModeSense6InformExCtlPage_t;

#define SCSI3_MODEPAGE_INFEX_ENABLE_LOGERR      0x01    /* Vendor specific logging */
#define SCSI3_MODEPAGE_INFEX_ENABLE_RESERVED1   0x02
#define SCSI3_MODEPAGE_INFEX_ENABLE_TEST        0x04
#define SCSI3_MODEPAGE_INFEX_ENABLE_DEXCPT      0x08    /* Disable Exceptions */
#define SCSI3_MODEPAGE_INFEX_ENABLE_EWASC       0x10    /* Enable WARNING */
#define SCSI3_MODEPAGE_INFEX_ENABLE_EBF         0x20    /* Enable background functions */
#define SCSI3_MODEPAGE_INFEX_ENABLE_RESERVED2   0x40
#define SCSI3_MODEPAGE_INFEX_ENABLE_PERF        0x80    /* Desire performance */


#define SCSI3_MODEPAGE_INFEX_SMARTMODE_MASK     0x0F
#define SCSI3_MODEPAGE_INFEX_SMARTMODE_OFF      0x00
#define SCSI3_MODEPAGE_INFEX_SMARTMODE_ASYNC    0x01
#define SCSI3_MODEPAGE_INFEX_SMARTMODE_UNITATT  0x02
#define SCSI3_MODEPAGE_INFEX_SMARTMODE_CONDITIONAL 0x03
#define SCSI3_MODEPAGE_INFEX_SMARTMODE_UNCOND   0x04
#define SCSI3_MODEPAGE_INFEX_SMARTMODE_NOSENSE  0x05
#define SCSI3_MODEPAGE_INFEX_SMARTMODE_ONREQ    0x06
#define SCSI3_MODEPAGE_INFEX_SMARTMODE_RESERVED 0xF0

#define SCSI3_MODEPAGE_INFEX_TIMER_100MS        0x0001
#define SCSI3_MODEPAGE_INFEX_TIMER_VENDOR1      0x0000
#define SCSI3_MODEPAGE_INFEX_TIMER_VENDOR2      0xFFFF

#define SCSI3_MODEPAGE_INFEX_COUNT_INFINITY     0x0000

typedef struct
{
    SCSI3_ModeSenseResponseHeader_t     Header;
    SCSI3_ModeSense6InformExCtlPage_t   Mode6InFexPage;
} SCSI3_Mode6InFexResponseWOBlock_t;

/*
 *    Statuses
 */
#define SCSI3_STS_GOOD                        0x00
#define SCSI3_STS_CHECK_CONDITION             0x02
#define SCSI3_STS_CONDITION_MET               0x04
#define SCSI3_STS_BUSY                        0x08
#define SCSI3_STS_INTERMEDIATE                0x10
#define SCSI3_STS_INTERMEDIATE_CONDITION_MET  0x14
#define SCSI3_STS_RESERVATION_CONFLICT        0x18
#define SCSI3_STS_COMMAND_TERMINATED          0x22
#define SCSI3_STS_TASK_SET_FULL               0x28
#define SCSI3_STS_QUEUE_FULL                  0x28
#define SCSI3_STS_ACA_ACTIVE                  0x30

#define SCSI3_STS_VALID_MASK                  0x3e


/** Following status are mainly valid for Task Management Frames
 *   Task set full as per sam3
 *   SSP Frame Invalid
 *   Invalid LUN received
 *   Task Mgt function not supported
 *   Task Mgt processing complete
 *   Task Mgt processing success
 *   Task Mgt function Failed
 *
 */
#define SCSI3_STS_TM_INVALID_FRAME      (SCSI3_STS_VALID_MASK + 1)
#define SCSI3_STS_INVALID_LUN           (SCSI3_STS_VALID_MASK + 2)
#define SCSI3_STS_TM_FUNCTN_NOT_SUPPRTD (SCSI3_STS_VALID_MASK + 3)
#define SCSI3_STS_TM_COMPLETE           (SCSI3_STS_VALID_MASK + 4)
#define SCSI3_STS_TM_SUCCEEDED          (SCSI3_STS_VALID_MASK + 5)
#define SCSI3_STS_TM_FAILED             (SCSI3_STS_VALID_MASK + 6)

#define SCSI_STATUS(x)  ((x) & SCSI3_STS_VALID_MASK)

#undef USE_SCSI_COMPLETE_SENSE
/*
 *      Structure definition for SCSI Sense Data
 *
 *  NOTE: The following structure is 255 bytes in size
 *      iiff USE_SCSI_COMPLETE_SENSE IS defined above (i.e. w/ "#define").
 *      If USE_SCSI_COMPLETE_SENSE is NOT defined above (i.e. w/ "#undef")
 *      then the following structure is only 19 bytes in size.
 *  THE CHOICE IS YOURS!
 *
 */
typedef struct SCSI_Sense_Data
{
#ifdef USE_SCSI_COMPLETE_SENSE
    U8    SenseByte[SCSI_MAX_SENSE_BYTES];
#else
    U8    SenseByte[SCSI_STD_SENSE_BYTES];
#endif
} SCSI_Sense_Data_t;


/* Macro defines for sense data descriptor responce codes. (SPC-4)*/
#define SCSI_SENSE_DATA_FORM_CURR_FIXED   0x70
#define SCSI_SENSE_DATA_FORM_DEFF_FIXED   0x71
#define SCSI_SENSE_DATA_FORM_CURR_DESC    0x72
#define SCSI_SENSE_DATA_FORM_DEFF_DESC    0x73
#define SCSI_SENSE_DATA_FORM_VEND_SPEC    0x7F

/* Maxmum value additional sense data length. */
#define SCSI_SENSE_DATA_MAX_ASL           244


/** Descriptor Format Sense Data Header (SPC-4) */
typedef struct _SCSI_DESC_FORM_SENSE_DATA
{
    /** Response code. */
    U8 RespCode         :7;                /* 0x00 */
    U8 Reserved0Bit7    :1;
    /** Sense key. */
    U8 SenseKey         :4;                /* 0x01 */
    U8 Reserved1Bits4_7 :4;
    /** Additional Sense key. */
    U8 ASC;                                /* 0x02 */
    /** Additional Sense key qualifier. */
    U8 ASCQ;                               /* 0x03 */
    U8 Reserved4Bits0_6 :7;                /* 0x04 */
    /** Sense data overflow. */
    U8 SdatOvfl         :1;
    U8 Reserved5[2];                       /* 0x05 - 0x06 */
    /** Additional sense data length. */
    U8 AddSenseLength;                     /* 0x07 */

    /* A list of descriptors follows after above header elements. */
}SCSI_DESC_FORM_SENSE_DATA, *PTR_SCSI_DESC_FORM_SENSE_DATA;

/* Macro defines for sense data descriptor types. (SPC-4)*/
#define SCSI_SENSE_DATA_DESC_INFORMATION   0x00
#define SCSI_SENSE_DATA_DESC_SK_SPECIFIC   0x02
#define SCSI_SENSE_DATA_DESC_DAB_DEVICE    0x0D
#define SCSI_SENSE_DATA_DESC_VNDR_SPFC_MIN 0x80
#define SCSI_SENSE_DATA_DESC_VNDR_SPFC_MAX 0xFF

/* Offset of Sense Key Specific data in the descriptor. */
#define SCSI_SENSE_DATA_DESC_SK_SPEC_OFFSET 4

/** Sense Data Individual Descriptor Header (SPC-4) */
typedef struct _SCSI_SENSE_DATA_DESC_HDR
{
    /** Sense data descriptor type. */
    U8 DescType;           /* 0x00 */
    /** Length of sense data descriptor specific bytes that follows.*/
    U8 AddDescLength;      /* 0x01 */
    /* A sense data descriptor specific
     * bytes follows after above header elements.
     */
}SCSI_SENSE_DATA_DESC_HDR, *PTR_SCSI_SENSE_DATA_DESC_HDR;

/* Enable additional 2 byte sense key specific data. */
#define FULL_SCSI3_SENSE_DATA_REQUIRED

typedef struct SCSI3_Sense_Data
{
    U8  ErrorCode;                /* 0x00 */
    U8  SegmentNumber;            /* 0x01 */
    U8  SenseKey;                 /* 0x02 */
    U8  InformationMSB;           /* 0x03 - LBA or difference req-actual len or blks */
    U8  InformationByte2;         /* 0x04 */
    U8  InformationByte1;         /* 0x05 */
    U8  InformationLSB;           /* 0x06 */
    U8  AdditionalLength;         /* 0x07 - Sense Length minus 7 */
    U32 CommandSpecificInfo;      /* 0x08 - 0x0b */
    U8  ASC;                      /* 0x0c */
    U8  ASCQ;                     /* 0x0d */
    U8  FieldReplaceableUnitCode; /* 0x0e */
    U8  SenseKeySpecific;         /* 0x0f */
#ifdef FULL_SCSI3_SENSE_DATA_REQUIRED
    U16 SenseKeySpecificData;     /* 0x10 - 0x11  */
#ifdef USE_SCSI_COMPLETE_SENSE
    U8  AdditionalSenseData[SCSI_PAD_SENSE_BYTES];
#else
    U8  AdditionalSenseData[1];
#endif
#endif // FULL_SCSI3_SENSE_DATA_REQUIRED
} SCSI3_Sense_Data_t;

#define SD_ERRCODE_BYTE                  0
#define   SD_Valid_BIT                   0x80
#define   SD_Error_Code_MASK             0x7f
#define   SCSI3_ERRCODE_VALID_BIT        0x80
#define   SCSI3_ERRCODE_CURRENT_ERRORS   0x70
#define   SCSI3_ERRCODE_DEFERRED_ERRORS  0x71
#define SD_Valid(sdp)       (int)(*(U8*)((U8*)(sdp)+SD_ERRCODE_BYTE) & SD_Valid_BIT)
#define SD_Error_Code(sdp)  (int)(*(U8*)((U8*)(sdp)+SD_ERRCODE_BYTE) & SD_Error_Code_MASK)


#define SD_SEGNUM_BYTE                 1
#define SD_Segment_Number(sdp)  (int)(*(U8*)((U8*)(sdp)+SD_SEGNUM_BYTE))


#define SD_SENSEKEY_BYTE               2
#define   SD_Filemark_BIT                0x80
#define   SD_EOM_BIT                     0x40
#define   SD_ILI_BIT                     0x20
#define   SD_Sense_Key_MASK              0x0f
#define   SCSI3_SENSEKEY_FILEMARK        0x80
#define   SCSI3_SENSEKEY_EOM_BIT         0x40
#define   SCSI3_SENSEKEY_ILI_BIT         0x20
#define   SCSI3_SENSEKEY_MASK            0x0F
/*  Legacy SCSI Sense Key Definitons */
#define SK_NO_SENSE         0x00
#define SK_RECOVERED_ERROR  0x01
#define SK_NOT_READY        0x02
#define SK_MEDIUM_ERROR     0x03
#define SK_HARDWARE_ERROR   0x04
#define SK_ILLEGAL_REQUEST  0x05
#define SK_UNIT_ATTENTION   0x06
#define SK_DATA_PROTECT     0x07
#define SK_BLANK_CHECK      0x08
#define SK_VENDOR_SPECIFIC  0x09
#define SK_COPY_ABORTED     0x0a
#define SK_ABORTED_COMMAND  0x0b
#define SK_EQUAL            0x0c
#define SK_VOLUME_OVERFLOW  0x0d
#define SK_MISCOMPARE       0x0e
#define SK_RESERVED         0x0f
/* filename/member Sense Key format defines */
#define   SCSI3_SENSEKEY_NO_SENSE        0x00
#define   SCSI3_SENSEKEY_RECOVERED_ERROR 0x01
#define   SCSI3_SENSEKEY_NOT_READY       0x02
#define   SCSI3_SENSEKEY_MEDIUM_ERROR    0x03
#define   SCSI3_SENSEKEY_HARDWARE_ERROR  0x04
#define   SCSI3_SENSEKEY_ILLEGAL_REQUEST 0x05
#define   SCSI3_SENSEKEY_UNIT_ATTENTION  0x06
#define   SCSI3_SENSEKEY_DATA_PROTECT    0x07
#define   SCSI3_SENSEKEY_BLANK_CHECK     0x08
#define   SCSI3_SENSEKEY_VENDOR_SPECIFIC 0x09
#define   SCSI3_SENSEKEY_COPY_ABORTED    0x0A
#define   SCSI3_SENSEKEY_ABORTED_COMMAND 0x0B
#define   SCSI3_SENSEKEY_OBSOLETE        0x0C
#define   SCSI3_SENSEKEY_VOLUME_OVERFLOW 0x0D
#define   SCSI3_SENSEKEY_MISCOMPARE      0x0E
#define   SCSI3_SENSEKEY_RESERVED        0x0F
#define SD_Filemark(sdp)   (int)(*(U8*)((U8*)(sdp)+SD_SENSEKEY_BYTE) & SD_Filemark_BIT)
#define SD_EOM(sdp)        (int)(*(U8*)((U8*)(sdp)+SD_SENSEKEY_BYTE) & SD_EOM_BIT)
#define SD_ILI(sdp)        (int)(*(U8*)((U8*)(sdp)+SD_SENSEKEY_BYTE) & SD_ILI_BIT)
#define SD_Sense_Key(sdp)  (int)(*(U8*)((U8*)(sdp)+SD_SENSEKEY_BYTE) & SD_Sense_Key_MASK)


#define SD_INFO3_BYTE                  3
#define SD_INFO2_BYTE                  4
#define SD_INFO1_BYTE                  5
#define SD_INFO0_BYTE                  6
#define SD_Information3(sdp)  (int)(*(U8*)((U8*)(sdp)+SD_INFO3_BYTE))
#define SD_Information2(sdp)  (int)(*(U8*)((U8*)(sdp)+SD_INFO2_BYTE))
#define SD_Information1(sdp)  (int)(*(U8*)((U8*)(sdp)+SD_INFO1_BYTE))
#define SD_Information0(sdp)  (int)(*(U8*)((U8*)(sdp)+SD_INFO0_BYTE))
#define SCSI3_INFORMATION_GET(pSense)                       \
            (                                               \
                ((U32)((pSense)->InformationMSB  ) << 24) | \
                ((U32)((pSense)->InformationByte2) << 16) | \
                ((U32)((pSense)->InformationByte1) <<  8) | \
                ((U32)((pSense)->InformationLSB  )      )   \
            )
#define SCSI3_INFORMATION_SET(pSense,Info32)                         \
            {                                                        \
                (pSense)->InformationMSB     = (U8)((Info32) >> 24); \
                (pSense)->InformationByte2   = (U8)((Info32) >> 16); \
                (pSense)->InformationByte1   = (U8)((Info32) >>  8); \
                (pSense)->InformationLSB     = (U8)((Info32)      ); \
            }

#define SD_ADDL_LEN_BYTE               7
#define SD_Additional_Sense_Length(sdp)  (int)(*(U8*)((U8*)(sdp)+SD_ADDL_LEN_BYTE))
#define SD_Addl_Sense_Len  SD_Additional_Sense_Length
#define SCSI3_ADDITIONAL_LENGTH_SET(pSense,Length8) (pSense)->AdditionalLength=(Length8)-7



#define SD_CMD_SPECIFIC3_BYTE          8
#define SD_CMD_SPECIFIC2_BYTE          9
#define SD_CMD_SPECIFIC1_BYTE         10
#define SD_CMD_SPECIFIC0_BYTE         11
#define SD_Cmd_Specific_Info3(sdp)  (int)(*(U8*)((U8*)(sdp)+SD_CMD_SPECIFIC3_BYTE))
#define SD_Cmd_Specific_Info2(sdp)  (int)(*(U8*)((U8*)(sdp)+SD_CMD_SPECIFIC2_BYTE))
#define SD_Cmd_Specific_Info1(sdp)  (int)(*(U8*)((U8*)(sdp)+SD_CMD_SPECIFIC1_BYTE))
#define SD_Cmd_Specific_Info0(sdp)  (int)(*(U8*)((U8*)(sdp)+SD_CMD_SPECIFIC0_BYTE))


#define SD_ADDL_SENSE_CODE_BYTE       12
#define SD_Additional_Sense_Code(sdp)  (int)(*(U8*)((U8*)(sdp)+SD_ADDL_SENSE_CODE_BYTE))
#define SD_Addl_Sense_Code  SD_Additional_Sense_Code
#define SD_ASC  SD_Additional_Sense_Code


#define SD_ADDL_SENSE_CODE_QUAL_BYTE  13
#define SD_Additional_Sense_Code_Qualifier(sdp)  (int)(*(U8*)((U8*)(sdp)+SD_ADDL_SENSE_CODE_QUAL_BYTE))
#define SD_Addl_Sense_Code_Qual  SD_Additional_Sense_Code_Qualifier
#define SD_ASCQ  SD_Additional_Sense_Code_Qualifier


#define SD_FIELD_REPL_UNIT_CODE_BYTE  14
#define SD_Field_Replaceable_Unit_Code(sdp)  (int)(*(U8*)((U8*)(sdp)+SD_FIELD_REPL_UNIT_CODE_BYTE))
#define SD_Field_Repl_Unit_Code  SD_Field_Replaceable_Unit_Code
#define SD_FRUC  SD_Field_Replaceable_Unit_Code
#define SD_FRU  SD_Field_Replaceable_Unit_Code

/* SCSI ASC and ASCQ conversions */
#define SCSI_ASC_TO_ASCASCQ(Asc)                ((Asc) << 8)
#define SCSI_ASCASCQ_TO_ASC(AscAscq)            ((AscAscq) >> 8)
#define SCSI_ASCASCQ_TO_ASCQ(AscAscq)           ((AscAscq) & 0x00FF)

/* SCSI ASC defines */
#define SCSI3_ASC_NO_SENSE                      0x00
#define SCSI3_ASC_LOGICAL_UNIT_NOT_READY        0x04
#define SCSI3_ASC_INVALID_COMMAND_OP_CODE       0x20    /* 0x20 0x00 */
#define SCSI3_ASC_ILLEGAL_FUNCTION              0x22    /* 0x22 0x00 */
#define SCSI3_ASC_INVALID_FIELD_IN_CDB          0x24    /* 0x24 0x00 */
#define SCSI3_ASC_LOGICAL_UNIT_NOT_SUPPORTED    0x25    /* 0x25 0x00 */
#define SCSI3_ASC_INVALID_FIELD_IN_PARAM_LIST   0x26    /* 0x26 0x00 */
#define SCSI3_ASC_POWER_ON_OR_BUS_RESET         0x29    /* 0x29 0x00 */
#define SCSI3_ASC_COMMAND_SEQUENCE_ERROR        0x2C    /* 0x2C 0x00 */
#define SCSI3_ASC_SAVING_PARAMS_NOT_SUPPORTED   0x39    /* 0x39 0x00 */
#define SCSI3_ASC_INTERNAL_TARGET_FAILURE       0x44    /* 0x44 0x00 */
#define SCSI3_ASC_INSUFFICIENT_RESOURCES        0x55


#define SCSI3_ASC_IMPENDING_FAILURE             0x5D    /* SMART data */
#define SCSI3_ASC_FAIL_PREDICTION_THRESH_EXCEEDED 0x5D  /* SMART data */

/* SCSI ASCQ defines */
#define SCSI3_ASCQ_MASK                                 0xFF
#define SCSI3_ASCQ_NO_SENSE                             0x00
#define SCSI3_ASCQ_LOGICAL_UNIT_NOT_RDY_BECOMING_READY  0x01
#define SCSI3_ASCQ_LOGICAL_UNIT_NOT_RDY_INIT_CMD_REQ    0x02
#define SCSI3_ASCQ_INSUFFICIENT_RESOURCES               0x03

/* SCSI ASC combined with ASCQ defines */
#define SCSI3_ASC_ASCQ_NO_SENSE                         0x0000  /* 0x00 0x00 */
#define SCSI3_ASC_ASCQ_UNSUPPORTED_ENCLSR_FUNCTION      0x3501  /* 0x35 0x01 */
#define SCSI3_ASC_ASCQ_PWR_ON_OR_BUS_RESET              0x2900  /* 0x29 0x00 */
#define SCSI3_ASC_ASCQ_POWER_ON_OCCURRED                0x2901  /* 0x29 0x01 */
#define SCSI3_ASC_ASCQ_SCSI_BUS_RESET_OCCURRED          0x2902  /* 0x29 0x02 */
#define SCSI3_ASC_ASCQ_BUS_DEV_RESET_FUNC_OCCURRED      0x2903  /* 0x29 0x03 */
#define SCSI3_ASC_ASCQ_DEVICE_INTERNAL_RESET            0x2904  /* 0x29 0x04 */
#define SCSI3_ASC_ASCQ_I_T_NEXUS_LOSS_OCCURRED          0x2907  /* 0x29 0x07 */
#define SCSI3_ASC_ASCQ_TIMESTAMP_CHANGED                0x2A10  /* 0x2A 0x10 */
#define SCSI3_ASC_ASCQ_CMDS_CLEARED_BY_POWER_LOSS       0x2F01  /* 0x2F 0x01 */
#define SCSI3_ASC_ASCQ_MICROCODE_HAS_CHANGED            0x3F01  /* 0x3F 0x01 */
#define SCSI3_ASC_ASCQ_ENCLOSURE_SERVICES_FAILURE       0x3500  /* 0x35 0x00 */
#define SCSI3_ASC_ASCQ_PHY_TEST_FUNCTION_IN_PROGRESS    0x4706  /* 0x47 0x06 */
#define SCSI3_ASC_ASCQ_INITIATOR_RESPONSE_TIMEOUT       0x4B06  /* 0x4b 0x06 */
#define SCSI3_ASC_ASCQ_DIGITAL_SIG_VALIDATION_FAIL      0x7408  /* 0x74 0x08 */


/*
 *  Sense-Key Specific offsets and macros.
 */
#define SD_SKS2_BYTE                  15
#define   SD_SKS_Valid_BIT               0x80
#define   SD_SKS_Cmd_Data_BIT            0x40
#define   SD_SKS_Bit_Ptr_Valid_BIT       0x08
#define   SD_SKS_Bit_Ptr_MASK            0x07
#define   SCSI3_SENSE_KEY_SPECIFIC_VALID                0x80
#define   SCSI3_SENSE_KEY_SPECIFIC_CMD_DATA_BIT         0x40
#define   SCSI3_SENSE_KEY_SPECIFIC_BIT_PTR_Valid_BIT    0x08
#define   SCSI3_SENSE_KEY_SPECIFIC_BIT_PTR_MASK         0x07
#define SD_SKS1_BYTE                  16
#define SD_SKS0_BYTE                  17
#define SD_Sense_Key_Specific_Valid(sdp) \
    (int)(*(U8*)((U8*)(sdp)+SD_SKS2_BYTE) & SD_SKS_Valid_BIT)
#define SD_SKS_Valid  SD_Sense_Key_Specific_Valid
#define SD_SKS_CDB_Error(sdp)  \
    (int)(*(U8*)((U8*)(sdp)+SD_SKS2_BYTE) & SD_SKS_Cmd_Data_BIT)
#define SD_Was_Illegal_Request  SD_SKS_CDB_Error
#define SD_SKS_Bit_Pointer_Valid(sdp)  \
    (int)(*(U8*)((U8*)(sdp)+SD_SKS2_BYTE) & SD_SKS_Bit_Ptr_Valid_BIT)
#define SD_SKS_Bit_Pointer(sdp)  \
    (int)(*(U8*)((U8*)(sdp)+SD_SKS2_BYTE) & SD_SKS_Bit_Ptr_MASK)
#define SD_Field_Pointer(sdp)  \
    (int)( ((U16)(*(U8*)((U8*)(sdp)+SD_SKS1_BYTE)) << 8) \
      + *(U8*)((U8*)(sdp)+SD_SKS0_BYTE) )
#define SD_Bad_Byte  SD_Field_Pointer
#define SD_Actual_Retry_Count  SD_Field_Pointer
#define SD_Progress_Indication  SD_Field_Pointer

/*
 *  Mode Sense Write Protect Mask
 */
#define WRITE_PROTECT_MASK      0X80

/*
 *  Medium Type Codes
 */
#define OPTICAL_DEFAULT                 0x00
#define OPTICAL_READ_ONLY_MEDIUM        0x01
#define OPTICAL_WRITE_ONCE_MEDIUM       0x02
#define OPTICAL_READ_WRITABLE_MEDIUM    0x03
#define OPTICAL_RO_OR_WO_MEDIUM         0x04
#define OPTICAL_RO_OR_RW_MEDIUM         0x05
#define OPTICAL_WO_OR_RW_MEDIUM         0x06



/*
 *    Structure definition for READ6, WRITE6 (6-byte CDB)
 */
typedef struct SCSI_RW6_CDB
{
    U8  OpCode;
    U8  BigEndianLBA[4];
    U8  BigEndianBlockCount;
    U8  Control;
} SCSI_RW6_t;

/* Use the following to mask BigEndianLBA after converting to native 32 bit format */
#define SCSI3_MAX_RW6_LBA  ((U32)0x001fffff)

/*
 *  Structure definition for READ10, WRITE10 (10-byte CDB)
 *
 *    NOTE: ParityCheck bit is applicable only for VERIFY and WRITE VERIFY for
 *    the ADP-92 DAC only.  In the SCSI2 spec. this same bit is defined as a
 *    FUA (forced unit access) bit for READs and WRITEs.  Since this driver
 *    does not use the FUA, this bit is defined as it is used by the ADP-92.
 *    Also, for READ CAPACITY, only the OpCode field is used.
 */
typedef struct SCSI_RW10_CDB
{
    U8  OpCode;
    U8  Reserved1;
    U8  BigEndianLBA[4];
    U8  Reserved2;
    U8  BigEndianBlockCount[2];
    U8  Control;
} SCSI_RW10_t;

#define PARITY_CHECK  0x08    /* parity check bit - byte[1], bit 3 */


typedef struct READ_CAP_CDB
{
    U8  OpCode;
    U8  Flags;
    U8  LBA_MSB;
    U8  LBA_1;
    U8  LBA_2;
    U8  LBA_LSB;
    U8  Reserved;
    U8  Reserved1;
    U8  Reserved2;
    U8  Control;
} SCSI_READ_CAP_CDB_t, *pSCSI_READ_CAP_CDB_t;

#define SCSI3_READ_CAP_FLAG_RELADDR     0x01
#define SCSI3_READ_CAP_FLAG_LONGLBA     0x02

/*
 *  Structure definition for data returned by READ CAPACITY cmd;
 *  READ CAPACITY data
 */
typedef struct READ_CAP_DATA
{
    U32  MaxLBA;
    U32  BlockBytes;
} SCSI_READ_CAP_DATA_t, *pSCSI_READ_CAP_DATA_t;


/*
 *  Structure definition for FORMAT UNIT CDB (6-byte CDB)
 */
typedef struct FORMAT_UNIT
{
    U8  OpCode;
    U8  Reserved1;
    U8  VendorSpecific;
    U16 Interleave;
    U8  Control;
} SCSI_FORMAT_UNIT_t;

/*
 *    Structure definition for REQUEST SENSE (6-byte CDB)
 */
typedef struct REQUEST_SENSE
{
    U8  OpCode;
    U8  Reserved1;
    U8  Reserved2;
    U8  Reserved3;
    U8  AllocLength;
    U8  Control;
} SCSI_REQ_SENSE_t, SCS3_RequestSense_t;

/*
 *  Structure definition for SEND DIAGNOSTIC (6-byte CDB)
 */
typedef struct SEND_DIAGNOSTIC
{
    U8  OpCode;
    U8  Flags;
    U8  Reserved1;
    U8  ParamListLengthMSB;
    U8  ParamListLengthLSB;
    U8  Control;
} SCSI_SEND_DIAG_t;

#define SCSI3_SEND_DIAG_FLAGS_SELF_TEST             0x04
#define SCSI3_SEND_DIAG_FLAGS_SELF_TEST_CODE_MASK   0xE0

/*
 *  Structure definition for READ/WRITE BUFFER (10-byte CDB)
 */

typedef struct READ_WRITE_BUFFER
{
    U8  OpCode;
    U8  Mode;
    U8  BufferID;
    struct
        {
            U8 MSB;
            U8 MiddleByte;
            U8 LSB;
        } BufferOffset;
    struct
        {
            U8 MSB;
            U8 MiddleByte;
            U8 LSB;
        } AllocationLength;
    U8  Control;
}SCSI_READ_WRITE_BUFFER_t;

#define SCSI3_READ_WRITE_BUFFER_MODE_HEADER_AND_DATA    0x00
#define SCSI3_READ_WRITE_BUFFER_MODE_VENDOR_SPECIFIC    0x01
#define SCSI3_READ_WRITE_BUFFER_MODE_DATA               0x02
#define SCSI3_READ_WRITE_BUFFER_MODE_DESCRIPTOR         0x03

/* Write buffer mode defines are derived from SPC-5 table "WRITE
 * BUFFER MODE field" */
/* Mode: Download microcode with no offset, dont-save/save and
 * activate/opt-activate (Single Cmd CDB, Mode - 4/5)
 */
#define SCSI3_WRITE_BUFFER_MODE_NO_OFFSET_NO_SAVE_ACTIVATE      0x04
#define SCSI3_WRITE_BUFFER_MODE_NO_OFFSET_SAVE_OPT_ACTIVATE     0x05

/* Mode: Download microcode with offset, dont-save/save and
 * activate/opt-activate (Mode - 6/7)
 */
#define SCSI3_WRITE_BUFFER_MODE_OFFSET_NO_SAVE_ACTIVATE         0x06
#define SCSI3_WRITE_BUFFER_MODE_OFFSET_SAVE_OPT_ACTIVATE        0x07

/* Mode: Download microcode with offset, save and defer activate/activate
 * deferred microcode (Mode - 0xE/0xF)
 */
#define SCSI3_WRITE_BUFFER_MODE_OFFSET_SAVE_DEFER_ACTIVATE      0x0E
#define SCSI3_WRITE_BUFFER_MODE_ACTIVATE_DEFERRED_MICRO_CODE    0x0F

/*
 *  Structure definition for REPORT LUNS (12-byte CDB)
 */
typedef struct REPORT_LUNS
{
    U8  OpCode;
    U8  Reserved1[5];
    U32 AllocationLength;
    U8  Reserved2;
    U8  Control;
} SCSI_REPORT_LUNS_t, *pSCSI_REPORT_LUNS_t;

    /*
     *  (per-level) LUN information bytes
     */
/*
 *  Following doesn't work on ARMCC compiler
 *  [apparently] because it pads every struct
 *  to be multiple of 4 bytes!
 *  So SCSI_LUN_LEVELS_t winds up being 16
 *  bytes instead of 8!
 *
    typedef struct LUN_INFO
    {
        U8  AddrMethod_plus_LunOrBusNumber;
        U8  LunOrTarget;
    } SCSI_LUN_INFO_t, *pSCSI_LUN_INFO_t;

    typedef struct LUN_LEVELS
    {
        SCSI_LUN_INFO_t  LUN_0;
        SCSI_LUN_INFO_t  LUN_1;
        SCSI_LUN_INFO_t  LUN_2;
        SCSI_LUN_INFO_t  LUN_3;
    } SCSI_LUN_LEVELS_t, *pSCSI_LUN_LEVELS_t;
*/
/*
 *  All 4 levels (8 bytes) of LUN information
 */
typedef struct LUN_LEVELS
{
    U8  LVL1_AddrMethod_plus_LunOrBusNumber;
    U8  LVL1_LunOrTarget;
    U8  LVL2_AddrMethod_plus_LunOrBusNumber;
    U8  LVL2_LunOrTarget;
    U8  LVL3_AddrMethod_plus_LunOrBusNumber;
    U8  LVL3_LunOrTarget;
    U8  LVL4_AddrMethod_plus_LunOrBusNumber;
    U8  LVL4_LunOrTarget;
} SCSI_LUN_LEVELS_t, *pSCSI_LUN_LEVELS_t;

/*
 *  Structure definition for data returned by REPORT LUNS cmd;
 *  LUN reporting parameter list format
 */
typedef struct LUN_REPORT
{
    U32              LunListLength;
    U32              Reserved;
    SCSI_LUN_LEVELS_t  LunInfo[1];
} SCSI_LUN_REPORT_t, *PTR_SCSI_LUN_REPORT_t;

/* Single level LUN structure  */
typedef struct _SCSI_SINGLE_LEVEL_LUN
{
    U8 AddressMethodBusId;
    U8 Lun;
    U8 Reserved[6];
} SCSI_SINGLE_LEVEL_LUN, *PTR_SCSI_SINGLE_LEVEL_LUN;

/* MAINTENANCE IN CDB (12-byte CDB) */
typedef struct _SCSI_MAINTENANCE_IN_CDB
{
    U8 OperationCode;
    U8 ServiceAction : 5;
    U8 MiscCDBInfo1  : 3;
    U8 MiscCDBInfo2[9];
    U8 Control;
} SCSI_MAINTENANCE_IN_CDB, *PTR_SCSI_MAINTENANCE_IN_CDB;

/* TIMESTAMP Origin */
typedef enum _TIMESTAMP_ORIGIN
{
    TS_INITIALIZED_AT_BOOT      = 0x00,
    TS_INITIALIZED_BY_SET_CMD   = 0x02,
    TS_INITIALIZED_BY_OTHER     = 0x03,
} TIMESTAMP_ORIGIN;

/* REPORT TIMESTAMP (MAINTENANCE IN CDB format) */
typedef __packed struct _SCSI_REPORT_TIMESTAMP_CMD
{
    U8 OperationCode;
    U8 ServiceAction : 5;
    U8 Reserved1     : 3;
    U8 Reserved2[4];
    U32 AllocationLength;
    U8 Reserved3;
    U8 Control;
} SCSI_REPORT_TIMESTAMP_CMD, *PTR_SCSI_REPORT_TIMESTAMP_CMD;

/* Parameter Data Length of REPORT TIMESTAMP Response */
#define REPORT_TIMESTAMP_PARAM_DATA_LENGTH  0x000A

/* Response data structure for REPORT TIMESTAMP */
typedef __packed struct _SCSI_REPORT_TIMESTAMP_RESPONSE
{
    U16 TimeStampParamDataLen;
    U8  TimeStampOrigin  : 3;
    U8  Reserved1        : 5;
    U8  Reserved2;
    U8  TimeStamp[6];
    U8  Reserved3[2];
} SCSI_REPORT_TIMESTAMP_RESPONSE, *PTR_SCSI_REPORT_TIMESTAMP_RESPONSE;

/* MAINTENANCE OUT CDB (12-byte CDB) */
typedef struct _SCSI_MAINTENANCE_OUT_CDB
{
    U8 OperationCode;
    U8 ServiceAction : 5;
    U8 MiscCDBInfo1  : 3;
    U8 MiscCDBInfo2[9];
    U8 Control;
} SCSI_MAINTENANCE_OUT_CDB, *PTR_SCSI_MAINTENANCE_OUT_CDB;

/* SET TIMESTAMP (MAINTENANCE OUT CDB format) */
typedef __packed struct _SCSI_SET_TIMESTAMP_CMD
{
    U8  OperationCode;
    U8  ServiceAction  : 5;
    U8  Reserved1      : 3;
    U8  Reserved2[4];
    U32 ParamListLength;
    U8  Reserved3;
    U8  Control;
} SCSI_SET_TIMESTAMP_CMD, *PTR_SCSI_SET_TIMESTAMP_CMD;

/* Parameter Data Length of SET TIMESTAMP parameter list */
#define SET_TIMESTAMP_PARAM_DATA_LENGTH  0x000C

/* Parameter list for SET TIMESTAMP */
typedef struct _SCSI_SET_TIMESTAMP_DATA
{
    U8  Reserved1[4];
    U8  TimeStamp[6];
    U8  Reserved2[2];
} SCSI_SET_TIMESTAMP_DATA, *PTR_SCSI_SET_TIMESTAMP_DATA;

#define MAX_MODE_PARAMETER_LIST_SIZE                  0xFFFF

#define SCSI_MODESENSE_CDB_PAGE_CONTROL_CURRENT          0x0
#define SCSI_MODESENSE_CDB_PAGE_CONTROL_CHANGEABLE       0x1
#define SCSI_MODESENSE_CDB_PAGE_CONTROL_DEFAULTS         0x2
#define SCSI_MODESENSE_CDB_PAGE_CONTROL_SAVED            0x3
#define SCSI_MODESENSE_CDB_PAGE_CODE_MASK                0x3F
#define SCSI_MODESENSE_CDB_PAGE_CODE_ALL_PAGES           0x3F

/* MODE SENSE(6) CDB (6-byte CDB) */
typedef struct _SCSI_MODE_SENSE_6_CDB
{
    U8 OperationCode;
    U8 Reserved1     : 3;
    U8 DBD           : 1; /**< Disable Block Descriptors */
    U8 Reserved2     : 4;
    U8 PageCode      : 6;
    U8 PageControl   : 2;
    U8 SubpageCode;
    U8 AllocationLength;
    U8 Control;
} SCSI_MODE_SENSE_6_CDB, *PTR_SCSI_MODE_SENSE_6_CDB;

/* MODE SELECT(6) CDB (6-byte CDB) */
typedef struct _SCSI_MODE_SELECT_6_CDB
{
    U8 OperationCode;
    U8 SavePages     : 1;
    U8 Reserved1     : 3;
    U8 PageFormat    : 1;
    U8 Reserved2     : 3;
    U8 Reserved3[2];
    U8 ParameterListLength;
    U8 Control;
} SCSI_MODE_SELECT_6_CDB, *PTR_SCSI_MODE_SELECT_6_CDB;

/* MODE SENSE(10) CDB (10-byte CDB) */
typedef struct _SCSI_MODE_SENSE_10_CDB
{
    U8 OperationCode;
    U8 Reserved1     : 3;
    U8 DBD           : 1; /**< Disable Block Descriptors */
    U8 LLBAA         : 1; /**< Long LBA Accepted */
    U8 Reserved2     : 3;
    U8 PageCode      : 6;
    U8 PageControl   : 2;
    U8 SubpageCode;
    U8 Reserved3[3];
    U8 AllocationLength[2];
    U8 Control;
} SCSI_MODE_SENSE_10_CDB, *PTR_SCSI_MODE_SENSE_10_CDB;

/* MODE SELECT(10) CDB (10-byte CDB) */
typedef struct _SCSI_MODE_SELECT_10_CDB
{
    U8 OperationCode;
    U8 SavePages     : 1;
    U8 Reserved1     : 3;
    U8 PageFormat    : 1;
    U8 Reserved2     : 3;
    U8 Reserved3[4];
    U8 Reserved4;
    U8 ParameterListLength[2];
    U8 Control;
} SCSI_MODE_SELECT_10_CDB, *PTR_SCSI_MODE_SELECT_10_CDB;

#define SAS_MODEPAGE_PARAM_GENERIC_SUBPAGEFORMAT_PAGE_0     0x0
#define SAS_MODEPAGE_PARAM_GENERIC_SUBPAGEFORMAT_SUB_PAGE   0x1
#define SAS_MODEPAGE_PARAM_GENERIC_PS                       0x0
#define SAS_MODEPAGE_PARAM_GENERIC_PROTOCOL_IDENT           0x6
#define SAS_MODEPAGE_PARAM_GENERIC_GENERATION_CODE          0x00

#define MODEPAGE_LOGICAL_UNIT_PARAM_PAGE_CODE       0x18
#define MODEPAGE_LOGICAL_UNIT_PARAM_PAGE_LENGTH     0x06

#define MODEPAGE_ENHANCED_PHY_CONTROL_PARAM_DESC_LEN 0x0010

#define MODEPAGE_PS_PORT_PARAM_PAGE_CODE            0x19
#define MODEPAGE_PS_PORT_PARAM_PAGE_LENGTH          0x0E
#define MODEPAGE_PS_PORT_PARAM_READY_LED_MEANING    0x0

/* Maximum value for Reject To Open Limit */
#define MODEPAGE_PS_PORT_PARAM_RTOL_MAX             0xFFFF

/* Transport Layer Reties bit for the
 * SAS Protocol Specific Logical Unit mode page */
#define MODEPAGE_LOGICAL_UNIT_PARAM_TLR             0x0

/* Protocol Specific Logical Unit Mode Page -
 * Page Code 0x18 Subpage 0x00
 */
typedef struct _SAS_MODEPAGE_PROTOCOL_SPECIFIC_LOGICAL_UNIT
{
    U8  PageCode             : 6;       /* 0x00 */
    U8  SubPageFormat        : 1;
    U8  ParamsSavable        : 1;
    U8  PageLength;                     /* 0x01 */
    U8  ProtocolIdent        : 4;       /* 0x02 */
    U8  TportLayerRetries    : 1;
    U8  Reserved02bits5to7   : 3;
    U8  Reserved03;                     /* 0x03 */
    U32 Reserved1;                      /* 0x04 - 0x07 */
} SAS_MODEPAGE_PROTOCOL_SPECIFIC_LOGICAL_UNIT, *PTR_SAS_MODEPAGE_PROTOCOL_SPECIFIC_LOGICAL_UNIT;

/* Protocol Specific Port mode page -
 * Mode Page 0x19 Subpage 0x00
 */
typedef struct _SAS_MODEPAGE_PROTOCOL_SPECIFIC_PORT
{
    U8 PageCode         : 6;            /* 0x00 */
    U8 SubPageFormat    : 1;
    U8 ParamsSavable    : 1;
    U8 PageLength;                      /* 0x01 */
    U8 ProtocolIdentifier   : 4;        /* 0x02 */
    U8 ReadyLedMeaning      : 1;
    U8 BcastAsyncEvent      : 1;
    U8 ContinueAwt          : 1;
    U8 Reserved2bit7        : 1;
    U8 Reserved3;                       /* 0x03 */
    U16 ITNexusLossTime;                /* 0x04 - 0x05 */
    U16 InitRespTimeout;                /* 0x06 - 0x07 */

    /* From SPL3r04:
     * The REJECT TO OPEN LIMIT field contains the minimum time, in 10 us increments,
     * that the SSP target port shall wait to establish a connection request with an
     * initiator port on an I_T nexus after receiving an OPEN_REJECT (RETRY),
     * OPEN_REJECT (RESERVED CONTINUE 0), or OPEN_REJECT (RESERVED CONTINUE 1).
     * This value may be rounded as defined in SPC-4. A REJECT TO OPEN LIMIT field
     * set to 0000h indicates that the minimum time is vendor specific. This minimum
     * time is enforced by the port layer (see 7.2.3).
     */
    U16 RejectToOpenLimit;              /* 0x08 - 0x09 */

    U16 Reserved0A;                     /* 0x0A - 0x0B */
    U32 Reserved0C;                     /* 0x0C - 0x0F */
} SAS_MODEPAGE_PROTOCOL_SPECIFIC_PORT, *PTR_SAS_MODEPAGE_PROTOCOL_SPECIFIC_PORT;

/* SAS Phy Mode Descriptor
 * for use in Phy Control and Discover mode page (PC=0x19 SPC=0x01)
 */
typedef struct _SAS_PHY_MODE_DESCRIPTOR
{
    U8    Reserved00;                               /* 0x00 */
    U8    PhyIdentifier;                            /* 0x01 */
    U16   Reserved02;                               /* 0x02 - 0x03 */

    U8    AttachedReason       : 4;                 /* 0x04 */
    U8    AttachedDeviceType   : 3;
    U8    Reserved04Bits07to07 : 1;

    U8    NegotiatedLogicalLinkRate : 4;            /* 0x05 */

    /* The REASON field indicates the reason for the last reset of the phy.
     * It is the value of the REASON field transmitted in the IDENTIFY
     * address frame during the identification sequence.
     */
    U8    Reason                    : 4;

    U8    Reserved06Bits00to00 : 1;                 /* 0x06 */
    U8    AttachedSmpInitiator : 1;
    U8    AttachedStpInitiator : 1;
    U8    AttachedSspInitiator : 1;
    U8    Reserved06Bits04to07 : 4;

    U8    Reserved07Bits00to00     : 1;             /* 0x07 */
    U8    AttachedSmpTarget        : 1;
    U8    AttachedStpTarget        : 1;
    U8    AttachedSspTarget        : 1;
    U8    Reserved07Bits04to07     : 4;

    U32   SasAddressHigh;                           /* 0x08 - 0x0B */
    U32   SasAddressLow;                            /* 0x0C - 0x0F */
    U32   AttachedSasAddressHigh;                   /* 0x10 - 0x13 */
    U32   AttachedSasAddressLow;                    /* 0x14 - 0x17 */
    U8    AttachedPhyIdentifier;                    /* 0x18 */

    U8    AttachedBreakReplyCapable     : 1;        /* 0x19 */
    U8    AttachedRequestedInsideZpsds  : 1;
    U8    AttachedInsideZpsdsPersistent : 1;
    U8    AttachedPartialCapable        : 1;
    U8    AttachedSlumberCapable        : 1;
    U8    AttachedPowerCapable          : 2;
    U8    Reserved19Bit07               : 1;

    U8    ReservedForIAFFields[6];                  /* 0x1A - 0x1F */

    U8    HwMinPhyLinkRate         : 4;             /* 0x20 */
    U8    ProgrammedMinPhyLinkRate : 4;

    U8    HwMaxPhyLinkRate         : 4;             /* 0x21 */
    U8    ProgrammedMaxPhyLinkRate : 4;

    U8    Reserved22to29[8];                        /* 0x22 - 0x29 */
    U16   VendorSpecific;                           /* 0x2A - 0x2B */

    U8    Reserved2Cto2F[4];                        /* 0x2C - 0x2F */
}SAS_PHY_MODE_DESCRIPTOR, *PTR_SAS_PHY_MODE_DESCRIPTOR;

/* Enhanced Phy Control mode descriptor
 * for use in Enhanced Phy Control mode page (PC=0x19, SPC=0x03)
 */
typedef struct _SAS_ENHANCED_PHY_CONTROL_MODE_DESCRIPTOR
{
    U8 Reserved00;                          /* 0x00 */
    U8 PhyIdentifier;                       /* 0x01 */
    U16 DescriptorLength;                   /* 0x02 - 0x03 */
    U32 ProgrammedPhyCapabilities;          /* 0x04 - 0x07 */
    U32 CurrentPhyCapabilities;             /* 0x08 - 0x0B */
    U32 AttachedPhyCapabilities;            /* 0x0C - 0x0F */
    U8 Reserved10to11[2];                   /* 0x10 - 0x11 */

    U8 NegotiatedPhysicalLinkRate   : 4;    /* 0x12 */
    U8 NegotiatedSSC                : 1;
    U8 OpticalModeEnabled           : 1;
    U8 Reserved12Bits06to07         : 2;

    U8 HardwareMuxingSupported      : 1;    /* 0x13 */
    U8 EnablePartial                : 1;
    U8 EnableSlumber                : 1;
    U8 Reserved13Bits03to07         : 5;
}SAS_ENHANCED_PHY_CONTROL_MODE_DESCRIPTOR, *PTR_SAS_ENHANCED_PHY_CONTROL_MODE_DESCRIPTOR;

/* Discover/PhyControl/Enhanced Phy Control Mode Page Header
 * for use in Phy Control and Discover Mode Page (PC=0x19, SPC=0x03)
 * and Enhanced Phy Control Mode Page (PC=0x19, SPC=0x03)
 */
typedef struct _SAS_MODEPAGE_ENHANCED_PHY_CONTROL_HEADER
{
    U8 PageCode             : 6;    /* 0x00 */
    U8 SubPageFormat        : 1;
    U8 ParamsSavable        : 1;
    U8 SubpageCode;                 /* 0x01 */
    U16 PageLength;                 /* 0x02 - 0x03 */
    U8 Reserved04;                  /* 0x04 */
    U8 ProtocolIdentifier   : 4;    /* 0x05 */
    U8 Reserved05bits4to7   : 4;
    U8 GenerationCode;              /* 0x06 */
    U8 NumberOfPhys;                /* 0x07 */
}SAS_MODEPAGE_PHY_CONTROL_AND_DISCOVER_HEADER,
 *PTR_SAS_MODEPAGE_PHY_CONTROL_AND_DISCOVER_HEADER,
 SAS_MODEPAGE_ENHANCED_PHY_CONTROL_HEADER,
 *PTR_SAS_MODEPAGE_ENHANCED_PHY_CONTROL_HEADER;

/* Mode Parameter Header(6)
 * For use as a header in response data for Mode Sense (6)
 */
typedef struct _SCSI3_MODE_PARAMETER_HEADER_6
{
    U8 ModeDataLength;
    U8 MediumType;
    U8 DeviceSpecificParam;
    U8 BlockDescriptorLength;
}SCSI3_MODE_PARAMETER_HEADER_6, *PTR_SCSI3_MODE_PARAMETER_HEADER_6;

/* Mode Parameter Header(10)
 * For use as a header in response data for Mode Sense (10)
 */
typedef struct _SCSI3_MODE_PARAMETER_HEADER_10
{
     U16  ModeDataLength;
      U8  MediumType;
      U8  DeviceSpecificParam;
      U8  LongLBA                 : 1;
      U8  Reserved0               : 7;
      U8  Reserved1;
     U16  BlockDescriptorLength;
} SCSI3_MODE_PARAMETER_HEADER_10, *PTR_SCSI3_MODE_PARAMETER_HEADER_10;

/* Mode Parameter General Block Descriptor
 * For use as a block descriptor in
 * Mode Sense(6) and Mode Sense(10) response data */
typedef struct _SCSI3_MODE_PARAMETER_BLOCK_DESC_GENERAL
{
    U8 DensityCode;
    U8 NumBlocks[3];
    U8 Reserved0;
    U8 BlockLength[3];
} SCSI3_MODE_PARAMETER_BLOCK_DESC_GENERAL, *PTR_SCSI3_MODE_PARAMETER_BLOCK_DESC_GENERAL;

#endif

