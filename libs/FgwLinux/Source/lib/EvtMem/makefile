##############################################################
# (c) Copyright OMRON Corporation 1998,1999-2021
# All Rights Reserved
##############################################################
OBJ_NAME=LIB
ROOT=../../..
include ../../include.mak

RELEASE_INCLUDE=$(RELEASE_ROOT)/include
RELEASE_EXTENSION=$(RELEASE_ROOT)/extension

##############################################################
EXTENSION_RELEASE=\
	EmAccessShmem.c\
	EmAccessFINS.c\
	EmAccessFRAM.c\
	FramFileBackend.c\
	FgwLog_Em.c\
	$(FRC)

INCLUDES=\
	EmEvent.h\
	EvtMem.h\
	EvtMemPrivate.h\
	FgwLog_Em.h\
	EvtMemUtil.h\
	fram.h\
	FramFileBackend.h\
	$(FRC)

##############################################################

releaseAll: releaseARM release_include extension
#releaseAll: releaseX86 releaseSH4 releaseARM

cleanAll:
	make -f makeARM.mak clean

#cleanAll:
#	make -f makeX86.mak clean
#	make -f makeSH4.mak clean
#	make -f makeARM.mak clean

clean: cleanAll

clobber: clean

release_include:
	@-mkdir -p $(RELEASE_INCLUDE)
	-cp $(INCLUDES) $(RELEASE_INCLUDE)

extension:
	@-mkdir -p $(RELEASE_EXTENSION)
	@-mkdir -p $(RELEASE_EXTENSION)/EvtMem
	@-cp $(EXTENSION_RELEASE) $(RELEASE_EXTENSION)/EvtMem

releaseX86:
	make -f makeX86.mak -e

releaseSH4:
	make -f makeSH4.mak -e

releaseARM:
	make -f makeARM.mak -e

