;***********************************************************************
;*                                                                     *
;*  (c) 2016 Broadcom. All Rights Reserved. Broadcom Confidential.     *
;*  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.*
;*                                                                     *
;***********************************************************************
;*           Name:  ramNvdata.s
;*          Title:  Default NVDATA for RAM builds
;*     Programmer:  Kevin Mocklin
;*  Creation Date:  Feb 22, 2016
;*
;*  Version History
;*  ---------------
;*
;*  Date      Who   Description
;*  --------  ---   ----------------------------------------------------
;*  08/29/16  BP    SCGCQ01170352: Updated naming for Atlas
;*  02/22/16  KAM   SCGCQ01034305: Initial Version.
;*
;*
;* Description
;* ------------
;*  This file is used only for the RAM DEBUG build and includes the 
;*  global symbols marking the beginning and end of the default NVDATA.
;*  It also includes the NVDATA itself.
;*
;*----------------------------------------------------------------------
;*

    AREA  Init, Data, READONLY

    EXPORT __NVDATA_START__
    EXPORT __NVDATA_END__

__NVDATA_START__                   ;global symbol to the start of the nvdata
   ; __NVDATABIN__ should be passed in via --predefine from the makefile and contain
   ; the name of the NVDATA binary (e.g., pci4armMfg.bin).
    incbin $__NVDATABIN__          ;Include file search paths apply
__NVDATA_END__                     ;global symbol to the end of the nvdata

    END
