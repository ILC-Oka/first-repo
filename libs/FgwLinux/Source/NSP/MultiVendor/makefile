#
#	(c) Copyright OMRON Corporaion 1998-2000
#	All Rights Reserved
#
OBJ_NAME=MVEN
ROOT=../../..
include ../../include.mak

##############################

CFLAGS_ARM += -Isrc/include

OBJS=\
	$(OBJ_ARM)/Multi_unit.o\
	$(OBJ_ARM)/Multi_common.o\
	$(OBJ_ARM)/Multi_profile.o\
	$(OBJ_ARM)/Multi_trans.o\
	$(OBJ_ARM)/rut.o\
	\
	$(OBJ_ARM)/mcl_common.o\
	$(OBJ_ARM)/mcl_conv.o\
	$(OBJ_ARM)/mcl_trans.o\
	$(OBJ_ARM)/mclQ_conv.o\
	$(OBJ_ARM)/mclQ_trans.o\
	\
	$(OBJ_ARM)/HMI_proc.o\
	$(OBJ_ARM)/HMI_trans.o\
	\
	$(OBJ_ARM)/MBS_proc.o\
	$(OBJ_ARM)/MBS_trans.o\
	$(FRC)

INCLUDES=\
	src/include/errmsg.h\
	src/include/Multi_Unit.h\
	src/include/Multi_Common.h\
	src/include/Multi_Profile.h\
	src/include/Multi_Trans.h\
	\
	src/include/HMI_Error.h\
	src/include/HMI_Proc.h\
	src/include/HMI_Trans.h\
	\
	src/include/MBS_Error.h\
	src/include/MBS_Proc.h\
	src/include/MBS_Trans.h\
	\
	src/include/mcl_common.h \
	src/include/mcl_conv.h\
	src/include/mcl_trans.h\
	src/include/mclQ_conv.h\
	src/include/mclQ_Trans.h\
	\
	$(FRC)

##############################

all:  releaseARM

## ARM ##
releaseARM : $(BIN_ARM)/MVEN

$(BIN_ARM)/MVEN: $(OBJ_ARM)/MVEN
	@-mkdir -p $(BIN_ARM)
	cp $(OBJ_ARM)/MVEN $(BIN_ARM)/

$(OBJ_ARM)/MVEN: $(OBJS)
	$(ARMCC) $(CFLAGS_ARM) $(OBJS) -o $(OBJ_ARM)/MVEN $(LDFLAGS_ARM)

$(OBJ_ARM)/%.o: src/%.c $(INCLUDES)
	@- $(MD_OBJ_ARM)
	$(ARMCC) $(CFLAGS_ARM) -c $< -o $@

clean:
	-rm -f $(OBJ_ARM)/*.o $(OBJ_ARM)/MVEN

clobber: clean
	-rm -f $(BIN_ARM)/MVEN

