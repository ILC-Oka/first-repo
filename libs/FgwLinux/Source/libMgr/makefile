##############################################################
# (c) Copyright OMRON Corporation 1998,1999-2001
# All Rights Reserved
##############################################################
OBJ_NAME=LIB
ROOT=../..
include ../include.mak

RELEASE_INCLUDE=$(RELEASE_ROOT)/include
RELEASE_EXTENSION=$(RELEASE_ROOT)/extension

##############################################################
EXTENSION_RELEASE=\
	$(BIN_ARM)/FgwLibMgr	\
	FgwLog_LibMgr.c	\
	$(FRC)

ADDON_RELEASE_ARM=\
	$(OBJ_ARM)/LibMgrScm.o	\
	$(FRC)

INCLUDES=\
	FgwLibClient.h	\
	FgwLibMgr.h		\
	FgwLog_LibMgr.h	\
	$(FRC)

##############################################################
releaseAll: releaseARM

clobber:
	make -f makeARM.mak clobber

clean:
	make -f makeARM.mak clean
	/bin/rm -f *.o

release_include:
	-cp $(INCLUDES) $(RELEASE_INCLUDE)
	-cp $(EXTENSION_RELEASE) $(RELEASE_EXTENSION)/LibMgr
	-cp $(ADDON_RELEASE_ARM) $(TARGET_LIBARM)

releaseARM: release_include
	make -f makeARM.mak 

