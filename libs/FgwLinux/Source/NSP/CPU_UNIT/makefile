#
#	(c) Copyright OMRON Corporaion 1998-2021
#	All Rights Reserved
#
OBJ_NAME=CPU_UNIT
ROOT=../../..
include ../../include.mak

##############################

all: releaseARM
# all: releaseX86 releaseSH4 releaseARM

clean:
	-rm -f $(OBJ_X86)/* $(OBJ_SH4)/* $(OBJ_ARM)/*

clobber: clean
	-rm -f $(BIN_X86)/CPU_UNIT
	-rm -f $(BIN_SH4)/CPU_UNIT
	-rm -f $(BIN_ARM)/CPU_UNIT

# X86
releaseX86: $(BIN_X86)/CPU_UNIT
	@-mkdir -p $(BIN_X86)
	-cp -f $(OBJ_X86)/CPU_UNIT $(BIN_X86)/CPU_UNIT

$(BIN_X86)/CPU_UNIT: CPU_UNIT.c
	@- $(MD_OBJ_X86)
	$(CC) $(CFLAGS_X86) -o $(OBJ_X86)/CPU_UNIT CPU_UNIT.c $(LDFLAGS_X86)

# SH4
releaseSH4: $(BIN_SH4)/CPU_UNIT clobber
	@-mkdir -p $(BIN_SH4)
	-cp -f $(OBJ_SH4)/CPU_UNIT $(BIN_SH4)/CPU_UNIT

$(BIN_SH4)/CPU_UNIT: CPU_UNIT.c
	@- $(MD_OBJ_SH4)
	$(SH4CC) $(CFLAGS_SH4) $(SHOPTIONS) -o $(OBJ_SH4)/CPU_UNIT CPU_UNIT.c $(LDFLAGS_SH4)

# ARM
releaseARM: $(BIN_ARM)/CPU_UNIT
	@-mkdir -p $(BIN_ARM)
	-cp -f $(OBJ_ARM)/CPU_UNIT $(BIN_ARM)/CPU_UNIT

$(BIN_ARM)/CPU_UNIT : CPU_UNIT.c $(OBJ_ARM)/CPU_TYPE.o
	@- $(MD_OBJ_ARM)
	$(ARMCC) $(CFLAGS_ARM) -o $(OBJ_ARM)/CPU_UNIT CPU_UNIT.c $(OBJ_ARM)/CPU_TYPE.o $(LDFLAGS_ARM)

$(OBJ_ARM)/CPU_TYPE.o : CPU_TYPE.c
	$(ARMCC) $(CFLAGS_ARM) -o $(OBJ_ARM)/CPU_TYPE.o -c CPU_TYPE.c


