#! /bin/bash

cd /r0/etc
p=/fr0/fgw

scm_s(){
	grep -w $1 /r0/tmp_srv
	if [ $? -eq 0 ]; then
		${p}/$2 &
	fi
}

scm_p(){
	grep -w $1 /r0/tmp_srv
	if [ $? -eq 0 ]; then
		${p}/$2 -n $3 &
	fi
}

# scm_n(){
# 	grep -w $1 /r0/tmp_srv
# 	if [ $? -eq 0 ]; then
# 		nice -n -10 ${p}/$2 -n $3 &
# 	fi
# }
scm_n(){
	grep -w $1 /r0/tmp_srv
	if [ $? -eq 0 ]; then
		${p}/$2 -n $3 &
	fi
}

# it cannot work correct when the commented "Services" key exists.
grep "Services=" /r0/etc/FgwAPT.ini >/r0/tmp_srv

${p}/CPU_UNIT &

mknod /dev/cxdcom c 61 0

${p}/FgwUSB &

scm_s ETN FgwEtn
scm_s APETN ApEtn
scm_s ETN_CIP CIPCore

scm_p HLK0 Sway 0
scm_p HLK1 Sway 1
scm_n NTLK0 Ntlk 0
scm_n NTLK1 Ntlk 1
# gdbserver :2345 /fr0/fgw/Ntlk -n 0  &
#  /fr0/fgw/Ntlk -n 0  &
scm_p MVEN0 MVEN 0
scm_p MVEN1 MVEN 1
scm_p MEMLINK0 MEMLINK 0
scm_p MEMLINK1 MEMLINK 1
scm_p BCR0 Barcode 0
scm_p BCR1 Barcode 1

