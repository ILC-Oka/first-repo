##############################################################
# (c) Copyright OMRON Corporation 1998,1999-2021
# All Rights Reserved
##############################################################
OBJ_NAME=LIB
ROOT=../../..
include ../../include.mak

RELEASE_INCLUDE=$(RELEASE_ROOT)/include
RELEASE_EXTENSION=$(RELEASE_ROOT)/extension

##############################################################
INCLUDES=\
	FgwScm.h\
	$(FRC)

##############################################################
releaseAll: releaseARM
#releaseAll: releaseX86 releaseSH4 releaseARM

#cleanAll:
#	make -f makeX86.mak clean
#	make -f makeSH4.mak clean
#	make -f makeARM.mak clean

cleanX86:
	make -f makeX86.mak clean

cleanSH4:
	make -f makeSH4.mak clean

cleanARM:
	make -f makeARM.mak clean

clean: cleanARM

clobber: clean

release_include:
	-cp $(INCLUDES) $(RELEASE_INCLUDE)

releaseX86: release_include
	make -f makeX86.mak

releaseSH4: release_include
	make -f makeSH4.mak

releaseARM: release_include
	make -f makeARM.mak

