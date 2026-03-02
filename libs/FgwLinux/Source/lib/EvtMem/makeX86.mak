##############################################################
# (c) Copyright OMRON Corporation 1998,1999-2021
# All Rights Reserved
##############################################################
OBJ_NAME=LIB
ROOT=../../..
include ../../include.mak

TARGET_LIBA86=$(RELEASE_ROOT)/libX86
TARGET_LIBOBJX86=$(TARGET_LIBX86)/obj

##############################################################
CFLAGS_X86 += -fPIC -c
##############################################################

OBJS=\
	$(TARGET_LIBOBJX86)/EmAccessCS1Inner.o\
	$(TARGET_LIBOBJX86)/EmAccessFINS.o\
	$(TARGET_LIBOBJX86)/EmAccessFile.o\
	$(TARGET_LIBOBJX86)/EmAccessNoEvent.o\
	$(TARGET_LIBOBJX86)/EmAccessSRAM.o\
	$(TARGET_LIBOBJX86)/EmAccessShmem.o\
	$(TARGET_LIBOBJX86)/EmEvent.o\
	$(TARGET_LIBOBJX86)/EmEvent2.o\
	$(TARGET_LIBOBJX86)/EmEventApi.o\
	$(TARGET_LIBOBJX86)/EmMemory_read.o\
	$(TARGET_LIBOBJX86)/EmMemory_write.o\
	$(TARGET_LIBOBJX86)/EmUtil_Parse.o\
	$(TARGET_LIBOBJX86)/EmUtil_sprintMemoryAddress.o\
	$(TARGET_LIBOBJX86)/Em_receiveEvent.o\
	$(TARGET_LIBOBJX86)/EvtMemApi.o\
	$(TARGET_LIBOBJX86)/EvtMemCond.o\
	$(TARGET_LIBOBJX86)/EvtMemDebug.o\
	$(TARGET_LIBOBJX86)/FgwLog_Em.o\
	$(FRC)

INCLUDES=\
	EvtMem.h\
	EvtMemPrivate.h\
	FgwLog_Em.h\
	EvtMemUtil.h\
	$(FRC)

##############################################################
$(TARGET_LIBOBJX86)/%.o: %.c
	$(CC) $(CFLAGS_X86) -c $< -o $@

all: $(OBJS) $(INCLUDES)

clean:
	/bin/rm -f $(TARGET_LIBOBJX86)/*.o
