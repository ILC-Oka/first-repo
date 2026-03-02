#ifndef		__DEBUG_P__
	#define		__DEBUG_P__


	#define		MVEN_DEBUG
	#define		MVEN_MSG_DUMP
	#define		RUT_DUMP

	#ifdef MVEN_DEBUG
		#define		DBGP(a)			printf a
		#define		DBG_CP			printf("CP:%s %d\n",__FILE__,__LINE__);
	#else
		#define		DBGP(a)
		#define		DBG_CP
	#endif

	#ifdef	MVEN_MSG_DUMP
		#define		DBGPRN(a)		printf a
	#else
		#define		DBGPRN(a)
	#endif

#endif

