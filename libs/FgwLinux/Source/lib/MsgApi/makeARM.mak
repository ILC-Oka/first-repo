##############################################################
# (c) Copyright OMRON Corporation 1998,1999-2001
# All Rights Reserved
##############################################################
OBJ_NAME=LIB
ROOT=../../..
include ../../include.mak

TARGET_LIBARM=$(RELEASE_ROOT)/libARM
TARGET_LIBOBJARM=$(TARGET_LIBARM)/obj

##############################################################
CFLAGS_ARM += -fPIC -c
##############################################################

OBJS=\
	$(TARGET_LIBOBJARM)/FgwMsgApi2.o\
	$(TARGET_LIBOBJARM)/FgwMsgMisc.o\
	$(TARGET_LIBOBJARM)/FgwMsgDebug.o\
	$(TARGET_LIBOBJARM)/FgwLog_MsgApi.o\
	$(TARGET_LIBOBJARM)/FgwMsgUnit.o\
	$(TARGET_LIBOBJARM)/FgwMsgDelive.o\
	$(TARGET_LIBOBJARM)/FgwMsgRoute.o\
	$(TARGET_LIBOBJARM)/FgwMsgRouteApi.o\
	$(TARGET_LIBOBJARM)/FgwMsgApi.o\
	$(TARGET_LIBOBJARM)/Fins_receiveData.o\
	$(TARGET_LIBOBJARM)/FgwMsgLog.o\
	$(TARGET_LIBOBJARM)/FgwScmApi.o\
	$(FRC)

INCLUDES=\
	fins.h\
	finspdu.h\
	finshead.h\
	finsgw.h\
	FinsResp.h\
	FgwLog_MsgApi.h\
	FgwMsgError.h\
	FgwMsgErrorId.h\
	$(FRC)

##############################################################

$(TARGET_LIBOBJARM)/%.o	: %.c
	$(CC_ARM) $(CFLAGS_ARM) -c $< -o $@

all: $(OBJS) $(INCLUDES)

clean:
	/bin/rm -f $(TARGET_LIBOBJARM)/*.o

