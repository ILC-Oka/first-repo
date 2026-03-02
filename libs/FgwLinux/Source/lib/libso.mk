OBJ_NAME=LIB
ROOT=../..
include ../include.mak

TARGET_LIBARM=$(ROOT)/Release/libARM
TARGET_LIBOBJARM=$(TARGET_LIBARM)/obj

##############################################################

LIBFGWAPP_OBJ=\
	$(TARGET_LIBOBJARM)/EmEvent.o\
	$(TARGET_LIBOBJARM)/EmEvent2.o\
	$(TARGET_LIBOBJARM)/EmEventApi.o\
	$(TARGET_LIBOBJARM)/EmMemory_read.o\
	$(TARGET_LIBOBJARM)/EmMemory_write.o\
	$(TARGET_LIBOBJARM)/EmUtil_Parse.o\
	$(TARGET_LIBOBJARM)/EmUtil_sprintMemoryAddress.o\
	$(TARGET_LIBOBJARM)/Em_receiveEvent.o\
	$(TARGET_LIBOBJARM)/EvtMemApi.o\
	$(TARGET_LIBOBJARM)/EvtMemCond.o\
	$(TARGET_LIBOBJARM)/EvtMemDebug.o\
	$(TARGET_LIBOBJARM)/FgwAtExit.o\
	$(TARGET_LIBOBJARM)/FgwCollection.o\
	$(TARGET_LIBOBJARM)/FgwError.o\
	$(TARGET_LIBOBJARM)/FgwGenlib.o\
	$(TARGET_LIBOBJARM)/FgwLog.o\
	$(TARGET_LIBOBJARM)/FgwLogExtension.o\
	$(TARGET_LIBOBJARM)/FgwLog_Em.o\
	$(TARGET_LIBOBJARM)/FgwLog_Gen.o\
	$(TARGET_LIBOBJARM)/FgwLog_MsgApi.o\
	$(TARGET_LIBOBJARM)/FgwMsgApi.o\
	$(TARGET_LIBOBJARM)/FgwMsgApi2.o\
	$(TARGET_LIBOBJARM)/FgwMsgDebug.o\
	$(TARGET_LIBOBJARM)/FgwMsgDelive.o\
	$(TARGET_LIBOBJARM)/FgwMsgMisc.o\
	$(TARGET_LIBOBJARM)/FgwMsgRoute.o\
	$(TARGET_LIBOBJARM)/FgwMsgRouteApi.o\
	$(TARGET_LIBOBJARM)/FgwMsgUnit.o\
	$(TARGET_LIBOBJARM)/FgwPerform.o\
	$(TARGET_LIBOBJARM)/FgwProfile.o\
	$(TARGET_LIBOBJARM)/FgwProfile_getUnitId.o\
	$(TARGET_LIBOBJARM)/FgwProfile_long.o\
	$(TARGET_LIBOBJARM)/FgwRuntimeVersion.o\
	$(TARGET_LIBOBJARM)/FgwShmem.o\
	$(TARGET_LIBOBJARM)/FgwString2.o\
	$(TARGET_LIBOBJARM)/FgwString_numeric.o\
	$(TARGET_LIBOBJARM)/FgwSyncObj.o\
	$(TARGET_LIBOBJARM)/FgwTimer.o\
	$(TARGET_LIBOBJARM)/Fins_receiveData.o\
	$(TARGET_LIBOBJARM)/byteorder.o\
	$(TARGET_LIBOBJARM)/vardata.o\
	$(TARGET_LIBOBJARM)/FgwMsgLog.o\
	$(TARGET_LIBOBJARM)/buildnumber.o\
	$(TARGET_LIBOBJARM)/FgwData.o\
	$(TARGET_LIBOBJARM)/FgwScmApi.o\
	$(TARGET_LIBOBJARM)/FgwLibClient.o\
	$(FRC)


LIB=\
	$(TARGET_LIBARM)/libFgwApp.so

DLLIBS=\
	$(TARGET_LIBARM)/libEmAccessShmem.so\
	$(TARGET_LIBARM)/libEmAccessNoEvent.so\
	$(TARGET_LIBARM)/libEmAccessWOESwap.so\
	$(TARGET_LIBARM)/libEmAccessShSwap.so\
	$(TARGET_LIBARM)/libEmAccessFRAM.so\
	$(TARGET_LIBARM)/libEmAccessFRAMSwap.so\
	$(TARGET_LIBARM)/libEmAccessFile.so\
	$(TARGET_LIBARM)/libEmAccessSRAM.so\
	$(TARGET_LIBARM)/libEmAccessFINS.so\
	$(TARGET_LIBARM)/libEmAccessCS1Inner.so\
	$(FRC)
#	$(TARGET_LIBARM)/libFgwScm.so\

all:release releaseDL

release: $(LIB)

releaseDL:$(DLLIBS)

clean: clobber

clobber:
	-rm -f $(LIB) $(DLLIBS)

$(TARGET_LIBARM)/libFgwApp.so: $(LIBFGWAPP_OBJ)
	$(CC_ARM) -shared -Wl,-soname,libFgwApp.so.2 -o $@ $(LIBFGWAPP_OBJ)

$(TARGET_LIBARM)/libEmAccessShmem.so: $(TARGET_LIBOBJARM)/EmAccessShmem.o
	$(CC_ARM) -shared -Wl,-soname,libEmAccessShmem.so.2 -o $@ $(TARGET_LIBOBJARM)/EmAccessShmem.o

$(TARGET_LIBARM)/libEmAccessShSwap.so:$(TARGET_LIBOBJARM)/EmAccessShSwap.o
	$(CC_ARM) -shared -Wl,-soname,libEmAccessShSwap.so.2 -o $@ $(TARGET_LIBOBJARM)/EmAccessShSwap.o

$(TARGET_LIBARM)/libEmAccessNoEvent.so:$(TARGET_LIBOBJARM)/EmAccessNoEvent.o
	$(CC_ARM) -shared -Wl,-soname,libEmAccessNoEvent.so.2 -o $@ $(TARGET_LIBOBJARM)/EmAccessNoEvent.o

$(TARGET_LIBARM)/libEmAccessWOESwap.so:$(TARGET_LIBOBJARM)/EmAccessWOESwap.o
	$(CC_ARM) -shared -Wl,-soname,libEmAccessWOESwap.so.2 -o $@ $(TARGET_LIBOBJARM)/EmAccessWOESwap.o

$(TARGET_LIBARM)/libEmAccessFRAM.so:$(TARGET_LIBOBJARM)/EmAccessFRAM.o $(TARGET_LIBOBJARM)/FramFileBackend.o
	$(CC_ARM) -shared -Wl,-soname,libEmAccessFRAM.so.2 -o $@ $(TARGET_LIBOBJARM)/EmAccessFRAM.o $(TARGET_LIBOBJARM)/FramFileBackend.o

$(TARGET_LIBARM)/libEmAccessFRAMSwap.so:$(TARGET_LIBOBJARM)/EmAccessFRAMSwap.o
	$(CC_ARM) -shared -Wl,-soname,libEmAccessFRAMSwap.so.2 -o $@ $(TARGET_LIBOBJARM)/EmAccessFRAMSwap.o

#---

$(TARGET_LIBARM)/libEmAccessFile.so:$(TARGET_LIBOBJARM)/EmAccessFile.o
	$(CC_ARM) -shared -Wl,-soname,libEmAccessFile.so.2 -o $@ $(TARGET_LIBOBJARM)/EmAccessFile.o

$(TARGET_LIBARM)/libEmAccessSRAM.so:$(TARGET_LIBOBJARM)/EmAccessSRAM.o
	$(CC_ARM) -shared -Wl,-soname,libEmAccessSRAM.so.2 -o $@ $(TARGET_LIBOBJARM)/EmAccessSRAM.o

$(TARGET_LIBARM)/libEmAccessCS1Inner.so:$(TARGET_LIBOBJARM)/EmAccessCS1Inner.o
	$(CC_ARM) -shared -Wl,-soname,libEmAccessCS1Inner.so.2 -o $@ $(TARGET_LIBOBJARM)/EmAccessCS1Inner.o

$(TARGET_LIBARM)/libEmAccessFINS.so:$(TARGET_LIBOBJARM)/EmAccessFINS.o
	$(CC_ARM) -shared -Wl,-soname,libEmAccessFINS.so.2 -o $@ $(TARGET_LIBOBJARM)/EmAccessFINS.o

$(TARGET_LIBARM)/libFgwScm.so:$(TARGET_LIBOBJARM)/LibMgrScm.o
	$(CC_ARM) -shared -Wl,-soname,libFgwScm.so.2 -o $@ $(TARGET_LIBOBJARM)/LibMgrScm.o

