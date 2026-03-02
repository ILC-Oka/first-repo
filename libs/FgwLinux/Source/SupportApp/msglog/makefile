#
#	(c) Copyright OMRON Corporaion 1998-2021
#	All Rights Reserved
#
OBJ_NAME=SPT
ROOT=../../..
include ../../include.mak
PROG=MsgLogView

##############################

RELEASE_SOURCE=$(RELEASE_ROOT)/SupportApp

##############################

all: $(BIN_ARM)/$(PROG)

releaseX86: $(BIN_X86)/$(PROG) extension

releaseSH4: $(BIN_SH4)/$(PROG) extension

releaseARM: $(BIN_ARM)/$(PROG) extension

$(BIN_X86)/$(PROG): MsgLogView.c
	$(CC_X86) $(CFLAGS_X86) -o $@ $< $(LDFLAGS_X86)

$(BIN_SH4)/$(PROG): MsgLogView.c
	$(CC_SH4) $(CFLAGS_SH4) $(SHOPTIONS) -o $@ $< $(LDFLAGS_SH4)

$(BIN_ARM)/$(PROG): MsgLogView.c
	$(CC_ARM) $(CFLAGS_ARM) -o $@ $< $(LDFLAGS_ARM)

clean:
	-rm -f -R $(BIN_X86)/$(PROG) $(BIN_X86)/$(PROG) $(BIN_ARM)/$(PROG)

clobber: clean

extension:
	-mkdir -p $(RELEASE_SOURCE)
	-cp -r ../msglog $(RELEASE_SOURCE)

