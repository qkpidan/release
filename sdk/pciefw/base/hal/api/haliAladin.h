/***************************************************************************
 *                                                                         *
 *  (c) 2024 Broadcom. All Rights Reserved. Broadcom Confidential.         *
 *  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   *
 *                                                                         *
 ***************************************************************************
 *
 *           Name:  haliAladin.h
 *          Title:  Header file for Aladin HAL access functions
 *  Creation Date:  August 30, 2024
 *
 *  Version History
 *  ---------------
 *
 *  Date      Who  Description
 *  --------  ---  ---------------------------------------------------------
 *  08/30/24  GH   DCSG01757193: Initial version
 *
 *
 *  Description
 *  ------------
 *  This file contains Aladin HAL access functions and definitions
 *
 *--------------------------------------------------------------------------
 */


#if !defined _HALI_ALADIN_H_INC
#define _HALI_ALADIN_H_INC

/** Aladin defines */
#define ALADIN_RAM_ENTRIES_MAX      4096


/** TLP Packet Types */
typedef enum _CREDIT_PACKET_TYPE
{ 
    PACKET_TYPE_NEAR_POSTED         = 0,
    PACKET_TYPE_NEAR_NONPOSTED      = 1,
    PACKET_TYPE_NEAR_COMPLETION     = 2,
    PACKET_TYPE_FAR_POSTED          = 3,
    PACKET_TYPE_FAR_NONPOSTED       = 4,
    PACKET_TYPE_FAR_COMPLETION      = 5,
    PACKET_TYPE_MAX
} CREDIT_PACKET_TYPE;


/** Return Code Values */
typedef enum _HALI_ALADIN_STATUS_CODE
{
    HALI_ALADIN_STATUS_SUCCESS,
    HALI_ALADIN_STATUS_INVALID_PARAMETER,
    HALI_ALADIN_STATUS_UNSUPPORTED,
    HALI_ALADIN_STATUS_FAILED
    
} HALI_ALADIN_STATUS; 


/******************************************************************************
 *
 * @Name: HaliAladinInit()
 *
 * @Description: This function is called during FW init;
 *               it performs necessary initialization for the module
 *
 * @note This function is a placeholder for now
 *
 *****************************************************************************/
void HaliAladinInit(void);


/******************************************************************************
 *
 * @Name: HaliAladinShutdown()
 *
 * @Description: This function is called during FW shutdown; 
 *               it performs module-wide cleanup for a graceful exit
 *
 * @note This function is a placeholder for now
 *
 *****************************************************************************/ 
void HaliAladinShutdown(void);   


/******************************************************************************
 *
 * @Name: HaliAladinCreditSetup()
 *
 * @Description: This function configures and starts credit monitoring
 *
 * @param Port          - Port to monitor
 * @param PacketType    - PacketType to monitor
 * @param EnableTrigger - 1/0: enable Aladin trigger or not
 * @param Threshold     - Threshold to use in triggering
 * @param IsPercentage  - 1 if Thresohld value is in percentage, else 0
 *
 * @return Return a HALI_ALADIN_STATUS
 *
 *****************************************************************************/
HALI_ALADIN_STATUS HaliAladinCreditSetup(
    U8                  Port, 
    CREDIT_PACKET_TYPE  PacketType, 
    U8                  EnableTrigger, 
    U8                  Threshold,
    U8                  IsPercentage);


/******************************************************************************
 *
 * @Name: HaliAladinDataGetRAM()
 *
 * @Description: This function reads data from Aladin RAM following triggering
 *
 * @param Port      - Port being monitor
 * @param pDataLow  - Pointer to data buffer for value read from low data register
 * @param pDataHigh - Pointer to data buffer for value read from high data register 
 * @param pDataFormat - Pointer to data buffer for value read from format register
 * @param BufSize   - Size of the data buffers, in number of DWORD entries 
 * @param pNumRetrieved  - actual number of DWORD entries retrieved 
 *
 * @return Return a HALI_ALADIN_STATUS
 *
 *****************************************************************************/
HALI_ALADIN_STATUS HaliAladinDataGetRAM(
    U8      Port, 
    U32*    pDataLow, 
    U32*    pDataHigh, 
    U32*    pDataFormat,
    U32     BufSize,
    U32*    pNumRetrieved);


/******************************************************************************
 *
 * @Name: HaliAladinDataGetLive()
 *
 * @Description: This function reads data from live DataIn registers
 *
 * @param Port      - Port being monitor
 * @param pDataLow  - Pointer to data buffer for value read from low data register
 * @param pDataHigh - Pointer to data buffer for value read from high data register 
 * @param BufSize   - Size of the data buffers, in number of DWORD entries 
 * @param pNumRetrieved  - actual number of DWORD entries retrieved 
 *
 * @return Return a HALI_ALADIN_STATUS
 *
 *****************************************************************************/
HALI_ALADIN_STATUS HaliAladinDataGetLive(
    U8      Port, 
    U32*    pDataLow, 
    U32*    pDataHigh, 
    U32     BufSize,
    U32*    pNumRetrieved);


/******************************************************************************
 *
 * @Name: HaliAladinStart()
 *
 * @Description: This function enables and starts Aladin on monitoring activity   
 *
 * @param Port  - Port being monitored
 *
 * @note: This function does not return a value
 *
 *****************************************************************************/
void HaliAladinStart(
    U8      Port);


/******************************************************************************
 *
 * @Name: HaliAladinStop()
 *
 * @Description: This function stops monitoring activity on an Aladin 
 *
 * @param Port  - Port being monitored
 *
 * @note: This function does not return a value
 *
 *****************************************************************************/
void HaliAladinStop(
    U8      Port);


/******************************************************************************
 *
 * @Name: HaliAladinRearm()
 *
 * @Description: This function rearms Aladin for a fresh trigger 
 *
 * @param Port  - Port being monitored
 *
 * @note: This function does not return a value
 *
 *****************************************************************************/
void HaliAladinRearm(
    U8      Port);


/******************************************************************************
 *
 * @Name: HaliAladinLTSSMSetup()
 *
 * @Description: This function configures and starts LTSSM monitoring
 *
 * @param Port          - Port to monitor
 * @param EnableTrigger - 1/0: enable Aladin trigger or not
 * @param TriggerValue  - Threshold to use in triggering
 *
 * @return Return a HALI_ALADIN_STATUS
 *
 *****************************************************************************/
HALI_ALADIN_STATUS HaliAladinLTSSMSetup(
    U8      Port, 
    U8      EnableTrigger, 
    U16     TriggerValue);


/******************************************************************************
 *
 * @Name: HaliAladinIsTriggered()
 *
 * @Description: This function checks if Aladin is triggered
 *
 * @param Port  - Port being monitored
 *
 * @return This function returns TRUE if triggered, else FALSE
 *
 *****************************************************************************/
BOOL HaliAladinIsTriggered(
    U8      Port);


/******************************************************************************
 *
 * @Name: HaliAladinCaptureStop()
 *
 * @Description: This function causes an Aladin to stop data capture
 *
 * @param Port  - Port being monitored
 *
 * @return This function does not return a value
 *
 *****************************************************************************/
void HaliAladinCaptureStop(
    U8      Port);


/******************************************************************************
 *
 * @Name: HaliAladinMetaDataGet()
 *
 * @Description: This function returns the meta data regarding Aladin RAM
 *               following Aladin trigger and capture
 *
 * @param Port     - Port being monitored
 * @param pWrap    - to hold RAM wrapped or not 
 * @param pWritePointer - to hold RAM write address
 *
 * @return This function returns a HALI_ALADIN_STATUS
 *
 *****************************************************************************/
HALI_ALADIN_STATUS HaliAladinMetaDataGet(
    U8      Port, 
    U8*     pWrap, 
    U32*    pWritePointer);


/******************************************************************************
 *
 * @Name: HaliAladinRamEntriesCountGet()
 *
 * @Description: This function returns the number of entries din RAM
 *               following Aladin trigger and capture
 *
 * @param Port          - Port being monitored
 * @param pNumEntries   - points to a location to set the number of entries in RAM  
 *
 * @return This function returns a HALI_ALADIN_STATUS
 *
 *****************************************************************************/
HALI_ALADIN_STATUS HaliAladinRamEntriesCountGet(
    U8      Port,
    U32*    pNumEntries);

 
#endif  /* _HALI_ALADIN_H_INC */
 

