##############################################################
# (c) Copyright OMRON Corporation 1998,1999-2001
# All Rights Reserved
##############################################################
OBJ_NAME=LIB
ROOT=../../..
include ../../include.mak

TARGET_LIBSH4=$(RELEASE_ROOT)/libSH4
TARGET_LIBOBJSH4=$(TARGET_LIBARM)/obj

##############################################################

CFLAGS_SH4 += -ml -fno-strict-aliasing -fPIC -c -I../MsgApi

##############################################################
OBJS=\
	$(TARGET_LIBOBJSH4)/FgwScmApi.o\
	$(TARGET_LIBOBJSH4)/FgwLibClient.o\
	$(FRC)

INCLUDES=\
	FgwScm.h\
	$(FRC)

##############################################################
%.o	: %.c

$(TARGET_LIBOBJSH4)/%.o: %.c
	$(CC_SH4) $(CFLAGS_SH4) -c $< -o $@

all: $(OBJS) $(INCLUDES)

clean:
	-rm -f $(TARGET_LIBOBJSH4)/*.o

