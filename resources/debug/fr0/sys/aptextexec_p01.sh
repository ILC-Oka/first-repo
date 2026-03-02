#!/bin/bash
selfHWchk o
ret_syschk=$?
selfHWchk f

#language check
selfHWchk i
sysini=$?

#breif hardware check
selfHWchk p
ret_tp=$?
echo ${ret_tp}
#CF check (sram_chk)
selfHWchk l
ret_cf=$?

#sleep to check backlight
selfHWchk b

#**** error output ****

if [ ${ret_tp} -ne 0 ]  ||  [ ${ret_cf} -eq -4 ] ||  [ ${ret_cf} -eq -5 ] ||  [ ${ret_syschk} -lt 0 ]
then
    start &
    if [ ${ret_syschk} -lt 0 ]
     then
	led_ctrl 1 0
	led_ctrl 0 1
	if [ ${sysini} ] &&  [ 1 -eq 1 ]
	then
	myhello "ERROR No.12 : Installed system program is"
	myhello "   not applicable for this hardware :        "
	myhello "   Please reinstall the system program       "
	else
	echo "hjhh"
	fi
    fi
    if [ ${ret_tp} -lt 0 ]
    then
	led_ctrl 1 0
	led_ctrl 0 1
	if [ ${sysini} ] &&  [ 1 -eq 1 ]
	then
	    myhello "** ERROR No.11 : Device check program Error :"
	    myhello "   Please reinstall the system program :     "
	    myhello "   Touch the screen to continue              "
	else
	echo "hello"
	fi
    elif [ ${ret_tp} -gt 0 ]
    then
	led_ctrl 1 0
	led_ctrl 0 1
	if [ ${sysini} ] &&  [ 1 -eq 1 ]
	then
	    myhello "** ERROR No.11 : Device check program Error :"
	    myhello "   Please reinstall the system program :     "
	    myhello "   Touch the screen to continue              "
	else
	echo "hello"
	fi
    fi
     if [ ${ret_cf} -eq -4 ] ||  [ ${ret_cf} -eq -5 ]
	then
	    led_ctrl 1 0
	    led_ctrl 0 1
	    if [ ${sysini} ] &&  [ 1 -eq 1 ]
		then
		myhello "ERROR No.12 : Installed system program is"
		myhello "   not applicable for this hardware :        "
		myhello "   Please reinstall the system program       "
	    else
	    echo "hello"
    fi	    fi	

fi

#**** myhello terminate *****
pkill start

#**** execute CF transfer ****
/fr0/run/makedatamod_linux
/fr0/run/Panel_01 s
ret=$?

#* LED RED blink if error
if [ ${ret} -ne 0 ]
then
    led_ctrl 1 0
    led_ctrl 0 2 &
fi

/fr0/sys/aptstart_run.sh
/fr0/run/selfreset
