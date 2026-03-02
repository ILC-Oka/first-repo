#!/bin/bash

ma=`ifconfig eth0|grep HWaddr|awk '{print $5}'`
mh=${ma:0:2}${ma:3:2}${ma:6:2}${ma:9:2}${ma:12:2}${ma:15:2}
mn=$((0x${mh}))
# echo ${ma} ${mh} ${mn}

#tp=`/fr0/fgw/TS_20|awk -F '_' '{print $2}'`	## Old path of TS_20 binary
tp=`/usr/bin/TS_20|awk -F '_' '{print $2}'`		## [Agiliad change] correct path of TS_20 binary
#t1=${tp:0:4}									## the value of t1="NS8-" for NS8; which is not correct
t1=`printf "${tp}" | awk -F'-' '{print $1}'`	## [Agiliad change] to have correct value of t1 for all hardwares (i.e. NS8, NS10, NS12 nad NS15)
#echo ${tp} ${t1}

case ${t1} in
  "NS8")
	ma0=0
	sn0=0
	cnt=10000
	#prc=67D	#prc code in Hexadecimal
	prc=1661	#[Agiliad change] prc code in decimal
	;;
  "NS10")
	ma0=0
	sn0=0
	cnt=10000
	#prc=67C	#prc code in Hexadecimal
	prc=1660	#[Agilida change] prc code in decimal
	;;
  "NS12")
	ma0=0
	sn0=0
	cnt=10000
	#prc=67B	#prc code in Hexadecimal
	prc=1659	#[Agiliad change] prc code in decimal
	;;
  "NS15")
	ma0=0
	sn0=0
	cnt=10000
	#prc=014	#prc code in Hexadecimal
	prc=20		#[Agiliad change] prc code in decimal
	;;
  *)
	exit 1
esac

of=`expr ${mn} - ${ma0}`
op=`expr ${of} % ${cnt}`
sn=`expr ${op} + ${sn0}`

/fr0/fgw/setINI /r0/etc/CIPCore.ini Identity SerialNumber ${sn}
/fr0/fgw/setINI /r0/etc/CIPCore.ini Identity ProductCode  ${prc}
/fr0/fgw/setINI /r0/etc/CIPCore.ini Identity ProductName  ${tp}
