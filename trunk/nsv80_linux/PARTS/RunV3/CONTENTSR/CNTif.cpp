     // @(h) CNTif.cpp

// @(s) 
//		マルチコンテンツ部品のメンバ関数群
//		ランメイン部とマルチコンテンツ部品とのＩ／Ｆ関数群を集めたものである。
//

// 作成     2007.02.08 (s.okui)

// 修正履歴
// 2006.07.20 s.okui	新規作成

#include "partscommoninclude.h"
#include "StructContents.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#define MEMFREE(mem) if(mem != NULL) {free(mem); mem = NULL;}

BOOL CNTDeleteAllListData( PPANEL_CONTENTS_SPLIT* pHead, PPANEL_CONTENTS_SPLIT* pTail );
#ifndef _LINUX
static BOOL Zoom( void* pHandle );
#endif

/**
 * CNT_IPPINewPartsの説明 \n
 * ランメインからの部品生成要求を受け付ける \n
 *
 * @param void*		pHandle	I:部品ハンドル \n
 *
 * @return : void* \n
 *				!NULL : 部品情報のポインタ \n
 *				NULL  : メモリ不足 \nn
 *
 */
#ifdef _LINUX
void* CNT_IPPINewParts(
#else
void* IPPINewParts(
#endif
			void* pHandle )
{
	PPANEL_MULTICONTENTS_PARTS_RUN pnlPartsData = NULL;

	pnlPartsData = (PPANEL_MULTICONTENTS_PARTS_RUN)malloc(sizeof(PANEL_MULTICONTENTS_PARTS_RUN));

	if( !pnlPartsData ){
		return NULL;
	}

	memset(pnlPartsData, 0, sizeof(PANEL_MULTICONTENTS_PARTS_RUN));

//	pnlPartsData->pnFontIndex = (short*)calloc(IPSSGetLanguageNum(pHandle),sizeof(short));

	return pnlPartsData;
}

/**
 * CNT_IPPIDeletePartsの説明 \n
 * ランメインからの部品破棄要求を受け付ける \n
 *
 * @param void*		pHandle	I:部品ハンドル \n
 *
 * @return : NONE \n
 *
 */
#ifdef _LINUX
void CNT_IPPIDeleteParts(
#else
void IPPIDeleteParts(
#endif
	void* pHandle )
{
	PPANEL_MULTICONTENTS_PARTS_RUN pnlPartsData;
	pnlPartsData = (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyData(pHandle);

	if(pnlPartsData != NULL){
		// 表示形式領域を解放する
		MEMFREE(pnlPartsData->ppnlRelation);
		MEMFREE(pnlPartsData->ppnlBackColor);
		MEMFREE(pnlPartsData->ppnlCaption);
		CNTDeleteAllListData(&pnlPartsData->pStrSplitHead, &pnlPartsData->pStrSplitTail);
		MEMFREE(pnlPartsData->pContents);
	
		free(pnlPartsData);
	}	
}

/**
 * CNT_IPPIOnCommandの説明 \n
 * ランメインからの部品生成要求を受け付ける \n
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param int			wParam	I:メッセージ番号 \n
 * @param void*			lParam	I:メッセージのパラメータ \n
 * @param void*			pResult	O:処理結果･･･変更しない \n
 *
 * @return : NONE \n
 *
 */
#ifdef _LINUX
BOOL CNT_IPPIOnCommand(
#else
BOOL IPPIOnCommand(
#endif
	void* pHandle,
	int wParam,
	void* lParam,
	void* pResult )
{
	BOOL				bFlag = FALSE;
	long				lret = 0;

	switch (wParam) 
	{
	case IPPI_COMMAND_GET_PARTS_INFO:			//部品情報取得要求
#ifdef _LINUX
		_stprintf(((PIPPI_PARTSINFO)pResult)->pszBitMap,("Contents.bmp"));	//(o)DLLリソースに含まれるビットマップ名を返します。
																		//   (ビットマップは、32*32ドットのものとしてください)
		((PIPPI_PARTSINFO)pResult)->szVersion = 0x000;					//(o)部品バージョン
		_stprintf(((PIPPI_PARTSINFO)pResult)->szName,("マルチコンテンツ"));	//(o)部品の説明
#else /* _LINUX */
		_tcscpy(((PIPPI_PARTSINFO)pResult)->pszBitMap,_T("Contents.bmp"));	//(o)DLLリソースに含まれるビットマップ名を返します。
																		//   (ビットマップは、32*32ドットのものとしてください)
		((PIPPI_PARTSINFO)pResult)->szVersion = 0x000;					//(o)部品バージョン
		_tcscpy(((PIPPI_PARTSINFO)pResult)->szName,_T("マルチコンテンツ"));	//(o)部品の説明
#endif /* _LINUX */
		break;
	case IPPI_COMMAND_GET_PARTS_NAME:			//部品識別名称取得要求
#ifdef _LINUX
		_stprintf((TCHAR*)pResult,("CNT"));
#else /* _LINUX */
		_tcscpy((TCHAR*)pResult,_T("CNT"));
#endif /* _LINUX */
		break;
	case IPPI_COMMAND_READ_PARTS:				//部品情報読出要求
		lret = CNTLoad(pHandle, (FILE*)lParam);
		*((long *)pResult) = lret;
		break;
	case IPPI_COMMAND_INIT_PARTS:				//部品初期化処理要求
		lret = CNTPartsInit(pHandle);
		*((long *)pResult) = lret;
		break;
	case IPPI_COMMAND_QUIT_PARTS:				//部品終了処理要求
		lret = CNTPartsQuit(pHandle);
		*((long *)pResult) = lret;
		break;
	case IPPI_COMMAND_SET_DEVICE_DEFAULT:		//部品使用アドレス初期化処理要求
		bFlag = CNTDeviceInit(pHandle);
		break;
	case IPPI_COMMAND_SET_DEVICE_LOCAL:			//部品使用ローカルアドレス初期化処理要求
		bFlag = CNTLocalInit(pHandle);
		break;
	case IPPI_COMMAND_SET_DEVICE_DATA:			//部品使用アドレスモニタ値取得要求
		bFlag = CNTDataGet(pHandle);
		break;
#ifndef _LINUX
	case IPPI_COMMAND_ZOOM :
		bFlag = Zoom( pHandle );
		CNTSetupContents( pHandle ); 
		break;
#endif
	case IPPI_COMMAND_GET_CAPTION:				//表示中銘板取得要求
	case IPPI_COMMAND_GET_INPUTNO:				//入力フォーカス移動順序取得要求
	case IPPI_COMMAND_IS_TEMPIN:				//テンポラリ入力項目確認要求
	case IPPI_COMMAND_START_TEMPIN:				//テンポラリ入力対象部品設定要求
	case IPPI_COMMAND_IS_CYCLIC:				//定期発行マクロ確認要求
	case IPPI_COMMAND_DO_CYCLIC:				//定期発行マクロ実行要求
	case IPPI_COMMAND_CHECK_MOMENTARY:			//モーメンタリ動作確認要求
	case IPPI_COMMNAD_CHECK_INPUTTYPE:			//数値／文字入力方法確認要求
		break;
	default:
		break;
	}

	return bFlag;
} 

/**
 * CNTL_IPPIOnRefreshの説明 \n
 * ランメイン側からの描画要求を受け付ける。要求にあった描画処理を呼び出す。 \n
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param int			wParam	I:メッセージ番号 \n
 * @param void*			lParam	I:メッセージのパラメータ \n
 * @param void*			pResult	O:処理結果･･･変更しない \n
 *
 * @return : NONE \n
 *
 */
#ifdef _LINUX
BOOL CNT_IPPIOnRefresh(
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
		case IPPI_REFRESH_DRAW:
			bFlag = CNTDrawNormal( pHandle, wParam, lParam, pResult );
			break;
		case IPPI_REFRESH_CHANGED:
			bFlag = CNTDrawChange( pHandle, wParam, lParam, pResult );
			break;
		case IPPI_REFRESH_OVERLAP:
			bFlag = CNTDrawOverlap( pHandle, wParam, lParam, pResult );
			break;
		case IPPI_REFRESH_FLICKER_ON:
		case IPPI_REFRESH_FLICKER_OFF:
			bFlag = CNTDrawFlicker(pHandle, wParam, lParam, pResult );
			break;
	}

	return bFlag;
}

/**
 * CNT_IPPIOnEventの説明 \n
 * マルチコンテンツ部品に対するイベント要求を受け付ける。 \n
 *
 * @param void*			pHandle	I:部品ハンドル \n
 * @param int			wParam	I:メッセージ番号 \n
 * @param void*			lParam	I:メッセージのパラメータ \n
 * @param void*			pResult	O:処理結果･･･変更しない \n
 *
 * @return : NONE \n
 *
 */
#ifdef _LINUX
BOOL CNT_IPPIOnEvent(
#else
BOOL IPPIOnEvent(
#endif
	void*	pHandle,
	int		wParam,
	void*	lParam,
	void*	pResult )
{
	BOOL bFlag = 0;

	switch (wParam)
	{
	case IPPI_EVENT_SENDCMD:			// SENDCMDによる命令送信(CB/31不具合修正)
	case IPPI_EVENT_MOUSE_ON:			//タッチON要求	
		bFlag = CNTEventOn(pHandle, wParam, lParam, pResult);
		break;
	case IPPI_EVENT_MOUSE_OFF:			//タッチOFF要求
	case IPPI_EVENT_HOT_KEY:			//割付キー要求
	case IPPI_EVENT_RADIO_OFF:			//ラジオボタン排他制御要求
	case IPPI_EVENT_PRECHECK:			//入力イベント受付確認要求	
		bFlag = CNTEventPrecheck(pHandle, wParam, lParam, pResult);
		break;
	case IPPI_EVENT_FRAMECHANGE:		//フレーム切換要求
	case IPPI_EVENT_PAGECHANGE:			//画面切換要求
	case IPPI_EVENT_COMPULSIVEOFF:		//強制OFFイベント要求	
		break;
	default:
		break;
	}

	return bFlag;
}
#ifndef _LINUX
static BOOL Zoom( void* pHandle )
{
	PPANEL_MULTICONTENTS_PARTS_RUN pOrgData = NULL;							/* オリジナルデータのポインタ */
	PPANEL_MULTICONTENTS_PARTS_RUN pData 	= NULL;								/* 変換後データのポインタ */
	short nZoom 		= 0;										/* 倍率 */

	pData 	= (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyData( pHandle );		/* オリジナルデータ取得*/
	pOrgData = (PPANEL_MULTICONTENTS_PARTS_RUN)IPSSGetMyOrgData( pHandle );	/* 変換後データ取得 */
	nZoom = IPSSGetZoomScreen( pHandle );									/* 倍率取得 */

	pData->nOutlineSize = ZOOM( nZoom, pOrgData->nOutlineSize );	/* 倍率変換 */
	pData->wVScrollHeight = ZOOM( nZoom, pOrgData->wVScrollHeight );/* 倍率変換 縦スクロールボタンの高さ */
	pData->wVScrollWidth = ZOOM( nZoom, pOrgData->wVScrollWidth );	/* 倍率変換縦スクロールボタンの幅 */
	pData->wHScrollHeight = ZOOM( nZoom, pOrgData->wHScrollHeight );/* 倍率変換縦スクロールボタンの幅*/
	pData->wHScrollWidth = ZOOM( nZoom, pOrgData->wHScrollWidth );	/* 倍率変換横スクロールボタンの幅 */

	pData->nChanged = 1;											/* 更新フラグON */
	
	return TRUE;
}
#endif
