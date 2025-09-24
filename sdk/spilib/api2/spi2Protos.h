/**
 * @file spi2Protos.h
 *
 * @brief This contains prototypes used in the SPI2 API
 *
 * @copyright Copyright 2019-2022 Broadcom. All Rights Reserved.
 *            Broadcom Confidential, The term “Broadcom” refers
 *            to Broadcom Inc. and/or its subsidiaries.
 *
 */

#ifndef SPI2_PROTOS_H
#define SPI2_PROTOS_H

/*************************************************************************************************
 *
 *  These prototypes describe API functions that are implemented by the SPI2 library.
 *
 *************************************************************************************************/
/**
 * @brief This returns a 32-bit value indicating the revision
 *        level of the library.  This should be made readily
 *        available from a user interface for verification.
 *
 * @return 32-bit binary version number
 */
U32 spi2LibraryVersion(void);

/**
 * @brief This function must be called before any API call that
 *        uses the given input structure.   This function will
 *        discover a flash device attached to the associated
 *        chip select described in the parameter block and
 *        return discovery data.
 *
 * @param PtrSpiParams (input and output) Pointer to structure
 *                     initialized by init.   This structure
 *                     should be passed into subsequent calls
 *
 * @retval SPI_STATUS_SUCCESS
 * @retval SPI_STATUS_NULL_POINTER -   Null parameter passed in
 * @retval SPI_STATUS_FAILURE -        Unable to retrieve device
 *         ID
 * @retval SPI_STATUS_UNKNOWN_DEVICE - Unrecognized device
 *         response
 * @retval SPI_STATUS_INVALID_VALUE -  Invalid SramBufferSize or
 *         other value
 *
 * @note This must be called before using most other SPI2
 *       functions
 * @note Requires pre-initialization of structure contents. see
 *       SPI2 library specification.
 */
SPI_STATUS spi2FlashInit(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams);

/**
 * @brief Finds and initializes NVSRAM devices
 *
 * @param PtrSpiParams (input and output) Pointer to structure
 *                     initialized by init.   This structure
 *                     should be passed into subsequent calls
 *
 * @return SPI_STATUS_SUCCESS if successful, otherwise other
 *         error SPI_STATUS
 * @note Requires pre-initialization of structure contents. see
 *       SPI2 library specification.
 */
SPI_STATUS spi2NvsramInit(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams);

/**
 * @brief Clears or Sets the Quad Enable bit in a Cypress NVSRAM
 *        for test purposes.  This allows one to verify NVSRAM
 *        init.
 *
 * @param PtrSpiParams (input and output) Pointer to
 *                     NVSRAM structure initialized by init.
 *                     This structure should be passed into
 *                     subsequent calls
 * @return SPI_STATUS_SUCCESS if successful, otherwise other
 *         error SPI_STATUS
 * @note Requires pre-initialization of structure contents. see
 *       SPI2 library specification.
 */
SPI_STATUS spi2DeviceActivateQuadModeNVSRAM(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams);

/**
 * @brief Discovers parameters for SPI flash and RAM devices.
 *         It first attempts to discover flash parts then, upon
 *         failing, attempts to find a RAM part.  Other devices
 *         may be supported in future revisions.
 *
 * @param PtrSpiParams (input and output) Pointer to structure
 *                     initialized by init.   This structure
 *                     should be passed into subsequent calls
 *
 * @return SPI_STATUS_SUCCESS if successful, otherwise other
 *         error SPI_STATUS
 * @note Requires pre-initialization of structure contents. see
 *       SPI2 library specification.
 */
SPI_STATUS spi2DiscoverDevice(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams);

/**
 * @brief Performs a soft reset of the SPI flash.
 *
 * @param PtrSpiParams Pointer to structure initialized by init.
 *
 * @retval SPI_STATUS_SUCCESS
 * @retval SPI_STATUS_NULL_POINTER
 *
 * @note PtrSpiParams must first be initialized.
 * @note This is generally not necessary as the device is
 *       required to be reset by a dedicated reset pin for this
 *       library to function and should be ok after that.
 *****************************************************************************/
SPI_STATUS spi2FlashReset(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams);

/**
 * @brief This function erases the flash device described by the
 *        input parameter block from the sector containing the
 *        offset to the sector containing the offset calculated
 *        by the offset plus the length.
 *
 * @param PtrSpiParams Pointer to structure initialized by init.
 * @param Offset offset from the start of the flash
 * @param Length minimum number of bytes to erase
 *
 * @retval SPI_STATUS_SUCCESS
 * @retval SPI_STATUS_TIMEOUT
 * @retval SPI_STATUS_NULL_POINTER - Null pointer provided
 * @retval SPI_STATUS_FLASH_ERASE_BLOCKED - Sector erase not supported
 * @retval SPI_STATUS_INVALID_VALUE - Invalid offset or length provided or
 *                                    IsFlash is false.
 *
 * @note PtrSpiParams must first be initialized.
 */
SPI_STATUS spi2FlashEraseArea(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams, U32 Offset, U32 Length );


/**
 * @brief This function erases the entire flash device described
 *        by the input parameter block using a common command
 *        typically called bulk or chip erase. It should be only
 *        used for cases when firmware timing allows it to
 *        complete. It may take up to 6 minutes.
 *
 *
 * @param PtrSpiParams Pointer to structure initialized by init.
 *
 * @retval SPI_STATUS_SUCCESS
 * @retval SPI_STATUS_TIMEOUT
 * @retval SPI_STATUS_NULL_POINTER - Null pointer provided
 * @retval SPI_STATUS_FLASH_ERASE_BLOCKED - Sector erase not supported
 * @retval SPI_STATUS_INVALID_VALUE - Invalid offset or length provided or
 *                                    IsFlash is false.
 *
 * @note PtrSpiParams must first be initialized.
 */
SPI_STATUS spi2FlashChipErase(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams);

/**
 * @brief This function erases the flash device described by the
 *        input parameter block from the sector containing the
 *        offset to the sector containing the offset calculated
 *        by the offset plus the length.  If the sector is
 *        already blank it will just return success.  This
 *        routine starts at the region referenced by EraseIndex
 *        and thus for uniform architectures essentially just
 *        uses that EraseBlock.
 *
 * @param PtrSpiParams Pointer to structure initialized by
 *                     spiInit.
 * @param Offset offset from the start of the flash
 * @param Length minimum number of bytes to erase
 * @param EraseIndex - starting erase index.  Should be zero if
 *                   multi-sector-size not enabled. Otherwise
 *                   the targeted index of EraseBlock[].  Bad
 *                   values result in use of index 0.
 *
 * @retval SPI_STATUS_SUCCESS
 * @retval SPI_STATUS_TIMEOUT
 * @retval SPI_STATUS_NULL_POINTER - Null pointer provided
 * @retval SPI_STATUS_FLASH_ERASE_BLOCKED - Sector erase not supported
 * @retval SPI_STATUS_INVALID_VALUE - Invalid offset or length provided or
 *                                    IsFlash is false.
 */
SPI_STATUS spi2FlashEraseAreaBySize(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams, U32 Offset, U32 Length, U32 EraseIndex );

/**
 * @brief This function will manually create packets on the SPI
 *        bus to read a flash device's data.  It will place the
 *        data in the input buffer when successful.
 *
 * @param PtrSpiParams Pointer to structure initialized by
 *                     spiInit.
 * @param PtrData (output) Pointer to a buffer for the flash
 *                data
 * @param Offset Offset from the base of the flash
 * @param Length Length of proposed data transfer and size of
 *               the buffer.
 *
 * @retval SPI_STATUS_SUCCESS (data is stored in PtrData buffer)
 * @retval SPI_STATUS_NULL_POINTER
 * @retval SPI_STATUS_CHIPSELECT_INVALID
 * @retval SPI_STATUS_UNSUPPORTED_MODE
 *
 * @note PtrSpiParams must first be initialized.
 */
SPI_STATUS spi2FlashManualReadData(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams, PU8 PtrData, U32 Offset, U32 Length);

/**
 * @brief This function will manually create packets on the SPI
 *        bus to read a flash device's data.  It will place the
 *        data in the input buffer when successful.  This
 *        function exclusively uses serial mode so it should be
 *        compatible with all chips
 *
 * @param PtrSpiParams Pointer to structure initialized by
 *                     spiInit.
 * @param PtrData (output) Pointer to a buffer for the flash
 *                data
 * @param Offset Offset from the base of the flash
 * @param Length Length of proposed data transfer and size of
 *               the buffer.
 *
 * @retval SPI_STATUS_SUCCESS (data is stored in PtrData buffer)
 * @retval SPI_STATUS_NULL_POINTER
 * @retval SPI_STATUS_CHIPSELECT_INVALID
 * @retval SPI_STATUS_UNSUPPORTED_MODE
 *
 * @note SPI flash must first be initialized.
 */
SPI_STATUS spi2FlashManualSerialReadData(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams,
                                    PU8 PtrData, U32 Offset, U32 Length);

/**
 * @brief This function sends an (8-bit) command and
 *        (optionally) an address then retrieves the response
 *        (if any) or sends data using manual mode based upon
 *        command type.
 *
 * @param PtrSpiParams Pointer to structure initialized by
 *                     spiInit.
 * @param Command       8-bit command
 * @param Address       Address (if AddrBytes != 0)
 * @param Bytes         Number of bytes to transfer
 * @param PtrData       Pointer to data buffer
 *
 * @return SPI_STATUS
 *
 *****************************************************************************/
SPI_STATUS spi2ManualCommand(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams,
                             U32 Command,
                             U32 Address,
                             U32 Bytes,
                             U8 *PtrData);

/**
 * @brief Performs a write to SPI flash.  PageSizes,
 *        misalignements and other requirements will be noted
 *        and followed.
 *
 * @param PtrSpiParams Pointer to structure initialized by
 *                     spiInit.
 * @param PtrData      Source data to write
 * @param Offset       Offset from the base of the flash
 * @param Length       Length to write
 *
 * @retval SPI_STATUS_SUCCESS
 * @retval SPI_STATUS_NULL_POINTER
 * @retval SPI_STATUS_FLASH_SECTOR_LOCKED
 * @retval SPI_STATUS_CHIPSELECT_INVALID
 * @retval SPI_STATUS_AUTO_WRITE_ABORT
 * @todo add other status codes
 *
 * @note PtrSpiParams needs to be initialized.
 *****************************************************************************/
SPI_STATUS spi2FlashWriteData(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams, PU8 PtrData,
                               U32 Offset, U32 Length);

/**
 * @Name: spi2FlashWriteDataNoVerify()
 *
 * @Description: Performs a write to SPI flash and does not
 *             verify the result.  This is not recommended as
 *             flash devices do not necessarily timeout or have
 *             any other indication that a write failed.
 *
 * @param PtrSpiParams Pointer to structure initialized by
 *                     spiInit.
 * @param PtrData      Source data to write
 * @param Offset       Offset from the base of the flash
 * @param Length       Length to write
 *
 * @retval SPI_STATUS_SUCCESS
 * @retval SPI_STATUS_NULL_POINTER
 * @retval SPI_STATUS_FLASH_SECTOR_LOCKED
 * @retval SPI_STATUS_CHIPSELECT_INVALID
 * @retval SPI_STATUS_AUTO_WRITE_ABORT
 * @todo add other status codes
 *
 * @note SPI flash needs to be initialized.
 *****************************************************************************/
SPI_STATUS spi2FlashWriteDataNoVerify(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams, PU8 PtrData,
                                      U32 Offset, U32 Length);


/**
 * @brief This function will print ascii translated versions of
 *        important registers for the given parameter block.
 *
 * @param PtrSpiParams - pointer to params structure
 *
 * @retval SPI_STATUS_SUCCESS
 * @retval SPI_STATUS_NULL_POINTER
 * @retval SPI_STATUS_CHIPSELECT_INVALID
 * @note PtrSpiParams needs to be initialized. Write must occur
 *       within a single sector.
 */
extern SPI_STATUS spi2PrintRegs(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams);

/**
 * @brief these are not implemented yet
 */
/**
 * @brief Enable Flash program Erase suspend for selected chip
 *   select.
 *
 * @param  PtrSpiParams - Global structure with SPI flash
 *                      details
 *
 * @retval SPI_STATUS_SUCCESS
 * @retval SPI_STATUS_NULL_POINTER
 * @retval SPI_STATUS_CHIPSELECT_INVALID
 *
 * @note PtrSpiParams needs to be initialized before calling
 *       this API.
 *****************************************************************************/
SPI_STATUS spi2FlashEnableSuspend( PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams );

#if SPI_SUPPORT_LOCK_UNLOCK
__clnk SPI_STATUS spi2FlashSectorLockUnlock(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams, U32 SectorOffset, SPI_FLASH_LOCK_TYPE LockType, U32 Count, SPI_FLASH_SECTOR_ACTION Action);
__clnk SPI_FLASH_LOCK_STATUS spi2FlashSectorLockStatus(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams, U32 SectorOffset, SPI_FLASH_LOCK_TYPE LockType);
#endif

/**
 * @brief This API handles the SPI interrupts.
 *
 * @param  PtrSpiParams - Global structure with SPI flash
 *                      details
 *
 * @retval SPI_STATUS_SUCCESS
 * @retval SPI_STATUS_NULL_POINTER
 * @retval SPI_STATUS_CHIPSELECT_INVALID
 *
 * @note Right now, only flash suspend interrupt is handled.
 * @note Chip specific interrupt handler shall invoke this function.
 *       The chip specific interrupt handler shall not take any action other
 *       than calling this function.
 *****************************************************************************/
SPI_STATUS spi2FlashIntHandler( PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams );


/*************************************************************************************************
 *
 *  These function are required to be implemented by the user.
 *  THese are calls made by the SPI2 library to the user.
 *
 *************************************************************************************************/

/**
 * @brief When SPI2 calls this function, the user should not return until
 *        at least the number of microseconds specified.  Preferable the delay
 *        should be within a microsecond of the specified time.
 *
 * @param Usec  Minimum number of microseconds to delay
 */
extern void spi2ExtDelayUSec( U32 Usec );

/**
 * @brief Return to SPI2 a 32-bit value, representing
 *        microseconds, from a continuously incrementing
 *        counter.
 *
 * @return U32 Number of microseconds since last call from this
 *         function.
 */
extern U32  spi2ExtGetUSecTimer( void );

/**
 * @brief wrapper for user memcpy
 *
 * @param PtrDst Pointer to destination
 * @param PtrSrc Pointer to source
 * @param size
 */
void spi2MemCpy(void *PtrDst, void *PtrSrc, U32 size);

/**
 * @brief This function is called by SPI2 library to force a memory synchronization.
 *        For onboard processor operations this is generally called to ensure that
 *        All prior memory operations have made it to their destinations.
 *        This may include a memory read back operation in some processor and therefore
 *        the SPI2 library give the user the offset from the base of the registers
 *        which might be used for such an operation.
 *        ARM Example:
 *            dmb;
 *        PPC Example:
 *            U32 scratch;
 *            volatile U32 *PtrRegister = (RegsBase + regOffset);
 *            scratch = *PtrRegister;
 *            eieio;
 *
 * @param regOffset Offset from the register to read if necessary
 * @param lengthInDword Number of Dwords to read
 */
extern void spi2ExtMemorySync( U32 regOffset, U32 lengthInDword  );

#if SPI2_DEBUG

/*
 * if SPI2_DEBUG is 1 then the library will contain the following variables
 */
/**
 * @brief This is a constant array of pointers to constant string data.
 *        This is indexed by the print routines for the purpose of debug.
 *        This array is gSpi2NumDbgStrings in size;
 */
extern const char * const gSpi2DbgStrings[];

/**
 * @brief This is the number of elements in the
 *        gSpi2DbgStrings[] array;
 */
extern const U32 gSpi2NumDbgStrings;

/**
 * @brief This is the number of elements in the
 *        gSpi2AvgDbgStrings[] array;
 */
extern const U32 gSpi2AvgNumDbgStrings;

/**
 * @brief This is a constant array of pointers to constant string data.
 *        This is indexed by the print routines for the purpose of debug.
 *        This array is gSpi2AvgNumDbgStrings in size;
 */
extern const SPI2_DBG_STRING_TBL gSpi2AvgDbgStrings[];

/*
 * if SPI2_DEBUG is 1 then the user must also implement the follownig Print functions.
 */

/**
 * @brief This function will request the user print a string to
 *        the console or other usable apparatus such as a ring
 *        buffer (when available)
 *
 * @param level Enumerated error level for filtering
 * @param StringIndex Index for the C-style formatting string
 *                    (no parameters)
 */
extern void spi2ConsolePrint0(SPI2_PRINTF_ERR_LEVEL_ENUM Level, U32 StringIndex);

/**
 * @brief This function will request the user print a string to
 *        the console or other usable apparatus such as a ring
 *        buffer (when available)
 *
 * @param level Enumerated error level for filtering
 * @param StringIndex Index for the C-style formatting string
 * @param Arg1 Argument for the print string
 */
extern void spi2ConsolePrint1(SPI2_PRINTF_ERR_LEVEL_ENUM Level,  U32 StringIndex, U32 Arg1);

/**
 * @brief This function will request the user print a string to
 *        the console or other usable apparatus such as a ring
 *        buffer (when available)
 *
 * @param level Enumerated error level for filtering
 * @param StringIndex Index for the C-style formatting string
 * @param Arg1 Argument for the print string
 * @param Arg2 Argument for the print string
 */
extern void spi2ConsolePrint2(SPI2_PRINTF_ERR_LEVEL_ENUM Level,  U32 StringIndex, U32 Arg1, U32 Arg2);

/**
 * @brief This function will request the user print a string to
 *        the console or other usable apparatus such as a ring
 *        buffer (when available)
 *
 * @param level Enumerated error level for filtering
 * @param StringIndex Index for the C-style formatting string
 * @param Arg1 Argument for the print string
 * @param Arg2 Argument for the print string
 * @param Arg3 Argument for the print string
 */
extern void spi2ConsolePrint3(SPI2_PRINTF_ERR_LEVEL_ENUM Level,  U32 StringIndex, U32 Arg1, U32 Arg2, U32 Arg3);

/**
 * @brief This function will request the user print a string to
 *        the console or other usable apparatus such as a ring
 *        buffer (when available)
 *
 * @param level Enumerated error level for filtering
 * @param StringIndex Index for the C-style formatting string
 * @param Arg1 Argument for the print string
 * @param Arg2 Argument for the print string
 * @param Arg3 Argument for the print string
 * @param Arg4 Argument for the print string
 */
extern void spi2ConsolePrint4(SPI2_PRINTF_ERR_LEVEL_ENUM Level,  U32 StringIndex, U32 Arg1, U32 Arg2, U32 Arg3, U32 Arg4);

#else
#define spi2ConsolePrint0(LEVEL,FORMAT)
#define spi2ConsolePrint1(LEVEL,FORMAT,ARG1)
#define spi2ConsolePrint2(LEVEL,FORMAT,ARG1,ARG2)
#define spi2ConsolePrint3(LEVEL,FORMAT,ARG1,ARG2,ARG3)
#define spi2ConsolePrint4(LEVEL,FORMAT,ARG1,ARG2,ARG3,ARG4)
#endif /* SPI2_DEBUG */


/* These are not implemented yet */
/**
 * @brief Wrapper for spi suspension synchronization handling.
 *        Other projects need to disable interrupts here.  IT
 *        does not.
 *
 * @param PtrSpiParams - pointer to params structure
 *
 * @return SPI_CRIT_SEC_CONTEXT
 */
extern SPI_CRIT_SEC_CONTEXT spi2ExtEnterCriticalSection( PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams );


/**
 * @brief Wrapper for spi suspension synchronization handling.
 *        Other projects need to enable interrupts here.  IT
 *        does not.
 *
 * @param PtrSpiParams - pointer to params structure
 *
 * @return SPI_CRIT_SEC_CONTEXT
 */
extern void spi2ExtExitCriticalSection( PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams,
                                        SPI_CRIT_SEC_CONTEXT CrtEntryContext );


/**
 * @brief This structure is used to pass to the user the
 *        internal properties of a given SPI command.  This
 *        allows the definitions to remain private and vary
 *        without changing meaning. Also, there are internal
 *        functions (some INLINE) that return these values so
 *        this allows them to stay private.
 */
typedef struct
{
    U8 AddressBits; /* 0, 24 or 32 from spi2CommandAddrBits */
    U8 AddrMode;    /* Address mode to use (serial,dual, quad) SPI_REG_MANUAL_MODE_xx */
    U8 DataMode;    /* Data mode to use (serial,dual, quad) SPI_REG_MANUAL_MODE_xx  */
    U8 DataBE;      /* Data is big endian */

    U8 AddrDummyBits; /* Number of dummy bits in Address phase */
    U8 IsWrite;     /* TRUE if is write cycle */
    U8 MinDiv;      /* Minimum Clock Div */
    U8 Reserved7;

    U8 IsPgSusp;    /* Is a page write suspendable command */
    U8 IsEraseSusp; /* Is an erase suspendable command */
    U8 Reserved10;
    U8 Reserved11;
} SPI2_INT_PROPERTIES;

typedef union
{
    SPI2_INT_PROPERTIES Prop;
    U32                 Dword[sizeof(SPI2_INT_PROPERTIES)/sizeof(U32)];
} SPI2_INT_PROPERTIES_UNION;

/**
 * @brief Get properties of a given SPI command
 *
 * @param Command - 8-bit SPI command
 * @param PtrProperties - returned properties
 * @param DevType to check if SPI flash part or not
 *
 * @return BOOL - TRUE if valid, FALSE if not
 *
 * @note This function deos not check for DevType=0
 */
BOOL spi2CommandProperties(U8 Command, SPI2_INT_PROPERTIES *PtrProperties, U32 DevType);


/**
 * @brief This function will attempt to read the current setting
 *        of the block protect bits and return the size
 *        associated with it.
 *
 * @param PtrSpiParams Pointer to structure initialized by
 *                     spiInit.
 * @param PtrSize      Pointer to a location to write size in
 *                     Kilobytes
 *
 * @retval SPI_STATUS_SUCCESS
 * @retval SPI_STATUS_TIMEOUT
 * @retval SPI_STATUS_NULL_POINTER - Null pointer provided
 * @retval SPI_STATUS_UNKNOWN_DEVICE - Device BP not currently
 *         supported
 * @retval SPI_STATUS_INVALID_VALUE - BP setting not supported
 */
SPI_STATUS spi2FlashReadBlockProtect(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams, U32 *PtrSize );

/**
 * @brief This function will attempt to set the block protect
 *        (BP) bits with the specified size
 *
 * @param PtrSpiParams Pointer to structure initialized by
 *                     spiInit.
 * @param KBytes       Size of protected area in kilobytes
 *
 * @retval SPI_STATUS_SUCCESS
 * @retval SPI_STATUS_TIMEOUT
 * @retval SPI_STATUS_NULL_POINTER - Null pointer provided
 * @retval SPI_STATUS_UNKNOWN_DEVICE - Device BP not currently
 *         supported
 * @retval SPI_STATUS_INVALID_VALUE - KBytes not currently
 *         supported
 */
SPI_STATUS spi2FlashSetBlockProtect(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams, U32 KBytes );

/**
 * @brief This function will print block protect configuration
 *        information to the debug buffer
 *
 * @param PtrSpiParams Pointer to structure initialized by
 *                     spiInit.
 *
 * @retval SPI_STATUS_SUCCESS
 * @retval SPI_STATUS_TIMEOUT
 * @retval SPI_STATUS_NULL_POINTER - Null pointer provided
 * @retval SPI_STATUS_UNKNOWN_DEVICE - Device BP not currently
 *         supported
 */
SPI_STATUS spi2FlashPrintBlockProtect(PTR_SPI2_LIB_DEVICE_PARAMS PtrSpiParams );

/**
 * @brief This function is a wrapper for the C memset function.
 *        It is used for misc emulation scenarios where an
 *        optimized fill function is needed for speed.
 *
 *
 */

/**
 *
 * @brief This function is a wrapper for the C memset function.
 *        It is used for misc emulation scenarios where an
 *        optimized fill function is needed for speed.
 *
 * @param PtrMem - Pointer to memory area to be set
 * @param Value - value to which the memory will be set.  This
 *              is passed as an int but it is treaded as an
 *              unsigned char conversion.
 * @param Bytes - number of bytes (must be 4*N)
 *
 */
void spi2MemSet(U32 *PtrMem, U32 Value, U32 Bytes);

#endif /* SPI2_PROTOS_H */

