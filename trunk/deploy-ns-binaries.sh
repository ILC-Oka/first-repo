#!/bin/bash

if [ $# -lt 1 ]; then
  echo Usage:   ./deploy-ns-binaries-by-ftp.sh \<NS IP address\> \[\<Config\> \[\<NS DEV dir\>\]\]
  echo Example: ./deploy-ns-binaries-by-ftp.sh 10.10.143.54 Debug_TI \~/nsv3dev/NSV3/RUN/trunk
  echo If omitted, \<Config\> defaults to Release_TI\;
  echo and \<NS DEV dir\> defaults to the curent directory.
  exit 1
fi

export ns_ip_addr=${1}
export build_config=${2:-Release_TI}
export ns_dev_dir=${3:-.}

echo 
echo Now killing NS RUN processes...
expect -c "
set timeout 3
spawn  telnet ${ns_ip_addr}
expect \"login:\";  send \"root\n\"
expect \"# \";      send \"pkill NS_Launch\n\"
expect \"# \";      send \"pkill nsv80_linux\n\"
expect \"# \";      send \"pkill makedatamod_linux\n\"
expect \"# \";      send \"pkill cproc_linux\n\"
expect \"# \";      send \"pkill trendproc\n\"
expect \"# \";      send \"pkill buzzer\n\"
expect \"# \";      send \"pkill BatChk\n\"
expect \"# \";      exit 0" >/dev/null 2>&1

echo ... done.
echo ""

echo Now transferring files by FTP...

ftp -4np ${ns_ip_addr} <<__FTP_COMMANDS
  user default default

  bin
  put "${ns_dev_dir}/nsv80_linux/${build_config}/nsv80_linux"             /fr0/run/nsv80_linux
  chmod 755 /fr0/run/nsv80_linux

  bin
  put "${ns_dev_dir}/NS_Launch/${build_config}/NS_Launch"                 /fr0/run/NS_Launch
  chmod 755 /fr0/run/NS_Launch

  bin
  put "${ns_dev_dir}/makedatamod_linux/${build_config}/makedatamod_linux" /fr0/run/makedatamod_linux
  chmod 755 /fr0/run/makedatamod_linux

  bin
  put "${ns_dev_dir}/cproc_linux/${build_config}/cproc_linux"             /fr0/run/cproc_linux
  chmod 755 /fr0/run/cproc_linux

  bin
  put "${ns_dev_dir}/trendproc/${build_config}/trendproc"                 /fr0/run/trendproc
  chmod 755 /fr0/run/trendproc

  bin
  put "${ns_dev_dir}/buzzer/${build_config}/buzzer"                       /fr0/run/buzzer
  chmod 755 /fr0/run/buzzer

  bin
  put "${ns_dev_dir}/BatChk/${build_config}/BatChk"                       /fr0/run/BatChk
  chmod 755 /fr0/run/BatChk

__FTP_COMMANDS

echo Now synchronizing disk cache and the devie...
expect -c "
set timeout 3
spawn  telnet ${ns_ip_addr}
expect \"login:\";  send \"root\n\"
expect \"# \";      send \"sync\n\"
expect \"# \";      exit 0" >/dev/null 2>&1

echo ...done.
echo Completed.
echo 
echo You should now power-cycle the NS-V3 device.
echo 

exit 0
