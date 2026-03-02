# (c) Copyright OMRON Corporation 1998

# All Rights Reserved



ROOT=/home/root/FgwQnx

LIBFGW=$(ROOT)/lib/libFgwApp.a

#CFLAGS=-g -I ../MsgApi

CFLAGS=-Oxt -I ../MsgApi

#LDFLAGS=-g -l FgwApp

LDFLAGS=-Oxt -l FgwApp

OBJS=\

	CPU_UNIT.o\

	$(FRC)



CPU_UNIT: $(LIBFGW) CPU_UNIT.o

	$(CC) $(CFLAGS) -o CPU_UNIT CPU_UNIT.o $(LDFLAGS)

	-usemsg $@ usemsg.txt



clobber: 

	-rm CPU_UNIT

