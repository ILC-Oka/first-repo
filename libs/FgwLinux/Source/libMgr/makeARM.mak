##############################################################
# (c) Copyright OMRON Corporation 1998,1999-2001
# All Rights Reserved
##############################################################
#FGWROOT=/home/nishi/FgwLinux
FGWROOT=../../
#CC = /home/hmi/tix/linux-devkit/sysroots/x86_64-arago-linux/usr/bin/arm-linux-gnueabihf-gcc
#CC=/opt/tix/filesystem/x86_64-arago-linux/usr/bin/arm-linux-gnueabihf-gcc
#CC=/opt/tifs8/usr/bin/arm-linux-gnueabihf-gcc

#TARGET_LIBARM=$(RELEASE_ROOT)/libARM
TARGET_LIBARM=$(FGWROOT)Release/libARM
TARGET_LIBOBJARM=$(TARGET_LIBARM)/obj


##############################################################
CFLAGS= -g3 -DNB_V1 -I/opt/fsl-imx-xwayland/6.6-scarthgap/sysroots/cortexa7t2hf-neon-poky-linux-gnueabi/usr/include -I$(FGWROOT)/Release/include -I$(FGWROOT)/Release/include_link -Wall
#LDFLAGS= $(FGWROOT)/Release/libARM/libFgwApp.so.2.8 -lrt -ldl
LDFLAGS= -lrt -ldl
#TARGET	= ARM/FgwLibMgr
TARGET	= $(TARGET_LIBARM)/libFgwScm.so
#SHARE_LIB = $(FGWROOT)/Release/libARM/libFgwApp.so.2.8
SHARE_LIB = $(TARGET_LIBARM)/libFgwApp.so

##############################################################

OBJS=\
	$(TARGET_LIBOBJARM)/FgwLibMgr.o		\
	$(TARGET_LIBOBJARM)/FgwLog_LibMgr.o	\
	$(TARGET_LIBOBJARM)/LibMgrScm.o	\
#	./ARM/LibMgrScm.o		\
#	./ARM/LibMgrCs1.o		\
	$(FRC)

INCLUDE=\
	FgwLibClient.h		\
	FgwLibMgr.h			\
	FgwLog_LibMgr.h		\
	LibMgrPrivate.h		\
	$(FRC)



##############################################################
%.o	: %.c

ARM/%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

#all: $(TARGET) ARM/LibMgrScm.o 
all: $(TARGET) $(TARGET_LIBOBJARM)/LibMgrScm.o 

$(TARGET):$(OBJS)
#	$(CC) $(CFLAGS) -o $@ $(OBJS) $(SHARE_LIB) $(LDFLAGS)
	$(CC) $(CFLAGS) -shared -Wl,-soname, -o $@ $(OBJS) $(SHARE_LIB) $(LDFLAGS)

$(TARGET_LIBOBJARM)/LibMgrScm.o:LibMgrScm.c
	$(CC) $(CFLAGS) -fPIC -c $< -o $@

$(TARGET_LIBOBJARM)/FgwLibMgr.o:FgwLibMgr.c
	$(CC) $(CFLAGS) -fPIC -c $< -o $@

$(TARGET_LIBOBJARM)/FgwLog_LibMgr.o:FgwLog_LibMgr.c
	$(CC) $(CFLAGS) -fPIC -c $< -o $@

clobber: clean
	/bin/rm -f $(TARGET)

clean:
#	/bin/rm -f ARM/*.o
	/bin/rm -f $(TARGET)
	/bin/rm -f $(TARGET_LIBOBJARM)/FgwLibMgr.o
	/bin/rm -f $(TARGET_LIBOBJARM)/FgwLog_LibMgr.o
	/bin/rm -f $(TARGET_LIBOBJARM)/LibMgrScm.o


