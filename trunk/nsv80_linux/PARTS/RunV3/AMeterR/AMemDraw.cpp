// @(h) AMemDraw.cpp

// @(s) 
//		レベル表示部品のﾒﾝﾊﾞ関数群
//		本ファイルはINTAPANEL RUNの
//		レベル表示部品に関する描画関数群を集めたものである。
//

// 作成     1999.02.23 (清水剛)

#include "partscommoninclude.h"
#include "AnalogMeter.h"

#ifdef DMALLOC
#include "dmalloc.h"
#endif

//////////////////////////////////////////////////////////////////////////////
// 関数型宣言
void GenifaDrawAMeter( LPVOID pHandle, LPVOID pGenifa, _rect *pRect, LPVOID pData );

#ifdef _LINUX
static BOOL DrawNormal ( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL DrawChange ( void* pHandle, int wParam, void* lParam, void* pResult);
static BOOL DrawOverlap( void* pHandle, int wParam, void* lParam, void* pResult);
#endif //_LINUX


//////////////////////////////////////////////////////////////////////////////
/**
* ANA_IPPIOnRefreshの説明\n
*   アナログメータ部品の描画処理\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	表示処理実行   : FALSE\n
*					表示処理未実行 : TURE
*/
#ifdef _LINUX
BOOL ANA_IPPIOnRefresh(
#else
BOOL IPPIOnRefresh(
#endif
	void* pHandle,	//(i)部品ハンドル
	int   wParam,
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	BOOL bFlag = FALSE;

	switch( wParam ){
		case IPPI_REFRESH_DRAW:
			bFlag = DrawNormal( pHandle, wParam, lParam, pResult );
			break;

		case IPPI_REFRESH_CHANGED:
			bFlag = DrawChange( pHandle, wParam, lParam, pResult );
			break;

		case IPPI_REFRESH_OVERLAP:
			bFlag = DrawOverlap( pHandle, wParam, lParam, pResult );
			break;

		case IPPI_REFRESH_FLICKER_ON:
		case IPPI_REFRESH_FLICKER_OFF:
			{
				AGSWINDOW_SYS		*agsGS = NULL;
				PPANEL_AMETER_RUN	pData;
				short				nBlink=0;
				RECT				rFrame;
				RECT				rBounds;
				RECT				rInside;

				pData = (PPANEL_AMETER_RUN)IPSSGetMyData( pHandle );

				//  NSV5:制御フラグＢ接対応
				if ( IPSSIsCtrlFlag(&pData->numrCtrlDisp,pData->nIndirectDisp) == 0 ){
					break;
				}

				/* [NSV700] 2007.01.26 反転色フリッカ以外は無処理 */
				if( IPSSGetFlickerType( pHandle, pData->nBlink ) != FLICKER_REVERSECOLOR ){
					break;
				}
				// フリッカータイミング指定の場合のチェック
				IPSSIsNumrData( &pData->numrBlink, (LPVOID)&nBlink );
				if ( nBlink == 0 ) break;
				int iRet = 1;
				if(pData->szLibName[0]){
					iRet = IPSSCallUserDllFunc(pHandle,
						(wParam==IPPI_REFRESH_FLICKER_ON)? IPPI_DLL_FLICKER_ON:IPPI_DLL_FLICKER_OFF,
						(LPTSTR)pData->szLibName,0);// Y.Tsuji 95対応
				}
				if( iRet != 1 )	break;


				// フリッカ処理
				IPSSGenifaGetAgs( pHandle, &agsGS );
				IPSSGetMyRect ( pHandle, &rBounds );
				IPSSGetMyFrame( pHandle, &rFrame );
				IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, NULL, &rBounds, &rInside, IPSS_RECT1,
									 -1, -1, pData->nLineSize, -1, -1, pData->bLineOut-1 );
				IPSSDispFlicker( pHandle, agsGS, &rBounds, &rInside, &rFrame,  0, pData->nBlink );

				// フリッカON/OFF中フラグ設定
				if ( wParam == IPPI_REFRESH_FLICKER_ON )
					pData->bBlinkOn = TRUE;
				else
					pData->bBlinkOn = FALSE;
				bFlag = TRUE;
			}
			break;

	}

	return bFlag;
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（レベル表示：描画）
//
// 機能		:	描画データチェック
//
// 返り値	:	表示   : FALSE
//				非表示 : TRUE
//
// 機能説明	:	描画用アドレスの有効／無効をチェックする
//
static BOOL DrawCheck(
	PPANEL_AMETER_RUN	pData )		//(i)部品情報
{
	// IPSSIsNumrValid･･･戻り値０ならデータ値無効で非表示

	if ( IPSSIsNumrValid(&pData->numrMonita) == 0 )		return TRUE;
	if ( IPSSIsNumrValid(&pData->numrRngMax) == 0 )		return TRUE;
	if ( IPSSIsNumrValid(&pData->numrRngBrd1) == 0 )	return TRUE;
	if ( IPSSIsNumrValid(&pData->numrRngBrd2) == 0 )	return TRUE;
	if ( IPSSIsNumrValid(&pData->numrRngMin) == 0 )		return TRUE;
	if ( IPSSIsNumrValid(&pData->numrRngCol1) == 0 )	return TRUE;
	if ( IPSSIsNumrValid(&pData->numrRngCol2) == 0 )	return TRUE;
	if ( IPSSIsNumrValid(&pData->numrRngCol3) == 0 )	return TRUE;
	if ( IPSSIsNumrValid(&pData->numrBackCol) == 0 )	return TRUE;
	if ( pData->nBlink>0 && IPSSIsNumrValid(&pData->numrBlink) == 0 )		return TRUE;
	if ( IPSSIsNumrValid(&pData->numrOnOff) == 0 )		return TRUE;
	if ( IPSSIsNumrValid(&pData->numrCtrlDisp) == 0 )	return TRUE;

	return( FALSE );
}

//////////////////////////////////////////////////////////////////////////////
//
// 分類		:	ラン（レベル表示：描画）
//
// 機能		:	再描画処理
//
// 返り値	:	表示   : FALSE
//				非表示 : TRUE
//
// 機能説明	:	実際に部品の描画処理を行う
//
static BOOL DrawParts(
	void*			pHandle,	//(i)部品ハンドル
	int				wParam,
	void*			lParam,	//(i)メッセージのパラメータ格納エリア
	PPANEL_AMETER_RUN pData)	//(o)結果格納エリア
{
	AGSWINDOW_SYS		*agsGS;
	PIPPI_DRAW_PARTS	pIppDraw; 
	HWND				hWnd;
	RECT				r;
	_rect				gr;
	short				nOnOff;
	RECT				rFrame, rInside;

	// IPSS関数用
	RECT	ri;
	short	nBack,nLT,nRB,nLine;

	/* APT20-495 背景用の円がはみ出す件対応 2002.03.20 T.Shimizu */
	BOOL				bClip;
	RECT				rDummy;
	rect				rOrgClip;

	ASSERT(lParam != NULL);

	pIppDraw = (IPPI_DRAW_PARTS*)lParam;
	
	// データ設定
	hWnd  = pIppDraw->hWnd;
	memcpy( &r, &pIppDraw->r, sizeof(RECT) );

	// Genifa 描画情報取得、一時保存
	IPSSGenifaGetAgs( pHandle, &agsGS );

	int iRet = 1;
	if(pData->szLibName[0]){
		iRet = IPSSCallUserDllFunc(pHandle,IPPI_DLL_REFRESH,(LPTSTR)pData->szLibName,wParam);// Y.Tsuji 95対応
	}
	// デフォルトの処理
	if( iRet == 1 ){
		if( wParam == IPPI_REFRESH_CHANGED ){
			/* フレーム内のクリップ処理はここで実施する */
			IPSSGetMyFrame( pHandle, &rFrame );
			IPSSDispClip( pHandle, agsGS, &rFrame );
		}

		// 描画設定（枠）
		IPSSIsNumrData( &pData->numrOnOff, (LPVOID)&nOnOff );
		if ( nOnOff ){
			nLT   = pData->nLineRBCol;
			nRB   = pData->nLineLTCol;
		}
		else{
			nLT   = pData->nLineLTCol;
			nRB   = pData->nLineRBCol;
		}
		// 描画設定（縁）
		nLine = pData->nLineOutCol;
		// 描画設定（背景）
		if ( pData->nDraw == FALSE ) nBack = NOFILL;
		else						 IPSSIsNumrData( &pData->numrBackCol, (LPVOID)&nBack );
		if ( pData->nLineSize == 0 )    nLT = nRB = NOLINE;
		if ( pData->bLineOut == FALSE ) nLine = NOLINE;

		//	描画実行
		/* モニタ値変更のみの場合は枠内側のみ再描画 2000.07.07 */
		if(wParam == IPPI_REFRESH_CHANGED && pData->nDrawInside && pData->bDisp){
#ifdef _LINUX
			// OFFスクリーン設定 2000.10.18
			/* 内側のみロックする */
			IPSSDrawBox( pHandle, hWnd, NULL, &r, &ri, IPSS_RECT1,
					 nBack, -1, pData->nLineSize, nLT, nRB, nLine );
			GsLockDctx( agsGS, 1, ri.left, ri.top, ri.right-ri.left, ri.bottom-ri.top );
#endif
			IPSSDrawBox( pHandle, hWnd, agsGS, &r, &ri, (short)(IPSS_RECT1 | IPSS_INSIDE_ONLY),
					 nBack, -1, pData->nLineSize, nLT, nRB, nLine );
		} else {
#ifdef _LINUX
			// OFFスクリーン設定 2000.10.18
			GsLockDctx( agsGS, 1, r.left, r.top, r.right-r.left, r.bottom-r.top );
#endif
			IPSSDrawBox( pHandle, hWnd, agsGS, &r, &ri, IPSS_RECT1,
					 nBack, -1, pData->nLineSize, nLT, nRB, nLine );
		}
//		set_rect( &gr, (short)ri.left, (short)ri.top, (short)ri.right, (short)ri.bottom );
//		set_rect( &gr, (short)ri.left, (short)ri.top, (short)ri.right-1, (short)ri.bottom-1 );
		set_rect( &gr, (short)ri.left+1, (short)ri.top+1, (short)ri.right-1, (short)ri.bottom-1 );//2009.02.02 kajikawa 上と左の枠の縁取りが消えるため修正
		/* 内側の縁取りにかからないようにする 2000.11.30 */
		if ( pData->nLineSize ){
			gr.Xmin += 1;
			gr.Ymin += 1;
		}
		//==============================================================
		//  [NSV3 Porting] : 11189 error resolved changes
		//==============================================================
#ifdef _LINUX	//NSV3 porting : defect 11189  border defect considering changes in IPSS drawbox and draw rect;
		else{
			gr.Xmin += 1;
			gr.Ymin += 1;

			gr.Xmax -= 1;
			gr.Ymax -= 1;
		}
#endif
		/* APT20-495 背景用の円がはみ出す件対応 2002.04.01 T.Shimizu */
		SetRect( &rDummy, gr.Xmin, gr.Ymin, gr.Xmax, gr.Ymax );
		bClip = IPSSStartClip(pHandle,agsGS,&rDummy,&rOrgClip); 

		// レベル表示描画
		GenifaDrawAMeter( pHandle, agsGS, &gr, pData );

		/* APT20-495 背景用の円がはみ出す件対応 2002.04.01 T.Shimizu */
		if( bClip ){
			clip_rect( agsGS, &rOrgClip );
		}

 		if(IPSSGetCaptionMode(pHandle)){
			TCHAR szString[257*2], szNum[40*2];// Y.Tsuji 95対応
			IPSS_CAPTION pCaption;
			pCaption.nCaptionAttrH = 1;
			pCaption.nCaptionOfstH = 0;
			pCaption.nCaptionAttrV = 0;
			pCaption.nCaptionOfstV = 0;
#ifdef _LINUX
			_stprintf(pCaption.font.szFontName,("Standard"));		// 00.9.27 K.Konomi ﾌｫﾝﾄ名修正
#else
			_tcscpy(pCaption.font.szFontName,TEXT("ＭＳ ゴシック"));
#endif /*OS9000*/
			pCaption.font.nFontPoint = 16;
			pCaption.font.wFontStyle = 0;
			pCaption.font.bFontColor = 0;
			TCHAR szWork[SZ_ADD_STRING];// Y.Tsuji 95対応
#ifdef _LINUX	// 00.9.27 K.Konomi Bugfix
			char szChar[80];
			IPSSChangeDeviceString(pHandle,&pData->addrMonita,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szWork, -1, szChar, 80, NULL, NULL);
			_stprintf(szString,("M :%s\n"),szChar);
			IPSSChangeDeviceString(pHandle,&pData->addrRngMax,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szWork, -1, szChar, 80, NULL, NULL);
			if( pData->addrRngMax.nType <= TYPE_DOUBLE )
				_stprintf(szNum,("X :%s\n"),szChar);
			else
				_stprintf(szNum,("XA:%s\n"),szChar);
			_tcscat(szString,szNum);
			IPSSChangeDeviceString(pHandle,&pData->addrRngBrd1,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szWork, -1, szChar, 80, NULL, NULL);
			if( pData->addrRngBrd1.nType <= TYPE_DOUBLE )
				_stprintf(szNum,("0 :%s\n"),szChar);
			else
				_stprintf(szNum,("0A:%s\n"),szChar);
			_tcscat(szString,szNum);
			IPSSChangeDeviceString(pHandle,&pData->addrRngBrd2,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szWork, -1, szChar, 80, NULL, NULL);
			if( pData->addrRngBrd2.nType <= TYPE_DOUBLE )
				_stprintf(szNum,("1 :%s\n"),szChar);
			else
				_stprintf(szNum,("1A:%s\n"),szChar);
			_tcscat(szString,szNum);
			IPSSChangeDeviceString(pHandle,&pData->addrRngMin,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
			WideCharToMultiByte(CP_ACP, WC_COMPOSITECHECK, (WCHAR*)szWork, -1, szChar, 80, NULL, NULL);
			if( pData->addrRngMax.nType <= TYPE_DOUBLE )
				_stprintf(szNum,("N :%s\n"),szChar);
			else
				_stprintf(szNum,("NA:%s\n"),szChar);
			_tcscat(szString,szNum);
#else
			IPSSChangeDeviceString(pHandle,&pData->addrMonita,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
			_stprintf(szString,TEXT("M :%s\n"),szWork);
			IPSSChangeDeviceString(pHandle,&pData->addrRngMax,szWork,sizeof(szWork));
			if( pData->addrRngMax.nType <= TYPE_DOUBLE )
				_stprintf(szNum,TEXT("X :%s\n"),szWork);
			else
				_stprintf(szNum,TEXT("XA:%s\n"),szWork);
			_tcscat(szString,szNum);
			IPSSChangeDeviceString(pHandle,&pData->addrRngBrd1,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
			if( pData->addrRngBrd1.nType <= TYPE_DOUBLE )
				_stprintf(szNum,TEXT("0 :%s\n"),szWork);
			else
				_stprintf(szNum,TEXT("0A:%s\n"),szWork);
			_tcscat(szString,szNum);
			IPSSChangeDeviceString(pHandle,&pData->addrRngBrd2,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
			if( pData->addrRngBrd2.nType <= TYPE_DOUBLE )
				_stprintf(szNum,TEXT("1 :%s\n"),szWork);
			else
				_stprintf(szNum,TEXT("1A:%s\n"),szWork);
			_tcscat(szString,szNum);
			IPSSChangeDeviceString(pHandle,&pData->addrRngMin,szWork,sizeof(szWork)); //アドレス文字列のサイズ情報引数を追加 2008.01.28
			if( pData->addrRngMax.nType <= TYPE_DOUBLE )
				_stprintf(szNum,TEXT("N :%s\n"),szWork);
			else
				_stprintf(szNum,TEXT("NA:%s\n"),szWork);
			_tcscat(szString,szNum);
#endif

		//2001/07/27 t.baba 変更 (アドレス表示改善) start
			RECT				*rAdd;
			rAdd = &((PIPPI_DRAW_PARTS)lParam)->r;

		#ifdef _LINUX
			GsUnlockDctx( agsGS );				/*アドレス表示のため描画制限をはずす*/
		#endif

			IPSSDrawAddress(hWnd,				//	ウィンドウハンドル
							agsGS,				//	GENIFA描画ハンドル
							rAdd,				//	描画矩形
							szString);			//	アドレス文字列
		//2001/07/27 t.baba 変更 end

		#ifdef _LINUX
			GsLockDctx( agsGS, 0, rAdd->left, rAdd->top, rAdd->right-rAdd->left, rAdd->bottom-rAdd->top );	/*部品の領域をロック*/
		#endif

		}
	}
	
	if( iRet == 1 ){
		IPSSGetMyFrame( pHandle, &rFrame );
		IPSSGetMyRect( pHandle, &r );
		//	フリッカ中ならフリッカ描画
#ifdef _LINUX
		// 00.12.2 K.Konomi フリッカ部品で全体を描かないときはもう一度描きなおすようにする
		if(pData->nBlink > 0 && wParam == IPPI_REFRESH_DRAW && IPSSCheckMyRectClipped(pHandle,&pIppDraw->r) == 1){
			pData->bReDraw = 1;
		}
#endif
		if ( pData->bBlinkOn && pData->nBlink > 0 ){	//  フリッカフラグと番号
			IPSSDrawBox( pHandle, ((IPPI_DRAW_PARTS*)lParam)->hWnd, NULL, &r, &rInside, IPSS_RECT1,
										 -1, -1, pData->nLineSize, -1, -1, pData->bLineOut-1 );
			IPSSDispFlicker( pHandle, agsGS, &r, &rInside, &rFrame, 0, pData->nBlink );
		}
		if( wParam == IPPI_REFRESH_CHANGED){
			pData->bOverlap = TRUE;		
			IPSSDispAllPageRect(pHandle, &r, &rFrame, pIppDraw->lDispIndex );
			pData->bOverlap = FALSE;	
		}

#ifdef _LINUX
		// ｵﾌｽｸﾘｰﾝ追加 2000.06.11
		GsUnlockDctx( agsGS );
#endif

	}

	// 描画情報を戻す
	/* OVERLAPの場合はクリップで書いていない場合があることを考慮 2000.12.05 */
	if ( wParam != IPPI_REFRESH_OVERLAP ){
		pData->bDisp = TRUE;
	}
	return( FALSE );
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawNormalの説明\n
*   アナログメータ部品の全描画を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	表示処理実行   : FALSE\n
*					表示処理未実行 : TURE
*
* @see	ANA_IPPIOnRefresh
*/
static BOOL DrawNormal(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_AMETER_RUN		pData;
	PIPPI_DRAW_PARTS pidpDraw; 

	pidpDraw = (IPPI_DRAW_PARTS*)lParam;
	pData = (PPANEL_AMETER_RUN)IPSSGetMyData( pHandle );

	// 再描画フラグクリア
	// 04.08.31 K.Konomi 全表示のとき自分の矩形がクリップと交差しているときは変化フラグは落とさない
	if(IPSSCheckMyRectClipped(pHandle,&pidpDraw->r) < 1){
		pData->bReDraw = FALSE;
	}

	// 描画許可チェック
	if ( DrawCheck( pData ) ) return( TRUE );

	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsCtrlFlag(&pData->numrCtrlDisp,pData->nIndirectDisp) == 0 ){
		pData->bDisp = FALSE;
		return( TRUE );
	}
	// 2000.2.16 Bugfix
	AGSWINDOW_SYS *agsGS = NULL;
	RECT rectFrame,rBounds;
	IPSSGenifaGetAgs( pHandle, &agsGS );
	IPSSGetMyRect ( pHandle, &rBounds );
	IPSSGetMyFrame ( pHandle, &rectFrame );

	// 再描画処理
	DrawParts( pHandle, wParam,  lParam, pData );

	return( FALSE );
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawChangeの説明\n
*   アナログメータ部品の変化時描画を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	表示処理実行   : FALSE\n
*					表示処理未実行 : TURE
*
* @see	ANA_IPPIOnRefresh
*/
static BOOL DrawChange(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_AMETER_RUN	pData;
	RECT				rBounds, rectFrame;
	short				nChanged;
	AGSWINDOW_SYS		*agsGS;

	pData = (PPANEL_AMETER_RUN)IPSSGetMyData( pHandle );

	// 再描画フラグクリア
	nChanged = pData->bReDraw;
	pData->bReDraw = FALSE;

	// 描画許可チェック
	if ( DrawCheck( pData ) ) return( TRUE );

	// 変化有りで非表示指定の場合は重なる他部品に描画要求
	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsCtrlFlag(&pData->numrCtrlDisp,pData->nIndirectDisp) == 0 ){
		if ( nChanged ){
			//	背景画を描画
			IPSSGetMyFrame( pHandle, &rectFrame );
			IPSSGetMyRect ( pHandle, &rBounds );
			/// todo . 2009/11/06 Lock/Unlock追加
			rect						rLock		= { 0 };	
			///	背景描画で一旦部品の矩形部分を塗りつぶす
			IPSSGenifaGetAgs( pHandle, &agsGS );
			IPSSDispClip( pHandle, agsGS, &rectFrame );		// 部品領域でクリップをかける
			IPSSRect2GenRect( &( ( IPPI_DRAW_PARTS* )lParam )->r, &rLock );
			GsLockDctx( agsGS, 1, rLock.Xmin, rLock.Ymin, rLock.Xmax - rLock.Xmin, rLock.Ymax - rLock.Ymin );

			IPSSDispBack( pHandle, &rBounds, &rectFrame);
	
			/// todo . 2009/11/06 補正はしない！！！
//			rBounds.left--;
//			rBounds.top--;
//			rBounds.right++;
//			rBounds.bottom++;
			//	自部品以外で自部品と重なっている部分を再描画
			//	（内部的にIPPI_REFRESH_OVERLAP発行）
			pData->bOverlap = TRUE;
			IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame, 0);
			pData->bOverlap = FALSE;

			/// todo . 2009/11/06 Lock/Unlock追加
			GsUnlockDctx( agsGS );
		}
		pData->bDisp = FALSE;
		return( TRUE );
	}

	// 変化が無ければ再描画しない
	if ( nChanged == FALSE ) return( TRUE );

	// クリップする
	IPSSGenifaGetAgs( pHandle, &agsGS );
	IPSSGetMyFrame( pHandle, &rectFrame );
	IPSSDispClip(pHandle,agsGS,&rectFrame);

	// 背景が無しの場合は背景から書き直す
	if ( pData->nDraw == FALSE ){
		PIPPI_DRAW_PARTS	pIppDraw; 
		pIppDraw = (IPPI_DRAW_PARTS*)lParam;
		IPSSGetMyRect ( pHandle, &rBounds );
		IPSSDispBack( pHandle, &rBounds, &rectFrame);
		pData->bOverlap = TRUE;
		IPSSDispAllPageRect(pHandle, &rBounds, &rectFrame, pIppDraw->lDispIndex);
		pData->bOverlap = FALSE;
	}

	// 再描画処理
	DrawParts( pHandle, wParam,  lParam, pData );

	return( FALSE );
}

//////////////////////////////////////////////////////////////////////////////
/**
* DrawOverlapの説明\n
*   アナログメータ部品の重なり時描画を行なう\n
*   NSV5:制御フラグのA/B接点対応
*
* @param void			*pHandle	I:部品ハンドル
* @param int			wParam		I:メッセージ番号(0:変化, 1:全体, 2:重なり)
* @param void			*lParam		I:メッセージのパラメータ((IPPI_DRAW_PARTS*))
* @param void			*pResult	O:処理結果･･･変更しない
*
* @return	BOOL	表示処理実行   : FALSE\n
*					表示処理未実行 : TURE
*
* @see	ANA_IPPIOnRefresh
*/
static BOOL DrawOverlap(
	void* pHandle,	//(i)部品ハンドル
	int wParam,		//(i)メッセージ番号
	void* lParam,	//(i)メッセージのパラメータ格納エリア
	void* pResult)	//(o)結果格納エリア
{
	PPANEL_AMETER_RUN		pData;

	pData = (PPANEL_AMETER_RUN)IPSSGetMyData( pHandle );

	if ( pData->bOverlap == TRUE ) return( TRUE );

	// 描画許可チェック
	if ( DrawCheck( pData ) ) return( TRUE );

	//  NSV5:制御フラグＢ接対応
	if ( IPSSIsCtrlFlag(&pData->numrCtrlDisp,pData->nIndirectDisp) == 0 ){
		pData->bDisp = FALSE;
		return( TRUE );
	}

	// 再描画処理
	DrawParts( pHandle, wParam, lParam, pData );

	return( FALSE );
}
