// @(h) DevLibDraw.cpp

// @(s) 
//		NSシリーズのデバイスライブラリ部品のメンバ関数群
//		本ファイルはNSシリーズRUN(テストラン、本体ラン)の
//		デバイスライブラリ部品に関する描画関数群を集めたものである。
//

// 作成     2002.09.09 (RUNﾊﾞｰｼﾞｮﾝ V3.0 S.Nakata)

// 修正履歴
// 2002.09.09 S.Nakata	新規作成

#include "partscommoninclude.h"
#include "StructDevParts.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

#ifdef _LINUX
static BOOL DrawNormal(void* pHandle,int wParam,void* lParam,	void* pResult);
#endif //_LINUX
//////////////////////////////////////////////////////////////////////////////
/**
* DrawPartsInfo関数の説明\n
*   SAP部品の描画を行なう(アドレス表示時のみ処理実施)\n
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
* @return	BOOL	TRUE：描画成功 FALSE : 描画しない
* @see	IPPIOnRefresh
* @todo 1. 2007.03.17 [NSV7] SAP改善(SAP通信設定情報表示で追加)
*/
BOOL DrawPartsInfo(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	AGSWINDOW_SYS			*agsGS=NULL;
	PPANEL_DEVPARTS_OM_RUN 	partsData = {NULL};
	PIPPI_DRAW_PARTS		pIppDraw=NULL; 
	HWND					hWnd;
	RECT					r;
	WORD					nHostID=0;
	TCHAR szDevCap[SZ_ADD_STRING],szWork[SZ_ADD_STRING];
	
	/// アドレス表示時のみ、SAP情報を表示させる。
	if(IPSSGetCaptionMode(pHandle)){

		/// パラメータチェック
		partsData = (PPANEL_DEVPARTS_OM_RUN)IPSSGetMyData( pHandle );
		if( partsData==NULL ) {
			/// 部品ポインターが存在しないためエラー（通常ありえない）
			return FALSE;
		}
		// 変化が無ければ再描画しない
		if ( partsData->bReDraw == 0 )  return FALSE;

		szDevCap[0]=0;
		pIppDraw = (IPPI_DRAW_PARTS*)lParam;
		if(pIppDraw==NULL) {
			return FALSE;
		}
		/// SAP情報表示用文字列作成
		if( IPSSGetHostName(pHandle,partsData->cPortNo, szWork) ) {
#ifdef _LINUX
			CHAR cHostName[16+1] = {0};
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szWork,
									-1, cHostName, 16+1, NULL, NULL);
			_stprintf(szDevCap,("HOST:%s\n"),cHostName);
#else /*_LINUX*/
			_stprintf(szDevCap,_T("HOST:%s\n"),szWork);			// ｺﾏﾝﾄﾞ送信先ﾎﾟｰﾄ番号からホスト名に
#endif/*_LINUX*/
		} else {
			_stprintf(szDevCap,("HOST:%s\n"),_T(""));		// ｺﾏﾝﾄﾞ送信先ﾎﾟｰﾄ番号からホスト名に
		}
		if( partsData->cPortNo != NS_PORT_A_NUM && partsData->cPortNo != NS_PORT_B_NUM ) {
			/// Serialポート以外は、ﾈｯﾄﾜｰｸ、ﾉｰﾄﾞｱﾄﾞﾚｽ表示
			_stprintf(szWork,("NET:%d\n"),partsData->cNetAddr);	// 送信先ﾈｯﾄﾜｰｸｱﾄﾞﾚｽ	
			_tcscat(szDevCap,szWork);
			_stprintf(szWork,("NODE:%d\n"),partsData->cNodeAddr);	// 送信先ﾉｰﾄﾞｱﾄﾞﾚｽ	
			_tcscat(szDevCap,szWork);
		} else {
			/// Serialポートは、ﾈｯﾄﾜｰｸ、ﾉｰﾄﾞｱﾄﾞﾚｽ非表示
			_stprintf(szWork,("NET:-\n"));	// 送信先ﾈｯﾄﾜｰｸｱﾄﾞﾚｽ	
			_tcscat(szDevCap,szWork);
			_stprintf(szWork,("NODE:-\n"));	// 送信先ﾉｰﾄﾞｱﾄﾞﾚｽ	
			_tcscat(szDevCap,szWork);
		}
		_stprintf(szWork,("UNIT:%d\n"),partsData->cUnitAddr);	// 送信先ユニットＮｏ	
		_tcscat(szDevCap,szWork);
		if(partsData->bSlaveFlag) {				// DeviceNetｽﾚｰﾌﾞがONのとき表示
			_stprintf(szWork,("DEV:%d\n"),partsData->nSlaveNodeAddr);	// DeviceNetｽﾚｰﾌﾞﾉｰﾄﾞｱﾄﾞﾚｽ
		} else {
			_stprintf(szWork,("DEV:-\n"));	// DeviceNetｽﾚｰﾌﾞﾉｰﾄﾞｱﾄﾞﾚｽ	
		}
		_tcscat(szDevCap,szWork);

		// アドレス表示関数を使用しＳＡＰ情報を表示させる
		hWnd  = pIppDraw->hWnd;
		memcpy( &r, &pIppDraw->r, sizeof(RECT) );				// グループの矩形が渡されてきているのでそれを使用する
		IPSSGenifaGetAgs( pHandle, &agsGS );
#ifdef _LINUX
		IPSSDrawAddress(hWnd,	agsGS,	&r,	szDevCap);
#else /* _LINUX */
		IPSSDrawAddress(pHandle, hWnd, agsGS, &r, szDevCap);
#endif /* _LINUX */
		/// 描画済みにする
		partsData->bReDraw = 0;
		return TRUE;
	}
	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawNormal\n
*   SAP部品の全描画を行なう(SAP描画処理は行わずフラグのみセット)\n
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
* @return	BOOL	FALSE : 描画しないのみ
* @see	IPPIOnRefresh
* @todo 1. 2007.03.17 [NSV700] SAP改善(SAP通信設定情報表示で追加)
*/
BOOL DrawNormal(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_DEVPARTS_OM_RUN 	partsData = {NULL};
	/// パラメータチェック
	partsData = (PPANEL_DEVPARTS_OM_RUN)IPSSGetMyData( pHandle );
	if( partsData==NULL ) {
		/// 部品ポインターが存在しないためエラー（通常ありえない）
		return FALSE;
	}
	/// 次回再描画実施
	partsData->bReDraw = 1;
	return FALSE;
}

//////////////////////////////////////////////////////////////////////////////
/**
 * ランからの再描画要求処理を行う関数です。 \n
 * ランから送られた各種再描画要求の処理を行う。\n
 * デバイスライブラリ部品は、描画を行わないため処理なしとする。 \n
 *
 * @param void* pHandle \n
 *         I: 部品ハンドル \n
 * @param int wParam \n
 *         I: メッセージ番号（要求コマンド） \n
 * @param void* lParam \n
 *         I: メッセージのパラメータ格納エリアのポインタ（ファイルハンドル等） \n
 * @param void* pResult \n
 *         I: 結果格納エリアのポインタ（要求コマンド毎に決まる） \n
 *
 * @return BOOL  TRUE:未処理
 *
 * @see PNLBlinkCheck(),PNLDisp(),PNLDispRect()
 * @todo 1. 2007.03.17 [NSV700] SAP改善(SAP通信設定情報表示で追加)
 */
#ifdef _LINUX
BOOL DEV_IPPIOnRefresh(
#else
BOOL IPPIOnRefresh(
#endif
	void* pHandle,	//(i)部品ハンドル
	int   wParam,	//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	long *lRet = (long *)pResult;
	*lRet = 0;		// イベントは受け付けないことを返す。従って自分の下に部品があればそちらにイベントは渡される
	BOOL bFlag = 0;

/// todo 1. 描画処理は、アドレス表示時にのみ行う。
	switch( wParam ){
	case IPPI_REFRESH_DRAW_DEVICE:		/// デバイス描画要求
		bFlag = DrawPartsInfo( pHandle, wParam, lParam, pResult );
		break;
	case IPPI_REFRESH_CHANGED:			/// 描画変更要求
		break;
	case IPPI_REFRESH_DRAW:				/// 描画要求
	case IPPI_REFRESH_OVERLAP:			/// 描画重なり要求
		bFlag = DrawNormal( pHandle, wParam, lParam, pResult );
		break;
	case IPPI_REFRESH_FLICKER_ON:		/// フリッカＯＮ要求
	case IPPI_REFRESH_FLICKER_OFF:		/// フリッカＯＦＦ要求
	default :
		break;
	}

	return bFlag;

}

