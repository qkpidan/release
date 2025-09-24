/***************************************************************************
 *                                                                         *
 *  (c) 2008-2018 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  sesLldLedSgpio.h
 *          Title:  SES Low Level driver routines for LED and SGPIO handling
 *     Programmer:  Abhijeet Aphale
 *  Creation Date:  Dec 15, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  02/06/18  BP    SCGCQ00997156: Updated parameter description.
 *  11/11/15  BP    SCGCQ00949233: Updated for code standard compliance.
 *  11/11/15  BP    Initial version for Dragon seeded from Cub.
 *
 *
 * Description
 * ------------
 *  This file contains the structures and function prototypes for LSI Bobcat
 *  eval board implementation of low level driver routines to operate on LED
 *  and SGPIO HW blocks.
 *-------------------------------------------------------------------------
 */

#ifndef _SES_LLD_LED_SGPIO_H
#define _SES_LLD_LED_SGPIO_H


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
                                         U8                                Condition );

#endif /* #ifndef _SES_LLD_LED_SGPIO_H */

