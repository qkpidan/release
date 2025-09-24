/***************************************************************************
 *                                                                         *
 *  (c) 2008-2017 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  scsiUnitAttention.h
 *          Title:  SSP Target Interface API
 *     Programmer:  Shankar More
 *  Creation Date:  April 04, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   ------------------------------------------------------
 *  07/14/17  BP    SCGCQ01395903: Cleaned up function header comments.
 *  05/04/16  BP    SCGCQ01074057: Consolidated SCSI status enumeration.
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT elements to SCSI.
 *  03/28/16  BP    SCGCQ01046330: Removed file elements unrelated to unit
 *                  attention as part of SCSI command handler rework.
 *  03/14/16  BP    SCGCQ01046327: Added comments to command status struct.
 *  12/09/15  BP    SCGCQ00983750: Clarified parameter of extended SCSI
 *                  command handler.
 *  12/09/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  Defintions and prototypes for handling SCSI unit attention.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _SCSI_UNIT_ATTENTION_H
#define _SCSI_UNIT_ATTENTION_H

/** @addtogroup scsiUnitAttention
 *  @{ */

/** Maximum number of initiator for the Unit Attention */
#define SCSI_NUM_INITIATORS                                (16)

/** Maximum TargetId (determines number of UA tables) */
#define SCSI_MAX_TARGET_ID                                 (HALI_MAX_IOC)

/** Unit Attention condition can be established with below scopes. */
typedef enum _SCSI_UNIT_ATTENTION_SETTING
{
    /** Unit Attention condition should be established for all known initiators. */
    SCSI_UA_GLOBAL,

    /** Unit Attention condition should be established only for specific initiator. */
    SCSI_UA_SPECIFIC_INITIATOR,

    /** Unit Attention condition should be established for all initiators except
     *  a particular initiator.
     */
    SCSI_UA_EXCLUDE_INITIATOR
} SCSI_UNIT_ATTENTION_SETTING, *PTR_SCSI_UNIT_ATTENTION_SETTING;


/** Unit Attention data. Indicates that UA is pending and values of ASC and ASCQ fields
 *  to be sent to initiator along with Unit Attention pending sense key. Returned by
 *  APIs that retrieve unit attention information.
 */
typedef struct _SCSI_UA_DATA
{
    /** UA Valid Flag. Indicates that UA is pending and values of ASC and ASCQ fields
     *  are valid.
     */
    U16 UAValid;

    /** ASC/ASCQ value to be sent as a part of UA    */
    union _AscAscq
    {
        /** ASC/ASCQ value as fields */
        struct _Fields
        {
            /** ASCQ value to be sent as a part of UA    */
            U16 ASCQ : 8;

            /** ASC value to be sent as a part of UA     */
            U16 ASC : 8;

        }Fields;

        /** ASC/ASCQ value as 16 bit word    */
        U16 Word;
    } AscAscq;

}SCSI_UA_DATA, *PTR_SCSI_UA_DATA;

/** Structure to keeps track of the initiators that we've sent
 *  a unit attention.
 */
typedef struct _SCSI_INITIATOR_INFO
{
    U32 InitiatorId;           /**<  Initiator identifier */
    U64 LastSeenTick;          /**<  Time when this initiator was last seen */
    SCSI_UA_DATA UaData;  /**<  UA information for this initiator */
} SCSI_INITIATOR_INFO, *PTR_SCSI_INITIATOR_INFO;


/** Tracks the Unit Attention control/status of targets */
typedef struct SCSI_UA
{
    /** Number of initiators in the UA table */
    U8 KnownInitiatorsCount[SCSI_MAX_TARGET_ID];

    /** UA registration array. This array holds information about initiators for
     *  which a Unit Attention has been sent or whether we are talking to the
     *  initiator for the very first time
     */
    SCSI_INITIATOR_INFO ScsiInitiatorList[SCSI_MAX_TARGET_ID][SCSI_NUM_INITIATORS];

}SCSI_UA, *PTR_SCSI_UA;


/** Macro for checking if API return value is success */
#define SCSI_IS_SUCCESS(returnStatus)   (returnStatus == SCSI_STATUS_CMD_SUCCESS)

/**
 * @Name:   scsiUaInit()
 *
 * @Description:  Allocates the Unit Attention structure needed for handling
 *                SCSI commands.
 *
 * @note   The init API faults in case of severe errors like memory allocation
 *         failure and may not return in that case.
 *         Fault code #FAULT_SCSI_FATAL_INIT_FAILED with line number should
 *         point to the point of failure.
 *
 *****************************************************************************/
void scsiUaInit( void );


/**
 * @Name:   scsiSendStatus()
 *
 * @Description: Sends Response/Status to the host based on the parameter passed.
 *               This API get called by the Command Handler after a command is
 *               processed. The User/Extended Cmd Handler can also call this API
 *               directly to a response or it can let the Command Handler send
 *               send the response by sending the response/status data in the
 *               callback function parameter (PtrCmdData). (Note: If no
 *               status data is sent by the Extended Cmd Handler then no action
 *               is taken by the cmd handler thread.)
 *               The sense data is sent, as appropriate, according to the
 *               RetTypCmdStatus value.
 *
 * @param PtrCmdData     Pointer to command data structure, containing the
 *                       response code, sense data, and RetTypeCmdStatus for
 *                       interpreting the other data in structure
 *
 * @return  SCSI_CMD_STATUS indicating success or failure of IO.
 *
 * @note This function has multiple returns.
 *
 *****************************************************************************/
SCSI_CMD_STATUS scsiSendStatus( PTR_SCSI_CMD_DATA PtrCmdData );


/**
 * @Name:   scsiCheckUnitAttention()
 *
 * @Description:  Check to see if we need to send a unit attention to the
 *                initiator for a given SCSI target.
 *
 *                The initiator might be unknown to us. This can happen for
 *                example if this is the first IO from this initiator. In this case
 *                the API would indicate that UA is pending and return ASC/ASCQ
 *                as POWER ON, RESET OR BUS DEVICE RESET OCCURRED (ASC 29,ASCQ 0)
 *
 *                If the initiator is known initiator, and if there is a pending
 *                UA for this initiator then that would be returned.
 *
 *                In any case, the initiator entry would be added to table of known
 *                initiators and time tick when an initiator was last seen would
 *                also be refreshed.
 *
 * @param TargetId      Identifier of SCSI target. Must be < SCSI_MAX_TARGET_ID.
 * @param InitiatorId   Identifier of Initiator to check
 *
 * @return #SCSI_UA_DATA Data structure indicating whether UA is pending and
 *                           which ASC ASCQ code should be sent for the UA.
 *
 * @note    This function also clears pending Unit Attention condition
 *
 *****************************************************************************/
SCSI_UA_DATA scsiCheckUnitAttention( U32 TargetId, U32 InitiatorId );


/**
 * @Name:   scsiPeekUnitAttention()
 *
 * @Description:  Check to see if we need to send a unit attention to the
 *                initiator for a given SCSI target.
 *
 *                The initiator might be unknown to us. This can happen for
 *                example if this is the first IO from this initiator. In this case
 *                the API would indicate that UA is pending and return ASC/ASCQ
 *                as POWER ON, RESET OR BUS DEVICE RESET OCCURRED (ASC 29,ASCQ 0)
 *
 *                If the initiator is known initiator, and if there is a pending
 *                UA for this initiator then that would be returned.
 *
 *                In any case, the initiator entry would be added to table of known
 *                initiators and time tick when an initiator was last seen would
 *                also be refreshed.
 *
 * @param TargetId      Identifier of SCSI target. Must be < SCSI_MAX_TARGET_ID.
 * @param InitiatorId   Identifier of Initiator to check
 *
 * @return #SCSI_UA_DATA Data structure indicating whether UA is pending and
 *                           which ASC ASCQ code should be sent for the UA.
 *
 * @note          This function DOES NOT CLEAR pending Unit Attention condition
 *
 *****************************************************************************/
SCSI_UA_DATA scsiPeekUnitAttention( U32 TargetId, U32 InitiatorId );


/**
 * @Name:   scsiSetUnitAttention()
 *
 * @Description:  Sets unit attention condition for particular initiator of a
 *                given SCSI target.
 *
 * @param TargetId      Identifier of SCSI target. Must be < SCSI_MAX_TARGET_ID.
 *
 * @param InitiatorId   Identification of the Initiator to set unit attention
 *
 * @param UASettings    Scope over which UA needs to be established.
 *
 * @param UAType        16 bit number made by upper 8 bit ASC and lower 8 bit ASCQ
 *                      value. If we receive IO from initiator, a sense key of UNIT
 *                      ATTENTION will be sent along with this ASC/ASCQ value.
 *
 * @note The API ignores the InitiatorId parameter for SCSI_UA_GLOBAL case. In
 *       this case the unit attention condition will be established for all
 *       known initiators. Initiator indicated with InitiatorId will not be added
 *       to the known list of initiators here.
 *
 *****************************************************************************/
void scsiSetUnitAttention( U32 TargetId,
                           U32 InitiatorId,
                           SCSI_UNIT_ATTENTION_SETTING UASettings,
                           U16 UAType );


/**
 * @Name:   scsiResetInitiatorList()
 *
 * @Description: Reset the initiator list of a given SCSI target. The initiator
 *               list is used to keep track of unit attention.
 *               This function gets called at the time of bootup/initialization.
 *
 * @param TargetId      Identifier of SCSI target. Must be < SCSI_MAX_TARGET_ID.
 *
 *****************************************************************************/
void scsiResetInitiatorList( U32 TargetId );


/**
 * @Name:   scsiUpdateInitiatorTimestamp()
 *
 * @Description:  Updates last seen timestamp value for a particular initiator
 *                in the UA initiator table for a given SCSI target.
 *
 * @param TargetId      Identifier of SCSI target. Must be < SCSI_MAX_TARGET_ID.
 * @param InitiatorId   Identifier of Initiator to check
 *
 *****************************************************************************/
void scsiUpdateInitiatorTimestamp( U32 TargetId, U32 InitiatorId );


/** @} */
#endif
