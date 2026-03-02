#!/bin/bash

cd "$(dirname "$0")"

cp ../../libs/FgwLinux/Release/binARM/Sway fr0/fgw/

cp ../../libs/CIPCore/ARM/lib/libCIPcoreApiLib.so fr0/run/
cp ../../libs/CIPCore/ARM/bin/CIPCore fr0/fgw/
cp ../../libs/FgwLinux/Release/libARM/libEmAccessCS1Inner.so fr0/run/libEmAccessCS1Inner.so.2.8
cp ../../libs/FgwLinux/Release/libARM/libEmAccessFile.so fr0/run/libEmAccessFile.so.2.8
cp ../../libs/FgwLinux/Release/libARM/libEmAccessFINS.so fr0/run/libEmAccessFINS.so.2.8
cp ../../libs/FgwLinux/Release/libARM/libEmAccessFRAM.so fr0/run/libEmAccessFRAM.so.2.8
cp ../../libs/FgwLinux/Release/libARM/libEmAccessFRAMSwap.so fr0/run/libEmAccessFRAMSwap.so.2.8
cp ../../libs/FgwLinux/Release/libARM/libEmAccessNoEvent.so fr0/run/libEmAccessNoEvent.so.2.8
cp ../../libs/FgwLinux/Release/libARM/libEmAccessShmem.so fr0/run/libEmAccessShmem.so.2.8
cp ../../libs/FgwLinux/Release/libARM/libEmAccessShSwap.so fr0/run/libEmAccessShSwap.so.2.8
cp ../../libs/FgwLinux/Release/libARM/libEmAccessSRAM.so fr0/run/libEmAccessSRAM.so.2.8
cp ../../libs/FgwLinux/Release/libARM/libEmAccessWOESwap.so fr0/run/libEmAccessWOESwap.so.2.8
cp ../../libs/FgwLinux/Release/libARM/libFgwApp.so fr0/run/libFgwApp.so.2.8
cp ../../libs/FgwLinux/Release/libARM/libFgwScm.so fr0/run/
cp ../../libs/FgwLinux/Release/binARM/FgwEtn fr0/fgw/
cp ../../libs/FgwLinux/Release/binARM/FgwUSB fr0/fgw/
cp ../../libs/FgwLinux/Release/binARM/Ntlk fr0/fgw/
cp ../../libs/FgwLinux/Release/binARM/MEMLINK fr0/fgw/
cp ../../libs/FgwLinux/Release/binARM/MVEN fr0/fgw/

cp ../../trunk/backlight/Debug_TI/backlight fr0/run/
cp ../../trunk/BatChk/Debug_TI/BatChk fr0/run/
cp ../../trunk/buzzer/Debug_TI/buzzer fr0/run/
cp ../../trunk/cproc_linux/Debug_TI/cproc_linux fr0/run/
cp ../../trunk/FINSAPT/Debug_TI/Finsapt fr0/run/
cp ../../trunk/makedatamod_linux/Debug_TI/makedatamod_linux fr0/run/
cp ../../trunk/NS_Launch/Debug_TI/NS_Launch fr0/run/
cp ../../trunk/nsv80_linux/Debug_TI/nsv80_linux fr0/run/
cp ../../trunk/sdmd/Debug_TI/sdmd fr0/run/
cp ../../trunk/sendmode/Debug_TI/sendmode fr0/run/
cp ../../trunk/trendproc/Debug_TI/trendproc fr0/run/
cp ../../libs/TS_20/ts_20 usr/bin/
cp ../../libs/TS_20/getnsmodel usr/bin/

# cp ../../apps/PDT_Workspace/PDT_VGA/Debug_TI/PDT_VGA fr0/run/
# cp ../../apps/LM_Workspace/Plcmon/Debug_TI/Plcmon fr0/run/
# cp ../../apps/LM_Workspace/Spydidmn/Debug_TI/Spydidmn fr0/run/
# cp ../../apps/LM_Workspace/dummy/Debug_TI/dummy fr0/run/
# cp ../../apps/NJ-TROUBLESHOOTER/PTS_VGA/Debug_TI/PTS_VGA fr0/run/