#
#	(c) Copyright OMRON Corporaion 2018
#	All Rights Reserved
#
OBJ_NAME=APETN
ROOT=../../..
include ../../include.mak

##############################
# use g++

##############################

OBJS=\
	$(OBJ_ARM)/FinsMessage.o\
	$(OBJ_ARM)/Fins2MdbsTranslator.o\
	$(OBJ_ARM)/Fins2TCPRequest.o\
	$(OBJ_ARM)/FinsRequestTemporaryStorage.o\
	$(OBJ_ARM)/Fins2TCPResponse.o\
	$(OBJ_ARM)/Mdbs2FinsTranslator.o\
	$(OBJ_ARM)/TCPCommunicator.o\
	$(OBJ_ARM)/MultiComuTemplate.o\
	$(OBJ_ARM)/FinsComu.o\
	$(OBJ_ARM)/Modbus.o\
	$(OBJ_ARM)/TCPSocketInfo.o\
	$(OBJ_ARM)/Setting.o\
	$(OBJ_ARM)/Translator.o\
	$(OBJ_ARM)/SharedData.o\
	$(OBJ_ARM)/APETNMain.o\
	$(FRC)

SRCS=\
	APETNMain.cpp\
	FinsComu.cpp\
	TCPSocketInfo.cpp\
	Setting.cpp\
	Translator.cpp\
	SharedData.cpp\
	Modbus.cpp\
	FinsMessage.cpp\
	Fins2MdbsTranslator.cpp\
	Fins2TCPRequest.cpp\
	FinsRequestTemporaryStorage.cpp\
	Fins2TCPResponse.cpp\
	Mdbs2FinsTranslator.cpp\
	TCPCommunicator.cpp\
	MultiComuTemplate.cpp\
	$(FRC)

INCLUDES=\
	include/ApEtn.h\
	include/CommonDef.h\
	include/Communicator.h\
	include/Fins2MdbsTranslator.h\
	include/Fins2TCPRequest.h\
	include/Fins2TCPResponse.h\
	include/FinsComu.h\
	include/FinsRequestTemporaryStorage.h\
	include/Mdbs2FinsTranslator.h\
	include/Modbus.h\
	include/MultiComuTemplate.h\
	include/MutexLock.h\
	include/Setting.h\
	include/SharedData.h\
	include/TCPCommunicator.h\
	include/TCPSocketInfo.h\
	include/Translator.h\
	include/myfins.h\
	include/myglobalvar.h\
	include/myprofile.h\
	include/mytcp.h

##############################

all: releaseARM

clean:
	-rm -f $(OBJ_ARM)/*.o

clobber: clean
	-rm -f $(BIN_ARM)/ApEtn

## ARM ##
releaseARM : $(BIN_ARM)/ApEtn

$(BIN_ARM)/ApEtn : $(OBJS)
	@- $(MD_BIN_ARM)
	$(CXX_ARM) $(CXXFLAGS_ARM) $(OBJS) -o $@ $(LDFLAGS_ARM)

$(OBJ_ARM)/%.o : %.cpp $(INCLUDES)
	@- $(MD_OBJ_ARM)
	$(CXX_ARM) -Iinclude $(CFLAGS_ARM) -c $< -o $@

