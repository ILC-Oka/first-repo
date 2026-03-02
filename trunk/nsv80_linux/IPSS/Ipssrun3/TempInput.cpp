// ============================================================================
// @(h) TempInput.cpp
/*
	テンポラリ入力部品の表示に関する設定・確認を行う関数群
*/

#include "IPSSCommonInclude.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSSetTempInput\n
* RUN共通領域のテンポラリ入力状態を設定する\n
*
* @param	void	*pHanlde		I : 部品ハンドル
* @param	short	nType			I : 設定するタイプ
*										(0=入力、1=最大値、2=最小値)
* @param	short	nMode			I : 設定するテンポラリ入力状態
*
* @return	short	-1 : パラメータ異常 \n
*					1  : 正常終了
*
* @note NSV60で新規作成
*/
short IPSSSetTempInput( void *pHandle, short nType, short nMode )
{
	PPANEL_USER_DLL		pudData;
	PPANEL_RUN_GLOBAL	pprgGlobal;

	/* パラメータチェックと共通ポインタ取得 */
	if( pHandle==NULL ){ return -1; }
	pudData = (PPANEL_USER_DLL)pHandle;

	/* テンポラリ入力状態を設定する */
#ifdef _LINUX
	pprgGlobal = pudData->getprgGlobal();
	pprgGlobal->set_nModeTemp( nType, nMode );
#else
	pprgGlobal = pudData->pprgGlobal;
	if( nType == TMPTYPE_INPUT ){
		pprgGlobal->nModeInput = nMode;
	}else if( nType == TMPTYPE_MAX ){
		pprgGlobal->nModeMax = nMode;
	}else if( nType == TMPTYPE_MIN ){
		pprgGlobal->nModeMin = nMode;
	}
#endif
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSGetTempInput\n
* RUN共通領域のテンポラリ入力状態を取得する\n
*
* @param	void	*pHanlde		I : 部品ハンドル
* @param	short	nType			I : 取得するテンポラリ入力状態
*										(0=入力、1=最大値、2=最小値)
*
* @return	int		-1  : パラメータ異常 \n
*					>=0 : 現在のテンポラリ入力状態\n
*						  (0=未設定、1=設定有・部品無、2=設定、部品共に有）
*
* @note NSV60で新規作成
*/
short IPSSGetTempInput( void *pHandle, short nType )
{
	PPANEL_USER_DLL		pudData;
	PPANEL_RUN_GLOBAL	pprgGlobal;
	short				nMode = -1;

	/* パラメータチェックと共通ポインタ取得 */
	if( pHandle==NULL ){ return -1; }
	pudData = (PPANEL_USER_DLL)pHandle;

	/* テンポラリ入力状態を取得する */
#ifdef _LINUX
	pprgGlobal = pudData->getprgGlobal();
	nMode = pprgGlobal->get_nModeTemp( nType );
#else
	pprgGlobal = pudData->pprgGlobal;
	if( nType == TMPTYPE_INPUT ){
		nMode = pprgGlobal->nModeInput;
	}else if( nType == TMPTYPE_MAX ){
		nMode = pprgGlobal->nModeMax;
	}else if( nType == TMPTYPE_MIN ){
		nMode = pprgGlobal->nModeMin;
	}
#endif
	return nMode;
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSSetTempMyData\n
* テンポラリ入力設定されているが部品が無い場合に自部品をテンポラリ入力部品の\n
* 対象とするように設定する
*
* @param	void	*pHanlde		I : 部品ハンドル
* @param	short	nType			I : 設定するテンポラリ入力状態
*										(0=入力、1=最大値、2=最小値)
*
* @return	short	-1 : パラメータ異常 \n
*					1  : 正常終了
*
* @note NSV60で新規作成
*/
short IPSSSetTempMyData( void *pHandle, short nType )
{
	PPANEL_USER_DLL		pudData;
	PPANEL_RUN_GLOBAL	pprgGlobal;

	/* パラメータチェックと共通ポインタ取得 */
	if( pHandle==NULL ){ return -1; }
	pudData = (PPANEL_USER_DLL)pHandle;

	IPSSSetTempInput( pHandle, nType, TMPIN_PARTS );
#ifdef _LINUX
	pprgGlobal = pudData->getprgGlobal();
	pprgGlobal->set_TempPanelData( nType, pudData->getpdData() );
#else
	pprgGlobal = pudData->pprgGlobal;
	if( nType == TMPTYPE_INPUT ){
		pprgGlobal->ppdTempStr = pudData->ppdData;
	}else if( nType == TMPTYPE_MAX ){
		pprgGlobal->ppdTempMax = pudData->ppdData;
	}else if( nType == TMPTYPE_MIN ){
		pprgGlobal->ppdTempMin = pudData->ppdData;
	}
#endif
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSSetTempChange\n
* RUN共通領域のテンポラリ入力状態に変化があったことを示すフラグを設定する\n
*
* @param	void	*pHanlde		I : 部品ハンドル
* @param	short	nChg			I : 入力変化\n
*										（0=変化無し, 1=表示開始, 2=入力開始、\n
*										  3=表示終了, 4=ﾃﾝﾎﾟﾗﾘ開始 ）
*
* @return	short	-1 : パラメータ異常 \n
*					1  : 正常終了
*
* @note NSV60で新規作成
*/
short IPSSSetTempChange( void *pHandle, short nChg )
{
	PPANEL_USER_DLL		pudData;
	PPANEL_RUN_GLOBAL	pprgGlobal;

	/* パラメータチェックと共通ポインタ取得 */
	if( pHandle==NULL ){ return -1; }
	pudData = (PPANEL_USER_DLL)pHandle;

	/* テンポラリ入力中文字列の変化状態を設定する */
#ifdef _LINUX
	pprgGlobal = pudData->getprgGlobal();
	pprgGlobal->set_nTmpChange( nChg );
#else
	pprgGlobal = pudData->pprgGlobal;
	pprgGlobal->nTmpChange = nChg;
#endif
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSGetTempChange\n
* RUN共通領域のテンポラリ入力状態の変化有無を取得する\n
*
* @param	void	*pHanlde		I : 部品ハンドル
*
* @return	short	-1  : パラメータ異常 \n
*					>=0 : 変更有無（0=変化無し、1-4=変化有り）
*
* @note NSV60で新規作成
*/
short IPSSGetTempChange( void *pHandle )
{
	PPANEL_USER_DLL		pudData;
	PPANEL_RUN_GLOBAL	pprgGlobal;

	/* パラメータチェックと共通ポインタ取得 */
	if( pHandle==NULL ){ return -1; }
	pudData = (PPANEL_USER_DLL)pHandle;

	/* テンポラリ入力中文字列の変化状態を返す */
#ifdef _LINUX
	pprgGlobal = pudData->getprgGlobal();
	return pprgGlobal->get_nTmpChange();
#else
	pprgGlobal = pudData->pprgGlobal;
	return pprgGlobal->nTmpChange;
#endif
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSSetTempStr\n
* テンポラリ入力元の文字列を設定する\n
*
* @param	void	*pHanlde		I : 部品ハンドル
* @param	TCHAR	*pszInput		I : 入力元のモニタ値
* @param	TCHAR	*pszMax			I : 入力元の最大値（数値のみ）
* @param	TCHAR	*pszMin			I : 入力元の最小値（数値のみ）
* @param	short	nEchoBack		I : パスワード表示設定(*ｴｺｰﾊﾞｯｸ)
*
* @return	short	-1 : パラメータ異常 \n
*					1  : 正常終了
*
* @note NSV60で新規作成
*/
short IPSSSetTempStr(
	void	*pHandle,
	TCHAR	*pszOrg,
	TCHAR	*pszMax,
	TCHAR	*pszMin,
	short	nEchoBack )
{
	PPANEL_USER_DLL		pudData;
	PPANEL_RUN_GLOBAL	pprgGlobal;

	/* パラメータチェックと共通ポインタ取得 */
	if( pHandle==NULL ){ return -1; }
	pudData = (PPANEL_USER_DLL)pHandle;

	/* テンポラリ入力部品用の文字列情報を設定する */
#ifdef _LINUX
	TCHAR szWork[1]={0};
	if( pszMax == NULL ){ pszMax = szWork; }
	if( pszMin == NULL ){ pszMin = szWork; }
	pprgGlobal = pudData->getprgGlobal();
	pprgGlobal->set_szTempStr( TMPTYPE_INPUT, pszOrg );		/* 入力元 */
	pprgGlobal->set_szTempStr( TMPTYPE_MAX,   pszMax );		/* 入力最大値 */
	pprgGlobal->set_szTempStr( TMPTYPE_MIN,   pszMin );		/* 入力最小値 */
	pprgGlobal->set_nEchoBack( nEchoBack );					/* *ｴｺｰﾊﾞｯｸ有無 */
#else
	pprgGlobal = pudData->pprgGlobal;
	if( pszOrg ){
		_tcscpy( pprgGlobal->szTempOrg, pszOrg );
	}
	if( pszMax ){
		_tcscpy( pprgGlobal->szTempMax, pszMax );
	}else{
		pprgGlobal->szTempMax[0] = 0x00;
	}
	if( pszMin ){
		_tcscpy( pprgGlobal->szTempMin, pszMin );
	}else{
		pprgGlobal->szTempMin[0] = 0x00;
	}
	pprgGlobal->nEchoBack = nEchoBack;
#endif
	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSGetTempStr\n
* テンポラリ入力部品に表示する文字列を取得する\n
*
* @param	void	*pHanlde		I : 部品ハンドル
* @param	short	nType			I : 表示内容
*										(0=入力、1=最大値、2=最小値、3=入力中文字列)
* @param	TCHAR	*pszString		O : 取得する文字列をコピーするポインタ
* @param	WCHAR	*pwCursor		O : 入力中文字列取得時にカーソル位置を返す
* @param	short	*pnEchoBack		O : 入力中文字列取得時にエコーバック有無を返す
*
* @return	short	-1 : パラメータ異常 \n
*					1  : 正常終了
*
* @note NSV60で新規作成
*/
short IPSSGetTempStr( void *pHandle, short nType, TCHAR *pszString, WORD *pwCursor, short *pnEchoBack )
{
	PPANEL_USER_DLL		pudData;
	PPANEL_RUN_GLOBAL	pprgGlobal;
	TCHAR				*pszTempStr;

	/* パラメータチェックと共通ポインタ取得 */
	if( (pHandle==NULL) || (pszString==NULL) ){ return -1; }
	pudData = (PPANEL_USER_DLL)pHandle;

	/* テンポラリ入力部品用の文字列情報を取得する */
#ifdef _LINUX
	pprgGlobal = pudData->getprgGlobal();
	if( nType == 4 ){
		pszTempStr = pprgGlobal->get_szTempInput();
	}else{
		pszTempStr = pprgGlobal->get_szTempStr( nType );
	}
	if( pszTempStr ){	/* 入力中文字列 */
		_tcscpy( pszString, pszTempStr );
	}else{
		*pszString = NULL;
	}
	if( pwCursor ){		/* ｶｰｿﾙ位置 */
		*pwCursor = pprgGlobal->get_wCursor();
	}
	if( pnEchoBack ){	/* ｴｺｰﾊﾞｯｸ有無 */
		*pnEchoBack = pprgGlobal->get_nEchoBack();
	}
#else
	pprgGlobal = pudData->pprgGlobal;
	if( nType == TMPTYPE_INPUT ){
		_tcscpy( pszString, pprgGlobal->szTempOrg );
	}else if( nType == TMPTYPE_MAX ){
		_tcscpy( pszString, pprgGlobal->szTempMax );
	}else if( nType == TMPTYPE_MIN ){
		_tcscpy( pszString, pprgGlobal->szTempMin );
	}else if( nType == 4 ){
		_tcscpy( pszString, pprgGlobal->szTempInput );
	}
	if( pwCursor ){
		*pwCursor = pprgGlobal->wCursor;
	}
	if( pnEchoBack ){	/* ｴｺｰﾊﾞｯｸ有無 */
		*pnEchoBack = pprgGlobal->nEchoBack;
	}
#endif

	return 1;
}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSSetTempCursor\n
* テンポラリ入力部品用に自分のpprwGlobalにｶｰｿﾙ位置を設定する\n
*
* @param	void	*pHanlde		I : 部品ハンドル
* @param	WORD	wCursor			I : カーソル位置
*
* @return	無し\n
*
* @note NSV60で新規作成
*/
void IPSSSetTempCursor( void *pHandle, WORD wCursor )
{
	PPANEL_USER_DLL		pudData;
	PPANEL_RUN_WINDOW	pprwGlobal;

	/* パラメータチェックと共通ポインタ取得 */
	if( pHandle==NULL ){ return; }
	pudData = (PPANEL_USER_DLL)pHandle;
#ifdef _LINUX
	pprwGlobal = ((PANEL_USER_DLL*)pHandle)->getprwGlobal();
	pprwGlobal->setcursorpos(wCursor);
#else
	pprwGlobal = ((PANEL_USER_DLL*)pHandle)->pprwGlobal;
	pprwGlobal->wCursorPos = wCursor;
#endif
	return;
}

//////////////////////////////////////////////////////////////////////////////
/**
* PNLCheckTempData\n
* 画面上の部品に対してテンポラリ入力を受付けるか問い掛ける。入力を受付ける部品で
* あれば、ステータスを入力開始にする。\n
*
* @param	PPANEL_DATA ppdOrg				I : 部品データ
* @param	PPANEL_RUN_GLOBAL pprgGlobal	I : RUN共通情報
* @param	PPANEL_RUN_WINDOW pprwGlobal	I : RUNウィンドウ毎共通情報
* @param	int nType						I : 検索対象テンポラリ部品タイプ\n
*											(1:ﾃﾝﾎﾟﾗﾘ入力,2:入力上限値表示,3:入力下限値表示)
*
* @return	short	  0  : 見つからなかった\n
*					≠0:0 0 0 \n
*						↑↑↑1:ﾃﾝﾎﾟﾗﾘｰ入力部品が見つかった\n
*						｜ +--2:入力上限値表示部品が見つかった\n
*					     +----4:入力下限値表示部品が見つかった\n
*
* @see IPSSSerchTempInput
* @note NSV60で新規作成
* @todo 1. 2005.06.23 [V624]V620見直し作業中に発見された不具合(ﾌﾚｰﾑﾍﾟｰｼﾞが不正の場合不正ｱｸｾｽしてしまう)
*/
int WINAPI PNLCheckTempData( PPANEL_DATA ppdOrg, PPANEL_RUN_GLOBAL pprgGlobal,
							PPANEL_RUN_WINDOW pprwGlobal, int nType)
{
	PANEL_USER_DLL pudData;
	long lRet;
	BOOL bRet;
	PANEL_CONTENTS pnlContents;                 //  動画毎の実データポインタ 
	PPANEL_FRAME_RUN ppnlFrameRun;              //  フレーム動画データ 
	PPANEL_DATA *pppdTemp;
	int i;
	int iMax;
	WORD wPage;	/* int wPage */					///[NSV6.261] ﾌﾚｰﾑﾍﾟｰｼﾞ取得関数のｴﾗｰｺｰﾄﾞが0xFFFF.
												///			  ﾌﾚｰﾑﾍﾟｰｼﾞ範囲外ﾁｪｯｸをWORD型で統一するため,WORD型に変更する 2005.10.03
	int nRet=0;

#ifdef _LINUX
	pudData.setprwGlobal(pprwGlobal);
	pudData.setprgGlobal(pprgGlobal);
	pudData.setpdData(ppdOrg);
	pudData.setpppdPage(pprwGlobal->getpdpage());
#else
	pudData.pprwGlobal = pprwGlobal;
	pudData.pprgGlobal = pprgGlobal;
	pudData.ppdData = ppdOrg;
	pudData.pppdPage = pprwGlobal->pppdPage;
#endif
	//	各部品毎にデータセット
    pnlContents = ppdOrg->pnlContents;          //  動画毎の実データポインタ 
	switch(ppdOrg->wType){
	case ACT_TABLE:				//  表動画 
	case ACT_USER:				//  ユーザ定義動画 
	case ACT_TABLE_USER:		//  表USER動画 
		break;
	case ACT_FRAME:				//  フレーム動画 
		ppnlFrameRun = pnlContents.ppnlFrameRun;
		//	表示ページ番号取得
		wPage = PNLGetFramePage(ppdOrg,pprwGlobal,0);
		if( wPage == 0xFFFF ){ break; }
		if( wPage >= ppnlFrameRun->wPageMax ) { break; };		// todo 1. ﾌﾚｰﾑﾍﾟｰｼﾞ範囲検査追加
		//	フレーム内部の部品
		iMax = (int)ppnlFrameRun->pwActNumInPage[wPage];
		pppdTemp = ppnlFrameRun->ppppnldataCell[wPage];
		if ( pppdTemp == NULL ){	//♪
			break;
		}
		//	再帰呼出をする
		for ( i = 0 ; i < iMax ; i++ ){
			if ( pppdTemp[i] == NULL )
				break;
			nRet = PNLCheckTempData(pppdTemp[i], pprgGlobal, pprwGlobal, nType);
			if(nRet){
				break;
			}
		}
		break;

	case ACT_RECT:		// 矩形
	case ACT_OVAL:		// 円
	case ACT_LINE:		// 直線
	case ACT_POLY:		// 多角形
	case ACT_PIE:		// 扇形
	case ACT_ARC:		// 円弧
	case ACT_LINES:		// 連続直線
	case ACT_ALLOW:		// NSV62:矢印図形
	case ACT_GROUP:		// Group
		break;
	default:
		i = ppdOrg->ulSizeOfData;	// ここにDLL index no.がセットされている
#ifdef _LINUX
		if( pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnCommand != NULL ){
#else
		if( pprgGlobal->pppdiDll[i].procIppiOnCommand != NULL ){
#endif
				lRet = 0;
				/// 部品にテンポラリ入力か問いかける
#ifdef _LINUX
				bRet = pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnCommand(
											&pudData, IPPI_COMMAND_IS_TEMPIN, NULL, &lRet);
#else
				bRet = pprgGlobal->pppdiDll[i].procIppiOnCommand (
											&pudData, IPPI_COMMAND_IS_TEMPIN, NULL, &lRet);
#endif
				if( !bRet && (nType == lRet) ) {
					/// その部品をテンポラリ入力開始にする
#ifdef _LINUX
					bRet = pprgGlobal->getpartsdllinfoaddr(i)->procIppiOnCommand(
												&pudData, IPPI_COMMAND_START_TEMPIN, NULL, &lRet);
#else
					bRet = pprgGlobal->pppdiDll[i].procIppiOnCommand (
												&pudData, IPPI_COMMAND_START_TEMPIN, NULL, &lRet);
#endif
					if( !bRet ) {
#ifdef _LINUX
						if( nType==1 ) {
							nRet=1;
						} else if( nType==2 ) {
							nRet=2;
						} else if( nType==3 ) {
							nRet=4;
						}
						pprgGlobal->set_nModeTemp(nType,2);	// ｽﾃｰﾀｽを入力開始に変更
						pprgGlobal->set_TempPanelData(nType,ppdOrg);// 部品ﾎﾟｲﾝﾀｾｯﾄ
#else
						if( nType==1 ) {
							nRet=1;
							pprgGlobal->nModeInput=2;	// ｽﾃｰﾀｽを入力開始に変更
							pprgGlobal->ppdTempStr=ppdOrg;// 部品ﾎﾟｲﾝﾀｾｯﾄ
						} else if( nType==2 ) {
							nRet=2;
							pprgGlobal->nModeMax=2;		// ｽﾃｰﾀｽを入力開始に変更
							pprgGlobal->ppdTempMax=ppdOrg;// 部品ﾎﾟｲﾝﾀｾｯﾄ
						} else if( nType==3 ) {
							nRet=4;
							pprgGlobal->nModeMin=2;		// ｽﾃｰﾀｽを入力開始に変更
							pprgGlobal->ppdTempMin=ppdOrg;// 部品ﾎﾟｲﾝﾀｾｯﾄ
						}
#endif
					}
				}
		}
		break;
	}

	return(nRet);

}

//////////////////////////////////////////////////////////////////////////////
/**
* IPSSSerchTempInput\n
* テンポラリ入力表示の対象となる部品を検索してRUN共通メモリに\n
* 発見した部品の部品ヘッダポインタ（PPANEL_DATA）を設定する\n
*
* @param	void	*pHanlde		I : 部品ハンドル
*
* @return	short	-1 : パラメータ異常 \n
*					0  : 見つからなかった\n
*					≠0:0 0 0\n
*						↑↑↑1:ﾃﾝﾎﾟﾗﾘｰ入力部品が見つかった\n
*						｜ +--2:入力上限値表示部品が見つかった\n
*					     +----4:入力下限値表示部品が見つかった\n
*
* @note NSV60で新規作成
*/
short IPSSSerchTempInput( void *pHandle )
{
	if( !pHandle ) {
		return (-1);
	}
	PPANEL_USER_DLL ppudData = (PPANEL_USER_DLL)pHandle;
#ifdef _LINUX	
	PPANEL_RUN_GLOBAL pprgGlobal = (PPANEL_RUN_GLOBAL)ppudData->getprgGlobal();
#else
	PPANEL_RUN_GLOBAL pprgGlobal = (PPANEL_RUN_GLOBAL)ppudData->pprgGlobal;
#endif
	PPANEL_RUN_WINDOW pprwGlobal = NULL;
	HWND	hWnd;
	int		i,j,nChk,nWcnt;
	short	nRet=0;
	PPANEL_DATA *pppdTemp;
	
	if(!pprgGlobal) {
		return(-1);
	}
	
	nChk = 0;
#ifdef _LINUX	
	if( pprgGlobal->get_nModeTemp(1)==1) {nChk++;}
	if( pprgGlobal->get_nModeTemp(2)==1) {nChk++;}
	if( pprgGlobal->get_nModeTemp(3)==1) {nChk++;}
	pprwGlobal = pprgGlobal->getrunwindow();
#else
	if( pprgGlobal->nModeInput==1) {nChk++;}
	if( pprgGlobal->nModeMax==1) {nChk++;}
	if( pprgGlobal->nModeMin==1) {nChk++;}
	pprwGlobal = pprgGlobal->pprwGlobal;
#endif
	if(!pprwGlobal) {
		return(-1);
	}
	/// 最前面のｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ取得
#ifdef _LINUX	
//================================================================
// [NSv3 Porting] Resolved Plano-401
//================================================================
#ifndef _LINUX
	hWnd=GetWindow(pprwGlobal->getwnd(),GW_CHILD);
#else
	hWnd = GetForegroundWindow();
#endif/*_LINUX*/
	if( !hWnd ) {
		return (0);					// 見つからない
	}
#else
	/// TEST-RUNは、ﾎﾟｯﾌﾟｱｯﾌﾟｳｨﾝﾄﾞｳとしてCreateしているためGetWindow関数使えない...
	hWnd=GetForegroundWindow();		// 最前面のｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ取得
	if( hWnd ) {
		BOOL bFind=FALSE;
		for(nWcnt=pprgGlobal->nMaxOpen-1;nWcnt>=0;nWcnt--){
			if( pprgGlobal->pprwGlobalTb[nWcnt] && 
			    pprgGlobal->pprwGlobalTb[nWcnt]->hWnd == hWnd) {
			    bFind=TRUE;
			    break;
			}
		}
		if( !bFind ) { hWnd = NULL; }
	}
	if( !hWnd ) {
		/// 見つからない場合は、ﾃｰﾌﾞﾙ最後のもので存在する画面のﾊﾝﾄﾞﾙを返す
		for(nWcnt=pprgGlobal->nMaxOpen-1;nWcnt>=0;nWcnt--){
			if(pprgGlobal->pprwGlobalTb[nWcnt]){
				hWnd = pprgGlobal->pprwGlobalTb[nWcnt]->hWnd;
				break;
			}
		}
		if( !hWnd ) {
			return (0);				// それでも見つからない
		}
	}
#endif
	/// 開いているｳｨﾝﾄﾞｳにﾃﾝﾎﾟﾗﾘ入力関連部品があるか調べる
#ifdef _LINUX
	for(i = 0; i < pprgGlobal->getmaxopen(); i++){
		if( pprgGlobal->getchildrunwindow(i) && 
		    pprgGlobal->getchildrunwindow(i)->getwnd()->win == hWnd->win) {
			pprwGlobal = pprgGlobal->getchildrunwindow(i);		// 該当PPRWGLOBAL構造体のﾎﾟｲﾝﾀを取得
			pppdTemp = pprwGlobal->getpdpage();
#else
	for(i = 0; i < pprgGlobal->nMaxOpen; i++){
		if( pprgGlobal->pprwGlobalTb[i] && 
		    pprgGlobal->pprwGlobalTb[i]->hWnd == hWnd) {
			pprwGlobal = pprgGlobal->pprwGlobalTb[i];
			pppdTemp = pprwGlobal->pppdPage;
#endif
			if ( pppdTemp  ) {
#ifdef _LINUX		    
				for ( j = 0 ; j < (int)pprwGlobal->getpfgpage()->nTotalAct ; j++ ){
#else
				for ( j = 0 ; j < (int)pprwGlobal->ppfhPage->nTotalAct ; j++ ){
#endif
					/* 部品情報が無い場合には処理しない */
					if ( pppdTemp[j] == NULL ){
						break;
					}
#ifdef _LINUX		    
					if( pprgGlobal->get_nModeTemp(1)==1 ) {	// ﾃﾝﾎﾟﾗﾘ入力の検索
						nRet|=PNLCheckTempData( pppdTemp[j], pprgGlobal, pprwGlobal, 1);
					}
					if( pprgGlobal->get_nModeTemp(2)==1 ) {	// 入力上限値表示の検索
						nRet|=PNLCheckTempData( pppdTemp[j], pprgGlobal, pprwGlobal, 2);
					}
					if( pprgGlobal->get_nModeTemp(3)==1 ) {	// 入力下限値表示の検索
						nRet|=PNLCheckTempData( pppdTemp[j], pprgGlobal, pprwGlobal, 3);
					}
#else
					if( pprgGlobal->nModeInput==1 ) {		// ﾃﾝﾎﾟﾗﾘ入力の検索
						nRet|=PNLCheckTempData( pppdTemp[j], pprgGlobal, pprwGlobal, 1);
					}
					if( pprgGlobal->nModeMax==1 ) {			// 入力上限値表示の検索
						nRet|=PNLCheckTempData( pppdTemp[j], pprgGlobal, pprwGlobal, 2);
					}
					if( pprgGlobal->nModeMin==1 ) {			// 入力下限値表示の検索
						nRet|=PNLCheckTempData( pppdTemp[j], pprgGlobal, pprwGlobal, 3);
					}
#endif
					if( nChk==3 && nRet == 7) {				// 全て見つかった
						return (nRet);
					}
					else if (nChk==2 && (nRet==3 || nRet==5 || nRet==6) ) {
						return (nRet);
					}
					else if (nChk==1 && (nRet==1 || nRet==2 || nRet==4) ) {
						return (nRet);
					}
				}
			}
			/// 一つ前にｳｨﾝﾄﾞｳﾊﾝﾄﾞﾙ取得
			if( i==0 ) {						// ﾍﾞｰｽなら終了
				break;
			}
#ifdef _LINUX
//================================================================
// [NSv3 Porting] Resolved Plano-401
// Assigned null since GetWindow returns NULL for GW_HWNDPREV
//================================================================
#ifndef _LINUX
			hWnd=GetWindow(hWnd,GW_HWNDPREV);
#else
			hWnd=NULL;
#endif/*_LINUX*/
			if( !hWnd ) {
				break;
			}
#else
			hWnd = NULL;
			for(nWcnt=i-1;nWcnt>=0;nWcnt--){
				if(pprgGlobal->pprwGlobalTb[nWcnt]){
					hWnd = pprgGlobal->pprwGlobalTb[nWcnt]->hWnd;
					break;
				}
			}
			if( !hWnd ) {
				break;
			}
#endif
			i=-1;							// 最初から検索
		}
	}
	return(nRet);
}

///////////////////////////////////////////////////////////////////////////////
/**
* IPSSCheckTempFrame\n
* 表示対象のﾃﾝﾎﾟﾗﾘ入力部品が入っていないﾌﾚｰﾑの数値・文字から初期化設定\n
* された場合はｸﾘｯﾌﾟにより表示が反映され無いので描画しない（変化の描画まで待つ）\n
*
* @param	void	*pHanlde		I : 部品ハンドル
*
* @return	short	1 : 描画しない場合 \n
*					0 : 描画する場合\n
*
* @note NSV60で新規作成
*/
short IPSSCheckTempFrame( void *pHandle ){

	PPANEL_USER_DLL ppudData;
	PPANEL_RUN_GLOBAL pprgGlobal;
	PPANEL_RUN_WINDOW pprwGlobal;
	rect *pClipFrame;
	rect rTemp;
	RECT rMyFrame;

	ppudData = (PPANEL_USER_DLL)pHandle;
#ifdef _LINUX	
	pprgGlobal = (PPANEL_RUN_GLOBAL)ppudData->getprgGlobal();
	pprwGlobal = pprgGlobal->getrunwindow();
	pClipFrame = pprwGlobal->getclipframe();
#else
	pprgGlobal = (PPANEL_RUN_GLOBAL)ppudData->pprgGlobal;
	pprwGlobal = pprgGlobal->pprwGlobal;
	pClipFrame = pprwGlobal->clipFrame;
#endif

	/* クリップフレームが無ければ描画する */
	if( pClipFrame == NULL ){ return 0; }

	/* 自部品のフレームを取得して比較する */
	IPSSGetMyFrame( pHandle, &rMyFrame );
	PNLRect2GenRect( &rMyFrame, &rTemp );
	if( memcmp(pClipFrame, &rTemp, sizeof(rect)) ){
		/* 違う時は描画しない */
		return 1;
	}else{
		/* 同じ時は描画する */
		return 0;
	}
}

