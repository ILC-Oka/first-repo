#!/bin/sh
. ./prepare_ini.sh
. ./prepare_x11.sh
. ./prepare_link_folder.sh

# kill_process.shはbash専用スクリプトなので、bashで実行する
. ./kill_process.sh

export LD_LIBRARY_PATH=/fr0/run

cd /fr0/run
./makedatamod_linux

/usr/bin/getnsmodel > /r0/NSmodelInfo &

/fr0/fgw/sn.sh &
./backlight &
./buzzer &
./Finsapt &
./cproc_linux &
./BatChk &
./NS_Launch &
./sdmd &