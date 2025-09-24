/***************************************************************************
 *                                                                         *
 *  (c) 2008-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  scsiUnitAttention.c
 *          Title:  SCSI unit attention implementation
 *     Programmer:  Shankar More
 *  Creation Date:  March 19th 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   ------------------------------------------------------
 *  02/27/23  JA    DCSG01429856: CSET of DCSG01401225: Fix the sense code
 *                                for authentication errors
 *  05/17/21  ASV   DCSG00954233: CSET of DCSG00315593: Added handling for
 *                                SCSI_STATUS_DATA_FW_SIG_FAILED.
 *  04/25/20  JA    DCSG00118336: Added handling for Invalid Param scsi status
 *  04/03/19  PU    PEXSW-1037: Coverity Fixes for 22413, 22412 - Uninitialized
 *                  Scalar Variables
 *  07/14/17  BP    SCGCQ01395903: Added null parameter checks.
 *  06/02/16  BP    SCGCQ01086573: Added macros for SCSI sense data fields.
 *  05/11/16  KAM   SCGCQ00896527: Updates to scsiSendStatus
 *  05/04/16  BP    SCGCQ01074057: Removed unused status type checks.
 *  03/31/16  BP    SCGCQ01046333: Renamed SSPT elements to SCSI.
 *  03/28/16  BP    SCGCQ01046330: Removed file elements unrelated to unit
 *                  attention. Renamed file from haliSspTApi.c.
 *  03/14/16  BP    SCGCQ01046327: Changed doxygen-style comments and
 *                  declared local functions as static.
 *  03/14/16  BP    Initial version for Dragon seeded from Cub.
 *
 *  Description
 *  ------------
 *  Contains Unit Attention functions for SCSI.
 *
 *-------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "scsiCmdHandler.h"
#include "scsiUnitAttention.h"
#include "scsiTransport.h"
#include <stdio.h>  /* For fprintf() */

/* SCSI Unit Attention */
PTR_SCSI_UA gPtrScsiUa = NULL;

#define SCSI_ASC_ASCQ_ACK_NAK_TIMEOUT           (((U16)0x4B)<<8 | 0x03)
#define SCSI_ASC_ASCQ_NAK_RECEIVED              (((U16)0x4B)<<8 | 0x04)
#define SCSI_ASC_ASCQ_WRT_DATA_OFF_ERROR        (((U16)0x4B)<<8 | 0x05)
#define SCSI_ASC_ASCQ_WRT_DATA_IU_TOO_SHORT     (((U16)0x0E)<<8 | 0x01)
#define SCSI_ASC_ASCQ_INVALID_TPTG_RCVD         (((U16)0x4B)<<8 | 0x01)
#define SCSI_ASC_ASCQ_WRT_TOO_MUCH_WRITE_DATA   (((U16)0x4B)<<8 | 0x02)
#define SCSI_ASC_ASCQ_WRT_CONN_LOST             (((U16)0x4B)<<8 | 0x07)


/**
 * @Name:   scsiUaInit()
 *
 * @Description:  Allocates the Unit Attention structure needed for handling
 *                SCSI commands.
 *
 * @note   The init API faults in case of severe errors like memory allocation
 *         failure and may not return in that case.
 *         Fault code FAULT_SCSI_FATAL_INIT_FAILED with line number should
 *         point to the point of failure.
 *
 *****************************************************************************/
void scsiUaInit( void )
{
    if( gPtrScsiUa != NULL )
    {
            /* Fault routine also inserts line number where fault occured so
             * single fault code is sufficient to locate exactly why we faulted
             */
            fwFault( FAULT_SCSI_FATAL_INIT_FAILED );
    }
    else
    {
        /* Allocate a new Unit Attention structure */
        gPtrScsiUa = haliMalloc(HALI_MEMORY_ID_IMEM,
                                 sizeof( SCSI_UA ) );
        if( gPtrScsiUa == NULL )
        {
            /* Fault routine also inserts line number where fault occured so
             * single fault code is sufficient to locate exactly why we faulted
             */
            fwFault( FAULT_SCSI_FATAL_INIT_FAILED );
        }
    }
}


/**
 * @Name:   scsiAssignStatus()
 *
 * @Description: This API composes Response/Status frame data based on the
 *               parameter passed. Sense data is composed based on the
 *               SPC spec and cmd status returned. Default value of sense
 *               data sent to host is SK_HARDWARE_ERROR (need to check).
 *
 * @param PtrCmdData   Structure containing the response data, including
 *                     response code, sense data, and RetTypCmdStatus for
 *                     interpreting the other data in structure.
 *
 *****************************************************************************/
static void scsiAssignStatus( PTR_SCSI_CMD_DATA PtrCmdData )
{
    if( PtrCmdData != NULL )
    {
        PU8  ptrSensekey = &(PtrCmdData->Response.RspOrSnsData.SenseData.Sensekey);
        PU16 ptrAscAscq  = &(PtrCmdData->Response.RspOrSnsData.SenseData.AscAscq);
        SCSI_CMD_STATUS retTypeCmdStatus = PtrCmdData->Response.RetTypCmdStatus;

        /* Check if the frame size or CDB is invalid, send illegal request
         * sense data to the host
         */
        if( retTypeCmdStatus == SCSI_STATUS_CMD_SCSI_CDB_INVALID )
        {
            /* Assigning sense data for illegal SSP Request */
            *ptrSensekey = SK_ILLEGAL_REQUEST;
            *ptrAscAscq = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_CDB);
        }
        else if ( retTypeCmdStatus == SCSI_STATUS_CMD_INVALID_PARAM )
        {
           /* Assigning sense data for invalid USD image header */
            *ptrSensekey = SK_ILLEGAL_REQUEST;
            *ptrAscAscq = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INVALID_FIELD_IN_PARAM_LIST);
        }
        else if( (retTypeCmdStatus == SCSI_STATUS_DATA_FLASH_RD_ERR) ||
                 (retTypeCmdStatus == SCSI_STATUS_DATA_FLASH_WRT_ERR) )
        {
            /* Assigning internal target error */
            *ptrSensekey = SK_HARDWARE_ERROR;
            *ptrAscAscq = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INTERNAL_TARGET_FAILURE);
        }
        else if( retTypeCmdStatus == SCSI_STATUS_DATA_FW_SIG_FAILED )
        {
            /* Assigning internal target error */
            *ptrSensekey = SK_ABORTED_COMMAND;
            *ptrAscAscq = SCSI3_ASC_ASCQ_DIGITAL_SIG_VALIDATION_FAIL;
        }
        else
        {
            /* Assigning Default sense data for failure case */
            *ptrSensekey = SK_HARDWARE_ERROR;
            *ptrAscAscq = SCSI_ASC_TO_ASCASCQ(SCSI3_ASC_INSUFFICIENT_RESOURCES);
        }
        PtrCmdData->Response.RspOrSnsData.SenseData.SenseKeySpecific = 0;
    }
}


/**
 * @Name:   scsiGetUAPriority()
 *
 * @Description: This function returns a priority for the input
 *               Unit Attention ASC/ASCQ value. Priority based
 *               off of the Unit Attention precedence schema in
 *               the SAM spec.
 *
 * @param UAType     16-bit number made by upper 8-bit ASC and
 *                   lower 8-bit ASCQ value. If we receive IO
 *                   from initiator, a sense key of UNIT
 *                   ATTENTION will be sent along with this
 *                   ASC/ASCQ value.
 *
 * @return Priority  Currently a value from 0 to 8.
 *                   Higher priority means higher precedence.
 *
 *****************************************************************************/
static U8 scsiGetUAPriority( U16 UAType )
{
    U8 priority;

    /* Check pending UA condition */
    switch( UAType )
    {
       case SCSI3_ASC_ASCQ_PWR_ON_OR_BUS_RESET:
           priority = 8;
           break;

       case SCSI3_ASC_ASCQ_POWER_ON_OCCURRED:
       case SCSI3_ASC_ASCQ_DEVICE_INTERNAL_RESET:
           priority = 7;
           break;

       /* TBD: Need to add "protocol specific" conditions for priority 6 */
       case SCSI3_ASC_ASCQ_SCSI_BUS_RESET_OCCURRED:
       case SCSI3_ASC_ASCQ_MICROCODE_HAS_CHANGED:
           priority = 6;
           break;

       case SCSI3_ASC_ASCQ_BUS_DEV_RESET_FUNC_OCCURRED:
           priority = 5;
           break;

       case SCSI3_ASC_ASCQ_I_T_NEXUS_LOSS_OCCURRED:
           priority = 4;
           break;

       case SCSI3_ASC_ASCQ_CMDS_CLEARED_BY_POWER_LOSS:
           priority = 3;
           break;

       case SCSI3_ASC_ASCQ_NO_SENSE:            /* No pending UA condition */
           priority = 0;
           break;

       default:
          /* Spec says UA conditions with lowest precedence level, an ASCQ of 0
           * is higher precedence than non-zero ASCQ.
           */
          if(( UAType & SCSI3_ASCQ_MASK ) == 0 )
          {
              priority = 2;
          }
          else
          {
              priority = 1;
          }
          break;
    }

    return priority;
}


/**
 * @Name:   scsiSetHighestPrecedenceUA()
 *
 * @Description: This function sets highest precedence Unit
 *               Attention condition between pending condition
 *               if present and new condition.
 *
 * @param NewUAType     16-bit number made by upper 8-bit ASC
 *                      and lower 8-bit ASCQ value. If we
 *                      receive IO from initiator, a sense key
 *                      of UNIT ATTENTION will be sent along
 *                      with this ASC/ASCQ value.
 *
 * @param PtrUAData     Pointer to pending Unit Attention
 *                      Data (if any)
 *
 *****************************************************************************/
static void scsiSetHighestPrecedenceUA(U16 NewUAType, PTR_SCSI_UA_DATA PtrUAData )
{
    /* Priority based off of UA precedence scheme in SAM spec.
     * Higher priority means higher precedence. */
    U8 newPriority, oldPriority;

    if( PtrUAData != NULL )
    {
        /* Check pending UA condition */
        if( PtrUAData->UAValid == TRUE )
        {
            oldPriority = scsiGetUAPriority( PtrUAData->AscAscq.Word );
        }
        else
        {
            /* No pending UA. Assign lowest priority */
            oldPriority = 0;
        }

        /* Get priority for new UA condition */
        newPriority = scsiGetUAPriority( NewUAType );

        /* If new UA condition to be stored */
        if( newPriority > oldPriority )
        {
            PtrUAData->AscAscq.Word = NewUAType;
        }
        PtrUAData->UAValid = TRUE;
    }
}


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
SCSI_CMD_STATUS scsiSendStatus( PTR_SCSI_CMD_DATA PtrCmdData )
{
    if( PtrCmdData == NULL )
    {
        return SCSI_STATUS_CMD_NULL_PARAM;
    }

    /* Checking the return status for the type of Resp Frm to send */
    switch(PtrCmdData->Response.RetTypCmdStatus)
    {
        case SCSI_STATUS_CMD_SUCCESS:
            /* Associating good Rsp Code for successful command */
            PtrCmdData->Response.StatusCode = SCSI3_STS_GOOD;
            PtrCmdData->Response.SenseDataPresent = FALSE;
            break;

        case SCSI_STATUS_CMD_LUN_INVALID:
            /* Sense data is not associated with this failure status */
            PtrCmdData->Response.SenseDataPresent = FALSE;
            break;

        /* Sense/status data will be assigned for all these cases, so
         * they have a single break among them. */
        case SCSI_STATUS_CMD_FAILURE_WITHOUT_SENSE:
        case SCSI_STATUS_CMD_SCSI_CDB_INVALID:
        case SCSI_STATUS_DATA_FLASH_RD_ERR:
        case SCSI_STATUS_DATA_FLASH_WRT_ERR:
        case SCSI_STATUS_CMD_INVALID_PARAM:
        case SCSI_STATUS_DATA_FW_SIG_FAILED:
        case SCSI_STATUS_DATA_CANT_VERIFY_FW_SIG:
            /* Associating sense data for unsuccesful command */
            PtrCmdData->Response.StatusCode = SCSI3_STS_CHECK_CONDITION;
            PtrCmdData->Response.SenseDataPresent = TRUE;
            scsiAssignStatus(PtrCmdData);
            break;

        /* Sense data was assigned by the processing API, so response
         * is sent without calling scsiAssignStatus(). */
        case SCSI_STATUS_CMD_FAILURE_WITH_SENSE:
            PtrCmdData->Response.StatusCode = SCSI3_STS_CHECK_CONDITION;
            PtrCmdData->Response.SenseDataPresent = TRUE;
            break;

        default:
            /** Unexpected code got executed */
            haliAssert(0, FAULT_CODE_BUG);
            break;
    }

    return scsiCmdSendResponse(&(PtrCmdData->Response), PtrCmdData->PtrTransportData);
}


/**
 * @Name:   scsiUpdateInitiatorEntry()
 *
 * @Description:  Checks to see if we have an initiator in UA list.
 *                If present, update the initiator timestamp.
 *                If not, then creates a placeholder entry using the initiator
 *                identifier and default ASC/ASCQ. These are updated later
 *                by the caller APIs.
 *
 * @param TargetId      Identifier of SCSI target. Must be < SCSI_MAX_TARGET_ID.
 * @param PtrScsiUa     Pointer to Unit Attention control
 * @param InitiatorId   Initiator identifier
 * @param PtrUaData     Out parameter where UA data would be returned
 *
 * @return Initiator index
 *
 *****************************************************************************/
static U32 scsiUpdateInitiatorEntry( U32 TargetId,
                                     PTR_SCSI_UA PtrScsiUa,
                                     U32 InitiatorId,
                                     PTR_SCSI_UA_DATA PtrUaData)
{
    U32 initiatorIndx, lruIndex = 0;
    BOOL found = 0;
    U64 lastSeenTickCount;

    /* Check if PtrIoCntrlBlk is valid. */
    haliAssert( PtrScsiUa, FAULT_CODE_BUG );
    haliAssert( PtrUaData, FAULT_CODE_BUG );
    haliAssert( TargetId < SCSI_MAX_TARGET_ID, FAULT_CODE_BUG );

    lastSeenTickCount = PtrScsiUa->ScsiInitiatorList[TargetId][0].LastSeenTick;

    /* Try to locate initiator with least time tick value.  */
    for( initiatorIndx = 0;
         initiatorIndx < PtrScsiUa->KnownInitiatorsCount[TargetId];
         initiatorIndx++ )
    {
        /* Check to see if the initiator is already in the initiator table */
        if( PtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].InitiatorId == InitiatorId )
        {
            /* Initiator exists in the initiator table already.
             * Get UA data and break from the loop
             */
            *PtrUaData = PtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].UaData;

            found = TRUE;
            break;
        }
        if( PtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].LastSeenTick.Value <
                                                                lastSeenTickCount.Value )
        {
            lruIndex = initiatorIndx;
            lastSeenTickCount = PtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].LastSeenTick;
        }
    }

    if( !found )
    {
        if( PtrScsiUa->KnownInitiatorsCount[TargetId] < SCSI_NUM_INITIATORS )
        {
            /* We have empty place so no need to replace existing initiator.
             * Add new entry at empty location at the end of the array. */
            lruIndex = PtrScsiUa->KnownInitiatorsCount[TargetId];

            /* There hasn't been an overflow. Increment known number of initiators */
            PtrScsiUa->KnownInitiatorsCount[TargetId]++;
        }

        /* Add initiator entry. */
        PtrScsiUa->ScsiInitiatorList[TargetId][lruIndex].InitiatorId  = InitiatorId;

        /* Since initiator is newly added, return default UA data. */
        PtrUaData->AscAscq.Fields.ASC = SCSI3_ASC_POWER_ON_OR_BUS_RESET;
        PtrUaData->AscAscq.Fields.ASCQ = 0;
        PtrUaData->UAValid = TRUE;

        PtrScsiUa->ScsiInitiatorList[TargetId][lruIndex].UaData = *PtrUaData;

        initiatorIndx = lruIndex;
    }

    /* Refresh initiator tick */
    PtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].LastSeenTick =
                                                             haliOsGetTimeStamp();

    return initiatorIndx;
}


/**
 *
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
 * @return SCSI_UA_DATA Data structure indicating whether UA is pending and
 *                      which ASC ASCQ code should be sent for the UA.
 *
 * @note    This function also clears pending Unit Attention condition
 *
 *****************************************************************************/
SCSI_UA_DATA scsiCheckUnitAttention( U32 TargetId, U32 InitiatorId )
{
    U32 initiatorIndx;
    SCSI_UA_DATA uaData = {0};

    /* Validate the IOControl block */
    if( gPtrScsiUa == NULL  ||  TargetId >= SCSI_MAX_TARGET_ID )
    {
        /* Assert will fault in debug build and add a trace in release build
         * Both of these indicate line number for error
         */
        haliAssert(0, FAULT_CODE_BUG);
    }
    else
    {
        /* Try to locate initiator entry and to get UA value. */
        initiatorIndx = scsiUpdateInitiatorEntry( TargetId,
                                                  gPtrScsiUa,
                                                  InitiatorId,
                                                  &uaData );

        /* Clear pending UA. This is needed by the check unit attention API */
        gPtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].UaData.UAValid = 0;
        gPtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].UaData.AscAscq.Word = 0;
    }

    /* Return UA data */
    return uaData;
}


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
 * @return SCSI_UA_DATA Data structure indicating whether UA is pending and
 *                      which ASC ASCQ code should be sent for the UA.
 *
 * @note          This function DOES NOT CLEAR pending Unit Attention condition
 *
 *****************************************************************************/
SCSI_UA_DATA scsiPeekUnitAttention( U32 TargetId, U32 InitiatorId )
{
    SCSI_UA_DATA uaData = {0};

    /* Validate the IOControl block */
    if( gPtrScsiUa == NULL  ||  TargetId >= SCSI_MAX_TARGET_ID )
    {
        /* Assert will fault in debug build and add a trace in release build
         * Both of these indicate line number for error
         */
        haliAssert(0, FAULT_CODE_BUG);
    }
    else
    {
        /* Try to locate initiator entry and to get UA value. */
        scsiUpdateInitiatorEntry(TargetId, gPtrScsiUa, InitiatorId, &uaData);
    }

    /* Return UA data */
    return uaData;
}


/**
 *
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
 * @param UAType        16-bit number made by upper 8-bit ASC and lower 8-bit ASCQ
 *                      value. If we receive IO from initiator, a sense key of UNIT
 *                      ATTENTION will be sent along with this ASC/ASCQ value.
 *
 * @note The API ignores the InitiatorId parameter for SCSI_UA_GLOBAL case. In
 *       this case the unit attention condition will be established for all
 *       known initiators. Initiator indicated with InitiatorId will not be added
 *       to the known list of initiators here.
 *
 * @note The Unit Attention condition could be ignored if a
 *       higher precedence condition is pending.
 *
 *****************************************************************************/
void scsiSetUnitAttention( U32 TargetId,
                           U32 InitiatorId,
                           SCSI_UNIT_ATTENTION_SETTING UASettings,
                           U16 UAType )
{
    U32 initiatorIndx;
    BOOL found = FALSE;
    U32 lruIndex = 0;
    U64 lastSeenTickCount;

    /* Validate the IOControl block */
    if( gPtrScsiUa == NULL )
    {
        /* Assert will fault in debug build and add a trace in release build
         * Both of these indicate line number for error
         */
        haliAssert(0, FAULT_CODE_BUG);
    }
    else
    {
        lastSeenTickCount = gPtrScsiUa->ScsiInitiatorList[TargetId][0].LastSeenTick;

        /*  Parse the list. */
        for( initiatorIndx = 0;
             initiatorIndx < gPtrScsiUa->KnownInitiatorsCount[TargetId];
             initiatorIndx++ )
        {
            if( gPtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].LastSeenTick.Value <
                                                                    lastSeenTickCount.Value )
            {
                /* Also keep locating the LRU index. We might need to add initiator
                 * to the table. So we might need this.
                 */
                lruIndex = initiatorIndx;

                lastSeenTickCount =
                    gPtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].LastSeenTick;
            }

            if( UASettings == SCSI_UA_SPECIFIC_INITIATOR )
            {
                if( gPtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].InitiatorId ==
                                                                             InitiatorId )
                {
                    /* Establish UA and break out of the loop */
                    scsiSetHighestPrecedenceUA( UAType,
                            &gPtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].UaData );
                    found = TRUE;
                    break;
                }
            }
            else if( UASettings == SCSI_UA_GLOBAL )
            {
                /* Establish UA and continue the loop */
                scsiSetHighestPrecedenceUA( UAType,
                        &gPtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].UaData );

                if( gPtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].InitiatorId ==
                                                                             InitiatorId )
                {
                    found = TRUE;
                }
            }
            else if( UASettings == SCSI_UA_EXCLUDE_INITIATOR )
            {
                if( gPtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].InitiatorId !=
                                                                             InitiatorId )
                {
                    /* Establish UA and stay in the loop */
                    scsiSetHighestPrecedenceUA( UAType,
                            &gPtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].UaData );
                }
            }
        }
        if( !found )
        {
            if( UASettings == SCSI_UA_SPECIFIC_INITIATOR )
            {
                if( gPtrScsiUa->KnownInitiatorsCount[TargetId] < SCSI_NUM_INITIATORS )
                {
                    /* We have empty place so no need to replace existing initiator.
                     * Add new entry at empty location at the end of the array.
                     * Since we start comparing with index 1, we need to adjust for index
                     * zero in case the initiator list is empty.
                     */
                    if( gPtrScsiUa->KnownInitiatorsCount[TargetId] == 0 )
                    {
                        lruIndex = 0;
                    }
                    else
                    {
                        /* Non-zero index case adds to the subsequent locations */
                        lruIndex = gPtrScsiUa->KnownInitiatorsCount[TargetId];
                    }

                    /* There hasnt been an overflow. Increment known number of initiators */
                    gPtrScsiUa->KnownInitiatorsCount[TargetId]++;
                }

                /* Add initiator entry */
                gPtrScsiUa->ScsiInitiatorList[TargetId][lruIndex].InitiatorId  = InitiatorId;
                gPtrScsiUa->ScsiInitiatorList[TargetId][lruIndex].LastSeenTick = haliOsGetTimeStamp();
                /* Establish specific UA */
                gPtrScsiUa->ScsiInitiatorList[TargetId][lruIndex].UaData.AscAscq.Word = UAType;
                gPtrScsiUa->ScsiInitiatorList[TargetId][lruIndex].UaData.UAValid = TRUE;

            }
        }
    }
}


/**
 *
 * @Name:   scsiResetInitiatorList()
 *
 * @Description: Reset the initiator list of a given SCSI target. The initiator
 *               list is used to keep track of unit attention.
 *               This function gets called at the time of bootup/initialization.
 *
 * @param TargetId      Identifier of SCSI target. Must be < SCSI_MAX_TARGET_ID.
 *
 *****************************************************************************/
void scsiResetInitiatorList( U32 TargetId )
{
    U32 initiatorIndx;

    /* Validate the IOControl block */
    if( gPtrScsiUa == NULL )
    {
        /* Assert will fault in debug build and add a trace in release build
         * Both of these indicate line number for error
         */
        haliAssert(0, FAULT_CODE_BUG);
    }
    else
    {
        /* Going through intiator list and resetting them */
        for( initiatorIndx = 0; initiatorIndx < SCSI_NUM_INITIATORS; initiatorIndx++ )
        {
            gPtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].InitiatorId = 0;
            gPtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].LastSeenTick.Value = 0;
            gPtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].UaData.UAValid = 0;
            gPtrScsiUa->ScsiInitiatorList[TargetId][initiatorIndx].UaData.AscAscq.Word = 0;
        }
        gPtrScsiUa->KnownInitiatorsCount[TargetId] = 0;
    }
}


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
void scsiUpdateInitiatorTimestamp( U32 TargetId, U32 InitiatorId )
{
    SCSI_UA_DATA uaData;

    /* Peek UA. This would also update the timestamp. Ignore UA value */
    uaData = scsiPeekUnitAttention( TargetId, InitiatorId );

    UNUSED_VARIABLE( uaData );
}

