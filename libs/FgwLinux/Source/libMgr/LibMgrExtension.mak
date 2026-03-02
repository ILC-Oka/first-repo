#-----------------------------------------------------
# (c) Copyright OMRON Corporation 1998,1999-2001
# All Rights Reserved
#-----------------------------------------------------
ROOT=/home/root/FgwQnx
ARCHIVE=FgwLibMgrObjs.a
#-----------------------------------------------------
#CFLAGS=-g -I ../MsgApi -I ../EvtMem
CFLAGS=-Oxt -w5 -I/usr/include/Fgw
#LDFLAGS=-g -l FgwApp -l mqueue3r
LDFLAGS=-Oxt -l FgwApp
#-----------------------------------------------------
OBJS= \
	FgwLibMgr \
	$(FRC)

SUBOBJS=\
	FgwLibMgr.o \
	LibMgrShmem.o \
	LibMgrFinsMsg.o \
	LibMgrEmEvent.o \
	LibMgrScm.o\
	$(FRC)

all:  FgwLibMgr.o
	$(CC) -T1 -o FgwLibMgr FgwLibMgr.o $(ARCHIVE) $(LDFLAGS)
	-usemsg $@ usemsg.txt
	-rm -f FgwLibMgr.o

clobber:
	-rm $(OBJS)

FgwLibMgr.o:
	ar xv $(ARCHIVE) FgwLibMgr.o

