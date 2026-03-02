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
	$(TARGET_LIBOBJARM)/FgwScmApi.o\
	$(TARGET_LIBOBJARM)/FgwLibClient.o\
	$(FRC)

INCLUDES=\
	FgwScm.h\
	$(FRC)

##############################################################
%.o	: %.c

$(TARGET_LIBOBJARM)/%.o: %.c
	@-mkdir -p $(TARGET_LIBARM)
	@-mkdir -p $(TARGET_LIBOBJARM)
	$(CC) $(CFLAGS_ARM) -c $< -o $@

all: $(OBJS) $(INCLUDES)

clean:
	-rm -f $(TARGET_LIBOBJARM)/*.o

