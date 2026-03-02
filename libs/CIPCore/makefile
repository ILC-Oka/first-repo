# ARMCC = /home/${USER}/processor-sdk-linux-image-am335x-evm/filesystem/x86_64-arago-linux/usr/bin/arm-linux-gnueabihf-gcc
ARMCC = $(CC)

##############################

ROOT		=	../CIPCore
TARGET_EXE	=	ARM/bin
TARGET_OBJ	=	ARM/obj
TARGET_LIB	=	ARM/lib

#FGWAPI		=	/home/${USER}/processor-sdk-linux-image-am335x-evm/filesystem/tisdk-rootfs-image-am335x-evm/usr/lib/FinsGW
FGWAPI		=	../FgwLinux/Release
# FGWLIBS		=	$(FGWAPI)/libFgwApp.so.2.8 
FGWLIBS		=	$(FGWAPI)/libARM/libFgwApp.so

#				$(FGWAPI)/libARM/libEmAccessShmem.so.2.8 \
#				$(FGWAPI)/libARM/libEmAccessFINS.so.2.8

CIPEXE		=	$(TARGET_EXE)/CIPCore
CIPLIB		=	$(TARGET_LIB)/libCIPcoreApiLib.so

CIPSEND		=	$(TARGET_EXE)/CIPsend
CIPLOG		=	$(TARGET_EXE)/CIPmsgLogView

##############################
#CFLAGS=-Wattributes -I/usr/include -ISRC/inc -I$(FGWAPI)/include -I$(FGWAPI)/include_link -pthread
#CFLAGS= -Wall -I/usr/include -ISRC/inc -I$(FGWAPI)/include -I$(FGWAPI)/include_link -pthread
#CFLAGS=-dDEBUG -Wno-attributes -I/usr/include -ISRC/inc -I$(FGWAPI)/include -I$(FGWAPI)/include_link -pthread
#CFLAGS= -g -Wno-attributes -Wswitch -I/opt/tifs/armv7ahf-neon-linux-gnueabi/usr/include -ISRC/inc -I$(FGWAPI)/include -I$(FGWAPI)/include_link -pthread
# CFLAGS= -Wall -g -D_LINUX -I/home/${USER}/processor-sdk-linux-image-am335x-evm/filesystem/tisdk-rootfs-image-am335x-evm/usr/include -I/home/${USER}/processor-sdk-linux-image-am335x-evm/filesystem/tisdk-rootfs-image-am335x-evm/commonlib_Include/Fgw -I/home/${USER}/processor-sdk-linux-image-am335x-evm/filesystem/tisdk-rootfs-image-am335x-evm/commonlib_Include -ISRC/inc -I$(FGWAPI)/include -I$(FGWAPI)/include_link -pthread
CFLAGS= -Wall -g3 -O0 -fpermissive -DNB_V1 -D_LINUX -I/opt/fsl-imx-xwayland/6.6-scarthgap/sysroots/cortexa7t2hf-neon-poky-linux-gnueabi/usr/include/c++/13.3.0 -I/opt/fsl-imx-xwayland/6.6-scarthgap/sysroots/cortexa7t2hf-neon-poky-linux-gnueabi/usr/include -ISRC/inc -I$(FGWAPI)/include -I$(FGWAPI)/include_link -pthread
CLIBFLAGS = -L$(ROOT)/$(TARGET_LIB) -lCIPcoreApiLib -L../nsv3api/Debug_TI
# LIBFLAGS_ARM= --sysroot=/home/${USER}/processor-sdk-linux-image-am335x-evm/filesystem/tisdk-rootfs-image-am335x-evm
# LDFLAGS_ARM=  --sysroot=/home/${USER}/processor-sdk-linux-image-am335x-evm/filesystem/tisdk-rootfs-image-am335x-evm $(FGWLIBS)  -ldl -lrt -lnsv3api
LIBFLAGS_ARM= --sysroot=/opt/fsl-imx-xwayland/6.6-scarthgap/sysroots/cortexa7t2hf-neon-poky-linux-gnueabi
LDFLAGS_ARM=  --sysroot=/opt/fsl-imx-xwayland/6.6-scarthgap/sysroots/cortexa7t2hf-neon-poky-linux-gnueabi $(FGWLIBS)  -ldl -lrt -lnsv3api

##############################

LIBOBJ=\
	$(TARGET_OBJ)/cipcore_apilib.o \
	$(TARGET_OBJ)/cipmsglog.o

LIBSRC=\
	SRC/lib/cipcore_apilib.c \
	SRC/lib/cipmsglog.c

OBJFILE= \
	$(TARGET_OBJ)/nv_obj.o \
	$(TARGET_OBJ)/um_clien.o \
	$(TARGET_OBJ)/pt_obj.o \
	$(TARGET_OBJ)/id_obj.o \
	$(TARGET_OBJ)/tn_obj.o \
	$(TARGET_OBJ)/cm_bridge.o \
	$(TARGET_OBJ)/cc_obj.o \
	$(TARGET_OBJ)/um_servr.o \
	$(TARGET_OBJ)/cm_orig.o \
	$(TARGET_OBJ)/bf_util.o \
	$(TARGET_OBJ)/ab_init.o \
	$(TARGET_OBJ)/cm_targt.o \
	$(TARGET_OBJ)/mr_routr.o \
	$(TARGET_OBJ)/cd_util.o \
	$(TARGET_OBJ)/ci_util.o \
	$(TARGET_OBJ)/sy_obj.o \
	$(TARGET_OBJ)/na_srv_task.o \
	$(TARGET_OBJ)/mg_util.o \
	$(TARGET_OBJ)/na_task.o \
	$(TARGET_OBJ)/na_inf.o \
	$(TARGET_OBJ)/cipcore_startup.o \
	$(TARGET_OBJ)/cipmsglog.o \
	$(TARGET_OBJ)/lq_util.o \
	$(TARGET_OBJ)/cb_util.o \
	$(TARGET_OBJ)/uc_util.o \
	$(TARGET_OBJ)/bu_bits.o \
	$(TARGET_OBJ)/en_encap.o \
	$(TARGET_OBJ)/ei_obj.o \
	$(TARGET_OBJ)/ev_util.o \
	$(TARGET_OBJ)/tp_obj.o \
	$(TARGET_OBJ)/el_obj.o \
	$(TARGET_OBJ)/en_cd.o \
	$(TARGET_OBJ)/en_sock.o \
	$(TARGET_OBJ)/gs_util.o \
	$(TARGET_OBJ)/gs_heap.o \
	$(TARGET_OBJ)/nsutility.o \
	$(TARGET_OBJ)/etherdrvif.o \
	$(TARGET_OBJ)/os_linux.o \
	$(TARGET_OBJ)/main.o

##############################################################

all:  $(CIPEXE)

clean:
	/bin/rm -f $(TARGET_OBJ)/*.o
	/bin/rm -f $(TARGET_EXE)/*

clobber: clean

##############################################################
$(CIPSEND) : SRC/CIPSend.c $(CIPLIB) 
	$(ARMCC) $(CFLAGS) $(CLIBFLAGS) SRC/CIPSend.c  $(LDFLAGS_ARM) -o $(CIPSEND)

$(CIPLOG) : SRC/CIPMsgLogAdmin.c $(CIPLIB) 
	$(ARMCC) $(CFLAGS) $(CLIBFLAGS) SRC/CIPMsgLogAdmin.c  $(LDFLAGS_ARM) -o $(CIPLOG)

##############################################################

$(CIPEXE) : $(OBJFILE) $(CIPLIB)
	$(ARMCC) $(CFLAGS) $(CLIBFLAGS) $(OBJFILE) $(LDFLAGS_ARM) -o $(CIPEXE)

$(CIPLIB) : $(LIBOBJ)
	$(ARMCC) $(CFLAGS) $(LIBOBJ) $(LIBFLAGS_ARM) -shared -o $(CIPLIB)

##############################################################

$(TARGET_OBJ)/cipcore_apilib.o : SRC/lib/cipcore_apilib.c
	$(ARMCC) $(CFLAGS) -fPIC -c $< -o $@

$(TARGET_OBJ)/cipmsglog.o : SRC/lib/cipmsglog.c
	$(ARMCC) $(CFLAGS) -fPIC -c $< -o $@

##############################################################
$(TARGET_OBJ)/nv_obj.o : SRC/core/nv_obj.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/um_clien.o : SRC/core/um_clien.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/pt_obj.o : SRC/core/pt_obj.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/id_obj.o : SRC/core/id_obj.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/tn_obj.o : SRC/core/tn_obj.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/cm_bridge.o : SRC/core/cm_bridge.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/cc_obj.o : SRC/core/cc_obj.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/um_servr.o : SRC/core/um_servr.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/cm_orig.o : SRC/core/cm_orig.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/bf_util.o : SRC/core/bf_util.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/ab_init.o : SRC/core/ab_init.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/cm_targt.o : SRC/core/cm_targt.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/mr_routr.o : SRC/core/mr_routr.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/cd_util.o : SRC/core/cd_util.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/ci_util.o : SRC/core/ci_util.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/sy_obj.o : SRC/core/sy_obj.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/na_srv_task.o : SRC/api/na_srv_task.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/mg_util.o : SRC/api/mg_util.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/na_task.o : SRC/api/na_task.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/na_inf.o : SRC/api/na_inf.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/cipcore_startup.o : SRC/api/cipcore_startup.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/lq_util.o : SRC/util/lq_util.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/cb_util.o : SRC/util/cb_util.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/uc_util.o : SRC/util/uc_util.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/bu_bits.o : SRC/util/bu_bits.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/en_encap.o : SRC/comdrv/ethernet/en_encap.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/ei_obj.o : SRC/comdrv/ethernet/ei_obj.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/ev_util.o : SRC/comdrv/ethernet/ev_util.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/tp_obj.o : SRC/comdrv/ethernet/tp_obj.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/el_obj.o : SRC/comdrv/ethernet/el_obj.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/en_cd.o : SRC/comdrv/ethernet/en_cd.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/en_sock.o : SRC/comdrv/ethernet/en_sock.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/gs_util.o : SRC/env/gs_util.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/gs_heap.o : SRC/env/gs_heap.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/main.o : SRC/main.c
	$(ARMCC) $(CFLAGS) -c $< -o $@

##############################################################

$(TARGET_OBJ)/nsutility.o : SRC/env/linux/nsutility.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/etherdrvif.o : SRC/env/linux/etherdrvif.c
	$(ARMCC) $(CFLAGS) -c $< -o $@
$(TARGET_OBJ)/os_linux.o : SRC/env/linux/os_linux.c
	$(ARMCC) $(CFLAGS) -c $< -o $@

