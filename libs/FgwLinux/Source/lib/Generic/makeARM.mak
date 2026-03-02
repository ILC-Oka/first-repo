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
LIB_ARM=/opt/tifsa/lib
CFLAGS_ARM += -fPIC -c -L$(LIB_ARM)
##############################################################

OBJS=\
	$(TARGET_LIBOBJARM)/FgwRuntimeVersion.o\
	$(TARGET_LIBOBJARM)/FgwAtExit.o\
	$(TARGET_LIBOBJARM)/vardata.o\
	$(TARGET_LIBOBJARM)/FgwProfile.o\
	$(TARGET_LIBOBJARM)/FgwProfile_long.o\
	$(TARGET_LIBOBJARM)/FgwGenlib.o\
	$(TARGET_LIBOBJARM)/FgwLogExtension.o\
	$(TARGET_LIBOBJARM)/FgwLog_Gen.o\
	$(TARGET_LIBOBJARM)/FgwError.o\
	$(TARGET_LIBOBJARM)/FgwLog.o\
	$(TARGET_LIBOBJARM)/byteorder.o\
	$(TARGET_LIBOBJARM)/FgwSyncObj.o\
	$(TARGET_LIBOBJARM)/FgwShmem.o\
	$(TARGET_LIBOBJARM)/FgwPerform.o\
	$(TARGET_LIBOBJARM)/FgwTimer.o\
	$(TARGET_LIBOBJARM)/FgwProfile_getUnitId.o\
	$(TARGET_LIBOBJARM)/FgwString2.o\
	$(TARGET_LIBOBJARM)/FgwCollection.o\
	$(TARGET_LIBOBJARM)/FgwString_numeric.o\
	$(TARGET_LIBOBJARM)/buildnumber.o\
	$(TARGET_LIBOBJARM)/FgwData.o\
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
$(TARGET_LIBOBJARM)/%.o: %.c
	$(CC_ARM) $(CFLAGS_ARM) -c $< -o $@

all: $(OBJS) $(INCLUDES)

clean:
	/bin/rm -f $(TARGET_LIBOBJARM)/*.o

