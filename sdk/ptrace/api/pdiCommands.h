/**
 * pdiCommands.h - Integrated Analyzer Library API
 *
 * Integrated PCIe Analyzer API to library from applications.
 *
 *  © Copyright 2019-2024 Broadcom.  All Rights Reserved.
 *    Broadcom Confidential. The term "Broadcom" refers to
 *    Broadcom Inc. and/or its subsidiaries.
 *
 **/

/*********************************************************************************************************************
Iteration comments:
Use with IPAL_API.h Version 0.0.0.13
This comment section will be removed when a patch release is made.
11-  08/08/24   Add PDI_COMMAND_OPCODE_WRITE_READ_REGISTERS, PDI_COMMAND_OPCODE_SET_APP_TOKEN
                Increase PDI.PTRACE_PROP to 32 bytes.
                Add PDI.PTRACE_PROP.Prop.BaseAddress, TID, Station, PID, NumberOfLanes
                Add PDI_PAGE_0.ExtTriggerIn/Bitmap
                Add PDI_PAGE_1
                Add PDI_COMMAND_FLAGS_ENCRPYTED
                Add PDI_COMMAND_BODY_KEEP_ALIVE, PDI_COMMAND_BODY_SET_APP_TOKEN, PDI_COMMAND_BODY_RESERVE
                Change PDI_COMMAND_BODY_AUTHENTICATE to use ECC-P-384
                Change AES XTS to AES GCM
                Add pointer typedefs to structures
10-  10/25/21   Replace int with U32 in bitfields for PDI_PAGE_0 and PDI_PTRACE_PROP
9-   10/1/21    Change IPAL_x structures to U32.
                Remove inclusion of IPAL_DEFS.h
8-              Add PDI_PAGE_0.SerialNumber
                Add PDI_PTRACE_PROP.Prop.PortBitmap, PDI_PTRACE_PROP.Prop.HwRev
7-   3/5/21     Add PDI_COMMAND_OPCODE_DEBUG, PDI_COMMAND_BODY_DEBUG
                Remove PDI_COMMAND_OPCODE_WRITE_TRACE_BUFFER
                Remove individual and bitmap PID from PDI_TOKEN_FLAGS
                Rename PDI_PAGE_3.PTraceBitmap to TokenBitmap
                Rename PDI_PAGE_3.PIDBitmap to ActionBitmap
                Remove unnecessary big endian definitions
6-   2/19/21    Add PDI_PAGE_3
5-   1/20/21    Conditional define to prevent multiple inclusion
                Fix PDI_PAGE_0.DeviceFlags.Bits
                Reorder PDI_COMMAND_BODY_READ_REGISTERS so RegisterAddress is QWORD aligned
                Fix PDI_TOKEN_FLAGS bitfield
                Add big endian/little endian versions of structures
4-   1/15/21    Add PDI_COMMAND_FLAGS
3-   12/16/20   Remove PDI_PTRACE_STATUS and replace useage with IPAL_PTRACE_CAP.  Note than IPAL_PTRACE_CAP
                defines fields for negotiated width, speed, and reversal.
2-   11/13/20   Add PDI_PTRACE_PROP, PDI_PTRACE_STATE, PDI_TOKEN_FLAGS, PDI_COIMMAND.Command.Body.ReadBuffer
                Fixed size of PageSupportBitmap
1-   6/9/20     Add PDI_COMMAND_BODY_WRITE_REGISTERS.PTraceBitmap and BitmapToken.
                Remove PDI_RESPONSE_BODY_READ_BUFFER structure and typedef as IPAL_BUFFER_DATA.
                Include IPAL_API.h (iteration 4)
*/
#ifndef __PDI_COMMANDS_H__
#define __PDI_COMMANDS_H__

/**
 * @brief Opcodes that can be sent to device
 */
typedef enum
{
    PDI_COMMAND_OPCODE_PING                 = 0x00,     /**< NOP command */
    PDI_COMMAND_OPCODE_RECEIVE_PAGE         = 0x01,     /**< Receive Page from device */
    PDI_COMMAND_OPCODE_SEND_PAGE            = 0x02,     /**< Send Page to device */
    PDI_COMMAND_OPCODE_CHECK_RESERVATION    = 0x03,     /**< Determine if given AppIndex holds current reservation */
    PDI_COMMAND_OPCODE_RESERVE              = 0x04,     /**< Reserve device for given AppIndex */
    PDI_COMMAND_OPCODE_RELEASE              = 0x05,     /**< Release reservation for device */
    PDI_COMMAND_OPCODE_AUTHENTICATE         = 0x06,     /**< Send authentication information to device*/
    PDI_COMMAND_OPCODE_CHANGE_AUTHORIZATION = 0x07,     /**< Request change for device authentication information */
    PDI_COMMAND_OPCODE_KEEP_ALIVE           = 0x08,     /**< Send keep alive message to prevent cipher session from timing out */
    PDI_COMMAND_OPCODE_READ_REGISTERS       = 0x09,     /**< Read specified Ptrace/PEX/PHY registers */
    PDI_COMMAND_OPCODE_WRITE_REGISTERS      = 0x0A,     /**< Write specified Ptrace registers */
    PDI_COMMAND_OPCODE_READ_TRACE_BUFFER    = 0x0B,     /**< Read trace buffer */
    PDI_COMMAND_OPCODE_DEBUG                = 0x0C,     /**< Device debug log */
    PDI_COMMAND_OPCODE_RESECURE_PTRACE      = 0x0D,     /**< End cipher session.  Require authentication */
    PDI_COMMAND_OPCODE_WRITE_READ_REGISTERS = 0x0E,     /**< Write a value to a Ptrace register, and then read speficied register */
    PDI_COMMAND_OPCODE_SET_APP_TOKEN        = 0x0F,     /**< Set application token */
} PDI_COMMAND_OPCODES;

/**
 * @brief Blob is a multiple of cipher blocks
 */
typedef union
{
    U32     Dword[ 4 ];
    U8      Bytes[ 16 ];
} PDI_CIPHER_BLOCK, *PTR_PDI_CIPHER_BLOCK;


/**
 * @brief Payload that only contains Session ID
 */
typedef struct
{
    U32 SessionId;
    U32 Reserved1to3[ 3 ];
}   PDI_SESSIONID_BLOCK, *PTR_PDI_SESSIONID_BLOCK;


typedef enum
{
    PDI_CMD_HDR_FLAG_ENCRYPTED  =   1,
} PDI_COMMAND_HEADER_FLAGS;

typedef U64 PDI_APP_INDEX;

#define PDI_NAME_SIZE_BYTES     ( 16 )
#define PDI_MODEL_SIZE_BYTES    ( 16 )
#define PDI_SERIAL_SIZE_BYTES   ( 16 )
#define MINIMUM_PDI_VERSION     ( 0 )
#define CURRENT_PDI_VERSION     ( 0 )

/**< This structure contains properties that could vary per PTrace */
typedef union
{
    struct {
        union
        {
            struct
            {
#ifdef BIG_ENDIAN
                U32     CaptureTlbHeader    :   1;  /**< Set if only capture TLB header */
                U32     ModifyPtraceName    :   1;  /**< For receive, set if PtraceName can be changed.
                                                         For send, set if PTraceName contains new value */
                U32     PersistRegisters    :   1;  /**< When set, Write Register changes are also written to SBR for SOD use. */
                U32     ClearPersist        :   1;  /**< Clear register values save in SBR for this PTrace */
                U32     TlbDataProhibited   :   1;  /**< Receive only -- set if cannot use TLB data capture modes */
                U32     Reserved8to26       :   16;
                U32     HwRev               :   8;  /**< Receive only -- HW Revision */
#else
                U32     HwRev               :   8;  /**< HW Revision */
                U32     Reserved8to26       :   16;
                U32     TlbDataProhibited   :   1;  /**< Receive only -- set if cannot use TLB data capture modes */
                U32     ClearPersist        :   1;  /**< Clear register values save in SBR for this PTrace */
                U32     PersistRegisters    :   1;  /**< When set, Write Register changes are also written to SBR for SOD use. */
                U32     ModifyPtraceName    :   1;  /**< For receive, set if PtraceName can be changed.
                                                         For send, set if PTraceName contains new value */
                U32     CaptureTlbHeader    :   1;  /**< Set if only capture TLB header */
#endif
            } Bits;
            U32 Dword;
        } PtraceFlags;                              /**< Flags for this PTrace */
        U32 PortBitmap;                             /**< Bit set is corresponding lane is the lowest lane of a port.  0 if no ports available */
        U32 BaseAddress;                            /**< Base address for this PTrace */
        U16 PID;                                    /**< Device assigned PID for this PTRACE.  Used when PAGE_1 IPAL passthrough is used. */
        U16 TID;                                    /**< Index of trigger signal generated by this PTrace */
        U16 Station;                                /**< Station containing this PTrace */
        U16 NumberOfLanes;                          /**< Maxuimum number of lanes for this PTrace */
        U32 Reserved5to7[3];
        U8  PTraceName[ PDI_NAME_SIZE_BYTES ];      /**< ASCII nickname for device presented to user.  NULL trailing characters. */
    } Prop;
    U8  Bytes[32];
    U32 Dwords[8];
} PDI_PTRACE_PROP, *PTR_PDI_PTRACE_PROP;

/**< This page contains identification information for device */
typedef struct
{
    U8  PageNumber;             /**< 0x00 Always 0 */
    U8  Version;                /**< 0x01 Version of page.  Always 0 */
    U16 PageSizeBytes;          /**< 0x02 Size of entire data structure, in bytes */
    U16 PTraceCount;            /**< 0x04 Number of PTraces in device */
    U16 MaxUartBlockSend;       /**< 0x06 Limit on UART transfer to device.  Value * 16 bytes before base64 encoding.  0 if UART is disabled */
    U16 MaxBinaryBlockSend;     /**< 0x08 Limit on other transfers to device.  Value * 16 bytes.  0 if I2C/PCIe disabled */
    U16 MaxUartBlockReceive;    /**< 0x0A Limit on UART transfer from device.  Value * 16 bytes before base64 encoding.  0 if UART is disabled */
    U16 MaxBinaryBlockReceive;  /**< 0x0C Limit on other transfers from device.  Value * 16 bytes.  0 if I2C/PCIe disabled */
    U16 ReservedEtoF;           /**< 0x0E */
    U32 MinimumVersion;         /**< 0x10 Minimum PDI version for device */
    U32 CurrentVersion;         /**< 0x14 Current PDI version for device */
    struct
    {
#ifdef BIG_ENDIAN
        U32 Modify              :   1;  /**< 0 for send.  Set if receive to request change to current value. */
        U32 CipherBlockCount    :   31; /**< Limit on UART transfer to device.  Value * 16 bytes.  0 if I2C/PCIe disabled */
#else
        U32 CipherBlockCount    :   31; /**< Limit on UART transfer to device.  Value * 16 bytes.  0 if I2C/PCIe disabled */
        U32 Modify              :   1;  /**< 0 for send.  Set if receive to request change to current value. */
#endif
    } CurrentUartReceive;               /**< 0x18 Current UART limit on transfers from device.  Value * 16 bytes before base64 encoding. */
    struct
    {
#ifdef BIG_ENDIAN
        U32 Modify              :   1;  /**< 0 for send.  Set if receive to request change to current value. */
        U32 CipherBlockCount    :   31; /**< Limit on UART transfer to device.  Value * 16 bytes.  0 if I2C/PCIe disabled */
#else
        U32 CipherBlockCount    :   31; /**< Limit on UART transfer to device.  Value * 16 bytes.  0 if I2C/PCIe disabled */
        U32 Modify              :   1;  /**< 0 for send.  Set if receive to request change to current value. */
#endif
    } CurrentBinaryReceive;             /**< 0x1C Current UART limit on transfers from device.  Value * 16 bytes before base64 encoding. */
    union
    {
        struct
        {
#ifdef BIG_ENDIAN
            U32     ModifyDeviceName        :   1;  /**< For Receive, set if DeviceName can be changed.
                                                         For Send, set if DeviceName contains new value */
            U32     ModifyKeepAliveInterval :   1;  /**< For Receive, set if KeepAliveInterval can be changed.
                                                         For Send, set if KeepAliveInterval contains new value */
            U32     PlaintextSupported      :   1;  /**< Set if encryption session doesn't need to be established to send commands */
            U32     P384Supported           :   1;  /**< Set if ECC-P384 may be used for public key encryption */
            U32     AesGcm256Supported      :   1;  /**< Set if 256-bit AES-GCM may be used for symmetric encryption */
            U32     BufferReadAllowed       :   1;  /**< Set if trace buffers are accessible via Read Register command */
            U32     ChangeCaptureTlbHeader  :   1;  /**< Set if CaptureTlbHeader is changeable */
            U32     NullUsernameAllowed     :   1;  /**< Set if NULL username may be set */
            U32     NullPasswordAllowed     :   1;  /**< Set if NULL password is allowed (no authentication necessary ) */
            U32     ClearPersist            :   1;  /**< For Send, set to clear SBR register values for all PTraces */
            U32     Reserved0to21           :   22;
#else
            U32     Reserved0to21           :   22;
            U32     ClearPersist            :   1;  /**< For Send, set to clear SBR register values for all PTraces */
            U32     NullPasswordAllowed     :   1;  /**< Set if NULL password is allowed (no authentication necessary ) */
            U32     NullUsernameAllowed     :   1;  /**< Set if NULL username may be set */
            U32     ChangeCaptureTlbHeader  :   1;  /**< Set if CaptureTlbHeader is changeable */
            U32     BufferReadAllowed       :   1;  /**< Set if trace buffers are accessible via Read Register command */
            U32     AesGcm256Supported      :   1;  /**< Set if 256-bit AES-GCM may be used for symmetric encryption */
            U32     P384Supported           :   1;  /**< Set if ECC-P384 may be used for public key encryption */
            U32     PlaintextSupported      :   1;  /**< Set if encryption session doesn't need to be established to send commands */
            U32     ModifyKeepAliveInterval :   1;  /**< For Receive, set if KeepAliveInterval can be changed.
                                                         For Send, set if KeepAliveInterval contains new value */
            U32     ModifyDeviceName        :   1;  /**< For Receive, set if DeviceName can be changed.
                                                         For Send, set if DeviceName contains new value */
#endif
        } Bits;
        U32 Dword;
    } DeviceFlags;                                      /**< 0x20 Flags related to device and all PTraces */
    U8              Reserved24to2A[ 10 ];               /**< 0x24 */
    U16             KeepAliveInterval;                  /**< 0x2E Maximum time allowed between Keep Alive commands, in seconds.  0xFFFF means disabled */
    U32             PageSupportBitmap[ 256 / 32 ];      /**< 0x30 Little endian bitmap of supported pages.  Set is supported.  Bit 0 of [0] (i.e. Page 0) is always set */
    U8              DeviceModel[ PDI_MODEL_SIZE_BYTES ];/**< 0x38 ASCII Model Name/Part Number.  NULL trailing characters. */
    U8              DeviceName[ PDI_NAME_SIZE_BYTES ];  /**< 0x48 ASCII nickname for device presented to user.  NULL trailing characters. */
    U8              SerialNumber[PDI_SERIAL_SIZE_BYTES];/**< 0x58 ASCII serial number of device */
    U32             ExtTriggerInBitmap;                 /**< 0x68 Bitset for indices of External Trigger In signals */
    PDI_PTRACE_PROP Ptrace[ 1 ];                        /**< 0x6C Variable array of PTraceCount size.  0x20 bytes per PTrace.  Index is PID assigned by FW */
}  PDI_PAGE_0, *PTR_PDI_PAGE_0;

/* This page is a passthrough of the IPAL_COMMAND and data buffers.

   The IPAL_COMMAND.SendBuffAddr is ignored.  If IPAL_COMMAND.SendBuffLen is non-zero, the send buffer is
   PDI_PAGE_1.Command.SendBuff.

   The IPAL_COMMAND.ReceiveBuffAddr is ignored.  If IPAL_COMMAND.ReveiveBuffLen is non-zero, the receive buffer is
   PDI_PAGE_1.Responce.ReceiveBuff.

   IPAL_STAT_INVALID_COMMAND shall be returned if the device FW has not implemented the requested command, or
   IPAL_STAT_INVALID_PARAMETER if a parameters is not recognized.  In response to either status, the library shall
   execute the command via register reads and writes.
   IPAL_AUTHENTICATION_FAILED is returned if the device requires encrypted data and IPAL_CAP_DATA_RETRIEVE is sent outside
   of a valid session.
*/
typedef struct
{
    U8                  PageNumber;         /**< 0x00 Always 1 */
    U8                  Version;            /**< 0x01 Version of page.  Always 0 */
    U16                 PageSizeBytes;      /**< 0x02 Size of entire data structure, in bytes */
    union
    {
        struct
        {
            U32                 IpalCommand[ 16 ];  /**< 0x08 IPAL_COMMAND */
            U32                 SendBuff[ 1 ];      /**< 0x18 Variable sized array IPAL_COMMAND */
        } Command;
        struct
        {
            U32                 IpalCmdStatus[2];         /**< 0x08 IPAL_COMMAND_STATUS */
            U32                 ReceiveBuff[ 1 ];      /**< 0x18 Variable sized array IPAL_COMMAND */
        } Response;
    }Dir;
} PDI_PAGE_1, *PTR_PDI_PAGE_1_CMD;


/* This page is a summary of capture state for all trace buffers */
typedef struct
{
    U8                  PageNumber;         /**< 0x00 Always 2 */
    U8                  Version;            /**< 0x01 Version of page.  Always 0 */
    U16                 PageSizeBytes;      /**< 0x02 Size of entire data structure, in bytes */
    U16                 PTraceCount;        /**< 0x04 Number of PTraces in device */
    U16                 Reserved6to7;
    U32                 PtraceState[ 1 ];   /**< 0x08 Variable sized array of PTrace State - IPAL_PTRACE_CAP */
} PDI_PAGE_2, *PTR_PDI_PAGE_2;


/**< Token Flags for Write Registers */
typedef union
{
    struct
    {
#ifdef BIG_ENDIAN
        U32 Reserved14to31  :   27;
        U32 GlobalMatch     :   1;  /**< 1 = Set Application Token to 0 for all PTraces that currently have ApplicationToken */
        U32 GlobalExclude   :   1;  /**< 1 = Set Application Tokens to 0 for all PTraces that don't currently match ApplicationToken */
        U32 GlobalClear     :   1;  /**< 1 = Set all Application Tokens to 0 for all PTraces */
        U32 GlobalForce     :   1;  /**< 1 = Application Token for all PTraces */
        U32 GlobalToken     :   1;  /**< 1 = Application Token for all PTrace without tokens */
#else
        U32 GlobalToken     :   1;  /**< 1 = Application Token for all PTrace without tokens */
        U32 GlobalForce     :   1;  /**< 1 = Application Token for all PTraces */
        U32 GlobalClear     :   1;  /**< 1 = Set all Application Tokens to 0 for all PTraces */
        U32 GlobalExclude   :   1;  /**< 1 = Set Application Tokens to 0 for all PTraces that don't currently match ApplicationToken */
        U32 GlobalMatch     :   1;  /**< 1 = Set Application Token to 0 for all PTraces that currently have ApplicationToken */
        U32 Reserved14to31  :   27;
#endif
    } Flags;
    U8  Bytes[4];
    U32 Dwords[1];
} PDI_TOKEN_FLAGS, *PTR_PDI_TOKEN_FLAGS;


/* This page is start/stop assistance */
typedef struct
{
    U8              PageNumber;         /**< 0x00 Always 3 */
    U8              Version;            /**< 0x01 Version of page.  Always 0 */
    U16             PageSizeBytes;      /**< 0x02 Size of entire data structure, in bytes */
    PDI_TOKEN_FLAGS Flags;              /**< Flags to determine interpretation of ApplicationToken */
    U32             TokenBitmap;        /**< Bitmap of PTraces to have ApplicationToken modified.  Bits for non-existent PIDs are ignored */
    U64             ApplicationToken;   /**< Value to be returned with buffer data.  Can be use for starting RTC or other purposes */
    U32             ActionBitmap;       /**< Bitmap of PIDs that will be started or stopped by this command */
    U32             StartStop;          /**< IPAL_SS_ACTION */
} PDI_PAGE_3, *PTR_PDI_PAGE_3;

typedef union
{
    PDI_PAGE_0  Page0;
    PDI_PAGE_1  Page1;
    PDI_PAGE_2  Page2;
    PDI_PAGE_3  Page3;
} PDI_PAGE_DATA, *PTR_PDI_PAGE_DATA;


/**
 *  @brief   Values for PDI_COMMAND_HEADER.Flags
 */
typedef enum
{
    PDI_COMMAND_FLAGS_ENCRYPTED  =   1,     /**< 0- Command.Body is plaintext, 1- Command.Body is encrypted */
    PDI_COMMAND_FLAGS_RELEASE_FORCE = 2,    /**< For PDI_COMMAND_OPCODE_RELEASE-- Perform release regardless of AppIndex and current reservation */
}PDI_COMMAND_FLAGS;

typedef struct
{
    U8                          Opcode;
    U8                          Flags;              /** Bitmap of PDI_COMMAND_FLAGS */
    U8                          Reserved2to3[ 2 ];
    U32                         BodyLength;         /**< Length of Command Body sent in bytes, excluding fill for cipher block */
    PDI_APP_INDEX               AppIndex;
} PDI_COMMAND_HEADER, *PTR_PDI_COMMAND_HEADER;


typedef struct
{
    U32 SessionId;
    U8  PageNumber;
    U8  Reserved5to7[ 3 ];
    U32 TransferLength;
    U32 ReservedCtoF; //qqq offset
} PDI_COMMAND_BODY_RECEIVE_PAGE, *PTR_PDI_COMMAND_BODY_RECEIVE_PAGE;

typedef struct
{
    U32                 SessionId;
    U8                  PageNumber;
    U8                  Reserved5to7[ 3 ];
    U32                 TransferLength;
    U32                 ReservedCtoF;
    PDI_PAGE_DATA       PageData;
} PDI_COMMAND_BODY_SEND_PAGE, *PTR_PDI_COMMAND_BODY_SEND_PAGE;

typedef union
{
    struct
    {
#ifdef BIG_ENDIAN
        U32 Reserved4to31   :   28;
        U32 AES_GCM         :   1;
        U32 AES_XTS         :   1;
        U32 RSA4098Bit      :   1;
        U32 Plaintext       :   1;
#else
        U32 Plaintext       :   1;
        U32 RSA4098Bit      :   1;
        U32 AES_XTS         :   1;
        U32 AES_GCM         :   1;
        U32 Reserved4to31   :   28;
#endif
    } Bits;
    U32 Dword;
} PDI_ENCRYPTION_BITMAP, *PTR_PDI_ENCRYPTION_BITMAP;

typedef union
{
    struct
    {
#ifdef BIG_ENDIAN
        U32 Reserved2to31       :   30;
        U32 SendAuthentication  :   1;
        U32 SendLibraryKey      :   1;
#else
        U32 SendLibraryKey      :   1;
        U32 SendAuthentication  :   1;
        U32 Reserved2to31       :   30;
#endif
    } Bits;
    U32 Dword;
} PDI_AUTHENTICATION_STEP, *PTR_PDI_AUTHENTICATION_STEP;


#define PDI_MAX_USER_NAME_CHAR  (16)
#define PDI_MAX_PASSPHRASE_CHAR (32)
#define PDI_4096_RSA_BLOCK_SIZE  (512)
typedef struct
{
    U8                          Username[ PDI_MAX_USER_NAME_CHAR ];
    U32                         Passphrase[ PDI_MAX_PASSPHRASE_CHAR ];
} PDI_USER_PASSPHRASE, *PTR_PDI_USER_PASSPHRASE;

#define PDI_4096_RSA_SIZE_BITS   ( 4096 )
#define PDI_4096_RSA_SIZE_BYTES  ( PDI_4096_RSA_SIZE_BITS / 8 )
#define PDI_4096_RSA_SIZE_WORDS  ( PDI_4096_RSA_SIZE_BYTES / sizeof( U32 ) )

#define PDI_4096_RSA_DER_SIZE_BYTES   (550)


typedef struct
{
    U8                          Bytes[ PDI_4096_RSA_SIZE_BYTES ];
    U32                         Dword[ PDI_4096_RSA_SIZE_WORDS ];
} PDI_RSA4096_KEY;



#define PDI_AES_128_KEYS_SIZE_BITS  ( 256 )
#define PDI_AES_128_KEYS_SIZE_BYTES ( PDI_AES_128_KEYS_SIZE_BITS / 8 )
#define PDI_AES_128_KEYS_SIZE_WORDS ( PDI_AES_128_KEYS_SIZE_BYTES / sizeof( U32 ) )

#define PDI_TWEAK_KEY_SIZE_BITS     ( 128 )
#define PDI_TWEAK_KEY_SIZE_BYTES    ( PDI_TWEAK_KEY_SIZE_BITS / 8 )
#define PDI_TWEAK_KEY_SIZE_WORDS    ( PDI_TWEAK_KEY_SIZE_BYTES / sizeof( U32 ) )

typedef struct
{
    struct
    {
        U8                      Bytes[ 256 / 8 ];
        U32                     Dword[ 256 / 32 ];
    } CipherKey;
    struct
    {
        U8                      Bytes[ 128 / 8 ];
        U32                     Dword[ 128 / 32 ];
    } TweakKey;
} PDI_AES256_KEY, *PTR_PDI_AES256_KEY;

typedef union
{
    struct
    {
#ifdef BIG_ENDIAN
        U32 Reserved_1_31       :   31;
        U32 UserPassphrase      :   1;
#else
        U32 UserPassphrase      :   1;
        U32 Reserved_1_31       :   31;
#endif
    } Bits;
    U32 Dword;
} PDI_AUTHENTICATION_METHOD, *PTR_PDI_AUTHENTICATION_METHOD;


typedef struct
{
    U32                         SessionId;
    PDI_ENCRYPTION_BITMAP       CurrentEncryption;  /**< Encryption type for enclosed key and response key  */
    PDI_ENCRYPTION_BITMAP       DesiredEncryption;
    PDI_AUTHENTICATION_STEP     Step;
    PDI_AUTHENTICATION_METHOD   Method;
    U32                         Reserved24to27[ 2 ];
    union
    {
        struct
        {
            PDI_USER_PASSPHRASE     UserPassphrase; /**< Plaintext user and passphrase */
            U32                     Salt;           /**< Plaintext echo of salt from Ptrace */
        } AuthenticationPlaintext;                  /**< Plaintext of SendAuthentication step.  NOT TRANSMITTED */

        PDI_RSA4096_KEY     Rsa4096Key;             /**< Plaintext Library Public Key sent during SendLibraryKey step */

        struct
        {
            U32 Blob[ PDI_4096_RSA_SIZE_WORDS ];
        } AuthenticationBlob;                       /**< Encrypted blob transmitted during SendAuthentication step */
        U32                     Dword[ 1 ];
        U8                      Byte[ 1 ];
    } Credentials;
} PDI_COMMAND_BODY_AUTHENTICATE, *PTR_PDI_COMMAND_BODY_AUTHENTICATE;

typedef struct
{
    U32                         SessionId;
    U32                         Reserved4toF[ 3 ];
    union
    {
        PDI_USER_PASSPHRASE     UserPassphrase[ 2 ];        /**< UserPassphrase[0] is current.  UserPassphrase[1] is new */
        U32                     Dword[ 1 ];
        U8                      Byte[ 1 ];
    } Credentials;
} PDI_COMMAND_BODY_CHANGE_AUTHENTICATION, *PTR_PDI_COMMAND_BODY_CHANGE_AUTHENTICATION;

typedef PDI_SESSIONID_BLOCK PDI_COMMAND_BODY_KEEP_ALIVE, *PTR_PDI_COMMAND_BODY_KEEP_ALIVE;    /**< Keep Alive only needs valid SessionId */

typedef struct
{
    U32     SessionId;
    U32     RegisterCount;
    U64     RegisterAddress;
} PDI_COMMAND_BODY_READ_REGISTERS, *PTR_PDI_COMMAND_BODY_READ_REGISTERS;

typedef struct
{
    U32             SessionId;          /**< SessionId for validation */
    U32             RegisterCount;      /**< Number of registers to write.  May be 0 if only changing Application Token */
    U64             RegisterAddress;    /**< First PTrace register to write.  May be 0 if RegisterCount is 0 */
    U32             RegisterValue[ 1 ]; /**< Variable sized array with RegisterCount entries */
} PDI_COMMAND_BODY_WRITE_REGISTERS, *PTR_PDI_COMMAND_BODY_WRITE_REGISTERS;

typedef struct
{
    U32             SessionId;          /**< SessionId for validation */
    PDI_TOKEN_FLAGS Flags;              /**< Flags to determine interpretation of ApplicationToken */
    U32             TokenBitmap;        /**< Bitmap of PTraces to be assigned ApplicationToken if BitmapToken is set. */
    U64             ApplicationToken;   /**< Value to be returned with buffer data.  Can be use for starting RTC or other purposes */
} PDI_COMMAND_BODY_SET_APP_TOKEN, *PTR_PDI_COMMAND_BODY_SET_APP_TOKEN;

typedef struct
{
    U32 WriteRegister;                  /**< Address of register to be written */
    U32 WriteValue;                     /**< Value to be written to WriteRegister */
    U32 ReadRegister;                   /**< Register to be read.  Value will be returned in response.  May be same as WriteRegister */
} PDI_REGISTER_TRIPLET, *PTR_PDI_REGISTER_TRIPLET;

typedef struct
{
    U32                     SessionId;      /**< SessionId for validation */
    U32                     TripletCount;   /**< Number of triplets in triplet array */
    PDI_REGISTER_TRIPLET    Triplet[ 1 ];   /**< Variable sized array with RegisterCount entries */
} PDI_COMMAND_BODY_WRITE_READ_REGISTERS, *PTR_PDI_COMMAND_BODY_WRITE_READ_REGISTERS;

typedef struct
{
    U32     SessionId;          /**< SessionId for validation */
    U32     BufferOffset;
    U32     BufferByteCount;
    U32     ReservedCtoF;
    U64     PTraceBaseAddress;  /**< Lowest register address for the PTrace to read buffer from */
} PDI_COMMAND_BODY_READ_BUFFER, *PTR_PDI_COMMAND_BODY_READ_BUFFER;

typedef struct
{
    U32     SessionId;          /**< SessionId for validation */
    U32     PIDBitmap;          /**< Bitmap of PIDs to debug.  Non-existent PIDs are ignored */
    U32     CIDBitmap;          /**< Bitmap of CIDs to debug.  Ignored for non-condition actions.  Non-existent CIDs are ignored */
    U32     Action;             /**< IPAL_DBG_ACT */
    U64     Reference;          /**< Value entered in log.  Could be timestamp, command count, or command */
} PDI_COMMAND_BODY_DEBUG, *PTR_PDI_COMMAND_BODY_DEBUG;

/**< This structure is used for PDI_COMMAND_OPCODE_RESERVE command. */
typedef struct
{
    U8  SetDID;                 /**< Device ID to use in responses.  May be changed by issuing another RESERVE command.  Cleared by RELEASE */
    U8  Reserved1to3[3];
} PDI_COMMAND_BODY_RESERVE, *PTR_PDI_COMMAND_BODY_RESERVE;

typedef PDI_SESSIONID_BLOCK PDI_COMMAND_BODY_RESECURE, *PTR_PDI_COMMAND_BODY_RESECURE;    /**< Resecure only needs valid SessionId */

typedef union
{
    PDI_COMMAND_HEADER  Header;
    PDI_CIPHER_BLOCK    CipherBlock[1];     /**< Variable number of encryption blocks */
    struct
    {
        PDI_COMMAND_HEADER      Header;
        union   {
            /* Ping, Check Reservation, and Release only use the header and have no body */
            PDI_CIPHER_BLOCK                        Blob[1];                /**< Variable number of encrypted blocks */
            PDI_SESSIONID_BLOCK                     SessionIdBlock;         /**< Only SessionId is defined.  Used to validate decryption */
            PDI_COMMAND_BODY_RECEIVE_PAGE           ReceivePage;
            PDI_COMMAND_BODY_SEND_PAGE              SendPage;
            PDI_COMMAND_BODY_AUTHENTICATE           Authenticate;
            PDI_COMMAND_BODY_CHANGE_AUTHENTICATION  ChangeAuthentication;
            PDI_COMMAND_BODY_KEEP_ALIVE             KeepAlive;
            PDI_COMMAND_BODY_READ_REGISTERS         ReadRegisters;
            PDI_COMMAND_BODY_WRITE_REGISTERS        WriteRegisters;
            PDI_COMMAND_BODY_RESECURE               Resecure;
            PDI_COMMAND_BODY_RESERVE                Reservation;            /**< For PDI_COMMAND_RESERVE */
            PDI_COMMAND_BODY_READ_BUFFER            ReadBuffer;
            PDI_COMMAND_BODY_DEBUG                  Debug;
            PDI_COMMAND_BODY_WRITE_READ_REGISTERS   WriteReadRegisters;
        } Body;

    } Command;
    U32                 Dwords[1];
    U8                  Bytes[1];
} PDI_COMMAND, *PTR_PDI_COMMAND;

typedef struct
{
    U32                         Status;
    U32                         ExtendedStatus;
    U32                         BodyLength;         /**< Length of Status Body sent in bytes, excluding fill for cipher block */
    U32                         ReservedCtoF;
} PDI_STATUS_HEADER, *PTR_PDI_STATUS_HEADER;

typedef struct
{
    U32                         SessionId;
    U32                         Reserved4toF[ 3 ];
    union
    {
        PDI_RSA4096_KEY         Rsa4096Key;
        PDI_AES256_KEY          Aes256Key;
        U32                     Dword[ 1 ];
        U8                      Byte[ 1 ];
    } Keys;
} PDI_RESPONSE_BODY_AUTHENTICATE, *PTR_PDI_RESPONSE_BODY_AUTHENTICATE;

typedef U32 PDI_RESPONSE_BODY_READ_BUFFER, *PTR_PDI_RESPONSE_BODY_READ_BUFFER;

typedef struct
{
    U32     RegisterValue[1];
} PDI_RESPONSE_BODY_READ_REGISTERS, *PTR_PDI_RESPONSE_BODY_READ_REGISTERS;


typedef union
{
    PDI_STATUS_HEADER   Header;
    PDI_CIPHER_BLOCK    CipherBlock[ 1 ];
    struct
    {
        PDI_STATUS_HEADER   Header;
        union
        {
            PDI_RESPONSE_BODY_AUTHENTICATE      Authenticate;
            PDI_RESPONSE_BODY_READ_BUFFER       ReadBuffer;     // IPAL_BUFFER_DATA
            PDI_RESPONSE_BODY_READ_REGISTERS    ReadRegisters;
            PDI_PAGE_DATA                       ReceivePage;
            U32                                 Dword[ 1 ];
            U8                                  Byte[ 1 ];
        } Body;
    } Response;
    U32 Dwords[ 1 ];
    U8  Bytes[ 1 ];
} PDI_RESPONSE, *PTR_PDI_RESPONSE;

#endif /* __PDI_COMMANDS_H__ */

