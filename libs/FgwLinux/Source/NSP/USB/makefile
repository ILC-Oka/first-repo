#
#	(c) Copyright OMRON Corporaion 1998-2000
#	All Rights Reserved
#
OBJ_NAME=USB
ROOT=../../..
include ../../include.mak

##############################

OBJS_ARM=\
	$(OBJ_ARM)/USBUnit.o

##############################

all:  releaseARM

## ARM ##
releaseARM : $(BIN_ARM)/FgwUSB

$(BIN_ARM)/FgwUSB: $(OBJS_ARM)
	@-mkdir -p $(BIN_ARM)
	$(CC_ARM) $(CFLAGS_ARM) $(OBJS_ARM) -o $@ $(LDFLAGS_ARM)

$(OBJ_ARM)/%.o: %.c
	@- $(MD_OBJ_ARM)
	$(CC_ARM) $(CFLAGS_ARM) -c $< -o $@

clean:
	-rm -f $(OBJ_ARM)/*.o $(OBJ_ARM)/FgwUSB $(BIN_ARM)/FgwUSB

clobber: clean
	-rm -f $(OBJ_ARM)/FgwUSB $(BIN_ARM)/FgwUSB


