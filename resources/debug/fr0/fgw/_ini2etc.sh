#/bin/sh

rmf(){
	if [ -z "$2" ] ; then
		sed "s/\r//g" /fr0/etc/$1 >/r0/etc/$1
	else
		sed "s/\r//g" /fr0/etc/$1 >/r0/etc/$2
	fi
}

## if folder does not exist, create it.
if [ ! -d /r0/etc ] ; then
	mkdir -p /r0/etc
fi

# copy INI files from /fr0/etc to /r0/etc with removing CR code  
rmf Barcode.ini
rmf FgwHlk.ini
rmf FgwNtlk.ini
rmf NtlPrtTbl.ini
rmf Hosttable.ini
rmf System.ini
rmf FgwAPT.ini
rmf ApEtn.ini
rmf CIPCore.ini

rmf HLKNetTbl.ini HlkNetTbl.ini
rmf ETN.ini Etn.ini

# adapt the setting of NS Screen Project to FGW for linux
while [ -z "${em}" ] ;
do
	cp /fr0/fgw/FinsGateway.cfg /r0/etc/FinsGateway.ini
	/fr0/fgw/iniCnv /r0/etc/FgwAPT.ini /r0/etc/FinsGateway.ini
	em=`grep EmMemory_ /r0/etc/FinsGateway.ini`
	usleep 10000
done

