##############################################################
# (c) Copyright OMRON Corporation 1998,1999-2001
# All Rights Reserved
##############################################################
ROOT=../../..
RELEASE_ROOT=$(ROOT)/Release
RELEASE_INCLUDE=$(RELEASE_ROOT)/include_link
RELEASE_EXTENSION=$(RELEASE_ROOT)/extension

TARGET_LIBARM=$(RELEASE_ROOT)/libARM/obj

##############################################################
EXTENSION_RELEASE=\
	FgwLogExtension.c\
	FgwLog_Gen.c\
	FgwProfile.c\
	$(FRC)

INCLUDES=\
	vardata.h\
	FgwShmem.h\
	FgwGenericType.h\
	FgwConfig.h\
	FgwGenlib.h\
	FgwPerform.h\
	FgwSyncObj.h\
	FgwLog.h\
	FgwVersion.h\
	FgwLog_Gen.h\
	FgwError.h\
	FgwTimer.h\
	FgwProfile.h\
	FgwCollection.h\
	$(FRC)

##############################################################
releaseAll: releaseARM release_include extension

cleanARM:
	make -f makeARM.mak clean

cleanAll: cleanARM

clean: cleanAll

clobber: clean

extension:
	@-mkdir -p $(RELEASE_EXTENSION)
	@-mkdir -p $(RELEASE_EXTENSION)/Generic
	@-cp $(EXTENSION_RELEASE) $(RELEASE_EXTENSION)/Generic

release_include:
	@-mkdir -p $(RELEASE_ROOT)/include
	-cp $(INCLUDES) $(RELEASE_ROOT)/include

releaseX86:
	make -f makeX86.mak

releaseSH4:
	make -f makeSH4.mak

releaseARM:
	make -f makeARM.mak

