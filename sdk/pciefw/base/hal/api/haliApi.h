/***************************************************************************
 *                                                                         *
 *  (c) 2008-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliApi.h
 *          Title:  'Atlas' HAL Interface API
 *     Programmer:  Kevin Mocklin
 *  Creation Date:  January 22, 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  04/05/24  KB   DCSG01652496: Add flash table validation API
 *  02/15/23  GH   DCSG01373140: Remove code for Ethernet support
 *  11/17/22  KB   DCSG01363617: API updates for security code refactoring
 *  10/21/22  JA   DCSG01335161: Add haliSecureRegsAccess.h
 *  09/01/22  AD   DCSG01310735: Add haliMgmtArmDoorbell.h
 *  08/19/22  GH   DCSG01288861: Move haliRegsAccess.h ahead of haliHealth.h
 *  05/09/22  AD   DCSG01020828: Reordered the header file so that EFUSE API
 *                               can be accessed in haliSecureBoot.h
 *  01/04/22  AD   DCSG01136176: Add haliSecureBoot.h and haliArmCache.h
 *  02/10/22  AD   DCSG01136173: Rearranged the header file to use SHA data structure
 *  01/04/22  JA   DCSG01101852: Adjust PCIe API files for better dependency handling
 *  08/17/21  SAN  DCSG01019925: CSET DCSG00944692: Include HAL task schedule header
 *  05/10/21  LT   DCSG00951063: Include VTMON API header file
 *  11/18/19  PS   PEXSW-1370: Added haliSpiDevice.h for SPI device access
 *  08/05/19  PU   PEXSW-597: Adjust haliList.h for better dependency handling
 *  06/26/19  PU   PEXSW-538: Add haliVpd.h for VPD API prototypes
 *  03/28/19  SAN  PEXSW-674: Handle rename of haliPcieConfig.h -> haliPcieOp.h
 *  11/15/17  BP   SCGCQ01233830: Added haliPsw.h include
 *  05/10/17  DJG  SCGCQ01332193: Restored NetX and Telnet server support.
 *  12/16/16  BH   SCGCQ01218680: Added includes needed for secure boot
 *                 support
 *  12/06/16  BP   SCGCQ01231285: Added pci.h as needed by haliPcieMsg.h
 *  11/14/16  BP   SCGCQ01205041: Added haliLists.h include
 *  08/29/16  BP   SCGCQ01170352: Removed old includes.
 *  06/07/16  KAM  SCGCQ01040605: Remove port layer header file reference
 *  03/28/16  BP   SCGCQ01046330: Removed haliSspT.h and haliSxp.h.
 *  01/20/16  JTC  SCGCQ00897913: Correct packing of MPI header files.
 *  08/11/15  JM   SCGCQ00899994: Support LED pattern generation.
 *  07/28/15  JTC  SCGCQ00894240: Added GPIO Pin header file.
 *  05/21/15  JTC  SCGCQ00860725: Added PCIe configuration header file
 *  05/21/15  JTC  SCGCQ00860723: Added PCIe message header file
 *  05/12/15  MJK  SCGCQ00858158: Add top level PCIe header file
 *  04/23/15  MJK  SCGCQ00852662: Add PCIe FMU API header file
 *  04/09/15  MJK  SCGCQ00845787: Added MPI include files
 *  02/24/15  KAM  Initial version
 *
 * Description
 * ------------
 *  This file indirectly includes all the prototypes and data types
 *  necessary to implement SDK based applications.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _HALI_API_H
#define _HALI_API_H

#if __ghs__
#include <arm_ghs.h>
#endif

#include "basetype.h"

#include "iopiMaxes.h"
/* This file is defined by hardware so we cannot allow the compiler to pack
 * the structures, specifically U64, to an 8 byte boundary. */
#pragma pack(4)
#include "mpi2_type.h"
#include "mpi2.h"
#include "mpi2_cnfg.h"
#include "mpi2_init.h"
#include "mpi2_ioc.h"
#include "mpi2_sas.h"
#include "mpi2_tool.h"
#include "mpi2_targ.h"
#include "mpi2_ra.h"
#include "mpi2_raid.h"
#include "mpi2_hbd.h"
#include "iopiConfig.h"
#include "iopiMsg.h"
#pragma pack()

#include "scsi3.h"
#include "haliOs.h"
#include "pci.h"

#include "haliMfgConfig.h"

/* Dependency management */
#include "haliDependency.h"

#include "haliLists.h"
#include "haliList.h"
#include "haliIstwi.h"
#include "haliIstwiM.h"
#include "haliIstwiS.h"
#include "haliIstwiPkt.h"
#include "haliUart.h"
#include "haliUartLoLev.h"
#include "haliGpio.h"
#include "haliGpioPin.h"
#include "haliPsw.h"
#include "haliTachPWM.h"
#include "haliSgpio.h"

#include "fwHeader.h"

/* PCIe API files */
#include "haliPcie.h"
#include "haliPcieFmu.h"
#include "haliPcieMsg.h"
#include "haliPcieOp.h"

/* HAL SDK version information */
#include "haliLibRevision.h"

#include "haliFlash.h"
#include "haliFtValidate.h"
#include "haliArm.h"
#include "haliArmCache.h"
#include "haliInterrupt.h"
#include "haliTimer.h"
#include "haliCfgPgMgmt.h"
#include "haliMemory.h"
#include "haliRegsAccess.h"
#include "haliHealth.h"

#include "fwHealth.h"
#include "haliIntMemEcc.h"

/* Added as part of Initialization changes */
#include "haliPlatformInterface.h"

#include "haliLed.h"
#include "haliPost.h"

#include "oemPlatformCallback.h"
#include "oemAbsStore.h"
#include "haliSgx.h"

/* SDK UTILITY APIs */
#include "haliUtilities.h"

/* ADC API include file */
#include "haliADC.h"

/* VTMON API include file */
#include "haliVTMON.h"

/* VPD API */
#include "haliVpd.h"

/* SPI device access */
#include "haliSpiDevice.h"

/* Task Scheduler API */
#include "haliTaskScheduler.h"

/* Hardware workarounds */
#include "haliWorkarounds.h"

/* Management to ARM API */
#include "haliMgmtArmDoorbell.h"

/* Event Buffer */
#include "haliEventBuffer.h"

#endif  /* _HALI_API_H */
