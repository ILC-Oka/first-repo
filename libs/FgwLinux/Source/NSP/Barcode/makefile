#
#	(c) Copyright OMRON Corporaion 1998-2021
#	All Rights Reserved
#
OBJ_NAME=BCR
ROOT=../../..
include ../../include.mak

#############################

all: releaseARM
#all: releaseX86 releaseSH4 releaseARM

clean:
	-rm -f $(OBJ_X86)/*.o $(OBJ_SH4)/*.o $(OBJ_ARM)/*.o

clobber: clean
	-rm -f $(BIN_X86)/Barcode $(BIN_SH4)/Barcode $(BIN_ARM)/Barcode

## X86 ##
releaseX86: $(BIN_X86)/Barcode

$(BIN_X86)/Barcode: $(LIBFGW) Barcode.c
	@-mkdir -p $(BIN_X86)
	$(CC_X86) $(CFLAGS_X86) -o $(OBJ_X86)/Barcode Barcode.c $(LDFLAGS_X86)

## SH4 ##
releaseSH4: $(BIN_SH4)/Barcode

$(BIN_SH4)/Barcode: Barcode.c $(LIBFGW)
	@-mkdir -p $(BIN_SH4)
	$(CC_SH4) $(CFLAGS_SH4) $(SHOPTIONS) -o $@ $< $(LDFLAGS_SH4)

## ARM ##
releaseARM: $(BIN_ARM)/Barcode

$(BIN_ARM)/Barcode: Barcode.c rut.c $(LIBFGW)
	@-mkdir -p $(BIN_ARM)
	$(CC_ARM) $(CFLAGS_ARM) -o $@ Barcode.c rut.c $(LDFLAGS_ARM)

