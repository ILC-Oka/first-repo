##############################################################
# (c) Copyright OMRON Corporation 1998,1999-2001
# All Rights Reserved
##############################################################
OBJ_NAME=LIB
ROOT=../../..
include ../../include.mak

##############################################################
CFLAGS_HERE = -ml -fno-strict-aliasing -fPIC -c -I/usr/include -I$(RELEASE_ROOT)/include_link
##############################################################

OBJS=\
	$(OBJ_SH4)FgwRuntimeVersion.o\
	$(OBJ_SH4)FgwAtExit.o\
	$(OBJ_SH4)vardata.o\
	$(OBJ_SH4)FgwProfile.o\
	$(OBJ_SH4)FgwProfile_long.o\
	$(OBJ_SH4)FgwGenlib.o\
	$(OBJ_SH4)FgwLogExtension.o\
	$(OBJ_SH4)FgwLog_Gen.o\
	$(OBJ_SH4)FgwError.o\
	$(OBJ_SH4)FgwLog.o\
	$(OBJ_SH4)byteorder.o\
	$(OBJ_SH4)FgwSyncObj.o\
	$(OBJ_SH4)FgwShmem.o\
	$(OBJ_SH4)FgwPerform.o\
	$(OBJ_SH4)FgwTimer.o\
	$(OBJ_SH4)FgwProfile_getUnitId.o\
	$(OBJ_SH4)FgwString2.o\
	$(OBJ_SH4)FgwCollection.o\
	$(OBJ_SH4)FgwString_numeric.o\
	$(OBJ_SH4)buildnumber.o\
	$(OBJ_SH4)FgwData.o\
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
$(OBJ_SH4)/%.o: %.c
	$(SH4CC) $(CFLAGS_HERE) -c $< -o $@

all: $(OBJS) $(INCLUDES)

clean:
	/bin/rm -f $(OBJ_SH4)/*.o

