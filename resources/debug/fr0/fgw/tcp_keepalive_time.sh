#!/bin/bash

#################################################################################
#   TCP keep alive Timeout Script                                               #
#   Set TCP connection idle timeout, ENIP Conformance                           #
#################################################################################

TIMEOUT="`grep -w "EncapTimeout" /fr0/etc/CIPCore.ini | grep "=" | awk -F "=" '{print $2}'`"

echo 0 > /proc/sys/net/ipv4/tcp_keepalive_intvl
echo 0 > /proc/sys/net/ipv4/tcp_keepalive_probes

if [ ${TIMEOUT} -eq 0 ]
then
   echo 7200 > /proc/sys/net/ipv4/tcp_keepalive_time
else
   echo ${TIMEOUT} > /proc/sys/net/ipv4/tcp_keepalive_time
fi

