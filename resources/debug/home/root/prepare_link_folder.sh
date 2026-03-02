#!/bin/sh
if [ ! -e "/fr0/run/libFgwApp.so.2" ]; then
    ln -s  /fr0/run/libFgwApp.so.2.8 /fr0/run/libFgwApp.so.2
fi
if [ ! -e "/fr0/run/libEmAccessShmem.so.2" ]; then
    ln -s  /fr0/run/libEmAccessShmem.so.2.8 /fr0/run/libEmAccessShmem.so.2
fi
if [ ! -e "/fr0/run/libEmAccessCS1Inner.so.2" ]; then
    ln -s  /fr0/run/libEmAccessCS1Inner.so.2.8 /fr0/run/libEmAccessCS1Inner.so.2
fi
if [ ! -e "/fr0/run/libEmAccessFile.so.2" ]; then
    ln -s  /fr0/run/libEmAccessFile.so.2.8 /fr0/run/libEmAccessFile.so.2
fi
if [ ! -e "/fr0/run/libEmAccessFINS.so.2" ]; then
    ln -s  /fr0/run/libEmAccessFINS.so.2.8 /fr0/run/libEmAccessFINS.so.2
fi
if [ ! -e "/fr0/run/libEmAccessFRAM.so.2" ]; then
    ln -s  /fr0/run/libEmAccessFRAM.so.2.8 /fr0/run/libEmAccessFRAM.so.2
fi
if [ ! -e "/fr0/run/libEmAccessFRAMSwap.so.2" ]; then
    ln -s  /fr0/run/libEmAccessFRAMSwap.so.2.8 /fr0/run/libEmAccessFRAMSwap.so.2
fi
if [ ! -e "/fr0/run/libEmAccessNoEvent.so.2" ]; then
    ln -s  /fr0/run/libEmAccessNoEvent.so.2.8 /fr0/run/libEmAccessNoEvent.so.2
fi
if [ ! -e "/fr0/run/libEmAccessShSwap.so.2" ]; then
    ln -s  /fr0/run/libEmAccessShSwap.so.2.8 /fr0/run/libEmAccessShSwap.so.2
fi
if [ ! -e "/fr0/run/libEmAccessSRAM.so.2" ]; then
    ln -s  /fr0/run/libEmAccessSRAM.so.2.8 /fr0/run/libEmAccessSRAM.so.2
fi
if [ ! -e "/fr0/run/libEmAccessWOESwap.so.2" ]; then
    ln -s  /fr0/run/libEmAccessWOESwap.so.2.8 /fr0/run/libEmAccessWOESwap.so.2
fi
if [ ! -e "/fr0/run/libFgwApp.so" ]; then
    ln -s  /fr0/run/libFgwApp.so.2.8 /fr0/run/libFgwApp.so
fi
if [ ! -e "/fr0/run/libEmAccessShmem.so" ]; then
    ln -s  /fr0/run/libEmAccessShmem.so.2.8 /fr0/run/libEmAccessShmem.so
fi
if [ ! -e "/fr0/run/libEmAccessCS1Inner.so" ]; then
    ln -s  /fr0/run/libEmAccessCS1Inner.so.2.8 /fr0/run/libEmAccessCS1Inner.so
fi
if [ ! -e "/fr0/run/libEmAccessFile.so" ]; then
    ln -s  /fr0/run/libEmAccessFile.so.2.8 /fr0/run/libEmAccessFile.so
fi
if [ ! -e "/fr0/run/libEmAccessFINS.so" ]; then
    ln -s  /fr0/run/libEmAccessFINS.so.2.8 /fr0/run/libEmAccessFINS.so
fi
if [ ! -e "/fr0/run/libEmAccessFRAM.so" ]; then
    ln -s  /fr0/run/libEmAccessFRAM.so.2.8 /fr0/run/libEmAccessFRAM.so
fi
if [ ! -e "/fr0/run/libEmAccessFRAMSwap.so" ]; then
    ln -s  /fr0/run/libEmAccessFRAMSwap.so.2.8 /fr0/run/libEmAccessFRAMSwap.so
fi
if [ ! -e "/fr0/run/libEmAccessNoEvent.so" ]; then
    ln -s  /fr0/run/libEmAccessNoEvent.so.2.8 /fr0/run/libEmAccessNoEvent.so
fi
if [ ! -e "/fr0/run/libEmAccessShSwap.so" ]; then
    ln -s  /fr0/run/libEmAccessShSwap.so.2.8 /fr0/run/libEmAccessShSwap.so
fi
if [ ! -e "/fr0/run/libEmAccessSRAM.so" ]; then
    ln -s  /fr0/run/libEmAccessSRAM.so.2.8 /fr0/run/libEmAccessSRAM.so
fi
if [ ! -e "/fr0/run/libEmAccessWOESwap.so" ]; then
    ln -s  /fr0/run/libEmAccessWOESwap.so.2.8 /fr0/run/libEmAccessWOESwap.so
fi
if [ ! -e "/usr/bin/TS_20" ]; then
    ln -s  /usr/bin/ts_20 /usr/bin/TS_20
fi

if [ ! -d "/r0" ]; then
    mkdir "/r0"
fi
if [ ! -d "/home/nishi/var/fgw/msg" ]; then
    mkdir -p "/home/nishi/var/fgw/msg"
fi
if [ ! -d "/var/fgw/shm" ]; then
    mkdir -p "/var/fgw/shm"
else   
    find "/var/fgw/shm" -mindepth 1 -exec rm -rf {} \;
fi
if [ ! -d "/var/fgw/msg" ]; then
    mkdir -p "/var/fgw/msg"
fi
if [ ! -d "/var/fgw/event" ]; then
    mkdir -p "/var/fgw/event"
fi

if [ -e "/fr0/sdmode" ]; then
    rm -rf "/fr0/sdmode"
fi