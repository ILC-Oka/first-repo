// CPROCのデバッグプリント制御用

#ifndef	__CNS_COMMON_H__
#define	__CNS_COMMON_H__

	#define CCPROC_DEBUG_PRINQ     0  ///< CPROC共通デバッグ情報出力用
	#define CFINSCMD_ERROR_PRINT   0  ///< FINS系デバッグ情報情報出力用(エラー関連)
	#define CFINSCMD_DEBUG_DUMP    0  ///< FINS系デバッグ用報情報出力用(フローなど)
	#define CUSERCMD_DEBUG_PRINQ   0  ///< USERCMDデバッグ情報出力用

	static inline void noFunc1(...){}

	#if CCPROC_DEBUG_PRINQ
		#define CCPROC_DEBUG_PRINT		printf
		#define CCPROC_DUMP_PRINT		debug_dump
	#else
		#define CCPROC_DEBUG_PRINT		noFunc1
		#define CCPROC_DUMP_PRINT		noFunc1
	#endif


	#if CFINSCMD_ERROR_PRINT
		#define CFINSCMD_ERROR_TRACE	printf
		#define CFINSCMD_ERROR_DUMP		debug_dump
	#else
		#define CFINSCMD_ERROR_TRACE	noFunc1
		#define CFINSCMD_ERROR_DUMP		noFunc1
	#endif


	#if CFINSCMD_DEBUG_DUMP
		#define CFINSCMD_DEBUG_PRINT	printf
		#define CFINSCMD_DUMP_PRINT		debug_dump
	#else
		#define CFINSCMD_DEBUG_PRINT	noFunc1
		#define CFINSCMD_DUMP_PRINT		noFunc1
	#endif


	#if CUSERCMD_DEBUG_PRINQ
		#define CUSERCMD_DEBUG_PRINT	printf
		#define CUSERCMD_DUMP_PRINT		debug_dump
	#else
		#define CUSERCMD_DEBUG_PRINT	noFunc1
		#define CUSERCMD_DUMP_PRINT		noFunc1
	#endif

#endif	/*__CNS_COMMON_H__*/
