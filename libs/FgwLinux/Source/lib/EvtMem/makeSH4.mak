##############################################################
# (c) Copyright OMRON Corporation 1998,1999-2021
# All Rights Reserved
##############################################################
OBJ_NAME=LIB
ROOT=../../..
include ../../include.mak

TARGET_LIBSH4=$(RELEASE_ROOT)/libSH4
TARGET_LIBOBJSH4=$(TARGET_LIBSH4)/obj

##############################################################
CFLAGS_HERE= -ml -fno-strict-aliasing -fPIC -c -I/usr/include -I$(RELEASE_ROOT)/include_link
##############################################################

OBJS=\
	$(TARGET_LIBOBJSH4)EmAccessCS1Inner.o\
	$(TARGET_LIBOBJSH4)EmAccessFINS.o\
	$(TARGET_LIBOBJSH4)EmAccessFile.o\
	$(TARGET_LIBOBJSH4)EmAccessNoEvent.o\
	$(TARGET_LIBOBJSH4)EmAccessSRAM.o\
	$(TARGET_LIBOBJSH4)EmAccessShmem.o\
	$(TARGET_LIBOBJSH4)EmEvent.o\
	$(TARGET_LIBOBJSH4)EmEvent2.o\
	$(TARGET_LIBOBJSH4)EmEventApi.o\
	$(TARGET_LIBOBJSH4)EmMemory_read.o\
	$(TARGET_LIBOBJSH4)EmMemory_write.o\
	$(TARGET_LIBOBJSH4)EmUtil_Parse.o\
	$(TARGET_LIBOBJSH4)EmUtil_sprintMemoryAddress.o\
	$(TARGET_LIBOBJSH4)Em_receiveEvent.o\
	$(TARGET_LIBOBJSH4)EvtMemApi.o\
	$(TARGET_LIBOBJSH4)EvtMemCond.o\
	$(TARGET_LIBOBJSH4)EvtMemDebug.o\
	$(TARGET_LIBOBJSH4)FgwLog_Em.o\
	$(FRC)

INCLUDES=\
	EvtMem.h\
	EvtMemPrivate.h\
	FgwLog_Em.h\
	EvtMemUtil.h\
	$(FRC)

##############################################################
%.o	: %.c

$(TARGET_LIBOBJSH4)/%.o: %.c
	$(SH4CC) $(CFLAGS_HERE) -c $< -o $@

all: $(OBJS) $(INCLUDES)

clean:
	/bin/rm -f $(TARGET_LIBOBJSH4)/*.o

