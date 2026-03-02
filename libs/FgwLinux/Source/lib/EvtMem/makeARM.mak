##############################################################
# (c) Copyright OMRON Corporation 1998,1999-2021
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
  $(TARGET_LIBOBJARM)/EmAccessShmem.o\
  $(TARGET_LIBOBJARM)/EmAccessFRAM.o\
  $(TARGET_LIBOBJARM)/FramFileBackend.o\
  $(TARGET_LIBOBJARM)/EmAccessSRAM.o\
  $(TARGET_LIBOBJARM)/EmAccessFINS.o\
  $(TARGET_LIBOBJARM)/EmAccessFile.o\
  $(TARGET_LIBOBJARM)/EmAccessCS1Inner.o\
  $(TARGET_LIBOBJARM)/EmEvent.o\
  $(TARGET_LIBOBJARM)/EmEvent2.o\
  $(TARGET_LIBOBJARM)/EmEventApi.o\
  $(TARGET_LIBOBJARM)/EmMemory_read.o\
  $(TARGET_LIBOBJARM)/EmMemory_write.o\
  $(TARGET_LIBOBJARM)/EmUtil_Parse.o\
  $(TARGET_LIBOBJARM)/EmUtil_sprintMemoryAddress.o\
  $(TARGET_LIBOBJARM)/Em_receiveEvent.o\
  $(TARGET_LIBOBJARM)/EvtMemApi.o\
  $(TARGET_LIBOBJARM)/EvtMemCond.o\
  $(TARGET_LIBOBJARM)/EvtMemDebug.o\
  $(TARGET_LIBOBJARM)/FgwLog_Em.o\
  $(FRC)

INCLUDES=\
 EvtMem.h\
 EvtMemPrivate.h\
 FgwLog_Em.h\
 EvtMemUtil.h\
 $(FRC)

### targets with additional options (NO_EmEventNotify, DO_SWAP)
OBJm=\
 $(TARGET_LIBOBJARM)/EmAccessNoEvent.o\
 $(TARGET_LIBOBJARM)/EmAccessShSwap.o\
 $(TARGET_LIBOBJARM)/EmAccessFRAMSwap.o\
 $(TARGET_LIBOBJARM)/EmAccessWOESwap.o
	

##############################################################
all: $(INCLUDES) $(OBJS) $(OBJm)

### $(OBJS) without additional options
$(TARGET_LIBOBJARM)/%.o: %.c
	@-mkdir -p $(TARGET_LIBARM)
	@-mkdir -p $(TARGET_LIBOBJARM)
	$(CC_ARM) $(CFLAGS_ARM) -c $< -o $@

### $(OBJm) with additional options (NO_EmEventNotify, DO_SWAP)

# Shmem :: NO_EmEventNotify
$(TARGET_LIBOBJARM)/EmAccessNoEvent.o: EmAccessShmem.c
	$(CC_ARM) $(CFLAGS_ARM) -DNO_EmEventNotify -c $< -o $@

# Shmem :: NO_EmEventNotify + DO_SWAP
$(TARGET_LIBOBJARM)/EmAccessWOESwap.o: EmAccessShmem.c
	$(CC_ARM) $(CFLAGS_ARM) -DDO_SWAP -DNO_EmEventNotify -c $< -o $@

# Shmem :: DO_SWAP
$(TARGET_LIBOBJARM)/EmAccessShSwap.o: EmAccessShmem.c
	$(CC_ARM) $(CFLAGS_ARM) -DDO_SWAP -c $< -o $@

# FRAM  :: DO_SWAP
$(TARGET_LIBOBJARM)/EmAccessFRAMSwap.o: EmAccessFRAM.c
	$(CC_ARM) $(CFLAGS_ARM) -DDO_SWAP -c $< -o $@

clean:
	-rm -f $(TARGET_LIBOBJARM)/*.o

