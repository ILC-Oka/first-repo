#!/bin/sh
p=/fr0/fgw

${p}/_ini2etc.sh
${p}/_cipIni.sh
${p}/_setvar.sh
${p}/_scm.sh
${p}/TR_chk
${p}/AreaCheck &
