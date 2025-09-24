/***************************************************************************
 *                                                                         *
 *  (c) 2019-2024 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  platformFunction.c
 *          Title:  Implementation for OEM Platform specific functions
 *
 *     Programmer:  Venkatesh Paulsamy
 *  Creation Date:  June 17, 2019
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who   Description
 *  --------  ---   ------------------------------------------------------
 *  08/06/24  SYI   DCSG01771968: CSET DCSG01757168: Customize starting PF address
 *                                using config page
 *  02/18/22  SR    DCSG01135002: Customize slot number using GPIO config page
 *  10/24/19  VP    PEXSW-1478: Enable slot number customization using GPIO
 *  06/17/19  VP    PEXSW-610:  Initial version
 *
 *
 *  Description
 *  ------------
 *  This file contains platform-specific behavior override implementation
 *  for OEM customization API which will be called from the OEM Platform
 *  Callback layer. OEM can add code to further customize behaviour for
 *  different platforms.
 *
 *-----------------------------------------------------------------------------
 */

/** How the functions on this file are used by OEM platform customization:
 *
 * 1. API for getting data from the manufacturing config page is wrapped by an
 *    OEM API e.g. oemGetSasAddressPage. This is defined in oemPlatformCallback.c
 * 2. Get the initialization data from manufacturing config page.
 * 3. OEM can choose to change the data to meet OEM unique behavior and/or values.
 * 4. If OEM has multiple platforms, then OEM can choose to further customize
 *    the behavior/data by modifying the data from this file.
 */

#include "haliApi.h"
#include "pmgTypes.h"
#include "backplaneApi.h"
#include "oemTraceDebug.h"
#include "platformFunction.h"

#define OEM_MFG_GPIO_SLOTNUM_PAGE_ID    0xF001

/** 0xF002 used for SEC_REG_ACCESS_BYPASS_PAGE_ID*/
#define OEM_MFG_SUP_EXT_EP_P2P_PAGE_ID  0xF003

/**
 * Changing number of GPIO pins used has effect on gpio slotnum page length
 * Make sure page lenght stays 4 byte aligned by adding reserved bytes if needed
 */
#define OEM_SLOT_NUM_GPIO_USED          (3)

/** Page Support Ext Ep P2P Flags */
typedef enum _OEM_SUP_EXT_EP_P2P_FLAGS
{
    OEM_SUP_EXT_EP_P2P_PAGE_ENABLED        = (1 << 0), /**< Page enable bit, page takes effect only if bit is set */
    OEM_SUP_EXT_EP_P2P_CUSTOM_PF_ADDR_EN   = (1 << 1), /**< Custom prefetchable starting address enabled */
    OEM_SUP_EXT_EP_P2P_GBL_EXT_DS_ACS_CTRL = (1 << 2)  /**< Global Ext DS ACS Control bit, allow host to control external DS ACS Control if bit is set */
} OEM_SUP_EXT_EP_P2P_FLAGS;

/******************************************************************************/
/*                        OEM GPIO SLOTNIM PAGE                               */
/******************************************************************************/

/**
 * Structure describing the GPIO SlotNum configuration page information
 */
typedef struct _OEM_MFG_GPIO_SLOTNUM
{
    /** Start slot number offset */
    U16  StartSlotOffset;

    /** Increment */
    U16  Increment;

    /** GPIO pin numbers to be used for increment multiplier */
    U8  Gpio[OEM_SLOT_NUM_GPIO_USED];

    /** Flags*/
    U8  Flags;

} OEM_MFG_GPIO_SLOTNUM, *PTR_OEM_MFG_GPIO_SLOTNUM;

/**
 * Structure describing support external Ep Peer to Peer configuration page information
 */
typedef struct _OEM_MFG_SUP_EXT_EP_P2P
{
    U8  Flags;          /**< PMG_SUP_EXT_EP_P2P_FLAGS */
    U8  Reserved00;
    U8  Param0;         /**< For Flags[1] custom starting prefetchable address on, */
                        /**< 32 + this field is starting bit for 64bit address */
    U8  Reserved01;
    U32 Reserved02;
    U32 Reserved03;
    U32 Reserved04;
} OEM_MFG_SUP_EXT_EP_P2P, *PTR_OEM_MFG_SUP_EXT_EP_P2P;

/**
 * @Name:   platformGetExtEpP2PConfig()
 *
 * @Description:  Obtains the platform external Ep P2P configuration for
 *                PCIe Manager
 *
 * @param PtrCustomAddrEnabled - A pointer to output custom PF starting address feature is enabled
 * @param PtrGblExtDsACSCtrl - A pointer to output global external DS ACS Control setting
 * @param PtrParam0 - A pointer to oputput Param0 setting
 *
 * @retval HALI_CFG_STATUS - Page is read successfully
 * @retval HALI_CFG_PAGE_NOT_FOUND - Page is not found or page size is invalid
 *
 ******************************************************************************/
HALI_CFG_STATUS
platformGetExtEpP2PConfig(
    PU8 PtrCustomAddrEnabled,
    PU8 PtrGblExtDsACSCtrl,
    PU8 PtrParam0
    )
{
    PU8                              ptrConfigPageData;
    U32                              actualPageLength;
    HALI_CFG_STATUS                  configReadStatus;
    HALI_CFG_STATUS                  status = HALI_CFG_PAGE_NOT_FOUND;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG offsetRdFlag;
    PTR_OEM_MFG_SUP_EXT_EP_P2P       ptrPageExtEpP2p;

    ptrConfigPageData = haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(OEM_MFG_SUP_EXT_EP_P2P) );

    if (ptrConfigPageData)
    {
        offsetRdFlag.Offset = 0;
        offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;

        configReadStatus = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                                                OEM_MFG_SUP_EXT_EP_P2P_PAGE_ID,
                                                offsetRdFlag,
                                                ptrConfigPageData,
                                                sizeof(OEM_MFG_SUP_EXT_EP_P2P),
                                                &actualPageLength );

        if ( (configReadStatus == HALI_CFG_SUCCESS) &&
             (actualPageLength == sizeof(OEM_MFG_SUP_EXT_EP_P2P)) )
        {
            ptrPageExtEpP2p = (PTR_OEM_MFG_SUP_EXT_EP_P2P)ptrConfigPageData;

            if ( ptrPageExtEpP2p->Flags & OEM_SUP_EXT_EP_P2P_PAGE_ENABLED )
            {
                if ( ptrPageExtEpP2p->Flags & OEM_SUP_EXT_EP_P2P_CUSTOM_PF_ADDR_EN )
                {
                    if ( PtrCustomAddrEnabled )
                    {
                        *PtrCustomAddrEnabled = (ptrPageExtEpP2p->Flags & OEM_SUP_EXT_EP_P2P_CUSTOM_PF_ADDR_EN)? TRUE:FALSE;
                    }

                    if ( PtrParam0 )
                    {
                        *PtrParam0 = ptrPageExtEpP2p->Param0;
                    }
                }

                if ( PtrGblExtDsACSCtrl )
                {
                    *PtrGblExtDsACSCtrl = (ptrPageExtEpP2p->Flags & OEM_SUP_EXT_EP_P2P_GBL_EXT_DS_ACS_CTRL)? TRUE:FALSE;
                }
            }

            status = HALI_CFG_SUCCESS;
        }

        // free memory for page as no longer needed
        haliFree( ptrConfigPageData );
    }

    return status;
}

/**
 * @Name: platformGetStartingSlotOffsetByGpio()
 *
 * @Description: Calculates the starting slot offset based on
 *               user specified GPIO pin(s)
 *
 * @return Starting Slot Offset
 *
 * @note Up to 3 GPIO pins can be used. Data read from GPIO pin
 *       can be either used directly or inverted before using to
 *       determine the multiplier.
 *
 *       StartOffset = startSlot + multiplier * increment where
 *       multiplier bit[n] = Data read GPIO[n],invert if flag[n]
 *
 *       Example: StartSlotOffsetNum = 0x10
 *       Increment = 8
 *       GPIO pin[0] = 0x1A --> data = 0,
 *       GPIO pin[1] = 0x1B --> data = 1,
 *       GPIO pin[2]=0xff
 *       Flags= 0x1 ( Use this page, invert GPIO pin[0] data )
 *       StartSlotOffset = 0x10 + 2b'11 * 8 = 0x28
 *
 *       If Port 8 has slot number set in
 *       portOption->ChassisSlotNum is 0x3, host will see it as
 *       slot number 0x28 + 0x3 = 0x2B
 *
 *       Malloc failure and config page read failure results in
 *       returning startOffset =0.
 *
 *       OEM can further update this function to suite their
 *       scheme
 *
 *
 ******************************************************************************/
U16 platformGetStartingSlotOffsetByGpio(void)
{
    U16                               startOffset = 0;
    PU8                               ptrConfigPageData;
    HALI_CFG_STATUS                   configReadStatus;
    U32                               actualPageLength;
    PTR_OEM_MFG_GPIO_SLOTNUM          ptrPageGpioSlotnum;
    HALI_CFG_PAGE_RD_OFFSET_AND_FLAG  offsetRdFlag;
    HALI_GPIO_SETTING                 setting;
    U32                               multiplier = 0;
    U32                               data = 0;
    U32                               index = 0;

    ptrConfigPageData = haliMalloc( HALI_MEMORY_ID_IMEM, sizeof(OEM_MFG_GPIO_SLOTNUM) );

    // Read GPIO SlotNum page
    if (ptrConfigPageData)
    {
        offsetRdFlag.Offset = 0;
        offsetRdFlag.RdFlag = HALI_CFG_PAGE_RD_FLAG_EXCLUDE_HDR;

        configReadStatus = haliCfgReadBuffered( HALI_CFG_ANY_REGION,
                         OEM_MFG_GPIO_SLOTNUM_PAGE_ID,
                         offsetRdFlag,
                         ptrConfigPageData,
                         sizeof(OEM_MFG_GPIO_SLOTNUM),
                         &actualPageLength );

        if ( (configReadStatus == HALI_CFG_SUCCESS) &&
            (actualPageLength == sizeof(OEM_MFG_GPIO_SLOTNUM)) )
        {
            ptrPageGpioSlotnum = (PTR_OEM_MFG_GPIO_SLOTNUM)ptrConfigPageData;

            // use data in this page to calculate start offset
            for( index = 0; index < OEM_SLOT_NUM_GPIO_USED ; index++)
            {
                if( ptrPageGpioSlotnum->Gpio[index] < HALI_GPIO_MAX )
                {
                    // GPIO pin number valid, get the GPIO pin data
                    setting = haliGpioGetDataIn( (HALI_GPIO_PIN)ptrPageGpioSlotnum->Gpio[index] ) ;
                    // Check if invert set for gpio pin
                    if ( ptrPageGpioSlotnum->Flags & ( 1 << index) )
                    {
                        // Invert GPIO data
                        data = !(U32)setting;
                    }
                    else
                    {
                        data = (U32)setting;
                    }
                    multiplier |= (data << index);
                }
                else
                {
                    // once GPIO pin is invalid, remaining GPIO pins will be ignored
                    break;
                }
            }

            /* If all GPIO pins are invalid, only startSlotOffset will get used
               as multiplier will be 0*/
            startOffset =  ptrPageGpioSlotnum->StartSlotOffset + ( multiplier * ptrPageGpioSlotnum->Increment );

        }

        // free memory for page as no longer needed
        haliFree( ptrConfigPageData );

    } // malloc failed

    return startOffset;
}

/**
 * @Name:   platformGetPcieMgrGlobalOptCfgPage()
 *
 * @Description:  Obtains the platform overriden configuration for
 *                PCIe Manager switch and global options
 *
 * @param PtrGblOpt - A pointer to the PCIe manager global options
 *                    config page structure. This structure will be
 *                    populated with values read from persistent configuration.
 *                    Override any values directly in the structure.
 * @param BuffSize -  Size of the config page structure, which is variable
 *                    depending on the number of port entries included in
 *                    the persistent configuration.
 *
 * @return HALI_CFG_STATUS
 *
 ******************************************************************************/
HALI_CFG_STATUS platformGetPcieMgrGlobalOptCfgPage( PTR_PMG_CFG_PAGE_GLOBAL_OPT PtrGblOpt,
                                                    U32 BuffSize )
{
    U8                index;
    U8                portNum;
    U8                cfgPagePortCount;
    U32               buffSizeMin;
    U8                startSlotOffset;

   /* Sanitize the Config Options to verify that at least one port is specified.
    * Calculate the minimum buffer size (without any port properties) */
    buffSizeMin = (sizeof(PMG_CFG_PAGE_GLOBAL_OPT) - sizeof(PMG_CFG_PAGE_PORT_OPT));

    if ((PtrGblOpt == NULL) || (BuffSize < buffSizeMin))
    {
        cfgPagePortCount = 0;
    }
    else
    {
        /* Determine how many PCIe ports the config page describes */
        cfgPagePortCount = (BuffSize - buffSizeMin) / sizeof(PMG_CFG_PAGE_PORT_OPT);
    }

    /*
     * Get starting slot number offset. This allows customization of multiple
     * switches in the same chassis without having to use a different config
     * page for each switch */
    startSlotOffset = platformGetStartingSlotOffsetByGpio();

    /* For each config page port, override the port properties
     * from backplane or the OEM-specific platform
     */
    for (index = 0; index < cfgPagePortCount; index++)
    {
        /* Get port number */
        portNum = PtrGblOpt->PortOpt[index].PortNum;

        /* For DS ports, override default slot number based on GPIO config input reading */
        if ( (portNum < PMG_MAX_PORT) &&
             (PtrGblOpt->PortOpt[index].PortType == PMG_SW_PORT_TYPE_DS) )
        {
            /* Override default for non-zero Starting Slot Offset */
            if (startSlotOffset != 0)
            {
                /* "GPIO: P%d: Override PCIe phys slot num (%02X-->%02X) in entry %d\r\n" */
                OEM_TRACE4_MACRO(
                    HALI_TRACE_SEVERITY_INFO,
                    OEM_TRACE_STR_PLAT_GPIO_SLOT_NUM_OVERRIDE,
                    OEM_TRACE_MASK_GENERAL,
                    portNum, PtrGblOpt->PortOpt[index].ChassisPhysSlotNum,
                    startSlotOffset + PtrGblOpt->PortOpt[index].ChassisPhysSlotNum, index
                    );

                /* Generate unique Chassis Physical Slot Number by adding the offset */
                PtrGblOpt->PortOpt[index].ChassisPhysSlotNum += startSlotOffset;
            }
        }

        /* OEMs can also override other attributes for other port types (Fabric, Host)
         * or link attributes (width, speed) by updating the Station Configuration
         */
    }

    return HALI_CFG_SUCCESS;
}
