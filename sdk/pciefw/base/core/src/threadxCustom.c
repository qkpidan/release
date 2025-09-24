/***************************************************************************
 *                                                                         *
 *  (c) 2011-2014 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  threadxCustom.c
 *          Title:  File for Threadx Customization 
 *     Programmer:  Deepti Chotai
 *  Creation Date:  February 22, 2011
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   -------------------------------------------------------
 *  08/11/14  SVN   SCGCQ00738753: Copyright header updated.
 *  02/22/11  DC    Initial version. Added Threadx Timer Stack definition.
 *                  (SCGCQ00172401)
 *
 *
 * Description
 * ------------
 *  This file contains definitions required by the Threadx Library.
 *
 *-------------------------------------------------------------------------
 */
 
#include "tx_api.h"
#include "oemPlatform.h"


/** Threadx Timer Stack global variables required by the Threadx library. 
  * If these Threadx symbol defintions are absent in SDK Firmware 
  * source it will result in L6218E linker error in Threadx when building 
  * firmware image. By making these variables extern in Threadx and 
  * defining them here, Threadx depends on SDK and instead of vice-versa.
  * This allows OEMs the flexibility to replace the LSI modified Threadx lib 
  * with another/standard Threadx lib.
  * Note: These definitions are also replicated in loader in file
  * imageCommon.c though they will not be used in loader,
  * so as to avoid linkage errors in Threadx.
  */
UINT g_tx_timer_thread_stack_size = OEM_THREADX_TIMER_STACK_SIZE;
ULONG g_tx_timer_thread_stack_area[(OEM_THREADX_TIMER_STACK_SIZE+(sizeof(ULONG)-1))/sizeof(ULONG)];
