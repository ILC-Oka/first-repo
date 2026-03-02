##############################################################
# (c) Copyright OMRON Corporation 1998,1999-2001
# All Rights Reserved
##############################################################
OBJ_NAME=LIB
ROOT=../../..
include ../../include.mak

##############################################################
CFLAGS_X86 += -fPIC -c
##############################################################

OBJS=\
	$(OBJ_X86)/FgwMsgApi2.o\
	$(OBJ_X86)/FgwMsgMisc.o\
	$(OBJ_X86)/FgwMsgDebug.o\
	$(OBJ_X86)/FgwLog_MsgApi.o\
	$(OBJ_X86)/FgwMsgUnit.o\
	$(OBJ_X86)/FgwMsgDelive.o\
	$(OBJ_X86)/FgwMsgRoute.o\
	$(OBJ_X86)/FgwMsgRouteApi.o\
	$(OBJ_X86)/FgwMsgApi.o\
	$(OBJ_X86)/Fins_receiveData.o\
	$(OBJ_X86)/FgwMsgLog.o\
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

$(OBJ_X86)/%.o: %.c
	$(CC) $(CFLAGS_X86) -c $< -o $@

all: $(OBJS) $(INCLUDES)

clean:
	/bin/rm -f $(OBJ_X86)/*.o
