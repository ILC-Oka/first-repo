#
#	(c) Copyright OMRON Corporaion 1998-2000
#	All Rights Reserved
#
OBJ_NAME=SPT
ROOT=../../..
include ../../include.mak
PROG=peepUnits

##############################

RELEASE_SOURCE=$(RELEASE_ROOT)/SupportApp

##############################

all: releaseARM

releaseX86: $(BIN_X86)/$(PROG) extension
releaseSH4: $(BIN_SH4)/$(PROG) extension
releaseARM: $(BIN_ARM)/$(PROG)

$(BIN_X86)/$(PROG): peepUnits.c
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS_X86)

$(BIN_SH4)/$(PROG): peepUnits.c
	$(SH4CC) $(CFLAGS) $(SHOPTION) -o $@ $< $(LDFLAGS_SH4)

$(BIN_ARM)/$(PROG): peepUnits.c
	$(ARMCC) $(CFLAGS_ARM) -o $@ $< $(LDFLAGS_ARM)

clean: 
	-rm -f $(BIN_X86)/$(PROG) $(BIN_SH4)/$(PROG) $(BIN_ARM)/$(PROG)

clobber: clean

extension:
	-cp -r ../peepUnits $(RELEASE_SOURCE)

