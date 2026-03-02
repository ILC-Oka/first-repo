#
#	(c) Copyright OMRON Corporaion 1998-2021
#	All Rights Reserved
#
BIN_NAME=SPT
ROOT=../../..
include ../../include.mak

##############################

RELEASE_SOURCE=$(RELEASE_ROOT)/SupportApp

##############################
OBJSX86=\
	$(BIN_X86)/EmRand\
	$(BIN_X86)/EmDump\
	$(BIN_X86)/EmWrite\
	$(BIN_X86)/peepEventPort\
	$(BIN_X86)/EmCatch\
	$(BIN_X86)/sendEvent\
	$(BIN_X86)/EmCatch\
	$(BIN_X86)/peepCondition\
	$(BIN_X86)/setCondition\
	$(BIN_X86)/clearCondition\
	$(FRC)

OBJSSH4=\
	$(BIN_SH4)/EmRand\
	$(BIN_SH4)/EmDump\
	$(BIN_SH4)/EmWrite\
	$(BIN_SH4)/peepEventPort\
	$(BIN_SH4)/EmCatch\
	$(BIN_SH4)/sendEvent\
	$(BIN_SH4)/EmCatch\
	$(BIN_SH4)/peepCondition\
	$(BIN_SH4)/setCondition\
	$(BIN_SH4)/clearCondition\
	$(FRC)

OBJSARM=\
	$(BIN_ARM)/EmRand\
	$(BIN_ARM)/EmDump\
	$(BIN_ARM)/EmWrite\
	$(FRC)
#	$(BIN_ARM)/peepCondition\
#	$(BIN_ARM)/EmCatch\
#	$(BIN_ARM)/sendEvent\
#	$(BIN_ARM)/EmCatch\
#	$(BIN_ARM)/setCondition\
#	$(BIN_ARM)/clearCondition\
#	$(BIN_ARM)/peepEventPort\

all: $(OBJSARM)

extension:
	-mkdir -p $(RELEASE_SOURCE)
	-cp -r ../EvtMem $(RELEASE_SOURCE)

releaseX86: $(OBJSX86) extension

releaseSH4: $(OBJSSH4) extension

releaseARM: $(OBJSARM) extension

cleanX86:
	-rm -f $(OBJSX86)

cleanSH4:
	-rm -f $(OBJSSH4)

cleanARM:
	-rm -f $(OBJSARM)

clean: cleanX86 cleanSH4 cleanARM

clobberX86: cleanX86

clobberSH4: cleanSH4

clobberARM: cleanARM

clobber: clobberX86 clobberSH4 clobberARM

## X86 ##
$(BIN_X86)/EmCatch: EmCatch.c $(LIBFGWFILE)
	$(CC_X86) $(CFLAGS_X86) -o $@ $< $(LDFLAGS_X86)

$(BIN_X86)/sendEvent: sendEvent.c $(LIBFGWFILE)
	$(CC_X86) $(CFLAGS_X86) -o $@ $< $(LDFLAGS_X86)

$(BIN_X86)/setCondition: setCondition.c $(LIBFGWFILE)
	$(CC_X86) $(CFLAGS_X86) -o $@ $< $(LDFLAGS_X86)

$(BIN_X86)/clearCondition: clearCondition.c $(LIBFGWFILE)
	$(CC_X86) $(CFLAGS_X86) -o $@ $< $(LDFLAGS_X86_X86)

$(BIN_X86)/EmRand: EmRand.c $(LIBFGWFILE)
	$(CC_X86) $(CFLAGS_X86) -o $@ $< $(LDFLAGS_X86)

$(BIN_X86)/EmDump: EmDump.c $(LIBFGWFILE)
	$(CC_X86) $(CFLAGS_X86) -o $@ $< $(LDFLAGS_X86)

$(BIN_X86)/EmWrite: EmWrite.c $(LIBFGWFILE)
	$(CC_X86) $(CFLAGS_X86) -o $@ $< $(LDFLAGS_X86)

$(BIN_X86)/peepCondition: peepCondition.c $(LIBFGWFILE)
	$(CC_X86) $(CFLAGS_X86) -o $@ $< $(LDFLAGS_X86)

$(BIN_X86)/peepEventPort: peepEventPort.c $(LIBFGWFILE)
	$(CC_X86) $(CFLAGS_X86) -o $@ $< $(LDFLAGS_X86)

## SH4 ##
$(BIN_SH4)/EmCatch: EmCatch.c $(LIBFGWFILE)
	$(CC_SH4) $(CFLAGS_SH4) $(SHOPTIONS) -o $@ $< $(LDFLAGS_SH4)

$(BIN_SH4)/sendEvent: sendEvent.c $(LIBFGWFILE)
	$(CC_SH4) $(CFLAGS_SH4) $(SHOPTIONS) -o $@ $< $(LDFLAGS_SH4)

$(BIN_SH4)/setCondition: setCondition.c $(LIBFGWFILE)
	$(CC_SH4) $(CFLAGS) $(SHOPTIONS) -o $@ $< $(LDFLAGS_SH4)

$(BIN_SH4)/clearCondition: clearCondition.c $(LIBFGWFILE)
	$(CC_SH4) $(CFLAGS) $(SHOPTIONS) -o $@ $< $(LDFLAGS_SH4)

$(BIN_SH4)/EmRand: EmRand.c $(LIBFGWFILE)
	$(CC_SH4) $(CFLAGS) $(SHOPTIONS) -o $@ $< $(LDFLAGS_SH4)

$(BIN_SH4)/EmDump: EmDump.c $(LIBFGWFILE)
	$(CC_SH4) $(CFLAGS) $(SHOPTIONS) -o $@ $< $(LDFLAGS_SH4)

$(BIN_SH4)/EmWrite: EmWrite.c $(LIBFGWFILE)
	$(CC_SH4) $(CFLAGS) $(SHOPTIONS) -o $@ $< $(LDFLAGS_SH4)

$(BIN_SH4)/peepCondition: peepCondition.c $(LIBFGWFILE)
	$(CC_SH4) $(CFLAGS) $(SHOPTIONS) -o $@ $< $(LDFLAGS_SH4)

$(BIN_SH4)/peepEventPort: peepEventPort.c $(LIBFGWFILE)
	$(CC_SH4) $(CFLAGS) $(SHOPTIONS) -o $@ $< $(LDFLAGS_SH4)

## ARM ##
$(BIN_ARM)/EmCatch: EmCatch.c $(LIBFGWFILE)
	$(CC_ARM) $(CFLAGS_ARM) -o $@ $< $(LDFLAGS_ARM)

$(BIN_ARM)/sendEvent: sendEvent.c $(LIBFGWFILE)
	$(CC_ARM) $(CFLAGS_ARM) -o $@ $< $(LDFLAGS_ARM)

$(BIN_ARM)/setCondition: setCondition.c $(LIBFGWFILE)
	$(CC_ARM) $(CFLAGS_ARM) -o $@ $< $(LDFLAGS_ARM)

$(BIN_ARM)/clearCondition: clearCondition.c $(LIBFGWFILE)
	$(CC_ARM) $(CFLAGS_ARM) -o $@ $< $(LDFLAGS_ARM)

$(BIN_ARM)/EmRand: EmRand.c $(LIBFGWFILE)
	$(CC_ARM) $(CFLAGS_ARM) -o $@ $< $(LDFLAGS_ARM)

$(BIN_ARM)/EmDump: EmDump.c $(LIBFGWFILE)
	$(CC_ARM) $(CFLAGS_ARM) -o $@ $< $(LDFLAGS_ARM)

$(BIN_ARM)/EmWrite: EmWrite.c $(LIBFGWFILE)
	$(CC_ARM) $(CFLAGS_ARM) -o $@ $< $(LDFLAGS_ARM)

$(BIN_ARM)/peepCondition: peepCondition.c $(LIBFGWFILE)
	$(CC_ARM) $(CFLAGS_ARM) -o $@ $< $(LDFLAGS_ARM)

$(BIN_ARM)/peepEventPort: peepEventPort.c $(LIBFGWFILE)
	$(CC_ARM) $(CFLAGS_ARM) -o $@ $< $(LDFLAGS_ARM)

