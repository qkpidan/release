/***************************************************************************
 *                                                                         *
 *  (c) 2009-2019 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesEnclosureDriver.c
 *          Title:  SES low level (platform level) ENCLOSURE element
 *                  implementation.
 *     Programmer:  Vidyadhar Pinglikar
 *  Creation Date:  Apr 03, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  07/03/19  HS    PEXSW-1305: Disable "disable" bit support for Enclosure
 *                  element as per SES spec.
 *  05/06/16  BP    SCGCQ01081915: Updated GPIO function calls.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the low level functions for the ENCLOSURE
 * element objects on the expander evaluation board.
 *-------------------------------------------------------------------------
 */

/* We need to know the SES framework manufacturing page format */
#include "sesManufacturingPage.h"
/*
 * We need to know the format of monitoring control data
 *and communication protocol info
 */
#include "sesConfigPageStructs.h"

/*
 * We need to access HALI timers
 */
#include "haliApi.h"

/*
 * Enclosure Element Low Level Driver header file
 */
#include "sesEnclosureDriver.h"

/*
 * Data structure for context data for Enclosure element object.
 */
typedef struct _SES_ENCLOSURE_CONTEXT_INFO
{
    /*
     * Monitoring and control data for the element type.
     */
    SES_CONTROL_MONITORING_ENCLOSURE MonControlData;
    /*
     * Timer to handle power cycle delay
     */
    HALI_OS_HANDLE EnclosurePowerCycleDelayTimer;
    /*
     * Flag to check status of active request
     */
    BOOL PowerCycleRequestActive;
    /*
     * Flag to monitor Failure indicator
     * Currently it monitors Hali Timer API failures */
    BOOL EnclosureFailureSensed;
    /*
     * Flag to monitor Identify status indicator */
    BOOL EnclosureIdentifySensed;
    /*
     * Flag to monitor Warning indicator */
    BOOL EnclosureWarningSensed;
    /*
     * Variable to handle Power off duration time */
    U8 PowerOffDuration;

} SES_ENCLOSURE_CONTEXT_INFO, *PTR_SES_ENCLOSURE_CONTEXT_INFO;

/**
 * @Name:   sesEnclosureElementMakeContextInfoForElement()
 *
 * @Description: The function is called by the SES framework
 *             during startup. The programmer is expected to
 *             create a context data for the element object for
 *             which the function is being called and populate
 *             the 'PPtrControlUpdateParam' variable. This
 *             context data is passed for all the other
 *             control, status update,  etc function invocation on
 *             this element object.
 *
 * @param PtrData - Manufacturing data for this element object.
 * @param PPtrControlUpdateParam - Pointer to void pointer which
 *                               has to be populated with the
 *                               context data pointer.
 *
 * @return TRUE  - Making conext info for the element successful.
 * @return FALSE - Making context info for the element not
 *         successful.
 *
 *****************************************************************************/
BOOL sesEnclosureElementMakeContextInfoForElement( PU8 PtrData,
                                                   void ** PPtrControlUpdateParam )
{
    BOOL retStatus = TRUE;

    PTR_SES_MANUF_ENCLOSURE_ELEMENT_OBJECT_DESC_FORMAT ptrEnclosureCnfg;

    PTR_SES_ENCLOSURE_CONTEXT_INFO ptrEnclosureCntxt ;

    /* Sanity Check*/
    if ( PtrData == NULL  ||  PPtrControlUpdateParam == NULL )
    {
        retStatus = FALSE;
    }
    else
    {
        ptrEnclosureCnfg = ( PTR_SES_MANUF_ENCLOSURE_ELEMENT_OBJECT_DESC_FORMAT )PtrData;
        /*
         * Make context data and populate the pointer.
         */
        ptrEnclosureCntxt = ( PTR_SES_ENCLOSURE_CONTEXT_INFO )
            calloc( 1, sizeof( SES_ENCLOSURE_CONTEXT_INFO ));

        if( ! ptrEnclosureCntxt )
        {
            retStatus = FALSE;
        }
        else
        {
            /*
             * Get the monitoring and control data for the element object.
             */
            memcpy( &( ptrEnclosureCntxt->MonControlData ),
                    ( PtrData
                      + sizeof( SES_MANUF_ENCLOSURE_ELEMENT_OBJECT_DESC_FORMAT )
                      + ptrEnclosureCnfg->TxtLength
                      + SES_MON_CNTRL_INFO_SZ_NUM_BYTES ),
                    sizeof( SES_CONTROL_MONITORING_ENCLOSURE ) );

            /*
             * Store the context info, this will be passed each time the
             * framework invokes a function on the element object.
             */
            *PPtrControlUpdateParam = ptrEnclosureCntxt;
        }
    }
    return retStatus;
}

/**
 * @Name:   sesEnclosureElementInitialize()
 *
 * @Description: The function is called by the SES framework
 *             during startup. The programmer can do all the low
 *             level initialization (related or unrelated to
 *             SES) for the element object .
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval void.
 *
 *****************************************************************************/
void sesEnclosureElementInitialize( void * PtrCntxtInfo )
{
    HALI_OS_STATUS retOsStatus = HALI_OS_NOT_AVAILABLE;
    PTR_SES_ENCLOSURE_CONTEXT_INFO ptrEnclosureCntxt =
        ( PTR_SES_ENCLOSURE_CONTEXT_INFO )PtrCntxtInfo;

    /* Sanity check */
    if( ptrEnclosureCntxt != NULL )
    {
        /* Allocate Timer Object for power Cycle */

        ptrEnclosureCntxt->EnclosurePowerCycleDelayTimer =
            haliOSAllocateObject( HALI_MEMORY_ID_IMEM, HALI_OS_TIMER );

        if ( ptrEnclosureCntxt->EnclosurePowerCycleDelayTimer != NULL )
        {
            /* Create One Shot OS timer to handle delay to start Power cycle*/
            retOsStatus = haliOsTimerCreate( ptrEnclosureCntxt->
                    EnclosurePowerCycleDelayTimer,
                    "EnclosurePowerCycleDelayTimer", sesEnclosurePowerCycleDelayCb,
                    ( U32 )ptrEnclosureCntxt, SES_ENC_TIMER_INITIAL_TICKS_MIN,
                    0, HALI_OS_AUTO_START_DISABLE );
            if ( retOsStatus == HALI_OS_SUCCESS )
            {
                /* Initialize the three gpio lines as output.
                 * Three leds are connected on these three GPIO lines,
                 * which are used as Indicators for warning,
                 * failure and identify */

                PTR_SES_CONTROL_MONITORING_ENCLOSURE ptrEncMonControlData;
                ptrEncMonControlData = &( ptrEnclosureCntxt->MonControlData );
                if ( ptrEncMonControlData && ptrEncMonControlData->IsLedIndicatorsUsed )
                {
                    haliGpioSetDataDirection(
                        ptrEncMonControlData->LedIndicators.Indicators.IdentifyIndicator,
                        HALI_GPIO_DIRECTION_OUTPUT_PUSHPULL );

                    haliGpioSetDataDirection(
                        ptrEncMonControlData->LedIndicators.Indicators.FailureIndicator,
                        HALI_GPIO_DIRECTION_OUTPUT_PUSHPULL );

                    haliGpioSetDataDirection(
                        ptrEncMonControlData->LedIndicators.Indicators.WarningIndicator,
                        HALI_GPIO_DIRECTION_OUTPUT_PUSHPULL );

                    /* Default all LED indicators to OFF */
                    haliGpioSetDataOut(
                        ptrEncMonControlData->LedIndicators.Indicators.IdentifyIndicator,
                        HALI_GPIO_SET );

                    haliGpioSetDataOut(
                        ptrEncMonControlData->LedIndicators.Indicators.FailureIndicator,
                        HALI_GPIO_SET );

                    haliGpioSetDataOut(
                        ptrEncMonControlData->LedIndicators.Indicators.WarningIndicator,
                        HALI_GPIO_SET );
                }
            }
        }
        /* Set failure sensed status based on the retOsStatus */
        if ( retOsStatus != HALI_OS_SUCCESS )
        {
            ptrEnclosureCntxt->EnclosureFailureSensed = TRUE;
        }
        /* ReSet Active request status */
        ptrEnclosureCntxt->PowerCycleRequestActive = FALSE;
    }
}

/**
 * @Name:   sesEnclosureEnableElement()
 *
 * @Description: The function is called by the SES framework
 *             every time the disable bit is set as 0 in the
 *             element objects control data and select bit is
 *             also set to 1.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 * @note - Currently implemented as stub.
 *
 *****************************************************************************/
BOOL sesEnclosureEnableElement( void * PtrCntxtInfo )
{
    return TRUE;
}

/**
 * @Name:   sesEnclosureDisableElement()
 *
 * @Description: The function is called by the SES framework
 *             every time the disable bit is set as 1 in the
 *             element objects control data and select bit is
 *             also set to 1.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 * @note - Currently implemented as stub.
 *
 *****************************************************************************/
BOOL sesEnclosureDisableElement( void * PtrCntxtInfo )
{
    return FALSE;
}

/**
 * @Name:   sesEnclosureDoNotIdentifyElement()
 *
 * @Description: The function is called by the SES framework to
 *             stop the element object from being identifiable.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesEnclosureDoNotIdentifyElement( void * PtrCntxtInfo )
{
    BOOL retStatus = FALSE;
    PTR_SES_ENCLOSURE_CONTEXT_INFO ptrEnclosureCntxt =
        ( PTR_SES_ENCLOSURE_CONTEXT_INFO )PtrCntxtInfo;
    PTR_SES_CONTROL_MONITORING_ENCLOSURE ptrEncMonControlData;

    if ( ptrEnclosureCntxt != NULL )
    {
        ptrEncMonControlData = &( ptrEnclosureCntxt->MonControlData );
        /*  Set the identify status as false */
        ptrEnclosureCntxt->EnclosureIdentifySensed = FALSE ;
        /* Set Indicator off for identify */
        if ( ptrEncMonControlData != NULL )
        {
            if ( ptrEncMonControlData->IsLedIndicatorsUsed )
            {
                /* Set Led Indicator Off */
                haliGpioSetDataOut(
                      ptrEncMonControlData->LedIndicators.Indicators.IdentifyIndicator,
                      HALI_GPIO_SET );
            }
            retStatus = TRUE;
        }
    }
    return retStatus;
}

/**
 * @Name:   sesEnclosureElementCheckForFailure ()
 *
 * @Description: The function is called by the SES framework to
 *             check for failure of the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Failure was sensed.
 * @retval FALSE - Failure was not sensed.
 *
 * @note - Currently implemented as stub.
 *
 *****************************************************************************/
BOOL sesEnclosureElementCheckForFailure( void * PtrCntxtInfo )
{
    return FALSE;
}

/**
 * @Name:   sesEnclosureElementCheckSwapping()
 *
 * @Description: The function is called by the SES framework to
 *             check if the element object has been swapped.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Swapping occured.
 * @retval FALSE - Swapping did not occur.
 *
 * @note - Currently implemented as stub.
 *
 *****************************************************************************/
BOOL sesEnclosureElementCheckSwapping( void * PtrCntxtInfo )
{
    return FALSE;
}

/**
 * @Name:   sesEnclosureElementCritConditionExists()
 *
 * @Description: The function is called by the SES framework to
 *             check if a critical condition exists in the
 *             element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Critical condition exists.
 * @retval FALSE - Critical condition does not exists.
 *
 * @note  - Currently implemented as stub.
 *
 *****************************************************************************/
BOOL sesEnclosureElementCritConditionExists( void * PtrCntxtInfo )
{
    return FALSE;
}

/**
 * @Name:   sesEnclosureElementNonCritConditionExists()
 *
 * @Description: The function is called by the SES framework to
 *             check if a non-critical condition exists in the
 *             element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Non-Critical condition exists.
 * @retval FALSE - Non-Critical condition does not exists.
 *
 * @note - Currently implemented as stub.
 *
 *****************************************************************************/
BOOL sesEnclosureElementNonCritConditionExists( void * PtrCntxtInfo )
{
    return FALSE;
}

/**
 * @Name:   sesEnclosureElementUnRecovConditionExists()
 *
 * @Description: The function is called by the SES framework to
 *             check if a unrecoverable condition exists in the
 *             element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Non-Critical condition exists.
 * @retval FALSE - Non-Critical condition does not exists.
 *
 * @note - Currently implemented as stub.
 *
 *****************************************************************************/
BOOL sesEnclosureElementUnRecovConditionExists( void * PtrCntxtInfo )
{
    return FALSE;
}

/**
 * @Name:   sesEnclosureElementChkElementInstalled()
 *
 * @Description: The function is called by the SES framework to
 *             check if aelement object is installed.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Element object is installed.
 * @retval FALSE - Element object is not installed.
 *
 * @note - Currently implemented as stub
 *
 *****************************************************************************/
BOOL sesEnclosureElementChkElementInstalled( void * PtrCntxtInfo )
{
    return TRUE;
}

/**
 * @Name:   sesEnclosureElementAvailable()
 *
 * @Description: The function is called by the SES framework to
 *             check if element object is available.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Element object is available.
 * @retval FALSE - Element object is not available.
 *
 * @note - currently implemented as stub.
 *
 *****************************************************************************/
BOOL sesEnclosureElementAvailable( void * PtrCntxtInfo )
{
    return TRUE;
}

/**
 * @Name:   sesEnclosureElementIsWarningSensed( )
 *
 * @Description: The function is called by the SES framework to
 *             check for Warning of the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Failure was sensed.
 * @retval FALSE - Failure was not sensed.
 *
 * @note - Currently implemented as stub.
 *
 *****************************************************************************/
BOOL sesEnclosureElementIsWarningSensed( void * PtrCntxtInfo )
{
    return FALSE;
}

/**
 * @Name:   sesEnclosureElementIsFailureSensed()
 *
 * @Description: The function is called by the SES framework to
 *             check for failure of the element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Failure was sensed.
 * @retval FALSE - Failure was not sensed.
 *
 *****************************************************************************/
BOOL sesEnclosureElementIsFailureSensed( void * PtrCntxtInfo )
{

    BOOL retStatus = FALSE ;
    PTR_SES_ENCLOSURE_CONTEXT_INFO ptrEnclosureCntxt =
        ( PTR_SES_ENCLOSURE_CONTEXT_INFO )PtrCntxtInfo;

    if ( ptrEnclosureCntxt != NULL )
    {
        retStatus = ptrEnclosureCntxt->EnclosureFailureSensed ;
    }
    return retStatus;

}

/**
 * @Name:   sesEnclosureElementIsIdentified()
 *
 * @Description: The function is called by the SES framework to
 *             check if element object is being identified.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Element object is being identified.
 * @retval FALSE - Element object is not being identified.
 *
 *****************************************************************************/
BOOL sesEnclosureElementIsIdentified( void * PtrCntxtInfo )
{

    BOOL retStatus = FALSE ;
    PTR_SES_ENCLOSURE_CONTEXT_INFO ptrEnclosureCntxt =
        ( PTR_SES_ENCLOSURE_CONTEXT_INFO )PtrCntxtInfo;

    if ( ptrEnclosureCntxt != NULL )
    {
        retStatus = ptrEnclosureCntxt->EnclosureIdentifySensed ;
    }
    return retStatus;
}

/**
 * @Name:   sesEnclosureTurnOffWarningIndication()
 *
 * @Description: The function is called by the SES framework to
 *             turn off the warning indication of element
 *             object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesEnclosureTurnOffWarningIndication( void * PtrCntxtInfo )
{
    BOOL retStatus = FALSE;
    PTR_SES_ENCLOSURE_CONTEXT_INFO ptrEnclosureCntxt =
        ( PTR_SES_ENCLOSURE_CONTEXT_INFO )PtrCntxtInfo;
    PTR_SES_CONTROL_MONITORING_ENCLOSURE ptrEncMonControlData;

    if ( ptrEnclosureCntxt != NULL )
    {
        ptrEncMonControlData = &( ptrEnclosureCntxt->MonControlData );

        /* Turn Warning indicator Led Off */
        if ( ptrEncMonControlData != NULL )
        {

            if ( ptrEncMonControlData->IsLedIndicatorsUsed )
            {
                haliGpioSetDataOut(
                      ptrEncMonControlData->LedIndicators.Indicators.WarningIndicator,
                      HALI_GPIO_SET );
            }
            retStatus = TRUE;
        }
    }
    return retStatus;
}

/**
 * @Name:   sesEnclosureTurnOnWarningIndication()
 *
 * @Description: The function is called by the SES framework to
 *             turn on the warning indication of element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesEnclosureTurnOnWarningIndication( void * PtrCntxtInfo )
{
    BOOL retStatus = FALSE;

    PTR_SES_ENCLOSURE_CONTEXT_INFO ptrEnclosureCntxt =
        ( PTR_SES_ENCLOSURE_CONTEXT_INFO )PtrCntxtInfo;
    PTR_SES_CONTROL_MONITORING_ENCLOSURE ptrEncMonControlData;

    if ( ptrEnclosureCntxt != NULL )
    {
        ptrEncMonControlData = &( ptrEnclosureCntxt->MonControlData );
        /* Set Led indicator On for Warning */
        if ( ptrEncMonControlData != NULL )
        {

            if ( ptrEncMonControlData->IsLedIndicatorsUsed )
            {
                haliGpioSetDataOut(
                      ptrEncMonControlData->LedIndicators.Indicators.WarningIndicator,
                      HALI_GPIO_CLEAR );
            }
            retStatus = TRUE;
        }
    }
    return retStatus;
}

/**
 * @Name:   sesEnclosureTurnOffFailureIndication()
 *
 * @Description: The function is called by the SES framework to
 *             turn off the failure indication of element
 *             object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesEnclosureTurnOffFailureIndication( void * PtrCntxtInfo )
{

    BOOL retStatus = FALSE;
    PTR_SES_ENCLOSURE_CONTEXT_INFO ptrEnclosureCntxt =
        ( PTR_SES_ENCLOSURE_CONTEXT_INFO )PtrCntxtInfo;
    PTR_SES_CONTROL_MONITORING_ENCLOSURE ptrEncMonControlData;

    if ( ptrEnclosureCntxt != NULL )
    {
        ptrEncMonControlData = &( ptrEnclosureCntxt->MonControlData );

        /* Turn failure indicator Led Off */
        if ( ptrEncMonControlData != NULL )
        {

            if ( ptrEncMonControlData->IsLedIndicatorsUsed )
            {
                haliGpioSetDataOut(
                      ptrEncMonControlData->LedIndicators.Indicators.FailureIndicator,
                      HALI_GPIO_SET );
            }
            retStatus = TRUE;
        }
    }
    return retStatus;
}

/**
 * @Name:   sesEnclosureTurnOnFailureIndication()
 *
 * @Description: The function is called by the SES framework to
 *             turn on the failure indication of element object.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesEnclosureTurnOnFailureIndication( void * PtrCntxtInfo )
{
    BOOL retStatus = FALSE;
    PTR_SES_ENCLOSURE_CONTEXT_INFO ptrEnclosureCntxt =
        ( PTR_SES_ENCLOSURE_CONTEXT_INFO )PtrCntxtInfo;
    PTR_SES_CONTROL_MONITORING_ENCLOSURE ptrEncMonControlData;

    if ( ptrEnclosureCntxt != NULL )
    {
        ptrEncMonControlData = &( ptrEnclosureCntxt->MonControlData );
        /* Set Led indicator On for Failure */
        if ( ptrEncMonControlData != NULL )
        {

            if ( ptrEncMonControlData->IsLedIndicatorsUsed )
            {
                haliGpioSetDataOut(
                      ptrEncMonControlData->LedIndicators.Indicators.FailureIndicator,
                      HALI_GPIO_CLEAR );
            }

            retStatus = TRUE;
        }
    }
    return retStatus;
}

/**
 * @Name:   sesEnclosureIdentifyElement()
 *
 * @Description: The function is called by the SES framework to
 *             make the element object identifiable.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                     object.
 *
 * @retval TRUE - Function successful in operation.
 * @retval FALSE - Function failed in operation.
 *
 *****************************************************************************/
BOOL sesEnclosureIdentifyElement( void * PtrCntxtInfo )
{
    BOOL retStatus = FALSE;
    PTR_SES_ENCLOSURE_CONTEXT_INFO ptrEnclosureCntxt =
        ( PTR_SES_ENCLOSURE_CONTEXT_INFO )PtrCntxtInfo;
    PTR_SES_CONTROL_MONITORING_ENCLOSURE ptrEncMonControlData;

    if ( ptrEnclosureCntxt != NULL )
    {
        ptrEncMonControlData = &( ptrEnclosureCntxt->MonControlData );
        /*  Set the identify status as true */
        ptrEnclosureCntxt->EnclosureIdentifySensed = TRUE ;

        /* Set Led indicator On */
        if ( ptrEncMonControlData != NULL )
        {

            if ( ptrEncMonControlData->IsLedIndicatorsUsed )
            {
                haliGpioSetDataOut(
                      ptrEncMonControlData->LedIndicators.Indicators.IdentifyIndicator,
                      HALI_GPIO_CLEAR );
            }
            retStatus = TRUE;
        }
    }
    return retStatus;
}

/**
 * @Name:   sesEnclosureSchedulePowerCycle()
 *
 * @Description: The function is called by the SES framework to
 *             schedule power cycle after specified delay.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                       object.
 * @param PowerCycleDelay - Time until Power cycle is initiated
 * @param PowerOffDuration - Time for which power cycle is scheduled.
 *
 *****************************************************************************/
void sesEnclosureSchedulePowerCycle( void * PtrCntxtInfo, U8 PowerCycleDelay,
                                     U8 PowerOffDuration )
{
    HALI_OS_STATUS retOsStatus = HALI_OS_NOT_AVAILABLE;
    HALI_OS_HANDLE powerOffDelayTimer;
    PTR_SES_ENCLOSURE_CONTEXT_INFO ptrEnclosureCntxt =
        ( PTR_SES_ENCLOSURE_CONTEXT_INFO )PtrCntxtInfo;

    /* Check if PowerCycleDelay is Zero Minutes
     * In that case immediately start the power cycle */
    if ( PowerCycleDelay == SES_ENC_POWER_CYCLE_MIN_DELAY )
    {
        haliHardReset();
    }
    /* Check power cycle delay Minutes value
     * if Delay >60 ignore the request */
    if ( PowerCycleDelay <= SES_ENC_POWER_CYCLE_MAX_DELAY )
    {
        /* Sanity check */
        if( ptrEnclosureCntxt != NULL )
        {
            powerOffDelayTimer = ptrEnclosureCntxt->EnclosurePowerCycleDelayTimer;
            /* Cancel any Previous Active Request timer */
            if( ptrEnclosureCntxt->PowerCycleRequestActive == TRUE )
            {
                retOsStatus = haliOsTimerDeActivate( powerOffDelayTimer );
                if( retOsStatus == HALI_OS_SUCCESS )
                {
                    /* ReSet the Active Request Status */
                    ptrEnclosureCntxt->PowerCycleRequestActive = FALSE;
                }
            }
            /* Set the new power cycle Delay */
            retOsStatus = haliOsTimerChange( powerOffDelayTimer,
                    SES_ENC_MINUTES_TO_TICKS( PowerCycleDelay ), 0 );
            if( retOsStatus == HALI_OS_SUCCESS )
            {
                /* Start the timer */
                retOsStatus = haliOsTimerActivate( powerOffDelayTimer );
                if( retOsStatus == HALI_OS_SUCCESS )
                {
                    /* Set the Active Request Status */
                    ptrEnclosureCntxt->PowerCycleRequestActive = TRUE;
                    /* Store the poweroff duration for power cycle */
                    ptrEnclosureCntxt->PowerOffDuration = PowerOffDuration;
                }
            }
            /* set Failure Sense status based on the retOsStatus */
            if ( retOsStatus != HALI_OS_SUCCESS )
            {
                ptrEnclosureCntxt->EnclosureFailureSensed = TRUE;
            }
        }
    }
}

/**
 * @Name: sesEnclosureCancelPowerCycle()
 *
 * @Description: The function is called by the SES framework to
 *             cancle existing scheduled power cycle.
 *
 * @param PtrCntxtInfo - Pointer to context data for the element
 *                       object.
 *
 *****************************************************************************/
void sesEnclosureCancelPowerCycle( void * PtrCntxtInfo )
{
    HALI_OS_STATUS retOsStatus;
    HALI_OS_HANDLE powerOffDelayTimer;

    PTR_SES_ENCLOSURE_CONTEXT_INFO ptrEnclosureCntxt =
        ( PTR_SES_ENCLOSURE_CONTEXT_INFO )PtrCntxtInfo;

    if( ptrEnclosureCntxt != NULL )
    {
        powerOffDelayTimer = ptrEnclosureCntxt->EnclosurePowerCycleDelayTimer;

        if( ptrEnclosureCntxt->PowerCycleRequestActive == TRUE )
        {
            /* Active Request Found Cancel it. */
            retOsStatus = haliOsTimerDeActivate( powerOffDelayTimer );
            if( retOsStatus != HALI_OS_SUCCESS )
            {
                ptrEnclosureCntxt->EnclosureFailureSensed = TRUE;
            }
            /* Set Active power  cycle request state to zero*/
            ptrEnclosureCntxt->PowerCycleRequestActive = FALSE;
            /* Set Power off duration to zero*/
            ptrEnclosureCntxt->PowerOffDuration = 0;
        }
    }
}

/**
 * @Name: sesEnclosurePowerCycleDelayCb()
 *
 * @Description: This is a callback routine for power cycle delay timer
 *
 * @param CallbackData: Pointer given to Callback routine
 *
 * @Note This routine is called from interrupt context.
 * It should not sleep and executes quickly.
 *
 ***************************************************************************/
void sesEnclosurePowerCycleDelayCb( U32 CallbackData )
{

    /* Start The Power Off Cycle
     * Currently it gives hard reset to expander */
    haliHardReset();
}

/**
 * @Name: sesEnclosureGetTimeUntilPowerCycle()
 *
 * @Description: This is a routine to get time remaining for
 *       power cycle to start.
 *
 * @param PtrCntxtInfo: Pointer to ocntext data for element object.
 * @param PtrRemainingTimeMinutes: Destination for remaining power cycle time
 *
 *
 * @retval: TRUE  if Active request found with timer active
 * @retval: FALSE If a timer API gives failure.
 *
 **********************************************************************/
BOOL sesEnclosureGetTimeUntilPowerCycle( void * PtrCntxtInfo, PU8 PtrRemainingTimeMinutes )
{
    BOOL retState = FALSE;
    HALI_OS_STATUS retOsStatus = HALI_OS_NOT_AVAILABLE;
    HALI_OS_HANDLE powerOffDelayTimer;
    HALI_OS_TIMER_STATE timerState;
    U32 timerTicks;
    PTR_SES_ENCLOSURE_CONTEXT_INFO ptrEnclosureCntxt =
        ( PTR_SES_ENCLOSURE_CONTEXT_INFO )PtrCntxtInfo;
    if( ptrEnclosureCntxt != NULL )
    {
        powerOffDelayTimer = ptrEnclosureCntxt->EnclosurePowerCycleDelayTimer;
        /* Check if any active request */
        if( ptrEnclosureCntxt->PowerCycleRequestActive == TRUE )
        {
            retOsStatus = haliOsTimerInfoGet( powerOffDelayTimer,
                    NULL, &timerState, &timerTicks, NULL, NULL );
            if( retOsStatus == HALI_OS_SUCCESS )
            {
                /* If active request found, read the time remaining for it to start */
                if( timerState == HALI_OS_TIMER_STATE_ACTIVE )
                {
                    *PtrRemainingTimeMinutes = ( U8 )SES_ENC_TICKS_TO_MINUTES( timerTicks );
                    /* If Remaining Delay less than one minute, show it as
                     * one minute which is the least resolution for active request */
                    if ( *PtrRemainingTimeMinutes == 0 )
                    {
                        *PtrRemainingTimeMinutes = 1;
                    }
                    retState = TRUE;
                }
            }
            /* Failure sense set the status based on the retOsStatus  */
            if ( retOsStatus != HALI_OS_SUCCESS )
            {
                ptrEnclosureCntxt->EnclosureFailureSensed = TRUE;
            }
        }
        else /* If no active request, return remaining time as zero */
        {
            *PtrRemainingTimeMinutes = 0;
            retState = TRUE;
        }
    }
    return retState;
}

/**
 * @Name: sesEnclosureGetPowerOffDuration()
 *
 * @Description: This is a routine to get the amount of time
 *       power is schedulled to remain off when power is cycled.
 *
 * @param PtrCntxtInfo: Pointer to context data for element object.
 * @param PtrRqstdPowerOffDuration: Destination for requested power off duration
 *                               in minutes.
 *
 **********************************************************************/
void sesEnclosureGetPowerOffDuration( void * PtrCntxtInfo, PU8 PtrRqstdPowerOffDuration )
{
    PTR_SES_ENCLOSURE_CONTEXT_INFO ptrEnclosureCntxt =
        ( PTR_SES_ENCLOSURE_CONTEXT_INFO )PtrCntxtInfo;
    if ( ptrEnclosureCntxt &&
         ptrEnclosureCntxt->PowerCycleRequestActive == TRUE )
    {
        *PtrRqstdPowerOffDuration = ptrEnclosureCntxt->PowerOffDuration;
    }
    else
    {
        *PtrRqstdPowerOffDuration = 0;
    }
}

