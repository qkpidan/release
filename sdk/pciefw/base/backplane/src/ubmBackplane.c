/***************************************************************************
 *                                                                         *
 *  (c) 2018-2022 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  ubmBackplane.c
 *          Title:  UBM backplane protocol support
 *     Programmer:  Srinivas Desai
 *  Creation Date:  December 26, 2018
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -----------------------------------------------------------
 *  08/09/22  RS    DCSG01257008: Update the connector level state transitions
 *  05/31/22  RS    DCSG01215739: CSET of DCSG01114160: Fix coverity issues on unused
 *                                return values
 *  03/22/22  SR    DCSG01168370: Fix ErrorPrintf() parameter/argument.
 *  03/17/22  DC    DCSG01141528: CSET DCSG01093823: Add trace msg to mirror ErrorPrintf()
 *  01/21/22  SR    DCSG01115761: Implement UBM backplane slave reset using GPIO expander
 *  08/19/21  SR    DCSG01010174: Bring up a link if UBM full chip reset is detected and
 *                                a drive is also installed
 *  08/02/21  SR    DCSG00128901: Retry UBM LCS command if UBM bad checksum is returned
 *  05/10/21  SR    DCSG00920492: Handle UBM full chip reset and add UBM LCS command retry
 *  11/26/20  AD    DCSG00359243: CSET of DCSG00343279: Fix coverity issue
 *  11/06/20  DC    DCSG00370443: Enhance I2C arb lost recovery for platform
 *                                with I2C mux to backplane
 *  05/25/20  SR    DCSG00230084: Change hardcoded offset to dynamic calculation
 *                                and fix a NULL pointer access
 *  01/14/20  VP    PEXSW-1584: Move 2-wire reset GPIO configuration to XML
 *  01/09/20  VP    PEXSW-1575: Add port bifurcation and UBM 1.0 backward support
 *  01/06/20  VP    PEXSW-1574: Support more LED states as defined in SES-4
 *  11/13/19  VP    PEXSW-1510: Initialize 2WIRE_RESET# sideband signal
 *  11/04/19  VP    PEXSW-1386: Add RefClk control on BP connectors
 *  10/09/19  VP    PEXSW-1455: Move probe completion status tracking to core BP
 *  09/15/19  VP    PEXSW-1420: Let the user know when UBM BP isn't detected
 *  09/03/19  VP    PEXSW-1396: Make UBM probe to wait for ready state or timeout.
 *                              Add new commands to display UBM spec and firmware version.
 *  08/27/19  VP    PEXSW-1297: Add traces to debug ChangeCnt update mismatch
 *  07/30/19  VP    PEXSW-1341: Fix ARM compiler 4.1 warnings
 *  07/23/19  VP    PEXSW-1329: Fix UBM change count acknowledgement logic
 *  07/18/19  VP    PEXSW-1321: Return cached state of PwrDis in ubmGetSlotInfo
 *  07/15/19  VP    PEXSW-1311: Fix slot mapping routine to account for
 *                              reversed lanes and update StartLane -> DFC lookup logic.
 *  06/17/19  VP    PEXSW-610:  Add support for PwrDIS feature and track
 *                              probe status for every connector.
 *  06/17/19  SAN   PEXSW-1259: Fix potential uninitialzed pointer accessed
 *  05/21/19  VP    PEXSW-1170: Replace persistent log entries with traces.
 *                              Use mutex to synchronize update of LED state changes.
 *  05/15/19  VP    PEXSW-1164: Clear PCIe reset field before initiating a RST
 *  04/18/19  VP    PEXSW-1099: a) Fix multiple PCIe reset deassertion issue
 *                              in x2/x1 config when drives are hot-inserted
 *                              b) Turn off LEDs at the slot only during boot-up
 *  01/24/19  SRD   PEXSW-508:  Added UBM LED control routines
 *  01/23/19  SRD   PEXSW-373:  Added support for surprise add/remove of drive on
 *                              UBM backplane
 *  12/26/18  SRD   PEXSW-416:  Initial version
 *
 * Description
 * ------------
 *  This file contains code for UBM backplane core functions
 *
 *-----------------------------------------------------------------------------
 */

#include "ubmBackplane.h"
#include "backplaneTraceDebug.h"


/******************************************************************************
 *
 * @Name:         ubmPrepareBackplane
 *
 * @Description:  This routine validates FRU, configures controller and generates
 *                slot mapping for HFC and DFCs
 *
 * @param PtrConnector:  Pointer to physical connector
 *
 * @param InitTimeStamp: Time when Backplane Initialization Started
 *
 * @retval #BPLANE_STATUS_SUCCESS     : Successfully read the data from the
 *                                      FRU and created slot mapping
 * @retval #BPLANE_STATUS_FAILED      : Failed to communicate with UBM backplane
 * @retval #BPLANE_STATUS_NEED_RESET  : Backplane ISTWI need 2w reset
 *                                      for the recovery
 *
 *****************************************************************************/
BPLANE_STATUS
ubmPrepareBackplane(
    PTR_BPLANE_CONNECTOR PtrConnector,
    U64 InitTimeStamp
    )
{
    UBM_FRU_INFO          fruData;
    BPLANE_STATUS         bplaneStatus;
    U8                    fruReadStatus;
    U8                    retryCnt = 0;
    U8                    attemptCnt = 0;
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT ptrSidebandSignalElement;

    BPLANE_ZERO_MEMORY( &fruData, sizeof(UBM_FRU_INFO) );


    PtrConnector->State = BPLANE_STATE_NOT_PROBED;
    bplaneStatus = BPLANE_STATUS_FAILED;

    do
    {
        if(bplaneToggleTimerCreate() == FALSE)
        {
            break;
        }
        ptrSidebandSignalElement = bplaneGetSidebandElementByType(
                                       &PtrConnector->SideBandSignalsList,
                                       BPLANE_SIDE_BAND_SIGNAL_I2C_RESET);

        if( ptrSidebandSignalElement == NULL )
        {
            break;
        }
        if( (ptrSidebandSignalElement->PtrIstwiElement != NULL) &&
            (ptrSidebandSignalElement->GPIOPinPos == INVALID_GPIO_PIN_POS) )
        {
            /* If valid ISTWI element and invalid GPIO pin (0xFF) found,
             * then GPIO access using GPIO expander is used to do ISTWI reset.so
             * configure the IO pins of GPIO expander (input vs output)
             */
            if( bplaneGpioExpanderConfigure(ptrSidebandSignalElement) != BPLANE_STATUS_SUCCESS )
            {
                break;
            }
        }

        /* Some vendor UBM backpalnes do not respond to the first I2C request to the FRU device
         * on certain host facing connector after power-on reset.
         * A retry logic is ncessary to ensure that all connectors are discovered. The time delay
         * is being added only when retry is required, so it will not slow down the initialization time
         * for backplanes that don't exhibit an issue during the FRU discovery stage.
         */
        do
        {
            if ( attemptCnt > 0 )
            {
                haliOsThreadSleep( TIME_MS_TO_TICKS(UBM_FRU_DELAY_BETWEEN_RETRIES_MS) );
            }

            /* Read FRU information */
            bplaneStatus = ubmReadAndValidateFruData( PtrConnector, &fruData, &fruReadStatus );
    
            attemptCnt++;
    
        } while ( (bplaneStatus != BPLANE_STATUS_SUCCESS) &&
                  ((attemptCnt - 1) < UBM_FRU_MAX_RETRY_COUNT) );

        if ( bplaneStatus == BPLANE_STATUS_SLAVE_NOT_RESPONDING )
        {
            InfoPrintf((
                "CON-%s: No UBM backplane detected after %d attempts. FRU read status: %02d\n",
                PtrConnector->PtrConnectorName,
                attemptCnt,
                fruReadStatus
                ));
            BPL_TRACE3_MACRO(
                HALI_TRACE_SEVERITY_INFO,
                BPL_TRACE_STR_UBM_CON_PROBE_FAILED,
                BPL_TRACE_MASK_ENUMERATION,
                PtrConnector->StartLane,
                attemptCnt,
                fruReadStatus
                );
            ubmReleaseFru (&fruData);
            break;
        }
        else if ( bplaneStatus != BPLANE_STATUS_SUCCESS)
        {
            ErrorPrintf((
                "CON-%s: UBM FRU validation failed\n",
                PtrConnector->PtrConnectorName
                ));
            BPL_TRACE3_MACRO(
                HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_UBM_FRU_VALIDATION_FAILURE,
                BPL_TRACE_MASK_ENUMERATION,
                PtrConnector->StartLane,
                fruReadStatus,
                bplaneStatus
                );
            ubmReleaseFru (&fruData);
            break;
        }
        else if ( (bplaneStatus == BPLANE_STATUS_SUCCESS) && (attemptCnt > 1) )
        {
            DebugPrintf((
                "PSL-%s:    UBM backplane detected after %d attempts\n",
                PtrConnector->PtrConnectorName,
                attemptCnt
                ));
            BPL_TRACE2_MACRO(
                HALI_TRACE_SEVERITY_DEBUG,
                BPL_TRACE_STR_UBM_CON_PROBE_SUCCEEDED,
                BPL_TRACE_MASK_ENUMERATION,
                PtrConnector->StartLane,
                attemptCnt
                );
        }
        do
        {
            /* Configure controller on the backplane */
            bplaneStatus = ubmPrepareController( PtrConnector, &fruData, InitTimeStamp );

            /* This count is used for limiting the retry attmepts to only one in case of 2w reset retry */
            retryCnt++;

            if( bplaneStatus == BPLANE_STATUS_NEED_RESET && retryCnt <=1 )
            {
                /* retryCnt <=1 because FW will just try one recovery attempt @ sod for 2w reset If the error
                 * still remains in next attempt also, then backplane module initialization will be failed.
                 */
                BOOL bplaneResetStatus;
                /* Memory allocated for ptrGpioToggleContext will be freed on the different failure scenarios.
                 * On the normal path, this should be freed in the deferred task bplaneGpioToggleTaskFunc.
                 */
                PTR_BPLANE_TOGGLE_GPIO_TASK ptrGpioToggleContext = haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(BPLANE_TOGGLE_GPIO_TASK) );

                if( ptrGpioToggleContext == NULL)
                {
                    /* Break the "do while" loop so that it reaches UBM controller config failed scenario */
                    break;
                }
                ptrGpioToggleContext->Context = BPLANE_INIT_CONTEXT;
                bplaneResetStatus = ubmResetBackplane(PtrConnector, ptrGpioToggleContext);
                if( bplaneResetStatus == FALSE )
                {
                    /* Ubm reset is failed. break "do while loop" to reach UBM controller config failed scenario */
                    haliFree(ptrGpioToggleContext);
                    break;
                }

                /* This is bplane initialization @ sod. Though FW uses sleep here, it still uses timer for toggling 2w GPIO
                 * First wait for 3 ms (2ms + 1 ms)  and check 2w reset by timer is done or not.
                 * For another additional 2 ms, if it is still not done, then fail the bp initialization.
                 * if 2w is done, then go for the retry. Fw will retry only one attempt as this is @sod. If the failure
                 * still remains, even after the recovery, bp initialization is moved to FAILED state and continue.
                 */
                haliOsThreadSleep(TIME_MS_TO_TICKS(3));
                do
                {
                    /* Start checking if 2W is done or not*/
                    if( PtrConnector->BplaneResetCurrState == BPLANE_NO_RESET_OR_RESET_DONE_STATE)
                    {
                        /* To avoid double allocation of HFC memory in the next retry flow */
                        ubmReleaseManagedHfc(PtrConnector);
                        break;
                    }
                    haliOsThreadSleep(TIME_MS_TO_TICKS(1));
                    retryCnt ++;
                }while( retryCnt <= 3 );

                if( PtrConnector->BplaneResetCurrState != BPLANE_NO_RESET_OR_RESET_DONE_STATE)
                {
                    /* if 2W reset is not still done even after 3ms(2+1) */
                    break;
                }
                retryCnt = 1;
            }
        }while( (bplaneStatus == BPLANE_STATUS_NEED_RESET) && (retryCnt <= 1) );

        if( (bplaneStatus == BPLANE_STATUS_FAILED) || (bplaneStatus == BPLANE_STATUS_NEED_RESET) )
        {
            /* ERROR: PSL-%02d: UBM Controller Configuration failed */
            BPL_TRACE1_MACRO(
                HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_UBM_CNTLR_CONFIG_FAILURE,
                BPL_TRACE_MASK_ENUMERATION,
                PtrConnector->StartLane
                );

            ubmReleaseFru( &fruData );

            ubmReleaseManagedHfc( PtrConnector );

            break;
        }


        ubmReleaseFru( &fruData );

        /* Register for monitoring this connector */
        ubmRegisterForMonitoring (PtrConnector);

        PtrConnector->BplaneType = BPLANE_TYPE_UBM;
    }while(0);

    if( bplaneStatus == BPLANE_STATUS_SUCCESS )
    {
        PtrConnector->State = BPLANE_STATE_PROBE_DONE;
    }
    else
    {
        PtrConnector->State = BPLANE_STATE_PROBE_FAILED;
    }
    return bplaneStatus;
}


/******************************************************************************
 *
 * @Name:         ubmReadAndValidateFruData
 *
 * @Description:  This routine validate FRU data and read necessary information
 *                into given buffer.
 *
 * @param:        PtrConnector : Physical connector
 *                PtrFruInfo   : Buffer for FRU information
 *
 * @retval:       BPLANE_STATUS_SUCCESS : Successfully read the data from the
 *                                        FRU
 *                BPLANE_STATUS_FAILED  : Failed to communicate with FRU
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS ubmReadAndValidateFruData (PTR_BPLANE_CONNECTOR PtrConnector,
                                         PTR_UBM_FRU_INFO     PtrFruInfo,
                                         U8* PtrUbmFruReadSts
                                        )
{
    U8                    portDescCount;
    U8                    checkSumData;
    U8                    dataSizeToRead;
    BPLANE_STATUS         status;
    U8                    ubmFruCommonHeader[UBM_FRU_COMMON_HEADER_SIZE];
    U8                    ubmFruOffset;

    /* read common header */
    status = ubmReadFromFru( PtrConnector,
                             (U8 *)&ubmFruCommonHeader,
                             UBM_FRU_COMMON_HEADER_SIZE,
                             UBM_FRU_COMMON_HEADER_OFFSET
                            );
    if ( status != BPLANE_STATUS_SUCCESS )
    {
        *PtrUbmFruReadSts = UBM_FRU_COMMON_HEADER_READ_FAILED;
        return status;
    }
    ubmFruOffset = ubmFruCommonHeader[UBM_MULTI_AREA_RECORD_OFFSET] * 8;

    if(ubmFruOffset == 0)
    {
        ErrorPrintf((
            "ERROR: CON-%s: Multi record ubm fru offset in common header is zero \n",
            PtrConnector->PtrConnectorName
            ));
        *PtrUbmFruReadSts = UBM_FRU_COMMON_HEADER_READ_ZERO_OFFSET;
        return BPLANE_STATUS_FAILED;
    }

    checkSumData = ubmCalculateChecksum( (U8 *)&ubmFruCommonHeader,
                                         UBM_FRU_COMMON_HEADER_SIZE - 1,
                                         UBM_CHECKSUM_SEED_FRU );

    if(ubmFruCommonHeader[UBM_FRU_COMMON_HEADER_SIZE-1] != checkSumData)
    {
        ErrorPrintf((
            "ERROR: CON-%s: Checksum error on UBM FRU common header \n",
            PtrConnector->PtrConnectorName
            ));
        *PtrUbmFruReadSts = UBM_FRU_COMMON_HEADER_READ_CHECKSUM_ERROR;
        return BPLANE_STATUS_FAILED;
    }

    /* Read entire FRU overview area and port route header info except common FRU header */
    dataSizeToRead = UBM_FRU_OVERVIEW_SIZE + UBM_FRU_PORT_ROUTE_INFO_HEADER_SIZE;

    /* Initiate Read transaction */
    status = ubmReadFromFru( PtrConnector,
                             (U8 *)PtrFruInfo,
                             dataSizeToRead,
                             ubmFruOffset
                            );
    if ( status != BPLANE_STATUS_SUCCESS )
    {
        *PtrUbmFruReadSts = UBM_FRU_A0_RECORD_READ_FAILED;
        return status;
    }

    /* Verify record type is A0h */
    if(PtrFruInfo->OverviewArea.RecordType != UBM_FRU_OVERVIEW_RECORD_TYPE)
    {
        ErrorPrintf((
            "ERROR: CON-%s: Unknown UBM FRU record type %Xh (Expected %Xh)\n",
            PtrConnector->PtrConnectorName,
            PtrFruInfo->OverviewArea.RecordType,
            UBM_FRU_OVERVIEW_RECORD_TYPE
            ));
        *PtrUbmFruReadSts = UBM_FRU_A0_RECORD_TYPE_UNKNOWN;
        return BPLANE_STATUS_FAILED;
    }

    /* Record format shall be 02h */
    if(PtrFruInfo->OverviewArea.RecordFormat != UBM_FRU_OVERVIEW_RECORD_FORMAT)
    {
        ErrorPrintf((
            "ERROR: CON-%s: Unknown UBM FRU record format %Xh (Expected %Xh)\n",
            PtrConnector->PtrConnectorName,
            PtrFruInfo->OverviewArea.RecordFormat,
            UBM_FRU_OVERVIEW_RECORD_FORMAT
            ));
        *PtrUbmFruReadSts = UBM_FRU_A0_RECORD_FORMAT_UNKNOWN;
        return BPLANE_STATUS_FAILED;
    }

    /* Record length shall be 0Bh */
    if(PtrFruInfo->OverviewArea.RecordLength != UBM_FRU_OVERVIEW_RECORD_LENGTH)
    {
        ErrorPrintf((
            "ERROR: CON-%s: Incorrect UBM FRU record length %Xh (Expected %Xh)\n",
            PtrConnector->PtrConnectorName,
            PtrFruInfo->OverviewArea.RecordLength,
            UBM_FRU_OVERVIEW_RECORD_LENGTH
            ));
        *PtrUbmFruReadSts = UBM_FRU_A0_RECORD_WRONG_LENGTH;
        return BPLANE_STATUS_FAILED;
    }

    /* Calculate overview area header checksum, ignore header checksum byte */
    checkSumData = ubmCalculateChecksum( (U8 *)&PtrFruInfo->OverviewArea,
                                         UBM_FRU_OVERVIEW_HEADER_SIZE - 1,
                                         UBM_CHECKSUM_SEED_FRU );

    /* Validate header checksum */
    if(PtrFruInfo->OverviewArea.HeaderChecksum != checkSumData)
    {
        ErrorPrintf((
            "ERROR: CON-%s: Checksum error on UBM FRU Overview Area Header\n",
            PtrConnector->PtrConnectorName
            ));
        *PtrUbmFruReadSts = UBM_FRU_A0_RECORD_HEADER_CHECKSUM_ERROR;
        return BPLANE_STATUS_FAILED;
    }

    /* Calculate overview area record checksum */
    checkSumData = ubmCalculateChecksum( (U8 *)&PtrFruInfo->OverviewArea.SpecificationVersion,
                                         UBM_FRU_OVERVIEW_RECORD_SIZE,
                                         UBM_CHECKSUM_SEED_FRU );

    /* Validate header checksum */
    if(PtrFruInfo->OverviewArea.RecordChecksum != checkSumData)
    {
        ErrorPrintf((
            "ERROR: CON-%s: Checksum error on UBM FRU Overview Area Record\n",
            PtrConnector->PtrConnectorName
            ));
        *PtrUbmFruReadSts = UBM_FRU_A0_RECORD_CHECKSUM_ERROR;
        return BPLANE_STATUS_FAILED;
    }

    /* Make sure FRU is valid */
    if(PtrFruInfo->OverviewArea.FruInvalid)
    {
        ErrorPrintf((
            "ERROR: CON-%s: Invalid UBM FRU data\n",
            PtrConnector->PtrConnectorName
            ));
        *PtrUbmFruReadSts = UBM_FRU_A0_RECORD_FRU_INVALID_ERROR;
        return BPLANE_STATUS_FAILED;
    }

    /* Record type shall be A1h */
    if(PtrFruInfo->PortRouteArea.RecordType != UBM_FRU_PORT_ROUTE_INFO_RECORD_TYPE)
    {
        ErrorPrintf((
            "ERROR: CON-%s: Unknown Record Type on PortRouteArea %Xh (Expected %Xh)\n",
            PtrConnector->PtrConnectorName,
            PtrFruInfo->PortRouteArea.RecordType,
            UBM_FRU_PORT_ROUTE_INFO_RECORD_TYPE
            ));
        *PtrUbmFruReadSts = UBM_FRU_A1_RECORD_TYPE_UNKNOWN;
        return BPLANE_STATUS_FAILED;
    }

    /* Record format shall be 02h */
    if(PtrFruInfo->PortRouteArea.RecordFormat != UBM_FRU_PORT_ROUTE_INFO_RECORD_FORMAT)
    {
        ErrorPrintf((
            "ERROR: CON-%s: Unknown Record Format on PortRouteArea %Xh (Expected %Xh)\n",
            PtrConnector->PtrConnectorName,
            PtrFruInfo->PortRouteArea.RecordFormat,
            UBM_FRU_PORT_ROUTE_INFO_RECORD_FORMAT
            ));
        *PtrUbmFruReadSts = UBM_FRU_A1_RECORD_FORMAT_UNKNOWN;
        return BPLANE_STATUS_FAILED;
    }

    /* Verify record length */
    if(PtrFruInfo->PortRouteArea.RecordLength !=
       PtrFruInfo->OverviewArea.PortRouteInformationDescCount * UBM_FRU_PORT_ROUTE_DESC_SIZE)
    {
        ErrorPrintf((
            "ERROR: CON-%s: Incorrect Record Length on PortRouteArea %Xh (Expected %Xh)\n",
            PtrConnector->PtrConnectorName,
            PtrFruInfo->PortRouteArea.RecordLength,
            (PtrFruInfo->OverviewArea.PortRouteInformationDescCount * UBM_FRU_PORT_ROUTE_DESC_SIZE)
            ));
        *PtrUbmFruReadSts = UBM_FRU_A1_RECORD_WRONG_LENGTH;
        return BPLANE_STATUS_FAILED;
    }

    /* Calculate port route information header checksum, ignore header checksum byte  */
    checkSumData = ubmCalculateChecksum( (U8 *)&PtrFruInfo->PortRouteArea,
                                         UBM_FRU_PORT_ROUTE_INFO_HEADER_SIZE - 1,
                                         UBM_CHECKSUM_SEED_FRU );

    /* Verify header checksum */
    if(checkSumData != PtrFruInfo->PortRouteArea.HeaderChecksum)
    {
        ErrorPrintf((
            "ERROR: CON-%s: Invalid Checksum on PortRouteArea Header\n",
            PtrConnector->PtrConnectorName
            ));
        *PtrUbmFruReadSts = UBM_FRU_A1_RECORD_HEADER_CHECKSUM_ERROR;
        return BPLANE_STATUS_FAILED;
    }

    /* Read port route information descriptors */
    portDescCount = PtrFruInfo->OverviewArea.PortRouteInformationDescCount;

    PtrFruInfo->PortRouteArea.PtrPortRouteDesc = haliMalloc (HALI_MEMORY_ID_IMEM,
                                                          portDescCount * UBM_FRU_PORT_ROUTE_DESC_SIZE);

    if(PtrFruInfo->PortRouteArea.PtrPortRouteDesc == NULL)
    {
        ErrorPrintf((
            "ERROR: Memory allocation failed for Port Route Descriptor (Requested %Xh)\n",
            (portDescCount * UBM_FRU_PORT_ROUTE_DESC_SIZE)
            ));

        return BPLANE_STATUS_FAILED;
    }
    /* calculate the offset to read next multi record */
    ubmFruOffset += dataSizeToRead;
    /* Zero port route desc memory */
    BPLANE_ZERO_MEMORY (PtrFruInfo->PortRouteArea.PtrPortRouteDesc, portDescCount * UBM_FRU_PORT_ROUTE_DESC_SIZE);

    dataSizeToRead = portDescCount * UBM_FRU_PORT_ROUTE_DESC_SIZE;

    /* Initiate Read transaction */
    status = ubmReadFromFru (PtrConnector,
                             (U8 *)PtrFruInfo->PortRouteArea.PtrPortRouteDesc,
                             dataSizeToRead,
                             ubmFruOffset
                            );
    if ( status != BPLANE_STATUS_SUCCESS )
    {
        *PtrUbmFruReadSts = UBM_FRU_A1_RECORD_READ_FAILED;
        return status;
    }

    /* Calculate record checksum */
    checkSumData = ubmCalculateChecksum( (U8 *)PtrFruInfo->PortRouteArea.PtrPortRouteDesc,
                                         portDescCount * UBM_FRU_PORT_ROUTE_DESC_SIZE,
                                         UBM_CHECKSUM_SEED_FRU );

    /* Verify record checksum */
    if(checkSumData != PtrFruInfo->PortRouteArea.RecordChecksum)
    {
        ErrorPrintf((
            "ERROR: CON-%s: Invalid Checksum on PortRouteArea Record\n",
            PtrConnector->PtrConnectorName
            ));
        *PtrUbmFruReadSts = UBM_FRU_A1_RECORD_CHECKSUM_ERROR;
        return BPLANE_STATUS_FAILED;
    }
    *PtrUbmFruReadSts = UBM_FRU_READ_SUCCESS;
    return BPLANE_STATUS_SUCCESS;
}

/******************************************************************************
 *
 * @Name:         ubmPrepareController
 *
 * @Description:  This routine gets the slave address of controller and
 *                configures the controller for interrupt mode and prepares
 *                the controller to bring up the drives which are present on
 *                DFCs.
 *
 * @param   PtrConnector : Physical connector
 *
 * @param   PtrFruInfo   : FRU information
 *
 * @param   InitTimeStamp: Time when Backplane Initialization Started
 *
 *
 * @retval  #BPLANE_STATUS_SUCCESS : Successfully configured the controller
 * @retval  #BPLANE_STATUS_FAILED  : Unable to configure the controller
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS
ubmPrepareController(
    PTR_BPLANE_CONNECTOR PtrConnector,
    PTR_UBM_FRU_INFO     PtrFruInfo,
    U64                  InitTimeStamp
    )
{
    U8                               curPortDesc;
    U8                               PortDescMaxCount;
    BPLANE_STATUS                    status;
    PTR_UBM_MANAGED_HFC              ptrUbmdHfc;
    PTR_UBM_PORT_ROUTE_INFO_DESC     ptrPortRouteDesc;
    UBM_CONTROLLER_OPERATIONAL_STATE operationalState;

    /* Create managed HFC for this connector */
    ptrUbmdHfc = haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(UBM_MANAGED_HFC) );

    if ( ptrUbmdHfc == NULL )
    {
        ErrorPrintf((
            "ERROR: CON-%s: Memory allocation for HFC element failed\n",
            PtrConnector->PtrConnectorName
            ));

        return BPLANE_STATUS_FAILED;
    }

    BPLANE_ZERO_MEMORY( ptrUbmdHfc, sizeof(UBM_MANAGED_HFC) );

    /* Get the port descriptor information */
    PortDescMaxCount = PtrFruInfo->OverviewArea.PortRouteInformationDescCount;
    ptrPortRouteDesc = PtrFruInfo->PortRouteArea.PtrPortRouteDesc;

    ptrUbmdHfc->ControllerMaxWaitTime = PtrFruInfo->OverviewArea.ControllerMaxTimeLimit;

    /* Store the number of DFCs managed by this controller */
    ptrUbmdHfc->DfcCount        = 0;
    haliGenListInit( &ptrUbmdHfc->MangedDfcList);
    PtrConnector->PtrManagedHfc = ptrUbmdHfc;

    /* Start of with controller not found state */
    operationalState = UBM_CONTROLLER_STATE_COMMN_FAILED;


    /* Loop through port descriptors to collect HFC information from controller */
    for(curPortDesc = 0; curPortDesc < PortDescMaxCount; ++curPortDesc)
    {
        /* Make sure current port route descriptor describes PCIe */
        if (ptrPortRouteDesc[curPortDesc].QuadPcieSupport |
            ptrPortRouteDesc[curPortDesc].SffTa1001PcieSupport)
        {

            /* Verify whether controller is accessible via this port desc information */
            ptrUbmdHfc->ControllerSlaveAddress = ptrPortRouteDesc[curPortDesc].ControllerSlaveAddress;

            /* Wait until Max Time Limit is reached for the UBM controller to become ready */
            do
            {
                /* Initiate communication with the controller to read its state */
                operationalState = ubmReadControllerState( PtrConnector );
                if ( (operationalState == UBM_CONTROLLER_STATE_READY) ||
                     (operationalState == UBM_CONTROLLER_STATE_REDUCED_FUNCTIONALITY) )
                {
                    break;
                }

                haliOsThreadSleep( BPLANE_THREAD_SLEEP_INTERVAL_MS );

            } while ( (operationalState != UBM_CONTROLLER_STATE_COMMN_FAILED) &&
                      (BPLANE_TIME_IS_EXCEEDED(
                           InitTimeStamp,
                           haliOsGetTimeStamp(),
                           ptrUbmdHfc->ControllerMaxWaitTime
                           ) == FALSE)
                    );

            if (operationalState == UBM_CONTROLLER_STATE_COMMN_FAILED)
            {
                ErrorPrintf((
                    "ERROR: CON-%s DFC-%02d: UBM Controller (%02Xh) Not Responsive. Skip\n",
                    PtrConnector->PtrConnectorName,
                    ptrPortRouteDesc[curPortDesc].DfcStatusCntrlDescIndex,
                    (ptrUbmdHfc->ControllerSlaveAddress << 1)
                    ));

                /* ERROR: CON-%s DFC-%02d: UBM Controller (%02Xh) Not Responsive */
                BPL_TRACE3_MACRO(
                    HALI_TRACE_SEVERITY_DEBUG,
                    BPL_TRACE_STR_ERR_UBM_CTLR_NOT_RESPONSIVE,
                    BPL_TRACE_MASK_ENUMERATION,
                    PtrConnector->StartLane,
                    ptrPortRouteDesc[curPortDesc].DfcStatusCntrlDescIndex,
                    (ptrUbmdHfc->ControllerSlaveAddress << 1)
                    );
            }

            /* Do not continue to next slave if communication with the controller has failed */
            break;
        }
    }

    /* Verify whether communication with controller has happened */
    if ( operationalState == UBM_CONTROLLER_STATE_COMMN_FAILED )
    {
        /* ERROR: PSL-%02d: Unable to read Operational State of UBM Controller */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_UBM_CNTLR_OPSTATE_FAILURE,
            BPL_TRACE_MASK_ENUMERATION,
            PtrConnector->StartLane
            );

        return BPLANE_STATUS_FAILED;
    }

    /* Read controller capability */
    status = ubmReadControllerCapability( PtrConnector );
    if ( status != BPLANE_STATUS_SUCCESS )
    {
        /* ERROR: PSL-%02d: Unable to read UBM Controller capabilities */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_UBM_CNTLR_CAP_FAILURE,
            BPL_TRACE_MASK_ENUMERATION,
            PtrConnector->StartLane
            );

        return status;
    }

    /* Read controller identity */
    status = ubmReadControllerIdentity( PtrConnector );
    if ( status != BPLANE_STATUS_SUCCESS )
    {
        /* ERROR: PSL-%02d: Unable to read UBM HFC Identity */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_UBM_CNTLR_HFC_IDFY_FAILURE,
            BPL_TRACE_MASK_ENUMERATION,
            PtrConnector->StartLane
            );

        return status;
    }

    /* Read silicon identity and version */
    status = ubmReadSiliconIdentity( PtrConnector );
    if ( status != BPLANE_STATUS_SUCCESS )
    {
        /* WARN: PSL-%02d: Unable to read UBM Silicon Identity. Status %d */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_WARNING,
            BPL_TRACE_STR_UBM_CNTLR_SI_IDFY_FAILURE,
            BPL_TRACE_MASK_ENUMERATION,
            PtrConnector->StartLane
            );
    }

    /* Generate slot mapping */
    status = ubmGenerateSlotMapping( PtrConnector, PtrFruInfo );
    if(status == BPLANE_STATUS_FAILED)
    {
        /* ERROR: PSL-%02d: UBM Slot Mapping failed */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_UBM_SLOT_MAP_FAILURE,
            BPL_TRACE_MASK_ENUMERATION,
            PtrConnector->StartLane
            );

        return status;
    }

    return status;
}

/******************************************************************************
 *
 * @Name:         ubmGenerateSlotMapping
 *
 * @Description:  This routine reads port descriptor information from the FRU
 *                and starting slot information from the controller to generate
 *                slot information. Slot information explains how many DFC will
 *                be managed by the HFC and which physical lanes from HFC has
 *                been directed to which DFCs. It will also have information
 *                about DFC indices, which is required if any DFC specific
 *                commands needs to be issued, like bringing up the drive,
 *                bring down the drive and to toggle LEDs on that particular
 *                slot.
 *
 * @param         PtrConnector : Physical connector
 * @param         PtrFruInfo   : FRU information
 *
 * @retval        #BPLANE_STATUS_SUCCESS : Slot mapping generated successfully
 * @retval        #BPLANE_STATUS_FAILED  : Unable to generate slot mapping
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS
ubmGenerateSlotMapping(
    PTR_BPLANE_CONNECTOR PtrConnector,
    PTR_UBM_FRU_INFO     PtrFruInfo
    )
{
    U8                           curPortDesc;
    U8                           maxPortDesc;
    BPLANE_STATUS                status;
    PTR_UBM_MANAGED_HFC          ptrManagedHfc;
    PTR_UBM_MANAGED_DFC          ptrManagedDfc;
    PTR_UBM_PORT_ROUTE_INFO_DESC ptrPortDesc;
    UBM_DFC_SCD                  dfcStatus;

    /* Read UBM type and unique backplane number on chassis */
    status = ubmReadBackplaneInformation( PtrConnector );
    if ( status != BPLANE_STATUS_SUCCESS )
    {
        /* ERROR: PSL-%02d: Unable to read UBM Backplane Info. Status %d */
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_UBM_BPINFO_FAILURE,
            BPL_TRACE_MASK_ENUMERATION,
            PtrConnector->StartLane,
            status
            );

        return status;
    }

    /* Read Starting slot information */
    status = ubmReadStartingSlotInformation( PtrConnector );
    if ( status != BPLANE_STATUS_SUCCESS )
    {
        /* ERROR: PSL-%02d: Unable to read UBM Starting Slot. Status %d */
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_UBM_STARTING_SLOT_FAILURE,
            BPL_TRACE_MASK_ENUMERATION,
            PtrConnector->StartLane,
            status
            );

        return status;
    }

    maxPortDesc   = PtrFruInfo->OverviewArea.PortRouteInformationDescCount;
    ptrPortDesc   = PtrFruInfo->PortRouteArea.PtrPortRouteDesc;

    /* Initialize managed DFC list for this HFC */
    ptrManagedHfc = PtrConnector->PtrManagedHfc;
    haliGenListInit( &ptrManagedHfc->MangedDfcList);

    InfoPrintf((
        "CON-%s  : UBM Backplane\n",
        PtrConnector->PtrConnectorName
        ));
    InfoPrintf((
        "|--       : ID|Spec|PSoc(xxyyzzzz): %08Xh Mux|Fea|MaxPortDesc|BpDfcCount(xxyyzzaa) %08Xh\n",
        (ptrManagedHfc->BpInfo.BpNumber << 24) |
        ((*(U8 *)&ptrManagedHfc->SiIdentity.SpecVersion) << 16) |
        (*(U16 *)&ptrManagedHfc->SiIdentity.ImageVersion),
        (PtrFruInfo->OverviewArea.IstwiDeviceArrangement << 24) |
        ((*(U8 *)&PtrFruInfo->OverviewArea.DefaultControllerFeatures) << 16) |
        (maxPortDesc << 8) |
        (*(U8 *)&PtrFruInfo->OverviewArea.DfcCount)
        ));

    BPL_TRACE1_MACRO(
        HALI_TRACE_SEVERITY_INFO,
        BPL_TRACE_STR_UBM_BACKPLANE_TYPE,
        BPL_TRACE_MASK_ENUMERATION,
        PtrConnector->StartLane
        );
    BPL_TRACE2_MACRO(
        HALI_TRACE_SEVERITY_INFO,
        BPL_TRACE_STR_UBM_BACKPLANE_INFO,
        BPL_TRACE_MASK_ENUMERATION,
        (ptrManagedHfc->BpInfo.BpNumber << 24) |
        ((*(U8 *)&ptrManagedHfc->SiIdentity.SpecVersion) << 16) |
        (*(U16 *)&ptrManagedHfc->SiIdentity.ImageVersion),
        (PtrFruInfo->OverviewArea.IstwiDeviceArrangement << 24) |
        ((*(U8 *)&PtrFruInfo->OverviewArea.DefaultControllerFeatures) << 16) |
        (maxPortDesc << 8) |
        (*(U8 *)&PtrFruInfo->OverviewArea.DfcCount)
        );

    /* Loop over all port route descriptors to generate slot mapping */
    for (curPortDesc = 0; curPortDesc < maxPortDesc; ++curPortDesc)
    {
        /* Make sure current port route descriptor belongs to this controller */
        if ((ptrPortDesc[curPortDesc].QuadPcieSupport |
             ptrPortDesc[curPortDesc].SffTa1001PcieSupport) &&
            (ptrPortDesc[curPortDesc].HfcIdentity == ptrManagedHfc->HfcIdentity))
        {
            ptrManagedDfc = haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(UBM_MANAGED_DFC) );

            if(ptrManagedDfc == NULL)
            {
                ErrorPrintf((
                    "ERROR: CON-%s DFC-%02d: Memory allocation failure for DFC element\n",
                    PtrConnector->PtrConnectorName,
                    ptrPortDesc[curPortDesc].DfcStatusCntrlDescIndex
                    ));

                return BPLANE_STATUS_FAILED;
            }

            BPLANE_ZERO_MEMORY( ptrManagedDfc, sizeof(UBM_MANAGED_DFC) );

            /* Allocate LedMutex object */
            ptrManagedDfc->LedMutex = HALI_OS_INVALID_HANDLE;
            ptrManagedDfc->LedMutex = haliOSAllocateObject( HALI_MEMORY_ID_IMEM, HALI_OS_MUTEX );
            if (HALI_OS_OBJ_ALLOC_FAILURE(ptrManagedDfc->LedMutex))
            {
                ErrorPrintf((
                    "ERROR: CON-%s DFC-%02d: Unable to allocate DFC led access mutex object\n",
                    PtrConnector->PtrConnectorName,
                    ptrPortDesc[curPortDesc].DfcStatusCntrlDescIndex
                    ));

                return BPLANE_STATUS_NO_RESOURCE;
            }

            /* Create mutex */
            if (HALI_OS_API_FAILURE(haliOsMutexCreate(
                    ptrManagedDfc->LedMutex,
                    (U8 *)UBM_LED_ACCESS_MUTEX_NAME(ptrPortDesc[curPortDesc].DfcStatusCntrlDescIndex),
                    HALI_OS_PRIORITY_INHERITANCE_ENABLED
                    )) )
            {
                ErrorPrintf((
                    "ERROR: Unable to create DFC led access mutex object\n"
                    ));
                haliOsReleaseObject( ptrManagedDfc->LedMutex );
                ptrManagedDfc->LedMutex = HALI_OS_INVALID_HANDLE;

                return BPLANE_STATUS_NO_RESOURCE;
            }


            /* Generate slot mapping */
            ptrManagedDfc->DfcDescriptorIndex  = ptrPortDesc[curPortDesc].DfcStatusCntrlDescIndex;
            ptrManagedDfc->SlotOffset          = ptrPortDesc[curPortDesc].SlotOffset;
            ptrManagedDfc->StartLane           = ptrPortDesc[curPortDesc].HfcStartingLane;
            ptrManagedDfc->LinkWidth           = 1 << ptrPortDesc[curPortDesc].LinkWidth;
            ptrManagedDfc->MaxLinkSpeed        = ptrPortDesc[curPortDesc].MaxPcieLinkRate;
            ptrManagedDfc->DerivedSlotLocation = ptrManagedHfc->StartingSlot + ptrManagedDfc->SlotOffset;

            if (ubmGetDfcStatus(
                    PtrConnector,
                    ptrManagedDfc,
                    &dfcStatus
                    ) != BPLANE_STATUS_SUCCESS )
            {
                ErrorPrintf((
                    "ERROR: PSL-%02d DFC-%02d: Unable to read DFC Status & Control Descriptor\r\n",
                    PtrConnector->StartLane + ptrManagedDfc->StartLane,
                    ptrManagedDfc->DfcDescriptorIndex
                    ));
                BPL_TRACE2_MACRO(
                    HALI_TRACE_SEVERITY_ERROR,
                    BPL_TRACE_STR_UBM_SCS_FAILURE,
                    BPL_TRACE_MASK_ENUMERATION,
                    PtrConnector->StartLane + ptrManagedDfc->StartLane,
                    ptrManagedDfc->DfcDescriptorIndex
                    );

                return BPLANE_STATUS_FAILED;
            }

            // Adjust if UBM controller reports Bifurcate Port support
            if (dfcStatus.u.Fields.Byte0.BifurcatePort)
            {
                ptrManagedDfc->StartLane    /= 2;
                ptrManagedDfc->LinkWidth    /= 2;
            }

            if ( PtrConnector->Flags & BPLANE_CONNECTOR_FLAG_LANE_REVERSED )
            {
                /* Lanes are reversed on the UBM Host Connector. Adjust the DFC Start Lane
                 * accordingly.
                 * When x4 connector is connected to Ux1 midplane with four x1 drives,
                 * DSP 0 -> StartLane 3
                 * DSP 1 -> StartLane 2
                 * DSP 2 -> StartLane 1
                 * DSP 3 -> StartLane 0
                 */
                ptrManagedDfc->StartLane = (PtrConnector->ConnectorWidth -
                                            ptrManagedDfc->LinkWidth -  ptrManagedDfc->StartLane);
            }

            InfoPrintf((
                "|-- DFC-%02d: PRID|HFCID|Slot(xxyyzzzz) %08Xh StartLane|LinkWidth|Bifurcate (xxyyzz) %06Xh\n",
                ptrManagedDfc->DfcDescriptorIndex,
                ((curPortDesc << 24) |
                 (ptrManagedHfc->HfcIdentity << 16) |
                 ptrManagedDfc->DerivedSlotLocation),
                ((PtrConnector->StartLane + ptrManagedDfc->StartLane) << 16) |
                (ptrManagedDfc->LinkWidth << 8) |
                (dfcStatus.u.Fields.Byte0.BifurcatePort)
                ));

            /* |-- DFC-%02d: PRID|HFCID|Slot %08Xh StartLane|LinkWidth|Bifurcate %06Xh */
            BPL_TRACE3_MACRO(
                HALI_TRACE_SEVERITY_INFO,
                BPL_TRACE_STR_UBM_DFC_IDENTITY_INFO,
                BPL_TRACE_MASK_ENUMERATION,
                ptrManagedDfc->DfcDescriptorIndex,
                ((curPortDesc << 24) |
                 (ptrManagedHfc->HfcIdentity << 16) |
                 ptrManagedDfc->DerivedSlotLocation),
                ((PtrConnector->StartLane + ptrManagedDfc->StartLane) << 16) |
                (ptrManagedDfc->LinkWidth << 8) |
                (dfcStatus.u.Fields.Byte0.BifurcatePort)
                );

            /* Add this DFC to the list of managed DFCs in FIFO order */
            haliGenListInsertTail( &ptrManagedHfc->MangedDfcList, &ptrManagedDfc->ListNode );

            /* Add to the number of DFCs managed by this controller */
            ptrManagedHfc->DfcCount++;
        }
    }
    InfoPrintf_Cont(("\n"));

    return BPLANE_STATUS_SUCCESS;
}

/******************************************************************************
 *
 * @Name:         ubmReadControllerState
 *
 * @Description:  This routine reads controller state from the backplane.
 *
 * @param:        PtrConnector: Physical connector
 *
 * @retval:       UBM_CONTROLLER_STATE_COMMN_FAILED : Communication with controller
 *                                                    Failed
 *                UBM_CONTROLLER_STATE_INITIALIZING : Controller is still initializing
 *                                                    state
 *                UBM_CONTROLLER_STATE_BUSY         : Controller is busy
 *                UBM_CONTROLLER_STATE_READY        : Controller is ready for
 *                                                    operation
 *                UBM_CONTROLLER_STATE_REDUCED_FUNCTIONALITY : Controller is
 *                                              operating in reduced functioanlity mode
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
UBM_CONTROLLER_OPERATIONAL_STATE
ubmReadControllerState(
    PTR_BPLANE_CONNECTOR PtrConnector
    )
{
    U8                               writeData[UBM_CMD_WRITE_OPERATIONAL_STATE_SIZE];
    U8                               writeDataSize = 0;
    U8                               readData[UBM_CMD_READ_OPERATIONAL_STATE_SIZE];
    U8                               readDataSize;
    U8                               checksumState;
    BPLANE_STATUS                    status;
    UBM_CONTROLLER_OPERATIONAL_STATE operationState;

    /* Start of with invalid state */
    readDataSize   = UBM_CMD_READ_OPERATIONAL_STATE_SIZE;
    operationState = UBM_CONTROLLER_STATE_COMMN_FAILED;

    /* Prepare data to send to controller */
    writeData[writeDataSize++] = UBM_CMD_OPERATIONAL_STATE;

    /* Read operational state from the controller */
    status = ubmWriteReadFromController(
                 PtrConnector,
                 writeData,
                 writeDataSize,
                 readData,
                 readDataSize
                 );

    /* Make sure controller is responding */
    if(status == BPLANE_STATUS_FAILED)
    {
        ErrorPrintf((
            "ERROR: CON-%s (%s): UBM Controller Write-Read failed. status %d\n",
            PtrConnector->PtrConnectorName,
            __func__,
            status
            ));
        /* ERROR: PSL-%02d: UBM Controller Write-Read failed. status %d */
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_ERR_UBM_CTLR_WR_RD_FAILED,
            BPL_TRACE_MASK_ENUMERATION,
            PtrConnector->StartLane,
            status
            );


        return operationState;
    }

    /* Verify checksum for read data is valid */
    checksumState = ubmVerifyControllerChecksum (readData, readDataSize);

    if(checksumState == UBM_CHECKSUM_VALID)
    {
        operationState = (UBM_CONTROLLER_OPERATIONAL_STATE)readData[0];
    }
    else {
        ErrorPrintf((
            "ERROR: CON-%s (%s): Invalid checksum while reading UBM Controller Operational State\n",
            PtrConnector->PtrConnectorName,
            __func__
            ));
    }

    return operationState;
}

/******************************************************************************
 *
 * @Name:         ubmReadControllerIdentity
 *
 * @Description:  This routine reads identification number of controller (HFC).
 *
 * @param:        PtrConnector: Pointer to physical connector
 *
 * @retval:       BPLANE_STATUS_SUCCESS : Successfully read the identity number
 *                BPLANE_STATUS_FAILED  : Failed to read controller identity
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS ubmReadControllerIdentity (PTR_BPLANE_CONNECTOR PtrConnector)
{
    U8                    writeData[UBM_CMD_WRITE_HFC_IDENTITY_SIZE];
    U8                    writeDataSize = 0;
    U8                    readData[UBM_CMD_READ_HFC_IDENTITY_SIZE];
    U8                    readDataSize;
    U8                    checksumState;
    BPLANE_STATUS         status;
    PTR_UBM_MANAGED_HFC   ptrManagedHfc;

    readDataSize   = UBM_CMD_READ_HFC_IDENTITY_SIZE;
    ptrManagedHfc  = PtrConnector->PtrManagedHfc;

    /* Prepare command byte */
    writeData[writeDataSize++] = UBM_CMD_HFC_IDENTITY_INFO;

    /* Read HFC identity from the controller */
    status = ubmWriteReadFromController (PtrConnector,
                                         writeData,
                                         writeDataSize,
                                         readData,
                                         readDataSize
                                         );

    /* Make sure controller is responding */
    if(status == BPLANE_STATUS_FAILED)
    {
        ErrorPrintf((
            "ERROR: CON-%s: Unable to read UBM HFC Info\n",
            PtrConnector->PtrConnectorName
            ));
        /* ERROR: PSL-%02d: Unable to read UBM HFC Info */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_ERR_UBM_HFC_INF_RD_FAILED,
            BPL_TRACE_MASK_ENUMERATION,
            PtrConnector->StartLane
            );

        return status;
    }

    /* Verify checksum for read data is valid */
    checksumState = ubmVerifyControllerChecksum (readData, readDataSize);

    if(checksumState == UBM_CHECKSUM_VALID)
    {
        /* Extract HFC identity */
        ptrManagedHfc->HfcIdentity = UBM_EXTRACT_HFC_IDENTITY_NUM(readData);

        /* Extract port type managed by this HFC */
        ptrManagedHfc->PortType    = UBM_EXTRACT_PORT_TYPE(readData);

        return BPLANE_STATUS_SUCCESS;
    }

    ErrorPrintf((
        "ERROR: CON-%s DFC-%02d (%s): Invalid checksum while reading HFC Identity\n",
        PtrConnector->PtrConnectorName,
        ptrManagedHfc->SelectedDfcIndex,
        __func__
        ));

    return BPLANE_STATUS_FAILED;
}

/******************************************************************************
 *
 * @Name:         ubmReadFeature
 *
 * @Description:  This routine reads UBM features.
 *
 * @param:        PtrConnector: Pointer to physical connector
 *
 * @retval:       U8 : Ubm feature value
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/

U8 ubmReadFeature( PTR_BPLANE_CONNECTOR PtrConnector)
{
    U8                    writeData[UBM_CMD_READ_FEATURE_SIZE];
    U8                    readData[UBM_CMD_READ_FEATURE_SIZE];
    U8                    readDataSize = UBM_CMD_READ_FEATURE_SIZE;
    U8                    writeDataSize = 0;
    U8                    feature = 0xFF;
    BPLANE_STATUS         status;
    U8                    checksumState;

    /* Prepare command byte */
    writeData[writeDataSize++] = UBM_CMD_FEATURES_INFO;


    status = ubmWriteReadFromController(
                 PtrConnector,
                 writeData,
                 writeDataSize,
                 readData,
                 readDataSize
                 );

    /* Make sure controller is responding */
    if(status == BPLANE_STATUS_FAILED)
    {
        ErrorPrintf((
            "ERROR: CON-%s: Unable to read UBM Features\n",
            PtrConnector->PtrConnectorName
            ));
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_UBM_CNTLR_READ_FEA_FAILURE,
            BPL_TRACE_MASK_ENUMERATION,
            PtrConnector->StartLane
            );
        return feature;
    }

    /* Verify checksum for read data is valid */
    checksumState = ubmVerifyControllerChecksum(
                        readData,
                        readDataSize
                        );

    if(checksumState == UBM_CHECKSUM_VALID)
    {
        feature = readData[0];
    }
    return feature;
}

/******************************************************************************
 *
 * @Name:         ubmConfigureControllerWithDefaultFeatures
 *
 * @Description:  This routine configures controller with following features.
 *                o Enable read checksum creation
 *                o Enable write checksum verification
 *                o Disable legacy mode of operation (Enables interrupt mode)
 *                o Disable change of change count mask on PCIe reset
 *                o Enable change of change count mask on Drive state change
 *                o Disable change of change count mask on operation state change
 *
 * @param:        PtrConnector: Pointer to physical connector
 *
 * @retval:       BPLANE_STATUS_SUCCESS : Successfully read the identity number
 *                BPLANE_STATUS_FAILED  : Failed to read controller identity
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS
ubmConfigureControllerWithDefaultFeatures(
    PTR_BPLANE_CONNECTOR PtrConnector)
{
    U8                    writeData[UBM_CMD_WRITE_FEATURE_SIZE];
    U8                    writeDataSize = 0;
    U8                    defaultFeature = 0;
    BPLANE_STATUS         status;
    UBM_LAST_CMD_STATUS   lastCmdStatus;
    PTR_UBM_MANAGED_HFC   ptrManagedHfc;
    U8                    attemptLcsCount = UBM_LCS_ATTEMPT_CNT;

    ptrManagedHfc  = PtrConnector->PtrManagedHfc;

    /* Prepare command data bytes */
    defaultFeature = UBM_FEATURE_DEFAULT;

    if (ptrManagedHfc->Capability.ChangeDetectOperation)
    {
        defaultFeature |= (0 << UBM_FEATURE_CPRSNT_LEGACY_OP_SHIFT);

        PtrConnector->InterruptMode = BPLANE_INTERRUPT_MODE_CHANGE_DETECT;
    }
    else
    {
        defaultFeature |= (1 << UBM_FEATURE_CPRSNT_LEGACY_OP_SHIFT);

        PtrConnector->InterruptMode = BPLANE_INTERRUPT_MODE_CPRSNT;
    }

    do
    {
        writeDataSize = 0;
        /* Prepare command byte */
        writeData[writeDataSize++] = UBM_CMD_FEATURES_INFO;
        writeData[writeDataSize++] = defaultFeature;

        /* Add reserved byte as command byte data */
        writeData[writeDataSize++] = 0U;

        /* Issue command to the controller */
        status = ubmWriteToController (PtrConnector,
                                       writeData,
                                       writeDataSize
                                      );

        /* Make sure controller is responding */
        if(status == BPLANE_STATUS_FAILED)
        {
            ErrorPrintf((
                "ERROR: CON-%s: Unable to set UBM Controller Features\n",
                PtrConnector->PtrConnectorName
                ));
            BPL_TRACE1_MACRO(
                HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_UBM_CNTLR_SET_FEA_FAILURE,
                BPL_TRACE_MASK_ENUMERATION,
                PtrConnector->StartLane
                );
            return status;
        }

        /* Verify last write command was successful */
        lastCmdStatus = ubmReadLastCommandStatus (PtrConnector);
        attemptLcsCount--;
    }while(lastCmdStatus != UBM_LAST_CMD_SUCCESS && attemptLcsCount != 0);

    if(lastCmdStatus == UBM_LAST_CMD_SUCCESS)
    {
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_INFO,
            BPL_TRACE_STR_UBM_SET_FEATURE,
            BPL_TRACE_MASK_ENUMERATION,
            PtrConnector->StartLane,
            defaultFeature
            );

        return BPLANE_STATUS_SUCCESS;
    }

    ErrorPrintf((
        "ERROR: CON-%s: LCS failed while setting UBM Controller Features\n",
        PtrConnector->PtrConnectorName
        ));

    return BPLANE_STATUS_FAILED;
}

/******************************************************************************
 *
 * @Name:         ubmReadControllerCapability
 *
 * @Description:  This routine reads capability of controller (HFC).
 *
 * @param:        PtrConnector: Pointer to physical connector
 *
 * @retval:       BPLANE_STATUS_SUCCESS : Successfully read the capability
 *                BPLANE_STATUS_FAILED  : Failed to read controller capability
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS
ubmReadControllerCapability(
    PTR_BPLANE_CONNECTOR PtrConnector
    )
{
    U8                    writeData[UBM_CMD_WRITE_CAPABILITY_SIZE];
    U8                    writeDataSize = 0;
    U8                    readData[UBM_CMD_READ_CAPABILITY_SIZE];
    U8                    readDataSize;
    U8                    checksumState;
    BPLANE_STATUS         status;
    PTR_UBM_MANAGED_HFC   ptrManagedHfc;

    readDataSize   = UBM_CMD_READ_CAPABILITY_SIZE;
    ptrManagedHfc  = PtrConnector->PtrManagedHfc;

    /* Prepare command byte */
    writeData[writeDataSize++] = UBM_CMD_CAPABILITY_INFO;

    /* Read HFC identity from the controller */
    status = ubmWriteReadFromController(
                 PtrConnector,
                 writeData,
                 writeDataSize,
                 readData,
                 readDataSize
                 );

    /* Make sure controller is responding */
    if(status == BPLANE_STATUS_FAILED)
    {
        ErrorPrintf((
            "ERROR: CON-%s: Unable to read UBM Controller capabilities\n",
            PtrConnector->PtrConnectorName
            ));
        /* ERROR: CON-%s: Unable to read UBM Controller capabilities */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_ERR_UBM_CAP_RD_FAILED,
            BPL_TRACE_MASK_ENUMERATION,
            PtrConnector->StartLane
            );

        return status;
    }

    /* Verify checksum for read data is valid */
    checksumState = ubmVerifyControllerChecksum(
                        readData,
                        readDataSize
                        );

    if(checksumState == UBM_CHECKSUM_VALID)
    {
        /* Extract controller capabilities, ignore checksum byte */
        haliMemcpy( &ptrManagedHfc->Capability, readData, readDataSize - 1 );

        return BPLANE_STATUS_SUCCESS;
    }

    ErrorPrintf((
        "ERROR: CON-%s: Invalid checksum while reading UBM Controller capabilities\n",
        PtrConnector->PtrConnectorName
        ));

    return BPLANE_STATUS_FAILED;
}

/******************************************************************************
 *
 * @Name:         ubmReadSiliconIdentity
 *
 * @Description:  Returns Controller Vendor and Device IDs,
 *                UBM Specification and Version
 *
 * @param         PtrConnector: Pointer to physical connector
 *
 * @retval        #BPLANE_STATUS_SUCCESS : Returns BP Silicon Identity info
 * @retval        #BPLANE_STATUS_FAILED  : Communication with BP failed
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS
ubmReadSiliconIdentity(
    PTR_BPLANE_CONNECTOR PtrConnector)
{
    U8                    writeData[UBM_CMD_WRITE_SILICON_IDENTITY_SIZE];
    U8                    writeDataSize = 0;
    U8                    readData[UBM_CMD_READ_SILICON_IDENTITY_SIZE];
    U8                    readDataSize;
    U8                    checksumState;
    BPLANE_STATUS         status;
    PTR_UBM_MANAGED_HFC   ptrManagedHfc;

    readDataSize   = UBM_CMD_READ_SILICON_IDENTITY_SIZE;
    ptrManagedHfc  = PtrConnector->PtrManagedHfc;

    /* If this command fails for any reason, the caller may not necessarily
     * bail out the BP probing since the BP identity details are optional
     * info.
     * Initialize Silicon Identity with 0xFF, so any later references
     * to the identity details will not be misunderstood to be valid data.
     */
    memset(&ptrManagedHfc->SiIdentity, 0xFF, sizeof(ptrManagedHfc->SiIdentity));

    /* Prepare command byte */
    writeData[writeDataSize++] = UBM_CMD_SILICON_IDENTITY;

    /* Read backplane information from the controller */
    status = ubmWriteReadFromController(
                 PtrConnector,
                 writeData,
                 writeDataSize,
                 readData,
                 readDataSize
                 );

    /* Make sure controller is responding */
    if ( status != BPLANE_STATUS_SUCCESS )
    {
        ErrorPrintf((
            "ERROR: CON-%s: Unable to read UBM Silicon Identity. Status %d\n",
            PtrConnector->PtrConnectorName,
            status
            ));
        /* ERROR: PSL-%02d: Unable to read UBM Silicon Identity. Status %d */
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_ERR_UBM_SILICON_ID_RD_FAILED,
            BPL_TRACE_MASK_ENUMERATION,
            PtrConnector->StartLane,
            status
            );

        return status;
    }

    /* Verify checksum for read data is valid */
    checksumState = ubmVerifyControllerChecksum( readData, readDataSize );
    if ( checksumState == UBM_CHECKSUM_VALID )
    {
        ptrManagedHfc->SiIdentity= *(PTR_UBM_SILICON_IDENTITY)readData;

        return BPLANE_STATUS_SUCCESS;
    }

    ErrorPrintf((
        "ERROR: CON-%s: Invalid checksum while reading UBM Silicon Identity\n",
        PtrConnector->PtrConnectorName
        ));

    return BPLANE_STATUS_FAILED;
}

/******************************************************************************
 *
 * @Name:         ubmReadBackplaneInformation
 *
 * @Description:  This routine reads backplane number and backplane type
 *                from the controller
 *
 * @param         PtrConnector: Pointer to physical connector
 *
 * @retval        #BPLANE_STATUS_SUCCESS : Successfully read BP Type and ID
 * @retval        #BPLANE_STATUS_FAILED  : Failed to read BP Type and ID
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS
ubmReadBackplaneInformation(
    PTR_BPLANE_CONNECTOR PtrConnector)
{
    U8                    writeData[UBM_CMD_WRITE_BACKPLANE_INFO_SIZE];
    U8                    writeDataSize = 0;
    U8                    readData[UBM_CMD_READ_BACKPLANE_INFO_SIZE];
    U8                    readDataSize;
    U8                    checksumState;
    BPLANE_STATUS         status;
    PTR_UBM_MANAGED_HFC   ptrManagedHfc;

    readDataSize   = UBM_CMD_READ_BACKPLANE_INFO_SIZE;
    ptrManagedHfc  = PtrConnector->PtrManagedHfc;

    /* Prepare command byte */
    writeData[writeDataSize++] = UBM_CMD_BACKPLANE_INFO;

    /* Read backplane information from the controller */
    status = ubmWriteReadFromController(
                 PtrConnector,
                 writeData,
                 writeDataSize,
                 readData,
                 readDataSize
                 );

    /* Make sure controller is responding */
    if ( status != BPLANE_STATUS_SUCCESS )
    {
        ErrorPrintf((
            "ERROR: CON-%s: Unable to read UBM Backplane Info. Status %d\n",
            PtrConnector->PtrConnectorName,
            status
            ));
        /* ERROR: PSL-%02d: Unable to read UBM Backplane Info. status %d */
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_ERR_UBM_BP_INFO_RD_FAILED,
            BPL_TRACE_MASK_ENUMERATION,
            PtrConnector->StartLane,
            status
            );

        return status;
    }

    /* Verify checksum for read data is valid */
    checksumState = ubmVerifyControllerChecksum(
                        readData,
                        readDataSize);

    if ( checksumState == UBM_CHECKSUM_VALID )
    {
        ptrManagedHfc->BpInfo = *(PTR_UBM_BP_INFO)readData;

        return BPLANE_STATUS_SUCCESS;
    }

    ErrorPrintf((
        "ERROR: CON-%s: Invalid checksum while reading UBM Backplane Info\n",
        PtrConnector->PtrConnectorName
        ));

    return BPLANE_STATUS_FAILED;
}

/******************************************************************************
 *
 * @Name:         ubmReadStartingSlotInformation
 *
 * @Description:  This routine reads the starting slot number from the controller
 *
 * @param         PtrConnector: Pointer to physical connector
 *
 * @retval        #BPLANE_STATUS_SUCCESS : Successfully read the slot info
 * @retval        #BPLANE_STATUS_FAILED  : Failed to read the slot info
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS
ubmReadStartingSlotInformation(
    PTR_BPLANE_CONNECTOR PtrConnector)
{
    U8                    writeData[UBM_CMD_WRITE_STARTING_SLOT_INFO_SIZE];
    U8                    writeDataSize = 0;
    U8                    readData[UBM_CMD_READ_STARTING_SLOT_INFO_SIZE];
    U8                    readDataSize;
    U8                    checksumState;
    BPLANE_STATUS         status;
    PTR_UBM_MANAGED_HFC   ptrManagedHfc;

    readDataSize   = UBM_CMD_READ_STARTING_SLOT_INFO_SIZE;
    ptrManagedHfc  = PtrConnector->PtrManagedHfc;

    /* Prepare command byte */
    writeData[writeDataSize++] = UBM_CMD_STARTING_SLOT_INFO;

    /* Read backplane information from the controller */
    status = ubmWriteReadFromController(
                 PtrConnector,
                 writeData,
                 writeDataSize,
                 readData,
                 readDataSize
                 );

    /* Make sure controller is responding */
    if ( status != BPLANE_STATUS_SUCCESS )
    {
        ErrorPrintf((
            "ERROR: CON-%s: Unable to read UBM Starting Slot. Status %d\n",
            PtrConnector->PtrConnectorName,
            status
            ));
        /* ERROR: CON-%s: Unable to read UBM Starting Slot. status %d */
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_ERR_UBM_START_SLOT_RD_FAILED,
            BPL_TRACE_MASK_ENUMERATION,
            PtrConnector->StartLane,
            status
            );

        return status;
    }

    /* Verify checksum for read data is valid */
    checksumState = ubmVerifyControllerChecksum(
                        readData,
                        readDataSize
                        );

    if ( checksumState == UBM_CHECKSUM_VALID )
    {
        ptrManagedHfc->StartingSlot = readData[0];

        return BPLANE_STATUS_SUCCESS;
    }

    ErrorPrintf((
        "ERROR: CON-%s : Invalid checksum while reading UBM Starting Slot\n",
        PtrConnector->PtrConnectorName
        ));

    return BPLANE_STATUS_FAILED;
}

/******************************************************************************
 *
 * @Name:         ubmReadLastCommandStatus
 *
 * @Description:  This routine reads last written command status from the
 *                controller. It will retry LCS command in case UBM invalid checksum
 *                error returned. Any status other than invalid checksum is
 *                handled by the caller.
 *
 * @param         PtrConnector: Pointer to physical connector
 *
 * @retval        #UBM_LAST_CMD_FAILED : Last command write is failed
 * @retval        #UBM_LAST_CMD_SUCCESS : Last command write was successful
 * @retval        #UBM_LAST_CMD_INVALID_CHECKSUM : Checksum was not valid
 * @retval        #UBM_LAST_CMD_MORE_BYTES : Too many data bytes
 * @retval        #UBM_LAST_CMD_NO_ACCESS : Command request failed
 * @retval        #UBM_LAST_CMD_CHANGE_COUNT_MISMATCH : Change count mis match
 * @retval        #UBM_LAST_CMD_BUSY : Controller is busy
 * @retval        #UBM_LAST_CMD_INVALID_CMD : Last command is not supported
 * @retval        #UBM_LAST_CMD_INVALID_DESC_IDX : Invalid descriptor index
 * @retval        #UBM_LAST_CMD_INVALID : Controller communication has failed
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
UBM_LAST_CMD_STATUS
ubmReadLastCommandStatus(
    PTR_BPLANE_CONNECTOR PtrConnector)
{
    U8                    writeData[UBM_CMD_WRITE_LAST_CMD_STATUS_SIZE];
    U8                    writeDataSize = 0;
    U8                    readData[UBM_CMD_READ_LAST_CMD_STATUS_SIZE];
    U8                    readDataSize;
    U8                    checksumState;
    BPLANE_STATUS         status;
    UBM_LAST_CMD_STATUS   lastCmdStatus;
    U8                    attemptLcsCount = UBM_LCS_ATTEMPT_CNT;

    /* Start of with invalid state */
    readDataSize   = UBM_CMD_READ_LAST_CMD_STATUS_SIZE;
    lastCmdStatus  = UBM_LAST_CMD_INVALID;
    do
    {
        writeDataSize = 0;

        /* Prepare command byte */
        writeData[writeDataSize++] = UBM_CMD_LAST_CMD_STATUS;

        /* Read last command status from the controller */
        status = ubmWriteReadFromController (PtrConnector,
                                             writeData,
                                             writeDataSize,
                                             readData,
                                             readDataSize
                                             );

        /* Make sure controller is responding */
        if ( status == BPLANE_STATUS_FAILED )
        {
            return lastCmdStatus;
        }

        /* Verify checksum for read data is valid */
        checksumState = ubmVerifyControllerChecksum(
                            readData,
                            readDataSize);
        attemptLcsCount--;
    }while( (checksumState == UBM_CHECKSUM_INVALID) && (attemptLcsCount != 0) );

    if ( checksumState == UBM_CHECKSUM_VALID )
    {
        lastCmdStatus = (UBM_LAST_CMD_STATUS)readData[0];
    }

    return lastCmdStatus;
}

/******************************************************************************
 *
 * @Name:         ubmVerifyControllerChecksum
 *
 * @Description:  This routine calculates the checksum of data ignoring last
 *                byte, checksum byte. And, compares new checksum with checksum
 *                byte.
 *
 * @param         #PtrBuff  : Data for checksum verification
 * @param         #BuffSize : Size of the buffer
 *
 * @retval        #UBM_CHECKSUM_VALID   : Checksum for data is valid
 * @retval        #UBM_CHECKSUM_INVALID : Checksum verification failed
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
U8 ubmVerifyControllerChecksum (PU8 PtrBuff, U32 BuffSize)
{
    U8 newChecksum;
    U8 oldChecksum;

    /* Read previous checksum value */
    oldChecksum = PtrBuff[--BuffSize];

    /* Calculate new checksum */
    newChecksum = ubmCalculateChecksum(
                      PtrBuff,
                      BuffSize,
                      UBM_CHECKSUM_SEED_CTLR);

    if ( newChecksum == oldChecksum )
    {
        return UBM_CHECKSUM_VALID;
    }

    return UBM_CHECKSUM_INVALID;
}

/******************************************************************************
 *
 * @Name:         ubmCalculateChecksum
 *
 * @Description:  This routine calculates the checksum for the transaction with
 *                the controller or FRU (determined based on the Seed value)
 *                using an algorithm mentioned in the SFF-TA-1005 R1.1 Document.
 *
 * @param         PtrBuff  : Data for checksum
 * @param         BuffSize : Size of the buffer
 * @param         Seed     : Seed value for checksum calculation
 *
 * @retval        U8 : Calculated Checksum value
 *
 *****************************************************************************/
U8 ubmCalculateChecksum(U8 *PtrBuff, U32 BuffSize, U8 Seed)
{
    U8  checksum;
    U32 byteCount;

    /* Start with the seed value A5h */
    checksum = Seed;

    for ( byteCount = 0U; byteCount < BuffSize; ++byteCount )
    {
        /* Add all the bytes to the checksum, ignore overflow */
        checksum += PtrBuff[byteCount];
    }

    /* Compute 2's complement of the checksum */
    checksum = UBM_GET_TWOS_COMPLEMENT( checksum );

    return checksum;
}

/******************************************************************************
 *
 * @Name:         ubmReadFromFru
 *
 * @Description:  This routine reads required number of byes from the FRU
 *                into the provided buffer.
 *
 * @param         PtrConnector : Pointer to physical connector
 * @param         PtrBuff      : Buffer to read
 * @param         BuffSize     : Size of the buffer
 * @param         Offset       : Offset in FRU from where data to be read
 *
 * @retval        #BPLANE_STATUS_SUCCESS              : Successfully read the data from the
 *                                                      FRU
 * @retval        #BPLANE_STATUS_FAILED               : Failed to communicate with FRU
 * @retval        #BPLANE_STATUS_SLAVE_NOT_RESPONDING : FRU not responding
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS
ubmReadFromFru(
    PTR_BPLANE_CONNECTOR PtrConnector,
    U8                  *PtrBuff,
    U32                  BuffSize,
    U8                   Offset
    )
{
    U8            writeByteCount;
    BPLANE_STATUS status;

    /* Start of with invalid status */
    status = BPLANE_STATUS_FAILED;

    /* At this point only 2-Wire communication is supported */
    if(PtrConnector->CommunicationMode != BPLANE_COMM_MODE_ISTWI)
    {
        ErrorPrintf((
            "ERROR: CON-%s (%s): Only ISTWI communication is supported for UBM access\n",
            PtrConnector->PtrConnectorName,
            __func__
            ));

        return status;
    }

    /* Offset size is fixed to 1 byte */
    writeByteCount = 1;

    /* Initiate read operation */
    status = bplaneIstwiWriteReadSequence(
                 PtrConnector,
                 UBM_FRU_ISTWI_ADDRESS,
                 &Offset,
                 writeByteCount,
                 PtrBuff,
                 BuffSize,
                 FALSE,
                 BPLANE_TYPE_UBM);

    if ( ( status != BPLANE_STATUS_SUCCESS ) &&
         ( status != BPLANE_STATUS_SLAVE_NOT_RESPONDING ) )
    {
        ErrorPrintf((
            "ERROR: CON-%s (%s): UBM Controller Write-Read failed (%s)\n",
            PtrConnector->PtrConnectorName,
            __func__,
            bplaneConvertStatusToMessage(status)
            ));
        /* ERROR: PSL-%02d: UBM Controller Write-Read failed. status %d */
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_ERR_UBM_CTLR_WR_RD_FAILED,
            BPL_TRACE_MASK_ENUMERATION,
            PtrConnector->StartLane,
            status
            );
    }

    return status;
}

/******************************************************************************
 *
 * @Name:         ubmReadFromController
 *
 * @Description:  This routine reads required number of byes from the controller
 *                into the provided buffer. This routine invokes underlying
 *                backplane APIs to read the data via ISTWI or through SGPIO.
 *
 * @param:        PtrConnector : Pointer to physical connector
 *                PtrBuff      : Buffer to read
 *                BuffSize     : Size of the buffer
 *
 * @retval:       BPLANE_STATUS_SUCCESS : Successfully read from controller
 *                BPLANE_STATUS_FAILED  : Failed to communicate with controller
 *
 * @note:         o At this point only ISTWI support has been provided.
 *
 *****************************************************************************/
BPLANE_STATUS
ubmReadFromController(
    PTR_BPLANE_CONNECTOR PtrConnector,
    PU8                  PtrBuff,
    U32                  BuffSize
    )
{
    BPLANE_STATUS         status;
    PTR_UBM_MANAGED_HFC   ptrManagedHfc;

    ptrManagedHfc = PtrConnector->PtrManagedHfc;

    /* Verify that communication mechanism is via ISTWI */
    if(PtrConnector->CommunicationMode == BPLANE_COMM_MODE_ISTWI)
    {
        status = bplaneIstwiRead(
                     PtrConnector,
                     ptrManagedHfc->ControllerSlaveAddress,
                     PtrBuff,
                     BuffSize,
                     BPLANE_TYPE_UBM
                     );
    }
    else
    {
        /* Communication via SGPIO is not supported yet */
        status = BPLANE_STATUS_FAILED;
    }

    if(status == BPLANE_STATUS_SLAVE_NOT_RESPONDING)
    {
        ErrorPrintf((
            "ERROR: CON-%s: UBM Controller Read failed. Not Responding\n",
            PtrConnector->PtrConnectorName
            ));
        /* ERROR: PSL-%02d: UBM Controller Read failed. Not Responding */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_ERR_UBM_CTLR_RD_FAILED_NO_RSPND,
            BPL_TRACE_MASK_GENERAL,
            PtrConnector->StartLane
            );

        status = BPLANE_STATUS_FAILED;
    }

    return status;
}

/******************************************************************************
 *
 * @Name:         ubmWriteToController
 *
 * @Description:  This routine writes required number of byes to the controller.
 *                This routine invokes underlying backplane APIs to write
 *                the data via ISTWI or through SGPIO.
 *
 * @param         PtrConnector : Pointer to physical connector
 * @param         PtrBuff      : Buffer to Write
 * @param         BuffSize     : Size of the buffer
 *
 * @retval        #BPLANE_STATUS_SUCCESS : Successfully write to controller
 * @retval        #BPLANE_STATUS_FAILED  : Failed to communicate with controller
 *
 * @note:         o At this point only ISTWI support has been provided.
 *****************************************************************************/
BPLANE_STATUS
ubmWriteToController(
    PTR_BPLANE_CONNECTOR PtrConnector,
    PU8                  PtrBuff,
    U32                  BuffSize
    )
{
    BPLANE_STATUS         status;
    PTR_UBM_MANAGED_HFC   ptrManagedHfc;

    /* Register for checksum calculation */
    ptrManagedHfc = PtrConnector->PtrManagedHfc;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneCalculateChecksum = ubmCalculateChecksum;

    /* Verify that communication mechanism is via ISTWI */
    if(PtrConnector->CommunicationMode == BPLANE_COMM_MODE_ISTWI)
    {
        status = bplaneIstwiWrite(
                     PtrConnector,
                     ptrManagedHfc->ControllerSlaveAddress,
                     PtrBuff,
                     BuffSize,
                     TRUE,
                     BPLANE_TYPE_UBM
                     );
    }
    else
    {
        /* Communication via SGPIO is not supported yet */
        status = BPLANE_STATUS_FAILED;
    }

    if(status == BPLANE_STATUS_SLAVE_NOT_RESPONDING)
    {
        ErrorPrintf((
            "ERROR: CON-%s: UBM Controller Write failed. Not Responding\n",
            PtrConnector->PtrConnectorName
            ));
        /* ERROR: PSL-%02d: UBM Controller Write failed. Not Responding */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_ERR_UBM_CTLR_WR_FAILED_NO_RSPND,
            BPL_TRACE_MASK_GENERAL,
            PtrConnector->StartLane
            );

        status = BPLANE_STATUS_FAILED;
    }

    return status;
}

/******************************************************************************
 *
 * @Name:         ubmWriteReadFromController
 *
 * @Description:  This routine writes required number of byes to the controller.
 *                And, reads required number of bytes from the controller.
 *                This routine invokes underlying backplane APIs to write/read
 *                the data via ISTWI or through SGPIO.
 *
 * @param         PtrConnector  : Pointer to physical connector
 * @param         PtrWriteBuff  : Write buffer
 * @param         WriteBuffSize : Number of bytes from buffer to write
 * @param         PtrReadBuff   : Read buffer
 * @param         ReadBuffSize  : Number of bytes to read into the buffer
 *
 * @retval        #BPLANE_STATUS_SUCCESS : Successfully communicated with controller
 * @retval        #BPLANE_STATUS_FAILED  : Failed to communicate with controller
 *
 * @note:         o At this point only ISTWI support has been provided.
 *****************************************************************************/
BPLANE_STATUS
ubmWriteReadFromController(
    PTR_BPLANE_CONNECTOR PtrConnector,
    PU8                  PtrWriteBuff,
    U32                  WriteBuffSize,
    PU8                  PtrReadBuff,
    U32                  ReadBuffSize
    )
{
    BPLANE_STATUS           status;
    PTR_UBM_MANAGED_HFC     ptrManagedHfc;

    /* Register for checksum calculation */
    ptrManagedHfc = PtrConnector->PtrManagedHfc;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneCalculateChecksum = ubmCalculateChecksum;

    /* Verify that communication mechanism is via ISTWI */
    if(PtrConnector->CommunicationMode == BPLANE_COMM_MODE_ISTWI)
    {
        status = bplaneIstwiWriteReadSequence(
                     PtrConnector,
                     ptrManagedHfc->ControllerSlaveAddress,
                     PtrWriteBuff,
                     WriteBuffSize,
                     PtrReadBuff,
                     ReadBuffSize,
                     TRUE,
                     BPLANE_TYPE_UBM
                     );
     }
    else
    {
        /* Communication via SGPIO is not supported yet */
        status = BPLANE_STATUS_FAILED;
    }

    if(status == BPLANE_STATUS_SLAVE_NOT_RESPONDING)
    {
        ErrorPrintf((
            "ERROR: CON-%s: UBM Controller Write-Read failed. Not Responding\n",
            PtrConnector->PtrConnectorName
            ));
        /* ERROR: PSL-%02d: UBM Controller Write-Read failed. status %d */
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_ERR_UBM_CTLR_WR_RD_FAILED,
            BPL_TRACE_MASK_GENERAL,
            PtrConnector->StartLane,
            status
            );

        status = BPLANE_STATUS_FAILED;
    }

    return status;
}

/******************************************************************************
 *
 * @Name:         ubmReleaseFru
 *
 * @Description:  This routine frees Port Descriptors which are allocated
 *                on the go.
 *
 * @param         PtrFru  : FRU data
 *****************************************************************************/
void ubmReleaseFru(PTR_UBM_FRU_INFO PtrFru)
{
    /* Apart from port route descriptor all FRU memory allocated statically */
    if ( PtrFru->PortRouteArea.PtrPortRouteDesc != NULL )
    {
        haliFree( PtrFru->PortRouteArea.PtrPortRouteDesc );

        PtrFru->PortRouteArea.PtrPortRouteDesc = NULL;
    }
}

/******************************************************************************
 *
 * @Name:         ubmReleaseManagedHfc
 *
 * @Description:  This routine frees all resources (memory, mutex)
 *                for the Managed HFC and all DFCs behind it
 *
 * @param:        PtrConnector: Pointer to physical connector
 *
 * @note          This function is not expected to fail
 *
 *****************************************************************************/
void ubmReleaseManagedHfc (PTR_BPLANE_CONNECTOR PtrConnector)
{
    PTR_GEN_LIST_NODE   ptrListNode;
    PTR_UBM_MANAGED_DFC ptrManagedDfc;
    PTR_UBM_MANAGED_HFC ptrManagedHfc;

    ptrManagedHfc = PtrConnector->PtrManagedHfc;

    /* Free all DFCs managed by this HFC */
    while(!haliGenListIsEmpty (&ptrManagedHfc->MangedDfcList))
    {
        /* Extract first DFC from the list */
        ptrListNode = haliGenListGetNext (&ptrManagedHfc->MangedDfcList);

        ptrManagedDfc = haliGenListGetEntry (ptrListNode, UBM_MANAGED_DFC, ListNode);

        /* No need to process this node again */
        haliGenListRemove (ptrListNode);

        /* Release DFC LED access mutex */
        bplaneFreeMutex( &ptrManagedDfc->LedMutex );

        /* Remove current DFC */
        haliFree (ptrManagedDfc);
    }

    /* Release managed HFC */
    haliFree (ptrManagedHfc);

    /* Mark that no HFC present behind this connector */
    PtrConnector->PtrManagedHfc = NULL;
}

/******************************************************************************
 *
 * @Name:         ubmDeregisterFromMonitoring
 *
 * @Description:  This routine calls appropriate clean up function for HFC
 *                and initializes all monitoring function pointers for this
 *                connector to NULL
 *
 * @param:        PtrConnector: Pointer to physical connector
 *****************************************************************************/
void ubmDeregisterFromMonitoring (PTR_BPLANE_CONNECTOR PtrConnector)
{
    /* Clean up HFC and DFC resources */
    ubmReleaseManagedHfc (PtrConnector);

    /* De-register all function pointers except bring up function */
    PtrConnector->BplaneMonitorFunctions.PtrBplaneSetLed       = NULL;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneGetLed       = NULL;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneBringDownHfc = NULL;
}


/******************************************************************************
 *
 * @Name:         ubmBplaneInitializeDrives
 *
 * @Description:  This routine enumerates the NVMe drives presented by the UBM
 *                backplane and performs the PCIe reset sequence.
 *
 * @param:        PtrConnector: Pointer to physical connector
 *
 * @retval:       BPLANE_STATUS_SUCCESS : Successfully initialized
 *                BPLANE_STATUS_FAILED  : Failed to initialize
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS
ubmBplaneInitializeDrives(
    PTR_BPLANE_CONNECTOR PtrConnector)
{
    PTR_GEN_LIST_NODE      ptrManagedDfcListNode;
    PTR_UBM_MANAGED_HFC    ptrManagedHfc;
    PTR_UBM_MANAGED_DFC    ptrManagedDfc;
    BPLANE_STATUS          status;
    U8                     pcieReset;
    UBM_HFC_CHANGE_COUNT   hfcChangeCount;
    BOOL                   isChangeDetectSignalLow;
    UBM_DFC_SCD            dfcStatus;

    if( PtrConnector->State != BPLANE_STATE_PROBE_DONE )
    {
       return BPLANE_STATUS_FAILED;
    }

    /* Get the HFC element */
    ptrManagedHfc = PtrConnector->PtrManagedHfc;

    if( ptrManagedHfc == NULL )
    {
        return BPLANE_STATUS_FAILED;
    }

    // Initialize the mask to 0 until the drives behind the connector are probed
    PtrConnector->DrivePresenseMask = 0;

    /* Get the DFC element */
    ptrManagedDfcListNode = haliGenListGetNext( &ptrManagedHfc->MangedDfcList );

    while ( haliGenListIsAfterLastNode( &ptrManagedHfc->MangedDfcList,
                                        ptrManagedDfcListNode
                                      ) != TRUE )
    {
        ptrManagedDfc = haliGenListGetEntry( ptrManagedDfcListNode, UBM_MANAGED_DFC, ListNode );

        if ( ubmGetDfcStatus(
                 PtrConnector,
                 ptrManagedDfc,
                 &dfcStatus
                 ) != BPLANE_STATUS_SUCCESS )
        {
            ErrorPrintf((
                "ERROR: PSL-%02d DFC-%02d: Unable to read DFC Status & Control Descriptor\r\n",
                PtrConnector->StartLane + ptrManagedDfc->StartLane,
                ptrManagedDfc->DfcDescriptorIndex
                ));
            /* ERROR: PSL-%02d DFC-%02d: Unable to read DFC Status & Control Descriptor */
            BPL_TRACE2_MACRO(
                HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_UBM_SCS_FAILURE,
                BPL_TRACE_MASK_ENUMERATION,
                PtrConnector->StartLane + ptrManagedDfc->StartLane,
                ptrManagedDfc->DfcDescriptorIndex
                );

            /* Get the next DFC list node */
            ptrManagedDfcListNode = haliGenListGetNext( ptrManagedDfcListNode );

            continue;

        }
        pcieReset                         = dfcStatus.u.Fields.Byte0.PCIeReset;
        ptrManagedDfc->DfcChangeCount     = dfcStatus.u.Fields.DfcChangeCount;
        ptrManagedDfc->DriveTypeInstalled = (BPLANE_DRIVES_TYPE)dfcStatus.u.Fields.Byte0.DriveTypeInstalled;

        InfoPrintf((
            "DFC-%02d: PCIeRST %d (Capable %d) DfcChangeCount %Xh DriveTypeInstsalled %d\n",
            PtrConnector->StartLane + ptrManagedDfc->StartLane,
            pcieReset,
            ptrManagedHfc->Capability.PcieResetControl,
            ptrManagedDfc->DfcChangeCount,
            ptrManagedDfc->DriveTypeInstalled
            ));


        if( ((ptrManagedDfc->DriveTypeInstalled == BPLANE_DRIVE_TYPE_SFF_TA_1001_PCIE)  ||
             (ptrManagedDfc->DriveTypeInstalled == BPLANE_DRIVE_TYPE_QUAD_PCIE)) &&
             (ptrManagedHfc->Capability.PcieResetControl == TRUE)
          )
        {

            // Enable RefClock for the connector
            // SRIS/SRNS capable backplanes does not require RefClk and this
            // is indicated by ClockRouting field set to 0 in the Capability
            if ((PtrConnector->DrivePresenseMask == 0) &&
                (ptrManagedHfc->Capability.ClockRouting == TRUE))
            {
                //Make sure the XML config hasn't overridden RefClk to be always OFF
                if (((PtrConnector->Flags & BPLANE_CONNECTOR_FLAG_REFCLK_OVERRIDE) == 0) ||
                    (PtrConnector->Flags & BPLANE_CONNECTOR_FLAG_REFCLK_ALWAYS_ON))
                {
                    bplaneRefClockControl(PtrConnector, TRUE);
                }
            }

            // Update drive presence mask in the HFC connector
            PtrConnector->DrivePresenseMask |= (1 << ptrManagedDfc->StartLane);

            status = ubmDeassertPcieReset( PtrConnector, 0 );
            if(status != BPLANE_STATUS_SUCCESS )
            {
                ErrorPrintf((
                    "ERROR: P%02d DFC-%02d: Drive Reset Failed (PCIe Reset: %d) status %d\n",
                    PtrConnector->StartLane + ptrManagedDfc->StartLane,
                    ptrManagedDfc->DfcDescriptorIndex,
                    pcieReset,
                    status
                    ));
                /* ERROR: P%02d DFC-%02d: Drive Reset Failed (PCIe Reset: %d) */
                BPL_TRACE4_MACRO(
                    HALI_TRACE_SEVERITY_ERROR,
                    BPL_TRACE_STR_UBM_INTR_DFC_RST_FAILURE,
                    BPL_TRACE_MASK_ENUMERATION,
                    PtrConnector->StartLane + ptrManagedDfc->StartLane,
                    ptrManagedDfc->DfcDescriptorIndex,
                    pcieReset,
                    status
                    );

                /* Get the next DFC list node */
                ptrManagedDfcListNode = haliGenListGetNext( ptrManagedDfcListNode );

                continue;
            }
        }

        /* Turn off LED indicators on the slot.  This is done only during boot-up time.
         * The host is responsible for managing the state afterwards
         */
        ubmUpdateCacheLedState(
            PtrConnector,
            PtrConnector->StartLane + ptrManagedDfc->StartLane,
            BPLANE_LED_STATE_OFF,
            BPLANE_LED_SOURCE_INTERNAL
            );
        ubmWriteCacheLedState(
            PtrConnector,
            PtrConnector->StartLane + ptrManagedDfc->StartLane,
            BPLANE_LED_SOURCE_INTERNAL
            );

        /* Get the next DFC list node */
        ptrManagedDfcListNode = haliGenListGetNext( ptrManagedDfcListNode );
    }

    /* Configure controller for default functionality */
    ubmConfigureControllerWithDefaultFeatures( PtrConnector );

    /* Read UBM Controller Change Count */
    status = ubmReadHfcChangeCount( PtrConnector, &hfcChangeCount );
    if ( status != BPLANE_STATUS_SUCCESS )
    {
        return BPLANE_STATUS_FAILED;
    }

    PtrConnector->HfcChangeCount = hfcChangeCount.Count;

    /* Write back the Change Count field.
     * If the value matches the current field in the UBM Controller
     * then it will acknowledge the write by pulling the CHANGE_DETECT# to HIGH.
     */
    status = ubmWriteHfcChangeCount( PtrConnector, &hfcChangeCount );

    if (PtrConnector->InterruptMode == BPLANE_INTERRUPT_MODE_CHANGE_DETECT)
    {
        /* CHANGE_DETECT# signal should be HIGH when the Change Count is successfully
         * acknowledged by UBM controller
         */
        isChangeDetectSignalLow = ubmIsPRSNTSidebandSignalLow( PtrConnector );

        if ( ( status != BPLANE_STATUS_SUCCESS ) || isChangeDetectSignalLow )
        {
            ErrorPrintf((
                "ERROR: CON-%s Change Count Acknowledgement failed. CHANGE_DETECT# %s Status %d\n",
                PtrConnector->PtrConnectorName,
                isChangeDetectSignalLow ? "LOW" : "HIGH",
                status
                ));
            /* ERROR: PSL-%02d: Change Count update failed. CHANGE_DETECT# %d status %d */
            BPL_TRACE3_MACRO(
                HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_UBM_HFC_CHANGECNT_UPDATE_FAILURE,
                BPL_TRACE_MASK_ENUMERATION,
                PtrConnector->StartLane,
                !isChangeDetectSignalLow,
                status
                );
        }
    }

    /* PSL-%02d: DrivePresenseMask %02Xh */
    BPL_TRACE2_MACRO(
        HALI_TRACE_SEVERITY_INFO,
        BPL_TRACE_STR_HFC_DRIVE_PRESENCE_MASK,
        BPL_TRACE_MASK_ENUMERATION,
        PtrConnector->StartLane,
        PtrConnector->DrivePresenseMask
        );

    return BPLANE_STATUS_SUCCESS;
}

/******************************************************************************
 *
 * @Name:         ubmSetControllerDFCStatusControlDescIndex
 *
 * @Description:  This routine sets DFC status and control descriptor index.
 *
 * @param:        PtrConnector       : Pointer to physical connector
 * @param:        DfcDescriptorIndex : DFC connector index on the backplane

 * @retval:       BPLANE_STATUS_SUCCESS : Able to set the controller DFC status
 *                                        control descriptor index
 *                BPLANE_STATUS_FAILED  : Unable to set the controller DFC
 *                                        status control descriptor index
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS ubmSetControllerDFCStatusControlDescIndex( PTR_BPLANE_CONNECTOR PtrConnector,
                                                         U32 DfcDescriptorIndex )
{
    PTR_UBM_MANAGED_HFC ptrManagedHfc;
    U8                  writeData[UBM_CMD_WRITE_DFC_DESCRIPTOR_IDX_SIZE];
    U8                  writeDataSize = 0;
    BPLANE_STATUS       status;
    UBM_LAST_CMD_STATUS lastCmdStatus;
    U8                  attemptLcsCount = UBM_LCS_ATTEMPT_CNT;

    /* Get the HFC element */
    ptrManagedHfc = PtrConnector->PtrManagedHfc;

    if( ptrManagedHfc == NULL )
    {
        return BPLANE_STATUS_FAILED;
    }
    do
    {
        writeDataSize = 0;
        writeData[writeDataSize++] = UBM_CMD_DFC_STATUS_CTRL_INDEX;
        writeData[writeDataSize++] = DfcDescriptorIndex;

        status = ubmWriteToController( PtrConnector,
                                       writeData,
                                       writeDataSize
                                     );

        /* Make sure controller is responding */
        if(status != BPLANE_STATUS_SUCCESS)
        {
            return status;
        }

        /* Verify last write command was successful */
        lastCmdStatus = ubmReadLastCommandStatus (PtrConnector);
        attemptLcsCount--;
    }while(lastCmdStatus != UBM_LAST_CMD_SUCCESS && attemptLcsCount != 0);

    if(lastCmdStatus == UBM_LAST_CMD_FAILED)
    {
        return BPLANE_STATUS_FAILED;
    }

    /* Cache the last selected DFC index */
    ptrManagedHfc->SelectedDfcIndex = (U8)DfcDescriptorIndex;

    return BPLANE_STATUS_SUCCESS;
}

/******************************************************************************
 *
 * @Name:         ubmCheckDrivePresence
 *
 * @Description:  This routine detects the drives installed on UBM backplane
 *
 * @param:        PtrConnector: Pointer to physical connector
 * @param:        PtrDfcChangeCount: Pointer to DFC Change Count
 * @param:        PtrPcieReset: Pointer to retrieve current PCIe reset state
 *
 * @retval:       BPLANE_DRIVE_TYPE_SLOT_EMPTY  : If no drive installed on the
 *                                                physical lane
 *                BPLANE_DRIVE_TYPE_QUAD_PCIE   : Quad PCIe drive installed on
 *                                                the physical lane
 *                BPLANE_DRIVE_TYPE_UNSUPPORTED : This feature is not supported
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_DRIVES_TYPE ubmCheckDrivePresence( PTR_BPLANE_CONNECTOR PtrConnector,
                                          PU8 PtrDfcChangeCount,
                                          PU8 PtrPcieReset )
{
    U8                    checksumState;
    U8                    writeData[UBM_CMD_WRITE_DFC_STAT_CTRL_DESC_CODE_SIZE];
    U8                    writeDataSize = 0;
    U8                    readData[UBM_CMD_READ_DFC_STAT_CTRL_DESC_CODE_SIZE];
    U8                    readDataSize;
    BPLANE_STATUS         status;

    readDataSize = UBM_CMD_READ_DFC_STAT_CTRL_DESC_CODE_SIZE;

    writeData[writeDataSize++] = UBM_CMD_DFC_STATUS_CTRL_DESC;

    /* Read Drive Presence from the controller */
    status = ubmWriteReadFromController(
                PtrConnector,
                writeData,
                writeDataSize,
                readData,
                readDataSize );

    /* Make sure controller is responding */
    if(status == BPLANE_STATUS_FAILED)
    {
        ErrorPrintf((
            "ERROR: CON-%s DFC-%02d (%s): Unable to read DFC S&C Descriptor\n",
            PtrConnector->PtrConnectorName,
            ((PTR_UBM_MANAGED_HFC)PtrConnector->PtrManagedHfc)->SelectedDfcIndex,
            __func__
            ));
        /* ERROR: PSL-%02d DFC-%02d: Unable to read DFC S&C Descriptor Index. status %d */
        BPL_TRACE3_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_ERR_UBM_CTLR_RD_DFC_DESC_IDX_FAILED,
            BPL_TRACE_MASK_HOTPLUG,
            PtrConnector->StartLane,
            ((PTR_UBM_MANAGED_HFC)PtrConnector->PtrManagedHfc)->SelectedDfcIndex,
            status
            );

        return BPLANE_DRIVE_TYPE_UNSUPPORTED;
    }

    /* Verify checksum for read data is valid */
    checksumState = ubmVerifyControllerChecksum (readData, readDataSize);

    if(checksumState != UBM_CHECKSUM_VALID)
    {
        ErrorPrintf((
            "ERROR: CON-%s DFC-%02d (%s): Invalid checksum while reading DFC S&C Descriptor\n",
            PtrConnector->PtrConnectorName,
            ((PTR_UBM_MANAGED_HFC)PtrConnector->PtrManagedHfc)->SelectedDfcIndex,
            __func__
            ));

        return BPLANE_DRIVE_TYPE_UNSUPPORTED;
    }

    *PtrPcieReset       = UBM_EXTRACT_DFC_PCIE_RST(readData);
    *PtrDfcChangeCount  = UBM_EXTRACT_DFC_CHANGE_COUNT(readData);

    return (BPLANE_DRIVES_TYPE) UBM_DRIVE_TYPE_INSTALLED(readData[0]);
}

/******************************************************************************
 *
 * @Name:         ubmDeassertPcieReset
 *
 * @Description:  This routine resets the PCIE for the given slot number on
 *                the backplane
 *
 * @param         PtrConnector: Pointer to physical connector
 * @param         WaitTimeMs: Delay period in ms for RefClk stabilization
 *
 * @retval        #BPLANE_STATUS_SUCCESS : PCIe reset sequence is initiated
 * @retval        #BPLANE_STATUS_FAILED  : Unable to initiate PCIe reset
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BPLANE_STATUS
ubmDeassertPcieReset( PTR_BPLANE_CONNECTOR PtrConnector, U32 WaitTimeMs )
{
    U8                    checksumState;
    U8                    writeData[UBM_CMD_WRITE_DFC_STAT_CTRL_DESC_CODE_SIZE];
    U8                    writeDataSize = 0;
    U8                    readData[UBM_CMD_READ_DFC_STAT_CTRL_DESC_CODE_SIZE];
    U8                    readDataSize;
    BPLANE_STATUS         status;
    UBM_LAST_CMD_STATUS   lastCmdStatus;
    U8                    attemptLcsCount = UBM_LCS_ATTEMPT_CNT;

    // Wait configured delay period prior to releasing the drive from reset
    // UBM backplanes autonomously manage the PCIe reset sequence
    // RstDelayTimeMs in XML is resereved for non-UBM backplanes
    if (WaitTimeMs)
    {
        haliOsThreadSleep( TIME_MS_TO_TICKS(WaitTimeMs) );
    }


    // Deassert PERST# sideband signal
    bplanePerstControl(PtrConnector, BPLANE_PERST_DEASSERT);

    readDataSize = UBM_CMD_READ_DFC_STAT_CTRL_DESC_CODE_SIZE;

    writeData[writeDataSize++] = UBM_CMD_DFC_STATUS_CTRL_DESC;

    /* Read Drive Presence from the controller */
    status = ubmWriteReadFromController (PtrConnector,
                                         writeData,
                                         writeDataSize,
                                         readData,
                                         readDataSize
                                         );

    /* Make sure controller is responding */
    if(status == BPLANE_STATUS_FAILED)
    {
        ErrorPrintf((
            "ERROR: CON-%s DFC-%02d (%s): Unable to read DFC S&C Descriptor\n",
            PtrConnector->PtrConnectorName,
            ((PTR_UBM_MANAGED_HFC)PtrConnector->PtrManagedHfc)->SelectedDfcIndex,
            __func__
            ));
        /* ERROR: PSL-%02d DFC-%02d: Unable to read DFC S&C Descriptor Index. status %d */
        BPL_TRACE3_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_ERR_UBM_CTLR_RD_DFC_DESC_IDX_FAILED,
            BPL_TRACE_MASK_HOTPLUG,
            PtrConnector->StartLane,
            ((PTR_UBM_MANAGED_HFC)PtrConnector->PtrManagedHfc)->SelectedDfcIndex,
            status
            );

        return BPLANE_DRIVE_TYPE_UNSUPPORTED;
    }

    /* Verify checksum for read data is valid */
    checksumState = ubmVerifyControllerChecksum (readData, readDataSize);

    if(checksumState != UBM_CHECKSUM_VALID)
    {
        ErrorPrintf((
            "ERROR: CON-%s DFC-%02d (%s): Invalid checksum while reading DFC S&C Descriptor\n",
            PtrConnector->PtrConnectorName,
            ((PTR_UBM_MANAGED_HFC)PtrConnector->PtrManagedHfc)->SelectedDfcIndex,
            __func__
            ));

        return BPLANE_STATUS_FAILED;
    }

    readData[0] &= ~PCIE_RESET_RESERVED;
    readData[0] |= PCIE_RESET_INITIATE;
    do
    {
        writeDataSize = 0;
        writeData[writeDataSize++]  = UBM_CMD_DFC_STATUS_CTRL_DESC;

        /* copying DFC descriptor except checksum */
        haliMemcpy( &writeData[1], &readData[0], UBM_CMD_READ_DFC_STAT_CTRL_DESC_CODE_SIZE - 1 );

        writeDataSize += UBM_CMD_READ_DFC_STAT_CTRL_DESC_CODE_SIZE - 1;
        status = ubmWriteToController( PtrConnector,
                                       writeData,
                                       writeDataSize
                                     );

        /* Make sure controller is responding */
        if(status != BPLANE_STATUS_SUCCESS)
        {
            ErrorPrintf((
                "ERROR: CON-%s DFC-%02d (%s): Unable to write DFC S&C Descriptor\n",
                PtrConnector->PtrConnectorName,
                ((PTR_UBM_MANAGED_HFC)PtrConnector->PtrManagedHfc)->SelectedDfcIndex,
                __func__
                ));
            /* ERROR: PSL-%02d DFC-%02d: Unable to write DFC S&C Descriptor Index. status %d */
            BPL_TRACE3_MACRO(
                HALI_TRACE_SEVERITY_DEBUG,
                BPL_TRACE_STR_ERR_UBM_CTLR_WR_DFC_DESC_IDX_FAILED,
                BPL_TRACE_MASK_HOTPLUG,
                PtrConnector->StartLane,
                ((PTR_UBM_MANAGED_HFC)PtrConnector->PtrManagedHfc)->SelectedDfcIndex,
                status
                );

            return status;
        }

        /* Verify last write command was successful */
        lastCmdStatus = ubmReadLastCommandStatus( PtrConnector );
        attemptLcsCount--;
    }while (lastCmdStatus != UBM_LAST_CMD_SUCCESS && attemptLcsCount != 0);


    if(lastCmdStatus == UBM_LAST_CMD_FAILED)
    {
        ErrorPrintf((
                "ERROR: CON-%s DFC-%02d (%s): LCS failed when writing DFC S&C Descriptor\n",
                PtrConnector->PtrConnectorName,
                ((PTR_UBM_MANAGED_HFC)PtrConnector->PtrManagedHfc)->SelectedDfcIndex,
                __func__
                ));
        /* ERROR: PSL-%02d DFC-%02d: LCS failed when writing DFC S&C Descriptor. status %d */
        BPL_TRACE3_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_ERR_UBM_CTLR_WR_DFC_DESC_IDX_FAILED,
            BPL_TRACE_MASK_HOTPLUG,
            PtrConnector->StartLane,
            ((PTR_UBM_MANAGED_HFC)PtrConnector->PtrManagedHfc)->SelectedDfcIndex,
            lastCmdStatus
            );

        return BPLANE_STATUS_FAILED;
    }

    return BPLANE_STATUS_SUCCESS;
}

/******************************************************************************
 *
 * @Name          ubmIsPRSNTSidebandSignalLow
 *
 * @Description:  This routine checks the whether #PRSNT sideband signal is
 *                active
 *
 * @param:        PtrConnector: Pointer to physical connector
 *
 * @retval:       #TRUE:  Signal is LOW,  Host needs to handle it
 *                #FALSE: Signal is HIGH, no need of any action
 *
 * @note:         Function has multiple returns
 *
 *****************************************************************************/
BOOL ubmIsPRSNTSidebandSignalLow( PTR_BPLANE_CONNECTOR PtrConnector )
{
    BOOL                                signalValue;
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT  ptrSidebandSignalElement;
    HALI_GPIO_PIN                       gpioPin;

    /* Get the valid side band signal element structure for communication with the controller */
    ptrSidebandSignalElement = bplaneGetSidebandElementByType( &PtrConnector->SideBandSignalsList,
                                                               BPLANE_SIDE_BAND_SIGNAL_PRSNT );

    /*
     * In the MFG XML, if PRSNT# side band signal is not present or valid GPIO pin
     * is not configured, fault the FW as the configuration is invalid for UBM
     * backplane
     */
    if ( ptrSidebandSignalElement == NULL )
    {
        fwFault( FAULT_CFG_UBM_BKPLANE_NO_PRSNT_SIGNAL );
    }
    gpioPin = (HALI_GPIO_PIN)ptrSidebandSignalElement->GPIOPinPos;

    if ( !IS_VALID_GPIO_PIN( gpioPin ) )
    {
        fwFault( FAULT_CFG_UBM_BKPLANE_INVALID_GPIO_PIN );
    }

    signalValue = (BOOL)haliGpioGetDataIn( gpioPin );

    return !signalValue;
}

/*******************************************************************************
 *
 * @Name:         ubmReadHfcChangeCount
 *
 * @Description:  This routine reads the change count register on the UBM
 *                backplane HFC connector
 *
 * @param         PtrConnector:  Pointer to physical connector
 * @param         PtrChangeCount: Pointer to Change Count Read Data to return
 *
 * @retval        #BPLANE_STATUS_SUCCESS : Successfully read HFC change count
 * @retval        #BPLANE_STATUS_FAILED  : HFC change count read failed
 * @retval        #BPLANE_STATUS_NULL_PARAM: Invalid Parameter
 *
 * @note:         Function has multiple returns
 *
 ******************************************************************************/
BPLANE_STATUS ubmReadHfcChangeCount( PTR_BPLANE_CONNECTOR PtrConnector,
                                     PTR_UBM_HFC_CHANGE_COUNT PtrChangeCount )
{
    U8                    checksumState;
    U8                    readData[UBM_CMD_READ_CHANGE_COUNT_SIZE];
    U8                    readDataSize;
    U8                    writeData[UBM_CMD_WRITE_CHANGE_COUNT_SIZE];
    U8                    writeDataSize = 0;
    BPLANE_STATUS         status;

    if (PtrChangeCount == NULL)
    {
        return BPLANE_STATUS_NULL_PARAM;
    }

    writeData[writeDataSize++] = UBM_CMD_CHANGE_COUNT_INFO;

    readDataSize = UBM_CMD_READ_CHANGE_COUNT_SIZE;

    /* Read Change Count from the controller */
    status = ubmWriteReadFromController( PtrConnector,
                                         writeData,
                                         writeDataSize,
                                         readData,
                                         readDataSize
                                        );

    /* Make sure controller is responding */
    if(status == BPLANE_STATUS_FAILED)
    {
        ErrorPrintf((
            "ERROR: CON-%s (%s): Read Change Count cmd failed\n",
            PtrConnector->PtrConnectorName,
            __func__
            ));
        /* ERROR: PSL-%02d: Read Change Count cmd failed */
        BPL_TRACE1_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_ERR_UBM_CHNG_COUNT_RD_FAILED,
            BPL_TRACE_MASK_ENUMERATION,
            PtrConnector->StartLane
            );

        return BPLANE_STATUS_FAILED;
    }

    /* Verify checksum for read data is valid */
    checksumState = ubmVerifyControllerChecksum( readData, readDataSize );

    if(checksumState == UBM_CHECKSUM_VALID)
    {
        *PtrChangeCount = *(PTR_UBM_HFC_CHANGE_COUNT)readData;
    }
    else
    {
        ErrorPrintf((
            "ERROR: CON-%s (%s): Invalid checksum while reading Change Count\n",
            PtrConnector->PtrConnectorName,
            __func__
            ));
        return BPLANE_STATUS_FAILED;
    }

    return BPLANE_STATUS_SUCCESS;
}

/*******************************************************************************
 *
 * @Name:         ubmWriteHfcChangeCount
 *
 * @Description:  This routine writes the change count register on the UBM
 *                backplane HFC connector
 *
 * @param         PtrConnector:  Pointer to physical connector
 * @param         PtrChangeCount: Pointer to Change Count Data to be written
 *
 * @retval        #BPLANE_STATUS_SUCCESS : Successfully wrote HFC change count
 * @retval        #BPLANE_STATUS_FAILED  : HFC change count write failed
 * @retval        #BPLANE_STATUS_NULL_PARAM: Invalid Parameter
 * @retval        #BPLANE_STATUS_MORE_WORK: Written Change Count does not match
 *                current value in the backplane HFC
 *
 * @note:         Function has multiple returns
 *
 ******************************************************************************/
BPLANE_STATUS ubmWriteHfcChangeCount( PTR_BPLANE_CONNECTOR PtrConnector,
                                      PTR_UBM_HFC_CHANGE_COUNT PtrChangeCount )
{
    UBM_HFC_CHANGE_COUNT  hfcChangeCount;
    U8                    writeData[UBM_CMD_WRITE_CHANGE_COUNT_SIZE];
    U8                    writeDataSize = 0;
    BPLANE_STATUS         status;
    UBM_LAST_CMD_STATUS   lastCmdStatus;
    U8                    attemptLcsCount = UBM_LCS_ATTEMPT_CNT;

    if (PtrChangeCount == NULL)
    {
        return BPLANE_STATUS_NULL_PARAM;
    }

    do
    {
        writeDataSize = 0;
        writeData[writeDataSize++]   = UBM_CMD_CHANGE_COUNT_INFO;
        writeData[writeDataSize++]   = PtrChangeCount->Count;
        writeData[writeDataSize++]   = PtrChangeCount->Source;

        status = ubmWriteToController( PtrConnector,
                                       writeData,
                                       writeDataSize
                                     );

        /* Make sure controller is responding */
        if(status != BPLANE_STATUS_SUCCESS)
        {
            ErrorPrintf((
                "ERROR: CON-%s (%s): Write Change Count cmd failed\n",
                PtrConnector->PtrConnectorName,
                __func__
                ));
            /* ERROR: PSL-%02d: Write Change Count cmd failed */
            BPL_TRACE1_MACRO(
                HALI_TRACE_SEVERITY_DEBUG,
                BPL_TRACE_STR_ERR_UBM_CHNG_COUNT_WR_FAILED,
                BPL_TRACE_MASK_ENUMERATION,
                PtrConnector->StartLane
                );

            return status;
        }

        /* Verify last write command was successful */
        lastCmdStatus = ubmReadLastCommandStatus( PtrConnector );
        attemptLcsCount--;
    }while (lastCmdStatus != UBM_LAST_CMD_SUCCESS && attemptLcsCount != 0);

    if ( lastCmdStatus == UBM_LAST_CMD_CHANGE_COUNT_MISMATCH )
    {
        /* Read new Change Count */
        status = ubmReadHfcChangeCount( PtrConnector, &hfcChangeCount );
        if ( status == BPLANE_STATUS_SUCCESS )
        {
            BPL_TRACE4_MACRO(
                HALI_TRACE_SEVERITY_WARNING,
                BPL_TRACE_STR_UBM_HFC_CC_MISMATCH,
                BPL_TRACE_MASK_GENERAL,
                PtrConnector->StartLane,
                PtrChangeCount->Count,
                hfcChangeCount.Count,
                hfcChangeCount.Source
                );
        }

        WarningPrintf((
            "BPL: CON-%s: CC(Prev) %02Xh != CC(New) %02Xh. New ChangeSource %02Xh\n",
            PtrConnector->PtrConnectorName,
            PtrChangeCount->Count,
            hfcChangeCount.Count,
            hfcChangeCount.Source
            ));

        return BPLANE_STATUS_MORE_WORK;
    }

    if ( lastCmdStatus != UBM_LAST_CMD_SUCCESS )
    {
        ErrorPrintf((
            "CON-%s: Write HFC Change Count failed. status %d\r\n",
            PtrConnector->PtrConnectorName,
            lastCmdStatus
            ));
        /* ERROR: PSL-%02d: Write HFC Change Count failed. status %d */
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_ERR_UBM_CTLR_HFC_WR_FAILED,
            BPL_TRACE_MASK_GENERAL,
            PtrConnector->StartLane,
            lastCmdStatus
            );

        return BPLANE_STATUS_FAILED;
    }

    return BPLANE_STATUS_SUCCESS;
}

/*******************************************************************************
 *
 * @Name:         ubmHandleDriveStatusChange
 *
 * @Description:  This routine handle the hotplug events for ubm backplane drive
 *                changes
 *
 * @param:        PtrConnector: Pointer to physical connector
 *
 * @retval:       BPLANE_STATUS_SUCCESS : Able to deassert drive if present and
 *                                        update the presence status of drive after
 *                                        hot-plug event
 *                BPLANE_STATUS_FAILED :  Unable to deassert drive if present and
 *                                        update the presence status of drive after
 *                                        hot-plug event
 *
 * @note:         Function has multiple returns
 *
 ******************************************************************************/
BPLANE_STATUS ubmHandleDriveStatusChange( void * PtrConnector )
{
    U8                    connectorStartLane;
    U8                    ubmState;
    U8                    ubmFeature;
    BPLANE_STATUS         status;
    PTR_UBM_MANAGED_HFC   ptrManagedHfc;
    PTR_BPLANE_CONNECTOR  ptrConnector;
    PTR_UBM_MANAGED_DFC   ptrManagedDfc = NULL;
    BPLANE_DRIVES_TYPE    driveTypeInstalled;
    U8                    prevDfcChangeCount;
    U8                    pcieReset;
    UBM_HFC_CHANGE_COUNT  hfcChangeCount;
    BOOL                  isChangeDetectSignalLow;
    BOOL                  isUbmFullChipResetDetected = FALSE;

    ptrConnector = (PTR_BPLANE_CONNECTOR)PtrConnector;

    ptrManagedHfc = ptrConnector->PtrManagedHfc;

    connectorStartLane = ptrConnector->StartLane;

    /* Read UBM Controller Change Count */
    status = ubmReadHfcChangeCount( ptrConnector, &hfcChangeCount );
    if ( status != BPLANE_STATUS_SUCCESS )
    {
        ErrorPrintf((
            "HPLG: <ERROR> PSL-%02d: Unable to read HFC Change Count. Status %d\n",
            connectorStartLane,
            status
            ));
        /* HPLG: <ERROR> PSL-%02d: Unable to read HFC Change Count. status %d */
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_ERR_UBM_HFC_CHNG_COUNT_RD_FAILED,
            BPL_TRACE_MASK_HOTPLUG,
            connectorStartLane,
            status
            );

        return BPLANE_STATUS_FAILED;
    }

    /* check to see if any events are available to process. */
    if ( ptrConnector->HfcChangeCount == hfcChangeCount.Count )
    {
        /* No change in HFC Change Count. This could happen
         * when hot-plug events are being polled for instead of
         * using interrupt mechanism offered by CHANGE_DETECT#
         * mode.
         */
        return BPLANE_STATUS_SUCCESS;
    }

    if ( ptrConnector->HfcChangeCount >  hfcChangeCount.Count)
    {
        /* Check if this is UBM full chip reset or valid wrap around in change count
         * If a user reboot one of the servers in dual port topology, the UBM backplane
         * will go under full PSOC reset and the other server that is alive,will have to
         * detect and handle the UBM full chip reset.
         */
        ubmFeature = ubmReadFeature(ptrConnector);
        ubmState= (U8)ubmReadControllerState(ptrConnector);

        if (ubmFeature != UBM_FEATURE_DEFAULT)
        {
            /* Ubm feature is reset to default values because of UBM full chip reset */
            while (ubmState != UBM_CONTROLLER_STATE_READY)
            {
                /* Wait till controller become ready from ubm full chip reset */
                ubmState= (U8)ubmReadControllerState(ptrConnector);
                haliDelayUSec(100);
            }
            ubmConfigureControllerWithDefaultFeatures(ptrConnector);
            haliDelayUSec(100);

            ubmFeature = ubmReadFeature(ptrConnector);
            ubmState= (U8)ubmReadControllerState(ptrConnector);

            /* Read the new change count info and move on */
            (void)ubmReadHfcChangeCount( ptrConnector, &hfcChangeCount );

            /* After the UBM full chip reset occured, UBM-specific values such as change count,
             * drive type installed, etc, will reset to default values rendering corresponding
             * FW stored values invalid. So FW use the below local flag to decide whether to release
             * the PERST signal, if a drive is installed.
             */
            isUbmFullChipResetDetected = TRUE;
        }
    }

    BPL_TRACE4_MACRO(
        HALI_TRACE_SEVERITY_DEBUG,
        BPL_TRACE_STR_UBM_INTR_CONNECTOR,
        BPL_TRACE_MASK_HOTPLUG,
        ptrConnector->StartLane,
        hfcChangeCount.Source,
        ptrConnector->HfcChangeCount,
        hfcChangeCount.Count
        );

    ptrConnector->HfcChangeCount = hfcChangeCount.Count;

    while( connectorStartLane < ( ptrConnector->StartLane + ptrConnector->ConnectorWidth ) )
    {
        /* Get the DFC connector element for this HFC connector*/
        ptrManagedDfc = ubmBackplaneGetDfcConnector( ptrConnector, connectorStartLane );

        if( ptrManagedDfc == NULL )
        {
            connectorStartLane += 1;
            continue;
        }

        DebugPrintf((
            "HPLG: \tP%02d DFC-%02d LinkWidth %02d\n",
            ptrConnector->StartLane + ptrManagedDfc->StartLane,
            ptrManagedDfc->DfcDescriptorIndex,
            ptrManagedDfc->LinkWidth
            ));
        BPL_TRACE3_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_UBM_INTR_DFC,
            BPL_TRACE_MASK_HOTPLUG,
            ptrConnector->StartLane + ptrManagedDfc->StartLane,
            ptrManagedDfc->DfcDescriptorIndex,
            ptrManagedDfc->LinkWidth
            );

        /* Set DFC status and control descriptor index */
        status = ubmSetControllerDFCStatusControlDescIndex( ptrConnector,
                                                            ptrManagedDfc->DfcDescriptorIndex );
        if(status != BPLANE_STATUS_SUCCESS )
        {
            ErrorPrintf((
                "ERROR: CON-%s DFC-%02d (%s): Unable to set DFC S&C Descriptor Index\n",
                ptrConnector->PtrConnectorName,
                ptrManagedDfc->DfcDescriptorIndex,
                __func__
                ));
            /* ERROR: PSL-%02d DFC-%02d: Unable to set DFC S&C Descriptor Index. status %d */
            BPL_TRACE3_MACRO(
                HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_ERR_UBM_CTLR_SET_DFC_DESC_IDX_FAILED,
                BPL_TRACE_MASK_HOTPLUG,
                ptrConnector->StartLane,
                ptrManagedDfc->DfcDescriptorIndex,
                status
                );

            return BPLANE_STATUS_FAILED;
        }

        /* Previous drive presence state */
        driveTypeInstalled = ptrManagedDfc->DriveTypeInstalled;
        prevDfcChangeCount = ptrManagedDfc->DfcChangeCount;

        /* check and update the current drive presence state in DFC element */
        ptrManagedDfc->DriveTypeInstalled = ubmCheckDrivePresence( ptrConnector,
                                                &ptrManagedDfc->DfcChangeCount,
                                                &pcieReset );

        DebugPrintf((
            "HPLG: \tDFC-%02d DriveTypeInstalled %2Xh -> %2Xh\n",
            ptrManagedDfc->DfcDescriptorIndex,
            driveTypeInstalled,
            ptrManagedDfc->DriveTypeInstalled
            ));
        BPL_TRACE3_MACRO(
            HALI_TRACE_SEVERITY_DEBUG,
            BPL_TRACE_STR_UBM_INTR_DFC_DRIVETYPE_CHG,
            BPL_TRACE_MASK_HOTPLUG,
            ptrManagedDfc->DfcDescriptorIndex,
            driveTypeInstalled,
            ptrManagedDfc->DriveTypeInstalled
            );

        if (ptrManagedHfc->Capability.DfcChangeCount)
        {
            // UBM controller supports Change Count per DFC
            DebugPrintf((
                "HPLG: \tDFC-%02d ChangeCount        %2Xh -> %2Xh\n",
                ptrManagedDfc->DfcDescriptorIndex,
                prevDfcChangeCount,
                ptrManagedDfc->DfcChangeCount
                ));
            BPL_TRACE3_MACRO(
                HALI_TRACE_SEVERITY_DEBUG,
                BPL_TRACE_STR_UBM_INTR_DFC_CHANGECNT_CHG,
                BPL_TRACE_MASK_HOTPLUG,
                ptrManagedDfc->DfcDescriptorIndex,
                prevDfcChangeCount,
                ptrManagedDfc->DfcChangeCount
                );
        }

        /* If drive is present and there is a transition (unplug -> plug) detected,
         * initiate UBM reset sequence on the drive.  Note that a transition includes:
         * a) a change in drive type installed previous and current; b) if DFC Change
         * Count Capability is supported by the UBM target, a change in DFC change count
         * previous and current; c) if PERST signal is held asserted LOW; d) if UBM full
         * chip reset is detected.
         */
        if( ((ptrManagedDfc->DriveTypeInstalled == BPLANE_DRIVE_TYPE_SFF_TA_1001_PCIE) ||
             (ptrManagedDfc->DriveTypeInstalled == BPLANE_DRIVE_TYPE_QUAD_PCIE)) &&
            ((driveTypeInstalled !=  ptrManagedDfc->DriveTypeInstalled) ||
             ((ptrManagedHfc->Capability.DfcChangeCount) &&
              (prevDfcChangeCount != ptrManagedDfc->DfcChangeCount)) ||
             ((pcieReset << UBM_PCIE_RESET_SHIFT) == PCIE_RESET_PERST_SIGNAL_ASSERTED) ||
             (isUbmFullChipResetDetected == TRUE)) &&
            (ptrManagedHfc->Capability.PcieResetControl == TRUE)
          )
        {
            /* update hot-plug statistics */
            ptrManagedDfc->Statistics.HotAddCounter++;

            // Enable RefClock for the connector for the newly inserted drive
            // Necessary only for the first drive that gets hot-inserted
            // behind this connector
            if ((ptrConnector->DrivePresenseMask == 0) &&
                (ptrManagedHfc->Capability.ClockRouting == TRUE))
            {
                //Make sure the XML config hasn't overridden RefClk
                if (((ptrConnector->Flags & BPLANE_CONNECTOR_FLAG_REFCLK_OVERRIDE) == 0))
                {
                    bplaneRefClockControl(ptrConnector, TRUE);
                }
            }

            // Update drive presence mask in the HFC connector
            ptrConnector->DrivePresenseMask |= (1 << (connectorStartLane - ptrConnector->StartLane));

            status = ubmDeassertPcieReset( ptrConnector, 0 );
            if(status != BPLANE_STATUS_SUCCESS )
            {
                ErrorPrintf((
                    "ERROR:\tP%02d DFC-%02d Reset Failed. status %d\n",
                    ptrConnector->StartLane + ptrManagedDfc->StartLane,
                    ptrManagedDfc->DfcDescriptorIndex,
                    status
                    ));
                BPL_TRACE2_MACRO(
                    HALI_TRACE_SEVERITY_ERROR,
                    BPL_TRACE_STR_UBM_INTR_DFC_RST_FAILURE,
                    BPL_TRACE_MASK_HOTPLUG,
                    ptrConnector->StartLane + ptrManagedDfc->StartLane,
                    ptrManagedDfc->DfcDescriptorIndex
                    );

                /* Continue processing other DFCs behind this connector */
            }
            else
            {
                InfoPrintf((
                    "HPLG: Add\tP%02d DFC-%02d. CC %02Xh->%02Xh\n",
                    ptrConnector->StartLane + ptrManagedDfc->StartLane,
                    ptrManagedDfc->DfcDescriptorIndex,
                    prevDfcChangeCount,
                    ptrManagedDfc->DfcChangeCount
                    ));
                BPL_TRACE4_MACRO(
                    HALI_TRACE_SEVERITY_INFO,
                    BPL_TRACE_STR_UBM_INTR_DFC_HOT_ADD,
                    BPL_TRACE_MASK_HOTPLUG,
                    ptrConnector->StartLane + ptrManagedDfc->StartLane,
                    ptrManagedDfc->DfcDescriptorIndex,
                    prevDfcChangeCount,
                    ptrManagedDfc->DfcChangeCount
                    );
            }
        }
        else if ((ptrManagedDfc->DriveTypeInstalled == BPLANE_DRIVE_TYPE_SLOT_EMPTY) &&
                 (!(ptrManagedHfc->Capability.DfcChangeCount) ||
                   (prevDfcChangeCount != ptrManagedDfc->DfcChangeCount)))
        {
            /* update hot-plug statistics */
            ptrManagedDfc->Statistics.HotRemoveCounter++;

            // Update drive presence mask in the HFC connector
            ptrConnector->DrivePresenseMask &= ~(1 << (connectorStartLane - ptrConnector->StartLane));

            InfoPrintf((
                "HPLG: Rem\tP%02d DFC-%02d. CC %02Xh->%02Xh\n",
                ptrConnector->StartLane + ptrManagedDfc->StartLane,
                ptrManagedDfc->DfcDescriptorIndex,
                prevDfcChangeCount,
                ptrManagedDfc->DfcChangeCount
                ));
            BPL_TRACE4_MACRO(
                HALI_TRACE_SEVERITY_INFO,
                BPL_TRACE_STR_UBM_INTR_DFC_HOT_REMOVE,
                BPL_TRACE_MASK_HOTPLUG,
                ptrConnector->StartLane + ptrManagedDfc->StartLane,
                ptrManagedDfc->DfcDescriptorIndex,
                prevDfcChangeCount,
                ptrManagedDfc->DfcChangeCount
                );
        }
        else
        {
            /* "HPLG: ***\tP%02d DFC-%02d. CC %02Xh DriveTypeInstalled %2Xh\r\n" */
            BPL_TRACE4_MACRO(
                HALI_TRACE_SEVERITY_DEBUG,
                BPL_TRACE_STR_UBM_INTR_DFC_NO_CHANGE,
                BPL_TRACE_MASK_HOTPLUG,
                ptrConnector->StartLane + ptrManagedDfc->StartLane,
                ptrManagedDfc->DfcDescriptorIndex,
                ptrManagedDfc->DfcChangeCount,
                ptrManagedDfc->DriveTypeInstalled
                );
        }

        connectorStartLane += ptrManagedDfc->LinkWidth;
    }

    /* Rewrite change count on HFC to acknowledge all events */
    status = ubmWriteHfcChangeCount( ptrConnector, &hfcChangeCount );

    if (ptrConnector->DrivePresenseMask == 0)
    {
        // Deassert PERST# sideband signal
        bplanePerstControl(PtrConnector, BPLANE_PERST_ASSERT);

        // Disable RefClock on the connector after making sure that
        // the XML config hasn't overridden RefClk control
        if ((ptrConnector->Flags & BPLANE_CONNECTOR_FLAG_REFCLK_OVERRIDE) == 0)
        {
            bplaneRefClockControl(ptrConnector, FALSE);
        }
    }

    if (ptrConnector->InterruptMode == BPLANE_INTERRUPT_MODE_CHANGE_DETECT)
    {
        /*
         * CHANGE_DETECT# signal should be HIGH when the Change Count is successfully
         * acknowledged by UBM controller
         */
        isChangeDetectSignalLow = ubmIsPRSNTSidebandSignalLow( ptrConnector );

        if ( (status != BPLANE_STATUS_SUCCESS) || isChangeDetectSignalLow )
        {
            DebugPrintf((
                "HPLG: PSL-%02d Change Count update failed.  CHANGE_DETECT# %s. status %d\n",
                ptrConnector->StartLane,
                isChangeDetectSignalLow ? "LOW" : "HIGH",
                status
                ));
            BPL_TRACE3_MACRO(
                HALI_TRACE_SEVERITY_DEBUG,
                BPL_TRACE_STR_UBM_HFC_CHANGECNT_UPDATE_FAILURE,
                BPL_TRACE_MASK_HOTPLUG,
                ptrConnector->StartLane,
                !isChangeDetectSignalLow,
                status
                );
        }
    }

    return status;
}

/*******************************************************************************
 *
 * @Name:         ubmBackplaneGetDfcConnector
 *
 * @Description:  This routine handle the hotplug events for ubm backplane drive
 *                changes
 *
 * @param:        PtrConnector : Pointer to physical connector
 *                StartLane    : Starting lane of the connector
 *
 * @retval:       PTR_UBM_MANAGED_DFC : Returns DFC element node for specific
 *                                      start lane
 *                NULL                : Returns NULL if not found any DFC element
 *                                      with same StartLane
 *
 * @note:         Function has multiple returns
 *
 ******************************************************************************/
PTR_UBM_MANAGED_DFC ubmBackplaneGetDfcConnector( PTR_BPLANE_CONNECTOR PtrConnector, U8 StartLane  )
{
    PTR_UBM_MANAGED_HFC    ptrManagedHfc;
    PTR_UBM_MANAGED_DFC    ptrManagedDfc;
    PTR_GEN_LIST_NODE      ptrManagedDfcListNode;

    ptrManagedHfc = PtrConnector->PtrManagedHfc;

    if( ptrManagedHfc == NULL )
    {
        return NULL;
    }

    /* Get the DFC element */
    ptrManagedDfcListNode = haliGenListGetNext(&ptrManagedHfc->MangedDfcList);

    while ( !haliGenListIsAfterLastNode( &ptrManagedHfc->MangedDfcList, ptrManagedDfcListNode ) )
    {
        ptrManagedDfc = haliGenListGetEntry( ptrManagedDfcListNode, UBM_MANAGED_DFC, ListNode );

        if ( (PtrConnector->StartLane + ptrManagedDfc->StartLane) == StartLane )
        {
            return ptrManagedDfc;
        }

        /* Get the next DFC list node */
        ptrManagedDfcListNode = haliGenListGetNext( ptrManagedDfcListNode );
    }

    return NULL;
}

/*******************************************************************************
 *
 * @Name:         ubmUpdateCacheLedState
 *
 * @Description:  This routine handle to update the LED state cache
 *
 * @param PtrConnector      : Pointer to physical connector
 * @param StartLane         : Starting lane of the connector
 * @param LedStateToUpdate  : Led state value to update in LED state cache
 * @param Source            : Host I/F that triggered the LED update
 *
 * @retval #BPLANE_STATUS_SUCCESS : LED state is updated
 * @retval #BPLANE_STATUS_FAILED :  LED state update operation failed
 *
 * @note:         Function has multiple returns
 *
 ******************************************************************************/
BPLANE_STATUS
ubmUpdateCacheLedState(
    void                        *PtrConnector,
    U32                         StartLane,
    UL64                        LedStateToUpdate,
    BPLANE_LED_CONTROL_SOURCE   Source
    )
{
    BPLANE_STATUS           status = BPLANE_STATUS_FAILED;
    PTR_BPLANE_CONNECTOR    ptrConnector;
    PTR_UBM_MANAGED_HFC     ptrManagedHfc;
    PTR_UBM_MANAGED_DFC     ptrManagedDfc;

    ptrConnector = (PTR_BPLANE_CONNECTOR)PtrConnector;

    ptrManagedHfc = ptrConnector->PtrManagedHfc;
    ptrManagedDfc = ubmBackplaneGetDfcConnector( ptrConnector, StartLane );

    if( ptrManagedDfc )
    {
        /* Acquire DFC led access mutex */
        if ( !HALI_OS_API_SUCCESS(haliOsMutexGet(ptrManagedDfc->LedMutex, HALI_OS_WAIT_FOREVER)) )
        {
            return BPLANE_STATUS_FAILED;
        }

        status = BPLANE_STATUS_SUCCESS;
        switch( LedStateToUpdate )
        {
            case BPLANE_LED_STATE_FAULT_ON:
            {
                ptrManagedDfc->LedInfo.RqstFault = TRUE;
                break;
            }
            case BPLANE_LED_STATE_FAULT_OFF:
            {
                ptrManagedDfc->LedInfo.RqstFault = FALSE;
                break;
            }
            case BPLANE_LED_STATE_REBUILD_ON:
            {
                ptrManagedDfc->LedInfo.RqstRebuildRemap = TRUE;
                break;
            }
            case BPLANE_LED_STATE_REBUILD_OFF:
            {
                ptrManagedDfc->LedInfo.RqstRebuildRemap = FALSE;
                break;
            }
            case BPLANE_LED_STATE_LOCATE_ON:
            {
                ptrManagedDfc->LedInfo.RqstIdent = TRUE;
                break;
            }
            case BPLANE_LED_STATE_LOCATE_OFF:
            {
                ptrManagedDfc->LedInfo.RqstIdent = FALSE;
                break;
            }
            case BPLANE_LED_STATE_DEVICE_OFF:
            {
                ptrManagedDfc->LedInfo.DeviceOff = TRUE;
                break;
            }
            case BPLANE_LED_STATE_DEVICE_ON:
            {
                ptrManagedDfc->LedInfo.DeviceOff = FALSE;
                break;
            }
            case BPLANE_LED_STATE_OK_OFF:
            {
                ptrManagedDfc->LedInfo.RqstOk = FALSE;
                break;
            }
            case BPLANE_LED_STATE_OK_ON:
            {
                ptrManagedDfc->LedInfo.RqstOk = TRUE;
                break;
            }
            case BPLANE_LED_STATE_RSVD_DEVICE_OFF:
            {
                ptrManagedDfc->LedInfo.RqstRsvdDevice = FALSE;
                break;
            }
            case BPLANE_LED_STATE_RSVD_DEVICE_ON:
            {
                ptrManagedDfc->LedInfo.RqstRsvdDevice = TRUE;
                break;
            }
            case BPLANE_LED_STATE_HOT_SPARE_OFF:
            {
                ptrManagedDfc->LedInfo.RqstHotSpare = FALSE;
                break;
            }
            case BPLANE_LED_STATE_HOT_SPARE_ON:
            {
                ptrManagedDfc->LedInfo.RqstHotSpare = TRUE;
                break;
            }
            case BPLANE_LED_STATE_CONS_CHECK_OFF:
            {
                ptrManagedDfc->LedInfo.RqstConsCheck = FALSE;
                break;
            }
            case BPLANE_LED_STATE_CONS_CHECK_ON:
            {
                ptrManagedDfc->LedInfo.RqstConsCheck = TRUE;
                break;
            }
            case BPLANE_LED_STATE_CRIT_ARRAY_OFF:
            {
                ptrManagedDfc->LedInfo.RqstInCritArray = FALSE;
                break;
            }
            case BPLANE_LED_STATE_CRIT_ARRAY_ON:
            {
                ptrManagedDfc->LedInfo.RqstInCritArray = TRUE;
                break;
            }
            case BPLANE_LED_STATE_FAILED_ARRAY_OFF:
            {
                ptrManagedDfc->LedInfo.RqstInFailedArray = FALSE;
                break;
            }
            case BPLANE_LED_STATE_FAILED_ARRAY_ON:
            {
                ptrManagedDfc->LedInfo.RqstInFailedArray = TRUE;
                break;
            }
            case BPLANE_LED_STATE_RR_ABORT_OFF:
            {
                ptrManagedDfc->LedInfo.RqstRrAbort = FALSE;
                break;
            }
            case BPLANE_LED_STATE_RR_ABORT_ON:
            {
                ptrManagedDfc->LedInfo.RqstRrAbort = TRUE;
                break;
            }
            case BPLANE_LED_STATE_ACTIVE_OFF:
            {
                ptrManagedDfc->LedInfo.RqstActive = FALSE;
                break;
            }
            case BPLANE_LED_STATE_ACTIVE_ON:
            {
                ptrManagedDfc->LedInfo.RqstActive = TRUE;
                break;
            }
            case BPLANE_LED_STATE_DNR_OFF:
            {
                ptrManagedDfc->LedInfo.DoNotRemove = FALSE;
                break;
            }
            case BPLANE_LED_STATE_DNR_ON:
            {
                ptrManagedDfc->LedInfo.DoNotRemove = TRUE;
                break;
            }
            case BPLANE_LED_STATE_MISSING_ON:
            {
                ptrManagedDfc->LedInfo.RqstMissing = TRUE;
                break;
            }
            case BPLANE_LED_STATE_MISSING_OFF:
            {
                ptrManagedDfc->LedInfo.RqstMissing = FALSE;
                break;
            }
            case BPLANE_LED_STATE_INSERT_ON:
            {
                ptrManagedDfc->LedInfo.RqstInsert = TRUE;
                break;
            }
            case BPLANE_LED_STATE_INSERT_OFF:
            {
                ptrManagedDfc->LedInfo.RqstInsert = FALSE;
                break;
            }
            case BPLANE_LED_STATE_REMOVE_ON:
            {
                ptrManagedDfc->LedInfo.RqstRemove = TRUE;
                break;
            }
            case BPLANE_LED_STATE_REMOVE_OFF:
            {
                ptrManagedDfc->LedInfo.RqstRemove = FALSE;
                break;
            }
            case BPLANE_LED_STATE_PRDFAIL_ON:
            {
                ptrManagedDfc->LedInfo.PrdFail = TRUE;
                break;
            }
            case BPLANE_LED_STATE_PRDFAIL_OFF:
            {
                ptrManagedDfc->LedInfo.PrdFail = FALSE;
                break;
            }
            case BPLANE_LED_STATE_OFF:
            {
                ptrManagedDfc->LedInfo.RqstRebuildRemap = FALSE;
                ptrManagedDfc->LedInfo.RqstIdent        = FALSE;
                ptrManagedDfc->LedInfo.RqstFault        = FALSE;
                ptrManagedDfc->LedInfo.RqstOk           = FALSE;
                ptrManagedDfc->LedInfo.RqstRsvdDevice   = FALSE;
                ptrManagedDfc->LedInfo.RqstHotSpare     = FALSE;
                ptrManagedDfc->LedInfo.RqstConsCheck    = FALSE;
                ptrManagedDfc->LedInfo.RqstInCritArray  = FALSE;
                ptrManagedDfc->LedInfo.RqstInFailedArray= FALSE;
                ptrManagedDfc->LedInfo.RqstRrAbort      = FALSE;
                ptrManagedDfc->LedInfo.RqstActive       = FALSE;
                ptrManagedDfc->LedInfo.DoNotRemove      = FALSE;
                ptrManagedDfc->LedInfo.RqstMissing      = FALSE;
                ptrManagedDfc->LedInfo.RqstInsert       = FALSE;
                ptrManagedDfc->LedInfo.RqstMissing      = FALSE;
                ptrManagedDfc->LedInfo.PrdFail          = FALSE;
                break;
            }
            default:
            {
                status = BPLANE_STATUS_UNSUPPORTED;
                break;
            }
        }

        /* Release mutex */
        haliOsMutexPut( ptrManagedDfc->LedMutex );

        DebugPrintf((
            "LED: BP-%02d DFC-%02d State %s Source %s\r\n",
            ptrManagedDfc->DfcDescriptorIndex,
            ptrManagedHfc->BpInfo.BpNumber,
            BPLANE_LED_STATE_STRING(LedStateToUpdate),
            BPLANE_LED_HOST_IF_NAME(Source)
            ));

        /* LED: BP|DFC(xxyy) %04Xh State %X_%08Xh Source %d\r\n" */
        BPL_TRACE4_MACRO(
            HALI_TRACE_SEVERITY_INFO,
            BPL_TRACE_STR_UBM_LED_OPERATION,
            BPL_TRACE_MASK_LED,
            (((ptrManagedHfc->BpInfo.BpNumber & 0xFF) << 8) |
             ptrManagedDfc->DfcDescriptorIndex),
            BPL_64_HIGH_32(LedStateToUpdate),
            BPL_64_LOW_32(LedStateToUpdate),
            Source
            );
    }

    return status;
}

/*******************************************************************************
 *
 * @Name:         ubmWriteCacheLedState
 *
 * @Description:  This routine handle to write the LED state on the backplane
 *
 * @param PtrConnector : Pointer to physical connector
 * @param StartLane    : Starting lane of the connector
 * @param Source       : Host I/F that triggered the LED update
 *
 * @retval #BPLANE_STATUS_SUCCESS : LED state is written on the backplane
 * @retval #BPLANE_STATUS_FAILED :  Failed to set the LED state
 *
 * @note:         Function has multiple returns
 *
 ******************************************************************************/
BPLANE_STATUS
ubmWriteCacheLedState(
    void                        *PtrConnector,
    U32                         StartLane,
    BPLANE_LED_CONTROL_SOURCE   Source
    )
{

    U8                    devResetRequired = FALSE;
    U8                    writeData[UBM_CMD_WRITE_DFC_STAT_CTRL_DESC_CODE_SIZE];
    U8                    writeDataSize = 0;
    BPLANE_STATUS         status;
    UBM_LAST_CMD_STATUS   lastCmdStatus;
    PTR_BPLANE_CONNECTOR  ptrConnector;
    PTR_UBM_MANAGED_HFC   ptrManagedHfc;
    PTR_UBM_MANAGED_DFC   ptrManagedDfc;
    UBM_DFC_SCD           dfcStatus;
    U8                    attemptLcsCount = UBM_LCS_ATTEMPT_CNT;

    ptrConnector  = ( PTR_BPLANE_CONNECTOR )PtrConnector;

    ptrManagedHfc = ptrConnector->PtrManagedHfc;

    ptrManagedDfc = ubmBackplaneGetDfcConnector( ptrConnector, StartLane );

    if( !ptrManagedDfc )
    {
        return BPLANE_STATUS_FAILED;
    }


    if ( ubmGetDfcStatus( ptrConnector, ptrManagedDfc, &dfcStatus ) !=
            BPLANE_STATUS_SUCCESS )
    {
        return BPLANE_STATUS_FAILED;
    }

    /* If the drive slot is powered off and the ADE data specified that it be
     * turned on then, a PCIe reset to UBM controller is necessary after
     * turning on the power
     */
    if( (dfcStatus.u.Fields.SESArrayDeviceElement[3] & UBM_SES_DEVICE_OFF_MASK) &&
        (ptrManagedDfc->LedInfo.DeviceOff == 0) )
    {
        devResetRequired = TRUE;
    }


    /*Set the control bit in the SES array element */
    ptrManagedDfc->LedInfo.Select = 1;

    /* Modify LED information in the read data */
    haliMemcpy( &(dfcStatus.u.Fields.SESArrayDeviceElement[0]), &ptrManagedDfc->LedInfo, sizeof( ptrManagedDfc->LedInfo ) );

    do
    {
        writeDataSize = 0;
        writeData[writeDataSize++]  = UBM_CMD_DFC_STATUS_CTRL_DESC;

        /* copying DFC descriptor except checksum */
        haliMemcpy( &writeData[1], &(dfcStatus.u.Bytes[0]), UBM_CMD_READ_DFC_STAT_CTRL_DESC_CODE_SIZE - 1 );

        writeDataSize += UBM_CMD_READ_DFC_STAT_CTRL_DESC_CODE_SIZE - 1;

        status = ubmWriteToController( ptrConnector,
                                       writeData,
                                       writeDataSize
                                     );

        /* Make sure controller is responding */
        if(status != BPLANE_STATUS_SUCCESS)
        {
            ErrorPrintf((
                "ERROR: CON-%s DFC-%02d (%s): Unable to write DFC S&C Descriptor\n",
                ptrConnector->PtrConnectorName,
                ptrManagedDfc->DfcDescriptorIndex,
                __func__
                ));
            /* ERROR: PSL-%02d DFC-%02d: Unable to write DFC S&C Descriptor. status %d */
            BPL_TRACE3_MACRO(
                HALI_TRACE_SEVERITY_ERROR,
                BPL_TRACE_STR_ERR_UBM_CTLR_WR_DFC_DESC_IDX_FAILED,
                BPL_TRACE_MASK_HOTPLUG,
                ptrConnector->PtrConnectorName,
                ptrManagedDfc->DfcDescriptorIndex,
                status
                );

            return status;
        }

        /* Verify last write command was successful */
        lastCmdStatus = ubmReadLastCommandStatus (ptrConnector);
        attemptLcsCount--;
    }while(lastCmdStatus != UBM_LAST_CMD_SUCCESS && attemptLcsCount != 0);

    if(lastCmdStatus == UBM_LAST_CMD_FAILED)
    {
        ErrorPrintf((
                "ERROR: CON-%s DFC-%02d (%s): LCS failed when writing DFC S&C Descriptor\n",
                ptrConnector->PtrConnectorName,
                ptrManagedDfc->DfcDescriptorIndex,
                __func__
                ));
        /* ERROR: PSL-%02d DFC-%02d: LCS failed when writing DFC S&C Descriptor. status %d */
        BPL_TRACE3_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_ERR_UBM_CTLR_LCS_DURING_WR_DFC_DESC_FAILED,
            BPL_TRACE_MASK_HOTPLUG,
            ptrConnector->PtrConnectorName,
            ptrManagedDfc->DfcDescriptorIndex,
            lastCmdStatus
            );

        return BPLANE_STATUS_FAILED;
    }

    if ( devResetRequired )
    {
        /* Initiate UBM reset sequence on the slot only if a PCIe drive is plugged-in */
        if ( ((ptrManagedDfc->DriveTypeInstalled == BPLANE_DRIVE_TYPE_SFF_TA_1001_PCIE) ||
              (ptrManagedDfc->DriveTypeInstalled == BPLANE_DRIVE_TYPE_QUAD_PCIE)) &&
             (ptrManagedHfc->Capability.PcieResetControl == TRUE)
           )
        {
            // Enable RefClock for the connector if necessary
            if ((ptrConnector->DrivePresenseMask == 0) &&
                (ptrManagedHfc->Capability.ClockRouting == TRUE))
            {
                //Make sure the XML config hasn't overridden RefClk
                if ((ptrConnector->Flags & BPLANE_CONNECTOR_FLAG_REFCLK_OVERRIDE) == 0)
                {
                    bplaneRefClockControl(ptrConnector, TRUE);
                }
            }

            /* No wait is required to deassert the PERSTn.  UBM backplane
             * will autonomously manage the delay for clock & power
             * stabilization as per PCIe timing requirements */

            status = ubmDeassertPcieReset( ptrConnector, 0 );
            if(status != BPLANE_STATUS_SUCCESS )
            {
                ErrorPrintf((
                    "ERROR:\tDFC-%02d Reset Failed\n",
                    ptrManagedDfc->DfcDescriptorIndex
                    ));
                BPL_TRACE1_MACRO(
                    HALI_TRACE_SEVERITY_ERROR,
                    BPL_TRACE_STR_UBM_INTR_DFC_RST_FAILURE,
                    BPL_TRACE_MASK_HOTPLUG,
                    ptrManagedDfc->DfcDescriptorIndex
                    );

            }
        }
    }

    return status;
}

/*******************************************************************************
 *
 * @Name:         ubmGetDfcStatus
 *
 * @Description:  This routine queries the UBM controller to read the
 *                drive facing connector (DFC) status
 *
 * @param:        PtrConnector : Pointer to physical connector
 * @param:        PtrManagedDfc: Pointer to DFC structure
 * @param:        PtrDfcStatus : Pointer to the DFC status to return.
 *
 * @return BPLANE_STATUS The command status from communicating with the UBM
 *                       controller.
 *
 * @note:         Function has multiple returns
 *
 ******************************************************************************/
BPLANE_STATUS
ubmGetDfcStatus(
    PTR_BPLANE_CONNECTOR PtrConnector,
    PTR_UBM_MANAGED_DFC  PtrManagedDfc,
    PTR_UBM_DFC_SCD PtrDfcStatus
    )
{
    U8                    checksumState;
    U8                    writeData[UBM_CMD_WRITE_DFC_STAT_CTRL_DESC_CODE_SIZE];
    U8                    writeDataSize = 0;
    U8                    readData[UBM_CMD_READ_DFC_STAT_CTRL_DESC_CODE_SIZE];
    U8                    readDataSize;
    BPLANE_STATUS         status;

    if ( !PtrDfcStatus )
    {
        return BPLANE_STATUS_NULL_PARAM;
    }

    if( !PtrManagedDfc )
    {
        return BPLANE_STATUS_FAILED;
    }

    /* Build and send the command to set the DFC index */
    status = ubmSetControllerDFCStatusControlDescIndex( PtrConnector,
                                                        PtrManagedDfc->DfcDescriptorIndex );
    if ( status != BPLANE_STATUS_SUCCESS )
    {
        ErrorPrintf((
            "ERROR: CON-%s DFC-%02d (%s): Unable to set DFC S&C Descriptor Index\n",
            PtrConnector->PtrConnectorName,
            PtrManagedDfc->DfcDescriptorIndex,
            __func__
            ));
        /* ERROR: PSL-%02d DFC-%02d: Unable to set DFC S&C Descriptor Index. status %d */
        BPL_TRACE3_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_ERR_UBM_CTLR_SET_DFC_DESC_IDX_FAILED,
            BPL_TRACE_MASK_HOTPLUG,
            PtrConnector->StartLane,
            PtrManagedDfc->DfcDescriptorIndex,
            status
            );

        return BPLANE_STATUS_FAILED;
    }

    readDataSize = UBM_CMD_READ_DFC_STAT_CTRL_DESC_CODE_SIZE;

    writeData[writeDataSize++] = UBM_CMD_DFC_STATUS_CTRL_DESC;

    /* Read DFC status from the controller */
    status = ubmWriteReadFromController( PtrConnector,
                                         writeData,
                                         writeDataSize,
                                         readData,
                                         readDataSize
                                        );

    /* Make sure controller is responding */
    if ( status != BPLANE_STATUS_SUCCESS )
    {
        ErrorPrintf((
            "ERROR: CON-%s DFC-%02d (%s): Unable to read DFC S&C Descriptor\n",
            PtrConnector->PtrConnectorName,
            PtrManagedDfc->DfcDescriptorIndex,
            __func__
            ));
        /* ERROR: PSL-%02d DFC-%02d: Unable to read DFC S&C Descriptor Index. status %d */
        BPL_TRACE3_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_ERR_UBM_CTLR_RD_DFC_DESC_IDX_FAILED,
            BPL_TRACE_MASK_HOTPLUG,
            PtrConnector->StartLane,
            PtrManagedDfc->DfcDescriptorIndex,
            status
            );

        return status;
    }

    /* Verify checksum for read data is valid */
    checksumState = ubmVerifyControllerChecksum (readData, readDataSize);

    if(checksumState != UBM_CHECKSUM_VALID)
    {
        ErrorPrintf((
            "ERROR: CON-%s DFC-%02d (%s): Invalid checksum while reading DFC S&C Descriptor\n",
            PtrConnector->PtrConnectorName,
            PtrManagedDfc->DfcDescriptorIndex,
            __func__
            ));

        return BPLANE_STATUS_FAILED;
    }

    *PtrDfcStatus = *(PTR_UBM_DFC_SCD)readData;

    return BPLANE_STATUS_SUCCESS;
}

/*******************************************************************************
 *
 * @Name:         ubmBplaneGetDriveTypeInstalled
 *
 * @Description:  This routine return the drive type installed on the UBM backplane
 *
 * @param:        PtrConnector : Pointer to physical connector
 *                StartLane    : Starting lane of the drive connector
 *
 * @return:       BPLANE_DRIVE_TYPE_UNSUPPORTED: Drive not supported
 *                BPLANE_DRIVE_TYPE_QUAD_PCIE: Drive type is QUAD PCIE
 *
 * @note:         Function has multiple returns
 *
 ******************************************************************************/
BPLANE_DRIVES_TYPE ubmBplaneGetDriveTypeInstalled( void * PtrConnector, U32 StartLane )
{
    PTR_BPLANE_CONNECTOR  ptrConnector;
    PTR_UBM_MANAGED_DFC   ptrManagedDfc;

    ptrConnector = ( PTR_BPLANE_CONNECTOR )PtrConnector;

    ptrManagedDfc = ubmBackplaneGetDfcConnector( ptrConnector, StartLane );

    if( ptrManagedDfc == NULL )
    {
        return BPLANE_DRIVE_TYPE_UNSUPPORTED;
    }
    return ptrManagedDfc->DriveTypeInstalled;
}

/*******************************************************************************
 *
 * @Name:         ubmGetSlotInfo
 *
 * @Description:  This routine returns UBM backplane specific information
 *                about a specific drive slot
 *
 * @param         PtrConnector : Pointer to physical connector
 * @param         StartLane    : Starting lane of the PCIe port
 * @param         PtrSlotInfo  : Pointer to Backplane slot information
 *
 * @retval        #BPLANE_STATUS_NOT_ENABLED - No supported backplane connected
 * @retval        #BPLANE_STATUS_SUCCESS - Port info is returned
 *
 * @note:         Function has multiple returns
 *
 *                This function can be queried by status update threads
 *                periodically to monitor for changes in slot status.
 *                Care must be taken to satisfy the request from cached
 *                information in the backplane module and minimize ISTWI
 *                accesses to the actual backplane for performance consideration.
 *
 ******************************************************************************/
BPLANE_STATUS ubmGetSlotInfo(
                void * PtrConnector, U32 StartLane, PTR_BPLANE_SLOT_INFO PtrSlotInfo)
{
    PTR_BPLANE_CONNECTOR  ptrConnector;
    PTR_UBM_MANAGED_HFC   ptrManagedHfc;
    PTR_UBM_MANAGED_DFC   ptrManagedDfc;

    ptrConnector  = (PTR_BPLANE_CONNECTOR)PtrConnector;
    ptrManagedHfc = ptrConnector->PtrManagedHfc;

    ptrManagedDfc = ubmBackplaneGetDfcConnector( ptrConnector, StartLane );

    if( ptrManagedDfc == NULL )
    {
        return BPLANE_STATUS_NOT_ENABLED;
    }

    PtrSlotInfo->SlotNumber          = ptrManagedDfc->DerivedSlotLocation;
    PtrSlotInfo->PowerControlCapable = ptrManagedHfc->Capability.SlotPowerControl ? TRUE : FALSE;

    PtrSlotInfo->MaxLinkWidth        = ptrManagedDfc->LinkWidth;
    PtrSlotInfo->MaxLinkSpeed        = ptrManagedDfc->MaxLinkSpeed;

    /* No need to query the backplane. All power disable requests
     * are routed via backplane module and are cached in DFC.
     */
    PtrSlotInfo->DeviceOff           = ptrManagedDfc->LedInfo.DeviceOff;

    return BPLANE_STATUS_SUCCESS;
}



/*******************************************************************************
 *
 * @Name:         ubmResetBackplane
 *
 * @Description:  This routine starts UBM I2C slave reset if supported
 *
 * @param:        PtrConnector : Pointer to physical connector
 * @param:        PtrContext   : GPIO toggle task specific context
 *
 * @retval        TRUE  : reset has been issued
 * @retval        FALSE : reset has not been issued
 *
 * @note:         Function has multiple returns
 *
 ******************************************************************************/
BOOL ubmResetBackplane( void * PtrConnector, void * PtrContext )
{
    PTR_BPLANE_CONNECTOR               ptrConnector = PtrConnector;
    PTR_BPLANE_TOGGLE_GPIO_TASK        ptrGpioToggleContext = PtrContext;
    PTR_UBM_MANAGED_HFC                ptrManagedHfc;
    PTR_BPLANE_SIDEBAND_SIGNAL_ELEMENT ptrSidebandSignalElement;
    BPLANE_STATUS                      taskStatus;

    ptrManagedHfc = ptrConnector->PtrManagedHfc;
    if ((ptrManagedHfc->Capability.IstwiResetOperation &
            UBM_CAP_2WIRE_RESET_SLAVE_MUX_SUPPORTED) == 0) {
        /* supporting only reset I2C slave/mux */
        return(FALSE);
    }

    ptrSidebandSignalElement = bplaneGetSidebandElementByType(
        &ptrConnector->SideBandSignalsList,
        BPLANE_SIDE_BAND_SIGNAL_I2C_RESET );
    if (ptrSidebandSignalElement == NULL)
    {   /* I2C Reset sideband unavailable */
        return(FALSE);
    }
    if( (ptrSidebandSignalElement->GPIOPinPos != INVALID_GPIO_PIN_POS) &&
        (ptrSidebandSignalElement->PtrIstwiElement != NULL) )
    {
        /* both GPIO and ISTWI element are found valid and hence invalid configuration */
        return(FALSE);
    }
    /* Update GPIO_TOGGLE_TASK structure */
    ptrConnector->ToggleDelayInMs = BPLANE_TOGGLE_DELAY_INIT_VALUE;
    ptrGpioToggleContext->PtrConnector = PtrConnector;

    /* We want to keep the timer call back to be small and simple function. We moved
     * additional tasks into the BP deferred tasks to complete the 2w reset flow like
     * i2c Mux reset, internal i2c core reset, try deactivating timer and
     * retrying the original commands stored in GPIO_TOGGLE_TASK structure.
     * schedule BP deferred task with 3ms delay (2ms + 1ms) to complete the 2w reset flow
     */
    taskStatus = bplaneDeferredTaskSchedule(
                (FPTR_BPLANE_TASK_FN) bplaneGpioToggleTaskFunc,
                ptrGpioToggleContext,
                BPLANE_TOGGLE_DELAY_3MS
                );
    if (taskStatus != BPLANE_STATUS_SUCCESS)
    {
        /* ERROR: PSL-%02d: Unable to schedule GPIO toggle task. status %Xh */
        BPL_TRACE2_MACRO(
            HALI_TRACE_SEVERITY_ERROR,
            BPL_TRACE_STR_BP_GPIO_TOGGLE_TASK_ERROR,
            BPL_TRACE_MASK_GENERAL,
            ptrConnector->StartLane,
            taskStatus
            );
        return (FALSE);
    }

    /* Try to activate the timer if the timer is not active currently */
    bplaneDelayTimerControl(BPLANE_DELAY_TIMER_STATE_ACTIVE);

    if( (ptrSidebandSignalElement->PtrIstwiElement == NULL) &&
        (ptrSidebandSignalElement->GPIOPinPos != INVALID_GPIO_PIN_POS) )
    {
        /* If invalid ISTWI element and valid GPIO pin (not 0xFF) found,
         * then direct GPIO access is used to do ISTWI reset.
         * start toggling 2W GPIO pins. Assert GPIO LOW.
         */
        haliGpioSetDataOut((HALI_GPIO_PIN)ptrSidebandSignalElement->GPIOPinPos, HALI_GPIO_CLEAR);
    }
    else if( (ptrSidebandSignalElement->PtrIstwiElement != NULL) &&
             (ptrSidebandSignalElement->GPIOPinPos == INVALID_GPIO_PIN_POS) )
    {
        /* If valid ISTWI element and invalid GPIO pin (0xFF) found,
         * then GPIO access using GPIO expander is used to do ISTWI reset.
         * start toggling 2W GPIO pins. Assert GPIO LOW.
         */
        bplaneGpioExpanderDataOutput(ptrSidebandSignalElement, HALI_GPIO_CLEAR);
    }

    /* As 2w is triggered for this connector, FW set connector's state to
     * "BPLANE_RESET_STARTED_TIMER_ACTIVE_STATE". This state refers that connector
     * is involved with timer. Timer cb function can see this connector is under 2w reset.
     */
    ptrConnector->BplaneResetCurrState = BPLANE_RESET_STARTED_TIMER_ACTIVE_STATE;

    return(TRUE);
}


/*******************************************************************************
 *
 * @Name:         ubmRegisterForMonitoring
 *
 * @Description:  This routine initializes function pointers for UBM backplane
 *
 * @param:        PtrConnector : Pointer to physical connector
 *
 ******************************************************************************/
void ubmRegisterForMonitoring( PTR_BPLANE_CONNECTOR PtrConnector )
{
    PtrConnector->BplaneMonitorFunctions.PtrHandleDriveStatusChange =
                                                         ubmHandleDriveStatusChange;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneUpdateCacheLedState =
                                                         ubmUpdateCacheLedState;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneWriteCacheLedState =
                                                         ubmWriteCacheLedState;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneGetDriveTypeInstalled =
                                                         ubmBplaneGetDriveTypeInstalled;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneGetSlotInfo =
                                                         ubmGetSlotInfo;
    PtrConnector->BplaneMonitorFunctions.PtrBplaneResetController =
                                                         ubmResetBackplane;
}
