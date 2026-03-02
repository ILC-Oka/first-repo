##############################################################
# (c) Copyright OMRON Corporation 1998,1999-2001
# All Rights Reserved
##############################################################
OBJ_NAME=LIB
ROOT=../../..
include ../../include.mak

##############################################################
CFLAGS_X86 += -fPIC
##############################################################

OBJS=\
	$(OBJ_X86)/FgwRuntimeVersion.o\
	$(OBJ_X86)/FgwAtExit.o\
	$(OBJ_X86)/vardata.o\
	$(OBJ_X86)/FgwProfile.o\
	$(OBJ_X86)/FgwProfile_long.o\
	$(OBJ_X86)/FgwGenlib.o\
	$(OBJ_X86)/FgwLogExtension.o\
	$(OBJ_X86)/FgwLog_Gen.o\
	$(OBJ_X86)/FgwError.o\
	$(OBJ_X86)/FgwLog.o\
	$(OBJ_X86)/byteorder.o\
	$(OBJ_X86)/FgwSyncObj.o\
	$(OBJ_X86)/FgwShmem.o\
	$(OBJ_X86)/FgwPerform.o\
	$(OBJ_X86)/FgwTimer.o\
	$(OBJ_X86)/FgwProfile_getUnitId.o\
	$(OBJ_X86)/FgwString2.o\
	$(OBJ_X86)/FgwCollection.o\
	$(OBJ_X86)/FgwString_numeric.o\
	$(OBJ_X86)/buildnumber.o\
	$(OBJ_X86)/FgwData.o\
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
	FgwCollection.h\
	$(FRC)

##############################################################
$(OBJ_X86)/%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

all: $(OBJS) $(INCLUDES)

clean:
	/bin/rm -f $(OBJ_X86)/*.o
