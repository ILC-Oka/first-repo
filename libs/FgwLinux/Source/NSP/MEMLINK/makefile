#
#	(c) Copyright OMRON Corporaion 1998-2021
#	All Rights Reserved
#
OBJ_NAME=MEMLINK
ROOT=../../..
include ../../include.mak

##############################

OBJS=\
	$(OBJ_ARM)/MlkParsing.o \
	$(OBJ_ARM)/MlkProfile.o \
	$(OBJ_ARM)/MlkTrans.o \
	$(OBJ_ARM)/MlkUnit.o	\
	$(OBJ_ARM)/MlkCommon.o	\
	$(OBJ_ARM)/NspCommon.o	\
	$(OBJ_ARM)/mlkque.o	\
	$(OBJ_ARM)/rut.o		\
	$(OBJ_ARM)/MlkEMIF.o	\
	$(FRC)

INCLUDES=\
	include/errmsg.h \
	include/MlkProfile.h \
	include/MlkParsing.h \
	include/MlkTrans.h \
	include/RutMethodDefs.h \
	include/EmErrorId.h \
	include/EmError.h \
	include/vardata.h \
	include/NspCommon.h \
	include/FgwSerialUtil.h \
	include/MlkCommon.h \
	include/MLKEMIF.h \
	include/MlkUnit.h \
	include/mlkque.h \
	include/rut.h

##############################

all:  releaseARM

clean:
	-rm -f $(OBJ_ARM)/*.o

clobber: clean
	-rm -f $(BIN_ARM)/MEMLINK

## ARM ##
releaseARM : $(BIN_ARM)/MEMLINK

$(BIN_ARM)/MEMLINK: $(OBJS)
	@-mkdir -p $(BIN_ARM)
	$(CC_ARM) $(CFLAGS_ARM) $(OBJS) -o $@ $(LDFLAGS_ARM)

$(OBJ_ARM)/%.o : %.c $(INCLUDES)
	@- $(MD_OBJ_ARM)
	$(CC_ARM) -I./include $(CFLAGS_ARM) -c $< -o $@

