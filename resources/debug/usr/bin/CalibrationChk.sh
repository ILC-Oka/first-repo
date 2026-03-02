#!/bin/bash

################################################################################################
# Touch Calibration Troubleshoot                                                               #
# If Wrong Calibration is detected , NSV3 Hardware will Restart with default Touch Calibration #
################################################################################################

FILE="/etc/X11/xorg.conf.d/99-tslib-touch.conf"

SWAPAXES=`grep "SwapAxes" $FILE | awk -F'\t' '{printf $4}' | sed 's/"//g'`
COORDINATES=`grep "Calibration" $FILE | awk -F'\t' '{printf $4}' | sed s'/"//g'`

X1=`printf "$COORDINATES" | awk '{printf $1}'`
X2=`printf "$COORDINATES" | awk '{printf $2}'`
X3=`printf "$COORDINATES" | awk '{printf $3}'`
X4=`printf "$COORDINATES" | awk '{printf $4}'`

echo ${SWAPAXES},${X1},${X2},${X3},${X4}
if [ ${SWAPAXES} -ne 1 -a $(($X2-$X1)) -ge 900 -a $(($X4-$X3)) -ge 900 ] 
then
	echo "OK"
	# [Driver "evdev"]の追加
	grep -q '^[[:space:]]*Driver[[:space:]]*"evdev"' "$FILE" || sed -i '/MatchProduct/a\        Driver "evdev"' "$FILE"
else
	echo "NOT OK"
	rm -rf /etc/X11/xorg.conf.d/99-tslib-touch.conf
	touch /etc/init.d/.calibrationError
	cp /fr0/other/99-calibration.conf /etc/X11/xorg.conf.d/99-tslib-touch.conf
fi
