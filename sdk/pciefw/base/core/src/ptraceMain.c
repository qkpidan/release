/***************************************************************************
 *                                                                         *
 *  (c) 2021-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  ptraceMain.c
 *          Title:  PTrace C file
 *     Programmer:  Joshua P. Sinykin/Mahantesh Chikkanaragund
 *  Creation Date:  March 9, 2021
 *
 *  Version History
 *  ---------------
 *
 *  Date       Who         Description
 *  --------   -------     -------------------------------------------------------
 *  11/20/24   SS          DCSG01822564: CSET port of DCSG01820898: Set additional fields
 *                         in PDI_PAGE_0 to return the correct PID for each PTrace block
 *  06/26/24   SS          DCSG01734595: Add APIs to retrieve PTrace block details
 *                         required by PTrace library
 *  02/15/24   SS          DCSG01646356: Update function prototypes for iopiMemCpy and
 *                         iopiMemSet as per latest PTrace library
 *  09/26/23   SS          DCSG01558971: Set Serial Number field in PDI_PAGE_0 
 *  09/24/23   SS          DCSG01558936: CSET port of DCSG01510078: Detect station
 *                         count based on Switch prop
 *  05/16/23   SS          DCSG01491398: CSET port of DCSG01478796: Use PTrace API
 *                         to retrieve HW revision
 *  04/04/23   SS          DCSG01467183: Add APIs to support Gang start/stop operation
 *  02/15/23   SS          DCSG01385692: Support additional fields in PDI_PAGE_0
 *                         for Atlas2 B0
 *  02/18/22   SS          DCSG01137292: Fix comments and return value of
 *                         pdiGetPtracePortInfo
 *  01/03/22   SS          DCSG01098280: Fix pdiGetPtracePortInfo to calculate
 *                         correct station number from PtraceIndex.
 *  10/25/21   MC          DCSG01067621: Update the pdiGetPtracePortInfo() API, and
 *                         add support to get port info in Base Mode. 
 *  05/06/21   MC          DCSG00938531: Removed unused function
 *  03/09/21   MC          DCSG00831326: Initial version of Viking support for Atlas.
 *
 *
 * Description
 * ------------
 *  This file contains helper functions and data types common to PTrace interaction
 *
 *-----------------------------------------------------------------------------
 */

#include "haliApi.h"
#include <stdarg.h>
#include "ptraceMain.h"
#include "ptraceDefs.h"
#include "ptraceDebug.h"
#include "pmgApi.h"
#include "pmgTypes.h"
#include "cliCore.h"


/* Buffer to hold PDI trace */
U8 gpdiformatBuffer[PTRACE_MAX_FORMAT_BUFFER_SIZE];

/* Pointer to PDI page 0 */
PDI_PAGE_0      *gPtrPdiPage0;


/**
*
* @Name:   pTraceInit()
*
* @Description:    This function initializes the PTrace lib Init().
*
* @param void
*
* @return result of command execution.
*
*****************************************************************************/
void pTraceInit(void)
{
    pdiInit();
}


/**
*
* @Name:   pdiConfigPageInit()
*
* @Description:    This function initializes the PDI page 0, this page contains
*                   identification information for device.
*
* @param PtrPtrPage0 - Pointer to buffer of type PDI_PAGE_0
*
*
* @return result of command execution.
*
* @note Function has multiple returns
*
*****************************************************************************/
PDI_STATUS pdiConfigPageInit(
    PDI_PAGE_0      **PtrPtrPage0
    )
{
    PDI_STATUS              retStatus;
    U32                     station = 0, pdiIndexIn, pdiIndexOut;
    U32                     pageSize;
    U8                      stnCount = 0;
    PMG_SWITCH_PROP         swProp;
    char                    ptraceNameIn[PDI_NAME_SIZE_BYTES], ptraceNameOut[PDI_NAME_SIZE_BYTES];
    U32                     portMaskDW;
    PMG_STATUS              status;
    U32                     version;
    U32                     serialNum;
    U32                     numPtrace = 0;
    PTRACE_VERSION_UNION    fwVer;
    PMG_PORT_MASK_T( enabledPorts );

    // Determine the Station count from Switch properties
    status = pmgiQuerySwitchProp( &swProp );
    if ( status != PMG_STATUS_SUCCESS )
    {
        return PDI_STATUS_ACCESS_FAILURE;
    }

    stnCount = swProp.StnCount;

    pageSize = sizeof(PDI_PAGE_0) + (((stnCount * 2) - 1) * sizeof(PDI_PTRACE_PROP));
    gPtrPdiPage0 = (PDI_PAGE_0*)haliMalloc(0, pageSize);
    if (gPtrPdiPage0)
    {
        memset(gPtrPdiPage0, 0, pageSize);
        gPtrPdiPage0->PageNumber = 0;
        gPtrPdiPage0->Version = 0;

        fwVer.Struct.Major = PTRACE_VERSION_MAJOR;
        fwVer.Struct.Minor = PTRACE_VERSION_MINOR;
        fwVer.Struct.Unit  = PTRACE_VERSION_UNIT;
        fwVer.Struct.Dev   = PTRACE_VERSION_DEV;

        gPtrPdiPage0->MinimumVersion = fwVer.DWord;
        gPtrPdiPage0->CurrentVersion = fwVer.DWord;

        /* Ptrace count is derived from the number of stations.
           Each station contains 2 PTrace blocks, PtraceIn and PtraceOut */
        gPtrPdiPage0->PTraceCount = stnCount * 2;
        gPtrPdiPage0->PageSizeBytes = pageSize;

        gPtrPdiPage0->MaxUartBlockSend = PTRACE_VALUE_16_BYTE_BOUNDARY;
        gPtrPdiPage0->MaxBinaryBlockSend = PTRACE_VALUE_16_BYTE_BOUNDARY;
        gPtrPdiPage0->MaxUartBlockReceive = PTRACE_VALUE_16_BYTE_BOUNDARY;
        gPtrPdiPage0->MaxBinaryBlockReceive = PTRACE_VALUE_16_BYTE_BOUNDARY;

        /* Get the PTrace version */
        retStatus = pdiGetPtraceVersion( &version );
        if ( retStatus != PDI_STATUS_SUCCESS )
        {
            haliFree( gPtrPdiPage0 );
            gPtrPdiPage0 = NULL;
            return retStatus;
        }

        gPtrPdiPage0->CurrentUartReceive.Modify = 0;
        gPtrPdiPage0->CurrentUartReceive.CipherBlockCount = PTRACE_VALUE_16_BYTE_BOUNDARY;
        gPtrPdiPage0->CurrentBinaryReceive.Modify = 0;
        gPtrPdiPage0->CurrentBinaryReceive.CipherBlockCount = PTRACE_VALUE_16_BYTE_BOUNDARY;

        gPtrPdiPage0->DeviceFlags.Bits.ModifyDeviceName = 0;
        gPtrPdiPage0->DeviceFlags.Bits.ModifyKeepAliveInterval = 0;
        gPtrPdiPage0->DeviceFlags.Bits.PlaintextSupported = 1;
        gPtrPdiPage0->DeviceFlags.Bits.P384Supported = 0;
        gPtrPdiPage0->DeviceFlags.Bits.AesGcm256Supported = 0;
        gPtrPdiPage0->DeviceFlags.Bits.BufferReadAllowed = 0;
        gPtrPdiPage0->DeviceFlags.Bits.ChangeCaptureTlbHeader = 0;
        gPtrPdiPage0->DeviceFlags.Bits.NullUsernameAllowed = 1;
        gPtrPdiPage0->DeviceFlags.Bits.NullPasswordAllowed = 1;

        gPtrPdiPage0->KeepAliveInterval = 0xFF;
        gPtrPdiPage0->PageSupportBitmap[0] = 0x0005;

        serialNum = haliRegsAccessGetDeviceSerialNum();
        sprintf((char *)gPtrPdiPage0->SerialNumber, "%08X", serialNum);

        memcpy(gPtrPdiPage0->DeviceModel, PTRACE_DEVICE_MODEL, PTRACE_DEVICE_MODEL_LEN);
        gPtrPdiPage0->DeviceModel[PTRACE_DEVICE_MODEL_LEN] = '\0';

        memcpy(gPtrPdiPage0->DeviceName, PTRACE_DEVICE_NAME, PTRACE_DEVICE_NAME_LEN);
        gPtrPdiPage0->DeviceName[PTRACE_DEVICE_NAME_LEN] = '\0';

        /* Get enabled ports into mask bitmap */
        status = pmgiGetPortMask( PMG_PORT_MASK_FILTER_ENABLED, enabledPorts );
        if ( status != PMG_STATUS_SUCCESS )
        {
            haliFree( gPtrPdiPage0 );
            gPtrPdiPage0 = NULL;
            return PDI_STATUS_ACCESS_FAILURE;
        }

        /* Populate the Ptrace HW blocks for each station. */
        for (station = 0; station < PMG_MAX_STN; station++)
        {
            /* Skip disabled stations */
            if (! (swProp.StnMask & (1 << station)) )
                continue;

            /* Each Atlas2 station contains one PtraceIn block and one PtraceOut block.
             * An even numbered PtraceIndex corresponds to the PtraceIn block and odd
             * numbered PtraceIndex corresponds to the PtraceOut block within a station.
             *         Eg: 0 -> PtraceIn block in Station 0,
             *             1 -> PtraceOut block in Station 0,
             *             2 -> PtraceIn block in Station 1,
             *             3 -> PtraceOut block in Station 1, and so on. */
            pdiIndexIn = numPtrace;
            pdiIndexOut = numPtrace + 1;
    
            memset(ptraceNameIn, 0, sizeof(ptraceNameIn));
            memset(ptraceNameOut, 0, sizeof(ptraceNameOut));

            sprintf(ptraceNameIn, "PTrace %2d In", station);
            ptraceNameIn[PTRACE_NAME_IN_LEN] = '\0';

            sprintf(ptraceNameOut, "PTrace %2d Out", station);
            ptraceNameOut[PTRACE_NAME_OUT_LEN] = '\0';

            gPtrPdiPage0->Ptrace[pdiIndexIn].Prop.PtraceFlags.Dword = 0;
            memcpy(gPtrPdiPage0->Ptrace[pdiIndexIn].Prop.PTraceName, ptraceNameIn, PTRACE_NAME_IN_LEN + 1);

            gPtrPdiPage0->Ptrace[pdiIndexOut].Prop.PtraceFlags.Dword = 0;
            memcpy(gPtrPdiPage0->Ptrace[pdiIndexOut].Prop.PTraceName, ptraceNameOut, PTRACE_NAME_OUT_LEN + 1);

            portMaskDW = PMG_PORT_MASK_GET_DW(enabledPorts, station / 2);
            if ( (station % 2) == 1 )
            {
                gPtrPdiPage0->Ptrace[pdiIndexIn].Prop.PortBitmap = (portMaskDW >> 16) & 0xFFFF;
                gPtrPdiPage0->Ptrace[pdiIndexOut].Prop.PortBitmap = (portMaskDW >> 16) & 0xFFFF;
            }
            else
            {
                gPtrPdiPage0->Ptrace[pdiIndexIn].Prop.PortBitmap = (portMaskDW) & 0xFFFF;
                gPtrPdiPage0->Ptrace[pdiIndexOut].Prop.PortBitmap = (portMaskDW) & 0xFFFF;
            }

            gPtrPdiPage0->Ptrace[pdiIndexIn].Prop.PtraceFlags.Bits.HwRev = version;
            gPtrPdiPage0->Ptrace[pdiIndexOut].Prop.PtraceFlags.Bits.HwRev = version;

            gPtrPdiPage0->Ptrace[pdiIndexIn].Prop.Station = station;
            gPtrPdiPage0->Ptrace[pdiIndexIn].Prop.PID = station * 2;
            gPtrPdiPage0->Ptrace[pdiIndexIn].Prop.TID = pdiGetPtraceTrigOutIndex(pdiIndexIn);
            gPtrPdiPage0->Ptrace[pdiIndexIn].Prop.BaseAddress = pdiGetPtraceBaseAddress(pdiIndexIn);
            gPtrPdiPage0->Ptrace[pdiIndexIn].Prop.NumberOfLanes = 16;

            gPtrPdiPage0->Ptrace[pdiIndexOut].Prop.Station = station;
            gPtrPdiPage0->Ptrace[pdiIndexOut].Prop.PID = (station * 2) + 1;
            gPtrPdiPage0->Ptrace[pdiIndexOut].Prop.TID = pdiGetPtraceTrigOutIndex(pdiIndexOut);
            gPtrPdiPage0->Ptrace[pdiIndexOut].Prop.BaseAddress = pdiGetPtraceBaseAddress(pdiIndexOut);
            gPtrPdiPage0->Ptrace[pdiIndexOut].Prop.NumberOfLanes = 16;

            numPtrace += 2;
        }

        *PtrPtrPage0 = gPtrPdiPage0;
    }
    else
    {
        return PDI_STATUS_ACCESS_FAILURE;
    }

    /* Set Trace for PDI */
    haliTraceUpdateTraceMask(HALI_PRINT_SUBSYS_PDI, PDI_TRACE_MASK_GENERAL);

    return PDI_STATUS_SUCCESS;
}


/**
*
* @Name:   ptraceVikingAddressCheck()
*
* @Description:    This function verifies if the given address belongs to
*                   viking or not.
*
* @param Address - Variable that holds the address
*
* @return result of command execution.
*
*****************************************************************************/
BOOL ptraceVikingAddressCheck(
    U32     Address
    )
{
    BOOL    retVal = FALSE;
    U32     testVal = 0;
    U32     pexBaseAddr = 0;

    pexBaseAddr = haliGetPexRegBaseAddr();

    /* The given address should contain PEX Register Base Address + PEX Stn Start address */
    if ( (Address & (pexBaseAddr + PEX_STATION_START_ADDR)) != 0)
    {
        /* Check for value of 0 to 8 in next byte
           Station 0: Start offset is 0x0010_0000,
           Station 8: Start offset is 0x0018_0000
         */
        testVal = (Address & (0x000F0000)) >> 16;
        if (testVal <= 0x8)
        {
            /* Check for PTraceIn or PTraceOut offset in the given address.
               PTraceIn: Start offset is stnBase + 0x4000
               PTraceOut: Start offset is stnBase + 0x5000
             */
            testVal = (Address & (0x0000F000)) >> 12;
            if ((testVal == 0x4) || (testVal == 0x5))
            {
                testVal = (Address & (0x00000FFF));
                if (testVal <= PTRACE_CONTROL_REG_ADDR_RANGE_MAX)
                {
                    /* Below are the reserved PTrace registers as per the G5PEX_r1.4 */
                    if ((testVal == 0x001C) ||
                        (testVal == 0x0048) ||
                        (testVal == 0x004C) ||
                        (testVal == 0x0068) ||
                        (testVal == 0x006C) ||
                        (testVal == 0x0084) ||
                        (testVal == 0x008C) ||
                        (testVal == 0x0144) ||
                        (testVal == 0x014C) ||
                        (testVal == 0x015C) ||
                        (testVal == 0x0178) ||
                        (testVal == 0x017C) ||
                        ((testVal >= 0x0188) && (testVal <= 0x01FC)))
                    {
                        retVal = FALSE;
                    }
                    else
                    {
                        retVal = TRUE;
                    }
                }
                else
                {
                    retVal = FALSE;
                }
            }
        }
    }

    return retVal;
}


/**
*
* @Name:   pdiRegisterAccess()
*
* @Description:    This function is a simple read/write interface, targeting either
*                   Viking registers, Viking Rx Capture registers or Viking Tx Capture
*                   registers.
*
* @param PtrBuffer - Pointer to buffer. This buffer contains the data to be
*                       written or read to register.
* @param PtrRegisters - Pointer to register address.
* @param Length - Length in bytes to read/write.
* @param IsWrite - FALSE = read registers, TRUE = write registers
*
* @return result of command execution.
*
* @note Function has multiple returns
*
*****************************************************************************/
PDI_STATUS pdiRegisterAccess(
    void    *PtrBuffer,
    void    *PtrRegisters,
    U32     Length,
    BOOL    IsWrite
    )
{
    U32     *ptrReg = (U32*)PtrRegisters;
    U32     *ptrBuffer = (U32*)PtrBuffer;
    U32     index = 0;

    /* Length should be in multiples of DWORD */
    if ((Length & 0x03) != 0)
    {
        return PDI_STATUS_ACCESS_FAILURE;
    }

    for (index = 0; index < (Length/sizeof(U32)); index++)
    {
        if (ptraceVikingAddressCheck((U32)ptrReg) == TRUE)
        {
            if (IsWrite)
            {
                /* Write 32-bit data */
                *((PU32)ptrReg) = ptrBuffer[index];
            }
            else
            {
                ptrBuffer[index] = *(ptrReg);
            }
        }
        else
        {
            return PDI_STATUS_ACCESS_FAILURE;
        }
        ptrReg = ptrReg + 1;
    }

    return PDI_STATUS_SUCCESS;
}

/**
 * @Name:   pdiRegisterRMW()
 *
 * @Description:    Interface function to allow Ptrace component
 *                  to modify select bits in hardware registers
 *
 * @param PtrRegister - Register Address to access
 * @param BitMask - Dword with 1s in bit positions to be modified
 * @param BitValues - Dword containing new setting for bits specified
 *                    in BitMask.
 *
 * @return PDI_STATUS PDI_STATUS_SUCCESS if successful
 *                    PDI_STATUS_ACCESS_FAILURE if memory access failed
 *
 * @note Function has multiple returns
 *
 */
PDI_STATUS pdiRegisterRMW(
    void *PtrRegister,
    U32 BitMask,
    U32 BitValues
    )
{
    U32     *ptrReg = (U32 *)PtrRegister;
    U32     regVal;

    if (ptraceVikingAddressCheck((U32)ptrReg) == FALSE)
    {
      return PDI_STATUS_ACCESS_FAILURE;
    }

    regVal = *(ptrReg);
    regVal &= ~BitMask;
    regVal |= BitValues;
    *((PU32)ptrReg) = regVal;

    return PDI_STATUS_SUCCESS;
}

/**
 * @Name:   pdiSetExternalCaptureControl()
 *
 * @Description:    Interface function to set the external PTrace capture
 *                  control registers to initiate a trace start/stop.
 *
 * @param Action - Action to be performed (refer enum IPAL_SS_ACTION)
 * @param ActionBitmap - Bit map containing Ptrace indices for which the
 *                       Action needs to be performed.
 *
 */
void pdiSetExternalCaptureControl(
    U32 Action,
    U32 ActionBitmap
    )
{
    U32 checkMask = 1;
    U32 writeMask = 1;
    U16 ingressBitmap = 0, egressBitmap = 0;
    U32 ptraceIndex;
    U32 regVal = 0;

    for ( ptraceIndex = 0; ptraceIndex < gPtrPdiPage0->PTraceCount; ptraceIndex++ )
    {
        // Each set bit in the ActionBitmap corresponds to the
        // PTrace index on which the action needs to be performed.
        if ( (checkMask & ActionBitmap) != 0 )
        {
            // Odd numbered index corresponds to PTrace egress block
            // and even numbered index to PTrace ingress block.
            if ( ptraceIndex % 2 )
            {
                egressBitmap |= writeMask;
            }
            else
            {
                ingressBitmap |= writeMask;
            }
        }

        checkMask = ( checkMask << 1 );

        if ( ptraceIndex % 2 )
        {
            writeMask = ( writeMask << 1 );
        }
    }

    /* First clear the start and stop control registers */
    haliRegsAccessSetPcieTraceCaptureControl( regVal, TRUE );
    haliRegsAccessSetPcieTraceCaptureControl( regVal, FALSE );


    /* Global PCIe trace capture control register */
    /* Bits [8:0] -> Ingress bit map */
    /* Bits [24:16] -> Egress bit map */
    ingressBitmap &= PTRACE_GLOBAL_CAPTURE_CONTROL_REG_MASK;
    egressBitmap  &= PTRACE_GLOBAL_CAPTURE_CONTROL_REG_MASK;
    regVal = ( egressBitmap << PTRACE_GLOBAL_CAPTURE_CONTROL_REG_EGRESS_SHIFT ) | ingressBitmap;

    switch (Action)
    {
        case 0: // IPAL_SS_ACTION_STOP
        case 2: // IPAL_SS_ACTION_TRIG_STOP
            haliRegsAccessSetPcieTraceCaptureControl( regVal, FALSE );
            break;
        case 1: // IPAL_SS_ACTION_START
            haliRegsAccessSetPcieTraceCaptureControl( regVal, TRUE );
            break;
        default:
            break;
    }

    return;
}

/**
 * @Name:           pdiGetPtraceStationIndex()
 *
 * @Description:    Get the PEX station index for a given ptrace index.
 *
 * @param PtraceIndex - Index of the Ptrace block
 *
 * @return U32      Station number of this Ptrace block
 */
U32 pdiGetPtraceStationIndex(U32 PtraceIndex)
{
    return gPtrPdiPage0->Ptrace[PtraceIndex].Prop.Station;
}

/**
 * @Name:           pdiGetPtraceType()
 *
 * @Description:    Determine the PTrace type for a Ptrace block.
 *
 * @param PtraceIndex - Index of the Ptrace block
 *
 * @return U32      0 = Ingress, 1 = Egress
 */
U32 pdiGetPtraceType(U32 PtraceIndex)
{
    U32 ptraceType;

    if ( !(PtraceIndex % 2) )
    {
        ptraceType = 0;
    }
    else
    {
        ptraceType = 1;
    }

    return ptraceType;
}

/**
 * @Name:           pdiGetPtraceTrigOutIndex()
 *
 * @Description:    Determine the TriggerOut index for a Ptrace block.
 *
 * @param PtraceIndex - Index of the Ptrace block
 *
 * @return U32 TriggerOut index of this Ptrace block
 */
U32 pdiGetPtraceTrigOutIndex(U32 PtraceIndex)
{
    U32 ptraceTrigOutIndex;
    U8 station;

    station = pdiGetPtraceStationIndex(PtraceIndex);

    /*
     * PTrace trigger index is based on the type and station index.
     * Trigger index for Ingress blocks range from 0 to 8, for egress
     * blocks it ranges from 9 to 17.
     */
    if ( !(PtraceIndex % 2) )
    {
        ptraceTrigOutIndex = station;
    }
    else
    {
        ptraceTrigOutIndex = 9 + station;
    }

    return ptraceTrigOutIndex;
}

/**
*
* @Name:   pdiGetPtraceBaseAddress()
*
* @Description:    Determine the base address for every PTrace HW block instance.
*
* @param PtraceIndex - Index of the Ptrace block
*
* @return U32 Base Address of this Ptrace block.
*
* @note Function has multiple returns
*
*****************************************************************************/
U32  pdiGetPtraceBaseAddress(
    U32     PtraceIndex
    )
{
    U32     retVal = 0;
    U8      stnNum = 0;
    U32     pexBaseAddr = 0;

    /* Validate the PtraceIndex. Each station has a Ptrace IN and Ptrace OUT */
    if (PtraceIndex > (PMG_MAX_STN * 2))
    {
        return retVal;
    }

    /* Find the station number based on the PtraceIndex */
    stnNum = pdiGetPtraceStationIndex(PtraceIndex);

    pexBaseAddr = haliGetPexRegBaseAddr();

    if ((PtraceIndex % 2) == 0)
    {
        /* Return the Ptrace IN address for the given station */
        retVal = pexBaseAddr + PEX_STATION_START_ADDR + (PEX_STATION_SIZE * stnNum) + PEX_STATION_PTRACE_IN_ADDR;
    }
    else
    {
        /* Return the Ptrace OUT address for the given station */
        retVal = pexBaseAddr + PEX_STATION_START_ADDR + (PEX_STATION_SIZE * stnNum) + PEX_STATION_PTRACE_OUT_ADDR;
    }

    return retVal;
}


/**
*
* @Name:   pdiConfigPageRead()
*
* @Description:    Return a pointer to the specified PDI Page data.
*
* @param PageNum - Page number to read.
* @param PtrPtrPage - On success returns the requested page information.
*
* @return PDI_STATUS PDI_STATUS_SUCCESS If the requested page is found.
*                    PDI_STATUS_ACCESS_FAILURE If the requested page is not found.
*
*****************************************************************************/
PDI_STATUS pdiConfigPageRead(
    U32             PageNum,
    PDI_PAGE_DATA   **PtrPtrPage
    )
{
    PDI_STATUS retVal = PDI_STATUS_SUCCESS;

    switch (PageNum)
    {
        case 0:
        {
            /**
            * Currently only Page 0 is needed from the API. Page 2 contains all internal
            * data to the viking component.
            */
            *PtrPtrPage = (PDI_PAGE_DATA *)gPtrPdiPage0;
            break;
        }
        default:
        {
            retVal = PDI_STATUS_ACCESS_FAILURE;
            break;
        }
    }

    return retVal;
}


/**
*
* @Name:   pdiConfigPageWrite()
*
* @Description:    This function is to modify the PDI page.
*                   Note: Currently modifying the page is not supported.
*
* @param PageNum - PDI page number.
* @param PtrPage - Pointer to buffer that holds the page.
*
* @return result of command execution.
*
*****************************************************************************/
PDI_STATUS pdiConfigPageWrite(
    U32             PageNum,
    PDI_PAGE_DATA   *PtrPage
    )
{
    /*temporarily do not support changing Pages*/
    return PDI_STATUS_ACCESS_FAILURE;
}


/**
* @Name:    pdiGetPtracePortInfo()
*
* @Description: This function gathers Port info from HW blocks other than Ptrace.
*                   Ptrace needs to provide info about port width, speed and
*                   lane reversal status when sending data to host. This
*                   information is not available in the Ptrace HW block.
*                   This function accesses that information on the current hardware
*                   and returns it in the relevant structure.
*
* @param PtraceIndex - Index of the Ptrace block. Each Atlas2 station contains one
*                      PtraceIn block and one PtraceOut block. An even numbered
*                      PtraceIndex corresponds to the PtraceIn block and odd numbered
*                      PtraceIndex corresponds to the PtraceOut block within a station.
*                      Eg: 0 -> PtraceIn block in Station 0,
*                          1 -> PtraceOut block in Station 0,
*                          2 -> PtraceIn block in Station 1,
*                          3 -> PtraceOut block in Station 1, and so on.
*
* @param CapCfg - Value from the CaptureConfigRegister. Use data in
*                   CapPortSel field to help fidure out which port we need info for.
*
* @param PtrPortInfo Pointer to a PDI_PORT_INFO structure.
*                       This function should fill in the LaneReversal, NegitiatedWidth and
*                       NegotiatedSpeed values.
*
* @return PDI_STATUS PDI_STATUS_SUCCESS if data was filled in,
*                    PDI_STATUS_ACCESS_FAILURE if failed to retrieve port info.                  
*
*****************************************************************************/
PDI_STATUS pdiGetPtracePortInfo(
    U32                 PtraceIndex,
    U32                 CapCfg,
    PDI_PORT_INFO       *PtrPortInfo
    )
{
    U16                 numlanesCaptured = 0;
    U16                 phyPortNum = 0;
    PMG_SW_PORT_PROP    portProp;
    PMG_STATUS          status = PMG_STATUS_SUCCESS;
    U8                  maxLinkWidth = 0, maxLinkSpeed = 0;
    U8                  negLinkSpeed = 0, negLinkWidth = 0;
    U8                  stnNum = 0;
    PDI_STATUS          retVal = PDI_STATUS_SUCCESS;


    if (PtrPortInfo != NULL)
    {
        /* Zero-out PortInfo parameters */ 
        PtrPortInfo->LaneReversal = 0;
        PtrPortInfo->NegotiatedWidth = 0;
        PtrPortInfo->NegotiatedSpeed = 0;
        PtrPortInfo->CapturedWidth = 0;
    }

    /* Read bits 8 - 11 (CapPortSel) from the Capture Config register.
       CapPortSel:
       Determines which port to capture. Valid values are 0 to 15. Ports are
       numbered such that the lowest numbered lane associated with the port
       is the port number. A 16-lane port is always port 0, 8-lane ports can be
       port 0 or port 8, 4-lane ports can be port 0, port 4, port 8, or port 12, 2
       lane ports can be any even number from 0 to 14. 1-lane ports, if
       supported, can have any number from 0 to 15.
     */
    numlanesCaptured = (CapCfg & 0xF00) >> 8;

    /* Find the station number based on PtraceIndex */
    stnNum = pdiGetPtraceStationIndex(PtraceIndex);

    /* Calcuate the physical port number from the station number & station port number */
    phyPortNum = (stnNum * MAX_LANES_PER_STN) + numlanesCaptured;

    /* Get the port information related to link width/speed */
    if (pmgiGetOperatingMode() == PMG_SW_MODE_SMART_SWITCH)
    {
        status = pmgiQueryPortProp(phyPortNum, &portProp);
        if (status == PMG_STATUS_SUCCESS)
        {
            if (PtrPortInfo != NULL)
            {
                PtrPortInfo->LaneReversal = 0;
                PtrPortInfo->NegotiatedWidth = portProp.Pcie.LinkWidth;
                PtrPortInfo->NegotiatedSpeed = portProp.Pcie.LinkSpeed;
                PtrPortInfo->CapturedWidth = portProp.Pcie.MaxLinkWidth;
            }
        }
    }
    else
    {
        status = pmgiBswQueryPortLinkCap(phyPortNum,
                                        &maxLinkWidth,
                                        &maxLinkSpeed,
                                        &negLinkWidth,
                                        &negLinkSpeed);
        if (status == PMG_STATUS_SUCCESS)
        {
            if (PtrPortInfo != NULL)
            {
                PtrPortInfo->LaneReversal = 0;
                PtrPortInfo->NegotiatedWidth = negLinkWidth;
                PtrPortInfo->NegotiatedSpeed = negLinkSpeed;
                PtrPortInfo->CapturedWidth = maxLinkWidth;
            }
        }
    }

    if (status != PMG_STATUS_SUCCESS)
    {
        retVal = PDI_STATUS_ACCESS_FAILURE;
    }

    return retVal;
}


/**
*
* @Name:   pdiUartLock()
*
* @Description:    This function is used to get exclusive access to UART
*                   until it is finished making pdiPrintf() calls.
*                  Note: The UART lock is not required in Atlas because
*                  the UART CLI implmentation is such that untill the
*                  current command execution is complete, it won't read
*                  any other key stroke. That means, it is guaranteed to
*                  have exclusive access for the command that is running.
*
* @param LockUart - TRUE if PDI needs to own the UART, FALSE if UART output
*                   may be interrupted.
*
* @return result of command execution.
*
*****************************************************************************/
void pdiUartLock(
    BOOL    LockUart
    )
{
    /* UART lock is not required in Atlas.
       The Ptrace library looks for definition for this function, keeping this
       dummy function just to avoid the compilation error.
     */
}

#ifdef PTRACE_DEBUG
/**
*
* @Name:   pdiTracePrint0()
*
* @Description:    This function prints the string associated with PdiIndex to
*                   the trace buffer.
*
* @param PdiIndex - Index into gPdiDbgString[].
*
* @return result of command execution.
*
*****************************************************************************/
PDI_STATUS pdiTracePrint0(
    U32     PdiIndex
    )
{
    haliTracePrint0(HALI_TRACE_SEVERITY_DEBUG,
                    PDI_TRACE_MASK_GENERAL,
                    HALI_PRINT_SUBSYS_PDI,
                    PdiIndex);

    return PDI_STATUS_SUCCESS;
}


/**
*
* @Name:   pdiTracePrint1()
*
* @Description:    This function print the formatted print string with associated
*                   argument to the trace buffer.
*
* @param PdiIndex - Index into gPdiDbgString[].
*
* @return result of command execution.
*
*****************************************************************************/
PDI_STATUS pdiTracePrint1(
    U32     PdiIndex,
    U32     Arg0
    )
{
    haliTracePrint1(HALI_TRACE_SEVERITY_DEBUG,
                    PDI_TRACE_MASK_GENERAL,
                    HALI_PRINT_SUBSYS_PDI,
                    PdiIndex,
                    Arg0);

    return PDI_STATUS_SUCCESS;
}


/**
*
* @Name:   pdiTracePrint2()
*
* @Description:    This function print the formatted print string with associated
*                   arguments to the trace buffer.
*
* @param PtrFormat - C compatible format string .
*
* @return result of command execution.
*
*****************************************************************************/
PDI_STATUS pdiTracePrint2(
    U32     PdiIndex,
    U32     Arg0,
    U32     Arg1
    )
{
    haliTracePrint2(HALI_TRACE_SEVERITY_DEBUG,
                    PDI_TRACE_MASK_GENERAL,
                    HALI_PRINT_SUBSYS_PDI,
                    PdiIndex,
                    Arg0,
                    Arg1);

    return PDI_STATUS_SUCCESS;
}


/**
*
* @Name:   pdiTracePrint3()
*
* @Description:    This function print the formatted print string with associated
*                   arguments to the trace buffer.
*
* @param PtrFormat - C compatible format string .
*
* @return result of command execution.
*
*****************************************************************************/
PDI_STATUS pdiTracePrint3(
    U32     PdiIndex,
    U32     Arg0,
    U32     Arg1,
    U32     Arg2
    )
{
    haliTracePrint3(HALI_TRACE_SEVERITY_DEBUG,
                    PDI_TRACE_MASK_GENERAL,
                    HALI_PRINT_SUBSYS_PDI,
                    PdiIndex,
                    Arg0,
                    Arg1,
                    Arg2);

    return PDI_STATUS_SUCCESS;
}


/**
*
* @Name:   pdiTracePrint4()
*
* @Description:    This function print the formatted print string with associated
*                   arguments to the trace buffer.
*
* @param PtrFormat - C compatible format string .
*
* @return result of command execution.
*
*****************************************************************************/
PDI_STATUS pdiTracePrint4(
    U32     PdiIndex,
    U32     Arg0,
    U32     Arg1,
    U32     Arg2,
    U32     Arg3
    )
{
    haliTracePrint4(HALI_TRACE_SEVERITY_DEBUG,
                    PDI_TRACE_MASK_GENERAL,
                    HALI_PRINT_SUBSYS_PDI,
                    PdiIndex,
                    Arg0,
                    Arg1,
                    Arg2,
                    Arg3);

    return PDI_STATUS_SUCCESS;
}

#else

PDI_STATUS pdiTracePrint0(U32 PdiIndex)
{
    return PDI_STATUS_SUCCESS;
}

PDI_STATUS pdiTracePrint1(U32 PdiIndex, U32 Arg0)
{
    return PDI_STATUS_SUCCESS;
}

PDI_STATUS pdiTracePrint2(U32 PdiIndex, U32 Arg0, U32 Arg1)
{
    return PDI_STATUS_SUCCESS;
}

PDI_STATUS pdiTracePrint3(U32 PdiIndex, U32 Arg0, U32 Arg1, U32 Arg2)
{
    return PDI_STATUS_SUCCESS;
}

PDI_STATUS pdiTracePrint4(U32 PdiIndex, U32 Arg0, U32 Arg1, U32 Arg2, U32 Arg3)
{
    return PDI_STATUS_SUCCESS;
}

#endif

/**
*
* @Name:   pdiPrintf()
*
* @Description:    This function is used transfers PDI prints to UART function .
*
* @param PtrFormat - C compatible format string .
*
* @return result of command execution.
*
*****************************************************************************/
void pdiPrintf(
    const char* PtrFormat,
    ...
    )
{
    va_list     ap;


    if (!PtrFormat)
    {
        return;
    }

    va_start(ap, PtrFormat);
    vsprintf((char *)gpdiformatBuffer, PtrFormat, ap);
    va_end(ap);

    printf("%s \r\n", (char *)gpdiformatBuffer);
}


/**
*
* @Name:   iopiMemMalloc()
*
* @Description:    This function allocates buffer for responses.
*
* @param ReqSize - Variable to hold the size of the buffer.
* @param MemFlag - Flag indicating memory properties.
*
* @return result of command execution.
*
*****************************************************************************/
void * iopiMemMalloc(
    U32     ReqSize,
    U32     MemFlag
    )
{
    return( haliMalloc(MemFlag, ReqSize));
}


/**
*
* @Name:   iopiMemFree()
*
* @Description:    This function free's the buffer.
*
* @param Ptr - Buffer to be freed.
*
* @return result of command execution.
*
*****************************************************************************/
void iopiMemFree(
    void    *Ptr
    )
{
    haliFree(Ptr);
}


/**
*
* @Name:   iopiMemCpy()
*
* @Description:    Wrapper around standard memcpy() routine.
*
* @param PtrDest - Pointer to destination memory buffer
* @param PtrSrc - Pointer to source memory buffer
* @param Len - Number of bytes to copy
*
* @return result of command execution.
*
*****************************************************************************/
void *iopiMemCpy(
    void        *PtrDest,
    const void  *PtrSrc,
    U32         Len
    )
{
    haliMemcpy(PtrDest, PtrSrc, Len);
    return PtrDest;
}


/**
*
* @Name:   iopiMemSet()
*
* @Description:    Wrapper around standard memset() routine
*
* @param Ptr1 - Pointer to memory buffer to initialize
* @param Var - Byte value used to initialize the momory
* @param Len - Number of bytes to initialize
*
* @return result of command execution.
*
*****************************************************************************/
void *iopiMemSet(
    void    *Ptr1,
    U32     Var,
    U32     Len
    )
{
    return (memset(Ptr1, Var, Len));
}


/******************************************************************************
*
* @Name:   pdiGetTraceString()
*
* @Description:  This function allows caller to get a PDI trace
*                string for given string index.
*
* @param  StringIndex - trace string index
*
* @return char * - Pointer to trace string for given string index.
*
*****************************************************************************/
char * pdiGetTraceString(
    U16     StringIndex
)
{
    char * fmtString = NULL;


    if (StringIndex <= PTRACE_DBG_STR_MAX_INDEX)
    {
        fmtString = (char *)gPtraceDbgStrings[StringIndex];
    }

    return fmtString;
}


/******************************************************************************
*
* @Name:   pdiGetMaxTraceStrings()
*
* @Description:  This function returns the max number of PDI trace strings.
*
* @return  U32 - Max number of PDI trace strings.
*
*****************************************************************************/
U32 pdiGetMaxTraceStrings(
    void
)
{
    return PTRACE_DBG_STR_MAX_INDEX;
}
