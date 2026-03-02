x="0000"
while [ ${x} -eq "0000" ]
do
	r=`/fr0/fgw/fisend -p 0.0.0 -d 01018a079f000001|grep '| 01 01'`
	a=`printf "${r}" | awk '{print $5$6}'`
	b=`printf "${r}" | awk '{print $7$8}'`
	if [ ${a} -eq "0000" ]; then
		x=${b}
	fi
done



