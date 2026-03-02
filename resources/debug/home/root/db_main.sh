#!/bin/sh
. ./prepare_ini.sh
. ./prepare_x11.sh
. ./prepare_link_folder.sh

. ./kill_process.sh

export LD_LIBRARY_PATH=/fr0/run
pushd . > /dev/null
cd /fr0/run
./makedatamod_linux
/usr/bin/getnsmodel > /r0/NSmodelInfo &
/fr0/fgw/sn.sh &
./backlight &
./buzzer &
/fr0/run/Finsapt &
popd > /dev/null
