/***************************************************************************
 *                                                                         *
 *  (c) 2008-2018 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesLldLedSgpio.c
 *          Title:  SES low level driver and config pages related to
 *                  LED and SGPIO.
 *     Programmer:  Abhijeet Aphale
 *  Creation Date:  Dec 16, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  10/11/19  HS    PEXSW-1457: Updated logic to check if the port is valid
 *                  before blinking the led.
 *  02/06/18  BP    SCGCQ00997156: Updated maximum SGPIO phys reference.
 *  05/06/16  BP    SCGCQ01081915: Updated haliLed variables and functions.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the functions to configure the LED and SGPIO blocks
 *  based on the config page data.
 *
 *  This file also contains low level driver functions specific to
 *  SES implementation on LSI eval board.
 *-------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "sesConfigPageStructs.h"
#include "sesLldLedSgpio.h"
#include "pmgApi.h"


/**
 * @Name: sesLedSetBlinkPatternsForCondition()
 *
 * @Description: This  API is used to display LED blink patterns for LEDs
 *               associated with given phy for given 'Condition'. The LED
 *               patterns to display for given condition are fetched from
 *               'PtrBlinkPatternMapping' structure.
 *
 * @param PtrBlinkPatternMapping LED blink pattern mapping structure pointer
 * @param PortNumber             Switch external port number
 * @param Condition              SES Array Device element condition for which the
 *                               LED blink patterns are to be displayed.
 *
 *
 * @note 'PortNumber' should be an external port id. If given PortNumber is
 *       invalid, then the API does not take any action.
 *
 ****************************************************************************/
void sesLedSetBlinkPatternsForCondition( PTR_SES_LED_BLINK_PATTERN_MAPPING PtrBlinkPatternMapping,
                                         U32                               PortNumber,
                                         U8                                Condition )
{
    HALI_LED_PATTERN_IDS              patternId;
    HALI_BITMAP                       bitMap;
    PMG_SW_PORT_PROP                  swPortProp;

    if (  (pmgiQueryPortProp( PortNumber, &swPortProp ) != PMG_STATUS_SUCCESS) ||
          (swPortProp.Type != PMG_SW_PORT_TYPE_DS) )
    {
        return; /* Invalid port id. So nothing to do. */
    }

    /* set up the phy bitmap as per available phy id */

    memset( &bitMap, 0, sizeof( bitMap ) );
    HALI_BITMAP_BIT_SET( &bitMap, PortNumber );

    /* ACTIVITY */
    if( PtrBlinkPatternMapping[ Condition ].ActivityLed.Byte != SES_BLINK_PATTERN_DONT_CARE )
    {
        patternId.ExtPattern = (HALI_LED_EXTERNAL_PATTERN_IDS)
            (PtrBlinkPatternMapping[ Condition ].ActivityLed.Bits.Pattern);

        haliLedSetPatternId( HALI_LED_BANK_1_EXTERNAL, &bitMap, patternId,
            (BOOL)(PtrBlinkPatternMapping[ Condition ].ActivityLed.Bits.InvertPattern) );
    }

    /* LOCATE */
    if( PtrBlinkPatternMapping[ Condition ].LocateLed.Byte != SES_BLINK_PATTERN_DONT_CARE )
    {
        patternId.ExtPattern = (HALI_LED_EXTERNAL_PATTERN_IDS)
            (PtrBlinkPatternMapping[ Condition ].LocateLed.Bits.Pattern);

        haliLedSetPatternId( HALI_LED_BANK_2_EXTERNAL, &bitMap, patternId,
            (BOOL)(PtrBlinkPatternMapping[ Condition ].LocateLed.Bits.InvertPattern) );
    }

    /* ERROR */
    if( PtrBlinkPatternMapping[ Condition ].ErrorLed.Byte != SES_BLINK_PATTERN_DONT_CARE )
    {
        patternId.ExtPattern = (HALI_LED_EXTERNAL_PATTERN_IDS)
            (PtrBlinkPatternMapping[ Condition ].ErrorLed.Bits.Pattern);

        haliLedSetPatternId( HALI_LED_BANK_3_EXTERNAL, &bitMap, patternId,
            (BOOL)(PtrBlinkPatternMapping[ Condition ].ErrorLed.Bits.InvertPattern) );
    }
}

