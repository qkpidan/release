/***************************************************************************
 *                                                                         *
 *  (c) 2008-2021 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  scsiCmdHandler.h
 *          Title:  SCSI Cmd Target Handler
 *     Programmer:  Shankar More
 *  Creation Date:  March 03, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/17/21  ASV   DCSG00954233: CSET of DCSG00315593: Added new SCSI status for
 *                  FW image with bad signature.
 *  04/25/20  JA    DCSG00118336: Added new SCSI status for bad USD image header
 *  03/05/19  HS    PEXSW-954: Added Skip Count field to SCSI_CMD_DATA
 *  07/14/17  BP    SCGCQ01395903: Added SCSI_STATUS_CMD_NULL_PARAM.
 *  05/11/16  KAM   SCGCQ00896527: Fixed PTR_SCSI_CMD_RESPONSE to be a pointer.
 *  05/04/16  BP    SCGCQ01074057: Simplified status enumerations.
 *  04/08/16  BP    SCGCQ01060050: Moved platform-specific code to
 *                  scsiPlatform.h.
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT elements to SCSI.
 *  03/28/16  BP    SCGCQ01046330: Removed SAS-depdendent portions of SSPT
 *                  to create SCSI command handler. Moved return status
 *                  enum from haliSspT.h. Removed unused defines.
 *  03/14/16  BP    SCGCQ01046327: Removed unused defines, made local
 *                  functions static, and corrected comment grammar.
 *  03/14/16  BP    Initial version for Dragon seeded from Cub.
 *
 * Description
 * ------------
 *  Contains data structure definitions for handling SCSI commands.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _SCSI_CMD_HANDLER_H
#define _SCSI_CMD_HANDLER_H

/** @addtogroup scsiCmdHandler
 *  @{ */

/** SCSI Payload size in bytes */
#define SCSI_MAX_RD_WRT_BUF_SIZE            (4*1024)

/* SCSI Inquiry response-related defines */
/** Invalid device type used when invalid LUN is received in Inquiry Cmd */
#define SCSI_INQRY_DEVICE_TYPE_INVALID      (0x7f)

/** SSP inquiry header size */
#define SCSI_INQRY_HEADER_SIZE              (0x04)

/** Device type for normal Inquiry (valid LUN) reply - SES device */
#define SCSI_INQRY_DEVICE_TYPE_SES          (0x0D)

/** SSP command mode descriptor buffer length */
#define SCSI_READ_CMD_MODE_DESCR_BUF_LEN    (0x04)

/* Default value for the Inquiry bytes. It can also
 * be read up from the Flash at initialization.
 */
#define SCSI_INQRY_BYTE_1   (0)     /**< RMB = 0 Not a removable medium        */
#define SCSI_INQRY_BYTE_2   (0x05)  /**< Version = 5 ANSI compliant SPC-3      */
#define SCSI_INQRY_BYTE_3   (0x02)  /**< NrmACA =0, HiSup =0, RspDataFrmt =2   */
#define SCSI_INQRY_BYTE_5   (0)     /**< SCCS = ACC = TPGS = 3PC = PROTECT = 0 */
#define SCSI_INQRY_BYTE_6   (0x40)  /**< EncServ =1, MultiP =0, Addr16 =0      */
#define SCSI_INQRY_BYTE_7   (0x02)  /**< WBUS=0, SYNC=0, CmdQue=1 TMgt supprt  */

/** Define to access the individual CDB bytes and the Data IU buffer */
#define SCSI_BYTE_0     (0)
#define SCSI_BYTE_1     (1)
#define SCSI_BYTE_2     (2)
#define SCSI_BYTE_3     (3)
#define SCSI_BYTE_4     (4)
#define SCSI_BYTE_5     (5)
#define SCSI_BYTE_6     (6)
#define SCSI_BYTE_7     (7)
#define SCSI_BYTE_8     (8)
#define SCSI_BYTE_9     (9)

/* VPD Page Codes  */
/** Supported VPD Pages. Need to be updated as more pages are added. */
#define SCSI_VPD_MAX_NUM_OF_SUPPORTED_PAGES     (5)

/** Supported VPD Pages (Mandatory) */
#define SCSI_VPD_PAGE_TYPE_SUPPORTD_VPD_PAGES   (0x00)

/** Device Identification (Mandatory) */
#define SCSI_VPD_PAGE_TYPE_DEV_IDENTIFCN        (0x83)

/** Unit Serial Number */
#define SCSI_VPD_PAGE_TYPE_UNIT_SERIAL_NUM      (0x80)


/* Device Identification Designation descriptor values */
/** PROTOCOL IDENTIFIER field is set to SAS i.e. 06H
 *  See the "Protocol Ientifier field values" table (SPC-5) */
#define SCSI_VPD_DESIGNATOR_PROTOCOL_IDENTIFIER_SAS        (0x06)

/** CODE SET field is set to indiate that DESIGNATOR field has binary values
 *  See the "Code set enumeration" table (SPC-5) */
#define SCSI_VPD_DESIGNATOR_CODE_SET_BINARY_VALUES         (0x01)

/** PIV, the Protocol Identifier Bit, is cleared indicating that the PROTOCOL
 *  IDENTIFIER field is not valid
 */
#define SCSI_VPD_DESIGNATOR_PIV_NOT_VALID                  (0x00)

/** PIV, the Protocol Identifier Bit, is set to one indicating that the PROTOCOL
 *  IDENTIFIER field contains a valid protocol.
 */
#define SCSI_VPD_DESIGNATOR_PIV_VALID_PROTOCOL_IDENTIFIER  (0x01)

/** ASSOCIATION field is set to indicate that the DESIGNATOR field is associated
 *  with addressed logical unit.
 *  See "Association field" table (SPC-5)
 */
#define SCSI_VPD_DESIGNATOR_ASSOCIATION_LUN_RCVD_REQ       (0x00)

/** ASSOCIATION field is set to indicate that the DESIGNATOR field is associated
 *  with target port that received the request.
 *  See "Association field" table (SPC-5)
 */
#define SCSI_VPD_DESIGNATOR_ASSOCIATION_TRGT_PORT_RCVD_REQ (0x01)

/** DESIGNATOR TYPE field is set to NAA indicates format of the DESIGNATOR.
 *  See "Designator Type field" table (SPC-5) */
#define SCSI_VPD_DESIGNATOR_TYPE_NAA                       (0x03)

/** DESIGNATOR LENGTH is 8byte i.e. size of expander SAS address */
#define SCSI_VPD_DESIGNATOR_LENGTH_NAA                     (0x08)

/**
 *  The IPv4 address length as per RFC 2396 cannot exceed 16
 *  bytes
 */
#define SCSI_RFC_2396_IPV4_MAX_ADDR_LEN                    (16)

/** Max length of CDB supported by SCSI framework */
#define SCSI_CMD_IU_CDB_LENGTH                             (16)


/** Macro for combining the three 8bit numbers into 24bit single number  */
#define SCSI_GET_24BIT_NUM(NumStruct) \
            (((((U32)NumStruct.MSB)<<16) & 0x00ff0000) | \
            ((((U32)NumStruct.MiddleByte)<<8) & 0x0000ff00) | \
            ((((U32)NumStruct.LSB)) & 0x000000ff))


/** SCSI return types indicating status of cmd processing, data reception,
 *  etc. These return types are further processed by the SCSI Cmd Handler Block
 *  to send response frame to the host. Sense Data/Response Code which can be sent
 *  the host for the enums are also mentioned below.
 *  Order of these enums important for detection of SCSI's success or failure.
 */
typedef enum _SCSI_CMD_STATUS
{
    /** Cmd processing success and now Good Resp Code can be sent to the host
     *  Requested size of data successfully received.
     */
    SCSI_STATUS_CMD_SUCCESS,

    /** A NULL paramater was provided */
    SCSI_STATUS_CMD_NULL_PARAM,

    /** Invalid LUN was provided and status assigned. No sense data will be
     *  send to the host */
    SCSI_STATUS_CMD_LUN_INVALID,

    /** Sense data is provided at the same time that this status is assigned,
     *  so scsiAssignStatus() is not called for this status, unlike the other
     *  failure statuses.
     */
    SCSI_STATUS_CMD_FAILURE_WITH_SENSE,

    /** Cmd processing returns failure and default error sense data
     *  (SK_HARDWARE_ERROR) can be sent to the host
     */
    SCSI_STATUS_CMD_FAILURE_WITHOUT_SENSE,

    /** SCSI CDB is invalid and sense data (SK_ILLEGAL_REQUEST) can be
     *  sent to the host
     */
    SCSI_STATUS_CMD_SCSI_CDB_INVALID,

    /** Flash read error, default error sense data (SK_HARDWARE_ERROR) can be
     *  sent to the host
     */
    SCSI_STATUS_DATA_FLASH_RD_ERR,

    /** Flash write error so default error sense data (SK_HARDWARE_ERROR) can
     *  be sent to the host
     */
    SCSI_STATUS_DATA_FLASH_WRT_ERR,

    /** Cmd processing returns failure because of bad image header and sense
     *  data (SK_ILLEGAL_REQUEST, SCSI3_ASC_INVALID_FIELD_IN_PARAM_LIST) can
     *  be sent to host
     */
    SCSI_STATUS_CMD_INVALID_PARAM,

    /** Data processing returns failure because of bad FW signature and sense
     *  data (SK_ILLEGAL_REQUEST, SCSI3_ASC_ASCQ_WARNING_MICROCODE_DIG_SIG_FAIL)
     *  can be sent to host
     */
    SCSI_STATUS_DATA_FW_SIG_FAILED,

    /** Data processing returns failure because FW signature can't be verified
     *  and sense data (SK_HARDWARE_ERROR, SCSI3_ASC_INSUFFICIENT_RESOURCES)
     *  can be sent to host
     */
    SCSI_STATUS_DATA_CANT_VERIFY_FW_SIG,

}SCSI_CMD_STATUS, *PTR_SCSI_CMD_STATUS;



/** Sense Data Structure,
 *  used to hold the Sense Information for processed command.
 */
typedef struct _SCSI_SENSE_DATA
{
    /** SenseKeySpecific - The sense key specific sense data descriptor in
     *  SPC-3 (see table 18) provides additional information about the
     *  exception condition. The format and content of the sense-key
     *  specific data depends on the value in the SENSE KEY field. We are
     *  providing 4 bytes of SenseKeySpecific.  If we need more than we need
     *  to change this function.
     */
    U32 SenseKeySpecific;

    /** AscAscq - The ADDITIONAL SENSE CODE (ASC) field indicates further
     *  information related to the error or exception condition reported in
     *  the SENSE KEY field.  A list of additional sense codes is in SPC-3.
     *  If the device server does not have further information related to
     *  the error or exception condition, the additional sense code shall be
     *  set to zero. The ADDITIONAL SENSE CODE QUALIFIER (ASCQ) field
     *  indicates detailed information related to the additional sense code.
     *  If the error or exception condition is reported by the device
     *  server, the value returned shall be as specified in SPC-3. If the
     *  device server does not have detailed information related to the
     *  error or exception condition, the additional sense code qualifier
     *  shall be set to zero.
     */
    U16 AscAscq;

    /** Sensekey - The SENSE KEY field indicates generic information
     *  describing an error or exception condition. The sense keys are
     *  defined SPC-3.
     */
    U8  Sensekey;

    /** for DWORD alignment */
    U8  Reserved;
}SCSI_SENSE_DATA, *PTR_SCSI_SENSE_DATA;

/** Union representing Response Code or Sense Data structure
 *  received from SCSI.
 *  These values must be interpreted by user application.
 */
typedef union _SCSI_RSP_OR_SENSE_DATA_U
{
    /** Response code macros defined in sas.h (sas2r14.pdf)
     *  B0  ~ B7   = Additional Response Info Byte 0;
     *  B8  ~ B15  = Additional Response Info Byte 1;
     *  B16 ~ B23  = Additional Response Info Byte 2;
     *  B24 ~ B31  = Response Code;
     */
    U32 RspCodeAndAdditionalRespInfo;

    /** Sense data which user can populate */
    SCSI_SENSE_DATA SenseData;
}SCSI_RSP_OR_SENSE_DATA_U,*PTR_SCSI_RSP_OR_SENSE_DATA_U;

/** Specifies the response to a SCSI command */
typedef struct _SCSI_CMD_RESPONSE
{
    /** Return command status indicates whether the remaining response
     *  contains valid data.
     */
    SCSI_CMD_STATUS RetTypCmdStatus;

    /** Response type of frame which needs to be sent immediately to the host
     *  Response type is defined in scsi3.h; e.g. SCSI3_STS_BUSY or
     *  SCSI3_STS_GOOD.
     *  Valid only for No Data and Sense Data. */
    U32 StatusCode;

    /** Union of Response Code and Sense Data */
    SCSI_RSP_OR_SENSE_DATA_U RspOrSnsData;

    /** Indicates whether sense data is present and should be included
     *  with the response data. */
    BOOL SenseDataPresent;
} SCSI_CMD_RESPONSE, *PTR_SCSI_CMD_RESPONSE;

/** Command frame received in the Frame Received ISR is parsed and data
 *  related to Command IU is stored in this structure.
 */
typedef struct _SCSI_CMD_DATA
{
    /** CDB of the Command frame. CDB SCSI commands larger than this are not
     *  currently supported.  */
    U8  CDB[SCSI_CMD_IU_CDB_LENGTH];

    /** Cmd frame marked as having invalid LUN. The transport layer should set
     *  this if the LUN is invalid (non-zero LUN for Dragon). This causes SCSI
     *  inquiry commands to respond with an Invalid Device type. */
    BOOL InvalidLun;

    /** Opaque identifier of the initiator for this IO */
    U32 InitiatorId;

    /** Identifier for the target to which this IO is directed. Must
     *  be less than SCSI_MAX_TARGET_ID */
    U32 TargetId;

    /** Pointer to transport-specific data. May be NULL if calling transport
     *  does not require additional data for read/write/response calls. */
    void * PtrTransportData;

    /** Response data is populated by the SCSI Command Handler */
    SCSI_CMD_RESPONSE Response;

    /** Skip Count*/
    U32 SkipCount;

}SCSI_CMD_DATA, *PTR_SCSI_CMD_DATA;

/** Definition of the VPD Pages Header fields */
typedef struct _SCSI_VPD_PAGE_HEADER
{
    U8 Peripheral;  /**< Same as Std Inquiry Data: PeriphrlDevTyp */
    U8 PageCode;    /**< VPD Page code number */
} SCSI_VPD_PAGE_HEADER, *PTR_SCSI_VPD_PAGE_HEADER;

/** Definition of network service descriptor SPC-4. */
typedef __packed struct _SCSI_NW_SERVICE_DESC
{
    /** Service type */
    U8      ServiceType: 5;
    /** Association */
    U8      Association: 2;
    /** Reserved */
    U8      Rsvd: 1;

    /** Reserved */
    U8      Reserved;

    /** Network addr length */
    U16     NwAddrLen;

    /** Network address */
    U8     NwAddr[SCSI_RFC_2396_IPV4_MAX_ADDR_LEN];
}SCSI_NW_SERVICE_DESC, *PTR_SCSI_NW_SERVICE_DESC;

/**
 *  Definition of VPD Page - Management Network Address
 *  (85h)(SPC-4)
 */
typedef struct _SCSI_VPD_PAGE_MGMT_NW_ADDR
{
    /** Header for peripheral device type and page code */
    SCSI_VPD_PAGE_HEADER    VpdPageHdr;

    /** Length in bytes of the VPD parameters that follow this field. */
    U16  PageLength;

    /** Network services descriptor */
    SCSI_NW_SERVICE_DESC    NwServDesc;
} SCSI_VPD_PAGE_MGMT_NW_ADDR, *PTR_SCSI_VPD_PAGE_MGMT_NW_ADDR;

/** Definition of VPD Page - Unit Serial Number (80h)(SPC-4) */
typedef struct _SCSI_VPD_PAGE_UNIT_SERIAL_NUM
{
    /** Header for peripheral device type and page code */
    SCSI_VPD_PAGE_HEADER            VpdPageHdr;

    U8  Reserved;

    /** Length in bytes of the VPD parameters that follow this field. */
    U8  PageLength;

    /* Since Product Serial Number is of variable length, it is not part of
     * this structure definition. It is included here as commented field to represent
     * the prescribed config page layout. In actual page data, the
     * Product Serial Number shall immediately follow the PageLength field.
     */
    /* PU8 ProductSrNum[]; */
} SCSI_VPD_PAGE_UNIT_SERIAL_NUM, *PTR_SCSI_VPD_PAGE_UNIT_SERIAL_NUM;

/** Definition of VPD Data Pages' Designator Descriptor
 *  See "Designation descriptor" table (SPC-5). */
typedef struct _SCSI_VPD_DESIGNATION_DESCRIPTOR
{
    /** CODE SET: Field indicates the code set used for the DESIGNATOR field.
     *  This field is intended to be an aid to software that displays the
     *  DESIGNATOR field. The field is initialized to value 1h indicating that
     *  DESIGNATOR field contains binary values.
     */
    U8 CodeSet             : 4;

    /** PROTOCOL IDENTIFIER: Field may indicate the SCSI transport protocol to
     *  which the designation descriptor applies. It is initialized with value
     *  6h for SAS Serial SCSI Protocol.
     */
    U8 ProtocolIdentifier  : 4;

    /** DESIGNATOR TYPE: Field indicates the format and assignment authority for
     *  the designator. It is set to 3h i.e. NAA.
     */
    U8 DesignatorType      : 4;

    /** ASSOCIATION: Field indicates the entity with which the DESIGNATOR field
     *  is associated. Association bit is set to 01b to indicate that the
     *  DESIGNATOR field is associated with the target port that received the
     *  command.
     */
    U8 Association         : 2;

    U8 Reserved01          : 1;

    /** Protocol Identifier Valid (PIV): Bit set to zero indicates the PROTOCOL
     *  IDENTIFIER field contents are reserved. We initialize it to 1,
     *  indicating that PROTOCOL IDENTIFIER field may contain defined identifier.
     *  If the ASSOCIATION field contains a value other than 01b or 10b, then the
     *  PIV bit contents are reserved.
     */
    U8 PIV                 : 1;

    U8 Reserved02;

    /** DESIGNATOR LENGTH: Field indicates the length in bytes of the
     *  DESIGNATOR field.
     */
    U8 DesignatorLength;

    /** DESIGNATOR: Field contains the designator as described by the
     *  ASSOCIATION, DESIGNATOR TYPE, CODE SET, and DESIGNATOR LENGTH fields.
     *  SAS address of the Expander is returned as DESIGNATOR
     */
    U8 Designator[SCSI_VPD_DESIGNATOR_LENGTH_NAA];
} SCSI_VPD_DESIGNATION_DESCRIPTOR, *PTR_SCSI_VPD_DESIGNATION_DESCRIPTOR;

/** Definition of VPD Page - Device Identification (83h)
 *  See "Device Identification VPD page" table (SPC-5). */
typedef struct _SCSI_VPD_PAGE_DEVICE_IDENTIFICATION
{
    /** Header for peripheral device type and page code */
    SCSI_VPD_PAGE_HEADER            VpdPageHdr;

    /** Length in bytes of the VPD parameters that follow this field. */
    U16                             PageLength;

    /** Designation descriptor list */
    SCSI_VPD_DESIGNATION_DESCRIPTOR DesignDescptrList[2];
} SCSI_VPD_PAGE_DEVICE_IDENTIFICATION, *PTR_SCSI_VPD_PAGE_DEVICE_IDENTIFICATION;

/** Definition of VPD Page additional descriptors structure */
typedef struct _SCSI_VPD_ADDITIONAL_DESCRIPTORS
{
    /** Total additional descriptors data length */
    U32 DataLength;

    /** Designation descriptors are stored here */
    PU8 VpdAdditionalDescptrList;
} SCSI_VPD_ADDITIONAL_DESCRIPTORS, *PTR_SCSI_VPD_ADDITIONAL_DESCRIPTORS;


/** Definition of VPD Page - Supported VPD Pages (00h)
 *  See "Supported VPD Pages VPD page" table (SPC-5) */
typedef struct _SCSI_VPD_PAGE_SUPPORTED_PAGES
{
    /** Header for peripheral device type and page code */
    SCSI_VPD_PAGE_HEADER VpdPageHdr;

    /** Reserved byte */
    U8                   Reserved;

    /** Length in bytes of the VPD parameters that follow this field. */
    U8                   PageLength;

    /** List of supported VPD pages. We support pages 00h, 80h, and 83h */
    U8                   SupportedVPDPages[SCSI_VPD_MAX_NUM_OF_SUPPORTED_PAGES];
} SCSI_VPD_PAGE_SUPPORTED_PAGES, *PTR_SCSI_VPD_PAGE_SUPPORTED_PAGES;

/** Manufacturing Config Page for Inquiry Data. */
typedef struct _SCSI_MANUFACTURE_INQUIRY_PAGE
{
    /** Byte0: DEV(0-4) (InitVal = 0x0D)
     *
     *  Device Type initialized to 0x0D for SES Enclosure services device
     */
    U8  PeriphrlDevTyp;

    /** Byte1: RMB(7)   (InitVal = 0x00)
     *
     *  Removable Medium bit is initialized to 0x00, indicates that medium is
     *  not removable
     */
    U8  RemovableMedium;

    /** Byte2: VESRION  (InitVal = 0x05)
     *
     *  VERSION byteSet to 0x05 The device complies to ANSI INCITS 408-2005
     *  (SPC-3).
     */
    U8  VerIsoAnsi;

    /** Byte3: NORMACA(5) HISUP(4) RESPONSE DATA FORMAT(0-3)    (InitVal = 0x02)
     *
     *  Normal ACA Supported (NORMACA) bit set to one indicates that the device
     *  server supports a NACA bit set to one in the CDB CONTROL byte and
     *  supports the ACA task attribute (see SAM-4). When a device server
     *  terminates a command with a CHECK CONDITION status and the NACA bit was
     *  set to one in the CONTROL byte of the faulting command, the device
     *  server shall create an ACA condition. When an ACA condition is
     *  established, commands in the dormant command state or enabled command
     *  state (see 8.5) shall either be aborted or blocked based on the contents
     *  of the TST field and QERR field in the Control mode page (see SPC-4).
     *  Upon establishment of the ACA condition, some commands other than the
     *  command completing with the CHECK CONDITION status may be aborted and
     *  continued processing of other commands may be blocked as described in
     *  SAM. So application client may request that the device server alter
     *  command processing when a command terminates with a CHECK CONDITION
     *  status and by establishing an ACA condition using the NACA bit in the
     *  CONTROL byte.
     *
     *  Hierarchical support (HISUP) bit set to zero indicates the SCSI target
     *  device does not use the hierarchical addressing model to assign LUNs to
     *  logical units.
     *
     *  RESPONSE DATA FORMAT field value of two indicates that the data shall
     *  be in the format defined in this standard. Response data format values
     *  less than two are obsolete. Response data format values greater than two
     *  are reserved.
     */
    U8  NormacaHisupRspDataFrmt;

    /** Byte4: ADDITIONAL LENGTH (n-4)  (InitVal = n-4)
     *
     *  The ADDITIONAL LENGTH field indicates the length in bytes of the
     *  remaining standard INQUIRY data.
     */
    U8  AdditionalLength;

    /** Byte5: SCCS(8) ACC(6) TPGS(4-5) 3PC(3) PROTECT(0)   (InitVal = 0x00)
     *
     *  SCC Supported (SCCS) bit set to one indicates that the SCSI target
     *  device contains an embedded storage array controller component. See
     *  SCC-2 for details about storage array controller devices. An SCCS bit
     *  set to zero indicates that the SCSI target device does not contain an
     *  embedded storage array controller component.
     *
     *  Access Controls Coordinator (ACC) bit set to one indicates that the
     *  SCSI target device contains an access controls coordinator that may
     *  be addressed through this logical unit. If the SCSI target device
     *  contains an access controls coordinator that may be addressed through
     *  any logical unit other than the ACCESS CONTROLS  well known logical unit
     *  then the ACC bit shall be set to one for LUN 0.
     *  Access controls coordinator: The entity within a SCSI target device that
     *  coordinates the management and enforcement of access controls for all
     *  logical units within the SCSI target device. The access controls
     *  coordinator also may be accessible via LUN 0. The access controls
     *  coordinator associates a specific LUN to a specific logical unit
     *  depending on which initiator port accesses the SCSI target device and
     *  whether the initiator port has access rights to the logical unit.
     *
     *  Target port group support (TPGS) field indicate the support for
     *  asymmetric logical unit access. Asymmetric logical unit access occurs
     *  when the access characteristics of one port may differ from those of
     *  another port.
     *
     *  Third-Party Copy (3PC) bit set to one indicates that the SCSI target
     *  device supports third-party copy commands such as the EXTENDED COPY
     *  command.
     *  The EXTENDED COPY command provides a means to copy data from one set of
     *  logical units to another set of logical units or to the same set of
     *  logical units. The entity within a SCSI device that receives and
     *  performs the EXTENDED COPY command is called the copy manager. The copy
     *  manager is responsible for copying data from the source devices to the
     *  destination devices. The copy source and destination devices are logical
     *  units that may reside in different SCSI devices or the same SCSI device.
     *  Before the copy manager is instructed to move data, the application
     *  controlling the data movement shall independently take any necessary
     *  actions required to prepare the copy source and destination devices for
     *  the EXTENDED COPY command (e.g. loading tapes, sending media changer
     *  commands, MODE SELECT commands, reservation commands, and/or tape
     *  positioning commands). After all preparatory actions have been
     *  accomplished, the EXTENDED COPY command should be issued to the copy
     *  manager to start the data transfer.
     *
     *  PROTECT bit set to zero indicates that the logical unit does not support
     *  protection information (i.e., type 0 protection). A PROTECT bit set to
     *  one indicates that the logical unit supports type 1 protection, type 2
     *  protection, or type 3 protection. The SPT field in Extended INQUIRY Data
     *  VPD page indicates which type of protection the logical unit supports
     */
    U8  SccsAccTpgs3pcProtct;

    /** Byte6: ENCSERV(6) VS(5) MULTIP(4) ADDR16a(0)    (InitVal = 0x40)
     *
     *  An Enclosure Services (ENCSERV) bit set to one indicates that the SCSI
     *  target device contains an embedded  enclosure services component. See
     *  SES for details about enclosure services, including a device model for
     *  an embedded enclosure services device. This bit is initialized to 1.
     *
     *  Multi Port (MULTIP) bit set to one indicates that this is a multi-port
     *  (two or more ports) SCSI target device and conforms to the SCSI
     *  multi-port device requirements found in the applicable standards MULTIP
     *  bit set to zero indicates that this SCSI target device has a single port
     *  and does not implement the multi-port requirements.
     *
     *  Wide SCSI address 16 (ADDR16) bit of one indicates that the SCSI
     *  target device supports 16-bit wide SCSI addresses. A value of zero
     *  indicates that the SCSI target device does not support 16-bit wide SCSI
     *  addresses. (For SCSI Parallel Interface)
     */
    U8  EncservVsMultipAddr16;

    /** Byte7: WBUS16a(5) SYNCa(4) CMDQUE(1) VS(0)   (InitVal = 0x02)
     *
     *  Wide bus 16 (WBUS16) bit of one indicates that the SCSI target device
     *  supports 16-bit wide data transfers. A value of zero indicates that the
     *  SCSI target device does not support 16-bit wide data transfers. (For
     *  SCSI Parallel Interface)
     *
     *  Synchronous transfer (SYNC) bit of one indicates that the SCSI target
     *  device supports synchronous data transfer. (For SCSI Parallel Interface)
     *
     *  CMDQUE bit shall be set to one indicating that the logical unit supports
     *  the task management model. This bit is initialized to 1.
     */
    U8  Wbus16SyncCmdqueVs;
} SCSI_MANUFACTURE_INQUIRY_PAGE, *PTR_SCSI_MANUFACTURE_INQUIRY_PAGE;

/** SCSI Messages/Cmd Cmd handler should respond to */
typedef struct _SCSI_CMD_CNTRL_PAGE
{
    union
    {
        struct
        {
            U32 TestUnitReady      :  1;        /**< Test Unit Ready Cmd  */
            U32 Inquiry            :  1;        /**< Inquiry Cmd          */
            U32 TaskManagement     :  1;        /**< Task Mgt Cmd         */
            U32 InvalidLunChecking :  1;        /**< Invalid LUN Checking */
            U32 RequestSense       :  1;        /**< Request Sense Cmd    */
            U32 ReadBuffer         :  1;        /**< Read Buffer Cmd      */
            U32 WriteBuffer        :  1;        /**< Write Buffer Cmd     */
            U32 ReportLuns         :  1;        /**< Report Luns Cmd      */
            U32 ModeSense6         :  1;        /**< Mode Sense(6) Cmd    */
            U32 ModeSelect6        :  1;        /**< Mode Select(6) Cmd   */
            U32 ModeSense10        :  1;        /**< Mode Sense(10) Cmd   */
            U32 ModeSelect10       :  1;        /**< Mode Select(10) Cmd  */
            U32 Reserved           : 20;        /* 31: 12 */
        } Bits;
        U32 Dword;
    }u;
} SCSI_CMD_CNTRL_PAGE, *PTR_SCSI_CMD_CNTRL_PAGE;


/**
 *  @Name: PTR_SCSI_EXTND_CMD_HLR_CB()
 *
 *  @Description:  Extended SCSI Cmd Handler is a callback type which will be
 *                 called by the SCSI Cmd Handler Block (for handling SES SCSI
 *                 Cmds). The callback is registered at the time of
 *                 initialization. SES layer needs to return the status of
 *                 command processing and may as well send return data for
 *                 sending response data to the host. The details of status field
 *                 returned by the SES Cmd handler and its interpretation
 *                 is explained in the parameter section.
 *
 *  @param   PtrSSPCmdData - Pointer to structure containing the command and
 *                          1. API Return Status,
 *                          2. Response Code
 *                          3. and Sense Data
 *                     returned to the SCSI Cmd Handler. Cmd Handler will then
 *                     use these values for sending Response Frame to the host.
 *
 *                     The Response member is used for interpreting
 *                     RetTypCmdStatus (Response Code, Sense Data).
 *
 *                     e.g. If RetTypCmdStatus is is set to
 *                     #SCSI_STATUS_CMD_FAILURE_WITH_SENSE by SES cmd handler
 *                     then SenseData field of the structure (PtrCmdStatusData)
 *                     is used by the SSP Cmd Handler for composing response
 *                     frame for the host.
 *
 *                     For other values of RetTypCmdStatus appropriate response
 *                     (success or failure) is sent to the host by SSP Cmd
 *                     handler.
 *                     Please check scsiCmdHlrProcessCmdData() for
 *                     reference.
 *
 * @note    If no status data is sent by the Extended Cmd Handler, then no
 *          action (sending Response Frame) is taken by the Cmd Handler Block.
 *
 *****************************************************************************/
typedef void (*PTR_SCSI_EXTND_CMD_HLR_CB)( PTR_SCSI_CMD_DATA PtrSSPCmdData );




/** SCSI Cmd handler thread related data structures:
 *  It contains Thread handle, Inquiry Data, VPD Page Data, SES Callback
 *  function and flags.
 */
typedef struct _SCSI_GLOBAL_VARS
{
    /** SCSI Global variable flag */
    struct
    {
        /** Set if write buffer mode 0xE is received (till mode 0xF/reset) */
        U32     WriteBufModeERcvd : 1;

        /** Set if the mfg image for VPD Page 80 is present */
        U32     VpdPage80Present : 1;
    } Flags;

    /** Size of firmware being downloaded (extracted from firmware header) */
    U32 SzOfFwDownloaded;

    /** Identifier of the initiator sending in-band CLI Command
     *  requests through a write buffer request.
     */
    U32 InBandCliInitiatorId;

    /** Expander Inquiry Data returned from an Inquiry Request.  Rest of Data is
     *  acquired from CONFIG_REGISTERS.
     */
    SCSI_MANUFACTURE_INQUIRY_PAGE InquiryData;

    /** VPD page NAA type designation descriptor. This is populated with header
     *  and descriptor containing SAS address at initialization. It is used in
     *  replying to page 83h.
     */
    SCSI_VPD_DESIGNATION_DESCRIPTOR VpdDesignDescptr;

    /** VPD page NAA type designation descriptor.
     *  Contains SAS address and has association with logical unit. This is
     *  needed by newer version of Windows PnP manager (SCGCQ00110999)
     */
    SCSI_VPD_DESIGNATION_DESCRIPTOR VpdLUNAssociatedDesignDescptr;

    /** VPD page additional descriptors. Values for these
     *  variables are gathered from the config pages. They
     *  are use in replying to page 83h.
     */
    SCSI_VPD_ADDITIONAL_DESCRIPTORS VpdAdditionalDescptr;

    /** Pointer to the Extended Cmd Handler Callback */
    PTR_SCSI_EXTND_CMD_HLR_CB       PtrExtndCmdHlrCb;

    /** SCSI Messages HAL should respond to. */
    SCSI_CMD_CNTRL_PAGE             ScsiCmdCntrl;

    /** Timestamp origin for REPORT/SET TIMESTAMP */
    TIMESTAMP_ORIGIN                TimestampOrigin;
}SCSI_GLOBAL_VARS, *PTR_SCSI_GLOBAL_VARS;


extern SCSI_GLOBAL_VARS gScsiCmdHlrGlobalVar;

/** @} */

 /**
 * @Name:   scsiGetCmdHlrGlobalVarPtrMacro()
 *
 * @Description:  This macro returns a pointer to SCSI's Global variable
 *
 * @return  SCSI_GLOBAL_VARS
 *****************************************************************************/
#define scsiGetCmdHlrGlobalVarPtrMacro()        (&gScsiCmdHlrGlobalVar)



/**
 * @Name:   scsiCommandHandler()
 *
 * @Description:  The entry function for the SCSI command handler. This should
 *                be called directly from the transport layer.
 *
 * @param PtrCmdData - Pointer to the command data and response. This parameter
 *                     is used as both an input and output.
 *                     The transport layer must populate all members of the
 *                     structure except the Response prior to calling this
 *                     function. The SCSI layer will populate the entire Response
 *                     member of this structure prior to returning.
 *
 *****************************************************************************/
void scsiCommandHandler( PTR_SCSI_CMD_DATA PtrCmdData );


/**
 * @Name:   scsiCmdHlrInit()
 *
 * @Description:  This is the first function which should be called to start the
 *                SCSI command functionality. It initializes SCSI command
 *                parameters and registers the extended command handler callback.
 *
 * @param  PtrExtndCmdHlrCb - Ptr to SES Callback function, which will be
 *                            registered with the SCSI Cmd Handler block.
 *
 *****************************************************************************/
void scsiCmdHlrInit(PTR_SCSI_EXTND_CMD_HLR_CB PtrExtndCmdHlrCb);


/**
 * @Name:   scsiCmdHlrProcessMaintenanceIn()
 *
 * @Description:  This function processes MAINTENANCE IN CDB format commmands
 *                from host.
 *
 * @param   PtrCmdData - Pointer to SCSI command data structure
 *
 *****************************************************************************/
static void scsiCmdHlrProcessMaintenanceIn( PTR_SCSI_CMD_DATA PtrCmdData );


/**
 * @Name:   scsiCmdHlrProcessMaintenanceOut()
 *
 * @Description:  This function processes MAINTENANCE OUT CDB format commmands
 *                from host.
 *
 * @param   PtrCmdData - Pointer to SCSI command data structure
 *
 *****************************************************************************/
static void scsiCmdHlrProcessMaintenanceOut( PTR_SCSI_CMD_DATA PtrCmdData );

/**
 * @Name:   scsiCmdHlrProcessModeSense6()
 *
 * @Description:  This function processes MODE SENSE(6) CDB format
 *                commmands from host.
 *
 * @param   PtrCmdData - Pointer to SCSI command data structure
 *
 *****************************************************************************/
static void scsiCmdHlrProcessModeSense6( PTR_SCSI_CMD_DATA PtrCmdData );

/**
 * @Name:   scsiCmdHlrProcessModeSelect6()
 *
 * @Description:  This function processes MODE SELECT(6) CDB format
 *                commmands from host.
 *
 * @param   PtrCmdData - Pointer to SCSI command data structure
 *
 *****************************************************************************/
static void scsiCmdHlrProcessModeSelect6( PTR_SCSI_CMD_DATA PtrCmdData );

/**
 * @Name:   scsiCmdHlrProcessModeSense10()
 *
 * @Description:  This function processes MODE SENSE(10) CDB format
 *                commmands from host.
 *
 * @param   PtrCmdData - Pointer to SCSI command data structure
 *
 *****************************************************************************/
static void scsiCmdHlrProcessModeSense10( PTR_SCSI_CMD_DATA PtrCmdData );

/**
 * @Name:   scsiCmdHlrProcessModeSelect10()
 *
 * @Description:  This function processes MODE SELECT(10) CDB format
 *                commmands from host.
 *
 * @param   PtrCmdData - Pointer to SCSI command data structure
 *
 *****************************************************************************/
static void scsiCmdHlrProcessModeSelect10( PTR_SCSI_CMD_DATA PtrCmdData );

/**
 * @Name:   scsiAppendModeParameter6Header()
 *
 * @Description:  Inserts a mode parameter data header into the location
 *             PtrBytePosition.
 *
 * @param PtrBytePosition    Pointer to memory where page should be
 *                           inserted.
 *
 * @return  PU8  Returns a new pointer to the first byte past the inserted
 *              page.
 *
 *****************************************************************************/
static PU8 scsiAppendModeParameter6Header( PU8 PtrBytePosition );

/**
 * @Name:   scsiAppendModeParameter10Header()
 *
 * @Description:  Inserts a mode parameter data header into the location
 *             PtrBytePosition.
 *
 * @param    PtrBytePosition    Pointer to memory where page should be
 *                              inserted.
 *
 * @return  PU8  Returns a new pointer to the first byte past the inserted
 *              page.
 *
 *****************************************************************************/
static PU8 scsiAppendModeParameter10Header( PU8 PtrBytePosition );

/**
 * @Name:   scsiAppendModeParameterList()
 *
 * @Description:  Inserts a mode parameter list into the location pointed to
 *             by PtrModeParamListHead.  This could be a single mode
 *             page/subpage, or it could be a series of subpages depending on
 *             the passed page code and subpage code.  If a passed mode page/
 *             subpage combination are not supported, AscAscq will be updated
 *             with a non-zero value, and no pages will be appended.
 *
 * @param    PtrModeParamListHead    Pointer to memory where mode page should
 *                                  be inserted.
 *
 * @param    PageCode   The page code from the Mode Sense command CDB, or the
 *                      mode page code of the mode page you would like to
 *                      write to memory at the designated pointer.
 *
 * @param    SubpageCode   The subpage code from the Mode Sense command CDB
 *
 * @param    PtrAscAscq    Pointer to a U16.  The value at that address will
 *                         be updated with an appropriate AscAscq if an
 *                         invalid page code or subpage code is provided.
 *                         Otherwise, the value will not be updated.
 *
 * @return  PU8  Returns a new pointer to the first byte past the end all
 *              appended data
 *
 *****************************************************************************/
static PU8 scsiAppendModeParameterList( PU8 PtrModeParamListHead, U8 PageCode,
                                        U8 SubpageCode, PU16 PtrAscAscq );

#endif

