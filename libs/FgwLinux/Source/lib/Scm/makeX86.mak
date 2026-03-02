##############################################################
# (c) Copyright OMRON Corporation 1998,1999-2021
# All Rights Reserved
##############################################################
OBJ_NAME=LIB
ROOT=../../..
include ../../include.mak

TARGET_LIBX86=$(RELEASE_ROOT)/libX86
TARGET_LIBOBJX86=$(TARGET_LIBX86)/obj

##############################################################

CFLAGS_X86 += -fPIC -c -I ../MsgApi

##############################################################

OBJS=\
	$(TARGET_LIBOBJX86)/FgwScmApi.o\
	$(TARGET_LIBOBJX86)/FgwLibClient.o\
	$(FRC)

INCLUDE=\
	FgwScm.h\
	$(FRC)

##############################################################
%.o	: %.c

$(TARGET_LIBOBJX86)/%.o: %.c
	$(CC_X86) $(CFLAGS_X86) -c $< -o $@

all: $(OBJS) $(INCLUDE)

clean:
	-rm -f $(TARGET_LIBOBJX86)/*.o

