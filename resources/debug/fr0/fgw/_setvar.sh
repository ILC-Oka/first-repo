#! /bin/bash

if [ ! -d /var/volatile/fgw ] ; then
	mkdir /var/volatile/fgw
	mkdir /var/volatile/fgw/event
	mkdir /var/volatile/fgw/shm
	mkdir /var/volatile/fgw/msg
fi
if [ ! -e /var/fgw ] ; then
	ln -s /var/volatile/fgw /var/fgw
fi

