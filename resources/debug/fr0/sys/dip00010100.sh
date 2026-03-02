#!/bin/bash

#****************************************
#** Auto Bakup Program (BANK3 upload)**
#****************************************

/fr0/run/Panel_01 3 u
status=$?
led_ctrl 2 0
pkill led_ctrl
if [ ${status} -ne 0 ]
then
    led_ctrl 0 2 &
else
    led_ctrl 1 2
fi
