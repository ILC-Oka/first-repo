#!/bin/sh
. ./db_main.sh
pushd . > /dev/null
cd /fr0/run
gdbserver :2346 ./cproc_linux &
./BatChk &
./NS_Launch &
popd > /dev/null
. ./db_ns.sh