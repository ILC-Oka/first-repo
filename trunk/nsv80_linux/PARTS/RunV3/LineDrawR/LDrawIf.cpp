// @(h) LDrawIf.cpp

// @(s) 
//		連続線描画部品のメンバ関数群
//		本ファイルはNSシリーズRUN(テストラン、本体ラン)の
//		連続線描画部品に関するＩ／Ｆ関数群を集めたものである。
//

// 作成     2005.01.18 (清水剛)

// 修正履歴
// 2005.01.18 T.Shimizu	新規作成

#include "partscommoninclude.h"
#include "StructLineDraw.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
//	●連続線描画部品の初期化・終了・コマンド処理関数						//
//////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////
/**
* IPPINewPartsの説明\n
*   ランからの部品生成要求処理\n
*   ランが部品データロード後に部品メモリ領域確保の目的で呼び出す関数\n
*   部品で必要となるメモリ領域を確保し、確保したメモリポインタを\n
*   戻り値として返す\n
*
* @param void			*pHandle	I:部品ハンドル
*
* @return	!=NULL : メモリ確保成功\n
* @return	==NULL : メモリ確保失敗
*
* @see	PNLLoadDllPartsData(Page.cpp)
*/
#ifdef _LINUX
void* LDR_IPPINewParts(
#else
void* IPPINewParts(
#endif
			void* pHandle)	//(o)部品ハンドル
{
	PPANEL_LINE_DRAW_RUN		pData;
	
	/* 連続線描画部品用メモリ確保 */
	pData = (PPANEL_LINE_DRAW_RUN)malloc(sizeof(PANEL_LINE_DRAW_RUN));
	if( pData == NULL ){
		return( NULL );
	}
	memset(pData,0,sizeof(PANEL_LINE_DRAW_RUN));

	return((LPVOID)pData);
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPPIDeletePartsの説明\n
*   ランからの部品削除要求処理\n
*   ランが画面切り替え時に部品メモリ領域を破棄するためにで呼び出す関数\n
*
* @param void			*pHandle	I:部品ハンドル
*
* @return	なし\n
*
* @see	PNLDeleteDllPartsData(Page.cpp)
*/
#ifdef _LINUX
void LDR_IPPIDeleteParts(
#else
void IPPIDeleteParts(
#endif
			void* pHandle)	//(i)部品ハンドル
{
	PPANEL_LINE_DRAW_RUN		pData;
	pData = (PPANEL_LINE_DRAW_RUN)IPSSGetMyData(pHandle);

	/* 連続線描画部品用メモリ解放 */
	if(pData != NULL){
		/* 頂点情報を解放 */
		if(pData->pwGetData) { free( (LPVOID)pData->pwGetData );  }
		if(pData->pwDrawData){ free( (LPVOID)pData->pwDrawData ); }
		/* 部品データを解放 */
		free((LPVOID)pData);
	}
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPPIOnCommandの説明\n
*   ランから送られてくる部品データ処理コマンドを実行する\n
*
* @param void			*pHandle	I:部品ハンドル
*
* @return	処理   : FALSE\n
* @return	未処理 : TRUE\n
*
* @see	PNLLoadPartsDll, PNLPartsInitFunc, PNLPartsQuitFunc (PartsDll.cpp) \n
* @see	PNLLoadDllPartsData(Page.cpp), PNLSetDataDefault, PNLSetData (Data.cpp)\n
* @see	PNLSetLocalDevice(Local.cpp)\n
*/
#ifdef _LINUX
BOOL LDR_IPPIOnCommand(
#else
BOOL IPPIOnCommand(
#endif
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL				bFlag = FALSE;
	long				lret;

	switch(wParam){
	case IPPI_COMMAND_GET_PARTS_INFO :			//部品情報取得要求
		_stprintf(((PIPPI_PARTSINFO)pResult)->pszBitMap,(""));			//(o)DLLリソースに含まれるビットマップ名を返します。
		((PIPPI_PARTSINFO)pResult)->szVersion = 300;					//(o)部品バージョン
		_stprintf(((PIPPI_PARTSINFO)pResult)->szName,(""));				//(o)部品の説明
		break;
	case IPPI_COMMAND_GET_PARTS_NAME :			//部品識別名称取得要求
		_stprintf((TCHAR*)pResult,("LDR"));	
		break;
	case IPPI_COMMAND_READ_PARTS :				//部品データのファイル読込み要求
		lret = LDR_PartsDataRead( pHandle, (FILE*)lParam );
		*((long *)pResult) = lret;
		break;
	case IPPI_COMMAND_INIT_PARTS :				//部品初期化要求
		lret = LDR_PartsDataInit( pHandle );
		*((long *)pResult) = lret;
		break;
	case IPPI_COMMAND_QUIT_PARTS :				//部品終了処理要求
		lret = 0;
		*((long *)pResult) = lret;
		break;
	case IPPI_COMMAND_SET_DEVICE_DEFAULT :		//部品使用デバイス初期化処理要求
		LDR_PartsDeviceInit( pHandle );
		break;
	case IPPI_COMMAND_SET_DEVICE_LOCAL :		//部品使用ローカルデバイス初期化処理要求
		LDR_PartsLocalInit( pHandle );
		break;
	case IPPI_COMMAND_SET_DEVICE_DATA :			//部品使用デバイスモニタ値取得処理
		lret = LDR_PartsDataGet( pHandle );
		*((long *)pResult) = lret;
		break;
	default:
		bFlag = TRUE;
		break;
	}
	return(bFlag);
}

