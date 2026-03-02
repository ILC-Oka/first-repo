#
#	(c) Copyright OMRON Corporaion 1998-2021
#	All Rights Reserved
#
ROOT=../../..
include ../../include.mak

##############################

OBJS=\
	$(OBJ_ARM)/HlkProfile.o  \
	$(OBJ_ARM)/HlkTrans.o  \
	$(OBJ_ARM)/HlkUnit.o  \
	$(OBJ_ARM)/NspCommon.o  \
	$(OBJ_ARM)/c_conv.o  \
	$(OBJ_ARM)/fa_conv.o \
	$(OBJ_ARM)/rut.o \
	$(OBJ_ARM)/cnvtbl.o \
	$(FRC)

INCLUDES=\
	HlkCommon.h  \
	HlkProfile.h  \
	HlkUnit.h  \
	NspCommon.h  \
	c_conv.h  \
	errmsg.h  \
	fa_conv.h

##############################

all:  releaseARM

clean:
	-rm -f $(OBJ_ARM)/*.o $(OBJ_ARM)/Sway

clobber: clean
	-rm -f $(BIN_ARM)/Sway

## ARM ##
releaseARM: $(BIN_ARM)/Sway

$(BIN_ARM)/Sway: $(OBJS)
	@-mkdir -p $(BIN_ARM)
	$(ARMCC) $(CFLAGS_ARM) $(OBJS) -o $(BIN_ARM)/Sway $(LDFLAGS_ARM)

$(OBJ_ARM)/%.o: %.c $(INCLUDES)
	@- $(MD_OBJ_ARM)
	$(ARMCC) $(CFLAGS_ARM) -c $< -o $@

