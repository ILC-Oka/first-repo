#
#	(c) Copyright OMRON Corporaion 1998-2021
#	All Rights Reserved
#
BIN_NAME=SPT
ROOT=../../..
include ../../include.mak

##############################

RELEASE_SOURCE=$(RELEASE_ROOT)/SupportApp

OBJSX86=$(BIN_X86)/iniCnv $(BIN_X86)/iniMod $(BIN_X86)/edtINI
OBJSSH4=$(BIN_SH4)/iniCnv $(BIN_SH4)/iniMod $(BIN_SH4)/edtINI
OBJSARM=$(BIN_ARM)/iniCnv $(BIN_ARM)/iniMod $(BIN_ARM)/edtINI \
        $(BIN_ARM)/getINI $(BIN_ARM)/setINI

##############################

all: releaseARM

extension:
	-mkdir -p $(RELEASE_SOURCE)
	-cp -r ../iniCnv $(RELEASE_SOURCE)

releaseX86:	$(OBJSX86)
releaseSH4:	$(OBJSSH4)
releaseARM:	$(OBJSARM)

releaseX86: $(OBJSX86) extension

releaseSH4: $(OBJSSH4) extension

releaseARM: $(OBJSARM) extension

$(BIN_X86)/iniCnv: iniCnv.c
	$(CC_X86) $(CFLAGS_X86) -o $@ $< $(LDFLAGS_X86)

$(BIN_X86)/iniMod: iniMod.c
	$(CC_X86) $(CFLAGS_X86) -o $@ $< $(LDFLAGS_X86)

$(BIN_X86)/edtINI: edtINI.c
	$(CC_X86) $(CFLAGS_X86) -o $@ $< $(LDFLAGS_X86)

$(BIN_SH4)/iniCnv: iniCnv.c
	$(CC_SH4) $(CFLAGS_SH4) $(SHOPTIONS) -o $@ $< $(LDFLAGS_SH4)

$(BIN_SH4)/iniMod: iniMod.c
	$(CC_SH4) $(CFLAGS_SH4) $(SHOPTIONS) -o $@ $< $(LDFLAGS_SH4)

$(BIN_SH4)/edtINI: edtINI.c
	$(CC_SH4) $(CFLAGS_SH4) $(SHOPTIONS) -o $@ $< $(LDFLAGS_SH4)

$(BIN_ARM)/iniCnv: iniCnv.c
	$(CC_ARM) $(CFLAGS_ARM) -o $@ $< $(LDFLAGS_ARM)

$(BIN_ARM)/iniMod: iniMod.c
	$(CC_ARM) $(CFLAGS_ARM) -o $@ $< $(LDFLAGS_ARM)

$(BIN_ARM)/edtINI: edtINI.c
	$(CC_ARM) $(CFLAGS_ARM) -o $@ $< $(LDFLAGS_ARM)

$(BIN_ARM)/getINI: getINI.c
	$(CC_ARM) $(CFLAGS_ARM) -o $@ $< $(LDFLAGS_ARM)

$(BIN_ARM)/setINI: setINI.c
	$(CC_ARM) $(CFLAGS_ARM) -o $@ $< $(LDFLAGS_ARM)

cleanX86:
	-rm -f $(OBJSX86)

cleanSH4:
	-rm -f $(OBJSSH4)

cleanARM:
	-rm -f $(OBJSARM)

clean: cleanX86 cleanSH4 cleanARM

clobber: clean

