##############################################################
# (c) Copyright OMRON Corporation 1998-2000
# All Rights Reserved
##############################################################
OBJ_NAME=LIB
ROOT=../../..
include ../../include.mak

RELEASE_INCLUDE=$(RELEASE_ROOT)/include
RELEASE_EXTENSION=$(RELEASE_ROOT)/extension

##############################################################
EXTENSION_RELEASE=\
	Fins_receiveData.c\
	FgwLog_MsgApi.c\
	$(FRC)

INCLUDES=\
	FgwLog_MsgApi.h\
	FgwMsgError.h\
	FgwMsgErrorId.h\
	FgwMsgLog.h\
	FgwScm.h\
	FinsResp.h\
	fins.h\
	finsgate.h\
	finsgw.h\
	finshead.h\
	finspdu.h\
	$(FRC)

##############################################################

releaseAll:	releaseARM release_include extension
#releaseAll:	cleanAll	releaseX86 releaseSH4 releaseARM

release_include:
	-mkdir -p $(RELEASE_INCLUDE)
	-cp $(INCLUDES) $(RELEASE_INCLUDE)

extension:
	-mkdir -p $(RELEASE_EXTENSION)/MsgApi
	-cp $(EXTENSION_RELEASE) $(RELEASE_EXTENSION)/MsgApi

cleanAll:
	make -f makeARM.mak clean
#	make -f makeX86.mak clean
#	make -f makeSH4.mak clean

clean: cleanAll

clobber: cleanAll

releaseX86: release_include
	make -f makeX86.mak

releaseSH4: release_include
	make -f makeSH4.mak

releaseARM: release_include
	make -f makeARM.mak

