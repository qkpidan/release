#!/bin/bash
###########################################################################
#                                                                         #
#  (c) 2021 Broadcom. All Rights Reserved. Broadcom Confidential.         #
#  The term "Broadcom" refers to Broadcom Inc. and/or its subsidiaries.   #
#                                                                         #
###########################################################################
#
#           Name:  applyA0ImageWorkaround.sh
#          Title:  Application of image workarounds for Atlas2 A0 silicon
#     Programmer:  Venkatesh Paulsamy
#  Creation Date:  April 09, 2021
#
#   Version History
#   ---------------
#
#   Date      Who       Description
#   --------  ---       -------------------------------------------------------
#   04/09/21  VP        DCSG00937183: Initial version
#
# Description
# ------------
#   The script applies the workarounds for known A0 errata that are related
# to the composition of the firmware image. This should be run after the FW
# is built or customized using custom_image.pl as a post-processing step.
#
# Applies the following workaround(s):
# - DCSG00925321 (IBR checksum calculation overruns the intended FW image size)
#
############################################################################

if [ $# -lt 1 -o "$1" = "-h" -o "$1" = "--help" ]; then
    echo "Usage: $0 <SwMode> <Atlas2Firmware.fw> [-d(1|2)]"
    echo "       where:"
    echo "       <SwMode> 0: BSW, 1: SSW 2: CustomizedFW (via custom_image.pl script)"
    exit 1
fi

#@ debug printf
dprintf()
{
    [ -n ${SCRIPTVERBOSE:-""} ] && printf "$@"
}

# Build top-level directory 
BLD_ROOT_DIR=../..

field1w=20
SWMODE=$1
FWIMAGE=$(basename $2)
OUTPATH=$(dirname $2)

SCRIPTVERBOSE=""
if [ -n $2 ]
then
    if [ "$3" = "-d1" ]; then
        SCRIPTVERBOSE=-v
    elif [ "$3" = "-d2" ]; then
        SCRIPTVERBOSE=-vv
    fi
fi

# Apply workaround for HWErrata DCSG00925321

fw_image=$OUTPATH/$FWIMAGE
fw_image_padded=$OUTPATH/${FWIMAGE%.fw}_recovery.fw

pad_len=$( od -v -A n -j 0x30 -w4 -t u4 $fw_image | head -1)

if (( $pad_len % 4 ))
then
    printf "ERROR: FW image size 0x%X is not a multiple of 4B\n" pad_len
    return 1
fi

pad_len=$(printf "%d" $(( $pad_len*3 )))

dprintf "%-${field1w}s: %s\n" 'FW image' $fw_image
dprintf "%-${field1w}s: 0x%X (%d) bytes\n" 'FW image size' $pad_len $pad_len

cp ${fw_image} ${fw_image_padded}
dd bs=1 count="$pad_len" if=/dev/zero >> ${fw_image_padded} 2> /dev/null

if [ ! -z $SCRIPTVERBOSE ]; then
    dprintf "\n"
    printf "FW image is extended by 3x the size of FW and filled with zeros.\n"
    dprintf "%-${field1w}s: %s\n" "FW image (Padded)" ${fw_image_padded}
fi
