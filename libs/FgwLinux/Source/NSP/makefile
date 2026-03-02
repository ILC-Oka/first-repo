# (c) Copyright OMRON Corporation 1998
# All Rights Reserved

#target "release" : copy some files to SYSTEM

all: releaseAll
rebuild: clobber all

# releaseAll:releaseX86 releaseSH4 releaseARM
releaseAll: releaseARM

#-----------------------------------------------------------

releaseX86: 
	(cd CPU_UNIT;		make releaseX86 )
	(cd ETN;			make releaseX86 )
	(cd NTLK; 			make releaseX86 )
	(cd HLK; 			make releaseX86 )
	(cd Multivendor;	make releaseX86 )
	(cd USB; 			make releaseX86 )
	(cd MEMLINK; 		make releaseX86 )
	(cd Barcode; 		make releaseX86 )
#	(cd APETN; 			make releaseX86 )

releaseSH4: 
	(cd CPU_UNIT;		make releaseSH4 "SHOPTIONS=-ml -fno-strict-aliasing" )
	(cd ETN;			make releaseSH4 "SHOPTIONS=-ml -fno-strict-aliasing" )
	(cd NTLK; 			make releaseSH4 "SHOPTIONS=-ml -fno-strict-aliasing" )
	(cd HLK; 			make releaseSH4 "SHOPTIONS=-ml -fno-strict-aliasing" )
	(cd MultiVendor;	make releaseSH4 "SHOPTIONS=-ml -fno-strict-aliasing" )
	(cd USB; 			make releaseSH4 "SHOPTIONS=-ml -fno-strict-aliasing" )
	(cd MEMLINK; 		make releaseSH4 "SHOPTIONS=-ml -fno-strict-aliasing" )
	(cd Barcode; 		make releaseSH4 "SHOPTIONS=-ml -fno-strict-aliasing" )
#	(cd APETN; 			make releaseSH4 "SHOPTIONS=-ml -fno-strict-aliasing" )

releaseARM: 
	(cd CPU_UNIT;		make releaseARM )
	(cd ETN;			make releaseARM )
	(cd NTLK; 			make releaseARM )
	(cd HLK; 			make releaseARM )
	(cd MultiVendor;	make releaseARM )
	(cd USB; 			make releaseARM )
	(cd MEMLINK; 		make releaseARM )
	(cd Barcode; 		make releaseARM )
#	(cd APETN; 			make releaseARM )

clean:
	(cd CPU_UNIT;		make clean )
	(cd ETN;			make clean )
	(cd NTLK; 			make clean )
	(cd HLK; 			make clean )
	(cd MultiVendor;	make clean )
	(cd USB; 			make clean )
	(cd MEMLINK; 		make clean )
	(cd Barcode; 		make clean )
	(cd APETN; 			make clean )

clobber:
	(/bin/rm -rf ../Release/extension/CPU_UNIT)
	(cd CPU_UNIT;		make clobber )
	(cd ETN;			make clobber )
	(cd NTLK; 			make clobber )
	(cd HLK; 			make clobber )
	(cd Multivendor;	make clobber )
	(cd USB; 			make clobber )
	(cd MEMLINK; 		make clobber )
	(cd Barcode; 		make clobber )
#	(cd APETN; 			make clobber )

