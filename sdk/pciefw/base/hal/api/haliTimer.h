/***************************************************************************
 *                                                                         *
 *  (c) 2008-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliTimer.h
 *          Title:  'Atlas' Hardware Timer Access Functions
 *     Programmer:  Rajesh Bhakta
 *  Creation Date:  January 22, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  05/06/24  KS    DCSG01695537 : Correct timer prescalar value to remove delay
 *  06/19/23  SS    DCSG01486514 : CSET of DCSG01464487: Update ISR to take
 *                                 extra parameter
 *  07/12/21  PS    DCSG00982027 : Added haliTimerGetRawCount()
 *  05/25/19  KF    PEXSW-1202: Add Doxygen descriptions
 *  04/17/18  KAM   SCGCQ01719904: Added haliTimerGetCount()
 *  08/30/17  BP    SCGCQ01439338: Updated timer prescaler rates.
 *  08/29/16  BP    SCGCQ01170352: Updated Doxygen for Atlas.
 *  10/16/15  KAM   SCGCQ00934844: Update FPGA timer prescaler values to
 *                  better match the 6.25Mhz clock
 *  07/23/15  KAM   SCGCQ00891831: Update timer prescaler values for FPGA use
 *  02/26/15  KAM   Initial version for Dragon based on Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the hardware timer access functions. It should not be
 *  used by any subsystem. These functions are used to configure the hardware
 *  timings used by the rtos. Other triggers shall be used as needed to solve
 *  timing critical hardware fixes. These are not to be used for an
 *  application layer.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_TIMER_H
#define _HALI_TIMER_H

/** @addtogroup haliTimer Hardware Timer Access API
 *
 *  Data structures and APIs for Hardware timers (Not to be used by OEM/HAL API caller functions)
 *
 *  @{ */

/*
 * hali Timer Data Structures and Definitions
 */

/** Timer Number */
typedef enum _HALI_TIMER_NUMBER
{
    HALI_TIMER_1 = 0,   /**< Timer 1. */
    HALI_TIMER_2 = 1,   /**< Timer 2. */
    HALI_TIMER_3 = 2,   /**< Timer 3. */
    HALI_TIMER_4 = 3,   /**< Timer 4. */
    MAX_TIMERS   = 4    /**< Max Timer. */

} HALI_TIMER_NUMBER;

/** Timer Count Direction */
typedef enum _HALI_TIMER_COUNT_DIRECTION
{
    COUNT_DOWN = 0,     /**< Down counting. */
    COUNT_UP   = 0x1    /**< Up counting */

} HALI_TIMER_COUNT_DIRECTION;

/** Timer Trigger Select */
typedef enum _HALI_TIMER_TRIGGER_SELECT
{
    TRIGGER_SELECT_1 = 1,   /**< Select trigger 1. */
    TRIGGER_SELECT_2 = 2,   /**< Select trigger 2. */
    TRIGGER_SELECT_3 = 3,   /**< Select trigger 3. */
    TRIGGER_SELECT_4 = 4,   /**< Select trigger 4. */
    TRIGGER_SELECT_5 = 5,   /**< Select trigger 5. */
    TRIGGER_SELECT_6 = 6    /**< Select trigger 6. */

} HALI_TIMER_TRIGGER_SELECT, *PTR_HALI_TIMER_TRIGGER_SELECT;

/** Max Triggers are based on max available Trigger Selects */
#define MAX_TRIGGERS                         (6)

/** Additional space to accomodate 1 to 1 mapping of trigger select and callback */
#define HALI_TIMER_NUMBER_OF_TRIGGER_POINTS  ( MAX_TRIGGERS + 1 )

/** Timer Interrupt Type to Enable */
typedef enum _HALI_TIMER_INTERRUPT_ENABLE_TYPE
{
    HALI_TIMER_ENABLE_IRQ  = 0,    /**< Enable IRQ. */
    HALI_TIMER_ENABLE_FIQ  = 1,    /**< Enable FRQ. */
    HALI_TIMER_ENABLE_NONE = 2     /**< Enable none. */

} HALI_TIMER_INTERRUPT_ENABLE_TYPE;

/**
 * Timer Return Status Values
 */
typedef enum _HALI_TIMER_STATUS
{
    HALI_TIMER_SUCCESS           = 0,   /**< Success. */
    HALI_TIMER_FAILED            = 1,   /**< Failure. */
    HALI_TIMER_FAIL_NO_RESOURCES = 2,   /**< Failed, no resources. */
    HALI_TIMER_STATUS_NONE       = 3    /**< None. */

} HALI_TIMER_STATUS;

#if !FPGA
/*
 *  The expected silicon timer block rate is 200 MHz
 *  Pre-scaler for 1 usec should be ( timer MHz frequency - 1 ) based on empirical lab testing
 *  The tick from the prescalar value back to zero counts as a tick which explains the -1
 */
#define HALI_TIMER_PRESCALER_1_USEC             ( 199 ) 

#else
/*
 * The FPGA runs the timer block at 3.125 Mhz
 */
#define HALI_TIMER_PRESCALER_1_USEC             ( 3 )
#endif

#define HALI_TIMER_TRIGGER_MAX                 (0xffffffff) // Maximum number of ticks
#define HALI_TIMER_TRIGGER_1_MSEC              ( 999 )      // Equivalent of 1000 ticks

/* Option 4        1 or 10 or 100 or 500 or 1000 milliseconds */
/*
#define HALI_TIMER_PRESCALER_500_USEC          ( 37000 ) // 0x9088

#define HALI_TIMER_TRIGGER_1_MSEC              ( 2 )     // 0x000A
#define HALI_TIMER_TRIGGER_10_MSEC             ( 20 )    // 0x0014
#define HALI_TIMER_TRIGGER_100_MSEC            ( 200 )   // 0x00C8
#define HALI_TIMER_TRIGGER_500_MSEC            ( 1000 )  // 0x03E8
#define HALI_TIMER_TRIGGER_1_SEC               ( 2000 )  // 0x07D0
*/

/* Function from ThreadX */
extern void _tx_timer_interrupt( void );

/** Callback Function to register to a Hardware Timers 1 - 6. */
typedef void (* PTR_HALI_TIMER_CALLBACK_FN)( void );


/** HAL Timer configuration related parameter.
 *  This structure will be populated by the HAL layer and passed to OEM for
 *  configuring the timer. OEM can choose to change the configuration parameter.
 */
typedef struct _HALI_TIMER_INIT_PARAM_
{
    HALI_TIMER_NUMBER TimerNum;                     /**< Timer number. */
    U32 PreScaler;                                  /**< Pre scaler. */
    HALI_TIMER_COUNT_DIRECTION CountDirection;      /**< Counting direction. */
    HALI_TIMER_TRIGGER_SELECT TriggerSelect;        /**< Trigger select. */
    U32 TriggerValue;                               /**< Trigger value. */
    HALI_TIMER_INTERRUPT_ENABLE_TYPE IntEnType;     /**< Interrupt enable type. */
    PTR_HALI_TIMER_CALLBACK_FN PtrOsTimerCb;        /**< Pointer to timer callback. */
}HALI_TIMER_INIT_PARAM, *PTR_HALI_TIMER_INIT_PARAM;


/*
 * hali Timer Function Prototypes
 */

/**
 * @Name: haliTimerInit()
 *
 * @Description:    This function initializes the timer. This is the only API
 *                  which needs to be called for initializing/starting the timer.
 *                  User can also choose to configure timer by calling other
 *                  haliTimer API individually.
 *
 * @param PtrTimerConfigParam : Timer configuration parameter.
 *
 * @retval #HALI_TIMER_FAIL_NO_RESOURCES
 * @retval #HALI_TIMER_SUCCESS
 *
 * @note All trigger registers will be set to max value (0xFFFFFFFF) during
 *       initialization (for first call only) to avoid false interrupts
 *       at Start Of Day.
 *
 *****************************************************************************/
HALI_TIMER_STATUS haliTimerInit(PTR_HALI_TIMER_INIT_PARAM PtrTimerConfigParam);

/**
 *
 * @Name: haliTimerStop()
 *
 * @Description: This function stops the timer identified by the TimerNumber
 *      passed to this function.
 *
 * @param TimerNumber : The timer number can be #HALI_TIMER_1 to #HALI_TIMER_4.
 *
 *****************************************************************************/
void haliTimerStop( HALI_TIMER_NUMBER TimerNumber );

/**
 *
 * @Name: haliTimerStart()
 *
 * @Description: This function starts the timer identified by the TimerNumber
 *      passed to this function.
 *
 * @param TimerNumber : The timer number #HALI_TIMER_1 to #HALI_TIMER_4.
 *
 *****************************************************************************/
void haliTimerStart( HALI_TIMER_NUMBER TimerNumber );

/**
 *
 * @Name: haliTimerReset()
 *
 * @Description: This function resets the timer back to zero.
 *
 * @param TimerNumber : The timer number #HALI_TIMER_1 to #HALI_TIMER_4.
 *
 *****************************************************************************/
void haliTimerReset( HALI_TIMER_NUMBER TimerNumber );

/**
 *
 * @Name: haliTimerSetCountDirection()
 *
 * @Description: This function sets the count direction for the timer
 *
 * @param TimerNumber : The timer number #HALI_TIMER_1 to #HALI_TIMER_4.
 *
 * @param CountDirection : The count direction either up or down.
 *
 *****************************************************************************/
void haliTimerSetCountDirection( HALI_TIMER_NUMBER TimerNumber,
                                 HALI_TIMER_COUNT_DIRECTION CountDirection );

/**
 *
 * @Name: haliTimerGetPrescaler()
 *
 * @Description: This function retrieves the current prescaler setting for
 *      TimerNumber passed to this function.
 *
 * @param TimerNumber : The timer number #HALI_TIMER_1 to #HALI_TIMER_4.
 *
 * @return #U32 Prescaler : The prescaler value for the timer.
 *
 * @note Returns 0 if TimerNumber is not a valid timer number.
 *
 *****************************************************************************/
U32 haliTimerGetPrescaler( HALI_TIMER_NUMBER TimerNumber );


/**
 *
 * @Name: haliTimerGetRawCount()
 *
 * @Description: This function returns timer increments of the timer
 *      represented by TimerNumber passed to this function.
 *
 * @param TimerNumber: The timer number HALI_TIMER_1 to HALI_TIMER_4.
 *
 * @return RawCount: The raw count value for the timer.
 *
 * @note Returns 0 if TimerNumber is not a valid timer number.
 *
 *****************************************************************************/
U32 haliTimerGetRawCount( HALI_TIMER_NUMBER TimerNumber );


/**
 *
 * @Name: haliTimerSetPrescaler()
 *
 * @Description: This function sets the prescaler value for TimerNumber passed
 *      to this function.
 *
 * @param TimerNumber : The timer number #HALI_TIMER_1 to #HALI_TIMER_4.
 * @param Prescaler : The prescaler value for the timer.
 *
 * @note Does nothing if TimerNumber is not a valid timer number.
 *
 *****************************************************************************/
void haliTimerSetPrescaler( HALI_TIMER_NUMBER TimerNumber,
                            U32 Prescaler );
/**
 *
 * @Name: haliTimerGetTriggerControl()
 *
 * @Description: This function retrieves the trigger settings on the basis of
 *      Timer Number.
 *
 * @param TimerNumber : The timer number #HALI_TIMER_1 to #HALI_TIMER_4.
 *
 * @param PtrTriggerSelect : The trigger select value applicable for timer.
 *      The valid trigger select value are from #TRIGGER_SELECT_1 to
 *      #TRIGGER_SELECT_6.
 *
 * @param PtrTriggerValue : This is the trigger point value that the trigger
 *      select is set to.
 *
 *****************************************************************************/
void haliTimerGetTriggerControl( HALI_TIMER_NUMBER TimerNumber,
                                 PTR_HALI_TIMER_TRIGGER_SELECT PtrTriggerSelect,
                                 PU32 PtrTriggerValue );

/**
 *
 * @Name: haliTimerSetTriggerControl()
 *
 * @Description: This function configures the Trigger value on the
 *               basis of Timer Number and Trigger Select.
 *
 * @param TimerNumber : The timer number #HALI_TIMER_1 to #HALI_TIMER_4.
 *
 * @param TriggerSelect : The trigger select value applicable for timer.
 *      The valid trigger select value are from #TRIGGER_SELECT_1 to
 *      #TRIGGER_SELECT_6.
 *
 * @param TriggerValue : This is the trigger point value that the trigger
 *      select will be set to.
 *
 *****************************************************************************/
void haliTimerSetTriggerControl( HALI_TIMER_NUMBER TimerNumber,
                                 HALI_TIMER_TRIGGER_SELECT TriggerSelect,
                                 U32 TriggerValue );


/**
 *
 * @Name: haliTimerGetCount()
 *
 * @Description: This function returns the current count value for the
 *      given timer
 *
 * @param TimerNumber: The timer number HALI_TIMER_1 to HALI_TIMER_4.
 *
 * @return The current timer count
 *****************************************************************************/
U32 haliTimerGetCount( HALI_TIMER_NUMBER TimerNumber );


/**
 *
 * @Name: haliTimerRegister()
 *
 * @Description: This function is used to register a callback to a particular
 *      trigger. The hardware has 6 trigger points.
 *
 * @param TimerNumber : The timer number #HALI_TIMER_1 to #HALI_TIMER_4.
 *
 * @param TriggerSelect : The trigger point register to set the trigger value.
 *      The valid trigger select registers are from TRIGGER_SELECT_1 to
 *      TRIGGER_SELECT_6.
 *
 * @param TriggerValue : This is the trigger point value that the trigger
 *      select is set to.
 *
 * @param InterruptType : This is the type of interrupt to enable. Either IRQ,
 *      FIQ, or NONE. If NONE both the IRQ and FIQ interrupt will be disabled.
 *
 * @param Callback : The Callback function the ISR will call when an interrupt
 *      occurs for this trigger select.
 *
 * @retval #HALI_TIMER_FAIL_NO_RESOURCES This return value indicates that the
 *          callback is already registered for this Trigger Select, user can
 *          retry with different Trigger Select value.
 *
 * @retval #HALI_TIMER_SUCCESS
 *
 *****************************************************************************/
HALI_TIMER_STATUS haliTimerRegister( HALI_TIMER_NUMBER TimerNumber,
                                     HALI_TIMER_TRIGGER_SELECT TriggerSelect,
                                     U32 TriggerValue,
                                     HALI_TIMER_INTERRUPT_ENABLE_TYPE InterruptType,
                                     PTR_HALI_TIMER_CALLBACK_FN Callback );

/**
 *
 * @Name: haliTimerDeregister()
 *
 * @Description: This function is used to deregister a callback. The trigger
 *      value associated to this callback shall be set to max (0xFFFFFFFF).
 *
 * @param TimerNumber : The timer number #HALI_TIMER_1 to #HALI_TIMER_4.
 *
 *
 * @retval HALI_TIMER_FAILED This function returns fail status, if callback was
 *                           not registered for this timer number.
 *
 * @retval HALI_TIMER_SUCCESS
 *
 *****************************************************************************/
HALI_TIMER_STATUS haliTimerDeregister( HALI_TIMER_NUMBER TimerNumber );


/**
 *
 * @Name:   haliTimerProcessISR()
 *
 * @Description: This function is used to service the ISR. The ISR will call
 *      this function with the Timer interrupts that occured.
 *
 * @param InterruptSource  : The IRQ Timer interrupts that need processing.
 * @param PtrIsrCtxUnused  : Pointer to interrupt data, which is currently unused
 *
 *****************************************************************************/
HALI_INTR_SOURCE haliTimerProcessISR( HALI_INTR_SOURCE InterruptSource, VOID *PtrIsrCtxUnused );

/** @} */

#endif

