#
#	(c) Copyright OMRON Corporaion 1998-2021
#	All Rights Reserved
#
OBJ_NAME=ETN
ROOT=../../..
include ../../include.mak

##############################

all: releaseARM
#all: releaseX86 releaseSH4 releaseARM

clean: 
	-rm -f $(OBJ_X86)/FgwEtn $(OBJ_SH4)/FgwEtn $(OBJ_ARM)/FgwEtn

clobber: clean
	-rm -f $(BIN_X86)/FgwEtn $(BIN_SH4)/FgwEtn $(BIN_ARM)/FgwEtn

## X86 ##
releaseX86: $(BIN_X86)/FgwEtn

$(BIN_X86)/FgwEtn: $(OBJ_X86)/FgwEtn
	@-mkdir -p $(BIN_X86)
	cp $(OBJ_X86)/FgwEtn $(BIN_X86)/FgwEtn

$(OBJ_X86)/FgwEtn: $(LIBFGWX86) etn.c
	@- $(MD_OBJ_X86)
	$(CC) $(CFLAGS_X86) -o $(OBJ_X86)/etn etn.c $(LDFLAGS)

## SH4 ##
releaseSH4: $(BIN_SH4)/FgwEtn

$(BIN_SH4)/FgwEtn : $(OBJ_SH4)/FgwEtn
	@-mkdir -p $(BIN_SH4)
	cp SH4/FgwEtn $(BIN_SH4)/FgwEtn

$(OBJ_SH4)/FgwEtn: $(LIBFGWSH4) etn.c
	@- $(MD_OBJ_SH4)
	$(SH4CC) $(CFLAGS_SH4) $(SHOPTIONS) -o $(OBJ_SH4)/FgwEtn etn.c $(LDFLAGS_SH4)

## ARM ##
releaseARM: $(BIN_ARM)/FgwEtn

$(BIN_ARM)/FgwEtn : $(OBJ_ARM)/FgwEtn
	@-mkdir -p $(BIN_ARM)
	cp $(OBJ_ARM)/FgwEtn $(BIN_ARM)/FgwEtn

$(OBJ_ARM)/FgwEtn: $(LIBFGWARM) etn.c
	@- $(MD_OBJ_ARM)
	$(ARMCC) $(CFLAGS_ARM) -o $(OBJ_ARM)/FgwEtn etn.c $(LDFLAGS_ARM)

