# (c) Copyright OMRON Corporation 1998-99
# All Rights Reserved
#
ROOT=../..
RELEASE_ROOT=$(ROOT)/Release
RELEASE_SOURCE=$(RELEASE_ROOT)/SupportApp

# releaseAll:	releaseX86 releaseSH4 releaseARM
all:	releaseARM

releaseX86:
	-mkdir -p $(RELEASE_SOURCE)
	(cd EvtMem; make release)
	(cd fisend; make release)
	(cd peepUnits; make release)
	(cd msglog; make release)
	(cd ScmControl; make release)

releaseSH4:
	-mkdir -p $(RELEASE_SOURCE)
	(cd EvtMem; make releaseSH4 "SHOPTIONS=-ml -fno-strict-aliasing")
	(cd fisend; make releaseSH4 "SHOPTIONS=-ml -fno-strict-aliasing")
	(cd peepUnits; make releaseSH4 "SHOPTIONS=-ml -fno-strict-aliasing")
	(cd msglog; make releaseSH4 "SHOPTIONS=-ml -fno-strict-aliasing")
	(cd ledCntl; make releaseSH4 "SHOPTIONS=-ml -fno-strict-aliasing")
	(cd ScmControl; make releaseSH4 "SHOPTIONS=-ml -fno-strict-aliasing")

releaseARM:
	-mkdir -p $(RELEASE_SOURCE)
	(cd EvtMem; make releaseARM)
	(cd fisend; make releaseARM)
	(cd peepUnits; make releaseARM)
	(cd msglog; make releaseARM)
	(cd iniCnv; make releaseARM)

clean:
	(cd EvtMem; make clean)
	(cd fisend; make clean)
	(cd peepUnits; make clean)
	(cd msglog; make clean)
	(cd ScmControl; make clean)
	(cd iniCnv; make clean)
#	(cd ledCntl; make clean)

clobber:
	(cd EvtMem; make clobber)
	(cd fisend; make clobber)
	(cd peepUnits; make clobber)
	(cd msglog; make clobber)
	(cd ScmControl; make clobber)
	(cd iniCnv; make clobber)
	(/bin/rm -rf $(RELEASE_SOURCE))
#	(cd ledCntl; make clobber)

