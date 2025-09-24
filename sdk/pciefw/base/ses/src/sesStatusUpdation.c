/***************************************************************************
 *                                                                         *
 *  (c) 2008-2021 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesStatusUpdation.c
 *          Title:  SES Status updation implementation.
 *     Programmer:  Sumanranjan Mitra
 *  Creation Date:  Nov 14, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  05/28/21  VP   DCSG00966203: Redefine PMG_SW_MODE_BASE to refer to the new mode 2
 *                 to avoid conflicts during common A1/A2 source-base initiative
 *  03/23/21  KB   DCSG00930006: Atlas2- replace PMG_SW_MODE_BASE macro with
 *                 PMG_SW_MODE_BASE_WITH_FW for clarity
 *  06/23/20  JA   DCSG00227701: Removed Virtual slot from SES functions.
 *  09/09/19  PU   PEXSW-1403: Fixed Single MPT functionality with flag usage.
 *  08/25/19  SAN  PEXSW-1050: Handle rename of BELOW_IOC -> SINGLE_MPT flag
 *  05/10/19  PU   PEXSW-591: Add support for Atlas behind IOC Operation
 *  03/11/19  HS   PEXSW-975: Resolves Coverity 22317
 *  01/31/19  PU   PEXSW-906: Fixed uninitialized variable compiler warnings
 *  01/16/19  SAN  PEXSW-844: Incorporate Updated PMG_PORT_MASK_xx macros
 *  03/28/17  BP   SCGCQ01310399: Fixed sesUpdateTargetMasks() pointer init.
 *  03/16/17  BP   SCGCQ01301444: Added sesGenericPerformStatUpdate().
 *  03/06/17  BP   SCGCQ01212526: Added base mode support to target masks.
 *  09/08/16  SAN  SCGCQ01152325: Update due to additional ports in Atlas
 *  06/09/16  KAM  SCGCQ01113420: Bug fix for sesGenericInvokeStatusUpdateFunc
 *                 to remove invalid check before updating data.
 *  05/23/16  BP   SCGCQ01079106: Renamed callback function types.
 *  04/26/16  BP   SCGCQ01049484: Added sesUpdateTargetMasks().
 *  12/17/15  BP   SCGCQ00995324: Consolidated dual SES mutexes to single
 *                 mutex, HndlDataSesMutex.
 *  12/09/15  BP   SCGCQ00983750: Updated to use SES_ELEMENT_TYPE structs.
 *  11/20/15  BP   SCGCQ00954322: Updated DEVICE to DEVICE_SLOT_ELEMENT and
 *                 ARRAY_DEVICE to ARRAY_DEVICE_ELEMENT.
 *  11/11/15  BP   SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP   Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the functions to do status updation of the various
 *  element objects in the platform.
 *-------------------------------------------------------------------------
 */
#include "sesGeneric.h"
#include "scsiUnitAttention.h" /* For SCSI_MAX_TARGET_ID */
#include "pmgApi.h"            /* For pmgiGetPortMask()  */

/*
 * External declaration for the global process descriptor. Global variable
 * is needed for intermediate coupling data structure protection mutex.
 */
extern PTR_SES_PROCESS_DESC gPtrSESProcess;

/**
 * @Name:   sesSetINVOPBit()
 *
 * @Description: The function sets the INVOP bit of the SES
 *             Process descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesSetINVOPBit(PTR_SES_PROCESS_DESC PtrSESProcess)
{
    PtrSESProcess->StatusPageBitFields.Invop = 1;
}

/**
 * @Name:   sesReSetINVOPBit()
 *
 * @Description: The function resets the INVOP bit of the SES
 *             Process descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesReSetINVOPBit(PTR_SES_PROCESS_DESC PtrSESProcess)
{
    PtrSESProcess->StatusPageBitFields.Invop = 0;
}

/**
 * @Name:   sesSetINFOBit()
 *
 * @Description: The function sets the INFO bit of the SES
 *             Process descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesSetINFOBit(PTR_SES_PROCESS_DESC PtrSESProcess)
{
    PtrSESProcess->StatusPageBitFields.Info = 1;
}

/**
 * @Name:   sesReSetINFOBit()
 *
 * @Description: The function resets the INFO bit of the SES
 *             Process descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesReSetINFOBit(PTR_SES_PROCESS_DESC PtrSESProcess)
{
    PtrSESProcess->StatusPageBitFields.Info = 0;
}

/**
 * @Name:   sesSetNONCRITBit()
 *
 * @Description: The function sets the NONCRIT bit of the SES Process
 *             descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesSetNONCRITBit(PTR_SES_PROCESS_DESC PtrSESProcess)
{
    PtrSESProcess->StatusPageBitFields.NonCrit = 1;
}

/**
 * @Name:   sesReSetNONCRITBit()
 *
 * @Description: The function resets the NONCRIT bit of the SES Process
 *             descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesReSetNONCRITBit(PTR_SES_PROCESS_DESC PtrSESProcess)
{
    if( PtrSESProcess->StatusPageBitFields.NonCrit == 1 )
    {
        /* Preserve the NonCrit bit status. This will ensure that status diagnostic
         * request will still report the NonCrit bit status as one until a control
         * diagnostic request is given to reset NonCrit bit status to zero.
         */
        PtrSESProcess->PreservedStatusPageBitFields.NonCrit = 1;
    }
    PtrSESProcess->StatusPageBitFields.NonCrit = 0;
}

/**
 * @Name:   sesSetCRITBit()
 *
 * @Description: The function sets the CRIT bit of the SES
 *             Process descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesSetCRITBit(PTR_SES_PROCESS_DESC PtrSESProcess)
{
    PtrSESProcess->StatusPageBitFields.Crit = 1;
}

/**
 * @Name:   sesReSetCRITBit()
 *
 * @Description: The function resets the CRIT bit of the SES
 *             Process descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesReSetCRITBit(PTR_SES_PROCESS_DESC PtrSESProcess)
{
    if( PtrSESProcess->StatusPageBitFields.Crit == 1 )
    {
        /* Preserve the Crit bit status. This will insure that status diagnstic
         * request will still report the Crit bit status as one until a control
         * diagnostic request is given to reset Crit bit status to zero.
         */
        PtrSESProcess->PreservedStatusPageBitFields.Crit = 1;
    }

    PtrSESProcess->StatusPageBitFields.Crit = 0;
}

/**
 * @Name:   sesSetUNRECOVBit()
 *
 * @Description: The function sets the UNRECOV bit of the SES
 *             Process descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesSetUNRECOVBit(PTR_SES_PROCESS_DESC PtrSESProcess)
{
    PtrSESProcess->StatusPageBitFields.UnRecov = 1;
}

/**
 * @Name:   sesReSetUNRECOVBit()
 *
 * @Description: The function resets the UNRECOV bit of the SES
 *             Process descriptor passed.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 *
 *****************************************************************************/
void sesReSetUNRECOVBit(PTR_SES_PROCESS_DESC PtrSESProcess)
{
    if( PtrSESProcess->StatusPageBitFields.UnRecov == 1 )
    {
        /* Preserve the UnRecov bit status. This will insure that status diagnstic
         * request will still report the UnRecov bit status as one until a control
         * diagnostic request is given to reset UnRecov bit status to zero.
         */
        PtrSESProcess->PreservedStatusPageBitFields.UnRecov = 1;
    }

    PtrSESProcess->StatusPageBitFields.UnRecov = 0;
}

/**
 * @Name:   sesGenericInvokeStatusUpdateFunc()
 *
 * @Description: Copies status data of element object in the subenclosure.
 *
 * @param PtrSESProcess - Pointer to the SES process descriptor.
 * @param PtrElemList - The list of elements on which the status
 *                       update function has to be called.
 *
 * @note This function should only be called with the SES data structure
 *       mutex reserved.
 *
 *****************************************************************************/
static void sesGenericInvokeStatusUpdateFunc( PTR_SES_PROCESS_DESC PtrSESProcess,
                                              PTR_SES_ELEMENT_LIST PtrElemList )
{
    PTR_SES_ELEMENT_LIST ptrElem = PtrElemList;

    while( ptrElem != NULL )
    {
        PTR_SES_UPDATE_FUNC ptrStatUpdateFunc;
        ptrStatUpdateFunc = ptrElem->PtrParent->PtrFunctions->PtrStatusUpdateFunc;
        if( ptrStatUpdateFunc != NULL )
        {
            ptrStatUpdateFunc(PtrSESProcess, ptrElem);
        }

        ptrElem = ptrElem->PtrNext;
    }
}


/**
 * @Name:   sesGenericUpdateStatusOfEnclosureElements()
 *
 * @Description: The function traverses the coupling data
 *             structure. It touches the subenclosure and all its
 *             element objects, calling the status update
 *             function of each object element.
 *
 * @param PtrSESProcess - The pointer to the SES process on
 *                      whose element object the status updates
 *                      have to be taken.
 *
 *****************************************************************************/
static void sesGenericUpdateStatusOfEnclosureElements(
                                            PTR_SES_PROCESS_DESC PtrSESProcess)
{
    PTR_SES_ELEMENT_TYPE_LIST ptrElemType;

    /* Traverse through the subenclosure. */
    if( PtrSESProcess->PtrPrimEnclsr != NULL )
    {
        ptrElemType = PtrSESProcess->PtrPrimEnclsr->PtrElementTypes;

        while( ptrElemType )
        {
            /* Copy status data of element object in the subenclosure. */
            sesGenericInvokeStatusUpdateFunc(PtrSESProcess,
                                             ptrElemType->PtrElementList);
            ptrElemType = ptrElemType->PtrNext;
        }
    }
}


/**
 * @Name: sesUpdateTargetMasks()
 *
 * @Description: Updates the target masks (host visibility) of all SES elements.
 *               This function should be called regularly to ensure that any
 *               visibility changes are correctly captured and updated.
 *
 * @param PtrSESProcess - Pointer to SES process instance of the manufacturing
 *                        SES page.
 *
 * @note  The function must be called with the intermediate data structure mutex
 *        lock taken.
 *        There are multiple returns.
 *****************************************************************************/
static void sesUpdateTargetMasks( PTR_SES_PROCESS_DESC PtrSESProcess )
{
    U32         port, iocNum;
    PMG_STATUS  status;
    PMG_PORT_MASK_T( hostPortMask );
    struct
    {
        PMG_PORT_MASK_T( DsMask );
    } hostIoc[SCSI_MAX_TARGET_ID] = {0};
    PMG_SWITCH_PROP swProp = {0};

    if ( pmgiGetOperatingMode() == PMG_SW_MODE_BASE)
    {
        /* In base mode only a single host exists, so host visibility is
         * not applicable. */
        return;
    }

    /* Identify if Atlas is operating behind IOC (Aero/Avenger). */
    if (pmgiQuerySwitchProp(&swProp) != PMG_STATUS_SUCCESS)
    {
        /* Failed to Identify if Atlas behind IOC, defaults to Not */
    }

    /* Updating target masks is a two-step process. First we retrieve and process
     * the host visibility data from the management API. Then we apply the data
     * to the SES elements. */

    /* Start with port 0 */
    port = 0;

    pmgiGetPortMask( PMG_PORT_MASK_FILTER_HOST, hostPortMask );
    while (PMG_PORT_MASK_TEST_ANY( hostPortMask ) != 0)
    {
        PMG_SW_PORT_PROP portDetails;

        /* Jump to next host port */
        while (PMG_PORT_MASK_TEST( hostPortMask, port ) == 0)
        {
            port++;
        }

        /* Clear associated port bit in mask */
        PMG_PORT_MASK_CLEAR( hostPortMask, port );

        /* Get port details, including visible downstream ports */
        status = pmgiQueryPortProp( port, &portDetails );
        if (status != PMG_STATUS_SUCCESS)
        {
            continue;
        }
        if (portDetails.u.Host.MptEpMask != 0)
        {
            /* Determine IOC number of this host. For this platform, only
             * a single End-point bit should be set in the mask at a time.
             * This macro changes the value of the first parameter,
             * even though it's not a pointer. */
            haliBaseTypeGetBitPositionMacro(iocNum, portDetails.u.Host.MptEpMask);
            if (iocNum >= SCSI_MAX_TARGET_ID)
            {
                /* We shouldn't encounter an IOC/target number greater than or
                 * equal to the max target number. No space was allocated for it
                 * in the mask array, so we'll skip it. */
                haliAssert(0, FAULT_CODE_BUG);
                continue;
            }

            PMG_PORT_MASK_COPY( portDetails.u.Host.DsPortMask, hostIoc[iocNum].DsMask );
        }

        /* If single MPT mode is enabled, all NVMe end points will be exposed
         * through IOC 0. Using else for IOCs 1-3. IOC 0 is handled in the "if"
         * block above as the mask for IOC 0 is enabled in Single MPT Mode.
         */
        else if (swProp.Flags & PMG_SW_PROP_FLAG_SINGLE_MPT_MODE)
        {
            /* OR in the mask of the current Host Port assignments to IOC 0 Port Mask */
            PMG_PORT_MASK_OR( portDetails.u.Host.DsPortMask, hostIoc[0].DsMask );
        }
    }

    /* Apply the downstream mask data to the SES elements */
    if( PtrSESProcess->PtrPrimEnclsr != NULL )
    {
        PTR_SES_ELEMENT_TYPE_LIST ptrElemType;

        /* Iterate through all element types */
        ptrElemType = PtrSESProcess->PtrPrimEnclsr->PtrElementTypes;
        while( ptrElemType != NULL )
        {
            PU8 ptrPortList = NULL;
            U32 numPorts;
            PTR_SES_ELEMENT_LIST ptrElem;

            /* Iterate through all elements of this type */
            ptrElem = ptrElemType->PtrElementList;
            while ( ptrElem != NULL )
            {
                /* Clear the target mask (i.e. no host visibility) */
                ptrElem->TargetMask = 0;

                /* Determine the number of associated ports for this element */
                switch( ptrElemType->ElementType )
                {
                    case DEVICE_SLOT_ELEMENT:
                        numPorts = (((PTR_SES_DEVICE_ELEMENT)
                                    ptrElem->PtrElemDesc))->NumPorts;
                        ptrPortList = (((PTR_SES_DEVICE_ELEMENT)
                                    ptrElem->PtrElemDesc))->PtrPortNums;
                        break;
                    case ARRAY_DEVICE_ELEMENT:
                        numPorts = (((PTR_SES_ARRAY_DEVICE_ELEMENT)
                                    ptrElem->PtrElemDesc))->NumPorts;
                        ptrPortList = (((PTR_SES_ARRAY_DEVICE_ELEMENT)
                                    ptrElem->PtrElemDesc))->PtrPortNums;
                        break;
                    case CONNECTOR_ELEMENT:
                        numPorts = (((PTR_SES_CONNECTOR_ELEMENT)
                                    ptrElem->PtrElemDesc))->NumPorts;
                        ptrPortList = (((PTR_SES_CONNECTOR_ELEMENT)
                                    ptrElem->PtrElemDesc))->PtrPortNums;
                        break;
                    default:
                        numPorts = 0;
                        /* Default target mask to visible to all hosts */
                        ptrElem->TargetMask = SES_TARGETMASK_ANY;
                        break;
                }

                /* Add the visible hosts to this element's target mask */
                for (port = 0; port < numPorts; port++)
                {
                    for (iocNum = 0; iocNum < SCSI_MAX_TARGET_ID; iocNum++)
                    {
                        if ( PMG_PORT_MASK_TEST( hostIoc[iocNum].DsMask, ptrPortList[port] ))
                        {
                            ptrElem->TargetMask |= ((U32)1 << iocNum);
                        }
                    }
                }

                ptrElem = ptrElem->PtrNext;
            } // end while(ptrElem)
            ptrElemType = ptrElemType->PtrNext;
        } // end while(ptrElemType)
    } // end if(PtrPrimEnclsr)
}


/**
 * @Name: sesGenericPerformStatUpdate()
 *
 * @Description: Performs status and target mask updates for all elements.
 *               This function is called regularly by the SES update thread
 *               and by the diagnostic page when needed.
 *
 * @param PtrSESProcess - Pointer to SES process descriptor.
 *
 * @note This function should only be called with the SES data structure
 *       mutex reserved.
 *
 *****************************************************************************/
void sesGenericPerformStatUpdate( PTR_SES_PROCESS_DESC PtrSESProcess )
{
    if ( pmgiGetOperatingMode() == PMG_SW_MODE_SMART_SWITCH )
    {
        /* Update the target masks for all elements */
        sesUpdateTargetMasks(PtrSESProcess);
    }

    /* Set BROADCAST SES flag to FALSE */
    PtrSESProcess->SendBroadCastSES = FALSE;

    /* Update element status */
    sesGenericUpdateStatusOfEnclosureElements(PtrSESProcess);

    /* If BROADCAST SES is to be sent, send it */
    if( PtrSESProcess->SendBroadCastSES == TRUE )
    {
        /* Set the INFO bit */
        sesSetINFOBit(PtrSESProcess);
    }
}


/**
 * @Name: sesGenericStatUpdateThreadEntry()
 *
 * @Description: Entry point function for SES statistics.
 *
 * @param PtrSESProcessDesc - U32 to be cast as a PTR_SES_PROCESS_DESC, which
 *                            points to the SES process descriptor.
 *
 *****************************************************************************/
void sesGenericStatUpdateThreadEntry(U32 PtrSESProcessDesc)
{
    PTR_SES_PROCESS_DESC ptrSESProcess = (PTR_SES_PROCESS_DESC)PtrSESProcessDesc;
    HALI_OS_STATUS retStatus;

    /* Block till FW initialization completes */
    retStatus  = haliDepSyncWait( HALI_DEP_SYNC_FW_INIT_COMPLETE_EVT,
                                  HALI_OS_WAIT_FOREVER );

    haliAssert( HALI_OS_API_SUCCESS(retStatus), FAULT_HAL_DEP_WAIT_FAILURE );

    while( 1 )
    {
        /* Acquire mutex lock protecting coupling data structure */
        retStatus = haliOsMutexGet( gPtrSESProcess->HndlDataSesMutex,
                                    HALI_OS_WAIT_FOREVER );

        if( retStatus == HALI_OS_SUCCESS )
        {
            sesGenericPerformStatUpdate( ptrSESProcess );

            /* Release mutex lock protecting coupling data structure */
            haliOsMutexPut( gPtrSESProcess->HndlDataSesMutex );
        }

        /* Suspend thread for status update time interval */
        haliOsThreadSleep((U32)ptrSESProcess->TimePeriodInTicksStatusUpdate);
    }
}
