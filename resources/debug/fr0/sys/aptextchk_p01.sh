#**** OMRON APT EXTERNAL PROGRAM CHECK LIST ****
#*progid=20
#*numlang=2
#*progname0=Memory Card Transfer
#*progname1=ƒƒ‚ƒŠƒJ[ƒh“]‘—
#*execType=3
#*execAction=1
#****PARAM END****
echo /fr0/sys/aptextexec_p01.sh > /fr0/sys/aptextprog_exec
#echo >/fr0/sys/aptextprog_exec
echo /fr0/sys/aptextfinish_p01.sh > /fr0/sys/aptextprog_finish
#echo >/fr0/sys/aptextprog_finish

#sleep 1

#reset
/fr0/run/selfreset
