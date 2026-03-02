// @(h) MBLif.cpp

// @(s) 
//		マルチボタンランプ部品のメンバ関数群
//		ランメイン部とマルチボタンランプ部品とのＩ／Ｆ関数群を集めたものである。
//

// 作成     2006.07.20 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructMBLParts.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

PANEL_MULTI_FUNC_PROC mblproc[PANEL_FUNCTION_NUM];

#ifdef _LINUX

/**
 * MBL_IPPINewPartsの説明 \n
 * ランメインからの部品生成要求を受け付ける \n
 *
 * @param void*		pHandle	I:部品ハンドル \n
 *
 * @return : PPANEL_MULTIFUNC_PARTS_RUN \n
 *
 * @see	 \n
 */
void* MBL_IPPINewParts(
#else
void* IPPINewParts(
#endif
			void* pHandle )
{
	PPANEL_MULTIFUNC_PARTS_RUN pData = ( PPANEL_MULTIFUNC_PARTS_RUN )calloc( 1, sizeof( PANEL_MULTIFUNC_PARTS_RUN ) );
	if( pData == NULL ){
		return NULL;
	}

	return pData;
}

/**
 * MBL_IPPIDeletePartsの説明 \n
 * ランメインからの部品破棄要求を受け付ける \n
 *
 * @param void*		pHandle	I:部品ハンドル \n
 *
 * @return : なし \n
 *
 * @see	 \n
 */
#ifdef _LINUX
void MBL_IPPIDeleteParts(
#else
void IPPIDeleteParts(
#endif
	void* pHandle )
{
	MBLDelete( pHandle );	
}

/**
 * MBL_IPPIOnCommandの説明 \n
 * ランメインからの部品生成要求を受け付ける \n
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param int			wParam	I:メッセージ番号 \n
 * @param void*			lParam	I:メッセージのパラメータ \n
 * @param void*			pResult	O:処理結果･･･変更しない \n
 *
 * @return : なし \n
 *
 * @see	 \n
 */
#ifdef _LINUX
BOOL MBL_IPPIOnCommand(
#else
BOOL IPPIOnCommand(
#endif
	void* pHandle,
	int wParam,
	void* lParam,
	void* pResult )
{
	BOOL						bFlag	= 0;
	PANEL_MULTI_DRAWCAPTIONINFO capInfo = { 0 };

	switch( wParam ){
	case IPPI_COMMAND_GET_PARTS_INFO:		//部品情報取得要求
#ifdef _LINUX
		_stprintf( ( ( PIPPI_PARTSINFO )pResult )->pszBitMap,"MultiParts.bmp" );	//(o)DLLリソースに含まれるビットマップ名を返します。
																					//   (ビットマップは、32*32ドットのものとしてください)
		( ( PIPPI_PARTSINFO )pResult )->szVersion = 000;							//(o)部品バージョン
		_stprintf( ( ( PIPPI_PARTSINFO )pResult )->szName, "ﾏﾙﾁﾌｧﾝｸｼｮﾝ" );			//(o)部品の説明
#else /* _LINUX */
		_tcscpy( ( ( PIPPI_PARTSINFO )pResult )->pszBitMap, _T("MultiParts.bmp") );	//(o)DLLリソースに含まれるビットマップ名を返します。
																					//   (ビットマップは、32*32ドットのものとしてください)
		( ( PIPPI_PARTSINFO )pResult )->szVersion = 000;							//(o)部品バージョン
		_tcscpy( ( ( PIPPI_PARTSINFO )pResult )->szName,_T("ﾏﾙﾁﾌｧﾝｸｼｮﾝ") );			//(o)部品の説明
#endif /* _LINUX */
		break;
	case IPPI_COMMAND_GET_PARTS_NAME :		//部品識別名称取得要求
#ifdef _LINUX
		_stprintf( ( TCHAR* )pResult, "MF" );
#else /* _LINUX */
		_tcscpy( ( TCHAR* )pResult, _T("MF") );
#endif /* _LINUX */

		/* マルチ実行機能の関数ポインタテーブル作成 */
		MBLSetupMultiFunction( pHandle );

		break;
	case IPPI_COMMAND_READ_PARTS :				//部品データのファイル読込み要求
		*( ( long* )pResult) = MBLLoad( pHandle, ( FILE* )lParam );	//部品データロード
		break;
	case IPPI_COMMAND_INIT_PARTS :			//部品初期化要求
		bFlag = MBLPartsInit( pHandle );
		break;
	case IPPI_COMMAND_QUIT_PARTS :			//部品終了処理要求
		bFlag = MBLPartsQuit( pHandle );
		break;
	case IPPI_COMMAND_SET_DEVICE_DEFAULT :	//部品使用デバイス初期化処理要求
		bFlag = MBLDeviceInit( pHandle );
		break;
	case IPPI_COMMAND_SET_DEVICE_LOCAL :	//部品使用ローカルデバイス初期化処理要求
		bFlag = MBLLocalInit( pHandle );
		break;
	case IPPI_COMMAND_SET_DEVICE_DATA :		//部品使用デバイスモニタ値取得処理
		bFlag = MBLDataGet( pHandle );
		break;
	case IPPI_COMMAND_GET_CAPTION :			//現在表示されている銘板文字列取得要求
		// マルチファンクション不具合069修正 
		MBLDrawGetCaptionInfo( pHandle, &capInfo );
		if ( capInfo.pszCaption == NULL ) {
			*( ( TCHAR* )pResult ) = 0;
			break;
		}
		if( _tcslen( capInfo.pszCaption ) > 0 ){
			_tcscpy( ( TCHAR* )pResult, ( TCHAR* )capInfo.pszCaption );
		}else{
			*( ( TCHAR* )pResult ) = 0;
		}
		break;
	case IPPI_COMMAND_GET_INPUTNO :			//入力フォーカス移動順序取得要求
		break;	
	case IPPI_COMMAND_IS_TEMPIN :			//テンポラリ入力項目確認要求
		break;
	case IPPI_COMMAND_START_TEMPIN :		//テンポラリ入力対象部品設定要求
		break;
	case IPPI_COMMAND_IS_CYCLIC :			//定期発行マクロ確認要求
		break;
	case IPPI_COMMAND_DO_CYCLIC :			//定期発行マクロ実行要求
		break;
	case IPPI_COMMAND_CHECK_MOMENTARY :		//モーメンタリ動作確認要求
		break;	
#ifdef _LINUX
	case IPPI_COMMNAD_CHECK_INPUTTYPE :		//数値／文字入力方法確認要求
		break;
#endif /* _LINUX */
	}

	return bFlag;
} 

/**
 * MBL_IPPIOnRefreshの説明 \n
 * ランメイン側からの描画要求を受け付ける。要求にあった描画処理を呼び出す。 \n
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param int			wParam	I:メッセージ番号 \n
 * @param void*			lParam	I:メッセージのパラメータ \n
 * @param void*			pResult	O:処理結果･･･変更しない \n
 *
 * @return : なし \n
 *
 * @see	MBL_IPPIOnCommand \n
 */
#ifdef _LINUX
BOOL MBL_IPPIOnRefresh(
#else
BOOL IPPIOnRefresh(
#endif
	void*	pHandle,
	int		wParam,
	void*	lParam,
	void*	pResult )
{
	BOOL bFlag = FALSE;

	switch( wParam ){
		case IPPI_REFRESH_DRAW:					//部品全体の描画要求
			bFlag = MBLDrawNormal( pHandle, wParam, lParam, pResult );
			break;
		case IPPI_REFRESH_CHANGED:				//部品状態変更による描画要求
			bFlag = MBLDrawChange( pHandle, wParam, lParam, pResult );
			break;
		case IPPI_REFRESH_OVERLAP:				//重なりによる描画要求
			bFlag = MBLDrawOverlap( pHandle, wParam, lParam, pResult );
			break;
		case IPPI_REFRESH_FLICKER_ON:			//フリッカON時描画要求
		case IPPI_REFRESH_FLICKER_OFF:			//フリッカOFF時描画要求
			bFlag = MBLDrawFlicker( pHandle, wParam, lParam, pResult );
			break;
	}

	return bFlag;
}

/**
 * MBL_IPPIOnEventの説明 \n
 * マルチボタンランプ部品に対するイベント要求を受け付ける。 \n
 *
  * @param void*			pHandle	I:部品ハンドル \n
 * @param int			wParam	I:メッセージ番号 \n
 * @param void*			lParam	I:メッセージのパラメータ \n
 * @param void*			pResult	O:処理結果･･･変更しない \n
 *
 * @return : なし \n
 *
 * @see	MBL_IPPIOnCommand \n
 */
#ifdef _LINUX
BOOL MBL_IPPIOnEvent(
#else
BOOL IPPIOnEvent(
#endif
	void*	pHandle,
	int		wParam,
	void*	lParam,
	void*	pResult )
{
	BOOL bFlag = FALSE;

	/// 必要なイベントのみ処理関数呼び出し
	switch( wParam ){
		case IPPI_EVENT_MOUSE_ON:				//タッチON要求
			bFlag = MBLEventOn( pHandle, wParam, lParam, pResult );
			break;
		case IPPI_EVENT_MOUSE_OFF:				//タッチOFF要求
			bFlag = MBLEventOff( pHandle, wParam, lParam, pResult );
			break;
		case IPPI_EVENT_HOT_KEY:				//割付キー要求
			break;								//NSではサポートしていない機能なので、無処理とする
		case IPPI_EVENT_RADIO_OFF:				//MBLEventRadioOff
			bFlag = MBLEventRadioOff( pHandle, wParam, lParam, pResult );
			break;
		case IPPI_EVENT_PRECHECK:				//入力イベント受付確認要求
			bFlag = MBLEventPrecheck( pHandle, wParam, lParam, pResult );
			break;
		case IPPI_EVENT_FRAMECHANGE:			//フレーム切換要求
		case IPPI_EVENT_PAGECHANGE:				//画面切換要求
		case IPPI_EVENT_COMPULSIVEOFF:			// 強制OFFイベント発生
		case IPPI_EVENT_COMPULSION_RELEASE:		// MF専用強制OFFイベント
			bFlag = MBLEventForceOff( pHandle, wParam, lParam, pResult );
			break;
		case IPPI_EVENT_PRECHECK_ON_DELAY:		//ディレイONイベント受付確認要求
			bFlag = MBLEventPrecheckOnDelay( pHandle, wParam, lParam, pResult );
			break;
		case IPPI_EVENT_PRECHECK_OFF_DELAY:		//ディレイOFFイベント受付確認要求
			bFlag = MBLEventPrecheckOffDelay( pHandle, wParam, lParam, pResult );
			break;
		case IPPI_EVENT_CHECK_WITHTOUCHOUT:		//同時押し禁止確認要求
			bFlag = MBLEventChkWithTouchOut( pHandle, wParam, lParam, pResult );
			break;
		default:
			bFlag = TRUE;
			break;
	}

	return bFlag;
}
