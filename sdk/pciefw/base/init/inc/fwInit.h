/***************************************************************************
 *                                                                         *
 *  (c) 2008-2023 Broadcom. All Rights Reserved. Broadcom Confidential.    *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  fwInit.h
 *          Title:  Firmware Initialization
 *     Programmer:
 *  Creation Date:  12th Sept 2008
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  -------------------------------------------------------
 *  07/30/24  RS   DCSG01765005: added eventHistoryBufferConfigRead() for reading the event history config paremeters
 *  05/15/23  JA   DCSG01491360: CSET DCSG01485445: Removed unused entries of debug
 *                               port configuration status
 *  03/20/23  JA   DCSG01453831: CSET DCSG01438388: Add code to configure debug ports from SBR
 *  12/20/22  SYI  DCSG01385937: Modify FW Init Thread Name to make coredump aligned
 *  08/19/22  GH   DCSG01288861: Remove #define FW_INIT_HW_UNIQUE_ID_ADDR
 *  06/08/22  AD   DCSG01234907: Modified SVN update API
 *  04/12/22  SAN  DCSG01113167: CSET DCSG00422762: Increase FW init thread stack
 *                               size more due to larger external PCIe hierarchies
 *  03/30/22  LT   DCSG01020820: Declare new API fwSecVerCheck() and fwImageSync()
 *  05/19/19  SAN  PEXSW-1301: Increase FW init thread stack size
 *  01/11/18  BP   SCGCQ01488564: Updated bootRecoveryCheck() description
 *  02/01/17  BH   SCGCQ01255690: Added locateChainedStatusImage
 *  08/30/16  KAM  SCGCQ01171343: Removed fwInitConfigureDeviceSlotData()
 *  06/28/16  BP   SCGCQ01040178: Added bootRecoveryCheck().
 *  03/31/16  BP   SCGCQ01046333: Removed FW_SSPT_RX_QU_DEPTH.
 *  02/24/15  KAM  Initial version for Tiger based on Cub
 *
 * Description
 * ------------
 *  This file contains firmware initialization code.
 *
 *-------------------------------------------------------------------------
 */

#ifndef _FW_INIT_H_
#define _FW_INIT_H_


/**  Initialization Thread Details:
 *   1. Thread Name
 *   2. Stack size of Initialization Thread
 *   3. Thread Priority: Highest so that no other thread can preempt it.
 *   4. Preemption Threshold
 *
 * NOTE: Since the FW init thread calls numerous other initialization modules,
 * its stack space should be sufficient in case those modules consume quite a
 * bit (eg deep recursive PCI enumeration).
 */
#define FW_INITIALZN_THRD_NAME            "Firmware Initialization"
#define FW_INITIALZN_THRD_STACK_SZ        (10 * 1024)
#define FW_INITIALZN_THRD_PRIORITY        (1)
#define FW_INITIALZN_THRD_PREMPT_THRSHLD  (1)


/**  UART Configuration data:
 *   1. UART Tx Buffer size
 *   2. UART RX Buffer size
 */
#define FW_INIT_UART_TX_BUF_SZ              (150)
#define FW_INIT_UART_RX_BUF_SZ              (300)
#define FW_INIT_UART_TX_RECOVERY_TIMEOUT    (5)  /* TX disabled state timeout in seconds */
#define FW_INIT_UART_CFG_PAGE_SZ            (12) /* size of UART config page size */


#define FW_INIT_MASK_DWORD_LOWER_HALF         (0x0000FFFF)


/** Enum will be returned when we try to free the initialization thread resource
  * If thread is busy then resource can't be freed. In such case OEM_THREAD_BUSY
  * will be returned.
  */
typedef enum _FW_INIT_RSRC_INFO_
{
    FW_INIT_RSRC_FREED,
    FW_INIT_RSRC_BUSY,
    FW_INIT_RSRC_ERROR
}FW_INIT_RSRC_INFO;


/** Debug Port Configuration Status */
typedef enum _DBG_PORT_CFG_STATUS
{
    DBG_PORT_CFG_STS_SUCCESS       = 0,
    DBG_PORT_CFG_STS_NO_VALID_SBR  = 1,
    DBG_PORT_CFG_STS_FAIL          = 2
} DBG_PORT_CFG_STATUS;


/* extern variable to use Flash Initialization Table */
extern HALI_FLASH_INIT_INFO gFlashInitInfo;


/**
 * @Name:   fwInitStart()
 *
 * @Description: This function will carry out initialization of flash, config
 *               page management and memory(creating variuous block pools). It
 *               will also create initialization thread which will further carry
 *               out initialization activity.
 *
 * @param PtrBootInitInfo - Information related to bootup.
 *
 *
 * @note  The stack/rsrc allocated for the thead should be freed by calling API
 *        fwInitFreeRsrc()
 *
 *****************************************************************************/
void fwInitStart(PTR_HALI_INIT_BOOT_INFO PtrBootInitInfo);


/**
 * @Name:   fwInitFreeRsrc()
 *
 * @Description: This function will free the resources allocated by the
 *               initialization thread. The resources include thread handle and
 *               stack allocated. The resources will be freed only if the state
 *               of thread is HALI_OS_THREAD_STATE_COMPLETED.
 *
 * @retval   FW_INIT_RSRC_FREED - Resource successfully freed.
 * @retval   FW_INIT_RSRC_BUSY  - Thread is still busy doing its work and
 *                                      has not reached a COMPLETED state.
 *                                      User can choose to retry in such case
 *                                      after small sleep.
 * @retval   FW_INIT_RSRC_ERROR - Resource already freed/Invalid state.
 *
 * @note  This API should be called from thread other than Boot Init thread.
 *
 *****************************************************************************/
FW_INIT_RSRC_INFO fwInitFreeRsrc(void);


/**
 *
 * @Name:   fwInitPostStart()
 *
 * @Description: Performs POST on various parts in the hardware
 *
 * @param PtrBootInfoParams Structure containing boot information passed by the
 *                          boot loader.
 *
 ******************************************************************************/
void fwInitPostStart(PTR_HALI_INIT_BOOT_INFO PtrBootInfoParams);


/**
 * @Name: fwImageSync()
 *
 * @Description: Synchronize the copy1 and copy2 region to make them have the same image
 *
 * @retval HALI_FLASH_SUCCESS - Image is synchronized successfully.
 * @retval #HALI_FLASH_INIT_ERROR          Flash initialization failed/incomplete
 * @retval #HALI_FLASH_ERASE_FAILED        Failure occurred during erase process
 * @retval #HALI_FLASH_INVALID_REGION_TYPE Invalid region type specified
 *
 *****************************************************************************/
HALI_FLASH_STATUS fwImageSync(void);


/**
 * @Name: fwSecVerUpdate()
 *
 * @Description: Checks the security version number of FW header and updates the
 *               the security version number of SRK OTP if active image SVN is
 *               greater than SOTP SVN.
 *
 * @return TRUE if SVN is updated and FALSE if SVN update is not required or failed
 *
 * @note bootRecoveryCheck() should be called before this function to better support
 *       recovery mode case.
 *****************************************************************************/
BOOL fwSecVerUpdate(void);


/**
 * @Name: bootRecoveryCheck()
 *
 * @Description: Checks for boot recovery mode (FwRecoveryMode), which occurs
 *               when firmware has been loaded without the SBR/bootloader or
 *               when the bootloader didn't locate firmware in one of the
 *               expected regions. This may happen when attempting to recover
 *               or reprogram the device through external means.
 *               In recovery mode, the integrity of the running firmware image
 *               is verified, then copied to a valid image location if needed.
 *               The SBR and bootloader are reprogrammed and the device is
 *               restarted.
 *
 * @note fwInitFlash() must be called prior to this function.
 *       If firmware reprogramming completes successfully, this function will
 *       reset the CPU and will not return.
 *
 *****************************************************************************/
void bootRecoveryCheck( void );


/**
 * @Name: locateChainedStatusImage()
 *
 * @Description: Searches the chained image for a FWSTATUS type
 *             image
 *
 * @param ptrChainedHeader - Ptr to Firmware header
 *                         Structure(PTR_FW_HEADER).
 *
 * @return PTR_FWSTATUS_IMAGE - Ptr to the start of the
 *                         Status image, unless it failed, then
 *                         returns NULL.
 *
 ******************************************************************************/
PTR_FWSTATUS_IMAGE locateChainedStatusImage(PTR_FW_HEADER ptrFwHeader);


/**
 * @Name: configureDebugPortFromSbr()
 *
 * @Description: This function programs the secure hardware CCR registers
 *               from the SBR offset 0xB4 to 0xB6 so that appropriate debug
 *               ports will be enabled or disabled
 *
 * @param[out] PtrCcrCfg - Updates with the latest CCR values that have been
 *                         programmed by FW from SBR. Passing NULL will skip
 *                         the parameter update.
 *
 * @return DBG_PORT_CFG_STS_SUCCESS on success or a
 *         DBG_PORT_CFG_STATUS error code otherwise
 *
 * @note If there is no active SBR, then debug port settings will not be changed
 *
 *****************************************************************************/
DBG_PORT_CFG_STATUS configureDebugPortFromSbr(
                        PU32 PtrCcrCfg
                        );


/**
 * @Name: eventHistoryBufferConfigRead()
 *
 * @Description: This function reads event history buffer config page parameters
 *
 * @return HALI_CFG_SUCCESS : Success
 *         HALI_CFG_INVALID_PAGE_LENGTH : Invalid page
 *
 *****************************************************************************/
HALI_CFG_STATUS
eventHistoryBufferConfigRead( void );

#endif
