##############################################################
# (c) Copyright OMRON Corporation 1998,1999-2001
# All Rights Reserved
##############################################################
OBJ_NAME=LIB
ROOT=../../..
include ../../include.mak

##############################################################
CFLAGS_HERE= -ml -fno-strict-aliasing -fPIC -c -I/usr/include -I$(RELEASE_ROOT)/include_link
##############################################################

OBJS=\
	$(OBJ_SH4)/FgwMsgApi2.o\
	$(OBJ_SH4)/FgwMsgMisc.o\
	$(OBJ_SH4)/FgwMsgDebug.o\
	$(OBJ_SH4)/FgwLog_MsgApi.o\
	$(OBJ_SH4)/FgwMsgUnit.o\
	$(OBJ_SH4)/FgwMsgDelive.o\
	$(OBJ_SH4)/FgwMsgRoute.o\
	$(OBJ_SH4)/FgwMsgRouteApi.o\
	$(OBJ_SH4)/FgwMsgApi.o\
	$(OBJ_SH4)/Fins_receiveData.o\
	$(OBJ_SH4)/FgwMsgLog.o\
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
$(OBJ_SH4)/%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

all: $(OBJS) $(INCLUDES)

clean:
	/bin/rm -f $(OBJ_SH4)/*.o
