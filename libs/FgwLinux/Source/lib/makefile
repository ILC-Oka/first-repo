# releaseAll:release releaseSH4 releaseARM
all: releaseARM

releaseARM:
	( cd Generic;		make releaseARM )
	( cd EvtMem;		make releaseARM )
	( cd MsgApi;		make releaseARM )
	( cd Scm;			make releaseARM )
	make -f libso.mk

		
clean:
	( cd EvtMem;		make clean )
	( cd Generic;		make clean )
	( cd MsgApi;		make clean )
	( cd Scm;			make clean )
	make -f libso.mk clean

clobber: clean
	make -f libso.mk clobber
	( /bin/rm -rf ../../Release/extension/Generic )
	( /bin/rm -rf ../../Release/extension/EvtMem )
	( /bin/rm -rf ../../Release/extension/MsgApi )

release_include:
	( cd Generic;		make release_include )
	( cd EvtMem;		make release_include )
	( cd MsgApi;		make release_include )
	( cd Scm;		make release_include )
