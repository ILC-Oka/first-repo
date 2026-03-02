#
#	(c) Copyright OMRON Corporaion 1998-2000
#	All Rights Reserved
#
OBJ_NAME=NTLK
ROOT=../../..
include ../../include.mak

##############################
OBJS=\
	$(OBJ_ARM)/NspCommon.o		\
	$(OBJ_ARM)/NtlkProfile.o	\
	$(OBJ_ARM)/NtlkUnit.o		\
	$(OBJ_ARM)/ntc_conv.o		\
	$(OBJ_ARM)/ntcs1_conv.o		\
	$(OBJ_ARM)/ntcv_conv.o		\
	$(OBJ_ARM)/NtlkTrans.o		\
	$(OBJ_ARM)/NtlkCommon.o		\
	$(OBJ_ARM)/rut.o			\
	$(OBJ_ARM)/cnvtbl.o			\
	$(FRC)

INCLUDES=\
	NspCommon.h	\
	NtlkProfile.h	\
	NtlkUnit.h	\
	errmsg.h	\
	nt_conv.h \
	rut.h

##############################

all:  releaseARM

## ARM ##
releaseARM: $(BIN_ARM)/Ntlk

$(BIN_ARM)/Ntlk: $(OBJ_ARM)/Ntlk
	@- mkdir -p $(BIN_ARM)
	-cp $(OBJ_ARM)/Ntlk $(BIN_ARM)/Ntlk

$(OBJ_ARM)/Ntlk: $(OBJS)
	$(ARMCC) $(CFLAGS_ARM) $(OBJS) -o $(OBJ_ARM)/Ntlk $(LDFLAGS_ARM)

$(OBJ_ARM)/%.o: %.c $(INCLUDES)
	@- $(MD_OBJ_ARM)
	$(ARMCC) $(CFLAGS_ARM) -c $< -o $@

clean:
	-rm -f $(OBJ_ARM)/*.o $(OBJ_ARM)/Ntlk

clobber: clean
	-rm -f $(BIN_ARM)/Ntlk

