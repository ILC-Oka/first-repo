#
# (c) Copyright OMRON Corporation 1998-2021
# All Rights Reserved
#
BIN_NAME=SPT
ROOT=../../..
include ../../include.mak

#############################

RELEASE_SOURCE=$(RELEASE_ROOT)/SupportApp

#############################

all: $(BIN_ARM)/ScmControl
# all: $(BIN_X86)/ScmControl $(BIN_SH4)/ScmControl $(BIN_ARM)/ScmControl

extension:
	-mkdir -p $(RELEASE_SOURCE)
	cp -r ../ScmControl $(RELEASE_SOURCE)

releaseX86: $(BIN_X86)/ScmControl extension

releaseSH4: $(BIN_SH4)/ScmControl extension

releaseARM: $(BIN_ARM)/ScmControl extension

$(BIN_X86)/ScmControl: ScmControl.c
	$(CC_X86) $(CFLAGS_X86) -o $@ $< $(LDFLAGS_X86)

$(BIN_SH4)/ScmControl: ScmControl.c
	$(CC_SH4) $(CFLAGS_SH4) $(SHOPTIONS) -o $@ $< $(LDFLAGS_SH4)

$(BIN_ARM)/ScmControl: ScmControl.c
	$(CC_ARM) $(CFLAGS_ARM) -o $@ $< $(LDFLAGS_ARM)

clean:
	-rm -f $(BIN_X86)/ScmControl $(BIN_SH4)/ScmControl $(BIN_ARM)/ScmControl

clobber: clean

