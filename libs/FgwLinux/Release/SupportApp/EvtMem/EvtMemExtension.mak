# (c) Copyright OMRON Corporation 1998 

# All Rights Reserved

#CFLAGS=-g

CFLAGS=-Oxt

#LDFLAGS=-Oxt -l FgwApp

LDFLAGS=-Oxt -l FgwApp

LIBFGWFILE=/usr/lib/libFgwApp.a

ROOT=/home/root/FgwQnx

OBJS=\

	sendEvent\

	setCondition\

	clearCondition\

	peepEventPort\

	peepCondition\

	EmRand\

	EmDump\

	EmWrite\

	EmCatch\

	$(FRC)



all: $(OBJS)



clobber: 

	-rm $(OBJS)



EmCatch: $(LIBFGWFILE)

	cc -o EmCatch EmCatch.o $(LDFLAGS)



sendEvent: $(LIBFGWFILE)

	cc -o sendEvent sendEvent.o $(LDFLAGS)



setCondition: $(LIBFGWFILE)

	cc -o setCondition setCondition.o $(LDFLAGS)



clearCondition: $(LIBFGWFILE)

	cc -o clearCondition clearCondition.o $(LDFLAGS)



EmRand: $(LIBFGWFILE)

	cc -o EmRand EmRand.o $(LDFLAGS)



EmDump: $(LIBFGWFILE)

	cc -o EmDump EmDump.o $(LDFLAGS)



EmWrite: $(LIBFGWFILE)

	cc -o EmWrite EmWrite.o $(LDFLAGS)



peepCondition: $(LIBFGWFILE)

	cc -o peepCondition peepCondition.o $(LDFLAGS)



peepEventPort: $(LIBFGWFILE)

	cc -o peepEventPort peepEventPort.o $(LDFLAGS)



