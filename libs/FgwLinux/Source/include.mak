# (c) Copyright OMRON Corporation 2003-2021
# All Rights Reserved

# release binaries
RELEASE_ROOT   = $(ROOT)/Release
RELEASE_BINX86 = $(RELEASE_ROOT)/binX86
RELEASE_BINSH4 = $(RELEASE_ROOT)/binSH4
RELEASE_BINARM = $(RELEASE_ROOT)/binARM

BIN_X86 = $(RELEASE_BINX86)
BIN_SH4 = $(RELEASE_BINSH4)
BIN_ARM = $(RELEASE_BINARM)

# intermediate object
OBJ_ROOT = $(ROOT)/Work
OBX_X86 = $(OBJ_ROOT)/X86
OBX_SH4 = $(OBJ_ROOT)/SH4
OBX_ARM = $(OBJ_ROOT)/ARM
OBJ_X86 = $(OBX_X86)/$(OBJ_NAME)
OBJ_SH4 = $(OBX_SH4)/$(OBJ_NAME)
OBJ_ARM = $(OBX_ARM)/$(OBJ_NAME)

## mkdir command for object/binary folder
MD_OBJ_X86 = \
	mkdir -p $(OBJ_ROOT) $(OBX_X86) $(OBJ_X86)
MD_BIN_X86 = \
	mkdir -p $(BIN_X86)

MD_OBJ_SH4 = \
	mkdir -p $(OBJ_ROOT) $(OBX_SH4) $(OBJ_SH4)
MD_BIN_SH4 = \
	mkdir -p $(BIN_SH4)

MD_OBJ_ARM = \
	mkdir -p $(OBJ_ROOT) $(OBX_ARM) $(OBJ_ARM)
MD_BIN_ARM = \
	mkdir -p $(BIN_ARM)

# Compiler Command Definitions
X86CC  = $(CC)
SH4CC  = sh4-linux-gcc
# ARMCC  = /opt/tifs8/usr/bin/arm-linux-gnueabihf-gcc
# ARMCXX = /opt/tifs8/usr/bin/arm-linux-gnueabihf-g++
ARMCC  = $(CC)
ARMCXX = $(CXX)

## alias of ***CC
CC_X86  = $(X86CC)
CC_SH4  = $(SH4CC)
CC_ARM  = $(ARMCC)
CXX_ARM = $(ARMCXX)

# Library Definitions
### link as static library
staticFGWX86 = -L$(RELEASE_ROOT)/libX86  -lFgwApp
staticFGWSH4 = -L$(RELEASE_ROOT)/libSH4  -lFgwApp
staticFGWARM = -L$(RELEASE_ROOT)/libARM  -lFgwApp
### link as shared library
LIBFGWX86 = $(RELEASE_ROOT)/libX86/libFgwApp.so.2.8
LIBFGWSH4 = $(RELEASE_ROOT)/libSH4/libFgwApp.so.2.8
#LIBFGWARM = $(RELEASE_ROOT)/libARM/libFgwApp.so.2.8
LIBFGWARM = $(RELEASE_ROOT)/libARM/libFgwApp.so

# Compliler/Linker Opttions
INC_FGW = -I$(RELEASE_ROOT)/include \
          -I$(RELEASE_ROOT)/include_link
CFLAGS_COMMON = $(INC_FGW) -pthread -Wall -Wextra -g3 -O0 -DNB_V1

INC_X86 = /usr/include
INC_SH4 = /usr/include
INC_ARM = /opt/tifsa/usr/include

CFLAGS_X86= -I$(INC_X86) $(CFLAGS_COMMON)
CXXFLAGS_X86 = -I$(INC_X86) $(CFLAGS_COMMON)
LDFLAGS_X86= $(staticFGWX86) -lrt -ldl

CFLAGS_SH4= -I$(INC_SH4) $(CFLAGS_COMMON) 
CXXFLAGS_SH4 = -I$(INC_SH4) $(CFLAGS_COMMON)
LDFLAGS_SH4= (staticFGWSH4) -lrt -ldl

CFLAGS_ARM   = -I. -I$(INC_ARM) $(CFLAGS_COMMON)
CXXFLAGS_ARM = -I$(INC_ARM) $(CFLAGS_COMMON)
#LDFLAGS_ARM  = $(LIBFGWARM) -lrt -ldl -pthread -g0
LDFLAGS_ARM  = $(LIBFGWARM) -lrt -ldl -pthread -lX11

