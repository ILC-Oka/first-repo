#!/bin/bash

#****************************************
#** Auto Bakup Program (BANK3 download)**
#****************************************

/fr0/run/Panel_01 3 d
status=$?
led_ctrl 2 0
pkill led_ctrl
if [ ${status} -ne 0 ]
then
    led_ctrl 0 2 &
else
    led_ctrl 1 2
fi
