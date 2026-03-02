#
#	(c) Copyright OMRON Corporaion 1998-2000
#	All Rights Reserved
#
BIN_NAME=SPT
ROOT=../../..
include ../../include.mak

##############################

RELEASE_SOURCE=$(RELEASE_ROOT)/SupportApp

##############################

# all: $(BIN_X86)/fisend $(BIN_SH4)/fisend $(BIN_ARM)/fisend
all: $(BIN_ARM)/fisend

extension:
	-mkdir -p $(RELEASE_SOURCE)
	-cp -r ../fisend $(RELEASE_SOURCE)

releaseX86: clobber $(BIN_X86)/fisend extension

releaseSH4: clobber $(BIN_SH4)/fisend extension

releaseARM: clobber $(BIN_ARM)/fisend extension

$(BIN_X86)/fisend: fisend.c
	$(CC_X86) $(CFLAGS_X86) -o $@ $< $(LDFLAGS_X86)

$(BIN_SH4)/fisend: fisend.c
	$(CC_SH4) $(CFLAGS_SH4) $(SHOPTIONS) -o $@ $< $(LDFLAGS_SH4)

$(BIN_ARM)/fisend: fisend.c
	$(CC_ARM) $(CFLAGS_ARM) -o $@ $< $(LDFLAGS_ARM)

clean:
	-rm -f $(BIN_X86)/fisend $(BIN_SH4)/fisend $(BIN_ARM)/fisend

clobber: clean
	-rm -f $(BIN_X86)/fisend $(BIN_SH4)/fisend $(BIN_ARM)/fisend

