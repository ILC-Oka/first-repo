#!/bin/bash
CURRENT_CLIENT_COUNT="`netstat -a | grep 5900 | grep ESTABLISHED | wc -l`"
MAX_CLIENT_COUNT="`cat /etc/.Password.ini | grep MaxClients | awk -F'=' '{print $2}'`"

if [ ${CURRENT_CLIENT_COUNT} -gt ${MAX_CLIENT_COUNT} ]
then
exit -1
else
exit 0
fi

