// ============================================================================
// @(h) IPSSLGraph.cpp		NS_Ver6.4	( 2005.03.08 S.Okui )

// ============================================================================
// @(s) 折れ線グラフグループ情報に関する関数群
//  

// ============================================================================

// ============================================================================

#ifdef _LINUX	//機能制限(植田)

#include "IPSSCommonInclude.h"
#include "CFfuncs.h"
#undef DM_COPY					/* windef.hで定義されている */
//#include <sg_codes.h>
//#include <srvcb.h>
//#include "unix\stat.h"
#include "sys/stat.h"
#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
/**
 * IPSSLGraphCmd \n
 * 折れ線グラフグループ情報に関する要求を送る \n
 * @param	void*				pHandle \n
 *									I : ハンドル \n
 * @param	short				message \n
 *									I : 要求 \n
 *									LGRAPH_COMMAND_INIT				: 折れ線グラフ情報初期化要求			\n
 *									LGRAPH_COMMAND_QUIT				: 折れ線グラフ情報終了要求				\n
 *									LGRAPH_COMMAND_SAVE				: 折れ線グラフ情報$L保存要求			\n
 *									LGRAPH_COMMAND_LOAD				: 折れ線グラフ情報$L読出要求			\n	
 *									LGRAPH_COMMAND_UPDATE			: 折れ線グラフ情報$L更新要求			\n	
 *									LGRAPH_COMMAND_CLEAR			: 折れ線グラフ情報$Lクリア要求			\n
 *									LGRAPH_COMMAND_GET_GROUPINFO	: 折れ線グラフグループ情報取得要求		\n
 *									LGRAPH_COMMAND_GET_LINEINFO		: 折れ線グラフ線情報取得要求			\n
 * @param	void*				 pParam \n
 *							I : 要求付加情報(PPANEL_LGRAPH_PARAMにキャストして使用) \n
 * @param	void*				 pResult \n
 *							O : 結果(PPANEL_LGRAPH_PARAMにキャストして使用) \n
 * @return	BOOL \n
 *				TRUE : 要求を処理した \n
 *				FALSE: 要求を処理できない \n
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 *
 */
BOOL IPSSLGraphCmd( void* pHandle, short message, PPANEL_LGRAPH_PARAM pParam, PPANEL_LGRAPH_PARAM pResult )
{
	PPANEL_USER_DLL		pPnlData;
	PPANEL_RUN_GLOBAL	pprgGlobal;
	
	if( !pHandle ){ return FALSE; }

	pPnlData = ( PPANEL_USER_DLL )pHandle;
#ifdef _LINUX
	pprgGlobal = pPnlData->getprgGlobal();
#else
	pprgGlobal = pPnlData->pprgGlobal;
#endif
	if( !pprgGlobal ){ return FALSE; }

#ifdef _LINUX
	return pprgGlobal->lgraphcmd( pHandle, message, pParam, pResult );
#else
	return pprgGlobal->procCmdLGraph( pHandle, message, pParam, pResult );
#endif
}


/**
 * IPSSGetUseSRAM \n
 * $Lに保持するデータ種別を取得する \n
 * @param	void*				pHandle \n
 *									I : ハンドル \n
 * @return	unsigned short \n
 *				SAVEDATATYPE_DATALOG	: データログ \n
 *				SAVEDATATYPE_LGRAPH		: 折れ線グラフデータ \n 
 * @note	[NSV640]折れ線グラフ改善 2005.03.08 新規作成 \n
 *
 */
unsigned short IPSSGetUseSRAM( void* pHandle )
{
	unsigned short	nSRAM;
	PPANEL_USER_DLL pudData			= NULL;
	PPANEL_RUN_GLOBAL pprgGlobal	= NULL;
	
	/* パラメータチェック */
	if( pHandle == NULL ){
		return 0 ;
	}
	pudData = (PPANEL_USER_DLL)pHandle;
#ifdef _LINUX
	pprgGlobal = pudData->getprgGlobal();
#else
	pprgGlobal = pudData->pprgGlobal;
#endif
	
#ifdef CPU_BIGEND
	memcpy( &nSRAM, &pprgGlobal->getprojectdata()->cOemPara[3672], sizeof(WORD) );
	IPSSChgEndian16( (short *)&nSRAM );
#else
	memcpy( &nSRAM, &pprgGlobal->pprjfileData->cOemPara[3672], sizeof(WORD) );
#endif

	return( nSRAM );
}

#endif 
