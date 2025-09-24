/***************************************************************************
 *                                                                         *
 *  (c) 2015-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  cliMisc.c
 *          Title: Command Line Interface - Miscellaneous CLI commands.
 *     Programmer:  Shameer Puthalan
 *  Creation Date:  June 15, 2009
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  03/23/23  LT   DCSG01453749: Add parameter check for "multi/envppc" set option
 *  03/22/23  PT   DCSG01452742: Removed SMM interface test code
 *  12/05/22  PT   DCSG01314154: Added interface for testing SMM IPC
 *  04/21/22  ASV  DCSG01186571: Fix invalid number of parameters for fan command
 *  03/08/22  RS   DCSG01156506: Coverity fixes.
 *  01/21/22  VP   DCSG01122035: Update CLI cmds for argument validation
 *  08/23/21  AKH  DCSG00922714: Fix IO Read/Write operations.
 *  07/20/21  LT   DCSG00996404: Remove the "NA" value for PWM set/toggle operation
 *  06/11/21  LT   DCSG00352495: CSET DCSG00966221: Fix Fan control return value
 *  05/22/20  JY   DCSG00218477: Modified cliFanControl help text
 *  06/17/19  SAN  PEXSW-1259: Fix potential uninitialzed handle accessed
 *  04/24/19  PRV  PEXSW-1112: Fix CID 13870 Unchecked return value
 *  04/01/19  PS   PEXSW-1017: Fix Coverity CID 22389: Wrong size of argument
 *  03/11/19  HS   PEXSW-975: Resolve Coverity 22404, 22416, 22342
 *  03/05/19  PU   PEXSW-537: Return help info for sysdma if invalid number
 *                            of arguments
 *  01/25/19  PU   PEXSW-537: Add Support CLI Command for SysDMA Request
 *  10/11/18  SP   PEXSW-532: Added input validation for "fan" CLI
 *  11/18/16  JM   SCGCQ01204610: Uncomment fan code related to Tachometer
 *  07/07/16  KAM  SCGCQ01044003: Commented out fan related code
 *  03/28/16  BP   SCGCQ01046330: Removed #include cliSas.h
 *  02/24/15  KAM  Initial version for Tiger based on Cub
 *
 *
 * Description
 * ------------
 *  This file defines all CLI commands and function that does not fall
 *  to any specific category.
 *
 *-----------------------------------------------------------------------------
 */

#include "haliApi.h"
#include "fileStructure.h"
#include "cliCore.h"
#include "cliCommon.h"
#include "cliPlatform.h"
#include "oemPlatform.h"
#include "cliMisc.h"
#include "haliPcie.h"
#include "shaliSmmFwShimApi.h"

/*CLI Misc commands*/
const CLI_CMD_INFO gCliCmdFan   =   {
                                "fan",
                                "    Control fan             fan set duty|rate|polarity|mult|envppc <Value(D)>\r\n"
                                "                            <ID(D)>\r\n"
                                "    Read fan setting        fan get duty|rate|polarity|rpm|mult|envppc <ID(D)>\r\n"
                                "    Toggle fan polarity     fan toggle polarity <ID(D)>\r\n"
                                "      - Valid <ID> values are 0 - 1 for duty|rate|polarity\r\n"
                                "      - Valid <ID> values are 0 - 3 for rpm|mult|envppc\r\n"
                                "      - Valid <rate> values are 1 - 254 for set operation\r\n"
                                "      - Valid <envppc> values are 1 - 3 for set operation\r\n"
                                "      - Valid <mult> values are 0 - 3(raw/1 pulse/2 pulses/3 pulses) for set operation\r\n\n",
                                3,
                                4,
                                cliFanControl
                            };


const CLI_CMD_INFO gCliCmdFauLt =   {
                                "fauLt",
                                "    Fault the firmware      fauLt\r\n"
                                "    with code 0x55AA\r\n\n",
                                0,
                                0,
                                cliFaultFirmware
                            };

const CLI_CMD_INFO gCliCmdSysDma =  {
                                "sysdma",
                                "    Start SysDMA Config Write   sysdma cfgwr <Bus(Hex)> <Device(Hex)> <Func(Hex)> <DstPort> <CfgType> <Offset(Hex)> <Data(Hex)> [Count]\r\n"
                                "      - Global Bus, Device and Function\r\n"
                                "    Start SysDMA Config Read    sysdma cfgrd <Bus(Hex)> <Device(Hex)> <Func(Hex)> <DstPort> <CfgType> <Offset(Hex)> [Count]\r\n"
                                "      - Global Bus, Device and Function\r\n"
                                "    Start SysDMA Memory Write   sysdma memwr <External Mem Address(Hex)> <Size> <ReqId> <DstPort> [Count]\r\n"
                                "      - Address must be aligned on 32-bit boundary\r\n"
                                "    Start SysDMA Memory Read    sysdma memrd <External Mem Address(Hex)> <Size> <ReqId> <DstPort> [Count]\r\n"
                                "      - Address must be aligned on 32-bit boundary\r\n"
                                "    Start SysDMA IO Write       sysdma iowr <External IO Address(Hex)> <DstPort> <Data(hex)> [Count]\r\n"
                                "      - Address must be aligned on 32-bit boundary\r\n"
                                "    Start SysDMA IO Read        sysdma iord <External IO Address(Hex)> <DstPort> [Count]\r\n"
                                "      - Address must be aligned on 32-bit boundary\r\n\n",
                                3,
                                9,
                                cliSysDmaTest
                            };

/* command string for fan commands */
/* ACTIONS */

static char *sPtrFanCmdHelp         = "help";
static char *sPtrFanCmdSetSomething = "set";
static char *sPtrFanCmdGetSomething = "get";
static char *sPtrFanCmdToggle       = "toggle";
/* OBJECTS */
static char *sPtrFanObjDutyCycle    = "duty";
static char *sPtrFanObjRate         = "rate";
static char *sPtrFanObjPolarity     = "polarity";
static char *sPtrFanObjRpm          = "rpm";
static char *sPtrFanObjRpmMult      = "mult";
static char *sPtrFanObjEnvPpc       = "envppc";   /* Pulse Per Rotation */

typedef struct _CLI_SYSDMA_PARAM_STRUCT
{
    PTR_CLI_SESSION_INFO PtrSessionInfo;
    U32     Count;
    U32     FailCnt;
    BOOL    Stop;

    //Test Params
    U64     ExtMemAddr;
    U32     XferSize;
    U32     ReqId;
    U32     DstPort;
    U32     CommandType;
    U32     CfgType;
    U32     Offset;
    U32     Data;
    void   *PtrLocalAddr;

} CLI_SYSDMA_PARAM_STRUCT;

/**
 * @Name:   cliFanControl()
 *
 * @Description:    This CLI command controls the speed of the fan and
 *                  reads the speed in RPM.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @retval #CLI_STATUS_SUCCESS                 CLI command is executed successfully
 * @retval #CLI_STATUS_INVALID_PARAMETER       Input parameter is not valid
 *
 * @note Function has multiple returns
 *
 *****************************************************************************/
CLI_STATUS cliFanControl( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    #define CLI_FAN_HANDLE  (&(PtrSessionInfo->OutFileHandle))
    #define CLI_FAN_MAX_TKN 30
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    U32 id = 0;
    U32 val;
    U32 retval = 0;
    U32 freq, freq_old, freq_new;
    U32 readCount = 0;
    typedef const char * PCU8;

    if( PtrSessionInfo->TokenInCmdRcd < 2 )
    {
        fprintf(CLI_FAN_HANDLE, "\r\nTry fan help\r\n");
        cliStatus = CLI_STATUS_INVALID_PARAM_NUM;
    }
    else
    {
        /* H E L P */
        if( strncmp((PCU8)PtrSessionInfo->PtrCmdParams[1],
            sPtrFanCmdHelp, CLI_FAN_MAX_TKN) == 0 )
        {
            /* Display help */
            fprintf(CLI_FAN_HANDLE, "\r\n fan %s\r\n", sPtrFanCmdHelp);

            /* S E T */
            fprintf(CLI_FAN_HANDLE, "\r\n fan <%s> <%s|%s|%s|%s|%s>"
                " <%s> <ID>\r\n",
                sPtrFanCmdSetSomething,
                sPtrFanObjDutyCycle, sPtrFanObjRate,
                sPtrFanObjPolarity, sPtrFanObjRpmMult, sPtrFanObjEnvPpc,
                "value");

            /* G E T */
            fprintf(CLI_FAN_HANDLE, "\r\n fan <%s> <%s|%s|%s|%s|%s|%s>"
                " <ID>\r\n",
                sPtrFanCmdGetSomething,
                sPtrFanObjDutyCycle, sPtrFanObjRate,
                sPtrFanObjPolarity, sPtrFanObjRpm, sPtrFanObjRpmMult, sPtrFanObjEnvPpc);

            /* T O G G L E */
            fprintf(CLI_FAN_HANDLE, "\r\n fan <%s> <%s> <ID>\r\n",
                sPtrFanCmdToggle, sPtrFanObjPolarity);

            fprintf(CLI_FAN_HANDLE, "\r\n Note1: ID starts from 0.\r\n"
                " Note2: Ensure appropriate jumper settings so that\r\n"
                " onboard fan is controlled by onchip PWM.\r\n");
        }

        /* S E T */
        else if( strncmp((PCU8)PtrSessionInfo->PtrCmdParams[1],
            sPtrFanCmdSetSomething, CLI_FAN_MAX_TKN) == 0 )
        {
            if( PtrSessionInfo->TokenInCmdRcd != 5 )
            {
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
            }
            else
            {
                readCount = sscanf((PCU8)PtrSessionInfo->PtrCmdParams[4], "%d", &id);
                if (readCount != 1)
                {
                    return (CLI_STATUS_INVALID_PARAMETER);
                }

                if( strncmp((PCU8)PtrSessionInfo->PtrCmdParams[2],
                    sPtrFanObjDutyCycle, CLI_FAN_MAX_TKN) == 0 )
                {
                    if( (HALI_PWM_ID)id >= HALI_PWM_ID_MAX)
                    {
                        cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    }
                    else
                    {
                        readCount = sscanf((PCU8)PtrSessionInfo->PtrCmdParams[3], "%d", &val);
                        if ( (readCount != 1) || (val > HALI_PWM_DUTY_CYCLE_MAX) )
                        {
                            return (CLI_STATUS_INVALID_PARAMETER);
                        }

                        retval = haliPwmSetDutyCycle((HALI_PWM_ID)id, val);

                        fprintf(CLI_FAN_HANDLE,  "\r\n Old value: %d\r\n"
                                " New value: %d\r\n", retval, val);
                    }
                }
                else if( strncmp((PCU8)PtrSessionInfo->PtrCmdParams[2],
                    sPtrFanObjRate, CLI_FAN_MAX_TKN) == 0 )
                {
                    if( (HALI_PWM_ID)id >= HALI_PWM_ID_MAX)
                    {
                        cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    }
                    else
                    {
                        readCount=sscanf((PCU8)PtrSessionInfo->PtrCmdParams[3], "%d", &val);
                        if ( (readCount != 1) ||  (val < HALI_PWM_PULSERATE_MIN) ||
                            (val > HALI_PWM_PULSERATE_MAX) )
                        {
                            return (CLI_STATUS_INVALID_PARAMETER);
                        }

                        retval = haliPwmSetPulseRate((HALI_PWM_ID)id, val);

                        if ( retval )
                        {
                            HALI_PWMRATE_TO_FREQ(retval, freq_old);
                            HALI_PWMRATE_TO_FREQ(val, freq_new);
                            fprintf(CLI_FAN_HANDLE, "\r\n Old Value: %d, PWM frequency(KHz): %d\r\n"
                                " New Value: %d, PWM frequency(KHz): %d\r\n", retval, freq_old, val, freq_new);
                        }
                        else
                        {
                            fprintf(CLI_FAN_HANDLE, "\r\n Returned is 0\r\n"
                                "\r\n Not Converted\r\n");
                        }
                    }
                }
                else if( strncmp((PCU8)PtrSessionInfo->PtrCmdParams[2],
                    sPtrFanObjPolarity, CLI_FAN_MAX_TKN) == 0 )
                {
                    if( (HALI_PWM_ID)id >= HALI_PWM_ID_MAX)
                    {
                        cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    }
                    else
                    {
                        readCount=sscanf((PCU8)PtrSessionInfo->PtrCmdParams[3], "%d", &val);
                        if (readCount != 1)
                        {
                            return (CLI_STATUS_INVALID_PARAMETER);
                        }

                        if( (HALI_PWM_POLARITY)val >= HALI_PWM_POLARITY_INVALID)
                        {
                            cliStatus = CLI_STATUS_INVALID_PARAMETER;
                        }
                        else
                        {
                            retval = haliPwmSetPolarity((HALI_PWM_ID)id, (HALI_PWM_POLARITY)val);

                            fprintf(CLI_FAN_HANDLE,  "\r\n Old value: %d\r\n"
                                    " New value: %d\r\n", retval, val);
                        }
                    }
                }
                else if( strncmp((PCU8)PtrSessionInfo->PtrCmdParams[2],
                    sPtrFanObjRpmMult, CLI_FAN_MAX_TKN) == 0 )
                {
                    if((HALI_TACH_ID)id >= HALI_TACH_ID_MAX)
                    {
                        cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    }
                    else
                    {
                        readCount = sscanf((PCU8)PtrSessionInfo->PtrCmdParams[3], "%d", &val);
                        if (readCount != 1)
                        {
                            return (CLI_STATUS_INVALID_PARAMETER);
                        }
    
                        if( (HALI_TACH_RATE)val > HALI_TACH_RATE_3PULSE)
                        {
                            cliStatus = CLI_STATUS_INVALID_PARAMETER;
                        }
                        else
                        {
                            haliTachSetRate((HALI_TACH_RATE)val);
                        }
                    }
                }
                else if( strncmp((PCU8)PtrSessionInfo->PtrCmdParams[2],
                    sPtrFanObjEnvPpc, CLI_FAN_MAX_TKN) == 0 )
                {
                    if((HALI_TACH_ID)id >= HALI_TACH_ID_MAX)
                    {
                        cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    }
                    else
                    {
                        readCount = sscanf((PCU8)PtrSessionInfo->PtrCmdParams[3], "%d", &val);
                        if (readCount != 1)
                        {
                            return (CLI_STATUS_INVALID_PARAMETER);
                        }
    
                        if(((HALI_TACH_RATE)val <= HALI_TACH_RATE_3PULSE) && ((HALI_TACH_RATE)val >= HALI_TACH_RATE_1PULSE))
                        {
                            haliTachSetEnvPulsePerRot(val);
                        }
                        else
                        {
                            cliStatus = CLI_STATUS_INVALID_PARAMETER;
                        }
                    }
                }
                else
                {
                    fprintf(CLI_FAN_HANDLE, "\r\n Wrong param %s\r\n",
                        PtrSessionInfo->PtrCmdParams[2]);
                    cliStatus = CLI_STATUS_ERROR_PRINTED;
                }
            }
        }
        /* G E T */
        else if( strncmp((PCU8)PtrSessionInfo->PtrCmdParams[1],
            sPtrFanCmdGetSomething, CLI_FAN_MAX_TKN) == 0 )
        {
            if( PtrSessionInfo->TokenInCmdRcd != 4 )
            {
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
            }
            else
            {
                readCount = sscanf((PCU8)PtrSessionInfo->PtrCmdParams[3], "%d", &id);
                if (readCount != 1)
                {
                    return (CLI_STATUS_INVALID_PARAMETER);
                }
                if( strncmp((PCU8)PtrSessionInfo->PtrCmdParams[2],
                    sPtrFanObjDutyCycle, CLI_FAN_MAX_TKN) == 0 )
                {

                    if( (HALI_PWM_ID)id >= HALI_PWM_ID_MAX)
                    {
                        cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    }
                    else
                    {
                        retval = haliPwmGetDutyCycle((HALI_PWM_ID)id);
                    }
                }
                else if( strncmp((PCU8)PtrSessionInfo->PtrCmdParams[2],
                    sPtrFanObjRate, CLI_FAN_MAX_TKN) == 0 )
                {
                    if( (HALI_PWM_ID)id >= HALI_PWM_ID_MAX)
                    {
                        cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    }
                    else
                    {
                        retval = haliPwmGetPulseRate((HALI_PWM_ID)id);
                        if ( retval )
                        {
                            HALI_PWMRATE_TO_FREQ(retval, freq);
                            fprintf(CLI_FAN_HANDLE, "\r\n PWM frequency(KHz): %d\r\n", freq);
                        }
                        else
                        {
                            fprintf(CLI_FAN_HANDLE, "\r\n Returned is 0\r\n"
                                            "\r\n Not Coverted\r\n");
                        }
                    }
                }
                else if( strncmp((PCU8)PtrSessionInfo->PtrCmdParams[2],
                    sPtrFanObjPolarity, CLI_FAN_MAX_TKN) == 0 )
                {
                    if( (HALI_PWM_ID)id >= HALI_PWM_ID_MAX)
                    {
                        cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    }
                    else
                    {
                        retval = haliPwmGetPolarity((HALI_PWM_ID)id);
                    }
                }
                else if( strncmp((PCU8)PtrSessionInfo->PtrCmdParams[2],
                    sPtrFanObjRpm, CLI_FAN_MAX_TKN) == 0 )
                {
                    if( (HALI_TACH_ID)id >= HALI_TACH_ID_MAX)
                    {
                        cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    }
                    else
                    {
                        retval = haliTachGetRpm((HALI_TACH_ID)id);
                    }
                }
                else if( strncmp((PCU8)PtrSessionInfo->PtrCmdParams[2],
                    sPtrFanObjRpmMult, CLI_FAN_MAX_TKN) == 0 )
                {
                    if( (HALI_TACH_ID)id >= HALI_TACH_ID_MAX)
                    {
                        cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    }
                    else
                    {
                        retval = (U32)haliTachGetRate();
                    }
                }
                else if( strncmp((PCU8)PtrSessionInfo->PtrCmdParams[2],
                    sPtrFanObjEnvPpc, CLI_FAN_MAX_TKN) == 0 )
                {
                    if( (HALI_TACH_ID)id >= HALI_TACH_ID_MAX)
                    {
                        cliStatus = CLI_STATUS_INVALID_PARAMETER;
                    }
                    else
                    {
                        retval = (U32)haliTachGetEnvPulsePerRot();
                    }
                }
                else
                {
                    cliStatus = CLI_STATUS_INVALID_PARAMETER;
                }

                if( cliStatus == CLI_STATUS_SUCCESS )
                {
                    fprintf(CLI_FAN_HANDLE, "\r\n Value: %d\r\n", retval);
                }
            }
        }
        /* T O G G L E */
        else if( strncmp((PCU8)PtrSessionInfo->PtrCmdParams[1],
            sPtrFanCmdToggle, CLI_FAN_MAX_TKN) == 0 )
        {
            if( (strncmp((PCU8)PtrSessionInfo->PtrCmdParams[2],
                sPtrFanObjPolarity, CLI_FAN_MAX_TKN) == 0) &&
                (PtrSessionInfo->TokenInCmdRcd == 4) )
            {
                readCount = sscanf((PCU8)PtrSessionInfo->PtrCmdParams[3], "%d", &id);
                if((readCount != 1) || ((HALI_PWM_ID)id >= HALI_PWM_ID_MAX))
                {
                    cliStatus = CLI_STATUS_INVALID_PARAMETER;
                }
                else
                {
                    haliPwmInvertPolarity((HALI_PWM_ID)id);
                }
            }
            else
            {
                cliStatus = CLI_STATUS_INVALID_PARAMETER;
            }
        }
        else
        {
            cliStatus = CLI_STATUS_INVALID_PARAMETER;
        }
    }
    return cliStatus;
}


/**
 * @Name:   cliFaultFirmware()
 *
 * @Description:    This CLI API faults the firmware.  This is for debug and
 *                  test usage only.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 *****************************************************************************/
CLI_STATUS cliFaultFirmware( PTR_CLI_SESSION_INFO PtrSessionInfo )
{
    fwFault(FAULT_CLI_USER_INVOKED);

    return CLI_STATUS_SUCCESS;
}



/**
 *
 * @Name:   cliSysDmaTestPerform()
 *
 * @Description: The function for sysdma cli command handler thread:
 *               1) This function performs the SysDMA transfer for Memory/IO Read/Write.
 *                  It dumps the memory for Memory/IO Read operations.
 *                  It frees the PtrLocalAddr memory allocated.
 *               2) This function performs the SysDMA Config Write operation for Config Write.
 *               3) This function performs the SysDMA Config Read operation for Config Read.
 *
 * @param PtrSysDmaParams   Pointer to the SysDma Parameter structure
 *
 * @return result of SysDma command execution.
 *
 ******************************************************************************/
HALI_PCIE_STATUS cliSysDmaTestPerform( CLI_SYSDMA_PARAM_STRUCT * PtrSysDmaParams )
{
    HALI_PCIE_STATUS pcieStatus = HALI_PCIE_STATUS_SUCCESS;

    while (PtrSysDmaParams->Stop == FALSE)
    {
        if ((PtrSysDmaParams->CommandType == HALI_PCIE_SYSDMA_CMDTYPE_MEM_WR) ||
            (PtrSysDmaParams->CommandType == HALI_PCIE_SYSDMA_CMDTYPE_MEM_RD))
        {
            pcieStatus = haliPCIeSysDmaMemXferReq( PtrSysDmaParams->ExtMemAddr,
                                                   PtrSysDmaParams->PtrLocalAddr,
                                                   PtrSysDmaParams->XferSize,
                                                   PtrSysDmaParams->ReqId,
                                                   PtrSysDmaParams->DstPort,
                                                   PtrSysDmaParams->CommandType);
        }
        else if (PtrSysDmaParams->CommandType == HALI_PCIE_SYSDMA_CMDTYPE_CFG_WR)
        {
            pcieStatus = haliPCIeConfigWrite32( PtrSysDmaParams->DstPort,
                                                (HALI_PCIE_CONFIG_TYPE) PtrSysDmaParams->CfgType,
                                                PtrSysDmaParams->ReqId,
                                                PtrSysDmaParams->Offset,
                                                PtrSysDmaParams->Data);
        }
        else if (PtrSysDmaParams->CommandType == HALI_PCIE_SYSDMA_CMDTYPE_CFG_RD)
        {
            pcieStatus = haliPCIeConfigRead32( PtrSysDmaParams->DstPort,
                                               (HALI_PCIE_CONFIG_TYPE) PtrSysDmaParams->CfgType,
                                               PtrSysDmaParams->ReqId,
                                               PtrSysDmaParams->Offset,
                                               &PtrSysDmaParams->Data);
        }
        else if (PtrSysDmaParams->CommandType == HALI_PCIE_SYSDMA_CMDTYPE_IO_WR)
        {
            pcieStatus = haliPCIeIoPortWrite( PtrSysDmaParams->DstPort,
                                              PtrSysDmaParams->ExtMemAddr.Field.Low,
                                              sizeof(U32),
                                              PtrSysDmaParams->Data);
        }
        else if (PtrSysDmaParams->CommandType == HALI_PCIE_SYSDMA_CMDTYPE_IO_RD)
        {
            pcieStatus = haliPCIeIoPortRead( PtrSysDmaParams->DstPort,
                                             PtrSysDmaParams->ExtMemAddr.Field.Low,
                                             sizeof(U32),
                                             &PtrSysDmaParams->Data);
        }

        if (pcieStatus == HALI_PCIE_STATUS_SUCCESS)
        {
            if (PtrSysDmaParams->CommandType == HALI_PCIE_SYSDMA_CMDTYPE_CFG_RD)
            {
                fprintf(&(PtrSysDmaParams->PtrSessionInfo->OutFileHandle),
                          "Cfg Read Data          : 0x%X\r\n",
                          PtrSysDmaParams->Data);
            }
            else if (PtrSysDmaParams->CommandType == HALI_PCIE_SYSDMA_CMDTYPE_IO_RD)
            {
                fprintf(&(PtrSysDmaParams->PtrSessionInfo->OutFileHandle),
                          "IO Read Data          : 0x%X\r\n",
                          PtrSysDmaParams->Data);
            }
            else if (PtrSysDmaParams->CommandType == HALI_PCIE_SYSDMA_CMDTYPE_MEM_RD)
            {
                fprintf(&(PtrSysDmaParams->PtrSessionInfo->OutFileHandle),
                          "Read Data              :\r\n");
                /* Display memory */
                cliMemDump( PtrSysDmaParams->PtrSessionInfo,
                            HDR_32,
                            (U8*)PtrSysDmaParams->PtrLocalAddr,
                            (PtrSysDmaParams->XferSize + 3) / 4 );
            }
        }
        else
        {
            PtrSysDmaParams->FailCnt++;
            if ((PtrSysDmaParams->FailCnt % 100000) == 0)
            {
                fprintf(&(PtrSysDmaParams->PtrSessionInfo->OutFileHandle),
                        "Number of Failures: %d\r\n",
                        PtrSysDmaParams->FailCnt);
            }
        }

        if (PtrSysDmaParams->Count)
        {
            PtrSysDmaParams->Count--;
            if (PtrSysDmaParams->Count == 0)
            {
                PtrSysDmaParams->Stop = TRUE;
            }
        }
    }

    if (PtrSysDmaParams->PtrLocalAddr != NULL)
    {
        /* Free PtrLocalAddr memory */
        haliFreeDmaMemory( PtrSysDmaParams->PtrLocalAddr );
        PtrSysDmaParams->PtrLocalAddr = NULL;
    }

    if (PtrSysDmaParams->FailCnt)
    {
        fprintf(&(PtrSysDmaParams->PtrSessionInfo->OutFileHandle),
            "Number of Failures: %d\r\n",
            PtrSysDmaParams->FailCnt);
    }
    else
    {
        fprintf(&(PtrSysDmaParams->PtrSessionInfo->OutFileHandle),
            " SysDMA Success !!!\r\n");
    }

    return pcieStatus;
}

/**
 *
 * @Name:   cliSysDmaTestParseMemOptions()
 *
 * @Description: SysDMA CLI Test Memory/IO read/write option parser:
 *               This function parses the Memory/IO read/write command.
 *               And fills the SysDma param structure.
 *               It allocates memory for PtrLocalAddr.
 *
 * @param PtrSessionInfo - Pointer to the CLI session info structure.
 * @param PtrSysDmaParams   Pointer to the SysDma Parameter structure
 *
 * @return result of SysDma test parse options
 *
 ******************************************************************************/
CLI_STATUS cliSysDmaTestParseMemOptions( PTR_CLI_SESSION_INFO PtrSessionInfo, CLI_SYSDMA_PARAM_STRUCT * PtrSysDmaParams )
{
    int retVal = 0;
    U32 index = 0;
    char invalidChar;
    U8 *ptrBuf = NULL;

    if( (PtrSessionInfo->TokenInCmdRcd > 7) || (PtrSessionInfo->TokenInCmdRcd < 6))
    {
        return( CLI_STATUS_INVALID_PARAM_NUM );
    }

    /* Get command type */
    if( (0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "memwr")) )
    {
        PtrSysDmaParams->CommandType = HALI_PCIE_SYSDMA_CMDTYPE_MEM_WR;
    }
    else if( (0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "memrd")) )
    {
        PtrSysDmaParams->CommandType = HALI_PCIE_SYSDMA_CMDTYPE_MEM_RD;
    }

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
             "%llx%c", &PtrSysDmaParams->ExtMemAddr.Value, &invalidChar);
    if( (retVal != 1) || ((U32)PtrSysDmaParams->ExtMemAddr.Value & 0x3) )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
               "\r\n Address must be aligned on 32-bit boundary\r\n");
        return( CLI_STATUS_INVALID_PARAMETER );
    }

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
             "%d%c", &PtrSysDmaParams->XferSize, &invalidChar);
    if( retVal != 1 )
    {
        return( CLI_STATUS_INVALID_PARAMETER );
    }

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[4],
             "%d%c", (U32 *) &PtrSysDmaParams->ReqId, &invalidChar);
    if( retVal != 1 )
    {
        return( CLI_STATUS_INVALID_PARAMETER );
    }

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[5],
             "%d%c", (U32 *) &PtrSysDmaParams->DstPort, &invalidChar);
    if( retVal != 1 )
    {
        return( CLI_STATUS_INVALID_PARAMETER );
    }
    if (PtrSessionInfo->TokenInCmdRcd == 7)
    {
        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[6],
                 "%d%c", (U32 *) &PtrSysDmaParams->Count, &invalidChar);
        if( retVal != 1 )
        {
            return( CLI_STATUS_INVALID_PARAMETER );
        }
    }
    else
    {
        PtrSysDmaParams->Count = 1; // Default Transfers
    }
    /*
     *  Allocate memory for PtrLocalAddr:
     *  When flow is normal, it is freed in cliSysDmaTestPerform()
     *  When there is an error, it is freed in cliSysDmaTest()
     */
    PtrSysDmaParams->PtrLocalAddr = haliMallocDmaMemory(HALI_MEMORY_ID_IMEM, (PtrSysDmaParams->XferSize + sizeof(U32)));

    if (PtrSysDmaParams->PtrLocalAddr == NULL)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\n Failed to Allocate Local Buffer of Size %d\r\n",
                PtrSysDmaParams->XferSize);
        return (CLI_STATUS_INSUFF_MEM);
    }

    // Populate the Local Buffer
    ptrBuf = (U8 *)PtrSysDmaParams->PtrLocalAddr;

    if ( PtrSysDmaParams->CommandType == HALI_PCIE_SYSDMA_CMDTYPE_MEM_WR )
    {
        for (index = 0; index < PtrSysDmaParams->XferSize; index++)
        {
            *(ptrBuf + index) = index;
        }
    }
    else if ( PtrSysDmaParams->CommandType == HALI_PCIE_SYSDMA_CMDTYPE_MEM_RD )
    {
        memset (ptrBuf, 0, (PtrSysDmaParams->XferSize + sizeof(U32)) );
    }

    fprintf(&(PtrSessionInfo->OutFileHandle),
             " SysDMA Parameters\r\n"
              "-------------------------------\r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle),
              "External Memory Address: 0x%X%X\r\n",
              PtrSysDmaParams->ExtMemAddr.Field.High,
              PtrSysDmaParams->ExtMemAddr.Field.Low);
    fprintf(&(PtrSessionInfo->OutFileHandle),
              "Local Memory Address   : 0x%p\r\n",
              PtrSysDmaParams->PtrLocalAddr);
    fprintf(&(PtrSessionInfo->OutFileHandle),
              "Transfer Size          : %d\r\n",
              PtrSysDmaParams->XferSize);
    fprintf(&(PtrSessionInfo->OutFileHandle),
              "Requester ID           : %d\r\n",
              PtrSysDmaParams->ReqId);
    fprintf(&(PtrSessionInfo->OutFileHandle),
              "Destination Port       : %d\r\n",
              PtrSysDmaParams->DstPort);
    fprintf(&(PtrSessionInfo->OutFileHandle),
             "Command Type           : %s\r\n",
             PtrSessionInfo->PtrCmdParams[1]);
    fprintf(&(PtrSessionInfo->OutFileHandle),
              "Number of Transfers    : %d\r\n",
              PtrSysDmaParams->Count);

    return CLI_STATUS_SUCCESS;
}

/**
 *
 * @Name:   cliSysDmaTestParseIoOptions()
 *
 * @Description: SysDMA CLI Test IO read/write option parser:
 *               This function parses the IO read/write command.
 *               And fills the SysDma param structure.
 *               It allocates memory for PtrLocalAddr.
 *
 * @param PtrSessionInfo - Pointer to the CLI session info structure.
 * @param PtrSysDmaParams   Pointer to the SysDma Parameter structure
 *
 * @return result of SysDma test parse options
 *
 ******************************************************************************/
CLI_STATUS cliSysDmaTestParseIoOptions( PTR_CLI_SESSION_INFO PtrSessionInfo, CLI_SYSDMA_PARAM_STRUCT * PtrSysDmaParams )
{
    int retVal = 0;
    char invalidChar;

    PtrSysDmaParams->Count = 1; // Default Transfers

    /* Get command type */
    if( (0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "iowr")) )
    {
        if( (PtrSessionInfo->TokenInCmdRcd > 6) || (PtrSessionInfo->TokenInCmdRcd < 5))
        {
            return( CLI_STATUS_INVALID_PARAM_NUM );
        }

        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[4],
                "%lx%c", (U32 *) &PtrSysDmaParams->Data, &invalidChar);
        if( retVal != 1 )
        {
            return( CLI_STATUS_INVALID_PARAMETER );
        }

        if (PtrSessionInfo->TokenInCmdRcd == 6)
        {
            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[5],
                     "%d%c", (U32 *) &PtrSysDmaParams->Count, &invalidChar);
            if( retVal != 1 )
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }
        }
        PtrSysDmaParams->CommandType = HALI_PCIE_SYSDMA_CMDTYPE_IO_WR;
    }
    else if( (0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "iord")) )
    {
        if( (PtrSessionInfo->TokenInCmdRcd > 5) || (PtrSessionInfo->TokenInCmdRcd < 4))
        {
            return( CLI_STATUS_INVALID_PARAM_NUM );
        }
        if (PtrSessionInfo->TokenInCmdRcd == 5)
        {
            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[4],
                     "%d%c", (U32 *) &PtrSysDmaParams->Count, &invalidChar);
            if( retVal != 1 )
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }
        }
        PtrSysDmaParams->CommandType = HALI_PCIE_SYSDMA_CMDTYPE_IO_RD;
    }

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
             "%llx%c", &PtrSysDmaParams->ExtMemAddr.Value, &invalidChar);
    if( (retVal != 1) || ((U32)PtrSysDmaParams->ExtMemAddr.Value & 0x3) )
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                "\r\n Address must be aligned on 32-bit boundary\r\n");
        return( CLI_STATUS_INVALID_PARAMETER );
    }
    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
             "%d%c", (U32 *) &PtrSysDmaParams->DstPort, &invalidChar);
    if( retVal != 1 )
    {
        return( CLI_STATUS_INVALID_PARAMETER );
    }

    fprintf(&(PtrSessionInfo->OutFileHandle),
            " SysDMA Parameters\r\n"
            "-------------------------------\r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle),
              "External IO Address: 0x%X%X\r\n",
              PtrSysDmaParams->ExtMemAddr.Field.High,
              PtrSysDmaParams->ExtMemAddr.Field.Low);
    fprintf(&(PtrSessionInfo->OutFileHandle),
              "Destination Port       : %d\r\n",
              PtrSysDmaParams->DstPort);
    fprintf(&(PtrSessionInfo->OutFileHandle),
             "Command Type           : %s\r\n",
             PtrSessionInfo->PtrCmdParams[1]);
    fprintf(&(PtrSessionInfo->OutFileHandle),
              "Number of Transfers    : %d\r\n",
              PtrSysDmaParams->Count);

    if (PtrSysDmaParams->CommandType == HALI_PCIE_SYSDMA_CMDTYPE_IO_WR)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                  "IO Write Data          : 0x%X\r\n",
                  PtrSysDmaParams->Data);
    }

    return CLI_STATUS_SUCCESS;
}

/**
 *
 * @Name:   cliSysDmaTestParseCfgOptions()
 *
 * @Description: SysDMA CLI Test config read/write option parser:
 *               This function parses the config read/write command.
 *               And fills the SysDma param structure.
 *
 * @param PtrSessionInfo   Pointer to the CLI session info structure.
 * @param PtrSysDmaParams  Pointer to the SysDma Parameter structure
 *
 * @return result of SysDma test parse options
 *
 ******************************************************************************/
CLI_STATUS cliSysDmaTestParseCfgOptions( PTR_CLI_SESSION_INFO PtrSessionInfo , CLI_SYSDMA_PARAM_STRUCT * PtrSysDmaParams )
{
    int retVal = 0;
    char invalidChar;
    U32 bus, slot, func;

    PtrSysDmaParams->Count = 1; // Default Transfers

    /* Get command type */
    if( (0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "cfgwr")) )
    {
        if( (PtrSessionInfo->TokenInCmdRcd > 10) || (PtrSessionInfo->TokenInCmdRcd < 9))
        {
            return( CLI_STATUS_INVALID_PARAM_NUM );
        }

        retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[8],
                "%lx%c", (U32 *) &PtrSysDmaParams->Data, &invalidChar);
        if( retVal != 1 )
        {
            return( CLI_STATUS_INVALID_PARAMETER );
        }

        if (PtrSessionInfo->TokenInCmdRcd == 10)
        {
            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[9],
                     "%d%c", (U32 *) &PtrSysDmaParams->Count, &invalidChar);
            if( retVal != 1 )
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }
        }

        PtrSysDmaParams->CommandType = HALI_PCIE_SYSDMA_CMDTYPE_CFG_WR;
    }
    else if( (0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "cfgrd")) )
    {
        if( (PtrSessionInfo->TokenInCmdRcd > 9) || (PtrSessionInfo->TokenInCmdRcd < 8))
        {
            return( CLI_STATUS_INVALID_PARAM_NUM );
        }

        if (PtrSessionInfo->TokenInCmdRcd == 9)
        {
            retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[8],
                     "%d%c", (U32 *) &PtrSysDmaParams->Count, &invalidChar);
            if( retVal != 1 )
            {
                return( CLI_STATUS_INVALID_PARAMETER );
            }
        }

        PtrSysDmaParams->CommandType = HALI_PCIE_SYSDMA_CMDTYPE_CFG_RD;
    }

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[2],
             "%x%c", &bus, &invalidChar);
    if( retVal != 1 )
    {
        return( CLI_STATUS_INVALID_PARAMETER );
    }

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[3],
             "%x%c", &slot, &invalidChar);
    if( retVal != 1 )
    {
        return( CLI_STATUS_INVALID_PARAMETER );
    }

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[4],
             "%x%c", &func, &invalidChar);
    if( retVal != 1 )
    {
        return( CLI_STATUS_INVALID_PARAMETER );
    }

    // Build PCI target ID (Bus/Dev/Fn)
    PtrSysDmaParams->ReqId = PCIE_TLP_BDF_TO_RID(bus, slot, func);

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[5],
             "%d%c", (U32 *) &PtrSysDmaParams->DstPort, &invalidChar);
    if( retVal != 1 )
    {
        return( CLI_STATUS_INVALID_PARAMETER );
    }

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[6],
             "%d%c", (U32 *) &PtrSysDmaParams->CfgType, &invalidChar);
    if( retVal != 1 )
    {
        return( CLI_STATUS_INVALID_PARAMETER );
    }

    retVal = sscanf((const char *) PtrSessionInfo->PtrCmdParams[7],
             "%lx%c", (U32 *) &PtrSysDmaParams->Offset, &invalidChar);
    if( retVal != 1 )
    {
        return( CLI_STATUS_INVALID_PARAMETER );
    }

    fprintf(&(PtrSessionInfo->OutFileHandle),
              "\r SysDMA Parameters\r\n"
              "-------------------------------\r\n");
    fprintf(&(PtrSessionInfo->OutFileHandle),
              "Command Type           : %s\r\n",
              PtrSessionInfo->PtrCmdParams[1]);
    fprintf(&(PtrSessionInfo->OutFileHandle),
              "Global BDF             : 0x%X\r\n",
              PtrSysDmaParams->ReqId);
    fprintf(&(PtrSessionInfo->OutFileHandle),
              "Destination Port       : %d\r\n",
              PtrSysDmaParams->DstPort);
    fprintf(&(PtrSessionInfo->OutFileHandle),
              "Cfg Type               : %d\r\n",
              PtrSysDmaParams->CfgType);
    fprintf(&(PtrSessionInfo->OutFileHandle),
              "Offset                 : 0x%x\r\n",
              PtrSysDmaParams->Offset);

    if (PtrSysDmaParams->CommandType == HALI_PCIE_SYSDMA_CMDTYPE_CFG_WR)
    {
        fprintf(&(PtrSessionInfo->OutFileHandle),
                  "Cfg Write Data         : 0x%X\r\n",
                  PtrSysDmaParams->Data);
    }

     return CLI_STATUS_SUCCESS;
}

/**
 *
 * @Name:   cliSysDmaTest()
 *
 * @Description:   Trigger a continuous SysDMA Test
 *                 1) This function calls an appropriate SysDMA command parser.
 *                 2) It then calls the SysDMA test perform functions.
 *                 3) It frees the allocated memory PtrLocalAddr in case of an error.
 *
 * @param PtrSessionInfo - Pointer to the CLI session information
 *                structure.
 *
 * @return result of command execution.
 *
 * @note This function has multiple returns
 *
 ******************************************************************************/
CLI_STATUS cliSysDmaTest( PTR_CLI_SESSION_INFO PtrSessionInfo )
{

    HALI_PCIE_STATUS status;
    CLI_STATUS cliStatus = CLI_STATUS_SUCCESS;
    CLI_SYSDMA_PARAM_STRUCT sysDmaParams;
    CLI_SYSDMA_PARAM_STRUCT * ptrSysDmaParams = &sysDmaParams;

    /* Check for minimum number of parameters */
    if( PtrSessionInfo->TokenInCmdRcd > 1 )
    {
        /* Get Type memwr, memrd, iowr or iord */
        if( (0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "memwr")) ||
            (0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "memrd")) ||
            (0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "iowr"))  ||
            (0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "iord"))  ||
            (0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "cfgwr")) ||
            (0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "cfgrd")) )
        {

            /* Start */
            memset (ptrSysDmaParams, 0 , sizeof(CLI_SYSDMA_PARAM_STRUCT));
            ptrSysDmaParams->Stop = FALSE;
            ptrSysDmaParams->Count = 100;
            ptrSysDmaParams->PtrSessionInfo = PtrSessionInfo;
            ptrSysDmaParams->FailCnt = 0;
            ptrSysDmaParams->PtrLocalAddr = NULL;

            // Get Parameters
            if( (0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "cfgwr")) ||
                (0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "cfgrd")) )
            {
                /* Parse the config read/write command and fill the SysDMA param structure */
                cliStatus = cliSysDmaTestParseCfgOptions( PtrSessionInfo, ptrSysDmaParams );
            }
            else if( (0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "iowr")) ||
                     (0 == strcmp((const char *)PtrSessionInfo->PtrCmdParams[1], "iord")) )
            {
                /* Parse the IO read/write command and fill the SysDMA param structure */
                cliStatus = cliSysDmaTestParseIoOptions( PtrSessionInfo, ptrSysDmaParams );
            }
            else
            {
                /* Parse the Memory read/write command. This function allocates memory for PtrLocalAddr */
                cliStatus = cliSysDmaTestParseMemOptions( PtrSessionInfo, ptrSysDmaParams );
            }
            if (cliStatus != CLI_STATUS_SUCCESS)
            {
                if (ptrSysDmaParams->PtrLocalAddr != NULL)
                {
                    /* Free LocalAddress memory */
                    haliFreeDmaMemory( ptrSysDmaParams->PtrLocalAddr );
                    ptrSysDmaParams->PtrLocalAddr = NULL;
                }

                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\n Parse Options Failed Status %d, Exiting !!!\r\n", cliStatus);
                return cliStatus;
            }

            /* Perform the SysDMA test */
            status = cliSysDmaTestPerform( ptrSysDmaParams );

            if( status != HALI_OS_SUCCESS )
            {
                if (ptrSysDmaParams->PtrLocalAddr != NULL)
                {
                    /* Free PtrLocalAddr memory */
                    haliFreeDmaMemory( ptrSysDmaParams->PtrLocalAddr );
                    ptrSysDmaParams->PtrLocalAddr = NULL;
                }

                cliStatus = CLI_STATUS_XFER_FAILED;
                fprintf(&(PtrSessionInfo->OutFileHandle),
                        "\r\n Unable to start SysDMA Test Status %d, Exiting !!!\r\n", status);
                return cliStatus;
            }
        }
        else
        {
             fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help sysdma\r\n");
             return CLI_STATUS_INVALID_PARAM_NUM;
        }
    }
    else
    {
         fprintf(&(PtrSessionInfo->OutFileHandle), "\r\nTry help sysdma\r\n");
         return CLI_STATUS_INVALID_PARAM_NUM;
    }

    return cliStatus;
}
