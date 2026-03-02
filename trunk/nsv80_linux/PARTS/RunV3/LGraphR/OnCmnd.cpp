// @(h) OnCmnd.cpp

/*
	データログ（トレンドグラフ）部品（RUN用）
*/
//#define _FUNCSTATIC

#include "partscommoninclude.h"
#define LGRAPH_RUN
#include "StructLGraph.h"
#include "LGraph.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif


///***** RefreshData *****///
#define REFRESH_TRIGGER_MODE	0x0001						///一括読出有り
#define REFRESH_HISTORY_MODE	REFRESH_TRIGGER_MODE << 1	///履歴保存有り

#ifdef _LINUX
static BOOL InitParts( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL QuitParts( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL SetDeviceDefault( void* pHandle, int wParam, void* lParam,	void* pResult);
static BOOL SetDeviceLocal( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL SetDeviceData(	void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL ReadParts(	void* pHandle, int wParam, void* lParam, void* pResult);
#endif //_LINUX
static short RefreshData( unsigned short nMode, void* pHandle, PPARTS_STRUCT_RUN pMem, PPARTS_STRUCT_OPTION_RUN pOption, PPANEL_SAVEGRAPH_GROUP_RUN pGroupInfo, short nCnt );

/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
#include "nsconst.h"
int WINAPI PNLStartMonitorControl(void *pHandle, int nMonFlag );
int WINAPI PNLStopMonitorControl(void *pHandle, int nMonFlag );

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	LIG_ChgDataType
//
// 機能		:	折れ線グラフ部品のデータ型の値からデータ型比較用の値に変換する/BOOL型をOK判定対応
//              折れ線グラフデータ(AddressStart)でのみ対応する。
//
// 返り値	:	変換後のデータ型の値 -1:変換対象が存在しない
//
int LIG_ChgDataType( int nDataFormate )
{
	switch( nDataFormate ){
		case 0: // short
		case 1: // word
		case 4:	// BCD2
		case 6:	// BCD1
		case 8:	// BCD2S
			return CHECK_BOOL_CHANNEL;	//BOOL/CHANNEL型
		case 2: // long
		case 3:	// ulong
		case 5:	// BCD2L
		case 7:	// BCD1L
		case 9:	// BCD2SL
		case 10:// REAL
			return CHECK_BOOL_DCHANNEL;//BOOL/DCHANNEL型
		default:
			return -1;
	}
}

/**
 * LIG_IPPINewParts/IPPINewParts \n
 * 部品情報格納領域確保処理 \n
 * @param	void*	pHandle \n
 *				I : 部品ハンドル \n
 * @return	NONE \n
 *
 */
#ifdef _LINUX
void* LIG_IPPINewParts(
#else
void* IPPINewParts(
#endif
	void* pHandle)
{
	PPARTS_STRUCT_RUN pMem;

	pMem = ( PPARTS_STRUCT_RUN )malloc( sizeof( PARTS_STRUCT_RUN ) );
	if( pMem == NULL ){ goto MEMORY_ERR; }
	memset( pMem, 0, sizeof( PARTS_STRUCT_RUN ) );

	return( ( LPVOID )pMem );

MEMORY_ERR:
	LGRAPH_MEM_FREE( pMem );	
	return( NULL );
}

/**
 * LIG_IPPIDeleteParts/IPPIDeleteParts \n
 * 部品情報解放処理 \n
 * @param	void*	pHaneld \n
 *				I : 部品ハンドル \n
 * @return	NONE \n
 * @note	[NSV640]折れ線グラフ改善編 拡張情報の解放処理追加 \n
 *
 */
#ifdef _LINUX
void LIG_IPPIDeleteParts(
#else
void IPPIDeleteParts(
#endif
	void* pHandle)	//(i)部品ハンドル
{
	int i;
	PPARTS_STRUCT_RUN pMem;

	pMem = ( PPARTS_STRUCT_RUN )IPSSGetMyData( pHandle );
	if( pMem ){
		for( i = 0; i < pMem->wLineCnt; i++ ){
			///線拡張情報解放
			LGRAPH_MEM_FREE( pMem->plgline[i].pLineOption );
			///ﾃﾞｰﾀ領域解放
			LGRAPH_MEM_FREE( pMem->plgline[i].pBuffer );		
		}
		if( pMem->pOption ){
			///ｸﾞﾙｰﾌﾟ情報解放
			LGRAPH_MEM_FREE( pMem->pOption->pGroupInfo );
			///履歴ﾃﾞｰﾀ解放
			LGRAPH_MEM_FREE( pMem->pOption->pHistory );
			///部品拡張情報解放
			LGRAPH_MEM_FREE( pMem->pOption );			
		}
		///線情報解放
		LGRAPH_MEM_FREE( pMem->plgline );
		///部品情報解放
		LGRAPH_MEM_FREE( pMem );		
	}
}

/**
 * InitParts \n
 * 折れ線グラフ部品の初期化を行う \n
 * @param	void*	pHandle \n
 *						I : 部品ハンドル \n
 * @param	int		wParam \n
 *						I : メッセージ \n
 * @param	void*	lParam \n
 *						I : メッセージ付加情報 \n
 * @param	void*	pResult \n
 *						O : 結果 \n
 * @return	BOOL \n
 *				常にTRUE \n
 */
static BOOL InitParts(
		void*	pHandle,
		int		wParam,
		void*	lParam,
		void*	pResult)
{
	int i;
	PPARTS_STRUCT_RUN			pMem;
	PPARTS_STRUCT_OPTION_RUN	pOption		= NULL;		///拡張情報
	PPANEL_SAVEGRAPH_GROUP_RUN*	ppGroupInfo	= NULL;		///ｸﾞﾙｰﾌﾟ情報
	PPANEL_SAVEGRAPH_GROUP_RUN	pGroupInfo	= NULL;		///ｸﾞﾙｰﾌﾟ情報
	PANEL_LGRAPH_PARAM			lGraphParam	= { 0 };	///ｸﾞﾙｰﾌﾟ情報取得要求
	PANEL_LGRAPH_PARAM			lGraphResult= { 0 };	///ｸﾞﾙｰﾌﾟ情報取得結果
	char**						ppData		= NULL;		///履歴ﾃﾞｰﾀのﾎﾟｲﾝﾀ

	pMem = (PPARTS_STRUCT_RUN)IPSSGetMyData( pHandle );

	IPSSCallUserDllFunc( pHandle, IPPI_DLL_INIT, pMem->szLibName, 0 );

	if( pMem->wFlickerIndex > 0 ){
		if( pMem->addressFlicker.nType <= TYPE_WORD ){		// 2000.2.12
			IPSSPartsStartFlicker( pHandle, pMem->wFlickerIndex ); 
		}
	}
	pMem->nChanged		= 0;
	pMem->nOverlap		= 0;
	pMem->nDisp			= 0;
	pMem->nBlink		= 0;
	pMem->nInitDisp		= 1;		// 00.10.23 K.Konomi 表示フラグ追加
	pMem->nValidGraph	= 0;		// 00.10.25 K.Konomi 有効フラグ追加
	pMem->nDispAll		= 1;		// 最初は全部表示 2000.11.28

	///一括読出を行わず,$Lに履歴がある場合は$Lから最新の履歴を取得する
	if( pMem->pOption && pMem->pOption->pGroupInfo ){
		pOption = ( PPARTS_STRUCT_OPTION_RUN )pMem->pOption;
		///要求
		memset( &lGraphParam,  0, sizeof( PANEL_LGRAPH_PARAM ) );
		lGraphParam.wGroup = pOption->nGroup - 1;
		///結果
		memset( &lGraphResult, 0, sizeof( PANEL_LGRAPH_PARAM ) );
		ppGroupInfo = ( PPANEL_SAVEGRAPH_GROUP_RUN* )&lGraphResult.pData;
		*ppGroupInfo = pOption->pGroupInfo;
		///ｸﾞﾙｰﾌﾟ情報取得
		if( IPSSLGraphCmd( pHandle, LGRAPH_COMMAND_GET_GROUPINFO, &lGraphParam, &lGraphResult ) ){
			pGroupInfo = ( PPANEL_SAVEGRAPH_GROUP_RUN )pOption->pGroupInfo;
			///履歴保存するｸﾞﾙｰﾌﾟ
			if( !pGroupInfo->nTrigger && pGroupInfo->lHistory && pGroupInfo->lPos != -1 ){				
				for( i = 0; i < pMem->wLineCnt; i++ ){
					///要求
					memset( &lGraphParam,  0, sizeof( PANEL_LGRAPH_PARAM ) );
					lGraphParam.wGroup	= pOption->nGroup - 1;
					lGraphParam.wLine	= i;
					lGraphParam.lIndex	= pGroupInfo->lPos;
					lGraphParam.nMode	= LGRAPH_MEM_DATA;
					///結果
					memset( &lGraphResult, 0, sizeof( PANEL_LGRAPH_PARAM ) );
					ppData = ( char** )&lGraphResult.pData;
					*ppData = ( char* )pMem->plgline[i].pBuffer;
					///最新履歴ﾃﾞｰﾀ取得
					if( !IPSSLGraphCmd( pHandle, LGRAPH_COMMAND_LOAD, &lGraphParam, &lGraphResult ) ){
						continue;
					}					
				}				
			}
		}
	}

	return TRUE;
}

/**
 * QuitParts \n
 * ユーザ定義の終了処理 \n
 * @param	void*	pHandle \n
 *				I : 部品ハンドル \n
 * @param	int		wParam \n
 *				I : メッセージ \n
 * @param	void*	lParam \n
 *				I : メッセージ付加情報 \n
 * @param	void*	pResult \n
 *				O : 結果 \n
 * @return	BOOL \n
 *				常にTRUE \n
 *
 */
static BOOL QuitParts( 
		void* pHandle,	//(i)部品ハンドル
		int wParam,		//(i)メッセージ番号
		void* lParam,	//(i)メッセージのパラメータ格納エリア
		void* pResult)	//(o)結果格納エリア
{
	PPARTS_STRUCT_RUN pMem;

	pMem = ( PPARTS_STRUCT_RUN )IPSSGetMyData( pHandle );
	IPSSCallUserDllFunc( pHandle, IPPI_DLL_QUIT, pMem->szLibName , 0 );
	return TRUE;
}

/**
 * LIG_IPPIOnCommand/IPPIOnCommand \n
 * 要求対応処理 \n
 * @param	void*	pHandle \n
 *				I : 部品ハンドル \n
 * @param	int		wParam \n
 *				I : メッセージ \n
 * @param	void*	lParam \n
 *				I : メッセージ付加情報 \n
 * @param	void*	pResult \n
 *				O : 結果 \n
 * @return	BOOL \n
 *				常にFALSE \n
 *
 */
#ifdef _LINUX
BOOL LIG_IPPIOnCommand(
#else
BOOL IPPIOnCommand(
#endif
		void*	pHandle,	//(i)部品ハンドル
		int		wParam,		//(i)メッセージ番号
		void*	lParam,		//(i)メッセージのパラメータ格納エリア
		void*	pResult)	//(o)結果格納エリア
{
	BOOL bFlag = 0;

	switch(wParam){
		case IPPI_COMMAND_GET_PARTS_INFO :									//部品情報取得要求
#ifdef _LINUX
			_stprintf(((PIPPI_PARTSINFO)pResult)->pszBitMap,(""));			//(o)DLLリソースに含まれるビットマップ名を返します。
			((PIPPI_PARTSINFO)pResult)->szVersion = MY_PARTS_VERSION;		//(o)部品バージョン
			_stprintf(((PIPPI_PARTSINFO)pResult)->szName,(""));				//(o)部品の説明
#else /* _OS9000 */
			_tcscpy(((PIPPI_PARTSINFO)pResult)->pszBitMap,_T(""));			//(o)DLLリソースに含まれるビットマップ名を返します。
																			//   (ビットマップは、32*32ドットのものとしてください)
			((PIPPI_PARTSINFO)pResult)->szVersion = MY_PARTS_VERSION;		//(o)部品バージョン
			_tcscpy(((PIPPI_PARTSINFO)pResult)->szName,_T(""));				//(o)部品の説明
#endif /* _OS9000 */
			break;

		case IPPI_COMMAND_GET_PARTS_NAME :									//部品識別名称取得要求
#ifdef _LINUX
			_stprintf((TCHAR*)pResult,("BLG"));
#else /* _OS9000 */
			_tcscpy((TCHAR*)pResult,_T("BLG"));
#endif /* _OS9000 */
			break;
		case IPPI_COMMAND_SET_DEVICE_DEFAULT:
			SetDeviceDefault( pHandle, wParam, lParam, pResult);
			break;
		case IPPI_COMMAND_SET_DEVICE_LOCAL:
			SetDeviceLocal( pHandle, wParam, lParam, pResult);
			break;
		case IPPI_COMMAND_SET_DEVICE_DATA:
			bFlag = SetDeviceData( pHandle, wParam, lParam, pResult);
			break;
		case IPPI_COMMAND_READ_PARTS:
			*((long*)pResult) = ReadParts( pHandle, wParam, lParam, pResult); 
			break;
		case IPPI_COMMAND_INIT_PARTS:
			InitParts(  pHandle, wParam, lParam, pResult); 
			break;
		case IPPI_COMMAND_QUIT_PARTS:
			QuitParts(  pHandle, wParam, lParam, pResult); 
			break;
	}

	return bFlag;
}

/**
 * ReadParts \n
 * 折れ線グラフ部品情報をファイルから読み出す \n
 * 折れ線グラフグループのグラフを表示する場合は,折れ線グループの情報を取得する \n
 * @param	void*	pHandle \n
 *						I : 部品ハンドル \n
 * @param	int		wParam \n
 *						I : メッセージ \n
 * @param	void*	lParam \n
 *						I : メッセージ付加情報 \n
 * @param	void*	pResult \n
 *						O : 結果 \n
 * @return	BOOL \n
 *				FALSE	: 成功 \n
 *				TRUE	: 失敗 \n
 * @todo 1. 2006.02.23 [APT05-092]ｵﾌﾟｼｮﾝﾌﾗｸﾞがONでも領域がNULLの場合があるため対策する
 */
static BOOL ReadParts( 
			void*	pHandle,
			int		wParam,
			void*	lParam,
			void*	pResult)
{
	int i;
	PPARTS_STRUCT_RUN			pMem			= NULL;		///部品情報
	PPARTS_STRUCT_OPTION_RUN	pOption			= NULL;		///部品拡張情報
	PPARTS_LGLINE_RUN*			ppLine			= NULL;		///線情報
	PPARTS_LGLINE_OPTION_RUN*	ppLineOption	= NULL;		///線拡張情報
	PPANEL_SAVEGRAPH_GROUP_RUN*	ppGroupInfo		= NULL;		///ｸﾞﾙｰﾌﾟ情報	
	PARTS_LGLINE_RUN			lglineWK		= { 0 };	///線情報(ﾜｰｸ)
	PARTS_LGLINE_OPTION_RUN		lglineoptionWK	= { 0 };	///線拡張情報(ﾜｰｸ) 
	PANEL_LGRAPH_PARAM			lGraphParam		= { 0 };	///ｸﾞﾙｰﾌﾟ情報取得要求
	PANEL_LGRAPH_PARAM			lGraphResult	= { 0 };	///ｸﾞﾙｰﾌﾟ情報取得結果
	BOOL						bResult			= FALSE;	///ｸﾞﾙｰﾌﾟ情報要求結果
#ifdef	NB_V1
	WORD 						wVersion = 0;
#endif

	pMem = ( PPARTS_STRUCT_RUN )IPSSGetMyData( pHandle );

	///***** PARTS_STRUCT read start -->>
#ifdef SH_4
	if( get_PANEL_LGRAPH( pMem, ( FILE* )lParam ) != 1 ){ goto READ_ERR; }
#else	/* SH_4 */
	if( IPSSfread( pMem, sizeof( PARTS_STRUCT ), 1, ( FILE* )lParam ) != 1 ){ goto READ_ERR; }
#endif	/* SH_4 */
#ifdef CPU_BIGEND
	chg_PANEL_LGRAPH( ( void* )pMem );
#endif /* CPU_BIGEND */
	///***** PARTS_STRUCT read end <<--

	if( pMem->szLibName[0] ){	// 拡張ＤＬＬが設定されている
		// いくらメモリがいるのかを問い合わせる
		// alloc してread
		if( pMem->dwUserDataSize > 0 ){
			pMem->pvUserData = malloc( pMem->dwUserDataSize );
			if( pMem->pvUserData == NULL ){ goto READ_ERR; }
			if( IPSSfread( pMem->pvUserData, pMem->dwUserDataSize, 1, ( FILE* )lParam ) != 1 ){ goto READ_ERR; }
		}
	} else {
		pMem->dwUserDataSize = 0;
	}

	///***** PARTS_STRUCT_OPTION read start -->>
	/// todo 1. ﾊﾞｰｼﾞｮﾝが640以降のみ対応する
#ifdef	NB_V1
	wVersion = IPSSGetVersionInfo( pHandle );
#else
	WORD wVersion = IPSSGetVersionInfo( pHandle );
#endif
	if( wVersion>=0x640 && pMem->nOption ){
		pMem->pOption = ( PPARTS_STRUCT_OPTION_RUN )calloc( 1, sizeof( PARTS_STRUCT_OPTION_RUN ) );
		if( !pMem->pOption ){ goto READ_ERR; }
#ifdef SH_4
		if( get_PANEL_LGRAPH_OPTION( pMem->pOption, ( FILE* )lParam ) != 1 ){ goto READ_ERR; }
#else	/* SH_4 */		
		if( IPSSfread( pMem->pOption, sizeof( PARTS_STRUCT_OPTION ), 1, ( FILE* )lParam ) != 1 ){ goto READ_ERR; }
#endif	/* SH_4 */
#ifdef CPU_BIGEND
		chg_PANEL_LGRAPH_OPTION( ( void* )pMem->pOption );
#endif /* CPU_BIGEND */
	} else {
		pMem->nOption = 0;
		pMem->pOption = NULL;
	}
	///***** PARTS_STRUCT_OPTION read end <<--

	///折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟのｸﾞﾗﾌを表示する場合
	if( pMem->pOption && pMem->pOption->nGroup ){
		pOption = ( PPARTS_STRUCT_OPTION_RUN )pMem->pOption;
		
		///折れ線ｸﾞﾗﾌ部品が保持する線情報,線拡張情報は不要(ﾌｧｲﾙ読み飛ばし)
		for( i = 0; i < pMem->wLineCnt; i++ ){

			///***** PARTS_LGLINE read start -->>
#ifdef SH_4
			if( get_PARTS_LGLINE( &lglineWK, ( FILE* )lParam ) != 1 ){ goto READ_ERR; }
#else	/* SH_4 */
			if( IPSSfread( &lglineWK, sizeof( PARTS_LGLINE ), 1, ( FILE* )lParam ) != 1 ){ goto READ_ERR; }
#endif	/* SH_4 */
#ifdef CPU_BIGEND
			chg_PARTS_LGLINE( &lglineWK );
#endif /* CPU_BIGEND */
			///***** PARTS_LGLINE read end <<--

			///***** PARTS_LGLINE_OPTION read start -->>
			if( pMem->nOption && lglineWK.nLineOption ){
#ifdef SH_4
				if( get_PARTS_LGLINE_OPTION( &lglineoptionWK, ( FILE* )lParam ) != 1 ){ goto READ_ERR; }
#else	/* SH_4 */
				if( IPSSfread( &lglineWK, sizeof( PARTS_LGLINE_OPTION ), 1, ( FILE* )lParam ) != 1 ){ goto READ_ERR; }
#endif	/* SH_4 */
			}
			///***** PARTS_LGLINE_OPTION read end <<--
		}

		///折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟのｸﾞﾙｰﾌﾟ情報確保&取得
		pOption->pGroupInfo = ( PPANEL_SAVEGRAPH_GROUP_RUN )calloc( 1, sizeof( PANEL_SAVEGRAPH_GROUP_RUN ) );
		if( !pOption->pGroupInfo ){ goto READ_ERR; }

		///要求
		memset( &lGraphParam,  0, sizeof( PANEL_LGRAPH_PARAM ) );
		lGraphParam.wGroup = pOption->nGroup - 1;
		///結果
		memset( &lGraphResult, 0, sizeof( PANEL_LGRAPH_PARAM ) );
		ppGroupInfo = ( PPANEL_SAVEGRAPH_GROUP_RUN* )&lGraphResult.pData;
		*ppGroupInfo = pOption->pGroupInfo;

		///ｸﾞﾙｰﾌﾟ情報取得
		if( IPSSLGraphCmd( pHandle, LGRAPH_COMMAND_GET_GROUPINFO, &lGraphParam, &lGraphResult ) ){
			///ｸﾞﾙｰﾌﾟ情報を部品の情報とする
			pMem->wLineCnt	= pOption->pGroupInfo->wLineCnt;
			pMem->wMonitor	= pOption->pGroupInfo->wMonitor;
			pMem->wNumType	= pOption->pGroupInfo->wNumType;
			pMem->nDrawOver = pOption->pGroupInfo->nDrawOver;

			if( pMem->wLineCnt ){
				///折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟの線情報確保&取得
				pMem->plgline = ( PPARTS_LGLINE_RUN )calloc( pOption->pGroupInfo->wLineCnt, sizeof( PARTS_LGLINE_RUN ) );
				if( !pMem->plgline ){ goto READ_ERR; }
				
				for( i = 0; i < pMem->wLineCnt; i++ ){
					///拡張情報格納領域確保
					pMem->plgline[i].pLineOption = ( PPARTS_LGLINE_OPTION_RUN )calloc( 1, sizeof( PARTS_LGLINE_OPTION_RUN ) );
					if( !pMem->plgline[i].pLineOption ){ goto READ_ERR; }
						
					///要求
					memset( &lGraphParam,  0, sizeof( PANEL_LGRAPH_PARAM ) );
					lGraphParam.wGroup = pOption->nGroup - 1;
					lGraphParam.wLine = i;
					ppLine = ( PPARTS_LGLINE_RUN* )&lGraphParam.pData;
					*ppLine = &pMem->plgline[i];
					///結果
					memset( &lGraphResult, 0, sizeof( PANEL_LGRAPH_PARAM ) );
					ppLineOption = ( PPARTS_LGLINE_OPTION_RUN* )&lGraphResult.pData;
					*ppLineOption = pMem->plgline[i].pLineOption;

					///線情報取得
					bResult = IPSSLGraphCmd( pHandle, LGRAPH_COMMAND_GET_LINEINFO, &lGraphParam, &lGraphResult );
					if( !bResult ){ goto READ_ERR; }

					pMem->plgline[i].pLineOption = *ppLineOption;
					pMem->plgline[i].nLineOption = 1;
				}
			}
		///ｸﾞﾙｰﾌﾟがない場合は,線を表示しない
		}else{
			pMem->wLineCnt = 0;
		}
	///折れ線ｸﾞﾗﾌ部品で登録したｸﾞﾗﾌを表示する場合
	}else{
		if( pMem->wLineCnt ){
			///折れ線ｸﾞﾗﾌｸﾞﾙｰﾌﾟの線情報確保&取得			
			pMem->plgline = ( PPARTS_LGLINE_RUN )calloc( pMem->wLineCnt, sizeof( PARTS_LGLINE_RUN ) );
			if( !pMem->plgline ){ goto READ_ERR; }

			for( i = 0; i < pMem->wLineCnt; i++ ){

				///***** PARTS_LGLINE read start -->>
#ifdef SH_4
				if( get_PARTS_LGLINE( &pMem->plgline[i], ( FILE* )lParam ) != 1 ){ goto READ_ERR; }
#else
				if( IPSSfread( &pMem->plgline[i], sizeof( PARTS_LGLINE ), 1, ( FILE* )lParam ) != 1 ){ goto READ_ERR; }
#endif
#ifdef CPU_BIGEND
				chg_PARTS_LGLINE( ( void* )&pMem->plgline[i] );
#endif
				///***** PARTS_LGLINE read end <<--

				///***** PARTS_LGLINE_OPTION read start -->>
				if( pMem->nOption && pMem->plgline[i].nLineOption ){
					pMem->plgline[i].pLineOption = ( PPARTS_LGLINE_OPTION_RUN )calloc( 1, sizeof( PARTS_LGLINE_OPTION_RUN ) );
					if( !pMem->plgline[i].pLineOption ){ goto READ_ERR; }
#ifdef SH_4
					if( get_PARTS_LGLINE_OPTION( pMem->plgline[i].pLineOption, ( FILE* )lParam ) != 1 ){ goto READ_ERR; }
#else	/* SH_4 */
					if( IPSSfread( pMem->plgline[i].pLineOption, sizeof( PARTS_LGLINE_OPTION ), 1, ( FILE* )lParam ) != 1 ){ goto READ_ERR; }
#endif	/* SH_4 */					
#ifdef CPU_BIGEND
					chg_PARTS_LGLINE_OPTION( ( void* )pMem->plgline[i].pLineOption );
#endif				
				}
				///***** PARTS_LGLINE_OPTION read end <<--
			}
		}
	}

	//線情報
	long	lBufferSize;
	short	nBufferNum;
	if( LGRAPH_NUMTYPE_1WORD( pMem->wNumType ) ){	///1ﾜｰﾄﾞ
		lBufferSize = sizeof( WORD )  * pMem->wMonitor;
	}else{											///2ﾜｰﾄﾞ
		lBufferSize = sizeof( DWORD ) * pMem->wMonitor;
	}	

	///一括読出を行う場合は前回ﾓﾆﾀ値との比較を行わないので,ﾃﾞｰﾀ格納用のﾊﾞｯﾌｧは1つのみ用意する
	///履歴保存を行う場合は履歴表示用のﾊﾞｯﾌｧを用意する
	nBufferNum = 2;
	if( pMem->pOption && pMem->pOption->pGroupInfo ){
		if( pMem->pOption->pGroupInfo->nTrigger ){
			nBufferNum = 1;
		}
		if( pMem->pOption->pGroupInfo->lHistory ){
			pMem->pOption->pHistory = calloc( 1, lBufferSize );
			if( !pMem->pOption->pHistory ){ goto READ_ERR; }
		}
	}

	if( pMem->wLineCnt ){
		for( i = 0; i < pMem->wLineCnt; i++ ){
			pMem->nLocalAddress = 0;

			pMem->plgline[i].pBuffer = calloc( nBufferNum, lBufferSize );
			if( !pMem->plgline[i].pBuffer ){ goto READ_ERR; }
			pMem->plgline[i].lBufferSize = lBufferSize;

			if( IPSSIsLocalDevice( pHandle, &pMem->plgline[i].addressStart ) ){
				pMem->nLocalAddress = 1;
				if( lBufferSize / pMem->wMonitor == 4 && pMem->plgline[i].addressStart.nType == TYPE_LOCAL ){	// local long typeにする
					pMem->plgline[i].addressStart.nType = TYPE_LOCALL;
				}
			}
		}

		pMem->wMonCnt = 0;
		pMem->wPos = 0;
		if( !pMem->nRefreshCnt && pMem->addrVisible.nType < TYPE_LOCAL ){
			pMem->wMonCnt = pMem->addrVisible.data.wData;		// 表示点数が直接指定の時
		}
	}

	pMem->wPosOrg = pMem->wPos;

	return FALSE;

READ_ERR:	///ｴﾗｰ発生
	
	///本関数で確保した領域を解放する
	if( pMem->pOption ){
		LGRAPH_MEM_FREE( pMem->pOption->pGroupInfo );
		LGRAPH_MEM_FREE( pMem->pOption->pHistory );
		LGRAPH_MEM_FREE( pMem->pOption );
	}
	
	if( pMem->plgline ){
		for( i = 0; i < pMem->wLineCnt; i++ ){
			LGRAPH_MEM_FREE( pMem->plgline[i].pBuffer );
			LGRAPH_MEM_FREE( pMem->plgline[i].pLineOption );			
		}
		LGRAPH_MEM_FREE( pMem->plgline );
	}

	return TRUE;
}

/**
 * SetDeviceDefault \n
 * アドレス初期化処理 \n
 * @param	void*	pHandle \n
 *						I : 部品ハンドル \n
 * @param	int		wParam \n
 *						I : メッセージ \n
 * @param	void*	lParam \n
 *						I : メッセージ付加情報 \n
 * @param	void*	pResult \n
 *						O : 結果 \n
 * @return	BOOL \n
 *				常にFALSE \n
 * @note	1.[NSV640]折れ線グラフ改善 \n
 *			  拡張情報,グループ情報のアドレス初期化を追加 \n
 *			  一括読出を行う場合はグラフのアドレスを初期化しない \n
 *
 */
static BOOL SetDeviceDefault( 
			void*	pHandle,
			int		wParam,
			void*	lParam,
			void*	pResult)
{
	int i,iLen;
	PPARTS_STRUCT_RUN			pMem		= NULL;		///部品情報
	PPARTS_STRUCT_OPTION_RUN	pOption		= NULL;		///部品拡張情報
	PPANEL_SAVEGRAPH_GROUP_RUN*	ppGroupInfo	= NULL;		///ｸﾞﾙｰﾌﾟ情報
	PANEL_LGRAPH_PARAM			lGraphParam	= { 0 };	///ｸﾞﾙｰﾌﾟ情報取得要求
	PANEL_LGRAPH_PARAM			lGraphResult= { 0 };	///ｸﾞﾙｰﾌﾟ情報取得結果

	pMem = ( PPARTS_STRUCT_RUN )IPSSGetMyData( pHandle );
	if( pMem->nRefresh ){
		IPSSDeviceAdrCopy2NumDefault( pHandle, &pMem->numrRefresh, &pMem->addressRefresh );
	}
	if( pMem->nRefreshCnt ){
		IPSSDeviceAdrCopy2NumDefault( pHandle, &pMem->numrRefreshCnt, &pMem->addressRefreshCnt );
	}
	IPSSDeviceAdrCopy2NumDefault( pHandle, &pMem->numrVisible, &pMem->addrVisible );
	IPSSDeviceAdrCopy2NumDefault( pHandle, &pMem->numrBackCol, &pMem->addressBackCol );
	IPSSDeviceAdrCopy2NumDefault( pHandle, &pMem->numrFlicker, &pMem->addressFlicker );
	IPSSDeviceAdrCopy2NumDefault( pHandle, &pMem->numrCtrlInput, &pMem->addressCtrlInput );
	IPSSDeviceAdrCopy2NumDefault( pHandle, &pMem->numrCtrlDisp, &pMem->addressCtrlDisp );
	IPSSDeviceAdrCopy2NumDefault( pHandle, &pMem->numrCtrlValid, &pMem->addressCtrlValid );
	IPSSDeviceAdrCopy2NumDefault( pHandle, &pMem->numrOutline, &pMem->addressOutline );

	///初期化するｱﾄﾞﾚｽ数
	iLen = pMem->wMonCnt;

	///拡張情報
	if( pMem->pOption ){
		pOption = ( PPARTS_STRUCT_OPTION_RUN )pMem->pOption;

		///表示開始位置間接指定ｱﾄﾞﾚｽ		
		IPSSDeviceAdrCopy2NumDefault( pHandle, &pOption->numrTopPosition, &pOption->addrTopPosition );
		///横方向目盛り線表示ｱﾄﾞﾚｽ
		IPSSDeviceAdrCopy2NumDefault( pHandle, &pOption->numrGrabIndirectX, &pOption->addrGrabIndirectX );
		///縦方向目盛り線表示ｱﾄﾞﾚｽ
		IPSSDeviceAdrCopy2NumDefault( pHandle, &pOption->numrGrabIndirectY, &pOption->addrGrabIndirectY );

		///ｸﾞﾙｰﾌﾟのｸﾞﾗﾌ表示の場合
		if( pOption->pGroupInfo ){
			///要求
			memset( &lGraphParam,  0, sizeof( PANEL_LGRAPH_PARAM ) );
			lGraphParam.wGroup = pMem->pOption->nGroup - 1;
			///結果
			memset( &lGraphResult, 0, sizeof( PANEL_LGRAPH_PARAM ) );
			ppGroupInfo = ( PPANEL_SAVEGRAPH_GROUP_RUN* )&lGraphResult.pData;
			*ppGroupInfo = pOption->pGroupInfo;

			///ｸﾞﾙｰﾌﾟ情報取得
			if( IPSSLGraphCmd( pHandle, LGRAPH_COMMAND_GET_GROUPINFO, &lGraphParam, &lGraphResult ) ){
				///一括読出ﾄﾘｶﾞｱﾄﾞﾚｽ
				if( pOption->pGroupInfo->nTrigger ){
					IPSSDeviceAdrCopy2NumDefault( pHandle, &pOption->numrTrigger, &pOption->pGroupInfo->addrTrigger );
				}
				///履歴ｸﾘｱﾄﾘｶﾞｱﾄﾞﾚｽ
				if( pOption->pGroupInfo->nClear ){
					IPSSDeviceAdrCopy2NumDefault( pHandle, &pOption->numrClearHistory, &pOption->pGroupInfo->addrClearHistory );
				}

				///一括読出を行う場合,ｸﾞﾗﾌのｱﾄﾞﾚｽを初期化しない
				if( pOption->pGroupInfo->nTrigger ){
					iLen = 0;
				///一括読出を行わないで履歴保存する場合,ﾓﾆﾀ点数分のｱﾄﾞﾚｽを初期化する
				}else if( pOption->pGroupInfo->lHistory ){
					iLen = pMem->wMonitor;
				}
			}
		}
	}
	
	for( i = 0; i < pMem->wLineCnt; i++ ){
		if( iLen > 0 ){	// グラフ表示点数分のモニタ登録を行う
			IPSSDeviceAdrCopy2NumDefaultEx( pHandle, &pMem->plgline[i].numrStart, &pMem->plgline[i].addressStart, iLen );
		}
		// 00.10.20 K.Konomi 32bitの間接Max,Minの時Local long typeに補正する(BldのバグだがRunで設定)
		if( LGRAPH_NUMTYPE_2WORD( pMem->wNumType ) ){
			if( pMem->plgline[i].addressMin.nType == TYPE_LOCAL ){
				pMem->plgline[i].addressMin.nType =	TYPE_LOCALL;		// Local longにする
			}
			if( pMem->plgline[i].addressMax.nType == TYPE_LOCAL ){
				pMem->plgline[i].addressMax.nType = TYPE_LOCALL;		// Local longにする
			}
		}
		IPSSDeviceAdrCopy2NumDefault( pHandle, &pMem->plgline[i].numrMin, &pMem->plgline[i].addressMin );
		IPSSDeviceAdrCopy2NumDefault( pHandle, &pMem->plgline[i].numrMax, &pMem->plgline[i].addressMax );

		///線拡張情報
		if( pMem->plgline[i].pLineOption ){
			///履歴ｸﾞﾗﾌ表示ｱﾄﾞﾚｽ
			IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->plgline[i].pLineOption->numrIndirectOverlap, &pMem->plgline[i].pLineOption->addrIndirectOverlap );
			///ｸﾞﾗﾌ表示ｱﾄﾞﾚｽ
			IPSSDeviceAdrCopy2NumDefault(pHandle, &pMem->plgline[i].pLineOption->numrIndirectDisp, &pMem->plgline[i].pLineOption->addrIndirectDisp );
		}
	}

	return 0;
}

/**
 * SetDeviceLocal \n
 * アドレス初期化処理 \n
 * @param	void*	pHandle \n
 *						I : 部品ハンドル \n
 * @param	int		wParam \n
 *						I : メッセージ \n
 * @param	void*	lParam \n
 *						I : メッセージ付加情報 \n
 * @param	void*	pResult \n
 *						O : 結果 \n
 * @return	BOOL \n
 *				常にFALSE \n
 * @note	1.[NSV640]折れ線グラフ改善 \n
 *			  拡張情報,グループ情報のアドレス初期化を追加 \n
 *			  一括読出を行う場合はグラフのアドレスを初期化しない \n
 *
 */
static BOOL SetDeviceLocal( 
			void*	pHandle,	//(i)部品ハンドル
			int		wParam,		//(i)メッセージ番号
			void*	lParam,		//(i)メッセージのパラメータ格納エリア
			void*	pResult)	//(o)結果格納エリア
{
	int i,j,iLen,iOffset;
	short						nTrigger	= 0;		///一括読出有無
	PPARTS_STRUCT_RUN			pMem		= NULL;		///部品情報
	PPARTS_STRUCT_OPTION_RUN	pOption		= NULL;		///部品拡張情報
	PPANEL_SAVEGRAPH_GROUP_RUN*	ppGroupInfo	= NULL;		///ｸﾞﾙｰﾌﾟ情報
	PANEL_LGRAPH_PARAM			lGraphParam	= { 0 };	///ｸﾞﾙｰﾌﾟ情報取得要求
	PANEL_LGRAPH_PARAM			lGraphResult= { 0 };	///ｸﾞﾙｰﾌﾟ情報取得結果

	pMem = ( PPARTS_STRUCT_RUN )IPSSGetMyData( pHandle );
	//  表示更新ビット
	if( pMem->nRefresh ){
		IPSSDeviceAdr2Local( pHandle, &pMem->numrRefresh,&pMem->addressRefresh, CHECK_BOOL );
	}
	//  表示更新点数
	if( pMem->nRefreshCnt ){
		IPSSDeviceAdr2Local( pHandle, &pMem->numrRefreshCnt,&pMem->addressRefreshCnt, CHECK_CHANNEL );
	}
	IPSSDeviceAdr2Local( pHandle, &pMem->numrVisible, &pMem->addrVisible, CHECK_CHANNEL );
	IPSSDeviceAdr2Local( pHandle, &pMem->numrBackCol, &pMem->addressBackCol, CHECK_CHANNEL );
	IPSSDeviceAdr2Local( pHandle, &pMem->numrFlicker, &pMem->addressFlicker, CHECK_BOOL );
	IPSSDeviceAdr2Local( pHandle, &pMem->numrCtrlInput, &pMem->addressCtrlInput, CHECK_BOOL );
	IPSSDeviceAdr2Local( pHandle, &pMem->numrCtrlDisp, &pMem->addressCtrlDisp, CHECK_BOOL );
	IPSSDeviceAdr2Local( pHandle, &pMem->numrCtrlValid, &pMem->addressCtrlValid, CHECK_BOOL );
	IPSSDeviceAdr2Local( pHandle, &pMem->numrOutline, &pMem->addressOutline, CHECK_BOOL );

	///初期化するｱﾄﾞﾚｽ数
	iLen = pMem->wMonCnt;
	///初期化開始ｱﾄﾞﾚｽ(先頭ｱﾄﾞﾚｽからのｵﾌｾｯﾄ)
	iOffset = pMem->wPos;

	///拡張情報
	if( pMem->pOption ){
		pOption = ( PPARTS_STRUCT_OPTION_RUN )pMem->pOption;

		///表示開始位置間接指定ｱﾄﾞﾚｽ
		IPSSDeviceAdr2Local( pHandle, &pOption->numrTopPosition, &pOption->addrTopPosition, CHECK_CHANNEL );
		///横方向目盛り線表示ｱﾄﾞﾚｽ
		IPSSDeviceAdr2Local( pHandle, &pOption->numrGrabIndirectX, &pOption->addrGrabIndirectX, CHECK_BOOL );
		///縦方向目盛り線表示ｱﾄﾞﾚｽ
		IPSSDeviceAdr2Local( pHandle, &pOption->numrGrabIndirectY, &pOption->addrGrabIndirectY, CHECK_BOOL );

		///ｸﾞﾙｰﾌﾟ情報
		if( pOption->pGroupInfo ){
			///要求
			memset( &lGraphParam,  0, sizeof( PANEL_LGRAPH_PARAM ) );
			lGraphParam.wGroup = pMem->pOption->nGroup - 1;
			///結果
			memset( &lGraphResult, 0, sizeof( PANEL_LGRAPH_PARAM ) );
			ppGroupInfo = ( PPANEL_SAVEGRAPH_GROUP_RUN* )&lGraphResult.pData;
			*ppGroupInfo = pOption->pGroupInfo;

			///ｸﾞﾙｰﾌﾟ情報取得
			if( IPSSLGraphCmd( pHandle, LGRAPH_COMMAND_GET_GROUPINFO, &lGraphParam, &lGraphResult ) ){
				///一括読出ﾄﾘｶﾞｱﾄﾞﾚｽ
				if( pOption->pGroupInfo->nTrigger ){
					nTrigger = 1;
					IPSSDeviceAdr2Local( pHandle, &pOption->numrTrigger, &pOption->pGroupInfo->addrTrigger, CHECK_BOOL );
				}
				///履歴ｸﾘｱﾄﾘｶﾞｱﾄﾞﾚｽ
				if( pOption->pGroupInfo->nClear ){
					IPSSDeviceAdr2Local( pHandle, &pOption->numrClearHistory, &pOption->pGroupInfo->addrClearHistory, CHECK_BOOL );
				}

				///一括読出を行う場合,ｸﾞﾗﾌのｱﾄﾞﾚｽを初期化しない
				if( pOption->pGroupInfo->nTrigger ){
					iLen = 0;
				///一括読出を行わないで履歴保存する場合,ﾓﾆﾀ点数分のｱﾄﾞﾚｽを初期化する
				}else if( pOption->pGroupInfo->lHistory ){
					iLen = pMem->wMonitor;
					iOffset = 0;
				}
			}
		}
	}

	for( i = 0; i < pMem->wLineCnt; i++ ){
		for( j = 0; j < iLen; j++ ){	// グラフ表示点数分のモニタ登録を行う
			if( j == 0 ){
				IPSSDeviceAdr2LocalEx( pHandle, &pMem->plgline[i].numrStart, &pMem->plgline[i].addressStart, iOffset, LIG_ChgDataType( pMem->wNumType ) );
			}else{
				IPSSDeviceAdr2LocalEx( pHandle, NULL,&pMem->plgline[i].addressStart, iOffset + j, LIG_ChgDataType( pMem->wNumType ) );
			}
		}
		IPSSDeviceAdr2Local( pHandle, &pMem->plgline[i].numrMin, &pMem->plgline[i].addressMin, LIG_ChgDataType( pMem->wNumType ) );
		IPSSDeviceAdr2Local( pHandle, &pMem->plgline[i].numrMax, &pMem->plgline[i].addressMax, LIG_ChgDataType( pMem->wNumType ) );

		///線拡張情報
		if( pMem->plgline[i].pLineOption ){
			///履歴ｸﾞﾗﾌ表示ｱﾄﾞﾚｽ
			IPSSDeviceAdr2Local(pHandle, &pMem->plgline[i].pLineOption->numrIndirectOverlap, &pMem->plgline[i].pLineOption->addrIndirectOverlap, CHECK_BOOL );
			///ｸﾞﾗﾌ表示ｱﾄﾞﾚｽ
			IPSSDeviceAdr2Local(pHandle, &pMem->plgline[i].pLineOption->numrIndirectDisp, &pMem->plgline[i].pLineOption->addrIndirectDisp, CHECK_BOOL );
		}
	}
	
	///一括読出を行う場合は,iLen=0でも初期表示ﾌﾗｸﾞを立てない
	if( iLen <= 0 && nTrigger == 0 ){
		pMem->nInitDisp = 1;		// 00.10.23 K.Konomi 表示フラグ追加
	}

	/* NSV5:B接対応(間接指定ではない時はA接扱い) */
	if( pMem->addressCtrlInput.nType < TYPE_LOCAL ){
		pMem->nIndirectInput = 0;
	}
	if( pMem->addressCtrlDisp.nType < TYPE_LOCAL ){
		pMem->nIndirectDisp = 0;
	}

	return 0;
}

/**
 * SetDeviceData \n
 * モニタ登録処理 \n
 * @param	void*	pHandle \n
 *						I : 部品ハンドル \n
 * @param	int		wParam \n
 *						I : メッセージ \n
 * @param	void*	lParam \n
 *						I : メッセージ付加情報 \n
 * @param	void*	pResult \n
 *						O : 結果 \n
 * @return	BOOL \n
 *					常にTRUE \n
 * @note	1.[NSV640]折れ線グラフ改善 \n
 *			  拡張情報,グループ情報のアドレスモニタを追加 \n
 */
static BOOL SetDeviceData( 
			void*	pHandle,
			int		wParam,
			void*	lParam,
			void*	pResult)
{
	short						nValid		= 0;		///有効/無効
	short						nRet		= 0;		///描画必要有無
	short						nRet2		= 0;		///表示更新の状態
														/// 1:表示する,0:表示しない
	short						nTemp1		= 0;		///表示/非表示の値
														/// 1:表示,0:非表示
	short						nTemp2		= 0;		///有効/無効の値
														/// 1:有効,0:無効
	short						nTemp3		= 0;		///背景色間接指定ｱﾄﾞﾚｽの値変更有無
	short						nTemp4		= 0;		///表示開始位置間接指定ｱﾄﾞﾚｽの値変更有無
	short						nTemp5		= 0;		///ﾃﾞｰﾀ更新有無

	short						nDispCnt	= 0;		///表示点数
	short						nValidCnt	= 0;		///表示有効点数
	short						nCnt		= 0;		///ﾓﾆﾀ結果を読出す点数

	unsigned short				nMode		= 0x0000;	///ﾃﾞｰﾀ更新ﾓｰﾄﾞ

	WORD						wType		= 0;		///格納形式(NUM_NUM_RUNの形式に合わせたもの)
	WORD						wData1		= 0;		///値取得用

	PPARTS_STRUCT_RUN			pMem		= NULL;		///部品情報
	PPARTS_STRUCT_OPTION_RUN	pOption		= NULL;		///部品拡張情報
	PPARTS_LGLINE_RUN*			ppLine		= NULL;		///線情報
	PPARTS_LGLINE_OPTION_RUN*	ppLineOption= NULL;		///線拡張情報
	PPANEL_SAVEGRAPH_GROUP_RUN	pGroupInfo	= NULL;		///ｸﾞﾙｰﾌﾟ情報
	PPANEL_SAVEGRAPH_GROUP_RUN*	ppGroupInfo	= NULL;		///ｸﾞﾙｰﾌﾟ情報
	PANEL_LGRAPH_PARAM			lGraphParam	= { 0 };	///ｸﾞﾙｰﾌﾟ情報取得要求
	PANEL_LGRAPH_PARAM			lGraphResult= { 0 };	///ｸﾞﾙｰﾌﾟ情報取得結果

	pMem = ( PPARTS_STRUCT_RUN )IPSSGetMyData( pHandle );

	///拡張情報&ｸﾞﾙｰﾌﾟ情報有無確認
	if( pMem->pOption ){
		pOption = ( PPARTS_STRUCT_OPTION_RUN )pMem->pOption;
		if( pOption->pGroupInfo ){
			///要求
			memset( &lGraphParam, 0, sizeof( PANEL_LGRAPH_PARAM ) );
			lGraphParam.wGroup = pOption->nGroup - 1;
			///結果
			memset( &lGraphResult, 0, sizeof( PANEL_LGRAPH_PARAM ) );
			ppGroupInfo = ( PPANEL_SAVEGRAPH_GROUP_RUN* )&lGraphResult.pData;
			*ppGroupInfo = pOption->pGroupInfo;
			///ｸﾞﾙｰﾌﾟ情報取得
			if( IPSSLGraphCmd( pHandle, LGRAPH_COMMAND_GET_GROUPINFO, &lGraphParam, &lGraphResult ) ){
				pGroupInfo = pOption->pGroupInfo;
			}				
		}
	}

	switch( pMem->wNumType ){
		case 0:
			wType = TYPE_SHORT;
			break;
		case 1:
			wType = TYPE_WORD;
			break;
		case 2:
			wType = TYPE_LONG;
			break;
		case 3:
			wType = TYPE_ULONG;
			break;
		case 4:
		case 6:
		case 8:
			wType = TYPE_WORD;
			break;
		case 5:
		case 7:
		case 9:
			wType = TYPE_ULONG;
			break;
		case 10:
			wType = TYPE_FLOAT;
			break;
	}
	
	if( pMem->wLineCnt > 0 && pMem->wPos != pMem->wPosOrg ){		// 表示位置先頭が変わった
		pMem->wPosOrg = pMem->wPos;
		///一括読出,履歴保存を行わない設定で,表示位置が変わった場合,ﾓﾆﾀ再登録を行う
		if( !pGroupInfo || ( !pGroupInfo->nTrigger && !pGroupInfo->lHistory ) ){
			if( pMem->nLocalAddress ){		// local なのでメインに戻ってモニタ再登録
				*( ( long* )pResult ) = 2;
				return TRUE;
			}
		}
	}
	*( ( long* )pResult ) = 0;
	
	IPSSSetNumrData( pHandle, &pMem->addressCtrlInput, &pMem->numrCtrlInput, TYPE_NON );

	// NSV5:制御フラグＢ接対応
	nTemp1 = IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp);
	nRet |= IPSSSetNumrData( pHandle, &pMem->addressCtrlDisp, &pMem->numrCtrlDisp, TYPE_NON );
	nTemp1 += IPSSIsCtrlFlag(&pMem->numrCtrlDisp,pMem->nIndirectDisp);

	nTemp2 = (pMem->numrCtrlValid.data.wData & 1);
	nRet |= IPSSSetNumrData( pHandle, &pMem->addressCtrlValid, &pMem->numrCtrlValid, TYPE_NON );
	nTemp2 += (pMem->numrCtrlValid.data.wData & 1);

	nTemp3 = IPSSSetNumrData( pHandle, &pMem->addressBackCol, &pMem->numrBackCol, TYPE_NON );
	nRet |= nTemp3;

	if(pMem->nRefresh){		// 表示更新ビットあり
		nRet2 = IPSSSetNumrData( pHandle, &pMem->addressRefresh, &pMem->numrRefresh, TYPE_NON );
		nRet |= nRet2;
		nRet2 = (pMem->numrRefresh.data.wData & 1)? 1:0;
	} else {
		nRet2 = 1;
	}
	if( nRet2 || pMem->nInitDisp ){
		nRet |= IPSSSetNumrData( pHandle, &pMem->addrVisible, &pMem->numrVisible, TYPE_NON );
		if(pMem->numrVisible.nValid){	// 表示点数
			if(pMem->addrVisible.nType == TYPE_ULONG)
				nDispCnt =(short)pMem->numrVisible.data.lData; 
			else
				nDispCnt = (short)pMem->numrVisible.data.sData;
			if(nDispCnt < 0){		// 00.10.23 K.Konomi 負の時は０にする
				nDispCnt = 0;
			}
			if(nDispCnt > pMem->wMonitor)	// 00.10.23 K.Konomi モニタ点数より多い時は点数にあわせる
				nDispCnt = pMem->wMonitor;
			///表示開始位置の確認,初回表示時は必ずｾｯﾄする
			if( pOption ){
				nTemp4 = IPSSSetNumrData( pHandle, &pOption->addrTopPosition, &pOption->numrTopPosition, TYPE_NON );		
				if( pMem->nInitDisp || nTemp4 ){
					IPSSIsNumrData( &pOption->numrTopPosition, ( void* )&pMem->wPos );
					if( pMem->wPos + nDispCnt > pMem->wMonitor ){
						pMem->wPos = pMem->wMonitor - nDispCnt;
					}
					if( pMem->wPosOrg != pMem->wPos ){
						nRet |= nTemp4;
					}
					if( pMem->nInitDisp ){
						pMem->wPosOrg = pMem->wPos;
					}					
				}				
			}

			if( nDispCnt + pMem->wPos > pMem->wMonitor ){
				if( pMem->wPos > 0){
					pMem->wPos = 0;
					///一括読出,履歴保存を行わない設定で,表示位置が変わった場合,ﾓﾆﾀ再登録を行う
					if( !pGroupInfo || ( !pGroupInfo->nTrigger && !pGroupInfo->lHistory ) ){
						if( pMem->nLocalAddress ){		// local なのでメインに戻ってモニタ再登録
							*( ( long* )pResult ) = 2;
							return TRUE;
						}
					}
				}
			}			
		}else{
			nDispCnt = 0;
		}
		if(pMem->nRefreshCnt){		// 表示有効点数指定
			nRet |= IPSSSetNumrData( pHandle, &pMem->addressRefreshCnt, &pMem->numrRefreshCnt, TYPE_NON );
			if(pMem->numrRefreshCnt.nValid){	// 00.12.17 K.Konomi 修正
				nValidCnt = pMem->numrRefreshCnt.data.sData;	// 00.10.23 K.Konomi 符号を考慮
			} else
				nValidCnt = 0;
			// 00.10.4 K.Konomi 負数の時は0にする
			if(nValidCnt < 0){
				nValidCnt = 0;
			}
		} else {
			nValidCnt = nDispCnt;
		}
		if(nValidCnt < nDispCnt)	// 有効点数が表示点数より少ないとき
			nCnt = nValidCnt;
		else
			nCnt = nDispCnt;

		if(pMem->wMonitor < nCnt)		// wMonitor = グラフ点数
			nCnt = pMem->wMonitor;

		if(pMem->wLineCnt > 0 && pMem->wMonCnt != nCnt){		// モニタ点数が変わった
			pMem->wMonCnt = nCnt;			
			///一括読出,履歴保存を行わない設定で,表示位置が変わった場合,ﾓﾆﾀ再登録を行う
			if( !pGroupInfo || ( !pGroupInfo->nTrigger && !pGroupInfo->lHistory ) ){
				if( pMem->nLocalAddress ){		// local なのでメインに戻ってモニタ再登録
					*( ( long* )pResult ) = 2;
					return TRUE;
				}
			}
		}		
		///目盛り線,履歴ｸﾞﾗﾌ,ｸﾞﾗﾌ表示の間接指定対応
		if( pOption ){
			///横方向目盛り線表示ｱﾄﾞﾚｽ
			nRet |= IPSSSetNumrData( pHandle, &pOption->addrGrabIndirectX, &pOption->numrGrabIndirectX, TYPE_NON );
			///縦方向目盛り線表示ｱﾄﾞﾚｽ
			nRet |= IPSSSetNumrData( pHandle, &pOption->addrGrabIndirectY, &pOption->numrGrabIndirectY, TYPE_NON );
		}

		for( int i = 0; i < pMem->wLineCnt; i++ ){
			nRet |= IPSSSetNumrData( pHandle, &pMem->plgline[i].addressMin, &pMem->plgline[i].numrMin, wType );
			nRet |= IPSSSetNumrData( pHandle, &pMem->plgline[i].addressMax, &pMem->plgline[i].numrMax, wType );
			if( pMem->plgline[i].pLineOption ){
				///履歴ｸﾞﾗﾌ表示ｱﾄﾞﾚｽ				
				nRet |= IPSSSetNumrData( pHandle, &pMem->plgline[i].pLineOption->addrIndirectOverlap, &pMem->plgline[i].pLineOption->numrIndirectOverlap, TYPE_NON );
				///ｸﾞﾗﾌ表示ｱﾄﾞﾚｽ
				nRet |= IPSSSetNumrData( pHandle, &pMem->plgline[i].pLineOption->addrIndirectDisp, &pMem->plgline[i].pLineOption->numrIndirectDisp, TYPE_NON );
			}
		}

	}

	///一括読出,履歴保存を行わないで,表示更新がOFFだったらｸﾞﾗﾌﾃﾞｰﾀを更新しない	
	if( pGroupInfo && pGroupInfo->nTrigger ){ nMode |= REFRESH_TRIGGER_MODE; }
	if( pGroupInfo && pGroupInfo->lHistory ){ nMode |= REFRESH_HISTORY_MODE; }
	if( nRet2 || nMode ){
		///ｸﾞﾗﾌﾃﾞｰﾀ更新
		nTemp5 = RefreshData( nMode, pHandle, pMem, pOption, pGroupInfo, nCnt );
		if( nRet2 ){ nRet |= nTemp5; }
	}

	///履歴ｸﾘｱﾄﾘｶﾞｱﾄﾞﾚｽが立ち上がった場合,履歴をｸﾘｱする
	if( pGroupInfo && pGroupInfo->nClear ){
		nValid = pOption->numrClearHistory.nValid;
		if( IPSSSetNumrData( pHandle, &pGroupInfo->addrClearHistory, &pOption->numrClearHistory, TYPE_NON ) ){
			IPSSIsNumrData( &pOption->numrClearHistory, ( void* )&wData1 );
			wData1 = wData1 & 1;
			if( nValid && wData1 == 1 ){
				nRet |= wData1;
				///履歴ｸﾘｱ要求					
				memset( &lGraphParam, 0, sizeof( PANEL_LGRAPH_PARAM ) );
				lGraphParam.wGroup = pOption->nGroup - 1;
				IPSSLGraphCmd( pHandle, LGRAPH_COMMAND_CLEAR, &lGraphParam, LGRAPH_NOT_USE );
			}
		}
	}

	if( pMem->wFlickerIndex > 0 ){
		if(IPSSSetNumrData( pHandle, &pMem->addressFlicker,	&pMem->numrFlicker, TYPE_NON )){
			IPSSIsNumrData( &pMem->numrFlicker, (void*)&wData1 );	// 前回の値
			wData1 = wData1 & 1;
			// フリッカ登録・フリッカ解除
			if( wData1 == 1 ){
				IPSSPartsStartFlicker( pHandle,  pMem->wFlickerIndex );
			} else {
				IPSSPartsEndFlicker( pHandle );
				pMem->nBlink = 0;
				nRet |= 1;
			}
		}
	}

	if( pMem->nInitDisp ){		// 00.10.23 K.Konomi 表示フラグ追加
		nRet |= 1;
	}

	if(pMem->szLibName[0]){
		nRet |= IPSSCallUserDllFunc(pHandle,IPPI_DLL_SETDATA,pMem->szLibName,wParam);
	}

	if( nRet != 0 && nTemp1 != 0 && nTemp2 != 0){
		pMem->nChanged = 1;
	}

	pMem->nDrawInside = 0;
	if(nTemp1==2 && nTemp2==2 && pMem->wFlickerIndex==0 && nTemp3 != 1 && !pMem->nInitDisp){		// 00.10.23 K.Konomi 表示フラグ追加
		pMem->nDrawInside = 1;		// 内側のみ描く
	}

	pMem->nInitDisp = 0;		// 00.10.23 K.Konomi 表示フラグ追加

	return TRUE;
}

/**
 * RefreshData \n
 * グラフデータの更新処理 \n
 * @param	short						nMode \n
 *											I : データ更新モード \n
 *												REFRESH_TRIGGER_MODE : 一括読出
 *												REFRESH_HISTORY_MODE : 履歴保存
 * @param	void*						pHandle \n
 *											I : 部品ハンドル \n
 * @param	PPARTS_STRUCT_RUN			pMem \n
 *											I : 部品情報 \n
 * @param	PPARTS_STRUCT_OPTION_RUN	pOption \n
 *											I : 部品拡張情報 \n
 * @param	PPANEL_SAVEGRAPH_GROUP_RUN	pGroupInfo \n
 *											I : グループ情報 \n
 * @param	short						nCnt \n
 *											I : 読出点数 \n
 *												REFRESH_TRIGGER_MODEの時は未使用 \n
 *												REFRESH_HISTORY_MODEの時は本関数内でモニタ点数に変更する \n
 * @return	short \n
 *				1 : 変化有り \n
 *				0 : 変化無し,無効データ有り \n
 * @note	1.[NSV640]折れ線グラフ改善 \n
 *			  一括読出処理,履歴保存処理追加 \n
 *
 */
static short RefreshData( unsigned short nMode, void* pHandle, PPARTS_STRUCT_RUN pMem, PPARTS_STRUCT_OPTION_RUN pOption, PPANEL_SAVEGRAPH_GROUP_RUN pGroupInfo, short nCnt )
{
	int					i,j;
	short				nValid		= 0;		///有効/無効
	short				nRefresh			= 0;		///データ更新有無
														/// 1:有,0:無
	char*				pCmp				= NULL;		///現在値
	char*				pCmpOrg				= NULL;		///前回値
	short				nRet				= 0;		///描画必要有無
														/// 1:有,0:無
	short				nRetSize			= 0;		///格納ｻｲｽﾞ
														/// 2ﾊﾞｲﾄ/4ﾊﾞｲﾄ
	int					bInvalidDataFound	= FALSE;	///無効ﾃﾞｰﾀ有無
														/// 1:有り,0:無
														/// 00.10.11 K.Konomi モニタ値が読み出されてない時は表示しないようにする	
	WORD				wNum				= 0;		///ﾓﾆﾀ結果を読み出す点数
														///履歴保存する　	: ﾓﾆﾀ点数
														///履歴保存しない	: 表示点数(表示有効点数)
	WORD				wOffset				= 0;		///ﾃﾞｰﾀ位置ｵﾌｾｯﾄ
	WORD				wStart				= 0;		///ﾃﾞｰﾀ先頭位置
	WORD				wEnd				= 0;		///ﾃﾞｰﾀ最終位置
	WORD				wDispStart			= 0;		///表示ﾃﾞｰﾀ先頭位置
	WORD				wDispEnd			= 0;		///表示ﾃﾞｰﾀ最終位置
	char*				pDataTbl[MAX_LINES] = { 0 };	///ﾃﾞｰﾀのﾎﾟｲﾝﾀﾃｰﾌﾞﾙ
														/// [0]:線0の最新ﾃﾞｰﾀ, [1]:線1の最新ﾃﾞｰﾀ...
	char***				pppData				= NULL;		///ﾃﾞｰﾀのﾎﾟｲﾝﾀﾃｰﾌﾞﾙのﾎﾟｲﾝﾀ	
	PPANEL_SAVEGRAPH_GROUP_RUN*	ppGroupInfo	= NULL;		///ｸﾞﾙｰﾌﾟ情報
	PANEL_LGRAPH_PARAM			lGraphParam	= { 0 };	///ｸﾞﾙｰﾌﾟ情報取得要求
	PANEL_LGRAPH_PARAM			lGraphResult= { 0 };	///ｸﾞﾙｰﾌﾟ情報取得結果
	DWORD*				pdwData				= NULL;
	WORD				wData				= 0;
	NUM_NUM_RUN			numr				= { 0 };
	
	///一括読出
	if( nMode & REFRESH_TRIGGER_MODE ){
		if( !pOption || !pGroupInfo ){ return 0; }

		nValid = pOption->numrTrigger.nValid;
		if( IPSSSetNumrData( pHandle, &pGroupInfo->addrTrigger, &pOption->numrTrigger, TYPE_NON ) ){
			IPSSIsNumrData( &pOption->numrTrigger, ( void* )&wData );
			wData = wData & 1;			
			if( nValid && wData == 1 ){
				nRet |= wData;
				///一括読出実施

				/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
				PNLStopMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

				for( i = 0; i < pMem->wLineCnt; i++ ){
					if( IPSSGetMemData( pHandle, &pMem->plgline[i].addressStart, pMem->plgline[i].pBuffer, pMem->wMonitor, 0, LIG_ChgDataType( pMem->wNumType ), false ) < 0 ){
						/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
						PNLStartMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );
						return 0;
					}
#ifdef CPU_BIGEND
					///HIGH-LOWを逆にする
					if( IPSSIsLongAddressNum( &pMem->plgline[i].addressStart ) ){
						pdwData = ( DWORD* )pMem->plgline[i].pBuffer;
						for( j = 0; j < pMem->wMonitor; j++ ){
							pdwData[j] = ( ( pdwData[j] & 0x0000FFFF ) << 16 ) | ( ( pdwData[j] & 0xFFFF0000 ) >> 16 );
						}
					}
#endif
					pDataTbl[i] = ( char* )pMem->plgline[i].pBuffer;
				}
				///一括読出し完了通知
				IPSSSetMemData( pHandle, &pGroupInfo->addrComplete, &wData, 1, 0, CHECK_BOOL, false );

				/* [NSV6606] リトライ中に同期読み書きを行うと、ロック状態になる件対策 2006.11.25  */
				PNLStartMonitorControl( pHandle, ( MONITOR_MASK | SBSW_MASK ) );

				nRefresh = 1;				
				nRet = 1;				
			}			
		}
	///ﾓﾆﾀ
	}else{
		if( nCnt <= 0 ){ return 0; }
		if( pMem->wMonitor < nCnt ){ nCnt = pMem->wMonitor; }
		
		///ﾓﾆﾀ結果を読み出す数
		wNum = ( nMode & REFRESH_HISTORY_MODE ) ? ( pMem->wMonitor ) : ( pMem->wMonCnt );
		///ﾃﾞｰﾀ位置のｵﾌｾｯﾄ
		wOffset = ( nMode & REFRESH_HISTORY_MODE ) ? 0 : pMem->wPos;

		///線分ﾙｰﾌﾟ
		for( i = 0; i < pMem->wLineCnt; i++ ){
			if( pMem->plgline[i].pBuffer != NULL ){
				///現在保持しているﾃﾞｰﾀを前回値にする
				pCmp	= ( char* )pMem->plgline[i].pBuffer;
				pCmpOrg = pCmp + pMem->plgline[i].lBufferSize;
				memcpy( pCmpOrg, pCmp, pMem->plgline[i].lBufferSize );

				if( IPSSIsLocalDevice( pHandle, &pMem->plgline[i].addressStart ) ){	// 00.7.1 ローカルアドレスはモニタ登録されている
					nRetSize = (short)(pMem->plgline[i].lBufferSize / pMem->wMonitor);		// １点当たりのバイト長
					///ﾓﾆﾀ結果を読み出す数分ﾙｰﾌﾟ
					for( j = 0; j < ( int )wNum; j++ ){	
						///読み出すｱﾄﾞﾚｽを変更
						memcpy( &numr, &pMem->plgline[i].numrStart, sizeof( numr ) );
						numr.wLocalNum += j;
						numr.nValid = 0;
						/// ﾓﾆﾀ結果を読み出す
						IPSSSetNumrData( pHandle, &pMem->plgline[i].addressStart, &numr, TYPE_NON );
						///無効ﾃﾞｰﾀ
						if( numr.nValid == 0 ){
							bInvalidDataFound = TRUE;		// 00.10.11 K.Konomi モニタ値が読み出されてない時は表示しないようにする
							if( !( nMode & REFRESH_HISTORY_MODE ) ){
								memset( pCmp, 0, pMem->plgline[i].lBufferSize );
							}
							break;			// 00.10.17 K.Konomi モニタ値が未確定の時は前回値を全部クリアしておく
						///有効ﾃﾞｰﾀ
						} else {							
							memcpy( &pCmp[ ( wOffset + j ) * nRetSize], &numr.data.wData, nRetSize );
						}
					}
				}else{
					if( IPSSGetMemData( pHandle,&pMem->plgline[i].addressStart, pCmp, nCnt, 0, LIG_ChgDataType( pMem->wNumType ), false ) < 0 ){
						return 0;		// read error
					}
				}
				if( bInvalidDataFound ){// 00.10.11 K.Konomi モニタ値が読み出されてない時は表示しないようにする
					pMem->nValidGraph = 0;		// 00.10.25 K.Konomi 有効フラグ追加
					return 0;
				}
				if( nRet == 0 ){		// 変化フラグがONしていないので前回と今回で比較する
					///履歴保存する場合,全てのﾃﾞｰﾀを比較する
					///履歴保存しない場合,表示しているﾃﾞｰﾀのみを比較する
					nRetSize = (short)(pMem->plgline[i].lBufferSize / pMem->wMonitor);		// １点当たりのバイト長
					wDispStart	= pMem->wPos * nRetSize;
					wDispEnd	= ( pMem->wPos + nCnt ) * nRetSize;
					if( nMode & REFRESH_HISTORY_MODE ){
						wStart	= 0;
						wEnd	= pMem->wMonitor * nRetSize;
					}else{
						wStart	= wDispStart;
						wEnd	= wDispEnd;
					}
					for( j = wStart; j < wEnd; j++ ){
						if( pCmp[j] != pCmpOrg[j] ){
							nRefresh = 1;	///ﾃﾞｰﾀ更新有り
							if( j >= wDispStart && j < wDispEnd ){
								nRet = 1;	///部品上に表示するｱﾄﾞﾚｽの値に変更があったため描画必要
								if( nMode & REFRESH_HISTORY_MODE == 0 ){ break;	}
							}
						}
					}
				}

				pDataTbl[i] = ( char* )pMem->plgline[i].pBuffer;
			}
		}
		if( !pMem->nValidGraph ){		// 00.10.25 K.Konomi 無効から有効になった時には1度は描く
			nRet = 1;
		}

		///履歴ｸﾘｱ後初回のﾓﾆﾀの場合は,$Lにﾃﾞｰﾀを保持する
		if( ( nMode & REFRESH_HISTORY_MODE ) && pGroupInfo &&  pGroupInfo->lPos == -1 ){
			nRefresh = 1;
			nRet = 1;
		}
	}	

	///履歴保存する場合,$Lにデータを保持する	
	if( !bInvalidDataFound && nRefresh && ( nMode & REFRESH_HISTORY_MODE ) && pOption ){
		memset( &lGraphParam, 0, sizeof( PANEL_LGRAPH_PARAM ) );
		lGraphParam.wGroup = pOption->nGroup - 1;
		pppData	= ( char*** )&lGraphParam.pData;
		*pppData = pDataTbl;
		IPSSLGraphCmd( pHandle, LGRAPH_COMMAND_UPDATE, &lGraphParam, LGRAPH_NOT_USE );
	}
	
	pMem->nValidGraph = 1;		// 00.10.25 K.Konomi 有効フラグ追加

	return nRet;
}
